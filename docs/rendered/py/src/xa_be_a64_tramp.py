# [Alien pure view (python) | 49 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Selftest helper: check whether an AArch64 IR list contains an instruction matching an exact tuple.
def xa_be_a64_ir_has_exact_op_p(ir, pat):
    if (ir is None):
        return None
    elif al_equal(head(ir), pat):
        return True
    else:
        return xa_be_a64_ir_has_exact_op_p(tail(ir), pat)

# Selftest helper: count occurrences of a given mnemonic in an AArch64 IR list.
def xa_be_a64_ir_count_op_loop(ir, op, acc):
    if (ir is None):
        return acc
    elif (pairp(head(ir)) and al_eq(head(head(ir)), op)):
        return xa_be_a64_ir_count_op_loop(tail(ir), op, al_wrap((acc + 1)))
    else:
        return xa_be_a64_ir_count_op_loop(tail(ir), op, acc)

# Concatenate a module's per-function IR lists.
def xa_be_a64_neon_cat_irs(irs, acc):
    if (irs is None):
        return acc
    else:
        return xa_be_a64_neon_cat_irs(tail(irs), xa_append_fast(acc, head(irs)))

# Emit an AArch64 C-ABI entry trampoline using target-default LSE (Darwin/iOS-sim on, else LL/SC).
def xa_be_a64_emit_c_tramp_core(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc):
    lse_p = (
        al_bool((not (tgt_desc is None))) and
        (al_equal(xa_tgt_os(tgt_desc), "darwin") or al_equal(xa_tgt_os(tgt_desc), "ios-sim"))
    )
    return xa_be_a64_emit_c_tramp_core_lse(c_sym, alien_fn, params, ret_ty, lib_p, tgt_desc, lse_p)

# Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR label, LSE toggle, and outlining toggle.
def xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p, lse_p, out_p):
    c_sym = xa_ffi_exp_c_sym(export_decl)
    alien_fn = (alien_fn_lbl if stringp(alien_fn_lbl) else str(xa_ffi_exp_alien_fn(export_decl)))
    params = xa_ffi_exp_params(export_decl)
    ret_ty = xa_ffi_exp_ret(export_decl)
    on_err = xa_ffi_exp_on_error(export_decl)
    return xa_be_a64_emit_c_tramp_core_lse_err_opt(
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

# Emit an AArch64 C-ABI export trampoline with explicit lib-p, resolved AIR function label, and LSE toggle.
def xa_be_a64_emit_export_c_tramp_lbl_opts_lse(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p, lse_p):
    return xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p, lse_p, None)

# Emit an AArch64 C-ABI export trampoline with explicit lib-p mode and resolved AIR function label.
def xa_be_a64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p):
    lse_p = (
        al_bool((not (tgt_desc is None))) and
        (al_equal(xa_tgt_os(tgt_desc), "darwin") or al_equal(xa_tgt_os(tgt_desc), "ios-sim"))
    )
    return xa_be_a64_emit_export_c_tramp_lbl_opts_lse(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, lib_p, lse_p)

# Emit an AArch64 C-ABI export trampoline targeting resolved AIR label alien-fn-lbl (defaults to --lib mode).
def xa_be_a64_emit_export_c_tramp_lbl(export_decl, lib_pfx, tgt_desc, alien_fn_lbl):
    return xa_be_a64_emit_export_c_tramp_lbl_opts(export_decl, lib_pfx, tgt_desc, alien_fn_lbl, True)

# Tail-recursively emit AArch64 internal-linkage C-ABI trampolines for static ffi-callback descriptors.
def xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, acc):
    if (cbs is None):
        return reverse(acc)
    else:
        cb = head(cbs)
        cb_lbl = nth(0, cb)
        afn = nth(1, cb)
        params = nth(2, cb)
        ret_ty = nth(3, cb)
        k = string_downcase(str(afn))
        hit = (None if (fn_lbl_map is None) else xa_sb_get(k, fn_lbl_map))
        flbl = (xa_be_a64_fn_lbl(k, fn_lbl_map) if (hit is None) else head(tail(hit)))
        tir = xa_be_a64_emit_c_tramp_core_lse(cb_lbl, flbl, params, ret_ty, lib_p, tgt_desc, lse_p)
        return xa_be_a64_emit_callback_tramps_loop(tail(cbs), lib_p, tgt_desc, fn_lbl_map, lse_p, xa_rev_prepend(tir, acc))

# Emit AArch64 static internal-linkage C-ABI callback trampolines with explicit LSE toggle.
def xa_be_a64_emit_callback_tramps_lse(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p):
    return xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, None)

# Emit AArch64 static internal-linkage C-ABI callback trampolines for all ffi-callback descriptors.
def xa_be_a64_emit_callback_tramps(cbs, lib_p, tgt_desc, fn_lbl_map):
    lse_p = (
        al_bool((not (tgt_desc is None))) and
        (al_equal(xa_tgt_os(tgt_desc), "darwin") or al_equal(xa_tgt_os(tgt_desc), "ios-sim"))
    )
    return xa_be_a64_emit_callback_tramps_loop(cbs, lib_p, tgt_desc, fn_lbl_map, lse_p, None)

# Emit an AArch64 C-ABI export trampoline using the export-decl's alien-fn name directly.
def xa_be_a64_emit_export_c_tramp(export_decl, lib_pfx, tgt_desc):
    return xa_be_a64_emit_export_c_tramp_lbl(export_decl, lib_pfx, tgt_desc, str(xa_ffi_exp_alien_fn(export_decl)))

# Emit the 5 core C-ABI library lifecycle wrapper symbols (plus 13 R2 ext-bytes wrappers when `eb-p`) plus rt_lib_run_init_on_tc.
def xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx, eb_p):
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    saved_regs = xa_append_fast([cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None))
    frame_sz = 128
    a0 = [[sym("lbl"), "rt_lib_run_init_on_tc"]]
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
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda __th_28:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda __th_29:
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                lambda __th_30:
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        lambda __th_31:
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                lambda __th_32:
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        lambda __th_33:
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                lambda __th_34:
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        lambda __th_35:
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                lambda __th_36:
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        lambda __th_37:
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                lambda __th_38:
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        lambda __th_39:
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                lambda __th_40:
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        lambda __th_41:
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                lambda __th_42:
                                                                                                                                                                                                                                                                                                                                                    cons([sym("ret")], __th_42)
                                                                                                                                                                                                                                                                                                                                            )(xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_41))
                                                                                                                                                                                                                                                                                                                                    )(xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_40))
                                                                                                                                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lrt_a64_init_done"], __th_39))
                                                                                                                                                                                                                                                                                                                    )(cons([sym("movn"), 0, 0, 0], __th_38))
                                                                                                                                                                                                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_37))
                                                                                                                                                                                                                                                                                                    )(xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_36))
                                                                                                                                                                                                                                                                                            )(cons([sym("bl"), "rt_ffi_cleanup_unwind"], __th_35))
                                                                                                                                                                                                                                                                                    )(cons([sym("movz"), 0, 0, 0], __th_34))
                                                                                                                                                                                                                                                                            )(cons([sym("bl"), "rt_ffi_set_last_err_val"], __th_33))
                                                                                                                                                                                                                                                                    )(cons([sym("add-i"), 31, 16, 0], __th_32))
                                                                                                                                                                                                                                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 16, 28, 352, 17, __th_31))
                                                                                                                                                                                                                                                    )(xa_be_a64_emit_load_off_onto(sym("x"), 29, 28, 344, 17, __th_30))
                                                                                                                                                                                                                                            )(cons([sym("movz"), 22, 7, 0], __th_29))
                                                                                                                                                                                                                                    )(cons([sym("movz"), 21, 7, 0], __th_28))
                                                                                                                                                                                                                            )(cons([sym("movz"), 20, 7, 0], __th_27))
                                                                                                                                                                                                                    )(cons([sym("movz"), 19, 7, 0], __th_26))
                                                                                                                                                                                                            )(cons([sym("lbl"), ".Lrt_a64_init_catch"], __th_25))
                                                                                                                                                                                                    )(cons([sym("b"), ".Lrt_a64_init_done"], __th_24))
                                                                                                                                                                                            )(cons([sym("movz"), 0, 0, 0], __th_23))
                                                                                                                                                                                    )(xa_be_a64_emit_store_off_onto(sym("x"), 26, 28, 70024, 17, __th_22))
                                                                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 27, 28, 70016, 17, __th_21))
                                                                                                                                                                    )(cons([sym("bl"), "rt_lib_init_globals_on_tc"], __th_20))
                                                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 320, 17, __th_19))
                                                                                                                                                    )(cons([sym("movz"), 16, 3, 0], __th_18))
                                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 360, 17, __th_17))
                                                                                                                                    )(cons([sym("adr-lbl"), 16, ".Lrt_a64_init_catch"], __th_16))
                                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 16, 28, 352, 17, __th_15))
                                                                                                                    )(cons([sym("add-i"), 16, 31, 0], __th_14))
                                                                                                            )(xa_be_a64_emit_store_off_onto(sym("x"), 29, 28, 344, 17, __th_13))
                                                                                                    )(cons([sym("stur-x"), 31, 29, -8], __th_12))
                                                                                            )(cons([sym("str-x"), 31, 29, 0], __th_11))
                                                                                    )(xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_10))
                                                                            )(cons([sym("movz"), 22, 7, 0], __th_9))
                                                                    )(cons([sym("movz"), 21, 7, 0], __th_8))
                                                            )(cons([sym("movz"), 20, 7, 0], __th_7))
                                                    )(cons([sym("movz"), 19, 7, 0], __th_6))
                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_5))
                                    )(xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_4))
                            )(cons([sym("mov-rr"), 28, 0], __th_3))
                    )(xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2))
            )(xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1))
    )(a0)
    return xa_append_fast(
        [
            [sym("lbl"), (pfx + "alien_abi_version")],
            [sym("movz"), 0, 1, 0],
            [sym("ret")],
            [sym("lbl"), (pfx + "alien_lib_init")],
            [sym("b"), "rt_lib_init"],
            [sym("lbl"), (pfx + "alien_lib_thread_detach")],
            [sym("b"), "rt_lib_thread_detach"],
            [sym("lbl"), (pfx + "alien_lib_shutdown")],
            [sym("b"), "rt_lib_shutdown"],
            [sym("lbl"), (pfx + "alien_last_error")],
            [sym("b"), "rt_lib_last_error"]
        ],
        xa_append_fast(
            (
                [
                    [sym("lbl"), (pfx + "alien_ext_bytes_registry_init")],
                    [sym("b"), "rt_lib_ext_bytes_registry_init"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_bind_registry")],
                    [sym("b"), "rt_lib_ext_bytes_bind_registry"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_disable_host_reg")],
                    [sym("b"), "rt_lib_ext_bytes_disable_host_reg"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_set_va_cap")],
                    [sym("b"), "rt_lib_ext_bytes_set_va_cap"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_va_reserve")],
                    [sym("b"), "rt_lib_ext_bytes_va_reserve"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_va_release")],
                    [sym("b"), "rt_lib_ext_bytes_va_release"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_va_quarantine_raw")],
                    [sym("b"), "rt_lib_ext_bytes_va_quarantine_raw"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_register")],
                    [sym("b"), "rt_lib_ext_bytes_register"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_pin")],
                    [sym("b"), "rt_lib_ext_bytes_pin"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_unpin")],
                    [sym("b"), "rt_lib_ext_bytes_unpin"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_revoke")],
                    [sym("b"), "rt_lib_ext_bytes_revoke"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_force_revoke_tag")],
                    [sym("b"), "rt_lib_ext_bytes_force_revoke_tag"],
                    [sym("lbl"), (pfx + "alien_ext_bytes_force_revoke_thread")],
                    [sym("b"), "rt_lib_ext_bytes_force_revoke_thread"]
                ]
                if al_truthy(eb_p)
                else None
            ),
            reverse(a1)
        )
    )

# Compatibility wrapper emitting all 18 AArch64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
def xa_be_a64_emit_lib_lifecycle_wrappers(lib_pfx):
    return xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx, True)

# Emit the C-ABI `rt_thr_pthread_start(desc)` start routine for Linux --lib/.o runtime threads created with
# pthread_create: desc is the {entry, arg, tc, 0} block from rt_pal_spawn_thread. Saves x19..x30 and d8..d15, installs
# x28 = tc (TPIDR_EL0 stays glibc's thread pointer), loads hp/hl, defaults the stack guard, scrubs the root registers,
# runs entry(arg) with x29 = 0, restores, and returns NULL so the thread exits through glibc and stays joinable.
def xa_be_a64_emit_pthread_start_tramp():
    gprs = xa_append_fast([cons(29, 0), cons(30, 8)], xa_be_a64_tramp_reg_pairs(19, 28, 16, None))
    fprs = xa_be_a64_tramp_reg_pairs(8, 15, 96, None)
    a0 = [[sym("lbl"), "rt_thr_pthread_start"]]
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
                                                                                                                                                                                                                    (lambda __th_27: cons([sym("ret")], __th_27))(cons([sym("movz"), 0, 0, 0], __th_26))
                                                                                                                                                                                                            )(xa_be_a64_emit_add_off_onto(31, 31, 176, 17, __th_25))
                                                                                                                                                                                                    )(xa_be_a64_tramp_load_regs(sym("x"), gprs, __th_24))
                                                                                                                                                                                            )(xa_be_a64_tramp_load_regs(sym("d"), fprs, __th_23))
                                                                                                                                                                                    )(cons([sym("blr"), 9], __th_22))
                                                                                                                                                                            )(cons([sym("movz"), 22, 7, 0], __th_21))
                                                                                                                                                                    )(cons([sym("movz"), 21, 7, 0], __th_20))
                                                                                                                                                            )(cons([sym("movz"), 20, 7, 0], __th_19))
                                                                                                                                                    )(cons([sym("movz"), 19, 7, 0], __th_18))
                                                                                                                                            )(cons([sym("movz"), 29, 0, 0], __th_17))
                                                                                                                                    )(cons([sym("ldr-x"), 0, 0, 8], __th_16))
                                                                                                                            )(cons([sym("ldr-x"), 9, 0, 0], __th_15))
                                                                                                                    )(cons([sym("lbl"), ".La_thr_start_sg_ok"], __th_14))
                                                                                                            )(cons([sym("str-x"), 16, 28, 504], __th_13))
                                                                                                    )(cons([sym("sub-i12"), 16, 31, 64], __th_12))
                                                                                            )(cons([sym("bcond"), "ne", ".La_thr_start_sg_ok"], __th_11))
                                                                                    )(cons([sym("cmp-i"), 16, 0], __th_10))
                                                                            )(cons([sym("ldr-x"), 16, 28, 504], __th_9))
                                                                    )(cons([sym("ldr-x"), 26, 28, 24], __th_8))
                                                            )(cons([sym("ldr-x"), 27, 28, 16], __th_7))
                                                    )(cons([sym("str-x"), 28, 28, 0], __th_6))
                                            )(cons([sym("ldr-x"), 28, 0, 16], __th_5))
                                    )(cons([sym("str-x"), 0, 31, 160], __th_4))
                            )(xa_be_a64_tramp_save_regs(sym("d"), fprs, __th_3))
                    )(xa_be_a64_tramp_save_regs(sym("x"), gprs, __th_2))
            )(xa_be_a64_emit_add_off_onto(31, 31, -176, 17, __th_1))
    )(a0)
    return reverse(a1)

# Emit the Darwin standalone C-ABI `_main(argc, argv)` entrypoint using public libSystem APIs (zero `svc`, x18 preserved).
def xa_be_a64_emit_darwin_main_sized(entry_fn_lbl, tgt_desc, nursery_bytes):
    _chk = (
        True
        if ((not (tgt_desc is None)) and al_truthy(xa_tgt_darwin_p(tgt_desc)))
        else raise_err("xa-be-a64-emit-darwin-main requires aarch64-apple-darwin target")
    )
    saved_regs = xa_append_fast([cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None))
    frame_sz = 128
    fail_lbl = ".Ldarwin_main_fail"
    done_lbl = ".Ldarwin_main_done"
    a0 = [[sym("lbl"), "main"]]
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: cons([sym("mov-rr"), 20, 1], __th_4))(cons([sym("mov-rr"), 19, 0], __th_3))
                    )(xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2))
            )(xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1))
    )(a0)
    a2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            cons([sym("bcond"), "lt", fail_lbl], __th_3)
                    )(cons([sym("cmp-i"), 0, 0], __th_2))
            )(cons([sym("bl"), "rt_pal_futex_table_init"], __th_1))
    )(a1)
    a3 = (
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
                                                                                            cons([sym("str-x"), 28, 28, 0], __th_11)
                                                                                    )(cons([sym("mov-rr"), 28, 0], __th_10))
                                                                            )(cons([sym("bcond"), "eq", fail_lbl], __th_9))
                                                                    )(cons([sym("cmn-i"), 0, 1], __th_8))
                                                            )(cons([sym("bl"), "mmap"], __th_7))
                                                    )(cons([sym("movz"), 5, 0, 0], __th_6))
                                            )(cons([sym("movn"), 4, 0, 0], __th_5))
                                    )(cons([sym("movz"), 3, 4098, 0], __th_4))
                            )(cons([sym("movz"), 2, 3, 0], __th_3))
                    )(xa_be_a64_emit_imm64_onto(1, 131072, __th_2))
            )(cons([sym("movz"), 0, 0, 0], __th_1))
    )(a2)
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
                                                                                    xa_be_a64_emit_store_off_onto(sym("x"), 22, 28, 504, 17, __th_10)
                                                                            )(xa_be_a64_emit_add_off_onto(22, 22, 65536, 17, __th_9))
                                                                    )(cons([sym("sub-r"), 22, 22, 0], __th_8))
                                                            )(cons([sym("bl"), "pthread_get_stacksize_np"], __th_7))
                                                    )(cons([sym("mov-rr"), 0, 21], __th_6))
                                            )(cons([sym("mov-rr"), 22, 0], __th_5))
                                    )(cons([sym("bl"), "pthread_get_stackaddr_np"], __th_4))
                            )(cons([sym("mov-rr"), 0, 21], __th_3))
                    )(cons([sym("mov-rr"), 21, 0], __th_2))
            )(cons([sym("bl"), "pthread_self"], __th_1))
    )(a3)
    a5 = (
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
                                                                                                                                    cons([sym("bl"), "rt_freeze_const_globals"], __th_16)
                                                                                                                            )(cons([sym("bl"), "xa_init_program"], __th_15))
                                                                                                                    )(cons([sym("bl"), "rt_sigaction_ign_pipe"], __th_14))
                                                                                                            )(cons([sym("stur-x"), 31, 29, -8], __th_13))
                                                                                                    )(cons([sym("str-x"), 31, 29, 0], __th_12))
                                                                                            )(xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_11))
                                                                                    )(cons([sym("movz"), 22, 7, 0], __th_10))
                                                                            )(cons([sym("movz"), 21, 7, 0], __th_9))
                                                                    )(cons([sym("movz"), 20, 7, 0], __th_8))
                                                            )(cons([sym("movz"), 19, 7, 0], __th_7))
                                                    )(xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_6))
                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_5))
                                    )(cons([sym("bl"), "rt_init_main_tc"], __th_4))
                            )(xa_be_a64_emit_imm64_onto(2, nursery_bytes, __th_3))
                    )(cons([sym("mov-rr"), 1, 20], __th_2))
            )(cons([sym("mov-rr"), 0, 19], __th_1))
    )(a4)
    a5b = (
        cons([sym("bl"), entry_fn_lbl], a5)
        if (stringp(entry_fn_lbl) and (al_len(entry_fn_lbl) > 0))
        else cons([sym("movz"), 0, 0, 0], a5)
    )
    a5c = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            cons([sym("b"), done_lbl], __th_5)
                                    )(cons([sym("csel"), 0, 16, 17, "eq"], __th_4))
                            )(cons([sym("movz"), 17, 0, 0], __th_3))
                    )(cons([sym("sbfm"), 16, 0, 3, 63], __th_2))
            )(cons([sym("tst-bm"), 0, 0, 2], __th_1))
    )(a5b)
    a6 = (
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
                                                    cons([sym("ret")], __th_6)
                                            )(xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_5))
                                    )(xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_4))
                            )(cons([sym("lbl"), done_lbl], __th_3))
                    )(cons([sym("movz"), 0, 1, 0], __th_2))
            )(cons([sym("lbl"), fail_lbl], __th_1))
    )(a5c)
    return reverse(a6)

# Preserve the default nursery size for callers that emit a Darwin entrypoint directly.
def xa_be_a64_emit_darwin_main(entry_fn_lbl, tgt_desc):
    return xa_be_a64_emit_darwin_main_sized(entry_fn_lbl, tgt_desc, 4194304)

# Emit C-ABI main(argc, argv) wrapper for aarch64-linux --out-obj standalone (non---lib) executables.
def xa_be_a64_emit_linux_c_main(entry_fn_lbl, nursery_bytes):
    saved_regs = xa_append_fast([cons(29, 32), cons(30, 40)], xa_be_a64_tramp_reg_pairs(19, 28, 48, None))
    frame_sz = 128
    fail_lbl = ".La64_cmain_fail"
    done_lbl = ".La64_cmain_done"
    a0 = [[sym("lbl"), "main"]]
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
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda __th_28:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda __th_29:
                                                                                                                                                                                                                                            cons([sym("bl"), "rt_freeze_const_globals"], __th_29)
                                                                                                                                                                                                                                    )(cons([sym("bl"), "xa_init_program"], __th_28))
                                                                                                                                                                                                                            )(cons([sym("stur-x"), 31, 29, -8], __th_27))
                                                                                                                                                                                                                    )(cons([sym("str-x"), 31, 29, 0], __th_26))
                                                                                                                                                                                                            )(xa_be_a64_emit_add_off_onto(29, 31, 16, 17, __th_25))
                                                                                                                                                                                                    )(cons([sym("movz"), 22, 7, 0], __th_24))
                                                                                                                                                                                            )(cons([sym("movz"), 21, 7, 0], __th_23))
                                                                                                                                                                                    )(cons([sym("movz"), 20, 7, 0], __th_22))
                                                                                                                                                                            )(cons([sym("movz"), 19, 7, 0], __th_21))
                                                                                                                                                                    )(xa_be_a64_emit_load_off_onto(sym("x"), 26, 28, 70024, 17, __th_20))
                                                                                                                                                            )(xa_be_a64_emit_load_off_onto(sym("x"), 27, 28, 70016, 17, __th_19))
                                                                                                                                                    )(cons([sym("bl"), "rt_init_main_tc"], __th_18))
                                                                                                                                            )(xa_be_a64_emit_imm64_onto(2, nursery_bytes, __th_17))
                                                                                                                                    )(cons([sym("mov-rr"), 1, 20], __th_16))
                                                                                                                            )(cons([sym("mov-rr"), 0, 19], __th_15))
                                                                                                                    )(xa_be_a64_emit_store_off_onto(sym("x"), 0, 28, 504, 17, __th_14))
                                                                                                            )(cons([sym("bl"), "rt_pal_stack_limit_raw"], __th_13))
                                                                                                    )(cons([sym("str-x"), 28, 28, 0], __th_12))
                                                                                            )(cons([sym("mov-rr"), 28, 0], __th_11))
                                                                                    )(cons([sym("bcond"), "le", fail_lbl], __th_10))
                                                                            )(cons([sym("cmp-i"), 0, 0], __th_9))
                                                                    )(cons([sym("bl"), "rt_pal_mmap_anon_raw"], __th_8))
                                                            )(xa_be_a64_emit_imm64_onto(0, 131072, __th_7))
                                                    )(cons([sym("bl"), "a64_detect_cpu_features"], __th_6))
                                            )(cons([sym("mov-rr"), 0, 2], __th_5))
                                    )(cons([sym("mov-rr"), 20, 1], __th_4))
                            )(cons([sym("mov-rr"), 19, 0], __th_3))
                    )(xa_be_a64_tramp_save_regs(sym("x"), saved_regs, __th_2))
            )(xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - frame_sz)), 17, __th_1))
    )(a0)
    a2 = (
        cons([sym("bl"), entry_fn_lbl], a1)
        if (stringp(entry_fn_lbl) and (al_len(entry_fn_lbl) > 0))
        else cons([sym("movz"), 0, 0, 0], a1)
    )
    a3 = (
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
                                                                                            cons([sym("ret")], __th_11)
                                                                                    )(xa_be_a64_emit_add_off_onto(31, 31, frame_sz, 17, __th_10))
                                                                            )(xa_be_a64_tramp_load_regs(sym("x"), saved_regs, __th_9))
                                                                    )(cons([sym("lbl"), done_lbl], __th_8))
                                                            )(cons([sym("movz"), 0, 1, 0], __th_7))
                                                    )(cons([sym("lbl"), fail_lbl], __th_6))
                                            )(cons([sym("b"), done_lbl], __th_5))
                                    )(cons([sym("csel"), 0, 16, 17, "eq"], __th_4))
                            )(cons([sym("movz"), 17, 0, 0], __th_3))
                    )(cons([sym("sbfm"), 16, 0, 3, 63], __th_2))
            )(cons([sym("tst-bm"), 0, 0, 2], __th_1))
    )(a2)
    return reverse(a3)

# Compile AIR-L functions on 8 `pmap-vec` workers when `nfuncs >= 32` (quote labels pre-registered), else sequentially.
def xa_be_a64_compile_mod_par(funcs, fn_lbl_map, data_map, cmod0, fast_ra_p, check_p):
    nfuncs = xa_list_len(funcs)
    cmod = (cmod0 if (nfuncs < 32) else xa_cmod_prereg_quote_dm(data_map, cmod0))
    if (nfuncs < 32):
        return xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, None)
    else:
        nworkers = 8
        q = al_div(nfuncs, nworkers)
        r = (nfuncs % nworkers)
        id0 = xa_cmod_xcmid(cmod)
        id_step = 10000000
        tasks = xa_be_a64_par_split_tasks(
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
        )
        res_vec = pmap_vec(xa_be_a64_par_compile_chunk, tasks)
        new_id = (id0 + ((nworkers + 1) * id_step))
        return xa_be_a64_par_merge_res(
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

# Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk using optional module `sv-m`.
def xa_be_a64_compile_fns_packed_loop_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst, sv_m):
    return xa_be_a64_compile_fns_packed_loop_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst, sv_m, None)

# `xa-be-a64-compile-fns-packed-loop-sv` threading no-heap-regs facts `nhr` (see `xa-be-a64-nhr-resolve`).
def xa_be_a64_compile_fns_packed_loop_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst, sv_m, nhr):
    if (funcs is None):
        return xa_air_ok([xa_be_a64_stream_finish_chunk(sst), cmod])
    else:
        res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
            head(funcs),
            fn_lbl_map,
            data_map,
            cmod,
            fast_ra_p,
            check_p,
            target,
            sv_m,
            nhr
        )
        if al_truthy(xa_air_err_p(res)):
            return res
        else:
            payload = tail(res)
            cmod1 = nth(1, payload)
            fn_ir = xa_be_a64_qs_guard_fn_ir(nth(0, payload), cmod1, cmod)
            sst1 = xa_be_a64_stream_add_fn_ir(fn_ir, 0, sst)
            return xa_be_a64_compile_fns_packed_loop_nhr(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, target, sst1, sv_m, nhr)

# Compile and immediately stream-assemble functions into one packed `i64-vec` code chunk to bound peak memory.
def xa_be_a64_compile_fns_packed_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst):
    return xa_be_a64_compile_fns_packed_loop_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sst, None)

# Worker entry point compiling and stream-assembling a chunk of functions into a packed code chunk.
def xa_be_a64_par_compile_packed_chunk(task):
    base_id = nth(0, task)
    chunk_funcs = nth(1, task)
    cmod = nth(2, task)
    fn_lbl_map = nth(3, task)
    data_map = nth(4, task)
    fast_ra_p = nth(5, task)
    check_p = nth(6, task)
    sv_m = (nth(7, task) if (xa_list_len(task) > 7) else None)
    nhr = (nth(8, task) if (xa_list_len(task) > 8) else None)
    m0 = xa_be_a64_cmod_chunk_init(cmod, base_id)
    return xa_be_a64_compile_fns_packed_loop_nhr(chunk_funcs, fn_lbl_map, data_map, m0, fast_ra_p, check_p, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m, nhr)

# Merge parallel-assembled packed code chunks and intern tables in deterministic worker order.
def xa_be_a64_par_merge_packed_res(res_vec, idx, nchunks, cmod, new_id, chunks_rev, syms, symord, strs, strord, bigs, bigord, quos, data):
    if (idx >= nchunks):
        return xa_air_ok(
            [
                reverse(chunks_rev),
                xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data)
            ]
        )
    else:
        cr = al_at(res_vec, idx)
        if al_truthy(xa_air_err_p(cr)):
            return cr
        else:
            pl = tail(cr)
            ch = nth(0, pl)
            cm = nth(1, pl)
            csymord = xa_cmod_xcmsymord(cm)
            cstrord = xa_cmod_xcmstrord(cm)
            cbigord = xa_cmod_xcmbigord(cm)
            cquos = xa_cmod_xcmquos(cm)
            cdata = xa_cmod_xcmdata(cm)
            return xa_be_a64_par_merge_packed_res(res_vec, al_wrap((idx + 1)), nchunks, xa_dws_merge_dbg_cm(cmod, cm), new_id, cons(ch, chunks_rev), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(cquos, quos), xa_append_fast(cdata, data))

# Compile and stream-assemble a module into packed code chunks using 8 parallel workers for `nfuncs >= 32`.
def xa_be_a64_compile_mod_packed_par(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p):
    return xa_be_a64_compile_mod_packed_par_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, None)

# `xa-be-a64-compile-mod-packed-par` with no-heap-regs facts `nhr` (nil for runtime modules, a module map for user code).
def xa_be_a64_compile_mod_packed_par_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, nhr):
    nfuncs = xa_list_len(funcs)
    sv_m = xa_be_a64_compute_sv_lbls(funcs, fn_lbl_map)
    if ((nfuncs < 32) or (not (xa_cmod_sandbox_p(cmod) is None))):
        r = xa_be_a64_compile_fns_packed_loop_nhr(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m, nhr)
        if al_truthy(xa_air_err_p(r)):
            return r
        else:
            return xa_air_ok([[nth(0, tail(r))], nth(1, tail(r))])
    else:
        nworkers = 8
        q = al_div(nfuncs, nworkers)
        r = (nfuncs % nworkers)
        id0 = xa_cmod_xcmid(cmod)
        id_step = 10000000
        tasks = xa_be_a64_par_tasks_add_nhr(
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
        )
        res_vec = pmap_vec(xa_be_a64_par_compile_packed_chunk, tasks)
        new_id = (id0 + ((nworkers + 1) * id_step))
        return xa_be_a64_par_merge_packed_res(res_vec, 0, nworkers, cmod, new_id, None, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod))

# Analyze only the raw forms that can affect the single-value return summary. The lowered worker audit
# below makes this prediction safe even if a future Alien-S construct is not recognized here.
# local
def xa_be_a64_rt_sv_body(xs, next, deps, fn_lbl_map):
    if (xs is None):
        if (next is None):
            return cons(True, deps)
        else:
            return xa_be_a64_rt_sv_body(head(next), tail(next), deps, fn_lbl_map)
    elif (not pairp(head(xs))):
        return xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
    else:
        f = head(xs)
        op = head(f)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("ret")):
            if pairp(tail(tail(f))):
                return None
            else:
                return xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
        elif al_equal(__xar_case_k, sym("tailcall-clo")):
            return None
        elif al_equal(__xar_case_k, sym("tailcall")):
            nm = xa_air_rt_lbl_str(head(tail(f)))
            if al_truthy(xa_air_rt_nogc_ext_p(nm)):
                if al_truthy(xa_be_a64_peep_rt_sv_p(nm)):
                    return xa_be_a64_rt_sv_body(tail(xs), next, deps, fn_lbl_map)
                else:
                    return None
            else:
                return xa_be_a64_rt_sv_body(tail(xs), next, cons(xa_be_a64_fn_lbl(nm, fn_lbl_map), deps), fn_lbl_map)
        elif al_equal(__xar_case_k, sym("impl")):
            return xa_be_a64_rt_sv_body(xa_air_rt_pick_impl(tail(f), "aarch64"), cons(tail(xs), next), deps, fn_lbl_map)
        else:
            return xa_be_a64_rt_sv_body(f, cons(tail(xs), next), deps, fn_lbl_map)

# Seed the shared return map and tail dependencies with the original (not lowered) runtime form order.
# local
def xa_be_a64_rt_sv_init(rforms, fn_lbl_map, sv_m, deps):
    if (rforms is None):
        return xa_be_a64_sv_fixpoint(deps, sv_m)
    else:
        hdr = xa_air_rt_parse_routine_hdr(head(rforms))
        nm = xa_be_a64_fn_lbl(head(hdr), fn_lbl_map)
        r = xa_be_a64_rt_sv_body(nth(4, hdr), None, None, fn_lbl_map)
        if (r is None):
            return xa_be_a64_rt_sv_init(tail(rforms), fn_lbl_map, sv_m, deps)
        else:
            return xa_be_a64_rt_sv_init(tail(rforms), fn_lbl_map, map_put(sv_m, nm, True), (deps if (tail(r) is None) else cons(cons(nm, tail(r)), deps)))

# Confirm global predictions against each lowered AIR-L function and the same tail dependency relation.
# local
def xa_be_a64_rt_sv_matches_p(fns, fn_lbl_map, sv_m):
    if (fns is None):
        return True
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nm = xa_be_a64_fn_lbl(xa_air_fn_name(fn), fn_lbl_map)
        r = xa_be_a64_sv_scan_blks(blks, 0, xa_air_v_nblks(blks), fn_lbl_map, None)
        ok = (xa_be_a64_sv_deps_ok_p(tail(r), sv_m) if al_truthy(head(r)) else None)
        return (
            xa_be_a64_rt_sv_matches_p(tail(fns), fn_lbl_map, sv_m)
            if al_equal(al_bool((not (ok is None))), al_bool((nm in sv_m)))
            else None
        )

# Build round-robin balanced AArch64 runtime worker tasks from bucket map `bmap`.
# local
def xa_be_a64_rr_rt_tasks(bmap, k, nworkers, id0, id_step, cmod, fn_lbl_map, data_map, fast_p, shared, acc):
    if (k >= nworkers):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_be_a64_rr_rt_tasks(bmap, al_wrap((k + 1)), nworkers, id0, id_step, cmod, fn_lbl_map, data_map, fast_p, shared, cons(
            [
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

# Lower and assemble one trusted runtime slice on the same worker, keeping AIR-L off the handoff path.
# local
def xa_be_a64_full_rt_chunk(task):
    rt_lbls = nth(3, task)
    shared = nth(7, task)
    fns = xa_air_rt_lower_routines(nth(1, task), "aarch64", head(shared))
    sv_m = tail(shared)
    cm = xa_be_a64_cmod_chunk_init(nth(2, task), head(task))
    if al_truthy(xa_be_a64_rt_sv_matches_p(fns, rt_lbls, sv_m)):
        return xa_be_a64_compile_fns_packed_loop_sv(fns, rt_lbls, nth(4, task), cm, nth(5, task), None, xa_air_ra_target_a64(), xa_be_a64_stream_new(0, None), sv_m)
    else:
        return None

# A prediction mismatch discards every packed worker result before linking.
# local
def xa_be_a64_full_rt_lowered_p(chunks, i, n):
    return (
        True
        if (i >= n)
        else (
            xa_be_a64_full_rt_lowered_p(chunks, al_wrap((i + 1)), n)
            if (not (al_at(chunks, i) is None))
            else None
        )
    )

# Partition runtime forms round-robin across workers, exchanging packed code instead of lowered AIR-L.
def xa_be_a64_compile_full_rt_packed(rforms, sigs, fn_lbl_map, data_map, cmod):
    n = xa_list_len(rforms)
    nworkers = (8 if (n >= 120) else 4)
    id0 = xa_cmod_xcmid(cmod)
    id_step = 10000000
    sv_m = xa_be_a64_rt_sv_init(rforms, fn_lbl_map, {}, None)
    if ((n < 48) or (not (xa_cmod_sandbox_p(cmod) is None))):
        return xa_be_a64_compile_mod_packed_par(xa_air_rt_lower_routines(rforms, "aarch64", sigs), fn_lbl_map, data_map, cmod, None, None)
    else:
        bmap = xa_air_rr_deal_loop(rforms, 0, nworkers, {})
        tasks = xa_be_a64_rr_rt_tasks(bmap, 0, nworkers, id0, id_step, cmod, fn_lbl_map, data_map, None, cons(sigs, sv_m), None)
        res_vec = pmap_vec(xa_be_a64_full_rt_chunk, tasks)
        new_id = al_wrap((id0 + al_wrap((al_wrap((nworkers + 1)) * id_step))))
        if al_truthy(xa_be_a64_full_rt_lowered_p(res_vec, 0, nworkers)):
            return xa_be_a64_par_merge_packed_res(res_vec, 0, nworkers, cmod, new_id, None, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod))
        else:
            return xa_be_a64_compile_mod_packed_par(xa_air_rt_lower_routines(rforms, "aarch64", sigs), fn_lbl_map, data_map, cmod, None, None)

# Return true for known single-value Alien builtins guaranteed to return 1 value with `[x28+224] == 0`.
def xa_be_a64_ast_sv_builtin_p(bn):
    return (
        stringp(bn) and
        (
            al_bool((al_len(bn) >= 1)) and
            (
                al_equal(bn, "+") or
                (
                    al_equal(bn, "-") or
                    (
                        al_equal(bn, "*") or
                        (
                            al_equal(bn, "/") or
                            (
                                al_equal(bn, "mod") or
                                (
                                    al_equal(bn, "fx+") or
                                    (
                                        al_equal(bn, "fx-") or
                                        (
                                            al_equal(bn, "fx*") or
                                            (
                                                al_equal(bn, "fx/") or
                                                (
                                                    al_equal(bn, "fxmod") or
                                                    (
                                                        al_equal(bn, "fxand") or
                                                        (
                                                            al_equal(bn, "fxor") or
                                                            (
                                                                al_equal(bn, "fxxor") or
                                                                (
                                                                    al_equal(bn, "fxshl") or
                                                                    (
                                                                        al_equal(bn, "fxshr") or
                                                                        (
                                                                            al_equal(bn, "fx=") or
                                                                            (
                                                                                al_equal(bn, "fx<") or
                                                                                (
                                                                                    al_equal(bn, "fx<=") or
                                                                                    (
                                                                                        al_equal(bn, "fx>") or
                                                                                        (
                                                                                            al_equal(bn, "fx>=") or
                                                                                            (
                                                                                                al_equal(bn, "=") or
                                                                                                (
                                                                                                    al_equal(bn, "<") or
                                                                                                    (
                                                                                                        al_equal(bn, "<=") or
                                                                                                        (
                                                                                                            al_equal(bn, ">") or
                                                                                                            (
                                                                                                                al_equal(bn, ">=") or
                                                                                                                (
                                                                                                                    al_equal(bn, "eq") or
                                                                                                                    (
                                                                                                                        al_equal(bn, "equal") or
                                                                                                                        (
                                                                                                                            al_equal(bn, "null") or
                                                                                                                            (
                                                                                                                                al_equal(bn, "not") or
                                                                                                                                (
                                                                                                                                    al_equal(bn, "pairp") or
                                                                                                                                    (
                                                                                                                                        al_equal(bn, "symbolp") or
                                                                                                                                        (
                                                                                                                                            al_equal(bn, "stringp") or
                                                                                                                                            (
                                                                                                                                                al_equal(bn, "numberp") or
                                                                                                                                                (
                                                                                                                                                    al_equal(bn, "f64p") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(bn, "vecp") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(bn, "mapp") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(bn, "car") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(bn, "cdr") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(bn, "cadr") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(bn, "cddr") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(bn, "caar") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(bn, "cdar") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(bn, "cons") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(bn, "list") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(bn, "vec") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(bn, "len") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(bn, "length") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(bn, "at") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(bn, "put") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(bn, "get") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(bn, "get-or") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(bn, "has") or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_equal(bn, "del") or
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_equal(bn, "cat") or
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_equal(bn, "sub") or
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            al_equal(bn, "byte") or
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                al_equal(bn, "char-code") or
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    al_equal(bn, "char-code-at") or
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        al_equal(bn, "substring") or
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            al_equal(bn, "reverse") or
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                al_equal(bn, "string-append") or
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    al_equal(bn, "string-downcase") or
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        al_equal(bn, "bytes-concat") or
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            al_equal(bn, "bytes-skip-ws") or
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                al_equal(bn, "bytes-scan-atom") or
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    al_equal(bn, "bytes-find-byte") or
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        al_equal(bn, "bytes-find-html-special") or
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            al_equal(bn, "str-range-to-sym") or
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                al_equal(bn, "str-range-to-str") or
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    al_equal(bn, "slice") or
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        al_equal(bn, "vec-ref") or
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            al_equal(bn, "vec-len") or
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                al_equal(bn, "map") or
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    al_equal(bn, "make-map") or
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        al_equal(bn, "map-get") or
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            al_equal(bn, "map-put") or
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                al_equal(bn, "map-get-or") or
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    al_equal(bn, "map-has") or
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        al_equal(bn, "map-del") or
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            al_equal(bn, "map-keys") or
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                al_equal(bn, "map-len") or
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    al_equal(bn, "int") or
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        al_equal(bn, "str") or
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            al_equal(bn, "sym") or
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                al_equal(bn, "format-sexp") or
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    al_equal(bn, "string-to-symbol") or
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        al_equal(bn, "symbol-to-string") or
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            al_equal(bn, "string-to-number") or
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                al_equal(bn, "number-to-string") or
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    al_equal(bn, "error") or
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        al_equal(bn, "string-ref") or
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            al_equal(bn, "append") or
                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                al_equal(bn, "assoc") or
                                                                                                                                                                                                                                                                                                                                                                                                (al_equal(bn, "nth") or (al_equal(bn, "elt") or al_equal(bn, "member")))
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
    )

# Push tail expression of every `cond` clause onto the AST single-value scan stack.
def xa_be_a64_ast_sv_push_cond(cls, env, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xa_air_proper_list_p(cl))):
            tl = (head(reverse(tail(cl))) if pairp(tail(cl)) else head(cl))
            return xa_be_a64_ast_sv_push_cond(tail(cls), env, cons(cons(tl, env), stk))
        else:
            return xa_be_a64_ast_sv_push_cond(tail(cls), env, stk)

# Push tail expression of every `case` clause onto the AST single-value scan stack.
def xa_be_a64_ast_sv_push_case(cls, env, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xa_air_proper_list_p(cl)) and pairp(tail(cl))):
            return xa_be_a64_ast_sv_push_case(tail(cls), env, cons(cons(head(reverse(tail(cl))), env), stk))
        else:
            return xa_be_a64_ast_sv_push_case(tail(cls), env, stk)

# Push every expression in `es` onto the AST single-value scan stack (used for `or`, where any arm may return).
def xa_be_a64_ast_sv_push_all(es, env, stk):
    if (es is None):
        return stk
    else:
        return xa_be_a64_ast_sv_push_all(tail(es), env, cons(cons(head(es), env), stk))

# Iteratively scan tail AST expressions of one function to verify single-value return; returns `(cons ok-p dep-lbls)`.
def xa_be_a64_ast_sv_expr_loop(stk, fn_sigs, fn_lbl_map, deps):
    if (stk is None):
        return cons(True, deps)
    else:
        it = head(stk)
        rem = tail(stk)
        e = head(it)
        env = tail(it)
        if ((not pairp(e)) or (not al_truthy(xa_air_proper_list_p(e)))):
            return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
        elif (not symbolp(head(e))):
            return cons(None, None)
        else:
            hn0 = symbol_to_string(head(e))
            is_ali = xa_bi_alias_p(hn0)
            hn = (xa_bi_name(hn0) if al_truthy(is_ali) else hn0)
            args = tail(e)
            if (al_equal(hn, "quote") or
                al_equal(hn, "lambda") or
                al_equal(hn, "__xa_vec_lit") or
                al_equal(hn, "__xa_while") or
                al_equal(hn, "__xa_setq") or
                al_equal(hn, "__xa_raw_f64_struct") or
                al_equal(hn, "__xa_raw_f64_ref") or
                al_equal(hn, "__xa_raw_i64_struct") or
                al_equal(hn, "__xa_raw_i64_ref") or
                al_equal(hn, "__xa_plain_vec_p") or
                al_equal(hn, "__xa_raw_f64_struct_p") or
                al_equal(hn, "__xa_raw_i64_struct_p")):
                return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
            elif al_equal(hn, "values"):
                if al_num_eq(xa_list_len(args), 1):
                    return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                else:
                    return cons(None, None)
            elif al_equal(hn, "__xa_uniq"):
                return xa_be_a64_ast_sv_expr_loop((cons(cons(nth(1, args), env), rem) if pairp(tail(args)) else rem), fn_sigs, fn_lbl_map, deps)
            elif (al_equal(hn, "progn") or al_equal(hn, "with-arena") or al_equal(hn, "and")):
                return xa_be_a64_ast_sv_expr_loop((rem if (args is None) else cons(cons(head(reverse(args)), env), rem)), fn_sigs, fn_lbl_map, deps)
            elif al_equal(hn, "or"):
                return xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_all(args, env, rem), fn_sigs, fn_lbl_map, deps)
            elif al_equal(hn, "if"):
                if (tail(args) is None):
                    return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                else:
                    s1 = cons(cons(nth(1, args), env), rem)
                    s2 = (cons(cons(nth(2, args), env), s1) if pairp(tail(tail(args))) else s1)
                    return xa_be_a64_ast_sv_expr_loop(s2, fn_sigs, fn_lbl_map, deps)
            elif al_equal(hn, "cond"):
                return xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_cond(args, env, rem), fn_sigs, fn_lbl_map, deps)
            elif al_equal(hn, "case"):
                if (args is None):
                    return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                else:
                    return xa_be_a64_ast_sv_expr_loop(xa_be_a64_ast_sv_push_case(tail(args), env, rem), fn_sigs, fn_lbl_map, deps)
            elif (al_equal(hn, "let") or al_equal(hn, "let*")):
                if ((args is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return cons(None, None)
                else:
                    nenv = xa_air_l_bind_let_names(head(args), env)
                    bdy = tail(args)
                    return xa_be_a64_ast_sv_expr_loop((rem if (bdy is None) else cons(cons(head(reverse(bdy)), nenv), rem)), fn_sigs, fn_lbl_map, deps)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((args is None) or (tail(args) is None) or (not al_truthy(xa_air_proper_list_p(head(args))))):
                    return cons(None, None)
                else:
                    nenv = xa_air_l_bind_sym_names(head(args), env)
                    bdy = tail(tail(args))
                    return xa_be_a64_ast_sv_expr_loop((rem if (bdy is None) else cons(cons(head(reverse(bdy)), nenv), rem)), fn_sigs, fn_lbl_map, deps)
            elif al_equal(hn, "apply"):
                if (pairp(args) and
                    symbolp(head(args)) and
                    al_truthy((
                        lambda an0:
                            (
                                lambda a_ali:
                                    (
                                        lambda an:
                                            (
                                                (
                                                    al_equal(an, "+") or
                                                    (
                                                        al_equal(an, "*") or
                                                        (
                                                            al_equal(an, "list") or
                                                            (al_equal(an, "vec") or (al_equal(an, "append") or al_equal(an, "string-append")))
                                                        )
                                                    )
                                                )
                                                if al_truthy((a_ali if al_truthy(a_ali) else al_bool((not al_truthy(xa_sb_has_p(an0, env))))))
                                                else None
                                            )
                                    )((xa_bi_name(an0) if al_truthy(a_ali) else an0))
                            )(xa_bi_alias_p(an0))
                    )(symbol_to_string(head(args))))):
                    return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                else:
                    return cons(None, None)
            elif (al_equal(hn, "catch-return") or al_equal(hn, "return-val") or al_equal(hn, "->>")):
                return cons(None, None)
            elif al_truthy(is_ali):
                if al_truthy(xa_be_a64_ast_sv_builtin_p(hn)):
                    return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
                else:
                    return cons(None, None)
            elif al_truthy(xa_sb_has_p(hn, env)):
                return cons(None, None)
            elif al_truthy(xa_sb_has_p(hn, fn_sigs)):
                return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, cons(xa_be_a64_fn_lbl(hn, fn_lbl_map), deps))
            elif al_truthy(xa_be_a64_ast_sv_builtin_p(hn)):
                return xa_be_a64_ast_sv_expr_loop(rem, fn_sigs, fn_lbl_map, deps)
            else:
                return cons(None, None)

# Initial scan of parsed top-level AST defs for single-value return eligibility in the fused parallel pipeline.
def xa_be_a64_ast_sv_init(defs, fn_sigs, fn_lbl_map, sv_m, deps):
    if (defs is None):
        return cons(sv_m, deps)
    else:
        d = head(defs)
        fname = nth(0, d)
        sig = xa_sb_get_val(fname, fn_sigs)
        body = nth(4, d)
        is_main = nth(5, d)
        if ((not al_truthy(is_main)) and (not (sig is None)) and (not (nth(1, sig) > 1)) and pairp(body)):
            flbl = xa_be_a64_fn_lbl(fname, fn_lbl_map)
            env0 = xa_air_l_seed_param_names_set(nth(9, d), {})
            sr = xa_be_a64_ast_sv_expr_loop([cons(head(reverse(body)), env0)], fn_sigs, fn_lbl_map, None)
            if al_truthy(head(sr)):
                return xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, map_put(sv_m, flbl, True), (deps if (tail(sr) is None) else cons(cons(flbl, tail(sr)), deps)))
            else:
                return xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, sv_m, deps)
        else:
            return xa_be_a64_ast_sv_init(tail(defs), fn_sigs, fn_lbl_map, sv_m, deps)

# Compute the conservative set of top-level user function labels guaranteed to return with `[x28+224] == 0`
# for the fused parallel AArch64 pipeline (`>=64` defs).
def xa_be_a64_compute_ast_sv_lbls(defs, fn_sigs, fn_lbl_map):
    ir = xa_be_a64_ast_sv_init(defs, fn_sigs, fn_lbl_map, {}, None)
    if (tail(ir) is None):
        return head(ir)
    else:
        return xa_be_a64_sv_fixpoint(tail(ir), head(ir))

# Partition top-level AST definitions into parallel tasks with disjoint label-id and data-id ranges
# for the fused AST -> AIR-H -> AIR-L -> AArch64 packed pipeline (`prof` and `sv-m` ride along).
def xa_be_a64_split_fused_chunks_loop(items, k, nworkers, q, r, id0, cmodp, fn_sigs, fn_lbl_map0, top_fn, prof, sv_m, acc):
    if (k >= nworkers):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ck = (q + (1 if (k < r) else 0))
        pr = xa_be_a64_par_take_drop(items, ck, None)
        task = [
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
        ]
        return xa_be_a64_split_fused_chunks_loop(tail(pr), (k + 1), nworkers, q, r, id0, cmodp, fn_sigs, fn_lbl_map0, top_fn, prof, sv_m, cons(task, acc))

# Deduplicate string runtime references incrementally into `(seen . acc)` while streaming fused chunks.
def xa_be_a64_dedup_refs_loop(xs, seen, acc):
    if (xs is None):
        return cons(seen, acc)
    else:
        x = head(xs)
        if (stringp(x) and (not (x in seen))):
            return xa_be_a64_dedup_refs_loop(tail(xs), map_put(seen, x, True), cons(x, acc))
        else:
            return xa_be_a64_dedup_refs_loop(tail(xs), seen, acc)

# Run per-function AIR-H opt, H2L lowering, AIR-L opt, optional `--profile` fid tagging, incremental ref/bclo/JIT
# scanning, AArch64 codegen (with module `sv-m`), and streaming assembly in one fused pass.
def xa_be_a64_par_fused_chunk_loop(hfuncs, data_kinds, funs, top_fn, prof, sv_m, fn_lbl_map, data_map, bclo_tbl, mod, sst, target, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc):
    if (hfuncs is None):
        return [mod, sst, jit_p, bclo_seen, bclo_acc, rt_acc]
    else:
        afn1 = xa_air_opt_h_fn_dk(head(hfuncs), data_kinds)
        afn2 = xa_air_h2l_fn_with_data(afn1, data_kinds)
        afn3 = xa_air_opt_l_fn(afn2)
        afn4 = (afn3 if (prof is None) else xa_air_attach_prof_fid_one(afn3, funs, top_fn))
        blks = xa_air_fn_blocks(afn4)
        nb = xa_air_v_nblks(blks)
        fn_refs = (None if al_truthy(jit_p) else xa_air_rt_shake_scan_blks(blks, 0, nb, None))
        br = (
            cons(bclo_seen, bclo_acc)
            if al_truthy(jit_p)
            else xa_air_rt_collect_blks_bclos(blks, 0, nb, bclo_tbl, bclo_seen, bclo_acc)
        )
        nb_seen = head(br)
        nb_acc = tail(br)
        jit1 = (
            jit_p
            if al_truthy(jit_p)
            else al_or(
                xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn4)),
                lambda: al_or(
                    xa_air_m4b_any_full_runtime_ref_p(fn_refs),
                    lambda: (xa_air_m4b_any_full_runtime_ref_p(nb_acc) if (not al_eq(nb_acc, bclo_acc)) else None)
                )
            )
        )
        rr = (
            cons(rt_seen, rt_acc)
            if al_truthy(jit1)
            else xa_be_a64_dedup_refs_loop(fn_refs, rt_seen, rt_acc)
        )
        res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
            afn4,
            fn_lbl_map,
            data_map,
            mod,
            None,
            None,
            target,
            sv_m,
            sym("local")
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            new_mod = nth(1, payload)
            fn_ir = xa_be_a64_qs_guard_fn_ir(nth(0, payload), new_mod, mod)
            nsst = xa_be_a64_stream_add_fn_ir(fn_ir, 0, sst)
            return xa_be_a64_par_fused_chunk_loop(tail(hfuncs), data_kinds, funs, top_fn, prof, sv_m, fn_lbl_map, data_map, bclo_tbl, xa_be_a64_cmod_reset_code(new_mod), nsst, target, jit1, nb_seen, nb_acc, head(rr), tail(rr))

# Worker entry point for large programs (>=64 defs): lowers AST defs through AIR to a packed AArch64 chunk
# and streams runtime shaker references, builtin closure refs, and JIT usage flags incrementally.
def xa_be_a64_par_fused_chunk(task):
    k = nth(0, task)
    base_id = nth(1, task)
    base_did = nth(2, task)
    chunk_defs = nth(3, task)
    cmodp = nth(4, task)
    fn_sigs = nth(5, task)
    fn_lbl_map0 = nth(6, task)
    top_fn = nth(7, task)
    prof = nth(8, task)
    sv_m = (nth(9, task) if (xa_list_len(task) > 9) else None)
    st0 = xa_air_l_mk_st(fn_sigs, {}, None, base_did)
    st0a = xa_air_l_st_set_opts(st0, True, None, None, top_fn)
    lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, None)
    if al_truthy(xa_air_err_p(lr)):
        raise RuntimeError(tail(lr))
    else:
        hfuncs = head(tail(lr))
        chunk_data = tail(tail(lr))
        data_map = xa_air_build_data_map_loop(chunk_data, {})
        data_kinds = xa_air_h2l_build_data_kinds(chunk_data, {})
        objpfx = ("_c" + (str(k) + "_"))
        fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(hfuncs, fn_lbl_map0, objpfx, 0)
        m0a = xa_be_a64_cmod_chunk_init(cmodp, base_id)
        m0 = xa_be_a64_cmod_set_data(
            m0a,
            xa_air_emit_lam_clos_loop(hfuncs, fn_lbl_map, top_fn, fn_lbl_map0, xa_cmod_xcmdata(m0a))
        )
        bclo_tbl = xa_air_rt_bclo_table()
        target = xa_air_ra_target_a64()
        res = xa_be_a64_par_fused_chunk_loop(hfuncs, data_kinds, xa_cmod_xcmfuns(m0), top_fn, prof, sv_m, fn_lbl_map, data_map, bclo_tbl, m0, xa_be_a64_stream_new(0, None), target, None, {}, None, {}, None)
        mf = nth(0, res)
        csst = nth(1, res)
        jit0 = nth(2, res)
        bseen0 = nth(3, res)
        bacc0 = nth(4, res)
        rt_refs = nth(5, res)
        chunk = xa_be_a64_stream_finish_chunk(csst)
        b1 = (
            cons(bseen0, bacc0)
            if al_truthy(jit0)
            else xa_air_rt_scan_sexp_bclos(chunk_data, bclo_tbl, bseen0, bacc0)
        )
        b2 = (
            b1
            if al_truthy(jit0)
            else xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(mf), bclo_tbl, head(b1), tail(b1))
        )
        b3 = (
            b2
            if al_truthy(jit0)
            else xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(mf), bclo_tbl, head(b2), tail(b2))
        )
        bclo_refs = (None if al_truthy(jit0) else reverse(tail(b3)))
        uses_jit_p = (jit0 if al_truthy(jit0) else xa_air_m4b_any_full_runtime_ref_p(bclo_refs))
        u_refs = (None if al_truthy(uses_jit_p) else rt_refs)
        return xa_air_ok([chunk, mf, u_refs, bclo_refs, uses_jit_p])

# Merge results of fused parallel workers (packed chunks, cmod interns, runtime refs, bclo refs, JIT flag).
def xa_be_a64_par_merge_fused_res(res_vec, idx, nchunks, cmod, new_id, chunks_rev, urefs_rev, bclo_refs, uses_jit_p, syms, symord, strs, strord, bigs, bigord, quos, data):
    if (idx >= nchunks):
        return xa_air_ok(
            [
                reverse(chunks_rev),
                xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data),
                reverse(urefs_rev),
                bclo_refs,
                uses_jit_p
            ]
        )
    else:
        cr = al_at(res_vec, idx)
        if al_truthy(xa_air_err_p(cr)):
            return cr
        else:
            pl = tail(cr)
            ch = nth(0, pl)
            cm = nth(1, pl)
            curefs = nth(2, pl)
            cbclos = nth(3, pl)
            cjit = nth(4, pl)
            csymord = xa_cmod_xcmsymord(cm)
            cstrord = xa_cmod_xcmstrord(cm)
            cbigord = xa_cmod_xcmbigord(cm)
            cquos = xa_cmod_xcmquos(cm)
            cdata = xa_cmod_xcmdata(cm)
            return xa_be_a64_par_merge_fused_res(res_vec, al_wrap((idx + 1)), nchunks, xa_dws_merge_dbg_cm(cmod, cm), new_id, cons(ch, chunks_rev), xa_rev_prepend(curefs, urefs_rev), xa_be_a64_merge_bclos(bclo_refs, cbclos), (uses_jit_p if al_truthy(uses_jit_p) else cjit), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(cquos, quos), xa_append_fast(cdata, data))

# Verify and parallel-compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
def xa_be_a64_compile_mod_par_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, verify_p, check_p):
    vres = (xa_air_verify_mod_opts(air_l_mod, allow_priv_p) if al_truthy(verify_p) else [True, None])
    if (nth(0, vres) is None):
        return xa_air_err(("AIR module verification failed: " + xa_be_a64_join_errs(nth(1, vres))))
    else:
        dm = xa_be_a64_build_data_map_loop(xa_air_mod_data(air_l_mod), {})
        return xa_be_a64_compile_mod_par(xa_air_mod_funcs(air_l_mod), fn_lbl_map, dm, cmod, fast_ra_p, check_p)

# Verify and sequentially compile an AIR-L module to AArch64 IR lists with explicit privilege/check flags.
def xa_be_a64_compile_mod_full_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, verify_p, check_p):
    vres = (xa_air_verify_mod_opts(air_l_mod, allow_priv_p) if al_truthy(verify_p) else [True, None])
    if (nth(0, vres) is None):
        return xa_air_err(("AIR module verification failed: " + xa_be_a64_join_errs(nth(1, vres))))
    else:
        dm = xa_be_a64_build_data_map_loop(xa_air_mod_data(air_l_mod), {})
        return xa_be_a64_compile_mod_loop_opts(
            xa_air_mod_funcs(air_l_mod),
            fn_lbl_map,
            dm,
            cmod,
            fast_ra_p,
            check_p,
            None
        )

# Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
def xa_be_a64_compile_mod_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p):
    return xa_be_a64_compile_mod_full_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, True, True)

# Public entry point to verify and compile a standard AIR-L module to AArch64 IR lists.
def xa_be_a64_compile_mod(air_l_mod, fn_lbl_map, cmod, fast_ra_p):
    return xa_be_a64_compile_mod_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, None)

