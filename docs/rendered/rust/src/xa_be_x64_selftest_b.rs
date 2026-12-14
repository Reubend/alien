// [Alien pure view (rust) | 107 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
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

/// Accumulate 61-bit fixnum range failures for i64/int/u64/c-ptr leaf-entry C arguments into r11 without
/// branching per argument; all C argument registers remain intact until the single guard branch completes.
// local
fn xa_be_x64_tramp_leaf_cnt_i64(params: Val, n: Val) -> Val {
    if params.is_none() {
        n
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        xa_be_x64_tramp_leaf_cnt_i64(tail(params), (if ((fty == "i64") || (fty == "int")) { al_wrap((n + 1)) } else { n }))
    }
}

// local
fn xa_be_x64_tramp_leaf_chk_loop(params: Val, gi: Val, use_bias: Val, lslow: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        let reg = nth(gi, vec![7, 6, 2, 1, 8, 9]);
        if (al_truthy(&(use_bias)) && ((fty == "i64") || (fty == "int"))) {
            let __th_1 = acc;
            let __th_2 = cons(vec![148, 0, reg, 10, 0, 0], __th_1);
            let __th_3 = cons(vec![35, 0, 61], __th_2);
            let __th_4 = cons(vec![25, 11, 0], __th_3);
            xa_be_x64_tramp_leaf_chk_loop(tail(params), al_wrap((gi + 1)), use_bias, lslow, __th_4)
        } else if ((fty == "i64") || (fty == "int")) {
            let __th_1 = acc;
            let __th_2 = cons(vec![1, 0, reg], __th_1);
            let __th_3 = cons(vec![34, 0, 3], __th_2);
            let __th_4 = cons(vec![36, 0, 3], __th_3);
            let __th_5 = cons(vec![27, 0, reg], __th_4);
            let __th_6 = cons(vec![25, 11, 0], __th_5);
            xa_be_x64_tramp_leaf_chk_loop(tail(params), al_wrap((gi + 1)), use_bias, lslow, __th_6)
        } else if ((fty == "u64") || (fty == "c-ptr")) {
            let __th_1 = acc;
            let __th_2 = cons(vec![1, 0, reg], __th_1);
            let __th_3 = cons(vec![35, 0, 60], __th_2);
            let __th_4 = cons(vec![25, 11, 0], __th_3);
            xa_be_x64_tramp_leaf_chk_loop(tail(params), al_wrap((gi + 1)), use_bias, lslow, __th_4)
        } else {
            xa_be_x64_tramp_leaf_chk_loop(tail(params), al_wrap((gi + 1)), use_bias, lslow, acc)
        }
    }
}

pub fn xa_be_x64_tramp_leaf_chk_args(params: Val, gi: Val, lslow: Val, acc: Val) -> Val {
    let use_bias = ((gi == 0) && (xa_be_x64_tramp_leaf_cnt_i64(params, 0) >= 2));
    let acc0 = (if al_truthy(&(use_bias)) { cons(vec![4, 10, 1152921504606846976], acc) } else { acc });
    xa_be_x64_tramp_leaf_chk_loop(params, gi, use_bias, lslow, acc0)
}

/// Tag range-checked leaf-entry C scalar arguments in place in the SysV GPRs (rdi..r9) exactly as the general
/// trampoline marshals them: integers become x << 3 fixnums (i32 sign- and u32 zero-extended from the low 32 bits),
/// a C _Bool becomes nil/t from its low byte only (r10/r11 scratch).
pub fn xa_be_x64_tramp_leaf_tag_args(params: Val, gi: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        let reg = nth(gi, vec![7, 6, 2, 1, 8, 9]);
        if ((fty == "i64") || (fty == "int") || (fty == "u64") || (fty == "c-ptr")) {
            xa_be_x64_tramp_leaf_tag_args(tail(params), al_wrap((gi + 1)), cons(vec![34, reg, 3], acc))
        } else if (fty == "i32") {
            let __th_1 = acc;
            let __th_2 = cons(vec![145, 32, reg, reg], __th_1);
            let __th_3 = cons(vec![34, reg, 3], __th_2);
            xa_be_x64_tramp_leaf_tag_args(tail(params), al_wrap((gi + 1)), __th_3)
        } else if (fty == "u32") {
            let __th_1 = acc;
            let __th_2 = cons(vec![56, reg, reg], __th_1);
            let __th_3 = cons(vec![34, reg, 3], __th_2);
            xa_be_x64_tramp_leaf_tag_args(tail(params), al_wrap((gi + 1)), __th_3)
        } else if (fty == "bool") {
            let __th_1 = acc;
            let __th_2 = cons(vec![141, reg], __th_1);
            let __th_3 = cons(vec![28, reg, reg], __th_2);
            let __th_4 = cons(vec![4, 11, 7], __th_3);
            let __th_5 = cons(vec![16, 10, "rt_val_t"], __th_4);
            let __th_6 = cons(vec![76, "ne", 11, 10], __th_5);
            let __th_7 = cons(vec![1, reg, 11], __th_6);
            xa_be_x64_tramp_leaf_tag_args(tail(params), al_wrap((gi + 1)), __th_7)
        } else {
            panic!("{}", concat("xa-be-x64-tramp-leaf-tag-args: unsupported type: ", fty));
        }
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

/// Emit Win64 C-ABI export-c / callback trampoline with default zero error sentinel.
pub fn xa_be_x64_emit_export_c_tramp_win64(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val) -> Val {
    xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, 0)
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

/// Emit once-per-object shared SysV export-c TC save/restore (and `gs:` restore) leaf helpers.
pub fn xa_be_x64_tramp_shared_helpers(tc_r15_p: Val) -> Val {
    let tc_offs = vec![208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064];
    let a1 = xa_be_x64_tramp_save_tc_ptr(tc_offs, 0, vec![vec![0, "__xa_x64_tramp_tc_save"]]);
    let a2 = xa_be_x64_tramp_rest_tc_ptr(tc_offs, 0, cons(vec![0, "__xa_x64_tramp_tc_rest"], a1));
    let a3 = if al_truthy(&(tc_r15_p)) {
        a2
    } else {
        cons(
            vec![21],
            xa_be_x64_tramp_emit_gs_restore(".Ltramp_sh_gsp", ".Ltramp_sh_gsd", cons(vec![0, "__xa_x64_tramp_gs_rest"], a2))
        )
    };
    reverse(a3)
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

/// Emit SysV FFI v2 TC entry setup with optional outlined TC-save helper (`out-p`). Both `gs:` and `tc-r15`
/// admit the 4-slot fast path strictly when TC[70040]==TC[70072]==TC[70064]==0 and clear ffi-last-err through
/// `xa-be-x64-tramp-clear-err-onto`, keeping rt_lib_err_active balanced on every export and callback.
pub fn xa_be_x64_tramp_sysv_entry_onto_opt(c_sym: Val, tc_offs: Val, base_off: Val, tc_r15_p: Val, out_p: Val, acc: Val) -> Val {
    let l_catch_r = concat(".Ltramp_catr_", c_sym);
    let l_reent_in = concat(".Ltramp_rin_", c_sym);
    let l_body = concat(".Ltramp_body_", c_sym);
    let l_catch_f = concat(".Ltramp_catf_", c_sym);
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
    let a_r1 = xa_be_x64_tramp_save_tc_opt(tc_offs, base_off, out_p, a_r0);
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

/// Self-contained wrapper for `xa-be-x64-tramp-sysv-entry-onto-opt`.
pub fn xa_be_x64_tramp_sysv_entry_onto(c_sym: Val, tc_offs: Val, base_off: Val, tc_r15_p: Val, acc: Val) -> Val {
    xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, None, acc)
}

/// Emit SysV FFI v2 normal-return TC restoration with optional outlined TC-restore helper (`out-p`). Both `gs:` and
/// `tc-r15` run the 4-slot fast exit (inline TC[70064]==0 guard) or 15-slot reentrant exit (inline TC[70064]==saved
/// guard), clearing ffi-last-err through `xa-be-x64-tramp-clear-err-onto`.
pub fn xa_be_x64_tramp_sysv_exit_onto_opt(c_sym: Val, tc_offs: Val, base_off: Val, outer_off: Val, nparams: Val, tc_r15_p: Val, out_p: Val, acc: Val) -> Val {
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
    let __th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, out_p, __th_1);
    let __th_3 = xa_be_x64_tramp_clear_err_onto(concat(".Ltramp_cexr_", c_sym), __th_2);
    let __th_4 = cons(vec![71, 70016, 12], __th_3);
    let __th_5 = cons(vec![71, 70024, 13], __th_4);
    let __th_6 = cons(vec![70, 11, 70040], __th_5);
    let __th_7 = cons(vec![12, 11, 1], __th_6);
    let __th_8 = cons(vec![71, 70040, 11], __th_7);
    let __th_9 = cons(vec![2, 10, 5, outer_off], __th_8);
    cons(vec![0, l_epi_ok], __th_9)
}

/// Self-contained wrapper for `xa-be-x64-tramp-sysv-exit-onto-opt`.
pub fn xa_be_x64_tramp_sysv_exit_onto(c_sym: Val, tc_offs: Val, base_off: Val, outer_off: Val, nparams: Val, tc_r15_p: Val, acc: Val) -> Val {
    xa_be_x64_tramp_sysv_exit_onto_opt(c_sym, tc_offs, base_off, outer_off, nparams, tc_r15_p, None, acc)
}

/// Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined TC-restore helper (`out-p`);
/// guards `mov r15, 7` on `(not tc-r15-p)` in BOTH fast and reentrant catch arms so r15=TC is never clobbered.
pub fn xa_be_x64_tramp_sysv_catch_onto_opt(c_sym: Val, tc_offs: Val, base_off: Val, outer_off: Val, tc_r15_p: Val, out_p: Val, acc: Val) -> Val {
    let l_catch_f = concat(".Ltramp_catf_", c_sym);
    let l_catch_r = concat(".Ltramp_catr_", c_sym);
    let l_epi_er = concat(".Ltramp_eper_", c_sym);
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
    let __th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, out_p, __th_1);
    let __th_3 = cons(vec![150, 70048, 1], __th_2);
    let __th_4 = cons(vec![71, 70016, 12], __th_3);
    let __th_5 = cons(vec![71, 70024, 13], __th_4);
    let __th_6 = cons(vec![70, 11, 70040], __th_5);
    let __th_7 = cons(vec![12, 11, 1], __th_6);
    let __th_8 = cons(vec![71, 70040, 11], __th_7);
    let __th_9 = cons(vec![2, 10, 5, outer_off], __th_8);
    cons(vec![0, l_epi_er], __th_9)
}

/// Self-contained wrapper for `xa-be-x64-tramp-sysv-catch-onto-opt`.
pub fn xa_be_x64_tramp_sysv_catch_onto(c_sym: Val, tc_offs: Val, base_off: Val, outer_off: Val, tc_r15_p: Val, acc: Val) -> Val {
    xa_be_x64_tramp_sysv_catch_onto_opt(c_sym, tc_offs, base_off, outer_off, tc_r15_p, None, acc)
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

/// Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with default zero error sentinel.
pub fn xa_be_x64_emit_export_c_tramp_sysv_v2(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, tc_r15_p: Val) -> Val {
    xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, alien_fn, params, ret_ty, tc_r15_p, 0)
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

/// Helper: true if any instruction in `ir` has opcode `op`.
// local
fn xa_be_x64_st_has_op_p(ir: Val, op: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(head(ir)) == op) {
        true
    } else {
        xa_be_x64_st_has_op_p(tail(ir), op)
    }
}

/// Unit tests (positive and negative) for generalized dead in-place `movs{b,w,l}q` before equal/narrower stores.
pub fn xa_be_x64_peep_sext_selftest() -> Val {
    let p1 = xa_be_x64_liveness_opt(
        vec![
            vec![135, 2, 0, 0],
            vec![145, 32, 2, 2],
            vec![14, 6, 1, -4],
            vec![148, 11, 0, 6, 1, 0],
            vec![135, 0, 11, 0],
            vec![136, 7, 0, 2],
            vec![21]
        ]
    );
    let p2 = xa_be_x64_liveness_opt(vec![vec![143, 2, 0, 0], vec![145, 16, 2, 2], vec![144, 7, 0, 2], vec![21]]);
    let p3 = xa_be_x64_liveness_opt(vec![vec![135, 2, 0, 0], vec![145, 32, 2, 2], vec![43, 7, 6, 2], vec![21]]);
    let n1 = xa_be_x64_liveness_opt(vec![vec![135, 2, 0, 0], vec![145, 32, 2, 2], vec![136, 7, 0, 2], vec![23, 0, 2], vec![21]]);
    let n2 = xa_be_x64_liveness_opt(vec![vec![135, 2, 0, 0], vec![145, 32, 2, 2], vec![136, 2, 0, 2], vec![21]]);
    let n3 = xa_be_x64_liveness_opt(vec![vec![135, 2, 0, 0], vec![145, 32, 2, 2], vec![3, 7, 0, 2], vec![21]]);
    let n4 = xa_be_x64_liveness_opt(vec![vec![143, 2, 0, 0], vec![145, 16, 2, 2], vec![136, 7, 0, 2], vec![21]]);
    let n5 = xa_be_x64_liveness_opt(vec![vec![135, 2, 0, 0], vec![145, 32, 2, 2], vec![43, 7, 2, 2], vec![21]]);
    if ((!(al_truthy(&(xa_be_x64_st_has_op_p(p1, 145))))) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(p2, 145))))) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(p3, 145))))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n1, 145))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n2, 145))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n3, 145))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n4, 145))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n5, 145)))) {
        true
    } else {
        panic!("{}", "x64 selftest: dead movs{b,w,l}q peephole regression");
    }
}

/// Unit tests (positive and negative) for non-zero guarded `bsf`/`bsr` `mov $imm, r11; cmove` elimination.
pub fn xa_be_x64_peep_ctz_selftest() -> Val {
    let p1 = xa_be_x64_liveness_opt(
        vec![
            vec![28, 2, 2],
            vec![5, "e", ".Lz"],
            vec![4, 11, 64],
            vec![78, 0, 2],
            vec![76, "e", 0, 11],
            vec![21],
            vec![0, ".Lz"],
            vec![4, 0, 0],
            vec![21]
        ]
    );
    let p2 = xa_be_x64_liveness_opt(
        vec![
            vec![10, 2, 0],
            vec![5, "e", ".Lz"],
            vec![4, 11, 127],
            vec![139, 0, 2],
            vec![76, "e", 0, 11],
            vec![33, 0, 63],
            vec![21],
            vec![0, ".Lz"],
            vec![4, 0, 64],
            vec![21]
        ]
    );
    let p3 = xa_be_x64_liveness_opt(
        vec![
            vec![28, 1, 1],
            vec![5, "ne", ".Lhit"],
            vec![4, 0, 0],
            vec![21],
            vec![0, ".Lhit"],
            vec![4, 11, 64],
            vec![78, 0, 1],
            vec![76, "e", 0, 11],
            vec![21]
        ]
    );
    let n1 = xa_be_x64_liveness_opt(
        vec![
            vec![28, 2, 2],
            vec![5, "ne", ".Lz"],
            vec![4, 11, 64],
            vec![78, 0, 2],
            vec![76, "e", 0, 11],
            vec![21],
            vec![0, ".Lz"],
            vec![4, 0, 0],
            vec![21]
        ]
    );
    let n2 = xa_be_x64_liveness_opt(
        vec![
            vec![28, 6, 6],
            vec![5, "e", ".Lmid"],
            vec![28, 2, 2],
            vec![5, "e", ".Lz"],
            vec![0, ".Lmid"],
            vec![4, 11, 64],
            vec![78, 0, 2],
            vec![76, "e", 0, 11],
            vec![21],
            vec![0, ".Lz"],
            vec![4, 0, 0],
            vec![21]
        ]
    );
    let n3 = xa_be_x64_liveness_opt(
        vec![
            vec![28, 6, 6],
            vec![5, "e", ".Lz"],
            vec![4, 11, 64],
            vec![78, 0, 2],
            vec![76, "e", 0, 11],
            vec![21],
            vec![0, ".Lz"],
            vec![4, 0, 0],
            vec![21]
        ]
    );
    let n4 = xa_be_x64_liveness_opt(
        vec![
            vec![28, 2, 2],
            vec![5, "e", ".Lz"],
            vec![4, 11, 64],
            vec![78, 0, 2],
            vec![76, "e", 0, 11],
            vec![23, 0, 11],
            vec![21],
            vec![0, ".Lz"],
            vec![4, 0, 0],
            vec![21]
        ]
    );
    let n5 = xa_be_x64_liveness_opt(
        vec![
            vec![28, 1, 1],
            vec![5, "ne", ".Lhit"],
            vec![7, ".Lhit"],
            vec![0, ".Lhit"],
            vec![4, 11, 64],
            vec![78, 0, 1],
            vec![76, "e", 0, 11],
            vec![21]
        ]
    );
    if ((!(al_truthy(&(xa_be_x64_st_has_op_p(p1, 76))))) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(p2, 76))))) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(p3, 76))))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n1, 76))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n2, 76))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n3, 76))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n4, 76))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(n5, 76)))) {
        true
    } else {
        panic!("{}", "x64 selftest: non-zero bsf/bsr cmove peephole regression");
    }
}

/// AIR-L module for the 64-bit rotate idiom selftests (shared shape on both backends): three rotates (or, xor, add
/// combines, both half orders) and seven near misses (counts not summing to 64, a half with a second use, two
/// sources, an arithmetic shift, 32-bit operands, and BigInt `imm-i` counts past the fixnum range in either half,
/// Neon 98cef53d MEDIUM-1) that must keep their shifts.
pub fn xa_be_x64_rot_selftest_src() -> Val {
    "(air-module rot_mod\n     (func rot_p1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_p2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (b i64) (l.shr x (i 1)))\n         (= (a i64) (l.shl x (i 63)))\n         (= (d i64) (l.xor b a))\n         (ret d)))\n     (func rot_p3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 7)))\n         (= (b i64) (l.shr x (i 57)))\n         (= (d i64) (l.add b a))\n         (= (e i64) (l.mul d y))\n         (ret e)))\n     (func rot_n1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 32)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (= (e i64) (l.add d a))\n         (ret e)))\n     (func rot_n3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr y (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n4 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.sar x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n5 ((x i32)) -> (i32)\n       (attrs (effects) (caps))\n       (block entry ((x i32))\n         (= (a i32) (l.shl x (i 31)))\n         (= (b i32) (l.shr x (i 1)))\n         (= (d i32) (l.or a b))\n         (ret d)))\n     (func rot_n6 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 4611686018427387904)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n7 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i -9223372036854775808)))\n         (= (d i64) (l.or a b))\n         (ret d))))"
}

/// Counts of the 64-bit rotates `(183 r k)` in an x86-64 IR list, in order.
// local
fn xa_be_x64_st_ror64_cnts(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if (pairp(head(ir)) && (head(head(ir)) == 183)) {
        xa_be_x64_st_ror64_cnts(tail(ir), cons(nth(2, head(ir)), acc))
    } else {
        xa_be_x64_st_ror64_cnts(tail(ir), acc)
    }
}

/// The rotate idiom lowers to one `ror r64, 64-k` with no shift left over (full and fast RA), and every near miss
/// keeps its shifts and gets no rotate. Op 183 sizes and encodes identically with the Win64 and tc-r15 (Android
/// x86-64) object options, where op 182 is the 8-byte page-probe pseudo-op (Neon 98cef53d CRITICAL-1).
pub fn xa_be_x64_rotate_selftest() -> Val {
    let pr = xa_air_parse_str(xa_be_x64_rot_selftest_src());
    let full = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod(tail(pr), HashMap::new(), xa_cmod_new(), None)
    } else {
        xa_air_err("rot parse")
    };
    let fast = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod(tail(pr), HashMap::new(), xa_cmod_new(), true)
    } else {
        xa_air_err("rot parse")
    };
    let fi = (if al_truthy(&(xa_air_err_p(full))) { None } else { nth(0, tail(full)) });
    let ai = (if al_truthy(&(xa_air_err_p(fast))) { None } else { nth(0, tail(fast)) });
    let r9 = vec![183, 9, 33];
    if ((!al_truthy(&(xa_air_err_p(full)))) &&
        (!al_truthy(&(xa_air_err_p(fast)))) &&
        (xa_be_x64_st_ror64_cnts(nth(0, fi), None) == vec![33]) &&
        (xa_be_x64_st_ror64_cnts(nth(1, fi), None) == vec![1]) &&
        (xa_be_x64_st_ror64_cnts(nth(2, fi), None) == vec![57]) &&
        (xa_be_x64_st_ror64_cnts(nth(0, ai), None) == vec![33]) &&
        (xa_be_x64_st_ror64_cnts(nth(2, ai), None) == vec![57]) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(nth(0, fi), 34))))) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(nth(0, fi), 35))))) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(nth(1, fi), 34))))) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(nth(1, fi), 35))))) &&
        (xa_be_x64_st_ror64_cnts(nth(3, fi), None)).is_none() &&
        al_truthy(&(xa_be_x64_st_has_op_p(nth(3, fi), 35))) &&
        (xa_be_x64_st_ror64_cnts(nth(4, fi), None)).is_none() &&
        al_truthy(&(xa_be_x64_st_has_op_p(nth(4, fi), 35))) &&
        (xa_be_x64_st_ror64_cnts(nth(5, fi), None)).is_none() &&
        al_truthy(&(xa_be_x64_st_has_op_p(nth(5, fi), 35))) &&
        (xa_be_x64_st_ror64_cnts(nth(6, fi), None)).is_none() &&
        al_truthy(&(xa_be_x64_st_has_op_p(nth(6, fi), 36))) &&
        (xa_be_x64_st_ror64_cnts(nth(7, fi), None)).is_none() &&
        (xa_be_x64_st_ror64_cnts(nth(8, fi), None)).is_none() &&
        (xa_be_x64_st_ror64_cnts(nth(9, fi), None)).is_none() &&
        (xa_be_x64_st_ror64_cnts(nth(8, ai), None)).is_none() &&
        (xa_be_x64_st_ror64_cnts(nth(9, ai), None)).is_none() &&
        (xa_inst_size(r9, 0) == 4) &&
        (xa_inst_size_opts(r9, 0, true) == 4) &&
        (xa_enc_inst_raw_opts(r9, 0, HashMap::new(), None, true, true) == xa_enc_ror64_raw(9, 33, None)) &&
        (xa_enc_inst_raw_opts(r9, 0, HashMap::new(), None, None, true) == xa_enc_inst_raw(r9, 0, HashMap::new(), None))) {
        true
    } else {
        panic!("{}", "x64 selftest: 64-bit rotate idiom (ror r64) regression");
    }
}

/// Helper: build a stub AIR-L instruction with op and optional symbolic callee arg.
// local
fn xa_be_x64_st_nhr_ins(op: Val, callee: Val) -> Val {
    xa_air_mk_inst(
        None,
        op,
        (if callee.is_none() { None } else { vec![vec![sym("imm-sym"), callee]] }),
        None,
        None,
        None
    )
}

/// Helper: build a minimal one-block AIR-L function from an explicit instruction list.
// local
fn xa_be_x64_st_nhr_fn(name: Val, insts: Val) -> Val {
    xa_air_mk_fn(
        name,
        None,
        None,
        None,
        None,
        vec![xa_air_mk_blk(None, None, None, insts, xa_air_mk_term(sym("ret"), None, None, None), None)],
        None,
        None,
        None,
        None
    )
}

/// Selftest: no-heap-regs GFP rejects hp/hl-reading RT helpers, l.arena.*, and transitive non-tail callers.
pub fn xa_be_x64_nhr_harden_selftest() -> Val {
    let fn_pure = xa_be_x64_st_nhr_fn("nhr_pure", None);
    let fn_okcall = xa_be_x64_st_nhr_fn("nhr_okcall", vec![xa_be_x64_st_nhr_ins(sym("call"), "nhr_pure")]);
    let fn_sbuf = xa_be_x64_st_nhr_fn("nhr_sbuf", vec![xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_w1d_strbuf_writable")]);
    let fn_eq = xa_be_x64_st_nhr_fn("nhr_eq", vec![xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_b_equal")]);
    let fn_map = xa_be_x64_st_nhr_fn("nhr_map", vec![xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_b_map_get")]);
    let fn_ar = xa_be_x64_st_nhr_fn("nhr_ar", vec![xa_be_x64_st_nhr_ins(sym("l.arena.enter"), None)]);
    let fn_badcall = xa_be_x64_st_nhr_fn("nhr_badcall", vec![xa_be_x64_st_nhr_ins(sym("call"), "nhr_eq")]);
    let fn_dot = xa_be_x64_st_nhr_fn("nhr_dot", vec![
        xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_b_f64_vec_dot_u"),
        xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_b_f64_vec_sum_u")
    ]);
    let fn_axpy = xa_be_x64_st_nhr_fn("nhr_axpy", vec![xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_fbip_f64_vec_axpy_u")]);
    let m = xa_be_x64_compute_nhr_fns(vec![fn_pure, fn_okcall, fn_sbuf, fn_eq, fn_map, fn_ar, fn_badcall, fn_dot, fn_axpy]);
    if (al_truthy(&(m)) &&
        m.contains_key("nhr_pure") &&
        m.contains_key("nhr_okcall") &&
        (!m.contains_key("nhr_sbuf")) &&
        (!m.contains_key("nhr_eq")) &&
        (!m.contains_key("nhr_map")) &&
        (!m.contains_key("nhr_ar")) &&
        (!m.contains_key("nhr_badcall")) &&
        m.contains_key("nhr_dot") &&
        (!m.contains_key("nhr_axpy"))) {
        true
    } else {
        panic!("{}", "x64 selftest: no-heap-regs hardening regression");
    }
}

/// Shared AIR-L fixture exercising exact-width volatile load/store, hardware I/O fences, and legacy fences.
pub fn xa_be_x64_mmio_selftest_src() -> Val {
    "(air-module mmio_be_st\n     (func mmio_rw32 ((p ptr) (v i32)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v i32))\n         (l.store.vol (type i32) p (i 4) v)\n         (l.fence io-rel)\n         (= (r32 i32) (l.load.vol (type i32) p (i 0)))\n         (= (r64 i64) (l.zext (type i64) r32))\n         (l.fence (ord io-acq))\n         (ret r64)))\n     (func mmio_rw64 ((p ptr) (v0 i64) (v1 i64)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v0 i64) (v1 i64))\n         (l.store.vol (type i64) p (i 0) v0)\n         (l.store.vol (type i64) p (i 8) v1)\n         (l.fence (attr ordering \"io-seq\"))\n         (= (d0 i64) (l.load.vol (type i64) p (i 0)))\n         (= (d1 i64) (l.load.vol (type i64) p (i 0)))\n         (ret d1)))\n     (func mmio_pair64 ((p ptr)) -> (i64)\n       (attrs (effects read sync) (caps))\n       (block entry ((p ptr))\n         (= (a i64) (l.load.vol (type i64) p (i 0)))\n         (= (b i64) (l.load.vol (type i64) p (i 8)))\n         (= (s i64) (l.add a b))\n         (ret s)))\n     (func fence_legacy ((p ptr)) -> (i64)\n       (attrs (effects write sync) (caps))\n       (block entry ((p ptr))\n         (l.fence (ord sc))\n         (l.fence (ord acq))\n         (l.fence (ord rel))\n         (ret (i 0)))))"
}

/// Count non-rbp x86-64 loads (`op 2`) or stores (`op 3`/`142`) in an IR list for MMIO preservation checks.
// local
fn xa_be_x64_st_nonfp_mem_cnt(ir: Val, store_p: Val, n: Val) -> Val {
    if ir.is_none() {
        n
    } else {
        let ins = head(ir);
        let op = head(ins);
        let hit = if al_truthy(&(store_p)) {
            (((op == 3) || (op == 142)) && (!(nth(1, ins) == 5)))
        } else {
            ((op == 2) && (!(nth(2, ins) == 5)))
        };
        xa_be_x64_st_nonfp_mem_cnt(tail(ir), store_p, (if al_truthy(&(hit)) { al_wrap((n + 1)) } else { n }))
    }
}

/// Collect opcode-186 fence kinds in order from an x86-64 IR list.
// local
fn xa_be_x64_st_fence_kinds(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if (pairp(head(ir)) && (head(head(ir)) == 186)) {
        xa_be_x64_st_fence_kinds(tail(ir), cons(nth(1, head(ir)), acc))
    } else {
        xa_be_x64_st_fence_kinds(tail(ir), acc)
    }
}

/// Verify x86-64 lowering, peephole preservation, encoding, and sanity checks for volatile MMIO ops and op 186 fences.
pub fn xa_be_x64_mmio_selftest() -> Val {
    let pr = xa_air_parse_str(xa_be_x64_mmio_selftest_src());
    let full = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod(tail(pr), HashMap::new(), xa_cmod_new(), None)
    } else {
        xa_air_err("mmio parse")
    };
    let fast = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod(tail(pr), HashMap::new(), xa_cmod_new(), true)
    } else {
        xa_air_err("mmio parse")
    };
    let fi = (if al_truthy(&(xa_air_err_p(full))) { None } else { nth(0, tail(full)) });
    let ai = (if al_truthy(&(xa_air_err_p(fast))) { None } else { nth(0, tail(fast)) });
    let rw32 = (if fi.is_none() { None } else { nth(0, fi) });
    let rw64 = (if fi.is_none() { None } else { nth(1, fi) });
    let rw64_p = (if rw64.is_none() { None } else { xa_peephole_o2(rw64) });
    let leg = (if fi.is_none() { None } else { nth(3, fi) });
    if ((!al_truthy(&(xa_air_err_p(full)))) &&
        (!al_truthy(&(xa_air_err_p(fast)))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(rw32, 136))) &&
        al_truthy(&(xa_be_x64_st_has_op_p(rw32, 135))) &&
        (!(al_truthy(&(xa_be_x64_st_has_op_p(rw32, 73))))) &&
        (xa_be_x64_st_fence_kinds(rw32, None) == vec![1, 0]) &&
        (xa_be_x64_st_fence_kinds(nth(0, ai), None) == vec![1, 0]) &&
        (xa_be_x64_st_fence_kinds(rw64, None) == vec![2]) &&
        (xa_be_x64_st_nonfp_mem_cnt(rw64, true, 0) == 2) &&
        (xa_be_x64_st_nonfp_mem_cnt(rw64, None, 0) == 2) &&
        (xa_be_x64_st_nonfp_mem_cnt(rw64_p, None, 0) == 2) &&
        al_truthy(&(xa_be_x64_st_has_op_p(leg, 73))) &&
        (xa_be_x64_st_fence_kinds(leg, None)).is_none() &&
        (xa_op_id("fence") == 186) &&
        (xa_inst_size(vec![186, 0], 0) == 3) &&
        (xa_inst_size_opts(vec![186, 2], 0, true) == 3) &&
        (xa_enc_inst_raw(vec![186, 0], 0, HashMap::new(), None) == vec![xa_pk3(15, 174, 232)]) &&
        (xa_enc_inst_raw(vec![186, 1], 0, HashMap::new(), None) == vec![xa_pk3(15, 174, 248)]) &&
        (xa_enc_inst_raw(vec![186, 2], 0, HashMap::new(), None) == vec![xa_pk3(15, 174, 240)]) &&
        (xa_gas_inst(vec![186, 0]) == "  lfence\n") &&
        (xa_gas_inst(vec![186, 1]) == "  sfence\n") &&
        (xa_gas_inst(vec![186, 2]) == "  mfence\n") &&
        (xa_be_x64_chk_one_inst(vec![186, 0], 0, None)).is_none() &&
        (xa_be_x64_chk_one_inst(vec![186, 1], 0, None)).is_none() &&
        (xa_be_x64_chk_one_inst(vec![186, 2], 0, None)).is_none() &&
        (!((xa_be_x64_chk_one_inst(vec![186, 3], 0, None)).is_none())) &&
        (xa_be_x64_chk_one_inst(vec![184, 0, 1], 0, None)).is_none() &&
        (xa_be_x64_chk_one_inst(vec![185, 8, 1], 0, None)).is_none() &&
        (xa_inst_size(vec![184, 0, 1], 0) == 4) &&
        (xa_inst_size(vec![185, 8, 1], 0) == 5)) {
        true
    } else {
        panic!("{}", "x64 selftest: MMIO volatile load/store and op 186 fence regression");
    }
}

/// Verify exact CFG-sound CRF `cs -> r11` demotion across positive (loop, disjoint r11, dead-before-call)
/// and negative (live-across-call, live-on-entry, r11 overlap, dead-write clobber, same-ins, mov-ripr) shapes.
pub fn xa_be_x64_crf_demote_selftest() -> Val {
    let kept = vec![cons(-16, 3)];
    let p_loop = vec![
        vec![0, "f1"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![1, 3, 7],
        vec![0, 1],
        vec![23, 0, 3],
        vec![12, 6, 1],
        vec![28, 6, 6],
        vec![5, "g", 1],
        vec![14, 11, 7, 8],
        vec![2, 0, 11, 0],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let p_call = vec![
        vec![0, "f2"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![148, 3, 7, 6, 0, 0],
        vec![3, 3, 8, 0],
        vec![9, "xfn_cal"],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let n_call = vec![
        vec![0, "f3"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![1, 3, 7],
        vec![9, "xfn_cal"],
        vec![23, 0, 3],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let n_ent = vec![
        vec![0, "f4"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![23, 0, 3],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let n_ovl = vec![
        vec![0, "f5"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![1, 3, 7],
        vec![1, 11, 6],
        vec![23, 0, 3],
        vec![23, 0, 11],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let n_dwcs = vec![
        vec![0, "f6"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![1, 11, 6],
        vec![4, 3, 9],
        vec![1, 0, 11],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let n_dw11 = vec![
        vec![0, "f7"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![1, 3, 7],
        vec![4, 11, 9],
        vec![1, 0, 3],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let n_both = vec![
        vec![0, "f8"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![1, 11, 7],
        vec![1, 3, 11],
        vec![1, 0, 3],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let n_ripr = vec![
        vec![0, "f9"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![1, 3, 7],
        vec![17, "xg", 3],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let r1 = xa_be_x64_crf_demote_loop(p_loop, kept, HashMap::new(), None);
    let r2 = xa_be_x64_crf_demote_loop(p_call, kept, HashMap::new(), None);
    if (tail(r1).is_none() &&
        (nth(6, head(r1)) == vec![1, 11, 7]) &&
        (nth(8, head(r1)) == vec![23, 0, 11]) &&
        tail(r2).is_none() &&
        (nth(6, head(r2)) == vec![148, 11, 7, 6, 0, 0]) &&
        (nth(7, head(r2)) == vec![3, 11, 8, 0]) &&
        (tail(xa_be_x64_crf_demote_loop(n_call, kept, HashMap::new(), None)) == kept) &&
        (tail(xa_be_x64_crf_demote_loop(n_ent, kept, HashMap::new(), None)) == kept) &&
        (tail(xa_be_x64_crf_demote_loop(n_ovl, kept, HashMap::new(), None)) == kept) &&
        (tail(xa_be_x64_crf_demote_loop(n_dwcs, kept, HashMap::new(), None)) == kept) &&
        (tail(xa_be_x64_crf_demote_loop(n_dw11, kept, HashMap::new(), None)) == kept) &&
        (tail(xa_be_x64_crf_demote_loop(n_both, kept, HashMap::new(), None)) == kept) &&
        (tail(xa_be_x64_crf_demote_loop(n_ripr, kept, HashMap::new(), None)) == kept)) {
        true
    } else {
        panic!("{}", "x64 selftest: CRF cs->r11 demotion regression");
    }
}

/// Fixture: a framed allocation-free leaf after the forward peephole folded its epilogue reloads of the never-written
/// `r12`/`r13`, behind a prologue `push-i hdr`. It saves `rbx` (reloaded), `r12`, `r13` and a scratch `rbx` copy at
/// `-56` (never read), then guard-traps to rt_err_i64_val.
// local
fn xa_be_x64_st_dss_nhr_ir(hdr: Val) -> Val {
    vec![
        vec![0, "f_nhr"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, hdr],
        vec![12, 4, 56],
        vec![3, 5, -16, 3],
        vec![3, 5, -40, 12],
        vec![3, 5, -48, 13],
        vec![3, 5, -56, 3],
        vec![13, 6, 7],
        vec![5, "ne", 1],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21],
        vec![0, 1],
        vec![1, 7, 6],
        vec![9, "rt_err_i64_val"],
        vec![75]
    ]
}

/// Dead-slot-store elimination over xa-be-x64-st-dss-nhr-ir `hdr`: the kept-store flags of slots -40, -48 and -56.
// local
fn xa_be_x64_st_dss_nhr_kept(hdr: Val) -> Val {
    let ir = xa_be_x64_st_dss_nhr_ir(hdr);
    let out = xa_be_x64_dss_filter(ir, -8, -1000000000, xa_be_x64_dss_scan(ir, HashMap::new()), None);
    vec![
        xa_be_x64_ir_has_exact_op_p(out, vec![3, 5, -40, 12]),
        xa_be_x64_ir_has_exact_op_p(out, vec![3, 5, -48, 13]),
        xa_be_x64_ir_has_exact_op_p(out, vec![3, 5, -56, 3])
    ]
}

/// Selftest: dead-slot-store elimination keeps the `r12`/`r13` save slots a no-heap-regs header declares (an error trap
/// makes rt_restore_heap_regs reload them, so dropping a save leaves it loading stale stack bytes into r12/r13), drops
/// them under a plain `push-i 0` header, drops dead local emergency scratch saves even with variadic GC-slot `lea` or
/// another block's `movsd` scratch reuse, and still bails on `lea` into `[safe-slot-min, gc-floor)`.
pub fn xa_be_x64_dss_nhr_selftest() -> Val {
    let emg_ir = vec![
        vec![0, "f_emg"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 2],
        vec![12, 4, 48],
        vec![3, 5, -48, 1],
        vec![1, 1, 7],
        vec![3, 5, -40, 1],
        vec![2, 1, 5, -48],
        vec![3, 5, -48, 1],
        vec![1, 1, 6],
        vec![3, 5, -32, 1],
        vec![2, 1, 5, -48],
        vec![14, 6, 5, -24],
        vec![4, 7, 1],
        vec![9, "rt_b_string_append"],
        vec![0, 9],
        vec![96, 5, -48, 0],
        vec![95, 0, 5, -48],
        vec![2, 0, 5, -40],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let emg_out = xa_be_x64_liveness_opt_r3(emg_ir, None, None, None, -1000000000, None);
    let dss_gc_lea = xa_be_x64_dss_scan_ex(
        vec![vec![14, 6, 5, -24], vec![3, 5, -48, 1], vec![21]],
        -24,
        -1000000000,
        HashMap::new()
    );
    let dss_raw_lea = xa_be_x64_dss_scan_ex(
        vec![vec![14, 6, 5, -48], vec![3, 5, -48, 1], vec![21]],
        -24,
        -1000000000,
        HashMap::new()
    );
    let dss_fr = vec![
        sym("x64-frame"),
        true,
        None,
        4,
        0,
        5,
        0,
        None,
        None,
        HashMap::new(),
        -80,
        -96,
        -112,
        -128,
        144,
        144,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new(),
        None,
        0,
        true
    ];
    let dss_catch_str = xa_be_x64_dead_slot_stores(
        vec![
            vec![0, "f_dss_catch_s"],
            vec![3, 5, -56, 3],
            vec![15, 0, ".Lh"],
            vec![9, "xfn_risky"],
            vec![7, ".Lok"],
            vec![0, ".Lok"],
            vec![21],
            vec![0, ".Lh"],
            vec![2, 0, 5, -56],
            vec![21]
        ],
        dss_fr,
        -1000000000,
        None
    );
    let dss_catch_int = xa_be_x64_dead_slot_stores(
        vec![
            vec![0, "f_dss_catch_i"],
            vec![3, 5, -56, 3],
            vec![15, 0, 7],
            vec![9, "xfn_risky"],
            vec![7, 8],
            vec![0, 8],
            vec![21],
            vec![0, 7],
            vec![2, 0, 5, -56],
            vec![21]
        ],
        dss_fr,
        -1000000000,
        None
    );
    let dss_cfg_dead = xa_be_x64_dead_slot_stores(
        vec![
            vec![0, "f_dss_cfg_dead"],
            vec![3, 5, -56, 3],
            vec![7, ".Lb1"],
            vec![0, ".Lb1"],
            vec![3, 5, -56, 1],
            vec![2, 0, 5, -56],
            vec![21]
        ],
        dss_fr,
        -1000000000,
        None
    );
    let dss_ufr = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        vec!["rbx", "r14", "r15"],
        vec![cons("rbx", -16), cons("r14", -24), cons("r15", -32)],
        HashMap::new(),
        -48,
        -64,
        -80,
        -96,
        96,
        104,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        8,
        HashMap::new(),
        None,
        0,
        true
    ];
    let dss_trap = xa_be_x64_dead_slot_stores(
        vec![
            vec![0, "f_dss_trap"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 96],
            vec![3, 5, -16, 3],
            vec![3, 5, -24, 14],
            vec![3, 5, -32, 15],
            vec![3, 5, -40, 1],
            vec![70, 3, 528],
            vec![9, "rt_err_type"],
            vec![75]
        ],
        dss_ufr,
        -1000000000,
        None
    );
    if ((xa_be_x64_st_dss_nhr_kept(1515870806) == vec![true, true, None]) &&
        (xa_be_x64_st_dss_nhr_kept(1515870800) == vec![true, None, None]) &&
        (xa_be_x64_st_dss_nhr_kept(1515870726) == vec![None, true, None]) &&
        (xa_be_x64_st_dss_nhr_kept(0) == vec![None, None, None]) &&
        (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(emg_out, vec![3, 5, -48, 1]))))) &&
        (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(emg_out, vec![2, 1, 5, -48]))))) &&
        (!(al_eq(dss_gc_lea, sym("bail")))) &&
        al_eq(dss_raw_lea, sym("bail")) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(dss_catch_str, vec![3, 5, -56, 3]))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(dss_catch_int, vec![3, 5, -56, 3]))) &&
        (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(dss_cfg_dead, vec![3, 5, -56, 3]))))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(dss_cfg_dead, vec![3, 5, -56, 1]))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(dss_trap, vec![3, 5, -16, 3]))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(dss_trap, vec![3, 5, -24, 14]))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(dss_trap, vec![3, 5, -32, 15]))) &&
        (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(dss_trap, vec![3, 5, -40, 1])))))) {
        true
    } else {
        panic!("{}", "x64 selftest: dead-slot-store / emergency-scratch liveness regression failed");
    }
}

/// Golden SIB vector move encodings `(ins . hex)` (xa-enc-vsib-raw): rbp / r13 bases at disp 0 keep a disp8 0, rsp /
/// r12 bases and r12 / r13 indexes, REX.R/X/B and VEX ~R/~X/~B, disp8 and disp32, both SSE and both VEX.256 kinds.
// local
fn xa_be_x64_st_vsib_golden() -> Val {
    vec![
        cons(vec![210, 0, 0, 1, 0, 0, 0], "660f100408"),
        cons(vec![210, 15, 5, 1, 0, 0, 0], "66440f107c0d00"),
        cons(vec![210, 0, 13, 0, 0, 0, 1], "f3410f6f440500"),
        cons(vec![210, 8, 13, 12, -129, 3, 1], "f3470f6f84e57fffffff"),
        cons(vec![211, 4, 0, 7, 127, 3, 0], "660f117cc47f"),
        cons(vec![211, 12, 13, 15, 128, 0, 3], "c4017e7fbc2c80000000"),
        cons(vec![210, 0, 0, 1, 0, 0, 2], "c4e17d100408")
    ]
}

/// True when every golden case of `gs` passes the MIR checker and encodes to its bytes at its size-table length.
// local
fn xa_be_x64_st_vsib_golden_ok(gs: Val) -> Val {
    if gs.is_none() {
        true
    } else if al_truthy(&({
        let chs = xa_enc_inst_raw(head(head(gs)), 0, HashMap::new(), None);
        (
            (xa_chunks_to_hex_safe(reverse(chs)) == tail(head(gs))) &&
            (
                (xa_inst_size(head(head(gs)), 0) == xa_enc_chunks_len(chs, 0)) &&
                (xa_be_x64_chk_one_inst(head(head(gs)), 0, None)).is_none()
            )
        )
    })) {
        xa_be_x64_st_vsib_golden_ok(tail(gs))
    } else {
        None
    }
}

/// Size-table mismatches (from `bad`) over encodings n..16127 of the SIB vector move matrix: bases {rax, rbp, rsp, r8,
/// r12, r13} x indexes {rax, rcx, rbp, r8, r12, r13} x xmm {0, 7, 8, 15} x scales {1, 8} x displacements {0, 8, 127,
/// 128, -128, -129, 4096} x kinds 0..3 x load / store.
// local
fn xa_be_x64_st_vsib_matrix(n: Val, bad: Val) -> Val {
    if (n >= 16128) {
        bad
    } else {
        let q1 = al_wrap(al_div(n, 6));
        let q2 = al_wrap(al_div(q1, 6));
        let q3 = al_wrap(al_div(q2, 4));
        let q4 = al_wrap(al_div(q3, 2));
        let q5 = al_wrap(al_div(q4, 7));
        let b = nth(al_mod(n, 6), vec![0, 5, 4, 8, 12, 13]);
        let i = nth(al_mod(q1, 6), vec![0, 1, 5, 8, 12, 13]);
        let x = nth(al_mod(q2, 4), vec![0, 7, 8, 15]);
        let sc = al_wrap((3 * al_mod(q3, 2)));
        let d = nth(al_mod(q4, 7), vec![0, 8, 127, 128, -128, -129, 4096]);
        let k = al_mod(q5, 4);
        let ins = if (al_wrap(al_div(q5, 4)) == 0) {
            vec![210, x, b, i, d, sc, k]
        } else {
            vec![211, b, i, x, d, sc, k]
        };
        xa_be_x64_st_vsib_matrix(al_wrap((n + 1)), if (xa_inst_size(ins, 0) == xa_enc_chunks_len(xa_enc_inst_raw(ins, 0, HashMap::new(), None), 0)) {
            bad
        } else {
            al_wrap((bad + 1))
        })
    }
}

/// Vector address selection (xa-be-x64-v-mem-addr) over vregs b (r13), i (r12), sp (rsp) and a spilled s: `(base idx
/// disp sc)` with the scratch-r11 load it emits, or nil when the address needs the slow path.
// local
fn xa_be_x64_st_vsib_addr(ob: Val, oo: Val, ext: Val) -> Val {
    let fr = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        HashMap::new(),
        -16,
        -24,
        -32,
        -40,
        48,
        48,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new()
    ];
    let vm = map_put(map_put(map_put(map_put(HashMap::new(), "s", 3), "sp", 2), "i", 1), "b", 0);
    let lm = map_put(map_put(map_put(map_put(HashMap::new(), 3, vec![sym("gc-slot"), 2]), 2, "rsp"), 1, "r12"), 0, "r13");
    let ad = xa_be_x64_v_mem_addr(ob, oo, ext, lm, vm, fr, vec![None, None, xa_cmod_new()]);
    if ad.is_none() {
        None
    } else {
        vec![nth(0, ad), nth(1, ad), nth(2, ad), nth(3, ad), nth(0, nth(4, ad))]
    }
}

/// AIR fixture for the vector offset fold (xa-be-x64-vsib-fold-fn): o and p fold into their vector uses, q keeps a
/// non-vector use and r is returned, so both stay.
// local
fn xa_be_x64_st_vsib_fold_src() -> Val {
    "(air-module vf\n     (func vf ((b val) (x i64) (y i64)) -> (i64)\n       (attrs (effects read write) (caps))\n       (block entry ((b val) (x i64) (y i64))\n         (= (o i64) (l.add x (i 24)))\n         (= (p i64) (l.sub x (i 8)))\n         (= (q i64) (l.add (i 16) y))\n         (= (r i64) (l.add y (i 8)))\n         (= (v (v f64 2)) (v.load (type (v f64 2)) b o))\n         (v.store (type (v f64 2)) b p v)\n         (= (w (v f64 2)) (v.load (type (v f64 2)) b q))\n         (= (z i64) (l.add r q))\n         (ret z))))"
}

/// Selftest of the SIB vector moves 210 / 211: golden encodings, the size table over the whole encoding matrix, MIR
/// checker rejections (rsp index, kind, scale), address selection (swap, spill, displacement limits) and the fold.
pub fn xa_be_x64_vsib_selftest() -> Val {
    let pr = xa_air_parse_str(xa_be_x64_st_vsib_fold_src());
    let fn0 = (if al_truthy(&(head(pr))) { head(xa_air_mod_funcs(tail(pr))) } else { None });
    let fn1 = (if fn0.is_none() { None } else { xa_be_x64_vsib_fold_fn(fn0) });
    let ins1 = (if fn1.is_none() { None } else { xa_air_blk_insts(xa_air_fn_blocks(fn1)[0]) });
    let vt1 = (if fn1.is_none() { None } else { xa_air_fn_valtbl(fn1) });
    if (al_truthy(&(xa_be_x64_st_vsib_golden_ok(xa_be_x64_st_vsib_golden()))) &&
        (xa_be_x64_st_vsib_matrix(0, 0) == 0) &&
        (!((xa_be_x64_chk_one_inst(vec![210, 0, 8, 4, 0, 0, 0], 0, None)).is_none())) &&
        (!((xa_be_x64_chk_one_inst(vec![211, 8, 4, 0, 0, 0, 1], 0, None)).is_none())) &&
        (!((xa_be_x64_chk_one_inst(vec![210, 0, 8, 1, 0, 0, 4], 0, None)).is_none())) &&
        (!((xa_be_x64_chk_one_inst(vec![211, 8, 1, 0, 0, 4, 0], 0, None)).is_none())) &&
        (xa_be_x64_st_vsib_addr(vec![sym("var"), "b"], vec![sym("var"), "i"], None) == vec![13, 12, 0, 0, None]) &&
        (xa_be_x64_st_vsib_addr(vec![sym("var"), "b"], vec![sym("var"), "i"], vec![vec![sym("imm-i"), -129]]) == vec![13, 12, -129, 0, None]) &&
        (xa_be_x64_st_vsib_addr(vec![sym("var"), "b"], vec![sym("var"), "sp"], None) == vec![4, 13, 0, 0, None]) &&
        (xa_be_x64_st_vsib_addr(vec![sym("var"), "s"], vec![sym("var"), "i"], vec![vec![sym("imm-i"), 8]]) == vec![11, 12, 8, 0, vec![vec![2, 11, 5, -32]]]) &&
        (xa_be_x64_st_vsib_addr(vec![sym("var"), "b"], vec![sym("imm-i"), 4096], None) == vec![13, -1, 4096, 0, None]) &&
        (xa_be_x64_st_vsib_addr(vec![sym("var"), "b"], vec![sym("imm-i"), 4294967296], None)).is_none() &&
        (xa_be_x64_st_vsib_addr(vec![sym("var"), "b"], vec![sym("var"), "i"], vec![vec![sym("imm-i"), 2147483648]])).is_none() &&
        (xa_be_x64_st_vsib_addr(vec![sym("var"), "s"], vec![sym("var"), "s"], None)).is_none() &&
        (!ins1.is_none()) &&
        (ins1.len() == 6) &&
        (tail(xa_air_inst_args(ins1[2])) == vec![vec![sym("var"), "b"], vec![sym("var"), "x"], vec![sym("imm-i"), 24]]) &&
        (tail(xa_air_inst_args(ins1[3])) == vec![vec![sym("var"), "b"], vec![sym("var"), "x"], vec![sym("var"), "v"], vec![sym("imm-i"), -8]]) &&
        (tail(xa_air_inst_args(ins1[4])) == vec![vec![sym("var"), "b"], vec![sym("var"), "q"]]) &&
        (xa_air_v_val_entry("o", vt1)).is_none() &&
        (nth(4, xa_air_v_val_entry("z", vt1)) == 5)) {
        true
    } else {
        panic!("{}", "x64 selftest: SIB vector move (210 / 211) encoding, selection or offset fold regression");
    }
}

/// AIR fixture of the 256-bit `f64` lowerings the dual-width loop vectorizer emits: loads, broadcasts of a parameter and
/// of an immediate, `v.sub`, `v.div`, `v.sqrt`, `v.mul`, a store, `v.zeroupper`, and the `avx2-fma` CPU select.
// local
fn xa_be_x64_st_avx2_src() -> Val {
    "(air-module avx2_ops (attrs privileged)\n     (func t_v4 ((p ptr) (k f64)) -> (i64)\n       (attrs (effects read write sync) noguard)\n       (block b0 ((p ptr) (k f64))\n         (= (h b1) (l.cpu.has (sym avx2-fma)))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p (i 0)))\n         (= (b (vec f64 4)) (v.load (type (vec f64 4)) p (i 32)))\n         (= (c (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (d (vec f64 4)) (v.broadcast (type (vec f64 4)) (f 0.5)))\n         (= (e (vec f64 4)) (v.sub a b))\n         (= (f (vec f64 4)) (v.div e c))\n         (= (g (vec f64 4)) (v.sqrt f))\n         (= (q (vec f64 4)) (v.mul g d))\n         (v.store (type (vec f64 4)) p (i 64) q)\n         (v.zeroupper)\n         (= (r i64) (l.zext (type i64) h))\n         (ret r))))"
}

/// True when some IR list of `irs` contains opcode `op`.
// local
fn xa_be_x64_st_irs_op_p(irs: Val, op: i64) -> Val {
    if irs.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_ir_has_op_p(head(irs), op))) {
        true
    } else {
        xa_be_x64_st_irs_op_p(tail(irs), op)
    }
}

/// True when IR list `ir` loads the cached `rt_has_avx2_fma` flag into a GPR (`(16 r "rt_has_avx2_fma")`).
// local
fn xa_be_x64_st_avx2_flag_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && (head(head(ir)) == 16) && (nth(2, head(ir)) == "rt_has_avx2_fma")) {
        true
    } else {
        xa_be_x64_st_avx2_flag_p(tail(ir))
    }
}

/// Golden encodings `(ins . hex)` of the 256-bit `vsubpd` / `vdivpd` (VEX.256 66 0F 5C / 5E) and `vsqrtpd` (51) forms,
/// low and high registers (VEX ~R / ~X / ~B), each equal to the GNU as encoding of the same instruction.
// local
fn xa_be_x64_st_avx2_golden() -> Val {
    vec![
        cons(vec![212, 0, 1, 2], "c4e1755cc2"),
        cons(vec![212, 8, 9, 10], "c441355cc2"),
        cons(vec![213, 15, 0, 15], "c4417d5eff"),
        cons(vec![213, 3, 12, 4], "c4e11d5edc"),
        cons(vec![214, 0, 1], "c4e17d51c1"),
        cons(vec![214, 12, 9], "c4417d51e1"),
        cons(vec![214, 2, 15], "c4c17d51d7")
    ]
}

/// The loop self-test fixtures of xa-air-opt-lv-st-ms-src after the loop pass (dual-width `f64` rewrites), or nil.
// local
fn xa_be_x64_st_avx2_loop_mod() -> Val {
    let pr = xa_air_parse_str(concat("(air-module lv_st (attrs privileged)\n", concat(xa_air_opt_lv_st_ms_src(), ")\n")));
    if al_truthy(&(head(pr))) {
        xa_air_opt_loop_mod(tail(pr))
    } else {
        None
    }
}

/// Address forms (xa-be-x64-v-mem-form) of `(bg og b-var otag oimm d0)` cases and their expected forms: every form, a
/// spilled base and offset (the dual-width compile crash), an rsp pair, a non-variable spilled base and displacements
/// outside the signed 32-bit range.
// local
fn xa_be_x64_st_avx2_forms() -> Val {
    vec![
        cons(vec![0, -1, true, sym("imm-i"), 8, 0], sym("imm")),
        cons(vec![-1, -1, true, sym("imm-i"), 8, 0], sym("imm-r11")),
        cons(vec![-1, -1, None, sym("imm-i"), 8, 0], None),
        cons(vec![0, 1, true, sym("var"), None, 0], sym("sib")),
        cons(vec![0, 4, true, sym("var"), None, 0], sym("sib-swap")),
        cons(vec![4, 4, true, sym("var"), None, 0], None),
        cons(vec![-1, 1, true, sym("var"), None, 0], sym("b11")),
        cons(vec![-1, 4, true, sym("var"), None, 0], sym("b11-swap")),
        cons(vec![-1, 1, None, sym("var"), None, 0], None),
        cons(vec![0, -1, true, sym("var"), None, 0], sym("o11")),
        cons(vec![-1, -1, true, sym("var"), None, 0], None),
        cons(vec![0, 1, true, sym("var"), None, 2147483648], None),
        cons(vec![0, -1, true, sym("imm-i"), 2147483648, 0], None),
        cons(vec![0, 1, true, sym("imm-f"), None, 0], None)
    ]
}

/// True when every case of `cs` (xa-be-x64-st-avx2-forms) gets its expected address form.
// local
fn xa_be_x64_st_avx2_forms_ok(cs: Val) -> Val {
    if cs.is_none() {
        true
    } else if al_truthy(&({
        let a = head(head(cs));
        al_eq(xa_be_x64_v_mem_form(nth(0, a), nth(1, a), nth(2, a), nth(3, a), nth(4, a), nth(5, a)), tail(head(cs)))
    })) {
        xa_be_x64_st_avx2_forms_ok(tail(cs))
    } else {
        None
    }
}

/// AIR fixture for the synthetic-allocation checks of xa-be-x64-st-avx2-unlowered: a 256-bit load, `f64` broadcast, add
/// and store, a 128-bit load and a 256-bit `i64` broadcast.
// local
fn xa_be_x64_st_avx2_alloc_src() -> Val {
    "(air-module avx2_alloc (attrs privileged)\n     (func t_al ((p ptr) (q ptr) (o i64) (k f64)) -> ()\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (q ptr) (o i64) (k f64))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p o))\n         (= (b (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (c (vec f64 4)) (v.add a b))\n         (v.store (type (vec f64 4)) q o c)\n         (= (h (vec f64 2)) (v.load (type (vec f64 2)) p o))\n         (= (n (vec f64 4)) (v.min a c))\n         (= (m (vec i64 4)) (v.broadcast (type (vec i64 4)) o))\n         (= (g (vec i8 32)) (v.broadcast (type (vec i8 32)) o))\n         (= (e (vec f32 8)) (v.broadcast (type (vec f32 8)) (f 1.5)))\n         (ret))))"
}

/// Name -> vreg id map giving the names of `ns` the ids i, i + 1, ... in order.
// local
fn xa_be_x64_st_avx2_vmap(ns: Val, i: i64, m: Val) -> Val {
    if ns.is_none() {
        m
    } else {
        xa_be_x64_st_avx2_vmap(tail(ns), al_wrap((i + 1)), map_put(m, head(ns), i))
    }
}

/// Location map (vreg id -> location) of the fixture's values p q o k a b c h n m g e (ids 0..11) from `locs`, nil
/// entries left unallocated.
// local
fn xa_be_x64_st_avx2_locs(locs: Val, i: i64, m: Val) -> Val {
    if locs.is_none() {
        m
    } else if head(locs).is_none() {
        xa_be_x64_st_avx2_locs(tail(locs), al_wrap((i + 1)), m)
    } else {
        xa_be_x64_st_avx2_locs(tail(locs), al_wrap((i + 1)), map_put(m, i, head(locs)))
    }
}

/// Which fixture instructions (indexes 0..8) xa-be-x64-wide-inst-bad-p reports under the locations `locs`, as a list
/// of booleans.
// local
fn xa_be_x64_st_avx2_bad(insts: Val, valtbl: Val, vmap: Val, locs: Val) -> Val {
    xa_be_x64_st_avx2_bad_go(insts, valtbl, vmap, xa_be_x64_st_avx2_locs(locs, 0, HashMap::new()), 8, None)
}

/// Reports of fixture instructions 0..k under the location map `lm`, consed onto `acc` in index order.
// local
fn xa_be_x64_st_avx2_bad_go(insts: Val, valtbl: Val, vmap: Val, lm: Val, k: i64, acc: Val) -> Val {
    if (k < 0) {
        acc
    } else {
        xa_be_x64_st_avx2_bad_go(insts, valtbl, vmap, lm, al_wrap((k - 1)), cons(xa_be_x64_wide_inst_bad_p(al_vec_ref(insts, k), valtbl, vmap, lm), acc))
    }
}

/// Synthetic-allocation checks of the AVX2 dual-width fallback test (xa-be-x64-wide-inst-bad-p): with everything in
/// registers only the 256-bit min (no dual-width arm emits one) and the `f32` splat of a literal are reported; a load
/// whose base and offset both sit in stack slots is reported while one spilled address operand (loaded into r11) is
/// not; an `i64` splat lowers from a register or a slot (through r11) but a `u8` splat only from a register; a spilled
/// 256-bit result or operand and an unallocated stored value are reported; a 128-bit load never is. Returns the
/// failure list.
// local
fn xa_be_x64_st_avx2_unlowered() -> Val {
    let pr = xa_air_parse_str(xa_be_x64_st_avx2_alloc_src());
    let fn_ = (if al_truthy(&(head(pr))) { head(xa_air_mod_funcs(tail(pr))) } else { None });
    let insts = (if fn_.is_none() { None } else { xa_air_blk_insts(xa_air_fn_blocks(fn_)[0]) });
    let vt = (if fn_.is_none() { None } else { xa_air_fn_valtbl(fn_) });
    let vm = xa_be_x64_st_avx2_vmap(vec!["p", "q", "o", "k", "a", "b", "c", "h", "n", "m", "g", "e"], 0, HashMap::new());
    let rs = vec!["rdi", "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"];
    let sl0 = vec![sym("raw-slot"), 0];
    let sl1 = vec![sym("raw-slot"), 1];
    let sl2 = vec![sym("raw-slot"), 2, sym("simd")];
    if insts.is_none() {
        vec![sym("avx2-alloc-parse")]
    } else {
        let __th_1 = None;
        let __th_2 = cons(
            if al_truthy(&(xa_be_x64_st_avx2_forms_ok(xa_be_x64_st_avx2_forms()))) {
                None
            } else {
                vec![sym("avx2-mem-forms")]
            },
            __th_1
        );
        let __th_3 = cons(
            if (xa_be_x64_st_avx2_bad(insts, vt, vm, rs) == vec![None, None, None, None, None, true, None, None, true]) {
                None
            } else {
                vec![sym("avx2-alloc-regs")]
            },
            __th_2
        );
        let __th_4 = cons(
            if (xa_be_x64_st_avx2_bad(insts, vt, vm, vec![sl0, "rsi", sl1, "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]) == vec![true, None, None, None, None, true, None, true, true]) {
                None
            } else {
                vec![sym("avx2-alloc-both-spilled")]
            },
            __th_3
        );
        let __th_5 = cons(
            if (xa_be_x64_st_avx2_bad(insts, vt, vm, vec![sl0, "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]) == vec![None, None, None, None, None, true, None, None, true]) {
                None
            } else {
                vec![sym("avx2-alloc-base-spilled")]
            },
            __th_4
        );
        cons(
            if (xa_be_x64_st_avx2_bad(insts, vt, vm, vec!["rdi", "rsi", "rdx", "xmm0", sl2, "xmm2", None, "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]) == vec![true, None, true, true, None, true, None, None, true]) {
                None
            } else {
                vec![sym("avx2-alloc-vector-spilled")]
            },
            __th_5
        )
    }
}

/// AVX2 dual-width regression checks (part of xa-be-x64-simd-selftest): golden 212 / 213 / 214 encodings, the checked
/// 256-bit lowering of every op the vectorizer emits (the `avx2-fma` select as one flag load), the fallback test on
/// synthetic allocations (xa-be-x64-st-avx2-unlowered), and a vectorized dual-width loop module that keeps its 256-bit
/// arm under the full allocator and, under the fast allocator (no spill-free proof), compiles with every select sent to
/// its 128-bit arm. Returns the failure list (nil when all pass).
pub fn xa_be_x64_avx2_dual_selftest() -> Val {
    let pr = xa_air_parse_str(xa_be_x64_st_avx2_src());
    let res = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod_full_opts(tail(pr), HashMap::new(), xa_cmod_new(), None, true, true, true)
    } else {
        xa_air_err("parse")
    };
    let ir = (if al_truthy(&(xa_air_err_p(res))) { None } else { nth(0, nth(0, tail(res))) });
    let lm = xa_be_x64_st_avx2_loop_mod();
    let full = if lm.is_none() {
        xa_air_err("loop")
    } else {
        xa_be_x64_compile_mod_full_opts(lm, HashMap::new(), xa_cmod_new(), None, true, true, true)
    };
    let fast = if lm.is_none() {
        xa_air_err("loop")
    } else {
        xa_be_x64_compile_mod_full_opts(lm, HashMap::new(), xa_cmod_new(), true, true, true, true)
    };
    let firs = (if al_truthy(&(xa_air_err_p(full))) { None } else { nth(0, tail(full)) });
    let sirs = (if al_truthy(&(xa_air_err_p(fast))) { None } else { nth(0, tail(fast)) });
    let __th_1 = xa_be_x64_st_avx2_unlowered();
    let __th_2 = cons(
        if al_truthy(&(xa_be_x64_st_vsib_golden_ok(xa_be_x64_st_avx2_golden()))) {
            None
        } else {
            vec![sym("avx2-golden")]
        },
        __th_1
    );
    let __th_3 = cons(
        (if al_truthy(&(xa_air_err_p(res))) { vec![sym("avx2-ops"), tail(res)] } else { None }),
        __th_2
    );
    let __th_4 = cons(
        if (al_truthy(&(xa_be_x64_ir_has_op_p(ir, 212))) &&
                al_truthy(&(xa_be_x64_ir_has_op_p(ir, 213))) &&
                al_truthy(&(xa_be_x64_ir_has_op_p(ir, 214))) &&
                al_truthy(&(xa_be_x64_ir_has_op_p(ir, 165))) &&
                al_truthy(&(xa_be_x64_ir_has_op_p(ir, 109))) &&
                al_truthy(&(xa_be_x64_ir_has_op_p(ir, 105))) &&
                al_truthy(&(xa_be_x64_st_avx2_flag_p(ir)))) {
            None
        } else {
            vec![sym("avx2-lowering"), ir]
        },
        __th_3
    );
    let __th_5 = cons(
        (if al_truthy(&(xa_air_err_p(full))) { vec![sym("avx2-loop-full"), tail(full)] } else { None }),
        __th_4
    );
    let __th_6 = cons(
        (if al_truthy(&(xa_air_err_p(fast))) { vec![sym("avx2-loop-fast"), tail(fast)] } else { None }),
        __th_5
    );
    let __th_7 = cons(
        if (al_truthy(&(xa_be_x64_st_irs_op_p(firs, 105))) &&
                al_truthy(&(xa_be_x64_st_irs_op_p(firs, 108))) &&
                al_truthy(&(xa_be_x64_st_irs_op_p(firs, 109)))) {
            None
        } else {
            vec![sym("avx2-loop-ymm")]
        },
        __th_6
    );
    cons(
        if (sirs.is_none() ||
                al_truthy(&(xa_be_x64_st_irs_op_p(sirs, 105))) ||
                al_truthy(&(xa_be_x64_st_irs_op_p(sirs, 108))) ||
                al_truthy(&(xa_be_x64_st_irs_op_p(sirs, 109))) ||
                al_truthy(&(xa_be_x64_st_irs_op_p(sirs, 212)))) {
            vec![sym("avx2-loop-fast-strip")]
        } else {
            None
        },
        __th_7
    )
}

/// Verify x86-64 `raw-mv` / multi-return liveness and callee-saved remapping invariants: with `mv-ret-p = t` and zero
/// TC ops, `liveness-opt-r3` preserves `rdx`/`rcx`/`r8` defs before `ret` and `remap-callee-saved-ex` refuses to remap
/// `rbx` onto a live `r8` return value (while `mv-ret-p = nil` drops/remaps them, keeping the check non-vacuous).
pub fn xa_be_x64_raw_mv_peep_selftest() -> Val {
    let lv_ir = vec![vec![0, "xfn_rmv_lv"], vec![4, 0, 8], vec![4, 2, 16], vec![4, 1, 24], vec![4, 8, 32], vec![21]];
    let lv_mv = xa_be_x64_liveness_opt_r3(lv_ir, None, None, None, None, true);
    let lv_sv = xa_be_x64_liveness_opt_r3(lv_ir, None, None, None, None, None);
    let fr_cs = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        1,
        None,
        vec![cons("rbx", -16)],
        HashMap::new(),
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new()
    ];
    let rcs_ir = vec![
        vec![0, "xfn_rmv_rcs"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 8],
        vec![3, 5, -16, 3],
        vec![4, 8, 7],
        vec![4, 10, 1],
        vec![4, 9, 2],
        vec![4, 0, 3],
        vec![4, 1, 4],
        vec![4, 2, 5],
        vec![1, 3, 7],
        vec![23, 0, 6],
        vec![23, 0, 7],
        vec![23, 0, 9],
        vec![23, 0, 10],
        vec![23, 1, 2],
        vec![23, 0, 1],
        vec![23, 0, 2],
        vec![1, 2, 3],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let rcs_mv = xa_be_x64_remap_callee_saved_ex(rcs_ir, fr_cs, None, None, None, true);
    let rcs_sv = xa_be_x64_remap_callee_saved_ex(rcs_ir, fr_cs, None, None, None, None);
    let pp_k63 = xa_be_x64_post_peep_raw(
        vec![
            vec![0, "xfn_pp_k63"],
            vec![4, 0, 9223372036854775808i128],
            vec![28, 0, 0],
            vec![5, "s", 1],
            vec![4, 0, 222],
            vec![21],
            vec![0, 1],
            vec![4, 0, 111],
            vec![21]
        ]
    );
    let pp_k64 = xa_be_x64_post_peep_raw(
        vec![
            vec![0, "xfn_pp_k64"],
            vec![4, 0, 18446744073709551616i128],
            vec![28, 0, 0],
            vec![5, "e", 1],
            vec![4, 0, 222],
            vec![21],
            vec![0, 1],
            vec![4, 0, 111],
            vec![21]
        ]
    );
    let pp_pos = xa_be_x64_post_peep_raw(
        vec![
            vec![0, "xfn_pp_pos"],
            vec![4, 0, 42],
            vec![28, 0, 0],
            vec![5, "s", 1],
            vec![4, 0, 222],
            vec![21],
            vec![0, 1],
            vec![4, 0, 111],
            vec![21]
        ]
    );
    let ok = if al_truthy(&(xa_be_x64_ir_has_exact_op_p(lv_mv, vec![4, 2, 16]))) {
        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(lv_mv, vec![4, 1, 24]))) {
            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(lv_mv, vec![4, 8, 32]))) {
                if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(lv_sv, vec![4, 8, 32]))))) {
                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(rcs_mv, vec![3, 5, -16, 3]))) {
                        if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(rcs_mv, vec![1, 8, 7]))))) {
                            if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(rcs_sv, vec![3, 5, -16, 3]))))) {
                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(rcs_sv, vec![1, 8, 7]))) {
                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(pp_k63, vec![5, "s", 1]))) {
                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(pp_k64, vec![5, "e", 1]))) {
                                            (
                                                (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(pp_pos, vec![5, "s", 1]))))) &&
                                                (
                                                    al_eq(xa_be_x64_peep_static_jcc("e", vec![sym("test-rr"), 0, 0], vec![cons(0, 18446744073709551616i128)]), sym("taken")) &&
                                                    (xa_be_x64_rt_fixed_arity_1("rt_b_sys_random_bytes") == 1)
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
    } else {
        None
    };
    if al_truthy(&(ok)) {
        true
    } else {
        panic!("{}", "x64 raw-mv peephole/RCS selftest failed");
    }
}

/// Verify `xa-be-x64-drop-noop-tmpsave` drops closed no-op scratch brackets for unwritten GPRs while keeping writes,
/// post-bracket reads, upward-exposed block reads, below-gc-floor rbp escapes, and already-defined GPRs untouched.
pub fn xa_be_x64_noop_tmpsave_selftest() -> Val {
    let fr = vec![
        sym("x64-frame"),
        true,
        None,
        4,
        0,
        5,
        0,
        None,
        None,
        map_put(map_put(HashMap::new(), 1, -48), 0, -56),
        -80,
        -96,
        -112,
        -128,
        144,
        144,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new(),
        None,
        0,
        true
    ];
    let ir_pos = vec![
        vec![0, "xfn_nts_pos"],
        vec![14, 2, 5, -40],
        vec![3, 5, -96, 1],
        vec![148, 0, 2, 11, 0, 11],
        vec![2, 1, 5, -96],
        vec![21]
    ];
    let out_pos = xa_be_x64_drop_noop_tmpsave(ir_pos, fr, -1000000000, None);
    let ir_wr = vec![vec![0, "xfn_nts_wr"], vec![3, 5, -96, 1], vec![4, 1, 7], vec![2, 1, 5, -96], vec![21]];
    let out_wr = xa_be_x64_drop_noop_tmpsave(ir_wr, fr, -1000000000, None);
    let ir_rd = vec![
        vec![0, "xfn_nts_rd"],
        vec![3, 5, -96, 1],
        vec![148, 0, 2, 11, 0, 11],
        vec![2, 1, 5, -96],
        vec![2, 6, 5, -96],
        vec![21]
    ];
    let out_rd = xa_be_x64_drop_noop_tmpsave(ir_rd, fr, -1000000000, None);
    let ir_ue = vec![
        vec![0, "xfn_nts_ue"],
        vec![3, 5, -96, 1],
        vec![148, 0, 2, 11, 0, 11],
        vec![2, 1, 5, -96],
        vec![0, 1],
        vec![2, 6, 5, -96],
        vec![21]
    ];
    let out_ue = xa_be_x64_drop_noop_tmpsave(ir_ue, fr, -1000000000, None);
    let ir_esc = vec![
        vec![0, "xfn_nts_esc"],
        vec![14, 2, 5, -96],
        vec![3, 5, -96, 1],
        vec![148, 0, 2, 11, 0, 11],
        vec![2, 1, 5, -96],
        vec![21]
    ];
    let out_esc = xa_be_x64_drop_noop_tmpsave(ir_esc, fr, -1000000000, None);
    let ir_def = vec![
        vec![0, "xfn_nts_def"],
        vec![4, 1, 9],
        vec![3, 5, -96, 1],
        vec![148, 0, 2, 11, 0, 11],
        vec![2, 1, 5, -96],
        vec![21]
    ];
    let out_def = xa_be_x64_drop_noop_tmpsave(ir_def, fr, -1000000000, None);
    let ok = if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_pos, vec![3, 5, -96, 1]))))) {
        if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_pos, vec![2, 1, 5, -96]))))) {
            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_pos, vec![148, 0, 2, 11, 0, 11]))) {
                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_wr, vec![3, 5, -96, 1]))) {
                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_wr, vec![2, 1, 5, -96]))) {
                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_rd, vec![3, 5, -96, 1]))) {
                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_rd, vec![2, 1, 5, -96]))) {
                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_ue, vec![3, 5, -96, 1]))) {
                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_ue, vec![2, 1, 5, -96]))) {
                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_esc, vec![3, 5, -96, 1]))) {
                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_esc, vec![2, 1, 5, -96]))) {
                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_def, vec![3, 5, -96, 1]))) {
                                                    xa_be_x64_ir_has_exact_op_p(out_def, vec![2, 1, 5, -96])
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
        } else {
            None
        }
    } else {
        None
    };
    if (al_truthy(&(ok)) &&
        al_truthy(&(xa_be_x64_lv_setcc_ztest_selftest())) &&
        al_truthy(&(xa_be_x64_nosb2_imm_selftest()))) {
        true
    } else {
        panic!("{}", "x64 noop-tmpsave selftest failed");
    }
}

/// Verify `xa-be-x64-lv-rw-setcc` skips non-invertible parity `setp`+`cmove` without crashing and
/// `xa-be-x64-lv-ztest-scan` preserves `test r, r; je L` when target `L` reads RFLAGS.
pub fn xa_be_x64_lv_setcc_ztest_selftest() -> Val {
    let ir_setp = vec![
        vec![0, "xfn_setp_cmove"],
        vec![140, "p", 8],
        vec![141, 8],
        vec![28, 8, 8],
        vec![76, "e", 0, 1],
        vec![21]
    ];
    let out_setp = xa_be_x64_liveness_opt(ir_setp);
    let ir_zfl = vec![
        vec![0, "xfn_ztest_fl"],
        vec![4, 8, 0],
        vec![11, 0, 1],
        vec![28, 8, 8],
        vec![5, "e", 10],
        vec![4, 0, 99],
        vec![21],
        vec![0, 10],
        vec![76, "e", 0, 1],
        vec![21]
    ];
    let out_zfl = xa_be_x64_liveness_opt(ir_zfl);
    let ir_zok = vec![
        vec![0, "xfn_ztest_ok"],
        vec![4, 8, 0],
        vec![11, 0, 1],
        vec![28, 8, 8],
        vec![5, "e", 10],
        vec![4, 0, 99],
        vec![21],
        vec![0, 10],
        vec![4, 0, 7],
        vec![21]
    ];
    let out_zok = xa_be_x64_liveness_opt(ir_zok);
    if (al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_setp, vec![140, "p", 8]))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_setp, vec![76, "e", 0, 1]))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_zfl, vec![28, 8, 8]))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_zfl, vec![5, "e", 10]))) &&
        (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_zok, vec![28, 8, 8]))))) &&
        al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_zok, vec![7, 10])))) {
        true
    } else {
        panic!("{}", "x64 lv setcc-parity / ztest live-flags selftest failed");
    }
}

/// Verify `xa-be-x64-avx-exit-live` steps to the exact first backedge in a multi-backedge block and fails closed on mismatch.
pub fn xa_be_x64_avx_exit_live_selftest() -> Val {
    let rev = vec![
        vec![21],
        vec![5, "g", 9],
        vec![12, 7, 1],
        vec![4, 6, 0],
        vec![23, 0, 6],
        vec![5, "l", 9],
        vec![10, 3, 8000],
        vec![11, 3, 8]
    ];
    let l2b = map_put(HashMap::new(), 9, 0);
    let lim = vec![1; (1) as usize];
    let el = xa_be_x64_avx_exit_live(rev, 5, 1, vec![5, "l", 9], l2b, lim, 1);
    let mis = xa_be_x64_avx_exit_live(rev, 1, 1, vec![5, "l", 9], l2b, lim, 1);
    let neg = xa_be_x64_avx_exit_live(rev, -1, 1, vec![5, "l", 9], l2b, lim, 1);
    if ((!((el & 64) == 0)) && (!((el & 128) == 0)) && (mis == -1) && (neg == -1)) {
        true
    } else {
        panic!("{}", "x64 avx-exit-live selftest failed");
    }
}

/// Verify `xa-air-opt-no-sb2-mod` preserves instruction `facts`/`attrs` order on non-branch `l.eq sb 2` rewrites
/// (passing `xa-air-verify-str` round-trip) and `xa-be-x64-imm-op-p` rejects out-of-range BigInt `imm-i` literals.
pub fn xa_be_x64_nosb2_imm_selftest() -> Val {
    let src = concat("(air-module m_nosb2_st\n", "  (func f ((a val) (b val)) -> (val)\n", "    (block entry ((a val) (b val))\n", "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n", "      (= (c b1) (l.eq sb (i 2)) (attr k0 \"fix\"))\n", "      (= (r val) (l.select c a b))\n", "      (ret r))))");
    let pr = xa_air_parse_str(src);
    let m1 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { xa_air_opt_no_sb2_mod(tail(pr)) });
    let v1 = (if m1.is_none() { None } else { xa_air_verify_mod_opts(m1, None) });
    let v2 = (if m1.is_none() { None } else { xa_air_verify_str(xa_air_print_mod(m1)) });
    let ins0 = if m1.is_none() {
        None
    } else {
        xa_air_blk_insts(xa_air_fn_blocks(head(xa_air_mod_funcs(m1)))[0])[0]
    };
    let ok_sb = if (!ins0.is_none()) {
        if al_truthy(&(head(v1))) {
            if al_truthy(&(head(v2))) {
                if xa_air_inst_facts(ins0).is_none() {
                    xa_air_v_has_attr_p(xa_air_inst_attrs(ins0), "k0")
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
    let ok_imm = if al_truthy(&(xa_be_x64_imm_op_p(vec![sym("imm-i"), 42], HashMap::new()))) {
        if al_truthy(&(xa_be_x64_imm_op_p(vec![sym("imm-bool"), true], HashMap::new()))) {
            if al_truthy(&(xa_be_x64_imm_op_p(vec![sym("imm-nil")], HashMap::new()))) {
                (!(al_truthy(&(xa_be_x64_imm_op_p(vec![sym("imm-i"), 100000000000000000000i128], HashMap::new())))))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if (al_truthy(&(ok_sb)) && al_truthy(&(ok_imm))) {
        true
    } else {
        panic!("{}", "x64 nosb2 facts/attrs or imm-op bigint selftest failed");
    }
}

