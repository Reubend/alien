// [Alien pure view (rust) | 49 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Selftest helper: check whether an AArch64 IR list contains an instruction matching an exact tuple.
pub fn xa_be_a64_ir_has_exact_op_p(ir: Val, pat: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(ir) == pat) {
        true
    } else {
        xa_be_a64_ir_has_exact_op_p(tail(ir), pat)
    }
}

/// Selftest helper: count occurrences of a given mnemonic in an AArch64 IR list.
pub fn xa_be_a64_ir_count_op_loop(ir: Val, op: Val, acc: Val) -> Val {
    if ir.is_none() {
        acc
    } else if (pairp(head(ir)) && al_eq(head(head(ir)), op)) {
        xa_be_a64_ir_count_op_loop(tail(ir), op, al_wrap((acc + 1)))
    } else {
        xa_be_a64_ir_count_op_loop(tail(ir), op, acc)
    }
}

/// Concatenate a module's per-function IR lists.
pub fn xa_be_a64_neon_cat_irs(irs: Val, acc: Val) -> Val {
    if irs.is_none() {
        acc
    } else {
        xa_be_a64_neon_cat_irs(tail(irs), xa_append_fast(acc, head(irs)))
    }
}

/// Emit an AArch64 C-ABI entry trampoline using target-default LSE (Darwin/iOS-sim on, else LL/SC).
pub fn xa_be_a64_emit_c_tramp_core(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, lib_p: Val, tgt_desc: Val) -> Val {
    let lse_p = (
        (!tgt_desc.is_none()) &&
        ((xa_tgt_os(tgt_desc) == "darwin") || (xa_tgt_os(tgt_desc) == "ios-sim"))
    );
    xa_be_a64_emit_c_tramp_core_lse(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p)
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR label, LSE toggle, and outlining toggle.
pub fn xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(export_decl: Val, lib_pfx: Val, tgt_desc: Val, alien_fn_lbl: Val, lib_p: Val, lse_p: Val, out_p: Val) -> Val {
    let c_sym = xa_ffi_exp_c_sym(export_decl);
    let alien_fn = if stringp(alien_fn_lbl) {
        alien_fn_lbl
    } else {
        xa_ffi_exp_alien_fn(export_decl).to_string()
    };
    let params = xa_ffi_exp_params(export_decl);
    let ret_ty = xa_ffi_exp_ret(export_decl);
    let on_err = xa_ffi_exp_on_error(export_decl);
    xa_be_a64_emit_c_tramp_core_lse_err_opt(
        c_sym,
        alien_fn,
        params,
        ret_ty,
        lib_p,
        tgt_desc,
        lse_p,
        on_err,
        out_p
    )
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR function label, and LSE toggle.
pub fn xa_be_a64_emit_export_c_tramp_lbl_opts_lse(export_decl: Val, lib_pfx: Val, tgt_desc: Val, alien_fn_lbl: Val, lib_p: Val, lse_p: Val) -> Val {
    xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p, lse_p, None)
}

/// Emit an AArch64 C-ABI export trampoline with explicit lib-p mode and resolved AIR function label.
pub fn xa_be_a64_emit_export_c_tramp_lbl_opts(export_decl: Val, lib_pfx: Val, tgt_desc: Val, alien_fn_lbl: Val, lib_p: Val) -> Val {
    let lse_p = (
        (!tgt_desc.is_none()) &&
        ((xa_tgt_os(tgt_desc) == "darwin") || (xa_tgt_os(tgt_desc) == "ios-sim"))
    );
    xa_be_a64_emit_export_c_tramp_lbl_opts_lse(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p, lse_p)
}

/// Emit an AArch64 C-ABI export trampoline targeting resolved AIR label alien-fn-lbl (defaults to --lib mode).
pub fn xa_be_a64_emit_export_c_tramp_lbl(export_decl: Val, lib_pfx: Val, tgt_desc: Val, alien_fn_lbl: Val) -> Val {
    xa_be_a64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, true)
}

/// Tail-recursively emit AArch64 internal-linkage C-ABI trampolines for static ffi-callback descriptors.
pub fn xa_be_a64_emit_callback_tramps_loop(cbs: Val, lib_p: Val, tgt_desc: Val, fn_lbl_map: Val, lse_p: Val, acc: Val) -> Val {
    if cbs.is_none() {
        reverse(acc)
    } else {
        let cb = head(cbs);
        let cb_lbl = nth(0, cb);
        let afn = nth(1, cb);
        let params = nth(2, cb);
        let ret_ty = nth(3, cb);
        let k = string_downcase(afn.to_string());
        let hit = (if fn_lbl_map.is_none() { None } else { xa_sb_get(k, fn_lbl_map) });
        let flbl = (if hit.is_none() { xa_be_a64_fn_lbl(k, fn_lbl_map) } else { head(tail(hit)) });
        let tir = xa_be_a64_emit_c_tramp_core_lse(cb_lbl, flbl, params, ret_ty, lib_p, tgt_desc, lse_p);
        xa_be_a64_emit_callback_tramps_loop(tail(cbs), lib_p, tgt_desc, fn_lbl_map, lse_p, xa_rev_prepend(tir, acc))
    }
}

/// Emit AArch64 static internal-linkage C-ABI callback trampolines with explicit LSE toggle.
pub fn xa_be_a64_emit_callback_tramps_lse(cbs: Val, lib_p: Val, tgt_desc: Val, fn_lbl_map: Val, lse_p: Val) -> Val {
    xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, None)
}

/// Emit AArch64 static internal-linkage C-ABI callback trampolines for all ffi-callback descriptors.
pub fn xa_be_a64_emit_callback_tramps(cbs: Val, lib_p: Val, tgt_desc: Val, fn_lbl_map: Val) -> Val {
    let lse_p = (
        (!tgt_desc.is_none()) &&
        ((xa_tgt_os(tgt_desc) == "darwin") || (xa_tgt_os(tgt_desc) == "ios-sim"))
    );
    xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, None)
}

/// Emit an AArch64 C-ABI export trampoline using the export-decl's alien-fn name directly.
pub fn xa_be_a64_emit_export_c_tramp(export_decl: Val, lib_pfx: Val, tgt_desc: Val) -> Val {
    xa_be_a64_emit_export_c_tramp_lbl(export_decl, lib_pfx, tgt_desc, xa_ffi_exp_alien_fn(export_decl).to_string())
}

/// Emit the 5 core C-ABI library lifecycle wrapper symbols (plus 13 R2 ext-bytes wrappers when `eb-p`) plus rt_lib_run_init_on_tc.
pub fn xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx: Val, eb_p: Val) -> Val {
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    let saved_regs = xa_append_fast(vec![cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None));
    let frame_sz = 128;
    let a0 = vec![vec![sym("lbl"), "rt_lib_run_init_on_tc"]];
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1);
        let __th_3 = xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 28, 0], __th_3);
        let __th_5 = xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_4);
        let __th_6 = xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_5);
        let __th_7 = cons(vec![sym("movz"), 19, 7, 0], __th_6);
        let __th_8 = cons(vec![sym("movz"), 20, 7, 0], __th_7);
        let __th_9 = cons(vec![sym("movz"), 21, 7, 0], __th_8);
        let __th_10 = cons(vec![sym("movz"), 22, 7, 0], __th_9);
        let __th_11 = xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_10);
        let __th_12 = cons(vec![sym("str-x"), 31, 29, 0], __th_11);
        let __th_13 = cons(vec![sym("stur-x"), 31, 29, -8], __th_12);
        let __th_14 = xa_be_a64_emit_store_off_onto(sym("x"), 29, 28, 344, 17, __th_13);
        let __th_15 = cons(vec![sym("add-i"), 16, 31, 0], __th_14);
        let __th_16 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 352, 17, __th_15);
        let __th_17 = cons(vec![sym("adr-lbl"), 16, ".Lrt_a64_init_catch"], __th_16);
        let __th_18 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 360, 17, __th_17);
        let __th_19 = cons(vec![sym("movz"), 16, 3, 0], __th_18);
        let __th_20 = xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 320, 17, __th_19);
        let __th_21 = cons(vec![sym("bl"), "rt_lib_init_globals_on_tc"], __th_20);
        let __th_22 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_21);
        let __th_23 = xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_22);
        let __th_24 = cons(vec![sym("movz"), 0, 0, 0], __th_23);
        let __th_25 = cons(vec![sym("b"), ".Lrt_a64_init_done"], __th_24);
        let __th_26 = cons(vec![sym("lbl"), ".Lrt_a64_init_catch"], __th_25);
        let __th_27 = cons(vec![sym("movz"), 19, 7, 0], __th_26);
        let __th_28 = cons(vec![sym("movz"), 20, 7, 0], __th_27);
        let __th_29 = cons(vec![sym("movz"), 21, 7, 0], __th_28);
        let __th_30 = cons(vec![sym("movz"), 22, 7, 0], __th_29);
        let __th_31 = xa_be_a64_emit_load_off_onto(sym("x"), 29, 28, 344, 17, __th_30);
        let __th_32 = xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 352, 17, __th_31);
        let __th_33 = cons(vec![sym("add-i"), 31, 16, 0], __th_32);
        let __th_34 = cons(vec![sym("bl"), "rt_ffi_set_last_err_val"], __th_33);
        let __th_35 = cons(vec![sym("movz"), 0, 0, 0], __th_34);
        let __th_36 = cons(vec![sym("bl"), "rt_ffi_cleanup_unwind"], __th_35);
        let __th_37 = xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_36);
        let __th_38 = xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_37);
        let __th_39 = cons(vec![sym("movn"), 0, 0, 0], __th_38);
        let __th_40 = cons(vec![sym("lbl"), ".Lrt_a64_init_done"], __th_39);
        let __th_41 = xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_40);
        let __th_42 = xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_41);
        cons(vec![sym("ret")], __th_42)
    };
    xa_append_fast(
        vec![
            vec![sym("lbl"), concat(pfx, "alien_abi_version")],
            vec![sym("movz"), 0, 1, 0],
            vec![sym("ret")],
            vec![sym("lbl"), concat(pfx, "alien_lib_init")],
            vec![sym("b"), "rt_lib_init"],
            vec![sym("lbl"), concat(pfx, "alien_lib_thread_detach")],
            vec![sym("b"), "rt_lib_thread_detach"],
            vec![sym("lbl"), concat(pfx, "alien_lib_shutdown")],
            vec![sym("b"), "rt_lib_shutdown"],
            vec![sym("lbl"), concat(pfx, "alien_last_error")],
            vec![sym("b"), "rt_lib_last_error"]
        ],
        xa_append_fast(
            if al_truthy(&(eb_p)) {
                vec![
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_registry_init")],
                    vec![sym("b"), "rt_lib_ext_bytes_registry_init"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_bind_registry")],
                    vec![sym("b"), "rt_lib_ext_bytes_bind_registry"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_disable_host_reg")],
                    vec![sym("b"), "rt_lib_ext_bytes_disable_host_reg"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_set_va_cap")],
                    vec![sym("b"), "rt_lib_ext_bytes_set_va_cap"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_va_reserve")],
                    vec![sym("b"), "rt_lib_ext_bytes_va_reserve"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_va_release")],
                    vec![sym("b"), "rt_lib_ext_bytes_va_release"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_va_quarantine_raw")],
                    vec![sym("b"), "rt_lib_ext_bytes_va_quarantine_raw"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_register")],
                    vec![sym("b"), "rt_lib_ext_bytes_register"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_pin")],
                    vec![sym("b"), "rt_lib_ext_bytes_pin"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_unpin")],
                    vec![sym("b"), "rt_lib_ext_bytes_unpin"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_revoke")],
                    vec![sym("b"), "rt_lib_ext_bytes_revoke"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_force_revoke_tag")],
                    vec![sym("b"), "rt_lib_ext_bytes_force_revoke_tag"],
                    vec![sym("lbl"), concat(pfx, "alien_ext_bytes_force_revoke_thread")],
                    vec![sym("b"), "rt_lib_ext_bytes_force_revoke_thread"]
                ]
            } else {
                None
            },
            reverse(a1)
        )
    )
}

/// Compatibility wrapper emitting all 18 AArch64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
pub fn xa_be_a64_emit_lib_lifecycle_wrappers(lib_pfx: Val) -> Val {
    xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx, true)
}

/// Emit the C-ABI `rt_thr_pthread_start(desc)` start routine for Linux --lib/.o runtime threads created with
/// pthread_create: desc is the {entry, arg, tc, 0} block from rt_pal_spawn_thread. Saves x19..x30 and d8..d15, installs
/// x28 = tc (TPIDR_EL0 stays glibc's thread pointer), loads hp/hl, defaults the stack guard, scrubs the root registers,
/// runs entry(arg) with x29 = 0, restores, and returns NULL so the thread exits through glibc and stays joinable.
pub fn xa_be_a64_emit_pthread_start_tramp() -> Val {
    let gprs = xa_append_fast(vec![cons(29, 0), cons(30, 8)], xa_be_a64_tramp_reg_pairs(19, 28, 16, None));
    let fprs = xa_be_a64_tramp_reg_pairs(8, 15, 96, None);
    let a0 = vec![vec![sym("lbl"), "rt_thr_pthread_start"]];
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_be_a64_emit_add_off_onto(31, 31, -176, 17, __th_1);
        let __th_3 = xa_be_a64_tramp_save_regs(sym("x"), gprs, __th_2);
        let __th_4 = xa_be_a64_tramp_save_regs(sym("d"), fprs, __th_3);
        let __th_5 = cons(vec![sym("str-x"), 0, 31, 160], __th_4);
        let __th_6 = cons(vec![sym("ldr-x"), 28, 0, 16], __th_5);
        let __th_7 = cons(vec![sym("str-x"), 28, 28, 0], __th_6);
        let __th_8 = cons(vec![sym("ldr-x"), 27, 28, 16], __th_7);
        let __th_9 = cons(vec![sym("ldr-x"), 26, 28, 24], __th_8);
        let __th_10 = cons(vec![sym("ldr-x"), 16, 28, 504], __th_9);
        let __th_11 = cons(vec![sym("cmp-i"), 16, 0], __th_10);
        let __th_12 = cons(vec![sym("bcond"), "ne", ".La_thr_start_sg_ok"], __th_11);
        let __th_13 = cons(vec![sym("sub-i12"), 16, 31, 64], __th_12);
        let __th_14 = cons(vec![sym("str-x"), 16, 28, 504], __th_13);
        let __th_15 = cons(vec![sym("lbl"), ".La_thr_start_sg_ok"], __th_14);
        let __th_16 = cons(vec![sym("ldr-x"), 9, 0, 0], __th_15);
        let __th_17 = cons(vec![sym("ldr-x"), 0, 0, 8], __th_16);
        let __th_18 = cons(vec![sym("movz"), 29, 0, 0], __th_17);
        let __th_19 = cons(vec![sym("movz"), 19, 7, 0], __th_18);
        let __th_20 = cons(vec![sym("movz"), 20, 7, 0], __th_19);
        let __th_21 = cons(vec![sym("movz"), 21, 7, 0], __th_20);
        let __th_22 = cons(vec![sym("movz"), 22, 7, 0], __th_21);
        let __th_23 = cons(vec![sym("blr"), 9], __th_22);
        let __th_24 = xa_be_a64_tramp_load_regs(sym("d"), fprs, __th_23);
        let __th_25 = xa_be_a64_tramp_load_regs(sym("x"), gprs, __th_24);
        let __th_26 = xa_be_a64_emit_add_off_onto(31, 31, 176, 17, __th_25);
        let __th_27 = cons(vec![sym("movz"), 0, 0, 0], __th_26);
        cons(vec![sym("ret")], __th_27)
    };
    reverse(a1)
}

/// Emit the Darwin standalone C-ABI `_main(argc, argv)` entrypoint using public libSystem APIs (zero `svc`, x18 preserved).
pub fn xa_be_a64_emit_darwin_main_sized(entry_fn_lbl: Val, tgt_desc: Val, nursery_bytes: Val) -> Val {
    let _chk = if ((!tgt_desc.is_none()) && al_truthy(&(xa_tgt_darwin_p(tgt_desc)))) {
        true
    } else {
        panic!("{}", "xa-be-a64-emit-darwin-main requires aarch64-apple-darwin target")
    };
    let saved_regs = xa_append_fast(vec![cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None));
    let frame_sz = 128;
    let fail_lbl = ".Ldarwin_main_fail";
    let done_lbl = ".Ldarwin_main_done";
    let a0 = vec![vec![sym("lbl"), "main"]];
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1);
        let __th_3 = xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 19, 0], __th_3);
        cons(vec![sym("mov-rr"), 20, 1], __th_4)
    };
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("bl"), "rt_pal_futex_table_init"], __th_1);
        let __th_3 = cons(vec![sym("cmp-i"), 0, 0], __th_2);
        cons(vec![sym("bcond"), "lt", fail_lbl], __th_3)
    };
    let a3 = {
        let __th_1 = a2;
        let __th_2 = cons(vec![sym("movz"), 0, 0, 0], __th_1);
        let __th_3 = xa_be_a64_emit_imm64_onto(1, 131072, __th_2);
        let __th_4 = cons(vec![sym("movz"), 2, 3, 0], __th_3);
        let __th_5 = cons(vec![sym("movz"), 3, 4098, 0], __th_4);
        let __th_6 = cons(vec![sym("movn"), 4, 0, 0], __th_5);
        let __th_7 = cons(vec![sym("movz"), 5, 0, 0], __th_6);
        let __th_8 = cons(vec![sym("bl"), "mmap"], __th_7);
        let __th_9 = cons(vec![sym("cmn-i"), 0, 1], __th_8);
        let __th_10 = cons(vec![sym("bcond"), "eq", fail_lbl], __th_9);
        let __th_11 = cons(vec![sym("mov-rr"), 28, 0], __th_10);
        cons(vec![sym("str-x"), 28, 28, 0], __th_11)
    };
    let a4 = {
        let __th_1 = a3;
        let __th_2 = cons(vec![sym("bl"), "pthread_self"], __th_1);
        let __th_3 = cons(vec![sym("mov-rr"), 21, 0], __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 0, 21], __th_3);
        let __th_5 = cons(vec![sym("bl"), "pthread_get_stackaddr_np"], __th_4);
        let __th_6 = cons(vec![sym("mov-rr"), 22, 0], __th_5);
        let __th_7 = cons(vec![sym("mov-rr"), 0, 21], __th_6);
        let __th_8 = cons(vec![sym("bl"), "pthread_get_stacksize_np"], __th_7);
        let __th_9 = cons(vec![sym("sub-r"), 22, 22, 0], __th_8);
        let __th_10 = xa_be_a64_emit_add_off_onto(22, 22, 65536, 17, __th_9);
        xa_be_a64_emit_store_off_onto(sym("x"), 22, 28, 504, 17, __th_10)
    };
    let a5 = {
        let __th_1 = a4;
        let __th_2 = cons(vec![sym("mov-rr"), 0, 19], __th_1);
        let __th_3 = cons(vec![sym("mov-rr"), 1, 20], __th_2);
        let __th_4 = xa_be_a64_emit_imm64_onto(2, nursery_bytes, __th_3);
        let __th_5 = cons(vec![sym("bl"), "rt_init_main_tc"], __th_4);
        let __th_6 = xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_5);
        let __th_7 = xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_6);
        let __th_8 = cons(vec![sym("movz"), 19, 7, 0], __th_7);
        let __th_9 = cons(vec![sym("movz"), 20, 7, 0], __th_8);
        let __th_10 = cons(vec![sym("movz"), 21, 7, 0], __th_9);
        let __th_11 = cons(vec![sym("movz"), 22, 7, 0], __th_10);
        let __th_12 = xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_11);
        let __th_13 = cons(vec![sym("str-x"), 31, 29, 0], __th_12);
        let __th_14 = cons(vec![sym("stur-x"), 31, 29, -8], __th_13);
        let __th_15 = cons(vec![sym("bl"), "rt_sigaction_ign_pipe"], __th_14);
        let __th_16 = cons(vec![sym("bl"), "xa_init_program"], __th_15);
        cons(vec![sym("bl"), "rt_freeze_const_globals"], __th_16)
    };
    let a5b = if (stringp(entry_fn_lbl) && (entry_fn_lbl.len() > 0)) {
        cons(vec![sym("bl"), entry_fn_lbl], a5)
    } else {
        cons(vec![sym("movz"), 0, 0, 0], a5)
    };
    let a5c = {
        let __th_1 = a5b;
        let __th_2 = cons(vec![sym("tst-bm"), 0, 0, 2], __th_1);
        let __th_3 = cons(vec![sym("sbfm"), 16, 0, 3, 63], __th_2);
        let __th_4 = cons(vec![sym("movz"), 17, 0, 0], __th_3);
        let __th_5 = cons(vec![sym("csel"), 0, 16, 17, "eq"], __th_4);
        cons(vec![sym("b"), done_lbl], __th_5)
    };
    let a6 = {
        let __th_1 = a5c;
        let __th_2 = cons(vec![sym("lbl"), fail_lbl], __th_1);
        let __th_3 = cons(vec![sym("movz"), 0, 1, 0], __th_2);
        let __th_4 = cons(vec![sym("lbl"), done_lbl], __th_3);
        let __th_5 = xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_4);
        let __th_6 = xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_5);
        cons(vec![sym("ret")], __th_6)
    };
    reverse(a6)
}

/// Preserve the default nursery size for callers that emit a Darwin entrypoint directly.
pub fn xa_be_a64_emit_darwin_main(entry_fn_lbl: Val, tgt_desc: Val) -> Val {
    xa_be_a64_emit_darwin_main_sized(entry_fn_lbl, tgt_desc, 4194304)
}

/// Emit C-ABI main(argc, argv) wrapper for aarch64-linux --out-obj standalone (non---lib) executables.
pub fn xa_be_a64_emit_linux_c_main(entry_fn_lbl: Val, nursery_bytes: Val) -> Val {
    let saved_regs = xa_append_fast(vec![cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None));
    let frame_sz = 128;
    let fail_lbl = ".La64_cmain_fail";
    let done_lbl = ".La64_cmain_done";
    let a0 = vec![vec![sym("lbl"), "main"]];
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1);
        let __th_3 = xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 19, 0], __th_3);
        let __th_5 = cons(vec![sym("mov-rr"), 20, 1], __th_4);
        let __th_6 = cons(vec![sym("mov-rr"), 0, 2], __th_5);
        let __th_7 = cons(vec![sym("bl"), "a64_detect_cpu_features"], __th_6);
        let __th_8 = xa_be_a64_emit_imm64_onto(0, 131072, __th_7);
        let __th_9 = cons(vec![sym("bl"), "rt_pal_mmap_anon_raw"], __th_8);
        let __th_10 = cons(vec![sym("cmp-i"), 0, 0], __th_9);
        let __th_11 = cons(vec![sym("bcond"), "le", fail_lbl], __th_10);
        let __th_12 = cons(vec![sym("mov-rr"), 28, 0], __th_11);
        let __th_13 = cons(vec![sym("str-x"), 28, 28, 0], __th_12);
        let __th_14 = cons(vec![sym("bl"), "rt_pal_stack_limit_raw"], __th_13);
        let __th_15 = xa_be_a64_emit_store_off_onto(sym("x"), 0, 28, 504, 17, __th_14);
        let __th_16 = cons(vec![sym("mov-rr"), 0, 19], __th_15);
        let __th_17 = cons(vec![sym("mov-rr"), 1, 20], __th_16);
        let __th_18 = xa_be_a64_emit_imm64_onto(2, nursery_bytes, __th_17);
        let __th_19 = cons(vec![sym("bl"), "rt_init_main_tc"], __th_18);
        let __th_20 = xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_19);
        let __th_21 = xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_20);
        let __th_22 = cons(vec![sym("movz"), 19, 7, 0], __th_21);
        let __th_23 = cons(vec![sym("movz"), 20, 7, 0], __th_22);
        let __th_24 = cons(vec![sym("movz"), 21, 7, 0], __th_23);
        let __th_25 = cons(vec![sym("movz"), 22, 7, 0], __th_24);
        let __th_26 = xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_25);
        let __th_27 = cons(vec![sym("str-x"), 31, 29, 0], __th_26);
        let __th_28 = cons(vec![sym("stur-x"), 31, 29, -8], __th_27);
        let __th_29 = cons(vec![sym("bl"), "xa_init_program"], __th_28);
        cons(vec![sym("bl"), "rt_freeze_const_globals"], __th_29)
    };
    let a2 = if (stringp(entry_fn_lbl) && (entry_fn_lbl.len() > 0)) {
        cons(vec![sym("bl"), entry_fn_lbl], a1)
    } else {
        cons(vec![sym("movz"), 0, 0, 0], a1)
    };
    let a3 = {
        let __th_1 = a2;
        let __th_2 = cons(vec![sym("tst-bm"), 0, 0, 2], __th_1);
        let __th_3 = cons(vec![sym("sbfm"), 16, 0, 3, 63], __th_2);
        let __th_4 = cons(vec![sym("movz"), 17, 0, 0], __th_3);
        let __th_5 = cons(vec![sym("csel"), 0, 16, 17, "eq"], __th_4);
        let __th_6 = cons(vec![sym("b"), done_lbl], __th_5);
        let __th_7 = cons(vec![sym("lbl"), fail_lbl], __th_6);
        let __th_8 = cons(vec![sym("movz"), 0, 1, 0], __th_7);
        let __th_9 = cons(vec![sym("lbl"), done_lbl], __th_8);
        let __th_10 = xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_9);
        let __th_11 = xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_10);
        cons(vec![sym("ret")], __th_11)
    };
    reverse(a3)
}

/// Compile AIR-L functions on 8 `pmap-vec` workers when `nfuncs >= 32` (quote labels pre-registered), else sequentially.
pub fn xa_be_a64_compile_mod_par(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod0: Val, fast_ra_p: Val, check_p: Val) -> Val {
    let nfuncs = xa_list_len(funcs);
    let cmod = (if (nfuncs < 32) { cmod0 } else { xa_cmod_prereg_quote_dm(data_map, cmod0) });
    if (nfuncs < 32) {
        xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, None)
    } else {
        let nworkers = 8;
        let q = al_div(nfuncs, nworkers);
        let r = al_mod(nfuncs, nworkers);
        let id0 = xa_cmod_xcmid(cmod);
        let id_step = 10000000;
        let tasks = xa_be_a64_par_split_tasks(
            funcs,
            0,
            nworkers,
            q,
            r,
            id0,
            id_step,
            cmod,
            fn_lbl_map,
            data_map,
            fast_ra_p,
            check_p,
            None
        );
        let res_vec = pmap_vec(xa_be_a64_par_compile_chunk, tasks);
        let new_id = (id0 + ((nworkers + 1) * id_step));
        xa_be_a64_par_merge_res(
            res_vec,
            0,
            nworkers,
            cmod,
            new_id,
            None,
            xa_cmod_xcmsyms(cmod),
            xa_cmod_xcmsymord(cmod),
            xa_cmod_xcmstrs(cmod),
            xa_cmod_xcmstrord(cmod),
            xa_cmod_xcmbigs(cmod),
            xa_cmod_xcmbigord(cmod),
            xa_cmod_xcmquos(cmod),
            xa_cmod_xcmdata(cmod)
        )
    }
}

/// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk using optional module `sv-m`.
pub fn xa_be_a64_compile_fns_packed_loop_sv(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sst: Val, sv_m: Val) -> Val {
    xa_be_a64_compile_fns_packed_loop_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst, sv_m, None)
}

/// `xa-be-a64-compile-fns-packed-loop-sv` threading no-heap-regs facts `nhr` (see `xa-be-a64-nhr-resolve`).
pub fn xa_be_a64_compile_fns_packed_loop_nhr(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sst: Val, sv_m: Val, nhr: Val) -> Val {
    if funcs.is_none() {
        xa_air_ok(vec![xa_be_a64_stream_finish_chunk(sst), cmod])
    } else {
        let res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
            head(funcs),
            fn_lbl_map,
            data_map,
            cmod,
            fast_ra_p,
            check_p,
            target,
            sv_m,
            nhr
        );
        if al_truthy(&(xa_air_err_p(res))) {
            res
        } else {
            let payload = tail(res);
            let cmod1 = nth(1, payload);
            let fn_ir = xa_be_a64_qs_guard_fn_ir(nth(0, payload), cmod1, cmod);
            let sst1 = xa_be_a64_stream_add_fn_ir(fn_ir, 0, sst);
            xa_be_a64_compile_fns_packed_loop_nhr(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, target, sst1, sv_m, nhr)
        }
    }
}

/// Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk to bound peak memory.
pub fn xa_be_a64_compile_fns_packed_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, target: Val, sst: Val) -> Val {
    xa_be_a64_compile_fns_packed_loop_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst, None)
}

/// Worker entry point compiling and stream-assembling a chunk of functions into a packed code chunk.
pub fn xa_be_a64_par_compile_packed_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_funcs = nth(1, task);
    let cmod = nth(2, task);
    let fn_lbl_map = nth(3, task);
    let data_map = nth(4, task);
    let fast_ra_p = nth(5, task);
    let check_p = nth(6, task);
    let sv_m = (if (xa_list_len(task) > 7) { nth(7, task) } else { None });
    let nhr = (if (xa_list_len(task) > 8) { nth(8, task) } else { None });
    let m0 = xa_be_a64_cmod_chunk_init(cmod, base_id);
    xa_be_a64_compile_fns_packed_loop_nhr(chunk_funcs, fn_lbl_map, data_map, m0, fast_ra_p, check_p, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m, nhr)
}

/// Merge parallel-assembled packed code chunks and intern tables in deterministic worker order.
pub fn xa_be_a64_par_merge_packed_res(res_vec: Val, idx: Val, nchunks: Val, cmod: Val, new_id: Val, chunks_rev: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val) -> Val {
    if (idx >= nchunks) {
        xa_air_ok(
            vec![
                reverse(chunks_rev),
                xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data)
            ]
        )
    } else {
        let cr = al_at(res_vec, idx);
        if al_truthy(&(xa_air_err_p(cr))) {
            cr
        } else {
            let pl = tail(cr);
            let ch = nth(0, pl);
            let cm = nth(1, pl);
            let csymord = xa_cmod_xcmsymord(cm);
            let cstrord = xa_cmod_xcmstrord(cm);
            let cbigord = xa_cmod_xcmbigord(cm);
            let cquos = xa_cmod_xcmquos(cm);
            let cdata = xa_cmod_xcmdata(cm);
            xa_be_a64_par_merge_packed_res(res_vec, al_wrap((idx + 1)), nchunks, xa_dws_merge_dbg_cm(cmod, cm), new_id, cons(ch, chunks_rev), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(cquos, quos), xa_append_fast(cdata, data))
        }
    }
}

/// Compile and stream-assemble a module into packed code chunks using 8 parallel workers for `nfuncs >= 32`.
pub fn xa_be_a64_compile_mod_packed_par(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val) -> Val {
    xa_be_a64_compile_mod_packed_par_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, None)
}

/// `xa-be-a64-compile-mod-packed-par` with no-heap-regs facts `nhr` (nil for runtime modules, a module map for user code).
pub fn xa_be_a64_compile_mod_packed_par_nhr(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, nhr: Val) -> Val {
    let nfuncs = xa_list_len(funcs);
    let sv_m = xa_be_a64_compute_sv_lbls(funcs, fn_lbl_map);
    if ((nfuncs < 32) || (!xa_cmod_sandbox_p(cmod).is_none())) {
        let r = xa_be_a64_compile_fns_packed_loop_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m, nhr);
        if al_truthy(&(xa_air_err_p(r))) {
            r
        } else {
            xa_air_ok(vec![vec![nth(0, tail(r))], nth(1, tail(r))])
        }
    } else {
        let nworkers = 8;
        let q = al_div(nfuncs, nworkers);
        let r = al_mod(nfuncs, nworkers);
        let id0 = xa_cmod_xcmid(cmod);
        let id_step = 10000000;
        let tasks = xa_be_a64_par_tasks_add_nhr(
            xa_be_a64_par_split_tasks_sv(
                funcs,
                0,
                nworkers,
                q,
                r,
                id0,
                id_step,
                cmod,
                fn_lbl_map,
                data_map,
                fast_ra_p,
                check_p,
                sv_m,
                None
            ),
            0,
            nworkers,
            nhr
        );
        let res_vec = pmap_vec(xa_be_a64_par_compile_packed_chunk, tasks);
        let new_id = (id0 + ((nworkers + 1) * id_step));
        xa_be_a64_par_merge_packed_res(res_vec, 0, nworkers, cmod, new_id, None, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod))
    }
}

/// Analyze only the raw forms that can affect the single-value return summary. The lowered worker audit
/// below makes this prediction safe even if a future Alien-S construct is not recognized here.
// local
fn xa_be_a64_rt_sv_body(xs: Val, next: Val, deps: Val, fn_lbl_map: Val) -> Val {
    if xs.is_none() {
        if next.is_none() {
            cons(true, deps)
        } else {
            xa_be_a64_rt_sv_body(head(next), tail(next), deps, fn_lbl_map)
        }
    } else if (!pairp(head(xs))) {
        xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
    } else {
        let f = head(xs);
        let op = head(f);
        let __xar_case_k = op;
        if __xar_case_k == sym("ret") {
            if pairp(tail(tail(f))) {
                None
            } else {
                xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
            }
        } else if __xar_case_k == sym("tailcall-clo") {
            None
        } else if __xar_case_k == sym("tailcall") {
            let nm = xa_air_rt_lbl_str(head(tail(f)));
            if al_truthy(&(xa_air_rt_nogc_ext_p(nm))) {
                if al_truthy(&(xa_be_a64_peep_rt_sv_p(nm))) {
                    xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
                } else {
                    None
                }
            } else {
                xa_be_a64_rt_sv_body(tail(xs), next, cons(xa_be_a64_fn_lbl(nm, fn_lbl_map), deps), fn_lbl_map)
            }
        } else if __xar_case_k == sym("impl") {
            xa_be_a64_rt_sv_body(xa_air_rt_pick_impl(tail(f), "aarch64"), cons(tail(xs), next), deps, fn_lbl_map)
        } else {
            xa_be_a64_rt_sv_body(f, cons(tail(xs), next), deps, fn_lbl_map)
        }
    }
}

/// Seed the shared return map and tail dependencies with the original (not lowered) runtime form order.
// local
fn xa_be_a64_rt_sv_init(rforms: Val, fn_lbl_map: Val, sv_m: Val, deps: Val) -> Val {
    if rforms.is_none() {
        xa_be_a64_sv_fixpoint(deps, sv_m)
    } else {
        let hdr = xa_air_rt_parse_routine_hdr(head(rforms));
        let nm = xa_be_a64_fn_lbl(head(hdr), fn_lbl_map);
        let r = xa_be_a64_rt_sv_body(nth(4, hdr), None, None, fn_lbl_map);
        if r.is_none() {
            xa_be_a64_rt_sv_init(tail(rforms), fn_lbl_map, sv_m, deps)
        } else {
            xa_be_a64_rt_sv_init(tail(rforms), fn_lbl_map, map_put(sv_m, nm, true), (if tail(r).is_none() { deps } else { cons(cons(nm, tail(r)), deps) }))
        }
    }
}

/// Confirm global predictions against each lowered AIR-L function and the same tail dependency relation.
// local
fn xa_be_a64_rt_sv_matches_p(fns: Val, fn_lbl_map: Val, sv_m: Val) -> Val {
    if fns.is_none() {
        true
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nm = xa_be_a64_fn_lbl(xa_air_fn_name(fn_), fn_lbl_map);
        let r = xa_be_a64_sv_scan_blks(blks, 0, xa_air_v_nblks(blks), fn_lbl_map, None);
        let ok = (if al_truthy(&(head(r))) { xa_be_a64_sv_deps_ok_p(tail(r), sv_m) } else { None });
        if ((!ok.is_none()) == sv_m.contains_key(nm)) {
            xa_be_a64_rt_sv_matches_p(tail(fns), fn_lbl_map, sv_m)
        } else {
            None
        }
    }
}

/// Build round-robin balanced AArch64 runtime worker tasks from bucket map `bmap`.
// local
fn xa_be_a64_rr_rt_tasks(bmap: Val, k: Val, nworkers: Val, id0: Val, id_step: Val, cmod: Val, fn_lbl_map: Val, data_map: Val, fast_p: Val, shared: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_be_a64_rr_rt_tasks(bmap, al_wrap((k + 1)), nworkers, id0, id_step, cmod, fn_lbl_map, data_map, fast_p, shared, cons(
            vec![
                (id0 + ((k + 1) * id_step)),
                reverse(xa_sb_get_val(k, bmap)),
                cmod,
                fn_lbl_map,
                data_map,
                fast_p,
                None,
                shared
            ],
            acc
        ))
    }
}

/// Lower and assemble one trusted runtime slice on the same worker, keeping AIR-L off the handoff path.
// local
fn xa_be_a64_full_rt_chunk(task: Val) -> Val {
    let rt_lbls = nth(3, task);
    let shared = nth(7, task);
    let fns = xa_air_rt_lower_routines(nth(1, task), "aarch64", head(shared));
    let sv_m = tail(shared);
    let cm = xa_be_a64_cmod_chunk_init(nth(2, task), head(task));
    if al_truthy(&(xa_be_a64_rt_sv_matches_p(fns, rt_lbls, sv_m))) {
        xa_be_a64_compile_fns_packed_loop_sv(fns, rt_lbls, nth(4, task), cm, nth(5, task), None, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m)
    } else {
        None
    }
}

/// A prediction mismatch discards every packed worker result before linking.
// local
fn xa_be_a64_full_rt_lowered_p(chunks: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        if (!((al_at(chunks, i)).is_none())) {
            xa_be_a64_full_rt_lowered_p(chunks, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Partition runtime forms round-robin across workers, exchanging packed code instead of lowered AIR-L.
pub fn xa_be_a64_compile_full_rt_packed(rforms: Val, sigs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val) -> Val {
    let n = xa_list_len(rforms);
    let nworkers = (if (n >= 120) { 8 } else { 4 });
    let id0 = xa_cmod_xcmid(cmod);
    let id_step = 10000000;
    let sv_m = xa_be_a64_rt_sv_init(rforms, fn_lbl_map, HashMap::new(), None);
    if ((n < 48) || (!xa_cmod_sandbox_p(cmod).is_none())) {
        xa_be_a64_compile_mod_packed_par(xa_air_rt_lower_routines(rforms, "aarch64", sigs), fn_lbl_map, data_map, cmod, None, None)
    } else {
        let bmap = xa_air_rr_deal_loop(rforms, 0, nworkers, HashMap::new());
        let tasks = xa_be_a64_rr_rt_tasks(bmap, 0, nworkers, id0, id_step, cmod, fn_lbl_map, data_map, None, cons(sigs, sv_m), None);
        let res_vec = pmap_vec(xa_be_a64_full_rt_chunk, tasks);
        let new_id = al_wrap((id0 + al_wrap((al_wrap((nworkers + 1)) * id_step))));
        if al_truthy(&(xa_be_a64_full_rt_lowered_p(res_vec, 0, nworkers))) {
            xa_be_a64_par_merge_packed_res(res_vec, 0, nworkers, cmod, new_id, None, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod))
        } else {
            xa_be_a64_compile_mod_packed_par(xa_air_rt_lower_routines(rforms, "aarch64", sigs), fn_lbl_map, data_map, cmod, None, None)
        }
    }
}

/// Return true for known single-value Alien builtins guaranteed to return 1 value with `[x28+224] == 0`.
pub fn xa_be_a64_ast_sv_builtin_p(bn: Val) -> Val {
    (
        stringp(bn) &&
        (
            (bn.len() >= 1) &&
            (
                (bn == "+") ||
                (
                    (bn == "-") ||
                    (
                        (bn == "*") ||
                        (
                            (bn == "/") ||
                            (
                                (bn == "mod") ||
                                (
                                    (bn == "fx+") ||
                                    (
                                        (bn == "fx-") ||
                                        (
                                            (bn == "fx*") ||
                                            (
                                                (bn == "fx/") ||
                                                (
                                                    (bn == "fxmod") ||
                                                    (
                                                        (bn == "fxand") ||
                                                        (
                                                            (bn == "fxor") ||
                                                            (
                                                                (bn == "fxxor") ||
                                                                (
                                                                    (bn == "fxshl") ||
                                                                    (
                                                                        (bn == "fxshr") ||
                                                                        (
                                                                            (bn == "fx=") ||
                                                                            (
                                                                                (bn == "fx<") ||
                                                                                (
                                                                                    (bn == "fx<=") ||
                                                                                    (
                                                                                        (bn == "fx>") ||
                                                                                        (
                                                                                            (bn == "fx>=") ||
                                                                                            (
                                                                                                (bn == "=") ||
                                                                                                (
                                                                                                    (bn == "<") ||
                                                                                                    (
                                                                                                        (bn == "<=") ||
                                                                                                        (
                                                                                                            (bn == ">") ||
                                                                                                            (
                                                                                                                (bn == ">=") ||
                                                                                                                (
                                                                                                                    (bn == "eq") ||
                                                                                                                    (
                                                                                                                        (bn == "equal") ||
                                                                                                                        (
                                                                                                                            (bn == "null") ||
                                                                                                                            (
                                                                                                                                (bn == "not") ||
                                                                                                                                (
                                                                                                                                    (bn == "pairp") ||
                                                                                                                                    (
                                                                                                                                        (bn == "symbolp") ||
                                                                                                                                        (
                                                                                                                                            (bn == "stringp") ||
                                                                                                                                            (
                                                                                                                                                (bn == "numberp") ||
                                                                                                                                                (
                                                                                                                                                    (bn == "f64p") ||
                                                                                                                                                    (
                                                                                                                                                        (bn == "vecp") ||
                                                                                                                                                        (
                                                                                                                                                            (bn == "mapp") ||
                                                                                                                                                            (
                                                                                                                                                                (bn == "car") ||
                                                                                                                                                                (
                                                                                                                                                                    (bn == "cdr") ||
                                                                                                                                                                    (
                                                                                                                                                                        (bn == "cadr") ||
                                                                                                                                                                        (
                                                                                                                                                                            (bn == "cddr") ||
                                                                                                                                                                            (
                                                                                                                                                                                (bn == "caar") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (bn == "cdar") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (bn == "cons") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (bn == "list") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (bn == "vec") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (bn == "len") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (bn == "length") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (bn == "at") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (bn == "put") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (bn == "get") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (bn == "get-or") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (bn == "has") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (bn == "del") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (bn == "cat") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (bn == "sub") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (bn == "byte") ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (bn == "char-code") ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (bn == "char-code-at") ||
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (bn == "substring") ||
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            (bn == "reverse") ||
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                (bn == "string-append") ||
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    (bn == "string-downcase") ||
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        (bn == "bytes-concat") ||
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            (bn == "bytes-skip-ws") ||
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                (bn == "bytes-scan-atom") ||
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    (bn == "bytes-find-byte") ||
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        (bn == "bytes-find-html-special") ||
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            (bn == "str-range-to-sym") ||
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                (bn == "str-range-to-str") ||
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    (bn == "slice") ||
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (bn == "vec-ref") ||
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (bn == "vec-len") ||
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                (bn == "map") ||
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    (bn == "make-map") ||
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        (bn == "map-get") ||
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            (bn == "map-put") ||
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                (bn == "map-get-or") ||
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    (bn == "map-has") ||
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        (bn == "map-del") ||
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            (bn == "map-keys") ||
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                (bn == "map-len") ||
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    (bn == "int") ||
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        (bn == "str") ||
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            (bn == "sym") ||
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                (bn == "format-sexp") ||
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    (bn == "string-to-symbol") ||
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        (bn == "symbol-to-string") ||
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            (bn == "string-to-number") ||
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                (bn == "number-to-string") ||
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    (bn == "error") ||
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        (bn == "string-ref") ||
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            (bn == "append") ||
                                                                                                                                                                                                                                                                                                                                                                                            ((bn == "assoc") || ((bn == "nth") || ((bn == "elt") || (bn == "member"))))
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

/// Push tail expression of every `cond` clause onto the AST single-value scan stack.
pub fn xa_be_a64_ast_sv_push_cond(cls: Val, env: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl)))) {
            let tl = (if pairp(tail(cl)) { head(reverse(tail(cl))) } else { head(cl) });
            xa_be_a64_ast_sv_push_cond(tail(cls), env, cons(cons(tl, env), stk))
        } else {
            xa_be_a64_ast_sv_push_cond(tail(cls), env, stk)
        }
    }
}

/// Push tail expression of every `case` clause onto the AST single-value scan stack.
pub fn xa_be_a64_ast_sv_push_case(cls: Val, env: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xa_air_proper_list_p(cl))) && pairp(tail(cl))) {
            xa_be_a64_ast_sv_push_case(tail(cls), env, cons(cons(head(reverse(tail(cl))), env), stk))
        } else {
            xa_be_a64_ast_sv_push_case(tail(cls), env, stk)
        }
    }
}

/// Push every expression in `es` onto the AST single-value scan stack (used for `or`, where any arm may return).
pub fn xa_be_a64_ast_sv_push_all(es: Val, env: Val, stk: Val) -> Val {
    if es.is_none() {
        stk
    } else {
        xa_be_a64_ast_sv_push_all(tail(es), env, cons(cons(head(es), env), stk))
    }
}

/// Iteratively scan tail AST expressions of one function to verify single-value return; returns `(cons ok-p dep-lbls)`.
pub fn xa_be_a64_ast_sv_expr_loop(stk: Val, fn_sigs: Val, fn_lbl_map: Val, deps: Val) -> Val {
    if stk.is_none() {
        cons(true, deps)
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let env = tail(it);
        if ((!pairp(e)) || (!al_truthy(&(xa_air_proper_list_p(e))))) {
            xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
        } else if (!symbolp(head(e))) {
            cons(None, None)
        } else {
            let hn0 = symbol_to_string(head(e));
            let is_ali = xa_bi_alias_p(hn0);
            let hn = (if al_truthy(&(is_ali)) { xa_bi_name(hn0) } else { hn0 });
            let args = tail(e);
            if ((hn == "quote") ||
                (hn == "lambda") ||
                (hn == "__xa_vec_lit") ||
                (hn == "__xa_while") ||
                (hn == "__xa_setq") ||
                (hn == "__xa_raw_f64_struct") ||
                (hn == "__xa_raw_f64_ref") ||
                (hn == "__xa_raw_i64_struct") ||
                (hn == "__xa_raw_i64_ref") ||
                (hn == "__xa_plain_vec_p") ||
                (hn == "__xa_raw_f64_struct_p") ||
                (hn == "__xa_raw_i64_struct_p")) {
                xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
            } else if (hn == "values") {
                if (xa_list_len(args) == 1) {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    cons(None, None)
                }
            } else if (hn == "__xa_uniq") {
                xa_be_a64_ast_sv_expr_loop((if pairp(tail(args)) { cons(cons(nth(1, args), env), rem) } else { rem }), fn_sigs, fn_lbl_map, deps)
            } else if ((hn == "progn") || (hn == "with-arena") || (hn == "and")) {
                xa_be_a64_ast_sv_expr_loop((if args.is_none() { rem } else { cons(cons(head(reverse(args)), env), rem) }), fn_sigs, fn_lbl_map, deps)
            } else if (hn == "or") {
                xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_all(args, env, rem), fn_sigs, fn_lbl_map, deps)
            } else if (hn == "if") {
                if tail(args).is_none() {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    let s1 = cons(cons(nth(1, args), env), rem);
                    let s2 = (if pairp(tail(tail(args))) { cons(cons(nth(2, args), env), s1) } else { s1 });
                    xa_be_a64_ast_sv_expr_loop(s2, fn_sigs, fn_lbl_map, deps)
                }
            } else if (hn == "cond") {
                xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_cond(args, env, rem), fn_sigs, fn_lbl_map, deps)
            } else if (hn == "case") {
                if args.is_none() {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_case(tail(args), env, rem), fn_sigs, fn_lbl_map, deps)
                }
            } else if ((hn == "let") || (hn == "let*")) {
                if (args.is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    cons(None, None)
                } else {
                    let nenv = xa_air_l_bind_let_names(head(args), env);
                    let bdy = tail(args);
                    xa_be_a64_ast_sv_expr_loop((if bdy.is_none() { rem } else { cons(cons(head(reverse(bdy)), nenv), rem) }), fn_sigs, fn_lbl_map, deps)
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (args.is_none() || tail(args).is_none() || (!al_truthy(&(xa_air_proper_list_p(head(args)))))) {
                    cons(None, None)
                } else {
                    let nenv = xa_air_l_bind_sym_names(head(args), env);
                    let bdy = tail(tail(args));
                    xa_be_a64_ast_sv_expr_loop((if bdy.is_none() { rem } else { cons(cons(head(reverse(bdy)), nenv), rem) }), fn_sigs, fn_lbl_map, deps)
                }
            } else if (hn == "apply") {
                if (pairp(args) &&
                    symbolp(head(args)) &&
                    al_truthy(&({
                        let an0 = symbol_to_string(head(args));
                        let a_ali = xa_bi_alias_p(an0);
                        let an = (if al_truthy(&(a_ali)) { xa_bi_name(an0) } else { an0 });
                        if al_truthy(&((if al_truthy(&(a_ali)) { a_ali } else { (!(al_truthy(&(xa_sb_has_p(an0, env))))) }))) {
                            (
                                (an == "+") ||
                                (
                                    (an == "*") ||
                                    ((an == "list") || ((an == "vec") || ((an == "append") || (an == "string-append"))))
                                )
                            )
                        } else {
                            None
                        }
                    }))) {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    cons(None, None)
                }
            } else if ((hn == "catch-return") || (hn == "return-val") || (hn == "->>")) {
                cons(None, None)
            } else if al_truthy(&(is_ali)) {
                if al_truthy(&(xa_be_a64_ast_sv_builtin_p(hn))) {
                    xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                } else {
                    cons(None, None)
                }
            } else if al_truthy(&(xa_sb_has_p(hn, env))) {
                cons(None, None)
            } else if al_truthy(&(xa_sb_has_p(hn, fn_sigs))) {
                xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, cons(xa_be_a64_fn_lbl(hn, fn_lbl_map), deps))
            } else if al_truthy(&(xa_be_a64_ast_sv_builtin_p(hn))) {
                xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
            } else {
                cons(None, None)
            }
        }
    }
}

/// Initial scan of parsed top-level AST defs for single-value return eligibility in the fused parallel pipeline.
pub fn xa_be_a64_ast_sv_init(defs: Val, fn_sigs: Val, fn_lbl_map: Val, sv_m: Val, deps: Val) -> Val {
    if defs.is_none() {
        cons(sv_m, deps)
    } else {
        let d = head(defs);
        let fname = nth(0, d);
        let sig = xa_sb_get_val(fname, fn_sigs);
        let body = nth(4, d);
        let is_main = nth(5, d);
        if ((!al_truthy(&(is_main))) && (!sig.is_none()) && (!(nth(1, sig) > 1)) && pairp(body)) {
            let flbl = xa_be_a64_fn_lbl(fname, fn_lbl_map);
            let env0 = xa_air_l_seed_param_names_set(nth(9, d), HashMap::new());
            let sr = xa_be_a64_ast_sv_expr_loop(vec![cons(head(reverse(body)), env0)], fn_sigs, fn_lbl_map, None);
            if al_truthy(&(head(sr))) {
                xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, map_put(sv_m, flbl, true), (if tail(sr).is_none() { deps } else { cons(cons(flbl, tail(sr)), deps) }))
            } else {
                xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, sv_m, deps)
            }
        } else {
            xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, sv_m, deps)
        }
    }
}

/// Compute the conservative set of top-level user function labels guaranteed to return with `[x28+224] == 0`
/// for the fused parallel AArch64 pipeline (`>=64` defs).
pub fn xa_be_a64_compute_ast_sv_lbls(defs: Val, fn_sigs: Val, fn_lbl_map: Val) -> Val {
    let ir = xa_be_a64_ast_sv_init(defs, fn_sigs, fn_lbl_map, HashMap::new(), None);
    if tail(ir).is_none() {
        head(ir)
    } else {
        xa_be_a64_sv_fixpoint(tail(ir), head(ir))
    }
}

/// Partition top-level AST definitions into parallel tasks with disjoint label-id and data-id ranges
/// for the fused AST -> AIR-H -> AIR-L -> AArch64 packed pipeline (`prof` and `sv-m` ride along).
pub fn xa_be_a64_split_fused_chunks_loop(items: Val, k: Val, nworkers: Val, q: Val, r: Val, id0: Val, cmodp: Val, fn_sigs: Val, fn_lbl_map0: Val, top_fn: Val, prof: Val, sv_m: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ck = (q + (if (k < r) { 1 } else { 0 }));
        let pr = xa_be_a64_par_take_drop(items, ck, None);
        let task = vec![
            k,
            (id0 + ((k + 1) * 10000000)),
            ((k + 1) * 1000000),
            head(pr),
            cmodp,
            fn_sigs,
            fn_lbl_map0,
            top_fn,
            prof,
            sv_m
        ];
        xa_be_a64_split_fused_chunks_loop(tail(pr), (k + 1), nworkers, q, r, id0, cmodp, fn_sigs, fn_lbl_map0, top_fn, prof, sv_m, cons(task, acc))
    }
}

/// Deduplicate string runtime references incrementally into `(seen . acc)` while streaming fused chunks.
pub fn xa_be_a64_dedup_refs_loop(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(seen, acc)
    } else {
        let x = head(xs);
        if (stringp(x) && (!seen.contains_key(x))) {
            xa_be_a64_dedup_refs_loop(tail(xs), map_put(seen, x, true), cons(x, acc))
        } else {
            xa_be_a64_dedup_refs_loop(tail(xs), seen, acc)
        }
    }
}

/// Run per-function AIR-H opt, H2L lowering, AIR-L opt, optional `--profile` fid tagging, incremental ref/bclo/JIT
/// scanning, AArch64 codegen (with module `sv-m`), and streaming assembly in one fused pass.
pub fn xa_be_a64_par_fused_chunk_loop(hfuncs: Val, data_kinds: Val, funs: Val, top_fn: Val, prof: Val, sv_m: Val, fn_lbl_map: Val, data_map: Val, bclo_tbl: Val, mod_: Val, sst: Val, target: Val, jit_p: Val, bclo_seen: Val, bclo_acc: Val, rt_seen: Val, rt_acc: Val) -> Val {
    if hfuncs.is_none() {
        vec![mod_, sst, jit_p, bclo_seen, bclo_acc, rt_acc]
    } else {
        let afn1 = xa_air_opt_h_fn_dk(head(hfuncs), data_kinds);
        let afn2 = xa_air_h2l_fn_with_data(afn1, data_kinds);
        let afn3 = xa_air_opt_l_fn(afn2);
        let afn4 = (if prof.is_none() { afn3 } else { xa_air_attach_prof_fid_one(afn3, funs, top_fn) });
        let blks = xa_air_fn_blocks(afn4);
        let nb = xa_air_v_nblks(blks);
        let fn_refs = (if al_truthy(&(jit_p)) { None } else { xa_air_rt_shake_scan_blks(blks, 0, nb, None) });
        let br = if al_truthy(&(jit_p)) {
            cons(bclo_seen, bclo_acc)
        } else {
            xa_air_rt_collect_blks_bclos(blks, 0, nb, bclo_tbl, bclo_seen, bclo_acc)
        };
        let nb_seen = head(br);
        let nb_acc = tail(br);
        let jit1 = if al_truthy(&(jit_p)) {
            jit_p
        } else {
            al_or(
                xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn4)),
                || al_or(
                    xa_air_m4b_any_full_runtime_ref_p(fn_refs),
                    || (if (!(al_eq(nb_acc, bclo_acc))) { xa_air_m4b_any_full_runtime_ref_p(nb_acc) } else { None })
                )
            )
        };
        let rr = if al_truthy(&(jit1)) {
            cons(rt_seen, rt_acc)
        } else {
            xa_be_a64_dedup_refs_loop(fn_refs, rt_seen, rt_acc)
        };
        let res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
            afn4,
            fn_lbl_map,
            data_map,
            mod_,
            None,
            None,
            target,
            sv_m,
            sym("local")
        );
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let new_mod = nth(1, payload);
            let fn_ir = xa_be_a64_qs_guard_fn_ir(nth(0, payload), new_mod, mod_);
            let nsst = xa_be_a64_stream_add_fn_ir(fn_ir, 0, sst);
            xa_be_a64_par_fused_chunk_loop(tail(hfuncs), data_kinds, funs, top_fn, prof, sv_m, fn_lbl_map, data_map, bclo_tbl, xa_be_a64_cmod_reset_code(new_mod), nsst, target, jit1, nb_seen, nb_acc, head(rr), tail(rr))
        }
    }
}

/// Worker entry point for large programs (>=64 defs): lowers AST defs through AIR to a packed AArch64 chunk
/// and streams runtime shaker references, builtin closure refs, and JIT usage flags incrementally.
pub fn xa_be_a64_par_fused_chunk(task: Val) -> Val {
    let k = nth(0, task);
    let base_id = nth(1, task);
    let base_did = nth(2, task);
    let chunk_defs = nth(3, task);
    let cmodp = nth(4, task);
    let fn_sigs = nth(5, task);
    let fn_lbl_map0 = nth(6, task);
    let top_fn = nth(7, task);
    let prof = nth(8, task);
    let sv_m = (if (xa_list_len(task) > 9) { nth(9, task) } else { None });
    let st0 = xa_air_l_mk_st(fn_sigs, HashMap::new(), None, base_did);
    let st0a = xa_air_l_st_set_opts(st0, true, None, None, top_fn);
    let lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, None);
    if al_truthy(&(xa_air_err_p(lr))) {
        panic!("{}", tail(lr));
    } else {
        let hfuncs = head(tail(lr));
        let chunk_data = tail(tail(lr));
        let data_map = xa_air_build_data_map_loop(chunk_data, HashMap::new());
        let data_kinds = xa_air_h2l_build_data_kinds(chunk_data, HashMap::new());
        let objpfx = concat("_c", concat(k.to_string(), "_"));
        let fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(hfuncs, fn_lbl_map0, objpfx, 0);
        let m0a = xa_be_a64_cmod_chunk_init(cmodp, base_id);
        let m0 = xa_be_a64_cmod_set_data(
            m0a,
            xa_air_emit_lam_clos_loop(hfuncs, fn_lbl_map, top_fn, fn_lbl_map0, xa_cmod_xcmdata(m0a))
        );
        let bclo_tbl = xa_air_rt_bclo_table();
        let target = xa_air_ra_target_a64();
        let res = xa_be_a64_par_fused_chunk_loop(hfuncs, data_kinds, xa_cmod_xcmfuns(m0), top_fn, prof, sv_m, fn_lbl_map, data_map, bclo_tbl, m0, xa_be_a64_stream_new(0, None), target, None, HashMap::new(), None, HashMap::new(), None);
        let mf = nth(0, res);
        let csst = nth(1, res);
        let jit0 = nth(2, res);
        let bseen0 = nth(3, res);
        let bacc0 = nth(4, res);
        let rt_refs = nth(5, res);
        let chunk = xa_be_a64_stream_finish_chunk(csst);
        let b1 = if al_truthy(&(jit0)) {
            cons(bseen0, bacc0)
        } else {
            xa_air_rt_scan_sexp_bclos(chunk_data, bclo_tbl, bseen0, bacc0)
        };
        let b2 = if al_truthy(&(jit0)) {
            b1
        } else {
            xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(mf), bclo_tbl, head(b1), tail(b1))
        };
        let b3 = if al_truthy(&(jit0)) {
            b2
        } else {
            xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(mf), bclo_tbl, head(b2), tail(b2))
        };
        let bclo_refs = (if al_truthy(&(jit0)) { None } else { reverse(tail(b3)) });
        let uses_jit_p = (if al_truthy(&(jit0)) { jit0 } else { xa_air_m4b_any_full_runtime_ref_p(bclo_refs) });
        let u_refs = (if al_truthy(&(uses_jit_p)) { None } else { rt_refs });
        xa_air_ok(vec![chunk, mf, u_refs, bclo_refs, uses_jit_p])
    }
}

/// Merge results of fused parallel workers (packed chunks, cmod interns, runtime refs, bclo refs, JIT flag).
pub fn xa_be_a64_par_merge_fused_res(res_vec: Val, idx: Val, nchunks: Val, cmod: Val, new_id: Val, chunks_rev: Val, urefs_rev: Val, bclo_refs: Val, uses_jit_p: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val) -> Val {
    if (idx >= nchunks) {
        xa_air_ok(
            vec![
                reverse(chunks_rev),
                xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data),
                reverse(urefs_rev),
                bclo_refs,
                uses_jit_p
            ]
        )
    } else {
        let cr = al_at(res_vec, idx);
        if al_truthy(&(xa_air_err_p(cr))) {
            cr
        } else {
            let pl = tail(cr);
            let ch = nth(0, pl);
            let cm = nth(1, pl);
            let curefs = nth(2, pl);
            let cbclos = nth(3, pl);
            let cjit = nth(4, pl);
            let csymord = xa_cmod_xcmsymord(cm);
            let cstrord = xa_cmod_xcmstrord(cm);
            let cbigord = xa_cmod_xcmbigord(cm);
            let cquos = xa_cmod_xcmquos(cm);
            let cdata = xa_cmod_xcmdata(cm);
            xa_be_a64_par_merge_fused_res(res_vec, al_wrap((idx + 1)), nchunks, xa_dws_merge_dbg_cm(cmod, cm), new_id, cons(ch, chunks_rev), xa_rev_prepend(curefs, urefs_rev), xa_be_a64_merge_bclos(bclo_refs, cbclos), (if al_truthy(&(uses_jit_p)) { uses_jit_p } else { cjit }), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(cquos, quos), xa_append_fast(cdata, data))
        }
    }
}

/// Verify and parallel-compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
pub fn xa_be_a64_compile_mod_par_opts(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val, verify_p: Val, check_p: Val) -> Val {
    let vres = if al_truthy(&(verify_p)) {
        xa_air_verify_mod_opts(air_l_mod, allow_priv_p)
    } else {
        vec![true, None]
    };
    if (nth(0, vres)).is_none() {
        xa_air_err(concat("AIR module verification failed: ", xa_be_a64_join_errs(nth(1, vres))))
    } else {
        let dm = xa_be_a64_build_data_map_loop(xa_air_mod_data(air_l_mod), HashMap::new());
        xa_be_a64_compile_mod_par(xa_air_mod_funcs(air_l_mod), fn_lbl_map, dm, cmod, fast_ra_p, check_p)
    }
}

/// Verify and sequentially compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
pub fn xa_be_a64_compile_mod_full_opts(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val, verify_p: Val, check_p: Val) -> Val {
    let vres = if al_truthy(&(verify_p)) {
        xa_air_verify_mod_opts(air_l_mod, allow_priv_p)
    } else {
        vec![true, None]
    };
    if (nth(0, vres)).is_none() {
        xa_air_err(concat("AIR module verification failed: ", xa_be_a64_join_errs(nth(1, vres))))
    } else {
        let dm = xa_be_a64_build_data_map_loop(xa_air_mod_data(air_l_mod), HashMap::new());
        xa_be_a64_compile_mod_loop_opts(
            xa_air_mod_funcs(air_l_mod),
            fn_lbl_map,
            dm,
            cmod,
            fast_ra_p,
            check_p,
            None
        )
    }
}

/// Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
pub fn xa_be_a64_compile_mod_opts(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val, allow_priv_p: Val) -> Val {
    xa_be_a64_compile_mod_full_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, true, true)
}

/// Public entry point to verify and compile a standard AIR-L module to AArch64 IR lists.
pub fn xa_be_a64_compile_mod(air_l_mod: Val, fn_lbl_map: Val, cmod: Val, fast_ra_p: Val) -> Val {
    xa_be_a64_compile_mod_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, None)
}

