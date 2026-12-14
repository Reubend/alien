# [Alien pure view (python) | 107 fns, 0 structs | 0 effectful]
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
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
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

# Accumulate 61-bit fixnum range failures for i64/int/u64/c-ptr leaf-entry C arguments into r11 without
# branching per argument; all C argument registers remain intact until the single guard branch completes.
# local
def xa_be_x64_tramp_leaf_cnt_i64(params, n):
    if (params is None):
        return n
    else:
        fty = xa_be_x64_param_fty(head(params))
        return xa_be_x64_tramp_leaf_cnt_i64(tail(params), (al_wrap((n + 1)) if (al_equal(fty, "i64") or al_equal(fty, "int")) else n))

# local
def xa_be_x64_tramp_leaf_chk_loop(params, gi, use_bias, lslow, acc):
    if (params is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        reg = nth(gi, [7, 6, 2, 1, 8, 9])
        if (al_truthy(use_bias) and (al_equal(fty, "i64") or al_equal(fty, "int"))):
            __th_1 = acc
            __th_2 = cons([148, 0, reg, 10, 0, 0], __th_1)
            __th_3 = cons([35, 0, 61], __th_2)
            __th_4 = cons([25, 11, 0], __th_3)
            return xa_be_x64_tramp_leaf_chk_loop(tail(params), al_wrap((gi + 1)), use_bias, lslow, __th_4)
        elif (al_equal(fty, "i64") or al_equal(fty, "int")):
            __th_1 = acc
            __th_2 = cons([1, 0, reg], __th_1)
            __th_3 = cons([34, 0, 3], __th_2)
            __th_4 = cons([36, 0, 3], __th_3)
            __th_5 = cons([27, 0, reg], __th_4)
            __th_6 = cons([25, 11, 0], __th_5)
            return xa_be_x64_tramp_leaf_chk_loop(tail(params), al_wrap((gi + 1)), use_bias, lslow, __th_6)
        elif (al_equal(fty, "u64") or al_equal(fty, "c-ptr")):
            __th_1 = acc
            __th_2 = cons([1, 0, reg], __th_1)
            __th_3 = cons([35, 0, 60], __th_2)
            __th_4 = cons([25, 11, 0], __th_3)
            return xa_be_x64_tramp_leaf_chk_loop(tail(params), al_wrap((gi + 1)), use_bias, lslow, __th_4)
        else:
            return xa_be_x64_tramp_leaf_chk_loop(tail(params), al_wrap((gi + 1)), use_bias, lslow, acc)

def xa_be_x64_tramp_leaf_chk_args(params, gi, lslow, acc):
    use_bias = (al_bool(al_num_eq(gi, 0)) and al_bool((xa_be_x64_tramp_leaf_cnt_i64(params, 0) >= 2)))
    acc0 = (cons([4, 10, 1152921504606846976], acc) if al_truthy(use_bias) else acc)
    return xa_be_x64_tramp_leaf_chk_loop(params, gi, use_bias, lslow, acc0)

# Tag range-checked leaf-entry C scalar arguments in place in the SysV GPRs (rdi..r9) exactly as the general
# trampoline marshals them: integers become x << 3 fixnums (i32 sign- and u32 zero-extended from the low 32 bits),
# a C _Bool becomes nil/t from its low byte only (r10/r11 scratch).
def xa_be_x64_tramp_leaf_tag_args(params, gi, acc):
    if (params is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        reg = nth(gi, [7, 6, 2, 1, 8, 9])
        if (al_equal(fty, "i64") or al_equal(fty, "int") or al_equal(fty, "u64") or al_equal(fty, "c-ptr")):
            return xa_be_x64_tramp_leaf_tag_args(tail(params), al_wrap((gi + 1)), cons([34, reg, 3], acc))
        elif al_equal(fty, "i32"):
            __th_1 = acc
            __th_2 = cons([145, 32, reg, reg], __th_1)
            __th_3 = cons([34, reg, 3], __th_2)
            return xa_be_x64_tramp_leaf_tag_args(tail(params), al_wrap((gi + 1)), __th_3)
        elif al_equal(fty, "u32"):
            __th_1 = acc
            __th_2 = cons([56, reg, reg], __th_1)
            __th_3 = cons([34, reg, 3], __th_2)
            return xa_be_x64_tramp_leaf_tag_args(tail(params), al_wrap((gi + 1)), __th_3)
        elif al_equal(fty, "bool"):
            __th_1 = acc
            __th_2 = cons([141, reg], __th_1)
            __th_3 = cons([28, reg, reg], __th_2)
            __th_4 = cons([4, 11, 7], __th_3)
            __th_5 = cons([16, 10, "rt_val_t"], __th_4)
            __th_6 = cons([76, "ne", 11, 10], __th_5)
            __th_7 = cons([1, reg, 11], __th_6)
            return xa_be_x64_tramp_leaf_tag_args(tail(params), al_wrap((gi + 1)), __th_7)
        else:
            raise RuntimeError(("xa-be-x64-tramp-leaf-tag-args: unsupported type: " + fty))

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

# Emit Win64 C-ABI export-c / callback trampoline with default zero error sentinel.
def xa_be_x64_emit_export_c_tramp_win64(c_sym, alien_fn, params, ret_ty):
    return xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, 0)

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

# Emit once-per-object shared SysV export-c TC save/restore (and `gs:` restore) leaf helpers.
def xa_be_x64_tramp_shared_helpers(tc_r15_p):
    tc_offs = [208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064]
    a1 = xa_be_x64_tramp_save_tc_ptr(tc_offs, 0, [[0, "__xa_x64_tramp_tc_save"]])
    a2 = xa_be_x64_tramp_rest_tc_ptr(tc_offs, 0, cons([0, "__xa_x64_tramp_tc_rest"], a1))
    a3 = (
        a2
        if al_truthy(tc_r15_p)
        else cons(
            [21],
            xa_be_x64_tramp_emit_gs_restore(".Ltramp_sh_gsp", ".Ltramp_sh_gsd", cons([0, "__xa_x64_tramp_gs_rest"], a2))
        )
    )
    return reverse(a3)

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

# Emit SysV FFI v2 TC entry setup with optional outlined TC-save helper (`out-p`). Both `gs:` and `tc-r15`
# admit the 4-slot fast path strictly when TC[70040]==TC[70072]==TC[70064]==0 and clear ffi-last-err through
# `xa-be-x64-tramp-clear-err-onto`, keeping rt_lib_err_active balanced on every export and callback.
def xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, out_p, acc):
    l_catch_r = (".Ltramp_catr_" + c_sym)
    l_reent_in = (".Ltramp_rin_" + c_sym)
    l_body = (".Ltramp_body_" + c_sym)
    l_catch_f = (".Ltramp_catf_" + c_sym)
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
    a_r1 = xa_be_x64_tramp_save_tc_opt(tc_offs, base_off, out_p, a_r0)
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

# Self-contained wrapper for `xa-be-x64-tramp-sysv-entry-onto-opt`.
def xa_be_x64_tramp_sysv_entry_onto(c_sym, tc_offs, base_off, tc_r15_p, acc):
    return xa_be_x64_tramp_sysv_entry_onto_opt(c_sym, tc_offs, base_off, tc_r15_p, None, acc)

# Emit SysV FFI v2 normal-return TC restoration with optional outlined TC-restore helper (`out-p`). Both `gs:` and
# `tc-r15` run the 4-slot fast exit (inline TC[70064]==0 guard) or 15-slot reentrant exit (inline TC[70064]==saved
# guard), clearing ffi-last-err through `xa-be-x64-tramp-clear-err-onto`.
def xa_be_x64_tramp_sysv_exit_onto_opt(c_sym, tc_offs, base_off, outer_off, nparams, tc_r15_p, out_p, acc):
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
    __th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, out_p, __th_1)
    __th_3 = xa_be_x64_tramp_clear_err_onto((".Ltramp_cexr_" + c_sym), __th_2)
    __th_4 = cons([71, 70016, 12], __th_3)
    __th_5 = cons([71, 70024, 13], __th_4)
    __th_6 = cons([70, 11, 70040], __th_5)
    __th_7 = cons([12, 11, 1], __th_6)
    __th_8 = cons([71, 70040, 11], __th_7)
    __th_9 = cons([2, 10, 5, outer_off], __th_8)
    return cons([0, l_epi_ok], __th_9)

# Self-contained wrapper for `xa-be-x64-tramp-sysv-exit-onto-opt`.
def xa_be_x64_tramp_sysv_exit_onto(c_sym, tc_offs, base_off, outer_off, nparams, tc_r15_p, acc):
    return xa_be_x64_tramp_sysv_exit_onto_opt(c_sym, tc_offs, base_off, outer_off, nparams, tc_r15_p, None, acc)

# Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined TC-restore helper (`out-p`);
# guards `mov r15, 7` on `(not tc-r15-p)` in BOTH fast and reentrant catch arms so r15=TC is never clobbered.
def xa_be_x64_tramp_sysv_catch_onto_opt(c_sym, tc_offs, base_off, outer_off, tc_r15_p, out_p, acc):
    l_catch_f = (".Ltramp_catf_" + c_sym)
    l_catch_r = (".Ltramp_catr_" + c_sym)
    l_epi_er = (".Ltramp_eper_" + c_sym)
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
    __th_2 = xa_be_x64_tramp_rest_tc_opt(tc_offs, base_off, out_p, __th_1)
    __th_3 = cons([150, 70048, 1], __th_2)
    __th_4 = cons([71, 70016, 12], __th_3)
    __th_5 = cons([71, 70024, 13], __th_4)
    __th_6 = cons([70, 11, 70040], __th_5)
    __th_7 = cons([12, 11, 1], __th_6)
    __th_8 = cons([71, 70040, 11], __th_7)
    __th_9 = cons([2, 10, 5, outer_off], __th_8)
    return cons([0, l_epi_er], __th_9)

# Self-contained wrapper for `xa-be-x64-tramp-sysv-catch-onto-opt`.
def xa_be_x64_tramp_sysv_catch_onto(c_sym, tc_offs, base_off, outer_off, tc_r15_p, acc):
    return xa_be_x64_tramp_sysv_catch_onto_opt(c_sym, tc_offs, base_off, outer_off, tc_r15_p, None, acc)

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

# Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with default zero error sentinel.
def xa_be_x64_emit_export_c_tramp_sysv_v2(c_sym, alien_fn, params, ret_ty, tc_r15_p):
    return xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, alien_fn, params, ret_ty, tc_r15_p, 0)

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

# Helper: true if any instruction in `ir` has opcode `op`.
# local
def xa_be_x64_st_has_op_p(ir, op):
    if (ir is None):
        return None
    elif al_num_eq(head(head(ir)), op):
        return True
    else:
        return xa_be_x64_st_has_op_p(tail(ir), op)

# Unit tests (positive and negative) for generalized dead in-place `movs{b,w,l}q` before equal/narrower stores.
def xa_be_x64_peep_sext_selftest():
    p1 = xa_be_x64_liveness_opt(
        [
            [135, 2, 0, 0],
            [145, 32, 2, 2],
            [14, 6, 1, -4],
            [148, 11, 0, 6, 1, 0],
            [135, 0, 11, 0],
            [136, 7, 0, 2],
            [21]
        ]
    )
    p2 = xa_be_x64_liveness_opt([[143, 2, 0, 0], [145, 16, 2, 2], [144, 7, 0, 2], [21]])
    p3 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [43, 7, 6, 2], [21]])
    n1 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [136, 7, 0, 2], [23, 0, 2], [21]])
    n2 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [136, 2, 0, 2], [21]])
    n3 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [3, 7, 0, 2], [21]])
    n4 = xa_be_x64_liveness_opt([[143, 2, 0, 0], [145, 16, 2, 2], [136, 7, 0, 2], [21]])
    n5 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [43, 7, 2, 2], [21]])
    if ((not al_truthy(xa_be_x64_st_has_op_p(p1, 145))) and
        (not al_truthy(xa_be_x64_st_has_op_p(p2, 145))) and
        (not al_truthy(xa_be_x64_st_has_op_p(p3, 145))) and
        al_truthy(xa_be_x64_st_has_op_p(n1, 145)) and
        al_truthy(xa_be_x64_st_has_op_p(n2, 145)) and
        al_truthy(xa_be_x64_st_has_op_p(n3, 145)) and
        al_truthy(xa_be_x64_st_has_op_p(n4, 145)) and
        al_truthy(xa_be_x64_st_has_op_p(n5, 145))):
        return True
    else:
        raise RuntimeError("x64 selftest: dead movs{b,w,l}q peephole regression")

# Unit tests (positive and negative) for non-zero guarded `bsf`/`bsr` `mov $imm, r11; cmove` elimination.
def xa_be_x64_peep_ctz_selftest():
    p1 = xa_be_x64_liveness_opt(
        [
            [28, 2, 2],
            [5, "e", ".Lz"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    )
    p2 = xa_be_x64_liveness_opt(
        [
            [10, 2, 0],
            [5, "e", ".Lz"],
            [4, 11, 127],
            [139, 0, 2],
            [76, "e", 0, 11],
            [33, 0, 63],
            [21],
            [0, ".Lz"],
            [4, 0, 64],
            [21]
        ]
    )
    p3 = xa_be_x64_liveness_opt(
        [
            [28, 1, 1],
            [5, "ne", ".Lhit"],
            [4, 0, 0],
            [21],
            [0, ".Lhit"],
            [4, 11, 64],
            [78, 0, 1],
            [76, "e", 0, 11],
            [21]
        ]
    )
    n1 = xa_be_x64_liveness_opt(
        [
            [28, 2, 2],
            [5, "ne", ".Lz"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    )
    n2 = xa_be_x64_liveness_opt(
        [
            [28, 6, 6],
            [5, "e", ".Lmid"],
            [28, 2, 2],
            [5, "e", ".Lz"],
            [0, ".Lmid"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    )
    n3 = xa_be_x64_liveness_opt(
        [
            [28, 6, 6],
            [5, "e", ".Lz"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    )
    n4 = xa_be_x64_liveness_opt(
        [
            [28, 2, 2],
            [5, "e", ".Lz"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [23, 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    )
    n5 = xa_be_x64_liveness_opt(
        [
            [28, 1, 1],
            [5, "ne", ".Lhit"],
            [7, ".Lhit"],
            [0, ".Lhit"],
            [4, 11, 64],
            [78, 0, 1],
            [76, "e", 0, 11],
            [21]
        ]
    )
    if ((not al_truthy(xa_be_x64_st_has_op_p(p1, 76))) and
        (not al_truthy(xa_be_x64_st_has_op_p(p2, 76))) and
        (not al_truthy(xa_be_x64_st_has_op_p(p3, 76))) and
        al_truthy(xa_be_x64_st_has_op_p(n1, 76)) and
        al_truthy(xa_be_x64_st_has_op_p(n2, 76)) and
        al_truthy(xa_be_x64_st_has_op_p(n3, 76)) and
        al_truthy(xa_be_x64_st_has_op_p(n4, 76)) and
        al_truthy(xa_be_x64_st_has_op_p(n5, 76))):
        return True
    else:
        raise RuntimeError("x64 selftest: non-zero bsf/bsr cmove peephole regression")

# AIR-L module for the 64-bit rotate idiom selftests (shared shape on both backends): three rotates (or, xor, add
# combines, both half orders) and seven near misses (counts not summing to 64, a half with a second use, two
# sources, an arithmetic shift, 32-bit operands, and BigInt `imm-i` counts past the fixnum range in either half,
# Neon 98cef53d MEDIUM-1) that must keep their shifts.
def xa_be_x64_rot_selftest_src():
    return "(air-module rot_mod\n     (func rot_p1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_p2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (b i64) (l.shr x (i 1)))\n         (= (a i64) (l.shl x (i 63)))\n         (= (d i64) (l.xor b a))\n         (ret d)))\n     (func rot_p3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 7)))\n         (= (b i64) (l.shr x (i 57)))\n         (= (d i64) (l.add b a))\n         (= (e i64) (l.mul d y))\n         (ret e)))\n     (func rot_n1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 32)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (= (e i64) (l.add d a))\n         (ret e)))\n     (func rot_n3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr y (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n4 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.sar x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n5 ((x i32)) -> (i32)\n       (attrs (effects) (caps))\n       (block entry ((x i32))\n         (= (a i32) (l.shl x (i 31)))\n         (= (b i32) (l.shr x (i 1)))\n         (= (d i32) (l.or a b))\n         (ret d)))\n     (func rot_n6 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 4611686018427387904)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n7 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i -9223372036854775808)))\n         (= (d i64) (l.or a b))\n         (ret d))))"

# Counts of the 64-bit rotates `(183 r k)` in an x86-64 IR list, in order.
# local
def xa_be_x64_st_ror64_cnts(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), 183)):
        return xa_be_x64_st_ror64_cnts(tail(ir), cons(nth(2, head(ir)), acc))
    else:
        return xa_be_x64_st_ror64_cnts(tail(ir), acc)

# The rotate idiom lowers to one `ror r64, 64-k` with no shift left over (full and fast RA), and every near miss
# keeps its shifts and gets no rotate. Op 183 sizes and encodes identically with the Win64 and tc-r15 (Android
# x86-64) object options, where op 182 is the 8-byte page-probe pseudo-op (Neon 98cef53d CRITICAL-1).
def xa_be_x64_rotate_selftest():
    pr = xa_air_parse_str(xa_be_x64_rot_selftest_src())
    full = (
        xa_be_x64_compile_mod(tail(pr), {}, xa_cmod_new(), None)
        if al_truthy(head(pr))
        else xa_air_err("rot parse")
    )
    fast = (
        xa_be_x64_compile_mod(tail(pr), {}, xa_cmod_new(), True)
        if al_truthy(head(pr))
        else xa_air_err("rot parse")
    )
    fi = (None if al_truthy(xa_air_err_p(full)) else nth(0, tail(full)))
    ai = (None if al_truthy(xa_air_err_p(fast)) else nth(0, tail(fast)))
    r9 = [183, 9, 33]
    if ((not al_truthy(xa_air_err_p(full))) and
        (not al_truthy(xa_air_err_p(fast))) and
        al_equal(xa_be_x64_st_ror64_cnts(nth(0, fi), None), [33]) and
        al_equal(xa_be_x64_st_ror64_cnts(nth(1, fi), None), [1]) and
        al_equal(xa_be_x64_st_ror64_cnts(nth(2, fi), None), [57]) and
        al_equal(xa_be_x64_st_ror64_cnts(nth(0, ai), None), [33]) and
        al_equal(xa_be_x64_st_ror64_cnts(nth(2, ai), None), [57]) and
        (not al_truthy(xa_be_x64_st_has_op_p(nth(0, fi), 34))) and
        (not al_truthy(xa_be_x64_st_has_op_p(nth(0, fi), 35))) and
        (not al_truthy(xa_be_x64_st_has_op_p(nth(1, fi), 34))) and
        (not al_truthy(xa_be_x64_st_has_op_p(nth(1, fi), 35))) and
        (xa_be_x64_st_ror64_cnts(nth(3, fi), None) is None) and
        al_truthy(xa_be_x64_st_has_op_p(nth(3, fi), 35)) and
        (xa_be_x64_st_ror64_cnts(nth(4, fi), None) is None) and
        al_truthy(xa_be_x64_st_has_op_p(nth(4, fi), 35)) and
        (xa_be_x64_st_ror64_cnts(nth(5, fi), None) is None) and
        al_truthy(xa_be_x64_st_has_op_p(nth(5, fi), 35)) and
        (xa_be_x64_st_ror64_cnts(nth(6, fi), None) is None) and
        al_truthy(xa_be_x64_st_has_op_p(nth(6, fi), 36)) and
        (xa_be_x64_st_ror64_cnts(nth(7, fi), None) is None) and
        (xa_be_x64_st_ror64_cnts(nth(8, fi), None) is None) and
        (xa_be_x64_st_ror64_cnts(nth(9, fi), None) is None) and
        (xa_be_x64_st_ror64_cnts(nth(8, ai), None) is None) and
        (xa_be_x64_st_ror64_cnts(nth(9, ai), None) is None) and
        al_num_eq(xa_inst_size(r9, 0), 4) and
        al_num_eq(xa_inst_size_opts(r9, 0, True), 4) and
        al_equal(xa_enc_inst_raw_opts(r9, 0, {}, None, True, True), xa_enc_ror64_raw(9, 33, None)) and
        al_equal(xa_enc_inst_raw_opts(r9, 0, {}, None, None, True), xa_enc_inst_raw(r9, 0, {}, None))):
        return True
    else:
        raise RuntimeError("x64 selftest: 64-bit rotate idiom (ror r64) regression")

# Helper: build a stub AIR-L instruction with op and optional symbolic callee arg.
# local
def xa_be_x64_st_nhr_ins(op, callee):
    return xa_air_mk_inst(
        None,
        op,
        (None if (callee is None) else [[sym("imm-sym"), callee]]),
        None,
        None,
        None
    )

# Helper: build a minimal one-block AIR-L function from an explicit instruction list.
# local
def xa_be_x64_st_nhr_fn(name, insts):
    return xa_air_mk_fn(
        name,
        None,
        None,
        None,
        None,
        [xa_air_mk_blk(None, None, None, insts, xa_air_mk_term(sym("ret"), None, None, None), None)],
        None,
        None,
        None,
        None
    )

# Selftest: no-heap-regs GFP rejects hp/hl-reading RT helpers, l.arena.*, and transitive non-tail callers.
def xa_be_x64_nhr_harden_selftest():
    fn_pure = xa_be_x64_st_nhr_fn("nhr_pure", None)
    fn_okcall = xa_be_x64_st_nhr_fn("nhr_okcall", [xa_be_x64_st_nhr_ins(sym("call"), "nhr_pure")])
    fn_sbuf = xa_be_x64_st_nhr_fn("nhr_sbuf", [xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_w1d_strbuf_writable")])
    fn_eq = xa_be_x64_st_nhr_fn("nhr_eq", [xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_b_equal")])
    fn_map = xa_be_x64_st_nhr_fn("nhr_map", [xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_b_map_get")])
    fn_ar = xa_be_x64_st_nhr_fn("nhr_ar", [xa_be_x64_st_nhr_ins(sym("l.arena.enter"), None)])
    fn_badcall = xa_be_x64_st_nhr_fn("nhr_badcall", [xa_be_x64_st_nhr_ins(sym("call"), "nhr_eq")])
    fn_dot = xa_be_x64_st_nhr_fn("nhr_dot", [
        xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_b_f64_vec_dot_u"),
        xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_b_f64_vec_sum_u")
    ])
    fn_axpy = xa_be_x64_st_nhr_fn("nhr_axpy", [xa_be_x64_st_nhr_ins(sym("call.rt"), "rt_fbip_f64_vec_axpy_u")])
    m = xa_be_x64_compute_nhr_fns([fn_pure, fn_okcall, fn_sbuf, fn_eq, fn_map, fn_ar, fn_badcall, fn_dot, fn_axpy])
    if (al_truthy(m) and
        ("nhr_pure" in m) and
        ("nhr_okcall" in m) and
        (not ("nhr_sbuf" in m)) and
        (not ("nhr_eq" in m)) and
        (not ("nhr_map" in m)) and
        (not ("nhr_ar" in m)) and
        (not ("nhr_badcall" in m)) and
        ("nhr_dot" in m) and
        (not ("nhr_axpy" in m))):
        return True
    else:
        raise RuntimeError("x64 selftest: no-heap-regs hardening regression")

# Shared AIR-L fixture exercising exact-width volatile load/store, hardware I/O fences, and legacy fences.
def xa_be_x64_mmio_selftest_src():
    return "(air-module mmio_be_st\n     (func mmio_rw32 ((p ptr) (v i32)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v i32))\n         (l.store.vol (type i32) p (i 4) v)\n         (l.fence io-rel)\n         (= (r32 i32) (l.load.vol (type i32) p (i 0)))\n         (= (r64 i64) (l.zext (type i64) r32))\n         (l.fence (ord io-acq))\n         (ret r64)))\n     (func mmio_rw64 ((p ptr) (v0 i64) (v1 i64)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v0 i64) (v1 i64))\n         (l.store.vol (type i64) p (i 0) v0)\n         (l.store.vol (type i64) p (i 8) v1)\n         (l.fence (attr ordering \"io-seq\"))\n         (= (d0 i64) (l.load.vol (type i64) p (i 0)))\n         (= (d1 i64) (l.load.vol (type i64) p (i 0)))\n         (ret d1)))\n     (func mmio_pair64 ((p ptr)) -> (i64)\n       (attrs (effects read sync) (caps))\n       (block entry ((p ptr))\n         (= (a i64) (l.load.vol (type i64) p (i 0)))\n         (= (b i64) (l.load.vol (type i64) p (i 8)))\n         (= (s i64) (l.add a b))\n         (ret s)))\n     (func fence_legacy ((p ptr)) -> (i64)\n       (attrs (effects write sync) (caps))\n       (block entry ((p ptr))\n         (l.fence (ord sc))\n         (l.fence (ord acq))\n         (l.fence (ord rel))\n         (ret (i 0)))))"

# Count non-rbp x86-64 loads (`op 2`) or stores (`op 3`/`142`) in an IR list for MMIO preservation checks.
# local
def xa_be_x64_st_nonfp_mem_cnt(ir, store_p, n):
    if (ir is None):
        return n
    else:
        ins = head(ir)
        op = head(ins)
        hit = (
            (
                (al_bool(al_num_eq(op, 3)) or al_bool(al_num_eq(op, 142))) and
                al_bool((not al_num_eq(nth(1, ins), 5)))
            )
            if al_truthy(store_p)
            else (al_bool(al_num_eq(op, 2)) and al_bool((not al_num_eq(nth(2, ins), 5))))
        )
        return xa_be_x64_st_nonfp_mem_cnt(tail(ir), store_p, (al_wrap((n + 1)) if al_truthy(hit) else n))

# Collect opcode-186 fence kinds in order from an x86-64 IR list.
# local
def xa_be_x64_st_fence_kinds(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), 186)):
        return xa_be_x64_st_fence_kinds(tail(ir), cons(nth(1, head(ir)), acc))
    else:
        return xa_be_x64_st_fence_kinds(tail(ir), acc)

# Verify x86-64 lowering, peephole preservation, encoding, and sanity checks for volatile MMIO ops and op 186 fences.
def xa_be_x64_mmio_selftest():
    pr = xa_air_parse_str(xa_be_x64_mmio_selftest_src())
    full = (
        xa_be_x64_compile_mod(tail(pr), {}, xa_cmod_new(), None)
        if al_truthy(head(pr))
        else xa_air_err("mmio parse")
    )
    fast = (
        xa_be_x64_compile_mod(tail(pr), {}, xa_cmod_new(), True)
        if al_truthy(head(pr))
        else xa_air_err("mmio parse")
    )
    fi = (None if al_truthy(xa_air_err_p(full)) else nth(0, tail(full)))
    ai = (None if al_truthy(xa_air_err_p(fast)) else nth(0, tail(fast)))
    rw32 = (None if (fi is None) else nth(0, fi))
    rw64 = (None if (fi is None) else nth(1, fi))
    rw64_p = (None if (rw64 is None) else xa_peephole_o2(rw64))
    leg = (None if (fi is None) else nth(3, fi))
    if ((not al_truthy(xa_air_err_p(full))) and
        (not al_truthy(xa_air_err_p(fast))) and
        al_truthy(xa_be_x64_st_has_op_p(rw32, 136)) and
        al_truthy(xa_be_x64_st_has_op_p(rw32, 135)) and
        (not al_truthy(xa_be_x64_st_has_op_p(rw32, 73))) and
        al_equal(xa_be_x64_st_fence_kinds(rw32, None), [1, 0]) and
        al_equal(xa_be_x64_st_fence_kinds(nth(0, ai), None), [1, 0]) and
        al_equal(xa_be_x64_st_fence_kinds(rw64, None), [2]) and
        al_num_eq(xa_be_x64_st_nonfp_mem_cnt(rw64, True, 0), 2) and
        al_num_eq(xa_be_x64_st_nonfp_mem_cnt(rw64, None, 0), 2) and
        al_num_eq(xa_be_x64_st_nonfp_mem_cnt(rw64_p, None, 0), 2) and
        al_truthy(xa_be_x64_st_has_op_p(leg, 73)) and
        (xa_be_x64_st_fence_kinds(leg, None) is None) and
        al_num_eq(xa_op_id("fence"), 186) and
        al_num_eq(xa_inst_size([186, 0], 0), 3) and
        al_num_eq(xa_inst_size_opts([186, 2], 0, True), 3) and
        al_equal(xa_enc_inst_raw([186, 0], 0, {}, None), [xa_pk3(15, 174, 232)]) and
        al_equal(xa_enc_inst_raw([186, 1], 0, {}, None), [xa_pk3(15, 174, 248)]) and
        al_equal(xa_enc_inst_raw([186, 2], 0, {}, None), [xa_pk3(15, 174, 240)]) and
        al_equal(xa_gas_inst([186, 0]), "  lfence\n") and
        al_equal(xa_gas_inst([186, 1]), "  sfence\n") and
        al_equal(xa_gas_inst([186, 2]), "  mfence\n") and
        (xa_be_x64_chk_one_inst([186, 0], 0, None) is None) and
        (xa_be_x64_chk_one_inst([186, 1], 0, None) is None) and
        (xa_be_x64_chk_one_inst([186, 2], 0, None) is None) and
        (not (xa_be_x64_chk_one_inst([186, 3], 0, None) is None)) and
        (xa_be_x64_chk_one_inst([184, 0, 1], 0, None) is None) and
        (xa_be_x64_chk_one_inst([185, 8, 1], 0, None) is None) and
        al_num_eq(xa_inst_size([184, 0, 1], 0), 4) and
        al_num_eq(xa_inst_size([185, 8, 1], 0), 5)):
        return True
    else:
        raise RuntimeError("x64 selftest: MMIO volatile load/store and op 186 fence regression")

# Verify exact CFG-sound CRF `cs -> r11` demotion across positive (loop, disjoint r11, dead-before-call)
# and negative (live-across-call, live-on-entry, r11 overlap, dead-write clobber, same-ins, mov-ripr) shapes.
def xa_be_x64_crf_demote_selftest():
    kept = [cons(-16, 3)]
    p_loop = [
        [0, "f1"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [0, 1],
        [23, 0, 3],
        [12, 6, 1],
        [28, 6, 6],
        [5, "g", 1],
        [14, 11, 7, 8],
        [2, 0, 11, 0],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    p_call = [
        [0, "f2"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [148, 3, 7, 6, 0, 0],
        [3, 3, 8, 0],
        [9, "xfn_cal"],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    n_call = [
        [0, "f3"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [9, "xfn_cal"],
        [23, 0, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    n_ent = [
        [0, "f4"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [23, 0, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    n_ovl = [
        [0, "f5"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [1, 11, 6],
        [23, 0, 3],
        [23, 0, 11],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    n_dwcs = [
        [0, "f6"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 11, 6],
        [4, 3, 9],
        [1, 0, 11],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    n_dw11 = [
        [0, "f7"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [4, 11, 9],
        [1, 0, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    n_both = [
        [0, "f8"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 11, 7],
        [1, 3, 11],
        [1, 0, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    n_ripr = [
        [0, "f9"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [17, "xg", 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    r1 = xa_be_x64_crf_demote_loop(p_loop, kept, {}, None)
    r2 = xa_be_x64_crf_demote_loop(p_call, kept, {}, None)
    if ((tail(r1) is None) and
        al_equal(nth(6, head(r1)), [1, 11, 7]) and
        al_equal(nth(8, head(r1)), [23, 0, 11]) and
        (tail(r2) is None) and
        al_equal(nth(6, head(r2)), [148, 11, 7, 6, 0, 0]) and
        al_equal(nth(7, head(r2)), [3, 11, 8, 0]) and
        al_equal(tail(xa_be_x64_crf_demote_loop(n_call, kept, {}, None)), kept) and
        al_equal(tail(xa_be_x64_crf_demote_loop(n_ent, kept, {}, None)), kept) and
        al_equal(tail(xa_be_x64_crf_demote_loop(n_ovl, kept, {}, None)), kept) and
        al_equal(tail(xa_be_x64_crf_demote_loop(n_dwcs, kept, {}, None)), kept) and
        al_equal(tail(xa_be_x64_crf_demote_loop(n_dw11, kept, {}, None)), kept) and
        al_equal(tail(xa_be_x64_crf_demote_loop(n_both, kept, {}, None)), kept) and
        al_equal(tail(xa_be_x64_crf_demote_loop(n_ripr, kept, {}, None)), kept)):
        return True
    else:
        raise RuntimeError("x64 selftest: CRF cs->r11 demotion regression")

# Fixture: a framed allocation-free leaf after the forward peephole folded its epilogue reloads of the never-written
# `r12`/`r13`, behind a prologue `push-i hdr`. It saves `rbx` (reloaded), `r12`, `r13` and a scratch `rbx` copy at
# `-56` (never read), then guard-traps to rt_err_i64_val.
# local
def xa_be_x64_st_dss_nhr_ir(hdr):
    return [
        [0, "f_nhr"],
        [18, 5],
        [1, 5, 4],
        [20, hdr],
        [12, 4, 56],
        [3, 5, -16, 3],
        [3, 5, -40, 12],
        [3, 5, -48, 13],
        [3, 5, -56, 3],
        [13, 6, 7],
        [5, "ne", 1],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, 1],
        [1, 7, 6],
        [9, "rt_err_i64_val"],
        [75]
    ]

# Dead-slot-store elimination over xa-be-x64-st-dss-nhr-ir `hdr`: the kept-store flags of slots -40, -48 and -56.
# local
def xa_be_x64_st_dss_nhr_kept(hdr):
    ir = xa_be_x64_st_dss_nhr_ir(hdr)
    out = xa_be_x64_dss_filter(ir, -8, -1000000000, xa_be_x64_dss_scan(ir, {}), None)
    return [
        xa_be_x64_ir_has_exact_op_p(out, [3, 5, -40, 12]),
        xa_be_x64_ir_has_exact_op_p(out, [3, 5, -48, 13]),
        xa_be_x64_ir_has_exact_op_p(out, [3, 5, -56, 3])
    ]

# Selftest: dead-slot-store elimination keeps the `r12`/`r13` save slots a no-heap-regs header declares (an error trap
# makes rt_restore_heap_regs reload them, so dropping a save leaves it loading stale stack bytes into r12/r13), drops
# them under a plain `push-i 0` header, drops dead local emergency scratch saves even with variadic GC-slot `lea` or
# another block's `movsd` scratch reuse, and still bails on `lea` into `[safe-slot-min, gc-floor)`.
def xa_be_x64_dss_nhr_selftest():
    emg_ir = [
        [0, "f_emg"],
        [18, 5],
        [1, 5, 4],
        [20, 2],
        [12, 4, 48],
        [3, 5, -48, 1],
        [1, 1, 7],
        [3, 5, -40, 1],
        [2, 1, 5, -48],
        [3, 5, -48, 1],
        [1, 1, 6],
        [3, 5, -32, 1],
        [2, 1, 5, -48],
        [14, 6, 5, -24],
        [4, 7, 1],
        [9, "rt_b_string_append"],
        [0, 9],
        [96, 5, -48, 0],
        [95, 0, 5, -48],
        [2, 0, 5, -40],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    emg_out = xa_be_x64_liveness_opt_r3(emg_ir, None, None, None, -1000000000, None)
    dss_gc_lea = xa_be_x64_dss_scan_ex([[14, 6, 5, -24], [3, 5, -48, 1], [21]], -24, -1000000000, {})
    dss_raw_lea = xa_be_x64_dss_scan_ex([[14, 6, 5, -48], [3, 5, -48, 1], [21]], -24, -1000000000, {})
    dss_fr = [
        sym("x64-frame"),
        True,
        None,
        4,
        0,
        5,
        0,
        None,
        None,
        {},
        -80,
        -96,
        -112,
        -128,
        144,
        144,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {},
        None,
        0,
        True
    ]
    dss_catch_str = xa_be_x64_dead_slot_stores(
        [
            [0, "f_dss_catch_s"],
            [3, 5, -56, 3],
            [15, 0, ".Lh"],
            [9, "xfn_risky"],
            [7, ".Lok"],
            [0, ".Lok"],
            [21],
            [0, ".Lh"],
            [2, 0, 5, -56],
            [21]
        ],
        dss_fr,
        -1000000000,
        None
    )
    dss_catch_int = xa_be_x64_dead_slot_stores(
        [
            [0, "f_dss_catch_i"],
            [3, 5, -56, 3],
            [15, 0, 7],
            [9, "xfn_risky"],
            [7, 8],
            [0, 8],
            [21],
            [0, 7],
            [2, 0, 5, -56],
            [21]
        ],
        dss_fr,
        -1000000000,
        None
    )
    dss_cfg_dead = xa_be_x64_dead_slot_stores(
        [
            [0, "f_dss_cfg_dead"],
            [3, 5, -56, 3],
            [7, ".Lb1"],
            [0, ".Lb1"],
            [3, 5, -56, 1],
            [2, 0, 5, -56],
            [21]
        ],
        dss_fr,
        -1000000000,
        None
    )
    dss_ufr = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        ["rbx", "r14", "r15"],
        [cons("rbx", -16), cons("r14", -24), cons("r15", -32)],
        {},
        -48,
        -64,
        -80,
        -96,
        96,
        104,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        8,
        {},
        None,
        0,
        True
    ]
    dss_trap = xa_be_x64_dead_slot_stores(
        [
            [0, "f_dss_trap"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 96],
            [3, 5, -16, 3],
            [3, 5, -24, 14],
            [3, 5, -32, 15],
            [3, 5, -40, 1],
            [70, 3, 528],
            [9, "rt_err_type"],
            [75]
        ],
        dss_ufr,
        -1000000000,
        None
    )
    if (al_equal(xa_be_x64_st_dss_nhr_kept(1515870806), [True, True, None]) and
        al_equal(xa_be_x64_st_dss_nhr_kept(1515870800), [True, None, None]) and
        al_equal(xa_be_x64_st_dss_nhr_kept(1515870726), [None, True, None]) and
        al_equal(xa_be_x64_st_dss_nhr_kept(0), [None, None, None]) and
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(emg_out, [3, 5, -48, 1]))) and
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(emg_out, [2, 1, 5, -48]))) and
        (not al_eq(dss_gc_lea, sym("bail"))) and
        al_eq(dss_raw_lea, sym("bail")) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(dss_catch_str, [3, 5, -56, 3])) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(dss_catch_int, [3, 5, -56, 3])) and
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(dss_cfg_dead, [3, 5, -56, 3]))) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(dss_cfg_dead, [3, 5, -56, 1])) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(dss_trap, [3, 5, -16, 3])) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(dss_trap, [3, 5, -24, 14])) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(dss_trap, [3, 5, -32, 15])) and
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(dss_trap, [3, 5, -40, 1])))):
        return True
    else:
        raise RuntimeError("x64 selftest: dead-slot-store / emergency-scratch liveness regression failed")

# Golden SIB vector move encodings `(ins . hex)` (xa-enc-vsib-raw): rbp / r13 bases at disp 0 keep a disp8 0, rsp /
# r12 bases and r12 / r13 indexes, REX.R/X/B and VEX ~R/~X/~B, disp8 and disp32, both SSE and both VEX.256 kinds.
# local
def xa_be_x64_st_vsib_golden():
    return [
        cons([210, 0, 0, 1, 0, 0, 0], "660f100408"),
        cons([210, 15, 5, 1, 0, 0, 0], "66440f107c0d00"),
        cons([210, 0, 13, 0, 0, 0, 1], "f3410f6f440500"),
        cons([210, 8, 13, 12, -129, 3, 1], "f3470f6f84e57fffffff"),
        cons([211, 4, 0, 7, 127, 3, 0], "660f117cc47f"),
        cons([211, 12, 13, 15, 128, 0, 3], "c4017e7fbc2c80000000"),
        cons([210, 0, 0, 1, 0, 0, 2], "c4e17d100408")
    ]

# True when every golden case of `gs` passes the MIR checker and encodes to its bytes at its size-table length.
# local
def xa_be_x64_st_vsib_golden_ok(gs):
    if (gs is None):
        return True
    elif al_truthy((
        lambda chs:
            (
                al_equal(xa_chunks_to_hex_safe(reverse(chs)), tail(head(gs))) and
                (
                    al_bool(al_num_eq(xa_inst_size(head(head(gs)), 0), xa_enc_chunks_len(chs, 0))) and
                    al_bool((xa_be_x64_chk_one_inst(head(head(gs)), 0, None) is None))
                )
            )
    )(xa_enc_inst_raw(head(head(gs)), 0, {}, None))):
        return xa_be_x64_st_vsib_golden_ok(tail(gs))
    else:
        return None

# Size-table mismatches (from `bad`) over encodings n..16127 of the SIB vector move matrix: bases {rax, rbp, rsp, r8,
# r12, r13} x indexes {rax, rcx, rbp, r8, r12, r13} x xmm {0, 7, 8, 15} x scales {1, 8} x displacements {0, 8, 127,
# 128, -128, -129, 4096} x kinds 0..3 x load / store.
# local
def xa_be_x64_st_vsib_matrix(n, bad):
    if (n >= 16128):
        return bad
    else:
        q1 = al_wrap((n // 6))
        q2 = al_wrap((q1 // 6))
        q3 = al_wrap((q2 // 4))
        q4 = al_wrap((q3 // 2))
        q5 = al_wrap((q4 // 7))
        b = nth((n % 6), [0, 5, 4, 8, 12, 13])
        i = nth((q1 % 6), [0, 1, 5, 8, 12, 13])
        x = nth((q2 % 4), [0, 7, 8, 15])
        sc = al_wrap((3 * (q3 % 2)))
        d = nth((q4 % 7), [0, 8, 127, 128, -128, -129, 4096])
        k = (q5 % 4)
        ins = ([210, x, b, i, d, sc, k] if al_num_eq(al_wrap((q5 // 4)), 0) else [211, b, i, x, d, sc, k])
        return xa_be_x64_st_vsib_matrix(al_wrap((n + 1)), (
            bad
            if al_num_eq(xa_inst_size(ins, 0), xa_enc_chunks_len(xa_enc_inst_raw(ins, 0, {}, None), 0))
            else al_wrap((bad + 1))
        ))

# Vector address selection (xa-be-x64-v-mem-addr) over vregs b (r13), i (r12), sp (rsp) and a spilled s: `(base idx
# disp sc)` with the scratch-r11 load it emits, or nil when the address needs the slow path.
# local
def xa_be_x64_st_vsib_addr(ob, oo, ext):
    fr = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        {},
        -16,
        -24,
        -32,
        -40,
        48,
        48,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {}
    ]
    vm = map_put(map_put(map_put(map_put({}, "s", 3), "sp", 2), "i", 1), "b", 0)
    lm = map_put(map_put(map_put(map_put({}, 3, [sym("gc-slot"), 2]), 2, "rsp"), 1, "r12"), 0, "r13")
    ad = xa_be_x64_v_mem_addr(ob, oo, ext, lm, vm, fr, [None, None, xa_cmod_new()])
    if (ad is None):
        return None
    else:
        return [nth(0, ad), nth(1, ad), nth(2, ad), nth(3, ad), nth(0, nth(4, ad))]

# AIR fixture for the vector offset fold (xa-be-x64-vsib-fold-fn): o and p fold into their vector uses, q keeps a
# non-vector use and r is returned, so both stay.
# local
def xa_be_x64_st_vsib_fold_src():
    return "(air-module vf\n     (func vf ((b val) (x i64) (y i64)) -> (i64)\n       (attrs (effects read write) (caps))\n       (block entry ((b val) (x i64) (y i64))\n         (= (o i64) (l.add x (i 24)))\n         (= (p i64) (l.sub x (i 8)))\n         (= (q i64) (l.add (i 16) y))\n         (= (r i64) (l.add y (i 8)))\n         (= (v (v f64 2)) (v.load (type (v f64 2)) b o))\n         (v.store (type (v f64 2)) b p v)\n         (= (w (v f64 2)) (v.load (type (v f64 2)) b q))\n         (= (z i64) (l.add r q))\n         (ret z))))"

# Selftest of the SIB vector moves 210 / 211: golden encodings, the size table over the whole encoding matrix, MIR
# checker rejections (rsp index, kind, scale), address selection (swap, spill, displacement limits) and the fold.
def xa_be_x64_vsib_selftest():
    pr = xa_air_parse_str(xa_be_x64_st_vsib_fold_src())
    fn0 = (head(xa_air_mod_funcs(tail(pr))) if al_truthy(head(pr)) else None)
    fn1 = (None if (fn0 is None) else xa_be_x64_vsib_fold_fn(fn0))
    ins1 = (None if (fn1 is None) else xa_air_blk_insts(xa_air_fn_blocks(fn1)[0]))
    vt1 = (None if (fn1 is None) else xa_air_fn_valtbl(fn1))
    if (al_truthy(xa_be_x64_st_vsib_golden_ok(xa_be_x64_st_vsib_golden())) and
        al_num_eq(xa_be_x64_st_vsib_matrix(0, 0), 0) and
        (not (xa_be_x64_chk_one_inst([210, 0, 8, 4, 0, 0, 0], 0, None) is None)) and
        (not (xa_be_x64_chk_one_inst([211, 8, 4, 0, 0, 0, 1], 0, None) is None)) and
        (not (xa_be_x64_chk_one_inst([210, 0, 8, 1, 0, 0, 4], 0, None) is None)) and
        (not (xa_be_x64_chk_one_inst([211, 8, 1, 0, 0, 4, 0], 0, None) is None)) and
        al_equal(xa_be_x64_st_vsib_addr([sym("var"), "b"], [sym("var"), "i"], None), [13, 12, 0, 0, None]) and
        al_equal(xa_be_x64_st_vsib_addr([sym("var"), "b"], [sym("var"), "i"], [[sym("imm-i"), -129]]), [13, 12, -129, 0, None]) and
        al_equal(xa_be_x64_st_vsib_addr([sym("var"), "b"], [sym("var"), "sp"], None), [4, 13, 0, 0, None]) and
        al_equal(xa_be_x64_st_vsib_addr([sym("var"), "s"], [sym("var"), "i"], [[sym("imm-i"), 8]]), [11, 12, 8, 0, [[2, 11, 5, -32]]]) and
        al_equal(xa_be_x64_st_vsib_addr([sym("var"), "b"], [sym("imm-i"), 4096], None), [13, -1, 4096, 0, None]) and
        (xa_be_x64_st_vsib_addr([sym("var"), "b"], [sym("imm-i"), 4294967296], None) is None) and
        (xa_be_x64_st_vsib_addr([sym("var"), "b"], [sym("var"), "i"], [[sym("imm-i"), 2147483648]]) is None) and
        (xa_be_x64_st_vsib_addr([sym("var"), "s"], [sym("var"), "s"], None) is None) and
        (not (ins1 is None)) and
        al_num_eq(al_len(ins1), 6) and
        al_equal(tail(xa_air_inst_args(ins1[2])), [[sym("var"), "b"], [sym("var"), "x"], [sym("imm-i"), 24]]) and
        al_equal(tail(xa_air_inst_args(ins1[3])), [[sym("var"), "b"], [sym("var"), "x"], [sym("var"), "v"], [sym("imm-i"), -8]]) and
        al_equal(tail(xa_air_inst_args(ins1[4])), [[sym("var"), "b"], [sym("var"), "q"]]) and
        (xa_air_v_val_entry("o", vt1) is None) and
        al_equal(nth(4, xa_air_v_val_entry("z", vt1)), 5)):
        return True
    else:
        raise RuntimeError("x64 selftest: SIB vector move (210 / 211) encoding, selection or offset fold regression")

# AIR fixture of the 256-bit `f64` lowerings the dual-width loop vectorizer emits: loads, broadcasts of a parameter and
# of an immediate, `v.sub`, `v.div`, `v.sqrt`, `v.mul`, a store, `v.zeroupper`, and the `avx2-fma` CPU select.
# local
def xa_be_x64_st_avx2_src():
    return "(air-module avx2_ops (attrs privileged)\n     (func t_v4 ((p ptr) (k f64)) -> (i64)\n       (attrs (effects read write sync) noguard)\n       (block b0 ((p ptr) (k f64))\n         (= (h b1) (l.cpu.has (sym avx2-fma)))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p (i 0)))\n         (= (b (vec f64 4)) (v.load (type (vec f64 4)) p (i 32)))\n         (= (c (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (d (vec f64 4)) (v.broadcast (type (vec f64 4)) (f 0.5)))\n         (= (e (vec f64 4)) (v.sub a b))\n         (= (f (vec f64 4)) (v.div e c))\n         (= (g (vec f64 4)) (v.sqrt f))\n         (= (q (vec f64 4)) (v.mul g d))\n         (v.store (type (vec f64 4)) p (i 64) q)\n         (v.zeroupper)\n         (= (r i64) (l.zext (type i64) h))\n         (ret r))))"

# True when some IR list of `irs` contains opcode `op`.
# local
def xa_be_x64_st_irs_op_p(irs, op: int):
    if (irs is None):
        return None
    elif al_truthy(xa_be_x64_ir_has_op_p(head(irs), op)):
        return True
    else:
        return xa_be_x64_st_irs_op_p(tail(irs), op)

# True when IR list `ir` loads the cached `rt_has_avx2_fma` flag into a GPR (`(16 r "rt_has_avx2_fma")`).
# local
def xa_be_x64_st_avx2_flag_p(ir):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and
        al_num_eq(head(head(ir)), 16) and
        al_equal(nth(2, head(ir)), "rt_has_avx2_fma")):
        return True
    else:
        return xa_be_x64_st_avx2_flag_p(tail(ir))

# Golden encodings `(ins . hex)` of the 256-bit `vsubpd` / `vdivpd` (VEX.256 66 0F 5C / 5E) and `vsqrtpd` (51) forms,
# low and high registers (VEX ~R / ~X / ~B), each equal to the GNU as encoding of the same instruction.
# local
def xa_be_x64_st_avx2_golden():
    return [
        cons([212, 0, 1, 2], "c4e1755cc2"),
        cons([212, 8, 9, 10], "c441355cc2"),
        cons([213, 15, 0, 15], "c4417d5eff"),
        cons([213, 3, 12, 4], "c4e11d5edc"),
        cons([214, 0, 1], "c4e17d51c1"),
        cons([214, 12, 9], "c4417d51e1"),
        cons([214, 2, 15], "c4c17d51d7")
    ]

# The loop self-test fixtures of xa-air-opt-lv-st-ms-src after the loop pass (dual-width `f64` rewrites), or nil.
# local
def xa_be_x64_st_avx2_loop_mod():
    pr = xa_air_parse_str(("(air-module lv_st (attrs privileged)\n" + (xa_air_opt_lv_st_ms_src() + ")\n")))
    if al_truthy(head(pr)):
        return xa_air_opt_loop_mod(tail(pr))
    else:
        return None

# Address forms (xa-be-x64-v-mem-form) of `(bg og b-var otag oimm d0)` cases and their expected forms: every form, a
# spilled base and offset (the dual-width compile crash), an rsp pair, a non-variable spilled base and displacements
# outside the signed 32-bit range.
# local
def xa_be_x64_st_avx2_forms():
    return [
        cons([0, -1, True, sym("imm-i"), 8, 0], sym("imm")),
        cons([-1, -1, True, sym("imm-i"), 8, 0], sym("imm-r11")),
        cons([-1, -1, None, sym("imm-i"), 8, 0], None),
        cons([0, 1, True, sym("var"), None, 0], sym("sib")),
        cons([0, 4, True, sym("var"), None, 0], sym("sib-swap")),
        cons([4, 4, True, sym("var"), None, 0], None),
        cons([-1, 1, True, sym("var"), None, 0], sym("b11")),
        cons([-1, 4, True, sym("var"), None, 0], sym("b11-swap")),
        cons([-1, 1, None, sym("var"), None, 0], None),
        cons([0, -1, True, sym("var"), None, 0], sym("o11")),
        cons([-1, -1, True, sym("var"), None, 0], None),
        cons([0, 1, True, sym("var"), None, 2147483648], None),
        cons([0, -1, True, sym("imm-i"), 2147483648, 0], None),
        cons([0, 1, True, sym("imm-f"), None, 0], None)
    ]

# True when every case of `cs` (xa-be-x64-st-avx2-forms) gets its expected address form.
# local
def xa_be_x64_st_avx2_forms_ok(cs):
    if (cs is None):
        return True
    elif al_truthy((
        lambda a:
            al_eq(xa_be_x64_v_mem_form(nth(0, a), nth(1, a), nth(2, a), nth(3, a), nth(4, a), nth(5, a)), tail(head(cs)))
    )(head(head(cs)))):
        return xa_be_x64_st_avx2_forms_ok(tail(cs))
    else:
        return None

# AIR fixture for the synthetic-allocation checks of xa-be-x64-st-avx2-unlowered: a 256-bit load, `f64` broadcast, add
# and store, a 128-bit load and a 256-bit `i64` broadcast.
# local
def xa_be_x64_st_avx2_alloc_src():
    return "(air-module avx2_alloc (attrs privileged)\n     (func t_al ((p ptr) (q ptr) (o i64) (k f64)) -> ()\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (q ptr) (o i64) (k f64))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p o))\n         (= (b (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (c (vec f64 4)) (v.add a b))\n         (v.store (type (vec f64 4)) q o c)\n         (= (h (vec f64 2)) (v.load (type (vec f64 2)) p o))\n         (= (n (vec f64 4)) (v.min a c))\n         (= (m (vec i64 4)) (v.broadcast (type (vec i64 4)) o))\n         (= (g (vec i8 32)) (v.broadcast (type (vec i8 32)) o))\n         (= (e (vec f32 8)) (v.broadcast (type (vec f32 8)) (f 1.5)))\n         (ret))))"

# Name -> vreg id map giving the names of `ns` the ids i, i + 1, ... in order.
# local
def xa_be_x64_st_avx2_vmap(ns, i: int, m):
    if (ns is None):
        return m
    else:
        return xa_be_x64_st_avx2_vmap(tail(ns), al_wrap((i + 1)), map_put(m, head(ns), i))

# Location map (vreg id -> location) of the fixture's values p q o k a b c h n m g e (ids 0..11) from `locs`, nil
# entries left unallocated.
# local
def xa_be_x64_st_avx2_locs(locs, i: int, m):
    if (locs is None):
        return m
    elif (head(locs) is None):
        return xa_be_x64_st_avx2_locs(tail(locs), al_wrap((i + 1)), m)
    else:
        return xa_be_x64_st_avx2_locs(tail(locs), al_wrap((i + 1)), map_put(m, i, head(locs)))

# Which fixture instructions (indexes 0..8) xa-be-x64-wide-inst-bad-p reports under the locations `locs`, as a list
# of booleans.
# local
def xa_be_x64_st_avx2_bad(insts, valtbl, vmap, locs):
    return xa_be_x64_st_avx2_bad_go(insts, valtbl, vmap, xa_be_x64_st_avx2_locs(locs, 0, {}), 8, None)

# Reports of fixture instructions 0..k under the location map `lm`, consed onto `acc` in index order.
# local
def xa_be_x64_st_avx2_bad_go(insts, valtbl, vmap, lm, k: int, acc):
    if (k < 0):
        return acc
    else:
        return xa_be_x64_st_avx2_bad_go(insts, valtbl, vmap, lm, al_wrap((k - 1)), cons(xa_be_x64_wide_inst_bad_p(al_vec_ref(insts, k), valtbl, vmap, lm), acc))

# Synthetic-allocation checks of the AVX2 dual-width fallback test (xa-be-x64-wide-inst-bad-p): with everything in
# registers only the 256-bit min (no dual-width arm emits one) and the `f32` splat of a literal are reported; a load
# whose base and offset both sit in stack slots is reported while one spilled address operand (loaded into r11) is
# not; an `i64` splat lowers from a register or a slot (through r11) but a `u8` splat only from a register; a spilled
# 256-bit result or operand and an unallocated stored value are reported; a 128-bit load never is. Returns the
# failure list.
# local
def xa_be_x64_st_avx2_unlowered():
    pr = xa_air_parse_str(xa_be_x64_st_avx2_alloc_src())
    fn = (head(xa_air_mod_funcs(tail(pr))) if al_truthy(head(pr)) else None)
    insts = (None if (fn is None) else xa_air_blk_insts(xa_air_fn_blocks(fn)[0]))
    vt = (None if (fn is None) else xa_air_fn_valtbl(fn))
    vm = xa_be_x64_st_avx2_vmap(["p", "q", "o", "k", "a", "b", "c", "h", "n", "m", "g", "e"], 0, {})
    rs = ["rdi", "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]
    sl0 = [sym("raw-slot"), 0]
    sl1 = [sym("raw-slot"), 1]
    sl2 = [sym("raw-slot"), 2, sym("simd")]
    if (insts is None):
        return [sym("avx2-alloc-parse")]
    else:
        __th_1 = None
        __th_2 = cons(
            (
                None
                if al_truthy(xa_be_x64_st_avx2_forms_ok(xa_be_x64_st_avx2_forms()))
                else [sym("avx2-mem-forms")]
            ),
            __th_1
        )
        __th_3 = cons(
            (
                None
                if al_equal(xa_be_x64_st_avx2_bad(insts, vt, vm, rs), [None, None, None, None, None, True, None, None, True])
                else [sym("avx2-alloc-regs")]
            ),
            __th_2
        )
        __th_4 = cons(
            (
                None
                if al_equal(xa_be_x64_st_avx2_bad(insts, vt, vm, [sl0, "rsi", sl1, "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]), [True, None, None, None, None, True, None, True, True])
                else [sym("avx2-alloc-both-spilled")]
            ),
            __th_3
        )
        __th_5 = cons(
            (
                None
                if al_equal(xa_be_x64_st_avx2_bad(insts, vt, vm, [sl0, "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]), [None, None, None, None, None, True, None, None, True])
                else [sym("avx2-alloc-base-spilled")]
            ),
            __th_4
        )
        return cons(
            (
                None
                if al_equal(xa_be_x64_st_avx2_bad(insts, vt, vm, ["rdi", "rsi", "rdx", "xmm0", sl2, "xmm2", None, "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]), [True, None, True, True, None, True, None, None, True])
                else [sym("avx2-alloc-vector-spilled")]
            ),
            __th_5
        )

# AVX2 dual-width regression checks (part of xa-be-x64-simd-selftest): golden 212 / 213 / 214 encodings, the checked
# 256-bit lowering of every op the vectorizer emits (the `avx2-fma` select as one flag load), the fallback test on
# synthetic allocations (xa-be-x64-st-avx2-unlowered), and a vectorized dual-width loop module that keeps its 256-bit
# arm under the full allocator and, under the fast allocator (no spill-free proof), compiles with every select sent to
# its 128-bit arm. Returns the failure list (nil when all pass).
def xa_be_x64_avx2_dual_selftest():
    pr = xa_air_parse_str(xa_be_x64_st_avx2_src())
    res = (
        xa_be_x64_compile_mod_full_opts(tail(pr), {}, xa_cmod_new(), None, True, True, True)
        if al_truthy(head(pr))
        else xa_air_err("parse")
    )
    ir = (None if al_truthy(xa_air_err_p(res)) else nth(0, nth(0, tail(res))))
    lm = xa_be_x64_st_avx2_loop_mod()
    full = (
        xa_air_err("loop")
        if (lm is None)
        else xa_be_x64_compile_mod_full_opts(lm, {}, xa_cmod_new(), None, True, True, True)
    )
    fast = (
        xa_air_err("loop")
        if (lm is None)
        else xa_be_x64_compile_mod_full_opts(lm, {}, xa_cmod_new(), True, True, True, True)
    )
    firs = (None if al_truthy(xa_air_err_p(full)) else nth(0, tail(full)))
    sirs = (None if al_truthy(xa_air_err_p(fast)) else nth(0, tail(fast)))
    __th_1 = xa_be_x64_st_avx2_unlowered()
    __th_2 = cons(
        (
            None
            if al_truthy(xa_be_x64_st_vsib_golden_ok(xa_be_x64_st_avx2_golden()))
            else [sym("avx2-golden")]
        ),
        __th_1
    )
    __th_3 = cons(([sym("avx2-ops"), tail(res)] if al_truthy(xa_air_err_p(res)) else None), __th_2)
    __th_4 = cons(
        (
            None
            if (al_truthy(xa_be_x64_ir_has_op_p(ir, 212)) and
                al_truthy(xa_be_x64_ir_has_op_p(ir, 213)) and
                al_truthy(xa_be_x64_ir_has_op_p(ir, 214)) and
                al_truthy(xa_be_x64_ir_has_op_p(ir, 165)) and
                al_truthy(xa_be_x64_ir_has_op_p(ir, 109)) and
                al_truthy(xa_be_x64_ir_has_op_p(ir, 105)) and
                al_truthy(xa_be_x64_st_avx2_flag_p(ir)))
            else [sym("avx2-lowering"), ir]
        ),
        __th_3
    )
    __th_5 = cons(([sym("avx2-loop-full"), tail(full)] if al_truthy(xa_air_err_p(full)) else None), __th_4)
    __th_6 = cons(([sym("avx2-loop-fast"), tail(fast)] if al_truthy(xa_air_err_p(fast)) else None), __th_5)
    __th_7 = cons(
        (
            None
            if (al_truthy(xa_be_x64_st_irs_op_p(firs, 105)) and
                al_truthy(xa_be_x64_st_irs_op_p(firs, 108)) and
                al_truthy(xa_be_x64_st_irs_op_p(firs, 109)))
            else [sym("avx2-loop-ymm")]
        ),
        __th_6
    )
    return cons(
        (
            [sym("avx2-loop-fast-strip")]
            if ((sirs is None) or
                al_truthy(xa_be_x64_st_irs_op_p(sirs, 105)) or
                al_truthy(xa_be_x64_st_irs_op_p(sirs, 108)) or
                al_truthy(xa_be_x64_st_irs_op_p(sirs, 109)) or
                al_truthy(xa_be_x64_st_irs_op_p(sirs, 212)))
            else None
        ),
        __th_7
    )

# Verify x86-64 `raw-mv` / multi-return liveness and callee-saved remapping invariants: with `mv-ret-p = t` and zero
# TC ops, `liveness-opt-r3` preserves `rdx`/`rcx`/`r8` defs before `ret` and `remap-callee-saved-ex` refuses to remap
# `rbx` onto a live `r8` return value (while `mv-ret-p = nil` drops/remaps them, keeping the check non-vacuous).
def xa_be_x64_raw_mv_peep_selftest():
    lv_ir = [[0, "xfn_rmv_lv"], [4, 0, 8], [4, 2, 16], [4, 1, 24], [4, 8, 32], [21]]
    lv_mv = xa_be_x64_liveness_opt_r3(lv_ir, None, None, None, None, True)
    lv_sv = xa_be_x64_liveness_opt_r3(lv_ir, None, None, None, None, None)
    fr_cs = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        1,
        None,
        [cons("rbx", -16)],
        {},
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {}
    ]
    rcs_ir = [
        [0, "xfn_rmv_rcs"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [4, 8, 7],
        [4, 10, 1],
        [4, 9, 2],
        [4, 0, 3],
        [4, 1, 4],
        [4, 2, 5],
        [1, 3, 7],
        [23, 0, 6],
        [23, 0, 7],
        [23, 0, 9],
        [23, 0, 10],
        [23, 1, 2],
        [23, 0, 1],
        [23, 0, 2],
        [1, 2, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    rcs_mv = xa_be_x64_remap_callee_saved_ex(rcs_ir, fr_cs, None, None, None, True)
    rcs_sv = xa_be_x64_remap_callee_saved_ex(rcs_ir, fr_cs, None, None, None, None)
    pp_k63 = xa_be_x64_post_peep_raw(
        [
            [0, "xfn_pp_k63"],
            [4, 0, 9223372036854775808],
            [28, 0, 0],
            [5, "s", 1],
            [4, 0, 222],
            [21],
            [0, 1],
            [4, 0, 111],
            [21]
        ]
    )
    pp_k64 = xa_be_x64_post_peep_raw(
        [
            [0, "xfn_pp_k64"],
            [4, 0, 18446744073709551616],
            [28, 0, 0],
            [5, "e", 1],
            [4, 0, 222],
            [21],
            [0, 1],
            [4, 0, 111],
            [21]
        ]
    )
    pp_pos = xa_be_x64_post_peep_raw(
        [
            [0, "xfn_pp_pos"],
            [4, 0, 42],
            [28, 0, 0],
            [5, "s", 1],
            [4, 0, 222],
            [21],
            [0, 1],
            [4, 0, 111],
            [21]
        ]
    )
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(pp_pos, [5, "s", 1])))) and
                                                (
                                                    al_eq(xa_be_x64_peep_static_jcc("e", [sym("test-rr"), 0, 0], [cons(0, 18446744073709551616)]), sym("taken")) and
                                                    al_bool(al_num_eq(xa_be_x64_rt_fixed_arity_1("rt_b_sys_random_bytes"), 1))
                                                )
                                            )
                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(pp_k64, [5, "e", 1]))
                                            else None
                                        )
                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(pp_k63, [5, "s", 1]))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(rcs_sv, [1, 8, 7]))
                                    else None
                                )
                                if (not al_truthy(xa_be_x64_ir_has_exact_op_p(rcs_sv, [3, 5, -16, 3])))
                                else None
                            )
                            if (not al_truthy(xa_be_x64_ir_has_exact_op_p(rcs_mv, [1, 8, 7])))
                            else None
                        )
                        if al_truthy(xa_be_x64_ir_has_exact_op_p(rcs_mv, [3, 5, -16, 3]))
                        else None
                    )
                    if (not al_truthy(xa_be_x64_ir_has_exact_op_p(lv_sv, [4, 8, 32])))
                    else None
                )
                if al_truthy(xa_be_x64_ir_has_exact_op_p(lv_mv, [4, 8, 32]))
                else None
            )
            if al_truthy(xa_be_x64_ir_has_exact_op_p(lv_mv, [4, 1, 24]))
            else None
        )
        if al_truthy(xa_be_x64_ir_has_exact_op_p(lv_mv, [4, 2, 16]))
        else None
    )
    if al_truthy(ok):
        return True
    else:
        raise RuntimeError("x64 raw-mv peephole/RCS selftest failed")

# Verify `xa-be-x64-drop-noop-tmpsave` drops closed no-op scratch brackets for unwritten GPRs while keeping writes,
# post-bracket reads, upward-exposed block reads, below-gc-floor rbp escapes, and already-defined GPRs untouched.
def xa_be_x64_noop_tmpsave_selftest():
    fr = [
        sym("x64-frame"),
        True,
        None,
        4,
        0,
        5,
        0,
        None,
        None,
        map_put(map_put({}, 1, -48), 0, -56),
        -80,
        -96,
        -112,
        -128,
        144,
        144,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {},
        None,
        0,
        True
    ]
    ir_pos = [[0, "xfn_nts_pos"], [14, 2, 5, -40], [3, 5, -96, 1], [148, 0, 2, 11, 0, 11], [2, 1, 5, -96], [21]]
    out_pos = xa_be_x64_drop_noop_tmpsave(ir_pos, fr, -1000000000, None)
    ir_wr = [[0, "xfn_nts_wr"], [3, 5, -96, 1], [4, 1, 7], [2, 1, 5, -96], [21]]
    out_wr = xa_be_x64_drop_noop_tmpsave(ir_wr, fr, -1000000000, None)
    ir_rd = [[0, "xfn_nts_rd"], [3, 5, -96, 1], [148, 0, 2, 11, 0, 11], [2, 1, 5, -96], [2, 6, 5, -96], [21]]
    out_rd = xa_be_x64_drop_noop_tmpsave(ir_rd, fr, -1000000000, None)
    ir_ue = [
        [0, "xfn_nts_ue"],
        [3, 5, -96, 1],
        [148, 0, 2, 11, 0, 11],
        [2, 1, 5, -96],
        [0, 1],
        [2, 6, 5, -96],
        [21]
    ]
    out_ue = xa_be_x64_drop_noop_tmpsave(ir_ue, fr, -1000000000, None)
    ir_esc = [[0, "xfn_nts_esc"], [14, 2, 5, -96], [3, 5, -96, 1], [148, 0, 2, 11, 0, 11], [2, 1, 5, -96], [21]]
    out_esc = xa_be_x64_drop_noop_tmpsave(ir_esc, fr, -1000000000, None)
    ir_def = [[0, "xfn_nts_def"], [4, 1, 9], [3, 5, -96, 1], [148, 0, 2, 11, 0, 11], [2, 1, 5, -96], [21]]
    out_def = xa_be_x64_drop_noop_tmpsave(ir_def, fr, -1000000000, None)
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    xa_be_x64_ir_has_exact_op_p(out_def, [2, 1, 5, -96])
                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(out_def, [3, 5, -96, 1]))
                                                    else None
                                                )
                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(out_esc, [2, 1, 5, -96]))
                                                else None
                                            )
                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(out_esc, [3, 5, -96, 1]))
                                            else None
                                        )
                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(out_ue, [2, 1, 5, -96]))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(out_ue, [3, 5, -96, 1]))
                                    else None
                                )
                                if al_truthy(xa_be_x64_ir_has_exact_op_p(out_rd, [2, 1, 5, -96]))
                                else None
                            )
                            if al_truthy(xa_be_x64_ir_has_exact_op_p(out_rd, [3, 5, -96, 1]))
                            else None
                        )
                        if al_truthy(xa_be_x64_ir_has_exact_op_p(out_wr, [2, 1, 5, -96]))
                        else None
                    )
                    if al_truthy(xa_be_x64_ir_has_exact_op_p(out_wr, [3, 5, -96, 1]))
                    else None
                )
                if al_truthy(xa_be_x64_ir_has_exact_op_p(out_pos, [148, 0, 2, 11, 0, 11]))
                else None
            )
            if (not al_truthy(xa_be_x64_ir_has_exact_op_p(out_pos, [2, 1, 5, -96])))
            else None
        )
        if (not al_truthy(xa_be_x64_ir_has_exact_op_p(out_pos, [3, 5, -96, 1])))
        else None
    )
    if (al_truthy(ok) and
        al_truthy(xa_be_x64_lv_setcc_ztest_selftest()) and
        al_truthy(xa_be_x64_nosb2_imm_selftest())):
        return True
    else:
        raise RuntimeError("x64 noop-tmpsave selftest failed")

# Verify `xa-be-x64-lv-rw-setcc` skips non-invertible parity `setp`+`cmove` without crashing and
# `xa-be-x64-lv-ztest-scan` preserves `test r, r; je L` when target `L` reads RFLAGS.
def xa_be_x64_lv_setcc_ztest_selftest():
    ir_setp = [[0, "xfn_setp_cmove"], [140, "p", 8], [141, 8], [28, 8, 8], [76, "e", 0, 1], [21]]
    out_setp = xa_be_x64_liveness_opt(ir_setp)
    ir_zfl = [
        [0, "xfn_ztest_fl"],
        [4, 8, 0],
        [11, 0, 1],
        [28, 8, 8],
        [5, "e", 10],
        [4, 0, 99],
        [21],
        [0, 10],
        [76, "e", 0, 1],
        [21]
    ]
    out_zfl = xa_be_x64_liveness_opt(ir_zfl)
    ir_zok = [
        [0, "xfn_ztest_ok"],
        [4, 8, 0],
        [11, 0, 1],
        [28, 8, 8],
        [5, "e", 10],
        [4, 0, 99],
        [21],
        [0, 10],
        [4, 0, 7],
        [21]
    ]
    out_zok = xa_be_x64_liveness_opt(ir_zok)
    if (al_truthy(xa_be_x64_ir_has_exact_op_p(out_setp, [140, "p", 8])) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(out_setp, [76, "e", 0, 1])) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(out_zfl, [28, 8, 8])) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(out_zfl, [5, "e", 10])) and
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(out_zok, [28, 8, 8]))) and
        al_truthy(xa_be_x64_ir_has_exact_op_p(out_zok, [7, 10]))):
        return True
    else:
        raise RuntimeError("x64 lv setcc-parity / ztest live-flags selftest failed")

# Verify `xa-be-x64-avx-exit-live` steps to the exact first backedge in a multi-backedge block and fails closed on mismatch.
def xa_be_x64_avx_exit_live_selftest():
    rev = [[21], [5, "g", 9], [12, 7, 1], [4, 6, 0], [23, 0, 6], [5, "l", 9], [10, 3, 8000], [11, 3, 8]]
    l2b = map_put({}, 9, 0)
    lim = ([1] * 1)
    el = xa_be_x64_avx_exit_live(rev, 5, 1, [5, "l", 9], l2b, lim, 1)
    mis = xa_be_x64_avx_exit_live(rev, 1, 1, [5, "l", 9], l2b, lim, 1)
    neg = xa_be_x64_avx_exit_live(rev, -1, 1, [5, "l", 9], l2b, lim, 1)
    if ((not al_num_eq((el & 64), 0)) and
        (not al_num_eq((el & 128), 0)) and
        al_num_eq(mis, -1) and
        al_num_eq(neg, -1)):
        return True
    else:
        raise RuntimeError("x64 avx-exit-live selftest failed")

# Verify `xa-air-opt-no-sb2-mod` preserves instruction `facts`/`attrs` order on non-branch `l.eq sb 2` rewrites
# (passing `xa-air-verify-str` round-trip) and `xa-be-x64-imm-op-p` rejects out-of-range BigInt `imm-i` literals.
def xa_be_x64_nosb2_imm_selftest():
    src = ("(air-module m_nosb2_st\n" + "  (func f ((a val) (b val)) -> (val)\n" + "    (block entry ((a val) (b val))\n" + "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n" + "      (= (c b1) (l.eq sb (i 2)) (attr k0 \"fix\"))\n" + "      (= (r val) (l.select c a b))\n" + "      (ret r))))")
    pr = xa_air_parse_str(src)
    m1 = (None if al_truthy(xa_air_err_p(pr)) else xa_air_opt_no_sb2_mod(tail(pr)))
    v1 = (None if (m1 is None) else xa_air_verify_mod_opts(m1, None))
    v2 = (None if (m1 is None) else xa_air_verify_str(xa_air_print_mod(m1)))
    ins0 = (None if (m1 is None) else xa_air_blk_insts(xa_air_fn_blocks(head(xa_air_mod_funcs(m1)))[0])[0])
    ok_sb = (
        (
            (
                (
                    xa_air_v_has_attr_p(xa_air_inst_attrs(ins0), "k0")
                    if (xa_air_inst_facts(ins0) is None)
                    else None
                )
                if al_truthy(head(v2))
                else None
            )
            if al_truthy(head(v1))
            else None
        )
        if (not (ins0 is None))
        else None
    )
    ok_imm = (
        (
            (
                al_bool((not al_truthy(xa_be_x64_imm_op_p([sym("imm-i"), 100000000000000000000], {}))))
                if al_truthy(xa_be_x64_imm_op_p([sym("imm-nil")], {}))
                else None
            )
            if al_truthy(xa_be_x64_imm_op_p([sym("imm-bool"), True], {}))
            else None
        )
        if al_truthy(xa_be_x64_imm_op_p([sym("imm-i"), 42], {}))
        else None
    )
    if (al_truthy(ok_sb) and al_truthy(ok_imm)):
        return True
    else:
        raise RuntimeError("x64 nosb2 facts/attrs or imm-op bigint selftest failed")

