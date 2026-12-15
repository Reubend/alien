// [Alien pure view (rust) | 60 fns, 0 structs | 0 effectful]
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

/// Emit nil-fill (tagged 7) for all M counted GC slots [rbp-16 .. rbp-8*(M+1)] in one non-allocating block.
pub fn xa_be_x64_tramp_nil_slots(idx: Val, m: Val, acc: Val) -> Val {
    if (idx >= m) {
        acc
    } else {
        xa_be_x64_tramp_nil_slots(al_wrap((idx + 1)), m, cons(vec![142, 5, al_wrap((-16 - al_wrap((idx * 8)))), 7], acc))
    }
}

/// Save a list of TC offsets into [rbp + base-off - idx*8] onto reversed IR accumulator.
pub fn xa_be_x64_tramp_save_tc(offs: Val, idx: Val, base_off: Val, acc: Val) -> Val {
    if offs.is_none() {
        acc
    } else {
        let tc_off = head(offs);
        let slot_off = al_wrap((base_off - al_wrap((idx * 8))));
        let __th_1 = acc;
        let __th_2 = cons(vec![70, 11, tc_off], __th_1);
        let __th_3 = cons(vec![3, 5, slot_off, 11], __th_2);
        xa_be_x64_tramp_save_tc(tail(offs), al_wrap((idx + 1)), base_off, __th_3)
    }
}

/// Restore a list of TC offsets from [rbp + base-off - idx*8] onto reversed IR accumulator.
pub fn xa_be_x64_tramp_restore_tc(offs: Val, idx: Val, base_off: Val, acc: Val) -> Val {
    if offs.is_none() {
        acc
    } else {
        let tc_off = head(offs);
        let slot_off = al_wrap((base_off - al_wrap((idx * 8))));
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 11, 5, slot_off], __th_1);
        let __th_3 = cons(vec![71, tc_off, 11], __th_2);
        xa_be_x64_tramp_restore_tc(tail(offs), al_wrap((idx + 1)), base_off, __th_3)
    }
}

/// Emit host gs: restoration sequence (restoring previous TC[70032] and host old_gs) using r10 = outer_c_rsp;
/// skips wrgsbase / arch_prctl when old_gs == tc (already installed).
pub fn xa_be_x64_tramp_emit_gs_restore(lprctl: Val, ldone: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![2, 11, 10, 128], __th_1);
    let __th_3 = cons(vec![71, 70032, 11], __th_2);
    let __th_4 = cons(vec![2, 6, 10, 112], __th_3);
    let __th_5 = cons(vec![2, 11, 10, 120], __th_4);
    let __th_6 = cons(vec![22, 6, 11], __th_5);
    let __th_7 = cons(vec![5, "e", ldone], __th_6);
    let __th_8 = cons(vec![16, 11, "rt_has_fsgsbase"], __th_7);
    let __th_9 = cons(vec![10, 11, 0], __th_8);
    let __th_10 = cons(vec![5, "e", lprctl], __th_9);
    let __th_11 = cons(vec![178, 6], __th_10);
    let __th_12 = cons(vec![7, ldone], __th_11);
    let __th_13 = cons(vec![0, lprctl], __th_12);
    let __th_14 = cons(vec![4, 0, 158], __th_13);
    let __th_15 = cons(vec![4, 7, 4097], __th_14);
    let __th_16 = cons(vec![53], __th_15);
    cons(vec![0, ldone], __th_16)
}

/// Save only the incoming C GPR argument registers (0..ngpr-1) into [rsp + 0..40].
pub fn xa_be_x64_tramp_save_gprs(i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let reg = nth(i, vec![7, 6, 2, 1, 8, 9]);
        xa_be_x64_tramp_save_gprs(al_wrap((i + 1)), n, cons(vec![3, 4, al_wrap((i * 8)), reg], acc))
    }
}

/// Save only the incoming C XMM argument registers (0..nfpr-1) into [rsp + 48..104].
pub fn xa_be_x64_tramp_save_fprs(i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_be_x64_tramp_save_fprs(al_wrap((i + 1)), n, cons(vec![96, 4, al_wrap((48 + al_wrap((i * 8)))), i], acc))
    }
}

/// Load marshaled Alien val arguments from GC slots [rbp - 16 - idx*8] into Alien SysV GPR arg registers (and gs:[512..] if >6 args).
pub fn xa_be_x64_tramp_load_alien_args(idx: Val, n: Val, acc: Val) -> Val {
    if (idx >= n) {
        if (n > 6) {
            cons(vec![150, 200, al_wrap((n - 6))], acc)
        } else {
            acc
        }
    } else {
        let slot_off = al_wrap((-16 - al_wrap((idx * 8))));
        if (idx < 6) {
            let reg = nth(idx, vec![7, 6, 2, 1, 8, 9]);
            xa_be_x64_tramp_load_alien_args(al_wrap((idx + 1)), n, cons(vec![2, reg, 5, slot_off], acc))
        } else {
            let ex_off = al_wrap((512 + al_wrap((al_wrap((idx - 6)) * 8))));
            let __th_1 = acc;
            let __th_2 = cons(vec![2, 11, 5, slot_off], __th_1);
            let __th_3 = cons(vec![71, ex_off, 11], __th_2);
            xa_be_x64_tramp_load_alien_args(al_wrap((idx + 1)), n, __th_3)
        }
    }
}

/// Emit return-value unmarshaling from GC slot [rbp - 16] into C-side save slot [outer_c_rsp + 0],
/// inlining the fixnum fast path for i64/int/u64/c-ptr returns.
pub fn xa_be_x64_tramp_unmarshal_ret(ret_ty: Val, outer_off: Val, c_sym: Val, acc: Val) -> Val {
    if (ret_ty == "void") {
        acc
    } else if ((ret_ty == "i64") || (ret_ty == "int")) {
        let l_sl = concat(".Ltramp_ri64s_", c_sym);
        let l_dn = concat(".Ltramp_ri64d_", c_sym);
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![1, 11, 7], __th_2);
        let __th_4 = cons(vec![4, 10, 7], __th_3);
        let __th_5 = cons(vec![28, 11, 10], __th_4);
        let __th_6 = cons(vec![5, "ne", l_sl], __th_5);
        let __th_7 = cons(vec![1, 0, 7], __th_6);
        let __th_8 = cons(vec![36, 0, 3], __th_7);
        let __th_9 = cons(vec![7, l_dn], __th_8);
        let __th_10 = cons(vec![0, l_sl], __th_9);
        let __th_11 = cons(vec![9, "rt_ffi_val_to_i64"], __th_10);
        let __th_12 = cons(vec![0, l_dn], __th_11);
        let __th_13 = cons(vec![2, 10, 5, outer_off], __th_12);
        cons(vec![3, 10, 0, 0], __th_13)
    } else if ((ret_ty == "u64") || (ret_ty == "c-ptr")) {
        let l_sl = concat(".Ltramp_ru64s_", c_sym);
        let l_dn = concat(".Ltramp_ru64d_", c_sym);
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![1, 11, 7], __th_2);
        let __th_4 = cons(vec![4, 10, 7], __th_3);
        let __th_5 = cons(vec![28, 11, 10], __th_4);
        let __th_6 = cons(vec![5, "ne", l_sl], __th_5);
        let __th_7 = cons(vec![10, 7, 0], __th_6);
        let __th_8 = cons(vec![5, "l", l_sl], __th_7);
        let __th_9 = cons(vec![1, 0, 7], __th_8);
        let __th_10 = cons(vec![36, 0, 3], __th_9);
        let __th_11 = cons(vec![7, l_dn], __th_10);
        let __th_12 = cons(vec![0, l_sl], __th_11);
        let __th_13 = cons(vec![9, "rt_ffi_val_to_u64"], __th_12);
        let __th_14 = cons(vec![0, l_dn], __th_13);
        let __th_15 = cons(vec![2, 10, 5, outer_off], __th_14);
        cons(vec![3, 10, 0, 0], __th_15)
    } else if (ret_ty == "i32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_i32"], __th_2);
        let __th_4 = cons(vec![2, 10, 5, outer_off], __th_3);
        cons(vec![3, 10, 0, 0], __th_4)
    } else if (ret_ty == "u32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_u32"], __th_2);
        let __th_4 = cons(vec![2, 10, 5, outer_off], __th_3);
        cons(vec![3, 10, 0, 0], __th_4)
    } else if (ret_ty == "bool") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 11, 5, -16], __th_1);
        let __th_3 = cons(vec![10, 11, 7], __th_2);
        let __th_4 = cons(vec![140, "ne", 0], __th_3);
        let __th_5 = cons(vec![141, 0], __th_4);
        let __th_6 = cons(vec![2, 10, 5, outer_off], __th_5);
        cons(vec![3, 10, 0, 0], __th_6)
    } else if (ret_ty == "f64") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_f64"], __th_2);
        let __th_4 = cons(vec![2, 10, 5, outer_off], __th_3);
        cons(vec![96, 10, 0, 0], __th_4)
    } else if (ret_ty == "f32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_f64"], __th_2);
        let __th_4 = cons(vec![117, 0, 0], __th_3);
        let __th_5 = cons(vec![2, 10, 5, outer_off], __th_4);
        cons(vec![115, 10, 0, 0], __th_5)
    } else {
        panic!("{}", concat("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: ", ret_ty));
    }
}

/// Emit SysV gs: x86-64 C-ABI export trampoline IR by delegating to the unified FFI v2 trampoline.
pub fn xa_be_x64_emit_export_c_tramp_lbl_opts(export_decl: Val, lib_pfx: Val, alien_fn_lbl: Val) -> Val {
    xa_be_x64_emit_export_c_tramp_sysv_v2_err(xa_ffi_exp_c_sym(export_decl), if stringp(alien_fn_lbl) {
        alien_fn_lbl
    } else {
        xa_ffi_exp_alien_fn(export_decl).to_string()
    }, xa_ffi_exp_params(export_decl), xa_ffi_exp_ret(export_decl).to_string(), None, xa_ffi_exp_on_error(export_decl))
}

/// Emit x86-64 C-ABI export trampoline IR for one export-c declaration targeting resolved AIR label alien-fn-lbl.
pub fn xa_be_x64_emit_export_c_tramp_lbl(export_decl: Val, lib_pfx: Val, alien_fn_lbl: Val) -> Val {
    xa_be_x64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, alien_fn_lbl)
}

/// Emit x86-64 C-ABI export trampoline IR for one export-c declaration per §§5.3-5.4.
pub fn xa_be_x64_emit_export_c_tramp(export_decl: Val, lib_pfx: Val) -> Val {
    xa_be_x64_emit_export_c_tramp_lbl(export_decl, lib_pfx, xa_ffi_exp_alien_fn(export_decl).to_string())
}

/// Emit the 13 R2 ext-bytes C-ABI tail-jump wrappers with `--lib-prefix` applied.
pub fn xa_be_x64_emit_eb_lifecycle_wrappers(pfx: Val) -> Val {
    vec![
        vec![0, concat(pfx, "alien_ext_bytes_registry_init")],
        vec![7, "rt_lib_ext_bytes_registry_init"],
        vec![0, concat(pfx, "alien_ext_bytes_bind_registry")],
        vec![7, "rt_lib_ext_bytes_bind_registry"],
        vec![0, concat(pfx, "alien_ext_bytes_disable_host_reg")],
        vec![7, "rt_lib_ext_bytes_disable_host_reg"],
        vec![0, concat(pfx, "alien_ext_bytes_set_va_cap")],
        vec![7, "rt_lib_ext_bytes_set_va_cap"],
        vec![0, concat(pfx, "alien_ext_bytes_va_reserve")],
        vec![7, "rt_lib_ext_bytes_va_reserve"],
        vec![0, concat(pfx, "alien_ext_bytes_va_release")],
        vec![7, "rt_lib_ext_bytes_va_release"],
        vec![0, concat(pfx, "alien_ext_bytes_va_quarantine_raw")],
        vec![7, "rt_lib_ext_bytes_va_quarantine_raw"],
        vec![0, concat(pfx, "alien_ext_bytes_register")],
        vec![7, "rt_lib_ext_bytes_register"],
        vec![0, concat(pfx, "alien_ext_bytes_pin")],
        vec![7, "rt_lib_ext_bytes_pin"],
        vec![0, concat(pfx, "alien_ext_bytes_unpin")],
        vec![7, "rt_lib_ext_bytes_unpin"],
        vec![0, concat(pfx, "alien_ext_bytes_revoke")],
        vec![7, "rt_lib_ext_bytes_revoke"],
        vec![0, concat(pfx, "alien_ext_bytes_force_revoke_tag")],
        vec![7, "rt_lib_ext_bytes_force_revoke_tag"],
        vec![0, concat(pfx, "alien_ext_bytes_force_revoke_thread")],
        vec![7, "rt_lib_ext_bytes_force_revoke_thread"]
    ]
}

/// Emit the 5 core C-ABI library lifecycle wrappers (plus 13 R2 ext-bytes wrappers when `eb-p`), `rt_lib_enter`, and `rt_lib_run_init_on_tc`.
pub fn xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx: Val, eb_p: Val) -> Val {
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    xa_append_fast(
        (if al_truthy(&(eb_p)) { xa_be_x64_emit_eb_lifecycle_wrappers(pfx) } else { None }),
        vec![
            vec![0, concat(pfx, "alien_abi_version")],
            vec![4, 0, 1],
            vec![21],
            vec![0, concat(pfx, "alien_lib_init")],
            vec![7, "rt_lib_init"],
            vec![0, concat(pfx, "alien_lib_thread_detach")],
            vec![7, "rt_lib_thread_detach"],
            vec![0, concat(pfx, "alien_lib_thread_trim")],
            vec![7, "rt_lib_thread_trim"],
            vec![0, concat(pfx, "alien_lib_shutdown")],
            vec![7, "rt_lib_shutdown"],
            vec![0, concat(pfx, "alien_last_error")],
            vec![7, "rt_lib_last_error"],
            vec![0, "rt_lib_enter"],
            vec![12, 4, 8],
            vec![16, 0, "rt_lib_init_state"],
            vec![10, 0, 1],
            vec![5, "ne", ".Lrt_lib_enter_slow"],
            vec![16, 7, "rt_lib_tc_key"],
            vec![9, "pthread_getspecific"],
            vec![28, 0, 0],
            vec![5, "e", ".Lrt_lib_enter_slow"],
            vec![0, ".Lrt_lib_enter_got"],
            vec![16, 11, "rt_has_fsgsbase"],
            vec![28, 11, 11],
            vec![5, "e", ".Lrt_lib_enter_prctl"],
            vec![177, 2],
            vec![22, 0, 2],
            vec![5, "e", ".Lrt_lib_enter_gs_done"],
            vec![178, 0],
            vec![0, ".Lrt_lib_enter_gs_done"],
            vec![11, 4, 8],
            vec![21],
            vec![0, ".Lrt_lib_enter_slow"],
            vec![9, "rt_lib_attach_tc_slow"],
            vec![28, 0, 0],
            vec![5, "ne", ".Lrt_lib_enter_got"],
            vec![163, 2, 2],
            vec![11, 4, 8],
            vec![21],
            vec![0, ".Lrt_lib_enter_prctl"],
            vec![1, 8, 0],
            vec![12, 4, 16],
            vec![4, 0, 158],
            vec![4, 7, 4100],
            vec![1, 6, 4],
            vec![53],
            vec![2, 2, 4, 0],
            vec![22, 8, 2],
            vec![5, "e", ".Lrt_lib_enter_prdone"],
            vec![4, 0, 158],
            vec![4, 7, 4097],
            vec![1, 6, 8],
            vec![53],
            vec![2, 2, 4, 0],
            vec![0, ".Lrt_lib_enter_prdone"],
            vec![1, 0, 8],
            vec![11, 4, 24],
            vec![21],
            vec![0, "rt_lib_run_init_on_tc"],
            vec![18, 3],
            vec![18, 5],
            vec![18, 12],
            vec![18, 13],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 24],
            vec![3, 4, 8, 7],
            vec![16, 11, "rt_has_fsgsbase"],
            vec![10, 11, 0],
            vec![5, "e", ".Lrt_init_gs_prctl"],
            vec![177, 2],
            vec![3, 4, 0, 2],
            vec![178, 7],
            vec![7, ".Lrt_init_gs_done"],
            vec![0, ".Lrt_init_gs_prctl"],
            vec![4, 0, 158],
            vec![4, 7, 4100],
            vec![1, 6, 4],
            vec![53],
            vec![4, 0, 158],
            vec![4, 7, 4097],
            vec![2, 6, 4, 8],
            vec![53],
            vec![0, ".Lrt_init_gs_done"],
            vec![2, 2, 4, 0],
            vec![71, 70032, 2],
            vec![70, 12, 70016],
            vec![70, 13, 70024],
            vec![4, 3, 7],
            vec![4, 14, 7],
            vec![4, 15, 7],
            vec![1, 10, 4],
            vec![20, 0],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 16],
            vec![3, 5, -16, 10],
            vec![71, 344, 5],
            vec![71, 352, 4],
            vec![15, 11, ".Lrt_init_catch"],
            vec![71, 360, 11],
            vec![150, 320, 3],
            vec![9, "rt_lib_init_globals_on_tc"],
            vec![71, 70016, 12],
            vec![71, 70024, 13],
            vec![2, 10, 5, -16],
            vec![1, 4, 10],
            vec![4, 3, 0],
            vec![7, ".Lrt_init_restore_gs"],
            vec![0, ".Lrt_init_catch"],
            vec![4, 3, 7],
            vec![4, 14, 7],
            vec![4, 15, 7],
            vec![1, 7, 0],
            vec![9, "rt_ffi_set_last_err_val"],
            vec![4, 7, 0],
            vec![9, "rt_ffi_cleanup_unwind"],
            vec![71, 70016, 12],
            vec![71, 70024, 13],
            vec![2, 10, 5, -16],
            vec![1, 4, 10],
            vec![4, 3, -1],
            vec![0, ".Lrt_init_restore_gs"],
            vec![2, 6, 4, 0],
            vec![16, 11, "rt_has_fsgsbase"],
            vec![10, 11, 0],
            vec![5, "e", ".Lrt_init_rs_prctl"],
            vec![178, 6],
            vec![7, ".Lrt_init_done"],
            vec![0, ".Lrt_init_rs_prctl"],
            vec![4, 0, 158],
            vec![4, 7, 4097],
            vec![53],
            vec![0, ".Lrt_init_done"],
            vec![1, 0, 3],
            vec![11, 4, 24],
            vec![19, 15],
            vec![19, 14],
            vec![19, 13],
            vec![19, 12],
            vec![19, 5],
            vec![19, 3],
            vec![21]
        ]
    )
}

/// Compatibility wrapper emitting all 18 x86-64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
pub fn xa_be_x64_emit_lib_lifecycle_wrappers(lib_pfx: Val) -> Val {
    xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx, true)
}

/// Link a newly started standalone pthread's TC (`rbx`) into `rt_sa_thr_head` under `rt_sa_thr_lock`.
// local
fn xa_be_x64_pthread_sa_link_ir() -> Val {
    vec![
        vec![3, 3, 70088, 4],
        vec![15, 11, "rt_sa_thr_lock"],
        vec![0, ".Lrt_thr_sa_lk1"],
        vec![4, 0, 1],
        vec![73, 11, 0, 0],
        vec![28, 0, 0],
        vec![5, "e", ".Lrt_thr_sa_in"],
        vec![75],
        vec![7, ".Lrt_thr_sa_lk1"],
        vec![0, ".Lrt_thr_sa_in"],
        vec![16, 10, "rt_sa_thr_head"],
        vec![3, 3, 70096, 10],
        vec![142, 3, 70104, 0],
        vec![28, 10, 10],
        vec![5, "e", ".Lrt_thr_sa_h1"],
        vec![3, 10, 70104, 3],
        vec![0, ".Lrt_thr_sa_h1"],
        vec![17, "rt_sa_thr_head", 3],
        vec![142, 11, 0, 0]
    ]
}

/// Unlink an exiting standalone pthread's TC (`rbx`) from `rt_sa_thr_head` under `rt_sa_thr_lock`.
// local
fn xa_be_x64_pthread_sa_unlink_ir() -> Val {
    vec![
        vec![15, 11, "rt_sa_thr_lock"],
        vec![0, ".Lrt_thr_sa_lk2"],
        vec![4, 0, 1],
        vec![73, 11, 0, 0],
        vec![28, 0, 0],
        vec![5, "e", ".Lrt_thr_sa_out"],
        vec![75],
        vec![7, ".Lrt_thr_sa_lk2"],
        vec![0, ".Lrt_thr_sa_out"],
        vec![2, 10, 3, 70104],
        vec![2, 9, 3, 70096],
        vec![28, 10, 10],
        vec![5, "e", ".Lrt_thr_sa_unh"],
        vec![3, 10, 70096, 9],
        vec![7, ".Lrt_thr_sa_unn"],
        vec![0, ".Lrt_thr_sa_unh"],
        vec![17, "rt_sa_thr_head", 9],
        vec![0, ".Lrt_thr_sa_unn"],
        vec![28, 9, 9],
        vec![5, "e", ".Lrt_thr_sa_done"],
        vec![3, 9, 70104, 10],
        vec![0, ".Lrt_thr_sa_done"],
        vec![142, 3, 70096, 0],
        vec![142, 3, 70104, 0],
        vec![142, 11, 0, 0]
    ]
}

/// Emit SysV x86-64 pthread start trampoline (`rt_thr_pthread_start(void *desc)`), registering/unlinking the thread in
/// `rt_sa_thr_head` when `sa-p` (standalone object with export-c/ffi-callback) so standalone `rt_lib_enter` finds actors.
pub fn xa_be_x64_emit_pthread_start_tramp(sa_p: Val) -> Val {
    xa_append_fast(
        vec![
            vec![0, "rt_thr_pthread_start"],
            vec![18, 3],
            vec![18, 5],
            vec![18, 12],
            vec![18, 13],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 24],
            vec![3, 4, 8, 7],
            vec![2, 3, 7, 16],
            vec![3, 3, 0, 3],
            vec![2, 0, 7, 24],
            vec![3, 3, 70032, 0],
            vec![16, 11, "rt_has_fsgsbase"],
            vec![10, 11, 0],
            vec![5, "e", ".Lrt_thr_start_prctl"],
            vec![178, 3],
            vec![7, ".Lrt_thr_start_gs"],
            vec![0, ".Lrt_thr_start_prctl"],
            vec![4, 0, 158],
            vec![4, 7, 4097],
            vec![1, 6, 3],
            vec![53],
            vec![0, ".Lrt_thr_start_gs"],
            vec![70, 12, 16],
            vec![70, 13, 24],
            vec![70, 0, 504],
            vec![10, 0, 0],
            vec![5, "ne", ".Lrt_thr_start_slok"],
            vec![1, 0, 4],
            vec![12, 0, 262144],
            vec![71, 504, 0],
            vec![0, ".Lrt_thr_start_slok"]
        ],
        xa_append_fast(
            (if al_truthy(&(sa_p)) { xa_be_x64_pthread_sa_link_ir() } else { None }),
            xa_append_fast(
                vec![
                    vec![2, 10, 4, 8],
                    vec![2, 0, 10, 0],
                    vec![2, 7, 10, 8],
                    vec![4, 5, 0],
                    vec![4, 3, 7],
                    vec![4, 14, 7],
                    vec![4, 15, 7],
                    vec![59, 0],
                    vec![70, 3, 0]
                ],
                xa_append_fast(
                    (if al_truthy(&(sa_p)) { xa_be_x64_pthread_sa_unlink_ir() } else { None }),
                    vec![
                        vec![2, 6, 3, 70032],
                        vec![16, 11, "rt_has_fsgsbase"],
                        vec![10, 11, 0],
                        vec![5, "e", ".Lrt_thr_end_prctl"],
                        vec![178, 6],
                        vec![7, ".Lrt_thr_end_gs"],
                        vec![0, ".Lrt_thr_end_prctl"],
                        vec![4, 0, 158],
                        vec![4, 7, 4097],
                        vec![53],
                        vec![0, ".Lrt_thr_end_gs"],
                        vec![11, 4, 24],
                        vec![19, 15],
                        vec![19, 14],
                        vec![19, 13],
                        vec![19, 12],
                        vec![19, 5],
                        vec![19, 3],
                        vec![163, 0, 0],
                        vec![21]
                    ]
                )
            )
        )
    )
}

/// Emit Linux tc-r15 pthread start trampoline (`rt_thr_pthread_start(void *desc)`): pins r15=tc with zero %gs,
/// rdgsbase, wrgsbase, or arch_prctl touches and never scrubs r15=7.
pub fn xa_be_x64_emit_pthread_start_tramp_r15(sa_p: Val) -> Val {
    xa_append_fast(
        vec![
            vec![0, "rt_thr_pthread_start"],
            vec![18, 3],
            vec![18, 5],
            vec![18, 12],
            vec![18, 13],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 24],
            vec![3, 4, 8, 7],
            vec![2, 15, 7, 16],
            vec![3, 15, 0, 15],
            vec![2, 0, 7, 24],
            vec![3, 15, 70032, 0],
            vec![70, 12, 16],
            vec![70, 13, 24],
            vec![70, 0, 504],
            vec![10, 0, 0],
            vec![5, "ne", ".Lrt_thr_start_slok"],
            vec![1, 0, 4],
            vec![12, 0, 262144],
            vec![71, 504, 0],
            vec![0, ".Lrt_thr_start_slok"]
        ],
        xa_append_fast(
            (if al_truthy(&(sa_p)) { cons(vec![1, 3, 15], xa_be_x64_pthread_sa_link_ir()) } else { None }),
            xa_append_fast(
                vec![
                    vec![2, 10, 4, 8],
                    vec![2, 0, 10, 0],
                    vec![2, 7, 10, 8],
                    vec![4, 5, 0],
                    vec![4, 3, 7],
                    vec![4, 14, 7],
                    vec![59, 0]
                ],
                xa_append_fast(
                    (if al_truthy(&(sa_p)) { cons(vec![1, 3, 15], xa_be_x64_pthread_sa_unlink_ir()) } else { None }),
                    vec![
                        vec![11, 4, 24],
                        vec![19, 15],
                        vec![19, 14],
                        vec![19, 13],
                        vec![19, 12],
                        vec![19, 5],
                        vec![19, 3],
                        vec![163, 0, 0],
                        vec![21]
                    ]
                )
            )
        )
    )
}

/// Emit tc-r15 internal `rt_lib_run_init_on_tc(rdi=tc) -> 0/-1` (shared by POSIX tc-r15 and Win64).
pub fn xa_be_x64_emit_tc_r15_run_init() -> Val {
    vec![
        vec![0, "rt_lib_run_init_on_tc"],
        vec![18, 3],
        vec![18, 5],
        vec![18, 12],
        vec![18, 13],
        vec![18, 14],
        vec![18, 15],
        vec![12, 4, 8],
        vec![1, 5, 4],
        vec![1, 15, 7],
        vec![70, 12, 70016],
        vec![70, 13, 70024],
        vec![4, 3, 7],
        vec![4, 14, 7],
        vec![1, 10, 4],
        vec![4, 11, 0],
        vec![3, 4, 0, 11],
        vec![20, 0],
        vec![12, 4, 24],
        vec![3, 5, -16, 10],
        vec![71, 344, 5],
        vec![71, 352, 4],
        vec![15, 11, ".Lrt_init_catch"],
        vec![71, 360, 11],
        vec![150, 320, 3],
        vec![9, "rt_lib_init_globals_on_tc"],
        vec![71, 70016, 12],
        vec![71, 70024, 13],
        vec![2, 10, 5, -16],
        vec![1, 4, 10],
        vec![4, 0, 0],
        vec![7, ".Lrt_init_done"],
        vec![0, ".Lrt_init_catch"],
        vec![4, 3, 7],
        vec![4, 14, 7],
        vec![1, 7, 0],
        vec![9, "rt_ffi_set_last_err_val"],
        vec![4, 7, 0],
        vec![9, "rt_ffi_cleanup_unwind"],
        vec![71, 70016, 12],
        vec![71, 70024, 13],
        vec![2, 10, 5, -16],
        vec![1, 4, 10],
        vec![4, 0, -1],
        vec![0, ".Lrt_init_done"],
        vec![11, 4, 8],
        vec![19, 15],
        vec![19, 14],
        vec![19, 13],
        vec![19, 12],
        vec![19, 5],
        vec![19, 3],
        vec![21]
    ]
}

/// Emit POSIX tc-r15 internal `rt_lib_enter` (inline rt_lib_init_state==1 -> pthread_getspecific fast path,
/// tail-jumping to rt_lib_attach_tc_slow on miss; zero %gs/FSGSBASE/arch_prctl) and `rt_lib_run_init_on_tc`.
pub fn xa_be_x64_emit_posix_r15_lib_helpers() -> Val {
    xa_append_fast(
        vec![
            vec![0, "rt_lib_enter"],
            vec![12, 4, 8],
            vec![16, 0, "rt_lib_init_state"],
            vec![10, 0, 1],
            vec![5, "ne", ".Lrt_lib_enter_slow"],
            vec![16, 7, "rt_lib_tc_key"],
            vec![9, "pthread_getspecific"],
            vec![28, 0, 0],
            vec![5, "e", ".Lrt_lib_enter_slow"],
            vec![11, 4, 8],
            vec![21],
            vec![0, ".Lrt_lib_enter_slow"],
            vec![11, 4, 8],
            vec![7, "rt_lib_attach_tc_slow"]
        ],
        xa_be_x64_emit_tc_r15_run_init()
    )
}

/// Emit Win64 COFF internal `rt_lib_enter` (inline rt_lib_init_state==1 -> TlsGetValue(rcx) with 32B shadow space
/// + 8B alignment, tail-jumping to rt_lib_attach_tc_slow on miss; called inside GetLastError/SetLastError) and
/// `rt_lib_run_init_on_tc`.
pub fn xa_be_x64_emit_win64_lib_helpers() -> Val {
    xa_append_fast(
        vec![
            vec![0, "rt_lib_enter"],
            vec![12, 4, 40],
            vec![16, 0, "rt_lib_init_state"],
            vec![10, 0, 1],
            vec![5, "ne", ".Lrt_lib_enter_slow"],
            vec![16, 1, "rt_lib_tc_key"],
            vec![9, "TlsGetValue"],
            vec![28, 0, 0],
            vec![5, "e", ".Lrt_lib_enter_slow"],
            vec![11, 4, 40],
            vec![21],
            vec![0, ".Lrt_lib_enter_slow"],
            vec![11, 4, 40],
            vec![7, "rt_lib_attach_tc_slow"]
        ],
        xa_be_x64_emit_tc_r15_run_init()
    )
}

/// Emit SysV standalone `rt_lib_enter` stub: checks the main-thread stack anchor (`rt_sa_main_tc`/`rt_sa_main_sp_hi`)
/// lock-free and falls back to live spawned threads in `rt_sa_thr_head` under `rt_sa_thr_lock`, returning `old_gs` in
/// `rdx` and installing `gs: = tc` when needed (failing closed with 0 on foreign pthreads and before `main`).
pub fn xa_be_x64_standalone_cb_enter_sysv_ir() -> Val {
    vec![
        vec![0, "rt_lib_enter"],
        vec![16, 0, "rt_sa_main_tc"],
        vec![10, 0, 0],
        vec![5, "e", ".Lrt_sa_enter_fail"],
        vec![16, 1, "rt_sa_main_sp_hi"],
        vec![22, 4, 1],
        vec![5, "ae", ".Lrt_sa_enter_thr"],
        vec![2, 1, 0, 504],
        vec![12, 1, 65536],
        vec![5, "b", ".Lrt_sa_enter_ok"],
        vec![22, 4, 1],
        vec![5, "ae", ".Lrt_sa_enter_ok"],
        vec![0, ".Lrt_sa_enter_thr"],
        vec![16, 0, "rt_sa_thr_head"],
        vec![28, 0, 0],
        vec![5, "e", ".Lrt_sa_enter_fail"],
        vec![15, 11, "rt_sa_thr_lock"],
        vec![0, ".Lrt_sa_enter_lk"],
        vec![4, 1, 1],
        vec![73, 11, 0, 1],
        vec![28, 1, 1],
        vec![5, "e", ".Lrt_sa_enter_scan"],
        vec![75],
        vec![7, ".Lrt_sa_enter_lk"],
        vec![0, ".Lrt_sa_enter_scan"],
        vec![16, 0, "rt_sa_thr_head"],
        vec![0, ".Lrt_sa_enter_lp"],
        vec![28, 0, 0],
        vec![5, "e", ".Lrt_sa_enter_unlk_fail"],
        vec![2, 1, 0, 70088],
        vec![22, 4, 1],
        vec![5, "ae", ".Lrt_sa_enter_nxt"],
        vec![2, 1, 0, 504],
        vec![12, 1, 65536],
        vec![5, "b", ".Lrt_sa_enter_found"],
        vec![22, 4, 1],
        vec![5, "ae", ".Lrt_sa_enter_found"],
        vec![0, ".Lrt_sa_enter_nxt"],
        vec![2, 0, 0, 70096],
        vec![7, ".Lrt_sa_enter_lp"],
        vec![0, ".Lrt_sa_enter_found"],
        vec![142, 11, 0, 0],
        vec![0, ".Lrt_sa_enter_ok"],
        vec![16, 11, "rt_has_fsgsbase"],
        vec![10, 11, 0],
        vec![5, "e", ".Lrt_sa_enter_prctl"],
        vec![177, 2],
        vec![22, 2, 0],
        vec![5, "e", ".Lrt_sa_enter_ret"],
        vec![178, 0],
        vec![0, ".Lrt_sa_enter_ret"],
        vec![21],
        vec![0, ".Lrt_sa_enter_prctl"],
        vec![1, 8, 0],
        vec![12, 4, 16],
        vec![4, 0, 158],
        vec![4, 7, 4100],
        vec![1, 6, 4],
        vec![53],
        vec![2, 2, 4, 0],
        vec![22, 2, 8],
        vec![5, "e", ".Lrt_sa_enter_prdone"],
        vec![4, 0, 158],
        vec![4, 7, 4097],
        vec![1, 6, 8],
        vec![53],
        vec![2, 2, 4, 0],
        vec![0, ".Lrt_sa_enter_prdone"],
        vec![1, 0, 8],
        vec![11, 4, 16],
        vec![21],
        vec![0, ".Lrt_sa_enter_unlk_fail"],
        vec![142, 11, 0, 0],
        vec![0, ".Lrt_sa_enter_fail"],
        vec![163, 0, 0],
        vec![163, 2, 2],
        vec![21]
    ]
}

/// Emit tc-r15/Win64 standalone `rt_lib_enter` stub checking the registered main-thread stack range lock-free.
pub fn xa_be_x64_standalone_cb_enter_tcr15_ir() -> Val {
    vec![
        vec![0, "rt_lib_enter"],
        vec![16, 0, "rt_sa_main_tc"],
        vec![10, 0, 0],
        vec![5, "e", ".Lrt_sa_enter_fail"],
        vec![16, 1, "rt_sa_main_sp_hi"],
        vec![22, 4, 1],
        vec![5, "ae", ".Lrt_sa_enter_fail"],
        vec![2, 1, 0, 504],
        vec![12, 1, 65536],
        vec![5, "b", ".Lrt_sa_enter_ok"],
        vec![22, 4, 1],
        vec![5, "b", ".Lrt_sa_enter_fail"],
        vec![0, ".Lrt_sa_enter_ok"],
        vec![21],
        vec![0, ".Lrt_sa_enter_fail"],
        vec![4, 0, 0],
        vec![21]
    ]
}

/// Return the x86-64 IR instructions that store the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and main rsp.
pub fn xa_be_x64_sa_anchor_ins(tc_r15_p: Val) -> Val {
    if al_truthy(&(tc_r15_p)) {
        vec![vec![17, "rt_sa_main_tc", 15], vec![17, "rt_sa_main_sp_hi", 4]]
    } else {
        vec![vec![70, 0, 0], vec![17, "rt_sa_main_tc", 0], vec![17, "rt_sa_main_sp_hi", 4]]
    }
}

/// Emit C-ABI main(argc, argv) wrapper for x86-64-linux --out-obj standalone (non---lib) executables.
pub fn xa_be_x64_emit_x64_c_main(entry_fn_lbl: Val, nursery_bytes: Val) -> Val {
    let a0 = vec![
        vec![0, "main"],
        vec![18, 3],
        vec![18, 5],
        vec![18, 12],
        vec![18, 13],
        vec![18, 14],
        vec![18, 15],
        vec![12, 4, 40],
        vec![3, 4, 0, 7],
        vec![3, 4, 8, 6],
        vec![9, "rt_pal_init_fsgsbase"],
        vec![4, 7, 131072],
        vec![9, "rt_pal_mmap_anon_raw"],
        vec![10, 0, 0],
        vec![5, "le", ".Lx64_cmain_fail"],
        vec![3, 4, 24, 0],
        vec![3, 0, 0, 0],
        vec![16, 11, "rt_has_fsgsbase"],
        vec![10, 11, 0],
        vec![5, "e", ".Lx64_cmain_prctl"],
        vec![177, 2],
        vec![3, 4, 16, 2],
        vec![178, 0],
        vec![7, ".Lx64_cmain_gs_ok"],
        vec![0, ".Lx64_cmain_prctl"],
        vec![4, 0, 158],
        vec![4, 7, 4100],
        vec![1, 6, 4],
        vec![11, 6, 16],
        vec![53],
        vec![4, 0, 158],
        vec![4, 7, 4097],
        vec![2, 6, 4, 24],
        vec![53],
        vec![0, ".Lx64_cmain_gs_ok"],
        vec![2, 2, 4, 16],
        vec![71, 70032, 2],
        vec![1, 0, 4],
        vec![12, 0, 6291456],
        vec![71, 504, 0],
        vec![2, 7, 4, 0],
        vec![2, 6, 4, 8],
        vec![4, 2, nursery_bytes],
        vec![9, "rt_init_main_tc"],
        vec![70, 12, 70016],
        vec![70, 13, 70024],
        vec![4, 3, 7],
        vec![4, 14, 7],
        vec![4, 15, 7],
        vec![20, 0],
        vec![1, 5, 4],
        vec![20, 0],
        vec![9, "xa_init_program"]
    ];
    let a1 = if (stringp(entry_fn_lbl) && (entry_fn_lbl.len() > 0)) {
        xa_append_fast(a0, vec![vec![9, "rt_freeze_const_globals"], vec![9, entry_fn_lbl]])
    } else {
        xa_append_fast(a0, vec![vec![163, 0, 0]])
    };
    let a2 = vec![
        vec![1, 11, 0],
        vec![31, 11, 7],
        vec![10, 11, 0],
        vec![5, "ne", ".Lx64_cmain_zret"],
        vec![36, 0, 3],
        vec![7, ".Lx64_cmain_ret"],
        vec![0, ".Lx64_cmain_zret"],
        vec![163, 0, 0],
        vec![0, ".Lx64_cmain_ret"],
        vec![1, 3, 0],
        vec![11, 4, 16],
        vec![2, 6, 4, 16],
        vec![16, 11, "rt_has_fsgsbase"],
        vec![10, 11, 0],
        vec![5, "e", ".Lx64_cmain_rs_prctl"],
        vec![178, 6],
        vec![7, ".Lx64_cmain_done"],
        vec![0, ".Lx64_cmain_rs_prctl"],
        vec![4, 0, 158],
        vec![4, 7, 4097],
        vec![53],
        vec![0, ".Lx64_cmain_done"],
        vec![1, 0, 3],
        vec![11, 4, 40],
        vec![19, 15],
        vec![19, 14],
        vec![19, 13],
        vec![19, 12],
        vec![19, 5],
        vec![19, 3],
        vec![21],
        vec![0, ".Lx64_cmain_fail"],
        vec![4, 0, 1],
        vec![11, 4, 40],
        vec![19, 15],
        vec![19, 14],
        vec![19, 13],
        vec![19, 12],
        vec![19, 5],
        vec![19, 3],
        vec![21]
    ];
    xa_append_fast(a1, a2)
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target, target descriptor td, nogc set, and no-heap-regs context.
pub fn xa_be_x64_compile_fn_td_nhr(fn_: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, ra_tgt: Val, td: Val, nogc_fns: Val, nhr_ctx: Val) -> Val {
    let wide_site = xa_be_x64_wide_abi_site(fn_);
    if wide_site.is_none() {
        xa_be_x64_compile_fn_ra_sv_td_nhr(
            fn_,
            fn_lbl_map,
            data_map,
            cmod,
            fast_ra_p,
            check_p,
            ra_tgt,
            None,
            td,
            nogc_fns,
            nhr_ctx
        )
    } else {
        xa_air_err(concat("x64 SIMD: 256-bit vector crosses a function boundary as ", concat(wide_site, concat(" in ", xa_air_fn_name(fn_).to_string()))))
    }
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
pub fn xa_be_x64_compile_fn_td_nogc(fn_: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, ra_tgt: Val, td: Val, nogc_fns: Val) -> Val {
    xa_be_x64_compile_fn_td_nhr(fn_, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, ra_tgt, td, nogc_fns, sym("local"))
}

/// Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
pub fn xa_be_x64_compile_fn_td(fn_: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, fast_ra_p: Val, check_p: Val, ra_tgt: Val, td: Val) -> Val {
    xa_be_x64_compile_fn_td_nogc(fn_, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, ra_tgt, td, None)
}

/// Extract FFI type string from a parameter entry (supporting (name . ty), (name ty), or bare ty).
pub fn xa_be_x64_param_fty(p: Val) -> Val {
    if (!pairp(p)) {
        p.to_string()
    } else if pairp(tail(p)) {
        head(tail(p)).to_string()
    } else {
        tail(p).to_string()
    }
}

/// Emit SysV FFI v2 argument marshaling (0..16 params: GPR 0..5 at [r10+gi*8], FPR 0..7 at [r10+48+fi*8],
/// stack at [r10+208+so]), inlining the 61-bit/60-bit fixnum fast path for i64/int/u64/c-ptr arguments.
pub fn xa_be_x64_tramp_marshal_args_sysv(params: Val, idx: Val, gi: Val, fi: Val, so: Val, outer_off: Val, c_sym: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        let gc_off = al_wrap((-16 - al_wrap((idx * 8))));
        let is_fp = ((fty == "f64") || (fty == "f32"));
        let in_stack = (if al_truthy(&(is_fp)) { (fi >= 8) } else { (gi >= 6) });
        let src_off = (if al_truthy(&(in_stack)) { al_wrap((208 + so)) } else { (if al_truthy(&(is_fp)) { al_wrap((48 + al_wrap((fi * 8)))) } else { al_wrap((gi * 8)) }) });
        let ngi = (if (al_truthy(&(is_fp)) || al_truthy(&(in_stack))) { gi } else { al_wrap((gi + 1)) });
        let nfi = (if ((!al_truthy(&(is_fp))) || al_truthy(&(in_stack))) { fi } else { al_wrap((fi + 1)) });
        let nso = (if al_truthy(&(in_stack)) { al_wrap((so + 8)) } else { so });
        let a0 = cons(vec![2, 10, 5, outer_off], acc);
        if ((fty == "i64") || (fty == "int")) {
            let l_dn = concat(".Ltramp_ai64_", concat(c_sym, concat("_", idx.to_string())));
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 7, 10, src_off], __th_1);
            let __th_3 = cons(vec![1, 0, 7], __th_2);
            let __th_4 = cons(vec![34, 0, 3], __th_3);
            let __th_5 = cons(vec![1, 11, 0], __th_4);
            let __th_6 = cons(vec![36, 11, 3], __th_5);
            let __th_7 = cons(vec![22, 7, 11], __th_6);
            let __th_8 = cons(vec![5, "e", l_dn], __th_7);
            let __th_9 = cons(vec![9, "rt_ffi_i64_to_val"], __th_8);
            let __th_10 = cons(vec![0, l_dn], __th_9);
            let __th_11 = cons(vec![3, 5, gc_off, 0], __th_10);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_11)
        } else if ((fty == "u64") || (fty == "c-ptr")) {
            let l_dn = concat(".Ltramp_au64_", concat(c_sym, concat("_", idx.to_string())));
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 7, 10, src_off], __th_1);
            let __th_3 = cons(vec![1, 11, 7], __th_2);
            let __th_4 = cons(vec![35, 11, 60], __th_3);
            let __th_5 = cons(vec![1, 0, 7], __th_4);
            let __th_6 = cons(vec![34, 0, 3], __th_5);
            let __th_7 = cons(vec![28, 11, 11], __th_6);
            let __th_8 = cons(vec![5, "e", l_dn], __th_7);
            let __th_9 = cons(vec![9, "rt_ffi_u64_to_val"], __th_8);
            let __th_10 = cons(vec![0, l_dn], __th_9);
            let __th_11 = cons(vec![3, 5, gc_off, 0], __th_10);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_11)
        } else if (fty == "i32") {
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![145, 32, 0, 0], __th_2);
            let __th_4 = cons(vec![34, 0, 3], __th_3);
            let __th_5 = cons(vec![3, 5, gc_off, 0], __th_4);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_5)
        } else if (fty == "u32") {
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![56, 0, 0], __th_2);
            let __th_4 = cons(vec![34, 0, 3], __th_3);
            let __th_5 = cons(vec![3, 5, gc_off, 0], __th_4);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_5)
        } else if (fty == "bool") {
            let __th_1 = a0;
            let __th_2 = cons(vec![38, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![141, 0], __th_2);
            let __th_4 = cons(vec![10, 0, 0], __th_3);
            let __th_5 = cons(vec![4, 11, 7], __th_4);
            let __th_6 = cons(vec![16, 10, "rt_val_t"], __th_5);
            let __th_7 = cons(vec![76, "ne", 11, 10], __th_6);
            let __th_8 = cons(vec![3, 5, gc_off, 11], __th_7);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_8)
        } else if (fty == "f64") {
            let __th_1 = a0;
            let __th_2 = cons(vec![95, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![9, "rt_ffi_box_f64"], __th_2);
            let __th_4 = cons(vec![3, 5, gc_off, 0], __th_3);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_4)
        } else if (fty == "f32") {
            let __th_1 = a0;
            let __th_2 = cons(vec![114, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![116, 0, 0], __th_2);
            let __th_4 = cons(vec![9, "rt_ffi_box_f64"], __th_3);
            let __th_5 = cons(vec![3, 5, gc_off, 0], __th_4);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_5)
        } else if (fty == "c-str") {
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 7, 10, src_off], __th_1);
            let __th_3 = cons(vec![9, "rt_ffi_cstr_to_val"], __th_2);
            let __th_4 = cons(vec![3, 5, gc_off, 0], __th_3);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_4)
        } else if ((fty == "c-bytes") || (fty == "c-mut-bytes")) {
            let len_in_stk = (ngi >= 6);
            let len_off = (if al_truthy(&(len_in_stk)) { al_wrap((208 + nso)) } else { al_wrap((ngi * 8)) });
            let ngi2 = (if al_truthy(&(len_in_stk)) { ngi } else { al_wrap((ngi + 1)) });
            let nso2 = (if al_truthy(&(len_in_stk)) { al_wrap((nso + 8)) } else { nso });
            let rt_fn = (if (fty == "c-mut-bytes") { "rt_ffi_cmutbytes_to_val" } else { "rt_ffi_cbytes_to_val" });
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 7, 10, src_off], __th_1);
            let __th_3 = cons(vec![2, 6, 10, len_off], __th_2);
            let __th_4 = cons(vec![9, rt_fn], __th_3);
            let __th_5 = cons(vec![3, 5, gc_off, 0], __th_4);
            xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi2, nfi, nso2, outer_off, c_sym, __th_5)
        } else {
            panic!("{}", concat("xa-be-x64-emit-export-c-tramp: unsupported FFI param type: ", fty));
        }
    }
}

/// Compute Win64 trampoline saved-arg / stack-arg offset from outer_c_rsp for positional slot `slot`.
// local
fn xa_be_x64_win64_slot_off(slot: Val, is_fp: Val) -> Val {
    if (slot < 4) {
        al_wrap(((if al_truthy(&(is_fp)) { 224 } else { 192 }) + al_wrap((slot * 8))))
    } else {
        al_wrap((368 + al_wrap((al_wrap((slot - 4)) * 8))))
    }
}

/// Emit Win64 FFI v2 argument marshaling tracking positional `slot` separately from GC slot `idx` (`c-bytes` uses 2 slots).
// local
fn xa_be_x64_tramp_marshal_args_win64_at(params: Val, idx: Val, slot: Val, outer_off: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        let gc_off = al_wrap((-16 - al_wrap((idx * 8))));
        let is_fp = ((fty == "f64") || (fty == "f32"));
        let src_off = xa_be_x64_win64_slot_off(slot, is_fp);
        let a0 = cons(vec![2, 10, 5, outer_off], acc);
        if ((fty == "i64") || (fty == "int")) {
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 7, 10, src_off], __th_1);
            let __th_3 = cons(vec![9, "rt_ffi_i64_to_val"], __th_2);
            let __th_4 = cons(vec![3, 5, gc_off, 0], __th_3);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_4)
        } else if ((fty == "u64") || (fty == "c-ptr")) {
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 7, 10, src_off], __th_1);
            let __th_3 = cons(vec![9, "rt_ffi_u64_to_val"], __th_2);
            let __th_4 = cons(vec![3, 5, gc_off, 0], __th_3);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_4)
        } else if (fty == "i32") {
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![145, 32, 0, 0], __th_2);
            let __th_4 = cons(vec![34, 0, 3], __th_3);
            let __th_5 = cons(vec![3, 5, gc_off, 0], __th_4);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_5)
        } else if (fty == "u32") {
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![56, 0, 0], __th_2);
            let __th_4 = cons(vec![34, 0, 3], __th_3);
            let __th_5 = cons(vec![3, 5, gc_off, 0], __th_4);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_5)
        } else if (fty == "bool") {
            let __th_1 = a0;
            let __th_2 = cons(vec![38, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![141, 0], __th_2);
            let __th_4 = cons(vec![10, 0, 0], __th_3);
            let __th_5 = cons(vec![4, 11, 7], __th_4);
            let __th_6 = cons(vec![16, 10, "rt_val_t"], __th_5);
            let __th_7 = cons(vec![76, "ne", 11, 10], __th_6);
            let __th_8 = cons(vec![3, 5, gc_off, 11], __th_7);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_8)
        } else if (fty == "f64") {
            let __th_1 = a0;
            let __th_2 = cons(vec![95, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![9, "rt_ffi_box_f64"], __th_2);
            let __th_4 = cons(vec![3, 5, gc_off, 0], __th_3);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_4)
        } else if (fty == "f32") {
            let __th_1 = a0;
            let __th_2 = cons(vec![114, 0, 10, src_off], __th_1);
            let __th_3 = cons(vec![116, 0, 0], __th_2);
            let __th_4 = cons(vec![9, "rt_ffi_box_f64"], __th_3);
            let __th_5 = cons(vec![3, 5, gc_off, 0], __th_4);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_5)
        } else if (fty == "c-str") {
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 7, 10, src_off], __th_1);
            let __th_3 = cons(vec![9, "rt_ffi_cstr_to_val"], __th_2);
            let __th_4 = cons(vec![3, 5, gc_off, 0], __th_3);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_4)
        } else if ((fty == "c-bytes") || (fty == "c-mut-bytes")) {
            let len_off = xa_be_x64_win64_slot_off(al_wrap((slot + 1)), None);
            let rt_fn = (if (fty == "c-mut-bytes") { "rt_ffi_cmutbytes_to_val" } else { "rt_ffi_cbytes_to_val" });
            let __th_1 = a0;
            let __th_2 = cons(vec![2, 7, 10, src_off], __th_1);
            let __th_3 = cons(vec![2, 6, 10, len_off], __th_2);
            let __th_4 = cons(vec![9, rt_fn], __th_3);
            let __th_5 = cons(vec![3, 5, gc_off, 0], __th_4);
            xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 2)), outer_off, __th_5)
        } else {
            panic!("{}", concat("xa-be-x64-emit-export-c-tramp-win64: unsupported FFI param type: ", fty));
        }
    }
}

/// Emit Win64 FFI v2 argument marshaling (0..16 params: slots 0..3 from [r10+192/224+slot*8], 4..15 from [r10+368+(slot-4)*8]).
pub fn xa_be_x64_tramp_marshal_args_win64(params: Val, idx: Val, outer_off: Val, acc: Val) -> Val {
    xa_be_x64_tramp_marshal_args_win64_at(params, idx, idx, outer_off, acc)
}

/// Emit Win64 return-value unmarshaling from GC slot [rbp - 16] into [outer_c_rsp + 192].
pub fn xa_be_x64_tramp_unmarshal_ret_off(ret_ty: Val, outer_off: Val, dst_off: Val, acc: Val) -> Val {
    if (ret_ty == "void") {
        acc
    } else if ((ret_ty == "i64") || (ret_ty == "int")) {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_i64"], __th_2);
        let __th_4 = cons(vec![2, 10, 5, outer_off], __th_3);
        cons(vec![3, 10, dst_off, 0], __th_4)
    } else if ((ret_ty == "u64") || (ret_ty == "c-ptr")) {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_u64"], __th_2);
        let __th_4 = cons(vec![2, 10, 5, outer_off], __th_3);
        cons(vec![3, 10, dst_off, 0], __th_4)
    } else if (ret_ty == "i32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_i32"], __th_2);
        let __th_4 = cons(vec![2, 10, 5, outer_off], __th_3);
        cons(vec![3, 10, dst_off, 0], __th_4)
    } else if (ret_ty == "u32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_u32"], __th_2);
        let __th_4 = cons(vec![2, 10, 5, outer_off], __th_3);
        cons(vec![3, 10, dst_off, 0], __th_4)
    } else if (ret_ty == "bool") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 11, 5, -16], __th_1);
        let __th_3 = cons(vec![10, 11, 7], __th_2);
        let __th_4 = cons(vec![140, "ne", 0], __th_3);
        let __th_5 = cons(vec![141, 0], __th_4);
        let __th_6 = cons(vec![2, 10, 5, outer_off], __th_5);
        cons(vec![3, 10, dst_off, 0], __th_6)
    } else if (ret_ty == "f64") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_f64"], __th_2);
        let __th_4 = cons(vec![2, 10, 5, outer_off], __th_3);
        cons(vec![96, 10, dst_off, 0], __th_4)
    } else if (ret_ty == "f32") {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 7, 5, -16], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_val_to_f64"], __th_2);
        let __th_4 = cons(vec![117, 0, 0], __th_3);
        let __th_5 = cons(vec![2, 10, 5, outer_off], __th_4);
        cons(vec![115, 10, dst_off, 0], __th_5)
    } else {
        panic!("{}", concat("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: ", ret_ty));
    }
}

/// Emit Win64 movdqu saves for xmm6..xmm15 into [rsp + 32..176] onto reversed accumulator.
pub fn xa_be_x64_win64_save_xmms(k: Val, acc: Val) -> Val {
    if (k > 15) {
        acc
    } else {
        xa_be_x64_win64_save_xmms(al_wrap((k + 1)), cons(vec![151, 4, al_wrap((32 + al_wrap((al_wrap((k - 6)) * 16)))), k], acc))
    }
}

/// Emit Win64 movdqu restores for xmm6..xmm15 from [rsp + 32..176] onto reversed accumulator.
pub fn xa_be_x64_win64_restore_xmms(k: Val, acc: Val) -> Val {
    if (k > 15) {
        acc
    } else {
        xa_be_x64_win64_restore_xmms(al_wrap((k + 1)), cons(vec![81, k, 4, al_wrap((32 + al_wrap((al_wrap((k - 6)) * 16))))], acc))
    }
}

/// Emit the C-ABI error return sentinel into rax (plus xmm0=0 for f32/f64); on-err=0 keeps xor eax, eax byte-identical.
pub fn xa_be_x64_tramp_err_ret_onto(ret_ty: Val, on_err: Val, acc: Val) -> Val {
    let fp_ret_p = ((ret_ty == "f64") || (ret_ty == "f32"));
    let r0 = if (on_err.is_none() || (on_err == 0)) {
        cons(vec![163, 0, 0], acc)
    } else {
        cons(vec![4, 0, on_err], acc)
    };
    if al_truthy(&(fp_ret_p)) {
        cons(vec![168, 0, 0], r0)
    } else {
        r0
    }
}

/// Emit Win64 FFI v2 TC entry setup (4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0, else 15-slot
/// reentrant path); reuses SEH-described [r10+256] strictly after SetLastError finishes as the fast/reentrant flag.
// local
fn xa_be_x64_tramp_win64_entry_onto(c_sym: Val, tc_offs: Val, base_off: Val, acc: Val) -> Val {
    let l_reent_in = concat(".Ltramp_rin_", c_sym);
    let l_body = concat(".Ltramp_body_", c_sym);
    let l_catch_f = concat(".Ltramp_catf_", c_sym);
    let l_catch_r = concat(".Ltramp_catr_", c_sym);
    let l_clr_in = concat(".Ltramp_clrin_", c_sym);
    let __th_1 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![70, 0, 70040], __th_1);
        let __th_3 = cons(vec![70, 11, 70072], __th_2);
        let __th_4 = cons(vec![25, 11, 0], __th_3);
        let __th_5 = cons(vec![70, 1, 70064], __th_4);
        let __th_6 = cons(vec![25, 11, 1], __th_5);
        let __th_7 = cons(vec![5, "ne", l_reent_in], __th_6);
        let __th_8 = cons(vec![142, 10, 256, 0], __th_7);
        let __th_9 = cons(vec![150, 70040, 1], __th_8);
        let __th_10 = cons(vec![70, 11, 320], __th_9);
        let __th_11 = cons(vec![3, 5, al_wrap((base_off - 16)), 11], __th_10);
        let __th_12 = cons(vec![70, 11, 504], __th_11);
        let __th_13 = cons(vec![3, 5, al_wrap((base_off - 24)), 11], __th_12);
        let __th_14 = cons(vec![70, 11, 65496], __th_13);
        let __th_15 = cons(vec![3, 5, al_wrap((base_off - 80)), 11], __th_14);
        let __th_16 = cons(vec![70, 11, 216], __th_15);
        let __th_17 = cons(vec![3, 5, al_wrap((base_off - 96)), 11], __th_16);
        let __th_18 = cons(vec![71, 344, 5], __th_17);
        let __th_19 = cons(vec![71, 352, 4], __th_18);
        let __th_20 = cons(vec![15, 11, l_catch_f], __th_19);
        let __th_21 = cons(vec![71, 360, 11], __th_20);
        let __th_22 = cons(vec![14, 2, 15, 8704], __th_21);
        let __th_23 = cons(vec![142, 2, 0, 0], __th_22);
        let __th_24 = cons(vec![3, 2, 8, 5], __th_23);
        let __th_25 = cons(vec![3, 2, 16, 4], __th_24);
        let __th_26 = cons(vec![15, 0, "rt_bad_ret"], __th_25);
        let __th_27 = cons(vec![3, 2, 24, 0], __th_26);
        let __th_28 = cons(vec![71, 208, 2], __th_27);
        let __th_29 = cons(vec![7, l_body], __th_28);
        let __th_30 = cons(vec![0, l_reent_in], __th_29);
        let __th_31 = cons(vec![142, 10, 256, 1], __th_30);
        let __th_32 = cons(vec![11, 0, 1], __th_31);
        cons(vec![71, 70040, 0], __th_32)
    };
    let __th_2 = xa_be_x64_tramp_save_tc(tc_offs, 0, base_off, __th_1);
    let __th_3 = cons(vec![150, 63392, 0], __th_2);
    let __th_4 = cons(vec![150, 320, 3], __th_3);
    let __th_5 = cons(vec![150, 200, 0], __th_4);
    let __th_6 = cons(vec![150, 224, 0], __th_5);
    let __th_7 = cons(vec![71, 344, 5], __th_6);
    let __th_8 = cons(vec![71, 352, 4], __th_7);
    let __th_9 = cons(vec![15, 11, l_catch_r], __th_8);
    let __th_10 = cons(vec![71, 360, 11], __th_9);
    let __th_11 = xa_be_x64_tramp_catch_barrier_onto(c_sym, __th_10);
    let __th_12 = cons(vec![0, l_body], __th_11);
    let __th_13 = cons(vec![70, 11, 70048], __th_12);
    let __th_14 = cons(vec![28, 11, 11], __th_13);
    let __th_15 = cons(vec![5, "e", l_clr_in], __th_14);
    let __th_16 = cons(vec![9, "rt_ffi_clear_last_err"], __th_15);
    cons(vec![0, l_clr_in], __th_16)
}

/// Emit Win64 FFI v2 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
// local
fn xa_be_x64_tramp_win64_exit_onto(c_sym: Val, tc_offs: Val, base_off: Val, outer_off: Val, acc: Val) -> Val {
    let l_reent_ex = concat(".Ltramp_rex_", c_sym);
    let l_cln_f = concat(".Ltramp_clnf_", c_sym);
    let l_cln_r = concat(".Ltramp_clnr_", c_sym);
    let l_epi_ok = concat(".Ltramp_epok_", c_sym);
    let l_clr_ex = concat(".Ltramp_clrex_", c_sym);
    let __th_1 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 10, 5, outer_off], __th_1);
        let __th_3 = cons(vec![2, 11, 10, 256], __th_2);
        let __th_4 = cons(vec![28, 11, 11], __th_3);
        let __th_5 = cons(vec![5, "ne", l_reent_ex], __th_4);
        let __th_6 = cons(vec![70, 11, 70064], __th_5);
        let __th_7 = cons(vec![28, 11, 11], __th_6);
        let __th_8 = cons(vec![5, "e", l_cln_f], __th_7);
        let __th_9 = cons(vec![163, 7, 7], __th_8);
        let __th_10 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_9);
        let __th_11 = cons(vec![0, l_cln_f], __th_10);
        let __th_12 = cons(vec![150, 208, 0], __th_11);
        let __th_13 = cons(vec![150, 200, 0], __th_12);
        let __th_14 = cons(vec![150, 224, 0], __th_13);
        let __th_15 = cons(vec![2, 11, 5, al_wrap((base_off - 16))], __th_14);
        let __th_16 = cons(vec![71, 320, 11], __th_15);
        let __th_17 = cons(vec![2, 11, 5, al_wrap((base_off - 24))], __th_16);
        let __th_18 = cons(vec![71, 504, 11], __th_17);
        let __th_19 = cons(vec![2, 11, 5, al_wrap((base_off - 80))], __th_18);
        let __th_20 = cons(vec![71, 65496, 11], __th_19);
        let __th_21 = cons(vec![2, 11, 5, al_wrap((base_off - 96))], __th_20);
        let __th_22 = cons(vec![71, 216, 11], __th_21);
        let __th_23 = cons(vec![150, 70040, 0], __th_22);
        let __th_24 = cons(vec![7, l_epi_ok], __th_23);
        let __th_25 = cons(vec![0, l_reent_ex], __th_24);
        let __th_26 = cons(vec![2, 7, 5, al_wrap((base_off - 112))], __th_25);
        let __th_27 = cons(vec![70, 11, 70064], __th_26);
        let __th_28 = cons(vec![22, 11, 7], __th_27);
        let __th_29 = cons(vec![5, "e", l_cln_r], __th_28);
        let __th_30 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_29);
        cons(vec![0, l_cln_r], __th_30)
    };
    let __th_2 = xa_be_x64_tramp_restore_tc(tc_offs, 0, base_off, __th_1);
    let __th_3 = cons(vec![70, 11, 70040], __th_2);
    let __th_4 = cons(vec![12, 11, 1], __th_3);
    let __th_5 = cons(vec![71, 70040, 11], __th_4);
    let __th_6 = cons(vec![0, l_epi_ok], __th_5);
    let __th_7 = cons(vec![70, 11, 70048], __th_6);
    let __th_8 = cons(vec![28, 11, 11], __th_7);
    let __th_9 = cons(vec![5, "e", l_clr_ex], __th_8);
    let __th_10 = cons(vec![9, "rt_ffi_clear_last_err"], __th_9);
    let __th_11 = cons(vec![0, l_clr_ex], __th_10);
    let __th_12 = cons(vec![71, 70016, 12], __th_11);
    let __th_13 = cons(vec![71, 70024, 13], __th_12);
    cons(vec![2, 10, 5, outer_off], __th_13)
}

/// Emit Win64 FFI v2 nogc fast and reentrant catch handlers (2-root: scrub rbx, r14; never touch r15).
// local
fn xa_be_x64_tramp_win64_catch_onto(c_sym: Val, tc_offs: Val, base_off: Val, outer_off: Val, acc: Val) -> Val {
    let l_catch_f = concat(".Ltramp_catf_", c_sym);
    let l_catch_r = concat(".Ltramp_catr_", c_sym);
    let l_epi_er = concat(".Ltramp_eper_", c_sym);
    let af = {
        let __th_1 = acc;
        let __th_2 = cons(vec![0, l_catch_f], __th_1);
        let __th_3 = cons(vec![4, 3, 7], __th_2);
        let __th_4 = cons(vec![4, 14, 7], __th_3);
        let __th_5 = cons(vec![1, 7, 0], __th_4);
        let __th_6 = cons(vec![9, "rt_ffi_set_last_err_val"], __th_5);
        let __th_7 = cons(vec![2, 7, 5, al_wrap((base_off - 80))], __th_6);
        let __th_8 = cons(vec![4, 6, 1], __th_7);
        let __th_9 = cons(vec![9, "rt_arena_unwind_to_depth"], __th_8);
        let __th_10 = cons(vec![163, 7, 7], __th_9);
        let __th_11 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_10);
        let __th_12 = cons(vec![150, 208, 0], __th_11);
        let __th_13 = cons(vec![150, 63392, 0], __th_12);
        let __th_14 = cons(vec![150, 200, 0], __th_13);
        let __th_15 = cons(vec![150, 224, 0], __th_14);
        let __th_16 = cons(vec![2, 11, 5, al_wrap((base_off - 16))], __th_15);
        let __th_17 = cons(vec![71, 320, 11], __th_16);
        let __th_18 = cons(vec![2, 11, 5, al_wrap((base_off - 24))], __th_17);
        let __th_19 = cons(vec![71, 504, 11], __th_18);
        let __th_20 = cons(vec![2, 11, 5, al_wrap((base_off - 80))], __th_19);
        let __th_21 = cons(vec![71, 65496, 11], __th_20);
        let __th_22 = cons(vec![2, 11, 5, al_wrap((base_off - 96))], __th_21);
        let __th_23 = cons(vec![71, 216, 11], __th_22);
        let __th_24 = cons(vec![71, 70016, 12], __th_23);
        let __th_25 = cons(vec![71, 70024, 13], __th_24);
        let __th_26 = cons(vec![150, 70040, 0], __th_25);
        let __th_27 = cons(vec![2, 10, 5, outer_off], __th_26);
        cons(vec![7, l_epi_er], __th_27)
    };
    let ar = {
        let __th_1 = af;
        let __th_2 = cons(vec![0, l_catch_r], __th_1);
        let __th_3 = cons(vec![4, 3, 7], __th_2);
        let __th_4 = cons(vec![4, 14, 7], __th_3);
        let __th_5 = cons(vec![1, 7, 0], __th_4);
        let __th_6 = cons(vec![9, "rt_ffi_set_last_err_val"], __th_5);
        let __th_7 = cons(vec![2, 7, 5, al_wrap((base_off - 80))], __th_6);
        let __th_8 = cons(vec![4, 6, 1], __th_7);
        let __th_9 = cons(vec![9, "rt_arena_unwind_to_depth"], __th_8);
        let __th_10 = cons(vec![2, 7, 5, al_wrap((base_off - 112))], __th_9);
        cons(vec![9, "rt_ffi_cleanup_unwind"], __th_10)
    };
    let __th_1 = xa_be_x64_tramp_restore_tc(tc_offs, 0, base_off, ar);
    let __th_2 = cons(vec![150, 70048, 1], __th_1);
    let __th_3 = cons(vec![71, 70016, 12], __th_2);
    let __th_4 = cons(vec![71, 70024, 13], __th_3);
    let __th_5 = cons(vec![70, 11, 70040], __th_4);
    let __th_6 = cons(vec![12, 11, 1], __th_5);
    let __th_7 = cons(vec![71, 70040, 11], __th_6);
    let __th_8 = cons(vec![2, 10, 5, outer_off], __th_7);
    cons(vec![0, l_epi_er], __th_8)
}

/// Emit Win64 C-ABI export-c / callback trampoline with explicit `:on-error` sentinel (saves nonvol GPRs + xmm6..15,
/// preserves LastError, pins r15=tc, uses 4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0).
pub fn xa_be_x64_emit_export_c_tramp_win64_err(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, on_err: Val) -> Val {
    let nparams = xa_list_len(params);
    let m_slots = (if (nparams > 0) { nparams } else { 1 });
    let base_off = al_wrap((-16 - al_wrap((m_slots * 8))));
    let outer_off = al_wrap((base_off - 120));
    let raw_frame = al_wrap((al_wrap((m_slots * 8)) + 128));
    let frame_sz = (if ((raw_frame & 15) == 0) { raw_frame } else { al_wrap((raw_frame + 8)) });
    let tc_offs = vec![208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064];
    let l_fail = concat(".Ltramp_fail_", c_sym);
    let a0 = xa_be_x64_win64_save_xmms(6, vec![
        vec![12, 4, 264],
        vec![18, 15],
        vec![18, 14],
        vec![18, 13],
        vec![18, 12],
        vec![18, 6],
        vec![18, 7],
        vec![18, 5],
        vec![18, 3],
        vec![0, c_sym]
    ]);
    let a1 = {
        let __th_1 = a0;
        let __th_2 = cons(vec![1, 5, 4], __th_1);
        let __th_3 = cons(vec![3, 4, 192, 1], __th_2);
        let __th_4 = cons(vec![3, 4, 200, 2], __th_3);
        let __th_5 = cons(vec![3, 4, 208, 8], __th_4);
        let __th_6 = cons(vec![3, 4, 216, 9], __th_5);
        let __th_7 = cons(vec![96, 4, 224, 0], __th_6);
        let __th_8 = cons(vec![96, 4, 232, 1], __th_7);
        let __th_9 = cons(vec![96, 4, 240, 2], __th_8);
        let __th_10 = cons(vec![96, 4, 248, 3], __th_9);
        let __th_11 = cons(vec![9, "GetLastError"], __th_10);
        let __th_12 = cons(vec![3, 4, 256, 0], __th_11);
        let __th_13 = cons(vec![9, "rt_lib_enter"], __th_12);
        let __th_14 = cons(vec![1, 15, 0], __th_13);
        let __th_15 = cons(vec![2, 1, 4, 256], __th_14);
        let __th_16 = cons(vec![9, "SetLastError"], __th_15);
        let __th_17 = cons(vec![10, 15, 0], __th_16);
        let __th_18 = cons(vec![5, "e", l_fail], __th_17);
        let __th_19 = cons(vec![70, 12, 70016], __th_18);
        let __th_20 = cons(vec![70, 13, 70024], __th_19);
        let __th_21 = cons(vec![4, 3, 7], __th_20);
        let __th_22 = cons(vec![4, 14, 7], __th_21);
        let __th_23 = cons(vec![1, 10, 4], __th_22);
        let __th_24 = cons(vec![4, 11, 0], __th_23);
        let __th_25 = cons(vec![3, 4, 0, 11], __th_24);
        let __th_26 = cons(vec![20, m_slots], __th_25);
        let __th_27 = cons(vec![12, 4, al_wrap((frame_sz + 8))], __th_26);
        cons(vec![3, 5, outer_off, 10], __th_27)
    };
    let a2 = xa_be_x64_tramp_nil_slots(0, m_slots, a1);
    let a4 = xa_be_x64_tramp_win64_entry_onto(c_sym, tc_offs, base_off, a2);
    let a5 = xa_be_x64_tramp_marshal_args_win64(params, 0, outer_off, a4);
    let a6 = xa_be_x64_tramp_load_alien_args(0, nparams, a5);
    let a7 = {
        let __th_1 = a6;
        let __th_2 = cons(vec![9, alien_fn], __th_1);
        cons(vec![3, 5, -16, 0], __th_2)
    };
    let a8 = xa_be_x64_tramp_unmarshal_ret_off(ret_ty, outer_off, 192, a7);
    let a11 = xa_be_x64_tramp_win64_exit_onto(c_sym, tc_offs, base_off, outer_off, a8);
    let a12 = (if (ret_ty == "void") { a11 } else { (if (ret_ty == "f64") { cons(vec![95, 0, 10, 192], a11) } else { (if (ret_ty == "f32") { cons(vec![114, 0, 10, 192], a11) } else { cons(vec![2, 0, 10, 192], a11) }) }) });
    let a13 = xa_be_x64_win64_restore_xmms(6, cons(vec![1, 4, 10], a12));
    let a14 = {
        let __th_1 = a13;
        let __th_2 = cons(vec![11, 4, 264], __th_1);
        let __th_3 = cons(vec![19, 15], __th_2);
        let __th_4 = cons(vec![19, 14], __th_3);
        let __th_5 = cons(vec![19, 13], __th_4);
        let __th_6 = cons(vec![19, 12], __th_5);
        let __th_7 = cons(vec![19, 6], __th_6);
        let __th_8 = cons(vec![19, 7], __th_7);
        let __th_9 = cons(vec![19, 5], __th_8);
        let __th_10 = cons(vec![19, 3], __th_9);
        cons(vec![21], __th_10)
    };
    let a17 = xa_be_x64_tramp_win64_catch_onto(c_sym, tc_offs, base_off, outer_off, a14);
    let a18 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, a17);
    let a19 = xa_be_x64_win64_restore_xmms(6, cons(vec![1, 4, 10], a18));
    let a20 = {
        let __th_1 = a19;
        let __th_2 = cons(vec![11, 4, 264], __th_1);
        let __th_3 = cons(vec![19, 15], __th_2);
        let __th_4 = cons(vec![19, 14], __th_3);
        let __th_5 = cons(vec![19, 13], __th_4);
        let __th_6 = cons(vec![19, 12], __th_5);
        let __th_7 = cons(vec![19, 6], __th_6);
        let __th_8 = cons(vec![19, 7], __th_7);
        let __th_9 = cons(vec![19, 5], __th_8);
        let __th_10 = cons(vec![19, 3], __th_9);
        cons(vec![21], __th_10)
    };
    let a22 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, cons(vec![0, l_fail], a20));
    let a23 = xa_be_x64_win64_restore_xmms(6, a22);
    let a24 = {
        let __th_1 = a23;
        let __th_2 = cons(vec![11, 4, 264], __th_1);
        let __th_3 = cons(vec![19, 15], __th_2);
        let __th_4 = cons(vec![19, 14], __th_3);
        let __th_5 = cons(vec![19, 13], __th_4);
        let __th_6 = cons(vec![19, 12], __th_5);
        let __th_7 = cons(vec![19, 6], __th_6);
        let __th_8 = cons(vec![19, 7], __th_7);
        let __th_9 = cons(vec![19, 5], __th_8);
        let __th_10 = cons(vec![19, 3], __th_9);
        cons(vec![21], __th_10)
    };
    reverse(a24)
}

/// Save 15 TC offsets into `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_save` helper.
// local
fn xa_be_x64_tramp_save_tc_ptr(offs: Val, idx: Val, acc: Val) -> Val {
    if offs.is_none() {
        cons(vec![21], acc)
    } else {
        let __th_1 = acc;
        let __th_2 = cons(vec![70, 11, head(offs)], __th_1);
        let __th_3 = cons(vec![3, 7, al_wrap((0 - al_wrap((idx * 8)))), 11], __th_2);
        xa_be_x64_tramp_save_tc_ptr(tail(offs), al_wrap((idx + 1)), __th_3)
    }
}

/// Restore 15 TC offsets from `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_rest` helper.
// local
fn xa_be_x64_tramp_rest_tc_ptr(offs: Val, idx: Val, acc: Val) -> Val {
    if offs.is_none() {
        cons(vec![21], acc)
    } else {
        let __th_1 = acc;
        let __th_2 = cons(vec![2, 11, 7, al_wrap((0 - al_wrap((idx * 8))))], __th_1);
        let __th_3 = cons(vec![71, head(offs), 11], __th_2);
        xa_be_x64_tramp_rest_tc_ptr(tail(offs), al_wrap((idx + 1)), __th_3)
    }
}

/// Shared outlined SysV catch-barrier helper body using `r9` as record pointer and `r8` as saved caller `rsp`
/// (preserving `rdx`/`rsi`/`rdi` and storing exact caller `rsp` = `rsp + 8` inside `__xa_x64_tramp_sysv_entry`).
// local
fn xa_be_x64_tramp_sh_catch_barrier(tc_r15_p: Val, acc: Val) -> Val {
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![70, 1, 208], __th_1);
        let __th_3 = cons(vec![10, 1, 0], __th_2);
        let __th_4 = cons(vec![5, "e", ".Ltramp_sh_cbz"], __th_3);
        cons(vec![14, 9, 1, 32], __th_4)
    };
    let a1 = if al_truthy(&(tc_r15_p)) {
        {
            let __th_1 = a0;
            cons(vec![14, 0, 15, 63392], __th_1)
        }
    } else {
        {
            let __th_1 = a0;
            let __th_2 = cons(vec![70, 0, 0], __th_1);
            cons(vec![11, 0, 63392], __th_2)
        }
    };
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![22, 9, 0], __th_1);
        cons(vec![5, "ne", ".Ltramp_sh_cbc"], __th_2)
    };
    let a3 = if al_truthy(&(tc_r15_p)) {
        {
            let __th_1 = a2;
            let __th_2 = cons(vec![14, 9, 15, 66624], __th_1);
            let __th_3 = cons(vec![7, ".Ltramp_sh_cbp"], __th_2);
            let __th_4 = cons(vec![0, ".Ltramp_sh_cbc"], __th_3);
            cons(vec![14, 0, 15, 69632], __th_4)
        }
    } else {
        {
            let __th_1 = a2;
            let __th_2 = cons(vec![70, 9, 0], __th_1);
            let __th_3 = cons(vec![11, 9, 66624], __th_2);
            let __th_4 = cons(vec![7, ".Ltramp_sh_cbp"], __th_3);
            let __th_5 = cons(vec![0, ".Ltramp_sh_cbc"], __th_4);
            let __th_6 = cons(vec![70, 0, 0], __th_5);
            cons(vec![11, 0, 69632], __th_6)
        }
    };
    let a4 = {
        let __th_1 = a3;
        let __th_2 = cons(vec![22, 9, 0], __th_1);
        let __th_3 = cons(vec![5, "ae", "rt_err_catch_depth"], __th_2);
        let __th_4 = cons(vec![7, ".Ltramp_sh_cbp"], __th_3);
        cons(vec![0, ".Ltramp_sh_cbz"], __th_4)
    };
    let a5 = if al_truthy(&(tc_r15_p)) {
        cons(vec![14, 9, 15, 8704], a4)
    } else {
        cons(vec![11, 9, 8704], cons(vec![70, 9, 0], a4))
    };
    let __th_1 = a5;
    let __th_2 = cons(vec![0, ".Ltramp_sh_cbp"], __th_1);
    let __th_3 = cons(vec![3, 9, 0, 1], __th_2);
    let __th_4 = cons(vec![3, 9, 8, 5], __th_3);
    let __th_5 = cons(vec![3, 9, 16, 8], __th_4);
    let __th_6 = cons(vec![15, 0, "rt_bad_ret"], __th_5);
    let __th_7 = cons(vec![3, 9, 24, 0], __th_6);
    cons(vec![71, 208, 9], __th_7)
}

/// Shared outlined SysV entry helper `__xa_x64_tramp_sysv_entry` (`rdi=&rbp[base-off]`, `rsi=l_catch_f`,
/// `rdx=l_catch_r`, `r10=outer_rsp`, `rbp=tramp_rbp`, `rsp=tramp_rsp-8`).
// local
fn xa_be_x64_tramp_sh_entry(tc_r15_p: Val, acc: Val) -> Val {
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![0, "__xa_x64_tramp_sysv_entry"], __th_1);
        let __th_3 = cons(vec![14, 8, 4, 8], __th_2);
        let __th_4 = cons(vec![70, 0, 70040], __th_3);
        let __th_5 = cons(vec![70, 11, 70072], __th_4);
        let __th_6 = cons(vec![25, 11, 0], __th_5);
        let __th_7 = cons(vec![70, 1, 70064], __th_6);
        let __th_8 = cons(vec![25, 11, 1], __th_7);
        let __th_9 = cons(vec![5, "ne", ".Ltramp_sh_rin"], __th_8);
        let __th_10 = cons(vec![142, 10, 136, 0], __th_9);
        cons(vec![150, 70040, 1], __th_10)
    };
    let a1 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_clrf", a0);
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![70, 11, 320], __th_1);
        let __th_3 = cons(vec![3, 7, -16, 11], __th_2);
        let __th_4 = cons(vec![70, 11, 504], __th_3);
        let __th_5 = cons(vec![3, 7, -24, 11], __th_4);
        let __th_6 = cons(vec![70, 11, 65496], __th_5);
        let __th_7 = cons(vec![3, 7, -80, 11], __th_6);
        let __th_8 = cons(vec![70, 11, 216], __th_7);
        let __th_9 = cons(vec![3, 7, -96, 11], __th_8);
        let __th_10 = cons(vec![71, 344, 5], __th_9);
        let __th_11 = cons(vec![71, 352, 8], __th_10);
        cons(vec![71, 360, 6], __th_11)
    };
    let a3 = if al_truthy(&(tc_r15_p)) {
        cons(vec![14, 9, 15, 8704], a2)
    } else {
        cons(vec![11, 9, 8704], cons(vec![70, 9, 0], a2))
    };
    let a4 = {
        let __th_1 = a3;
        let __th_2 = cons(vec![142, 9, 0, 0], __th_1);
        let __th_3 = cons(vec![3, 9, 8, 5], __th_2);
        let __th_4 = cons(vec![3, 9, 16, 8], __th_3);
        let __th_5 = cons(vec![15, 0, "rt_bad_ret"], __th_4);
        let __th_6 = cons(vec![3, 9, 24, 0], __th_5);
        let __th_7 = cons(vec![71, 208, 9], __th_6);
        let __th_8 = cons(vec![21], __th_7);
        let __th_9 = cons(vec![0, ".Ltramp_sh_rin"], __th_8);
        let __th_10 = cons(vec![142, 10, 136, 1], __th_9);
        let __th_11 = cons(vec![11, 0, 1], __th_10);
        let __th_12 = cons(vec![71, 70040, 0], __th_11);
        let __th_13 = cons(vec![9, "__xa_x64_tramp_tc_save"], __th_12);
        let __th_14 = cons(vec![150, 63392, 0], __th_13);
        let __th_15 = cons(vec![150, 320, 3], __th_14);
        let __th_16 = cons(vec![150, 200, 0], __th_15);
        let __th_17 = cons(vec![150, 224, 0], __th_16);
        let __th_18 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_clrr", __th_17);
        let __th_19 = cons(vec![71, 344, 5], __th_18);
        let __th_20 = cons(vec![71, 352, 8], __th_19);
        cons(vec![71, 360, 2], __th_20)
    };
    cons(vec![21], xa_be_x64_tramp_sh_catch_barrier(tc_r15_p, a4))
}

/// Shared outlined SysV normal-exit helper `__xa_x64_tramp_sysv_exit` (`rdi=&rbp[base-off]`, returns `r10=outer_rsp`).
/// On outermost fast exit, clears `[rbp-8]=0` (dead marshaled args) and calls `rt_lib_exit_maybe_trim` so transient
/// >8 MiB C-FFI allocations are reclaimed and `MADV_DONTNEED`-trimmed automatically with zero small-call overhead.
// local
fn xa_be_x64_tramp_sh_exit(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![0, "__xa_x64_tramp_sysv_exit"], __th_1);
    let __th_3 = cons(vec![18, 7], __th_2);
    let __th_4 = cons(vec![2, 10, 7, -120], __th_3);
    let __th_5 = cons(vec![2, 11, 10, 136], __th_4);
    let __th_6 = cons(vec![28, 11, 11], __th_5);
    let __th_7 = cons(vec![5, "ne", ".Ltramp_sh_rex"], __th_6);
    let __th_8 = cons(vec![70, 11, 70064], __th_7);
    let __th_9 = cons(vec![28, 11, 11], __th_8);
    let __th_10 = cons(vec![5, "e", ".Ltramp_sh_clnf"], __th_9);
    let __th_11 = cons(vec![163, 7, 7], __th_10);
    let __th_12 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_11);
    let __th_13 = cons(vec![0, ".Ltramp_sh_clnf"], __th_12);
    let __th_14 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_cexf", __th_13);
    let __th_15 = cons(vec![142, 5, -8, 0], __th_14);
    let __th_16 = cons(vec![9, "rt_lib_exit_maybe_trim"], __th_15);
    let __th_17 = cons(vec![150, 208, 0], __th_16);
    let __th_18 = cons(vec![150, 200, 0], __th_17);
    let __th_19 = cons(vec![150, 224, 0], __th_18);
    let __th_20 = cons(vec![2, 7, 4, 0], __th_19);
    let __th_21 = cons(vec![2, 11, 7, -16], __th_20);
    let __th_22 = cons(vec![71, 320, 11], __th_21);
    let __th_23 = cons(vec![2, 11, 7, -24], __th_22);
    let __th_24 = cons(vec![71, 504, 11], __th_23);
    let __th_25 = cons(vec![2, 11, 7, -80], __th_24);
    let __th_26 = cons(vec![71, 65496, 11], __th_25);
    let __th_27 = cons(vec![2, 11, 7, -96], __th_26);
    let __th_28 = cons(vec![71, 216, 11], __th_27);
    let __th_29 = cons(vec![71, 70016, 12], __th_28);
    let __th_30 = cons(vec![71, 70024, 13], __th_29);
    let __th_31 = cons(vec![150, 70040, 0], __th_30);
    let __th_32 = cons(vec![19, 7], __th_31);
    let __th_33 = cons(vec![2, 10, 7, -120], __th_32);
    let __th_34 = cons(vec![21], __th_33);
    let __th_35 = cons(vec![0, ".Ltramp_sh_rex"], __th_34);
    let __th_36 = cons(vec![2, 7, 7, -112], __th_35);
    let __th_37 = cons(vec![70, 11, 70064], __th_36);
    let __th_38 = cons(vec![22, 11, 7], __th_37);
    let __th_39 = cons(vec![5, "e", ".Ltramp_sh_clnr"], __th_38);
    let __th_40 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_39);
    let __th_41 = cons(vec![0, ".Ltramp_sh_clnr"], __th_40);
    let __th_42 = cons(vec![2, 7, 4, 0], __th_41);
    let __th_43 = cons(vec![9, "__xa_x64_tramp_tc_rest"], __th_42);
    let __th_44 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_cexr", __th_43);
    let __th_45 = cons(vec![71, 70016, 12], __th_44);
    let __th_46 = cons(vec![71, 70024, 13], __th_45);
    let __th_47 = cons(vec![70, 11, 70040], __th_46);
    let __th_48 = cons(vec![12, 11, 1], __th_47);
    let __th_49 = cons(vec![71, 70040, 11], __th_48);
    let __th_50 = cons(vec![19, 7], __th_49);
    let __th_51 = cons(vec![2, 10, 7, -120], __th_50);
    cons(vec![21], __th_51)
}

/// Shared outlined SysV fast & reentrant catch helpers `__xa_x64_tramp_sysv_catch_f` / `_catch_r`
/// (`rdi=&rbp[base-off]`, `rax=err_val`, returns `r10=outer_rsp`).
// local
fn xa_be_x64_tramp_sh_catch(tc_r15_p: Val, acc: Val) -> Val {
    let af0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![0, "__xa_x64_tramp_sysv_catch_f"], __th_1);
        let __th_3 = cons(vec![18, 7], __th_2);
        let __th_4 = cons(vec![4, 3, 7], __th_3);
        cons(vec![4, 14, 7], __th_4)
    };
    let af1 = (if al_truthy(&(tc_r15_p)) { af0 } else { cons(vec![4, 15, 7], af0) });
    let af = {
        let __th_1 = af1;
        let __th_2 = cons(vec![1, 7, 0], __th_1);
        let __th_3 = cons(vec![9, "rt_ffi_set_last_err_val"], __th_2);
        let __th_4 = cons(vec![2, 7, 4, 0], __th_3);
        let __th_5 = cons(vec![2, 7, 7, -80], __th_4);
        let __th_6 = cons(vec![4, 6, 1], __th_5);
        let __th_7 = cons(vec![9, "rt_arena_unwind_to_depth"], __th_6);
        let __th_8 = cons(vec![163, 7, 7], __th_7);
        let __th_9 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_8);
        let __th_10 = cons(vec![150, 208, 0], __th_9);
        let __th_11 = cons(vec![150, 63392, 0], __th_10);
        let __th_12 = cons(vec![150, 200, 0], __th_11);
        let __th_13 = cons(vec![150, 224, 0], __th_12);
        let __th_14 = cons(vec![2, 7, 4, 0], __th_13);
        let __th_15 = cons(vec![2, 11, 7, -16], __th_14);
        let __th_16 = cons(vec![71, 320, 11], __th_15);
        let __th_17 = cons(vec![2, 11, 7, -24], __th_16);
        let __th_18 = cons(vec![71, 504, 11], __th_17);
        let __th_19 = cons(vec![2, 11, 7, -80], __th_18);
        let __th_20 = cons(vec![71, 65496, 11], __th_19);
        let __th_21 = cons(vec![2, 11, 7, -96], __th_20);
        let __th_22 = cons(vec![71, 216, 11], __th_21);
        let __th_23 = cons(vec![71, 70016, 12], __th_22);
        let __th_24 = cons(vec![71, 70024, 13], __th_23);
        let __th_25 = cons(vec![150, 70040, 0], __th_24);
        let __th_26 = cons(vec![19, 7], __th_25);
        let __th_27 = cons(vec![2, 10, 7, -120], __th_26);
        cons(vec![21], __th_27)
    };
    let ar0 = {
        let __th_1 = af;
        let __th_2 = cons(vec![0, "__xa_x64_tramp_sysv_catch_r"], __th_1);
        let __th_3 = cons(vec![18, 7], __th_2);
        let __th_4 = cons(vec![4, 3, 7], __th_3);
        cons(vec![4, 14, 7], __th_4)
    };
    let ar1 = (if al_truthy(&(tc_r15_p)) { ar0 } else { cons(vec![4, 15, 7], ar0) });
    let __th_1 = ar1;
    let __th_2 = cons(vec![1, 7, 0], __th_1);
    let __th_3 = cons(vec![9, "rt_ffi_set_last_err_val"], __th_2);
    let __th_4 = cons(vec![2, 7, 4, 0], __th_3);
    let __th_5 = cons(vec![2, 7, 7, -80], __th_4);
    let __th_6 = cons(vec![4, 6, 1], __th_5);
    let __th_7 = cons(vec![9, "rt_arena_unwind_to_depth"], __th_6);
    let __th_8 = cons(vec![2, 7, 4, 0], __th_7);
    let __th_9 = cons(vec![2, 7, 7, -112], __th_8);
    let __th_10 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_9);
    let __th_11 = cons(vec![2, 7, 4, 0], __th_10);
    let __th_12 = cons(vec![9, "__xa_x64_tramp_tc_rest"], __th_11);
    let __th_13 = cons(vec![150, 70048, 1], __th_12);
    let __th_14 = cons(vec![71, 70016, 12], __th_13);
    let __th_15 = cons(vec![71, 70024, 13], __th_14);
    let __th_16 = cons(vec![70, 11, 70040], __th_15);
    let __th_17 = cons(vec![12, 11, 1], __th_16);
    let __th_18 = cons(vec![71, 70040, 11], __th_17);
    let __th_19 = cons(vec![19, 7], __th_18);
    let __th_20 = cons(vec![2, 10, 7, -120], __th_19);
    cons(vec![21], __th_20)
}

/// Emit once-per-object shared SysV export-c TC save/restore, entry/exit/catch, and `gs:` restore helpers.
pub fn xa_be_x64_tramp_shared_helpers(tc_r15_p: Val) -> Val {
    let tc_offs = vec![208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064];
    let a1 = xa_be_x64_tramp_save_tc_ptr(tc_offs, 0, vec![vec![0, "__xa_x64_tramp_tc_save"]]);
    let a2 = xa_be_x64_tramp_rest_tc_ptr(tc_offs, 0, cons(vec![0, "__xa_x64_tramp_tc_rest"], a1));
    let __th_1 = if al_truthy(&(tc_r15_p)) {
        a2
    } else {
        cons(
            vec![21],
            xa_be_x64_tramp_emit_gs_restore(".Ltramp_sh_gsp", ".Ltramp_sh_gsd", cons(vec![0, "__xa_x64_tramp_gs_rest"], a2))
        )
    };
    let __th_2 = xa_be_x64_tramp_sh_entry(tc_r15_p, __th_1);
    let __th_3 = xa_be_x64_tramp_sh_exit(__th_2);
    let __th_4 = xa_be_x64_tramp_sh_catch(tc_r15_p, __th_3);
    reverse(__th_4)
}

/// Emit inline or outlined 15-slot TC save onto reversed IR accumulator `acc`.
// local
fn xa_be_x64_tramp_save_tc_opt(tc_offs: Val, base_off: Val, out_p: Val, acc: Val) -> Val {
    if al_truthy(&(out_p)) {
        cons(vec![9, "__xa_x64_tramp_tc_save"], cons(vec![14, 7, 5, base_off], acc))
    } else {
        xa_be_x64_tramp_save_tc(tc_offs, 0, base_off, acc)
    }
}

/// Emit inline or outlined 15-slot TC restore onto reversed IR accumulator `acc`.
// local
fn xa_be_x64_tramp_rest_tc_opt(tc_offs: Val, base_off: Val, out_p: Val, acc: Val) -> Val {
    if al_truthy(&(out_p)) {
        cons(vec![9, "__xa_x64_tramp_tc_rest"], cons(vec![14, 7, 5, base_off], acc))
    } else {
        xa_be_x64_tramp_restore_tc(tc_offs, 0, base_off, acc)
    }
}

/// Emit SysV FFI v2 TC entry setup with optional outlined shared helper (`out-p`). Both `gs:` and `tc-r15`
/// admit the 4-slot fast path strictly when `TC[70040]==TC[70072]==TC[70064]==0` and clear ffi-last-err through
/// `xa-be-x64-tramp-clear-err-onto`, keeping `rt_lib_err_active` balanced on every export and callback.
pub fn xa_be_x64_tramp_sysv_entry_onto_opt(c_sym: Val, tc_offs: Val, base_off: Val, tc_r15_p: Val, out_p: Val, acc: Val) -> Val {
    let l_catch_f = concat(".Ltramp_catf_", c_sym);
    let l_catch_r = concat(".Ltramp_catr_", c_sym);
    if al_truthy(&(out_p)) {
        let __th_1 = acc;
        let __th_2 = cons(vec![14, 7, 5, base_off], __th_1);
        let __th_3 = cons(vec![15, 6, l_catch_f], __th_2);
        let __th_4 = cons(vec![15, 2, l_catch_r], __th_3);
        cons(vec![9, "__xa_x64_tramp_sysv_entry"], __th_4)
    } else {
        let l_reent_in = concat(".Ltramp_rin_", c_sym);
        let l_body = concat(".Ltramp_body_", c_sym);
        let a_f0 = {
            let __th_1 = acc;
            let __th_2 = cons(vec![70, 0, 70040], __th_1);
            let __th_3 = cons(vec![70, 11, 70072], __th_2);
            let __th_4 = cons(vec![25, 11, 0], __th_3);
            let __th_5 = cons(vec![70, 1, 70064], __th_4);
            let __th_6 = cons(vec![25, 11, 1], __th_5);
            let __th_7 = cons(vec![5, "ne", l_reent_in], __th_6);
            let __th_8 = cons(vec![142, 10, 136, 0], __th_7);
            cons(vec![150, 70040, 1], __th_8)
        };
        let a_f1 = xa_be_x64_tramp_clear_err_onto(concat(".Ltramp_clrf_", c_sym), a_f0);
        let a_f2 = {
            let __th_1 = a_f1;
            let __th_2 = cons(vec![70, 11, 320], __th_1);
            let __th_3 = cons(vec![3, 5, al_wrap((base_off - 16)), 11], __th_2);
            let __th_4 = cons(vec![70, 11, 504], __th_3);
            let __th_5 = cons(vec![3, 5, al_wrap((base_off - 24)), 11], __th_4);
            let __th_6 = cons(vec![70, 11, 65496], __th_5);
            let __th_7 = cons(vec![3, 5, al_wrap((base_off - 80)), 11], __th_6);
            let __th_8 = cons(vec![70, 11, 216], __th_7);
            let __th_9 = cons(vec![3, 5, al_wrap((base_off - 96)), 11], __th_8);
            let __th_10 = cons(vec![71, 344, 5], __th_9);
            let __th_11 = cons(vec![71, 352, 4], __th_10);
            let __th_12 = cons(vec![15, 11, l_catch_f], __th_11);
            cons(vec![71, 360, 11], __th_12)
        };
        let a_f3 = if al_truthy(&(tc_r15_p)) {
            cons(vec![14, 2, 15, 8704], a_f2)
        } else {
            cons(vec![11, 2, 8704], cons(vec![70, 2, 0], a_f2))
        };
        let a_r0 = {
            let __th_1 = a_f3;
            let __th_2 = cons(vec![142, 2, 0, 0], __th_1);
            let __th_3 = cons(vec![3, 2, 8, 5], __th_2);
            let __th_4 = cons(vec![3, 2, 16, 4], __th_3);
            let __th_5 = cons(vec![15, 0, "rt_bad_ret"], __th_4);
            let __th_6 = cons(vec![3, 2, 24, 0], __th_5);
            let __th_7 = cons(vec![71, 208, 2], __th_6);
            let __th_8 = cons(vec![7, l_body], __th_7);
            let __th_9 = cons(vec![0, l_reent_in], __th_8);
            let __th_10 = cons(vec![142, 10, 136, 1], __th_9);
            let __th_11 = cons(vec![11, 0, 1], __th_10);
            cons(vec![71, 70040, 0], __th_11)
        };
        let a_r1 = xa_be_x64_tramp_save_tc_opt(tc_offs, base_off, None, a_r0);
        let a_r2 = {
            let __th_1 = a_r1;
            let __th_2 = cons(vec![150, 63392, 0], __th_1);
            let __th_3 = cons(vec![150, 320, 3], __th_2);
            let __th_4 = cons(vec![150, 200, 0], __th_3);
            let __th_5 = cons(vec![150, 224, 0], __th_4);
            xa_be_x64_tramp_clear_err_onto(concat(".Ltramp_clrr_", c_sym), __th_5)
        };
        let __th_1 = a_r2;
        let __th_2 = cons(vec![71, 344, 5], __th_1);
        let __th_3 = cons(vec![71, 352, 4], __th_2);
        let __th_4 = cons(vec![15, 11, l_catch_r], __th_3);
        let __th_5 = cons(vec![71, 360, 11], __th_4);
        let __th_6 = xa_be_x64_tramp_catch_barrier_onto(c_sym, __th_5);
        cons(vec![0, l_body], __th_6)
    }
}

/// Emit SysV FFI v2 normal-return TC restoration with optional outlined shared helper (`out-p`).
pub fn xa_be_x64_tramp_sysv_exit_onto_opt(c_sym: Val, tc_offs: Val, base_off: Val, outer_off: Val, nparams: Val, tc_r15_p: Val, out_p: Val, acc: Val) -> Val {
    if al_truthy(&(out_p)) {
        let __th_1 = acc;
        let __th_2 = cons(vec![14, 7, 5, base_off], __th_1);
        cons(vec![9, "__xa_x64_tramp_sysv_exit"], __th_2)
    } else {
        let l_cln_r = concat(".Ltramp_clnr_", c_sym);
        let l_reent_ex = concat(".Ltramp_rex_", c_sym);
        let l_cln_f = concat(".Ltramp_clnf_", c_sym);
        let l_epi_ok = concat(".Ltramp_epok_", c_sym);
        let af0 = {
            let __th_1 = acc;
            let __th_2 = cons(vec![2, 10, 5, outer_off], __th_1);
            let __th_3 = cons(vec![2, 11, 10, 136], __th_2);
            let __th_4 = cons(vec![28, 11, 11], __th_3);
            let __th_5 = cons(vec![5, "ne", l_reent_ex], __th_4);
            let __th_6 = cons(vec![70, 11, 70064], __th_5);
            let __th_7 = cons(vec![28, 11, 11], __th_6);
            let __th_8 = cons(vec![5, "e", l_cln_f], __th_7);
            let __th_9 = cons(vec![163, 7, 7], __th_8);
            let __th_10 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_9);
            let __th_11 = cons(vec![0, l_cln_f], __th_10);
            let __th_12 = xa_be_x64_tramp_clear_err_onto(concat(".Ltramp_cexf_", c_sym), __th_11);
            let __th_13 = cons(vec![150, 208, 0], __th_12);
            let __th_14 = cons(vec![150, 200, 0], __th_13);
            cons(vec![150, 224, 0], __th_14)
        };
        let __th_1 = {
            let __th_1 = af0;
            let __th_2 = cons(vec![2, 11, 5, al_wrap((base_off - 16))], __th_1);
            let __th_3 = cons(vec![71, 320, 11], __th_2);
            let __th_4 = cons(vec![2, 11, 5, al_wrap((base_off - 24))], __th_3);
            let __th_5 = cons(vec![71, 504, 11], __th_4);
            let __th_6 = cons(vec![2, 11, 5, al_wrap((base_off - 80))], __th_5);
            let __th_7 = cons(vec![71, 65496, 11], __th_6);
            let __th_8 = cons(vec![2, 11, 5, al_wrap((base_off - 96))], __th_7);
            let __th_9 = cons(vec![71, 216, 11], __th_8);
            let __th_10 = cons(vec![71, 70016, 12], __th_9);
            let __th_11 = cons(vec![71, 70024, 13], __th_10);
            let __th_12 = cons(vec![150, 70040, 0], __th_11);
            let __th_13 = cons(vec![2, 10, 5, outer_off], __th_12);
            let __th_14 = cons(vec![7, l_epi_ok], __th_13);
            let __th_15 = cons(vec![0, l_reent_ex], __th_14);
            let __th_16 = cons(vec![2, 7, 5, al_wrap((base_off - 112))], __th_15);
            let __th_17 = cons(vec![70, 11, 70064], __th_16);
            let __th_18 = cons(vec![22, 11, 7], __th_17);
            let __th_19 = cons(vec![5, "e", l_cln_r], __th_18);
            let __th_20 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_19);
            cons(vec![0, l_cln_r], __th_20)
        };
        let __th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, None, __th_1);
        let __th_3 = xa_be_x64_tramp_clear_err_onto(concat(".Ltramp_cexr_", c_sym), __th_2);
        let __th_4 = cons(vec![71, 70016, 12], __th_3);
        let __th_5 = cons(vec![71, 70024, 13], __th_4);
        let __th_6 = cons(vec![70, 11, 70040], __th_5);
        let __th_7 = cons(vec![12, 11, 1], __th_6);
        let __th_8 = cons(vec![71, 70040, 11], __th_7);
        let __th_9 = cons(vec![2, 10, 5, outer_off], __th_8);
        cons(vec![0, l_epi_ok], __th_9)
    }
}

/// Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined shared helpers (`out-p`).
pub fn xa_be_x64_tramp_sysv_catch_onto_opt(c_sym: Val, tc_offs: Val, base_off: Val, outer_off: Val, tc_r15_p: Val, out_p: Val, acc: Val) -> Val {
    let l_catch_f = concat(".Ltramp_catf_", c_sym);
    let l_catch_r = concat(".Ltramp_catr_", c_sym);
    let l_epi_er = concat(".Ltramp_eper_", c_sym);
    if al_truthy(&(out_p)) {
        let __th_1 = acc;
        let __th_2 = cons(vec![0, l_catch_f], __th_1);
        let __th_3 = cons(vec![14, 7, 5, base_off], __th_2);
        let __th_4 = cons(vec![9, "__xa_x64_tramp_sysv_catch_f"], __th_3);
        let __th_5 = cons(vec![7, l_epi_er], __th_4);
        let __th_6 = cons(vec![0, l_catch_r], __th_5);
        let __th_7 = cons(vec![14, 7, 5, base_off], __th_6);
        let __th_8 = cons(vec![9, "__xa_x64_tramp_sysv_catch_r"], __th_7);
        cons(vec![0, l_epi_er], __th_8)
    } else {
        let af0 = {
            let __th_1 = acc;
            let __th_2 = cons(vec![0, l_catch_f], __th_1);
            let __th_3 = cons(vec![4, 3, 7], __th_2);
            cons(vec![4, 14, 7], __th_3)
        };
        let af1 = (if al_truthy(&(tc_r15_p)) { af0 } else { cons(vec![4, 15, 7], af0) });
        let af = {
            let __th_1 = af1;
            let __th_2 = cons(vec![1, 7, 0], __th_1);
            let __th_3 = cons(vec![9, "rt_ffi_set_last_err_val"], __th_2);
            let __th_4 = cons(vec![2, 7, 5, al_wrap((base_off - 80))], __th_3);
            let __th_5 = cons(vec![4, 6, 1], __th_4);
            let __th_6 = cons(vec![9, "rt_arena_unwind_to_depth"], __th_5);
            let __th_7 = cons(vec![163, 7, 7], __th_6);
            let __th_8 = cons(vec![9, "rt_ffi_cleanup_unwind"], __th_7);
            let __th_9 = cons(vec![150, 208, 0], __th_8);
            let __th_10 = cons(vec![150, 63392, 0], __th_9);
            let __th_11 = cons(vec![150, 200, 0], __th_10);
            let __th_12 = cons(vec![150, 224, 0], __th_11);
            let __th_13 = cons(vec![2, 11, 5, al_wrap((base_off - 16))], __th_12);
            let __th_14 = cons(vec![71, 320, 11], __th_13);
            let __th_15 = cons(vec![2, 11, 5, al_wrap((base_off - 24))], __th_14);
            let __th_16 = cons(vec![71, 504, 11], __th_15);
            let __th_17 = cons(vec![2, 11, 5, al_wrap((base_off - 80))], __th_16);
            let __th_18 = cons(vec![71, 65496, 11], __th_17);
            let __th_19 = cons(vec![2, 11, 5, al_wrap((base_off - 96))], __th_18);
            let __th_20 = cons(vec![71, 216, 11], __th_19);
            let __th_21 = cons(vec![71, 70016, 12], __th_20);
            let __th_22 = cons(vec![71, 70024, 13], __th_21);
            let __th_23 = cons(vec![150, 70040, 0], __th_22);
            let __th_24 = cons(vec![2, 10, 5, outer_off], __th_23);
            cons(vec![7, l_epi_er], __th_24)
        };
        let ar0 = {
            let __th_1 = af;
            let __th_2 = cons(vec![0, l_catch_r], __th_1);
            let __th_3 = cons(vec![4, 3, 7], __th_2);
            cons(vec![4, 14, 7], __th_3)
        };
        let ar1 = (if al_truthy(&(tc_r15_p)) { ar0 } else { cons(vec![4, 15, 7], ar0) });
        let __th_1 = {
            let __th_1 = ar1;
            let __th_2 = cons(vec![1, 7, 0], __th_1);
            let __th_3 = cons(vec![9, "rt_ffi_set_last_err_val"], __th_2);
            let __th_4 = cons(vec![2, 7, 5, al_wrap((base_off - 80))], __th_3);
            let __th_5 = cons(vec![4, 6, 1], __th_4);
            let __th_6 = cons(vec![9, "rt_arena_unwind_to_depth"], __th_5);
            let __th_7 = cons(vec![2, 7, 5, al_wrap((base_off - 112))], __th_6);
            cons(vec![9, "rt_ffi_cleanup_unwind"], __th_7)
        };
        let __th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, None, __th_1);
        let __th_3 = cons(vec![150, 70048, 1], __th_2);
        let __th_4 = cons(vec![71, 70016, 12], __th_3);
        let __th_5 = cons(vec![71, 70024, 13], __th_4);
        let __th_6 = cons(vec![70, 11, 70040], __th_5);
        let __th_7 = cons(vec![12, 11, 1], __th_6);
        let __th_8 = cons(vec![71, 70040, 11], __th_7);
        let __th_9 = cons(vec![2, 10, 5, outer_off], __th_8);
        cons(vec![0, l_epi_er], __th_9)
    }
}

/// Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with optional outlined cold helpers (`out-p`).
pub fn xa_be_x64_emit_export_c_tramp_sysv_v2_opt(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, tc_r15_p: Val, on_err: Val, out_p: Val) -> Val {
    let nparams = xa_list_len(params);
    let arg_cnts = xa_be_x64_count_param_tys(params, 0, 0);
    let ngpr = head(arg_cnts);
    let nfpr = tail(arg_cnts);
    let m_slots = (if (nparams > 0) { nparams } else { 1 });
    let base_off = al_wrap((-16 - al_wrap((m_slots * 8))));
    let outer_off = al_wrap((base_off - 120));
    let raw_frame = al_wrap((al_wrap((m_slots * 8)) + 128));
    let frame_sz = (if ((raw_frame & 15) == 0) { raw_frame } else { al_wrap((raw_frame + 8)) });
    let tc_offs = vec![208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064];
    let l_fail = concat(".Ltramp_fail_", c_sym);
    let l_pr_ok = concat(".Ltramp_prok_", c_sym);
    let l_dn_ok = concat(".Ltramp_dnok_", c_sym);
    let l_pr_er = concat(".Ltramp_prer_", c_sym);
    let l_dn_er = concat(".Ltramp_dner_", c_sym);
    let l_gs_keep = concat(".Ltramp_gsk_", c_sym);
    let a0_pre = {
        let __th_1 = vec![vec![0, c_sym]];
        let __th_2 = cons(vec![18, 3], __th_1);
        let __th_3 = cons(vec![18, 5], __th_2);
        let __th_4 = cons(vec![18, 12], __th_3);
        let __th_5 = cons(vec![18, 13], __th_4);
        let __th_6 = cons(vec![18, 14], __th_5);
        let __th_7 = cons(vec![18, 15], __th_6);
        cons(vec![12, 4, 152], __th_7)
    };
    let a0_g = xa_be_x64_tramp_save_gprs(0, (if (ngpr > 6) { 6 } else { ngpr }), a0_pre);
    let a0_f = xa_be_x64_tramp_save_fprs(0, (if (nfpr > 8) { 8 } else { nfpr }), a0_g);
    let a0 = cons(vec![9, "rt_lib_enter"], a0_f);
    let a1a = {
        let __th_1 = a0;
        let __th_2 = cons(vec![10, 0, 0], __th_1);
        cons(vec![5, "e", l_fail], __th_2)
    };
    let a1b = if al_truthy(&(tc_r15_p)) {
        {
            let __th_1 = a1a;
            let __th_2 = cons(vec![1, 15, 0], __th_1);
            let __th_3 = cons(vec![70, 12, 70016], __th_2);
            let __th_4 = cons(vec![70, 13, 70024], __th_3);
            let __th_5 = cons(vec![4, 3, 7], __th_4);
            cons(vec![4, 14, 7], __th_5)
        }
    } else {
        {
            let __th_1 = a1a;
            let __th_2 = cons(vec![3, 4, 112, 2], __th_1);
            let __th_3 = cons(vec![3, 4, 120, 0], __th_2);
            let __th_4 = cons(vec![70, 11, 70032], __th_3);
            let __th_5 = cons(vec![3, 4, 128, 11], __th_4);
            let __th_6 = cons(vec![22, 2, 0], __th_5);
            let __th_7 = cons(vec![5, "e", l_gs_keep], __th_6);
            let __th_8 = cons(vec![71, 70032, 2], __th_7);
            let __th_9 = cons(vec![0, l_gs_keep], __th_8);
            let __th_10 = cons(vec![70, 12, 70016], __th_9);
            let __th_11 = cons(vec![70, 13, 70024], __th_10);
            let __th_12 = cons(vec![4, 3, 7], __th_11);
            let __th_13 = cons(vec![4, 14, 7], __th_12);
            cons(vec![4, 15, 7], __th_13)
        }
    };
    let a1 = {
        let __th_1 = a1b;
        let __th_2 = cons(vec![1, 10, 4], __th_1);
        let __th_3 = cons(vec![20, 0], __th_2);
        let __th_4 = cons(vec![1, 5, 4], __th_3);
        let __th_5 = cons(vec![20, m_slots], __th_4);
        let __th_6 = cons(vec![12, 4, frame_sz], __th_5);
        cons(vec![3, 5, outer_off, 10], __th_6)
    };
    let a2 = xa_be_x64_tramp_nil_slots(0, m_slots, a1);
    let a4 = xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, out_p, a2);
    let a5 = xa_be_x64_tramp_marshal_args_sysv(params, 0, 0, 0, 0, outer_off, c_sym, a4);
    let a6 = xa_be_x64_tramp_load_alien_args(0, nparams, a5);
    let a7 = {
        let __th_1 = a6;
        let __th_2 = cons(vec![9, alien_fn], __th_1);
        cons(vec![3, 5, -16, 0], __th_2)
    };
    let a8 = xa_be_x64_tramp_unmarshal_ret(ret_ty, outer_off, c_sym, a7);
    let a11 = xa_be_x64_tramp_sysv_exit_onto_opt(c_sym, tc_offs, base_off, outer_off, nparams, tc_r15_p, out_p, a8);
    let a12 = (if al_truthy(&(tc_r15_p)) { a11 } else { (if al_truthy(&(out_p)) { cons(vec![9, "__xa_x64_tramp_gs_rest"], a11) } else { xa_be_x64_tramp_emit_gs_restore(l_pr_ok, l_dn_ok, a11) }) });
    let a13 = (if (ret_ty == "void") { a12 } else { (if (ret_ty == "f64") { cons(vec![95, 0, 10, 0], a12) } else { (if (ret_ty == "f32") { cons(vec![114, 0, 10, 0], a12) } else { cons(vec![2, 0, 10, 0], a12) }) }) });
    let a14 = {
        let __th_1 = a13;
        let __th_2 = cons(vec![1, 4, 10], __th_1);
        let __th_3 = cons(vec![11, 4, 152], __th_2);
        let __th_4 = cons(vec![19, 15], __th_3);
        let __th_5 = cons(vec![19, 14], __th_4);
        let __th_6 = cons(vec![19, 13], __th_5);
        let __th_7 = cons(vec![19, 12], __th_6);
        let __th_8 = cons(vec![19, 5], __th_7);
        let __th_9 = cons(vec![19, 3], __th_8);
        cons(vec![21], __th_9)
    };
    let a17 = xa_be_x64_tramp_sysv_catch_onto_opt(c_sym, tc_offs, base_off, outer_off, tc_r15_p, out_p, a14);
    let a18 = (if al_truthy(&(tc_r15_p)) { a17 } else { (if al_truthy(&(out_p)) { cons(vec![9, "__xa_x64_tramp_gs_rest"], a17) } else { xa_be_x64_tramp_emit_gs_restore(l_pr_er, l_dn_er, a17) }) });
    let a19 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, a18);
    let a20 = {
        let __th_1 = a19;
        let __th_2 = cons(vec![1, 4, 10], __th_1);
        let __th_3 = cons(vec![11, 4, 152], __th_2);
        let __th_4 = cons(vec![19, 15], __th_3);
        let __th_5 = cons(vec![19, 14], __th_4);
        let __th_6 = cons(vec![19, 13], __th_5);
        let __th_7 = cons(vec![19, 12], __th_6);
        let __th_8 = cons(vec![19, 5], __th_7);
        let __th_9 = cons(vec![19, 3], __th_8);
        cons(vec![21], __th_9)
    };
    let a22 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, cons(vec![0, l_fail], a20));
    let a23 = {
        let __th_1 = a22;
        let __th_2 = cons(vec![11, 4, 152], __th_1);
        let __th_3 = cons(vec![19, 15], __th_2);
        let __th_4 = cons(vec![19, 14], __th_3);
        let __th_5 = cons(vec![19, 13], __th_4);
        let __th_6 = cons(vec![19, 12], __th_5);
        let __th_7 = cons(vec![19, 5], __th_6);
        let __th_8 = cons(vec![19, 3], __th_7);
        cons(vec![21], __th_8)
    };
    reverse(a23)
}

/// Emit self-contained SysV x86-64 FFI v2 export-c / callback trampoline with explicit `:on-error` sentinel.
pub fn xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, tc_r15_p: Val, on_err: Val) -> Val {
    xa_be_x64_emit_export_c_tramp_sysv_v2_opt(c_sym, alien_fn, params, ret_ty, tc_r15_p, on_err, None)
}

/// Count GPR and FP parameters in an export-c parameter list (`c-bytes` consumes 2 GPR slots), returning (cons ng nf).
pub fn xa_be_x64_count_param_tys(params: Val, ng: Val, nf: Val) -> Val {
    if params.is_none() {
        cons(ng, nf)
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if ((fty == "f64") || (fty == "f32")) {
            xa_be_x64_count_param_tys(tail(params), ng, al_wrap((nf + 1)))
        } else if ((fty == "c-bytes") || (fty == "c-mut-bytes")) {
            xa_be_x64_count_param_tys(tail(params), al_wrap((ng + 2)), nf)
        } else {
            xa_be_x64_count_param_tys(tail(params), al_wrap((ng + 1)), nf)
        }
    }
}

/// Emit x86-64 export-c trampoline IR with optional shared-helper outlining (`out-p`).
pub fn xa_be_x64_emit_export_c_tramp_lbl_td_opt(export_decl: Val, lib_pfx: Val, flbl: Val, td: Val, out_p: Val) -> Val {
    let c_sym = xa_ffi_exp_c_sym(export_decl);
    let alien_fn = (if stringp(flbl) { flbl } else { xa_ffi_exp_alien_fn(export_decl).to_string() });
    let params = xa_ffi_exp_params(export_decl);
    let ret_ty = xa_ffi_exp_ret(export_decl).to_string();
    let on_err = xa_ffi_exp_on_error(export_decl);
    let win64_p = (if (!td.is_none()) { xa_tgt_win64_abi_p(td) } else { None });
    let tc_r15_p = (if (!td.is_none()) { xa_tgt_tc_r15_p(td) } else { None });
    if al_truthy(&(win64_p)) {
        xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err)
    } else if al_truthy(&(tc_r15_p)) {
        xa_be_x64_emit_export_c_tramp_sysv_v2_opt(c_sym, alien_fn, params, ret_ty, true, on_err, out_p)
    } else {
        xa_be_x64_emit_export_c_tramp_sysv_v2_opt(c_sym, alien_fn, params, ret_ty, None, on_err, out_p)
    }
}

/// Emit x86-64 export-c trampoline IR for target descriptor td (SysV 0..16, Android-x64 tc-r15, Win64).
pub fn xa_be_x64_emit_export_c_tramp_lbl_td(export_decl: Val, lib_pfx: Val, flbl: Val, td: Val) -> Val {
    xa_be_x64_emit_export_c_tramp_lbl_td_opt(export_decl, lib_pfx, flbl, td, None)
}

/// Push a catch-return barrier record {prev, rbp, rsp, rt_bad_ret} above the outer frames' records onto the reversed
/// trampoline IR (gs:[208] is saved and restored by the caller on both exits), matching the SysV v1 export-c trampoline:
/// nested catch-return frames never overwrite outer records and an escaping return-val traps into the catch path.
pub fn xa_be_x64_tramp_catch_barrier_onto(c_sym: Val, acc: Val) -> Val {
    let l_cb_zero = concat(".Ltramp_cbz_", c_sym);
    let l_cb_chk = concat(".Ltramp_cbc_", c_sym);
    let l_cb_push = concat(".Ltramp_cbp_", c_sym);
    let __th_1 = acc;
    let __th_2 = cons(vec![70, 1, 208], __th_1);
    let __th_3 = cons(vec![10, 1, 0], __th_2);
    let __th_4 = cons(vec![5, "e", l_cb_zero], __th_3);
    let __th_5 = cons(vec![14, 2, 1, 32], __th_4);
    let __th_6 = cons(vec![70, 0, 0], __th_5);
    let __th_7 = cons(vec![11, 0, 63392], __th_6);
    let __th_8 = cons(vec![22, 2, 0], __th_7);
    let __th_9 = cons(vec![5, "ne", l_cb_chk], __th_8);
    let __th_10 = cons(vec![70, 2, 0], __th_9);
    let __th_11 = cons(vec![11, 2, 66624], __th_10);
    let __th_12 = cons(vec![7, l_cb_push], __th_11);
    let __th_13 = cons(vec![0, l_cb_chk], __th_12);
    let __th_14 = cons(vec![70, 0, 0], __th_13);
    let __th_15 = cons(vec![11, 0, 69632], __th_14);
    let __th_16 = cons(vec![22, 2, 0], __th_15);
    let __th_17 = cons(vec![5, "ae", "rt_err_catch_depth"], __th_16);
    let __th_18 = cons(vec![7, l_cb_push], __th_17);
    let __th_19 = cons(vec![0, l_cb_zero], __th_18);
    let __th_20 = cons(vec![70, 2, 0], __th_19);
    let __th_21 = cons(vec![11, 2, 8704], __th_20);
    let __th_22 = cons(vec![0, l_cb_push], __th_21);
    let __th_23 = cons(vec![3, 2, 0, 1], __th_22);
    let __th_24 = cons(vec![3, 2, 8, 5], __th_23);
    let __th_25 = cons(vec![3, 2, 16, 4], __th_24);
    let __th_26 = cons(vec![15, 0, "rt_bad_ret"], __th_25);
    let __th_27 = cons(vec![3, 2, 24, 0], __th_26);
    cons(vec![71, 208, 2], __th_27)
}

/// Clear this thread's ffi-last-err (TC[70048]) and, only on its 1 -> 0 transition, lock-decrement rt_lib_err_active
/// inline (r10/r11 scratch, flags clobbered) as rt_ffi_clear_last_err does, with no call or extra runtime root: the
/// count then equals the number of TCs holding an unread alien_last_error, which the TC-free leaf entry guard needs.
/// Every SysV v2 entry and normal exit (`gs:` and `tc-r15`, exports and static callbacks) clears through it.
pub fn xa_be_x64_tramp_clear_err_onto(l_skip: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![70, 11, 70048], __th_1);
    let __th_3 = cons(vec![28, 11, 11], __th_2);
    let __th_4 = cons(vec![5, "e", l_skip], __th_3);
    let __th_5 = cons(vec![150, 70048, 0], __th_4);
    let __th_6 = cons(vec![15, 11, "rt_lib_err_active"], __th_5);
    let __th_7 = cons(vec![4, 10, -1], __th_6);
    let __th_8 = cons(vec![72, 11, 0, 10], __th_7);
    cons(vec![0, l_skip], __th_8)
}

