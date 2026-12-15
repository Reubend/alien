# [Alien pure view (python) | 60 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Emit nil-fill (tagged 7) for all M counted GC slots [rbp-16 .. rbp-8*(M+1)] in one non-allocating block.
def xa_be_x64_tramp_nil_slots(idx, m, acc):
    if (idx >= m):
        return acc
    else:
        return xa_be_x64_tramp_nil_slots(al_wrap((idx + 1)), m, cons([142, 5, al_wrap((-16 - al_wrap((idx * 8)))), 7], acc))

# Save a list of TC offsets into [rbp + base-off - idx*8] onto reversed IR accumulator.
def xa_be_x64_tramp_save_tc(offs, idx, base_off, acc):
    if (offs is None):
        return acc
    else:
        tc_off = head(offs)
        slot_off = al_wrap((base_off - al_wrap((idx * 8))))
        __th_1 = acc
        __th_2 = cons([70, 11, tc_off], __th_1)
        __th_3 = cons([3, 5, slot_off, 11], __th_2)
        return xa_be_x64_tramp_save_tc(tail(offs), al_wrap((idx + 1)), base_off, __th_3)

# Restore a list of TC offsets from [rbp + base-off - idx*8] onto reversed IR accumulator.
def xa_be_x64_tramp_restore_tc(offs, idx, base_off, acc):
    if (offs is None):
        return acc
    else:
        tc_off = head(offs)
        slot_off = al_wrap((base_off - al_wrap((idx * 8))))
        __th_1 = acc
        __th_2 = cons([2, 11, 5, slot_off], __th_1)
        __th_3 = cons([71, tc_off, 11], __th_2)
        return xa_be_x64_tramp_restore_tc(tail(offs), al_wrap((idx + 1)), base_off, __th_3)

# Emit host gs: restoration sequence (restoring previous TC[70032] and host old_gs) using r10 = outer_c_rsp;
# skips wrgsbase / arch_prctl when old_gs == tc (already installed).
def xa_be_x64_tramp_emit_gs_restore(lprctl, ldone, acc):
    __th_1 = acc
    __th_2 = cons([2, 11, 10, 128], __th_1)
    __th_3 = cons([71, 70032, 11], __th_2)
    __th_4 = cons([2, 6, 10, 112], __th_3)
    __th_5 = cons([2, 11, 10, 120], __th_4)
    __th_6 = cons([22, 6, 11], __th_5)
    __th_7 = cons([5, "e", ldone], __th_6)
    __th_8 = cons([16, 11, "rt_has_fsgsbase"], __th_7)
    __th_9 = cons([10, 11, 0], __th_8)
    __th_10 = cons([5, "e", lprctl], __th_9)
    __th_11 = cons([178, 6], __th_10)
    __th_12 = cons([7, ldone], __th_11)
    __th_13 = cons([0, lprctl], __th_12)
    __th_14 = cons([4, 0, 158], __th_13)
    __th_15 = cons([4, 7, 4097], __th_14)
    __th_16 = cons([53], __th_15)
    return cons([0, ldone], __th_16)

# Save only the incoming C GPR argument registers (0..ngpr-1) into [rsp + 0..40].
def xa_be_x64_tramp_save_gprs(i, n, acc):
    if (i >= n):
        return acc
    else:
        reg = nth(i, [7, 6, 2, 1, 8, 9])
        return xa_be_x64_tramp_save_gprs(al_wrap((i + 1)), n, cons([3, 4, al_wrap((i * 8)), reg], acc))

# Save only the incoming C XMM argument registers (0..nfpr-1) into [rsp + 48..104].
def xa_be_x64_tramp_save_fprs(i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_x64_tramp_save_fprs(al_wrap((i + 1)), n, cons([96, 4, al_wrap((48 + al_wrap((i * 8)))), i], acc))

# Load marshaled Alien val arguments from GC slots [rbp - 16 - idx*8] into Alien SysV GPR arg registers (and gs:[512..] if >6 args).
def xa_be_x64_tramp_load_alien_args(idx, n, acc):
    if (idx >= n):
        if (n > 6):
            return cons([150, 200, al_wrap((n - 6))], acc)
        else:
            return acc
    else:
        slot_off = al_wrap((-16 - al_wrap((idx * 8))))
        if (idx < 6):
            reg = nth(idx, [7, 6, 2, 1, 8, 9])
            return xa_be_x64_tramp_load_alien_args(al_wrap((idx + 1)), n, cons([2, reg, 5, slot_off], acc))
        else:
            ex_off = al_wrap((512 + al_wrap((al_wrap((idx - 6)) * 8))))
            __th_1 = acc
            __th_2 = cons([2, 11, 5, slot_off], __th_1)
            __th_3 = cons([71, ex_off, 11], __th_2)
            return xa_be_x64_tramp_load_alien_args(al_wrap((idx + 1)), n, __th_3)

# Emit return-value unmarshaling from GC slot [rbp - 16] into C-side save slot [outer_c_rsp + 0],
# inlining the fixnum fast path for i64/int/u64/c-ptr returns.
def xa_be_x64_tramp_unmarshal_ret(ret_ty, outer_off, c_sym, acc):
    if al_equal(ret_ty, "void"):
        return acc
    elif (al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")):
        l_sl = (".Ltramp_ri64s_" + c_sym)
        l_dn = (".Ltramp_ri64d_" + c_sym)
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([1, 11, 7], __th_2)
        __th_4 = cons([4, 10, 7], __th_3)
        __th_5 = cons([28, 11, 10], __th_4)
        __th_6 = cons([5, "ne", l_sl], __th_5)
        __th_7 = cons([1, 0, 7], __th_6)
        __th_8 = cons([36, 0, 3], __th_7)
        __th_9 = cons([7, l_dn], __th_8)
        __th_10 = cons([0, l_sl], __th_9)
        __th_11 = cons([9, "rt_ffi_val_to_i64"], __th_10)
        __th_12 = cons([0, l_dn], __th_11)
        __th_13 = cons([2, 10, 5, outer_off], __th_12)
        return cons([3, 10, 0, 0], __th_13)
    elif (al_equal(ret_ty, "u64") or al_equal(ret_ty, "c-ptr")):
        l_sl = (".Ltramp_ru64s_" + c_sym)
        l_dn = (".Ltramp_ru64d_" + c_sym)
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([1, 11, 7], __th_2)
        __th_4 = cons([4, 10, 7], __th_3)
        __th_5 = cons([28, 11, 10], __th_4)
        __th_6 = cons([5, "ne", l_sl], __th_5)
        __th_7 = cons([10, 7, 0], __th_6)
        __th_8 = cons([5, "l", l_sl], __th_7)
        __th_9 = cons([1, 0, 7], __th_8)
        __th_10 = cons([36, 0, 3], __th_9)
        __th_11 = cons([7, l_dn], __th_10)
        __th_12 = cons([0, l_sl], __th_11)
        __th_13 = cons([9, "rt_ffi_val_to_u64"], __th_12)
        __th_14 = cons([0, l_dn], __th_13)
        __th_15 = cons([2, 10, 5, outer_off], __th_14)
        return cons([3, 10, 0, 0], __th_15)
    elif al_equal(ret_ty, "i32"):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_i32"], __th_2)
        __th_4 = cons([2, 10, 5, outer_off], __th_3)
        return cons([3, 10, 0, 0], __th_4)
    elif al_equal(ret_ty, "u32"):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_u32"], __th_2)
        __th_4 = cons([2, 10, 5, outer_off], __th_3)
        return cons([3, 10, 0, 0], __th_4)
    elif al_equal(ret_ty, "bool"):
        __th_1 = acc
        __th_2 = cons([2, 11, 5, -16], __th_1)
        __th_3 = cons([10, 11, 7], __th_2)
        __th_4 = cons([140, "ne", 0], __th_3)
        __th_5 = cons([141, 0], __th_4)
        __th_6 = cons([2, 10, 5, outer_off], __th_5)
        return cons([3, 10, 0, 0], __th_6)
    elif al_equal(ret_ty, "f64"):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_f64"], __th_2)
        __th_4 = cons([2, 10, 5, outer_off], __th_3)
        return cons([96, 10, 0, 0], __th_4)
    elif al_equal(ret_ty, "f32"):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_f64"], __th_2)
        __th_4 = cons([117, 0, 0], __th_3)
        __th_5 = cons([2, 10, 5, outer_off], __th_4)
        return cons([115, 10, 0, 0], __th_5)
    else:
        raise RuntimeError(("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: " + ret_ty))

# Emit SysV gs: x86-64 C-ABI export trampoline IR by delegating to the unified FFI v2 trampoline.
def xa_be_x64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, alien_fn_lbl):
    return xa_be_x64_emit_export_c_tramp_sysv_v2_err(xa_ffi_exp_c_sym(export_decl), (alien_fn_lbl if stringp(alien_fn_lbl) else str(xa_ffi_exp_alien_fn(export_decl))), xa_ffi_exp_params(export_decl), str(xa_ffi_exp_ret(export_decl)), None, xa_ffi_exp_on_error(export_decl))

# Emit x86-64 C-ABI export trampoline IR for one export-c declaration targeting resolved AIR label alien-fn-lbl.
def xa_be_x64_emit_export_c_tramp_lbl(export_decl, lib_pfx, alien_fn_lbl):
    return xa_be_x64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, alien_fn_lbl)

# Emit x86-64 C-ABI export trampoline IR for one export-c declaration per §§5.3-5.4.
def xa_be_x64_emit_export_c_tramp(export_decl, lib_pfx):
    return xa_be_x64_emit_export_c_tramp_lbl(export_decl, lib_pfx, str(xa_ffi_exp_alien_fn(export_decl)))

# Emit the 13 R2 ext-bytes C-ABI tail-jump wrappers with `--lib-prefix` applied.
def xa_be_x64_emit_eb_lifecycle_wrappers(pfx):
    return [
        [0, (pfx + "alien_ext_bytes_registry_init")],
        [7, "rt_lib_ext_bytes_registry_init"],
        [0, (pfx + "alien_ext_bytes_bind_registry")],
        [7, "rt_lib_ext_bytes_bind_registry"],
        [0, (pfx + "alien_ext_bytes_disable_host_reg")],
        [7, "rt_lib_ext_bytes_disable_host_reg"],
        [0, (pfx + "alien_ext_bytes_set_va_cap")],
        [7, "rt_lib_ext_bytes_set_va_cap"],
        [0, (pfx + "alien_ext_bytes_va_reserve")],
        [7, "rt_lib_ext_bytes_va_reserve"],
        [0, (pfx + "alien_ext_bytes_va_release")],
        [7, "rt_lib_ext_bytes_va_release"],
        [0, (pfx + "alien_ext_bytes_va_quarantine_raw")],
        [7, "rt_lib_ext_bytes_va_quarantine_raw"],
        [0, (pfx + "alien_ext_bytes_register")],
        [7, "rt_lib_ext_bytes_register"],
        [0, (pfx + "alien_ext_bytes_pin")],
        [7, "rt_lib_ext_bytes_pin"],
        [0, (pfx + "alien_ext_bytes_unpin")],
        [7, "rt_lib_ext_bytes_unpin"],
        [0, (pfx + "alien_ext_bytes_revoke")],
        [7, "rt_lib_ext_bytes_revoke"],
        [0, (pfx + "alien_ext_bytes_force_revoke_tag")],
        [7, "rt_lib_ext_bytes_force_revoke_tag"],
        [0, (pfx + "alien_ext_bytes_force_revoke_thread")],
        [7, "rt_lib_ext_bytes_force_revoke_thread"]
    ]

# Emit the 5 core C-ABI library lifecycle wrappers (plus 13 R2 ext-bytes wrappers when `eb-p`), `rt_lib_enter`, and `rt_lib_run_init_on_tc`.
def xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx, eb_p):
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    return xa_append_fast(
        (xa_be_x64_emit_eb_lifecycle_wrappers(pfx) if al_truthy(eb_p) else None),
        [
            [0, (pfx + "alien_abi_version")],
            [4, 0, 1],
            [21],
            [0, (pfx + "alien_lib_init")],
            [7, "rt_lib_init"],
            [0, (pfx + "alien_lib_thread_detach")],
            [7, "rt_lib_thread_detach"],
            [0, (pfx + "alien_lib_thread_trim")],
            [7, "rt_lib_thread_trim"],
            [0, (pfx + "alien_lib_shutdown")],
            [7, "rt_lib_shutdown"],
            [0, (pfx + "alien_last_error")],
            [7, "rt_lib_last_error"],
            [0, "rt_lib_enter"],
            [12, 4, 8],
            [16, 0, "rt_lib_init_state"],
            [10, 0, 1],
            [5, "ne", ".Lrt_lib_enter_slow"],
            [16, 7, "rt_lib_tc_key"],
            [9, "pthread_getspecific"],
            [28, 0, 0],
            [5, "e", ".Lrt_lib_enter_slow"],
            [0, ".Lrt_lib_enter_got"],
            [16, 11, "rt_has_fsgsbase"],
            [28, 11, 11],
            [5, "e", ".Lrt_lib_enter_prctl"],
            [177, 2],
            [22, 0, 2],
            [5, "e", ".Lrt_lib_enter_gs_done"],
            [178, 0],
            [0, ".Lrt_lib_enter_gs_done"],
            [11, 4, 8],
            [21],
            [0, ".Lrt_lib_enter_slow"],
            [9, "rt_lib_attach_tc_slow"],
            [28, 0, 0],
            [5, "ne", ".Lrt_lib_enter_got"],
            [163, 2, 2],
            [11, 4, 8],
            [21],
            [0, ".Lrt_lib_enter_prctl"],
            [1, 8, 0],
            [12, 4, 16],
            [4, 0, 158],
            [4, 7, 4100],
            [1, 6, 4],
            [53],
            [2, 2, 4, 0],
            [22, 8, 2],
            [5, "e", ".Lrt_lib_enter_prdone"],
            [4, 0, 158],
            [4, 7, 4097],
            [1, 6, 8],
            [53],
            [2, 2, 4, 0],
            [0, ".Lrt_lib_enter_prdone"],
            [1, 0, 8],
            [11, 4, 24],
            [21],
            [0, "rt_lib_run_init_on_tc"],
            [18, 3],
            [18, 5],
            [18, 12],
            [18, 13],
            [18, 14],
            [18, 15],
            [12, 4, 24],
            [3, 4, 8, 7],
            [16, 11, "rt_has_fsgsbase"],
            [10, 11, 0],
            [5, "e", ".Lrt_init_gs_prctl"],
            [177, 2],
            [3, 4, 0, 2],
            [178, 7],
            [7, ".Lrt_init_gs_done"],
            [0, ".Lrt_init_gs_prctl"],
            [4, 0, 158],
            [4, 7, 4100],
            [1, 6, 4],
            [53],
            [4, 0, 158],
            [4, 7, 4097],
            [2, 6, 4, 8],
            [53],
            [0, ".Lrt_init_gs_done"],
            [2, 2, 4, 0],
            [71, 70032, 2],
            [70, 12, 70016],
            [70, 13, 70024],
            [4, 3, 7],
            [4, 14, 7],
            [4, 15, 7],
            [1, 10, 4],
            [20, 0],
            [1, 5, 4],
            [20, 0],
            [12, 4, 16],
            [3, 5, -16, 10],
            [71, 344, 5],
            [71, 352, 4],
            [15, 11, ".Lrt_init_catch"],
            [71, 360, 11],
            [150, 320, 3],
            [9, "rt_lib_init_globals_on_tc"],
            [71, 70016, 12],
            [71, 70024, 13],
            [2, 10, 5, -16],
            [1, 4, 10],
            [4, 3, 0],
            [7, ".Lrt_init_restore_gs"],
            [0, ".Lrt_init_catch"],
            [4, 3, 7],
            [4, 14, 7],
            [4, 15, 7],
            [1, 7, 0],
            [9, "rt_ffi_set_last_err_val"],
            [4, 7, 0],
            [9, "rt_ffi_cleanup_unwind"],
            [71, 70016, 12],
            [71, 70024, 13],
            [2, 10, 5, -16],
            [1, 4, 10],
            [4, 3, -1],
            [0, ".Lrt_init_restore_gs"],
            [2, 6, 4, 0],
            [16, 11, "rt_has_fsgsbase"],
            [10, 11, 0],
            [5, "e", ".Lrt_init_rs_prctl"],
            [178, 6],
            [7, ".Lrt_init_done"],
            [0, ".Lrt_init_rs_prctl"],
            [4, 0, 158],
            [4, 7, 4097],
            [53],
            [0, ".Lrt_init_done"],
            [1, 0, 3],
            [11, 4, 24],
            [19, 15],
            [19, 14],
            [19, 13],
            [19, 12],
            [19, 5],
            [19, 3],
            [21]
        ]
    )

# Compatibility wrapper emitting all 18 x86-64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
def xa_be_x64_emit_lib_lifecycle_wrappers(lib_pfx):
    return xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx, True)

# Link a newly started standalone pthread's TC (`rbx`) into `rt_sa_thr_head` under `rt_sa_thr_lock`.
# local
def xa_be_x64_pthread_sa_link_ir():
    return [
        [3, 3, 70088, 4],
        [15, 11, "rt_sa_thr_lock"],
        [0, ".Lrt_thr_sa_lk1"],
        [4, 0, 1],
        [73, 11, 0, 0],
        [28, 0, 0],
        [5, "e", ".Lrt_thr_sa_in"],
        [75],
        [7, ".Lrt_thr_sa_lk1"],
        [0, ".Lrt_thr_sa_in"],
        [16, 10, "rt_sa_thr_head"],
        [3, 3, 70096, 10],
        [142, 3, 70104, 0],
        [28, 10, 10],
        [5, "e", ".Lrt_thr_sa_h1"],
        [3, 10, 70104, 3],
        [0, ".Lrt_thr_sa_h1"],
        [17, "rt_sa_thr_head", 3],
        [142, 11, 0, 0]
    ]

# Unlink an exiting standalone pthread's TC (`rbx`) from `rt_sa_thr_head` under `rt_sa_thr_lock`.
# local
def xa_be_x64_pthread_sa_unlink_ir():
    return [
        [15, 11, "rt_sa_thr_lock"],
        [0, ".Lrt_thr_sa_lk2"],
        [4, 0, 1],
        [73, 11, 0, 0],
        [28, 0, 0],
        [5, "e", ".Lrt_thr_sa_out"],
        [75],
        [7, ".Lrt_thr_sa_lk2"],
        [0, ".Lrt_thr_sa_out"],
        [2, 10, 3, 70104],
        [2, 9, 3, 70096],
        [28, 10, 10],
        [5, "e", ".Lrt_thr_sa_unh"],
        [3, 10, 70096, 9],
        [7, ".Lrt_thr_sa_unn"],
        [0, ".Lrt_thr_sa_unh"],
        [17, "rt_sa_thr_head", 9],
        [0, ".Lrt_thr_sa_unn"],
        [28, 9, 9],
        [5, "e", ".Lrt_thr_sa_done"],
        [3, 9, 70104, 10],
        [0, ".Lrt_thr_sa_done"],
        [142, 3, 70096, 0],
        [142, 3, 70104, 0],
        [142, 11, 0, 0]
    ]

# Emit SysV x86-64 pthread start trampoline (`rt_thr_pthread_start(void *desc)`), registering/unlinking the thread in
# `rt_sa_thr_head` when `sa-p` (standalone object with export-c/ffi-callback) so standalone `rt_lib_enter` finds actors.
def xa_be_x64_emit_pthread_start_tramp(sa_p):
    return xa_append_fast(
        [
            [0, "rt_thr_pthread_start"],
            [18, 3],
            [18, 5],
            [18, 12],
            [18, 13],
            [18, 14],
            [18, 15],
            [12, 4, 24],
            [3, 4, 8, 7],
            [2, 3, 7, 16],
            [3, 3, 0, 3],
            [2, 0, 7, 24],
            [3, 3, 70032, 0],
            [16, 11, "rt_has_fsgsbase"],
            [10, 11, 0],
            [5, "e", ".Lrt_thr_start_prctl"],
            [178, 3],
            [7, ".Lrt_thr_start_gs"],
            [0, ".Lrt_thr_start_prctl"],
            [4, 0, 158],
            [4, 7, 4097],
            [1, 6, 3],
            [53],
            [0, ".Lrt_thr_start_gs"],
            [70, 12, 16],
            [70, 13, 24],
            [70, 0, 504],
            [10, 0, 0],
            [5, "ne", ".Lrt_thr_start_slok"],
            [1, 0, 4],
            [12, 0, 262144],
            [71, 504, 0],
            [0, ".Lrt_thr_start_slok"]
        ],
        xa_append_fast(
            (xa_be_x64_pthread_sa_link_ir() if al_truthy(sa_p) else None),
            xa_append_fast(
                [
                    [2, 10, 4, 8],
                    [2, 0, 10, 0],
                    [2, 7, 10, 8],
                    [4, 5, 0],
                    [4, 3, 7],
                    [4, 14, 7],
                    [4, 15, 7],
                    [59, 0],
                    [70, 3, 0]
                ],
                xa_append_fast(
                    (xa_be_x64_pthread_sa_unlink_ir() if al_truthy(sa_p) else None),
                    [
                        [2, 6, 3, 70032],
                        [16, 11, "rt_has_fsgsbase"],
                        [10, 11, 0],
                        [5, "e", ".Lrt_thr_end_prctl"],
                        [178, 6],
                        [7, ".Lrt_thr_end_gs"],
                        [0, ".Lrt_thr_end_prctl"],
                        [4, 0, 158],
                        [4, 7, 4097],
                        [53],
                        [0, ".Lrt_thr_end_gs"],
                        [11, 4, 24],
                        [19, 15],
                        [19, 14],
                        [19, 13],
                        [19, 12],
                        [19, 5],
                        [19, 3],
                        [163, 0, 0],
                        [21]
                    ]
                )
            )
        )
    )

# Emit Linux tc-r15 pthread start trampoline (`rt_thr_pthread_start(void *desc)`): pins r15=tc with zero %gs,
# rdgsbase, wrgsbase, or arch_prctl touches and never scrubs r15=7.
def xa_be_x64_emit_pthread_start_tramp_r15(sa_p):
    return xa_append_fast(
        [
            [0, "rt_thr_pthread_start"],
            [18, 3],
            [18, 5],
            [18, 12],
            [18, 13],
            [18, 14],
            [18, 15],
            [12, 4, 24],
            [3, 4, 8, 7],
            [2, 15, 7, 16],
            [3, 15, 0, 15],
            [2, 0, 7, 24],
            [3, 15, 70032, 0],
            [70, 12, 16],
            [70, 13, 24],
            [70, 0, 504],
            [10, 0, 0],
            [5, "ne", ".Lrt_thr_start_slok"],
            [1, 0, 4],
            [12, 0, 262144],
            [71, 504, 0],
            [0, ".Lrt_thr_start_slok"]
        ],
        xa_append_fast(
            (cons([1, 3, 15], xa_be_x64_pthread_sa_link_ir()) if al_truthy(sa_p) else None),
            xa_append_fast(
                [[2, 10, 4, 8], [2, 0, 10, 0], [2, 7, 10, 8], [4, 5, 0], [4, 3, 7], [4, 14, 7], [59, 0]],
                xa_append_fast(
                    (cons([1, 3, 15], xa_be_x64_pthread_sa_unlink_ir()) if al_truthy(sa_p) else None),
                    [[11, 4, 24], [19, 15], [19, 14], [19, 13], [19, 12], [19, 5], [19, 3], [163, 0, 0], [21]]
                )
            )
        )
    )

# Emit tc-r15 internal `rt_lib_run_init_on_tc(rdi=tc) -> 0/-1` (shared by POSIX tc-r15 and Win64).
def xa_be_x64_emit_tc_r15_run_init():
    return [
        [0, "rt_lib_run_init_on_tc"],
        [18, 3],
        [18, 5],
        [18, 12],
        [18, 13],
        [18, 14],
        [18, 15],
        [12, 4, 8],
        [1, 5, 4],
        [1, 15, 7],
        [70, 12, 70016],
        [70, 13, 70024],
        [4, 3, 7],
        [4, 14, 7],
        [1, 10, 4],
        [4, 11, 0],
        [3, 4, 0, 11],
        [20, 0],
        [12, 4, 24],
        [3, 5, -16, 10],
        [71, 344, 5],
        [71, 352, 4],
        [15, 11, ".Lrt_init_catch"],
        [71, 360, 11],
        [150, 320, 3],
        [9, "rt_lib_init_globals_on_tc"],
        [71, 70016, 12],
        [71, 70024, 13],
        [2, 10, 5, -16],
        [1, 4, 10],
        [4, 0, 0],
        [7, ".Lrt_init_done"],
        [0, ".Lrt_init_catch"],
        [4, 3, 7],
        [4, 14, 7],
        [1, 7, 0],
        [9, "rt_ffi_set_last_err_val"],
        [4, 7, 0],
        [9, "rt_ffi_cleanup_unwind"],
        [71, 70016, 12],
        [71, 70024, 13],
        [2, 10, 5, -16],
        [1, 4, 10],
        [4, 0, -1],
        [0, ".Lrt_init_done"],
        [11, 4, 8],
        [19, 15],
        [19, 14],
        [19, 13],
        [19, 12],
        [19, 5],
        [19, 3],
        [21]
    ]

# Emit POSIX tc-r15 internal `rt_lib_enter` (inline rt_lib_init_state==1 -> pthread_getspecific fast path,
# tail-jumping to rt_lib_attach_tc_slow on miss; zero %gs/FSGSBASE/arch_prctl) and `rt_lib_run_init_on_tc`.
def xa_be_x64_emit_posix_r15_lib_helpers():
    return xa_append_fast(
        [
            [0, "rt_lib_enter"],
            [12, 4, 8],
            [16, 0, "rt_lib_init_state"],
            [10, 0, 1],
            [5, "ne", ".Lrt_lib_enter_slow"],
            [16, 7, "rt_lib_tc_key"],
            [9, "pthread_getspecific"],
            [28, 0, 0],
            [5, "e", ".Lrt_lib_enter_slow"],
            [11, 4, 8],
            [21],
            [0, ".Lrt_lib_enter_slow"],
            [11, 4, 8],
            [7, "rt_lib_attach_tc_slow"]
        ],
        xa_be_x64_emit_tc_r15_run_init()
    )

# Emit Win64 COFF internal `rt_lib_enter` (inline rt_lib_init_state==1 -> TlsGetValue(rcx) with 32B shadow space
# + 8B alignment, tail-jumping to rt_lib_attach_tc_slow on miss; called inside GetLastError/SetLastError) and
# `rt_lib_run_init_on_tc`.
def xa_be_x64_emit_win64_lib_helpers():
    return xa_append_fast(
        [
            [0, "rt_lib_enter"],
            [12, 4, 40],
            [16, 0, "rt_lib_init_state"],
            [10, 0, 1],
            [5, "ne", ".Lrt_lib_enter_slow"],
            [16, 1, "rt_lib_tc_key"],
            [9, "TlsGetValue"],
            [28, 0, 0],
            [5, "e", ".Lrt_lib_enter_slow"],
            [11, 4, 40],
            [21],
            [0, ".Lrt_lib_enter_slow"],
            [11, 4, 40],
            [7, "rt_lib_attach_tc_slow"]
        ],
        xa_be_x64_emit_tc_r15_run_init()
    )

# Emit SysV standalone `rt_lib_enter` stub: checks the main-thread stack anchor (`rt_sa_main_tc`/`rt_sa_main_sp_hi`)
# lock-free and falls back to live spawned threads in `rt_sa_thr_head` under `rt_sa_thr_lock`, returning `old_gs` in
# `rdx` and installing `gs: = tc` when needed (failing closed with 0 on foreign pthreads and before `main`).
def xa_be_x64_standalone_cb_enter_sysv_ir():
    return [
        [0, "rt_lib_enter"],
        [16, 0, "rt_sa_main_tc"],
        [10, 0, 0],
        [5, "e", ".Lrt_sa_enter_fail"],
        [16, 1, "rt_sa_main_sp_hi"],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_thr"],
        [2, 1, 0, 504],
        [12, 1, 65536],
        [5, "b", ".Lrt_sa_enter_ok"],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_ok"],
        [0, ".Lrt_sa_enter_thr"],
        [16, 0, "rt_sa_thr_head"],
        [28, 0, 0],
        [5, "e", ".Lrt_sa_enter_fail"],
        [15, 11, "rt_sa_thr_lock"],
        [0, ".Lrt_sa_enter_lk"],
        [4, 1, 1],
        [73, 11, 0, 1],
        [28, 1, 1],
        [5, "e", ".Lrt_sa_enter_scan"],
        [75],
        [7, ".Lrt_sa_enter_lk"],
        [0, ".Lrt_sa_enter_scan"],
        [16, 0, "rt_sa_thr_head"],
        [0, ".Lrt_sa_enter_lp"],
        [28, 0, 0],
        [5, "e", ".Lrt_sa_enter_unlk_fail"],
        [2, 1, 0, 70088],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_nxt"],
        [2, 1, 0, 504],
        [12, 1, 65536],
        [5, "b", ".Lrt_sa_enter_found"],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_found"],
        [0, ".Lrt_sa_enter_nxt"],
        [2, 0, 0, 70096],
        [7, ".Lrt_sa_enter_lp"],
        [0, ".Lrt_sa_enter_found"],
        [142, 11, 0, 0],
        [0, ".Lrt_sa_enter_ok"],
        [16, 11, "rt_has_fsgsbase"],
        [10, 11, 0],
        [5, "e", ".Lrt_sa_enter_prctl"],
        [177, 2],
        [22, 2, 0],
        [5, "e", ".Lrt_sa_enter_ret"],
        [178, 0],
        [0, ".Lrt_sa_enter_ret"],
        [21],
        [0, ".Lrt_sa_enter_prctl"],
        [1, 8, 0],
        [12, 4, 16],
        [4, 0, 158],
        [4, 7, 4100],
        [1, 6, 4],
        [53],
        [2, 2, 4, 0],
        [22, 2, 8],
        [5, "e", ".Lrt_sa_enter_prdone"],
        [4, 0, 158],
        [4, 7, 4097],
        [1, 6, 8],
        [53],
        [2, 2, 4, 0],
        [0, ".Lrt_sa_enter_prdone"],
        [1, 0, 8],
        [11, 4, 16],
        [21],
        [0, ".Lrt_sa_enter_unlk_fail"],
        [142, 11, 0, 0],
        [0, ".Lrt_sa_enter_fail"],
        [163, 0, 0],
        [163, 2, 2],
        [21]
    ]

# Emit tc-r15/Win64 standalone `rt_lib_enter` stub checking the registered main-thread stack range lock-free.
def xa_be_x64_standalone_cb_enter_tcr15_ir():
    return [
        [0, "rt_lib_enter"],
        [16, 0, "rt_sa_main_tc"],
        [10, 0, 0],
        [5, "e", ".Lrt_sa_enter_fail"],
        [16, 1, "rt_sa_main_sp_hi"],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_fail"],
        [2, 1, 0, 504],
        [12, 1, 65536],
        [5, "b", ".Lrt_sa_enter_ok"],
        [22, 4, 1],
        [5, "b", ".Lrt_sa_enter_fail"],
        [0, ".Lrt_sa_enter_ok"],
        [21],
        [0, ".Lrt_sa_enter_fail"],
        [4, 0, 0],
        [21]
    ]

# Return the x86-64 IR instructions that store the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and main rsp.
def xa_be_x64_sa_anchor_ins(tc_r15_p):
    if al_truthy(tc_r15_p):
        return [[17, "rt_sa_main_tc", 15], [17, "rt_sa_main_sp_hi", 4]]
    else:
        return [[70, 0, 0], [17, "rt_sa_main_tc", 0], [17, "rt_sa_main_sp_hi", 4]]

# Emit C-ABI main(argc, argv) wrapper for x86-64-linux --out-obj standalone (non---lib) executables.
def xa_be_x64_emit_x64_c_main(entry_fn_lbl, nursery_bytes):
    a0 = [
        [0, "main"],
        [18, 3],
        [18, 5],
        [18, 12],
        [18, 13],
        [18, 14],
        [18, 15],
        [12, 4, 40],
        [3, 4, 0, 7],
        [3, 4, 8, 6],
        [9, "rt_pal_init_fsgsbase"],
        [4, 7, 131072],
        [9, "rt_pal_mmap_anon_raw"],
        [10, 0, 0],
        [5, "le", ".Lx64_cmain_fail"],
        [3, 4, 24, 0],
        [3, 0, 0, 0],
        [16, 11, "rt_has_fsgsbase"],
        [10, 11, 0],
        [5, "e", ".Lx64_cmain_prctl"],
        [177, 2],
        [3, 4, 16, 2],
        [178, 0],
        [7, ".Lx64_cmain_gs_ok"],
        [0, ".Lx64_cmain_prctl"],
        [4, 0, 158],
        [4, 7, 4100],
        [1, 6, 4],
        [11, 6, 16],
        [53],
        [4, 0, 158],
        [4, 7, 4097],
        [2, 6, 4, 24],
        [53],
        [0, ".Lx64_cmain_gs_ok"],
        [2, 2, 4, 16],
        [71, 70032, 2],
        [1, 0, 4],
        [12, 0, 6291456],
        [71, 504, 0],
        [2, 7, 4, 0],
        [2, 6, 4, 8],
        [4, 2, nursery_bytes],
        [9, "rt_init_main_tc"],
        [70, 12, 70016],
        [70, 13, 70024],
        [4, 3, 7],
        [4, 14, 7],
        [4, 15, 7],
        [20, 0],
        [1, 5, 4],
        [20, 0],
        [9, "xa_init_program"]
    ]
    a1 = (
        xa_append_fast(a0, [[9, "rt_freeze_const_globals"], [9, entry_fn_lbl]])
        if (stringp(entry_fn_lbl) and (al_len(entry_fn_lbl) > 0))
        else xa_append_fast(a0, [[163, 0, 0]])
    )
    a2 = [
        [1, 11, 0],
        [31, 11, 7],
        [10, 11, 0],
        [5, "ne", ".Lx64_cmain_zret"],
        [36, 0, 3],
        [7, ".Lx64_cmain_ret"],
        [0, ".Lx64_cmain_zret"],
        [163, 0, 0],
        [0, ".Lx64_cmain_ret"],
        [1, 3, 0],
        [11, 4, 16],
        [2, 6, 4, 16],
        [16, 11, "rt_has_fsgsbase"],
        [10, 11, 0],
        [5, "e", ".Lx64_cmain_rs_prctl"],
        [178, 6],
        [7, ".Lx64_cmain_done"],
        [0, ".Lx64_cmain_rs_prctl"],
        [4, 0, 158],
        [4, 7, 4097],
        [53],
        [0, ".Lx64_cmain_done"],
        [1, 0, 3],
        [11, 4, 40],
        [19, 15],
        [19, 14],
        [19, 13],
        [19, 12],
        [19, 5],
        [19, 3],
        [21],
        [0, ".Lx64_cmain_fail"],
        [4, 0, 1],
        [11, 4, 40],
        [19, 15],
        [19, 14],
        [19, 13],
        [19, 12],
        [19, 5],
        [19, 3],
        [21]
    ]
    return xa_append_fast(a1, a2)

# Compile one AIR-L function to x86-64 IR with explicit RA target, target descriptor td, nogc set, and no-heap-regs context.
def xa_be_x64_compile_fn_td_nhr(fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, ra_tgt, td, nogc_fns, nhr_ctx):
    wide_site = xa_be_x64_wide_abi_site(fn)
    if (wide_site is None):
        return xa_be_x64_compile_fn_ra_sv_td_nhr(
            fn,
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
    else:
        return xa_air_err(("x64 SIMD: 256-bit vector crosses a function boundary as " + (wide_site + (" in " + str(xa_air_fn_name(fn))))))

# Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
def xa_be_x64_compile_fn_td_nogc(fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, ra_tgt, td, nogc_fns):
    return xa_be_x64_compile_fn_td_nhr(fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, ra_tgt, td, nogc_fns, sym("local"))

# Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
def xa_be_x64_compile_fn_td(fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, ra_tgt, td):
    return xa_be_x64_compile_fn_td_nogc(fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, ra_tgt, td, None)

# Extract FFI type string from a parameter entry (supporting (name . ty), (name ty), or bare ty).
def xa_be_x64_param_fty(p):
    if (not pairp(p)):
        return str(p)
    elif pairp(tail(p)):
        return str(head(tail(p)))
    else:
        return str(tail(p))

# Emit SysV FFI v2 argument marshaling (0..16 params: GPR 0..5 at [r10+gi*8], FPR 0..7 at [r10+48+fi*8],
# stack at [r10+208+so]), inlining the 61-bit/60-bit fixnum fast path for i64/int/u64/c-ptr arguments.
def xa_be_x64_tramp_marshal_args_sysv(params, idx, gi, fi, so, outer_off, c_sym, acc):
    if (params is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        gc_off = al_wrap((-16 - al_wrap((idx * 8))))
        is_fp = (al_equal(fty, "f64") or al_equal(fty, "f32"))
        in_stack = (al_bool((fi >= 8)) if al_truthy(is_fp) else al_bool((gi >= 6)))
        src_off = (al_wrap((208 + so)) if al_truthy(in_stack) else (al_wrap((48 + al_wrap((fi * 8)))) if al_truthy(is_fp) else al_wrap((gi * 8))))
        ngi = (gi if (al_truthy(is_fp) or al_truthy(in_stack)) else al_wrap((gi + 1)))
        nfi = (fi if ((not al_truthy(is_fp)) or al_truthy(in_stack)) else al_wrap((fi + 1)))
        nso = (al_wrap((so + 8)) if al_truthy(in_stack) else so)
        a0 = cons([2, 10, 5, outer_off], acc)
        if (al_equal(fty, "i64") or al_equal(fty, "int")):
            l_dn = (".Ltramp_ai64_" + (c_sym + ("_" + str(idx))))
            __th_1 = a0
            __th_2 = cons([2, 7, 10, src_off], __th_1)
            __th_3 = cons([1, 0, 7], __th_2)
            __th_4 = cons([34, 0, 3], __th_3)
            __th_5 = cons([1, 11, 0], __th_4)
            __th_6 = cons([36, 11, 3], __th_5)
            __th_7 = cons([22, 7, 11], __th_6)
            __th_8 = cons([5, "e", l_dn], __th_7)
            __th_9 = cons([9, "rt_ffi_i64_to_val"], __th_8)
            __th_10 = cons([0, l_dn], __th_9)
            __th_11 = cons([3, 5, gc_off, 0], __th_10)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_11)
        elif (al_equal(fty, "u64") or al_equal(fty, "c-ptr")):
            l_dn = (".Ltramp_au64_" + (c_sym + ("_" + str(idx))))
            __th_1 = a0
            __th_2 = cons([2, 7, 10, src_off], __th_1)
            __th_3 = cons([1, 11, 7], __th_2)
            __th_4 = cons([35, 11, 60], __th_3)
            __th_5 = cons([1, 0, 7], __th_4)
            __th_6 = cons([34, 0, 3], __th_5)
            __th_7 = cons([28, 11, 11], __th_6)
            __th_8 = cons([5, "e", l_dn], __th_7)
            __th_9 = cons([9, "rt_ffi_u64_to_val"], __th_8)
            __th_10 = cons([0, l_dn], __th_9)
            __th_11 = cons([3, 5, gc_off, 0], __th_10)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_11)
        elif al_equal(fty, "i32"):
            __th_1 = a0
            __th_2 = cons([2, 0, 10, src_off], __th_1)
            __th_3 = cons([145, 32, 0, 0], __th_2)
            __th_4 = cons([34, 0, 3], __th_3)
            __th_5 = cons([3, 5, gc_off, 0], __th_4)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_5)
        elif al_equal(fty, "u32"):
            __th_1 = a0
            __th_2 = cons([2, 0, 10, src_off], __th_1)
            __th_3 = cons([56, 0, 0], __th_2)
            __th_4 = cons([34, 0, 3], __th_3)
            __th_5 = cons([3, 5, gc_off, 0], __th_4)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_5)
        elif al_equal(fty, "bool"):
            __th_1 = a0
            __th_2 = cons([38, 0, 10, src_off], __th_1)
            __th_3 = cons([141, 0], __th_2)
            __th_4 = cons([10, 0, 0], __th_3)
            __th_5 = cons([4, 11, 7], __th_4)
            __th_6 = cons([16, 10, "rt_val_t"], __th_5)
            __th_7 = cons([76, "ne", 11, 10], __th_6)
            __th_8 = cons([3, 5, gc_off, 11], __th_7)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_8)
        elif al_equal(fty, "f64"):
            __th_1 = a0
            __th_2 = cons([95, 0, 10, src_off], __th_1)
            __th_3 = cons([9, "rt_ffi_box_f64"], __th_2)
            __th_4 = cons([3, 5, gc_off, 0], __th_3)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_4)
        elif al_equal(fty, "f32"):
            __th_1 = a0
            __th_2 = cons([114, 0, 10, src_off], __th_1)
            __th_3 = cons([116, 0, 0], __th_2)
            __th_4 = cons([9, "rt_ffi_box_f64"], __th_3)
            __th_5 = cons([3, 5, gc_off, 0], __th_4)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_5)
        elif al_equal(fty, "c-str"):
            __th_1 = a0
            __th_2 = cons([2, 7, 10, src_off], __th_1)
            __th_3 = cons([9, "rt_ffi_cstr_to_val"], __th_2)
            __th_4 = cons([3, 5, gc_off, 0], __th_3)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi, nfi, nso, outer_off, c_sym, __th_4)
        elif (al_equal(fty, "c-bytes") or al_equal(fty, "c-mut-bytes")):
            len_in_stk = al_bool((ngi >= 6))
            len_off = (al_wrap((208 + nso)) if al_truthy(len_in_stk) else al_wrap((ngi * 8)))
            ngi2 = (ngi if al_truthy(len_in_stk) else al_wrap((ngi + 1)))
            nso2 = (al_wrap((nso + 8)) if al_truthy(len_in_stk) else nso)
            rt_fn = ("rt_ffi_cmutbytes_to_val" if al_equal(fty, "c-mut-bytes") else "rt_ffi_cbytes_to_val")
            __th_1 = a0
            __th_2 = cons([2, 7, 10, src_off], __th_1)
            __th_3 = cons([2, 6, 10, len_off], __th_2)
            __th_4 = cons([9, rt_fn], __th_3)
            __th_5 = cons([3, 5, gc_off, 0], __th_4)
            return xa_be_x64_tramp_marshal_args_sysv(tail(params), al_wrap((idx + 1)), ngi2, nfi, nso2, outer_off, c_sym, __th_5)
        else:
            raise RuntimeError(("xa-be-x64-emit-export-c-tramp: unsupported FFI param type: " + fty))

# Compute Win64 trampoline saved-arg / stack-arg offset from outer_c_rsp for positional slot `slot`.
# local
def xa_be_x64_win64_slot_off(slot, is_fp):
    if (slot < 4):
        return al_wrap(((224 if al_truthy(is_fp) else 192) + al_wrap((slot * 8))))
    else:
        return al_wrap((368 + al_wrap((al_wrap((slot - 4)) * 8))))

# Emit Win64 FFI v2 argument marshaling tracking positional `slot` separately from GC slot `idx` (`c-bytes` uses 2 slots).
# local
def xa_be_x64_tramp_marshal_args_win64_at(params, idx, slot, outer_off, acc):
    if (params is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        gc_off = al_wrap((-16 - al_wrap((idx * 8))))
        is_fp = (al_equal(fty, "f64") or al_equal(fty, "f32"))
        src_off = xa_be_x64_win64_slot_off(slot, is_fp)
        a0 = cons([2, 10, 5, outer_off], acc)
        if (al_equal(fty, "i64") or al_equal(fty, "int")):
            __th_1 = a0
            __th_2 = cons([2, 7, 10, src_off], __th_1)
            __th_3 = cons([9, "rt_ffi_i64_to_val"], __th_2)
            __th_4 = cons([3, 5, gc_off, 0], __th_3)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_4)
        elif (al_equal(fty, "u64") or al_equal(fty, "c-ptr")):
            __th_1 = a0
            __th_2 = cons([2, 7, 10, src_off], __th_1)
            __th_3 = cons([9, "rt_ffi_u64_to_val"], __th_2)
            __th_4 = cons([3, 5, gc_off, 0], __th_3)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_4)
        elif al_equal(fty, "i32"):
            __th_1 = a0
            __th_2 = cons([2, 0, 10, src_off], __th_1)
            __th_3 = cons([145, 32, 0, 0], __th_2)
            __th_4 = cons([34, 0, 3], __th_3)
            __th_5 = cons([3, 5, gc_off, 0], __th_4)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_5)
        elif al_equal(fty, "u32"):
            __th_1 = a0
            __th_2 = cons([2, 0, 10, src_off], __th_1)
            __th_3 = cons([56, 0, 0], __th_2)
            __th_4 = cons([34, 0, 3], __th_3)
            __th_5 = cons([3, 5, gc_off, 0], __th_4)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_5)
        elif al_equal(fty, "bool"):
            __th_1 = a0
            __th_2 = cons([38, 0, 10, src_off], __th_1)
            __th_3 = cons([141, 0], __th_2)
            __th_4 = cons([10, 0, 0], __th_3)
            __th_5 = cons([4, 11, 7], __th_4)
            __th_6 = cons([16, 10, "rt_val_t"], __th_5)
            __th_7 = cons([76, "ne", 11, 10], __th_6)
            __th_8 = cons([3, 5, gc_off, 11], __th_7)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_8)
        elif al_equal(fty, "f64"):
            __th_1 = a0
            __th_2 = cons([95, 0, 10, src_off], __th_1)
            __th_3 = cons([9, "rt_ffi_box_f64"], __th_2)
            __th_4 = cons([3, 5, gc_off, 0], __th_3)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_4)
        elif al_equal(fty, "f32"):
            __th_1 = a0
            __th_2 = cons([114, 0, 10, src_off], __th_1)
            __th_3 = cons([116, 0, 0], __th_2)
            __th_4 = cons([9, "rt_ffi_box_f64"], __th_3)
            __th_5 = cons([3, 5, gc_off, 0], __th_4)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_5)
        elif al_equal(fty, "c-str"):
            __th_1 = a0
            __th_2 = cons([2, 7, 10, src_off], __th_1)
            __th_3 = cons([9, "rt_ffi_cstr_to_val"], __th_2)
            __th_4 = cons([3, 5, gc_off, 0], __th_3)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 1)), outer_off, __th_4)
        elif (al_equal(fty, "c-bytes") or al_equal(fty, "c-mut-bytes")):
            len_off = xa_be_x64_win64_slot_off(al_wrap((slot + 1)), None)
            rt_fn = ("rt_ffi_cmutbytes_to_val" if al_equal(fty, "c-mut-bytes") else "rt_ffi_cbytes_to_val")
            __th_1 = a0
            __th_2 = cons([2, 7, 10, src_off], __th_1)
            __th_3 = cons([2, 6, 10, len_off], __th_2)
            __th_4 = cons([9, rt_fn], __th_3)
            __th_5 = cons([3, 5, gc_off, 0], __th_4)
            return xa_be_x64_tramp_marshal_args_win64_at(tail(params), al_wrap((idx + 1)), al_wrap((slot + 2)), outer_off, __th_5)
        else:
            raise RuntimeError(("xa-be-x64-emit-export-c-tramp-win64: unsupported FFI param type: " + fty))

# Emit Win64 FFI v2 argument marshaling (0..16 params: slots 0..3 from [r10+192/224+slot*8], 4..15 from [r10+368+(slot-4)*8]).
def xa_be_x64_tramp_marshal_args_win64(params, idx, outer_off, acc):
    return xa_be_x64_tramp_marshal_args_win64_at(params, idx, idx, outer_off, acc)

# Emit Win64 return-value unmarshaling from GC slot [rbp - 16] into [outer_c_rsp + 192].
def xa_be_x64_tramp_unmarshal_ret_off(ret_ty, outer_off, dst_off, acc):
    if al_equal(ret_ty, "void"):
        return acc
    elif (al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_i64"], __th_2)
        __th_4 = cons([2, 10, 5, outer_off], __th_3)
        return cons([3, 10, dst_off, 0], __th_4)
    elif (al_equal(ret_ty, "u64") or al_equal(ret_ty, "c-ptr")):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_u64"], __th_2)
        __th_4 = cons([2, 10, 5, outer_off], __th_3)
        return cons([3, 10, dst_off, 0], __th_4)
    elif al_equal(ret_ty, "i32"):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_i32"], __th_2)
        __th_4 = cons([2, 10, 5, outer_off], __th_3)
        return cons([3, 10, dst_off, 0], __th_4)
    elif al_equal(ret_ty, "u32"):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_u32"], __th_2)
        __th_4 = cons([2, 10, 5, outer_off], __th_3)
        return cons([3, 10, dst_off, 0], __th_4)
    elif al_equal(ret_ty, "bool"):
        __th_1 = acc
        __th_2 = cons([2, 11, 5, -16], __th_1)
        __th_3 = cons([10, 11, 7], __th_2)
        __th_4 = cons([140, "ne", 0], __th_3)
        __th_5 = cons([141, 0], __th_4)
        __th_6 = cons([2, 10, 5, outer_off], __th_5)
        return cons([3, 10, dst_off, 0], __th_6)
    elif al_equal(ret_ty, "f64"):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_f64"], __th_2)
        __th_4 = cons([2, 10, 5, outer_off], __th_3)
        return cons([96, 10, dst_off, 0], __th_4)
    elif al_equal(ret_ty, "f32"):
        __th_1 = acc
        __th_2 = cons([2, 7, 5, -16], __th_1)
        __th_3 = cons([9, "rt_ffi_val_to_f64"], __th_2)
        __th_4 = cons([117, 0, 0], __th_3)
        __th_5 = cons([2, 10, 5, outer_off], __th_4)
        return cons([115, 10, dst_off, 0], __th_5)
    else:
        raise RuntimeError(("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: " + ret_ty))

# Emit Win64 movdqu saves for xmm6..xmm15 into [rsp + 32..176] onto reversed accumulator.
def xa_be_x64_win64_save_xmms(k, acc):
    if (k > 15):
        return acc
    else:
        return xa_be_x64_win64_save_xmms(al_wrap((k + 1)), cons([151, 4, al_wrap((32 + al_wrap((al_wrap((k - 6)) * 16)))), k], acc))

# Emit Win64 movdqu restores for xmm6..xmm15 from [rsp + 32..176] onto reversed accumulator.
def xa_be_x64_win64_restore_xmms(k, acc):
    if (k > 15):
        return acc
    else:
        return xa_be_x64_win64_restore_xmms(al_wrap((k + 1)), cons([81, k, 4, al_wrap((32 + al_wrap((al_wrap((k - 6)) * 16))))], acc))

# Emit the C-ABI error return sentinel into rax (plus xmm0=0 for f32/f64); on-err=0 keeps xor eax, eax byte-identical.
def xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, acc):
    fp_ret_p = (al_equal(ret_ty, "f64") or al_equal(ret_ty, "f32"))
    r0 = (
        cons([163, 0, 0], acc)
        if ((on_err is None) or al_equal(on_err, 0))
        else cons([4, 0, on_err], acc)
    )
    if al_truthy(fp_ret_p):
        return cons([168, 0, 0], r0)
    else:
        return r0

# Emit Win64 FFI v2 TC entry setup (4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0, else 15-slot
# reentrant path); reuses SEH-described [r10+256] strictly after SetLastError finishes as the fast/reentrant flag.
# local
def xa_be_x64_tramp_win64_entry_onto(c_sym, tc_offs, base_off, acc):
    l_reent_in = (".Ltramp_rin_" + c_sym)
    l_body = (".Ltramp_body_" + c_sym)
    l_catch_f = (".Ltramp_catf_" + c_sym)
    l_catch_r = (".Ltramp_catr_" + c_sym)
    l_clr_in = (".Ltramp_clrin_" + c_sym)
    __th_1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda __th_24:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda __th_25:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda __th_26:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda __th_27:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda __th_28:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda __th_29:
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                lambda __th_30:
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        lambda __th_31:
                                                                                                                                                                                                                                                            (lambda __th_32: cons([71, 70040, 0], __th_32))(cons([11, 0, 1], __th_31))
                                                                                                                                                                                                                                                    )(cons([142, 10, 256, 1], __th_30))
                                                                                                                                                                                                                                            )(cons([0, l_reent_in], __th_29))
                                                                                                                                                                                                                                    )(cons([7, l_body], __th_28))
                                                                                                                                                                                                                            )(cons([71, 208, 2], __th_27))
                                                                                                                                                                                                                    )(cons([3, 2, 24, 0], __th_26))
                                                                                                                                                                                                            )(cons([15, 0, "rt_bad_ret"], __th_25))
                                                                                                                                                                                                    )(cons([3, 2, 16, 4], __th_24))
                                                                                                                                                                                            )(cons([3, 2, 8, 5], __th_23))
                                                                                                                                                                                    )(cons([142, 2, 0, 0], __th_22))
                                                                                                                                                                            )(cons([14, 2, 15, 8704], __th_21))
                                                                                                                                                                    )(cons([71, 360, 11], __th_20))
                                                                                                                                                            )(cons([15, 11, l_catch_f], __th_19))
                                                                                                                                                    )(cons([71, 352, 4], __th_18))
                                                                                                                                            )(cons([71, 344, 5], __th_17))
                                                                                                                                    )(cons([3, 5, al_wrap((base_off - 96)), 11], __th_16))
                                                                                                                            )(cons([70, 11, 216], __th_15))
                                                                                                                    )(cons([3, 5, al_wrap((base_off - 80)), 11], __th_14))
                                                                                                            )(cons([70, 11, 65496], __th_13))
                                                                                                    )(cons([3, 5, al_wrap((base_off - 24)), 11], __th_12))
                                                                                            )(cons([70, 11, 504], __th_11))
                                                                                    )(cons([3, 5, al_wrap((base_off - 16)), 11], __th_10))
                                                                            )(cons([70, 11, 320], __th_9))
                                                                    )(cons([150, 70040, 1], __th_8))
                                                            )(cons([142, 10, 256, 0], __th_7))
                                                    )(cons([5, "ne", l_reent_in], __th_6))
                                            )(cons([25, 11, 1], __th_5))
                                    )(cons([70, 1, 70064], __th_4))
                            )(cons([25, 11, 0], __th_3))
                    )(cons([70, 11, 70072], __th_2))
            )(cons([70, 0, 70040], __th_1))
    )(acc)
    __th_2 = xa_be_x64_tramp_save_tc(tc_offs, 0, base_off, __th_1)
    __th_3 = cons([150, 63392, 0], __th_2)
    __th_4 = cons([150, 320, 3], __th_3)
    __th_5 = cons([150, 200, 0], __th_4)
    __th_6 = cons([150, 224, 0], __th_5)
    __th_7 = cons([71, 344, 5], __th_6)
    __th_8 = cons([71, 352, 4], __th_7)
    __th_9 = cons([15, 11, l_catch_r], __th_8)
    __th_10 = cons([71, 360, 11], __th_9)
    __th_11 = xa_be_x64_tramp_catch_barrier_onto(c_sym, __th_10)
    __th_12 = cons([0, l_body], __th_11)
    __th_13 = cons([70, 11, 70048], __th_12)
    __th_14 = cons([28, 11, 11], __th_13)
    __th_15 = cons([5, "e", l_clr_in], __th_14)
    __th_16 = cons([9, "rt_ffi_clear_last_err"], __th_15)
    return cons([0, l_clr_in], __th_16)

# Emit Win64 FFI v2 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
# local
def xa_be_x64_tramp_win64_exit_onto(c_sym, tc_offs, base_off, outer_off, acc):
    l_reent_ex = (".Ltramp_rex_" + c_sym)
    l_cln_f = (".Ltramp_clnf_" + c_sym)
    l_cln_r = (".Ltramp_clnr_" + c_sym)
    l_epi_ok = (".Ltramp_epok_" + c_sym)
    l_clr_ex = (".Ltramp_clrex_" + c_sym)
    __th_1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda __th_24:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda __th_25:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda __th_26:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda __th_27:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda __th_28:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda __th_29:
                                                                                                                                                                                                                                            (lambda __th_30: cons([0, l_cln_r], __th_30))(cons([9, "rt_ffi_cleanup_unwind"], __th_29))
                                                                                                                                                                                                                                    )(cons([5, "e", l_cln_r], __th_28))
                                                                                                                                                                                                                            )(cons([22, 11, 7], __th_27))
                                                                                                                                                                                                                    )(cons([70, 11, 70064], __th_26))
                                                                                                                                                                                                            )(cons([2, 7, 5, al_wrap((base_off - 112))], __th_25))
                                                                                                                                                                                                    )(cons([0, l_reent_ex], __th_24))
                                                                                                                                                                                            )(cons([7, l_epi_ok], __th_23))
                                                                                                                                                                                    )(cons([150, 70040, 0], __th_22))
                                                                                                                                                                            )(cons([71, 216, 11], __th_21))
                                                                                                                                                                    )(cons([2, 11, 5, al_wrap((base_off - 96))], __th_20))
                                                                                                                                                            )(cons([71, 65496, 11], __th_19))
                                                                                                                                                    )(cons([2, 11, 5, al_wrap((base_off - 80))], __th_18))
                                                                                                                                            )(cons([71, 504, 11], __th_17))
                                                                                                                                    )(cons([2, 11, 5, al_wrap((base_off - 24))], __th_16))
                                                                                                                            )(cons([71, 320, 11], __th_15))
                                                                                                                    )(cons([2, 11, 5, al_wrap((base_off - 16))], __th_14))
                                                                                                            )(cons([150, 224, 0], __th_13))
                                                                                                    )(cons([150, 200, 0], __th_12))
                                                                                            )(cons([150, 208, 0], __th_11))
                                                                                    )(cons([0, l_cln_f], __th_10))
                                                                            )(cons([9, "rt_ffi_cleanup_unwind"], __th_9))
                                                                    )(cons([163, 7, 7], __th_8))
                                                            )(cons([5, "e", l_cln_f], __th_7))
                                                    )(cons([28, 11, 11], __th_6))
                                            )(cons([70, 11, 70064], __th_5))
                                    )(cons([5, "ne", l_reent_ex], __th_4))
                            )(cons([28, 11, 11], __th_3))
                    )(cons([2, 11, 10, 256], __th_2))
            )(cons([2, 10, 5, outer_off], __th_1))
    )(acc)
    __th_2 = xa_be_x64_tramp_restore_tc(tc_offs, 0, base_off, __th_1)
    __th_3 = cons([70, 11, 70040], __th_2)
    __th_4 = cons([12, 11, 1], __th_3)
    __th_5 = cons([71, 70040, 11], __th_4)
    __th_6 = cons([0, l_epi_ok], __th_5)
    __th_7 = cons([70, 11, 70048], __th_6)
    __th_8 = cons([28, 11, 11], __th_7)
    __th_9 = cons([5, "e", l_clr_ex], __th_8)
    __th_10 = cons([9, "rt_ffi_clear_last_err"], __th_9)
    __th_11 = cons([0, l_clr_ex], __th_10)
    __th_12 = cons([71, 70016, 12], __th_11)
    __th_13 = cons([71, 70024, 13], __th_12)
    return cons([2, 10, 5, outer_off], __th_13)

# Emit Win64 FFI v2 nogc fast and reentrant catch handlers (2-root: scrub rbx, r14; never touch r15).
# local
def xa_be_x64_tramp_win64_catch_onto(c_sym, tc_offs, base_off, outer_off, acc):
    l_catch_f = (".Ltramp_catf_" + c_sym)
    l_catch_r = (".Ltramp_catr_" + c_sym)
    l_epi_er = (".Ltramp_eper_" + c_sym)
    af = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda __th_24:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda __th_25:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda __th_26:
                                                                                                                                                                                                                    (lambda __th_27: cons([7, l_epi_er], __th_27))(cons([2, 10, 5, outer_off], __th_26))
                                                                                                                                                                                                            )(cons([150, 70040, 0], __th_25))
                                                                                                                                                                                                    )(cons([71, 70024, 13], __th_24))
                                                                                                                                                                                            )(cons([71, 70016, 12], __th_23))
                                                                                                                                                                                    )(cons([71, 216, 11], __th_22))
                                                                                                                                                                            )(cons([2, 11, 5, al_wrap((base_off - 96))], __th_21))
                                                                                                                                                                    )(cons([71, 65496, 11], __th_20))
                                                                                                                                                            )(cons([2, 11, 5, al_wrap((base_off - 80))], __th_19))
                                                                                                                                                    )(cons([71, 504, 11], __th_18))
                                                                                                                                            )(cons([2, 11, 5, al_wrap((base_off - 24))], __th_17))
                                                                                                                                    )(cons([71, 320, 11], __th_16))
                                                                                                                            )(cons([2, 11, 5, al_wrap((base_off - 16))], __th_15))
                                                                                                                    )(cons([150, 224, 0], __th_14))
                                                                                                            )(cons([150, 200, 0], __th_13))
                                                                                                    )(cons([150, 63392, 0], __th_12))
                                                                                            )(cons([150, 208, 0], __th_11))
                                                                                    )(cons([9, "rt_ffi_cleanup_unwind"], __th_10))
                                                                            )(cons([163, 7, 7], __th_9))
                                                                    )(cons([9, "rt_arena_unwind_to_depth"], __th_8))
                                                            )(cons([4, 6, 1], __th_7))
                                                    )(cons([2, 7, 5, al_wrap((base_off - 80))], __th_6))
                                            )(cons([9, "rt_ffi_set_last_err_val"], __th_5))
                                    )(cons([1, 7, 0], __th_4))
                            )(cons([4, 14, 7], __th_3))
                    )(cons([4, 3, 7], __th_2))
            )(cons([0, l_catch_f], __th_1))
    )(acc)
    ar = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    cons([9, "rt_ffi_cleanup_unwind"], __th_10)
                                                                            )(cons([2, 7, 5, al_wrap((base_off - 112))], __th_9))
                                                                    )(cons([9, "rt_arena_unwind_to_depth"], __th_8))
                                                            )(cons([4, 6, 1], __th_7))
                                                    )(cons([2, 7, 5, al_wrap((base_off - 80))], __th_6))
                                            )(cons([9, "rt_ffi_set_last_err_val"], __th_5))
                                    )(cons([1, 7, 0], __th_4))
                            )(cons([4, 14, 7], __th_3))
                    )(cons([4, 3, 7], __th_2))
            )(cons([0, l_catch_r], __th_1))
    )(af)
    __th_1 = xa_be_x64_tramp_restore_tc(tc_offs, 0, base_off, ar)
    __th_2 = cons([150, 70048, 1], __th_1)
    __th_3 = cons([71, 70016, 12], __th_2)
    __th_4 = cons([71, 70024, 13], __th_3)
    __th_5 = cons([70, 11, 70040], __th_4)
    __th_6 = cons([12, 11, 1], __th_5)
    __th_7 = cons([71, 70040, 11], __th_6)
    __th_8 = cons([2, 10, 5, outer_off], __th_7)
    return cons([0, l_epi_er], __th_8)

# Emit Win64 C-ABI export-c / callback trampoline with explicit `:on-error` sentinel (saves nonvol GPRs + xmm6..15,
# preserves LastError, pins r15=tc, uses 4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0).
def xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err):
    nparams = xa_list_len(params)
    m_slots = (nparams if (nparams > 0) else 1)
    base_off = al_wrap((-16 - al_wrap((m_slots * 8))))
    outer_off = al_wrap((base_off - 120))
    raw_frame = al_wrap((al_wrap((m_slots * 8)) + 128))
    frame_sz = (raw_frame if al_num_eq((raw_frame & 15), 0) else al_wrap((raw_frame + 8)))
    tc_offs = [208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064]
    l_fail = (".Ltramp_fail_" + c_sym)
    a0 = xa_be_x64_win64_save_xmms(6, [
        [12, 4, 264],
        [18, 15],
        [18, 14],
        [18, 13],
        [18, 12],
        [18, 6],
        [18, 7],
        [18, 5],
        [18, 3],
        [0, c_sym]
    ])
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda __th_24:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda __th_25:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda __th_26:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda __th_27:
                                                                                                                                                                                                                            cons([3, 5, outer_off, 10], __th_27)
                                                                                                                                                                                                                    )(cons([12, 4, al_wrap((frame_sz + 8))], __th_26))
                                                                                                                                                                                                            )(cons([20, m_slots], __th_25))
                                                                                                                                                                                                    )(cons([3, 4, 0, 11], __th_24))
                                                                                                                                                                                            )(cons([4, 11, 0], __th_23))
                                                                                                                                                                                    )(cons([1, 10, 4], __th_22))
                                                                                                                                                                            )(cons([4, 14, 7], __th_21))
                                                                                                                                                                    )(cons([4, 3, 7], __th_20))
                                                                                                                                                            )(cons([70, 13, 70024], __th_19))
                                                                                                                                                    )(cons([70, 12, 70016], __th_18))
                                                                                                                                            )(cons([5, "e", l_fail], __th_17))
                                                                                                                                    )(cons([10, 15, 0], __th_16))
                                                                                                                            )(cons([9, "SetLastError"], __th_15))
                                                                                                                    )(cons([2, 1, 4, 256], __th_14))
                                                                                                            )(cons([1, 15, 0], __th_13))
                                                                                                    )(cons([9, "rt_lib_enter"], __th_12))
                                                                                            )(cons([3, 4, 256, 0], __th_11))
                                                                                    )(cons([9, "GetLastError"], __th_10))
                                                                            )(cons([96, 4, 248, 3], __th_9))
                                                                    )(cons([96, 4, 240, 2], __th_8))
                                                            )(cons([96, 4, 232, 1], __th_7))
                                                    )(cons([96, 4, 224, 0], __th_6))
                                            )(cons([3, 4, 216, 9], __th_5))
                                    )(cons([3, 4, 208, 8], __th_4))
                            )(cons([3, 4, 200, 2], __th_3))
                    )(cons([3, 4, 192, 1], __th_2))
            )(cons([1, 5, 4], __th_1))
    )(a0)
    a2 = xa_be_x64_tramp_nil_slots(0, m_slots, a1)
    a4 = xa_be_x64_tramp_win64_entry_onto(c_sym, tc_offs, base_off, a2)
    a5 = xa_be_x64_tramp_marshal_args_win64(params, 0, outer_off, a4)
    a6 = xa_be_x64_tramp_load_alien_args(0, nparams, a5)
    a7 = (lambda __th_1: (lambda __th_2: cons([3, 5, -16, 0], __th_2))(cons([9, alien_fn], __th_1)))(a6)
    a8 = xa_be_x64_tramp_unmarshal_ret_off(ret_ty, outer_off, 192, a7)
    a11 = xa_be_x64_tramp_win64_exit_onto(c_sym, tc_offs, base_off, outer_off, a8)
    a12 = (a11 if al_equal(ret_ty, "void") else (cons([95, 0, 10, 192], a11) if al_equal(ret_ty, "f64") else (cons([114, 0, 10, 192], a11) if al_equal(ret_ty, "f32") else cons([2, 0, 10, 192], a11))))
    a13 = xa_be_x64_win64_restore_xmms(6, cons([1, 4, 10], a12))
    a14 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (lambda __th_10: cons([21], __th_10))(cons([19, 3], __th_9))
                                                                    )(cons([19, 5], __th_8))
                                                            )(cons([19, 7], __th_7))
                                                    )(cons([19, 6], __th_6))
                                            )(cons([19, 12], __th_5))
                                    )(cons([19, 13], __th_4))
                            )(cons([19, 14], __th_3))
                    )(cons([19, 15], __th_2))
            )(cons([11, 4, 264], __th_1))
    )(a13)
    a17 = xa_be_x64_tramp_win64_catch_onto(c_sym, tc_offs, base_off, outer_off, a14)
    a18 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, a17)
    a19 = xa_be_x64_win64_restore_xmms(6, cons([1, 4, 10], a18))
    a20 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (lambda __th_10: cons([21], __th_10))(cons([19, 3], __th_9))
                                                                    )(cons([19, 5], __th_8))
                                                            )(cons([19, 7], __th_7))
                                                    )(cons([19, 6], __th_6))
                                            )(cons([19, 12], __th_5))
                                    )(cons([19, 13], __th_4))
                            )(cons([19, 14], __th_3))
                    )(cons([19, 15], __th_2))
            )(cons([11, 4, 264], __th_1))
    )(a19)
    a22 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, cons([0, l_fail], a20))
    a23 = xa_be_x64_win64_restore_xmms(6, a22)
    a24 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (lambda __th_10: cons([21], __th_10))(cons([19, 3], __th_9))
                                                                    )(cons([19, 5], __th_8))
                                                            )(cons([19, 7], __th_7))
                                                    )(cons([19, 6], __th_6))
                                            )(cons([19, 12], __th_5))
                                    )(cons([19, 13], __th_4))
                            )(cons([19, 14], __th_3))
                    )(cons([19, 15], __th_2))
            )(cons([11, 4, 264], __th_1))
    )(a23)
    return reverse(a24)

# Save 15 TC offsets into `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_save` helper.
# local
def xa_be_x64_tramp_save_tc_ptr(offs, idx, acc):
    if (offs is None):
        return cons([21], acc)
    else:
        __th_1 = acc
        __th_2 = cons([70, 11, head(offs)], __th_1)
        __th_3 = cons([3, 7, al_wrap((0 - al_wrap((idx * 8)))), 11], __th_2)
        return xa_be_x64_tramp_save_tc_ptr(tail(offs), al_wrap((idx + 1)), __th_3)

# Restore 15 TC offsets from `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_rest` helper.
# local
def xa_be_x64_tramp_rest_tc_ptr(offs, idx, acc):
    if (offs is None):
        return cons([21], acc)
    else:
        __th_1 = acc
        __th_2 = cons([2, 11, 7, al_wrap((0 - al_wrap((idx * 8))))], __th_1)
        __th_3 = cons([71, head(offs), 11], __th_2)
        return xa_be_x64_tramp_rest_tc_ptr(tail(offs), al_wrap((idx + 1)), __th_3)

# Shared outlined SysV catch-barrier helper body using `r9` as record pointer and `r8` as saved caller `rsp`
# (preserving `rdx`/`rsi`/`rdi` and storing exact caller `rsp` = `rsp + 8` inside `__xa_x64_tramp_sysv_entry`).
# local
def xa_be_x64_tramp_sh_catch_barrier(tc_r15_p, acc):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: cons([14, 9, 1, 32], __th_4))(cons([5, "e", ".Ltramp_sh_cbz"], __th_3))
                    )(cons([10, 1, 0], __th_2))
            )(cons([70, 1, 208], __th_1))
    )(acc)
    a1 = (
        (lambda __th_1: cons([14, 0, 15, 63392], __th_1))(a0)
        if al_truthy(tc_r15_p)
        else (lambda __th_1: (lambda __th_2: cons([11, 0, 63392], __th_2))(cons([70, 0, 0], __th_1)))(a0)
    )
    a2 = (
        lambda __th_1:
            (lambda __th_2: cons([5, "ne", ".Ltramp_sh_cbc"], __th_2))(cons([22, 9, 0], __th_1))
    )(a1)
    a3 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: cons([14, 0, 15, 69632], __th_4))(cons([0, ".Ltramp_sh_cbc"], __th_3))
                        )(cons([7, ".Ltramp_sh_cbp"], __th_2))
                )(cons([14, 9, 15, 66624], __th_1))
        )(a2)
        if al_truthy(tc_r15_p)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (lambda __th_6: cons([11, 0, 69632], __th_6))(cons([70, 0, 0], __th_5))
                                        )(cons([0, ".Ltramp_sh_cbc"], __th_4))
                                )(cons([7, ".Ltramp_sh_cbp"], __th_3))
                        )(cons([11, 9, 66624], __th_2))
                )(cons([70, 9, 0], __th_1))
        )(a2)
    )
    a4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: cons([0, ".Ltramp_sh_cbz"], __th_4))(cons([7, ".Ltramp_sh_cbp"], __th_3))
                    )(cons([5, "ae", "rt_err_catch_depth"], __th_2))
            )(cons([22, 9, 0], __th_1))
    )(a3)
    a5 = (
        cons([14, 9, 15, 8704], a4)
        if al_truthy(tc_r15_p)
        else cons([11, 9, 8704], cons([70, 9, 0], a4))
    )
    __th_1 = a5
    __th_2 = cons([0, ".Ltramp_sh_cbp"], __th_1)
    __th_3 = cons([3, 9, 0, 1], __th_2)
    __th_4 = cons([3, 9, 8, 5], __th_3)
    __th_5 = cons([3, 9, 16, 8], __th_4)
    __th_6 = cons([15, 0, "rt_bad_ret"], __th_5)
    __th_7 = cons([3, 9, 24, 0], __th_6)
    return cons([71, 208, 9], __th_7)

# Shared outlined SysV entry helper `__xa_x64_tramp_sysv_entry` (`rdi=&rbp[base-off]`, `rsi=l_catch_f`,
# `rdx=l_catch_r`, `r10=outer_rsp`, `rbp=tramp_rbp`, `rsp=tramp_rsp-8`).
# local
def xa_be_x64_tramp_sh_entry(tc_r15_p, acc):
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (lambda __th_10: cons([150, 70040, 1], __th_10))(cons([142, 10, 136, 0], __th_9))
                                                                    )(cons([5, "ne", ".Ltramp_sh_rin"], __th_8))
                                                            )(cons([25, 11, 1], __th_7))
                                                    )(cons([70, 1, 70064], __th_6))
                                            )(cons([25, 11, 0], __th_5))
                                    )(cons([70, 11, 70072], __th_4))
                            )(cons([70, 0, 70040], __th_3))
                    )(cons([14, 8, 4, 8], __th_2))
            )(cons([0, "__xa_x64_tramp_sysv_entry"], __th_1))
    )(acc)
    a1 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_clrf", a0)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (lambda __th_11: cons([71, 360, 6], __th_11))(cons([71, 352, 8], __th_10))
                                                                            )(cons([71, 344, 5], __th_9))
                                                                    )(cons([3, 7, -96, 11], __th_8))
                                                            )(cons([70, 11, 216], __th_7))
                                                    )(cons([3, 7, -80, 11], __th_6))
                                            )(cons([70, 11, 65496], __th_5))
                                    )(cons([3, 7, -24, 11], __th_4))
                            )(cons([70, 11, 504], __th_3))
                    )(cons([3, 7, -16, 11], __th_2))
            )(cons([70, 11, 320], __th_1))
    )(a1)
    a3 = (
        cons([14, 9, 15, 8704], a2)
        if al_truthy(tc_r15_p)
        else cons([11, 9, 8704], cons([70, 9, 0], a2))
    )
    a4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (lambda __th_20: cons([71, 360, 2], __th_20))(cons([71, 352, 8], __th_19))
                                                                                                                                                    )(cons([71, 344, 5], __th_18))
                                                                                                                                            )(xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_clrr", __th_17))
                                                                                                                                    )(cons([150, 224, 0], __th_16))
                                                                                                                            )(cons([150, 200, 0], __th_15))
                                                                                                                    )(cons([150, 320, 3], __th_14))
                                                                                                            )(cons([150, 63392, 0], __th_13))
                                                                                                    )(cons([9, "__xa_x64_tramp_tc_save"], __th_12))
                                                                                            )(cons([71, 70040, 0], __th_11))
                                                                                    )(cons([11, 0, 1], __th_10))
                                                                            )(cons([142, 10, 136, 1], __th_9))
                                                                    )(cons([0, ".Ltramp_sh_rin"], __th_8))
                                                            )(cons([21], __th_7))
                                                    )(cons([71, 208, 9], __th_6))
                                            )(cons([3, 9, 24, 0], __th_5))
                                    )(cons([15, 0, "rt_bad_ret"], __th_4))
                            )(cons([3, 9, 16, 8], __th_3))
                    )(cons([3, 9, 8, 5], __th_2))
            )(cons([142, 9, 0, 0], __th_1))
    )(a3)
    return cons([21], xa_be_x64_tramp_sh_catch_barrier(tc_r15_p, a4))

# Shared outlined SysV normal-exit helper `__xa_x64_tramp_sysv_exit` (`rdi=&rbp[base-off]`, returns `r10=outer_rsp`).
# On outermost fast exit, clears `[rbp-8]=0` (dead marshaled args) and calls `rt_lib_exit_maybe_trim` so transient
# >8 MiB C-FFI allocations are reclaimed and `MADV_DONTNEED`-trimmed automatically with zero small-call overhead.
# local
def xa_be_x64_tramp_sh_exit(acc):
    __th_1 = acc
    __th_2 = cons([0, "__xa_x64_tramp_sysv_exit"], __th_1)
    __th_3 = cons([18, 7], __th_2)
    __th_4 = cons([2, 10, 7, -120], __th_3)
    __th_5 = cons([2, 11, 10, 136], __th_4)
    __th_6 = cons([28, 11, 11], __th_5)
    __th_7 = cons([5, "ne", ".Ltramp_sh_rex"], __th_6)
    __th_8 = cons([70, 11, 70064], __th_7)
    __th_9 = cons([28, 11, 11], __th_8)
    __th_10 = cons([5, "e", ".Ltramp_sh_clnf"], __th_9)
    __th_11 = cons([163, 7, 7], __th_10)
    __th_12 = cons([9, "rt_ffi_cleanup_unwind"], __th_11)
    __th_13 = cons([0, ".Ltramp_sh_clnf"], __th_12)
    __th_14 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_cexf", __th_13)
    __th_15 = cons([142, 5, -8, 0], __th_14)
    __th_16 = cons([9, "rt_lib_exit_maybe_trim"], __th_15)
    __th_17 = cons([150, 208, 0], __th_16)
    __th_18 = cons([150, 200, 0], __th_17)
    __th_19 = cons([150, 224, 0], __th_18)
    __th_20 = cons([2, 7, 4, 0], __th_19)
    __th_21 = cons([2, 11, 7, -16], __th_20)
    __th_22 = cons([71, 320, 11], __th_21)
    __th_23 = cons([2, 11, 7, -24], __th_22)
    __th_24 = cons([71, 504, 11], __th_23)
    __th_25 = cons([2, 11, 7, -80], __th_24)
    __th_26 = cons([71, 65496, 11], __th_25)
    __th_27 = cons([2, 11, 7, -96], __th_26)
    __th_28 = cons([71, 216, 11], __th_27)
    __th_29 = cons([71, 70016, 12], __th_28)
    __th_30 = cons([71, 70024, 13], __th_29)
    __th_31 = cons([150, 70040, 0], __th_30)
    __th_32 = cons([19, 7], __th_31)
    __th_33 = cons([2, 10, 7, -120], __th_32)
    __th_34 = cons([21], __th_33)
    __th_35 = cons([0, ".Ltramp_sh_rex"], __th_34)
    __th_36 = cons([2, 7, 7, -112], __th_35)
    __th_37 = cons([70, 11, 70064], __th_36)
    __th_38 = cons([22, 11, 7], __th_37)
    __th_39 = cons([5, "e", ".Ltramp_sh_clnr"], __th_38)
    __th_40 = cons([9, "rt_ffi_cleanup_unwind"], __th_39)
    __th_41 = cons([0, ".Ltramp_sh_clnr"], __th_40)
    __th_42 = cons([2, 7, 4, 0], __th_41)
    __th_43 = cons([9, "__xa_x64_tramp_tc_rest"], __th_42)
    __th_44 = xa_be_x64_tramp_clear_err_onto(".Ltramp_sh_cexr", __th_43)
    __th_45 = cons([71, 70016, 12], __th_44)
    __th_46 = cons([71, 70024, 13], __th_45)
    __th_47 = cons([70, 11, 70040], __th_46)
    __th_48 = cons([12, 11, 1], __th_47)
    __th_49 = cons([71, 70040, 11], __th_48)
    __th_50 = cons([19, 7], __th_49)
    __th_51 = cons([2, 10, 7, -120], __th_50)
    return cons([21], __th_51)

# Shared outlined SysV fast & reentrant catch helpers `__xa_x64_tramp_sysv_catch_f` / `_catch_r`
# (`rdi=&rbp[base-off]`, `rax=err_val`, returns `r10=outer_rsp`).
# local
def xa_be_x64_tramp_sh_catch(tc_r15_p, acc):
    af0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: cons([4, 14, 7], __th_4))(cons([4, 3, 7], __th_3))
                    )(cons([18, 7], __th_2))
            )(cons([0, "__xa_x64_tramp_sysv_catch_f"], __th_1))
    )(acc)
    af1 = (af0 if al_truthy(tc_r15_p) else cons([4, 15, 7], af0))
    af = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda __th_24:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda __th_25:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda __th_26:
                                                                                                                                                                                                                    (lambda __th_27: cons([21], __th_27))(cons([2, 10, 7, -120], __th_26))
                                                                                                                                                                                                            )(cons([19, 7], __th_25))
                                                                                                                                                                                                    )(cons([150, 70040, 0], __th_24))
                                                                                                                                                                                            )(cons([71, 70024, 13], __th_23))
                                                                                                                                                                                    )(cons([71, 70016, 12], __th_22))
                                                                                                                                                                            )(cons([71, 216, 11], __th_21))
                                                                                                                                                                    )(cons([2, 11, 7, -96], __th_20))
                                                                                                                                                            )(cons([71, 65496, 11], __th_19))
                                                                                                                                                    )(cons([2, 11, 7, -80], __th_18))
                                                                                                                                            )(cons([71, 504, 11], __th_17))
                                                                                                                                    )(cons([2, 11, 7, -24], __th_16))
                                                                                                                            )(cons([71, 320, 11], __th_15))
                                                                                                                    )(cons([2, 11, 7, -16], __th_14))
                                                                                                            )(cons([2, 7, 4, 0], __th_13))
                                                                                                    )(cons([150, 224, 0], __th_12))
                                                                                            )(cons([150, 200, 0], __th_11))
                                                                                    )(cons([150, 63392, 0], __th_10))
                                                                            )(cons([150, 208, 0], __th_9))
                                                                    )(cons([9, "rt_ffi_cleanup_unwind"], __th_8))
                                                            )(cons([163, 7, 7], __th_7))
                                                    )(cons([9, "rt_arena_unwind_to_depth"], __th_6))
                                            )(cons([4, 6, 1], __th_5))
                                    )(cons([2, 7, 7, -80], __th_4))
                            )(cons([2, 7, 4, 0], __th_3))
                    )(cons([9, "rt_ffi_set_last_err_val"], __th_2))
            )(cons([1, 7, 0], __th_1))
    )(af1)
    ar0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: cons([4, 14, 7], __th_4))(cons([4, 3, 7], __th_3))
                    )(cons([18, 7], __th_2))
            )(cons([0, "__xa_x64_tramp_sysv_catch_r"], __th_1))
    )(af)
    ar1 = (ar0 if al_truthy(tc_r15_p) else cons([4, 15, 7], ar0))
    __th_1 = ar1
    __th_2 = cons([1, 7, 0], __th_1)
    __th_3 = cons([9, "rt_ffi_set_last_err_val"], __th_2)
    __th_4 = cons([2, 7, 4, 0], __th_3)
    __th_5 = cons([2, 7, 7, -80], __th_4)
    __th_6 = cons([4, 6, 1], __th_5)
    __th_7 = cons([9, "rt_arena_unwind_to_depth"], __th_6)
    __th_8 = cons([2, 7, 4, 0], __th_7)
    __th_9 = cons([2, 7, 7, -112], __th_8)
    __th_10 = cons([9, "rt_ffi_cleanup_unwind"], __th_9)
    __th_11 = cons([2, 7, 4, 0], __th_10)
    __th_12 = cons([9, "__xa_x64_tramp_tc_rest"], __th_11)
    __th_13 = cons([150, 70048, 1], __th_12)
    __th_14 = cons([71, 70016, 12], __th_13)
    __th_15 = cons([71, 70024, 13], __th_14)
    __th_16 = cons([70, 11, 70040], __th_15)
    __th_17 = cons([12, 11, 1], __th_16)
    __th_18 = cons([71, 70040, 11], __th_17)
    __th_19 = cons([19, 7], __th_18)
    __th_20 = cons([2, 10, 7, -120], __th_19)
    return cons([21], __th_20)

# Emit once-per-object shared SysV export-c TC save/restore, entry/exit/catch, and `gs:` restore helpers.
def xa_be_x64_tramp_shared_helpers(tc_r15_p):
    tc_offs = [208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064]
    a1 = xa_be_x64_tramp_save_tc_ptr(tc_offs, 0, [[0, "__xa_x64_tramp_tc_save"]])
    a2 = xa_be_x64_tramp_rest_tc_ptr(tc_offs, 0, cons([0, "__xa_x64_tramp_tc_rest"], a1))
    __th_1 = (
        a2
        if al_truthy(tc_r15_p)
        else cons(
            [21],
            xa_be_x64_tramp_emit_gs_restore(".Ltramp_sh_gsp", ".Ltramp_sh_gsd", cons([0, "__xa_x64_tramp_gs_rest"], a2))
        )
    )
    __th_2 = xa_be_x64_tramp_sh_entry(tc_r15_p, __th_1)
    __th_3 = xa_be_x64_tramp_sh_exit(__th_2)
    __th_4 = xa_be_x64_tramp_sh_catch(tc_r15_p, __th_3)
    return reverse(__th_4)

# Emit inline or outlined 15-slot TC save onto reversed IR accumulator `acc`.
# local
def xa_be_x64_tramp_save_tc_opt(tc_offs, base_off, out_p, acc):
    if al_truthy(out_p):
        return cons([9, "__xa_x64_tramp_tc_save"], cons([14, 7, 5, base_off], acc))
    else:
        return xa_be_x64_tramp_save_tc(tc_offs, 0, base_off, acc)

# Emit inline or outlined 15-slot TC restore onto reversed IR accumulator `acc`.
# local
def xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, out_p, acc):
    if al_truthy(out_p):
        return cons([9, "__xa_x64_tramp_tc_rest"], cons([14, 7, 5, base_off], acc))
    else:
        return xa_be_x64_tramp_restore_tc(tc_offs, 0, base_off, acc)

# Emit SysV FFI v2 TC entry setup with optional outlined shared helper (`out-p`). Both `gs:` and `tc-r15`
# admit the 4-slot fast path strictly when `TC[70040]==TC[70072]==TC[70064]==0` and clear ffi-last-err through
# `xa-be-x64-tramp-clear-err-onto`, keeping `rt_lib_err_active` balanced on every export and callback.
def xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, out_p, acc):
    l_catch_f = (".Ltramp_catf_" + c_sym)
    l_catch_r = (".Ltramp_catr_" + c_sym)
    if al_truthy(out_p):
        __th_1 = acc
        __th_2 = cons([14, 7, 5, base_off], __th_1)
        __th_3 = cons([15, 6, l_catch_f], __th_2)
        __th_4 = cons([15, 2, l_catch_r], __th_3)
        return cons([9, "__xa_x64_tramp_sysv_entry"], __th_4)
    else:
        l_reent_in = (".Ltramp_rin_" + c_sym)
        l_body = (".Ltramp_body_" + c_sym)
        a_f0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (lambda __th_8: cons([150, 70040, 1], __th_8))(cons([142, 10, 136, 0], __th_7))
                                                        )(cons([5, "ne", l_reent_in], __th_6))
                                                )(cons([25, 11, 1], __th_5))
                                        )(cons([70, 1, 70064], __th_4))
                                )(cons([25, 11, 0], __th_3))
                        )(cons([70, 11, 70072], __th_2))
                )(cons([70, 0, 70040], __th_1))
        )(acc)
        a_f1 = xa_be_x64_tramp_clear_err_onto((".Ltramp_clrf_" + c_sym), a_f0)
        a_f2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (lambda __th_12: cons([71, 360, 11], __th_12))(cons([15, 11, l_catch_f], __th_11))
                                                                                        )(cons([71, 352, 4], __th_10))
                                                                                )(cons([71, 344, 5], __th_9))
                                                                        )(cons([3, 5, al_wrap((base_off - 96)), 11], __th_8))
                                                                )(cons([70, 11, 216], __th_7))
                                                        )(cons([3, 5, al_wrap((base_off - 80)), 11], __th_6))
                                                )(cons([70, 11, 65496], __th_5))
                                        )(cons([3, 5, al_wrap((base_off - 24)), 11], __th_4))
                                )(cons([70, 11, 504], __th_3))
                        )(cons([3, 5, al_wrap((base_off - 16)), 11], __th_2))
                )(cons([70, 11, 320], __th_1))
        )(a_f1)
        a_f3 = (
            cons([14, 2, 15, 8704], a_f2)
            if al_truthy(tc_r15_p)
            else cons([11, 2, 8704], cons([70, 2, 0], a_f2))
        )
        a_r0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (lambda __th_11: cons([71, 70040, 0], __th_11))(cons([11, 0, 1], __th_10))
                                                                                )(cons([142, 10, 136, 1], __th_9))
                                                                        )(cons([0, l_reent_in], __th_8))
                                                                )(cons([7, l_body], __th_7))
                                                        )(cons([71, 208, 2], __th_6))
                                                )(cons([3, 2, 24, 0], __th_5))
                                        )(cons([15, 0, "rt_bad_ret"], __th_4))
                                )(cons([3, 2, 16, 4], __th_3))
                        )(cons([3, 2, 8, 5], __th_2))
                )(cons([142, 2, 0, 0], __th_1))
        )(a_f3)
        a_r1 = xa_be_x64_tramp_save_tc_opt(tc_offs, base_off, None, a_r0)
        a_r2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                xa_be_x64_tramp_clear_err_onto((".Ltramp_clrr_" + c_sym), __th_5)
                                        )(cons([150, 224, 0], __th_4))
                                )(cons([150, 200, 0], __th_3))
                        )(cons([150, 320, 3], __th_2))
                )(cons([150, 63392, 0], __th_1))
        )(a_r1)
        __th_1 = a_r2
        __th_2 = cons([71, 344, 5], __th_1)
        __th_3 = cons([71, 352, 4], __th_2)
        __th_4 = cons([15, 11, l_catch_r], __th_3)
        __th_5 = cons([71, 360, 11], __th_4)
        __th_6 = xa_be_x64_tramp_catch_barrier_onto(c_sym, __th_5)
        return cons([0, l_body], __th_6)

# Emit SysV FFI v2 normal-return TC restoration with optional outlined shared helper (`out-p`).
def xa_be_x64_tramp_sysv_exit_onto_opt(c_sym, tc_offs, base_off, outer_off, nparams, tc_r15_p, out_p, acc):
    if al_truthy(out_p):
        __th_1 = acc
        __th_2 = cons([14, 7, 5, base_off], __th_1)
        return cons([9, "__xa_x64_tramp_sysv_exit"], __th_2)
    else:
        l_cln_r = (".Ltramp_clnr_" + c_sym)
        l_reent_ex = (".Ltramp_rex_" + c_sym)
        l_cln_f = (".Ltramp_clnf_" + c_sym)
        l_epi_ok = (".Ltramp_epok_" + c_sym)
        af0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (lambda __th_14: cons([150, 224, 0], __th_14))(cons([150, 200, 0], __th_13))
                                                                                                        )(cons([150, 208, 0], __th_12))
                                                                                                )(xa_be_x64_tramp_clear_err_onto((".Ltramp_cexf_" + c_sym), __th_11))
                                                                                        )(cons([0, l_cln_f], __th_10))
                                                                                )(cons([9, "rt_ffi_cleanup_unwind"], __th_9))
                                                                        )(cons([163, 7, 7], __th_8))
                                                                )(cons([5, "e", l_cln_f], __th_7))
                                                        )(cons([28, 11, 11], __th_6))
                                                )(cons([70, 11, 70064], __th_5))
                                        )(cons([5, "ne", l_reent_ex], __th_4))
                                )(cons([28, 11, 11], __th_3))
                        )(cons([2, 11, 10, 136], __th_2))
                )(cons([2, 10, 5, outer_off], __th_1))
        )(acc)
        __th_1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        (
                                                                                                                            lambda __th_15:
                                                                                                                                (
                                                                                                                                    lambda __th_16:
                                                                                                                                        (
                                                                                                                                            lambda __th_17:
                                                                                                                                                (
                                                                                                                                                    lambda __th_18:
                                                                                                                                                        (
                                                                                                                                                            lambda __th_19:
                                                                                                                                                                (lambda __th_20: cons([0, l_cln_r], __th_20))(cons([9, "rt_ffi_cleanup_unwind"], __th_19))
                                                                                                                                                        )(cons([5, "e", l_cln_r], __th_18))
                                                                                                                                                )(cons([22, 11, 7], __th_17))
                                                                                                                                        )(cons([70, 11, 70064], __th_16))
                                                                                                                                )(cons([2, 7, 5, al_wrap((base_off - 112))], __th_15))
                                                                                                                        )(cons([0, l_reent_ex], __th_14))
                                                                                                                )(cons([7, l_epi_ok], __th_13))
                                                                                                        )(cons([2, 10, 5, outer_off], __th_12))
                                                                                                )(cons([150, 70040, 0], __th_11))
                                                                                        )(cons([71, 70024, 13], __th_10))
                                                                                )(cons([71, 70016, 12], __th_9))
                                                                        )(cons([71, 216, 11], __th_8))
                                                                )(cons([2, 11, 5, al_wrap((base_off - 96))], __th_7))
                                                        )(cons([71, 65496, 11], __th_6))
                                                )(cons([2, 11, 5, al_wrap((base_off - 80))], __th_5))
                                        )(cons([71, 504, 11], __th_4))
                                )(cons([2, 11, 5, al_wrap((base_off - 24))], __th_3))
                        )(cons([71, 320, 11], __th_2))
                )(cons([2, 11, 5, al_wrap((base_off - 16))], __th_1))
        )(af0)
        __th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, None, __th_1)
        __th_3 = xa_be_x64_tramp_clear_err_onto((".Ltramp_cexr_" + c_sym), __th_2)
        __th_4 = cons([71, 70016, 12], __th_3)
        __th_5 = cons([71, 70024, 13], __th_4)
        __th_6 = cons([70, 11, 70040], __th_5)
        __th_7 = cons([12, 11, 1], __th_6)
        __th_8 = cons([71, 70040, 11], __th_7)
        __th_9 = cons([2, 10, 5, outer_off], __th_8)
        return cons([0, l_epi_ok], __th_9)

# Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined shared helpers (`out-p`).
def xa_be_x64_tramp_sysv_catch_onto_opt(c_sym, tc_offs, base_off, outer_off, tc_r15_p, out_p, acc):
    l_catch_f = (".Ltramp_catf_" + c_sym)
    l_catch_r = (".Ltramp_catr_" + c_sym)
    l_epi_er = (".Ltramp_eper_" + c_sym)
    if al_truthy(out_p):
        __th_1 = acc
        __th_2 = cons([0, l_catch_f], __th_1)
        __th_3 = cons([14, 7, 5, base_off], __th_2)
        __th_4 = cons([9, "__xa_x64_tramp_sysv_catch_f"], __th_3)
        __th_5 = cons([7, l_epi_er], __th_4)
        __th_6 = cons([0, l_catch_r], __th_5)
        __th_7 = cons([14, 7, 5, base_off], __th_6)
        __th_8 = cons([9, "__xa_x64_tramp_sysv_catch_r"], __th_7)
        return cons([0, l_epi_er], __th_8)
    else:
        af0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: cons([4, 14, 7], __th_3))(cons([4, 3, 7], __th_2))
                )(cons([0, l_catch_f], __th_1))
        )(acc)
        af1 = (af0 if al_truthy(tc_r15_p) else cons([4, 15, 7], af0))
        af = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        (
                                                                                                                            lambda __th_15:
                                                                                                                                (
                                                                                                                                    lambda __th_16:
                                                                                                                                        (
                                                                                                                                            lambda __th_17:
                                                                                                                                                (
                                                                                                                                                    lambda __th_18:
                                                                                                                                                        (
                                                                                                                                                            lambda __th_19:
                                                                                                                                                                (
                                                                                                                                                                    lambda __th_20:
                                                                                                                                                                        (
                                                                                                                                                                            lambda __th_21:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda __th_22:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda __th_23:
                                                                                                                                                                                                (lambda __th_24: cons([7, l_epi_er], __th_24))(cons([2, 10, 5, outer_off], __th_23))
                                                                                                                                                                                        )(cons([150, 70040, 0], __th_22))
                                                                                                                                                                                )(cons([71, 70024, 13], __th_21))
                                                                                                                                                                        )(cons([71, 70016, 12], __th_20))
                                                                                                                                                                )(cons([71, 216, 11], __th_19))
                                                                                                                                                        )(cons([2, 11, 5, al_wrap((base_off - 96))], __th_18))
                                                                                                                                                )(cons([71, 65496, 11], __th_17))
                                                                                                                                        )(cons([2, 11, 5, al_wrap((base_off - 80))], __th_16))
                                                                                                                                )(cons([71, 504, 11], __th_15))
                                                                                                                        )(cons([2, 11, 5, al_wrap((base_off - 24))], __th_14))
                                                                                                                )(cons([71, 320, 11], __th_13))
                                                                                                        )(cons([2, 11, 5, al_wrap((base_off - 16))], __th_12))
                                                                                                )(cons([150, 224, 0], __th_11))
                                                                                        )(cons([150, 200, 0], __th_10))
                                                                                )(cons([150, 63392, 0], __th_9))
                                                                        )(cons([150, 208, 0], __th_8))
                                                                )(cons([9, "rt_ffi_cleanup_unwind"], __th_7))
                                                        )(cons([163, 7, 7], __th_6))
                                                )(cons([9, "rt_arena_unwind_to_depth"], __th_5))
                                        )(cons([4, 6, 1], __th_4))
                                )(cons([2, 7, 5, al_wrap((base_off - 80))], __th_3))
                        )(cons([9, "rt_ffi_set_last_err_val"], __th_2))
                )(cons([1, 7, 0], __th_1))
        )(af1)
        ar0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: cons([4, 14, 7], __th_3))(cons([4, 3, 7], __th_2))
                )(cons([0, l_catch_r], __th_1))
        )(af)
        ar1 = (ar0 if al_truthy(tc_r15_p) else cons([4, 15, 7], ar0))
        __th_1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                cons([9, "rt_ffi_cleanup_unwind"], __th_7)
                                                        )(cons([2, 7, 5, al_wrap((base_off - 112))], __th_6))
                                                )(cons([9, "rt_arena_unwind_to_depth"], __th_5))
                                        )(cons([4, 6, 1], __th_4))
                                )(cons([2, 7, 5, al_wrap((base_off - 80))], __th_3))
                        )(cons([9, "rt_ffi_set_last_err_val"], __th_2))
                )(cons([1, 7, 0], __th_1))
        )(ar1)
        __th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, None, __th_1)
        __th_3 = cons([150, 70048, 1], __th_2)
        __th_4 = cons([71, 70016, 12], __th_3)
        __th_5 = cons([71, 70024, 13], __th_4)
        __th_6 = cons([70, 11, 70040], __th_5)
        __th_7 = cons([12, 11, 1], __th_6)
        __th_8 = cons([71, 70040, 11], __th_7)
        __th_9 = cons([2, 10, 5, outer_off], __th_8)
        return cons([0, l_epi_er], __th_9)

# Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with optional outlined cold helpers (`out-p`).
def xa_be_x64_emit_export_c_tramp_sysv_v2_opt(c_sym, alien_fn, params, ret_ty, tc_r15_p, on_err, out_p):
    nparams = xa_list_len(params)
    arg_cnts = xa_be_x64_count_param_tys(params, 0, 0)
    ngpr = head(arg_cnts)
    nfpr = tail(arg_cnts)
    m_slots = (nparams if (nparams > 0) else 1)
    base_off = al_wrap((-16 - al_wrap((m_slots * 8))))
    outer_off = al_wrap((base_off - 120))
    raw_frame = al_wrap((al_wrap((m_slots * 8)) + 128))
    frame_sz = (raw_frame if al_num_eq((raw_frame & 15), 0) else al_wrap((raw_frame + 8)))
    tc_offs = [208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064]
    l_fail = (".Ltramp_fail_" + c_sym)
    l_pr_ok = (".Ltramp_prok_" + c_sym)
    l_dn_ok = (".Ltramp_dnok_" + c_sym)
    l_pr_er = (".Ltramp_prer_" + c_sym)
    l_dn_er = (".Ltramp_dner_" + c_sym)
    l_gs_keep = (".Ltramp_gsk_" + c_sym)
    a0_pre = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (lambda __th_7: cons([12, 4, 152], __th_7))(cons([18, 15], __th_6))
                                            )(cons([18, 14], __th_5))
                                    )(cons([18, 13], __th_4))
                            )(cons([18, 12], __th_3))
                    )(cons([18, 5], __th_2))
            )(cons([18, 3], __th_1))
    )([[0, c_sym]])
    a0_g = xa_be_x64_tramp_save_gprs(0, (6 if (ngpr > 6) else ngpr), a0_pre)
    a0_f = xa_be_x64_tramp_save_fprs(0, (8 if (nfpr > 8) else nfpr), a0_g)
    a0 = cons([9, "rt_lib_enter"], a0_f)
    a1a = (lambda __th_1: (lambda __th_2: cons([5, "e", l_fail], __th_2))(cons([10, 0, 0], __th_1)))(a0)
    a1b = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (lambda __th_5: cons([4, 14, 7], __th_5))(cons([4, 3, 7], __th_4))
                                )(cons([70, 13, 70024], __th_3))
                        )(cons([70, 12, 70016], __th_2))
                )(cons([1, 15, 0], __th_1))
        )(a1a)
        if al_truthy(tc_r15_p)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (lambda __th_13: cons([4, 15, 7], __th_13))(cons([4, 14, 7], __th_12))
                                                                                                )(cons([4, 3, 7], __th_11))
                                                                                        )(cons([70, 13, 70024], __th_10))
                                                                                )(cons([70, 12, 70016], __th_9))
                                                                        )(cons([0, l_gs_keep], __th_8))
                                                                )(cons([71, 70032, 2], __th_7))
                                                        )(cons([5, "e", l_gs_keep], __th_6))
                                                )(cons([22, 2, 0], __th_5))
                                        )(cons([3, 4, 128, 11], __th_4))
                                )(cons([70, 11, 70032], __th_3))
                        )(cons([3, 4, 120, 0], __th_2))
                )(cons([3, 4, 112, 2], __th_1))
        )(a1a)
    )
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (lambda __th_6: cons([3, 5, outer_off, 10], __th_6))(cons([12, 4, frame_sz], __th_5))
                                    )(cons([20, m_slots], __th_4))
                            )(cons([1, 5, 4], __th_3))
                    )(cons([20, 0], __th_2))
            )(cons([1, 10, 4], __th_1))
    )(a1b)
    a2 = xa_be_x64_tramp_nil_slots(0, m_slots, a1)
    a4 = xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, out_p, a2)
    a5 = xa_be_x64_tramp_marshal_args_sysv(params, 0, 0, 0, 0, outer_off, c_sym, a4)
    a6 = xa_be_x64_tramp_load_alien_args(0, nparams, a5)
    a7 = (lambda __th_1: (lambda __th_2: cons([3, 5, -16, 0], __th_2))(cons([9, alien_fn], __th_1)))(a6)
    a8 = xa_be_x64_tramp_unmarshal_ret(ret_ty, outer_off, c_sym, a7)
    a11 = xa_be_x64_tramp_sysv_exit_onto_opt(c_sym, tc_offs, base_off, outer_off, nparams, tc_r15_p, out_p, a8)
    a12 = (a11 if al_truthy(tc_r15_p) else (cons([9, "__xa_x64_tramp_gs_rest"], a11) if al_truthy(out_p) else xa_be_x64_tramp_emit_gs_restore(l_pr_ok, l_dn_ok, a11)))
    a13 = (a12 if al_equal(ret_ty, "void") else (cons([95, 0, 10, 0], a12) if al_equal(ret_ty, "f64") else (cons([114, 0, 10, 0], a12) if al_equal(ret_ty, "f32") else cons([2, 0, 10, 0], a12))))
    a14 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (lambda __th_9: cons([21], __th_9))(cons([19, 3], __th_8))
                                                            )(cons([19, 5], __th_7))
                                                    )(cons([19, 12], __th_6))
                                            )(cons([19, 13], __th_5))
                                    )(cons([19, 14], __th_4))
                            )(cons([19, 15], __th_3))
                    )(cons([11, 4, 152], __th_2))
            )(cons([1, 4, 10], __th_1))
    )(a13)
    a17 = xa_be_x64_tramp_sysv_catch_onto_opt(c_sym, tc_offs, base_off, outer_off, tc_r15_p, out_p, a14)
    a18 = (a17 if al_truthy(tc_r15_p) else (cons([9, "__xa_x64_tramp_gs_rest"], a17) if al_truthy(out_p) else xa_be_x64_tramp_emit_gs_restore(l_pr_er, l_dn_er, a17)))
    a19 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, a18)
    a20 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (lambda __th_9: cons([21], __th_9))(cons([19, 3], __th_8))
                                                            )(cons([19, 5], __th_7))
                                                    )(cons([19, 12], __th_6))
                                            )(cons([19, 13], __th_5))
                                    )(cons([19, 14], __th_4))
                            )(cons([19, 15], __th_3))
                    )(cons([11, 4, 152], __th_2))
            )(cons([1, 4, 10], __th_1))
    )(a19)
    a22 = xa_be_x64_tramp_err_ret_onto(ret_ty, on_err, cons([0, l_fail], a20))
    a23 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (lambda __th_8: cons([21], __th_8))(cons([19, 3], __th_7))
                                                    )(cons([19, 5], __th_6))
                                            )(cons([19, 12], __th_5))
                                    )(cons([19, 13], __th_4))
                            )(cons([19, 14], __th_3))
                    )(cons([19, 15], __th_2))
            )(cons([11, 4, 152], __th_1))
    )(a22)
    return reverse(a23)

# Emit self-contained SysV x86-64 FFI v2 export-c / callback trampoline with explicit `:on-error` sentinel.
def xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, alien_fn, params, ret_ty, tc_r15_p, on_err):
    return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(c_sym, alien_fn, params, ret_ty, tc_r15_p, on_err, None)

# Count GPR and FP parameters in an export-c parameter list (`c-bytes` consumes 2 GPR slots), returning (cons ng nf).
def xa_be_x64_count_param_tys(params, ng, nf):
    if (params is None):
        return cons(ng, nf)
    else:
        fty = xa_be_x64_param_fty(head(params))
        if (al_equal(fty, "f64") or al_equal(fty, "f32")):
            return xa_be_x64_count_param_tys(tail(params), ng, al_wrap((nf + 1)))
        elif (al_equal(fty, "c-bytes") or al_equal(fty, "c-mut-bytes")):
            return xa_be_x64_count_param_tys(tail(params), al_wrap((ng + 2)), nf)
        else:
            return xa_be_x64_count_param_tys(tail(params), al_wrap((ng + 1)), nf)

# Emit x86-64 export-c trampoline IR with optional shared-helper outlining (`out-p`).
def xa_be_x64_emit_export_c_tramp_lbl_td_opt(export_decl, lib_pfx, flbl, td, out_p):
    c_sym = xa_ffi_exp_c_sym(export_decl)
    alien_fn = (flbl if stringp(flbl) else str(xa_ffi_exp_alien_fn(export_decl)))
    params = xa_ffi_exp_params(export_decl)
    ret_ty = str(xa_ffi_exp_ret(export_decl))
    on_err = xa_ffi_exp_on_error(export_decl)
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    tc_r15_p = (xa_tgt_tc_r15_p(td) if (not (td is None)) else None)
    if al_truthy(win64_p):
        return xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err)
    elif al_truthy(tc_r15_p):
        return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(c_sym, alien_fn, params, ret_ty, True, on_err, out_p)
    else:
        return xa_be_x64_emit_export_c_tramp_sysv_v2_opt(c_sym, alien_fn, params, ret_ty, None, on_err, out_p)

# Emit x86-64 export-c trampoline IR for target descriptor td (SysV 0..16, Android-x64 tc-r15, Win64).
def xa_be_x64_emit_export_c_tramp_lbl_td(export_decl, lib_pfx, flbl, td):
    return xa_be_x64_emit_export_c_tramp_lbl_td_opt(export_decl, lib_pfx, flbl, td, None)

# Push a catch-return barrier record {prev, rbp, rsp, rt_bad_ret} above the outer frames' records onto the reversed
# trampoline IR (gs:[208] is saved and restored by the caller on both exits), matching the SysV v1 export-c trampoline:
# nested catch-return frames never overwrite outer records and an escaping return-val traps into the catch path.
def xa_be_x64_tramp_catch_barrier_onto(c_sym, acc):
    l_cb_zero = (".Ltramp_cbz_" + c_sym)
    l_cb_chk = (".Ltramp_cbc_" + c_sym)
    l_cb_push = (".Ltramp_cbp_" + c_sym)
    __th_1 = acc
    __th_2 = cons([70, 1, 208], __th_1)
    __th_3 = cons([10, 1, 0], __th_2)
    __th_4 = cons([5, "e", l_cb_zero], __th_3)
    __th_5 = cons([14, 2, 1, 32], __th_4)
    __th_6 = cons([70, 0, 0], __th_5)
    __th_7 = cons([11, 0, 63392], __th_6)
    __th_8 = cons([22, 2, 0], __th_7)
    __th_9 = cons([5, "ne", l_cb_chk], __th_8)
    __th_10 = cons([70, 2, 0], __th_9)
    __th_11 = cons([11, 2, 66624], __th_10)
    __th_12 = cons([7, l_cb_push], __th_11)
    __th_13 = cons([0, l_cb_chk], __th_12)
    __th_14 = cons([70, 0, 0], __th_13)
    __th_15 = cons([11, 0, 69632], __th_14)
    __th_16 = cons([22, 2, 0], __th_15)
    __th_17 = cons([5, "ae", "rt_err_catch_depth"], __th_16)
    __th_18 = cons([7, l_cb_push], __th_17)
    __th_19 = cons([0, l_cb_zero], __th_18)
    __th_20 = cons([70, 2, 0], __th_19)
    __th_21 = cons([11, 2, 8704], __th_20)
    __th_22 = cons([0, l_cb_push], __th_21)
    __th_23 = cons([3, 2, 0, 1], __th_22)
    __th_24 = cons([3, 2, 8, 5], __th_23)
    __th_25 = cons([3, 2, 16, 4], __th_24)
    __th_26 = cons([15, 0, "rt_bad_ret"], __th_25)
    __th_27 = cons([3, 2, 24, 0], __th_26)
    return cons([71, 208, 2], __th_27)

# Clear this thread's ffi-last-err (TC[70048]) and, only on its 1 -> 0 transition, lock-decrement rt_lib_err_active
# inline (r10/r11 scratch, flags clobbered) as rt_ffi_clear_last_err does, with no call or extra runtime root: the
# count then equals the number of TCs holding an unread alien_last_error, which the TC-free leaf entry guard needs.
# Every SysV v2 entry and normal exit (`gs:` and `tc-r15`, exports and static callbacks) clears through it.
def xa_be_x64_tramp_clear_err_onto(l_skip, acc):
    __th_1 = acc
    __th_2 = cons([70, 11, 70048], __th_1)
    __th_3 = cons([28, 11, 11], __th_2)
    __th_4 = cons([5, "e", l_skip], __th_3)
    __th_5 = cons([150, 70048, 0], __th_4)
    __th_6 = cons([15, 11, "rt_lib_err_active"], __th_5)
    __th_7 = cons([4, 10, -1], __th_6)
    __th_8 = cons([72, 11, 0, 10], __th_7)
    return cons([0, l_skip], __th_8)

