# [Alien pure view (python) | 196 fns, 0 structs | 0 effectful]
from __future__ import annotations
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

# List of x86-64 register names, labels, or symbol strings.
type XaBeX64StrList = list[str]

# List of 64-bit integer register IDs, offsets, or immediates for x86-64 codegen.
type XaBeX64I64List = list[int]

# Pair of 64-bit integers representing x86-64 offsets, bounds, or register pairs.
type XaBeX64I64Pair = tuple[int, int]

# Map from integer vreg or slot indices to 64-bit stack frame offsets.
type XaBeX64SlotMap = dict[int, int]

# Association list pairing physical register names with saved stack offsets.
type XaBeX64RegOffList = list[tuple[str, int]]

# Generic association list mapping keys of type `k` to values of type `v`.
type XaBeX64Alist[K, V] = list[tuple[K, V]]

# Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
# ([-2^60, 2^60 - 1]) so immediate constants can avoid heap bigint boxing.
def xa_be_x64_fixnum_fits(n):
    return (al_bool((n >= -1152921504606846976)) and al_bool((n <= 1152921504606846975)))

# Check whether a signed integer fits in x86-64's sign-extended imm32/disp32
# encoding window ([-2^31, 2^31 - 1]) for compact ALU and memory forms.
def xa_be_x64_i32_fits(n):
    return (al_bool((n >= -2147483648)) and al_bool((n <= 2147483647)))

# Round a non-negative byte size up to the next multiple of the alignment
# boundary for stack frames, SIMD spill slots, and static data objects.
def xa_be_x64_align_up(n: int, align: int) -> int:
    if ((align <= 1) or (n <= 0)):
        if (n < 0):
            return 0
        else:
            return n
    else:
        rem = (n % align)
        if al_num_eq(rem, 0):
            return n
        else:
            return al_wrap((n + al_wrap((align - rem))))

# Return the larger of two fixnums; used when sizing per-function staging slots.
def xa_be_x64_max2(a: int, b: int) -> int:
    if (a >= b):
        return a
    else:
        return b

# Structural membership predicate over a list; used to avoid forbidden scratch
# registers when picking temporary GPRs or XMM registers.
def xa_be_x64_in_list_p[A](x: A, xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_be_x64_in_list_p(x, tail(xs))

# Tail-recursive accumulator that joins diagnostic items with "; " separators.
def xa_be_x64_join_errs_loop(errs, acc):
    if (errs is None):
        return acc
    elif pairp(errs):
        s = (head(errs) if stringp(head(errs)) else format_sexp(head(errs)))
        return xa_be_x64_join_errs_loop(tail(errs), (s if al_equal(acc, "") else xa_cat3(acc, "; ", s)))
    else:
        if stringp(errs):
            return errs
        else:
            return format_sexp(errs)

# Format a list of verification or checker error objects into one diagnostic string.
def xa_be_x64_join_errs(errs):
    return xa_be_x64_join_errs_loop(errs, "")

# Convert an ASCII code point for '0'-'9', 'a'-'f', or 'A'-'F' to 0..15, or -1.
def xa_be_x64_hex_digit(cc: int) -> int:
    if ((cc >= 48) and (cc <= 57)):
        return al_wrap((cc - 48))
    elif ((cc >= 97) and (cc <= 102)):
        return al_wrap((10 + al_wrap((cc - 97))))
    elif ((cc >= 65) and (cc <= 70)):
        return al_wrap((10 + al_wrap((cc - 65))))
    else:
        return -1

# Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
def xa_be_x64_parse_hex_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        d = xa_be_x64_hex_digit(al_at(s, i))
        if (d < 0):
            return acc
        else:
            return xa_be_x64_parse_hex_loop(s, al_wrap((i + 1)), n, ((acc * 16) + d))

# Reinterpret an unsigned 64-bit integer above INT64_MAX as a signed two's-complement i64.
def xa_be_x64_u64_to_i64(u):
    if (u > 9223372036854775807):
        return (u - 18446744073709551616)
    else:
        return u

# Parse a "0x..." hex float bit-pattern literal into a signed 64-bit bit pattern.
def xa_be_x64_parse_hex_i64(s):
    return xa_be_x64_u64_to_i64(xa_be_x64_parse_hex_loop(s, 2, al_len(s), 0))

# Map symbolic IEEE-754 special float literals (+inf, -inf, nan) to their
# signed 64-bit bit patterns for static f64 boxing and immediate loads.
def xa_be_x64_float_special_bits(s):
    low = string_downcase(s)
    if (al_equal(low, "inf") or al_equal(low, "+inf")):
        return 9218868437227405312
    elif al_equal(low, "-inf"):
        return -4503599627370496
    elif al_equal(low, "nan"):
        return 9221120237041090560
    else:
        return None

# Push vector elements in reverse index order onto the quote-normalizer work stack.
def xa_be_x64_norm_qval_push_vec(v, i, n, stk):
    if (i < 0):
        return stk
    else:
        return xa_be_x64_norm_qval_push_vec(v, al_wrap((i - 1)), n, cons([sym("eval"), al_vec_ref(v, i)], stk))

# Convert a compile-time map literal into an association list for quote serialization.
def xa_be_x64_norm_qval_map_alist[Tk, Tv](ks: list[Tk], m: dict[Tk, Tv], acc: XaBeX64Alist[Tk, Tv]) -> XaBeX64Alist[Tk, Tv]:
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xa_be_x64_norm_qval_map_alist(tail(ks), m, cons(cons(k, m.get(k)), acc))

# Iterative stack machine that rewrites maps and vectors inside quoted AIR data
# into tagged __xa_map_lit / __xa_vec_lit lists consumable by xa-cmod-add-quote.
def xa_be_x64_norm_qval_loop(stk, valstk):
    if (stk is None):
        if pairp(valstk):
            return head(valstk)
        else:
            return None
    else:
        cmd = head(stk)
        rem = tail(stk)
        tag = head(cmd)
        if al_eq(tag, sym("eval")):
            x = nth(1, cmd)
            if mapp(x):
                alist = xa_be_x64_norm_qval_map_alist(map_keys(x), x, None)
                return xa_be_x64_norm_qval_loop(cons([sym("eval"), alist], cons([sym("mkmap")], rem)), valstk)
            elif vecp(x):
                n = al_len(x)
                return xa_be_x64_norm_qval_loop(xa_be_x64_norm_qval_push_vec(x, al_wrap((n - 1)), n, cons([sym("mkvec"), n], rem)), valstk)
            elif pairp(x):
                return xa_be_x64_norm_qval_loop(cons([sym("eval"), head(x)], cons([sym("eval"), tail(x)], cons([sym("mkcons")], rem))), valstk)
            else:
                return xa_be_x64_norm_qval_loop(rem, cons(x, valstk))
        elif al_eq(tag, sym("mkcons")):
            d = head(valstk)
            a = head(tail(valstk))
            return xa_be_x64_norm_qval_loop(rem, cons(cons(a, d), tail(tail(valstk))))
        elif al_eq(tag, sym("mkmap")):
            return xa_be_x64_norm_qval_loop(rem, cons(cons(sym("__xa_map_lit"), head(valstk)), tail(valstk)))
        elif al_eq(tag, sym("mkvec")):
            return xa_be_x64_norm_qval_take(nth(1, cmd), rem, valstk, None)
        else:
            return xa_be_x64_norm_qval_loop(rem, valstk)

# Pop k normalized elements off the value stack and wrap them in a __xa_vec_lit form.
def xa_be_x64_norm_qval_take(k, rem, valstk, acc):
    if (k <= 0):
        return xa_be_x64_norm_qval_loop(rem, cons(cons(sym("__xa_vec_lit"), acc), valstk))
    else:
        return xa_be_x64_norm_qval_take(al_wrap((k - 1)), rem, tail(valstk), cons(head(valstk), acc))

# Normalize a quoted constant datum (pairs, vectors, maps) for module quote interning.
def xa_be_x64_norm_qval(x):
    return xa_be_x64_norm_qval_loop([[sym("eval"), x]], None)

# Resolve an AIR function name to its x86-64 code label, defaulting to "xfn_<name>".
def xa_be_x64_fn_lbl(fname, fn_lbl_map):
    h = (None if (fn_lbl_map is None) else fn_lbl_map.get(fname))
    if (h is None):
        return ("xfn_" + fname)
    else:
        return nth(0, h)

# Resolve a function or __xa_b_ builtin name to its static closure label, keeping
# builtin closure lookup immune to user-function label map hijacking.
def xa_be_x64_clo_lbl(fname, fn_lbl_map):
    if ((al_len(fname) >= 7) and al_equal(al_sub(fname, 0, 7), "__xa_b_")):
        bi = xa_builtin_info(al_sub(fname, 7, al_len(fname)))
        if (not (bi is None)):
            return nth(2, bi)
        else:
            return None
    else:
        h = (None if (fn_lbl_map is None) else fn_lbl_map.get(fname))
        if (not (h is None)):
            return nth(1, h)
        else:
            bi = xa_builtin_info(fname)
            if (not (bi is None)):
                return nth(2, bi)
            else:
                return ("xclo_" + fname)

# Look up a compiled function's declared fixed arity in the function label table, or -1.
def xa_be_x64_fn_arity(fname, fn_lbl_map):
    h = (None if (fn_lbl_map is None) else fn_lbl_map.get(fname))
    if (h is None):
        return -1
    else:
        return nth(2, h)

# Return all 25 caller-saved x86-64 registers (9 GPRs + 16 XMMs) clobbered
# across C/runtime ABI calls.
def xa_be_x64_c_clobbers() -> XaBeX64StrList:
    return [
        "rax",
        "rcx",
        "rdx",
        "rsi",
        "rdi",
        "r8",
        "r9",
        "r10",
        "r11",
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14",
        "xmm15"
    ]

# Identify runtime entry points that use the variadic (argc, argv_ptr) ABI
# instead of fixed SysV argument registers (O(1) char-bucketed dispatch).
def xa_be_x64_rt_variadic_p(rt_name: str) -> bool:
    if ((al_len(rt_name) < 8) or
        (not al_num_eq(al_at(rt_name, 3), 98)) or
        (not al_num_eq(al_at(rt_name, 4), 95))):
        return None
    else:
        __xar_case_k = al_at(rt_name, 5)
        if al_equal(__xar_case_k, 97):
            return (
                al_equal(rt_name, "rt_b_append") or
                (al_equal(rt_name, "rt_b_apply") or al_equal(rt_name, "rt_b_add"))
            )
        elif al_equal(__xar_case_k, 101):
            return al_equal(rt_name, "rt_b_error")
        elif al_equal(__xar_case_k, 102):
            return (al_equal(rt_name, "rt_b_funcall") or al_equal(rt_name, "rt_b_fx_sub_v"))
        elif al_equal(__xar_case_k, 108):
            return al_equal(rt_name, "rt_b_list")
        elif al_equal(__xar_case_k, 109):
            return (al_equal(rt_name, "rt_b_mul") or al_equal(rt_name, "rt_b_map_new"))
        elif al_equal(__xar_case_k, 112):
            return (al_equal(rt_name, "rt_b_print") or al_equal(rt_name, "rt_b_print_err"))
        elif al_equal(__xar_case_k, 115):
            return (al_equal(rt_name, "rt_b_string_append") or al_equal(rt_name, "rt_b_sub"))
        elif al_equal(__xar_case_k, 118):
            return al_equal(rt_name, "rt_b_vec")
        elif al_equal(__xar_case_k, 120):
            return (
                al_equal(rt_name, "rt_b_xa_jit_sandbox") or
                (
                    al_equal(rt_name, "rt_b_xa_jit_sandbox_stats") or
                    al_equal(rt_name, "rt_b_xa_jit_sandbox_isolated")
                )
            )
        else:
            return None

# Classify x86-64 non-allocating FFI runtime helpers: shared portable FFI nogc leaves plus the 3 x86-64 BMI2 leaves.
# local
def xa_be_x64_ffi_nogc_p(nm):
    return al_or(
        xa_air_ffi_nogc_p(nm),
        lambda: (
            al_equal(nm, "rt_ffi_bmi2_probe") or
            (al_equal(nm, "rt_ffi_leb128_dec_bmi2") or al_equal(nm, "rt_ffi_leb128_enc_bmi2"))
        )
    )

# Whitelist runtime routines proven not to trigger GC so call.rt sites can omit
# safepoint flags and avoid forcing a counted GC frame (O(1) char-bucketed dispatch).
def xa_be_x64_rt_nogc_p(rt_name: str) -> bool:
    if (al_len(rt_name) < 6):
        return None
    elif (al_equal(rt_name, "rt_w1d_in_nursery") or
        al_equal(rt_name, "rt_w1d_vec_writable") or
        al_equal(rt_name, "rt_w1d_hash_seed") or
        al_equal(rt_name, "rt_err_i32_rng") or
        al_equal(rt_name, "rt_err_u8_rng")):
        return True
    elif al_truthy(xa_be_x64_fpx_soft_nogc_p(rt_name)):
        return True
    elif al_truthy(xa_word_rt_nogc_p(rt_name)):
        return True
    elif (al_num_eq(al_at(rt_name, 3), 98) and al_num_eq(al_at(rt_name, 4), 95)):
        __xar_case_k = al_at(rt_name, 5)
        if al_equal(__xar_case_k, 98):
            return (
                al_equal(rt_name, "rt_b_bytes_byte") or
                (
                    al_equal(rt_name, "rt_b_bytes_u32_at") or
                    (
                        al_equal(rt_name, "rt_b_bytes_find_byte") or
                        (
                            al_equal(rt_name, "rt_b_bytes_find_non_ascii") or
                            (
                                al_equal(rt_name, "rt_b_bytes_skip_ws") or
                                (
                                    al_equal(rt_name, "rt_b_bytes_find_html_special") or
                                    (
                                        al_equal(rt_name, "rt_b_bytes_find_byte_in") or
                                        (
                                            al_equal(rt_name, "rt_b_bytes_scan_atom") or
                                            (
                                                al_equal(rt_name, "rt_b_bytes_find_json_special") or
                                                al_equal(rt_name, "rt_b_bytes_skip_json_ws")
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 99):
            return (al_equal(rt_name, "rt_b_char_code") or al_equal(rt_name, "rt_b_char_code_at"))
        elif al_equal(__xar_case_k, 101):
            return (al_equal(rt_name, "rt_b_eq") or al_equal(rt_name, "rt_b_equal"))
        elif al_equal(__xar_case_k, 102):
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
                                                            al_equal(rt_name, "rt_b_fxor") or
                                                            (
                                                                al_equal(rt_name, "rt_b_fxxor") or
                                                                (
                                                                    al_equal(rt_name, "rt_b_fxshl") or
                                                                    (
                                                                        al_equal(rt_name, "rt_b_fxshr") or
                                                                        (
                                                                            al_equal(rt_name, "rt_b_fx_sub_v") or
                                                                            (
                                                                                al_equal(rt_name, "rt_b_functionp") or
                                                                                (
                                                                                    al_equal(rt_name, "rt_b_futurep") or
                                                                                    (
                                                                                        al_equal(rt_name, "rt_b_f64p") or
                                                                                        (
                                                                                            al_equal(rt_name, "rt_b_f64_vecp") or
                                                                                            (
                                                                                                al_equal(rt_name, "rt_b_f32_vecp") or
                                                                                                (
                                                                                                    al_equal(rt_name, "rt_b_f64_vec_len") or
                                                                                                    (
                                                                                                        al_equal(rt_name, "rt_b_f32_vec_len") or
                                                                                                        (
                                                                                                            al_equal(rt_name, "rt_b_f64_lt") or
                                                                                                            (
                                                                                                                al_equal(rt_name, "rt_b_f64_gt") or
                                                                                                                (
                                                                                                                    al_equal(rt_name, "rt_b_f64_eq") or
                                                                                                                    (al_equal(rt_name, "rt_b_f64_vec_sum_u") or al_equal(rt_name, "rt_b_f64_vec_dot_u"))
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
        elif al_equal(__xar_case_k, 103):
            return (al_equal(rt_name, "rt_b_gt") or al_equal(rt_name, "rt_b_ge"))
        elif al_equal(__xar_case_k, 105):
            return (
                al_equal(rt_name, "rt_b_i64_vecp") or
                (
                    al_equal(rt_name, "rt_b_i32_vecp") or
                    (
                        al_equal(rt_name, "rt_b_i64_vec_len") or
                        (al_equal(rt_name, "rt_b_i32_vec_len") or al_equal(rt_name, "rt_b_i32_vec_ref"))
                    )
                )
            )
        elif al_equal(__xar_case_k, 108):
            return (
                al_equal(rt_name, "rt_b_len") or
                (
                    al_equal(rt_name, "rt_b_length") or
                    (al_equal(rt_name, "rt_b_lt") or al_equal(rt_name, "rt_b_le"))
                )
            )
        elif al_equal(__xar_case_k, 109):
            return (
                al_equal(rt_name, "rt_b_map_get") or
                (
                    al_equal(rt_name, "rt_b_map_has") or
                    (
                        al_equal(rt_name, "rt_b_map_len") or
                        (
                            al_equal(rt_name, "rt_b_mapp") or
                            (
                                al_equal(rt_name, "rt_b_map_get_raw") or
                                (
                                    al_equal(rt_name, "rt_b_map_has_raw") or
                                    (
                                        al_equal(rt_name, "rt_b_map_get_sym_raw") or
                                        (
                                            al_equal(rt_name, "rt_b_map_has_sym_raw") or
                                            (al_equal(rt_name, "rt_b_map_get_id_sub") or al_equal(rt_name, "rt_b_map_get_str_sub"))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 110):
            return (
                al_equal(rt_name, "rt_b_null") or
                (
                    al_equal(rt_name, "rt_b_not") or
                    (
                        al_equal(rt_name, "rt_b_numberp") or
                        (al_equal(rt_name, "rt_b_num_eq") or al_equal(rt_name, "rt_b_nth"))
                    )
                )
            )
        elif al_equal(__xar_case_k, 112):
            return (al_equal(rt_name, "rt_b_pairp") or al_equal(rt_name, "rt_b_pidp"))
        elif al_equal(__xar_case_k, 114):
            return (
                al_equal(rt_name, "rt_b_recv_stash_take") or
                (al_equal(rt_name, "rt_b_recv_stash_put") or al_equal(rt_name, "rt_b_recv_deadline"))
            )
        elif al_equal(__xar_case_k, 115):
            return (
                al_equal(rt_name, "rt_b_symbolp") or
                (
                    al_equal(rt_name, "rt_b_stringp") or
                    (
                        al_equal(rt_name, "rt_b_slicep") or
                        (
                            al_equal(rt_name, "rt_b_string_length") or
                            (
                                al_equal(rt_name, "rt_b_slice_len") or
                                (
                                    al_equal(rt_name, "rt_b_string_eq_at") or
                                    (
                                        al_equal(rt_name, "rt_b_string_find") or
                                        (
                                            al_equal(rt_name, "rt_b_slice_ref") or
                                            (
                                                al_equal(rt_name, "rt_b_slice_eq") or
                                                (al_equal(rt_name, "rt_b_shm_ring_attach") or al_equal(rt_name, "rt_b_shm_ring_close"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 117):
            return (
                al_equal(rt_name, "rt_b_u8_vecp") or
                (
                    al_equal(rt_name, "rt_b_u8_vec_len") or
                    (
                        al_equal(rt_name, "rt_b_u8_vec_ref") or
                        (
                            al_equal(rt_name, "rt_b_u8_vec_find") or
                            (al_equal(rt_name, "rt_b_u8_vec_sum") or al_equal(rt_name, "rt_b_unix_close"))
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 118):
            return (al_equal(rt_name, "rt_b_vecp") or al_equal(rt_name, "rt_b_vec_len"))
        else:
            return None
    else:
        __xar_case_k = al_at(rt_name, 3)
        if al_equal(__xar_case_k, 97):
            return (
                al_equal(rt_name, "rt_arena_enter") or
                (
                    al_equal(rt_name, "rt_arena_exit_mv") or
                    (al_equal(rt_name, "rt_arena_unwind_to") or al_equal(rt_name, "rt_arena_unwind_to_depth"))
                )
            )
        elif al_equal(__xar_case_k, 98):
            return al_equal(rt_name, "rt_big_cmp_abs")
        elif al_equal(__xar_case_k, 99):
            return (
                al_equal(rt_name, "rt_cmp") or
                (al_equal(rt_name, "rt_cmp_i") or al_equal(rt_name, "rt_crc32c_hw"))
            )
        elif al_equal(__xar_case_k, 101):
            return (al_equal(rt_name, "rt_equal_bool") or al_equal(rt_name, "rt_el_core"))
        elif al_equal(__xar_case_k, 102):
            return (
                True
                if al_equal(rt_name, "rt_f64_unbox")
                else (
                    True
                    if al_equal(rt_name, "rt_f64_from_i64_u")
                    else (
                        True
                        if al_equal(rt_name, "rt_f64_both")
                        else (True if al_equal(rt_name, "rt_fatal_str") else xa_be_x64_ffi_nogc_p(rt_name))
                    )
                )
            )
        elif al_equal(__xar_case_k, 109):
            return al_equal(rt_name, "rt_map_get_str_range")
        elif al_equal(__xar_case_k, 114):
            return (al_equal(rt_name, "rt_rem_slot") or al_equal(rt_name, "rt_ryu_ent_mv"))
        elif al_equal(__xar_case_k, 115):
            return (
                al_equal(rt_name, "rt_slice_chk") or
                (
                    al_equal(rt_name, "rt_str_range_eq") or
                    (al_equal(rt_name, "rt_sha256_blocks_shani") or al_equal(rt_name, "rt_sha1_blocks_shani"))
                )
            )
        elif al_equal(__xar_case_k, 118):
            return (al_equal(rt_name, "rt_val_to_i64") or al_equal(rt_name, "rt_val_to_raw_i64"))
        elif al_equal(__xar_case_k, 120):
            return (
                al_equal(rt_name, "rt_x64_detect_avx2_fma") or
                (
                    al_equal(rt_name, "rt_x64_detect_avx512vl_dq") or
                    (al_equal(rt_name, "rt_x64_detect_sse41") or al_equal(rt_name, "rt_x64_detect_sha_ni"))
                )
            )
        else:
            return None

# `rt_b_*` arity-lookup helper for the low char buckets 'a'..'i' (handles 'a','b','c','e','f','g','h','i').
def xa_be_x64_rt_fixed_arity_b_lo(rt_name, c5):
    __xar_case_k = c5
    if al_equal(__xar_case_k, 97):
        if (al_equal(rt_name, "rt_b_at") or
            al_equal(rt_name, "rt_b_assoc") or
            al_equal(rt_name, "rt_b_append_file")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 98):
        if (al_equal(rt_name, "rt_b_bytes_byte") or
            al_equal(rt_name, "rt_b_bytes_u32") or
            al_equal(rt_name, "rt_b_bytes_u64") or
            al_equal(rt_name, "rt_b_bytes_concat")):
            return 1
        elif (al_equal(rt_name, "rt_b_bytes_u32_at") or
            al_equal(rt_name, "rt_b_bytes_u64_at") or
            al_equal(rt_name, "rt_b_bytes_i64_at") or
            al_equal(rt_name, "rt_b_bytes_skip_ws") or
            al_equal(rt_name, "rt_b_bytes_find_non_ascii") or
            al_equal(rt_name, "rt_b_bytes_find_html_special") or
            al_equal(rt_name, "rt_b_bytes_scan_atom")):
            return 2
        elif (al_equal(rt_name, "rt_b_bytes_patch_u32") or
            al_equal(rt_name, "rt_b_bytes_write_file") or
            al_equal(rt_name, "rt_b_bytes_find_byte")):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 99):
        if al_equal(rt_name, "rt_b_cons"):
            return 2
        elif (al_equal(rt_name, "rt_b_car") or
            al_equal(rt_name, "rt_b_cdr") or
            al_equal(rt_name, "rt_b_cadr") or
            al_equal(rt_name, "rt_b_cddr") or
            al_equal(rt_name, "rt_b_caar") or
            al_equal(rt_name, "rt_b_cdar") or
            al_equal(rt_name, "rt_b_char_code")):
            return 1
        elif al_equal(rt_name, "rt_b_char_code_at"):
            return 2
        elif al_equal(rt_name, "rt_b_cli_args"):
            return 0
        else:
            return -1
    elif al_equal(__xar_case_k, 101):
        if (al_equal(rt_name, "rt_b_eq") or
            al_equal(rt_name, "rt_b_equal") or
            al_equal(rt_name, "rt_b_elt")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 102):
        if (al_equal(rt_name, "rt_b_fx_add") or
            al_equal(rt_name, "rt_b_fx_sub") or
            al_equal(rt_name, "rt_b_fx_mul") or
            al_equal(rt_name, "rt_b_fx_div") or
            al_equal(rt_name, "rt_b_fx_mod") or
            al_equal(rt_name, "rt_b_fx_lt") or
            al_equal(rt_name, "rt_b_fx_gt") or
            al_equal(rt_name, "rt_b_fx_le") or
            al_equal(rt_name, "rt_b_fx_ge") or
            al_equal(rt_name, "rt_b_fx_eq") or
            al_equal(rt_name, "rt_b_fxand") or
            al_equal(rt_name, "rt_b_fxor") or
            al_equal(rt_name, "rt_b_fxxor") or
            al_equal(rt_name, "rt_b_fxshl") or
            al_equal(rt_name, "rt_b_fxshr") or
            al_equal(rt_name, "rt_b_f64_add") or
            al_equal(rt_name, "rt_b_f64_sub") or
            al_equal(rt_name, "rt_b_f64_mul") or
            al_equal(rt_name, "rt_b_f64_div") or
            al_equal(rt_name, "rt_b_f64_lt") or
            al_equal(rt_name, "rt_b_f64_gt") or
            al_equal(rt_name, "rt_b_f64_eq") or
            al_equal(rt_name, "rt_b_f64_vec_ref") or
            al_equal(rt_name, "rt_b_f64_vec_dot") or
            al_equal(rt_name, "rt_b_f64_vec_dot_u") or
            al_equal(rt_name, "rt_b_f64_vec_add") or
            al_equal(rt_name, "rt_b_f64_vec_mul") or
            al_equal(rt_name, "rt_b_f64_vec_scale") or
            al_equal(rt_name, "rt_b_f32_vec_make") or
            al_equal(rt_name, "rt_b_f32_vec_ref") or
            al_equal(rt_name, "rt_b_f32_vec_dot") or
            al_equal(rt_name, "rt_b_f32_vec_add") or
            al_equal(rt_name, "rt_b_f32_vec_scale")):
            return 2
        elif (al_equal(rt_name, "rt_b_functionp") or
            al_equal(rt_name, "rt_b_futurep") or
            al_equal(rt_name, "rt_b_f64p") or
            al_equal(rt_name, "rt_b_f64_vecp") or
            al_equal(rt_name, "rt_b_f32_vecp") or
            al_equal(rt_name, "rt_b_f64") or
            al_equal(rt_name, "rt_b_f64_i64") or
            al_equal(rt_name, "rt_b_f64_to_int") or
            al_equal(rt_name, "rt_b_f64_to_str") or
            al_equal(rt_name, "rt_b_f64_sqrt") or
            al_equal(rt_name, "rt_b_f64_floor") or
            al_equal(rt_name, "rt_b_f64_ceil") or
            al_equal(rt_name, "rt_b_f64_trunc") or
            al_equal(rt_name, "rt_b_format_sexp") or
            al_equal(rt_name, "rt_b_format_program") or
            al_equal(rt_name, "rt_b_force") or
            al_equal(rt_name, "rt_b_future") or
            al_equal(rt_name, "rt_b_f64_vec_from_list") or
            al_equal(rt_name, "rt_b_f64_vec_len") or
            al_equal(rt_name, "rt_b_f64_vec_sum") or
            al_equal(rt_name, "rt_b_f64_vec_sum_u") or
            al_equal(rt_name, "rt_b_f64_vec_scale_u") or
            al_equal(rt_name, "rt_b_f32_vec_from_list") or
            al_equal(rt_name, "rt_b_f32_vec_len") or
            al_equal(rt_name, "rt_b_f32_vec_sum")):
            return 1
        elif al_equal(rt_name, "rt_b_f64_vec_axpy_u"):
            return 2
        elif (al_equal(rt_name, "rt_b_f64_vec_axpy") or
            al_equal(rt_name, "rt_b_f64_vec_set") or
            al_equal(rt_name, "rt_b_f32_vec_set")):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 103):
        if (al_equal(rt_name, "rt_b_gt") or al_equal(rt_name, "rt_b_ge")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 104):
        if al_equal(rt_name, "rt_b_hmac_sha256"):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 105):
        if (al_equal(rt_name, "rt_b_int") or
            al_equal(rt_name, "rt_b_i64_vecp") or
            al_equal(rt_name, "rt_b_i32_vecp") or
            al_equal(rt_name, "rt_b_i64_vec_from_list") or
            al_equal(rt_name, "rt_b_i64_vec_len") or
            al_equal(rt_name, "rt_b_i64_vec_sum") or
            al_equal(rt_name, "rt_b_i32_vec_from_list") or
            al_equal(rt_name, "rt_b_i32_vec_len") or
            al_equal(rt_name, "rt_b_i32_vec_sum")):
            return 1
        elif (al_equal(rt_name, "rt_b_i64_vec_make") or
            al_equal(rt_name, "rt_b_i64_vec_ref") or
            al_equal(rt_name, "rt_b_i32_vec_make") or
            al_equal(rt_name, "rt_b_i32_vec_ref") or
            al_equal(rt_name, "rt_b_i32_vec_add") or
            al_equal(rt_name, "rt_b_i32_vec_dot")):
            return 2
        elif (al_equal(rt_name, "rt_b_i64_vec_set") or al_equal(rt_name, "rt_b_i32_vec_set")):
            return 3
        else:
            return -1
    else:
        return -1

# `rt_b_*` arity-lookup helper for the high char buckets 'l'..'x' (handles 'l','m','n','p','r','s','u','v','w','x').
def xa_be_x64_rt_fixed_arity_b_hi(rt_name, c5):
    __xar_case_k = c5
    if al_equal(__xar_case_k, 108):
        if (al_equal(rt_name, "rt_b_len") or al_equal(rt_name, "rt_b_length")):
            return 1
        elif (al_equal(rt_name, "rt_b_lt") or al_equal(rt_name, "rt_b_le")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 109):
        if (al_equal(rt_name, "rt_b_map_get") or
            al_equal(rt_name, "rt_b_map_has") or
            al_equal(rt_name, "rt_b_map_del") or
            al_equal(rt_name, "rt_b_map_get_raw") or
            al_equal(rt_name, "rt_b_map_has_raw") or
            al_equal(rt_name, "rt_b_map_get_sym_raw") or
            al_equal(rt_name, "rt_b_map_has_sym_raw") or
            al_equal(rt_name, "rt_b_map_merge") or
            al_equal(rt_name, "rt_b_member") or
            al_equal(rt_name, "rt_b_make_pid")):
            return 2
        elif (al_equal(rt_name, "rt_b_map_put") or
            al_equal(rt_name, "rt_b_map_fold") or
            al_equal(rt_name, "rt_b_map_get_id_sub") or
            al_equal(rt_name, "rt_b_map_get_str_sub")):
            return 3
        elif (al_equal(rt_name, "rt_b_mapp") or
            al_equal(rt_name, "rt_b_map_len") or
            al_equal(rt_name, "rt_b_map_keys") or
            al_equal(rt_name, "rt_b_map_from_pairs") or
            al_equal(rt_name, "rt_b_mmap_file") or
            al_equal(rt_name, "rt_b_monitor")):
            return 1
        elif al_equal(rt_name, "rt_b_make_map"):
            return 0
        else:
            return -1
    elif al_equal(__xar_case_k, 110):
        if al_equal(rt_name, "rt_b_nth"):
            return 2
        elif (al_equal(rt_name, "rt_b_null") or
            al_equal(rt_name, "rt_b_not") or
            al_equal(rt_name, "rt_b_numberp") or
            al_equal(rt_name, "rt_b_number_to_string")):
            return 1
        elif (al_equal(rt_name, "rt_b_num_eq") or al_equal(rt_name, "rt_b_node_listen")):
            return 2
        elif al_equal(rt_name, "rt_b_node_connect"):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 112):
        if (al_equal(rt_name, "rt_b_pairp") or
            al_equal(rt_name, "rt_b_pidp") or
            al_equal(rt_name, "rt_b_parse_lisp") or
            al_equal(rt_name, "rt_b_par_run") or
            al_equal(rt_name, "rt_b_print_str") or
            al_equal(rt_name, "rt_b_print_err_str") or
            al_equal(rt_name, "rt_b_proc_spawn") or
            al_equal(rt_name, "rt_b_proc_read_line") or
            al_equal(rt_name, "rt_b_proc_wait")):
            return 1
        elif (al_equal(rt_name, "rt_b_pmap") or
            al_equal(rt_name, "rt_b_pmap_vec") or
            al_equal(rt_name, "rt_b_proc_write")):
            return 2
        elif al_equal(rt_name, "rt_b_put"):
            return 3
        elif al_equal(rt_name, "rt_b_pfold"):
            return 4
        else:
            return -1
    elif al_equal(__xar_case_k, 114):
        if (al_equal(rt_name, "rt_b_reverse") or
            al_equal(rt_name, "rt_b_read_file") or
            al_equal(rt_name, "rt_b_recv_timeout") or
            al_equal(rt_name, "rt_b_recv_deadline") or
            al_equal(rt_name, "rt_b_recv_mbox_raw") or
            al_equal(rt_name, "rt_b_recv_stash_put")):
            return 1
        elif (al_equal(rt_name, "rt_b_read_line") or
            al_equal(rt_name, "rt_b_recv") or
            al_equal(rt_name, "rt_b_recv_stash_take")):
            return 0
        else:
            return -1
    elif al_equal(__xar_case_k, 115):
        if (al_equal(rt_name, "rt_b_symbolp") or
            al_equal(rt_name, "rt_b_stringp") or
            al_equal(rt_name, "rt_b_slicep") or
            al_equal(rt_name, "rt_b_string_length") or
            al_equal(rt_name, "rt_b_slice_len") or
            al_equal(rt_name, "rt_b_str") or
            al_equal(rt_name, "rt_b_sym") or
            al_equal(rt_name, "rt_b_string_downcase") or
            al_equal(rt_name, "rt_b_string_to_symbol") or
            al_equal(rt_name, "rt_b_symbol_to_string") or
            al_equal(rt_name, "rt_b_string_to_number") or
            al_equal(rt_name, "rt_b_sha256") or
            al_equal(rt_name, "rt_b_sys_stat") or
            al_equal(rt_name, "rt_b_sys_lstat") or
            al_equal(rt_name, "rt_b_sys_readlink") or
            al_equal(rt_name, "rt_b_sys_mkdir") or
            al_equal(rt_name, "rt_b_sys_unlink") or
            al_equal(rt_name, "rt_b_sys_readdir") or
            al_equal(rt_name, "rt_b_sys_random_bytes") or
            al_equal(rt_name, "rt_b_slice_to_string") or
            al_equal(rt_name, "rt_b_slice_to_symbol") or
            al_equal(rt_name, "rt_b_shm_ring_attach") or
            al_equal(rt_name, "rt_b_shm_ring_close")):
            return 1
        elif (al_equal(rt_name, "rt_b_string_ref") or
            al_equal(rt_name, "rt_b_string_join") or
            al_equal(rt_name, "rt_b_spawn") or
            al_equal(rt_name, "rt_b_send") or
            al_equal(rt_name, "rt_b_sys_rename") or
            al_equal(rt_name, "rt_b_sys_exec") or
            al_equal(rt_name, "rt_b_sys_fd_read_bytes") or
            al_equal(rt_name, "rt_b_slice_ref") or
            al_equal(rt_name, "rt_b_slice_eq")):
            return 2
        elif (al_equal(rt_name, "rt_b_substring") or
            al_equal(rt_name, "rt_b_string_eq_at") or
            al_equal(rt_name, "rt_b_string_find") or
            al_equal(rt_name, "rt_b_slice") or
            al_equal(rt_name, "rt_b_shm_ring_call") or
            al_equal(rt_name, "rt_b_sys_fd_read_ptr") or
            al_equal(rt_name, "rt_b_sys_fd_read_exact_ptr") or
            al_equal(rt_name, "rt_b_sys_fd_write_ptr")):
            return 3
        elif al_equal(rt_name, "rt_b_sys_fd_write_bytes"):
            return 4
        elif (al_equal(rt_name, "rt_b_sys_argv") or
            al_equal(rt_name, "rt_b_sys_time_ns") or
            al_equal(rt_name, "rt_b_sys_wall_seconds") or
            al_equal(rt_name, "rt_b_sys_getcwd") or
            al_equal(rt_name, "rt_b_self")):
            return 0
        else:
            return -1
    elif al_equal(__xar_case_k, 117):
        if (al_equal(rt_name, "rt_b_unix_listen") or
            al_equal(rt_name, "rt_b_unix_accept") or
            al_equal(rt_name, "rt_b_unix_connect") or
            al_equal(rt_name, "rt_b_unix_read_line") or
            al_equal(rt_name, "rt_b_unix_close") or
            al_equal(rt_name, "rt_b_u8_vecp") or
            al_equal(rt_name, "rt_b_u8_vec_from_list") or
            al_equal(rt_name, "rt_b_u8_vec_len") or
            al_equal(rt_name, "rt_b_u8_vec_sum")):
            return 1
        elif (al_equal(rt_name, "rt_b_unix_write") or
            al_equal(rt_name, "rt_b_u8_vec_make") or
            al_equal(rt_name, "rt_b_u8_vec_ref")):
            return 2
        elif (al_equal(rt_name, "rt_b_unix_read_line_bounded") or
            al_equal(rt_name, "rt_b_unix_write_bounded") or
            al_equal(rt_name, "rt_b_u8_vec_set") or
            al_equal(rt_name, "rt_b_u8_vec_find")):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 118):
        if al_equal(rt_name, "rt_b_vec_ref"):
            return 2
        elif (al_equal(rt_name, "rt_b_vecp") or al_equal(rt_name, "rt_b_vec_len")):
            return 1
        elif al_equal(rt_name, "rt_b_vec_set"):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 119):
        if al_equal(rt_name, "rt_b_write_stdout"):
            return 1
        elif (al_equal(rt_name, "rt_b_write_file") or al_equal(rt_name, "rt_b_write_elf_raw")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 120):
        if al_equal(rt_name, "rt_b_xa_try"):
            return 1
        elif al_equal(rt_name, "rt_b_xa_jit_call"):
            return 3
        else:
            return -1
    else:
        return -1

# Fast O(1) char-bucketed arity lookup for `rt_b_*` fixed-arity runtime helpers (returns -1 if unknown).
# Dispatches to -lo (buckets 'a'..'i') or -hi (buckets 'l'..'x') to stay under the 150-LOC fn cap.
def xa_be_x64_rt_fixed_arity_b(rt_name):
    c5 = al_at(rt_name, 5)
    if (c5 < 108):
        return xa_be_x64_rt_fixed_arity_b_lo(rt_name, c5)
    else:
        return xa_be_x64_rt_fixed_arity_b_hi(rt_name, c5)

# Lookup table for fixed-arity runtime helpers (O(1) char-bucketed dispatch; returns -1 if unknown).
def xa_be_x64_rt_fixed_arity_1(rt_name):
    if (al_len(rt_name) < 6):
        return -1
    elif al_truthy(xa_word_rt_arity2_p(rt_name)):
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
    elif (al_num_eq(al_at(rt_name, 3), 98) and al_num_eq(al_at(rt_name, 4), 95)):
        return xa_be_x64_rt_fixed_arity_b(rt_name)
    else:
        return xa_be_x64_rt_fixed_arity_2(rt_name)

# Lookup table for non-`rt_b_*` fixed-arity runtime helpers, or -1 if unknown.
def xa_be_x64_rt_fixed_arity_2(rt_name):
    __xar_case_k = al_at(rt_name, 3)
    if al_equal(__xar_case_k, 97):
        if al_equal(rt_name, "rt_alloc"):
            return 1
        elif (al_equal(rt_name, "rt_add2") or al_equal(rt_name, "rt_add2_fold")):
            return 2
        elif al_equal(rt_name, "rt_alloc_clo"):
            return 4
        elif (al_equal(rt_name, "rt_arena_enter") or al_equal(rt_name, "rt_arena_exit_mv")):
            return 0
        elif al_equal(rt_name, "rt_arena_exit"):
            return 1
        elif (al_equal(rt_name, "rt_arena_unwind_to") or al_equal(rt_name, "rt_arena_unwind_to_depth")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 99):
        if (al_equal(rt_name, "rt_cmp") or
            al_equal(rt_name, "rt_cmp_i") or
            al_equal(rt_name, "rt_cstr_to_num") or
            al_equal(rt_name, "rt_call_clo_vec")):
            return 2
        elif (al_equal(rt_name, "rt_call_clo") or al_equal(rt_name, "rt_crc32c_hw")):
            return 3
        elif al_equal(rt_name, "rt_clone_thread"):
            return 4
        else:
            return -1
    elif al_equal(__xar_case_k, 100):
        if al_equal(rt_name, "rt_div2"):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 101):
        if al_equal(rt_name, "rt_equal_bool"):
            return 2
        elif (al_equal(rt_name, "rt_err_i32_rng") or al_equal(rt_name, "rt_err_u8_rng")):
            return 0
        else:
            return -1
    elif al_equal(__xar_case_k, 102):
        if al_equal(rt_name, "rt_ffi_state_get"):
            return 0
        elif (al_equal(rt_name, "rt_f64_unbox") or
            al_equal(rt_name, "rt_f64_from_i64_u") or
            al_equal(rt_name, "rt_f64_box") or
            al_equal(rt_name, "rt_f64_box_slow") or
            al_equal(rt_name, "rt_f64_to_str_raw") or
            al_equal(rt_name, "rt_fbip_reverse") or
            al_equal(rt_name, "rt_ffi_alloc_buf") or
            al_equal(rt_name, "rt_ffi_state_set") or
            al_equal(rt_name, "rt_ffi_secret_alloc") or
            al_equal(rt_name, "rt_ffi_handle_new") or
            al_equal(rt_name, "rt_ffi_handle_get") or
            al_equal(rt_name, "rt_ffi_handle_take") or
            al_equal(rt_name, "rt_ffi_handle_poison") or
            al_equal(rt_name, "rt_ffi_handle_free") or
            al_equal(rt_name, "rt_ffi_handle_valid_p") or
            al_equal(rt_name, "rt_ffi_bmi2_probe")):
            return 1
        elif (al_equal(rt_name, "rt_ffi_free_buf") or
            al_equal(rt_name, "rt_ffi_zeroize") or
            al_equal(rt_name, "rt_ffi_cbytes_to_val") or
            al_equal(rt_name, "rt_ffi_cmutbytes_to_val") or
            al_equal(rt_name, "rt_ffi_handle_set") or
            al_equal(rt_name, "rt_ffi_handle_put")):
            return 2
        elif (al_equal(rt_name, "rt_fbip_vec_set") or
            al_equal(rt_name, "rt_fbip_map_put") or
            al_equal(rt_name, "rt_fbip_ffi_read_f64_vec_into") or
            al_equal(rt_name, "rt_ffi_f64_dot_ptr_u")):
            return 3
        elif al_equal(rt_name, "rt_fbip_f64_vec_axpy_u"):
            return 2
        elif (al_equal(rt_name, "rt_ffi_leb128_dec_bmi2") or al_equal(rt_name, "rt_ffi_leb128_enc_bmi2")):
            return 5
        else:
            return -1
    elif al_equal(__xar_case_k, 105):
        if al_equal(rt_name, "rt_i64_to_val"):
            return 1
        else:
            return -1
    elif al_equal(__xar_case_k, 106):
        if al_equal(rt_name, "rt_jit_invoke_tramp"):
            return 7
        else:
            return -1
    elif al_equal(__xar_case_k, 109):
        if (al_equal(rt_name, "rt_mul2") or
            al_equal(rt_name, "rt_mod2") or
            al_equal(rt_name, "rt_mul2_fold")):
            return 2
        elif al_equal(rt_name, "rt_map_get_str_range"):
            return 4
        else:
            return -1
    elif al_equal(__xar_case_k, 110):
        if al_equal(rt_name, "rt_neg"):
            return 1
        else:
            return -1
    elif al_equal(__xar_case_k, 112):
        if (al_equal(rt_name, "rt_prim_oob") or al_equal(rt_name, "rt_prim_oob_val")):
            return 0
        else:
            return -1
    elif al_equal(__xar_case_k, 114):
        if al_equal(rt_name, "rt_rem_slot"):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 115):
        if (al_equal(rt_name, "rt_sub2") or
            al_equal(rt_name, "rt_str_append2") or
            al_equal(rt_name, "rt_sub2_fold")):
            return 2
        elif al_equal(rt_name, "rt_sb_longjmp"):
            return 1
        elif (al_equal(rt_name, "rt_slice_chk") or
            al_equal(rt_name, "rt_str_range_to_str") or
            al_equal(rt_name, "rt_str_range_to_sym") or
            al_equal(rt_name, "rt_sha256_blocks_shani") or
            al_equal(rt_name, "rt_sha1_blocks_shani")):
            return 3
        elif al_equal(rt_name, "rt_str_range_eq"):
            return 4
        else:
            return -1
    elif al_equal(__xar_case_k, 117):
        if (al_equal(rt_name, "rt_unwind_return") or al_equal(rt_name, "rt_u64_to_val")):
            return 1
        else:
            return -1
    elif al_equal(__xar_case_k, 118):
        if (al_equal(rt_name, "rt_val_to_i64") or al_equal(rt_name, "rt_val_to_raw_i64")):
            return 1
        elif (al_equal(rt_name, "rt_vref_f64s") or al_equal(rt_name, "rt_vref_i64s")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 120):
        if (al_equal(rt_name, "rt_x64_detect_avx2_fma") or
            al_equal(rt_name, "rt_x64_detect_avx512vl_dq") or
            al_equal(rt_name, "rt_x64_detect_sse41") or
            al_equal(rt_name, "rt_x64_detect_sha_ni")):
            return 0
        else:
            return -1
    else:
        return -1

# Build the runtime ABI descriptor (name, arity, variadic-p, gc-p, clobbers, kind)
# driving MIR safepoint flags and call.rt / tailcall.rt lowering.
def xa_be_x64_rt_abi(rt_name):
    var_p = xa_be_x64_rt_variadic_p(rt_name)
    arity = (-1 if al_truthy(var_p) else xa_be_x64_rt_fixed_arity_1(rt_name))
    gc_p = al_bool((not al_truthy(xa_be_x64_rt_nogc_p(rt_name))))
    clobs = xa_be_x64_c_clobbers()
    kind = (sym("variadic") if al_truthy(var_p) else sym("fixed"))
    return [rt_name, arity, var_p, gc_p, clobs, kind]

# Map an x86-64 GPR name ("rax".."r15") to its hardware encoding index 0..15, or -1.
def xa_be_x64_gpr_id(rname):
    if (not stringp(rname)):
        return -1
    else:
        n = al_len(rname)
        if al_num_eq(n, 3):
            if (not al_num_eq(al_at(rname, 0), 114)):
                return -1
            else:
                __xar_case_k = al_at(rname, 1)
                if al_equal(__xar_case_k, 97):
                    if al_num_eq(al_at(rname, 2), 120):
                        return 0
                    else:
                        return -1
                elif al_equal(__xar_case_k, 99):
                    if al_num_eq(al_at(rname, 2), 120):
                        return 1
                    else:
                        return -1
                elif al_equal(__xar_case_k, 100):
                    __xar_case_k_2 = al_at(rname, 2)
                    if al_equal(__xar_case_k_2, 120):
                        return 2
                    elif al_equal(__xar_case_k_2, 105):
                        return 7
                    else:
                        return -1
                elif al_equal(__xar_case_k, 98):
                    __xar_case_k_2 = al_at(rname, 2)
                    if al_equal(__xar_case_k_2, 120):
                        return 3
                    elif al_equal(__xar_case_k_2, 112):
                        return 5
                    else:
                        return -1
                elif al_equal(__xar_case_k, 115):
                    __xar_case_k_2 = al_at(rname, 2)
                    if al_equal(__xar_case_k_2, 112):
                        return 4
                    elif al_equal(__xar_case_k_2, 105):
                        return 6
                    else:
                        return -1
                elif al_equal(__xar_case_k, 49):
                    c2 = al_at(rname, 2)
                    if ((c2 >= 48) and (c2 <= 53)):
                        return al_wrap((10 + al_wrap((c2 - 48))))
                    else:
                        return -1
                else:
                    return -1
        elif al_num_eq(n, 2):
            if (not al_num_eq(al_at(rname, 0), 114)):
                return -1
            else:
                __xar_case_k = al_at(rname, 1)
                if al_equal(__xar_case_k, 56):
                    return 8
                elif al_equal(__xar_case_k, 57):
                    return 9
                else:
                    return -1
        else:
            return -1

# Map an x86-64 XMM register name ("xmm0".."xmm15") to its index 0..15, or -1.
def xa_be_x64_xmm_id(rname):
    if (not stringp(rname)):
        return -1
    else:
        n = al_len(rname)
        if (al_num_eq(n, 4) and
            al_num_eq(al_at(rname, 0), 120) and
            al_num_eq(al_at(rname, 1), 109) and
            al_num_eq(al_at(rname, 2), 109)):
            c3 = al_at(rname, 3)
            if ((c3 >= 48) and (c3 <= 57)):
                return al_wrap((c3 - 48))
            else:
                return -1
        elif (al_num_eq(n, 5) and
            al_num_eq(al_at(rname, 0), 120) and
            al_num_eq(al_at(rname, 1), 109) and
            al_num_eq(al_at(rname, 2), 109) and
            al_num_eq(al_at(rname, 3), 49)):
            c4 = al_at(rname, 4)
            if ((c4 >= 48) and (c4 <= 53)):
                return al_wrap((10 + al_wrap((c4 - 48))))
            else:
                return -1
        else:
            return -1

# Parse a 256-bit "ymmN" edge-copy location name (tagged by `xa-be-x64-ymm-loc` for 32-byte vector vregs) to its
# register id, or -1.
def xa_be_x64_ymm_id(rname):
    if (not stringp(rname)):
        return -1
    else:
        n = al_len(rname)
        if (al_num_eq(n, 4) and
            al_num_eq(al_at(rname, 0), 121) and
            al_num_eq(al_at(rname, 1), 109) and
            al_num_eq(al_at(rname, 2), 109)):
            c3 = al_at(rname, 3)
            if ((c3 >= 48) and (c3 <= 57)):
                return al_wrap((c3 - 48))
            else:
                return -1
        elif (al_num_eq(n, 5) and
            al_num_eq(al_at(rname, 0), 121) and
            al_num_eq(al_at(rname, 1), 109) and
            al_num_eq(al_at(rname, 2), 109) and
            al_num_eq(al_at(rname, 3), 49)):
            c4 = al_at(rname, 4)
            if ((c4 >= 48) and (c4 <= 53)):
                return al_wrap((10 + al_wrap((c4 - 48))))
            else:
                return -1
        else:
            return -1

# Retag an XMM register location of a 32-byte vector vreg as "ymmN" so parallel copies move all 256 bits; a
# 256-bit vector is never spilled (its 16-byte slots cannot hold it), so any other location fails closed.
def xa_be_x64_ymm_loc(loc):
    xid = xa_be_x64_xmm_id(loc)
    if (xid >= 0):
        return ("ymm" + str(xid))
    else:
        raise RuntimeError(("x64 SIMD: 256-bit vector not register-resident at a block edge: " + format_sexp(loc)))

# Frame descriptor:
# (vec 'x64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
#      stage-start saved-roots-regs saved-raw-offs raw-off-map
#      tmp0-off tmp1-off tmp2-off tmp3-off raw-sub total-frame-bytes vrep-m has-simd live-m
#      prof-fid prof-off alloca-base alloca-map
#      pos-after-prof top-used xloc-map fscan-fl tier2-out-bytes [xmm15-scratch-p])
# Frame accessor: whether the prologue emits a GC-scanned counted slot header.
def xa_be_x64_fr_counted_p(fr):
    return fr[1]

# Frame accessor: whether the function omits push rbp / mov rbp, rsp completely.
def xa_be_x64_fr_frameless_p(fr):
    return fr[2]

# Frame accessor: count of RA-assigned GC spill slots plus saved callee-root slots.
def xa_be_x64_fr_n_gc_ra(fr):
    return fr[3]

# Frame accessor: peak GC-rooted call/closure/arena staging slots needed in this function.
def xa_be_x64_fr_max_stage(fr):
    return fr[4]

# Frame accessor: total GC-scanned qwords pushed below rbp (RA GC slots + staging slots).
def xa_be_x64_fr_n_tot(fr):
    return fr[5]

# Frame accessor: starting GC-slot index of the reusable call/closure staging area.
def xa_be_x64_fr_stage_start(fr):
    return fr[6]

# Frame accessor: ordered list of callee-saved root GPR names preserved across the call.
def xa_be_x64_fr_saved_roots(fr):
    return fr[7]

# Frame accessor: (reg . rbp-disp) pairs for saving callee-saved roots in uncounted frames.
def xa_be_x64_fr_saved_raw_offs(fr):
    return fr[8]

# Frame accessor: map from RA raw/SIMD spill slot index to negative rbp byte displacement.
def xa_be_x64_fr_raw_map(fr):
    return fr[9]

# Frame accessor: rbp offset of 16B-aligned backend scratch region tmp0.
def xa_be_x64_fr_tmp0(fr):
    return fr[10]

# Frame accessor: rbp offset of 16B-aligned backend scratch region tmp1.
def xa_be_x64_fr_tmp1(fr):
    return fr[11]

# Frame accessor: rbp offset of 16B-aligned backend scratch region tmp2.
def xa_be_x64_fr_tmp2(fr):
    return fr[12]

# Frame accessor: rbp offset of 16B-aligned backend scratch region tmp3.
def xa_be_x64_fr_tmp3(fr):
    return fr[13]

# Frame accessor: bytes to subtract from rsp below the pushed GC header+slots.
def xa_be_x64_fr_raw_sub(fr):
    return fr[14]

# Frame accessor: total 16B-aligned frame bytes allocated below saved rbp.
def xa_be_x64_fr_tot_bytes(fr):
    return fr[15]

# Frame accessor: vreg id -> normalized representation (e.g. "simd", "f64", "val"), the MIR bridge's vector indexed by
# vreg id or a map; read it through xa-air-ra-vrep-get.
def xa_be_x64_fr_vrep_m(fr):
    return fr[16]

# Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte XMM save/restore.
def xa_be_x64_fr_has_simd(fr):
    return fr[17]

# Frame accessor: set of vreg ids with non-negative live intervals (filters dead defs/params).
def xa_be_x64_fr_live_m(fr):
    return fr[18]

# Frame accessor: numeric profiler function id from (prof-fid N), or nil when unprofiled.
def xa_be_x64_fr_prof_fid(fr):
    return fr[19]

# Frame accessor: rbp offset of the 8-byte RDTSC entry timestamp slot when profiling is enabled.
def xa_be_x64_fr_prof_off(fr):
    return fr[20]

# Frame accessor: lowest negative rbp displacement anchoring l.alloca raw stack buffers.
def xa_be_x64_fr_alloca_base(fr):
    return fr[21]

# Frame accessor: map from l.alloca destination vreg name to byte offset from alloca-base.
def xa_be_x64_fr_alloca_map(fr):
    return fr[22]

# Frame accessor: frame byte offset immediately after the optional profiler timestamp slot.
def xa_be_x64_fr_pos_after_prof(fr):
    return fr[23]

# Frame accessor: total bytes occupied by GC header and slots above the raw frame area.
def xa_be_x64_fr_top_used(fr):
    return fr[24]

# Frame accessor: pre-resolved concrete x86-64 operands, a vector indexed by vreg id (xa-be-x64-build-xloc-vec) or an
# AIR vreg name -> operand map; read them through xa-be-x64-vreg-loc.
def xa_be_x64_fr_xloc_map(fr):
    return fr[25]

# Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
# frame trimming and compaction never shrink it.
def xa_be_x64_fr_tier2_out_bytes(fr):
    if (al_len(fr) > 27):
        return fr[27]
    else:
        return 0

# Test whether an AIR attribute list carries a truthy boolean flag (bare or (key val)).
def xa_be_x64_attr_flag_p(attrs, key):
    h = xa_air_v_get_attr(attrs, key)
    if (h is None):
        return xa_air_v_has_attr_p(attrs, key)
    else:
        return al_bool((not (tail(h) is None)))

# True when operand `op` is a vreg defined by `l.shl x k` with a constant 3 <= k < 64: its low three bits are
# already zero, so an `l.fix.word` tag mask on it is a no-op.
def xa_be_x64_op_shl3_p(op, air_fn):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    else:
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(op), xa_air_fn_valtbl(air_fn))
        if ((ve is None) or
            (not al_equal(str(nth(5, ve)), "l.shl")) or
            (not numberp(nth(3, ve))) or
            (not numberp(nth(4, ve))) or
            (nth(3, ve) < 0) or
            (nth(4, ve) < 0) or
            (nth(3, ve) >= xa_air_v_nblks(xa_air_fn_blocks(air_fn)))):
            return None
        else:
            blk = xa_air_v_blk_at(xa_air_fn_blocks(air_fn), nth(3, ve))
            insts = xa_air_blk_insts(blk)
            dins = (xa_air_v_inst_at(insts, nth(4, ve)) if (nth(4, ve) < xa_air_v_ninsts(insts)) else None)
            dds = (None if (dins is None) else xa_air_inst_dsts(dins))
            a = (None if (dins is None) else xa_air_inst_args(dins))
            return (
                al_bool((not (dins is None))) and
                (
                    al_equal(str(xa_air_inst_op(dins)), "l.shl") and
                    (
                        pairp(dds) and
                        (
                            al_bool((tail(dds) is None)) and
                            (
                                al_equal(xa_air_v_dst_name(head(dds)), xa_air_v_op_arg1(op)) and
                                (
                                    al_equal(str(xa_air_v_dst_type(head(dds))), "i64") and
                                    (
                                        pairp(a) and
                                        (
                                            pairp(tail(a)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(1, a)), sym("imm-i")) and
                                                (
                                                    numberp(xa_air_v_op_arg1(nth(1, a))) and
                                                    (al_bool((xa_air_v_op_arg1(nth(1, a)) >= 3)) and al_bool((xa_air_v_op_arg1(nth(1, a)) < 64)))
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

# Verify all switch arm keys are fixnum-sized integers and find their [min, max] bounds.
def xa_be_x64_switch_jtbl_scan(arms, scrut_val_p, mn, mx, n):
    if (arms is None):
        return [n, mn, mx]
    else:
        key = xa_air_v_op_arg1(head(arms))
        if ((not numberp(key)) or f64p(key) or (not al_truthy(xa_be_x64_fixnum_fits(key)))):
            return None
        else:
            nmn = (key if ((mn is None) or (key < mn)) else mn)
            nmx = (key if ((mx is None) or (key > mx)) else mx)
            return xa_be_x64_switch_jtbl_scan(tail(arms), scrut_val_p, nmn, nmx, al_wrap((n + 1)))

# Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead).
def xa_be_x64_switch_jtbl_info_fn(air_fn, args, valtbl):
    return xa_be_leaf_nojt_jinfo(xa_be_leaf_nojt_p(air_fn), xa_be_x64_switch_jtbl_info(args, valtbl))

# Decide whether a switch terminator qualifies for dense jump-table lowering
# (>=4 integer arms, span <= 256, density <= 2*n + 8) and extract its dispatch descriptor.
def xa_be_x64_switch_jtbl_info(args, valtbl):
    if (not pairp(args)):
        return None
    else:
        op_scrut = head(args)
        sty = xa_air_v_op_type(op_scrut, valtbl)
        scrut_val_p = xa_air_v_type_is_p(sty, "val")
        rev_rest = reverse(tail(args))
        def_bref = head(rev_rest)
        arms = reverse(tail(rev_rest))
        sc = xa_be_x64_switch_jtbl_scan(arms, scrut_val_p, None, None, 0)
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

# Survey raw spill slots and SIMD reps together. Cache each assigned location in reverse vreg order,
# using RA's dense allocation when available and its id-keyed map for the unchecked/legacy path.
# local
def xa_be_x64_scan_raw_slots(vregs, i, n, loc_map, loc_vec, simd_m, max_idx, has_simd, locs):
    if (i >= n):
        return [simd_m, max_idx, locs, has_simd]
    else:
        vr = al_vec_ref(vregs, i)
        simd_p = al_equal(xa_air_ra_vreg_rep(vr), "simd")
        loc = (al_vec_ref(loc_vec, i) if al_truthy(loc_vec) else loc_map.get(xa_air_ra_vreg_id(vr)))
        if al_truthy(xa_air_ra_raw_slot_p(loc)):
            sidx = nth(1, loc)
            nmax = (sidx if (sidx > max_idx) else max_idx)
            nsm = (map_put(simd_m, sidx, True) if al_truthy(simd_p) else simd_m)
            return xa_be_x64_scan_raw_slots(vregs, al_wrap((i + 1)), n, loc_map, loc_vec, nsm, nmax, (has_simd if al_truthy(has_simd) else simd_p), cons(loc, locs))
        else:
            return xa_be_x64_scan_raw_slots(vregs, al_wrap((i + 1)), n, loc_map, loc_vec, simd_m, max_idx, (has_simd if al_truthy(has_simd) else simd_p), cons(loc, locs))

# Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots.
def xa_be_x64_split_raw_slots(i: int, max_idx: int, simd_m, s16_acc: XaBeX64I64List, s8_acc: XaBeX64I64List) -> tuple[XaBeX64I64List, XaBeX64I64List]:
    if (i > max_idx):
        return cons(reverse(s16_acc), reverse(s8_acc))
    elif (i in simd_m):
        return xa_be_x64_split_raw_slots(al_wrap((i + 1)), max_idx, simd_m, cons(i, s16_acc), s8_acc)
    else:
        return xa_be_x64_split_raw_slots(al_wrap((i + 1)), max_idx, simd_m, s16_acc, cons(i, s8_acc))

# Assign 16-byte-aligned negative rbp offsets to each SIMD raw spill slot.
def xa_be_x64_map_16b_slots(slots: XaBeX64I64List, base_pos: int, m: XaBeX64SlotMap) -> XaBeX64SlotMap:
    if (slots is None):
        return m
    else:
        npos = al_wrap((base_pos + 16))
        return xa_be_x64_map_16b_slots(tail(slots), npos, map_put(m, head(slots), al_wrap((0 - npos))))

# Assign 8-byte negative rbp offsets to each scalar raw spill slot.
def xa_be_x64_map_8b_slots(slots: XaBeX64I64List, base_pos: int, m: XaBeX64SlotMap) -> XaBeX64SlotMap:
    if (slots is None):
        return m
    else:
        npos = al_wrap((base_pos + 8))
        return xa_be_x64_map_8b_slots(tail(slots), npos, map_put(m, head(slots), al_wrap((0 - npos))))

# Unwrap RA saved-root entries into a plain list of callee-saved GPR names.
def xa_be_x64_extract_root_regs(saved_roots, acc: XaBeX64StrList) -> XaBeX64StrList:
    if (saved_roots is None):
        return reverse(acc)
    else:
        it = head(saved_roots)
        r = (tail(it) if pairp(it) else it)
        return xa_be_x64_extract_root_regs(tail(saved_roots), cons(r, acc))

# Assign 8-byte negative rbp save offsets for callee-saved roots in uncounted frames.
def xa_be_x64_map_saved_regs(regs: XaBeX64StrList, base_pos: int, acc: XaBeX64RegOffList) -> XaBeX64RegOffList:
    if (regs is None):
        return reverse(acc)
    else:
        npos = al_wrap((base_pos + 8))
        return xa_be_x64_map_saved_regs(tail(regs), npos, cons(cons(head(regs), al_wrap((0 - npos))), acc))

# Scan uncounted `(reg-name . rbp-off)` pairs to collect qword slot indices `q12`/`q13` (`(-off)/8` in 2..6).
# local
def xa_be_x64_nhr_hdr_scan(pairs, q12, q13):
    if (pairs is None):
        if (al_num_eq(q12, 0) and al_num_eq(q13, 0)):
            return 0
        else:
            return (1515870720 | (al_wrap((q12 << 4)) | q13))
    else:
        p = head(pairs)
        rn = head(p)
        q = (al_wrap((0 - tail(p))) >> 3)
        if al_equal(rn, "r12"):
            if ((q >= 2) and (q <= 6)):
                return xa_be_x64_nhr_hdr_scan(tail(pairs), q, q13)
            else:
                raise RuntimeError("x64: r12 save slot out of compact no-heap-regs range")
        elif al_equal(rn, "r13"):
            if ((q >= 2) and (q <= 6)):
                return xa_be_x64_nhr_hdr_scan(tail(pairs), q12, q)
            else:
                raise RuntimeError("x64: r13 save slot out of compact no-heap-regs range")
        else:
            return xa_be_x64_nhr_hdr_scan(tail(pairs), q12, q13)

# Compute the uncounted `[rbp - 8]` header immediate: `0` normally, or `0x5A5A5A00 | (q12 << 4) | q13` when `r12`/`r13`
# are saved (skipped by GC since `>= 65536`; walked and cleared by `rt_restore_heap_regs` on error traps).
def xa_be_x64_nhr_hdr_tag(saved_raw_offs):
    return xa_be_x64_nhr_hdr_scan(saved_raw_offs, 0, 0)

# True when a register name list contains either nursery heap register (`r12` or `r13`).
# local
def xa_be_x64_has_heap_reg_p(regs):
    if (regs is None):
        return None
    elif (al_equal(head(regs), "r12") or al_equal(head(regs), "r13")):
        return True
    else:
        return xa_be_x64_has_heap_reg_p(tail(regs))

# Count GPR versus FP/SIMD function parameters to detect SysV register overflow (>6 GPR or >8 XMM).
def xa_be_x64_count_params_kinds(params, gcnt: int, fcnt: int) -> XaBeX64I64Pair:
    if (params is None):
        return cons(gcnt, fcnt)
    else:
        pty = xa_air_v_param_type(head(params))
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (pty is None) else pty)))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return xa_be_x64_count_params_kinds(tail(params), gcnt, al_wrap((fcnt + 1)))
        else:
            return xa_be_x64_count_params_kinds(tail(params), al_wrap((gcnt + 1)), fcnt)

# Count GPR versus FP/SIMD call arguments to detect extra-arg staging needs.
def xa_be_x64_count_args_kinds(args, gcnt: int, fcnt: int, valtbl) -> XaBeX64I64Pair:
    if (args is None):
        return cons(gcnt, fcnt)
    else:
        oty = xa_air_v_op_type(head(args), valtbl)
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(("val" if (oty is None) else oty)))
        if (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd"))):
            return xa_be_x64_count_args_kinds(tail(args), gcnt, al_wrap((fcnt + 1)), valtbl)
        else:
            return xa_be_x64_count_args_kinds(tail(args), al_wrap((gcnt + 1)), fcnt, valtbl)

# Return true if a call's arguments exceed x86-64's 6 GPR or 8 XMM argument registers.
def xa_be_x64_extra_args_need_p(args, valtbl):
    kc = xa_be_x64_count_args_kinds(args, 0, 0, valtbl)
    return (al_bool((head(kc) > 6)) or al_bool((tail(kc) > 8)))

# Check whether a resolved parallel-copy sequence touches frame-relative scratch slots.
def xa_be_x64_movs_need_tmp_p(movs):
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
                                (
                                    al_eq(head(d), sym("simd-tmp")) or
                                    (al_eq(head(d), sym("simd-tmp2")) or al_eq(head(d), sym("ymm-tmp")))
                                )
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
                                (
                                    al_eq(head(s), sym("simd-tmp")) or
                                    (al_eq(head(s), sym("simd-tmp2")) or al_eq(head(s), sym("ymm-tmp")))
                                )
                            )
                        )
                    )
                )
            )
    )(nth(1, head(movs)), nth(2, head(movs)))):
        return True
    else:
        return xa_be_x64_movs_need_tmp_p(tail(movs))

# Check whether any RA-generated parallel copy in the function requires frame scratch slots.
def xa_be_x64_parcopies_need_tmp_p(pcs):
    if (pcs is None):
        return None
    elif al_truthy(xa_be_x64_movs_need_tmp_p(nth(2, head(pcs)))):
        return True
    else:
        return xa_be_x64_parcopies_need_tmp_p(tail(pcs))

# Scan all blocks to determine if any instruction or terminator can invoke a runtime/callee
# (disqualifying frameless leaf emission).
def xa_be_x64_fn_has_any_call_p(blks, i, n):
    if (i >= n):
        return None
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        term = xa_air_blk_term(blk)
        tm_op = ("" if (term is None) else str(xa_air_term_op(term)))
        if (al_truthy(xa_be_x64_insts_have_call_p(insts, 0, ni)) or
            al_equal(tm_op, "tailcall.clo") or
            al_equal(tm_op, "tailcall.rt") or
            al_equal(tm_op, "h.catch-ret") or
            (al_equal(tm_op, "trap") and
                pairp(xa_air_term_args(term)) and
                al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(term)))), "user"))):
            return True
        else:
            return xa_be_x64_fn_has_any_call_p(blks, al_wrap((i + 1)), n)

# Check whether a block's instruction vector contains any call, allocation, WB, arena, catch, or memset op.
def xa_be_x64_insts_have_call_p(insts, i, n):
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
            return xa_be_x64_insts_have_call_p(insts, al_wrap((i + 1)), n)

# Compute how many GC-rooted staging qwords one instruction needs across a safepoint
# (closure/variadic argv, multi-value arena exit, closure env capture, or alloc.fill).
def xa_be_x64_inst_stage_need(ins):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    if (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")):
        return xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
    elif al_equal(op, "call.rt"):
        rt_name = xa_air_v_callee_name(args)
        if (stringp(rt_name) and al_truthy(xa_be_x64_rt_variadic_p(rt_name))):
            return xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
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

# Compute GC-rooted staging qwords required by tailcall.clo, variadic tailcall.rt, or user trap.
def xa_be_x64_term_stage_need(term):
    if (term is None):
        return 0
    else:
        op = str(xa_air_term_op(term))
        args = xa_air_term_args(term)
        if al_equal(op, "tailcall.clo"):
            return xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
        elif al_equal(op, "tailcall.rt"):
            rt_name = xa_air_v_callee_name(args)
            if (stringp(rt_name) and al_truthy(xa_be_x64_rt_variadic_p(rt_name))):
                return xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
            else:
                return 0
        elif al_equal(op, "trap"):
            if (pairp(args) and al_equal(str(xa_air_v_op_arg1(head(args))), "user")):
                return xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
            else:
                return 0
        else:
            return 0

# Compute the maximum staging slot requirement across a single block's instructions.
def xa_be_x64_blk_max_stage(insts, i, n, mx):
    if (i >= n):
        return mx
    else:
        need = xa_be_x64_inst_stage_need(xa_air_v_inst_at(insts, i))
        return xa_be_x64_blk_max_stage(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, need))

# True when `l.cpu.has` arguments `args` name `avx2-fma`, which lowers to one load of a cached runtime flag (no CPUID,
# so no fixed-register clobbers and no rbx save slot).
def xa_be_x64_cpu_has_flag_p(args):
    return (
        (
            (
                (
                    lambda f:
                        (al_equal(f, "avx2-fma") or (al_equal(f, "f16c") or al_equal(f, "sse41")))
                )(string_downcase(xa_air_v_op_arg1(head(args))))
                if stringp(xa_air_v_op_arg1(head(args)))
                else None
            )
            if pairp(head(args))
            else None
        )
        if pairp(args)
        else None
    )

# Conservatively detect instructions whose lowering may spill a register to [rbp+tmp0..tmp3].
def xa_be_x64_inst_may_use_tmp_p(ins):
    op = str(xa_air_inst_op(ins))
    return (
        al_equal(op, "l.bswap") or
        (
            al_equal(op, "l.rotr32") or
            (
                (
                    al_equal(op, "l.cpu.has") and
                    al_bool((not al_truthy(xa_be_x64_cpu_has_flag_p(xa_air_inst_args(ins)))))
                ) or
                (
                    al_equal(op, "l.fence") or
                    (
                        al_equal(op, "l.sys") or
                        (
                            al_equal(op, "l.xchg") or
                            (
                                al_equal(op, "l.xadd") or
                                (
                                    al_equal(op, "l.cas") or
                                    (
                                        al_equal(op, "l.fma") or
                                        (
                                            al_equal(op, "l.fmsub") or
                                            (
                                                al_equal(op, "l.fsqrt") or
                                                (
                                                    al_equal(op, "l.ffloor") or
                                                    (
                                                        al_equal(op, "l.fceil") or
                                                        (
                                                            al_equal(op, "l.ftrunc") or
                                                            (
                                                                al_equal(op, "l.fadd") or
                                                                (
                                                                    al_equal(op, "l.fsub") or
                                                                    (
                                                                        al_equal(op, "l.fmul") or
                                                                        (
                                                                            al_equal(op, "l.fdiv") or
                                                                            (
                                                                                al_equal(op, "l.fmin") or
                                                                                (
                                                                                    al_equal(op, "l.fmax") or
                                                                                    (
                                                                                        al_equal(op, "l.fcmp") or
                                                                                        (
                                                                                            al_equal(op, "l.cvt.i64.f64") or
                                                                                            (
                                                                                                al_equal(op, "l.cvt.f64.i64") or
                                                                                                (
                                                                                                    al_equal(op, "l.cvt.f32.f64") or
                                                                                                    (
                                                                                                        al_equal(op, "l.cvt.f64.f32") or
                                                                                                        (
                                                                                                            al_equal(op, "l.add.ovf") or
                                                                                                            (
                                                                                                                al_equal(op, "l.sub.ovf") or
                                                                                                                (
                                                                                                                    al_equal(op, "l.mul.ovf") or
                                                                                                                    (
                                                                                                                        al_equal(op, "l.add.c") or
                                                                                                                        (
                                                                                                                            al_equal(op, "l.sub.c") or
                                                                                                                            (
                                                                                                                                al_equal(op, "l.load") or
                                                                                                                                (
                                                                                                                                    al_equal(op, "l.load.imm") or
                                                                                                                                    (
                                                                                                                                        al_equal(op, "l.load.vol") or
                                                                                                                                        (
                                                                                                                                            al_equal(op, "l.load.acq") or
                                                                                                                                            (
                                                                                                                                                al_equal(op, "l.load.sc") or
                                                                                                                                                (
                                                                                                                                                    al_equal(op, "l.loadx") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(op, "l.store") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(op, "l.store.vol") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(op, "l.store.rel") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(op, "l.store.sc") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(op, "l.storex") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(op, "l.tc.load") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(op, "l.tc.store") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(op, "v.load") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(op, "v.store") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(op, "v.add") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(op, "v.mul") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(op, "v.min") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(op, "v.max") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(op, "v.div") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(op, "v.sqrt") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(op, "v.fma") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(op, "v.cmpeq") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(op, "v.cmpgt") or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_equal(op, "v.movemask") or
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_equal(op, "v.broadcast") or
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_equal(op, "v.pack") or
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            al_equal(op, "v.packh") or
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                al_equal(op, "v.reduce") or
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    al_equal(op, "l.eq") or
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        al_equal(op, "l.ne") or
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            al_equal(op, "l.lt") or
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                al_equal(op, "l.le") or
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    al_equal(op, "l.gt") or
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        al_equal(op, "l.ge") or
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            al_equal(op, "l.ult") or
                                                                                                                                                                                                                                                                            (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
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

# Conservatively detect terminators (multi-arg tailcalls, jump-table switches, MV ret)
# that may require rbp-relative scratch slots.
def xa_be_x64_term_may_use_tmp_p(tm, valtbl, nojt):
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
                            (al_bool((head(kc) > 6)) or al_bool((tail(kc) >= 2)))
                    )(xa_be_x64_count_args_kinds(tail(args), 0, 0, valtbl))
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
                            al_bool((not (xa_be_leaf_nojt_jinfo(nojt, xa_be_x64_switch_jtbl_info(args, valtbl)) is None)))
                        )
                    )
                ) or
                (al_equal(op, "ret") and al_bool((xa_list_len(args) > 1)))
            )
        )

# Check whether any instruction in a block may use frame scratch slots.
def xa_be_x64_blk_uses_tmp_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_be_x64_inst_may_use_tmp_p(xa_air_v_inst_at(insts, i))):
        return True
    else:
        return xa_be_x64_blk_uses_tmp_p(insts, al_wrap((i + 1)), n)

# Check whether any block or terminator in a function may require rbp-relative scratch slots (nojt: a `leaf-nojt` fn,
# whose small switches lower without jump tables; see xa-be-x64-switch-jtbl-info-fn).
def xa_be_x64_fn_uses_tmp_p(blks, i, n, valtbl, nojt):
    if (i >= n):
        return None
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        if (al_truthy(xa_be_x64_blk_uses_tmp_p(insts, 0, xa_air_v_ninsts(insts))) or
            al_truthy(xa_be_x64_term_may_use_tmp_p(xa_air_blk_term(blk), valtbl, nojt))):
            return True
        else:
            return xa_be_x64_fn_uses_tmp_p(blks, al_wrap((i + 1)), n, valtbl, nojt)

# Compute the peak GC-rooted staging slot count across all blocks and terminators of a function.
def xa_be_x64_fn_max_stage(blks, i, n, mx):
    if (i >= n):
        return mx
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        m1 = xa_be_x64_blk_max_stage(insts, 0, xa_air_v_ninsts(insts), mx)
        m2 = xa_be_x64_term_stage_need(xa_air_blk_term(blk))
        return xa_be_x64_fn_max_stage(blks, al_wrap((i + 1)), n, xa_be_x64_max2(m1, m2))

# Single-pass scan for (cons max-stage flags) over a block's instructions;
# flags bits: 1=has-call, 2=has-alloca, 4=has-fp-get, 8=has-switch.
def xa_be_x64_scan_blk_frame(insts, i, n, mx, fl):
    if (i >= n):
        return cons(mx, fl)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else (symbol_to_string(op0) if symbolp(op0) else str(op0)))
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        if al_num_eq(c0, 108):
            c2 = (al_at(op, 2) if (al_len(op) > 2) else 0)
            if al_num_eq(c2, 97):
                if al_equal(op, "l.alloc.fill"):
                    return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, 1), (fl | 1))
                elif al_equal(op, "l.alloc"):
                    return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 1))
                elif al_equal(op, "l.alloca"):
                    return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 2))
                else:
                    return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
            elif (al_num_eq(c2, 115) and al_equal(op, "l.store.wb")):
                return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 1))
            elif (al_num_eq(c2, 109) and al_equal(op, "l.memset")):
                return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 1))
            elif (al_num_eq(c2, 102) and al_equal(op, "l.fp.get")):
                return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 4))
            else:
                return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
        elif al_num_eq(c0, 99):
            need = (xa_be_x64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(ins)) - 1))) if al_equal(op, "call.clo") else ((
                lambda args:
                    (
                        lambda rt_name:
                            (
                                xa_be_x64_max2(0, al_wrap((xa_list_len(args) - 1)))
                                if (stringp(rt_name) and al_truthy(xa_be_x64_rt_variadic_p(rt_name)))
                                else 0
                            )
                    )(xa_air_v_callee_name(args))
            )(xa_air_inst_args(ins)) if al_equal(op, "call.rt") else 0))
            return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, need), (fl | 1))
        elif al_num_eq(c0, 104):
            if al_equal(op, "h.mv.call"):
                need = xa_be_x64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(ins)) - 1)))
                return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, need), (fl | 1))
            elif al_equal(op, "h.arena.exit"):
                need = (xa_list_len(xa_air_inst_args(ins)) if (xa_list_len(xa_air_inst_dsts(ins)) > 1) else 0)
                return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, need), (fl | 1))
            elif al_equal(op, "h.clo.new"):
                na = xa_list_len(xa_air_inst_args(ins))
                if (na > 1):
                    return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, xa_be_x64_max2(mx, na), (fl | 1))
                else:
                    return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
            elif (al_equal(op, "h.arena.enter") or al_equal(op, "h.catch.enter")):
                return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, (fl | 1))
            else:
                return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)
        else:
            return xa_be_x64_scan_blk_frame(insts, al_wrap((i + 1)), n, mx, fl)

# Single-pass function scan returning (cons max-stage flags) with bits 1=call, 2=alloca, 4=fp.get, 8=switch.
def xa_be_x64_scan_fn_frame(blks, i, n, mx, fl):
    if (i >= n):
        return cons(mx, fl)
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        r1 = xa_be_x64_scan_blk_frame(insts, 0, xa_air_v_ninsts(insts), mx, fl)
        mx1 = head(r1)
        fl1 = tail(r1)
        term = xa_air_blk_term(blk)
        if (term is None):
            return xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, fl1)
        else:
            tm_op0 = xa_air_term_op(term)
            tm_op = (tm_op0 if stringp(tm_op0) else (symbol_to_string(tm_op0) if symbolp(tm_op0) else str(tm_op0)))
            c0 = (al_at(tm_op, 0) if (al_len(tm_op) > 0) else 0)
            if al_num_eq(c0, 116):
                targs = xa_air_term_args(term)
                tneed = xa_be_x64_term_stage_need(term)
                thc = (
                    al_equal(tm_op, "tailcall.clo") or
                    (
                        al_equal(tm_op, "tailcall.rt") or
                        (
                            al_equal(tm_op, "trap") and
                            (pairp(targs) and al_equal(str(xa_air_v_op_arg1(head(targs))), "user"))
                        )
                    )
                )
                tdtc = (al_equal(tm_op, "tailcall") or al_equal(tm_op, "tailcall.u"))
                fl2 = ((fl1 | 1) if al_truthy(thc) else fl1)
                fl3 = ((fl2 | 16) if al_truthy(tdtc) else fl2)
                return xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, xa_be_x64_max2(mx1, tneed), fl3)
            elif (al_num_eq(c0, 115) and al_equal(tm_op, "switch")):
                return xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, (fl1 | 8))
            elif (al_num_eq(c0, 104) and al_equal(tm_op, "h.catch-ret")):
                return xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, (fl1 | 1))
            else:
                return xa_be_x64_scan_fn_frame(blks, al_wrap((i + 1)), n, mx1, fl1)

# Concrete x86-64 operand of RA location `loc` for vreg record `vr` (nil when it has none here, so
# `xa-be-x64-vreg-loc` falls back to its checked slow path).
def xa_be_x64_xloc_of_loc(loc, vr, rmap1, tmp0, tmp1):
    if stringp(loc):
        gid = xa_be_x64_gpr_id(loc)
        if (gid >= 0):
            return cons(sym("gpr"), gid)
        else:
            xid = xa_be_x64_xmm_id(loc)
            if (xid >= 0):
                return cons(sym("xmm"), xid)
            else:
                return None
    elif pairp(loc):
        tag = head(loc)
        if al_eq(tag, sym("gc-slot")):
            return cons(sym("mem"), al_wrap((-16 - al_wrap((8 * nth(1, loc))))))
        elif al_eq(tag, sym("raw-slot")):
            off = rmap1.get(nth(1, loc))
            if (off is None):
                return None
            else:
                return cons((sym("mem-simd") if al_equal(xa_air_ra_vreg_rep(vr), "simd") else sym("mem")), off)
        elif al_eq(tag, sym("simd-slot")):
            off = rmap1.get(nth(1, loc))
            if (off is None):
                return None
            else:
                return cons(sym("mem-simd"), off)
        elif al_eq(tag, sym("scratch-slot")):
            return cons(sym("mem"), tmp0)
        elif al_eq(tag, sym("fp-tmp")):
            return cons(sym("mem-16tmp"), tmp0)
        elif al_eq(tag, sym("fp-tmp2")):
            return cons(sym("mem-16tmp"), tmp1)
        elif al_eq(tag, sym("simd-tmp")):
            return cons(sym("mem-simd"), tmp0)
        elif al_eq(tag, sym("simd-tmp2")):
            return cons(sym("mem-simd"), tmp1)
        else:
            return None
    else:
        return None

# Pre-resolve every allocated vreg's concrete x86-64 operand into a single `vname -> xloc` map once per function
# (the fallback form of `xa-be-x64-build-xloc-vec` for vreg tables whose ids are not their indices).
def xa_be_x64_build_xloc_map(vregs, i, n, loc_map, rmap1, tmp0, tmp1, acc):
    if (i >= n):
        return acc
    else:
        vr = al_vec_ref(vregs, i)
        vid = xa_air_ra_vreg_id(vr)
        loc = loc_map.get(vid)
        if (loc is None):
            return xa_be_x64_build_xloc_map(vregs, al_wrap((i + 1)), n, loc_map, rmap1, tmp0, tmp1, acc)
        else:
            xloc = xa_be_x64_xloc_of_loc(loc, vr, rmap1, tmp0, tmp1)
            nacc = (acc if (xloc is None) else map_put(acc, xa_air_ra_vreg_name(vr), xloc))
            return xa_be_x64_build_xloc_map(vregs, al_wrap((i + 1)), n, loc_map, rmap1, tmp0, tmp1, nacc)

# Resolve the reverse-order allocation list into forward vreg order without a list reversal.
# Sparse vreg ids keep the existing name-keyed fallback.
# local
def xa_be_x64_build_xloc_vec(vregs, i, locs, rmap1, tmp0, tmp1, acc):
    if (i < 0):
        return xa_air_list_to_vec(acc)
    else:
        vr = al_vec_ref(vregs, i)
        vid = xa_air_ra_vreg_id(vr)
        if (not (numberp(vid) and al_num_eq(vid, i))):
            return None
        else:
            loc = head(locs)
            return xa_be_x64_build_xloc_vec(vregs, al_wrap((i - 1)), tail(locs), rmap1, tmp0, tmp1, cons((None if (loc is None) else xa_be_x64_xloc_of_loc(loc, vr, rmap1, tmp0, tmp1)), acc))

# Compute the complete x86-64 stack frame layout (counted vs uncounted vs frameless,
# GC header/slots, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area).
def xa_be_x64_build_frame_opts(air_fn, mfn, ra_res, vrep_m, frameless_mode):
    blks = xa_air_fn_blocks(air_fn)
    nb = xa_air_v_nblks(blks)
    valtbl = xa_air_fn_valtbl(air_fn)
    vregs = xa_air_ra_mfn_vregs(mfn)
    nv = al_len(vregs)
    loc_map = xa_air_ra_res_loc_map(ra_res)
    ra_counted = xa_air_ra_res_counted_p(ra_res)
    ra_ngc = xa_air_ra_res_n_gc_slots(ra_res)
    fscan = xa_be_x64_scan_fn_frame(blks, 0, nb, 0, 0)
    max_stage = head(fscan)
    fscan_fl = tail(fscan)
    has_call = al_bool((not al_num_eq((fscan_fl & 1), 0)))
    live_m = xa_be_x64_live_vids(xa_air_ra_ivinfo_ivs(xa_air_ra_res_ivinfo(ra_res)), nv)
    pc_tmp = xa_be_x64_parcopies_need_tmp_p(xa_air_ra_res_parcopies(ra_res))
    saved_roots = xa_be_x64_extract_root_regs(xa_air_ra_res_saved_roots(ra_res), None)
    k_roots = xa_list_len(saved_roots)
    eff_counted = (ra_counted if al_truthy(ra_counted) else al_bool((max_stage > 0)))
    _nhr_chk = (
        raise_err("x64: r12/r13 cannot be allocated in a counted GC frame")
        if (al_truthy(eff_counted) and al_truthy(xa_be_x64_has_heap_reg_p(saved_roots)))
        else None
    )
    eff_ngc_ra = ((ra_ngc if al_truthy(ra_counted) else k_roots) if al_truthy(eff_counted) else 0)
    n_tot = (al_wrap((eff_ngc_ra + max_stage)) if al_truthy(eff_counted) else 0)
    stage_start = eff_ngc_ra
    rscan = xa_be_x64_scan_raw_slots(vregs, 0, nv, loc_map, xa_air_ra_res_loc_vec(ra_res), {}, -1, None, None)
    has_simd = rscan[3]
    simd_m = rscan[0]
    max_raw_idx = xa_be_x64_plan_max_raw(xa_air_ra_res_save_plan(ra_res), rscan[1])
    has_raw = al_bool((max_raw_idx >= 0))
    prof_h = xa_air_v_get_attr(xa_air_fn_attrs(air_fn), "prof-fid")
    prof_fid = (tail(prof_h) if ((not (prof_h is None)) and numberp(tail(prof_h))) else None)
    alloca_scan = (cons(0, {}) if al_num_eq((fscan_fl & 2), 0) else xa_air_ra_scan_allocas(air_fn))
    total_alloca_bytes = head(alloca_scan)
    alloca_offs_map = tail(alloca_scan)
    has_alloca = al_bool((total_alloca_bytes > 0))
    has_mv_extras = al_bool((xa_list_len(xa_air_fn_rets(air_fn)) > 4))
    isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "isr")
    t2_out = xa_be_x64_tier2_out_bytes(air_fn)
    can_frameless_base = (
        al_bool((not al_truthy(eff_counted))) and
        (
            al_bool(al_num_eq(t2_out, 0)) and
            (
                al_bool((not al_truthy(xa_be_x64_tier2_in_p(air_fn)))) and
                (
                    al_bool((not al_truthy(isr_p))) and
                    (
                        al_bool((not al_truthy(has_call))) and
                        (
                            al_bool((saved_roots is None)) and
                            (
                                al_bool((not al_truthy(has_raw))) and
                                (
                                    al_bool((prof_fid is None)) and
                                    (al_bool((not al_truthy(has_alloca))) and al_bool((not al_truthy(has_mv_extras))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
    frameless_p = (None if al_eq(frameless_mode, sym("force-frame")) else ((al_bool((not al_truthy(pc_tmp))) if al_truthy(can_frameless_base) else None) if al_eq(frameless_mode, sym("try-frameless")) else (
        (
            (
                (
                    al_bool((not al_truthy(xa_be_x64_fn_uses_tmp_p(blks, 0, nb, valtbl, xa_be_leaf_nojt_p(air_fn)))))
                    if al_truthy((
                        lambda pk:
                            (al_bool((head(pk) <= 6)) and al_bool((tail(pk) < 2)))
                    )(xa_be_x64_count_params_kinds(xa_air_fn_params(air_fn), 0, 0)))
                    else None
                )
                if (not al_truthy(has_simd))
                else None
            )
            if (not al_truthy(pc_tmp))
            else None
        )
        if al_truthy(can_frameless_base)
        else None
    )))
    rsplit = (
        xa_be_x64_split_raw_slots(0, max_raw_idx, simd_m, None, None)
        if al_truthy(has_raw)
        else cons(None, None)
    )
    s16 = head(rsplit)
    s8 = tail(rsplit)
    n16 = xa_list_len(s16)
    n8 = xa_list_len(s8)
    top_used = al_wrap((8 * al_wrap((1 + n_tot))))
    saved_raw_regs = (None if al_truthy(eff_counted) else (xa_append_fast(saved_roots, ["rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11"]) if al_truthy(isr_p) else saved_roots))
    n_saved_raw = xa_list_len(saved_raw_regs)
    saved_raw_offs = xa_be_x64_map_saved_regs(saved_raw_regs, top_used, None)
    pos_after_saved = al_wrap((top_used + al_wrap((8 * n_saved_raw))))
    pos_after_16 = (
        (
            lambda first16:
                al_wrap((first16 + al_wrap((16 * n16))))
        )(xa_be_x64_align_up(pos_after_saved, 16))
        if (n16 > 0)
        else pos_after_saved
    )
    rmap0 = (xa_be_x64_map_16b_slots(s16, xa_be_x64_align_up(pos_after_saved, 16), {}) if (n16 > 0) else {})
    rmap1 = xa_be_x64_map_8b_slots(s8, pos_after_16, rmap0)
    pos_after_8 = al_wrap((pos_after_16 + al_wrap((8 * n8))))
    prof_off = (0 if (prof_fid is None) else al_wrap((0 - al_wrap((pos_after_8 + 8)))))
    pos_after_prof = (pos_after_8 if (prof_fid is None) else al_wrap((pos_after_8 + 8)))
    tmp_base = xa_be_x64_align_up(pos_after_prof, 16)
    tmp0_off = al_wrap((0 - al_wrap((tmp_base + 16))))
    tmp1_off = al_wrap((0 - al_wrap((tmp_base + 32))))
    tmp2_off = al_wrap((0 - al_wrap((tmp_base + 48))))
    tmp3_off = al_wrap((0 - al_wrap((tmp_base + 64))))
    alloca_start_pos = xa_be_x64_align_up(al_wrap((tmp_base + 64)), 16)
    alloca_end_pos = xa_be_x64_align_up(al_wrap((alloca_start_pos + total_alloca_bytes)), 16)
    alloca_base_rbp_off = (al_wrap((0 - alloca_end_pos)) if al_truthy(has_alloca) else 0)
    total_below = (0 if al_truthy(frameless_p) else (al_wrap((alloca_end_pos + t2_out)) if al_truthy(has_alloca) else al_wrap((xa_be_x64_align_up(al_wrap((tmp_base + 64)), 16) + t2_out))))
    raw_sub = (0 if al_truthy(frameless_p) else al_wrap((total_below - top_used)))
    xloc_v = xa_be_x64_build_xloc_vec(vregs, al_wrap((nv - 1)), rscan[2], rmap1, tmp0_off, tmp1_off, None)
    xloc_map = (
        xa_be_x64_build_xloc_map(vregs, 0, nv, loc_map, rmap1, tmp0_off, tmp1_off, {})
        if (xloc_v is None)
        else xloc_v
    )
    return [
        sym("x64-frame"),
        eff_counted,
        frameless_p,
        eff_ngc_ra,
        max_stage,
        n_tot,
        stage_start,
        saved_roots,
        saved_raw_offs,
        rmap1,
        tmp0_off,
        tmp1_off,
        tmp2_off,
        tmp3_off,
        raw_sub,
        total_below,
        vrep_m,
        has_simd,
        live_m,
        prof_fid,
        prof_off,
        alloca_base_rbp_off,
        alloca_offs_map,
        pos_after_prof,
        top_used,
        xloc_map,
        fscan_fl,
        t2_out
    ]

# Build the default x86-64 frame descriptor using conservative frameless eligibility.
def xa_be_x64_build_frame(air_fn, mfn, ra_res, vrep_m):
    return xa_be_x64_build_frame_opts(air_fn, mfn, ra_res, vrep_m, None)

# Convert RA loc -> concrete x64 operand:
# (cons 'gpr id) | (cons 'xmm id) | (cons 'mem off) | (cons 'mem-simd off) | (cons 'mem-16tmp off)
def xa_be_x64_resolve_loc_typed(loc, simd_p, fr):
    if stringp(loc):
        gid = xa_be_x64_gpr_id(loc)
        if (gid >= 0):
            return cons(sym("gpr"), gid)
        else:
            xid = xa_be_x64_xmm_id(loc)
            if (xid >= 0):
                return cons(sym("xmm"), xid)
            else:
                yid = xa_be_x64_ymm_id(loc)
                if (yid >= 0):
                    return cons(sym("ymm"), yid)
                else:
                    raise RuntimeError(("Unknown x64 register: " + loc))
    elif pairp(loc):
        tag = head(loc)
        if al_eq(tag, sym("gc-slot")):
            return cons(sym("mem"), al_wrap((-16 - al_wrap((8 * nth(1, loc))))))
        elif al_eq(tag, sym("raw-slot")):
            off = xa_be_x64_fr_raw_map(fr).get(nth(1, loc))
            if (off is None):
                raise RuntimeError(("Missing raw-slot offset: " + str(nth(1, loc))))
            else:
                return cons((sym("mem-simd") if al_truthy(simd_p) else sym("mem")), off)
        elif al_eq(tag, sym("simd-slot")):
            off = xa_be_x64_fr_raw_map(fr).get(nth(1, loc))
            if (off is None):
                raise RuntimeError(("Missing simd-slot offset: " + str(nth(1, loc))))
            else:
                return cons(sym("mem-simd"), off)
        elif al_eq(tag, sym("scratch-slot")):
            return cons(sym("mem"), xa_be_x64_fr_tmp0(fr))
        elif al_eq(tag, sym("fp-tmp")):
            return cons(sym("mem-16tmp"), xa_be_x64_fr_tmp0(fr))
        elif al_eq(tag, sym("fp-tmp2")):
            return cons(sym("mem-16tmp"), xa_be_x64_fr_tmp1(fr))
        elif al_eq(tag, sym("simd-tmp")):
            return cons(sym("mem-simd"), xa_be_x64_fr_tmp0(fr))
        elif al_eq(tag, sym("simd-tmp2")):
            return cons(sym("mem-simd"), xa_be_x64_fr_tmp1(fr))
        elif al_eq(tag, sym("ymm-tmp")):
            return cons(sym("mem-ymm"), xa_be_x64_fr_tmp3(fr))
        else:
            raise RuntimeError(("Unsupported loc: " + format_sexp(loc)))
    else:
        raise RuntimeError(("Invalid loc: " + format_sexp(loc)))

# Resolve an RA location to a non-SIMD concrete x86-64 operand (gpr, xmm, or rbp-relative mem).
def xa_be_x64_resolve_loc(loc, fr):
    return xa_be_x64_resolve_loc_typed(loc, None, fr)

# Compute the rbp displacement for counted GC slot s: -16 - 8*s (below saved rbp and slot-count header).
def xa_be_x64_gc_slot_off(s):
    return al_wrap((-16 - al_wrap((8 * s))))

# Compute the rbp displacement for reusable GC staging slot idx.
def xa_be_x64_stage_slot_off(fr, idx):
    return xa_be_x64_gc_slot_off(al_wrap((xa_be_x64_fr_stage_start(fr) + idx)))

# Return the lowest rbp displacement of a reversed-order staged argv array so [argv + 8*j] ascends.
def xa_be_x64_stage_argv_off(fr, argc):
    return xa_be_x64_gc_slot_off(al_wrap((xa_be_x64_fr_stage_start(fr) + al_wrap((argc - 1)))))

# State threaded through codegen:
# (list acc cold-acc cmod)
# Prepend one x86-64 IR instruction onto the hot code accumulator in codegen state.
def xa_be_x64_emit(ins, st):
    return cons(cons(ins, head(st)), tail(st))

# Prepend `ins` onto the hot code accumulator only when `p` holds (an optional step of an `->>` emission chain).
def xa_be_x64_emit_if(p, ins, st):
    if al_truthy(p):
        return xa_be_x64_emit(ins, st)
    else:
        return st

# Prepend one x86-64 IR instruction onto the out-of-line cold code accumulator.
def xa_be_x64_emit_cold(ins, st):
    return [nth(0, st), cons(ins, nth(1, st)), nth(2, st)]

# Allocate a fresh local code label from the module state while preserving accumulators.
def xa_be_x64_new_lbl(pfx, st):
    lp = xa_cmod_label(pfx, nth(2, st))
    return cons(head(lp), [nth(0, st), nth(1, st), tail(lp)])

# Extract the hardware GPR id (0..15) from a resolved operand, or -1 if memory/XMM.
def xa_be_x64_op_gpr_id(xloc):
    if (pairp(xloc) and al_eq(head(xloc), sym("gpr"))):
        return tail(xloc)
    else:
        return -1

# Extract the hardware XMM id (0..15) from a resolved operand, or -1 if memory/GPR.
def xa_be_x64_op_xmm_id(xloc):
    if (pairp(xloc) and al_eq(head(xloc), sym("xmm"))):
        return tail(xloc)
    else:
        return -1

# Return the first candidate register id not present in the forbidden set.
def xa_be_x64_pick_temp_loop(cands: XaBeX64I64List, forbid: XaBeX64I64List) -> int:
    if (cands is None):
        return 0
    elif al_truthy(xa_be_x64_in_list_p(head(cands), forbid)):
        return xa_be_x64_pick_temp_loop(tail(cands), forbid)
    else:
        return head(cands)

# Pick a temporary GPR outside the forbidden list (preferring caller-saved regs) for save/restore use.
def xa_be_x64_pick_gpr_temp(forbid: XaBeX64I64List) -> int:
    return xa_be_x64_pick_temp_loop([0, 1, 2, 6, 7, 8, 9, 10], forbid)

# Pick a temporary XMM register outside the forbidden list from frame fr's candidate list: `(15 14 0 1 2 3)` for every
# frame except a Win64 leaf frame, whose list `(5 4 3 2 1 0)` (frame slot 29) keeps every pick volatile, so no Win64 leaf
# lowering ever names xmm6..xmm15 (docs/ALIEN-LEAF-CABI-DESIGN.md Section 3.6).
def xa_be_x64_pick_xmm_temp(fr, forbid: XaBeX64I64List) -> int:
    return xa_be_x64_pick_temp_loop(xa_be_x64_fr_xmm_cands(fr), forbid)

# XMM temporary candidate list of frame fr (slot 29 when present, else the shared `(15 14 0 1 2 3)`).
def xa_be_x64_fr_xmm_cands(fr) -> XaBeX64I64List:
    if (vecp(fr) and (al_len(fr) > 29) and pairp(fr[29])):
        return fr[29]
    else:
        return [15, 14, 0, 1, 2, 3]

# Frame fr with slot 29 set to the XMM temporary candidate list cands (fr unchanged when cands is nil).
def xa_be_x64_fr_with_xmm_cands(fr, cands):
    if ((cands is None) or (not al_num_eq(al_len(fr), 29))):
        return fr
    else:
        return xa_air_list_to_vec(append(xa_be_x64_vec_to_list(fr), [cands]))

# Emit a move loading a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand into a target GPR; a dead
# (nil) location is a no-op and any other location fails closed.
def xa_be_x64_load_gpr(xloc, reg, st):
    tag = (head(xloc) if pairp(xloc) else None)
    val = (tail(xloc) if pairp(xloc) else None)
    if al_eq(tag, sym("gpr")):
        if al_num_eq(val, reg):
            return st
        else:
            return xa_be_x64_emit([1, reg, val], st)
    elif (al_eq(tag, sym("mem")) or
        al_eq(tag, sym("mem-simd")) or
        al_eq(tag, sym("mem-16tmp")) or
        al_eq(tag, sym("mem-ymm"))):
        return xa_be_x64_emit([2, reg, 5, val], st)
    elif al_eq(tag, sym("xmm")):
        return xa_be_x64_emit([80, reg, val], st)
    elif (tag is None):
        return st
    else:
        raise RuntimeError(("x64: GPR load from unsupported location " + format_sexp(xloc)))

# Emit a move storing a GPR value into a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand; a dead
# (nil) location is a no-op and any other location fails closed.
def xa_be_x64_store_gpr(xloc, reg, st):
    tag = (head(xloc) if pairp(xloc) else None)
    val = (tail(xloc) if pairp(xloc) else None)
    if al_eq(tag, sym("gpr")):
        if al_num_eq(val, reg):
            return st
        else:
            return xa_be_x64_emit([1, val, reg], st)
    elif (al_eq(tag, sym("mem")) or
        al_eq(tag, sym("mem-simd")) or
        al_eq(tag, sym("mem-16tmp")) or
        al_eq(tag, sym("mem-ymm"))):
        return xa_be_x64_emit([3, 5, val, reg], st)
    elif al_eq(tag, sym("xmm")):
        return xa_be_x64_emit([79, val, reg], st)
    elif (tag is None):
        return st
    else:
        raise RuntimeError(("x64: GPR store to unsupported location " + format_sexp(xloc)))

# Load a resolved operand into an XMM register, copying all 128 bits with a register `movdqa` when the function
# uses SIMD (movsd only copies the low 64 bits; a stack round trip would sit on every loop-carried vector).
def xa_be_x64_load_xmm(xloc, xreg, fr, st):
    tag = head(xloc)
    val = tail(xloc)
    if al_eq(tag, sym("xmm")):
        if al_num_eq(val, xreg):
            return st
        elif al_truthy(xa_be_x64_fr_has_simd(fr)):
            return xa_be_x64_emit([152, xreg, val], st)
        else:
            return xa_be_x64_emit([94, xreg, val], st)
    elif al_eq(tag, sym("mem")):
        return xa_be_x64_emit([95, xreg, 5, val], st)
    elif (al_eq(tag, sym("mem-simd")) or al_eq(tag, sym("mem-16tmp"))):
        return xa_be_x64_emit([97, xreg, 5, val], st)
    elif al_eq(tag, sym("gpr")):
        return xa_be_x64_emit([79, xreg, val], st)
    elif (al_eq(tag, sym("ymm")) or al_eq(tag, sym("mem-ymm"))):
        raise RuntimeError(("x64 SIMD: 128-bit load from a 256-bit location " + format_sexp(xloc)))
    else:
        return st

# Construct a width-appropriate XMM save instruction (movups if SIMD is active, else movsd).
def xa_be_x64_xmm_save_ins(fr, base, disp, xreg):
    return [(98 if al_truthy(xa_be_x64_fr_has_simd(fr)) else 96), base, disp, xreg]

# Construct a width-appropriate XMM restore instruction (movups if SIMD is active, else movsd).
def xa_be_x64_xmm_rest_ins(fr, xreg, base, disp):
    return [(97 if al_truthy(xa_be_x64_fr_has_simd(fr)) else 95), xreg, base, disp]

# True when XMM `x` is the target's reserved FP scratch (`xmm15` on SysV and Android x86-64: the allocator never
# assigns it and no caller expects it preserved), so a lowering temporary there needs no save or restore.
def xa_be_x64_xmm_free_p(fr, x):
    return (al_bool(al_num_eq(x, 15)) and (al_bool((al_len(fr) > 28)) and al_bool((not (fr[28] is None)))))

# Save XMM temporary `x` to `[base + disp]` before a lowering clobbers it, unless it is the free FP scratch.
def xa_be_x64_emit_xmm_tmp_save(fr, base, disp, x, st):
    if al_truthy(xa_be_x64_xmm_free_p(fr, x)):
        return st
    else:
        return xa_be_x64_emit(xa_be_x64_xmm_save_ins(fr, base, disp, x), st)

# Restore XMM temporary `x` from `[base + disp]` after a lowering clobbered it, unless it is the free FP scratch.
def xa_be_x64_emit_xmm_tmp_rest(fr, x, base, disp, st):
    if al_truthy(xa_be_x64_xmm_free_p(fr, x)):
        return st
    else:
        return xa_be_x64_emit(xa_be_x64_xmm_rest_ins(fr, x, base, disp), st)

# Save XMM temporary `x` with explicit store opcode `op` (96 movsd, 98 movupd) unless it is the free FP scratch.
def xa_be_x64_emit_xmm_tmp_save_op(fr, op, disp, x, st):
    if al_truthy(xa_be_x64_xmm_free_p(fr, x)):
        return st
    else:
        return xa_be_x64_emit([op, 5, disp, x], st)

# Restore XMM temporary `x` with explicit load opcode `op` (95 movsd, 97 movupd) unless it is the free FP scratch.
def xa_be_x64_emit_xmm_tmp_rest_op(fr, op, x, disp, st):
    if al_truthy(xa_be_x64_xmm_free_p(fr, x)):
        return st
    else:
        return xa_be_x64_emit([op, x, 5, disp], st)

# Frame `fr` extended with slot 28: whether the RA target reserves `xmm15` as the free FP scratch (shorter
# hand-built frames are first padded with a nil `fscan-fl` and a 0 Tier-2 outgoing area).
def xa_be_x64_fr_with_scratch(fr, target):
    if (al_len(fr) > 28):
        return fr
    else:
        pad = ([None, 0] if al_num_eq(al_len(fr), 26) else ([0] if al_num_eq(al_len(fr), 27) else None))
        return xa_air_list_to_vec(append(xa_be_x64_vec_to_list(fr), append(pad, [xa_air_ra_tgt_is_reserved_p(target, "xmm15")])))

# Store an XMM register into a resolved destination, preserving 128-bit SIMD lanes when active.
def xa_be_x64_store_xmm(xloc, xreg, fr, st):
    tag = head(xloc)
    val = tail(xloc)
    if al_eq(tag, sym("xmm")):
        if al_num_eq(val, xreg):
            return st
        elif al_truthy(xa_be_x64_fr_has_simd(fr)):
            tmp3 = xa_be_x64_fr_tmp3(fr)
            __th_1 = st
            __th_2 = xa_be_x64_emit([98, 5, tmp3, xreg], __th_1)
            return xa_be_x64_emit([97, val, 5, tmp3], __th_2)
        else:
            return xa_be_x64_emit([94, val, xreg], st)
    elif al_eq(tag, sym("mem")):
        return xa_be_x64_emit([96, 5, val, xreg], st)
    elif (al_eq(tag, sym("mem-simd")) or al_eq(tag, sym("mem-16tmp"))):
        return xa_be_x64_emit([98, 5, val, xreg], st)
    elif al_eq(tag, sym("gpr")):
        return xa_be_x64_emit([80, val, xreg], st)
    elif (al_eq(tag, sym("ymm")) or al_eq(tag, sym("mem-ymm"))):
        raise RuntimeError(("x64 SIMD: 128-bit store to a 256-bit location " + format_sexp(xloc)))
    else:
        return st

# Narrow a widened 256-bit location to its 128-bit view: `ymm` -> `xmm` register, `mem-ymm` temp -> `mem-simd`.
def xa_be_x64_narrow_xloc(xloc):
    if al_eq(head(xloc), sym("ymm")):
        return cons(sym("xmm"), tail(xloc))
    elif al_eq(head(xloc), sym("mem-ymm")):
        return cons(sym("mem-simd"), tail(xloc))
    else:
        return xloc

# Emit a move between any two resolved x86-64 locations, routing mem-to-mem copies through
# unallocated scratch r11 (two 8-byte moves for 16-byte SIMD slots). 256-bit `ymm` registers move to each other
# (`vmovapd`) and to the 32-byte `mem-ymm` cycle temp (`vmovupd`); any other `ymm`/`mem-ymm` move is narrowed.
def xa_be_x64_mov_xloc(dst_xloc, src_xloc, fr, st):
    if al_equal(dst_xloc, src_xloc):
        return st
    else:
        dt = head(dst_xloc)
        dv = tail(dst_xloc)
        s_t = head(src_xloc)
        sv = tail(src_xloc)
        if (al_eq(dt, sym("ymm")) or
            al_eq(s_t, sym("ymm")) or
            al_eq(dt, sym("mem-ymm")) or
            al_eq(s_t, sym("mem-ymm"))):
            if (al_eq(dt, sym("ymm")) and al_eq(s_t, sym("ymm"))):
                return xa_be_x64_emit([164, dv, sv], st)
            elif (al_eq(dt, sym("ymm")) and al_eq(s_t, sym("mem-ymm"))):
                return xa_be_x64_emit([106, dv, 5, sv], st)
            elif (al_eq(dt, sym("mem-ymm")) and al_eq(s_t, sym("ymm"))):
                return xa_be_x64_emit([107, 5, dv, sv], st)
            elif (al_eq(dt, sym("mem-ymm")) and al_eq(s_t, sym("mem-ymm"))):
                raise RuntimeError("x64 SIMD: 256-bit cycle temp copied onto itself")
            else:
                return xa_be_x64_mov_xloc(xa_be_x64_narrow_xloc(dst_xloc), xa_be_x64_narrow_xloc(src_xloc), fr, st)
        elif al_eq(dt, sym("gpr")):
            return xa_be_x64_load_gpr(src_xloc, dv, st)
        elif al_eq(s_t, sym("gpr")):
            return xa_be_x64_store_gpr(dst_xloc, sv, st)
        elif al_eq(dt, sym("xmm")):
            return xa_be_x64_load_xmm(src_xloc, dv, fr, st)
        elif al_eq(s_t, sym("xmm")):
            return xa_be_x64_store_xmm(dst_xloc, sv, fr, st)
        elif ((al_eq(dt, sym("mem-simd")) or al_eq(dt, sym("mem-16tmp"))) and
            (al_eq(s_t, sym("mem-simd")) or al_eq(s_t, sym("mem-16tmp")))):
            __th_1 = st
            __th_2 = xa_be_x64_emit([2, 11, 5, sv], __th_1)
            __th_3 = xa_be_x64_emit([3, 5, dv, 11], __th_2)
            __th_4 = xa_be_x64_emit([2, 11, 5, al_wrap((sv + 8))], __th_3)
            return xa_be_x64_emit([3, 5, al_wrap((dv + 8)), 11], __th_4)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([2, 11, 5, sv], __th_1)
            return xa_be_x64_emit([3, 5, dv, 11], __th_2)

# Lower a cycle-free sequence of RA parallel-copy moves into concrete x86-64 instructions.
def xa_be_x64_emit_parcopy_movs(movs, fr, st):
    if (movs is None):
        return st
    else:
        m = head(movs)
        dloc = xa_be_x64_resolve_loc(nth(1, m), fr)
        sloc = xa_be_x64_resolve_loc(nth(2, m), fr)
        return xa_be_x64_emit_parcopy_movs(tail(movs), fr, xa_be_x64_mov_xloc(dloc, sloc, fr, st))

# Allocate a parallel-safe, unique static data label prefixed with the module's object prefix.
def xa_be_x64_new_data_lbl(pfx, st):
    lp = xa_cmod_next_id(nth(2, st))
    cm1 = tail(lp)
    return cons(xa_obj_sym(pfx, head(lp), cm1), [nth(0, st), nth(1, st), cm1])

# Emit an 8B-aligned immutable static f64 heap box (header 4312 + raw bits) in .data
# and load its tag-5 pointer into reg.
def xa_be_x64_emit_static_f64_box(bits, reg, st):
    lp = xa_be_x64_new_data_lbl("xbx_df64_", st)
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
    __th_3 = xa_be_x64_emit([15, reg, lbl], __th_2)
    return xa_be_x64_emit([11, reg, 5], __th_3)

# Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
# 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
def xa_be_x64_emit_raw_str_data(lbl, payload, cm):
    n = al_len(payload)
    __th_1 = cm
    __th_2 = xa_cmod_emit_data([50], __th_1)
    __th_3 = xa_cmod_emit_data([0, lbl], __th_2)
    __th_4 = xa_cmod_emit_data([48, payload], __th_3)
    return xa_cmod_emit_data([49, al_wrap((xa_be_x64_align_up(al_wrap((n + 1)), 8) - n))], __th_4)

# Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-x64-load-const-reg and laid
# out from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
def xa_be_x64_raw_str_align_ok_p(n):
    if (n < 0):
        return True
    else:
        dm = map_put({}, "rs", ["raw", al_sub("0123456789abcdefghijklmnopqrstuvwxyz", 0, n)])
        st = xa_be_x64_load_const_reg([sym("imm-data"), "rs"], 0, None, dm, [None, None, xa_cmod_new()])
        items = reverse(xa_cmod_xcmdata(nth(2, st)))
        p1 = xa_pass1_loop(items, 3, 0, None)
        li = nth(1, items)
        if (al_num_eq(head(li), 0) and
            al_num_eq(xa_lookup_label(nth(1, li), tail(p1)), 8) and
            al_num_eq(head(p1), al_wrap((8 + xa_be_x64_align_up(al_wrap((n + 1)), 8))))):
            return xa_be_x64_raw_str_align_ok_p(al_wrap((n - 1)))
        else:
            return None

# Self-test helper: an xa-rt-data-bclo static closure record laid out from an odd offset must self-align to 8 (its
# tagged value is address + 4) and span exactly 40 bytes.
def xa_be_x64_bclo_align_ok_p():
    p1 = xa_pass1_loop(reverse(xa_rt_data_bclo("c", "f", 1, None)), 3, 0, None)
    return (al_bool(al_num_eq(xa_lookup_label("c", tail(p1)), 8)) and al_bool(al_num_eq(head(p1), 48)))

# Pack a list of byte values little-endian into 64-bit data words in the module data section.
def xa_be_x64_emit_byte_list_data(xs, cm):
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
        qw = xa_be_x64_u64_to_i64((lo32 + (hi32 * 4294967296)))
        return xa_be_x64_emit_byte_list_data(rest, xa_cmod_emit_data([46, qw], cm))

# Emit a sequence of 64-bit integer words into the module data section.
def xa_be_x64_emit_i64_list_data(xs, cm):
    if (xs is None):
        return cm
    else:
        return xa_be_x64_emit_i64_list_data(tail(xs), xa_cmod_emit_data([46, head(xs)], cm))

# Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section.
def xa_be_x64_emit_i32_list_data(xs, cm):
    if (xs is None):
        return cm
    else:
        w0 = ((head(xs) + 4294967296) % 4294967296)
        w1 = (((head(tail(xs)) + 4294967296) % 4294967296) if pairp(tail(xs)) else 0)
        rest = (tail(tail(xs)) if pairp(tail(xs)) else None)
        qw = xa_be_x64_u64_to_i64((w0 + (w1 * 4294967296)))
        return xa_be_x64_emit_i32_list_data(rest, xa_cmod_emit_data([46, qw], cm))

# Tail-recursively convert a vector slice to a list.
def xa_be_x64_vec_to_list_loop[A](v: list[A], i: int, n: int, acc: list[A]) -> list[A]:
    if (i >= n):
        return reverse(acc)
    else:
        return xa_be_x64_vec_to_list_loop(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Normalize a compile-time vector or list datum into a plain list for static data emission.
def xa_be_x64_vec_to_list(v):
    if vecp(v):
        return xa_be_x64_vec_to_list_loop(v, 0, al_len(v), None)
    else:
        return v

# Load constant operand into GPR `reg`, updating `cmod` in `st`
def xa_be_x64_load_const_reg(op, reg, box_int_p, data_map, st):
    tag = xa_air_v_op_tag(op)
    a1 = xa_air_v_op_arg1(op)
    if al_eq(tag, sym("imm-nil")):
        return xa_be_x64_emit([4, reg, 7], st)
    elif al_eq(tag, sym("imm-t")):
        return xa_be_x64_emit([16, reg, "rt_val_t"], st)
    elif al_eq(tag, sym("imm-i")):
        if al_truthy(box_int_p):
            if al_truthy(xa_be_x64_fixnum_fits(a1)):
                return xa_be_x64_emit([4, reg, (a1 * 8)], st)
            else:
                pair = xa_cmod_intern_big(number_to_string(a1), nth(2, st))
                lbl = xa_obj_sym("xbig_", head(pair), tail(pair))
                st1 = [nth(0, st), nth(1, st), tail(pair)]
                return xa_be_x64_emit([16, reg, lbl], st1)
        else:
            return xa_be_x64_emit([4, reg, a1], st)
    elif al_eq(tag, sym("imm-sym")):
        low = string_downcase(a1)
        if al_equal(low, "t"):
            return xa_be_x64_emit([16, reg, "rt_val_t"], st)
        else:
            pair = xa_cmod_intern_sym(low, nth(2, st))
            lbl = xa_obj_sym("xsym_", head(pair), tail(pair))
            st1 = [nth(0, st), nth(1, st), tail(pair)]
            return xa_be_x64_emit([16, reg, lbl], st1)
    elif al_eq(tag, sym("imm-str")):
        if al_num_eq(al_len(a1), 0):
            return xa_be_x64_emit([16, reg, "rt_val_empty_str"], st)
        else:
            pair = xa_cmod_intern_str(a1, nth(2, st))
            lbl = xa_obj_sym("xstr_", head(pair), tail(pair))
            st1 = [nth(0, st), nth(1, st), tail(pair)]
            __th_1 = st1
            __th_2 = xa_be_x64_emit([15, reg, lbl], __th_1)
            return xa_be_x64_emit([11, reg, 2], __th_2)
    elif al_eq(tag, sym("imm-f")):
        spbits = xa_be_x64_float_special_bits(a1)
        if (not (spbits is None)):
            if al_truthy(box_int_p):
                return xa_be_x64_emit_static_f64_box(spbits, reg, st)
            else:
                return xa_be_x64_emit([4, reg, spbits], st)
        elif al_truthy(xa_air_hex_imm_p(a1)):
            hbits = xa_be_x64_parse_hex_i64(a1)
            if al_truthy(box_int_p):
                return xa_be_x64_emit_static_f64_box(hbits, reg, st)
            else:
                return xa_be_x64_emit([4, reg, hbits], st)
        else:
            fv = f64(a1)
            pair = xa_cmod_add_quote(fv, nth(2, st))
            lbl = xa_obj_sym("xq_", head(pair), tail(pair))
            st1 = [nth(0, st), nth(1, st), tail(pair)]
            if al_truthy(box_int_p):
                return xa_be_x64_emit([16, reg, lbl], st1)
            else:
                __th_1 = st1
                __th_2 = xa_be_x64_emit([16, reg, lbl], __th_1)
                return xa_be_x64_emit([2, reg, reg, 3], __th_2)
    elif al_eq(tag, sym("imm-data")):
        entry = (None if (data_map is None) else data_map.get(a1))
        if (entry is None):
            return xa_be_x64_emit([4, reg, 7], st)
        else:
            kind = nth(0, entry)
            payload = nth(1, entry)
            if al_equal(kind, "string"):
                return xa_be_x64_load_const_reg([sym("imm-str"), payload], reg, box_int_p, data_map, st)
            elif al_equal(kind, "bytes"):
                if stringp(payload):
                    return xa_be_x64_load_const_reg([sym("imm-str"), payload], reg, box_int_p, data_map, st)
                else:
                    lp = xa_be_x64_new_data_lbl("xbx_db_", st)
                    lbl = head(lp)
                    st1 = tail(lp)
                    bs = xa_be_x64_vec_to_list(payload)
                    n = xa_list_len(bs)
                    aligned = xa_be_x64_align_up((17 + n), 8)
                    hdr = (16 + (aligned * 256))
                    cm0 = (
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    (
                                        lambda __th_3:
                                            (
                                                lambda __th_4:
                                                    (lambda __th_5: xa_be_x64_emit_byte_list_data(bs, __th_5))(xa_cmod_emit_data([46, n], __th_4))
                                            )(xa_cmod_emit_data([46, hdr], __th_3))
                                    )(xa_cmod_emit_data([0, lbl], __th_2))
                            )(xa_cmod_emit_data([50], __th_1))
                    )(nth(2, st1))
                    cm1 = (xa_cmod_emit_data([46, 0], cm0) if al_num_eq((n % 8), 0) else cm0)
                    __th_1 = [nth(0, st1), nth(1, st1), cm1]
                    __th_2 = xa_be_x64_emit([15, reg, lbl], __th_1)
                    return xa_be_x64_emit([11, reg, 2], __th_2)
            elif al_equal(kind, "raw"):
                if numberp(payload):
                    return xa_be_x64_emit([4, reg, payload], st)
                elif stringp(payload):
                    lp = xa_be_x64_new_data_lbl("xbx_dr_", st)
                    lbl = head(lp)
                    st1 = tail(lp)
                    cm1 = xa_be_x64_emit_raw_str_data(lbl, payload, nth(2, st1))
                    return xa_be_x64_emit([15, reg, lbl], [nth(0, st1), nth(1, st1), cm1])
                elif (pairp(payload) or vecp(payload)):
                    lp = xa_be_x64_new_data_lbl("xbx_dr_", st)
                    lbl = head(lp)
                    st1 = tail(lp)
                    bs = xa_be_x64_vec_to_list(payload)
                    cm1 = xa_be_x64_emit_byte_list_data(bs, xa_cmod_emit_data([0, lbl], xa_cmod_emit_data([50], nth(2, st1))))
                    return xa_be_x64_emit([15, reg, lbl], [nth(0, st1), nth(1, st1), cm1])
                else:
                    return xa_be_x64_emit([4, reg, 0], st)
            elif al_equal(kind, "symbol"):
                return xa_be_x64_load_const_reg([sym("imm-sym"), str(payload)], reg, box_int_p, data_map, st)
            elif al_equal(kind, "bigint"):
                dec = (payload if stringp(payload) else number_to_string(payload))
                pair = xa_cmod_intern_big(dec, nth(2, st))
                lbl = xa_obj_sym("xbig_", head(pair), tail(pair))
                st1 = [nth(0, st), nth(1, st), tail(pair)]
                return xa_be_x64_emit([16, reg, lbl], st1)
            elif al_equal(kind, "f64"):
                s = (f64_to_str(payload) if f64p(payload) else str(payload))
                if (f64p(payload) and (xa_be_x64_float_special_bits(s) is None)):
                    pair = xa_be_x64_data_quote(kind, a1, payload, nth(2, st))
                    lbl = xa_obj_sym("xq_", head(pair), tail(pair))
                    st1 = [nth(0, st), nth(1, st), tail(pair)]
                    if al_truthy(box_int_p):
                        return xa_be_x64_emit([16, reg, lbl], st1)
                    else:
                        __th_1 = st1
                        __th_2 = xa_be_x64_emit([16, reg, lbl], __th_1)
                        return xa_be_x64_emit([2, reg, reg, 3], __th_2)
                else:
                    return xa_be_x64_load_const_reg([sym("imm-f"), s], reg, box_int_p, data_map, st)
            elif (al_equal(kind, "u8-vec") or al_equal(kind, "i32-vec") or al_equal(kind, "i64-vec")):
                lp = xa_be_x64_new_data_lbl("xbx_dtv_", st)
                lbl = head(lp)
                st1 = tail(lp)
                xs = (None if (payload is None) else xa_be_x64_vec_to_list(payload))
                n = xa_list_len(xs)
                knum = (248 if al_equal(kind, "u8-vec") else (184 if al_equal(kind, "i32-vec") else 136))
                eb = (1 if al_equal(kind, "u8-vec") else (4 if al_equal(kind, "i32-vec") else 8))
                aligned = xa_be_x64_align_up((16 + (n * eb)), 8)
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
                __th_1 = (xa_be_x64_emit_byte_list_data(xs, cm1) if al_equal(kind, "u8-vec") else (xa_be_x64_emit_i32_list_data(xs, cm1) if al_equal(kind, "i32-vec") else xa_be_x64_emit_i64_list_data(xs, cm1)))
                __th_2 = [nth(0, st1), nth(1, st1), __th_1]
                __th_3 = xa_be_x64_emit([15, reg, lbl], __th_2)
                return xa_be_x64_emit([11, reg, 5], __th_3)
            elif (al_equal(kind, "pair") or al_equal(kind, "vec") or al_equal(kind, "map")):
                cm = nth(2, st)
                pair = xa_be_x64_data_quote(kind, a1, payload, cm)
                lbl = xa_obj_sym("xq_", head(pair), tail(pair))
                st1 = [nth(0, st), nth(1, st), tail(pair)]
                return xa_be_x64_emit([16, reg, lbl], st1)
            else:
                return xa_be_x64_emit([4, reg, 7], st)
    else:
        return xa_be_x64_emit([4, reg, 7], st)

# Look up an AIR vreg's pre-resolved concrete x86-64 operand in O(1) (frame slot 25: the vreg-id-indexed vector of
# `xa-be-x64-build-xloc-vec`, or a `vname -> xloc` map), falling back to exact error diagnostics on a miss.
def xa_be_x64_vreg_loc(vname, loc_map, vmap, fr):
    xm = al_at(fr, 25)
    if vecp(xm):
        vid = xa_air_ra_vmap_get(vmap, vname)
        xloc = (al_vec_ref(xm, vid) if (numberp(vid) and (vid >= 0) and (vid < al_len(xm))) else None)
        if (xloc is None):
            return xa_be_x64_vreg_loc_slow(vname, vid, loc_map, fr)
        else:
            return xloc
    else:
        xloc = xm.get(vname)
        if (xloc is None):
            return xa_be_x64_vreg_loc_slow(vname, xa_air_ra_vmap_get(vmap, vname), loc_map, fr)
        else:
            return xloc

# Checked resolution of a vreg (`vid`: its id, nil when unknown) with no pre-resolved operand.
def xa_be_x64_vreg_loc_slow(vname, vid, loc_map, fr):
    if (vid is None):
        raise RuntimeError(("Unknown AIR vreg: " + vname))
    else:
        loc = loc_map.get(vid)
        if (loc is None):
            raise RuntimeError(("Unallocated AIR vreg: " + vname))
        elif stringp(loc):
            gid = xa_be_x64_gpr_id(loc)
            if (gid >= 0):
                return cons(sym("gpr"), gid)
            else:
                xid = xa_be_x64_xmm_id(loc)
                if (xid >= 0):
                    return cons(sym("xmm"), xid)
                else:
                    raise RuntimeError(("Unknown x64 register: " + loc))
        else:
            rep = xa_air_ra_vrep_get(xa_be_x64_fr_vrep_m(fr), vid)
            simd_p = (al_bool((not (rep is None))) and al_equal(rep, "simd"))
            return xa_be_x64_resolve_loc_typed(loc, simd_p, fr)

# Load either a vreg or a constant AIR operand into a target GPR.
def xa_be_x64_load_op_gpr(op, reg, loc_map, vmap, fr, box_int_p, data_map, st):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_be_x64_load_gpr(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr), reg, st)
    else:
        return xa_be_x64_load_const_reg(op, reg, box_int_p, data_map, st)

# Load a vreg or constant AIR operand into an XMM register (routing immediates via r11 + movq).
def xa_be_x64_load_op_xmm(op, xreg, loc_map, vmap, fr, data_map, st):
    tag = xa_air_v_op_tag(op)
    if al_eq(tag, sym("var")):
        return xa_be_x64_load_xmm(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr), xreg, fr, st)
    else:
        __th_1 = st
        __th_2 = xa_be_x64_load_const_reg(op, 11, None, data_map, __th_1)
        return xa_be_x64_emit([79, xreg, 11], __th_2)

# Extract a sign-extended imm32 value for direct mov qword [mem], imm32 stores, or nil if unencodable.
def xa_be_x64_const_i32_if_ok(op, box_int_p, data_map):
    tag = xa_air_v_op_tag(op)
    a1 = xa_air_v_op_arg1(op)
    if al_eq(tag, sym("imm-nil")):
        return 7
    elif al_eq(tag, sym("imm-i")):
        if al_truthy(box_int_p):
            if al_truthy(xa_be_x64_fixnum_fits(a1)):
                v = (a1 * 8)
                if al_truthy(xa_be_x64_i32_fits(v)):
                    return v
                else:
                    return None
            else:
                return None
        elif al_truthy(xa_be_x64_i32_fits(a1)):
            return a1
        else:
            return None
    elif al_eq(tag, sym("imm-data")):
        entry = (None if (data_map is None) else data_map.get(a1))
        if ((not (entry is None)) and
            al_equal(nth(0, entry), "raw") and
            numberp(nth(1, entry)) and
            al_truthy(xa_be_x64_i32_fits(nth(1, entry)))):
            return nth(1, entry)
        else:
            return None
    else:
        return None

# Materialize a constant AIR operand directly into a GPR or memory slot (using mov-mi64 when imm32 fits).
def xa_be_x64_store_const_xloc(dst_xloc, op, box_int_p, data_map, st):
    if al_eq(head(dst_xloc), sym("gpr")):
        return xa_be_x64_load_const_reg(op, tail(dst_xloc), box_int_p, data_map, st)
    else:
        imm32 = (
            xa_be_x64_const_i32_if_ok(op, box_int_p, data_map)
            if al_eq(head(dst_xloc), sym("mem"))
            else None
        )
        if (not (imm32 is None)):
            return xa_be_x64_emit([142, 5, tail(dst_xloc), imm32], st)
        else:
            __th_1 = st
            __th_2 = xa_be_x64_load_const_reg(op, 11, box_int_p, data_map, __th_1)
            return xa_be_x64_store_gpr(dst_xloc, 11, __th_2)

# Move any AIR operand (vreg or constant) into any resolved destination (GPR, XMM, or memory).
def xa_be_x64_move_op_to_xloc(dst_xloc, op, loc_map, vmap, fr, box_int_p, data_map, st):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        sloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
        return xa_be_x64_mov_xloc(dst_xloc, sloc, fr, st)
    elif al_eq(head(dst_xloc), sym("xmm")):
        return xa_be_x64_load_op_xmm(op, tail(dst_xloc), loc_map, vmap, fr, data_map, st)
    else:
        return xa_be_x64_store_const_xloc(dst_xloc, op, box_int_p, data_map, st)

# Decode low-level MIR constraints once: low 3 bits are the fixed-use family,
# 8 prefers tying the result to input zero, and 16/32 fix result zero to rax/rdx.
# local
def xa_be_x64_mir_l_constraints(op, c2):
    __xar_case_k = c2
    if al_equal(__xar_case_k, 97):
        if (al_equal(op, "l.add") or
            al_equal(op, "l.and") or
            al_equal(op, "l.add.ovf") or
            al_equal(op, "l.add.c")):
            return 8
        else:
            return 0
    elif al_equal(__xar_case_k, 115):
        if al_equal(op, "l.sdiv"):
            return 17
        elif al_equal(op, "l.srem"):
            return 33
        elif al_equal(op, "l.sys"):
            return 21
        elif (al_equal(op, "l.shl") or al_equal(op, "l.shr") or al_equal(op, "l.sar")):
            return 10
        elif (al_equal(op, "l.sub") or al_equal(op, "l.sub.ovf") or al_equal(op, "l.sub.c")):
            return 8
        else:
            return 0
    elif al_equal(__xar_case_k, 117):
        if al_equal(op, "l.udiv"):
            return 17
        elif (al_equal(op, "l.urem") or al_equal(op, "l.umulh")):
            return 33
        else:
            return 0
    elif al_equal(__xar_case_k, 109):
        if al_equal(op, "l.mulh"):
            return 33
        elif al_equal(op, "l.memcpy"):
            return 4
        else:
            return 0
    elif al_equal(__xar_case_k, 99):
        if al_equal(op, "l.cas"):
            return 19
        elif al_equal(op, "l.cycles"):
            return 16
        else:
            return 0
    elif al_equal(__xar_case_k, 111):
        if al_equal(op, "l.or"):
            return 8
        else:
            return 0
    elif al_equal(__xar_case_k, 120):
        if al_equal(op, "l.xor"):
            return 8
        else:
            return 0
    elif al_equal(__xar_case_k, 102):
        if (al_equal(op, "l.fadd") or
            al_equal(op, "l.fsub") or
            al_equal(op, "l.fmul") or
            al_equal(op, "l.fdiv") or
            al_equal(op, "l.fmin") or
            al_equal(op, "l.fmax")):
            return 8
        else:
            return 0
    elif al_equal(__xar_case_k, 112):
        if al_equal(op, "l.ptr.add"):
            return 8
        else:
            return 0
    else:
        return 0

# Cache the ABI register lists and GPR count for a fixed call or return's operand walk, plus the layout `lay` (call
# or function layout, nil for today's convention) at element 6 and `ret-p` (read FP results, not arguments) at 7.
# local
def xa_be_x64_mir_call_use_cfg(target, ret_p, lay):
    regs = (xa_air_ra_tgt_rets(target) if al_truthy(ret_p) else xa_air_ra_tgt_args(target))
    return [0, regs, xa_air_ra_tgt_fp(target), True, 2, xa_list_len(regs), lay, ret_p]

# Fast path when an instruction has NO fixed-register operand constraints (90%+ of MIR instructions).
# When `has-fp-p` is nil, skips `vrep-m` lookup and 3 string comparisons per operand.
def xa_be_x64_mir_add_uses_nofixed_int(raw_args, vmap, acc):
    if (raw_args is None):
        return reverse(acc)
    else:
        a = head(raw_args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_be_x64_mir_add_uses_nofixed_int(tail(raw_args), vmap, acc)
        else:
            vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a))
            if (vid is None):
                return xa_be_x64_mir_add_uses_nofixed_int(tail(raw_args), vmap, acc)
            else:
                return xa_be_x64_mir_add_uses_nofixed_int(tail(raw_args), vmap, cons(xa_air_ra_mk_use(vid, sym("any")), acc))

# Fast path when an instruction has NO fixed-register operand constraints in a function with FP/SIMD vregs.
def xa_be_x64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, acc):
    if (raw_args is None):
        return reverse(acc)
    else:
        a = head(raw_args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_be_x64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, acc)
        else:
            vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a))
            if (vid is None):
                return xa_be_x64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, acc)
            else:
                rep0 = xa_air_ra_vrep_get(vrep_m, vid)
                con = (
                    sym("fp")
                    if ((not (rep0 is None)) and
                        (al_equal(rep0, "f64") or al_equal(rep0, "f32") or al_equal(rep0, "simd")))
                    else sym("any")
                )
                return xa_be_x64_mir_add_uses_nofixed(tail(raw_args), vmap, vrep_m, cons(xa_air_ra_mk_use(vid, con), acc))

# Detect whether any vreg in the function has FP or SIMD representation so integer-only functions skip vrep-m lookups.
def xa_be_x64_vregs_has_fp_p(vregs, i, n):
    if (i >= n):
        return None
    else:
        rep = xa_air_ra_vreg_rep(al_vec_ref(vregs, i))
        if (al_equal(rep, "f64") or al_equal(rep, "f32") or al_equal(rep, "simd")):
            return True
        else:
            return xa_be_x64_vregs_has_fp_p(vregs, al_wrap((i + 1)), n)

# Translate AIR operand uses into MIR RA use constraints (SysV call/ret regs, rax for div/mulh/cas,
# rcx for shifts, rdi/rsi/rdx for memcpy, Linux syscall regs), relaxing duplicate fixed uses of one vreg.
def xa_be_x64_mir_add_uses_raw(raw_args, raw_idx, vmap, vrep_m, ucfg, gidx, fidx, fixed_seen, acc):
    if (raw_args is None):
        return reverse(acc)
    else:
        a = head(raw_args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return xa_be_x64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx, fidx, fixed_seen, acc)
        else:
            vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(a))
            if (vid is None):
                return xa_be_x64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx, fidx, fixed_seen, acc)
            else:
                rep0 = (None if (vrep_m is None) else xa_air_ra_vrep_get(vrep_m, vid))
                fp_or_simd = (
                    al_bool((not (rep0 is None))) and
                    (al_equal(rep0, "f64") or (al_equal(rep0, "f32") or al_equal(rep0, "simd")))
                )
                ukind = nth(0, ucfg)
                targs = nth(1, ucfg)
                tfp = nth(2, ucfg)
                fixed_call_p = nth(3, ucfg)
                cas_old_idx = nth(4, ucfg)
                n_targs = nth(5, ucfg)
                con_raw = (((
                    [sym("fixed"), nth(fidx, tfp)]
                    if al_truthy((
                        xa_air_int_fp_ret_reg_p(nth(6, ucfg), fidx)
                        if al_truthy(nth(7, ucfg))
                        else xa_air_int_fp_arg_reg_p(nth(6, ucfg), fidx)
                    ))
                    else sym("fp")
                ) if al_truthy(fp_or_simd) else ([sym("fixed"), nth(gidx, targs)] if (gidx < n_targs) else sym("any"))) if al_truthy(fixed_call_p) else ([sym("fixed"), "rax"] if (al_num_eq(ukind, 1) and al_num_eq(raw_idx, 0)) else ([sym("fixed"), "rcx"] if (al_num_eq(ukind, 2) and al_num_eq(raw_idx, 1)) else ([sym("fixed"), "rax"] if (al_num_eq(ukind, 3) and al_num_eq(raw_idx, cas_old_idx)) else ([sym("fixed"), "rdi"] if (al_num_eq(ukind, 4) and al_num_eq(raw_idx, 0)) else ([sym("fixed"), "rsi"] if (al_num_eq(ukind, 4) and al_num_eq(raw_idx, 1)) else ([sym("fixed"), "rdx"] if (al_num_eq(ukind, 4) and al_num_eq(raw_idx, 2)) else ([sym("fixed"), nth(raw_idx, ["rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"])] if (al_num_eq(ukind, 5) and (raw_idx < 7)) else (sym("fp") if al_truthy(fp_or_simd) else sym("any"))))))))))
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
                return xa_be_x64_mir_add_uses_raw(tail(raw_args), al_wrap((raw_idx + 1)), vmap, vrep_m, ucfg, gidx1, fidx1, fseen1, cons(xa_air_ra_mk_use(vid, con), acc))

# Use index the destination of a SIMD op prefers to share (RA `tied` hint), or nil: `v.fma` accumulates into its
# addend (vfmadd231 dst = a*b + dst), 128-bit `v.add`/`v.mul`/`v.div`/`v.cmpeq` are 2-address SSE (dst op= src),
# and a `v.extract`/`v.widen`/`v.sqrt` reusing its dying source register needs no copy.
def xa_be_x64_mir_v_tie_idx(opstr, raw_args, dsts):
    if al_equal(opstr, "v.fma"):
        if (al_num_eq(xa_list_len(raw_args), 3) and
            al_eq(xa_air_v_op_tag(nth(0, raw_args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, raw_args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, raw_args)), sym("var"))):
            return 2
        else:
            return None
    elif (al_equal(opstr, "v.add") or
        al_equal(opstr, "v.sub") or
        al_equal(opstr, "v.mul") or
        al_equal(opstr, "v.min") or
        al_equal(opstr, "v.max") or
        al_equal(opstr, "v.cmpeq") or
        al_equal(opstr, "v.cmpgt") or
        al_equal(opstr, "v.or") or
        al_equal(opstr, "v.and") or
        al_equal(opstr, "v.xor") or
        al_equal(opstr, "v.div")):
        if (pairp(raw_args) and
            al_eq(xa_air_v_op_tag(head(raw_args)), sym("var")) and
            pairp(dsts) and
            (xa_air_type_bytes(xa_air_v_dst_type(head(dsts))) <= 16)):
            return 0
        else:
            return None
    elif (al_equal(opstr, "v.extract") or
        al_equal(opstr, "v.widen") or
        al_equal(opstr, "v.sqrt") or
        al_equal(opstr, "v.pack") or
        al_equal(opstr, "v.packh")):
        src = (
            tail(raw_args)
            if (pairp(raw_args) and al_eq(xa_air_v_op_tag(head(raw_args)), sym("imm-type")))
            else raw_args
        )
        if (pairp(src) and al_eq(xa_air_v_op_tag(head(src)), sym("var"))):
            return 0
        else:
            return None
    else:
        return None

# Fast-path def list builder for integer/val-only functions (no FP/SIMD vregs, skips vrep-m lookups).
def xa_be_x64_mir_build_defs_int(dvids, idx, fixed0, trets, n_trets, call_or_ret, tied0_ok, gidx, acc):
    if (dvids is None):
        return reverse(acc)
    else:
        vid = head(dvids)
        con = ([sym("fixed"), fixed0] if (al_num_eq(idx, 0) and (not (fixed0 is None))) else ([sym("tied"), (tied0_ok if numberp(tied0_ok) else 0)] if (al_num_eq(idx, 0) and al_truthy(tied0_ok)) else (([sym("fixed"), nth(gidx, trets)] if (gidx < n_trets) else sym("any")) if al_truthy(call_or_ret) else sym("any"))))
        gidx1 = (al_wrap((gidx + 1)) if al_truthy(call_or_ret) else gidx)
        return xa_be_x64_mir_build_defs_int(tail(dvids), al_wrap((idx + 1)), fixed0, trets, n_trets, call_or_ret, tied0_ok, gidx1, cons(xa_air_ra_mk_def(vid, con), acc))

# Attach x86-64 RA definition constraints across both GPR and FP/SIMD vregs.
def xa_be_x64_mir_build_defs_loop(dvids, idx, vrep_m, fixed0, trets, n_trets, tfp, call_or_ret, tied0_ok, gidx, fidx, acc, lay):
    if (vrep_m is None):
        return xa_be_x64_mir_build_defs_int(dvids, idx, fixed0, trets, n_trets, call_or_ret, tied0_ok, gidx, acc)
    elif (dvids is None):
        return reverse(acc)
    else:
        vid = head(dvids)
        rep0 = xa_air_ra_vrep_get(vrep_m, vid)
        fp_or_simd = (
            al_bool((not (rep0 is None))) and
            (al_equal(rep0, "f64") or (al_equal(rep0, "f32") or al_equal(rep0, "simd")))
        )
        con = ([sym("fixed"), fixed0] if (al_num_eq(idx, 0) and (not (fixed0 is None))) else ([sym("tied"), (tied0_ok if numberp(tied0_ok) else 0)] if (al_num_eq(idx, 0) and al_truthy(tied0_ok)) else ((([sym("fixed"), nth(fidx, tfp)] if al_truthy(xa_air_int_fp_ret_reg_p(lay, fidx)) else sym("fp")) if al_truthy(fp_or_simd) else ([sym("fixed"), nth(gidx, trets)] if (gidx < n_trets) else sym("any"))) if al_truthy(call_or_ret) else (sym("fp") if al_truthy(fp_or_simd) else sym("any")))))
        gidx1 = (al_wrap((gidx + 1)) if (al_truthy(call_or_ret) and (not al_truthy(fp_or_simd))) else gidx)
        fidx1 = (al_wrap((fidx + 1)) if (al_truthy(call_or_ret) and al_truthy(fp_or_simd)) else fidx)
        return xa_be_x64_mir_build_defs_loop(tail(dvids), al_wrap((idx + 1)), vrep_m, fixed0, trets, n_trets, tfp, call_or_ret, tied0_ok, gidx1, fidx1, cons(xa_air_ra_mk_def(vid, con), acc), lay)

# Attach result ABI constraints for calls (from the result half of the call's layout `lay`, nil for today's
# convention), or default constraints for other non-l instructions.
# local
def xa_be_x64_mir_build_call_defs(dvids, vrep_m, target, call_p, lay):
    trets = (xa_air_ra_tgt_rets(target) if al_truthy(call_p) else None)
    return xa_be_x64_mir_build_defs_loop(dvids, 0, vrep_m, None, trets, xa_list_len(trets), (xa_air_ra_tgt_fp(target) if al_truthy(call_p) else None), call_p, None, 0, 0, None, lay)

# Lower one AIR instruction to an RA MIR instruction with exact safepoint/call/arena/catch
# flags, hardware clobber sets, and fixed/tied operand constraints.
def xa_be_x64_mir_inst(ins, vmap, vrep_m, target, all_caller_clobs):
    op0 = xa_air_inst_op(ins)
    opstr = (op0 if stringp(op0) else str(op0))
    c0 = (al_at(opstr, 0) if (al_len(opstr) > 0) else 0)
    return xa_be_x64_mir_inst_op(ins, opstr, c0, vmap, vrep_m, target, all_caller_clobs, None)

# Returns the x86-64 register clobber list for an `l.*` op with decoded constraint mask `con` (shared by MIR lowering and LSR).
def xa_be_x64_mir_l_clobbers_con(opstr, c2: int, con: int, raw_args, all_caller_clobs):
    ukind = (con & 7)
    if (al_num_eq(c2, 97) and al_equal(opstr, "l.alloc")):
        return ["rax", "rcx"]
    elif ((al_num_eq(c2, 97) and al_equal(opstr, "l.alloc.fill")) or
        (al_num_eq(c2, 115) and al_equal(opstr, "l.store.wb")) or
        (al_num_eq(c2, 109) and al_equal(opstr, "l.memset"))):
        return all_caller_clobs
    elif (al_num_eq(c2, 105) and al_equal(opstr, "l.isa")):
        return ["rax", "rcx", "rdx", "flags"]
    elif (al_num_eq(c2, 99) and
        al_equal(opstr, "l.cpu.has") and
        (not al_truthy(xa_be_x64_cpu_has_flag_p(raw_args)))):
        return ["rax", "rcx", "rdx"]
    elif (al_num_eq(ukind, 1) or al_num_eq(con, 16)):
        return ["rax", "rdx"]
    elif (al_num_eq(ukind, 2) and
        pairp(tail(raw_args)) and
        (not al_eq(xa_air_v_op_tag(head(tail(raw_args))), sym("imm-i")))):
        return ["rcx"]
    elif al_num_eq(ukind, 3):
        return ["rax"]
    elif al_num_eq(ukind, 4):
        return ["rdi", "rsi", "rdx", "rcx"]
    elif al_num_eq(ukind, 5):
        return ["rax", "rcx", "r11", "rdi", "rsi", "rdx", "r10", "r8", "r9"]
    else:
        return None

# Returns the x86-64 register clobber list for an `l.*` AIR-L instruction (delegates to `xa-be-x64-mir-l-clobbers-con`).
def xa_be_x64_mir_l_clobbers(opstr, c2: int, raw_args, all_caller_clobs):
    return xa_be_x64_mir_l_clobbers_con(opstr, c2, xa_be_x64_mir_l_constraints(opstr, c2), raw_args, all_caller_clobs)

# Lower an instruction using the opcode already decoded by the MIR block walk.
# local
def xa_be_x64_mir_inst_op(ins, opstr, c0, vmap, vrep_m, target, all_caller_clobs, nogc_fns):
    raw_args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    def_vids = (None if (dsts is None) else ((
        lambda dv:
            (None if (dv is None) else [dv])
    )(xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(head(dsts)))) if (tail(dsts) is None) else xa_air_ra_bridge_dst_vids(dsts, vmap, None)))
    if al_num_eq(c0, 108):
        c2 = (al_at(opstr, 2) if (al_len(opstr) > 2) else 0)
        alloc_p = (al_bool(al_num_eq(c2, 97)) and (al_equal(opstr, "l.alloc") or al_equal(opstr, "l.alloc.fill")))
        cold_alloc_p = (al_equal(opstr, "l.alloc") if al_truthy(alloc_p) else None)
        flags = (257 if al_truthy(cold_alloc_p) else (1 if al_truthy(alloc_p) else 0))
        con = xa_be_x64_mir_l_constraints(opstr, c2)
        ukind = (con & 7)
        clobbers = xa_be_x64_mir_l_clobbers_con(opstr, c2, con, raw_args, all_caller_clobs)
        uses = (
            (
                xa_be_x64_mir_add_uses_nofixed_int(raw_args, vmap, None)
                if (vrep_m is None)
                else xa_be_x64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
            )
            if al_num_eq(ukind, 0)
            else (
                lambda cas_old_idx:
                    xa_be_x64_mir_add_uses_raw(raw_args, 0, vmap, vrep_m, [ukind, None, None, None, cas_old_idx, 0], 0, 0, None, None)
            )((
                    3
                    if (al_num_eq(ukind, 3) and
                        pairp(raw_args) and
                        al_eq(xa_air_v_op_tag(head(raw_args)), sym("imm-type")))
                    else 2
                ))
        )
        tied0_ok = (
            (xa_air_ra_bridge_raw_arg0_var_p(raw_args) if pairp(uses) else None)
            if al_num_eq((con & 8), 8)
            else None
        )
        fixed0 = (lambda __xar_k: ("rax" if al_equal(__xar_k, 16) else ("rdx" if al_equal(__xar_k, 32) else None)))((con & 48))
        defs = (None if (def_vids is None) else (None if (al_num_eq(c2, 99) and al_equal(opstr, "l.clo.self")) else ([
            xa_air_ra_mk_def(
                head(def_vids),
                ([sym("fixed"), fixed0] if (not (fixed0 is None)) else ([sym("tied"), 0] if al_truthy(tied0_ok) else sym("any")))
            )
        ] if ((vrep_m is None) and (tail(def_vids) is None)) else xa_be_x64_mir_build_defs_loop(def_vids, 0, vrep_m, fixed0, None, 0, None, None, tied0_ok, 0, 0, None, None))))
        return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, flags)
    elif al_num_eq(c0, 118):
        uses = xa_be_x64_mir_add_uses_nofixed(raw_args, vmap, vrep_m, None)
        tie = (
            xa_be_x64_mir_v_tie_idx(opstr, raw_args, xa_air_inst_dsts(ins))
            if (pairp(uses) and pairp(def_vids))
            else None
        )
        defs = (
            None
            if (def_vids is None)
            else xa_be_x64_mir_build_defs_loop(def_vids, 0, vrep_m, None, None, 0, None, None, tie, 0, 0, None, None)
        )
        return xa_air_ra_mk_minst(opstr, uses, defs, None, 0)
    else:
        attrs = xa_air_inst_attrs(ins)
        rt_call_p = (al_bool(al_num_eq(c0, 99)) and al_equal(opstr, "call.rt"))
        ext_call_p = (al_bool(al_num_eq(c0, 99)) and al_equal(opstr, "call.ext"))
        ext_raw_p = (al_bool(al_num_eq(c0, 99)) and al_equal(opstr, "call.ext.raw"))
        rt_callee = (xa_air_v_callee_name(raw_args) if (al_truthy(rt_call_p) and pairp(raw_args)) else None)
        seed_p = (
            (
                al_equal(rt_callee, "rt_w1d_hash_seed") and
                (al_bool(al_num_eq(xa_list_len(raw_args), 1)) and al_bool(al_num_eq(xa_list_len(def_vids), 1)))
            )
            if al_truthy(rt_call_p)
            else None
        )
        in_nurs_p = (
            (
                (al_equal(rt_callee, "rt_w1d_in_nursery") or al_equal(rt_callee, "rt_w1d_vec_writable")) and
                (al_bool(al_num_eq(xa_list_len(raw_args), 2)) and al_bool(al_num_eq(xa_list_len(def_vids), 1)))
            )
            if al_truthy(rt_call_p)
            else None
        )
        call_p = (None if (al_truthy(in_nurs_p) or al_truthy(seed_p)) else ((
            al_equal(opstr, "call") or
            (
                al_equal(opstr, "call.u") or
                (
                    al_equal(opstr, "call.clo") or
                    (al_equal(opstr, "call.rt") or (al_equal(opstr, "call.ext") or al_equal(opstr, "call.ext.raw")))
                )
            )
        ) if al_num_eq(c0, 99) else al_equal(opstr, "h.mv.call")))
        clo_call_p = (al_equal(opstr, "call.clo") or al_equal(opstr, "h.mv.call"))
        rt_gc_p = (True if (rt_callee is None) else al_bool((not al_truthy(xa_be_x64_rt_nogc_p(rt_callee)))))
        nogc_call_p = (
            ext_raw_p
            if al_truthy(ext_raw_p)
            else al_or(
                (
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
                ),
                lambda: (
                    (
                        (
                            (
                                (
                                    lambda callee:
                                        (al_bool((callee in nogc_fns)) if al_truthy(callee) else None)
                                )(xa_air_v_callee_name(raw_args))
                                if (not al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))
                                else None
                            )
                            if al_truthy(xa_air_v_call_op_p(opstr))
                            else None
                        )
                        if al_truthy(call_p)
                        else None
                    )
                    if al_truthy(nogc_fns)
                    else None
                )
            )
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
        clobbers = (append(all_caller_clobs, xa_air_ra_tgt_root(target)) if al_truthy(ext_call_p) else (all_caller_clobs if (al_truthy(call_p) or
            al_truthy(arena_exit_p) or
            al_truthy(safepoint_p) or
            al_truthy(arena_enter_p)) else (["r10", "flags"] if al_truthy(in_nurs_p) else None)))
        var_rt_p = (
            (xa_be_x64_rt_variadic_p(rt_callee) if (not (rt_callee is None)) else None)
            if al_truthy(rt_call_p)
            else None
        )
        lay = (xa_air_int_call_layout(ins, target) if al_truthy(call_p) else None)
        fixed_call_p = (
            (al_bool((not al_truthy(clo_call_p))) and al_bool((not al_truthy(var_rt_p))))
            if al_truthy(call_p)
            else None
        )
        use_args = (
            (tail(tail(raw_args)) if (pairp(raw_args) and pairp(tail(raw_args))) else None)
            if (al_truthy(ext_call_p) or al_truthy(ext_raw_p))
            else raw_args
        )
        uses = ((
            lambda ucfg:
                xa_be_x64_mir_add_uses_raw(use_args, 0, vmap, vrep_m, ucfg, 0, 0, None, None)
        )(xa_be_x64_mir_call_use_cfg(target, None, lay)) if al_truthy(fixed_call_p) else (xa_be_x64_mir_add_uses_nofixed_int(use_args, vmap, None) if (vrep_m is None) else xa_be_x64_mir_add_uses_nofixed(use_args, vmap, vrep_m, None)))
        defs = (
            None
            if (def_vids is None)
            else xa_be_x64_mir_build_call_defs(def_vids, vrep_m, target, call_p, lay)
        )
        return xa_air_ra_mk_minst(opstr, uses, defs, clobbers, flags)

# Convert a block's AIR instructions into a list of RA MIR instructions.
def xa_be_x64_mir_insts_loop(insts, i, n, vmap, vrep_m, target, all_caller_clobs, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_be_x64_mir_insts_loop(insts, al_wrap((i + 1)), n, vmap, vrep_m, target, all_caller_clobs, cons(xa_be_x64_mir_inst(xa_air_v_inst_at(insts, i), vmap, vrep_m, target, all_caller_clobs), acc))

# Match adjacent fusible `(l.mul a b)` + `(l.umulh|l.mulh a b)` (same condition as `xa-be-x64-try-mul-mulh`) and
# emit a 1-to-1 two-instruction MIR pair: `i` uses `(a, b)` and clobbers `rax`/`rdx` while `i+1` defines both
# `lo` (any -> `%rax`) and `hi` (`fixed "rdx"`) with zero clobbers, so `lo` never steals a non-clobbered GPR.
# local
def xa_be_x64_mir_try_mul_mulh(ins0, op0, ins1, vmap):
    op1_raw = xa_air_inst_op(ins1)
    op1 = (op1_raw if stringp(op1_raw) else str(op1_raw))
    fwd_p = (al_equal(op0, "l.mul") and (al_equal(op1, "l.umulh") or al_equal(op1, "l.mulh")))
    rev_p = (
        al_bool((not al_truthy(fwd_p))) and
        (al_equal(op1, "l.mul") and (al_equal(op0, "l.umulh") or al_equal(op0, "l.mulh")))
    )
    if (not (al_truthy(fwd_p) or al_truthy(rev_p))):
        return None
    else:
        d0s = xa_air_inst_dsts(ins0)
        d1s = xa_air_inst_dsts(ins1)
        if (not (pairp(d0s) and
            (tail(d0s) is None) and
            pairp(d1s) and
            (tail(d1s) is None) and
            al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(d0s))))) and
            al_truthy(xa_be_x64_w64_p(str(xa_air_v_dst_type(head(d1s))))))):
            return None
        else:
            a0s = xa_air_inst_args(ins0)
            a1s = xa_air_inst_args(ins1)
            x0 = nth(0, a0s)
            y0 = nth(1, a0s)
            x1 = nth(0, a1s)
            y1 = nth(1, a1s)
            if (not ((al_equal(x0, x1) and al_equal(y0, y1)) or (al_equal(x0, y1) and al_equal(y0, x1)))):
                return None
            else:
                lo_d = (head(d0s) if al_truthy(fwd_p) else head(d1s))
                hi_d = (head(d1s) if al_truthy(fwd_p) else head(d0s))
                lo_v = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(lo_d))
                hi_v = xa_air_ra_vmap_get(vmap, xa_air_v_dst_name(hi_d))
                if ((lo_v is None) or (hi_v is None) or al_num_eq(lo_v, hi_v)):
                    return None
                else:
                    u0 = (
                        (
                            lambda v:
                                (None if (v is None) else [xa_air_ra_mk_use(v, [sym("fixed"), "rax"])])
                        )(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(x0)))
                        if al_eq(xa_air_v_op_tag(x0), sym("var"))
                        else None
                    )
                    u1 = (
                        (
                            lambda v:
                                (u0 if (v is None) else xa_append_fast(u0, [xa_air_ra_mk_use(v, sym("any"))]))
                        )(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(y0)))
                        if al_eq(xa_air_v_op_tag(y0), sym("var"))
                        else u0
                    )
                    mi0 = xa_air_ra_mk_minst(op0, u1, None, ["rax", "rdx"], 0)
                    mi1 = xa_air_ra_mk_minst(
                        op1,
                        None,
                        [xa_air_ra_mk_def(lo_v, sym("any")), xa_air_ra_mk_def(hi_v, [sym("fixed"), "rdx"])],
                        None,
                        0
                    )
                    return cons(mi0, mi1)

# Collect closure-self vregs and per-block facts in the MIR walk, without rescanning AIR.
# Bits 512 and 1024 flag h.case and cold blocks; bit 2048 suppresses cold-call inference at entry; bit 4096 keeps a
# cold block's calls ordinary calls (xa-be-x64-cold-csp-ok-p); bit 8192 (a no-heap-regs target) makes only its nogc
# calls cold safepoints: their saves use raw slots, so the frame stays uncounted for the `r12`/`r13` unlock.
# local
def xa_be_x64_mir_insts_rev(insts, i, n, vmap, vrep_m, target, all_caller_clobs, nogc_fns, acc, fmask, clo_rev):
    if (i >= n):
        return [acc, fmask, clo_rev]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        mm = (
            xa_be_x64_mir_try_mul_mulh(ins, op, xa_air_v_inst_at(insts, al_wrap((i + 1))), vmap)
            if (al_num_eq(c0, 108) and
                (al_wrap((i + 1)) < n) and
                (al_equal(op, "l.mul") or al_equal(op, "l.umulh") or al_equal(op, "l.mulh")))
            else None
        )
        if (not (mm is None)):
            return xa_be_x64_mir_insts_rev(insts, al_wrap((i + 2)), n, vmap, vrep_m, target, all_caller_clobs, nogc_fns, cons(tail(mm), cons(head(mm), acc)), fmask, clo_rev)
        else:
            mi0 = xa_be_x64_mir_inst_op(ins, op, c0, vmap, vrep_m, target, all_caller_clobs, nogc_fns)
            mi = (xa_be_x64_mir_cold_call(op, mi0, None) if al_num_eq((fmask & 13312), 1024) else (xa_be_x64_mir_cold_call(op, mi0, True) if al_num_eq((fmask & 13312), 9216) else mi0))
            extra = (512 if (al_num_eq(c0, 104) and al_equal(op, "h.case")) else (1024 if (al_num_eq(c0, 99) and
                al_num_eq((fmask & 3072), 0) and
                (al_equal(op, "call.rt") or al_equal(op, "call") or al_equal(op, "call.u")) and
                al_truthy(xa_be_x64_noreturn_rt_p(xa_air_v_callee_name(xa_air_inst_args(ins))))) else 0))
            clo1 = (
                xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(ins), vmap, None), clo_rev)
                if (al_num_eq(c0, 108) and al_equal(op, "l.clo.self"))
                else clo_rev
            )
            return xa_be_x64_mir_insts_rev(insts, al_wrap((i + 1)), n, vmap, vrep_m, target, all_caller_clobs, nogc_fns, cons(mi, acc), (fmask | (xa_air_ra_minst_flags(mi) | extra)), clo1)

# True when no block opens a catch region or an arena (`handler` block, `h.catch.enter`, `h.arena.enter`), so a
# cold block's call may become a cold safepoint: an unwind into this frame would skip the reload after the call, and
# the arena scrub plan does not cover the save slots.
def xa_be_x64_cold_csp_ok_p(blocks, i, n):
    if (i >= n):
        return True
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blocks, i)), "handler")):
        return None
    elif al_truthy(xa_be_x64_insts_open_region_p(xa_air_blk_insts(xa_air_v_blk_at(blocks, i)), 0, xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blocks, i))))):
        return None
    else:
        return xa_be_x64_cold_csp_ok_p(blocks, al_wrap((i + 1)), n)

# True when insts[i..n) holds an `h.catch.enter` or `h.arena.enter`.
def xa_be_x64_insts_open_region_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda op:
            (al_equal(op, "h.catch.enter") or al_equal(op, "h.arena.enter"))
    )(str(xa_air_inst_op(xa_air_v_inst_at(insts, i))))):
        return True
    else:
        return xa_be_x64_insts_open_region_p(insts, al_wrap((i + 1)), n)

# A call inside a cold block (a slow path) becomes a cold safepoint (MIR flag 256) without caller-saved clobbers: values
# live across it keep their registers through the hot path, and the backend saves and reloads the caller-saved ones
# around the call itself (RA save plan), instead of the allocator spilling them for their whole lifetime.
def xa_be_x64_mir_cold_call(op, mi, nogc_only_p):
    fl = xa_air_ra_minst_flags(mi)
    if ((not al_num_eq((fl & 2), 0)) and
        al_num_eq((fl & 256), 0) and
        ((not al_truthy(nogc_only_p)) or al_num_eq((fl & 1), 0)) and
        (al_equal(op, "call.rt") or
            al_equal(op, "call") or
            al_equal(op, "call.u") or
            al_equal(op, "call.clo"))):
        return xa_air_ra_mk_minst(mi[0], mi[1], mi[2], None, (fl | 256))
    else:
        return mi

# True for verified noreturn runtime error routines (`rt_err_*` except returning `rt_err_i64_msg`, plus fatal/OOB traps);
# used by both cold-block layout and post-RA deadness/peephole passes, so returning helpers must never match.
def xa_be_x64_noreturn_rt_p(nm):
    return (
        (
            al_or(
                (string_eq_at(nm, 0, "rt_err_") if (al_len(nm) > 7) else None),
                lambda: (
                    al_equal(nm, "rt_prim_oob") or
                    (
                        al_equal(nm, "rt_prim_oob_val") or
                        (
                            al_equal(nm, "rt_div_zero") or
                            (
                                al_equal(nm, "rt_fatal_str") or
                                (
                                    al_equal(nm, "rt_gc_oom") or
                                    (
                                        al_equal(nm, "rt_sb_stack_err") or
                                        (al_equal(nm, "rt_b_error") or al_equal(nm, "rt_sandbox_fuel_err"))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if (not al_equal(nm, "rt_err_i64_msg"))
            else None
        )
        if stringp(nm)
        else None
    )

# Lower blocks and wire abnormal catch edges, then append all closure-self vregs to the entry parameters.
# Frame-retaining tailcalls stay safepoints, even when no outgoing argument slots are required.
# local
def xa_be_x64_mir_blocks_loop(blocks, i, n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, all_caller_clobs, nogc_fns, clo_rev, blk_acc, sp_p, catch_p, csp_off, fn_lay):
    if (i >= n):
        clo_vids = reverse(clo_rev)
        blks = xa_air_list_to_vec(reverse(blk_acc))
        bs = (
            blks
            if (clo_vids is None)
            else (
                lambda entry:
                    vec_set(blks, 0, vec_set(entry, 3, xa_append_fast(xa_air_ra_mblk_params(entry), clo_vids)))
            )(blks[0])
        )
        return [bs, sp_p, catch_p, clo_vids]
    else:
        blk = xa_air_v_blk_at(blocks, i)
        bname = xa_air_blk_name(blk)
        battrs = xa_air_blk_attrs(blk)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        cold_seed = (csp_off | (1024 if (pairp(battrs) and
            (al_truthy(xa_air_v_has_attr_p(battrs, "cold")) or
                al_truthy(xa_air_v_has_attr_p(battrs, "pwf-cold")))) else (2048 if al_num_eq(i, 0) else 0)))
        handler_p = (xa_air_v_has_attr_p(battrs, "handler") if pairp(battrs) else None)
        params = al_vec_ref(bpvids, i)
        mi_res = xa_be_x64_mir_insts_rev(insts, 0, ni, vmap, vrep_m, target, all_caller_clobs, nogc_fns, None, cold_seed, clo_rev)
        minsts_rev = mi_res[0]
        body_fmask = mi_res[1]
        cold_p = al_bool((not al_num_eq((body_fmask & 1024), 0)))
        tm = xa_air_blk_term(blk)
        tm_op0 = xa_air_term_op(tm)
        tm_op = (tm_op0 if stringp(tm_op0) else str(tm_op0))
        tm_args = xa_air_term_args(tm)
        tcall_p = xa_air_v_tailcall_op_p(tm_op)
        clo_tcall_p = al_equal(tm_op, "tailcall.clo")
        ret_p = al_equal(tm_op, "ret")
        cret_p = al_equal(tm_op, "h.catch-ret")
        user_trap_p = (
            al_equal(tm_op, "trap") and
            (pairp(tm_args) and al_equal(str(xa_air_v_op_arg1(head(tm_args))), "user"))
        )
        var_trt_p = (
            (xa_be_x64_rt_variadic_p(xa_air_v_callee_name(tm_args)) if pairp(tm_args) else None)
            if al_equal(tm_op, "tailcall.rt")
            else None
        )
        tm_fixed_call_p = (
            (al_bool((not al_truthy(clo_tcall_p))) and al_bool((not al_truthy(var_trt_p))))
            if al_truthy((ret_p if al_truthy(ret_p) else tcall_p))
            else None
        )
        tm_uses = ((
            lambda tm_ucfg:
                xa_be_x64_mir_add_uses_raw(tm_args, 0, vmap, vrep_m, tm_ucfg, 0, 0, None, None)
        )(xa_be_x64_mir_call_use_cfg(target, ret_p, xa_air_int_term_layout(tm, tm_op, fn_lay, target))) if al_truthy(tm_fixed_call_p) else (xa_be_x64_mir_add_uses_nofixed_int(tm_args, vmap, None) if (vrep_m is None) else xa_be_x64_mir_add_uses_nofixed(tm_args, vmap, vrep_m, None)))
        retaining_call_p = (clo_tcall_p if al_truthy(clo_tcall_p) else var_trt_p)
        tm_flags = ((2 if al_truthy(retaining_call_p) else 0) | (1 if (al_truthy(retaining_call_p) or al_truthy(cret_p) or al_truthy(user_trap_p)) else 0))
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
        norm_succs = xa_air_ra_iset_from_list(xa_append_fast(head(hcase_refs), head(trefs)))
        succs = (norm_succs if (abn_succs is None) else xa_air_ra_iset_union(abn_succs, norm_succs))
        ecs = xa_append_fast(tail(hcase_refs), tail(trefs))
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
        return xa_be_x64_mir_blocks_loop(blocks, al_wrap((i + 1)), n, bmap, bpvids, vmap, vrep_m, abn_edges_m, target, all_caller_clobs, nogc_fns, mi_res[2], cons(mblk, blk_acc), (sp_p if al_truthy(sp_p) else blk_sp), (catch_p if al_truthy(catch_p) else blk_catch), csp_off, fn_lay)

# Build the x86-64 MIR function, vreg/block maps, representation map, and closure-self
# vreg list needed to drive register allocation.
def xa_be_x64_build_mir_nogc(air_fn, target, nogc_fns):
    blocks = xa_air_fn_blocks(air_fn)
    nblks = xa_air_v_nblks(blocks)
    valtbl = xa_air_fn_valtbl(air_fn)
    vars = xa_air_v_ordered_vars(air_fn)
    vr = xa_air_ra_bridge_vregs_v(vars, valtbl)
    vmap = nth(0, vr)
    vrep_m = nth(1, vr)
    vregs = nth(2, vr)
    bi0 = xa_air_fn_blkidx(air_fn)
    bmap = (
        bi0
        if (mapp(bi0) and al_num_eq(al_len(bi0), nblks))
        else xa_air_ra_bridge_blk_map_loop(blocks, 0, nblks, {})
    )
    bpvids = xa_air_ra_bridge_blk_param_vids_loop(blocks, 0, nblks, vmap, None)
    all_caller_clobs = xa_air_ra_tgt_all_caller(target)
    abn_edges_m = (
        {}
        if (al_num_eq(nblks, 0) or (not al_truthy(xa_air_ra_blocks_have_handler_p(blocks, 0, nblks))))
        else xa_air_ra_bridge_catch_wl(
            xa_air_ra_q_push(0, cons(None, None)),
            map_put({}, 0, True),
            blocks,
            bmap,
            map_put({}, 0, None),
            {}
        )
    )
    mir_vrep_m = (vrep_m if al_truthy(xa_be_x64_vregs_has_fp_p(vregs, 0, al_len(vregs))) else None)
    csp_off = (4096 if (not al_truthy(xa_be_x64_cold_csp_ok_p(blocks, 0, nblks))) else (0 if al_truthy(xa_air_ra_tgt_is_pinned_p(target, "r12")) else 8192))
    bres = xa_be_x64_mir_blocks_loop(blocks, 0, nblks, bmap, bpvids, vmap, mir_vrep_m, abn_edges_m, target, all_caller_clobs, nogc_fns, None, None, None, None, csp_off, xa_air_int_fn_layout(air_fn, target))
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

# Build MIR for a single function without assuming anything about direct callees.
def xa_be_x64_build_mir(air_fn, target):
    return xa_be_x64_build_mir_nogc(air_fn, target, None)

# Map the only two reserved feature words to their cached-flag selectors.
# local
def xa_be_x64_fpx_feature(label):
    if al_equal(label, "rt_has_avx2_fma"):
        return "avx2-fma"
    elif al_equal(label, "rt_has_f16c"):
        return "f16c"
    elif al_equal(label, "rt_has_sse41"):
        return "sse41"
    elif al_equal(label, "rt_has_avx512vl_dq"):
        return "avx512vl-dq"
    else:
        return None

# Recover the SSA name of an operand, without mistaking a symbolic immediate for a use.
def xa_be_x64_fpx_var(op):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_air_v_op_arg1(op)
    else:
        return None

# Index the two permitted intermediates in separate passes, allowing shared casts and loads after CSE.
# local
def xa_be_x64_fpx_chain(ins, phase, addrs, acc):
    op = xa_air_inst_op(ins)
    args = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    d = head(ds)
    one = (
        pairp(ds) and
        (al_bool((tail(ds) is None)) and (pairp(args) and al_bool((tail(args) is None))))
    )
    feature = ((
        xa_be_x64_fpx_feature(xa_air_v_op_arg1(head(args)))
        if (al_truthy(one) and
            al_equal(op, "l.sym.addr") and
            al_equal(xa_air_v_dst_type(d), "i64") and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        else None
    ) if al_num_eq(phase, 0) else (xa_sb_get_val(xa_be_x64_fpx_var(head(args)), addrs) if (al_truthy(one) and al_equal(op, "l.i64.to.ptr") and al_equal(xa_air_v_dst_type(d), "ptr")) else None))
    if al_truthy(feature):
        return xa_sb_put(xa_air_v_dst_name(d), feature, acc)
    else:
        return acc

# Walk all definitions, including cold and unreachable blocks, so an invalid address use cannot survive selection.
# local
def xa_be_x64_fpx_chain_walk(bs, b, i, phase, addrs, acc):
    if (b >= xa_air_v_nblks(bs)):
        return acc
    else:
        is_ = xa_air_blk_insts(xa_air_v_blk_at(bs, b))
        if (i >= xa_air_v_ninsts(is_)):
            return xa_be_x64_fpx_chain_walk(bs, al_wrap((b + 1)), 0, phase, addrs, acc)
        else:
            return xa_be_x64_fpx_chain_walk(bs, b, al_wrap((i + 1)), phase, addrs, xa_be_x64_fpx_chain(xa_air_v_inst_at(is_, i), phase, addrs, acc))

# Reject any address/cast use outside the matching chain, including nested block arguments.
# local
def xa_be_x64_fpx_check_uses(vars, except_, addrs, casts):
    if (vars is None):
        return True
    elif ((not al_equal(head(vars), except_)) and
        (al_truthy(xa_sb_get_val(head(vars), addrs)) or al_truthy(xa_sb_get_val(head(vars), casts)))):
        raise RuntimeError("x64 FP feature flag address escapes its offset-zero i64 load")
    else:
        return xa_be_x64_fpx_check_uses(tail(vars), except_, addrs, casts)

# Reserved words may not be materialized by alternate symbolic address operands either.
# local
def xa_be_x64_fpx_check_symbols(args):
    if (args is None):
        return True
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        if ((al_eq(tag, sym("imm-data")) or al_eq(tag, sym("imm-sym"))) and
            al_truthy(xa_be_x64_fpx_feature(xa_air_v_op_arg1(a)))):
            raise RuntimeError("x64 FP feature word must be read through l.sym.addr / l.i64.to.ptr / l.load")
        elif al_eq(tag, sym("blk-ref")):
            return xa_be_x64_fpx_check_symbols(xa_append_fast(xa_air_v_op_arg2(a), tail(args)))
        elif al_eq(tag, sym("sw-arm")):
            return xa_be_x64_fpx_check_symbols(cons(xa_air_v_op_arg2(a), tail(args)))
        else:
            return xa_be_x64_fpx_check_symbols(tail(args))

# Fold every checked read to the existing cached RIP-load selector and discard its address definitions.
# local
def xa_be_x64_fpx_fold_inst(ins, addrs, casts):
    op = xa_air_inst_op(ins)
    a = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    dn = (xa_air_v_dst_name(head(ds)) if pairp(ds) else None)
    addr = (xa_sb_get_val(dn, addrs) if al_truthy(dn) else None)
    cast = (xa_sb_get_val(dn, casts) if al_truthy(dn) else None)
    base = xa_be_x64_fpx_var(nth(1, a))
    load = (
        (
            (
                (
                    (
                        (
                            (xa_sb_get_val(base, casts) if al_equal(xa_air_v_dst_type(head(ds)), "i64") else None)
                            if (tail(ds) is None)
                            else None
                        )
                        if al_equal(nth(2, a), [sym("imm-i"), 0])
                        else None
                    )
                    if al_num_eq(xa_list_len(a), 3)
                    else None
                )
                if al_equal(nth(0, a), [sym("imm-type"), "i64"])
                else None
            )
            if al_truthy(base)
            else None
        )
        if al_equal(op, "l.load")
        else None
    )
    _sym = (True if al_truthy(addr) else xa_be_x64_fpx_check_symbols(a))
    _use = (
        xa_be_x64_fpx_check_uses(xa_air_v_inst_vars(ins), (xa_be_x64_fpx_var(head(a)) if al_truthy(cast) else (base if al_truthy(load) else None)), addrs, casts)
        if al_truthy(addrs)
        else True
    )
    if (al_truthy(addr) or al_truthy(cast)):
        return None
    elif al_truthy(load):
        return xa_air_mk_inst(ds, "l.cpu.has", [[sym("imm-sym"), load]], None, xa_air_inst_src(ins), None)
    else:
        return ins

# Rewrite one instruction vector without retaining dead flag address vregs.
# local
def xa_be_x64_fpx_fold_insts(is_, i, addrs, casts, rev, changed):
    if (i >= xa_air_v_ninsts(is_)):
        if al_truthy(changed):
            return xa_air_list_to_vec(reverse(rev))
        else:
            return is_
    else:
        old = xa_air_v_inst_at(is_, i)
        new = xa_be_x64_fpx_fold_inst(old, addrs, casts)
        return xa_be_x64_fpx_fold_insts(is_, al_wrap((i + 1)), addrs, casts, (cons(new, rev) if (al_truthy(addrs) and al_truthy(new)) else rev), (changed if al_truthy(changed) else al_bool((not al_eq(old, new)))))

# Preserve block identity when nothing folded, but validate every terminator's value and symbolic operands.
# local
def xa_be_x64_fpx_fold_blocks(bs, b, addrs, casts, rev, changed):
    if (b >= xa_air_v_nblks(bs)):
        if al_truthy(changed):
            return xa_air_list_to_vec(reverse(rev))
        else:
            return None
    else:
        blk = xa_air_v_blk_at(bs, b)
        tm = xa_air_blk_term(blk)
        is_ = xa_air_blk_insts(blk)
        _sym = xa_be_x64_fpx_check_symbols(xa_air_term_args(tm))
        _use = (
            xa_be_x64_fpx_check_uses(xa_air_v_term_vars(tm), None, addrs, casts)
            if al_truthy(addrs)
            else True
        )
        out = xa_be_x64_fpx_fold_insts(is_, 0, addrs, casts, None, None)
        same = al_eq(is_, out)
        return xa_be_x64_fpx_fold_blocks(bs, al_wrap((b + 1)), addrs, casts, (
            cons(
                (
                    blk
                    if al_truthy(same)
                    else xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), out, tm, xa_air_blk_attrs(blk))
                ),
                rev
            )
            if al_truthy(addrs)
            else None
        ), (changed if al_truthy(changed) else al_bool((not al_truthy(same)))))

# Share the same canonical interpretation of cached feature reads between analysis and code generation.
def xa_be_x64_fpx_fold(fn):
    bs = xa_air_fn_blocks(fn)
    a = xa_be_x64_fpx_chain_walk(bs, 0, 0, 0, None, None)
    c = (xa_be_x64_fpx_chain_walk(bs, 0, 0, 1, a, None) if al_truthy(a) else None)
    out = xa_be_x64_fpx_fold_blocks(bs, 0, a, c, None, None)
    if al_truthy(out):
        return xa_air_opt_rebuild_fn(fn, out)
    else:
        return fn

# Zero-alloc scan: true iff any non-entry block in `blks[i..n)` has the `"loop-header"` attribute.
def xa_be_x64_blks_has_lh_p(blks, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((
        lambda attrs:
            (xa_air_v_has_attr_p(attrs, "loop-header") if pairp(attrs) else None)
    )(xa_air_blk_attrs(xa_air_v_blk_at(blks, i)))):
        return True
    else:
        return xa_be_x64_blks_has_lh_p(blks, al_wrap((i + 1)), n)

# Classify FP v.fma by result width; check opcode first so non-v.fma instructions skip destination unpacking.
def xa_be_x64_fpx_width(ins):
    if (not al_equal(xa_air_inst_op(ins), "v.fma")):
        return 0
    else:
        ty = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))
        if (al_truthy(xa_air_v_vec_type_p(ty)) and al_truthy(xa_air_v_float_type_p(nth(1, ty)))):
            return al_wrap(((4 if al_equal(str(nth(1, ty)), "f32") else 8) * nth(2, ty)))
        else:
            return 0

# Identify native operations that require a backend-generated dispatch diamond.
def xa_be_x64_fpx_marker(op, width):
    if (al_equal(op, "l.fma") or al_equal(op, "l.fmsub") or al_num_eq(width, 16)):
        return "fma3"
    elif (al_equal(op, "l.f16.widen") or
        al_equal(op, "l.f16.narrow") or
        al_equal(op, "v.f16.widen") or
        al_equal(op, "v.f16.narrow")):
        return "f16c"
    elif (al_equal(op, "l.ffloor") or al_equal(op, "l.fceil") or al_equal(op, "l.ftrunc")):
        return "sse41"
    else:
        return None

# Allocate a name guaranteed not to collide with original SSA or block names.
def xa_be_x64_fpx_fresh(prefix, n, fn):
    s = (prefix + str(n))
    if (al_truthy(xa_sb_get_val(s, xa_air_fn_valtbl(fn))) or
        al_truthy(xa_sb_get_val(s, xa_air_fn_blkidx(fn)))):
        return xa_be_x64_fpx_fresh(prefix, al_wrap((n + 1)), fn)
    else:
        return cons(s, al_wrap((n + 1)))

# Emit a cold vector scratch sequence; wrappers overwrite the first 16 bytes, with the half selector kept immediate.
# The result reloads through the buffer address the wrapper returns (`ret`), so no frame address lives across the call.
def xa_be_x64_fpx_scratch(ins, ds, ptr, raw, ret, nm):
    op = xa_air_inst_op(ins)
    args = xa_air_inst_args(ins)
    w = al_equal(op, "v.f16.widen")
    f = al_equal(op, "v.fma")
    size = (16 if al_truthy(w) else (48 if al_truthy(f) else 32))
    ty = xa_air_v_dst_type(head(ds))
    stype = (ty if al_truthy(f) else ([sym("vec"), "i16", 8] if al_truthy(w) else [sym("vec"), "f32", 4]))
    p = [sym("var"), ptr]
    r = [sym("var"), raw]
    mt = [sym("imm-type"), stype]
    return append(
        [
            xa_air_mk_inst([[ptr, "ptr"]], "l.alloca", [[sym("imm-i"), size]], None, None, None),
            xa_air_mk_inst(None, "v.store", [mt, p, [sym("imm-i"), 0], head(args)], None, None, None)
        ],
        (
            None
            if al_truthy(w)
            else [xa_air_mk_inst(None, "v.store", [mt, p, [sym("imm-i"), 16], nth(1, args)], None, None, None)]
        ),
        (
            [xa_air_mk_inst(None, "v.store", [mt, p, [sym("imm-i"), 32], nth(2, args)], None, None, None)]
            if al_truthy(f)
            else None
        ),
        [
            xa_air_mk_inst([[raw, "i64"]], "l.ptr.to.i64", [p], None, None, None),
            xa_air_mk_inst(
                [[head(ret), "i64"]],
                "call.rt",
                cons([sym("imm-sym"), nm], ([r, nth(1, args)] if al_truthy(w) else [r])),
                None,
                xa_air_inst_src(ins),
                [["nogc", True]]
            ),
            xa_air_mk_inst([[tail(ret), "ptr"]], "l.i64.to.ptr", [[sym("var"), head(ret)]], None, None, None),
            xa_air_mk_inst(
                ds,
                "v.load",
                [[sym("imm-type"), ty], [sym("var"), tail(ret)], [sym("imm-i"), 0]],
                None,
                None,
                None
            )
        ]
    )

# Exact software helpers neither allocate nor use the moving heap.
# local
def xa_be_x64_fpx_soft_nogc_p(nm):
    return (
        al_equal(nm, "rt_fma_soft_f64") or
        (
            al_equal(nm, "rt_fma_soft_f32") or
            (
                al_equal(nm, "rt_fmsub_soft_f64") or
                (
                    al_equal(nm, "rt_fmsub_soft_f32") or
                    (
                        al_equal(nm, "rt_fma_soft_v2f64") or
                        (
                            al_equal(nm, "rt_fma_soft_v4f32") or
                            (
                                al_equal(nm, "rt_f16_to_f32") or
                                (
                                    al_equal(nm, "rt_f32_to_f16") or
                                    (
                                        al_equal(nm, "rt_f16_widen_v") or
                                        (
                                            al_equal(nm, "rt_f16_narrow_v") or
                                            (
                                                al_equal(nm, "rt_soft_f64_floor") or
                                                (
                                                    al_equal(nm, "rt_soft_f64_ceil") or
                                                    (al_equal(nm, "rt_soft_f64_trunc") or al_equal(nm, "rt_soft_f64_round"))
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

# Classify a redundant in-place `movsx-rr` `(145 w d d)` after a zero-extending producer or before a narrow
# consumer (`bswap32`, `mov-rr32`, `and` mask, or dead-dst 32-bit SIB store): returns 'drop2 (drop `145` and the
# redundant next zero-extend), 'drop1 (drop `145` alone), or nil.
def xa_be_x64_peep_145_skip(w, d, s, r1, acc, ref_m):
    if ((not al_num_eq(d, s)) or (r1 is None)):
        return None
    else:
        nx = head(r1)
        nop = head(nx)
        prev = (head(acc) if pairp(acc) else None)
        pop = (head(prev) if pairp(prev) else -1)
        if (al_num_eq(w, 32) and
            al_num_eq(nop, 56) and
            al_num_eq(nth(1, nx), d) and
            al_num_eq(nth(2, nx), d) and
            (al_num_eq(pop, 138) or al_num_eq(pop, 135) or al_num_eq(pop, 42) or al_num_eq(pop, 247)) and
            al_num_eq(nth(1, prev), d)):
            return sym("drop2")
        elif (al_num_eq(w, 16) and
            al_num_eq(nop, 31) and
            al_num_eq(nth(1, nx), d) and
            al_num_eq(nth(2, nx), 65535) and
            al_num_eq(pop, 35) and
            al_num_eq(nth(1, prev), d) and
            al_num_eq(nth(2, prev), 16) and
            pairp(tail(acc)) and
            al_equal(head(tail(acc)), [138, d]) and
            al_truthy(xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 16))):
            return sym("drop2")
        elif ((al_num_eq(w, 8) and
                al_num_eq(nop, 31) and
                al_num_eq(nth(1, nx), d) and
                al_num_eq(nth(2, nx), 255)) or
            (al_num_eq(w, 16) and
                al_num_eq(nop, 31) and
                al_num_eq(nth(1, nx), d) and
                al_num_eq(nth(2, nx), 65535)) or
            (al_num_eq(w, 32) and al_num_eq(nop, 138) and al_num_eq(nth(1, nx), d)) or
            (al_num_eq(w, 32) and
                al_num_eq(nop, 56) and
                al_num_eq(nth(1, nx), d) and
                al_num_eq(nth(2, nx), d)) or
            (al_num_eq(w, 32) and
                (al_num_eq(nop, 43) or al_num_eq(nop, 248)) and
                al_num_eq(nth(3, nx), d) and
                (not al_num_eq(nth(1, nx), d)) and
                (not al_num_eq(nth(2, nx), d)) and
                al_truthy(xa_be_x64_peep_dead_after_p(d, tail(r1), 4)))):
            return sym("drop1")
        else:
            return None

# Emit flag-preserving `h2 = hi + phi + CF` via `adc-rr` (opcode 29) after `add` left CF live; returns updated state
# or nil when both operands and destination are memory slots (falling back to regular lowering).
# local
def xa_be_x64_emit_adc_pair(h2_xloc, hi_xloc, phi_xloc, st):
    dg = xa_be_x64_op_gpr_id(h2_xloc)
    hg = xa_be_x64_op_gpr_id(hi_xloc)
    pg = xa_be_x64_op_gpr_id(phi_xloc)
    if ((dg >= 0) and al_num_eq(dg, hg) and (pg >= 0)):
        return xa_be_x64_emit([29, dg, pg], st)
    elif ((dg >= 0) and al_num_eq(dg, hg)):
        __th_1 = st
        __th_2 = xa_be_x64_load_gpr(phi_xloc, 11, __th_1)
        return xa_be_x64_emit([29, dg, 11], __th_2)
    elif ((dg >= 0) and al_num_eq(dg, pg) and (hg >= 0)):
        return xa_be_x64_emit([29, dg, hg], st)
    elif ((dg >= 0) and al_num_eq(dg, pg)):
        __th_1 = st
        __th_2 = xa_be_x64_load_gpr(hi_xloc, 11, __th_1)
        return xa_be_x64_emit([29, dg, 11], __th_2)
    elif ((dg >= 0) and (pg >= 0)):
        __th_1 = st
        __th_2 = xa_be_x64_load_gpr(hi_xloc, dg, __th_1)
        return xa_be_x64_emit([29, dg, pg], __th_2)
    elif (dg >= 0):
        __th_1 = st
        __th_2 = xa_be_x64_load_gpr(hi_xloc, dg, __th_1)
        __th_3 = xa_be_x64_load_gpr(phi_xloc, 11, __th_2)
        return xa_be_x64_emit([29, dg, 11], __th_3)
    elif (pg >= 0):
        __th_1 = st
        __th_2 = xa_be_x64_load_gpr(hi_xloc, 11, __th_1)
        __th_3 = xa_be_x64_emit([29, 11, pg], __th_2)
        return xa_be_x64_store_gpr(h2_xloc, 11, __th_3)
    elif (hg >= 0):
        __th_1 = st
        __th_2 = xa_be_x64_load_gpr(phi_xloc, 11, __th_1)
        __th_3 = xa_be_x64_emit([29, 11, hg], __th_2)
        return xa_be_x64_store_gpr(h2_xloc, 11, __th_3)
    else:
        return None

# True when `xloc` is a resolved GPR or i32-displacement rbp-relative memory slot (mov-only, preserves RFLAGS).
# local
def xa_be_x64_addc_xloc_ok_p(xloc):
    return (
        (
            True
            if al_eq(head(xloc), sym("gpr"))
            else (xa_be_x64_i32_fits(tail(xloc)) if al_eq(head(xloc), sym("mem")) else None)
        )
        if pairp(xloc)
        else None
    )

# Fuse the 4-instruction 128-bit carry-add idiom (`l.add.c` + `l.zext` + `l.add hi phi` + `l.add h1 cz`) at `i..i+3`
# into `add` + `adc` directly on CF without `setb`/`movzx`/`and`. Returns updated state or nil.
def xa_be_x64_try_addc_adc(insts, i, n, ctx, st):
    if (al_wrap((i + 3)) >= n):
        return None
    else:
        ins0 = xa_air_v_inst_at(insts, i)
        ins1 = xa_air_v_inst_at(insts, al_wrap((i + 1)))
        ins2 = xa_air_v_inst_at(insts, al_wrap((i + 2)))
        ins3 = xa_air_v_inst_at(insts, al_wrap((i + 3)))
        if (not (al_equal(str(xa_air_inst_op(ins0)), "l.add.c") and
            al_equal(str(xa_air_inst_op(ins1)), "l.zext") and
            al_equal(str(xa_air_inst_op(ins2)), "l.add") and
            al_equal(str(xa_air_inst_op(ins3)), "l.add"))):
            return None
        else:
            d0s = xa_air_inst_dsts(ins0)
            d1s = xa_air_inst_dsts(ins1)
            d2s = xa_air_inst_dsts(ins2)
            d3s = xa_air_inst_dsts(ins3)
            a0s = xa_air_inst_args(ins0)
            a1s = xa_air_inst_args(ins1)
            a2s = xa_air_inst_args(ins2)
            a3s = xa_air_inst_args(ins3)
            if (not (pairp(d0s) and
                pairp(tail(d0s)) and
                (tail(tail(d0s)) is None) and
                pairp(d1s) and
                (tail(d1s) is None) and
                pairp(d2s) and
                (tail(d2s) is None) and
                pairp(d3s) and
                (tail(d3s) is None) and
                al_equal(str(xa_air_v_dst_type(nth(0, d0s))), "i64") and
                al_equal(str(xa_air_v_dst_type(nth(0, d1s))), "i64") and
                al_equal(str(xa_air_v_dst_type(nth(0, d2s))), "i64") and
                al_equal(str(xa_air_v_dst_type(nth(0, d3s))), "i64") and
                al_num_eq(xa_list_len(a0s), 2) and
                al_num_eq(xa_list_len(a1s), 2) and
                al_num_eq(xa_list_len(a2s), 2) and
                al_num_eq(xa_list_len(a3s), 2))):
                return None
            else:
                sn = xa_air_v_dst_name(nth(0, d0s))
                cfn = xa_air_v_dst_name(nth(1, d0s))
                czn = xa_air_v_dst_name(nth(0, d1s))
                h1n = xa_air_v_dst_name(nth(0, d2s))
                h2n = xa_air_v_dst_name(nth(0, d3s))
                uc = al_at(ctx, 8)
                hi = nth(0, a2s)
                phi = nth(1, a2s)
                u30 = nth(0, a3s)
                u31 = nth(1, a3s)
                if (not (al_eq(xa_air_v_op_tag(nth(1, a1s)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, a1s)), cfn) and
                    al_num_eq(xa_be_x64_use_cnt(uc, cfn), 1) and
                    al_num_eq(xa_be_x64_use_cnt(uc, h1n), 1) and
                    al_num_eq(xa_be_x64_use_cnt(uc, czn), 1) and
                    al_eq(xa_air_v_op_tag(hi), sym("var")) and
                    al_eq(xa_air_v_op_tag(phi), sym("var")) and
                    (not al_equal(xa_air_v_op_arg1(hi), sn)) and
                    (not al_equal(xa_air_v_op_arg1(phi), sn)) and
                    (not al_equal(xa_air_v_op_arg1(hi), czn)) and
                    (not al_equal(xa_air_v_op_arg1(phi), czn)) and
                    ((al_eq(xa_air_v_op_tag(u30), sym("var")) and
                            al_equal(xa_air_v_op_arg1(u30), h1n) and
                            al_eq(xa_air_v_op_tag(u31), sym("var")) and
                            al_equal(xa_air_v_op_arg1(u31), czn)) or
                        (al_eq(xa_air_v_op_tag(u30), sym("var")) and
                            al_equal(xa_air_v_op_arg1(u30), czn) and
                            al_eq(xa_air_v_op_tag(u31), sym("var")) and
                            al_equal(xa_air_v_op_arg1(u31), h1n))))):
                    return None
                else:
                    data_map = al_at(ctx, 1)
                    loc_map = al_at(ctx, 2)
                    vmap = al_at(ctx, 3)
                    fr = al_at(ctx, 4)
                    s_xloc = xa_be_x64_vreg_loc(sn, loc_map, vmap, fr)
                    hi_xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(hi), loc_map, vmap, fr)
                    phi_xloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(phi), loc_map, vmap, fr)
                    h2_xloc = xa_be_x64_vreg_loc(h2n, loc_map, vmap, fr)
                    dg = xa_be_x64_op_gpr_id(s_xloc)
                    hg = xa_be_x64_op_gpr_id(hi_xloc)
                    pg = xa_be_x64_op_gpr_id(phi_xloc)
                    dg2 = xa_be_x64_op_gpr_id(h2_xloc)
                    if ((not al_truthy(xa_be_x64_addc_xloc_ok_p(s_xloc))) or
                        (not al_truthy(xa_be_x64_addc_xloc_ok_p(hi_xloc))) or
                        (not al_truthy(xa_be_x64_addc_xloc_ok_p(phi_xloc))) or
                        (not al_truthy(xa_be_x64_addc_xloc_ok_p(h2_xloc))) or
                        al_equal(s_xloc, hi_xloc) or
                        al_equal(s_xloc, phi_xloc) or
                        ((dg2 < 0) and (hg < 0) and (pg < 0))):
                        return None
                    else:
                        op_a0 = nth(0, a0s)
                        op_b0 = nth(1, a0s)
                        ag = (
                            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a0), loc_map, vmap, fr))
                            if al_eq(xa_air_v_op_tag(op_a0), sym("var"))
                            else -1
                        )
                        bg = (
                            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_b0), loc_map, vmap, fr))
                            if al_eq(xa_air_v_op_tag(op_b0), sym("var"))
                            else -1
                        )
                        sw = (al_bool((dg >= 0)) and (al_bool(al_num_eq(bg, dg)) and al_bool((not al_num_eq(ag, dg)))))
                        st1 = xa_be_x64_emit_alu_ovf_core(
                            23,
                            "b",
                            s_xloc,
                            None,
                            None,
                            (op_b0 if al_truthy(sw) else op_a0),
                            (op_a0 if al_truthy(sw) else op_b0),
                            loc_map,
                            vmap,
                            fr,
                            data_map,
                            st
                        )
                        return xa_be_x64_emit_adc_pair(h2_xloc, hi_xloc, phi_xloc, st1)

# Straight-line GPR liveness proof supporting `add`/`sub`/`adc`/`sbb`/`and`/`or`/`xor`/`imul` and unreferenced labels.
# local
def xa_be_x64_peep_dead_rr_p(d, xs, ref_m, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 0):
            if ((not (ref_m is None)) and (not (nth(1, ins) in head(ref_m)))):
                return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, fuel)
            else:
                return None
        elif (al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, fuel)
        elif al_num_eq(op, 21):
            return xa_be_x64_peep_dead_at_ret_p(d)
        elif al_num_eq(op, 4):
            if al_num_eq(head(tail(ins)), d):
                return True
            else:
                return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 27) or al_num_eq(op, 163)) and al_num_eq(head(tail(ins)), nth(2, ins))):
            if al_num_eq(head(tail(ins)), d):
                return True
            else:
                return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 1) or
            al_num_eq(op, 2) or
            al_num_eq(op, 14) or
            al_num_eq(op, 38) or
            al_num_eq(op, 135) or
            al_num_eq(op, 143) or
            al_num_eq(op, 245) or
            al_num_eq(op, 261)):
            if (al_num_eq(head(tail(ins)), d) and (not al_num_eq(nth(2, ins), d))):
                return True
            elif al_num_eq(nth(2, ins), d):
                return None
            else:
                return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 40) or
            al_num_eq(op, 42) or
            al_num_eq(op, 44) or
            al_num_eq(op, 148) or
            al_num_eq(op, 187) or
            al_num_eq(op, 246) or
            al_num_eq(op, 247)):
            if (al_num_eq(head(tail(ins)), d) and
                (not al_num_eq(nth(2, ins), d)) and
                (not al_num_eq(nth(3, ins), d))):
                return True
            elif (al_num_eq(nth(2, ins), d) or al_num_eq(nth(3, ins), d)):
                return None
            else:
                return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 22) or
            al_num_eq(op, 23) or
            al_num_eq(op, 24) or
            al_num_eq(op, 25) or
            al_num_eq(op, 26) or
            al_num_eq(op, 27) or
            al_num_eq(op, 28) or
            al_num_eq(op, 29) or
            al_num_eq(op, 30) or
            al_num_eq(op, 37) or
            al_num_eq(op, 263)):
            if (al_num_eq(head(tail(ins)), d) or al_num_eq(nth(2, ins), d)):
                return None
            else:
                return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 10) or
            al_num_eq(op, 11) or
            al_num_eq(op, 12) or
            al_num_eq(op, 13) or
            al_num_eq(op, 31) or
            al_num_eq(op, 32) or
            al_num_eq(op, 33) or
            al_num_eq(op, 34) or
            al_num_eq(op, 35) or
            al_num_eq(op, 36)):
            if (al_num_eq(head(tail(ins)), d) or (not numberp(nth(2, ins)))):
                return None
            else:
                return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        elif (al_num_eq(op, 39) or al_num_eq(op, 136) or al_num_eq(op, 144) or al_num_eq(op, 3)):
            if (al_num_eq(head(tail(ins)), d) or al_num_eq(nth(3, ins), d)):
                return None
            else:
                return xa_be_x64_peep_dead_rr_p(d, tail(xs), ref_m, al_wrap((fuel - 1)))
        else:
            return None

# Fold `(1 tmp dst) (1 dst src) (23/25/26/27/37 dst tmp)` -> `(op dst src)` when `tmp` is dead after the ALU op
# (exact value and RFLAGS identity by commutativity of add/or/and/xor/imul). Returns rewritten instruction or nil.
def xa_be_x64_peep_try_comm_swap(tmp, dst, r1, ref_m):
    if (al_num_eq(tmp, 4) or
        al_num_eq(tmp, 5) or
        al_num_eq(dst, 4) or
        al_num_eq(dst, 5) or
        al_num_eq(tmp, dst) or
        (not pairp(r1)) or
        (not pairp(tail(r1)))):
        return None
    else:
        i1 = head(r1)
        i2 = head(tail(r1))
        if (al_num_eq(head(i1), 1) and
            al_num_eq(head(tail(i1)), dst) and
            al_truthy((
                lambda src:
                    (al_bool((not al_num_eq(src, dst))) and al_bool((not al_num_eq(src, tmp))))
            )(nth(2, i1))) and
            al_truthy((
                lambda op2:
                    (
                        al_bool(al_num_eq(op2, 23)) or
                        (
                            al_bool(al_num_eq(op2, 25)) or
                            (al_bool(al_num_eq(op2, 26)) or (al_bool(al_num_eq(op2, 27)) or al_bool(al_num_eq(op2, 37))))
                        )
                    )
            )(head(i2))) and
            al_num_eq(head(tail(i2)), dst) and
            al_num_eq(nth(2, i2), tmp) and
            al_truthy(xa_be_x64_peep_dead_rr_p(tmp, tail(tail(r1)), ref_m, 12))):
            return [head(i2), dst, nth(2, i1)]
        else:
            return None

# True when conditional-jump code `cc` reads only SF or ZF (never OF or CF), matching `add`/`sub` identically to `test r, r`.
# local
def xa_be_x64_pp_sf_zf_cc_p(cc):
    return (al_equal(cc, "s") or (al_equal(cc, "ns") or (al_equal(cc, "e") or al_equal(cc, "ne"))))

# Like `xa-be-x64-pp-flags-dead-p`, also counting `mul`/`imul` (`63`/`64`) as flag-clobbering and following `jmp` (`7`).
# local
def xa_be_x64_pp_flags_dead_jmp_p(xs, lt_m, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 63) or al_num_eq(op, 64)):
            return True
        elif al_num_eq(op, 7):
            return xa_be_x64_pp_flags_dead_jmp_p(lt_m.get(head(tail(ins))), lt_m, al_wrap((fuel - 1)))
        elif al_truthy(xa_be_x64_pp_flags_dead_p([ins], 2)):
            return True
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 1) or
            al_num_eq(op, 2) or
            al_num_eq(op, 3) or
            al_num_eq(op, 4) or
            al_num_eq(op, 14) or
            al_num_eq(op, 38) or
            al_num_eq(op, 39) or
            al_num_eq(op, 51) or
            al_num_eq(op, 186) or
            al_num_eq(op, 191) or
            al_num_eq(op, 148)):
            return xa_be_x64_pp_flags_dead_jmp_p(tail(xs), lt_m, al_wrap((fuel - 1)))
        else:
            return None

# Fuse `(lea/add/sub d d k) (test d d) (jcc s|ns|e|ne tgt)` into `(add/sub d k) (jcc tgt)` when flags die after `jcc`.
# local
def xa_be_x64_pp_add_jcc_loop(xs, lt_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if ((al_num_eq(op, 11) or
                al_num_eq(op, 12) or
                (al_num_eq(op, 14) and
                    al_num_eq(head(tail(ins)), nth(2, ins)) and
                    (not al_num_eq(nth(3, ins), 0)) and
                    al_truthy(xa_be_x64_i32_fits(nth(3, ins))))) and
            al_truthy((
                lambda d:
                    (
                        (
                            (
                                (
                                    (
                                        lambda i1, i2:
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    xa_be_x64_pp_flags_dead_jmp_p(lt_m.get(nth(2, i2)), lt_m, 16)
                                                                    if al_truthy(xa_be_x64_pp_flags_dead_jmp_p(tail(tail(r1)), lt_m, 16))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_be_x64_pp_sf_zf_cc_p(head(tail(i2))))
                                                                else None
                                                            )
                                                            if (al_num_eq(head(i2), 5) or al_num_eq(head(i2), 6))
                                                            else None
                                                        )
                                                        if al_num_eq(nth(2, i1), d)
                                                        else None
                                                    )
                                                    if al_num_eq(head(tail(i1)), d)
                                                    else None
                                                )
                                                if al_num_eq(head(i1), 28)
                                                else None
                                            )
                                    )(head(r1), head(tail(r1)))
                                    if pairp(tail(r1))
                                    else None
                                )
                                if pairp(r1)
                                else None
                            )
                            if (not al_num_eq(d, 5))
                            else None
                        )
                        if (not al_num_eq(d, 4))
                        else None
                    )
            )(head(tail(ins))))):
            d = head(tail(ins))
            nins = ([11, d, nth(3, ins)] if al_num_eq(op, 14) else ins)
            return xa_be_x64_pp_add_jcc_loop(tail(tail(r1)), lt_m, cons(head(tail(r1)), cons(nins, acc)))
        else:
            return xa_be_x64_pp_add_jcc_loop(r1, lt_m, cons(ins, acc))

# Run the `lea/add/sub + test + js/jns/je/jne` flag-fusion pass over x86-64 MIR `ir`.
def xa_be_x64_pp_add_jcc_pass(ir):
    if (ir is None):
        return ir
    else:
        return xa_be_x64_pp_add_jcc_loop(ir, xa_be_x64_pp_lbl_tails(ir, {}), None)

