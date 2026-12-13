% [Alien pure view (erlang) | 258 fns, 0 structs | 5 effectful]
-module(alien_mod).
-export([xa_be_wasm_tc_base/0, xa_be_wasm_shadow_lo/0, xa_be_wasm_shadow_hi/1, xa_be_wasm_outbuf/1, xa_be_wasm_outbuf_cap/1, xa_be_wasm_lasterr/1, xa_be_wasm_scratch/1, xa_be_wasm_data_base/1, xa_be_wasm_ffi_size/1, xa_be_wasm_max_pages/0, xa_be_wasm_g_hp/0, xa_be_wasm_g_hl/0, xa_be_wasm_g_fp/0, xa_be_wasm_g_ssp/0, xa_be_wasm_g_clo/0, xa_be_wasm_g_mvn/0, xa_be_wasm_g_mv/1, xa_be_wasm_g_memlim/0, xa_be_wasm_g_inited/0, xa_be_wasm_g_ffibrk/0, xa_be_wasm_g_ffiend/0, xa_be_wasm_g_gc_stress/0, xa_be_wasm_g_gc_stress_count/0, xa_be_wasm_g_act/0, xa_be_wasm_g_imp_rec/0, xa_be_wasm_g_lim/1, xa_be_wasm_g_tsb/0, xa_be_wasm_shadow_soft/0, xa_be_wasm_tc_arena_depth/0, xa_be_wasm_tc_ffi_top/0, xa_be_wasm_tc_cstr_top/0, xa_be_wasm_tc_arena_save/0, xa_be_wasm_host_rec_size/0, xa_be_wasm_msg_oob/0, xa_be_wasm_msg_stk/0, xa_be_wasm_clo_type/0, xa_be_wasm_void_type/0, xa_be_wasm_exit_tag/0, xa_be_wasm_nlx_tag/0, xa_be_wasm_align/2, xa_be_wasm_mput/3, xa_be_wasm_mg/2, xa_be_wasm_revcat/2, xa_be_wasm_acc_append/2, xa_be_wasm_vt/1, xa_be_wasm_tyname/1, xa_be_wasm_res_vts/1, xa_be_wasm_param_vts/2, xa_be_wasm_repeat/3, xa_be_wasm_addr64/3, xa_be_wasm_addr32/3, xa_be_wasm_resolve_body/4, xa_be_wasm_intrinsic_sigs/1, xa_be_wasm_rt_sys_routines/0, xa_be_wasm_rt_override_routines/0, xa_be_wasm_op_vars/2, xa_be_wasm_ops_vars/2, xa_be_wasm_op_brefs/2, xa_be_wasm_ops_brefs/2, xa_be_wasm_term_succs/1, xa_be_wasm_vty/2, xa_be_wasm_val_p/2, xa_be_wasm_rt_nogc_p/1, xa_be_wasm_safepoint_p/2, xa_be_wasm_gc_scan_fn/2, xa_be_wasm_gc_scan_blks/6, xa_be_wasm_gc_call/5, xa_be_wasm_gc_scan_insts/6, xa_be_wasm_gc_scan_term/4, xa_be_wasm_fn_name_set/2, xa_be_wasm_gc_summaries/4, xa_be_wasm_mg_list/2, xa_be_wasm_gc_add_callers/3, xa_be_wasm_gc_close/3, xa_be_wasm_gc_complement/3, xa_be_wasm_nogc_set/1, xa_be_wasm_post_uses/2, xa_be_wasm_filter_vals/3, xa_be_wasm_set_add_list/2, xa_be_wasm_set_del_list/2, xa_be_wasm_set_union/2, xa_be_wasm_dst_names/2, xa_be_wasm_param_names/2, xa_be_wasm_blk_genkill/2, xa_be_wasm_gen_add/3, xa_be_wasm_genkill_loop/6, xa_be_wasm_cfg_info/2, xa_be_wasm_bidx_loop/4, xa_be_wasm_blk_infos/6, xa_be_wasm_names_to_idx/3, xa_be_wasm_set_of/2, xa_be_wasm_live_out/3, xa_be_wasm_live_sweep/4, xa_be_wasm_live_fix/3, xa_be_wasm_across_blk/7, xa_be_wasm_across_all/8, xa_be_wasm_across_counts/4, xa_be_wasm_slot_mult/3, xa_be_wasm_slot_res_loop/6, xa_be_wasm_slot_res_map/4, xa_be_wasm_assign_slots/4, xa_be_wasm_kconst_word/1, xa_be_wasm_kconst_uses/4, xa_be_wasm_kconst_uses_insts/4, xa_be_wasm_kconst_count/2, xa_be_wasm_static_const_p/2, xa_be_wasm_kconst_map/4, xa_be_wasm_kconst_blks/7, xa_be_wasm_kconst_insts/7, xa_be_wasm_kconst_valtbl/2, xa_be_wasm_alloc_imm_p/1, xa_be_wasm_ssync_step/5, xa_be_wasm_ssync_insts/8, xa_be_wasm_ssync_inter/3, xa_be_wasm_ssync_meet/4, xa_be_wasm_ssync_in/4, xa_be_wasm_ssync_preds/4, xa_be_wasm_ssync_sweep/9, xa_be_wasm_ssync_fix/7, xa_be_wasm_ssync_record/9, xa_be_wasm_ssync_skip/6, xa_be_wasm_rt_helper_routines/0, xa_be_wasm_fidx/2, xa_be_wasm_ld64_specs/0, xa_be_wasm_compact_specs/0, xa_be_wasm_stub_specs/0, xa_be_wasm_buf_append/8, xa_be_wasm_lasterr_append/5, xa_be_wasm_load_clo_index/4, xa_be_wasm_call_vector_body/1, xa_be_wasm_wasi_fd_io/4, xa_be_wasm_sync_memlim/1, xa_be_wasm_sync_lims/2, xa_be_wasm_stub_body/2, xa_be_wasm_chk_body/2, xa_be_wasm_ld64_k_body/2, xa_be_wasm_st64_k_body/2, xa_be_wasm_pro_body/3, xa_be_wasm_pro0_body/2, xa_be_wasm_compact_stub_body/2, xa_be_wasm_fatal_stub_body/3, xa_be_wasm_unwind_arena_to/3, xa_be_wasm_unwind_ffi_to/3, xa_be_wasm_set_cstr_top/3, xa_be_wasm_restore_state_body/1, xa_be_wasm_restore_imp_rec/2, xa_be_wasm_host_return_body/1, xa_be_wasm_poison_busy_handles/2, xa_be_wasm_reset_state_body/1, xa_be_wasm_thunk_var/4, xa_be_wasm_thunk_body/2, xa_be_wasm_thunk_args/3, xa_be_wasm_thunk_ret/2, xa_be_wasm_rt_ffi_routines/0, xa_be_wasm_gen_fx/2, xa_be_wasm_gen_locals/0, xa_be_wasm_slot_get/3, xa_be_wasm_slot_put/4, xa_be_wasm_q_intern/2, xa_be_wasm_q_intern_list/2, xa_be_wasm_q_intern_all/2, xa_be_wasm_q_pairs/3, xa_be_wasm_q_vector/3, xa_be_wasm_q_atom/2, xa_be_wasm_q_work/4, xa_be_wasm_qbuild/5, xa_be_wasm_init_quotes/4, xa_be_wasm_gen_rt_init/1, xa_be_wasm_init_call_prog/2, xa_be_wasm_init_try/2, xa_be_wasm_init_catch/2, xa_be_wasm_enter/2, xa_be_wasm_leave/1, xa_be_wasm_restore_state/3, xa_be_wasm_state_locals/0, xa_be_wasm_gen_main/2, xa_be_wasm_ffi_in/3, xa_be_wasm_ffi_out/3, xa_be_wasm_ffi_err_val/3, xa_be_wasm_ffi_zero/2, xa_be_wasm_push_slots/4, xa_be_wasm_gen_export/2, xa_be_wasm_o/2, xa_be_wasm_helper_guard/5, xa_be_wasm_exit_throw/2, xa_be_wasm_gen_helpers/2, xa_be_wasm_data_pass1/3, xa_be_wasm_data_pass2/5, xa_be_wasm_segments/2, xa_be_wasm_segments_loop/7, xa_be_wasm_drop_n/2, xa_be_wasm_own_data/0, xa_be_wasm_data_lbls/2, xa_be_wasm_reg_air/4, xa_be_wasm_ptypes/2, xa_be_wasm_reg_named/3, xa_be_wasm_lbl_map/3, xa_be_wasm_rt_lbl_map/3, xa_be_wasm_ext_imports/4, xa_be_wasm_type_idx/3, xa_be_wasm_name_by_new/4, xa_be_wasm_names_in_order/4, xa_be_wasm_keep_names/4, xa_be_wasm_debug_name/1, xa_be_wasm_remap_exports/3, xa_be_wasm_remap_idxs/3, xa_be_wasm_export_fidxs/2, xa_be_wasm_thunk_recs/3, xa_be_wasm_stub_recs/3, xa_be_wasm_exports_for/3, xa_be_wasm_rec_names/2, xa_be_wasm_entry_name/1, xa_be_wasm_gen_specs/2, xa_be_wasm_exp_specs/2, xa_be_wasm_gen_exports/3, xa_be_wasm_used_fnclos/4, xa_be_wasm_collect_data_refs/2, xa_be_wasm_used_strs/4, xa_be_wasm_data_ref_fix/4, xa_be_wasm_user_data_for/2, xa_be_wasm_user_data/1, xa_be_wasm_rt_data/1, xa_be_wasm_wasi_imports/1, xa_be_wasm_compile_mod_opts_v/13, xa_be_wasm_compile_mod_opts/12, xa_be_wasm_compile_mod/11, xa_be_wasm_import_types/3, xa_be_wasm_import_names/2, xa_be_wasm_iota_from/3, xa_be_wasm_cfg_fixture/0, xa_be_wasm_opt_fixture_fn/4, xa_be_wasm_opt_fixture_bytes/0, xa_be_wasm_opt_selftest_cli/0, xa_be_wasm_simd_fx_tys/0, xa_be_wasm_simd_fx_nm/3, xa_be_wasm_simd_fx_sstore/6, xa_be_wasm_simd_fx_bins/5, xa_be_wasm_simd_fx_group/3, xa_be_wasm_simd_fx_reds/6, xa_be_wasm_simd_fx_misc/3, xa_be_wasm_simd_fx_widen/4, xa_be_wasm_simd_fx_groups/3, xa_be_wasm_simd_copy_cases/0, xa_be_wasm_simd_copy_fns/2, xa_be_wasm_simd_fx_mul8/0, xa_be_wasm_simd_fixture/0, xa_be_wasm_simd_fn/4, xa_be_wasm_simd_copy_encode/6, xa_be_wasm_simd_fixture_bytes/0, xa_be_wasm_simd_selftest_cli/0, xa_be_wasm_g64/1, xa_be_wasm_g32/1, xa_be_wasm_globals/4]).

%% Thread-context base address (TC slots of docs/AIR.md Appendix B, 128 KiB).
xa_be_wasm_tc_base() ->
    4096.

%% Lowest address of the shadow root stack (1 MiB, 192 KiB under --wasm-compact; grows down from xa-be-wasm-shadow-hi).
xa_be_wasm_shadow_lo() ->
    135168.

%% One-past-highest shadow stack address (initial $ssp): --wasm-stack-size <KiB> when set, else 192 KiB compact / 1 MiB default.
xa_be_wasm_shadow_hi(Mc) ->
    Sk = xa_be_wasm_o(Mc, "stack-kib"),
    case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
        true -> 36864;
        false -> case is_number(Sk) of
            true -> al_wrap((xa_be_wasm_shadow_lo() + al_wrap((Sk * 1024))));
            false -> case al_truthy(xa_be_wasm_o(Mc, "compact")) of
                true -> 331776;
                false -> 1183744
            end
        end
    end.

%% Output capture buffer used by wasm32-unknown-unknown writes, right above the shadow stack.
xa_be_wasm_outbuf(Mc) ->
    xa_be_wasm_shadow_hi(Mc).

%% Output capture buffer capacity in bytes (1 MiB, 4 KiB under --wasm-compact).
xa_be_wasm_outbuf_cap(Mc) ->
    case al_truthy(xa_be_wasm_o(Mc, "compact")) of
        true -> 4096;
        false -> 1048576
    end.

%% NUL-terminated last-error buffer returned by `alien_last_error` (4 KiB, right after the output buffer).
xa_be_wasm_lasterr(Mc) ->
    (xa_be_wasm_outbuf(Mc) + xa_be_wasm_outbuf_cap(Mc)).

%% Scratch cells for capture length, exit code, WASI ciovec, errno scratch and the clock result.
xa_be_wasm_scratch(Mc) ->
    (xa_be_wasm_lasterr(Mc) + 4096).

%% Base address of the static data image (runtime + user data).
xa_be_wasm_data_base(Mc) ->
    (xa_be_wasm_scratch(Mc) + 4096).

%% Initial extent of the non-moving host FFI exchange arena after static data (4 MiB, 64 KiB under --wasm-compact).
xa_be_wasm_ffi_size(Mc) ->
    case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
        true -> 0;
        false -> case al_truthy(xa_be_wasm_o(Mc, "compact")) of
            true -> 65536;
            false -> 4194304
        end
    end.

%% Default maximum linear memory pages (256 MiB; override via --wasm-max-pages up to 65536 = 4 GiB).
xa_be_wasm_max_pages() ->
    4096.

%% Global index of the heap pointer ($hp).
xa_be_wasm_g_hp() ->
    0.

%% Global index of the heap limit ($hl).
xa_be_wasm_g_hl() ->
    1.

%% Global index of the current shadow frame pointer ($fp, 0 = none).
xa_be_wasm_g_fp() ->
    2.

%% Global index of the shadow stack pointer ($ssp, lowest used byte).
xa_be_wasm_g_ssp() ->
    3.

%% Global index of the current closure ($clo, read by l.clo.self).
xa_be_wasm_g_clo() ->
    4.

%% Global index of the dynamic result count ($mvn, i32).
xa_be_wasm_g_mvn() ->
    5.

%% Global index of extra result register k (1..7).
xa_be_wasm_g_mv(K) ->
    al_wrap((5 + K)).

%% Global index of the memory limit minus the 4 KiB guard ($memlim4k, i64).
xa_be_wasm_g_memlim() ->
    13.

%% Global index of the runtime-initialized flag ($inited, i32).
xa_be_wasm_g_inited() ->
    14.

%% Global index of the FFI arena bump pointer ($ffibrk, i64).
xa_be_wasm_g_ffibrk() ->
    15.

%% Global index of the FFI arena end ($ffiend, i64).
xa_be_wasm_g_ffiend() ->
    16.

%% Global index of the allocation stress flag (i32, off by default).
xa_be_wasm_g_gc_stress() ->
    17.

%% Global index of the number of collections requested by the stress flag.
xa_be_wasm_g_gc_stress_count() ->
    18.

%% Global index of the in-wasm flag ($act, i32): set while an export-c wrapper or the entry point runs wasm code and
%% cleared around host import calls, so a host entry that still finds it set knows an uncatchable trap killed the
%% previous activation.
xa_be_wasm_g_act() ->
    19.

%% Global index of the innermost suspended host import record ($imp_rec, i64 shadow-stack address, 0 = none).
xa_be_wasm_g_imp_rec() ->
    20.

%% Per-width limit globals ($memlim4k - nb for nb = 1, 2, 4, 8, 16) of the inline bounds check, or nil for other widths.
xa_be_wasm_g_lim(Nb) ->
    case (Nb =:= 1) of
        true -> 21;
        false -> case (Nb =:= 2) of
            true -> 22;
            false -> case (Nb =:= 4) of
                true -> 23;
                false -> case (Nb =:= 8) of
                    true -> 24;
                    false -> case (Nb =:= 16) of
                        true -> 25;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Global index of the cached current shadow-frame root-slot base ($tsb, i32 linear address, mirrors $fp - 8*(N+1)).
xa_be_wasm_g_tsb() ->
    26.

%% Lowest shadow-stack address ordinary functions may allocate down to; the 64 KiB red zone below it is reserved for
%% noguard runtime routines (the fatal-error path) so reporting an overflow never needs more stack.
xa_be_wasm_shadow_soft() ->
    al_wrap((xa_be_wasm_shadow_lo() + 65536)).

%% Absolute address of the with-arena depth TC slot (TC[65496]).
xa_be_wasm_tc_arena_depth() ->
    al_wrap((xa_be_wasm_tc_base() + 65496)).

%% Absolute address of the FFI cleanup list head TC slot (TC[70064], ffi-cleanup-top).
xa_be_wasm_tc_ffi_top() ->
    al_wrap((xa_be_wasm_tc_base() + 70064)).

%% Absolute address of the c-str scratch arena top offset (TC[70080]).
xa_be_wasm_tc_cstr_top() ->
    al_wrap((xa_be_wasm_tc_base() + 70080)).

%% Absolute address of the saved with-arena snapshot stack head (TC[70088], wasm32 fresh-arena tasks).
xa_be_wasm_tc_arena_save() ->
    al_wrap((xa_be_wasm_tc_base() + 70088)).

%% Bytes of a host import record on the shadow stack: {prev record, $fp, arena depth, FFI cleanup head, c-str scratch
%% top, $act} at offsets 0..40.
xa_be_wasm_host_rec_size() ->
    48.

%% Static message reported by rt_wasm_oob_trap (formatted like rt_fatal_str output).
xa_be_wasm_msg_oob() ->
    "LispError: Memory access out of bounds\n".

%% Static message reported by rt_wasm_stack_trap when the shadow stack floor is reached.
xa_be_wasm_msg_stk() ->
    "LispError: Stack overflow\n".

%% Type index of the uniform closure signature (env i64, argv i32, argc i32) -> i64.
xa_be_wasm_clo_type() ->
    0.

%% Type index of the empty () -> () signature (exception tags).
xa_be_wasm_void_type() ->
    1.

%% Exception tag index used to unwind the wasm stack on process exit (unknown-unknown and lib modes).
xa_be_wasm_exit_tag() ->
    0.

%% Exception tag index used by catch-return / xa-try non-local exits.
xa_be_wasm_nlx_tag() ->
    1.

%% Round up to a multiple of a power-of-two alignment.
xa_be_wasm_align(N, A) ->
    (al_div((N + (A - 1)), A) * A).

%% Thread-last friendly map update (`(->> m (xa-be-wasm-mput k v))` == `(put m k v)`).
xa_be_wasm_mput(K, V, M) ->
    al_put(M, K, V).

%% Fetch a string-keyed entry from a persistent map context, or nil.
xa_be_wasm_mg(M, K) ->
    maps:get(K, M, nil).

%% Prepend every element of a forward list onto a reversed accumulator.
xa_be_wasm_revcat(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_wasm_revcat(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Expand a list of string keys into (equal v ...) tests for xa-be-wasm-str-case.
% local
xa_be_wasm_str_eqs(V, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_str_eqs(V, al_cdr(Ks), al_cons([equal, V, al_car(Ks)], Acc))
    end.

%% Lower xa-be-wasm-str-case clauses into cond clauses (supports string, list of strings, or else/t).
% local
xa_be_wasm_str_clauses(V, Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Cls),
            Pat = al_car(Cl),
            Body = al_cdr(Cl),
            case (is_atom(Pat) andalso ((Pat =:= true) orelse (string:lowercase(al_str(Pat)) =:= "else"))) of
                true -> xa_be_wasm_str_clauses(V, al_cdr(Cls), al_cons(al_cons(true, Body), Acc));
                false -> case is_list(Pat) of
                    true -> xa_be_wasm_str_clauses(V, al_cdr(Cls), al_cons(al_cons([equal, V, Pat], Body), Acc));
                    false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_null(al_cdr(Pat)) andalso is_list(al_car(Pat))) of
                        true -> xa_be_wasm_str_clauses(V, al_cdr(Cls), al_cons(al_cons([equal, V, al_car(Pat)], Body), Acc));
                        false -> case (is_list(Pat) andalso Pat =/= []) of
                            true -> xa_be_wasm_str_clauses(
                                V,
                                al_cdr(Cls),
                                al_cons(al_cons(al_cons('or', xa_be_wasm_str_eqs(V, Pat, nil)), Body), Acc)
                            );
                            false -> error("xa-be-wasm-str-case: invalid key pattern")
                        end
                    end
                end
            end
    end.

%% Stage-0 string dispatch macro expanding to cond over equal tests with single scrutinee evaluation.
% @macro
xa_be_wasm_str_case(V, Clauses) ->
    case (is_atom(V) andalso (not (V =:= nil orelse V =:= [])) andalso (not (V =:= true))) of
        true -> al_cons('cond', xa_be_wasm_str_clauses(V, Clauses, nil));
        false ->
            Sv = 'v#',
            ['let', [[Sv, V]], al_cons('cond', xa_be_wasm_str_clauses(Sv, Clauses, nil))]
    end.

%% Lower one xa-be-wasm-asm step into a forward list of ->> pipeline forms; unknown forms pass through unchanged.
% local
xa_be_wasm_asm_step(Form) ->
    case (is_atom(Form) andalso (not (Form =:= nil orelse Form =:= [])) andalso (not (Form =:= true))) of
        true -> [Form];
        false -> case ((is_list(Form) andalso Form =/= []) andalso is_atom(al_car(Form))) of
            true -> H = string:lowercase(al_str(al_car(Form))),
            A = al_cdr(Form),
            xa_be_wasm_str_case(
                H,
                [("lget")([al_cons('xa-obj-wasm-local-get', A)]), ("lset")([al_cons('xa-obj-wasm-local-set', A)]), ("ltee")([al_cons('xa-obj-wasm-local-tee', A)]), ("gget")([al_cons('xa-obj-wasm-global-get', A)]), ("gset")([al_cons('xa-obj-wasm-global-set', A)]), ("i32")([al_cons('xa-obj-wasm-i32-const', A)]), ("i64")([al_cons('xa-obj-wasm-i64-const', A)]), ("f64b")([al_cons('xa-obj-wasm-f64-const-bits', A)]), ("op")([al_cons('xa-obj-wasm-op', A)]), ("mem")([al_cons('xa-obj-wasm-mem', A)]), ("call")([al_cons('xa-obj-wasm-call', A)]), ("call-fn")([['xa-obj-wasm-call', ['xa-be-wasm-fidx', al_car(A), al_car(al_cdr(A))]]]), ("rcall")([al_cons('xa-be-wasm-rcall', A)]), ("icall")([al_cons('xa-obj-wasm-call-indirect', A)]), ("ricall")([al_cons('xa-be-wasm-ricall', A)]), ("if")([al_cons('xa-obj-wasm-if', A)]), ("else")([['xa-obj-wasm-else']]), ("end")([['xa-obj-wasm-end']]), ("br")([al_cons('xa-obj-wasm-br', A)]), ("drop")([['xa-obj-wasm-drop']]), ("ret")([['xa-obj-wasm-return']]), ("unreach")([['xa-obj-wasm-unreachable']]), ("select")([['xa-obj-wasm-select']]), ("try")([al_cons('xa-obj-wasm-try', A)]), ("catch")([al_cons('xa-obj-wasm-catch', A)]), ("catch-all")([['xa-obj-wasm-catch-all']]), ("rethrow")([al_cons('xa-obj-wasm-rethrow', A)]), ("throw")([al_cons('xa-obj-wasm-throw', A)]), ("mcopy")([['xa-obj-wasm-memory-copy']]), ("mfill")([['xa-obj-wasm-memory-fill']]), ("msize")([['xa-obj-wasm-memory-size']]), ("mgrow")([['xa-obj-wasm-memory-grow']]), ("trap-if")([
                    ['xa-obj-wasm-if', 64],
                    ['xa-obj-wasm-call', ['xa-be-wasm-fidx', al_car(A), al_car(al_cdr(A))]],
                    ['xa-obj-wasm-unreachable'],
                    ['xa-obj-wasm-end']
                ]), else_([Form])]
            );
            false -> error("xa-be-wasm-asm: invalid instruction form")
        end
    end.

%% Tail-recursively lower all xa-be-wasm-asm forms into a forward list of ->> steps.
% local
xa_be_wasm_asm_steps(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_asm_steps(al_cdr(Ops), xa_be_wasm_revcat(xa_be_wasm_asm_step(al_car(Ops)), Acc))
    end.

%% Stage-0 macro threading concise Wasm instructions and helpers onto a reversed byte accumulator via ->>.
% @macro
xa_be_wasm_asm(Acc, Ops) ->
    ['->>' | al_cons(Acc, xa_be_wasm_asm_steps(Ops, nil))].

%% Append a reversed-accumulator fragment (newest first) onto another reversed accumulator.
xa_be_wasm_acc_append(FragRev, Acc) ->
    xa_be_wasm_revcat(lists:reverse(FragRev), Acc).

%% Map an AIR type to its wasm valtype byte (126 i64 for val/int/ptr, 127 i32 for b1, 124 f64, 125 f32, 123 v128).
xa_be_wasm_vt(Ty) ->
    S = case is_list(Ty) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> al_str(Ty);
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> "vec";
                false -> "val"
            end
        end
    end,
    case (S =:= "f64") of
        true -> 124;
        false -> case (S =:= "f32") of
            true -> 125;
            false -> case (S =:= "b1") of
                true -> 127;
                false -> case (S =:= "vec") of
                    true -> 123;
                    false -> 126
                end
            end
        end
    end.

%% Normalize an AIR type to a plain string name ("vec" for SIMD vector types).
xa_be_wasm_tyname(Ty) ->
    case is_list(Ty) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> al_str(Ty);
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> "vec";
                false -> "val"
            end
        end
    end.

%% Map an AIR result-type list to the wasm result list (first result only; extras travel in $mv globals).
xa_be_wasm_res_vts(Rets) ->
    case (Rets =:= nil orelse Rets =:= []) of
        true -> nil;
        false -> [xa_be_wasm_vt(al_car(Rets))]
    end.

%% Map an AIR parameter list ((name type facts) ...) to wasm valtypes.
xa_be_wasm_param_vts(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_wasm_param_vts(
                al_cdr(Params),
                al_cons(xa_be_wasm_vt(xa_air_v_param_type(al_car(Params))), Acc)
            )
    end.

%% Return a list of n copies of x.
xa_be_wasm_repeat(X, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_be_wasm_repeat(X, al_wrap((N - 1)), al_cons(X, Acc))
    end.

%% Push an address placeholder for data label `lbl` + `addend` as an `i64.const` (resolved after data layout).
xa_be_wasm_addr64(Lbl, Addend, Acc) ->
    al_cons([a64, Lbl, Addend], Acc).

%% Push an address placeholder for data label `lbl` + `addend` as an `i32.const`.
xa_be_wasm_addr32(Lbl, Addend, Acc) ->
    al_cons([a32, Lbl, Addend], Acc).

%% Expand a reversed body accumulator with address and thunk-slot placeholders into a forward byte list using
%% `amap` and `thunks`; `(tbr)` trap branches pass through to the post-pass of xa-obj-wasm-pp-body.
xa_be_wasm_resolve_body(Rev, Amap, Thunks, Out) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Out;
        false ->
            X = al_car(Rev),
            case ((is_list(X) andalso X =/= []) andalso ((al_car(X) =:= a64) orelse (al_car(X) =:= a32))) of
                true -> Lbl = al_nth(1, X),
                A = maps:get(Lbl, Amap, nil),
                _ = case (A =:= nil orelse A =:= []) of
                    true -> error(("xa-be-wasm: unresolved data label " ++ al_str(Lbl)));
                    false -> true
                end,
                V = (A + al_nth(2, X)),
                Bs = case (al_car(X) =:= a64) of
                    true -> xa_obj_wasm_i64_const(V, nil);
                    false -> xa_obj_wasm_i32_const(V, nil)
                end,
                xa_be_wasm_resolve_body(al_cdr(Rev), Amap, Thunks, xa_be_wasm_revcat(Bs, Out));
                false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= tslot)) of
                    true -> Fnm = al_nth(1, X),
                    Sl = case (Thunks =:= nil orelse Thunks =:= []) of
                        true -> nil;
                        false -> maps:get(Fnm, Thunks, nil)
                    end,
                    _ = case (Sl =:= nil orelse Sl =:= []) of
                        true -> error(("xa-be-wasm: unresolved thunk slot " ++ al_str(Fnm)));
                        false -> true
                    end,
                    Bs_1 = xa_obj_wasm_i64_const(Sl, nil),
                    xa_be_wasm_resolve_body(al_cdr(Rev), Amap, Thunks, xa_be_wasm_revcat(Bs_1, Out));
                    false -> xa_be_wasm_resolve_body(al_cdr(Rev), Amap, Thunks, al_cons(X, Out))
                end
            end
    end.

%% Return types of the hand-written wasm intrinsics called from Alien-S routines (added to the lowering sigs).
xa_be_wasm_intrinsic_sigs(M) ->
    _Th1 = M,
    _Th2 = xa_sb_put("rt_wasm_memory_size", ["i64"], _Th1),
    _Th3 = xa_sb_put("rt_wasm_memory_grow", ["i64"], _Th2),
    _Th4 = xa_sb_put("rt_wasm_host_write", ["i64"], _Th3),
    _Th5 = xa_sb_put("rt_wasm_host_read", ["i64"], _Th4),
    _Th6 = xa_sb_put("rt_wasm_host_exit", nil, _Th5),
    _Th7 = xa_sb_put("rt_wasm_clock_ns", ["i64"], _Th6),
    _Th8 = xa_sb_put("rt_wasm_wall_ns", ["i64"], _Th7),
    xa_sb_put("rt_wasm_stack_trap", nil, _Th8).

%% Wasm emulation of the Linux syscalls the portable runtime issues, plus fail-closed reporting helpers.
xa_be_wasm_rt_sys_routines() ->
    [
        [
            routine,
            "rt_wasm_sys_mmap",
            [[addr, i64], [len, i64], [prot, i64], [flags, i64], [fd, i64], [off, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', fd, -1], [ret, -19]],
            ['if', ['<=', len, 0], [ret, -22]],
            ['if', ['u>', len, 1073741824], [ret, -12]],
            [
                'let*',
                [
                    [sz, i64, ['and', ['+', len, 4095], -4096]],
                    [prev, i64, ['sym-addr', "rt_wasm_mm_free"]],
                    [cur, i64, [load, i64, ['i64->ptr', prev], 0]],
                    [bc, i64, ['sym-addr', "rt_wasm_mm_brk"]],
                    [top, i64, [shl, [call, "rt_wasm_memory_size"], 16]],
                    [zl, i64, sz]
                ],
                [
                    while,
                    ['and', ['!=', cur, 0], ['u<', [load, i64, ['i64->ptr', cur], 8], sz]],
                    ['set!', prev, cur],
                    ['set!', cur, [load, i64, ['i64->ptr', cur], 0]]
                ],
                [
                    'if',
                    ['==', cur, 0],
                    [
                        'let*',
                        [[brk, i64, [load, i64, ['i64->ptr', bc], 0]], [need, i64, ['+', brk, sz]]],
                        [
                            'if',
                            [
                                'and',
                                ['u>', need, top],
                                ['<', [call, "rt_wasm_memory_grow", [shr, ['-', ['+', need, 65535], top], 16]], 0]
                            ],
                            [ret, -12]
                        ],
                        [store, i64, ['i64->ptr', bc], 0, need],
                        ['set!', zl, [select, ['u<', need, top], sz, ['-', top, brk]]],
                        ['set!', cur, brk]
                    ],
                    [
                        'let',
                        [[csz, i64, [load, i64, ['i64->ptr', cur], 8]], [nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                        [
                            'if',
                            ['u>', csz, sz],
                            [
                                'let',
                                [['rem', i64, ['+', cur, sz]]],
                                [store, i64, ['i64->ptr', 'rem'], 0, nxt],
                                [store, i64, ['i64->ptr', 'rem'], 8, ['-', csz, sz]],
                                ['set!', nxt, 'rem']
                            ]
                        ],
                        [store, i64, ['i64->ptr', prev], 0, nxt]
                    ]
                ],
                [memset, ['i64->ptr', cur], 0, zl],
                [ret, cur]
            ]
        ],
        [
            routine,
            "rt_wasm_sys_munmap",
            [[addr, i64], [len, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [bc, i64, ['sym-addr', "rt_wasm_mm_brk"]],
                    ['end', i64, ['+', addr, ['and', ['+', len, 4095], -4096]]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<=', len, 0],
                        ['!=', ['and', addr, 4095], 0],
                        ['<', addr, ['sym-addr', "rt_wasm_mmap_base"]],
                        ['u>', 'end', [load, i64, ['i64->ptr', bc], 0]]
                    ],
                    [ret, -22]
                ],
                [tailcall, "rt_wasm_fl_put", ['sym-addr', "rt_wasm_mm_free"], addr, 'end', bc]
            ]
        ],
        [
            routine,
            "rt_wasm_fl_put",
            [[head, i64], [h, i64], ['end', i64], [bc, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[pp, i64, head], [p, i64, head], [c, i64, [load, i64, ['i64->ptr', head], 0]], [a, i64, h]],
                [
                    while,
                    ['u<', ['-', c, 1], ['-', h, 1]],
                    ['set!', pp, p],
                    ['set!', p, c],
                    ['set!', c, [load, i64, ['i64->ptr', c], 0]]
                ],
                [
                    'let',
                    [[pe, i64, [select, ['==', p, head], 0, ['+', p, [load, i64, ['i64->ptr', p], 8]]]]],
                    ['if', ['or', ['u>', pe, h], ['u<', ['-', c, 1], ['-', 'end', 1]]], [ret, 0]],
                    [
                        'if',
                        ['==', c, 'end'],
                        [
                            progn,
                            ['set!', 'end', ['+', c, [load, i64, ['i64->ptr', c], 8]]],
                            ['set!', c, [load, i64, ['i64->ptr', c], 0]]
                        ]
                    ],
                    ['if', ['==', pe, h], [progn, [store, i64, ['i64->ptr', h], 8, 0], ['set!', a, p], ['set!', p, pp]]],
                    [
                        'if',
                        ['and', ['!=', bc, 0], ['==', 'end', [load, i64, ['i64->ptr', bc], 0]]],
                        [store, i64, ['i64->ptr', bc], 0, a],
                        [
                            progn,
                            [store, i64, ['i64->ptr', a], 0, c],
                            [store, i64, ['i64->ptr', a], 8, ['-', 'end', a]],
                            ['set!', c, a]
                        ]
                    ],
                    [store, i64, ['i64->ptr', p], 0, c],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_wasm_sys_write",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', n, 0], [ret, -22]],
            [tailcall, "rt_wasm_host_write", fd, buf, n]
        ],
        [
            routine,
            "rt_wasm_sys_read",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', n, 0], [ret, -22]],
            [tailcall, "rt_wasm_host_read", fd, buf, n]
        ],
        [
            routine,
            "rt_wasm_sys_exit_group",
            [[code, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['call-void', "rt_wasm_host_exit", code],
            [ret, 0]
        ],
        [
            routine,
            "rt_wasm_sys_exit",
            [[code, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['call-void', "rt_wasm_host_exit", code],
            [ret, 0]
        ],
        [
            routine,
            "rt_wasm_sys_clock_gettime",
            [[clk, i64], [ts, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ns, i64, [call, "rt_wasm_clock_ns", clk]]],
                ['if', ['<', ns, 0], [ret, ns]],
                [store, i64, ['i64->ptr', ts], 0, [udiv, ns, 1000000000]],
                [store, i64, ['i64->ptr', ts], 8, [urem, ns, 1000000000]],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_wasm_retguard",
            [[v, val], [code, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [w, i64, ['val->i64', v]],
                    [tg, i64, ['and', w, 7]],
                    [kd, i64, ['if', ['==', tg, 5], ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], -1]]
                ],
                ['if', ['==', code, 0], [ret, v]],
                [
                    'if',
                    ['==', code, 1],
                    [progn, ['if', ['==', tg, 0], [ret, v]], ['call-void', "rt_err_i64_val", w], [ret, v]]
                ],
                ['if', ['==', code, 2], ['if', ['==', kd, 216], [ret, v]]],
                ['if', ['==', code, 3], ['if', ['==', tg, 2], [ret, v]]],
                ['if', ['==', code, 4], ['if', ['==', tg, 3], [ret, v]]],
                ['if', ['==', code, 5], ['if', ['==', tg, 1], [ret, v]]],
                ['if', ['==', code, 6], ['if', ['or', ['==', w, 7], ['==', tg, 1]], [ret, v]]],
                ['if', ['==', code, 7], ['if', ['or', ['==', kd, 104], ['==', kd, 120], ['==', kd, 152]], [ret, v]]],
                ['if', ['==', code, 8], ['if', ['==', kd, 168], [ret, v]]],
                ['if', ['==', code, 9], ['if', ['==', tg, 4], [ret, v]]],
                ['if', ['==', code, 10], ['if', ['==', kd, 200], [ret, v]]],
                ['if', ['==', code, 11], ['if', ['==', kd, 72], [ret, v]]],
                ['if', ['==', code, 12], ['if', ['==', kd, 136], [ret, v]]],
                ['if', ['==', code, 13], ['if', ['==', kd, 56], [ret, v]]],
                ['if', ['==', code, 14], ['if', ['==', kd, 88], [ret, v]]],
                ['if', ['==', code, 15], ['if', ['==', kd, 184], [ret, v]]],
                ['if', ['==', code, 16], ['if', ['==', kd, 248], [ret, v]]],
                ['if', ['==', code, 17], ['if', ['or', ['==', tg, 0], ['==', tg, 6], ['==', kd, 216]], [ret, v]]],
                ['if', ['==', code, 18], ['if', ['==', tg, 6], [ret, v]]],
                ['if', ['==', code, 19], ['if', ['==', kd, 176], [ret, v]]],
                ['if', ['==', code, 20], ['if', ['==', kd, 120], [ret, v]]],
                ['if', ['==', code, 21], ['if', ['==', kd, 152], [ret, v]]],
                ['if', ['==', code, 22], ['if', ['==', kd, 64], [ret, v]]],
                ['if', ['==', code, 23], ['if', ['==', kd, 96], [ret, v]]],
                ['call-void', "rt_err_type"],
                [ret, v]
            ]
        ]
    ].

%% Wasm replacements for portable runtime routines whose portable bodies need host libc or native stacks.
xa_be_wasm_rt_override_routines() ->
    [
        [routine, "rt_pal_stack_limit_raw", nil, '->', [i64], [attrs, noguard, 'no-tc'], [ret, 266240]],
        [routine, "rt_pal_stack_limit", nil, '->', [i64], [attrs, noguard], [ret, 266240]],
        [
            routine,
            "rt_b_sys_time_ns",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [[ns, i64, [call, "rt_wasm_clock_ns", 1]]],
                ['if', ['<', ns, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                ['if', ['==', [sar, [shl, ns, 3], 3], ns], [ret, ['fix-word', [shl, ns, 3]]]],
                [tailcall, "rt_u64_to_val", ns]
            ]
        ],
        [
            routine,
            "rt_b_sys_wall_seconds",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [[ns, i64, [call, "rt_wasm_wall_ns"]]],
                ['if', ['<', ns, 0], [ret, ['fix-word', -8]]],
                [
                    'let',
                    [[sec, i64, [sdiv, ns, 1000000000]]],
                    [
                        'if',
                        ['and', ['>=', sec, 0], ['==', [sar, [shl, sec, 3], 3], sec]],
                        [ret, ['fix-word', [shl, sec, 3]]]
                    ],
                    [ret, ['fix-word', -8]]
                ]
            ]
        ],
        [routine, "rt_print_backtrace", nil, '->', [i64], [attrs, noguard], [ret, 0]],
        [
            routine,
            "rt_fatal_str",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
            ['call-void', "rt_write_cstr", 2, msg],
            ['call-void', "rt_fatal_nl", msg],
            ['sys-void', exit_group, 1],
            [ret]
        ],
        [routine, "rt_pal_init_fsgsbase", nil, '->', nil, [attrs, noguard, 'no-tc'], [ret]],
        [routine, "rt_sigaction_ign_pipe", nil, '->', nil, [attrs, noguard], [ret]],
        [
            routine,
            "rt_init_main_stk",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [store, i64, ['i64->ptr', ['sym-addr', "rt_main_stk_limit"]], 0, 266240],
            ['tc-store', 'stack-limit', 266240],
            [ret]
        ],
        [
            routine,
            "rt_sb_stack_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_wasm_stack_trap"],
            [ret]
        ]
    ].

%% Collect every SSA variable name referenced by a parsed operand (vars, block refs, switch arms) onto acc.
xa_be_wasm_op_vars(Op, Acc) ->
    case (not (is_list(Op) andalso Op =/= [])) of
        true -> Acc;
        false -> case (al_car(Op) =:= var) of
            true -> al_cons(al_nth(1, Op), Acc);
            false -> case (al_car(Op) =:= 'blk-ref') of
                true -> xa_be_wasm_ops_vars(al_nth(2, Op), Acc);
                false -> case is_atom(al_car(Op)) of
                    true -> xa_be_wasm_ops_vars(al_cdr(Op), Acc);
                    false -> xa_be_wasm_ops_vars(Op, Acc)
                end
            end
        end
    end.

%% Collect SSA variable names referenced by a list of operands.
xa_be_wasm_ops_vars(Ops, Acc) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> Acc;
        false -> xa_be_wasm_ops_vars(al_cdr(Ops), xa_be_wasm_op_vars(al_car(Ops), Acc))
    end.

%% Collect block-ref target names reachable from an operand tree onto acc.
xa_be_wasm_op_brefs(Op, Acc) ->
    case (not (is_list(Op) andalso Op =/= [])) of
        true -> Acc;
        false -> case (al_car(Op) =:= 'blk-ref') of
            true -> al_cons(al_nth(1, Op), Acc);
            false -> case (al_car(Op) =:= var) of
                true -> Acc;
                false -> case is_atom(al_car(Op)) of
                    true -> xa_be_wasm_ops_brefs(al_cdr(Op), Acc);
                    false -> xa_be_wasm_ops_brefs(Op, Acc)
                end
            end
        end
    end.

%% Collect block-ref target names from a list of operands.
xa_be_wasm_ops_brefs(Ops, Acc) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> Acc;
        false -> xa_be_wasm_ops_brefs(al_cdr(Ops), xa_be_wasm_op_brefs(al_car(Ops), Acc))
    end.

%% Return the successor block names of a terminator (empty for ret/tailcall/trap/unreachable).
xa_be_wasm_term_succs(Tm) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> lists:reverse(xa_be_wasm_ops_brefs(xa_air_term_args(Tm), nil))
    end.

%% Return the AIR type string of a value name from the function value table (defaults to "val").
xa_be_wasm_vty(Name, Valtbl) ->
    E = case (Valtbl =:= nil orelse Valtbl =:= []) of
        true -> nil;
        false -> maps:get(Name, Valtbl, nil)
    end,
    case (E =:= nil orelse E =:= []) of
        true -> "val";
        false -> xa_be_wasm_tyname(al_nth(1, E))
    end.

%% Test whether a value name is GC-traced (AIR type val without proven immediate fact `fix` or `nogc-imm`).
xa_be_wasm_val_p(Name, Valtbl) ->
    E = case (Valtbl =:= nil orelse Valtbl =:= []) of
        true -> nil;
        false -> maps:get(Name, Valtbl, nil)
    end,
    ((case (E =:= nil orelse E =:= []) of
            true -> "val";
            false -> xa_be_wasm_tyname(al_nth(1, E))
        end =:= "val") andalso
        (not ((is_list(E) andalso E =/= []) andalso
            (al_truthy(xa_air_v_has_fact_p(al_nth(2, E), "fix")) orelse
                al_truthy(xa_air_v_has_fact_p(al_nth(2, E), "nogc-imm")))))).

%% Runtime routines proven not to collect (wasm intrinsics, sys emulation, and the AArch64 kit's nogc list).
xa_be_wasm_rt_nogc_p(Nm) ->
    case ((al_len(Nm) >= 8) andalso
        (al_sub(Nm, 0, 8) =:= "rt_wasm_") andalso
        (not (Nm =:= "rt_wasm_retguard")) andalso
        (not (Nm =:= "rt_wasm_f64_from_num"))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Nm =:= "rt_rem_slot") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_be_a64_rt_nogc_p(Nm)
            end
    end.

%% Classify whether an instruction is a GC safepoint (may allocate or move objects). A direct call to a function in
%% the no-collection set ng (xa-be-wasm-nogc-set) is not a safepoint.
xa_be_wasm_safepoint_p(Ins, Ng) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    case (((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) andalso
        (not al_null(maps:get(xa_air_v_callee_name(Args), Ng, nil)))) of
        true -> nil;
        false -> case ((Op =:= "call") orelse
            (Op =:= "call.u") orelse
            (Op =:= "call.clo") orelse
            (Op =:= "h.mv.call") orelse
            (Op =:= "call.ext") orelse
            (Op =:= "l.alloc") orelse
            (Op =:= "l.alloc.fill") orelse
            (Op =:= "h.arena.enter") orelse
            (Op =:= "h.arena.exit")) of
            true -> true;
            false -> case (Op =:= "h.clo.new") of
                true -> (xa_list_len(Args) > 1);
                false -> case (Op =:= "call.rt") of
                    true -> Nm = xa_air_v_callee_name(Args),
                    (not (is_list(Nm) andalso al_truthy(xa_be_wasm_rt_nogc_p(Nm))));
                    false -> nil
                end
            end
        end
    end.

%% Collection summary of one AIR function for xa-be-wasm-nogc-set: (gc-p . callees). gc-p is set by any safepoint
%% that is not a direct call to a function in known; callees lists the known functions it calls or tail-calls.
xa_be_wasm_gc_scan_fn(F, Known) ->
    Blks = xa_air_fn_blocks(F),
    xa_be_wasm_gc_scan_blks(Blks, 0, xa_air_v_nblks(Blks), Known, nil, nil).

%% Scan blocks i..n-1 (instructions and terminators) for xa-be-wasm-gc-scan-fn.
xa_be_wasm_gc_scan_blks(Blks, I, N, Known, Gc, Cs) ->
    case (I >= N) of
        true -> al_cons(Gc, Cs);
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(B),
            R = xa_be_wasm_gc_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), Known, Gc, Cs),
            Tr = xa_be_wasm_gc_scan_term(xa_air_blk_term(B), Known, al_car(R), al_cdr(R)),
            xa_be_wasm_gc_scan_blks(Blks, al_wrap((I + 1)), N, Known, al_car(Tr), al_cdr(Tr))
    end.

%% Classify one direct call of nm (rt-p for call.rt / tailcall.rt): (gc-p . callees) after it.
xa_be_wasm_gc_call(Nm, RtP, Known, Gc, Cs) ->
    case (not is_list(Nm)) of
        true -> al_cons(true, Cs);
        false -> case (al_truthy(RtP) andalso al_truthy(xa_be_wasm_rt_nogc_p(Nm))) of
            true -> al_cons(Gc, Cs);
            false -> case (not al_null(maps:get(Nm, Known, nil))) of
                true -> [Gc | al_cons(Nm, Cs)];
                false -> al_cons(true, Cs)
            end
        end
    end.

%% Scan instructions i..n-1 of a block for xa-be-wasm-gc-scan-fn.
xa_be_wasm_gc_scan_insts(Insts, I, N, Known, Gc, Cs) ->
    case (I >= N) of
        true -> al_cons(Gc, Cs);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            R = case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
                true -> xa_be_wasm_gc_call(xa_air_v_callee_name(xa_air_inst_args(Ins)), (Op =:= "call.rt"), Known, Gc, Cs);
                false -> case al_truthy(xa_be_wasm_safepoint_p(Ins, #{})) of
                    true -> al_cons(true, Cs);
                    false -> al_cons(Gc, Cs)
                end
            end,
            xa_be_wasm_gc_scan_insts(Insts, al_wrap((I + 1)), N, Known, al_car(R), al_cdr(R))
    end.

%% Classify a terminator: direct tail calls are call edges (a return guard may collect), closure tail calls collect;
%% returns, branches and traps (which never resume a wasm caller frame) do not.
xa_be_wasm_gc_scan_term(Tm, Known, Gc, Cs) ->
    Op = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
        true -> R = xa_be_wasm_gc_call(
            xa_air_v_callee_name(xa_air_term_args(Tm)),
            (Op =:= "tailcall.rt"),
            Known,
            Gc,
            Cs
        ),
        al_cons(case al_car(R) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        (not al_null(xa_be_wasm_retguard(xa_air_term_attrs(Tm))))
end, al_cdr(R));
        false -> case ((Op =:= "jump") orelse
            (Op =:= "br") orelse
            (Op =:= "br.cond") orelse
            (Op =:= "switch") orelse
            (Op =:= "trap") orelse
            (Op =:= "unreachable")) of
            true -> al_cons(Gc, Cs);
            false -> case ((Op =:= "ret") orelse (Op =:= "ret.u")) of
                true -> al_cons(case Gc of
    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
    _ ->
        (not al_null(xa_be_wasm_retguard(xa_air_term_attrs(Tm))))
end, Cs);
                false -> al_cons(true, Cs)
            end
        end
    end.

%% Name -> t map of the given AIR functions.
xa_be_wasm_fn_name_set(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false -> xa_be_wasm_fn_name_set(al_cdr(Fns), al_put(M, xa_air_fn_name(al_car(Fns)), true))
    end.

%% Scan every function: (seed-gc-names . callee->callers map).
xa_be_wasm_gc_summaries(Fns, Known, Seeds, Rev) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Seeds, Rev);
        false ->
            Nm = xa_air_fn_name(al_car(Fns)),
            R = xa_be_wasm_gc_scan_fn(al_car(Fns), Known),
            xa_be_wasm_gc_summaries(
                al_cdr(Fns),
                Known,
                case al_truthy(al_car(R)) of
                    true -> al_cons(Nm, Seeds);
                    false -> Seeds
                end,
                xa_be_wasm_gc_add_callers(al_cdr(R), Nm, Rev)
            )
    end.

%% List stored under key k of map m (nil when absent).
xa_be_wasm_mg_list(M, K) ->
    V = maps:get(K, M, nil),
    case (V =:= nil orelse V =:= []) of
        true -> nil;
        false -> V
    end.

%% Record nm as a caller of each callee in cs.
xa_be_wasm_gc_add_callers(Cs, Nm, Rev) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Rev;
        false ->
            xa_be_wasm_gc_add_callers(
                al_cdr(Cs),
                Nm,
                al_put(Rev, al_car(Cs), al_cons(Nm, xa_be_wasm_mg_list(Rev, al_car(Cs))))
            )
    end.

%% Mark the worklist names and, transitively, all their callers as able to collect.
xa_be_wasm_gc_close(Work, Rev, Gcs) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Gcs;
        false -> case (not al_null(maps:get(al_car(Work), Gcs, nil))) of
            true -> xa_be_wasm_gc_close(al_cdr(Work), Rev, Gcs);
            false -> xa_be_wasm_gc_close(
                xa_append_fast(xa_be_wasm_mg_list(Rev, al_car(Work)), al_cdr(Work)),
                Rev,
                al_put(Gcs, al_car(Work), true)
            )
        end
    end.

%% Known functions outside the collecting set.
xa_be_wasm_gc_complement(Fns, Gcs, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false -> case (not al_null(maps:get(xa_air_fn_name(al_car(Fns)), Gcs, nil))) of
            true -> xa_be_wasm_gc_complement(al_cdr(Fns), Gcs, M);
            false -> xa_be_wasm_gc_complement(al_cdr(Fns), Gcs, al_put(M, xa_air_fn_name(al_car(Fns)), true))
        end
    end.

%% Inter-procedural no-collection set (name -> t) over all AIR functions of the module: a function is in it when no
%% path that returns to its caller can reach a safepoint (allocation, arena exit, closure or host call, or a call to
%% a function outside the set). Calls to such functions need no shadow-stack spill and reload around them.
xa_be_wasm_nogc_set(Fns) ->
    Known = xa_be_wasm_fn_name_set(Fns, #{}),
    Sm = xa_be_wasm_gc_summaries(Fns, Known, nil, #{}),
    xa_be_wasm_gc_complement(Fns, xa_be_wasm_gc_close(al_car(Sm), al_cdr(Sm), #{}), #{}).

%% Val operands that must survive (be reloaded after) a safepoint because the op consumes them after allocating.
xa_be_wasm_post_uses(Ins, Valtbl) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    case (Op =:= "h.clo.new") of
        true -> xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(al_cdr(Args), nil), Valtbl, nil);
        false -> case (Op =:= "l.alloc.fill") of
            true -> xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(al_cdr(al_cdr(Args)), nil), Valtbl, nil);
            false -> nil
        end
    end.

%% Keep only val-typed names from a list.
xa_be_wasm_filter_vals(Names, Valtbl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_be_wasm_val_p(al_car(Names), Valtbl)) of
            true -> xa_be_wasm_filter_vals(al_cdr(Names), Valtbl, al_cons(al_car(Names), Acc));
            false -> xa_be_wasm_filter_vals(al_cdr(Names), Valtbl, Acc)
        end
    end.

%% Add a list of names to a set map.
xa_be_wasm_set_add_list(Names, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false -> xa_be_wasm_set_add_list(al_cdr(Names), al_put(M, al_car(Names), true))
    end.

%% Remove a list of names from a set map.
xa_be_wasm_set_del_list(Names, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false -> xa_be_wasm_set_del_list(al_cdr(Names), maps:remove(al_car(Names), M))
    end.

%% Union of set maps b into a.
xa_be_wasm_set_union(A, B) ->
    xa_be_wasm_set_add_list(maps:keys(B), A).

%% Names of an instruction's destinations.
xa_be_wasm_dst_names(Dsts, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_dst_names(al_cdr(Dsts), al_cons(xa_air_v_dst_name(al_car(Dsts)), Acc))
    end.

%% Names of a block's parameters.
xa_be_wasm_param_names(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_param_names(al_cdr(Ps), al_cons(xa_air_v_param_name(al_car(Ps)), Acc))
    end.

%% Compute (gen . kill) val sets of one block (gen = upward-exposed val uses).
xa_be_wasm_blk_genkill(Blk, Valtbl) ->
    Insts = xa_air_blk_insts(Blk),
    Kill0 = xa_be_wasm_set_add_list(xa_be_wasm_param_names(xa_air_blk_params(Blk), nil), #{}),
    R = xa_be_wasm_genkill_loop(Insts, 0, xa_air_v_ninsts(Insts), Valtbl, #{}, Kill0),
    Tm = xa_air_blk_term(Blk),
    Tuses = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_term_args(Tm), nil), Valtbl, nil)
    end,
    Gen = xa_be_wasm_gen_add(Tuses, al_cdr(R), al_car(R)),
    al_cons(Gen, al_cdr(R)).

%% Add uses not yet killed to gen.
xa_be_wasm_gen_add(Uses, Kill, Gen) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> Gen;
        false -> case (not al_null(maps:get(al_car(Uses), Kill, nil))) of
            true -> xa_be_wasm_gen_add(al_cdr(Uses), Kill, Gen);
            false -> xa_be_wasm_gen_add(al_cdr(Uses), Kill, al_put(Gen, al_car(Uses), true))
        end
    end.

%% Walk a block's instructions forward accumulating (gen . kill).
xa_be_wasm_genkill_loop(Insts, I, N, Valtbl, Gen, Kill) ->
    case (I >= N) of
        true -> al_cons(Gen, Kill);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Uses = xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_inst_args(Ins), nil), Valtbl, nil),
            Gen1 = xa_be_wasm_gen_add(Uses, Kill, Gen),
            Kill1 = xa_be_wasm_set_add_list(xa_be_wasm_dst_names(xa_air_inst_dsts(Ins), nil), Kill),
            xa_be_wasm_genkill_loop(Insts, al_wrap((I + 1)), N, Valtbl, Gen1, Kill1)
    end.

%% Build per-block vectors: names, succ index lists, gen and kill sets.
xa_be_wasm_cfg_info(Blks, Valtbl) ->
    N = xa_air_v_nblks(Blks),
    Bidx = xa_be_wasm_bidx_loop(Blks, 0, N, #{}),
    [N, Bidx, xa_be_wasm_blk_infos(Blks, 0, N, Bidx, Valtbl, #{})].

%% Map block names to dispatcher indices.
xa_be_wasm_bidx_loop(Blks, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_be_wasm_bidx_loop(
                Blks,
                al_wrap((I + 1)),
                N,
                al_put(M, xa_air_blk_name(xa_air_v_blk_at(Blks, I)), I)
            )
    end.

%% Per-block (succ-indices gen kill) records as an index-keyed map.
xa_be_wasm_blk_infos(Blks, I, N, Bidx, Valtbl, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Succs = xa_be_wasm_names_to_idx(xa_be_wasm_term_succs(xa_air_blk_term(B)), Bidx, nil),
            Gk = xa_be_wasm_blk_genkill(B, Valtbl),
            xa_be_wasm_blk_infos(
                Blks,
                al_wrap((I + 1)),
                N,
                Bidx,
                Valtbl,
                al_put(Acc, I, [Succs, al_car(Gk), al_cdr(Gk)])
            )
    end.

%% Translate block names to indices.
xa_be_wasm_names_to_idx(Names, Bidx, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            I = maps:get(al_car(Names), Bidx, nil),
            case (I =:= nil orelse I =:= []) of
                true -> error(("xa-be-wasm: unknown block target " ++ al_str(al_car(Names))));
                false -> xa_be_wasm_names_to_idx(al_cdr(Names), Bidx, al_cons(I, Acc))
            end
    end.

%% Fetch the live-in set of block i (empty map when not yet computed).
xa_be_wasm_set_of(Livein, I) ->
    S = maps:get(I, Livein, nil),
    case (S =:= nil orelse S =:= []) of
        true -> #{};
        false -> S
    end.

%% Live-out of block i = union of successor live-ins.
xa_be_wasm_live_out(Succs, Livein, Acc) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_live_out(
                al_cdr(Succs),
                Livein,
                xa_be_wasm_set_union(Acc, xa_be_wasm_set_of(Livein, al_car(Succs)))
            )
    end.

%% One backward sweep of live-in recomputation; returns (changed-p . livein-vec).
xa_be_wasm_live_sweep(Infos, Livein, I, Changed) ->
    case (I < 0) of
        true -> al_cons(Changed, Livein);
        false ->
            Inf = maps:get(I, Infos, nil),
            Out = xa_be_wasm_live_out(al_nth(0, Inf), Livein, #{}),
            In = xa_be_wasm_set_union(al_nth(1, Inf), xa_be_wasm_set_del_list(maps:keys(al_nth(2, Inf)), Out)),
            Old = xa_be_wasm_set_of(Livein, I),
            Same = (al_len(maps:keys(In)) =:= al_len(maps:keys(Old))),
            case al_truthy(Same) of
                true -> xa_be_wasm_live_sweep(Infos, Livein, al_wrap((I - 1)), Changed);
                false -> xa_be_wasm_live_sweep(Infos, al_put(Livein, I, In), al_wrap((I - 1)), true)
            end
    end.

%% Iterate live-in sweeps to a fixed point (sets only grow, so equal sizes mean equal sets).
xa_be_wasm_live_fix(Infos, Livein, N) ->
    R = xa_be_wasm_live_sweep(Infos, Livein, al_wrap((N - 1)), nil),
    case al_truthy(al_car(R)) of
        true -> xa_be_wasm_live_fix(Infos, al_cdr(R), N);
        false -> al_cdr(R)
    end.

%% Backward walk over one block recording, for each safepoint instruction, the val names live across it.
xa_be_wasm_across_blk(Insts, I, Live, Valtbl, Bi, Ng, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Dn = xa_be_wasm_dst_names(xa_air_inst_dsts(Ins), nil),
            After = xa_be_wasm_set_del_list(Dn, Live),
            Acc1 = case al_truthy(xa_be_wasm_safepoint_p(Ins, Ng)) of
                true ->
                    Xs = xa_be_wasm_set_add_list(xa_be_wasm_post_uses(Ins, Valtbl), After),
                    al_put(Acc, al_wrap((al_wrap((Bi * 100000)) + I)), maps:keys(Xs));
                false -> Acc
            end,
            Uses = xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_inst_args(Ins), nil), Valtbl, nil),
            Before = xa_be_wasm_set_add_list(Uses, After),
            xa_be_wasm_across_blk(Insts, al_wrap((I - 1)), Before, Valtbl, Bi, Ng, Acc1)
    end.

%% Compute the across map (key bi*100000+ii -> val names) over all blocks.
xa_be_wasm_across_all(Blks, Infos, Livein, I, N, Valtbl, Ng, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Inf = maps:get(I, Infos, nil),
            Out = xa_be_wasm_live_out(al_nth(0, Inf), Livein, #{}),
            Tm = xa_air_blk_term(B),
            Tuses = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_be_wasm_filter_vals(xa_be_wasm_ops_vars(xa_air_term_args(Tm), nil), Valtbl, nil)
            end,
            Live = xa_be_wasm_set_add_list(Tuses, Out),
            Insts = xa_air_blk_insts(B),
            xa_be_wasm_across_all(
                Blks,
                Infos,
                Livein,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Ng,
                xa_be_wasm_across_blk(Insts, al_wrap((xa_air_v_ninsts(Insts) - 1)), Live, Valtbl, I, Ng, Acc)
            )
    end.

%% Count how many non-cold safepoints each val name crosses across the `across` map.
xa_be_wasm_across_counts(Keys, Across, Blks, M) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> M;
        false ->
            B = case (Blks =:= nil orelse Blks =:= []) of
                true -> nil;
                false -> xa_air_v_blk_at(Blks, al_div(al_car(Keys), 100000))
            end,
            xa_be_wasm_across_counts(
                al_cdr(Keys),
                Across,
                Blks,
                case ((not (B =:= nil orelse B =:= [])) andalso
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B), "cold"))) of
                    true -> M;
                    false -> xa_be_wasm_kconst_count(maps:get(al_car(Keys), Across, nil), M)
                end
            )
    end.

%% Count how many distinct val names map to each shadow slot index in `slots`.
xa_be_wasm_slot_mult(Ks, Slots, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            Sl = maps:get(al_car(Ks), Slots, nil),
            C = begin
                V = maps:get(Sl, M, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> 0;
                    false -> V
                end
            end,
            xa_be_wasm_slot_mult(al_cdr(Ks), Slots, al_put(M, Sl, al_wrap((C + 1))))
    end.

%% Choose val names kept directly in exclusive shadow slots (zero spills, zero reloads, zero local):
%% restricted to slots with multiplicity 1 and profitable whenever 3 * uses <= 7 * safepoints crossed.
xa_be_wasm_slot_res_loop(Names, Slots, Mult, Acnt, Uses, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false ->
            Nm = al_car(Names),
            Sl = maps:get(Nm, Slots, nil),
            S = begin
                V = maps:get(Nm, Acnt, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> 0;
                    false -> V
                end
            end,
            U = begin
                V_1 = maps:get(Nm, Uses, nil),
                case (V_1 =:= nil orelse V_1 =:= []) of
                    true -> 0;
                    false -> V_1
                end
            end,
            xa_be_wasm_slot_res_loop(
                al_cdr(Names),
                Slots,
                Mult,
                Acnt,
                Uses,
                case ((maps:get(Sl, Mult, nil) =:= 1) andalso
                    (S >= 1) andalso
                    (al_wrap((3 * U)) =< al_wrap((7 * S)))) of
                    true -> al_put(M, Nm, Sl);
                    false -> M
                end
            )
    end.

%% Build the exclusive slot-resident map (val-name -> shadow slot index) for a function's `slots` and `across` sets.
xa_be_wasm_slot_res_map(Slots, Across, Uses, Blks) ->
    Ks = maps:keys(Slots),
    case (Ks =:= nil orelse Ks =:= []) of
        true -> #{};
        false ->
            xa_be_wasm_slot_res_loop(
                Ks,
                Slots,
                xa_be_wasm_slot_mult(Ks, Slots, #{}),
                xa_be_wasm_across_counts(maps:keys(Across), Across, Blks, #{}),
                Uses,
                #{}
            )
    end.

%% Assign compacted shadow slots starting at `k` via greedy interference-graph coloring over `across`, returning `(slot-map . K)`.
xa_be_wasm_assign_slots(Keys, Across, M, K) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> al_cons(M, K);
        false ->
            Adj = xa_be_wasm_build_adj(Keys, Across, #{}),
            xa_be_wasm_color_loop(maps:keys(Adj), Adj, M, K, K)
    end.

%% Tagged word of an h.const operand that is a single i64.const (nil or a fixnum), or nil.
xa_be_wasm_kconst_word(Op) ->
    Tag = xa_air_v_op_tag(Op),
    A1 = xa_air_v_op_arg1(Op),
    case (Tag =:= 'imm-nil') of
        true -> 7;
        false -> case ((Tag =:= 'imm-i') andalso
            is_number(A1) andalso
            (not is_float(A1)) andalso
            al_truthy(xa_be_a64_fixnum_fits(A1))) of
            true -> (A1 * 8);
            false -> nil
        end
    end.

%% Count every variable operand of instructions i..n-1 (and the block terminators) of blocks bi..nb-1.
xa_be_wasm_kconst_uses(Blks, Bi, Nb, M) ->
    case (Bi >= Nb) of
        true -> M;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            M1 = xa_be_wasm_kconst_count(
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> nil;
                    false -> xa_be_wasm_ops_vars(xa_air_term_args(Tm), nil)
                end,
                M
            ),
            xa_be_wasm_kconst_uses(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                xa_be_wasm_kconst_uses_insts(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B)), M1)
            )
    end.

%% Count the variable operands of instructions i..n-1 onto m.
xa_be_wasm_kconst_uses_insts(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_be_wasm_kconst_uses_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_be_wasm_kconst_count(xa_be_wasm_ops_vars(xa_air_inst_args(xa_air_v_inst_at(Insts, I)), nil), M)
            )
    end.

%% Add one use for each name of the list.
xa_be_wasm_kconst_count(Names, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false ->
            xa_be_wasm_kconst_count(
                al_cdr(Names),
                al_put(M, al_car(Names), al_wrap((1 + begin
                    C = maps:get(al_car(Names), M, nil),
                    case (C =:= nil orelse C =:= []) of
                        true -> 0;
                        false -> C
                    end
                end)))
            )
    end.

%% True for an h.const operand lowered to the address of a static, pointer-free object (a non-empty string literal or a
%% boxed f64): static data lies below the collected heap, so such a value never moves and needs no GC root.
xa_be_wasm_static_const_p(Op, Dm) ->
    Tag = xa_air_v_op_tag(Op),
    A1 = xa_air_v_op_arg1(Op),
    case (Tag =:= 'imm-str') of
        true -> (is_list(A1) andalso (al_len(A1) > 0));
        false -> case (Tag =:= 'imm-f') of
            true -> true;
            false -> case (Tag =:= 'imm-data') of
                true -> E = case (Dm =:= nil orelse Dm =:= []) of
                    true -> nil;
                    false -> maps:get(A1, Dm, nil)
                end,
                ((not (E =:= nil orelse E =:= [])) andalso
                    (al_nth(0, E) =:= "string") andalso
                    is_list(al_nth(1, E)) andalso
                    (al_len(al_nth(1, E)) > 0));
                false -> nil
            end
        end
    end.

%% Scan of the h.const destinations: (remat . nonptr), remat mapping each rematerialized name to its tagged word and
%% nonptr holding every h.const destination that is never a heap pointer (fixnums, nil, static pointer-free objects).
xa_be_wasm_kconst_map(Blks, Nb, Lvt, Dm) ->
    case (Nb =:= 0) of
        true -> al_cons(#{}, #{});
        false ->
            xa_be_wasm_kconst_blks(
                Blks,
                0,
                Nb,
                Lvt,
                Dm,
                xa_be_wasm_kconst_uses(Blks, 0, Nb, #{}),
                al_cons(#{}, #{})
            )
    end.

%% Scan blocks bi..nb-1 for xa-be-wasm-kconst-map.
xa_be_wasm_kconst_blks(Blks, Bi, Nb, Lvt, Dm, Uses, M) ->
    case (Bi >= Nb) of
        true -> M;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            xa_be_wasm_kconst_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Lvt,
                Dm,
                Uses,
                xa_be_wasm_kconst_insts(Insts, 0, xa_air_v_ninsts(Insts), Lvt, Dm, Uses, M)
            )
    end.

%% Scan instructions i..n-1 for xa-be-wasm-kconst-blks.
xa_be_wasm_kconst_insts(Insts, I, N, Lvt, Dm, Uses, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Onm = al_str(xa_air_inst_op(Ins)),
            Hc = ((Onm =:= "h.const") andalso (is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Fw = ((Onm =:= "l.fix.word") andalso (is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Op = case al_truthy(Hc) of
                true -> al_car(xa_air_inst_args(Ins));
                false -> nil
            end,
            W = case al_truthy(Hc) of
                true -> xa_be_wasm_kconst_word(Op);
                false -> nil
            end,
            Nm = case (al_truthy(Hc) orelse al_truthy(Fw)) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            K = case (Nm =:= nil orelse Nm =:= []) of
                true -> 0;
                false ->
                    C = maps:get(Nm, Uses, nil),
                    case (C =:= nil orelse C =:= []) of
                        true -> 0;
                        false -> C
                    end
            end,
            Rm = case ((not (W =:= nil orelse W =:= [])) andalso
                (maps:get(Nm, Lvt, nil) =:= 126) andalso
                ((K =< 1) orelse ((W >= -64) andalso (W < 64)))) of
                true -> al_put(al_car(M), Nm, W);
                false -> al_car(M)
            end,
            Np = case (al_truthy(Fw) orelse
                (al_truthy(Hc) andalso
                    ((not (W =:= nil orelse W =:= [])) orelse al_truthy(xa_be_wasm_static_const_p(Op, Dm))))) of
                true -> al_put(al_cdr(M), Nm, true);
                false -> al_cdr(M)
            end,
            xa_be_wasm_kconst_insts(Insts, al_wrap((I + 1)), N, Lvt, Dm, Uses, al_cons(Rm, Np))
    end.

%% Value table for the GC liveness analysis: non-pointer constants are retyped i64, so they get no shadow slot.
xa_be_wasm_kconst_valtbl(Names, Valtbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Valtbl;
        false ->
            xa_be_wasm_kconst_valtbl(
                al_cdr(Names),
                al_put(case (Valtbl =:= nil orelse Valtbl =:= []) of
                    true -> #{};
                    false -> Valtbl
                end, al_car(Names), [al_car(Names), "i64", nil])
            )
    end.

%% True when an l.alloc with size operand op-n takes the inline bump path, which spills only on its slow branch.
xa_be_wasm_alloc_imm_p(OpN) ->
    ((xa_air_v_op_tag(OpN) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(OpN) > 0) andalso
        (xa_air_v_op_arg1(OpN) =< 536870912)).

%% Sync set after instruction ins at across key k: spilling `xs` invalidates any different variable sharing a slot
%% with `xs` (including on inline `l.alloc` slow branches), adds `xs` on unconditional safepoints, scrubs on arena exit,
%% and kills redefined destinations.
xa_be_wasm_ssync_step(Ins, K, S, Across, Slots) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Xs = maps:get(K, Across, nil),
    S0 = case ((Xs =:= nil orelse Xs =:= []) orelse
        (Slots =:= nil orelse Slots =:= []) orelse
        (al_len(S) =:= 0)) of
        true -> S;
        false -> xa_be_wasm_ssync_kill_clob(maps:keys(S), S, Slots, xa_be_wasm_ssync_owners(Xs, Slots, #{}))
    end,
    S1 = case (Op =:= "h.arena.exit") of
        true -> xa_be_wasm_set_add_list(Xs, #{});
        false -> case ((Op =:= "l.alloc") andalso al_truthy(xa_be_wasm_alloc_imm_p(al_car(xa_air_inst_args(Ins))))) of
            true -> S0;
            false -> xa_be_wasm_set_add_list(Xs, S0)
        end
    end,
    xa_be_wasm_set_del_list(xa_be_wasm_dst_names(xa_air_inst_dsts(Ins), nil), S1).

%% Walk instructions i..n-1 of block bi from sync set s, returning the exit set; when skip is a map, also record at
%% each safepoint key the across names whose slot already matches (returns (exit-set . skip) then).
xa_be_wasm_ssync_insts(Insts, I, N, Bi, S, Across, Slots, Skip) ->
    case (I >= N) of
        true -> al_cons(S, Skip);
        false ->
            K = al_wrap((al_wrap((Bi * 100000)) + I)),
            Xs = maps:get(K, Across, nil),
            Skip1 = case ((Skip =:= nil orelse Skip =:= []) orelse (Xs =:= nil orelse Xs =:= [])) of
                true -> Skip;
                false -> al_put(Skip, K, xa_be_wasm_ssync_inter(Xs, S, #{}))
            end,
            xa_be_wasm_ssync_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Bi,
                xa_be_wasm_ssync_step(xa_air_v_inst_at(Insts, I), K, S, Across, Slots),
                Across,
                Slots,
                Skip1
            )
    end.

%% Set of the names in list ks that set map b holds.
xa_be_wasm_ssync_inter(Ks, B, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case al_null(maps:get(al_car(Ks), B, nil)) of
            true -> xa_be_wasm_ssync_inter(al_cdr(Ks), B, Acc);
            false -> xa_be_wasm_ssync_inter(al_cdr(Ks), B, al_put(Acc, al_car(Ks), true))
        end
    end.

%% Meet of the computed exit sets (outs entries are (set)) of predecessors ps: (found-p . intersection).
xa_be_wasm_ssync_meet(Ps, Outs, Found, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Found, Acc);
        false -> case al_null(maps:get(al_car(Ps), Outs, nil)) of
            true -> xa_be_wasm_ssync_meet(al_cdr(Ps), Outs, Found, Acc);
            false -> case (not al_truthy(Found)) of
                true -> xa_be_wasm_ssync_meet(al_cdr(Ps), Outs, true, al_car(maps:get(al_car(Ps), Outs, nil)));
                false -> xa_be_wasm_ssync_meet(
                    al_cdr(Ps),
                    Outs,
                    true,
                    xa_be_wasm_ssync_inter(maps:keys(Acc), al_car(maps:get(al_car(Ps), Outs, nil)), #{})
                )
            end
        end
    end.

%% Entry sync set of block bi, or nil while every predecessor is still unknown (optimistic top). The function
%% entry block and blocks without predecessors start empty; block parameters are rewritten by edge copies.
xa_be_wasm_ssync_in(Bi, Preds, Outs, Bparams) ->
    Ps = xa_be_wasm_mg_list(Preds, Bi),
    case ((Bi =:= 0) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> #{};
        false ->
            R = xa_be_wasm_ssync_meet(Ps, Outs, nil, nil),
            case al_truthy(al_car(R)) of
                true -> xa_be_wasm_set_del_list(maps:get(Bi, Bparams, nil), al_cdr(R));
                false -> nil
            end
    end.

%% Predecessor lists (block index -> list) from the per-block successor indices in infos.
xa_be_wasm_ssync_preds(Infos, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_be_wasm_ssync_preds(
                Infos,
                al_wrap((I + 1)),
                N,
                xa_be_wasm_gc_add_callers(al_nth(0, maps:get(I, Infos, nil)), I, M)
            )
    end.

%% One forward sweep over blocks i..n-1 recomputing exit sets (outs entries are (set)); returns (changed-p . outs).
%% Sets only shrink once known, so an unchanged size means an unchanged set.
xa_be_wasm_ssync_sweep(Blks, I, N, Preds, Bparams, Across, Slots, Outs, Changed) ->
    case (I >= N) of
        true -> al_cons(Changed, Outs);
        false ->
            S = xa_be_wasm_ssync_in(I, Preds, Outs, Bparams),
            case (S =:= nil orelse S =:= []) of
                true -> xa_be_wasm_ssync_sweep(Blks, al_wrap((I + 1)), N, Preds, Bparams, Across, Slots, Outs, Changed);
                false ->
                    Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
                    Out = al_car(xa_be_wasm_ssync_insts(Insts, 0, xa_air_v_ninsts(Insts), I, S, Across, Slots, nil)),
                    Old = maps:get(I, Outs, nil),
                    Same = ((not (Old =:= nil orelse Old =:= [])) andalso (al_len(al_car(Old)) =:= al_len(Out))),
                    xa_be_wasm_ssync_sweep(
                        Blks,
                        al_wrap((I + 1)),
                        N,
                        Preds,
                        Bparams,
                        Across,
                        Slots,
                        case al_truthy(Same) of
                            true -> Outs;
                            false -> al_put(Outs, I, [Out])
                        end,
                        case Changed of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not al_truthy(Same))
                        end
                    )
            end
    end.

%% Iterate sweeps to the greatest fixed point.
xa_be_wasm_ssync_fix(Blks, N, Preds, Bparams, Across, Slots, Outs) ->
    R = xa_be_wasm_ssync_sweep(Blks, 0, N, Preds, Bparams, Across, Slots, Outs, nil),
    case al_truthy(al_car(R)) of
        true -> xa_be_wasm_ssync_fix(Blks, N, Preds, Bparams, Across, Slots, al_cdr(R));
        false -> al_cdr(R)
    end.

%% Record the skip sets of blocks i..n-1 from the fixed point (a block whose entry stays unknown is unreachable).
xa_be_wasm_ssync_record(Blks, I, N, Preds, Bparams, Across, Slots, Outs, Skip) ->
    case (I >= N) of
        true -> Skip;
        false ->
            S = xa_be_wasm_ssync_in(I, Preds, Outs, Bparams),
            xa_be_wasm_ssync_record(
                Blks,
                al_wrap((I + 1)),
                N,
                Preds,
                Bparams,
                Across,
                Slots,
                Outs,
                case (S =:= nil orelse S =:= []) of
                    true -> Skip;
                    false ->
                        Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
                        al_cdr(xa_be_wasm_ssync_insts(Insts, 0, xa_air_v_ninsts(Insts), I, S, Across, Slots, Skip))
                end
            )
    end.

%% Map across key -> set of the names whose slot already matches their local at that safepoint (no spill needed).
xa_be_wasm_ssync_skip(Blks, Infos, N, Across, Bparams, Slots) ->
    case (al_len(Across) =:= 0) of
        true -> #{};
        false ->
            Preds = xa_be_wasm_ssync_preds(Infos, 0, N, #{}),
            Outs = xa_be_wasm_ssync_fix(Blks, N, Preds, Bparams, Across, Slots, #{}),
            xa_be_wasm_ssync_record(Blks, 0, N, Preds, Bparams, Across, Slots, Outs, #{})
    end.

%% Arithmetic, memory, and non-allocating string-print helpers the lowering calls.
xa_be_wasm_rt_helper_routines() ->
    [
        [
            routine,
            "rt_wasm_bswap64",
            [[x, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [a, i64, ['or', ['and', [shr, x, 8], 71777214294589695], [shl, ['and', x, 71777214294589695], 8]]],
                    [b, i64, ['or', ['and', [shr, a, 16], 281470681808895], [shl, ['and', a, 281470681808895], 16]]]
                ],
                [ret, ['or', [shr, b, 32], [shl, b, 32]]]
            ]
        ],
        [
            routine,
            "rt_wasm_umulh",
            [[a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [alo, i64, ['and', a, 4294967295]],
                    [ahi, i64, [shr, a, 32]],
                    [blo, i64, ['and', b, 4294967295]],
                    [bhi, i64, [shr, b, 32]],
                    [p0, i64, ['*', alo, blo]],
                    [p1, i64, ['*', alo, bhi]],
                    [p2, i64, ['*', ahi, blo]],
                    [p3, i64, ['*', ahi, bhi]],
                    [mid, i64, ['+', ['+', [shr, p0, 32], ['and', p1, 4294967295]], ['and', p2, 4294967295]]]
                ],
                [ret, ['+', ['+', ['+', p3, [shr, p1, 32]], [shr, p2, 32]], [shr, mid, 32]]]
            ]
        ],
        [
            routine,
            "rt_wasm_mulh",
            [[a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[h, i64, [call, "rt_wasm_umulh", a, b]]],
                ['if', ['<', a, 0], ['set!', h, ['-', h, b]]],
                ['if', ['<', b, 0], ['set!', h, ['-', h, a]]],
                [ret, h]
            ]
        ],
        [
            routine,
            "rt_wasm_alloc_fill",
            [[p, i64], [n, i64], [v, i64], [wbs, i64], [valp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [sz, i64, ['if', ['<=', n, 0], 8, ['and', ['+', n, 7], -8]]],
                    [i, i64, 8],
                    [tc, i64, ['tc-load', base]]
                ],
                [while, ['u<', i, sz], [store, i64, ['i64->ptr', ['+', p, i]], 0, v], ['set!', i, ['+', i, 8]]],
                [
                    'if',
                    ['and', ['!=', valp, 0], ['!=', ['and', v, 7], 0], ['!=', v, 7]],
                    [
                        'if',
                        [
                            'or',
                            [
                                'u>=',
                                ['-', p, [load, i64, ['i64->ptr', ['+', tc, 16]], 0]],
                                [load, i64, ['i64->ptr', ['+', tc, 32]], 0]
                            ],
                            ['!=', [load, i64, ['i64->ptr', ['+', tc, 65496]], 0], 0]
                        ],
                        [
                            progn,
                            ['set!', i, wbs],
                            [while, ['u<', i, sz], ['call-void', "rt_rem_slot", ['+', p, i], v], ['set!', i, ['+', i, 8]]]
                        ]
                    ]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_wasm_write_all",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[off, i64, 0]],
                [
                    while,
                    ['<', off, n],
                    [
                        'let',
                        [[rc, i64, [call, "rt_wasm_host_write", fd, ['+', buf, off], ['-', n, off]]]],
                        ['if', ['==', rc, -4], [continue], ['if', ['<=', rc, 0], [break], ['set!', off, ['+', off, rc]]]]
                    ]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_wasm_print_str_sp",
            [[fd, i64], [s, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[obj, i64, ['-', ['val->i64', s], 2]]],
                ['call-void', "rt_wasm_write_all", fd, ['+', obj, 16], [load, i64, ['i64->ptr', obj], 8]],
                ['call-void', "rt_wasm_write_all", fd, ['sym-addr', "rt_wasm_sp_nl"], 1],
                [ret]
            ]
        ],
        [
            routine,
            "rt_wasm_print_str_fd",
            [[fd, i64], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[obj, i64, ['-', ['val->i64', s], 2]]],
                ['call-void', "rt_wasm_write_all", fd, ['+', obj, 16], [load, i64, ['i64->ptr', obj], 8]],
                ['call-void', "rt_wasm_write_all", fd, ['+', ['sym-addr', "rt_wasm_sp_nl"], 1], 1],
                [ret, s]
            ]
        ],
        [
            routine,
            "rt_wasm_print_nl_fd",
            [[fd, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_wasm_write_all", fd, ['+', ['sym-addr', "rt_wasm_sp_nl"], 1], 1],
            [ret, [nil]]
        ]
    ].

%% Index of a callable by name (error when missing).
xa_be_wasm_fidx(Nm, Mc) ->
    Info = xa_be_wasm_fn_info(Nm, Mc),
    case (Info =:= nil orelse Info =:= []) of
        true -> error(("xa-be-wasm: missing function " ++ Nm));
        false -> al_nth(0, Info)
    end.

%% Hot-offset 64-bit load helper specs (single i64 base arg -> i64) for common Alien object/struct offsets.
xa_be_wasm_ld64_specs() ->
    [
        ["__wasm_ld64", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_o", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld64_m5", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_3", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_6", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_7", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_8", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_11", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_14", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_15", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_16", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_19", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_24", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld64_27", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld8", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld8_o", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st8", ["i64", "i64"], nil, [126, 126], nil],
        ["__wasm_st8_o", ["i64", "i64", "i64"], nil, [126, 126, 126], nil]
    ].

%% Outlined bounds-checked store, address-check, shadow-frame, and bump-alloc helper specs (placed at low indices < 128).
xa_be_wasm_compact_specs() ->
    xa_append_fast(
        xa_be_wasm_ld64_specs(),
        xa_append_fast(
            xa_be_wasm_diet_stub_specs(),
            [
                ["__wasm_st64", ["i64", "i64"], nil, [126, 126], nil],
                ["__wasm_st64_o", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
                ["__wasm_st64_8", ["i64", "i64"], nil, [126, 126], nil],
                ["__wasm_st64_16", ["i64", "i64"], nil, [126, 126], nil],
                ["__wasm_st64_24", ["i64", "i64"], nil, [126, 126], nil],
                ["__wasm_st64_32", ["i64", "i64"], nil, [126, 126], nil],
                ["__wasm_chk1", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk2", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk4", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk8", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk16", ["i64"], ["i32"], [126], [127]],
                ["__wasm_chk16_off", ["i64", "i64"], ["i32"], [126, 126], [127]],
                ["__wasm_pro", ["i32", "i32"], ["i32"], [127, 127], [127]],
                ["__wasm_pro_ng", ["i32", "i32"], ["i32"], [127, 127], [127]],
                ["__wasm_pro_v", ["i32", "i32"], nil, [127, 127], nil],
                ["__wasm_pro_v_ng", ["i32", "i32"], nil, [127, 127], nil],
                ["__wasm_pro0", nil, nil, nil, nil],
                ["__wasm_pro0_ng", nil, nil, nil, nil],
                ["__wasm_epi", nil, nil, nil, nil],
                ["__wasm_epi1", nil, nil, nil, nil],
                ["__wasm_try_alloc", ["i64"], ["i64"], [126], [126]],
                ["__wasm_alloc_hdr", ["i64", "i64"], ["i64"], [126, 126], [126]]
            ]
        )
    ).

%% Hand-written wasm stub specs: (name air-param-types air-rets wasm-params wasm-results).
xa_be_wasm_stub_specs() ->
    xa_append_fast(
        xa_be_wasm_compact_specs(),
        [
            ["rt_gc_entry", nil, nil, nil, nil],
            ["rt_call_clo", ["val", "i64", "ptr"], ["val"], [126, 126, 126], [126]],
            ["rt_call_clo_vec", ["val", "val"], ["val"], [126, 126], [126]],
            ["rt_sha256_blocks_shani", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
            ["rt_crc32c_hw", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
            ["rt_wasm_memory_size", nil, ["i64"], nil, [126]],
            ["rt_wasm_memory_grow", ["i64"], ["i64"], [126], [126]],
            ["rt_wasm_host_write", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
            ["rt_wasm_host_read", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
            ["rt_wasm_host_exit", ["i64"], nil, [126], nil],
            ["rt_wasm_clock_ns", ["i64"], ["i64"], [126], [126]],
            ["rt_wasm_wall_ns", nil, ["i64"], nil, [126]],
            ["rt_sb_longjmp", ["i64"], nil, [126], nil],
            [
                "rt_jit_invoke_tramp",
                ["i64", "i64", "i64", "i64", "i64", "i64", "i64"],
                ["val"],
                [126, 126, 126, 126, 126, 126, 126],
                [126]
            ],
            ["rt_clone_thread", ["i64", "i64", "i64", "i64"], ["i64"], [126, 126, 126, 126], [126]],
            ["rt_lib_run_init_on_tc", ["i64"], ["i64"], [126], [126]],
            ["rt_wasm_oob_trap", nil, nil, nil, nil],
            ["rt_wasm_stack_trap", nil, nil, nil, nil],
            ["rt_wasm_reset_state", nil, nil, nil, nil],
            [
                "rt_wasm_restore_state",
                ["i64", "i64", "i64", "i64", "i64", "i64"],
                nil,
                [126, 126, 126, 126, 126, 126],
                nil
            ],
            ["rt_wasm_host_return", nil, nil, nil, nil],
            ["rt_wasm_sync_memlim", nil, nil, nil, nil]
        ]
    ).

%% Append bytes [lsrc, lsrc+ln) into a capped linear-memory buffer whose i32 length lives at len-addr, optionally NUL-terminating.
xa_be_wasm_buf_append(Buf, Cap, LenAddr, Lsrc, Ln, Lt, NulTermP, Acc) ->
    Base = xa_be_wasm_asm(
        Acc,
        [i32(Cap), i32(LenAddr), mem(40, 2, 0), op(107), lget(Ln), op(167), ltee(Lt), i32(Cap), i32(LenAddr), mem(40, 2, 0), op(107), lget(Lt), op(73), select(), lset(Lt), i32(Buf), i32(LenAddr), mem(40, 2, 0), op(106), lget(Lsrc), op(167), lget(Lt), mcopy(), i32(LenAddr), i32(LenAddr), mem(40, 2, 0), lget(Lt), op(106)]
    ),
    case al_truthy(NulTermP) of
        true -> xa_be_wasm_asm(Base, [ltee(Lt), mem(54, 2, 0), i32(Buf), lget(Lt), op(106), i32(0), mem(58, 0, 0)]);
        false -> xa_obj_wasm_mem(54, 2, 0, Base)
    end.

%% Append bytes copying [src, src+n) (i64 locals) to the last-error buffer (capped at 4095, NUL-terminated)
%% and mark `g_inited = 3` when initialized so pure-leaf fast paths detect dirty `lasterr` without a linear-memory load.
xa_be_wasm_lasterr_append(Lsrc, Ln, Lt, Mc, Acc) ->
    xa_be_wasm_asm(
        xa_be_wasm_buf_append(
            xa_be_wasm_lasterr(Mc),
            4095,
            (xa_be_wasm_scratch(Mc) + 24),
            Lsrc,
            Ln,
            Lt,
            true,
            Acc
        ),
        [gget(xa_be_wasm_g_inited()), i32(2), op(70), nil, i32(3), gset(xa_be_wasm_g_inited()), end_()]
    ).

%% Load the table index only after checking the untagged closure address.
xa_be_wasm_load_clo_index(Clo, Fx, Mc, Acc) ->
    xa_be_wasm_asm(
        Acc,
        [lget(Clo), i64(-8), op(131), xa_be_wasm_chk_addr(16, Fx, Mc), mem(41, 3, 8), op(167)]
    ).

%% Dispatch apply's vector through a counted, non-moving copy of its argument values.
xa_be_wasm_call_vector_body(Mc) ->
    Fx = xa_be_wasm_gen_fx(2, 1030),
    Vec = maps:get("ti", Fx, nil),
    Argc = maps:get("ti2", Fx, nil),
    [
        xa_be_wasm_gen_locals(),
        xa_be_wasm_asm(
            nil,
            [lget(0), i64(7), op(131), i64(4), op(82), trap_if("rt_err_notfn", Mc), lget(1), i64(7), op(131), i64(5), op(82), trap_if("rt_err_not_vec", Mc), lget(1), i64(5), op(125), xa_be_wasm_chk_addr(16, Fx, Mc), ltee(Vec), mem(41, 3, 0), i64(248), op(131), i64(104), op(82), trap_if("rt_err_not_vec", Mc), lget(Vec), mem(41, 3, 8), ltee(maps:get("tb", Fx, nil)), i64(1030), op(86), trap_if("rt_prim_oob", Mc), lget(maps:get("tb", Fx, nil)), op(167), lset(Argc), lget(Vec), op(173), i64(4080), op(125), lget(maps:get("tb", Fx, nil)), i64(3), op(134), op(124), gget(xa_be_wasm_g_memlim()), op(86), xa_be_wasm_oob_br(), xa_be_wasm_pro(Fx, Mc), lget(maps:get("tsb", Fx, nil)), lget(Vec), i32(16), op(106), lget(Argc), i32(3), op(116), mcopy(), lget(0), lget(maps:get("tsb", Fx, nil)), lget(Argc), xa_be_wasm_load_clo_index(0, Fx, Mc), icall(xa_be_wasm_clo_type()), xa_be_wasm_epi(Fx, Mc)]
        )
    ].

%% Emit a WASI preview1 fd_write/fd_read call using one ciovec at scratch+16 and nwritten/nread at scratch+32.
xa_be_wasm_wasi_fd_io(Scr, WasiFn, Mc, Pre) ->
    [
        [127],
        xa_be_wasm_asm(
            Pre,
            [i32((Scr + 16)), lget(1), op(167), mem(54, 2, 0), i32((Scr + 20)), lget(2), op(167), mem(54, 2, 0), lget(0), op(167), i32((Scr + 16)), i32(1), i32((Scr + 32)), call_fn(WasiFn, Mc), ltee(3), nil, i64(0), lget(3), op(173), op(125), else_(), i32((Scr + 32)), mem(53, 2, 0), end_()]
        )
    ].

%% Refresh the checked-access memory limit global and its per-width limits from the current page count (top of
%% stack: i64 pages).
xa_be_wasm_sync_memlim(Acc) ->
    xa_be_wasm_sync_lims(
        [1, 2, 4, 8, 16],
        xa_be_wasm_asm(Acc, [i64(16), op(134), i64(4096), op(125), gset(xa_be_wasm_g_memlim())])
    ).

%% Set each per-width limit global of widths nbs to $memlim4k - nb.
xa_be_wasm_sync_lims(Nbs, Acc) ->
    case (Nbs =:= nil orelse Nbs =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_sync_lims(
                al_cdr(Nbs),
                xa_be_wasm_asm(
                    Acc,
                    [gget(xa_be_wasm_g_memlim()), i64(al_car(Nbs)), op(125), gset(xa_be_wasm_g_lim(al_car(Nbs)))]
                )
            )
    end.

%% Build the wasm body (reversed) of a handwritten runtime intrinsic; returns (locals body-rev).
xa_be_wasm_stub_body(Nm, Mc) ->
    Wasi = maps:get("wasi", Mc, nil),
    Scr = xa_be_wasm_scratch(Mc),
    xa_be_wasm_str_case(
        Nm,
        [("rt_gc_entry")([nil, xa_obj_wasm_call(xa_be_wasm_fidx("rt_gc_run", Mc), nil)]), ("rt_call_clo")([
            [126],
            xa_be_wasm_asm(
                nil,
                [lget(0), i64(7), op(131), i64(4), op(82), trap_if("rt_err_notfn", Mc), lget(0), lget(2), op(167), lget(1), op(167), xa_be_wasm_load_clo_index(0, al_put(#{}, "ta", 3), Mc), ricall(xa_be_wasm_clo_type(), Mc)]
            )
        ]), ("rt_call_clo_vec")(xa_be_wasm_call_vector_body(Mc)), (("rt_sha256_blocks_shani")("rt_sb_longjmp", "rt_jit_invoke_tramp", "rt_lib_run_init_on_tc"))([nil, xa_obj_wasm_unreachable(nil)]), ("rt_crc32c_hw")([nil, xa_obj_wasm_i64_const(0, nil)]), ("rt_clone_thread")([nil, xa_obj_wasm_i64_const(-38, nil)]), ("rt_wasm_memory_size")([[126], xa_be_wasm_asm(nil, [msize(), op(173), ltee(0), xa_be_wasm_sync_memlim(), lget(0)])]), ("rt_wasm_memory_grow")([
            [127],
            xa_be_wasm_asm(
                nil,
                [lget(0), i64(65536), op(86), nil, i64(-1), ret(), end_(), lget(0), op(167), mgrow(), ltee(1), i32(-1), op(71), nil, msize(), op(173), xa_be_wasm_sync_memlim(), end_(), lget(1), op(172)]
            )
        ]), ("rt_wasm_host_write")(begin
            Pre = xa_be_wasm_asm(nil, [lget(0), i64(2), op(81), nil, xa_be_wasm_lasterr_append(1, 2, 3, Mc), end_()]),
            case al_truthy(Wasi) of
                true -> xa_be_wasm_wasi_fd_io(Scr, "wasi_fd_write", Mc, Pre);
                false ->
                    [
                        [127],
                        xa_be_wasm_asm(
                            Pre,
                            [lget(0), i64(1), op(81), lget(0), i64(2), op(81), op(114), op(69), nil, i64(-9), ret(), end_(), xa_be_wasm_buf_append(xa_be_wasm_outbuf(Mc), xa_be_wasm_outbuf_cap(Mc), Scr, 1, 2, 3, nil), lget(2)]
                        )
                    ]
            end
        end), ("rt_wasm_host_read")(case al_truthy(Wasi) of
            true -> xa_be_wasm_wasi_fd_io(Scr, "wasi_fd_read", Mc, nil);
            false -> [nil, xa_obj_wasm_i64_const(0, nil)]
        end), ("rt_wasm_host_exit")(case (al_truthy(Wasi) andalso (not al_truthy(maps:get("lib-p", Mc, nil)))) of
            true -> [nil, xa_be_wasm_asm(nil, [lget(0), op(167), call_fn("wasi_proc_exit", Mc), unreach()])];
            false -> [nil, xa_be_wasm_asm(nil, [i32((Scr + 8)), lget(0), mem(55, 3, 0), xa_be_wasm_exit_throw(Mc)])]
        end), ("rt_wasm_clock_ns")(case al_truthy(Wasi) of
            true ->
                [
                    nil,
                    xa_be_wasm_asm(
                        nil,
                        [lget(0), i64(3), op(86), nil, i32(1), else_(), lget(0), op(167), end_(), i64(1), i32((Scr + 48)), call_fn("wasi_clock_time_get", Mc), nil, i64(-5), else_(), i32((Scr + 48)), mem(41, 3, 0), end_()]
                    )
                ];
            false ->
                [
                    nil,
                    xa_be_wasm_asm(
                        nil,
                        [i32((Scr + 48)), i32((Scr + 48)), mem(41, 3, 0), i64(1000), op(124), mem(55, 3, 0), i32((Scr + 48)), mem(41, 3, 0)]
                    )
                ]
        end), ("rt_wasm_wall_ns")([
            nil,
            case al_truthy(Wasi) of
                true ->
                    xa_be_wasm_asm(
                        nil,
                        [i32(0), i64(1), i32((Scr + 48)), call_fn("wasi_clock_time_get", Mc), nil, i64(-5), else_(), i32((Scr + 48)), mem(41, 3, 0), end_()]
                    );
                false -> xa_obj_wasm_i64_const(-5, nil)
            end
        ]), ("rt_wasm_oob_trap")([nil, xa_be_wasm_fatal_stub_body("rt_wasm_msg_oob", al_len(xa_be_wasm_msg_oob()), Mc)]), ("rt_wasm_stack_trap")([nil, xa_be_wasm_fatal_stub_body("rt_wasm_msg_stk", al_len(xa_be_wasm_msg_stk()), Mc)]), ("rt_wasm_reset_state")([[127, 127], xa_be_wasm_reset_state_body(Mc)]), ("rt_wasm_restore_state")([[127], xa_be_wasm_restore_state_body(Mc)]), ("rt_wasm_host_return")([[127, 127], xa_be_wasm_host_return_body(Mc)]), ("rt_wasm_sync_memlim")([
            [126],
            xa_be_wasm_asm(
                nil,
                [msize(), op(173), i64(16), op(134), i64(4096), op(125), ltee(0), gget(xa_be_wasm_g_memlim()), op(82), nil, lget(0), gset(xa_be_wasm_g_memlim()), xa_be_wasm_sync_lims([1, 2, 4, 8, 16]), end_()]
            )
        ]), else_(xa_be_wasm_compact_stub_body(Nm, Mc))]
    ).

%% Body of an outlined bounds-checked address check `(addr: i64) -> i32` for width nb (1/2/4/8/16).
xa_be_wasm_chk_body(Nb, Mc) ->
    [
        nil,
        xa_be_wasm_asm(
            nil,
            [lget(0), i64(4096), op(125), gget(xa_be_wasm_g_lim(Nb)), op(86), trap_if("rt_wasm_oob_trap", Mc), lget(0), op(167)]
        )
    ].

%% Body of an outlined bounds-checked 64-bit load at constant offset `off` `(base: i64) -> i64`.
xa_be_wasm_ld64_k_body(Off, Mc) ->
    [
        [126],
        xa_be_wasm_asm(
            nil,
            [lget(0), i64((Off - 4096)), op(124), ltee(1), gget(xa_be_wasm_g_lim(8)), op(86), trap_if("rt_wasm_oob_trap", Mc), lget(1), op(167), mem(41, 3, 4096)]
        )
    ].

%% Body of an outlined bounds-checked 64-bit store at constant offset `off` `(base: i64, val: i64) -> ()`.
xa_be_wasm_st64_k_body(Off, Mc) ->
    [
        [126],
        xa_be_wasm_asm(
            nil,
            [lget(0), i64((Off - 4096)), op(124), ltee(2), gget(xa_be_wasm_g_lim(8)), op(86), trap_if("rt_wasm_oob_trap", Mc), lget(2), op(167), lget(1), mem(55, 3, 4096)]
        )
    ].

%% Body of an outlined shadow-stack frame prologue `(rb: i32, n: i32) -> i32` (or void when `void-p`) computing `tot = rb + 8*(n+2)`.
xa_be_wasm_pro_body(Ng, VoidP, Mc) ->
    Lim = case al_truthy(Ng) of
        true -> xa_be_wasm_shadow_lo_mc(Mc);
        false -> xa_be_wasm_shadow_soft_mc(Mc)
    end,
    Err = case (al_truthy(Ng) orelse al_null(xa_be_wasm_fn_info("rt_sb_stack_err", Mc))) of
        true -> "rt_wasm_stack_trap";
        false -> "rt_sb_stack_err"
    end,
    Core = xa_be_wasm_asm(
        nil,
        [gget(xa_be_wasm_g_ssp()), lget(1), i32(3), op(116), ltee(4), lget(0), op(106), i32(16), op(106), op(173), op(125), ltee(2), i64(Lim), op(83), trap_if(Err, Mc), lget(2), op(167), lget(0), op(106), ltee(3), lget(4), op(106), ltee(5), gget(xa_be_wasm_g_fp()), mem(55, 3, 8), lget(5), lget(1), op(173), mem(55, 3, 0), xa_be_wasm_pro_zero_slots(3, 1, 4), lget(5), i32(8), op(106), op(173), gset(xa_be_wasm_g_fp()), lget(2), gset(xa_be_wasm_g_ssp()), xa_be_wasm_set_tsb_opt(3, Mc)]
    ),
    [
        [126, 127, 127, 127],
        case al_truthy(VoidP) of
            true -> Core;
            false -> xa_obj_wasm_local_get(3, Core)
        end
    ].

%% Body of an outlined 16-byte shadow-stack frame prologue `() -> ()` (strictly for framed N=0, R=0, tot=16 fns).
xa_be_wasm_pro0_body(Ng, Mc) ->
    Lim = case al_truthy(Ng) of
        true -> xa_be_wasm_shadow_lo_mc(Mc);
        false -> xa_be_wasm_shadow_soft_mc(Mc)
    end,
    Err = case (al_truthy(Ng) orelse al_null(xa_be_wasm_fn_info("rt_sb_stack_err", Mc))) of
        true -> "rt_wasm_stack_trap";
        false -> "rt_sb_stack_err"
    end,
    [
        [126, 127],
        xa_be_wasm_asm(
            nil,
            [gget(xa_be_wasm_g_ssp()), i64(16), op(125), ltee(0), i64(Lim), op(83), trap_if(Err, Mc), lget(0), op(167), ltee(1), gget(xa_be_wasm_g_fp()), mem(55, 3, 8), lget(1), i64(0), mem(55, 3, 0), lget(1), i32(8), op(106), op(173), gset(xa_be_wasm_g_fp()), lget(0), gset(xa_be_wasm_g_ssp())]
        )
    ].

%% Bodies of outlined memory, shadow-frame, and bump-allocator helper stubs.
xa_be_wasm_compact_stub_body(Nm, Mc) ->
    xa_be_wasm_str_case(
        Nm,
        [("__wasm_ld64")(xa_be_wasm_ld64_k_body(0, Mc)), ("__wasm_ld64_o")(xa_be_wasm_ld_o_body(8, 41, 3, Mc)), ("__wasm_ld64_m5")(xa_be_wasm_ld64_k_body(-5, Mc)), ("__wasm_ld64_3")(xa_be_wasm_ld64_k_body(3, Mc)), ("__wasm_ld64_6")(xa_be_wasm_ld64_k_body(6, Mc)), ("__wasm_ld64_7")(xa_be_wasm_ld64_k_body(7, Mc)), ("__wasm_ld64_8")(xa_be_wasm_ld64_k_body(8, Mc)), ("__wasm_ld64_11")(xa_be_wasm_ld64_k_body(11, Mc)), ("__wasm_ld64_14")(xa_be_wasm_ld64_k_body(14, Mc)), ("__wasm_ld64_15")(xa_be_wasm_ld64_k_body(15, Mc)), ("__wasm_ld64_16")(xa_be_wasm_ld64_k_body(16, Mc)), ("__wasm_ld64_19")(xa_be_wasm_ld64_k_body(19, Mc)), ("__wasm_ld64_24")(xa_be_wasm_ld64_k_body(24, Mc)), ("__wasm_ld64_27")(xa_be_wasm_ld64_k_body(27, Mc)), ("__wasm_ld8")(xa_be_wasm_ld_k_body(0, 1, 48, 0, Mc)), ("__wasm_ld8_o")(xa_be_wasm_ld_o_body(1, 48, 0, Mc)), ("__wasm_st8")(xa_be_wasm_st_k_body(0, 1, 60, 0, Mc)), ("__wasm_st8_o")(xa_be_wasm_st_o_body(1, 60, 0, Mc)), ("__wasm_st64")(xa_be_wasm_st64_k_body(0, Mc)), ("__wasm_st64_o")(xa_be_wasm_st_o_body(8, 55, 3, Mc)), ("__wasm_st64_8")(xa_be_wasm_st64_k_body(8, Mc)), ("__wasm_st64_16")(xa_be_wasm_st64_k_body(16, Mc)), ("__wasm_st64_24")(xa_be_wasm_st64_k_body(24, Mc)), ("__wasm_st64_32")(xa_be_wasm_st64_k_body(32, Mc)), ("__wasm_chk1")(xa_be_wasm_chk_body(1, Mc)), ("__wasm_chk2")(xa_be_wasm_chk_body(2, Mc)), ("__wasm_chk4")(xa_be_wasm_chk_body(4, Mc)), ("__wasm_chk8")(xa_be_wasm_chk_body(8, Mc)), ("__wasm_chk16")(xa_be_wasm_chk_body(16, Mc)), ("__wasm_chk16_off")([
            nil,
            xa_be_wasm_asm(
                nil,
                [lget(0), lget(1), op(125), gget(xa_be_wasm_g_lim(16)), op(86), trap_if("rt_wasm_oob_trap", Mc), lget(0), op(167)]
            )
        ]), ("__wasm_pro")(xa_be_wasm_pro_body(nil, nil, Mc)), ("__wasm_pro_ng")(xa_be_wasm_pro_body(true, nil, Mc)), ("__wasm_pro_v")(xa_be_wasm_pro_body(nil, true, Mc)), ("__wasm_pro_v_ng")(xa_be_wasm_pro_body(true, true, Mc)), ("__wasm_pro0")(xa_be_wasm_pro0_body(nil, Mc)), ("__wasm_pro0_ng")(xa_be_wasm_pro0_body(true, Mc)), ("__wasm_epi")([
            [126, 127],
            xa_be_wasm_asm(
                nil,
                [gget(xa_be_wasm_g_fp()), ltee(0), op(167), mem(41, 3, 0), gset(xa_be_wasm_g_fp()), lget(0), i64(8), op(124), gset(xa_be_wasm_g_ssp()), xa_be_wasm_sync_tsb_opt(1, Mc)]
            )
        ]), ("__wasm_epi1")([
            [126, 127],
            xa_be_wasm_asm(
                nil,
                [i32(1), gset(xa_be_wasm_g_mvn()), gget(xa_be_wasm_g_fp()), ltee(0), op(167), mem(41, 3, 0), gset(xa_be_wasm_g_fp()), lget(0), i64(8), op(124), gset(xa_be_wasm_g_ssp()), xa_be_wasm_sync_tsb_opt(1, Mc)]
            )
        ]), ("__wasm_try_alloc")([
            [126],
            xa_be_wasm_asm(
                nil,
                [gget(xa_be_wasm_g_hp()), lget(0), op(124), ltee(1), gget(xa_be_wasm_g_hp()), op(90), lget(1), gget(xa_be_wasm_g_hl()), op(88), op(113), gget(xa_be_wasm_g_gc_stress()), op(69), op(113), nil, gget(xa_be_wasm_g_hp()), lget(1), gset(xa_be_wasm_g_hp()), else_(), i64(0), end_()]
            )
        ]), ("__wasm_alloc_hdr")([
            [126],
            xa_be_wasm_asm(
                nil,
                [lget(0), call_fn("__wasm_try_alloc", Mc), ltee(2), op(80), nil, lget(0), call_fn("rt_alloc_slow", Mc), lset(2), end_(), lget(2), op(167), lget(1), mem(55, 3, 0), lget(2)]
            )
        ]), else_(xa_be_wasm_diet_stub_body(Nm, Mc))]
    ).

%% Report a fatal runtime error from the static message at data label lbl (n bytes) without touching the shadow stack:
%% write it to stderr (also the last-error buffer of export-c callers), then leave through rt_wasm_host_exit (WASI
%% proc_exit in a standalone WASI module, else the exit tag that export-c wrappers and the entry point catch).
xa_be_wasm_fatal_stub_body(Lbl, N, Mc) ->
    _Th1 = nil,
    _Th2 = xa_obj_wasm_i64_const(2, _Th1),
    _Th3 = xa_be_wasm_addr64(Lbl, 0, _Th2),
    _Th4 = xa_obj_wasm_i64_const(N, _Th3),
    _Th5 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_write", Mc), _Th4),
    _Th6 = xa_obj_wasm_drop(_Th5),
    _Th7 = xa_obj_wasm_i64_const(1, _Th6),
    _Th8 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_exit", Mc), _Th7),
    xa_obj_wasm_unreachable(_Th8).

%% Unwind any saved wasm32 fresh-arena snapshots below $ssp (TC[70088]), then unwind with-arena depth to tgt.
%% Omitted when closed-world analysis proves the module never enters an arena.
xa_be_wasm_unwind_arena_to(Tgt, Mc, Acc) ->
    Caps = maps:get("caps", Mc, nil),
    case ((not (Caps =:= nil orelse Caps =:= [])) andalso al_null(maps:get("uses-arena", Caps, nil))) of
        true -> Acc;
        false ->
            Uw = xa_be_wasm_fn_info("rt_w2p_wasm_arena_unwind", Mc),
            A0 = case (Uw =:= nil orelse Uw =:= []) of
                true -> Acc;
                false ->
                    xa_be_wasm_asm(
                        Acc,
                        [i32(xa_be_wasm_tc_arena_save()), mem(41, 3, 0), i64(0), op(82), nil, gget(xa_be_wasm_g_ssp()), call(al_nth(0, Uw)), end_()]
                    )
            end,
            _Th1 = A0,
            _Th2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_arena_depth(), _Th1),
            _Th3 = xa_obj_wasm_mem(41, 3, 0, _Th2),
            _Th4 = xa_be_wasm_acc_append(Tgt, _Th3),
            _Th5 = xa_obj_wasm_op(82, _Th4),
            _Th6 = xa_obj_wasm_if(64, _Th5),
            _Th7 = xa_be_wasm_acc_append(Tgt, _Th6),
            _Th8 = xa_obj_wasm_i64_const(1, _Th7),
            _Th9 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_arena_unwind_to_depth", Mc), _Th8),
            xa_obj_wasm_end(_Th9)
    end.

%% Release FFI cleanup buffers down to the list head pushed by the reversed fragment tgt, calling rt_ffi_cleanup_unwind
%% only when it differs from TC[70064] and the module can allocate FFI cleanup buffers.
xa_be_wasm_unwind_ffi_to(Tgt, Mc, Acc) ->
    Caps = maps:get("caps", Mc, nil),
    case ((not (Caps =:= nil orelse Caps =:= [])) andalso
        al_null(maps:get("uses-ffi-cleanup", Caps, nil))) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_ffi_top(), _Th1),
            _Th3 = xa_obj_wasm_mem(41, 3, 0, _Th2),
            _Th4 = xa_be_wasm_acc_append(Tgt, _Th3),
            _Th5 = xa_obj_wasm_op(82, _Th4),
            _Th6 = xa_obj_wasm_if(64, _Th5),
            _Th7 = xa_be_wasm_acc_append(Tgt, _Th6),
            _Th8 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_cleanup_unwind", Mc), _Th7),
            xa_obj_wasm_end(_Th8)
    end.

%% Store the i64 pushed by the reversed fragment tgt as the c-str scratch arena top (TC[70080]); no-op in MCU mode.
xa_be_wasm_set_cstr_top(Tgt, Mc, Acc) ->
    case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = xa_obj_wasm_i32_const(xa_be_wasm_tc_cstr_top(), _Th1),
            _Th3 = xa_be_wasm_acc_append(Tgt, _Th2),
            xa_obj_wasm_mem(55, 3, 0, _Th3)
    end.

%% Body of rt_wasm_restore_state(ssp fp ad fc cs ir): reinstate the activation state an export-c wrapper or the entry
%% point saved on entry, releasing the arenas and FFI buffers the activation left behind.
xa_be_wasm_restore_state_body(Mc) ->
    xa_be_wasm_asm(
        nil,
        [lget(0), gset(xa_be_wasm_g_ssp()), lget(1), gset(xa_be_wasm_g_fp()), xa_be_wasm_sync_tsb_from_fp(6), xa_be_wasm_unwind_arena_to(xa_obj_wasm_local_get(2, nil), Mc), xa_be_wasm_unwind_ffi_to(xa_obj_wasm_local_get(3, nil), Mc), xa_be_wasm_set_cstr_top(xa_obj_wasm_local_get(4, nil), Mc), lget(5), gset(xa_be_wasm_g_imp_rec())]
    ).

%% Load the innermost host import record into local 0 and restore $ssp, $fp, $g_tsb, arena depth, FFI cleanup head, and c-str top.
xa_be_wasm_restore_imp_rec(Mc, Acc) ->
    Rec = xa_obj_wasm_local_get(0, nil),
    xa_be_wasm_asm(
        Acc,
        [gget(xa_be_wasm_g_imp_rec()), op(167), lset(0), lget(0), op(173), gset(xa_be_wasm_g_ssp()), lget(0), mem(41, 3, 8), gset(xa_be_wasm_g_fp()), xa_be_wasm_sync_tsb_from_fp(1), xa_be_wasm_unwind_arena_to(xa_obj_wasm_mem(41, 3, 16, Rec), Mc), xa_be_wasm_unwind_ffi_to(xa_obj_wasm_mem(41, 3, 24, Rec), Mc), xa_be_wasm_set_cstr_top(xa_obj_wasm_mem(41, 3, 32, Rec), Mc)]
    ).

%% Body of rt_wasm_host_return: pop the host import record at $imp_rec once the import returned, restoring the caller's
%% $ssp, $fp and in-wasm flag and unwinding arena or FFI state a nested export left behind if the host caught its trap
%% (the import result stays on the caller's operand stack). $fp is back on the caller's live frame before the unwind
%% routines run (a collection they trigger walks that chain), and the record stays reserved until its fields are read.
xa_be_wasm_host_return_body(Mc) ->
    xa_be_wasm_asm(
        nil,
        [call_fn("rt_wasm_sync_memlim", Mc), xa_be_wasm_restore_imp_rec(Mc), lget(0), mem(41, 3, 40), op(167), gset(xa_be_wasm_g_act()), lget(0), mem(41, 3, 0), gset(xa_be_wasm_g_imp_rec()), lget(0), op(173), i64(xa_be_wasm_host_rec_size()), op(124), gset(xa_be_wasm_g_ssp())]
    ).

%% Poison any busy R1 library handles (TC+73704 != 0) when the module links rt_ffi_handle_poison_busy.
xa_be_wasm_poison_busy_handles(Mc, Acc) ->
    Info = xa_be_wasm_fn_info("rt_ffi_handle_poison_busy", Mc),
    case (Info =:= nil orelse Info =:= []) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = xa_obj_wasm_i32_const(al_wrap((xa_be_wasm_tc_base() + 73704)), _Th1),
            _Th3 = xa_obj_wasm_mem(41, 3, 0, _Th2),
            _Th4 = xa_obj_wasm_i64_const(0, _Th3),
            _Th5 = xa_obj_wasm_op(82, _Th4),
            _Th6 = xa_obj_wasm_if(64, _Th5),
            _Th7 = xa_obj_wasm_call(al_nth(0, Info), _Th6),
            xa_obj_wasm_end(_Th7)
    end.

%% Body of rt_wasm_reset_state, run when a host entry finds the in-wasm flag still set (an uncatchable trap killed the
%% previous activation): with no suspended host import return to the idle baseline, else roll back to the innermost
%% import record, whose caller may still be live. Poisons any busy R1 handles and clears the flag.
xa_be_wasm_reset_state_body(Mc) ->
    Zero = xa_obj_wasm_i64_const(0, nil),
    xa_be_wasm_asm(
        nil,
        [gget(xa_be_wasm_g_imp_rec()), op(80), nil, i64(xa_be_wasm_shadow_hi(Mc)), gset(xa_be_wasm_g_ssp()), i64(0), gset(xa_be_wasm_g_fp()), i32(0), gset(xa_be_wasm_g_tsb()), xa_be_wasm_unwind_arena_to(Zero, Mc), xa_be_wasm_unwind_ffi_to(Zero, Mc), xa_be_wasm_set_cstr_top(Zero, Mc), else_(), xa_be_wasm_restore_imp_rec(Mc), end_(), xa_be_wasm_poison_busy_handles(Mc), i32(0), gset(xa_be_wasm_g_act())]
    ).

%% Root a variadic tail handoff before calling code that can allocate or enter another closure.
xa_be_wasm_thunk_var(Info, Rvt, Mc, Acc) ->
    Fx = xa_be_wasm_gen_fx(3, 1024),
    xa_be_wasm_asm(
        Acc,
        [lget(1), xa_be_wasm_addr32("rt_wasm_tail_argv", 0), op(70), nil, xa_be_wasm_pro(Fx, Mc), lget(maps:get("tsb", Fx, nil)), lget(1), lget(2), i32(3), op(116), mcopy(), lget(2), op(173), lget(maps:get("tsb", Fx, nil)), op(173), call(al_nth(0, Info)), xa_be_wasm_epi(Fx, Mc), else_(), lget(2), op(173), lget(1), op(173), call(al_nth(0, Info)), end_()]
    ).

%% Build the closure-entry thunk (env i64, argv i32, argc i32) -> i64 for callable `nm`.
xa_be_wasm_thunk_body(Nm, Mc) ->
    Info = xa_be_wasm_fn_info(Nm, Mc),
    Ptys = al_nth(1, Info),
    N = xa_list_len(Ptys),
    Rvt = xa_be_wasm_info_rvt(Info),
    case al_truthy(xa_be_wasm_variadic_p(Nm, Mc)) of
        true ->
            A = xa_be_wasm_asm(nil, [lget(0), gset(xa_be_wasm_g_clo()), xa_be_wasm_thunk_var(Info, Rvt, Mc)]),
            xa_be_wasm_thunk_ret(Rvt, A);
        false ->
            A0 = xa_be_wasm_asm(
                nil,
                [lget(2), i32(N), op(71), nil, lget(0), lget(2), op(173), call_fn("rt_err_arity_clo", Mc), unreach(), end_(), lget(0), gset(xa_be_wasm_g_clo())]
            ),
            A1 = xa_be_wasm_thunk_args(Ptys, 0, A0),
            case ((not al_truthy(al_nth(4, Info))) andalso
                (not (Rvt =:= nil orelse Rvt =:= [])) andalso
                (Rvt =:= 126)) of
                true -> xa_be_wasm_rcall(al_nth(0, Info), Mc, A1);
                false -> xa_be_wasm_thunk_ret(Rvt, xa_be_wasm_call_legacy(Info, xa_obj_wasm_call(al_nth(0, Info), A1)))
            end
    end.

%% Load thunk arguments argv[i] converted to the callee's parameter valtypes.
xa_be_wasm_thunk_args(Ptys, I, Acc) ->
    case (Ptys =:= nil orelse Ptys =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_thunk_args(
                al_cdr(Ptys),
                al_wrap((I + 1)),
                xa_be_wasm_conv(
                    126,
                    xa_be_wasm_vt(al_car(Ptys)),
                    xa_obj_wasm_mem(41, 3, al_wrap((8 * I)), xa_obj_wasm_local_get(1, Acc))
                )
            )
    end.

%% Convert a thunk callee's primary result to the uniform i64 result.
xa_be_wasm_thunk_ret(Rvt, Acc) ->
    case (Rvt =:= nil orelse Rvt =:= []) of
        true -> _Th1 = Acc,
        _Th2 = xa_obj_wasm_i32_const(1, _Th1),
        _Th3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), _Th2),
        xa_obj_wasm_i64_const(7, _Th3);
        false -> xa_be_wasm_conv(Rvt, 126, Acc)
    end.

%% The exchange starts at 4 MiB and grows from the linear-memory tail shared with mmap. The configured
%% instance limit (default 256 MiB, up to 4 GiB) includes runtime/heap, static data, and headers.
%% Hosts must refresh views after growth and normalize exported i32 pointers with `>>> 0`.
%% Allocate contiguous, non-moving FFI blocks and return 0 if no range can satisfy a request.
xa_be_wasm_rt_ffi_routines() ->
    [
        [
            routine,
            "rt_wasm_ffi_take",
            [[h, i64], [sz, i64], [avail, i64], [link, i64], [next, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['u>', avail, sz],
                [
                    'let',
                    [['rem', i64, ['+', h, sz]]],
                    [store, i64, ['i64->ptr', 'rem'], 0, next],
                    [store, i64, ['i64->ptr', 'rem'], 8, ['-', avail, sz]],
                    [store, i64, ['i64->ptr', link], 0, 'rem']
                ],
                [store, i64, ['i64->ptr', link], 0, next]
            ],
            [store, i64, ['i64->ptr', h], 8, ['or', sz, 1]],
            [ret, ['+', h, 16]]
        ],
        [
            routine,
            "rt_wasm_ffi_grow",
            [[sz, i64], [last, i64], ['last-link', i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [head, i64, ['sym-addr', "rt_wasm_ffi_free_head"]],
                    ['extent-cell', i64, ['sym-addr', "rt_wasm_ffi_extent"]],
                    [extent, i64, [load, i64, ['i64->ptr', 'extent-cell'], 0]],
                    ['end', i64, [load, i64, ['i64->ptr', extent], 8]],
                    [mm, i64, ['sym-addr', "rt_wasm_mm_brk"]],
                    [brk, i64, [load, i64, ['i64->ptr', mm], 0]],
                    [h, i64, ['+', brk, 16]],
                    [link, i64, last]
                ],
                [
                    'if',
                    ['==', brk, 'end'],
                    [
                        progn,
                        ['set!', h, brk],
                        [
                            'if',
                            ['!=', last, head],
                            [
                                'if',
                                ['==', ['+', last, [load, i64, ['i64->ptr', last], 8]], brk],
                                [progn, ['set!', h, last], ['set!', link, 'last-link']]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [need, i64, ['and', ['+', h, sz, 65535], -65536]],
                        [top, i64, [shl, [call, "rt_wasm_memory_size"], 16]]
                    ],
                    [
                        'if',
                        ['u>', need, top],
                        ['if', ['<', [call, "rt_wasm_memory_grow", [shr, ['-', need, top], 16]], 0], [ret, 0]]
                    ],
                    [
                        'if',
                        ['!=', brk, 'end'],
                        [
                            progn,
                            [store, i64, ['i64->ptr', brk], 0, extent],
                            [store, i64, ['i64->ptr', 'extent-cell'], 0, brk],
                            ['set!', extent, brk]
                        ]
                    ],
                    [store, i64, ['i64->ptr', extent], 8, need],
                    [store, i64, ['i64->ptr', mm], 0, need],
                    [ret, [call, "rt_wasm_ffi_take", h, sz, ['-', need, h], link, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_wasm_ffi_alloc",
            [[n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', n, 0], ['set!', n, 16]],
            [
                'let*',
                [
                    [sz, i64, ['+', ['and', ['+', n, 15], -16], 16]],
                    [prev, i64, ['sym-addr', "rt_wasm_ffi_free_head"]],
                    ['prev-link', i64, prev],
                    [cur, i64, [load, i64, ['i64->ptr', prev], 0]]
                ],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[csz, i64, [load, i64, ['i64->ptr', cur], 8]], [nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                        ['if', ['u>=', csz, sz], [ret, [call, "rt_wasm_ffi_take", cur, sz, csz, prev, nxt]]],
                        ['set!', 'prev-link', prev],
                        ['set!', prev, cur],
                        ['set!', cur, nxt]
                    ]
                ],
                [ret, [call, "rt_wasm_ffi_grow", sz, prev, 'prev-link']]
            ]
        ],
        [
            routine,
            "rt_wasm_ffi_free",
            [[p, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[base, i64, ['sym-addr', "rt_wasm_ffi_base"]]],
                ['if', ['or', ['u<', p, ['+', base, 32]], ['!=', ['and', p, 15], 0]], [ret]],
                ['if', ['<=', n, 0], ['set!', n, 16]],
                [
                    'let*',
                    [
                        [h, i64, ['-', p, 16]],
                        [sz, i64, ['+', ['and', ['+', n, 15], -16], 16]],
                        ['end', i64, ['+', h, sz]],
                        [extent, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_wasm_ffi_extent"]], 0]]
                    ],
                    [
                        while,
                        ['and', ['!=', extent, 0], ['u<', h, ['+', extent, 16]]],
                        ['set!', extent, [load, i64, ['i64->ptr', extent], 0]]
                    ],
                    ['if', ['==', extent, 0], [ret]],
                    ['if', ['u>', 'end', [load, i64, ['i64->ptr', extent], 8]], [ret]],
                    ['if', ['!=', [load, i64, ['i64->ptr', h], 8], ['or', sz, 1]], [ret]],
                    [
                        'let',
                        [[r, i64, [call, "rt_wasm_fl_put", ['sym-addr', "rt_wasm_ffi_free_head"], h, 'end', 0]]],
                        [ret]
                    ]
                ]
            ]
        ]
    ].

%% A minimal framed function context for generated code with np params and n GC slots.
xa_be_wasm_gen_fx(Np, N) ->
    _Th1 = #{},
    _Th2 = xa_be_wasm_mput("name", "__wasm_gen", _Th1),
    _Th3 = xa_be_wasm_mput("loc", #{}, _Th2),
    _Th4 = xa_be_wasm_mput("lvt", #{}, _Th3),
    _Th5 = xa_be_wasm_mput("ta", Np, _Th4),
    _Th6 = xa_be_wasm_mput("tb", al_wrap((Np + 1)), _Th5),
    _Th7 = xa_be_wasm_mput("tc", al_wrap((Np + 2)), _Th6),
    _Th8 = xa_be_wasm_mput("tf", al_wrap((Np + 3)), _Th7),
    _Th9 = xa_be_wasm_mput("tf2", al_wrap((Np + 4)), _Th8),
    _Th10 = xa_be_wasm_mput("tg", al_wrap((Np + 5)), _Th9),
    _Th11 = xa_be_wasm_mput("tg2", al_wrap((Np + 6)), _Th10),
    _Th12 = xa_be_wasm_mput("ti", al_wrap((Np + 7)), _Th11),
    _Th13 = xa_be_wasm_mput("ti2", al_wrap((Np + 8)), _Th12),
    _Th14 = xa_be_wasm_mput("tpc", al_wrap((Np + 9)), _Th13),
    _Th15 = xa_be_wasm_mput("tsb", al_wrap((Np + 10)), _Th14),
    _Th16 = xa_be_wasm_mput("tlow", al_wrap((Np + 11)), _Th15),
    _Th17 = xa_be_wasm_mput("tprev", al_wrap((Np + 12)), _Th16),
    _Th18 = xa_be_wasm_mput("slots", #{}, _Th17),
    _Th19 = xa_be_wasm_mput("K", N, _Th18),
    _Th20 = xa_be_wasm_mput("S", 0, _Th19),
    _Th21 = xa_be_wasm_mput("N", N, _Th20),
    _Th22 = xa_be_wasm_mput("R", 0, _Th21),
    _Th23 = xa_be_wasm_mput("framed", true, _Th22),
    xa_be_wasm_mput("res", nil, _Th23).

%% Local valtypes of a generated function context (the 13 standard temps).
xa_be_wasm_gen_locals() ->
    [126, 126, 126, 124, 124, 125, 125, 127, 127, 127, 127, 127, 126].

%% Push frame slot k's value.
xa_be_wasm_slot_get(K, Fx, Acc) ->
    xa_obj_wasm_mem(41, 3, al_wrap((8 * K)), xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), Acc)).

%% Store the i64 produced by `push-rev` (a reversed fragment) into frame slot k.
xa_be_wasm_slot_put(K, PushRev, Fx, Acc) ->
    xa_obj_wasm_mem(
        55,
        3,
        al_wrap((8 * K)),
        xa_be_wasm_acc_append(PushRev, xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), Acc))
    ).

%% Pre-intern every symbol, BigInt and string a quoted literal mentions (so startup init sees final tables).
xa_be_wasm_q_intern(Qv, Mc) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> Mc;
        false -> case is_atom(Qv) of
            true -> case (string:lowercase(al_str(Qv)) =:= "t") of
                true -> Mc;
                false -> al_put(Mc, "cmod", al_cdr(xa_cmod_intern_sym(string:lowercase(al_str(Qv)), maps:get("cmod", Mc, nil))))
            end;
            false -> case (is_number(Qv) andalso (not is_float(Qv)) andalso (not al_truthy(xa_be_a64_fixnum_fits(Qv)))) of
                true -> al_put(Mc, "cmod", al_cdr(xa_cmod_intern_big(al_str(Qv), maps:get("cmod", Mc, nil))));
                false -> case (is_list(Qv) andalso Qv =/= []) of
                    true -> xa_be_wasm_q_intern_list(Qv, Mc);
                    false -> Mc
                end
            end
        end
    end.

%% Pre-intern each element of a quoted list spine (and its dotted tail).
xa_be_wasm_q_intern_list(Xs, Mc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Mc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_be_wasm_q_intern_list(al_cdr(Xs), xa_be_wasm_q_intern(al_car(Xs), Mc));
            false -> xa_be_wasm_q_intern(Xs, Mc)
        end
    end.

%% Pre-intern all quotes of the cmod.
xa_be_wasm_q_intern_all(Quos, Mc) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Mc;
        false -> xa_be_wasm_q_intern_all(al_cdr(Quos), xa_be_wasm_q_intern(al_cdr(al_car(Quos)), Mc))
    end.

%% Schedule reversed list elements without consuming one shadow slot per spine node.
xa_be_wasm_q_pairs(Elems, D, Tasks) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> Tasks;
        false ->
            xa_be_wasm_q_pairs(
                al_cdr(Elems),
                D,
                [[visit, al_wrap((D + 1)), al_car(Elems)] | al_cons([pair, D, nil], Tasks)]
            )
    end.

%% Schedule vector elements into consecutive, GC-visible shadow slots.
xa_be_wasm_q_vector(Rev, K, Tasks) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Tasks;
        false -> xa_be_wasm_q_vector(al_cdr(Rev), al_wrap((K - 1)), al_cons([visit, K, al_car(Rev)], Tasks))
    end.

%% Emit an atomic quote value; compound values are handled by the worklist.
xa_be_wasm_q_atom(Qv, Mc) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> al_cons(xa_obj_wasm_i64_const(7, nil), Mc);
        false -> case is_list(Qv) of
            true -> xa_be_wasm_str_const(Qv, Mc, nil);
            false -> case is_atom(Qv) of
                true -> xa_be_wasm_sym_const(al_str(Qv), Mc, nil);
                false -> case is_float(Qv) of
                    true -> xa_be_wasm_static_f64_box(xa_be_a64_f64_to_bits(Qv), Mc, nil);
                    false -> case is_number(Qv) of
                        true -> xa_be_wasm_int_val(Qv, Mc, nil);
                        false -> error(("unsupported on wasm32: quoted literal " ++ format_sexp(Qv)))
                    end
                end
            end
        end
    end.

%% Construct quote objects in postorder, leaving every intermediate rooted across calls.
xa_be_wasm_q_work(Tasks, Fx, Mc, Acc) ->
    case (Tasks =:= nil orelse Tasks =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            Op = al_nth(0, al_car(Tasks)),
            D = al_nth(1, al_car(Tasks)),
            Rest = al_cdr(Tasks),
            Qv = al_nth(2, al_car(Tasks)),
            case (Op =:= pair) of
                true -> Call = begin
                    _Th1 = nil,
                    _Th2 = xa_be_wasm_slot_get(al_wrap((D + 1)), Fx, _Th1),
                    _Th3 = xa_be_wasm_slot_get(D, Fx, _Th2),
                    xa_obj_wasm_call(xa_be_wasm_fidx("rt_b_cons", Mc), _Th3)
                end,
                xa_be_wasm_q_work(Rest, Fx, Mc, xa_be_wasm_slot_put(D, Call, Fx, Acc));
                false -> case (Op =:= map) of
                    true -> Call_1 = xa_obj_wasm_call(
                        xa_be_wasm_fidx("rt_b_map_from_pairs", Mc),
                        xa_be_wasm_slot_get(al_wrap((D + 1)), Fx, nil)
                    ),
                    xa_be_wasm_q_work(Rest, Fx, Mc, xa_be_wasm_slot_put(D, Call_1, Fx, Acc));
                    false -> case (Op =:= vec) of
                        true -> Call_2 = begin
                            _Th1_1 = nil,
                            _Th2_1 = xa_obj_wasm_i64_const(Qv, _Th1_1),
                            _Th3_1 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th2_1),
                            _Th4 = xa_obj_wasm_i32_const(al_wrap((8 * al_wrap((D + 1)))), _Th3_1),
                            _Th5 = xa_obj_wasm_op(106, _Th4),
                            _Th6 = xa_obj_wasm_op(173, _Th5),
                            xa_obj_wasm_call(xa_be_wasm_fidx("rt_b_vec", Mc), _Th6)
                        end,
                        xa_be_wasm_q_work(Rest, Fx, Mc, xa_be_wasm_slot_put(D, Call_2, Fx, Acc));
                        false -> case (Op =:= vset) of
                            true -> A1 = begin
                                _Th1_2 = Acc,
                                _Th2_2 = xa_be_wasm_slot_get(D, Fx, _Th1_2),
                                _Th3_2 = xa_obj_wasm_i64_const(al_wrap((11 + al_wrap((8 * Qv)))), _Th2_2),
                                _Th4_1 = xa_obj_wasm_op(124, _Th3_2),
                                _Th5_1 = xa_be_wasm_slot_get(al_wrap((D + 1)), Fx, _Th4_1),
                                xa_obj_wasm_call(xa_be_wasm_fidx("rt_rem_slot", Mc), _Th5_1)
                            end,
                            xa_be_wasm_q_work(Rest, Fx, Mc, A1);
                            false -> case (D >= maps:get("N", Fx, nil)) of
                                true -> error("unsupported on wasm32: quoted literal exceeds startup shadow slots");
                                false -> case ((is_list(Qv) andalso Qv =/= []) andalso (al_car(Qv) =:= '__xa_vec_lit')) of
                                    true -> case (not al_truthy(xa_air_proper_list_p(al_cdr(Qv)))) of
                                        true -> error("Malformed vector literal: improper argument list");
                                        false ->
                                            N = xa_list_len(al_cdr(Qv)),
                                            case (N >= 32) of
                                                true -> case (al_wrap((D + 1)) >= maps:get("N", Fx, nil)) of
                                                    true -> error("unsupported on wasm32: quoted vector exceeds startup shadow slots");
                                                    false ->
                                                        Alloc = begin
                                                            _Th1_3 = nil,
                                                            _Th2_3 = xa_obj_wasm_i64_const(N, _Th1_3),
                                                            xa_obj_wasm_call(xa_be_wasm_fidx("rt_w2p_alloc_vec_nil", Mc), _Th2_3)
                                                        end,
                                                        A1_1 = xa_be_wasm_slot_put(D, Alloc, Fx, Acc),
                                                        xa_be_wasm_q_work(
                                                            xa_be_wasm_q_vec_fill(lists:reverse(al_cdr(Qv)), D, al_wrap((N - 1)), Rest),
                                                            Fx,
                                                            Mc,
                                                            A1_1
                                                        )
                                                end;
                                                false -> case (al_wrap((D + N)) >= maps:get("N", Fx, nil)) of
                                                    true -> error("unsupported on wasm32: quoted vector exceeds startup shadow slots");
                                                    false -> xa_be_wasm_q_work(
                                                        xa_be_wasm_q_vector(lists:reverse(al_cdr(Qv)), al_wrap((D + N)), al_cons([vec, D, N], Rest)),
                                                        Fx,
                                                        Mc,
                                                        Acc
                                                    )
                                                end
                                            end
                                    end;
                                    false -> case ((is_list(Qv) andalso Qv =/= []) andalso (al_car(Qv) =:= '__xa_map_lit')) of
                                        true -> xa_be_wasm_q_work(
                                            [[visit, al_wrap((D + 1)), al_cdr(Qv)] | al_cons([map, D, nil], Rest)],
                                            Fx,
                                            Mc,
                                            Acc
                                        );
                                        false -> case (is_list(Qv) andalso Qv =/= []) of
                                            true -> Sp = xa_qpair_split(Qv, nil),
                                            xa_be_wasm_q_work(
                                                al_cons([visit, D, al_cdr(Sp)], xa_be_wasm_q_pairs(lists:reverse(al_car(Sp)), D, Rest)),
                                                Fx,
                                                Mc,
                                                Acc
                                            );
                                            false -> R = xa_be_wasm_q_atom(Qv, Mc),
                                            xa_be_wasm_q_work(Rest, Fx, al_cdr(R), xa_be_wasm_slot_put(D, al_car(R), Fx, Acc))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Build a quoted value into one slot, using higher slots as rooted scratch.
xa_be_wasm_qbuild(Qv, D, Fx, Mc, Acc) ->
    xa_be_wasm_q_work([[visit, D, Qv]], Fx, Mc, Acc).

%% Emit construction of every quoted aggregate into its xq_N slot.
xa_be_wasm_init_quotes(Quos, Fx, Mc, Acc) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            Ent = al_car(Quos),
            R = xa_be_wasm_qbuild(al_cdr(Ent), 0, Fx, Mc, Acc),
            Lbl = xa_obj_sym("xq_", al_car(Ent), maps:get("cmod", al_cdr(R), nil)),
            A1 = begin
                _Th1 = al_car(R),
                _Th2 = xa_be_wasm_addr32(Lbl, 0, _Th1),
                _Th3 = xa_be_wasm_slot_get(0, Fx, _Th2),
                xa_obj_wasm_mem(55, 3, 0, _Th3)
            end,
            xa_be_wasm_init_quotes(al_cdr(Quos), Fx, al_cdr(R), A1)
    end.

%% Generate the one-time runtime initializer (TC, shadow stack, heap via rt_init_main_tc with the --gc-size nursery
%% recorded in mc, program init).
xa_be_wasm_gen_rt_init(Mc) ->
    Tc = xa_be_wasm_tc_base(),
    A = xa_be_wasm_asm(
        nil,
        [gget(xa_be_wasm_g_inited()), i32(2), op(78), nil, ret(), end_(), gget(xa_be_wasm_g_inited()), nil, xa_be_wasm_exit_throw(Mc), end_(), i32(1), gset(xa_be_wasm_g_inited()), xa_be_wasm_init_try(Mc), i32(Tc), i64(Tc), mem(55, 3, 0), i32((Tc + 504)), i64(
            case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
                true -> 12288;
                false -> 266240
            end
        ), mem(55, 3, 0), xa_be_wasm_init_sync_memlim(Mc), xa_be_wasm_addr32("rt_wasm_mm_brk", 0), xa_be_wasm_addr64("rt_wasm_mmap_base", 0), mem(55, 3, 0), xa_be_wasm_init_ffi_arena(Mc), i64(xa_be_wasm_shadow_hi(Mc)), gset(xa_be_wasm_g_ssp()), i64(0), gset(xa_be_wasm_g_fp()), i64(0), i64(0), i64(xa_be_wasm_mg(Mc, "nursery")), call_fn("rt_init_main_tc", Mc), xa_be_wasm_init_call_prog(Mc), xa_be_wasm_init_gc_stress(Mc), i32(2), gset(xa_be_wasm_g_inited()), xa_be_wasm_init_catch(Mc)]
    ),
    ["__wasm_rt_init", nil, nil, nil, A].

%% Pre-initialize old-gen during startup only when `alien_wasm_gc_stress(1)` is armed before init.
% local
xa_be_wasm_init_gc_stress(Mc, Acc) ->
    case (al_truthy(maps:get("uses-heap", maps:get("caps", Mc, nil), nil)) andalso
        (not al_null(xa_be_wasm_fn_info("rt_gc_run", Mc)))) of
        true -> xa_be_wasm_asm(Acc, [gget(xa_be_wasm_g_gc_stress()), nil, call_fn("rt_gc_run", Mc), end_()]);
        false -> Acc
    end.

%% Emit `call xa_init_program` only when the program actually has startup symbols, BigInts, quotes, or top-level forms.
xa_be_wasm_init_call_prog(Mc, Acc) ->
    case al_truthy(maps:get("has-init", Mc, nil)) of
        true -> xa_obj_wasm_call(xa_be_wasm_fidx("xa_init_program", Mc), Acc);
        false -> Acc
    end.

%% Open the try of the runtime initializer (nothing under --wasm-no-eh, where a failed init traps with $inited at 1).
xa_be_wasm_init_try(Mc, Acc) ->
    case al_truthy(xa_be_wasm_o(Mc, "no-eh")) of
        true -> Acc;
        false -> xa_obj_wasm_try(64, Acc)
    end.

%% Close the initializer try: a host exception marks initialization failed (-1) and propagates.
xa_be_wasm_init_catch(Mc, Acc) ->
    case al_truthy(xa_be_wasm_o(Mc, "no-eh")) of
        true -> Acc;
        false -> xa_be_wasm_asm(Acc, [catch_all(), i32(-1), gset(xa_be_wasm_g_inited()), rethrow(0), end_()])
    end.

%% Enter wasm from the host: refresh the linear-memory bounds-check globals after any host memory.grow(); when the
%% in-wasm flag is still set, an uncatchable trap killed the previous activation, so rt_wasm_reset_state recovers its
%% shadow stack, arenas and FFI buffers first; then mark wasm code as running.
xa_be_wasm_enter(Mc, Acc) ->
    xa_be_wasm_asm(
        Acc,
        [call_fn("rt_wasm_sync_memlim", Mc), gget(xa_be_wasm_g_act()), nil, call_fn("rt_wasm_reset_state", Mc), end_(), i32(1), gset(xa_be_wasm_g_act())]
    ).

%% Leave wasm for the host: clear the in-wasm flag.
xa_be_wasm_leave(Acc) ->
    xa_obj_wasm_global_set(xa_be_wasm_g_act(), xa_obj_wasm_i32_const(0, Acc)).

%% Restore the state xa-be-wasm-save-state stored at sv (stack-neutral, so a pending result stays on the stack).
xa_be_wasm_restore_state(Sv, Mc, Acc) ->
    xa_be_wasm_asm(
        Acc,
        [lget(Sv), lget(al_wrap((Sv + 1))), lget(al_wrap((Sv + 2))), lget(al_wrap((Sv + 3))), lget(al_wrap((Sv + 4))), lget(al_wrap((Sv + 5))), call_fn("rt_wasm_restore_state", Mc)]
    ).

%% Wasm valtypes of the six saved-state locals of an export-c wrapper or the entry point.
xa_be_wasm_state_locals() ->
    [126, 126, 126, 126, 126, 126].

%% Generate the standalone entry: init + entry function, exit code from a fixnum result, exit-tag catch. Like an
%% export-c wrapper it follows the activation protocol, so exports called later start from clean state even after
%% the program exited through the exit tag, a host exception (catch_all) or an uncatchable trap.
xa_be_wasm_gen_main(Entry, Mc) ->
    Scr = xa_be_wasm_scratch(Mc),
    Wasi = maps:get("wasi", Mc, nil),
    Sv = case al_truthy(Wasi) of
        true -> 2;
        false -> 1
    end,
    Einfo = case (Entry =:= nil orelse Entry =:= []) of
        true -> nil;
        false -> xa_be_wasm_fn_info(Entry, Mc)
    end,
    _ = case ((is_list(Einfo) andalso Einfo =/= []) andalso al_pairp(al_nth(1, Einfo))) of
        true -> error(("unsupported on wasm32: entry function requires arguments: " ++ Entry));
        false -> true
    end,
    CallEntry = case (Einfo =:= nil orelse Einfo =:= []) of
        true -> xa_obj_wasm_i64_const(7, nil);
        false -> case al_null(xa_be_wasm_info_rvt(Einfo)) of
            true -> xa_obj_wasm_i64_const(7, xa_obj_wasm_call(al_nth(0, Einfo), nil));
            false -> xa_be_wasm_conv(
                xa_be_wasm_info_rvt(Einfo),
                126,
                xa_be_wasm_call_legacy(Einfo, xa_obj_wasm_call(al_nth(0, Einfo), nil))
            )
        end
    end,
    Body = xa_be_wasm_asm(
        nil,
        [call_fn("__wasm_rt_init", Mc), xa_be_wasm_acc_append(CallEntry), ltee(0), i64(7), op(131), op(80), nil, lget(0), i64(3), op(135), op(167), else_(), i32(0), end_()]
    ),
    Dflt = xa_be_wasm_asm(nil, [i32((Scr + 8)), mem(40, 2, 0)]),
    A0 = xa_be_wasm_helper_guard(Sv, 127, Body, Dflt, Mc),
    case al_truthy(Wasi) of
        true ->
            [
                "_start",
                nil,
                nil,
                xa_append_fast([126, 127], xa_be_wasm_state_locals()),
                xa_be_wasm_asm(A0, [ltee(1), nil, lget(1), call_fn("wasi_proc_exit", Mc), end_()])
            ];
        false -> ["main", nil, [127], al_cons(126, xa_be_wasm_state_locals()), A0]
    end.

%% Runtime routine converting an FFI parameter of type ty (wasm valtype already on stack) into a val; a bool keeps only
%% its C ABI low byte (as the native movzbq / ldrb loads do), so dirty upper bits never read as true.
xa_be_wasm_ffi_in(Ty, Mc, Acc) ->
    S = al_str(Ty),
    xa_be_wasm_str_case(
        S,
        [(("i64")("int"))(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_i64_to_val", Mc), Acc)), ("u64")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_u64_to_val", Mc), Acc)), ("i32")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_i64_to_val", Mc), al_cons(172, Acc))), (("u32")("c-ptr"))(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_u64_to_val", Mc), al_cons(173, Acc))), ("bool")(xa_be_wasm_asm(Acc, [i32(255), cons(113), cons(173), call_fn("rt_ffi_bool_to_val", Mc)])), ("f64")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_box_f64", Mc), Acc)), ("f32")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_box_f64", Mc), al_cons(187, Acc))), ("c-str")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_cstr_to_val", Mc), al_cons(173, Acc))), else_(error(("unsupported on wasm32: export-c parameter type " ++ S)))]
    ).

%% Convert the val on the stack to an FFI result of type ty (wasm valtype), or drop for void.
xa_be_wasm_ffi_out(Ty, Mc, Acc) ->
    S = al_str(Ty),
    xa_be_wasm_str_case(
        S,
        [(("i64")("int"))(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_i64", Mc), Acc)), ("u64")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_u64", Mc), Acc)), ("i32")(al_cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_i32", Mc), Acc))), (("u32")("c-ptr"))(al_cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_u32", Mc), Acc))), ("bool")(al_cons(167, xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_bool", Mc), Acc))), ("f64")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_f64", Mc), Acc)), ("f32")(xa_obj_wasm_call(xa_be_wasm_fidx("rt_ffi_val_to_f32", Mc), Acc)), ("void")(xa_obj_wasm_drop(Acc)), ("c-str")(error("unsupported on wasm32: export-c returning c-str (moving-heap pointers never cross wasm exports)")), else_(error(("unsupported on wasm32: export-c result type " ++ S)))]
    ).

%% Error sentinel value of an FFI result valtype for export-c error returns.
xa_be_wasm_ffi_err_val(Ty, OnErr, Acc) ->
    Vt = xa_be_wasm_ffi_vt(Ty),
    S = al_str(Ty),
    V = case (OnErr =:= nil orelse OnErr =:= []) of
        true -> 0;
        false -> OnErr
    end,
    case (S =:= "void") of
        true -> Acc;
        false -> case (Vt =:= 126) of
            true -> xa_obj_wasm_i64_const(V, Acc);
            false -> case (Vt =:= 124) of
                true -> xa_obj_wasm_f64_const_bits(0, Acc);
                false -> case (Vt =:= 125) of
                    true -> xa_obj_wasm_f32_const_bits(0, Acc);
                    false -> xa_obj_wasm_i32_const(V, Acc)
                end
            end
        end
    end.

%% Zero/sentinel value of an FFI result valtype for error returns.
xa_be_wasm_ffi_zero(Ty, Acc) ->
    xa_be_wasm_ffi_err_val(Ty, 0, Acc).

%% Push frame slots 0..n-1.
xa_be_wasm_push_slots(I, N, Fx, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_be_wasm_push_slots(al_wrap((I + 1)), N, Fx, xa_be_wasm_slot_get(I, Fx, Acc))
    end.

%% Generate one export-c wrapper: recover from a trapped previous activation, init, marshal params into GC slots, call,
%% marshal the result. Every exit (return, the exit tag of an Alien error, or a host exception through catch_all)
%% restores the entry shadow stack, arena depth, FFI cleanup list and c-str scratch top, so a failed call leaks nothing.
xa_be_wasm_gen_export(D, Mc) ->
    Csym = xa_ffi_exp_c_sym(D),
    Afn = xa_ffi_exp_alien_fn(D),
    Ps = xa_ffi_exp_params(D),
    Ret = xa_ffi_exp_ret(D),
    Np = xa_list_len(Ps),
    Pvts = xa_be_wasm_ffi_pvts(Ps, nil),
    Nwp = xa_list_len(Pvts),
    Rvt = case (al_str(Ret) =:= "void") of
        true -> nil;
        false -> xa_be_wasm_ffi_vt(Ret)
    end,
    Info = xa_be_wasm_fn_info(Afn, Mc),
    _ = case (Info =:= nil orelse Info =:= []) of
        true -> error(("xa-be-wasm: export-c target not found: " ++ al_str(Afn)));
        false -> true
    end,
    case (al_truthy(xa_be_wasm_o(Mc, "no-eh")) andalso
        al_truthy(begin
            Imps = maps:get("imports", Mc, nil),
            Caps = maps:get("caps", Mc, nil),
            Nogc = maps:get("nogc", Mc, nil),
            case ((Imps =:= nil orelse Imps =:= []) orelse (al_len(Imps) =:= 0)) of
                true ->
                    case al_null(maps:get("uses-heap", Caps, nil)) of
                        true ->
                            case al_null(maps:get("uses-arena", Caps, nil)) of
                                true ->
                                    case al_null(maps:get("uses-ffi-cleanup", Caps, nil)) of
                                        true ->
                                            case (not al_null(maps:get(al_str(Afn), Nogc, nil))) of
                                                true ->
                                                    xa_be_wasm_mcu_marshals_nogc_p(Nogc, Mc);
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
        end) andalso
        al_truthy(xa_be_wasm_exp_nogc_int_p(D))) of
        true -> xa_be_wasm_gen_export_mcu(Csym, Pvts, Rvt, Ps, Info, Ret, Mc);
        false ->
            Fx = al_put(xa_be_wasm_gen_fx(
    Nwp,
    case (Np > 0) of
        true -> Np;
        false -> 1
    end
), "has-hnd", true),
            Sv = al_wrap((Nwp + 13)),
            Bt = case (Rvt =:= nil orelse Rvt =:= []) of
                true -> 64;
                false -> Rvt
            end,
            Call = begin
                A = xa_obj_wasm_call(al_nth(0, Info), xa_be_wasm_push_slots(0, Np, Fx, nil)),
                case al_null(xa_be_wasm_info_rvt(Info)) of
                    true -> xa_obj_wasm_i64_const(7, A);
                    false -> xa_be_wasm_conv(xa_be_wasm_info_rvt(Info), 126, xa_be_wasm_call_legacy(Info, A))
                end
            end,
            Body = xa_be_wasm_asm(
                nil,
                [call_fn("__wasm_rt_init", Mc), i32((xa_be_wasm_scratch(Mc) + 24)), i32(0), mem(54, 2, 0), i32(xa_be_wasm_lasterr(Mc)), i32(0), mem(58, 0, 0), i32(2), gset(xa_be_wasm_g_inited()), xa_be_wasm_pro(Fx, Mc), xa_be_wasm_exp_params(Ps, 0, Fx, Mc), xa_be_wasm_acc_append(Call), xa_be_wasm_ffi_out(Ret, Mc)]
            ),
            A0 = xa_be_wasm_helper_guard(Sv, Bt, Body, xa_be_wasm_ffi_err_val(Ret, xa_ffi_exp_on_error(D), nil), Mc),
            [
                Csym,
                Pvts,
                case (Rvt =:= nil orelse Rvt =:= []) of
                    true -> nil;
                    false -> [Rvt]
                end,
                xa_append_fast(xa_be_wasm_gen_locals(), xa_be_wasm_state_locals()),
                A0
            ]
    end.

%% Opt-in embedded option k of the module context: the --wasm-* map the CLI stores in target descriptor slot 8
%% ("no-eh", "no-simd", "no-tail-call", "compact", "strip", "min-pages", "max-pages", "import-memory"); nil when unset.
xa_be_wasm_o(Mc, K) ->
    O = maps:get("wo", Mc, nil),
    case (O =:= nil orelse O =:= []) of
        true -> nil;
        false -> maps:get(K, O, nil)
    end.

%% Wrap a host helper body under the activation protocol of export-c wrappers: recover a trapped previous activation,
%% save the state into the six locals from sv, run the reversed fragment body (leaving a bt-typed value) inside try,
%% yield the reversed fragment dflt on the exit tag, and restore the state on every exit. Under --wasm-no-eh the body
%% runs without try: an Alien error traps and the next host entry recovers through the in-wasm flag, but a host
%% exception thrown out of an extern-c import leaves its import record, so the host must call alien_wasm_reset() at
%% top level before reusing the instance (without catch_all that state looks like a legitimate reentrant call).
xa_be_wasm_helper_guard(Sv, Bt, Body, Dflt, Mc) ->
    case al_truthy(xa_be_wasm_o(Mc, "no-eh")) of
        true ->
            xa_be_wasm_asm(
                nil,
                [xa_be_wasm_enter(Mc), xa_be_wasm_save_state(Sv, Mc), xa_be_wasm_acc_append(Body), xa_be_wasm_restore_state(Sv, Mc), xa_be_wasm_leave()]
            );
        false ->
            xa_be_wasm_asm(
                nil,
                [xa_be_wasm_enter(Mc), xa_be_wasm_save_state(Sv, Mc), try_(Bt), xa_be_wasm_acc_append(Body), catch_(xa_be_wasm_exit_tag()), xa_be_wasm_poison_busy_handles(Mc), xa_be_wasm_acc_append(Dflt), catch_all(), xa_be_wasm_poison_busy_handles(Mc), xa_be_wasm_restore_state(Sv, Mc), xa_be_wasm_leave(), rethrow(0), end_(), xa_be_wasm_restore_state(Sv, Mc), xa_be_wasm_leave()]
            )
    end.

%% Leave through the exit tag, or trap with `unreachable` under --wasm-no-eh (which emits no exception handling).
xa_be_wasm_exit_throw(Mc, Acc) ->
    case al_truthy(xa_be_wasm_o(Mc, "no-eh")) of
        true -> xa_obj_wasm_unreachable(Acc);
        false -> xa_obj_wasm_throw(xa_be_wasm_exit_tag(), Acc)
    end.

%% Generate the host helper exports (allocator, prefixed lifecycle, last error, output capture, exit code, and the
%% alien_wasm_reset recovery call). The helpers that run wasm code follow the export-c activation protocol.
xa_be_wasm_gen_helpers(Mc, LibPfx) ->
    Scr = xa_be_wasm_scratch(Mc),
    Init = xa_be_wasm_fidx("__wasm_rt_init", Mc),
    Pfx = case is_list(LibPfx) of
        true -> LibPfx;
        false -> ""
    end,
    Mcu = maps:get("mcu-nogc", Mc, nil),
    [
        case al_truthy(Mcu) of
            true -> ["alien_wasm_alloc", [127], [127], nil, xa_obj_wasm_i32_const(0, nil)];
            false ->
                [
                    "alien_wasm_alloc",
                    [127],
                    [127],
                    xa_be_wasm_state_locals(),
                    xa_be_wasm_helper_guard(
                        1,
                        127,
                        xa_be_wasm_asm(nil, [call(Init), lget(0), op(173), call_fn("rt_wasm_ffi_alloc", Mc), op(167)]),
                        xa_obj_wasm_i32_const(0, nil),
                        Mc
                    )
                ]
        end,
        case al_truthy(Mcu) of
            true -> ["alien_wasm_free", [127, 127], nil, nil, nil];
            false ->
                [
                    "alien_wasm_free",
                    [127, 127],
                    nil,
                    xa_be_wasm_state_locals(),
                    xa_be_wasm_helper_guard(
                        2,
                        64,
                        xa_be_wasm_asm(
                            nil,
                            [call(Init), lget(0), op(173), lget(1), op(173), call_fn("rt_wasm_ffi_free", Mc)]
                        ),
                        nil,
                        Mc
                    )
                ]
        end,
        [
            "alien_wasm_reset",
            nil,
            nil,
            nil,
            xa_be_wasm_asm(nil, [i64(0), gset(xa_be_wasm_g_imp_rec()), call_fn("rt_wasm_reset_state", Mc)])
        ],
        [(Pfx ++ "alien_abi_version"), nil, [127], nil, xa_obj_wasm_i32_const(1, nil)],
        [
            (Pfx ++ "alien_last_error"),
            nil,
            [127],
            nil,
            xa_be_wasm_asm(
                nil,
                [i32(xa_be_wasm_lasterr(Mc)), mem(45, 0, 0), nil, i32(xa_be_wasm_lasterr(Mc)), else_(), i32(0), end_()]
            )
        ],
        [
            "alien_wasm_gc_stress",
            [127],
            nil,
            nil,
            xa_obj_wasm_global_set(xa_be_wasm_g_gc_stress(), xa_obj_wasm_local_get(0, nil))
        ],
        [
            "alien_wasm_gc_stress_count",
            nil,
            [126],
            nil,
            xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress_count(), nil)
        ],
        ["alien_out_ptr", nil, [127], nil, xa_obj_wasm_i32_const(xa_be_wasm_outbuf(Mc), nil)],
        ["alien_out_len", nil, [127], nil, xa_obj_wasm_mem(40, 2, 0, xa_obj_wasm_i32_const(Scr, nil))],
        ["alien_out_reset", nil, nil, nil, xa_be_wasm_asm(nil, [i32(Scr), i32(0), mem(54, 2, 0)])],
        [
            "alien_exit_code",
            nil,
            [127],
            nil,
            xa_obj_wasm_mem(40, 2, 0, xa_obj_wasm_i32_const((Scr + 8), nil))
        ],
        case (al_truthy(Mcu) andalso al_truthy(xa_be_wasm_o(Mc, "no-eh"))) of
            true ->
                [
                    (Pfx ++ "alien_lib_init"),
                    nil,
                    [127],
                    nil,
                    xa_be_wasm_asm(nil, [xa_be_wasm_enter(Mc), call(Init), xa_be_wasm_leave(), i32(0)])
                ];
            false ->
                [
                    (Pfx ++ "alien_lib_init"),
                    nil,
                    [127],
                    xa_be_wasm_state_locals(),
                    xa_be_wasm_helper_guard(
                        0,
                        127,
                        xa_be_wasm_asm(nil, [call(Init), i32(0)]),
                        xa_obj_wasm_i32_const(-1, nil),
                        Mc
                    )
                ]
        end,
        [(Pfx ++ "alien_lib_thread_detach"), nil, [127], nil, xa_obj_wasm_i32_const(0, nil)],
        [(Pfx ++ "alien_lib_shutdown"), nil, [127], nil, xa_obj_wasm_i32_const(0, nil)]
    ].

%% Pass 1: assign addresses to every data label (quad 8, ascii len, zero-bytes n, align8/16).
xa_be_wasm_data_pass1(Ins, Pos, Amap) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> al_cons(Pos, Amap);
        false ->
            X = al_car(Ins),
            Op = al_car(X),
            case (Op =:= 0) of
                true -> xa_be_wasm_data_pass1(al_cdr(Ins), Pos, al_put(Amap, al_nth(1, X), Pos));
                false -> case ((Op =:= 46) orelse (Op =:= 47)) of
                    true -> xa_be_wasm_data_pass1(al_cdr(Ins), al_wrap((Pos + 8)), Amap);
                    false -> case (Op =:= 48) of
                        true -> xa_be_wasm_data_pass1(al_cdr(Ins), al_wrap((Pos + al_len(al_nth(1, X)))), Amap);
                        false -> case (Op =:= 49) of
                            true -> xa_be_wasm_data_pass1(al_cdr(Ins), al_wrap((Pos + al_nth(1, X))), Amap);
                            false -> case (Op =:= 50) of
                                true -> xa_be_wasm_data_pass1(al_cdr(Ins), xa_be_wasm_align(Pos, 8), Amap);
                                false -> case (Op =:= 51) of
                                    true -> xa_be_wasm_data_pass1(al_cdr(Ins), xa_be_wasm_align(Pos, 16), Amap);
                                    false -> error(("xa-be-wasm: unsupported data IR op " ++ al_str(Op)))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pass 2: emit data bytes (reversed) resolving quad-labels to addresses or closure-thunk table slots.
xa_be_wasm_data_pass2(Ins, Pos, Amap, Mc, Acc) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            X = al_car(Ins),
            Op = al_car(X),
            case (Op =:= 0) of
                true -> xa_be_wasm_data_pass2(al_cdr(Ins), Pos, Amap, Mc, Acc);
                false -> case (Op =:= 46) of
                    true -> xa_be_wasm_data_pass2(
                        al_cdr(Ins),
                        al_wrap((Pos + 8)),
                        Amap,
                        Mc,
                        xa_obj_wasm_le(al_mod(al_nth(1, X), 18446744073709551616), 8, Acc)
                    );
                    false -> case (Op =:= 47) of
                        true -> Lbl = al_nth(1, X),
                        Fnm = xa_be_wasm_code_lbl_name(Lbl, Mc),
                        case (not (Fnm =:= nil orelse Fnm =:= [])) of
                            true ->
                                Sr = xa_be_wasm_thunk_slot(Fnm, Mc),
                                xa_be_wasm_data_pass2(
                                    al_cdr(Ins),
                                    al_wrap((Pos + 8)),
                                    Amap,
                                    al_cdr(Sr),
                                    xa_obj_wasm_le(al_car(Sr), 8, Acc)
                                );
                            false ->
                                A = maps:get(Lbl, Amap, nil),
                                case (A =:= nil orelse A =:= []) of
                                    true -> error(("xa-be-wasm: unresolved data label " ++ al_str(Lbl)));
                                    false -> xa_be_wasm_data_pass2(al_cdr(Ins), al_wrap((Pos + 8)), Amap, Mc, xa_obj_wasm_le(A, 8, Acc))
                                end
                        end;
                        false -> case (Op =:= 48) of
                            true -> xa_be_wasm_data_pass2(
                                al_cdr(Ins),
                                al_wrap((Pos + al_len(al_nth(1, X)))),
                                Amap,
                                Mc,
                                xa_obj_wasm_str_bytes(al_nth(1, X), 0, al_len(al_nth(1, X)), Acc)
                            );
                            false -> case (Op =:= 49) of
                                true -> xa_be_wasm_data_pass2(
                                    al_cdr(Ins),
                                    al_wrap((Pos + al_nth(1, X))),
                                    Amap,
                                    Mc,
                                    xa_be_wasm_repeat(0, al_nth(1, X), Acc)
                                );
                                false -> case (Op =:= 50) of
                                    true -> Np = xa_be_wasm_align(Pos, 8),
                                    xa_be_wasm_data_pass2(al_cdr(Ins), Np, Amap, Mc, xa_be_wasm_repeat(0, al_wrap((Np - Pos)), Acc));
                                    false -> case (Op =:= 51) of
                                        true -> Np_1 = xa_be_wasm_align(Pos, 16),
                                        xa_be_wasm_data_pass2(al_cdr(Ins), Np_1, Amap, Mc, xa_be_wasm_repeat(0, al_wrap((Np_1 - Pos)), Acc));
                                        false -> error(("xa-be-wasm: unsupported data IR op " ++ al_str(Op)))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Split zero-initialized memory into active segments without exceeding V8's 100,000-segment limit.
xa_be_wasm_segments(Bs, Pos) ->
    xa_be_wasm_segments_loop(Bs, Pos, nil, 0, 0, 100000, nil).

%% Skip zero runs of 16+ bytes while reserving one segment for the remaining payload.
%% Sixteen pays for the new offset/length header and avoids splitting common qword padding.
xa_be_wasm_segments_loop(Bs, Pos, Cur, CurStart, Zrun, Remaining, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(case (Cur =:= nil orelse Cur =:= []) of
    true -> Acc;
    false -> al_cons([CurStart, lists:reverse(xa_be_wasm_drop_n(Cur, Zrun))], Acc)
end);
        false -> case (al_car(Bs) =:= 0) of
            true -> case (Cur =:= nil orelse Cur =:= []) of
                true -> xa_be_wasm_segments_loop(al_cdr(Bs), al_wrap((Pos + 1)), nil, CurStart, 0, Remaining, Acc);
                false -> case ((Remaining > 1) andalso (al_wrap((Zrun + 1)) >= 16)) of
                    true -> xa_be_wasm_segments_loop(
                        al_cdr(Bs),
                        al_wrap((Pos + 1)),
                        nil,
                        0,
                        0,
                        al_wrap((Remaining - 1)),
                        al_cons([CurStart, lists:reverse(xa_be_wasm_drop_n(Cur, Zrun))], Acc)
                    );
                    false -> xa_be_wasm_segments_loop(
                        al_cdr(Bs),
                        al_wrap((Pos + 1)),
                        al_cons(0, Cur),
                        CurStart,
                        al_wrap((Zrun + 1)),
                        Remaining,
                        Acc
                    )
                end
            end;
            false -> case (Cur =:= nil orelse Cur =:= []) of
                true -> xa_be_wasm_segments_loop(al_cdr(Bs), al_wrap((Pos + 1)), [al_car(Bs)], Pos, 0, Remaining, Acc);
                false ->
                    xa_be_wasm_segments_loop(
                        al_cdr(Bs),
                        al_wrap((Pos + 1)),
                        al_cons(al_car(Bs), Cur),
                        CurStart,
                        0,
                        Remaining,
                        Acc
                    )
            end
        end
    end.

%% Drop the first n elements of a list.
xa_be_wasm_drop_n(Xs, N) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xa_be_wasm_drop_n(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% Wasm-specific static cells appended to the data image (lazy CRC32C BSS table, static `t` symbol, allocator heads,
%% tail-call handoff buffer, and the messages of the frameless fatal-error stubs).
xa_be_wasm_own_data() ->
    [
        [50],
        [0, "rt_wasm_crc32c_init"],
        [46, 0],
        [0, "rt_wasm_crc32c_tab"],
        [49, 4096],
        [0, "rt_wasm_sp_nl"],
        [48, " \n"],
        [50],
        [0, "rt_wasm_static_str_t"],
        [46, 6160],
        [46, 1],
        [48, "t"],
        [49, 7],
        [0, "rt_wasm_static_sym_t"],
        [46, 8216],
        [46, 0],
        [46, 3928219553431546053],
        [46, 0],
        [50],
        [0, "rt_wasm_mm_free"],
        [46, 0],
        [0, "rt_wasm_mm_brk"],
        [46, 0],
        [0, "rt_wasm_ffi_extent"],
        [46, 0],
        [0, "rt_wasm_ffi_free_head"],
        [46, 0],
        [0, "rt_wasm_tail_argv"],
        [49, 8192],
        [0, "rt_wasm_msg_oob"],
        [48, xa_be_wasm_msg_oob()],
        [0, "rt_wasm_msg_stk"],
        [48, xa_be_wasm_msg_stk()],
        [50],
        [0, "rt_wasm_image_end"]
    ].

%% Collect the label set defined by a normalized data IR list.
xa_be_wasm_data_lbls(Ins, M) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> M;
        false ->
            xa_be_wasm_data_lbls(
                al_cdr(Ins),
                case (al_car(al_car(Ins)) =:= 0) of
                    true -> al_put(M, al_nth(1, al_car(Ins)), true);
                    false -> M
                end
            )
    end.

%% Register AIR callables, enabling native fixed multi-results only for user code.
xa_be_wasm_reg_air(Fns, Idx, Mc, UserP) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Mc, Idx);
        false ->
            F = al_car(Fns),
            Rets = xa_air_fn_rets(F),
            VarP = xa_air_v_has_attr_p(xa_air_fn_attrs(F), "var-results"),
            Rec = [
                Idx,
                xa_be_wasm_ptypes(xa_air_fn_params(F), nil),
                Rets,
                VarP,
                case al_truthy(UserP) of
                    true ->
                        case (not al_truthy(VarP)) of
                            true ->
                                case al_pairp(al_cdr(Rets)) of
                                    true ->
                                        case (xa_list_len(Rets) =< 8) of
                                            true ->
                                                xa_be_wasm_native_rets_p(xa_air_fn_blocks(F), 0, xa_list_len(Rets));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            ],
            xa_be_wasm_reg_air(
                al_cdr(Fns),
                al_wrap((Idx + 1)),
                al_put(Mc, "fns", al_put(maps:get("fns", Mc, nil), xa_air_fn_name(F), Rec)),
                UserP
            )
    end.

%% AIR parameter type names of a parameter list.
xa_be_wasm_ptypes(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_ptypes(al_cdr(Ps), al_cons(xa_be_wasm_tyname(xa_air_v_param_type(al_car(Ps))), Acc))
    end.

%% Register named callables with explicit records (name air-params air-rets) at consecutive indices.
xa_be_wasm_reg_named(Specs, Idx, Mc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> al_cons(Mc, Idx);
        false ->
            S = al_car(Specs),
            xa_be_wasm_reg_named(
                al_cdr(Specs),
                al_wrap((Idx + 1)),
                al_put(Mc, "fns", al_put(maps:get("fns", Mc, nil), al_nth(0, S), [Idx, al_nth(1, S), al_nth(2, S), nil]))
            )
    end.

%% Label -> AIR name map from a fn-lbl-map (flbl and clbl both resolve to the function).
xa_be_wasm_lbl_map(Flm, Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            H = maps:get(al_car(Ks), Flm, nil),
            xa_be_wasm_lbl_map(
                Flm,
                al_cdr(Ks),
                case (H =:= nil orelse H =:= []) of
                    true -> M;
                    false -> al_put(M, al_nth(0, H), al_car(Ks))
                end
            )
    end.

%% Add identity label entries for a runtime label map (routine name -> label).
xa_be_wasm_rt_lbl_map(Rlm, Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            L = maps:get(al_car(Ks), Rlm, nil),
            xa_be_wasm_rt_lbl_map(
                Rlm,
                al_cdr(Ks),
                case is_list(L) of
                    true -> al_put(M, L, al_car(Ks));
                    false -> M
                end
            )
    end.

%% Extern-c imports: (list import-entries imports-map) with entries (module field pvts rvts).
xa_be_wasm_ext_imports(Exts, Idx, Ents, M) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> [lists:reverse(Ents), M, Idx];
        false ->
            D = al_car(Exts),
            Sym = xa_ffi_ext_c_sym(D),
            Pvts = xa_be_wasm_ffi_pvts(xa_ffi_ext_params(D), nil),
            Rt = xa_ffi_ext_ret(D),
            Rvt = case (al_str(Rt) =:= "void") of
                true -> nil;
                false -> xa_be_wasm_ffi_vt(Rt)
            end,
            Signed = ((al_str(Rt) =:= "i32") orelse (al_str(Rt) =:= "int")),
            case (not al_null(maps:get(Sym, M, nil))) of
                true -> xa_be_wasm_ext_imports(al_cdr(Exts), Idx, Ents, M);
                false ->
                    xa_be_wasm_ext_imports(
                        al_cdr(Exts),
                        al_wrap((Idx + 1)),
                        al_cons([
                            "env",
                            Sym,
                            Pvts,
                            case (Rvt =:= nil orelse Rvt =:= []) of
                                true -> nil;
                                false -> [Rvt]
                            end
                        ], Ents),
                        al_put(M, Sym, [Idx, Pvts, Rvt, Signed])
                    )
            end
    end.

%% Intern a function type (params . results) returning (typeidx . mc).
xa_be_wasm_type_idx(Pv, Rv, Mc) ->
    Key = format_sexp(al_cons(Pv, Rv)),
    Hit = maps:get(Key, maps:get("types", Mc, nil), nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, Mc);
        false ->
            K = maps:get("ntypes", Mc, nil),
            al_cons(K, begin
    _Th1 = Mc,
    _Th2 = xa_be_wasm_mput("types", al_put(maps:get("types", Mc, nil), Key, K), _Th1),
    _Th3 = xa_be_wasm_mput("ntypes", al_wrap((K + 1)), _Th2),
    xa_be_wasm_mput("typelist", al_cons([Pv, Rv], maps:get("typelist", Mc, nil)), _Th3)
end)
    end.

%% Build an inverse map `new-idx -> debug-name` for all surviving functions in `remap`.
xa_be_wasm_name_by_new(Names, I, Remap, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false -> case al_null(maps:get(I, Remap, nil)) of
            true -> xa_be_wasm_name_by_new(al_cdr(Names), al_wrap((I + 1)), Remap, M);
            false -> xa_be_wasm_name_by_new(
                al_cdr(Names),
                al_wrap((I + 1)),
                Remap,
                al_put(M, maps:get(I, Remap, nil), xa_be_wasm_debug_name(al_car(Names)))
            )
        end
    end.

%% Collect debug names in consecutive new-index order `i .. n-1` from `nmap`.
xa_be_wasm_names_in_order(I, N, Nmap, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_names_in_order(al_wrap((I + 1)), N, Nmap, al_cons(maps:get(I, Nmap, nil), Acc))
    end.

%% Keep the names of the functions that survive xa-obj-wasm-pp-shake in their final (new) index order.
xa_be_wasm_keep_names(Names, I, Remap, Acc) ->
    Nmap = xa_be_wasm_name_by_new(Names, I, Remap, #{}),
    xa_be_wasm_names_in_order(0, al_len(Nmap), Nmap, nil).

%% Name-section name of a function: closure-entry thunks (`__thunk_<f>`, one argument-unpacking trampoline per
%% closure-callable function) stay unnamed, since the next stack frame already names their callee.
xa_be_wasm_debug_name(Nm) ->
    case (is_list(Nm) andalso (al_len(Nm) > 8) andalso (al_sub(Nm, 0, 8) =:= "__thunk_")) of
        true -> nil;
        false -> Nm
    end.

%% Renumber function export entries (name kind index) through remap.
xa_be_wasm_remap_exports(Es, Remap, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_nth(1, al_car(Es)) =:= 0) of
            true -> xa_be_wasm_remap_exports(
                al_cdr(Es),
                Remap,
                al_cons([al_nth(0, al_car(Es)), 0, maps:get(al_nth(2, al_car(Es)), Remap, nil)], Acc)
            );
            false -> xa_be_wasm_remap_exports(al_cdr(Es), Remap, al_cons(al_car(Es), Acc))
        end
    end.

%% Renumber a list of function indices through remap.
xa_be_wasm_remap_idxs(Xs, Remap, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_remap_idxs(al_cdr(Xs), Remap, al_cons(maps:get(al_car(Xs), Remap, nil), Acc))
    end.

%% Function indices of the function exports (name kind index).
xa_be_wasm_export_fidxs(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false -> case (al_nth(1, al_car(Es)) =:= 0) of
            true -> xa_be_wasm_export_fidxs(al_cdr(Es), al_cons(al_nth(2, al_car(Es)), Acc));
            false -> xa_be_wasm_export_fidxs(al_cdr(Es), Acc)
        end
    end.

%% Build thunk records for every allocated closure slot (slot order 1..n).
xa_be_wasm_thunk_recs(Ord, Mc, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Ord),
            Locals = case al_truthy(xa_be_wasm_variadic_p(Nm, Mc)) of
                true -> xa_be_wasm_gen_locals();
                false -> nil
            end,
            xa_be_wasm_thunk_recs(
                al_cdr(Ord),
                Mc,
                al_cons([("__thunk_" ++ Nm), [126, 127, 127], [126], Locals, xa_be_wasm_thunk_body(Nm, Mc)], Acc)
            )
    end.

%% Stub records from stub specs (dead stubs with unrooted deps use a placeholder; `xa-be-wasm-verify-live-stubs` fails closed if reachable).
xa_be_wasm_stub_recs(Specs, Mc, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Specs),
            Nm = al_nth(0, S),
            B = case al_null(xa_be_wasm_stub_missing_dep(Nm, Mc)) of
                true -> xa_be_wasm_stub_body(Nm, Mc);
                false -> [nil, xa_obj_wasm_unreachable(nil)]
            end,
            xa_be_wasm_stub_recs(
                al_cdr(Specs),
                Mc,
                al_cons([Nm, al_nth(3, S), al_nth(4, S), al_nth(0, B), al_nth(1, B)], Acc)
            )
    end.

%% Export entries for generated helper and entry records.
xa_be_wasm_exports_for(Names, Idx, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_exports_for(al_cdr(Names), al_wrap((Idx + 1)), al_cons([al_car(Names), 0, Idx], Acc))
    end.

%% Record names of a record list.
xa_be_wasm_rec_names(Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_rec_names(al_cdr(Recs), al_cons(al_nth(0, al_car(Recs)), Acc))
    end.

%% Entry function choice (xa-cli-main, else main) among compiled user functions.
xa_be_wasm_entry_name(Mc) ->
    case (not al_null(xa_be_wasm_fn_info("xa-cli-main", Mc))) of
        true -> "xa-cli-main";
        false -> case (not al_null(xa_be_wasm_fn_info("main", Mc))) of
            true -> "main";
            false -> nil
        end
    end.

%% Specs (name air-params air-rets) of the generated functions in emission order.
xa_be_wasm_gen_specs(LibP, Exps) ->
    Base = [["xa_init_program", nil, nil], ["__wasm_rt_init", nil, nil]],
    Especs = xa_be_wasm_exp_specs(Exps, nil),
    xa_append_fast(
        Base,
        case al_truthy(LibP) of
            true -> Especs;
            false -> al_cons(["__wasm_main", nil, nil], Especs)
        end
    ).

%% Specs of export-c wrappers.
xa_be_wasm_exp_specs(Exps, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_wasm_exp_specs(
                al_cdr(Exps),
                al_cons([("__wasm_exp_" ++ xa_ffi_exp_c_sym(al_car(Exps))), nil, nil], Acc)
            )
    end.

%% Generate export-c wrapper records.
xa_be_wasm_gen_exports(Exps, Mc, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_gen_exports(al_cdr(Exps), Mc, al_cons(xa_be_wasm_gen_export(al_car(Exps), Mc), Acc))
    end.

%% Filter function names to those whose static closure or export-name label is referenced in `ref-lbls`.
xa_be_wasm_used_fnclos(Names, Mod, RefLbls, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Clbl = xa_clo_lbl_of(Fid, Fname, Mod),
            Elbl = xa_obj_sym("xen_", Fid, Mod),
            xa_be_wasm_used_fnclos(
                al_cdr(Names),
                Mod,
                RefLbls,
                case ((not al_null(maps:get(Clbl, RefLbls, nil))) orelse (not al_null(maps:get(Elbl, RefLbls, nil)))) of
                    true -> al_cons(Fname, Acc);
                    false -> Acc
                end
            )
    end.

%% Collect every data label referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
xa_be_wasm_collect_data_refs(Ins, M) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> M;
        false ->
            X = al_car(Ins),
            xa_be_wasm_collect_data_refs(
                al_cdr(Ins),
                case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 47) andalso is_list(al_nth(1, X))) of
                    true -> al_put(M, al_nth(1, X), true);
                    false -> M
                end
            )
    end.

%% Filter interned string entries `(sid . sval)` to those whose `xstr_<sid>` label is in `ref-lbls`.
xa_be_wasm_used_strs(Strord, Mod, RefLbls, Acc) ->
    case (Strord =:= nil orelse Strord =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ent = al_car(Strord),
            Lbl = xa_obj_sym("xstr_", al_car(Ent), Mod),
            xa_be_wasm_used_strs(
                al_cdr(Strord),
                Mod,
                RefLbls,
                case (not al_null(maps:get(Lbl, RefLbls, nil))) of
                    true -> al_cons(Ent, Acc);
                    false -> Acc
                end
            )
    end.

%% Compute least-fixpoint reachability of static closures and interned strings from initial `ref` label set.
xa_be_wasm_data_ref_fix(Mod, Funord, Strord, Ref) ->
    UsedClos = xa_be_wasm_used_fnclos(Funord, Mod, Ref, nil),
    UsedStrs = xa_be_wasm_used_strs(Strord, Mod, Ref, nil),
    Ref1 = xa_be_wasm_collect_data_refs(
        xa_norm_insts(lists:reverse(xa_emit_data_fnclos(UsedClos, Mod, nil))),
        Ref
    ),
    Ref2 = xa_be_wasm_collect_data_refs(
        xa_norm_insts(lists:reverse(xa_emit_data_strs(UsedStrs, Mod, nil))),
        Ref1
    ),
    case (al_len(Ref2) > al_len(Ref)) of
        true -> xa_be_wasm_data_ref_fix(Mod, Funord, Strord, Ref2);
        false -> al_cons(UsedStrs, UsedClos)
    end.

%% Assemble pooled wasm32 user data: keeps all `xa-export-names-for` entries as roots and computes a fixpoint over
%% all emitted data tables (`d0..d7`, `raw-pooled`, `exports`, `prof`, `fnclos`, `strs`) for referenced strings/closures.
xa_be_wasm_user_data_for(Mod, RefLbls) ->
    Rbigs = lists:reverse(xa_cmod_xcmbigord(Mod)),
    Rsyms = lists:reverse(xa_cmod_xcmsymord(Mod)),
    D0 = xa_asm(nil, label("xa_user_globals_start")),
    D1 = xa_asm(D0, label("xa_const_globals_start")),
    D2 = xa_emit_data_bigslots(Rbigs, Mod, D1),
    D3 = xa_emit_data_quoslots(lists:reverse(xa_cmod_xcmquos(Mod)), Mod, D2),
    D4 = xa_emit_data_symslots(Rsyms, Mod, D3),
    D4b = xa_asm(D4, label("xa_const_globals_end")),
    D4c = xa_asm(D4b, label("xa_mut_globals_start")),
    D4d = xa_emit_data_globs(lists:reverse(xa_cmod_xcmglobord(Mod)), Mod, D4c),
    D4e = xa_asm(D4d, label("xa_mut_globals_end")),
    D5 = xa_asm(D4e, label("xa_user_globals_end")),
    D6 = xa_emit_data_symstrs(Rsyms, Mod, D5),
    D7 = xa_emit_data_bigstrs(Rbigs, Mod, D6),
    RawPooled = xa_air_pool_raw_data(xa_cmod_xcmdata(Mod)),
    AllExps = xa_export_names_for(Mod),
    TailRev = begin
        _Th1 = xa_asm(nil, label("xa_exports_table")),
        _Th2 = xa_emit_data_exports_body(AllExps, Mod, _Th1),
        _Th3 = xa_emit_exports_term_onto(_Th2),
        xa_emit_data_prof_table(Mod, _Th3)
    end,
    Strord = lists:reverse(xa_cmod_xcmstrord(Mod)),
    Funord = xa_cmod_xcmfunord(Mod),
    Picked = case (RefLbls =:= nil orelse RefLbls =:= []) of
        true -> al_cons(Strord, Funord);
        false ->
            _Th1_1 = RefLbls,
            _Th2_1 = xa_be_wasm_collect_data_refs(xa_norm_insts(lists:reverse(D7)), _Th1_1),
            _Th3_1 = xa_be_wasm_collect_data_refs(xa_norm_insts(RawPooled), _Th2_1),
            _Th4 = xa_be_wasm_collect_data_refs(xa_norm_insts(lists:reverse(TailRev)), _Th3_1),
            xa_be_wasm_data_ref_fix(Mod, Funord, Strord, _Th4)
    end,
    _Th1_2 = D7,
    _Th2_2 = xa_emit_data_strs(al_car(Picked), Mod, _Th1_2),
    _Th3_2 = xa_rev_prepend(RawPooled, _Th2_2),
    _Th4_1 = xa_emit_data_fnclos(al_cdr(Picked), Mod, _Th3_2),
    _Th5 = xa_rev_prepend(lists:reverse(TailRev), _Th4_1),
    _Th6 = lists:reverse(_Th5),
    xa_norm_insts(_Th6).

%% Keep the public export table for label discovery; emission filters to referenced closures via xa-be-wasm-user-data-for.
xa_be_wasm_user_data(Cmod) ->
    xa_be_wasm_user_data_for(Cmod, nil).

%% Runtime `.data` forms of a wasm32 module: the portable M4b runtime data plus the PAL-only globals (perm slab head,
%% library lifecycle state) that relocatable builds keep out of the static zero-libc table.
xa_be_wasm_rt_data(BcloRefs) ->
    xa_append_fast(xa_air_m4b_rt_data_opts(BcloRefs, nil), xa_air_m4b_rt_data_pal()).

%% WASI preview1 function imports (module field params results) of a wasm32-wasi module, none for wasm32-web.
xa_be_wasm_wasi_imports(Wasi) ->
    case al_truthy(Wasi) of
        true ->
            [
                ["wasi_snapshot_preview1", "fd_write", [127, 127, 127, 127], [127]],
                ["wasi_snapshot_preview1", "fd_read", [127, 127, 127, 127], [127]],
                ["wasi_snapshot_preview1", "clock_time_get", [127, 126, 127], [127]],
                ["wasi_snapshot_preview1", "proc_exit", [127], nil]
            ];
        false -> nil
    end.

%% Verify user AIR before emitting Wasm, honoring `shake-p` (nil for `--no-shake`) and `check-p` (`--verify-ir`).
%% Lowering marks modules with validated extern-c imports privileged for FFI.
% !caps: (!fs-ro !exec !try)
xa_be_wasm_compile_mod_opts_v(Cmod, Lmod, TopFn, FnLblMap, DataMap, LibP, LibPfx, Exps, Exts, TgtDesc, NurseryBytes, ShakeP, CheckP) ->
    FfiPrivP = case (is_list(Exts) andalso Exts =/= []) of
        true ->
            xa_air_v_has_attr_p(xa_air_mod_attrs(Lmod), "privileged");
        false -> nil
    end,
    Check = xa_air_verify_mod_opts(Lmod, FfiPrivP),
    _ = case al_truthy(al_car(Check)) of
        true -> true;
        false -> error(xa_air_drv_join_errs(al_nth(1, Check), ""))
    end,
    Td = TgtDesc,
    Wasi = xa_tgt_wasi_p(Td),
    HasFfi = ((not (Exps =:= nil orelse Exps =:= [])) orelse (not (Exts =:= nil orelse Exts =:= []))),
    Lmod1 = case al_truthy(ShakeP) of
        true -> xa_be_wasm_shake_user_lmod(Lmod, Cmod, TopFn, FnLblMap, LibP, Exps);
        false -> Lmod
    end,
    WlPr = xa_be_wasm_prep_leaf_mod(Lmod1, Exps, Td),
    Lmod2 = xa_be_wasm_spec_f64_mod(xa_be_wasm_spec_print_mod(al_car(WlPr), DataMap), Cmod, Td),
    BcloTbl = xa_air_rt_bclo_table(),
    BcloRefs0 = xa_air_rt_collect_bclo_refs(Lmod2, Cmod),
    BcloFlbls0 = xa_be_a64_collect_bclo_flbls(BcloRefs0, BcloTbl, nil),
    BcloFlbls1 = case al_truthy(xa_be_wasm_exps_has_ty_p(Exps, "c-bytes")) of
        true -> al_cons("rt_ffi_cbytes_to_val", BcloFlbls0);
        false -> BcloFlbls0
    end,
    BcloFlbls = case al_truthy(xa_be_wasm_exps_has_ty_p(Exps, "c-mut-bytes")) of
        true -> al_cons("rt_ffi_cmutbytes_to_val", BcloFlbls1);
        false -> BcloFlbls1
    end,
    Caps0 = xa_be_wasm_analyze_caps(Lmod2, DataMap, Exps, Exts, BcloFlbls),
    RtChk = xa_be_wasm_build_rt_checked(Td, Lmod2, Cmod, DataMap, BcloFlbls, BcloRefs0, Exps, Exts, Caps0, LibP),
    RtBuilt = al_car(RtChk),
    McuOk = al_cdr(RtChk),
    Rfns = al_nth(0, RtBuilt),
    OwnFns = al_nth(1, RtBuilt),
    RtDm = al_nth(2, RtBuilt),
    RtLblMap = al_nth(3, RtBuilt),
    RtModData = al_nth(4, RtBuilt),
    Caps = al_nth(5, RtBuilt),
    BcloRefs1 = al_nth(6, RtBuilt),
    Cmod1 = case (RtModData =:= nil orelse RtModData =:= []) of
        true -> Cmod;
        false -> xa_air_preintern_data_loop(RtModData, Cmod)
    end,
    Ufns = xa_air_mod_funcs(Lmod2),
    WasiImps = xa_be_wasm_wasi_imports(Wasi),
    Nwi = xa_list_len(WasiImps),
    Ei = xa_be_wasm_ext_imports(Exts, Nwi, nil, #{}),
    Imports = xa_append_fast(WasiImps, al_nth(0, Ei)),
    Nimp = al_nth(2, Ei),
    Mc0 = begin
        _Th1 = #{},
        _Th2 = xa_be_wasm_mput("cmod", Cmod1, _Th1),
        _Th3 = xa_be_wasm_mput("fns", #{}, _Th2),
        _Th4 = xa_be_wasm_mput("thunks", #{}, _Th3),
        _Th5 = xa_be_wasm_mput("thunk-ord", nil, _Th4),
        _Th6 = xa_be_wasm_mput("nthunk", 0, _Th5),
        _Th7 = xa_be_wasm_mput("raw-lbls", #{}, _Th6),
        _Th8 = xa_be_wasm_mput("f64-lbls", #{}, _Th7),
        _Th9 = xa_be_wasm_mput("caps", Caps, _Th8),
        _Th10 = xa_be_wasm_mput("wasi", Wasi, _Th9),
        _Th11 = xa_be_wasm_mput("lib-p", LibP, _Th10),
        _Th12 = xa_be_wasm_mput("imports", al_nth(1, Ei), _Th11),
        _Th13 = xa_be_wasm_mput(
            "types",
            al_put(al_put(#{}, format_sexp([[126, 127, 127] | [126]]), 0), format_sexp([nil]), 1),
            _Th12
        ),
        _Th14 = xa_be_wasm_mput("ntypes", 2, _Th13),
        _Th15 = xa_be_wasm_mput("typelist", [[nil, nil], [[126, 127, 127], [126]]], _Th14),
        _Th16 = xa_be_wasm_mput("flm-any", FnLblMap, _Th15),
        _Th17 = xa_be_wasm_mput("wo", al_nth(8, Td), _Th16),
        _Th18 = xa_be_wasm_mput("mcu-nogc", McuOk, _Th17),
        _Th19 = xa_be_wasm_mput("wleaf-map", al_cdr(WlPr), _Th18),
        _Th20 = xa_be_wasm_mput("par-workers", xa_be_wasm_read_par_workers(), _Th19),
        xa_be_wasm_mput(
            "nursery",
            case is_number(NurseryBytes) of
                true -> NurseryBytes;
                false -> 4194304
            end,
            _Th20
        )
    end,
    Mc0b = case al_truthy(Wasi) of
        true ->
            al_car(xa_be_wasm_reg_named(
    [
        ["wasi_fd_write", nil, nil],
        ["wasi_fd_read", nil, nil],
        ["wasi_clock_time_get", nil, nil],
        ["wasi_proc_exit", nil, nil]
    ],
    0,
    Mc0
));
        false -> Mc0
    end,
    AllAirFns = xa_append_fast(Ufns, xa_append_fast(Rfns, OwnFns)),
    Nogc0 = xa_be_wasm_nogc_set(AllAirFns),
    Mc0c = al_put(al_put(al_put(al_put(Mc0b, "nogc", Nogc0), "nogrow", xa_be_wasm_nogrow_set(AllAirFns)), "nat-leaf", xa_be_wasm_nat_leaf_set(AllAirFns, Nogc0)), "mvn-obs", xa_be_wasm_mvn_obs_set(AllAirFns, BcloFlbls, Cmod1, FnLblMap, RtLblMap)),
    StubSpecs = xa_be_wasm_stub_specs(),
    R0 = xa_be_wasm_reg_named(StubSpecs, Nimp, Mc0c),
    R1 = xa_be_wasm_reg_air(Ufns, al_cdr(R0), al_car(R0), true),
    R2 = xa_be_wasm_reg_air(Rfns, al_cdr(R1), al_car(R1), nil),
    R3 = xa_be_wasm_reg_air(OwnFns, al_cdr(R2), al_car(R2), nil),
    Gspecs = xa_be_wasm_gen_specs(LibP, Exps),
    R5 = xa_be_wasm_reg_named(Gspecs, al_cdr(R3), al_car(R3)),
    HelpersN = 14,
    GenBase = al_cdr(R3),
    ThunkBase = al_wrap((al_cdr(R5) + HelpersN)),
    Lbl2 = xa_be_wasm_rt_lbl_map(
        RtLblMap,
        maps:keys(RtLblMap),
        xa_be_wasm_lbl_map(FnLblMap, maps:keys(FnLblMap), al_put(#{}, "xa_init_program", "xa_init_program"))
    ),
    Rtdata0 = xa_norm_insts(xa_be_wasm_rt_data(BcloRefs1)),
    Dlbls = xa_be_wasm_data_lbls(
        xa_be_wasm_user_data(Cmod1),
        xa_be_wasm_data_lbls(Rtdata0, xa_be_wasm_data_lbls(xa_be_wasm_own_data(), #{}))
    ),
    Dlbls2 = begin
        _Th1_1 = Dlbls,
        _Th2_1 = xa_be_wasm_mput("rt_wasm_scratch_cells", true, _Th1_1),
        _Th3_1 = xa_be_wasm_mput("rt_wasm_mmap_base", true, _Th2_1),
        _Th4_1 = xa_be_wasm_mput("rt_wasm_ffi_base", true, _Th3_1),
        xa_be_wasm_mput("rt_wasm_ffi_limit", true, _Th4_1)
    end,
    Mc1 = begin
        _Th1_2 = al_car(R5),
        _Th2_2 = xa_be_wasm_mput("noframe-nat", xa_be_wasm_noframe_nat_set(AllAirFns, Nogc0, al_car(R5)), _Th1_2),
        _Th3_2 = xa_be_wasm_mput("lbl2name", Lbl2, _Th2_2),
        xa_be_wasm_mput("data-lbls", Dlbls2, _Th3_2)
    end,
    Cu = xa_be_wasm_compile_fns_par(Ufns, DataMap, FnLblMap, nil, Mc1),
    Cr = xa_be_wasm_compile_fns_par(Rfns, RtDm, RtLblMap, true, al_cdr(Cu)),
    Co = xa_be_wasm_compile_fns_par(OwnFns, RtDm, RtLblMap, true, al_cdr(Cr)),
    Mc2 = al_cdr(Co),
    Stubs = xa_be_wasm_stub_recs(StubSpecs, Mc2, nil),
    Gi = xa_be_wasm_gen_init_program_diet(
        TopFn,
        xa_append_fast(al_car(Cu), xa_append_fast(al_car(Cr), al_car(Co))),
        Mc2
    ),
    Mc3 = al_cdr(Gi),
    Rti = xa_be_wasm_gen_rt_init(Mc3),
    ExpRecs = xa_be_wasm_gen_exports(
        Exps,
        xa_be_wasm_mput("wleaf-recs", xa_be_wasm_index_wleaf_recs(al_car(Cu), #{}), Mc3),
        nil
    ),
    Gens = case al_truthy(LibP) of
        true -> ExpRecs;
        false -> al_cons(xa_be_wasm_gen_main(xa_be_wasm_entry_name(Mc3), Mc3), ExpRecs)
    end,
    Helpers = xa_be_wasm_gen_helpers(Mc3, LibPfx),
    _Hn = case (xa_list_len(Helpers) =:= HelpersN) of
        true -> true;
        false -> error(("xa-be-wasm: " ++ (al_str(xa_list_len(Helpers)) ++ " host helper exports, but helpers-n reserves " ++ al_str(HelpersN))))
    end,
    PreRecs = xa_append_fast(
        Stubs,
        xa_append_fast(
            lists:reverse(al_car(Cu)),
            xa_append_fast(
                lists:reverse(al_car(Cr)),
                xa_append_fast(
                    lists:reverse(al_car(Co)),
                    xa_append_fast([al_car(Gi), Rti], xa_append_fast(Gens, Helpers))
                )
            )
        )
    ),
    GenNames = xa_be_wasm_rec_names(xa_append_fast(Gens, Helpers), nil),
    Exports0 = al_cons(["memory", 2, 0], xa_be_wasm_exports_for(GenNames, al_wrap((GenBase + 2)), nil)),
    ExpFidxs = xa_be_wasm_export_fidxs(Exports0, nil),
    RootFidxs = case al_truthy(ShakeP) of
        true -> ExpFidxs;
        false -> xa_append_fast(ExpFidxs, xa_be_wasm_iota_from(al_cdr(R0), al_wrap((al_cdr(R1) - al_cdr(R0))), nil))
    end,
    Dl = xa_be_wasm_layout_data_shaken(PreRecs, Nimp, RootFidxs, BcloRefs1, Mc3),
    Segs = al_nth(0, Dl),
    Amap = al_nth(1, Dl),
    FfiBase = al_nth(2, Dl),
    FfiLimit = al_nth(3, Dl),
    MmapBase = al_nth(4, Dl),
    Mc4 = al_nth(5, Dl),
    LiveSeen = al_nth(6, Dl),
    _Vstubs = xa_be_wasm_verify_live_stubs(StubSpecs, LiveSeen, Mc4),
    Thunks = xa_be_wasm_thunk_recs(maps:get("thunk-ord", Mc4, nil), Mc4, nil),
    AllRecs = xa_append_fast(PreRecs, Thunks),
    Fin = xa_be_wasm_finish_funcs_live_par(AllRecs, Nimp, ThunkBase, LiveSeen, Amap, Mc4),
    Mc5 = al_nth(1, Fin),
    ImpR = xa_be_wasm_import_types(Imports, Mc5, nil),
    Mc6 = al_cdr(ImpR),
    ImagePages = al_div(MmapBase, 65536),
    Mplan = xa_be_wasm_mem_plan(ImagePages, Wasi, Imports, Mc6),
    InitPages = al_nth(0, Mplan),
    MaxPages = al_nth(1, Mplan),
    ImpMem = al_nth(2, Mplan),
    Nthunk = maps:get("nthunk", Mc6, nil),
    Tslots = xa_be_wasm_iota_from(ThunkBase, Nthunk, nil),
    Dbg = xa_be_wasm_o(Mc6, "dbg"),
    ShkRoots = xa_append_fast(Tslots, RootFidxs),
    AllNms = xa_append_fast(xa_be_wasm_import_names(Imports, nil), al_nth(2, Fin)),
    Shk = case ((not (Dbg =:= nil orelse Dbg =:= [])) andalso al_truthy(xa_be_wasm_o(Mc6, "compact"))) of
        true -> xa_be_wasm_shake_compact_dbg(al_nth(0, Fin), Nimp, ShkRoots, AllNms);
        false -> case (not (Dbg =:= nil orelse Dbg =:= [])) of
            true -> xa_obj_wasm_pp_shake_dbg(al_nth(0, Fin), Nimp, ShkRoots);
            false -> case al_truthy(xa_be_wasm_o(Mc6, "compact")) of
                true -> xa_be_wasm_shake_compact(al_nth(0, Fin), Nimp, ShkRoots, AllNms);
                false -> xa_obj_wasm_pp_shake(al_nth(0, Fin), Nimp, ShkRoots)
            end
        end
    end,
    ShkFns = al_car(Shk),
    Remap = case (Dbg =:= nil orelse Dbg =:= []) of
        true -> al_cdr(Shk);
        false -> al_nth(1, Shk)
    end,
    DbgRows = case (Dbg =:= nil orelse Dbg =:= []) of
        true -> nil;
        false -> al_nth(2, Shk)
    end,
    DbgLmaps = case (Dbg =:= nil orelse Dbg =:= []) of
        true -> nil;
        false -> al_nth(3, Shk)
    end,
    Exports = xa_be_wasm_remap_exports(Exports0, Remap, nil),
    Types = xa_obj_wasm_pp_types(lists:reverse(maps:get("typelist", Mc6, nil)), al_car(ImpR), ShkFns),
    Spec = [
        al_cons(types, al_nth(0, Types)),
        al_cons(imports, al_nth(1, Types)),
        al_cons(funcs, al_nth(2, Types)),
        [table | [al_wrap((Nthunk + 1)), al_wrap((Nthunk + 1))]],
        al_cons(memory, case al_truthy(ImpMem) of
            true -> nil;
            false -> [InitPages, MaxPages]
        end),
        al_cons('mem-import', case al_truthy(ImpMem) of
            true -> ["env", "memory", InitPages, MaxPages];
            false -> nil
        end),
        al_cons(tags, case al_truthy(xa_be_wasm_o(Mc6, "no-eh")) of
            true -> nil;
            false -> [xa_be_wasm_void_type(), xa_be_wasm_void_type()]
        end),
        al_cons(globals, xa_be_wasm_globals(((InitPages * 65536) - 4096), FfiBase, FfiLimit, Mc6)),
        al_cons(exports, Exports),
        [start],
        al_cons(elems, case (Nthunk =:= 0) of
            true -> nil;
            false -> [[1, xa_be_wasm_remap_idxs(Tslots, Remap, nil)]]
        end),
        al_cons(datas, Segs),
        al_cons(names, case al_truthy(xa_be_wasm_o(Mc6, "strip")) of
            true -> nil;
            false -> xa_be_wasm_keep_names(AllNms, 0, Remap, nil)
        end),
        al_cons(customs, xa_obj_wasm_dwarf_customs(
            al_nth(2, Types),
            AllNms,
            DbgRows,
            DbgLmaps,
            Nimp,
            al_cdr(R0),
            al_cdr(R1),
            Remap,
            Dbg,
            Cmod,
            maps:get("dbg-vmaps", Mc6, nil)
        ))
    ],
    OutBytes = xa_obj_wasm_emit(Spec),
    case al_truthy(CheckP) of
        true -> xa_be_wasm_verify_ir_mod(Ufns, OutBytes, Mc6);
        false -> nil
    end,
    OutBytes.

%% Compatibility wrapper over `xa-be-wasm-compile-mod-opts-v` with `check-p = nil`.
% !caps: (!fs-ro !exec !try)
xa_be_wasm_compile_mod_opts(Cmod, Lmod, TopFn, FnLblMap, DataMap, LibP, LibPfx, Exps, Exts, TgtDesc, NurseryBytes, ShakeP) ->
    xa_be_wasm_compile_mod_opts_v(
        Cmod,
        Lmod,
        TopFn,
        FnLblMap,
        DataMap,
        LibP,
        LibPfx,
        Exps,
        Exts,
        TgtDesc,
        NurseryBytes,
        ShakeP,
        nil
    ).

%% Default-shaking wrapper over `xa-be-wasm-compile-mod-opts` for existing callers.
% !caps: (!fs-ro !exec !try)
xa_be_wasm_compile_mod(Cmod, Lmod, TopFn, FnLblMap, DataMap, LibP, LibPfx, Exps, Exts, TgtDesc, NurseryBytes) ->
    xa_be_wasm_compile_mod_opts(
        Cmod,
        Lmod,
        TopFn,
        FnLblMap,
        DataMap,
        LibP,
        LibPfx,
        Exps,
        Exts,
        TgtDesc,
        NurseryBytes,
        true
    ).

%% Encoder import entries with interned type indices.
xa_be_wasm_import_types(Imps, Mc, Acc) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> al_cons(lists:reverse(Acc), Mc);
        false ->
            I = al_car(Imps),
            Tr = xa_be_wasm_type_idx(al_nth(2, I), al_nth(3, I), Mc),
            xa_be_wasm_import_types(
                al_cdr(Imps),
                al_cdr(Tr),
                al_cons([al_nth(0, I), al_nth(1, I), al_car(Tr)], Acc)
            )
    end.

%% Debug names for imported functions.
xa_be_wasm_import_names(Imps, Acc) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_import_names(al_cdr(Imps), al_cons(("import:" ++ al_nth(1, al_car(Imps))), Acc))
    end.

%% List base, base+1, ..., base+n-1.
xa_be_wasm_iota_from(Base, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_iota_from(al_wrap((Base + 1)), al_wrap((N - 1)), al_cons(Base, Acc))
    end.

%% AIR fixture for linear fallthrough, two arms to one block with different arguments, and compact loop dispatch.
xa_be_wasm_cfg_fixture() ->
    [
        'air-module',
        wasmcfg,
        [
            func,
            forward,
            [[flag, b1], [x, i64], [y, i64]],
            '->',
            [i64],
            [block, entry, [[flag, b1], [x, i64], [y, i64]], [br, flag, [join, x, y], [join, y, x]]],
            [block, join, [[a, i64], [b, i64]], [jump, [exit, a, b]]],
            [block, exit, [[c, i64], [d, i64]], ['=', [r, i64], ['l.sub', c, d]], [ret, r]]
        ],
        [
            func,
            dispatch,
            [[n, i64]],
            '->',
            [i64],
            [attrs, [effects, 'div'], [caps]],
            [
                block,
                entry,
                [[n, i64]],
                ['=', [negative, b1], ['l.lt', n, [i, 0]]],
                [br, negative, [special, n], [prefix, n]]
            ],
            [block, prefix, [[normal, i64]], [jump, [head, normal, [i, 7], [i, 3]]]],
            [block, special, [[neg, i64]], [jump, [head, neg, [i, 9], [i, 3]]]],
            [
                block,
                head,
                [[left, i64], [x, i64], [y, i64]],
                ['=', [ready, b1], ['l.le', left, [i, 0]]],
                [br, ready, [exit, x, y], [dec, left, x, y]]
            ],
            [
                block,
                dec,
                [[remain, i64], [a, i64], [b, i64]],
                [switch, remain, [[i, 1], [one, a, b]], [default, [again, remain, a, b]]]
            ],
            [block, one, [[u, i64], [v, i64]], [jump, [exit, u, v]]],
            [
                block,
                again,
                [[k, i64], [p, i64], [q, i64]],
                ['=', [less, i64], ['l.sub', k, [i, 1]]],
                [jump, [head, less, q, p]]
            ],
            [block, exit, [[c, i64], [d, i64]], ['=', [r, i64], ['l.sub', c, d]], [ret, r]]
        ],
        [
            func,
            entry_loop,
            [[n, i64], [s, i64]],
            '->',
            [i64],
            [attrs, [effects, 'div'], [caps]],
            [
                block,
                entry,
                [[n, i64], [s, i64]],
                ['=', [ready, b1], ['l.le', n, [i, 0]]],
                [br, ready, [exit, s], [step, n, s]]
            ],
            [
                block,
                step,
                [[k, i64], [a, i64]],
                ['=', [less, i64], ['l.sub', k, [i, 1]]],
                ['=', [sum, i64], ['l.add', a, k]],
                [jump, [entry, less, sum]]
            ],
            [block, exit, [[r, i64]], [ret, r]]
        ]
    ].

%% Lower a verified nonallocating fixture and check how many structured labels and dispatch cases it needs.
xa_be_wasm_opt_fixture_fn(Fn, TypeI, ExpectLabels, ExpectDispatch) ->
    Mc = al_put(#{}, "nogc", #{}),
    Fx = xa_be_wasm_mk_fx(Fn, nil, nil, nil, Mc),
    R = xa_be_wasm_emit_body(Fn, Fx, Mc),
    Pv = xa_be_wasm_param_vts(xa_air_fn_params(Fn), nil),
    Pp = xa_obj_wasm_pp_body(
        lists:reverse(al_car(R)),
        xa_list_len(Pv),
        lists:reverse(maps:get("ltypes", Fx, nil)),
        [126],
        0
    ),
    case ((maps:get("nlabels", Fx, nil) =:= ExpectLabels) andalso
        (maps:get("dispatch-depths", Fx, nil) =:= ExpectDispatch)) of
        true -> [TypeI, al_nth(2, Pp), xa_obj_wasm_pp_fix(al_nth(0, Pp), #{}, al_nth(3, Pp), nil)];
        false -> error(("wasm cfg fixture: incorrect label plan for " ++ xa_air_fn_name(Fn)))
    end.

%% Check zero runs below and at the split threshold, plus direct execution of structured edges in the engine.
xa_be_wasm_opt_fixture_bytes() ->
    Parsed = xa_air_parse_mod(xa_be_wasm_cfg_fixture()),
    M = case al_truthy(xa_air_err_p(Parsed)) of
        true -> error(al_cdr(Parsed));
        false -> al_cdr(Parsed)
    end,
    Check = xa_air_verify_mod_opts(M, true),
    Fs = case al_truthy(al_car(Check)) of
        true -> xa_air_mod_funcs(M);
        false -> error(xa_air_drv_join_errs(al_nth(1, Check), ""))
    end,
    Short = al_cons(5, xa_be_wasm_repeat(0, 15, [9])),
    Data = [0, 0],
    Long = xa_append_fast(Short, xa_be_wasm_repeat(0, 16, [7])),
    Bs = xa_append_fast(Data, xa_append_fast(Long, [0, 0, 0])),
    Segments = xa_be_wasm_segments(Bs, 4096),
    Limited = xa_be_wasm_segments_loop(Bs, 4096, nil, 0, 0, 1, nil),
    case (not ((Segments =:= [[4098, Short], [4131, [7]]]) andalso (Limited =:= [[4098, Long]]))) of
        true -> error("wasm zero-run fixture: unexpected segment offsets, bytes or count");
        false ->
            xa_obj_wasm_emit(
                [
                    [types | [[[127, 126, 126], [126]], [[126], [126]], [[126, 126], [126]]]],
                    [funcs | [
                        xa_be_wasm_opt_fixture_fn(al_nth(0, Fs), 0, 0, nil),
                        xa_be_wasm_opt_fixture_fn(al_nth(1, Fs), 1, 5, nil),
                        xa_be_wasm_opt_fixture_fn(al_nth(2, Fs), 2, 1, nil)
                    ]],
                    [memory | [1, 1]],
                    al_cons(datas, Segments),
                    al_cons(globals, xa_be_wasm_globals(61440, 0, 0, #{})),
                    [exports | [["forward", 0, 0], ["dispatch", 0, 1], ["entry_loop", 0, 2], ["memory", 2, 0]]]
                ]
            )
    end.

%% Write the optimizer fixture from the test driver, which validates and runs it in a Wasm engine.
% !caps: (!io !fs)
xa_be_wasm_opt_selftest_cli() ->
    Av = xa_obj_cli_after_dd(sys_argv()),
    xa_obj_write_file(al_car(Av), xa_be_wasm_opt_fixture_bytes()),
    0.

%% The six 128-bit lane shapes of the SIMD128 fixture, in slot-group order.
xa_be_wasm_simd_fx_tys() ->
    [[vec, i8, 16], [vec, i16, 8], [vec, i32, 4], [vec, i64, 2], [vec, f32, 4], [vec, f64, 2]].

%% Fixture SSA name `<pfx><t>_<k>` for type group t and item k.
xa_be_wasm_simd_fx_nm(Pfx, T, K) ->
    al_sym((Pfx ++ (al_str(T) ++ ("_" ++ al_str(K))))).

%% Store a scalar fixture result r of element type ety in slot (integers sign-extended to i64 first).
xa_be_wasm_simd_fx_sstore(R, Ety, T, K, Slot, Acc) ->
    case ((Ety =:= "f32") orelse (Ety =:= "f64")) of
        true -> al_cons(['l.store', [type, al_sym(Ety)], po, [i, al_wrap((16 * Slot))], R], Acc);
        false ->
            X = xa_be_wasm_simd_fx_nm("x", T, K),
            _Th1 = Acc,
            _Th2 = al_cons(['=', [X, i64], ['l.sext', [type, i64], R]], _Th1),
            al_cons(['l.store', [type, i64], po, [i, al_wrap((16 * Slot))], X], _Th2)
    end.

%% Binary ops of one lane shape (slots 16t .. 16t+9), then fma (16t+10, integer lanes or host-fma float lanes).
xa_be_wasm_simd_fx_bins(T, Vty, Ops, K, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true ->
            F = xa_be_wasm_simd_fx_nm("r", T, K),
            A = xa_be_wasm_simd_fx_nm("a", T, 0),
            _Th1 = Acc,
            _Th2 = al_cons(['=', [F, Vty], ['v.fma', A, xa_be_wasm_simd_fx_nm("a", T, 1), xa_be_wasm_simd_fx_nm("a", T, 2)]], _Th1),
            al_cons(['v.store', [type, Vty], po, [i, al_wrap((16 * al_wrap((al_wrap((16 * T)) + K))))], F], _Th2);
        false ->
            R = xa_be_wasm_simd_fx_nm("r", T, K),
            xa_be_wasm_simd_fx_bins(
                T,
                Vty,
                al_cdr(Ops),
                al_wrap((K + 1)),
                begin
                    _Th1_1 = Acc,
                    _Th2_1 = al_cons(['=', [R, Vty], [al_car(Ops), xa_be_wasm_simd_fx_nm("a", T, 0), xa_be_wasm_simd_fx_nm("a", T, 1)]], _Th1_1),
                    al_cons(['v.store', [type, Vty], po, [i, al_wrap((16 * al_wrap((al_wrap((16 * T)) + K))))], R], _Th2_1)
                end
            )
    end.

%% Lane-shape group t: loads, binary ops and fma, movemask (16t+11), reduce add/min/max (16t+12..14) and the last
%% lane's extract (16t+15).
xa_be_wasm_simd_fx_group(T, Vty, Acc) ->
    Ety = al_str(al_nth(1, Vty)),
    Ty = [type, Vty],
    A = xa_be_wasm_simd_fx_nm("a", T, 0),
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['=', [A, Vty], ['v.load', Ty, pa, [i, 0]]], _Th1),
        _Th3 = al_cons(['=', [xa_be_wasm_simd_fx_nm("a", T, 1), Vty], ['v.load', Ty, pa, [i, 16]]], _Th2),
        al_cons(['=', [xa_be_wasm_simd_fx_nm("a", T, 2), Vty], ['v.load', Ty, pa, [i, 32]]], _Th3)
    end,
    A1 = xa_be_wasm_simd_fx_bins(
        T,
        Vty,
        ['v.add', 'v.sub', 'v.mul', 'v.min', 'v.max', 'v.cmpeq', 'v.cmpgt', 'v.and', 'v.or', 'v.xor'],
        0,
        A0
    ),
    M = xa_be_wasm_simd_fx_nm("m", T, 0),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = al_cons(['=', [M, i64], ['v.movemask', Ty, A]], _Th1_1),
        al_cons(['l.store', [type, i64], po, [i, al_wrap((16 * al_wrap((al_wrap((16 * T)) + 11))))], M], _Th2_1)
    end,
    A3 = xa_be_wasm_simd_fx_reds(T, Vty, A, [add, min, max], 12, A2),
    E = xa_be_wasm_simd_fx_nm("e", T, 0),
    A4 = al_cons([
    '=',
    [E, al_nth(1, Vty)],
    ['v.extract', [type, al_nth(1, Vty)], A, [i, al_wrap((al_nth(2, Vty) - 1))]]
], A3),
    xa_be_wasm_simd_fx_sstore(E, Ety, T, 99, al_wrap((al_wrap((16 * T)) + 15)), A4).

%% v.reduce of vector a with each reduction in rops, results in consecutive slots from 16t + k.
xa_be_wasm_simd_fx_reds(T, Vty, A, Rops, K, Acc) ->
    case (Rops =:= nil orelse Rops =:= []) of
        true -> Acc;
        false ->
            R = xa_be_wasm_simd_fx_nm("q", T, K),
            xa_be_wasm_simd_fx_reds(
                T,
                Vty,
                A,
                al_cdr(Rops),
                al_wrap((K + 1)),
                xa_be_wasm_simd_fx_sstore(
                    R,
                    al_str(al_nth(1, Vty)),
                    T,
                    K,
                    case (K < 20) of
                        true -> al_wrap((al_wrap((16 * T)) + K));
                        false -> al_wrap((96 + K))
                    end,
                    al_cons(['=', [R, al_nth(1, Vty)], ['v.reduce', [sym, al_car(Rops)], [type, Vty], A]], Acc)
                )
            )
    end.

%% Slots 96..: broadcast of a loaded scalar (96+t) and of an immediate (102+t), the two widenings (110, 111) and
%% integer reduce mul/and/or/xor plus float reduce mul (k 20.. maps to slot 96 + k).
xa_be_wasm_simd_fx_misc(Tys, T, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true ->
            _Th1 = Acc,
            _Th2 = xa_be_wasm_simd_fx_widen(2, 3, 110, _Th1),
            xa_be_wasm_simd_fx_widen(4, 5, 111, _Th2);
        false ->
            Vty = al_car(Tys),
            Ety = al_nth(1, Vty),
            Fl = ((Ety =:= f32) orelse (Ety =:= f64)),
            S = xa_be_wasm_simd_fx_nm("s", T, 0),
            B = xa_be_wasm_simd_fx_nm("b", T, 0),
            C = xa_be_wasm_simd_fx_nm("b", T, 1),
            Sty = case al_truthy(Fl) of
                true -> Ety;
                false -> i64
            end,
            _Th1_2 = begin
                _Th1_1 = Acc,
                _Th2_1 = al_cons(['=', [S, Sty], ['l.load', [type, Sty], pa, [i, 0]]], _Th1_1),
                _Th3 = al_cons(['=', [B, Vty], ['v.broadcast', [type, Vty], S]], _Th2_1),
                _Th4 = al_cons(['v.store', [type, Vty], po, [i, al_wrap((16 * al_wrap((96 + T))))], B], _Th3),
                _Th5 = al_cons([
    '=',
    [C, Vty],
    [
        'v.broadcast',
        [type, Vty],
        case al_truthy(Fl) of
            true -> [f, 3];
            false -> [i, -5]
        end
    ]
], _Th4),
                al_cons(['v.store', [type, Vty], po, [i, al_wrap((16 * al_wrap((102 + T))))], C], _Th5)
            end,
            _Th2_2 = xa_be_wasm_simd_fx_reds(
                T,
                Vty,
                xa_be_wasm_simd_fx_nm("a", T, 0),
                case al_truthy(Fl) of
                    true -> [mul];
                    false -> [mul, 'and', 'or', 'xor']
                end,
                al_wrap((20 + al_wrap((4 * T)))),
                _Th1_2
            ),
            xa_be_wasm_simd_fx_misc(al_cdr(Tys), al_wrap((T + 1)), _Th2_2)
    end.

%% v.widen of group ts's vector a into group td's lane shape, stored in slot.
xa_be_wasm_simd_fx_widen(Ts, Td, Slot, Acc) ->
    W = xa_be_wasm_simd_fx_nm("w", Ts, 0),
    Vty = al_nth(Td, xa_be_wasm_simd_fx_tys()),
    _Th1 = Acc,
    _Th2 = al_cons(['=', [W, Vty], ['v.widen', [type, Vty], xa_be_wasm_simd_fx_nm("a", Ts, 0)]], _Th1),
    al_cons(['v.store', [type, Vty], po, [i, al_wrap((16 * Slot))], W], _Th2).

%% Walk the six lane-shape groups for xa-be-wasm-simd-fixture.
xa_be_wasm_simd_fx_groups(Tys, T, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_simd_fx_groups(
                al_cdr(Tys),
                al_wrap((T + 1)),
                xa_be_wasm_simd_fx_group(T, al_car(Tys), Acc)
            )
    end.

%% Distinct source/destination offsets expose wrong address folding on either SIMD memory instruction.
xa_be_wasm_simd_copy_cases() ->
    [
        [simd_copy, 16, 32],
        [simd_copy_zero, 0, 16],
        [simd_copy_neg, -16, 0],
        [simd_copy_wide, 4097, 4113],
        [simd_copy_limit, 4096, 4112]
    ].

%% Emit one checked copy per offset pair, including both immediate fallback paths.
xa_be_wasm_simd_copy_fns(Cases, Acc) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cases),
            xa_be_wasm_simd_copy_fns(
                al_cdr(Cases),
                al_cons([
                    func,
                    al_car(C),
                    [[base, i64]],
                    '->',
                    [i64],
                    [attrs, [effects, read, write]],
                    [
                        block,
                        entry,
                        [[base, i64]],
                        ['=', [ptr, ptr], ['l.i64.to.ptr', base]],
                        ['=', [x, [vec, i32, 4]], ['v.load', [type, [vec, i32, 4]], ptr, [i, al_nth(1, C)]]],
                        ['v.store', [type, [vec, i32, 4]], ptr, [i, al_nth(2, C)], x],
                        [ret, [i, 1]]
                    ]
                ], Acc)
            )
    end.

%% Return the wrapped product on success or 1 on overflow (not a multiple of 8).
xa_be_wasm_simd_fx_mul8() ->
    [
        func,
        mul8_overflow,
        [[x, i64]],
        '->',
        [i64],
        [
            block,
            entry,
            [[x, i64]],
            ['=', [[p, i64], [ov, b1]], ['l.mul.ovf', x, [i, 8]]],
            [br, ov, overflow, ok]
        ],
        [block, overflow, nil, [ret, [i, 1]]],
        [block, ok, nil, [ret, p]]
    ].

%% The SIMD128 fixture covers every lowered v.* op plus checked copies at the memarg folding boundaries.
xa_be_wasm_simd_fixture() ->
    Pre = [['=', [pa, ptr], ['l.i64.to.ptr', [i, 4096]]], ['=', [po, ptr], ['l.i64.to.ptr', [i, 8192]]]],
    Body = xa_be_wasm_simd_fx_misc(
        xa_be_wasm_simd_fx_tys(),
        0,
        xa_be_wasm_simd_fx_groups(xa_be_wasm_simd_fx_tys(), 0, lists:reverse(Pre))
    ),
    ['air-module' | [wasmsimd | [[attrs, privileged] | al_cons([
    func,
    simd_run,
    nil,
    '->',
    [i64],
    [attrs, [effects, read, write]],
    ([block, entry, nil] ++ lists:reverse(al_cons([ret, [i, 0]], Body)))
], (xa_be_wasm_simd_copy_fns(xa_be_wasm_simd_copy_cases(), nil) ++ [xa_be_wasm_simd_fx_mul8()]))]]].

%% Encode a fixture function with an identity map for its calls into the shared check stub or host.
xa_be_wasm_simd_fn(Fn, Ty, Np, Mc) ->
    Fx = xa_be_wasm_mk_fx(Fn, nil, nil, nil, Mc),
    R = xa_be_wasm_emit_body(Fn, Fx, Mc),
    Pp = xa_obj_wasm_pp_body(
        lists:reverse(al_car(R)),
        Np,
        lists:reverse(maps:get("ltypes", Fx, nil)),
        [126],
        0
    ),
    [
        Ty,
        al_nth(2, Pp),
        xa_obj_wasm_pp_fix(al_nth(0, Pp), xa_obj_wasm_pp_imp_map(0, 4, #{}), al_nth(3, Pp), nil)
    ].

%% Append the copies and signed-overflow probe with matching export indices after the SIMD op matrix.
xa_be_wasm_simd_copy_encode(Fs, Cases, I, Mc, Bodies, Exports) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> al_cons(lists:reverse(al_cons(xa_be_wasm_simd_fn(al_car(Fs), 4, 1, Mc), Bodies)), lists:reverse(al_cons(["mul8_overflow", 0, I], Exports)));
        false ->
            xa_be_wasm_simd_copy_encode(
                al_cdr(Fs),
                al_cdr(Cases),
                al_wrap((I + 1)),
                Mc,
                al_cons(xa_be_wasm_simd_fn(al_car(Fs), 4, 1, Mc), Bodies),
                al_cons([al_str(al_car(al_car(Cases))), 0, I], Exports)
            )
    end.

%% Lower the SIMD128 opcode fixture with host.trap and separate f64/f32 signatures of host.fma.
%% These host stubs exercise lane assembly, not the precision of the production soft helpers.
xa_be_wasm_simd_fixture_bytes() ->
    Parsed = xa_air_parse_mod(xa_be_wasm_simd_fixture()),
    M = case al_truthy(xa_air_err_p(Parsed)) of
        true -> error(al_cdr(Parsed));
        false -> al_cdr(Parsed)
    end,
    Check = xa_air_verify_mod_opts(M, true),
    Fs = case al_truthy(al_car(Check)) of
        true -> xa_air_mod_funcs(M);
        false -> error(xa_air_drv_join_errs(al_nth(1, Check), ""))
    end,
    Infos = al_put(al_put(al_put(al_put(#{}, "rt_fma_soft_f64", [1]), "rt_fma_soft_f32", [2]), "rt_wasm_oob_trap", [0]), "__wasm_chk16_off", [3]),
    Mc = al_put(al_put(#{}, "nogc", #{}), "fns", Infos),
    Chk = al_nth(1, xa_be_wasm_stub_body("__wasm_chk16_off", Mc)),
    Copies = xa_be_wasm_simd_copy_encode(
        al_cdr(Fs),
        xa_be_wasm_simd_copy_cases(),
        5,
        Mc,
        [xa_be_wasm_simd_fn(al_car(Fs), 0, 0, Mc), [3, nil, lists:reverse(Chk)]],
        [["simd_run", 0, 4], ["memory", 2, 0]]
    ),
    xa_obj_wasm_emit(
        [
            al_cons(types, [
                [nil, [126]],
                [[124, 124, 124], [124]],
                [nil, nil],
                [[126, 126], [127]],
                [[126], [126]],
                [[125, 125, 125], [125]]
            ]),
            al_cons(imports, [["host", "trap", 2], ["host", "fma", 1], ["host", "fma", 5]]),
            al_cons(funcs, al_car(Copies)),
            [memory | [1, 1]],
            al_cons(globals, xa_be_wasm_globals(61440, 0, 0, #{})),
            al_cons(exports, al_cdr(Copies))
        ]
    ).

%% Write the SIMD128 fixture from the test driver (`--call xa-be-wasm-simd-selftest-cli -- OUT.wasm`).
% !caps: (!io !fs)
xa_be_wasm_simd_selftest_cli() ->
    Av = xa_obj_cli_after_dd(sys_argv()),
    xa_obj_write_file(al_car(Av), xa_be_wasm_simd_fixture_bytes()),
    0.

%% Mutable i64 global declaration with constant initial value v.
xa_be_wasm_g64(V) ->
    [126, true, lists:reverse(xa_obj_wasm_i64_const(V, nil))].

%% Mutable i32 global declaration with constant initial value v.
xa_be_wasm_g32(V) ->
    [127, true, lists:reverse(xa_obj_wasm_i32_const(V, nil))].

%% Global declarations (indices match xa-be-wasm-g-*).
xa_be_wasm_globals(Memlim, FfiBase, FfiLimit, Mc) ->
    [
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(xa_be_wasm_shadow_hi(Mc)),
        xa_be_wasm_g64(0),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64(Memlim),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(FfiBase),
        xa_be_wasm_g64(FfiLimit),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g32(0),
        xa_be_wasm_g64(0),
        xa_be_wasm_g64((Memlim - 1)),
        xa_be_wasm_g64((Memlim - 2)),
        xa_be_wasm_g64((Memlim - 4)),
        xa_be_wasm_g64((Memlim - 8)),
        xa_be_wasm_g64((Memlim - 16)),
        xa_be_wasm_g32(0)
    ].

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

