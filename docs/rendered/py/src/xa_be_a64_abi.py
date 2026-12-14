# [Alien pure view (python) | 214 fns, 0 structs | 0 effectful]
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

# Return the 38 caller-saved AArch64 registers (x0..x15, d0..d7, d16..d29) clobbered across calls.
def xa_be_a64_c_clobbers() -> XaBeA64StrList:
    return [
        "x0",
        "x1",
        "x2",
        "x3",
        "x4",
        "x5",
        "x6",
        "x7",
        "x8",
        "x9",
        "x10",
        "x11",
        "x12",
        "x13",
        "x14",
        "x15",
        "d0",
        "d1",
        "d2",
        "d3",
        "d4",
        "d5",
        "d6",
        "d7",
        "d16",
        "d17",
        "d18",
        "d19",
        "d20",
        "d21",
        "d22",
        "d23",
        "d24",
        "d25",
        "d26",
        "d27",
        "d28",
        "d29"
    ]

# Identify runtime functions using the variadic `(x0=argc, x1=argv_ptr)` ABI rather than fixed arg regs.
def xa_be_a64_rt_variadic_p(rt_name: str) -> bool:
    __xar_case_k = al_len(rt_name)
    if al_equal(__xar_case_k, 8):
        return (
            al_equal(rt_name, "rt_b_vec") or
            (
                al_equal(rt_name, "rt_b_add") or
                (al_equal(rt_name, "rt_b_sub") or al_equal(rt_name, "rt_b_mul"))
            )
        )
    elif al_equal(__xar_case_k, 9):
        return al_equal(rt_name, "rt_b_list")
    elif al_equal(__xar_case_k, 10):
        return (
            al_equal(rt_name, "rt_b_print") or
            (al_equal(rt_name, "rt_b_apply") or al_equal(rt_name, "rt_b_error"))
        )
    elif al_equal(__xar_case_k, 11):
        return al_equal(rt_name, "rt_b_append")
    elif al_equal(__xar_case_k, 12):
        return (al_equal(rt_name, "rt_b_funcall") or al_equal(rt_name, "rt_b_map_new"))
    elif al_equal(__xar_case_k, 13):
        return al_equal(rt_name, "rt_b_fx_sub_v")
    elif al_equal(__xar_case_k, 14):
        return al_equal(rt_name, "rt_b_print_err")
    elif al_equal(__xar_case_k, 18):
        return al_equal(rt_name, "rt_b_string_append")
    elif al_equal(__xar_case_k, 19):
        return al_equal(rt_name, "rt_b_xa_jit_sandbox")
    elif al_equal(__xar_case_k, 25):
        return al_equal(rt_name, "rt_b_xa_jit_sandbox_stats")
    elif al_equal(__xar_case_k, 28):
        return al_equal(rt_name, "rt_b_xa_jit_sandbox_isolated")
    else:
        return None

# Whitelist runtime helpers proven not to allocate or trigger GC so call.rt sites need no safepoint.
def xa_be_a64_rt_nogc_p(rt_name: str) -> bool:
    if (al_truthy(xa_word_rt_nogc_p(rt_name)) or al_truthy(xa_air_ffi_nogc_p(rt_name))):
        return True
    else:
        __xar_case_k = al_len(rt_name)
        if al_equal(__xar_case_k, 6):
            return al_equal(rt_name, "rt_cmp")
        elif al_equal(__xar_case_k, 7):
            return (
                al_equal(rt_name, "rt_b_eq") or
                (
                    al_equal(rt_name, "rt_b_lt") or
                    (al_equal(rt_name, "rt_b_gt") or (al_equal(rt_name, "rt_b_le") or al_equal(rt_name, "rt_b_ge")))
                )
            )
        elif al_equal(__xar_case_k, 8):
            return (
                al_equal(rt_name, "rt_b_not") or
                (
                    al_equal(rt_name, "rt_cmp_i") or
                    (al_equal(rt_name, "rt_b_len") or al_equal(rt_name, "rt_b_nth"))
                )
            )
        elif al_equal(__xar_case_k, 9):
            return (
                al_equal(rt_name, "rt_b_fxor") or
                (
                    al_equal(rt_name, "rt_b_null") or
                    (
                        al_equal(rt_name, "rt_b_vecp") or
                        (
                            al_equal(rt_name, "rt_b_mapp") or
                            (al_equal(rt_name, "rt_b_pidp") or al_equal(rt_name, "rt_b_f64p"))
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 10):
            return (
                al_equal(rt_name, "rt_b_fx_lt") or
                (
                    al_equal(rt_name, "rt_b_fx_gt") or
                    (
                        al_equal(rt_name, "rt_b_fx_le") or
                        (
                            al_equal(rt_name, "rt_b_fx_ge") or
                            (
                                al_equal(rt_name, "rt_b_fx_eq") or
                                (
                                    al_equal(rt_name, "rt_b_fxand") or
                                    (
                                        al_equal(rt_name, "rt_b_fxxor") or
                                        (
                                            al_equal(rt_name, "rt_b_fxshl") or
                                            (
                                                al_equal(rt_name, "rt_b_fxshr") or
                                                (
                                                    al_equal(rt_name, "rt_b_pairp") or
                                                    (al_equal(rt_name, "rt_b_equal") or al_equal(rt_name, "rt_el_core"))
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
        elif al_equal(__xar_case_k, 11):
            return (
                al_equal(rt_name, "rt_b_fx_add") or
                (
                    al_equal(rt_name, "rt_b_fx_sub") or
                    (
                        al_equal(rt_name, "rt_b_fx_mul") or
                        (
                            al_equal(rt_name, "rt_b_fx_div") or
                            (
                                al_equal(rt_name, "rt_b_fx_mod") or
                                (
                                    al_equal(rt_name, "rt_b_slicep") or
                                    (
                                        al_equal(rt_name, "rt_b_length") or
                                        (
                                            al_equal(rt_name, "rt_b_f64_lt") or
                                            (
                                                al_equal(rt_name, "rt_b_f64_gt") or
                                                (
                                                    al_equal(rt_name, "rt_b_f64_eq") or
                                                    (
                                                        al_equal(rt_name, "rt_rem_slot") or
                                                        (al_equal(rt_name, "rt_b_num_eq") or al_equal(rt_name, "rt_f64_both"))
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
        elif al_equal(__xar_case_k, 12):
            return (
                al_equal(rt_name, "rt_b_symbolp") or
                (
                    al_equal(rt_name, "rt_b_stringp") or
                    (
                        al_equal(rt_name, "rt_b_numberp") or
                        (
                            al_equal(rt_name, "rt_b_futurep") or
                            (
                                al_equal(rt_name, "rt_b_u8_vecp") or
                                (
                                    al_equal(rt_name, "rt_b_vec_len") or
                                    (
                                        al_equal(rt_name, "rt_b_map_len") or
                                        (
                                            al_equal(rt_name, "rt_slice_chk") or
                                            (
                                                al_equal(rt_name, "rt_b_map_has") or
                                                (
                                                    al_equal(rt_name, "rt_b_map_get") or
                                                    (al_equal(rt_name, "rt_f64_unbox") or al_equal(rt_name, "rt_crc32c_hw"))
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
        elif al_equal(__xar_case_k, 13):
            return (
                al_equal(rt_name, "rt_b_fx_sub_v") or
                (
                    al_equal(rt_name, "rt_b_f64_vecp") or
                    (
                        al_equal(rt_name, "rt_b_i64_vecp") or
                        (
                            al_equal(rt_name, "rt_b_f32_vecp") or
                            (
                                al_equal(rt_name, "rt_b_i32_vecp") or
                                (
                                    al_equal(rt_name, "rt_equal_bool") or
                                    (
                                        al_equal(rt_name, "rt_b_slice_eq") or
                                        (
                                            al_equal(rt_name, "rt_val_to_i64") or
                                            (
                                                al_equal(rt_name, "rt_ryu_ent_mv") or
                                                (al_equal(rt_name, "rt_ryu_format") or al_equal(rt_name, "rt_err_u8_rng"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 14):
            return (
                al_equal(rt_name, "rt_b_functionp") or
                (
                    al_equal(rt_name, "rt_b_slice_len") or
                    (
                        al_equal(rt_name, "rt_b_char_code") or
                        (
                            al_equal(rt_name, "rt_b_slice_ref") or
                            (
                                al_equal(rt_name, "rt_arena_enter") or
                                (al_equal(rt_name, "rt_big_cmp_abs") or al_equal(rt_name, "rt_err_i32_rng"))
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 15):
            return (
                al_equal(rt_name, "rt_b_u8_vec_len") or
                (
                    al_equal(rt_name, "rt_b_u8_vec_ref") or
                    (
                        al_equal(rt_name, "rt_b_u8_vec_sum") or
                        (
                            al_equal(rt_name, "rt_str_range_eq") or
                            (al_equal(rt_name, "rt_b_bytes_byte") or al_equal(rt_name, "rt_b_unix_close"))
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 16):
            return (
                al_equal(rt_name, "rt_b_f64_vec_len") or
                (
                    al_equal(rt_name, "rt_b_i64_vec_len") or
                    (
                        al_equal(rt_name, "rt_b_f32_vec_len") or
                        (
                            al_equal(rt_name, "rt_b_i32_vec_len") or
                            (
                                al_equal(rt_name, "rt_b_string_find") or
                                (
                                    al_equal(rt_name, "rt_b_i32_vec_ref") or
                                    (
                                        al_equal(rt_name, "rt_b_u8_vec_find") or
                                        (
                                            al_equal(rt_name, "rt_b_map_get_raw") or
                                            (
                                                al_equal(rt_name, "rt_b_map_has_raw") or
                                                (al_equal(rt_name, "rt_arena_exit_mv") or al_equal(rt_name, "rt_w1d_hash_seed"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 17):
            return (
                al_equal(rt_name, "rt_b_char_code_at") or
                (
                    al_equal(rt_name, "rt_b_string_eq_at") or
                    (
                        al_equal(rt_name, "rt_b_bytes_u32_at") or
                        (
                            al_equal(rt_name, "rt_val_to_raw_i64") or
                            (
                                al_equal(rt_name, "rt_f64_from_i64_u") or
                                (al_equal(rt_name, "rt_w1d_in_nursery") or al_equal(rt_name, "rt_ffi_memcpy_raw"))
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 18):
            return (
                al_equal(rt_name, "rt_b_string_length") or
                (
                    al_equal(rt_name, "rt_b_bytes_skip_ws") or
                    (
                        al_equal(rt_name, "rt_arena_unwind_to") or
                        (
                            al_equal(rt_name, "rt_b_recv_deadline") or
                            (al_equal(rt_name, "rt_b_f64_vec_sum_u") or al_equal(rt_name, "rt_b_f64_vec_dot_u"))
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 19):
            return (
                al_equal(rt_name, "rt_b_recv_stash_put") or
                (
                    al_equal(rt_name, "rt_b_shm_ring_close") or
                    (al_equal(rt_name, "rt_w1d_vec_writable") or al_equal(rt_name, "rt_b_map_get_id_sub"))
                )
            )
        elif al_equal(__xar_case_k, 20):
            return (
                al_equal(rt_name, "rt_map_get_str_range") or
                (
                    al_equal(rt_name, "rt_b_map_get_sym_raw") or
                    (
                        al_equal(rt_name, "rt_b_map_has_sym_raw") or
                        (
                            al_equal(rt_name, "rt_b_map_get_str_sub") or
                            (
                                al_equal(rt_name, "rt_b_bytes_find_byte") or
                                (
                                    al_equal(rt_name, "rt_b_recv_stash_take") or
                                    (al_equal(rt_name, "rt_b_shm_ring_attach") or al_equal(rt_name, "rt_sha1_blocks_shani"))
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 22):
            return al_equal(rt_name, "rt_sha256_blocks_shani")
        elif al_equal(__xar_case_k, 24):
            return al_equal(rt_name, "rt_arena_unwind_to_depth")
        elif al_equal(__xar_case_k, 25):
            return al_equal(rt_name, "rt_b_bytes_find_non_ascii")
        elif al_equal(__xar_case_k, 28):
            return al_equal(rt_name, "rt_b_bytes_find_html_special")
        else:
            return None

# Length-bucketed O(1) lookup table for all fixed-arity AArch64 runtime helpers (0, 1, 2, 3, 4, or 7 args; -1 if unknown).
def xa_be_a64_rt_fixed_arity_1(rt_name):
    if al_truthy(xa_word_rt_arity2_p(rt_name)):
        return 2
    elif al_truthy(xa_word_rt_arity1_p(rt_name)):
        return 1
    elif al_truthy(xa_word_rt_arity4_p(rt_name)):
        return 4
    elif al_truthy(xa_word_rt_arity3_p(rt_name)):
        return 3
    elif al_truthy(xa_word_rt_arity5_p(rt_name)):
        return 5
    elif al_truthy(xa_word_rt_arity6_p(rt_name)):
        return 6
    elif al_truthy(xa_word_rt_arity7_p(rt_name)):
        return 7
    elif al_truthy(xa_word_rt_arity8_p(rt_name)):
        return 8
    elif al_truthy(xa_word_rt_arity9_p(rt_name)):
        return 9
    else:
        __xar_case_k = al_len(rt_name)
        if al_equal(__xar_case_k, 6):
            if al_equal(rt_name, "rt_neg"):
                return 1
            elif al_equal(rt_name, "rt_cmp"):
                return 2
            else:
                return -1
        elif al_equal(__xar_case_k, 7):
            if (al_equal(rt_name, "rt_add2") or
                al_equal(rt_name, "rt_b_at") or
                al_equal(rt_name, "rt_b_eq") or
                al_equal(rt_name, "rt_b_ge") or
                al_equal(rt_name, "rt_b_gt") or
                al_equal(rt_name, "rt_b_le") or
                al_equal(rt_name, "rt_b_lt") or
                al_equal(rt_name, "rt_div2") or
                al_equal(rt_name, "rt_mod2") or
                al_equal(rt_name, "rt_mul2") or
                al_equal(rt_name, "rt_sub2")):
                return 2
            else:
                return -1
        elif al_equal(__xar_case_k, 8):
            if (al_equal(rt_name, "rt_alloc") or
                al_equal(rt_name, "rt_b_car") or
                al_equal(rt_name, "rt_b_cdr") or
                al_equal(rt_name, "rt_b_f64") or
                al_equal(rt_name, "rt_b_int") or
                al_equal(rt_name, "rt_b_len") or
                al_equal(rt_name, "rt_b_not") or
                al_equal(rt_name, "rt_b_str") or
                al_equal(rt_name, "rt_b_sym")):
                return 1
            elif (al_equal(rt_name, "rt_b_elt") or
                al_equal(rt_name, "rt_b_nth") or
                al_equal(rt_name, "rt_cmp_i")):
                return 2
            elif al_equal(rt_name, "rt_b_put"):
                return 3
            else:
                return -1
        elif al_equal(__xar_case_k, 9):
            if (al_equal(rt_name, "rt_b_recv") or al_equal(rt_name, "rt_b_self")):
                return 0
            elif (al_equal(rt_name, "rt_b_caar") or
                al_equal(rt_name, "rt_b_cadr") or
                al_equal(rt_name, "rt_b_cdar") or
                al_equal(rt_name, "rt_b_cddr") or
                al_equal(rt_name, "rt_b_f64p") or
                al_equal(rt_name, "rt_b_mapp") or
                al_equal(rt_name, "rt_b_null") or
                al_equal(rt_name, "rt_b_pidp") or
                al_equal(rt_name, "rt_b_vecp")):
                return 1
            elif (al_equal(rt_name, "rt_b_cons") or
                al_equal(rt_name, "rt_b_fxor") or
                al_equal(rt_name, "rt_b_pmap") or
                al_equal(rt_name, "rt_b_send")):
                return 2
            else:
                return -1
        elif al_equal(__xar_case_k, 10):
            if (al_equal(rt_name, "rt_b_force") or
                al_equal(rt_name, "rt_b_pairp") or
                al_equal(rt_name, "rt_f64_box")):
                return 1
            elif (al_equal(rt_name, "rt_b_assoc") or
                al_equal(rt_name, "rt_b_equal") or
                al_equal(rt_name, "rt_b_fx_eq") or
                al_equal(rt_name, "rt_b_fx_ge") or
                al_equal(rt_name, "rt_b_fx_gt") or
                al_equal(rt_name, "rt_b_fx_le") or
                al_equal(rt_name, "rt_b_fx_lt") or
                al_equal(rt_name, "rt_b_fxand") or
                al_equal(rt_name, "rt_b_fxshl") or
                al_equal(rt_name, "rt_b_fxshr") or
                al_equal(rt_name, "rt_b_fxxor") or
                al_equal(rt_name, "rt_b_spawn")):
                return 2
            elif al_equal(rt_name, "rt_b_slice"):
                return 3
            elif al_equal(rt_name, "rt_b_pfold"):
                return 4
            else:
                return -1
        elif al_equal(__xar_case_k, 11):
            if (al_equal(rt_name, "rt_b_future") or
                al_equal(rt_name, "rt_b_length") or
                al_equal(rt_name, "rt_b_sha256") or
                al_equal(rt_name, "rt_b_slicep") or
                al_equal(rt_name, "rt_b_xa_try")):
                return 1
            elif (al_equal(rt_name, "rt_b_f64_eq") or
                al_equal(rt_name, "rt_b_f64_gt") or
                al_equal(rt_name, "rt_b_f64_lt") or
                al_equal(rt_name, "rt_b_fx_add") or
                al_equal(rt_name, "rt_b_fx_div") or
                al_equal(rt_name, "rt_b_fx_mod") or
                al_equal(rt_name, "rt_b_fx_mul") or
                al_equal(rt_name, "rt_b_fx_sub") or
                al_equal(rt_name, "rt_b_member") or
                al_equal(rt_name, "rt_b_num_eq") or
                al_equal(rt_name, "rt_rem_slot")):
                return 2
            elif al_equal(rt_name, "rt_call_clo"):
                return 3
            else:
                return -1
        elif al_equal(__xar_case_k, 12):
            if (al_equal(rt_name, "rt_b_f64_i64") or
                al_equal(rt_name, "rt_b_futurep") or
                al_equal(rt_name, "rt_b_map_len") or
                al_equal(rt_name, "rt_b_monitor") or
                al_equal(rt_name, "rt_b_numberp") or
                al_equal(rt_name, "rt_b_par_run") or
                al_equal(rt_name, "rt_b_reverse") or
                al_equal(rt_name, "rt_b_stringp") or
                al_equal(rt_name, "rt_b_symbolp") or
                al_equal(rt_name, "rt_b_u8_vecp") or
                al_equal(rt_name, "rt_b_vec_len") or
                al_equal(rt_name, "rt_f64_unbox")):
                return 1
            elif (al_equal(rt_name, "rt_b_f64_add") or
                al_equal(rt_name, "rt_b_f64_div") or
                al_equal(rt_name, "rt_b_f64_mul") or
                al_equal(rt_name, "rt_b_f64_sub") or
                al_equal(rt_name, "rt_b_map_del") or
                al_equal(rt_name, "rt_b_map_get") or
                al_equal(rt_name, "rt_b_map_has") or
                al_equal(rt_name, "rt_b_vec_ref") or
                al_equal(rt_name, "rt_vref_f64s") or
                al_equal(rt_name, "rt_vref_i64s") or
                al_equal(rt_name, "rt_add2_fold") or
                al_equal(rt_name, "rt_sub2_fold") or
                al_equal(rt_name, "rt_mul2_fold")):
                return 2
            elif (al_equal(rt_name, "rt_b_map_put") or
                al_equal(rt_name, "rt_b_vec_set") or
                al_equal(rt_name, "rt_slice_chk") or
                al_equal(rt_name, "rt_crc32c_hw")):
                return 3
            elif al_equal(rt_name, "rt_alloc_clo"):
                return 4
            else:
                return -1
        elif al_equal(__xar_case_k, 13):
            if (al_equal(rt_name, "rt_b_cli_args") or
                al_equal(rt_name, "rt_b_make_map") or
                al_equal(rt_name, "rt_b_sys_argv") or
                al_equal(rt_name, "rt_err_u8_rng")):
                return 0
            elif (al_equal(rt_name, "rt_arena_exit") or
                al_equal(rt_name, "rt_b_f32_vecp") or
                al_equal(rt_name, "rt_b_f64_sqrt") or
                al_equal(rt_name, "rt_b_f64_floor") or
                al_equal(rt_name, "rt_b_f64_ceil") or
                al_equal(rt_name, "rt_b_f64_trunc") or
                al_equal(rt_name, "rt_b_f64_vecp") or
                al_equal(rt_name, "rt_b_i32_vecp") or
                al_equal(rt_name, "rt_b_i64_vecp") or
                al_equal(rt_name, "rt_b_map_keys") or
                al_equal(rt_name, "rt_b_sys_stat") or
                al_equal(rt_name, "rt_i64_to_val") or
                al_equal(rt_name, "rt_sb_longjmp") or
                al_equal(rt_name, "rt_u64_to_val") or
                al_equal(rt_name, "rt_val_to_i64")):
                return 1
            elif (al_equal(rt_name, "rt_b_make_pid") or
                al_equal(rt_name, "rt_b_pmap_vec") or
                al_equal(rt_name, "rt_b_slice_eq") or
                al_equal(rt_name, "rt_b_sys_exec") or
                al_equal(rt_name, "rt_equal_bool")):
                return 2
            elif (al_equal(rt_name, "rt_b_map_fold") or al_equal(rt_name, "rt_ryu_format")):
                return 3
            else:
                return -1
        elif al_equal(__xar_case_k, 14):
            if (al_equal(rt_name, "rt_arena_enter") or
                al_equal(rt_name, "rt_b_read_line") or
                al_equal(rt_name, "rt_err_i32_rng")):
                return 0
            elif (al_equal(rt_name, "rt_b_bytes_u32") or
                al_equal(rt_name, "rt_b_bytes_u64") or
                al_equal(rt_name, "rt_b_char_code") or
                al_equal(rt_name, "rt_b_functionp") or
                al_equal(rt_name, "rt_b_mmap_file") or
                al_equal(rt_name, "rt_b_print_str") or
                al_equal(rt_name, "rt_b_proc_wait") or
                al_equal(rt_name, "rt_b_read_file") or
                al_equal(rt_name, "rt_b_slice_len") or
                al_equal(rt_name, "rt_b_sys_lstat") or
                al_equal(rt_name, "rt_b_sys_mkdir")):
                return 1
            elif (al_equal(rt_name, "rt_b_map_merge") or
                al_equal(rt_name, "rt_b_slice_ref") or
                al_equal(rt_name, "rt_cstr_to_num") or
                al_equal(rt_name, "rt_str_append2")):
                return 2
            elif al_equal(rt_name, "rt_b_substring"):
                return 3
            else:
                return -1
        elif al_equal(__xar_case_k, 15):
            if al_equal(rt_name, "rt_b_sys_getcwd"):
                return 0
            elif (al_equal(rt_name, "rt_b_bytes_byte") or
                al_equal(rt_name, "rt_b_f64_to_int") or
                al_equal(rt_name, "rt_b_f64_to_str") or
                al_equal(rt_name, "rt_b_parse_lisp") or
                al_equal(rt_name, "rt_b_proc_spawn") or
                al_equal(rt_name, "rt_b_sys_unlink") or
                al_equal(rt_name, "rt_b_u8_vec_len") or
                al_equal(rt_name, "rt_b_u8_vec_sum") or
                al_equal(rt_name, "rt_b_unix_close") or
                al_equal(rt_name, "rt_f64_box_slow") or
                al_equal(rt_name, "rt_fbip_reverse")):
                return 1
            elif (al_equal(rt_name, "rt_b_proc_write") or
                al_equal(rt_name, "rt_b_string_ref") or
                al_equal(rt_name, "rt_b_sys_rename") or
                al_equal(rt_name, "rt_b_u8_vec_ref") or
                al_equal(rt_name, "rt_b_unix_write") or
                al_equal(rt_name, "rt_b_write_file") or
                al_equal(rt_name, "rt_call_clo_vec")):
                return 2
            elif (al_equal(rt_name, "rt_b_u8_vec_set") or
                al_equal(rt_name, "rt_fbip_map_put") or
                al_equal(rt_name, "rt_fbip_vec_set")):
                return 3
            elif (al_equal(rt_name, "rt_clone_thread") or al_equal(rt_name, "rt_str_range_eq")):
                return 4
            else:
                return -1
        elif al_equal(__xar_case_k, 16):
            if (al_equal(rt_name, "rt_arena_exit_mv") or
                al_equal(rt_name, "rt_b_sys_time_ns") or
                al_equal(rt_name, "rt_ffi_state_get")):
                return 0
            elif (al_equal(rt_name, "rt_b_f32_vec_len") or
                al_equal(rt_name, "rt_b_f32_vec_sum") or
                al_equal(rt_name, "rt_b_f64_vec_len") or
                al_equal(rt_name, "rt_b_f64_vec_sum") or
                al_equal(rt_name, "rt_b_format_sexp") or
                al_equal(rt_name, "rt_b_i32_vec_len") or
                al_equal(rt_name, "rt_b_i32_vec_sum") or
                al_equal(rt_name, "rt_b_i64_vec_len") or
                al_equal(rt_name, "rt_b_i64_vec_sum") or
                al_equal(rt_name, "rt_b_sys_readdir") or
                al_equal(rt_name, "rt_b_unix_accept") or
                al_equal(rt_name, "rt_b_unix_listen") or
                al_equal(rt_name, "rt_ffi_state_set") or
                al_equal(rt_name, "rt_unwind_return")):
                return 1
            elif (al_equal(rt_name, "rt_b_append_file") or
                al_equal(rt_name, "rt_b_f32_vec_add") or
                al_equal(rt_name, "rt_b_f32_vec_dot") or
                al_equal(rt_name, "rt_b_f32_vec_ref") or
                al_equal(rt_name, "rt_b_f64_vec_add") or
                al_equal(rt_name, "rt_b_f64_vec_dot") or
                al_equal(rt_name, "rt_b_f64_vec_mul") or
                al_equal(rt_name, "rt_b_f64_vec_ref") or
                al_equal(rt_name, "rt_b_hmac_sha256") or
                al_equal(rt_name, "rt_b_i32_vec_add") or
                al_equal(rt_name, "rt_b_i32_vec_dot") or
                al_equal(rt_name, "rt_b_i32_vec_ref") or
                al_equal(rt_name, "rt_b_i64_vec_ref") or
                al_equal(rt_name, "rt_b_map_get_raw") or
                al_equal(rt_name, "rt_b_map_has_raw") or
                al_equal(rt_name, "rt_b_node_listen") or
                al_equal(rt_name, "rt_b_string_join") or
                al_equal(rt_name, "rt_b_u8_vec_make")):
                return 2
            elif (al_equal(rt_name, "rt_b_f32_vec_set") or
                al_equal(rt_name, "rt_b_f64_vec_set") or
                al_equal(rt_name, "rt_b_i32_vec_set") or
                al_equal(rt_name, "rt_b_i64_vec_set") or
                al_equal(rt_name, "rt_b_string_find") or
                al_equal(rt_name, "rt_b_u8_vec_find") or
                al_equal(rt_name, "rt_b_xa_jit_call")):
                return 3
            else:
                return -1
        else:
            return xa_be_a64_rt_fixed_arity_1_g2(rt_name)

# Dispatch group 2 of `xa-be-a64-rt-fixed-arity-1` covering the `17` through `28` arms, split out to
# respect the function size cap; it also holds the original fallback.
# local
def xa_be_a64_rt_fixed_arity_1_g2(rt_name):
    __xar_case_k = al_len(rt_name)
    if al_equal(__xar_case_k, 17):
        if (al_equal(rt_name, "rt_b_bytes_concat") or
            al_equal(rt_name, "rt_b_recv_timeout") or
            al_equal(rt_name, "rt_b_sys_readlink") or
            al_equal(rt_name, "rt_b_unix_connect") or
            al_equal(rt_name, "rt_b_write_stdout") or
            al_equal(rt_name, "rt_f64_from_i64_u") or
            al_equal(rt_name, "rt_f64_to_str_raw") or
            al_equal(rt_name, "rt_ffi_handle_new") or
            al_equal(rt_name, "rt_ffi_handle_get") or
            al_equal(rt_name, "rt_val_to_raw_i64")):
            return 1
        elif (al_equal(rt_name, "rt_b_bytes_i64_at") or
            al_equal(rt_name, "rt_b_bytes_u32_at") or
            al_equal(rt_name, "rt_b_bytes_u64_at") or
            al_equal(rt_name, "rt_b_char_code_at") or
            al_equal(rt_name, "rt_b_f32_vec_make") or
            al_equal(rt_name, "rt_b_i32_vec_make") or
            al_equal(rt_name, "rt_b_i64_vec_make") or
            al_equal(rt_name, "rt_ffi_handle_set") or
            al_equal(rt_name, "rt_ffi_handle_put")):
            return 2
        elif (al_equal(rt_name, "rt_b_f64_vec_axpy") or
            al_equal(rt_name, "rt_b_node_connect") or
            al_equal(rt_name, "rt_b_string_eq_at")):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 18):
        if (al_equal(rt_name, "rt_b_print_err_str") or
            al_equal(rt_name, "rt_b_recv_deadline") or
            al_equal(rt_name, "rt_b_recv_mbox_raw") or
            al_equal(rt_name, "rt_b_string_length") or
            al_equal(rt_name, "rt_b_f64_vec_sum_u") or
            al_equal(rt_name, "rt_ffi_handle_free") or
            al_equal(rt_name, "rt_ffi_handle_take")):
            return 1
        elif (al_equal(rt_name, "rt_arena_unwind_to") or
            al_equal(rt_name, "rt_b_bytes_skip_ws") or
            al_equal(rt_name, "rt_b_f32_vec_scale") or
            al_equal(rt_name, "rt_b_f64_vec_scale") or
            al_equal(rt_name, "rt_b_write_elf_raw") or
            al_equal(rt_name, "rt_b_f64_vec_dot_u")):
            return 2
        elif al_equal(rt_name, "rt_b_shm_ring_call"):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 19):
        if (al_equal(rt_name, "rt_b_format_program") or
            al_equal(rt_name, "rt_b_map_from_pairs") or
            al_equal(rt_name, "rt_b_proc_read_line") or
            al_equal(rt_name, "rt_b_recv_stash_put") or
            al_equal(rt_name, "rt_b_shm_ring_close") or
            al_equal(rt_name, "rt_b_unix_read_line")):
            return 1
        elif (al_equal(rt_name, "rt_str_range_to_str") or
            al_equal(rt_name, "rt_str_range_to_sym") or
            al_equal(rt_name, "rt_b_map_get_id_sub")):
            return 3
        elif al_equal(rt_name, "rt_jit_invoke_tramp"):
            return 7
        elif al_equal(rt_name, "rt_b_f64_vec_axpy_u"):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 20):
        if al_equal(rt_name, "rt_b_recv_stash_take"):
            return 0
        elif (al_equal(rt_name, "rt_b_shm_ring_attach") or
            al_equal(rt_name, "rt_b_slice_to_string") or
            al_equal(rt_name, "rt_b_slice_to_symbol") or
            al_equal(rt_name, "rt_b_string_downcase") or
            al_equal(rt_name, "rt_b_f64_vec_scale_u") or
            al_equal(rt_name, "rt_ffi_handle_poison")):
            return 1
        elif (al_equal(rt_name, "rt_b_bytes_scan_atom") or
            al_equal(rt_name, "rt_b_map_get_sym_raw") or
            al_equal(rt_name, "rt_b_map_has_sym_raw") or
            al_equal(rt_name, "rt_ffi_cbytes_to_val")):
            return 2
        elif (al_equal(rt_name, "rt_b_bytes_find_byte") or
            al_equal(rt_name, "rt_b_bytes_patch_u32") or
            al_equal(rt_name, "rt_b_map_get_str_sub") or
            al_equal(rt_name, "rt_ffi_f64_dot_ptr_u") or
            al_equal(rt_name, "rt_sha1_blocks_shani")):
            return 3
        elif al_equal(rt_name, "rt_map_get_str_range"):
            return 4
        else:
            return -1
    elif al_equal(__xar_case_k, 21):
        if al_equal(rt_name, "rt_b_sys_wall_seconds"):
            return 0
        elif (al_equal(rt_name, "rt_b_number_to_string") or
            al_equal(rt_name, "rt_b_string_to_number") or
            al_equal(rt_name, "rt_b_string_to_symbol") or
            al_equal(rt_name, "rt_b_symbol_to_string") or
            al_equal(rt_name, "rt_b_u8_vec_from_list") or
            al_equal(rt_name, "rt_ffi_handle_valid_p")):
            return 1
        elif al_equal(rt_name, "rt_b_bytes_write_file"):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 22):
        if (al_equal(rt_name, "rt_b_f32_vec_from_list") or
            al_equal(rt_name, "rt_b_f64_vec_from_list") or
            al_equal(rt_name, "rt_b_i32_vec_from_list") or
            al_equal(rt_name, "rt_b_i64_vec_from_list")):
            return 1
        elif al_equal(rt_name, "rt_fbip_f64_vec_axpy_u"):
            return 2
        elif al_equal(rt_name, "rt_sha256_blocks_shani"):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 23):
        if al_equal(rt_name, "rt_b_unix_write_bounded"):
            return 3
        elif al_equal(rt_name, "rt_ffi_cmutbytes_to_val"):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 24):
        if al_equal(rt_name, "rt_arena_unwind_to_depth"):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 25):
        if al_equal(rt_name, "rt_b_bytes_find_non_ascii"):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 27):
        if al_equal(rt_name, "rt_b_unix_read_line_bounded"):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 28):
        if al_equal(rt_name, "rt_b_bytes_find_html_special"):
            return 2
        else:
            return -1
    else:
        return -1

# Legacy alias forwarding to O(1) length-bucketed `xa-be-a64-rt-fixed-arity-1`.
def xa_be_a64_rt_fixed_arity_2(rt_name):
    return xa_be_a64_rt_fixed_arity_1(rt_name)

# Build the AArch64 runtime ABI descriptor `(name arity variadic-p gc-p clobbers kind)`.
def xa_be_a64_rt_abi(rt_name):
    var_p = xa_be_a64_rt_variadic_p(rt_name)
    arity = (-1 if al_truthy(var_p) else xa_be_a64_rt_fixed_arity_1(rt_name))
    gc_p = al_bool((not al_truthy(xa_be_a64_rt_nogc_p(rt_name))))
    clobs = xa_be_a64_c_clobbers()
    kind = (sym("variadic") if al_truthy(var_p) else sym("fixed"))
    return [rt_name, arity, var_p, gc_p, clobs, kind]

# Map an AArch64 GPR name (`"x0"`..`"x30"`, `"sp"`) to register number 0..31, or -1.
def xa_be_a64_gpr_id(rname):
    if (not stringp(rname)):
        return -1
    else:
        n = al_len(rname)
        if al_num_eq(n, 2):
            c0 = al_at(rname, 0)
            c1 = al_at(rname, 1)
            if (al_num_eq(c0, 120) and (c1 >= 48) and (c1 <= 57)):
                return al_wrap((c1 - 48))
            elif (al_num_eq(c0, 115) and al_num_eq(c1, 112)):
                return 31
            else:
                return -1
        elif (al_num_eq(n, 3) and al_num_eq(al_at(rname, 0), 120)):
            c1 = al_at(rname, 1)
            c2 = al_at(rname, 2)
            if (al_num_eq(c1, 49) and (c2 >= 48) and (c2 <= 57)):
                return al_wrap((10 + al_wrap((c2 - 48))))
            elif (al_num_eq(c1, 50) and (c2 >= 48) and (c2 <= 57)):
                return al_wrap((20 + al_wrap((c2 - 48))))
            elif (al_num_eq(c1, 51) and al_num_eq(c2, 48)):
                return 30
            else:
                return -1
        else:
            return -1

# Map an AArch64 FP/SIMD register name (`"d0"`..`"d31"`) to register number 0..31, or -1.
def xa_be_a64_fpr_id(rname):
    if (not stringp(rname)):
        return -1
    else:
        n = al_len(rname)
        if (al_num_eq(n, 2) and al_num_eq(al_at(rname, 0), 100)):
            c1 = al_at(rname, 1)
            if ((c1 >= 48) and (c1 <= 57)):
                return al_wrap((c1 - 48))
            else:
                return -1
        elif (al_num_eq(n, 3) and al_num_eq(al_at(rname, 0), 100)):
            c1 = al_at(rname, 1)
            c2 = al_at(rname, 2)
            if (al_num_eq(c1, 49) and (c2 >= 48) and (c2 <= 57)):
                return al_wrap((10 + al_wrap((c2 - 48))))
            elif (al_num_eq(c1, 50) and (c2 >= 48) and (c2 <= 57)):
                return al_wrap((20 + al_wrap((c2 - 48))))
            elif (al_num_eq(c1, 51) and (al_num_eq(c2, 48) or al_num_eq(c2, 49))):
                return al_wrap((30 + al_wrap((c2 - 48))))
            else:
                return -1
        else:
            return -1

# Frame descriptor (28-element vector, indices 0..27):
# (vec 'a64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
#      stage-start saved-roots saved-raw-offs saved-rawsave-offs saved-fpsave-offs
#      raw-off-map tmp0-off tmp1-off tmp2-off tmp3-off total-below vrep-m has-simd live-m
#      prof-fid prof-off alloca-base alloca-map pos-after-prof xloc-map tier2-out-bytes csp-call-sites)
# Frame accessor: whether the prologue writes a GC-scanned slot count at `[x29 - 8]`.
def xa_be_a64_fr_counted_p(fr):
    return al_at(fr, 1)

# Frame accessor: whether the leaf function omits `stp x29, x30` and stack frame allocation.
def xa_be_a64_fr_frameless_p(fr):
    return al_at(fr, 2)

# Frame accessor: number of RA-allocated GC spill slots plus saved callee-root slots.
def xa_be_a64_fr_n_gc_ra(fr):
    return al_at(fr, 3)

# Frame accessor: peak GC-rooted staging slots needed for variadic/closure calls, closures, or arena exits.
def xa_be_a64_fr_max_stage(fr):
    return al_at(fr, 4)

# Frame accessor: total GC-scanned slots below `[x29 - 8]`, padded so `(1 + n-tot)` is even for 16B alignment.
def xa_be_a64_fr_n_tot(fr):
    return al_at(fr, 5)

# Frame accessor: starting GC-slot index of the reusable call/closure staging area.
def xa_be_a64_fr_stage_start(fr):
    return al_at(fr, 6)

# Frame accessor: callee-saved GC-root GPR names (`x19..x22`) preserved by this function.
def xa_be_a64_fr_saved_roots(fr):
    return al_at(fr, 7)

# Frame accessor: `(reg . fp-off)` save offsets for callee-saved root GPRs in uncounted frames.
def xa_be_a64_fr_saved_raw_offs(fr):
    return al_at(fr, 8)

# Frame accessor: `(reg . fp-off)` save offsets for raw callee-saved GPRs (`x23..x25`).
def xa_be_a64_fr_saved_rawsave(fr):
    return al_at(fr, 9)

# Frame accessor: `(reg . fp-off)` save offsets for callee-saved FP registers (`d8..d15`).
def xa_be_a64_fr_saved_fpsave(fr):
    return al_at(fr, 10)

# Frame accessor: map from RA raw/SIMD spill slot index to negative `x29` byte offset.
def xa_be_a64_fr_raw_map(fr):
    return al_at(fr, 11)

# Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp0.
def xa_be_a64_fr_tmp0(fr):
    return al_at(fr, 12)

# Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp1.
def xa_be_a64_fr_tmp1(fr):
    return al_at(fr, 13)

# Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp2.
def xa_be_a64_fr_tmp2(fr):
    return al_at(fr, 14)

# Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp3.
def xa_be_a64_fr_tmp3(fr):
    return al_at(fr, 15)

# Frame accessor: total 16B-aligned bytes subtracted from `sp` below saved `(x29, x30)`.
def xa_be_a64_fr_tot_below(fr):
    return al_at(fr, 16)

# Frame accessor: map from vreg id to normalized representation (`"val"`, `"f64"`, `"simd"`, etc.).
def xa_be_a64_fr_vrep_m(fr):
    return al_at(fr, 17)

# Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte Q-register saves/moves.
def xa_be_a64_fr_has_simd(fr):
    return al_at(fr, 18)

# Frame accessor: lookup set of live vreg ids used to elide stores to dead parameters/destinations.
def xa_be_a64_fr_live_m(fr):
    return al_at(fr, 19)

# Frame accessor: profiler function id from `(prof-fid N)`, or nil when unprofiled.
def xa_be_a64_fr_prof_fid(fr):
    return al_at(fr, 20)

# Frame accessor: negative `x29` offset of the 8-byte `CNTVCT_EL0` entry timestamp slot.
def xa_be_a64_fr_prof_off(fr):
    return al_at(fr, 21)

# Frame accessor: lowest negative `x29` offset anchoring `l.alloca` raw stack buffers.
def xa_be_a64_fr_alloca_base(fr):
    return al_at(fr, 22)

# Frame accessor: map from `l.alloca` destination vreg name to offset relative to `alloca-base`.
def xa_be_a64_fr_alloca_map(fr):
    return al_at(fr, 23)

# Frame accessor: byte offset below `x29` immediately after spills and optional profiler slot.
def xa_be_a64_fr_pos_after_prof(fr):
    return al_at(fr, 24)

# Frame accessor: pre-resolved `vname -> xloc` operand map built once per function.
def xa_be_a64_fr_xloc_map(fr):
    return al_at(fr, 25)

# Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
# frame trimming never shrinks it.
def xa_be_a64_fr_tier2_out_bytes(fr):
    if (al_len(fr) > 26):
        return al_at(fr, 26)
    else:
        return 0

# Frame accessor: the cold-safepoint call sites `((ins . saves) ...)` of xa-be-a64-csp-call-sites (nil for hand-built
# frames, which hold no cold-safepoint call).
def xa_be_a64_fr_csp_call_sites(fr):
    if (al_len(fr) > 27):
        return al_at(fr, 27)
    else:
        return None

# Test whether an AIR attribute list has a truthy flag (bare attribute or `(key val)`).
def xa_be_a64_attr_flag_p(attrs, key):
    h = xa_air_v_get_attr(attrs, key)
    if (h is None):
        return xa_air_v_has_attr_p(attrs, key)
    else:
        return al_bool((not (tail(h) is None)))

# Validate that all switch arms have fixnum-sized integer keys and compute their `[min, max]` range.
def xa_be_a64_switch_jtbl_scan(arms, mn, mx, n):
    if (arms is None):
        return [n, mn, mx]
    else:
        key = xa_air_v_op_arg1(head(arms))
        if ((not numberp(key)) or f64p(key) or (not al_truthy(xa_be_a64_fixnum_fits(key)))):
            return None
        else:
            nmn = (key if ((mn is None) or (key < mn)) else mn)
            nmx = (key if ((mx is None) or (key > mx)) else mx)
            return xa_be_a64_switch_jtbl_scan(tail(arms), nmn, nmx, al_wrap((n + 1)))

# Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead).
def xa_be_a64_switch_jtbl_info_fn(air_fn, args, valtbl):
    return xa_be_leaf_nojt_jinfo(xa_be_leaf_nojt_p(air_fn), xa_be_a64_switch_jtbl_info(args, valtbl))

# Check if a switch qualifies for dense jump-table dispatch (>=4 integer arms, span <= 256, dense)
# and return its jump-table metadata.
def xa_be_a64_switch_jtbl_info(args, valtbl):
    if (not pairp(args)):
        return None
    else:
        op_scrut = head(args)
        sty = xa_air_v_op_type(op_scrut, valtbl)
        scrut_val_p = xa_air_v_type_is_p(sty, "val")
        rev_rest = reverse(tail(args))
        def_bref = head(rev_rest)
        arms = reverse(tail(rev_rest))
        sc = xa_be_a64_switch_jtbl_scan(arms, None, None, 0)
        if (sc is None):
            return None
        else:
            n = nth(0, sc)
            mn = nth(1, sc)
            mx = nth(2, sc)
            span = ((mx - mn) + 1)
            if ((n >= 4) and (span > 0) and (span <= 256) and (span <= (al_wrap((2 * n)) + 8))):
                return [op_scrut, scrut_val_p, mn, span, arms, def_bref]
            else:
                return None

# Find the maximum raw spill slot index across allocated vregs and mark which indices are 16B SIMD slots.
def xa_be_a64_scan_raw_slots(vregs, i, n, loc_map, simd_m, max_idx):
    if (i >= n):
        return cons(simd_m, max_idx)
    else:
        vr = al_vec_ref(vregs, i)
        vid = xa_air_ra_vreg_id(vr)
        rep = xa_air_ra_vreg_rep(vr)
        loc = xa_be_a64_ra_loc(loc_map, vid)
        if ((not (loc is None)) and al_truthy(xa_air_ra_raw_slot_p(loc))):
            sidx = nth(1, loc)
            nmax = (sidx if (sidx > max_idx) else max_idx)
            nsm = (map_put(simd_m, sidx, True) if al_equal(rep, "simd") else simd_m)
            return xa_be_a64_scan_raw_slots(vregs, al_wrap((i + 1)), n, loc_map, nsm, nmax)
        else:
            return xa_be_a64_scan_raw_slots(vregs, al_wrap((i + 1)), n, loc_map, simd_m, max_idx)

# Detect whether any MIR vreg has `"simd"` representation so FPR moves preserve all 128 bits.
def xa_be_a64_vregs_has_simd_p(vregs, i, n):
    if (i >= n):
        return None
    elif al_equal(xa_air_ra_vreg_rep(al_vec_ref(vregs, i)), "simd"):
        return True
    else:
        return xa_be_a64_vregs_has_simd_p(vregs, al_wrap((i + 1)), n)

# Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots.
def xa_be_a64_split_raw_slots(i: int, max_idx: int, simd_m, s16_acc: XaBeA64I64List, s8_acc: XaBeA64I64List) -> tuple[XaBeA64I64List, XaBeA64I64List]:
    if (i > max_idx):
        return cons(reverse(s16_acc), reverse(s8_acc))
    elif (i in simd_m):
        return xa_be_a64_split_raw_slots(al_wrap((i + 1)), max_idx, simd_m, cons(i, s16_acc), s8_acc)
    else:
        return xa_be_a64_split_raw_slots(al_wrap((i + 1)), max_idx, simd_m, s16_acc, cons(i, s8_acc))

# Assign 16-byte-aligned negative `x29` offsets to SIMD spill slots.
def xa_be_a64_map_16b_slots(slots: XaBeA64I64List, base_pos: int, m: XaBeA64SlotMap) -> XaBeA64SlotMap:
    if (slots is None):
        return m
    else:
        npos = al_wrap((base_pos + 16))
        return xa_be_a64_map_16b_slots(tail(slots), npos, map_put(m, head(slots), al_wrap((0 - npos))))

# Assign 8-byte negative `x29` offsets to scalar raw spill slots.
def xa_be_a64_map_8b_slots(slots: XaBeA64I64List, base_pos: int, m: XaBeA64SlotMap) -> XaBeA64SlotMap:
    if (slots is None):
        return m
    else:
        npos = al_wrap((base_pos + 8))
        return xa_be_a64_map_8b_slots(tail(slots), npos, map_put(m, head(slots), al_wrap((0 - npos))))

# Extract callee-saved GC-root register names from RA's `saved-roots` descriptor list.
def xa_be_a64_extract_root_regs(saved_roots, acc: XaBeA64StrList) -> XaBeA64StrList:
    if (saved_roots is None):
        return reverse(acc)
    else:
        it = head(saved_roots)
        r = (tail(it) if pairp(it) else it)
        return xa_be_a64_extract_root_regs(tail(saved_roots), cons(r, acc))

# Assign 8-byte negative `x29` save offsets to a list of callee-saved register names.
def xa_be_a64_map_saved_regs(regs: XaBeA64StrList, base_pos: int, acc: XaBeA64RegOffList) -> XaBeA64RegOffList:
    if (regs is None):
        return reverse(acc)
    else:
        npos = al_wrap((base_pos + 8))
        return xa_be_a64_map_saved_regs(tail(regs), npos, cons(cons(head(regs), al_wrap((0 - npos))), acc))

# Count GPR versus FP/SIMD function parameters.
def xa_be_a64_count_params_kinds(params, gcnt: int, fcnt: int) -> XaBeA64I64Pair:
    if (params is None):
        return cons(gcnt, fcnt)
    else:
        pty = xa_air_v_param_type(head(params))
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (pty is None) else pty)))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return xa_be_a64_count_params_kinds(tail(params), gcnt, al_wrap((fcnt + 1)))
        else:
            return xa_be_a64_count_params_kinds(tail(params), al_wrap((gcnt + 1)), fcnt)

# Count GPR versus FP/SIMD arguments to detect register-ABI overflow (>8 GPR or >8 FPR).
def xa_be_a64_count_args_kinds(args, gcnt: int, fcnt: int, valtbl) -> XaBeA64I64Pair:
    if (args is None):
        return cons(gcnt, fcnt)
    else:
        oty = xa_air_v_op_type(head(args), valtbl)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (oty is None) else oty)))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return xa_be_a64_count_args_kinds(tail(args), gcnt, al_wrap((fcnt + 1)), valtbl)
        else:
            return xa_be_a64_count_args_kinds(tail(args), al_wrap((gcnt + 1)), fcnt, valtbl)

# Scan all blocks and terminators to determine if the function makes any call (disqualifying frameless leaves).
def xa_be_a64_fn_has_any_call_p(blks, i, n):
    if (i >= n):
        return None
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        term = xa_air_blk_term(blk)
        tm_op = ("" if (term is None) else str(xa_air_term_op(term)))
        if (al_truthy(xa_be_a64_insts_have_call_p(insts, 0, ni)) or
            al_equal(tm_op, "tailcall.clo") or
            al_equal(tm_op, "tailcall.rt") or
            al_equal(tm_op, "h.catch-ret") or
            (al_equal(tm_op, "trap") and
                pairp(xa_air_term_args(term)) and
                al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(term)))), "user"))):
            return True
        else:
            return xa_be_a64_fn_has_any_call_p(blks, al_wrap((i + 1)), n)

# Check whether a block contains any `call.ext.raw` instruction.
def xa_be_a64_blk_has_raw_ext_p(insts, i, n):
    if (i >= n):
        return None
    elif al_equal(str(xa_air_inst_op(xa_air_v_inst_at(insts, i))), "call.ext.raw"):
        return True
    else:
        return xa_be_a64_blk_has_raw_ext_p(insts, al_wrap((i + 1)), n)

# Check whether any block in `blks` contains `call.ext.raw`.
def xa_be_a64_blks_have_raw_ext_p(blks, i, n):
    if (i >= n):
        return None
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i))
        if al_truthy(xa_be_a64_blk_has_raw_ext_p(insts, 0, xa_air_v_ninsts(insts))):
            return True
        else:
            return xa_be_a64_blks_have_raw_ext_p(blks, al_wrap((i + 1)), n)

# Return true when `air-fn` runs without an Alien TC (`no-tc` attr or `noguard` + `call.ext.raw`),
# so `ret` must never touch `[x28 + 224]`.
def xa_be_a64_fn_no_tc_p(air_fn):
    fattrs = xa_air_fn_attrs(air_fn)
    return al_or(
        xa_air_v_has_attr_p(fattrs, "no-tc"),
        lambda: (
            (
                lambda blks:
                    xa_be_a64_blks_have_raw_ext_p(blks, 0, xa_air_v_nblks(blks))
            )(xa_air_fn_blocks(air_fn))
            if al_truthy(xa_air_v_has_attr_p(fattrs, "noguard"))
            else None
        )
    )

# Check whether a block contains any call, allocation, write barrier, arena, catch, or memset op.
def xa_be_a64_insts_have_call_p(insts, i, n):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call") or
            al_equal(op, "call.u") or
            al_equal(op, "call.clo") or
            al_equal(op, "call.rt") or
            al_equal(op, "call.ext") or
            al_equal(op, "call.ext.raw") or
            al_equal(op, "h.mv.call") or
            al_equal(op, "l.alloc") or
            al_equal(op, "l.alloc.fill") or
            al_equal(op, "l.store.wb") or
            al_equal(op, "h.arena.enter") or
            al_equal(op, "h.arena.exit") or
            al_equal(op, "h.catch.enter") or
            al_equal(op, "l.memset") or
            (al_equal(op, "h.clo.new") and (xa_list_len(args) > 1))):
            return True
        else:
            return xa_be_a64_insts_have_call_p(insts, al_wrap((i + 1)), n)

# Compute peak GC-rooted staging slots required by one instruction across a safepoint.
def xa_be_a64_inst_stage_need(ins):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    if (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")):
        return xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
    elif al_equal(op, "call.rt"):
        rt_name = xa_air_v_callee_name(args)
        if (stringp(rt_name) and al_truthy(xa_be_a64_rt_variadic_p(rt_name))):
            return xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
        else:
            return 0
    elif al_equal(op, "h.arena.exit"):
        if (xa_list_len(dsts) > 1):
            return xa_list_len(args)
        else:
            return 0
    elif (al_equal(op, "h.clo.new") and (xa_list_len(args) > 1)):
        return xa_list_len(args)
    elif al_equal(op, "l.alloc.fill"):
        return 1
    else:
        return 0

# Compute GC-rooted staging slots required by `tailcall.clo`, variadic `tailcall.rt`, or user `trap`.
def xa_be_a64_term_stage_need(term):
    if (term is None):
        return 0
    else:
        op = str(xa_air_term_op(term))
        args = xa_air_term_args(term)
        if al_equal(op, "tailcall.clo"):
            return xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
        elif al_equal(op, "tailcall.rt"):
            rt_name = xa_air_v_callee_name(args)
            if (stringp(rt_name) and al_truthy(xa_be_a64_rt_variadic_p(rt_name))):
                return xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
            else:
                return 0
        elif al_equal(op, "trap"):
            if (pairp(args) and al_equal(str(xa_air_v_op_arg1(head(args))), "user")):
                return xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
            else:
                return 0
        else:
            return 0

# Compute the maximum staging slot requirement across a block's instructions.
def xa_be_a64_blk_max_stage(insts, i, n, mx):
    if (i >= n):
        return mx
    else:
        need = xa_be_a64_inst_stage_need(xa_air_v_inst_at(insts, i))
        return xa_be_a64_blk_max_stage(insts, al_wrap((i + 1)), n, xa_be_a64_max2(mx, need))

# Compute the peak GC-rooted staging slot count across all blocks and terminators of a function.
def xa_be_a64_fn_max_stage(blks, i, n, mx):
    if (i >= n):
        return mx
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        m1 = xa_be_a64_blk_max_stage(insts, 0, xa_air_v_ninsts(insts), mx)
        m2 = xa_be_a64_term_stage_need(xa_air_blk_term(blk))
        return xa_be_a64_fn_max_stage(blks, al_wrap((i + 1)), n, xa_be_a64_max2(m1, m2))

# Check whether a resolved parallel-copy move list references frame-relative scratch slots.
def xa_be_a64_movs_need_tmp_p(movs):
    if (movs is None):
        return None
    elif al_truthy((
        lambda d, s:
            (
                (
                    pairp(d) and
                    (
                        al_eq(head(d), sym("scratch-slot")) or
                        (
                            al_eq(head(d), sym("fp-tmp")) or
                            (
                                al_eq(head(d), sym("fp-tmp2")) or
                                (al_eq(head(d), sym("simd-tmp")) or al_eq(head(d), sym("simd-tmp2")))
                            )
                        )
                    )
                ) or
                (
                    pairp(s) and
                    (
                        al_eq(head(s), sym("scratch-slot")) or
                        (
                            al_eq(head(s), sym("fp-tmp")) or
                            (
                                al_eq(head(s), sym("fp-tmp2")) or
                                (al_eq(head(s), sym("simd-tmp")) or al_eq(head(s), sym("simd-tmp2")))
                            )
                        )
                    )
                )
            )
    )(nth(1, head(movs)), nth(2, head(movs)))):
        return True
    else:
        return xa_be_a64_movs_need_tmp_p(tail(movs))

# Check whether any RA parallel copy in the function requires frame scratch slots.
def xa_be_a64_parcopies_need_tmp_p(pcs):
    if (pcs is None):
        return None
    elif al_truthy(xa_be_a64_movs_need_tmp_p(nth(2, head(pcs)))):
        return True
    else:
        return xa_be_a64_parcopies_need_tmp_p(tail(pcs))

# Detect terminators (>8 GPR / >=2 FP tailcalls, jump-table switches, MV ret) that may need `x29` scratch slots.
def xa_be_a64_term_may_use_tmp_p(tm, valtbl, nojt):
    if (tm is None):
        return None
    else:
        op = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        return al_or(
            (
                (
                    (
                        lambda kc:
                            (al_bool((head(kc) > 8)) or al_bool((tail(kc) >= 2)))
                    )(xa_be_a64_count_args_kinds(tail(args), 0, 0, valtbl))
                    if pairp(args)
                    else None
                )
                if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt"))
                else None
            ),
            lambda: (
                (
                    al_equal(op, "switch") and
                    (
                        pairp(args) and
                        (
                            al_bool((not al_eq(xa_air_v_op_tag(head(args)), sym("var")))) or
                            al_bool((not (xa_be_leaf_nojt_jinfo(nojt, xa_be_a64_switch_jtbl_info(args, valtbl)) is None)))
                        )
                    )
                ) or
                (al_equal(op, "ret") and al_bool((xa_list_len(args) > 1)))
            )
        )

# Check whether any block terminator in a function may require frame scratch slots (nojt: a `leaf-nojt` fn).
def xa_be_a64_fn_uses_tmp_p(blks, i, n, valtbl, nojt):
    if (i >= n):
        return None
    else:
        blk = xa_air_v_blk_at(blks, i)
        if al_truthy(xa_be_a64_term_may_use_tmp_p(xa_air_blk_term(blk), valtbl, nojt)):
            return True
        else:
            return xa_be_a64_fn_uses_tmp_p(blks, al_wrap((i + 1)), n, valtbl, nojt)

# Build a lookup set of vreg ids with valid live-interval starts (filtering unused params/defs).
def xa_be_a64_live_vids_map(ivs, m):
    if (ivs is None):
        return m
    else:
        iv = head(ivs)
        s = xa_air_ra_iv_start(iv)
        return xa_be_a64_live_vids_map(tail(ivs), (map_put(m, xa_air_ra_iv_vid(iv), True) if (s >= 0) else m))

# Single-pass scan for `(list max-stage has-call has-sw has-fp)` over all A64 blocks/instructions.
def xa_be_a64_scan_blk_frame(insts, i, n, mx, hc, hfp):
    if (i >= n):
        return [mx, hc, hfp]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_be_a64_op_str(xa_air_inst_op(ins))
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        if al_num_eq(c0, 108):
            c2 = (al_at(op, 2) if (al_len(op) > 2) else 0)
            if (al_num_eq(c2, 97) and al_equal(op, "l.alloc")):
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, True, hfp)
            elif (al_num_eq(c2, 97) and al_equal(op, "l.alloc.fill")):
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_a64_max2(mx, 1), True, hfp)
            elif ((al_num_eq(c2, 115) and al_equal(op, "l.store.wb")) or
                (al_num_eq(c2, 109) and al_equal(op, "l.memset"))):
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, True, hfp)
            elif (al_num_eq(c2, 102) and al_equal(op, "l.fp.get")):
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, hc, True)
            else:
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, hc, hfp)
        elif al_num_eq(c0, 99):
            if (al_equal(op, "call") or
                al_equal(op, "call.u") or
                al_equal(op, "call.ext") or
                al_equal(op, "call.ext.raw")):
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, True, hfp)
            elif al_equal(op, "call.clo"):
                need = xa_be_a64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(ins)) - 1)))
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_a64_max2(mx, need), True, hfp)
            elif al_equal(op, "call.rt"):
                args = xa_air_inst_args(ins)
                rt_name = xa_air_v_callee_name(args)
                need = (
                    xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
                    if (stringp(rt_name) and al_truthy(xa_be_a64_rt_variadic_p(rt_name)))
                    else 0
                )
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_a64_max2(mx, need), True, hfp)
            else:
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, hc, hfp)
        elif al_num_eq(c0, 104):
            if al_equal(op, "h.mv.call"):
                need = xa_be_a64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(ins)) - 1)))
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_a64_max2(mx, need), True, hfp)
            elif al_equal(op, "h.arena.exit"):
                need = (xa_list_len(xa_air_inst_args(ins)) if (xa_list_len(xa_air_inst_dsts(ins)) > 1) else 0)
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_a64_max2(mx, need), True, hfp)
            elif al_equal(op, "h.clo.new"):
                na = xa_list_len(xa_air_inst_args(ins))
                if (na > 1):
                    return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_a64_max2(mx, na), True, hfp)
                else:
                    return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, hc, hfp)
            elif (al_equal(op, "h.arena.enter") or al_equal(op, "h.catch.enter")):
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, True, hfp)
            else:
                return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, hc, hfp)
        else:
            return xa_be_a64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, hc, hfp)

# Scan all blocks for peak staging slots, call presence, switch presence, and `l.fp.get` usage in one pass.
def xa_be_a64_scan_fn_frame(blks, i, n, mx, hc, hsw, hfp):
    if (i >= n):
        return [mx, hc, hsw, hfp]
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        r1 = xa_be_a64_scan_blk_frame(insts, 0, xa_air_v_ninsts(insts), mx, hc, hfp)
        mx1 = nth(0, r1)
        hc1 = nth(1, r1)
        hfp1 = nth(2, r1)
        term = xa_air_blk_term(blk)
        if (term is None):
            return xa_be_a64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, hc1, hsw, hfp1)
        else:
            tm_op = xa_be_a64_op_str(xa_air_term_op(term))
            if (al_equal(tm_op, "tailcall.clo") or al_equal(tm_op, "tailcall.rt")):
                tneed = xa_be_a64_term_stage_need(term)
                return xa_be_a64_scan_fn_frame(blks, al_wrap((i + 1)), n, xa_be_a64_max2(mx1, tneed), True, hsw, hfp1)
            elif al_equal(tm_op, "trap"):
                targs = xa_air_term_args(term)
                user_p = (pairp(targs) and al_equal(xa_be_a64_op_str(xa_air_v_op_arg1(head(targs))), "user"))
                tneed = (xa_be_a64_max2(0, al_wrap((xa_list_len(targs) - 1))) if al_truthy(user_p) else 0)
                return xa_be_a64_scan_fn_frame(blks, al_wrap((i + 1)), n, xa_be_a64_max2(mx1, tneed), (hc1 if al_truthy(hc1) else user_p), hsw, hfp1)
            elif al_equal(tm_op, "h.catch-ret"):
                return xa_be_a64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, True, hsw, hfp1)
            elif al_equal(tm_op, "switch"):
                return xa_be_a64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, hc1, True, hfp1)
            else:
                return xa_be_a64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, hc1, hsw, hfp1)

# Read a vreg's allocated location from the dense RA result, or a legacy fixture map.
def xa_be_a64_ra_loc(locs, vid):
    if vecp(locs):
        if (vid is None):
            return None
        else:
            return al_vec_ref(locs, vid)
    else:
        return locs.get(vid)

# Resolve static locations once in vreg order, including nil for unallocated registers.
# local
def xa_be_a64_build_xlocs(vregs, i, n, locs, fr, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        vr = al_vec_ref(vregs, i)
        loc = xa_be_a64_ra_loc(locs, xa_air_ra_vreg_id(vr))
        xloc = (
            None
            if (loc is None)
            else xa_be_a64_resolve_loc_typed(loc, al_equal(xa_air_ra_vreg_rep(vr), "simd"), fr)
        )
        return xa_be_a64_build_xlocs(vregs, al_wrap((i + 1)), n, locs, fr, cons(xloc, acc))

# Compute the complete 16B-aligned AArch64 stack frame layout using a precomputed `(max-stage has-call has-sw has-fp)` scan.
def xa_be_a64_build_frame_with_scan(air_fn, mfn, ra_res, vrep_m, fscan, force_frame_p):
    blks = xa_air_fn_blocks(air_fn)
    nb = xa_air_v_nblks(blks)
    vregs = xa_air_ra_mfn_vregs(mfn)
    nv = al_len(vregs)
    loc_map = al_or(xa_air_ra_res_loc_vec(ra_res), lambda: xa_air_ra_res_loc_map(ra_res))
    ra_counted = xa_air_ra_res_counted_p(ra_res)
    ra_ngc = xa_air_ra_res_n_gc_slots(ra_res)
    fscan1 = (xa_be_a64_scan_fn_frame(blks, 0, nb, 0, None, None, None) if (fscan is None) else fscan)
    max_stage = nth(0, fscan1)
    has_call = nth(1, fscan1)
    has_simd = xa_be_a64_vregs_has_simd_p(vregs, 0, nv)
    live_m = xa_be_a64_live_vids_map(xa_air_ra_ivinfo_ivs(xa_air_ra_res_ivinfo(ra_res)), {})
    saved_roots = xa_be_a64_extract_root_regs(xa_air_ra_res_saved_roots(ra_res), None)
    saved_rawsave = xa_air_ra_res_saved_rawsave(ra_res)
    saved_fpsave = xa_air_ra_res_saved_fpsave(ra_res)
    k_roots = xa_list_len(saved_roots)
    eff_counted = (ra_counted if al_truthy(ra_counted) else al_bool((max_stage > 0)))
    eff_ngc_ra = ((ra_ngc if al_truthy(ra_counted) else k_roots) if al_truthy(eff_counted) else 0)
    n_tot0 = (al_wrap((eff_ngc_ra + max_stage)) if al_truthy(eff_counted) else 0)
    n_tot = (
        al_wrap((n_tot0 + 1))
        if (al_truthy(eff_counted) and al_num_eq((al_wrap((1 + n_tot0)) % 2), 1))
        else n_tot0
    )
    stage_start = eff_ngc_ra
    rscan = xa_be_a64_scan_raw_slots(vregs, 0, nv, loc_map, {}, -1)
    simd_m = head(rscan)
    max_raw_idx = xa_be_a64_plan_max_raw(xa_air_ra_res_save_plan(ra_res), tail(rscan))
    has_raw = al_bool((max_raw_idx >= 0))
    prof_h = xa_air_v_get_attr(xa_air_fn_attrs(air_fn), "prof-fid")
    prof_fid = (tail(prof_h) if ((not (prof_h is None)) and numberp(tail(prof_h))) else None)
    alloca_scan = xa_air_ra_scan_allocas(air_fn)
    total_alloca_bytes = head(alloca_scan)
    alloca_offs_map = tail(alloca_scan)
    has_alloca = al_bool((total_alloca_bytes > 0))
    isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "isr")
    t2_out = xa_be_a64_tier2_out_bytes(air_fn)
    can_frameless_base = (
        al_bool((not al_truthy(force_frame_p))) and
        (
            al_bool(al_num_eq(t2_out, 0)) and
            (
                al_bool((not al_truthy(xa_be_a64_tier2_in_p(air_fn)))) and
                (
                    al_bool((not al_truthy(eff_counted))) and
                    (
                        al_bool((not al_truthy(isr_p))) and
                        (
                            al_bool((not al_truthy(has_call))) and
                            (
                                al_bool((not al_truthy(has_simd))) and
                                (
                                    al_bool((saved_roots is None)) and
                                    (
                                        al_bool((saved_rawsave is None)) and
                                        (
                                            al_bool((saved_fpsave is None)) and
                                            (
                                                al_bool((not al_truthy(has_raw))) and
                                                (al_bool((prof_fid is None)) and al_bool((not al_truthy(has_alloca))))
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
    frameless_p = (
        (
            al_bool((not al_truthy(xa_be_a64_parcopies_need_tmp_p(xa_air_ra_res_parcopies(ra_res))))) and
            al_bool((not al_truthy(xa_be_a64_fn_uses_tmp_p(blks, 0, nb, xa_air_fn_valtbl(air_fn), xa_be_leaf_nojt_p(air_fn)))))
        )
        if al_truthy(can_frameless_base)
        else None
    )
    rsplit = (
        xa_be_a64_split_raw_slots(0, max_raw_idx, simd_m, None, None)
        if al_truthy(has_raw)
        else cons(None, None)
    )
    s16 = head(rsplit)
    s8 = tail(rsplit)
    n16 = xa_list_len(s16)
    n8 = xa_list_len(s8)
    top_used = al_wrap((8 * al_wrap((1 + n_tot))))
    pos_after_16 = (
        (lambda first16: al_wrap((first16 + al_wrap((16 * n16)))))(xa_be_a64_align_up(top_used, 16))
        if (n16 > 0)
        else top_used
    )
    rmap0 = (xa_be_a64_map_16b_slots(s16, xa_be_a64_align_up(top_used, 16), {}) if (n16 > 0) else {})
    saved_raw_regs = (None if al_truthy(eff_counted) else (xa_append_fast(
        saved_roots,
        [
            "x16",
            "x17",
            "x1",
            "x2",
            "x3",
            "x4",
            "x5",
            "x6",
            "x7",
            "x8",
            "x9",
            "x10",
            "x11",
            "x12",
            "x13",
            "x14",
            "x15"
        ]
    ) if al_truthy(isr_p) else saved_roots))
    saved_raw_offs = xa_be_a64_map_saved_regs(saved_raw_regs, pos_after_16, None)
    pos_after_rr = al_wrap((pos_after_16 + al_wrap((8 * xa_list_len(saved_raw_regs)))))
    saved_rawsave_offs = xa_be_a64_map_saved_regs(saved_rawsave, pos_after_rr, None)
    pos_after_rs = al_wrap((pos_after_rr + al_wrap((8 * xa_list_len(saved_rawsave)))))
    saved_fpsave_offs = xa_be_a64_map_saved_regs(saved_fpsave, pos_after_rs, None)
    pos_after_fs = al_wrap((pos_after_rs + al_wrap((8 * xa_list_len(saved_fpsave)))))
    rmap1 = xa_be_a64_map_8b_slots(s8, pos_after_fs, rmap0)
    pos_after_8 = al_wrap((pos_after_fs + al_wrap((8 * n8))))
    prof_off = (0 if (prof_fid is None) else al_wrap((0 - al_wrap((pos_after_8 + 8)))))
    pos_after_prof = (pos_after_8 if (prof_fid is None) else al_wrap((pos_after_8 + 8)))
    tmp_base = xa_be_a64_align_up(pos_after_prof, 16)
    tmp0_off = al_wrap((0 - al_wrap((tmp_base + 16))))
    tmp1_off = al_wrap((0 - al_wrap((tmp_base + 32))))
    tmp2_off = al_wrap((0 - al_wrap((tmp_base + 48))))
    tmp3_off = al_wrap((0 - al_wrap((tmp_base + 64))))
    alloca_start_pos = xa_be_a64_align_up(al_wrap((tmp_base + 64)), 16)
    alloca_end_pos = xa_be_a64_align_up(al_wrap((alloca_start_pos + total_alloca_bytes)), 16)
    alloca_base_fp_off = (al_wrap((0 - alloca_end_pos)) if al_truthy(has_alloca) else 0)
    total_below = (0 if al_truthy(frameless_p) else (al_wrap((alloca_end_pos + t2_out)) if al_truthy(has_alloca) else al_wrap((xa_be_a64_align_up(al_wrap((tmp_base + 64)), 16) + t2_out))))
    fr = [
        sym("a64-frame"),
        eff_counted,
        frameless_p,
        eff_ngc_ra,
        max_stage,
        n_tot,
        stage_start,
        saved_roots,
        saved_raw_offs,
        saved_rawsave_offs,
        saved_fpsave_offs,
        rmap1,
        tmp0_off,
        tmp1_off,
        tmp2_off,
        tmp3_off,
        total_below,
        vrep_m,
        has_simd,
        live_m,
        prof_fid,
        prof_off,
        alloca_base_fp_off,
        alloca_offs_map,
        pos_after_prof,
        None,
        t2_out,
        xa_be_a64_csp_call_sites(air_fn, ra_res)
    ]
    return map_put(fr, 25, xa_be_a64_build_xlocs(vregs, 0, nv, loc_map, fr, None))

# Compute the complete 16B-aligned AArch64 stack frame layout: counted GC area, callee-saved
# roots/raw/FP regs, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area.
def xa_be_a64_build_frame_opts(air_fn, mfn, ra_res, vrep_m, force_frame_p):
    return xa_be_a64_build_frame_with_scan(air_fn, mfn, ra_res, vrep_m, None, force_frame_p)

# Build an AArch64 frame descriptor allowing optimistic frameless leaf emission.
def xa_be_a64_build_frame(air_fn, mfn, ra_res, vrep_m):
    return xa_be_a64_build_frame_opts(air_fn, mfn, ra_res, vrep_m, None)

# Convert an RA location (reg name, gc-slot, raw/simd-slot, scratch/tmp) into a concrete AArch64 operand.
def xa_be_a64_resolve_loc_typed(loc, simd_p, fr):
    if stringp(loc):
        gid = xa_be_a64_gpr_id(loc)
        if (gid >= 0):
            return cons(sym("gpr"), gid)
        else:
            fid = xa_be_a64_fpr_id(loc)
            if (fid >= 0):
                return cons(sym("fpr"), fid)
            else:
                raise RuntimeError(("Unknown A64 register: " + loc))
    elif pairp(loc):
        tag = head(loc)
        if al_eq(tag, sym("gc-slot")):
            return cons(sym("mem"), al_wrap((-16 - al_wrap((8 * nth(1, loc))))))
        elif al_eq(tag, sym("raw-slot")):
            off = xa_be_a64_fr_raw_map(fr).get(nth(1, loc))
            if (off is None):
                raise RuntimeError(("Missing raw-slot offset: " + str(nth(1, loc))))
            else:
                return cons((sym("mem-simd") if al_truthy(simd_p) else sym("mem")), off)
        elif al_eq(tag, sym("simd-slot")):
            off = xa_be_a64_fr_raw_map(fr).get(nth(1, loc))
            if (off is None):
                raise RuntimeError(("Missing simd-slot offset: " + str(nth(1, loc))))
            else:
                return cons(sym("mem-simd"), off)
        elif al_eq(tag, sym("scratch-slot")):
            return cons(sym("mem"), xa_be_a64_fr_tmp0(fr))
        elif al_eq(tag, sym("fp-tmp")):
            return cons(sym("mem-16tmp"), xa_be_a64_fr_tmp0(fr))
        elif al_eq(tag, sym("fp-tmp2")):
            return cons(sym("mem-16tmp"), xa_be_a64_fr_tmp1(fr))
        elif al_eq(tag, sym("simd-tmp")):
            return cons(sym("mem-simd"), xa_be_a64_fr_tmp0(fr))
        elif al_eq(tag, sym("simd-tmp2")):
            return cons(sym("mem-simd"), xa_be_a64_fr_tmp1(fr))
        else:
            raise RuntimeError(("Unsupported A64 loc: " + format_sexp(loc)))
    else:
        raise RuntimeError(("Invalid A64 loc: " + format_sexp(loc)))

# Resolve an RA location to a non-SIMD concrete AArch64 operand.
def xa_be_a64_resolve_loc(loc, fr):
    return xa_be_a64_resolve_loc_typed(loc, None, fr)

# Compute the `x29` byte offset for counted GC slot `s`: `-16 - 8*s` (below `[x29 - 8]` slot count).
def xa_be_a64_gc_slot_off(s):
    return al_wrap((-16 - al_wrap((8 * s))))

# Compute the `x29` byte offset for reusable GC staging slot `idx`.
def xa_be_a64_stage_slot_off(fr, idx):
    return xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(fr) + idx)))

# Return the lowest `x29` offset of a reverse-staged argv array so `[argv + 8*j]` increases with `j`.
def xa_be_a64_stage_argv_off(fr, argc):
    return xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(fr) + al_wrap((argc - 1)))))

# State threaded through codegen: (list acc cold-acc cmod)
# Prepend one AArch64 IR instruction onto the hot code accumulator.
def xa_be_a64_emit(ins, st):
    return cons(cons(ins, head(st)), tail(st))

# Prepend one AArch64 IR instruction onto the out-of-line cold code accumulator.
def xa_be_a64_emit_cold(ins, st):
    t1 = tail(st)
    return cons(head(st), cons(cons(ins, head(t1)), tail(t1)))

# Allocate a fresh numeric/local code label from `cmod` while preserving codegen accumulators.
def xa_be_a64_new_lbl(pfx, st):
    t1 = tail(st)
    lp = xa_cmod_label(pfx, head(tail(t1)))
    return cons(head(lp), cons(head(st), cons(head(t1), cons(tail(lp), None))))

# Allocate a unique parallel-safe static data label carrying the module's object prefix.
def xa_be_a64_new_data_lbl(pfx, st):
    t1 = tail(st)
    lp = xa_cmod_next_id(head(tail(t1)))
    cm1 = tail(lp)
    return cons(xa_obj_sym(pfx, head(lp), cm1), cons(head(st), cons(head(t1), cons(cm1, None))))

# Emit a 64-bit immediate load into `reg` directly onto codegen state.
def xa_be_a64_emit_imm64(reg, val, st):
    return cons(xa_be_a64_emit_imm64_onto(reg, val, head(st)), tail(st))

# Emit `rd = rn + off` directly onto codegen state.
def xa_be_a64_emit_add_off(rd, rn, off, tmp, st):
    return cons(xa_be_a64_emit_add_off_onto(rd, rn, off, tmp, head(st)), tail(st))

# Emit a typed load from `[rn + off]` directly onto codegen state.
def xa_be_a64_emit_load_off(wk, rt, rn, off, tmp_hint, st):
    return cons(xa_be_a64_emit_load_off_onto(wk, rt, rn, off, tmp_hint, head(st)), tail(st))

# Emit a typed store to `[rn + off]` directly onto codegen state.
def xa_be_a64_emit_store_off(wk, rt, rn, off, tmp_hint, st):
    return cons(xa_be_a64_emit_store_off_onto(wk, rt, rn, off, tmp_hint, head(st)), tail(st))

# Emit a logical bitmask operation (immediate or materialized via `tmp`) onto codegen state.
def xa_be_a64_emit_bitm(bm_op, rr_op, rd, rn, val, tmp, st):
    return cons(xa_be_a64_emit_bitm_op_onto(bm_op, rr_op, rd, rn, val, tmp, head(st)), tail(st))

# Extract the GPR number (0..30) from a resolved operand, or -1 if memory/FPR.
def xa_be_a64_op_gpr_id(xloc):
    if (pairp(xloc) and al_eq(head(xloc), sym("gpr"))):
        return tail(xloc)
    else:
        return -1

# Extract the FPR/SIMD register number (0..31) from a resolved operand, or -1 if memory/GPR.
def xa_be_a64_op_fpr_id(xloc):
    if (pairp(xloc) and al_eq(head(xloc), sym("fpr"))):
        return tail(xloc)
    else:
        return -1

# Return the first candidate register id not in the forbidden list (defaulting to x8).
def xa_be_a64_pick_temp_loop(cands: XaBeA64I64List, forbid: XaBeA64I64List) -> int:
    if (cands is None):
        return 8
    elif al_truthy(xa_be_a64_in_list_p(head(cands), forbid)):
        return xa_be_a64_pick_temp_loop(tail(cands), forbid)
    else:
        return head(cands)

# Scratch temps from caller-saved x8..x15, x0..x7 (never x16/x17/x18/x26..x31)
def xa_be_a64_pick_gpr_temp(forbid: XaBeA64I64List) -> int:
    return xa_be_a64_pick_temp_loop([11, 12, 13, 14, 15, 8, 9, 10, 0, 1, 2, 3, 4, 5, 6, 7], forbid)

# Pick a temporary caller-saved FPR outside the forbidden list (preferring d29..d22, never d30/d31).
def xa_be_a64_pick_fpr_temp(forbid: XaBeA64I64List) -> int:
    return xa_be_a64_pick_temp_loop([29, 28, 27, 26, 25, 24, 23, 22, 0, 1, 2, 3, 4, 5], forbid)

# Load a resolved GPR, any `x29`-relative slot (8 bytes, the low lane of a 16-byte `mem-simd`/`mem-16tmp` slot such as
# a parcopy FP cycle temp), or FPR operand into GPR `reg`; a dead (nil) location is a no-op, anything else fails closed.
def xa_be_a64_load_gpr(xloc, reg, st):
    tag = head(xloc)
    val = tail(xloc)
    if al_eq(tag, sym("gpr")):
        if al_num_eq(val, reg):
            return st
        else:
            return xa_be_a64_emit([sym("mov-rr"), reg, val], st)
    elif (al_eq(tag, sym("mem")) or al_eq(tag, sym("mem-simd")) or al_eq(tag, sym("mem-16tmp"))):
        return xa_be_a64_emit_load_off(sym("x"), reg, 29, val, (16 if al_num_eq(reg, 17) else 17), st)
    elif al_eq(tag, sym("fpr")):
        return xa_be_a64_emit([sym("fmov-xd"), reg, val], st)
    elif (tag is None):
        return st
    else:
        raise RuntimeError(("a64: GPR load from unsupported location " + format_sexp(xloc)))

# Store GPR `reg` into a resolved GPR, any `x29`-relative slot (8 bytes, including `mem-simd`/`mem-16tmp`), or FPR,
# preserving `x16` via a temporary stack push if storing `x17` to a deep frame offset; nil is a no-op, else fail closed.
def xa_be_a64_store_gpr(xloc, reg, st):
    tag = head(xloc)
    val = tail(xloc)
    if al_eq(tag, sym("gpr")):
        if al_num_eq(val, reg):
            return st
        else:
            return xa_be_a64_emit([sym("mov-rr"), val, reg], st)
    elif (al_eq(tag, sym("mem")) or al_eq(tag, sym("mem-simd")) or al_eq(tag, sym("mem-16tmp"))):
        if (al_num_eq(reg, 17) and (not al_truthy(xa_be_a64_off_direct_p(val, 8)))):
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_1)
            __th_3 = xa_be_a64_emit([sym("str-x"), 16, 31, 0], __th_2)
            __th_4 = xa_be_a64_emit_add_off(16, 29, val, 16, __th_3)
            __th_5 = xa_be_a64_emit([sym("str-x"), 17, 16, 0], __th_4)
            __th_6 = xa_be_a64_emit([sym("ldr-x"), 16, 31, 0], __th_5)
            return xa_be_a64_emit([sym("add-i"), 31, 31, 16], __th_6)
        else:
            return xa_be_a64_emit_store_off(sym("x"), reg, 29, val, (16 if al_num_eq(reg, 17) else 17), st)
    elif al_eq(tag, sym("fpr")):
        return xa_be_a64_emit([sym("fmov-dx"), val, reg], st)
    elif (tag is None):
        return st
    else:
        raise RuntimeError(("a64: GPR store to unsupported location " + format_sexp(xloc)))

# Load a resolved operand into FPR `freg`; FPR->FPR copies keep all 128 bits (`v-mov`) when SIMD is active. A dead
# (nil) location is a no-op and any unknown location fails closed.
def xa_be_a64_load_fpr(xloc, freg, fr, st):
    tag = head(xloc)
    val = tail(xloc)
    if al_eq(tag, sym("fpr")):
        if al_num_eq(val, freg):
            return st
        elif al_truthy(xa_be_a64_fr_has_simd(fr)):
            return xa_be_a64_emit([sym("v-mov"), freg, val], st)
        else:
            return xa_be_a64_emit([sym("fmov-dd"), freg, val], st)
    elif al_eq(tag, sym("mem")):
        return xa_be_a64_emit_load_off(sym("d"), freg, 29, val, 17, st)
    elif (al_eq(tag, sym("mem-simd")) or al_eq(tag, sym("mem-16tmp"))):
        return xa_be_a64_emit_load_off(sym("q"), freg, 29, val, 17, st)
    elif al_eq(tag, sym("gpr")):
        return xa_be_a64_emit([sym("fmov-dx"), freg, val], st)
    elif (tag is None):
        return st
    else:
        raise RuntimeError(("a64: FPR load from unsupported location " + format_sexp(xloc)))

# Save an FPR to `[base + off]` using 16B `str-q`/`stur-q` when SIMD is active, else 8B `str-d`/`stur-d`.
def xa_be_a64_fpr_save_st(fr, base, off, freg, st):
    return xa_be_a64_emit_store_off((sym("q") if al_truthy(xa_be_a64_fr_has_simd(fr)) else sym("d")), freg, base, off, 17, st)

# Restore an FPR from `[base + off]` using 16B `ldr-q`/`ldur-q` when SIMD is active, else 8B `ldr-d`/`ldur-d`.
def xa_be_a64_fpr_rest_st(fr, freg, base, off, st):
    return xa_be_a64_emit_load_off((sym("q") if al_truthy(xa_be_a64_fr_has_simd(fr)) else sym("d")), freg, base, off, 17, st)

# Store FPR `freg` into a resolved destination, preserving full 128-bit lanes when SIMD is active. A dead (nil)
# location is a no-op and any unknown location fails closed.
def xa_be_a64_store_fpr(xloc, freg, fr, st):
    tag = head(xloc)
    val = tail(xloc)
    if al_eq(tag, sym("fpr")):
        if al_num_eq(val, freg):
            return st
        elif al_truthy(xa_be_a64_fr_has_simd(fr)):
            return xa_be_a64_emit([sym("v-mov"), val, freg], st)
        else:
            return xa_be_a64_emit([sym("fmov-dd"), val, freg], st)
    elif al_eq(tag, sym("mem")):
        return xa_be_a64_emit_store_off(sym("d"), freg, 29, val, 17, st)
    elif (al_eq(tag, sym("mem-simd")) or al_eq(tag, sym("mem-16tmp"))):
        return xa_be_a64_emit_store_off(sym("q"), freg, 29, val, 17, st)
    elif al_eq(tag, sym("gpr")):
        return xa_be_a64_emit([sym("fmov-xd"), val, freg], st)
    elif (tag is None):
        return st
    else:
        raise RuntimeError(("a64: FPR store to unsupported location " + format_sexp(xloc)))

# Never clobbers x16 (parcopy cycle temp)!
# Emit a move between any two resolved AArch64 locations (routing mem-to-mem via x17 or q30)
# while strictly preserving parcopy cycle temporary `x16`.
def xa_be_a64_mov_xloc(dst_xloc, src_xloc, fr, st):
    if al_equal(dst_xloc, src_xloc):
        return st
    else:
        dt = head(dst_xloc)
        dv = tail(dst_xloc)
        s_t = head(src_xloc)
        sv = tail(src_xloc)
        if al_eq(dt, sym("gpr")):
            return xa_be_a64_load_gpr(src_xloc, dv, st)
        elif al_eq(s_t, sym("gpr")):
            return xa_be_a64_store_gpr(dst_xloc, sv, st)
        elif al_eq(dt, sym("fpr")):
            return xa_be_a64_load_fpr(src_xloc, dv, fr, st)
        elif al_eq(s_t, sym("fpr")):
            return xa_be_a64_store_fpr(dst_xloc, sv, fr, st)
        elif ((al_eq(dt, sym("mem-simd")) or al_eq(dt, sym("mem-16tmp"))) and
            (al_eq(s_t, sym("mem-simd")) or al_eq(s_t, sym("mem-16tmp")))):
            if (al_truthy(xa_be_a64_off_direct_p(sv, 16)) and al_truthy(xa_be_a64_off_direct_p(dv, 16))):
                __th_1 = st
                __th_2 = xa_be_a64_emit_load_off(sym("q"), 30, 29, sv, 17, __th_1)
                return xa_be_a64_emit_store_off(sym("q"), 30, 29, dv, 17, __th_2)
            else:
                __th_1 = st
                __th_2 = xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_1)
                __th_3 = xa_be_a64_emit([sym("str-x"), 16, 31, 0], __th_2)
                __th_4 = xa_be_a64_emit_load_off(sym("q"), 30, 29, sv, 17, __th_3)
                __th_5 = xa_be_a64_emit_store_off(sym("q"), 30, 29, dv, 17, __th_4)
                __th_6 = xa_be_a64_emit([sym("ldr-x"), 16, 31, 0], __th_5)
                return xa_be_a64_emit([sym("add-i"), 31, 31, 16], __th_6)
        else:
            st1 = xa_be_a64_emit_load_off(sym("x"), 17, 29, sv, 17, st)
            if al_truthy(xa_be_a64_off_direct_p(dv, 8)):
                return xa_be_a64_emit_store_off(sym("x"), 17, 29, dv, 17, st1)
            else:
                __th_1 = st1
                __th_2 = xa_be_a64_emit([sym("sub-i"), 31, 31, 16], __th_1)
                __th_3 = xa_be_a64_emit([sym("str-x"), 16, 31, 0], __th_2)
                __th_4 = xa_be_a64_emit_add_off(16, 29, dv, 16, __th_3)
                __th_5 = xa_be_a64_emit([sym("str-x"), 17, 16, 0], __th_4)
                __th_6 = xa_be_a64_emit([sym("ldr-x"), 16, 31, 0], __th_5)
                return xa_be_a64_emit([sym("add-i"), 31, 31, 16], __th_6)

# Fast O(1) resolver for 0- and 1-move parallel copies, delegating 2+ moves to `xa-air-ra-resolve-parcopy`.
def xa_be_a64_resolve_parcopy_fast(pairs):
    if (pairs is None):
        return None
    elif (tail(pairs) is None):
        p = head(pairs)
        if al_equal(head(p), tail(p)):
            return None
        else:
            return [[sym("mov"), head(p), tail(p)]]
    else:
        return xa_air_ra_resolve_parcopy(pairs, "x16")

# Lower a cycle-free RA parallel-copy move list into AArch64 instructions.
def xa_be_a64_emit_parcopy_movs(movs, fr, st):
    if (movs is None):
        return st
    else:
        m = head(movs)
        dloc = xa_be_a64_resolve_loc(nth(1, m), fr)
        sloc = xa_be_a64_resolve_loc(nth(2, m), fr)
        return xa_be_a64_emit_parcopy_movs(tail(movs), fr, xa_be_a64_mov_xloc(dloc, sloc, fr, st))

# Emit an 8B-aligned immutable f64 heap box (header 4312 + bits) in `.data` and load its tag-5 pointer.
def xa_be_a64_emit_static_f64_box(bits, reg, st):
    lp = xa_be_a64_new_data_lbl("xba_df64_", st)
    lbl = head(lp)
    st1 = tail(lp)
    __th_1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_cmod_emit_data([46, bits], __th_4))(xa_cmod_emit_data([46, 4312], __th_3))
                    )(xa_cmod_emit_data([0, lbl], __th_2))
            )(xa_cmod_emit_data([50], __th_1))
    )(nth(2, st1))
    __th_2 = [nth(0, st1), nth(1, st1), __th_1]
    return xa_be_a64_emit([sym("adr-lbl-add"), reg, lbl, 5], __th_2)

# Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
# 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
def xa_be_a64_emit_raw_str_data(lbl, payload, cm):
    n = al_len(payload)
    __th_1 = cm
    __th_2 = xa_cmod_emit_data([50], __th_1)
    __th_3 = xa_cmod_emit_data([0, lbl], __th_2)
    __th_4 = xa_cmod_emit_data([48, payload], __th_3)
    return xa_cmod_emit_data([49, (xa_be_a64_align_up((n + 1), 8) - n)], __th_4)

# Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-a64-load-const-reg and laid
# out by the AArch64 data pipeline from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
def xa_be_a64_raw_str_align_ok_p(n):
    if (n < 0):
        return True
    else:
        dm = xa_sb_put("rs", ["raw", al_sub("0123456789abcdefghijklmnopqrstuvwxyz", 0, n)], {})
        st = xa_be_a64_load_const_reg([sym("imm-data"), "rs"], 0, None, dm, [None, None, xa_cmod_new()])
        forms = xa_be_a64_x86data_to_a64_loop(reverse(xa_cmod_xcmdata(nth(2, st))), None)
        lay = xa_be_a64_layout_loop(forms, 3, 0, None, {})
        li = nth(1, forms)
        if (al_eq(head(li), sym("lbl")) and
            al_num_eq(xa_be_a64_lookup_lbl(nth(1, li), tail(lay), None), 8) and
            al_num_eq(head(lay), (8 + xa_be_a64_align_up((n + 1), 8)))):
            return xa_be_a64_raw_str_align_ok_p((n - 1))
        else:
            return None

# Self-test helper: an xa-rt-data-bclo static closure record, converted and laid out like AArch64 .data from an odd
# offset, must self-align to 8 (its tagged value is address + 4) and span exactly 40 bytes.
def xa_be_a64_bclo_align_ok_p():
    lay = xa_be_a64_layout_loop(
        xa_be_a64_x86data_to_a64_loop(reverse(xa_rt_data_bclo("c", "f", 1, None)), None),
        3,
        0,
        None,
        {}
    )
    return (
        al_bool(al_num_eq(xa_be_a64_lookup_lbl("c", tail(lay), None), 8)) and
        al_bool(al_num_eq(head(lay), 48))
    )

# Pack a list of bytes little-endian into 64-bit data words in the module data section.
def xa_be_a64_emit_byte_list_data(xs, cm):
    if (xs is None):
        return cm
    else:
        b0 = (head(xs) & 255)
        r1 = tail(xs)
        b1 = ((head(r1) & 255) if pairp(r1) else 0)
        r2 = (tail(r1) if pairp(r1) else None)
        b2 = ((head(r2) & 255) if pairp(r2) else 0)
        r3 = (tail(r2) if pairp(r2) else None)
        b3 = ((head(r3) & 255) if pairp(r3) else 0)
        r4 = (tail(r3) if pairp(r3) else None)
        b4 = ((head(r4) & 255) if pairp(r4) else 0)
        r5 = (tail(r4) if pairp(r4) else None)
        b5 = ((head(r5) & 255) if pairp(r5) else 0)
        r6 = (tail(r5) if pairp(r5) else None)
        b6 = ((head(r6) & 255) if pairp(r6) else 0)
        r7 = (tail(r6) if pairp(r6) else None)
        b7 = ((head(r7) & 255) if pairp(r7) else 0)
        rest = (tail(r7) if pairp(r7) else None)
        lo32 = (b0 + ((b1 * 256) + ((b2 * 65536) + (b3 * 16777216))))
        hi32 = (b4 + ((b5 * 256) + ((b6 * 65536) + (b7 * 16777216))))
        qw = xa_be_a64_u64_to_i64((lo32 + (hi32 * 4294967296)))
        return xa_be_a64_emit_byte_list_data(rest, xa_cmod_emit_data([46, qw], cm))

# Emit a sequence of 64-bit integer words into the module data section.
def xa_be_a64_emit_i64_list_data(xs, cm):
    if (xs is None):
        return cm
    else:
        return xa_be_a64_emit_i64_list_data(tail(xs), xa_cmod_emit_data([46, head(xs)], cm))

# Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section.
def xa_be_a64_emit_i32_list_data(xs, cm):
    if (xs is None):
        return cm
    else:
        w0 = ((head(xs) + 4294967296) % 4294967296)
        w1 = (((head(tail(xs)) + 4294967296) % 4294967296) if pairp(tail(xs)) else 0)
        rest = (tail(tail(xs)) if pairp(tail(xs)) else None)
        qw = xa_be_a64_u64_to_i64((w0 + (w1 * 4294967296)))
        return xa_be_a64_emit_i32_list_data(rest, xa_cmod_emit_data([46, qw], cm))

# Load constant operand into GPR `reg` (reg != x17 if cmod load/adr needed)
def xa_be_a64_load_const_reg(op, reg, box_int_p, data_map, st):
    tag = xa_air_v_op_tag(op)
    a1 = xa_air_v_op_arg1(op)
    if al_eq(tag, sym("imm-nil")):
        return xa_be_a64_emit([sym("movz"), reg, 7, 0], st)
    elif al_eq(tag, sym("imm-t")):
        return xa_be_a64_emit([sym("adr-ldr-x"), reg, "rt_val_t"], st)
    elif al_eq(tag, sym("imm-i")):
        if al_truthy(box_int_p):
            if al_truthy(xa_be_a64_fixnum_fits(a1)):
                return xa_be_a64_emit_imm64(reg, (a1 * 8), st)
            else:
                pair = xa_cmod_intern_big(number_to_string(a1), nth(2, st))
                lbl = xa_obj_sym("xbig_", head(pair), tail(pair))
                st1 = [nth(0, st), nth(1, st), tail(pair)]
                return xa_be_a64_emit([sym("adr-ldr-x"), reg, lbl], st1)
        else:
            return xa_be_a64_emit_imm64(reg, a1, st)
    elif al_eq(tag, sym("imm-sym")):
        low = string_downcase(a1)
        if al_equal(low, "t"):
            return xa_be_a64_emit([sym("adr-ldr-x"), reg, "rt_val_t"], st)
        else:
            pair = xa_cmod_intern_sym(low, nth(2, st))
            lbl = xa_obj_sym("xsym_", head(pair), tail(pair))
            st1 = [nth(0, st), nth(1, st), tail(pair)]
            return xa_be_a64_emit([sym("adr-ldr-x"), reg, lbl], st1)
    elif al_eq(tag, sym("imm-str")):
        if al_num_eq(al_len(a1), 0):
            return xa_be_a64_emit([sym("adr-ldr-x"), reg, "rt_val_empty_str"], st)
        else:
            pair = xa_cmod_intern_str(a1, nth(2, st))
            lbl = xa_obj_sym("xstr_", head(pair), tail(pair))
            st1 = [nth(0, st), nth(1, st), tail(pair)]
            return xa_be_a64_emit([sym("adr-lbl-add"), reg, lbl, 2], st1)
    elif al_eq(tag, sym("imm-f")):
        spbits = xa_be_a64_float_special_bits(a1)
        if (not (spbits is None)):
            if al_truthy(box_int_p):
                return xa_be_a64_emit_static_f64_box(spbits, reg, st)
            else:
                return xa_be_a64_emit_imm64(reg, spbits, st)
        elif al_truthy(xa_air_hex_imm_p(a1)):
            hbits = xa_be_a64_parse_hex_i64(a1)
            if al_truthy(box_int_p):
                return xa_be_a64_emit_static_f64_box(hbits, reg, st)
            else:
                return xa_be_a64_emit_imm64(reg, hbits, st)
        else:
            bits = xa_be_a64_f64_to_bits(f64(a1))
            if al_truthy(box_int_p):
                return xa_be_a64_emit_static_f64_box(bits, reg, st)
            else:
                return xa_be_a64_emit_imm64(reg, bits, st)
    elif al_eq(tag, sym("imm-data")):
        entry = (None if (data_map is None) else data_map.get(a1))
        if (entry is None):
            return xa_be_a64_emit([sym("movz"), reg, 7, 0], st)
        else:
            kind = nth(0, entry)
            payload = nth(1, entry)
            if al_equal(kind, "string"):
                return xa_be_a64_load_const_reg([sym("imm-str"), payload], reg, box_int_p, data_map, st)
            elif al_equal(kind, "bytes"):
                if stringp(payload):
                    return xa_be_a64_load_const_reg([sym("imm-str"), payload], reg, box_int_p, data_map, st)
                else:
                    lp = xa_be_a64_new_data_lbl("xba_db_", st)
                    lbl = head(lp)
                    st1 = tail(lp)
                    bs = xa_be_a64_vec_to_list(payload)
                    n = xa_list_len(bs)
                    aligned = xa_be_a64_align_up((17 + n), 8)
                    hdr = (16 + (aligned * 256))
                    cm0 = (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            (
                                                lambda __th_4:
                                                    (lambda __th_5: xa_be_a64_emit_byte_list_data(bs, __th_5))(xa_cmod_emit_data([46, n], __th_4))
                                            )(xa_cmod_emit_data([46, hdr], __th_3))
                                    )(xa_cmod_emit_data([0, lbl], __th_2))
                            )(xa_cmod_emit_data([50], __th_1))
                    )(nth(2, st1))
                    cm1 = (xa_cmod_emit_data([46, 0], cm0) if al_num_eq((n % 8), 0) else cm0)
                    return xa_be_a64_emit([sym("adr-lbl-add"), reg, lbl, 2], [nth(0, st1), nth(1, st1), cm1])
            elif al_equal(kind, "raw"):
                if numberp(payload):
                    return xa_be_a64_emit_imm64(reg, payload, st)
                elif stringp(payload):
                    lp = xa_be_a64_new_data_lbl("xba_dr_", st)
                    lbl = head(lp)
                    st1 = tail(lp)
                    cm1 = xa_be_a64_emit_raw_str_data(lbl, payload, nth(2, st1))
                    return xa_be_a64_emit([sym("adr-lbl"), reg, lbl], [nth(0, st1), nth(1, st1), cm1])
                elif (pairp(payload) or vecp(payload)):
                    lp = xa_be_a64_new_data_lbl("xba_dr_", st)
                    lbl = head(lp)
                    st1 = tail(lp)
                    bs = xa_be_a64_vec_to_list(payload)
                    cm1 = xa_be_a64_emit_byte_list_data(bs, xa_cmod_emit_data([0, lbl], xa_cmod_emit_data([50], nth(2, st1))))
                    return xa_be_a64_emit([sym("adr-lbl"), reg, lbl], [nth(0, st1), nth(1, st1), cm1])
                else:
                    return xa_be_a64_emit([sym("movz"), reg, 0, 0], st)
            elif al_equal(kind, "symbol"):
                return xa_be_a64_load_const_reg([sym("imm-sym"), str(payload)], reg, box_int_p, data_map, st)
            elif al_equal(kind, "bigint"):
                dec = (payload if stringp(payload) else number_to_string(payload))
                pair = xa_cmod_intern_big(dec, nth(2, st))
                lbl = xa_obj_sym("xbig_", head(pair), tail(pair))
                st1 = [nth(0, st), nth(1, st), tail(pair)]
                return xa_be_a64_emit([sym("adr-ldr-x"), reg, lbl], st1)
            elif al_equal(kind, "f64"):
                s = (f64_to_str(payload) if f64p(payload) else str(payload))
                if (al_truthy(box_int_p) and f64p(payload) and (xa_be_a64_float_special_bits(s) is None)):
                    pair = xa_be_a64_data_quote(kind, a1, payload, nth(2, st))
                    lbl = xa_obj_sym("xq_", head(pair), tail(pair))
                    st1 = [nth(0, st), nth(1, st), tail(pair)]
                    return xa_be_a64_emit([sym("adr-ldr-x"), reg, lbl], st1)
                else:
                    return xa_be_a64_load_const_reg([sym("imm-f"), s], reg, box_int_p, data_map, st)
            elif (al_equal(kind, "u8-vec") or al_equal(kind, "i32-vec") or al_equal(kind, "i64-vec")):
                lp = xa_be_a64_new_data_lbl("xba_dtv_", st)
                lbl = head(lp)
                st1 = tail(lp)
                xs = (None if (payload is None) else xa_be_a64_vec_to_list(payload))
                n = xa_list_len(xs)
                knum = (248 if al_equal(kind, "u8-vec") else (184 if al_equal(kind, "i32-vec") else 136))
                eb = (1 if al_equal(kind, "u8-vec") else (4 if al_equal(kind, "i32-vec") else 8))
                aligned = xa_be_a64_align_up((16 + (n * eb)), 8)
                hdr = (knum + (aligned * 256))
                cm1 = (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (
                                    lambda __th_3:
                                        (lambda __th_4: xa_cmod_emit_data([46, n], __th_4))(xa_cmod_emit_data([46, hdr], __th_3))
                                )(xa_cmod_emit_data([0, lbl], __th_2))
                        )(xa_cmod_emit_data([50], __th_1))
                )(nth(2, st1))
                __th_1 = (xa_be_a64_emit_byte_list_data(xs, cm1) if al_equal(kind, "u8-vec") else (xa_be_a64_emit_i32_list_data(xs, cm1) if al_equal(kind, "i32-vec") else xa_be_a64_emit_i64_list_data(xs, cm1)))
                __th_2 = [nth(0, st1), nth(1, st1), __th_1]
                return xa_be_a64_emit([sym("adr-lbl-add"), reg, lbl, 5], __th_2)
            elif (al_equal(kind, "pair") or al_equal(kind, "vec") or al_equal(kind, "map")):
                cm = nth(2, st)
                pair = xa_be_a64_data_quote(kind, a1, payload, cm)
                lbl = xa_obj_sym("xq_", head(pair), tail(pair))
                st1 = [nth(0, st), nth(1, st), tail(pair)]
                return xa_be_a64_emit([sym("adr-ldr-x"), reg, lbl], st1)
            else:
                return xa_be_a64_emit([sym("movz"), reg, 7, 0], st)
    else:
        return xa_be_a64_emit([sym("movz"), reg, 7, 0], st)

# Look up an AIR vreg's concrete AArch64 operand by id, preserving missing-vreg diagnostics.
def xa_be_a64_vreg_loc(vname, loc_map, vmap, fr):
    vid = xa_air_ra_vmap_get(vmap, vname)
    if (vid is None):
        raise RuntimeError(("Unknown AIR vreg: " + vname))
    else:
        tbl = al_at(fr, 25)
        xloc = (al_vec_ref(tbl, vid) if vecp(tbl) else tbl.get(vname))
        if (not (xloc is None)):
            return xloc
        else:
            loc = xa_be_a64_ra_loc(loc_map, vid)
            if (loc is None):
                raise RuntimeError(("Unallocated AIR vreg: " + vname))
            else:
                return xa_be_a64_resolve_loc_typed(loc, al_equal(xa_air_ra_vrep_get(xa_be_a64_fr_vrep_m(fr), vid), "simd"), fr)

# Load either a vreg or a constant AIR operand into target GPR `reg`.
def xa_be_a64_load_op_gpr(op, reg, loc_map, vmap, fr, box_int_p, data_map, st):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_be_a64_load_gpr(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr), reg, st)
    else:
        return xa_be_a64_load_const_reg(op, reg, box_int_p, data_map, st)

# Load a vreg or constant AIR operand into FPR `freg`; f64 immediates take the shortest `movi`/`fmov #imm`/pool form and
# other constants are staged through `tmp-gpr` (see `xa-be-a64-load-const-fpr`).
def xa_be_a64_load_op_fpr_with_tmp(op, freg, tmp_gpr, loc_map, vmap, fr, data_map, st):
    tag = xa_air_v_op_tag(op)
    if al_eq(tag, sym("var")):
        return xa_be_a64_load_fpr(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr), freg, fr, st)
    else:
        return xa_be_a64_load_const_fpr(op, freg, tmp_gpr, data_map, st)

# Load a vreg or constant AIR operand into FPR `freg` using default scratch `x16`.
def xa_be_a64_load_op_fpr(op, freg, loc_map, vmap, fr, data_map, st):
    return xa_be_a64_load_op_fpr_with_tmp(op, freg, 16, loc_map, vmap, fr, data_map, st)

# Materialize a constant AIR operand into a GPR or memory destination (routing mem stores through `x16`).
def xa_be_a64_store_const_xloc(dst_xloc, op, box_int_p, data_map, st):
    if al_eq(head(dst_xloc), sym("gpr")):
        return xa_be_a64_load_const_reg(op, tail(dst_xloc), box_int_p, data_map, st)
    else:
        __th_1 = st
        __th_2 = xa_be_a64_load_const_reg(op, 16, box_int_p, data_map, __th_1)
        return xa_be_a64_store_gpr(dst_xloc, 16, __th_2)

# Move any AIR operand (vreg or constant) into any resolved AArch64 destination.
def xa_be_a64_move_op_to_xloc(dst_xloc, op, loc_map, vmap, fr, box_int_p, data_map, st):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        sloc = xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
        return xa_be_a64_mov_xloc(dst_xloc, sloc, fr, st)
    elif al_eq(head(dst_xloc), sym("fpr")):
        return xa_be_a64_load_op_fpr(op, tail(dst_xloc), loc_map, vmap, fr, data_map, st)
    else:
        return xa_be_a64_store_const_xloc(dst_xloc, op, box_int_p, data_map, st)

# Classify an AIR-L opcode's fixed AArch64 input register constraint family (0 none, 1 memcpy/memset, 2 l.sys).
def xa_be_a64_mir_use_kind(opstr):
    n = al_len(opstr)
    if ((n < 5) or (not al_num_eq(al_at(opstr, 0), 108))):
        return 0
    else:
        __xar_case_k = al_at(opstr, 2)
        if al_equal(__xar_case_k, 109):
            if (al_equal(opstr, "l.memcpy") or al_equal(opstr, "l.memset")):
                return 1
            else:
                return 0
        elif al_equal(__xar_case_k, 115):
            if al_equal(opstr, "l.sys"):
                return 2
            else:
                return 0
        else:
            return 0

# Bundle per-instruction AArch64 RA use-constraint parameters (op name, arg/ret regs, FP regs, call flag).
def xa_be_a64_mir_mk_use_cfg(opstr, target, fixed_call_p, ret_p, lay):
    ukind = (0 if al_truthy(fixed_call_p) else xa_be_a64_mir_use_kind(opstr))
    arg_regs = (
        (xa_air_ra_tgt_rets(target) if al_truthy(ret_p) else xa_air_ra_tgt_args(target))
        if al_truthy(fixed_call_p)
        else None
    )
    n_targs = (0 if (arg_regs is None) else xa_list_len(arg_regs))
    tfp = (xa_air_ra_tgt_fp(target) if al_truthy(fixed_call_p) else None)
    return [ukind, arg_regs, tfp, fixed_call_p, n_targs, lay, ret_p]

# Fast O(1) first-byte check whether a normalized RA representation string is `"f64"`, `"f32"`, or `"simd"`.
def xa_be_a64_rep_fp_simd_p(rh):
    return (
        (
            lambda c0:
                (
                    (al_bool(al_num_eq(c0, 102)) and (al_equal(rh, "f64") or al_equal(rh, "f32"))) or
                    (al_bool(al_num_eq(c0, 115)) and al_equal(rh, "simd"))
                )
        )(al_at(rh, 0))
        if (not (rh is None))
        else None
    )

# Fast-path operand use builder for integer/val-only functions (no FP/SIMD vregs, skips `vrep-m` lookups).
# local
def xa_be_a64_mir_add_uses_nofixed_int(raw_args, vmap, acc):
    if (raw_args is None):
        return reverse(acc)
    else:
        a = head(raw_args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_be_a64_mir_add_uses_nofixed_int(tail(raw_args), vmap, acc)
        else:
            vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a))
            if (vid is None):
                return xa_be_a64_mir_add_uses_nofixed_int(tail(raw_args), vmap, acc)
            else:
                return xa_be_a64_mir_add_uses_nofixed_int(tail(raw_args), vmap, cons(xa_air_ra_mk_use(vid, sym("any")), acc))

# Fast path translating AIR operand uses with no fixed-register constraints into `'any`/`'fp` MIR use descriptors.
def xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, acc):
    if (vrep_m is None):
        return xa_be_a64_mir_add_uses_nofixed_int(raw_args, vmap, acc)
    elif (raw_args is None):
        return reverse(acc)
    else:
        a = head(raw_args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_be_a64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, acc)
        else:
            vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a))
            if (vid is None):
                return xa_be_a64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, acc)
            else:
                con = (
                    sym("fp")
                    if al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(vrep_m, vid)))
                    else sym("any")
                )
                return xa_be_a64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, cons(xa_air_ra_mk_use(vid, con), acc))

# Translate AIR operand uses into AArch64 RA constraints (x0..x7 / d0..d7 for calls/rets,
# x0..x2 for memcpy/memset, x8+x0..x5 for Linux AArch64 syscalls), relaxing duplicate fixed vreg uses.
def xa_be_a64_mir_add_uses_raw(raw_args, raw_idx, vmap, vrep_m, ucfg, gidx, fidx, fixed_seen, acc):
    if (raw_args is None):
        return reverse(acc)
    else:
        a = head(raw_args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_be_a64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx, fidx, fixed_seen, acc)
        else:
            vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a))
            if (vid is None):
                return xa_be_a64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx, fidx, fixed_seen, acc)
            else:
                fp_or_simd = (xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(vrep_m, vid)) if (not (vrep_m is None)) else None)
                ukind = nth(0, ucfg)
                targs = nth(1, ucfg)
                tfp = nth(2, ucfg)
                fixed_call_p = nth(3, ucfg)
                n_targs = nth(4, ucfg)
                con_raw = (((
                    [sym("fixed"), nth(fidx, tfp)]
                    if al_truthy((
                        xa_air_int_fp_ret_reg_p(nth(5, ucfg), fidx)
                        if al_truthy(nth(6, ucfg))
                        else xa_air_int_fp_arg_reg_p(nth(5, ucfg), fidx)
                    ))
                    else sym("fp")
                ) if al_truthy(fp_or_simd) else ([sym("fixed"), nth(gidx, targs)] if (gidx < n_targs) else sym("any"))) if al_truthy(fixed_call_p) else ([sym("fixed"), nth(raw_idx, ["x0", "x1", "x2"])] if (al_num_eq(ukind, 1) and (raw_idx < 3)) else ([sym("fixed"), nth(raw_idx, ["x8", "x0", "x1", "x2", "x3", "x4", "x5"])] if (al_num_eq(ukind, 2) and (raw_idx < 7)) else (sym("fp") if al_truthy(fp_or_simd) else sym("any")))))
                is_fixed = (pairp(con_raw) and al_eq(head(con_raw), sym("fixed")))
                dup_fixed = (
                    (al_bool((not (fixed_seen is None))) and al_bool((vid in fixed_seen)))
                    if al_truthy(is_fixed)
                    else None
                )
                con = ((sym("fp") if al_truthy(fp_or_simd) else sym("any")) if al_truthy(dup_fixed) else con_raw)
                fseen1 = (
                    map_put(({} if (fixed_seen is None) else fixed_seen), vid, True)
                    if (al_truthy(is_fixed) and (not al_truthy(dup_fixed)))
                    else fixed_seen
                )
                gidx1 = (al_wrap((gidx + 1)) if (al_truthy(fixed_call_p) and (not al_truthy(fp_or_simd))) else gidx)
                fidx1 = (al_wrap((fidx + 1)) if (al_truthy(fixed_call_p) and al_truthy(fp_or_simd)) else fidx)
                return xa_be_a64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx1, fidx1, fseen1, cons(xa_air_ra_mk_use(vid, con), acc))

# Attach AArch64 RA definition constraints (x0 for `l.sys`, x0..x7 / d0..d7 for calls/rets) to instruction defs.
def xa_be_a64_mir_build_defs_loop(dvids, idx, vrep_m, sys_p, trets, n_trets, tfp, call_or_ret, gidx, fidx, acc, lay):
    if (dvids is None):
        return reverse(acc)
    else:
        vid = head(dvids)
        fp_or_simd = (xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(vrep_m, vid)) if (not (vrep_m is None)) else None)
        con = ([sym("fixed"), "x0"] if (al_num_eq(idx, 0) and al_truthy(sys_p)) else ((([sym("fixed"), nth(fidx, tfp)] if al_truthy(xa_air_int_fp_ret_reg_p(lay, fidx)) else sym("fp")) if al_truthy(fp_or_simd) else ([sym("fixed"), nth(gidx, trets)] if (gidx < n_trets) else sym("any"))) if al_truthy(call_or_ret) else (sym("fp") if al_truthy(fp_or_simd) else sym("any"))))
        gidx1 = (al_wrap((gidx + 1)) if (al_truthy(call_or_ret) and (not al_truthy(fp_or_simd))) else gidx)
        fidx1 = (al_wrap((fidx + 1)) if (al_truthy(call_or_ret) and al_truthy(fp_or_simd)) else fidx)
        return xa_be_a64_mir_build_defs_loop(tail(dvids), al_wrap((idx + 1)), vrep_m, sys_p, trets, n_trets, tfp, call_or_ret, gidx1, fidx1, cons(xa_air_ra_mk_def(vid, con), acc), lay)

# Build RA MIR definition constraints for an AArch64 instruction using its opcode and call/return ABI registers (the
# result half of the call's layout `lay`, nil for today's convention).
def xa_be_a64_mir_build_defs(dvids, idx, vrep_m, opstr, target, call_p, ret_p, gidx, fidx, acc, lay):
    call_or_ret = (call_p if al_truthy(call_p) else ret_p)
    sys_p = (al_bool((not al_truthy(call_or_ret))) and al_equal(opstr, "l.sys"))
    trets = (xa_air_ra_tgt_rets(target) if al_truthy(call_or_ret) else None)
    n_trets = (xa_list_len(trets) if al_truthy(call_or_ret) else 0)
    tfp = (xa_air_ra_tgt_fp(target) if al_truthy(call_or_ret) else None)
    return xa_be_a64_mir_build_defs_loop(dvids, idx, vrep_m, sys_p, trets, n_trets, tfp, call_or_ret, gidx, fidx, acc, lay)

# Check whether any vreg in a function carries an FP or SIMD representation so integer-only functions skip `vrep-m` lookups.
# local
def xa_be_a64_vregs_has_fp_p(vregs, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_be_a64_rep_fp_simd_p((al_vec_ref(vregs, i))[2])):
        return True
    else:
        return xa_be_a64_vregs_has_fp_p(vregs, al_wrap((i + 1)), n)

# Return true when plain `l.alloc` arguments qualify for the constant-size bump-pointer fast path.
def xa_be_a64_alloc_const_fast_p(args):
    if ((args is None) or (tail(args) is None)):
        return None
    else:
        op_sz = nth(0, args)
        op_hdr = nth(1, args)
        sz_imm_p = (
            xa_be_a64_i32_fits(xa_air_v_op_arg1(op_sz))
            if al_eq(xa_air_v_op_tag(op_sz), sym("imm-i"))
            else None
        )
        imm_raw_sz = (xa_air_v_op_arg1(op_sz) if al_truthy(sz_imm_p) else 0)
        return (
            (
                al_bool((imm_raw_sz > 0)) and
                (
                    al_bool((imm_raw_sz <= 536870912)) and
                    (al_bool(al_num_eq((imm_raw_sz % 8), 0)) and al_eq(xa_air_v_op_tag(op_hdr), sym("imm-i")))
                )
            )
            if al_truthy(sz_imm_p)
            else None
        )

# Lower one AIR instruction into an RA MIR instruction with safepoint/call/arena/catch flags and clobbers.
def xa_be_a64_mir_inst(ins, vmap, vrep_m, target, all_caller_clobs):
    opstr = xa_be_a64_op_str(xa_air_inst_op(ins))
    c0 = (al_at(opstr, 0) if (al_len(opstr) > 0) else 0)
    return xa_be_a64_mir_inst_op(ins, opstr, c0, vmap, vrep_m, target, all_caller_clobs)

# Build MIR defs for a normal non-call non-syscall instruction without loop allocation on 0/1 integer defs.
# local
def xa_be_a64_mir_plain_defs(def_vids, vrep_m):
    if (def_vids is None):
        return None
    elif ((vrep_m is None) and (tail(def_vids) is None)):
        return [xa_air_ra_mk_def(head(def_vids), sym("any"))]
    else:
        return xa_be_a64_mir_build_defs_loop(def_vids, 0, vrep_m, None, None, 0, None, None, 0, 0, None, None)

# Lower one AIR instruction using its already-decoded opcode string and leading byte without symbol interning.
# local
def xa_be_a64_mir_inst_op(ins, opstr, c0, vmap, vrep_m, target, all_caller_clobs):
    raw_args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    def_vids = (None if (dsts is None) else ((
        lambda dv:
            (None if (dv is None) else [dv])
    )(xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(head(dsts)))) if (tail(dsts) is None) else xa_air_ra_bridge_dst_vids(dsts, vmap, None)))
    if al_num_eq(c0, 108):
        c2 = (al_at(opstr, 2) if (al_len(opstr) > 2) else 0)
        if (al_num_eq(c2, 99) and al_equal(opstr, "l.clo.self")):
            return xa_air_ra_mk_minst(
                opstr,
                xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None),
                None,
                None,
                0
            )
        elif (al_num_eq(c2, 97) and al_equal(opstr, "l.alloc")):
            cold_const_p = xa_be_a64_alloc_const_fast_p(raw_args)
            clobbers = (None if al_truthy(cold_const_p) else ["x0", "x1"])
            uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
            defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m)
            return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, 257)
        elif (al_num_eq(c2, 97) and al_equal(opstr, "l.alloc.fill")):
            uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
            defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m)
            return xa_air_ra_mk_minst(opstr, uses, defs, all_caller_clobs, 1)
        elif (al_num_eq(c2, 115) and al_equal(opstr, "l.store.wb")):
            return xa_air_ra_mk_minst(
                opstr,
                xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None),
                None,
                all_caller_clobs,
                0
            )
        elif (al_num_eq(c2, 109) and (al_equal(opstr, "l.memcpy") or al_equal(opstr, "l.memset"))):
            uses = xa_be_a64_mir_add_uses_raw(raw_args, 0, vmap, vrep_m, [1, None, None, None, 0], 0, 0, None, None)
            clobbers = (all_caller_clobs if al_equal(opstr, "l.memset") else ["x0", "x1", "x2", "x3"])
            return xa_air_ra_mk_minst(opstr, uses, None, clobbers, 0)
        elif (al_num_eq(c2, 115) and al_equal(opstr, "l.sys")):
            uses = xa_be_a64_mir_add_uses_raw(raw_args, 0, vmap, vrep_m, [2, None, None, None, 0], 0, 0, None, None)
            defs = (
                None
                if (def_vids is None)
                else xa_be_a64_mir_build_defs_loop(def_vids, 0, vrep_m, True, None, 0, None, None, 0, 0, None, None)
            )
            return xa_air_ra_mk_minst(opstr, uses, defs, ["x0", "x1", "x2", "x3", "x4", "x5", "x8"], 0)
        elif (al_num_eq(c2, 105) and al_equal(opstr, "l.isa")):
            ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa")
            kind = (tail(ka) if ((not (ka is None)) and stringp(tail(ka))) else "")
            clobbers = (cons("flags", all_caller_clobs) if (al_equal(kind, "a64-hvc0") or al_equal(kind, "a64-smc0")) else (["flags"] if (al_equal(kind, "a64-rndr") or al_equal(kind, "a64-rndrrs")) else None))
            uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
            defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m)
            return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, 0)
        else:
            uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
            defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m)
            return xa_air_ra_mk_minst(opstr, uses, defs, None, 0)
    elif (al_num_eq(c0, 118) or
        (al_num_eq(c0, 104) and (al_equal(opstr, "h.const") or al_equal(opstr, "h.refine")))):
        uses = xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
        defs = xa_be_a64_mir_plain_defs(def_vids, vrep_m)
        return xa_air_ra_mk_minst(opstr, uses, defs, None, 0)
    elif (al_num_eq(c0, 99) and al_equal(opstr, "call.ext")):
        cargs = (tail(tail(raw_args)) if (pairp(raw_args) and pairp(tail(raw_args))) else None)
        uses = xa_be_a64_mir_add_uses_nofixed(cargs, vmap, vrep_m, None)
        defs = (
            None
            if (def_vids is None)
            else xa_be_a64_mir_build_defs(def_vids, 0, vrep_m, opstr, target, True, None, 0, 0, None, None)
        )
        clobs = xa_append_fast(all_caller_clobs, xa_air_ra_tgt_root(target))
        return xa_air_ra_mk_minst(opstr, uses, defs, clobs, 3)
    elif (al_num_eq(c0, 99) and al_equal(opstr, "call.ext.raw")):
        cargs = (tail(tail(raw_args)) if (pairp(raw_args) and pairp(tail(raw_args))) else None)
        uses = xa_be_a64_mir_add_uses_nofixed(cargs, vmap, vrep_m, None)
        defs = (
            None
            if (def_vids is None)
            else xa_be_a64_mir_build_defs(def_vids, 0, vrep_m, opstr, target, True, None, 0, 0, None, None)
        )
        return xa_air_ra_mk_minst(opstr, uses, defs, all_caller_clobs, 2)
    else:
        attrs = xa_air_inst_attrs(ins)
        call_p = (
            (
                al_equal(opstr, "call") or
                (al_equal(opstr, "call.u") or (al_equal(opstr, "call.clo") or al_equal(opstr, "call.rt")))
            )
            if al_num_eq(c0, 99)
            else al_equal(opstr, "h.mv.call")
        )
        clo_call_p = (al_equal(opstr, "call.clo") or al_equal(opstr, "h.mv.call"))
        rt_call_p = (al_bool(al_num_eq(c0, 99)) and al_equal(opstr, "call.rt"))
        rt_callee = (xa_air_v_callee_name(raw_args) if (al_truthy(rt_call_p) and pairp(raw_args)) else None)
        rt_gc_p = (True if (rt_callee is None) else al_bool((not al_truthy(xa_be_a64_rt_nogc_p(rt_callee)))))
        nogc_call_p = (
            (
                (al_bool((attrs is None)) or al_bool((xa_air_v_has_attr_p(attrs, "safepoint") is None)))
                if al_truthy((
                    True
                    if (not al_truthy(rt_gc_p))
                    else (
                        (
                            lambda ng_attr:
                                (
                                    al_bool((not (ng_attr is None))) and
                                    (
                                        al_bool((not (tail(ng_attr) is None))) and
                                        al_bool(al_num_eq((tail(xa_air_v_attr_eff_mask(attrs, 0, None)) & 28), 0))
                                    )
                                )
                        )(xa_air_v_get_attr(attrs, "nogc"))
                        if pairp(attrs)
                        else None
                    )
                ))
                else None
            )
            if al_truthy(rt_call_p)
            else None
        )
        arena_enter_p = (al_bool(al_num_eq(c0, 104)) and al_equal(opstr, "h.arena.enter"))
        arena_exit_p = (al_bool(al_num_eq(c0, 104)) and al_equal(opstr, "h.arena.exit"))
        catch_enter_p = (al_bool(al_num_eq(c0, 104)) and al_equal(opstr, "h.catch.enter"))
        catch_exit_p = (al_bool(al_num_eq(c0, 104)) and al_equal(opstr, "h.catch.exit"))
        clo_new_sp_p = (
            al_bool(al_num_eq(c0, 104)) and
            (al_equal(opstr, "h.clo.new") and al_bool((xa_list_len(raw_args) > 1)))
        )
        safepoint_p = al_or(
            (al_bool((not al_truthy(nogc_call_p))) if al_truthy(call_p) else None),
            lambda: (
                arena_exit_p
                if al_truthy(arena_exit_p)
                else (
                    catch_enter_p
                    if al_truthy(catch_enter_p)
                    else (
                        clo_new_sp_p
                        if al_truthy(clo_new_sp_p)
                        else (xa_air_ra_bridge_is_h_gc_op_p(opstr) if al_num_eq(c0, 104) else None)
                    )
                )
            )
        )
        f0 = (1 if al_truthy(safepoint_p) else 0)
        f1 = ((f0 | 2) if al_truthy(call_p) else f0)
        f4 = ((f1 | 16) if al_truthy(arena_enter_p) else f1)
        f5 = ((f4 | 32) if al_truthy(arena_exit_p) else f4)
        f6 = ((f5 | 64) if al_truthy(catch_enter_p) else f5)
        flags = ((f6 | 128) if al_truthy(catch_exit_p) else f6)
        clobbers = (
            all_caller_clobs
            if (al_truthy(call_p) or
                al_truthy(arena_exit_p) or
                al_truthy(safepoint_p) or
                al_truthy(arena_enter_p))
            else None
        )
        var_rt_p = (
            (xa_be_a64_rt_variadic_p(rt_callee) if (not (rt_callee is None)) else None)
            if al_truthy(rt_call_p)
            else None
        )
        lay = (xa_air_int_call_layout(ins, target) if al_truthy(call_p) else None)
        fixed_call_p = (
            (al_bool((not al_truthy(clo_call_p))) and al_bool((not al_truthy(var_rt_p))))
            if al_truthy(call_p)
            else None
        )
        uses = (
            (
                lambda ucfg:
                    xa_be_a64_mir_add_uses_raw(raw_args, 0, vmap, vrep_m, ucfg, 0, 0, None, None)
            )(xa_be_a64_mir_mk_use_cfg(opstr, target, True, None, lay))
            if al_truthy(fixed_call_p)
            else xa_be_a64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
        )
        defs = (
            None
            if (def_vids is None)
            else xa_be_a64_mir_build_defs(def_vids, 0, vrep_m, opstr, target, call_p, None, 0, 0, None, lay)
        )
        return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, flags)

# Collect `l.clo.self` destination vreg ids in one block so closure-self is captured from `x9` at entry.
def xa_be_a64_collect_clo_self_insts(insts, i, n, vmap, acc):
    if (i >= n):
        return acc
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(ins)
        if (al_eq(op, sym("l.clo.self")) or al_equal(op, "l.clo.self")):
            dvids = xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, None)
            return xa_be_a64_collect_clo_self_insts(insts, al_wrap((i + 1)), n, vmap, xa_rev_prepend(dvids, acc))
        else:
            return xa_be_a64_collect_clo_self_insts(insts, al_wrap((i + 1)), n, vmap, acc)

# Scan all blocks for `l.clo.self` destinations to attach them to the entry block's live parameters.
def xa_be_a64_collect_clo_self_blks(blocks, i, n, vmap, acc):
    if (i >= n):
        return reverse(acc)
    else:
        blk = xa_air_v_blk_at(blocks, i)
        insts = xa_air_blk_insts(blk)
        acc1 = xa_be_a64_collect_clo_self_insts(insts, 0, xa_air_v_ninsts(insts), vmap, acc)
        return xa_be_a64_collect_clo_self_blks(blocks, al_wrap((i + 1)), n, vmap, acc1)

# Lower a block's AIR instructions into a list of RA MIR instructions.
def xa_be_a64_mir_insts_loop(insts, i, n, vmap, vrep_m, target, all_caller_clobs, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_be_a64_mir_insts_loop(insts, al_wrap((i + 1)), n, vmap, vrep_m, target, all_caller_clobs, cons(xa_be_a64_mir_inst(xa_air_v_inst_at(insts, i), vmap, vrep_m, target, all_caller_clobs), acc))

# Lower a block's AIR instructions into reversed RA MIR order while collecting flag bitmask (bit 512 for `h.case`)
# and `l.clo.self` destination vreg ids in one pass.
# local
def xa_be_a64_mir_insts_rev_cs(insts, i, n, vmap, vrep_m, target, all_caller_clobs, acc, fmask, cs_acc):
    if (i >= n):
        return [acc, fmask, cs_acc]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_be_a64_op_str(xa_air_inst_op(ins))
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        mi = xa_be_a64_mir_inst_op(ins, op, c0, vmap, vrep_m, target, all_caller_clobs)
        cs1 = (
            xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, None), cs_acc)
            if (al_num_eq(c0, 108) and
                (al_len(op) > 2) and
                al_num_eq(al_at(op, 2), 99) and
                al_equal(op, "l.clo.self"))
            else cs_acc
        )
        extra = (512 if (al_num_eq(c0, 104) and al_equal(op, "h.case")) else 0)
        return xa_be_a64_mir_insts_rev_cs(insts, al_wrap((i + 1)), n, vmap, vrep_m, target, all_caller_clobs, cons(mi, acc), (fmask | (xa_air_ra_minst_flags(mi) | extra)), cs1)

# Lower a block's AIR instructions into reversed RA MIR order while OR-ing their safepoint/call/catch flag bitmask.
def xa_be_a64_mir_insts_rev(insts, i, n, vmap, vrep_m, target, all_caller_clobs, acc, fmask):
    r = xa_be_a64_mir_insts_rev_cs(insts, i, n, vmap, vrep_m, target, all_caller_clobs, acc, fmask, None)
    return cons(head(r), head(tail(r)))

# Lower all AIR blocks and terminators into RA MIR blocks while collecting `l.clo.self` vreg ids,
# `h.case` hints, frame-retaining tailcall safepoints, and abnormal catch edges in a single pass.
# local
def xa_be_a64_mir_blocks_loop_cs(blocks, i, n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, all_caller_clobs, blk_acc, sp_p, catch_p, cs_acc, fn_lay):
    if (i >= n):
        cs_vids = (None if (cs_acc is None) else reverse(cs_acc))
        mblks0 = xa_air_list_to_vec(reverse(blk_acc))
        mblks = (
            (lambda b0: map_put(mblks0, 0, map_put(b0, 3, xa_append_fast(b0[3], cs_vids))))(mblks0[0])
            if (pairp(cs_vids) and (al_len(mblks0) > 0))
            else mblks0
        )
        return [mblks, sp_p, catch_p, cs_vids]
    else:
        blk = xa_air_v_blk_at(blocks, i)
        bname = xa_air_blk_name(blk)
        battrs = xa_air_blk_attrs(blk)
        cold_p = (xa_air_v_has_attr_p(battrs, "cold") if pairp(battrs) else None)
        handler_p = (xa_air_v_has_attr_p(battrs, "handler") if pairp(battrs) else None)
        params = al_vec_ref(bpvids, i)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        mi_res = xa_be_a64_mir_insts_rev_cs(insts, 0, ni, vmap, vrep_m, target, all_caller_clobs, None, 0, cs_acc)
        minsts_rev = nth(0, mi_res)
        body_fmask = nth(1, mi_res)
        cs_acc1 = nth(2, mi_res)
        tm = xa_air_blk_term(blk)
        tm_op = xa_be_a64_op_str(xa_air_term_op(tm))
        tm_args = xa_air_term_args(tm)
        tcall_p = xa_air_v_tailcall_op_p(tm_op)
        clo_tcall_p = al_equal(tm_op, "tailcall.clo")
        ret_p = al_equal(tm_op, "ret")
        cret_p = al_equal(tm_op, "h.catch-ret")
        user_trap_p = (
            al_equal(tm_op, "trap") and
            (pairp(tm_args) and al_equal(xa_be_a64_op_str(xa_air_v_op_arg1(head(tm_args))), "user"))
        )
        var_trt_p = (
            (xa_be_a64_rt_variadic_p(xa_air_v_callee_name(tm_args)) if pairp(tm_args) else None)
            if al_equal(tm_op, "tailcall.rt")
            else None
        )
        tm_fixed_call_p = (
            (al_bool((not al_truthy(clo_tcall_p))) and al_bool((not al_truthy(var_trt_p))))
            if al_truthy((ret_p if al_truthy(ret_p) else tcall_p))
            else None
        )
        tm_uses = (
            (
                lambda tm_ucfg:
                    xa_be_a64_mir_add_uses_raw(tm_args, 0, vmap, vrep_m, tm_ucfg, 0, 0, None, None)
            )(xa_be_a64_mir_mk_use_cfg(tm_op, target, True, ret_p, xa_air_int_term_layout(tm, tm_op, fn_lay, target)))
            if al_truthy(tm_fixed_call_p)
            else xa_be_a64_mir_add_uses_nofixed(tm_args, vmap, vrep_m, None)
        )
        tm_flags = ((2 if al_truthy(tcall_p) else 0) | (
            1
            if (al_truthy(clo_tcall_p) or al_truthy(var_trt_p) or al_truthy(cret_p) or al_truthy(user_trap_p))
            else 0
        ))
        tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, None, None, tm_flags)
        minsts = reverse(cons(tm_minst, minsts_rev))
        all_fmask = (body_fmask | tm_flags)
        hcase_refs = (
            cons(None, None)
            if al_num_eq((body_fmask & 512), 0)
            else xa_air_ra_bridge_hcase_refs_insts(insts, 0, ni, bmap, bpvids, vmap, None, None)
        )
        trefs = xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, None, None)
        abn_succs = abn_edges_m.get(i)
        norm_succs = xa_air_ra_iset_from_list((head(trefs) if (head(hcase_refs) is None) else xa_append_fast(head(hcase_refs), head(trefs))))
        succs = (norm_succs if (abn_succs is None) else xa_air_ra_iset_union(abn_succs, norm_succs))
        ecs = (tail(trefs) if (tail(hcase_refs) is None) else xa_append_fast(tail(hcase_refs), tail(trefs)))
        ce_targets = (
            xa_air_ra_bridge_catch_enters_insts(insts, 0, ni, bmap, None)
            if (not al_num_eq((body_fmask & 64), 0))
            else None
        )
        blk_catch = (
            handler_p
            if al_truthy(handler_p)
            else (True if (not al_num_eq((all_fmask & 192), 0)) else cret_p)
        )
        blk_sp = (blk_catch if al_truthy(blk_catch) else al_bool((not al_num_eq((all_fmask & 1), 0))))
        mblk = (
            xa_air_ra_mk_mblk_hc(i, bname, cold_p, handler_p, params, minsts, succs, ecs, ce_targets)
            if (abn_succs is None)
            else xa_air_ra_mk_mblk_hca(
                i,
                bname,
                cold_p,
                handler_p,
                params,
                minsts,
                succs,
                ecs,
                ce_targets,
                norm_succs
            )
        )
        return xa_be_a64_mir_blocks_loop_cs(blocks, al_wrap((i + 1)), n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, all_caller_clobs, cons(mblk, blk_acc), (sp_p if al_truthy(sp_p) else blk_sp), (catch_p if al_truthy(catch_p) else blk_catch), cs_acc1, fn_lay)

# Lower all AIR blocks and terminators into RA MIR blocks, marking frame-retaining tailcalls
# (`tailcall.clo`, variadic `tailcall.rt`) as safepoints and attaching abnormal catch edges.
def xa_be_a64_mir_blocks_loop(blocks, i, n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, all_caller_clobs, clo_self_vids, blk_acc, sp_p, catch_p):
    res = xa_be_a64_mir_blocks_loop_cs(blocks, i, n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, all_caller_clobs, blk_acc, sp_p, catch_p, None, None)
    mblks0 = nth(0, res)
    mblks = (
        (lambda b0: map_put(mblks0, 0, map_put(b0, 3, xa_append_fast(b0[3], clo_self_vids))))(mblks0[0])
        if (pairp(clo_self_vids) and (nth(3, res) is None) and (al_len(mblks0) > 0))
        else mblks0
    )
    return [mblks, nth(1, res), nth(2, res)]

# Fast pre-check for any `handler` block so catch-reachability worklist is skipped in non-catching functions.
def xa_be_a64_any_handler_blk_p(blocks, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)), "handler")):
        return True
    else:
        return xa_be_a64_any_handler_blk_p(blocks, al_wrap((i + 1)), n)

# Read vreg use count from either a dense `(vmap . i64-vec)` pair or a legacy HAMT map (nil when 0/absent).
def xa_be_a64_use_cnt_get(use_cnt, vname):
    if mapp(use_cnt):
        return use_cnt.get(vname)
    else:
        vid = xa_air_ra_vmap_get(head(use_cnt), vname)
        if (vid is None):
            return None
        else:
            c = al_vec_ref(tail(use_cnt), vid)
            if (c > 0):
                return c
            else:
                return None

# Test whether `vname` has at least one recorded use in either a dense `(vmap . i64-vec)` pair or a legacy HAMT map.
def xa_be_a64_use_cnt_has(use_cnt, vname):
    if mapp(use_cnt):
        return al_bool((vname in use_cnt))
    else:
        vid = xa_air_ra_vmap_get(head(use_cnt), vname)
        return (al_bool((not (vid is None))) and al_bool((al_vec_ref(tail(use_cnt), vid) > 0)))

# Single self-tail-recursive 6-arg scanner counting all vreg uses across all blocks directly into mutable `!i64-vec` `uvec`
# (`binfo = (vec blks nb vmap)`, `iinfo = (cons insts ni)`). Zero HAMT allocations and zero cross-function `!i64-vec` calls.
# local
# !unique: uvec: !i64-vec
def xa_be_a64_count_fn_uses_loop(binfo, bi, iinfo, ii, ops, uvec: list[int]):
    if pairp(ops):
        op = head(ops)
        rest = tail(ops)
        tag = xa_air_v_op_tag(op)
        if al_eq(tag, sym("var")):
            vid = xa_air_ra_vmap_get(al_at(binfo, 2), xa_air_v_op_arg1(op))
            return xa_be_a64_count_fn_uses_loop(binfo, bi, iinfo, ii, rest, (uvec if (vid is None) else i64_vec_set(uvec, vid, al_wrap((al_vec_ref(uvec, vid) + 1)))))
        elif al_eq(tag, sym("blk-ref")):
            ba = xa_air_v_op_arg2(op)
            return xa_be_a64_count_fn_uses_loop(binfo, bi, iinfo, ii, (rest if (ba is None) else xa_append_fast(ba, rest)), uvec)
        elif al_eq(tag, sym("sw-arm")):
            ba = xa_air_v_op_arg2(xa_air_v_op_arg2(op))
            return xa_be_a64_count_fn_uses_loop(binfo, bi, iinfo, ii, (rest if (ba is None) else xa_append_fast(ba, rest)), uvec)
        else:
            return xa_be_a64_count_fn_uses_loop(binfo, bi, iinfo, ii, rest, uvec)
    elif ((not (iinfo is None)) and (ii < tail(iinfo))):
        return xa_be_a64_count_fn_uses_loop(binfo, bi, iinfo, al_wrap((ii + 1)), xa_air_inst_args(xa_air_v_inst_at(head(iinfo), ii)), uvec)
    elif (not (iinfo is None)):
        tm = xa_air_blk_term(xa_air_v_blk_at(al_at(binfo, 0), bi))
        return xa_be_a64_count_fn_uses_loop(binfo, al_wrap((bi + 1)), None, 0, (None if (tm is None) else xa_air_term_args(tm)), uvec)
    elif (bi < al_at(binfo, 1)):
        blk = xa_air_v_blk_at(al_at(binfo, 0), bi)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        if (ni > 0):
            return xa_be_a64_count_fn_uses_loop(binfo, bi, cons(insts, ni), 1, xa_air_inst_args(xa_air_v_inst_at(insts, 0)), uvec)
        else:
            tm = xa_air_blk_term(blk)
            return xa_be_a64_count_fn_uses_loop(binfo, al_wrap((bi + 1)), None, 0, (None if (tm is None) else xa_air_term_args(tm)), uvec)
    else:
        return uvec

# Accumulate per-vreg use counts across all blocks into a dense `!i64-vec` with zero HAMT allocations.
def xa_be_a64_count_fn_uses_v(blks, nblks, vmap, n_vregs):
    return xa_be_a64_count_fn_uses_loop([blks, nblks, vmap], 0, None, 0, None, ([0] * n_vregs))

# Update fused `(mx hc hfp cmap)` scan tuple for one instruction during MIR lowering (zero allocation on plain ALU/mem ops).
# local
def xa_be_a64_mir_scan_inst(ins, op, c0, valtbl, fn_lbl_map, sc):
    if al_num_eq(c0, 108):
        c2 = (al_at(op, 2) if (al_len(op) > 2) else 0)
        if (al_num_eq(c2, 97) and al_equal(op, "l.alloc")):
            return [nth(0, sc), True, nth(2, sc), xa_be_a64_call_use_put(nth(3, sc), "rt_alloc", 1)]
        elif (al_num_eq(c2, 97) and al_equal(op, "l.alloc.fill")):
            return [
                xa_be_a64_max2(nth(0, sc), 1),
                True,
                nth(2, sc),
                xa_be_a64_call_use_put(xa_be_a64_call_use_put(nth(3, sc), "rt_alloc", 1), "rt_rem_slot", 3)
            ]
        elif (al_num_eq(c2, 115) and al_equal(op, "l.store.wb")):
            return [nth(0, sc), True, nth(2, sc), xa_be_a64_call_use_put(nth(3, sc), "rt_rem_slot", 3)]
        elif (al_num_eq(c2, 109) and al_equal(op, "l.memset")):
            if al_truthy(nth(1, sc)):
                return sc
            else:
                return [nth(0, sc), True, nth(2, sc), nth(3, sc)]
        elif (al_num_eq(c2, 102) and al_equal(op, "l.fp.get")):
            if al_truthy(nth(2, sc)):
                return sc
            else:
                return [nth(0, sc), nth(1, sc), True, nth(3, sc)]
        else:
            return sc
    elif al_num_eq(c0, 99):
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call") or al_equal(op, "call.u")):
            flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(args), fn_lbl_map)
            return [
                nth(0, sc),
                True,
                nth(2, sc),
                xa_be_a64_call_use_put(nth(3, sc), flbl, xa_be_a64_args_gpr_mask(tail(args), valtbl))
            ]
        elif (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw")):
            if al_truthy(nth(1, sc)):
                return sc
            else:
                return [nth(0, sc), True, nth(2, sc), nth(3, sc)]
        elif al_equal(op, "call.rt"):
            rt_name = xa_air_v_callee_name(args)
            var_p = (xa_be_a64_rt_variadic_p(rt_name) if stringp(rt_name) else None)
            need = (xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1))) if al_truthy(var_p) else 0)
            cm1 = (
                xa_be_a64_call_use_put(
                    nth(3, sc),
                    rt_name,
                    (3 if al_truthy(var_p) else xa_be_a64_args_gpr_mask(tail(args), valtbl))
                )
                if stringp(rt_name)
                else nth(3, sc)
            )
            return [xa_be_a64_max2(nth(0, sc), need), True, nth(2, sc), cm1]
        elif al_equal(op, "call.clo"):
            need = xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
            return [
                xa_be_a64_max2(nth(0, sc), need),
                True,
                nth(2, sc),
                xa_be_a64_call_use_put(nth(3, sc), "rt_call_clo", 7)
            ]
        else:
            return sc
    elif al_num_eq(c0, 104):
        args = xa_air_inst_args(ins)
        if al_equal(op, "h.mv.call"):
            need = xa_be_a64_max2(0, al_wrap((xa_list_len(args) - 1)))
            return [
                xa_be_a64_max2(nth(0, sc), need),
                True,
                nth(2, sc),
                xa_be_a64_call_use_put(nth(3, sc), "rt_call_clo", 7)
            ]
        elif al_equal(op, "h.arena.enter"):
            return [nth(0, sc), True, nth(2, sc), xa_be_a64_call_use_put(nth(3, sc), "rt_arena_enter", 0)]
        elif al_equal(op, "h.arena.exit"):
            mv_p = al_bool((xa_list_len(xa_air_inst_dsts(ins)) > 1))
            need = (xa_list_len(args) if al_truthy(mv_p) else 0)
            return [
                xa_be_a64_max2(nth(0, sc), need),
                True,
                nth(2, sc),
                xa_be_a64_call_use_put(
                    nth(3, sc),
                    ("rt_arena_exit_mv" if al_truthy(mv_p) else "rt_arena_exit"),
                    (0 if al_truthy(mv_p) else 1)
                )
            ]
        elif al_equal(op, "h.clo.new"):
            na = xa_list_len(args)
            if (na > 1):
                return [
                    xa_be_a64_max2(nth(0, sc), na),
                    True,
                    nth(2, sc),
                    xa_be_a64_call_use_put(xa_be_a64_call_use_put(nth(3, sc), "rt_alloc_clo", 15), "rt_rem_slot", 3)
                ]
            else:
                return sc
        elif al_equal(op, "h.catch.enter"):
            if al_truthy(nth(1, sc)):
                return sc
            else:
                return [nth(0, sc), True, nth(2, sc), nth(3, sc)]
        else:
            return sc
    else:
        return sc

# Compact 7-arg fused MIR + frame/callee-mask instruction loop
# (`menv = (vec blocks bmap bpvids vmap vrep-m abn target clobs valtbl fn-lbl-map nhr-m fn-lay csp-ok)`); bit 1024 of
# the seed `fmask` marks a cold block whose safepoint calls become cold safepoints (xa-be-a64-mir-cold-call).
# local
def xa_be_a64_mir_insts_rev_scan(insts, i, n, menv, acc, fmask, cs_sc):
    if (i >= n):
        return [acc, fmask, head(cs_sc), tail(cs_sc)]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_be_a64_op_str(xa_air_inst_op(ins))
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        vmap = al_at(menv, 3)
        mi0 = xa_be_a64_nhr_demote_call(
            xa_be_a64_mir_inst_op(ins, op, c0, vmap, al_at(menv, 4), al_at(menv, 6), al_at(menv, 7)),
            ins,
            op,
            c0,
            al_at(menv, 10)
        )
        mi = (mi0 if al_num_eq((fmask & 1024), 0) else xa_be_a64_mir_cold_call(op, mi0))
        cs0 = head(cs_sc)
        sc0 = tail(cs_sc)
        cs1 = (
            xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, None), cs0)
            if (al_num_eq(c0, 108) and
                (al_len(op) > 2) and
                al_num_eq(al_at(op, 2), 99) and
                al_equal(op, "l.clo.self"))
            else cs0
        )
        sc1 = xa_be_a64_mir_scan_inst(ins, op, c0, al_at(menv, 8), al_at(menv, 9), sc0)
        extra = (512 if (al_num_eq(c0, 104) and al_equal(op, "h.case")) else 0)
        return xa_be_a64_mir_insts_rev_scan(insts, al_wrap((i + 1)), n, menv, cons(mi, acc), (fmask | (xa_air_ra_minst_flags(mi) | extra)), (cs_sc if (al_eq(cs1, cs0) and al_eq(sc1, sc0)) else cons(cs1, sc1)))

# Compact 7-arg fused MIR + frame/callee-mask block loop skipping `blk-refs-loop` on non-CFG terminators.
# `bflags`: bit 0 = `sp-p`, bit 1 = `catch-p`, bit 2 = `has-sw`.
# local
def xa_be_a64_mir_blocks_loop_scan(i, n, menv, blk_acc, bflags, cs_acc, sc):
    if (i >= n):
        cs_vids = (None if (cs_acc is None) else reverse(cs_acc))
        mblks0 = xa_air_list_to_vec(reverse(blk_acc))
        mblks = (
            (lambda b0: map_put(mblks0, 0, map_put(b0, 3, xa_append_fast(b0[3], cs_vids))))(mblks0[0])
            if (pairp(cs_vids) and (al_len(mblks0) > 0))
            else mblks0
        )
        return [
            mblks,
            al_bool((not al_num_eq((bflags & 1), 0))),
            al_bool((not al_num_eq((bflags & 2), 0))),
            cs_vids,
            [nth(0, sc), nth(1, sc), al_bool((not al_num_eq((bflags & 4), 0))), nth(2, sc)],
            nth(3, sc)
        ]
    else:
        blocks = al_at(menv, 0)
        bmap = al_at(menv, 1)
        bpvids = al_at(menv, 2)
        vmap = al_at(menv, 3)
        vrep_m = al_at(menv, 4)
        abn_edges_m = al_at(menv, 5)
        target = al_at(menv, 6)
        valtbl = al_at(menv, 8)
        fn_lbl_map = al_at(menv, 9)
        blk = xa_air_v_blk_at(blocks, i)
        bname = xa_air_blk_name(blk)
        battrs = xa_air_blk_attrs(blk)
        cold_p = (xa_air_v_has_attr_p(battrs, "cold") if pairp(battrs) else None)
        handler_p = (xa_air_v_has_attr_p(battrs, "handler") if pairp(battrs) else None)
        params = al_vec_ref(bpvids, i)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        mi_res = xa_be_a64_mir_insts_rev_scan(insts, 0, ni, menv, None, (1024 if (al_truthy(cold_p) and (al_len(menv) > 12) and al_truthy(al_at(menv, 12))) else 0), cons(cs_acc, sc))
        minsts_rev = nth(0, mi_res)
        body_fmask = nth(1, mi_res)
        cs_acc1 = nth(2, mi_res)
        sc1 = nth(3, mi_res)
        tm = xa_air_blk_term(blk)
        tm_op = xa_be_a64_op_str(xa_air_term_op(tm))
        tm_args = xa_air_term_args(tm)
        tc0 = (al_at(tm_op, 0) if (al_len(tm_op) > 0) else 0)
        tcall_p = (xa_air_v_tailcall_op_p(tm_op) if al_num_eq(tc0, 116) else None)
        clo_tcall_p = (al_equal(tm_op, "tailcall.clo") if al_truthy(tcall_p) else None)
        ret_p = (al_bool(al_num_eq(tc0, 114)) and al_equal(tm_op, "ret"))
        cret_p = (al_bool(al_num_eq(tc0, 104)) and al_equal(tm_op, "h.catch-ret"))
        user_trap_p = (
            al_bool(al_num_eq(tc0, 116)) and
            (
                al_equal(tm_op, "trap") and
                (pairp(tm_args) and al_equal(xa_be_a64_op_str(xa_air_v_op_arg1(head(tm_args))), "user"))
            )
        )
        var_trt_p = (
            (
                (xa_be_a64_rt_variadic_p(xa_air_v_callee_name(tm_args)) if pairp(tm_args) else None)
                if al_equal(tm_op, "tailcall.rt")
                else None
            )
            if al_truthy(tcall_p)
            else None
        )
        tm_fixed_call_p = (
            (al_bool((not al_truthy(clo_tcall_p))) and al_bool((not al_truthy(var_trt_p))))
            if al_truthy((ret_p if al_truthy(ret_p) else tcall_p))
            else None
        )
        tm_uses = (
            (
                lambda tm_ucfg:
                    xa_be_a64_mir_add_uses_raw(tm_args, 0, vmap, vrep_m, tm_ucfg, 0, 0, None, None)
            )(xa_be_a64_mir_mk_use_cfg(tm_op, target, True, ret_p, xa_air_int_term_layout(tm, tm_op, al_at(menv, 11), target)))
            if al_truthy(tm_fixed_call_p)
            else xa_be_a64_mir_add_uses_nofixed(tm_args, vmap, vrep_m, None)
        )
        tm_flags = ((2 if al_truthy(tcall_p) else 0) | (
            1
            if (al_truthy(clo_tcall_p) or al_truthy(var_trt_p) or al_truthy(cret_p) or al_truthy(user_trap_p))
            else 0
        ))
        tm_minst = xa_air_ra_mk_minst(tm_op, tm_uses, None, None, tm_flags)
        minsts = reverse(cons(tm_minst, minsts_rev))
        all_fmask = (body_fmask | tm_flags)
        hcase_refs = (
            cons(None, None)
            if al_num_eq((body_fmask & 512), 0)
            else xa_air_ra_bridge_hcase_refs_insts(insts, 0, ni, bmap, bpvids, vmap, None, None)
        )
        has_cfg_p = (
            (al_bool(al_num_eq(tc0, 98)) and al_equal(tm_op, "br")) or
            (
                (al_bool(al_num_eq(tc0, 106)) and al_equal(tm_op, "jump")) or
                (al_bool(al_num_eq(tc0, 115)) and al_equal(tm_op, "switch"))
            )
        )
        trefs = (
            xa_air_ra_bridge_blk_refs_loop(tm_args, bmap, bpvids, vmap, None, None)
            if al_truthy(has_cfg_p)
            else cons(None, None)
        )
        abn_succs = abn_edges_m.get(i)
        norm_succs = xa_air_ra_iset_from_list((head(trefs) if (head(hcase_refs) is None) else xa_append_fast(head(hcase_refs), head(trefs))))
        succs = (norm_succs if (abn_succs is None) else xa_air_ra_iset_union(abn_succs, norm_succs))
        ecs = (tail(trefs) if (tail(hcase_refs) is None) else xa_append_fast(tail(hcase_refs), tail(trefs)))
        ce_targets = (
            xa_air_ra_bridge_catch_enters_insts(insts, 0, ni, bmap, None)
            if (not al_num_eq((body_fmask & 64), 0))
            else None
        )
        blk_catch = (
            handler_p
            if al_truthy(handler_p)
            else (True if (not al_num_eq((all_fmask & 192), 0)) else cret_p)
        )
        blk_sp = (blk_catch if al_truthy(blk_catch) else al_bool((not al_num_eq((all_fmask & 1), 0))))
        is_sw = (al_bool(al_num_eq(tc0, 115)) and al_equal(tm_op, "switch"))
        bf1 = (bflags | ((1 if al_truthy(blk_sp) else 0) | ((2 if al_truthy(blk_catch) else 0) | (4 if al_truthy(is_sw) else 0))))
        sc2 = (((
            lambda flbl:
                [
                    nth(0, sc1),
                    nth(1, sc1),
                    nth(2, sc1),
                    xa_be_a64_call_use_put(nth(3, sc1), flbl, xa_be_a64_args_gpr_mask(tail(tm_args), valtbl))
                ]
        )(xa_be_a64_fn_lbl(xa_air_v_callee_name(tm_args), fn_lbl_map)) if (al_equal(tm_op, "tailcall") or al_equal(tm_op, "tailcall.u")) else ((
            lambda tneed:
                [
                    xa_be_a64_max2(nth(0, sc1), tneed),
                    True,
                    nth(2, sc1),
                    xa_be_a64_call_use_put(nth(3, sc1), "rt_call_clo", 7)
                ]
        )(xa_be_a64_max2(0, al_wrap((xa_list_len(tm_args) - 1)))) if al_truthy(clo_tcall_p) else ((
            lambda rt_name:
                (
                    lambda tneed:
                        (
                            lambda cm2:
                                [xa_be_a64_max2(nth(0, sc1), tneed), True, nth(2, sc1), cm2]
                        )((
                                xa_be_a64_call_use_put(
                                    nth(3, sc1),
                                    rt_name,
                                    (3 if al_truthy(var_trt_p) else xa_be_a64_args_gpr_mask(tail(tm_args), valtbl))
                                )
                                if stringp(rt_name)
                                else nth(3, sc1)
                            ))
                )((xa_be_a64_max2(0, al_wrap((xa_list_len(tm_args) - 1))) if al_truthy(var_trt_p) else 0))
        )(xa_air_v_callee_name(tm_args)) if al_equal(tm_op, "tailcall.rt") else sc1))) if al_truthy(tcall_p) else ((
            lambda tneed:
                [
                    xa_be_a64_max2(nth(0, sc1), tneed),
                    True,
                    nth(2, sc1),
                    xa_be_a64_call_use_put(nth(3, sc1), "rt_b_error", 3)
                ]
        )(xa_be_a64_max2(0, al_wrap((xa_list_len(tm_args) - 1)))) if al_truthy(user_trap_p) else ([nth(0, sc1), True, nth(2, sc1), xa_be_a64_call_use_put(nth(3, sc1), "rt_arena_unwind_to", 3)] if al_truthy(cret_p) else sc1)))
        mblk = (
            xa_air_ra_mk_mblk_hc(i, bname, cold_p, handler_p, params, minsts, succs, ecs, ce_targets)
            if (abn_succs is None)
            else xa_air_ra_mk_mblk_hca(
                i,
                bname,
                cold_p,
                handler_p,
                params,
                minsts,
                succs,
                ecs,
                ce_targets,
                norm_succs
            )
        )
        return xa_be_a64_mir_blocks_loop_scan(al_wrap((i + 1)), n, menv, cons(mblk, blk_acc), bf1, cs_acc1, sc2)

# Build AArch64 MIR together with fused frame scan `(max-stage has-call has-sw has-fp)` and `call-use-m` in one pass.
def xa_be_a64_build_mir_with_scan(air_fn, target, fn_lbl_map):
    return xa_be_a64_build_mir_with_scan_nhr(air_fn, target, fn_lbl_map, None)

# `xa-be-a64-build-mir-with-scan` with an NHR callee map `nhr-m`: direct calls to its members are not GC safepoints.
def xa_be_a64_build_mir_with_scan_nhr(air_fn, target, fn_lbl_map, nhr_m):
    return xa_be_a64_build_mir_with_scan_nhr_csp(air_fn, target, fn_lbl_map, nhr_m, True)

# `xa-be-a64-build-mir-with-scan-nhr` whose cold-block calls become cold safepoints only when the compile mode admits
# them (`csp-on`, xa-be-a64-csp-mode-ok-p) and the function passes xa-be-a64-cold-csp-ok-p.
def xa_be_a64_build_mir_with_scan_nhr_csp(air_fn, target, fn_lbl_map, nhr_m, csp_on):
    blocks = xa_air_fn_blocks(air_fn)
    nblks = xa_air_v_nblks(blocks)
    valtbl = xa_air_fn_valtbl(air_fn)
    vars = xa_air_v_ordered_vars(air_fn)
    vr = xa_air_ra_bridge_vregs_v(vars, valtbl)
    vmap = nth(0, vr)
    vrep_m = nth(1, vr)
    vregs = nth(2, vr)
    bmap = xa_air_ra_bridge_blk_map_loop(blocks, 0, nblks, {})
    bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, 0, nblks, vmap, None)
    abn_edges_m = (
        {}
        if (al_num_eq(nblks, 0) or (not al_truthy(xa_be_a64_any_handler_blk_p(blocks, 0, nblks))))
        else xa_air_ra_bridge_catch_wl(
            xa_air_ra_q_push(0, cons(None, None)),
            map_put({}, 0, True),
            blocks,
            bmap,
            map_put({}, 0, None),
            {}
        )
    )
    all_caller_clobs = xa_air_ra_tgt_all_caller(target)
    mir_vrep_m = (vrep_m if al_truthy(xa_be_a64_vregs_has_fp_p(vregs, 0, al_len(vregs))) else None)
    menv = [
        blocks,
        bmap,
        bpvids,
        vmap,
        mir_vrep_m,
        abn_edges_m,
        target,
        all_caller_clobs,
        valtbl,
        fn_lbl_map,
        nhr_m,
        xa_air_int_fn_layout(air_fn, target),
        (xa_be_a64_cold_csp_ok_p(air_fn) if al_truthy(csp_on) else None)
    ]
    bres = xa_be_a64_mir_blocks_loop_scan(0, nblks, menv, None, 0, None, [0, None, None, {}])
    return [
        xa_air_ra_mk_mfn(
            xa_air_fn_name(air_fn),
            vregs,
            nth(0, bres),
            nth(1, bres),
            nth(2, bres),
            xa_air_fn_attrs(air_fn)
        ),
        vmap,
        vrep_m,
        bmap,
        nth(3, bres),
        nth(4, bres),
        nth(5, bres)
    ]

# Build the AArch64 MIR function, vreg/block maps, representation map, and closure-self vregs for RA.
def xa_be_a64_build_mir(air_fn, target):
    blocks = xa_air_fn_blocks(air_fn)
    nblks = xa_air_v_nblks(blocks)
    valtbl = xa_air_fn_valtbl(air_fn)
    vars = xa_air_v_ordered_vars(air_fn)
    vr = xa_air_ra_bridge_vregs_v(vars, valtbl)
    vmap = nth(0, vr)
    vrep_m = nth(1, vr)
    vregs = nth(2, vr)
    bmap = xa_air_ra_bridge_blk_map_loop(blocks, 0, nblks, {})
    bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, 0, nblks, vmap, None)
    abn_edges_m = (
        {}
        if (al_num_eq(nblks, 0) or (not al_truthy(xa_be_a64_any_handler_blk_p(blocks, 0, nblks))))
        else xa_air_ra_bridge_catch_wl(
            xa_air_ra_q_push(0, cons(None, None)),
            map_put({}, 0, True),
            blocks,
            bmap,
            map_put({}, 0, None),
            {}
        )
    )
    all_caller_clobs = xa_air_ra_tgt_all_caller(target)
    mir_vrep_m = (vrep_m if al_truthy(xa_be_a64_vregs_has_fp_p(vregs, 0, al_len(vregs))) else None)
    bres = xa_be_a64_mir_blocks_loop_cs(blocks, 0, nblks, bmap, bpvids, vmap, mir_vrep_m, abn_edges_m, target, all_caller_clobs, None, None, None, None, xa_air_int_fn_layout(air_fn, target))
    return [
        xa_air_ra_mk_mfn(
            xa_air_fn_name(air_fn),
            vregs,
            nth(0, bres),
            nth(1, bres),
            nth(2, bres),
            xa_air_fn_attrs(air_fn)
        ),
        vmap,
        vrep_m,
        bmap,
        nth(3, bres)
    ]

# Lower one AIR `c` instruction (`call`, `call.u`, `call.rt`, `call.ext*`, `call.clo`). A cold-safepoint call (MIR flag
# 256, bound to its RA save plan by xa-be-a64-csp-call-sites) is wrapped inline on the main stream: saves before the
# argument staging, then the ordinary call and result capture, then reloads and the GC save-slot nil scrub.
def xa_be_a64_lower_inst_op_c(ins, ctx, st, opstr, args, dsts, valtbl):
    saves = xa_be_a64_csp_site_saves(xa_be_a64_fr_csp_call_sites(al_at(ctx, 4)), ins)
    if (saves is None):
        return xa_be_a64_lower_call_core(ins, ctx, st, opstr, args, dsts, valtbl)
    else:
        fr = al_at(ctx, 4)
        st1 = [xa_be_a64_emit_csp_saves_cold_onto(saves, fr, nth(0, st)), nth(1, st), nth(2, st)]
        st2 = xa_be_a64_lower_call_core(ins, ctx, st1, opstr, args, dsts, valtbl)
        h1 = xa_be_a64_emit_csp_reloads_cold_onto(saves, fr, nth(0, st2))
        return [xa_be_a64_emit_csp_scrub_gc_cold_onto(saves, fr, None, h1), nth(1, st2), nth(2, st2)]

# Ordinary lowering of one AIR `c` instruction; direct calls stage arguments and receive results only through the
# B-owned xa-be-a64-call-stage-args / xa-be-a64-call-recv protocol helpers.
def xa_be_a64_lower_call_core(ins, ctx, st, opstr, args, dsts, valtbl):
    fn_lbl_map = al_at(ctx, 0)
    data_map = al_at(ctx, 1)
    loc_map = al_at(ctx, 2)
    vmap = al_at(ctx, 3)
    fr = al_at(ctx, 4)
    if (al_equal(opstr, "call") or al_equal(opstr, "call.u")):
        cname = xa_air_v_callee_name(args)
        flbl = xa_be_a64_fn_lbl(cname, fn_lbl_map)
        use_cnt_m = al_at(ctx, 8)
        st0 = (
            xa_be_a64_emit([sym("str-x"), 31, 28, 224], st)
            if al_truthy(xa_be_a64_dsts_need_mv_p(dsts, use_cnt_m, None))
            else st
        )
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_a64_emit([sym("bl"), flbl], __th_2)
                )(xa_be_a64_call_stage_args(ins, args, valtbl, loc_map, vmap, fr, data_map, __th_1))
        )(st0)
        return xa_be_a64_call_recv(ins, dsts, loc_map, vmap, fr, use_cnt_m, st1)
    elif al_equal(opstr, "call.rt"):
        return xa_be_a64_emit_call_rt_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, al_at(ctx, 8), st)
    elif (al_equal(opstr, "call.ext") or al_equal(opstr, "call.ext.raw")):
        cmod_c = (al_at(ctx, 13) if (al_len(ctx) > 13) else None)
        td = (None if (cmod_c is None) else xa_cmod_target_desc(cmod_c))
        return xa_be_a64_emit_call_ext(
            al_equal(opstr, "call.ext.raw"),
            dsts,
            args,
            loc_map,
            vmap,
            fr,
            valtbl,
            data_map,
            cmod_c,
            td,
            st
        )
    elif al_equal(opstr, "call.clo"):
        return xa_be_a64_emit_call_clo_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, al_at(ctx, 8), st)
    else:
        raise RuntimeError(("Unsupported AIR-L instruction in xa_be_a64: " + opstr))

# True for an AIR opcode string A1 may turn into a cold safepoint call.
def xa_be_a64_csp_call_op_p(op):
    return (al_equal(op, "call") or (al_equal(op, "call.u") or al_equal(op, "call.rt")))

# True when instructions [i, n) open no catch or arena region (`h.catch.enter`, `h.arena.enter`, `h.arena.exit`).
def xa_be_a64_csp_insts_ok_p(insts, i, n):
    if (i >= n):
        return True
    elif al_truthy((
        lambda op:
            (
                al_equal(op, "h.catch.enter") or
                (al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit"))
            )
    )(xa_be_a64_op_str(xa_air_inst_op(xa_air_v_inst_at(insts, i))))):
        return None
    else:
        return xa_be_a64_csp_insts_ok_p(insts, al_wrap((i + 1)), n)

# True when blocks [i, n) hold no `handler` block and no catch or arena region.
def xa_be_a64_csp_blks_ok_p(blocks, i, n):
    if (i >= n):
        return True
    elif al_truthy((
        lambda ba:
            (xa_air_v_has_attr_p(ba, "handler") if pairp(ba) else None)
    )(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)))):
        return None
    elif (not al_truthy((
        lambda insts:
            xa_be_a64_csp_insts_ok_p(insts, 0, xa_air_v_ninsts(insts))
    )(xa_air_blk_insts(xa_air_v_blk_at(blocks, i))))):
        return None
    else:
        return xa_be_a64_csp_blks_ok_p(blocks, al_wrap((i + 1)), n)

# Count the instructions of blocks [i, n) that are `eq` to `ins` (shared instruction objects bind ambiguously).
def xa_be_a64_csp_count_eq(blocks, i, n, ins, k):
    if (i >= n):
        return k
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i))
        return xa_be_a64_csp_count_eq(blocks, al_wrap((i + 1)), n, ins, xa_be_a64_csp_count_eq_insts(insts, 0, xa_air_v_ninsts(insts), ins, k))

# Count the instructions of insts[i, n) that are `eq` to `ins`, added to `k`.
def xa_be_a64_csp_count_eq_insts(insts, i, n, ins, k):
    if (i >= n):
        return k
    elif al_eq(xa_air_v_inst_at(insts, i), ins):
        return xa_be_a64_csp_count_eq_insts(insts, al_wrap((i + 1)), n, ins, al_wrap((k + 1)))
    else:
        return xa_be_a64_csp_count_eq_insts(insts, al_wrap((i + 1)), n, ins, k)

# True when no candidate call in insts[i, n) (a cold block's instructions) is an instruction object shared with another
# position of `blocks`; the emitter binds a call to its save plan by object identity, so sharing turns conversion off.
def xa_be_a64_csp_cold_unshared_p(insts, i, n, blocks, nb):
    if (i >= n):
        return True
    elif al_truthy((
        lambda ins:
            (
                al_bool((xa_be_a64_csp_count_eq(blocks, 0, nb, ins, 0) > 1))
                if al_truthy(xa_be_a64_csp_call_op_p(xa_be_a64_op_str(xa_air_inst_op(ins))))
                else None
            )
    )(xa_air_v_inst_at(insts, i))):
        return None
    else:
        return xa_be_a64_csp_cold_unshared_p(insts, al_wrap((i + 1)), n, blocks, nb)

# True when every cold block of [i, n) satisfies xa-be-a64-csp-cold-unshared-p.
def xa_be_a64_csp_blks_unshared_p(blocks, i, n):
    if (i >= n):
        return True
    elif al_truthy((
        lambda blk:
            (
                (
                    al_bool((not al_truthy(xa_be_a64_csp_cold_unshared_p(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)), blocks, n))))
                    if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))
                    else None
                )
                if pairp(xa_air_blk_attrs(blk))
                else None
            )
    )(xa_air_v_blk_at(blocks, i))):
        return None
    else:
        return xa_be_a64_csp_blks_unshared_p(blocks, al_wrap((i + 1)), n)

# Function-level gate of A1 cold-safepoint calls: no handler, catch or arena region, no ISR or preemptive-ACR attribute,
# and no cold candidate call sharing its instruction object with another position.
def xa_be_a64_cold_csp_ok_p(air_fn):
    attrs = xa_air_fn_attrs(air_fn)
    blocks = xa_air_fn_blocks(air_fn)
    nb = xa_air_v_nblks(blocks)
    return (
        (
            (
                xa_be_a64_csp_blks_unshared_p(blocks, 0, nb)
                if al_truthy(xa_be_a64_csp_blks_ok_p(blocks, 0, nb))
                else None
            )
            if (not al_truthy(xa_air_v_has_attr_p(attrs, "acr-preempt")))
            else None
        )
        if (not al_truthy(xa_air_v_has_attr_p(attrs, "isr")))
        else None
    )

# Compile-mode gate of A1 cold-safepoint calls: off for the O(N) fast allocator and sandboxed compiles (`fast-ra-p`,
# the sandbox flag) and for every ACR compile (preemptive by its cflags, cooperative by the ACR builtin closure labels
# xa-acr-rt-bclo-fn-lbls adds to its function label map), whose cold calls stay ordinary calls.
def xa_be_a64_csp_mode_ok_p(cmod, fast_ra_p, fn_lbl_map):
    return al_bool((not (al_truthy(fast_ra_p) or
        al_truthy(xa_cmod_sandbox_p(cmod)) or
        al_truthy(xa_cmod_acr_preempt_p(cmod)) or
        ((not (fn_lbl_map is None)) and
            (not numberp(fn_lbl_map)) and
            (not (fn_lbl_map.get("__acr_b_self") is None))))))

# Turn the MIR of a `call`, `call.u` or `call.rt` in a cold block into a cold safepoint (flag 256, no clobbers) when its
# safepoint bit `1` survived NHR demotion and its call bit `2` is set; every other instruction is returned unchanged.
def xa_be_a64_mir_cold_call(op, mi):
    fl = xa_air_ra_minst_flags(mi)
    if (al_num_eq((fl & 259), 3) and al_truthy(xa_be_a64_csp_call_op_p(op))):
        return xa_air_ra_mk_minst(mi[0], mi[1], mi[2], None, (fl | 256))
    else:
        return mi

# Save entries bound to the AIR call object `ins` in the frame's cold-safepoint call sites, or nil.
def xa_be_a64_csp_site_saves(sites, ins):
    if (sites is None):
        return None
    elif al_eq(head(head(sites)), ins):
        return tail(head(sites))
    else:
        return xa_be_a64_csp_site_saves(tail(sites), ins)

# Walk insts[i, n) of one block starting at linear position `bstart`: `(sites . bound)` with each call whose position
# `bstart + 2*(i+1)` holds a plan entry in `pm` consed onto `sites`, and every bound position (call or `l.alloc`)
# counted in `bound`.
def xa_be_a64_csp_sites_insts(insts, i, n, bstart, pm, sites, bound):
    if (i >= n):
        return cons(sites, bound)
    else:
        ipos = al_wrap((bstart + al_wrap((2 * al_wrap((i + 1))))))
        saves = pm.get(ipos)
        if (saves is None):
            return xa_be_a64_csp_sites_insts(insts, al_wrap((i + 1)), n, bstart, pm, sites, bound)
        else:
            ins = xa_air_v_inst_at(insts, i)
            op = xa_be_a64_op_str(xa_air_inst_op(ins))
            if al_truthy(xa_be_a64_csp_call_op_p(op)):
                return xa_be_a64_csp_sites_insts(insts, al_wrap((i + 1)), n, bstart, pm, cons(cons(ins, saves), sites), al_wrap((bound + 1)))
            elif al_equal(op, "l.alloc"):
                return xa_be_a64_csp_sites_insts(insts, al_wrap((i + 1)), n, bstart, pm, sites, al_wrap((bound + 1)))
            else:
                return xa_be_a64_csp_sites_insts(insts, al_wrap((i + 1)), n, bstart, pm, sites, bound)

# Walk blocks [i, n) with xa-be-a64-csp-sites-insts using the RA block spans `spans`.
def xa_be_a64_csp_sites_blks(blocks, i, n, spans, pm, acc):
    if (i >= n):
        return acc
    else:
        bs = spans.get(i)
        insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i))
        return xa_be_a64_csp_sites_blks(blocks, al_wrap((i + 1)), n, spans, pm, (
            acc
            if (bs is None)
            else xa_be_a64_csp_sites_insts(insts, 0, xa_air_v_ninsts(insts), head(bs), pm, head(acc), tail(acc))
        ))

# Bind every cold-safepoint call of `air-fn` to its RA save entries: `((ins . saves) ...)`, nil without a save plan.
# Fails the compile when a plan position names no `l.alloc` and no A1 call, so a plan can never be silently dropped.
def xa_be_a64_csp_call_sites(air_fn, ra_res):
    plan = xa_air_ra_res_save_plan(ra_res)
    if (plan is None):
        return None
    else:
        pm = xa_be_a64_save_plan_map(plan, {})
        blocks = xa_air_fn_blocks(air_fn)
        r = xa_be_a64_csp_sites_blks(blocks, 0, xa_air_v_nblks(blocks), xa_air_ra_ivinfo_blk_spans(xa_air_ra_res_ivinfo(ra_res)), pm, cons(None, 0))
        if al_num_eq(tail(r), al_len(pm)):
            return head(r)
        else:
            raise RuntimeError(("A64 cold safepoint: save plan position bound to no l.alloc or call in " + xa_air_fn_name(air_fn)))

# Collect all rodata pool labels referenced by `adr-lbl`/`adrp`/`add-lo12` in AArch64 MIR `insts`.
def xa_be_a64_t2_collect_ro_lbls(insts, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else None)
        lbl = (nth(2, ins) if ((al_eq(op, sym("adr-lbl")) or al_eq(op, sym("adrp"))) and
            (xa_list_len(ins) >= 3) and
            stringp(nth(2, ins))) else (nth(3, ins) if (al_eq(op, sym("add-lo12")) and (xa_list_len(ins) >= 4) and stringp(nth(3, ins))) else None))
        return xa_be_a64_t2_collect_ro_lbls(tail(insts), (map_put(acc, lbl, True) if stringp(lbl) else acc))

# Scan reversed `xcmdata` for immutable 8B AArch64 pool entries `(50) (0 lbl) (46 bits)` whose `lbl` is in `want`.
def xa_be_a64_t2_rodata_scan(xs, want, seen, acc):
    if (xs is None):
        return acc
    else:
        d0 = head(xs)
        r1 = tail(xs)
        if (pairp(d0) and
            al_eq(head(d0), 46) and
            numberp(head(tail(d0))) and
            pairp(r1) and
            pairp(head(r1)) and
            al_eq(head(head(r1)), 0) and
            stringp(head(tail(head(r1)))) and
            (head(tail(head(r1))) in want) and
            (not (head(tail(head(r1))) in seen)) and
            pairp(tail(r1)) and
            al_equal(head(tail(r1)), [50])):
            lbl = head(tail(head(r1)))
            bits = head(tail(d0))
            row = (" (" + (xa_ir_sexp_esc(lbl) + (" " + (str(bits) + ")"))))
            return xa_be_a64_t2_rodata_scan(tail(r1), want, map_put(seen, lbl, True), (row + acc))
        else:
            return xa_be_a64_t2_rodata_scan(r1, want, seen, acc)

# Format optional ` (rodata (LBL BITS) ...)` evidence section for AArch64 rodata constants referenced in `ir-list`.
def xa_be_a64_t2_fmt_rodata(ir_list, xcmdata):
    if (xcmdata is None):
        return ""
    else:
        want = xa_be_a64_t2_collect_ro_lbls(ir_list, {})
        if al_num_eq(al_len(want), 0):
            return ""
        else:
            rows = xa_be_a64_t2_rodata_scan(xcmdata, want, {}, "")
            if al_equal(rows, ""):
                return ""
            else:
                return (" (rodata" + (rows + ")"))

# Root symbol of AArch64 MIR dumps: the versioned `xa-air-a64-mir-dump-v2` whose entries carry mandatory evidence.
def xa_be_a64_mir_dump_root():
    return "xa-air-a64-mir-dump-v2"

# Text appended to one AArch64 dump entry for AIR function `afn`, MIR `ir-list` and `xcmdata`: combines the `csp-v1`
# section with xa-be-a64-tier2-dump-ev and optional `(rodata ...)` for Tier-2 out-slot pool constants.
def xa_be_a64_mir_dump_ev_data(afn, ir_list, xcmdata):
    t2 = ("" if (afn is None) else xa_be_a64_tier2_dump_ev(afn, ir_list))
    csp = xa_be_a64_csp_ev_text(xa_air_list_to_vec(ir_list))
    ro = (
        xa_be_a64_t2_fmt_rodata(ir_list, xcmdata)
        if ((not al_equal(t2, "")) and (xa_be_a64_tier2_out_bytes(afn) > 0))
        else ""
    )
    return (" (ev 1 " + (csp + (")" if al_equal(t2, "") else (" " + (t2 + (ro + ")"))))))

# Text appended to one AArch64 dump entry for AIR function `afn` and its final MIR `ir-list` without rodata pool data.
def xa_be_a64_mir_dump_ev(afn, ir_list):
    return xa_be_a64_mir_dump_ev_data(afn, ir_list, None)

# Header of a Typed Alien-S AArch64 MIR dump in `mode`: the versioned `-v2` root with no AIR-H and no AIR-L text (the
# verified module `air-l` is a privileged Layer-0 module, which alien-ir-verify refuses to check as user AIR-L), so its
# entries carry the AIR-free csp-v1 evidence (empty binding, no site).
def xa_be_a64_mir_dump_head(mode, air_h, air_l):
    return ("(xa-air-a64-mir-dump-v2 \"" + (mode + "\" nil nil\n"))

# True for a machine instruction that ends a straight-line run: a label, branch, call, return or trap.
def xa_be_a64_csp_ev_cut_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("brk")):
        return True
    else:
        return None

# Noreturn routine set of the evidence (`bl` of one followed by `brk #0` is a `(rt trap)`): every `rt_err_*` except
# returning `rt_err_i64_msg`, plus the bounds, divide, stack, fuel, capability, out-of-memory and fatal traps.
def xa_be_a64_csp_ev_noreturn_p(lbl):
    return (
        (
            al_or(
                (string_eq_at(lbl, 0, "rt_err_") if (al_len(lbl) >= 7) else None),
                lambda: (
                    al_equal(lbl, "rt_prim_oob") or
                    (
                        al_equal(lbl, "rt_prim_oob_val") or
                        (
                            al_equal(lbl, "rt_div_zero") or
                            (
                                al_equal(lbl, "rt_sb_stack_err") or
                                (
                                    al_equal(lbl, "rt_sandbox_fuel_err") or
                                    (
                                        al_equal(lbl, "rt_sb_cap_err") or
                                        (al_equal(lbl, "rt_gc_oom") or al_equal(lbl, "rt_fatal_str"))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if (not al_equal(lbl, "rt_err_i64_msg"))
            else None
        )
        if stringp(lbl)
        else None
    )

# Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k) of a prologue region (xzr is 0), or -1
# when unknown; an `add`/`sub` into `r` forgets it.
def xa_be_a64_csp_ev_const(v, i, k, r, acc):
    if al_num_eq(r, 31):
        return 0
    elif (i >= k):
        return acc
    else:
        ins = al_at(v, i)
        return xa_be_a64_csp_ev_const(v, al_wrap((i + 1)), k, r, (al_wrap((nth(2, ins) << (al_wrap((16 * nth(3, ins))) & 63))) if (al_eq(head(ins), sym("movz")) and al_equal(nth(1, ins), r)) else ((al_wrap((acc - (acc & al_wrap((65535 << (al_wrap((16 * nth(3, ins))) & 63)))))) | al_wrap((nth(2, ins) << (al_wrap((16 * nth(3, ins))) & 63)))) if (al_eq(head(ins), sym("movk")) and al_equal(nth(1, ins), r) and (acc >= 0)) else (-1 if ((al_eq(head(ins), sym("add-i")) or
                al_eq(head(ins), sym("sub-i")) or
                al_eq(head(ins), sym("sub-i12"))) and
            al_equal(nth(1, ins), r)) else acc))))

# Index of the first `(stp-pre 29 30 31 -2)` frame push in v[i, n), or -1.
def xa_be_a64_csp_ev_push(v, i, n):
    if (i >= n):
        return -1
    elif al_equal(al_at(v, i), [sym("stp-pre"), 29, 30, 31, -2]):
        return i
    else:
        return xa_be_a64_csp_ev_push(v, al_wrap((i + 1)), n)

# `(base lo . hi)` byte span of a store (stur/str x/d/w/h/b/s/q, stp-off, stp-d-off, stp-q-off), else nil.
def xa_be_a64_csp_ev_st_span(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")):
        return cons(nth(2, ins), cons(nth(3, ins), al_wrap((nth(3, ins) + 8))))
    elif al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-s")):
        return cons(nth(2, ins), cons(nth(3, ins), al_wrap((nth(3, ins) + 4))))
    elif al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")):
        return cons(nth(2, ins), cons(nth(3, ins), al_wrap((nth(3, ins) + 2))))
    elif al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")):
        return cons(nth(2, ins), cons(nth(3, ins), al_wrap((nth(3, ins) + 1))))
    elif al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")):
        return cons(nth(2, ins), cons(nth(3, ins), al_wrap((nth(3, ins) + 16))))
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")):
        return cons(nth(3, ins), cons(al_wrap((8 * nth(4, ins))), al_wrap((al_wrap((8 * nth(4, ins))) + 16))))
    elif al_equal(__xar_case_k, sym("stp-q-off")):
        return cons(nth(3, ins), cons(al_wrap((16 * nth(4, ins))), al_wrap((al_wrap((16 * nth(4, ins))) + 32))))
    else:
        return None

# Association pair of key `k` in alist `xs`, or nil.
def xa_be_a64_csp_ev_assq(k, xs):
    if (xs is None):
        return None
    elif al_equal(head(head(xs)), k):
        return head(xs)
    else:
        return xa_be_a64_csp_ev_assq(k, tail(xs))

# `(lo . hi)` x29-relative span of store `ins` under the x29-derived address registers `xb`, or nil.
def xa_be_a64_csp_ev_fspan(ins, xb):
    sp = xa_be_a64_csp_ev_st_span(ins)
    base = (head(sp) if pairp(sp) else -1)
    hit = xa_be_a64_csp_ev_assq(base, xb)
    adj = (0 if al_equal(base, 29) else (tail(hit) if pairp(hit) else None))
    if (adj is None):
        return None
    else:
        return cons(al_wrap((adj + head(tail(sp)))), al_wrap((adj + tail(tail(sp)))))

# `xb` without the entries of register `r` (order kept).
def xa_be_a64_csp_ev_xb_drop(r, xb):
    return xa_be_a64_csp_ev_xb_drop_acc(r, xb, None)

# Tail loop of xa-be-a64-csp-ev-xb-drop accumulating the kept entries in reverse on `acc`.
def xa_be_a64_csp_ev_xb_drop_acc(r, xb, acc):
    if (xb is None):
        return reverse(acc)
    elif al_equal(head(head(xb)), r):
        return xa_be_a64_csp_ev_xb_drop_acc(r, tail(xb), acc)
    else:
        return xa_be_a64_csp_ev_xb_drop_acc(r, tail(xb), cons(head(xb), acc))

# `xb` after a prologue-region instruction: `add-i`/`sub-i`/`add-i12`/`sub-i12 x16|x17, base, #imm` from x29 or a
# recorded x16/x17 frame address record a frame address (`i12` forms shifted by 12); any other write of x16/x17
# forgets one. alien-ir-verify tracks the same addresses.
def xa_be_a64_csp_ev_xb_step(ins, xb):
    op = head(ins)
    d = nth(1, ins)
    sc = (4096 if (al_eq(op, sym("add-i12")) or al_eq(op, sym("sub-i12"))) else 1)
    b = (None if (not numberp(nth(2, ins))) else (0 if al_num_eq(nth(2, ins), 29) else (lambda h: (tail(h) if pairp(h) else None))(xa_be_a64_csp_ev_assq(nth(2, ins), xb))))
    if (not (al_equal(d, 16) or al_equal(d, 17))):
        return xb
    elif ((not (b is None)) and (al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12")))):
        return cons(cons(d, al_wrap((b + al_wrap((sc * nth(3, ins)))))), xa_be_a64_csp_ev_xb_drop(d, xb))
    elif ((not (b is None)) and (al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12")))):
        return cons(cons(d, al_wrap((b - al_wrap((sc * nth(3, ins)))))), xa_be_a64_csp_ev_xb_drop(d, xb))
    elif pairp(xa_be_a64_csp_ev_st_span(ins)):
        return xb
    else:
        return xa_be_a64_csp_ev_xb_drop(d, xb)

# True when vector register `r` holds a nil vector at `j`: its last `v-dup-gpr` in v(p, j] reads a GPR holding 7.
def xa_be_a64_csp_ev_vnil_p(v, p, j, r):
    if (j <= p):
        return None
    elif al_truthy((lambda ins: (al_eq(head(ins), sym("v-dup-gpr")) and al_equal(nth(2, ins), r)))(al_at(v, j))):
        return al_bool(al_num_eq(xa_be_a64_csp_ev_const(v, al_wrap((p + 1)), j, nth(3, al_at(v, j)), -1), 7))
    else:
        return xa_be_a64_csp_ev_vnil_p(v, p, al_wrap((j - 1)), r)

# True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
# `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
def xa_be_a64_csp_ev_pro_src_ok(v, p, i, r, woff):
    if (not numberp(r)):
        return None
    elif (al_num_eq(r, 31) or ((r >= 19) and (r <= 25))):
        return True
    elif (al_num_eq(r, 16) or al_num_eq(r, 17)):
        c = xa_be_a64_csp_ev_const(v, al_wrap((p + 1)), i, r, -1)
        if al_equal(woff, -8):
            return al_bool((c >= 0))
        else:
            return al_bool(al_num_eq(c, 7))
    else:
        return None

# True for a callee-saved FP register `d8..d15`.
def xa_be_a64_csp_ev_fpsave_p(r):
    return (numberp(r) and (al_bool((r >= 8)) and al_bool((r <= 15))))

# True for a non-store instruction of the frame-setup sequence: frame pointer and stack adjustments, `x16`/`x17`
# constants and frame addresses, and the nil vector.
def xa_be_a64_csp_ev_pro_op_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("mov-rr")):
        return al_equal(ins, [sym("mov-rr"), 29, 31])
    elif al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("sub-i12")):
        return (
            (al_equal(nth(1, ins), 31) and al_equal(nth(2, ins), 31)) or
            ((al_equal(nth(1, ins), 16) or al_equal(nth(1, ins), 17)) and al_equal(nth(2, ins), 29))
        )
    elif al_equal(__xar_case_k, sym("add-i")):
        return ((al_equal(nth(1, ins), 16) or al_equal(nth(1, ins), 17)) and al_equal(nth(2, ins), 29))
    elif al_equal(__xar_case_k, sym("sub-ext")):
        return (al_equal(nth(1, ins), 31) and al_equal(nth(2, ins), 31))
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")):
        return (al_equal(nth(1, ins), 16) or al_equal(nth(1, ins), 17))
    elif al_equal(__xar_case_k, sym("v-dup-gpr")):
        return (al_equal(nth(3, ins), 16) or al_equal(nth(3, ins), 17))
    else:
        return None

# True for the instruction at `i` of the prologue region of the push at `p` (`xb`: x29-derived address registers): a
# frame-setup operation (xa-be-a64-csp-ev-pro-op-p), a frame store of prologue sources (xa-be-a64-csp-ev-pro-src-ok,
# `d8..d15`, nil vectors) or the uncounted `stp Rt, xzr, [x29, #-16]` raw save. alien-ir-verify recognizes the same
# region.
def xa_be_a64_csp_ev_pro_p(v, p, i, xb):
    ins = al_at(v, i)
    fs = xa_be_a64_csp_ev_fspan(ins, xb)
    w0 = (head(fs) if pairp(fs) else None)
    w1 = (al_wrap((head(fs) + 8)) if pairp(fs) else None)
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")):
        return (xa_be_a64_csp_ev_pro_src_ok(v, p, i, nth(1, ins), w0) if pairp(fs) else None)
    elif al_equal(__xar_case_k, sym("stp-off")):
        return (
            (
                True
                if (al_equal(nth(2, ins), 31) and al_equal(nth(3, ins), 29) and al_equal(nth(4, ins), -2))
                else (
                    xa_be_a64_csp_ev_pro_src_ok(v, p, i, nth(2, ins), w1)
                    if al_truthy(xa_be_a64_csp_ev_pro_src_ok(v, p, i, nth(1, ins), w0))
                    else None
                )
            )
            if pairp(fs)
            else None
        )
    elif al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-d")):
        return (xa_be_a64_csp_ev_fpsave_p(nth(1, ins)) if pairp(fs) else None)
    elif al_equal(__xar_case_k, sym("stp-d-off")):
        return (
            (
                xa_be_a64_csp_ev_fpsave_p(nth(2, ins))
                if al_truthy(xa_be_a64_csp_ev_fpsave_p(nth(1, ins)))
                else None
            )
            if pairp(fs)
            else None
        )
    elif al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("str-q")):
        return (xa_be_a64_csp_ev_vnil_p(v, p, al_wrap((i - 1)), nth(1, ins)) if pairp(fs) else None)
    elif al_equal(__xar_case_k, sym("stp-q-off")):
        return (
            (
                xa_be_a64_csp_ev_vnil_p(v, p, al_wrap((i - 1)), nth(2, ins))
                if al_truthy(xa_be_a64_csp_ev_vnil_p(v, p, al_wrap((i - 1)), nth(1, ins)))
                else None
            )
            if pairp(fs)
            else None
        )
    else:
        return xa_be_a64_csp_ev_pro_op_p(ins)

# First index at or after `i` outside the prologue region of the push at `p`, or n.
def xa_be_a64_csp_ev_pro_end(v, p, i, n, xb):
    if (i >= n):
        return n
    elif al_truthy(xa_be_a64_csp_ev_pro_p(v, p, i, xb)):
        return xa_be_a64_csp_ev_pro_end(v, p, al_wrap((i + 1)), n, xa_be_a64_csp_ev_xb_step(al_at(v, i), xb))
    else:
        return i

# Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1.
def xa_be_a64_csp_ev_hdr(v, i, e, xb):
    if (i >= e):
        return -1
    else:
        fs = xa_be_a64_csp_ev_fspan(al_at(v, i), xb)
        if (pairp(fs) and (head(fs) < 0) and (tail(fs) > -8)):
            return i
        else:
            return xa_be_a64_csp_ev_hdr(v, al_wrap((i + 1)), e, xa_be_a64_csp_ev_xb_step(al_at(v, i), xb))

# Index of the last store into `[x29 - 8*(N+1), x29)` in the region v[i, e), at least `last`.
def xa_be_a64_csp_ev_pend(v, i, e, nn, last, xb):
    if (i >= e):
        return last
    else:
        fs = xa_be_a64_csp_ev_fspan(al_at(v, i), xb)
        return xa_be_a64_csp_ev_pend(v, al_wrap((i + 1)), e, nn, (
            i
            if (pairp(fs) and (head(fs) < 0) and (tail(fs) > al_wrap((-8 * al_wrap((nn + 1))))))
            else last
        ), xa_be_a64_csp_ev_xb_step(al_at(v, i), xb))

# Slot count written by the header store at `h` (push at `p`): the constant of `Rt2` of `stp Rt1, Rt2, [x29, #-16]`
# or of `Rt` of `stur Rt, [x29, #-8]`, else 0.
def xa_be_a64_csp_ev_hdr_count(v, p, h):
    ins = al_at(v, h)
    if (al_eq(head(ins), sym("stp-off")) and al_equal(nth(3, ins), 29) and al_equal(nth(4, ins), -2)):
        return xa_be_a64_csp_ev_const(v, al_wrap((p + 1)), h, nth(2, ins), -1)
    elif (al_eq(head(ins), sym("stur-x")) and al_equal(nth(2, ins), 29) and al_equal(nth(3, ins), -8)):
        return xa_be_a64_csp_ev_const(v, al_wrap((p + 1)), h, nth(1, ins), -1)
    else:
        return 0

# `(N . PEND)` of the first counted prologue region of v[i, n) (from a frame push): the slot count its header writes
# and the index of its last footprint store, or `(0 . -1)` when no region writes a count (frameless, uncounted, bare
# trap pads).
def xa_be_a64_csp_ev_frame_from(v, i, n):
    p = xa_be_a64_csp_ev_push(v, i, n)
    e = (-1 if (p < 0) else xa_be_a64_csp_ev_pro_end(v, p, al_wrap((p + 1)), n, None))
    h = (-1 if (p < 0) else xa_be_a64_csp_ev_hdr(v, al_wrap((p + 1)), e, None))
    nn = (0 if (h < 0) else xa_be_a64_csp_ev_hdr_count(v, p, h))
    if (p < 0):
        return cons(0, -1)
    elif (nn > 0):
        return cons(nn, xa_be_a64_csp_ev_pend(v, al_wrap((p + 1)), e, nn, h, None))
    else:
        return xa_be_a64_csp_ev_frame_from(v, al_wrap((p + 1)), n)

# `(N . PEND)` of machine vector `v` (xa-be-a64-csp-ev-frame-from over the whole vector).
def xa_be_a64_csp_ev_frame(v):
    return xa_be_a64_csp_ev_frame_from(v, 0, al_len(v))

# True when v[i, ...) reaches `ret` through straight-line code, with no label, call, trap or branch.
def xa_be_a64_csp_ev_ret_ahead_p(v, i, n):
    if (i >= n):
        return None
    elif al_eq(head(al_at(v, i)), sym("ret")):
        return True
    elif al_truthy(xa_be_a64_csp_ev_cut_p(al_at(v, i))):
        return None
    else:
        return xa_be_a64_csp_ev_ret_ahead_p(v, al_wrap((i + 1)), n)

# True when the instructions after the `bl rt_b_error` at `k - 1` are the stage-slot scrub (`movz x16, #7`, X stores
# of x16 to the frame, single, pair or through the far-offset `sub x17, x29, #k` address) followed by the exact
# forwarding epilogue of xa-be-a64-emit-mv-fwd-epilogue (`ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker
# forward, `L:`) and straight-line code to `ret`. alien-ir-verify applies the same rule.
def xa_be_a64_csp_ev_fwd_p(v, k, n):
    j = xa_be_a64_csp_ev_scrub_end(v, k, n)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    xa_be_a64_csp_ev_ret_ahead_p(v, al_wrap((j + 6)), n)
                                    if al_equal(al_at(v, al_wrap((j + 5))), [sym("lbl"), nth(2, al_at(v, al_wrap((j + 2))))])
                                    else None
                                )
                                if al_equal(al_at(v, al_wrap((j + 4))), [sym("str-x"), 16, 28, 224])
                                else None
                            )
                            if al_equal(al_at(v, al_wrap((j + 3))), [sym("ldr-x"), 16, 29, 0])
                            else None
                        )
                        if al_equal(nth(1, al_at(v, al_wrap((j + 2)))), "ne")
                        else None
                    )
                    if al_eq(head(al_at(v, al_wrap((j + 2)))), sym("bcond"))
                    else None
                )
                if al_equal(al_at(v, al_wrap((j + 1))), [sym("cmp-r"), 16, 29])
                else None
            )
            if al_equal(al_at(v, j), [sym("ldr-x"), 16, 28, 224])
            else None
        )
        if (al_wrap((j + 5)) < n)
        else None
    )

# Index after the stage-slot scrub starting at `k` (xa-be-a64-csp-ev-fwd-p).
def xa_be_a64_csp_ev_scrub_end(v, k, n):
    if (k >= n):
        return k
    else:
        ins = al_at(v, k)
        if al_equal(ins, [sym("movz"), 16, 7, 0]):
            return xa_be_a64_csp_ev_scrub_end(v, al_wrap((k + 1)), n)
        elif ((al_eq(head(ins), sym("stur-x")) or al_eq(head(ins), sym("str-x"))) and
            al_equal(nth(1, ins), 16) and
            al_equal(nth(2, ins), 29)):
            return xa_be_a64_csp_ev_scrub_end(v, al_wrap((k + 1)), n)
        elif (al_eq(head(ins), sym("stp-off")) and
            al_equal(nth(1, ins), 16) and
            al_equal(nth(2, ins), 16) and
            al_equal(nth(3, ins), 29)):
            return xa_be_a64_csp_ev_scrub_end(v, al_wrap((k + 1)), n)
        elif ((al_eq(head(ins), sym("sub-i")) or al_eq(head(ins), sym("sub-i12"))) and
            al_equal(nth(1, ins), 17) and
            al_equal(nth(2, ins), 29) and
            (al_wrap((k + 1)) < n) and
            al_truthy((
                lambda nx:
                    (
                        (al_eq(head(nx), sym("stur-x")) or al_eq(head(nx), sym("str-x"))) and
                        (al_equal(nth(1, nx), 16) and al_equal(nth(2, nx), 17))
                    )
            )(al_at(v, al_wrap((k + 1)))))):
            return xa_be_a64_csp_ev_scrub_end(v, al_wrap((k + 2)), n)
        else:
            return k

# Origin text of the call at index `k` of `v` (`n` instructions): `(rt trap)`, `(rt trap-user)`, `(rt alloc)`,
# `(call "sym")` or `(icall)`.
def xa_be_a64_csp_ev_origin(v, k, n):
    ins = al_at(v, k)
    tgt = nth(1, ins)
    if al_eq(head(ins), sym("blr")):
        return "(icall)"
    elif (al_truthy(xa_be_a64_csp_ev_noreturn_p(tgt)) and
        (al_wrap((k + 1)) < n) and
        al_eq(head(al_at(v, al_wrap((k + 1)))), sym("brk"))):
        return "(rt trap)"
    elif (al_equal(tgt, "rt_b_error") and al_truthy(xa_be_a64_csp_ev_fwd_p(v, al_wrap((k + 1)), n))):
        return "(rt trap-user)"
    elif al_equal(tgt, "rt_alloc"):
        return "(rt alloc)"
    elif stringp(tgt):
        return ("(call " + (xa_ir_sexp_esc(tgt) + ")"))
    else:
        return "(icall)"

# Text of the `(calls ...)` records of every `bl` / `blr` in v[i, n), accumulated in reverse on `acc`.
def xa_be_a64_csp_ev_calls(v, i, n, acc):
    if (i >= n):
        return acc
    else:
        op = head(al_at(v, i))
        if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
            o = xa_be_a64_csp_ev_origin(v, i, n)
            return xa_be_a64_csp_ev_calls(v, al_wrap((i + 1)), n, cons(
                (" (" + (str(i) + (" " + (o + (" 0)" if al_truthy(string_eq_at(o, 0, "(rt trap")) else " 1)"))))),
                acc
            ))
        else:
            return xa_be_a64_csp_ev_calls(v, al_wrap((i + 1)), n, acc)

# True for a caller-saved register `(kind . id)` a save plan may hold (`x0..x15`, `d0..d7`, `d16..d31`).
def xa_be_a64_csp_ev_cs_p(kind, r):
    return (
        (
            (
                al_bool((r <= 15))
                if al_eq(kind, sym("x"))
                else (al_bool((r <= 31)) and (al_bool((r <= 7)) or al_bool((r >= 16))))
            )
            if (r >= 0)
            else None
        )
        if numberp(r)
        else None
    )

# `xb` (x29-relative address registers) after `ins`: moves and immediate adds and subtracts from x29 or a recorded
# register record an exact offset (`i12` forms shifted by 12), any other write of a register drops it, labels clear all.
def xa_be_a64_csp_ev_axb(ins, xb):
    op = head(ins)
    d = nth(1, ins)
    b = (
        (
            0
            if al_num_eq(nth(2, ins), 29)
            else (lambda h: (tail(h) if pairp(h) else None))(xa_be_a64_csp_ev_assq(nth(2, ins), xb))
        )
        if numberp(nth(2, ins))
        else None
    )
    k = (al_wrap((nth(3, ins) * 4096)) if (al_eq(op, sym("add-i12")) or al_eq(op, sym("sub-i12"))) else (nth(3, ins) if (al_eq(op, sym("add-i")) or al_eq(op, sym("sub-i"))) else 0))
    if al_eq(op, sym("lbl")):
        return None
    elif (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
        return None
    elif (numberp(d) and
        (d < 29) and
        (not (b is None)) and
        (al_eq(op, sym("mov-rr")) or al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12")))):
        return cons(cons(d, al_wrap((b + k))), xa_be_a64_csp_ev_xb_drop(d, xb))
    elif (numberp(d) and
        (d < 29) and
        (not (b is None)) and
        (al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12")))):
        return cons(cons(d, al_wrap((b - k))), xa_be_a64_csp_ev_xb_drop(d, xb))
    elif (numberp(d) and
        pairp(xa_be_a64_csp_ev_assq(d, xb)) and
        (not pairp(xa_be_a64_csp_ev_st_span(ins)))):
        return xa_be_a64_csp_ev_xb_drop(d, xb)
    else:
        return xb

# Frame span vectors `(vec stores loads)` of v[j, n): `stores[j] = (lo . hi)` and `loads[j] = (off . width)` for the
# frame accesses through x29 or an adjacent x29-relative address register (alien-ir-verify recognizes the same spans).
def xa_be_a64_csp_ev_spans(v, j, n, xb, sa, la):
    if (j >= n):
        return [xa_air_list_to_vec(reverse(sa)), xa_air_list_to_vec(reverse(la))]
    else:
        ins = al_at(v, j)
        ss = xa_be_a64_csp_ev_st_span(ins)
        sb = (
            (
                0
                if al_equal(head(ss), 29)
                else (lambda h: (tail(h) if pairp(h) else None))(xa_be_a64_csp_ev_assq(head(ss), xb))
            )
            if pairp(ss)
            else None
        )
        ls = xa_be_a64_csp_ev_ld_span(ins)
        lb = (
            (
                0
                if al_equal(head(ls), 29)
                else (lambda h: (tail(h) if pairp(h) else None))(xa_be_a64_csp_ev_assq(head(ls), xb))
            )
            if pairp(ls)
            else None
        )
        return xa_be_a64_csp_ev_spans(v, al_wrap((j + 1)), n, xa_be_a64_csp_ev_axb(ins, xb), cons(
            (None if (sb is None) else cons(al_wrap((sb + head(tail(ss)))), al_wrap((sb + tail(tail(ss)))))),
            sa
        ), cons((None if (lb is None) else cons(al_wrap((lb + head(tail(ls)))), tail(tail(ls)))), la))

# True for a multi-value receiver label or branch to one (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks
# across.
def xa_be_a64_csp_ev_mv_cut_p(ins):
    l = (nth(1, ins) if al_eq(head(ins), sym("lbl")) else (nth(1, ins) if (al_eq(head(ins), sym("b")) or al_eq(head(ins), sym("b-far"))) else (nth(2, ins) if (al_eq(head(ins), sym("bcond")) or al_eq(head(ins), sym("bcond-far"))) else None)))
    return (
        al_or(
            string_eq_at(l, 0, ".Lmvsng_"),
            lambda: al_or(string_eq_at(l, 0, ".Lmvdon_"), lambda: string_eq_at(l, 0, ".Lmv8n_"))
        )
        if stringp(l)
        else None
    )

# True for an instruction that ends a site scan (a cut other than a multi-value receiver label or branch).
def xa_be_a64_csp_ev_scut_p(ins):
    return (
        al_bool((not al_truthy(xa_be_a64_csp_ev_mv_cut_p(ins))))
        if al_truthy(xa_be_a64_csp_ev_cut_p(ins))
        else None
    )

# Entries `((kind id off) ...)` of the caller-saved registers that the 8-byte frame access at `j` stores (`ld-p` nil)
# or loads (`ld-p` t), from the span vectors `sp`: X and D singles and pairs.
def xa_be_a64_csp_ev_acc_ents(v, sp, j, ld_p):
    ins = al_at(v, j)
    op = head(ins)
    s = al_vec_ref(al_vec_ref(sp, (1 if al_truthy(ld_p) else 0)), j)
    xs = ([sym("ldur-x"), sym("ldr-x")] if al_truthy(ld_p) else [sym("stur-x"), sym("str-x")])
    ds = ([sym("ldur-d"), sym("ldr-d")] if al_truthy(ld_p) else [sym("stur-d"), sym("str-d")])
    kind = (sym("x") if al_truthy(member(op, xs)) else (sym("d") if al_truthy(member(op, ds)) else (sym("xp") if al_eq(op, (sym("ldp-off") if al_truthy(ld_p) else sym("stp-off"))) else (sym("dp") if al_eq(op, (sym("ldp-d-off") if al_truthy(ld_p) else sym("stp-d-off"))) else None))))
    if ((kind is None) or (not pairp(s))):
        return None
    elif (al_eq(kind, sym("x")) or al_eq(kind, sym("d"))):
        if al_truthy(xa_be_a64_csp_ev_cs_p(kind, nth(1, ins))):
            return [[kind, nth(1, ins), head(s)]]
        else:
            return None
    else:
        k = (sym("x") if al_eq(kind, sym("xp")) else sym("d"))
        e1 = ([[k, nth(1, ins), head(s)]] if al_truthy(xa_be_a64_csp_ev_cs_p(k, nth(1, ins))) else None)
        if al_truthy(xa_be_a64_csp_ev_cs_p(k, nth(2, ins))):
            return cons([k, nth(2, ins), al_wrap((head(s) + 8))], e1)
        else:
            return e1

# Saved entries of v[i, k), accumulated on `acc`.
def xa_be_a64_csp_ev_saves(v, sp, i, k, acc):
    if (i >= k):
        return acc
    else:
        return xa_be_a64_csp_ev_saves(v, sp, al_wrap((i + 1)), k, xa_append_fast(xa_be_a64_csp_ev_acc_ents(v, sp, i, None), acc))

# First index of the site scan containing `k` (just after the previous site cut).
def xa_be_a64_csp_ev_run_start(v, k):
    if ((k < 0) or al_truthy(xa_be_a64_csp_ev_scut_p(al_at(v, k)))):
        return al_wrap((k + 1))
    else:
        return xa_be_a64_csp_ev_run_start(v, al_wrap((k - 1)))

# True when the span `s` (`(lo . hi)`, or `(off . width)` when `w-p`) overlaps the word `[off, off + 8)`.
def xa_be_a64_csp_ev_sp_hits_p(s, off, w_p):
    return (
        pairp(s) and
        (
            al_bool((head(s) < al_wrap((off + 8)))) and
            al_bool(((al_wrap((head(s) + tail(s))) if al_truthy(w_p) else tail(s)) > off))
        )
    )

# `(base off . width)` of an immediate-offset load (single, pair, acquire), else nil.
def xa_be_a64_csp_ev_ld_span(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")):
        return cons(nth(2, ins), cons(nth(3, ins), 8))
    elif al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")):
        return cons(nth(2, ins), cons(nth(3, ins), 4))
    elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")):
        return cons(nth(2, ins), cons(nth(3, ins), 2))
    elif al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")):
        return cons(nth(2, ins), cons(nth(3, ins), 1))
    elif al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")):
        return cons(nth(2, ins), cons(nth(3, ins), 16))
    elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-d-off")):
        return cons(nth(3, ins), cons(al_wrap((8 * nth(4, ins))), 16))
    elif al_equal(__xar_case_k, sym("ldp-q-off")):
        return cons(nth(3, ins), cons(al_wrap((16 * nth(4, ins))), 32))
    else:
        return None

# Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1.
def xa_be_a64_csp_ev_word_src(v, sp, j, off):
    ins = al_at(v, j)
    s = al_vec_ref(sp[0], j)
    if (not pairp(s)):
        return -1
    elif ((al_eq(head(ins), sym("stur-x")) or al_eq(head(ins), sym("str-x"))) and
        al_num_eq(head(s), off)):
        return nth(1, ins)
    elif (al_eq(head(ins), sym("stp-off")) and al_num_eq(head(s), off)):
        return nth(1, ins)
    elif (al_eq(head(ins), sym("stp-off")) and al_num_eq(al_wrap((head(s) + 8)), off)):
        return nth(2, ins)
    else:
        return -1

# Index of the last store to the word `off` in v[s, j], or -1.
def xa_be_a64_csp_ev_last_store(sp, j, s, off):
    if (j < s):
        return -1
    elif al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_vec_ref(sp[0], j), off, None)):
        return j
    else:
        return xa_be_a64_csp_ev_last_store(sp, al_wrap((j - 1)), s, off)

# True when no load in v[i, k) reads the word `off`.
def xa_be_a64_csp_ev_no_load_p(sp, i, k, off):
    if (i >= k):
        return True
    elif al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_vec_ref(sp[1], i), off, True)):
        return None
    else:
        return xa_be_a64_csp_ev_no_load_p(sp, al_wrap((i + 1)), k, off)

# Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1.
def xa_be_a64_csp_ev_first_touch(v, sp, j, n, off, any_p):
    if ((j >= n) or al_truthy(xa_be_a64_csp_ev_scut_p(al_at(v, j)))):
        return -1
    elif ((al_truthy(any_p) and al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_vec_ref(sp[1], j), off, True))) or
        al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_vec_ref(sp[0], j), off, None))):
        return j
    else:
        return xa_be_a64_csp_ev_first_touch(v, sp, al_wrap((j + 1)), n, off, any_p)

# True when entry `e` = `(kind id off)` is a cold-safepoint save of the `bl` at `k` (run start `s`): its word's last
# store before the call is the save and no load reads it before the call, the first access after the call is the
# reload, and (GC slot, `gc-p`) the first store after the reload is the nil scrub from `x16` / `x17`.
def xa_be_a64_csp_ev_site_p(v, sp, k, s, n, e, gc_p):
    off = nth(2, e)
    si = xa_be_a64_csp_ev_last_store(sp, al_wrap((k - 1)), s, off)
    ri = (
        xa_be_a64_csp_ev_first_touch(v, sp, al_wrap((k + 1)), n, off, True)
        if ((si >= 0) and
            al_truthy(member(e, xa_be_a64_csp_ev_acc_ents(v, sp, si, None))) and
            al_truthy(xa_be_a64_csp_ev_no_load_p(sp, al_wrap((si + 1)), k, off)))
        else -1
    )
    ok = (member(e, xa_be_a64_csp_ev_acc_ents(v, sp, ri, True)) if (ri >= 0) else None)
    sc = (
        xa_be_a64_csp_ev_first_touch(v, sp, al_wrap((ri + 1)), n, off, None)
        if (al_truthy(ok) and al_truthy(gc_p))
        else 0
    )
    if (not al_truthy(ok)):
        return None
    elif (not al_truthy(gc_p)):
        return True
    elif (sc < 0):
        return None
    else:
        r = xa_be_a64_csp_ev_word_src(v, sp, sc, off)
        return (
            xa_be_a64_csp_ev_nil_src_p(v, al_wrap((sc - 1)), k, r)
            if (al_equal(r, 16) or al_equal(r, 17))
            else None
        )

# True when GPR `r` holds nil at the scrub store after `lo` (the call): scanning back from `j`, a `(movz r 7 0)` comes before any
# instruction other than a store or an address computation into another register that names `r` (a syntactic rule
# alien-ir-verify applies identically).
def xa_be_a64_csp_ev_nil_src_p(v, j, lo, r):
    if (j <= lo):
        return None
    elif al_equal(al_at(v, j), [sym("movz"), r, 7, 0]):
        return True
    elif pairp(xa_be_a64_csp_ev_st_span(al_at(v, j))):
        return xa_be_a64_csp_ev_nil_src_p(v, al_wrap((j - 1)), lo, r)
    elif al_equal(nth(1, al_at(v, j)), r):
        return None
    else:
        return xa_be_a64_csp_ev_nil_src_p(v, al_wrap((j - 1)), lo, r)

# Class of a plan entry `(kind id off)`: `fp` for a D register, `val` for a counted GC slot word, `raw` otherwise.
def xa_be_a64_csp_ev_class(e, nn):
    if al_eq(nth(0, e), sym("d")):
        return "fp"
    elif ((nn > 0) and (nth(2, e) <= -16) and (nth(2, e) >= al_wrap((-8 * al_wrap((nn + 1)))))):
        return "val"
    else:
        return "raw"

# Plan entries of the saved entries `ss` of the `bl` at `k` (run start `s`) that are cold-safepoint saves, deduplicated.
def xa_be_a64_csp_ev_plan(ss, v, sp, k, s, n, nn, acc):
    if (ss is None):
        return acc
    else:
        e = head(ss)
        return xa_be_a64_csp_ev_plan(tail(ss), v, sp, k, s, n, nn, (
            cons(e, acc)
            if ((not al_truthy(member(e, acc))) and
                al_truthy(xa_be_a64_csp_ev_site_p(v, sp, k, s, n, e, al_equal(xa_be_a64_csp_ev_class(e, nn), "val"))))
            else acc
        ))

# Text of plan entries `es`, accumulated on `acc`.
def xa_be_a64_csp_ev_plan_text(es, nn, acc):
    if (es is None):
        return acc
    else:
        e = head(es)
        return xa_be_a64_csp_ev_plan_text(tail(es), nn, cons(
            (" (\"" + (str(nth(0, e)) + (str(nth(1, e)) + ("\" " + (xa_be_a64_csp_ev_class(e, nn) + (" " + (str(nth(2, e)) + ")"))))))),
            acc
        ))

# Text of the `(site ...)` records of every `bl` in v[i, n) outside `skip` (the ordinary AIR calls, whose frame
# stores and loads are spills) with a non-empty recognized save plan, on `acc`.
def xa_be_a64_csp_ev_sites(v, sp, i, n, nn, acc, skip):
    if (i >= n):
        return acc
    elif (al_eq(head(al_at(v, i)), sym("bl")) and (not (i in skip))):
        s = xa_be_a64_csp_ev_run_start(v, al_wrap((i - 1)))
        pl = xa_be_a64_csp_ev_plan(xa_be_a64_csp_ev_saves(v, sp, s, i, None), v, sp, i, s, n, nn, None)
        return xa_be_a64_csp_ev_sites(v, sp, al_wrap((i + 1)), n, nn, (
            acc
            if (pl is None)
            else cons(
                (" (site " + (str(i) + (" (plan" + (xa_join_rev(xa_be_a64_csp_ev_plan_text(pl, nn, None)) + "))")))),
                acc
            )
        ), skip)
    else:
        return xa_be_a64_csp_ev_sites(v, sp, al_wrap((i + 1)), n, nn, acc, skip)

# Full `(csp-v1 ...)` section text of one machine vector `v`.
def xa_be_a64_csp_ev_text(v):
    n = al_len(v)
    fp = xa_be_a64_csp_ev_frame(v)
    calls = xa_be_a64_csp_ev_calls(v, 0, n, None)
    sites = xa_be_a64_csp_ev_sites(v, xa_be_a64_csp_ev_spans(v, 0, n, None, None, None), 0, n, head(fp), None, {})
    return ("(csp-v1 " + (str(head(fp)) + (" " + (str(tail(fp)) + (" (imap) (def) (use) (calls" + (xa_join_rev(calls) + (")" + (xa_join_rev(sites) + ")"))))))))

