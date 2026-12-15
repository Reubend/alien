// [Alien pure view (rust) | 102 fns, 0 structs | 0 effectful]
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

// local
fn xa_be_x64_pp_sld_has_cand_p(xs: Val) -> bool {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let op = head(i0);
        let r1 = tail(xs);
        if (!((op == 42) || (op == 120))) {
            xa_be_x64_pp_sld_has_cand_p(r1)
        } else {
            let d = nth(1, i0);
            let rc = (if ((head(head(r1)) == 0) && pairp(tail(r1))) { tail(r1) } else { r1 });
            let i1 = head(rc);
            let o1 = head(i1);
            if (pairp(tail(rc)) &&
                al_truthy(&({
                    let o2 = head(head(tail(rc)));
                    (
                        ((o2 == 5) || (o2 == 6)) &&
                        (
                            (((o1 == 22) || (o1 == 28)) && ((!(nth(1, i1) == d)) && (!(nth(2, i1) == d)))) ||
                            ((o1 == 10) && (!(nth(1, i1) == d)))
                        )
                    )
                }))) {
                true
            } else {
                xa_be_x64_pp_sld_has_cand_p(r1)
            }
        }
    }
}

pub fn xa_be_x64_pp_sld_lv_ctx(ir: Val, no_mv_ret_p: Val, lv_ctx: Val) -> Val {
    if (!lv_ctx.is_none()) {
        lv_ctx
    } else {
        let ref_m = xa_be_x64_collect_ref_lbls(ir, HashMap::new());
        let sp = xa_be_x64_lv_split(
            ir,
            ref_m,
            None,
            0,
            None,
            None,
            None,
            (!al_truthy(&(no_mv_ret_p))),
            None,
            HashMap::new()
        );
        let blks_raw = nth(0, sp);
        let lbl_to_bid = nth(1, sp);
        let ret_mask = (if al_truthy(&(nth(2, sp))) { 61759 } else { (if al_eq(no_mv_ret_p, sym("sr1")) { 61497 } else { 61501 }) });
        let blks = if blks_raw.is_none() {
            None
        } else {
            xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, None, ret_mask, None)
        };
        let live_in_m = (if blks.is_none() { None } else { xa_be_x64_lv_solve(blks, blks.len()) });
        if live_in_m.is_none() {
            None
        } else {
            vec![lbl_to_bid, live_in_m, ret_mask, -1]
        }
    }
}

/// Explicit allowlist of strictly 0-argument non-returning runtime traps (excludes returning `rt_err_i64_msg`,
/// `rt_err_user`, and all argument-taking `rt_err_*` routines).
// local
fn xa_be_x64_pp_sld_trap_call_p(tgt: Val) -> bool {
    (
        stringp(tgt) &&
        (
            (tgt == "rt_prim_oob") ||
            (
                (tgt == "rt_prim_oob_val") ||
                (
                    (tgt == "rt_div_zero") ||
                    (
                        (tgt == "rt_gc_oom") ||
                        (
                            (tgt == "rt_sb_stack_err") ||
                            (
                                (tgt == "rt_sandbox_fuel_err") ||
                                (
                                    (tgt == "rt_err_pair") ||
                                    (
                                        (tgt == "rt_err_pair_val") ||
                                        (
                                            (tgt == "rt_err_not_num") ||
                                            (
                                                (tgt == "rt_err_not_num_val") ||
                                                (
                                                    (tgt == "rt_err_not_str") ||
                                                    (
                                                        (tgt == "rt_err_not_str_val") ||
                                                        (
                                                            (tgt == "rt_err_not_vec") ||
                                                            (
                                                                (tgt == "rt_err_str_big") ||
                                                                (
                                                                    (tgt == "rt_err_str_big_val") ||
                                                                    (
                                                                        (tgt == "rt_err_arity") ||
                                                                        (
                                                                            (tgt == "rt_err_notfn") ||
                                                                            (
                                                                                (tgt == "rt_err_type") ||
                                                                                (
                                                                                    (tgt == "rt_err_type_val") ||
                                                                                    (
                                                                                        (tgt == "rt_err_i64raw_ovf") ||
                                                                                        (
                                                                                            (tgt == "rt_err_catch_depth") ||
                                                                                            (
                                                                                                (tgt == "rt_err_not_map") ||
                                                                                                (
                                                                                                    (tgt == "rt_err_not_slice") ||
                                                                                                    (
                                                                                                        (tgt == "rt_err_depth") ||
                                                                                                        (
                                                                                                            (tgt == "rt_err_i32_rng") ||
                                                                                                            (
                                                                                                                (tgt == "rt_err_u8_rng") ||
                                                                                                                (
                                                                                                                    (tgt == "rt_err_f32add_len") ||
                                                                                                                    (
                                                                                                                        (tgt == "rt_err_i32add_len") ||
                                                                                                                        (
                                                                                                                            (tgt == "rt_err_nul") ||
                                                                                                                            ((tgt == "rt_err_io") || ((tgt == "rt_err_f64_int") || (tgt == "rt_err_arena_depth")))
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

/// Stage-0 tail-recursive CFG deadness proof for non-pointer-proven `d` (treats strictly 0-arg noreturn runtime
/// traps as dead exits; treats `op 75` (`pause`) as fallthrough; fails closed on all other calls or budget exhaustion).
// local
fn xa_be_x64_pp_sld_dead_cfg_p(d: i64, xs: Val, lt_m: Val, wl: Val, seen: Val, fuel: i64, em: Val, ev: Val, ret_m: i64) -> bool {
    if (fuel <= 0) {
        None
    } else if xs.is_none() {
        if wl.is_none() {
            true
        } else {
            let nx = head(wl);
            if seen.contains_key(nx) {
                xa_be_x64_pp_sld_dead_cfg_p(d, None, lt_m, tail(wl), seen, fuel, em, ev, ret_m)
            } else {
                let tl = lt_m.get(nx);
                if tl.is_none() {
                    None
                } else {
                    xa_be_x64_pp_sld_dead_cfg_p(d, tl, lt_m, tail(wl), map_put(seen, nx, true), fuel, em, ev, ret_m)
                }
            }
        }
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let bit = al_wrap((1 << (d & 63)));
        if (op == 0) {
            let lbl = nth(1, ins);
            if seen.contains_key(lbl) {
                xa_be_x64_pp_sld_dead_cfg_p(d, None, lt_m, wl, seen, fuel, em, ev, ret_m)
            } else {
                xa_be_x64_pp_sld_dead_cfg_p(d, r1, lt_m, wl, map_put(seen, lbl, true), al_wrap((fuel - 1)), em, ev, ret_m)
            }
        } else if ((op == 51) || (op == 75) || (op == 191) || (op == 267)) {
            xa_be_x64_pp_sld_dead_cfg_p(d, r1, lt_m, wl, seen, al_wrap((fuel - 1)), em, ev, ret_m)
        } else if (op == 21) {
            if ((ret_m & bit) == 0) {
                xa_be_x64_pp_sld_dead_cfg_p(d, None, lt_m, wl, seen, al_wrap((fuel - 1)), em, ev, ret_m)
            } else {
                None
            }
        } else if (op == 9) {
            if al_truthy(&(xa_be_x64_pp_sld_trap_call_p(nth(1, ins)))) {
                xa_be_x64_pp_sld_dead_cfg_p(d, None, lt_m, wl, seen, al_wrap((fuel - 1)), em, ev, ret_m)
            } else {
                None
            }
        } else if ((op == 7) || (op == 8)) {
            let tgt = nth(1, ins);
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                xa_be_x64_pp_sld_dead_cfg_p(d, None, lt_m, cons(tgt, wl), seen, al_wrap((fuel - 1)), em, ev, ret_m)
            } else {
                None
            }
        } else if ((op == 5) || (op == 6)) {
            let tgt = nth(2, ins);
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) {
                xa_be_x64_pp_sld_dead_cfg_p(d, r1, lt_m, cons(tgt, wl), seen, al_wrap((fuel - 1)), em, ev, ret_m)
            } else {
                None
            }
        } else if ((op == 59) || (op == 60)) {
            None
        } else {
            let u0 = xa_be_x64_lv_step(ins, 0, em, ev, None, 0);
            if (!((u0 & bit) == 0)) {
                None
            } else {
                let u1 = xa_be_x64_lv_step(ins, bit, em, ev, None, 0);
                if ((u1 & bit) == 0) {
                    xa_be_x64_pp_sld_dead_cfg_p(d, None, lt_m, wl, seen, al_wrap((fuel - 1)), em, ev, ret_m)
                } else {
                    xa_be_x64_pp_sld_dead_cfg_p(d, r1, lt_m, wl, seen, al_wrap((fuel - 1)), em, ev, ret_m)
                }
            }
        }
    }
}

/// Exact deadness check for register `d` starting at `xs` (peephole bounded scan + exact CFG `lv-ctx`).
pub fn xa_be_x64_pp_sld_dead_p(d: i64, xs: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> bool {
    al_or(
        xa_be_x64_pp_r2_dead_sr_p(d, xs, lt_m, no_mv_ret_p, 96),
        || if (!lv_ctx.is_none()) {
            if (!(d == nth(3, lv_ctx))) {
                xa_be_x64_pp_hbm_reg_dead_p(d, xs, nth(0, lv_ctx), nth(1, lv_ctx), nth(2, lv_ctx))
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Deadness check for non-pointer-proven `d` (adds CFG traversal treating 0-arg noreturn traps as dead exits).
// local
fn xa_be_x64_pp_sld_dead_nonptr_p(d: i64, xs: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> bool {
    al_or(
        xa_be_x64_pp_sld_dead_p(d, xs, lt_m, no_mv_ret_p, lv_ctx),
        || if (lv_ctx.is_none() || (!(d == nth(3, lv_ctx)))) {
            {
                let rm = (if lv_ctx.is_none() { 61501 } else { nth(2, lv_ctx) });
                xa_be_x64_pp_sld_dead_cfg_p(d, xs, lt_m, None, HashMap::new(), 800, HashMap::new(), None, rm)
            }
        } else {
            None
        }
    )
}

/// Exact deadness check for register `d` at local branch target `lbl`.
pub fn xa_be_x64_pp_sld_dead_lbl_p(d: i64, lbl: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val, nonptr_p: bool) -> bool {
    al_or(
        if (!lv_ctx.is_none()) {
            if (!(d == nth(3, lv_ctx))) {
                {
                    let bid = (nth(0, lv_ctx)).get(lbl);
                    ((!bid.is_none()) && ((al_vec_ref(nth(1, lv_ctx), bid) & al_wrap((1 << (d & 63)))) == 0))
                }
            } else {
                None
            }
        } else {
            None
        },
        || {
            let tl = lt_m.get(lbl);
            if (!tl.is_none()) {
                if al_truthy(&(nonptr_p)) {
                    xa_be_x64_pp_sld_dead_nonptr_p(d, tl, lt_m, no_mv_ret_p, lv_ctx)
                } else {
                    xa_be_x64_pp_sld_dead_p(d, tl, lt_m, no_mv_ret_p, lv_ctx)
                }
            } else {
                None
            }
        }
    )
}

/// O(1) check: `(120 d ...)` consumed only by `(test d, d | cmp d, K); je/jne` (`0 <= K <= 2^31 - 1`) with `d` dead after.
// local
fn xa_be_x64_pp_sld_eq_dead_p(d: i64, xs0: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> bool {
    let xs = (if (pairp(xs0) && (head(head(xs0)) == 0)) { tail(xs0) } else { xs0 });
    if ((!pairp(xs)) || (!pairp(tail(xs)))) {
        None
    } else {
        let c1 = head(xs);
        let j1 = head(tail(xs));
        let rest = tail(tail(xs));
        let oc = head(c1);
        let oj = head(j1);
        if ((oj == 5) || (oj == 6)) {
            if ((nth(1, j1) == "e") || (nth(1, j1) == "ne")) {
                if (((oc == 28) && (nth(1, c1) == d) && (nth(2, c1) == d)) ||
                        ((oc == 10) &&
                            (nth(1, c1) == d) &&
                            numberp(nth(2, c1)) &&
                            (!(f64p(nth(2, c1)))) &&
                            (nth(2, c1) >= 0) &&
                            (nth(2, c1) <= 2147483647))) {
                    {
                        let lbl = nth(2, j1);
                        let tl = lt_m.get(nth(2, j1));
                        if (!tl.is_none()) {
                            if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(rest, lt_m, 16))) {
                                if al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16))) {
                                    if al_truthy(&(xa_be_x64_pp_sld_dead_nonptr_p(d, rest, lt_m, no_mv_ret_p, lv_ctx))) {
                                        xa_be_x64_pp_sld_dead_lbl_p(d, lbl, lt_m, no_mv_ret_p, lv_ctx, true)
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
    }
}

/// O(1) check: `(120 d ...)` immediately followed by `[(0 L)] (145 32 d2 d)` with `d` dead after -> safe to demote to `op 42`.
// local
fn xa_be_x64_pp_sld_sext_dead_p(d: i64, xs0: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> bool {
    let xs = (if (pairp(xs0) && (head(head(xs0)) == 0)) { tail(xs0) } else { xs0 });
    if pairp(xs) {
        {
            let nx = head(xs);
            if (head(nx) == 145) {
                if (nth(1, nx) == 32) {
                    if (nth(3, nx) == d) {
                        if (nth(2, nx) == d) {
                            true
                        } else {
                            xa_be_x64_pp_sld_dead_nonptr_p(d, tail(xs), lt_m, no_mv_ret_p, lv_ctx)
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
        }
    } else {
        None
    }
}

/// Extract length-prefixed bijective function tag `<len>_<name>` from entry label `(0 name)`.
/// Because the leading decimal length uniquely delimits `<name>`, distinct functions never share prefixes.
// local
fn xa_be_x64_pp_fn_tag(ir: Val) -> String {
    let s = (if (pairp(ir) && (head(head(ir)) == 0)) { (nth(1, head(ir))).to_string() } else { "fn" });
    concat(s.len().to_string(), "_", s)
}

/// Allocate a fresh local label `(cat pfx sid)` unused in `lt-m` and `ref-m`, returning `(cons lbl next-sid)`.
// local
fn xa_be_x64_pp_sld_fresh_lbl(pfx: String, sid: i64, lt_m: Val, ref_m: Val) -> Val {
    let cand = concat(pfx, sid.to_string());
    if (lt_m.contains_key(cand) || ref_m.contains_key(cand)) {
        xa_be_x64_pp_sld_fresh_lbl(pfx, al_wrap((sid + 1)), lt_m, ref_m)
    } else {
        cons(cand, al_wrap((sid + 1)))
    }
}

/// Rewrite pass for `xa-be-x64-pp-sink-ld32-cmp-ex`: sink pure indexed 32-bit loads past independent compares/branches
/// and apply exact-CFG `movsxd -> movl` demotion, prefixing any cold `(0 L_mid)` stubs with `fn-pfx`.
// local
fn xa_be_x64_pp_sld_rw(xs: Val, lt_m: Val, ref_m: Val, no_mv_ret_p: Val, lv_ctx: Val, stub_ok_p: bool, fn_pfx: String, sid: i64, chg: bool, acc: Val, stubs: Val) -> Val {
    if xs.is_none() {
        if (!al_truthy(&(chg))) {
            None
        } else {
            xa_rev_prepend(acc, reverse(stubs))
        }
    } else {
        let i0 = head(xs);
        let r1 = tail(xs);
        let op0 = head(i0);
        if (op0 == 6) {
            xa_be_x64_pp_sld_rw(r1, lt_m, ref_m, no_mv_ret_p, lv_ctx, stub_ok_p, fn_pfx, sid, chg, cons(vec![5, nth(1, i0), nth(2, i0)], acc), stubs)
        } else if (op0 == 8) {
            xa_be_x64_pp_sld_rw(r1, lt_m, ref_m, no_mv_ret_p, lv_ctx, stub_ok_p, fn_pfx, sid, chg, cons(vec![7, nth(1, i0)], acc), stubs)
        } else if (!((op0 == 42) || (op0 == 120))) {
            xa_be_x64_pp_sld_rw(r1, lt_m, ref_m, no_mv_ret_p, lv_ctx, stub_ok_p, fn_pfx, sid, chg, cons(i0, acc), stubs)
        } else {
            let d = nth(1, i0);
            let np_p = ((61448 & al_wrap((1 << (d & 63)))) == 0);
            let mid_l = if (pairp(r1) &&
                    (head(head(r1)) == 0) &&
                    al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(r1)))))) {
                nth(1, head(r1))
            } else {
                None
            };
            let rc = (if mid_l.is_none() { r1 } else { tail(r1) });
            if ((mid_l.is_none() || al_truthy(&(stub_ok_p))) &&
                (!(d == 4)) &&
                (!(d == 5)) &&
                pairp(rc) &&
                pairp(tail(rc)) &&
                al_truthy(&({
                    let i1 = head(rc);
                    let i2 = head(tail(rc));
                    let o1 = head(i1);
                    let o2 = head(i2);
                    if ((o2 == 5) || (o2 == 6)) {
                        if ((((o1 == 22) || (o1 == 28)) && (!(nth(1, i1) == d)) && (!(nth(2, i1) == d))) ||
                                ((o1 == 10) && (!(nth(1, i1) == d)))) {
                            xa_be_x64_pp_sld_dead_lbl_p(d, nth(2, i2), lt_m, no_mv_ret_p, lv_ctx, np_p)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }))) {
                let r2 = tail(tail(rc));
                let i1 = head(rc);
                let i2 = head(tail(rc));
                let j2 = (if (head(i2) == 6) { vec![5, nth(1, i2), nth(2, i2)] } else { i2 });
                let dem = if (op0 == 120) {
                    al_or(
                        xa_be_x64_pp_sld_eq_dead_p(d, r2, lt_m, no_mv_ret_p, lv_ctx),
                        || xa_be_x64_pp_sld_sext_dead_p(d, r2, lt_m, no_mv_ret_p, lv_ctx)
                    )
                } else {
                    None
                };
                let ld1 = (if al_truthy(&(dem)) { cons(42, tail(i0)) } else { i0 });
                if mid_l.is_none() {
                    xa_be_x64_pp_sld_rw(r2, lt_m, ref_m, no_mv_ret_p, lv_ctx, stub_ok_p, fn_pfx, sid, true, cons(ld1, cons(j2, cons(i1, acc))), stubs)
                } else {
                    let fr = xa_be_x64_pp_sld_fresh_lbl(fn_pfx, sid, lt_m, ref_m);
                    let pl = head(fr);
                    let sb = vec![vec![0, mid_l], i1, j2, vec![7, pl]];
                    xa_be_x64_pp_sld_rw(r2, lt_m, ref_m, no_mv_ret_p, lv_ctx, stub_ok_p, fn_pfx, tail(fr), true, cons(vec![0, pl], cons(ld1, cons(j2, cons(i1, acc)))), xa_rev_prepend(sb, stubs))
                }
            } else if ((op0 == 120) &&
                (!(d == 4)) &&
                (!(d == 5)) &&
                pairp(r1) &&
                (al_truthy(&(xa_be_x64_pp_sld_eq_dead_p(d, r1, lt_m, no_mv_ret_p, lv_ctx))) ||
                    al_truthy(&(xa_be_x64_pp_sld_sext_dead_p(d, r1, lt_m, no_mv_ret_p, lv_ctx))))) {
                xa_be_x64_pp_sld_rw(r1, lt_m, ref_m, no_mv_ret_p, lv_ctx, stub_ok_p, fn_pfx, sid, true, cons(cons(42, tail(i0)), acc), stubs)
            } else {
                xa_be_x64_pp_sld_rw(r1, lt_m, ref_m, no_mv_ret_p, lv_ctx, stub_ok_p, fn_pfx, sid, chg, cons(i0, acc), stubs)
            }
        }
    }
}

/// True when the last instruction of `xs` cannot fall through into appended cold stubs: `7`/`8`/`21`/`60`,
/// or a strictly 0-arg noreturn runtime trap `(9 tgt)` optionally followed by trailing `(75)` (`pause`).
// local
fn xa_be_x64_pp_sld_last_nft_p(xs: Val, ok: bool) -> bool {
    if xs.is_none() {
        ok
    } else {
        let ins = head(xs);
        let op = head(ins);
        let ok1 = (if ((op == 7) || (op == 8) || (op == 21) || (op == 60)) { true } else { (if (op == 9) { xa_be_x64_pp_sld_trap_call_p(nth(1, ins)) } else { (if (op == 75) { ok } else { None }) }) });
        xa_be_x64_pp_sld_last_nft_p(tail(xs), ok1)
    }
}

/// Public entry for R25-4: sink pure indexed 32-bit loads past independent branches + exact-CFG `movsxd -> movl` demotion.
pub fn xa_be_x64_pp_sink_ld32_cmp_ex(ir: Val, no_mv_ret_p: Val, lv_ctx: Val) -> Val {
    if (!al_truthy(&(xa_be_x64_pp_sld_has_cand_p(ir)))) {
        cons(ir, lv_ctx)
    } else {
        let lt_m = xa_be_x64_pp_dm120_lbl_map(ir, HashMap::new());
        let ref_m = xa_be_x64_collect_ref_lbls(ir, HashMap::new());
        let ctx = xa_be_x64_pp_sld_lv_ctx(ir, no_mv_ret_p, lv_ctx);
        let stub_ok_p = if al_truthy(&(xa_be_x64_pp_sld_last_nft_p(ir, None))) {
            (!(al_truthy(&(xa_be_x64_pp_csf_frame_split_p(tail(ir), None)))))
        } else {
            None
        };
        let fn_pfx = concat(".Lsld_", xa_be_x64_pp_fn_tag(ir), "_p_");
        let rw = xa_be_x64_pp_sld_rw(ir, lt_m, ref_m, no_mv_ret_p, ctx, stub_ok_p, fn_pfx, 0, None, None, None);
        cons((if rw.is_none() { ir } else { rw }), ctx)
    }
}

/// Store-free, label-free opcodes permitted in the straight-line loop prefix between `(0 H)` and the forwarded load.
// local
fn xa_be_x64_lc_no_store_p(op: i64) -> bool {
    match op {
        1 | 2 | 4 | 5 | 6 | 10 | 11 | 12 | 13 | 14 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 51 | 56 | 61 | 62 | 76 | 120 | 135 | 140 | 141 | 143 | 145 | 148 | 163 | 187 | 191 | 245 | 246 | 247 | 261 | 263 | 267 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Return `(cons read-write-mask def-mask)` for known x86-64 MIR instruction `ins`, or `nil` on unknown/complex ops.
// local
fn xa_be_x64_lc_rw_def(ins: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 5 | 6 | 7 | 8 | 51 | 75 | 191 | 267 => {
            cons(0, 0)
        }
        1 | 2 | 14 | 38 | 56 | 77 | 135 | 143 | 245 | 261 => {
            let d = al_wrap((1 << (nth(1, ins) & 63)));
            cons((d | al_wrap((1 << (nth(2, ins) & 63)))), d)
        }
        4 | 15 | 16 => {
            let d = al_wrap((1 << (nth(1, ins) & 63)));
            cons(d, d)
        }
        10 | 13 => {
            cons(al_wrap((1 << (nth(1, ins) & 63))), 0)
        }
        11 | 12 | 31 | 32 | 33 | 34 | 35 | 36 | 61 | 62 | 141 | 266 => {
            let d = al_wrap((1 << (nth(1, ins) & 63)));
            cons(d, d)
        }
        22 | 28 | 263 => {
            cons((al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))), 0)
        }
        23 | 24 | 25 | 26 | 27 | 37 | 163 => {
            let d = al_wrap((1 << (nth(1, ins) & 63)));
            cons((d | al_wrap((1 << (nth(2, ins) & 63)))), d)
        }
        40 | 42 | 44 | 120 | 148 | 187 | 246 | 247 => {
            let d = al_wrap((1 << (nth(1, ins) & 63)));
            cons((d | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))), d)
        }
        41 | 43 | 45 | 188 | 248 => {
            cons(
                (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))),
                0
            )
        }
        3 | 39 | 136 | 144 => {
            cons((al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))), 0)
        }
        52 => {
            cons(5, 4)
        }
        63 | 64 | 65 | 66 | 238 => {
            cons((5 | al_wrap((1 << (nth(1, ins) & 63)))), 5)
        }
        19 => {
            let d = al_wrap((1 << (nth(1, ins) & 63)));
            cons((d | 16), (d | 16))
        }
        21 => {
            cons(0, 0)
        }
        76 | 145 => {
            let d = al_wrap((1 << (nth(2, ins) & 63)));
            cons((d | al_wrap((1 << (nth(3, ins) & 63)))), d)
        }
        140 => {
            let d = al_wrap((1 << (nth(2, ins) & 63)));
            cons(d, d)
        }
        _ => {
            None
        }
    }
}

/// Peel optional single leading local label `(0 L)` from `xs` -> `(cons opt-lbl rest)`.
// local
fn xa_be_x64_lc_peel_lbl(xs: Val) -> Val {
    if (pairp(xs) &&
        (head(head(xs)) == 0) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(xs)))))) {
        cons(nth(1, head(xs)), tail(xs))
    } else {
        cons(None, xs)
    }
}

/// Match `(22 ri lim) (5|6 "ae" Lt) [(0 L1)] [(34 ri K)] (42|120 rv A ri [disp])` -> `(list lop rv A ri lim shk disp Lt L1 rest)` or nil.
// local
fn xa_be_x64_lc_match_ld(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none() || tail(tail(xs)).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let p2 = xa_be_x64_lc_peel_lbl(tail(tail(xs)));
        let l1 = head(p2);
        let r2 = tail(p2);
        let ok_c = (
            pairp(r2) &&
            ((head(i0) == 22) && (((head(i1) == 5) || (head(i1) == 6)) && (nth(1, i1) == "ae")))
        );
        if (!al_truthy(&(ok_c))) {
            None
        } else {
            let ri = nth(1, i0);
            let lim = nth(2, i0);
            let lt = nth(2, i1);
            let i2 = head(r2);
            let has_s = (
                (head(i2) == 34) &&
                (
                    (nth(1, i2) == ri) &&
                    (numberp(nth(2, i2)) && ((nth(2, i2) >= 1) && ((nth(2, i2) <= 4) && pairp(tail(r2)))))
                )
            );
            let shk = (if al_truthy(&(has_s)) { nth(2, i2) } else { 0 });
            let ld = (if al_truthy(&(has_s)) { head(tail(r2)) } else { i2 });
            let rest = (if al_truthy(&(has_s)) { tail(tail(r2)) } else { tail(r2) });
            let lop = head(ld);
            if (((lop == 42) || (lop == 120)) &&
                (nth(3, ld) == ri) &&
                al_truthy(&({
                    let rv = nth(1, ld);
                    let a = nth(2, ld);
                    (
                        (!(rv == 4)) &&
                        (
                            (!(rv == 5)) &&
                            (
                                (!(ri == 4)) &&
                                (
                                    (!(ri == 5)) &&
                                    (
                                        (!(a == 4)) &&
                                        (
                                            (!(a == 5)) &&
                                            (
                                                (!(lim == 4)) &&
                                                (
                                                    (!(lim == 5)) &&
                                                    ((!(rv == ri)) && ((!(rv == a)) && ((!(rv == lim)) && ((!(ri == a)) && (!(ri == lim))))))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                }))) {
                vec![lop, nth(1, ld), nth(2, ld), ri, lim, shk, xa_idx_disp(ld), lt, l1, rest]
            } else {
                None
            }
        }
    }
}

/// Match `[(0 Lgot)] (22 rw lim) (5|6 "ae" Lt2) [(0 L2)] [(34 rw K)] (43 A rw rv [disp]) (11 iv 1) (22 iv end) (5|6 cc H)`.
/// When `(0 L2)` is present and referenced in `ref-m`, requires `after-be` to start with a local `(7|8 ex-l)` so the
/// cold `(0 L2)` stub can invalidate `k1`, store `rv` without poisoning the cache, and execute the loop back-edge safely.
// local
fn xa_be_x64_lc_match_st(xs0: Val, a: Val, lim: Val, rv: Val, shk: i64, disp: i64, hdr: Val, ref_m: Val) -> Val {
    let p0 = xa_be_x64_lc_peel_lbl(xs0);
    let lgot = head(p0);
    let xs = tail(p0);
    if (xs.is_none() || tail(xs).is_none() || tail(tail(xs)).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let p2 = xa_be_x64_lc_peel_lbl(tail(tail(xs)));
        let l20 = head(p2);
        let r2 = tail(p2);
        let l2 = (if ((!l20.is_none()) && ref_m.contains_key(l20)) { l20 } else { None });
        if (!(pairp(r2) &&
            (head(i0) == 22) &&
            (nth(2, i0) == lim) &&
            ((head(i1) == 5) || (head(i1) == 6)) &&
            (nth(1, i1) == "ae"))) {
            None
        } else {
            let rw = nth(1, i0);
            let lt2 = nth(2, i1);
            let has_s = (shk > 0);
            let sh_ok = ((!al_truthy(&(has_s))) || (pairp(r2) && (pairp(tail(r2)) && (head(r2) == vec![34, rw, shk]))));
            let st = if (al_truthy(&(sh_ok)) && pairp(r2)) {
                (if al_truthy(&(has_s)) { head(tail(r2)) } else { head(r2) })
            } else {
                None
            };
            let r3 = if (al_truthy(&(sh_ok)) && pairp(r2)) {
                (if al_truthy(&(has_s)) { tail(tail(r2)) } else { tail(r2) })
            } else {
                None
            };
            if (!(al_truthy(&(sh_ok)) &&
                pairp(st) &&
                (head(st) == 43) &&
                (nth(1, st) == a) &&
                (nth(2, st) == rw) &&
                (nth(3, st) == rv) &&
                (xa_idx_disp(st) == disp) &&
                (!(rw == 4)) &&
                (!(rw == 5)) &&
                (!(rw == a)) &&
                (!(rw == lim)) &&
                (!(rw == rv)) &&
                pairp(r3) &&
                pairp(tail(r3)) &&
                pairp(tail(tail(r3))))) {
                None
            } else {
                let b0 = head(r3);
                let b1 = head(tail(r3));
                let b2 = nth(2, r3);
                let r4 = tail(tail(tail(r3)));
                let ex_ok = if l2.is_none() {
                    true
                } else {
                    if pairp(r4) {
                        if ((head(head(r4)) == 7) || (head(head(r4)) == 8)) {
                            xa_be_x64_peep_local_lbl_p(nth(1, head(r4)))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                };
                if (al_truthy(&(ex_ok)) &&
                    (head(b0) == 11) &&
                    (head(b1) == 22) &&
                    ((head(b2) == 5) || (head(b2) == 6)) &&
                    (nth(2, b2) == hdr) &&
                    (!(nth(1, b0) == a)) &&
                    (!(nth(1, b0) == lim))) {
                    vec![rw, lt2, vec![b0, b1, b2], r4, lgot, l2]
                } else {
                    None
                }
            }
        }
    }
}

/// Walk straight-line store-free prefix from `(0 hdr)` looking for `match-ld` + `match-st`.
/// Interior labels `(0 L)` are admitted strictly when `L` is local and unreferenced in `ref-m` (fallthrough-only).
// local
fn xa_be_x64_lc_scan_path(xs: Val, hdr: Val, fuel: i64, ref_m: Val, rev_pfx: Val, prw: i64, pfx_exits: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let lm = xa_be_x64_lc_match_ld(xs);
        let sm = if lm.is_none() {
            None
        } else {
            xa_be_x64_lc_match_st(nth(9, lm), nth(2, lm), nth(4, lm), nth(1, lm), nth(5, lm), nth(6, lm), hdr, ref_m)
        };
        if (!sm.is_none()) {
            let rw1 = (prw | (al_wrap((1 << (nth(1, lm) & 63))) | (al_wrap((1 << (nth(2, lm) & 63))) | (al_wrap((1 << (nth(3, lm) & 63))) | (al_wrap((1 << (nth(4, lm) & 63))) | al_wrap((1 << (nth(0, sm) & 63))))))));
            let b0 = nth(0, nth(2, sm));
            let b1 = nth(1, nth(2, sm));
            let rw2 = (rw1 | (al_wrap((1 << (nth(1, b0) & 63))) | (al_wrap((1 << (nth(1, b1) & 63))) | al_wrap((1 << (nth(2, b1) & 63))))));
            vec![rev_pfx, lm, sm, rw2, cons(nth(7, lm), cons(nth(1, sm), pfx_exits)), pfx_exits]
        } else {
            let ins = head(xs);
            let op = head(ins);
            let rwd = xa_be_x64_lc_rw_def(ins);
            if (op == 0) {
                if (al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) && (!(ref_m.contains_key(nth(1, ins))))) {
                    xa_be_x64_lc_scan_path(tail(xs), hdr, al_wrap((fuel - 1)), ref_m, cons(ins, rev_pfx), prw, pfx_exits)
                } else {
                    None
                }
            } else if ((!al_truthy(&(xa_be_x64_lc_no_store_p(op)))) || rwd.is_none()) {
                None
            } else {
                let ex1 = (if ((op == 5) || (op == 6)) { cons(nth(2, ins), pfx_exits) } else { pfx_exits });
                xa_be_x64_lc_scan_path(tail(xs), hdr, al_wrap((fuel - 1)), ref_m, cons(ins, rev_pfx), (prw | head(rwd)), ex1)
            }
        }
    }
}

/// True when straight-line block starting at `xs` ends in `(21)` (`ret`) with no branches/calls (an exit epilogue).
// local
fn xa_be_x64_lc_epilogue_p(xs: Val, k: i64) -> bool {
    if (xs.is_none() || (k <= 0)) {
        None
    } else {
        let op = head(head(xs));
        if (op == 21) {
            true
        } else if ((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 59) || (op == 60)) {
            None
        } else {
            xa_be_x64_lc_epilogue_p(tail(xs), al_wrap((k - 1)))
        }
    }
}

/// True when `xs` starts with a strictly 0-arg noreturn runtime trap call, which can never reach `hdr`.
// local
fn xa_be_x64_lc_trap_blk_p(xs: Val) -> bool {
    if pairp(xs) {
        (if (head(head(xs)) == 9) { xa_be_x64_pp_sld_trap_call_p(nth(1, head(xs))) } else { None })
    } else {
        None
    }
}

/// Scan one straight-line block starting at `xs` until terminator (`7`/`8`/`21`/fallthrough `(0 L)`), pushing every
/// reachable local target (including fallthrough `(0 L)`) onto `wl`. Returns `'bad` on any call/indirect-jmp or write to `a`/`lim`.
// local
fn xa_be_x64_lc_scan_blk(xs: Val, a: i64, lim: i64, wl: Val) -> Val {
    if xs.is_none() {
        wl
    } else if al_truthy(&(xa_be_x64_lc_trap_blk_p(xs))) {
        wl
    } else if al_truthy(&(xa_be_x64_lc_epilogue_p(xs, 24))) {
        wl
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rwd = xa_be_x64_lc_rw_def(ins);
        if (op == 0) {
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) {
                cons(nth(1, ins), wl)
            } else {
                sym("bad")
            }
        } else if ((op == 9) ||
            (op == 59) ||
            (op == 60) ||
            (op == 15) ||
            (op == 16) ||
            (op == 17) ||
            (op == 47) ||
            (op == 180) ||
            rwd.is_none()) {
            sym("bad")
        } else if (!((tail(rwd) & (al_wrap((1 << (a & 63))) | al_wrap((1 << (lim & 63))))) == 0)) {
            sym("bad")
        } else if ((op == 7) || (op == 8)) {
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))) {
                cons(nth(1, ins), wl)
            } else {
                sym("bad")
            }
        } else if ((op == 5) || (op == 6)) {
            if al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) {
                xa_be_x64_lc_scan_blk(tail(xs), a, lim, cons(nth(2, ins), wl))
            } else {
                sym("bad")
            }
        } else {
            xa_be_x64_lc_scan_blk(tail(xs), a, lim, wl)
        }
    }
}

/// BFS over all blocks reachable from `hdr` (excluding `ret` epilogues and 0-arg noreturn traps):
/// verifies zero calls/indirect jumps and neither `a` nor `lim` is ever written on any path reachable from `hdr`.
// local
fn xa_be_x64_lc_reach_ok_p(wl: Val, seen: Val, a: i64, lim: i64, lt_m: Val, fuel: i64) -> bool {
    if wl.is_none() {
        true
    } else if (fuel <= 0) {
        None
    } else if seen.contains_key(head(wl)) {
        xa_be_x64_lc_reach_ok_p(tail(wl), seen, a, lim, lt_m, fuel)
    } else {
        let lbl = head(wl);
        let tl = lt_m.get(lbl);
        if tl.is_none() {
            None
        } else {
            let wl1 = xa_be_x64_lc_scan_blk(tl, a, lim, tail(wl));
            if al_eq(wl1, sym("bad")) {
                None
            } else {
                xa_be_x64_lc_reach_ok_p(wl1, map_put(seen, lbl, true), a, lim, lt_m, al_wrap((fuel - 1)))
            }
        }
    }
}

/// True when register `r` is dead at every exit label in `exits`.
// local
fn xa_be_x64_lc_dead_exits_p(r: i64, exits: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> bool {
    if exits.is_none() {
        true
    } else {
        let tl = lt_m.get(head(exits));
        if (!tl.is_none()) {
            if al_truthy(&(xa_be_x64_pp_sld_dead_p(r, tl, lt_m, no_mv_ret_p, lv_ctx))) {
                xa_be_x64_lc_dead_exits_p(r, tail(exits), lt_m, no_mv_ret_p, lv_ctx)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Pick the first register in `cands` not in `forb`, dead at `hdr-tail`, `after-be`, and every exit in `exits`.
// local
fn xa_be_x64_lc_pick_reg(cands: Val, forb: i64, hdr_tail: Val, after_be: Val, exits: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> i64 {
    if cands.is_none() {
        -1
    } else {
        let r = head(cands);
        if (((forb & al_wrap((1 << (r & 63)))) == 0) &&
            (!(r == nth(3, lv_ctx))) &&
            al_truthy(&(xa_be_x64_pp_sld_dead_p(r, hdr_tail, lt_m, no_mv_ret_p, lv_ctx))) &&
            al_truthy(&(xa_be_x64_pp_sld_dead_p(r, after_be, lt_m, no_mv_ret_p, lv_ctx))) &&
            al_truthy(&(xa_be_x64_lc_dead_exits_p(r, exits, lt_m, no_mv_ret_p, lv_ctx)))) {
            r
        } else {
            xa_be_x64_lc_pick_reg(tail(cands), forb, hdr_tail, after_be, exits, lt_m, no_mv_ret_p, lv_ctx)
        }
    }
}

/// Collect callee-saved GPRs (`rbx`, `r12..r15`) saved in the function prologue before the first branch/call.
// local
fn xa_be_x64_lc_pro_saved(xs: Val, k: i64, acc: Val) -> Val {
    if (xs.is_none() || (k <= 0)) {
        acc
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 3) &&
            (nth(1, ins) == 5) &&
            al_truthy(&({
                let r = nth(3, ins);
                ((r == 3) || ((r >= 12) && (r <= 15)))
            }))) {
            xa_be_x64_lc_pro_saved(tail(xs), al_wrap((k - 1)), cons(nth(3, ins), acc))
        } else if ((op == 5) && (nth(2, ins) == "rt_sb_stack_err")) {
            xa_be_x64_lc_pro_saved(tail(xs), al_wrap((k - 1)), acc)
        } else if ((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 21)) {
            acc
        } else {
            xa_be_x64_lc_pro_saved(tail(xs), al_wrap((k - 1)), acc)
        }
    }
}

/// True when `ri` is provably a 32-bit sign/zero-extended value (`op 42`/`120`/`135`/`261`/`145 32`) in `rev-pfx`,
/// guaranteeing `ri` can never equal the 64-bit sentinel `2^62 = 4611686018427387904`.
// local
fn xa_be_x64_lc_ri32_p(ri: i64, rev_pfx: Val) -> bool {
    if rev_pfx.is_none() {
        None
    } else {
        let ins = head(rev_pfx);
        let op = head(ins);
        let rwd = xa_be_x64_lc_rw_def(ins);
        if rwd.is_none() {
            None
        } else if ((tail(rwd) & al_wrap((1 << (ri & 63)))) == 0) {
            xa_be_x64_lc_ri32_p(ri, tail(rev_pfx))
        } else if ((op == 42) || (op == 120) || (op == 135) || (op == 261)) {
            true
        } else if ((op == 145) && (nth(1, ins) == 32)) {
            true
        } else {
            None
        }
    }
}

/// Find the first back-edge loop header matching `lc-scan-path` with loop-invariant `a`/`lim`, proven 32-bit `ri`,
/// and two dead cache registers `(k1, k2)`.
// local
fn xa_be_x64_lc_find(xs: Val, bm: Val, cands: Val, lt_m: Val, ref_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if (!((head(ins) == 0) && bm.contains_key(nth(1, ins)))) {
            xa_be_x64_lc_find(r1, bm, cands, lt_m, ref_m, no_mv_ret_p, lv_ctx)
        } else {
            let hdr = nth(1, ins);
            let hit = xa_be_x64_lc_scan_path(r1, hdr, 24, ref_m, None, 0, None);
            if hit.is_none() {
                xa_be_x64_lc_find(r1, bm, cands, lt_m, ref_m, no_mv_ret_p, lv_ctx)
            } else {
                let rev_pfx = nth(0, hit);
                let lm = nth(1, hit);
                let sm = nth(2, hit);
                let rwm = nth(3, hit);
                let exits = nth(4, hit);
                let pfx_exits = nth(5, hit);
                let a = nth(2, lm);
                let ri = nth(3, lm);
                let lim = nth(4, lm);
                let after_ld = nth(9, lm);
                let after_be = nth(3, sm);
                let ok_ri = if al_truthy(&(xa_be_x64_lc_ri32_p(ri, rev_pfx))) {
                    xa_be_x64_pp_sld_dead_p(ri, after_ld, lt_m, no_mv_ret_p, lv_ctx)
                } else {
                    None
                };
                let ok_inv = if al_truthy(&(ok_ri)) {
                    xa_be_x64_lc_reach_ok_p(vec![hdr], HashMap::new(), a, lim, lt_m, 512)
                } else {
                    None
                };
                let k1 = if al_truthy(&(ok_inv)) {
                    xa_be_x64_lc_pick_reg(cands, rwm, r1, after_be, exits, lt_m, no_mv_ret_p, lv_ctx)
                } else {
                    -1
                };
                let k2 = if (k1 >= 0) {
                    xa_be_x64_lc_pick_reg(cands, (rwm | al_wrap((1 << (k1 & 63)))), r1, after_be, exits, lt_m, no_mv_ret_p, lv_ctx)
                } else {
                    -1
                };
                if (k2 >= 0) {
                    vec![hdr, k1, k2, lm, sm, reverse(rev_pfx), r1, pfx_exits]
                } else {
                    xa_be_x64_lc_find(r1, bm, cands, lt_m, ref_m, no_mv_ret_p, lv_ctx)
                }
            }
        }
    }
}

/// True when `pfx` tail neither reads nor writes any register in `mask` (`iv`/`lim2`), and every branch target has dead RFLAGS.
// local
fn xa_be_x64_lc_u2_pfx_ok_p(xs: Val, mask: i64, lt_m: Val) -> bool {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rwd = xa_be_x64_lc_rw_def(ins);
        if (!rwd.is_none()) {
            if ((head(rwd) & mask) == 0) {
                if al_truthy(&(if (!((op == 5) || (op == 6))) {
                        true
                    } else {
                        {
                            let tl = lt_m.get(nth(2, ins));
                            (if (!tl.is_none()) { xa_be_x64_pp_r2_flags_dead_lt_p(tl, lt_m, 16) } else { None })
                        }
                    })) {
                    xa_be_x64_lc_u2_pfx_ok_p(tail(xs), mask, lt_m)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Rewrite `pfx` for unrolled lane `step` (`0..k-1`): strip unreferenced fallthrough labels `(0 L)` so zero duplicate
/// labels are emitted across lanes, bump first load's disp by `4 * step`, and redirect every `(5|6 cc L)` to a cold bridge.
// local
fn xa_be_x64_lc_u2_rw_pfx(xs: Val, first: bool, iv: i64, lim2: i64, step: i64, r_adj: i64, tag: Val, bi: i64, acc: Val, stubs: Val) -> Val {
    if xs.is_none() {
        vec![reverse(acc), stubs]
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 0) {
            xa_be_x64_lc_u2_rw_pfx(tail(xs), first, iv, lim2, step, r_adj, tag, bi, acc, stubs)
        } else if (al_truthy(&(first)) && (step > 0)) {
            let d1 = al_wrap((xa_idx_disp(ins) + al_wrap((4 * step))));
            let i1 = vec![op, nth(1, ins), nth(2, ins), nth(3, ins), d1];
            xa_be_x64_lc_u2_rw_pfx(tail(xs), None, iv, lim2, step, r_adj, tag, bi, cons(i1, acc), stubs)
        } else if ((op == 5) || (op == 6)) {
            let bl = concat(tag, bi.to_string());
            let br = if (step > 0) {
                vec![vec![0, bl], vec![11, lim2, r_adj], vec![11, iv, step], vec![7, nth(2, ins)]]
            } else {
                vec![vec![0, bl], vec![11, lim2, r_adj], vec![7, nth(2, ins)]]
            };
            xa_be_x64_lc_u2_rw_pfx(tail(xs), None, iv, lim2, step, r_adj, tag, al_wrap((bi + 1)), cons(vec![5, nth(1, ins), bl], acc), xa_rev_prepend(br, stubs))
        } else {
            xa_be_x64_lc_u2_rw_pfx(tail(xs), None, iv, lim2, step, r_adj, tag, bi, cons(ins, acc), stubs)
        }
    }
}

/// Build lanes `step .. n-1` of the `n`-way unrolled zero-copy fast loop using module-unique prefix `lp`.
// local
fn xa_be_x64_lc_u4_lanes(step: i64, n: i64, pfx: Val, iv: i64, lim2: i64, k1: i64, k2: i64, lm: Val, sm: Val, ld_ins: Val, st_ins: Val, sh_ri: Val, sh_rw: Val, lp: String, bacc: Val, stubs: Val) -> Val {
    if (step >= n) {
        vec![bacc, stubs]
    } else {
        let r_adj = al_wrap((n - 1));
        let ss = step.to_string();
        let rv = nth(1, lm);
        let ri = nth(3, lm);
        let lim = nth(4, lm);
        let lt1 = nth(7, lm);
        let rw = nth(0, sm);
        let lt2 = nth(1, sm);
        let ml = concat(lp, "um", ss);
        let gl = concat(lp, "ug", ss);
        let mtl = concat(lp, "umt", ss);
        let tl = concat(lp, "ut", ss);
        let rp = xa_be_x64_lc_u2_rw_pfx(pfx, true, iv, lim2, step, r_adj, concat(lp, "ub", ss, "_"), 0, None, stubs);
        let r_iv = (if (step > 0) { vec![vec![11, iv, step]] } else { None });
        let ms = xa_append_fast(
            vec![vec![0, ml], vec![22, ri, lim], vec![5, "ae", mtl]],
            xa_append_fast(
                sh_ri,
                xa_append_fast(
                    vec![ld_ins, vec![7, gl], vec![0, mtl], vec![11, lim2, r_adj]],
                    xa_append_fast(
                        r_iv,
                        xa_append_fast(
                            vec![vec![7, lt1], vec![0, tl], vec![56, rv, k2], vec![11, lim2, r_adj]],
                            xa_append_fast(r_iv, vec![vec![7, lt2]])
                        )
                    )
                )
            )
        );
        let bdy = xa_append_fast(
            nth(0, rp),
            xa_append_fast(
                vec![
                    vec![22, ri, k1],
                    vec![5, "ne", ml],
                    vec![0, gl],
                    vec![22, rw, lim],
                    vec![5, "ae", tl],
                    vec![1, k1, rw]
                ],
                xa_append_fast(sh_rw, vec![st_ins])
            )
        );
        xa_be_x64_lc_u4_lanes(al_wrap((step + 1)), n, pfx, iv, lim2, k1, k2, lm, sm, ld_ins, st_ins, sh_ri, sh_rw, lp, xa_rev_prepend(bdy, bacc), xa_rev_prepend(ms, nth(1, rp)))
    }
}

/// Build 4x unrolled zero-copy fast loop `<lp>u2` (entered from scalar `hot-seq` after `(11 iv 1) (22 iv lim2) (5 "l" <lp>u2_ent)`
/// so `k1`/`k2` are already warm; checks `(11 lim2 -3) (5 "o" <lp>u2_fin)` for zero signed underflow on all 2^64 `lim2`).
// local
fn xa_be_x64_lc_u2_build(pfx: Val, hdr: Val, k1: i64, k2: i64, lm: Val, sm: Val, lp: String, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val, stubs: Val) -> Val {
    let lop = nth(0, lm);
    let rv = nth(1, lm);
    let a = nth(2, lm);
    let ri = nth(3, lm);
    let lim = nth(4, lm);
    let shk = nth(5, lm);
    let disp = nth(6, lm);
    let lt1 = nth(7, lm);
    let rw = nth(0, sm);
    let lt2 = nth(1, sm);
    let bt0 = nth(2, sm);
    let after_be = nth(3, sm);
    let lgot0 = nth(4, sm);
    let b0 = nth(0, bt0);
    let b1 = nth(1, bt0);
    let b2 = nth(2, bt0);
    let iv = nth(1, b0);
    let lim2 = nth(2, b1);
    let ex_l = if (pairp(after_be) && ((head(head(after_be)) == 7) || (head(head(after_be)) == 8))) {
        nth(1, head(after_be))
    } else {
        None
    };
    let p0 = (if pairp(pfx) { head(pfx) } else { None });
    let p0_op = (if p0.is_none() { -1 } else { head(p0) });
    let p0_d = (if ((p0_op == 42) || (p0_op == 120)) { xa_idx_disp(p0) } else { 2147483647 });
    let forb = (al_wrap((1 << (a & 63))) | (al_wrap((1 << (lim & 63))) | (al_wrap((1 << (ri & 63))) | (al_wrap((1 << (rw & 63))) | (al_wrap((1 << (rv & 63))) | (al_wrap((1 << (k1 & 63))) | al_wrap((1 << (k2 & 63)))))))));
    let m_il = (al_wrap((1 << (iv & 63))) | al_wrap((1 << (lim2 & 63))));
    if (!((lop == 42) &&
        lgot0.is_none() &&
        (!ex_l.is_none()) &&
        al_truthy(&(xa_be_x64_peep_local_lbl_p(ex_l))) &&
        (nth(2, b0) == 1) &&
        (nth(1, b1) == iv) &&
        (!(iv == lim2)) &&
        (nth(1, b2) == "l") &&
        (!(iv == 4)) &&
        (!(iv == 5)) &&
        (!(lim2 == 4)) &&
        (!(lim2 == 5)) &&
        ((forb & m_il) == 0) &&
        al_truthy(&(xa_be_x64_pp_sld_dead_p(rv, after_be, lt_m, no_mv_ret_p, lv_ctx))) &&
        ((p0_op == 42) || (p0_op == 120)) &&
        (nth(3, p0) == iv) &&
        (!(nth(1, p0) == iv)) &&
        (!(nth(2, p0) == iv)) &&
        (!(nth(1, p0) == lim2)) &&
        (!(nth(2, p0) == lim2)) &&
        numberp(p0_d) &&
        (p0_d <= 2147483635) &&
        al_truthy(&(xa_be_x64_lc_u2_pfx_ok_p(tail(pfx), m_il, lt_m))) &&
        al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(lt_m.get(lt1), lt_m, 16))) &&
        al_truthy(&(xa_be_x64_pp_r2_flags_dead_lt_p(lt_m.get(lt2), lt_m, 16))))) {
        None
    } else {
        let ld_ins = (if (disp == 0) { vec![42, k2, a, ri] } else { vec![42, k2, a, ri, disp] });
        let st_ins = (if (disp == 0) { vec![43, a, rw, k2] } else { vec![43, a, rw, k2, disp] });
        let sh_ri = (if (shk > 0) { vec![vec![34, ri, shk]] } else { None });
        let sh_rw = (if (shk > 0) { vec![vec![34, rw, shk]] } else { None });
        let u2_ent = concat(lp, "u2_ent");
        let u2_lbl = concat(lp, "u2");
        let u2_fin = concat(lp, "u2_fin");
        let ls = xa_be_x64_lc_u4_lanes(0, 4, pfx, iv, lim2, k1, k2, lm, sm, ld_ins, st_ins, sh_ri, sh_rw, lp, None, stubs);
        let pre = vec![
            vec![0, u2_ent],
            vec![11, lim2, -3],
            vec![5, "o", u2_fin],
            vec![22, iv, lim2],
            vec![5, "ge", u2_fin],
            vec![267],
            vec![0, u2_lbl]
        ];
        let post = vec![
            vec![11, iv, 4],
            vec![22, iv, lim2],
            vec![5, "l", u2_lbl],
            vec![0, u2_fin],
            vec![11, lim2, 3],
            vec![22, iv, lim2],
            vec![5, "ge", ex_l],
            vec![7, hdr]
        ];
        let seq = xa_append_fast(pre, xa_append_fast(reverse(nth(0, ls)), post));
        xa_rev_prepend(seq, nth(1, ls))
    }
}

/// Collect `pfx` side-exit targets occurring BEFORE `pfx` unconditionally writes `rv` (any exit after `pfx`
/// overwrites `rv` observes `pfx`'s fresh value, never the previous iteration's loaded `A[ri]`).
// local
fn xa_be_x64_lc_zc_pfx_exits(xs: Val, rv: i64, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rwd = xa_be_x64_lc_rw_def(ins);
        if ((op == 5) || (op == 6)) {
            xa_be_x64_lc_zc_pfx_exits(tail(xs), rv, cons(nth(2, ins), acc))
        } else if ((!rwd.is_none()) && (!((tail(rwd) & al_wrap((1 << (rv & 63)))) == 0))) {
            acc
        } else {
            xa_be_x64_lc_zc_pfx_exits(tail(xs), rv, acc)
        }
    }
}

/// True when zero-copy `k2` mode is sound: `rv` is dead at `hdr-tail`, `after-be`, `lt1`, and every `pfx` side-exit
/// reached before `pfx` overwrites `rv`, and `rv` is neither the loop counter `iv` nor the loop bound `lim2`.
// local
fn xa_be_x64_lc_zc_ok_p(rv: i64, pfx: Val, hdr_tail: Val, after_be: Val, lt1: Val, bt0: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val) -> bool {
    let b0 = nth(0, bt0);
    let b1 = nth(1, bt0);
    let ex = cons(lt1, xa_be_x64_lc_zc_pfx_exits(pfx, rv, None));
    if (!(rv == nth(1, b0))) {
        if (!(rv == nth(1, b1))) {
            if (!(rv == nth(2, b1))) {
                if al_truthy(&(xa_be_x64_pp_sld_dead_p(rv, hdr_tail, lt_m, no_mv_ret_p, lv_ctx))) {
                    if al_truthy(&(xa_be_x64_pp_sld_dead_p(rv, after_be, lt_m, no_mv_ret_p, lv_ctx))) {
                        xa_be_x64_lc_dead_exits_p(rv, ex, lt_m, no_mv_ret_p, lv_ctx)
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
    }
}

/// Emit rewritten scalar forwarding body (and optional 4x unrolled fast loop) for `xa-be-x64-pp-lc-stlf`.
/// Any referenced `(0 L2)` is routed to a cold stub that resets `k1 = sentinel` and stores `rv` directly (never poisoning `k1`/`k2`).
// local
fn xa_be_x64_lc_rw_body(xs: Val, hdr: Val, k1: i64, k2: i64, lm: Val, sm: Val, pfx: Val, hdr_tail: Val, pfx_exits: Val, lp: String, miss_l: Val, got_l: Val, st_l: Val, t2_l: Val, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val, acc: Val, stubs: Val) -> Val {
    let lop = nth(0, lm);
    let rv = nth(1, lm);
    let a = nth(2, lm);
    let ri = nth(3, lm);
    let lim = nth(4, lm);
    let shk = nth(5, lm);
    let disp = nth(6, lm);
    let lt1 = nth(7, lm);
    let l1 = nth(8, lm);
    let rw = nth(0, sm);
    let lt2 = nth(1, sm);
    let bt0 = nth(2, sm);
    let after_be = nth(3, sm);
    let lgot0 = nth(4, sm);
    let l2 = nth(5, sm);
    let gl = (if lgot0.is_none() { got_l } else { lgot0 });
    let b20 = nth(2, bt0);
    let zc_p = if (lop == 42) {
        if lgot0.is_none() {
            xa_be_x64_lc_zc_ok_p(rv, pfx, hdr_tail, after_be, lt1, bt0, lt_m, no_mv_ret_p, lv_ctx)
        } else {
            None
        }
    } else {
        None
    };
    let u2_st = if al_truthy(&(zc_p)) {
        xa_be_x64_lc_u2_build(pfx, hdr, k1, k2, lm, sm, lp, lt_m, no_mv_ret_p, lv_ctx, stubs)
    } else {
        None
    };
    let be_tgt = (if u2_st.is_none() { nth(2, b20) } else { concat(lp, "u2_ent") });
    let bt = vec![nth(0, bt0), nth(1, bt0), vec![5, nth(1, b20), be_tgt]];
    let ld_dst = (if al_truthy(&(zc_p)) { k2 } else { rv });
    let st_src = (if al_truthy(&(zc_p)) { k2 } else { rv });
    let ld_ins = (if (disp == 0) { vec![lop, ld_dst, a, ri] } else { vec![lop, ld_dst, a, ri, disp] });
    let st_ins = (if (disp == 0) { vec![43, a, rw, st_src] } else { vec![43, a, rw, st_src, disp] });
    let st_rv = (if (disp == 0) { vec![43, a, rw, rv] } else { vec![43, a, rw, rv, disp] });
    let hit_mv = (if (lop == 42) { vec![56, rv, k2] } else { vec![145, 32, rv, k2] });
    let miss_blk = xa_append_fast(
        vec![vec![0, miss_l], vec![22, ri, lim], vec![5, "ae", lt1]],
        xa_append_fast(
            (if l1.is_none() { None } else { vec![vec![0, l1]] }),
            xa_append_fast((if (shk > 0) { vec![vec![34, ri, shk]] } else { None }), vec![ld_ins, vec![7, gl]])
        )
    );
    let l2_stub = if l2.is_none() {
        None
    } else {
        {
            let ex_l = nth(1, head(after_be));
            xa_append_fast(
                vec![vec![0, l2], vec![4, k1, 4611686018427387904]],
                xa_append_fast(
                    (if (shk > 0) { vec![vec![34, rw, shk]] } else { None }),
                    vec![st_rv, nth(0, bt0), nth(1, bt0), vec![5, nth(1, b20), hdr], vec![7, ex_l]]
                )
            )
        }
    };
    let zc_stubs = xa_append_fast(
        (if (!al_truthy(&(zc_p))) { None } else { vec![vec![0, t2_l], vec![56, rv, k2], vec![7, lt2]] }),
        l2_stub
    );
    let stubs1 = (if u2_st.is_none() { stubs } else { u2_st });
    let hot_seq = if al_truthy(&(zc_p)) {
        xa_append_fast(
            vec![
                vec![22, ri, k1],
                vec![5, "ne", miss_l],
                vec![0, gl],
                vec![22, rw, lim],
                vec![5, "ae", t2_l],
                vec![0, st_l],
                vec![1, k1, rw]
            ],
            xa_append_fast((if (shk > 0) { vec![vec![34, rw, shk]] } else { None }), cons(st_ins, bt))
        )
    } else {
        xa_append_fast(
            vec![
                vec![22, ri, k1],
                vec![5, "ne", miss_l],
                hit_mv,
                vec![0, gl],
                vec![22, rw, lim],
                vec![5, "ae", lt2],
                vec![1, k1, rw],
                vec![56, k2, rv]
            ],
            xa_append_fast((if (shk > 0) { vec![vec![34, rw, shk]] } else { None }), cons(st_ins, bt))
        )
    };
    vec![
        after_be,
        xa_rev_prepend(hot_seq, acc),
        xa_rev_prepend(zc_stubs, xa_rev_prepend(miss_blk, stubs1))
    ]
}

/// Rewrite function IR with sentinel initialization on every entry/back-edge to `hdr` and forwarded loop body.
// local
fn xa_be_x64_lc_rw_fn(xs: Val, hdr: Val, k1: i64, k2: i64, lm: Val, sm: Val, pfx: Val, hdr_tail: Val, pfx_exits: Val, lp: String, in_hdr: bool, done: bool, prev_op: i64, sid: i64, lt_m: Val, no_mv_ret_p: Val, lv_ctx: Val, acc: Val, stubs: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(acc, reverse(stubs))
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let sent = 4611686018427387904;
        if (al_truthy(&(in_hdr)) && (!al_truthy(&(done))) && (xa_be_x64_lc_match_ld(xs) == lm)) {
            let ml = concat(lp, "m_", sid.to_string());
            let gl = concat(lp, "g_", sid.to_string());
            let sl = concat(lp, "s_", sid.to_string());
            let tl = concat(lp, "t_", sid.to_string());
            let rb = xa_be_x64_lc_rw_body(xs, hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, ml, gl, sl, tl, lt_m, no_mv_ret_p, lv_ctx, acc, stubs);
            xa_be_x64_lc_rw_fn(nth(0, rb), hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, None, true, 5, al_wrap((sid + 1)), lt_m, no_mv_ret_p, lv_ctx, nth(1, rb), nth(2, rb))
        } else if ((op == 0) && (nth(1, ins) == hdr)) {
            let has_aln = (((prev_op == 51) || ((prev_op == 191) || (prev_op == 267))) && pairp(acc));
            let fall_p = (!((prev_op == 7) ||
                (prev_op == 8) ||
                (prev_op == 21) ||
                (prev_op == 60) ||
                (al_truthy(&(has_aln)) &&
                    pairp(tail(acc)) &&
                    al_truthy(&({
                        let pp = head(head(tail(acc)));
                        ((pp == 7) || ((pp == 8) || ((pp == 21) || (pp == 60))))
                    })))));
            let acc1 = (if (!al_truthy(&(fall_p))) { cons(ins, acc) } else { (if al_truthy(&(has_aln)) { cons(ins, cons(head(acc), cons(vec![4, k1, sent], tail(acc)))) } else { cons(ins, cons(vec![4, k1, sent], acc)) }) });
            xa_be_x64_lc_rw_fn(r1, hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, (!al_truthy(&(done))), done, 0, sid, lt_m, no_mv_ret_p, lv_ctx, acc1, stubs)
        } else if (((op == 7) || (op == 8)) && (nth(1, ins) == hdr)) {
            xa_be_x64_lc_rw_fn(r1, hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, None, done, 7, sid, lt_m, no_mv_ret_p, lv_ctx, cons(vec![7, hdr], cons(vec![4, k1, sent], acc)), stubs)
        } else if (((op == 5) || (op == 6)) && (nth(2, ins) == hdr)) {
            if al_truthy(&(xa_be_x64_pp_sld_dead_p(k1, r1, lt_m, no_mv_ret_p, lv_ctx))) {
                let p0 = (if pairp(acc) { head(acc) } else { None });
                let po = (if p0.is_none() { -1 } else { head(p0) });
                let fuse_p = (
                    (((po == 22) || (po == 28)) && ((!(nth(1, p0) == k1)) && (!(nth(2, p0) == k1)))) ||
                    ((po == 10) && (!(nth(1, p0) == k1)))
                );
                let acc1 = if al_truthy(&(fuse_p)) {
                    cons(vec![5, nth(1, ins), hdr], cons(p0, cons(vec![4, k1, sent], tail(acc))))
                } else {
                    cons(vec![5, nth(1, ins), hdr], cons(vec![4, k1, sent], acc))
                };
                xa_be_x64_lc_rw_fn(r1, hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, in_hdr, done, 5, sid, lt_m, no_mv_ret_p, lv_ctx, acc1, stubs)
            } else {
                let rl = concat(lp, "r_", sid.to_string());
                xa_be_x64_lc_rw_fn(r1, hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, in_hdr, done, 5, al_wrap((sid + 1)), lt_m, no_mv_ret_p, lv_ctx, cons(vec![5, nth(1, ins), rl], acc), cons(vec![7, hdr], cons(vec![4, k1, sent], cons(vec![0, rl], stubs))))
            }
        } else if (op == 6) {
            xa_be_x64_lc_rw_fn(r1, hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, in_hdr, done, 5, sid, lt_m, no_mv_ret_p, lv_ctx, cons(vec![5, nth(1, ins), nth(2, ins)], acc), stubs)
        } else if (op == 8) {
            xa_be_x64_lc_rw_fn(r1, hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, None, done, 7, sid, lt_m, no_mv_ret_p, lv_ctx, cons(vec![7, nth(1, ins)], acc), stubs)
        } else {
            xa_be_x64_lc_rw_fn(r1, hdr, k1, k2, lm, sm, pfx, hdr_tail, pfx_exits, lp, in_hdr, done, op, sid, lt_m, no_mv_ret_p, lv_ctx, cons(ins, acc), stubs)
        }
    }
}

/// True when any key in `ks` starts with prefix `pfx`.
// local
fn xa_be_x64_lc_pfx_used_p(ks: Val, pfx: String) -> bool {
    if ks.is_none() {
        None
    } else if (stringp(head(ks)) &&
        (head(ks).len() >= pfx.len()) &&
        al_truthy(&(string_eq_at(head(ks), 0, pfx)))) {
        true
    } else {
        xa_be_x64_lc_pfx_used_p(tail(ks), pfx)
    }
}

/// Pick a module-unique bijective label prefix `.Llc_<len>_<fn>_<k>_` colliding with no label in `lt-m` or `ref-m`.
// local
fn xa_be_x64_lc_fresh_pfx(tag: String, lt_m: Val, ref_m: Val, k: i64) -> String {
    let cand = concat(".Llc_", tag, "_", k.to_string(), "_");
    if (al_truthy(&(xa_be_x64_lc_pfx_used_p(map_keys(lt_m), cand))) ||
        al_truthy(&(xa_be_x64_lc_pfx_used_p(map_keys(ref_m), cand)))) {
        xa_be_x64_lc_fresh_pfx(tag, lt_m, ref_m, al_wrap((k + 1)))
    } else {
        cand
    }
}

/// Fast O(N) pre-check: true only when `ir` contains both an indexed 32-bit load (`42`/`120`) and store (`43`).
// local
fn xa_be_x64_lc_has_ldst_p(xs: Val, has_ld: bool, has_st: bool) -> bool {
    if (al_truthy(&(has_ld)) && al_truthy(&(has_st))) {
        true
    } else if xs.is_none() {
        None
    } else {
        let op = head(head(xs));
        xa_be_x64_lc_has_ldst_p(tail(xs), (if al_truthy(&(has_ld)) { has_ld } else { ((op == 42) || (op == 120)) }), (if al_truthy(&(has_st)) { has_st } else { (op == 43) }))
    }
}

/// Fast O(N) pattern pre-check: true only when some back-edge header matches `lc-scan-path` (skips `lv-solve` on 99% of fns).
// local
fn xa_be_x64_lc_any_pat_p(xs: Val, bm: Val, ref_m: Val) -> bool {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if ((head(ins) == 0) &&
            bm.contains_key(nth(1, ins)) &&
            (!((xa_be_x64_lc_scan_path(r1, nth(1, ins), 24, ref_m, None, 0, None)).is_none()))) {
            true
        } else {
            xa_be_x64_lc_any_pat_p(r1, bm, ref_m)
        }
    }
}

/// Public entry for R25-5: loop-carried STLF register forwarding + zero-copy 4x fast-loop unroller.
pub fn xa_be_x64_pp_lc_stlf(ir: Val, no_mv_ret_p: Val, lv_ctx: Val) -> Val {
    if ((!(al_truthy(&(xa_be_x64_lc_has_ldst_p(ir, None, None))))) ||
        al_truthy(&(xa_be_x64_pp_has_indirect_lbl_p(ir))) ||
        (!(al_truthy(&(xa_be_x64_pp_sld_last_nft_p(ir, None))))) ||
        al_truthy(&(xa_be_x64_pp_csf_frame_split_p(tail(ir), None)))) {
        ir
    } else {
        let bm = xa_be_x64_pp_abl_scan(ir, 0, HashMap::new(), HashMap::new());
        if (bm.len() == 0) {
            ir
        } else {
            let ref_m = xa_be_x64_collect_ref_lbls(ir, HashMap::new());
            if (!(al_truthy(&(xa_be_x64_lc_any_pat_p(ir, bm, ref_m))))) {
                ir
            } else {
                let lt_m = xa_be_x64_pp_dm120_lbl_map(ir, HashMap::new());
                let ctx = xa_be_x64_pp_sld_lv_ctx(ir, no_mv_ret_p, lv_ctx);
                if ctx.is_none() {
                    ir
                } else {
                    let cands = xa_append_fast(vec![11, 10, 9, 8, 6, 2, 1, 0], xa_be_x64_lc_pro_saved(ir, 20, None));
                    let hit = xa_be_x64_lc_find(ir, bm, cands, lt_m, ref_m, no_mv_ret_p, ctx);
                    if hit.is_none() {
                        ir
                    } else {
                        let lp = xa_be_x64_lc_fresh_pfx(xa_be_x64_pp_fn_tag(ir), lt_m, ref_m, 0);
                        xa_be_x64_lc_rw_fn(ir, nth(0, hit), nth(1, hit), nth(2, hit), nth(3, hit), nth(4, hit), nth(5, hit), nth(6, hit), nth(7, hit), lp, None, None, -1, 0, lt_m, no_mv_ret_p, ctx, None, None)
                    }
                }
            }
        }
    }
}

