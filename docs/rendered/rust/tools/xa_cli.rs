// [Alien pure view (rust) | 37 fns, 0 structs | 12 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Return the compiler module names in Makefile COMPILER_MODULES order for --assemble.
pub fn xac_compiler_modules() -> XacStrlist {
    vec![
        "xa_ir_asm.aln",
        "xa_ir_asm_enc.aln",
        "xa_obj_elf.aln",
        "xa_obj_macho.aln",
        "xa_obj_coff.aln",
        "xa_obj_wasm.aln",
        "xa_stdlib.aln",
        "xa_stdlib_embed.aln",
        "xa_air.aln",
        "xa_air_fmt.aln",
        "xa_air_verify.aln",
        "xa_air_verify_term.aln",
        "xa_air_verify_b.aln",
        "xa_air_lower.aln",
        "xa_air_lower_plan.aln",
        "xa_air_lower_expr.aln",
        "xa_air_lower_mod.aln",
        "xa_air_lower_dual.aln",
        "xa_air_lower_h2l.aln",
        "xa_air_lower_h2l_ops.aln",
        "xa_air_lower_h2l_flow.aln",
        "xa_air_lower_tvec.aln",
        "xa_ffi_abi.aln",
        "xa_air_rt.aln",
        "xa_air_rt_expand.aln",
        "xa_air_rt_core.aln",
        "xa_air_rt_core_str.aln",
        "xa_air_rt_link.aln",
        "xa_air_rt_link_b.aln",
        "xa_air_rt_pal.aln",
        "xa_air_rt_pal_ffi.aln",
        "xa_air_rt_pal_lib.aln",
        "xa_air_rt_pal_win.aln",
        "xa_air_rt_w1_num.aln",
        "xa_air_rt_w1_num_big.aln",
        "xa_air_rt_w1_data.aln",
        "xa_air_rt_w1_data_hamt_a.aln",
        "xa_air_rt_w1_data_hamt_b.aln",
        "xa_air_rt_w1_data_str.aln",
        "xa_air_rt_w1_data_pvec.aln",
        "xa_air_rt_w1_data_bytes.aln",
        "xa_air_rt_w1_data_poly.aln",
        "xa_air_rt_w1_data_aead.aln",
        "xa_air_rt_w1_data_blake2b.aln",
        "xa_air_rt_w1_data_sha1.aln",
        "xa_air_rt_w1_data_hmac.aln",
        "xa_air_rt_w1_data_modexp.aln",
        "xa_air_rt_w1_data_siv.aln",
        "xa_air_rt_w1_sys.aln",
        "xa_air_rt_w1_sys_gc.aln",
        "xa_air_rt_w1_sys_gc_b.aln",
        "xa_air_rt_w1_sys_io.aln",
        "xa_air_rt_w1_fd.aln",
        "xa_air_rt_w1_r5.aln",
        "xa_air_rt_w1_uring.aln",
        "xa_air_rt_w2_sb.aln",
        "xa_air_rt_w2_sb_iso.aln",
        "xa_air_rt_w2_par.aln",
        "xa_air_rt_w2_par_lock.aln",
        "xa_air_rt_w2_par_pool.aln",
        "xa_air_rt_w2_par_tcp.aln",
        "xa_air_rt_x64_tmpl.aln",
        "xa_air_rt_x64_tmpl_core.aln",
        "xa_air_rt_x64_tmpl_num.aln",
        "xa_air_rt_x64_tmpl_data.aln",
        "xa_air_rt_x64_tmpl_sys.aln",
        "xa_air_rt_x64_tmpl_sb.aln",
        "xa_air_rt_x64_tmpl_par.aln",
        "xa_air_rt_x64_tmpl_pal.aln",
        "xa_air_opt.aln",
        "xa_air_opt_b.aln",
        "xa_air_opt_airh.aln",
        "xa_air_opt_sroa.aln",
        "xa_air_opt_ipa.aln",
        "xa_air_opt_ipa_ret.aln",
        "xa_air_opt_airl_a.aln",
        "xa_air_opt_airl_a2.aln",
        "xa_air_opt_licm.aln",
        "xa_air_opt_loop.aln",
        "xa_air_opt_loop_vec.aln",
        "xa_air_opt_loop_vec_u8.aln",
        "xa_air_opt_loop_slp.aln",
        "xa_air_opt_loop_bw.aln",
        "xa_air_opt_kb.aln",
        "xa_air_opt_airl_c.aln",
        "xa_air_opt_airl_b.aln",
        "xa_air_opt_pwf.aln",
        "xa_air_ra.aln",
        "xa_air_ra_live.aln",
        "xa_air_ra_alloc.aln",
        "xa_air_ra_emit.aln",
        "xa_be_x64.aln",
        "xa_be_x64_isel_a.aln",
        "xa_be_x64_isel_a2.aln",
        "xa_be_x64_isel_b.aln",
        "xa_be_x64_isel_c.aln",
        "xa_be_x64_term.aln",
        "xa_be_x64_peep.aln",
        "xa_be_x64_peep_b.aln",
        "xa_be_x64_opts_a.aln",
        "xa_be_x64_opts_a2.aln",
        "xa_be_x64_opts_b.aln",
        "xa_be_x64_api.aln",
        "xa_be_x64_api_b.aln",
        "xa_be_x64_tramp.aln",
        "xa_be_x64_leaf.aln",
        "xa_be_leaf_iv.aln",
        "xa_be_leaf_rw.aln",
        "xa_be_leaf_rw2.aln",
        "xa_be_leaf_rw3.aln",
        "xa_be_leaf_unify.aln",
        "xa_be_leaf_splice.aln",
        "xa_be_leaf_frame.aln",
        "xa_be_leaf_mir.aln",
        "xa_be_leaf_a64.aln",
        "xa_be_leaf_unwind.aln",
        "xa_be_leaf_meta.aln",
        "xa_be_x64_media_leaf.aln",
        "xa_be_x64_r5_leaf.aln",
        "xa_be_a64.aln",
        "xa_be_a64_asm_a.aln",
        "xa_be_a64_asm_b.aln",
        "xa_be_a64_elf.aln",
        "xa_be_a64_abi.aln",
        "xa_be_a64_isel_a.aln",
        "xa_be_a64_isel_b.aln",
        "xa_be_a64_term.aln",
        "xa_be_a64_api_a.aln",
        "xa_be_a64_api_b.aln",
        "xa_be_a64_peep.aln",
        "xa_be_a64_prog_a.aln",
        "xa_be_a64_prog_b.aln",
        "xa_be_a64_media_leaf.aln",
        "xa_be_a64_r5_leaf.aln",
        "xa_be_a64_r5_leaf_b.aln",
        "xa_be_a64_tramp.aln",
        "xa_be_wasm.aln",
        "xa_be_wasm_isel.aln",
        "xa_be_wasm_isel_b.aln",
        "xa_be_wasm_vec.aln",
        "xa_be_wasm_vec_b.aln",
        "xa_be_wasm_diet.aln",
        "xa_be_wasm_cfg.aln",
        "xa_be_wasm_media_leaf.aln",
        "xa_be_wasm_r5_leaf.aln",
        "xa_comp_mac.aln",
        "xa_comp_mac_struct.aln",
        "xa_comp_newtype.aln",
        "xa_comp_mac_match.aln",
        "xa_comp_mpat.aln",
        "xa_comp_mac_expand.aln",
        "xa_comp_mac_expand_b.aln",
        "xa_comp_mac_hygiene.aln",
        "xa_comp_mac_module.aln",
        "xa_comp_traits.aln",
        "xa_comp_traits_mono.aln",
        "xa_comp_traits_prepass.aln",
        "xa_comp_traits_mp.aln",
        "xa_comp_traits_at.aln",
        "xa_comp_traits_xu.aln",
        "xa_comp_tref.aln",
        "xa_comp_trdyn.aln",
        "xa_comp_types.aln",
        "xa_comp_types_unify.aln",
        "xa_comp_types_join.aln",
        "xa_comp_types_bipoly.aln",
        "xa_comp_types_apply.aln",
        "xa_comp_types_chk.aln",
        "xa_comp_types_strict.aln",
        "xa_comp_nt_erase.aln",
        "xa_comp_o2.aln",
        "xa_comp_o2_rewrite.aln",
        "xa_comp_o2_fbip.aln",
        "xa_air_opt_r2.aln",
        "xa_air_opt_r3.aln",
        "xa_air_opt_r4.aln",
        "xa_air_opt_lsr.aln",
        "xa_air_opt_r5.aln",
        "xa_air_opt_r6.aln",
        "xa_air_opt_r7.aln",
        "xa_air_opt_r8.aln",
        "xa_comp_o2_noalloc.aln",
        "xa_comp_caps.aln",
        "xa_comp_caps_check.aln",
        "xa_comp_borrow.aln",
        "xa_comp_effclaim.aln",
        "xa_comp_sym.aln",
        "xa_comp_vecn.aln",
        "xa_comp_vecn_lin.aln",
        "xa_comp_vecn_unify.aln",
        "xa_comp_refine.aln",
        "xa_comp_refine_ctr.aln",
        "xa_comp_rec.aln",
        "xa_comp_rec_ty.aln",
        "xa_comp_mty.aln",
        "xa_comp_mod.aln",
        "xa_comp_mod_b.aln",
        "xa_comp_mod_xao.aln",
        "xa_comp_mod_iface.aln",
        "xa_comp_mod_macro.aln",
        "xa_comp_mod_mprelude.aln",
        "xa_comp_mod_mir.aln",
        "xa_comp_mod_tramp.aln",
        "xa_comp_mod_m4b.aln",
        "xa_comp_mod_m4b_b.aln",
        "xa_comp_mod_obj.aln",
        "xa_comp_mod_freestanding.aln",
        "xa_comp_modscope.aln",
        "xa_comp_word.aln",
        "xa_comp_aead_x64.aln",
        "xa_comp_aead_simd_x64.aln",
        "xa_comp_aead_a64.aln",
        "xa_dwarf_cfi.aln",
        "xa_dwarf.aln",
        "xa_dwarf_obj.aln",
        "xa_dwarf_stmt.aln",
        "xa_dwarf_a64.aln",
        "xa_dwarf_loc.aln",
        "xa_acr_driver.aln",
        "xa_acr_x64_switch.aln",
        "xa_acr_a64_switch.aln",
        "xa_acr_links.aln",
        "xa_acr_runtime.aln",
        "xa_acr_runtime_core.aln",
        "xa_acr_runtime_sched.aln",
        "xa_acr_dirty_io.aln",
        "xa_acr_dirty_io_pool.aln",
        "xa_acr_reactor.aln",
        "xa_acr_reactor_uring.aln",
        "xa_acr_reactor_core.aln",
        "xa_acr_reactor_net.aln",
        "xa_acr_reactor_node.aln",
        "xa_acr_reactor_tcp.aln",
        "xa_acr_uring_pbuf.aln",
        "xa_acr_par.aln",
        "xa_acr_pass.aln",
        "xa_acr_compile.aln",
        "xa_acr_compile_a64.aln"
    ]
}

/// Whitelist option keys permitted alongside --fmt / --fmt-in-place / --fmt-check.
pub fn xac_fmt_allowed_key_p(k: String) -> bool {
    (
        (k == "lean-out-flag") ||
        (
            (k == "fmt") ||
            (
                (k == "fmt-in-place") ||
                (
                    (k == "fmt-check") ||
                    (
                        (k == "fmt-bin") ||
                        (
                            (k == "no-letstar") ||
                            (
                                (k == "no-thread") ||
                                (
                                    (k == "no-cond") ||
                                    ((k == "no-and") || ((k == "file") || ((k == "orig-file") || (k == "json"))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Convert an internal options map key back into its user-facing '--flag' spelling for error messages.
pub fn xac_flag_for_key(opts: XacOpts, k: String) -> String {
    if (k == "lean-out") {
        al_map_get_or(opts, "lean-out-flag", "--lean-out")
    } else if (k == "aln-manifest") {
        "--aln-manifest"
    } else if (k == "link-libs-rev") {
        "--link-lib"
    } else if (k == "link-dirs-rev") {
        "--link-dir"
    } else if (k == "quoted-defs-rev") {
        "--quoted-def"
    } else if (k == "sources-rev") {
        "--source"
    } else if (k == "a64-lse") {
        if (opts.get("a64-lse") == "off") {
            "--no-a64-lse"
        } else {
            "--a64-lse"
        }
    } else if (k == "a64-dotprod") {
        if (opts.get("a64-dotprod") == "off") {
            "--no-a64-dotprod"
        } else {
            "--a64-dotprod"
        }
    } else {
        concat("--", k)
    }
}

/// Find the first active CLI option key incompatible with --fmt mode.
pub fn xac_fmt_bad_key(ks: XacStrlist, opts: XacOpts) -> Val {
    xac_find_bad_opt_key(ks, opts, xac_fmt_allowed_key_p)
}

/// Reject formatter-only flags (--fmt-bin, --no-letstar/thread/cond/and) when --fmt is not enabled.
pub fn xac_fmt_only_opt_err(opts: XacOpts) -> Val {
    if al_truthy(&(opts.get("fmt"))) {
        None
    } else if (!opts.get("fmt-bin").is_none()) {
        "--fmt-bin is only valid with --fmt/--fmt-in-place/--fmt-check"
    } else if al_truthy(&(opts.get("no-letstar"))) {
        "--no-letstar is only valid with --fmt/--fmt-in-place/--fmt-check"
    } else if al_truthy(&(opts.get("no-thread"))) {
        "--no-thread is only valid with --fmt/--fmt-in-place/--fmt-check"
    } else if al_truthy(&(opts.get("no-cond"))) {
        "--no-cond is only valid with --fmt/--fmt-in-place/--fmt-check"
    } else if al_truthy(&(opts.get("no-and"))) {
        "--no-and is only valid with --fmt/--fmt-in-place/--fmt-check"
    } else {
        None
    }
}

/// Reject mode-specific flags (--out/--lean-out/--render-out, --dry-run, --annotate, --module/--lean-module)
/// when their owning mode is not selected so options are never silently ignored.
// local
fn xac_mode_only_opt_err(opts: XacOpts) -> Val {
    if ((!opts.get("lean-out").is_none()) &&
        (!al_truthy(&(opts.get("fmt")))) &&
        (!al_truthy(&(opts.get("lean")))) &&
        opts.get("render").is_none() &&
        (!al_truthy(&(opts.get("expand-macros")))) &&
        (!al_truthy(&(opts.get("emit-air")))) &&
        (!al_truthy(&(opts.get("emit-air-l"))))) {
        concat(xac_flag_for_key(opts, "lean-out"), " is only valid with --lean, --render, --expand-macros, or --emit-air/--emit-air-l (use --bin/--out-elf for executables)")
    } else if (al_truthy(&(opts.get("dry-run"))) && opts.get("setup-git-diff").is_none()) {
        "--dry-run is only valid with --setup-git-diff"
    } else if (al_truthy(&(opts.get("annotate"))) && opts.get("render").is_none()) {
        "--annotate is only valid with --render"
    } else if ((!opts.get("lean-module").is_none()) && (!al_truthy(&(opts.get("lean"))))) {
        "--module/--lean-module is only valid with --lean"
    } else {
        None
    }
}

/// Reject mutually exclusive or incompatible flag combinations with --fmt mode.
pub fn xac_fmt_conflict_err(opts: XacOpts) -> Val {
    if (al_truthy(&(opts.get("fmt-in-place"))) && al_truthy(&(opts.get("fmt-check")))) {
        "--fmt-in-place and --fmt-check are mutually exclusive"
    } else if al_truthy(&(opts.get("o1-set"))) {
        "--fmt cannot be combined with -O1"
    } else if (!opts.get("manifest").is_none()) {
        "--fmt cannot be combined with --aln-manifest (use --file <path>)"
    } else {
        let badk = xac_fmt_bad_key(map_keys(opts), opts);
        if badk.is_none() {
            None
        } else {
            concat("--fmt cannot be combined with ", xac_flag_for_key(opts, badk))
        }
    }
}

/// Check for tool modes that bypass AOT compilation, even if a source input is present.
pub fn xac_non_compile_mode_p(opts: XacOpts) -> bool {
    al_or(
        opts.get("reader-self-test"),
        || al_or(
            opts.get("verify"),
            || al_or(
                opts.get("verify-native"),
                || al_or(
                    opts.get("compile-daemon"),
                    || al_or(
                        opts.get("daemon-start"),
                        || al_or(
                            opts.get("daemon-stop"),
                            || al_or(
                                opts.get("daemon-status"),
                                || al_or(
                                    opts.get("eval-fast"),
                                    || al_or(
                                        opts.get("setup-git-diff"),
                                        || al_or(
                                            opts.get("jit-aln"),
                                            || al_or(
                                                opts.get("lean"),
                                                || al_or(
                                                    opts.get("expand-macros"),
                                                    || al_or(
                                                        opts.get("emit-air"),
                                                        || al_or(opts.get("emit-air-l"), || al_or(opts.get("render"), || opts.get("fmt")))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Check whether assembly can chain into another mode or an AOT compile.
pub fn xac_has_action_after_assemble(opts: XacOpts) -> bool {
    al_or(xac_non_compile_mode_p(opts), || al_or(opts.get("file"), || opts.get("manifest")))
}

/// Reject incompatible source inputs before dispatch, stream reads, or other side effects.
pub fn xac_source_output_conflict_err(opts: XacOpts) -> Val {
    let file_p = opts.get("file");
    let man_p = opts.get("manifest");
    let auto_xao = opts.get("auto-xao");
    if (al_truthy(&(file_p)) && al_truthy(&(man_p))) {
        "--file and --aln-manifest are mutually exclusive"
    } else if (al_truthy(&(opts.get("jit-aln"))) && (al_truthy(&(file_p)) || al_truthy(&(man_p)))) {
        "--jit-aln is mutually exclusive with --file and --aln-manifest"
    } else if (al_truthy(&(auto_xao)) && al_truthy(&(man_p))) {
        "--auto-xao cannot be combined with --aln-manifest (use --file <path>)"
    } else {
        None
    }
}

/// Reject --check-only without a source or with any artifact, run, ACR or non-compile mode (it never publishes or runs).
// local
fn xac_check_only_conflict_err(opts: XacOpts) -> Val {
    let nc = xac_active_non_compile_flag(opts);
    if (!al_truthy(&(opts.get("check-only")))) {
        None
    } else if (opts.get("file").is_none() && opts.get("manifest").is_none()) {
        "--check-only requires --file <path> or --aln-manifest <path>"
    } else if (!nc.is_none()) {
        concat("--check-only cannot be combined with ", nc)
    } else if (xac_output_mode_count(opts) > 0) {
        "--check-only cannot be combined with --bin/--out-elf, --out-obj, --link-exe, --link-shared, or --link-staticlib"
    } else if (!opts.get("run").is_none()) {
        "--check-only cannot be combined with --run"
    } else if al_truthy(&(opts.get("acr"))) {
        "--check-only cannot be combined with --acr"
    } else if al_truthy(&(opts.get("lib"))) {
        "--check-only cannot be combined with --lib"
    } else if (!opts.get("lib-tc").is_none()) {
        "--check-only cannot be combined with --lib-tc"
    } else if al_truthy(&(opts.get("win64-leaf-tier2"))) {
        "--check-only cannot be combined with --win64-leaf-tier2"
    } else if al_truthy(&(opts.get("strict-c-abi"))) {
        "--check-only cannot be combined with --strict-c-abi"
    } else if (!opts.get("a64-lse").is_none()) {
        concat("--check-only cannot be combined with ", (if (opts.get("a64-lse") == "off") { "--no-a64-lse" } else { "--a64-lse" }))
    } else if (!opts.get("a64-dotprod").is_none()) {
        concat("--check-only cannot be combined with ", (if (opts.get("a64-dotprod") == "off") { "--no-a64-dotprod" } else { "--a64-dotprod" }))
    } else if (!opts.get("assemble").is_none()) {
        "--check-only cannot be combined with --assemble"
    } else {
        None
    }
}

/// Top-level mode dispatcher with optional cached sys-stat tuple for --file.
// local
// !caps: (!io !fs !net !exec !try)
fn xac_dispatch_st(opts: XacOpts, self_dir: String, t0: i64, file_st: Val) -> i64 {
    if al_truthy(&(opts.get("help"))) {
        xac_print_help()
    } else if (al_truthy(&(xac_freestanding_target_p(opts))) && (!al_truthy(&(opts.get("lean"))))) {
        xac_dispatch_freestanding(opts, self_dir, t0)
    } else if (al_truthy(&(opts.get("native"))) &&
        opts.get("verify").is_none() &&
        opts.get("verify-native").is_none()) {
        xac_err_opts(
            opts,
            "cli",
            "--native is only valid with --verify (use --verify --native or --verify-native)",
            1,
            t0
        )
    } else if (al_truthy(&(opts.get("verify-native"))) ||
        (al_truthy(&(opts.get("verify"))) && al_truthy(&(opts.get("native"))))) {
        xac_do_verify_native(opts, self_dir, t0)
    } else {
        let asm_dir = opts.get("assemble");
        if (!asm_dir.is_none()) {
            let has_next = xac_has_action_after_assemble(opts);
            let emit_asm = (opts.get("json").is_none() || (!al_truthy(&(has_next))));
            let arc = xac_do_assemble(asm_dir, opts, emit_asm, t0);
            if ((!(arc == 0)) || (!al_truthy(&(has_next)))) {
                arc
            } else {
                xac_dispatch_build_st(opts, self_dir, t0, None)
            }
        } else {
            xac_dispatch_build_st(opts, self_dir, t0, file_st)
        }
    }
}

/// Dispatch parsed CLI options with optional cached sys-stat tuple for --file.
// local
// !caps: (!io !fs !net !exec !try)
fn xac_dispatch_build_st(opts: XacOpts, self_dir: String, t0: i64, file_st: Val) -> i64 {
    if (al_truthy(&(xac_freestanding_target_p(opts))) && (!al_truthy(&(opts.get("lean"))))) {
        xac_dispatch_freestanding(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("reader-self-test"))) {
        xac_reader_self_test()
    } else if (al_truthy(&(opts.get("native"))) &&
        opts.get("verify").is_none() &&
        opts.get("verify-native").is_none()) {
        xac_err_opts(
            opts,
            "cli",
            "--native is only valid with --verify (use --verify --native or --verify-native)",
            1,
            t0
        )
    } else if al_truthy(&(opts.get("verify-native"))) {
        xac_do_verify_native(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("verify"))) {
        xac_do_verify(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("compile-daemon"))) {
        xac_do_daemon(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("daemon-start"))) {
        xac_do_daemon_start(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("daemon-stop"))) {
        xac_do_daemon_stop(opts, t0)
    } else if al_truthy(&(opts.get("daemon-status"))) {
        xac_do_daemon_status(opts, t0)
    } else if (!opts.get("eval-fast").is_none()) {
        xac_do_eval_fast(opts, self_dir, t0)
    } else if (!opts.get("setup-git-diff").is_none()) {
        xac_do_setup_git_diff(opts, self_dir, t0)
    } else if (!opts.get("jit-aln").is_none()) {
        xac_do_jit(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("lean"))) {
        xac_do_lean(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("expand-macros"))) {
        xac_do_expand_macros(opts, self_dir, t0)
    } else if (al_truthy(&(opts.get("emit-air"))) || al_truthy(&(opts.get("emit-air-l")))) {
        xac_do_emit_air(opts, self_dir, t0)
    } else if (!opts.get("render").is_none()) {
        xac_do_render(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("fmt"))) {
        xac_do_fmt(opts, self_dir, t0)
    } else {
        xac_do_compile_st(opts, self_dir, t0, file_st)
    }
}

/// Return embedded reader edge-case snippets (|...| escapes, quasiquote, BOM/NBSP/CR comments, shebang, malformed forms) for --reader-self-test.
pub fn xac_rc_snippets() -> XacStrlist {
    vec![
        "(def f (x) (+ x 1) '|;| (+ x 1000))",
        "(def zz () '|nil)|) (def y () 1)",
        "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
        "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
        "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
        "; only a comment |\n",
        "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
        "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
        "#!/usr/bin/env alien-run\n(+ 1 2)",
        "#!/bin/sh",
        "#!/bin/sh\n; comment\n(list 1 2)",
        "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
        " #!/bin/sh\n(a)",
        "(a)\n#!/bin/sh",
        concat(bytes_byte(239), bytes_byte(187), bytes_byte(191), "#!/bin/sh\n(a)"),
        " #!/bin/sh (\n1",
        "(a)\n#!/bin/sh (\n",
        concat("(a", bytes_byte(12), "b", bytes_byte(11), "c ", bytes_byte(194), bytes_byte(160), "d ", bytes_byte(239), bytes_byte(187), bytes_byte(191), "e)"),
        concat(bytes_byte(239), bytes_byte(187), bytes_byte(191), "(a) (b)"),
        concat("(a) ; c", bytes_byte(13), "(b)", bytes_byte(10), "(d)"),
        concat("(a) ; c", bytes_byte(12), "(b)", bytes_byte(11), "(c)", bytes_byte(10), "(d)"),
        "(a",
        "\"abc",
        "(a |b)",
        ")",
        "#(a . b)",
        "'",
        "(a '(",
        "|"
    ]
}

/// Agreed behaviour (readers review): these must be ACCEPTED by the native reader (agreement alone would also
/// pass if every reader rejected them).  \f, \v, NBSP and the BOM are ordinary symbol bytes; `;` comments end only at \n;
/// `#!` at byte offset 0 skips to `\n` or EOF.
// !caps: !try
pub fn xac_rc_must_parse_p() -> bool {
    xac_rc_must_parse_loop(vec![
        "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
        "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
        "#!/usr/bin/env alien-run\n(+ 1 2)",
        "#!/bin/sh",
        "#!/bin/sh\n; comment\n(list 1 2)",
        "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
        concat("(a", bytes_byte(12), "b", bytes_byte(11), "c)"),
        concat("(", bytes_byte(194), bytes_byte(160), "d)"),
        concat(bytes_byte(239), bytes_byte(187), bytes_byte(191), "(a) (b)"),
        concat("(a) ; c", bytes_byte(13), "(b)", bytes_byte(10), "(d)")
    ])
}

/// Verify every snippet in the required-acceptance list parses cleanly under builtin parse-lisp.
// !caps: !try
pub fn xac_rc_must_parse_loop(items: XacStrlist) -> bool {
    if items.is_none() {
        true
    } else if al_eq(al_at(xa_try(
        (|| {
            parse_lisp(head(items))
        })
    ), 0), sym("ok")) {
        xac_rc_must_parse_loop(tail(items))
    } else {
        None
    }
}

/// Assert exact parsed form counts for form-feed, CR-in-comment, comma-in-quoted-list, and line-0-only shebang edge cases.
// !caps: !try
pub fn xac_rc_form_count_ok_p() -> bool {
    let a = xa_try(
        (|| {
            parse_lisp(concat("(a", bytes_byte(12), "b)"))
        })
    );
    let c = xa_try(
        (|| {
            parse_lisp(concat("(a) ; c", bytes_byte(13), "(b)", bytes_byte(10), "(d)"))
        })
    );
    let q = xa_try(
        (|| {
            parse_lisp("'(a,b)")
        })
    );
    let sb1 = xa_try(
        (|| {
            parse_lisp("#!/usr/bin/env alien-run\n(+ 1 2)")
        })
    );
    let sb0 = xa_try(
        (|| {
            parse_lisp("#!/bin/sh")
        })
    );
    let sbs = xa_try(
        (|| {
            parse_lisp(" #!/bin/sh\n(a)")
        })
    );
    let sb2 = xa_try(
        (|| {
            parse_lisp("(a)\n#!/bin/sh")
        })
    );
    let sbb = xa_try(
        (|| {
            parse_lisp(concat(bytes_byte(239), bytes_byte(187), bytes_byte(191), "#!/bin/sh\n(a)"))
        })
    );
    let sbe1 = xa_try(
        (|| {
            parse_lisp(" #!/bin/sh (\n1")
        })
    );
    let sbe2 = xa_try(
        (|| {
            parse_lisp("(a)\n#!/bin/sh (\n")
        })
    );
    (
        al_eq(al_at(a, 0), sym("ok")) &&
        (
            al_eq(al_at(c, 0), sym("ok")) &&
            (
                al_eq(al_at(q, 0), sym("ok")) &&
                (
                    al_eq(al_at(sb1, 0), sym("ok")) &&
                    (
                        al_eq(al_at(sb0, 0), sym("ok")) &&
                        (
                            al_eq(al_at(sbs, 0), sym("ok")) &&
                            (
                                al_eq(al_at(sb2, 0), sym("ok")) &&
                                (
                                    al_eq(al_at(sbb, 0), sym("ok")) &&
                                    (
                                        (!(al_eq(al_at(sbe1, 0), sym("ok")))) &&
                                        (
                                            (!(al_eq(al_at(sbe2, 0), sym("ok")))) &&
                                            (
                                                ((head(al_at(a, 1))).len() == 1) &&
                                                (
                                                    ((al_at(c, 1)).len() == 2) &&
                                                    (
                                                        ((head(tail(head(al_at(q, 1))))).len() == 2) &&
                                                        (
                                                            ((al_at(sb1, 1)).len() == 1) &&
                                                            (
                                                                (head(al_at(sb1, 1)) == vec![sym("+"), 1, 2]) &&
                                                                (
                                                                    (al_at(sb0, 1)).is_none() &&
                                                                    (((al_at(sbs, 1)).len() == 2) && (((al_at(sb2, 1)).len() == 2) && ((al_at(sbb, 1)).len() == 2)))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Check that two parsed ASTs are structurally equal and format identically via format-program.
pub fn xac_rc_same(a: Val, b: Val) -> bool {
    ((a == b) && (format_program(a) == format_program(b)))
}

/// Compare xac-parse-lisp against builtin parse-lisp on one input, requiring matching accept/reject and AST.
// !caps: !try
pub fn xac_rc_check(txt: String) -> Val {
    let b = xa_try(
        (|| {
            parse_lisp(txt)
        })
    );
    let m = xac_parse_lisp(txt);
    if al_eq(al_at(b, 0), sym("ok")) {
        if head(m).is_none() {
            "tool rejects input the compiler accepts"
        } else if al_truthy(&(xac_rc_same(al_at(b, 1), tail(m)))) {
            None
        } else {
            "AST differs from the compiler's reader"
        }
    } else if al_truthy(&(head(m))) {
        "tool accepts input the compiler rejects"
    } else {
        None
    }
}

/// Run reader-parity checks over every embedded snippet, returning the first failure message or nil.
// !caps: !try
pub fn xac_rc_check_all(items: XacStrlist, i: i64) -> Val {
    if items.is_none() {
        None
    } else {
        let e = xac_rc_check(head(items));
        if e.is_none() {
            xac_rc_check_all(tail(items), al_wrap((i + 1)))
        } else {
            concat("snippet ", i.to_string(), ": ", e)
        }
    }
}

/// Locate tests/reader_corpus.aln from the repo root or one directory below.
// !caps: (!fs-ro !try)
pub fn xac_rc_corpus_path() -> Val {
    if (!sys_stat("tests/reader_corpus.aln").is_none()) {
        "tests/reader_corpus.aln"
    } else if (!sys_stat("../tests/reader_corpus.aln").is_none()) {
        "../tests/reader_corpus.aln"
    } else {
        None
    }
}

/// Handle --reader-self-test: verify CLI reader parity and import prescan against the compiler's builtin reader.
// !caps: (!io !fs-ro !try)
pub fn xac_reader_self_test() -> i64 {
    let e1 = xac_rc_check_all(xac_rc_snippets(), 0);
    let imp_ok = if al_truthy(&(xac_may_have_import_p("(def a () '|\"|) (import m)"))) {
        if al_truthy(&(xac_may_have_import_p("(def a () '|;|) (IMPORT m)"))) {
            if al_truthy(&(xac_may_have_import_p("(ImPoRt m)"))) {
                if al_truthy(&(xac_may_have_import_p("(|i\\mport| m)"))) {
                    if al_truthy(&(xac_may_have_import_p("\\"))) {
                        (!(al_truthy(&(xac_may_have_import_p("(def a () 1)")))))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let args_ok = if al_truthy(&(head(xac_validate_args("")))) {
        if al_truthy(&(head(xac_validate_args("  ")))) {
            if al_truthy(&(head(xac_validate_args("; comment")))) {
                if al_truthy(&(head(xac_validate_args("()")))) {
                    if al_truthy(&(head(xac_validate_args("(|a b| 2.5) ; comment")))) {
                        (
                            (head(xac_validate_args("(42) (43)"))).is_none() &&
                            (
                                (head(xac_validate_args("(42) tail"))).is_none() &&
                                (head(xac_validate_args("(42 . 43)"))).is_none()
                            )
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let cp = xac_rc_corpus_path();
    let e2 = (if cp.is_none() { None } else { xac_rc_check(read_file(cp)) });
    let e3 = if (al_truthy(&(xac_rc_must_parse_p())) && al_truthy(&(xac_rc_form_count_ok_p()))) {
        None
    } else {
        "agreed reader syntax or whitespace bytes not accepted"
    };
    let b_ok = {
        let b1 = xac_concat_pair_contents_loop(
            vec![
                cons("a.aln", "(module a (export f) (def f () 1))"),
                cons("b.aln", "#!/usr/bin/env alien\n(import a)\n(def main () (a/f))")
            ],
            None
        );
        let p1 = xa_try(
            (|| {
                parse_lisp(b1)
            })
        );
        let b2 = xac_concat_pair_contents_loop(vec![cons("a.aln", "#!/bin/sh\n#!/not-a-shebang\n(a)")], None);
        let p2 = xa_try(
            (|| {
                parse_lisp(b2)
            })
        );
        (
            al_eq(al_at(p1, 0), sym("ok")) &&
            (((al_at(p1, 1)).len() == 3) && (al_eq(al_at(p2, 0), sym("ok")) && ((al_at(p2, 1)).len() == 2)))
        )
    };
    let dup_ok = {
        let f1 = tail(xac_parse_lisp("(def (gid a) ((x a)) -> a x)"));
        let f2 = tail(xac_parse_lisp("(def (gid a) ((x a)) -> a x)"));
        let s1 = xac_dup_scan_forms(f1, "a.aln", HashMap::new(), None);
        let r2 = (if mapp(s1) { xac_dup_scan_forms(f2, "b.aln", s1, None) } else { "" });
        (stringp(r2) && (string_find(r2, "Duplicate definition of gid", 0) >= 0))
    };
    let mode_opt_ok = {
        let p = (|xs: XacStrlist| -> Val {
            let r = xac_parse_args_loop(xs, xac_default_opts());
            if al_truthy(&(head(r))) {
                xac_mode_only_opt_err(tail(r))
            } else {
                "parse-err"
            }
        });
        (
            stringp(p(vec!["--file", "a.aln", "--out", "b"])) &&
            (
                stringp(p(vec!["--file", "a.aln", "--lean-out", "b"])) &&
                (
                    stringp(p(vec!["--file", "a.aln", "--render-out", "b"])) &&
                    (
                        stringp(p(vec!["--file", "a.aln", "--dry-run"])) &&
                        (
                            stringp(p(vec!["--file", "a.aln", "--annotate"])) &&
                            (
                                stringp(p(vec!["--file", "a.aln", "--module", "M"])) &&
                                (
                                    (p(vec!["--file", "a.aln", "--lean", "--out", "b", "--module", "M"])).is_none() &&
                                    (
                                        (p(vec!["--file", "a.aln", "--render", "py", "--out", "b", "--annotate"])).is_none() &&
                                        (
                                            (p(vec!["--file", "a.aln", "--expand-macros", "--out", "b"])).is_none() &&
                                            (
                                                (p(vec!["--file", "a.aln", "--emit-air", "--out", "b"])).is_none() &&
                                                (p(vec!["--setup-git-diff", "py", "--dry-run"])).is_none()
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    };
    if cp.is_none() {
        print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)");
    } else {
        print(concat((if e2.is_none() { "[PASS] " } else { "[FAIL] " }), "reader-corpus ", cp, (if e2.is_none() { "" } else { concat(": ", e2) })));
    }
    print(concat((if e1.is_none() { "[PASS] " } else { "[FAIL] " }), "reader-snippets", (if e1.is_none() { "" } else { concat(": ", e1) })));
    print(concat((if e3.is_none() { "[PASS] " } else { "[FAIL] " }), "reader-agreed-syntax", (if e3.is_none() { "" } else { concat(": ", e3) })));
    print(concat((if al_truthy(&(imp_ok)) { "[PASS] " } else { "[FAIL] " }), "import-prescan sees import after |...| tokens"));
    print(concat((if al_truthy(&(b_ok)) { "[PASS] " } else { "[FAIL] " }), "bundle-concat strips per-file byte-0 shebangs safely"));
    print(concat((if al_truthy(&(args_ok)) { "[PASS] " } else { "[FAIL] " }), "--args accepts one proper list"));
    print(concat((if al_truthy(&(dup_ok)) { "[PASS] " } else { "[FAIL] " }), "dup-scan detects cross-file generic (def (f a) ...) duplicates"));
    print(concat((if al_truthy(&(mode_opt_ok)) { "[PASS] " } else { "[FAIL] " }), "mode-only flags fail closed outside their owning modes"));
    if (e1.is_none() &&
        e2.is_none() &&
        e3.is_none() &&
        al_truthy(&(imp_ok)) &&
        al_truthy(&(b_ok)) &&
        al_truthy(&(args_ok)) &&
        al_truthy(&(dup_ok)) &&
        al_truthy(&(mode_opt_ok))) {
        0
    } else {
        1
    }
}

/// Reject --strict-types when combined with --no-typecheck or with non-compiling modes.
pub fn xac_strict_types_conflict_err(opts: XacOpts) -> Val {
    if opts.get("strict-types").is_none() {
        None
    } else if al_truthy(&(opts.get("no-typecheck"))) {
        cons("cli", "--strict-types cannot be combined with --no-typecheck")
    } else if al_truthy(&(opts.get("lean"))) {
        cons("lean", "--lean cannot be combined with --strict-types")
    } else if (!opts.get("render").is_none()) {
        cons("render", "--render cannot be combined with --strict-types")
    } else if al_truthy(&(opts.get("daemon-start"))) {
        cons(
            "daemon-start",
            "--daemon-start cannot be combined with --strict-types (pass --strict-types per request on --fast or --eval-fast)"
        )
    } else if al_truthy(&(opts.get("daemon-stop"))) {
        cons("daemon-stop", "--daemon-stop cannot be combined with --strict-types")
    } else if al_truthy(&(opts.get("daemon-status"))) {
        cons("daemon-status", "--daemon-status cannot be combined with --strict-types")
    } else if (!opts.get("setup-git-diff").is_none()) {
        cons("setup-git-diff", "--setup-git-diff cannot be combined with --strict-types")
    } else if al_truthy(&(opts.get("reader-self-test"))) {
        cons("cli", "--reader-self-test cannot be combined with --strict-types")
    } else if ((!opts.get("assemble").is_none()) && (!al_truthy(&(xac_has_action_after_assemble(opts))))) {
        cons("assemble", "--assemble cannot be combined with --strict-types")
    } else {
        None
    }
}

/// Map a stock ACR compile entry onto its `--acr-rt-qos` variant (mirrors xa-acr-rt-qos-entry in
/// src/xa_acr_driver.aln), so the flag swaps exactly the compiler `--call` target and nothing else.
pub fn xac_acr_rt_qos_entry(base: String) -> String {
    if (base == "xa-acr-compile-elf-packed") {
        "xa-acr-compile-elf-rt-qos-packed"
    } else if (base == "xa-acr-compile-elf-o2-packed") {
        "xa-acr-compile-elf-o2-rt-qos-packed"
    } else if (base == "xa-acr-compile-elf-coop-packed") {
        "xa-acr-compile-elf-coop-rt-qos-packed"
    } else if (base == "xa-acr-compile-a64-elf-packed") {
        "xa-acr-compile-a64-elf-rt-qos-packed"
    } else if (base == "xa-acr-compile-a64-elf-o2-packed") {
        "xa-acr-compile-a64-elf-o2-rt-qos-packed"
    } else if (base == "xa-acr-compile-a64-elf-coop-packed") {
        "xa-acr-compile-a64-elf-coop-rt-qos-packed"
    } else {
        panic!("{}", concat("--acr-rt-qos: no rt-qos variant of ", base));
    }
}

/// Reject invalid --acr option combinations and ACR-only flags used without --acr.
pub fn xac_acr_conflict_err(opts: XacOpts) -> Val {
    if opts.get("acr").is_none() {
        if al_truthy(&(opts.get("acr-coop"))) {
            cons("cli", "--acr-coop requires --acr (or --runtime acr)")
        } else if al_truthy(&(opts.get("acr-rt-qos"))) {
            cons("cli", "--acr-rt-qos requires --acr (or --runtime acr)")
        } else if (!opts.get("acr-workers").is_none()) {
            cons("cli", "--acr-workers requires --acr (or --runtime acr)")
        } else if al_truthy(&(opts.get("no-actor-fastpath"))) {
            cons("cli", "--no-actor-fastpath requires --acr (or --runtime acr)")
        } else {
            None
        }
    } else if (!opts.get("lib-tc").is_none()) {
        cons("compile", concat("--acr cannot be combined with --lib-tc=", opts.get("lib-tc")))
    } else if al_truthy(&(opts.get("win64-leaf-tier2"))) {
        cons("compile", "--acr cannot be combined with --win64-leaf-tier2")
    } else if (al_truthy(&(xac_acr_obj_target_p(opts))) && (!al_truthy(&(xac_obj_mode_p(opts))))) {
        cons(
            "compile",
            concat("--acr on ", opts.get("target"), " builds ", xac_acr_obj_kind(opts), " object: use --out-obj (or --link-*)")
        )
    } else if (al_truthy(&(xac_acr_obj_target_p(opts))) &&
        (al_truthy(&(opts.get("acr-coop"))) || al_truthy(&(opts.get("acr-rt-qos"))))) {
        cons(
            "compile",
            concat("--acr-coop and --acr-rt-qos are not supported for ", opts.get("target"), " ACR objects")
        )
    } else if (al_truthy(&(xac_acr_obj_target_p(opts))) &&
        ((!opts.get("acr-workers").is_none()) || al_truthy(&(opts.get("no-actor-fastpath"))))) {
        cons(
            "cli",
            "--acr-workers / --no-actor-fastpath apply to --acr runs; set ALIEN_ACR_WORKERS in the host process"
        )
    } else if (al_truthy(&(xac_acr_obj_target_p(opts))) &&
        ((!opts.get("manifest").is_none()) ||
            (!opts.get("minos").is_none()) ||
            (!opts.get("sdk-version").is_none()))) {
        cons(
            "compile",
            concat("--acr on ", opts.get("target"), " supports --file, --lib, --lib-prefix, --emit-header, --emit-modulemap, --gc-size,", " --strict-types, --strict-c-abi and -O2")
        )
    } else if (al_truthy(&(xac_acr_obj_target_p(opts))) && al_truthy(&(opts.get("no-typecheck")))) {
        cons("compile", concat("--acr on ", opts.get("target"), " does not support --no-typecheck"))
    } else if (al_truthy(&(xac_acr_obj_target_p(opts))) &&
        (al_truthy(&(opts.get("check-contracts"))) ||
            al_truthy(&(opts.get("debug-info"))) ||
            ((!opts.get("caps").is_none()) && (!(opts.get("caps") == "all"))))) {
        cons(
            "compile",
            concat("--acr on ", al_or(opts.get("target"), || "x86-64-linux"), " does not support --caps (other than all), --check-contracts or -g")
        )
    } else if ((!al_truthy(&(xac_acr_obj_target_p(opts)))) && (!al_truthy(&(xac_elf_exe_target_p(opts))))) {
        cons(
            "compile",
            concat("--acr is not supported on ", opts.get("target"), " (ACR targets: x86-64-linux, aarch64-linux, and Apple / Android --out-obj objects)")
        )
    } else if ((!al_truthy(&(xac_acr_obj_target_p(opts)))) &&
        (al_truthy(&(xac_obj_mode_p(opts))) || al_truthy(&(opts.get("lib"))))) {
        cons("compile", "--acr can only be used with ELF compilation (--file or --aln-manifest)")
    } else if (al_truthy(&(opts.get("acr-coop"))) && al_truthy(&(opts.get("o2")))) {
        cons("compile", "--acr-coop cannot be combined with -O2")
    } else if (!opts.get("jit-aln").is_none()) {
        cons("cli", "--acr cannot be combined with --jit-aln")
    } else if (al_truthy(&(opts.get("sandbox"))) || al_truthy(&(opts.get("safe-jit")))) {
        cons("cli", "--acr cannot be combined with --sandbox or --safe-jit")
    } else if al_truthy(&(opts.get("fast"))) {
        cons("compile", "--acr cannot be combined with --fast")
    } else if ((al_truthy(&(opts.get("xao-cache"))) || al_truthy(&(opts.get("auto-xao")))) &&
        (!(xac_xao_link_target(opts) == "x86_64-linux"))) {
        cons("compile", "--acr with --xao-cache or --auto-xao is currently supported for x86-64-linux only")
    } else if ((al_truthy(&(opts.get("xao-cache"))) || al_truthy(&(opts.get("auto-xao")))) &&
        al_truthy(&(opts.get("acr-rt-qos")))) {
        cons("compile", "--acr-rt-qos cannot be combined with --xao-cache or --auto-xao")
    } else if (!opts.get("eval-fast").is_none()) {
        cons("cli", "--acr cannot be combined with --eval-fast")
    } else if (al_truthy(&(opts.get("compile-daemon"))) ||
        al_truthy(&(opts.get("daemon-start"))) ||
        al_truthy(&(opts.get("daemon-stop"))) ||
        al_truthy(&(opts.get("daemon-status")))) {
        cons("cli", "--acr cannot be combined with daemon modes")
    } else if (al_truthy(&(opts.get("verify"))) ||
        al_truthy(&(opts.get("verify-native"))) ||
        al_truthy(&(opts.get("lean"))) ||
        (!opts.get("render").is_none()) ||
        al_truthy(&(opts.get("fmt"))) ||
        al_truthy(&(opts.get("expand-macros"))) ||
        al_truthy(&(opts.get("emit-air"))) ||
        al_truthy(&(opts.get("emit-air-l"))) ||
        (!opts.get("setup-git-diff").is_none()) ||
        al_truthy(&(opts.get("reader-self-test")))) {
        cons("cli", "--acr can only be used with ELF compilation (--file or --aln-manifest)")
    } else if (!opts.get("trace").is_none()) {
        cons("compile", "--acr does not support --trace")
    } else if al_truthy(&(opts.get("profile"))) {
        cons(
            "compile",
            if al_truthy(&(opts.get("profile-json"))) {
                "--acr does not support --profile-json"
            } else {
                "--acr does not support --profile"
            }
        )
    } else {
        None
    }
}

/// Name the batch-compile, daemon-control or warm-eval mode selected in opts (the CLI stage label), or nil.
pub fn xac_daemon_like_mode(opts: XacOpts) -> Val {
    if al_truthy(&(opts.get("compile-daemon"))) {
        "compile-daemon"
    } else if al_truthy(&(opts.get("daemon-start"))) {
        "daemon-start"
    } else if al_truthy(&(opts.get("daemon-stop"))) {
        "daemon-stop"
    } else if al_truthy(&(opts.get("daemon-status"))) {
        "daemon-status"
    } else if (!opts.get("eval-fast").is_none()) {
        "eval-fast"
    } else {
        None
    }
}

/// First per-build flag in opts that mode cannot honor, as it would be spelled on the command line, or nil:
/// `--compile-daemon` serves every batch request with the default packed x86-64 `-O1` shaken build and all capabilities,
/// the daemon controls build nothing, and `--eval-fast` runs in the daemon's sandboxed eval worker (which validates
/// `--caps` itself).
pub fn xac_daemon_dropped_flag(opts: XacOpts, mode: String) -> Val {
    let caps = opts.get("caps");
    if ((!caps.is_none()) && (!(mode == "eval-fast")) && (!(caps == "all"))) {
        concat("--caps ", caps)
    } else if al_truthy(&(opts.get("check-contracts"))) {
        "--check-contracts"
    } else if (!opts.get("trace").is_none()) {
        "--trace"
    } else if al_truthy(&(opts.get("profile"))) {
        if al_truthy(&(opts.get("profile-json"))) {
            "--profile-json"
        } else {
            "--profile"
        }
    } else if al_truthy(&(opts.get("opt-size"))) {
        "-Os"
    } else if al_truthy(&(opts.get("o2"))) {
        "-O2"
    } else if al_truthy(&(xac_non_x64_target_p(opts))) {
        concat("--target ", opts.get("target"))
    } else if al_truthy(&(opts.get("no-shake"))) {
        "--no-shake"
    } else if (al_truthy(&(opts.get("shake"))) && (!(mode == "compile-daemon"))) {
        "--shake"
    } else if al_truthy(&(opts.get("debug-info"))) {
        "-g"
    } else {
        None
    }
}

/// Fail closed instead of silently dropping a capability restriction, contract checks, tracing, profiling, -O2, an
/// AArch64 target or a shake setting that the batch compile daemon, the daemon controls or `--eval-fast` cannot apply.
pub fn xac_daemon_flags_conflict_err(opts: XacOpts) -> Val {
    let mode = xac_daemon_like_mode(opts);
    let bad = (if mode.is_none() { None } else { xac_daemon_dropped_flag(opts, mode) });
    if bad.is_none() {
        None
    } else if (mode == "compile-daemon") {
        cons(
            mode,
            concat("--compile-daemon does not support ", bad, " (batch requests always build the default x86-64 -O1 binary with all capabilities)")
        )
    } else if (mode == "eval-fast") {
        cons(mode, concat("--eval-fast does not support ", bad))
    } else {
        cons(
            mode,
            concat("--", mode, " does not support ", bad, " (pass build flags per request on --fast)")
        )
    }
}

/// Reject --no-typecheck in verification, extraction, rendering, daemon-control, and non-compiling modes.
pub fn xac_no_typecheck_conflict_err(opts: XacOpts) -> Val {
    if opts.get("no-typecheck").is_none() {
        None
    } else if al_truthy(&(opts.get("verify"))) {
        cons(
            "verify",
            "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program"
        )
    } else if al_truthy(&(opts.get("lean"))) {
        cons(
            "lean",
            "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)"
        )
    } else if (!opts.get("render").is_none()) {
        cons("render", "--render cannot be combined with --no-typecheck")
    } else if al_truthy(&(opts.get("daemon-start"))) {
        cons(
            "daemon-start",
            "--daemon-start cannot be combined with --no-typecheck (pass --no-typecheck per request on --fast or --eval-fast)"
        )
    } else if al_truthy(&(opts.get("daemon-stop"))) {
        cons("daemon-stop", "--daemon-stop cannot be combined with --no-typecheck")
    } else if al_truthy(&(opts.get("daemon-status"))) {
        cons("daemon-status", "--daemon-status cannot be combined with --no-typecheck")
    } else if (!opts.get("setup-git-diff").is_none()) {
        cons("setup-git-diff", "--setup-git-diff cannot be combined with --no-typecheck")
    } else if al_truthy(&(opts.get("reader-self-test"))) {
        cons("cli", "--reader-self-test cannot be combined with --no-typecheck")
    } else if ((!opts.get("assemble").is_none()) && (!al_truthy(&(xac_has_action_after_assemble(opts))))) {
        cons("assemble", "--assemble cannot be combined with --no-typecheck")
    } else {
        None
    }
}

/// Count how many mutually exclusive primary build output flags are set in opts.
pub fn xac_output_mode_count(opts: XacOpts) -> i64 {
    al_wrap(((if (!opts.get("bin").is_none()) { 1 } else { 0 }) + al_wrap(((if (!opts.get("out-obj").is_none()) { 1 } else { 0 }) + al_wrap(((if (!opts.get("link-exe").is_none()) { 1 } else { 0 }) + al_wrap(((if (!opts.get("link-shared").is_none()) { 1 } else { 0 }) + (if (!opts.get("link-staticlib").is_none()) { 1 } else { 0 })))))))))
}

/// Return the first active `--wasm-*` flag name in opts, or nil if none is set.
// local
fn xac_first_wasm_flag(opts: XacOpts) -> Val {
    if al_truthy(&(opts.get("wasm-no-eh"))) {
        "--wasm-no-eh"
    } else if al_truthy(&(opts.get("wasm-no-simd"))) {
        "--wasm-no-simd"
    } else if al_truthy(&(opts.get("wasm-no-tail-call"))) {
        "--wasm-no-tail-call"
    } else if al_truthy(&(opts.get("wasm-compact"))) {
        "--wasm-compact"
    } else if al_truthy(&(opts.get("wasm-strip"))) {
        "--wasm-strip"
    } else if al_truthy(&(opts.get("wasm-embedded"))) {
        "--wasm-embedded"
    } else if al_truthy(&(opts.get("wasm-import-memory"))) {
        "--wasm-import-memory"
    } else if (!opts.get("wasm-min-pages").is_none()) {
        "--wasm-min-pages"
    } else if (!opts.get("wasm-max-pages").is_none()) {
        "--wasm-max-pages"
    } else if (!opts.get("wasm-stack-size").is_none()) {
        "--wasm-stack-size"
    } else {
        None
    }
}

/// Return the first active multi-target/object/link flag name in opts, or nil if none is set.
pub fn xac_first_mt_flag(opts: XacOpts) -> Val {
    if (!opts.get("out-obj").is_none()) {
        "--out-obj"
    } else if (!opts.get("link-exe").is_none()) {
        "--link-exe"
    } else if (!opts.get("link-shared").is_none()) {
        "--link-shared"
    } else if (!opts.get("link-staticlib").is_none()) {
        "--link-staticlib"
    } else if al_truthy(&(opts.get("lib"))) {
        "--lib"
    } else if al_truthy(&(opts.get("strict-c-abi"))) {
        "--strict-c-abi"
    } else if (!opts.get("lib-prefix").is_none()) {
        "--lib-prefix"
    } else if (!opts.get("lib-tc").is_none()) {
        "--lib-tc"
    } else if al_truthy(&(opts.get("win64-leaf-tier2"))) {
        "--win64-leaf-tier2"
    } else if (!opts.get("emit-header").is_none()) {
        "--emit-header"
    } else if (!opts.get("emit-modulemap").is_none()) {
        "--emit-modulemap"
    } else if (!opts.get("android-api").is_none()) {
        "--android-api"
    } else if (!opts.get("minos").is_none()) {
        "--minos"
    } else if (!opts.get("sdk-version").is_none()) {
        "--sdk-version"
    } else if (!opts.get("link-libs-rev").is_none()) {
        "--link-lib"
    } else if (!opts.get("link-dirs-rev").is_none()) {
        "--link-dir"
    } else if al_truthy(&(xac_wasm_flags_p(opts))) {
        xac_first_wasm_flag(opts)
    } else if (!opts.get("a64-lse").is_none()) {
        if (opts.get("a64-lse") == "off") {
            "--no-a64-lse"
        } else {
            "--a64-lse"
        }
    } else if (!opts.get("a64-dotprod").is_none()) {
        if (opts.get("a64-dotprod") == "off") {
            "--no-a64-dotprod"
        } else {
            "--a64-dotprod"
        }
    } else {
        None
    }
}

/// Return the active non-compile mode flag name for conflict diagnostics, or nil.
pub fn xac_active_non_compile_flag(opts: XacOpts) -> Val {
    if al_truthy(&(opts.get("emit-air"))) {
        "--emit-air"
    } else if al_truthy(&(opts.get("emit-air-l"))) {
        "--emit-air-l"
    } else if al_truthy(&(opts.get("lean"))) {
        "--lean"
    } else if (!opts.get("render").is_none()) {
        "--render"
    } else if al_truthy(&(opts.get("fmt"))) {
        "--fmt"
    } else if al_truthy(&(opts.get("verify"))) {
        "--verify"
    } else if al_truthy(&(opts.get("verify-native"))) {
        "--verify-native"
    } else if al_truthy(&(opts.get("expand-macros"))) {
        "--expand-macros"
    } else if (!opts.get("jit-aln").is_none()) {
        "--jit-aln"
    } else if al_truthy(&(opts.get("compile-daemon"))) {
        "--compile-daemon"
    } else if al_truthy(&(opts.get("daemon-start"))) {
        "--daemon-start"
    } else if al_truthy(&(opts.get("daemon-stop"))) {
        "--daemon-stop"
    } else if al_truthy(&(opts.get("daemon-status"))) {
        "--daemon-status"
    } else if (!opts.get("eval-fast").is_none()) {
        "--eval-fast"
    } else if (!opts.get("setup-git-diff").is_none()) {
        "--setup-git-diff"
    } else if al_truthy(&(opts.get("reader-self-test"))) {
        "--reader-self-test"
    } else {
        None
    }
}

/// Reject modes that do not compile user code through a verified backend.
// local
fn xac_verify_ir_conflict_err(opts: XacOpts) -> Val {
    if al_truthy(&(opts.get("verify-ir"))) {
        let other = al_or(
            xac_active_non_compile_flag(opts),
            || al_or(
                (if al_truthy(&(opts.get("check-only"))) { "--check-only" } else { None }),
                || al_or(
                    (if al_truthy(&(opts.get("assemble"))) { "--assemble" } else { None }),
                    || (if al_truthy(&(opts.get("acr"))) { "--acr" } else { None })
                )
            )
        );
        if al_truthy(&(other)) {
            cons("cli", concat("--verify-ir cannot be combined with ", other))
        } else {
            None
        }
    } else {
        None
    }
}

/// Validate multi-target, --out-obj, --lib, Apple version, and --link-* flag combinations fail-closed.
// !caps: !exec
pub fn xac_mt_conflict_err(opts: XacOpts) -> Val {
    let apple = xac_apple_target_p(opts);
    let ios = xac_ios_target_p(opts);
    let tgt = xac_target_name(opts);
    let nc_flag = xac_active_non_compile_flag(opts);
    let mt_flag = xac_first_mt_flag(opts);
    let wasm = xac_wasm_target_p(opts);
    let xtgt = al_or(xac_android_target_p(opts), || al_or(xac_windows_target_p(opts), || wasm));
    if (al_truthy(&(apple)) && al_truthy(&(opts.get("safe-jit")))) {
        cons("jit", concat("--safe-jit is not supported on ", tgt))
    } else if (al_truthy(&(apple)) && al_truthy(&(opts.get("sandbox")))) {
        cons("jit", concat("--sandbox is not supported on ", tgt))
    } else if (al_truthy(&(apple)) && (!opts.get("jit-aln").is_none())) {
        cons("jit", concat("--jit-aln is not supported on ", tgt))
    } else if (al_truthy(&(xtgt)) && al_truthy(&(opts.get("safe-jit")))) {
        cons("jit", concat("--safe-jit is not supported on ", tgt))
    } else if (al_truthy(&(xtgt)) && al_truthy(&(opts.get("sandbox")))) {
        cons("jit", concat("--sandbox is not supported on ", tgt))
    } else if (al_truthy(&(xtgt)) && (!opts.get("jit-aln").is_none())) {
        cons("jit", concat("--jit-aln is not supported on ", tgt))
    } else if ((!nc_flag.is_none()) && (!mt_flag.is_none())) {
        cons("cli", concat(mt_flag, " cannot be combined with ", nc_flag))
    } else if ((!opts.get("assemble").is_none()) &&
        (!al_truthy(&(xac_has_action_after_assemble(opts)))) &&
        (!mt_flag.is_none())) {
        cons("cli", concat(mt_flag, " cannot be combined with --assemble"))
    } else if ((!al_truthy(&(xac_elf_exe_target_p(opts)))) &&
        (!opts.get("bin").is_none()) &&
        (!(((!opts.get("xao-cache").is_none()) || al_truthy(&(opts.get("auto-xao")))) &&
            al_truthy(&(xac_xao_target_p(opts)))))) {
        cons("compile", concat("--out-elf is not supported on ", tgt, " (", xac_obj_only_hint(opts), ")"))
    } else if (al_truthy(&(wasm)) && (!xac_link_mode(opts).is_none())) {
        cons(
            "compile",
            concat("--", xac_link_mode(opts), " is not supported on ", tgt, " (wasm32 has no native link step; the --out-obj <path.wasm> module is the final artifact)")
        )
    } else if (al_truthy(&(xtgt)) && (!al_truthy(&(ios))) && (!opts.get("run").is_none())) {
        cons(
            "run",
            concat("--run is not supported on ", tgt, " (cross-compiled artifact; run it on the target host)")
        )
    } else if ((!opts.get("android-api").is_none()) && (!al_truthy(&(xac_android_target_p(opts))))) {
        cons(
            "cli",
            concat("--android-api is only supported on Android targets (aarch64-linux-android, x86-64-linux-android); got ", tgt)
        )
    } else if ((!opts.get("a64-lse").is_none()) && (!al_truthy(&(xac_any_a64_target_p(opts))))) {
        cons(
            "cli",
            concat((if (opts.get("a64-lse") == "off") { "--no-a64-lse" } else { "--a64-lse" }), " is only supported on AArch64 targets; got ", tgt)
        )
    } else if ((!opts.get("a64-dotprod").is_none()) && (!al_truthy(&(xac_any_a64_target_p(opts))))) {
        cons(
            "cli",
            concat((if (opts.get("a64-dotprod") == "off") { "--no-a64-dotprod" } else { "--a64-dotprod" }), " is only supported on AArch64 targets; got ", tgt)
        )
    } else if ((!opts.get("emit-modulemap").is_none()) && opts.get("emit-header").is_none()) {
        cons("cli", "--emit-modulemap requires --emit-header <path>")
    } else if (al_truthy(&(ios)) && (!opts.get("link-exe").is_none())) {
        cons(
            "compile",
            concat("--link-exe is not supported on ", tgt, " (iOS targets are library-only; use --out-obj or --link-staticlib)")
        )
    } else if (al_truthy(&(ios)) && (!opts.get("run").is_none())) {
        cons("run", concat("--run is not supported on ", tgt, " (iOS targets are library-only)"))
    } else if (al_truthy(&(xac_darwin_target_p(opts))) &&
        (!opts.get("run").is_none()) &&
        (!al_truthy(&(xac_host_darwin_p())))) {
        cons("run", "--run on aarch64-apple-darwin is not supported on a non-Darwin host")
    } else if ((!opts.get("minos").is_none()) && (!al_truthy(&(apple)))) {
        cons(
            "cli",
            concat("--minos is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got ", tgt)
        )
    } else if ((!opts.get("sdk-version").is_none()) && (!al_truthy(&(apple)))) {
        cons(
            "cli",
            concat("--sdk-version is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got ", tgt)
        )
    } else if ((!opts.get("out-obj").is_none()) && (!opts.get("bin").is_none())) {
        cons("cli", "--out-obj cannot be combined with --out-elf/--bin")
    } else if (xac_output_mode_count(opts) > 1) {
        cons(
            "cli",
            "--out-elf/--bin, --out-obj, --link-exe, --link-shared, and --link-staticlib are mutually exclusive"
        )
    } else if (al_truthy(&(opts.get("lib"))) && (!opts.get("bin").is_none())) {
        cons(
            "cli",
            "--lib cannot be combined with --out-elf (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)"
        )
    } else if (al_truthy(&(opts.get("lib"))) && (!opts.get("link-exe").is_none())) {
        cons(
            "cli",
            "--lib cannot be combined with --link-exe (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)"
        )
    } else if (al_truthy(&(opts.get("lib"))) && (!al_truthy(&(xac_obj_mode_p(opts))))) {
        cons("cli", "--lib requires --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>")
    } else if ((!opts.get("lib-prefix").is_none()) && (!al_truthy(&(xac_effective_lib_p(opts))))) {
        cons("cli", "--lib-prefix requires --lib (or --link-shared/--link-staticlib, or an iOS target)")
    } else if ((!opts.get("lib-tc").is_none()) && (!al_truthy(&(xac_effective_lib_p(opts))))) {
        cons("cli", "--lib-tc requires --lib (or --link-shared/--link-staticlib)")
    } else if ((!opts.get("lib-tc").is_none()) && (!(tgt == "x86-64-linux"))) {
        cons("cli", concat("--lib-tc is only supported on x86-64-linux --lib; got ", tgt))
    } else if ((!opts.get("lib-tc").is_none()) && al_truthy(&(opts.get("freestanding")))) {
        cons("cli", "--lib-tc cannot be combined with --freestanding")
    } else if ((opts.get("lib-tc") == "r15") &&
        (al_truthy(&(opts.get("safe-jit"))) || al_truthy(&(opts.get("sandbox"))))) {
        cons("jit", "--lib-tc=r15 cannot be combined with --safe-jit or --sandbox")
    } else if (al_truthy(&(opts.get("win64-leaf-tier2"))) &&
        (!(al_truthy(&(xac_obj_mode_p(opts))) && al_truthy(&(xac_effective_lib_p(opts)))))) {
        cons("cli", "--win64-leaf-tier2 requires --lib with --out-obj (or --link-shared/--link-staticlib)")
    } else if (al_truthy(&(opts.get("win64-leaf-tier2"))) && (!(tgt == "x86-64-pc-windows-msvc"))) {
        cons(
            "cli",
            concat("--win64-leaf-tier2 is only supported on x86-64-pc-windows-msvc --lib; got ", tgt)
        )
    } else if (al_truthy(&(opts.get("win64-leaf-tier2"))) && al_truthy(&(opts.get("freestanding")))) {
        cons("cli", "--win64-leaf-tier2 cannot be combined with --freestanding")
    } else if ((!opts.get("emit-header").is_none()) && (!al_truthy(&(xac_obj_mode_p(opts))))) {
        cons("cli", "--emit-header requires --out-obj, --link-exe, --link-shared, or --link-staticlib")
    } else if (al_truthy(&(opts.get("strict-c-abi"))) && (!al_truthy(&(xac_obj_mode_p(opts))))) {
        cons("cli", "--strict-c-abi requires --out-obj, --link-exe, --link-shared, or --link-staticlib")
    } else if (((!opts.get("link-libs-rev").is_none()) || (!opts.get("link-dirs-rev").is_none())) &&
        opts.get("link-exe").is_none() &&
        opts.get("link-shared").is_none()) {
        cons("cli", "--link-lib and --link-dir require --link-exe or --link-shared")
    } else if ((!opts.get("run").is_none()) &&
        ((!opts.get("out-obj").is_none()) ||
            (!opts.get("link-shared").is_none()) ||
            (!opts.get("link-staticlib").is_none()) ||
            al_truthy(&(opts.get("lib"))))) {
        cons("cli", "--run cannot be combined with --out-obj, --lib, --link-shared, or --link-staticlib")
    } else if (((!opts.get("xao-cache").is_none()) || al_truthy(&(opts.get("auto-xao")))) &&
        (al_truthy(&(xac_obj_mode_p(opts))) || (!al_truthy(&(xac_xao_target_p(opts)))))) {
        cons(
            "compile",
            "--xao-cache/--auto-xao supports Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets (without --out-obj/--link-*/--lib)"
        )
    } else if (((!opts.get("xao-cache").is_none()) || al_truthy(&(opts.get("auto-xao")))) &&
        (!al_truthy(&(xac_elf_exe_target_p(opts)))) &&
        (!opts.get("gc-size").is_none())) {
        cons(
            "compile",
            "--gc-size cannot be combined with --xao-cache/--auto-xao on Apple Silicon or Windows targets"
        )
    } else if ((!al_truthy(&(xac_elf_exe_target_p(opts)))) &&
        nc_flag.is_none() &&
        (!al_truthy(&(xac_obj_mode_p(opts)))) &&
        (!(((!opts.get("xao-cache").is_none()) || al_truthy(&(opts.get("auto-xao")))) &&
            al_truthy(&(xac_xao_target_p(opts))))) &&
        ((!opts.get("file").is_none()) || (!opts.get("manifest").is_none()))) {
        cons("compile", concat("--out-elf is not supported on ", tgt, " (", xac_obj_only_hint(opts), ")"))
    } else {
        None
    }
}

/// Apply ALIEN_A64_LSE=1|0 only for AArch64 compile invocations after non-compile mode conflict checks pass.
// local
// !caps: (!fs-ro !exec !try)
fn xac_apply_lse_env(opts: XacOpts) -> XacOpts {
    if (opts.get("a64-lse").is_none() &&
        xac_active_non_compile_flag(opts).is_none() &&
        (!al_truthy(&(opts.get("check-only")))) &&
        (!al_truthy(&(opts.get("assemble")))) &&
        (!al_truthy(&(opts.get("help")))) &&
        (!al_truthy(&(xac_freestanding_target_p(opts)))) &&
        al_truthy(&(xac_any_a64_target_p(opts)))) {
        let lse_env = xac_getenv("ALIEN_A64_LSE");
        if (lse_env == "1") {
            map_put(opts, "a64-lse", "on")
        } else if (lse_env == "0") {
            map_put(opts, "a64-lse", "off")
        } else {
            opts
        }
    } else {
        opts
    }
}

/// Exported standalone xa_cli entrypoint: handle internal daemon RPC worker, parse/validate args, snapshot streams, and dispatch.
// !caps: (!io !fs !net !exec !try)
pub fn xa_cli_main() -> i64 {
    let t0 = sys_time_ns();
    let argv = sys_argv();
    let argv0 = al_list_head_or(argv, "");
    let args = (if argv.is_none() { None } else { tail(argv) });
    let self_dir = argv0;
    if (head(args) == "--internal-daemon-rpc") {
        let ms = xac_parse_uint(nth(2, args));
        if ((!head(tail(args)).is_none()) && al_truthy(&(ms)) && (ms >= 1) && (ms <= 60000)) {
            xac_ux_rpc_worker(head(tail(args)), ms, (al_list_head_or(tail(tail(tail(args))), None) == "pipe"))
        } else {
            1
        }
    } else if args.is_none() {
        xac_err("no arguments given (use --help for usage)")
    } else {
        xac_let_ok_with(
            e(
                if al_truthy(&(xac_list_contains_p(args, "--json"))) {
                    xac_emit_json_err("cli", e, 1, t0)
                } else {
                    xac_err(e)
                }
            ),
            (opts0(xac_host_darwin_result(xac_parse_args_loop(args, xac_default_opts()))))(_args(xac_validate_args(opts0.get("args")))),
            {
                let source_output_err = xac_source_output_conflict_err(opts0);
                let ir_err = xac_verify_ir_conflict_err(opts0);
                let pre_err = (if al_truthy(&(opts0.get("help"))) { None } else { (if (al_truthy(&(opts0.get("lean"))) && al_truthy(&(opts0.get("alien-s")))) { xac_lean_alien_s_pre_err(opts0) } else { (if (al_truthy(&(xac_freestanding_target_p(opts0))) && al_truthy(&(opts0.get("lean")))) { cons("lean", concat("--lean on freestanding target ", opts0.get("target"), " requires --alien-s")) } else { (if al_truthy(&(xac_freestanding_target_p(opts0))) { xac_fs_pre_err(opts0) } else { (if (!xac_hosted_fs_flag_err(opts0).is_none()) { xac_hosted_fs_flag_err(opts0) } else { (if (al_truthy(&(opts0.get("strict-types"))) && al_truthy(&(opts0.get("no-typecheck")))) { cons("cli", "--strict-types cannot be combined with --no-typecheck") } else { (if al_truthy(&(source_output_err)) { cons("cli", source_output_err) } else { (if al_truthy(&(ir_err)) { ir_err } else { (if (!xac_check_only_conflict_err(opts0).is_none()) { cons("cli", xac_check_only_conflict_err(opts0)) } else { (if (al_truthy(&(opts0.get("native"))) &&
                    opts0.get("verify").is_none() &&
                    opts0.get("verify-native").is_none()) { cons("cli", "--native is only valid with --verify (use --verify --native or --verify-native)") } else { (if (al_truthy(&(opts0.get("verify-native"))) ||
                    (al_truthy(&(opts0.get("verify"))) && al_truthy(&(opts0.get("native"))))) { {
                    let ce = xac_verify_native_conflict_err(opts0);
                    if ce.is_none() {
                        None
                    } else {
                        cons("verify-native", ce)
                    }
                } } else { (if (!xac_strict_types_conflict_err(opts0).is_none()) { xac_strict_types_conflict_err(opts0) } else { (if (!xac_acr_conflict_err(opts0).is_none()) { xac_acr_conflict_err(opts0) } else { (if (!xac_debug_info_mode_err(opts0).is_none()) { xac_debug_info_mode_err(opts0) } else { (if (!xac_o0_mode_err(opts0).is_none()) { xac_o0_mode_err(opts0) } else { (if (!xac_daemon_flags_conflict_err(opts0).is_none()) { xac_daemon_flags_conflict_err(opts0) } else { (if (!xac_no_typecheck_conflict_err(opts0).is_none()) { xac_no_typecheck_conflict_err(opts0) } else { (if (!xac_fmt_only_opt_err(opts0).is_none()) { cons("cli", xac_fmt_only_opt_err(opts0)) } else { (if (!xac_mode_only_opt_err(opts0).is_none()) { cons("cli", xac_mode_only_opt_err(opts0)) } else { (if al_truthy(&(opts0.get("fmt"))) { {
                    let ce = xac_fmt_conflict_err(opts0);
                    if ce.is_none() {
                        None
                    } else {
                        cons("fmt", ce)
                    }
                } } else { (if al_truthy(&(opts0.get("expand-macros"))) { {
                    let ce = xac_expand_macros_conflict_err(opts0);
                    if ce.is_none() {
                        None
                    } else {
                        cons("expand-macros", ce)
                    }
                } } else { (if (al_truthy(&(opts0.get("emit-air"))) || al_truthy(&(opts0.get("emit-air-l")))) { {
                    let ce = xac_emit_air_conflict_err(opts0);
                    if ce.is_none() {
                        None
                    } else {
                        cons((if al_truthy(&(opts0.get("emit-air-l"))) { "emit-air-l" } else { "emit-air" }), ce)
                    }
                } } else { (if (!xac_mt_conflict_err(opts0).is_none()) { xac_mt_conflict_err(opts0) } else { None }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) });
                if (!pre_err.is_none()) {
                    xac_err_opts(opts0, head(pre_err), tail(pre_err), 1, t0)
                } else {
                    let opts1 = xac_apply_lse_env(opts0);
                    let mres = xac_mat_keys(
                        if al_truthy(&(opts1.get("fmt-in-place"))) {
                            vec!["file-arg", "aln-file-arg", "jit-aln"]
                        } else {
                            vec!["file", "file-arg", "aln-file-arg", "jit-aln"]
                        },
                        opts1,
                        None
                    );
                    if head(mres).is_none() {
                        let rc = xac_err_opts(opts1, "cli", head(tail(mres)), 1, t0);
                        xac_rm_temp_dir(tail(tail(mres)));
                        rc
                    } else {
                        let mp = tail(mres);
                        let rc = xac_dispatch_st(al_at(mp, 0), self_dir, t0, al_at(mp, 2));
                        xac_rm_temp_dir(al_at(mp, 1));
                        rc
                    }
                }
            }
        )
    }
}

