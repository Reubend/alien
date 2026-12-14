% [Alien pure view (erlang) | 81 fns, 0 structs | 14 effectful]
-module(alien_mod).
-export([xa_acr_c_par_compile_user_chunk/1, xa_acr_cl_len_set_form/2, xa_acr_cl_owner_depth_form/2, xa_acr_cl_owner_empty_form/2, xa_acr_cl_push_ex_form/4, xa_acr_cl_push_form/3, xa_acr_cl_push_pub_form/3, xa_acr_cl_pop_bottom_form/2, xa_acr_cl_pop_top_form/2, xa_acr_cl_flush_load_locked_form/2, xa_acr_cl_drain_ovf_unlock_form/3, xa_acr_cl_steal_victim_form/6, xa_acr_cl_park_io_switch_form/0, xa_acr_cl_park_io_handoff_form/0, xa_acr_front_opts/7, xa_acr_lib_forms/0, xa_acr_lib_expected_sigs/0, xa_acr_lib_td/2, xa_acr_lib_user_refs/2, xa_acr_lib_rt_lbls/3, xa_acr_add_core_opt_roots/2, xa_acr_lib_lbls/2, xa_acr_all_bclo_fn_lbls/1, xa_acr_lib_shutdown_gate_x64/2, xa_acr_compile_x64_obj_td/7, xa_acr_compile_x64_obj_td_fpc/8, xa_acr_compile_x64_obj_cli/0, xa_acr_obj_write_outputs/3, xa_acr_compile_elf_packed/1, xa_acr_compile_elf_o2_packed/1, xa_acr_compile_elf_coop_packed/1, xa_acr_compile_elf_opts/7, xa_acr_c_quad_after_p/3, xa_acr_selftest_frame_guard/0, xa_acr_selftest_x64_android/0, xa_acr_selftest_all/0]).

%% Verify lowered SSA argument types match the exact expected native ABI parameter types.
% local
xa_acr_c_asm_args_match(Args, Types, Table) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> (Types =:= nil orelse Types =:= []);
        false -> case (Types =:= nil orelse Types =:= []) of
            true -> nil;
            false -> case (xa_air_v_op_type(al_car(Args), Table) =:= al_car(Types)) of
                true -> xa_acr_c_asm_args_match(al_cdr(Args), al_cdr(Types), Table);
                false -> nil
            end
        end
    end.

%% Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
% local
xa_acr_c_asm_sig_ok(Args, Rets, Table, RootsM) ->
    Root = xa_sb_get_val(xa_air_v_callee_name(Args), RootsM),
    case (Root =:= nil orelse Root =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_nth(2, Root) =:= Rets) of
                true ->
                    xa_acr_c_asm_args_match(al_cdr(Args), al_nth(1, Root), Table);
                false -> nil
            end
    end.

%% Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
% local
xa_acr_c_check_asm_insts(Is, I, N, Table, RootsM) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Is, I),
            Op = xa_air_inst_op(Ins),
            case (al_truthy(xa_air_v_any_call_op_p(Op)) andalso
                (not al_truthy(xa_acr_c_asm_sig_ok(
                    xa_air_inst_args(Ins),
                    xa_acr_param_types(xa_air_inst_dsts(Ins), nil),
                    Table,
                    RootsM
                )))) of
                true -> error(("acr-compile: ASM call signature mismatch: " ++ xa_air_v_callee_name(xa_air_inst_args(Ins))));
                false -> xa_acr_c_check_asm_insts(Is, al_wrap((I + 1)), N, Table, RootsM)
            end
    end.

%% Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
% local
xa_acr_c_check_asm_blocks(Bs, I, N, Table, Rets, RootsM) ->
    case (I >= N) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Bs, I),
            Is = xa_air_blk_insts(B),
            Term = xa_air_blk_term(B),
            Op = xa_air_term_op(Term),
            xa_acr_c_check_asm_insts(Is, 0, xa_air_v_ninsts(Is), Table, RootsM),
            case (((Op =:= "tailcall.rt") orelse (Op =:= "tailcall") orelse (Op =:= "tailcall.u")) andalso
                (not al_truthy(xa_acr_c_asm_sig_ok(xa_air_term_args(Term), Rets, Table, RootsM)))) of
                true -> error(("acr-compile: ASM tailcall signature mismatch: " ++ xa_air_v_callee_name(xa_air_term_args(Term))));
                false -> xa_acr_c_check_asm_blocks(Bs, al_wrap((I + 1)), N, Table, Rets, RootsM)
            end
    end.

%% Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
% local
xa_acr_c_check_asm_calls_m(Fs, RootsM) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            F = al_car(Fs),
            Bs = xa_air_fn_blocks(F),
            xa_acr_c_check_asm_blocks(Bs, 0, xa_air_v_nblks(Bs), xa_air_fn_valtbl(F), xa_air_fn_rets(F), RootsM),
            xa_acr_c_check_asm_calls_m(al_cdr(Fs), RootsM)
    end.

%% Check every lowered optional runtime routine against declared handwritten ASM root signatures.
% local
xa_acr_c_check_asm_calls(Fs, Roots) ->
    xa_acr_c_check_asm_calls_m(Fs, xa_acr_index_asm_roots(Roots, #{})).

%% Optimize one compiled x86-64 user function IR list, matching stock non-sandbox -O2 peephole quality.
% local
xa_acr_c_peephole(IrList, Cmod, O2P) ->
    case (al_truthy(O2P) orelse al_null(xa_cmod_sandbox_p(Cmod))) of
        true -> xa_peephole_o2(IrList);
        false -> xa_peephole_for_mod(IrList, Cmod)
    end.

%% Verify post-RA CFG directly on the numeric peephole output with exact TC-addressing mode r15-p.
% local
xa_acr_c_verify_user_ir(Fname, IrList, JtblMap, PreemptP, R15P) ->
    case (PreemptP =:= nil orelse PreemptP =:= []) of
        true -> true;
        false ->
            Vr = xa_acr_verify_post_ra_cfg_norm(Fname, IrList, JtblMap, R15P),
            case ((is_list(Vr) andalso Vr =/= []) andalso al_truthy(al_car(Vr))) of
                true -> true;
                false -> error(("acr-compile: post-RA CFG verification failed in " ++ Fname))
            end
    end.

%% Conservative upper bound on the stack bytes one compiled x86-64 function claims below its entry rsp: the return
%% address plus every push / push-i, `sub rsp, +k`, `add rsp, -k`, `lea rsp, [rsp - k]`, and 16 bytes for `and rsp`.
%% Sizes the green-stack guard margin so no guarded entry can step a frame over the guard page (rt_acr_ensure_sched).
% local
xa_acr_c_frame_bytes(IrList, Acc) ->
    case (IrList =:= nil orelse IrList =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(IrList),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            Add = case Op of
                AlCase_1 when AlCase_1 =:= 18; AlCase_1 =:= 20 -> 8;
                12 -> K = al_nth(2, Ins),
                case ((al_nth(1, Ins) =:= 4) andalso is_number(K) andalso (K > 0)) of
                    true -> K;
                    false -> 0
                end;
                11 -> K_1 = al_nth(2, Ins),
                case ((al_nth(1, Ins) =:= 4) andalso is_number(K_1) andalso (K_1 < 0)) of
                    true -> (0 - K_1);
                    false -> 0
                end;
                14 -> K_2 = al_nth(3, Ins),
                case ((al_nth(1, Ins) =:= 4) andalso (al_nth(2, Ins) =:= 4) andalso is_number(K_2) andalso (K_2 < 0)) of
                    true -> (0 - K_2);
                    false -> 0
                end;
                31 -> case (al_nth(1, Ins) =:= 4) of
                    true -> 16;
                    false -> 0
                end;
                _ -> 0
            end,
            xa_acr_c_frame_bytes(al_cdr(IrList), (Acc + Add))
    end.

%% Larger of the running maximum frame claim `mf` and the claim of one compiled function IR list.
% local
xa_acr_c_max_frame(Mf, IrList) ->
    Fb = xa_acr_c_frame_bytes(IrList, 8),
    case (Fb > Mf) of
        true -> Fb;
        false -> Mf
    end.

%% Compile and check one function with a pre-allocated RA target before handing IR to either assembler path.
% local
xa_acr_c_compile_one(Afn, FnLblMap, DataMap, Cmod, O2P, PreemptP, Target) ->
    OldData = xa_cmod_xcmdata(Cmod),
    Res = xa_be_x64_compile_fn_with_tgt(
        Afn,
        FnLblMap,
        DataMap,
        Cmod,
        nil,
        (not al_null(xa_cmod_sandbox_p(Cmod))),
        Target
    ),
    case al_truthy(xa_air_err_p(Res)) of
        true -> error(al_cdr(Res));
        false ->
            Payload = al_cdr(Res),
            NewCmod = al_nth(1, Payload),
            Opt0 = xa_acr_c_peephole(al_car(Payload), NewCmod, O2P),
            Opt = case al_truthy(PreemptP) of
                true -> xa_acr_inline_poll_x64(Opt0, xa_air_fn_name(Afn), nil);
                false -> Opt0
            end,
            JtblMap = case al_truthy(PreemptP) of
                true -> xa_acr_extract_jtbls(xa_cmod_xcmdata(NewCmod), OldData, nil, #{});
                false -> nil
            end,
            xa_acr_c_verify_user_ir(
                xa_air_fn_name(Afn),
                case al_null(xa_cmod_xcmdbg(NewCmod)) of
                    true -> Opt;
                    false -> xa_acr_c_drop_dbg_lbls(Opt, nil)
                end,
                JtblMap,
                PreemptP,
                nil
            ),
            al_cons(Opt, xa_par_reset_code(NewCmod))
    end.

%% `-g` IR without its zero-size `xdbg_*` statement labels, which encode no bytes and no instruction targets, so the
%% post-RA CFG verifier checks exactly the machine code of the ordinary build instead of treating each one as an entry.
% local
xa_acr_c_drop_dbg_lbls(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            xa_acr_c_drop_dbg_lbls(
                al_cdr(Xs),
                case ((is_list(Ins) andalso Ins =/= []) andalso
                    (al_car(Ins) =:= 0) andalso
                    is_list(al_nth(1, Ins)) andalso
                    (string_find(al_nth(1, Ins), "xdbg_", 0) =:= 0)) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Stream checked non-top user definitions sequentially, retaining their maximum frame claim.
% local
xa_acr_c_compile_user_fns_seq(Funcs, FnLblMap, DataMap, Cmod, O2P, PreemptP, Target, Sst, Mf) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> [Cmod, Sst, Mf];
        false ->
            R = xa_acr_c_compile_one(al_car(Funcs), FnLblMap, DataMap, Cmod, O2P, PreemptP, Target),
            Ir = al_car(R),
            xa_acr_c_compile_user_fns_seq(
                al_cdr(Funcs),
                FnLblMap,
                DataMap,
                al_cdr(R),
                O2P,
                PreemptP,
                Target,
                xa_stream_add_fn_ir(Ir, 4194304, Sst),
                xa_acr_c_max_frame(Mf, Ir)
            )
    end.

%% Compile, verify post-RA CFG, and stream one parallel worker's chunk of ACR user functions.
% local
xa_acr_c_par_compile_user_loop(Funcs, FnLblMap, DataMap, Mod, O2P, PreemptP, Target, Sst, Sdefs, Mf) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> [Mod, Sst, Sdefs, Mf];
        false ->
            R = xa_acr_c_compile_one(al_car(Funcs), FnLblMap, DataMap, Mod, O2P, PreemptP, Target),
            Opt = al_car(R),
            Nmod = al_cdr(R),
            Streamed = xa_par_stream_fn(Opt, Sst, Sdefs),
            xa_acr_c_par_compile_user_loop(
                al_cdr(Funcs),
                FnLblMap,
                DataMap,
                Nmod,
                O2P,
                PreemptP,
                Target,
                al_car(Streamed),
                al_cdr(Streamed),
                xa_acr_c_max_frame(Mf, Opt)
            )
    end.

%% Push bytes s[0..i] in reverse order onto acc so reversing acc places the last byte first in reverse cacc order.
% local
xa_acr_c_push_str_pk_rev(S, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xa_acr_c_push_str_pk_rev(S, al_wrap((I - 1)), al_cons(xa_pk1(al_at(S, I)), Acc))
    end.

%% Expand raw string chunks (opcode 48 ascii) in reverse code accumulator cacc into packed xa-pk1 fixnums
%% for xa-par-pack-cacc without modifying stock xa_comp_mod.
% local
xa_acr_c_norm_cacc_strs(Cacc, Acc) ->
    case (Cacc =:= nil orelse Cacc =:= []) of
        true -> lists:reverse(Acc);
        false ->
            El = al_car(Cacc),
            case is_list(El) of
                true -> xa_acr_c_norm_cacc_strs(al_cdr(Cacc), xa_acr_c_push_str_pk_rev(El, al_wrap((al_len(El) - 1)), Acc));
                false -> xa_acr_c_norm_cacc_strs(al_cdr(Cacc), al_cons(El, Acc))
            end
    end.

%% Parallel x86-64 ACR user codegen worker returning a 16-byte-aligned packed chunk plus its max frame claim.
xa_acr_c_par_compile_user_chunk(Task) ->
    BaseId = al_nth(0, Task),
    ChunkFuncs = al_nth(1, Task),
    Mod1b = al_nth(2, Task),
    FnLblMap = al_nth(3, Task),
    DataMap = al_nth(4, Task),
    O2P = al_nth(5, Task),
    PreemptP = al_nth(6, Task),
    M0 = xa_cmod_upd(
        Mod1b,
        ':code',
        nil,
        ':cold',
        nil,
        ':id',
        BaseId,
        ':lams',
        nil,
        ':symord',
        nil,
        ':strord',
        nil,
        ':bigord',
        nil,
        ':quos',
        nil,
        ':data',
        nil
    ),
    Target = xa_air_ra_target_x64(),
    Res = xa_acr_c_par_compile_user_loop(
        ChunkFuncs,
        FnLblMap,
        DataMap,
        M0,
        O2P,
        PreemptP,
        Target,
        xa_stream_new(0, nil),
        nil,
        0
    ),
    MfMod = al_nth(0, Res),
    Csst = al_nth(1, Res),
    Sdefs = al_nth(2, Res),
    ChunkMf = al_nth(3, Res),
    Cpos0 = al_car(Csst),
    Cpad = xa_align32_pad(Cpos0),
    Cpos = al_wrap((Cpos0 + Cpad)),
    Cacc = xa_acr_c_norm_cacc_strs(xa_push_nops(Cpad, al_nth(2, Csst)), nil),
    Packed = xa_par_pack_cacc(Cacc, 0, nil, nil),
    [
        Cpos,
        al_nth(0, Packed),
        al_nth(1, Packed),
        al_nth(2, Packed),
        Sdefs,
        xa_cmod_xcmcold(MfMod),
        xa_cmod_xcmsymord(MfMod),
        xa_cmod_xcmstrord(MfMod),
        xa_cmod_xcmbigord(MfMod),
        xa_cmod_xcmquos(MfMod),
        xa_cmod_xcmdata(MfMod),
        ChunkMf
    ].

%% Fold the maximum frame byte claim across all parallel x86-64 worker chunk results.
% local
xa_acr_c_fold_chunk_mf(ResVec, I, N, Mf) ->
    case (I >= N) of
        true -> Mf;
        false ->
            Cmf = al_nth(11, al_at(ResVec, I)),
            xa_acr_c_fold_chunk_mf(
                ResVec,
                al_wrap((I + 1)),
                N,
                case (Cmf > Mf) of
                    true -> Cmf;
                    false -> Mf
                end
            )
    end.

%% Compile and post-RA verify non-top user functions using parallel pmap-vec workers when >= 16 functions exist.
% local
xa_acr_c_compile_user_fns(Funcs, ModData, FnLblMap, DataMap, Cmod, O2P, PreemptP, Sst, Mf) ->
    NFns = xa_list_len(Funcs),
    case ((NFns >= 16) andalso al_null(xa_cmod_sandbox_p(Cmod))) of
        true ->
            Cmodp = xa_air_preintern_data_loop(ModData, Cmod),
            Cmodw = xa_air_strip_cmod_worker(Cmodp, xa_cmod_xcmprof(Cmodp)),
            Nworkers = case (NFns >= 32) of
                true -> 8;
                false -> 4
            end,
            Id0 = xa_cmod_xcmid(Cmodp),
            Tasks = xa_air_split_chunks_rr(Funcs, Nworkers, Id0, 10000000, Cmodw, FnLblMap, DataMap, O2P, PreemptP),
            ResVec = pmap_vec(fun xa_acr_c_par_compile_user_chunk/1, Tasks),
            Mf1 = xa_acr_c_fold_chunk_mf(ResVec, 0, al_len(ResVec), Mf),
            Pos0 = al_car(Sst),
            Pad0 = xa_align32_pad(Pos0),
            Pos0a = al_wrap((Pos0 + Pad0)),
            Acc0a = xa_push_nops(Pad0, al_nth(2, Sst)),
            Merged = xa_par_merge_chunks_opts(
                ResVec,
                0,
                Cmodp,
                4194304,
                Pos0a,
                al_nth(1, Sst),
                Acc0a,
                xa_cmod_xcmcold(Cmodp),
                xa_cmod_xcmsyms(Cmodp),
                xa_cmod_xcmsymord(Cmodp),
                xa_cmod_xcmstrs(Cmodp),
                xa_cmod_xcmstrord(Cmodp),
                xa_cmod_xcmbigs(Cmodp),
                xa_cmod_xcmbigord(Cmodp),
                xa_cmod_xcmquos(Cmodp),
                xa_cmod_xcmdata(Cmodp),
                true
            ),
            [al_car(Merged), al_cdr(Merged), Mf1];
        false ->
            xa_acr_c_compile_user_fns_seq(
                Funcs,
                FnLblMap,
                DataMap,
                Cmod,
                O2P,
                PreemptP,
                xa_air_ra_target_x64(),
                Sst,
                Mf
            )
    end.

%% Compile shaken optional ACR runtime routines in parallel via pmap-vec when >= 16 routines survive.
% local
xa_acr_c_compile_opt_fns(OptFns, OptData, MergedLbls, OptDm, Cmod0d, Sst2) ->
    NOpt = xa_list_len(OptFns),
    case ((NOpt >= 16) andalso al_null(xa_cmod_sandbox_p(Cmod0d))) of
        true ->
            Cmodp = xa_air_preintern_data_loop(OptData, Cmod0d),
            Cmodw = xa_air_strip_cmod_worker(Cmodp, xa_cmod_xcmprof(Cmodp)),
            Nworkers = case (NOpt >= 32) of
                true -> 8;
                false -> 4
            end,
            Id0 = xa_cmod_xcmid(Cmodp),
            Tasks = xa_air_split_chunks_rr(OptFns, Nworkers, Id0, 10000000, Cmodw, MergedLbls, OptDm, nil, nil),
            ResVec = pmap_vec('xa-air-par-compile-chunk', Tasks),
            Pos0 = al_car(Sst2),
            Pad0 = xa_align32_pad(Pos0),
            Pos0a = al_wrap((Pos0 + Pad0)),
            Acc0a = xa_push_nops(Pad0, al_nth(2, Sst2)),
            xa_par_merge_chunks_opts(
                ResVec,
                0,
                Cmodp,
                4194304,
                Pos0a,
                al_nth(1, Sst2),
                Acc0a,
                xa_cmod_xcmcold(Cmodp),
                xa_cmod_xcmsyms(Cmodp),
                xa_cmod_xcmsymord(Cmodp),
                xa_cmod_xcmstrs(Cmodp),
                xa_cmod_xcmstrord(Cmodp),
                xa_cmod_xcmbigs(Cmodp),
                xa_cmod_xcmbigord(Cmodp),
                xa_cmod_xcmquos(Cmodp),
                xa_cmod_xcmdata(Cmodp),
                true
            );
        false -> xa_air_compile_fns_loop(OptFns, MergedLbls, OptDm, Cmod0d, nil, Sst2)
    end.

%% Collect sequential top-init IR while retaining its contribution to the frame guard.
% local
xa_acr_c_compile_top_fns(Funcs, FnLblMap, DataMap, Cmod, O2P, PreemptP, Target, Acc, Mf) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> [Cmod, lists:reverse(Acc), Mf];
        false ->
            R = xa_acr_c_compile_one(al_car(Funcs), FnLblMap, DataMap, Cmod, O2P, PreemptP, Target),
            Ir = al_car(R),
            xa_acr_c_compile_top_fns(
                al_cdr(Funcs),
                FnLblMap,
                DataMap,
                al_cdr(R),
                O2P,
                PreemptP,
                Target,
                al_cons(Ir, Acc),
                xa_acr_c_max_frame(Mf, Ir)
            )
    end.

%% Rewrite the normalized ACR .data so the quad after (label "acr_max_frame") holds `mf`; fails closed when the
%% label or its quad is missing (the runtime would otherwise size the guard margin for a zero-byte frame).
% local
xa_acr_c_patch_max_frame(Xs, Mf, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> error("acr-compile: acr_max_frame missing from the ACR runtime .data");
        false -> case (al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= 0) andalso
            (al_nth(1, al_car(Xs)) =:= "acr_max_frame")) of
            true -> case (al_pairp(al_cdr(Xs)) andalso
                al_pairp(al_car(al_cdr(Xs))) andalso
                (al_car(al_car(al_cdr(Xs))) =:= 46)) of
                true -> xa_append_fast(lists:reverse(Acc), [al_car(Xs) | al_cons([46, Mf], al_cdr(al_cdr(Xs)))]);
                false -> error("acr-compile: acr_max_frame is not followed by a quad")
            end;
            false -> xa_acr_c_patch_max_frame(al_cdr(Xs), Mf, al_cons(al_car(Xs), Acc))
        end
    end.

%% Return the 13-byte x86-64 prefetch sequence warming incoming stack frame and TC lines behind wrgsbase:
%% prefetcht0 (%rsi) [0F 18 0E], prefetcht0 (%rdx) [0F 18 0A], prefetcht0 0x1e000(%rdx) [0F 18 8A 00 E0 01 00].
% local
xa_acr_c_switch_prefetch_bytes() ->
    bytes_concat(
        [
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(14),
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(10),
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(138),
            bytes_u32(122880)
        ]
    ).

%% Inject prefetcht0 hints right before the first (push 5) inside rt_acr_ctx_switch (post-validation, pre-wrgsbase).
%% Matches both numeric (xa-op-id) and string opcodes; fails closed if rt_acr_ctx_switch or its prologue push is missing.
% local
xa_acr_c_patch_switch_loop(Xs, InSw, Done, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case al_truthy(Done) of
            true -> lists:reverse(Acc);
            false -> error("acr-compile: rt_acr_ctx_switch prologue missing for prefetch injection")
        end;
        false -> case ((not al_truthy(Done)) andalso
            ((al_car(Xs) =:= [xa_op_id("label"), "rt_acr_ctx_switch"]) orelse
                (al_car(Xs) =:= ["label", "rt_acr_ctx_switch"]))) of
            true -> xa_acr_c_patch_switch_loop(al_cdr(Xs), true, nil, al_cons(al_car(Xs), Acc));
            false -> case (al_truthy(InSw) andalso
                (not al_truthy(Done)) andalso
                ((al_car(Xs) =:= [xa_op_id("push"), 5]) orelse (al_car(Xs) =:= ["push", 5]))) of
                true -> xa_acr_c_patch_switch_loop(
                    al_cdr(Xs),
                    nil,
                    true,
                    [al_car(Xs) | al_cons([xa_op_id("ascii"), xa_acr_c_switch_prefetch_bytes()], Acc)]
                );
                false -> xa_acr_c_patch_switch_loop(al_cdr(Xs), InSw, Done, al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Apply the x86-64 rt_acr_ctx_switch prefetch transform to an ACR handwritten ASM IR list.
% local
xa_acr_c_patch_switch_ir(AsmIr) ->
    xa_acr_c_patch_switch_loop(AsmIr, nil, nil, nil).

%% Build an Alien-S statement storing worker w's approximate stealable Split Chase-Lev deque length into out-sym
%% (max(0, load-acq(stc+128000 [CL_SPLIT]) - load-acq(stc+127936 [CL_TOP])); 0 when stc is null).
xa_acr_cl_len_set_form(WSym, OutSym) ->
    ['let', [[cl_ls, i64, ['load-acq', i64, ['i64->ptr', WSym], 48]]], ['if', ['==', cl_ls, 0], ['set!', OutSym, 0], ['let', [[cl_ld, i64, ['-', ['load-acq', i64, ['i64->ptr', ['+', cl_ls, 128000]], 0], ['load-acq', i64, ['i64->ptr', ['+', cl_ls, 127936]], 0]]]], ['set!', OutSym, ['if', ['>', cl_ld, 0], cl_ld, 0]]]]].

%% Build an Alien-S statement storing worker w's exact owner-side Split Chase-Lev depth (bottom - top) into out-sym.
%% Owner-only: reads CL_BOT (+128064) and refreshes CL_CTOP (+128072) only when non-empty.
xa_acr_cl_owner_depth_form(WSym, OutSym) ->
    ['let*', [[cl_ds, i64, [load, i64, ['i64->ptr', WSym], 48]], [cl_db, i64, [load, i64, ['i64->ptr', ['+', cl_ds, 128064]], 0]], [cl_dc, i64, [load, i64, ['i64->ptr', ['+', cl_ds, 128072]], 0]]], ['if', ['<=', cl_db, cl_dc], ['set!', OutSym, 0], ['let', [[cl_dt, i64, ['load-acq', i64, ['i64->ptr', ['+', cl_ds, 127936]], 0]]], [store, i64, ['i64->ptr', ['+', cl_ds, 128072]], 0, cl_dt], ['set!', OutSym, ['if', ['>', cl_db, cl_dt], ['-', cl_db, cl_dt], 0]]]]].

%% Build an Alien-S form setting empty-sym to 1 iff owner worker w's Split Chase-Lev deque is empty.
%% Uses owner-private CL_BOT (+128064) and CL_CTOP (+128072) for a zero-atomic fast check.
xa_acr_cl_owner_empty_form(WSym, EmptySym) ->
    ['let*', [[cl_es, i64, [load, i64, ['i64->ptr', WSym], 48]], [cl_eb, i64, [load, i64, ['i64->ptr', ['+', cl_es, 128064]], 0]], [cl_ec, i64, [load, i64, ['i64->ptr', ['+', cl_es, 128072]], 0]]], ['if', ['<=', cl_eb, cl_ec], ['set!', EmptySym, 1], ['if', ['>', cl_eb, [load, i64, ['i64->ptr', ['+', cl_es, 128000]], 0]], ['set!', EmptySym, 0], ['let', [[cl_et, i64, ['load-acq', i64, ['i64->ptr', ['+', cl_es, 127936]], 0]]], [store, i64, ['i64->ptr', ['+', cl_es, 128072]], 0, cl_et], ['set!', EmptySym, ['if', ['<=', cl_eb, cl_et], 1, 0]]]]]].

%% Build an Alien-S owner push into worker w's 256-slot Split Chase-Lev deque (sched TC +127936 CL_TOP, +128000
%% CL_SPLIT, +128064 CL_BOT, +128072 CL_CTOP, +128128 CL_BUF[256]). When pub-all-p is set or any peer worker is
%% idle (acr_idle_sleepers/acr_idle_nappers != 0), publishes CL_SPLIT = CL_BOT immediately via store-rel; otherwise
%% keeps up to 8 items private for zero-fence pops. Spills to locked FIFO rt_acr_runq_push_locked when full (256).
xa_acr_cl_push_ex_form(WSym, ActSym, HeldLockP, PubAllP) ->
    ['let*', [[cl_ps, i64, [load, i64, ['i64->ptr', WSym], 48]], [cl_pb, i64, [load, i64, ['i64->ptr', ['+', cl_ps, 128064]], 0]], [cl_pt, i64, [load, i64, ['i64->ptr', ['+', cl_ps, 128072]], 0]]], ['if', ['>=', ['-', cl_pb, cl_pt], 256], [progn, ['set!', cl_pt, ['load-acq', i64, ['i64->ptr', ['+', cl_ps, 127936]], 0]], [store, i64, ['i64->ptr', ['+', cl_ps, 128072]], 0, cl_pt]]], ['if', ['<', ['-', cl_pb, cl_pt], 256], ['let', [[cl_nb, i64, ['+', cl_pb, 1]], [cl_sp, i64, [load, i64, ['i64->ptr', ['+', cl_ps, 128000]], 0]]], [storex, i64, ['i64->ptr', ['+', cl_ps, 128128]], ['and', cl_pb, 255], 8, 0, ActSym], [store, i64, ['i64->ptr', ['+', cl_ps, 128064]], 0, cl_nb], case al_truthy(PubAllP) of
    true -> ['store-rel', i64, ['i64->ptr', ['+', cl_ps, 128000]], 0, cl_nb];
    false -> ['if', ['or', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0], 0]], ['store-rel', i64, ['i64->ptr', ['+', cl_ps, 128000]], 0, cl_nb], ['if', ['>=', ['-', cl_nb, cl_sp], 16], ['store-rel', i64, ['i64->ptr', ['+', cl_ps, 128000]], 0, ['-', cl_nb, 8]]]]
end], case al_truthy(HeldLockP) of
    true -> ['call-void', "rt_acr_runq_push_locked", WSym, ActSym];
    false -> [progn, ['if', ['!=', [xchg, i64, ['i64->ptr', WSym], 0, 1], 0], ['call-void', "rt_spin_lock", WSym]], ['call-void', "rt_acr_runq_push_locked", WSym, ActSym], ['store-rel', i64, ['i64->ptr', WSym], 0, 0]]
end]].

%% Build an Alien-S owner push into worker w's Split Chase-Lev deque (publishes immediately when any peer is idle).
xa_acr_cl_push_form(WSym, ActSym, HeldLockP) ->
    xa_acr_cl_push_ex_form(WSym, ActSym, HeldLockP, nil).

%% Build an Alien-S owner push that unconditionally publishes CL_SPLIT = CL_BOT (delivery wakes & stolen remainders).
xa_acr_cl_push_pub_form(WSym, ActSym, HeldLockP) ->
    xa_acr_cl_push_ex_form(WSym, ActSym, HeldLockP, true).

%% Build an Alien-S Split Chase-Lev owner LIFO pop into out-sym (0 if empty).
%% Private fast path (CL_BOT > CL_SPLIT): zero fence, zero lock, zero CAS (~2 ns), publishing any remaining private
%% items immediately if an idle peer appeared. Split boundary (CL_BOT == CL_SPLIT): reclaims at most 1 item while
%% any peer is idle (leaving the rest public for thieves), or up to 8 items when all workers are busy.
xa_acr_cl_pop_bottom_form(WSym, OutSym) ->
    ['let*', [[cl_bs, i64, [load, i64, ['i64->ptr', WSym], 48]], [cl_b0, i64, [load, i64, ['i64->ptr', ['+', cl_bs, 128064]], 0]], [cl_s0, i64, [load, i64, ['i64->ptr', ['+', cl_bs, 128000]], 0]]], ['if', ['>', cl_b0, cl_s0], ['let', [[cl_b, i64, ['-', cl_b0, 1]]], [store, i64, ['i64->ptr', ['+', cl_bs, 128064]], 0, cl_b], ['set!', OutSym, [loadx, i64, ['i64->ptr', ['+', cl_bs, 128128]], ['and', cl_b, 255], 8, 0]], ['if', ['and', ['>', cl_b, cl_s0], ['or', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0], 0]]], ['store-rel', i64, ['i64->ptr', ['+', cl_bs, 128000]], 0, cl_b]]], ['if', ['>', cl_s0, [load, i64, ['i64->ptr', ['+', cl_bs, 128072]], 0]], ['let*', [[cl_av, i64, ['-', cl_s0, [load, i64, ['i64->ptr', ['+', cl_bs, 128072]], 0]]], [cl_idle, i64, ['if', ['or', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0], 0]], 1, 0]], [cl_tk0, i64, [shr, ['+', cl_av, 1], 1]], [cl_tk, i64, ['if', ['!=', cl_idle, 0], 1, ['if', ['<', cl_tk0, 1], 1, ['if', ['>', cl_tk0, 8], 8, cl_tk0]]]], [cl_ns, i64, ['-', cl_s0, cl_tk]]], [store, i64, ['i64->ptr', ['+', cl_bs, 128000]], 0, cl_ns], [fence], ['let', [[cl_t, i64, ['load-acq', i64, ['i64->ptr', ['+', cl_bs, 127936]], 0]]], [store, i64, ['i64->ptr', ['+', cl_bs, 128072]], 0, cl_t], ['if', ['<', cl_t, cl_ns], ['let', [[cl_p, i64, ['-', cl_s0, 1]]], [store, i64, ['i64->ptr', ['+', cl_bs, 128064]], 0, cl_p], ['set!', OutSym, [loadx, i64, ['i64->ptr', ['+', cl_bs, 128128]], ['and', cl_p, 255], 8, 0]]], ['if', ['<', cl_t, ['-', cl_s0, 1]], ['let', [[cl_p, i64, ['-', cl_s0, 1]]], ['store-rel', i64, ['i64->ptr', ['+', cl_bs, 128000]], 0, ['+', cl_t, 1]], [store, i64, ['i64->ptr', ['+', cl_bs, 128064]], 0, cl_p], ['set!', OutSym, [loadx, i64, ['i64->ptr', ['+', cl_bs, 128128]], ['and', cl_p, 255], 8, 0]]], ['if', ['==', cl_t, ['-', cl_s0, 1]], ['let', [[cl_a, i64, [loadx, i64, ['i64->ptr', ['+', cl_bs, 128128]], ['and', cl_t, 255], 8, 0]]], ['let-mv', [['_cl_o', i64], [cl_ok, b1]], [cas, i64, ['i64->ptr', ['+', cl_bs, 127936]], 0, cl_t, ['+', cl_t, 1]], ['store-rel', i64, ['i64->ptr', ['+', cl_bs, 128000]], 0, ['+', cl_t, 1]], [store, i64, ['i64->ptr', ['+', cl_bs, 128064]], 0, ['+', cl_t, 1]], [store, i64, ['i64->ptr', ['+', cl_bs, 128072]], 0, ['+', cl_t, 1]], ['if', cl_ok, [progn, ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', WSym], 152], 0], ['==', ['load-acq', i64, ['i64->ptr', ['+', cl_bs, 130304]], 0], 0]], [xadd, i64, ['i64->ptr', WSym], 160, 1]], ['set!', OutSym, cl_a]]]]], [progn, ['store-rel', i64, ['i64->ptr', ['+', cl_bs, 128000]], 0, cl_t], [store, i64, ['i64->ptr', ['+', cl_bs, 128064]], 0, cl_t]]]]]]]]]].

%% Build an Alien-S Split Chase-Lev owner FIFO pop from CL_TOP into out-sym (0 if empty).
%% Publishes any private items when public is empty so FIFO fairness never stalls behind private slots.
xa_acr_cl_pop_top_form(WSym, OutSym) ->
    ['let*', [[cl_ts, i64, [load, i64, ['i64->ptr', WSym], 48]], [cl_tb, i64, [load, i64, ['i64->ptr', ['+', cl_ts, 128064]], 0]]], ['if', ['>', cl_tb, [load, i64, ['i64->ptr', ['+', cl_ts, 128072]], 0]], ['let', [[cl_sp, i64, [load, i64, ['i64->ptr', ['+', cl_ts, 128000]], 0]]], ['if', ['and', ['<', cl_sp, cl_tb], ['<=', cl_sp, ['load-acq', i64, ['i64->ptr', ['+', cl_ts, 127936]], 0]]], [progn, ['set!', cl_sp, cl_tb], ['store-rel', i64, ['i64->ptr', ['+', cl_ts, 128000]], 0, cl_sp]]], [while, ['==', 1, 1], ['let', [[cl_tt, i64, ['load-acq', i64, ['i64->ptr', ['+', cl_ts, 127936]], 0]]], ['if', ['>=', cl_tt, cl_sp], [progn, [store, i64, ['i64->ptr', ['+', cl_ts, 128072]], 0, cl_tt], ['if', ['<', cl_sp, cl_tb], [progn, ['set!', cl_sp, cl_tb], ['store-rel', i64, ['i64->ptr', ['+', cl_ts, 128000]], 0, cl_sp], [continue]]], [break]]], ['let', [[cl_ta, i64, [loadx, i64, ['i64->ptr', ['+', cl_ts, 128128]], ['and', cl_tt, 255], 8, 0]]], ['let-mv', [['_cl_to', i64], [cl_tok, b1]], [cas, i64, ['i64->ptr', ['+', cl_ts, 127936]], 0, cl_tt, ['+', cl_tt, 1]], ['if', cl_tok, [progn, [store, i64, ['i64->ptr', ['+', cl_ts, 128072]], 0, ['+', cl_tt, 1]], ['if', ['and', ['==', ['+', cl_tt, 1], cl_tb], ['==', ['load-acq', i64, ['i64->ptr', WSym], 152], 0], ['==', ['load-acq', i64, ['i64->ptr', ['+', cl_ts, 130304]], 0], 0]], [xadd, i64, ['i64->ptr', WSym], 160, 1]], ['set!', OutSym, cl_ta], [break]]]]]]]]]].

%% Build an Alien-S form flushing worker w's batched load delta (tc+127576) and Chase-Lev stolen-out count
%% (tc+127944) into w+56 while holding w.lock.
xa_acr_cl_flush_load_locked_form(WSym, TcSym) ->
    ['let', [[cl_ld, i64, [load, i64, ['i64->ptr', ['+', TcSym, 127576]], 0]], [cl_so, i64, ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['+', TcSym, 127944]], 0], 0], [xchg, i64, ['i64->ptr', ['+', TcSym, 127944]], 0, 0], 0]]], ['if', ['or', ['!=', cl_ld, 0], ['!=', cl_so, 0]], [progn, ['if', ['!=', cl_ld, 0], [store, i64, ['i64->ptr', ['+', TcSym, 127576]], 0, 0]], [store, i64, ['i64->ptr', WSym], 56, ['+', [load, i64, ['i64->ptr', WSym], 56], ['-', cl_ld, cl_so]]]]]].

%% Build an Alien-S form (caller holds w.lock and MUST release w.lock via this form!) that pops 1 FIFO actor
%% when servicing an I/O-woken batch (streak > 0 or cl_hd+128 != 0, keeping subsequent I/O actors in w+8 for
%% 1-atomic strict-FIFO park_wait_io handoffs), else detaches w+8 in O(1) when w+152 <= available Split Chase-Lev
%% room (~5 ns locked, zero actor cache misses inside w.lock) or unlinks a bounded 16-actor prefix otherwise.
xa_acr_cl_drain_ovf_unlock_form(WSym, TcSym, ActSym) ->
    ['let', [[cl_hd, i64, [load, i64, ['i64->ptr', WSym], 8]], [cl_ovf, i64, [load, i64, ['i64->ptr', WSym], 152]], [cl_b, i64, [load, i64, ['i64->ptr', ['+', TcSym, 128064]], 0]], [cl_t, i64, ['load-acq', i64, ['i64->ptr', ['+', TcSym, 127936]], 0]], [cl_batch, i64, 0]], [store, i64, ['i64->ptr', ['+', TcSym, 128072]], 0, cl_t], ['if', ['!=', cl_hd, 0], ['if', ['or', ['>', streak, 0], ['!=', [load, i64, ['i64->ptr', cl_hd], 128], 0]], ['let', [[cl_nx0, i64, [load, i64, ['i64->ptr', cl_hd], 56]]], [store, i64, ['i64->ptr', cl_hd], 56, 0], [store, i64, ['i64->ptr', WSym], 8, cl_nx0], ['if', ['==', cl_nx0, 0], [store, i64, ['i64->ptr', WSym], 16, 0]], ['call-void', "rt_acr_runq_dec_locked", WSym, 1], ['store-rel', i64, ['i64->ptr', WSym], 0, 0], ['set!', ActSym, cl_hd], [store, i64, ['i64->ptr', cl_hd], 16, 1]], ['let', [[cl_room, i64, ['-', 256, ['-', cl_b, cl_t]]]], ['if', ['and', ['>', cl_ovf, 0], ['<=', cl_ovf, cl_room]], [progn, ['set!', cl_batch, cl_hd], [store, i64, ['i64->ptr', WSym], 8, 0], [store, i64, ['i64->ptr', WSym], 16, 0], [store, i64, ['i64->ptr', WSym], 152, 0], ['if', ['and', ['==', cl_ovf, 1], ['<=', cl_b, cl_t], ['==', ['load-acq', i64, ['i64->ptr', ['+', TcSym, 130304]], 0], 0]], [xadd, i64, ['i64->ptr', WSym], 160, 1]], ['store-rel', i64, ['i64->ptr', WSym], 0, 0]], ['let', [[cl_lim, i64, ['if', ['>', cl_room, 16], 16, cl_room]], [cl_cur, i64, [load, i64, ['i64->ptr', cl_hd], 56]], [cl_dr, i64, 0]], [store, i64, ['i64->ptr', cl_hd], 56, 0], ['set!', ActSym, cl_hd], [while, ['and', ['!=', cl_cur, 0], ['<', cl_dr, cl_lim]], ['let', [[cl_nx, i64, [load, i64, ['i64->ptr', cl_cur], 56]]], [store, i64, ['i64->ptr', cl_cur], 56, 0], [storex, i64, ['i64->ptr', ['+', TcSym, 128128]], ['and', ['+', cl_b, cl_dr], 255], 8, 0, cl_cur], ['set!', cl_dr, ['+', cl_dr, 1]], ['set!', cl_cur, cl_nx]]], [store, i64, ['i64->ptr', WSym], 8, cl_cur], ['if', ['==', cl_cur, 0], [store, i64, ['i64->ptr', WSym], 16, 0]], ['let', [[cl_rem, i64, ['-', cl_ovf, ['+', cl_dr, 1]]]], [store, i64, ['i64->ptr', WSym], 152, ['if', ['>', cl_rem, 0], cl_rem, 0]]], ['store-rel', i64, ['i64->ptr', WSym], 0, 0], [store, i64, ['i64->ptr', cl_hd], 16, 1], ['if', ['>', cl_dr, 0], ['let', [[cl_nb, i64, ['+', cl_b, cl_dr]]], [store, i64, ['i64->ptr', ['+', TcSym, 128064]], 0, cl_nb], ['store-rel', i64, ['i64->ptr', ['+', TcSym, 128000]], 0, cl_nb], [fence], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['call-void', "rt_acr_wake_sleeping_peer", WSym]]]]]]]], ['store-rel', i64, ['i64->ptr', WSym], 0, 0]], ['if', ['!=', cl_batch, 0], ['let', [[cl_cur2, i64, [load, i64, ['i64->ptr', cl_batch], 56]], [cl_dr2, i64, 0]], [store, i64, ['i64->ptr', cl_batch], 56, 0], ['set!', ActSym, cl_batch], [store, i64, ['i64->ptr', cl_batch], 16, 1], [while, ['!=', cl_cur2, 0], ['let', [[cl_nx2, i64, [load, i64, ['i64->ptr', cl_cur2], 56]]], [store, i64, ['i64->ptr', cl_cur2], 56, 0], [storex, i64, ['i64->ptr', ['+', TcSym, 128128]], ['and', ['+', cl_b, cl_dr2], 255], 8, 0, cl_cur2], ['set!', cl_dr2, ['+', cl_dr2, 1]], ['set!', cl_cur2, cl_nx2]]], ['if', ['>', cl_dr2, 0], ['let', [[cl_nb2, i64, ['+', cl_b, cl_dr2]]], [store, i64, ['i64->ptr', ['+', TcSym, 128064]], 0, cl_nb2], ['store-rel', i64, ['i64->ptr', ['+', TcSym, 128000]], 0, cl_nb2], [fence], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['call-void', "rt_acr_wake_sleeping_peer", WSym]]]]]]].

%% Build an Alien-S lock-free Split Chase-Lev steal loop from victim's public [CL_TOP .. CL_SPLIT) into thief w
%% (zero victim.lock, zero w.lock). Steals up to clamp(v_cl / 2, 1, 16) actors via single-element cas(CL_TOP, t, t+1).
xa_acr_cl_steal_victim_form(WSym, WidSym, VictimSym, VStcSym, VClSym, SnapSym) ->
    ['let*', [[cl_want, i64, [shr, VClSym, 1]], [cl_lim, i64, ['if', ['<', cl_want, 1], 1, ['if', ['>', cl_want, 16], 16, cl_want]]], [cl_got, i64, 0], [cl_fail, i64, 0], [cl_first, i64, 0]], [while, ['and', ['<', cl_got, cl_lim], ['<', cl_fail, 3]], ['let', [[cl_st, i64, ['load-acq', i64, ['i64->ptr', ['+', VStcSym, 127936]], 0]]], [fence], ['let', [[cl_ss, i64, ['load-acq', i64, ['i64->ptr', ['+', VStcSym, 128000]], 0]]], ['if', ['>=', cl_st, cl_ss], [break]], ['let', [[cl_sa, i64, [loadx, i64, ['i64->ptr', ['+', VStcSym, 128128]], ['and', cl_st, 255], 8, 0]]], ['let-mv', [['_cl_so', i64], [cl_sok, b1]], [cas, i64, ['i64->ptr', ['+', VStcSym, 127936]], 0, cl_st, ['+', cl_st, 1]], ['if', cl_sok, [progn, ['set!', cl_fail, 0], [xadd, i64, ['i64->ptr', ['+', VStcSym, 127944]], 0, 1], ['store-rel', i64, ['i64->ptr', cl_sa], 8, WidSym], [store, i64, ['i64->ptr', cl_sa], 56, 0], ['if', ['==', cl_first, 0], [progn, [store, i64, ['i64->ptr', cl_sa], 16, 1], ['set!', cl_first, cl_sa]], [progn, [store, i64, ['i64->ptr', cl_sa], 16, 0], xa_acr_cl_push_pub_form(WSym, cl_sa, nil)]], ['set!', cl_got, ['+', cl_got, 1]]], ['set!', cl_fail, ['+', cl_fail, 1]]]]]]]], ['if', ['!=', cl_first, 0], [progn, [store, i64, ['i64->ptr', SnapSym], 8, 0], ['let', [[cl_ldp, i64, ['+', [load, i64, ['i64->ptr', WSym], 48], 127576]]], [store, i64, ['i64->ptr', cl_ldp], 0, ['+', [load, i64, ['i64->ptr', cl_ldp], 0], cl_got]]], ['if', ['>', cl_got, 1], ['call-void', "rt_acr_wake_sleeping_peer", WSym], ['if', ['and', ['>', VClSym, cl_got], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0]], ['call-void', "rt_acr_signal_sleeping_peer", WSym]]], [ret, cl_first]]]].

%% Build the direct act -> next switch body inside rt_acr_park_wait_io (caller holds w.lock and verified
%% next != 0, next != act, next+24 != 0, next+32 != 0, act+216 == 0). Releases w.lock on resume via w+96 = w - 64.
xa_acr_cl_park_io_switch_form() ->
    [
        'let',
        [[ntc, i64, [load, i64, ['i64->ptr', next], 32]]],
        [store, i64, ['i64->ptr', act], 16, 5],
        [store, i64, ['i64->ptr', act], 120, ['+', [load, i64, ['i64->ptr', act], 120], 1]],
        [store, i64, ['i64->ptr', act], 128, 0],
        [store, i64, ['i64->ptr', ['+', ntc, 122896]], 0, w],
        [store, i64, ['i64->ptr', next], 16, 1],
        [store, i64, ['i64->ptr', ['+', ntc, 122912]], 0, 0],
        [store, i64, ['i64->ptr', ['+', ntc, 122928]], 0, 0],
        [
            store,
            i64,
            ['i64->ptr', ['+', ntc, 122880]],
            0,
            [
                'if',
                ['==', ['load-acq', i64, ['i64->ptr', next], 192], 2],
                0,
                ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slice_budget"]], 0]
            ]
        ],
        [store, i64, ['i64->ptr', w], 88, next],
        [store, i64, ['i64->ptr', w], 96, ['-', w, 64]],
        ['store-rel', i64, ['i64->ptr', w], 120, ['+', streak, 1]],
        ['set!', handed, 1],
        ['call-void', "rt_acr_ctx_switch", ['+', act, 24], [load, i64, ['i64->ptr', next], 24], ntc],
        [
            'let',
            [[w2, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
            [
                'if',
                ['!=', w2, 0],
                [
                    'let',
                    [[prev, i64, [load, i64, ['i64->ptr', w2], 96]]],
                    [
                        'if',
                        ['!=', prev, 0],
                        [progn, [store, i64, ['i64->ptr', w2], 96, 0], ['store-rel', i64, ['i64->ptr', prev], 64, 0]]
                    ]
                ]
            ]
        ]
    ].

%% Build the direct actor -> actor I/O handoff + empty-queue inline non-blocking epoll shard poll for rt_acr_park_wait_io.
%% Allows up to 63 consecutive direct handoffs when the worker has no active actor timers (15 when timers exist).
%% When local queues (w+8, w+80, Split Chase-Lev) are all empty, polls the own shard with take_first=1 so the first
%% woken actor switches directly without a push/pop round-trip on w+8 or a peer-wake fence on single-event batches.
xa_acr_cl_park_io_handoff_form() ->
    ['let*', [[stc, i64, [load, i64, ['i64->ptr', w], 48]], [th0, i64, ['load-acq', i64, ['i64->ptr', w], 24]], [slim, i64, ['if', ['or', ['!=', [load, i64, ['i64->ptr', ['+', stc, 126472]], 0], 0], ['and', ['!=', th0, 0], ['!=', ['load-acq', i64, ['i64->ptr', th0], 0], 0]]], 15, ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', w], 80], 0], ['==', ['load-acq', i64, ['i64->ptr', ['+', stc, 130304]], 0], 0]], 127, 63]]]], ['if', ['and', ['==', [load, i64, ['i64->ptr', w], 184], 0], ['<', streak, slim], ['==', [load, i64, ['i64->ptr', act], 144], 0]], [progn, [impl, ['acr-no-reactor', [progn]], [portable, ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', w], 8], 0], ['==', ['load-acq', i64, ['i64->ptr', w], 80], 0], ['==', ['load-acq', i64, ['i64->ptr', ['+', stc, 130304]], 0], 0], ['==', ['load-acq', i64, ['i64->ptr', act], 192], 0], ['<=', [load, i64, ['i64->ptr', ['+', stc, 128064]], 0], [load, i64, ['i64->ptr', ['+', stc, 128072]], 0]], ['!=', [call, "rt_acr_reactor_shard_has_waiters", w], 0]], [progn, [store, i64, ['i64->ptr', oa_p], 0, 0], ['call-void', "rt_acr_reactor_poll_shard", w, 0, 0, 1, oa_p], ['let', [[next, i64, [load, i64, ['i64->ptr', oa_p], 0]]], ['if', ['!=', next, 0], ['if', ['and', ['!=', next, act], ['==', ['load-acq', i64, ['i64->ptr', act], 216], 0], ['!=', [load, i64, ['i64->ptr', next], 24], 0], ['!=', [load, i64, ['i64->ptr', next], 32], 0]], [progn, ['if', ['!=', [xchg, i64, ['i64->ptr', w], 0, 1], 0], ['call-void', "rt_spin_lock", w]], ['if', ['!=', ['load-acq', i64, ['i64->ptr', act], 216], 0], [progn, [store, i64, ['i64->ptr', next], 16, 0], ['call-void', "rt_acr_runq_push_locked", w, next], ['store-rel', i64, ['i64->ptr', w], 0, 0], [continue]]], xa_acr_cl_park_io_switch_form()], [progn, ['if', ['!=', [xchg, i64, ['i64->ptr', w], 0, 1], 0], ['call-void', "rt_spin_lock", w]], [store, i64, ['i64->ptr', next], 16, 0], ['call-void', "rt_acr_runq_push_locked", w, next], ['store-rel', i64, ['i64->ptr', w], 0, 0], ['if', ['!=', ['load-acq', i64, ['i64->ptr', act], 216], 0], [continue]]]], [progn, ['if', ['!=', ['load-acq', i64, ['i64->ptr', act], 216], 0], [continue]], ['if', ['==', ['load-acq', i64, ['i64->ptr', w], 8], 0], [store, i64, ['i64->ptr', ['+', stc, 128080]], 0, 1]]]]]]]]], ['if', ['and', ['==', handed, 0], ['!=', ['load-acq', i64, ['i64->ptr', w], 8], 0]], [progn, ['if', ['!=', [xchg, i64, ['i64->ptr', w], 0, 1], 0], ['call-void', "rt_spin_lock", w]], ['if', ['!=', ['load-acq', i64, ['i64->ptr', act], 216], 0], [progn, ['store-rel', i64, ['i64->ptr', w], 0, 0], [continue]]], ['let', [[next, i64, [load, i64, ['i64->ptr', w], 8]]], ['if', ['and', ['!=', next, 0], ['!=', next, act], ['!=', [load, i64, ['i64->ptr', next], 24], 0], ['!=', [load, i64, ['i64->ptr', next], 32], 0]], ['let', [[nxt, i64, [load, i64, ['i64->ptr', next], 56]], [ql_d, i64, ['-', [load, i64, ['i64->ptr', w], 152], 1]]], [store, i64, ['i64->ptr', next], 56, 0], [store, i64, ['i64->ptr', w], 8, nxt], [store, i64, ['i64->ptr', w], 152, ql_d], ['if', ['==', ql_d, 0], ['if', ['and', ['<=', ['load-acq', i64, ['i64->ptr', ['+', stc, 128064]], 0], ['load-acq', i64, ['i64->ptr', ['+', stc, 127936]], 0]], ['==', ['load-acq', i64, ['i64->ptr', ['+', stc, 130304]], 0], 0]], [xadd, i64, ['i64->ptr', w], 160, 1]]], ['if', ['==', nxt, 0], [store, i64, ['i64->ptr', w], 16, 0]], xa_acr_cl_park_io_switch_form()], ['call-void', "rt_spin_unlock", w]]]]], ['if', ['and', ['==', handed, 0], ['>', [load, i64, ['i64->ptr', ['+', stc, 128064]], 0], [load, i64, ['i64->ptr', ['+', stc, 128072]], 0]]], ['let', [[next, i64, 0]], xa_acr_cl_pop_top_form(w, next), ['if', ['!=', next, 0], ['if', ['and', ['!=', next, act], ['!=', [load, i64, ['i64->ptr', next], 24], 0], ['!=', [load, i64, ['i64->ptr', next], 32], 0]], [progn, ['if', ['!=', [xchg, i64, ['i64->ptr', w], 0, 1], 0], ['call-void', "rt_spin_lock", w]], ['if', ['!=', ['load-acq', i64, ['i64->ptr', act], 216], 0], [progn, xa_acr_cl_push_form(w, next, true), ['store-rel', i64, ['i64->ptr', w], 0, 0], [continue]]], xa_acr_cl_park_io_switch_form()], xa_acr_cl_push_form(w, next, nil)]]]]]]].

%% Construct the combined ACR runtime + dirty I/O + epoll reactor + par manifest for x86-64 compilation.
% local
xa_acr_c_full_manifest() ->
    xa_acr_c_full_manifest_r15(nil).

%% Build the x86-64 ACR manifest; r15-p selects the tc-r15 (x86-64 Android) context switch and poll, which never
%% touch %gs, FSGSBASE or arch_prctl, in place of the GS-based Linux ones, and the Android reactor stubs (io_uring and
%% epoll_pwait2 return -ENOSYS without a syscall).
% local
xa_acr_c_full_manifest_r15(R15P) ->
    AllForms = xa_append_fast(
        xa_acr_rt_forms(),
        xa_append_fast(
            xa_acr_dio_forms(),
            xa_append_fast(xa_acr_reactor_forms(), xa_append_fast(xa_acr_par_forms(), xa_acr_lib_forms()))
        )
    ),
    AllSigs = xa_append_fast(
        xa_acr_rt_expected_sigs(),
        xa_append_fast(
            xa_acr_dio_expected_sigs(),
            xa_append_fast(
                xa_acr_reactor_expected_sigs(),
                xa_append_fast(xa_acr_par_expected_sigs(), xa_acr_lib_expected_sigs())
            )
        )
    ),
    AllAsm = xa_append_fast(
        xa_acr_c_patch_switch_ir(
            case al_truthy(R15P) of
                true -> xa_acr_rt_asm_ir_r15();
                false -> xa_acr_rt_asm_ir()
            end
        ),
        case al_truthy(R15P) of
            true -> xa_acr_reactor_x64_asm_ir_android();
            false -> xa_acr_reactor_x64_asm_ir()
        end
    ),
    AllRoots = xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(true)),
    AllData = xa_append_fast(
        xa_acr_rt_data_ir(),
        xa_append_fast(
            xa_acr_dio_data_ir(),
            xa_append_fast(
                xa_acr_reactor_data_ir(),
                xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
            )
        )
    ),
    AllDlbls = xa_append_fast(
        xa_acr_rt_data_labels(),
        xa_append_fast(
            xa_acr_dio_data_labels(),
            xa_append_fast(
                xa_acr_reactor_data_labels(),
                xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
            )
        )
    ),
    AllRelocs = xa_append_fast(
        xa_acr_rt_reloc_targets(),
        xa_append_fast(
            xa_acr_dio_reloc_targets(),
            xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
        )
    ),
    xa_acr_mk_manifest(
        "xa_acr_runtime_dio_reactor_par",
        AllForms,
        AllSigs,
        nil,
        AllAsm,
        AllRoots,
        AllData,
        AllDlbls,
        AllRelocs
    ).

%% ACR front half honoring `--caps` (caps-str, "all" when unrestricted), `--check-contracts` and `-g` (dbg: the module's
%% `:dbg` value). Default options take `xa-acr-front` unchanged (byte-identical builds); otherwise the module is
%% prepared with the static capability check and contract flags, flagged `:dbg`, and runs the canonical front half.
% !caps: (!jit !io !try)
xa_acr_front_opts(Forms, O2P, PreemptP, JitMsg, CapsStr, Contracts, Dbg) ->
    case ((CapsStr =:= "all") andalso
        (Contracts =:= nil orelse Contracts =:= []) andalso
        (Dbg =:= nil orelse Dbg =:= [])) of
        true -> xa_acr_front(Forms, O2P, PreemptP, JitMsg);
        false ->
            Cmod00 = xa_air_prep_cmod_opts(Forms, CapsStr, true, nil, true, O2P, Contracts, nil, true),
            Cmod01 = case (Dbg =:= nil orelse Dbg =:= []) of
                true -> Cmod00;
                false -> xa_cmod_upd(Cmod00, ':dbg', Dbg)
            end,
            Cmod0 = case al_truthy(PreemptP) of
                true -> xa_cmod_with_acr_preempt(Cmod01);
                false -> Cmod01
            end,
            TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
            NF0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(Cmod0)) + xa_list_len(xa_cmod_xcmtops(Cmod0)))),
            ParP = (al_null(xa_cmod_sandbox_p(Cmod0)) andalso
                al_null(xa_cmod_caps(Cmod0)) andalso
                (NF0 >= 160) andalso
                al_null(xa_air_wproof_module_proposals_p(Cmod0))),
            Lw = xa_acr_c_front_lower(Cmod0, TopFn, xa_air_build_fn_lbl_map(Cmod0, TopFn), ParP),
            Cmod0b = al_nth(1, Lw),
            Lmod = al_nth(3, Lw),
            case al_truthy(xa_air_rt_mod_uses_jit_p(Lmod)) of
                true -> error(JitMsg);
                false ->
                    Pr = xa_acr_audit_and_rewrite_mod(Lmod, Cmod0b, xa_air_rt_collect_bclo_refs(Lmod, Cmod0b), PreemptP),
                    [TopFn, al_nth(0, Lw), Cmod0b, al_nth(2, Lw), al_nth(0, Pr), al_nth(1, Pr), al_nth(2, Pr)]
            end
    end.

%% Lowering step of the canonical ACR front half (`xa-acr-front`'s replay path): the 8-chunk parallel lowering for
%% parallel-size programs (par-p) or whole-module lowering plus AIR optimization; returns (fn-lbl-map cmod0b data-map
%% lmod).
% local
xa_acr_c_front_lower(Cmod0, TopFn, FnLblMap0, ParP) ->
    case al_truthy(ParP) of
        true ->
            Sr = xa_air_l_scan_cmod(Cmod0, TopFn, nil),
            case al_truthy(xa_air_err_p(Sr)) of
                true -> error(al_cdr(Sr));
                false ->
                    Defs = al_nth(1, al_cdr(Sr)),
                    NDefs = xa_list_len(Defs),
                    Tasks = xa_air_split_chunks_loop(
                        Defs,
                        0,
                        8,
                        al_div(NDefs, 8),
                        al_mod(NDefs, 8),
                        0,
                        1000000,
                        al_nth(0, al_cdr(Sr)),
                        TopFn,
                        xa_air_l_cmod_pure_clo_p(Cmod0, true),
                        nil,
                        nil,
                        nil
                    ),
                    Mpr = xa_air_merge_lower_chunks(pmap_vec('xa-air-m4b-par-vhl-chunk', Tasks), 0, nil, nil),
                    Lfuncs = al_car(Mpr),
                    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
                    [
                        FnLblMap,
                        xa_air_emit_lam_clos(Lfuncs, FnLblMap, TopFn, Cmod0),
                        xa_air_build_data_map_loop(al_cdr(Mpr), #{}),
                        xa_air_mk_mod("module", al_cdr(Mpr), Lfuncs, ["target-independent"])
                    ]
            end;
        false ->
            Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["module", true, nil]),
            Hmod = case al_truthy(xa_air_err_p(Lr)) of
                true -> error(al_cdr(Lr));
                false -> al_cdr(Lr)
            end,
            Lmod = xa_air_opt_compile_hmod(nil, Hmod),
            Lfuncs_1 = xa_air_mod_funcs(Lmod),
            FnLblMap_1 = xa_air_reg_lifted_lams_loop(Lfuncs_1, FnLblMap0, 0),
            [
                FnLblMap_1,
                xa_air_emit_lam_clos(Lfuncs_1, FnLblMap_1, TopFn, Cmod0),
                xa_air_build_data_map_loop(xa_air_mod_data(Hmod), #{}),
                Lmod
            ]
    end.

%% Route rt_gc_entry's call from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
% local
xa_acr_c_gc_run_gate_x64(Ir, Seen, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> case al_truthy(Seen) of
            true -> lists:reverse(Acc);
            false -> error("acr-compile: rt_gc_entry call to rt_gc_run missing")
        end;
        false -> case ((al_car(Ir) =:= [9, "rt_gc_run"]) orelse (al_car(Ir) =:= ["call", "rt_gc_run"])) of
            true -> xa_acr_c_gc_run_gate_x64(al_cdr(Ir), true, al_cons([al_car(al_car(Ir)), "rt_acr_gc_run"], Acc));
            false -> xa_acr_c_gc_run_gate_x64(al_cdr(Ir), Seen, al_cons(al_car(Ir), Acc))
        end
    end.

%% Link the shaken stock runtime for an x86-64 ACR ELF, routing rt_gc_entry to ACR's pooled rt_acr_gc_run.
% local
xa_acr_c_stage2_rt(URefs, Cmod0b, BcloRefs0) ->
    BcloTbl = xa_air_rt_bclo_table(),
    Index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts()),
    Raw = xa_air_m4b_select_rt_raw_prep(URefs, Cmod0b, nil, BcloRefs0, nil, BcloTbl, Index, nil, nil),
    RtData = al_nth(0, Raw),
    RtRforms = al_nth(1, Raw),
    RtFnLblMap = al_nth(3, Raw),
    CliMainP = xa_air_m4b_main_export_p(Cmod0b),
    Tramp = xa_acr_c_gc_run_gate_x64(xa_air_m4b_trampoline_ir_opts(CliMainP), nil, nil),
    Sst1a = xa_stream_add_ir(Tramp, 4194304, xa_stream_new(xa_elf_code_off(), nil)),
    Stubs = xa_air_m4b_nonjit_stubs_ir(al_nth(4, Raw)),
    Sst1 = case (Stubs =:= nil orelse Stubs =:= []) of
        true -> Sst1a;
        false -> xa_stream_add_ir(Stubs, 4194304, Sst1a)
    end,
    Rpr = xa_air_par_lower_compile_rt(
        RtRforms,
        "x86-64",
        al_nth(2, Raw),
        BcloTbl,
        RtData,
        RtFnLblMap,
        nil,
        Cmod0b,
        Sst1,
        Index
    ),
    BcloRefs = xa_air_m4b_merge_bclos(
        BcloRefs0,
        xa_air_rt_bclo_refs_from_fn_lists(al_nth(2, Rpr), RtData, nil, BcloTbl)
    ),
    [al_nth(0, Rpr), al_nth(1, Rpr), BcloRefs].

%% Compile user forms with the bundled ACR green-actor runtime into a packed static ELF64 binary.
%% Runs the shared ACR front half (stage 1, fail-closed JIT-host rejection, audit/rewrite + preemption poll pass),
%% live-lowers only the reachable routines of the validated ACR runtime manifest, tree-shakes stock runtime via
%% merged refs, verifies every user function post-RA CFG when preempt-p is truthy, and emits extended static .data.
%% caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-finish-elf` capture.
% local
% !caps: (!jit !io !try)
xa_acr_compile_user_forms(Forms, O2P, PreemptP, CapsStr, Contracts, Dbg) ->
    Fr = xa_acr_front_opts(
        Forms,
        O2P,
        PreemptP,
        "acr-compile: JIT-host compilation is not supported by the ACR runtime",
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
    Man = xa_acr_c_full_manifest(),
    Manifest = xa_acr_prepare_manifest(Man),
    StockRaw = al_cdr(Manifest),
    Vr = al_car(Manifest),
    case (not al_truthy(xa_acr_ok_p(Vr))) of
        true -> error(al_cdr(Vr));
        false -> case (not al_null(xa_acr_man_bridge_map(Man))) of
            true -> error("acr-compile: unexpected bridge-map in bundled ACR runtime manifest");
            false -> Vv = al_cdr(Vr),
            OptData = al_nth(0, Vv),
            OptRforms0 = al_nth(1, Vv),
            OptSigs = al_nth(2, Vv),
            OptLbls = al_nth(3, Vv),
            AsmNorm = al_nth(4, Vv),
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
            AsmOptRefs = xa_acr_scan_x64_asm_refs(AsmNorm, nil),
            Shaken = xa_acr_shake_opt_bundle(OptRforms0, DataNorm0, AsmOptRefs, OptUserRefs, FnLblMap, "x86-64"),
            OptRforms = al_nth(0, Shaken),
            DataNorm = al_nth(1, Shaken),
            MergedSigs = xa_acr_merge_map(OptSigs, al_nth(2, StockRaw)),
            MergedLbls = xa_acr_merge_map(OptLbls, al_nth(3, StockRaw)),
            OptFns0 = xa_air_rt_lower_routines(OptRforms, al_nth(3, Shaken), MergedSigs),
            OptFns = xa_air_l_fix_effects_opts(OptFns0, true),
            _AsmOk = xa_acr_c_check_asm_calls(OptFns, xa_acr_man_asm_roots(Man)),
            OptLmod = xa_air_mk_mod(xa_acr_man_name(Man), OptData, OptFns, ["privileged"]),
            Ver = xa_acr_verify_mod_par(OptLmod, true),
            case al_null(al_nth(0, Ver)) of
                true -> error(("acr-compile: optional AIR verification failed: " ++ xa_be_x64_join_errs(al_nth(1, Ver))));
                false ->
                    URefs1 = xa_acr_drop_stash_refs(xa_air_rt_shake_scan_mod_fns(OptFns, URefs0), nil),
                    AsmRefs = xa_acr_rt_stock_asm_refs(),
                    URefs = case (AsmRefs =:= nil orelse AsmRefs =:= []) of
                        true -> URefs1;
                        false -> xa_append_fast(AsmRefs, URefs1)
                    end,
                    S2 = xa_acr_c_stage2_rt(URefs, Cmod0b, BcloRefs1),
                    Cmod0d = al_nth(0, S2),
                    Sst2 = al_nth(1, S2),
                    BcloRefs = al_nth(2, S2),
                    OptDm = xa_be_x64_build_data_map_loop(OptData, #{}),
                    Opr = xa_acr_c_compile_opt_fns(OptFns, OptData, MergedLbls, OptDm, Cmod0d, Sst2),
                    CmodOpt = xa_cmod_upd(al_car(Opr), ':code', nil),
                    SstOpt0 = al_cdr(Opr),
                    StIr0 = case al_truthy(HasStPut) of
                        true -> xa_norm_insts([["label", "rt_b_recv_stash_put"], ["jmp", "rt_acr_recv_stash_put"]]);
                        false -> nil
                    end,
                    StIr = case al_truthy(HasStTake) of
                        true ->
                            xa_append_fast(
                                StIr0,
                                xa_norm_insts([["label", "rt_b_recv_stash_take"], ["jmp", "rt_acr_recv_stash_take"]])
                            );
                        false -> StIr0
                    end,
                    AsmLive = xa_append_fast(StIr, xa_acr_shake_asm(AsmNorm, 0, Shaken)),
                    SstOpt = case (AsmLive =:= nil orelse AsmLive =:= []) of
                        true -> SstOpt0;
                        false -> xa_stream_add_ir(AsmLive, 4194304, SstOpt0)
                    end,
                    FSp = xa_air_split_top_fn(UserLfuncs, TopFn, xa_cmod_xcmfuns(CmodOpt), nil, nil),
                    Fpr = xa_acr_c_compile_user_fns(
                        al_car(FSp),
                        xa_air_mod_data(Lmod1),
                        FnLblMap,
                        DataMap,
                        CmodOpt,
                        O2P,
                        PreemptP,
                        SstOpt,
                        0
                    ),
                    Cmod1 = xa_cmod_upd(al_nth(0, Fpr), ':code', nil),
                    Sst3 = al_nth(1, Fpr),
                    Tpr = xa_acr_c_compile_top_fns(
                        al_cdr(FSp),
                        FnLblMap,
                        DataMap,
                        Cmod1,
                        O2P,
                        PreemptP,
                        xa_air_ra_target_x64(),
                        nil,
                        al_nth(2, Fpr)
                    ),
                    Ipr = xa_air_m4b_compile_init_program(al_nth(0, Tpr), TopFn, Sst3),
                    Modf = al_car(Ipr),
                    Sstf = xa_air_stream_irs(al_nth(1, Tpr), al_cdr(Ipr)),
                    BcloRefsF = xa_air_m4b_merge_bclos(BcloRefs, xa_air_rt_collect_bclo_refs(nil, Modf)),
                    Rtdata0 = xa_air_m4b_rt_data_opts(BcloRefsF, nil),
                    Mf = al_nth(2, Tpr),
                    DataSplit = xa_acr_uring_split_data(DataNorm),
                    Rtdata = xa_append_fast(
                        Rtdata0,
                        al_cons([xa_op_id("align8")], xa_acr_c_patch_max_frame(al_car(DataSplit), Mf, nil))
                    ),
                    Udata = xa_append_fast(xa_build_user_data(Modf), al_cdr(DataSplit)),
                    xa_dwarf_finish_elf(Modf, Sstf, Rtdata, Udata, nil)
            end
        end
    end.

%% Return the --acr --lib joinable-thread start wrapper and never-unmapped chunk ledger routines.
% local
xa_acr_lib_thread_routines() ->
    [
        [
            routine,
            "rt_acr_lib_spawn_tc",
            [[entry, i64], [arg, i64], [tc, i64], [out_tid, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'acr-lib',
                    [
                        'let',
                        [
                            [lk, i64, ['sym-addr', "acr_lib_thr_lock"]],
                            [tp, i64, ['sym-addr', "acr_lib_thr_tab"]],
                            [np, i64, ['sym-addr', "acr_lib_thr_n"]]
                        ],
                        ['call-void', "rt_spin_lock", lk],
                        [
                            'let',
                            [[tab, i64, [load, i64, ['i64->ptr', tp], 0]], [n, i64, [load, i64, ['i64->ptr', np], 0]]],
                            [
                                'if',
                                ['==', tab, 0],
                                [
                                    progn,
                                    ['set!', tab, [call, "rt_pal_mmap_anon_raw", 8192]],
                                    [
                                        'if',
                                        ['or', ['<=', tab, 0], ['u>', tab, -4096]],
                                        [progn, ['call-void', "rt_spin_unlock", lk], [ret, -12]]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', tp], 0, tab]
                                ]
                            ],
                            ['if', ['>=', n, 512], [progn, ['call-void', "rt_spin_unlock", lk], [ret, -11]]],
                            [
                                'let',
                                [[rc, i64, [call, "rt_pal_thread_spawn_tc_opts", entry, arg, tc, out_tid, 1, 0]]],
                                ['if', ['<', rc, 0], [progn, ['call-void', "rt_spin_unlock", lk], [ret, rc]]],
                                [store, i64, ['i64->ptr', ['+', tab, [shl, n, 4]]], 0, [load, i64, ['i64->ptr', out_tid], 0]],
                                [store, i64, ['i64->ptr', ['+', tab, [shl, n, 4]]], 8, tc],
                                ['store-rel', i64, ['i64->ptr', np], 0, ['+', n, 1]],
                                ['call-void', "rt_spin_unlock", lk],
                                [ret, 0]
                            ]
                        ]
                    ]
                ],
                [portable, [tailcall, "rt_pal_thread_spawn_tc", entry, arg, tc, out_tid]]
            ]
        ],
        [
            routine,
            "rt_acr_lib_thr_forget",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'acr-lib',
                    [
                        'let',
                        [
                            [tc, i64, ['tc-load', base]],
                            [lk, i64, ['sym-addr', "acr_lib_thr_lock"]],
                            [tab, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_lib_thr_tab"]], 0]],
                            [np, i64, ['sym-addr', "acr_lib_thr_n"]],
                            [i, i64, 0]
                        ],
                        ['call-void', "rt_spin_lock", lk],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', np], 0]]],
                            [
                                while,
                                ['<', i, n],
                                [
                                    'if',
                                    ['==', [load, i64, ['i64->ptr', ['+', tab, [shl, i, 4]]], 8], tc],
                                    [
                                        progn,
                                        [
                                            store,
                                            i64,
                                            ['i64->ptr', ['+', tab, [shl, i, 4]]],
                                            0,
                                            [load, i64, ['i64->ptr', ['+', tab, [shl, ['-', n, 1], 4]]], 0]
                                        ],
                                        [
                                            store,
                                            i64,
                                            ['i64->ptr', ['+', tab, [shl, i, 4]]],
                                            8,
                                            [load, i64, ['i64->ptr', ['+', tab, [shl, ['-', n, 1], 4]]], 8]
                                        ],
                                        ['store-rel', i64, ['i64->ptr', np], 0, ['-', n, 1]],
                                        [break]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", lk],
                        ['call-ext-raw-void', "pthread_detach", 0, ['call-ext-raw', "pthread_self", 0]],
                        [ret]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_acr_lib_track",
            [[addr, i64], [len, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'acr-lib',
                    [
                        'let',
                        [[lk, i64, ['sym-addr', "acr_lib_thr_lock"]], [hp, i64, ['sym-addr', "acr_lib_map_tab"]]],
                        ['call-void', "rt_spin_lock", lk],
                        [
                            'let',
                            [[pg, i64, [load, i64, ['i64->ptr', hp], 0]]],
                            [
                                'if',
                                ['or', ['==', pg, 0], ['>=', [load, i64, ['i64->ptr', pg], 8], 255]],
                                [
                                    'let',
                                    [[nb, i64, [call, "rt_pal_mmap_anon_raw", 4096]]],
                                    [
                                        'if',
                                        ['or', ['<=', nb, 0], ['u>', nb, -4096]],
                                        [progn, ['call-void', "rt_spin_unlock", lk], [ret]]
                                    ],
                                    [store, i64, ['i64->ptr', nb], 0, pg],
                                    [store, i64, ['i64->ptr', hp], 0, nb],
                                    ['set!', pg, nb]
                                ]
                            ],
                            [
                                'let',
                                [[c, i64, [load, i64, ['i64->ptr', pg], 8]]],
                                [store, i64, ['i64->ptr', ['+', pg, [shl, c, 4]]], 16, addr],
                                [store, i64, ['i64->ptr', ['+', pg, [shl, c, 4]]], 24, len],
                                [store, i64, ['i64->ptr', pg], 8, ['+', c, 1]]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", lk],
                        [ret]
                    ]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Return the --acr --lib wakeup and stop/join routines: kick every idle ACR thread, then stop, join and free them.
% local
xa_acr_lib_stop_routines() ->
    [
        [
            routine,
            "rt_acr_lib_bump_wake",
            [[addr, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [xadd, i64, ['i64->ptr', addr], 0, 1],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[b, i64, ['+', ['sym-addr', "rt_pal_futex_table"], [shl, ['and', [shr, addr, 3], 63], 7]]]],
                        ['call-ext-raw-void', "pthread_mutex_lock", 0, b],
                        ['call-ext-raw-void', "pthread_cond_broadcast", 0, ['+', b, 64]],
                        ['call-ext-raw-void', "pthread_mutex_unlock", 0, b]
                    ]
                ],
                [portable, ['sys-void', futex, addr, 129, 2147483647, 0, 0, 0]]
            ],
            [ret]
        ],
        [
            routine,
            "rt_acr_lib_wake_all",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [
                    [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]],
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                    [shs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                    [nsh, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]],
                    [sbase, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_shard_base"]], 0]],
                    [ns, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nshards"]], 0]],
                    [one, i64, ['ptr->i64', [alloca, 32]]],
                    [i, i64, 0]
                ],
                [store, i64, ['i64->ptr', one], 0, 1],
                [
                    'if',
                    ['!=', warr, 0],
                    [
                        while,
                        ['<', i, nw],
                        ['call-void', "rt_acr_lib_bump_wake", ['+', ['+', warr, ['*', i, 192]], 32]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['set!', i, 0],
                [
                    'if',
                    ['!=', shs, 0],
                    [
                        while,
                        ['<', i, nsh],
                        [
                            'let',
                            [[ev, i64, [load, i64, ['i64->ptr', ['+', shs, [shl, i, 7]]], 16]]],
                            ['if', ['>=', ev, 0], ['sys-void', write, ev, one, 8]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['set!', i, 0],
                [
                    'if',
                    ['!=', sbase, 0],
                    [
                        while,
                        ['<', i, ns],
                        [
                            'let',
                            [[sb, i64, ['+', sbase, [shl, i, 7]]]],
                            [
                                impl,
                                [
                                    apple,
                                    [
                                        'let',
                                        [[kp, ptr, ['i64->ptr', one]]],
                                        [store, i64, kp, 0, 1],
                                        [store, i16, kp, 8, [trunc, i16, -10]],
                                        [store, i16, kp, 10, [trunc, i16, 0]],
                                        [store, i32, kp, 12, [trunc, i32, 16777216]],
                                        [store, i64, kp, 16, 0],
                                        [store, i64, kp, 24, 0],
                                        ['call-ext-raw-void', "kevent", 0, [load, i64, ['i64->ptr', sb], 8], one, 1, 0, 0, 0],
                                        [store, i64, kp, 0, 1]
                                    ]
                                ],
                                [
                                    portable,
                                    [
                                        'let',
                                        [[ev, i64, [load, i64, ['i64->ptr', sb], 16]]],
                                        ['if', ['>=', ev, 0], ['sys-void', write, ev, one, 8]]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['call-void', "rt_acr_lib_bump_wake", ['sym-addr', "acr_ctrl_q_futex"]],
                ['call-void', "rt_acr_lib_bump_wake", ['sym-addr', "acr_dio_q_futex"]],
                ['call-void', "rt_acr_lib_bump_wake", ['sym-addr', "acr_dio_fast_q_futex"]],
                [ret]
            ]
        ],
        [
            routine,
            "rt_acr_lib_stop_threads",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    'acr-lib',
                    [
                        'let',
                        [
                            [tab, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_lib_thr_tab"]], 0]],
                            [n, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_lib_thr_n"]], 0]],
                            [ts, i64, ['ptr->i64', [alloca, 16]]],
                            [waited, i64, 0],
                            [i, i64, 0]
                        ],
                        ['if', ['or', ['==', tab, 0], ['==', n, 0]], [ret, 0]],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_lib_stopping"]], 0, 1],
                        [fence],
                        [store, i64, ['i64->ptr', ts], 0, 0],
                        [store, i64, ['i64->ptr', ts], 8, 1000000],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [[live, i64, 0]],
                                ['set!', i, 0],
                                [
                                    while,
                                    ['<', i, n],
                                    [
                                        'if',
                                        [
                                            '==',
                                            [
                                                'load-acq',
                                                i64,
                                                ['i64->ptr', ['+', [load, i64, ['i64->ptr', ['+', tab, [shl, i, 4]]], 8], 192]],
                                                0
                                            ],
                                            0
                                        ],
                                        ['set!', live, ['+', live, 1]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                ['if', ['==', live, 0], [break]],
                                ['if', ['>=', waited, 5000], [ret, -1]],
                                ['if', ['==', ['and', waited, 15], 0], ['call-void', "rt_acr_lib_wake_all"]],
                                ['sys-void', nanosleep, ts, 0],
                                ['set!', waited, ['+', waited, 1]]
                            ]
                        ],
                        ['set!', i, 0],
                        [
                            while,
                            ['<', i, n],
                            [
                                'let*',
                                [[ep, i64, ['+', tab, [shl, i, 4]]], [tc, i64, [load, i64, ['i64->ptr', ep], 8]]],
                                ['call-ext-raw-void', "pthread_join", 0, [load, i64, ['i64->ptr', ep], 0], 0],
                                [
                                    'let',
                                    [[etc, i64, [load, i64, ['i64->ptr', ['+', tc, 124104]], 0]]],
                                    ['call-void', "rt_acr_lib_drain_cap_list", [load, i64, ['i64->ptr', ['+', tc, 127520]], 0]],
                                    [store, i64, ['i64->ptr', ['+', tc, 127520]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 127520]], 8, 0],
                                    ['call-void', "rt_acr_lib_drain_cap_list", [load, i64, ['i64->ptr', ['+', tc, 127600]], 0]],
                                    [store, i64, ['i64->ptr', ['+', tc, 127600]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 127600]], 8, 0],
                                    ['call-void', "rt_acr_lib_drain_old_mags", tc],
                                    ['call-void', "rt_acr_lib_drain_nur_mags", tc],
                                    ['call-void', "rt_acr_lib_zero_words", ['+', tc, 127616], 22],
                                    ['call-void', "rt_lib_tc_free", tc],
                                    ['if', ['!=', etc, 0], ['call-void', "rt_pal_munmap_raw", etc, 131072]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_lib_thr_n"]], 0, 0],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, -1]]
            ]
        ]
    ].

%% Return the --acr --lib reactor teardown routines: shards, fd tables, scratch regions, hazard pins and staging slabs.
% local
xa_acr_lib_free_reactor_routines() ->
    [
        [
            routine,
            "rt_acr_lib_free_shards",
            [[base, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[i, i64, 0]],
                ['if', ['==', base, 0], [ret]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [sb, i64, ['+', base, [shl, i, 7]]],
                            [ep, i64, [load, i64, ['i64->ptr', sb], 8]],
                            [ev, i64, [load, i64, ['i64->ptr', sb], 16]],
                            [hp, i64, [load, i64, ['i64->ptr', sb], 96]],
                            [cap, i64, [load, i64, ['i64->ptr', sb], 112]]
                        ],
                        ['if', ['>=', ep, 0], ['sys-void', close, ep]],
                        ['if', ['>=', ev, 0], ['sys-void', close, ev]],
                        ['if', ['and', ['!=', hp, 0], ['>', cap, 0]], ['call-void', "rt_pal_munmap_raw", hp, [shl, cap, 4]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_acr_lib_free_reactor",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [
                    [sbase, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_reactor_shard_base"]], 0]],
                    [shs, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                    [nsh, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]],
                    [fst, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]],
                    [tbl, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0]],
                    [rbufs, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tcp_rbufs"]], 0]],
                    [pins, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins_raw"]], 0]],
                    [i, i64, 0]
                ],
                [
                    'call-void',
                    "rt_acr_lib_free_shards",
                    sbase,
                    [load, i64, ['i64->ptr', ['sym-addr', "acr_reactor_nshards"]], 0]
                ],
                ['if', ['!=', sbase, 0], ['call-void', "rt_pal_munmap_raw", sbase, 4096]],
                ['call-void', "rt_acr_lib_free_shards", shs, nsh],
                [
                    'if',
                    ['!=', shs, 0],
                    ['call-void', "rt_pal_munmap_raw", shs, ['and', ['+', [shl, nsh, 7], 4095], -4096]]
                ],
                ['if', ['!=', fst, 0], ['call-void', "rt_pal_munmap_raw", fst, 67108864]],
                ['if', ['!=', rbufs, 0], ['call-void', "rt_pal_munmap_raw", rbufs, 50200576]],
                ['if', ['!=', pins, 0], ['call-void', "rt_pal_munmap_raw", pins, 16384]],
                [
                    'let',
                    [[ub, i64, ['sym-addr', "acr_udp_batch_cache"]], [us, i64, 0]],
                    [
                        while,
                        ['<', us, 4],
                        [
                            'let',
                            [[up, i64, [xchg, i64, ['i64->ptr', ['+', ub, [shl, us, 3]]], 0, 0]]],
                            ['if', ['!=', up, 0], ['call-void', "rt_pal_munmap_raw", up, 69632]]
                        ],
                        ['set!', us, ['+', us, 1]]
                    ]
                ],
                [
                    'if',
                    ['!=', tbl, 0],
                    [
                        'let*',
                        [
                            [hi0, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_hi"]], 0]],
                            [hi, i64, ['if', ['u>', hi0, 1048576], 1048576, hi0]]
                        ],
                        [
                            while,
                            ['<', i, hi],
                            [
                                'let*',
                                [
                                    [slot, i64, ['+', tbl, [shl, i, 6]]],
                                    [fd1, i64, ['and', [load, i64, ['i64->ptr', slot], 8], 2097151]]
                                ],
                                ['call-void', "rt_acr_upb_spill_drop", slot],
                                ['if', ['>', fd1, 0], ['sys-void', close, ['-', fd1, 1]]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['call-void', "rt_pal_munmap_raw", tbl, 67108864]
                    ]
                ],
                ['call-void', "rt_acr_upb_stg_drain"],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_upb_stg_cap"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_upb_stg_miss"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_shard_base"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nshards"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_hi"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_rbufs"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins_raw"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_ctrl_inited"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_inited"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_nworkers"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_inited"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_nworkers"]], 0, 0],
                [ret]
            ]
        ]
    ].

%% Return the --acr --lib scheduler and allocator teardown routines: word zeroer, magazine drains and sched free.
% local
xa_acr_lib_free_sched_routines() ->
    [
        [
            routine,
            "rt_acr_lib_zero_words",
            [[addr, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    ['store-rel', i64, ['i64->ptr', ['+', addr, [shl, i, 3]]], 0, 0],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_acr_lib_drain_cap_list",
            [[hd, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[pgz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]]],
                [
                    while,
                    ['!=', hd, 0],
                    [
                        'let',
                        [[nx, i64, [load, i64, ['i64->ptr', hd], 0]]],
                        ['call-void', "rt_pal_munmap_raw", hd, pgz],
                        ['set!', hd, nx]
                    ]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_acr_lib_drain_old_mags",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[b, i64, 0]],
                [
                    while,
                    ['<', b, 6],
                    [
                        'let*',
                        [
                            [mslot, i64, ['+', tc, ['+', 127792, [shl, b, 4]]]],
                            [hd, i64, [load, i64, ['i64->ptr', mslot], 0]],
                            [sz, i64, [shl, 65536, b]]
                        ],
                        [store, i64, ['i64->ptr', mslot], 0, 0],
                        [store, i64, ['i64->ptr', mslot], 8, 0],
                        [
                            while,
                            ['!=', hd, 0],
                            [
                                'let',
                                [[nx, i64, [load, i64, ['i64->ptr', hd], 0]]],
                                ['call-void', "rt_pal_munmap_raw", hd, sz],
                                ['set!', hd, nx]
                            ]
                        ]
                    ],
                    ['set!', b, ['+', b, 1]]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_acr_lib_drain_nur_mags",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[b, i64, 0]],
                [
                    while,
                    ['<', b, 4],
                    [
                        'let*',
                        [
                            [mslot, i64, ['+', tc, ['+', 130176, [shl, b, 4]]]],
                            [hd, i64, [load, i64, ['i64->ptr', mslot], 0]],
                            [sz, i64, [shl, 32768, b]]
                        ],
                        [store, i64, ['i64->ptr', mslot], 0, 0],
                        [store, i64, ['i64->ptr', mslot], 8, 0],
                        [
                            while,
                            ['!=', hd, 0],
                            [
                                'let',
                                [[nx, i64, [load, i64, ['i64->ptr', hd], 0]]],
                                ['call-void', "rt_pal_munmap_raw", hd, sz],
                                ['set!', hd, nx]
                            ]
                        ]
                    ],
                    ['set!', b, ['+', b, 1]]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_acr_lib_free_sched",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [
                    [warr, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]],
                    [nw, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                    [tbl, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tbl_ptr"]], 0]],
                    [cold, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_slab_cold_pages"]], 0]],
                    [pg, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_lib_map_tab"]], 0]],
                    [slab, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0]],
                    [i, i64, 0]
                ],
                [
                    'if',
                    ['!=', warr, 0],
                    [
                        progn,
                        [
                            while,
                            ['<', i, nw],
                            [
                                'let',
                                [[h, i64, [load, i64, ['i64->ptr', ['+', warr, ['*', i, 192]]], 24]]],
                                [
                                    'if',
                                    ['!=', h, 0],
                                    ['call-void', "rt_pal_munmap_raw", h, [shl, ['+', [load, i64, ['i64->ptr', h], 8], 1], 4]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['call-void', "rt_pal_munmap_raw", warr, ['and', ['+', ['*', nw, 192], 4095], -4096]]
                    ]
                ],
                ['if', ['!=', tbl, 0], ['call-void', "rt_pal_munmap_raw", tbl, 2113536]],
                [
                    while,
                    ['!=', cold, 0],
                    [
                        'let',
                        [[nx, i64, [load, i64, ['i64->ptr', cold], 0]]],
                        ['call-void', "rt_pal_munmap_raw", cold, 4096],
                        ['set!', cold, nx]
                    ]
                ],
                [
                    while,
                    ['!=', pg, 0],
                    [
                        'let',
                        [[nx, i64, [load, i64, ['i64->ptr', pg], 0]], [c, i64, [load, i64, ['i64->ptr', pg], 8]]],
                        ['set!', i, 0],
                        [
                            while,
                            ['<', i, c],
                            [
                                'let',
                                [[len, i64, [load, i64, ['i64->ptr', ['+', pg, [shl, i, 4]]], 24]]],
                                [
                                    'if',
                                    ['or', ['==', ['and', len, [shl, 1, 62]], 0], ['!=', slab, 0]],
                                    [
                                        'call-void',
                                        "rt_pal_munmap_raw",
                                        [load, i64, ['i64->ptr', ['+', pg, [shl, i, 4]]], 16],
                                        ['and', len, 4294967295]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['call-void', "rt_pal_munmap_raw", pg, 4096],
                        ['set!', pg, nx]
                    ]
                ],
                [
                    'call-void',
                    "rt_acr_lib_drain_cap_list",
                    [load, i64, ['i64->ptr', ['sym-addr', "acr_cap_free"]], 0]
                ],
                [
                    'let',
                    [[tab, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_lib_thr_tab"]], 0]]],
                    ['if', ['!=', tab, 0], ['call-void', "rt_pal_munmap_raw", tab, 8192]]
                ],
                ['call-void', "rt_acr_msg_pool_drain"],
                ['call-void', "rt_acr_old_pool_drain"],
                ['call-void', "rt_acr_nur_pool_drain"],
                [tailcall, "rt_acr_lib_reset_sched"]
            ]
        ]
    ].

%% Return the --acr --lib lifecycle routines: allocator reset and the shutdown preconditions.
% local
xa_acr_lib_gate_routines() ->
    [
        [
            routine,
            "rt_acr_lib_reset_sched",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['call-void', "rt_acr_lib_zero_words", ['sym-addr', "acr_cblk_free"], 32],
            ['call-void', "rt_acr_lib_zero_words", ['sym-addr', "acr_cblk_batches"], 32],
            ['call-void', "rt_acr_lib_zero_words", ['sym-addr', "acr_dimg_hints"], 64],
            ['call-void', "rt_acr_lib_zero_words", ['sym-addr', "acr_sleep_bits"], 32],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_lib_thr_tab"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_lib_thr_n"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_lib_map_tab"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tbl_ptr"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_desc_ptr"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_desc_end"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_desc_free"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_desc_batches"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_main_act"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_free"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_cur"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_end"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_batches"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_cold_pages"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_warm_count"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_growing"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_growing"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_act"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_trim_seen"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_trim_ns"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cap_act"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cap_trim_seen"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cap_trim_ns"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_sarg_free"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_sarg_ptr"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_sarg_end"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_sarg_batches"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_free"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_cur"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_batches"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_eff_cap"]], 0, 1024],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_glane_any"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_nur_grown"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cblk_ptr"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cblk_end"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_stpl_ptr"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_stpl_end"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_stpl_bytes"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_msg_cap"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_idle_spinner"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cap_free"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cap_cnt"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_lib_stopping"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_inited"]], 0, 0],
            [ret]
        ],
        [
            routine,
            "rt_acr_lib_precheck",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'if',
                ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_node_listen_claimed"]], 0], 0],
                [ret, -1]
            ],
            [
                'let',
                [[bk, i64, ['sym-addr', "rt_peer_buckets"]], [ts, i64, ['ptr->i64', [alloca, 16]]], [b, i64, 0]],
                [
                    while,
                    ['<', b, 256],
                    ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['+', bk, [shl, b, 3]]], 0], 0], [ret, -1]],
                    ['set!', b, ['+', b, 1]]
                ],
                [store, i64, ['i64->ptr', ts], 0, 0],
                [store, i64, ['i64->ptr', ts], 8, 1000000],
                ['set!', b, 0],
                [
                    while,
                    ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0], 0],
                    ['if', ['>=', b, 2000], [ret, -1]],
                    ['sys-void', nanosleep, ts, 0],
                    ['set!', b, ['+', b, 1]]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Return the --acr --lib teardown driver, liveness probe, failed-init rollback and the alien_lib_shutdown gate.
% local
xa_acr_lib_shutdown_routines() ->
    [
        [
            routine,
            "rt_acr_lib_teardown",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['!=', [call, "rt_acr_lib_precheck"], 0], [ret, -1]],
            ['if', ['!=', [call, "rt_acr_lib_stop_threads"], 0], [ret, -1]],
            ['if', ['!=', [call, "rt_lib_stop_threads"], 0], [ret, -1]],
            ['call-void', "rt_acr_lib_free_reactor"],
            ['call-void', "rt_acr_lib_free_sched"],
            [ret, 0]
        ],
        [
            routine,
            "rt_acr_lib_live_p",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[bk, i64, ['sym-addr', "rt_peer_buckets"]], [b, i64, 0]],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_lib_thr_n"]], 0], 0], [ret, 1]],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_inited"]], 0], 0], [ret, 1]],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0], [ret, 1]],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_ctrl_inited"]], 0], 0], [ret, 1]],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_inited"]], 0], 0], [ret, 1]],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_inited"]], 0], 0], [ret, 1]],
                [
                    'if',
                    ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_node_listen_claimed"]], 0], 0],
                    [ret, 1]
                ],
                [
                    while,
                    ['<', b, 256],
                    ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['+', bk, [shl, b, 3]]], 0], 0], [ret, 1]],
                    ['set!', b, ['+', b, 1]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_lib_init_rollback",
            [[itc, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    'acr-lib',
                    ['if', ['!=', [call, "rt_acr_lib_teardown"], 0], [ret, -3]],
                    ['if', ['!=', itc, 0], ['call-void', "rt_lib_tc_free", itc]],
                    ['call-void', "rt_lib_release_globals"],
                    [ret, -1]
                ],
                [portable, [ret, -1]]
            ]
        ],
        [
            routine,
            "rt_acr_lib_shutdown_poisoned",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 4],
            ['call-void', "rt_lib_lock_release"],
            [
                'let',
                [[rc, i64, [call, "rt_acr_lib_teardown"]]],
                ['call-void', "rt_lib_lock_acquire"],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -3],
                ['call-void', "rt_lib_lock_release"],
                ['if', ['!=', rc, 0], [ret, -1]],
                [tailcall, "rt_lib_shutdown"]
            ]
        ],
        [
            routine,
            "rt_acr_lib_shutdown",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [
                    'acr-lib',
                    ['call-void', "rt_lib_lock_acquire"],
                    [
                        'let',
                        [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]]],
                        ['if', ['==', st, -3], [tailcall, "rt_acr_lib_shutdown_poisoned"]],
                        [
                            'if',
                            ['!=', st, 1],
                            [
                                'let',
                                [[live, i64, [call, "rt_acr_lib_live_p"]]],
                                ['call-void', "rt_lib_lock_release"],
                                ['if', ['!=', live, 0], [ret, -1]],
                                [tailcall, "rt_lib_shutdown"]
                            ]
                        ],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_count"]], 0], 0],
                            [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]
                        ],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 3],
                        ['call-void', "rt_lib_lock_release"]
                    ],
                    [
                        'if',
                        ['!=', [call, "rt_acr_lib_precheck"], 0],
                        [
                            progn,
                            ['call-void', "rt_lib_lock_acquire"],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 1],
                            ['call-void', "rt_lib_lock_release"],
                            [ret, -1]
                        ]
                    ],
                    ['if', ['!=', [call, "rt_acr_lib_teardown"], 0], [ret, -1]],
                    ['call-void', "rt_lib_lock_acquire"],
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_count"]], 0], 0],
                        [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -2],
                    [
                        'call-ext-raw-void',
                        "pthread_key_delete",
                        0,
                        [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]
                    ],
                    ['call-void', "rt_lib_release_globals"],
                    ['call-void', "rt_lib_lock_release"],
                    [ret, 0]
                ],
                [portable, [tailcall, "rt_lib_shutdown"]]
            ]
        ]
    ].

%% Return every --acr --lib teardown routine (shaken out of non-library builds, which never reference them).
xa_acr_lib_forms() ->
    xa_append_fast(
        xa_acr_lib_thread_routines(),
        xa_append_fast(
            xa_acr_lib_stop_routines(),
            xa_append_fast(
                xa_acr_lib_free_reactor_routines(),
                xa_append_fast(
                    xa_acr_lib_free_sched_routines(),
                    xa_append_fast(xa_acr_lib_gate_routines(), xa_acr_lib_shutdown_routines())
                )
            )
        )
    ).

%% Return the exact signature allowlist matching xa-acr-lib-forms.
xa_acr_lib_expected_sigs() ->
    [
        ["rt_acr_lib_spawn_tc", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_lib_thr_forget", nil, nil],
        ["rt_acr_lib_track", ["i64", "i64"], nil],
        ["rt_acr_lib_bump_wake", ["i64"], nil],
        ["rt_acr_lib_wake_all", nil, nil],
        ["rt_acr_lib_stop_threads", nil, ["i64"]],
        ["rt_acr_lib_free_shards", ["i64", "i64"], nil],
        ["rt_acr_lib_free_reactor", nil, nil],
        ["rt_acr_lib_zero_words", ["i64", "i64"], nil],
        ["rt_acr_lib_drain_cap_list", ["i64"], nil],
        ["rt_acr_lib_drain_old_mags", ["i64"], nil],
        ["rt_acr_lib_drain_nur_mags", ["i64"], nil],
        ["rt_acr_lib_free_sched", nil, nil],
        ["rt_acr_lib_reset_sched", nil, nil],
        ["rt_acr_lib_precheck", nil, ["i64"]],
        ["rt_acr_lib_teardown", nil, ["i64"]],
        ["rt_acr_lib_live_p", nil, ["i64"]],
        ["rt_acr_lib_init_rollback", ["i64"], ["i64"]],
        ["rt_acr_lib_shutdown_poisoned", nil, ["i64"]],
        ["rt_acr_lib_shutdown", nil, ["i64"]]
    ].

%% Object td: x86-64-linux and aarch64-linux ACR objects use the tc-r15/pthread runtime; library objects lead with "acr-lib".
xa_acr_lib_td(Td, LibP) ->
    Td0 = case (al_truthy(xa_tgt_linux_p(Td)) andalso al_truthy(xa_tgt_x64_p(Td))) of
        true -> xa_tgt_lookup("x86-64-linux-android");
        false -> case (al_truthy(LibP) andalso al_truthy(xa_tgt_linux_p(Td))) of
            true -> xa_tgt_lookup("aarch64-linux-android");
            false -> Td
        end
    end,
    case (not al_truthy(LibP)) of
        true -> Td0;
        false ->
            [
                al_nth(0, Td0),
                al_nth(1, Td0),
                al_nth(2, Td0),
                al_nth(3, Td0),
                al_nth(4, Td0),
                al_nth(5, Td0),
                al_nth(6, Td0),
                al_cons("acr-lib", xa_tgt_impl_chain(Td0))
            ]
    end.

%% Optional-routine shake roots of a library: the shutdown gate, the failed-init rollback and the joinable spawn wrapper.
xa_acr_lib_user_refs(LibP, Refs) ->
    case al_truthy(LibP) of
        true -> ["rt_acr_lib_shutdown" | ["rt_acr_lib_init_rollback" | al_cons("rt_acr_lib_spawn_tc", Refs)]];
        false -> Refs
    end.

%% Library stock-runtime label map: adds the optional rt_acr_lib_init_rollback label from lbls so the acr-lib arm of the
%% stock rt_lib_init_rollback reaches it (an added key, so no stock routine is renamed).
xa_acr_lib_rt_lbls(LibP, Lbls, RtLbls) ->
    H = case al_truthy(LibP) of
        true -> maps:get("rt_acr_lib_init_rollback", Lbls, nil);
        false -> nil
    end,
    case (H =:= nil orelse H =:= []) of
        true -> RtLbls;
        false -> xa_sb_put("rt_acr_lib_init_rollback", H, RtLbls)
    end.

%% Add ACR GC and preemption slow-path roots to the optional runtime shake root list.
xa_acr_add_core_opt_roots(PreemptP, Refs) ->
    al_cons("rt_acr_gc_run", case al_truthy(PreemptP) of
    true -> al_cons("rt_acr_poll_slow", Refs);
    false -> Refs
end).

%% Library ACR label map: ACR calls of rt_pal_thread_spawn_tc start recorded joinable threads via rt_acr_lib_spawn_tc.
xa_acr_lib_lbls(LibP, Lbls) ->
    case al_truthy(LibP) of
        true -> xa_sb_put("rt_pal_thread_spawn_tc", ["rt_acr_lib_spawn_tc", nil, 4], Lbls);
        false -> Lbls
    end.

%% Every ACR builtin-closure label mapping (runtime, dirty I/O, reactor, par) over fn-lbl-map.
xa_acr_all_bclo_fn_lbls(FnLblMap) ->
    xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(FnLblMap)))).

%% Compile user AIR-L functions to peepholed x86-64 IR lists for target td (tc-r15 register target), verifying the
%% post-RA preemption CFG when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
% local
xa_acr_x64_obj_compile_user(Funcs, FnLblMap, DataMap, Cmod, PreemptP, RaTgt, Td, Irs, Mf) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> [Cmod, Irs, Mf];
        false ->
            Afn = al_car(Funcs),
            OldData = xa_cmod_xcmdata(Cmod),
            Res = xa_be_x64_compile_fn_td(Afn, FnLblMap, DataMap, Cmod, nil, nil, RaTgt, Td),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    NewCmod = al_nth(1, Payload),
                    Ir0 = xa_peephole_for_mod(al_nth(0, Payload), NewCmod),
                    Ir = case al_truthy(PreemptP) of
                        true -> xa_acr_inline_poll_x64(Ir0, xa_air_fn_name(Afn), true);
                        false -> Ir0
                    end,
                    JtblMap = case al_truthy(PreemptP) of
                        true -> xa_acr_extract_jtbls(xa_cmod_xcmdata(NewCmod), OldData, nil, #{});
                        false -> nil
                    end,
                    xa_acr_c_verify_user_ir(xa_air_fn_name(Afn), Ir, JtblMap, PreemptP, true),
                    xa_acr_x64_obj_compile_user(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        xa_cmod_upd(NewCmod, ':code', nil),
                        PreemptP,
                        RaTgt,
                        Td,
                        al_cons(Ir, Irs),
                        xa_acr_c_max_frame(Mf, Ir)
                    )
            end
    end.

%% Point the tc-r15 x86-64 `<pfx>alien_lib_shutdown` lifecycle wrapper (jmp, op 7) at rt_acr_lib_shutdown, which
%% stops and joins every ACR thread before the stock teardown (or fails closed with -1).
xa_acr_lib_shutdown_gate_x64(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ir) =:= [7, "rt_lib_shutdown"]) of
            true -> xa_acr_lib_shutdown_gate_x64(al_cdr(Ir), al_cons([7, "rt_acr_lib_shutdown"], Acc));
            false -> xa_acr_lib_shutdown_gate_x64(al_cdr(Ir), al_cons(al_car(Ir), Acc))
        end
    end.

%% Emit x86-64 CRC32C, AVX2-detect, and SHA-NI trampolines only when referenced by rt-mod, opt-fns, or user-lfuncs.
% local
xa_acr_x64_shani_tramp_ir(T2, RtMod, OptFns, UserLfuncs) ->
    Refs = xa_air_rt_shake_scan_mod_fns(
        xa_air_mod_funcs(RtMod),
        xa_air_rt_shake_scan_mod_fns(OptFns, xa_air_rt_shake_scan_mod_fns(UserLfuncs, nil))
    ),
    T2b = case (not al_null(xa_air_rt_in_list_p("rt_crc32c_hw", Refs))) of
        true -> xa_rt_crc32c_hw_onto(T2);
        false -> T2
    end,
    T2c0 = case ((not al_null(xa_air_rt_in_list_p("rt_x64_detect_avx2_fma", Refs))) orelse
        (not al_null(xa_air_rt_in_list_p("rt_x64_detect_avx512vl_dq", Refs)))) of
        true -> xa_rt_x64_detect_avx2_onto(T2b);
        false -> T2b
    end,
    T2c = case ((not al_null(xa_air_rt_in_list_p("rt_x64_detect_sse41", Refs))) orelse
        (not al_null(xa_air_rt_in_list_p("rt_x64_detect_sha_ni", Refs)))) of
        true -> xa_rt_x64_detect_sse41_onto(T2c0);
        false -> T2c0
    end,
    case ((not al_null(xa_air_rt_in_list_p("rt_sha256_blocks_shani", Refs))) orelse
        (not al_null(xa_air_rt_in_list_p("rt_sha1_blocks_shani", Refs)))) of
        true -> xa_air_m4b_tramp_shani_only_ir(T2c);
        false -> T2c
    end.

%% Append needed x86-64 SysV crypto/BMI2 HW leaves onto ACR object trampoline IR based on `rt-mod` routine names.
% local
xa_acr_x64_append_hw_leaves(Base, RtMod) ->
    RtNames = xa_air_rt_fn_names_map(xa_air_mod_funcs(RtMod), #{}),
    B1 = case al_truthy(xa_rt_aead_needed_p(RtNames)) of
        true -> xa_append_fast(Base, xa_rt_aead_x64_ir());
        false -> Base
    end,
    B2 = case al_truthy(xa_rt_ecc_needed_p(RtNames)) of
        true -> xa_append_fast(B1, xa_rt_ecc_x64_ir());
        false -> B1
    end,
    B3 = case al_truthy(xa_rt_modexp_needed_p(RtNames)) of
        true -> xa_append_fast(B2, xa_rt_modexp_x64_ir());
        false -> B2
    end,
    case al_truthy(xa_rt_ffi_bmi2_needed_p(RtNames)) of
        true -> xa_append_fast(B3, xa_rt_ffi_bmi2_x64_ir());
        false -> B3
    end.

%% Resolve an x86-64 ACR .o target: Linux and Android x86-64 both use the tc-r15 pthread runtime (zero %gs conflicts).
% local
xa_acr_x64_obj_td(Td0, LibP) ->
    Base = case (al_truthy(xa_tgt_linux_p(Td0)) andalso al_truthy(xa_tgt_x64_p(Td0))) of
        true -> xa_tgt_lookup("x86-64-linux-android");
        false -> Td0
    end,
    xa_acr_lib_td(Base, LibP).

%% Compile user Alien forms with the x86-64 ACR runtime into a relocatable ELF64 .o for x86-64-linux-android: tc-r15
%% TC register (zero %gs / FSGSBASE / arch_prctl), the Linux epoll reactor over raw syscalls, every scheduler,
%% reactor, dirty-I/O and node thread started by Bionic pthread_create through the machine-level tc-r15 trampoline.
%% Mirrors xa-acr-compile-a64-obj-td (optional routine shaking, post-RA CFG checks, acr_max_frame patch) and
%% xa-obj-finish-x64 (object layout, .bss split); nursery-bytes sizes the main TC nursery of an executable.
% !caps: (!jit !io !try)
xa_acr_compile_x64_obj_td(Forms, Td, O2P, PreemptP, LibP, LibPfx, NurseryBytes) ->
    xa_acr_compile_x64_obj_td_fpc(Forms, Td, O2P, PreemptP, LibP, LibPfx, NurseryBytes, nil).

%% `xa-acr-compile-x64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
% !caps: (!jit !io !try)
xa_acr_compile_x64_obj_td_fpc(Forms, Td, O2P, PreemptP, LibP, LibPfx, NurseryBytes, FpContract) ->
    Td0 = case is_list(Td) of
        true -> xa_tgt_lookup(Td);
        false -> Td
    end,
    _Tchk = case (Td0 =:= nil orelse Td0 =:= []) of
        true -> error(("acr-compile-x64-obj: unknown target: " ++ al_str(Td)));
        false -> true
    end,
    Td1 = xa_acr_x64_obj_td(Td0, LibP),
    _Achk = case (al_truthy(xa_tgt_x64_p(Td1)) andalso al_truthy(xa_tgt_android_p(Td1))) of
        true -> true;
        false -> error(("acr-compile-x64-obj: not an x86-64 Linux or Android target: " ++ al_str(Td)))
    end,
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
        xa_mt_opts_mk_cli(Td1, true, LibP, Pfx, nil, nil, nil),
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
        true -> error("acr-compile-x64-obj: JIT-host compilation is not supported by the ACR runtime");
        false ->
            PassRes = xa_acr_audit_and_rewrite_mod(Lmod0, Cmod0b, BcloRefs0, PreemptP),
            Lmod1 = al_nth(0, PassRes),
            BcloRefs1 = al_nth(1, PassRes),
            FnLblMap = xa_acr_all_bclo_fn_lbls(FnLblMap0),
            Man = xa_acr_c_full_manifest_r15(true),
            Manifest = xa_acr_prepare_manifest(Man),
            StockRaw = al_cdr(Manifest),
            Vr = al_car(Manifest),
            case (not al_truthy(xa_acr_ok_p(Vr))) of
                true -> error(al_cdr(Vr));
                false -> case (not al_null(xa_acr_man_bridge_map(Man))) of
                    true -> error("acr-compile-x64-obj: unexpected bridge-map in bundled ACR runtime manifest");
                    false -> Vv = al_cdr(Vr),
                    OptData = al_nth(0, Vv),
                    OptRforms0 = al_nth(1, Vv),
                    OptSigs = al_nth(2, Vv),
                    OptLbls = al_nth(3, Vv),
                    AsmNorm = al_nth(4, Vv),
                    DataNorm0 = al_nth(5, Vv),
                    UserLfuncs = xa_air_mod_funcs(Lmod1),
                    URefs0 = xa_air_rt_shake_scan_mod_fns(UserLfuncs, nil),
                    OptUserRefs = xa_acr_lib_user_refs(
                        LibP,
                        xa_acr_add_core_opt_roots(
                            PreemptP,
                            case (BcloRefs1 =:= nil orelse BcloRefs1 =:= []) of
                                true -> URefs0;
                                false -> xa_rev_prepend(BcloRefs1, URefs0)
                            end
                        )
                    ),
                    AsmOptRefs = xa_acr_scan_x64_asm_refs(AsmNorm, nil),
                    Shaken = xa_acr_shake_opt_bundle(OptRforms0, DataNorm0, AsmOptRefs, OptUserRefs, FnLblMap, Td1),
                    OptRforms = al_nth(0, Shaken),
                    DataNorm = al_nth(1, Shaken),
                    MergedSigs = xa_acr_merge_map(OptSigs, al_nth(2, StockRaw)),
                    MergedLbls = xa_acr_lib_lbls(LibP, xa_acr_merge_map(OptLbls, al_nth(3, StockRaw))),
                    OptFns0 = xa_air_rt_lower_routines(OptRforms, Td1, MergedSigs),
                    OptFns = xa_air_l_fix_effects_opts(OptFns0, true),
                    _AsmOk = xa_acr_c_check_asm_calls(OptFns, xa_acr_man_asm_roots(Man)),
                    OptLmod = xa_air_mk_mod(xa_acr_man_name(Man), OptData, OptFns, ["privileged"]),
                    Ver = xa_acr_verify_mod_par(OptLmod, true),
                    _Ver = case al_null(al_nth(0, Ver)) of
                        true -> error(("acr-compile-x64-obj: optional AIR verification failed: " ++ xa_be_x64_join_errs(al_nth(1, Ver))));
                        false -> true
                    end,
                    RaTgt = xa_air_ra_target_for_x64_td(Td1),
                    Cmod0p = xa_air_preintern_data_loop(xa_air_mod_data(Lmod1), Cmod0b),
                    Ur = xa_acr_x64_obj_compile_user(UserLfuncs, FnLblMap, DataMap, Cmod0p, PreemptP, RaTgt, Td1, nil, 0),
                    Cmod0c = al_nth(0, Ur),
                    UIrs = lists:reverse(al_nth(1, Ur)),
                    Mf = al_nth(2, Ur),
                    BcloTbl = xa_air_rt_bclo_table(),
                    BcloRefs2 = xa_air_m4b_merge_bclos(BcloRefs1, xa_air_rt_collect_bclo_refs(OptLmod, Cmod0c)),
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
                    ExtraRoots = xa_append_fast(
                        case al_truthy(LibP) of
                            true -> xa_ffi_eb_rt_roots();
                            false -> nil
                        end,
                        xa_append_fast(URefs, xa_obj_rt_roots_for(Cmod0c, LibP, HasFfi, BcloFlbls))
                    ),
                    RtPr = xa_air_rt_shaken_mod_and_lbl_map_opts(Td1, nil, ExtraRoots, nil),
                    RtMod = al_car(RtPr),
                    RtLblMap = xa_acr_lib_rt_lbls(LibP, MergedLbls, al_cdr(RtPr)),
                    BcloRefs3 = xa_air_m4b_merge_bclos(BcloRefs2, xa_air_rt_collect_bclo_refs(RtMod, Cmod0c)),
                    RtModData = xa_air_mod_data(RtMod),
                    RtDm = xa_air_build_data_map_loop(RtModData, #{}),
                    Cmod0r = xa_air_preintern_data_loop(RtModData, Cmod0c),
                    Pswap = xa_obj_x64_android_pthread_swap(true, xa_air_mod_funcs(RtMod)),
                    Rr = xa_obj_x64_compile_rt_td(al_car(Pswap), RtLblMap, RtDm, Cmod0r, RaTgt, Td1),
                    Cmod1 = al_car(Rr),
                    RtIrs = al_cdr(Rr),
                    OptDm = xa_air_build_data_map_loop(OptData, #{}),
                    Cmod1p = xa_air_preintern_data_loop(OptData, Cmod1),
                    Or1 = xa_obj_x64_compile_fns_td(OptFns, MergedLbls, OptDm, Cmod1p, RaTgt, Td1, nil),
                    Cmod2 = al_car(Or1),
                    OptIrs = al_cdr(Or1),
                    Ipr = xa_obj_x64_init_program_ir_opts(Cmod2, TopFn, true),
                    Modf = al_car(Ipr),
                    InitIr = al_cdr(Ipr),
                    BcloRefs = xa_air_m4b_merge_bclos(BcloRefs3, xa_air_rt_collect_bclo_refs(nil, Modf)),
                    T0 = xa_air_m4b_tramp_clo_ir_opts(nil, true),
                    T1 = xa_air_m4b_tramp_try_unwind_ir_td(
                        T0,
                        true,
                        case LibP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasFfi end
                    ),
                    T2 = xa_air_m4b_tramp_par_sb_ir_td(T1, true, true),
                    T3 = xa_acr_x64_shani_tramp_ir(T2, RtMod, OptFns, UserLfuncs),
                    TrampIr = xa_acr_x64_append_hw_leaves(
                        xa_append_fast(xa_acr_c_gc_run_gate_x64(lists:reverse(T3), nil, nil), al_cdr(Pswap)),
                        RtMod
                    ),
                    ExpIr = xa_be_x64_emit_export_c_tramps_td(Exps, Pfx, Td1, FnLblMap, LibP, UserLfuncs, UIrs),
                    CbIr = xa_be_x64_emit_callback_tramps(xa_obj_norm_cbs_for_x64_loop(Cbs, nil), Td1, FnLblMap),
                    SaP = xa_obj_sa_anchor_p(LibP, Exps, Cbs),
                    CbEnterIr = case al_truthy(SaP) of
                        true -> xa_obj_x64_standalone_cb_enter_ir(true);
                        false -> nil
                    end,
                    MainIr0 = case al_truthy(LibP) of
                        true -> nil;
                        false -> xa_be_x64_emit_x64_c_main_td(xa_obj_pick_entry_lbl(FnLblMap), Td1, NurseryBytes)
                    end,
                    EntryIr = case al_truthy(LibP) of
                        true -> xa_acr_lib_shutdown_gate_x64(xa_be_x64_emit_lib_lifecycle_wrappers_td(Pfx, Td1), nil);
                        false -> case al_truthy(SaP) of
                            true -> xa_obj_x64_sa_anchor_main(MainIr0, true);
                            false -> MainIr0
                        end
                    end,
                    CodeAll = xa_obj_flatten_irs_rev(
                        [
                            EntryIr,
                            CbEnterIr,
                            ExpIr,
                            CbIr,
                            TrampIr,
                            AsmNorm,
                            xa_obj_flatten_irs_rev(RtIrs, nil),
                            xa_obj_flatten_irs_rev(OptIrs, nil),
                            xa_obj_flatten_irs_rev(UIrs, nil),
                            InitIr
                        ],
                        nil
                    ),
                    RtSplit = xa_rt_bss_split(
                        xa_append_fast(xa_air_m4b_rt_data_opts(BcloRefs, nil), xa_air_m4b_rt_data_pal_for(Td1)),
                        0,
                        49
                    ),
                    RtBssLabels = al_cdr(al_cdr(RtSplit)),
                    DataSplit = xa_acr_uring_split_data(DataNorm),
                    AcrData = al_cons([xa_op_id("align8")], xa_acr_c_patch_max_frame(
    al_car(DataSplit),
    case (Mf > 4096) of
        true -> Mf;
        false -> 4096
    end,
    nil
)),
                    Udata0 = xa_build_user_data(Modf),
                    Udata = xa_append_fast(
                        case al_truthy(SaP) of
                            true -> xa_append_fast(Udata0, xa_obj_x64_sa_anchor_data());
                            false -> Udata0
                        end,
                        al_cdr(DataSplit)
                    ),
                    Ncode = xa_norm_insts(CodeAll),
                    Ndata = xa_norm_insts(xa_append_fast(al_car(RtSplit), xa_append_fast(AcrData, Udata))),
                    Watch = xa_obj_str_set_loop(
                        case al_truthy(LibP) of
                            true -> xa_ffi_lifecycle_names_for_tgt(Pfx, Td1);
                            false -> ["main"]
                        end,
                        xa_obj_str_set_loop(xa_obj_export_c_syms(Exps, nil), #{})
                    ),
                    _Dup = xa_obj_x64_check_dup_labels(Ndata, Watch, xa_obj_x64_check_dup_labels(Ncode, Watch, #{})),
                    DefM = begin
                        _Th1 = al_put(#{}, "xa_bss_base", true),
                        _Th2 = xa_rt_bss_bind_labels(RtBssLabels, 0, _Th1),
                        _Th3 = xa_obj_x64_collect_defs(Ncode, _Th2),
                        xa_obj_x64_collect_defs(Ndata, _Th3)
                    end,
                    _Xcol = xa_obj_check_extern_collisions(Exts, DefM),
                    ExtSyms = xa_obj_x64_collect_exts(Ncode, DefM, #{}, nil),
                    AcrExts = xa_air_rt_pal_ext_names_loop(OptRforms0, nil),
                    _Xchk = xa_obj_check_exts(ExtSyms, xa_obj_str_set_loop(AcrExts, xa_obj_allowed_exts_td(Exts, Td1))),
                    ExpCsyms = xa_obj_export_c_syms(Exps, nil),
                    Gdefs = case al_truthy(LibP) of
                        true -> xa_append_fast(xa_ffi_lifecycle_names_for_tgt(Pfx, Td1), ExpCsyms);
                        false -> al_cons("main", ExpCsyms)
                    end,
                    al_cons(xa_obj_elf_emit(
    xa_emit_x64_obj_bundle_opts(
        Ncode,
        Ndata,
        al_car(al_cdr(RtSplit)),
        Gdefs,
        ExtSyms,
        [
            al_cons('lib-p', LibP),
            al_cons('lib-pfx', Pfx),
            al_cons('rt-bss-labels', RtBssLabels),
            al_cons('tc-r15', true),
            [win64],
            al_cons(target, Td1)
        ]
    )
), Ffi)
                end
            end
    end.

%% CLI entrypoint compiling an x86-64 Android ACR source file to a relocatable ELF64 .o (tc-r15, epoll reactor,
%% Bionic pthreads); --gc-size sets the executable's main nursery.
% !caps: (!io !fs !try !jit)
xa_acr_compile_x64_obj_cli() ->
    Av = xa_obj_cli_after_dd(sys_argv()),
    Defaults = al_put(al_put(#{}, "target", "x86-64-linux-android"), "lib-prefix", ""),
    Opts = xa_obj_cli_parse(Av, Defaults),
    Tgt = maps:get("target", Opts, nil),
    OutObj = maps:get("out-obj", Opts, nil),
    FilePath = maps:get("file", Opts, nil),
    LibP = (not al_null(maps:get("lib", Opts, nil))),
    LibPfx = maps:get("lib-prefix", Opts, nil),
    O2 = maps:get("o2", Opts, nil),
    _Chk1 = case (is_list(OutObj) andalso (al_len(OutObj) > 0)) of
        true -> true;
        false -> error("xa-acr-compile-x64-obj-cli: missing --out-obj <path.o>")
    end,
    _Chk2 = case (is_list(FilePath) andalso (al_len(FilePath) > 0)) of
        true -> true;
        false -> error("xa-acr-compile-x64-obj-cli: missing --file <path.aln>")
    end,
    _Chk3 = case (not al_null(maps:get("lib-tc", Opts, nil))) of
        true -> error(("Target error: --acr cannot be combined with --lib-tc=" ++ maps:get("lib-tc", Opts, nil)));
        false -> true
    end,
    _Chk3w = case al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) of
        true -> error("Target error: --acr cannot be combined with --win64-leaf-tier2");
        false -> true
    end,
    Forms = xa_obj_read_forms_loop([FilePath], nil),
    xa_acr_obj_write_outputs(
        Opts,
        OutObj,
        xa_acr_compile_x64_obj_td_fpc(
            Forms,
            Tgt,
            O2,
            true,
            LibP,
            LibPfx,
            xa_obj_main_nursery_bytes_td(maps:get("gc-size", Opts, nil), xa_tgt_lookup(Tgt)),
            maps:get("fp-contract", Opts, nil)
        )
    ).

%% Write an ACR object result (bytes . ffi) plus the optional --emit-header / --emit-modulemap outputs; returns out-obj.
% !caps: (!io !fs !try)
xa_acr_obj_write_outputs(Opts, OutObj, Res) ->
    Hdr = maps:get("emit-header", Opts, nil),
    Mm = maps:get("emit-modulemap", Opts, nil),
    HasHdr = (is_list(Hdr) andalso (al_len(Hdr) > 0)),
    HasMm = (is_list(Mm) andalso (al_len(Mm) > 0)),
    Ffi = al_cdr(Res),
    Pfx = case is_list(maps:get("lib-prefix", Opts, nil)) of
        true -> maps:get("lib-prefix", Opts, nil);
        false -> ""
    end,
    _Mchk = case (al_truthy(HasMm) andalso (not al_truthy(HasHdr))) of
        true -> error("acr-compile-obj: --emit-modulemap requires --emit-header <path>");
        false -> true
    end,
    HdrText = case al_truthy(HasHdr) of
        true ->
            xa_ffi_emit_header_ext(
                case (is_list(Ffi) andalso Ffi =/= []) of
                    true -> al_cdr(Ffi);
                    false -> nil
                end,
                case (is_list(Ffi) andalso Ffi =/= []) of
                    true -> al_car(Ffi);
                    false -> nil
                end,
                Pfx
            );
        false -> nil
    end,
    MmText = case al_truthy(HasMm) of
        true ->
            xa_ffi_emit_modulemap(
                xa_obj_modmap_name(Pfx, Hdr),
                xa_obj_modmap_hdr_ref(Mm, Hdr, xa_obj_safe_cwd())
            );
        false -> nil
    end,
    case al_truthy(HasHdr) of
        true -> xa_obj_check_out_path_safe(Hdr, "--emit-header");
        false -> true
    end,
    case al_truthy(HasMm) of
        true -> xa_obj_check_out_path_safe(Mm, "--emit-modulemap");
        false -> true
    end,
    xa_obj_check_out_path_safe(OutObj, "--out-obj"),
    case al_truthy(HasHdr) of
        true -> write_file(Hdr, HdrText);
        false -> nil
    end,
    case al_truthy(HasMm) of
        true -> write_file(Mm, MmText);
        false -> nil
    end,
    xa_obj_write_file(OutObj, al_car(Res)),
    OutObj.

%% Compile user Alien forms with the preemptive ACR green-actor runtime at -O1 into a packed ELF64.
% !caps: (!jit !io !try)
xa_acr_compile_elf_packed(Forms) ->
    xa_acr_compile_user_forms(Forms, nil, true, "all", nil, nil).

%% Compile user Alien forms with the preemptive ACR green-actor runtime at -O2 into a packed ELF64.
% !caps: (!jit !io !try)
xa_acr_compile_elf_o2_packed(Forms) ->
    xa_acr_compile_user_forms(Forms, true, true, "all", nil, nil).

%% Compile user Alien forms with the cooperative (no-preempt ablation) ACR runtime at -O1 into a packed ELF64.
% !caps: (!jit !io !try)
xa_acr_compile_elf_coop_packed(Forms) ->
    xa_acr_compile_user_forms(Forms, nil, nil, "all", nil, nil).

%% Options entry of the x86-64 ACR ELF build (the CLI uses it for `--caps`, `--check-contracts` and `-g`): `-O2`
%% (o2-p), preemption (nil for `--acr-coop`), `--acr-rt-qos` stamping, the capability spec (nil means "all"),
%% contract checks, and the `-g` source description of `xa-dwarf-elf-from-capture` (nil: packed image, else ELF bytes).
% !caps: (!jit !io !fs-ro !try)
xa_acr_compile_elf_opts(Forms, O2P, PreemptP, RtQosP, CapsStr, Contracts, Dbg) ->
    R = xa_acr_compile_user_forms(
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
        case (Dbg =:= nil orelse Dbg =:= []) of
            true -> nil;
            false -> xa_dws_ctx(al_nth(1, Dbg))
        end
    ),
    case (Dbg =:= nil orelse Dbg =:= []) of
        true -> R;
        false -> case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= 'xa-dwarf-capture')) of
            true -> xa_dwarf_elf_from_capture(R, Dbg, nil);
            false -> error("-g: internal error: the ACR x86-64 pipeline dropped the debug-info request")
        end
    end.

%% Print one self-test result line cleanly regardless of whether the check returned a string or value.
% local
% !caps: !io
xa_acr_c_show_selftest(Res) ->
    print(
        case is_list(Res) of
            true -> Res;
            false -> al_str(Res)
        end
    ).

%% True when the quad right after (label lbl) in normalized .data xs holds exactly v.
xa_acr_c_quad_after_p(Xs, Lbl, V) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 0) andalso (al_nth(1, al_car(Xs)) =:= Lbl)) of
            true -> ((al_car(al_car(al_cdr(Xs))) =:= 46) andalso (al_nth(1, al_car(al_cdr(Xs))) =:= V));
            false -> xa_acr_c_quad_after_p(al_cdr(Xs), Lbl, V)
        end
    end.

%% Self-test the green-stack frame accounting behind the guard margin: pushes, `sub rsp, +k`, `add rsp, -k`,
%% `lea rsp, [rsp - k]`, `and rsp`, ignoring positive stack restores, running max, and fail-closed .data patching.
% !caps: (!try)
xa_acr_selftest_frame_guard() ->
    Ir = [
        [0, "xfn_fg"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [18, 5],
        [1, 5, 4],
        [20, 3],
        [18, 3],
        [20, 7],
        [12, 4, 4096],
        [11, 4, -64],
        [11, 4, 64],
        [14, 4, 4, -128],
        [14, 4, 4, 128],
        [31, 4, -16],
        [9, "rt_acr_poll"],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    Fb = xa_acr_c_frame_bytes(Ir, 8),
    Mf = xa_acr_c_max_frame(xa_acr_c_max_frame(0, Ir), [[21]]),
    Dn = xa_norm_insts(xa_acr_rt_data_ir()),
    Pd = xa_acr_c_patch_max_frame(Dn, 12345, nil),
    Miss = al_try(fun() -> xa_acr_c_patch_max_frame([[0, "acr_other"], [46, 0]], 1, nil) end),
    case (not (Fb =:= 4344)) of
        true -> error(("acr-frame-guard-selftest: frame bytes " ++ al_str(Fb) ++ " != 4344"));
        false -> case (not (Mf =:= 4344)) of
            true -> error(("acr-frame-guard-selftest: max frame " ++ al_str(Mf) ++ " != 4344"));
            false -> case (not al_truthy(xa_acr_c_quad_after_p(Pd, "acr_max_frame", 12345))) of
                true -> error("acr-frame-guard-selftest: acr_max_frame was not patched");
                false -> case (not (xa_list_len(Pd) =:= xa_list_len(Dn))) of
                    true -> error("acr-frame-guard-selftest: patch changed the .data length");
                    false -> case ((is_tuple(Miss) andalso element(1, Miss) =:= al_vec) andalso (al_at(Miss, 0) =:= ok)) of
                        true -> error("acr-frame-guard-selftest: missing acr_max_frame label accepted");
                        false -> "acr-frame-guard-selftest ok (frame=4344, patch + fail-closed)"
                    end
                end
            end
        end
    end.

%% True when normalized x86-64 IR contains a raw byte run starting with the GS segment prefix (0x65, the GS poll) or
%% FSGSBASE, or a `syscall` right after `mov eax, n` for n in nums.
% local
xa_acr_x64_ir_bad_android_p(Ir, Nums, Prev) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Ir),
            ((al_car(Ins) =:= xa_op_id("ascii")) andalso
                is_list(al_nth(1, Ins)) andalso
                (al_len(al_nth(1, Ins)) > 0) andalso
                ((al_at(al_nth(1, Ins), 0) =:= 101) orelse
                    ((al_len(al_nth(1, Ins)) > 3) andalso
                        (al_at(al_nth(1, Ins), 0) =:= 243) andalso
                        (al_at(al_nth(1, Ins), 2) =:= 15) andalso
                        (al_at(al_nth(1, Ins), 3) =:= 174))))
        end) of
            true -> true;
            false -> case ((al_car(al_car(Ir)) =:= xa_op_id("syscall")) andalso
                (is_list(Prev) andalso Prev =/= []) andalso
                (al_car(Prev) =:= xa_op_id("mov-ri")) andalso
                (al_nth(1, Prev) =:= 0) andalso
                (not al_null(member(al_nth(2, Prev), Nums)))) of
                true -> true;
                false -> xa_acr_x64_ir_bad_android_p(al_cdr(Ir), Nums, al_car(Ir))
            end
        end
    end.

%% Self-test the x86-64 Android (tc-r15) ACR manifest: it validates, its handwritten IR has zero %gs / FSGSBASE bytes
%% and zero arch_prctl / clone / clone3 / io_uring / epoll_pwait2 syscalls, and the Linux manifest keeps the GS poll.
% !caps: (!jit !io !try)
xa_acr_selftest_x64_android() ->
    Man = xa_acr_c_full_manifest_r15(true),
    Vr = xa_acr_validate_manifest(Man),
    AsmR15 = xa_norm_insts(xa_acr_man_extra_asm_ir(Man)),
    AsmLnx = xa_norm_insts(xa_acr_man_extra_asm_ir(xa_acr_c_full_manifest())),
    case (not al_truthy(xa_acr_ok_p(Vr))) of
        true -> error(("acr-x64-android-selftest: manifest failed: " ++ al_cdr(Vr)));
        false -> case al_truthy(xa_acr_x64_ir_bad_android_p(AsmR15, [158, 56, 435, 425, 426, 427, 441], nil)) of
            true -> error("acr-x64-android-selftest: tc-r15 ACR IR touches %gs/FSGSBASE or issues a seccomp-blocked syscall");
            false -> case (not al_truthy(xa_acr_x64_ir_bad_android_p(AsmLnx, [158], nil))) of
                true -> error("acr-x64-android-selftest: Linux ACR IR lost its GS poll / ARCH_SET_GS fallback (detector broken)");
                false -> "acr-x64-android-selftest ok (tc-r15 switch + poll, zero %gs / arch_prctl / blocked syscalls)"
            end
        end
    end.

%% True when nested S-expression `form` contains a sublist equal to `needle` (bounded worklist scan, Stage-0 safe).
% local
xa_acr_c_form_has_sub_p(Wl, Needle) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case (al_car(Wl) =:= Needle) of
            true -> true;
            false -> case al_pairp(al_car(Wl)) of
                true -> xa_acr_c_form_has_sub_p([al_car(al_car(Wl)) | al_cons(al_cdr(al_car(Wl)), al_cdr(Wl))], Needle);
                false -> xa_acr_c_form_has_sub_p(al_cdr(Wl), Needle)
            end
        end
    end.

%% Find named `(routine name ...)` form in `forms`, or nil.
% local
xa_acr_c_find_routine(Forms, Name) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_str(al_car(al_car(Forms))) =:= "routine") andalso
            (al_nth(1, al_car(Forms)) =:= Name)) of
            true -> al_car(Forms);
            false -> xa_acr_c_find_routine(al_cdr(Forms), Name)
        end
    end.

%% Verify rt_acr_spawn and rt_acr_deliver_msg preserve the ql <= 2 Dekker StoreLoad + napping-peer wake trigger.
% local
xa_acr_c_check_dekker_peer_wake() ->
    Rforms = xa_acr_man_rt_forms(xa_acr_rt_manifest()),
    Sp = xa_acr_c_find_routine(Rforms, "rt_acr_spawn_enqueue"),
    Dl = xa_acr_c_find_routine(Rforms, "rt_acr_deliver_msg"),
    QlPat = ['<=', ql, 2],
    case (not ((not (Sp =:= nil orelse Sp =:= [])) andalso
        (not (Dl =:= nil orelse Dl =:= [])) andalso
        al_truthy(xa_acr_c_form_has_sub_p([Sp], QlPat)) andalso
        al_truthy(xa_acr_c_form_has_sub_p([Dl], QlPat)))) of
        true -> error("acr-selftest: rt_acr_spawn_enqueue or rt_acr_deliver_msg missing (<= ql 2) Dekker/napping-peer wake gate");
        false -> true
    end.

%% Run all ACR compiler self-tests (manifest validation, ASM signatures, runtime, dirty-io, reactor, pass,
%% par, green-stack frame-guard accounting, opt-in soft-real-time QoS, and the x86-64 Android tc-r15 manifest).
% !caps: (!jit !io !try)
xa_acr_selftest_all() ->
    _Dk = xa_acr_c_check_dekker_peer_wake(),
    R1 = xa_acr_selftest_manifest(),
    _1 = xa_acr_c_show_selftest(R1),
    R2 = xa_acr_selftest_asm_signature(),
    _2 = xa_acr_c_show_selftest(R2),
    R3 = xa_acr_selftest_runtime(),
    _3 = xa_acr_c_show_selftest(R3),
    R4 = xa_acr_selftest_dirty_io(),
    _4 = xa_acr_c_show_selftest(R4),
    R5 = xa_acr_selftest_reactor(),
    _5 = xa_acr_c_show_selftest(R5),
    R6 = xa_acr_selftest_pass(),
    _6 = xa_acr_c_show_selftest(R6),
    R7 = xa_acr_selftest_par(),
    _7 = xa_acr_c_show_selftest(R7),
    R8 = xa_acr_selftest_frame_guard(),
    _8 = xa_acr_c_show_selftest(R8),
    R9 = xa_acr_selftest_rt_qos(),
    _9 = xa_acr_c_show_selftest(R9),
    R10 = xa_acr_selftest_x64_android(),
    _10 = xa_acr_c_show_selftest(R10),
    "acr-selftest-all ok (10/10)".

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

