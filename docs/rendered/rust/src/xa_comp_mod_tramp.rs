// [Alien pure view (rust) | 90 fns, 0 structs | 0 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Set up the native thread/heap and find xa-cli-main in the finished export table (optional `--` list build & SSE4.1 probe).
pub fn xa_air_m4b_tramp_start_prefix_ir_opts(dd_p: Val, sse41_p: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_air_m4b_tramp_start_prefix_ir_a(__th_1);
    xa_air_m4b_tramp_start_prefix_ir_b_opts(dd_p, sse41_p, __th_2)
}

/// Set up the native thread/heap and find xa-cli-main in the finished export table.
pub fn xa_air_m4b_tramp_start_prefix_ir(acc: Val) -> Val {
    xa_air_m4b_tramp_start_prefix_ir_opts(true, true, acc)
}

/// Segment A of `xa-air-m4b-tramp-start-prefix-ir`: emits `_start`.
pub fn xa_air_m4b_tramp_start_prefix_ir_a(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment B of `xa-air-m4b-tramp-start-prefix-ir`: continues `_start` (`.Lm4b_env_nogc` .. `.Lm4b_chk_climain`).
pub fn xa_air_m4b_tramp_start_prefix_ir_b_opts(dd_p: Val, sse41_p: Val, acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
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
    );
    let a0b = (if al_truthy(&(sse41_p)) { xa_asm(a0, call("m4b_detect_sse41")) } else { a0 });
    let a1 = (if al_truthy(&(dd_p)) { xa_asm(a0b, call("m4b_parse_cli_dashdash")) } else { a0b });
    xa_asm(
        a1,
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
    )
}

/// Default segment B of `xa-air-m4b-tramp-start-prefix-ir` including `m4b_parse_cli_dashdash`.
pub fn xa_air_m4b_tramp_start_prefix_ir_b(acc: Val) -> Val {
    xa_air_m4b_tramp_start_prefix_ir_b_opts(true, true, acc)
}

/// Call the custom CLI and preserve its exit status, profiling and GC-stat epilogue.
pub fn xa_air_m4b_tramp_start_custom_ir(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Validate generic runtime flags and dispatch --call, --jit-aln, the REPL or compile daemon.
pub fn xa_air_m4b_tramp_start_generic_ir(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Terminate with the selected status, or report startup heap mapping failure.
pub fn xa_air_m4b_tramp_start_exit_ir(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit M4b low-level startup/CLI helpers with optional `m4b_parse_cli_dashdash` (only needed when `cli-args` is live).
pub fn xa_air_m4b_tramp_cli_helpers_ir_opts(dd_p: Val, sse41_p: Val, acc: Val) -> Val {
    let a0 = xa_air_m4b_tramp_cli_helpers_ir_a(acc);
    let a = xa_air_m4b_tramp_cli_helpers_ir_b((if al_truthy(&(sse41_p)) { xa_rt_detect_sse41_onto(a0) } else { a0 }));
    if al_truthy(&(dd_p)) {
        xa_air_m4b_tramp_cli_helpers_ir_c(a)
    } else {
        a
    }
}

/// Emit M4b low-level startup/CLI helpers (`m4b_detect_cpu_features`, `m4b_cstr_eq/len`, `m4b_write_u64`, `m4b_print_gc_stats`, `--` parser).
pub fn xa_air_m4b_tramp_cli_helpers_ir(acc: Val) -> Val {
    xa_air_m4b_tramp_cli_helpers_ir_opts(true, true, acc)
}

/// Emit the startup feature detector and the C-string equality helper.
pub fn xa_air_m4b_tramp_cli_helpers_ir_a(acc: Val) -> Val {
    let a = xa_asm(
        acc,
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
    );
    let b = xa_air_m4b_tramp_detect_f16c(a);
    let c = xa_asm(
        b,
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
    );
    let d = xa_air_m4b_tramp_fpx_override("m4b_env_force_no_fma3", ".Lm4b_no_fma3", ".Lm4b_cpu_chk_shani", c);
    let e = xa_air_m4b_tramp_fpx_override("m4b_env_no_avx2", ".Lm4b_no_avx2", ".Lm4b_cpu_chk_shani", d);
    xa_asm(
        e,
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
    )
}

/// Segment B of `xa-air-m4b-tramp-cli-helpers-ir`: emits `m4b_cstr_len`, `m4b_write_u64`, `m4b_print_gc_stats`.
pub fn xa_air_m4b_tramp_cli_helpers_ir_b(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment C of `xa-air-m4b-tramp-cli-helpers-ir`: emits `m4b_parse_cli_dashdash`.
pub fn xa_air_m4b_tramp_cli_helpers_ir_c(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit `m4b_run_cli_call` parsing `--call`, `--arg`, `--int-arg`, `--args`, `--file-arg`, `--jit-aln`, `--bench`, `--out*`, and invoking exports.
pub fn xa_air_m4b_tramp_cli_call_ir(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_air_m4b_tramp_cli_call_ir_a(__th_1);
    let __th_3 = xa_air_m4b_tramp_cli_call_ir_b(__th_2);
    let __th_4 = xa_air_m4b_tramp_cli_call_ir_c(__th_3);
    let __th_5 = xa_air_m4b_tramp_cli_call_ir_d(__th_4);
    let __th_6 = xa_air_m4b_tramp_cli_call_ir_e(__th_5);
    let __th_7 = xa_air_m4b_tramp_cli_call_ir_f(__th_6);
    xa_air_m4b_tramp_cli_call_ir_g(__th_7)
}

/// Segment A of `xa-air-m4b-tramp-cli-call-ir`: emits `m4b_run_cli_call`.
pub fn xa_air_m4b_tramp_cli_call_ir_a(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment B of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_args` .. `.Lm4b_cf_raw`).
pub fn xa_air_m4b_tramp_cli_call_ir_b(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment C of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_skipgc` .. `.Lm4b_cf_out`).
pub fn xa_air_m4b_tramp_cli_call_ir_c(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment D of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_outelf` .. `.Lm4b_cf_fmtp`).
pub fn xa_air_m4b_tramp_cli_call_ir_d(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment E of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_compd` .. `.Lm4b_cf_sfile`).
pub fn xa_air_m4b_tramp_cli_call_ir_e(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment F of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_cf_skgc2` .. `.Lm4b_rc_found`).
pub fn xa_air_m4b_tramp_cli_call_ir_f(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment G of `xa-air-m4b-tramp-cli-call-ir`: continues `m4b_run_cli_call` (`.Lm4b_rc_hi` .. `.Lm4b_cf_bad`).
pub fn xa_air_m4b_tramp_cli_call_ir_g(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable` (0 pushes,
/// clobbers only r10/r11/RFLAGS; works in both gs: and tc-r15 modes).
// local
fn xa_air_m4b_tramp_wr_slow_onto(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit M4b `rt_gc_entry` (when `gc-p`), `rt_x64_wr_slow` (when `wr-p`), `rt_call_clo`, `rt_tail_guard*`, `rt_call_clo_vec`.
pub fn xa_air_m4b_tramp_clo_ir_shaken(acc: Val, tc_r15_p: Val, gc_p: Val, tguard_p: Val, cvec_p: Val, wr_p: Val) -> Val {
    let a00 = (if (!al_truthy(&(gc_p))) { acc } else { (if al_truthy(&(tc_r15_p)) { xa_asm(
        acc,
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
    ) } else { xa_asm(
        acc,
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
    ) }) });
    let a0 = (if al_truthy(&(wr_p)) { xa_air_m4b_tramp_wr_slow_onto(a00) } else { a00 });
    let a1 = xa_air_m4b_tramp_clo_ir_core_a(a0);
    let a2 = (if al_truthy(&(tguard_p)) { xa_air_rt_emit_tail_guard_x64_onto(a1) } else { a1 });
    if al_truthy(&(cvec_p)) {
        xa_air_m4b_tramp_clo_ir_opts_b(a2)
    } else {
        a2
    }
}

/// Emit M4b `rt_gc_entry`, `rt_x64_wr_slow`, `rt_call_clo`, and `rt_call_clo_vec` with optional tc-r15 2-root GC mode.
pub fn xa_air_m4b_tramp_clo_ir_opts(acc: Val, tc_r15_p: Val) -> Val {
    xa_air_m4b_tramp_clo_ir_shaken(acc, tc_r15_p, true, true, true, true)
}

/// Segment A core of `rt_call_clo` (without `rt_tail_guard`, emitted conditionally by caller).
pub fn xa_air_m4b_tramp_clo_ir_core_a(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment A of `xa-air-m4b-tramp-clo-ir-opts`: emits `rt_call_clo` plus `rt_tail_guard`.
pub fn xa_air_m4b_tramp_clo_ir_opts_a(acc: Val) -> Val {
    xa_air_rt_emit_tail_guard_x64_onto(xa_air_m4b_tramp_clo_ir_core_a(acc))
}

/// Segment B of `xa-air-m4b-tramp-clo-ir-opts`: emits `rt_call_clo_vec`.
pub fn xa_air_m4b_tramp_clo_ir_opts_b(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit default SysV M4b `rt_gc_entry`, `rt_call_clo`, and `rt_call_clo_vec` trampolines.
pub fn xa_air_m4b_tramp_clo_ir(acc: Val) -> Val {
    xa_air_m4b_tramp_clo_ir_opts(acc, None)
}

/// Emit M4b structured unwind and error-trapping trampolines: `rt_catch_barrier`, `rt_unwind_return`, and `rt_b_xa_try`.
pub fn xa_air_m4b_tramp_try_unwind_ir(acc: Val) -> Val {
    xa_air_m4b_tramp_try_unwind_ir_opts(acc, None)
}

/// Argument-order adapter of xa-air-m4b-tramp-try-unwind-ir-opts for `->>` pipelines.
pub fn xa_air_m4b_tramp_try_unwind_ir_opts_acc(ffi_p: Val, acc: Val) -> Val {
    xa_air_m4b_tramp_try_unwind_ir_opts(acc, ffi_p)
}

/// Emit the M4b unwind and try trampolines. ffi-p (relocatable objects with C FFI or --lib) also saves TC[70064]
/// (ffi-cleanup-top) at try entry and, when the try catches a trap, unwinds the c-str buffers marshaled inside the
/// thunk back to that saved top (static builds never marshal C strings and keep the plain trampoline).
pub fn xa_air_m4b_tramp_try_unwind_ir_opts(acc: Val, ffi_p: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_air_m4b_tramp_try_ir_a(__th_1);
    let __th_3 = xa_air_m4b_tramp_try_ffi_save(ffi_p, __th_2);
    let __th_4 = xa_air_m4b_tramp_try_ir_b(__th_3);
    let __th_5 = xa_air_m4b_tramp_try_ffi_unwind(ffi_p, __th_4);
    xa_air_m4b_tramp_try_ir_c(__th_5)
}

/// Try trampoline segment A: rt_catch_barrier, rt_bad_ret, rt_unwind_return, and rt_b_xa_try entry through the
/// TC state saves into its frame.
pub fn xa_air_m4b_tramp_try_ir_a(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Save TC[70064] (ffi-cleanup-top) into the free try-frame slot [rbp-224] when ffi-p.
pub fn xa_air_m4b_tramp_try_ffi_save(ffi_p: Val, acc: Val) -> Val {
    if al_truthy(&(ffi_p)) {
        xa_asm(acc, mov_rgs(8, 70064), mov_mr(5, -224, 8))
    } else {
        acc
    }
}

/// Try trampoline segment B: catch barrier and handler install, thunk call, normal-return restore, and the
/// rt_try_catch TC restore.
pub fn xa_air_m4b_tramp_try_ir_b(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// On a caught trap, unwind the c-str cleanup list back to the top saved at try entry when ffi-p.
pub fn xa_air_m4b_tramp_try_ffi_unwind(ffi_p: Val, acc: Val) -> Val {
    if al_truthy(&(ffi_p)) {
        xa_asm(
            acc,
            mov_rgs(0, 70064),
            mov_rm(7, 5, -224),
            cmp_rr(0, 7),
            jcc("e", ".Lm4b_try_noffi"),
            call("rt_ffi_cleanup_unwind"),
            label(".Lm4b_try_noffi")
        )
    } else {
        acc
    }
}

/// Try trampoline segment C: arena unwind, result vector build, epilogue, and the error entry stubs.
pub fn xa_air_m4b_tramp_try_ir_c(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Drop the first n elements of list xs (tail-recursive).
pub fn xa_air_m4b_drop_n(n: Val, xs: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        xs
    } else {
        xa_air_m4b_drop_n((n - 1), tail(xs))
    }
}

/// Patch forward numeric M4b try/unwind IR for tc-r15: push 15 (18 15) becomes push-i 7 (20 7); r15 save/reload is dropped.
/// The 14-instruction realigned arena-unwind call of rt_unwind_return (push rdi; push r9; ...; pop rdi) becomes a call
/// to rt_m4b_ur_arena_r15, an rbp-framed helper whose Win64 SEH record can describe its dynamic stack alignment.
pub fn xa_air_m4b_patch_r15_try_loop(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else {
        let ins = head(ir);
        if (ins == vec![18, 15]) {
            xa_air_m4b_patch_r15_try_loop(tail(ir), cons(vec![20, 7], acc))
        } else if ((ins == vec![18, 7]) &&
            pairp(tail(ir)) &&
            (head(tail(ir)) == vec![18, 9]) &&
            (nth(8, ir) == vec![9, "rt_arena_unwind_to"]) &&
            (nth(13, ir) == vec![19, 7])) {
            xa_air_m4b_patch_r15_try_loop(xa_air_m4b_drop_n(14, ir), cons(vec![9, "rt_m4b_ur_arena_r15"], acc))
        } else if ((ins == vec![71, 392, 15]) || (ins == vec![2, 15, 5, -32])) {
            xa_air_m4b_patch_r15_try_loop(tail(ir), acc)
        } else {
            xa_air_m4b_patch_r15_try_loop(tail(ir), cons(ins, acc))
        }
    }
}

/// Take instructions from forward IR `ir` up to `(0 stop-lbl)`, returning reversed onto `acc`.
// local
fn xa_air_m4b_take_until_lbl(ir: Val, stop_lbl: Val, acc: Val) -> Val {
    if ir.is_none() {
        acc
    } else if (pairp(head(ir)) && (head(head(ir)) == 0) && (nth(1, head(ir)) == stop_lbl)) {
        acc
    } else {
        xa_air_m4b_take_until_lbl(tail(ir), stop_lbl, cons(head(ir), acc))
    }
}

/// Emit only `rt_catch_barrier`, `rt_bad_ret`, and `rt_unwind_return` (without `rt_b_xa_try`), honoring `tc-r15-p`.
pub fn xa_air_m4b_tramp_catch_only_ir_td(acc: Val, tc_r15_p: Val) -> Val {
    let fwd = reverse(xa_air_m4b_take_until_lbl(reverse(xa_air_m4b_tramp_try_ir_a(None)), "rt_b_xa_try", None));
    if al_truthy(&(tc_r15_p)) {
        xa_asm(
            xa_rev_prepend(xa_air_m4b_patch_r15_try_loop(fwd, None), acc),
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
        )
    } else {
        xa_rev_prepend(fwd, acc)
    }
}

/// Emit M4b try/unwind trampolines with optional tc-r15 2-root mode (preserving exact stack frame offsets); ffi-p
/// selects the try trampoline that also unwinds c-str FFI buffers (see xa-air-m4b-tramp-try-unwind-ir-opts).
pub fn xa_air_m4b_tramp_try_unwind_ir_td(acc: Val, tc_r15_p: Val, ffi_p: Val) -> Val {
    if al_truthy(&(tc_r15_p)) {
        xa_asm(
            xa_rev_prepend(
                xa_air_m4b_patch_r15_try_loop(reverse(xa_air_m4b_tramp_try_unwind_ir_opts(None, ffi_p)), None),
                acc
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
        )
    } else {
        xa_air_m4b_tramp_try_unwind_ir_opts(acc, ffi_p)
    }
}

/// Emit M4b concurrency and sandbox trampolines for target flags: x86-64 Android (android-p, tc-r15) gets a raw-mode
/// `rt_jit_invoke_tramp` that tail-jumps to the entry with its arguments unpacked (the actor error hook runs through
/// it, so a trapping actor unwinds to its catch point instead of exiting the process) and returns nil for every
/// sandboxed (!jit) mode; Win64 and SysV keep xa-air-m4b-tramp-par-sb-ir-opts.
pub fn xa_air_m4b_tramp_par_sb_ir_td(acc: Val, tc_r15_p: Val, android_p: Val) -> Val {
    if (al_truthy(&(tc_r15_p)) && al_truthy(&(android_p))) {
        xa_asm(
            acc,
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
        )
    } else {
        xa_air_m4b_tramp_par_sb_ir_opts(acc, tc_r15_p)
    }
}

/// Emit M4b concurrency and sandbox trampolines with optional tc-r15 mode (no Linux syscall/arch_prctl or r15 clobber).
pub fn xa_air_m4b_tramp_par_sb_ir_opts(acc: Val, tc_r15_p: Val) -> Val {
    if al_truthy(&(tc_r15_p)) {
        xa_asm(
            acc,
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
        )
    } else {
        xa_air_m4b_tramp_par_sb_ir(acc)
    }
}

/// Emit M4b concurrency and sandbox trampolines: `rt_clone_thread` (Linux `clone`), `rt_sb_longjmp`, and `rt_jit_invoke_tramp`.
pub fn xa_air_m4b_tramp_par_sb_ir(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_air_m4b_tramp_par_sb_ir_a(__th_1);
    let __th_3 = xa_air_m4b_tramp_par_sb_ir_b(__th_2);
    xa_air_m4b_tramp_par_sb_ir_c(__th_3)
}

/// Segment A of `xa-air-m4b-tramp-par-sb-ir`: emits `rt_clone_thread`, `rt_sb_longjmp`, `rt_jit_invoke_tramp`.
pub fn xa_air_m4b_tramp_par_sb_ir_a(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment B of `xa-air-m4b-tramp-par-sb-ir`: continues `rt_jit_invoke_tramp` (`.Lm4b_jit_stk` .. `.Lm4b_jit_invoke`).
pub fn xa_air_m4b_tramp_par_sb_ir_b(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Segment C of `xa-air-m4b-tramp-par-sb-ir`: finishes `rt_jit_invoke_tramp`, then emits `rt_sb_catch`.
pub fn xa_air_m4b_tramp_par_sb_ir_c(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit only the x86-64 SHA-NI multi-block SHA-256 compressor leaf `rt_sha256_blocks_shani(rdi=st_u32x8, rsi=blk, rdx=nblocks)`.
/// Frameless leaf: preserves all callee-saved registers and clobbers only rsi, rdx, r8, xmm0..xmm10, which are zeroed
/// before return so no hash state or message words survive.
pub fn xa_air_m4b_tramp_shani_only_ir(acc: Val) -> Val {
    xa_asm(
        acc,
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
        xa_rt_act_emit_shani_64rounds_onto,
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
    )
}

/// Emit M4b x86-64 CRC32C and SHA-NI trampolines together (kept for callers that need both).
pub fn xa_air_m4b_tramp_shani_ir(acc: Val) -> Val {
    xa_air_m4b_tramp_shani_only_ir(xa_rt_crc32c_hw_onto(acc))
}

/// Emit only `rt_clone_thread` (Linux `clone`), omitting `rt_sb_longjmp` and `rt_jit_invoke_tramp`.
pub fn xa_air_m4b_tramp_clone_only_ir(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit compact non-JIT `rt_sb_longjmp` and raw-mode `rt_jit_invoke_tramp` (24 B; denies sandbox modes != 0).
pub fn xa_air_m4b_tramp_sblj_raw_ir(acc: Val, tc_r15_p: Val) -> Val {
    let a1 = if al_truthy(&(tc_r15_p)) {
        xa_asm(
            acc,
            label("rt_sb_longjmp"),
            mov_rr(0, 7),
            mov_rgs(5, 344),
            mov_rgs(4, 352),
            mov_rgs(3, 376),
            mov_rgs(14, 384),
            mov_rgs(11, 360),
            jmp_r(11)
        )
    } else {
        xa_asm(
            acc,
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
    };
    xa_asm(
        a1,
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
    )
}

/// Emit shaken x86-64 concurrency/sandbox trampolines for object builds (`--out-obj`).
pub fn xa_air_m4b_tramp_par_sb_ir_shaken(acc: Val, tc_r15_p: Val, android_p: Val, clone_p: Val, sblj_p: Val, full_sb_p: Val) -> Val {
    if al_truthy(&(full_sb_p)) {
        xa_air_m4b_tramp_par_sb_ir_td(acc, tc_r15_p, android_p)
    } else {
        let a1 = (if (!al_truthy(&(clone_p))) { acc } else { (if al_truthy(&(tc_r15_p)) { xa_asm(acc, label("rt_clone_thread"), mov_ri(0, -38), ret()) } else { xa_air_m4b_tramp_clone_only_ir(acc) }) });
        if al_truthy(&(sblj_p)) {
            xa_air_m4b_tramp_sblj_raw_ir(a1, tc_r15_p)
        } else {
            a1
        }
    }
}

/// Assemble the x86-64 static ELF startup and trampoline prefix according to bitmask `mask`:
/// 1=cli-main, 2=gc_entry, 4=try/unwind, 8=clone_thread, 16=full-sb-jit, 32=tail_guard, 64=call_clo_vec, 128=dashdash, 256=sblj+raw-jit, 512=crc32c.
pub fn xa_air_m4b_trampoline_ir_mask(mask: Val) -> Val {
    let cli_main_p = (!((mask & 1) == 0));
    let gc_p = (!((mask & 2) == 0));
    let try_p = (!((mask & 4) == 0));
    let clone_p = (!((mask & 8) == 0));
    let full_sb_p = (!((mask & 16) == 0));
    let tguard_p = (!((mask & 32) == 0));
    let cvec_p = (!((mask & 64) == 0));
    let dd_p = (!((mask & 128) == 0));
    let sblj_p = (!((mask & 256) == 0));
    let crc_p = (!((mask & 512) == 0));
    let catch_p = (!((mask & 1024) == 0));
    let wr_p = (!((mask & 2048) == 0));
    let sse41_p = (!((mask & 4096) == 0));
    let a0 = xa_air_m4b_tramp_start_prefix_ir_opts(dd_p, sse41_p, None);
    let a1 = xa_asm(a0, jcc("e", (if al_truthy(&(cli_main_p)) { ".Lm4b_exit0" } else { ".Lm4b_nocli" })));
    let a2 = xa_air_m4b_tramp_start_custom_ir(a1);
    let a3 = (if al_truthy(&(cli_main_p)) { a2 } else { xa_air_m4b_tramp_start_generic_ir(a2) });
    let a4 = xa_air_m4b_tramp_cli_helpers_ir_opts(dd_p, sse41_p, xa_air_m4b_tramp_start_exit_ir(a3));
    let a5 = (if al_truthy(&(cli_main_p)) { a4 } else { xa_air_m4b_tramp_cli_call_ir(a4) });
    let a6 = xa_air_m4b_tramp_clo_ir_shaken(a5, None, gc_p, tguard_p, cvec_p, wr_p);
    let a7 = (if al_truthy(&(try_p)) { xa_air_m4b_tramp_try_unwind_ir(a6) } else { (if al_truthy(&(catch_p)) { xa_air_m4b_tramp_catch_only_ir_td(a6, None) } else { a6 }) });
    let a8 = (if al_truthy(&(full_sb_p)) { xa_air_m4b_tramp_par_sb_ir(a7) } else { {
        let b0 = (if al_truthy(&(clone_p)) { xa_air_m4b_tramp_clone_only_ir(a7) } else { a7 });
        if al_truthy(&(sblj_p)) {
            xa_air_m4b_tramp_sblj_raw_ir(b0, None)
        } else {
            b0
        }
    } });
    let a9 = (if al_truthy(&(crc_p)) { xa_rt_crc32c_hw_onto(a8) } else { xa_rt_crc32c_detect_onto(a8) });
    reverse(a9)
}

/// Assemble the startup path, leaving out the generic dispatcher only for a proven custom CLI export.
pub fn xa_air_m4b_trampoline_ir_opts(cli_main_p: Val) -> Val {
    xa_air_m4b_trampoline_ir_mask((if al_truthy(&(cli_main_p)) { 7167 } else { 7166 }))
}

/// General-purpose trampoline layout used by JIT hosts and by template/self-test tooling.
pub fn xa_air_m4b_trampoline_ir() -> Val {
    xa_air_m4b_trampoline_ir_opts(None)
}

/// Concatenate a list of raw byte integers into a binary string for `(ascii ...)`.
// local
fn xa_rt_bmi2_bytes(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xa_rt_bmi2_bytes(tail(bs), cons(bytes_byte(head(bs)), acc))
    }
}

/// Environment key whose value `1` makes `rt_ffi_bmi2_probe` pick the portable LEB128/ZigZag path (14 bytes).
pub fn xa_rt_bmi2_env_key() -> Val {
    "ALIEN_NO_BMI2="
}

/// Little-endian 32-bit word of env-key bytes `i..i+3`, so the probe's stack copy of the key always spells it
/// (hand-typed immediates once stored "ALIEN_NO?BMI2=" and silently ignored ALIEN_NO_BMI2=1).
// local
fn xa_rt_bmi2_key_le32(i: Val) -> Val {
    let k = xa_rt_bmi2_env_key();
    (al_at(k, i) | (al_wrap((al_at(k, al_wrap((i + 1))) << 8)) | (al_wrap((al_at(k, al_wrap((i + 2))) << 16)) | al_wrap((al_at(k, al_wrap((i + 3))) << 24)))))
}

/// Emit `rt_ffi_bmi2_probe(rdi=dummy) -> rax` (1=BMI1+BMI2 available, 2=portable fallback).
// local
fn xa_rt_ffi_bmi2_probe_onto(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit `rt_ffi_leb128_dec_bmi2` part A: frameless 1-byte single fast path + bulk ZigZag array PEXT loop.
// local
fn xa_rt_ffi_bmi2_dec_arr_onto(acc: Val) -> Val {
    let pext_rax_r11 = xa_rt_bmi2_bytes(vec![196, 194, 250, 245, 195], None);
    let pext_rax_rbx = xa_rt_bmi2_bytes(vec![196, 226, 250, 245, 195], None);
    xa_asm(
        acc,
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
        ascii(pext_rax_r11),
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
        ascii(pext_rax_rbx),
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
    )
}

/// Emit `rt_ffi_leb128_dec_bmi2` part B: multi-byte single scalar PEXT decoder (-1 unsigned, -2 zigzag) + exit.
// local
fn xa_rt_ffi_bmi2_dec_one_onto(acc: Val) -> Val {
    let pext_rax_r11 = xa_rt_bmi2_bytes(vec![196, 194, 250, 245, 195], None);
    let pext_rax_rbx = xa_rt_bmi2_bytes(vec![196, 226, 250, 245, 195], None);
    xa_asm(
        acc,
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
        ascii(pext_rax_r11),
        bsf_rr(10, 10),
        add_ri(10, 1),
        shr_ri(10, 3),
        add_rr(6, 10),
        jmp(".Lbd_one_st"),
        label(".Lbd_one_910"),
        ascii(pext_rax_rbx),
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
    )
}

/// Emit `rt_ffi_leb128_enc_bmi2` part A: zero-push frameless array & 1-byte single encoder (atomic on cap full).
// local
fn xa_rt_ffi_bmi2_enc_arr_onto(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// Emit `rt_ffi_leb128_enc_bmi2` part B: zero-push multi-byte single scalar encoder (atomic on cap full).
// local
fn xa_rt_ffi_bmi2_enc_one_onto(acc: Val) -> Val {
    xa_asm(
        acc,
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
    )
}

/// True when any LEB128/ZigZag FFI runtime routine is in the shaken runtime routine set `rt-names`.
pub fn xa_rt_ffi_bmi2_needed_p(rt_names: Val) -> Val {
    (
        (!((xa_sb_has_p("rt_ffi_read_leb128_core", rt_names)).is_none())) ||
        (
            (!((xa_sb_has_p("rt_ffi_read_zigzag_arr_core", rt_names)).is_none())) ||
            (
                (!((xa_sb_has_p("rt_ffi_write_leb128_core", rt_names)).is_none())) ||
                (!((xa_sb_has_p("rt_ffi_write_zigzag_arr_core", rt_names)).is_none()))
            )
        )
    )
}

/// True when any LEB128/ZigZag FFI runtime routine appears in AIR-L function list `fns`.
pub fn xa_rt_ffi_bmi2_needed_p_fns(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else {
        let nm = xa_air_fn_name(head(fns)).to_string();
        if ((nm == "rt_ffi_read_leb128_core") ||
            (nm == "rt_ffi_read_zigzag_arr_core") ||
            (nm == "rt_ffi_write_leb128_core") ||
            (nm == "rt_ffi_write_zigzag_arr_core")) {
            true
        } else {
            xa_rt_ffi_bmi2_needed_p_fns(tail(fns))
        }
    }
}

/// Append the x86-64 BMI2 LEB128/ZigZag hardware leaf suite onto `base` if `rt-mod` includes any LEB128 core routine.
pub fn xa_rt_ffi_bmi2_maybe_append(base: Val, rt_mod: Val) -> Val {
    if al_truthy(&(xa_rt_ffi_bmi2_needed_p_fns(xa_air_mod_funcs(rt_mod)))) {
        xa_append_fast(base, xa_rt_ffi_bmi2_x64_ir())
    } else {
        base
    }
}

/// Emit the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaf suite as an xa-asm IR list.
pub fn xa_rt_ffi_bmi2_x64_ir() -> Val {
    reverse(
        {
            let __th_1 = None;
            let __th_2 = xa_rt_ffi_bmi2_probe_onto(__th_1);
            let __th_3 = xa_rt_ffi_bmi2_dec_arr_onto(__th_2);
            let __th_4 = xa_rt_ffi_bmi2_dec_one_onto(__th_3);
            let __th_5 = xa_rt_ffi_bmi2_enc_arr_onto(__th_4);
            xa_rt_ffi_bmi2_enc_one_onto(__th_5)
        }
    )
}

/// Skip a feature's set-to-one block if the environment contains an exact override string.
/// Keep r8 (maximum CPUID leaf) and r9 (CPUID.1 ECX) live across the scan.
// local
fn xa_air_m4b_tramp_fpx_override(word: Val, prefix: Val, disabled: Val, acc: Val) -> Val {
    let lp = concat(prefix, "_next");
    let cmp = concat(prefix, "_cmp");
    let done = concat(prefix, "_done");
    xa_asm(
        acc,
        mov_rrip(11, "rt_cli_envp"),
        cmp_ri(11, 0),
        jcc("e", done),
        label(lp),
        mov_rm(1, 11, 0),
        add_ri(11, 8),
        cmp_ri(1, 0),
        jcc("e", done),
        lea_rip(10, word),
        label(cmp),
        movzx_rm8(0, 1, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", lp),
        cmp_ri(0, 0),
        jcc("e", disabled),
        add_ri(1, 1),
        add_ri(10, 1),
        jmp(cmp),
        label(done)
    )
}

/// Detect F16C independently of AVX2 or FMA, including operating system support for XMM/YMM state.
// local
fn xa_air_m4b_tramp_detect_f16c(acc: Val) -> Val {
    let a = xa_asm(
        acc,
        mov_rr(10, 9),
        and_ri(10, 939524096),
        cmp_ri(10, 939524096),
        jcc("ne", ".Lm4b_cpu_chk_avx2"),
        xor_rr(1, 1),
        xgetbv(),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", ".Lm4b_cpu_chk_avx2")
    );
    let b = xa_air_m4b_tramp_fpx_override("m4b_env_force_no_f16c", ".Lm4b_no_f16c", ".Lm4b_cpu_chk_avx2", a);
    xa_asm(b, mov_ri(0, 1), mov_ripr("rt_has_f16c", 0), label(".Lm4b_cpu_chk_avx2"))
}

/// Env key that the emitted `rt_ffi_bmi2_probe` IR stores at `[rsp+0..)` before scanning envp, rebuilt from each
/// `mov-ri rax, imm` and the contiguous 4- or 1-byte rax store after it (self-test guard), or nil when not contiguous.
pub fn xa_rt_bmi2_probe_key(ir: Val, imm: Val, acc: Val, n: Val) -> Val {
    if ir.is_none() {
        None
    } else {
        let ins = head(ir);
        let op = head(ins);
        if ((op == 0) && (nth(1, ins) == ".Lbmi2_env_lp")) {
            bytes_concat(reverse(acc))
        } else if ((op == 4) && (nth(1, ins) == 0)) {
            xa_rt_bmi2_probe_key(tail(ir), nth(2, ins), acc, n)
        } else if ((op == 136) && (nth(1, ins) == 4) && (nth(2, ins) == n) && (nth(3, ins) == 0)) {
            xa_rt_bmi2_probe_key(tail(ir), imm, cons(
                bytes_byte(((imm >> 24) & 255)),
                cons(
                    bytes_byte(((imm >> 16) & 255)),
                    cons(bytes_byte(((imm >> 8) & 255)), cons(bytes_byte((imm & 255)), acc))
                )
            ), al_wrap((n + 4)))
        } else if ((op == 39) && (nth(1, ins) == 4) && (nth(2, ins) == n) && (nth(3, ins) == 0)) {
            xa_rt_bmi2_probe_key(tail(ir), imm, cons(bytes_byte((imm & 255)), acc), al_wrap((n + 1)))
        } else {
            xa_rt_bmi2_probe_key(tail(ir), imm, acc, n)
        }
    }
}

/// Report whether target descriptor `td` enables the x86-64 Linux ELF zero-copy `c-str` leaf entry (`gs:` only).
pub fn xa_ffi_cstr_leaf_target_p(td: Val) -> Val {
    if td.is_none() {
        true
    } else {
        (if al_truthy(&(xa_tgt_x64_p(td))) { (!al_truthy(&(xa_tgt_tc_r15_p(td)))) } else { None })
    }
}

/// Report whether `ret-ty` is a scalar C return type supported by the zero-copy `c-str` leaf wrapper.
pub fn xa_ffi_cstr_ret_ok_p(ret_ty: Val) -> Val {
    xa_be_x64_leaf_in_p(ret_ty, vec!["i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "void"])
}

/// Report whether `ret-ty` requires the AIR-L closure to prove a tagged fixnum return value.
pub fn xa_ffi_cstr_ret_fix_p(ret_ty: Val) -> Val {
    xa_be_x64_leaf_in_p(ret_ty, vec!["i64", "int", "u64", "c-ptr", "i32", "u32"])
}

/// Check `export-c` signature eligibility: 1..6 SysV GPR params with at least one `c-str` and a supported scalar return.
pub fn xa_ffi_cstr_sig_ok_p(params: Val, ret_ty: Val, n: Val, has_cstr: Val) -> Val {
    if params.is_none() {
        (if al_truthy(&(has_cstr)) { xa_ffi_cstr_ret_ok_p(ret_ty) } else { None })
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (n >= 6) {
            None
        } else if (fty == "c-str") {
            xa_ffi_cstr_sig_ok_p(tail(params), ret_ty, al_wrap((n + 1)), true)
        } else if (al_truthy(&(xa_be_x64_leaf_int_fty_p(fty))) || (fty == "bool")) {
            xa_ffi_cstr_sig_ok_p(tail(params), ret_ty, al_wrap((n + 1)), has_cstr)
        } else {
            None
        }
    }
}

/// Return SysV GPR numbers holding `c-str` parameters at root entry.
// local
fn xa_ffi_cstr_cstr_regs(params: Val, gi: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        xa_ffi_cstr_cstr_regs(tail(params), al_wrap((gi + 1)), if (xa_be_x64_param_fty(head(params)) == "c-str") {
            cons(nth(gi, vec![7, 6, 2, 1, 8, 9]), acc)
        } else {
            acc
        })
    }
}

/// Count `c-str` parameters in `params`.
// local
fn xa_ffi_cstr_cnt_cstr(params: Val, n: Val) -> Val {
    if params.is_none() {
        n
    } else {
        xa_ffi_cstr_cnt_cstr(tail(params), (if (xa_be_x64_param_fty(head(params)) == "c-str") { al_wrap((n + 1)) } else { n }))
    }
}

/// Compute wrapper stack frame size `W >= raw` with `W % 16 == 8` (24 bytes for single `c-str` arg).
// local
fn xa_ffi_cstr_frame_size(ng: Val, nc: Val) -> Val {
    if ((ng == 1) && (nc == 1)) {
        24
    } else {
        let raw = al_wrap((al_wrap((ng * 8)) + al_wrap((nc * 24))));
        let rem = (raw & 15);
        if (rem <= 8) {
            al_wrap((al_wrap((raw - rem)) + 8))
        } else {
            al_wrap((al_wrap((raw - rem)) + 24))
        }
    }
}

/// Emit NULL checks (`test r, r; je l-slow`) for every `c-str` parameter register onto reversed `acc`.
// local
fn xa_ffi_cstr_null_chks(params: Val, gi: Val, l_slow: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        let reg = nth(gi, vec![7, 6, 2, 1, 8, 9]);
        xa_ffi_cstr_null_chks(tail(params), al_wrap((gi + 1)), l_slow, (if (fty == "c-str") { cons(vec![5, "e", l_slow], cons(vec![28, reg, reg], acc)) } else { acc }))
    }
}

/// Save all original SysV C GPR arguments to `[rsp + i*8]` (or `[rsp + 16]` for the single `c-str` fast frame).
// local
fn xa_ffi_cstr_save_args(ng: Val, nc: Val, i: Val, acc: Val) -> Val {
    if ((ng == 1) && (nc == 1)) {
        cons(vec![3, 4, 16, 7], acc)
    } else if (i >= ng) {
        acc
    } else {
        xa_ffi_cstr_save_args(ng, nc, al_wrap((i + 1)), cons(vec![3, 4, al_wrap((i * 8)), nth(i, vec![7, 6, 2, 1, 8, 9])], acc))
    }
}

/// Restore all original SysV C GPR arguments from the wrapper frame onto reversed `acc`.
// local
fn xa_ffi_cstr_restore_args(ng: Val, nc: Val, i: Val, acc: Val) -> Val {
    if ((ng == 1) && (nc == 1)) {
        cons(vec![2, 7, 4, 16], acc)
    } else if (i >= ng) {
        acc
    } else {
        xa_ffi_cstr_restore_args(ng, nc, al_wrap((i + 1)), cons(vec![2, nth(i, vec![7, 6, 2, 1, 8, 9]), 4, al_wrap((i * 8))], acc))
    }
}

/// Emit `rt_lib_cstr_len` + 24-byte stack descriptor stores for each `c-str` parameter onto reversed `acc`.
// local
fn xa_ffi_cstr_emit_descs(params: Val, gi: Val, ng: Val, nc: Val, doff: Val, l_bail: Val, first_p: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else if (!(xa_be_x64_param_fty(head(params)) == "c-str")) {
        xa_ffi_cstr_emit_descs(tail(params), al_wrap((gi + 1)), ng, nc, doff, l_bail, first_p, acc)
    } else {
        let one_cstr = ((ng == 1) && (nc == 1));
        let a0 = if (al_truthy(&(first_p)) && (gi == 0)) {
            acc
        } else {
            cons(vec![2, 7, 4, al_wrap((gi * 8))], acc)
        };
        let a1 = {
            let __th_1 = a0;
            let __th_2 = cons(vec![9, "rt_lib_cstr_len"], __th_1);
            let __th_3 = cons(vec![28, 0, 0], __th_2);
            let __th_4 = cons(vec![5, "s", l_bail], __th_3);
            let __th_5 = cons(vec![142, 4, doff, -1], __th_4);
            cons(vec![3, 4, al_wrap((doff + 8)), 0], __th_5)
        };
        let a2 = if al_truthy(&(one_cstr)) {
            a1
        } else {
            cons(vec![3, 4, al_wrap((doff + 16)), 11], cons(vec![2, 11, 4, al_wrap((gi * 8))], a1))
        };
        xa_ffi_cstr_emit_descs(tail(params), al_wrap((gi + 1)), ng, nc, al_wrap((doff + 24)), l_bail, None, a2)
    }
}

/// Load Alien argument registers `rdi..r9` from saved C args and stack borrowed descriptors onto reversed `acc`.
// local
fn xa_ffi_cstr_load_args(params: Val, gi: Val, ng: Val, nc: Val, doff: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        let reg = nth(gi, vec![7, 6, 2, 1, 8, 9]);
        if (fty == "c-str") {
            xa_ffi_cstr_load_args(tail(params), al_wrap((gi + 1)), ng, nc, al_wrap((doff + 24)), cons(vec![14, reg, 4, al_wrap((doff + 2))], acc))
        } else if ((fty == "i64") || (fty == "int") || (fty == "u64") || (fty == "c-ptr")) {
            xa_ffi_cstr_load_args(tail(params), al_wrap((gi + 1)), ng, nc, doff, cons(vec![34, reg, 3], cons(vec![2, reg, 4, al_wrap((gi * 8))], acc)))
        } else if (fty == "i32") {
            xa_ffi_cstr_load_args(tail(params), al_wrap((gi + 1)), ng, nc, doff, cons(vec![34, reg, 3], cons(vec![145, 32, reg, reg], cons(vec![2, reg, 4, al_wrap((gi * 8))], acc))))
        } else if (fty == "u32") {
            xa_ffi_cstr_load_args(tail(params), al_wrap((gi + 1)), ng, nc, doff, cons(vec![34, reg, 3], cons(vec![56, reg, reg], cons(vec![2, reg, 4, al_wrap((gi * 8))], acc))))
        } else if (fty == "bool") {
            xa_ffi_cstr_load_args(tail(params), al_wrap((gi + 1)), ng, nc, doff, {
                let __th_1 = acc;
                let __th_2 = cons(vec![38, reg, 4, al_wrap((gi * 8))], __th_1);
                let __th_3 = cons(vec![141, reg], __th_2);
                let __th_4 = cons(vec![28, reg, reg], __th_3);
                let __th_5 = cons(vec![4, 11, 7], __th_4);
                let __th_6 = cons(vec![16, 10, "rt_val_t"], __th_5);
                let __th_7 = cons(vec![76, "ne", 11, 10], __th_6);
                cons(vec![1, reg, 11], __th_7)
            })
        } else {
            xa_ffi_cstr_load_args(tail(params), al_wrap((gi + 1)), ng, nc, doff, acc)
        }
    }
}

/// Emit scalar C return conversion and range-check bailout for `ret-ty` onto reversed `acc`.
// local
fn xa_ffi_cstr_ret_conv(ret_ty: Val, l_bail: Val, acc: Val) -> Val {
    if ((ret_ty == "i64") || (ret_ty == "int")) {
        cons(vec![36, 0, 3], acc)
    } else if ((ret_ty == "u64") || (ret_ty == "c-ptr")) {
        cons(vec![5, "s", l_bail], cons(vec![28, 0, 0], cons(vec![36, 0, 3], acc)))
    } else if (ret_ty == "i32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![36, 0, 3], __th_1);
        let __th_3 = cons(vec![145, 32, 11, 0], __th_2);
        let __th_4 = cons(vec![22, 0, 11], __th_3);
        cons(vec![5, "ne", l_bail], __th_4)
    } else if (ret_ty == "u32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![36, 0, 3], __th_1);
        let __th_3 = cons(vec![1, 11, 0], __th_2);
        let __th_4 = cons(vec![35, 11, 32], __th_3);
        let __th_5 = cons(vec![28, 11, 11], __th_4);
        cons(vec![5, "ne", l_bail], __th_5)
    } else if (ret_ty == "bool") {
        cons(vec![141, 0], cons(vec![140, "ne", 0], cons(vec![10, 0, 7], acc)))
    } else {
        acc
    }
}

/// Assign unique STB_LOCAL clone symbols `xa_cz_<c-sym>_<k>` so each clone receives its own DWARF FDE.
// local
fn xa_ffi_cstr_cl_map(order: Val, c_sym: Val, k: Val, m: Val) -> Val {
    if order.is_none() {
        m
    } else {
        xa_ffi_cstr_cl_map(tail(order), c_sym, al_wrap((k + 1)), map_put(m, head(order), concat("xa_cz_", concat(c_sym, concat("_", k.to_string())))))
    }
}

/// Clone every verified user function in `order`, returning concatenated MIR or nil if any clone fails.
// local
fn xa_ffi_cstr_clone_all(order: Val, idx: Val, cl_map: Val, only_bor: Val, root_lbl: Val, root_cregs: Val, c_sym: Val, k: Val, acc: Val) -> Val {
    if order.is_none() {
        xa_obj_flatten_irs_rev(reverse(acc), None)
    } else {
        let hlbl = head(order);
        let hit = idx.get(hlbl);
        let l_cl = cl_map.get(hlbl);
        let pfx = concat(".Lcz_b_", concat(c_sym, concat("_", concat(k.to_string(), "_"))));
        let cregs = (if (hlbl == root_lbl) { root_cregs } else { None });
        let cir = if hit.is_none() {
            None
        } else {
            xa_ffi_cstr_clone_one(hlbl, tail(hit), cl_map, only_bor, cregs, l_cl, pfx)
        };
        if cir.is_none() {
            None
        } else {
            xa_ffi_cstr_clone_all(tail(order), idx, cl_map, only_bor, root_lbl, root_cregs, c_sym, al_wrap((k + 1)), cons(cir, acc))
        }
    }
}

/// Emit inline page-safe 0..32B SSE2 strnlen fast path (3 aligned 16B loads cover 0..32B at any alignment), else call.
// local
fn xa_ffi_cstr_emit_len_fast(l_len0: Val, l_len1: Val, l_lens: Val, l_dn: Val, acc: Val) -> Val {
    xa_rev_prepend(
        vec![
            vec![1, 0, 7],
            vec![31, 0, -16],
            vec![1, 1, 7],
            vec![31, 1, 15],
            vec![168, 0, 0],
            vec![81, 1, 0, 0],
            vec![82, 1, 0],
            vec![84, 11, 1],
            vec![58, 11],
            vec![28, 11, 11],
            vec![5, "ne", l_len0],
            vec![81, 1, 0, 16],
            vec![82, 1, 0],
            vec![84, 2, 1],
            vec![28, 2, 2],
            vec![5, "ne", l_len1],
            vec![81, 1, 0, 32],
            vec![82, 1, 0],
            vec![84, 2, 1],
            vec![28, 2, 2],
            vec![5, "e", l_lens],
            vec![189, 0, 2],
            vec![11, 0, 32],
            vec![24, 0, 1],
            vec![0, l_dn],
            vec![142, 4, 0, -1],
            vec![3, 4, 8, 0]
        ],
        acc
    )
}

/// Emit cold inline-strnlen tails (`l-len0` for chunk 0, `l-len1` for chunk 1, `l-lens` calling `rt_lib_cstr_len`).
// local
fn xa_ffi_cstr_emit_len_tails(l_len0: Val, l_len1: Val, l_lens: Val, l_dn: Val, l_bail: Val, acc: Val) -> Val {
    xa_rev_prepend(
        vec![
            vec![0, l_len0],
            vec![189, 0, 11],
            vec![7, l_dn],
            vec![0, l_len1],
            vec![189, 0, 2],
            vec![11, 0, 16],
            vec![24, 0, 1],
            vec![7, l_dn],
            vec![0, l_lens],
            vec![9, "rt_lib_cstr_len"],
            vec![28, 0, 0],
            vec![5, "s", l_bail],
            vec![7, l_dn]
        ],
        acc
    )
}

/// Assemble the zero-copy `c-str` leaf-entry trampoline ahead of `slow0`, placing `xa_cz_*` FDEs after `slow0`.
// local
fn xa_ffi_cstr_emit_tramp(c_sym: Val, flbl: Val, params: Val, ret_ty: Val, on_err: Val, l_cl0: Val, clones: Val) -> Val {
    let l_slow = concat(".Ltramp_slow_", c_sym);
    let l_bail = concat(".Lcz_bail_", c_sym);
    let slow0 = xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, flbl, params, ret_ty, None, on_err);
    let ng = xa_list_len(params);
    let nc = xa_ffi_cstr_cnt_cstr(params, 0);
    let one_cstr = ((ng == 1) && (nc == 1));
    let w = xa_ffi_cstr_frame_size(ng, nc);
    let doff0 = (if al_truthy(&(one_cstr)) { 0 } else { al_wrap((ng * 8)) });
    let l_len0 = concat(".Lcz_l0_", c_sym);
    let l_len1 = concat(".Lcz_l1_", c_sym);
    let l_lens = concat(".Lcz_ls_", c_sym);
    let l_dn = concat(".Lcz_ld_", c_sym);
    let g0 = xa_rev_prepend(
        vec![
            vec![0, c_sym],
            vec![16, 11, "rt_lib_init_state"],
            vec![33, 11, 1],
            vec![16, 10, "rt_lib_err_active"],
            vec![25, 11, 10],
            vec![16, 10, "rt_lib_init_errbuf"],
            vec![31, 10, 255],
            vec![25, 11, 10]
        ],
        None
    );
    let g1 = xa_ffi_cstr_null_chks(params, 0, l_slow, cons(vec![5, "ne", l_slow], xa_be_x64_leaf_chk_args_td(params, None, g0)));
    let g1b = xa_ffi_cstr_save_args(ng, nc, 0, cons(vec![12, 4, w], g1));
    let g1c = if al_truthy(&(one_cstr)) {
        xa_ffi_cstr_emit_len_fast(l_len0, l_len1, l_lens, l_dn, g1b)
    } else {
        xa_ffi_cstr_emit_descs(params, 0, ng, nc, doff0, l_bail, true, g1b)
    };
    let g2a = {
        let __th_1 = g1c;
        let __th_2 = xa_ffi_cstr_load_args(params, 0, ng, nc, doff0, __th_1);
        let __th_3 = cons(vec![9, l_cl0], __th_2);
        let __th_4 = cons(vec![10, 0, 15], __th_3);
        let __th_5 = cons(vec![5, "e", l_bail], __th_4);
        let __th_6 = xa_ffi_cstr_ret_conv(ret_ty, l_bail, __th_5);
        let __th_7 = cons(vec![11, 4, w], __th_6);
        cons(vec![21], __th_7)
    };
    let g2b = if al_truthy(&(one_cstr)) {
        xa_ffi_cstr_emit_len_tails(l_len0, l_len1, l_lens, l_dn, l_bail, g2a)
    } else {
        g2a
    };
    let g2 = {
        let __th_1 = cons(vec![0, l_bail], g2b);
        let __th_2 = xa_ffi_cstr_restore_args(ng, nc, 0, __th_1);
        let __th_3 = cons(vec![11, 4, w], __th_2);
        cons(vec![7, l_slow], __th_3)
    };
    if (head(slow0) == vec![0, c_sym]) {
        xa_rev_prepend(g2, xa_append_fast(cons(vec![0, l_slow], tail(slow0)), clones))
    } else {
        panic!("{}", concat("xa-ffi-cstr-emit-tramp: general trampoline must start at its C symbol: ", c_sym));
    }
}

/// Dispatch x86-64 `--lib` leaf trampoline: scalar/f64 leaf first, falling back to zero-copy borrowed `c-str` leaf.
pub fn xa_ffi_cstr_leaf_or_scalar(d: Val, flbl: Val, fn_lbl_map: Val, idx: Val, td: Val) -> Val {
    let s = xa_be_x64_leaf_tramp_try(d, flbl, idx, td);
    if (!s.is_none()) {
        s
    } else {
        xa_ffi_cstr_leaf_tramp_try(d, flbl, fn_lbl_map, idx, td)
    }
}

/// Try to build a TC-free zero-copy borrowed `c-str` leaf trampoline for export `d`, returning MIR or nil when declined.
pub fn xa_ffi_cstr_leaf_tramp_try(d: Val, flbl: Val, fn_lbl_map: Val, idx: Val, td: Val) -> Val {
    let params = xa_ffi_exp_params(d);
    let ret_ty = xa_ffi_exp_ret(d).to_string();
    let c_sym = xa_ffi_exp_c_sym(d);
    let hit = idx.get(flbl);
    if (!(al_truthy(&(xa_ffi_cstr_leaf_target_p(td))) &&
        pairp(hit) &&
        al_truthy(&(xa_ffi_cstr_sig_ok_p(params, ret_ty, 0, None))) &&
        (string_downcase(xa_air_fn_name(head(hit)).to_string()) == string_downcase(xa_ffi_exp_alien_fn(d).to_string())))) {
        None
    } else {
        let ar = xa_ffi_cstr_air_closure_ok(flbl, params, ret_ty, fn_lbl_map, idx);
        if ar.is_none() {
            None
        } else {
            let order = nth(0, ar);
            let only_bor = (!(al_truthy(&(nth(1, ar)))));
            let rcalled = nth(2, ar);
            let cl_map = xa_ffi_cstr_cl_map(order, c_sym, 0, HashMap::new());
            let cregs = (if al_truthy(&(rcalled)) { None } else { xa_ffi_cstr_cstr_regs(params, 0, None) });
            let clones = xa_ffi_cstr_clone_all(order, idx, cl_map, only_bor, flbl, cregs, c_sym, 0, None);
            if clones.is_none() {
                None
            } else {
                xa_ffi_cstr_emit_tramp(c_sym, flbl, params, ret_ty, xa_ffi_exp_on_error(d), cl_map.get(flbl), clones)
            }
        }
    }
}

