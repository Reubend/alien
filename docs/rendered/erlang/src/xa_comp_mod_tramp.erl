% [Alien pure view (erlang) | 90 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_m4b_tramp_start_prefix_ir_opts/3, xa_air_m4b_tramp_start_prefix_ir/1, xa_air_m4b_tramp_start_prefix_ir_a/1, xa_air_m4b_tramp_start_prefix_ir_b_opts/3, xa_air_m4b_tramp_start_prefix_ir_b/1, xa_air_m4b_tramp_start_custom_ir/1, xa_air_m4b_tramp_start_generic_ir/1, xa_air_m4b_tramp_start_exit_ir/1, xa_air_m4b_tramp_cli_helpers_ir_opts/3, xa_air_m4b_tramp_cli_helpers_ir/1, xa_air_m4b_tramp_cli_helpers_ir_a/1, xa_air_m4b_tramp_cli_helpers_ir_b/1, xa_air_m4b_tramp_cli_helpers_ir_c/1, xa_air_m4b_tramp_cli_call_ir/1, xa_air_m4b_tramp_cli_call_ir_a/1, xa_air_m4b_tramp_cli_call_ir_b/1, xa_air_m4b_tramp_cli_call_ir_c/1, xa_air_m4b_tramp_cli_call_ir_d/1, xa_air_m4b_tramp_cli_call_ir_e/1, xa_air_m4b_tramp_cli_call_ir_f/1, xa_air_m4b_tramp_cli_call_ir_g/1, xa_air_m4b_tramp_clo_ir_shaken/6, xa_air_m4b_tramp_clo_ir_opts/2, xa_air_m4b_tramp_clo_ir_core_a/1, xa_air_m4b_tramp_clo_ir_opts_a/1, xa_air_m4b_tramp_clo_ir_opts_b/1, xa_air_m4b_tramp_clo_ir/1, xa_air_m4b_tramp_try_unwind_ir/1, xa_air_m4b_tramp_try_unwind_ir_opts_acc/2, xa_air_m4b_tramp_try_unwind_ir_opts/2, xa_air_m4b_tramp_try_ir_a/1, xa_air_m4b_tramp_try_ffi_save/2, xa_air_m4b_tramp_try_ir_b/1, xa_air_m4b_tramp_try_ffi_unwind/2, xa_air_m4b_tramp_try_ir_c/1, xa_air_m4b_drop_n/2, xa_air_m4b_patch_r15_try_loop/2, xa_air_m4b_tramp_catch_only_ir_td/2, xa_air_m4b_tramp_try_unwind_ir_td/3, xa_air_m4b_tramp_par_sb_ir_td/3, xa_air_m4b_tramp_par_sb_ir_opts/2, xa_air_m4b_tramp_par_sb_ir/1, xa_air_m4b_tramp_par_sb_ir_a/1, xa_air_m4b_tramp_par_sb_ir_b/1, xa_air_m4b_tramp_par_sb_ir_c/1, xa_air_m4b_tramp_shani_only_ir/1, xa_air_m4b_tramp_shani_ir/1, xa_air_m4b_tramp_clone_only_ir/1, xa_air_m4b_tramp_sblj_raw_ir/2, xa_air_m4b_tramp_par_sb_ir_shaken/6, xa_air_m4b_trampoline_ir_mask/1, xa_air_m4b_trampoline_ir_opts/1, xa_air_m4b_trampoline_ir/0, xa_rt_bmi2_env_key/0, xa_rt_ffi_bmi2_needed_p/1, xa_rt_ffi_bmi2_needed_p_fns/1, xa_rt_ffi_bmi2_maybe_append/2, xa_rt_ffi_bmi2_x64_ir/0, xa_rt_bmi2_probe_key/4, xa_ffi_cstr_leaf_target_p/1, xa_ffi_cstr_ret_ok_p/1, xa_ffi_cstr_ret_fix_p/1, xa_ffi_cstr_sig_ok_p/4, xa_ffi_cstr_leaf_or_scalar/5, xa_ffi_cstr_leaf_tramp_try/5]).

%% Set up the native thread/heap and find xa-cli-main in the finished export table (optional `--` list build & SSE4.1 probe).
xa_air_m4b_tramp_start_prefix_ir_opts(DdP, Sse41P, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_air_m4b_tramp_start_prefix_ir_a(_Th1),
    xa_air_m4b_tramp_start_prefix_ir_b_opts(DdP, Sse41P, _Th2).

%% Set up the native thread/heap and find xa-cli-main in the finished export table.
xa_air_m4b_tramp_start_prefix_ir(Acc) ->
    xa_air_m4b_tramp_start_prefix_ir_opts(true, true, Acc).

%% Segment A of `xa-air-m4b-tramp-start-prefix-ir`: emits `_start`.
xa_air_m4b_tramp_start_prefix_ir_a(Acc) ->
    xa_asm(
        Acc,
        label("_start"),
        mov_rm(7, 4, 0),
        lea_rm(6, 4, 8),
        mov_ripr("rt_cli_argc", 7),
        mov_ripr("rt_cli_argv", 6),
        mov_rr(2, 7),
        add_ri(2, 1),
        shl_ri(2, 3),
        add_rr(2, 6),
        mov_ripr("rt_cli_envp", 2),
        and_ri(4, -16),
        mov_ri(15, 1),
        label(".Lm4b_pre_lp"),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(15, 8),
        jcc("ge", ".Lm4b_pre_dn"),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 15),
        cmp_ri(7, 0),
        jcc("e", ".Lm4b_pre_dn"),
        lea_rip(6, "m4b_fl_dashdash"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_pre_dn"),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 15),
        lea_rip(6, "m4b_fl_sbworker"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_pre_gc"),
        mov_ri(0, 1),
        mov_ripr("rt_opt_sbworker", 0),
        jmp(".Lm4b_pre_nx"),
        label(".Lm4b_pre_gc"),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 15),
        lea_rip(6, "m4b_fl_gcsize"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_pre_gcsz"),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 15),
        lea_rip(6, "m4b_fl_gcthresh"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_pre_gcsz"),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 15),
        lea_rip(6, "m4b_fl_gcs"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_pre_nx"),
        label(".Lm4b_pre_gcsz"),
        add_ri(15, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(15, 8),
        jcc("ge", ".Lm4b_pre_dn"),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 15),
        cmp_ri(7, 0),
        jcc("e", ".Lm4b_pre_dn"),
        mov_ri(0, 0),
        mov_ri(1, 0),
        label(".Lm4b_num_lp"),
        movzx_rx8(2, 7, 1),
        cmp_ri(2, 0),
        jcc("e", ".Lm4b_num_dn"),
        sub_ri(2, 48),
        cmp_ri(2, 0),
        jcc("l", ".Lm4b_pre_nx"),
        cmp_ri(2, 9),
        jcc("g", ".Lm4b_pre_nx"),
        imul_rri(0, 0, 10),
        add_rr(0, 2),
        cmp_ri(0, 1073741824),
        jcc("le", ".Lm4b_num_nx"),
        mov_ri(0, 1073741824),
        label(".Lm4b_num_nx"),
        add_ri(1, 1),
        jmp(".Lm4b_num_lp"),
        label(".Lm4b_num_dn"),
        cmp_ri(1, 0),
        jcc("e", ".Lm4b_pre_nx"),
        cmp_ri(0, 65536),
        jcc("ae", ".Lm4b_num_ok"),
        mov_ri(0, 65536),
        label(".Lm4b_num_ok"),
        add_ri(0, 4095),
        and_ri(0, -4096),
        mov_ripr("rt_semi_size", 0),
        label(".Lm4b_pre_nx"),
        add_ri(15, 1),
        jmp(".Lm4b_pre_lp"),
        label(".Lm4b_pre_dn")
    ).

%% Segment B of `xa-air-m4b-tramp-start-prefix-ir`: continues `_start` (`.Lm4b_env_nogc` .. `.Lm4b_chk_climain`).
xa_air_m4b_tramp_start_prefix_ir_b_opts(DdP, Sse41P, Acc) ->
    A0 = xa_asm(
        Acc,
        mov_ri(7, 0),
        mov_ri(6, 131072),
        mov_ri(2, 3),
        mov_ri(10, 34),
        mov_ri(8, -1),
        mov_ri(9, 0),
        mov_ri(0, 9),
        syscall(),
        cmp_ri(0, 0),
        jcc("le", ".Lm4b_oom"),
        mov_rr(14, 0),
        mov_ri(7, 4097),
        mov_rr(6, 14),
        mov_ri(0, 158),
        syscall(),
        cmp_ri(0, 0),
        jcc("l", ".Lm4b_oom"),
        mov_gsr(0, 14),
        mov_ri(11, 7),
        mov_gsr(65480, 11),
        mov_rrip(3, "rt_semi_size"),
        mov_rr(7, 3),
        call("rt_w1s_init_heap"),
        cmp_ri(0, 0),
        jcc("le", ".Lm4b_oom"),
        mov_rr(2, 0),
        add_rr(2, 3),
        mov_gsr(16, 0),
        mov_gsr(24, 2),
        mov_gsr(32, 3),
        mov_rr(12, 0),
        mov_rr(13, 2),
        mov_rr(0, 4),
        sub_ri(0, 6291456),
        mov_gsr(504, 0),
        lea_rip(0, "rt_str_empty"),
        add_ri(0, 2),
        mov_ripr("rt_val_empty_str", 0),
        mov_ri(5, 0),
        mov_ri(3, 7),
        mov_ri(14, 7),
        mov_ri(15, 7),
        call("rt_sigaction_ign_pipe"),
        call("rt_init_main_stk"),
        call("m4b_detect_cpu_features"),
        call("rt_cli_env_telemetry"),
        test_ri(0, 1),
        jcc("e", ".Lm4b_env_nogc"),
        mov_ri(1, 1),
        mov_ripr("m4b_opt_gcstats", 1),
        label(".Lm4b_env_nogc"),
        test_ri(0, 2),
        jcc("e", ".Lm4b_env_noprof"),
        mov_ri(1, 1),
        mov_ripr("m4b_opt_profile", 1),
        mov_ripr("m4b_opt_profjson", 1),
        label(".Lm4b_env_noprof"),
        lea_rip(7, "m4b_str_t_raw"),
        mov_ri(6, 1),
        call("rt_intern_buf"),
        mov_ripr("rt_val_t", 0)
    ),
    A0b = case al_truthy(Sse41P) of
        true -> xa_asm(A0, call("m4b_detect_sse41"));
        false -> A0
    end,
    A1 = case al_truthy(DdP) of
        true -> xa_asm(A0b, call("m4b_parse_cli_dashdash"));
        false -> A0b
    end,
    xa_asm(
        A1,
        call("xa_init_program"),
        call("rt_freeze_const_globals"),
        mov_rrip(0, "rt_opt_sbworker"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_chk_climain"),
        jmp("rt_sandbox_worker_main"),
        label(".Lm4b_chk_climain"),
        lea_rip(7, "xa_exports_table"),
        lea_rip(6, "m4b_cstr_xa_cli_main"),
        call("rt_find_export"),
        cmp_ri(0, 0)
    ).

%% Default segment B of `xa-air-m4b-tramp-start-prefix-ir` including `m4b_parse_cli_dashdash`.
xa_air_m4b_tramp_start_prefix_ir_b(Acc) ->
    xa_air_m4b_tramp_start_prefix_ir_b_opts(true, true, Acc).

%% Call the custom CLI and preserve its exit status, profiling and GC-stat epilogue.
xa_air_m4b_tramp_start_custom_ir(Acc) ->
    xa_asm(
        Acc,
        mov_rr(7, 0),
        mov_ri(6, 0),
        mov_rr(2, 4),
        call("rt_call_clo"),
        mov_rr(14, 0),
        mov_rrip(0, "m4b_opt_profile"),
        mov_rrip(1, "m4b_opt_profjson"),
        or_rr(0, 1),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_climain_gc"),
        mov_rr(7, 1),
        call("rt_print_profile"),
        label(".Lm4b_climain_gc"),
        mov_rrip(0, "m4b_opt_gcstats"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_climain_exit"),
        call("m4b_print_gc_stats"),
        label(".Lm4b_climain_exit"),
        mov_ri(7, 0),
        test_ri(14, 7),
        jcc("ne", ".Lm4b_do_exit"),
        mov_rr(7, 14),
        sar_ri(7, 3),
        jmp(".Lm4b_do_exit")
    ).

%% Validate generic runtime flags and dispatch --call, --jit-aln, the REPL or compile daemon.
xa_air_m4b_tramp_start_generic_ir(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_nocli"),
        call("rt_cli_validate_flags"),
        call("m4b_run_cli_call"),
        mov_rrip(0, "m4b_opt_profile"),
        mov_rrip(1, "m4b_opt_profjson"),
        or_rr(0, 1),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_nocli_gc"),
        mov_rr(7, 1),
        call("rt_print_profile"),
        label(".Lm4b_nocli_gc"),
        mov_rrip(0, "m4b_opt_gcstats"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_exit0"),
        call("m4b_print_gc_stats")
    ).

%% Terminate with the selected status, or report startup heap mapping failure.
xa_air_m4b_tramp_start_exit_ir(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_exit0"),
        mov_ri(7, 0),
        label(".Lm4b_do_exit"),
        mov_ri(0, 231),
        syscall(),
        label(".Lm4b_oom"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_init_oom"),
        mov_ri(2, 64),
        mov_ri(0, 1),
        syscall(),
        mov_ri(7, 1),
        mov_ri(0, 231),
        syscall()
    ).

%% Emit M4b low-level startup/CLI helpers with optional `m4b_parse_cli_dashdash` (only needed when `cli-args` is live).
xa_air_m4b_tramp_cli_helpers_ir_opts(DdP, Sse41P, Acc) ->
    A0 = xa_air_m4b_tramp_cli_helpers_ir_a(Acc),
    A = xa_air_m4b_tramp_cli_helpers_ir_b(
        case al_truthy(Sse41P) of
            true -> xa_rt_detect_sse41_onto(A0);
            false -> A0
        end
    ),
    case al_truthy(DdP) of
        true -> xa_air_m4b_tramp_cli_helpers_ir_c(A);
        false -> A
    end.

%% Emit M4b low-level startup/CLI helpers (`m4b_detect_cpu_features`, `m4b_cstr_eq/len`, `m4b_write_u64`, `m4b_print_gc_stats`, `--` parser).
xa_air_m4b_tramp_cli_helpers_ir(Acc) ->
    xa_air_m4b_tramp_cli_helpers_ir_opts(true, true, Acc).

%% Emit the startup feature detector and the C-string equality helper.
xa_air_m4b_tramp_cli_helpers_ir_a(Acc) ->
    A = xa_asm(
        Acc,
        label("m4b_detect_cpu_features"),
        call("m4b_detect_sse42"),
        push(3),
        mov_ri(0, 0),
        mov_ripr("rt_has_avx2_fma", 0),
        mov_ripr("rt_has_f16c", 0),
        mov_ripr("rt_has_sha_ni", 0),
        cpuid(),
        mov_rr(8, 0),
        cmp_ri(8, 1),
        jcc("b", ".Lm4b_cpu_done"),
        mov_ri(0, 1),
        cpuid(),
        mov_rr(9, 1)
    ),
    B = xa_air_m4b_tramp_detect_f16c(A),
    C = xa_asm(
        B,
        cmp_ri(8, 7),
        jcc("b", ".Lm4b_cpu_done"),
        mov_rr(10, 9),
        and_ri(10, 402657280),
        cmp_ri(10, 402657280),
        jcc("ne", ".Lm4b_cpu_chk_shani"),
        xor_rr(1, 1),
        xgetbv(),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", ".Lm4b_cpu_chk_shani"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        test_ri(3, 32),
        jcc("e", ".Lm4b_cpu_chk_shani")
    ),
    D = xa_air_m4b_tramp_fpx_override("m4b_env_force_no_fma3", ".Lm4b_no_fma3", ".Lm4b_cpu_chk_shani", C),
    E = xa_air_m4b_tramp_fpx_override("m4b_env_no_avx2", ".Lm4b_no_avx2", ".Lm4b_cpu_chk_shani", D),
    xa_asm(
        E,
        mov_ri(0, 1),
        mov_ripr("rt_has_avx2_fma", 0),
        label(".Lm4b_cpu_chk_shani"),
        mov_rr(10, 9),
        and_ri(10, 524800),
        cmp_ri(10, 524800),
        jcc("ne", ".Lm4b_cpu_done"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        test_ri(3, 536870912),
        jcc("e", ".Lm4b_cpu_done"),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", ".Lm4b_cpu_set_shani"),
        label(".Lm4b_shani_env_lp"),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", ".Lm4b_cpu_set_shani"),
        add_ri(8, 8),
        lea_rip(10, "m4b_env_no_shani"),
        mov_ri(11, 16),
        label(".Lm4b_shani_env_cmp"),
        cmp_ri(11, 0),
        jcc("e", ".Lm4b_shani_env_hit"),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", ".Lm4b_shani_env_lp"),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp(".Lm4b_shani_env_cmp"),
        label(".Lm4b_shani_env_hit"),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 49),
        jcc("ne", ".Lm4b_cpu_set_shani"),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cpu_done"),
        label(".Lm4b_cpu_set_shani"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sha_ni", 0),
        label(".Lm4b_cpu_done"),
        pop(3),
        ret(),
        label("m4b_cstr_eq"),
        mov_ri(2, 0),
        label(".Lm4b_ce_lp"),
        movzx_rx8(0, 7, 2),
        movzx_rx8(1, 6, 2),
        cmp_rr(0, 1),
        jcc("ne", ".Lm4b_ce_no"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_ce_yes"),
        add_ri(2, 1),
        jmp(".Lm4b_ce_lp"),
        label(".Lm4b_ce_yes"),
        mov_ri(0, 1),
        ret(),
        label(".Lm4b_ce_no"),
        mov_ri(0, 0),
        ret()
    ).

%% Segment B of `xa-air-m4b-tramp-cli-helpers-ir`: emits `m4b_cstr_len`, `m4b_write_u64`, `m4b_print_gc_stats`.
xa_air_m4b_tramp_cli_helpers_ir_b(Acc) ->
    xa_asm(
        Acc,
        label("m4b_cstr_len"),
        mov_ri(0, 0),
        label(".Lm4b_cl_lp"),
        movzx_rx8(1, 7, 0),
        cmp_ri(1, 0),
        jcc("e", ".Lm4b_cl_dn"),
        add_ri(0, 1),
        jmp(".Lm4b_cl_lp"),
        label(".Lm4b_cl_dn"),
        ret(),
        label("m4b_write_u64"),
        push(5),
        mov_rr(5, 4),
        sub_ri(4, 32),
        mov_mr(5, -32, 7),
        mov_rr(0, 6),
        mov_rr(8, 5),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_wu_lp"),
        sub_ri(8, 1),
        mov_ri(2, 48),
        mov_mr8(8, 0, 2),
        jmp(".Lm4b_wu_wr"),
        label(".Lm4b_wu_lp"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_wu_wr"),
        mov_ri(2, 0),
        mov_ri(1, 10),
        div_r(1),
        add_ri(2, 48),
        sub_ri(8, 1),
        mov_mr8(8, 0, 2),
        jmp(".Lm4b_wu_lp"),
        label(".Lm4b_wu_wr"),
        mov_rm(7, 5, -32),
        mov_rr(6, 8),
        mov_rr(2, 5),
        sub_rr(2, 8),
        call("rt_write_all"),
        mov_rr(4, 5),
        pop(5),
        ret(),
        label("m4b_print_gc_stats"),
        push(5),
        mov_rr(5, 4),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_gc_pfx"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_ri(7, 2),
        mov_rgs(6, 144),
        mov_rgs(0, 152),
        add_rr(6, 0),
        call("m4b_write_u64"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_gc_peak"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_ri(7, 2),
        mov_rgs(6, 168),
        call("m4b_write_u64"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_gc_alloc"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_ri(7, 2),
        mov_rgs(6, 160),
        mov_rr(0, 12),
        mov_rgs(1, 16),
        sub_rr(0, 1),
        add_rr(6, 0),
        call("m4b_write_u64"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_gc_minor"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_ri(7, 2),
        mov_rgs(6, 144),
        call("m4b_write_u64"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_gc_major"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_ri(7, 2),
        mov_rgs(6, 152),
        call("m4b_write_u64"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_gc_wswept"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_ri(7, 2),
        mov_rrip(6, "rt_weak_swept"),
        call("m4b_write_u64"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_nl"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        pop(5),
        ret()
    ).

%% Segment C of `xa-air-m4b-tramp-cli-helpers-ir`: emits `m4b_parse_cli_dashdash`.
xa_air_m4b_tramp_cli_helpers_ir_c(Acc) ->
    xa_asm(
        Acc,
        label("m4b_parse_cli_dashdash"),
        push(5),
        mov_rr(5, 4),
        push_i(1),
        push_i(7),
        sub_ri(4, 16),
        mov_rrip(8, "rt_cli_argc"),
        mov_rrip(9, "rt_cli_argv"),
        mov_ri(10, 1),
        label(".Lm4b_dd_find"),
        cmp_rr(10, 8),
        jcc("ge", ".Lm4b_dd_dn"),
        mov_mr(5, -24, 10),
        mov_rx64(7, 9, 10),
        lea_rip(6, "m4b_fl_dashdash"),
        call("m4b_cstr_eq"),
        mov_rm(10, 5, -24),
        mov_rrip(8, "rt_cli_argc"),
        mov_rrip(9, "rt_cli_argv"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_dd_build"),
        add_ri(10, 1),
        jmp(".Lm4b_dd_find"),
        label(".Lm4b_dd_build"),
        add_ri(10, 1),
        mov_mr(5, -24, 10),
        sub_ri(8, 1),
        mov_mr(5, -32, 8),
        mov_ri(0, 7),
        mov_mr(5, -16, 0),
        label(".Lm4b_dd_lp"),
        mov_rm(1, 5, -32),
        mov_rm(2, 5, -24),
        cmp_rr(1, 2),
        jcc("l", ".Lm4b_dd_st"),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        call("rt_w1s_str_from_cstr"),
        mov_rr(7, 0),
        mov_rm(6, 5, -16),
        call("rt_b_cons"),
        mov_mr(5, -16, 0),
        mov_rm(1, 5, -32),
        sub_ri(1, 1),
        mov_mr(5, -32, 1),
        jmp(".Lm4b_dd_lp"),
        label(".Lm4b_dd_st"),
        mov_rm(0, 5, -16),
        mov_ripr("rt_user_cli_list", 0),
        label(".Lm4b_dd_dn"),
        mov_rr(4, 5),
        pop(5),
        ret()
    ).

%% Emit `m4b_run_cli_call` parsing `--call`, `--arg`, `--int-arg`, `--args`, `--file-arg`, `--jit-aln`, `--bench`, `--out*`, and invoking exports.
xa_air_m4b_tramp_cli_call_ir(Acc) ->
    _Th1 = Acc,
    _Th2 = xa_air_m4b_tramp_cli_call_ir_a(_Th1),
    _Th3 = xa_air_m4b_tramp_cli_call_ir_b(_Th2),
    _Th4 = xa_air_m4b_tramp_cli_call_ir_c(_Th3),
    _Th5 = xa_air_m4b_tramp_cli_call_ir_d(_Th4),
    _Th6 = xa_air_m4b_tramp_cli_call_ir_e(_Th5),
    _Th7 = xa_air_m4b_tramp_cli_call_ir_f(_Th6),
    xa_air_m4b_tramp_cli_call_ir_g(_Th7).

%% Segment A of `xa-air-m4b-tramp-cli-call-ir`: emits `m4b_run_cli_call`.
xa_air_m4b_tramp_cli_call_ir_a(Acc) ->
    xa_asm(
        Acc,
        label("m4b_run_cli_call"),
        push(5),
        mov_rr(5, 4),
        push_i(3),
        push_i(7),
        push_i(7),
        push_i(7),
        sub_ri(4, 48),
        mov_ri(0, 1),
        mov_mr(5, -40, 0),
        label(".Lm4b_cf_lp"),
        mov_rm(1, 5, -40),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_dn"),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_dashdash"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_cf_dn"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_call"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_arg"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_call_cstr", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_arg"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_arg"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_intarg"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        call("rt_w1s_str_from_cstr"),
        mov_rr(7, 0),
        mov_rm(6, 5, -16),
        call("rt_b_cons"),
        mov_mr(5, -16, 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_intarg"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_intarg"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_args"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        mov_mr(5, -48, 7),
        call("m4b_cstr_len"),
        mov_rm(7, 5, -48),
        mov_rr(6, 0),
        call("rt_cstr_to_num"),
        mov_rr(7, 0),
        mov_rm(6, 5, -16),
        call("rt_b_cons"),
        mov_mr(5, -16, 0),
        jmp(".Lm4b_cf_nx")
    ).

%% Segment B of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_args` .. `.Lm4b_cf_raw`).
xa_air_m4b_tramp_cli_call_ir_b(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_cf_args"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_args"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_bench"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        call("rt_w1s_str_from_cstr"),
        mov_rr(7, 0),
        call("rt_b_parse_lisp"),
        mov_rr(7, 0),
        call("rt_cli_args_list"),
        mov_mr(5, -24, 0),
        label(".Lm4b_cfa_lp"),
        mov_rm(0, 5, -24),
        mov_rr(1, 0),
        and_ri(1, 7),
        cmp_ri(1, 1),
        jcc("ne", ".Lm4b_cf_nx"),
        mov_rm(7, 0, 7),
        mov_rm(2, 0, 15),
        mov_mr(5, -24, 2),
        mov_rm(6, 5, -16),
        call("rt_b_cons"),
        mov_mr(5, -16, 0),
        jmp(".Lm4b_cfa_lp"),
        label(".Lm4b_cf_bench"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_bench"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_gcs"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        mov_ri(0, 0),
        mov_ri(1, 0),
        label(".Lm4b_bn_lp"),
        movzx_rx8(2, 7, 1),
        cmp_ri(2, 0),
        jcc("e", ".Lm4b_bn_dn"),
        sub_ri(2, 48),
        cmp_ri(2, 0),
        jcc("l", ".Lm4b_cf_bad"),
        cmp_ri(2, 9),
        jcc("g", ".Lm4b_cf_bad"),
        imul_rri(0, 0, 10),
        add_rr(0, 2),
        add_ri(1, 1),
        cmp_ri(1, 18),
        jcc("g", ".Lm4b_cf_bad"),
        jmp(".Lm4b_bn_lp"),
        label(".Lm4b_bn_dn"),
        cmp_ri(1, 0),
        jcc("e", ".Lm4b_cf_bad"),
        mov_ripr("m4b_opt_bench", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_gcs"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_gcstats"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_raw"),
        mov_ri(0, 1),
        mov_ripr("m4b_opt_gcstats", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_raw"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_raw"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_skipgc"),
        mov_ri(0, 1),
        mov_ripr("m4b_opt_raw", 0),
        jmp(".Lm4b_cf_nx")
    ).

%% Segment C of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_skipgc` .. `.Lm4b_cf_out`).
xa_air_m4b_tramp_cli_call_ir_c(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_cf_skipgc"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_filearg"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_cf_do_filearg"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_filearg2"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_alnfilearg"),
        label(".Lm4b_cf_do_filearg"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        call("rt_cli_file_arg"),
        mov_rr(7, 0),
        mov_rm(6, 5, -16),
        call("rt_b_cons"),
        mov_mr(5, -16, 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_alnfilearg"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_alnfilearg"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_alnmanifest"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        call("rt_cli_aln_file_arg"),
        mov_rr(7, 0),
        mov_rm(6, 5, -16),
        call("rt_b_cons"),
        mov_mr(5, -16, 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_alnmanifest"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_alnmanifest"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_out"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        call("rt_cli_aln_manifest"),
        mov_rr(7, 0),
        mov_rm(6, 5, -16),
        call("rt_b_cons"),
        mov_mr(5, -16, 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_out"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_out"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_outelf"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_out_cstr", 0),
        jmp(".Lm4b_cf_nx")
    ).

%% Segment D of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_outelf` .. `.Lm4b_cf_fmtp`).
xa_air_m4b_tramp_cli_call_ir_d(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_cf_outelf"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_outelf"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_outelfhex"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_outelf_cstr", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_outelfhex"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_outelfhex"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_jitaln"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_outelfhex_cstr", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_jitaln"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_jitaln"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_prof"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_jit_cstr", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_prof"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_profile"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_profj"),
        mov_ri(0, 1),
        mov_ripr("m4b_opt_profile", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_profj"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_profjson"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_fmtp"),
        mov_ri(0, 1),
        mov_ripr("m4b_opt_profile", 0),
        mov_ripr("m4b_opt_profjson", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_fmtp"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_fmtprog"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_compd"),
        mov_ri(0, 1),
        mov_ripr("m4b_opt_fmtprog", 0),
        jmp(".Lm4b_cf_nx")
    ).

%% Segment E of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_compd` .. `.Lm4b_cf_sfile`).
xa_air_m4b_tramp_cli_call_ir_e(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_cf_compd"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_compd"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_rinit"),
        mov_ri(0, 1),
        mov_ripr("m4b_opt_compd", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_rinit"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_rinit"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_rstep"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_rinit", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_rstep"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_rstep"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_rreply"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_rstep", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_rreply"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_rreply"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_tsep"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_rreply", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_tsep"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_tsep"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_sfile"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_tsep", 0),
        jmp(".Lm4b_cf_nx"),
        label(".Lm4b_cf_sfile"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_sfile"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_skgc2"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(0, 9, 1),
        mov_ripr("m4b_opt_sfile", 0),
        jmp(".Lm4b_cf_nx")
    ).

%% Segment F of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_skgc2` .. `.Lm4b_rc_found`).
xa_air_m4b_tramp_cli_call_ir_f(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_cf_skgc2"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_gcsize"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_cf_sk1"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_gcthresh"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_cf_sk1"),
        mov_rm(1, 5, -40),
        mov_rrip(9, "rt_cli_argv"),
        mov_rx64(7, 9, 1),
        lea_rip(6, "m4b_fl_gcs"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_cf_nx"),
        label(".Lm4b_cf_sk1"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_rrip(8, "rt_cli_argc"),
        cmp_rr(1, 8),
        jcc("ge", ".Lm4b_cf_bad"),
        mov_mr(5, -40, 1),
        label(".Lm4b_cf_nx"),
        mov_rm(1, 5, -40),
        add_ri(1, 1),
        mov_mr(5, -40, 1),
        jmp(".Lm4b_cf_lp"),
        label(".Lm4b_cf_dn"),
        mov_rm(7, 5, -16),
        call("rt_b_reverse"),
        mov_ripr("rt_cli_call_args", 0),
        mov_rrip(0, "m4b_opt_compd"),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_rc_chkrepl"),
        call("rt_cli_run_comp_daemon"),
        jmp(".Lm4b_rc_ret"),
        label(".Lm4b_rc_chkrepl"),
        mov_rrip(7, "m4b_opt_rinit"),
        cmp_ri(7, 0),
        jcc("e", ".Lm4b_rc_chkjit"),
        mov_rrip(6, "m4b_opt_rstep"),
        mov_rrip(2, "m4b_opt_rreply"),
        mov_rrip(1, "m4b_opt_tsep"),
        mov_rrip(8, "m4b_opt_sfile"),
        mov_rrip(9, "m4b_opt_raw"),
        call("rt_cli_run_repl"),
        jmp(".Lm4b_rc_ret"),
        label(".Lm4b_rc_chkjit"),
        mov_rrip(7, "m4b_opt_jit_cstr"),
        cmp_ri(7, 0),
        jcc("e", ".Lm4b_rc_nojit"),
        call("rt_cli_aln_file_arg"),
        mov_rr(7, 0),
        mov_rrip(6, "m4b_opt_call_cstr"),
        mov_rrip(2, "rt_cli_call_args"),
        call("rt_w2s_jit_cli_exec"),
        mov_mr(5, -32, 0),
        mov_rrip(6, "m4b_opt_call_cstr"),
        cmp_ri(6, 0),
        jcc("e", ".Lm4b_rc_ret"),
        jmp(".Lm4b_rc_out"),
        label(".Lm4b_rc_nojit"),
        mov_rrip(6, "m4b_opt_call_cstr"),
        cmp_ri(6, 0),
        jcc("e", ".Lm4b_rc_ret"),
        lea_rip(7, "xa_exports_table"),
        call("rt_find_export"),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_rc_found"),
        lea_rip(7, "m4b_msg_bad_call"),
        add_ri(7, 2),
        call("rt_fatal_str"),
        label(".Lm4b_rc_found"),
        mov_mr(5, -64, 0),
        mov_rrip(1, "m4b_opt_bench"),
        cmp_ri(1, 0),
        jcc("g", ".Lm4b_rc_hi"),
        mov_ri(1, 1)
    ).

%% Segment G of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_rc_hi` .. `.Lm4b_cf_bad`).
xa_air_m4b_tramp_cli_call_ir_g(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_rc_hi"),
        mov_mr(5, -48, 1),
        mov_mr(5, -56, 1),
        mov_rrip(0, "m4b_opt_bench"),
        cmp_ri(0, 0),
        jcc("le", ".Lm4b_rc_blp"),
        mov_ri(0, 228),
        mov_ri(7, 1),
        lea_rip(6, "m4b_bench_ts0"),
        syscall(),
        label(".Lm4b_rc_blp"),
        mov_rm(7, 5, -64),
        mov_rrip(6, "rt_cli_call_args"),
        call("rt_apply_list"),
        mov_mr(5, -32, 0),
        mov_rm(1, 5, -56),
        sub_ri(1, 1),
        mov_mr(5, -56, 1),
        cmp_ri(1, 0),
        jcc("g", ".Lm4b_rc_blp"),
        mov_rrip(0, "m4b_opt_bench"),
        cmp_ri(0, 0),
        jcc("le", ".Lm4b_rc_out"),
        mov_ri(0, 228),
        mov_ri(7, 1),
        lea_rip(6, "m4b_bench_ts1"),
        syscall(),
        mov_rrip(0, "m4b_bench_ts1"),
        mov_rrip(1, "m4b_bench_ts0"),
        sub_rr(0, 1),
        mov_ri(2, 1000000000),
        imul_rr(0, 2),
        lea_rip(8, "m4b_bench_ts1"),
        mov_rm(1, 8, 8),
        add_rr(0, 1),
        lea_rip(8, "m4b_bench_ts0"),
        mov_rm(1, 8, 8),
        sub_rr(0, 1),
        mov_rm(1, 5, -48),
        mov_ri(2, 1000),
        imul_rr(1, 2),
        mov_ri(2, 0),
        div_r(1),
        mov_ri(1, 1000),
        mov_ri(2, 0),
        div_r(1),
        mov_mr(5, -72, 0),
        mov_mr(5, -80, 2),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_bench_pfx"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_rm(6, 5, -72),
        mov_ri(7, 2),
        call("m4b_write_u64"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_dot"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_rm(6, 5, -80),
        mov_ri(7, 2),
        call("m4b_write_u64"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_nl"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        label(".Lm4b_rc_out"),
        mov_rm(7, 5, -32),
        mov_rrip(6, "m4b_opt_fmtprog"),
        cmp_ri(6, 0),
        jcc("e", ".Lm4b_rc_raw"),
        mov_ri(6, 2),
        jmp(".Lm4b_rc_emit"),
        label(".Lm4b_rc_raw"),
        mov_rrip(6, "m4b_opt_raw"),
        label(".Lm4b_rc_emit"),
        mov_rrip(2, "m4b_opt_out_cstr"),
        mov_rrip(1, "m4b_opt_outelf_cstr"),
        mov_rrip(8, "m4b_opt_outelfhex_cstr"),
        call("rt_cli_emit_result"),
        call("rt_w2s_jit_cli_cleanup"),
        label(".Lm4b_rc_ret"),
        mov_rr(4, 5),
        pop(5),
        ret(),
        label(".Lm4b_cf_bad"),
        mov_ri(7, 2),
        lea_rip(6, "m4b_msg_bad_cli"),
        add_ri(6, 2),
        call("rt_write_cstr"),
        mov_ri(7, 2),
        mov_ri(0, 231),
        syscall()
    ).

%% Emit shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable` (0 pushes,
%% clobbers only r10/r11/RFLAGS; works in both gs: and tc-r15 modes).
% local
xa_air_m4b_tramp_wr_slow_onto(Acc) ->
    xa_asm(
        Acc,
        label("rt_x64_wr_slow"),
        mov_rr(11, 10),
        mov_rgs(10, 65488),
        test_rr(10, 10),
        jcc("ne", ".Lm4b_wrs_no"),
        mov_rgs(10, 65496),
        test_rr(10, 10),
        jcc("ne", ".Lm4b_wrs_no"),
        mov_rgs(10, 320),
        test_rr(10, 10),
        jcc("e", ".Lm4b_wrs_sbok"),
        cmp_ri(10, 3),
        jcc("ne", ".Lm4b_wrs_no"),
        label(".Lm4b_wrs_sbok"),
        mov_rgs(10, 40),
        cmp_rr(11, 10),
        jcc("b", ".Lm4b_wrs_slab"),
        mov_rgs(10, 56),
        cmp_rr(11, 10),
        jcc("b", ".Lm4b_wrs_yes"),
        label(".Lm4b_wrs_slab"),
        mov_rr(10, 11),
        and_ri(10, 4095),
        cmp_ri(10, 16),
        jcc("ne", ".Lm4b_wrs_no"),
        mov_rm(10, 11, 0),
        and_ri(10, 4),
        test_rr(10, 10),
        jcc("e", ".Lm4b_wrs_no"),
        mov_rm(10, 11, -8),
        cmp_ri(10, 1),
        jcc("ne", ".Lm4b_wrs_no"),
        mov_rm(10, 11, 0),
        shr_ri(10, 8),
        add_rr(10, 11),
        mov_rm(10, 10, 0),
        test_rr(10, 10),
        jcc("ne", ".Lm4b_wrs_no"),
        label(".Lm4b_wrs_yes"),
        mov_ri(10, 1),
        ret(),
        label(".Lm4b_wrs_no"),
        xor_rr(10, 10),
        ret()
    ).

%% Emit M4b `rt_gc_entry` (when `gc-p`), `rt_x64_wr_slow` (when `wr-p`), `rt_call_clo`, `rt_tail_guard*`, `rt_call_clo_vec`.
xa_air_m4b_tramp_clo_ir_shaken(Acc, TcR15P, GcP, TguardP, CvecP, WrP) ->
    A00 = case (not al_truthy(GcP)) of
        true -> Acc;
        false -> case al_truthy(TcR15P) of
            true -> xa_asm(
                Acc,
                label("rt_gc_entry"),
                push(5),
                mov_rr(5, 4),
                push_i(2),
                push(3),
                push(14),
                call("rt_gc_run"),
                pop(14),
                pop(3),
                mov_rr(4, 5),
                pop(5),
                ret()
            );
            false -> xa_asm(
                Acc,
                label("rt_gc_entry"),
                push(5),
                mov_rr(5, 4),
                push_i(3),
                push(3),
                push(14),
                push(15),
                call("rt_gc_run"),
                pop(15),
                pop(14),
                pop(3),
                mov_rr(4, 5),
                pop(5),
                ret()
            )
        end
    end,
    A0 = case al_truthy(WrP) of
        true -> xa_air_m4b_tramp_wr_slow_onto(A00);
        false -> A00
    end,
    A1 = xa_air_m4b_tramp_clo_ir_core_a(A0),
    A2 = case al_truthy(TguardP) of
        true -> xa_air_rt_emit_tail_guard_x64_onto(A1);
        false -> A1
    end,
    case al_truthy(CvecP) of
        true -> xa_air_m4b_tramp_clo_ir_opts_b(A2);
        false -> A2
    end.

%% Emit M4b `rt_gc_entry`, `rt_x64_wr_slow`, `rt_call_clo`, and `rt_call_clo_vec` with optional tc-r15 2-root GC mode.
xa_air_m4b_tramp_clo_ir_opts(Acc, TcR15P) ->
    xa_air_m4b_tramp_clo_ir_shaken(Acc, TcR15P, true, true, true, true).

%% Segment A core of `rt_call_clo` (without `rt_tail_guard`, emitted conditionally by caller).
xa_air_m4b_tramp_clo_ir_core_a(Acc) ->
    xa_asm(
        Acc,
        label("rt_call_clo"),
        mov_rr(0, 7),
        and_ri(0, 7),
        cmp_ri(0, 4),
        jcc("ne", "rt_err_notfn"),
        mov_rr(10, 7),
        mov_rm(11, 10, 4),
        mov_rm(0, 10, 12),
        cmp_ri(0, -1),
        jcc("ne", ".Lm4b_cclo_chk"),
        mov_rr(7, 6),
        mov_rr(6, 2),
        jmp_r(11),
        label(".Lm4b_cclo_chk"),
        cmp_rr(0, 6),
        jcc("ne", "rt_err_arity_clo"),
        label(".Lm4b_cclo_unpack"),
        cmp_ri(6, 6),
        jcc("le", ".Lm4b_cclo_regs"),
        mov_rgs(8, 0),
        add_ri(8, 512),
        mov_rr(1, 6),
        sub_ri(1, 6),
        cmp_ri(1, 1024),
        jcc("a", "rt_err_arity"),
        mov_gsr(200, 1),
        mov_ri(9, 0),
        label(".Lm4b_cclo_xlp"),
        cmp_rr(9, 1),
        jcc("ae", ".Lm4b_cclo_regs"),
        mov_rr(0, 9),
        add_ri(0, 6),
        mov_rx64(7, 2, 0),
        mov_xr64(8, 9, 7),
        add_ri(9, 1),
        jmp(".Lm4b_cclo_xlp"),
        label(".Lm4b_cclo_regs"),
        mov_rr(0, 2),
        cmp_ri(6, 1),
        jcc("l", ".Lm4b_cclo_go"),
        mov_rm(7, 0, 0),
        cmp_ri(6, 2),
        jcc("l", ".Lm4b_cclo_go"),
        mov_rr(1, 6),
        mov_rm(6, 0, 8),
        cmp_ri(1, 3),
        jcc("l", ".Lm4b_cclo_go"),
        mov_rm(2, 0, 16),
        cmp_ri(1, 4),
        jcc("l", ".Lm4b_cclo_go"),
        cmp_ri(1, 5),
        jcc("l", ".Lm4b_cclo_4"),
        mov_rm(8, 0, 32),
        cmp_ri(1, 6),
        jcc("l", ".Lm4b_cclo_4"),
        mov_rm(9, 0, 40),
        label(".Lm4b_cclo_4"),
        mov_rm(1, 0, 24),
        label(".Lm4b_cclo_go"),
        jmp_r(11)
    ).

%% Segment A of `xa-air-m4b-tramp-clo-ir-opts`: emits `rt_call_clo` plus `rt_tail_guard`.
xa_air_m4b_tramp_clo_ir_opts_a(Acc) ->
    xa_air_rt_emit_tail_guard_x64_onto(xa_air_m4b_tramp_clo_ir_core_a(Acc)).

%% Segment B of `xa-air-m4b-tramp-clo-ir-opts`: emits `rt_call_clo_vec`.
xa_air_m4b_tramp_clo_ir_opts_b(Acc) ->
    xa_asm(
        Acc,
        label("rt_call_clo_vec"),
        mov_rr(0, 7),
        and_ri(0, 7),
        cmp_ri(0, 4),
        jcc("ne", "rt_err_notfn"),
        mov_rr(0, 6),
        and_ri(0, 7),
        cmp_ri(0, 5),
        jcc("ne", "rt_err_type"),
        mov_rm(0, 6, -5),
        and_ri(0, 248),
        cmp_ri(0, 104),
        jcc("ne", "rt_err_type"),
        mov_rr(10, 7),
        mov_rm(11, 10, 4),
        mov_rm(0, 10, 12),
        mov_rm(2, 6, 3),
        lea_rm(6, 6, 11),
        cmp_ri(0, -1),
        jcc("e", ".Lm4b_ccv_var"),
        cmp_rr(0, 2),
        jcc("ne", ".Lm4b_ccv_arerr"),
        mov_rr(0, 6),
        mov_rr(6, 2),
        mov_rr(2, 0),
        jmp(".Lm4b_cclo_unpack"),
        label(".Lm4b_ccv_arerr"),
        mov_rr(6, 2),
        jmp("rt_err_arity_clo"),
        label(".Lm4b_ccv_var"),
        cmp_ri(2, 1030),
        jcc("a", "rt_prim_oob"),
        mov_rr(0, 2),
        shl_ri(0, 3),
        add_ri(0, 32),
        mov_rgs(8, 504),
        cmp_ri(8, 0),
        jcc("e", ".Lm4b_ccv_stk"),
        add_rr(8, 0),
        cmp_rr(4, 8),
        jcc("be", "rt_sb_stack_err"),
        label(".Lm4b_ccv_stk"),
        push(5),
        mov_rr(5, 4),
        mov_rr(1, 2),
        or_ri(1, 1),
        push(1),
        mov_rr(0, 1),
        shl_ri(0, 3),
        sub_rr(4, 0),
        mov_ri(0, 7),
        mov_mr(5, -16, 0),
        mov_ri(8, 0),
        label(".Lm4b_ccv_cp"),
        cmp_rr(8, 2),
        jcc("ae", ".Lm4b_ccv_call"),
        mov_rx64(0, 6, 8),
        mov_xr64(4, 8, 0),
        add_ri(8, 1),
        jmp(".Lm4b_ccv_cp"),
        label(".Lm4b_ccv_call"),
        mov_rr(7, 2),
        mov_rr(6, 4),
        call_r(11),
        mov_rgs(11, 224),
        cmp_rr(11, 4),
        jcc("ne", ".Lm4b_ccv_nomv"),
        lea_rm(11, 5, 16),
        mov_gsr(224, 11),
        label(".Lm4b_ccv_nomv"),
        mov_rr(4, 5),
        pop(5),
        ret()
    ).

%% Emit default SysV M4b `rt_gc_entry`, `rt_call_clo`, and `rt_call_clo_vec` trampolines.
xa_air_m4b_tramp_clo_ir(Acc) ->
    xa_air_m4b_tramp_clo_ir_opts(Acc, nil).

%% Emit M4b structured unwind and error-trapping trampolines: `rt_catch_barrier`, `rt_unwind_return`, and `rt_b_xa_try`.
xa_air_m4b_tramp_try_unwind_ir(Acc) ->
    xa_air_m4b_tramp_try_unwind_ir_opts(Acc, nil).

%% Argument-order adapter of xa-air-m4b-tramp-try-unwind-ir-opts for `->>` pipelines.
xa_air_m4b_tramp_try_unwind_ir_opts_acc(FfiP, Acc) ->
    xa_air_m4b_tramp_try_unwind_ir_opts(Acc, FfiP).

%% Emit the M4b unwind and try trampolines. ffi-p (relocatable objects with C FFI or --lib) also saves TC[70064]
%% (ffi-cleanup-top) at try entry and, when the try catches a trap, unwinds the c-str buffers marshaled inside the
%% thunk back to that saved top (static builds never marshal C strings and keep the plain trampoline).
xa_air_m4b_tramp_try_unwind_ir_opts(Acc, FfiP) ->
    _Th1 = Acc,
    _Th2 = xa_air_m4b_tramp_try_ir_a(_Th1),
    _Th3 = xa_air_m4b_tramp_try_ffi_save(FfiP, _Th2),
    _Th4 = xa_air_m4b_tramp_try_ir_b(_Th3),
    _Th5 = xa_air_m4b_tramp_try_ffi_unwind(FfiP, _Th4),
    xa_air_m4b_tramp_try_ir_c(_Th5).

%% Try trampoline segment A: rt_catch_barrier, rt_bad_ret, rt_unwind_return, and rt_b_xa_try entry through the
%% TC state saves into its frame.
xa_air_m4b_tramp_try_ir_a(Acc) ->
    xa_asm(
        Acc,
        label("rt_catch_barrier"),
        push(0),
        push(1),
        push(2),
        mov_rgs(1, 208),
        cmp_ri(1, 0),
        jcc("e", ".Lm4b_cb_zero"),
        lea_rm(2, 1, 32),
        mov_rgs(0, 0),
        add_ri(0, 63392),
        cmp_rr(2, 0),
        jcc("ne", ".Lm4b_cb_nj"),
        mov_rgs(2, 0),
        add_ri(2, 66624),
        jmp(".Lm4b_cb_push"),
        label(".Lm4b_cb_nj"),
        cmp_rr(2, 0),
        jcc("b", ".Lm4b_cb_push"),
        mov_rgs(0, 0),
        add_ri(0, 69632),
        cmp_rr(2, 0),
        jcc("ae", "rt_err_catch_depth"),
        jmp(".Lm4b_cb_push"),
        label(".Lm4b_cb_zero"),
        mov_rgs(2, 0),
        add_ri(2, 8704),
        label(".Lm4b_cb_push"),
        mov_mr(2, 0, 1),
        mov_mr(2, 8, 5),
        lea_rm(0, 4, 32),
        mov_mr(2, 16, 0),
        lea_rip(0, "rt_bad_ret"),
        mov_mr(2, 24, 0),
        mov_gsr(208, 2),
        pop(2),
        pop(1),
        pop(0),
        ret(),
        label("rt_bad_ret"),
        lea_rip(7, "m4b_msg_bad_ret"),
        add_ri(7, 2),
        jmp("rt_fatal_str"),
        label("rt_unwind_return"),
        mov_rgs(9, 208),
        cmp_ri(9, 0),
        jcc("e", "rt_bad_ret"),
        mov_rgs(0, 65496),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_ur_noar"),
        push(7),
        push(9),
        mov_rr(10, 4),
        and_ri(4, -16),
        push(10),
        sub_ri(4, 8),
        mov_rm(7, 9, 8),
        mov_rr(6, 9),
        call("rt_arena_unwind_to"),
        add_ri(4, 8),
        pop(10),
        mov_rr(4, 10),
        pop(9),
        pop(7),
        label(".Lm4b_ur_noar"),
        mov_rm(10, 9, 0),
        mov_gsr(208, 10),
        mov_rm(5, 9, 8),
        mov_rm(4, 9, 16),
        mov_ri(11, 0),
        mov_gsr(224, 11),
        mov_rm(11, 9, 24),
        mov_rr(0, 7),
        jmp_r(11),
        label("rt_b_xa_try"),
        mov_rgs(0, 320),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_try_mok"),
        cmp_ri(0, 3),
        jcc("ne", ".Lm4b_try_nested"),
        label(".Lm4b_try_mok"),
        mov_rr(0, 7),
        and_ri(0, 7),
        cmp_ri(0, 4),
        jcc("ne", ".Lm4b_try_notfn"),
        mov_rgs(0, 504),
        cmp_rr(4, 0),
        jcc("be", "rt_sb_stack_err"),
        push(5),
        mov_rr(5, 4),
        push_i(5),
        push(3),
        push(14),
        push(15),
        push(7),
        push_i(7),
        sub_ri(4, 176),
        mov_rgs(8, 320),
        mov_mr(5, -56, 8),
        mov_rgs(8, 344),
        mov_mr(5, -64, 8),
        mov_rgs(8, 352),
        mov_mr(5, -72, 8),
        mov_rgs(8, 360),
        mov_mr(5, -80, 8),
        mov_rgs(8, 376),
        mov_mr(5, -88, 8),
        mov_rgs(8, 384),
        mov_mr(5, -96, 8),
        mov_rgs(8, 392),
        mov_mr(5, -104, 8),
        mov_rgs(8, 208),
        mov_mr(5, -112, 8),
        mov_rgs(8, 224),
        mov_mr(5, -120, 8),
        mov_rgs(8, 504),
        mov_mr(5, -128, 8),
        mov_rgs(8, 65496),
        mov_mr(5, -136, 8),
        mov_rgs(8, 496),
        mov_mr(5, -144, 8),
        mov_rgs(8, 63400),
        mov_mr(5, -152, 8),
        mov_rgs(8, 65528),
        mov_mr(5, -160, 8),
        mov_rgs(8, 69696),
        mov_mr(5, -168, 8),
        mov_rgs(8, 63408),
        mov_mr(5, -176, 8),
        mov_rgs(8, 69656),
        mov_mr(5, -184, 8),
        mov_rgs(8, 69664),
        mov_mr(5, -192, 8),
        mov_rgs(8, 69672),
        mov_mr(5, -200, 8),
        mov_rgs(8, 69680),
        mov_mr(5, -208, 8),
        mov_rgs(8, 69688),
        mov_mr(5, -216, 8)
    ).

%% Save TC[70064] (ffi-cleanup-top) into the free try-frame slot [rbp-224] when ffi-p.
xa_air_m4b_tramp_try_ffi_save(FfiP, Acc) ->
    case al_truthy(FfiP) of
        true -> xa_asm(Acc, mov_rgs(8, 70064), mov_mr(5, -224, 8));
        false -> Acc
    end.

%% Try trampoline segment B: catch barrier and handler install, thunk call, normal-return restore, and the
%% rt_try_catch TC restore.
xa_air_m4b_tramp_try_ir_b(Acc) ->
    xa_asm(
        Acc,
        call("rt_catch_barrier"),
        mov_gsr(344, 5),
        mov_gsr(352, 4),
        lea_rip(0, "rt_try_catch"),
        mov_gsr(360, 0),
        mov_gsr(376, 3),
        mov_gsr(384, 14),
        mov_gsr(392, 15),
        mov_ri(0, 0),
        mov_gsr(69656, 0),
        mov_gsr(69664, 0),
        mov_gsr(69672, 0),
        mov_gsr(69680, 0),
        mov_gsr(69688, 0),
        mov_gsr(69696, 0),
        mov_rgs(0, 400),
        mov_gsr(63408, 0),
        mov_rr(0, 4),
        sub_ri(0, 1048576),
        cmp_rr(0, 4),
        jcc("b", ".Lm4b_try_nw"),
        mov_ri(0, 0),
        label(".Lm4b_try_nw"),
        mov_rgs(1, 504),
        cmp_ri(1, 0),
        jcc("e", ".Lm4b_try_fok"),
        cmp_rr(0, 1),
        jcc("ae", ".Lm4b_try_fok"),
        mov_rr(0, 1),
        label(".Lm4b_try_fok"),
        mov_gsr(504, 0),
        mov_ri(0, 3),
        mov_gsr(320, 0),
        mov_rm(7, 5, -40),
        mov_ri(6, 0),
        mov_rr(2, 4),
        call("rt_call_clo"),
        mov_mr(5, -40, 0),
        mov_rm(8, 5, -56),
        mov_gsr(320, 8),
        mov_rm(8, 5, -64),
        mov_gsr(344, 8),
        mov_rm(8, 5, -72),
        mov_gsr(352, 8),
        mov_rm(8, 5, -80),
        mov_gsr(360, 8),
        mov_rm(8, 5, -88),
        mov_gsr(376, 8),
        mov_rm(8, 5, -96),
        mov_gsr(384, 8),
        mov_rm(8, 5, -104),
        mov_gsr(392, 8),
        mov_rm(8, 5, -112),
        mov_gsr(208, 8),
        mov_rm(8, 5, -120),
        mov_gsr(224, 8),
        mov_rm(8, 5, -128),
        mov_gsr(504, 8),
        mov_rm(8, 5, -144),
        mov_gsr(496, 8),
        mov_rm(8, 5, -152),
        mov_gsr(63400, 8),
        mov_rm(8, 5, -160),
        mov_gsr(65528, 8),
        mov_rm(8, 5, -168),
        mov_gsr(69696, 8),
        mov_rm(8, 5, -176),
        mov_gsr(63408, 8),
        mov_rm(8, 5, -184),
        mov_gsr(69656, 8),
        mov_rm(8, 5, -192),
        mov_gsr(69664, 8),
        mov_rm(8, 5, -200),
        mov_gsr(69672, 8),
        mov_rm(8, 5, -208),
        mov_gsr(69680, 8),
        mov_rm(8, 5, -216),
        mov_gsr(69688, 8),
        mov_ri(8, 0),
        mov_gsr(200, 8),
        lea_rip(7, "m4b_str_ok_raw"),
        mov_ri(6, 2),
        call("rt_intern_buf"),
        mov_mr(5, -48, 0),
        jmp(".Lm4b_try_mkvec"),
        label("rt_try_catch"),
        mov_rm(3, 5, -16),
        mov_rm(14, 5, -24),
        mov_rm(15, 5, -32),
        mov_mr(5, -40, 0),
        mov_rm(8, 5, -56),
        mov_gsr(320, 8),
        mov_rm(8, 5, -64),
        mov_gsr(344, 8),
        mov_rm(8, 5, -72),
        mov_gsr(352, 8),
        mov_rm(8, 5, -80),
        mov_gsr(360, 8),
        mov_rm(8, 5, -88),
        mov_gsr(376, 8),
        mov_rm(8, 5, -96),
        mov_gsr(384, 8),
        mov_rm(8, 5, -104),
        mov_gsr(392, 8),
        mov_rm(8, 5, -112),
        mov_gsr(208, 8),
        mov_rm(8, 5, -120),
        mov_gsr(224, 8),
        mov_rm(8, 5, -128),
        mov_gsr(504, 8),
        mov_rm(8, 5, -144),
        mov_gsr(496, 8),
        mov_rm(8, 5, -152),
        mov_gsr(63400, 8),
        mov_rm(8, 5, -160),
        mov_gsr(65528, 8),
        mov_rm(8, 5, -168),
        mov_gsr(69696, 8),
        mov_rm(8, 5, -176),
        mov_gsr(63408, 8),
        mov_rm(8, 5, -184),
        mov_gsr(69656, 8),
        mov_rm(8, 5, -192),
        mov_gsr(69664, 8),
        mov_rm(8, 5, -200),
        mov_gsr(69672, 8),
        mov_rm(8, 5, -208),
        mov_gsr(69680, 8),
        mov_rm(8, 5, -216),
        mov_gsr(69688, 8),
        mov_ri(8, 0),
        mov_gsr(200, 8)
    ).

%% On a caught trap, unwind the c-str cleanup list back to the top saved at try entry when ffi-p.
xa_air_m4b_tramp_try_ffi_unwind(FfiP, Acc) ->
    case al_truthy(FfiP) of
        true ->
            xa_asm(
                Acc,
                mov_rgs(0, 70064),
                mov_rm(7, 5, -224),
                cmp_rr(0, 7),
                jcc("e", ".Lm4b_try_noffi"),
                call("rt_ffi_cleanup_unwind"),
                label(".Lm4b_try_noffi")
            );
        false -> Acc
    end.

%% Try trampoline segment C: arena unwind, result vector build, epilogue, and the error entry stubs.
xa_air_m4b_tramp_try_ir_c(Acc) ->
    xa_asm(
        Acc,
        mov_rgs(0, 65496),
        mov_rm(1, 5, -136),
        cmp_rr(0, 1),
        jcc("be", ".Lm4b_try_noar"),
        mov_rr(7, 5),
        mov_ri(6, 0),
        call("rt_arena_unwind_to"),
        label(".Lm4b_try_noar"),
        lea_rip(7, "m4b_str_err_raw"),
        mov_ri(6, 3),
        call("rt_intern_buf"),
        mov_mr(5, -48, 0),
        label(".Lm4b_try_mkvec"),
        mov_ri(7, 2),
        lea_rm(6, 5, -48),
        call("rt_b_vec"),
        mov_rm(3, 5, -16),
        mov_rm(14, 5, -24),
        mov_rm(15, 5, -32),
        mov_rr(4, 5),
        pop(5),
        ret(),
        label(".Lm4b_try_notfn"),
        lea_rip(7, "m4b_msg_bad_try"),
        add_ri(7, 2),
        jmp("rt_fatal_str"),
        label(".Lm4b_try_nested"),
        lea_rip(7, "m4b_msg_sb_try"),
        add_ri(7, 2),
        jmp("rt_fatal_str")
    ).

%% Drop the first n elements of list xs (tail-recursive).
xa_air_m4b_drop_n(N, Xs) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xa_air_m4b_drop_n((N - 1), al_cdr(Xs))
    end.

%% Patch forward numeric M4b try/unwind IR for tc-r15: push 15 (18 15) becomes push-i 7 (20 7); r15 save/reload is dropped.
%% The 14-instruction realigned arena-unwind call of rt_unwind_return (push rdi; push r9; ...; pop rdi) becomes a call
%% to rt_m4b_ur_arena_r15, an rbp-framed helper whose Win64 SEH record can describe its dynamic stack alignment.
xa_air_m4b_patch_r15_try_loop(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Ir),
            case (Ins =:= [18, 15]) of
                true -> xa_air_m4b_patch_r15_try_loop(al_cdr(Ir), al_cons([20, 7], Acc));
                false -> case ((Ins =:= [18, 7]) andalso
                    al_pairp(al_cdr(Ir)) andalso
                    (al_car(al_cdr(Ir)) =:= [18, 9]) andalso
                    (al_nth(8, Ir) =:= [9, "rt_arena_unwind_to"]) andalso
                    (al_nth(13, Ir) =:= [19, 7])) of
                    true -> xa_air_m4b_patch_r15_try_loop(xa_air_m4b_drop_n(14, Ir), al_cons([9, "rt_m4b_ur_arena_r15"], Acc));
                    false -> case ((Ins =:= [71, 392, 15]) orelse (Ins =:= [2, 15, 5, -32])) of
                        true -> xa_air_m4b_patch_r15_try_loop(al_cdr(Ir), Acc);
                        false -> xa_air_m4b_patch_r15_try_loop(al_cdr(Ir), al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Take instructions from forward IR `ir` up to `(0 stop-lbl)`, returning reversed onto `acc`.
% local
xa_air_m4b_take_until_lbl(Ir, StopLbl, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Ir)) andalso
            (al_car(al_car(Ir)) =:= 0) andalso
            (al_nth(1, al_car(Ir)) =:= StopLbl)) of
            true -> Acc;
            false -> xa_air_m4b_take_until_lbl(al_cdr(Ir), StopLbl, al_cons(al_car(Ir), Acc))
        end
    end.

%% Emit only `rt_catch_barrier`, `rt_bad_ret`, and `rt_unwind_return` (without `rt_b_xa_try`), honoring `tc-r15-p`.
xa_air_m4b_tramp_catch_only_ir_td(Acc, TcR15P) ->
    Fwd = lists:reverse(xa_air_m4b_take_until_lbl(lists:reverse(xa_air_m4b_tramp_try_ir_a(nil)), "rt_b_xa_try", nil)),
    case al_truthy(TcR15P) of
        true ->
            xa_asm(
                xa_rev_prepend(xa_air_m4b_patch_r15_try_loop(Fwd, nil), Acc),
                label("rt_m4b_ur_arena_r15"),
                push(5),
                mov_rr(5, 4),
                push(7),
                push(9),
                and_ri(4, -16),
                mov_rm(7, 9, 8),
                mov_rr(6, 9),
                call("rt_arena_unwind_to"),
                lea_rm(4, 5, -16),
                pop(9),
                pop(7),
                pop(5),
                ret()
            );
        false -> xa_rev_prepend(Fwd, Acc)
    end.

%% Emit M4b try/unwind trampolines with optional tc-r15 2-root mode (preserving exact stack frame offsets); ffi-p
%% selects the try trampoline that also unwinds c-str FFI buffers (see xa-air-m4b-tramp-try-unwind-ir-opts).
xa_air_m4b_tramp_try_unwind_ir_td(Acc, TcR15P, FfiP) ->
    case al_truthy(TcR15P) of
        true ->
            xa_asm(
                xa_rev_prepend(
                    xa_air_m4b_patch_r15_try_loop(lists:reverse(xa_air_m4b_tramp_try_unwind_ir_opts(nil, FfiP)), nil),
                    Acc
                ),
                label("rt_m4b_ur_arena_r15"),
                push(5),
                mov_rr(5, 4),
                push(7),
                push(9),
                and_ri(4, -16),
                mov_rm(7, 9, 8),
                mov_rr(6, 9),
                call("rt_arena_unwind_to"),
                lea_rm(4, 5, -16),
                pop(9),
                pop(7),
                pop(5),
                ret()
            );
        false -> xa_air_m4b_tramp_try_unwind_ir_opts(Acc, FfiP)
    end.

%% Emit M4b concurrency and sandbox trampolines for target flags: x86-64 Android (android-p, tc-r15) gets a raw-mode
%% `rt_jit_invoke_tramp` that tail-jumps to the entry with its arguments unpacked (the actor error hook runs through
%% it, so a trapping actor unwinds to its catch point instead of exiting the process) and returns nil for every
%% sandboxed (!jit) mode; Win64 and SysV keep xa-air-m4b-tramp-par-sb-ir-opts.
xa_air_m4b_tramp_par_sb_ir_td(Acc, TcR15P, AndroidP) ->
    case (al_truthy(TcR15P) andalso al_truthy(AndroidP)) of
        true ->
            xa_asm(
                Acc,
                label("rt_clone_thread"),
                mov_ri(0, -38),
                ret(),
                label("rt_sb_longjmp"),
                mov_rr(0, 7),
                mov_rgs(5, 344),
                mov_rgs(4, 352),
                mov_rgs(3, 376),
                mov_rgs(14, 384),
                mov_rgs(11, 360),
                jmp_r(11),
                label("rt_jit_invoke_tramp"),
                cmp_ri(1, 0),
                jcc("ne", ".Lm4b_jit_r15_deny"),
                mov_ri(0, 0),
                mov_gsr(200, 0),
                mov_rr(11, 7),
                jmp(".Lm4b_cclo_unpack"),
                label(".Lm4b_jit_r15_deny"),
                mov_ri(0, 7),
                ret()
            );
        false -> xa_air_m4b_tramp_par_sb_ir_opts(Acc, TcR15P)
    end.

%% Emit M4b concurrency and sandbox trampolines with optional tc-r15 mode (no Linux syscall/arch_prctl or r15 clobber).
xa_air_m4b_tramp_par_sb_ir_opts(Acc, TcR15P) ->
    case al_truthy(TcR15P) of
        true ->
            xa_asm(
                Acc,
                label("rt_clone_thread"),
                mov_ri(0, -38),
                ret(),
                label("rt_sb_longjmp"),
                mov_rr(0, 7),
                mov_rgs(5, 344),
                mov_rgs(4, 352),
                mov_rgs(3, 376),
                mov_rgs(14, 384),
                mov_rgs(11, 360),
                jmp_r(11),
                label("rt_jit_invoke_tramp"),
                mov_ri(0, 7),
                ret()
            );
        false -> xa_air_m4b_tramp_par_sb_ir(Acc)
    end.

%% Emit M4b concurrency and sandbox trampolines: `rt_clone_thread` (Linux `clone`), `rt_sb_longjmp`, and `rt_jit_invoke_tramp`.
xa_air_m4b_tramp_par_sb_ir(Acc) ->
    _Th1 = Acc,
    _Th2 = xa_air_m4b_tramp_par_sb_ir_a(_Th1),
    _Th3 = xa_air_m4b_tramp_par_sb_ir_b(_Th2),
    xa_air_m4b_tramp_par_sb_ir_c(_Th3).

%% Segment A of `xa-air-m4b-tramp-par-sb-ir`: emits `rt_clone_thread`, `rt_sb_longjmp`, `rt_jit_invoke_tramp`.
xa_air_m4b_tramp_par_sb_ir_a(Acc) ->
    xa_asm(
        Acc,
        label("rt_clone_thread"),
        and_ri(2, -16),
        sub_ri(2, 32),
        mov_mr(2, 0, 7),
        mov_mr(2, 8, 6),
        mov_mr(2, 16, 1),
        mov_ri(0, 0),
        mov_mr(2, 24, 0),
        mov_ri(7, 331520),
        mov_rr(6, 2),
        mov_ri(2, 0),
        mov_ri(10, 0),
        mov_ri(8, 0),
        mov_ri(0, 56),
        syscall(),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_ct_parent"),
        mov_rm(14, 4, 0),
        mov_rm(15, 4, 8),
        mov_rm(3, 4, 16),
        add_ri(4, 32),
        mov_ri(7, 4097),
        mov_rr(6, 3),
        mov_ri(0, 158),
        syscall(),
        cmp_ri(0, 0),
        jcc("l", ".Lm4b_ct_fail"),
        mov_gsr(0, 3),
        mov_ri(5, 0),
        mov_rgs(12, 16),
        mov_rgs(13, 24),
        mov_rgs(0, 504),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_ct_slok"),
        mov_rr(0, 4),
        sub_ri(0, 262144),
        mov_gsr(504, 0),
        label(".Lm4b_ct_slok"),
        mov_rr(0, 14),
        mov_rr(7, 15),
        mov_ri(3, 7),
        mov_ri(14, 7),
        mov_ri(15, 7),
        call_r(0),
        xor_rr(7, 7),
        mov_ri(0, 60),
        syscall(),
        label(".Lm4b_ct_fail"),
        mov_ri(7, 1),
        mov_ri(0, 60),
        syscall(),
        label(".Lm4b_ct_parent"),
        ret(),
        label("rt_sb_longjmp"),
        mov_rr(0, 7),
        mov_rgs(5, 344),
        mov_rgs(4, 352),
        mov_rgs(3, 376),
        mov_rgs(14, 384),
        mov_rgs(15, 392),
        mov_rgs(11, 360),
        jmp_r(11),
        label("rt_jit_invoke_tramp"),
        mov_rgs(10, 512),
        mov_ri(0, 0),
        mov_gsr(200, 0),
        cmp_ri(1, 0),
        jcc("ne", ".Lm4b_jit_sb"),
        mov_rr(11, 7),
        jmp(".Lm4b_cclo_unpack"),
        label(".Lm4b_jit_sb"),
        mov_rgs(0, 504),
        cmp_rr(4, 0),
        jcc("be", "rt_sb_stack_err"),
        push(5),
        mov_rr(5, 4),
        push_i(5),
        push(3),
        push(14),
        push(15),
        push_i(7),
        push_i(7),
        sub_ri(4, 192),
        mov_mr(5, -56, 7),
        mov_mr(5, -64, 6),
        mov_mr(5, -72, 2),
        mov_mr(5, -80, 1),
        mov_mr(5, -88, 8),
        mov_mr(5, -96, 9),
        mov_mr(5, -104, 10),
        mov_rgs(11, 320),
        mov_mr(5, -112, 11),
        mov_rgs(11, 344),
        mov_mr(5, -120, 11),
        mov_rgs(11, 352)
    ).

%% Segment B of `xa-air-m4b-tramp-par-sb-ir`: continues `rt_jit_invoke_tramp` (`.Lm4b_jit_stk` .. `.Lm4b_jit_invoke`).
xa_air_m4b_tramp_par_sb_ir_b(Acc) ->
    xa_asm(
        Acc,
        mov_mr(5, -128, 11),
        mov_rgs(11, 360),
        mov_mr(5, -136, 11),
        mov_rgs(11, 376),
        mov_mr(5, -144, 11),
        mov_rgs(11, 384),
        mov_mr(5, -152, 11),
        mov_rgs(11, 392),
        mov_mr(5, -160, 11),
        mov_rgs(11, 208),
        mov_mr(5, -168, 11),
        mov_rgs(11, 224),
        mov_mr(5, -176, 11),
        mov_rgs(11, 496),
        mov_mr(5, -184, 11),
        mov_rgs(11, 504),
        mov_mr(5, -192, 11),
        mov_rgs(11, 65496),
        mov_mr(5, -200, 11),
        mov_rgs(11, 408),
        mov_mr(5, -208, 11),
        mov_rgs(11, 416),
        mov_mr(5, -216, 11),
        mov_rgs(11, 424),
        mov_mr(5, -224, 11),
        mov_rgs(11, 368),
        mov_mr(5, -232, 11),
        call("rt_catch_barrier"),
        mov_gsr(344, 5),
        mov_gsr(352, 4),
        lea_rip(0, "rt_sb_catch"),
        mov_gsr(360, 0),
        mov_gsr(376, 3),
        mov_gsr(384, 14),
        mov_gsr(392, 15),
        mov_rm(0, 5, -88),
        mov_gsr(328, 0),
        mov_rm(0, 5, -96),
        mov_gsr(336, 0),
        mov_rm(0, 5, -104),
        mov_gsr(496, 0),
        mov_rm(0, 5, -80),
        mov_gsr(320, 0),
        cmp_ri(0, 2),
        jcc("ne", ".Lm4b_jit_stk"),
        mov_gsr(408, 12),
        mov_gsr(368, 13),
        mov_ri(0, 0),
        mov_gsr(416, 0),
        mov_gsr(424, 0),
        mov_rr(0, 12),
        mov_rm(1, 5, -96),
        add_rr(0, 1),
        jcc("b", ".Lm4b_jit_stk"),
        cmp_rr(0, 13),
        jcc("ae", ".Lm4b_jit_stk"),
        mov_rr(13, 0),
        label(".Lm4b_jit_stk"),
        mov_rgs(0, 65472),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_jit_hstk"),
        mov_gsr(504, 0),
        add_ri(0, 16646128),
        mov_rr(4, 0),
        jmp(".Lm4b_jit_invoke"),
        label(".Lm4b_jit_hstk"),
        mov_rr(0, 4),
        mov_ri(1, 1048576),
        cmp_rr(0, 1),
        jcc("ae", ".Lm4b_jit_sub"),
        mov_ri(0, 0),
        jmp(".Lm4b_jit_max"),
        label(".Lm4b_jit_sub"),
        sub_rr(0, 1),
        label(".Lm4b_jit_max"),
        mov_rgs(1, 504),
        cmp_rr(1, 0),
        jcc("ae", ".Lm4b_jit_invoke"),
        mov_gsr(504, 0),
        label(".Lm4b_jit_invoke"),
        mov_rm(11, 5, -56),
        mov_rm(6, 5, -64),
        mov_rm(2, 5, -72),
        call(".Lm4b_cclo_unpack"),
        mov_rgs(4, 352),
        mov_mr(5, -40, 0),
        mov_rm(0, 5, -80),
        cmp_ri(0, 2),
        jcc("ne", ".Lm4b_jit_rst"),
        mov_rgs(0, 368),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_jit_rst"),
        mov_rr(13, 0)
    ).

%% Segment C of `xa-air-m4b-tramp-par-sb-ir`: finishes `rt_jit_invoke_tramp`, then emits `rt_sb_catch`.
xa_air_m4b_tramp_par_sb_ir_c(Acc) ->
    xa_asm(
        Acc,
        label(".Lm4b_jit_rst"),
        mov_rm(8, 5, -112),
        mov_gsr(320, 8),
        mov_rm(8, 5, -120),
        mov_gsr(344, 8),
        mov_rm(8, 5, -128),
        mov_gsr(352, 8),
        mov_rm(8, 5, -136),
        mov_gsr(360, 8),
        mov_rm(8, 5, -144),
        mov_gsr(376, 8),
        mov_rm(8, 5, -152),
        mov_gsr(384, 8),
        mov_rm(8, 5, -160),
        mov_gsr(392, 8),
        mov_rm(8, 5, -168),
        mov_gsr(208, 8),
        mov_rm(8, 5, -176),
        mov_gsr(224, 8),
        mov_rm(8, 5, -184),
        mov_gsr(496, 8),
        mov_rm(8, 5, -192),
        mov_gsr(504, 8),
        mov_rm(8, 5, -232),
        mov_gsr(368, 8),
        mov_ri(8, 0),
        mov_gsr(200, 8),
        mov_rgs(0, 65496),
        mov_rm(1, 5, -200),
        cmp_rr(0, 1),
        jcc("be", ".Lm4b_jit_noar"),
        mov_rm(7, 5, -200),
        mov_ri(6, 0),
        call("rt_arena_unwind_to_depth"),
        label(".Lm4b_jit_noar"),
        lea_rip(7, "m4b_str_ok_raw"),
        mov_ri(6, 2),
        call("rt_intern_buf"),
        mov_mr(5, -48, 0),
        jmp(".Lm4b_jit_mkvec"),
        label("rt_sb_catch"),
        mov_rm(3, 5, -16),
        mov_rm(14, 5, -24),
        mov_rm(15, 5, -32),
        mov_mr(5, -40, 0),
        mov_rm(0, 5, -80),
        cmp_ri(0, 2),
        jcc("ne", ".Lm4b_jcat_rst"),
        mov_rgs(0, 368),
        cmp_ri(0, 0),
        jcc("e", ".Lm4b_jcat_rst"),
        mov_rr(13, 0),
        label(".Lm4b_jcat_rst"),
        mov_rm(8, 5, -112),
        mov_gsr(320, 8),
        mov_rm(8, 5, -120),
        mov_gsr(344, 8),
        mov_rm(8, 5, -128),
        mov_gsr(352, 8),
        mov_rm(8, 5, -136),
        mov_gsr(360, 8),
        mov_rm(8, 5, -144),
        mov_gsr(376, 8),
        mov_rm(8, 5, -152),
        mov_gsr(384, 8),
        mov_rm(8, 5, -160),
        mov_gsr(392, 8),
        mov_rm(8, 5, -168),
        mov_gsr(208, 8),
        mov_rm(8, 5, -176),
        mov_gsr(224, 8),
        mov_rm(8, 5, -184),
        mov_gsr(496, 8),
        mov_rm(8, 5, -192),
        mov_gsr(504, 8),
        mov_rm(8, 5, -232),
        mov_gsr(368, 8),
        mov_ri(8, 0),
        mov_gsr(200, 8),
        mov_rgs(0, 65496),
        mov_rm(1, 5, -200),
        cmp_rr(0, 1),
        jcc("be", ".Lm4b_jcat_noar"),
        mov_rm(7, 5, -200),
        mov_ri(6, 0),
        call("rt_arena_unwind_to_depth"),
        label(".Lm4b_jcat_noar"),
        lea_rip(7, "m4b_str_err_raw"),
        mov_ri(6, 3),
        call("rt_intern_buf"),
        mov_mr(5, -48, 0),
        label(".Lm4b_jit_mkvec"),
        mov_ri(7, 2),
        lea_rm(6, 5, -48),
        call("rt_b_vec"),
        mov_rm(3, 5, -16),
        mov_rm(14, 5, -24),
        mov_rm(15, 5, -32),
        mov_rr(4, 5),
        pop(5),
        ret()
    ).

%% Emit only the x86-64 SHA-NI multi-block SHA-256 compressor leaf `rt_sha256_blocks_shani(rdi=st_u32x8, rsi=blk, rdx=nblocks)`.
%% Frameless leaf: preserves all callee-saved registers and clobbers only rsi, rdx, r8, xmm0..xmm10, which are zeroed
%% before return so no hash state or message words survive.
xa_air_m4b_tramp_shani_only_ir(Acc) ->
    xa_asm(
        Acc,
        label("rt_sha256_blocks_shani"),
        cmp_ri(2, 0),
        jcc("le", ".Lm4b_shani_ret"),
        movdqu_xm(4, 7, 0),
        movdqu_xm(5, 7, 16),
        pshufd_xxi(4, 4, 27),
        pshufd_xxi(5, 5, 27),
        movdqa_xx(1, 5),
        punpckhqdq_xx(1, 4),
        movdqa_xx(2, 5),
        punpcklqdq_xx(2, 4),
        lea_rip(8, "m4b_shani_shuf"),
        movdqu_xm(8, 8, 0),
        lea_rip(8, "m4b_shani_k32"),
        movdqu_xm(11, 8, 0),
        movdqu_xm(12, 8, 16),
        movdqu_xm(13, 8, 32),
        movdqu_xm(14, 8, 48),
        align16(),
        label(".Lm4b_shani_blk_lp"),
        'xa-rt-act-emit-shani-64rounds-onto',
        add_ri(6, 64),
        sub_ri(2, 1),
        jcc("ne", ".Lm4b_shani_blk_lp"),
        movdqa_xx(4, 2),
        punpckhqdq_xx(4, 1),
        movdqa_xx(5, 2),
        punpcklqdq_xx(5, 1),
        pshufd_xxi(4, 4, 27),
        pshufd_xxi(5, 5, 27),
        movdqu_mx(7, 0, 4),
        movdqu_mx(7, 16, 5),
        pxor_xx(0, 0),
        pxor_xx(1, 1),
        pxor_xx(2, 2),
        pxor_xx(3, 3),
        pxor_xx(4, 4),
        pxor_xx(5, 5),
        pxor_xx(6, 6),
        pxor_xx(7, 7),
        pxor_xx(8, 8),
        pxor_xx(9, 9),
        pxor_xx(10, 10),
        pxor_xx(11, 11),
        pxor_xx(12, 12),
        pxor_xx(13, 13),
        pxor_xx(14, 14),
        label(".Lm4b_shani_ret"),
        ret()
    ).

%% Emit M4b x86-64 CRC32C and SHA-NI trampolines together (kept for callers that need both).
xa_air_m4b_tramp_shani_ir(Acc) ->
    xa_air_m4b_tramp_shani_only_ir(xa_rt_crc32c_hw_onto(Acc)).

%% Emit only `rt_clone_thread` (Linux `clone`), omitting `rt_sb_longjmp` and `rt_jit_invoke_tramp`.
xa_air_m4b_tramp_clone_only_ir(Acc) ->
    xa_asm(
        Acc,
        label("rt_clone_thread"),
        and_ri(2, -16),
        sub_ri(2, 32),
        mov_mr(2, 0, 7),
        mov_mr(2, 8, 6),
        mov_mr(2, 16, 1),
        mov_ri(0, 0),
        mov_mr(2, 24, 0),
        mov_ri(7, 331520),
        mov_rr(6, 2),
        mov_ri(2, 0),
        mov_ri(10, 0),
        mov_ri(8, 0),
        mov_ri(0, 56),
        syscall(),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_ct_parent"),
        mov_rm(14, 4, 0),
        mov_rm(15, 4, 8),
        mov_rm(3, 4, 16),
        add_ri(4, 32),
        mov_ri(7, 4097),
        mov_rr(6, 3),
        mov_ri(0, 158),
        syscall(),
        cmp_ri(0, 0),
        jcc("l", ".Lm4b_ct_fail"),
        mov_gsr(0, 3),
        mov_ri(5, 0),
        mov_rgs(12, 16),
        mov_rgs(13, 24),
        mov_rgs(0, 504),
        cmp_ri(0, 0),
        jcc("ne", ".Lm4b_ct_slok"),
        mov_rr(0, 4),
        sub_ri(0, 262144),
        mov_gsr(504, 0),
        label(".Lm4b_ct_slok"),
        mov_rr(0, 14),
        mov_rr(7, 15),
        mov_ri(3, 7),
        mov_ri(14, 7),
        mov_ri(15, 7),
        call_r(0),
        xor_rr(7, 7),
        mov_ri(0, 60),
        syscall(),
        label(".Lm4b_ct_fail"),
        mov_ri(7, 1),
        mov_ri(0, 60),
        syscall(),
        label(".Lm4b_ct_parent"),
        ret()
    ).

%% Emit compact non-JIT `rt_sb_longjmp` and raw-mode `rt_jit_invoke_tramp` (24 B; denies sandbox modes != 0).
xa_air_m4b_tramp_sblj_raw_ir(Acc, TcR15P) ->
    A1 = case al_truthy(TcR15P) of
        true ->
            xa_asm(
                Acc,
                label("rt_sb_longjmp"),
                mov_rr(0, 7),
                mov_rgs(5, 344),
                mov_rgs(4, 352),
                mov_rgs(3, 376),
                mov_rgs(14, 384),
                mov_rgs(11, 360),
                jmp_r(11)
            );
        false ->
            xa_asm(
                Acc,
                label("rt_sb_longjmp"),
                mov_rr(0, 7),
                mov_rgs(5, 344),
                mov_rgs(4, 352),
                mov_rgs(3, 376),
                mov_rgs(14, 384),
                mov_rgs(15, 392),
                mov_rgs(11, 360),
                jmp_r(11)
            )
    end,
    xa_asm(
        A1,
        label("rt_jit_invoke_tramp"),
        cmp_ri(1, 0),
        jcc("ne", ".Lm4b_jit_raw_deny"),
        mov_ri(0, 0),
        mov_gsr(200, 0),
        mov_rr(11, 7),
        jmp(".Lm4b_cclo_unpack"),
        label(".Lm4b_jit_raw_deny"),
        mov_ri(0, 7),
        ret()
    ).

%% Emit shaken x86-64 concurrency/sandbox trampolines for object builds (`--out-obj`).
xa_air_m4b_tramp_par_sb_ir_shaken(Acc, TcR15P, AndroidP, CloneP, SbljP, FullSbP) ->
    case al_truthy(FullSbP) of
        true -> xa_air_m4b_tramp_par_sb_ir_td(Acc, TcR15P, AndroidP);
        false -> A1 = case (not al_truthy(CloneP)) of
            true -> Acc;
            false -> case al_truthy(TcR15P) of
                true -> xa_asm(Acc, label("rt_clone_thread"), mov_ri(0, -38), ret());
                false -> xa_air_m4b_tramp_clone_only_ir(Acc)
            end
        end,
        case al_truthy(SbljP) of
            true -> xa_air_m4b_tramp_sblj_raw_ir(A1, TcR15P);
            false -> A1
        end
    end.

%% Assemble the x86-64 static ELF startup and trampoline prefix according to bitmask `mask`:
%% 1=cli-main, 2=gc_entry, 4=try/unwind, 8=clone_thread, 16=full-sb-jit, 32=tail_guard, 64=call_clo_vec, 128=dashdash, 256=sblj+raw-jit, 512=crc32c.
xa_air_m4b_trampoline_ir_mask(Mask) ->
    CliMainP = (not ((Mask band 1) =:= 0)),
    GcP = (not ((Mask band 2) =:= 0)),
    TryP = (not ((Mask band 4) =:= 0)),
    CloneP = (not ((Mask band 8) =:= 0)),
    FullSbP = (not ((Mask band 16) =:= 0)),
    TguardP = (not ((Mask band 32) =:= 0)),
    CvecP = (not ((Mask band 64) =:= 0)),
    DdP = (not ((Mask band 128) =:= 0)),
    SbljP = (not ((Mask band 256) =:= 0)),
    CrcP = (not ((Mask band 512) =:= 0)),
    CatchP = (not ((Mask band 1024) =:= 0)),
    WrP = (not ((Mask band 2048) =:= 0)),
    Sse41P = (not ((Mask band 4096) =:= 0)),
    A0 = xa_air_m4b_tramp_start_prefix_ir_opts(DdP, Sse41P, nil),
    A1 = xa_asm(
        A0,
        jcc(
            "e",
            case al_truthy(CliMainP) of
                true -> ".Lm4b_exit0";
                false -> ".Lm4b_nocli"
            end
        )
    ),
    A2 = xa_air_m4b_tramp_start_custom_ir(A1),
    A3 = case al_truthy(CliMainP) of
        true -> A2;
        false -> xa_air_m4b_tramp_start_generic_ir(A2)
    end,
    A4 = xa_air_m4b_tramp_cli_helpers_ir_opts(DdP, Sse41P, xa_air_m4b_tramp_start_exit_ir(A3)),
    A5 = case al_truthy(CliMainP) of
        true -> A4;
        false -> xa_air_m4b_tramp_cli_call_ir(A4)
    end,
    A6 = xa_air_m4b_tramp_clo_ir_shaken(A5, nil, GcP, TguardP, CvecP, WrP),
    A7 = case al_truthy(TryP) of
        true -> xa_air_m4b_tramp_try_unwind_ir(A6);
        false -> case al_truthy(CatchP) of
            true -> xa_air_m4b_tramp_catch_only_ir_td(A6, nil);
            false -> A6
        end
    end,
    A8 = case al_truthy(FullSbP) of
        true -> xa_air_m4b_tramp_par_sb_ir(A7);
        false -> B0 = case al_truthy(CloneP) of
            true -> xa_air_m4b_tramp_clone_only_ir(A7);
            false -> A7
        end,
        case al_truthy(SbljP) of
            true -> xa_air_m4b_tramp_sblj_raw_ir(B0, nil);
            false -> B0
        end
    end,
    A9 = case al_truthy(CrcP) of
        true -> xa_rt_crc32c_hw_onto(A8);
        false -> xa_rt_crc32c_detect_onto(A8)
    end,
    lists:reverse(A9).

%% Assemble the startup path, leaving out the generic dispatcher only for a proven custom CLI export.
xa_air_m4b_trampoline_ir_opts(CliMainP) ->
    xa_air_m4b_trampoline_ir_mask(
        case al_truthy(CliMainP) of
            true -> 7167;
            false -> 7166
        end
    ).

%% General-purpose trampoline layout used by JIT hosts and by template/self-test tooling.
xa_air_m4b_trampoline_ir() ->
    xa_air_m4b_trampoline_ir_opts(nil).

%% Concatenate a list of raw byte integers into a binary string for `(ascii ...)`.
% local
xa_rt_bmi2_bytes(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xa_rt_bmi2_bytes(al_cdr(Bs), al_cons(bytes_byte(al_car(Bs)), Acc))
    end.

%% Environment key whose value `1` makes `rt_ffi_bmi2_probe` pick the portable LEB128/ZigZag path (14 bytes).
xa_rt_bmi2_env_key() ->
    "ALIEN_NO_BMI2=".

%% Little-endian 32-bit word of env-key bytes `i..i+3`, so the probe's stack copy of the key always spells it
%% (hand-typed immediates once stored "ALIEN_NO?BMI2=" and silently ignored ALIEN_NO_BMI2=1).
% local
xa_rt_bmi2_key_le32(I) ->
    K = xa_rt_bmi2_env_key(),
    (al_at(K, I) bor (al_wrap((al_at(K, al_wrap((I + 1))) bsl 8)) bor (al_wrap((al_at(K, al_wrap((I + 2))) bsl 16)) bor al_wrap((al_at(K, al_wrap((I + 3))) bsl 24))))).

%% Emit `rt_ffi_bmi2_probe(rdi=dummy) -> rax` (1=BMI1+BMI2 available, 2=portable fallback).
% local
xa_rt_ffi_bmi2_probe_onto(Acc) ->
    xa_asm(
        Acc,
        label("rt_ffi_bmi2_probe"),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", ".Lbmi2_cpuid"),
        sub_ri(4, 24),
        mov_ri(0, xa_rt_bmi2_key_le32(0)),
        mov_mr32(4, 0, 0),
        mov_ri(0, xa_rt_bmi2_key_le32(4)),
        mov_mr32(4, 4, 0),
        mov_ri(0, xa_rt_bmi2_key_le32(8)),
        mov_mr32(4, 8, 0),
        mov_ri(0, al_at(xa_rt_bmi2_env_key(), 12)),
        mov_mr8(4, 12, 0),
        mov_ri(0, al_at(xa_rt_bmi2_env_key(), 13)),
        mov_mr8(4, 13, 0),
        label(".Lbmi2_env_lp"),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", ".Lbmi2_env_none"),
        add_ri(8, 8),
        mov_rr(10, 4),
        mov_ri(11, 14),
        label(".Lbmi2_env_cmp"),
        cmp_ri(11, 0),
        jcc("e", ".Lbmi2_env_hit"),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", ".Lbmi2_env_lp"),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp(".Lbmi2_env_cmp"),
        label(".Lbmi2_env_hit"),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 49),
        jcc("ne", ".Lbmi2_env_lp"),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("ne", ".Lbmi2_env_lp"),
        add_ri(4, 24),
        mov_ri(0, 2),
        ret(),
        label(".Lbmi2_env_none"),
        add_ri(4, 24),
        label(".Lbmi2_cpuid"),
        push(3),
        mov_ri(0, 0),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", ".Lbmi2_no"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        and_ri(3, 264),
        cmp_ri(3, 264),
        jcc("ne", ".Lbmi2_no"),
        pop(3),
        mov_ri(0, 1),
        ret(),
        label(".Lbmi2_no"),
        pop(3),
        mov_ri(0, 2),
        ret()
    ).

%% Emit `rt_ffi_leb128_dec_bmi2` part A: frameless 1-byte single fast path + bulk ZigZag array PEXT loop.
% local
xa_rt_ffi_bmi2_dec_arr_onto(Acc) ->
    PextRaxR11 = xa_rt_bmi2_bytes([196, 194, 250, 245, 195], nil),
    PextRaxRbx = xa_rt_bmi2_bytes([196, 226, 250, 245, 195], nil),
    xa_asm(
        Acc,
        label("rt_ffi_leb128_dec_bmi2"),
        cmp_ri(8, 0),
        jcc("ge", ".Lbd_multi"),
        cmp_rr(6, 2),
        jcc("ae", ".Lbd_err0"),
        movzx_rx8(0, 7, 6),
        cmp_ri(0, 128),
        jcc("ae", ".Lbd_multi"),
        cmp_ri(8, -1),
        jcc("e", ".Lbd_1b_raw"),
        mov_rr(10, 0),
        shr_ri(0, 1),
        and_ri(10, 1),
        neg_r(10),
        xor_rr(0, 10),
        label(".Lbd_1b_raw"),
        mov_mr(1, 0, 0),
        lea_rm(0, 6, 1),
        shl_ri(0, 3),
        ret(),
        label(".Lbd_err0"),
        mov_ri(0, -8),
        ret(),
        label(".Lbd_multi"),
        push(3),
        push(12),
        mov_rr(12, 1),
        add_rr(2, 7),
        add_rr(6, 7),
        cmp_ri(8, 0),
        jcc("e", ".Lbd_done"),
        mov_ri(9, -9187201950435737472),
        mov_ri(3, 9187201950435737471),
        cmp_ri(8, 0),
        jcc("l", ".Lbd_one"),
        label(".Lbd_arr_lp"),
        mov_rr(0, 2),
        sub_rr(0, 6),
        cmp_ri(0, 10),
        jcc("b", ".Lbd_arr_tail"),
        mov_rm(0, 6, 0),
        mov_rr(10, 0),
        not_r(10),
        and_rr(10, 9),
        jcc("e", ".Lbd_arr_910"),
        lea_rm(11, 10, -1),
        xor_rr(11, 10),
        and_rr(11, 3),
        ascii(PextRaxR11),
        bsf_rr(10, 10),
        add_ri(10, 1),
        shr_ri(10, 3),
        add_rr(6, 10),
        label(".Lbd_arr_zz"),
        mov_rr(11, 0),
        shr_ri(0, 1),
        and_ri(11, 1),
        neg_r(11),
        xor_rr(0, 11),
        mov_mr(12, 0, 0),
        add_ri(12, 8),
        sub_ri(8, 1),
        jcc("ne", ".Lbd_arr_lp"),
        jmp(".Lbd_done"),
        label(".Lbd_arr_910"),
        ascii(PextRaxRbx),
        movzx_rm8(10, 6, 8),
        cmp_ri(10, 128),
        jcc("ae", ".Lbd_arr_10"),
        shl_ri(10, 56),
        or_rr(0, 10),
        add_ri(6, 9),
        jmp(".Lbd_arr_zz"),
        label(".Lbd_arr_10"),
        and_ri(10, 127),
        shl_ri(10, 56),
        or_rr(0, 10),
        movzx_rm8(11, 6, 9),
        cmp_ri(11, 1),
        jcc("a", ".Lbd_err"),
        shl_ri(11, 63),
        or_rr(0, 11),
        add_ri(6, 10),
        jmp(".Lbd_arr_zz"),
        label(".Lbd_arr_tail"),
        xor_rr(0, 0),
        xor_rr(1, 1),
        label(".Lbd_at_b"),
        cmp_rr(6, 2),
        jcc("ae", ".Lbd_err"),
        movzx_rm8(10, 6, 0),
        add_ri(6, 1),
        cmp_ri(1, 63),
        jcc("e", ".Lbd_at_b9"),
        mov_rr(11, 10),
        and_ri(11, 127),
        shl_rcl(11),
        or_rr(0, 11),
        cmp_ri(10, 128),
        jcc("b", ".Lbd_at_st"),
        add_ri(1, 7),
        jmp(".Lbd_at_b"),
        label(".Lbd_at_b9"),
        cmp_ri(10, 1),
        jcc("a", ".Lbd_err"),
        shl_ri(10, 63),
        or_rr(0, 10),
        label(".Lbd_at_st"),
        mov_rr(11, 0),
        shr_ri(0, 1),
        and_ri(11, 1),
        neg_r(11),
        xor_rr(0, 11),
        mov_mr(12, 0, 0),
        add_ri(12, 8),
        sub_ri(8, 1),
        jcc("ne", ".Lbd_arr_tail"),
        jmp(".Lbd_done")
    ).

%% Emit `rt_ffi_leb128_dec_bmi2` part B: multi-byte single scalar PEXT decoder (-1 unsigned, -2 zigzag) + exit.
% local
xa_rt_ffi_bmi2_dec_one_onto(Acc) ->
    PextRaxR11 = xa_rt_bmi2_bytes([196, 194, 250, 245, 195], nil),
    PextRaxRbx = xa_rt_bmi2_bytes([196, 226, 250, 245, 195], nil),
    xa_asm(
        Acc,
        label(".Lbd_one"),
        mov_rr(0, 2),
        sub_rr(0, 6),
        cmp_ri(0, 10),
        jcc("b", ".Lbd_one_tail"),
        mov_rm(0, 6, 0),
        mov_rr(10, 0),
        not_r(10),
        and_rr(10, 9),
        jcc("e", ".Lbd_one_910"),
        lea_rm(11, 10, -1),
        xor_rr(11, 10),
        and_rr(11, 3),
        ascii(PextRaxR11),
        bsf_rr(10, 10),
        add_ri(10, 1),
        shr_ri(10, 3),
        add_rr(6, 10),
        jmp(".Lbd_one_st"),
        label(".Lbd_one_910"),
        ascii(PextRaxRbx),
        movzx_rm8(10, 6, 8),
        cmp_ri(10, 128),
        jcc("ae", ".Lbd_one_10"),
        shl_ri(10, 56),
        or_rr(0, 10),
        add_ri(6, 9),
        jmp(".Lbd_one_st"),
        label(".Lbd_one_10"),
        and_ri(10, 127),
        shl_ri(10, 56),
        or_rr(0, 10),
        movzx_rm8(11, 6, 9),
        cmp_ri(11, 1),
        jcc("a", ".Lbd_err"),
        shl_ri(11, 63),
        or_rr(0, 11),
        add_ri(6, 10),
        jmp(".Lbd_one_st"),
        label(".Lbd_one_tail"),
        xor_rr(0, 0),
        xor_rr(1, 1),
        label(".Lbd_ot_b"),
        cmp_rr(6, 2),
        jcc("ae", ".Lbd_err"),
        movzx_rm8(10, 6, 0),
        add_ri(6, 1),
        cmp_ri(1, 63),
        jcc("e", ".Lbd_ot_b9"),
        mov_rr(11, 10),
        and_ri(11, 127),
        shl_rcl(11),
        or_rr(0, 11),
        cmp_ri(10, 128),
        jcc("b", ".Lbd_one_st"),
        add_ri(1, 7),
        jmp(".Lbd_ot_b"),
        label(".Lbd_ot_b9"),
        cmp_ri(10, 1),
        jcc("a", ".Lbd_err"),
        shl_ri(10, 63),
        or_rr(0, 10),
        label(".Lbd_one_st"),
        cmp_ri(8, -1),
        jcc("e", ".Lbd_one_raw"),
        mov_rr(11, 0),
        shr_ri(0, 1),
        and_ri(11, 1),
        neg_r(11),
        xor_rr(0, 11),
        label(".Lbd_one_raw"),
        mov_mr(12, 0, 0),
        label(".Lbd_done"),
        mov_rr(0, 6),
        sub_rr(0, 7),
        shl_ri(0, 3),
        pop(12),
        pop(3),
        ret(),
        label(".Lbd_err"),
        mov_ri(0, -8),
        pop(12),
        pop(3),
        ret()
    ).

%% Emit `rt_ffi_leb128_enc_bmi2` part A: zero-push frameless array & 1-byte single encoder (atomic on cap full).
% local
xa_rt_ffi_bmi2_enc_arr_onto(Acc) ->
    xa_asm(
        Acc,
        label("rt_ffi_leb128_enc_bmi2"),
        cmp_ri(6, 0),
        jcc("ge", ".Lbe_arr_entry"),
        cmp_rr(1, 8),
        jcc("ae", ".Lbe_err0"),
        mov_rr(0, 7),
        cmp_ri(6, -1),
        jcc("e", ".Lbe_1b_chk"),
        mov_rr(10, 0),
        shl_ri(0, 1),
        sar_ri(10, 63),
        xor_rr(0, 10),
        label(".Lbe_1b_chk"),
        cmp_ri(0, 128),
        jcc("ae", ".Lbe_one_mb"),
        mov_xr8(2, 1, 0),
        lea_rm(0, 1, 1),
        shl_ri(0, 3),
        ret(),
        label(".Lbe_err0"),
        mov_ri(0, -8),
        ret(),
        label(".Lbe_arr_entry"),
        mov_rr(11, 2),
        add_rr(11, 1),
        add_rr(8, 2),
        cmp_ri(6, 0),
        jcc("e", ".Lbe_done"),
        label(".Lbe_arr_lp"),
        mov_rr(0, 8),
        sub_rr(0, 11),
        cmp_ri(0, 10),
        jcc("b", ".Lbe_arr_tail"),
        mov_rm(0, 7, 0),
        add_ri(7, 8),
        mov_rr(1, 0),
        shl_ri(0, 1),
        sar_ri(1, 63),
        xor_rr(0, 1),
        cmp_ri(0, 128),
        jcc("ae", ".Lbe_arr_mb"),
        mov_mr8(11, 0, 0),
        add_ri(11, 1),
        sub_ri(6, 1),
        jcc("ne", ".Lbe_arr_lp"),
        jmp(".Lbe_done"),
        label(".Lbe_arr_mb"),
        mov_rr(1, 0),
        or_ri(1, 128),
        mov_mr8(11, 0, 1),
        shr_ri(0, 7),
        add_ri(11, 1),
        cmp_ri(0, 128),
        jcc("ae", ".Lbe_arr_mb"),
        mov_mr8(11, 0, 0),
        add_ri(11, 1),
        sub_ri(6, 1),
        jcc("ne", ".Lbe_arr_lp"),
        jmp(".Lbe_done"),
        label(".Lbe_arr_tail"),
        mov_rm(0, 7, 0),
        add_ri(7, 8),
        mov_rr(1, 0),
        shl_ri(0, 1),
        sar_ri(1, 63),
        xor_rr(0, 1),
        mov_rr(9, 0),
        mov_ri(10, 1),
        label(".Lbe_at_cnt"),
        cmp_ri(9, 128),
        jcc("b", ".Lbe_at_chk"),
        shr_ri(9, 7),
        add_ri(10, 1),
        jmp(".Lbe_at_cnt"),
        label(".Lbe_at_chk"),
        mov_rr(9, 8),
        sub_rr(9, 11),
        cmp_rr(9, 10),
        jcc("b", ".Lbe_err0"),
        label(".Lbe_at_wr"),
        cmp_ri(0, 128),
        jcc("b", ".Lbe_at_last"),
        mov_rr(1, 0),
        or_ri(1, 128),
        mov_mr8(11, 0, 1),
        shr_ri(0, 7),
        add_ri(11, 1),
        jmp(".Lbe_at_wr"),
        label(".Lbe_at_last"),
        mov_mr8(11, 0, 0),
        add_ri(11, 1),
        sub_ri(6, 1),
        jcc("ne", ".Lbe_arr_tail"),
        jmp(".Lbe_done")
    ).

%% Emit `rt_ffi_leb128_enc_bmi2` part B: zero-push multi-byte single scalar encoder (atomic on cap full).
% local
xa_rt_ffi_bmi2_enc_one_onto(Acc) ->
    xa_asm(
        Acc,
        label(".Lbe_one_mb"),
        mov_rr(11, 2),
        add_rr(11, 1),
        add_rr(8, 2),
        mov_rr(9, 8),
        sub_rr(9, 11),
        cmp_ri(9, 10),
        jcc("b", ".Lbe_one_tail"),
        label(".Lbe_one_lp"),
        mov_rr(1, 0),
        or_ri(1, 128),
        mov_mr8(11, 0, 1),
        shr_ri(0, 7),
        add_ri(11, 1),
        cmp_ri(0, 128),
        jcc("ae", ".Lbe_one_lp"),
        mov_mr8(11, 0, 0),
        add_ri(11, 1),
        label(".Lbe_done"),
        mov_rr(0, 11),
        sub_rr(0, 2),
        shl_ri(0, 3),
        ret(),
        label(".Lbe_one_tail"),
        mov_rr(9, 0),
        mov_ri(10, 1),
        label(".Lbe_ot_cnt"),
        cmp_ri(9, 128),
        jcc("b", ".Lbe_ot_chk"),
        shr_ri(9, 7),
        add_ri(10, 1),
        jmp(".Lbe_ot_cnt"),
        label(".Lbe_ot_chk"),
        mov_rr(9, 8),
        sub_rr(9, 11),
        cmp_rr(9, 10),
        jcc("b", ".Lbe_err0"),
        jmp(".Lbe_one_lp")
    ).

%% True when any LEB128/ZigZag FFI runtime routine is in the shaken runtime routine set `rt-names`.
xa_rt_ffi_bmi2_needed_p(RtNames) ->
    ((not al_null(xa_sb_has_p("rt_ffi_read_leb128_core", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_ffi_read_zigzag_arr_core", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_ffi_write_leb128_core", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_ffi_write_zigzag_arr_core", RtNames)))).

%% True when any LEB128/ZigZag FFI runtime routine appears in AIR-L function list `fns`.
xa_rt_ffi_bmi2_needed_p_fns(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Nm = al_str(xa_air_fn_name(al_car(Fns))),
            case ((Nm =:= "rt_ffi_read_leb128_core") orelse
                (Nm =:= "rt_ffi_read_zigzag_arr_core") orelse
                (Nm =:= "rt_ffi_write_leb128_core") orelse
                (Nm =:= "rt_ffi_write_zigzag_arr_core")) of
                true -> true;
                false -> xa_rt_ffi_bmi2_needed_p_fns(al_cdr(Fns))
            end
    end.

%% Append the x86-64 BMI2 LEB128/ZigZag hardware leaf suite onto `base` if `rt-mod` includes any LEB128 core routine.
xa_rt_ffi_bmi2_maybe_append(Base, RtMod) ->
    case al_truthy(xa_rt_ffi_bmi2_needed_p_fns(xa_air_mod_funcs(RtMod))) of
        true -> xa_append_fast(Base, xa_rt_ffi_bmi2_x64_ir());
        false -> Base
    end.

%% Emit the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaf suite as an xa-asm IR list.
xa_rt_ffi_bmi2_x64_ir() ->
    lists:reverse(begin
    _Th1 = nil,
    _Th2 = xa_rt_ffi_bmi2_probe_onto(_Th1),
    _Th3 = xa_rt_ffi_bmi2_dec_arr_onto(_Th2),
    _Th4 = xa_rt_ffi_bmi2_dec_one_onto(_Th3),
    _Th5 = xa_rt_ffi_bmi2_enc_arr_onto(_Th4),
    xa_rt_ffi_bmi2_enc_one_onto(_Th5)
end).

%% Skip a feature's set-to-one block if the environment contains an exact override string.
%% Keep r8 (maximum CPUID leaf) and r9 (CPUID.1 ECX) live across the scan.
% local
xa_air_m4b_tramp_fpx_override(Word, Prefix, Disabled, Acc) ->
    Lp = (Prefix ++ "_next"),
    Cmp = (Prefix ++ "_cmp"),
    Done = (Prefix ++ "_done"),
    xa_asm(
        Acc,
        mov_rrip(11, "rt_cli_envp"),
        cmp_ri(11, 0),
        jcc("e", Done),
        label(Lp),
        mov_rm(1, 11, 0),
        add_ri(11, 8),
        cmp_ri(1, 0),
        jcc("e", Done),
        lea_rip(10, Word),
        label(Cmp),
        movzx_rm8(0, 1, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", Lp),
        cmp_ri(0, 0),
        jcc("e", Disabled),
        add_ri(1, 1),
        add_ri(10, 1),
        jmp(Cmp),
        label(Done)
    ).

%% Detect F16C independently of AVX2 or FMA, including operating system support for XMM/YMM state.
% local
xa_air_m4b_tramp_detect_f16c(Acc) ->
    A = xa_asm(
        Acc,
        mov_rr(10, 9),
        and_ri(10, 939524096),
        cmp_ri(10, 939524096),
        jcc("ne", ".Lm4b_cpu_chk_avx2"),
        xor_rr(1, 1),
        xgetbv(),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", ".Lm4b_cpu_chk_avx2")
    ),
    B = xa_air_m4b_tramp_fpx_override("m4b_env_force_no_f16c", ".Lm4b_no_f16c", ".Lm4b_cpu_chk_avx2", A),
    xa_asm(B, mov_ri(0, 1), mov_ripr("rt_has_f16c", 0), label(".Lm4b_cpu_chk_avx2")).

%% Env key that the emitted `rt_ffi_bmi2_probe` IR stores at `[rsp+0..)` before scanning envp, rebuilt from each
%% `mov-ri rax, imm` and the contiguous 4- or 1-byte rax store after it (self-test guard), or nil when not contiguous.
xa_rt_bmi2_probe_key(Ir, Imm, Acc, N) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            case ((Op =:= 0) andalso (al_nth(1, Ins) =:= ".Lbmi2_env_lp")) of
                true -> bytes_concat(lists:reverse(Acc));
                false -> case ((Op =:= 4) andalso (al_nth(1, Ins) =:= 0)) of
                    true -> xa_rt_bmi2_probe_key(al_cdr(Ir), al_nth(2, Ins), Acc, N);
                    false -> case ((Op =:= 136) andalso
                        (al_nth(1, Ins) =:= 4) andalso
                        (al_nth(2, Ins) =:= N) andalso
                        (al_nth(3, Ins) =:= 0)) of
                        true -> xa_rt_bmi2_probe_key(
                            al_cdr(Ir),
                            Imm,
                            [bytes_byte(((Imm bsr 24) band 255)) | [bytes_byte(((Imm bsr 16) band 255)) | [bytes_byte(((Imm bsr 8) band 255)) | al_cons(bytes_byte((Imm band 255)), Acc)]]],
                            al_wrap((N + 4))
                        );
                        false -> case ((Op =:= 39) andalso
                            (al_nth(1, Ins) =:= 4) andalso
                            (al_nth(2, Ins) =:= N) andalso
                            (al_nth(3, Ins) =:= 0)) of
                            true -> xa_rt_bmi2_probe_key(al_cdr(Ir), Imm, al_cons(bytes_byte((Imm band 255)), Acc), al_wrap((N + 1)));
                            false -> xa_rt_bmi2_probe_key(al_cdr(Ir), Imm, Acc, N)
                        end
                    end
                end
            end
    end.

%% Report whether target descriptor `td` enables the x86-64 Linux ELF zero-copy `c-str` leaf entry (`gs:` only).
xa_ffi_cstr_leaf_target_p(Td) ->
    case (Td =:= nil orelse Td =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_tgt_x64_p(Td)) of
                true ->
                    (not al_truthy(xa_tgt_tc_r15_p(Td)));
                false -> nil
            end
    end.

%% Report whether `ret-ty` is a scalar C return type supported by the zero-copy `c-str` leaf wrapper.
xa_ffi_cstr_ret_ok_p(RetTy) ->
    xa_be_x64_leaf_in_p(RetTy, ["i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "void"]).

%% Report whether `ret-ty` requires the AIR-L closure to prove a tagged fixnum return value.
xa_ffi_cstr_ret_fix_p(RetTy) ->
    xa_be_x64_leaf_in_p(RetTy, ["i64", "int", "u64", "c-ptr", "i32", "u32"]).

%% Check `export-c` signature eligibility: 1..6 SysV GPR params with at least one `c-str` and a supported scalar return.
xa_ffi_cstr_sig_ok_p(Params, RetTy, N, HasCstr) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> case al_truthy(HasCstr) of true -> xa_ffi_cstr_ret_ok_p(RetTy); false -> nil end;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (N >= 6) of
                true -> nil;
                false -> case (Fty =:= "c-str") of
                    true -> xa_ffi_cstr_sig_ok_p(al_cdr(Params), RetTy, al_wrap((N + 1)), true);
                    false -> case (al_truthy(xa_be_x64_leaf_int_fty_p(Fty)) orelse (Fty =:= "bool")) of
                        true -> xa_ffi_cstr_sig_ok_p(al_cdr(Params), RetTy, al_wrap((N + 1)), HasCstr);
                        false -> nil
                    end
                end
            end
    end.

%% Return SysV GPR numbers holding `c-str` parameters at root entry.
% local
xa_ffi_cstr_cstr_regs(Params, Gi, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            xa_ffi_cstr_cstr_regs(
                al_cdr(Params),
                al_wrap((Gi + 1)),
                case (xa_be_x64_param_fty(al_car(Params)) =:= "c-str") of
                    true -> al_cons(al_nth(Gi, [7, 6, 2, 1, 8, 9]), Acc);
                    false -> Acc
                end
            )
    end.

%% Count `c-str` parameters in `params`.
% local
xa_ffi_cstr_cnt_cstr(Params, N) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> N;
        false ->
            xa_ffi_cstr_cnt_cstr(
                al_cdr(Params),
                case (xa_be_x64_param_fty(al_car(Params)) =:= "c-str") of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Compute wrapper stack frame size `W >= raw` with `W % 16 == 8` (24 bytes for single `c-str` arg).
% local
xa_ffi_cstr_frame_size(Ng, Nc) ->
    case ((Ng =:= 1) andalso (Nc =:= 1)) of
        true -> 24;
        false ->
            Raw = al_wrap((al_wrap((Ng * 8)) + al_wrap((Nc * 24)))),
            Rem = (Raw band 15),
            case (Rem =< 8) of
                true -> al_wrap((al_wrap((Raw - Rem)) + 8));
                false -> al_wrap((al_wrap((Raw - Rem)) + 24))
            end
    end.

%% Emit NULL checks (`test r, r; je l-slow`) for every `c-str` parameter register onto reversed `acc`.
% local
xa_ffi_cstr_null_chks(Params, Gi, LSlow, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            Reg = al_nth(Gi, [7, 6, 2, 1, 8, 9]),
            xa_ffi_cstr_null_chks(
                al_cdr(Params),
                al_wrap((Gi + 1)),
                LSlow,
                case (Fty =:= "c-str") of
                    true -> [[5, "e", LSlow] | al_cons([28, Reg, Reg], Acc)];
                    false -> Acc
                end
            )
    end.

%% Save all original SysV C GPR arguments to `[rsp + i*8]` (or `[rsp + 16]` for the single `c-str` fast frame).
% local
xa_ffi_cstr_save_args(Ng, Nc, I, Acc) ->
    case ((Ng =:= 1) andalso (Nc =:= 1)) of
        true -> al_cons([3, 4, 16, 7], Acc);
        false -> case (I >= Ng) of
            true -> Acc;
            false -> xa_ffi_cstr_save_args(
                Ng,
                Nc,
                al_wrap((I + 1)),
                al_cons([3, 4, al_wrap((I * 8)), al_nth(I, [7, 6, 2, 1, 8, 9])], Acc)
            )
        end
    end.

%% Restore all original SysV C GPR arguments from the wrapper frame onto reversed `acc`.
% local
xa_ffi_cstr_restore_args(Ng, Nc, I, Acc) ->
    case ((Ng =:= 1) andalso (Nc =:= 1)) of
        true -> al_cons([2, 7, 4, 16], Acc);
        false -> case (I >= Ng) of
            true -> Acc;
            false -> xa_ffi_cstr_restore_args(
                Ng,
                Nc,
                al_wrap((I + 1)),
                al_cons([2, al_nth(I, [7, 6, 2, 1, 8, 9]), 4, al_wrap((I * 8))], Acc)
            )
        end
    end.

%% Emit `rt_lib_cstr_len` + 24-byte stack descriptor stores for each `c-str` parameter onto reversed `acc`.
% local
xa_ffi_cstr_emit_descs(Params, Gi, Ng, Nc, Doff, LBail, FirstP, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false -> case (not (xa_be_x64_param_fty(al_car(Params)) =:= "c-str")) of
            true -> xa_ffi_cstr_emit_descs(al_cdr(Params), al_wrap((Gi + 1)), Ng, Nc, Doff, LBail, FirstP, Acc);
            false -> OneCstr = ((Ng =:= 1) andalso (Nc =:= 1)),
            A0 = case (al_truthy(FirstP) andalso (Gi =:= 0)) of
                true -> Acc;
                false -> al_cons([2, 7, 4, al_wrap((Gi * 8))], Acc)
            end,
            A1 = begin
                _Th1 = A0,
                _Th2 = al_cons([9, "rt_lib_cstr_len"], _Th1),
                _Th3 = al_cons([28, 0, 0], _Th2),
                _Th4 = al_cons([5, "s", LBail], _Th3),
                _Th5 = al_cons([142, 4, Doff, -1], _Th4),
                al_cons([3, 4, al_wrap((Doff + 8)), 0], _Th5)
            end,
            A2 = case al_truthy(OneCstr) of
                true -> A1;
                false -> [[3, 4, al_wrap((Doff + 16)), 11] | al_cons([2, 11, 4, al_wrap((Gi * 8))], A1)]
            end,
            xa_ffi_cstr_emit_descs(
                al_cdr(Params),
                al_wrap((Gi + 1)),
                Ng,
                Nc,
                al_wrap((Doff + 24)),
                LBail,
                nil,
                A2
            )
        end
    end.

%% Load Alien argument registers `rdi..r9` from saved C args and stack borrowed descriptors onto reversed `acc`.
% local
xa_ffi_cstr_load_args(Params, Gi, Ng, Nc, Doff, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            Reg = al_nth(Gi, [7, 6, 2, 1, 8, 9]),
            case (Fty =:= "c-str") of
                true -> xa_ffi_cstr_load_args(
                    al_cdr(Params),
                    al_wrap((Gi + 1)),
                    Ng,
                    Nc,
                    al_wrap((Doff + 24)),
                    al_cons([14, Reg, 4, al_wrap((Doff + 2))], Acc)
                );
                false -> case ((Fty =:= "i64") orelse (Fty =:= "int") orelse (Fty =:= "u64") orelse (Fty =:= "c-ptr")) of
                    true -> xa_ffi_cstr_load_args(
                        al_cdr(Params),
                        al_wrap((Gi + 1)),
                        Ng,
                        Nc,
                        Doff,
                        [[34, Reg, 3] | al_cons([2, Reg, 4, al_wrap((Gi * 8))], Acc)]
                    );
                    false -> case (Fty =:= "i32") of
                        true -> xa_ffi_cstr_load_args(
                            al_cdr(Params),
                            al_wrap((Gi + 1)),
                            Ng,
                            Nc,
                            Doff,
                            [[34, Reg, 3] | [[145, 32, Reg, Reg] | al_cons([2, Reg, 4, al_wrap((Gi * 8))], Acc)]]
                        );
                        false -> case (Fty =:= "u32") of
                            true -> xa_ffi_cstr_load_args(
                                al_cdr(Params),
                                al_wrap((Gi + 1)),
                                Ng,
                                Nc,
                                Doff,
                                [[34, Reg, 3] | [[56, Reg, Reg] | al_cons([2, Reg, 4, al_wrap((Gi * 8))], Acc)]]
                            );
                            false -> case (Fty =:= "bool") of
                                true -> xa_ffi_cstr_load_args(
                                    al_cdr(Params),
                                    al_wrap((Gi + 1)),
                                    Ng,
                                    Nc,
                                    Doff,
                                    begin
                                        _Th1 = Acc,
                                        _Th2 = al_cons([38, Reg, 4, al_wrap((Gi * 8))], _Th1),
                                        _Th3 = al_cons([141, Reg], _Th2),
                                        _Th4 = al_cons([28, Reg, Reg], _Th3),
                                        _Th5 = al_cons([4, 11, 7], _Th4),
                                        _Th6 = al_cons([16, 10, "rt_val_t"], _Th5),
                                        _Th7 = al_cons([76, "ne", 11, 10], _Th6),
                                        al_cons([1, Reg, 11], _Th7)
                                    end
                                );
                                false -> xa_ffi_cstr_load_args(al_cdr(Params), al_wrap((Gi + 1)), Ng, Nc, Doff, Acc)
                            end
                        end
                    end
                end
            end
    end.

%% Emit scalar C return conversion and range-check bailout for `ret-ty` onto reversed `acc`.
% local
xa_ffi_cstr_ret_conv(RetTy, LBail, Acc) ->
    case ((RetTy =:= "i64") orelse (RetTy =:= "int")) of
        true -> al_cons([36, 0, 3], Acc);
        false -> case ((RetTy =:= "u64") orelse (RetTy =:= "c-ptr")) of
            true -> [[5, "s", LBail] | [[28, 0, 0] | al_cons([36, 0, 3], Acc)]];
            false -> case (RetTy =:= "i32") of
                true -> _Th1 = Acc,
                _Th2 = al_cons([36, 0, 3], _Th1),
                _Th3 = al_cons([145, 32, 11, 0], _Th2),
                _Th4 = al_cons([22, 0, 11], _Th3),
                al_cons([5, "ne", LBail], _Th4);
                false -> case (RetTy =:= "u32") of
                    true -> _Th1_1 = Acc,
                    _Th2_1 = al_cons([36, 0, 3], _Th1_1),
                    _Th3_1 = al_cons([1, 11, 0], _Th2_1),
                    _Th4_1 = al_cons([35, 11, 32], _Th3_1),
                    _Th5 = al_cons([28, 11, 11], _Th4_1),
                    al_cons([5, "ne", LBail], _Th5);
                    false -> case (RetTy =:= "bool") of
                        true -> [[141, 0] | [[140, "ne", 0] | al_cons([10, 0, 7], Acc)]];
                        false -> Acc
                    end
                end
            end
        end
    end.

%% Assign unique STB_LOCAL clone symbols `xa_cz_<c-sym>_<k>` so each clone receives its own DWARF FDE.
% local
xa_ffi_cstr_cl_map(Order, CSym, K, M) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> M;
        false ->
            xa_ffi_cstr_cl_map(
                al_cdr(Order),
                CSym,
                al_wrap((K + 1)),
                al_put(M, al_car(Order), ("xa_cz_" ++ (CSym ++ ("_" ++ al_str(K)))))
            )
    end.

%% Clone every verified user function in `order`, returning concatenated MIR or nil if any clone fails.
% local
xa_ffi_cstr_clone_all(Order, Idx, ClMap, OnlyBor, RootLbl, RootCregs, CSym, K, Acc) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> xa_obj_flatten_irs_rev(lists:reverse(Acc), nil);
        false ->
            Hlbl = al_car(Order),
            Hit = maps:get(Hlbl, Idx, nil),
            LCl = maps:get(Hlbl, ClMap, nil),
            Pfx = (".Lcz_b_" ++ (CSym ++ ("_" ++ (al_str(K) ++ "_")))),
            Cregs = case (Hlbl =:= RootLbl) of
                true -> RootCregs;
                false -> nil
            end,
            Cir = case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> xa_ffi_cstr_clone_one(Hlbl, al_cdr(Hit), ClMap, OnlyBor, Cregs, LCl, Pfx)
            end,
            case (Cir =:= nil orelse Cir =:= []) of
                true -> nil;
                false ->
                    xa_ffi_cstr_clone_all(
                        al_cdr(Order),
                        Idx,
                        ClMap,
                        OnlyBor,
                        RootLbl,
                        RootCregs,
                        CSym,
                        al_wrap((K + 1)),
                        al_cons(Cir, Acc)
                    )
            end
    end.

%% Emit inline page-safe 0..32B SSE2 strnlen fast path (3 aligned 16B loads cover 0..32B at any alignment), else call.
% local
xa_ffi_cstr_emit_len_fast(LLen0, LLen1, LLens, LDn, Acc) ->
    xa_rev_prepend(
        [
            [1, 0, 7],
            [31, 0, -16],
            [1, 1, 7],
            [31, 1, 15],
            [168, 0, 0],
            [81, 1, 0, 0],
            [82, 1, 0],
            [84, 11, 1],
            [58, 11],
            [28, 11, 11],
            [5, "ne", LLen0],
            [81, 1, 0, 16],
            [82, 1, 0],
            [84, 2, 1],
            [28, 2, 2],
            [5, "ne", LLen1],
            [81, 1, 0, 32],
            [82, 1, 0],
            [84, 2, 1],
            [28, 2, 2],
            [5, "e", LLens],
            [189, 0, 2],
            [11, 0, 32],
            [24, 0, 1],
            [0, LDn],
            [142, 4, 0, -1],
            [3, 4, 8, 0]
        ],
        Acc
    ).

%% Emit cold inline-strnlen tails (`l-len0` for chunk 0, `l-len1` for chunk 1, `l-lens` calling `rt_lib_cstr_len`).
% local
xa_ffi_cstr_emit_len_tails(LLen0, LLen1, LLens, LDn, LBail, Acc) ->
    xa_rev_prepend(
        [
            [0, LLen0],
            [189, 0, 11],
            [7, LDn],
            [0, LLen1],
            [189, 0, 2],
            [11, 0, 16],
            [24, 0, 1],
            [7, LDn],
            [0, LLens],
            [9, "rt_lib_cstr_len"],
            [28, 0, 0],
            [5, "s", LBail],
            [7, LDn]
        ],
        Acc
    ).

%% Assemble the zero-copy `c-str` leaf-entry trampoline ahead of `slow0`, placing `xa_cz_*` FDEs after `slow0`.
% local
xa_ffi_cstr_emit_tramp(CSym, Flbl, Params, RetTy, OnErr, LCl0, Clones) ->
    LSlow = (".Ltramp_slow_" ++ CSym),
    LBail = (".Lcz_bail_" ++ CSym),
    Slow0 = xa_be_x64_emit_export_c_tramp_sysv_v2_err(CSym, Flbl, Params, RetTy, nil, OnErr),
    Ng = xa_list_len(Params),
    Nc = xa_ffi_cstr_cnt_cstr(Params, 0),
    OneCstr = ((Ng =:= 1) andalso (Nc =:= 1)),
    W = xa_ffi_cstr_frame_size(Ng, Nc),
    Doff0 = case al_truthy(OneCstr) of
        true -> 0;
        false -> al_wrap((Ng * 8))
    end,
    LLen0 = (".Lcz_l0_" ++ CSym),
    LLen1 = (".Lcz_l1_" ++ CSym),
    LLens = (".Lcz_ls_" ++ CSym),
    LDn = (".Lcz_ld_" ++ CSym),
    G0 = xa_rev_prepend(
        [
            [0, CSym],
            [16, 11, "rt_lib_init_state"],
            [33, 11, 1],
            [16, 10, "rt_lib_err_active"],
            [25, 11, 10],
            [16, 10, "rt_lib_init_errbuf"],
            [31, 10, 255],
            [25, 11, 10]
        ],
        nil
    ),
    G1 = xa_ffi_cstr_null_chks(
        Params,
        0,
        LSlow,
        al_cons([5, "ne", LSlow], xa_be_x64_leaf_chk_args_td(Params, nil, G0))
    ),
    G1b = xa_ffi_cstr_save_args(Ng, Nc, 0, al_cons([12, 4, W], G1)),
    G1c = case al_truthy(OneCstr) of
        true -> xa_ffi_cstr_emit_len_fast(LLen0, LLen1, LLens, LDn, G1b);
        false -> xa_ffi_cstr_emit_descs(Params, 0, Ng, Nc, Doff0, LBail, true, G1b)
    end,
    G2a = begin
        _Th1 = G1c,
        _Th2 = xa_ffi_cstr_load_args(Params, 0, Ng, Nc, Doff0, _Th1),
        _Th3 = al_cons([9, LCl0], _Th2),
        _Th4 = al_cons([10, 0, 15], _Th3),
        _Th5 = al_cons([5, "e", LBail], _Th4),
        _Th6 = xa_ffi_cstr_ret_conv(RetTy, LBail, _Th5),
        _Th7 = al_cons([11, 4, W], _Th6),
        al_cons([21], _Th7)
    end,
    G2b = case al_truthy(OneCstr) of
        true -> xa_ffi_cstr_emit_len_tails(LLen0, LLen1, LLens, LDn, LBail, G2a);
        false -> G2a
    end,
    G2 = begin
        _Th1_1 = al_cons([0, LBail], G2b),
        _Th2_1 = xa_ffi_cstr_restore_args(Ng, Nc, 0, _Th1_1),
        _Th3_1 = al_cons([11, 4, W], _Th2_1),
        al_cons([7, LSlow], _Th3_1)
    end,
    case (al_car(Slow0) =:= [0, CSym]) of
        true -> xa_rev_prepend(G2, xa_append_fast(al_cons([0, LSlow], al_cdr(Slow0)), Clones));
        false -> error(("xa-ffi-cstr-emit-tramp: general trampoline must start at its C symbol: " ++ CSym))
    end.

%% Dispatch x86-64 `--lib` leaf trampoline: scalar/f64 leaf first, falling back to zero-copy borrowed `c-str` leaf.
xa_ffi_cstr_leaf_or_scalar(D, Flbl, FnLblMap, Idx, Td) ->
    S = xa_be_x64_leaf_tramp_try(D, Flbl, Idx, Td),
    case (not (S =:= nil orelse S =:= [])) of
        true -> S;
        false -> xa_ffi_cstr_leaf_tramp_try(D, Flbl, FnLblMap, Idx, Td)
    end.

%% Try to build a TC-free zero-copy borrowed `c-str` leaf trampoline for export `d`, returning MIR or nil when declined.
xa_ffi_cstr_leaf_tramp_try(D, Flbl, FnLblMap, Idx, Td) ->
    Params = xa_ffi_exp_params(D),
    RetTy = al_str(xa_ffi_exp_ret(D)),
    CSym = xa_ffi_exp_c_sym(D),
    Hit = maps:get(Flbl, Idx, nil),
    case (not (al_truthy(xa_ffi_cstr_leaf_target_p(Td)) andalso
        (is_list(Hit) andalso Hit =/= []) andalso
        al_truthy(xa_ffi_cstr_sig_ok_p(Params, RetTy, 0, nil)) andalso
        (string:lowercase(al_str(xa_air_fn_name(al_car(Hit)))) =:= string:lowercase(al_str(xa_ffi_exp_alien_fn(D)))))) of
        true -> nil;
        false ->
            Ar = xa_ffi_cstr_air_closure_ok(Flbl, Params, RetTy, FnLblMap, Idx),
            case (Ar =:= nil orelse Ar =:= []) of
                true -> nil;
                false ->
                    Order = al_nth(0, Ar),
                    OnlyBor = (not al_truthy(al_nth(1, Ar))),
                    Rcalled = al_nth(2, Ar),
                    ClMap = xa_ffi_cstr_cl_map(Order, CSym, 0, #{}),
                    Cregs = case al_truthy(Rcalled) of
                        true -> nil;
                        false -> xa_ffi_cstr_cstr_regs(Params, 0, nil)
                    end,
                    Clones = xa_ffi_cstr_clone_all(Order, Idx, ClMap, OnlyBor, Flbl, Cregs, CSym, 0, nil),
                    case (Clones =:= nil orelse Clones =:= []) of
                        true -> nil;
                        false ->
                            xa_ffi_cstr_emit_tramp(
                                CSym,
                                Flbl,
                                Params,
                                RetTy,
                                xa_ffi_exp_on_error(D),
                                maps:get(Flbl, ClMap, nil),
                                Clones
                            )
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

