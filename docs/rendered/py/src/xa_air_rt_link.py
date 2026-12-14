# [Alien pure view (python) | 116 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Identifies runtime builtins using the variadic ABI (arity = -1) in the function-label table.
def xa_air_rt_variadic_rt_p(nm):
    return (
        al_equal(nm, "rt_b_vec") or
        (
            al_equal(nm, "rt_b_list") or
            (
                al_equal(nm, "rt_b_append") or
                (
                    al_equal(nm, "rt_b_string_append") or
                    (
                        al_equal(nm, "rt_b_print") or
                        (
                            al_equal(nm, "rt_b_print_err") or
                            (
                                al_equal(nm, "rt_b_error") or
                                (
                                    al_equal(nm, "rt_b_add") or
                                    (
                                        al_equal(nm, "rt_b_sub") or
                                        (
                                            al_equal(nm, "rt_b_mul") or
                                            (
                                                al_equal(nm, "rt_b_funcall") or
                                                (
                                                    al_equal(nm, "rt_b_apply") or
                                                    (
                                                        al_equal(nm, "rt_b_fx_sub_v") or
                                                        (
                                                            al_equal(nm, "rt_b_map_new") or
                                                            (
                                                                al_equal(nm, "rt_b_xa_jit_sandbox") or
                                                                (al_equal(nm, "rt_b_xa_jit_sandbox_stats") or al_equal(nm, "rt_b_xa_jit_sandbox_isolated"))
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

# Registers any extra (entry alias ...) labels from a routine's attributes into the label map.
def xa_air_rt_reg_entry_aliases(aliases, arity, acc):
    if (aliases is None):
        return acc
    else:
        it = head(aliases)
        if (pairp(it) and al_equal(str(head(it)), "entry")):
            return xa_air_rt_reg_entry_aliases(tail(aliases), arity, xa_air_rt_reg_entry_names(tail(it), arity, acc))
        else:
            return xa_air_rt_reg_entry_aliases(tail(aliases), arity, acc)

# Inserts each entry-alias symbol into the (label nil arity) dispatch map.
def xa_air_rt_reg_entry_names(names, arity, acc):
    if (names is None):
        return acc
    else:
        s = str(head(names))
        return xa_air_rt_reg_entry_names(tail(names), arity, xa_sb_put(s, [s, None, arity], acc))

# Builds the runtime function-label map (name -> (label nil arity)) from lowered AIR-L functions.
def xa_air_rt_build_fn_lbl_loop(fns, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        arity = (-1 if al_truthy(xa_air_rt_variadic_rt_p(nm)) else xa_list_len(xa_air_fn_params(fn)))
        __th_1 = acc
        __th_2 = xa_sb_put(nm, [nm, None, arity], __th_1)
        __th_3 = xa_air_rt_reg_entry_aliases(xa_air_fn_attrs(fn), arity, __th_2)
        return xa_air_rt_build_fn_lbl_loop(tail(fns), __th_3)

# Returns the function-label map for the M4a core runtime plus the hand-assembled rt_gc_entry trampoline.
def xa_air_rt_core_fn_lbl_map():
    m0 = xa_air_rt_build_fn_lbl_loop(xa_air_mod_funcs(xa_air_rt_core_mod("x86-64")), {})
    return xa_sb_put("rt_gc_entry", ["rt_gc_entry", None, 0], m0)

# Flattens the static (data ...) forms of core, W1 (num/data/sys), W2 (sb/par), and PAL in merge order: the data
# prefix of `xa-air-rt-full-merged-forms`, built without touching any routine form.
def xa_air_rt_full_data_forms():
    return xa_air_rt_full_data_forms_pal(xa_air_rt_pal_data())

# `xa-air-rt-full-data-forms` over an already computed PAL data list (callers that also index the PAL labels).
def xa_air_rt_full_data_forms_pal(pal):
    return xa_air_rt_flatten_data(
        [
            xa_air_rt_core_data(),
            xa_air_rt_w1n_data(),
            xa_air_rt_w1d_data(),
            xa_air_rt_w1s_data(),
            xa_air_rt_w1f_data(),
            xa_air_rt_w1u_data(),
            xa_air_rt_w2s_data(),
            xa_air_rt_w2p_data(),
            pal
        ],
        None
    )

# Assembles and merges all static data and layered routines across core, W1 (num/data/sys), W2 (sb/par), and PAL.
def xa_air_rt_full_merged_forms():
    dlist = xa_air_rt_full_data_forms()
    routine_lists = [
        xa_air_rt_core_routines(),
        xa_air_rt_w1n_routines(),
        xa_air_rt_w1d_routines(),
        xa_air_rt_w1s_routines(),
        xa_air_rt_w1f_routines(),
        xa_air_rt_w1u_routines(),
        xa_air_rt_w2s_routines(),
        xa_air_rt_w2p_routines(),
        xa_air_rt_pal_routines()
    ]
    routines = xa_air_rt_merge_routine_groups(routine_lists, None)
    return xa_append_fast(dlist, routines)

# Adds the arch-specific hand-assembled trampolines (GC, closure call, try/unwind, clone, JIT, longjmp) to a label map.
def xa_air_rt_add_tramp_lbls(m):
    __th_1 = m
    __th_2 = xa_sb_put("rt_gc_entry", ["rt_gc_entry", None, 0], __th_1)
    __th_3 = xa_sb_put("rt_call_clo", ["rt_call_clo", None, 3], __th_2)
    __th_4 = xa_sb_put("rt_call_clo_vec", ["rt_call_clo_vec", None, 2], __th_3)
    __th_5 = xa_sb_put("rt_b_xa_try", ["rt_b_xa_try", None, 1], __th_4)
    __th_6 = xa_sb_put("rt_unwind_return", ["rt_unwind_return", None, 1], __th_5)
    __th_7 = xa_sb_put("rt_clone_thread", ["rt_clone_thread", None, 4], __th_6)
    __th_8 = xa_sb_put("rt_jit_invoke_tramp", ["rt_jit_invoke_tramp", None, 7], __th_7)
    __th_9 = xa_sb_put("rt_sb_longjmp", ["rt_sb_longjmp", None, 1], __th_8)
    __th_10 = xa_sb_put("rt_lib_run_init_on_tc", ["rt_lib_run_init_on_tc", None, 1], __th_9)
    __th_11 = xa_sb_put("xa_init_program", ["xa_init_program", None, 0], __th_10)
    __th_12 = xa_sb_put("rt_sha256_blocks_shani", ["rt_sha256_blocks_shani", None, 3], __th_11)
    __th_13 = xa_sb_put("rt_crc32c_hw", ["rt_crc32c_hw", None, 3], __th_12)
    __th_14 = xa_sb_put("rt_x64_detect_avx2_fma", ["rt_x64_detect_avx2_fma", None, 0], __th_13)
    __th_15 = xa_sb_put("rt_x64_detect_avx512vl_dq", ["rt_x64_detect_avx512vl_dq", None, 0], __th_14)
    __th_16 = xa_sb_put("rt_x64_detect_sse41", ["rt_x64_detect_sse41", None, 0], __th_15)
    __th_17 = xa_sb_put("rt_x64_detect_sha_ni", ["rt_x64_detect_sha_ni", None, 0], __th_16)
    __th_18 = xa_sb_put("rt_aead_hw_probe", ["rt_aead_hw_probe", None, 1], __th_17)
    __th_19 = xa_sb_put("rt_aead_aes128_ecb_hw", ["rt_aead_aes128_ecb_hw", None, 1], __th_18)
    __th_20 = xa_sb_put("rt_aead_aes_ecb_hw", ["rt_aead_aes_ecb_hw", None, 1], __th_19)
    __th_21 = xa_sb_put("rt_aead_aes128_cbcmac_hw", ["rt_aead_aes128_cbcmac_hw", None, 1], __th_20)
    __th_22 = xa_sb_put("rt_aead_aes128_ctr_hw", ["rt_aead_aes128_ctr_hw", None, 1], __th_21)
    __th_23 = xa_sb_put("rt_aead_aes128_gcm_hw", ["rt_aead_aes128_gcm_hw", None, 1], __th_22)
    __th_24 = xa_sb_put("rt_aead_aes256_gcm_hw", ["rt_aead_aes256_gcm_hw", None, 1], __th_23)
    __th_25 = xa_sb_put("rt_aead_chacha20_avx2", ["rt_aead_chacha20_avx2", None, 1], __th_24)
    __th_26 = xa_sb_put("rt_aead_chacha20_avx512", ["rt_aead_chacha20_avx512", None, 1], __th_25)
    __th_27 = xa_sb_put("rt_aead_aes256_gcm_siv_hw", ["rt_aead_aes256_gcm_siv_hw", None, 1], __th_26)
    __th_28 = xa_sb_put("rt_argon2_fill_block_avx512", ["rt_argon2_fill_block_avx512", None, 4], __th_27)
    __th_29 = xa_sb_put("rt_argon2_fill_block_avx2", ["rt_argon2_fill_block_avx2", None, 4], __th_28)
    __th_30 = xa_sb_put("rt_sha512_hw_probe", ["rt_sha512_hw_probe", None, 1], __th_29)
    __th_31 = xa_sb_put("rt_sha512_blocks_hw", ["rt_sha512_blocks_hw", None, 4], __th_30)
    __th_32 = xa_sb_put("rt_sha512_blocks_avx512", ["rt_sha512_blocks_avx512", None, 4], __th_31)
    __th_33 = xa_sb_put("rt_pqc_hw_probe", ["rt_pqc_hw_probe", None, 1], __th_32)
    __th_34 = xa_sb_put("rt_keccak4x_hw", ["rt_keccak4x_hw", None, 2], __th_33)
    __th_35 = xa_sb_put("rt_keccak1x_hw", ["rt_keccak1x_hw", None, 2], __th_34)
    __th_36 = xa_sb_put("rt_keccak1x_avx512", ["rt_keccak1x_avx512", None, 2], __th_35)
    __th_37 = xa_sb_put("rt_keccak1x_absorb_avx512", ["rt_keccak1x_absorb_avx512", None, 5], __th_36)
    __th_38 = xa_sb_put("rt_pqmul_avx2", ["rt_pqmul_avx2", None, 6], __th_37)
    __th_39 = xa_sb_put("rt_ntt_avx2", ["rt_ntt_avx2", None, 4], __th_38)
    __th_40 = xa_sb_put("rt_ecc_hw_probe", ["rt_ecc_hw_probe", None, 1], __th_39)
    __th_41 = xa_sb_put("rt_fe25519_mul_hw", ["rt_fe25519_mul_hw", None, 3], __th_40)
    __th_42 = xa_sb_put("rt_fe25519_sq_hw", ["rt_fe25519_sq_hw", None, 3], __th_41)
    __th_43 = xa_sb_put("rt_p256_mont_mul_hw", ["rt_p256_mont_mul_hw", None, 3], __th_42)
    __th_44 = xa_sb_put("rt_p256_mont_sq_hw", ["rt_p256_mont_sq_hw", None, 3], __th_43)
    __th_45 = xa_sb_put("rt_fe25519_add_hw", ["rt_fe25519_add_hw", None, 3], __th_44)
    __th_46 = xa_sb_put("rt_fe25519_sub_hw", ["rt_fe25519_sub_hw", None, 3], __th_45)
    __th_47 = xa_sb_put("rt_p256_add_hw", ["rt_p256_add_hw", None, 3], __th_46)
    __th_48 = xa_sb_put("rt_p256_sub_hw", ["rt_p256_sub_hw", None, 3], __th_47)
    __th_49 = xa_sb_put("rt_p256_dbl_hw", ["rt_p256_dbl_hw", None, 2], __th_48)
    __th_50 = xa_sb_put("rt_p256_madd_hw", ["rt_p256_madd_hw", None, 4], __th_49)
    __th_51 = xa_sb_put("rt_fe25519_ed_dbl_hw", ["rt_fe25519_ed_dbl_hw", None, 3], __th_50)
    __th_52 = xa_sb_put("rt_fe25519_ed_add_hw", ["rt_fe25519_ed_add_hw", None, 4], __th_51)
    __th_53 = xa_sb_put("rt_ecc_lookup_hw", ["rt_ecc_lookup_hw", None, 5], __th_52)
    __th_54 = xa_sb_put("rt_p384_mont_mul_hw", ["rt_p384_mont_mul_hw", None, 3], __th_53)
    __th_55 = xa_sb_put("rt_p384_mont_sq_hw", ["rt_p384_mont_sq_hw", None, 3], __th_54)
    __th_56 = xa_sb_put("rt_p384_add_hw", ["rt_p384_add_hw", None, 3], __th_55)
    __th_57 = xa_sb_put("rt_p384_sub_hw", ["rt_p384_sub_hw", None, 3], __th_56)
    __th_58 = xa_sb_put("rt_p384_lookup_hw", ["rt_p384_lookup_hw", None, 4], __th_57)
    __th_59 = xa_sb_put("rt_modexp_hw_probe", ["rt_modexp_hw_probe", None, 1], __th_58)
    __th_60 = xa_sb_put("rt_mont_mul_hw", ["rt_mont_mul_hw", None, 6], __th_59)
    __th_61 = xa_sb_put("rt_mont_sqr_hw", ["rt_mont_sqr_hw", None, 6], __th_60)
    __th_62 = xa_sb_put("rt_mont_gather_hw", ["rt_mont_gather_hw", None, 4], __th_61)
    __th_63 = xa_sb_put("rt_mont_rmodn_hw", ["rt_mont_rmodn_hw", None, 4], __th_62)
    __th_64 = xa_sb_put("rt_ffi_bmi2_probe", ["rt_ffi_bmi2_probe", None, 1], __th_63)
    __th_65 = xa_sb_put("rt_ffi_leb128_dec_bmi2", ["rt_ffi_leb128_dec_bmi2", None, 5], __th_64)
    return xa_sb_put("rt_ffi_leb128_enc_bmi2", ["rt_ffi_leb128_enc_bmi2", None, 5], __th_65)

# True when `target` (string or target descriptor) uses x86-64 SysV ABI (where hand-assembled AEAD/ECC/ModExp HW leaves are linked).
def xa_air_rt_target_x64_sysv_p(target):
    ch = xa_air_rt_target_chain(target)
    return (
        al_bool((not (xa_air_rt_in_list_p("x86-64", ch) is None))) and
        al_bool((xa_air_rt_in_list_p("windows", ch) is None))
    )

# True when `target` is a non-Apple, non-Windows AArch64 target whose backend substitutes the hand-written
# AESE/PMULL AEAD leaves (`xa_comp_aead_a64.aln`) for the `a64-aead-hw` stubs.
def xa_air_rt_target_a64_hw_aead_p(target):
    ch = xa_air_rt_target_chain(target)
    return (
        al_bool((not (xa_air_rt_in_list_p("aarch64", ch) is None))) and
        (
            al_bool((xa_air_rt_in_list_p("windows", ch) is None)) and
            al_bool((not al_truthy(xa_air_rt_target_apple_p(target))))
        )
    )

# True when `target` (string or target descriptor) uses x86-64 SysV ABI for BMI2 LEB128 HW leaves.
def xa_air_rt_target_x64_sysv_bmi2_p(target):
    ch = xa_air_rt_target_chain(target)
    return (
        al_bool((not (xa_air_rt_in_list_p("x86-64", ch) is None))) and
        al_bool((xa_air_rt_in_list_p("windows", ch) is None))
    )

# Assembles merged runtime forms for a specific target, layering Win32 PAL overrides and non-x64 HW stubs.
def xa_air_rt_full_merged_forms_for(target):
    if al_truthy(xa_air_rt_target_windows_p(target)):
        data_list = [
            xa_air_rt_core_data(),
            xa_air_rt_w1n_data(),
            xa_air_rt_w1d_data(),
            xa_air_rt_w1s_data(),
            xa_air_rt_w1f_data(),
            xa_air_rt_w1u_data(),
            xa_air_rt_w2s_data(),
            xa_air_rt_w2p_data(),
            xa_air_rt_pal_data(),
            xa_air_rt_pal_win_data()
        ]
        routine_lists = [
            xa_air_rt_core_routines(),
            xa_air_rt_w1n_routines(),
            xa_air_rt_w1d_routines(),
            xa_air_rt_w1d_aead_nonx64_stubs(),
            xa_air_rt_w1d_modexp_nonx64_stubs(),
            xa_air_rt_w1s_routines(),
            xa_air_rt_w1f_routines(),
            xa_air_rt_w1u_routines(),
            xa_air_rt_w2s_routines(),
            xa_air_rt_w2p_routines(),
            xa_air_rt_pal_routines(),
            xa_air_rt_pal_ffi_bmi2_nonx64_stubs(),
            xa_air_rt_pal_win_routines()
        ]
        dlist = xa_air_rt_flatten_data(data_list, None)
        routines = xa_air_rt_merge_routine_groups(routine_lists, None)
        return xa_append_fast(dlist, routines)
    else:
        f0 = xa_air_rt_full_merged_forms()
        f1 = (f0 if al_truthy(xa_air_rt_target_x64_sysv_p(target)) else (xa_append_fast(
            xa_append_fast(f0, xa_air_rt_w1d_aead_a64_stubs()),
            xa_air_rt_w1d_modexp_nonx64_stubs()
        ) if al_truthy(xa_air_rt_target_a64_hw_aead_p(target)) else xa_append_fast(
            xa_append_fast(f0, xa_air_rt_w1d_aead_nonx64_stubs()),
            xa_air_rt_w1d_modexp_nonx64_stubs()
        )))
        if al_truthy(xa_air_rt_target_x64_sysv_bmi2_p(target)):
            return f1
        else:
            return xa_append_fast(f1, xa_air_rt_pal_ffi_bmi2_nonx64_stubs())

# Lowers the complete merged portable runtime (xa_rt_full) with effect inference for the requested target.
def xa_air_rt_full_mod(target):
    return xa_air_rt_lower_mod("xa_rt_full", xa_air_rt_full_merged_forms_for(target), target)

# Lowers the full runtime without effect fixup and pairs it with its complete function-label map.
def xa_air_rt_full_mod_and_lbl_map(target):
    rt_mod = xa_air_rt_lower_mod_opts("xa_rt_full", xa_air_rt_full_merged_forms_for(target), target, None)
    lbl_map = xa_air_rt_add_tramp_lbls(xa_air_rt_build_fn_lbl_loop(xa_air_mod_funcs(rt_mod), {}))
    return cons(rt_mod, lbl_map)

# Builds the function-label map directly from raw routine headers without paying full lowering cost.
def xa_air_rt_hdr_lbl_loop(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine")):
            hdr = xa_air_rt_parse_routine_hdr(f)
            nm = nth(0, hdr)
            params = nth(1, hdr)
            attrs = nth(3, hdr)
            arity = (-1 if al_truthy(xa_air_rt_variadic_rt_p(nm)) else xa_list_len(params))
            __th_1 = acc
            __th_2 = xa_sb_put(nm, [nm, None, arity], __th_1)
            __th_3 = xa_air_rt_reg_entry_aliases(attrs, arity, __th_2)
            return xa_air_rt_hdr_lbl_loop(tail(forms), __th_3)
        else:
            return xa_air_rt_hdr_lbl_loop(tail(forms), acc)

# Returns the complete runtime + trampoline function-label map parsed directly from merged routine headers.
def xa_air_rt_full_fn_lbl_map():
    return xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(xa_air_rt_full_merged_forms(), {}))

# Populates the builtin-closure table mapping rt_clo_* labels to (target-fn-label arity) descriptors.
def xa_air_rt_bclo_add_specs(specs, m):
    if (specs is None):
        return m
    else:
        sp = head(specs)
        sfx = nth(0, sp)
        arity = nth(1, sp)
        flbl = (("rt_b_" + sfx) if (tail(tail(sp)) is None) else nth(2, sp))
        clbl = ("rt_clo_" + sfx)
        return xa_air_rt_bclo_add_specs(tail(specs), xa_sb_put(clbl, [flbl, arity], m))

# First half of the builtin-closure descriptor map (core, collections, strings, packed vectors, concurrency).
# local
def xa_air_rt_bclo_table_a():
    m0 = xa_air_rt_bclo_add_specs([
        ["cons", 2],
        ["car", 1],
        ["cdr", 1],
        ["cadr", 1],
        ["cddr", 1],
        ["caar", 1],
        ["cdar", 1],
        ["list", -1],
        ["null", 1],
        ["not", 1],
        ["pairp", 1],
        ["symbolp", 1],
        ["stringp", 1],
        ["numberp", 1],
        ["functionp", 1],
        ["eq", 2],
        ["equal", 2],
        ["append", -1],
        ["reverse", 1],
        ["length", 1],
        ["nth", 2],
        ["elt", 2],
        ["assoc", 2],
        ["member", 2],
        ["add", -1],
        ["sub", -1],
        ["mul", -1],
        ["div", 2, "rt_div2"],
        ["mod", 2, "rt_mod2"],
        ["lt", 2],
        ["gt", 2],
        ["le", 2],
        ["ge", 2],
        ["num_eq", 2],
        ["string_length", 1],
        ["string_ref", 2],
        ["substring", 3],
        ["string_append", -1],
        ["string_downcase", 1],
        ["char_code", 1],
        ["string_to_symbol", 1],
        ["symbol_to_string", 1],
        ["string_to_number", 1],
        ["number_to_string", 1],
        ["funcall", -1],
        ["apply", -1],
        ["read_file", 1],
        ["write_file", 2],
        ["write_stdout", 1],
        ["read_line", 0],
        ["cli_args", 0],
        ["format_sexp", 1],
        ["format_program", 1],
        ["parse_lisp", 1],
        ["print", -1],
        ["print_err", -1],
        ["xa_try", 1],
        ["error", -1],
        ["vec", -1],
        ["vec_ref", 2],
        ["vec_set", 3],
        ["vec_len", 1],
        ["vecp", 1],
        ["make_map", 0],
        ["map", -1, "rt_b_map_new"],
        ["map_get", 2],
        ["map_put", 3],
        ["map_has", 2],
        ["map_del", 2],
        ["map_len", 1],
        ["map_keys", 1],
        ["mapp", 1],
        ["bytes_byte", 1],
        ["bytes_u32", 1],
        ["bytes_u64", 1],
        ["bytes_concat", 1],
        ["bytes_patch_u32", 3],
        ["bytes_write_file", 3],
        ["spawn", 2],
        ["self", 0],
        ["pidp", 1],
        ["send", 2],
        ["recv", 0],
        ["recv_timeout", 1],
        ["recv_mbox_raw", 1],
        ["recv_deadline", 1],
        ["recv_stash_put", 1],
        ["recv_stash_take", 0],
        ["monitor", 1],
        ["node_listen", 2],
        ["node_connect", 3],
        ["make_pid", 2],
        ["char_code_at", 2],
        ["string_eq_at", 3],
        ["string_find", 3],
        ["string_join", 2],
        ["xa_jit_call", 3],
        ["xa_jit_sandbox", -1],
        ["fx_add", 2],
        ["fx_sub", -1, "rt_b_fx_sub_v"],
        ["fx_mul", 2],
        ["fx_div", 2],
        ["fx_mod", 2],
        ["fx_lt", 2],
        ["fx_gt", 2],
        ["fx_le", 2],
        ["fx_ge", 2],
        ["fx_eq", 2],
        ["fxand", 2],
        ["fxor", 2],
        ["fxxor", 2],
        ["fxshl", 2],
        ["fxshr", 2],
        ["sys_argv", 0],
        ["sys_stat", 1],
        ["sys_lstat", 1],
        ["sys_readlink", 1],
        ["sys_getcwd", 0],
        ["append_file", 2],
        ["sys_mkdir", 1],
        ["sys_rename", 2],
        ["sys_unlink", 1],
        ["sys_time_ns", 0],
        ["sys_wall_seconds", 0],
        ["sys_readdir", 1],
        ["sys_exec", 2],
        ["proc_spawn", 1],
        ["proc_write", 2],
        ["proc_read_line", 1],
        ["proc_wait", 1],
        ["bytes_u32_at", 2],
        ["bytes_u64_at", 2],
        ["mmap_file", 1],
        ["f64_vec_axpy", 3],
        ["xa_jit_sandbox_stats", -1],
        ["unix_listen", 1],
        ["unix_accept", 1],
        ["unix_connect", 1],
        ["unix_read_line_bounded", 3],
        ["unix_read_line", 1],
        ["unix_write_bounded", 3],
        ["unix_write", 2],
        ["unix_close", 1],
        ["write_elf_raw", 2],
        ["shm_ring_attach", 1],
        ["shm_ring_call", 3],
        ["shm_ring_close", 1]
    ], {})
    return xa_air_rt_bclo_add_specs([
        ["bytes_skip_ws", 2],
        ["bytes_scan_atom", 2],
        ["bytes_find_byte", 3],
        ["bytes_find_non_ascii", 2],
        ["bytes_find_html_special", 2],
        ["bytes_find_byte_in", 4],
        ["bytes_find_json_special", 3],
        ["bytes_skip_json_ws", 3],
        ["strbuf_new", 1],
        ["strbufp", 1],
        ["strbuf_len", 1],
        ["strbuf_to_str", 1],
        ["strbuf_clear", 1],
        ["strbuf_push_byte", 2],
        ["strbuf_push_str", 2],
        ["strbuf_push_i64", 2],
        ["strbuf_push_slice", 4],
        ["strbuf_push_backref", 3],
        ["bytes_i64_at", 2],
        ["slice", 3],
        ["slicep", 1],
        ["slice_len", 1],
        ["slice_ref", 2],
        ["slice_to_string", 1],
        ["slice_to_symbol", 1],
        ["slice_eq", 2],
        ["map_from_pairs", 1],
        ["map_merge", 2],
        ["map_fold", 3],
        ["f64_vec_from_list", 1],
        ["f64_vec_len", 1],
        ["f64_vec_ref", 2],
        ["f64_vec_dot", 2],
        ["f64", 1],
        ["f64_to_int", 1],
        ["f64_to_str", 1],
        ["f64p", 1],
        ["f64_add", 2],
        ["f64_sub", 2],
        ["f64_mul", 2],
        ["f64_div", 2],
        ["f64_sqrt", 1],
        ["f64_floor", 1],
        ["f64_ceil", 1],
        ["f64_trunc", 1],
        ["f64_lt", 2],
        ["f64_gt", 2],
        ["f64_eq", 2],
        ["pmap", 2],
        ["len", 1],
        ["at", 2],
        ["put", 3],
        ["str", 1],
        ["sym", 1],
        ["int", 1],
        ["i64_vecp", 1],
        ["i64_vec_len", 1],
        ["i64_vec_make", 2],
        ["i64_vec_from_list", 1],
        ["i64_vec_ref", 2],
        ["i64_vec_set", 3],
        ["i64_vec_sum", 1],
        ["f64_vec_add", 2],
        ["f64_vec_mul", 2],
        ["f64_vec_scale", 2],
        ["f64_vec_sum", 1],
        ["f64_vec_set", 3],
        ["f32_vec_make", 2],
        ["f32_vec_from_list", 1],
        ["f32_vecp", 1],
        ["f64_vecp", 1],
        ["f32_vec_len", 1],
        ["f32_vec_ref", 2],
        ["f32_vec_set", 3],
        ["f32_vec_dot", 2],
        ["f32_vec_add", 2],
        ["f32_vec_scale", 2],
        ["f32_vec_sum", 1],
        ["i32_vec_make", 2],
        ["i32_vec_from_list", 1],
        ["i32_vecp", 1],
        ["i32_vec_len", 1],
        ["i32_vec_ref", 2],
        ["i32_vec_set", 3],
        ["i32_vec_add", 2],
        ["i32_vec_dot", 2],
        ["i32_vec_sum", 1],
        ["i32_vec_argon2_fill_block", 7],
        ["i32_vec_vp8l_xform", 6],
        ["i32_vec_jpeg_idct8x8", 5],
        ["i64_vec_jpeg_fdct8x8", 7],
        ["u8_vec_make", 2],
        ["u8_vec_from_list", 1],
        ["u8_vecp", 1],
        ["u8_vec_len", 1],
        ["u8_vec_ref", 2],
        ["u8_vec_set", 3],
        ["u8_vec_find", 3],
        ["u8_vec_copy_str", 3],
        ["u8_vec_copy_str_2d", 5],
        ["u8_vec_blit_2d", 8],
        ["u8_vec_u16_at", 2],
        ["u8_vec_u32_at", 2],
        ["u8_vec_u56_at", 2],
        ["u8_vec_set_u16", 3],
        ["u8_vec_set_u32", 3],
        ["u8_vec_set_u56", 3],
        ["u8_vec_copy", 5],
        ["u8_vec_fill", 4],
        ["u8_vec_eq_range", 5],
        ["u8_vec_byte_op", 8],
        ["u8_vec_lut256", 6],
        ["u8_vec_swizzle4", 6],
        ["u8_vec_deinterleave", 7],
        ["u8_vec_interleave", 7],
        ["u8_vec_macc_u8", 8],
        ["u8_vec_resample_h", 8],
        ["u8_vec_resample_v16", 8],
        ["u8_vec_png_unfilter_row", 9],
        ["u8_vec_vp8_lpf", 6],
        ["u8_vec_sum", 1],
        ["pmap_vec", 2],
        ["pfold", 4],
        ["par_run", 1],
        ["future", 1],
        ["force", 1],
        ["futurep", 1],
        ["sha256", 1],
        ["hmac_sha256", 2],
        ["xa_jit_sandbox_isolated", -1]
    ], m0)

# Second half of the builtin-closure descriptor map (FFI, fd/uring, SIMD kernels, crypto, word and vecx builtins).
# local
def xa_air_rt_bclo_table_b(m1):
    __th_1 = m1
    __th_2 = xa_air_rt_bclo_add_specs([
        ["ffi_ptr_add", 2, "rt_ffi_ptr_add"],
        ["ffi_read_bytes", 2, "rt_ffi_read_bytes"],
        ["ffi_write_bytes", 3, "rt_ffi_write_bytes"],
        ["ffi_read_str", 2, "rt_ffi_read_str"],
        ["ffi_read_cstr", 2, "rt_ffi_read_cstr"],
        ["ffi_read_i64", 2, "rt_ffi_read_i64"],
        ["ffi_read_i64_fx", 2, "rt_ffi_read_i64_fx"],
        ["ffi_write_i64", 3, "rt_ffi_write_i64"],
        ["ffi_read_i32", 2, "rt_ffi_read_i32"],
        ["ffi_read_u32", 2, "rt_ffi_read_u32"],
        ["ffi_write_i32", 3, "rt_ffi_write_i32"],
        ["ffi_read_f64", 2, "rt_ffi_read_f64"],
        ["ffi_read_f32", 2, "rt_ffi_read_f32"],
        ["ffi_write_f64", 3, "rt_ffi_write_f64"],
        ["ffi_write_f32", 3, "rt_ffi_write_f32"],
        ["ffi_read_u32_be", 2, "rt_ffi_read_u32_be"],
        ["ffi_write_u32_be", 3, "rt_ffi_write_u32_be"],
        ["ffi_read_u64_be", 2, "rt_ffi_read_u64_be"],
        ["ffi_write_u64_be", 3, "rt_ffi_write_u64_be"],
        ["ffi_read_u8", 2, "rt_ffi_read_u8"],
        ["ffi_write_u8", 3, "rt_ffi_write_u8"],
        ["ffi_memcpy", 3, "rt_ffi_memcpy"],
        ["ffi_memset", 3, "rt_ffi_memset"],
        ["ffi_find_json_special", 3, "rt_ffi_find_json_special"],
        ["ffi_skip_json_ws", 3, "rt_ffi_skip_json_ws"],
        ["ffi_span_eq", 3, "rt_ffi_span_eq"],
        ["ffi_copy_at", 5, "rt_ffi_copy_at"],
        ["ffi_scan_copy_json_str", 6, "rt_ffi_scan_copy_json_str"],
        ["ffi_parse_i64_to", 5, "rt_ffi_parse_i64_to"],
        ["ffi_parse_f64_to", 5, "rt_ffi_parse_f64_to"],
        ["ffi_memeq", 5, "rt_ffi_memeq"],
        ["ffi_read_leb128_to", 5, "rt_ffi_read_leb128_to"],
        ["ffi_read_zigzag_to", 5, "rt_ffi_read_zigzag_to"],
        ["ffi_read_zigzag_array", 5, "rt_ffi_read_zigzag_array"],
        ["ffi_write_leb128", 4, "rt_ffi_write_leb128"],
        ["ffi_write_zigzag", 4, "rt_ffi_write_zigzag"],
        ["ffi_write_zigzag_from", 5, "rt_ffi_write_zigzag_from"],
        ["ffi_write_zigzag_array", 5, "rt_ffi_write_zigzag_array"],
        ["ffi_write_i64_dec", 4, "rt_ffi_write_i64_dec"],
        ["ffi_read_f64_vec", 2, "rt_ffi_read_f64_vec"],
        ["ffi_read_f64_vec_into", 3, "rt_ffi_read_f64_vec_into"],
        ["ffi_write_f64_vec", 3, "rt_ffi_write_f64_vec"],
        ["ffi_read_i64_vec", 2, "rt_ffi_read_i64_vec"],
        ["ffi_write_i64_vec", 3, "rt_ffi_write_i64_vec"],
        ["ffi_f64_dot_ptr", 3, "rt_ffi_f64_dot_ptr"],
        ["ffi_f64_dot_norm_ptr", 3, "rt_ffi_f64_dot_norm_ptr"],
        ["ffi_alloc_buf", 1, "rt_ffi_alloc_buf"],
        ["ffi_free_buf", 2, "rt_ffi_free_buf"],
        ["ffi_state_get", 0, "rt_ffi_state_get"],
        ["ffi_state_set", 1, "rt_ffi_state_set"],
        ["ffi_handle_new", 1, "rt_ffi_handle_new"],
        ["ffi_handle_get", 1, "rt_ffi_handle_get"],
        ["ffi_handle_set", 2, "rt_ffi_handle_set"],
        ["ffi_handle_take", 1, "rt_ffi_handle_take"],
        ["ffi_handle_put", 2, "rt_ffi_handle_put"],
        ["ffi_handle_poison", 1, "rt_ffi_handle_poison"],
        ["ffi_handle_free", 1, "rt_ffi_handle_free"],
        ["ffi_handle_valid_p", 1, "rt_ffi_handle_valid_p"],
        ["ffi_ext_bytes_wrap", 1, "rt_ffi_ext_bytes_wrap"],
        ["ext_bytes_p", 1, "rt_ext_bytes_p"],
        ["ext_bytes_from_str", 1, "rt_ext_bytes_from_str"],
        ["ext_bytes_len", 1, "rt_ext_bytes_len"],
        ["mut_bytes_p", 1, "rt_mut_bytes_p"],
        ["mut_bytes_len", 1, "rt_mut_bytes_len"],
        ["mut_bytes_u8_at", 2, "rt_mut_bytes_u8_at"],
        ["mut_bytes_u16_at", 2, "rt_mut_bytes_u16_at"],
        ["mut_bytes_u32_at", 2, "rt_mut_bytes_u32_at"],
        ["mut_bytes_i64_at", 2, "rt_mut_bytes_i64_at"],
        ["mut_bytes_set_u8", 3, "rt_mut_bytes_set_u8"],
        ["mut_bytes_set_u16", 3, "rt_mut_bytes_set_u16"],
        ["mut_bytes_set_u32", 3, "rt_mut_bytes_set_u32"],
        ["mut_bytes_set_i64", 3, "rt_mut_bytes_set_i64"],
        ["mut_bytes_fill", 4, "rt_mut_bytes_fill"],
        ["mut_bytes_copy_from", 5, "rt_mut_bytes_copy_from"],
        ["mut_bytes_swizzle4", 6, "rt_mut_bytes_swizzle4"],
        ["mut_bytes_color_conv", 9, "rt_mut_bytes_color_conv"],
        ["mut_bytes_png_unfilter", 9, "rt_mut_bytes_png_unfilter"],
        ["mut_bytes_yuv420_to_rgba", 9, "rt_mut_bytes_yuv420_to_rgba"],
        ["ext_bytes_u8_at", 2, "rt_ext_bytes_u8_at"],
        ["ext_bytes_u16_at", 2, "rt_ext_bytes_u16_at"],
        ["ext_bytes_u32_at", 2, "rt_ext_bytes_u32_at"],
        ["ext_bytes_i64_at", 2, "rt_ext_bytes_i64_at"],
        ["ext_bytes_u64_at", 2, "rt_ext_bytes_u64_at"],
        ["ext_bytes_slice", 3, "rt_ext_bytes_slice"],
        ["ext_bytes_to_str", 3, "rt_ext_bytes_to_str"],
        ["ext_bytes_crc32c", 4, "rt_ext_bytes_crc32c"],
        ["ext_bytes_eq", 2, "rt_ext_bytes_eq"],
        ["ext_bytes_eq_str_at", 3, "rt_ext_bytes_eq_str_at"],
        ["ext_bytes_cmp_str_range", 4, "rt_ext_bytes_cmp_str_range"],
        ["ext_bytes_f32_dot_at", 4, "rt_ext_bytes_f32_dot_at"],
        ["ext_bytes_f32_l2_at", 4, "rt_ext_bytes_f32_l2_at"],
        ["ext_bytes_f32_certify_slab", 5, "rt_b_ext_bytes_f32_certify_slab"],
        ["ffi_secret_alloc", 1, "rt_ffi_secret_alloc"],
        ["ffi_zeroize", 2, "rt_ffi_zeroize"],
        ["sys_fd_read_ptr", 3],
        ["sys_fd_read_exact_ptr", 3],
        ["sys_fd_write_ptr", 3],
        ["sys_fd_read_bytes", 2],
        ["sys_fd_write_bytes", 4]
    ], __th_1)
    __th_3 = xa_air_rt_bclo_add_specs([
        ["fd_open", 3],
        ["fd_close", 1],
        ["fd_size", 1],
        ["fd_pread", 3],
        ["fd_pwrite", 3],
        ["fd_write_append", 2],
        ["fd_pread_u8", 3],
        ["fd_pwrite_u8", 5],
        ["fd_fdatasync", 1],
        ["fd_ftruncate", 2],
        ["fd_fallocate", 3],
        ["fd_fallocate_keep_size", 3],
        ["fd_pwrite_u8_slice", 5, "rt_b_fd_pwrite_u8"],
        ["crc32c_u8_vec", 4],
        ["crc32c_str", 4],
        ["crc32_ieee_u8_vec", 4],
        ["crc32_ieee_str", 4],
        ["adler32_update", 4],
        ["adler32_combine", 3],
        ["fd_fsync_dir", 1],
        ["fd_flock", 2],
        ["fd_mmap_ro", 3],
        ["fd_munmap", 1],
        ["fd_mmap_len", 1],
        ["fd_mmap_read_u8", 3],
        ["fd_mmap_read_i64", 2],
        ["fd_mmap_read_i64_vec", 3],
        ["fd_mmap_read_f64_vec", 3],
        ["fd_mmap_read_i32_vec", 3],
        ["fd_mmap_read_f32_vec", 3],
        ["bytes_crc32c", 3],
        ["bytes_to_i64_vec", 3],
        ["bytes_to_f64_vec", 3],
        ["bytes_to_i32_vec", 3],
        ["bytes_to_f32_vec", 3],
        ["bytes_from_tvec", 3],
        ["i32_vec_filter_range", 5],
        ["f64_vec_filter_sel", 5],
        ["i32_vec_hist", 4],
        ["f64_vec_scatter_add", 5],
        ["i64_vec_radix_part8", 4],
        ["i32_vec_pack_cond", 7],
        ["i64_vec_count_distinct_sel", 2],
        ["i64_vec_hash_sum", 4],
        ["f64_vec_mul_add1", 3],
        ["f64_vec_scatter_add2", 6],
        ["i32_vec_filter_sel", 4],
        ["f64_vec_dot_sel", 3],
        ["i32_vec_mask_range", 5],
        ["f64_vec_mask_filter", 6],
        ["f64_vec_mask_dot", 4],
        ["f32_vec_dot_batch", 8],
        ["f32_vec_dot_rows", 7],
        ["f32_vec_dot_at", 5],
        ["ext_bytes_f32_dot_batch", 9],
        ["ext_bytes_f32_beam_search", 4],
        ["f64_beam_reset", 4],
        ["f64_beam_merge", 7],
        ["f64_beam_pop", 2],
        ["f64_beam_sort", 3],
        ["f32_vec_rng_select", 10],
        ["f32_beam_step", 10],
        ["f32_beam_search", 10],
        ["u8_vec_hamming_rows", 6],
        ["u8_vec_adc_rows", 6],
        ["uring_probe", 0],
        ["uring_batch_pwrite_sync", 4],
        ["uring_batch_pread_u8", 3],
        ["uring_open", 1],
        ["uring_close", 1],
        ["uring_ring_pwrite_sync", 5],
        ["uring_ring_pread_u8", 4]
    ], __th_2)
    __th_4 = xa_air_rt_bclo_add_specs([
        ["bytes_u16_at", 2],
        ["bytes_u56_at", 2],
        ["bytes_u16be_at", 2],
        ["bytes_u32be_at", 2],
        ["fxmulhi", 2],
        ["strbuf_push_u16", 2],
        ["strbuf_push_u32", 2],
        ["strbuf_push_u56", 2],
        ["strbuf_push_u64", 2],
        ["bytes_f64_at", 2],
        ["bytes_f32_at", 2],
        ["bytes_f64be_at", 2],
        ["f64_vec_make", 2],
        ["vec_make", 2],
        ["bytes_ascii_upcase", 1],
        ["bytes_ascii_downcase", 1],
        ["bytes_xxh32", 4],
        ["bytes_xxh64", 4],
        ["bytes_xxh64_low", 4],
        ["bytes_aes128_ecb_block", 2],
        ["bytes_aes256_ecb_block", 2],
        ["bytes_aes128_ecb_decrypt_block", 2],
        ["bytes_aes256_ecb_decrypt_block", 2],
        ["bytes_aes128_cbc_mac", 3],
        ["bytes_aes128_ctr32be", 3],
        ["bytes_aes128_gcm_seal", 4],
        ["bytes_aes128_gcm_open", 4],
        ["bytes_aes256_gcm_seal", 4],
        ["bytes_aes256_gcm_open", 4],
        ["bytes_aes128_gcm_seal_iv", 4],
        ["bytes_aes128_gcm_open_iv", 4],
        ["bytes_aes256_gcm_seal_iv", 4],
        ["bytes_aes256_gcm_open_iv", 4],
        ["bytes_chacha20_poly1305_seal", 4],
        ["bytes_chacha20_poly1305_open", 4],
        ["secret_slot_from_ffi", 2],
        ["secret_slot_aead_seal_into", 7],
        ["secret_slot_aead_open_into", 7],
        ["bytes_sha256_midstate", 1],
        ["bytes_sha256_from_midstate", 5],
        ["bytes_sha256_slice", 4],
        ["bytes_sha512", 1],
        ["bytes_sha384", 1],
        ["bytes_sha1", 1],
        ["bytes_hmac_sha1", 2],
        ["bytes_hmac_sha256_init", 1],
        ["bytes_hmac_sha256_mac", 2],
        ["bytes_blake2b", 3],
        ["bytes_blake2b_param", 5],
        ["bytes_modexp_ct", 3],
        ["bytes_keccak_f1600", 1],
        ["bytes_keccak_absorb", 3],
        ["bytes_keccak_sponge", 4],
        ["i64_vec_ntt", 4],
        ["bytes_keccak_f1600_4x", 1],
        ["bytes_keccak_xof4x", 4],
        ["i64_vec_pqmul", 4],
        ["i64_vec_ecc", 4],
        ["strbuf_push_f64", 2],
        ["strbuf_push_f32", 2],
        ["f64_to_bits", 1],
        ["bits_to_f64", 1],
        ["i64_popcnt", 1],
        ["i64_ctz", 1],
        ["i64_clz", 1],
        ["f64_fma", 3],
        ["f32_fma", 3],
        ["f16_bits_to_f32", 1],
        ["f32_to_f16_bits", 1],
        ["vecx_append", 2],
        ["vecx_push", 2],
        ["vecx_sub", 3],
        ["vecx_take", 2],
        ["vecx_drop", 2],
        ["vecx_tail", 1]
    ], __th_3)
    return xa_air_rt_bclo_add_specs(xa_word_u64_bclo_specs(), __th_4)

# Returns the complete map of first-class builtin closure descriptors (rt_clo_*) emitted on demand.
def xa_air_rt_bclo_table():
    return xa_air_rt_bclo_table_b(xa_air_rt_bclo_table_a())

# Proven result kind of the f32 gather-dot, f64 beam, beam-step and diversity-selection runtime builtins (copying
# and in-place forms), else nil.
def xa_air_rt_simd_fact(rtn):
    if (al_equal(rtn, "rt_b_f32_vec_dot_at") or
        al_equal(rtn, "rt_ext_bytes_f32_dot_at") or
        al_equal(rtn, "rt_ext_bytes_f32_l2_at")):
        return ["kind", "f64"]
    elif (al_equal(rtn, "rt_b_f32_vec_rng_select") or al_equal(rtn, "rt_fbip_f32_vec_rng_select")):
        return ["kind", "i32-vec"]
    elif (al_equal(rtn, "rt_b_f32_vec_dot_batch") or
        al_equal(rtn, "rt_fbip_f32_vec_dot_batch") or
        al_equal(rtn, "rt_b_ext_bytes_f32_dot_batch") or
        al_equal(rtn, "rt_fbip_ext_bytes_f32_dot_batch") or
        al_equal(rtn, "rt_b_ext_bytes_f32_beam_search") or
        al_equal(rtn, "rt_fbip_ext_bytes_f32_beam_search") or
        al_equal(rtn, "rt_b_f32_vec_dot_rows") or
        al_equal(rtn, "rt_fbip_f32_vec_dot_rows") or
        al_truthy(string_eq_at(rtn, 0, "rt_b_f64_beam_")) or
        al_truthy(string_eq_at(rtn, 0, "rt_fbip_f64_beam_")) or
        al_equal(rtn, "rt_b_f32_beam_step") or
        al_equal(rtn, "rt_fbip_f32_beam_step") or
        al_equal(rtn, "rt_b_f32_beam_search") or
        al_equal(rtn, "rt_fbip_f32_beam_search") or
        al_equal(rtn, "rt_b_u8_vec_hamming_rows") or
        al_equal(rtn, "rt_fbip_u8_vec_hamming_rows") or
        al_equal(rtn, "rt_b_u8_vec_adc_rows") or
        al_equal(rtn, "rt_fbip_u8_vec_adc_rows")):
        return ["kind", "f64-vec"]
    else:
        return None

# Checks whether a string label is a fresh rt_clo_* entry in tbl (rejecting non-'r' prefixes before hashing).
def xa_air_rt_new_bclo_p(lbl, tbl, seen):
    return (
        (
            (
                (al_bool((not al_truthy(xa_sb_has_p(lbl, seen)))) if al_truthy(xa_sb_has_p(lbl, tbl)) else None)
                if al_truthy(string_eq_at(lbl, 0, "rt_clo_"))
                else None
            )
            if al_num_eq(al_at(lbl, 0), 114)
            else None
        )
        if (al_len(lbl) >= 7)
        else None
    )

# Records a referenced builtin closure label once if present in the builtin-closure table. Every table key
# starts with "rt_clo_", so a non-allocating prefix test rejects all other strings before any hashing.
def xa_air_rt_add_bclo(lbl, tbl, seen, acc):
    if (stringp(lbl) and al_truthy(xa_air_rt_new_bclo_p(lbl, tbl, seen))):
        return cons(xa_sb_put(lbl, True, seen), cons(lbl, acc))
    else:
        return cons(seen, acc)

# Resolves a __xa_b_* or builtin name from h.clo.new to its canonical rt_clo_* label.
def xa_air_rt_resolve_clo_lbl(cname):
    subnm = (
        al_sub(cname, 7, al_len(cname))
        if ((al_len(cname) >= 7) and al_equal(al_sub(cname, 0, 7), "__xa_b_"))
        else cname
    )
    bi = xa_builtin_info(subnm)
    if (not (bi is None)):
        return nth(2, bi)
    else:
        return cname

# Pushes vector elements onto an iterative scan stack for S-expression builtin-closure discovery.
def xa_air_rt_push_vec_elems(v, i, n, stk):
    if (i >= n):
        return stk
    else:
        return xa_air_rt_push_vec_elems(v, al_wrap((i + 1)), n, cons(al_at(v, i), stk))

# Fast-rejects the common AIR operand tag symbols so symbol-to-string is never called on them during scanning.
def xa_air_rt_air_tag_sym_p(x):
    return (
        al_eq(x, sym("var")) or
        (
            al_eq(x, sym("imm-i")) or
            (
                al_eq(x, sym("imm-sym")) or
                (
                    al_eq(x, sym("imm-f")) or
                    (al_eq(x, sym("imm-b")) or (al_eq(x, sym("type")) or al_eq(x, sym("blk"))))
                )
            )
        )
    )

# Walks a list spine and deferred work stack without allocating cons cells for list traversal or 2-element AIR
# operands, preserving exact left-to-right pair order and right-to-left vector element order with compact code.
def xa_air_rt_scan_list_bclos(xs, stk, tbl, seen, acc):
    if (xs is None):
        if (stk is None):
            return cons(seen, acc)
        else:
            return xa_air_rt_scan_list_bclos(head(stk), tail(stk), tbl, seen, acc)
    elif pairp(xs):
        hd = head(xs)
        tl = tail(xs)
        if pairp(hd):
            h1 = head(hd)
            h2 = tail(hd)
            if (pairp(h2) and (tail(h2) is None) and symbolp(h1) and al_truthy(xa_air_rt_air_tag_sym_p(h1))):
                v = head(h2)
                if stringp(v):
                    if al_truthy(xa_air_rt_new_bclo_p(v, tbl, seen)):
                        return xa_air_rt_scan_list_bclos(tl, stk, tbl, xa_sb_put(v, True, seen), cons(v, acc))
                    else:
                        return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc)
                elif (numberp(v) or (v is None) or f64p(v)):
                    return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc)
                else:
                    return xa_air_rt_scan_list_bclos(h2, (stk if (tl is None) else cons(tl, stk)), tbl, seen, acc)
            else:
                return xa_air_rt_scan_list_bclos(hd, (stk if (tl is None) else cons(tl, stk)), tbl, seen, acc)
        elif stringp(hd):
            if al_truthy(xa_air_rt_new_bclo_p(hd, tbl, seen)):
                return xa_air_rt_scan_list_bclos(tl, stk, tbl, xa_sb_put(hd, True, seen), cons(hd, acc))
            else:
                return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc)
        elif symbolp(hd):
            if al_truthy(xa_air_rt_air_tag_sym_p(hd)):
                return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc)
            else:
                s = symbol_to_string(hd)
                if al_truthy(xa_air_rt_new_bclo_p(s, tbl, seen)):
                    return xa_air_rt_scan_list_bclos(tl, stk, tbl, xa_sb_put(s, True, seen), cons(s, acc))
                else:
                    return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc)
        elif vecp(hd):
            return xa_air_rt_scan_list_bclos(xa_air_rt_push_vec_elems(hd, 0, al_len(hd), None), (stk if (tl is None) else cons(tl, stk)), tbl, seen, acc)
        else:
            return xa_air_rt_scan_list_bclos(tl, stk, tbl, seen, acc)
    elif (stringp(xs) or symbolp(xs) or vecp(xs)):
        return xa_air_rt_scan_list_bclos([xs], stk, tbl, seen, acc)
    else:
        return xa_air_rt_scan_list_bclos(None, stk, tbl, seen, acc)

# Iteratively walks AIR/compiler data structures to find all referenced rt_clo_* builtin closure labels.
def xa_air_rt_scan_sexp_bclos(stk, tbl, seen, acc):
    return xa_air_rt_scan_list_bclos(stk, None, tbl, seen, acc)

# Scans one block's instructions (including h.clo.new callees) for referenced builtin closure labels.
def xa_air_rt_collect_insts_bclos(insts, i, n, tbl, seen, acc):
    if (i >= n):
        return cons(seen, acc)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        if (al_num_eq(al_len(op), 9) and al_equal(op, "h.clo.new")):
            lbl = xa_air_rt_resolve_clo_lbl(xa_air_v_callee_name(args))
            res1 = (
                xa_air_rt_scan_list_bclos(args, None, tbl, xa_sb_put(lbl, True, seen), cons(lbl, acc))
                if (stringp(lbl) and al_truthy(xa_air_rt_new_bclo_p(lbl, tbl, seen)))
                else xa_air_rt_scan_list_bclos(args, None, tbl, seen, acc)
            )
            return xa_air_rt_collect_insts_bclos(insts, al_wrap((i + 1)), n, tbl, head(res1), tail(res1))
        else:
            res1 = xa_air_rt_scan_list_bclos(args, None, tbl, seen, acc)
            return xa_air_rt_collect_insts_bclos(insts, al_wrap((i + 1)), n, tbl, head(res1), tail(res1))

# Scans all basic blocks and terminators of a function for referenced builtin closure labels.
def xa_air_rt_collect_blks_bclos(blks, b, nb, tbl, seen, acc):
    if (b >= nb):
        return cons(seen, acc)
    else:
        blk = xa_air_v_blk_at(blks, b)
        insts = xa_air_blk_insts(blk)
        r0 = xa_air_rt_collect_insts_bclos(insts, 0, xa_air_v_ninsts(insts), tbl, seen, acc)
        tm = xa_air_blk_term(blk)
        r1 = (
            r0
            if (tm is None)
            else xa_air_rt_scan_sexp_bclos(xa_air_term_args(tm), tbl, head(r0), tail(r0))
        )
        return xa_air_rt_collect_blks_bclos(blks, al_wrap((b + 1)), nb, tbl, head(r1), tail(r1))

# Scans all functions in a lowered module for referenced builtin closure labels.
def xa_air_rt_collect_fns_bclos(fns, tbl, seen, acc):
    if (fns is None):
        return cons(seen, acc)
    else:
        blks = xa_air_fn_blocks(head(fns))
        r = xa_air_rt_collect_blks_bclos(blks, 0, xa_air_v_nblks(blks), tbl, seen, acc)
        return xa_air_rt_collect_fns_bclos(tail(fns), tbl, head(r), tail(r))

# Collects the deduplicated list of rt_clo_* builtin closures needed across lowered AIR and compiler data/quotes.
def xa_air_rt_collect_bclo_refs(lmod, cmod):
    tbl = xa_air_rt_bclo_table()
    r0 = (
        cons({}, None)
        if (lmod is None)
        else xa_air_rt_collect_fns_bclos(xa_air_mod_funcs(lmod), tbl, {}, None)
    )
    r1 = (
        r0
        if (lmod is None)
        else xa_air_rt_scan_sexp_bclos(xa_air_mod_data(lmod), tbl, head(r0), tail(r0))
    )
    r2 = (
        r1
        if (cmod is None)
        else xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod), tbl, head(r1), tail(r1))
    )
    r3 = (
        r2
        if (cmod is None)
        else xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod), tbl, head(r2), tail(r2))
    )
    return reverse(tail(r3))

# Maps an AIR trap kind string (type, bounds, div0, fuel, stack, etc.) to its runtime trap routine label.
def xa_air_rt_trap_label(kind):
    if al_equal(kind, "type"):
        return "rt_err_type"
    elif al_equal(kind, "pair"):
        return "rt_err_pair"
    elif al_equal(kind, "int"):
        return "rt_err_not_num"
    elif al_equal(kind, "i64"):
        return "rt_err_i64_val"
    elif al_equal(kind, "bounds"):
        return "rt_prim_oob"
    elif al_equal(kind, "div0"):
        return "rt_div_zero"
    elif al_equal(kind, "arity"):
        return "rt_err_arity"
    elif al_equal(kind, "overflow"):
        return "rt_err_i64raw_ovf"
    elif al_equal(kind, "cap"):
        return "rt_sb_cap_err"
    elif al_equal(kind, "stack"):
        return "rt_sb_stack_err"
    elif al_equal(kind, "fuel"):
        return "rt_sandbox_fuel_err"
    elif al_equal(kind, "oom"):
        return "rt_gc_oom"
    else:
        return "rt_err_type"

# Adds both the underlying builtin function and rt_clo_* label referenced by an h.clo.new callee.
def xa_air_rt_shake_add_clo_ref(cname, acc):
    subnm = (
        al_sub(cname, 7, al_len(cname))
        if ((al_len(cname) >= 7) and al_equal(al_sub(cname, 0, 7), "__xa_b_"))
        else cname
    )
    bi = xa_builtin_info(subnm)
    if (bi is None):
        return cons(cname, acc)
    else:
        return cons(nth(1, bi), cons(nth(2, bi), acc))

# Select the exact software fallback by opcode, floating-point lane type and lane count.
# Scalar operations use one lane; integer vectors and preconditioned 32-byte FMA need no helper.
def xa_air_fpx_soft_helper(op, lane, lanes):
    if al_equal(op, "l.f16.widen"):
        return "rt_f16_to_f32"
    elif al_equal(op, "l.f16.narrow"):
        return "rt_f32_to_f16"
    elif al_equal(op, "l.ffloor"):
        return "rt_soft_f64_floor"
    elif al_equal(op, "l.fceil"):
        return "rt_soft_f64_ceil"
    elif al_equal(op, "l.ftrunc"):
        return "rt_soft_f64_trunc"
    elif al_equal(op, "v.f16.widen"):
        return "rt_f16_widen_v"
    elif al_equal(op, "v.f16.narrow"):
        return "rt_f16_narrow_v"
    elif al_equal(op, "l.fma"):
        if al_equal(lane, "f32"):
            return "rt_fma_soft_f32"
        else:
            return "rt_fma_soft_f64"
    elif al_equal(op, "l.fmsub"):
        if al_equal(lane, "f32"):
            return "rt_fmsub_soft_f32"
        else:
            return "rt_fmsub_soft_f64"
    elif al_equal(op, "v.fma"):
        if al_equal(lane, "f32"):
            if al_equal(lanes, 4):
                return "rt_fma_soft_v4f32"
            elif al_equal(lanes, 8):
                return None
            else:
                return "rt_fma_soft_f32"
        elif al_equal(lane, "f64"):
            if al_equal(lanes, 2):
                return "rt_fma_soft_v2f64"
            elif al_equal(lanes, 4):
                return None
            else:
                return "rt_fma_soft_f64"
        else:
            return None
    else:
        return None

# Extracts extra subtype roots from inline `l.alloc`/`l.alloc.fill` header subtags so closed-world shaking
# never misses heap-allocated floats, raw structs, slices, maps, or typed vectors created without a runtime call.
# local
def xa_air_rt_shake_alloc_refs(args, acc):
    h = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
    if (pairp(h) and al_eq(xa_air_v_op_tag(h), sym("imm-i")) and numberp(xa_air_v_op_arg1(h))):
        sub = (xa_air_v_op_arg1(h) & 248)
        __xar_case_k = sub
        if al_equal(__xar_case_k, 216):
            return cons("rt_f64_box", acc)
        elif al_equal(__xar_case_k, 120):
            return cons("rt_f64_box", cons("rt_w1d_raws_at", acc))
        elif al_equal(__xar_case_k, 152):
            return cons("rt_w1d_raws_at", acc)
        elif al_equal(__xar_case_k, 56):
            return cons("rt_b_f64_vec_len", acc)
        elif al_equal(__xar_case_k, 88):
            return cons("rt_b_f32_vec_len", acc)
        elif al_equal(__xar_case_k, 136):
            return cons("rt_b_i64_vec_len", acc)
        elif al_equal(__xar_case_k, 184):
            return cons("rt_b_i32_vec_len", acc)
        elif al_equal(__xar_case_k, 248):
            return cons("rt_b_u8_vec_len", acc)
        elif al_equal(__xar_case_k, 200):
            return cons("rt_b_slice_ref", acc)
        elif al_equal(__xar_case_k, 168):
            return cons("rt_w1d_hnode_eq", acc)
        else:
            return acc
    else:
        return cons(
            "rt_f64_box",
            cons(
                "rt_w1d_raws_at",
                cons(
                    "rt_b_f64_vec_len",
                    cons(
                        "rt_b_f32_vec_len",
                        cons(
                            "rt_b_i64_vec_len",
                            cons(
                                "rt_b_i32_vec_len",
                                cons("rt_b_u8_vec_len", cons("rt_b_slice_ref", cons("rt_w1d_hnode_eq", acc)))
                            )
                        )
                    )
                )
            )
        )

# Extracts all direct and implicit runtime routine dependencies from one lowered AIR instruction for tree shaking.
def xa_air_rt_shake_fn_refs_inst(ins, acc):
    op0 = xa_air_inst_op(ins)
    op = (op0 if stringp(op0) else str(op0))
    args = xa_air_inst_args(ins)
    if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")):
        return cons(xa_air_v_callee_name(args), acc)
    elif al_equal(op, "l.sym.addr"):
        return cons((lambda a0: (a0 if stringp(a0) else str(a0)))(xa_air_v_op_arg1(nth(0, args))), acc)
    elif al_equal(op, "h.clo.new"):
        acc1 = (cons("rt_alloc_clo", cons("rt_rem_slot", acc)) if (xa_list_len(args) > 1) else acc)
        return xa_air_rt_shake_add_clo_ref(xa_air_v_callee_name(args), acc1)
    elif (al_equal(op, "h.const") or al_equal(op, "l.const")):
        if pairp(args):
            tg = xa_air_v_op_tag(head(args))
            v = xa_air_v_op_arg1(head(args))
            if al_eq(tg, sym("imm-sym")):
                s = (v if stringp(v) else str(v))
                if (al_equal(s, "t") or al_equal(s, "nil") or al_truthy(string_eq_at(s, 0, "rt_"))):
                    return cons(s, acc)
                else:
                    return cons("rt_intern_buf", cons(s, acc))
            elif al_eq(tg, sym("imm-f")):
                return cons("rt_f64_box", acc)
            elif (al_eq(tg, sym("imm-i")) and
                numberp(v) and
                (not f64p(v)) and
                (not al_truthy(xa_air_rt_fixnum_fits_p(v))) and
                (al_equal(op, "h.const") or
                    al_truthy((lambda ds: (pairp(ds) and al_equal(nth(1, head(ds)), "val")))(xa_air_inst_dsts(ins))))):
                return cons("rt_cstr_to_num", acc)
            elif al_eq(tg, sym("imm-data")):
                ds = (v if stringp(v) else str(v))
                if ((al_len(ds) >= 3) and al_equal(al_sub(ds, 0, 3), "bi_")):
                    return cons("rt_cstr_to_num", acc)
                elif ((al_len(ds) >= 4) and al_equal(al_sub(ds, 0, 4), "sym_")):
                    return cons("rt_intern_buf", acc)
                elif (((al_len(ds) >= 4) and al_equal(al_sub(ds, 0, 4), "f64_")) or
                    ((al_len(ds) >= 5) and al_equal(al_sub(ds, 0, 5), "xf64_"))):
                    return cons("rt_f64_box", acc)
                else:
                    return acc
            else:
                return acc
        else:
            return acc
    elif al_equal(op, "h.arena.enter"):
        return cons("rt_arena_enter", acc)
    elif al_equal(op, "h.arena.exit"):
        return cons("rt_arena_exit", cons("rt_arena_exit_mv", acc))
    elif al_equal(op, "h.catch.enter"):
        return cons("rt_catch_barrier", cons("rt_err_catch_depth", acc))
    elif (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")):
        return cons("rt_call_clo", acc)
    elif (al_equal(op, "l.alloc") or al_equal(op, "l.alloc.fill")):
        return xa_air_rt_shake_alloc_refs(args, cons("rt_alloc", cons("rt_alloc_slow", cons("rt_rem_slot", acc))))
    elif al_equal(op, "l.store.wb"):
        return cons("rt_rem_slot", acc)
    elif (al_equal(op, "l.sdiv") or
        al_equal(op, "l.udiv") or
        al_equal(op, "l.srem") or
        al_equal(op, "l.urem")):
        return cons("rt_div_zero", acc)
    elif (al_equal(op, "l.fma") or
        al_equal(op, "l.fmsub") or
        al_equal(op, "v.fma") or
        al_equal(op, "l.f16.widen") or
        al_equal(op, "l.f16.narrow") or
        al_equal(op, "v.f16.widen") or
        al_equal(op, "v.f16.narrow") or
        al_equal(op, "l.ffloor") or
        al_equal(op, "l.fceil") or
        al_equal(op, "l.ftrunc")):
        ty = nth(1, head(xa_air_inst_dsts(ins)))
        lane = (str(nth(1, ty)) if pairp(ty) else ty)
        lanes = (nth(2, ty) if pairp(ty) else 1)
        rt = xa_air_fpx_soft_helper(op, lane, lanes)
        if al_equal(op, "v.f16.widen"):
            return cons(rt, cons("rt_f16_to_f32", acc))
        elif al_equal(op, "v.f16.narrow"):
            return cons(rt, cons("rt_f32_to_f16", acc))
        elif al_truthy(rt):
            return cons(rt, acc)
        else:
            return acc
    else:
        return acc

# Extracts direct and implicit runtime routine dependencies from a block terminator (tailcalls, catch-ret, traps).
def xa_air_rt_shake_fn_refs_term(tm, acc):
    if (tm is None):
        return acc
    else:
        op0 = xa_air_term_op(tm)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_term_args(tm)
        if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt")):
            a1 = cons(xa_air_v_callee_name(args), acc)
            if (xa_air_v_get_attr(xa_air_term_attrs(tm), "ret-guard") is None):
                return a1
            else:
                return cons("rt_tail_guard", cons("rt_err_i64_val", a1))
        elif al_equal(op, "tailcall.clo"):
            a1 = cons("rt_call_clo", acc)
            if (xa_air_v_get_attr(xa_air_term_attrs(tm), "ret-guard") is None):
                return a1
            else:
                return cons("rt_tail_guard", cons("rt_err_i64_val", a1))
        elif al_equal(op, "h.catch-ret"):
            return cons("rt_arena_unwind_to", cons("rt_unwind_return", acc))
        elif al_equal(op, "trap"):
            if pairp(args):
                k0 = xa_air_v_op_arg1(head(args))
                kind = (k0 if stringp(k0) else str(k0))
                return cons(("rt_b_error" if al_equal(kind, "user") else xa_air_rt_trap_label(kind)), acc)
            else:
                return acc
        elif al_equal(op, "unreachable"):
            return cons("rt_err_type", acc)
        else:
            return acc

# Collects runtime routine references across all instructions in a basic block.
def xa_air_rt_shake_scan_insts(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_rt_shake_scan_insts(insts, al_wrap((i + 1)), n, xa_air_rt_shake_fn_refs_inst(xa_air_v_inst_at(insts, i), acc))

# Collects runtime routine references across all blocks and terminators of an AIR function.
def xa_air_rt_shake_scan_blks(blks, i, n, acc):
    if (i >= n):
        return acc
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        __th_1 = acc
        __th_2 = xa_air_rt_shake_scan_insts(insts, 0, xa_air_v_ninsts(insts), __th_1)
        __th_3 = xa_air_rt_shake_fn_refs_term(xa_air_blk_term(blk), __th_2)
        return xa_air_rt_shake_scan_blks(blks, al_wrap((i + 1)), n, __th_3)

# Scans every function in a user AIR module to seed the runtime tree-shaker root set.
def xa_air_rt_shake_scan_mod_fns(fns, acc):
    if (fns is None):
        return acc
    else:
        blks = xa_air_fn_blocks(head(fns))
        return xa_air_rt_shake_scan_mod_fns(tail(fns), xa_air_rt_shake_scan_blks(blks, 0, xa_air_v_nblks(blks), acc))

# True when integer `n` fits in a 61-bit tagged fixnum without needing a `xbig_*` / `rt_cstr_to_num` slot.
# local
def xa_air_rt_fixnum_fits_p(n):
    return (
        numberp(n) and
        (
            al_bool((not f64p(n))) and
            (al_bool((n >= -1152921504606846976)) and al_bool((n <= 1152921504606846975)))
        )
    )

# True when float literal string `s` lowers to static IEEE-754 bits (hex or special inf/nan) rather than `rt_b_f64`.
# local
def xa_air_rt_f64_static_str_p(s):
    return al_or(
        xa_air_hex_imm_p(s),
        lambda: (
            lambda low:
                (
                    al_equal(low, "inf") or
                    (al_equal(low, "+inf") or (al_equal(low, "-inf") or al_equal(low, "nan")))
                )
        )(string_downcase(s))
    )

# Push elements of vector `v` onto quote-root worklist `stk` at init-frame slot `slot`.
# local
def xa_air_rt_qval_push_vec(v, i, slot, stk):
    if (i < 0):
        return stk
    else:
        return xa_air_rt_qval_push_vec(v, al_wrap((i - 1)), slot, cons(cons(slot, al_vec_ref(v, i)), stk))

# Push every element of proper list `xs` onto quote-root worklist `stk` at `slot`.
# local
def xa_air_rt_qval_push_elems(xs, slot, stk):
    if (xs is None):
        return stk
    else:
        return xa_air_rt_qval_push_elems(tail(xs), slot, cons(cons(slot, head(xs)), stk))

# Push every car and non-nil tail of proper or improper list `xs` onto quote-root worklist `stk` at `slot`,
# preserving dotted `__xa_vec_lit` / `__xa_map_lit` tails as single values (matching `xa-be-a64-q-list-split`).
# local
def xa_air_rt_qval_push_list(xs, slot, stk):
    if (xs is None):
        return stk
    elif (pairp(xs) and
        symbolp(head(xs)) and
        al_truthy((lambda hd: (al_equal(hd, "__xa_vec_lit") or al_equal(hd, "__xa_map_lit")))(str(head(xs))))):
        return cons(cons(slot, xs), stk)
    elif pairp(xs):
        return xa_air_rt_qval_push_list(tail(xs), slot, cons(cons(slot, head(xs)), stk))
    else:
        return cons(cons(slot, xs), stk)

# Push every key and value of compile-time map `m` onto quote-root worklist `stk` at `slot`.
# local
def xa_air_rt_qval_push_map(ks, m, slot, stk):
    if (ks is None):
        return stk
    else:
        k = head(ks)
        return xa_air_rt_qval_push_map(tail(ks), m, slot, cons(cons(slot, k), cons(cons(slot, m.get(k)), stk)))

# Walk quote-root worklist `stk` of `(slot . datum)` pairs, accumulating a 5-bit requirement bitmask:
# 1=f64 (`rt_b_f64`), 2=bigint (`rt_cstr_to_num`), 4=map (`rt_b_map_from_pairs`),
# 8=wide-vec (`rt_w2p_alloc_vec_nil`), 16=cons (`rt_b_cons`).
# local
def xa_air_rt_scan_qval_loop(stk, flags):
    if (stk is None):
        return flags
    else:
        it = head(stk)
        rem = tail(stk)
        slot = head(it)
        x = tail(it)
        if (x is None):
            return xa_air_rt_scan_qval_loop(rem, flags)
        elif f64p(x):
            return xa_air_rt_scan_qval_loop(rem, (flags | 1))
        elif numberp(x):
            return xa_air_rt_scan_qval_loop(rem, (flags if al_truthy(xa_air_rt_fixnum_fits_p(x)) else (flags | 2)))
        elif stringp(x):
            return xa_air_rt_scan_qval_loop(rem, flags)
        elif symbolp(x):
            return xa_air_rt_scan_qval_loop(rem, (flags if al_equal(string_downcase(str(x)), "t") else (flags | 128)))
        elif mapp(x):
            return xa_air_rt_scan_qval_loop(xa_air_rt_qval_push_map(map_keys(x), x, slot, rem), (flags | 4))
        elif vecp(x):
            n = al_len(x)
            staged = (True if al_num_eq(n, 0) else xa_init_qvec_staged_p(slot, n))
            slot1 = (slot if al_num_eq(n, 0) else (al_wrap((slot + n)) if al_truthy(staged) else al_wrap((slot + 1))))
            f1 = (flags | (64 if al_truthy(staged) else 72))
            return xa_air_rt_scan_qval_loop(xa_air_rt_qval_push_vec(x, al_wrap((n - 1)), slot1, rem), f1)
        elif pairp(x):
            hd = head(x)
            if (symbolp(hd) and al_equal(str(hd), "__xa_map_lit")):
                return xa_air_rt_scan_qval_loop(cons(cons(slot, tail(x)), rem), (flags | 4))
            elif (symbolp(hd) and al_equal(str(hd), "__xa_vec_lit")):
                elems = tail(x)
                if (not al_truthy(xa_air_proper_list_p(elems))):
                    raise RuntimeError("Malformed vector literal: improper argument list")
                else:
                    n = xa_list_len(elems)
                    staged = (True if al_num_eq(n, 0) else xa_init_qvec_staged_p(slot, n))
                    slot1 = (slot if al_num_eq(n, 0) else (al_wrap((slot + n)) if al_truthy(staged) else al_wrap((slot + 1))))
                    f1 = (flags | (64 if al_truthy(staged) else 72))
                    return xa_air_rt_scan_qval_loop(xa_air_rt_qval_push_elems(elems, slot1, rem), f1)
            else:
                s1 = al_wrap((slot + 1))
                return xa_air_rt_scan_qval_loop(xa_air_rt_qval_push_list(tail(x), s1, cons(cons(s1, head(x)), rem)), (flags | 16))
        else:
            return xa_air_rt_scan_qval_loop(rem, flags)

# Convert a quote-requirement bitmask `flags` into exact runtime initializer roots onto `acc`.
# Bit 1 records any float in quotes/data (`rt_f64_box` on both x86-64 and AArch64, or `rt_b_f64` when `f64-p` is
# explicitly requested); bit 32 records a static IEEE-754 float datum (`inf`/`nan`/hex); bit 64 records any vector literal.
def xa_air_rt_qflags_to_roots(flags, f64_p, acc):
    a00 = (cons("rt_f64_box", acc) if (not al_num_eq((flags & 32), 0)) else acc)
    a0 = (
        cons(("rt_b_f64" if al_truthy(f64_p) else "rt_f64_box"), a00)
        if (not al_num_eq((flags & 1), 0))
        else a00
    )
    a1 = (cons("rt_cstr_to_num", a0) if (not al_num_eq((flags & 2), 0)) else a0)
    a2 = (cons("rt_b_map_from_pairs", a1) if (not al_num_eq((flags & 4), 0)) else a1)
    a3 = (cons("rt_w2p_alloc_vec_nil", a2) if (not al_num_eq((flags & 8), 0)) else a2)
    a4 = (cons("rt_b_vec", a3) if (not al_num_eq((flags & 64), 0)) else a3)
    a5 = (cons("rt_intern_buf", a4) if (not al_num_eq((flags & 128), 0)) else a4)
    if (not al_num_eq((flags & 16), 0)):
        return cons("rt_b_cons", a5)
    else:
        return a5

# Accumulate quote-requirement bitmask across `(qid . datum)` entries `quos`.
# local
def xa_air_rt_scan_quos_flags(quos, flags):
    if (quos is None):
        return flags
    else:
        return xa_air_rt_scan_quos_flags(tail(quos), xa_air_rt_scan_qval_loop([cons(0, tail(head(quos)))], flags))

# Scan `(qid . datum)` quote entries `quos` and prepend only the runtime initializer helpers they actually need.
def xa_air_rt_scan_quos_roots(quos, f64_p, acc):
    if (quos is None):
        return acc
    else:
        return xa_air_rt_qflags_to_roots(xa_air_rt_scan_quos_flags(quos, 0), f64_p, acc)

# Accumulate quote-requirement bitmask across AIR module `(data name kind payload)` entries `ds`.
# local
def xa_air_rt_scan_mod_data_flags(ds, flags):
    if (ds is None):
        return flags
    else:
        d = head(ds)
        kd = nth(1, d)
        pl = nth(2, d)
        if al_equal(kd, "bigint"):
            return xa_air_rt_scan_mod_data_flags(tail(ds), (flags | 2))
        elif al_equal(kd, "symbol"):
            return xa_air_rt_scan_mod_data_flags(tail(ds), (flags if al_equal(string_downcase(str(pl)), "t") else (flags | 128)))
        elif al_equal(kd, "f64"):
            s = (f64_to_str(pl) if f64p(pl) else str(pl))
            return xa_air_rt_scan_mod_data_flags(tail(ds), ((flags | 32) if al_truthy(xa_air_rt_f64_static_str_p(s)) else (flags | 1)))
        elif al_equal(kd, "map"):
            return xa_air_rt_scan_mod_data_flags(tail(ds), xa_air_rt_scan_qval_loop([cons(0, pl)], (flags | 4)))
        elif al_equal(kd, "pair"):
            return xa_air_rt_scan_mod_data_flags(tail(ds), xa_air_rt_scan_qval_loop([cons(0, pl)], (flags | 16)))
        elif al_equal(kd, "vec"):
            return xa_air_rt_scan_mod_data_flags(tail(ds), xa_air_rt_scan_qval_loop([cons(0, pl)], (flags | 64)))
        else:
            return xa_air_rt_scan_mod_data_flags(tail(ds), flags)

# Scan AIR module data `ds` and prepend only the runtime initializer helpers required by bigint/f64/quote entries.
def xa_air_rt_scan_mod_data_roots(ds, f64_p, acc):
    if (ds is None):
        return acc
    else:
        return xa_air_rt_qflags_to_roots(xa_air_rt_scan_mod_data_flags(ds, 0), f64_p, acc)

# True when any operand in `ops` is a non-static `imm-f` literal that x86-64 codegen lowers via `rt_b_f64`.
# local
def xa_air_rt_ops_has_immf_p(ops):
    if (ops is None):
        return None
    elif al_truthy((
        lambda op:
            (
                al_eq(xa_air_v_op_tag(op), sym("imm-f")) and
                al_bool((not al_truthy(xa_air_rt_f64_static_str_p(str(xa_air_v_op_arg1(op))))))
            )
    )(head(ops))):
        return True
    else:
        return xa_air_rt_ops_has_immf_p(tail(ops))

# True when any instruction in block `insts[i..n)` holds a non-static `imm-f` operand.
# local
def xa_air_rt_insts_has_immf_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_air_rt_ops_has_immf_p(xa_air_inst_args(xa_air_v_inst_at(insts, i)))):
        return True
    else:
        return xa_air_rt_insts_has_immf_p(insts, al_wrap((i + 1)), n)

# True when any block in `blks[i..n)` holds a non-static `imm-f` operand.
# local
def xa_air_rt_blks_has_immf_p(blks, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda blk:
            (
                lambda insts:
                    (
                        lambda tm:
                            al_or(
                                xa_air_rt_insts_has_immf_p(insts, 0, xa_air_v_ninsts(insts)),
                                lambda: (xa_air_rt_ops_has_immf_p(xa_air_term_args(tm)) if (not (tm is None)) else None)
                            )
                    )(xa_air_blk_term(blk))
            )(xa_air_blk_insts(blk))
    )(xa_air_v_blk_at(blks, i))):
        return True
    else:
        return xa_air_rt_blks_has_immf_p(blks, al_wrap((i + 1)), n)

# True when any AIR function in `fns` references a non-static inline `imm-f` operand (needing `rt_b_f64` on x86-64).
def xa_air_rt_scan_fns_immf_p(fns):
    if (fns is None):
        return None
    elif al_truthy((
        lambda blks:
            xa_air_rt_blks_has_immf_p(blks, 0, xa_air_v_nblks(blks))
    )(xa_air_fn_blocks(head(fns)))):
        return True
    else:
        return xa_air_rt_scan_fns_immf_p(tail(fns))

# Maps each (entry ...) alias label back to its canonical defining routine name.
def xa_air_rt_shake_collect_entry_names(names, canon, alias_m):
    if (names is None):
        return alias_m
    else:
        return xa_air_rt_shake_collect_entry_names(tail(names), canon, xa_sb_put(str(head(names)), canon, alias_m))

# Extracts (entry ...) aliases from a routine's attribute list into the canonical-name alias map.
def xa_air_rt_shake_reg_attr_aliases(attrs, canon, alias_m):
    if (attrs is None):
        return alias_m
    else:
        it = head(attrs)
        if (pairp(it) and al_equal(str(head(it)), "entry")):
            return xa_air_rt_shake_reg_attr_aliases(tail(attrs), canon, xa_air_rt_shake_collect_entry_names(tail(it), canon, alias_m))
        else:
            return xa_air_rt_shake_reg_attr_aliases(tail(attrs), canon, alias_m)

# Builds function-lookup, alias-to-canonical, and always-kept rt_err_* maps for lowered runtime tree shaking.
def xa_air_rt_shake_build_rt_maps(fns, fn_m, alias_m, always_acc):
    if (fns is None):
        return [fn_m, alias_m, always_acc]
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        fn_m1 = xa_sb_put(nm, fn, fn_m)
        alias_m1 = xa_air_rt_shake_reg_attr_aliases(xa_air_fn_attrs(fn), nm, xa_sb_put(nm, nm, alias_m))
        alw1 = (
            cons(nm, always_acc)
            if ((al_len(nm) >= 7) and al_equal(al_sub(nm, 0, 7), "rt_err_"))
            else always_acc
        )
        return xa_air_rt_shake_build_rt_maps(tail(fns), fn_m1, alias_m1, alw1)

# Computes transitive reachability over lowered AIR runtime functions from the root worklist.
def xa_air_rt_shake_worklist(wl, visited, alias_m, fn_m):
    if (wl is None):
        return visited
    else:
        sym_2 = head(wl)
        rest = tail(wl)
        ch = (xa_sb_get(sym_2, alias_m) if stringp(sym_2) else None)
        if (ch is None):
            return xa_air_rt_shake_worklist(rest, visited, alias_m, fn_m)
        else:
            cname = tail(ch)
            if (not (xa_sb_get(cname, visited) is None)):
                return xa_air_rt_shake_worklist(rest, visited, alias_m, fn_m)
            else:
                visited1 = xa_sb_put(cname, True, visited)
                fh = xa_sb_get(cname, fn_m)
                blks = (None if (fh is None) else xa_air_fn_blocks(tail(fh)))
                refs = (None if (blks is None) else xa_air_rt_shake_scan_blks(blks, 0, xa_air_v_nblks(blks), None))
                return xa_air_rt_shake_worklist(xa_rev_prepend(refs, rest), visited1, alias_m, fn_m)

# Filters a runtime function list down to routines reached by the tree-shaker.
def xa_air_rt_shake_filter_fns(fns, visited, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        return xa_air_rt_shake_filter_fns(tail(fns), visited, (acc if (xa_sb_get(xa_air_fn_name(fn), visited) is None) else cons(fn, acc)))

# Tree-shakes an already-lowered AIR runtime module against user-module references, core GC/error roots, and extra roots.
def xa_air_rt_shake_mod(user_mod, rt_mod, extra_roots):
    rt_fns = xa_air_mod_funcs(rt_mod)
    maps = xa_air_rt_shake_build_rt_maps(rt_fns, {}, {}, None)
    fn_m = nth(0, maps)
    alias_m = nth(1, maps)
    err_roots = nth(2, maps)
    core_roots = xa_air_rt_shake_core_roots()
    u_refs = (None if (user_mod is None) else xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(user_mod), None))
    wl0 = xa_rev_prepend(err_roots, xa_rev_prepend(core_roots, xa_rev_prepend(extra_roots, u_refs)))
    visited = xa_air_rt_shake_worklist(wl0, {}, alias_m, fn_m)
    kept_fns = xa_air_rt_shake_filter_fns(rt_fns, visited, None)
    return xa_air_mk_mod(xa_air_mod_name(rt_mod), xa_air_mod_data(rt_mod), kept_fns, xa_air_mod_attrs(rt_mod))

# Pushes a list of raw Alien-S v2 AST subforms onto the pre-lowering reachability scan stack.
def xa_air_rt_raw_push_list(xs, stk):
    if (xs is None):
        return stk
    else:
        return xa_air_rt_raw_push_list(tail(xs), cons(head(xs), stk))

# Enqueues only initializer expressions from let/let* bindings during raw AST dependency scanning.
def xa_air_rt_raw_push_let_inits(bs, stk):
    if (bs is None):
        return stk
    else:
        b = head(bs)
        if (pairp(b) and (xa_list_len(b) >= 3)):
            return xa_air_rt_raw_push_let_inits(tail(bs), cons(nth(2, b), stk))
        else:
            return xa_air_rt_raw_push_let_inits(tail(bs), stk)

# Include calls introduced after Alien-S lowering in the raw runtime and template reachability graphs.
# local
def xa_air_rt_raw_fpx_refs(hd, target, acc):
    refs = (["rt_fma_soft_f64"] if al_equal(hd, "fma") else (["rt_fma_soft_f32"] if al_equal(hd, "f32-fma") else (["rt_fmsub_soft_f64"] if al_equal(hd, "fmsub") else (["rt_fmsub_soft_f32"] if al_equal(hd, "f32-fmsub") else (["rt_f16_to_f32"] if al_equal(hd, "f16-widen") else (["rt_f32_to_f16"] if al_equal(hd, "f16-narrow") else (["rt_soft_f64_floor"] if al_equal(hd, "ffloor") else (["rt_soft_f64_ceil"] if al_equal(hd, "fceil") else (["rt_soft_f64_trunc"] if al_equal(hd, "ftrunc") else (["rt_fma_soft_v2f64", "rt_fma_soft_v4f32"] if al_equal(hd, "vfma") else None))))))))))
    chain = (xa_air_rt_target_chain(target) if al_truthy(refs) else None)
    if (al_truthy(xa_air_rt_in_list_p("x86-64", chain)) or
        al_truthy(xa_air_rt_in_list_p("wasm32", chain))):
        return xa_rev_prepend(refs, acc)
    else:
        return acc

# Scans an unlowered Alien-S v2 routine body for callee, data, closure, div-zero, and trap dependencies.
def xa_air_rt_raw_scan_body(stk, target, bclo_tbl, acc):
    if (stk is None):
        return acc
    else:
        form = head(stk)
        rem = tail(stk)
        if stringp(form):
            if ((al_len(form) >= 7) and al_equal(al_sub(form, 0, 7), "rt_clo_")):
                h = xa_sb_get(form, bclo_tbl)
                return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, (cons(form, acc) if (h is None) else cons(head(tail(h)), cons(form, acc))))
            else:
                return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, acc)
        elif f64p(form):
            return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, acc)
        elif (not pairp(form)):
            return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, acc)
        elif (not al_truthy(xa_air_proper_list_p(form))):
            return xa_air_rt_raw_scan_body(cons(head(form), cons(tail(form), rem)), target, bclo_tbl, acc)
        else:
            hd = xa_air_rt_kw_str(head(form))
            acc_2 = xa_air_rt_raw_fpx_refs(hd, target, acc)
            if al_equal(hd, "impl"):
                branch = xa_air_rt_pick_impl(tail(form), target)
                return xa_air_rt_raw_scan_body((rem if (branch is None) else xa_air_rt_raw_push_list(branch, rem)), target, bclo_tbl, acc_2)
            elif (al_equal(hd, "let") or al_equal(hd, "let*")):
                stk1 = xa_air_rt_raw_push_list(tail(tail(form)), rem)
                stk2 = xa_air_rt_raw_push_let_inits(nth(1, form), stk1)
                return xa_air_rt_raw_scan_body(stk2, target, bclo_tbl, acc_2)
            elif al_equal(hd, "let-mv"):
                stk1 = xa_air_rt_raw_push_list(tail(tail(tail(form))), rem)
                stk2 = cons(nth(2, form), stk1)
                return xa_air_rt_raw_scan_body(stk2, target, bclo_tbl, acc_2)
            elif (al_equal(hd, "call") or
                al_equal(hd, "call-void") or
                al_equal(hd, "call-rt") or
                al_equal(hd, "tailcall")):
                nm = xa_air_rt_lbl_str(nth(1, form))
                stk1 = xa_air_rt_raw_push_list(tail(tail(form)), rem)
                return xa_air_rt_raw_scan_body(stk1, target, bclo_tbl, (cons(nm, acc_2) if stringp(nm) else acc_2))
            elif (al_equal(hd, "call-ext") or
                al_equal(hd, "call-ext-raw") or
                al_equal(hd, "call-ext-void") or
                al_equal(hd, "call-ext-raw-void")):
                return xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(tail(tail(tail(form))), rem), target, bclo_tbl, acc_2)
            elif (al_equal(hd, "call-ext-ty") or al_equal(hd, "call-ext-raw-ty")):
                return xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(tail(tail(tail(tail(form)))), rem), target, bclo_tbl, acc_2)
            elif (al_equal(hd, "sys") or al_equal(hd, "sys-void")):
                stk1 = xa_air_rt_raw_push_list(tail(tail(form)), rem)
                if al_truthy(xa_air_rt_target_pal_sys_p(target)):
                    return xa_air_rt_raw_scan_body(stk1, target, bclo_tbl, cons(xa_air_rt_sys_pal_name(xa_air_rt_lbl_str(nth(1, form))), acc_2))
                else:
                    return xa_air_rt_raw_scan_body(stk1, target, bclo_tbl, acc_2)
            elif (al_equal(hd, "sym-addr") or al_equal(hd, "data") or al_equal(hd, "sym")):
                nm = xa_air_rt_lbl_str(nth(1, form))
                return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, (cons(nm, acc_2) if stringp(nm) else acc_2))
            elif (al_equal(hd, "call-clo") or al_equal(hd, "tailcall-clo")):
                return xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(tail(form), rem), target, bclo_tbl, cons("rt_call_clo", acc_2))
            elif (al_equal(hd, "sdiv") or al_equal(hd, "udiv") or al_equal(hd, "srem") or al_equal(hd, "urem")):
                return xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(tail(form), rem), target, bclo_tbl, cons("rt_div_zero", acc_2))
            elif (al_equal(hd, "xa-s-byte-at") or
                al_equal(hd, "xa-s-load-u64") or
                al_equal(hd, "xa-s-byte-put") or
                al_equal(hd, "xa-s-mmio-load") or
                al_equal(hd, "xa-s-mmio-put") or
                al_equal(hd, "xa-s-atomic-load") or
                al_equal(hd, "xa-s-atomic-store") or
                al_equal(hd, "xa-s-atomic-cas") or
                al_equal(hd, "xa-s-atomic-xadd")):
                return xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(tail(tail(form)), rem), target, bclo_tbl, cons("rt_prim_oob", acc_2))
            elif (al_equal(hd, "xa-s-load-w") or al_equal(hd, "xa-s-put-w")):
                mode = xa_air_rt_kw_str(nth(3, form))
                w = nth(1, form)
                args_rem = tail(tail(tail(tail(form))))
                return xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(args_rem, rem), target, bclo_tbl, (
                    acc_2
                    if (al_equal(mode, "none") and (al_equal(hd, "xa-s-load-w") or al_num_eq(w, 8)))
                    else cons("rt_prim_oob", acc_2)
                ))
            elif (al_equal(hd, "xa-s-call-leaf") or al_equal(hd, "xa-s-call-leaf-sync")):
                nm = xa_air_rt_lbl_str(nth(1, form))
                return xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(tail(tail(form)), rem), target, bclo_tbl, (cons(nm, acc_2) if stringp(nm) else acc_2))
            elif al_equal(hd, "f"):
                return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, acc_2)
            elif al_equal(hd, "trap"):
                kind = xa_air_rt_kw_str(nth(1, form))
                return xa_air_rt_raw_scan_body(rem, target, bclo_tbl, cons(("rt_b_error" if al_equal(kind, "user") else xa_air_rt_trap_label(kind)), acc_2))
            else:
                return xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(tail(form), rem), target, bclo_tbl, acc_2)

# Indexes raw merged runtime routines into body, alias, signature, error-root, and label maps in one pass.
def xa_air_rt_raw_build_maps_and_lbls(forms, body_m, alias_m, sigs, err_acc, lbl_m):
    if (forms is None):
        return [body_m, alias_m, sigs, err_acc, lbl_m]
    else:
        f = head(forms)
        if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine")):
            hdr = xa_air_rt_parse_routine_hdr(f)
            nm = nth(0, hdr)
            params = nth(1, hdr)
            rets = nth(2, hdr)
            attrs = nth(3, hdr)
            body = nth(4, hdr)
            arity = (-1 if al_truthy(xa_air_rt_variadic_rt_p(nm)) else xa_list_len(params))
            body_m1 = xa_sb_put(nm, body, body_m)
            alias_m1 = xa_air_rt_shake_reg_attr_aliases(attrs, nm, xa_sb_put(nm, nm, alias_m))
            sigs1 = xa_sb_put(nm, rets, sigs)
            err1 = (
                cons(nm, err_acc)
                if ((al_len(nm) >= 7) and al_equal(al_sub(nm, 0, 7), "rt_err_"))
                else err_acc
            )
            lbl_m1 = xa_air_rt_reg_entry_aliases(attrs, arity, xa_sb_put(nm, [nm, None, arity], lbl_m))
            return xa_air_rt_raw_build_maps_and_lbls(tail(forms), body_m1, alias_m1, sigs1, err1, lbl_m1)
        else:
            return xa_air_rt_raw_build_maps_and_lbls(tail(forms), body_m, alias_m, sigs, err_acc, lbl_m)

# Convenience wrapper returning the body, alias, signature, and error-root maps for raw pre-lowering shaking.
def xa_air_rt_raw_build_maps(forms, body_m, alias_m, sigs, err_acc):
    r = xa_air_rt_raw_build_maps_and_lbls(forms, body_m, alias_m, sigs, err_acc, {})
    return [nth(0, r), nth(1, r), nth(2, r), nth(3, r)]

# Computes transitive reachability directly on raw Alien-S v2 routine bodies before lowering.
def xa_air_rt_raw_worklist(wl, visited, alias_m, body_m, target, bclo_tbl):
    if (wl is None):
        return visited
    else:
        sym_2 = head(wl)
        rest = tail(wl)
        ch = (xa_sb_get(sym_2, alias_m) if stringp(sym_2) else None)
        if (ch is None):
            return xa_air_rt_raw_worklist(rest, visited, alias_m, body_m, target, bclo_tbl)
        else:
            cname = tail(ch)
            if (not (xa_sb_get(cname, visited) is None)):
                return xa_air_rt_raw_worklist(rest, visited, alias_m, body_m, target, bclo_tbl)
            else:
                visited1 = xa_sb_put(cname, True, visited)
                bh = xa_sb_get(cname, body_m)
                refs = (None if (bh is None) else xa_air_rt_raw_scan_body(tail(bh), target, bclo_tbl, None))
                return xa_air_rt_raw_worklist(xa_rev_prepend(refs, rest), visited1, alias_m, body_m, target, bclo_tbl)

# Keeps all static data forms and only the reachable raw routine forms selected by pre-lowering tree shaking.
def xa_air_rt_raw_filter_forms(forms, visited, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine")):
            nm = xa_air_rt_routine_name(f)
            return xa_air_rt_raw_filter_forms(tail(forms), visited, (acc if (xa_sb_get(nm, visited) is None) else cons(f, acc)))
        else:
            return xa_air_rt_raw_filter_forms(tail(forms), visited, cons(f, acc))

# Reports whether target lowers runtime impl arms through the static zero-libc chain (legacy static ELF builds).
def xa_air_rt_static_target_p(target):
    return al_bool((not (xa_air_rt_in_list_p("static", xa_air_rt_target_chain(target)) is None)))

# Maps every label declared by a PAL data form list to t.
def xa_air_rt_pal_data_label_set(ds, m):
    if (ds is None):
        return m
    else:
        return xa_air_rt_pal_data_label_set(tail(ds), xa_sb_put(nth(1, head(ds)), True, m))

# Returns true when a PAL data label is an FFI diagnostic string (`rt_d_ffi_*`) or FFI table (`rt_d_pow10_16`).
def xa_air_rt_pal_ffi_str_p(nm):
    return (
        (al_bool((al_len(nm) >= 9)) and al_equal(al_sub(nm, 0, 9), "rt_d_ffi_")) or
        al_equal(nm, "rt_d_pow10_16")
    )

# Maps PAL data labels that static x86-64 ELFs drop unconditionally (excluding `rt_d_ffi_*`, gated by `rt_ffi_trap_msg`).
def xa_air_rt_pal_nonffi_label_set(ds, m):
    if (ds is None):
        return m
    else:
        nm = nth(1, head(ds))
        return xa_air_rt_pal_nonffi_label_set(tail(ds), (m if al_truthy(xa_air_rt_pal_ffi_str_p(nm)) else xa_sb_put(nm, True, m)))

# Drops PAL-only data forms (--lib lifecycle, thread state, Darwin futex table, and unused FFI strings) on static
# targets; retains `rt_d_ffi_*` error strings when `keep-ffi` is non-nil (static binary uses `ffi-*`/`sys-fd-*-ptr`).
def xa_air_rt_drop_pal_data(forms, pal_m, keep_ffi, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        return xa_air_rt_drop_pal_data(tail(forms), pal_m, keep_ffi, (
            acc
            if (pairp(f) and
                al_equal(xa_air_rt_kw_str(head(f)), "data") and
                pairp(tail(f)) and
                stringp(nth(1, f)) and
                al_truthy(xa_sb_has_p(nth(1, f), pal_m)) and
                (not (al_truthy(keep_ffi) and al_truthy(xa_air_rt_pal_ffi_str_p(nth(1, f))))))
            else cons(f, acc)
        ))

# Returns the minimal GC, allocation, symbol and core trap routines every shaken raw runtime keeps.
# Non-core helpers (`rt_b_error`, `rt_arena_*`, `rt_b_string_to_symbol`, `rt_alloc_clo`, `rt_div_zero`,
# `rt_err_arity_clo`, and dead 1-gen GC helpers) stay reachable only when actually referenced.
def xa_air_rt_shake_core_roots():
    return [
        "rt_alloc",
        "rt_alloc_slow",
        "rt_rem_slot",
        "rt_gc_run",
        "rt_gc_grow_for",
        "rt_intern_buf",
        "rt_str_alloc",
        "rt_sb_stack_err",
        "rt_prim_oob",
        "rt_fatal_str",
        "rt_restore_heap_regs",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth"
    ]

# Minimal core roots for compact shaken builds: GC, allocation, and symbol interning stay live only when reached.
def xa_air_rt_compact_core_roots():
    return [
        "rt_restore_heap_regs",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_type",
        "rt_sb_stack_err",
        "rt_prim_oob"
    ]

# Compact core roots for non-JIT `--lib` objects: minimal core trap set.
def xa_air_rt_compact_lib_core_roots():
    return xa_air_rt_compact_core_roots()

# Transitive runtime dependencies of hand-assembled native trampolines for exact reachability worklists.
def xa_air_rt_tramp_deps(key, rest):
    if al_equal(key, "rt_gc_entry"):
        return cons("rt_gc_run", rest)
    elif al_equal(key, "rt_b_xa_try"):
        return cons(
            "rt_intern_buf",
            cons(
                "rt_b_vec",
                cons(
                    "rt_arena_unwind_to",
                    cons("rt_err_catch_depth", cons("rt_fatal_str", cons("rt_call_clo", rest)))
                )
            )
        )
    elif (al_equal(key, "rt_unwind_return") or al_equal(key, "rt_bad_ret")):
        return cons("rt_err_catch_depth", cons("rt_arena_unwind_to", cons("rt_fatal_str", rest)))
    elif al_equal(key, "rt_catch_barrier"):
        return cons("rt_err_catch_depth", cons("rt_arena_unwind_to", cons("rt_fatal_str", rest)))
    elif (al_equal(key, "rt_tail_guard") or al_equal(key, "rt_tail_guard_chk")):
        return cons("rt_err_i64_val", cons("rt_err_type", rest))
    elif al_equal(key, "rt_call_clo"):
        return cons("rt_err_notfn", cons("rt_err_arity_clo", cons("rt_err_arity", rest)))
    elif al_equal(key, "rt_call_clo_vec"):
        return cons(
            "rt_err_notfn",
            cons(
                "rt_err_type",
                cons("rt_err_not_vec", cons("rt_err_arity_clo", cons("rt_prim_oob", cons("rt_sb_stack_err", rest))))
            )
        )
    elif al_equal(key, "rt_jit_invoke_tramp"):
        return cons("rt_err_arity", rest)
    else:
        return rest

# A stock static ELF without a JIT host cannot populate the JIT chain. Bind the same ABI names
# to the small diagnostic and no-op alternatives without retaining their unreachable JIT bodies.
def xa_air_rt_standalone_jit_alts():
    return [
        cons("rt_b_xa_jit_call", "rt_aot_jit_call"),
        cons("rt_w2s_jit_cli_exec", "rt_aot_jit_cli_exec"),
        cons("rt_w2s_unwind_try_jit", "rt_aot_jit_unwind")
    ]

# Unconditional non-JIT sandbox-mode-2 aliases: in any non-JIT binary TC[320] can never enter sandbox mode 1 or 2,
# so sandbox-only fuel charges, cap checks, JIT-eval memo cleanup and `*_sb` slow paths are provably unreachable.
def xa_air_rt_nonjit_sb_alts():
    return [
        cons("rt_w2s_jev_memo_end", "rt_aot_jit_unwind"),
        cons("rt_w1d_sb_charge", "rt_aot_jit_unwind"),
        cons("rt_w1n_sb_charge", "rt_aot_jit_unwind"),
        cons("rt_sb_charge", "rt_aot_jit_unwind"),
        cons("rt_w1d_sb_fuel_chk", "rt_aot_jit_unwind"),
        cons("rt_w1s_chk_cap", "rt_aot_jit_unwind"),
        cons("rt_w1d_key_cmp_charge", "rt_aot_jit_unwind"),
        cons("rt_w1d_hnode_eq_sb", "rt_err_type"),
        cons("rt_w1d_hnode_no_nan_sb", "rt_err_type"),
        cons("rt_w1d_string_join_sb", "rt_err_type"),
        cons("rt_w1d_substring_sb", "rt_err_type"),
        cons("rt_w1d_str_append2_sb", "rt_err_type"),
        cons("rt_w1d_nth_sb", "rt_err_type"),
        cons("rt_w1d_length_sb", "rt_err_type"),
        cons("rt_w1d_hash_bytes_sb", "rt_err_type"),
        cons("rt_w2p_sb_sym_cap", "rt_err_type"),
        cons("rt_w1s_fatal_sb_mem", "rt_err_type"),
        cons("rt_w1n_fatal_sb_mem", "rt_err_type"),
        cons("rt_sandbox_mem_err", "rt_err_type"),
        cons("rt_sandbox_fuel_err", "rt_err_type")
    ]

# Compact no-par alternatives for `--lib` objects that never spawn actors, nodes, futures or work-steal pool jobs.
def xa_air_rt_compact_nopar_alts():
    return [
        cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"),
        cons("rt_lib_stop_threads", "rt_lib_stop_threads_nopar"),
        cons("rt_lib_actor_detach", "rt_lib_actor_detach_nopar")
    ]

# Closed-world static-ELF aliases for programs with no reachable floats (`!flt-p`), bound to exclusive static-only
# 3-6 B targets (`rt_lib_stop_threads_nopar` returning 0, `rt_lib_abi_version` returning 1) for AArch64 stub safety.
# local
def xa_air_rt_no_flt_elf_alts():
    return [
        cons("rt_w1d_has_nan", "rt_lib_stop_threads_nopar"),
        cons("rt_w1d_eq_self_kind", "rt_lib_stop_threads_nopar"),
        cons("rt_b_f64_to_str", "rt_lib_stop_threads_nopar"),
        cons("rt_f64_to_str_raw", "rt_lib_stop_threads_nopar"),
        cons("rt_ryu_format", "rt_lib_stop_threads_nopar"),
        cons("rt_b_f64_add", "rt_lib_stop_threads_nopar"),
        cons("rt_b_f64_sub", "rt_lib_stop_threads_nopar"),
        cons("rt_b_f64_mul", "rt_lib_stop_threads_nopar"),
        cons("rt_b_f64_div", "rt_lib_stop_threads_nopar"),
        cons("rt_b_f64_to_int", "rt_lib_stop_threads_nopar"),
        cons("rt_b_f64", "rt_lib_stop_threads_nopar"),
        cons("rt_b_f64_i64", "rt_lib_stop_threads_nopar"),
        cons("rt_f64_from_i64_u", "rt_lib_stop_threads_nopar"),
        cons("rt_f64_parse_str", "rt_lib_stop_threads_nopar"),
        cons("rt_f64_box", "rt_lib_stop_threads_nopar"),
        cons("rt_w1d_cmp_f64", "rt_lib_stop_threads_nopar"),
        cons("rt_w1d_has_nan_eq", "rt_lib_abi_version"),
        cons("rt_w1d_eq_self_fast", "rt_lib_abi_version"),
        cons("rt_w1d_hnode_no_nan", "rt_lib_abi_version")
    ]

# Closed-world static-ELF aliases for programs with no reachable `future`/`force` (`!fut-p`).
# local
def xa_air_rt_no_fut_elf_alts():
    return [
        cons("rt_w1s_fut_weak_sweep", "rt_lib_actor_detach_nopar"),
        cons("rt_w1s_fut_weak_release_all", "rt_lib_actor_detach_nopar"),
        cons("rt_w2p_fut_drain_dead", "rt_lib_actor_detach_nopar"),
        cons("rt_w2p_fut_gc_pressure", "rt_lib_actor_detach_nopar"),
        cons("rt_w2p_fut_release_blk", "rt_lib_actor_detach_nopar"),
        cons("rt_w1s_fut_weak_unmap_tab", "rt_lib_actor_detach_nopar"),
        cons("rt_pool_exec_future", "rt_lib_actor_detach_nopar"),
        cons("rt_w1s_fut_weak_reg", "rt_lib_actor_detach_nopar")
    ]

# Closed-world static-ELF aliases for minimal programs with no arenas, vectors, or file writes.
# local
def xa_air_rt_cli_min_elf_alts():
    return [
        cons("rt_arena_unwind_to", "rt_pal_futex_table_destroy"),
        cons("rt_arena_unwind_to_depth", "rt_pal_futex_table_destroy"),
        cons("rt_w1s_sync_arenas", "rt_pal_futex_table_destroy"),
        cons("rt_w1s_arena_grow", "rt_pal_futex_table_init"),
        cons("rt_b_vec", "rt_pal_futex_table_init"),
        cons("rt_w1s_file_str_storage", "rt_pal_futex_table_init")
    ]

# Closed-world static-ELF subtype and pool-kind aliases, each family bound to its own exclusive 3-6 B target.
# local
def xa_air_rt_sub_elf_alts():
    return [
        cons("rt_b_f64_vec_set", "rt_lib_free_perm_slabs"),
        cons("rt_b_f64_vec_ref", "rt_lib_free_perm_slabs"),
        cons("rt_b_f64_vec_len", "rt_lib_free_perm_slabs"),
        cons("rt_b_f32_vec_set", "rt_lib_release_msgs"),
        cons("rt_b_f32_vec_ref", "rt_lib_release_msgs"),
        cons("rt_b_f32_vec_len", "rt_lib_release_msgs"),
        cons("rt_b_i64_vec_set", "rt_lib_free_orphans_raw"),
        cons("rt_b_i64_vec_ref", "rt_lib_free_orphans_raw"),
        cons("rt_b_i64_vec_len", "rt_lib_free_orphans_raw"),
        cons("rt_b_i32_vec_set", "rt_lib_wake_actors"),
        cons("rt_b_i32_vec_ref", "rt_lib_wake_actors"),
        cons("rt_b_i32_vec_len", "rt_lib_wake_actors"),
        cons("rt_b_u8_vec_set", "rt_lib_evict_handshakes"),
        cons("rt_b_u8_vec_ref", "rt_lib_evict_handshakes"),
        cons("rt_b_u8_vec_len", "rt_lib_evict_handshakes"),
        cons("rt_b_slice_ref", "rt_lib_reap_all"),
        cons("rt_b_slice_to_string", "rt_lib_reap_all"),
        cons("rt_b_slice_to_symbol", "rt_lib_reap_all"),
        cons("rt_w1d_raws_at", "rt_lib_stop_pool"),
        cons("rt_w1d_eq_cross_struct", "rt_lib_stop_pool"),
        cons("rt_b_pvec_get", "rt_lib_thr_key_set"),
        cons("rt_b_pvec_set", "rt_lib_thr_key_set"),
        cons("rt_b_pvec_len", "rt_lib_thr_key_set"),
        cons("rt_w1d_map_put_unchecked", "rt_lib_thr_key_clear"),
        cons("rt_w1d_hnode_eq", "rt_lib_thr_key_clear"),
        cons("rt_w1d_hash_hnode", "rt_lib_thr_key_clear"),
        cons("rt_w2p_pfold_chunk_entry", "rt_lib_attach_tc"),
        cons("rt_w2p_pmap_chunk_entry", "rt_lib_thread_detach")
    ]

# Zero-stub standalone ELF aliases resolved directly to their alternative routine addresses on x86-64 (or via
# branch stubs on AArch64) when parallelism, compile-daemon hooks, `apply`, sandbox paths, or unused subtypes are absent.
def xa_air_rt_zero_stub_alts():
    return xa_append_fast(
        [
            cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"),
            cons("rt_cli_run_comp_daemon", "rt_cli_no_comp_daemon"),
            cons("rt_apply_list", "rt_apply_list_zero"),
            cons("rt_apply_list", "rt_apply_list_plain"),
            cons("rt_fatal_str", "rt_fatal_str_plain"),
            cons("rt_intern_buf", "rt_intern_t_only"),
            cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"),
            cons("rt_freeze_const_globals", "rt_freeze_soft_init"),
            cons("rt_freeze_const_globals", "rt_freeze_noop"),
            cons("rt_print_profile", "rt_print_profile_empty"),
            cons("rt_cli_emit_result", "rt_cli_emit_result_scalar"),
            cons("rt_b_parse_lisp", "rt_cli_parse_zero_args"),
            cons("rt_b_parse_lisp", "rt_cli_parse_zero_args_cstr"),
            cons("rt_cli_args_list", "rt_cli_noop_id"),
            cons("rt_b_reverse", "rt_cli_noop_id"),
            cons("rt_w1s_str_from_cstr", "rt_cli_noop_id"),
            cons("rt_cli_run_repl", "rt_err_arity"),
            cons("rt_cli_file_arg", "rt_err_arity"),
            cons("rt_cli_aln_file_arg", "rt_err_arity"),
            cons("rt_cli_aln_manifest", "rt_err_arity"),
            cons("rt_cstr_to_num", "rt_err_arity"),
            cons("rt_b_string_to_number", "rt_err_arity"),
            cons("rt_b_cons", "rt_err_arity"),
            cons("rt_b_car", "rt_err_arity"),
            cons("rt_b_cdr", "rt_err_arity"),
            cons("rt_err_arity_clo", "rt_err_arity")
        ],
        xa_append_fast(
            xa_air_rt_nonjit_sb_alts(),
            xa_append_fast(
                xa_air_rt_no_flt_elf_alts(),
                xa_append_fast(
                    xa_air_rt_no_fut_elf_alts(),
                    xa_append_fast(xa_air_rt_sub_elf_alts(), xa_air_rt_cli_min_elf_alts())
                )
            )
        )
    )

# True when any runtime symbol reference can invoke variadic `apply` (`rt_b_apply` / `rt_apply_tp`).
def xa_air_rt_refs_use_apply_p(refs):
    if (refs is None):
        return None
    elif al_truthy((
        lambda nm:
            (
                stringp(nm) and
                (
                    al_equal(nm, "rt_b_apply") or
                    (al_equal(nm, "rt_apply_tp") or (al_equal(nm, "rt_clo_apply") or al_equal(nm, "rt_w1s_apply")))
                )
            )
    )(head(refs))):
        return True
    else:
        return xa_air_rt_refs_use_apply_p(tail(refs))

# True when substring `pat` occurs anywhere in string `s`.
# local
def xa_air_rt_diet_has_sub_p(s, pat):
    return al_bool((string_find(s, pat, 0) >= 0))

# Accumulate lower 8 capability bits (flt, fut, f64v, f32v, i64v, i32v, u8v, slice) for symbol `nm`.
# local
def xa_air_rt_diet_ref_bits_lo(nm, bits):
    b0 = (
        (bits | 1)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "f64")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "f32")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "f16")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "ryu")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "parse_lisp")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "ffi_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "json")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "raws")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "adc_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "rng_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "code_rows")) or
            al_equal(nm, "rt_b_i64_vec_hash_sum") or
            al_equal(nm, "rt_b_i64_vec_radix_part8"))
        else bits
    )
    b1 = (
        (b0 | 2)
        if (al_truthy(string_eq_at(nm, 0, "rt_b_future")) or
            al_truthy(string_eq_at(nm, 0, "rt_b_force")) or
            al_truthy(string_eq_at(nm, 0, "rt_clo_future")) or
            al_truthy(string_eq_at(nm, 0, "rt_clo_force")) or
            al_equal(nm, "rt_acr_future") or
            al_equal(nm, "rt_acr_force") or
            al_equal(nm, "rt_pool_exec_future"))
        else b0
    )
    b2 = (
        (b1 | 4)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "f64_vec")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "f64v")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "adc_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "code_rows")) or
            al_equal(nm, "rt_b_i64_vec_hash_sum") or
            al_equal(nm, "rt_b_i64_vec_radix_part8"))
        else b1
    )
    b3 = (
        (b2 | 8)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "f32_vec")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "f32v")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "rng_")))
        else b2
    )
    b4 = (
        (b3 | 16)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "i64_vec")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "i64v")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "ecc_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "pq_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "pqmul")) or
            al_equal(nm, "rt_b_i32_vec_hist"))
        else b3
    )
    b5 = (
        (b4 | 32)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "i32_vec")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "i32v")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) or
            al_equal(nm, "rt_b_f64_vec_filter_sel"))
        else b4
    )
    b6 = (
        (b5 | 64)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8_vec")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8v")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8_copy")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8_fill")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "u8_set")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "beam_")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "code_rows")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "pread_u8")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "mmap_read_u8")) or
            al_equal(nm, "rt_b_f64_vec_mask_filter") or
            al_equal(nm, "rt_b_i32_vec_mask_range") or
            al_equal(nm, "rt_b_i64_vec_count_distinct_sel") or
            al_equal(nm, "rt_b_i64_vec_hash_sum") or
            al_equal(nm, "rt_b_sys_fd_read_bytes") or
            al_equal(nm, "rt_ffi_read_bytes") or
            al_truthy(string_eq_at(nm, 0, "rt_b_r5_")) or
            al_truthy(string_eq_at(nm, 0, "rt_fbip_r5_")))
        else b5
    )
    if al_truthy(xa_air_rt_diet_has_sub_p(nm, "slice")):
        return (b6 | 128)
    else:
        return b6

# True when `rtn` is the multiplexed R5 builtin entrypoint eligible for per-codec specialization.
# local
def xa_air_r5sp_target_p(rtn):
    return (
        al_equal(rtn, "rt_b_u8_vec_png_unfilter_row") or
        al_equal(rtn, "rt_fbip_u8_vec_png_unfilter_row")
    )

# Quick check whether any instruction or terminator in block `blk` calls the multiplexed R5 entrypoint.
# local
def xa_air_r5sp_blk_has_p(insts, i, n, tm):
    if (i >= n):
        top = xa_air_term_op(tm)
        targs = xa_air_term_args(tm)
        return (
            (xa_air_r5sp_target_p(xa_air_v_callee_name(targs)) if pairp(targs) else None)
            if al_equal((top if stringp(top) else str(top)), "tailcall.rt")
            else None
        )
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        args = xa_air_inst_args(ins)
        if (al_equal((op if stringp(op) else str(op)), "call.rt") and
            pairp(args) and
            al_truthy(xa_air_r5sp_target_p(xa_air_v_callee_name(args)))):
            return True
        else:
            return xa_air_r5sp_blk_has_p(insts, al_wrap((i + 1)), n, tm)

# Quick check whether any block in `blocks` calls the multiplexed R5 entrypoint.
# local
def xa_air_r5sp_blks_has_p(blocks, i, nb):
    if (i >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, i)
        if al_truthy(xa_air_r5sp_blk_has_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), xa_air_blk_term(blk))):
            return True
        else:
            return xa_air_r5sp_blks_has_p(blocks, al_wrap((i + 1)), nb)

# Quick module-level check whether any function in `fns` calls the multiplexed R5 entrypoint.
# local
def xa_air_r5sp_mod_has_p(fns):
    if (fns is None):
        return None
    elif al_truthy(xa_air_r5sp_blks_has_p(xa_air_fn_blocks(head(fns)), 0, al_len(xa_air_fn_blocks(head(fns))))):
        return True
    else:
        return xa_air_r5sp_mod_has_p(tail(fns))

# Resolve an AIR-L i64 operand to a constant integer from `imm-i` or `ci64-m`, else nil.
# local
def xa_air_r5sp_i64(opnd, ci64_m):
    if (not pairp(opnd)):
        return None
    elif al_eq(head(opnd), sym("imm-i")):
        return cons(True, nth(1, opnd))
    elif al_eq(head(opnd), sym("var")):
        return ci64_m.get(nth(1, opnd))
    else:
        return None

# Resolve an AIR-L val operand to a known constant fixnum `(t . K)` from `cfix-m`, else nil.
# local
def xa_air_r5sp_cfix(opnd, cfix_m):
    if (pairp(opnd) and al_eq(head(opnd), sym("var"))):
        return cfix_m.get(nth(1, opnd))
    else:
        return None

# True when an AIR-L val operand is proven to be a fixnum in `0..6`.
# local
def xa_air_r5sp_in06_p(opnd, in06_m):
    return (
        pairp(opnd) and
        (al_eq(head(opnd), sym("var")) and al_bool((not (in06_m.get(nth(1, opnd)) is None))))
    )

# Propagate `ci64-m`, `cfix-m`, and `in06-m` across one block's instructions.
# local
def xa_air_r5sp_scan_insts(insts, i, n, ret06_m, ci64, cfix, in06, chg):
    if (i >= n):
        return [ci64, cfix, in06, chg]
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        if ((dsts is None) or (not (tail(dsts) is None))):
            return xa_air_r5sp_scan_insts(insts, al_wrap((i + 1)), n, ret06_m, ci64, cfix, in06, chg)
        else:
            dn = head(head(dsts))
            op0 = xa_air_inst_op(ins)
            op = (op0 if stringp(op0) else str(op0))
            args = xa_air_inst_args(ins)
            r = ((
                lambda a0:
                    (
                        (
                            lambda k:
                                (
                                    lambda c2:
                                        (
                                            lambda c3:
                                                [
                                                    ci64,
                                                    (map_put(cfix, dn, cons(True, k)) if al_truthy(c2) else cfix),
                                                    (map_put(in06, dn, True) if al_truthy(c3) else in06),
                                                    (chg if al_truthy(chg) else (c2 if al_truthy(c2) else c3))
                                                ]
                                        )((al_bool((k >= 0)) and (al_bool((k <= 6)) and al_bool((in06.get(dn) is None)))))
                                )(al_bool((cfix.get(dn) is None)))
                        )(nth(1, a0))
                        if (pairp(a0) and al_eq(head(a0), sym("imm-i")) and al_truthy(xa_air_l_fixnum_fits(nth(1, a0))))
                        else [ci64, cfix, in06, chg]
                    )
            )(nth(0, args)) if (al_equal(op, "h.const") and pairp(args)) else ((
                lambda a0:
                    (
                        lambda iv:
                            (
                                lambda fv:
                                    (
                                        lambda i06:
                                            (
                                                lambda c1:
                                                    (
                                                        lambda c2:
                                                            (
                                                                lambda c3:
                                                                    [
                                                                        (map_put(ci64, dn, iv) if al_truthy(c1) else ci64),
                                                                        (map_put(cfix, dn, fv) if al_truthy(c2) else cfix),
                                                                        (map_put(in06, dn, True) if al_truthy(c3) else in06),
                                                                        (chg if al_truthy(chg) else (c1 if al_truthy(c1) else (c2 if al_truthy(c2) else c3)))
                                                                    ]
                                                            )((al_bool((in06.get(dn) is None)) if al_truthy(i06) else None))
                                                    )((al_bool((not (fv is None))) and al_bool((cfix.get(dn) is None))))
                                            )((al_bool((not (iv is None))) and al_bool((ci64.get(dn) is None))))
                                    )(xa_air_r5sp_in06_p(a0, in06))
                            )(xa_air_r5sp_cfix(a0, cfix))
                    )(xa_air_r5sp_i64(a0, ci64))
            )((nth(0, args) if pairp(args) else None)) if (al_equal(op, "l.const") or al_equal(op, "l.mov")) else ((
                lambda av:
                    (
                        lambda bv:
                            (
                                lambda ok:
                                    [
                                        (map_put(ci64, dn, cons(True, (tail(av) * 8))) if al_truthy(ok) else ci64),
                                        cfix,
                                        in06,
                                        (chg if al_truthy(chg) else ok)
                                    ]
                            )((
                                    al_bool((not (av is None))) and
                                    (
                                        al_bool((not (bv is None))) and
                                        (
                                            al_bool(al_num_eq(tail(bv), 3)) and
                                            (
                                                al_bool((tail(av) >= -1000000)) and
                                                (al_bool((tail(av) <= 1000000)) and al_bool((ci64.get(dn) is None)))
                                            )
                                        )
                                    )
                                ))
                    )(xa_air_r5sp_i64(nth(1, args), ci64))
            )(xa_air_r5sp_i64(nth(0, args), ci64)) if (al_equal(op, "l.shl") and pairp(args) and pairp(tail(args))) else ((
                lambda wv:
                    (
                        (
                            lambda k:
                                (
                                    lambda c2:
                                        (
                                            lambda c3:
                                                [
                                                    ci64,
                                                    (map_put(cfix, dn, cons(True, k)) if al_truthy(c2) else cfix),
                                                    (map_put(in06, dn, True) if al_truthy(c3) else in06),
                                                    (chg if al_truthy(chg) else (c2 if al_truthy(c2) else c3))
                                                ]
                                        )((al_bool((k >= 0)) and (al_bool((k <= 6)) and al_bool((in06.get(dn) is None)))))
                                )(al_bool((cfix.get(dn) is None)))
                        )((tail(wv) >> 3))
                        if ((not (wv is None)) and
                            al_truthy(xa_air_l_fixnum_fits(tail(wv))) and
                            al_num_eq((tail(wv) & 7), 0))
                        else [ci64, cfix, in06, chg]
                    )
            )(xa_air_r5sp_i64(nth(0, args), ci64)) if (al_equal(op, "l.fix.word") and pairp(args)) else ((
                lambda a1:
                    (
                        lambda a2:
                            (
                                lambda f1:
                                    (
                                        lambda f2:
                                            (
                                                lambda c2:
                                                    (
                                                        lambda c3:
                                                            [
                                                                ci64,
                                                                (map_put(cfix, dn, f1) if al_truthy(c2) else cfix),
                                                                (map_put(in06, dn, True) if al_truthy(c3) else in06),
                                                                (chg if al_truthy(chg) else (c2 if al_truthy(c2) else c3))
                                                            ]
                                                    )((
                                                            (al_bool((in06.get(dn) is None)) if al_truthy(xa_air_r5sp_in06_p(a2, in06)) else None)
                                                            if al_truthy(xa_air_r5sp_in06_p(a1, in06))
                                                            else None
                                                        ))
                                            )((
                                                    al_bool((not (f1 is None))) and
                                                    (
                                                        al_bool((not (f2 is None))) and
                                                        (al_bool(al_num_eq(tail(f1), tail(f2))) and al_bool((cfix.get(dn) is None)))
                                                    )
                                                ))
                                    )(xa_air_r5sp_cfix(a2, cfix))
                            )(xa_air_r5sp_cfix(a1, cfix))
                    )(nth(2, args))
            )(nth(1, args)) if (al_equal(op, "select") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))) else ((
                lambda cn:
                    (
                        lambda c3:
                            [ci64, cfix, (map_put(in06, dn, True) if al_truthy(c3) else in06), (chg if al_truthy(chg) else c3)]
                    )((al_bool((not (ret06_m.get(cn) is None))) and al_bool((in06.get(dn) is None))))
            )(xa_air_v_callee_name(args)) if (al_equal(op, "call") and pairp(args)) else [ci64, cfix, in06, chg]))))))
            return xa_air_r5sp_scan_insts(insts, al_wrap((i + 1)), n, ret06_m, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Propagate `ci64-m`, `cfix-m`, and `in06-m` across all blocks in `blocks`.
# local
def xa_air_r5sp_scan_blks(blocks, i, nb, ret06_m, ci64, cfix, in06, chg):
    if (i >= nb):
        return [ci64, cfix, in06, chg]
    else:
        blk = al_vec_ref(blocks, i)
        insts = xa_air_blk_insts(blk)
        r = xa_air_r5sp_scan_insts(insts, 0, al_len(insts), ret06_m, ci64, cfix, in06, chg)
        return xa_air_r5sp_scan_blks(blocks, al_wrap((i + 1)), nb, ret06_m, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Record one `blk-ref`'s edge arguments into `edges-m` keyed by target block name.
# local
def xa_air_r5sp_add_bref(bref, edges_m):
    if (pairp(bref) and al_eq(head(bref), sym("blk-ref"))):
        tgt = nth(1, bref)
        eargs = nth(2, bref)
        return map_put(edges_m, tgt, cons(eargs, edges_m.get(tgt)))
    else:
        return edges_m

# Collect all `blk-ref` and `sw-arm` edge argument lists from terminator operand list `args`.
# local
def xa_air_r5sp_term_edges(args, edges_m):
    if (args is None):
        return edges_m
    else:
        op = head(args)
        if (pairp(op) and al_eq(head(op), sym("blk-ref"))):
            return xa_air_r5sp_term_edges(tail(args), xa_air_r5sp_add_bref(op, edges_m))
        elif (pairp(op) and al_eq(head(op), sym("sw-arm"))):
            return xa_air_r5sp_term_edges(tail(args), xa_air_r5sp_add_bref(nth(2, op), edges_m))
        else:
            return xa_air_r5sp_term_edges(tail(args), edges_m)

# Build incoming-edge map `block-name -> list of arg-lists` over all blocks in `blocks`.
# local
def xa_air_r5sp_collect_edges(blocks, i, nb, edges_m):
    if (i >= nb):
        return edges_m
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, i))
        return xa_air_r5sp_collect_edges(blocks, al_wrap((i + 1)), nb, xa_air_r5sp_term_edges(xa_air_term_args(tm), edges_m))

# Return `(cons all-in06? common-cfix-or-nil)` across every incoming edge at param index `pidx`.
# local
def xa_air_r5sp_edge_join(edges, pidx, cfix, in06, all06, seen_cf, cf_ok, cf_val):
    if (edges is None):
        return cons(all06, (cf_val if (al_truthy(seen_cf) and al_truthy(cf_ok)) else None))
    else:
        ea = head(edges)
        opnd = (nth(pidx, ea) if (pidx < xa_list_len(ea)) else None)
        ok06 = (xa_air_r5sp_in06_p(opnd, in06) if al_truthy(all06) else None)
        fv = (xa_air_r5sp_cfix(opnd, cfix) if al_truthy(cf_ok) else None)
        if (fv is None):
            return xa_air_r5sp_edge_join(tail(edges), pidx, cfix, in06, ok06, seen_cf, None, None)
        elif (not al_truthy(seen_cf)):
            return xa_air_r5sp_edge_join(tail(edges), pidx, cfix, in06, ok06, True, True, fv)
        elif al_num_eq(tail(fv), tail(cf_val)):
            return xa_air_r5sp_edge_join(tail(edges), pidx, cfix, in06, ok06, True, True, cf_val)
        else:
            return xa_air_r5sp_edge_join(tail(edges), pidx, cfix, in06, ok06, True, None, None)

# Propagate `cfix` and `in06` into one non-entry, non-handler block's parameters.
# local
def xa_air_r5sp_prop_params(ps, pidx, edges, cfix, in06, chg):
    if (ps is None):
        return [cfix, in06, chg]
    else:
        pn = head(head(ps))
        jr = xa_air_r5sp_edge_join(edges, pidx, cfix, in06, True, None, True, None)
        c3 = (al_bool((in06.get(pn) is None)) if al_truthy(head(jr)) else None)
        c2 = (al_bool((not (tail(jr) is None))) and al_bool((cfix.get(pn) is None)))
        return xa_air_r5sp_prop_params(tail(ps), al_wrap((pidx + 1)), edges, (map_put(cfix, pn, tail(jr)) if al_truthy(c2) else cfix), (map_put(in06, pn, True) if al_truthy(c3) else in06), (chg if al_truthy(chg) else (c2 if al_truthy(c2) else c3)))

# Propagate `cfix` and `in06` into all non-entry block params across `blocks`.
# local
def xa_air_r5sp_prop_blks(blocks, i, nb, edges_m, cfix, in06, chg):
    if (i >= nb):
        return [cfix, in06, chg]
    else:
        blk = al_vec_ref(blocks, i)
        ps = xa_air_blk_params(blk)
        bn = xa_air_blk_name(blk)
        edges = (
            edges_m.get(bn)
            if (pairp(ps) and (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))
            else None
        )
        if (edges is None):
            return xa_air_r5sp_prop_blks(blocks, al_wrap((i + 1)), nb, edges_m, cfix, in06, chg)
        else:
            r = xa_air_r5sp_prop_params(ps, 0, edges, cfix, in06, chg)
            return xa_air_r5sp_prop_blks(blocks, al_wrap((i + 1)), nb, edges_m, nth(0, r), nth(1, r), nth(2, r))

# Run bounded fixpoint (up to 4 rounds) computing `(cons cfix-m in06-m)` for function `fn`.
# local
def xa_air_r5sp_fixpt(blocks, nb, edges_m, ret06_m, ci64, cfix, in06, rem):
    r1 = xa_air_r5sp_scan_blks(blocks, 0, nb, ret06_m, ci64, cfix, in06, None)
    r2 = xa_air_r5sp_prop_blks(blocks, 1, nb, edges_m, nth(1, r1), nth(2, r1), nth(3, r1))
    if ((rem <= 1) or (not al_truthy(nth(2, r2)))):
        return cons(nth(0, r2), nth(1, r2))
    else:
        return xa_air_r5sp_fixpt(blocks, nb, edges_m, ret06_m, nth(0, r1), nth(0, r2), nth(1, r2), al_wrap((rem - 1)))

# Analyze one function returning `(cons cfix-m in06-m)`.
# local
def xa_air_r5sp_analyze_fn(fn, ret06_m):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    edges_m = xa_air_r5sp_collect_edges(blocks, 0, nb, {})
    return xa_air_r5sp_fixpt(blocks, nb, edges_m, ret06_m, {}, {}, {}, 4)

# True when every return terminator in `blocks` returns a single value in `in06-m` and no `tailcall` exists.
# local
def xa_air_r5sp_rets_in06_p(blocks, i, nb, in06, seen_ret):
    if (i >= nb):
        return seen_ret
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, i))
        top0 = xa_air_term_op(tm)
        top = (top0 if stringp(top0) else str(top0))
        targs = xa_air_term_args(tm)
        if al_equal(top, "ret"):
            if (pairp(targs) and (tail(targs) is None) and al_truthy(xa_air_r5sp_in06_p(head(targs), in06))):
                return xa_air_r5sp_rets_in06_p(blocks, al_wrap((i + 1)), nb, in06, True)
            else:
                return None
        elif (al_equal(top, "tailcall") or al_equal(top, "tailcall.rt") or al_equal(top, "tailcall.clo")):
            return None
        else:
            return xa_air_r5sp_rets_in06_p(blocks, al_wrap((i + 1)), nb, in06, seen_ret)

# Collect module helper functions whose every return value is a proven fixnum in `0..6` (e.g. `png-r5-flt`).
# local
def xa_air_r5sp_collect_ret06(fns, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        ar = (xa_air_r5sp_analyze_fn(fn, acc) if (nb <= 16) else None)
        return xa_air_r5sp_collect_ret06(tail(fns), (
            map_put(acc, xa_air_fn_name(fn), True)
            if ((not (ar is None)) and al_truthy(xa_air_r5sp_rets_in06_p(blocks, 0, nb, tail(ar), None)))
            else acc
        ))

# Pick specialized R5 codec runtime suffix for call args `(sym flt bpp ...)`, or nil to keep general dispatcher.
# local
def xa_air_r5sp_pick_sfx(args, cfix, in06):
    if (not (pairp(args) and pairp(tail(args)) and pairp(tail(tail(args))))):
        return None
    else:
        flt_op = nth(1, args)
        bpp_op = nth(2, args)
        fv = xa_air_r5sp_cfix(flt_op, cfix)
        bv = xa_air_r5sp_cfix(bpp_op, cfix)
        if al_truthy(xa_air_r5sp_in06_p(flt_op, in06)):
            return "png_core"
        elif (fv is None):
            return None
        else:
            k = tail(fv)
            has_b = al_bool((not (bv is None)))
            b = (-1 if (bv is None) else tail(bv))
            if (al_num_eq(k, 7) and al_truthy(has_b) and al_num_eq(b, 11)):
                return "pal8_rows"
            elif (al_num_eq(k, 7) and al_truthy(has_b)):
                return "media_row"
            elif al_num_eq(k, 7):
                return "media_ext"
            elif (al_num_eq(k, 12) and al_truthy(has_b) and al_num_eq(b, 4)):
                return "alpha_splice"
            elif (al_num_eq(k, 8) or al_num_eq(k, 12)):
                return "media_row"
            elif (al_num_eq(k, 10) and al_truthy(has_b) and al_num_eq(b, 11)):
                return "color_strip420"
            elif (al_num_eq(k, 10) and al_truthy(has_b) and al_num_eq(b, 15)):
                return "vp8_fancy_strip"
            elif (al_num_eq(k, 11) and al_truthy(has_b) and al_num_eq(b, 11)):
                return "color_strip_rgb420"
            elif ((al_num_eq(k, 9) or al_num_eq(k, 10) or al_num_eq(k, 11)) and al_truthy(has_b)):
                return "color_row"
            elif (al_num_eq(k, 9) or al_num_eq(k, 10) or al_num_eq(k, 11)):
                return "color_ext"
            elif al_num_eq(k, 13):
                return "inflate_ext"
            elif al_num_eq(k, 14):
                return "jpeg_emit_ext"
            elif al_num_eq(k, 15):
                return "jpeg_enc_row_ext"
            elif al_num_eq(k, 16):
                return "jpeg_dec_ext"
            elif al_num_eq(k, 17):
                return "vp8l_dec_ext"
            elif al_num_eq(k, 18):
                return "vp8l_xform_u8_ext"
            elif al_num_eq(k, 19):
                return "jpeg_prog_ext"
            elif al_num_eq(k, 20):
                return "vp8_ext"
            else:
                return None

# Rewrite matching `call.rt` instructions in one block to per-codec R5 entrypoints.
# local
def xa_air_r5sp_rw_insts(insts, i, n, cfix, in06, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        cn = (xa_air_v_callee_name(args) if (al_equal(op, "call.rt") and pairp(args)) else "")
        sfx = (xa_air_r5sp_pick_sfx(args, cfix, in06) if al_truthy(xa_air_r5sp_target_p(cn)) else None)
        if (sfx is None):
            return xa_air_r5sp_rw_insts(insts, al_wrap((i + 1)), n, cfix, in06, cons(ins, acc), chg)
        else:
            pfx = ("rt_fbip_r5_" if al_equal(cn, "rt_fbip_u8_vec_png_unfilter_row") else "rt_b_r5_")
            nargs = cons([sym("imm-sym"), (pfx + sfx)], tail(args))
            nins = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op0,
                nargs,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r5sp_rw_insts(insts, al_wrap((i + 1)), n, cfix, in06, cons(nins, acc), True)

# Rewrite matching `call.rt` and `tailcall.rt` sites across all blocks of one function.
# local
def xa_air_r5sp_rw_blks(blocks, i, nb, cfix, in06, acc, chg):
    if (i >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, i)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_r5sp_rw_insts(insts, 0, al_len(insts), cfix, in06, None, None)
        tm = xa_air_blk_term(blk)
        top0 = xa_air_term_op(tm)
        top = (top0 if stringp(top0) else str(top0))
        targs = xa_air_term_args(tm)
        cn = (xa_air_v_callee_name(targs) if (al_equal(top, "tailcall.rt") and pairp(targs)) else "")
        sfx = (xa_air_r5sp_pick_sfx(targs, cfix, in06) if al_truthy(xa_air_r5sp_target_p(cn)) else None)
        ntm = (
            tm
            if (sfx is None)
            else (
                lambda pfx:
                    xa_air_mk_term(
                        top0,
                        cons([sym("imm-sym"), (pfx + sfx)], tail(targs)),
                        xa_air_term_src(tm),
                        xa_air_term_attrs(tm)
                    )
            )(("rt_fbip_r5_" if al_equal(cn, "rt_fbip_u8_vec_png_unfilter_row") else "rt_b_r5_"))
        )
        bchg = al_or(tail(ir), lambda: al_bool((not (sfx is None))))
        nblk = (
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(ir),
                ntm,
                xa_air_blk_attrs(blk)
            )
            if al_truthy(bchg)
            else blk
        )
        return xa_air_r5sp_rw_blks(blocks, al_wrap((i + 1)), nb, cfix, in06, cons(nblk, acc), (chg if al_truthy(chg) else bchg))

# Rewrite all functions in `fns` that reference the multiplexed R5 entrypoint.
# local
def xa_air_r5sp_rw_fns(fns, ret06_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (not al_truthy(xa_air_r5sp_blks_has_p(blocks, 0, nb))):
            return xa_air_r5sp_rw_fns(tail(fns), ret06_m, cons(fn, acc))
        else:
            ar = xa_air_r5sp_analyze_fn(fn, ret06_m)
            rr = xa_air_r5sp_rw_blks(blocks, 0, nb, head(ar), tail(ar), None, None)
            nfn = (
                xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    xa_air_fn_params(fn),
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    head(rr),
                    xa_air_fn_valtbl(fn),
                    xa_air_fn_valord(fn),
                    xa_air_fn_blkidx(fn),
                    xa_air_fn_attrs(fn)
                )
                if al_truthy(tail(rr))
                else fn
            )
            return xa_air_r5sp_rw_fns(tail(fns), ret06_m, cons(nfn, acc))

# Specialize calls to `rt_{b,fbip}_u8_vec_png_unfilter_row` into per-codec `rt_{b,fbip}_r5_*` entrypoints
# so single-codec `--lib -Os` builds tree-shake all unrelated cross-codec R5 runtime code automatically.
def xa_air_rt_r5_split_fns(fns):
    if (not al_truthy(xa_air_r5sp_mod_has_p(fns))):
        return fns
    else:
        return xa_air_r5sp_rw_fns(fns, xa_air_r5sp_collect_ret06(fns, {}), None)

