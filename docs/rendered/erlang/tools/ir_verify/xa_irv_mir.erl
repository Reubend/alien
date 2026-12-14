% [Alien pure view (erlang) | 179 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_mir_dump_root_info/1, xav_mir_ev_elem_p/1, xav_mir_dump_strip_ev/1, xav_mir_dump_strip_ev_fns/1, xav_mir_dump_ev_err/2, xav_mir_dump_root_of/2, xav_mir_dump_len_ok_p/2, xav_mir_dump_form_ev_err/2, xav_amir_check_unpriv_d4a_fns/1, xav_amir_check_inst_bounds/8, xav_amir_check_bounds_loop/8, xav_amir_fpx_guard_err/3, xav_amir_rw_masks/1, xav_amir_mem_info/1, xav_amir_mk_st/14, xav_cd_pack/3, xav_cd_join/2, xav_amir_hdr_has_p/2, xav_amir_fx_has_p/2, xav_amir_untag_has_p/2, xav_amir_dec_has_p/2, xav_amir_fx_cand_p/3, xav_amir_dec_prod_p/5, xav_amir_step_dec/5, xav_amir_pack_aux/3, xav_amir_tag_ptr_base_p/5, xav_amir_step_aux/5, xav_amir_fx_slot_load/6, xav_amir_cs_saved_bit/1, xav_amir_cs_dirty_bit/1, xav_amir_nhr_exp_off/2, xav_amir_nhr_saved_p/2, xav_amir_nhr_dirty_p/1, xav_amir_nhr_reg_dirty_p/2, xav_amir_nhr_reg_partial_p/2, xav_amir_nhr_unsaved_decl_p/1, xav_amir_rt_nhr_safe_p/2, xav_amir_ipra_noreturn_p/1, xav_amir_nhr_fatal_trap_p/1, xav_amir_jtbl_meta_local_p/3, xav_amir_compute_nhr_set/3, xav_amir_dump_no_tc_p/1, xav_amir_nhr_teardown_fpm/1, xav_amir_is_gc_slot_p/4, xav_amir_taint_gc_range/4, xav_amir_taint_store_range/3, xav_amir_rslots_has_gc_loop/5, xav_amir_rslots_has_gc_p/4, xav_amir_soffs_get/2, xav_amir_soffs_put/3, xav_amir_soffs_del/2, xav_amir_soffs_count/1, xav_amir_soffs_overlap_p/3, xav_amir_soffs_r1213_overlap_p/3, xav_amir_soffs_popped_p/2, xav_amir_soffs_eq_p/2, xav_amir_st_eq_p/2, xav_amir_st_merge/4, xav_amir_uninit_below_window/5, xav_amir_uninit_gc_read_p/4, xav_amir_rslots_bad_loop/6, xav_amir_rslots_bad_p/5, xav_amir_count_store/4, xav_tc_value_off_p/1, xav_amir_raw_load_p/4, xav_rt_fx_ret_p/1, xav_amir_load_dst/1, xav_amir_update_vkind/17, xav_amir_escape_src/1, xav_amir_escape_allowed_p/4, xav_amir_escape_err/4, xav_amir_tc_escape_err/2, xav_tc_writable_p/3, xav_amir_tc_write_err/6, xav_amir_cslot_write_err/5, xav_amir_cslot_install_err/1, xav_amir_cslot_fill_step/5, xav_amir_cstack_step/3, xav_amir_hlbl_p/3, xav_amir_gs_store_err/1, xav_amir_implicit_mem_err/2, xav_amir_tcb_mv_write_p/4, xav_amir_pair_fpm/3, xav_fpm_call_clobber/3, xav_amir_deliver_ok_p/2, xav_amir_deliver_err/2, xav_amir_setcc_zext_p/2, xav_amir_bsx_cmove_p/2, xav_amir_handler_st/3, xav_amir_throw_edge/8, xav_amir_handler_dlv_cfi/4, xav_amir_root_word_store_err/4]).

%% `(arch version)` of a MIR dump root: the `-v1` roots `xa-air-mir-dump` / `xa-air-a64-mir-dump` and their versioned
%% `-v2` successors (whose entries carry a mandatory 7th evidence element), nil for any other head.
% -spec xav_mir_dump_root_info(any()) -> any().
xav_mir_dump_root_info(Root) ->
    Id = xav_air_id(Root),
    case (Id =:= "xa-air-mir-dump") of
        true -> ["x64", 1];
        false -> case (Id =:= "xa-air-mir-dump-v2") of
            true -> ["x64", 2];
            false -> case (Id =:= "xa-air-a64-mir-dump") of
                true -> ["a64", 1];
                false -> case (Id =:= "xa-air-a64-mir-dump-v2") of
                    true -> ["a64", 2];
                    false -> nil
                end
            end
        end
    end.

%% True for a function entry's evidence element `(ev 1 SECTION ...)` (Section 5.5 of the W13 design).
% -spec xav_mir_ev_elem_p(any()) -> boolean().
xav_mir_ev_elem_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        (xav_list_len(X) >= 2) andalso
        (xav_air_id(al_car(X)) =:= "ev") andalso
        (al_nth(1, X) =:= 1)).

%% MIR function entry without its evidence element: a 7-element entry ending in `(ev ...)` keeps its first six
%% elements (models that do not read the evidence see a `-v1` entry); any other entry is returned unchanged.
% -spec xav_mir_dump_strip_ev(any()) -> any().
xav_mir_dump_strip_ev(Fe) ->
    case ((is_list(Fe) andalso Fe =/= []) andalso
        (xav_list_len(Fe) =:= 7) andalso
        al_truthy(xav_mir_ev_elem_p(al_nth(6, Fe)))) of
        true -> [al_nth(0, Fe), al_nth(1, Fe), al_nth(2, Fe), al_nth(3, Fe), al_nth(4, Fe), al_nth(5, Fe)];
        false -> Fe
    end.

%% Every entry of a MIR function list with its evidence element stripped (xav-mir-dump-strip-ev); a dotted or empty
%% list is returned as is so the callers' shape checks still see it.
% -spec xav_mir_dump_strip_ev_fns(any()) -> any().
xav_mir_dump_strip_ev_fns(Fents) ->
    case ((is_list(Fents) andalso Fents =/= []) andalso (xav_list_len(Fents) >= 0)) of
        true -> xav_mir_dump_strip_ev_loop(Fents, nil);
        false -> Fents
    end.

%% Tail loop of xav-mir-dump-strip-ev-fns over a proper entry list.
% local
xav_mir_dump_strip_ev_loop(Fents, Acc) ->
    case (is_list(Fents) andalso Fents =/= []) of
        true -> xav_mir_dump_strip_ev_loop(al_cdr(Fents), al_cons(xav_mir_dump_strip_ev(al_car(Fents)), Acc));
        false -> lists:reverse(Acc)
    end.

%% First diagnostic for an entry of a `-v2` dump (`version` 2) that lacks the evidence element, or nil; `-v1` dumps
%% carry none and always pass.
% -spec xav_mir_dump_ev_err(any(), any()) -> string() | nil.
xav_mir_dump_ev_err(Version, Fents) ->
    case (not (Version =:= 2)) of
        true -> nil;
        false -> case (not (is_list(Fents) andalso Fents =/= [])) of
            true -> nil;
            false -> case (not (al_pairp(al_car(Fents)) andalso
                (xav_list_len(al_car(Fents)) =:= 7) andalso
                al_truthy(xav_mir_ev_elem_p(al_nth(6, al_car(Fents)))))) of
                true -> ("-v2 MIR dump entry lacks its (ev 1 ...) evidence element: " ++ case (al_pairp(al_car(Fents)) andalso is_list(al_car(al_car(Fents)))) of
    true -> al_car(al_car(Fents));
    false -> "?"
end);
                false -> xav_mir_dump_ev_err(Version, al_cdr(Fents))
            end
        end
    end.

%% `(arch version)` (xav-mir-dump-root-info) of dump form `form` when its root is a `-v1` or `-v2` root of `arch`
%% ("x64" or "a64"), else nil.
% -spec xav_mir_dump_root_of(any(), string()) -> any().
xav_mir_dump_root_of(Form, Arch) ->
    Ri = case (is_list(Form) andalso Form =/= []) of
        true -> xav_mir_dump_root_info(al_car(Form));
        false -> nil
    end,
    case ((is_list(Ri) andalso Ri =/= []) andalso (al_car(Ri) =:= Arch)) of
        true -> Ri;
        false -> nil
    end.

%% Constrain the root to five elements, except for the x86-64 v2 linked-image extension. Readers must bind it or reject.
% -spec xav_mir_dump_len_ok_p(any(), any()) -> boolean().
xav_mir_dump_len_ok_p(Ri, Form) ->
    N = xav_list_len(Form),
    ((N =:= 5) orelse
        ((is_list(Ri) andalso Ri =/= []) andalso
            (al_car(Ri) =:= "x64") andalso
            (al_nth(1, Ri) =:= 2) andalso
            (N =:= 6))).

%% `-v2` evidence diagnostic (xav-mir-dump-ev-err) of a dump form whose root names `arch`, or nil.
% -spec xav_mir_dump_form_ev_err(any(), string()) -> string() | nil.
xav_mir_dump_form_ev_err(Form, Arch) ->
    Ri = xav_mir_dump_root_of(Form, Arch),
    case (is_list(Ri) andalso Ri =/= []) of
        true -> xav_mir_dump_ev_err(al_nth(1, Ri), al_nth(4, Form));
        false -> nil
    end.

%% True when label `lbl` lies in a namespace the runtime, its M4b trampolines or the assembler define labels in (besides
%% `rt_*`, which xav-check-inst-bounds refuses): `_start` and every `_`-prefixed name, `xa_*`, `m4b_*`, `acr_*`, the
%% trampoline dot-labels `.Lm4b_*`, `.Lrt_*` and `.Lxa_*`, the C `main` wrapper and JIT veneer labels `.Lx64_*`
%% and `.Ljit_*`, and the backend's switch-lowering labels `.Lswd_*` / `.Lswdr_*` (the ACR pass recognizes a dispatch
%% by them) and legacy case tables `.Lctbl_*` (a local code label table, xav-amir-code-ref-p). The direct ELF assembler
%% resolves every label through one table for the whole program, where a later definition overwrites an earlier one
%% (xa-lbl-put), so a dump may define none of them: its block could take over a runtime label (the entry point, an
%% internal jump of rt_unwind_return) or its own jumps could land in the runtime.
% local
% -spec xav_amir_rt_reserved_lbl_p(any()) -> boolean().
xav_amir_rt_reserved_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case xav_str_starts_with_p(Lbl, "_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(Lbl, "xa_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_str_starts_with_p(Lbl, "m4b_") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_str_starts_with_p(Lbl, "acr_") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case xav_str_starts_with_p(Lbl, ".Lm4b_") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case xav_str_starts_with_p(Lbl, ".Lrt_") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case xav_str_starts_with_p(Lbl, ".Lxa_") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case xav_str_starts_with_p(Lbl, ".Lx64_") of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case xav_str_starts_with_p(Lbl, ".Ljit_") of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    case xav_str_starts_with_p(Lbl, ".Lswd_") of
                                                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                        _ ->
                                                                                            case xav_str_starts_with_p(Lbl, ".Lswdr_") of
                                                                                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                                _ ->
                                                                                                    xav_str_starts_with_p(Lbl, ".Lctbl_")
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
            end;
        false -> nil
    end.

%% True when a dump may define the string label `lbl` in .text: function entries (`xfn_*`, `xfn:*`, bare or behind an
%% XAO object prefix, xav-amir-user-ns-p) are admitted only as a function's first label (`entry-p`); later labels must
%% be jump-table arm/default labels (`xjta_*`, `xjtd_*`), local `.L*` labels outside the runtime's dot namespaces
%% (xav-amir-rt-reserved-lbl-p) without `#`, or numeric block labels. Disallowing mid-function `xfn_*` / `xfn:*`
%% definitions prevents another unit from entering mid-body via `lea-rip` + `jmp-r` past entry guards.
% local
% -spec xav_amir_text_lbl_ok_p(any(), boolean()) -> boolean().
xav_amir_text_lbl_ok_p(Lbl, EntryP) ->
    case is_list(Lbl) of
        true ->
            case case al_truthy(EntryP) of
                true ->
                    case xav_amir_user_ns_p(Lbl, "xfn_") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xav_amir_user_ns_p(Lbl, "xfn:")
                    end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xav_str_starts_with_p(Lbl, "xjta_") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xav_str_starts_with_p(Lbl, "xjtd_") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case al_truthy(xav_str_starts_with_p(Lbl, ".L")) of
                                        true ->
                                            (not al_truthy(xav_str_contains_p(Lbl, "#")));
                                        false -> nil
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% True when `lbl` names an 8-byte .data slot the AIR backend loads a tagged Alien value from with `mov-rrip` (op 16):
%% the `t` symbol and empty-string singletons and the program's interned symbol, bigint and quoted-constant slots,
%% also behind an XAO object prefix (xav-rrip-nonfx-lbl-p, by exact namespace), never a code label of the dump, a C-ABI
%% or M4b trampoline entry (`alien_*`, `main`, xav-amir-rt-tramp-code-lbl-p) nor a label of a runtime-reserved
%% namespace dressed up as one (`rt_*`, `_*`, `xa_*`, `m4b_*`, `acr_*`, dot-labels).
% local
% -spec xav_amir_rrip_val_lbl_p(any(), xai_str_set()) -> boolean().
xav_amir_rrip_val_lbl_p(Lbl, CodeLbls) ->
    case is_list(Lbl) of
        true ->
            case al_truthy(xav_rrip_nonfx_lbl_p(Lbl)) of
                true ->
                    ((not ((not (CodeLbls =:= nil orelse CodeLbls =:= [])) andalso maps:is_key(Lbl, CodeLbls))) andalso
                        ((Lbl =:= "rt_val_t") orelse
                            (Lbl =:= "rt_val_empty_str") orelse
                            (not (al_truthy(xav_str_starts_with_p(Lbl, "rt_")) orelse
                                al_truthy(xav_amir_rt_reserved_lbl_p(Lbl)) orelse
                                al_truthy(xav_amir_rt_tramp_code_lbl_p(Lbl)) orelse
                                al_truthy(xav_str_starts_with_p(Lbl, "."))))));
                false -> nil
            end;
        false -> nil
    end.

%% True when `lbl` names a raw data word user MIR may read rip-relative (op 16, value kind raw): the CPU feature flags
%% the backend tests before AVX2/FMA and FSGSBASE paths, and the profiling counters `xpc_<fid>_c` / `xpc_<fid>_t`, which
%% are also the only labels mov-ripr (op 17) may write.
% local
% -spec xav_amir_rrip_raw_lbl_p(any(), xai_str_set()) -> boolean().
xav_amir_rrip_raw_lbl_p(Lbl, CodeLbls) ->
    case is_list(Lbl) of
        true ->
            case (not ((not (CodeLbls =:= nil orelse CodeLbls =:= [])) andalso maps:is_key(Lbl, CodeLbls))) of
                true ->
                    case (Lbl =:= "rt_has_avx2_fma") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Lbl =:= "rt_has_f16c") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (Lbl =:= "rt_has_sse41") of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case (Lbl =:= "rt_has_avx512vl_dq") of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case (Lbl =:= "rt_has_fsgsbase") of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            case (Lbl =:= "rt_hash_seed") of
                                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                _ ->
                                                                    xav_str_starts_with_p(Lbl, "xpc_")
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when label `lbl` names code of the M4b trampolines entered only by the runtime itself (`_start`, the `m4b_*`
%% helpers, `xa_init_program` and the static-quote fixups `xa_qs_*`) or a C-ABI entry the backend wraps around the
%% program (`main` and the `--lib` exports `alien_*`), whose address unprivileged MIR may not take.
% local
% -spec xav_amir_rt_tramp_code_lbl_p(any()) -> boolean().
xav_amir_rt_tramp_code_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case xav_str_starts_with_p(Lbl, "_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(Lbl, "m4b_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Lbl =:= "xa_init_program") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_str_starts_with_p(Lbl, "xa_qs_") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Lbl =:= "main") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    xav_str_starts_with_p(Lbl, "alien_")
                                            end
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% Internal runtime unwind, barrier, catch-hook, thread-start, context-switch and return-guard labels unprivileged MIR
%% may never branch to, call, or address: each runs on a frame, register or thread layout only the runtime sets up
%% (rt_try_catch / rt_sb_catch and the actor catch hooks rt_w2p_actor_catch / rt_acr_actor_catch reload the xa-try,
%% sandbox or actor unwind state; rt_m4b_ur_arena_r15 is rt_unwind_return's arena step on the record in r9; the thread,
%% worker and pool-job entries (`rt_*_entry`, `rt_*_main`, `rt_*_job`), the OS-thread and GC loops (`rt_*_loop`:
%% rt_acr_node_conn_loop, rt_w2p_tcp_accept_loop, rt_w1s_gc_scan_minor_loop, ...) and the ACR worker routines
%% (`rt_*_worker`: rt_acr_par_fut_worker, rt_acr_dio_spawn_worker, rt_acr_signal_worker, ...) expect a fresh stack,
%% start descriptor or worker record; the ACR green-thread switch `rt_acr_ctx_*` and every `rt_lib_*` routine of the
%% `--lib` C ABI (rt_lib_enter, rt_lib_run_init_on_tc, ...) load rsp/rbp/rip from memory, write the GS base or call a
%% code pointer they are handed; the ACR thread-context and descriptor lifecycle wipes, frees, parks or finishes the
%% context it is handed (rt_acr_clear_tc and rt_acr_clear_desc `rep stosq` at rdi, rt_acr_scrub_tc /
%% rt_acr_scrub_qwords, every `rt_acr_tc_*` and `rt_acr_desc_*` routine, rt_acr_init_tc, the parks `rt_acr_park_*`
%% and rt_acr_reactor_wait_park, rt_acr_actor_finish, rt_acr_finish_handoff, and the raw remap wrappers
%% rt_acr_sys_mremap / rt_acr_madvise); the Tier-1 JIT installers (every `rt_w2s_jit_*` routine, such as
%% rt_w2s_jit_cli_exec and rt_w2s_jit_cli_cleanup, rt_w2s_install_jit, rt_w2s_unpack_chunks and
%% rt_w2s_cleanup_jit_chain) write and map code; rt_init_main_tc / rt_init_main_stk / rt_pal_init_fsgsbase set up the
%% thread context), and every runtime-internal sublabel (an `rt_*` label with a dot, such as
%% `rt_acr_ctx_switch.gs_done`). Audited by name against src/xa_acr*.aln and src/xa_air_rt*.aln.
% local
% -spec xav_amir_internal_unwind_p(any()) -> boolean().
xav_amir_internal_unwind_p(Lbl) ->
    case (not (is_list(Lbl) andalso (al_len(Lbl) >= 6) andalso al_truthy(string_eq_at(Lbl, 0, "rt_")))) of
        true -> nil;
        false ->
            case case al_at(Lbl, 3) of
                97 -> case string_eq_at(Lbl, 0, "rt_acr_ctx_") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case string_eq_at(Lbl, 0, "rt_acr_tc_") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case string_eq_at(Lbl, 0, "rt_acr_desc_") of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case string_eq_at(Lbl, 0, "rt_acr_scrub_") of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case string_eq_at(Lbl, 0, "rt_acr_park_") of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        ((Lbl =:= "rt_acr_actor_catch") orelse
                                                            (Lbl =:= "rt_acr_clear_tc") orelse
                                                            (Lbl =:= "rt_acr_clear_desc") orelse
                                                            (Lbl =:= "rt_acr_init_tc") orelse
                                                            (Lbl =:= "rt_acr_reactor_wait_park") orelse
                                                            (Lbl =:= "rt_acr_actor_finish") orelse
                                                            (Lbl =:= "rt_acr_finish_handoff") orelse
                                                            (Lbl =:= "rt_acr_sys_mremap") orelse
                                                            (Lbl =:= "rt_acr_madvise"))
                                                end
                                        end
                                end
                        end
                end;
                99 -> (Lbl =:= "rt_catch_barrier");
                105 -> ((Lbl =:= "rt_init_main_tc") orelse (Lbl =:= "rt_init_main_stk"));
                108 -> string_eq_at(Lbl, 0, "rt_lib_");
                109 -> (Lbl =:= "rt_m4b_ur_arena_r15");
                112 -> ((Lbl =:= "rt_pal_pthread_trampoline") orelse
                    (Lbl =:= "rt_pal_pthread_trampoline_prep") orelse
                    (Lbl =:= "rt_pal_pthread_trampoline_fini") orelse
                    (Lbl =:= "rt_pal_init_fsgsbase"));
                115 -> ((Lbl =:= "rt_sb_longjmp") orelse (Lbl =:= "rt_sb_catch"));
                116 -> ((Lbl =:= "rt_try_catch") orelse
                    (Lbl =:= "rt_tail_guard_ret") orelse
                    (Lbl =:= "rt_thr_pthread_start"));
                119 -> case string_eq_at(Lbl, 0, "rt_w2s_jit_") of
                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                    _ ->
                        ((Lbl =:= "rt_w2p_actor_catch") orelse
                            (Lbl =:= "rt_w2s_install_jit") orelse
                            (Lbl =:= "rt_w2s_unpack_chunks") orelse
                            (Lbl =:= "rt_w2s_cleanup_jit_chain"))
                end;
                _ -> nil
            end of
                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                _ ->
                    case xav_str_contains_p(Lbl, ".") of
                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                        _ ->
                            case xav_str_ends_with_p(Lbl, "_entry") of
                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                _ ->
                                    case xav_str_ends_with_p(Lbl, "_main") of
                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                        _ ->
                                            case xav_str_ends_with_p(Lbl, "_job") of
                                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                _ ->
                                                    case xav_str_ends_with_p(Lbl, "_loop") of
                                                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                        _ ->
                                                            xav_str_ends_with_p(Lbl, "_worker")
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Labels whose address unprivileged MIR may never materialize via `lea-rip` (op 15) or a quad-label data word (op 47):
%% non-returning trap/unwind trampolines (including `rt_unwind_return`, `rt_bad_ret`, `rt_b_error`, `rt_err_*`,
%% `rt_sb_do_longjmp`), internal unwind/barrier/catch-hook/thread-start/return-guard labels, the trampolines that
%% transfer to a code address passed in a register (xav-amir-tramp-target-reg, so no indirect call bypasses that
%% register's check), M4b trampoline code only the runtime enters (xav-amir-rt-tramp-code-lbl-p), and non-local
%% dot-labels (e.g. `.Lm4b_ur_noar` inside `rt_unwind_return`).
% local
% -spec xav_amir_forbid_lrip_p(any(), #{string() => V}) -> boolean().
xav_amir_forbid_lrip_p(Lbl, LocalLbls) ->
    case al_truthy(xav_trap_label_p(Lbl)) of
        true -> true;
        false -> case al_truthy(xav_amir_internal_unwind_p(Lbl)) of
            true -> true;
            false -> case (not is_list(Lbl)) of
                true -> nil;
                false -> case ((Lbl =:= "rt_tail_guard") orelse
                    (Lbl =:= "rt_tail_guard_chk") orelse
                    (Lbl =:= "rt_x64_wr_slow")) of
                    true -> true;
                    false -> case al_truthy(xav_amir_rt_tramp_code_lbl_p(Lbl)) of
                        true -> true;
                        false -> case (xav_amir_tramp_target_reg(Lbl) >= 0) of
                            true -> true;
                            false -> case (al_truthy(xav_str_starts_with_p(Lbl, ".")) andalso
                                (not maps:is_key(xav_lbl_key(Lbl), LocalLbls))) of
                                true -> true;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `lbl` is a code label some function of the dump defines in its instruction stream (code-lbls) that is
%% neither a function entry nor defined in the current function (local-lbls): the inside of another function, which
%% no rip-relative reference may name (its blocks are verified only in that function's own states).
% local
% -spec xav_amir_foreign_code_lbl_p(any(), #{string() => V}, xai_str_set(), xai_str_set()) -> boolean().
xav_amir_foreign_code_lbl_p(Lbl, LocalLbls, FnEntries, CodeLbls) ->
    case (is_list(Lbl) orelse is_number(Lbl)) of
        true ->
            begin
                K = xav_lbl_key(Lbl),
                (maps:is_key(K, CodeLbls) andalso
                    (not maps:is_key(K, FnEntries)) andalso
                    (not maps:is_key(K, LocalLbls)))
            end;
        false -> nil
    end.

%% True when byte `c` is an ASCII letter or digit, the bytes of an XAO object prefix (xav-amir-objpfx-len).
% local
% -spec xav_amir_alnum_byte_p(integer()) -> boolean().
xav_amir_alnum_byte_p(C) ->
    (((C >= 48) andalso (C =< 57)) orelse
        ((C >= 65) andalso (C =< 90)) orelse
        ((C >= 97) andalso (C =< 122))).

%% Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII letter or digit, or `n`.
% local
% -spec xav_amir_alnum_end(string(), integer(), integer()) -> integer().
xav_amir_alnum_end(S, I, N) ->
    case ((I < N) andalso al_truthy(xav_amir_alnum_byte_p(al_at(S, I)))) of
        true -> xav_amir_alnum_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Index of the first byte of `s` at or after `i` (below `n`) that is no ASCII digit, or `n`.
% local
% -spec xav_amir_digit_end(string(), integer(), integer()) -> integer().
xav_amir_digit_end(S, I, N) ->
    case ((I < N) andalso (al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
        true -> xav_amir_digit_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Index past the `_`-ended all-digit groups of `s` from `i` (below `n`): the `<idx>_` suffix the linker appends to an
%% object prefix whose hash another unit already took (`o<hash>_<idx>_`).
% local
% -spec xav_amir_digit_groups_end(string(), integer(), integer()) -> integer().
xav_amir_digit_groups_end(S, I, N) ->
    E = xav_amir_digit_end(S, I, N),
    case ((E > I) andalso (E < N) andalso (al_at(S, E) =:= 95)) of
        true -> xav_amir_digit_groups_end(S, al_wrap((E + 1)), N);
        false -> I
    end.

%% Length of the XAO object prefix label `lbl` starts with, or 0 when it has none: xa-obj-sym, xa-fn-lbl-of and
%% xa-clo-lbl-of spell a unit's labels `<prefix><ns><rest>` with an object prefix of letters and digits ended by `_`,
%% behind at most one leading `_` and followed by any `_`-ended all-digit groups (`std_`, `o<hash>_`, `o<hash>_2_`,
%% `_rt_`). A prefix never holds the `:` that ends a function namespace (`xfn:<name>`, `xclo:<name>`), never starts
%% with `x` (a namespace of its own: `xfn_<id>`, `xclo_lam_*`) and is never the C export namespace `alien_`, whose rest
%% is a user function name.
% local
% -spec xav_amir_objpfx_len(string()) -> integer().
xav_amir_objpfx_len(Lbl) ->
    N = al_len(Lbl),
    S = case ((N > 0) andalso (al_at(Lbl, 0) =:= 95)) of
        true -> 1;
        false -> 0
    end,
    E = xav_amir_alnum_end(Lbl, S, N),
    case ((E > S) andalso
        (E < N) andalso
        (al_at(Lbl, E) =:= 95) andalso
        (not (al_at(Lbl, S) =:= 120)) andalso
        (not ((al_wrap((E - S)) =:= 5) andalso al_truthy(string_eq_at(Lbl, S, "alien"))))) of
        true -> xav_amir_digit_groups_end(Lbl, al_wrap((E + 1)), N);
        false -> 0
    end.

%% True when label `lbl` lies in the user namespace `ns` (`xstr_`, `xfn_`, `xfn:`, ...): `ns` starts the label, bare or
%% right behind its XAO object prefix (xav-amir-objpfx-len). A namespace spelled anywhere else, inside a user function
%% name (`xclo:foo_xfn_1`, `xfn:foo_xsym_1`, `alien_xq_1`) or after another namespace (`xfn_foo_xbig_1`), never counts,
%% so a label lies in one namespace at most.
% local
% -spec xav_amir_user_ns_p(string(), string()) -> boolean().
xav_amir_user_ns_p(Lbl, Ns) ->
    string_eq_at(Lbl, xav_amir_objpfx_len(Lbl), Ns).

%% True when label `lbl` names a static data object the AIR backend materializes with lea-rip only to tag it at once: a
%% string or byte vector `xstr_*` / `xbx_*` (the raw `xbx_dr_*` bytes included, which are never tagged), a closure
%% `xclo_*` / `xclo:*` (by exact namespace, xav-amir-user-ns-p, so the closure `xclo:foo_xfn_1` of a function named
%% `foo_xfn_1` is one) or a static builtin closure `rt_clo_*` (but the code routines rt_clo_name and
%% rt_clo_name_in_table), never a code label of the dump, a function entry name or another runtime-reserved label. Its
%% raw address counts as a local code label (fpm key 36, xav-amir-llbl-step) until its static-object tag
%% (xav-static-data-tag-p) makes it a value, so no call, jump, trampoline, store, delivery or catch handler takes it
%% as code and every word read through it is marked too (data bytes are never code).
% local
% -spec xav_amir_static_obj_lbl_p(any(), xai_str_set()) -> boolean().
xav_amir_static_obj_lbl_p(Lbl, CodeLbls) ->
    case is_list(Lbl) of
        true ->
            case (not ((not (CodeLbls =:= nil orelse CodeLbls =:= [])) andalso
                maps:is_key(xav_lbl_key(Lbl), CodeLbls))) of
                true ->
                    case (not al_truthy(xav_amir_user_ns_p(Lbl, "xfn_"))) of
                        true ->
                            case (not al_truthy(xav_amir_user_ns_p(Lbl, "xfn:"))) of
                                true ->
                                    case case al_truthy(xav_str_starts_with_p(Lbl, "rt_clo_")) of
                                        true ->
                                            ((not (Lbl =:= "rt_clo_name")) andalso (not (Lbl =:= "rt_clo_name_in_table")));
                                        false -> nil
                                    end of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case (not al_truthy(xav_str_starts_with_p(Lbl, "rt_"))) of
                                                true ->
                                                    case (not al_truthy(xav_str_starts_with_p(Lbl, "."))) of
                                                        true ->
                                                            case (not al_truthy(xav_amir_rt_reserved_lbl_p(Lbl))) of
                                                                true ->
                                                                    case xav_amir_user_ns_p(Lbl, "xstr_") of
                                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                        _ ->
                                                                            case xav_amir_user_ns_p(Lbl, "xbx_") of
                                                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                                _ ->
                                                                                    case xav_amir_user_ns_p(Lbl, "xclo_") of
                                                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                                        _ ->
                                                                                            xav_amir_user_ns_p(Lbl, "xclo:")
                                                                                    end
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when lea-rip (op 15) may materialize label `lbl`, the classes AIR MIR takes the address of: a label of the
%% current function (local-lbls: a catch handler, jump-table arm or the own entry), a function entry of the dump or, by
%% name, an externally callable entry of another unit (xav-env-ext-call-p: `xfn:*`, `<pfx>xfn:*`, non-lambda
%% `<pfx>xfn_*`; never bare `xfn_*` or any `xfn_lam_*`), a jump table (`xjtbl_*`), a static data object
%% (xav-amir-static-obj-lbl-p) and the two dispatchers a ret-guarded `tailcall.rt` hands rt_tail_guard in r11
%% (rt_b_apply, rt_b_funcall). Never any other runtime routine or data word (`rt_sa_main_tc`, `rt_val_t`,
%% `rt_has_fsgsbase`, `rt_b_cons`, ...), a value slot or counter (`xsym_*`, `xq_*`, `xpc_*`), a runtime-reserved
%% namespace (`acr_*`, `xa_*`, `m4b_*`, `_*`, dot-labels) or a numeric label the current function does not define.
% local
% -spec xav_amir_lrip_lbl_ok_p(any(), #{string() => V}, xai_str_set(), xai_str_set()) -> boolean().
xav_amir_lrip_lbl_ok_p(Lbl, LocalLbls, FnEntries, CodeLbls) ->
    case (not (is_list(Lbl) orelse is_number(Lbl))) of
        true -> nil;
        false -> case maps:is_key(xav_lbl_key(Lbl), LocalLbls) of
            true -> true;
            false -> case maps:is_key(xav_lbl_key(Lbl), FnEntries) of
                true -> true;
                false -> case is_number(Lbl) of
                    true -> nil;
                    false -> case ((Lbl =:= "rt_b_apply") orelse (Lbl =:= "rt_b_funcall")) of
                        true -> true;
                        false -> case al_truthy(xav_amir_static_obj_lbl_p(Lbl, CodeLbls)) of
                            true -> true;
                            false -> case (al_truthy(xav_str_starts_with_p(Lbl, "rt_")) orelse
                                al_truthy(xav_str_starts_with_p(Lbl, ".")) orelse
                                al_truthy(xav_amir_rt_reserved_lbl_p(Lbl))) of
                                true -> nil;
                                false -> case xav_env_ext_call_p(Lbl) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xav_amir_user_ns_p(Lbl, "xjtbl_")
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% O(1) byte-dispatched membership test for the `rt_p*` runtime data globals (split out to stay compact).
% local
% -spec xav_amir_rt_data_global_p_p(string()) -> boolean().
xav_amir_rt_data_global_p_p(Lbl) ->
    ((Lbl =:= "rt_perm_lock") orelse
        (Lbl =:= "rt_perm_ptr") orelse
        (Lbl =:= "rt_perm_end") orelse
        (Lbl =:= "rt_perm_chunk_head") orelse
        (Lbl =:= "rt_pool_lock") orelse
        (Lbl =:= "rt_pool_inited") orelse
        (Lbl =:= "rt_pool_nworkers") orelse
        (Lbl =:= "rt_pool_wake_seq") orelse
        (Lbl =:= "rt_pool_stop") orelse
        (Lbl =:= "rt_pool_l0_lock") orelse
        (Lbl =:= "rt_pool_l0_job") orelse
        (Lbl =:= "rt_pool_l0_gen") orelse
        (Lbl =:= "rt_pool_l0_done") orelse
        (Lbl =:= "rt_pool_l0_scratch") orelse
        (Lbl =:= "rt_pool_l0_inline_job") orelse
        (Lbl =:= "rt_pool_l1_lock") orelse
        (Lbl =:= "rt_pool_l1_job") orelse
        (Lbl =:= "rt_pool_l1_done") orelse
        (Lbl =:= "rt_pool_l1_helpers") orelse
        (Lbl =:= "rt_pool_l1_inline_job") orelse
        (Lbl =:= "rt_pool_fut_lock") orelse
        (Lbl =:= "rt_pool_fut_ring") orelse
        (Lbl =:= "rt_pool_fut_head") orelse
        (Lbl =:= "rt_pool_fut_tail") orelse
        (Lbl =:= "rt_peer_lock") orelse
        (Lbl =:= "rt_peer_buckets") orelse
        (Lbl =:= "rt_proc_lock") orelse
        (Lbl =:= "rt_proc_generation") orelse
        (Lbl =:= "rt_proc_tab") orelse
        (Lbl =:= "rt_pal_futex_table")).

%% O(1) byte-dispatched membership test for runtime .data/.bss globals outside the prefix families of xav-amir-rt-data-lbl-p.
% local
% -spec xav_amir_rt_data_global_p(string(), integer()) -> boolean().
xav_amir_rt_data_global_p(Lbl, C3) ->
    case C3 of
        97 -> ((Lbl =:= "rt_arena_stack") orelse
            (Lbl =:= "rt_actor_lock") orelse
            (Lbl =:= "rt_actor_buckets"));
        99 -> ((Lbl =:= "rt_cli_call_args") orelse
            (Lbl =:= "rt_cli_argc") orelse
            (Lbl =:= "rt_cli_argv") orelse
            (Lbl =:= "rt_cli_envp") orelse
            (Lbl =:= "rt_const_roots_head") orelse
            (Lbl =:= "rt_const_frozen") orelse
            (Lbl =:= "rt_cpend_next") orelse
            (Lbl =:= "rt_conn_pend"));
        100 -> ((Lbl =:= "rt_dyn_roots_head") orelse
            (Lbl =:= "rt_dead_thr_lock") orelse
            (Lbl =:= "rt_dead_thr_head"));
        104 -> ((Lbl =:= "rt_hash_seed") orelse (Lbl =:= "rt_hs_next") orelse (Lbl =:= "rt_hs_slots"));
        106 -> (Lbl =:= "rt_jit_symtab");
        108 -> ((Lbl =:= "rt_listen_fd") orelse (Lbl =:= "rt_listen_port"));
        109 -> ((Lbl =:= "rt_mut_roots_head") orelse
            (Lbl =:= "rt_main_stk_limit") orelse
            (Lbl =:= "rt_multicore_active") orelse
            (Lbl =:= "rt_mon_fl_lock") orelse
            (Lbl =:= "rt_mon_freelist") orelse
            (Lbl =:= "rt_msg_slab_lock") orelse
            (Lbl =:= "rt_msg_slab_head") orelse
            (Lbl =:= "rt_msg_slab_cnt") orelse
            (Lbl =:= "rt_mmap_tab") orelse
            (Lbl =:= "rt_media_hw_flags"));
        110 -> ((Lbl =:= "rt_node_id") orelse
            (Lbl =:= "rt_next_local_id") orelse
            (Lbl =:= "rt_nur_rsv_base") orelse
            (Lbl =:= "rt_nur_rsv_end"));
        112 -> xav_amir_rt_data_global_p_p(Lbl);
        114 -> ((Lbl =:= "rt_rem_head") orelse
            (Lbl =:= "rt_remote_pend") orelse
            (Lbl =:= "rt_rl_stdin_poison"));
        115 -> ((Lbl =:= "rt_static_roots_start") orelse
            (Lbl =:= "rt_static_roots_end") orelse
            (Lbl =:= "rt_str_empty") orelse
            (Lbl =:= "rt_sym_lock") orelse
            (Lbl =:= "rt_sym_buckets") orelse
            (Lbl =:= "rt_semi_size") orelse
            (Lbl =:= "rt_shm_generation") orelse
            (Lbl =:= "rt_shm_tab"));
        116 -> (Lbl =:= "rt_tcp_conn_cnt");
        117 -> ((Lbl =:= "rt_user_cli_list") orelse
            (Lbl =:= "rt_ux_fd_lock") orelse
            (Lbl =:= "rt_ux_fd_generation") orelse
            (Lbl =:= "rt_unix_fd_tab") orelse
            (Lbl =:= "rt_uring_tab"));
        119 -> (Lbl =:= "rt_weak_swept");
        120 -> ((Lbl =:= "rt_xf_blk_lock") orelse (Lbl =:= "rt_xf_blk_head") orelse (Lbl =:= "rt_xf_blk_cnt"));
        _ -> nil
    end.

%% True when label `lbl` names a runtime data word or static object rather than code, which no direct call or jump may
%% target (its bytes are no instructions): the data tables `rt_d_*` (every `'data` declaration of the AIR runtime), the
%% feature flags `rt_has_*`, the main thread-context saves `rt_sa_*`, the option words `rt_opt_*`, the static builtin
%% closures `rt_clo_*` (but the code routines rt_clo_name and rt_clo_name_in_table) and `rt_acr_clo_*`, the value
%% slots rt_val_t and rt_val_empty_str, and the runtime data globals. Audited by name against src/xa_air_rt*.aln,
%% src/xa_acr_runtime.aln and src/xa_comp_mod*.aln.
% local
% -spec xav_amir_rt_data_lbl_p(any()) -> boolean().
xav_amir_rt_data_lbl_p(Lbl) ->
    case (not (is_list(Lbl) andalso (al_len(Lbl) >= 5) andalso al_truthy(string_eq_at(Lbl, 0, "rt_")))) of
        true -> nil;
        false ->
            C3 = al_at(Lbl, 3),
            case case C3 of
                97 -> string_eq_at(Lbl, 0, "rt_acr_clo_");
                99 -> case al_truthy(string_eq_at(Lbl, 0, "rt_clo_")) of
                    true ->
                        ((not (Lbl =:= "rt_clo_name")) andalso (not (Lbl =:= "rt_clo_name_in_table")));
                    false -> nil
                end;
                100 -> string_eq_at(Lbl, 0, "rt_d_");
                104 -> string_eq_at(Lbl, 0, "rt_has_");
                111 -> string_eq_at(Lbl, 0, "rt_opt_");
                115 -> string_eq_at(Lbl, 0, "rt_sa_");
                118 -> ((Lbl =:= "rt_val_t") orelse (Lbl =:= "rt_val_empty_str"));
                _ -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_amir_rt_data_global_p(Lbl, C3)
            end
    end.

%% Scan one MIR instruction list `insts` for D4a privileged ISA opcodes (`227..234`, `237`) with zero helper calls.
% local
% -spec xav_amir_unpriv_d4a_insts(any(), string(), integer()) -> string() | nil.
xav_amir_unpriv_d4a_insts(Insts, FnName, Idx) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                al_truthy(begin
                    Op = al_car(Ins),
                    case al_truthy(fixnump(Op)) of
                        true ->
                            ((Op >= 227) andalso ((Op =< 234) orelse (Op =:= 237)));
                        false -> nil
                    end
                end)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden privileged ISA op in unprivileged AIR-bound MIR: " ++ al_str(al_car(Ins)));
                false -> xav_amir_unpriv_d4a_insts(al_cdr(Insts), FnName, al_wrap((Idx + 1)))
            end
    end.

%% Reject any D4a privileged ISA opcode (`227..234`, `237`) across all MIR entries of an unprivileged AIR-bound dump.
% -spec xav_amir_check_unpriv_d4a_fns(any()) -> string() | nil.
xav_amir_check_unpriv_d4a_fns(MirFns) ->
    case (MirFns =:= nil orelse MirFns =:= []) of
        true -> nil;
        false ->
            Fe = al_car(MirFns),
            T4 = case ((is_list(Fe) andalso Fe =/= []) andalso
                al_pairp(al_cdr(Fe)) andalso
                al_pairp(al_cdr(al_cdr(Fe))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(Fe))))) of
                true -> al_cdr(al_cdr(al_cdr(al_cdr(Fe))));
                false -> nil
            end,
            E = case ((is_list(T4) andalso T4 =/= []) andalso al_pairp(al_car(T4))) of
                true -> xav_amir_unpriv_d4a_insts(al_car(T4), al_str(al_car(Fe)), 0);
                false -> nil
            end,
            case (not (E =:= nil orelse E =:= [])) of
                true -> E;
                false -> xav_amir_check_unpriv_d4a_fns(al_cdr(MirFns))
            end
    end.

%% True when x86-64 bounds-option value `bopts` enables linked-image CPU-feature FMA/F16C opcodes (`t` or odd bitmask).
% local
% -spec xav_bopts_fpx_p(any()) -> boolean().
xav_bopts_fpx_p(Bopts) ->
    case (Bopts =:= true) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(fixnump(Bopts)) of true -> (not ((Bopts band 1) =:= 0)); false -> nil end
    end.

%% True when x86-64 bounds-option value `bopts` enables the narrow Typed Alien-S `l.isa` matrix under `--strict-unpriv`.
% local
% -spec xav_bopts_priv_p(any()) -> boolean().
xav_bopts_priv_p(Bopts) ->
    case al_truthy(fixnump(Bopts)) of true -> (not ((Bopts band 2) =:= 0)); false -> nil end.

%% Validate D4a privileged & entropy x86-64 MIR opcodes `227..237` (rejecting privileged ops under `--strict-unpriv`
%% unless `--allow-priv-isa` is also active).
% local
% -spec xav_amir_check_d4a_isa(any(), string(), integer(), boolean(), boolean(), integer(), integer()) -> string() | nil.
xav_amir_check_d4a_isa(Ins, FnName, Idx, StrictP, AllowPriv, Op, Alen) ->
    case ((Op =:= 235) orelse (Op =:= 236)) of
        true -> case ((Alen =:= 2) andalso al_truthy(xav_reg_ok_p(xav_i1(Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid rdrand/rdseed operand in op " ++ al_str(Op))
        end;
        false -> case (al_truthy(StrictP) andalso (not al_truthy(AllowPriv))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden privileged ISA op under --strict-unpriv: " ++ al_str(Op));
            false -> case (not (Alen =:= 1)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": unexpected operands on 0-arg op " ++ al_str(Op));
                false -> nil
            end
        end
    end.

%% Validate 128-bit lane-selector AVX2 opcodes `257`/`258` and AVX `vcmppd` (`270`, 5-bit predicate `0..31`).
% local
% -spec xav_amir_check_avx2_lane(any(), string(), integer(), integer(), integer()) -> string() | nil.
xav_amir_check_avx2_lane(Ins, FnName, Idx, Op, Alen) ->
    case (Op =:= 257) of
        true -> case ((Alen =:= 5) andalso
            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
            al_truthy(xav_reg_ok_p(xav_i3(Ins))) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            ((xav_i4(Ins) =:= 0) orelse (xav_i4(Ins) =:= 1))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid vinserti128 operand in op 257")
        end;
        false -> case (Op =:= 270) of
            true -> case ((Alen =:= 5) andalso
                al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                al_truthy(xav_reg_ok_p(xav_i3(Ins))) andalso
                al_truthy(fixnump(xav_i4(Ins))) andalso
                (xav_i4(Ins) >= 0) andalso
                (xav_i4(Ins) =< 31)) of
                true -> nil;
                false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid vcmppd operand in op 270")
            end;
            false -> case ((Alen =:= 4) andalso
                al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                al_truthy(fixnump(xav_i3(Ins))) andalso
                ((xav_i3(Ins) =:= 0) orelse (xav_i3(Ins) =:= 1))) of
                true -> nil;
                false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid vextracti128 operand in op 258")
            end
        end
    end.

%% Check structure and operand bounds for AIR-emitted x86-64 MIR via O(1) `case op` dispatch.
%% Handles extended opcodes (AIR SIMD 164..176, FSGSBASE 177..178, paddb 179, movdqu-xrip 180, pcmpgtb 181, ror r64 183,
%% minsd/maxsd 184..185, I/O fences 186, scale-1 SIB qword load/store 187/188, tzcnt 189, SIB qword read-modify-write 190, align32 191,
%% SSE SIB movsd/movss 196/197, SIB vector moves 210/211, AVX2 int 249..260; rejects Win64
%% probe 182); label ops route to `xav-amir-check-inst-labels`.
% -spec xav_amir_check_inst_bounds(any(), string(), integer(), #{string() => V}, xai_str_set(), xai_str_set(), boolean(), any()) -> any().
xav_amir_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries, CodeLbls, StrictP, Bopts) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": MIR instruction is not a list");
        false ->
            Op = al_car(Ins),
            Alen = xav_list_len(Ins),
            case ((not is_number(Op)) orelse
                (Op < 0) orelse
                (Op > 272) orelse
                (Op =:= 146) orelse
                (Op =:= 147) orelse
                (Op =:= 149) orelse
                (Op =:= 182)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": MIR opcode out of range 0..272: " ++ al_str(Op));
                false ->
                    case Op of
                        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 17; AlCase_1 =:= 47; AlCase_1 =:= 180 -> xav_amir_check_inst_labels(Ins, FnName, Idx, LocalLbls, FnEntries, CodeLbls, StrictP, Op, Alen);
                        AlCase_2 when AlCase_2 =:= 177; AlCase_2 =:= 178 -> case (not ((Alen =:= 2) andalso al_truthy(xav_reg_ok_p(xav_i1(Ins))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid FSGSBASE reg operand in op " ++ al_str(Op));
                            false -> case (Op =:= 177) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rdgsbase: the GS base is the thread-context pointer");
                                false -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden wrgsbase: the GS base is the thread-context pointer")
                            end
                        end;
                        AlCase_3 when AlCase_3 =:= 164; AlCase_3 =:= 165; AlCase_3 =:= 166; AlCase_3 =:= 167; AlCase_3 =:= 168; AlCase_3 =:= 169; AlCase_3 =:= 170; AlCase_3 =:= 173; AlCase_3 =:= 214; AlCase_3 =:= 256; AlCase_3 =:= 259; AlCase_3 =:= 260; AlCase_3 =:= 271; AlCase_3 =:= 272 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SIMD reg-reg operand in op " ++ al_str(Op))
                        end;
                        263 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid reg-reg operand in op 263")
                        end;
                        171 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid vpmovsxdq-ym operand in op 171")
                        end;
                        AlCase_4 when AlCase_4 =:= 215; AlCase_4 =:= 216; AlCase_4 =:= 225; AlCase_4 =:= 226 -> xav_check_fpx_inst(Ins, FnName, Idx, Op, Alen);
                        AlCase_5 when AlCase_5 =:= 217; AlCase_5 =:= 218; AlCase_5 =:= 219; AlCase_5 =:= 220; AlCase_5 =:= 221; AlCase_5 =:= 222; AlCase_5 =:= 223; AlCase_5 =:= 224 -> xav_check_fpx_inst(Ins, FnName, Idx, Op, Alen);
                        AlCase_6 when AlCase_6 =:= 172; AlCase_6 =:= 174; AlCase_6 =:= 175; AlCase_6 =:= 176; AlCase_6 =:= 212; AlCase_6 =:= 213; AlCase_6 =:= 249; AlCase_6 =:= 250; AlCase_6 =:= 251; AlCase_6 =:= 252; AlCase_6 =:= 264; AlCase_6 =:= 268; AlCase_6 =:= 269 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid VEX yyy operand in op " ++ al_str(Op))
                        end;
                        AlCase_7 when AlCase_7 =:= 40; AlCase_7 =:= 42; AlCase_7 =:= 44; AlCase_7 =:= 187; AlCase_7 =:= 120; AlCase_7 =:= 246; AlCase_7 =:= 247 -> case (not (((Alen =:= 4) orelse (Alen =:= 5)) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins))) andalso
                            ((Alen =:= 4) orelse al_truthy(xav_i32_ok_p(xav_i4(Ins)))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SIB load operand in op " ++ al_str(Op));
                            false -> case (xav_i3(Ins) =:= 4) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rsp (reg 4) as SIB index in op " ++ al_str(Op));
                                false -> nil
                            end
                        end;
                        AlCase_8 when AlCase_8 =:= 196; AlCase_8 =:= 197 -> case (not ((Alen =:= 6) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i4(Ins))) andalso
                            al_truthy(fixnump(al_nth(5, Ins))) andalso
                            (al_nth(5, Ins) >= 0) andalso
                            (al_nth(5, Ins) =< 3))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SSE SIB load operand in op " ++ al_str(Op));
                            false -> case (xav_i3(Ins) =:= 4) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rsp (reg 4) as SIB index in op " ++ al_str(Op));
                                false -> nil
                            end
                        end;
                        AlCase_9 when AlCase_9 =:= 210; AlCase_9 =:= 211 -> case (not ((Alen =:= 7) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i4(Ins))) andalso
                            al_truthy(fixnump(xav_i5(Ins))) andalso
                            (xav_i5(Ins) >= 0) andalso
                            (xav_i5(Ins) =< 3) andalso
                            al_truthy(fixnump(al_nth(6, Ins))) andalso
                            (al_nth(6, Ins) >= 0) andalso
                            (al_nth(6, Ins) =< 3))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SIB vector move operand in op " ++ al_str(Op));
                            false -> case (case (Op =:= 211) of
                                true -> xav_i2(Ins);
                                false -> xav_i3(Ins)
                            end =:= 4) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rsp (reg 4) as SIB index in op " ++ al_str(Op));
                                false -> nil
                            end
                        end;
                        AlCase_10 when AlCase_10 =:= 41; AlCase_10 =:= 43; AlCase_10 =:= 45; AlCase_10 =:= 188; AlCase_10 =:= 248 -> case (not (((Alen =:= 4) orelse (Alen =:= 5)) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins))) andalso
                            ((Alen =:= 4) orelse al_truthy(xav_i32_ok_p(xav_i4(Ins)))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SIB store operand in op " ++ al_str(Op));
                            false -> case (xav_i2(Ins) =:= 4) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rsp (reg 4) as SIB index in op " ++ al_str(Op));
                                false -> nil
                            end
                        end;
                        140 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_valid_cc_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid setcc operand in op 140")
                        end;
                        141 -> case ((Alen =:= 2) andalso al_truthy(xav_reg_ok_p(xav_i1(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid movzx-rb operand in op 141")
                        end;
                        142 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid mov-mi64 operand in op 142")
                        end;
                        AlCase_11 when AlCase_11 =:= 143; AlCase_11 =:= 245; AlCase_11 =:= 261 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid movsx/movzx-rm operand in op " ++ al_str(Op))
                        end;
                        144 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid mov-mr16 operand in op 144")
                        end;
                        145 -> case ((Alen =:= 4) andalso
                            al_truthy(fixnump(xav_i1(Ins))) andalso
                            ((xav_i1(Ins) =:= 8) orelse (xav_i1(Ins) =:= 16) orelse (xav_i1(Ins) =:= 32)) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid movsx-rr operand in op 145")
                        end;
                        148 -> case (not ((Alen =:= 6) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins))) andalso
                            al_truthy(fixnump(xav_i4(Ins))) andalso
                            (xav_i4(Ins) >= 0) andalso
                            (xav_i4(Ins) =< 3) andalso
                            al_truthy(xav_i32_ok_p(xav_i5(Ins))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid lea-sib operand in op 148");
                            false -> case (xav_i3(Ins) =:= 4) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rsp (reg 4) as lea-sib index in op 148");
                                false -> nil
                            end
                        end;
                        150 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_i32_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid mov-gsi64 operand in op 150")
                        end;
                        151 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid movdqu-mx operand in op 151")
                        end;
                        AlCase_12 when AlCase_12 =:= 152; AlCase_12 =:= 153; AlCase_12 =:= 154; AlCase_12 =:= 156; AlCase_12 =:= 158; AlCase_12 =:= 159; AlCase_12 =:= 160; AlCase_12 =:= 179; AlCase_12 =:= 181; AlCase_12 =:= 184; AlCase_12 =:= 185; AlCase_12 =:= 192; AlCase_12 =:= 193; AlCase_12 =:= 194; AlCase_12 =:= 195; AlCase_12 =:= 198; AlCase_12 =:= 199; AlCase_12 =:= 200; AlCase_12 =:= 201; AlCase_12 =:= 202; AlCase_12 =:= 203; AlCase_12 =:= 204; AlCase_12 =:= 205; AlCase_12 =:= 206; AlCase_12 =:= 208; AlCase_12 =:= 209; AlCase_12 =:= 240; AlCase_12 =:= 241; AlCase_12 =:= 242 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SSE/SHA-NI reg-reg operand in op " ++ al_str(Op))
                        end;
                        AlCase_13 when AlCase_13 =:= 155; AlCase_13 =:= 157; AlCase_13 =:= 239; AlCase_13 =:= 253; AlCase_13 =:= 254; AlCase_13 =:= 255; AlCase_13 =:= 262; AlCase_13 =:= 265 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(fixnump(xav_i3(Ins))) andalso
                            (xav_i3(Ins) >= 0) andalso
                            (xav_i3(Ins) =< 255)) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SSE/SSSE3 xxi imm8 operand in op " ++ al_str(Op))
                        end;
                        AlCase_14 when AlCase_14 =:= 257; AlCase_14 =:= 258; AlCase_14 =:= 270 -> xav_amir_check_avx2_lane(Ins, FnName, Idx, Op, Alen);
                        AlCase_15 when AlCase_15 =:= 161; AlCase_15 =:= 162 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid scalar FMA operands")
                        end;
                        163 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid xor-rr32 operands")
                        end;
                        53 -> case al_truthy(StrictP) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden raw syscall under --strict-unpriv");
                            false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
                        end;
                        AlCase_16 when AlCase_16 =:= 227; AlCase_16 =:= 228; AlCase_16 =:= 229; AlCase_16 =:= 230; AlCase_16 =:= 231; AlCase_16 =:= 232; AlCase_16 =:= 233; AlCase_16 =:= 234; AlCase_16 =:= 235; AlCase_16 =:= 236; AlCase_16 =:= 237 -> xav_amir_check_d4a_isa(Ins, FnName, Idx, StrictP, xav_bopts_priv_p(Bopts), Op, Alen);
                        183 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(fixnump(xav_i2(Ins))) andalso
                            (xav_i2(Ins) >= 0) andalso
                            (xav_i2(Ins) =< 63)) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": rotate immediate out of 0..63 in op 183")
                        end;
                        186 -> case ((Alen =:= 2) andalso
                            al_truthy(fixnump(xav_i1(Ins))) andalso
                            (xav_i1(Ins) >= 0) andalso
                            (xav_i1(Ins) =< 2)) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": fence kind out of 0..2 in op 186")
                        end;
                        190 -> case (not ((Alen =:= 6) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i4(Ins))) andalso
                            al_truthy(fixnump(xav_i5(Ins))) andalso
                            (xav_i5(Ins) >= 23) andalso
                            (xav_i5(Ins) =< 27))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SIB read-modify-write operand in op 190");
                            false -> case (xav_i2(Ins) =:= 4) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rsp (reg 4) as SIB index in op 190");
                                false -> nil
                            end
                        end;
                        AlCase_17 when AlCase_17 =:= 191; AlCase_17 =:= 267 -> case ((Alen =:= 1) orelse
                            ((Alen =:= 2) andalso
                                al_truthy(fixnump(xav_i1(Ins))) andalso
                                (xav_i1(Ins) >= 0) andalso
                                (xav_i1(Ins) =< case (Op =:= 267) of
                                    true -> 63;
                                    false -> 31
                                end))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid align operand in op " ++ al_str(Op))
                        end;
                        189 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid tzcnt-rr operands")
                        end;
                        AlCase_18 when AlCase_18 =:= 207; AlCase_18 =:= 238 -> case ((Alen =:= 2) andalso al_truthy(xav_reg_ok_p(xav_i1(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid unary reg operand in op " ++ al_str(Op))
                        end;
                        266 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid add32-ri operands")
                        end;
                        _ -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
                    end
            end
    end.

%% Label, branch-target and rip-relative checks of xav-amir-check-inst-bounds via O(1) `case op` dispatch.
% local
% -spec xav_amir_check_inst_labels(list(), string(), integer(), #{string() => V}, xai_str_set(), xai_str_set(), boolean(), any(), integer()) -> any().
xav_amir_check_inst_labels(Ins, FnName, Idx, LocalLbls, FnEntries, CodeLbls, StrictP, Op, Alen) ->
    case Op of
        0 -> case ((Alen =:= 2) andalso al_truthy(xav_amir_rt_reserved_lbl_p(xav_i1(Ins)))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden label definition in a runtime-reserved namespace: " ++ al_str(xav_i1(Ins)));
            false -> case ((Alen =:= 2) andalso
                is_list(xav_i1(Ins)) andalso
                (not al_truthy(string_eq_at(xav_i1(Ins), 0, "rt_"))) andalso
                (not al_truthy(xav_amir_text_lbl_ok_p(xav_i1(Ins), (Idx =:= 0))))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden label definition outside the user code namespaces: " ++ al_str(xav_i1(Ins)));
                false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
            end
        end;
        AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6 -> case ((Alen =:= 3) andalso
            al_truthy(xav_valid_cc_p(xav_i1(Ins))) andalso
            al_truthy(xav_lbl_operand_ok_p(xav_i2(Ins))) andalso
            (not maps:is_key(xav_lbl_key(xav_i2(Ins)), LocalLbls)) andalso
            maps:is_key(xav_lbl_key(xav_i2(Ins)), FnEntries)) of
            true -> nil;
            false -> case ((Alen =:= 3) andalso is_list(xav_i2(Ins))) of
                true -> Tgt = xav_i2(Ins),
                case al_truthy(string_eq_at(Tgt, 0, "rt_")) of
                    true -> case (Tgt =:= "rt_x64_wr_slow") of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden conditional branch to call-only runtime leaf: " ++ Tgt);
                        false -> case (not al_truthy(case al_truthy(StrictP) of
                            true -> xav_amir_rt_strict_unpriv_p(Tgt);
                            false -> xav_amir_rt_callable_p(Tgt)
                        end)) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden conditional branch to non-user-callable runtime routine: " ++ Tgt);
                            false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
                        end
                    end;
                    false -> case (al_truthy(StrictP) andalso al_truthy(xav_amir_strict_cross_unit_lbl_p(Tgt, FnEntries))) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit conditional branch under --strict-unpriv: " ++ Tgt);
                        false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
                    end
                end;
                false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
            end
        end;
        AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8; AlCase_2 =:= 9 -> case ((Alen =:= 2) andalso is_list(xav_i1(Ins))) of
            true ->
                Tgt_1 = xav_i1(Ins),
                case al_truthy(string_eq_at(Tgt_1, 0, "rt_")) of
                    true -> case al_truthy(xav_amir_internal_unwind_p(Tgt_1)) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden branch/call to internal runtime unwind trampoline: " ++ Tgt_1);
                        false -> case al_truthy(xav_amir_rt_data_lbl_p(Tgt_1)) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden branch/call to a runtime data label: " ++ Tgt_1);
                            false -> case ((not (Op =:= 9)) andalso (Tgt_1 =:= "rt_x64_wr_slow")) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden tail jump to call-only runtime leaf: " ++ Tgt_1);
                                false -> case (not al_truthy(xav_amir_rt_callable_fast_p(Tgt_1))) of
                                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden branch/call to non-user-callable runtime routine: " ++ Tgt_1);
                                    false -> case (al_truthy(StrictP) andalso (not al_truthy(xav_amir_rt_strict_unpriv_fast_p(Tgt_1)))) of
                                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden effectful runtime routine under --strict-unpriv: " ++ Tgt_1);
                                        false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (al_truthy(StrictP) andalso al_truthy(xav_amir_strict_cross_unit_lbl_p(Tgt_1, FnEntries))) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit call/jump under --strict-unpriv: " ++ Tgt_1);
                        false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
                    end
                end;
            false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
        end;
        15 -> case (not ((Alen =:= 3) andalso
            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
            al_truthy(xav_lbl_operand_ok_p(xav_i2(Ins))))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid rip-load operand in op 15");
            false -> case al_truthy(xav_amir_forbid_lrip_p(xav_i2(Ins), LocalLbls)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden lea-rip of trap/unwind/non-local label: " ++ al_str(xav_i2(Ins)));
                false -> case al_truthy(xav_amir_foreign_code_lbl_p(xav_i2(Ins), LocalLbls, FnEntries, CodeLbls)) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": rip-relative reference to another function's internal code label: " ++ al_str(xav_i2(Ins)));
                    false -> case (not al_truthy(xav_amir_lrip_lbl_ok_p(xav_i2(Ins), LocalLbls, FnEntries, CodeLbls))) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden lea-rip of a label outside the user code and static data namespaces: " ++ al_str(xav_i2(Ins)));
                        false -> case (al_truthy(StrictP) andalso (not al_truthy(xav_amir_clo_strict_unpriv_p(xav_i2(Ins))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden lea-rip of effectful builtin closure under --strict-unpriv: " ++ al_str(xav_i2(Ins)));
                            false -> case (al_truthy(StrictP) andalso al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(Ins), FnEntries))) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit lea-rip under --strict-unpriv: " ++ al_str(xav_i2(Ins)));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end;
        16 -> case ((Alen =:= 3) andalso
            al_truthy(xav_amir_foreign_code_lbl_p(xav_i2(Ins), LocalLbls, FnEntries, CodeLbls))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": rip-relative reference to another function's internal code label: " ++ al_str(xav_i2(Ins)));
            false -> case ((Alen =:= 3) andalso
                (not al_truthy(xav_amir_rrip_val_lbl_p(xav_i2(Ins), CodeLbls))) andalso
                (not al_truthy(xav_amir_rrip_raw_lbl_p(xav_i2(Ins), CodeLbls)))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden mov-rrip of a label that is no value slot, flag or counter: " ++ al_str(xav_i2(Ins)));
                false -> case (al_truthy(StrictP) andalso
                    (Alen =:= 3) andalso
                    al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(Ins), FnEntries))) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit mov-rrip under --strict-unpriv: " ++ al_str(xav_i2(Ins)));
                    false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
                end
            end
        end;
        17 -> case ((Alen =:= 3) andalso
            al_truthy(xav_amir_foreign_code_lbl_p(xav_i1(Ins), LocalLbls, FnEntries, CodeLbls))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": rip-relative reference to another function's internal code label: " ++ al_str(xav_i1(Ins)));
            false -> case ((Alen =:= 3) andalso
                (not (is_list(xav_i1(Ins)) andalso al_truthy(string_eq_at(xav_i1(Ins), 0, "xpc_"))))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden mov-ripr to a label that is no profiling counter: " ++ al_str(xav_i1(Ins)));
                false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
            end
        end;
        47 -> case ((Alen =:= 2) andalso
            al_truthy(xav_lbl_operand_ok_p(xav_i1(Ins))) andalso
            (al_truthy(begin
                    K = xav_lbl_key(xav_i1(Ins)),
                    (maps:is_key(K, CodeLbls) andalso (not maps:is_key(K, FnEntries)))
                end) orelse
                (is_list(xav_i1(Ins)) andalso al_truthy(xav_amir_user_ns_p(xav_i1(Ins), "xjtbl_"))) orelse
                al_truthy(xav_amir_forbid_lrip_p(xav_i1(Ins), LocalLbls)) orelse
                (not al_truthy(xav_amir_lrip_lbl_ok_p(xav_i1(Ins), LocalLbls, FnEntries, CodeLbls))) orelse
                (al_truthy(StrictP) andalso (not al_truthy(xav_amir_clo_strict_unpriv_p(xav_i1(Ins))))) orelse
                (al_truthy(StrictP) andalso al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i1(Ins), FnEntries))))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": quad-label data word names a non-entry code label or forbidden runtime label: " ++ al_str(xav_i1(Ins)));
            false -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
        end;
        180 -> case (not ((Alen =:= 3) andalso
            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
            al_truthy(xav_lbl_operand_ok_p(xav_i2(Ins))))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid movdqu-xrip operand in op 180");
            false -> case (not al_truthy(xav_amir_static_obj_lbl_p(xav_i2(Ins), CodeLbls))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden movdqu-xrip of a non-static-data label: " ++ al_str(xav_i2(Ins)));
                false -> case (al_truthy(StrictP) andalso al_truthy(xav_amir_strict_cross_unit_lbl_p(xav_i2(Ins), FnEntries))) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit movdqu-xrip under --strict-unpriv: " ++ al_str(xav_i2(Ins)));
                    false -> nil
                end
            end
        end;
        _ -> xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries)
    end.

%% Validate register indices, immediates, and jump/call targets for every lowered x86-64 MIR instruction in a function.
% -spec xav_amir_check_bounds_loop(list(), integer(), string(), #{string() => V}, xai_str_set(), xai_str_set(), boolean(), any()) -> any().
xav_amir_check_bounds_loop(Insts, Idx, FnName, LocalLbls, FnEntries, CodeLbls, StrictP, Bopts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false ->
            E = xav_amir_check_inst_bounds(
                al_car(Insts),
                FnName,
                Idx,
                LocalLbls,
                FnEntries,
                CodeLbls,
                StrictP,
                Bopts
            ),
            case (not (E =:= nil orelse E =:= [])) of
                true -> E;
                false ->
                    xav_amir_check_bounds_loop(
                        al_cdr(Insts),
                        al_wrap((Idx + 1)),
                        FnName,
                        LocalLbls,
                        FnEntries,
                        CodeLbls,
                        StrictP,
                        Bopts
                    )
            end
    end.

%% True when `insts` contains any FMA3/F16C/SSE4.1/AVX-512VL+DQ opcode (`215`, `216`, `225`, `226`, `262`, `264`, `265`) requiring CPU feature guard proof.
% local
% -spec xav_amir_has_fpx_op_p(list()) -> boolean().
xav_amir_has_fpx_op_p(Insts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_car(al_car(Insts)),
            ((Op =:= 215) orelse
                (Op =:= 216) orelse
                (Op =:= 225) orelse
                (Op =:= 226) orelse
                (Op =:= 262) orelse
                (Op =:= 264) orelse
                (Op =:= 265))
        end) of
            true -> true;
            false -> xav_amir_has_fpx_op_p(al_cdr(Insts))
        end
    end.

%% Read GPR `r`'s 3-bit feature-flag tag (`0` none, `1` `rt_has_avx2_fma`, `2` `rt_has_f16c`, `3` `rt_has_sse41`, `4` `rt_has_avx512vl_dq`) from packed mask `rm`.
% local
% -spec xav_fpx_rm_get(integer(), integer()) -> integer().
xav_fpx_rm_get(Rm, R) ->
    ((Rm bsr (al_wrap((R * 3)) band 63)) band 7).

%% Set GPR `r`'s 3-bit feature-flag tag in packed mask `rm` to `v` (`0..4`).
% local
% -spec xav_fpx_rm_set(integer(), integer(), integer()) -> integer().
xav_fpx_rm_set(Rm, R, V) ->
    Sh = al_wrap((R * 3)),
    ((Rm band (al_wrap((7 bsl (Sh band 63))) bxor 281474976710655)) bor al_wrap((V bsl (Sh band 63)))).

%% Clear every GPR in `wmask` from packed 32-bit feature-flag register map `rm`.
% local
% -spec xav_fpx_rm_clr_mask(integer(), integer(), integer()) -> integer().
xav_fpx_rm_clr_mask(Rm, Wmask, R) ->
    case ((Rm =:= 0) orelse (Wmask =:= 0) orelse (R >= 16)) of
        true -> Rm;
        false -> case ((Wmask band 1) =:= 0) of
            true -> xav_fpx_rm_clr_mask(Rm, (Wmask bsr 1), al_wrap((R + 1)));
            false -> xav_fpx_rm_clr_mask(xav_fpx_rm_set(Rm, R, 0), (Wmask bsr 1), al_wrap((R + 1)))
        end
    end.

%% Pointwise intersection of two packed feature-flag register maps `ra` and `rb`.
% local
% -spec xav_fpx_rm_meet(integer(), integer(), integer(), integer()) -> integer().
xav_fpx_rm_meet(Ra, Rb, R, Acc) ->
    case ((Ra =:= 0) orelse (Rb =:= 0) orelse (R >= 16)) of
        true -> Acc;
        false -> Va = xav_fpx_rm_get(Ra, R),
        Vb = xav_fpx_rm_get(Rb, R),
        xav_fpx_rm_meet(
            Ra,
            Rb,
            al_wrap((R + 1)),
            case ((Va > 0) andalso (Va =:= Vb)) of
                true -> xav_fpx_rm_set(Acc, R, Va);
                false -> Acc
            end
        )
    end.

%% Intersect two `[rbp+disp] -> flag-id` spill-slot maps at a CFG merge point.
% local
% -spec xav_fpx_sm_meet(map(), map(), list(), map()) -> map().
xav_fpx_sm_meet(A, B, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Va = maps:get(K, A, nil),
            Vb = maps:get(K, B, nil),
            xav_fpx_sm_meet(
                A,
                B,
                al_cdr(Ks),
                case ((not (Va =:= nil orelse Va =:= [])) andalso (Va =:= Vb)) of
                    true -> al_put(Acc, K, Va);
                    false -> Acc
                end
            )
    end.

%% Drop every 8-byte spill slot in `sm` overlapping `[wdisp, wdisp + 8)`.
% local
% -spec xav_fpx_sm_kill(map(), list(), integer(), map()) -> map().
xav_fpx_sm_kill(Sm, Ks, Wdisp, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            D = al_car(Ks),
            xav_fpx_sm_kill(
                Sm,
                al_cdr(Ks),
                Wdisp,
                case ((D < al_wrap((Wdisp + 8))) andalso (al_wrap((D + 8)) > Wdisp)) of
                    true -> Acc;
                    false -> al_put(Acc, D, maps:get(D, Sm, nil))
                end
            )
    end.

%% True when MIR opcode `op` never modifies EFLAGS on x86-64.
% local
% -spec xav_fpx_keep_flags_p(integer()) -> boolean().
xav_fpx_keep_flags_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 17; AlCase_1 =:= 18; AlCase_1 =:= 19; AlCase_1 =:= 79; AlCase_1 =:= 80; AlCase_1 =:= 142 -> true;
        _ -> nil
    end.

%% True when MIR opcode `op` writes no stack memory (safe to preserve `[rbp+disp]` spill-slot facts).
% local
% -spec xav_fpx_keep_sm_p(integer()) -> boolean().
xav_fpx_keep_sm_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 76; AlCase_1 =:= 79; AlCase_1 =:= 80; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 92; AlCase_1 =:= 93; AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 97; AlCase_1 =:= 140; AlCase_1 =:= 141; AlCase_1 =:= 163; AlCase_1 =:= 215; AlCase_1 =:= 216; AlCase_1 =:= 217; AlCase_1 =:= 218; AlCase_1 =:= 219; AlCase_1 =:= 220; AlCase_1 =:= 221; AlCase_1 =:= 222; AlCase_1 =:= 223; AlCase_1 =:= 224; AlCase_1 =:= 225; AlCase_1 =:= 226; AlCase_1 =:= 249; AlCase_1 =:= 250; AlCase_1 =:= 251; AlCase_1 =:= 252; AlCase_1 =:= 253; AlCase_1 =:= 254; AlCase_1 =:= 255; AlCase_1 =:= 256; AlCase_1 =:= 257; AlCase_1 =:= 258; AlCase_1 =:= 259; AlCase_1 =:= 260; AlCase_1 =:= 262; AlCase_1 =:= 263; AlCase_1 =:= 264; AlCase_1 =:= 265; AlCase_1 =:= 266; AlCase_1 =:= 268; AlCase_1 =:= 269; AlCase_1 =:= 270; AlCase_1 =:= 271; AlCase_1 =:= 272 -> true;
        _ -> nil
    end.

%% Sound abstract step of MIR feature-guard state `#(gm rm sm cc)` across one x86-64 MIR instruction `ins`.
% local
% -spec xav_amir_fpx_step(list(), list()) -> list().
xav_amir_fpx_step(St, Ins) ->
    Op = al_car(Ins),
    Gm = al_at(St, 0),
    Rm = al_at(St, 1),
    Sm = al_at(St, 2),
    Cc = al_at(St, 3),
    case Op of
        0 -> St;
        16 -> D = xav_i1(Ins),
        Lbl = xav_i2(Ins),
        Fid = case (Lbl =:= "rt_has_avx2_fma") of
            true -> 1;
            false -> case (Lbl =:= "rt_has_f16c") of
                true -> 2;
                false -> case (Lbl =:= "rt_has_sse41") of
                    true -> 3;
                    false -> case (Lbl =:= "rt_has_avx512vl_dq") of
                        true -> 4;
                        false -> 0
                    end
                end
            end
        end,
        Sm1 = case ((D =:= 4) orelse (D =:= 5)) of
            true -> #{};
            false -> Sm
        end,
        al_vec([Gm, xav_fpx_rm_set(Rm, D, Fid), Sm1, Cc]);
        1 -> D_1 = xav_i1(Ins),
        S = xav_i2(Ins),
        Sm1_1 = case ((D_1 =:= 4) orelse (D_1 =:= 5)) of
            true -> #{};
            false -> Sm
        end,
        al_vec([Gm, xav_fpx_rm_set(Rm, D_1, xav_fpx_rm_get(Rm, S)), Sm1_1, Cc]);
        3 -> B = xav_i1(Ins),
        Disp = xav_i2(Ins),
        S_1 = xav_i3(Ins),
        case ((B =:= 5) andalso al_truthy(fixnump(Disp))) of
            true ->
                V = xav_fpx_rm_get(Rm, S_1),
                Sm0 = case (al_len(Sm) =:= 0) of
                    true -> Sm;
                    false -> xav_fpx_sm_kill(Sm, maps:keys(Sm), Disp, #{})
                end,
                al_vec([
                    Gm,
                    Rm,
                    case (V > 0) of
                        true -> al_put(Sm0, Disp, V);
                        false -> Sm0
                    end,
                    Cc
                ]);
            false -> al_vec([Gm, Rm, #{}, Cc])
        end;
        2 -> D_2 = xav_i1(Ins),
        B_1 = xav_i2(Ins),
        Disp_1 = xav_i3(Ins),
        V_1 = case ((B_1 =:= 5) andalso al_truthy(fixnump(Disp_1))) of
            true -> al_map_get_or(Sm, Disp_1, 0);
            false -> 0
        end,
        Sm1_2 = case ((D_2 =:= 4) orelse (D_2 =:= 5)) of
            true -> #{};
            false -> Sm
        end,
        al_vec([Gm, xav_fpx_rm_set(Rm, D_2, V_1), Sm1_2, Cc]);
        28 -> R1 = xav_i1(Ins),
        R2 = xav_i2(Ins),
        al_vec([
            Gm,
            Rm,
            Sm,
            case (R1 =:= R2) of
                true -> xav_fpx_rm_get(Rm, R1);
                false -> 0
            end
        ]);
        10 -> al_vec([
            Gm,
            Rm,
            Sm,
            case (xav_i2(Ins) =:= 0) of
                true -> xav_fpx_rm_get(Rm, xav_i1(Ins));
                false -> 0
            end
        ]);
        AlCase_1 when AlCase_1 =:= 9; AlCase_1 =:= 59 -> al_vec([Gm, 0, #{}, 0]);
        _ -> {values, _Rm, Wmask, _Xr, _Xw} = xav_amir_rw_masks(Ins),
        Rm1 = xav_fpx_rm_clr_mask(Rm, Wmask, 0),
        Sm1_3 = case (((Wmask band 48) =:= 0) andalso al_truthy(xav_fpx_keep_sm_p(Op))) of
            true -> Sm;
            false -> #{}
        end,
        Cc1 = case al_truthy(xav_fpx_keep_flags_p(Op)) of
            true -> Cc;
            false -> 0
        end,
        al_vec([Gm, Rm1, Sm1_3, Cc1])
    end.

%% Meet two MIR feature-guard states `#(gm rm sm cc)` and propagate to instruction index `dst`.
% local
% -spec xav_amir_fpx_prop(integer(), list(), list(), list()) -> {list(), list()}.
xav_amir_fpx_prop(Dst, St, States, Wl) ->
    case ((Dst < 0) orelse (Dst >= al_len(States))) of
        true -> al_cons(States, Wl);
        false ->
            Cur = al_at(States, Dst),
            case (Cur =:= nil orelse Cur =:= []) of
                true -> [vec_set(States, Dst, St) | al_cons(Dst, Wl)];
                false ->
                    Gm = (al_at(Cur, 0) band al_at(St, 0)),
                    Rm = xav_fpx_rm_meet(al_at(Cur, 1), al_at(St, 1), 0, 0),
                    Sm = case ((al_len(al_at(Cur, 2)) =:= 0) orelse (al_len(al_at(St, 2)) =:= 0)) of
                        true -> #{};
                        false -> xav_fpx_sm_meet(al_at(Cur, 2), al_at(St, 2), maps:keys(al_at(Cur, 2)), #{})
                    end,
                    Cc = case (al_at(Cur, 3) =:= al_at(St, 3)) of
                        true -> al_at(Cur, 3);
                        false -> 0
                    end,
                    Jn = al_vec([Gm, Rm, Sm, Cc]),
                    case (Jn =:= Cur) of
                        true -> al_cons(States, Wl);
                        false -> [vec_set(States, Dst, Jn) | al_cons(Dst, Wl)]
                    end
            end
    end.

%% Propagate `st` to every target index in `tgts`, returning `(states1 . wl1)`.
% local
% -spec xav_amir_fpx_prop_list(list(), list(), list(), list()) -> {list(), list()}.
xav_amir_fpx_prop_list(Tgts, St, States, Wl) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> al_cons(States, Wl);
        false ->
            R = xav_amir_fpx_prop(al_car(Tgts), St, States, Wl),
            xav_amir_fpx_prop_list(al_cdr(Tgts), St, al_car(R), al_cdr(R))
    end.

%% Collect instruction indices of all jump-table targets listed in `jtbls`.
% local
% -spec xav_amir_fpx_jtbl_idxs(any(), map(), list()) -> list().
xav_amir_fpx_jtbl_idxs(Jtbls, L2i, Acc) ->
    case (not (is_list(Jtbls) andalso Jtbls =/= [])) of
        true -> Acc;
        false ->
            Jt = al_car(Jtbls),
            xav_amir_fpx_jtbl_idxs(
                al_cdr(Jtbls),
                L2i,
                case (is_list(Jt) andalso Jt =/= []) of
                    true -> xav_amir_fpx_jtbl_lbls(al_cdr(Jt), L2i, Acc);
                    false -> Acc
                end
            )
    end.

%% Append resolved local indices for one jump table's target label list `lbls`.
% local
% -spec xav_amir_fpx_jtbl_lbls(any(), map(), list()) -> list().
xav_amir_fpx_jtbl_lbls(Lbls, L2i, Acc) ->
    case (not (is_list(Lbls) andalso Lbls =/= [])) of
        true -> Acc;
        false ->
            K = xav_lbl_key(al_car(Lbls)),
            xav_amir_fpx_jtbl_lbls(
                al_cdr(Lbls),
                L2i,
                case maps:is_key(K, L2i) of
                    true -> al_cons(maps:get(K, L2i, nil), Acc);
                    false -> Acc
                end
            )
    end.

%% Build label->index map `l2i` over instruction vector `iv[i..n)`.
% local
% -spec xav_amir_fpx_index_lbls(list(), integer(), integer(), map()) -> map().
xav_amir_fpx_index_lbls(Iv, I, N, L2i) ->
    case (I >= N) of
        true -> L2i;
        false ->
            Ins = al_at(Iv, I),
            xav_amir_fpx_index_lbls(
                Iv,
                al_wrap((I + 1)),
                N,
                case (al_car(Ins) =:= 0) of
                    true -> al_put(L2i, xav_lbl_key(xav_i1(Ins)), I);
                    false -> L2i
                end
            )
    end.

%% Collect local label indices whose address is taken via `(15 r lbl)` (conservative extra entries, e.g. catch handlers).
% local
% -spec xav_amir_fpx_extra_entries(list(), integer(), integer(), map(), list()) -> list().
xav_amir_fpx_extra_entries(Iv, I, N, L2i, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            case (al_car(Ins) =:= 15) of
                true ->
                    K = xav_lbl_key(xav_i2(Ins)),
                    xav_amir_fpx_extra_entries(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        L2i,
                        case maps:is_key(K, L2i) of
                            true -> al_cons(maps:get(K, L2i, nil), Acc);
                            false -> Acc
                        end
                    );
                false -> xav_amir_fpx_extra_entries(Iv, al_wrap((I + 1)), N, L2i, Acc)
            end
    end.

%% Fixed-point forward MUST-analysis computing proven CPU-feature guard masks `(rt_has_avx2_fma=1, rt_has_f16c=2)`.
% local
% -spec xav_amir_fpx_wl(list(), list(), integer(), map(), list(), list()) -> list().
xav_amir_fpx_wl(Wl, Iv, N, L2i, JtIdxs, States) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> States;
        false ->
            I = al_car(Wl),
            Rem = al_cdr(Wl),
            St = al_at(States, I),
            Ins = al_at(Iv, I),
            Op = al_car(Ins),
            St1 = xav_amir_fpx_step(St, Ins),
            Cc0 = al_at(St, 3),
            case (Op =:= 21) of
                true -> xav_amir_fpx_wl(Rem, Iv, N, L2i, JtIdxs, States);
                false -> case (Op =:= 7) of
                    true -> K = xav_lbl_key(xav_i1(Ins)),
                    R = case maps:is_key(K, L2i) of
                        true -> xav_amir_fpx_prop(maps:get(K, L2i, nil), St1, States, Rem);
                        false -> al_cons(States, Rem)
                    end,
                    xav_amir_fpx_wl(al_cdr(R), Iv, N, L2i, JtIdxs, al_car(R));
                    false -> case ((Op =:= 8) orelse (Op =:= 60)) of
                        true -> R_1 = xav_amir_fpx_prop_list(JtIdxs, St1, States, Rem),
                        xav_amir_fpx_wl(al_cdr(R_1), Iv, N, L2i, JtIdxs, al_car(R_1));
                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> Ccs = xav_i1(Ins),
                            K_1 = xav_lbl_key(xav_i2(Ins)),
                            Gbit = case (Cc0 > 0) of
                                true -> al_wrap((1 bsl (al_wrap((Cc0 - 1)) band 63)));
                                false -> 0
                            end,
                            StT = case ((Ccs =:= "ne") andalso (Gbit > 0)) of
                                true -> al_vec([(al_at(St1, 0) bor Gbit), al_at(St1, 1), al_at(St1, 2), 0]);
                                false -> St1
                            end,
                            StF = case ((Ccs =:= "e") andalso (Gbit > 0)) of
                                true -> al_vec([(al_at(St1, 0) bor Gbit), al_at(St1, 1), al_at(St1, 2), 0]);
                                false -> St1
                            end,
                            R1 = xav_amir_fpx_prop(al_wrap((I + 1)), StF, States, Rem),
                            R2 = case maps:is_key(K_1, L2i) of
                                true -> xav_amir_fpx_prop(maps:get(K_1, L2i, nil), StT, al_car(R1), al_cdr(R1));
                                false -> R1
                            end,
                            xav_amir_fpx_wl(al_cdr(R2), Iv, N, L2i, JtIdxs, al_car(R2));
                            false -> case ((Op =:= 9) andalso al_truthy(xav_trap_label_p(xav_i1(Ins)))) of
                                true -> xav_amir_fpx_wl(Rem, Iv, N, L2i, JtIdxs, States);
                                false -> R_2 = xav_amir_fpx_prop(al_wrap((I + 1)), St1, States, Rem),
                                xav_amir_fpx_wl(al_cdr(R_2), Iv, N, L2i, JtIdxs, al_car(R_2))
                            end
                        end
                    end
                end
            end
    end.

%% Scan `iv[i..n)` verifying that every `215/216` (FMA3), `225/226` (F16C), `262` (SSE4.1), and `264/265` (AVX-512VL+DQ) instruction is dominated by its flag guard.
% local
% -spec xav_amir_fpx_check_sites(list(), list(), integer(), integer(), string()) -> string() | nil.
xav_amir_fpx_check_sites(Iv, States, I, N, FnName) ->
    case (I >= N) of
        true -> nil;
        false ->
            Op = al_car(al_at(Iv, I)),
            Need = case ((Op =:= 215) orelse (Op =:= 216)) of
                true -> 1;
                false -> case ((Op =:= 225) orelse (Op =:= 226)) of
                    true -> 2;
                    false -> case (Op =:= 262) of
                        true -> 4;
                        false -> case ((Op =:= 264) orelse (Op =:= 265)) of
                            true -> 8;
                            false -> 0
                        end
                    end
                end
            end,
            case (Need =:= 0) of
                true -> xav_amir_fpx_check_sites(Iv, States, al_wrap((I + 1)), N, FnName);
                false ->
                    St = al_at(States, I),
                    Gm = case (St =:= nil orelse St =:= []) of
                        true -> 0;
                        false -> al_at(St, 0)
                    end,
                    case (not ((Gm band Need) =:= 0)) of
                        true -> xav_amir_fpx_check_sites(Iv, States, al_wrap((I + 1)), N, FnName);
                        false ->
                            (FnName ++ "@" ++ al_str(I) ++ ": numeric SIMD opcode " ++ al_str(Op) ++ " requires proven " ++ case (Need =:= 1) of
    true -> "rt_has_avx2_fma";
    false -> case (Need =:= 2) of
        true -> "rt_has_f16c";
        false -> case (Need =:= 4) of
            true -> "rt_has_sse41";
            false -> "rt_has_avx512vl_dq"
        end
    end
end ++ " guard or byte-grounded CPU feature evidence")
                    end
            end
    end.

%% Fill vector `v` from list `xs` starting at index `i`.
% local
% !unique: V: (!vec any)
% -spec xav_amir_fpx_l2v(list(), list(any()), integer()) -> list().
xav_amir_fpx_l2v(Xs, V, I) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> V;
        false -> xav_amir_fpx_l2v(al_cdr(Xs), al_put(V, I, al_car(Xs)), al_wrap((I + 1)))
    end.

%% Verify MIR-level CPU feature guards for FMA3 (`215`/`216`) and F16C (`225`/`226`) ops when `--image` is not active.
% -spec xav_amir_fpx_guard_err(list(), string(), any()) -> string() | nil.
xav_amir_fpx_guard_err(Insts, FnName, Jtbls) ->
    case (not al_truthy(xav_amir_has_fpx_op_p(Insts))) of
        true -> nil;
        false ->
            N = xav_list_len(Insts),
            Iv = xav_amir_fpx_l2v(Insts, al_vec(lists:duplicate(N, nil)), 0),
            L2i = xav_amir_fpx_index_lbls(Iv, 0, N, #{}),
            JtIdxs = xav_amir_fpx_jtbl_idxs(Jtbls, L2i, nil),
            Seeds = al_cons(0, xav_amir_fpx_extra_entries(Iv, 0, N, L2i, nil)),
            R0 = xav_amir_fpx_prop_list(Seeds, al_vec([0, 0, #{}, 0]), al_vec(lists:duplicate(N, nil)), nil),
            States = xav_amir_fpx_wl(al_cdr(R0), Iv, N, L2i, JtIdxs, al_car(R0)),
            xav_amir_fpx_check_sites(Iv, States, 0, N, FnName)
    end.

%% RW masks extending xav-inst-rw-masks for R5 opcodes 140..150 with direct O(1) handling of the top hot MIR opcodes
%% (avoiding a second dispatch into xav-inst-rw-masks on ~90% of instructions).
xav_amir_rw_masks(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 75; AlCase_1 =:= 150; AlCase_1 =:= 186; AlCase_1 =:= 191; AlCase_1 =:= 267 -> {values, 0, 0, 0, 0};
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 2; AlCase_2 =:= 14 -> {values, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins)), 0, 0};
        3 -> {values, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i3(Ins))), 0, 0, 0};
        AlCase_3 when AlCase_3 =:= 4; AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 19; AlCase_3 =:= 70 -> {values, 0, xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_4 when AlCase_4 =:= 10; AlCase_4 =:= 13; AlCase_4 =:= 18; AlCase_4 =:= 142 -> {values, xav_bitm(xav_i1(Ins)), 0, 0, 0};
        AlCase_5 when AlCase_5 =:= 11; AlCase_5 =:= 12; AlCase_5 =:= 31; AlCase_5 =:= 32; AlCase_5 =:= 33; AlCase_5 =:= 34; AlCase_5 =:= 35; AlCase_5 =:= 36; AlCase_5 =:= 266 -> B = xav_bitm(xav_i1(Ins)),
        {values, B, B, 0, 0};
        AlCase_6 when AlCase_6 =:= 22; AlCase_6 =:= 28; AlCase_6 =:= 263 -> {values, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i2(Ins))), 0, 0, 0};
        140 -> B_1 = xav_bitm(xav_i2(Ins)),
        {values, B_1, B_1, 0, 0};
        141 -> B_2 = xav_bitm(xav_i1(Ins)),
        {values, B_2, B_2, 0, 0};
        AlCase_7 when AlCase_7 =:= 143; AlCase_7 =:= 245; AlCase_7 =:= 261 -> {values, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins)), 0, 0};
        144 -> {values, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i3(Ins))), 0, 0, 0};
        145 -> {values, xav_bitm(xav_i3(Ins)), xav_bitm(xav_i2(Ins)), 0, 0};
        148 -> {values, (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins))), xav_bitm(xav_i1(Ins)), 0, 0};
        _ -> xav_inst_rw_masks(Ins)
    end.

%% Memory access classification extending xav-mem-access-info for R5 opcodes 142..144 with direct hot-op fast paths.
xav_amir_mem_info(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 1; AlCase_1 =:= 4; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 18; AlCase_1 =:= 19; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 266; AlCase_1 =:= 267; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 70; AlCase_1 =:= 71; AlCase_1 =:= 75; AlCase_1 =:= 76; AlCase_1 =:= 77; AlCase_1 =:= 140; AlCase_1 =:= 141; AlCase_1 =:= 145; AlCase_1 =:= 148; AlCase_1 =:= 150; AlCase_1 =:= 163; AlCase_1 =:= 186; AlCase_1 =:= 191 -> {values, 0, 0, 0, 0};
        2 -> {values, 1, xav_i2(Ins), xav_i3(Ins), 8};
        AlCase_2 when AlCase_2 =:= 3; AlCase_2 =:= 142 -> {values, 3, xav_i1(Ins), xav_i2(Ins), 8};
        AlCase_3 when AlCase_3 =:= 143; AlCase_3 =:= 245 -> {values, 1, xav_i2(Ins), xav_i3(Ins), 2};
        144 -> {values, 4, xav_i1(Ins), xav_i2(Ins), 2};
        _ -> xav_mem_access_info(Ins)
    end.

%% AIR MIR abstract state (14-element flat vector for O(1) indexed access):
%%   0: rsp           (int <= 0, multiple of 8)
%%   1: nslots        (int >= 0 from prologue push-i)
%%   2: flags         (bit 0=framed, 1=has-pushi, 2=rbp-saved, 3=rbx-saved, 4=r14-saved, 5=r15-saved,
%%                     6=rbx-dirty, 7=r14-dirty, 8=r15-dirty, 9=in-gc-pro, 10=running-count frame: prologue
%%                     header below meta-ngc, count stores (142 rbp -8 c) before safepoints, see xa-be-x64-gcd;
%%                     11=r9-catch-ptr: r9 holds a checked non-null catch-frame pointer from gs:[208];
%%                     12=mv-marker-ok: gs:[224]==rsp proven; 13=r11-mv-cnt: r11==gs:[216] while bit 12 set;
%%                     14=mv-regs-clean: rdx/rcx/r8 untouched since user call or catch-handler entry)
%%   3: alloc-mask    (16-bit mask of GPRs holding fresh heap ptrs from r12/rt_alloc or r12+8k)
%%   4: r12-bump      (16-bit mask of GPRs holding r12+8k / alloc+8k)
%%   5: vk            (32-bit packed value-kind: 0=uninit, 1=tagged, 2=raw, 3=any)
%%   6: raw-slots     (packed rbp-off -> t|'alloc|'nfx|'nfx-nil|'fx|'uninit|'clob|'adr slot tags, xav-rs-get / xav-rs-put)
%%   7: saved-offs    (nil when empty, or 5-element i64 vec [o3 o12 o13 o14 o15], 0 = absent)
%%   8: aux           (60-bit packed provenance masks: bits 0..15 = hdr-mask, bits 16..31 = fx-mask, bits 32..47 = untag-mask,
%%                     bits 48..59 = dec-mask of rax..r11, xav-amir-dec-has-p)
%%   9: nfx           (60-bit packed word: bits 0..15 MAY non-fixnum GPR mask [fxor], bits 16..31 MUST constant-7 GPR
%%                     mask `nilm` [fxand], bits 32..59 MUST constant-7 frame-slot mask `nilsm` [-16..-232] [fxand])
%%  10: fp-map        (HAMT map of GPR -> entry_rsp-relative i64 offset or 'raw for rbp/rsp-derived pointer copies;
%%                     keys 16..31 hold the catch-record provenance of GPR key-16, see xav-fpm-tc-kind; keys 32..34
%%                     the catch-chain facts, xav-fpm-drop-catch-facts; key 35 the catch stack, xav-amir-cstack-step;
%%                     keys 36 and 37 the local-code-label and exact-label-address GPR masks, xav-amir-llbl-step;
%%                     keys 38 and 39 no-heap-regs metadata/state, key 40 the function's allocated but unwritten stack
%%                     bytes, xav-fpm-us; never holds ubnds or slot-13 `cd`/R2-03 fields)
%%  11: ubnds         (HAMT map of GPR 0..15 -> exclusive unsigned upper bound u > 0)
%%  12: um            (16-bit bitmask of GPRs present in ubnds)
%%  13: cd            (57-bit packed call-clobber & R2-03 word, kept out of fp-map so P3's empty-fpm fast paths survive:
%%                     bits 0..15 call-clobbered dead GPR mask, 16..19 multi-value publication word `count | 8*bad`,
%%                     bit 20 sticky 'clob-spill marker, bits 21..36 R2-03 extra address-provenance GPR mask (`adr`),
%%                     bits 37..52 known non-nil non-fixnum GPR mask (`ptr60`), bit 53 sticky XMM taint (`k57`),
%%                     bit 54 sticky `xpc_*` counter taint (`k58`), bit 55 sticky writable-TC-word taint (`k59`),
%%                     bit 56 function-constant `need-ptr60` gate enabling `ptr60` / `'nfx-nil` refinement)
%%  14..17: cfa, cfb, cfm, cfe (closure CFI provenance, closure-environment identity and sandbox fuel facts, Section
%%                     9d in xa_irv_mir_policy.aln): built fail-closed here (every GPR forged and static-derived, no guard,
%%                     code-word, entry, environment or fuel proof, every frame and TC word forged) and set exactly by
%%                     xav-amir-mk-stf after each instruction.
% -spec xav_amir_mk_st(integer(), integer(), integer(), integer(), integer(), integer(), xai_rslots_map(), any(), integer(), integer(), xai_fp_map(), xai_int_int_map(), integer(), integer()) -> xai_amir_st().
xav_amir_mk_st(Rsp, Nslots, Flags, Amask, R12b, Vk, Rslots, Soffs, Aux, Nfx, Fpm, Ubnds, Um, Cd) ->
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
        Cd,
        4294967295,
        0,
        all,
        0
    ]).

%% Call-clobbered dead GPR mask (bits 0..15) of a packed state slot-13 word (xav-amir-mk-st).
% @macro
xav_cd_dead(Cd) ->
    [fxand, Cd, 65535].

%% Multi-value publication word `count | 8*bad` (bits 16..19) of a packed state slot-13 word.
% @macro
xav_cd_mv(Cd) ->
    [fxand, [fxshr, Cd, 16], 15].

%% Pack a state slot-13 word from its dead GPR mask, multi-value publication word, sticky `'clob`-spill bit 20, R2-03 bits 21..56, and bt-rr CF-only bit 57.
% -spec xav_cd_pack(integer(), integer(), integer()) -> integer().
xav_cd_pack(Dead, Mv, Hi) ->
    (Dead bor (al_wrap((Mv bsl 16)) bor (Hi band 288230376150663168))).

%% Join two slot-13 words at a CFG merge: dead masks, spill bit, and R2-03 `adr`/`ptr60`/taint bits unite, while
%% multi-value publication words keep the larger proven count (more registers checked at `ret`) and either bad flag.
% -spec xav_cd_join(integer(), integer()) -> integer().
xav_cd_join(A, B) ->
    case (A =:= B) of
        true -> A;
        false ->
            Ma = xav_cd_mv(A),
            Mb = xav_cd_mv(B),
            Ka = (Ma band 7),
            Kb = (Mb band 7),
            Mv = (case (Ka > Kb) of
    true -> Ka;
    false -> Kb
end bor ((Ma bor Mb) band 8)),
            xav_cd_pack((xav_cd_dead(A) bor xav_cd_dead(B)), Mv, (A bor B))
    end.

%% Test whether register `r` is marked as holding a loaded heap-object header word in packed provenance mask `aux`.
% -spec xav_amir_hdr_has_p(integer(), integer()) -> boolean().
xav_amir_hdr_has_p(Aux, R) ->
    (not ((Aux band xav_bit(R)) =:= 0)).

%% Test whether register `r` is proven to hold a fixnum (low 3 bits zero) in packed provenance mask `aux`.
% -spec xav_amir_fx_has_p(integer(), integer()) -> boolean().
xav_amir_fx_has_p(Aux, R) ->
    (not (((Aux bsr 16) band xav_bit(R)) =:= 0)).

%% Test whether register `r` holds a proven untagged heap-object header pointer (`obj - 5|-2|-1`) in packed provenance mask `aux`.
% -spec xav_amir_untag_has_p(integer(), integer()) -> boolean().
xav_amir_untag_has_p(Aux, R) ->
    (not (((Aux bsr 32) band xav_bit(R)) =:= 0)).

%% Test whether register `r` (rax..r11 only) holds a decoded fixnum in packed provenance mask `aux` (bits 48..59): the
%% `sar r, 3` of a fixnum candidate (xav-amir-fx-cand-p), or a `mov` copy of one, not rewritten since.
% -spec xav_amir_dec_has_p(integer(), integer()) -> boolean().
xav_amir_dec_has_p(Aux, R) ->
    ((R < 12) andalso (not (((Aux bsr 48) band xav_bit(R)) =:= 0))).

%% True when GPR `r` holds a tagged or any (1/3) word not known to be a non-fixnum (nfx): the operand the legacy
%% `sar d, 3; imul d, s` fixnum-product idiom (xav-update-vkind) trusts to be a fixnum.
% -spec xav_amir_fx_cand_p(integer(), integer(), integer()) -> boolean().
xav_amir_fx_cand_p(Vk, Nfx, R) ->
    K = xav_vk_get(Vk, R),
    (((K =:= 1) orelse (K =:= 3)) andalso (not al_truthy(xav_nfx_p(Nfx, R)))).

%% True when `imul d, s` multiplies a decoded fixnum (xav-amir-dec-has-p) by a fixnum candidate: the product of the
%% legacy idiom, now also when the decoded operand was copied or other instructions ran between the `sar` and `imul`.
% -spec xav_amir_dec_prod_p(integer(), integer(), integer(), integer(), integer()) -> boolean().
xav_amir_dec_prod_p(Aux, Vk, Nfx, D, S) ->
    case case al_truthy(xav_amir_dec_has_p(Aux, D)) of
        true ->
            xav_amir_fx_cand_p(Vk, Nfx, S);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xav_amir_dec_has_p(Aux, S)) of
                true ->
                    xav_amir_fx_cand_p(Vk, Nfx, D);
                false -> nil
            end
    end.

%% Decoded-fixnum mask (rax..r11 as bits 0..11) after `ins`: every register it writes loses its bit, then a
%% `sar r, 3` of a fixnum candidate sets r and a `mov d, s` copies s's bit to d (`notw`: the unwritten GPRs).
% -spec xav_amir_step_dec(list(), integer(), integer(), integer(), integer()) -> integer().
xav_amir_step_dec(Ins, Aux, Vk, Nfx, Notw) ->
    Op = al_car(Ins),
    D0 = ((Aux bsr 48) band (Notw band 4095)),
    R = case ((Op =:= 36) orelse (Op =:= 1)) of
        true -> xav_i1(Ins);
        false -> -1
    end,
    case ((not al_truthy(fixnump(R))) orelse (R < 0) orelse (R >= 12)) of
        true -> D0;
        false -> case (Op =:= 36) of
            true -> case ((xav_i2(Ins) =:= 3) andalso al_truthy(xav_amir_fx_cand_p(Vk, Nfx, R))) of
                true -> (D0 bor xav_bit(R));
                false -> D0
            end;
            false -> case (al_truthy(fixnump(xav_i2(Ins))) andalso al_truthy(xav_amir_dec_has_p(Aux, xav_i2(Ins)))) of
                true -> (D0 bor xav_bit(R));
                false -> D0
            end
        end
    end.

%% Pack 16-bit header-word (`hdr`), proven-fixnum (`fx`), and untagged header-pointer (`untag`) masks into one 48-bit `aux` word.
% -spec xav_amir_pack_aux(integer(), integer(), integer()) -> integer().
xav_amir_pack_aux(Hdr, Fx, Untag) ->
    ((Hdr band 65535) bor (al_wrap(((Fx band 65535) bsl 16)) bor al_wrap(((Untag band 65535) bsl 32)))).

%% Check whether register `r` is a valid tagged heap-object pointer base for header untagging: tagged (1) or any (3)
%% kind (raw-classified non-heap words, see xav-amir-raw-load-p, never qualify) and not a stack, nursery or limit
%% register, a fresh allocation, a proven fixnum, a proven constant 7 (`nilm`), a loaded header word or an already-untagged header pointer (R2-03).
% -spec xav_amir_tag_ptr_base_p(integer(), integer(), integer(), integer(), integer()) -> boolean().
xav_amir_tag_ptr_base_p(R, Vk, Amask, Aux, Nfx) ->
    K = xav_vk_get(Vk, R),
    ((not (R =:= 4)) andalso
        (not (R =:= 5)) andalso
        (not (R =:= 12)) andalso
        (not (R =:= 13)) andalso
        ((Amask band xav_bit(R)) =:= 0) andalso
        ((K =:= 1) orelse (K =:= 3)) andalso
        (not al_truthy(xav_amir_hdr_has_p(Aux, R))) andalso
        (not al_truthy(xav_amir_untag_has_p(Aux, R))) andalso
        (not al_truthy(xav_amir_fx_has_p(Aux, R))) andalso
        (not al_truthy(xav_nilm_p(Nfx, R)))).

%% Update packed header-word (`hdr`), proven-fixnum (`fx`), untagged header-pointer (`untag`), and decoded-fixnum (`dec`,
%% xav-amir-step-dec) register provenance masks across one MIR instruction to soundly allow fixnum math while blocking tag laundering.
% -spec xav_amir_step_aux(list(), any(), integer(), xai_amir_st(), integer()) -> integer().
xav_amir_step_aux(Ins, PrevIns, PrevAux, St, Wmask) ->
    Op = al_car(Ins),
    Amask = al_at(St, 3),
    Vk = al_at(St, 5),
    Aux = al_at(St, 8),
    Nfx = al_at(St, 9),
    Fpm = al_at(St, 10),
    Cd = al_at(St, 13),
    Notw = ((Wmask bxor 65535) band 65535),
    H0 = (Aux band Notw),
    Fx0 = ((Aux bsr 16) band Notw),
    U0 = ((Aux bsr 32) band Notw),
    H1 = case ((Op =:= 2) andalso
        ((xav_i3(Ins) =:= -5) orelse (xav_i3(Ins) =:= -2) orelse (xav_i3(Ins) =:= -1)) andalso
        al_truthy(xav_amir_tag_ptr_base_p(xav_i2(Ins), Vk, Amask, Aux, Nfx))) of
        true -> (H0 bor xav_bitm(xav_i1(Ins)));
        false -> case ((Op =:= 2) andalso
            (xav_i3(Ins) =:= 0) andalso
            al_truthy(xav_amir_untag_has_p(Aux, xav_i2(Ins)))) of
            true -> (H0 bor xav_bitm(xav_i1(Ins)));
            false -> case ((Op =:= 1) andalso al_truthy(xav_amir_hdr_has_p(Aux, xav_i2(Ins)))) of
                true -> (H0 bor xav_bitm(xav_i1(Ins)));
                false -> H0
            end
        end
    end,
    U1 = case ((Op =:= 11) andalso
        ((xav_i2(Ins) =:= -5) orelse (xav_i2(Ins) =:= -2) orelse (xav_i2(Ins) =:= -1)) andalso
        al_truthy(xav_amir_tag_ptr_base_p(xav_i1(Ins), Vk, Amask, Aux, Nfx))) of
        true -> (U0 bor xav_bitm(xav_i1(Ins)));
        false -> case ((Op =:= 12) andalso
            ((xav_i2(Ins) =:= 5) orelse (xav_i2(Ins) =:= 2) orelse (xav_i2(Ins) =:= 1)) andalso
            al_truthy(xav_amir_tag_ptr_base_p(xav_i1(Ins), Vk, Amask, Aux, Nfx))) of
            true -> (U0 bor xav_bitm(xav_i1(Ins)));
            false -> case ((Op =:= 14) andalso
                ((xav_i3(Ins) =:= -5) orelse (xav_i3(Ins) =:= -2) orelse (xav_i3(Ins) =:= -1)) andalso
                al_truthy(xav_amir_tag_ptr_base_p(xav_i2(Ins), Vk, Amask, Aux, Nfx))) of
                true -> (U0 bor xav_bitm(xav_i1(Ins)));
                false -> case ((Op =:= 1) andalso al_truthy(xav_amir_untag_has_p(Aux, xav_i2(Ins)))) of
                    true -> (U0 bor xav_bitm(xav_i1(Ins)));
                    false -> U0
                end
            end
        end
    end,
    Fx1 = case ((Op =:= 34) andalso
        (((xav_i2(Ins) band 63) >= 3) orelse al_truthy(xav_amir_fx_has_p(Aux, xav_i1(Ins)))) andalso
        (not al_truthy(xav_amir_adr_reg_p(xav_i1(Ins), Amask, Aux, Fpm, Cd)))) of
        true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
        false -> case ((Op =:= 4) andalso (al_mod(xav_i2(Ins), 8) =:= 0)) of
            true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
            false -> case ((Op =:= 31) andalso
                ((xav_i2(Ins) band 7) =:= 0) andalso
                ((xav_i2(Ins) =:= 0) orelse
                    ((not al_truthy(xav_amir_nfx_ptr_p(Nfx, Cd, xav_i1(Ins)))) andalso
                        (not al_truthy(xav_amir_adr_reg_p(xav_i1(Ins), Amask, Aux, Fpm, Cd)))))) of
                true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                false -> case (((Op =:= 24) orelse (Op =:= 27) orelse (Op =:= 163)) andalso (xav_i1(Ins) =:= xav_i2(Ins))) of
                    true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                    false -> case ((Op =:= 77) andalso
                        ((al_mod(xav_i3(Ins), 8) =:= 0) orelse al_truthy(xav_amir_fx_has_p(Aux, xav_i2(Ins)))) andalso
                        (not al_truthy(xav_amir_adr_reg_p(xav_i2(Ins), Amask, Aux, Fpm, Cd)))) of
                        true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                        false -> case ((Op =:= 1) andalso al_truthy(xav_amir_fx_has_p(Aux, xav_i2(Ins)))) of
                            true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                            false -> case ((Op =:= 37) andalso
                                (not al_truthy(xav_amir_adr_reg_p(xav_i1(Ins), Amask, Aux, Fpm, Cd))) andalso
                                (not al_truthy(xav_amir_adr_reg_p(xav_i2(Ins), Amask, Aux, Fpm, Cd))) andalso
                                (al_truthy(xav_amir_fx_has_p(Aux, xav_i1(Ins))) orelse
                                    al_truthy(xav_amir_fx_has_p(Aux, xav_i2(Ins))))) of
                                true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                                false -> case ((Op =:= 26) andalso
                                    (not al_truthy(xav_amir_nfx_ptr_p(Nfx, Cd, xav_i1(Ins)))) andalso
                                    (not al_truthy(xav_amir_nfx_ptr_p(Nfx, Cd, xav_i2(Ins)))) andalso
                                    (not al_truthy(xav_amir_adr_reg_p(xav_i1(Ins), Amask, Aux, Fpm, Cd))) andalso
                                    (not al_truthy(xav_amir_adr_reg_p(xav_i2(Ins), Amask, Aux, Fpm, Cd))) andalso
                                    (al_truthy(xav_amir_fx_has_p(Aux, xav_i1(Ins))) orelse
                                        al_truthy(xav_amir_fx_has_p(Aux, xav_i2(Ins))))) of
                                    true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                                    false -> case (((Op =:= 23) orelse (Op =:= 24) orelse (Op =:= 25) orelse (Op =:= 27)) andalso
                                        al_truthy(xav_amir_fx_has_p(Aux, xav_i1(Ins))) andalso
                                        al_truthy(xav_amir_fx_has_p(Aux, xav_i2(Ins)))) of
                                        true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                                        false -> case (((Op =:= 11) orelse (Op =:= 12)) andalso
                                            ((xav_i2(Ins) band 7) =:= 0) andalso
                                            al_truthy(xav_amir_fx_has_p(Aux, xav_i1(Ins)))) of
                                            true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                                            false -> case ((Op =:= 14) andalso
                                                ((xav_i3(Ins) band 7) =:= 0) andalso
                                                al_truthy(xav_amir_fx_has_p(Aux, xav_i2(Ins)))) of
                                                true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                                                false -> case ((Op =:= 148) andalso
                                                    ((xav_i5(Ins) band 7) =:= 0) andalso
                                                    al_truthy(xav_amir_fx_has_p(Aux, xav_i2(Ins))) andalso
                                                    (((xav_i4(Ins) =:= 3) andalso
                                                            (not al_truthy(xav_amir_adr_reg_p(xav_i3(Ins), Amask, Aux, Fpm, Cd)))) orelse
                                                        al_truthy(xav_amir_fx_has_p(Aux, xav_i3(Ins))))) of
                                                    true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                                                    false -> case ((Op =:= 12) andalso
                                                        (xav_i2(Ins) =:= 8) andalso
                                                        (not (PrevIns =:= nil orelse PrevIns =:= [])) andalso
                                                        (al_car(PrevIns) =:= 35) andalso
                                                        (xav_i1(PrevIns) =:= xav_i1(Ins)) andalso
                                                        (xav_i2(PrevIns) =:= 8) andalso
                                                        al_truthy(xav_amir_hdr_has_p(PrevAux, xav_i1(Ins)))) of
                                                        true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                                                        false -> case ((Op =:= 14) andalso
                                                            (xav_i3(Ins) =:= -8) andalso
                                                            (not (PrevIns =:= nil orelse PrevIns =:= [])) andalso
                                                            (al_car(PrevIns) =:= 35) andalso
                                                            (xav_i1(PrevIns) =:= xav_i2(Ins)) andalso
                                                            (xav_i2(PrevIns) =:= 8) andalso
                                                            al_truthy(xav_amir_hdr_has_p(PrevAux, xav_i2(Ins)))) of
                                                            true -> (Fx0 bor xav_bitm(xav_i1(Ins)));
                                                            false -> Fx0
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
    end,
    (xav_amir_pack_aux(H1, Fx1, U1) bor al_wrap((xav_amir_step_dec(Ins, Aux, Vk, Nfx, Notw) bsl 48))).

%% Proven-fixnum provenance through the frame: an 8-byte `mov-rm` reload of an aligned slot tagged 'fx (last written
%% with a proven fixnum, see the AIR mov-mr rule) sets the destination's `fx` bit in packed provenance mask `aux`.
% -spec xav_amir_fx_slot_load(integer(), list(), integer(), boolean(), xai_rslots_map(), xai_fp_map()) -> integer().
xav_amir_fx_slot_load(Aux, Ins, Rsp, Framed, Rslots, Fpm) ->
    case ((not al_truthy(Framed)) orelse (not (al_car(Ins) =:= 2)) orelse (Rslots =:= 0)) of
        true -> Aux;
        false ->
            Be = xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm),
            case (not is_number(Be)) of
                true -> Aux;
                false ->
                    Roff = al_wrap((al_wrap((Be + xav_i3(Ins))) + 8)),
                    case (((Roff band 7) =:= 0) andalso (xav_rs_get(Rslots, Roff) =:= fx)) of
                        true -> (Aux bor al_wrap((xav_bitm(xav_i1(Ins)) bsl 16)));
                        false -> Aux
                    end
            end
    end.

%% Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its saved-status bit in the MIR abstract state flags.
% -spec xav_amir_cs_saved_bit(integer()) -> integer().
xav_amir_cs_saved_bit(R) ->
    case R of
        3 -> 8;
        14 -> 16;
        15 -> 32;
        _ -> 0
    end.

%% Map a callee-saved root register (`rbx`=3, `r14`=14, `r15`=15) to its dirty-status bit in the MIR abstract state flags.
% -spec xav_amir_cs_dirty_bit(integer()) -> integer().
xav_amir_cs_dirty_bit(R) ->
    case R of
        3 -> 64;
        14 -> 128;
        15 -> 256;
        _ -> 0
    end.

%% Expected negative rbp save offset for `r12` or `r13` declared by `fpm` key 38 (`nhr-meta`), or `0` when undeclared.
% -spec xav_amir_nhr_exp_off(xai_fp_map(), integer()) -> integer().
xav_amir_nhr_exp_off(Fpm, R) ->
    case (al_len(Fpm) =:= 0) of
        true -> 0;
        false ->
            Meta = al_map_get_or(Fpm, 38, 0),
            Q = case (R =:= 12) of
                true -> ((Meta bsr 4) band 15);
                false -> case (R =:= 13) of
                    true -> (Meta band 15);
                    false -> 0
                end
            end,
            case (Q =:= 0) of
                true -> 0;
                false -> al_wrap((0 - al_wrap((Q bsl 3))))
            end
    end.

%% True when `r12` (`r=12`) or `r13` (`r=13`) has been saved into its declared no-heap-regs frame slot.
% -spec xav_amir_nhr_saved_p(xai_fp_map(), integer()) -> boolean().
xav_amir_nhr_saved_p(Fpm, R) ->
    ((al_len(Fpm) > 0) andalso
        (not ((al_map_get_or(Fpm, 39, 0) band case (R =:= 12) of
            true -> 1;
            false -> 2
        end) =:= 0))).

%% True when either `r12` or `r13` is currently dirty (written since save and not yet restored).
% -spec xav_amir_nhr_dirty_p(xai_fp_map()) -> boolean().
xav_amir_nhr_dirty_p(Fpm) ->
    ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 39, 0) band 12) =:= 0))).

%% True when `r` (`12` or `13`) is currently dirty in `fpm` key 39.
% -spec xav_amir_nhr_reg_dirty_p(xai_fp_map(), integer()) -> boolean().
xav_amir_nhr_reg_dirty_p(Fpm, R) ->
    ((al_len(Fpm) > 0) andalso
        (not ((al_map_get_or(Fpm, 39, 0) band case (R =:= 12) of
            true -> 4;
            false -> 8
        end) =:= 0))).

%% True when `r` (`12` or `13`) may still hold bits of the caller's heap register on some path: set by its save and by
%% a reload from its save slot, kept by a partial 8-bit `setcc` write (bits 8..63 stay the caller's), cleared by a full
%% 64-bit write (`(141 r)` zext included) and unioned at joins (xav-fpm-merge ORs key 39), so a branch that skips the
%% write still blocks the read after the join.
% -spec xav_amir_nhr_reg_partial_p(xai_fp_map(), integer()) -> boolean().
xav_amir_nhr_reg_partial_p(Fpm, R) ->
    ((al_len(Fpm) > 0) andalso
        (not ((al_map_get_or(Fpm, 39, 0) band case (R =:= 12) of
            true -> 16;
            false -> 32
        end) =:= 0))).

%% True when `fpm` declares an `r12` or `r13` no-heap-regs save slot (`fpm` key 38) that has not yet been saved.
% -spec xav_amir_nhr_unsaved_decl_p(xai_fp_map()) -> boolean().
xav_amir_nhr_unsaved_decl_p(Fpm) ->
    ((al_len(Fpm) > 0) andalso
        maps:is_key(38, Fpm) andalso
        (((not (xav_amir_nhr_exp_off(Fpm, 12) =:= 0)) andalso
                (not al_truthy(xav_amir_nhr_saved_p(Fpm, 12)))) orelse
            ((not (xav_amir_nhr_exp_off(Fpm, 13) =:= 0)) andalso
                (not al_truthy(xav_amir_nhr_saved_p(Fpm, 13)))))).

%% True when runtime symbol `tgt` is proven non-allocating and free of `r12`/`r13` reads/writes.
% -spec xav_amir_rt_nhr_safe_p(string(), xai_str_set()) -> boolean().
xav_amir_rt_nhr_safe_p(Tgt, StrictNoalloc) ->
    case (al_len(Tgt) >= 3) of
        true ->
            case al_truthy(string_eq_at(Tgt, 0, "rt_")) of
                true ->
                    (maps:is_key(Tgt, StrictNoalloc) andalso
                        (not (Tgt =:= "rt_rem_slot")) andalso
                        (not (Tgt =:= "rt_w1d_in_nursery")) andalso
                        (not (Tgt =:= "rt_w1d_vec_writable")) andalso
                        (not (Tgt =:= "rt_x64_wr_slow")) andalso
                        (not (Tgt =:= "rt_w1d_hash_seed")) andalso
                        (not al_truthy(string_eq_at(Tgt, 0, "rt_arena_"))));
                false -> nil
            end;
        false -> nil
    end.

%% Collect local label definitions `(0 lbl)` of one MIR function into a lookup map.
% local
% -spec xav_amir_nhr_local_lbls(list(), xai_str_set()) -> xai_str_set().
xav_amir_nhr_local_lbls(Insts, M) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> M;
        false ->
            Ins = al_car(Insts),
            xav_amir_nhr_local_lbls(
                al_cdr(Insts),
                case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 0)) of
                    true -> al_put(M, xav_lbl_key(al_nth(1, Ins)), true);
                    false -> M
                end
            )
    end.

%% Explicit audited allow-list of strictly non-returning pure hardware/bounds fatal traps: every routine in this list
%% tailcalls `rt_fatal_str` (`src/xa_air_rt_core.aln` / `src/xa_air_rt_w2_sb_iso.aln`), which unconditionally calls
%% `exit_group(1)` (uncatchable) when `tc.sandbox == 0` and `act_catch == 0` (guaranteed in closed-world `--strict-unpriv`
%% no-TC dumps where `xav-amir-dump-no-tc-p` holds) and never resumes any caller on Tier-A unwinds either. Compact
%% unframed `push r12/r13` callers are gated strictly to closed-world no-TC dumps (`closed-fatal-ok`).
% -spec xav_amir_ipra_noreturn_p(string()) -> boolean().
xav_amir_ipra_noreturn_p(Tgt) ->
    ((Tgt =:= "rt_prim_oob") orelse
        (Tgt =:= "rt_prim_oob_val") orelse
        (Tgt =:= "rt_div_zero") orelse
        (Tgt =:= "rt_gc_oom") orelse
        (Tgt =:= "rt_fatal") orelse
        (Tgt =:= "rt_fatal_str") orelse
        (Tgt =:= "rt_err_pair") orelse
        (Tgt =:= "rt_err_pair_val") orelse
        (Tgt =:= "rt_err_not_num") orelse
        (Tgt =:= "rt_err_not_num_val") orelse
        (Tgt =:= "rt_err_not_str") orelse
        (Tgt =:= "rt_err_not_str_val") orelse
        (Tgt =:= "rt_err_not_vec") orelse
        (Tgt =:= "rt_err_arity") orelse
        (Tgt =:= "rt_err_notfn") orelse
        (Tgt =:= "rt_err_type") orelse
        (Tgt =:= "rt_err_type_val") orelse
        (Tgt =:= "rt_err_i64raw_ovf") orelse
        (Tgt =:= "rt_err_not_map") orelse
        (Tgt =:= "rt_err_not_slice") orelse
        (Tgt =:= "rt_err_i32_rng") orelse
        (Tgt =:= "rt_err_u8_rng") orelse
        (Tgt =:= "rt_err_depth")).

%% Explicit audited allow-list of strictly non-returning `rt_fatal_str`-backed traps (which always call
%% `rt_restore_heap_regs` before any unwind or exit; excludes `rt_unwind_return`, `rt_b_error*`, `rt_sb_do_longjmp`,
%% `rt_sb_unwind*`, `rt_err_user`, and returning helpers like `rt_err_i64_msg`).
% -spec xav_amir_nhr_fatal_trap_p(string()) -> boolean().
xav_amir_nhr_fatal_trap_p(Tgt) ->
    case xav_amir_ipra_noreturn_p(Tgt) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Tgt =:= "rt_sb_stack_err") orelse
                (Tgt =:= "rt_sandbox_fuel_err") orelse
                (Tgt =:= "rt_sandbox_stack_err") orelse
                (Tgt =:= "rt_sandbox_mem_err") orelse
                (Tgt =:= "rt_sb_cap_err") orelse
                (Tgt =:= "rt_err_str_big") orelse
                (Tgt =:= "rt_err_str_big_val") orelse
                (Tgt =:= "rt_err_i64_val") orelse
                (Tgt =:= "rt_err_expects") orelse
                (Tgt =:= "rt_err_arity_clo") orelse
                (Tgt =:= "rt_err_len_type") orelse
                (Tgt =:= "rt_err_vsz") orelse
                (Tgt =:= "rt_err_not_f64") orelse
                (Tgt =:= "rt_err_not_i64v") orelse
                (Tgt =:= "rt_err_not_f64v") orelse
                (Tgt =:= "rt_err_not_f32v") orelse
                (Tgt =:= "rt_err_not_i32v") orelse
                (Tgt =:= "rt_err_not_u8v") orelse
                (Tgt =:= "rt_err_f32add_len") orelse
                (Tgt =:= "rt_err_i32add_len") orelse
                (Tgt =:= "rt_err_nul") orelse
                (Tgt =:= "rt_err_io") orelse
                (Tgt =:= "rt_err_f64_int") orelse
                (Tgt =:= "rt_err_arena_depth") orelse
                (Tgt =:= "rt_err_catch_depth") orelse
                (Tgt =:= "rt_bad_ret") orelse
                (Tgt =:= "rt_type_err") orelse
                (Tgt =:= "rt_fx_ovf") orelse
                (Tgt =:= "rt_oob_err") orelse
                (Tgt =:= "rt_cap_err") orelse
                (Tgt =:= "rt_contract_err") orelse
                (Tgt =:= "rt_io_err") orelse
                (Tgt =:= "rt_oom") orelse
                (Tgt =:= "rt_bytes_notstr"))
    end.

%% True when every target label string in `tgts` is a defined local label in `l2b`.
% local
% -spec xav_amir_jtbl_tgts_local_p(any(), any()) -> boolean().
xav_amir_jtbl_tgts_local_p(Tgts, L2b) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> true;
        false -> case ((not (is_list(Tgts) andalso Tgts =/= [])) orelse
            (not is_list(al_car(Tgts))) orelse
            (not maps:is_key(xav_lbl_key(al_car(Tgts)), L2b))) of
            true -> nil;
            false -> xav_amir_jtbl_tgts_local_p(al_cdr(Tgts), L2b)
        end
    end.

%% True when jump-table `tlbl` (in this unit's `xjtbl_` namespace) appears in function metadata `jtbls` and every
%% target label in that table is a local label in `l2b`.
% -spec xav_amir_jtbl_meta_local_p(any(), any(), any()) -> boolean().
xav_amir_jtbl_meta_local_p(Jtbls, Tlbl, L2b) ->
    case ((not is_list(Tlbl)) orelse
        (not al_truthy(string_eq_at(Tlbl, 0, "xjtbl_"))) orelse
        (not (is_list(Jtbls) andalso Jtbls =/= []))) of
        true -> nil;
        false -> case (al_pairp(al_car(Jtbls)) andalso (al_car(al_car(Jtbls)) =:= Tlbl)) of
            true -> case al_pairp(al_cdr(al_car(Jtbls))) of
                true ->
                    xav_amir_jtbl_tgts_local_p(al_cdr(al_car(Jtbls)), L2b);
                false -> nil
            end;
            false -> xav_amir_jtbl_meta_local_p(al_cdr(Jtbls), Tlbl, L2b)
        end
    end.

%% Exact 2-element instruction predicate `(op a1)` for frame prologue matching.
% local
% -spec xav_amir_ins2_p(any(), integer(), any()) -> boolean().
xav_amir_ins2_p(Ins, Op, A1) ->
    ((is_list(Ins) andalso Ins =/= []) andalso
        (al_car(Ins) =:= Op) andalso
        al_pairp(al_cdr(Ins)) andalso
        (al_nth(1, Ins) =:= A1) andalso
        al_null(al_cdr(al_cdr(Ins)))).

%% Exact 3-element instruction predicate `(op a1 a2)` for frame prologue matching.
% local
% -spec xav_amir_ins3_p(any(), integer(), any(), any()) -> boolean().
xav_amir_ins3_p(Ins, Op, A1, A2) ->
    ((is_list(Ins) andalso Ins =/= []) andalso
        (al_car(Ins) =:= Op) andalso
        al_pairp(al_cdr(Ins)) andalso
        al_pairp(al_cdr(al_cdr(Ins))) andalso
        (al_nth(1, Ins) =:= A1) andalso
        (al_nth(2, Ins) =:= A2) andalso
        al_null(al_cdr(al_cdr(al_cdr(Ins))))).

%% Payload bits (OR of every `(q12<<4)|q13`) of the valid framed `0x5A5A5A__` NHR headers that the frame prologues
%% `push rbp; mov rbp, rsp; push-i imm` of `insts` push, wherever they sit: at entry, behind the entry stack and fuel
%% guards, after a shrink-wrapped prefix of argument checks and early exits (xa-be-x64-shrink-wrap-ex) or on a cold-call
%% bridge (xa-be-x64-cold-call-wrap); 0 when there is none. Each header still binds only its own frame on its own paths:
%% fpm key 38 is set only by a header pushed in prologue position (xav-amir-step-pushi-pro), and the path-sensitive
%% step checks refuse every heap-register use outside such a frame.
% local
% -spec xav_amir_nhr_pro_hdr(list()) -> integer().
xav_amir_nhr_pro_hdr(Insts) ->
    xav_amir_nhr_pro_hdr_loop(Insts, 0).

%% Loop of xav-amir-nhr-pro-hdr over every 3-instruction window of `insts`, OR-ing header payloads into `acc`.
% local
% -spec xav_amir_nhr_pro_hdr_loop(list(), integer()) -> integer().
xav_amir_nhr_pro_hdr_loop(Insts, Acc) ->
    case (not ((is_list(Insts) andalso Insts =/= []) andalso
        al_pairp(al_cdr(Insts)) andalso
        al_pairp(al_cdr(al_cdr(Insts))))) of
        true -> Acc;
        false ->
            I2 = al_car(al_cdr(al_cdr(Insts))),
            xav_amir_nhr_pro_hdr_loop(
                al_cdr(Insts),
                case (al_truthy(xav_amir_ins2_p(al_car(Insts), 18, 5)) andalso
                    al_truthy(xav_amir_ins3_p(al_car(al_cdr(Insts)), 1, 5, 4)) andalso
                    (is_list(I2) andalso I2 =/= []) andalso
                    (al_car(I2) =:= 20) andalso
                    al_pairp(al_cdr(I2)) andalso
                    al_truthy(fixnump(al_nth(1, I2))) andalso
                    al_null(al_cdr(al_cdr(I2)))) of
                    true -> (Acc bor xav_amir_nhr_hdr_meta(al_nth(1, I2)));
                    false -> Acc
                end
            )
    end.

%% Scan unframed `insts` for ordered compact `push -> pop` pairs of `r12`/`r13` (rejecting any function containing
%% `push rbp`). Exact path-sensitive save-before-read/write and restore-before-exit enforcement runs unconditionally
%% in `xav-amir-verify-fn` (`xav-amir-step-regs` / `soffs` / `xav-amir-st-merge`).
% local
% -spec xav_amir_nhr_compact_mask(list(), integer(), integer()) -> integer().
xav_amir_nhr_compact_mask(Insts, P12, P13) ->
    case (not (is_list(Insts) andalso Insts =/= [])) of
        true ->
            (case (P12 =:= 3) of
    true -> 4096;
    false -> 0
end bor case (P13 =:= 3) of
    true -> 8192;
    false -> 0
end);
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            A1 = case ((is_list(Ins) andalso Ins =/= []) andalso al_pairp(al_cdr(Ins))) of
                true -> al_nth(1, Ins);
                false -> nil
            end,
            case ((Op =:= 18) andalso (A1 =:= 5)) of
                true -> 0;
                false ->
                    xav_amir_nhr_compact_mask(
                        al_cdr(Insts),
                        case ((Op =:= 18) andalso (A1 =:= 12)) of
                            true -> (P12 bor 1);
                            false -> case ((Op =:= 19) andalso (A1 =:= 12) andalso (not ((P12 band 1) =:= 0))) of
                                true -> (P12 bor 2);
                                false -> P12
                            end
                        end,
                        case ((Op =:= 18) andalso (A1 =:= 13)) of
                            true -> (P13 bor 1);
                            false -> case ((Op =:= 19) andalso (A1 =:= 13) andalso (not ((P13 band 1) =:= 0))) of
                                true -> (P13 bor 2);
                                false -> P13
                            end
                        end
                    )
            end
    end.

%% Determine which heap registers (`r12`=4096, `r13`=8192) a function is eligible to borrow for `mir-nhr`: the
%% framed `0x5A5A5A__` header bits `q12`/`q13` (xav-amir-nhr-pro-hdr), or ordered unframed compact `push`/`pop` pairs.
% local
% -spec xav_amir_nhr_allowed_mask(list()) -> integer().
xav_amir_nhr_allowed_mask(Insts) ->
    Hm = xav_amir_nhr_pro_hdr(Insts),
    case (Hm > 0) of
        true ->
            (case (((Hm bsr 4) band 15) =:= 0) of
    true -> 0;
    false -> 4096
end bor case ((Hm band 15) =:= 0) of
    true -> 0;
    false -> 8192
end);
        false -> xav_amir_nhr_compact_mask(Insts, 0, 0)
    end.

%% True when `insts` opens with the canonical pre-prologue entry stack guard
%% `@0: (0 nm) @1: (70 11 504) @2: (22 4 11) @3: (5 "be" "rt_sb_stack_err")` before any `r12`/`r13` save or write.
% local
% -spec xav_amir_nhr_entry_sguard_p(list(), string()) -> boolean().
xav_amir_nhr_entry_sguard_p(Insts, Nm) ->
    case (is_list(Insts) andalso Insts =/= []) of
        true ->
            case al_pairp(al_cdr(Insts)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Insts))) of
                        true ->
                            case al_pairp(al_cdr(al_cdr(al_cdr(Insts)))) of
                                true ->
                                    case al_truthy(xav_amir_ins2_p(al_nth(0, Insts), 0, Nm)) of
                                        true ->
                                            case al_truthy(xav_amir_ins3_p(al_nth(1, Insts), 70, 11, 504)) of
                                                true ->
                                                    case al_truthy(xav_amir_ins3_p(al_nth(2, Insts), 22, 4, 11)) of
                                                        true ->
                                                            xav_amir_ins3_p(al_nth(3, Insts), 5, "be", "rt_sb_stack_err");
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

%% Scan one MIR function's instruction stream for independent MIR-level no-heap-regs eligibility; returns
%% `(values deps trap-kind)` where `deps` is `t` (no user-call deps), a callee-label list, or `nil` if disqualified,
%% and `trap-kind` is `0` (trap-free), `1` (pure IPRA-noreturn fatal traps only), or `2` (framed-NHR fatal traps).
%% Rejects out-of-range/reserved opcodes, syscall/`rep`/indirect-call/FSGSBASE ops, cross-block `op 60` jump tables
%% (`icache` `imap` uses 0-based `insts` indexing and `xav-amir-jtbl-find-mov` aborts on `op 9` or any dst write),
%% and `tk=2` header-dependent traps in functions lacking a framed `0x5A5A5A__` header (`has-framed-hdr`), except
%% the canonical pre-prologue entry stack guard at `@3` (`has-entry-sg`, whose caller-visible `tk=2` is still
%% enforced via `entry-sg-set` and whose post-push reachability is still rejected path-sensitively by `nhr-call-err`).
% local
% -spec xav_amir_nhr_scan_insts(list(), integer(), integer(), any(), xai_str_set(), xai_str_set(), integer(), boolean(), boolean(), any(), any(), integer()) -> any().
xav_amir_nhr_scan_insts(Insts, Idx, BlkStart, Imap, L2b, StrictNoalloc, AllowR1213, HasFramedHdr, HasEntrySg, Jtbls, Deps, Tk) ->
    case ((Deps =:= nil orelse Deps =:= []) orelse (Insts =:= nil orelse Insts =:= [])) of
        true -> {values, Deps, Tk};
        false -> case (not al_pairp(al_car(Insts))) of
            true -> {values, nil, 0};
            false -> Ins = al_car(Insts),
            Op = al_car(Ins),
            NextBs = case (is_number(Op) andalso
                ((Op =:= 0) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 21) orelse
                    (Op =:= 60))) of
                true -> al_wrap((Idx + 1));
                false -> BlkStart
            end,
            case ((not is_number(Op)) orelse
                (Op < 0) orelse
                (Op > 272) orelse
                (Op =:= 146) orelse
                (Op =:= 147) orelse
                (Op =:= 149) orelse
                (Op =:= 182)) of
                true -> {values, nil, 0};
                false ->
                    {values, Rmask, Wmask, _Xrm, _Xwm} = xav_amir_rw_masks(Ins),
                    {values, D1, Tk1} = case ((Op =:= 53) orelse
                        (Op =:= 54) orelse
                        (Op =:= 55) orelse
                        (Op =:= 243) orelse
                        (Op =:= 244) orelse
                        (Op =:= 59) orelse
                        (Op =:= 177) orelse
                        (Op =:= 178)) of
                        true -> {values, nil, 0};
                        false -> case (Op =:= 60) of
                            true -> Tlbl = case ((is_list(Jtbls) andalso Jtbls =/= []) andalso (not (Imap =:= nil orelse Imap =:= []))) of
                                true -> xav_amir_jtbl_find_mov(Imap, BlkStart, al_wrap((Idx - 1)), xav_i1(Ins), 3);
                                false -> nil
                            end,
                            case ((not (Tlbl =:= nil orelse Tlbl =:= [])) andalso
                                al_truthy(xav_amir_jtbl_meta_local_p(Jtbls, Tlbl, L2b))) of
                                true -> {values, Deps, Tk};
                                false -> {values, nil, 0}
                            end;
                            false -> case ((Op =:= 20) andalso
                                is_number(al_nth(1, Ins)) andalso
                                (al_nth(1, Ins) > 0) andalso
                                (al_nth(1, Ins) < 65536)) of
                                true -> {values, nil, 0};
                                false -> case (not ((((Rmask bor Wmask) band 12288) band (AllowR1213 bxor 65535)) =:= 0)) of
                                    true -> {values, nil, 0};
                                    false -> case (((Op =:= 71) orelse (Op =:= 150)) andalso
                                        is_number(al_nth(1, Ins)) andalso
                                        ((al_nth(1, Ins) =:= 208) orelse (al_nth(1, Ins) =:= 70016) orelse (al_nth(1, Ins) =:= 70024))) of
                                        true -> {values, nil, 0};
                                        false -> case ((Op =:= 9) orelse (Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 5) orelse (Op =:= 6)) of
                                            true -> Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                                                true -> al_nth(2, Ins);
                                                false -> al_nth(1, Ins)
                                            end,
                                            case ((not (Op =:= 9)) andalso maps:is_key(xav_lbl_key(Tgt), L2b)) of
                                                true -> {values, Deps, Tk};
                                                false -> case (not is_list(Tgt)) of
                                                    true -> {values, nil, 0};
                                                    false -> case al_truthy(xav_amir_ipra_noreturn_p(Tgt)) of
                                                        true -> {values, Deps, case (Tk > 1) of
    true -> Tk;
    false -> 1
end};
                                                        false -> case al_truthy(xav_amir_nhr_fatal_trap_p(Tgt)) of
                                                            true -> case (al_truthy(HasFramedHdr) orelse (AllowR1213 =:= 0)) of
                                                                true -> {values, Deps, 2};
                                                                false -> case (al_truthy(HasEntrySg) andalso (Idx =:= 3) andalso (Tgt =:= "rt_sb_stack_err")) of
                                                                    true -> {values, Deps, Tk};
                                                                    false -> {values, nil, 0}
                                                                end
                                                            end;
                                                            false -> case ((al_len(Tgt) >= 3) andalso al_truthy(string_eq_at(Tgt, 0, "rt_"))) of
                                                                true -> case ((al_truthy(HasFramedHdr) orelse (AllowR1213 =:= 0)) andalso
                                                                    al_truthy(xav_amir_rt_nhr_safe_p(Tgt, StrictNoalloc))) of
                                                                    true -> {values, Deps, 2};
                                                                    false -> {values, nil, 0}
                                                                end;
                                                                false -> {values, al_cons(Tgt, case (Deps =:= true) of
    true -> nil;
    false -> Deps
end), Tk}
                                                            end
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> {values, Deps, Tk}
                                        end
                                    end
                                end
                            end
                        end
                    end,
                    xav_amir_nhr_scan_insts(
                        al_cdr(Insts),
                        al_wrap((Idx + 1)),
                        NextBs,
                        Imap,
                        L2b,
                        StrictNoalloc,
                        AllowR1213,
                        HasFramedHdr,
                        HasEntrySg,
                        Jtbls,
                        D1,
                        Tk1
                    )
            end
        end
    end.

%% Collect optimistic MIR no-heap-regs candidates (`cands`: fn -> body trap-kind `0`/`1`/`2`), user-callee edges,
%% `compact-set` (compact unframed candidates that borrow `r12`/`r13` without a framed `0x5A5A5A__` header), and
%% `entry-sg-set` (compact candidates with a canonical pre-prologue `rt_sb_stack_err` guard, caller-visible `tk=2`).
% local
% -spec xav_amir_nhr_init(list(), xai_str_set(), map(), xai_str_int_map(), list(), xai_str_set(), xai_str_set()) -> {xai_str_int_map(), list(), xai_str_set(), xai_str_set()}.
xav_amir_nhr_init(Fents, StrictNoalloc, Icache, Cands, Edges, CompactSet, EntrySgSet) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> {values, Cands, Edges, CompactSet, EntrySgSet};
        false ->
            Fe = al_car(Fents),
            Flen = case (is_list(Fe) andalso Fe =/= []) of
                true -> xav_list_len(Fe);
                false -> -1
            end,
            Nm = case (Flen >= 5) of
                true -> al_str(al_nth(0, Fe));
                false -> nil
            end,
            Ngc = case (Flen >= 5) of
                true -> al_nth(1, Fe);
                false -> 1
            end,
            Insts = case (Flen >= 5) of
                true -> al_nth(4, Fe);
                false -> nil
            end,
            Jtbls = case (Flen =:= 6) of
                true -> al_nth(5, Fe);
                false -> nil
            end,
            Imap = case ((not (Nm =:= nil orelse Nm =:= [])) andalso
                (not (Icache =:= nil orelse Icache =:= [])) andalso
                maps:is_key(Nm, Icache)) of
                true -> al_nth(1, maps:get(Nm, Icache, nil));
                false -> nil
            end,
            case ((Nm =:= nil orelse Nm =:= []) orelse (not (Ngc =:= 0))) of
                true -> xav_amir_nhr_init(al_cdr(Fents), StrictNoalloc, Icache, Cands, Edges, CompactSet, EntrySgSet);
                false ->
                    HasFramedHdr = (xav_amir_nhr_pro_hdr(Insts) > 0),
                    AllowR1213 = xav_amir_nhr_allowed_mask(Insts),
                    IsCompact = ((not al_truthy(HasFramedHdr)) andalso (not (AllowR1213 =:= 0))),
                    HasEntrySg = case al_truthy(IsCompact) of true -> xav_amir_nhr_entry_sguard_p(Insts, Nm); false -> nil end,
                    {values, Deps, Tk} = xav_amir_nhr_scan_insts(
                        Insts,
                        0,
                        0,
                        Imap,
                        xav_amir_nhr_local_lbls(Insts, #{}),
                        StrictNoalloc,
                        AllowR1213,
                        HasFramedHdr,
                        HasEntrySg,
                        Jtbls,
                        true,
                        0
                    ),
                    xav_amir_nhr_init(
                        al_cdr(Fents),
                        StrictNoalloc,
                        Icache,
                        case al_truthy(Deps) of
                            true -> al_put(Cands, Nm, Tk);
                            false -> Cands
                        end,
                        case (is_list(Deps) andalso Deps =/= []) of
                            true -> al_cons(al_cons(Nm, Deps), Edges);
                            false -> Edges
                        end,
                        case (al_truthy(Deps) andalso al_truthy(IsCompact)) of
                            true -> al_put(CompactSet, Nm, true);
                            false -> CompactSet
                        end,
                        case (al_truthy(Deps) andalso al_truthy(HasEntrySg)) of
                            true -> al_put(EntrySgSet, Nm, true);
                            false -> EntrySgSet
                        end
                    )
            end
    end.

%% True when every callee label in `ds` remains in `cands`.
% local
% -spec xav_amir_nhr_deps_ok_p(list(), xai_str_int_map()) -> boolean().
xav_amir_nhr_deps_ok_p(Ds, Cands) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Ds), Cands)) of
            true -> nil;
            false -> xav_amir_nhr_deps_ok_p(al_cdr(Ds), Cands)
        end
    end.

%% One GFP pruning sweep over MIR no-heap-regs call-graph edges.
% local
% -spec xav_amir_nhr_prune_pass(list(), xai_str_int_map(), list(), boolean()) -> any().
xav_amir_nhr_prune_pass(Edges, Cands, Keep, Chg) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> [Cands, Keep, Chg];
        false ->
            E = al_car(Edges),
            Nm = al_car(E),
            case (not maps:is_key(Nm, Cands)) of
                true -> xav_amir_nhr_prune_pass(al_cdr(Edges), Cands, Keep, Chg);
                false -> case al_truthy(xav_amir_nhr_deps_ok_p(al_cdr(E), Cands)) of
                    true -> xav_amir_nhr_prune_pass(al_cdr(Edges), Cands, al_cons(E, Keep), Chg);
                    false -> xav_amir_nhr_prune_pass(al_cdr(Edges), maps:remove(Nm, Cands), Keep, true)
                end
            end
    end.

%% Iterate MIR no-heap-regs GFP pruning to convergence, returning `(values surviving-cands surviving-edges)`.
% local
% -spec xav_amir_nhr_fix(list(), xai_str_int_map()) -> {xai_str_int_map(), list()}.
xav_amir_nhr_fix(Edges, Cands) ->
    Pr = xav_amir_nhr_prune_pass(Edges, Cands, nil, nil),
    case al_truthy(al_nth(2, Pr)) of
        true -> xav_amir_nhr_fix(al_nth(1, Pr), al_nth(0, Pr));
        false -> {values, al_nth(0, Pr), al_nth(1, Pr)}
    end.

%% Maximum caller-visible transitive trap kind (`0` < `1` < `2`) across callee labels `ds` in `cands`; callees
%% carrying a pre-prologue entry stack guard (`entry-sg-set`) expose caller-visible `tk=2`.
% local
% -spec xav_amir_nhr_max_tk(list(), xai_str_int_map(), xai_str_set(), integer()) -> integer().
xav_amir_nhr_max_tk(Ds, Cands, EntrySgSet, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false ->
            V = case maps:is_key(al_car(Ds), EntrySgSet) of
                true -> 2;
                false -> al_map_get_or(Cands, al_car(Ds), 2)
            end,
            xav_amir_nhr_max_tk(
                al_cdr(Ds),
                Cands,
                EntrySgSet,
                case (V > Acc) of
                    true -> V;
                    false -> Acc
                end
            )
    end.

%% One LFP pass propagating caller-visible transitive trap kinds (`0`=trap-free, `1`=IPRA-noreturn fatal, `2`=framed-NHR fatal).
% local
% -spec xav_amir_nhr_tk_pass(list(), xai_str_int_map(), xai_str_set(), boolean()) -> {xai_str_int_map(), boolean()}.
xav_amir_nhr_tk_pass(Edges, Cands, EntrySgSet, Chg) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> {values, Cands, Chg};
        false ->
            E = al_car(Edges),
            Nm = al_car(E),
            Ov = al_map_get_or(Cands, Nm, 2),
            Nv = xav_amir_nhr_max_tk(al_cdr(E), Cands, EntrySgSet, Ov),
            case (Nv =:= Ov) of
                true -> xav_amir_nhr_tk_pass(al_cdr(Edges), Cands, EntrySgSet, Chg);
                false -> xav_amir_nhr_tk_pass(al_cdr(Edges), al_put(Cands, Nm, Nv), EntrySgSet, true)
            end
    end.

%% Iterate NHR trap-kind LFP to convergence, failing closed to empty map if step cap expires.
% local
% -spec xav_amir_nhr_tk_fix(list(), xai_str_int_map(), xai_str_set(), integer()) -> xai_str_int_map().
xav_amir_nhr_tk_fix(Edges, Cands, EntrySgSet, Steps) ->
    case (Steps =< 0) of
        true -> #{};
        false ->
            {values, C2, Chg} = xav_amir_nhr_tk_pass(Edges, Cands, EntrySgSet, nil),
            case al_truthy(Chg) of
                true -> xav_amir_nhr_tk_fix(Edges, C2, EntrySgSet, al_wrap((Steps - 1)));
                false -> C2
            end
    end.

%% Prune any compact `r12`/`r13`-borrowing candidate in `ks` whose converged body trap kind reached `2`
%% (header-dependent traps / `rt-nhr-safe`), returning `(values pruned-cands changed-p)`.
% local
% -spec xav_amir_nhr_drop_compact_tk2(list(), xai_str_int_map(), boolean()) -> {xai_str_int_map(), boolean()}.
xav_amir_nhr_drop_compact_tk2(Ks, Cands, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, Cands, Chg};
        false -> case (maps:is_key(al_car(Ks), Cands) andalso (al_map_get_or(Cands, al_car(Ks), 0) >= 2)) of
            true -> xav_amir_nhr_drop_compact_tk2(al_cdr(Ks), maps:remove(al_car(Ks), Cands), true);
            false -> xav_amir_nhr_drop_compact_tk2(al_cdr(Ks), Cands, Chg)
        end
    end.

%% Promote every surviving entry-stack-guard function in `ks` to caller-visible `tk=2` in the final `mir-nhr` map
%% so `xav-amir-nhr-call-err` allows framed NHR callers while rejecting compact unframed `push r12/r13` callers.
% local
% -spec xav_amir_nhr_mark_entry_sg_tk2(list(), xai_str_int_map()) -> xai_str_int_map().
xav_amir_nhr_mark_entry_sg_tk2(Ks, Cands) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cands;
        false -> case maps:is_key(al_car(Ks), Cands) of
            true -> xav_amir_nhr_mark_entry_sg_tk2(al_cdr(Ks), al_put(Cands, al_car(Ks), 2));
            false -> xav_amir_nhr_mark_entry_sg_tk2(al_cdr(Ks), Cands)
        end
    end.

%% Joint GFP+LFP fixpoint: prune unreachable/disqualified callees, propagate transitive trap kinds, then drop any
%% compact `r12`/`r13` candidate with body `tk == 2` and re-prune cascading callers until convergence (fail closed on cap).
% local
% -spec xav_amir_nhr_joint_fix(list(), xai_str_int_map(), xai_str_set(), xai_str_set(), integer()) -> xai_str_int_map().
xav_amir_nhr_joint_fix(Edges, Cands, CompactSet, EntrySgSet, Steps) ->
    case (Steps =< 0) of
        true -> #{};
        false ->
            {values, C1, E1} = xav_amir_nhr_fix(Edges, Cands),
            C2 = case (E1 =:= nil orelse E1 =:= []) of
                true -> C1;
                false -> xav_amir_nhr_tk_fix(E1, C1, EntrySgSet, al_wrap((2 + al_wrap((4 * al_len(C1))))))
            end,
            case (al_len(CompactSet) =:= 0) of
                true -> C2;
                false ->
                    {values, C3, Chg} = xav_amir_nhr_drop_compact_tk2(maps:keys(CompactSet), C2, nil),
                    case al_truthy(Chg) of
                        true -> xav_amir_nhr_joint_fix(E1, C3, CompactSet, EntrySgSet, al_wrap((Steps - 1)));
                        false -> C3
                    end
            end
    end.

%% Independently compute the map of MIR functions in `fents` proven free of allocation, unwinding traps, and unsaved
%% `r12`/`r13` use, mapping each qualifying function name to its caller-visible transitive trap kind (`0`=trap-free,
%% `1`=IPRA-noreturn fatal traps only, `2`=framed-NHR fatal traps or pre-prologue entry stack guard). Compact unframed
%% `r12`/`r13` candidates whose body transitive trap kind reaches `2` (and their cascading callers) are pruned.
% -spec xav_amir_compute_nhr_set(list(), xai_str_set(), map()) -> xai_str_int_map().
xav_amir_compute_nhr_set(Fents, StrictNoalloc, Icache) ->
    {values, C0, E0, Cmp0, Esg0} = xav_amir_nhr_init(Fents, StrictNoalloc, Icache, #{}, nil, #{}, #{}),
    Res = case (E0 =:= nil orelse E0 =:= []) of
        true ->
            case (al_len(Cmp0) =:= 0) of
                true -> C0;
                false ->
                    {values, C1, _Chg} = xav_amir_nhr_drop_compact_tk2(maps:keys(Cmp0), C0, nil),
                    C1
            end;
        false -> xav_amir_nhr_joint_fix(E0, C0, Cmp0, Esg0, al_wrap((2 + al_len(C0))))
    end,
    case (al_len(Esg0) =:= 0) of
        true -> Res;
        false -> xav_amir_nhr_mark_entry_sg_tk2(maps:keys(Esg0), Res)
    end.

%% True when no instruction in `insts` writes `gs:` (TC/catch/sandbox state) or calls any sandbox/unwind routine.
% local
% -spec xav_amir_insts_no_tc_p(list()) -> boolean().
xav_amir_insts_no_tc_p(Insts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> true;
        false -> case (not al_pairp(al_car(Insts))) of
            true -> nil;
            false -> Ins = al_car(Insts),
            Op = al_car(Ins),
            Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                true -> xav_i2(Ins);
                false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) of
                    true -> xav_i1(Ins);
                    false -> nil
                end
            end,
            case ((Op =:= 71) orelse
                (Op =:= 150) orelse
                (is_list(Tgt) andalso
                    ((Tgt =:= "rt_unwind_return") orelse
                        (Tgt =:= "rt_b_error") orelse
                        (Tgt =:= "rt_b_error_sb") orelse
                        al_truthy(string_eq_at(Tgt, 0, "rt_sb_")) orelse
                        al_truthy(string_eq_at(Tgt, 0, "rt_sandbox_")) orelse
                        al_truthy(string_eq_at(Tgt, 0, "rt_b_xa_jit_sandbox"))))) of
                true -> nil;
                false -> xav_amir_insts_no_tc_p(al_cdr(Insts))
            end
        end
    end.

%% True when the entire MIR dump contains zero `gs:` writes and zero sandbox/unwind calls (closed-world `no-tc` dump).
% -spec xav_amir_dump_no_tc_p(list()) -> boolean().
xav_amir_dump_no_tc_p(Fents) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> true;
        false -> case (not (al_pairp(al_car(Fents)) andalso (xav_list_len(al_car(Fents)) >= 5))) of
            true -> nil;
            false -> case (not al_truthy(xav_amir_insts_no_tc_p(al_nth(4, al_car(Fents))))) of
                true -> nil;
                false -> xav_amir_dump_no_tc_p(al_cdr(Fents))
            end
        end
    end.

%% Drop frame-local no-heap-regs metadata on frame teardown while retaining any unrestored `r12`/`r13` dirty bits.
% -spec xav_amir_nhr_teardown_fpm(xai_fp_map()) -> xai_fp_map().
xav_amir_nhr_teardown_fpm(Fpm) ->
    F1 = case maps:is_key(38, Fpm) of
        true -> maps:remove(38, Fpm);
        false -> Fpm
    end,
    Cs = (al_map_get_or(F1, 39, 0) band 12),
    case (Cs =:= 0) of
        true ->
            case maps:is_key(39, F1) of
                true -> maps:remove(39, F1);
                false -> F1
            end;
        false -> al_put(F1, 39, Cs)
    end.

%% AIR GC-slot range: [-8*(nslots+1) .. -16] (slots 0..nslots-1; saved roots occupy first k slots!)
% -spec xav_amir_is_gc_slot_p(boolean(), boolean(), integer(), integer()) -> boolean().
xav_amir_is_gc_slot_p(Framed, HasPushi, Nslots, Off) ->
    case al_truthy(Framed) of
        true ->
            case al_truthy(HasPushi) of
                true ->
                    ((Nslots > 0) andalso (Off =< -16) andalso (Off >= al_wrap((-8 * al_wrap((Nslots + 1))))));
                false -> nil
            end;
        false -> nil
    end.

%% Taint every 8-byte aligned GC root slot overlapping `[lo, hi)` within `[gc-lo, -8)` as holding raw/unrooted data.
% -spec xav_amir_taint_gc_range(integer(), integer(), integer(), xai_rslots_map()) -> xai_rslots_map().
xav_amir_taint_gc_range(Lo, Hi, GcLo, Rslots) ->
    Alo = case (Lo > GcLo) of
        true -> Lo;
        false -> GcLo
    end,
    Ahi = case (Hi < -8) of
        true -> Hi;
        false -> -8
    end,
    case (Alo >= Ahi) of
        true -> Rslots;
        false -> xav_taint_gc_loop(xav_align_down_8(Alo), xav_align_down_8(al_wrap((Ahi - 1))), Rslots)
    end.

%% Clip an AIR stack store span [lo, hi) below the frame header (-8) and apply coverage-aware raw tainting at any depth
%% (no floor: a raw spill far below the GC window must not leave a stale clean tag that a later 8-byte reload trusts).
% -spec xav_amir_taint_store_range(integer(), integer(), xai_rslots_map()) -> xai_rslots_map().
xav_amir_taint_store_range(Lo, Hi, Rslots) ->
    Ahi = case (Hi < -8) of
        true -> Hi;
        false -> -8
    end,
    case (Lo >= Ahi) of
        true -> Rslots;
        false -> xav_taint_store_loop(xav_align_down_8(Lo), xav_align_down_8(al_wrap((Ahi - 1))), Lo, Hi, Rslots)
    end.

%% Check whether any tainted stack offset in overflow map `ov` falls inside the active GC root-slot range.
% -spec xav_amir_rslots_has_gc_loop(xai_int_list(), xai_rslots_ov(), boolean(), boolean(), integer()) -> boolean().
xav_amir_rslots_has_gc_loop(Ks, Ov, Framed, HasPushi, Nslots) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            V = maps:get(al_car(Ks), Ov, nil),
            case (not (V =:= nfx)) of
                true ->
                    case (not (V =:= 'nfx-nil')) of
                        true ->
                            case (not (V =:= fx)) of
                                true ->
                                    xav_amir_is_gc_slot_p(Framed, HasPushi, Nslots, al_car(Ks));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xav_amir_rslots_has_gc_loop(al_cdr(Ks), Ov, Framed, HasPushi, Nslots)
        end
    end.

%% Fast-path check for whether any active GC root slot is currently tainted with raw/uninitialized data at a safepoint.
% -spec xav_amir_rslots_has_gc_p(xai_rslots_map(), boolean(), boolean(), integer()) -> boolean().
xav_amir_rslots_has_gc_p(Rslots, Framed, HasPushi, Nslots) ->
    case ((not al_truthy(Framed)) orelse
        (not al_truthy(HasPushi)) orelse
        (Nslots =< 0) orelse
        (Rslots =:= 0)) of
        true -> nil;
        false -> case is_number(Rslots) of
            true -> xav_rs_word_bad_p(Rslots, 0, 19, Nslots, Nslots);
            false -> case xav_rs_word_bad_p(al_car(Rslots), 0, 19, Nslots, Nslots) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (Nslots > 19) of
                        true ->
                            xav_rs_word_bad_p(al_car(al_cdr(Rslots)), 19, 19, Nslots, Nslots);
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            begin
                                Ov = al_cdr(al_cdr(Rslots)),
                                case (al_len(Ov) > 0) of
                                    true ->
                                        xav_amir_rslots_has_gc_loop(maps:keys(Ov), Ov, Framed, HasPushi, Nslots);
                                    false -> nil
                                end
                            end
                    end
            end
        end
    end.

%% Map a callee-saved register (`3, 12, 13, 14, 15`) to its slot index `0..4` in the compact `soffs` vector, or `-1`.
% local
% -spec xav_amir_soffs_idx(integer()) -> integer().
xav_amir_soffs_idx(R) ->
    case R of
        3 -> 0;
        12 -> 1;
        13 -> 2;
        14 -> 3;
        15 -> 4;
        _ -> -1
    end.

%% Return the saved rbp-relative negative offset of callee-saved register `r` in `soffs`, or `0` if unsaved.
% -spec xav_amir_soffs_get(any(), integer()) -> integer().
xav_amir_soffs_get(Soffs, R) ->
    case (Soffs =:= nil orelse Soffs =:= []) of
        true -> 0;
        false ->
            Si = xav_amir_soffs_idx(R),
            case (Si < 0) of
                true -> 0;
                false -> al_at(Soffs, Si)
            end
    end.

%% Record saved strictly negative offset `off < 0` for callee-saved register `r` in the 5-slot `soffs` vector.
%% Fails closed if a non-negative offset is ever passed (0 is reserved as the absent sentinel).
% -spec xav_amir_soffs_put(any(), integer(), integer()) -> any().
xav_amir_soffs_put(Soffs, R, Off) ->
    case (Off >= 0) of
        true -> error(("xav-amir-soffs-put: non-negative save offset " ++ al_str(Off)));
        false ->
            O0 = case (Soffs =:= nil orelse Soffs =:= []) of
                true -> 0;
                false -> al_at(Soffs, 0)
            end,
            O1 = case (Soffs =:= nil orelse Soffs =:= []) of
                true -> 0;
                false -> al_at(Soffs, 1)
            end,
            O2 = case (Soffs =:= nil orelse Soffs =:= []) of
                true -> 0;
                false -> al_at(Soffs, 2)
            end,
            O3 = case (Soffs =:= nil orelse Soffs =:= []) of
                true -> 0;
                false -> al_at(Soffs, 3)
            end,
            O4 = case (Soffs =:= nil orelse Soffs =:= []) of
                true -> 0;
                false -> al_at(Soffs, 4)
            end,
            case R of
                3 -> al_vec([Off, O1, O2, O3, O4]);
                12 -> al_vec([O0, Off, O2, O3, O4]);
                13 -> al_vec([O0, O1, Off, O3, O4]);
                14 -> al_vec([O0, O1, O2, Off, O4]);
                15 -> al_vec([O0, O1, O2, O3, Off]);
                _ -> Soffs
            end
    end.

%% Clear saved slot `r` from the 5-slot `soffs` vector, collapsing to `nil` when all five slots are absent.
% -spec xav_amir_soffs_del(any(), integer()) -> any().
xav_amir_soffs_del(Soffs, R) ->
    case (Soffs =:= nil orelse Soffs =:= []) of
        true -> nil;
        false ->
            O0 = case (R =:= 3) of
                true -> 0;
                false -> al_at(Soffs, 0)
            end,
            O1 = case (R =:= 12) of
                true -> 0;
                false -> al_at(Soffs, 1)
            end,
            O2 = case (R =:= 13) of
                true -> 0;
                false -> al_at(Soffs, 2)
            end,
            O3 = case (R =:= 14) of
                true -> 0;
                false -> al_at(Soffs, 3)
            end,
            O4 = case (R =:= 15) of
                true -> 0;
                false -> al_at(Soffs, 4)
            end,
            case ((O0 =:= 0) andalso (O1 =:= 0) andalso (O2 =:= 0) andalso (O3 =:= 0) andalso (O4 =:= 0)) of
                true -> nil;
                false -> al_vec([O0, O1, O2, O3, O4])
            end
    end.

%% Count how many callee-saved registers are recorded in `soffs` (`0..5`).
% -spec xav_amir_soffs_count(any()) -> integer().
xav_amir_soffs_count(Soffs) ->
    case (Soffs =:= nil orelse Soffs =:= []) of
        true -> 0;
        false ->
            al_wrap((case (al_at(Soffs, 0) =:= 0) of
    true -> 0;
    false -> 1
end + al_wrap((case (al_at(Soffs, 1) =:= 0) of
    true -> 0;
    false -> 1
end + al_wrap((case (al_at(Soffs, 2) =:= 0) of
    true -> 0;
    false -> 1
end + al_wrap((case (al_at(Soffs, 3) =:= 0) of
    true -> 0;
    false -> 1
end + case (al_at(Soffs, 4) =:= 0) of
    true -> 0;
    false -> 1
end))))))))
    end.

%% True when single saved slot `off` (0 = absent) overlaps half-open `[lo, hi)`.
% local
% -spec xav_soffs_slot_ov_p(integer(), integer(), integer()) -> boolean().
xav_soffs_slot_ov_p(Off, Lo, Hi) ->
    ((not (Off =:= 0)) andalso (Lo < al_wrap((Off + 8))) andalso (Hi > Off)).

%% Check whether a stack write spanning `[lo, hi)` overlaps any 8-byte slot holding a saved callee-saved register.
% -spec xav_amir_soffs_overlap_p(any(), integer(), integer()) -> boolean().
xav_amir_soffs_overlap_p(Soffs, Lo, Hi) ->
    case (Soffs =:= nil orelse Soffs =:= []) of
        true -> nil;
        false ->
            case xav_soffs_slot_ov_p(al_at(Soffs, 0), Lo, Hi) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_soffs_slot_ov_p(al_at(Soffs, 1), Lo, Hi) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_soffs_slot_ov_p(al_at(Soffs, 2), Lo, Hi) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_soffs_slot_ov_p(al_at(Soffs, 3), Lo, Hi) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xav_soffs_slot_ov_p(al_at(Soffs, 4), Lo, Hi)
                                    end
                            end
                    end
            end
    end.

%% Check whether a stack access spanning `[lo, hi)` overlaps any 8-byte slot holding saved `r12` or `r13`.
% -spec xav_amir_soffs_r1213_overlap_p(any(), integer(), integer()) -> boolean().
xav_amir_soffs_r1213_overlap_p(Soffs, Lo, Hi) ->
    case (Soffs =:= nil orelse Soffs =:= []) of
        true -> nil;
        false ->
            case xav_soffs_slot_ov_p(al_at(Soffs, 1), Lo, Hi) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_soffs_slot_ov_p(al_at(Soffs, 2), Lo, Hi)
            end
    end.

%% True if any saved callee-saved slot [rbp+off..off+8) lies below nrsp (i.e. off < nrsp + 8).
% -spec xav_amir_soffs_popped_p(any(), integer()) -> boolean().
xav_amir_soffs_popped_p(Soffs, NrspRbp) ->
    case (Soffs =:= nil orelse Soffs =:= []) of
        true -> nil;
        false ->
            (((not (al_at(Soffs, 0) =:= 0)) andalso (al_at(Soffs, 0) < NrspRbp)) orelse
                ((not (al_at(Soffs, 1) =:= 0)) andalso (al_at(Soffs, 1) < NrspRbp)) orelse
                ((not (al_at(Soffs, 2) =:= 0)) andalso (al_at(Soffs, 2) < NrspRbp)) orelse
                ((not (al_at(Soffs, 3) =:= 0)) andalso (al_at(Soffs, 3) < NrspRbp)) orelse
                ((not (al_at(Soffs, 4) =:= 0)) andalso (al_at(Soffs, 4) < NrspRbp)))
    end.

%% Return true when two compact `soffs` representations hold identical saved-register offsets.
% -spec xav_amir_soffs_eq_p(any(), any()) -> boolean().
xav_amir_soffs_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> ((al_at(A, 0) =:= al_at(B, 0)) andalso
                (al_at(A, 1) =:= al_at(B, 1)) andalso
                (al_at(A, 2) =:= al_at(B, 2)) andalso
                (al_at(A, 3) =:= al_at(B, 3)) andalso
                (al_at(A, 4) =:= al_at(B, 4)))
        end
    end.

%% Check structural equality of two 18-slot AIR MIR abstract state vectors to detect worklist fixed-point convergence.
% -spec xav_amir_st_eq_p(xai_amir_st(), xai_amir_st()) -> boolean().
xav_amir_st_eq_p(S1, S2) ->
    case (S1 =:= S2) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_at(S1, 0) =:= al_at(S2, 0)) of
                true ->
                    case (al_at(S1, 14) =:= al_at(S2, 14)) of
                        true ->
                            case (al_at(S1, 15) =:= al_at(S2, 15)) of
                                true ->
                                    case (al_at(S1, 17) =:= al_at(S2, 17)) of
                                        true ->
                                            case al_truthy(xav_cfm_eq_p(al_at(S1, 16), al_at(S2, 16))) of
                                                true ->
                                                    case (al_at(S1, 1) =:= al_at(S2, 1)) of
                                                        true ->
                                                            case (al_at(S1, 2) =:= al_at(S2, 2)) of
                                                                true ->
                                                                    case (al_at(S1, 3) =:= al_at(S2, 3)) of
                                                                        true ->
                                                                            case (al_at(S1, 4) =:= al_at(S2, 4)) of
                                                                                true ->
                                                                                    case (al_at(S1, 5) =:= al_at(S2, 5)) of
                                                                                        true ->
                                                                                            case (al_at(S1, 8) =:= al_at(S2, 8)) of
                                                                                                true ->
                                                                                                    case (al_at(S1, 9) =:= al_at(S2, 9)) of
                                                                                                        true ->
                                                                                                            case (al_at(S1, 12) =:= al_at(S2, 12)) of
                                                                                                                true ->
                                                                                                                    case (al_at(S1, 13) =:= al_at(S2, 13)) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xav_amir_soffs_eq_p(al_at(S1, 7), al_at(S2, 7))) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xav_rslots_eq_p(al_at(S1, 6), al_at(S2, 6))) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xav_fpm_eq_p(al_at(S1, 10), al_at(S2, 10))) of
                                                                                                                                                true ->
                                                                                                                                                    xav_ubnd_eq_p(al_at(S1, 11), al_at(S1, 12), al_at(S2, 11), al_at(S2, 12));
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
    end.

%% Merge AIR MIR states at CFG join: rsp, framed(1), has-pushi(2), rbp-saved(4), saved-cs(56), nslots and the catch
%% records this function installed (fpm key 35) MUST match! The dirty bits (448) and the freed-header flag (32768, set
%% by `mov rsp, rbp`) join by union.
% -spec xav_amir_st_merge(xai_amir_st(), xai_amir_st(), string(), integer()) -> {boolean(), any()}.
xav_amir_st_merge(Old, New, FnName, Blk) ->
    Rsp1 = al_at(Old, 0),
    Rsp2 = al_at(New, 0),
    Ns1 = al_at(Old, 1),
    Ns2 = al_at(New, 1),
    Fl1 = al_at(Old, 2),
    Fl2 = al_at(New, 2),
    Fpm1 = al_at(Old, 10),
    Fpm2 = al_at(New, 10),
    case (not (Rsp1 =:= Rsp2)) of
        true -> {values, nil, (FnName ++ " blk#" ++ al_str(Blk) ++ ": MIR stack depth mismatch at merge (" ++ al_str(Rsp1) ++ " vs " ++ al_str(Rsp2) ++ ")")};
        false -> case (not ((Fl1 band 1087) =:= (Fl2 band 1087))) of
            true -> {values, nil, (FnName ++ " blk#" ++ al_str(Blk) ++ ": MIR frame state mismatch at merge (" ++ al_str((Fl1 band 1087)) ++ " vs " ++ al_str((Fl2 band 1087)) ++ ")")};
            false -> case (al_truthy(xav_flag_pm(Fl1, 2)) andalso
                (not (Ns1 =:= Ns2)) andalso
                (not al_truthy(xav_flag_pm(Fl1, 1024)))) of
                true -> {values, nil, (FnName ++ " blk#" ++ al_str(Blk) ++ ": MIR nslots mismatch at merge (" ++ al_str(Ns1) ++ " vs " ++ al_str(Ns2) ++ ")")};
                false -> case (not al_truthy(xav_amir_soffs_eq_p(al_at(Old, 7), al_at(New, 7)))) of
                    true -> {values, nil, (FnName ++ " blk#" ++ al_str(Blk) ++ ": MIR saved-root slot offsets mismatch at merge")};
                    false -> case ((not (Fpm1 =:= Fpm2)) andalso
                        (not ((al_len(Fpm1) =:= 0) andalso (al_len(Fpm2) =:= 0))) andalso
                        (not (al_map_get_or(Fpm1, 35, nil) =:= al_map_get_or(Fpm2, 35, nil)))) of
                        true -> {values, nil, (FnName ++ " blk#" ++ al_str(Blk) ++ ": MIR catch record nesting mismatch at merge")};
                        false -> case ((not (Fpm1 =:= Fpm2)) andalso
                            (not ((al_len(Fpm1) =:= 0) andalso (al_len(Fpm2) =:= 0))) andalso
                            (not (al_map_get_or(Fpm1, 38, 0) =:= al_map_get_or(Fpm2, 38, 0)))) of
                            true -> {values, nil, (FnName ++ " blk#" ++ al_str(Blk) ++ ": MIR no-heap-regs frame header mismatch at merge")};
                            false -> case ((not (Fpm1 =:= Fpm2)) andalso
                                (not ((al_len(Fpm1) =:= 0) andalso (al_len(Fpm2) =:= 0))) andalso
                                (not ((al_map_get_or(Fpm1, 39, 0) band 3) =:= (al_map_get_or(Fpm2, 39, 0) band 3)))) of
                                true -> {values, nil, (FnName ++ " blk#" ++ al_str(Blk) ++ ": MIR no-heap-regs saved-reg state mismatch at merge")};
                                false -> StructFl = (Fl1 band 1087),
                                DirtyFl = ((Fl1 bor Fl2) band 33216),
                                ProFl = ((Fl1 band Fl2) band 31232),
                                Mfl = ((StructFl bor (DirtyFl bor ProFl)) bor al_wrap((case (xav_hi(Fl1) > xav_hi(Fl2)) of
    true -> xav_hi(Fl1);
    false -> xav_hi(Fl2)
end bsl 16))),
                                Mns = case (Ns2 < Ns1) of
                                    true -> Ns2;
                                    false -> Ns1
                                end,
                                Mam = (al_at(Old, 3) band al_at(New, 3)),
                                Mb1 = (al_at(Old, 4) band al_at(New, 4)),
                                Mvk = xav_vk_join(al_at(Old, 5), al_at(New, 5)),
                                Mrs = xav_rslots_merge(al_at(Old, 6), al_at(New, 6)),
                                Maux = (al_at(Old, 8) band al_at(New, 8)),
                                Mnfx = xav_nfx_merge(al_at(Old, 9), al_at(New, 9)),
                                Mfpm = xav_fpm_merge(Fpm1, Fpm2),
                                Mcd = xav_cd_join(al_at(Old, 13), al_at(New, 13)),
                                {values, Mub, Mum} = xav_ubnd_merge(al_at(Old, 11), al_at(Old, 12), al_at(New, 11), al_at(New, 12)),
                                {values, Mca, Mcb, Mcm, Mce} = xav_amir_cfi_join(Old, New),
                                case ((Mns =:= Ns1) andalso
                                    (Mfl =:= Fl1) andalso
                                    (Mam =:= al_at(Old, 3)) andalso
                                    (Mb1 =:= al_at(Old, 4)) andalso
                                    (Mvk =:= al_at(Old, 5)) andalso
                                    (Maux =:= al_at(Old, 8)) andalso
                                    (Mnfx =:= al_at(Old, 9)) andalso
                                    (Mum =:= al_at(Old, 12)) andalso
                                    (Mcd =:= al_at(Old, 13)) andalso
                                    (Mrs =:= al_at(Old, 6)) andalso
                                    (Mfpm =:= Fpm1) andalso
                                    (Mub =:= al_at(Old, 11)) andalso
                                    (Mca =:= al_at(Old, 14)) andalso
                                    (Mcb =:= al_at(Old, 15)) andalso
                                    (Mcm =:= al_at(Old, 16)) andalso
                                    (Mce =:= al_at(Old, 17))) of
                                    true -> {values, true, Old};
                                    false ->
                                        {values, true, al_vec([
    Rsp1,
    Mns,
    Mfl,
    Mam,
    Mb1,
    Mvk,
    Mrs,
    al_at(Old, 7),
    Maux,
    Mnfx,
    Mfpm,
    Mub,
    Mum,
    Mcd,
    Mca,
    Mcb,
    Mcm,
    Mce
])}
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Running-count AIR frames (xa-be-x64-gcd, flag bit 1024): mark the slots of rbp-offset range [lo, hi) below the
%% active GC window (slots start at -16) and no deeper than -408 as 'uninit, freshly reserved or left unscanned across
%% a GC-capable call; with KEEP-RAW, slots known raw stay raw.
xav_amir_uninit_below_window(Lo, Hi, Nslots, Rslots, KeepRaw) ->
    Top = case (Nslots > 0) of
        true -> al_wrap((-8 * al_wrap((Nslots + 1))));
        false -> -8
    end,
    H = case (Hi < Top) of
        true -> Hi;
        false -> Top
    end,
    L = case (Lo > -408) of
        true -> Lo;
        false -> -408
    end,
    case (L >= H) of
        true -> Rslots;
        false ->
            xav_uninit_range_loop(
                xav_align_down_8(al_wrap((H - 1))),
                (al_wrap((L + 7)) band -8),
                Rslots,
                KeepRaw
            )
    end.

%% True when the rbp-offset byte range [lo, lo+w) overlaps a GC slot of an n-slot AIR frame (slot i at -16-8i)
%% marked 'uninit: never written since reserved, or left unscanned across a GC-capable call.
xav_amir_uninit_gc_read_p(Rslots, Lo, W, N) ->
    case (Rslots =:= 0) of
        true -> nil;
        false ->
            S = xav_align_down_8(Lo),
            case (S >= al_wrap((Lo + W))) of
                true -> nil;
                false -> case ((S =< -16) andalso
                    (S >= al_wrap((-8 * al_wrap((N + 1))))) andalso
                    (xav_rs_get(Rslots, S) =:= uninit)) of
                    true -> true;
                    false -> xav_amir_uninit_gc_read_p(
                        Rslots,
                        al_wrap((S + 8)),
                        al_wrap((W - al_wrap((al_wrap((S + 8)) - Lo)))),
                        N
                    )
                end
            end
    end.

%% AIR GC-root window check at a GC call on overflow map `ov`.
% -spec xav_amir_rslots_bad_loop(any(), xai_rslots_ov(), any(), any(), any(), any()) -> any().
xav_amir_rslots_bad_loop(Ks, Ov, Framed, HasPushi, Lo, Hi) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            V = maps:get(al_car(Ks), Ov, nil),
            case ((V =:= nfx) orelse (V =:= 'nfx-nil') orelse (V =:= fx)) of
                true -> nil;
                false -> case (V =:= uninit) of
                    true -> xav_amir_is_gc_slot_p(Framed, HasPushi, Lo, al_car(Ks));
                    false -> xav_amir_is_gc_slot_p(Framed, HasPushi, Hi, al_car(Ks))
                end
            end
        end) of
            true -> true;
            false -> xav_amir_rslots_bad_loop(al_cdr(Ks), Ov, Framed, HasPushi, Lo, Hi)
        end
    end.

%% True when an AIR GC call would scan a bad slot (see xav-amir-rslots-bad-loop); HI below LO counts as LO.
xav_amir_rslots_bad_p(Rslots, Framed, HasPushi, Lo, Hi) ->
    H = case (Hi > Lo) of
        true -> Hi;
        false -> Lo
    end,
    case ((not al_truthy(Framed)) orelse (not al_truthy(HasPushi)) orelse (H =< 0) orelse (Rslots =:= 0)) of
        true -> nil;
        false -> case is_number(Rslots) of
            true -> xav_rs_word_bad_p(Rslots, 0, 19, Lo, H);
            false -> case xav_rs_word_bad_p(al_car(Rslots), 0, 19, Lo, H) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (H > 19) of
                        true ->
                            xav_rs_word_bad_p(al_car(al_cdr(Rslots)), 19, 19, Lo, H);
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            begin
                                Ov = al_cdr(al_cdr(Rslots)),
                                case (al_len(Ov) > 0) of
                                    true ->
                                        xav_amir_rslots_bad_loop(maps:keys(Ov), Ov, Framed, HasPushi, Lo, H);
                                    false -> nil
                                end
                            end
                    end
            end
        end
    end.

%% AIR running GC slot count store (142 rbp -8 c): only in a running-count frame body (bit 1024, prologue done), never
%% below its saved callee roots, within the allocated stack, and never covering a raw/uninit slot (all slots below the
%% new count must hold GC-safe values).
% -spec xav_amir_count_store(any(), xai_amir_st(), any(), any()) -> any().
xav_amir_count_store(Ins, St, FnName, Idx) ->
    C = xav_i3(Ins),
    Rsp = al_at(St, 0),
    Flags = al_at(St, 2),
    Soffs = al_at(St, 7),
    Framed = xav_flag_pm(Flags, 1),
    HasPushi = xav_flag_pm(Flags, 2),
    case (not (al_truthy(Framed) andalso
        al_truthy(HasPushi) andalso
        al_truthy(xav_flag_pm(Flags, 1024)) andalso
        (not al_truthy(xav_flag_pm(Flags, 512))))) of
        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": GC slot count store outside a running-count frame body")};
        false -> case (C < xav_amir_soffs_count(Soffs)) of
            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": GC slot count " ++ al_str(C) ++ " below the saved callee roots")};
            false -> case (C > 50) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": GC slot count " ++ al_str(C) ++ " above the running-count limit 50")};
                false -> case (Rsp > al_wrap((-8 * al_wrap((C + 2))))) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": GC slot count " ++ al_str(C) ++ " exceeds allocated stack rsp=" ++ al_str(Rsp))};
                    false -> case al_truthy(xav_amir_rslots_has_gc_p(al_at(St, 6), Framed, HasPushi, C)) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": GC slot count " ++ al_str(C) ++ " covers a raw/uninit slot")};
                        false -> {values, true, xav_amir_mk_st(
    Rsp,
    C,
    xav_hi_set(Flags, C),
    al_at(St, 3),
    al_at(St, 4),
    al_at(St, 5),
    al_at(St, 6),
    Soffs,
    al_at(St, 8),
    al_at(St, 9),
    al_at(St, 10),
    al_at(St, 11),
    al_at(St, 12),
    al_at(St, 13)
), nil}
                    end
                end
            end
        end
    end.

%% Thread-context words that hold Alien values: aligned 8-byte slots in the GC-scanned mv-roots (232..263), root-stash
%% (65480) and JEV/parse cache (69744..69799) regions plus the extra-args buffer (512..8703). Every unaligned offset
%% and every other gs: word (TC base, nursery/old-space bounds, stack limit, catch chain, MV count/marker, JIT root
%% table pointers, sandbox state, counters) is a raw machine word (R2-03).
% -spec xav_tc_value_off_p(integer()) -> boolean().
xav_tc_value_off_p(Off) ->
    (((Off band 7) =:= 0) andalso
        (((Off >= 232) andalso (Off < 264)) orelse
            ((Off >= 512) andalso (Off < 8704)) orelse
            ((Off >= 65480) andalso (Off < 65488)) orelse
            ((Off >= 69744) andalso (Off < 69800)))).

%% True when a 64-bit load of `[base+disp]` through TC provenance `p` does not read an aligned Alien-value word
%% (xav-tc-value-off-p through the exact TC base 'tcb): raw TC words (gs:[328] fuel, gs:[216] mv-count, nursery/FFI
%% heap bounds, catch-record fields including `[ctop+24]`), unaligned TC slices and unknown offsets all load raw (2).
% local
% -spec xav_tc_raw_load_p(any(), any()) -> boolean().
xav_tc_raw_load_p(P, Disp) ->
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> case ((is_list(P) andalso P =/= []) andalso
            (al_car(P) =:= tcb) andalso
            is_number(al_cdr(P)) andalso
            is_number(Disp) andalso
            (Disp >= -1000000000) andalso
            (Disp =< 1000000000)) of
            true -> (not al_truthy(xav_tc_value_off_p(al_wrap((al_cdr(P) + Disp)))));
            false -> true
        end
    end.

%% True when an AIR MIR load leaves a word that is never an Alien value in its destination, which must then be raw (2)
%% rather than "any" (3), so it can neither enter a GC root nor serve as a header-untag base (R2-03): a frame header or
%% caller-frame word (the [rbp-8] slot count, saved rbp, return address, anything above, an unaligned frame word, or any
%% unframed rbp/rsp/fp-copy stack load), a frame slot still marked 'uninit since `sub rsp` reserved it (`rc-frame` nil:
%% outside running-count frames, where 'uninit only ever means never written; a running-count frame also marks slots
%% left unscanned across a GC call 'uninit, and the compiler legitimately keeps fixnums there), a loaded heap-object
%% header word (`aux1`: provenance after the load), or a thread-context word outside xav-tc-value-off-p (both direct
%% gs: and 'tcb-based loads, unaligned offsets, catch-record words and unknown TC offsets included, plus any SIB load
%% with a frame- or TC-derived base or index). Covers mov-rm (2), mov-rgs (70), SIB loads (44) and lock xadd / xchg /
%% cmpxchg (72..74). A load through any other raw base stays "any": the backend addresses heap fields through raw
%% `lea r, [obj + off - tag]` pointers.
% -spec xav_amir_raw_load_p(list(), xai_amir_st(), boolean(), integer()) -> boolean().
xav_amir_raw_load_p(Ins, St, RcFrame, Aux1) ->
    Rsp = al_at(St, 0),
    Framed = xav_flag_pm(al_at(St, 2), 1),
    Rslots = al_at(St, 6),
    Fpm = al_at(St, 10),
    Cd = al_at(St, 13),
    case al_car(Ins) of
        70 -> (not al_truthy(xav_tc_value_off_p(al_nth(2, Ins))));
        2 -> Base = al_nth(2, Ins),
        Off = al_nth(3, Ins),
        Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
        case (Be =:= raw) of
            true -> true;
            false -> case (al_truthy(Framed) andalso is_number(Be)) of
                true -> Roff = al_wrap((al_wrap((Be + Off)) + 8)),
                case (not ((Roff band 7) =:= 0)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (Roff > -16) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case ((not al_truthy(RcFrame)) orelse al_truthy(xav_cd_k57_p(Cd))) of
                                    true ->
                                        (xav_rs_get(Rslots, Roff) =:= uninit);
                                    false -> nil
                                end
                        end
                end;
                false -> case is_number(Be) of
                    true -> true;
                    false -> case al_truthy(xav_tc_raw_load_p(xav_fpm_tc_prov(Fpm, Base), Off)) of
                        true -> true;
                        false -> xav_amir_hdr_has_p(Aux1, al_nth(1, Ins))
                    end
                end
            end
        end;
        AlCase_1 when AlCase_1 =:= 44; AlCase_1 =:= 187 -> ((not al_null(xav_fp_base_ea(al_nth(2, Ins), Rsp, Framed, Fpm))) orelse
            (not al_null(xav_fp_base_ea(al_nth(3, Ins), Rsp, Framed, Fpm))) orelse
            (not al_null(xav_fpm_tc_prov(Fpm, al_nth(2, Ins)))) orelse
            (not al_null(xav_fpm_tc_prov(Fpm, al_nth(3, Ins)))));
        AlCase_2 when AlCase_2 =:= 72; AlCase_2 =:= 73; AlCase_2 =:= 74 -> case (not al_null(xav_fp_base_ea(al_nth(1, Ins), Rsp, Framed, Fpm))) of
            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
            _ ->
                xav_tc_raw_load_p(xav_fpm_tc_prov(Fpm, al_nth(1, Ins)), al_nth(2, Ins))
        end;
        _ -> nil
    end.

%% Runtime helpers proven to always return a tagged 61-bit fixnum (low 3 bits == 0, never nil, pointer, or BigInt),
%% so AIR MIR sets `aux.fx` on `rax` after calling them (allowing `imul` by an odd immediate to stay tagged).
% -spec xav_rt_fx_ret_p(any()) -> boolean().
xav_rt_fx_ret_p(Tgt) ->
    case (not (is_list(Tgt) andalso (al_len(Tgt) >= 8) andalso al_truthy(string_eq_at(Tgt, 0, "rt_b_")))) of
        true -> nil;
        false ->
            case al_at(Tgt, 5) of
                99 -> (Tgt =:= "rt_b_char_code_at");
                102 -> ((Tgt =:= "rt_b_f64_vec_len") orelse
                    (Tgt =:= "rt_b_f32_vec_len") orelse
                    (Tgt =:= "rt_b_fx_add") orelse
                    (Tgt =:= "rt_b_fx_sub") orelse
                    (Tgt =:= "rt_b_fx_mul") orelse
                    (Tgt =:= "rt_b_fx_div") orelse
                    (Tgt =:= "rt_b_fx_mod") orelse
                    (Tgt =:= "rt_b_fxand") orelse
                    (Tgt =:= "rt_b_fxor") orelse
                    (Tgt =:= "rt_b_fxxor") orelse
                    (Tgt =:= "rt_b_fxshl") orelse
                    (Tgt =:= "rt_b_fxshr"));
                105 -> ((Tgt =:= "rt_b_i64_vec_len") orelse
                    (Tgt =:= "rt_b_i32_vec_len") orelse
                    (Tgt =:= "rt_b_i32_vec_ref"));
                108 -> ((Tgt =:= "rt_b_len") orelse (Tgt =:= "rt_b_length"));
                109 -> (Tgt =:= "rt_b_map_len");
                112 -> (Tgt =:= "rt_b_pvec_len");
                115 -> ((Tgt =:= "rt_b_string_length") orelse
                    (Tgt =:= "rt_b_slice_len") orelse
                    (Tgt =:= "rt_b_slice_ref"));
                117 -> ((Tgt =:= "rt_b_u8_vec_len") orelse (Tgt =:= "rt_b_u8_vec_ref"));
                118 -> (Tgt =:= "rt_b_vec_len");
                _ -> nil
            end
    end.

%% Destination register of an xav-amir-raw-load-p load: cmpxchg (74) leaves the old value in rax.
% -spec xav_amir_load_dst(list()) -> integer().
xav_amir_load_dst(Ins) ->
    case al_car(Ins) of
        74 -> 0;
        AlCase_1 when AlCase_1 =:= 72; AlCase_1 =:= 73 -> al_nth(3, Ins);
        _ -> al_nth(1, Ins)
    end.

%% Update value-kind, raw-slots & nfx for AIR MIR non-call instructions (handles R5 140..150 & l.tag add-ri on alloc-ptr!)
% -spec xav_amir_update_vkind(list(), any(), integer(), integer(), integer(), integer(), boolean(), boolean(), integer(), integer(), integer(), integer(), xai_rslots_map(), integer(), xai_str_set(), xai_fp_map(), integer()) -> any().
xav_amir_update_vkind(Ins, PrevIns, PrevVk, PrevAux, PrevNfx, Rsp, Framed, HasPushi, Nslots, Amask, Aux, Vk, Rslots, Nfx, CodeLbls, Fpm, Cd) ->
    Op = al_car(Ins),
    case Op of
        1 -> D = xav_i1(Ins),
        S = xav_i2(Ins),
        {values, xav_vk_set(Vk, D, xav_vk_get(Vk, S)), Rslots, xav_nfx_put(Nfx, D, xav_nfx_p(Nfx, S))};
        4 -> D_1 = xav_i1(Ins),
        Imm = xav_i2(Ins),
        IsNil = (Imm =:= 7),
        {values, xav_vk_set(
    Vk,
    D_1,
    case (al_truthy(IsNil) orelse (al_mod(Imm, 8) =:= 0)) of
        true -> 1;
        false -> 2
    end
), Rslots, xav_nfx_put(Nfx, D_1, IsNil)};
        140 -> D_2 = xav_i2(Ins),
        {values, xav_vk_set(Vk, D_2, 2), Rslots, xav_nfx_clr(Nfx, D_2)};
        AlCase_1 when AlCase_1 =:= 141; AlCase_1 =:= 143; AlCase_1 =:= 245 -> D_3 = xav_i1(Ins),
        {values, xav_vk_set(Vk, D_3, 2), Rslots, xav_nfx_clr(Nfx, D_3)};
        145 -> D_4 = xav_i2(Ins),
        {values, xav_vk_set(Vk, D_4, 2), Rslots, xav_nfx_clr(Nfx, D_4)};
        16 -> D_5 = xav_i1(Ins),
        Lbl = xav_i2(Ins),
        case al_truthy(xav_amir_rrip_val_lbl_p(Lbl, CodeLbls)) of
            true ->
                xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                );
            false -> {values, xav_vk_set(Vk, D_5, 2), Rslots, xav_nfx_clr(Nfx, D_5)}
        end;
        142 -> Base = xav_i1(Ins),
        Off = xav_i2(Ins),
        Imm_1 = xav_i3(Ins),
        Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
        case (al_truthy(Framed) andalso is_number(Be)) of
            true ->
                Roff = al_wrap((al_wrap((Be + Off)) + 8)),
                case (((Roff band 7) =:= 0) andalso (Roff =< -16)) of
                    true -> Nv = case (Imm_1 =:= 7) of
                        true -> case al_truthy(xav_cd_np60_p(Cd)) of
                            true -> 'nfx-nil';
                            false -> nfx
                        end;
                        false -> case (al_mod(Imm_1, 8) =:= 0) of
                            true -> fx;
                            false -> true
                        end
                    end,
                    {values, Vk, xav_rs_put(Rslots, Roff, Nv), Nfx};
                    false -> {values, Vk, xav_amir_taint_store_range(Roff, al_wrap((Roff + 8)), Rslots), Nfx}
                end;
            false -> {values, Vk, Rslots, Nfx}
        end;
        148 -> Dst = xav_i1(Ins),
        Base_1 = xav_i2(Ins),
        Idx = xav_i3(Ins),
        Scale = xav_i4(Ins),
        Disp = xav_i5(Ins),
        Bk = xav_vk_get(Vk, Base_1),
        Sh3 = ((Scale =:= 3) andalso (not al_truthy(xav_amir_adr_reg_p(Idx, Amask, Aux, Fpm, Cd)))),
        Ik = case al_truthy(Sh3) of
            true -> 1;
            false -> xav_vk_get(Vk, Idx)
        end,
        Infx = case al_truthy(Sh3) of
            true -> nil;
            false -> xav_nfx_p(Nfx, Idx)
        end,
        K = case ((Bk =:= 2) orelse
            (Ik =:= 2) orelse
            al_truthy(xav_nfx_p(Nfx, Base_1)) orelse
            al_truthy(Infx) orelse
            (not ((Disp band 7) =:= 0))) of
            true -> 2;
            false -> case ((Bk =:= 1) andalso (Ik =:= 1)) of
                true -> 1;
                false -> 3
            end
        end,
        {values, xav_vk_set(Vk, Dst, K), Rslots, xav_nfx_clr(Nfx, Dst)};
        150 -> {values, Vk, Rslots, Nfx};
        31 -> D_6 = xav_i1(Ins),
        Imm_2 = xav_i2(Ins),
        case ((not (Imm_2 =:= 0)) andalso
            (al_truthy(xav_amir_nfx_ptr_p(Nfx, Cd, D_6)) orelse
                al_truthy(xav_amir_adr_reg_p(D_6, Amask, Aux, Fpm, Cd)))) of
            true -> {values, xav_vk_set(Vk, D_6, 2), Rslots, xav_nfx_clr(Nfx, D_6)};
            false ->
                xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                )
        end;
        34 -> D_7 = xav_i1(Ins),
        Cnt = (xav_i2(Ins) band 63),
        case ((not (Cnt =:= 0)) andalso al_truthy(xav_amir_adr_reg_p(D_7, Amask, Aux, Fpm, Cd))) of
            true -> {values, xav_vk_set(Vk, D_7, 2), Rslots, xav_nfx_clr(Nfx, D_7)};
            false ->
                xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                )
        end;
        77 -> D_8 = xav_i1(Ins),
        S_1 = xav_i2(Ins),
        Imm_3 = xav_i3(Ins),
        case ((not (Imm_3 =:= 0)) andalso al_truthy(xav_amir_adr_reg_p(S_1, Amask, Aux, Fpm, Cd))) of
            true -> {values, xav_vk_set(Vk, D_8, 2), Rslots, xav_nfx_clr(Nfx, D_8)};
            false ->
                xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                )
        end;
        12 -> Dst_1 = xav_i1(Ins),
        Imm_4 = xav_i2(Ins),
        case ((Imm_4 =:= 8) andalso
            (not (PrevIns =:= nil orelse PrevIns =:= [])) andalso
            (al_car(PrevIns) =:= 35) andalso
            (xav_i1(PrevIns) =:= Dst_1) andalso
            (xav_i2(PrevIns) =:= 8) andalso
            al_truthy(xav_amir_hdr_has_p(PrevAux, Dst_1))) of
            true -> {values, xav_vk_set(Vk, Dst_1, 1), Rslots, xav_nfx_clr(Nfx, Dst_1)};
            false ->
                xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                )
        end;
        26 -> D_9 = xav_i1(Ins),
        S_2 = xav_i2(Ins),
        IsBad = case xav_amir_nfx_ptr_p(Nfx, Cd, D_9) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case xav_amir_nfx_ptr_p(Nfx, Cd, S_2) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case xav_amir_adr_reg_p(D_9, Amask, Aux, Fpm, Cd) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xav_amir_adr_reg_p(S_2, Amask, Aux, Fpm, Cd)
                        end
                end
        end,
        IsFxAnd = case (not al_truthy(IsBad)) of
            true ->
                case xav_amir_fx_has_p(Aux, D_9) of
                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                    _ ->
                        xav_amir_fx_has_p(Aux, S_2)
                end;
            false -> nil
        end,
        case al_truthy(IsBad) of
            true -> {values, xav_vk_set(Vk, D_9, 2), Rslots, xav_nfx_clr(Nfx, D_9)};
            false -> case al_truthy(IsFxAnd) of
                true -> {values, xav_vk_set(Vk, D_9, 1), Rslots, xav_nfx_clr(Nfx, D_9)};
                false -> xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                )
            end
        end;
        37 -> D_10 = xav_i1(Ins),
        S_3 = xav_i2(Ins),
        IsAdr = case xav_amir_adr_reg_p(D_10, Amask, Aux, Fpm, Cd) of
            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
            _ ->
                xav_amir_adr_reg_p(S_3, Amask, Aux, Fpm, Cd)
        end,
        IsFxProd = case (not al_truthy(IsAdr)) of
            true ->
                case xav_amir_fx_has_p(Aux, D_10) of
                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                    _ ->
                        case xav_amir_fx_has_p(Aux, S_3) of
                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                            _ ->
                                xav_amir_dec_prod_p(Aux, Vk, Nfx, D_10, S_3)
                        end
                end;
            false -> nil
        end,
        case al_truthy(IsAdr) of
            true -> {values, xav_vk_set(Vk, D_10, 2), Rslots, xav_nfx_clr(Nfx, D_10)};
            false -> case al_truthy(IsFxProd) of
                true -> {values, xav_vk_set(Vk, D_10, 1), Rslots, xav_nfx_clr(Nfx, D_10)};
                false -> xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                )
            end
        end;
        11 -> Dst_2 = xav_i1(Ins),
        Imm_5 = xav_i2(Ins),
        case ((not ((Amask band xav_bitm(Dst_2)) =:= 0)) andalso (Imm_5 >= 1) andalso (Imm_5 =< 6)) of
            true -> {values, xav_vk_set(Vk, Dst_2, 1), Rslots, xav_nfx_set(Nfx, Dst_2)};
            false ->
                xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                )
        end;
        14 -> Dst_3 = xav_i1(Ins),
        Base_2 = xav_i2(Ins),
        Disp_1 = xav_i3(Ins),
        case ((not ((Amask band xav_bitm(Base_2)) =:= 0)) andalso
            is_number(Disp_1) andalso
            (Disp_1 >= 1) andalso
            (Disp_1 =< 6)) of
            true -> {values, xav_vk_set(Vk, Dst_3, 1), Rslots, xav_nfx_set(Nfx, Dst_3)};
            false -> case ((Disp_1 =:= -8) andalso
                (not (PrevIns =:= nil orelse PrevIns =:= [])) andalso
                (al_car(PrevIns) =:= 35) andalso
                (xav_i1(PrevIns) =:= Base_2) andalso
                (xav_i2(PrevIns) =:= 8) andalso
                al_truthy(xav_amir_hdr_has_p(PrevAux, Base_2))) of
                true -> {values, xav_vk_set(Vk, Dst_3, 1), Rslots, xav_nfx_clr(Nfx, Dst_3)};
                false -> case ((Base_2 =:= 12) andalso ((Amask band 4096) =:= 0)) of
                    true -> xav_amir_vk_lea_borrowed_r12(Dst_3, Disp_1, PrevIns, Vk, Rslots, Nfx, CodeLbls);
                    false -> xav_update_vkind(
                        Ins,
                        PrevIns,
                        PrevVk,
                        PrevNfx,
                        Rsp,
                        Framed,
                        Nslots,
                        Vk,
                        Rslots,
                        nil,
                        Nfx,
                        CodeLbls,
                        Fpm
                    )
                end
            end
        end;
        2 -> Dst_4 = xav_i1(Ins),
        Base_3 = xav_i2(Ins),
        Off_1 = xav_i3(Ins),
        Be_1 = xav_fp_base_ea(Base_3, Rsp, Framed, Fpm),
        case (Be_1 =:= raw) of
            true -> {values, xav_vk_set(Vk, Dst_4, 2), Rslots, xav_nfx_clr(Nfx, Dst_4)};
            false -> case (al_truthy(Framed) andalso is_number(Be_1)) of
                true -> Roff_1 = al_wrap((al_wrap((Be_1 + Off_1)) + 8)),
                {values, xav_vk_set(
    Vk,
    Dst_4,
    xav_frame_load_kind(Roff_1, -16, Rslots, xav_amir_is_gc_slot_p(Framed, HasPushi, Nslots, Roff_1))
), Rslots, xav_nfx_put(
    Nfx,
    Dst_4,
    case ((Roff_1 band 7) =:= 0) of
        true ->
            begin
                Rt = xav_rs_get(Rslots, Roff_1),
                ((Rt =:= nfx) orelse (Rt =:= 'nfx-nil'))
            end;
        false -> nil
    end
)};
                false -> case is_number(Be_1) of
                    true -> {values, xav_vk_set(Vk, Dst_4, 2), Rslots, xav_nfx_clr(Nfx, Dst_4)};
                    false -> {values, xav_vk_set(Vk, Dst_4, 3), Rslots, xav_nfx_clr(Nfx, Dst_4)}
                end
            end
        end;
        3 -> B = xav_i1(Ins),
        case (al_truthy(xav_fpm_bare_p(Fpm)) andalso (not (B =:= 4)) andalso (not (B =:= 5))) of
            true -> {values, Vk, Rslots, Nfx};
            false -> xav_amir_vk_mov_mr(Ins, Rsp, Framed, Amask, Aux, Vk, Rslots, Nfx, Fpm, Cd)
        end;
        _ -> xav_amir_update_vkind_b(
            Ins,
            PrevIns,
            PrevVk,
            PrevAux,
            PrevNfx,
            Rsp,
            Framed,
            HasPushi,
            Nslots,
            Amask,
            Aux,
            Vk,
            Rslots,
            Nfx,
            CodeLbls,
            Fpm,
            Cd
        )
    end.

%% Continues xav-amir-update-vkind for partial, lock RMW and float/SIMD stores over AIR slots; others defer to xav-update-vkind.
% local
% -spec xav_amir_update_vkind_b(list(), any(), integer(), integer(), integer(), integer(), boolean(), boolean(), integer(), integer(), integer(), integer(), xai_rslots_map(), integer(), xai_str_set(), xai_fp_map(), integer()) -> any().
xav_amir_update_vkind_b(Ins, PrevIns, PrevVk, PrevAux, PrevNfx, Rsp, Framed, HasPushi, Nslots, Amask, Aux, Vk, Rslots, Nfx, CodeLbls, Fpm, Cd) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 39; AlCase_1 =:= 144; AlCase_1 =:= 136 -> xav_amir_vk_partial_mr(
            Ins,
            case Op of
                136 -> 4;
                144 -> 2;
                _ -> 1
            end,
            Rsp,
            Framed,
            Amask,
            Aux,
            Vk,
            Rslots,
            Nfx,
            Fpm,
            Cd
        );
        AlCase_2 when AlCase_2 =:= 72; AlCase_2 =:= 73; AlCase_2 =:= 74 -> Base = xav_i1(Ins),
        Off = xav_i2(Ins),
        Src = xav_i3(Ins),
        D = case (Op =:= 74) of
            true -> 0;
            false -> Src
        end,
        Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
        Fp = case al_truthy(Framed) of true -> is_number(Be); false -> nil end,
        Roff = case al_truthy(Fp) of
            true -> al_wrap((al_wrap((Be + Off)) + 8));
            false -> 0
        end,
        Lk = case (Be =:= raw) of
            true -> 2;
            false -> case al_truthy(Fp) of
                true -> xav_frame_load_kind(Roff, -16, Rslots, xav_amir_is_gc_slot_p(Framed, HasPushi, Nslots, Roff));
                false -> case is_number(Be) of
                    true -> 2;
                    false -> 3
                end
            end
        end,
        Dk = case (Op =:= 74) of
            true -> xav_vk_join1(Lk, xav_vk_get(Vk, 0));
            false -> Lk
        end,
        Ln = case al_truthy(Fp) of
            true ->
                case ((Roff band 7) =:= 0) of
                    true ->
                        begin
                            Rt = xav_rs_get(Rslots, Roff),
                            ((Rt =:= nfx) orelse (Rt =:= 'nfx-nil'))
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        Dnfx = case (Op =:= 74) of
            true -> case Ln of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xav_nfx_p(Nfx, 0) end;
            false -> Ln
        end,
        Nrslots = case al_truthy(Fp) of
            true -> xav_amir_rmw_rslots(Op, Roff, Src, Amask, Aux, Nfx, Rslots, Fpm, Cd);
            false -> Rslots
        end,
        {values, xav_vk_set(Vk, D, Dk), Nrslots, xav_nfx_put(Nfx, D, Dnfx)};
        AlCase_3 when AlCase_3 =:= 96; AlCase_3 =:= 98; AlCase_3 =:= 107; AlCase_3 =:= 115; AlCase_3 =:= 122; AlCase_3 =:= 128; AlCase_3 =:= 151 -> Base_1 = xav_i1(Ins),
        Off_1 = xav_i2(Ins),
        Width = case Op of
            115 -> 4;
            96 -> 8;
            AlCase_4 when AlCase_4 =:= 98; AlCase_4 =:= 151 -> 16;
            _ -> 32
        end,
        Be_1 = xav_fp_base_ea(Base_1, Rsp, Framed, Fpm),
        case (al_truthy(Framed) andalso is_number(Be_1)) of
            true ->
                Roff_1 = al_wrap((al_wrap((Be_1 + Off_1)) + 8)),
                case ((Op =:= 96) andalso ((Roff_1 band 7) =:= 0) andalso (Roff_1 =< -16)) of
                    true ->
                        {values, Vk, xav_rs_put(
    Rslots,
    Roff_1,
    case al_truthy(xav_cd_k57_p(Cd)) of
        true -> adr;
        false -> true
    end
), Nfx};
                    false ->
                        R1 = xav_amir_taint_store_range(Roff_1, al_wrap((Roff_1 + Width)), Rslots),
                        {values, Vk, case (not al_truthy(xav_cd_k57_p(Cd))) of
    true -> R1;
    false -> xav_amir_adr_store_range(xav_align_down_8(Roff_1), al_wrap((Roff_1 + Width)), R1)
end, Nfx}
                end;
            false -> {values, Vk, Rslots, Nfx}
        end;
        AlCase_5 when AlCase_5 =:= 63; AlCase_5 =:= 64 -> R = xav_i1(Ins),
        case (al_truthy(xav_amir_adr_reg_p(0, Amask, Aux, Fpm, Cd)) orelse
            al_truthy(xav_amir_adr_reg_p(R, Amask, Aux, Fpm, Cd))) of
            true -> {values, xav_vk_set(xav_vk_set(Vk, 0, 2), 2, 2), Rslots, xav_nfx_clr(xav_nfx_clr(Nfx, 0), 2)};
            false ->
                xav_update_vkind(
                    Ins,
                    PrevIns,
                    PrevVk,
                    PrevNfx,
                    Rsp,
                    Framed,
                    Nslots,
                    Vk,
                    Rslots,
                    nil,
                    Nfx,
                    CodeLbls,
                    Fpm
                )
        end;
        _ -> xav_update_vkind(
            Ins,
            PrevIns,
            PrevVk,
            PrevNfx,
            Rsp,
            Framed,
            Nslots,
            Vk,
            Rslots,
            nil,
            Nfx,
            CodeLbls,
            Fpm
        )
    end.

%% GPR whose value `ins` copies out of the general registers into memory, a push slot or an XMM register, or -1:
%% every GPR store (qword, dword, word and byte, rip-relative, gs:, indexed, xadd/xchg/cmpxchg), push, and the
%% GPR-to-XMM movq/cvtsi2sd (79/92). A frame address copied there would reload with no frame provenance.
% -spec xav_amir_escape_src(list()) -> integer().
xav_amir_escape_src(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 39; AlCase_1 =:= 41; AlCase_1 =:= 43; AlCase_1 =:= 45; AlCase_1 =:= 188; AlCase_1 =:= 190; AlCase_1 =:= 248; AlCase_1 =:= 72; AlCase_1 =:= 73; AlCase_1 =:= 74; AlCase_1 =:= 136; AlCase_1 =:= 144 -> xav_i3(Ins);
        AlCase_2 when AlCase_2 =:= 17; AlCase_2 =:= 71; AlCase_2 =:= 79; AlCase_2 =:= 92; AlCase_2 =:= 259 -> xav_i2(Ins);
        18 -> xav_i1(Ins);
        AlCase_3 when AlCase_3 =:= 243; AlCase_3 =:= 244 -> 0;
        _ -> -1
    end.

%% The only frame addresses a GPR may hand out: the canonical prologue `push rbp` (the caller's frame pointer, checked
%% by the push rules), rbp and rsp saved into the free catch record h.catch.enter fills (`[slot+8]` and `[slot+16]`
%% through an exact 'cslot base, see xav-fpm-tc-kind; never a copy, a lea result or another register), and the
%% multi-value marker `gs:[224]` set to the caller's post-return rsp (exactly entry_rsp + 8).
% -spec xav_amir_escape_allowed_p(list(), integer(), boolean(), xai_fp_map()) -> boolean().
xav_amir_escape_allowed_p(Ins, Rsp, Framed, Fpm) ->
    Op = al_car(Ins),
    case (Op =:= 18) of
        true -> (xav_i1(Ins) =:= 5);
        false -> case (Op =:= 3) of
            true -> ((xav_fpm_tc_kind(Fpm, xav_i1(Ins)) =:= cslot) andalso
                (((xav_i2(Ins) =:= 8) andalso (xav_i3(Ins) =:= 5)) orelse
                    ((xav_i2(Ins) =:= 16) andalso (xav_i3(Ins) =:= 4))));
            false -> case (Op =:= 71) of
                true -> ((xav_i1(Ins) =:= 224) andalso (xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm) =:= 8));
                false -> nil
            end
        end
    end.

%% Frame-escape check: "", or why `ins` copies a frame-derived GPR out of the register file outside
%% xav-amir-escape-allowed-p (its reload, pop or XMM round trip would carry no frame provenance).
% -spec xav_amir_escape_err(list(), integer(), boolean(), xai_fp_map()) -> string().
xav_amir_escape_err(Ins, Rsp, Framed, Fpm) ->
    Src = xav_amir_escape_src(Ins),
    case (Src < 0) of
        true -> "";
        false -> case al_null(xav_fp_base_ea(Src, Rsp, Framed, Fpm)) of
            true -> "";
            false -> case al_truthy(xav_amir_escape_allowed_p(Ins, Rsp, Framed, Fpm)) of
                true -> "";
                false -> case (al_car(Ins) =:= 18) of
                    true -> "frame-derived address escapes through push";
                    false -> case ((al_car(Ins) =:= 79) orelse (al_car(Ins) =:= 92) orelse (al_car(Ins) =:= 259)) of
                        true -> "frame-derived address escapes into an XMM register";
                        false -> "frame-derived address escapes through a memory store"
                    end
                end
            end
        end
    end.

%% TC escape check: "" or why `ins` copies a TC-derived GPR (any kind, offset or 'raw) out of the register file,
%% where a reload, pop or XMM round trip would carry no TC provenance. The only exits are the h.catch.enter prev link
%% (an exact 'ctop stored at `[cslot+0]`) and gs:[208] (xav-amir-implicit-mem-err admits only an exact 'cslot or
%% 'cprev there).
% -spec xav_amir_tc_escape_err(list(), xai_fp_map()) -> string().
xav_amir_tc_escape_err(Ins, Fpm) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> "";
        false ->
            Src = xav_amir_escape_src(Ins),
            Op = al_car(Ins),
            case (Src < 0) of
                true -> "";
                false -> case al_null(xav_fpm_tc_prov(Fpm, Src)) of
                    true -> "";
                    false -> case ((Op =:= 3) andalso
                        (xav_fpm_tc_kind(Fpm, xav_i1(Ins)) =:= cslot) andalso
                        (xav_i2(Ins) =:= 0) andalso
                        (xav_fpm_tc_kind(Fpm, Src) =:= ctop)) of
                        true -> "";
                        false -> case ((Op =:= 71) andalso (xav_i1(Ins) =:= 208)) of
                            true -> "";
                            false -> case (Op =:= 18) of
                                true -> "thread-context address escapes through push";
                                false -> case ((Op =:= 79) orelse (Op =:= 92) orelse (Op =:= 259)) of
                                    true -> "thread-context address escapes into an XMM register";
                                    false -> "thread-context address escapes through a memory store"
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when unprivileged MIR store `ins` (through a 'tcb base, or directly with `gs:` op 71/150) may write the
%% thread-context bytes `[off, off+w)`: mv-count and mv-marker gs:[216..232) (a write there forgets the multi-value
%% proofs, xav-amir-step-inst), mv-roots gs:[232..264), the sandbox fuel gs:[328] only as the direct qword `mov` the
%% fuel tick makes (whose value xav-amir-cfi-sink-err requires to be the current fuel minus a positive immediate, so
%% guest code can never reset or raise its budget), extra-args gs:[512..8704),
%% extra-argc gs:[200] only as an immediate qword count in 0..1024 (every collection scans gs:[512 .. 512 + 8*count) as
%% roots, so a larger count would make it scan the catch records, the arena stack and memory past the TC block), and,
%% as the direct qword stores of exactly r12 / r13 that `call.ext` makes, the FFI heap pointer and limit gs:[70016] /
%% gs:[70024]. Every other byte is runtime state no unprivileged code may write: the TC base, the GC heap words, the
%% sandbox mode, budgets and xa-try / rt_sb_longjmp unwind record gs:[320..512) (saved rbp, rsp, rip, rbx, r14, r15),
%% the capability mask, the stack limits, the actor hook and arena words, both catch-record stacks and the FFI frame
%% chain; gs:[208] has its own catch-record rules.
% -spec xav_tc_writable_p(list(), integer(), integer()) -> boolean().
xav_tc_writable_p(Ins, Off, W) ->
    Op = al_car(Ins),
    End = al_wrap((Off + W)),
    Imm = case (Op =:= 150) of
        true -> al_nth(2, Ins);
        false -> case (Op =:= 142) of
            true -> al_nth(3, Ins);
            false -> nil
        end
    end,
    (((Off >= 216) andalso (End =< 264)) orelse
        ((Op =:= 71) andalso (Off =:= 328)) orelse
        ((Off >= 512) andalso (End =< 8704)) orelse
        ((Off =:= 200) andalso
            (W =:= 8) andalso
            is_number(Imm) andalso
            (Imm >= 0) andalso
            (Imm =< 1024)) orelse
        ((Op =:= 71) andalso (Off =:= 70016) andalso (al_nth(2, Ins) =:= 12)) orelse
        ((Op =:= 71) andalso (Off =:= 70024) andalso (al_nth(2, Ins) =:= 13))).

%% True when the `w` thread-context bytes at `off` overlap extra-argc gs:[200], the GC root count of extra-args.
% local
% -spec xav_tc_argc_overlap_p(integer(), integer()) -> boolean().
xav_tc_argc_overlap_p(Off, W) ->
    ((Off < 208) andalso (al_wrap((Off + W)) > 200)).

%% Write check for a `w`-byte store at `[base+disp]` through a TC-derived base: "" or why it is refused. An unknown
%% base, offset or displacement fails closed, and so does any write into an active catch record ('ctop, 'cprev);
%% through 'tcb a write may not touch gs:[0], the catch chain gs:[208], either catch-record stack, bytes outside the
%% 128 KiB TC block or any other word outside xav-tc-writable-p; through 'cslot it must fill one field of the free
%% record as h.catch.enter does (xav-amir-cslot-write-err).
% -spec xav_amir_tc_write_err(list(), integer(), any(), integer(), xai_fp_map(), boolean()) -> string().
xav_amir_tc_write_err(Ins, Base, Disp, W, Fpm, HlblP) ->
    P = xav_fpm_tc_prov(Fpm, Base),
    case (P =:= nil orelse P =:= []) of
        true -> "";
        false -> case ((not (is_list(P) andalso P =/= [])) orelse
            (not is_number(al_cdr(P))) orelse
            (not (is_number(Disp) andalso (Disp >= -1000000000) andalso (Disp =< 1000000000)))) of
            true -> "store through thread-context address of unknown offset";
            false -> E = al_wrap((al_cdr(P) + Disp)),
            End = al_wrap((E + W)),
            case (al_car(P) =:= tcb) of
                true -> case ((E < 8) andalso (End > 0)) of
                    true -> "forbidden write to thread-context base gs:[0]";
                    false -> case ((E < 216) andalso (End > 208)) of
                        true -> "catch chain gs:[208] set to a value that is not a catch record";
                        false -> case al_truthy(xav_tc_catch_stack_overlap_p(E, W)) of
                            true -> "forbidden write into the catch-record stack through gs:[0]";
                            false -> case ((E < 0) orelse (End > 131072)) of
                                true -> "store through thread-context address outside the TC block";
                                false -> case al_truthy(xav_tc_writable_p(Ins, E, W)) of
                                    true -> "";
                                    false -> case al_truthy(xav_tc_argc_overlap_p(E, W)) of
                                        true -> "extra-argc gs:[200] set to anything but an immediate count in 0..1024";
                                        false -> ("forbidden write to private thread-context slot gs:[" ++ al_str(E) ++ "] through gs:[0]")
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (al_car(P) =:= cslot) of
                    true -> xav_amir_cslot_write_err(Ins, E, W, Fpm, HlblP);
                    false -> "forbidden write into an active catch record"
                end
            end
        end
    end.

%% Free catch-record write check at record offset `e` (`w` bytes) through 'cslot: only a qword `mov` filling one of the
%% four h.catch.enter fields with its value, the prev link (an exact 'ctop), rbp, rsp or the handler (`hlbl-p`: a local
%% code label materialized by lea-rip earlier in the block, which xav-amir-exec-blk gives a catch edge), so an unwind
%% can neither restore a forged rbp/rsp nor resume at an unverified address on this frame's stack; and only once the
%% free slot is proven inside the catch-record stack (fpm key 34 'cbound: the chain is empty, or the h.catch.enter
%% depth check passed, xav-amir-cbound-blk), so a record never lands on the TC words past the stack's end.
% -spec xav_amir_cslot_write_err(list(), integer(), integer(), xai_fp_map(), boolean()) -> string().
xav_amir_cslot_write_err(Ins, E, W, Fpm, HlblP) ->
    Src = case (al_car(Ins) =:= 3) of
        true -> al_nth(3, Ins);
        false -> -1
    end,
    case ((Src < 0) orelse (not (W =:= 8))) of
        true -> "malformed write into the free catch record";
        false -> case ((E =:= 0) andalso (not (xav_fpm_tc_kind(Fpm, Src) =:= ctop))) of
            true -> "catch record prev link is not the catch chain top";
            false -> case ((E =:= 8) andalso (not (Src =:= 5))) of
                true -> "catch record saved rbp is not rbp";
                false -> case ((E =:= 16) andalso (not (Src =:= 4))) of
                    true -> "catch record saved rsp is not rsp";
                    false -> case ((E =:= 24) andalso (not al_truthy(HlblP))) of
                        true -> "catch record handler is not a local code label";
                        false -> case (not ((E =:= 0) orelse (E =:= 8) orelse (E =:= 16) orelse (E =:= 24))) of
                            true -> "malformed write into the free catch record";
                            false -> case (not (al_map_get_or(Fpm, 34, nil) =:= cbound)) of
                                true -> "catch record slot not proven inside the catch-record stack (missing catch depth check)";
                                false -> ""
                            end
                        end
                    end
                end
            end
        end
    end.

%% Install check for gs:[208] := the free 'cslot: "" when all four h.catch.enter fields of this record were written
%% since gs:[208] last changed (fpm key 33, xav-amir-cslot-fill-step) and its saved rsp is the rsp at the lea-rip of
%% its handler; else why not, since an unwind would restore a stale rbp/rsp/handler or an rsp the handler was not
%% materialized for.
% -spec xav_amir_cslot_install_err(xai_fp_map()) -> string().
xav_amir_cslot_install_err(Fpm) ->
    Fs = al_map_get_or(Fpm, 33, nil),
    case (not ((is_list(Fs) andalso Fs =/= []) andalso (al_nth(0, Fs) =:= 15))) of
        true -> "catch record installed before its four h.catch.enter fields were written";
        false -> case (not (al_nth(1, Fs) =:= al_nth(2, Fs))) of
            true -> "catch record saved rsp differs from the rsp of its handler's catch edge";
            false -> ""
        end
    end.

%% Fill state of the free catch record after `ins` (fpm key 33, `(mask saved-rsp handler-rsp handler-label)`), from the
%% state `fpm` before it into `fpm1`: a `mov` through a 'cslot base (already checked by xav-amir-cslot-write-err)
%% records the h.catch.enter field it filled (bit 1 prev link, 2 rbp, 4 rsp, 8 handler), the rsp it saved, and for the
%% handler the rsp at its lea-rip and its local label (the 4th and 3rd elements of the synthetic lea-rip `prev-ins`,
%% xav-amir-lrip-prev), which xav-amir-cstack-step pushes on the catch stack at the install.
% -spec xav_amir_cslot_fill_step(list(), any(), integer(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_amir_cslot_fill_step(Ins, PrevIns, Rsp, Fpm, Fpm1) ->
    P = case (al_car(Ins) =:= 3) of
        true -> xav_fpm_tc_prov(Fpm, al_nth(1, Ins));
        false -> nil
    end,
    Disp = al_nth(2, Ins),
    case (not ((is_list(P) andalso P =/= []) andalso
        (al_car(P) =:= cslot) andalso
        is_number(al_cdr(P)) andalso
        is_number(Disp) andalso
        (Disp >= -1000000000) andalso
        (Disp =< 1000000000))) of
        true -> Fpm1;
        false ->
            E = al_wrap((al_cdr(P) + Disp)),
            Old = al_map_get_or(Fpm, 33, nil),
            Fs = case (is_list(Old) andalso Old =/= []) of
                true -> Old;
                false -> [0, nil, nil, nil]
            end,
            Mask = al_nth(0, Fs),
            case (E =:= 0) of
                true -> al_put(Fpm1, 33, [(Mask bor 1), al_nth(1, Fs), al_nth(2, Fs), al_nth(3, Fs)]);
                false -> case (E =:= 8) of
                    true -> al_put(Fpm1, 33, [(Mask bor 2), al_nth(1, Fs), al_nth(2, Fs), al_nth(3, Fs)]);
                    false -> case (E =:= 16) of
                        true -> al_put(Fpm1, 33, [(Mask bor 4), Rsp, al_nth(2, Fs), al_nth(3, Fs)]);
                        false -> case (E =:= 24) of
                            true -> al_put(Fpm1, 33, [
    (Mask bor 8),
    al_nth(1, Fs),
    case ((is_list(PrevIns) andalso PrevIns =/= []) andalso (xav_list_len(PrevIns) >= 4)) of
        true -> al_nth(3, PrevIns);
        false -> Rsp
    end,
    case (is_list(PrevIns) andalso PrevIns =/= []) of
        true -> al_nth(2, PrevIns);
        false -> nil
    end
]);
                            false -> Fpm1
                        end
                    end
                end
            end
    end.

%% Catch stack after `ins` (fpm key 35: the records this function installed and has not popped, innermost first, each
%% `(handler-label . saved-rsp)`), from the state `fpm` before it into `fpm1`: gs:[208] := the free 'cslot (its install
%% check passed) pushes the record, gs:[208] := 'cprev pops the innermost one (xav-amir-implicit-mem-err refuses a pop
%% of a record this function did not install). Every verified function returns or tail-jumps with an empty catch stack,
%% so a call leaves gs:[208] as it was and an unwind into a handler of this function comes only from its own throw
%% points (xav-amir-throw-edge).
% -spec xav_amir_cstack_step(list(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_amir_cstack_step(Ins, Fpm, Fpm1) ->
    case (not ((al_car(Ins) =:= 71) andalso (al_nth(1, Ins) =:= 208))) of
        true -> Fpm1;
        false ->
            Kind = xav_fpm_tc_kind(Fpm, al_nth(2, Ins)),
            Cs = al_map_get_or(Fpm, 35, nil),
            case (Kind =:= cslot) of
                true -> Fs = al_map_get_or(Fpm, 33, nil),
                al_put(Fpm1, 35, al_cons(al_cons(al_nth(3, Fs), al_nth(1, Fs)), Cs));
                false -> case ((Kind =:= cprev) andalso (is_list(Cs) andalso Cs =/= [])) of
                    true -> case al_pairp(al_cdr(Cs)) of
                        true -> al_put(Fpm1, 35, al_cdr(Cs));
                        false -> case maps:is_key(35, Fpm1) of
                            true -> maps:remove(35, Fpm1);
                            false -> Fpm1
                        end
                    end;
                    false -> Fpm1
                end
            end
    end.

%% True when mov-mr `ins` stores the register that `prev-ins` (the same-block lea-rip provenance, xav-amir-lrip-prev)
%% just loaded with the address of a non-entry local block label: the only handler a catch record may name (the entry
%% block is entered only by calls and tail transfers, so it gets no handler registration edge, xav-amir-exec-blk).
% -spec xav_amir_hlbl_p(list(), any(), xai_str_int_map()) -> boolean().
xav_amir_hlbl_p(Ins, PrevIns, L2b) ->
    case (al_car(Ins) =:= 3) of
        true ->
            case (is_list(PrevIns) andalso PrevIns =/= []) of
                true ->
                    case (al_car(PrevIns) =:= 15) of
                        true ->
                            case (al_nth(1, PrevIns) =:= al_nth(3, Ins)) of
                                true ->
                                    case (is_list(al_nth(2, PrevIns)) orelse is_number(al_nth(2, PrevIns))) of
                                        true ->
                                            begin
                                                K = xav_lbl_key(al_nth(2, PrevIns)),
                                                (maps:is_key(K, L2b) andalso (maps:get(K, L2b, nil) > 0))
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

%% Direct `gs:` store check (op 71/150) at an offset outside gs:[0..8) and the catch chain gs:[201..216), which
%% xav-amir-implicit-mem-err checks first: "" or why it is refused (either catch-record stack, bytes outside the TC
%% block, or any word outside xav-tc-writable-p).
% -spec xav_amir_gs_store_err(list()) -> string().
xav_amir_gs_store_err(Ins) ->
    Off = al_nth(1, Ins),
    case (not is_number(Off)) of
        true -> "direct gs: write at a non-constant offset";
        false -> case al_truthy(xav_tc_catch_stack_overlap_p(Off, 8)) of
            true -> "forbidden direct gs: write into the catch-record stack";
            false -> case ((Off < 0) orelse (al_wrap((Off + 8)) > 131072)) of
                true -> "direct gs: write outside the 128 KiB thread-context block";
                false -> case al_truthy(xav_tc_writable_p(Ins, Off, 8)) of
                    true -> "";
                    false -> case al_truthy(xav_tc_argc_overlap_p(Off, 8)) of
                        true -> "extra-argc gs:[200] set to anything but an immediate count in 0..1024";
                        false -> ("forbidden direct gs: write to private thread-context slot gs:[" ++ al_str(Off) ++ "]")
                    end
                end
            end
        end
    end.

%% Memory written behind the frame checks' back: a frame or thread-context address, or a local code label or jump-table
%% address (fpm key 36), handed to an instruction that copies or writes through it on its own (`rep movs` via rsi and
%% rdi; `syscall` via the pointer arguments rdi, rsi, rdx, r10, r8 and r9), an exact label address (fpm key 37) as a
%% `rep movs` pointer (the destination rdi or the source rsi) or a `syscall` argument (whose result the kernel may set
%% to it, unmarked), and direct `gs:` stores (op 71/150),
%% checked like stores through 'tcb: never the thread-context self-pointer `gs:[0]`, a catch chain `gs:[208]` written
%% unaligned or set to anything but a catch record ('cprev popping a record this function installed, or a 'cslot
%% record whose four fields are written and consistent, xav-amir-cslot-install-err; never 0, which would drop the
%% callers' records), which would turn the catch-record save of rbp/rsp into a store anywhere, and no other word
%% outside xav-tc-writable-p (xav-amir-gs-store-err). "", or why.
% -spec xav_amir_implicit_mem_err(list(), xai_fp_map()) -> string().
xav_amir_implicit_mem_err(Ins, Fpm) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 54; AlCase_1 =:= 55 -> case (not ((xav_fp_mask(Fpm) band 192) =:= 0)) of
            true -> "rep movs through a frame-derived rsi/rdi";
            false -> case al_truthy(xav_tc_any_p(Fpm, 192, 0)) of
                true -> "rep movs through a thread-context rsi/rdi";
                false -> case ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 36, 0) band 192) =:= 0))) of
                    true -> "rep movs through a local code label or jump-table rsi/rdi";
                    false -> case ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 37, 0) band 128) =:= 0))) of
                        true -> "rep movs writes through a rip-relative label address in rdi";
                        false -> case ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 37, 0) band 64) =:= 0))) of
                            true -> "rep movs reads through a rip-relative label address in rsi";
                            false -> ""
                        end
                    end
                end
            end
        end;
        AlCase_2 when AlCase_2 =:= 243; AlCase_2 =:= 244 -> case (not ((xav_fp_mask(Fpm) band 128) =:= 0)) of
            true -> "rep stos through a frame-derived rdi";
            false -> case al_truthy(xav_tc_any_p(Fpm, 128, 0)) of
                true -> "rep stos through a thread-context rdi";
                false -> case ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 36, 0) band 128) =:= 0))) of
                    true -> "rep stos through a local code label or jump-table rdi";
                    false -> case ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 37, 0) band 128) =:= 0))) of
                        true -> "rep stos writes through a rip-relative label address in rdi";
                        false -> ""
                    end
                end
            end
        end;
        53 -> case (not ((xav_fp_mask(Fpm) band 1988) =:= 0)) of
            true -> "frame-derived address passed to syscall";
            false -> case al_truthy(xav_tc_any_p(Fpm, 1988, 0)) of
                true -> "thread-context address passed to syscall";
                false -> case ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 36, 0) band 1988) =:= 0))) of
                    true -> "local code label passed to syscall";
                    false -> case ((al_len(Fpm) > 0) andalso (not ((al_map_get_or(Fpm, 37, 0) band 1988) =:= 0))) of
                        true -> "rip-relative label address passed to syscall";
                        false -> ""
                    end
                end
            end
        end;
        AlCase_3 when AlCase_3 =:= 71; AlCase_3 =:= 150 -> Off = xav_i1(Ins),
        case (is_number(Off) andalso (Off > -8) andalso (Off < 8)) of
            true -> "forbidden write to thread-context base gs:[0]";
            false -> case ((Op =:= 71) andalso
                is_number(Off) andalso
                (Off > 200) andalso
                (Off < 216) andalso
                ((not (Off =:= 208)) orelse
                    ((not (xav_fpm_tc_kind(Fpm, xav_i2(Ins)) =:= cslot)) andalso
                        (not (xav_fpm_tc_kind(Fpm, xav_i2(Ins)) =:= cprev))))) of
                true -> "catch chain gs:[208] set to a value that is not a catch record";
                false -> case ((Op =:= 150) andalso is_number(Off) andalso (Off > 200) andalso (Off < 216)) of
                    true -> "catch chain gs:[208] cleared or set to a value that is not a catch record";
                    false -> case ((Op =:= 71) andalso (Off =:= 208) andalso (xav_fpm_tc_kind(Fpm, xav_i2(Ins)) =:= cslot)) of
                        true -> xav_amir_cslot_install_err(Fpm);
                        false -> case ((Op =:= 71) andalso (Off =:= 208) andalso al_null(al_map_get_or(Fpm, 35, nil))) of
                            true -> "catch chain gs:[208] popped below the catch records this function installed";
                            false -> case (Off =:= 208) of
                                true -> "";
                                false -> xav_amir_gs_store_err(Ins)
                            end
                        end
                    end
                end
            end
        end;
        _ -> ""
    end.

%% Running-count frames: return the rbp-relative offset if `ins` computes an address inside an uncounted GC slot
%% `[-8*(meta-ngc+1) .. gc-lo)` in a non-rbp/rsp GPR via `lea` (14), `add` (11), `sub` (12), `mov` (1), or `cmovcc` (76).
% local
% -spec xav_amir_uncounted_gc_addr_off(list(), integer(), boolean(), xai_fp_map(), integer(), integer()) -> integer() | nil.
xav_amir_uncounted_gc_addr_off(Ins, Rsp, Framed, Fpm, MetaNgc, GcLo) ->
    Op = al_car(Ins),
    Fea = case Op of
        14 -> D = al_nth(1, Ins),
        case ((D =:= 4) orelse (D =:= 5)) of
            true -> nil;
            false ->
                Be = xav_fp_base_ea(al_nth(2, Ins), Rsp, Framed, Fpm),
                case is_number(Be) of
                    true -> xav_fpm_add_off(Be, al_nth(3, Ins));
                    false -> nil
                end
        end;
        11 -> D_1 = al_nth(1, Ins),
        case ((not (D_1 =:= 4)) andalso (not (D_1 =:= 5)) andalso maps:is_key(D_1, Fpm)) of
            true ->
                Be_1 = maps:get(D_1, Fpm, nil),
                case is_number(Be_1) of
                    true -> xav_fpm_add_off(Be_1, al_nth(2, Ins));
                    false -> nil
                end;
            false -> nil
        end;
        12 -> D_2 = al_nth(1, Ins),
        Imm = al_nth(2, Ins),
        case ((not (D_2 =:= 4)) andalso
            (not (D_2 =:= 5)) andalso
            maps:is_key(D_2, Fpm) andalso
            is_number(Imm) andalso
            (Imm >= -1000000000) andalso
            (Imm =< 1000000000)) of
            true ->
                Be_2 = maps:get(D_2, Fpm, nil),
                case is_number(Be_2) of
                    true -> xav_fpm_add_off(Be_2, al_wrap((0 - Imm)));
                    false -> nil
                end;
            false -> nil
        end;
        1 -> D_3 = al_nth(1, Ins),
        case ((D_3 =:= 4) orelse (D_3 =:= 5)) of
            true -> nil;
            false -> xav_fp_base_ea(al_nth(2, Ins), Rsp, Framed, Fpm)
        end;
        76 -> D_4 = al_nth(2, Ins),
        case ((D_4 =:= 4) orelse (D_4 =:= 5)) of
            true -> nil;
            false -> xav_fp_base_ea(al_nth(3, Ins), Rsp, Framed, Fpm)
        end;
        _ -> nil
    end,
    case is_number(Fea) of
        true ->
            Loff = al_wrap((Fea + 8)),
            case ((Loff >= al_wrap((-8 * al_wrap((MetaNgc + 1))))) andalso (Loff < GcLo)) of
                true -> Loff;
                false -> nil
            end;
        false -> nil
    end.

%% Running-count frames: return an error suffix (or `""`) if any GPR in `fpm` points into an uncounted GC slot
%% `[-8*(meta-ngc+1) .. gc-lo)` (address formed at a higher count and kept across a count-lowering store) or if a
%% SysV call-argument register (`rax/rcx/rdx/rsi/rdi/r8/r9`) holds a frame address of unknown offset (`'raw`) while
%% uncounted GC slots exist (`nslots < meta-ngc`), blocking ALU/`lea-sib` bypasses of the uncounted GC-slot check.
% local
% -spec xav_amir_fpm_uncounted_gc_err(xai_fp_map(), integer(), integer(), integer(), integer()) -> string().
xav_amir_fpm_uncounted_gc_err(Fpm, R, Nslots, MetaNgc, GcLo) ->
    case ((R >= 16) orelse al_truthy(xav_fpm_bare_p(Fpm))) of
        true -> "";
        false -> case maps:is_key(R, Fpm) of
            true -> V = maps:get(R, Fpm, nil),
            case is_number(V) of
                true -> Loff = al_wrap((V + 8)),
                case ((Loff >= al_wrap((-8 * al_wrap((MetaNgc + 1))))) andalso (Loff < GcLo)) of
                    true -> ("address of GC slot [rbp" ++ al_str(Loff) ++ "] escapes outside the counted window (nslots=" ++ al_str(Nslots) ++ ")");
                    false -> xav_amir_fpm_uncounted_gc_err(Fpm, al_wrap((R + 1)), Nslots, MetaNgc, GcLo)
                end;
                false -> case ((V =:= raw) andalso (Nslots < MetaNgc) andalso (not ((967 band xav_bit(R)) =:= 0))) of
                    true -> ("frame-derived address of unknown offset in " ++ xav_reg_name(R) ++ " escapes at GC call outside the counted window (nslots=" ++ al_str(Nslots) ++ ")");
                    false -> xav_amir_fpm_uncounted_gc_err(Fpm, al_wrap((R + 1)), Nslots, MetaNgc, GcLo)
                end
            end;
            false -> xav_amir_fpm_uncounted_gc_err(Fpm, al_wrap((R + 1)), Nslots, MetaNgc, GcLo)
        end
    end.

%% True when a `w`-byte store at `[base+disp]` goes through a 'tcb base into the multi-value words gs:[208..232)
%% (mv-count gs:[216], mv-marker gs:[224]), whose proofs (flags 4096/8192/16384) assume only a callee's return set
%% them, so the store must forget them like a direct `gs:` store does.
% -spec xav_amir_tcb_mv_write_p(xai_fp_map(), integer(), any(), integer()) -> boolean().
xav_amir_tcb_mv_write_p(Fpm, Base, Disp, W) ->
    P = xav_fpm_tc_prov(Fpm, Base),
    case (is_list(P) andalso P =/= []) of
        true ->
            case (al_car(P) =:= tcb) of
                true ->
                    case is_number(al_cdr(P)) of
                        true ->
                            case is_number(Disp) of
                                true ->
                                    case (Disp >= -1000000000) of
                                        true ->
                                            case (Disp =< 1000000000) of
                                                true ->
                                                    begin
                                                        E = al_wrap((al_cdr(P) + Disp)),
                                                        ((E < 232) andalso (al_wrap((E + W)) > 208))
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

%% Provenance state in which `ins` is stepped when it completes a pair whose result never depends on the old value of
%% its destination `d`: `setcc d` + `movzx d` (0 or 1), and `bsf`/`bsr d, s` + `cmove d, t` with `s` and `t` both
%% distinct from `d` (a zero source, the only case where bsf/bsr keep `d`, takes `t`). `d` then carries only what the
%% first instruction derived from `s` ('raw of each kind `s` has), so the destination read of xav-amir-rw-masks taints
%% only where the old value can survive; any other instruction is stepped in `fpm` itself.
% -spec xav_amir_pair_fpm(list(), any(), xai_fp_map()) -> xai_fp_map().
xav_amir_pair_fpm(Ins, PrevIns, Fpm) ->
    Op = al_car(Ins),
    case al_truthy(xav_amir_bsx_nz_p(Ins, Fpm)) of
        true -> D = al_nth(1, Ins),
        S = al_nth(2, Ins),
        F0 = xav_fpm_del_mask(Fpm, xav_bit(D)),
        F1 = case ((xav_fp_mask(Fpm) band xav_bit(S)) =:= 0) of
            true -> F0;
            false -> al_put(F0, D, raw)
        end,
        case maps:is_key(al_wrap((S + 16)), Fpm) of
            true -> al_put(F1, al_wrap((D + 16)), raw);
            false -> F1
        end;
        false -> case (not (is_list(PrevIns) andalso PrevIns =/= [])) of
            true -> Fpm;
            false -> case ((Op =:= 141) andalso (al_car(PrevIns) =:= 140) andalso (al_nth(2, PrevIns) =:= al_nth(1, Ins))) of
                true -> xav_fpm_del_mask(Fpm, xav_bit(al_nth(1, Ins)));
                false -> case al_truthy(xav_amir_bsx_cmove_p(Ins, PrevIns)) of
                    true -> D_1 = al_nth(2, Ins),
                    S_1 = al_nth(2, PrevIns),
                    F0_1 = xav_fpm_del_mask(Fpm, xav_bit(D_1)),
                    F1_1 = case ((xav_fp_mask(Fpm) band xav_bit(S_1)) =:= 0) of
                        true -> F0_1;
                        false -> al_put(F0_1, D_1, raw)
                    end,
                    case maps:is_key(al_wrap((S_1 + 16)), Fpm) of
                        true -> al_put(F1_1, al_wrap((D_1 + 16)), raw);
                        false -> F1_1
                    end;
                    false -> Fpm
                end
            end
        end
    end.

%% `fpm` at an unwind for every GPR of `mask` from `r` up (the caller-saved GPRs a runtime call on the unwind path may
%% write): such a register holds either its old value or a runtime one, so one that held a frame or TC pointer becomes
%% a pointer of that kind and unknown offset ('raw) rather than untracked (a handler must not receive an rbp copy or the
%% TC base laundered), and an untracked one stays untracked.
% -spec xav_fpm_call_clobber(xai_fp_map(), integer(), integer()) -> xai_fp_map().
xav_fpm_call_clobber(Fpm, Mask, R) ->
    case ((R >= 16) orelse al_truthy(xav_fpm_bare_p(Fpm))) of
        true -> Fpm;
        false -> case ((Mask band xav_bit(R)) =:= 0) of
            true -> xav_fpm_call_clobber(Fpm, Mask, al_wrap((R + 1)));
            false -> F1 = case maps:is_key(R, Fpm) of
                true -> al_put(Fpm, R, raw);
                false -> Fpm
            end,
            F2 = case maps:is_key(al_wrap((R + 16)), F1) of
                true -> al_put(F1, al_wrap((R + 16)), raw);
                false -> F1
            end,
            xav_fpm_call_clobber(F2, Mask, al_wrap((R + 1)))
        end
    end.

%% True when GPR `r` of state `st` may be handed to a catch handler as a catch-return value: no frame or TC provenance,
%% no local code label or exact label address (fpm keys 36, 37), no defense-in-depth R2-03 extra address mark (`cd.adr`,
%% where all current `cd.adr` producers also leave vk raw: the handler receives it in an unmarked rax, see
%% xav-amir-handler-st), no call-clobbered dead value (`cd.dead`), and a value the handler may root (tagged or any),
%% never a raw or uninitialized word (a forged word stays forged in the handler, xav-amir-handler-dlv-cfi).
% -spec xav_amir_deliver_ok_p(xai_amir_st(), integer()) -> boolean().
xav_amir_deliver_ok_p(St, R) ->
    Fpm = al_at(St, 10),
    Cd = al_at(St, 13),
    B = xav_bitm(R),
    K = xav_vk_get(al_at(St, 5), R),
    case (al_truthy(xav_fpm_bare_p(Fpm)) orelse
        ((not maps:is_key(R, Fpm)) andalso
            (not maps:is_key(al_wrap((R + 16)), Fpm)) andalso
            (((al_map_get_or(Fpm, 36, 0) bor al_map_get_or(Fpm, 37, 0)) band B) =:= 0))) of
        true ->
            ((((xav_cd_dead(Cd) bor xav_cd_adr(Cd)) band B) =:= 0) andalso ((K =:= 1) orelse (K =:= 3)));
        false -> nil
    end.

%% "" or why state `st` may not deliver a `k`-value h.catch-ret: the handler takes rdi (copied into rax) as a tagged
%% value with no provenance or code-label mark and, once its multi-value count check passes, rdx, rcx and r8 as the
%% 2nd..4th values (xav-amir-handler-st), so each delivered register must pass xav-amir-deliver-ok-p (rt_unwind_return
%% delivers rdi alone and clears the multi-value marker).
% -spec xav_amir_deliver_err(xai_amir_st(), integer()) -> string().
xav_amir_deliver_err(St, K) ->
    R = case (not al_truthy(xav_amir_deliver_ok_p(St, 7))) of
        true -> 7;
        false -> case ((K >= 2) andalso (not al_truthy(xav_amir_deliver_ok_p(St, 2)))) of
            true -> 2;
            false -> case ((K >= 3) andalso (not al_truthy(xav_amir_deliver_ok_p(St, 1)))) of
                true -> 1;
                false -> case ((K >= 4) andalso (not al_truthy(xav_amir_deliver_ok_p(St, 8)))) of
                    true -> 8;
                    false -> -1
                end
            end
        end
    end,
    case (R < 0) of
        true -> "";
        false -> case (not (((al_map_get_or(al_at(St, 10), 36, 0) bor al_map_get_or(al_at(St, 10), 37, 0)) band xav_bitm(R)) =:= 0)) of
            true -> ("catch-return value " ++ xav_reg_name(R) ++ " is a local code label or label address");
            false -> case (not ((xav_cd_dead(al_at(St, 13)) band xav_bitm(R)) =:= 0)) of
                true -> ("catch-return value " ++ xav_reg_name(R) ++ " is a call-clobbered dead register");
                false -> ("catch-return value " ++ xav_reg_name(R) ++ " is a frame or thread-context pointer or a raw word")
            end
        end
    end.

%% Clear the GPR bits of `mask` from the local-code-label and exact-label-address register masks (fpm keys 36 and 37),
%% removing a key when it becomes zero.
% local
% -spec xav_amir_llbl_clr(xai_fp_map(), integer()) -> xai_fp_map().
xav_amir_llbl_clr(Fpm, Mask) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> Fpm;
        false ->
            Keep = ((Mask bxor 65535) band 65535),
            M0 = al_map_get_or(Fpm, 36, 0),
            E0 = al_map_get_or(Fpm, 37, 0),
            M1 = (M0 band Keep),
            E1 = (E0 band Keep),
            F1 = case (M0 =:= M1) of
                true -> Fpm;
                false -> case (M1 =:= 0) of
                    true -> maps:remove(36, Fpm);
                    false -> al_put(Fpm, 36, M1)
                end
            end,
            case (E0 =:= E1) of
                true -> F1;
                false -> case (E1 =:= 0) of
                    true -> maps:remove(37, F1);
                    false -> al_put(F1, 37, E1)
                end
            end
    end.

%% True when GPR `r` holds a local code label or a pointer into a jump table or a local label (fpm key 36): such a
%% register may not reach an indirect transfer, be stored, or serve as a load or store address (xav-amir-llbl-step).
% local
% -spec xav_amir_llbl_reg_p(xai_fp_map(), any()) -> boolean().
xav_amir_llbl_reg_p(Fpm, R) ->
    ((al_len(Fpm) > 0) andalso
        is_number(R) andalso
        (R >= 0) andalso
        (R < 16) andalso
        (not ((al_map_get_or(Fpm, 36, 0) band xav_bitm(R)) =:= 0))).

%% True when GPR `r` may hold the exact address of a rip-relative label (fpm key 37): user code never reads or writes
%% through one (xav-amir-step-inst; AIR MIR reads a static object only through its tagged pointer), so no runtime
%% `.data`/`.bss` word, static object header or code byte is a user load or store target.
% local
% -spec xav_amir_elbl_reg_p(xai_fp_map(), any()) -> boolean().
xav_amir_elbl_reg_p(Fpm, R) ->
    ((al_len(Fpm) > 0) andalso
        is_number(R) andalso
        (R >= 0) andalso
        (R < 16) andalso
        (not ((al_map_get_or(Fpm, 37, 0) band xav_bitm(R)) =:= 0))).

%% True when the rip-relative label `lbl` names a non-entry local block label (`l2b[lbl] > 0`, e.g. a catch handler)
%% or a jump table (`xjtbl_*`, bare or behind an XAO object prefix such as `std_xjtbl_1` (xav-amir-user-ns-p), whose
%% words are local block labels of the function that dispatches through it, and the legacy `.Lctbl_*` case tables,
%% which AIR MIR never emits), so its address and every word read through it count as local code labels (fpm key 36).
% local
% -spec xav_amir_code_ref_p(any(), xai_str_int_map()) -> boolean().
xav_amir_code_ref_p(Lbl, L2b) ->
    case (not (is_list(Lbl) orelse is_number(Lbl))) of
        true -> nil;
        false -> case (is_list(Lbl) andalso
            (al_truthy(xav_amir_user_ns_p(Lbl, "xjtbl_")) orelse
                al_truthy(xav_str_contains_p(Lbl, ".Lctbl_")))) of
            true -> true;
            false -> K = xav_lbl_key(Lbl),
            (maps:is_key(K, L2b) andalso (maps:get(K, L2b, nil) > 0))
        end
    end.

%% Runtime trampolines that transfer control to a code address passed in a register (`rt_tail_guard`: r11, the target
%% it jumps or calls after the epilogue; `rt_clone_thread`, `rt_jit_invoke_tramp` and the PAL thread wrappers around
%% rt_clone_thread / pthread_create, `rt_pal_spawn_thread` and every `rt_pal_thread_spawn*` routine
%% (rt_pal_thread_spawn, rt_pal_thread_spawn_tc, rt_pal_thread_spawn_tc_opts, which rt_pal_thread_spawn_tc tail-calls,
%% and rt_pal_thread_spawn_tc_lib, each taking its entry first): rdi, the entry they run; `rt_alloc_clo`: rdi, the code
%% pointer of the closure it returns, which rt_call_clo jumps to and which reloads unmarked from the closure), or -1: a
%% direct call or jump to one is an indirect transfer through that register (xav-amir-step-inst), and none of them may
%% be materialized (xav-amir-forbid-lrip-p).
% local
% -spec xav_amir_tramp_target_reg(any()) -> integer().
xav_amir_tramp_target_reg(Lbl) ->
    case (not is_list(Lbl)) of
        true -> -1;
        false -> case (Lbl =:= "rt_tail_guard") of
            true -> 11;
            false -> case ((Lbl =:= "rt_clone_thread") orelse
                (Lbl =:= "rt_jit_invoke_tramp") orelse
                (Lbl =:= "rt_pal_spawn_thread") orelse
                al_truthy(xav_str_starts_with_p(Lbl, "rt_pal_thread_spawn")) orelse
                (Lbl =:= "rt_alloc_clo")) of
                true -> 7;
                false -> -1
            end
        end
    end.

%% True when the TC bytes `[off, off+w)` lie inside one word that never holds a code address, so a load of them may
%% leave fpm key 36 clear: the plain-data words (xav-tc-clean-p), the TC self pointer gs:[0], the catch chain
%% gs:[208], the multi-value marker gs:[224] (a stack address) and the stack limit gs:[504]. Every other word may: the
%% xa-try / sandbox unwind rip gs:[360] (rt_try_catch or rt_sb_catch), the actor catch hook gs:[63392]
%% (rt_w2p_actor_catch or rt_acr_actor_catch), the handlers of both catch-record stacks, and any word not audited.
% local
% -spec xav_tc_code_free_p(integer(), integer()) -> boolean().
xav_tc_code_free_p(Off, W) ->
    End = al_wrap((Off + W)),
    case xav_tc_clean_p(Off, W) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((Off >= 0) andalso (End =< 8)) orelse
                ((Off >= 208) andalso (End =< 216)) orelse
                ((Off >= 224) andalso (End =< 232)) orelse
                ((Off >= 504) andalso (End =< 512)))
    end.

%% True when loading `w` bytes at `[base+disp]` through TC provenance `p` may read a code address: any byte outside
%% `[0..24)` of a catch record (its handler word `[24..32)`, and the neighbouring records of the contiguous
%% catch-record stack, e.g. `[cslot-8]` is `[ctop+24]` and `[ctop-8]` the previous record's handler), any TC word
%% outside xav-tc-code-free-p through the TC base, and an unknown TC base, kind or offset.
% local
% -spec xav_tc_handler_load_p(any(), any(), integer()) -> boolean().
xav_tc_handler_load_p(P, Disp, W) ->
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> case ((not (is_list(P) andalso P =/= [])) orelse
            (not is_number(al_cdr(P))) orelse
            (not (is_number(Disp) andalso (Disp >= -1000000000) andalso (Disp =< 1000000000)))) of
            true -> true;
            false -> E = al_wrap((al_cdr(P) + Disp)),
            case (al_car(P) =:= tcb) of
                true -> (not al_truthy(xav_tc_code_free_p(E, W)));
                false -> ((E < 0) orelse (al_wrap((E + W)) > 24))
            end
        end
    end.

%% True when the direct `gs:` load `(70 d off)` may read a code address (fpm key 36): an offset that is not an i32
%% constant or a word outside xav-tc-code-free-p.
% local
% -spec xav_tc_gs_code_load_p(any()) -> boolean().
xav_tc_gs_code_load_p(Off) ->
    (not (is_number(Off) andalso
    (Off >= -2147483648) andalso
    (Off =< 2147483647) andalso
    al_truthy(xav_tc_code_free_p(Off, 8)))).

%% Advance the internal-local-label register mask (fpm key 36) across one non-call instruction: a rip-relative `lea` or
%% `mov` (15/16) of a non-entry local block label or a jump table (xav-amir-code-ref-p) or a `lea` of a static data
%% object (xav-amir-static-obj-lbl-p), a load that may read a code address from the thread context (a catch-record
%% handler or neighbouring record, xav-tc-handler-load-p, or a direct `gs:` word outside xav-tc-code-free-p), any GPR
%% load (plain, partial or indexed) whose base or index is itself marked (a word of a jump table, of a local label or
%% of an untagged static object), and arithmetic on an exact label address (fpm key 37, below) set bit `d`;
%% copies/ALU propagate any read bit into `wmask`, constants/clean loads/zeroing idioms clear `wmask`, and the
%% static-object tag right after a static object's `lea` (xav-static-data-tag-p via the synthetic lea-rip `prev-ins`)
%% makes an ordinary value. Key 37 marks a register that may hold the exact address of a rip-relative `lea` label that
%% is not itself marked (a function entry, or rt_b_apply / rt_b_funcall for rt_tail_guard): copies and `cmovcc` keep
%% it, and every other computation from it marks its result with key 36 instead, so `entry + offset` never reaches an
%% indirect transfer. No XMM register ever holds a marked word: xav-amir-step-inst rejects an XMM load of a handler
%% word or through a marked base, and xav-amir-llbl-escape-err a GPR-to-XMM move of a marked GPR.
% local
% -spec xav_amir_llbl_step(list(), any(), xai_fp_map(), xai_fp_map(), xai_str_int_map(), integer(), integer(), xai_str_set()) -> xai_fp_map().
xav_amir_llbl_step(Ins, PrevIns, Fpm, Fpm1, L2b, Rmask, Wmask, CodeLbls) ->
    Op = al_car(Ins),
    M0 = al_map_get_or(Fpm, 36, 0),
    M1 = case ((Op =:= 15) orelse (Op =:= 16)) of
        true -> B = xav_bit(al_nth(1, Ins)),
        case (al_truthy(xav_amir_code_ref_p(al_nth(2, Ins), L2b)) orelse
            ((Op =:= 15) andalso al_truthy(xav_amir_static_obj_lbl_p(al_nth(2, Ins), CodeLbls)))) of
            true -> (M0 bor B);
            false -> (M0 band ((B bxor 65535) band 65535))
        end;
        false -> case (Op =:= 70) of
            true -> B_1 = xav_bit(al_nth(1, Ins)),
            case al_truthy(xav_tc_gs_code_load_p(al_nth(2, Ins))) of
                true -> (M0 bor B_1);
                false -> (M0 band ((B_1 bxor 65535) band 65535))
            end;
            false -> case ((Op =:= 2) orelse (Op =:= 38) orelse (Op =:= 135) orelse (Op =:= 143) orelse (Op =:= 245)) of
                true -> B_2 = xav_bit(al_nth(1, Ins)),
                W = case Op of
                    38 -> 1;
                    AlCase_1 when AlCase_1 =:= 143; AlCase_1 =:= 245 -> 2;
                    135 -> 4;
                    _ -> 8
                end,
                case (al_truthy(xav_amir_llbl_reg_p(Fpm, al_nth(2, Ins))) orelse
                    al_truthy(xav_tc_handler_load_p(xav_fpm_tc_prov(Fpm, al_nth(2, Ins)), al_nth(3, Ins), W))) of
                    true -> (M0 bor B_2);
                    false -> (M0 band ((B_2 bxor 65535) band 65535))
                end;
                false -> case (Op =:= 261) of
                    true -> B_3 = xav_bit(al_nth(1, Ins)),
                    case (al_truthy(xav_amir_llbl_reg_p(Fpm, al_nth(2, Ins))) orelse
                        (not al_null(xav_fpm_tc_prov(Fpm, al_nth(2, Ins))))) of
                        true -> (M0 bor B_3);
                        false -> (M0 band ((B_3 bxor 65535) band 65535))
                    end;
                    false -> case ((Op =:= 40) orelse
                        (Op =:= 42) orelse
                        (Op =:= 44) orelse
                        (Op =:= 187) orelse
                        (Op =:= 120) orelse
                        (Op =:= 246) orelse
                        (Op =:= 247)) of
                        true -> B_4 = xav_bit(al_nth(1, Ins)),
                        case (al_truthy(xav_amir_llbl_reg_p(Fpm, al_nth(2, Ins))) orelse
                            al_truthy(xav_amir_llbl_reg_p(Fpm, al_nth(3, Ins))) orelse
                            (not al_null(xav_fpm_tc_prov(Fpm, al_nth(2, Ins)))) orelse
                            (not al_null(xav_fpm_tc_prov(Fpm, al_nth(3, Ins))))) of
                            true -> (M0 bor B_4);
                            false -> (M0 band ((B_4 bxor 65535) band 65535))
                        end;
                        false -> case (Op =:= 53) of
                            true -> ((M0 band ((2051 bxor 65535) band 65535)) bor 2);
                            false -> case ((M0 =:= 0) orelse (Wmask =:= 0)) of
                                true -> M0;
                                false -> case ((Op =:= 9) orelse (Op =:= 59)) of
                                    true -> M0;
                                    false -> case ((Op =:= 4) orelse
                                        (Op =:= 80) orelse
                                        (Op =:= 93) orelse
                                        (Op =:= 260) orelse
                                        (Op =:= 271) orelse
                                        (Op =:= 272) orelse
                                        al_truthy(xav_amir_setcc_zext_p(Ins, PrevIns)) orelse
                                        (((Op =:= 24) orelse (Op =:= 27) orelse (Op =:= 163)) andalso
                                            (al_nth(1, Ins) =:= al_nth(2, Ins)))) of
                                        true -> (M0 band ((Wmask bxor 65535) band 65535));
                                        false -> case (((Op =:= 11) andalso
                                                al_truthy(xav_amir_static_tag_p(PrevIns, al_nth(1, Ins), al_nth(2, Ins), CodeLbls))) orelse
                                            ((Op =:= 14) andalso
                                                al_truthy(xav_amir_static_tag_p(PrevIns, al_nth(2, Ins), al_nth(3, Ins), CodeLbls)))) of
                                            true -> (M0 band ((Wmask bxor 65535) band 65535));
                                            false -> case (Op =:= 1) of
                                                true -> B_5 = xav_bit(al_nth(1, Ins)),
                                                case ((M0 band xav_bit(al_nth(2, Ins))) =:= 0) of
                                                    true -> (M0 band ((B_5 bxor 65535) band 65535));
                                                    false -> (M0 bor B_5)
                                                end;
                                                false -> case al_truthy(xav_amir_bsx_nz_p(Ins, Fpm)) of
                                                    true -> B_6 = xav_bit(al_nth(1, Ins)),
                                                    S = al_nth(2, Ins),
                                                    case ((M0 band xav_bit(S)) =:= 0) of
                                                        true -> (M0 band ((B_6 bxor 65535) band 65535));
                                                        false -> (M0 bor B_6)
                                                    end;
                                                    false -> case al_truthy(xav_amir_bsx_cmove_p(Ins, PrevIns)) of
                                                        true -> B_7 = xav_bit(al_nth(2, Ins)),
                                                        S_1 = al_nth(2, PrevIns),
                                                        Treg = al_nth(3, Ins),
                                                        case ((M0 band (xav_bit(S_1) bor xav_bit(Treg))) =:= 0) of
                                                            true -> (M0 band ((B_7 bxor 65535) band 65535));
                                                            false -> (M0 bor B_7)
                                                        end;
                                                        false -> case (Op =:= 76) of
                                                            true -> D = al_nth(2, Ins),
                                                            S_2 = al_nth(3, Ins),
                                                            case ((not ((M0 band xav_bit(D)) =:= 0)) orelse (not ((M0 band xav_bit(S_2)) =:= 0))) of
                                                                true -> (M0 bor xav_bit(D));
                                                                false -> M0
                                                            end;
                                                            false -> case (not ((Rmask band M0) =:= 0)) of
                                                                true -> (M0 bor Wmask);
                                                                false -> (M0 band ((Wmask bxor 65535) band 65535))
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
    end,
    E0 = al_map_get_or(Fpm, 37, 0),
    {values, E1, Pm} = xav_amir_elbl_step(Ins, PrevIns, E0, Rmask, Wmask, L2b, CodeLbls, xav_amir_bsx_nz_p(Ins, Fpm)),
    M2 = (M1 bor Pm),
    E2 = (E1 band ((M2 bxor 65535) band 65535)),
    F1 = case (M2 =:= 0) of
        true ->
            case maps:is_key(36, Fpm1) of
                true -> maps:remove(36, Fpm1);
                false -> Fpm1
            end;
        false -> al_put(Fpm1, 36, M2)
    end,
    case (E2 =:= 0) of
        true ->
            case maps:is_key(37, F1) of
                true -> maps:remove(37, F1);
                false -> F1
            end;
        false -> al_put(F1, 37, E2)
    end.

%% True when `ins` is `movzx-rb r` (141) right after `setcc cc, r` (140) in the same block: r becomes the flag value
%% 0 or 1 whatever it held before, so no local code label or exact label address mark survives in it.
% -spec xav_amir_setcc_zext_p(list(), any()) -> boolean().
xav_amir_setcc_zext_p(Ins, PrevIns) ->
    ((al_car(Ins) =:= 141) andalso
        (is_list(PrevIns) andalso PrevIns =/= []) andalso
        (al_car(PrevIns) =:= 140) andalso
        (al_nth(2, PrevIns) =:= al_nth(1, Ins))).

%% True when `ins` is `cmove d, t` (76 "e") right after `bsf`/`bsr d, s` (78 / 139) `prev-ins` with `s` and `t` both
%% distinct from `d`: a zero source, the only case where bsf/bsr keep `d`, sets ZF and the cmove then takes `t`, so the
%% pair reads `s` and `t` and fully defines `d` (the clz/ctz lowering, any allocatable `d` including r10). `cmovne`,
%% `s == d` (bsf/bsr then read `d` as its source) and `t == d` all let the old `d` survive.
% -spec xav_amir_bsx_cmove_p(list(), any()) -> boolean().
xav_amir_bsx_cmove_p(Ins, PrevIns) ->
    ((al_car(Ins) =:= 76) andalso
        (al_nth(1, Ins) =:= "e") andalso
        (is_list(PrevIns) andalso PrevIns =/= []) andalso
        ((al_car(PrevIns) =:= 78) orelse (al_car(PrevIns) =:= 139)) andalso
        (al_nth(1, PrevIns) =:= al_nth(2, Ins)) andalso
        (not (al_nth(2, PrevIns) =:= al_nth(1, PrevIns))) andalso
        (not (al_nth(3, Ins) =:= al_nth(2, Ins)))).

%% True when `ins` reads GPRs only as memory addresses or leaves its written GPRs independent of their values (loads
%% of every width, xadd / xchg, which load their register from memory, pop, syscall): such a read of an exact label
%% address (fpm key 37) computes no code address in a register (a load or store through one is rejected outright,
%% xav-amir-step-inst, and a word stored or modified in memory is untracked, docs/internals.md). Never `rep movs`
%% (54/55), which leaves `rsi + n*rcx` and `rdi + n*rcx` in rsi and rdi (the
%% marked address itself with rcx = 0, touching no memory), so a marked rcx, rsi or rdi marks all three key 36, nor
%% `lock cmpxchg` (74), which keeps rax when the memory word equals it (xav-amir-elbl-step keeps rax's own mark).
% local
% -spec xav_amir_addr_read_op_p(integer()) -> boolean().
xav_amir_addr_read_op_p(Op) ->
    ((Op =:= 2) orelse
        (Op =:= 16) orelse
        (Op =:= 19) orelse
        (Op =:= 38) orelse
        (Op =:= 40) orelse
        (Op =:= 42) orelse
        (Op =:= 44) orelse
        (Op =:= 187) orelse
        (Op =:= 53) orelse
        (Op =:= 70) orelse
        (Op =:= 72) orelse
        (Op =:= 73) orelse
        (Op =:= 120) orelse
        (Op =:= 135) orelse
        (Op =:= 143) orelse
        (Op =:= 245) orelse
        (Op =:= 246) orelse
        (Op =:= 247) orelse
        (Op =:= 261)).

%% True when `prev-ins` (the synthetic same-block lea-rip of xav-amir-lrip-prev) shows register `r` still holding the
%% raw address of a static .rodata object that `tag` tags (xav-static-data-tag-p): the only arithmetic AIR code does on
%% a rip-relative label address, which turns the object's raw address (fpm key 36, xav-amir-static-obj-lbl-p) into a
%% value.
% local
% -spec xav_amir_static_tag_p(any(), integer(), any(), xai_str_set()) -> boolean().
xav_amir_static_tag_p(PrevIns, R, Tag, CodeLbls) ->
    case (is_list(PrevIns) andalso PrevIns =/= []) of
        true ->
            case (al_car(PrevIns) =:= 15) of
                true ->
                    case (al_nth(1, PrevIns) =:= R) of
                        true ->
                            case is_number(Tag) of
                                true ->
                                    case (Tag >= 1) of
                                        true ->
                                            case (Tag =< 7) of
                                                true ->
                                                    xav_static_data_tag_p(al_nth(2, PrevIns), Tag, CodeLbls);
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

%% Exact-label-address mask (fpm key 37) after `ins` from `e0`, with the GPRs whose result must be marked a local code
%% label (key 36) instead: (values e1 promoted). A rip-relative `lea` of a label that is neither a local code label nor
%% a static data object (both key 36, xav-amir-llbl-step) sets its register, `mov`, `cmovcc` and `lea r, [s+0]` copy
%% the bit, `lock cmpxchg` keeps rax's own bit (rax is unchanged when the memory word equals it, else that untracked
%% word), every write that does not compute from a marked register clears it, and every other computation from a marked
%% register (add/sub of any immediate, `lea` with a displacement, reg-reg ALU, partial moves, shifts, lea-sib,
%% `rep movs`, ...) promotes its written GPRs to key 36.
% local
% -spec xav_amir_elbl_step(list(), any(), integer(), integer(), integer(), xai_str_int_map(), xai_str_set(), boolean()) -> any().
xav_amir_elbl_step(Ins, PrevIns, E0, Rmask, Wmask, L2b, CodeLbls, NzBsxP) ->
    Op = al_car(Ins),
    Notw = ((Wmask bxor 65535) band 65535),
    case (Op =:= 15) of
        true -> B = xav_bit(al_nth(1, Ins)),
        case (al_truthy(xav_amir_code_ref_p(al_nth(2, Ins), L2b)) orelse
            al_truthy(xav_amir_static_obj_lbl_p(al_nth(2, Ins), CodeLbls))) of
            true -> {values, (E0 band ((B bxor 65535) band 65535)), 0};
            false -> {values, ((E0 band ((B bxor 65535) band 65535)) bor B), 0}
        end;
        false -> case (E0 =:= 0) of
            true -> {values, 0, 0};
            false -> case (Op =:= 74) of
                true -> {values, E0, 0};
                false -> case al_truthy(xav_amir_setcc_zext_p(Ins, PrevIns)) of
                    true -> {values, (E0 band Notw), 0};
                    false -> case (Op =:= 1) of
                        true -> B_1 = xav_bit(al_nth(1, Ins)),
                        E1 = (E0 band Notw),
                        {values, case ((E0 band xav_bit(al_nth(2, Ins))) =:= 0) of
    true -> E1;
    false -> (E1 bor B_1)
end, 0};
                        false -> case al_truthy(NzBsxP) of
                            true -> B_2 = xav_bit(al_nth(1, Ins)),
                            S = al_nth(2, Ins),
                            E1_1 = (E0 band Notw),
                            {values, E1_1, case ((E0 band xav_bit(S)) =:= 0) of
    true -> 0;
    false -> B_2
end};
                            false -> case al_truthy(xav_amir_bsx_cmove_p(Ins, PrevIns)) of
                                true -> B_3 = xav_bit(al_nth(2, Ins)),
                                S_1 = al_nth(2, PrevIns),
                                Treg = al_nth(3, Ins),
                                E1_2 = (E0 band Notw),
                                SE = (not ((E0 band xav_bit(S_1)) =:= 0)),
                                TE = (not ((E0 band xav_bit(Treg)) =:= 0)),
                                {values, case al_truthy(TE) of
    true -> (E1_2 bor B_3);
    false -> E1_2
end, case al_truthy(SE) of
    true -> B_3;
    false -> 0
end};
                                false -> case (Op =:= 76) of
                                    true -> B_4 = xav_bit(al_nth(2, Ins)),
                                    {values, case ((E0 band (B_4 bor xav_bit(al_nth(3, Ins)))) =:= 0) of
    true -> E0;
    false -> (E0 bor B_4)
end, 0};
                                    false -> case ((Op =:= 14) andalso (not ((E0 band xav_bit(al_nth(2, Ins))) =:= 0))) of
                                        true -> B_5 = xav_bit(al_nth(1, Ins)),
                                        E1_3 = (E0 band Notw),
                                        case (al_nth(3, Ins) =:= 0) of
                                            true -> {values, (E1_3 bor B_5), 0};
                                            false -> {values, E1_3, B_5}
                                        end;
                                        false -> case (((Op =:= 11) orelse (Op =:= 12)) andalso (not ((E0 band xav_bit(al_nth(1, Ins))) =:= 0))) of
                                            true -> case (al_nth(2, Ins) =:= 0) of
                                                true -> {values, E0, 0};
                                                false -> {values, (E0 band Notw), xav_bit(al_nth(1, Ins))}
                                            end;
                                            false -> case ((Wmask =:= 0) orelse ((Rmask band E0) =:= 0) orelse al_truthy(xav_amir_addr_read_op_p(Op))) of
                                                true -> {values, (E0 band Notw), 0};
                                                false -> {values, (E0 band Notw), Wmask}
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

%% Local-code-label escape check: "", or why `ins` copies a local code label (fpm key 36) out of the register file
%% outside the h.catch.enter handler slot `[cslot+24]`, preventing spill-and-reload indirect jumps to local labels.
% local
% -spec xav_amir_llbl_escape_err(list(), any(), xai_fp_map(), xai_str_int_map()) -> string().
xav_amir_llbl_escape_err(Ins, PrevIns, Fpm, L2b) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> "";
        false ->
            Src = xav_amir_escape_src(Ins),
            M0 = al_map_get_or(Fpm, 36, 0),
            case ((Src < 0) orelse ((M0 band xav_bitm(Src)) =:= 0)) of
                true -> "";
                false -> case ((al_car(Ins) =:= 3) andalso
                    (xav_fpm_tc_kind(Fpm, xav_i1(Ins)) =:= cslot) andalso
                    (xav_i2(Ins) =:= 24) andalso
                    al_truthy(xav_amir_hlbl_p(Ins, PrevIns, L2b))) of
                    true -> "";
                    false -> "local code label escapes register file outside h.catch.enter handler slot"
                end
            end
    end.

%% Exact-label-address escape check: "", or why `ins` copies an exact label address (fpm key 37) where the verifier
%% would lose its mark although it tracks the destination: an XMM register, a frame slot (push, or a store whose base
%% is rbp, rsp or a frame copy, `be` non-nil) or a thread-context word (a direct `gs:` store, or a store through a TC
%% pointer, `tcbp` non-nil: the multi-value words take any value and reload unmarked from the code-free
%% allowlist), from which a reload or round trip could take arithmetic unmarked (MED-1: `entry + offset`), or a global
%% (mov-ripr, whose only target, a profiling counter, mov-rrip reloads raw and unmarked). A store to other memory is
%% allowed (a closure's code pointer) and reloads untracked, like every word read through an untracked pointer
%% (docs/internals.md).
% local
% -spec xav_amir_elbl_escape_err(list(), any(), any(), xai_fp_map()) -> string().
xav_amir_elbl_escape_err(Ins, Be, Tcbp, Fpm) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> "";
        false ->
            Src = xav_amir_escape_src(Ins),
            Op = al_car(Ins),
            case ((Src < 0) orelse ((al_map_get_or(Fpm, 37, 0) band xav_bitm(Src)) =:= 0)) of
                true -> "";
                false -> case ((Op =:= 79) orelse (Op =:= 92) orelse (Op =:= 259)) of
                    true -> "rip-relative label address escapes into an XMM register";
                    false -> case ((Op =:= 18) orelse (not (Be =:= nil orelse Be =:= []))) of
                        true -> "rip-relative label address escapes into a frame slot";
                        false -> case ((Op =:= 71) orelse (not (Tcbp =:= nil orelse Tcbp =:= []))) of
                            true -> "rip-relative label address escapes into the thread context";
                            false -> case (Op =:= 17) of
                                true -> "rip-relative label address escapes into a global";
                                false -> ""
                            end
                        end
                    end
                end
            end
    end.

%% Entry state of the handler of the catch record `(label . rsp-h)` on top of this function's catch stack for an unwind
%% from throw state `s` (xav-amir-throw-edge): the frame as `s` holds it (slots, GC count, saved roots), rsp and rbp
%% restored from the record (rsp-h), the record popped (catch stack `rest`); rax the delivered value (tagged and
%% unmarked: both unwind paths copy rdi into rax, and every delivery site refuses an rdi with provenance or an fpm key
%% 36/37/56 mark, xav-amir-deliver-err), r9 and r10 the popped record and its prev link (TC pointers of unknown
%% offset), r11 the handler address (both unwind paths enter through `jmp r11`, so r11 is a local code label, fpm key
%% 36, and the handler can never call or jump back into itself in an unchecked state), rbx/r14/r15 what the thrower
%% left (raw, dirty, frame and TC pointers of unknown offset), the other caller-saved GPRs raw with the provenance `s`
%% gives them, rcx/rdx/rsi/r8 dead (state slot 13: the unwinder or a throwing callee may leave anything there; the
%% multi-value receiver's verified count check revives rdx/rcx/r8, xav-amir-make-edges-fx), and the multi-value
%% registers clean for that count check (rt_unwind_return clears the marker; a catch-ret tail checks every value it
%% delivers).
% -spec xav_amir_handler_st(xai_amir_st(), integer(), list()) -> xai_amir_st().
xav_amir_handler_st(S, RspH, Rest) ->
    Fc = xav_amir_llbl_clr(xav_fpm_catch_changed(al_at(S, 10)), 1537),
    F0 = al_put(Fc, 36, (al_map_get_or(Fc, 36, 0) bor 2048)),
    F1 = xav_fpm_tc_taint_mask(xav_fpm_del_mask(F0, 3585), 1536, 0),
    F2 = xav_fpm_tc_taint_mask(xav_fpm_taint_mask(F1, 49160, 0), 49160, 0),
    F3 = case (is_list(Rest) andalso Rest =/= []) of
        true -> al_put(F2, 35, Rest);
        false -> case maps:is_key(35, F2) of
            true -> maps:remove(35, F2);
            false -> F2
        end
    end,
    Scd = al_at(S, 13),
    Hcd0 = xav_cd_pack((326 bor (xav_cd_dead(Scd) band ((3585 bxor 65535) band 65535))), 0, Scd),
    Hcd = xav_cd_clr_ptr60(xav_cd_clr_adr(Hcd0, 1), 61439),
    xav_amir_st_cfi(
        xav_amir_mk_st(
            RspH,
            al_at(S, 1),
            xav_flag_set(xav_flag_set(xav_flag_clr(al_at(S, 2), 14848), 16384), 448),
            4096,
            0,
            xav_vk_set(xav_vk_clobber_mask_loop(al_at(S, 5), 53198, 0), 0, 1),
            al_at(S, 6),
            al_at(S, 7),
            xav_amir_pack_aux(0, 0, 0),
            (al_at(S, 9) band 4096),
            F3,
            #{},
            0,
            Hcd
        ),
        4294901758,
        0,
        al_at(S, 16)
    ).

%% Catch edge of throw point `ins` at index `idx`, stepped from `st` to `nst`: when this function's catch stack (fpm key
%% 35, xav-amir-cstack-step) is non-empty, every call (a callee may execute h.catch-ret) and every call, jump or
%% conditional jump to a trap label (rt_unwind_return unwinds; the others are fatal, counted all the same) may unwind
%% into the handler of the innermost record, which is entered in xav-amir-handler-st of the state after the call (or at
%% the trap), with each caller-saved GPR that held a frame or TC pointer before it tainted (the thrower may leave it as
%% it was, xav-fpm-call-clobber); the inline catch-ret tail passes its own state as `nst` with `tail-p`. The throw
%% point's rsp may not lie above the record's saved rsp, whose frame the call's return address, a callee's frame or
%% rt_unwind_return's saves would overwrite, nor may the record's saved rsp lie above the active GC root window
%% `-8*(nhi+2)` (running-count HI). Returns (values ok edges err).
% -spec xav_amir_throw_edge(list(), xai_amir_st(), xai_amir_st(), boolean(), xai_str_int_map(), string(), integer(), xai_edge_list()) -> any().
xav_amir_throw_edge(Ins, St, Nst, TailP, L2b, FnName, Idx, Edges) ->
    FpmSt = al_at(St, 10),
    case (al_len(FpmSt) =:= 0) of
        true -> {values, true, Edges, ""};
        false ->
            Cs = al_map_get_or(FpmSt, 35, nil),
            case (not (is_list(Cs) andalso Cs =/= [])) of
                true -> {values, true, Edges, ""};
                false ->
                    Op = al_car(Ins),
                    Tgt = case ((Op =:= 9) orelse (Op =:= 7) orelse (Op =:= 8)) of
                        true -> xav_i1(Ins);
                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> xav_i2(Ins);
                            false -> nil
                        end
                    end,
                    Trap = case (not (Tgt =:= nil orelse Tgt =:= [])) of true -> xav_trap_label_p(Tgt); false -> nil end,
                    S = case al_truthy(TailP) of
                        true -> Nst;
                        false -> case (Tgt =:= "rt_x64_wr_slow") of
                            true -> nil;
                            false -> case (al_truthy(Trap) orelse (Op =:= 9) orelse (Op =:= 59)) of
                                true -> xav_amir_st_cfi_of(
                                    xav_amir_mk_st(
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
                                        xav_fpm_call_clobber(FpmSt, 4039, 0),
                                        al_at(Nst, 11),
                                        al_at(Nst, 12),
                                        al_at(Nst, 13)
                                    ),
                                    Nst
                                );
                                false -> nil
                            end
                        end
                    end,
                    Top = al_car(Cs),
                    SNs = case (S =:= nil orelse S =:= []) of
                        true -> 0;
                        false -> al_at(S, 1)
                    end,
                    SFl = case (S =:= nil orelse S =:= []) of
                        true -> 0;
                        false -> al_at(S, 2)
                    end,
                    SNhi = case (xav_hi(SFl) > SNs) of
                        true -> xav_hi(SFl);
                        false -> SNs
                    end,
                    case (S =:= nil orelse S =:= []) of
                        true -> {values, true, Edges, ""};
                        false -> case (al_at(St, 0) > al_cdr(Top)) of
                            true -> {values, nil, Edges, (FnName ++ "@" ++ al_str(Idx) ++ ": unwind from rsp=" ++ al_str(al_at(St, 0)) ++ " above the saved rsp=" ++ al_str(al_cdr(Top)) ++ " of the catch record it targets")};
                            false -> case (al_truthy(xav_flag_pm(SFl, 1)) andalso
                                al_truthy(xav_flag_pm(SFl, 2)) andalso
                                (SNhi > 0) andalso
                                (al_cdr(Top) > al_wrap((-8 * al_wrap((SNhi + 2)))))) of
                                true -> {values, nil, Edges, (FnName ++ "@" ++ al_str(Idx) ++ ": unwind to saved rsp=" ++ al_str(al_cdr(Top)) ++ " above active GC root slots (nhi=" ++ al_str(SNhi) ++ ")")};
                                false -> case (maps:is_key(38, FpmSt) orelse (not (al_map_get_or(FpmSt, 39, 0) =:= 0))) of
                                    true -> {values, nil, Edges, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: unwind into catch handler while r12/r13 borrowed")};
                                    false -> case ((not al_truthy(xav_flag_pm(SFl, 1))) andalso (not al_null(al_at(St, 7)))) of
                                        true -> {values, nil, Edges, (FnName ++ "@" ++ al_str(Idx) ++ ": R3 violation: unwind with live compact callee-save slot")};
                                        false -> {values, true, al_cons(al_cons(maps:get(xav_lbl_key(al_car(Top)), L2b, nil), xav_amir_handler_dlv_cfi(
    xav_amir_handler_st(S, al_cdr(Top), al_cdr(Cs)),
    case al_truthy(TailP) of
        true -> Nst;
        false -> St
    end,
    TailP,
    ((not al_truthy(TailP)) andalso (Tgt =:= "rt_unwind_return"))
)), Edges), ""}
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Handler entry state `hst` (xav-amir-handler-st) for a delivery from throw state `s` of this function (the state
%% before the transfer: a `call rt_unwind_return` step already clobbers rdi's marks): rax takes the F/S marks of the
%% delivered rdi (an rt_unwind_return transfer `uw-p`, or the inline catch-ret tail `tail-p`, which
%% also delivers rdx, rcx and r8 with their own marks), so a forged word never comes back as a clean value.
% -spec xav_amir_handler_dlv_cfi(xai_amir_st(), xai_amir_st(), boolean(), boolean()) -> xai_amir_st().
xav_amir_handler_dlv_cfi(Hst, S, TailP, UwP) ->
    case (not (al_truthy(TailP) orelse al_truthy(UwP))) of
        true -> Hst;
        false ->
            As = al_at(S, 14),
            A1 = xav_cfa_put(al_at(Hst, 14), 0, xav_cfi_has_p(As, 0, 7), xav_cfi_has_p(As, 16, 7), nil),
            A2 = case al_truthy(TailP) of
                true ->
                    xav_cfa_put(
                        xav_cfa_put(
                            xav_cfa_put(A1, 2, xav_cfi_has_p(As, 0, 2), xav_cfi_has_p(As, 16, 2), nil),
                            1,
                            xav_cfi_has_p(As, 0, 1),
                            xav_cfi_has_p(As, 16, 1),
                            nil
                        ),
                        8,
                        xav_cfi_has_p(As, 0, 8),
                        xav_cfi_has_p(As, 16, 8),
                        nil
                    );
                false -> A1
            end,
            xav_amir_st_cfi(Hst, A2, al_at(Hst, 15), al_at(Hst, 16))
    end.

%% GC-root check of a store of `w` bytes into the thread context at offset `off` (direct gs: or through the exact TC
%% base) by `ins` in value-kind state `vk`: every collection scans mv-roots gs:[232..264) and extra-args
%% gs:[512 .. 512 + 8*gs:[200]) as roots, and multi-value receivers, catch handlers and callees load them as tagged
%% values, so a store overlapping gs:[232..264) or gs:[512..8704) must be an aligned qword of a value (a GPR of kind
%% tagged or any, an immediate fixnum or nil), never a raw or uninitialized word or a partial, XMM or atomic store.
%% "" or why.
% -spec xav_amir_root_word_store_err(list(), any(), integer(), integer()) -> string().
xav_amir_root_word_store_err(Ins, Off, W, Vk) ->
    Rgn = case (not is_number(Off)) of
        true -> "";
        false -> case ((Off < 264) andalso (al_wrap((Off + W)) > 232)) of
            true -> "mv-roots gs:[232..264)";
            false -> case ((Off < 8704) andalso (al_wrap((Off + W)) > 512)) of
                true -> "extra-args gs:[512..8704)";
                false -> ""
            end
        end
    end,
    case (Rgn =:= "") of
        true -> "";
        false -> case (not ((W =:= 8) andalso ((Off band 7) =:= 0))) of
            true -> ("partial or unaligned store into the GC-scanned " ++ Rgn);
            false -> Op = al_car(Ins),
            case ((Op =:= 71) orelse (Op =:= 3)) of
                true -> K = xav_vk_get(
                    Vk,
                    case (Op =:= 71) of
                        true -> al_nth(2, Ins);
                        false -> al_nth(3, Ins)
                    end
                ),
                case ((K =:= 1) orelse (K =:= 3)) of
                    true -> "";
                    false -> ("raw word stored into the GC-scanned " ++ Rgn)
                end;
                false -> case ((Op =:= 150) orelse (Op =:= 142)) of
                    true -> Imm = case (Op =:= 150) of
                        true -> al_nth(2, Ins);
                        false -> al_nth(3, Ins)
                    end,
                    case ((Imm =:= 7) orelse (al_mod(Imm, 8) =:= 0)) of
                        true -> "";
                        false -> ("raw immediate stored into the GC-scanned " ++ Rgn)
                    end;
                    false -> ("XMM or atomic store into the GC-scanned " ++ Rgn)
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

