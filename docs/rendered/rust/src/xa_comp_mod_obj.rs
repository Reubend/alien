// [Alien pure view (rust) | 213 fns, 0 structs | 24 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Parse a dotted major.minor[.patch] Apple version string into packed Mach-O LC_BUILD_VERSION u32 (0 if nil/empty).
pub fn xa_obj_parse_ver_parts(s: Val, i: Val, n: Val, cur: Val, parts: Val) -> Val {
    if (i >= n) {
        reverse(cons(cur, parts))
    } else {
        let c = al_at(s, i);
        if (c == 46) {
            xa_obj_parse_ver_parts(s, al_wrap((i + 1)), n, 0, cons(cur, parts))
        } else {
            xa_obj_parse_ver_parts(s, al_wrap((i + 1)), n, al_wrap((al_wrap((cur * 10)) + al_wrap((c - 48)))), parts)
        }
    }
}

/// Convert an optional version string ("14.0" / "17.2.1") or integer into Mach-O packed u32 version.
pub fn xa_obj_parse_ver(v: Val) -> Val {
    if v.is_none() {
        0
    } else if numberp(v) {
        v
    } else if ((!stringp(v)) || (v.len() == 0)) {
        0
    } else {
        let ps = xa_obj_parse_ver_parts(v, 0, v.len(), 0, None);
        let maj = (if pairp(ps) { head(ps) } else { 0 });
        let min_2 = (if (pairp(ps) && pairp(tail(ps))) { head(tail(ps)) } else { 0 });
        let pat = (if (pairp(ps) && pairp(tail(ps)) && pairp(tail(tail(ps)))) { head(tail(tail(ps))) } else { 0 });
        xa_macho_pack_ver(maj, min_2, pat)
    }
}

/// Extract lowercased alien-fn names from export-c declarations so tree-shaking retains all C-exported roots.
pub fn xa_obj_export_fn_names(exps: Val, acc: Val) -> Val {
    if exps.is_none() {
        reverse(acc)
    } else {
        let afn = string_downcase(xa_ffi_exp_alien_fn(head(exps)).to_string());
        xa_obj_export_fn_names(tail(exps), cons(afn, acc))
    }
}

/// Extract C symbol names from export-c declarations for object-file global symbol table export.
pub fn xa_obj_export_c_syms(exps: Val, acc: Val) -> Val {
    if exps.is_none() {
        reverse(acc)
    } else {
        xa_obj_export_c_syms(tail(exps), cons(xa_ffi_exp_c_sym(head(exps)), acc))
    }
}

/// Extract lowercased Alien function names from static ffi-callback descriptors for tree-shaker rooting.
pub fn xa_obj_cb_fn_names(cbs: Val, acc: Val) -> Val {
    if cbs.is_none() {
        reverse(acc)
    } else {
        let afn = string_downcase((nth(1, head(cbs))).to_string());
        xa_obj_cb_fn_names(tail(cbs), cons(afn, acc))
    }
}

/// Prepare a cmod for multi-target --out-obj compilation with mt-opts attached and export-c, callback, and
/// standalone C-main entry (`xa-cli-main`/`main` outside --lib) roots preserved; `&rest` calls are normalized before the
/// `-O2` arity precheck and the `apply` proper-list guard prelude is kept, exactly as in `xa-air-prep-cmod-head`.
// !caps: (!jit !try)
pub fn xa_air_prep_cmod_mt(forms: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val, mt_opts: Val) -> Val {
    xa_air_prep_cmod_mt_stash(forms, caps_str, shk, o2, contracts, tc_mode, mt_opts, None)
}

/// `xa-air-prep-cmod-mt` with `allow-stash` admitting the host actor stash ops (`__xa_recv_stash_take` /
/// `__xa_recv_stash_put`) like `xa-compile-air-m4b-elf-eval`, for the trusted `tools/xa_eval_ext.aln` evaluator object.
// !caps: (!jit !try)
pub fn xa_air_prep_cmod_mt_stash(forms: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val, mt_opts: Val, allow_stash: Val) -> Val {
    let cspec = xa_parse_caps_spec(caps_str);
    let cflags0 = if (al_truthy(&(contracts)) || (!cspec.is_none())) {
        vec![contracts, cspec, None, None]
    } else {
        None
    };
    let strict_tc = al_eq(tc_mode, sym("strict"));
    let no_tc = ((!al_truthy(&(strict_tc))) && (!tc_mode.is_none()));
    let cflags1 = xa_cflags_with_tc(cflags0, no_tc, strict_tc);
    let cflags = xa_cflags_with_mt(cflags1, mt_opts);
    let upm = xa_expand_user_macros_pm(forms, allow_stash, None);
    let uforms = head(upm);
    let has_user_std = (!((xa_prep_user_std_defs(uforms, None)).is_none()));
    let hmask = xa_air_needed_hook_mask(uforms, true, has_user_std);
    let needs_plp = xa_air_rest_apply_plp_p(uforms);
    let need_embed = if al_truthy(&(has_user_std)) {
        has_user_std
    } else {
        (if al_truthy(&(needs_plp)) { needs_plp } else { (!((hmask & 96) == 0)) })
    };
    let pforms = xa_mod_localize_gen_privs(xa_prep_forms_opts(uforms, need_embed, allow_stash), tail(upm));
    let std_roots0a = xa_air_std_roots(true, (if al_truthy(&(shk)) { 0 } else { hmask }), None);
    let std_roots0 = (if al_truthy(&(needs_plp)) { cons("xa-std-proper-list-p", std_roots0a) } else { std_roots0a });
    let mod0a = xa_cmod_new();
    let xcmo2 = vec![o2, None, None, cflags];
    let mod0 = xa_cmod_upd(mod0a, _prof, None, _pure, true, _o2, xcmo2);
    let mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0));
    let ffi = xa_cmod_ffi(mod1);
    let exps = (if pairp(ffi) { tail(ffi) } else { None });
    let cbs = xa_ffi_collect_callbacks(mod1);
    let exp_roots = xa_obj_export_fn_names(exps, None);
    let cb_roots = xa_obj_cb_fn_names(cbs, None);
    let ent_roots = if (pairp(mt_opts) && (nth(2, mt_opts)).is_none()) {
        vec!["xa-cli-main", "main"]
    } else {
        None
    };
    let std_roots = xa_append_fast(ent_roots, xa_append_fast(cb_roots, xa_append_fast(exp_roots, std_roots0)));
    let mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, shk.is_none()));
    let mod1s = xa_air_shake_mod(mod1u, shk, std_roots, has_user_std);
    let _dead = xa_air_check_dropped_user_fns(mod1u, mod1s);
    let mod1c = xa_check_caps_mod(
        if (shk.is_none() || xa_cmod_caps(mod1s).is_none()) {
            mod1s
        } else {
            xa_check_fn_caps_mod(mod1s, true)
        }
    );
    let mres0 = if al_truthy(&(o2)) {
        xa_o2_mres_build(xa_cmod_xcmfunord(mod1c), xa_cmod_xcmfuns(mod1c), None)
    } else {
        None
    };
    let prety = (if al_truthy(&(o2)) { xa_o2_precheck_types_with(mod1c, mres0) } else { None });
    xa_trace_cache_retcounts(head(xa_nte_stage(mod1c, mres0, o2, (!prety.is_none()), None)))
}

/// Build the extra runtime root list required by --out-obj (--lib lifecycle, FFI marshalers, PAL, and main init).
/// BigInt literals and quoted constants (xa_init_program decodes them with rt_cstr_to_num / rt_w2p_alloc_vec_nil)
/// add their roots in xa-obj-rt-roots-for. When `exact-ffi-p` is true (compact `--lib`), FFI marshalers are scanned
/// directly from `exp-ir`/`cb-ir`/`u-irs` instead of rooting all 18 marshalers unconditionally.
pub fn xa_obj_rt_extra_roots(lib_p: Val, has_ffi_p: Val, bclo_flbls: Val) -> Val {
    xa_obj_rt_extra_roots_opts(lib_p, has_ffi_p, None, bclo_flbls)
}

/// Option-taking core of `xa-obj-rt-extra-roots`: when `exact-ffi-p` is true, omits dead GC/intern/arena/error roots
/// and the bulk 18-entry FFI marshaler list (the caller supplies exact `rt_*` symbols scanned from emitted IR).
pub fn xa_obj_rt_extra_roots_opts(lib_p: Val, has_ffi_p: Val, exact_ffi_p: Val, bclo_flbls: Val) -> Val {
    let base0 = if al_truthy(&(exact_ffi_p)) {
        vec![
            "rt_err_arity",
            "rt_err_notfn",
            "rt_sb_stack_err",
            "rt_freeze_const_globals",
            "rt_pal_init_fsgsbase",
            "rt_pal_mmap_anon_raw",
            "rt_pal_munmap_raw",
            "rt_pal_stack_limit_raw",
            "rt_pal_futex_table_init",
            "rt_pal_futex_table_destroy",
            "rt_pal_exit"
        ]
    } else {
        vec![
            "rt_gc_run",
            "rt_alloc_slow",
            "rt_cons_slow",
            "rt_err_arity_clo",
            "rt_err_arity",
            "rt_err_notfn",
            "rt_err_not_vec",
            "rt_sb_stack_err",
            "rt_err_catch_depth",
            "rt_bad_ret",
            "rt_arena_unwind_to",
            "rt_arena_unwind_to_depth",
            "rt_freeze_const_globals",
            "rt_intern_buf",
            "rt_b_vec",
            "rt_rem_slot",
            "rt_pal_init_fsgsbase",
            "rt_pal_mmap_anon_raw",
            "rt_pal_munmap_raw",
            "rt_pal_stack_limit_raw",
            "rt_pal_futex_table_init",
            "rt_pal_futex_table_destroy",
            "rt_pal_exit"
        ]
    };
    let ffi_roots = (if (al_truthy(&(has_ffi_p)) && (!al_truthy(&(exact_ffi_p)))) { vec![
        "rt_ffi_i64_to_val",
        "rt_ffi_u64_to_val",
        "rt_ffi_val_to_i64",
        "rt_ffi_val_to_u64",
        "rt_ffi_val_to_i32",
        "rt_ffi_val_to_u32",
        "rt_ffi_box_f64",
        "rt_ffi_val_to_f64",
        "rt_ffi_val_to_f32",
        "rt_ffi_val_to_bool",
        "rt_ffi_bool_to_val",
        "rt_ffi_cstr_to_val",
        "rt_ffi_cbytes_to_val",
        "rt_ffi_cmutbytes_to_val",
        "rt_ffi_val_to_cstr_buf",
        "rt_ffi_cleanup_unwind",
        "rt_ffi_cleanup_pop_one",
        "rt_ffi_set_last_err",
        "rt_ffi_clear_last_err",
        "rt_ffi_set_last_err_val"
    ] } else { (if al_truthy(&(has_ffi_p)) { vec!["rt_ffi_cleanup_unwind"] } else { None }) });
    let mode_roots = if al_truthy(&(lib_p)) {
        vec![
            "rt_lib_init",
            "rt_lib_attach_tc",
            "rt_lib_thread_detach",
            "rt_lib_shutdown",
            "rt_lib_last_error",
            "rt_lib_init_globals_on_tc",
            "rt_lib_tc_destroy",
            "rt_ffi_cleanup_unwind",
            "rt_ffi_set_last_err_val"
        ]
    } else {
        vec!["rt_init_main_tc"]
    };
    xa_append_fast(bclo_flbls, xa_append_fast(mode_roots, xa_append_fast(ffi_roots, base0)))
}

/// Extend the --out-obj runtime roots with the xa_init_program roots of xa-obj-init-rt-roots.
pub fn xa_obj_rt_roots_for(cmod: Val, lib_p: Val, has_ffi_p: Val, bclo_flbls: Val) -> Val {
    xa_append_fast(xa_obj_init_rt_roots(cmod), xa_obj_rt_extra_roots(lib_p, has_ffi_p, bclo_flbls))
}

/// Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs, `f64-p` (`t` on x86-64, `nil` on AArch64),
/// and `qs-p` (when static pair quotes unpack lazily in `.bss` instead of calling `rt_b_cons` at startup).
// local
fn xa_obj_rt_roots_for_opts_qs(cmod: Val, lib_p: Val, has_ffi_p: Val, exact_ffi_p: Val, f64_p: Val, qs_p: Val, ir_refs: Val, bclo_flbls: Val) -> Val {
    xa_append_fast(
        xa_obj_init_rt_roots_qs(cmod, f64_p, qs_p),
        xa_append_fast(ir_refs, xa_obj_rt_extra_roots_opts(lib_p, has_ffi_p, exact_ffi_p, bclo_flbls))
    )
}

/// Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs and `f64-p` (`t` on x86-64, `nil` on AArch64).
// local
fn xa_obj_rt_roots_for_opts(cmod: Val, lib_p: Val, has_ffi_p: Val, exact_ffi_p: Val, f64_p: Val, ir_refs: Val, bclo_flbls: Val) -> Val {
    xa_obj_rt_roots_for_opts_qs(cmod, lib_p, has_ffi_p, exact_ffi_p, f64_p, None, ir_refs, bclo_flbls)
}

/// Build the set of legitimate external symbols of a relocatable object: every libc/libSystem symbol the runtime
/// imports (PAL call-ext targets) plus the user's extern-c C symbols.
pub fn xa_obj_allowed_exts(exts: Val) -> Val {
    let m0 = xa_obj_str_set_loop(xa_air_rt_pal_import_names(), HashMap::new());
    xa_obj_str_set_loop(xa_obj_extern_c_syms(exts, None), m0)
}

/// Target-aware xa-obj-allowed-exts: Windows objects also import the Win32 PAL symbols (kernel32 and friends) and the
/// GetLastError/SetLastError pair the Win64 entry wrappers call to preserve the caller's last-error value.
pub fn xa_obj_allowed_exts_td(exts: Val, td: Val) -> Val {
    let m = xa_obj_allowed_exts(exts);
    if ((!td.is_none()) && al_truthy(&(xa_air_rt_target_windows_p(td)))) {
        xa_obj_str_set_loop(cons("GetLastError", cons("SetLastError", xa_air_rt_pal_win_import_names())), m)
    } else {
        m
    }
}

/// Insert every string of xs into map m as a key mapped to t.
pub fn xa_obj_str_set_loop(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_obj_str_set_loop(tail(xs), map_put(m, head(xs), true))
    }
}

/// Collect the C symbols of extern-c declarations.
pub fn xa_obj_extern_c_syms(exts: Val, acc: Val) -> Val {
    if exts.is_none() {
        reverse(acc)
    } else {
        xa_obj_extern_c_syms(tail(exts), cons(xa_ffi_ext_c_sym(head(exts)), acc))
    }
}

/// Fail closed at compile time when an undefined reference is not a runtime import or user extern-c symbol: a
/// missing internal rt_*/xa_* routine or label must never become an undefined import resolved by the host link.
pub fn xa_obj_check_exts(ext_syms: Val, allowed: Val) -> Val {
    if ext_syms.is_none() {
        true
    } else if allowed.contains_key(head(ext_syms)) {
        xa_obj_check_exts(tail(ext_syms), allowed)
    } else {
        panic!("{}", concat("xa-compile-air-obj: unresolved internal symbol ", concat(head(ext_syms).to_string(), " (not a runtime libc import or extern-c symbol)")));
    }
}

/// Reject extern-c C symbols that name a label defined inside the object: the call would bind to the internal
/// routine with the C ABI instead of the foreign function.
pub fn xa_obj_check_extern_collisions(exts: Val, def_m: Val) -> Val {
    if exts.is_none() {
        true
    } else if def_m.contains_key(xa_ffi_ext_c_sym(head(exts))) {
        panic!("{}", concat("FFI error: extern-c symbol ", concat(xa_ffi_ext_c_sym(head(exts)), " collides with an internal symbol of the compiled object")));
    } else {
        xa_obj_check_extern_collisions(tail(exts), def_m)
    }
}

/// Fail closed when an exported global name (export-c or lifecycle/main symbol, the keys of watch) is defined twice
/// in a normalized x86-64 IR stream: an export colliding with an internal label would otherwise silently resolve to
/// whichever definition the assembler saw last. Returns the updated seen map.
pub fn xa_obj_x64_check_dup_labels(insts: Val, watch: Val, seen: Val) -> Val {
    if insts.is_none() {
        seen
    } else {
        let ins = head(insts);
        if (pairp(ins) && (head(ins) == 0) && watch.contains_key(nth(1, ins))) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                panic!("{}", concat("FFI error: exported symbol ", concat(lbl.to_string(), " collides with an internal symbol")));
            } else {
                xa_obj_x64_check_dup_labels(tail(insts), watch, map_put(seen, lbl, true))
            }
        } else {
            xa_obj_x64_check_dup_labels(tail(insts), watch, seen)
        }
    }
}

/// AArch64 twin of xa-obj-x64-check-dup-labels over `(lbl NAME)` code/data forms.
pub fn xa_obj_a64_check_dup_labels(forms: Val, watch: Val, seen: Val) -> Val {
    if forms.is_none() {
        seen
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("lbl")) && watch.contains_key(nth(1, f))) {
            let lbl = nth(1, f);
            if seen.contains_key(lbl) {
                panic!("{}", concat("FFI error: exported symbol ", concat(lbl.to_string(), " collides with an internal symbol")));
            } else {
                xa_obj_a64_check_dup_labels(tail(forms), watch, map_put(seen, lbl, true))
            }
        } else {
            xa_obj_a64_check_dup_labels(tail(forms), watch, seen)
        }
    }
}

/// Insert the car of every (label . offset) pair (relocated .bss buffers) into map m as a key mapped to t.
pub fn xa_obj_pair_key_set(pairs: Val, m: Val) -> Val {
    if pairs.is_none() {
        m
    } else {
        xa_obj_pair_key_set(tail(pairs), map_put(m, head(head(pairs)), true))
    }
}

/// Index every `(lbl NAME)` of an AArch64 code/data form list into map m.
pub fn xa_obj_a64_label_set(forms: Val, m: Val) -> Val {
    if forms.is_none() {
        m
    } else {
        let f = head(forms);
        xa_obj_a64_label_set(tail(forms), (if (pairp(f) && al_eq(head(f), sym("lbl"))) { map_put(m, nth(1, f), true) } else { m }))
    }
}

/// Drop `"rt_b_cons"` from a quote root list: static-quote DAGs unpack cons cells in `.bss` via `xa_qs_fix` instead.
// local
fn xa_obj_drop_cons_root(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        reverse(acc)
    } else if (head(rs) == "rt_b_cons") {
        xa_obj_drop_cons_root(tail(rs), acc)
    } else {
        xa_obj_drop_cons_root(tail(rs), cons(head(rs), acc))
    }
}

/// Partition `(qid . datum)` quotes into `(eager . static)` for lazy static-quote DAG root scanning.
// local
fn xa_obj_split_qs_quos(quos: Val, eager: Val, static_: Val) -> Val {
    if quos.is_none() {
        cons(eager, static_)
    } else {
        let ent = head(quos);
        if al_truthy(&(xa_qs_static_p(tail(ent)))) {
            xa_obj_split_qs_quos(tail(quos), eager, cons(ent, static_))
        } else {
            xa_obj_split_qs_quos(tail(quos), cons(ent, eager), static_)
        }
    }
}

/// Runtime roots `xa_init_program` needs beyond the user module when `qs-p` offloads static pair quotes to the `.bss`
/// DAG: eager quotes keep all roots while static quotes keep only atom initializers (f64, BigInt, symbol).
// local
fn xa_obj_init_rt_roots_qs(cmod: Val, f64_p: Val, qs_p: Val) -> Val {
    if (!al_truthy(&(qs_p))) {
        xa_obj_init_rt_roots_for(cmod, f64_p)
    } else {
        let r0 = (if xa_cmod_xcmbigord(cmod).is_none() { None } else { vec!["rt_cstr_to_num"] });
        let sp = xa_obj_split_qs_quos(xa_cmod_xcmquos(cmod), None, None);
        let r1 = xa_air_rt_scan_quos_roots(head(sp), f64_p, r0);
        let sr = xa_obj_drop_cons_root(xa_air_rt_scan_quos_roots(tail(sp), f64_p, None), None);
        xa_append_fast(sr, r1)
    }
}

/// Runtime roots `xa_init_program` needs beyond the user module: `rt_cstr_to_num` for BigInt literals plus only the
/// exact initializer helpers required by quoted constants (`xa-air-rt-scan-quos-roots`).
pub fn xa_obj_init_rt_roots_for(cmod: Val, f64_p: Val) -> Val {
    let r0 = (if xa_cmod_xcmbigord(cmod).is_none() { None } else { vec!["rt_cstr_to_num"] });
    xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod), f64_p, r0)
}

/// Default x86-64 wrapper for `xa-obj-init-rt-roots-for`.
pub fn xa_obj_init_rt_roots(cmod: Val) -> Val {
    xa_obj_init_rt_roots_for(cmod, true)
}

/// Resolve an export-c alien-fn symbol to its mangled AIR function label from fn-lbl-map.
pub fn xa_obj_resolve_fn_lbl(fname: Val, fn_lbl_map: Val) -> Val {
    let k = string_downcase(fname.to_string());
    let hit = xa_sb_get(k, fn_lbl_map);
    if hit.is_none() {
        panic!("{}", concat("xa-compile-air-obj: export-c function label not found: ", k));
    } else {
        head(tail(hit))
    }
}

/// Pick standalone C main entry label ("xa-cli-main" or "main") from fn-lbl-map, or nil if none defined.
pub fn xa_obj_pick_entry_lbl(fn_lbl_map: Val) -> Val {
    let h1 = xa_sb_get("xa-cli-main", fn_lbl_map);
    if (!h1.is_none()) {
        head(tail(h1))
    } else {
        let h2 = xa_sb_get("main", fn_lbl_map);
        if (!h2.is_none()) {
            head(tail(h2))
        } else {
            None
        }
    }
}

/// Compile a list of AIR-L functions to x86-64 peepholed IR lists for target descriptor td, threading cmod; checked
/// builds re-check each peepholed function, since the post-emission check inside the backend precedes the peephole.
// local
fn xa_obj_x64_compile_fns_td_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, ra_tgt: Val, td: Val, check_p: Val, nogc: Val, nhr_ctx: Val, fpre: Val, qs_p: Val, acc: Val) -> Val {
    if funcs.is_none() {
        cons(cmod, reverse(acc))
    } else {
        let res = if al_truthy(&(fpre)) {
            xa_be_x64_compile_fn_legalized(
                xa_be_x64_legalize_fpx(head(funcs), fpre, true),
                fn_lbl_map,
                data_map,
                cmod,
                None,
                check_p,
                ra_tgt,
                None,
                td,
                nogc,
                nhr_ctx,
                None
            )
        } else {
            xa_be_x64_compile_fn_td_nhr(
                head(funcs),
                fn_lbl_map,
                data_map,
                cmod,
                None,
                check_p,
                ra_tgt,
                td,
                nogc,
                nhr_ctx
            )
        };
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let pl = tail(res);
            let new_mod = nth(1, pl);
            let ir0 = xa_peephole_for_mod(nth(0, pl), new_mod);
            let e = if al_truthy(&(check_p)) {
                xa_be_x64_final_ir_err(xa_air_fn_name(head(funcs)), ir0, nth(2, pl))
            } else {
                None
            };
            let qsl = if al_truthy(&(qs_p)) {
                xa_qs_new_lbls(xa_cmod_xcmquos(new_mod), xa_cmod_xcmquos(cmod), new_mod, None)
            } else {
                None
            };
            let ir = (if qsl.is_none() { ir0 } else { xa_qs_rewrite_ir(ir0, qsl, None) });
            if al_truthy(&(e)) {
                panic!("{}", e);
            } else {
                xa_obj_x64_compile_fns_td_loop(tail(funcs), fn_lbl_map, data_map, xa_cmod_upd(new_mod, _code, None), ra_tgt, td, check_p, nogc, nhr_ctx, fpre, qs_p, cons(ir, acc))
            }
        }
    }
}

/// Compile a list of AIR-L functions to x86-64 IR for td, threading module-wide nogc and no-heap-regs facts.
pub fn xa_obj_x64_compile_fns_td(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, ra_tgt: Val, td: Val, acc: Val) -> Val {
    xa_obj_x64_compile_fns_td_ir(funcs, fn_lbl_map, data_map, cmod, ra_tgt, td, None, acc)
}

/// Compile x86-64 user functions with optional backend IR checks.
pub fn xa_obj_x64_compile_fns_td_ir(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, ra_tgt: Val, td: Val, check_p: Val, acc: Val) -> Val {
    let qs_p = if (!td.is_none()) {
        (if al_truthy(&(xa_tgt_coff_p(td))) { (!al_truthy(&(xa_cmod_sandbox_p(cmod)))) } else { None })
    } else {
        None
    };
    xa_obj_x64_compile_fns_td_loop(funcs, xa_be_x64_fpx_label_map(fn_lbl_map), data_map, cmod, ra_tgt, td, check_p, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, ra_tgt), None, qs_p, acc)
}

/// Runtime object bodies inherit checked whole-runtime FP feature preconditions from the template shards.
pub fn xa_obj_x64_compile_rt_td(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, ra_tgt: Val, td: Val) -> Val {
    xa_obj_x64_compile_fns_td_loop(funcs, fn_lbl_map, data_map, cmod, ra_tgt, td, None, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, ra_tgt), xa_be_x64_fpx_user_table(), None, None)
}

/// Compile a list of AIR-L functions to x86-64 peepholed IR lists, threading cmod.
pub fn xa_obj_x64_compile_fns(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, acc: Val) -> Val {
    xa_obj_x64_compile_fns_td(funcs, fn_lbl_map, data_map, cmod, xa_air_ra_target_x64(), None, acc)
}

/// Flatten a list of IR instruction lists into one forward IR list tail-recursively.
pub fn xa_obj_flatten_irs_rev(irs: Val, acc: Val) -> Val {
    if irs.is_none() {
        reverse(acc)
    } else {
        xa_obj_flatten_irs_rev(tail(irs), xa_rev_prepend(head(irs), acc))
    }
}

/// Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map and target td.
pub fn xa_obj_x64_emit_tramps_td(exps: Val, lib_pfx: Val, td: Val, fn_lbl_map: Val, acc: Val) -> Val {
    if exps.is_none() {
        xa_obj_flatten_irs_rev(reverse(acc), None)
    } else {
        let d = head(exps);
        let flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
        let tir = xa_be_x64_emit_export_c_tramp_lbl_td(d, lib_pfx, flbl, td);
        xa_obj_x64_emit_tramps_td(tail(exps), lib_pfx, td, fn_lbl_map, cons(tir, acc))
    }
}

/// Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
pub fn xa_obj_x64_emit_tramps(exps: Val, lib_pfx: Val, fn_lbl_map: Val, acc: Val) -> Val {
    xa_obj_x64_emit_tramps_td(exps, lib_pfx, None, fn_lbl_map, acc)
}

/// Emit a GC-scannable 2-root prologue for tc-r15 mode (pushing tagged nil in slot -32 to preserve -40-slot*8 offsets).
/// A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
pub fn xa_obj_x64_pro_r15(nslots: Val, acc: Val) -> Val {
    let _n = xa_frame_slots_check(nslots);
    let buf = xa_asm(acc, push(5));
    let buf_2 = xa_asm(buf, mov_rr(5, 4));
    let buf_3 = xa_asm(buf_2, push_i(nslots));
    let buf_4 = xa_asm(buf_3, push(3));
    let buf_5 = xa_asm(buf_4, push(14));
    let buf_6 = xa_asm(buf_5, push_i(7));
    xa_rt_pro_slots((nslots - 3), buf_6)
}

/// Emit a 2-root epilogue for tc-r15 mode restoring r14/rbx/rsp/rbp without touching r15.
pub fn xa_obj_x64_epi_r15(acc: Val) -> Val {
    xa_asm(acc, mov_rm(14, 5, -24), mov_rm(3, 5, -16), mov_rr(4, 5), pop(5), ret())
}

/// Emit x86-64 xa_init_program IR over explicit emission-ordered quotes `rquos` for relocatable object builds.
pub fn xa_obj_x64_init_program_ir_for(qmod0: Val, rquos: Val, top_fn: Val, tc_r15_p: Val) -> Val {
    let initregs = (if al_truthy(&(tc_r15_p)) { vec![3, 14] } else { vec![3, 14, 15] });
    let ctx0 = make_xa_fnctx("", "", None, None, 0, 0, None, None, None, None, None, initregs, 0, None);
    let rq = xa_init_quotes_loop(rquos, ctx0, qmod0);
    let ctx2 = head(rq);
    let qmod1 = tail(rq);
    let quocode = reverse(xa_cmod_xcmcode(qmod1));
    let smod2 = xa_cmod_upd(qmod1, _code, None);
    let objpfx = xa_cmod_xcmobjpfx(smod2);
    let nslots0 = (3 + xa_fnctx_xfcmaxslot(ctx2));
    let nslots = (if ((nslots0 & 1) == 0) { al_wrap((nslots0 + 1)) } else { nslots0 });
    let buf = xa_asm(None, label("xa_init_program"));
    let buf_2 = if al_truthy(&(tc_r15_p)) {
        xa_obj_x64_pro_r15(nslots, buf)
    } else {
        xa_rt_pro_with(nslots, 0, buf)
    };
    let buf_3 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod2)), objpfx, buf_2);
    let buf_4 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_3);
    let buf_5 = xa_rev_prepend(quocode, buf_4);
    let buf_6 = xa_asm(buf_5, call("rt_freeze_const_globals"));
    let topcode = if xa_cmod_xcmtops(smod2).is_none() {
        None
    } else {
        xa_asm(None, call(concat("xfn_", top_fn)))
    };
    let tpr = xa_emit_init_topcode(topcode, true, smod2, buf_6);
    let smod2b = tail(tpr);
    let buf_7 = (if al_truthy(&(tc_r15_p)) { xa_obj_x64_epi_r15(head(tpr)) } else { xa_rt_epi_onto(head(tpr)) });
    let opt = xa_peephole_for_mod(reverse(buf_7), smod2b);
    cons(xa_cmod_upd(smod2b, _code, None), opt)
}

/// Emit x86-64 xa_init_program IR list for relocatable object builds with optional tc-r15 2-root mode.
pub fn xa_obj_x64_init_program_ir_opts(cmod: Val, top_fn: Val, tc_r15_p: Val) -> Val {
    let qmod0 = xa_cmod_upd(cmod, _code, None, _cold, None);
    xa_obj_x64_init_program_ir_for(qmod0, reverse(xa_cmod_xcmquos(qmod0)), top_fn, tc_r15_p)
}

/// Emit x86-64 xa_init_program IR list for relocatable object builds, returning (cmod . ir-list).
pub fn xa_obj_x64_init_program_ir(cmod: Val, top_fn: Val) -> Val {
    xa_obj_x64_init_program_ir_opts(cmod, top_fn, None)
}

/// Index all defined labels in normalized x86-64 IR into a map.
pub fn xa_obj_x64_collect_defs(insts: Val, m: Val) -> Val {
    if insts.is_none() {
        m
    } else {
        let ins = head(insts);
        if (pairp(ins) && (head(ins) == 0)) {
            xa_obj_x64_collect_defs(tail(insts), map_put(m, nth(1, ins), true))
        } else {
            xa_obj_x64_collect_defs(tail(insts), m)
        }
    }
}

/// Scan normalized x86-64 code IR for external undefined symbol references not in def-m.
pub fn xa_obj_x64_collect_exts(insts: Val, def_m: Val, seen: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(acc)
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let lbl = (if ((op == 7) || (op == 9)) { nth(1, ins) } else { (if ((op == 15) || (op == 16)) { nth(2, ins) } else { (if (op == 17) { nth(1, ins) } else { None }) }) });
        if (stringp(lbl) && def_m.get(lbl).is_none() && seen.get(lbl).is_none()) {
            xa_obj_x64_collect_exts(tail(insts), def_m, map_put(seen, lbl, true), cons(lbl, acc))
        } else {
            xa_obj_x64_collect_exts(tail(insts), def_m, seen, acc)
        }
    }
}

/// Compile a list of AIR-L functions to AArch64 IR lists for tgt-desc, threading cmod.
pub fn xa_obj_a64_compile_fns(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, ra_tgt: Val, acc: Val) -> Val {
    xa_obj_a64_compile_fns_nhr(funcs, fn_lbl_map, data_map, cmod, ra_tgt, None, None, acc)
}

/// `xa-obj-a64-compile-fns` with AArch64 no-heap-regs facts `nhr` (a module map from `xa-be-a64-user-nhr-fns`, or nil).
pub fn xa_obj_a64_compile_fns_nhr(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, ra_tgt: Val, nhr: Val, check_p: Val, acc: Val) -> Val {
    if funcs.is_none() {
        cons(cmod, reverse(acc))
    } else {
        let res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
            head(funcs),
            fn_lbl_map,
            data_map,
            cmod,
            None,
            check_p,
            ra_tgt,
            None,
            nhr
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let pl = tail(res);
            let ir = nth(0, pl);
            let ncmod = xa_be_a64_cmod_reset_code(nth(1, pl));
            xa_obj_a64_compile_fns_nhr(tail(funcs), fn_lbl_map, data_map, ncmod, ra_tgt, nhr, check_p, cons(ir, acc))
        }
    }
}

/// Emit AArch64 export-c trampolines with shared TC save/restore helpers, optionally adding a verified leaf entry.
pub fn xa_obj_a64_emit_tramps_indexed_loop(exps: Val, lib_pfx: Val, tgt_desc: Val, fn_lbl_map: Val, lib_p: Val, idx: Val, lse_p: Val, out_p: Val, acc: Val) -> Val {
    if exps.is_none() {
        let base = xa_obj_flatten_irs_rev(reverse(acc), None);
        if al_truthy(&(out_p)) {
            xa_append_fast(base, xa_be_a64_tramp_shared_helpers())
        } else {
            base
        }
    } else {
        let d = head(exps);
        let flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
        let tir = xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(d, lib_pfx, tgt_desc, flbl, lib_p, lse_p, out_p);
        xa_obj_a64_emit_tramps_indexed_loop(tail(exps), lib_pfx, tgt_desc, fn_lbl_map, lib_p, idx, lse_p, out_p, cons(xa_be_a64_leaf_tramp_td(d, flbl, idx, tir, tgt_desc), acc))
    }
}

/// Emit AArch64 export-c trampolines, optionally replacing the entry with a verified leaf and outlining shared TC helpers.
pub fn xa_obj_a64_emit_tramps_indexed(exps: Val, lib_pfx: Val, tgt_desc: Val, fn_lbl_map: Val, lib_p: Val, idx: Val, lse_p: Val, acc: Val) -> Val {
    xa_obj_a64_emit_tramps_indexed_loop(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, idx, lse_p, pairp(exps), acc)
}

/// Preserve the general entry at call sites without matched AIR and MIR bodies.
pub fn xa_obj_a64_emit_tramps_opts(exps: Val, lib_pfx: Val, tgt_desc: Val, fn_lbl_map: Val, lib_p: Val, acc: Val) -> Val {
    xa_obj_a64_emit_tramps_indexed(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, None, (
        (!tgt_desc.is_none()) &&
        ((xa_tgt_os(tgt_desc) == "darwin") || (xa_tgt_os(tgt_desc) == "ios-sim"))
    ), acc)
}

/// Emit AArch64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
pub fn xa_obj_a64_emit_tramps(exps: Val, lib_pfx: Val, tgt_desc: Val, fn_lbl_map: Val, acc: Val) -> Val {
    xa_obj_a64_emit_tramps_opts(exps, lib_pfx, tgt_desc, fn_lbl_map, true, acc)
}

/// Report whether an AIR function list defines the routine named nm (used to detect the Apple pthread trampoline
/// placeholder that the runtime shaker kept because rt_pal_thread_spawn_tc is reachable).
pub fn xa_obj_a64_has_fn_p(fns: Val, nm: Val) -> Val {
    if fns.is_none() {
        None
    } else if (xa_air_fn_name(head(fns)) == nm) {
        true
    } else {
        xa_obj_a64_has_fn_p(tail(fns), nm)
    }
}

/// Apple and Android objects (pthread-p): replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
/// machine-level trampoline (x28/x27/x26 setup, terminated frame chain, [tc+192] release store, zero TPIDR_EL0 writes).
/// Returns (rt-fns . extra-tramp-ir); objects that never start a thread keep their runtime list and get no extra IR.
pub fn xa_obj_a64_apple_pthread_swap(pthread_p: Val, fns: Val) -> Val {
    if (al_truthy(&(pthread_p)) && al_truthy(&(xa_obj_a64_has_fn_p(fns, "rt_pal_pthread_trampoline")))) {
        cons(xa_air_rt_pal_drop_fallback_tramp(fns, None), xa_air_rt_pal_a64_pthread_tramp_ir())
    } else {
        cons(fns, None)
    }
}

/// x86-64 Android (tc-r15) objects: replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
/// machine-level tc-r15 trampoline (r15/r12/r13 setup, terminated frame, [tc+192] store, zero %gs/arch_prctl).
/// Returns (rt-fns . extra-tramp-ir); other x86-64 objects keep their runtime list unchanged and get no extra IR.
pub fn xa_obj_x64_android_pthread_swap(android_p: Val, fns: Val) -> Val {
    if (al_truthy(&(android_p)) && al_truthy(&(xa_obj_a64_has_fn_p(fns, "rt_pal_pthread_trampoline")))) {
        cons(xa_air_rt_pal_drop_fallback_tramp(fns, None), xa_air_rt_pal_x64_pthread_tramp_ir())
    } else {
        cons(fns, None)
    }
}

/// Add the runtime routines the Darwin C main (xa-be-a64-emit-darwin-main) calls beyond the stock --out-obj roots
/// (rt_sigaction_ign_pipe) to roots for Apple executables; libraries and non-Apple objects keep roots unchanged.
pub fn xa_obj_a64_darwin_main_roots(apple_p: Val, lib_p: Val, roots: Val) -> Val {
    if (al_truthy(&(apple_p)) && (!al_truthy(&(lib_p)))) {
        cons("rt_sigaction_ign_pipe", roots)
    } else {
        roots
    }
}

/// Strip Linux-only rt_clone_thread (containing svc 0 and msr-tpidr) from xa-be-a64-tramp-core-ir on Apple targets.
pub fn xa_obj_a64_strip_clone_loop(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if (head(ir) == vec![sym("lbl"), "rt_clone_thread"]) {
        reverse(
            cons(
                vec![sym("ret")],
                cons(vec![sym("movn"), 0, 0, 0], cons(vec![sym("lbl"), "rt_clone_thread"], acc))
            )
        )
    } else {
        xa_obj_a64_strip_clone_loop(tail(ir), cons(head(ir), acc))
    }
}

/// Return shaken AArch64 object trampolines omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, and sandbox paths.
pub fn xa_obj_a64_rt_tramps_shaken(strip_clone_p: Val, ffi_p: Val, uses_jit_p: Val, gc_rt_p: Val, ref_m: Val, shani_p: Val, crc32c_p: Val, cpu_det_p: Val) -> Val {
    let gc_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        (if al_truthy(&(gc_rt_p)) { gc_rt_p } else { xa_sb_has_p("rt_gc_entry", ref_m) })
    };
    let tguard_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        al_or(xa_sb_has_p("rt_tail_guard", ref_m), || xa_sb_has_p("rt_tail_guard_chk", ref_m))
    };
    let cvec_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_call_clo_vec", ref_m) });
    let clone_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_clone_thread", ref_m) });
    let try_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        al_or(xa_sb_has_p("rt_b_xa_try", ref_m), || xa_sb_has_p("rt_try_catch", ref_m))
    };
    let catch_p = al_or(
        xa_sb_has_p("rt_catch_barrier", ref_m),
        || al_or(xa_sb_has_p("rt_unwind_return", ref_m), || xa_sb_has_p("rt_bad_ret", ref_m))
    );
    let sblj_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        if al_truthy(&(try_p)) {
            try_p
        } else {
            if al_truthy(&(ffi_p)) {
                ffi_p
            } else {
                al_or(xa_sb_has_p("rt_sb_longjmp", ref_m), || xa_sb_has_p("rt_jit_invoke_tramp", ref_m))
            }
        }
    };
    xa_append_fast(
        xa_be_a64_tramp_core_ir_shaken(gc_p, tguard_p, cvec_p, clone_p, strip_clone_p),
        xa_append_fast(
            (if al_truthy(&(try_p)) { xa_be_a64_tramp_try_ir_opts(ffi_p) } else { (if al_truthy(&(catch_p)) { xa_be_a64_tramp_catch_only_ir() } else { None }) }),
            if al_truthy(&(uses_jit_p)) {
                xa_be_a64_tramp_sb_ir_opts_cpu(shani_p, crc32c_p, cpu_det_p)
            } else {
                xa_be_a64_tramp_sb_raw_ir(sblj_p, shani_p, crc32c_p, cpu_det_p)
            }
        )
    )
}

/// Return AArch64 runtime trampolines without Linux `_start`, omitting unused SHA-256, CRC32C, and CPU-detect leaves.
pub fn xa_obj_a64_rt_tramps_opts(strip_clone_p: Val, ffi_p: Val, shani_p: Val, crc32c_p: Val, cpu_det_p: Val) -> Val {
    let core = if al_truthy(&(strip_clone_p)) {
        xa_obj_a64_strip_clone_loop(xa_be_a64_tramp_core_ir(), None)
    } else {
        xa_be_a64_tramp_core_ir()
    };
    xa_append_fast(
        core,
        xa_append_fast(
            xa_be_a64_tramp_try_ir_opts(ffi_p),
            xa_be_a64_tramp_sb_ir_opts_cpu(shani_p, crc32c_p, cpu_det_p)
        )
    )
}

/// Return AArch64 runtime trampolines without Linux _start; strip-clone-p (Apple, Android) replaces rt_clone_thread with
/// a -1 stub (zero svc on Apple, no TPIDR_EL0 write on Android). ffi-p selects the try trampoline that also unwinds
/// c-str FFI buffers when a try catches a trap.
pub fn xa_obj_a64_rt_tramps(strip_clone_p: Val, ffi_p: Val) -> Val {
    xa_obj_a64_rt_tramps_opts(strip_clone_p, ffi_p, true, true, true)
}

/// Convert frozen callback param descriptors `(name ty)` to dotted `(name . ty)` pairs for x86-64 trampolines.
pub fn xa_obj_norm_cb_params_loop(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let pair = (if (!pairp(p)) { cons("a", p) } else { (if (pairp(tail(p)) && tail(tail(p)).is_none()) { cons(head(p), head(tail(p))) } else { p }) });
        xa_obj_norm_cb_params_loop(tail(ps), cons(pair, acc))
    }
}

/// Normalize frozen `xa-ffi-collect-callbacks` descriptors so `xa-be-x64-emit-callback-tramps` receives `(name . ty)` params.
pub fn xa_obj_norm_cbs_for_x64_loop(cbs: Val, acc: Val) -> Val {
    if cbs.is_none() {
        reverse(acc)
    } else {
        let cb = head(cbs);
        xa_obj_norm_cbs_for_x64_loop(tail(cbs), cons(vec![nth(0, cb), nth(1, cb), xa_obj_norm_cb_params_loop(nth(2, cb), None), nth(3, cb)], acc))
    }
}

/// Return t when a standalone (non --lib) object defines export-c or ffi-callback entries needing the main-TC anchor.
pub fn xa_obj_sa_anchor_p(lib_p: Val, exps: Val, cbs: Val) -> Val {
    ((!al_truthy(&(lib_p))) && (pairp(exps) || pairp(cbs)))
}

/// Return ir with the instruction list ins spliced right after the first instruction equal to pat (error if absent).
pub fn xa_obj_ir_insert_after(ir: Val, pat: Val, ins: Val, acc: Val) -> Val {
    if ir.is_none() {
        panic!("{}", "xa-obj-ir-insert-after: anchor instruction not found");
    } else if (head(ir) == pat) {
        xa_rev_prepend(cons(head(ir), acc), xa_append_fast(ins, tail(ir)))
    } else {
        xa_obj_ir_insert_after(tail(ir), pat, ins, cons(head(ir), acc))
    }
}

/// Emit minimal standalone `rt_lib_enter` stub for x86-64 non-`--lib` objects that define export-c or callback entries.
/// Delegates tc-r15/Win64 and SysV stubs to `xa_be_x64.aln` helpers.
pub fn xa_obj_x64_standalone_cb_enter_ir(tc_r15_p: Val) -> Val {
    if al_truthy(&(tc_r15_p)) {
        xa_be_x64_standalone_cb_enter_tcr15_ir()
    } else {
        xa_be_x64_standalone_cb_enter_sysv_ir()
    }
}

/// Zero-initialized 8-byte-aligned standalone main-TC anchor and live-thread list slots (x86-64 IR data forms).
pub fn xa_obj_x64_sa_anchor_data() -> Val {
    vec![
        vec![50],
        vec![0, "rt_sa_main_tc"],
        vec![46, 0],
        vec![0, "rt_sa_main_sp_hi"],
        vec![46, 0],
        vec![0, "rt_sa_thr_lock"],
        vec![46, 0],
        vec![0, "rt_sa_thr_head"],
        vec![46, 0]
    ]
}

/// Zero-initialized 8-byte-aligned standalone main-TC anchor slots (AArch64 data forms).
pub fn xa_obj_a64_sa_anchor_data() -> Val {
    vec![
        vec![sym("align8")],
        vec![sym("lbl"), "rt_sa_main_tc"],
        vec![sym("u64"), 0],
        vec![sym("lbl"), "rt_sa_main_sp_hi"],
        vec![sym("u64"), 0]
    ]
}

/// Register the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and the C main frame rsp right after rt_init_main_tc.
pub fn xa_obj_x64_sa_anchor_main(main_ir: Val, tc_r15_p: Val) -> Val {
    xa_obj_ir_insert_after(main_ir, vec![9, "rt_init_main_tc"], xa_be_x64_sa_anchor_ins(tc_r15_p), None)
}

/// Register the main TC (x28) and the C main frame sp as the standalone anchor right after rt_init_main_tc (AArch64).
pub fn xa_obj_a64_sa_anchor_main(main_ir: Val) -> Val {
    xa_obj_ir_insert_after(main_ir, vec![sym("bl"), "rt_init_main_tc"], vec![
        vec![sym("adr-str-x"), 28, 16, "rt_sa_main_tc"],
        vec![sym("add-i"), 17, 31, 0],
        vec![sym("adr-str-x"), 17, 16, "rt_sa_main_sp_hi"]
    ], None)
}

/// Collect distinct `rt_*` symbol references from an x86-64 IR list (call/jmp/jcc/rip-rel operands).
// local
fn xa_obj_x64_ir_rt_refs(insts: Val, seen: Val, acc: Val) -> Val {
    if insts.is_none() {
        cons(seen, acc)
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let lbl = (if ((op == 7) || (op == 9) || (op == 17)) { nth(1, ins) } else { (if ((op == 5) || (op == 15) || (op == 16)) { nth(2, ins) } else { None }) });
        if (stringp(lbl) && al_truthy(&(string_eq_at(lbl, 0, "rt_"))) && seen.get(lbl).is_none()) {
            xa_obj_x64_ir_rt_refs(tail(insts), map_put(seen, lbl, true), cons(lbl, acc))
        } else {
            xa_obj_x64_ir_rt_refs(tail(insts), seen, acc)
        }
    }
}

/// Collect distinct `rt_*` symbol references across a list of x86-64 IR lists.
// local
fn xa_obj_x64_irs_rt_refs(irs: Val, seen: Val, acc: Val) -> Val {
    if irs.is_none() {
        acc
    } else {
        let r = xa_obj_x64_ir_rt_refs(head(irs), seen, acc);
        xa_obj_x64_irs_rt_refs(tail(irs), head(r), tail(r))
    }
}

/// Collect distinct `rt_*` symbol references from an AArch64 IR instruction list (inspecting every string operand).
// local
fn xa_obj_a64_form_rt_refs(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(seen, acc)
    } else {
        let a = head(xs);
        if (stringp(a) && al_truthy(&(string_eq_at(a, 0, "rt_"))) && seen.get(a).is_none()) {
            xa_obj_a64_form_rt_refs(tail(xs), map_put(seen, a, true), cons(a, acc))
        } else {
            xa_obj_a64_form_rt_refs(tail(xs), seen, acc)
        }
    }
}

/// Scan one AArch64 IR list for `rt_*` symbol references, skipping `(lbl ...)` definitions.
// local
fn xa_obj_a64_ir_rt_refs(forms: Val, seen: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(seen, acc)
    } else {
        let f = head(forms);
        if (pairp(f) && (!(al_eq(head(f), sym("lbl"))))) {
            let r = xa_obj_a64_form_rt_refs(tail(f), seen, acc);
            xa_obj_a64_ir_rt_refs(tail(forms), head(r), tail(r))
        } else {
            xa_obj_a64_ir_rt_refs(tail(forms), seen, acc)
        }
    }
}

/// Collect distinct `rt_*` symbol references across a list of AArch64 IR lists.
// local
fn xa_obj_a64_irs_rt_refs(irs: Val, seen: Val, acc: Val) -> Val {
    if irs.is_none() {
        acc
    } else {
        let r = xa_obj_a64_ir_rt_refs(head(irs), seen, acc);
        xa_obj_a64_irs_rt_refs(tail(irs), head(r), tail(r))
    }
}

/// Collect external runtime references from user and runtime modules for conditional x86-64 leaf emission.
// local
fn xa_obj_x64_rt_refs(lmod: Val, rt_mod: Val) -> Val {
    xa_air_rt_shake_scan_mod_fns(
        xa_air_mod_funcs(rt_mod),
        xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), None)
    )
}

/// Accumulate `(all-val-p . ffi-flt-p)` flags from one FFI type descriptor `ty`.
// local
fn xa_obj_ffi_ty_step(ty: Val, st: Val) -> Val {
    let s = (if stringp(ty) { ty } else { ty.to_string() });
    if ((s == "val") || (s == "any")) {
        cons(true, true)
    } else if ((s == "f64") || (s == "f32")) {
        cons(head(st), true)
    } else {
        st
    }
}

/// Scan an FFI param list `((name . ty) ...)` or `((name ty) ...)` for raw `val` or float types.
// local
fn xa_obj_ffi_params_flags(ps: Val, st: Val) -> Val {
    if ps.is_none() {
        st
    } else {
        let p = head(ps);
        let ty = (if (!pairp(p)) { p } else { (if (pairp(tail(p)) && tail(tail(p)).is_none()) { head(tail(p)) } else { tail(p) }) });
        xa_obj_ffi_params_flags(tail(ps), xa_obj_ffi_ty_step(ty, st))
    }
}

/// Scan `export-c`, `extern-c`, and `ffi-callback` boundaries for raw `val` or float inputs entering Alien code.
// local
fn xa_obj_ffi_exps_flags(exps: Val, st: Val) -> Val {
    if exps.is_none() {
        st
    } else {
        xa_obj_ffi_exps_flags(tail(exps), xa_obj_ffi_params_flags(xa_ffi_exp_params(head(exps)), st))
    }
}

/// Scan `extern-c` return types for raw `val` or float values produced by foreign C functions.
// local
fn xa_obj_ffi_exts_flags(exts: Val, st: Val) -> Val {
    if exts.is_none() {
        st
    } else {
        xa_obj_ffi_exts_flags(tail(exts), xa_obj_ffi_ty_step(xa_ffi_ext_ret(head(exts)), st))
    }
}

/// Scan `ffi-callback` parameter lists for raw `val` or float values passed in by foreign C callers.
// local
fn xa_obj_ffi_cbs_flags(cbs: Val, st: Val) -> Val {
    if cbs.is_none() {
        st
    } else {
        xa_obj_ffi_cbs_flags(tail(cbs), xa_obj_ffi_params_flags(nth(2, head(cbs)), st))
    }
}

/// Return `(all-val-p . ffi-flt-p)` across all FFI entry boundaries (`exps`, `exts`, `cbs`).
// local
fn xa_obj_ffi_ty_flags(exps: Val, exts: Val, cbs: Val) -> Val {
    xa_obj_ffi_cbs_flags(cbs, xa_obj_ffi_exts_flags(exts, xa_obj_ffi_exps_flags(exps, cons(None, None))))
}

/// Insert every string operand of list `xs` into reference map `m`.
// local
fn xa_obj_add_str_ops(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let a = head(xs);
        xa_obj_add_str_ops(tail(xs), (if stringp(a) { xa_sb_put(a, true, m) } else { m }))
    }
}

/// Collect all string label references from normalized x86-64 IR `insts` (skipping label definitions and raw byte/data payloads).
// local
fn xa_obj_x64_collect_ref_lbls(insts: Val, m: Val) -> Val {
    if insts.is_none() {
        m
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if (al_eq(op, 0) ||
            al_eq(op, sym("label")) ||
            al_eq(op, 46) ||
            al_eq(op, 48) ||
            al_eq(op, 49) ||
            al_eq(op, 50) ||
            al_eq(op, 51)) {
            xa_obj_x64_collect_ref_lbls(tail(insts), m)
        } else if pairp(ins) {
            xa_obj_x64_collect_ref_lbls(tail(insts), xa_obj_add_str_ops(tail(ins), m))
        } else {
            xa_obj_x64_collect_ref_lbls(tail(insts), m)
        }
    }
}

/// Collect all string label references across a list of x86-64 IR lists.
// local
fn xa_obj_x64_irs_collect_ref_lbls(irs: Val, m: Val) -> Val {
    if irs.is_none() {
        m
    } else {
        xa_obj_x64_irs_collect_ref_lbls(tail(irs), xa_obj_x64_collect_ref_lbls(head(irs), m))
    }
}

/// Collect all string label references from AArch64 IR or data forms (skipping `lbl`/`bytes`/`u64`/`zeros`/`align*`).
// local
fn xa_obj_a64_collect_ref_lbls(forms: Val, m: Val) -> Val {
    if forms.is_none() {
        m
    } else {
        let f = head(forms);
        let op = (if pairp(f) { head(f) } else { None });
        if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("bytes")) ||
            al_eq(op, sym("u64")) ||
            al_eq(op, sym("zeros")) ||
            al_eq(op, sym("align8")) ||
            al_eq(op, sym("align16"))) {
            xa_obj_a64_collect_ref_lbls(tail(forms), m)
        } else if pairp(f) {
            xa_obj_a64_collect_ref_lbls(tail(forms), xa_obj_add_str_ops(tail(f), m))
        } else {
            xa_obj_a64_collect_ref_lbls(tail(forms), m)
        }
    }
}

/// Collect all string label references across a list of AArch64 IR lists.
// local
fn xa_obj_a64_irs_collect_ref_lbls(irs: Val, m: Val) -> Val {
    if irs.is_none() {
        m
    } else {
        xa_obj_a64_irs_collect_ref_lbls(tail(irs), xa_obj_a64_collect_ref_lbls(head(irs), m))
    }
}

/// Shake normalized x86-64 PAL `.data` directives down to blocks whose label is referenced in `live-lbls`.
// local
fn xa_obj_x64_shake_pal_data(xs: Val, live_lbls: Val, keep: Val, pend_align: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let it = head(xs);
        let op = (if pairp(it) { head(it) } else { -1 });
        if (al_eq(op, 50) || al_eq(op, 51)) {
            xa_obj_x64_shake_pal_data(tail(xs), live_lbls, keep, it, acc)
        } else if (al_eq(op, 0) || al_eq(op, sym("label"))) {
            if al_truthy(&(xa_sb_has_p(nth(1, it), live_lbls))) {
                let a1 = (if pend_align.is_none() { acc } else { cons(pend_align, acc) });
                xa_obj_x64_shake_pal_data(tail(xs), live_lbls, true, None, cons(it, a1))
            } else {
                xa_obj_x64_shake_pal_data(tail(xs), live_lbls, None, None, acc)
            }
        } else if al_truthy(&(keep)) {
            xa_obj_x64_shake_pal_data(tail(xs), live_lbls, true, pend_align, cons(it, acc))
        } else {
            xa_obj_x64_shake_pal_data(tail(xs), live_lbls, None, pend_align, acc)
        }
    }
}

/// True when an AArch64 runtime `.data` label is pinned or referenced in `live-lbls`.
// local
fn xa_obj_a64_rt_data_keep_p(nm: Val, live_lbls: Val) -> Val {
    al_or(
        xa_sb_has_p(nm, live_lbls),
        || al_or(
            string_eq_at(nm, 0, "rt_clo_"),
            || al_or(
                string_eq_at(nm, 0, "rt_jsym_"),
                || ((nm == "rt_jit_symtab") || (nm == "rt_jit_symtab_end"))
            )
        )
    )
}

/// Shake AArch64 runtime `.data` + PAL `.data` forms by `live-lbls`, preserving GC root and core scalar spans.
// local
fn xa_obj_a64_shake_rt_data_loop(xs: Val, live_lbls: Val, pin: Val, keep: Val, pend_align: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let it = head(xs);
        let op = (if pairp(it) { head(it) } else { None });
        if (al_eq(op, sym("align8")) || al_eq(op, sym("align16"))) {
            xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, keep, it, acc)
        } else if al_eq(op, sym("lbl")) {
            let nm = nth(1, it);
            let acc_a = (if pend_align.is_none() { acc } else { cons(pend_align, acc) });
            if al_eq(pin, sym("roots")) {
                if (nm == "rt_static_roots_end") {
                    xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, None, true, None, cons(it, acc_a))
                } else {
                    xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), true, None, cons(it, acc_a))
                }
            } else if al_eq(pin, sym("semi")) {
                if (nm == "rt_semi_size") {
                    xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, None, true, None, cons(it, acc_a))
                } else {
                    xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), true, None, cons(it, acc_a))
                }
            } else if ((nm == "a64_static_roots_start") || (nm == "rt_static_roots_start")) {
                xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), true, None, cons(it, acc_a))
            } else if (nm == "rt_cli_argc") {
                xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), true, None, cons(it, acc_a))
            } else if al_truthy(&(xa_obj_a64_rt_data_keep_p(nm, live_lbls))) {
                xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, None, true, None, cons(it, acc_a))
            } else {
                xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, acc)
            }
        } else if al_truthy(&(keep)) {
            xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, true, pend_align, cons(it, acc))
        } else {
            xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, None, pend_align, acc)
        }
    }
}

/// Emit 1-instruction x86-64 jump stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
// local
fn xa_obj_x64_compact_stubs_live(alts: Val, rt_fns: Val, ref_m: Val, seen: Val, acc: Val) -> Val {
    if alts.is_none() {
        reverse(acc)
    } else {
        let edge = head(alts);
        let orig = head(edge);
        let alt = tail(edge);
        let emit_p = if (!(al_truthy(&(xa_sb_has_p(orig, seen))))) {
            if al_truthy(&(xa_sb_has_p(orig, ref_m))) {
                if al_truthy(&(xa_obj_a64_has_fn_p(rt_fns, alt))) {
                    (!(al_truthy(&(xa_obj_a64_has_fn_p(rt_fns, orig)))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let next = (if al_truthy(&(emit_p)) { xa_asm(acc, label(orig), jmp(alt)) } else { acc });
        let seen1 = (if al_truthy(&(emit_p)) { xa_sb_put(orig, true, seen) } else { seen });
        xa_obj_x64_compact_stubs_live(tail(alts), rt_fns, ref_m, seen1, next)
    }
}

/// Emit 1-instruction AArch64 branch stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
// local
fn xa_obj_a64_compact_stubs_live(alts: Val, rt_fns: Val, ref_m: Val, seen: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        let edge = head(alts);
        let orig = head(edge);
        let alt = tail(edge);
        let emit_p = if (!(al_truthy(&(xa_sb_has_p(orig, seen))))) {
            if al_truthy(&(xa_sb_has_p(orig, ref_m))) {
                if al_truthy(&(xa_obj_a64_has_fn_p(rt_fns, alt))) {
                    (!(al_truthy(&(xa_obj_a64_has_fn_p(rt_fns, orig)))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let next = if al_truthy(&(emit_p)) {
            cons(vec![sym("lbl"), orig], cons(vec![sym("b"), alt], acc))
        } else {
            acc
        };
        let seen1 = (if al_truthy(&(emit_p)) { xa_sb_put(orig, true, seen) } else { seen });
        xa_obj_a64_compact_stubs_live(tail(alts), rt_fns, ref_m, seen1, next)
    }
}

/// True when any `(impl ...)` arm in `arms` names `"static"` (differs between static ELF and Linux .o).
// local
fn xa_obj_x64_impl_static_arm_p(arms: Val) -> Val {
    if arms.is_none() {
        None
    } else if (pairp(head(arms)) &&
        symbolp(head(head(arms))) &&
        (string_downcase(head(head(arms)).to_string()) == "static")) {
        true
    } else {
        xa_obj_x64_impl_static_arm_p(tail(arms))
    }
}

/// True when raw routine S-expression stack `stk` contains any `(impl ... (static ...))` arm.
// local
fn xa_obj_x64_has_static_impl_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xa_obj_x64_has_static_impl_p(rem)
        } else if (symbolp(head(x)) &&
            (string_downcase(head(x).to_string()) == "impl") &&
            al_truthy(&(xa_obj_x64_impl_static_arm_p(tail(x))))) {
            true
        } else {
            xa_obj_x64_has_static_impl_p(cons(head(x), cons(tail(x), rem)))
        }
    }
}

/// Partition shaken raw routines into template-linkable start offsets (no `(static ...)` impl arm) and live forms.
// local
fn xa_obj_x64_split_tmpl_rforms(rforms: Val, tmpl: Val, cmod: Val, kept_m: Val, tmpl_rev: Val, live_rev: Val) -> Val {
    if rforms.is_none() {
        vec![kept_m, reverse(tmpl_rev), reverse(live_rev)]
    } else {
        let f = head(rforms);
        let nm = xa_air_rt_routine_name(f);
        let km1 = xa_sb_put(nm, true, kept_m);
        let st = if al_truthy(&(xa_obj_x64_has_static_impl_p(vec![f]))) {
            None
        } else {
            xa_air_m4b_tmpl_find(tmpl, nm, cmod)
        };
        if (!st.is_none()) {
            xa_obj_x64_split_tmpl_rforms(tail(rforms), tmpl, cmod, km1, cons(st, tmpl_rev), live_rev)
        } else {
            xa_obj_x64_split_tmpl_rforms(tail(rforms), tmpl, cmod, km1, tmpl_rev, cons(f, live_rev))
        }
    }
}

/// Collect all label strings referenced by deferred rel32 entries in a template code accumulator `cacc`.
// local
fn xa_obj_x64_cacc_ref_lbls(cacc: Val, m: Val) -> Val {
    if cacc.is_none() {
        m
    } else {
        let el = head(cacc);
        xa_obj_x64_cacc_ref_lbls(tail(cacc), (if pairp(el) { map_put(m, head(el), true) } else { m }))
    }
}

/// Scan forward template code accumulator `cacc` for undefined external symbol references not in `def-m`.
// local
fn xa_obj_x64_cacc_collect_exts(cacc: Val, def_m: Val, seen: Val, acc: Val) -> Val {
    if cacc.is_none() {
        reverse(acc)
    } else {
        let el = head(cacc);
        if (pairp(el) &&
            stringp(head(el)) &&
            def_m.get(head(el)).is_none() &&
            seen.get(head(el)).is_none()) {
            xa_obj_x64_cacc_collect_exts(tail(cacc), def_m, map_put(seen, head(el), true), cons(head(el), acc))
        } else {
            xa_obj_x64_cacc_collect_exts(tail(cacc), def_m, seen, acc)
        }
    }
}

/// Check template-defined labels `sdefs` (`(lbl . off)`) against exported symbol watch set `watch`.
// local
fn xa_obj_x64_sdefs_check_dup(sdefs: Val, watch: Val, seen: Val) -> Val {
    if sdefs.is_none() {
        seen
    } else {
        let lbl = head(head(sdefs));
        if watch.contains_key(lbl) {
            if seen.contains_key(lbl) {
                panic!("{}", concat("FFI error: exported symbol ", concat(lbl.to_string(), " collides with an internal symbol")));
            } else {
                xa_obj_x64_sdefs_check_dup(tail(sdefs), watch, map_put(seen, lbl, true))
            }
        } else {
            xa_obj_x64_sdefs_check_dup(tail(sdefs), watch, seen)
        }
    }
}

/// Insert all labels defined in template `sdefs` (`(lbl . off)`) into defined-label map `m`.
// local
fn xa_obj_x64_sdefs_add_defs(sdefs: Val, m: Val) -> Val {
    if sdefs.is_none() {
        m
    } else {
        xa_obj_x64_sdefs_add_defs(tail(sdefs), map_put(m, head(head(sdefs)), true))
    }
}

/// Emit compact forwarding stubs using O(1) kept-name membership map `kept-m`.
// local
fn xa_obj_x64_compact_stubs_live_m(alts: Val, kept_m: Val, ref_m: Val, seen: Val, acc: Val) -> Val {
    if alts.is_none() {
        reverse(acc)
    } else {
        let edge = head(alts);
        let orig = head(edge);
        let alt = tail(edge);
        let emit_p = if (!(al_truthy(&(xa_sb_has_p(orig, seen))))) {
            if al_truthy(&(xa_sb_has_p(orig, ref_m))) {
                if al_truthy(&(xa_sb_has_p(alt, kept_m))) {
                    (!(al_truthy(&(xa_sb_has_p(orig, kept_m)))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let next = (if al_truthy(&(emit_p)) { cons(vec![7, alt], cons(vec![0, orig], acc)) } else { acc });
        let seen1 = (if al_truthy(&(emit_p)) { xa_sb_put(orig, true, seen) } else { seen });
        xa_obj_x64_compact_stubs_live_m(tail(alts), kept_m, ref_m, seen1, next)
    }
}

/// Shift forward-ordered template definitions `sdefs` by `base`, checking duplicates in `text-m`.
// local
fn xa_obj_x64_shift_sdefs(sdefs: Val, base: Val, text_m: Val, ord_rev: Val) -> Val {
    if sdefs.is_none() {
        cons(text_m, reverse(ord_rev))
    } else {
        let p = head(sdefs);
        let lbl = head(p);
        let off = al_wrap((base + tail(p)));
        if text_m.contains_key(lbl) {
            panic!("{}", concat("xa-emit-x64-obj-bundle: duplicate label definition: ", lbl.to_string()));
        } else {
            xa_obj_x64_shift_sdefs(tail(sdefs), base, map_put(text_m, lbl, off), cons(cons(lbl, off), ord_rev))
        }
    }
}

/// Append forward-ordered template chunks `cacc` at `base`, patching intra-.text rel32s and recording cross-section relocs.
// local
fn xa_obj_x64_emit_tmpl_cacc(cacc: Val, base: Val, text_m: Val, data_m: Val, bss_m: Val, ext_m: Val, bytes_acc: Val, rels_rev: Val) -> Val {
    if cacc.is_none() {
        cons(bytes_acc, reverse(rels_rev))
    } else {
        let el = head(cacc);
        if pairp(el) {
            let lbl = head(el);
            let abs_next = al_wrap((base + tail(el)));
            let patch_off = al_wrap((abs_next - 4));
            if text_m.contains_key(lbl) {
                xa_obj_x64_emit_tmpl_cacc(tail(cacc), base, text_m, data_m, bss_m, ext_m, cons(xa_pk_u32(al_wrap((text_m.get(lbl) - abs_next))), bytes_acc), rels_rev)
            } else {
                let skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m);
                let rk = (if al_eq(skind, sym("ext")) { sym("x64-plt32") } else { sym("x64-pc32") });
                xa_obj_x64_emit_tmpl_cacc(tail(cacc), base, text_m, data_m, bss_m, ext_m, cons(xa_pk_u32(0), bytes_acc), cons(vec![patch_off, rk, skind, lbl, 0, abs_next], rels_rev))
            }
        } else {
            xa_obj_x64_emit_tmpl_cacc(tail(cacc), base, text_m, data_m, bss_m, ext_m, cons(el, bytes_acc), rels_rev)
        }
    }
}

/// Assemble a Linux x86-64 ELF64 ObjBundle splicing preassembled runtime template chunks at the end of `.text`.
// local
fn xa_obj_x64_emit_bundle_with_tmpl(code_insts: Val, data_insts: Val, bss_size: Val, global_defs: Val, ext_syms: Val, opts: Val, rt_pos: Val, rt_sdefs: Val, rt_cacc: Val) -> Val {
    let ncode = nth(2, xa_relax_code_chunk(xa_norm_insts(code_insts), 0, 0, None));
    let ndata = xa_norm_insts(data_insts);
    let cp1 = xa_obj_x64_pass1(ncode, 0, HashMap::new(), None);
    let text_sz0 = nth(0, cp1);
    let rt_pad = xa_align32_pad(text_sz0);
    let rt_base = al_wrap((text_sz0 + rt_pad));
    let text_sz = al_wrap((rt_base + rt_pos));
    let shifted = xa_obj_x64_shift_sdefs(reverse(rt_sdefs), rt_base, nth(1, cp1), None);
    let text_m = head(shifted);
    let text_ord = xa_append_fast(nth(2, cp1), tail(shifted));
    let dp1 = xa_obj_x64_pass1(ndata, 0, HashMap::new(), None);
    let data_sz = nth(0, dp1);
    let data_m = nth(1, dp1);
    let data_ord = nth(2, dp1);
    let bss_pairs0 = xa_obj_x64_opt_get(opts, sym("bss-labels"), None);
    let bss_pairs = if (assoc("xa_bss_base", bss_pairs0)).is_none() {
        cons(cons("xa_bss_base", 0), bss_pairs0)
    } else {
        bss_pairs0
    };
    let bss_r = xa_obj_x64_index_bss(bss_pairs, HashMap::new(), None);
    let rt_bss_labels = xa_obj_x64_opt_get(opts, sym("rt-bss-labels"), None);
    let bss_m = xa_rt_bss_bind_labels(rt_bss_labels, 0, head(bss_r));
    let bss_syms = xa_append_fast(
        tail(bss_r),
        xa_obj_x64_mk_sec_syms(rt_bss_labels, sym("bss"), bss_size, sym("obj"), None)
    );
    let ext_m = xa_obj_x64_str_set(ext_syms, HashMap::new());
    let text_syms = xa_obj_x64_mk_sec_syms(text_ord, sym("text"), text_sz, sym("func"), None);
    let data_syms = xa_obj_x64_mk_sec_syms(data_ord, sym("data"), data_sz, sym("obj"), None);
    let local_defs = append(text_syms, append(data_syms, bss_syms));
    let sym_m = xa_obj_x64_sym_map(local_defs, HashMap::new());
    let gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, None);
    let cp2 = xa_obj_x64_pass2_code(ncode, 0, text_m, data_m, bss_m, ext_m, None, None);
    let tp2 = xa_obj_x64_emit_tmpl_cacc(reverse(rt_cacc), rt_base, text_m, data_m, bss_m, ext_m, xa_push_nops(rt_pad, head(cp2)), None);
    let text_bytes = xa_obj_chunks_str(head(tp2));
    let _tchk = if (text_bytes.len() == text_sz) {
        true
    } else {
        panic!("{}", concat("xa-obj-x64-emit-bundle-with-tmpl: text size mismatch: ", concat(text_bytes.len().to_string(), concat(" vs ", text_sz.to_string()))))
    };
    let dp2 = xa_obj_x64_pass2_data(ndata, 0, text_m, data_m, bss_m, ext_m, None, None);
    let data_bytes = xa_obj_chunks_str(head(dp2));
    let _dchk = if (data_bytes.len() == data_sz) {
        true
    } else {
        panic!("{}", concat("xa-obj-x64-emit-bundle-with-tmpl: data size mismatch: ", concat(data_bytes.len().to_string(), concat(" vs ", data_sz.to_string()))))
    };
    let tmap = xa_obj_map_num_trelocs(
        xa_append_fast(tail(cp2), tail(tp2)),
        text_m,
        data_m,
        HashMap::new(),
        None,
        None
    );
    let dmap = xa_obj_map_num_drelocs(tail(dp2), text_m, data_m, nth(2, tmap), nth(1, tmap), None);
    let local_defs_all = xa_append_fast(local_defs, reverse(nth(1, dmap)));
    let lib_p = xa_obj_x64_opt_get(opts, sym("lib-p"), None);
    let lib_pfx = xa_obj_x64_opt_get(opts, sym("lib-pfx"), "");
    vec![
        "x86-64",
        "linux",
        "elf64",
        lib_p,
        lib_pfx,
        0,
        0,
        text_bytes,
        data_bytes,
        bss_size,
        nth(0, tmap),
        nth(0, dmap),
        local_defs_all,
        gdefs_resolved,
        ext_syms
    ]
}

/// Hybrid template + live runtime compiler for Linux x86-64 `.o` builds: links all non-`(static ...)` routines
/// directly from preassembled templates and lowers/compiles only the few target-divergent routines live.
// local
fn xa_obj_x64_compile_rt_hybrid(tgt_desc: Val, u_refs0: Val, extra_roots: Val, link_mode: Val, bclo_refs0: Val, bclo_tbl: Val, cmod0: Val, cmod2: Val, ra_tgt: Val) -> Val {
    let raw = xa_air_rt_shaken_raw_from_refs_opts(tgt_desc, u_refs0, extra_roots, link_mode, None);
    let rt_mod_data = nth(0, raw);
    let kept_rforms = nth(1, raw);
    let sigs = nth(2, raw);
    let rt_lbl_map = nth(3, raw);
    let tmpl = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts());
    let sp = xa_obj_x64_split_tmpl_rforms(kept_rforms, tmpl, cmod2, HashMap::new(), None, None);
    let kept_m = nth(0, sp);
    let tmpl_starts = nth(1, sp);
    let live_rforms = nth(2, sp);
    let tres = xa_comp_rt_tmpl_chunk_loop(
        tmpl_starts,
        xa_cmod_xcmid(cmod2),
        cmod2,
        0,
        None,
        None,
        true,
        None,
        tmpl
    );
    let cmod2b = nth(0, tres);
    let tsst = nth(1, tres);
    let rt_pos = nth(0, tsst);
    let rt_cacc = nth(2, tsst);
    let rt_sdefs = nth(2, tres);
    let rt_bclo_lists = nth(3, tres);
    let live_fns = if live_rforms.is_none() {
        None
    } else {
        xa_air_rt_lower_routines(live_rforms, tgt_desc, sigs)
    };
    let rt_dm = if live_fns.is_none() {
        HashMap::new()
    } else {
        xa_air_build_data_map_loop(rt_mod_data, HashMap::new())
    };
    let rr = if live_fns.is_none() {
        cons(cmod2b, None)
    } else {
        xa_obj_x64_compile_rt_td(live_fns, rt_lbl_map, rt_dm, cmod2b, ra_tgt, tgt_desc)
    };
    let live_bclos = if live_fns.is_none() {
        None
    } else {
        xa_air_rt_collect_bclo_refs(xa_air_mk_mod("xa_rt_live", None, live_fns, None), None)
    };
    let tmpl_bclos = xa_air_rt_bclo_refs_from_fn_lists(rt_bclo_lists, rt_mod_data, cmod0, bclo_tbl);
    let bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_m4b_merge_bclos(tmpl_bclos, live_bclos));
    vec![head(rr), tail(rr), bclo_refs1, kept_m, rt_pos, rt_sdefs, rt_cacc, live_fns]
}

/// Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
// local
fn xa_obj_add_bclo_flbls(bclo_refs: Val, bclo_tbl: Val, m: Val) -> Val {
    if bclo_refs.is_none() {
        m
    } else {
        let ent = xa_sb_get_val(head(bclo_refs), bclo_tbl);
        xa_obj_add_bclo_flbls(tail(bclo_refs), bclo_tbl, (if pairp(ent) { xa_sb_put(head(ent), true, m) } else { m }))
    }
}

/// Build shaken x86-64 object trampolines (omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, sandbox, HW leaves).
// local
fn xa_obj_x64_tramps_shaken(tc_r15_p: Val, android_p: Val, win64_p: Val, ffi_p: Val, uses_jit_p: Val, gc_rt_p: Val, bmi2_p: Val, ref_m: Val, pswap_ir: Val) -> Val {
    let gc_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        (if al_truthy(&(gc_rt_p)) { gc_rt_p } else { xa_sb_has_p("rt_gc_entry", ref_m) })
    };
    let tguard_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        al_or(xa_sb_has_p("rt_tail_guard", ref_m), || xa_sb_has_p("rt_tail_guard_chk", ref_m))
    };
    let cvec_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_call_clo_vec", ref_m) });
    let try_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        al_or(xa_sb_has_p("rt_b_xa_try", ref_m), || xa_sb_has_p("rt_try_catch", ref_m))
    };
    let catch_p = al_or(
        xa_sb_has_p("rt_catch_barrier", ref_m),
        || al_or(xa_sb_has_p("rt_unwind_return", ref_m), || xa_sb_has_p("rt_bad_ret", ref_m))
    );
    let clone_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_clone_thread", ref_m) });
    let sblj_p = if al_truthy(&(uses_jit_p)) {
        uses_jit_p
    } else {
        if al_truthy(&(try_p)) {
            try_p
        } else {
            if al_truthy(&(ffi_p)) {
                ffi_p
            } else {
                al_or(xa_sb_has_p("rt_sb_longjmp", ref_m), || xa_sb_has_p("rt_jit_invoke_tramp", ref_m))
            }
        }
    };
    let wr_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_x64_wr_slow", ref_m) });
    let t0 = xa_air_m4b_tramp_clo_ir_shaken(None, tc_r15_p, gc_p, tguard_p, cvec_p, wr_p);
    let t1 = (if al_truthy(&(try_p)) { xa_air_m4b_tramp_try_unwind_ir_td(t0, tc_r15_p, ffi_p) } else { (if al_truthy(&(catch_p)) { xa_air_m4b_tramp_catch_only_ir_td(t0, tc_r15_p) } else { t0 }) });
    let t2 = xa_air_m4b_tramp_par_sb_ir_shaken(t1, tc_r15_p, android_p, clone_p, sblj_p, uses_jit_p);
    let t2b = if (al_truthy(&(uses_jit_p)) || al_truthy(&(xa_sb_has_p("rt_crc32c_hw", ref_m)))) {
        xa_rt_crc32c_hw_onto(t2)
    } else {
        t2
    };
    let t2c0 = if (al_truthy(&(uses_jit_p)) ||
            al_truthy(&(xa_sb_has_p("rt_x64_detect_avx2_fma", ref_m))) ||
            al_truthy(&(xa_sb_has_p("rt_x64_detect_avx512vl_dq", ref_m)))) {
        xa_rt_x64_detect_avx2_onto(t2b)
    } else {
        t2b
    };
    let t2c = if (al_truthy(&(uses_jit_p)) ||
            al_truthy(&(xa_sb_has_p("rt_x64_detect_sse41", ref_m))) ||
            al_truthy(&(xa_sb_has_p("rt_x64_detect_sha_ni", ref_m)))) {
        xa_rt_x64_detect_sse41_onto(t2c0)
    } else {
        t2c0
    };
    let t3 = if (al_truthy(&(uses_jit_p)) ||
            al_truthy(&(xa_sb_has_p("rt_sha256_blocks_shani", ref_m))) ||
            al_truthy(&(xa_sb_has_p("rt_sha1_blocks_shani", ref_m)))) {
        xa_air_m4b_tramp_shani_only_ir(t2c)
    } else {
        t2c
    };
    let tb0 = xa_append_fast(reverse(t3), pswap_ir);
    let aead_p = if (!al_truthy(&(win64_p))) {
        if al_truthy(&(uses_jit_p)) {
            uses_jit_p
        } else {
            al_or(
                xa_sb_has_p("rt_aead_hw_probe", ref_m),
                || al_or(
                    xa_sb_has_p("rt_sha512_hw_probe", ref_m),
                    || al_or(
                        xa_sb_has_p("rt_pqc_hw_probe", ref_m),
                        || al_or(
                            xa_sb_has_p("rt_aead_aes128_ecb_hw", ref_m),
                            || al_or(
                                xa_sb_has_p("rt_aead_aes_ecb_hw", ref_m),
                                || al_or(
                                    xa_sb_has_p("rt_aead_aes128_cbcmac_hw", ref_m),
                                    || al_or(
                                        xa_sb_has_p("rt_aead_aes128_ctr_hw", ref_m),
                                        || al_or(
                                            xa_sb_has_p("rt_aead_aes128_gcm_hw", ref_m),
                                            || al_or(
                                                xa_sb_has_p("rt_aead_aes256_gcm_hw", ref_m),
                                                || al_or(
                                                    xa_sb_has_p("rt_aead_chacha20_avx2", ref_m),
                                                    || al_or(
                                                        xa_sb_has_p("rt_aead_aes256_gcm_siv_hw", ref_m),
                                                        || xa_sb_has_p("rt_argon2_fill_block_avx2", ref_m)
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
    } else {
        None
    };
    let tb1 = (if al_truthy(&(aead_p)) { xa_append_fast(tb0, xa_rt_aead_x64_ir()) } else { tb0 });
    let tb2 = if ((!al_truthy(&(win64_p))) &&
            (al_truthy(&(uses_jit_p)) || al_truthy(&(xa_sb_has_p("rt_ecc_hw_probe", ref_m))))) {
        xa_append_fast(tb1, xa_rt_ecc_x64_ir())
    } else {
        tb1
    };
    let tb3 = if ((!al_truthy(&(win64_p))) &&
            (al_truthy(&(uses_jit_p)) || al_truthy(&(xa_sb_has_p("rt_modexp_hw_probe", ref_m))))) {
        xa_append_fast(tb2, xa_rt_modexp_x64_ir())
    } else {
        tb2
    };
    if ((!al_truthy(&(win64_p))) && al_truthy(&(bmi2_p))) {
        xa_append_fast(tb3, xa_rt_ffi_bmi2_x64_ir())
    } else {
        tb3
    }
}

/// Emit ELF64 object bytes from `bundle`, enriching with DWARF 4 debug info (locals, params, statement lines,
/// inlined subroutines) when `td` carries a `-g` source description in slot 8.
// local
// !caps: (!fs-ro !try)
fn xa_obj_emit_elf_with_dbg(bundle: Val, cmod: Val, td: Val) -> Val {
    let dbg = (if (pairp(td) && (!al_truthy(&(xa_tgt_wasm_p(td))))) { nth(8, td) } else { None });
    if dbg.is_none() {
        xa_obj_elf_emit(bundle)
    } else {
        let sp = xa_dwo_split_xdbg_bundle(bundle);
        let obj = xa_obj_elf_emit(head(sp));
        let tt = xa_cmod_typtbl(cmod);
        let extra = vec![
            tail(sp),
            xa_cmod_xcmdbg(cmod),
            xa_cmod_xcmfuns(cmod),
            (if pairp(tt) { head(tt) } else { None }),
            xa_obj_b_leaf_unw(head(sp))
        ];
        xa_dwarf_obj_add_ext(obj, dbg, extra)
    }
}

/// True when any runtime symbol name in `refs` belongs to the `ext-bytes` subsystem.
// local
fn xa_obj_refs_use_eb_p(refs: Val) -> Val {
    if refs.is_none() {
        None
    } else {
        let s = head(refs);
        if (stringp(s) &&
            (((s.len() >= 13) &&
                    ((&s[0..13] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_ext_bytes_")) ||
                ((s.len() >= 17) &&
                    ((&s[0..17] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_ffi_ext_bytes_")))) {
            true
        } else {
            xa_obj_refs_use_eb_p(tail(refs))
        }
    }
}

/// True when `lmod` was compiled with `-Os` (`"opt-size"` stamped on its functions).
// local
fn xa_obj_lmod_opt_size_p(lmod: Val) -> Val {
    let fns = xa_air_mod_funcs(lmod);
    (if pairp(fns) { xa_air_v_has_attr_p(xa_air_fn_attrs(head(fns)), "opt-size") } else { None })
}

/// Return `--lib` lifecycle export names: all 18 (core + ext-bytes) when `eb-p`, else the 5 core lifecycle names.
// local
fn xa_obj_life_names_opt(lib_pfx: Val, eb_p: Val) -> Val {
    if al_truthy(&(eb_p)) {
        xa_ffi_lifecycle_names(lib_pfx)
    } else {
        xa_ffi_lifecycle_names_core(lib_pfx)
    }
}

/// Finish a Linux x86-64 ELF64 `.o` using preassembled runtime templates for all non-divergent routines.
// local
// !caps: (!fs-ro !try)
fn xa_obj_finish_x64_tmpl(cmod0: Val, top_fn: Val, lib_p: Val, lib_pfx: Val, exps: Val, exts: Val, tgt_desc: Val, ra_tgt: Val, bclo_tbl: Val, bclo_refs0: Val, has_ffi: Val, cmod2: Val, u_irs: Val, exp_ir: Val, cb_ir: Val, sa_p: Val, cb_enter_ir: Val, entry_ir: Val, extra_roots: Val, u_refs0: Val, obj_alts: Val, link_mode: Val, kept_fns: Val, kept_flbls: Val, eb_p: Val) -> Val {
    let _chk_chain = if (xa_air_rt_target_chain("x86-64") == cons("static", xa_air_rt_target_chain("x86-64-linux"))) {
        None
    } else {
        panic!("{}", "xa-obj-finish-x64-tmpl: x86-64 impl chain diverged")
    };
    let hyb = xa_obj_x64_compile_rt_hybrid(tgt_desc, u_refs0, extra_roots, link_mode, bclo_refs0, bclo_tbl, cmod0, cmod2, ra_tgt);
    let cmod3 = nth(0, hyb);
    let rt_irs = nth(1, hyb);
    let bclo_refs1 = nth(2, hyb);
    let kept_m = nth(3, hyb);
    let rt_pos = nth(4, hyb);
    let rt_sdefs = nth(5, hyb);
    let rt_cacc = nth(6, hyb);
    let ipr = xa_obj_x64_init_program_ir_opts(cmod3, top_fn, None);
    let modf = head(ipr);
    let init_ir = tail(ipr);
    let bclo_refs = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(None, modf));
    let tmpl_refs = xa_obj_x64_cacc_ref_lbls(rt_cacc, HashMap::new());
    let code_refs = {
        let __th_1 = xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls), tmpl_refs);
        let __th_2 = xa_obj_x64_collect_ref_lbls(entry_ir, __th_1);
        let __th_3 = xa_obj_x64_collect_ref_lbls(cb_enter_ir, __th_2);
        let __th_4 = xa_obj_x64_collect_ref_lbls(exp_ir, __th_3);
        let __th_5 = xa_obj_x64_collect_ref_lbls(cb_ir, __th_4);
        let __th_6 = xa_obj_x64_collect_ref_lbls(init_ir, __th_5);
        let __th_7 = xa_obj_x64_irs_collect_ref_lbls(rt_irs, __th_6);
        let __th_8 = xa_obj_x64_irs_collect_ref_lbls(u_irs, __th_7);
        xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, __th_8)
    };
    let udata0 = xa_build_user_data_shaken_fns(modf, code_refs, kept_fns, kept_flbls);
    let udata = (if al_truthy(&(sa_p)) { xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()) } else { udata0 });
    let pre_refs = xa_obj_x64_collect_ref_lbls(udata, code_refs);
    let tramp_base = xa_obj_x64_tramps_shaken(None, None, None, (if al_truthy(&(lib_p)) { lib_p } else { has_ffi }), None, xa_sb_has_p("rt_gc_run", kept_m), xa_rt_ffi_bmi2_needed_p(kept_m), pre_refs, None);
    let pthr_ir = if (!(al_truthy(&(xa_sb_has_p("rt_thr_pthread_start", pre_refs))))) {
        None
    } else {
        xa_be_x64_emit_pthread_start_tramp(sa_p)
    };
    let stub_refs = xa_obj_x64_collect_ref_lbls(pthr_ir, xa_obj_x64_collect_ref_lbls(tramp_base, pre_refs));
    let cstubs = xa_obj_x64_compact_stubs_live_m(obj_alts, kept_m, stub_refs, HashMap::new(), None);
    let code_all = xa_obj_flatten_irs_rev(vec![
        entry_ir,
        cb_enter_ir,
        exp_ir,
        cb_ir,
        xa_append_fast(tramp_base, cstubs),
        pthr_ir,
        xa_obj_flatten_irs_rev(rt_irs, None),
        xa_obj_flatten_irs_rev(u_irs, None),
        init_ir
    ], None);
    let ncode = xa_norm_insts(code_all);
    let live_lbls = xa_obj_x64_collect_ref_lbls(ncode, xa_obj_x64_collect_ref_lbls(udata, tmpl_refs));
    let rt_base = xa_air_m4b_rt_data_shaken(bclo_refs, None, live_lbls);
    let rt_pal = xa_obj_x64_shake_pal_data(xa_air_m4b_rt_data_pal_for(tgt_desc), live_lbls, None, None, None);
    let rt_split = xa_rt_bss_split(xa_append_fast(rt_base, rt_pal), 0, 49);
    let rt_bss_labels = tail(tail(rt_split));
    let ndata = xa_norm_insts(xa_append_fast(head(rt_split), udata));
    let watch = xa_obj_str_set_loop((if al_truthy(&(lib_p)) { xa_obj_life_names_opt(lib_pfx, eb_p) } else { vec!["main"] }), xa_obj_str_set_loop(xa_obj_export_c_syms(exps, None), HashMap::new()));
    let _dup = xa_obj_x64_sdefs_check_dup(rt_sdefs, watch, xa_obj_x64_check_dup_labels(ndata, watch, xa_obj_x64_check_dup_labels(ncode, watch, HashMap::new())));
    let def_m = {
        let __th_1 = map_put(HashMap::new(), "xa_bss_base", true);
        let __th_2 = xa_rt_bss_bind_labels(rt_bss_labels, 0, __th_1);
        let __th_3 = xa_obj_x64_collect_defs(ncode, __th_2);
        let __th_4 = xa_obj_x64_collect_defs(ndata, __th_3);
        xa_obj_x64_sdefs_add_defs(rt_sdefs, __th_4)
    };
    let _xcol = xa_obj_check_extern_collisions(exts, def_m);
    let ext_syms0 = xa_obj_x64_collect_exts(ncode, def_m, HashMap::new(), None);
    let ext_syms = xa_append_fast(
        ext_syms0,
        xa_obj_x64_cacc_collect_exts(reverse(rt_cacc), def_m, xa_obj_str_set_loop(ext_syms0, HashMap::new()), None)
    );
    let _xchk = xa_obj_check_exts(ext_syms, xa_obj_allowed_exts_td(exts, tgt_desc));
    let exp_csyms = xa_obj_export_c_syms(exps, None);
    let gdefs = if al_truthy(&(lib_p)) {
        xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms)
    } else {
        cons("main", exp_csyms)
    };
    let bopts = vec![
        cons(sym("lib-p"), lib_p),
        cons(sym("lib-pfx"), (if stringp(lib_pfx) { lib_pfx } else { "" })),
        cons(sym("rt-bss-labels"), rt_bss_labels),
        cons(sym("target"), tgt_desc)
    ];
    let bundle = xa_obj_leaf_attach(
        xa_obj_x64_emit_bundle_with_tmpl(ncode, ndata, head(tail(rt_split)), gdefs, ext_syms, bopts, rt_pos, rt_sdefs, rt_cacc),
        ncode,
        "x86-64",
        (if al_truthy(&(lib_p)) { exp_csyms } else { None })
    );
    xa_obj_emit_elf_with_dbg(bundle, modf, tgt_desc)
}

/// Emit x86-64 `rt_thr_pthread_start` trampoline when needed (tc-r15 clean on Linux `--lib-tc=r15`, else gs:).
// local
fn xa_obj_x64_pthr_ir(win64_p: Val, tc_r15_p: Val, uses_jit_p: Val, pre_refs: Val, sa_p: Val) -> Val {
    if (al_truthy(&(win64_p)) ||
        ((!al_truthy(&(uses_jit_p))) &&
            (!(al_truthy(&(xa_sb_has_p("rt_thr_pthread_start", pre_refs))))))) {
        None
    } else if al_truthy(&(tc_r15_p)) {
        xa_be_x64_emit_pthread_start_tramp_r15(sa_p)
    } else {
        xa_be_x64_emit_pthread_start_tramp(sa_p)
    }
}

/// Emit x86-64 relocatable ELF64 or PE/COFF .obj bytes from prepared cmod, user lmod, and target options.
// !caps: (!fs-ro !try)
pub fn xa_obj_finish_x64(cmod0: Val, lmod: Val, top_fn: Val, fn_lbl_map: Val, data_map: Val, lib_p: Val, lib_pfx: Val, exps: Val, exts: Val, tgt_desc: Val, nursery_bytes: Val, check_p: Val) -> Val {
    let tc_r15_p = (if (!tgt_desc.is_none()) { xa_tgt_tc_r15_p(tgt_desc) } else { None });
    let win64_p = (if (!tgt_desc.is_none()) { xa_tgt_win64_abi_p(tgt_desc) } else { None });
    let android_p = (if (!tgt_desc.is_none()) { xa_tgt_android_p(tgt_desc) } else { None });
    let ra_tgt = xa_air_ra_target_for_x64_td(tgt_desc);
    let bclo_tbl = xa_air_rt_bclo_table();
    let bclo_pre = xa_air_rt_collect_bclo_refs(lmod, cmod0);
    let cbs = xa_ffi_collect_callbacks(cmod0);
    let has_ffi = ((!exps.is_none()) || ((!exts.is_none()) || (!cbs.is_none())));
    let uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod, bclo_pre);
    let _jchk = if (al_truthy(&(tc_r15_p)) &&
            (!al_truthy(&(win64_p))) &&
            (!al_truthy(&(android_p))) &&
            al_truthy(&(uses_jit_p))) {
        panic!("{}", "Target error: --lib-tc=r15 cannot be combined with !jit")
    } else {
        true
    };
    let coff_p = (if (!tgt_desc.is_none()) { xa_tgt_coff_p(tgt_desc) } else { None });
    let shake_p = if al_truthy(&(lib_p)) {
        (
            (pairp(exps) || pairp(cbs)) &&
            (
                (!al_truthy(&(uses_jit_p))) &&
                (
                    (!al_truthy(&(coff_p))) &&
                    ((!al_truthy(&(xa_cmod_sandbox_p(cmod0)))) && xa_cmod_xcmprof(cmod0).is_none())
                )
            )
        )
    } else {
        None
    };
    let shk_pr = if al_truthy(&(shake_p)) {
        xa_obj_shake_user_lmod_pair(lmod, cmod0, top_fn, fn_lbl_map, lib_p, exps, cbs)
    } else {
        vec![lmod, None, None]
    };
    let lmod1 = nth(0, shk_pr);
    let kept_fns = nth(1, shk_pr);
    let kept_flbls = nth(2, shk_pr);
    let bclo_refs0 = (if al_truthy(&(shake_p)) { xa_air_rt_collect_bclo_refs(lmod1, cmod0) } else { bclo_pre });
    let bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None);
    let ur = xa_obj_x64_compile_fns_td_ir(xa_air_mod_funcs(lmod1), fn_lbl_map, data_map, cmod0, ra_tgt, tgt_desc, check_p, None);
    let cmod2 = head(ur);
    let u_irs = tail(ur);
    if (al_truthy(&(lib_p)) &&
        al_truthy(&(xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "freestanding")))) {
        xa_obj_emit_x64_freestanding(
            lmod1,
            cmod0,
            top_fn,
            exps,
            exts,
            cbs,
            lib_pfx,
            tgt_desc,
            fn_lbl_map,
            u_irs
        )
    } else {
        let skip_leaf = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "opt-o0");
        let exp_ir = xa_be_x64_emit_export_c_tramps_td_data(
            exps,
            lib_pfx,
            tgt_desc,
            fn_lbl_map,
            lib_p,
            (if al_truthy(&(skip_leaf)) { None } else { xa_air_mod_funcs(lmod1) }),
            (if al_truthy(&(skip_leaf)) { None } else { u_irs }),
            (if al_truthy(&(skip_leaf)) { None } else { xa_air_mod_data(lmod1) })
        );
        let cb_ir = xa_be_x64_emit_callback_tramps(xa_obj_norm_cbs_for_x64_loop(cbs, None), tgt_desc, fn_lbl_map);
        let sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs);
        let cb_enter_ir = if al_truthy(&(sa_p)) {
            xa_obj_x64_standalone_cb_enter_ir((if al_truthy(&(tc_r15_p)) { tc_r15_p } else { win64_p }))
        } else {
            None
        };
        let main_ir0 = if al_truthy(&(lib_p)) {
            None
        } else {
            xa_be_x64_emit_x64_c_main_td(xa_obj_pick_entry_lbl(fn_lbl_map), tgt_desc, nursery_bytes)
        };
        let u_refs0 = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod1), None)
        };
        let eb_p = if al_truthy(&(lib_p)) {
            if al_truthy(&(xa_ffi_tgt_has_eb_host_p(tgt_desc))) {
                if (!al_truthy(&(xa_obj_lmod_opt_size_p(lmod1)))) {
                    true
                } else {
                    xa_obj_refs_use_eb_p(u_refs0)
                }
            } else {
                None
            }
        } else {
            None
        };
        let entry_ir = (if al_truthy(&(lib_p)) { xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(lib_pfx, tgt_desc, eb_p) } else { (if al_truthy(&(sa_p)) { xa_obj_x64_sa_anchor_main(main_ir0, (if al_truthy(&(tc_r15_p)) { tc_r15_p } else { win64_p })) } else { main_ir0 }) });
        let exact_p = (!al_truthy(&(uses_jit_p)));
        let ir_refs = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            xa_obj_x64_irs_rt_refs(cons(entry_ir, cons(cb_enter_ir, cons(exp_ir, cons(cb_ir, u_irs)))), HashMap::new(), None)
        };
        let eb_roots = (if al_truthy(&(eb_p)) { xa_ffi_eb_rt_roots() } else { None });
        let qs_p = (if al_truthy(&(coff_p)) { (!al_truthy(&(xa_cmod_sandbox_p(cmod2)))) } else { None });
        let extra_roots = xa_append_fast(
            eb_roots,
            xa_obj_rt_roots_for_opts_qs(cmod2, lib_p, has_ffi, exact_p, None, qs_p, ir_refs, bclo_flbls)
        );
        let ffi_fl = (if al_truthy(&(uses_jit_p)) { cons(true, true) } else { xa_obj_ffi_ty_flags(exps, exts, cbs) });
        let obj_alts = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            xa_air_rt_compact_obj_alts_ext(
                u_refs0,
                extra_roots,
                lib_p,
                has_ffi,
                head(ffi_fl),
                tail(ffi_fl),
                cmod2
            )
        };
        let link_mode = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            cons((if al_truthy(&(lib_p)) { sym("compact-lib") } else { sym("compact") }), obj_alts)
        };
        if ((!al_truthy(&(tc_r15_p))) &&
            (!al_truthy(&(win64_p))) &&
            (!al_truthy(&(uses_jit_p))) &&
            (tgt_desc.is_none() || (xa_tgt_name(tgt_desc) == "x86-64-linux")) &&
            al_truthy(&(xa_air_m4b_tmpl_have_p()))) {
            xa_obj_finish_x64_tmpl(cmod0, top_fn, lib_p, lib_pfx, exps, exts, tgt_desc, ra_tgt, bclo_tbl, bclo_refs0, has_ffi, cmod2, u_irs, exp_ir, cb_ir, sa_p, cb_enter_ir, entry_ir, extra_roots, u_refs0, obj_alts, link_mode, kept_fns, kept_flbls, eb_p)
        } else {
            let rt_pr = xa_air_rt_shaken_mod_and_lbl_map_mode(tgt_desc, lmod1, extra_roots, None, link_mode);
            let rt_mod = head(rt_pr);
            let rt_lbl_map = tail(rt_pr);
            let bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod0));
            let rt_mod_data = xa_air_mod_data(rt_mod);
            let rt_dm = xa_air_build_data_map_loop(rt_mod_data, HashMap::new());
            let pswap = xa_obj_x64_android_pthread_swap((if al_truthy(&(tc_r15_p)) { (!al_truthy(&(win64_p))) } else { None }), xa_air_mod_funcs(rt_mod));
            let rr = xa_obj_x64_compile_rt_td(head(pswap), rt_lbl_map, rt_dm, cmod2, ra_tgt, tgt_desc);
            let cmod3 = head(rr);
            let rt_irs = tail(rr);
            let ipr = if ((!tgt_desc.is_none()) && al_truthy(&(xa_tgt_coff_p(tgt_desc)))) {
                xa_obj_coff_init_program_ir_qs(cmod3, top_fn, tc_r15_p)
            } else {
                {
                    let p = xa_obj_x64_init_program_ir_opts(cmod3, top_fn, tc_r15_p);
                    vec![head(p), tail(p), None]
                }
            };
            let modf = nth(0, ipr);
            let init_ir = nth(1, ipr);
            let qs_data = nth(2, ipr);
            let bclo_refs = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(None, modf));
            let code_refs_nt = if (qs_data.is_none() && (!kept_fns.is_none())) {
                {
                    let __th_1 = xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls), HashMap::new());
                    let __th_2 = xa_obj_x64_collect_ref_lbls(entry_ir, __th_1);
                    let __th_3 = xa_obj_x64_collect_ref_lbls(cb_enter_ir, __th_2);
                    let __th_4 = xa_obj_x64_collect_ref_lbls(exp_ir, __th_3);
                    let __th_5 = xa_obj_x64_collect_ref_lbls(cb_ir, __th_4);
                    let __th_6 = xa_obj_x64_collect_ref_lbls(init_ir, __th_5);
                    let __th_7 = xa_obj_x64_irs_collect_ref_lbls(rt_irs, __th_6);
                    let __th_8 = xa_obj_x64_irs_collect_ref_lbls(u_irs, __th_7);
                    xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, __th_8)
                }
            } else {
                None
            };
            let udata0 = if (!code_refs_nt.is_none()) {
                xa_build_user_data_shaken_fns(modf, code_refs_nt, kept_fns, kept_flbls)
            } else {
                xa_air_m4b_user_data_qs(modf, qs_data)
            };
            let udata = (if al_truthy(&(sa_p)) { xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()) } else { udata0 });
            let pre_refs = {
                let __th_1 = xa_obj_x64_collect_ref_lbls(udata, HashMap::new());
                let __th_2 = xa_obj_x64_collect_ref_lbls(entry_ir, __th_1);
                let __th_3 = xa_obj_x64_collect_ref_lbls(cb_enter_ir, __th_2);
                let __th_4 = xa_obj_x64_collect_ref_lbls(exp_ir, __th_3);
                let __th_5 = xa_obj_x64_collect_ref_lbls(cb_ir, __th_4);
                let __th_6 = xa_obj_x64_collect_ref_lbls(init_ir, __th_5);
                let __th_7 = xa_obj_x64_irs_collect_ref_lbls(rt_irs, __th_6);
                let __th_8 = xa_obj_x64_irs_collect_ref_lbls(u_irs, __th_7);
                xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, __th_8)
            };
            let rt_fns = xa_air_mod_funcs(rt_mod);
            let tramp_base = xa_obj_x64_tramps_shaken(tc_r15_p, android_p, win64_p, (if al_truthy(&(lib_p)) { lib_p } else { has_ffi }), uses_jit_p, xa_obj_a64_has_fn_p(rt_fns, "rt_gc_run"), xa_rt_ffi_bmi2_needed_p_fns(rt_fns), pre_refs, tail(pswap));
            let pthr_ir = xa_obj_x64_pthr_ir(win64_p, tc_r15_p, uses_jit_p, pre_refs, sa_p);
            let stub_refs = if al_truthy(&(uses_jit_p)) {
                None
            } else {
                xa_obj_x64_collect_ref_lbls(pthr_ir, xa_obj_x64_collect_ref_lbls(tramp_base, pre_refs))
            };
            let cstubs = if al_truthy(&(uses_jit_p)) {
                None
            } else {
                xa_obj_x64_compact_stubs_live(obj_alts, rt_fns, stub_refs, HashMap::new(), None)
            };
            let code_all = xa_obj_flatten_irs_rev(vec![
                entry_ir,
                cb_enter_ir,
                exp_ir,
                cb_ir,
                xa_append_fast(tramp_base, cstubs),
                pthr_ir,
                xa_obj_flatten_irs_rev(rt_irs, None),
                xa_obj_flatten_irs_rev(u_irs, None),
                init_ir
            ], None);
            let ncode = xa_norm_insts(code_all);
            let live_lbls = if al_truthy(&(uses_jit_p)) {
                None
            } else {
                xa_obj_x64_collect_ref_lbls(ncode, xa_obj_x64_collect_ref_lbls(udata, HashMap::new()))
            };
            let rt_base = if al_truthy(&(uses_jit_p)) {
                xa_air_m4b_rt_data_opts(bclo_refs, None)
            } else {
                xa_air_m4b_rt_data_shaken(bclo_refs, None, live_lbls)
            };
            let rt_pal0 = xa_air_m4b_rt_data_pal_for(tgt_desc);
            let rt_pal = if al_truthy(&(uses_jit_p)) {
                rt_pal0
            } else {
                xa_obj_x64_shake_pal_data(rt_pal0, live_lbls, None, None, None)
            };
            let rt_split = xa_rt_bss_split(xa_append_fast(xa_append_fast(rt_base, rt_pal), udata), 0, 49);
            let rt_bss_labels = tail(tail(rt_split));
            let ndata = xa_norm_insts(head(rt_split));
            let watch = xa_obj_str_set_loop((if al_truthy(&(lib_p)) { xa_obj_life_names_opt(lib_pfx, eb_p) } else { vec!["main"] }), xa_obj_str_set_loop(xa_obj_export_c_syms(exps, None), HashMap::new()));
            let _dup = xa_obj_x64_check_dup_labels(ndata, watch, xa_obj_x64_check_dup_labels(ncode, watch, HashMap::new()));
            let def_m = {
                let __th_1 = map_put(HashMap::new(), "xa_bss_base", true);
                let __th_2 = xa_rt_bss_bind_labels(rt_bss_labels, 0, __th_1);
                let __th_3 = xa_obj_x64_collect_defs(ncode, __th_2);
                xa_obj_x64_collect_defs(ndata, __th_3)
            };
            let _xcol = xa_obj_check_extern_collisions(exts, def_m);
            let ext_syms = xa_obj_x64_collect_exts(ncode, def_m, HashMap::new(), None);
            let _xchk = xa_obj_check_exts(ext_syms, xa_obj_allowed_exts_td(exts, tgt_desc));
            let exp_csyms = xa_obj_export_c_syms(exps, None);
            let gdefs = if al_truthy(&(lib_p)) {
                xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms)
            } else {
                cons("main", exp_csyms)
            };
            let bopts = vec![
                cons(sym("lib-p"), lib_p),
                cons(sym("lib-pfx"), (if stringp(lib_pfx) { lib_pfx } else { "" })),
                cons(sym("rt-bss-labels"), rt_bss_labels),
                cons(sym("tc-r15"), tc_r15_p),
                cons(sym("win64"), win64_p),
                cons(sym("target"), tgt_desc)
            ];
            let bundle = xa_obj_leaf_attach(
                xa_emit_x64_obj_bundle_opts(ncode, ndata, head(tail(rt_split)), gdefs, ext_syms, bopts),
                ncode,
                "x86-64",
                (if al_truthy(&(lib_p)) { exp_csyms } else { None })
            );
            if ((!tgt_desc.is_none()) && al_truthy(&(xa_tgt_coff_p(tgt_desc)))) {
                let dbg = (if (xa_list_len(tgt_desc) > 8) { nth(8, tgt_desc) } else { None });
                if dbg.is_none() {
                    xa_obj_coff_emit(bundle)
                } else {
                    let sp = xa_dwo_split_xdbg_bundle(bundle);
                    let tt = xa_cmod_typtbl(modf);
                    let extra = vec![
                        tail(sp),
                        xa_cmod_xcmdbg(modf),
                        xa_cmod_xcmfuns(modf),
                        (if pairp(tt) { head(tt) } else { None })
                    ];
                    xa_obj_coff_emit_dbg(head(sp), dbg, extra)
                }
            } else {
                xa_obj_emit_elf_with_dbg(bundle, modf, tgt_desc)
            }
        }
    }
}

/// Shaker roots for a JIT host object: the JIT CLI entry points, every `rt_jit_symtab` candidate and the target of
/// every builtin closure (all `rt_clo_*` are emitted), so JIT-compiled units, which link against the host runtime by
/// name, find the full runtime, matching the `--out-elf` JIT build.
pub fn xa_obj_a64_jit_roots(uses_jit_p: Val, roots: Val) -> Val {
    if al_truthy(&(uses_jit_p)) {
        let bclo_tbl = xa_air_rt_bclo_table();
        cons(
            "rt_sandbox_worker_main",
            cons(
                "rt_w2s_jit_cli_exec",
                cons(
                    "rt_w2s_jit_cli_cleanup",
                    xa_be_a64_collect_bclo_flbls(
                        map_keys(bclo_tbl),
                        bclo_tbl,
                        xa_rev_prepend(xa_air_rt_jit_syms(), roots)
                    )
                )
            )
        )
    } else {
        roots
    }
}

/// Add the labels of every IR list in `irs` to a membership map.
pub fn xa_obj_a64_irs_label_set(irs: Val, m: Val) -> Val {
    if irs.is_none() {
        m
    } else {
        xa_obj_a64_irs_label_set(tail(irs), xa_obj_a64_label_set(head(irs), m))
    }
}

/// `rt_jit_symtab` entries for a JIT host object: every JIT candidate symbol defined by the runtime trampolines, runtime
/// code, runtime data or .bss (the `--out-elf` rule), or nil for non-JIT objects, which keep the empty `(0, 0)` table.
pub fn xa_obj_a64_jit_syms(uses_jit_p: Val, rt_lbl_map: Val, tramp_ir: Val, rt_irs: Val, rt_data0: Val) -> Val {
    if al_truthy(&(uses_jit_p)) {
        let def_lbls = {
            let __th_1 = map_put(HashMap::new(), "xa_bss_base", true);
            let __th_2 = xa_obj_a64_label_set(tramp_ir, __th_1);
            let __th_3 = xa_obj_a64_irs_label_set(rt_irs, __th_2);
            xa_obj_a64_label_set(rt_data0, __th_3)
        };
        xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_lbl_map), def_lbls, None)
    } else {
        None
    }
}

/// Drop the fallback `rt_pal_pthread_trampoline` raw routine form when Apple/Android substitutes the machine trampoline.
// local
fn xa_obj_a64_drop_rform(rforms: Val, nm: Val, acc: Val) -> Val {
    if rforms.is_none() {
        reverse(acc)
    } else {
        let f = head(rforms);
        xa_obj_a64_drop_rform(tail(rforms), nm, (if (xa_air_rt_routine_name(f) == nm) { acc } else { cons(f, acc) }))
    }
}

/// Raw-form twin of `xa-obj-a64-apple-pthread-swap`, returning `(rforms . extra-tramp-ir)`.
// local
fn xa_obj_a64_apple_pthread_swap_rforms(pthread_p: Val, rforms: Val, names_m: Val) -> Val {
    if (al_truthy(&(pthread_p)) && al_truthy(&(xa_sb_has_p("rt_pal_pthread_trampoline", names_m)))) {
        cons(
            xa_obj_a64_drop_rform(rforms, "rt_pal_pthread_trampoline", None),
            xa_air_rt_pal_a64_pthread_tramp_ir()
        )
    } else {
        cons(rforms, None)
    }
}

/// Fused parallel worker: lower one raw runtime slice for `tgt-desc` and compile it to AArch64 IR lists.
// local
fn xa_obj_a64_par_rt_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let rforms = nth(1, task);
    let tgt_desc = nth(2, task);
    let sigs = nth(3, task);
    let rt_lbl_map = nth(4, task);
    let rt_dm = nth(5, task);
    let cmodw = xa_be_a64_cmod_chunk_init(nth(6, task), base_id);
    let fns = xa_air_rt_lower_routines(rforms, tgt_desc, sigs);
    let rr = xa_obj_a64_compile_fns(fns, rt_lbl_map, rt_dm, cmodw, xa_air_ra_target_a64(), None);
    vec![tail(rr), head(rr)]
}

/// Build vector of fused AArch64 runtime worker tasks from round-robin buckets `bmap`.
// local
fn xa_obj_a64_build_rt_tasks(bmap: Val, k: Val, nworkers: Val, id0: Val, id_step: Val, tgt_desc: Val, sigs: Val, rt_lbl_map: Val, rt_dm: Val, cmodw: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let task = vec![
            (id0 + ((k + 1) * id_step)),
            reverse(xa_sb_get_val(k, bmap)),
            tgt_desc,
            sigs,
            rt_lbl_map,
            rt_dm,
            cmodw
        ];
        xa_obj_a64_build_rt_tasks(bmap, al_wrap((k + 1)), nworkers, id0, id_step, tgt_desc, sigs, rt_lbl_map, rt_dm, cmodw, cons(task, acc))
    }
}

/// Merge parallel AArch64 runtime IR chunks and cmod intern pools in deterministic worker order.
// local
fn xa_obj_a64_merge_rt_res(res_vec: Val, idx: Val, n: Val, cmod: Val, new_id: Val, irs_acc: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val) -> Val {
    if (idx >= n) {
        cons(
            xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data),
            irs_acc
        )
    } else {
        let pl = al_at(res_vec, idx);
        let cm = nth(1, pl);
        let csymord = xa_cmod_xcmsymord(cm);
        let cstrord = xa_cmod_xcmstrord(cm);
        let cbigord = xa_cmod_xcmbigord(cm);
        xa_obj_a64_merge_rt_res(res_vec, al_wrap((idx + 1)), n, cmod, new_id, xa_append_fast(nth(0, pl), irs_acc), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(xa_cmod_xcmquos(cm), quos), xa_append_fast(xa_cmod_xcmdata(cm), data))
    }
}

/// Lower and compile shaken AArch64 runtime `rforms` in fused parallel waves (4 workers for <120, 8 for >=120).
// local
fn xa_obj_a64_compile_rt_rforms(rforms: Val, tgt_desc: Val, sigs: Val, rt_lbl_map: Val, rt_dm: Val, cmod: Val, ra_tgt: Val) -> Val {
    let n = xa_list_len(rforms);
    if ((n >= 48) && xa_cmod_sandbox_p(cmod).is_none()) {
        let nworkers = (if (n >= 120) { 8 } else { 4 });
        let id0 = xa_cmod_xcmid(cmod);
        let id_step = 10000000;
        let bmap = xa_air_rr_deal_loop(rforms, 0, nworkers, HashMap::new());
        let tasks = xa_obj_a64_build_rt_tasks(bmap, 0, nworkers, id0, id_step, tgt_desc, sigs, rt_lbl_map, rt_dm, cmod, None);
        let res_vec = pmap_vec(xa_obj_a64_par_rt_chunk, tasks);
        let new_id = (id0 + ((nworkers + 1) * id_step));
        xa_obj_a64_merge_rt_res(res_vec, 0, nworkers, cmod, new_id, None, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod))
    } else {
        xa_obj_a64_compile_fns(xa_air_rt_lower_routines(rforms, tgt_desc, sigs), rt_lbl_map, rt_dm, cmod, ra_tgt, None)
    }
}

/// Emit AArch64 compact forwarding stubs using O(1) kept-routine map `names-m`.
// local
fn xa_obj_a64_compact_stubs_live_m(alts: Val, names_m: Val, ref_m: Val, seen: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        let edge = head(alts);
        let orig = head(edge);
        let alt = tail(edge);
        let emit_p = if (!(al_truthy(&(xa_sb_has_p(orig, seen))))) {
            if al_truthy(&(xa_sb_has_p(orig, ref_m))) {
                if al_truthy(&(xa_sb_has_p(alt, names_m))) {
                    (!(al_truthy(&(xa_sb_has_p(orig, names_m)))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let next = if al_truthy(&(emit_p)) {
            cons(vec![sym("lbl"), orig], cons(vec![sym("b"), alt], acc))
        } else {
            acc
        };
        let seen1 = (if al_truthy(&(emit_p)) { xa_sb_put(orig, true, seen) } else { seen });
        xa_obj_a64_compact_stubs_live_m(tail(alts), names_m, ref_m, seen1, next)
    }
}

/// Filter label list `ks` to those registered in `bclo-tbl`.
// local
fn xa_obj_a64_bclo_filter(ks: Val, bclo_tbl: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_obj_a64_bclo_filter(tail(ks), bclo_tbl, (if al_truthy(&(xa_sb_has_p(head(ks), bclo_tbl))) { cons(head(ks), acc) } else { acc }))
    }
}

/// Compile AArch64 user/runtime IR and validate label/extern invariants, returning (code data bss-sz gdefs bss-lbls)
/// so `lmod`, `cmod`, `u-irs`, and `rt-irs` become unreachable before object assembly and serialization.
pub fn xa_obj_a64_build_ir(cmod0: Val, lmod: Val, top_fn: Val, fn_lbl_map: Val, data_map: Val, lib_p: Val, lib_pfx: Val, minos: Val, exps: Val, exts: Val, tgt_desc: Val, nursery_bytes: Val, check_p: Val) -> Val {
    let apple_p = xa_tgt_apple_p(tgt_desc);
    let bclo_tbl = xa_air_rt_bclo_table();
    let bclo_pre = xa_air_rt_collect_bclo_refs(lmod, cmod0);
    let cbs = xa_ffi_collect_callbacks(cmod0);
    let has_ffi = ((!exps.is_none()) || ((!exts.is_none()) || (!cbs.is_none())));
    let uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod, bclo_pre);
    let shake_p = if al_truthy(&(lib_p)) {
        (
            (pairp(exps) || pairp(cbs)) &&
            (
                (!al_truthy(&(uses_jit_p))) &&
                ((!al_truthy(&(xa_cmod_sandbox_p(cmod0)))) && xa_cmod_xcmprof(cmod0).is_none())
            )
        )
    } else {
        None
    };
    let shk_pr = if al_truthy(&(shake_p)) {
        xa_obj_shake_user_lmod_pair(lmod, cmod0, top_fn, fn_lbl_map, lib_p, exps, cbs)
    } else {
        vec![lmod, None, None]
    };
    let lmod1 = nth(0, shk_pr);
    let kept_fns = nth(1, shk_pr);
    let kept_flbls = nth(2, shk_pr);
    let bclo_refs0 = (if al_truthy(&(shake_p)) { xa_air_rt_collect_bclo_refs(lmod1, cmod0) } else { bclo_pre });
    let bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None);
    let ra_tgt = xa_air_ra_target_a64();
    let ur = xa_obj_a64_compile_fns_nhr(xa_air_mod_funcs(lmod1), fn_lbl_map, data_map, cmod0, ra_tgt, xa_be_a64_user_nhr_fns(xa_air_mod_funcs(lmod1), cmod0), check_p, None);
    let cmod2 = head(ur);
    let u_irs = tail(ur);
    if (al_truthy(&(lib_p)) &&
        al_truthy(&(xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "freestanding")))) {
        xa_obj_build_a64_freestanding_ir(lmod1, cmod0, top_fn, exps, exts, cbs, lib_pfx, fn_lbl_map, u_irs)
    } else {
        let skip_leaf = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "opt-o0");
        let exp_idx0 = if (al_truthy(&(lib_p)) && pairp(exps) && (!al_truthy(&(skip_leaf)))) {
            xa_be_a64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, HashMap::new())
        } else {
            None
        };
        let exp_md = if (al_truthy(&(exp_idx0)) && pairp(xa_air_mod_data(lmod1))) {
            xa_be_leaf_mod_data_pack(xa_air_mod_data(lmod1))
        } else {
            None
        };
        let exp_idx = if (al_truthy(&(exp_idx0)) && al_truthy(&(exp_md))) {
            map_put(exp_idx0, sym("xa-leaf-mod-data"), exp_md)
        } else {
            exp_idx0
        };
        let exp_ir = xa_obj_a64_emit_tramps_indexed(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, exp_idx, xa_be_a64_use_lse_p(cmod0), None);
        let cb_ir = xa_be_a64_emit_callback_tramps_lse(cbs, lib_p, tgt_desc, fn_lbl_map, xa_be_a64_use_lse_p(cmod0));
        let sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs);
        let main_ir0 = (if al_truthy(&(lib_p)) { None } else { (if al_truthy(&(apple_p)) { xa_be_a64_emit_darwin_main_sized(xa_obj_pick_entry_lbl(fn_lbl_map), tgt_desc, nursery_bytes) } else { xa_be_a64_emit_linux_c_main(xa_obj_pick_entry_lbl(fn_lbl_map), nursery_bytes) }) });
        let u_refs0 = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod1), None);
        let eb_p = if al_truthy(&(lib_p)) {
            if al_truthy(&(xa_ffi_tgt_has_eb_host_p(tgt_desc))) {
                if (!al_truthy(&(xa_obj_lmod_opt_size_p(lmod1)))) {
                    true
                } else {
                    xa_obj_refs_use_eb_p(u_refs0)
                }
            } else {
                None
            }
        } else {
            None
        };
        let entry_ir = (if al_truthy(&(lib_p)) { xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx, eb_p) } else { (if al_truthy(&(sa_p)) { xa_obj_a64_sa_anchor_main(main_ir0) } else { main_ir0 }) });
        let exact_p = (!al_truthy(&(uses_jit_p)));
        let ir_refs = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            xa_obj_a64_irs_rt_refs(cons(entry_ir, cons(exp_ir, cons(cb_ir, u_irs))), HashMap::new(), None)
        };
        let eb_roots = (if al_truthy(&(eb_p)) { xa_ffi_eb_rt_roots() } else { None });
        let extra_roots = xa_append_fast(
            eb_roots,
            xa_obj_a64_jit_roots(uses_jit_p, xa_obj_a64_darwin_main_roots(apple_p, lib_p, xa_obj_rt_roots_for_opts(cmod2, lib_p, has_ffi, exact_p, None, ir_refs, bclo_flbls)))
        );
        let ffi_fl = (if al_truthy(&(uses_jit_p)) { cons(true, true) } else { xa_obj_ffi_ty_flags(exps, exts, cbs) });
        let obj_alts = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            xa_air_rt_compact_obj_alts_ext(
                u_refs0,
                extra_roots,
                lib_p,
                has_ffi,
                head(ffi_fl),
                tail(ffi_fl),
                cmod2
            )
        };
        let link_mode = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            cons((if al_truthy(&(lib_p)) { sym("compact-lib") } else { sym("compact") }), obj_alts)
        };
        let raw = xa_air_rt_shaken_raw_from_refs_opts(tgt_desc, u_refs0, extra_roots, link_mode, None);
        let rt_mod_data = nth(0, raw);
        let rt_rforms0 = nth(1, raw);
        let rt_sigs = nth(2, raw);
        let rt_lbl_map = nth(3, raw);
        let rt_names_m = xa_air_rt_rform_names_map(rt_rforms0, HashMap::new());
        let rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, HashMap::new());
        let cmod2p = xa_air_preintern_data_loop(rt_mod_data, cmod2);
        let pswap = xa_obj_a64_apple_pthread_swap_rforms((if al_truthy(&(apple_p)) { apple_p } else { xa_tgt_android_p(tgt_desc) }), rt_rforms0, rt_names_m);
        let rr = xa_obj_a64_compile_rt_rforms(head(pswap), tgt_desc, rt_sigs, rt_lbl_map, rt_dm, cmod2p, ra_tgt);
        let cmod3 = head(rr);
        let rt_irs = tail(rr);
        let ipr = xa_be_a64_init_program_ir(cmod3, top_fn, fn_lbl_map);
        let modf = head(ipr);
        let init_ir = tail(ipr);
        let t_refs = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            xa_obj_a64_irs_collect_ref_lbls(rt_irs, xa_obj_a64_irs_collect_ref_lbls(u_irs, HashMap::new()))
        };
        let bclo_refs = if al_truthy(&(uses_jit_p)) {
            map_keys(bclo_tbl)
        } else {
            xa_be_a64_merge_bclos(
                bclo_refs0,
                xa_be_a64_merge_bclos(
                    xa_obj_a64_bclo_filter(map_keys(t_refs), bclo_tbl, None),
                    xa_air_rt_bclo_refs_from_fn_lists(None, rt_mod_data, modf, bclo_tbl)
                )
            )
        };
        let code_refs = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            {
                let __th_1 = xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls), t_refs);
                let __th_2 = xa_obj_a64_collect_ref_lbls(entry_ir, __th_1);
                let __th_3 = xa_obj_a64_collect_ref_lbls(exp_ir, __th_2);
                let __th_4 = xa_obj_a64_collect_ref_lbls(cb_ir, __th_3);
                let __th_5 = xa_obj_a64_collect_ref_lbls(init_ir, __th_4);
                xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, __th_5)
            }
        };
        let udata0 = xa_be_a64_x86data_to_a64_loop(
            xa_build_user_data_shaken_fns(modf, code_refs, kept_fns, kept_flbls),
            None
        );
        let udata = (if al_truthy(&(sa_p)) { xa_append_fast(udata0, xa_obj_a64_sa_anchor_data()) } else { udata0 });
        let pre_refs = (if al_truthy(&(uses_jit_p)) { None } else { xa_obj_a64_collect_ref_lbls(udata, code_refs) });
        let shani_p = if al_truthy(&(uses_jit_p)) {
            uses_jit_p
        } else {
            xa_sb_has_p("rt_sha256_blocks_shani", pre_refs)
        };
        let crc32c_p = (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { xa_sb_has_p("rt_crc32c_hw", pre_refs) });
        let cpu_det_p = if al_truthy(&(uses_jit_p)) {
            uses_jit_p
        } else {
            if (!al_truthy(&(apple_p))) {
                (if (!al_truthy(&(lib_p))) { xa_sb_has_p("a64_detect_cpu_features", pre_refs) } else { None })
            } else {
                None
            }
        };
        let tramp_base = xa_append_fast(
            xa_obj_a64_rt_tramps_shaken((if al_truthy(&(apple_p)) { apple_p } else { xa_tgt_android_p(tgt_desc) }), (if al_truthy(&(lib_p)) { lib_p } else { has_ffi }), uses_jit_p, xa_sb_has_p("rt_gc_run", rt_names_m), pre_refs, shani_p, crc32c_p, cpu_det_p),
            tail(pswap)
        );
        let pthr_ir = if (al_truthy(&(apple_p)) ||
                ((!al_truthy(&(uses_jit_p))) &&
                    (!(al_truthy(&(xa_sb_has_p("rt_thr_pthread_start", pre_refs))))))) {
            None
        } else {
            xa_be_a64_emit_pthread_start_tramp()
        };
        let stub_refs = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            xa_obj_a64_collect_ref_lbls(pthr_ir, xa_obj_a64_collect_ref_lbls(tramp_base, pre_refs))
        };
        let cstubs = if al_truthy(&(uses_jit_p)) {
            None
        } else {
            xa_obj_a64_compact_stubs_live_m(obj_alts, rt_names_m, stub_refs, HashMap::new(), None)
        };
        let tramp_ir = xa_append_fast(tramp_base, cstubs);
        let code_all = xa_obj_flatten_irs_rev(vec![
            entry_ir,
            exp_ir,
            cb_ir,
            tramp_ir,
            pthr_ir,
            xa_obj_flatten_irs_rev(rt_irs, None),
            xa_obj_flatten_irs_rev(u_irs, None),
            init_ir
        ], None);
        let rt_data_pal = xa_be_a64_rt_data_pal(apple_p);
        let jit_syms = xa_obj_a64_jit_syms(uses_jit_p, rt_lbl_map, tramp_ir, rt_irs, xa_append_fast(xa_be_a64_rt_data_for_opts_tgt(bclo_refs, None, tgt_desc, minos), rt_data_pal));
        let rt_raw0 = xa_append_fast(xa_be_a64_rt_data_for_opts_tgt(bclo_refs, jit_syms, tgt_desc, minos), rt_data_pal);
        let rt_raw = if al_truthy(&(uses_jit_p)) {
            rt_raw0
        } else {
            xa_obj_a64_shake_rt_data_loop(rt_raw0, stub_refs, None, None, None, None)
        };
        let rt_split = xa_rt_bss_split(rt_raw, sym("lbl"), sym("zeros"));
        let data_all = xa_append_fast(head(rt_split), udata);
        let exp_csyms = xa_obj_export_c_syms(exps, None);
        let gdefs = if al_truthy(&(lib_p)) {
            xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms)
        } else {
            cons("main", exp_csyms)
        };
        let watch = xa_obj_str_set_loop(gdefs, HashMap::new());
        let _dup = xa_obj_a64_check_dup_labels(data_all, watch, xa_obj_a64_check_dup_labels(code_all, watch, HashMap::new()));
        let _xcol = xa_obj_check_extern_collisions(exts, xa_obj_a64_label_set(data_all, xa_obj_a64_label_set(code_all, xa_obj_pair_key_set(tail(tail(rt_split)), HashMap::new()))));
        vec![code_all, data_all, head(tail(rt_split)), gdefs, tail(tail(rt_split)), xa_cmod_xcmdbg(modf)]
    }
}

/// Assemble an AArch64 ObjBundle from lowered IR in its own frame so `code-all`/`data-all` die before serialization.
pub fn xa_obj_a64_build_bundle(ir: Val, lib_p: Val, lib_pfx: Val, minos: Val, sdk: Val, exts: Val, tgt_desc: Val) -> Val {
    let opts = vec![
        cons(sym("lib-p"), lib_p),
        cons(sym("lib-pfx"), (if stringp(lib_pfx) { lib_pfx } else { "" })),
        cons(sym("minos"), xa_obj_parse_ver(minos)),
        cons(sym("sdk"), xa_obj_parse_ver(sdk)),
        cons(sym("bss-lbls"), nth(4, ir))
    ];
    let bundle = xa_obj_leaf_attach(
        xa_be_a64_emit_obj_bundle(nth(0, ir), nth(1, ir), nth(2, ir), nth(3, ir), None, tgt_desc, opts),
        nth(0, ir),
        "aarch64",
        xa_be_leaf_gm_exports(nth(3, ir), lib_p, lib_pfx)
    );
    let _xchk = xa_obj_check_exts(xa_obj_b_exts(bundle), xa_obj_allowed_exts_td(exts, tgt_desc));
    bundle
}

/// Emit AArch64 relocatable ELF64 or Apple Mach-O .o bytes from prepared cmod, user lmod, and target options.
// !caps: (!fs-ro !try)
pub fn xa_obj_finish_a64(cmod0: Val, lmod: Val, top_fn: Val, fn_lbl_map: Val, data_map: Val, lib_p: Val, lib_pfx: Val, minos: Val, sdk: Val, exps: Val, exts: Val, tgt_desc: Val, nursery_bytes: Val, check_p: Val) -> Val {
    let ir = xa_obj_a64_build_ir(cmod0, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, minos, exps, exts, tgt_desc, nursery_bytes, check_p);
    let dctx = nth(5, ir);
    let bundle = xa_obj_a64_build_bundle(ir, lib_p, lib_pfx, minos, sdk, exts, tgt_desc);
    let dbg = if (pairp(tgt_desc) && (!al_truthy(&(xa_tgt_wasm_p(tgt_desc))))) {
        nth(8, tgt_desc)
    } else {
        None
    };
    if al_truthy(&(xa_tgt_apple_p(tgt_desc))) {
        let sp = (if dbg.is_none() { cons(bundle, None) } else { xa_dwo_split_xdbg_bundle(bundle) });
        let pb = xa_obj_prune_bss_bundle(head(sp));
        let obj = xa_obj_leaf_apple_emit(pb, tgt_desc);
        if dbg.is_none() {
            obj
        } else {
            let tt = xa_cmod_typtbl(cmod0);
            let extra = vec![
                tail(sp),
                dctx,
                xa_cmod_xcmfuns(cmod0),
                (if pairp(tt) { head(tt) } else { None }),
                xa_obj_b_leaf_unw(pb)
            ];
            xa_dwarf_obj_macho_add_ext(obj, dbg, cons(xa_obj_b_locals(pb), xa_obj_b_globals(pb)), extra)
        }
    } else if dbg.is_none() {
        xa_obj_elf_emit(bundle)
    } else {
        let sp = xa_dwo_split_xdbg_bundle(bundle);
        let obj = xa_obj_elf_emit(head(sp));
        let tt = xa_cmod_typtbl(cmod0);
        let extra = vec![
            tail(sp),
            dctx,
            xa_cmod_xcmfuns(cmod0),
            (if pairp(tt) { head(tt) } else { None }),
            xa_obj_b_leaf_unw(head(sp))
        ];
        xa_dwarf_obj_add_ext(obj, dbg, extra)
    }
}

/// Find the last '/' index in path string s, or -1 if none.
pub fn xa_obj_last_slash_loop(s: Val, i: Val, last: Val) -> Val {
    if (i >= s.len()) {
        last
    } else {
        xa_obj_last_slash_loop(s, al_wrap((i + 1)), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Return the filename basename component of a POSIX path.
pub fn xa_obj_path_basename(p: Val) -> Val {
    let idx = xa_obj_last_slash_loop(p, 0, -1);
    if (idx < 0) {
        p
    } else {
        (&p[al_wrap((idx + 1))..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Strip trailing underscores from an identifier string for Clang module naming.
pub fn xa_obj_strip_trail_us(s: Val) -> Val {
    let n = s.len();
    if ((n > 0) && (al_at(s, al_wrap((n - 1))) == 95)) {
        xa_obj_strip_trail_us((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        s
    }
}

/// Sanitize a filename stem into a valid Clang/Swift module identifier.
pub fn xa_obj_sanitize_modname_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if (c == 46) {
            acc
        } else if (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 95)) {
            xa_obj_sanitize_modname_loop(s, al_wrap((i + 1)), n, concat(acc, (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
        } else {
            xa_obj_sanitize_modname_loop(s, al_wrap((i + 1)), n, concat(acc, "_"))
        }
    }
}

/// Split a POSIX path into its non-empty, non-"." components (acc is the reversed component list so far).
pub fn xa_obj_path_comps_loop(p: Val, i: Val, seg: Val, acc: Val) -> Val {
    if (i >= p.len()) {
        let c = (&p[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        reverse((if ((c.len() == 0) || (c == ".")) { acc } else { cons(c, acc) }))
    } else if (al_at(p, i) == 47) {
        let c = (&p[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        xa_obj_path_comps_loop(p, al_wrap((i + 1)), al_wrap((i + 1)), (if ((c.len() == 0) || (c == ".")) { acc } else { cons(c, acc) }))
    } else {
        xa_obj_path_comps_loop(p, al_wrap((i + 1)), seg, acc)
    }
}

/// Drop the common leading components of two component lists, returning (rest-a . rest-b).
pub fn xa_obj_drop_common(a: Val, b: Val) -> Val {
    if (pairp(a) && pairp(b) && (head(a) == head(b))) {
        xa_obj_drop_common(tail(a), tail(b))
    } else {
        cons(a, b)
    }
}

/// Prepend one "../" per remaining modulemap-directory component onto the header suffix.
pub fn xa_obj_dotdot_loop(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_obj_dotdot_loop(al_wrap((n - 1)), concat("../", acc))
    }
}

/// Join path components with "/".
pub fn xa_obj_join_comps(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else if (acc.len() == 0) {
        xa_obj_join_comps(tail(cs), head(cs))
    } else {
        xa_obj_join_comps(tail(cs), concat(acc, concat("/", head(cs))))
    }
}

/// Return t when string s starts with "/".
pub fn xa_obj_abs_path_p(s: Val) -> Val {
    ((s.len() > 0) && (al_at(s, 0) == 47))
}

/// Resolve "." and ".." components lexically (".." above the root stays at the root); returns the normalized list.
pub fn xa_obj_norm_dots_loop(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else if (head(cs) == "..") {
        xa_obj_norm_dots_loop(tail(cs), (if pairp(acc) { tail(acc) } else { acc }))
    } else {
        xa_obj_norm_dots_loop(tail(cs), cons(head(cs), acc))
    }
}

/// Absolute normalized component list of path p, joining a relative p onto the absolute cwd first.
pub fn xa_obj_abs_comps(p: Val, cwd: Val) -> Val {
    xa_obj_norm_dots_loop(if al_truthy(&(xa_obj_abs_path_p(p))) {
        xa_obj_path_comps_loop(p, 0, 0, None)
    } else {
        xa_append_fast(xa_obj_path_comps_loop(cwd, 0, 0, None), xa_obj_path_comps_loop(p, 0, 0, None))
    }, None)
}

/// Path of the header as written inside module.modulemap (clang resolves it against the modulemap's directory):
/// both paths are made absolute against cwd and normalized, then the header is referenced relative to the
/// modulemap directory, or by its absolute path when cwd is unknown for a relative input.
pub fn xa_obj_modmap_hdr_ref(modmap_path: Val, hdr_path: Val, cwd: Val) -> Val {
    let cwd_ok = (if stringp(cwd) { xa_obj_abs_path_p(cwd) } else { None });
    if ((!al_truthy(&(cwd_ok))) &&
        (!(al_truthy(&(xa_obj_abs_path_p(modmap_path))) && al_truthy(&(xa_obj_abs_path_p(hdr_path)))))) {
        hdr_path
    } else {
        let mm = xa_obj_abs_comps(modmap_path, cwd);
        let mm_dir = (if pairp(mm) { reverse(tail(reverse(mm))) } else { None });
        let hc = xa_obj_abs_comps(hdr_path, cwd);
        let pr = xa_obj_drop_common(mm_dir, hc);
        if pairp(tail(pr)) {
            xa_obj_dotdot_loop(xa_list_len(head(pr)), xa_obj_join_comps(tail(pr), ""))
        } else {
            concat("/", xa_obj_join_comps(hc, ""))
        }
    }
}

/// Current working directory for modulemap header references, or nil when getcwd fails (or under the Stage-0 VM).
// !caps: (!fs-ro !try)
pub fn xa_obj_safe_cwd() -> Val {
    let r = xa_try(
        (|| {
            sys_getcwd()
        })
    );
    if (al_eq(r[0], sym("ok")) && stringp(r[1])) {
        r[1]
    } else {
        None
    }
}

/// Return t when s is a valid Clang/Swift modulemap module identifier (C identifier, non-keyword).
pub fn xa_obj_modname_ok_p(s: Val) -> Val {
    xa_ffi_modulemap_name_valid_p(s)
}

/// Derive the modulemap module name from the header file stem (Foo.h -> Foo), else lib-pfx, else AlienModule.
pub fn xa_obj_modmap_name(lib_pfx: Val, hdr_path: Val) -> Val {
    let b = xa_obj_path_basename(hdr_path);
    let s0 = xa_obj_sanitize_modname_loop(b, 0, b.len(), "");
    let p0 = (if stringp(lib_pfx) { xa_obj_strip_trail_us(lib_pfx) } else { "" });
    if al_truthy(&(xa_obj_modname_ok_p(s0))) {
        s0
    } else if al_truthy(&(xa_obj_modname_ok_p(p0))) {
        p0
    } else {
        "AlienModule"
    }
}

/// End-to-end multi-target object compiler with optional C99 header and Clang/Swift modulemap emission.
// !caps: (!io !fs !exec !try !jit)
pub fn xa_compile_air_obj_opts(forms: Val, tgt_desc: Val, out_obj_path: Val, lib_p: Val, lib_pfx: Val, hdr_path: Val, modmap_path: Val, minos: Val, sdk: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val, nursery_bytes: Val) -> Val {
    xa_compile_air_obj_opts_stash(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, None)
}

/// Frontend, AIR-H lowering, and AIR-L optimization stage for object builds; returns only the minimized payload
/// `(cmod0p lmod top-fn fn-lbl-map data-map exps exts)` so `forms` and `hmod` die before target codegen.
// !caps: (!io !fs-ro !try !jit)
pub fn xa_obj_prep_lmod(forms: Val, td: Val, lib_p: Val, pfx: Val, minos: Val, sdk: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val, allow_stash: Val) -> Val {
    xa_obj_prep_lmod_fpc(forms, td, lib_p, pfx, minos, sdk, caps_str, shk, o2, contracts, tc_mode, allow_stash, None)
}

/// Collect `xa-air-par-lower-chunk` results into `(funcs . data)`, propagating the first worker error in LPT bucket order if any.
// local
fn xa_obj_collect_lower_res(res_vec: Val, i: i64, n: i64, facc_rev: Val, dacc_rev: Val) -> Val {
    if (i >= n) {
        xa_air_ok(cons(reverse(facc_rev), reverse(dacc_rev)))
    } else {
        let cr = al_vec_ref(res_vec, i);
        if al_truthy(&(xa_air_err_p(cr))) {
            cr
        } else {
            let pl = tail(cr);
            xa_obj_collect_lower_res(res_vec, al_wrap((i + 1)), n, xa_rev_prepend(head(pl), facc_rev), xa_rev_prepend(tail(pl), dacc_rev))
        }
    }
}

/// Lower `cmod` to AIR-H using deterministic LPT `pmap-vec` when `>= 64` defs and no FFI callbacks.
// local
fn xa_obj_lower_cmod_par(cmod: Val, top_fn: Val) -> Val {
    if (xa_list_len(xa_cmod_xcmfunord(cmod)) < 64) {
        xa_air_l_lower_mod_cmod_opts(cmod, top_fn, vec!["module", true, None])
    } else {
        let cb_map = xa_ffi_collect_callback_map(cmod);
        let has_cb = ((!cb_map.is_none()) && (cb_map.len() > 0));
        if al_truthy(&(has_cb)) {
            xa_air_l_lower_mod_cmod_opts(cmod, top_fn, vec!["module", true, None])
        } else {
            let tfn = (if top_fn.is_none() { "xa_main" } else { (if (stringp(top_fn) && (top_fn.len() > 0)) { top_fn } else { {
                let ts = xa_air_ident_str(top_fn);
                if stringp(ts) {
                    ts
                } else {
                    "xa_main"
                }
            } }) });
            let sr = xa_air_l_scan_cmod(cmod, tfn, None);
            if al_truthy(&(xa_air_err_p(sr))) {
                sr
            } else {
                let sigs = nth(0, tail(sr));
                let defs = nth(1, tail(sr));
                let n = xa_list_len(defs);
                let pure_clo = xa_air_l_cmod_pure_clo_p(cmod, true);
                let has_ext = xa_air_l_has_extern_c_sigs_p(sigs);
                let mr = if (n < 64) {
                    xa_air_par_lower_chunk(vec![0, defs, sigs, tfn, pure_clo])
                } else {
                    {
                        let chunks = xa_air_lpt_partition(xa_air_weight_defs_loop(defs, None), xa_air_choose_nchunks(n, None));
                        let tasks = xa_air_mk_lower_tasks(chunks, 0, sigs, tfn, pure_clo, None);
                        xa_obj_collect_lower_res(pmap_vec(xa_air_par_lower_chunk, tasks), 0, tasks.len(), None, None)
                    }
                };
                if al_truthy(&(xa_air_err_p(mr))) {
                    mr
                } else {
                    let fns0 = head(tail(mr));
                    let fns = xa_air_l_tag_mod_locals(xa_air_l_fix_effects_opts(fns0, None), cmod, tfn, cb_map);
                    let mattrs = vec!["target-independent"];
                    xa_air_ok(xa_air_mk_mod("module", tail(tail(mr)), fns, mattrs))
                }
            }
        }
    }
}

/// `xa-obj-prep-lmod` with explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for `--` CLI fallback).
// !caps: (!io !fs-ro !try !jit)
pub fn xa_obj_prep_lmod_fpc(forms: Val, td: Val, lib_p: Val, pfx: Val, minos: Val, sdk: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val, allow_stash: Val, fp_contract: Val) -> Val {
    let fs_p = (pairp(o2) && al_eq(head(o2), sym("fs")));
    let o2_real = (if al_truthy(&(fs_p)) { tail(o2) } else { o2 });
    let o0_p = al_eq(o2_real, sym("o0"));
    let mt_opts = xa_mt_opts_mk_cli(td, true, lib_p, pfx, minos, sdk, xa_be_a64_cli_lse_p());
    let cmod0a = xa_xao_cmod_fp_contract_mode(
        xa_air_prep_cmod_mt_stash(forms, caps_str, shk, (if al_truthy(&(o0_p)) { None } else { o2_real }), contracts, tc_mode, mt_opts, allow_stash),
        fp_contract
    );
    let wdbg = if (al_truthy(&(xa_tgt_wasm_p(td))) && (!((nth(8, td)).is_none()))) {
        (nth(8, td)).get("dbg")
    } else {
        None
    };
    let odbg = (if (pairp(td) && (!al_truthy(&(xa_tgt_wasm_p(td))))) { nth(8, td) } else { None });
    let dctx = (if (!wdbg.is_none()) { xa_dws_ctx(nth(1, wdbg)) } else { (if (pairp(odbg) && (xa_list_len(odbg) > 5)) { nth(5, odbg) } else { None }) });
    let cmod0 = (if dctx.is_none() { cmod0a } else { xa_cmod_upd(cmod0a, _dbg, dctx) });
    let ffi = xa_cmod_ffi(cmod0);
    let exts = (if pairp(ffi) { head(ffi) } else { None });
    let exps = (if pairp(ffi) { tail(ffi) } else { None });
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let lr = xa_obj_lower_cmod_par(cmod0, top_fn);
    let hmod0 = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let hmod1 = (if al_truthy(&(xa_obj_wasm_no_simd_p(td))) { xa_obj_no_loop_vec_mod(hmod0) } else { hmod0 });
    let hmod2 = if al_truthy(&(xa_obj_wasm_compact_p(td))) {
        xa_obj_add_fn_attr_mod(hmod1, "wasm-compact")
    } else {
        hmod1
    };
    let hmod2b = (if al_truthy(&(xa_tgt_wasm_p(td))) { xa_obj_add_fn_attr_mod(hmod2, "tgt-wasm") } else { (if al_truthy(&(xa_tgt_a64_p(td))) { xa_obj_add_fn_attr_mod(hmod2, "tgt-a64") } else { hmod2 }) });
    let hmod3 = (if al_eq(o2_real, sym("size")) { xa_obj_add_fn_attr_mod(hmod2b, "opt-size") } else { hmod2b });
    let hmod4 = if al_truthy(&(o0_p)) {
        xa_air_mk_mod(
            xa_air_mod_name(hmod3),
            xa_air_mod_data(hmod3),
            xa_air_mod_funcs(hmod3),
            cons("opt-o0", xa_air_mod_attrs(hmod3))
        )
    } else {
        hmod3
    };
    let hmod = if al_truthy(&(fs_p)) {
        xa_air_mk_mod(
            xa_air_mod_name(hmod4),
            xa_air_mod_data(hmod4),
            xa_air_mod_funcs(hmod4),
            cons("freestanding", xa_air_mod_attrs(hmod4))
        )
    } else {
        hmod4
    };
    let mod_data = xa_air_mod_data(hmod);
    let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
    let lmod0 = xa_air_opt_compile_hmod(o0_p, hmod);
    let lmod = (if al_truthy(&(xa_tgt_wasm_p(td))) { xa_obj_wasm_unspec_print_mod(lmod0) } else { lmod0 });
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
    let lam_dacc = xa_air_emit_lam_clos_loop(
        lfuncs,
        fn_lbl_map,
        top_fn,
        xa_cmod_xcmfuns(cmod0),
        xa_cmod_xcmdata(cmod0)
    );
    let cmod0b = xa_cmod_upd(cmod0, _data, lam_dacc);
    let cmod0p = xa_air_preintern_data_loop(mod_data, cmod0b);
    vec![cmod0p, lmod, top_fn, fn_lbl_map, data_map, exps, exts]
}

/// Rewrite `rt_b_print_str` / `rt_b_print_err_str` calls back to `rt_b_print` / `rt_b_print_err` for wasm32
/// so `xa-be-wasm-spec-print-mod` applies its inline Wasm string-print specialization.
// local
fn xa_obj_wasm_unspec_name(nm: Val) -> Val {
    if (nm == "rt_b_print_str") {
        "rt_b_print"
    } else if (nm == "rt_b_print_err_str") {
        "rt_b_print_err"
    } else {
        None
    }
}

/// Rewrite `call.rt` instructions `i..n-1` in block instruction vector `insts` for `xa-obj-wasm-unspec-print-mod`.
// local
fn xa_obj_wasm_unspec_insts(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let rep = if ((op == "call.rt") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_obj_wasm_unspec_name(xa_air_v_op_arg1(head(args)).to_string())
        } else {
            None
        };
        xa_obj_wasm_unspec_insts(insts, al_wrap((i + 1)), n, cons(
            if rep.is_none() {
                ins
            } else {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    cons(vec![sym("imm-sym"), rep], tail(args)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            },
            acc
        ))
    }
}

/// Rewrite `tailcall.rt` terminators and block instructions `bi..nb-1` in `blks` for `xa-obj-wasm-unspec-print-mod`.
// local
fn xa_obj_wasm_unspec_blks(blks: Val, bi: Val, nb: Val, acc: Val) -> Val {
    if (bi >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let t0 = xa_air_blk_term(b);
        let top = (if t0.is_none() { "" } else { xa_air_term_op(t0).to_string() });
        let targs = (if t0.is_none() { None } else { xa_air_term_args(t0) });
        let trep = if ((top == "tailcall.rt") && pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            xa_obj_wasm_unspec_name(xa_air_v_op_arg1(head(targs)).to_string())
        } else {
            None
        };
        let t1 = if trep.is_none() {
            t0
        } else {
            xa_air_mk_term(
                top,
                cons(vec![sym("imm-sym"), trep], tail(targs)),
                xa_air_term_src(t0),
                xa_air_term_attrs(t0)
            )
        };
        xa_obj_wasm_unspec_blks(blks, al_wrap((bi + 1)), nb, cons(
            xa_air_mk_blk(
                xa_air_blk_id(b),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_obj_wasm_unspec_insts(insts, 0, xa_air_v_ninsts(insts), None),
                t1,
                xa_air_blk_attrs(b)
            ),
            acc
        ))
    }
}

/// Apply `xa-obj-wasm-unspec-blks` across all functions in `fns`.
// local
fn xa_obj_wasm_unspec_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let f = head(fns);
        let blks = xa_air_fn_blocks(f);
        xa_obj_wasm_unspec_fns(tail(fns), cons(
            xa_air_mk_fn(
                xa_air_fn_name(f),
                xa_air_fn_params(f),
                xa_air_fn_rets(f),
                xa_air_fn_effects(f),
                xa_air_fn_caps(f),
                xa_obj_wasm_unspec_blks(blks, 0, xa_air_v_nblks(blks), None),
                xa_air_fn_valtbl(f),
                xa_air_fn_valord(f),
                xa_air_fn_blkidx(f),
                xa_air_fn_attrs(f)
            ),
            acc
        ))
    }
}

/// Restore `rt_b_print`/`rt_b_print_err` names in lowered `lmod` for wasm32 so Wasm diet specializes them inline.
// local
fn xa_obj_wasm_unspec_print_mod(lmod: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_obj_wasm_unspec_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )
}

/// True when a wasm32 descriptor carries --wasm-no-simd (or the --wasm-embedded preset) in its slot-8 option map.
pub fn xa_obj_wasm_no_simd_p(td: Val) -> Val {
    let wo = nth(8, td);
    if (!wo.is_none()) {
        (if al_truthy(&(xa_tgt_wasm_p(td))) { (!wo.get("no-simd").is_none()) } else { None })
    } else {
        None
    }
}

/// True when a wasm32 descriptor carries --wasm-compact in its slot-8 option map.
pub fn xa_obj_wasm_compact_p(td: Val) -> Val {
    let wo = nth(8, td);
    if (!wo.is_none()) {
        (if al_truthy(&(xa_tgt_wasm_p(td))) { (!wo.get("compact").is_none()) } else { None })
    } else {
        None
    }
}

/// Prepend function attribute `attr` onto every user function of `hmod` (preserving order).
pub fn xa_obj_add_fn_attr_mod(hmod: Val, attr: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(hmod),
        xa_air_mod_data(hmod),
        xa_obj_add_fn_attr_fns(xa_air_mod_funcs(hmod), attr, None),
        xa_air_mod_attrs(hmod)
    )
}

/// `xa-obj-add-fn-attr-mod` over a function list, preserving order.
pub fn xa_obj_add_fn_attr_fns(fns: Val, attr: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let f = head(fns);
        xa_obj_add_fn_attr_fns(tail(fns), attr, cons(
            xa_air_mk_fn(
                xa_air_fn_name(f),
                xa_air_fn_params(f),
                xa_air_fn_rets(f),
                xa_air_fn_effects(f),
                xa_air_fn_caps(f),
                xa_air_fn_blocks(f),
                xa_air_fn_valtbl(f),
                xa_air_fn_valord(f),
                xa_air_fn_blkidx(f),
                cons(attr, xa_air_fn_attrs(f))
            ),
            acc
        ))
    }
}

/// Mark every user function `no-loop-vec` (the attribute of a `'no-vec` definition), so the AIR-L loop vectorizer
/// keeps --wasm-no-simd loops scalar instead of emitting v.* ops the backend would reject.
pub fn xa_obj_no_loop_vec_mod(hmod: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(hmod),
        xa_air_mod_data(hmod),
        xa_obj_no_loop_vec_fns(xa_air_mod_funcs(hmod), None),
        xa_air_mod_attrs(hmod)
    )
}

/// xa-obj-no-loop-vec-mod over a function list, preserving order.
pub fn xa_obj_no_loop_vec_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let f = head(fns);
        xa_obj_no_loop_vec_fns(tail(fns), cons(
            xa_air_mk_fn(
                xa_air_fn_name(f),
                xa_air_fn_params(f),
                xa_air_fn_rets(f),
                xa_air_fn_effects(f),
                xa_air_fn_caps(f),
                xa_air_fn_blocks(f),
                xa_air_fn_valtbl(f),
                xa_air_fn_valord(f),
                xa_air_fn_blkidx(f),
                cons("no-loop-vec", xa_air_fn_attrs(f))
            ),
            acc
        ))
    }
}

/// Test hook (`--call xa-obj-wasm-nosimd-check-cli -- IN.air`): compile every function of the AIR-L module in IN.air
/// with the wasm32 backend under --wasm-no-simd, so an explicit SIMD op or a v128 value must fail closed.
// !caps: (!io !fs-ro)
pub fn xa_obj_wasm_nosimd_check_cli() -> Val {
    let pr = xa_air_parse_mod(head(xa_std_parse_lisp(read_file(head(xa_obj_cli_after_dd(sys_argv()))))));
    let m = (if al_truthy(&(xa_air_err_p(pr))) { panic!("{}", tail(pr)) } else { tail(pr) });
    let mc = map_put(map_put(map_put(HashMap::new(), "nogc", HashMap::new()), "fns", HashMap::new()), "wo", map_put(HashMap::new(), "no-simd", true));
    xa_be_wasm_compile_fns(xa_air_mod_funcs(m), None, None, true, mc, None);
    print("wasm32 --wasm-no-simd: compiled without SIMD");
    0
}

/// Dispatch object backend emission by ISA in tail position so `prep` drops before serialization completes.
// !caps: (!fs-ro !exec !try)
pub fn xa_obj_finish_isa(prep: Val, td: Val, lib_p: Val, pfx: Val, minos: Val, sdk: Val, nursery_bytes: Val, check_p: Val, shk: Val) -> Val {
    let isa = xa_tgt_isa(td);
    if (isa == "x86-64") {
        xa_obj_finish_x64(nth(0, prep), nth(1, prep), nth(2, prep), nth(3, prep), nth(4, prep), lib_p, pfx, nth(5, prep), nth(6, prep), td, nursery_bytes, check_p)
    } else if (isa == "aarch64") {
        xa_obj_finish_a64(nth(0, prep), nth(1, prep), nth(2, prep), nth(3, prep), nth(4, prep), lib_p, pfx, minos, sdk, nth(5, prep), nth(6, prep), td, nursery_bytes, check_p)
    } else if (isa == "wasm32") {
        xa_be_wasm_compile_mod_opts_v(
            nth(0, prep),
            nth(1, prep),
            nth(2, prep),
            nth(3, prep),
            nth(4, prep),
            lib_p,
            pfx,
            nth(5, prep),
            nth(6, prep),
            td,
            nursery_bytes,
            shk,
            check_p
        )
    } else {
        panic!("{}", concat("xa-compile-air-obj: unsupported target ISA: ", isa.to_string()));
    }
}

/// `xa-compile-air-obj-opts` with `allow-stash` (`--eval-host`): admits the host actor stash ops for the trusted
/// evaluator, the object-build twin of `xa-compile-air-m4b-elf-eval` (native macOS `build/alien-eval`).
// !caps: (!io !fs !exec !try !jit)
pub fn xa_compile_air_obj_opts_stash(forms: Val, tgt_desc: Val, out_obj_path: Val, lib_p: Val, lib_pfx: Val, hdr_path: Val, modmap_path: Val, minos: Val, sdk: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val, nursery_bytes: Val, allow_stash: Val) -> Val {
    xa_compile_air_obj_opts_ir(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, allow_stash, None)
}

/// Materialize and verify user AIR before dispatching to the checked native object backend.
// !caps: (!io !fs !exec !try !jit)
pub fn xa_compile_air_obj_opts_ir(forms: Val, tgt_desc: Val, out_obj_path: Val, lib_p: Val, lib_pfx: Val, hdr_path: Val, modmap_path: Val, minos: Val, sdk: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val, nursery_bytes: Val, allow_stash: Val, check_p: Val) -> Val {
    xa_compile_air_obj_opts_ir_fpc(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, allow_stash, check_p, None)
}

/// Fail closed when an object, header, or modulemap output path already exists as a symlink, FIFO, directory, or device.
// local
// !caps: (!fs-ro !try)
fn xa_obj_check_out_path_safe(path: Val, label: Val) -> Val {
    let r = xa_try(
        (|| {
            sys_lstat(path)
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) &&
        pairp(al_at(r, 1)) &&
        (!((nth(2, al_at(r, 1)) & 61440) == 32768))) {
        panic!("{}", concat("Security error: refusing symlink or non-regular ", concat(label, concat(" path: ", path))));
    } else {
        true
    }
}

/// `xa-compile-air-obj-opts-ir` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil`).
// !caps: (!io !fs !exec !try !jit)
pub fn xa_compile_air_obj_opts_ir_fpc(forms: Val, tgt_desc: Val, out_obj_path: Val, lib_p: Val, lib_pfx: Val, hdr_path: Val, modmap_path: Val, minos: Val, sdk: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val, nursery_bytes: Val, allow_stash: Val, check_p: Val, fp_contract: Val) -> Val {
    let td = (if stringp(tgt_desc) { xa_tgt_lookup(tgt_desc) } else { tgt_desc });
    let _tchk = if td.is_none() {
        panic!("{}", concat("Target error: unknown target: ", tgt_desc.to_string()))
    } else {
        true
    };
    let _ichk = if (al_truthy(&(xa_tgt_ios_p(td))) && (!al_truthy(&(lib_p)))) {
        panic!("{}", concat("Target error: ", concat(xa_tgt_name(td), " requires --lib (iOS targets are library-only)")))
    } else {
        true
    };
    let has_hdr = (stringp(hdr_path) && (hdr_path.len() > 0));
    let has_mm = (stringp(modmap_path) && (modmap_path.len() > 0));
    let _mchk = if (al_truthy(&(has_mm)) && (!al_truthy(&(has_hdr)))) {
        panic!("{}", "Target error: --emit-modulemap requires --emit-header <path>")
    } else {
        true
    };
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    let prep = xa_obj_prep_lmod_fpc(forms, td, lib_p, pfx, minos, sdk, caps_str, shk, o2, contracts, tc_mode, allow_stash, fp_contract);
    let ffi = (if al_truthy(&(has_hdr)) { cons(nth(5, prep), nth(6, prep)) } else { None });
    let fs_p = xa_air_v_has_attr_p(xa_air_mod_attrs(nth(1, prep)), "freestanding");
    let has_eb = (if al_truthy(&(xa_ffi_tgt_has_eb_host_p(td))) { (!al_truthy(&(fs_p))) } else { None });
    let _verify = (if al_truthy(&(check_p)) { xa_air_m4b_verify_user(nth(1, prep)) } else { true });
    let obj_bytes = xa_obj_finish_isa(prep, td, lib_p, pfx, minos, sdk, nursery_bytes, check_p, shk);
    let hdr_text = if al_truthy(&(has_hdr)) {
        xa_ffi_emit_header_for_tgt_opts(head(ffi), tail(ffi), pfx, td, has_eb)
    } else {
        None
    };
    let mm_text = if al_truthy(&(has_mm)) {
        xa_ffi_emit_modulemap(
            xa_obj_modmap_name(pfx, hdr_path),
            xa_obj_modmap_hdr_ref(modmap_path, hdr_path, xa_obj_safe_cwd())
        )
    } else {
        None
    };
    if al_truthy(&(has_hdr)) {
        xa_obj_check_out_path_safe(hdr_path, "--emit-header");
    } else {
        true;
    }
    if al_truthy(&(has_mm)) {
        xa_obj_check_out_path_safe(modmap_path, "--emit-modulemap");
    } else {
        true;
    }
    xa_obj_check_out_path_safe(out_obj_path, "--out-obj");
    if al_truthy(&(has_hdr)) {
        write_file(hdr_path, hdr_text);
    }
    if al_truthy(&(has_mm)) {
        write_file(modmap_path, mm_text);
    }
    xa_obj_write_file(out_obj_path, obj_bytes);
    out_obj_path
}

/// End-to-end multi-target object compiler: frontend -> FFI validation -> optional C99 header -> AIR-L -> live RT -> .o/.obj/.wasm.
// !caps: (!io !fs !exec !try !jit)
pub fn xa_compile_air_obj(forms: Val, tgt_desc: Val, out_obj_path: Val, lib_p: Val, lib_pfx: Val, hdr_path: Val, minos: Val, sdk: Val, caps_str: Val, shk: Val, o2: Val, contracts: Val, tc_mode: Val) -> Val {
    xa_compile_air_obj_opts(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, None, minos, sdk, caps_str, shk, o2, contracts, tc_mode, 4194304)
}

/// Skip argv tokens up to and including the first "--" delimiter.
pub fn xa_obj_cli_after_dd(av: Val) -> Val {
    if av.is_none() {
        None
    } else if (head(av) == "--") {
        tail(av)
    } else {
        xa_obj_cli_after_dd(tail(av))
    }
}

/// Match the ELF/XAO verification flag only in the first slot after the real option delimiter.
// local
fn xa_cli_verify_ir_loop(av: Val) -> Val {
    if av.is_none() {
        None
    } else {
        let a = head(av);
        let rest = tail(av);
        if (a == "--") {
            (pairp(rest) && (head(rest) == "--verify-ir"))
        } else if al_truthy(&(xa_cli_val_flag_p(a))) {
            if pairp(rest) {
                xa_cli_verify_ir_loop(tail(rest))
            } else {
                None
            }
        } else {
            xa_cli_verify_ir_loop(rest)
        }
    }
}

/// Read the opt-in driver flag, returning nil in Stage-0 where sys-argv is unavailable.
/// Also serves as the CLI capability probe, so older compilers cannot silently skip verification.
// !caps: (!io !try)
pub fn xa_cli_verify_ir_p() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
        xa_cli_verify_ir_loop(tail(al_at(r, 1)))
    } else {
        None
    }
}

/// Split a newline-delimited manifest string into trimmed non-empty file path lines.
pub fn xa_obj_split_lines_loop(s: Val, i: Val, n: Val, cur: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse((if (cur.len() > 0) { cons(cur, acc) } else { acc }))
    } else {
        let c = al_at(s, i);
        if ((c == 10) || (c == 13)) {
            xa_obj_split_lines_loop(s, al_wrap((i + 1)), n, "", (if (cur.len() > 0) { cons(cur, acc) } else { acc }))
        } else {
            xa_obj_split_lines_loop(s, al_wrap((i + 1)), n, concat(cur, (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), acc)
        }
    }
}

/// Parse all .aln source files listed in paths and concatenate their S-expression forms in order.
// !caps: !fs-ro
pub fn xa_obj_read_forms_loop(paths: Val, acc: Val) -> Val {
    if paths.is_none() {
        reverse(acc)
    } else {
        let src = read_file(head(paths));
        let fs = xa_std_parse_lisp(src);
        xa_obj_read_forms_loop(tail(paths), xa_rev_prepend(fs, acc))
    }
}

/// Parse --call xa-compile-air-obj-cli -- ... argv into an options map (accepts nil opts as an empty map).
pub fn xa_obj_cli_parse(av: Val, opts: Val) -> Val {
    let opts_2 = (if opts.is_none() { HashMap::new() } else { opts });
    if av.is_none() {
        opts_2
    } else {
        let a = head(av);
        let rest = tail(av);
        if (a == "--target") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "target", head(rest)))
        } else if (a == "--out-obj") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "out-obj", head(rest)))
        } else if (a == "--gc-size") {
            if rest.is_none() {
                panic!("{}", "xa-compile-air-obj-cli: missing --gc-size value");
            } else {
                xa_obj_cli_parse(tail(rest), map_put(opts_2, "gc-size", head(rest)))
            }
        } else if (a == "--lib") {
            xa_obj_cli_parse(rest, map_put(opts_2, "lib", true))
        } else if (a == "--freestanding") {
            xa_obj_cli_parse(rest, map_put(opts_2, "freestanding", true))
        } else if (a == "--lib-prefix") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "lib-prefix", head(rest)))
        } else if (a == "--lib-tc") {
            let v = (if rest.is_none() { "" } else { head(rest) });
            if ((v == "gs") || (v == "r15")) {
                xa_obj_cli_parse(tail(rest), map_put(opts_2, "lib-tc", v))
            } else {
                panic!("{}", concat("xa-compile-air-obj-cli: invalid --lib-tc value: ", v, " (expected gs or r15)"));
            }
        } else if ((a.len() > 9) &&
            ((&a[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "--lib-tc=")) {
            let v = (&a[9..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if ((v == "gs") || (v == "r15")) {
                xa_obj_cli_parse(rest, map_put(opts_2, "lib-tc", v))
            } else {
                panic!("{}", concat("xa-compile-air-obj-cli: invalid --lib-tc value: ", v, " (expected gs or r15)"));
            }
        } else if (a == "--emit-header") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "emit-header", head(rest)))
        } else if (a == "--emit-modulemap") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "emit-modulemap", head(rest)))
        } else if (a == "--minos") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "minos", head(rest)))
        } else if (a == "--sdk-version") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "sdk-version", head(rest)))
        } else if (a == "-O0") {
            xa_obj_cli_parse(rest, map_put(opts_2, "o2", sym("o0")))
        } else if (a == "-O1") {
            xa_obj_cli_parse(rest, map_put(opts_2, "o2", None))
        } else if (a == "-O2") {
            xa_obj_cli_parse(rest, map_put(opts_2, "o2", true))
        } else if (a == "-Os") {
            xa_obj_cli_parse(rest, map_put(opts_2, "o2", sym("size")))
        } else if (a == "--caps") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "caps", head(rest)))
        } else if (a == "--no-typecheck") {
            xa_obj_cli_parse(rest, map_put(opts_2, "tc", true))
        } else if (a == "--strict-types") {
            xa_obj_cli_parse(rest, map_put(opts_2, "tc", sym("strict")))
        } else if (a == "--strict-c-abi") {
            xa_obj_cli_parse(rest, map_put(opts_2, "strict-c-abi", true))
        } else if (a == "--win64-leaf-tier2") {
            xa_obj_cli_parse(rest, map_put(opts_2, "win64-leaf-tier2", true))
        } else if (a == "--shake") {
            xa_obj_cli_parse(rest, map_put(opts_2, "shake", true))
        } else if (a == "--no-shake") {
            xa_obj_cli_parse(rest, map_put(opts_2, "shake", None))
        } else if (a == "--check-contracts") {
            xa_obj_cli_parse(rest, map_put(opts_2, "contracts", true))
        } else if (a == "--verify-ir") {
            xa_obj_cli_parse(rest, map_put(opts_2, "verify-ir", true))
        } else if ((a == "--fp-contract=fast") || (a == "--fp-contract=off")) {
            xa_obj_cli_parse(rest, map_put(opts_2, "fp-contract", (&a[14..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
        } else if (a == "--eval-host") {
            xa_obj_cli_parse(rest, map_put(opts_2, "eval-host", true))
        } else if ((a == "--a64-lse") || (a == "--no-a64-lse")) {
            xa_obj_cli_parse(rest, map_put(opts_2, "a64-lse", (a == "--a64-lse")))
        } else if ((a == "--a64-dotprod") || (a == "--no-a64-dotprod")) {
            xa_obj_cli_parse(rest, opts_2)
        } else if (a == "--file") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "file", head(rest)))
        } else if (a == "--aln-manifest") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "manifest", head(rest)))
        } else if (a == "--mod-cache") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "mod-cache", head(rest)))
        } else if (a == "--mod-cache-comp-fp") {
            xa_obj_cli_parse(tail(rest), map_put(opts_2, "mod-cache-comp-fp", head(rest)))
        } else if ((a.len() > 7) &&
            ((&a[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "--wasm-")) {
            xa_obj_cli_wasm_opt(a, rest, opts_2)
        } else {
            xa_dwarf_obj_cli_opt(a, rest, opts_2)
        }
    }
}

/// Return the value of option `k` parsed by `xa-obj-cli-parse` over argv list `av`.
pub fn xa_obj_cli_parse_get(av: Val, k: Val) -> Val {
    (xa_obj_cli_parse(av, None)).get(k)
}

/// Parse a plain decimal wasm32 page count in 1..65536, failing closed on any non-digit or out-of-range value.
pub fn xa_obj_cli_wasm_pages(raw: Val, flag: Val) -> Val {
    let n = if ((raw.len() == 0) || (raw.len() > 5) || (!(string_find(raw, ":", 0) == -1))) {
        None
    } else {
        xa_parse_uint_until(concat(raw, ":"), 0, al_wrap((raw.len() + 1)), 58, 0, None)
    };
    if (n.is_none() || (n < 1) || (n > 65536)) {
        panic!("{}", concat(flag, " expects a page count from 1 to 65536, got: ", raw));
    } else {
        n
    }
}

/// Parse a decimal KiB stack size in 128..16384 for `--wasm-stack-size`.
pub fn xa_obj_cli_wasm_stack_kib(raw: Val, flag: Val) -> Val {
    let n = if ((raw.len() == 0) || (raw.len() > 10) || (!(string_find(raw, ":", 0) == -1))) {
        None
    } else {
        xa_parse_uint_until(concat(raw, ":"), 0, al_wrap((raw.len() + 1)), 58, 0, None)
    };
    if (n.is_none() || (n < 128) || (n > 16384)) {
        panic!("{}", concat(flag, " expects a KiB stack size from 128 to 16384, got: ", raw));
    } else {
        n
    }
}

/// Parse one opt-in wasm32 flag into the "wasm" option map: --wasm-no-eh, --wasm-no-simd, --wasm-no-tail-call,
/// --wasm-compact, --wasm-strip, --wasm-import-memory, --wasm-min-pages <1..65536>, --wasm-max-pages <1..65536>,
/// --wasm-stack-size <128..16384>, and the --wasm-embedded preset (all five embedded flags, minimal pages unless set).
pub fn xa_obj_cli_wasm_opt(a: Val, rest: Val, opts: Val) -> Val {
    let wo = {
        let m = opts.get("wasm");
        if m.is_none() {
            HashMap::new()
        } else {
            m
        }
    };
    let k = (&a[7..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if ((k == "min-pages") || (k == "max-pages")) {
        let raw = (if rest.is_none() { "" } else { head(rest) });
        let n = xa_obj_cli_wasm_pages(raw, a);
        xa_obj_cli_parse(tail(rest), map_put(opts, "wasm", map_put(wo, k, n)))
    } else if (k == "stack-size") {
        let raw = (if rest.is_none() { "" } else { head(rest) });
        let n = xa_obj_cli_wasm_stack_kib(raw, a);
        xa_obj_cli_parse(tail(rest), map_put(opts, "wasm", map_put(wo, "stack-kib", n)))
    } else if (k == "embedded") {
        xa_obj_cli_parse(rest, map_put(opts, "wasm", map_put(map_put(map_put(map_put(map_put(map_put(wo, "min-pages", {
            let n = wo.get("min-pages");
            if n.is_none() {
                1
            } else {
                n
            }
        }), "no-eh", true), "no-simd", true), "no-tail-call", true), "compact", true), "strip", true)))
    } else if ((k == "no-eh") ||
        (k == "no-simd") ||
        (k == "no-tail-call") ||
        (k == "compact") ||
        (k == "strip") ||
        (k == "import-memory")) {
        xa_obj_cli_parse(rest, map_put(opts, "wasm", map_put(wo, k, true)))
    } else {
        panic!("{}", concat("xa-compile-air-obj-cli: unknown option: ", a));
    }
}

/// Validate the decimal size and apply the native startup minimum and page rounding.
pub fn xa_obj_main_nursery_bytes(raw: Val) -> Val {
    if raw.is_none() {
        4194304
    } else {
        let n = raw.len();
        let s = (if (n <= 18) { concat(raw, ":") } else { ":" });
        let v = xa_parse_uint_until(s, 0, s.len(), 58, 0, None);
        if (v.is_none() || (v > 4294967296) || (!(string_find(raw, ":", 0) == -1))) {
            panic!("{}", "--gc-size expects a decimal integer from 0 to 4294967296");
        } else {
            let bounded = (if (v < 65536) { 65536 } else { (if (v > 1073741824) { 1073741824 } else { v }) });
            (al_wrap((bounded + 4095)) & -4096)
        }
    }
}

/// Target-aware --gc-size nursery for an object's process entry point: xa-obj-main-nursery-bytes, rounded up to the
/// 16 KiB page of Apple Silicon (Darwin / iOS arm64) so the nursery ends on a page boundary there (the 1 GiB cap and
/// the 4 MiB default are already 16 KiB multiples).
pub fn xa_obj_main_nursery_bytes_td(raw: Val, td: Val) -> Val {
    let nb = xa_obj_main_nursery_bytes(raw);
    if (pairp(td) && al_truthy(&(xa_tgt_apple_p(td)))) {
        (al_wrap((nb + 16383)) & -16384)
    } else {
        nb
    }
}

/// 0-arg CLI entrypoint invoked via `alien-compiler --call xa-compile-air-obj-cli -- ...`.
/// Routes freestanding `*-none` targets directly to `xa-fs-compile-cli` before hosted `--out-obj` checks.
// !caps: (!io !fs !exec !try !jit)
pub fn xa_compile_air_obj_cli() -> Val {
    let av = xa_obj_cli_after_dd(sys_argv());
    if al_truthy(&(xa_fs_argv_freestanding_p(av))) {
        xa_fs_compile_cli(av)
    } else {
        xa_compile_air_obj_cli_hosted(av)
    }
}

/// Return target descriptor td with decoupled tc-r15 enabled (denies !jit via bitwise OR `fxor`; preserves OS name and trailing slots).
pub fn xa_tgt_with_tc_r15(td: Val) -> Val {
    if (td.is_none() || al_truthy(&(xa_tgt_tc_r15_p(td)))) {
        td
    } else {
        xa_append_fast(
            vec![
                nth(0, td),
                nth(1, td),
                nth(2, td),
                nth(3, td),
                nth(4, td),
                nth(5, td),
                (nth(6, td) | xa_air_cap_bit("jit")),
                cons("tc-r15", nth(7, td))
            ],
            tail(tail(tail(tail(tail(tail(tail(tail(td))))))))
        )
    }
}

/// Return target descriptor td with the Win64 Tier-2 leaf opt-in tag on its implementation chain (slot 7), keeping
/// every other slot (Section 7.7 of docs/ALIEN-LEAF-CABI-DESIGN.md).
pub fn xa_tgt_with_win64_leaf_tier2(td: Val) -> Val {
    if (td.is_none() || al_truthy(&(xa_tgt_impl_has_p(nth(7, td), "win64-leaf-tier2")))) {
        td
    } else {
        xa_append_fast(
            vec![
                nth(0, td),
                nth(1, td),
                nth(2, td),
                nth(3, td),
                nth(4, td),
                nth(5, td),
                nth(6, td),
                cons("win64-leaf-tier2", nth(7, td))
            ],
            tail(tail(tail(tail(tail(tail(tail(tail(td))))))))
        )
    }
}

/// Hosted `xa-compile-air-obj-cli` driver body for non-freestanding targets.
// local
// !caps: (!io !fs !exec !try !jit)
fn xa_compile_air_obj_cli_hosted(av: Val) -> Val {
    xa_compile_air_obj_cli_opts(xa_obj_cli_parse(av, xa_obj_cli_hosted_defaults()))
}

pub fn xa_obj_cli_hosted_defaults() -> Val {
    map_put(map_put(map_put(map_put(HashMap::new(), "target", "x86-64-linux"), "caps", "all"), "shake", true), "lib-prefix", "")
}

/// Hosted object CLI over a parsed options map (also run by the harness-only Test #12 Apple negative control).
// !caps: (!io !fs !exec !try !jit)
pub fn xa_compile_air_obj_cli_opts(opts: Val) -> Val {
    let out_obj = opts.get("out-obj");
    let _ochk = if (stringp(out_obj) && (out_obj.len() > 0)) {
        true
    } else {
        panic!("{}", "xa-compile-air-obj-cli: missing --out-obj <path.o>")
    };
    let man = opts.get("manifest");
    let fpath = opts.get("file");
    let paths = (if (stringp(man) && (man.len() > 0)) { xa_obj_split_lines_loop(read_file(man), 0, read_file(man).len(), "", None) } else { (if (stringp(fpath) && (fpath.len() > 0)) { vec![fpath] } else { panic!("{}", "xa-compile-air-obj-cli: missing --file or --aln-manifest") }) });
    let td0 = xa_tgt_lookup(opts.get("target"));
    let wo = opts.get("wasm");
    let _wchk = if (wo.is_none() || (pairp(td0) && al_truthy(&(xa_tgt_wasm_p(td0))))) {
        true
    } else {
        panic!("{}", concat("Target error: --wasm-* flags require a wasm32 target, got ", opts.get("target").to_string()))
    };
    let _ichk = if ((!wo.is_none()) && al_truthy(&(wo.get("import-memory"))) && al_truthy(&(xa_tgt_wasi_p(td0)))) {
        panic!("{}", "Target error: --wasm-import-memory requires wasm32-web (wasm32-unknown-unknown), not wasm32-wasi")
    } else {
        true
    };
    let _mchk = if ((!wo.is_none()) && numberp(wo.get("min-pages"))) {
        {
            let mn = wo.get("min-pages");
            let mx = {
                let m = wo.get("max-pages");
                if numberp(m) {
                    m
                } else {
                    xa_be_wasm_max_pages()
                }
            };
            if (mn > mx) {
                panic!("{}", concat("--wasm-min-pages (", mn.to_string(), ") exceeds --wasm-max-pages (", mx.to_string(), ")"));
            } else {
                true
            }
        }
    } else {
        true
    };
    let tname = xa_tgt_name(td0);
    let lib_p = (!opts.get("lib").is_none());
    let fs_p = (!opts.get("freestanding").is_none());
    let lib_tc = opts.get("lib-tc");
    let _ltchk = (if lib_tc.is_none() { true } else { (if (!al_truthy(&(lib_p))) { panic!("{}", "Target error: --lib-tc requires --lib") } else { (if (!(tname == "x86-64-linux")) { panic!("{}", concat("Target error: --lib-tc is only supported on x86-64-linux --lib, got ", tname.to_string())) } else { (if al_truthy(&(fs_p)) { panic!("{}", "Target error: --lib-tc cannot be combined with --freestanding") } else { true }) }) }) });
    let w64t2 = opts.get("win64-leaf-tier2");
    let _w64chk = if (al_truthy(&(w64t2)) && (!(al_truthy(&(lib_p)) && (tname == "x86-64-pc-windows-msvc")))) {
        panic!("{}", "Target error: --win64-leaf-tier2 requires --lib on x86-64-pc-windows-msvc")
    } else {
        true
    };
    let td0b = (if (lib_tc == "r15") { xa_tgt_with_tc_r15(td0) } else { (if al_truthy(&(w64t2)) { xa_tgt_with_win64_leaf_tier2(td0) } else { td0 }) });
    let adbg = (if opts.get("debug-comp-dir").is_none() { None } else { (if (al_truthy(&(xa_tgt_apple_p(td0b))) ||
        al_truthy(&(xa_tgt_android_p(td0b))) ||
        al_truthy(&(xa_tgt_coff_p(td0b))) ||
        (tname == "x86-64-linux") ||
        (tname == "aarch64-linux")) { {
        let d0 = xa_dwarf_obj_cli_dbg(opts);
        append(d0, vec![xa_dws_ctx(nth(1, d0))])
    } } else { None }) });
    let wdbg = if (al_truthy(&(xa_tgt_wasm_p(td0b))) && (!opts.get("debug-comp-dir").is_none())) {
        xa_dwarf_obj_cli_dbg(opts)
    } else {
        None
    };
    let wo1 = if wdbg.is_none() {
        wo
    } else {
        map_put((if wo.is_none() { HashMap::new() } else { wo }), "dbg", wdbg)
    };
    let td = (if (!wo1.is_none()) { xa_append_fast(td0b, vec![wo1]) } else { (if (!adbg.is_none()) { xa_obj_leaf_twin_td(xa_append_fast(td0b, vec![adbg]), opts) } else { xa_obj_leaf_twin_td(td0b, opts) }) });
    let _fchk = if ((!al_truthy(&(fs_p))) ||
            (al_truthy(&(lib_p)) &&
                wo.is_none() &&
                ((tname == "x86-64-linux") || (tname == "aarch64-linux")))) {
        true
    } else {
        panic!("{}", concat("Target error: --freestanding requires --lib on x86-64-linux or aarch64-linux, got ", tname.to_string()))
    };
    let lib_pfx = opts.get("lib-prefix");
    let hdr = opts.get("emit-header");
    let modmap = opts.get("emit-modulemap");
    let minos = opts.get("minos");
    let sdk = opts.get("sdk-version");
    let caps = opts.get("caps");
    let shk = (!opts.get("shake").is_none());
    let o2 = (if al_truthy(&(fs_p)) { cons(sym("fs"), opts.get("o2")) } else { opts.get("o2") });
    let contracts = (!opts.get("contracts").is_none());
    let tc_mode = opts.get("tc");
    let gcsz = if (opts.get("gc-size").is_none() && (!wo.is_none()) && al_truthy(&(wo.get("compact")))) {
        "65536"
    } else {
        opts.get("gc-size")
    };
    let nursery_bytes = xa_obj_main_nursery_bytes_td(gcsz, td);
    let mc_dir = opts.get("mod-cache");
    let mc_fp = opts.get("mod-cache-comp-fp");
    let forms = if (stringp(mc_dir) &&
            (mc_dir.len() > 0) &&
            al_truthy(&(xa_mc_valid_fp_p(mc_fp))) &&
            al_truthy(&(xa_mc_dir_safe_p(mc_dir)))) {
        xa_modcache_read_forms_loop(mc_dir, mc_fp, paths, None)
    } else {
        xa_obj_read_forms_loop(paths, None)
    };
    xa_compile_air_obj_opts_ir_fpc(forms, td, out_obj, lib_p, lib_pfx, hdr, modmap, minos, sdk, caps, shk, o2, contracts, tc_mode, nursery_bytes, opts.get("eval-host"), opts.get("verify-ir"), opts.get("fp-contract"));
    if (al_truthy(&(xa_tgt_coff_p(td0))) || al_truthy(&(xa_tgt_wasm_p(td0)))) {
        0
    } else {
        xa_dwarf_obj_cli_post(opts, out_obj)
    }
}

/// Lowercase names of the functions an embedded-stdlib form list defines (the `(__xa_std_begin)` region that
/// `xa-prep-std-forms` prepends), so the macro scratch shake can tell stdlib definitions from user roots.
pub fn xa_umac_std_def_names(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = head(forms);
        let nm = if (pairp(f) &&
                symbolp(head(f)) &&
                pairp(tail(f)) &&
                al_truthy(&({
                    let hn = string_downcase(head(f).to_string());
                    ((hn == "def") || ((hn == "defun") || ((hn == "def-") || (hn == "defun-local"))))
                }))) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        xa_umac_std_def_names(tail(forms), (if ((!nm.is_none()) && symbolp(nm)) { xa_sb_put(nm.to_string(), true, acc) } else { acc }))
    }
}

/// Reachability roots of a macro scratch module: every function not defined by the embedded stdlib, in order.
pub fn xa_umac_scratch_roots(names: Val, stdset: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_umac_scratch_roots(tail(names), stdset, (if al_truthy(&(xa_sb_has_p(head(names), stdset))) { acc } else { cons(head(names), acc) }))
    }
}

/// The defmacro expander's one-shot scratch sandbox (`xa-macro-scratch-caps`) compiles only what the walker and the
/// user macros reach: every non-stdlib function stays a root, plus the variadic `apply` guard and the AIR hook-mask
/// roots. The host runtime serves the runtime-to-stdlib hooks (`format-sexp`, `parse-lisp`, ...) from its own copies,
/// so unreferenced embedded-stdlib functions skip lowering, verification and codegen.
pub fn xa_umac_scratch_shake(mod_: Val, uforms: Val, stdforms: Val) -> Val {
    let stdset = xa_umac_std_def_names(stdforms, None);
    let hooks = cons(
        "xa-std-proper-list-p",
        xa_air_std_roots(true, xa_air_needed_hook_mask(uforms, None, None), xa_cmod_trace_fn(mod_))
    );
    let r0 = xa_shake_seed_names(hooks, xa_cmod_xcmfuns(mod_), None, None);
    xa_shake_mod_finish(mod_, xa_umac_scratch_roots(xa_cmod_xcmfunord(mod_), stdset, None), r0)
}

/// Fail-closed rejection for `xa-expand-module-private-macros-source`: callers treat any error (a non-zero exit) as
/// "fall back to whole-bundle expansion", so every unsupported or unprovable shape raises this one prefixed error.
pub fn xa_mpm_reject(why: Val) -> Val {
    panic!("{}", concat("NOT_PRIVATE_MODULE: ", why));
}

/// Lowercase head name of a list form, or "" for anything that is not a pair headed by a non-nil symbol.
pub fn xa_mpm_head(f: Val) -> Val {
    if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
        string_downcase(head(f).to_string())
    } else {
        ""
    }
}

/// Split a module body into `(headers . rest)`: `(import ...)` / `(export ...)` clauses and every other form, both in
/// source order; a nested `(module ...)` is rejected.
pub fn xa_mpm_split_body(body: Val, hdrs: Val, rest: Val) -> Val {
    if body.is_none() {
        cons(reverse(hdrs), reverse(rest))
    } else if pairp(body).is_none() {
        xa_mpm_reject("module body is not a proper list")
    } else {
        let f = head(body);
        let hn = xa_mpm_head(f);
        if (hn == "module") {
            xa_mpm_reject("nested (module ...) form")
        } else if ((hn == "import") || (hn == "export")) {
            xa_mpm_split_body(tail(body), cons(f, hdrs), rest)
        } else {
            xa_mpm_split_body(tail(body), hdrs, cons(f, rest))
        }
    }
}

/// AVL set of the lowercase names of the top-level `(defmacro name ...)` forms of a module body.
pub fn xa_mpm_macro_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if ((xa_mpm_head(f) == "defmacro") &&
            pairp(tail(f)) &&
            symbolp(nth(1, f)) &&
            (!((nth(1, f)).is_none()))) {
            xa_mpm_macro_names(tail(forms), xa_avl_put(string_downcase((nth(1, f)).to_string()), true, acc))
        } else {
            xa_mpm_macro_names(tail(forms), acc)
        }
    }
}

/// Check the symbols of one `(export ...)` clause: `*` or a defined macro name would export a macro (rejected).
pub fn xa_mpm_chk_export_syms(syms: Val, mset: Val) -> Val {
    if syms.is_none() {
        true
    } else if pairp(syms).is_none() {
        xa_mpm_reject("malformed (export ...) clause")
    } else {
        let s = head(syms);
        if (symbolp(s) && (!s.is_none()) && (s.to_string() == "*")) {
            xa_mpm_reject("(export *) may export a macro")
        } else if (symbolp(s) &&
            (!s.is_none()) &&
            (!((xa_avl_get(string_downcase(s.to_string()), mset)).is_none()))) {
            xa_mpm_reject(concat("exported defmacro ", string_downcase(s.to_string())))
        } else {
            xa_mpm_chk_export_syms(tail(syms), mset)
        }
    }
}

/// Validate the header clauses: no export may name a macro and every clause is a proper list naming its target;
/// imports are resolved (non-partially) against the supplied macro-free dependency modules.
pub fn xa_mpm_chk_headers(hdrs: Val, mset: Val) -> Val {
    if hdrs.is_none() {
        true
    } else {
        let f = head(hdrs);
        let hn = xa_mpm_head(f);
        if xa_proper_list_p(f).is_none() {
            xa_mpm_reject(concat("malformed (", concat(hn, " ...) clause")))
        } else if (hn == "export") {
            let _c = xa_mpm_chk_export_syms(tail(f), mset);
            xa_mpm_chk_headers(tail(hdrs), mset)
        } else if pairp(tail(f)).is_none() {
            xa_mpm_reject("malformed (import ...) clause")
        } else {
            xa_mpm_chk_headers(tail(hdrs), mset)
        }
    }
}

/// Exported names of the header `(export ...)` clauses, as an AVL set of lowercase strings.
pub fn xa_mpm_export_set(hdrs: Val, acc: Val) -> Val {
    if hdrs.is_none() {
        acc
    } else {
        let f = head(hdrs);
        if (xa_mpm_head(f) == "export") {
            xa_mpm_export_set(tail(hdrs), xa_mpm_put_syms(tail(f), acc))
        } else {
            xa_mpm_export_set(tail(hdrs), acc)
        }
    }
}

/// Add every non-nil symbol of a proper list to an AVL set of lowercase names.
pub fn xa_mpm_put_syms(syms: Val, acc: Val) -> Val {
    if pairp(syms).is_none() {
        acc
    } else {
        xa_mpm_put_syms(tail(syms), if (symbolp(head(syms)) && (!head(syms).is_none())) {
            xa_avl_put(string_downcase(head(syms).to_string()), true, acc)
        } else {
            acc
        })
    }
}

/// AVL set of the lowercase names every top-level def form of `forms` defines.
pub fn xa_mpm_def_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let nm = xa_umac_any_def_name(head(forms));
        xa_mpm_def_names(tail(forms), (if nm.is_none() { acc } else { xa_avl_put(nm, true, acc) }))
    }
}

/// Exported names defined before expansion that are missing afterwards (an exported helper must never be pruned).
pub fn xa_mpm_chk_exports_kept(names: Val, before: Val, after: Val) -> Val {
    if names.is_none() {
        true
    } else if ((!((xa_avl_get(head(names), before)).is_none())) && (xa_avl_get(head(names), after)).is_none()) {
        xa_mpm_reject(concat("expansion dropped exported definition ", head(names)))
    } else {
        xa_mpm_chk_exports_kept(tail(names), before, after)
    }
}

/// Reject any `(module ...)`, `(import ...)` or `(export ...)` form a macro expansion spliced into the module body.
pub fn xa_mpm_chk_no_decls(forms: Val) -> Val {
    if forms.is_none() {
        true
    } else {
        let hn = xa_mpm_head(head(forms));
        if ((hn == "module") || (hn == "import") || (hn == "export")) {
            xa_mpm_reject(concat("macro expansion emitted (", concat(hn, " ...)")))
        } else {
            xa_mpm_chk_no_decls(tail(forms))
        }
    }
}

/// Pre-expansion checks of an unflattened module body (the `xa-umac-prep-opts` checks minus flattening); returns
/// the first free gensym id.
pub fn xa_mpm_body_prep(body: Val) -> Val {
    let _chk = xa_check_no_internal_syms_only_opts(body, None);
    let _chkx = xa_umac_chk_no_xam_defs(body);
    let _clash = xa_umac_chk_fn_macro_clash(body, xa_umac_top_macro_names(body, None));
    let _tmc = xa_tr_chk_macro_collide(body, None);
    (xa_umac_max_mg_loop(vec![body], 0) + 1)
}

/// Post-expansion checks of the expanded module body (no spliced declarations, no internal ops), then dead private
/// macro-helper pruning.
pub fn xa_mpm_body_post(out0: Val, hset: Val) -> Val {
    let _dchk = xa_mpm_chk_no_decls(out0);
    let _ichk = xa_check_no_internal_ops_opts(out0, None);
    xa_umac_prune_dead_helpers(out0, hset)
}

/// Reference prep: the standard frontend's checks and full (non-partial) module flattening, so every import must
/// resolve to a supplied module; returns `(start-id . flattened-forms)`.
pub fn xa_mpm_flat_prep(forms: Val) -> Val {
    let _chk = xa_check_no_internal_syms_only_opts(forms, None);
    let _chkx = xa_umac_chk_no_xam_defs(forms);
    let _nchk = xa_mod_chk_nested_modimp(forms);
    let mforms = xa_expand_modules_if_opt(forms, None, None);
    let _pchk = xa_mod_enforce_privs(mforms);
    let _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, None));
    let _tmc = xa_tr_chk_macro_collide(mforms, None);
    cons((xa_umac_max_mg_loop(vec![mforms], 0) + 1), mforms)
}

/// Reference post: strip macro-time helper copies, enforce module privacy, check internal ops, prune dead helpers.
pub fn xa_mpm_flat_post(out0: Val, hset: Val) -> Val {
    let out1 = xa_mod_enforce_privs(xa_mh_strip(out0));
    let _ichk = xa_check_no_internal_ops_opts(out1, None);
    xa_umac_prune_dead_helpers(out1, hset)
}

/// Collect every lowercased symbol name appearing anywhere in `stk` into an AVL set.
pub fn xa_mpm_sym_set_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            xa_mpm_sym_set_loop(rem, xa_avl_put(string_downcase(x.to_string()), true, acc))
        } else if pairp(x) {
            xa_mpm_sym_set_loop(cons(head(x), cons(tail(x), rem)), acc)
        } else if vecp(x) {
            xa_mpm_sym_set_loop(xa_umac_push_vec(x, 0, x.len(), rem), acc)
        } else {
            xa_mpm_sym_set_loop(rem, acc)
        }
    }
}

/// Verify every symbol in a Wave >= 1 form list already appeared in `allowed`, is a gensym, is module-qualified, or
/// names an unshadowable syntax keyword; reject dynamically synthesized unqualified symbols before Wave >= 1 runs.
pub fn xa_mpm_chk_wave_syms_loop(stk: Val, allowed: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            let low = string_downcase(x.to_string());
            if ((!((xa_avl_get(low, allowed)).is_none())) ||
                (!xa_mpm_mg_span(low).is_none()) ||
                (string_find(low, "/", 0) >= 0) ||
                (low == "__xa_vec_lit") ||
                (low == "__xa_mod_top") ||
                (low == "progn") ||
                (low == "quote") ||
                (low == "quasiquote") ||
                (low == "unquote") ||
                (low == "unquote-splicing")) {
                xa_mpm_chk_wave_syms_loop(rem, allowed)
            } else {
                panic!("{}", concat("multi-wave macro synthesized new symbol ", low));
            }
        } else if pairp(x) {
            xa_mpm_chk_wave_syms_loop(cons(head(x), cons(tail(x), rem)), allowed)
        } else if vecp(x) {
            xa_mpm_chk_wave_syms_loop(xa_umac_push_vec(x, 0, x.len(), rem), allowed)
        } else {
            xa_mpm_chk_wave_syms_loop(rem, allowed)
        }
    }
}

/// Run the sandboxed macro waves over `forms` (sandbox batches cannot nest in `xa-try`, so the daemon-safe
/// `xa-umac-run-pass-try-mpm` guards only the host-side steps and rejects multi-wave dynamic symbol synthesis);
/// returns `(forms . hset)` or rejects.
// !caps: (!try !jit)
pub fn xa_mpm_run_waves(what: Val, forms: Val, start_id: Val) -> Val {
    let allowed = xa_mpm_sym_set_loop(vec![forms], None);
    let res = xa_umac_run_pass_try_mpm(forms, start_id, 0, None, xa_umac_total_fuel(), None, None, allowed);
    if al_truthy(&(head(res))) {
        tail(res)
    } else {
        xa_mpm_reject(concat(what, concat(": ", (if stringp(tail(res)) { tail(res) } else { format_sexp(tail(res)) }))))
    }
}

/// Flatten an already macro-free program exactly as a downstream build would (full non-partial flattening).
pub fn xa_mpm_flatten(forms: Val) -> Val {
    let _chk = xa_check_no_internal_ops(forms);
    let _nchk = xa_mod_chk_nested_modimp(forms);
    xa_mod_enforce_privs(xa_expand_modules_if_opt(forms, None, None))
}

/// Gensym id span of a (lowercased) symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits),
/// or nil when the name carries no gensym.
pub fn xa_mpm_mg_span(s: Val) -> Val {
    let i = string_find(s, "__mg_", 0);
    if (i < 0) {
        None
    } else {
        let j = xa_mpm_digits_end(s, (i + 5), s.len());
        if ((j > (i + 5)) && (j < s.len()) && (al_at(s, j) == 95)) {
            cons(i, j)
        } else {
            None
        }
    }
}

/// Index of the first non-digit byte of `s` at or after `i`.
pub fn xa_mpm_digits_end(s: Val, i: Val, n: Val) -> Val {
    if ((i < n) && (al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xa_mpm_digits_end(s, (i + 1), n)
    } else {
        i
    }
}

/// Flatten an S-expression into canonical tokens (reversed), renumbering gensym ids by first occurrence so two
/// expansions that differ only in gensym numbering compare equal; `nid` counts the ids seen so far. Plain symbols
/// keep their exact case (tag "s") and renumbered gensyms use their own tag "g" so they never alias a literal name.
pub fn xa_mpm_canon_loop(stk: Val, acc: Val, idmap: Val, nid: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xa_mpm_canon_loop(rem, cons(cons("n", None), acc), idmap, nid)
        } else if symbolp(x) {
            let s = x.to_string();
            let sp = xa_mpm_mg_span(string_downcase(s));
            if sp.is_none() {
                xa_mpm_canon_loop(rem, cons(cons("s", s), acc), idmap, nid)
            } else {
                let id = (&s[(head(sp) + 5)..tail(sp)] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let hit = xa_avl_get(id, idmap);
                let k = (if hit.is_none() { nid } else { tail(hit) });
                let cs = concat((&s[0..head(sp)] /* approximate: byte-string sub, panics off a UTF-8 boundary */), concat("__mg_c", concat(k.to_string(), (&s[tail(sp)..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))));
                xa_mpm_canon_loop(rem, cons(cons("g", cs), acc), (if hit.is_none() { xa_avl_put(id, k, idmap) } else { idmap }), (if hit.is_none() { (nid + 1) } else { nid }))
            }
        } else if pairp(x) {
            xa_mpm_canon_loop(cons(head(x), cons(tail(x), rem)), cons(cons("p", None), acc), idmap, nid)
        } else if vecp(x) {
            xa_mpm_canon_loop(xa_umac_push_vec(x, 0, x.len(), rem), cons(cons("v", x.len()), acc), idmap, nid)
        } else {
            xa_mpm_canon_loop(rem, cons(cons("a", x), acc), idmap, nid)
        }
    }
}

/// Compare two canonical token lists element by element (tag and payload `equal`).
pub fn xa_mpm_tokens_eq(as_: Val, bs: Val) -> Val {
    if (as_.is_none() && bs.is_none()) {
        true
    } else if (as_.is_none() || bs.is_none()) {
        None
    } else if ((head(head(as_)) == head(head(bs))) && (tail(head(as_)) == tail(head(bs)))) {
        xa_mpm_tokens_eq(tail(as_), tail(bs))
    } else {
        None
    }
}

/// True when two form lists are identical up to a consistent renumbering of gensym ids.
pub fn xa_mpm_alpha_eq(a: Val, b: Val) -> Val {
    xa_mpm_tokens_eq(xa_mpm_canon_loop(vec![a], None, None, 0), xa_mpm_canon_loop(vec![b], None, None, 0))
}

/// Unwrap an `xa-try` result vector, turning any failure into a fail-closed `NOT_PRIVATE_MODULE:` rejection.
pub fn xa_mpm_unwrap(what: Val, r: Val) -> Val {
    if (al_at(r, 0) == sym("ok")) {
        al_at(r, 1)
    } else {
        xa_mpm_reject(concat(what, concat(": ", (if stringp(al_at(r, 1)) { al_at(r, 1) } else { format_sexp(al_at(r, 1)) }))))
    }
}

/// Validate one module form's shape (proper list, valid module name); `what` names it in the rejection.
pub fn xa_mpm_chk_mod_shape(f: Val, what: Val) -> Val {
    if ((!(xa_mpm_head(f) == "module")) || xa_proper_list_p(f).is_none()) {
        xa_mpm_reject(concat(what, " must be a (module ...) form"))
    } else if (pairp(tail(f)).is_none() ||
        (symbolp(nth(1, f))).is_none() ||
        (nth(1, f)).is_none() ||
        (xa_mod_valid_name_p(string_downcase((nth(1, f)).to_string()))).is_none()) {
        xa_mpm_reject(concat("invalid module name in ", what))
    } else {
        true
    }
}

/// Validate the dependency modules preceding the target: each is a well-formed `(module ...)` with no `defmacro`
/// and no nested module, so it expands identically in the reference and the module-preserving pipelines.
pub fn xa_mpm_chk_deps(deps: Val) -> Val {
    if tail(deps).is_none() {
        true
    } else {
        let d = head(deps);
        let _s = xa_mpm_chk_mod_shape(d, "dependency");
        let _m = if al_truthy(&(xa_umac_has_defmacro_p(vec![d]))) {
            xa_mpm_reject(concat("dependency module ", concat(string_downcase((nth(1, d)).to_string()), " defines a defmacro")))
        } else {
            true
        };
        let _n = xa_mpm_split_body(tail(tail(d)), None, None);
        xa_mpm_chk_deps(tail(deps))
    }
}

/// All but the last element of a non-empty proper list, in order.
pub fn xa_mpm_butlast(xs: Val, acc: Val) -> Val {
    if tail(xs).is_none() {
        reverse(acc)
    } else {
        xa_mpm_butlast(tail(xs), cons(head(xs), acc))
    }
}

/// Last element of a non-empty proper list.
pub fn xa_mpm_last(xs: Val) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xa_mpm_last(tail(xs))
    }
}

/// Expand only the private `defmacro`s of the last module of `(dep_1 ... dep_k target)` while keeping its
/// `(module M (import ...) (export ...) ...)` wrapper, so a library module can be pre-expanded and cached
/// independently of its importers. The `dep_i` are macro-free modules the target may import; every import must
/// resolve against them (full non-partial flattening). Fails closed with `NOT_PRIVATE_MODULE: <reason>` unless the
/// target exports no macro and the printed target, read back, prefixed with the deps and flattened, matches the
/// standard flatten-then-expand frontend over the whole program up to gensym numbering. Returns only the target text.
// !caps: (!try !jit)
pub fn xa_expand_module_private_macros_source(forms0: Val) -> Val {
    if (pairp(forms0).is_none() || xa_proper_list_p(forms0).is_none()) {
        xa_mpm_reject("input must be a non-empty list of (module ...) forms ending in exactly one target module")
    } else {
        let _d = xa_mpm_chk_deps(forms0);
        let _t = xa_mpm_chk_mod_shape(xa_mpm_last(forms0), "target");
        let forms = xa_mpm_unwrap("reader", xa_try(
            (|| {
                xa_norm_vec_lits(forms0)
            })
        ));
        let deps = xa_mpm_butlast(forms, None);
        let mf = xa_mpm_last(forms);
        let mname = nth(1, mf);
        let sp = xa_mpm_split_body(tail(tail(mf)), None, None);
        let hdrs = head(sp);
        let body = tail(sp);
        let mset = xa_mpm_macro_names(body, None);
        if mset.is_none() {
            xa_mpm_reject("module defines no defmacro")
        } else {
            let _h = xa_mpm_chk_headers(hdrs, mset);
            let rprep = xa_mpm_unwrap("reference expansion", xa_try(
                (|| {
                    xa_mpm_flat_prep(forms)
                })
            ));
            let rres = xa_mpm_run_waves("reference expansion", tail(rprep), head(rprep));
            let ref_ = xa_mpm_unwrap("reference expansion", xa_try(
                (|| {
                    xa_mpm_flat_post(head(rres), tail(rres))
                })
            ));
            let bstart = xa_mpm_unwrap("private expansion", xa_try(
                (|| {
                    xa_mpm_body_prep(body)
                })
            ));
            let bres = xa_mpm_run_waves("private expansion", body, bstart);
            let ebody = xa_mpm_unwrap("private expansion", xa_try(
                (|| {
                    xa_mpm_body_post(head(bres), tail(bres))
                })
            ));
            let exps = xa_mpm_export_set(hdrs, None);
            let _k = xa_mpm_chk_exports_kept(xa_avl_keys_stk(vec![exps], None), xa_mpm_def_names(body, None), xa_mpm_def_names(ebody, None));
            let _sv = if (al_truthy(&(xa_esq_loop(ebody, HashMap::new()))) ||
                    al_truthy(&(xa_esq_loop(ref_, HashMap::new())))) {
                xa_mpm_reject("macro expansion shares a vector literal")
            } else {
                true
            };
            let out = cons(sym("module"), cons(mname, xa_append_fast(hdrs, ebody)));
            let txt = xa_mpm_unwrap("format", xa_try(
                (|| {
                    xa_fmt_src_prog_loop(vec![out], None, xa_std_lparen(), xa_std_rparen())
                })
            ));
            let back = xa_mpm_unwrap("re-read", xa_try(
                (|| {
                    xa_norm_vec_lits(xa_std_parse_lisp(txt))
                })
            ));
            let _one = if (pairp(back) && tail(back).is_none()) {
                true
            } else {
                xa_mpm_reject("re-read yielded more than one form")
            };
            let chk = xa_mpm_unwrap("re-flatten", xa_try(
                (|| {
                    xa_mpm_flatten(xa_append_fast(deps, back))
                })
            ));
            if al_truthy(&(xa_mpm_alpha_eq(xa_norm_vec_lits(ref_), xa_norm_vec_lits(chk)))) {
                txt
            } else {
                xa_mpm_reject("module-preserving expansion differs from the flattened reference expansion")
            }
        }
    }
}

