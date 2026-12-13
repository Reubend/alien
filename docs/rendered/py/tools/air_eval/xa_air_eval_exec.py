# [Alien pure view (python) | 88 fns, 0 structs | 5 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits
def al_f64_floor(x):
    import math
    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))
def al_f64_ceil(x):
    import math
    if not math.isfinite(x) or x == 0.0: return x
    r = float(math.ceil(x))
    return -0.0 if (r == 0.0 and x < 0.0) else r
def al_f64_trunc(x):
    import math
    if not math.isfinite(x) or x == 0.0: return x
    r = float(math.trunc(x))
    return -0.0 if (r == 0.0 and x < 0.0) else r

# Binds the arena stack, dead/arena generation sets and memory captured from `st` for the
# `xaire-call-rt*` runtime-routine groups (expects `st` in scope).
# macro
def xaire_with_rt_ctx(*body):
    return [sym("let"), [[sym("astk"), [sym("xaire-st-astk"), sym("st")]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("agen"), [sym("xaire-st-agen"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]]], *body]

# Box the result of a pure float builtin using AIR's independent integer reference implementations.
# local
# !caps: !try
def xaire_call_rt_fpx(rname: str, vals: XaaeAnyList, st: XaaeState):
    return xaire_with_rt_ctx((lambda __xar_k: (xaire_req_arity(
        1,
        rname,
        vals,
        xaire_ok_star_(
            (h(xaire_deref_mem(head(vals), dgen, mem)))(),
            (xaire_trap("type", "f16-bits->f32 expects an integer") if (not al_truthy(integerp(h))) else (xaire_trap("overflow", "f16-bits->f32 expects an integer in i64 range") if ((h < -9223372036854775808) or (h > 9223372036854775807)) else (True, [xaire_wrap_arena(xaire_bits32_to_f64(xaire_f16_widen_bits(xaire_uwrap(h, 16))), astk)])))
        )
    ) if al_equal(__xar_k, "rt_b_f16_bits_to_f32") else (xaire_req_arity(
        1,
        rname,
        vals,
        xaire_ok_star_(
            (a(xaire_rt_unbox_f64(head(vals), dgen, mem)))(),
            (True, [xaire_f16_narrow_bits(xaire_f64_to_bits32(a))])
        )
    ) if al_equal(__xar_k, "rt_b_f32_to_f16_bits") else xaire_req_arity(
        3,
        rname,
        vals,
        xaire_ok_star_(
            (a(xaire_rt_unbox_f64(head(vals), dgen, mem)))(
                b(xaire_rt_unbox_f64(nth(1, vals), dgen, mem)),
                c(xaire_rt_unbox_f64(nth(2, vals), dgen, mem))
            ),
            (
                lambda f:
                    (True, [xaire_wrap_arena(f, astk)])
            )((
                    xaire_f32_fma(xaire_round_f32(a), xaire_round_f32(b), xaire_round_f32(c))
                    if al_equal(rname, "rt_b_f32_fma")
                    else xaire_f64_fma(a, b, c)
                ))
        )
    ))))(rname))

# Runtime routine fallback for call.rt / tailcall.rt: list accessors, text, futures, f64 boxing and
# f64 arithmetic here, then the `xaire-call-rt-num-str` -> `-conv` -> `-map` groups for other names.
# !caps: !try
def xaire_call_rt(rname: str, vals: XaaeAnyList, st: XaaeState):
    return xaire_with_rt_ctx((lambda __xar_k: (xaire_rt_accessor(rname, vals, dgen, mem) if al_equal(__xar_k, "rt_b_car") or al_equal(__xar_k, "rt_b_cdr") or al_equal(__xar_k, "rt_b_caar") or al_equal(__xar_k, "rt_b_cadr") or al_equal(__xar_k, "rt_b_cdar") or al_equal(__xar_k, "rt_b_cddr") else (xaire_rt_sequence(rname, vals, dgen, mem, st) if al_equal(__xar_k, "rt_b_len") or al_equal(__xar_k, "rt_b_at") or al_equal(__xar_k, "rt_b_elt") else (xaire_req_arity(
        2,
        rname,
        vals,
        xaire_rt_list_search(head(vals), nth(1, vals), al_equal(rname, "rt_b_assoc"), dgen, mem)
    ) if al_equal(__xar_k, "rt_b_member") or al_equal(__xar_k, "rt_b_assoc") else (xaire_rt_append_loop(head(vals), tail(vals), None, dgen, mem, astk) if al_equal(__xar_k, "rt_b_append") else (xaire_rt_map_op(rname, vals, dgen, agen, mem, astk) if al_equal(__xar_k, "rt_b_map_keys") or al_equal(__xar_k, "rt_b_map_del") or al_equal(__xar_k, "rt_b_map_from_pairs") or al_equal(__xar_k, "rt_b_map_merge") else (xaire_rt_text_op(rname, vals, dgen, agen, mem, astk) if al_equal(__xar_k, "rt_b_str") or al_equal(__xar_k, "rt_b_number_to_string") or al_equal(__xar_k, "rt_b_symbol_to_string") or al_equal(__xar_k, "rt_b_format_sexp") or al_equal(__xar_k, "rt_b_format_program") or al_equal(__xar_k, "rt_b_parse_lisp") or al_equal(__xar_k, "rt_b_sha256") or al_equal(__xar_k, "rt_b_hmac_sha256") else (xaire_req_arity(
        1,
        "rt_b_future",
        vals,
        xaire_ok_star_(
            (dc(xaire_deref(nth(0, vals), dgen)))(),
            (
                (True, [xaire_wrap_arena(xaire_mk_fut(nth(0, vals)), astk)])
                if al_truthy(xaire_tag_head_p(dc, sym("xaire-clo")))
                else xaire_trap("type", "rt_b_future expects closure")
            )
        )
    ) if al_equal(__xar_k, "rt_b_future") else (xaire_req_arity(
        1,
        rname,
        vals,
        (
            lambda kind:
                xaire_ok_star_(
                    (res(xaire_val_is_kind_p(head(vals), kind, dgen, mem)))(),
                    (True, [(True if al_truthy(res) else None)])
                )
        )(("strbuf" if al_equal(rname, "rt_b_strbufp") else "future"))
    ) if al_equal(__xar_k, "rt_b_futurep") or al_equal(__xar_k, "rt_b_strbufp") else (xaire_req_arity(2, rname, vals, (True, [xaire_wrap_arena(cons(nth(0, vals), nth(1, vals)), astk)])) if al_equal(__xar_k, "rt_cons_slow") or al_equal(__xar_k, "rt_b_cons") else (xaire_req_arity(
        1,
        "rt_f64_box",
        vals,
        (
            lambda fv:
                (
                    (True, [xaire_wrap_arena(fv, astk)])
                    if f64p(fv)
                    else xaire_trap("type", "rt_f64_box expects f64")
                )
        )(xaire_unwrap_f64(nth(0, vals)))
    ) if al_equal(__xar_k, "rt_f64_box") else (xaire_req_arity(
        1,
        "rt_f64_unbox",
        vals,
        xaire_ok_star_((fv(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(), (True, [xaire_mk_f64(fv)]))
    ) if al_equal(__xar_k, "rt_f64_unbox") else ((
        lambda bname:
            xaire_ok_star_(
                (rs(xaire_call_packed_rt(bname, xaire_packed_rt_spec(bname), vals, st)))(),
                xaire_ok_star_((fv(xaire_rt_unbox_f64(head(rs), dgen, mem)))(), (True, [xaire_mk_f64(fv)]))
            )
    )(("rt_b_f64_vec_sum" if al_equal(rname, "rt_b_f64_vec_sum_u") else "rt_b_f64_vec_dot")) if al_equal(__xar_k, "rt_b_f64_vec_sum_u") or al_equal(__xar_k, "rt_b_f64_vec_dot_u") else ((
        lambda scale_p:
            (
                lambda bname:
                    (
                        lambda fv:
                            (
                                xaire_trap("type", (rname + " expects its operands and an f64 scalar"))
                                if (not f64p(fv))
                                else (
                                    lambda bv:
                                        xaire_call_packed_rt(
                                            bname,
                                            xaire_packed_rt_spec(bname),
                                            ([head(vals), bv] if al_truthy(scale_p) else cons(bv, tail(vals))),
                                            st
                                        )
                                )(xaire_wrap_arena(fv, astk))
                            )
                    )((
                            xaire_unwrap_f64(nth((1 if al_truthy(scale_p) else 0), vals))
                            if al_num_eq(xaire_list_len(vals), (2 if al_truthy(scale_p) else 3))
                            else None
                        ))
            )(("rt_b_f64_vec_scale" if al_truthy(scale_p) else "rt_b_f64_vec_axpy"))
    )(al_equal(rname, "rt_b_f64_vec_scale_u")) if al_equal(__xar_k, "rt_b_f64_vec_axpy_u") or al_equal(__xar_k, "rt_fbip_f64_vec_axpy_u") or al_equal(__xar_k, "rt_b_f64_vec_scale_u") else (xaire_req_arity(
        1,
        rname,
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (xaire_trap("type", (rname + " expects integer")) if (not numberp(dv)) else (xaire_trap(
                "overflow",
                (
                    "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)"
                    if al_equal(rname, "rt_val_to_raw_i64")
                    else "rt_val_to_i64 integer out of i64 range"
                )
            ) if ((dv < -9223372036854775808) or (dv > 9223372036854775807)) else (True, [xaire_mk_i64(dv)])))
        )
    ) if al_equal(__xar_k, "rt_val_to_i64") or al_equal(__xar_k, "rt_val_to_raw_i64") else (xaire_req_arity(
        1,
        rname,
        vals,
        (
            lambda iv:
                (
                    (True, [(iv if al_truthy(xaire_fixnum_p(iv)) else xaire_wrap_arena(iv, astk))])
                    if numberp(iv)
                    else xaire_trap("type", (rname + " expects i64"))
                )
        )(xaire_unwrap_int(nth(0, vals)))
    ) if al_equal(__xar_k, "rt_i64_to_val") or al_equal(__xar_k, "rt_w1d_i64_to_val") else (xaire_req_arity(
        1,
        rname,
        vals,
        (
            lambda iv:
                (
                    (
                        lambda u:
                            (True, [(u if al_truthy(xaire_fixnum_p(u)) else xaire_wrap_arena(u, astk))])
                    )(xaire_uwrap(iv, 64))
                    if numberp(iv)
                    else xaire_trap("type", (rname + " expects i64"))
                )
        )(xaire_unwrap_int(nth(0, vals)))
    ) if al_equal(__xar_k, "rt_u64_to_val") or al_equal(__xar_k, "rt_w1d_u64_to_val") else (xaire_req_arity(
        1,
        "rt_w1d_val_to_low_u64",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                (True, [xaire_mk_i64(xaire_i64_wrap(dv))])
                if (numberp(dv) and (not f64p(dv)))
                else xaire_trap("type", "Expected integer")
            )
        )
    ) if al_equal(__xar_k, "rt_w1d_val_to_low_u64") else (xaire_req_arity(1, rname, vals, (True, [xaire_mk_i64(0)])) if al_equal(__xar_k, "rt_w1d_in_nursery") or al_equal(__xar_k, "rt_w1d_strbuf_writable") or al_equal(__xar_k, "rt_w1d_vec_writable") else (xaire_req_arity(
        2,
        rname,
        vals,
        xaire_ok_star_(
            (fa(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(fb(xaire_rt_unbox_f64(nth(1, vals), dgen, mem))),
            (
                lambda r:
                    (True, [xaire_wrap_arena(r, astk)])
            )((lambda __xar_k_2: ((fa + fb) if al_equal(__xar_k_2, "rt_b_f64_add") else ((fa - fb) if al_equal(__xar_k_2, "rt_b_f64_sub") else ((fa * fb) if al_equal(__xar_k_2, "rt_b_f64_mul") else al_div(float(fa), float(fb))))))(rname))
        )
    ) if al_equal(__xar_k, "rt_b_f64_add") or al_equal(__xar_k, "rt_b_f64_sub") or al_equal(__xar_k, "rt_b_f64_mul") or al_equal(__xar_k, "rt_b_f64_div") else (xaire_call_rt_fpx(rname, vals, st) if al_equal(__xar_k, "rt_b_f64_fma") or al_equal(__xar_k, "rt_b_f32_fma") or al_equal(__xar_k, "rt_b_f16_bits_to_f32") or al_equal(__xar_k, "rt_b_f32_to_f16_bits") else (xaire_req_arity(
        1,
        rname,
        vals,
        xaire_ok_star_(
            (fa(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(),
            (
                lambda r:
                    (True, [xaire_wrap_arena(r, astk)])
            )((lambda __xar_k_2: (f64sqrt(fa) if al_equal(__xar_k_2, "rt_b_f64_sqrt") else (al_f64_floor(fa) if al_equal(__xar_k_2, "rt_b_f64_floor") else (al_f64_ceil(fa) if al_equal(__xar_k_2, "rt_b_f64_ceil") else al_f64_trunc(fa)))))(rname))
        )
    ) if al_equal(__xar_k, "rt_b_f64_sqrt") or al_equal(__xar_k, "rt_b_f64_floor") or al_equal(__xar_k, "rt_b_f64_ceil") or al_equal(__xar_k, "rt_b_f64_trunc") else (xaire_req_arity(
        2,
        rname,
        vals,
        xaire_ok_star_(
            (fa(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(fb(xaire_rt_unbox_f64(nth(1, vals), dgen, mem))),
            (
                lambda res:
                    (True, [(True if al_truthy(res) else None)])
            )((lambda __xar_k_2: (al_bool((fa < fb)) if al_equal(__xar_k_2, "rt_b_f64_lt") else (al_bool((fa > fb)) if al_equal(__xar_k_2, "rt_b_f64_gt") else al_bool(al_num_eq(fa, fb)))))(rname))
        )
    ) if al_equal(__xar_k, "rt_b_f64_lt") or al_equal(__xar_k, "rt_b_f64_gt") or al_equal(__xar_k, "rt_b_f64_eq") else xaire_call_rt_num_str(rname, vals, st))))))))))))))))))))))))(rname))

# Runtime routines for generic arithmetic/comparison, equality, vectors and string access,
# falling through to `xaire-call-rt-conv` for unmatched names.
# local
# !caps: !try
def xaire_call_rt_num_str(rname: str, vals: XaaeAnyList, st: XaaeState):
    return xaire_with_rt_ctx((lambda __xar_k: (xaire_rt_num_binop(rname, vals, dgen, astk, mem) if al_equal(__xar_k, "rt_add2") or al_equal(__xar_k, "rt_sub2") or al_equal(__xar_k, "rt_mul2") or al_equal(__xar_k, "rt_div2") or al_equal(__xar_k, "rt_mod2") or al_equal(__xar_k, "rt_b_add") or al_equal(__xar_k, "rt_b_sub") or al_equal(__xar_k, "rt_b_mul") else (xaire_rt_num_binop(xaire_rt_fold_base(rname), vals, dgen, astk, mem) if al_equal(__xar_k, "rt_add2_fold") or al_equal(__xar_k, "rt_sub2_fold") or al_equal(__xar_k, "rt_mul2_fold") else (xaire_rt_num_cmp(rname, vals, dgen, mem) if al_equal(__xar_k, "rt_b_lt") or al_equal(__xar_k, "rt_b_le") or al_equal(__xar_k, "rt_b_gt") or al_equal(__xar_k, "rt_b_ge") or al_equal(__xar_k, "rt_b_num_eq") else (xaire_req_arity(
        2,
        "rt_b_equal",
        vals,
        xaire_ok_star_(
            (eqr(xaire_deep_equal_wl([cons(nth(0, vals), nth(1, vals))], dgen, mem)))(),
            (True, [(True if al_truthy(eqr) else None)])
        )
    ) if al_equal(__xar_k, "rt_b_equal") else (xaire_req_arity(
        1,
        "rt_b_numberp",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (True, [(True if ((not al_truthy(xaire_raw_p(dv))) and numberp(dv)) else None)])
        )
    ) if al_equal(__xar_k, "rt_b_numberp") else ((True, [xaire_wrap_arena(xaire_list_to_vec(vals), astk)]) if al_equal(__xar_k, "rt_b_vec") else (xaire_req_arity(
        2,
        "rt_b_vec_make",
        vals,
        xaire_ok_star_(
            (dn(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            xaire_packed_apply("rt_b_vec_make", vec_make, [dn, nth(1, vals)], astk, mem)
        )
    ) if al_equal(__xar_k, "rt_b_vec_make") else (xaire_req_arity(
        1,
        "rt_b_list_to_vec",
        vals,
        xaire_ok_star_(
            (elems(xaire_flatten_apply_tail(nth(0, vals), dgen, mem, None)))(),
            (
                xaire_trap("bounds", "rt_b_list_to_vec: vector size out of range")
                if (xaire_list_len(elems) > 33554432)
                else (True, [xaire_wrap_arena(xaire_list_to_vec(elems), astk)])
            )
        )
    ) if al_equal(__xar_k, "rt_b_list_to_vec") else (xaire_req_arity(
        1,
        rname,
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                lambda vlen:
                    ((True, [vlen]) if (not (vlen is None)) else ((True, [al_len(dv)]) if (al_equal(rname, "rt_b_length") and stringp(dv)) else (xaire_rt_list_length(dv, dgen, mem, 0) if al_equal(rname, "rt_b_length") else xaire_trap("type", "rt_b_vec_len expects vec or struct"))))
            )(xaire_vec_len_val(dv, mem))
        )
    ) if al_equal(__xar_k, "rt_b_vec_len") or al_equal(__xar_k, "rt_b_length") else (xaire_req_arity(
        2,
        "rt_b_vec_ref",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(rv(xaire_vec_ref_val(dv, nth(1, vals), "rt_b_vec_ref", mem, astk))),
            (True, [rv])
        )
    ) if al_equal(__xar_k, "rt_b_vec_ref") else (xaire_req_arity(
        3,
        rname,
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (xaire_ok_star_(
                (idx(xaire_resolve_idx(nth(1, vals), al_len(dv), rname)))(),
                (True, [xaire_wrap_arena(vec_set(dv, idx, nth(2, vals)), astk)])
            ) if vecp(dv) else ((
                lambda fs:
                    xaire_ok_star_(
                        (idx(xaire_resolve_idx(nth(1, vals), xaire_list_len(fs), rname)))(),
                        (True, [xaire_wrap_arena(xaire_mk_struct(nth(1, dv), xaire_list_set(fs, idx, nth(2, vals))), astk)])
                    )
            )(nth(2, dv)) if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))) else ((
                lambda addr:
                    (
                        lambda vlen:
                            xaire_ok_star_(
                                (idx(xaire_resolve_idx(nth(1, vals), vlen, rname)))(),
                                (
                                    lambda nv:
                                        (True, [xaire_wrap_arena(vec_set(nv, idx, nth(2, vals)), astk)])
                                )(xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, 0, vlen, None)))
                            )
                    )(xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64")))
            )(nth(1, dv)) if (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and
                al_num_eq(nth(2, dv), 5) and
                al_equal(xaire_href_hdr_kind(nth(1, dv), mem), 104)) else xaire_trap("type", (rname + " expects vec or struct")))))
        )
    ) if al_equal(__xar_k, "rt_b_vec_set") or al_equal(__xar_k, "rt_fbip_vec_set") else (xaire_rt_vecx(rname, vals, st) if al_equal(__xar_k, "rt_b_vecx_append") or al_equal(__xar_k, "rt_b_vecx_push") or al_equal(__xar_k, "rt_b_vecx_sub") or al_equal(__xar_k, "rt_b_vecx_take") or al_equal(__xar_k, "rt_b_vecx_drop") or al_equal(__xar_k, "rt_b_vecx_tail") else (xaire_rt_string_eq_at(vals, dgen, mem) if al_equal(__xar_k, "rt_b_string_eq_at") else (xaire_rt_string_join(vals, dgen, mem, astk) if al_equal(__xar_k, "rt_b_string_join") else (xaire_req_arity(
        1,
        "rt_b_string_length",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                (True, [al_len(dv)])
                if stringp(dv)
                else xaire_trap("type", "rt_b_string_length expects string")
            )
        )
    ) if al_equal(__xar_k, "rt_b_string_length") else (xaire_rt_string_find(vals, dgen) if al_equal(__xar_k, "rt_b_string_find") else (xaire_req_arity(
        2,
        "rt_b_char_code_at",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                xaire_trap("type", "rt_b_char_code_at expects string")
                if (not stringp(dv))
                else xaire_ok_star_(
                    (idx(xaire_resolve_idx(nth(1, vals), al_len(dv), "rt_b_char_code_at")))(),
                    (True, [al_at(dv, idx)])
                )
            )
        )
    ) if al_equal(__xar_k, "rt_b_char_code_at") else (xaire_req_arity(
        2,
        "rt_b_string_ref",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                xaire_trap("type", "rt_b_string_ref expects string")
                if (not stringp(dv))
                else xaire_ok_star_(
                    (iv(xaire_req_fixnum(nth(1, vals), dgen, "rt_b_string_ref")))(idx(xaire_resolve_idx(iv, al_len(dv), "rt_b_string_ref"))),
                    (True, [xaire_wrap_arena(string_ref(dv, idx), astk)])
                )
            )
        )
    ) if al_equal(__xar_k, "rt_b_string_ref") else (xaire_req_arity(
        1,
        "rt_b_char_code",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                xaire_trap("type", "rt_b_char_code expects string")
                if (not stringp(dv))
                else (True, [(0 if al_num_eq(al_len(dv), 0) else char_code(dv))])
            )
        )
    ) if al_equal(__xar_k, "rt_b_char_code") else (xaire_req_arity(
        3,
        "rt_b_substring",
        vals,
        xaire_ok_star_(
            (ds(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                xaire_trap("type", "rt_b_substring expects string")
                if (not stringp(ds))
                else xaire_ok_star_(
                    (s0(xaire_req_fixnum(nth(1, vals), dgen, "rt_b_substring")))(e0(xaire_req_fixnum(nth(2, vals), dgen, "rt_b_substring"))),
                    (
                        lambda slen:
                            (
                                lambda si:
                                    (
                                        lambda ei:
                                            (True, [xaire_wrap_arena(("" if (ei <= si) else al_sub(ds, si, ei)), astk)])
                                    )(xaire_clamp_str_idx(e0, slen))
                            )(xaire_clamp_str_idx(s0, slen))
                    )(al_len(ds))
                )
            )
        )
    ) if al_equal(__xar_k, "rt_b_substring") else (xaire_req_arity(
        1,
        "rt_b_string_downcase",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                (True, [xaire_wrap_arena(string_downcase(dv), astk)])
                if stringp(dv)
                else xaire_trap("type", "rt_b_string_downcase expects string")
            )
        )
    ) if al_equal(__xar_k, "rt_b_string_downcase") else (xaire_req_arity(
        1,
        rname,
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (xaire_trap("type", "Expected string") if (not stringp(dv)) else ((True, [xaire_wrap_arena(bytes_ascii_upcase(dv), astk)]) if al_equal(rname, "rt_b_bytes_ascii_upcase") else (True, [xaire_wrap_arena(bytes_ascii_downcase(dv), astk)])))
        )
    ) if al_equal(__xar_k, "rt_b_bytes_ascii_upcase") or al_equal(__xar_k, "rt_b_bytes_ascii_downcase") else (xaire_req_arity(
        1,
        "rt_b_string_to_number",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                xaire_trap("type", "rt_b_string_to_number expects string")
                if (not stringp(dv))
                else (
                    lambda iv:
                        (True, [(iv if al_truthy(xaire_fixnum_p(iv)) else xaire_wrap_arena(iv, astk))])
                )(string_to_number(dv))
            )
        )
    ) if al_equal(__xar_k, "rt_b_string_to_number") else (xaire_req_arity(
        1,
        "rt_b_string_to_symbol",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                (True, [string_to_symbol(dv)])
                if stringp(dv)
                else xaire_trap("type", "rt_b_string_to_symbol expects string")
            )
        )
    ) if al_equal(__xar_k, "rt_b_string_to_symbol") else xaire_call_rt_conv(rname, vals, st))))))))))))))))))))))))))(rname))

# Runtime routines for symbol/int/f64 conversions, list `nth`/`reverse`, string append and map
# construction/length, falling through to `xaire-call-rt-map`.
# local
# !caps: !try
def xaire_call_rt_conv(rname: str, vals: XaaeAnyList, st: XaaeState):
    return xaire_with_rt_ctx((lambda __xar_k: (xaire_req_arity(
        1,
        "rt_b_sym",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            ((True, [dv]) if ((not (dv is None)) and symbolp(dv)) else ((True, [string_to_symbol(dv)]) if stringp(dv) else ((True, [string_to_symbol(slice_to_string(dv))]) if al_truthy(slicep(dv)) else xaire_trap("type", "rt_b_sym expects symbol, string, or slice"))))
        )
    ) if al_equal(__xar_k, "rt_b_sym") else (xaire_req_arity(
        1,
        "rt_b_int",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (xaire_trap("type", "rt_b_int expects number, f64, or string") if al_truthy(xaire_raw_p(dv)) else ((True, [(dv if al_truthy(xaire_fixnum_p(dv)) else xaire_wrap_arena(dv, astk))]) if (numberp(dv) and (not f64p(dv))) else ((
                lambda iv:
                    (True, [(iv if al_truthy(xaire_fixnum_p(iv)) else xaire_wrap_arena(iv, astk))])
            )(string_to_number(dv)) if stringp(dv) else (xaire_rt_f64_to_int(dv, astk) if f64p(dv) else xaire_trap("type", "rt_b_int expects number, f64, or string")))))
        )
    ) if al_equal(__xar_k, "rt_b_int") else (xaire_req_arity(
        1,
        "rt_b_f64",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (xaire_trap("type", "rt_b_f64 expects number or string") if al_truthy(xaire_raw_p(dv)) else ((True, [xaire_wrap_arena(dv, astk)]) if f64p(dv) else ((True, [xaire_wrap_arena(f64(dv), astk)]) if (numberp(dv) or stringp(dv)) else xaire_trap("type", "rt_b_f64 expects number or string"))))
        )
    ) if al_equal(__xar_k, "rt_b_f64") else (xaire_req_arity(
        1,
        "rt_b_f64_to_int",
        vals,
        xaire_ok_star_((fv(xaire_rt_unbox_f64(nth(0, vals), dgen, mem)))(), xaire_rt_f64_to_int(fv, astk))
    ) if al_equal(__xar_k, "rt_b_f64_to_int") else (xaire_req_arity(
        1,
        "rt_b_f64_to_str",
        vals,
        xaire_ok_star_(
            (dv(xaire_deref_live_href(nth(0, vals), dgen, agen)))(),
            (
                lambda okf, fv:
                    ((True, [xaire_wrap_arena(f64_to_str(fv), astk)]) if al_truthy(okf) else (xaire_trap("type", "Expected integer") if (al_truthy(xaire_tag_head_p(fv, sym("trap"))) and al_equal(nth(1, fv), "type")) else (None, fv)))
            )(*(xaire_rt_unbox_f64(dv, dgen, mem)))
        )
    ) if al_equal(__xar_k, "rt_b_f64_to_str") else (xaire_req_arity(
        1,
        "rt_f64_to_str_raw",
        vals,
        (
            lambda fv:
                (
                    (True, [xaire_wrap_arena(f64_to_str(fv), astk)])
                    if f64p(fv)
                    else xaire_trap("type", "rt_f64_to_str_raw expects f64")
                )
        )(xaire_unwrap_f64(nth(0, vals)))
    ) if al_equal(__xar_k, "rt_f64_to_str_raw") else (xaire_req_arity(
        2,
        "rt_b_nth",
        vals,
        xaire_ok_star_(
            (idx(xaire_req_fixnum(nth(0, vals), dgen, "rt_b_nth")))(),
            ((True, [None]) if (idx < 0) else xaire_rt_nth_loop(idx, nth(1, vals), dgen, mem))
        )
    ) if al_equal(__xar_k, "rt_b_nth") else (xaire_req_arity(
        1,
        "rt_b_reverse",
        vals,
        xaire_ok_star_(
            (revl(xaire_rt_reverse_loop(nth(0, vals), None, dgen, mem)))(),
            (True, [xaire_wrap_arena(revl, astk)])
        )
    ) if al_equal(__xar_k, "rt_b_reverse") else ((
        xaire_trap("arity", "rt_str_append2 expects 2 args")
        if (al_equal(rname, "rt_str_append2") and (not al_num_eq(xaire_list_len(vals), 2)))
        else xaire_ok_star_(
            (dvals(xaire_deref_list(vals, dgen, None)))(),
            (
                (True, [xaire_wrap_arena(bytes_concat(dvals), astk)])
                if al_truthy(xaire_all_strs_p(dvals))
                else xaire_trap("type", (rname + " expects strings"))
            )
        )
    ) if al_equal(__xar_k, "rt_str_append2") or al_equal(__xar_k, "rt_b_string_append") else (xaire_req_arity(0, "rt_b_make_map", vals, (True, [xaire_wrap_arena({}, astk)])) if al_equal(__xar_k, "rt_b_make_map") else (xaire_req_arity(
        1,
        "rt_b_map_len",
        vals,
        xaire_ok_star_(
            (dm(xaire_deref_live_href(nth(0, vals), dgen, agen)))(),
            ((True, [xaire_map_count(dm)]) if mapp(dm) else ((True, [xaire_unwrap_int(xaire_mem_load(mem, (nth(1, dm) + 8), "i64"))]) if (al_truthy(xaire_tag_head_p(dm, sym("xaire-href"))) and
                al_num_eq(nth(2, dm), 5) and
                al_equal(xaire_href_hdr_kind(nth(1, dm), mem), 168)) else xaire_trap("type", "Expected map")))
        )
    ) if al_equal(__xar_k, "rt_b_map_len") else xaire_call_rt_map(rname, vals, st)))))))))))))(rname))

# Runtime routines for map get/has/put, FBIP reverse, string ranges and `rt_b_put`, then the
# fixnum, packed-vector and byte-op fallbacks or an unknown-routine trap.
# local
# !caps: !try
def xaire_call_rt_map(rname: str, vals: XaaeAnyList, st: XaaeState):
    return xaire_with_rt_ctx((lambda __xar_k: (xaire_req_arity(0, "rt_w1d_hash_seed", vals, (True, [xaire_mk_i64(0)])) if al_equal(__xar_k, "rt_w1d_hash_seed") else (xaire_req_arity(
        2,
        rname,
        vals,
        xaire_ok_star_(
            (dm(xaire_deref_mem(nth(0, vals), dgen, mem)))(
                _err(xaire_check_no_dead_wl([nth(1, vals)], dgen, agen)),
                dk(xaire_deref_mem(nth(1, vals), dgen, mem))
            ),
            (
                (True, [xaire_map_get_key(dm, dk, mem)])
                if mapp(dm)
                else xaire_trap("type", (rname + " expects map"))
            )
        )
    ) if al_equal(__xar_k, "rt_b_map_get") or al_equal(__xar_k, "rt_b_map_get_sym_raw") or al_equal(__xar_k, "rt_b_map_get_raw") else (xaire_req_arity(
        2,
        rname,
        vals,
        xaire_ok_star_(
            (dm(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                xaire_trap("type", (rname + " expects map"))
                if (not mapp(dm))
                else xaire_ok_star_(
                    (_err(xaire_check_no_dead_wl([nth(1, vals)], dgen, agen)))(dk(xaire_deref_mem(nth(1, vals), dgen, mem))),
                    (True, [(True if (xaire_map_key(dk, mem) in dm) else None)])
                )
            )
        )
    ) if al_equal(__xar_k, "rt_b_map_has") or al_equal(__xar_k, "rt_b_map_has_sym_raw") or al_equal(__xar_k, "rt_b_map_has_raw") else (xaire_req_arity(
        3,
        rname,
        vals,
        xaire_ok_star_(
            (dm(xaire_deref_mem(nth(0, vals), dgen, mem)))(
                _err(xaire_check_no_dead_wl([nth(1, vals)], dgen, agen)),
                dk(xaire_deref_mem(nth(1, vals), dgen, mem))
            ),
            (
                (True, [xaire_wrap_arena(xaire_map_put_key(dm, dk, nth(2, vals), mem), astk)])
                if mapp(dm)
                else xaire_trap("type", (rname + " expects map"))
            )
        )
    ) if al_equal(__xar_k, "rt_b_map_put") or al_equal(__xar_k, "rt_fbip_map_put") else ((
        xaire_trap("arity", "rt_fbip_reverse expects 1 or 2 args")
        if ((xaire_list_len(vals) < 1) or (xaire_list_len(vals) > 2))
        else (
            lambda tail_2:
                xaire_ok_star_(
                    (revl(xaire_rev_append_deref(nth(0, vals), tail_2, dgen, mem)))(),
                    (True, [xaire_wrap_arena(revl, astk)])
                )
        )((nth(1, vals) if (xaire_list_len(vals) >= 2) else None))
    ) if al_equal(__xar_k, "rt_fbip_reverse") else (xaire_req_arity(
        3,
        rname,
        vals,
        xaire_ok_star_(
            (rinfo(xaire_check_str_range(nth(0, vals), nth(1, vals), nth(2, vals), dgen, rname)))(),
            (lambda __xar_k_2: ((True, [None]) if al_equal(__xar_k_2, "rt_slice_chk") else ((True, [xaire_wrap_arena(al_sub((nth(0, rinfo)), nth(1, rinfo), nth(2, rinfo)), astk)]) if al_equal(__xar_k_2, "rt_str_range_to_str") else (True, [string_to_symbol(al_sub((nth(0, rinfo)), nth(1, rinfo), nth(2, rinfo)))]))))(rname)
        )
    ) if al_equal(__xar_k, "rt_slice_chk") or al_equal(__xar_k, "rt_str_range_to_str") or al_equal(__xar_k, "rt_str_range_to_sym") else (xaire_req_arity(
        4,
        "rt_map_get_str_range",
        vals,
        xaire_ok_star_(
            (dm(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (
                xaire_trap("type", "rt_map_get_str_range expects map")
                if (not mapp(dm))
                else xaire_ok_star_(
                    (rinfo(xaire_check_str_range(nth(1, vals), nth(2, vals), nth(3, vals), dgen, rname)))(),
                    (True, [xaire_mkv_val(dm.get(al_sub((nth(0, rinfo)), nth(1, rinfo), nth(2, rinfo))))])
                )
            )
        )
    ) if al_equal(__xar_k, "rt_map_get_str_range") else (xaire_req_arity(
        4,
        "rt_str_range_eq",
        vals,
        xaire_ok_star_(
            (rinfo(xaire_check_str_range(nth(0, vals), nth(1, vals), nth(2, vals), dgen, rname)))(d4(xaire_deref(nth(3, vals), dgen))),
            (
                (
                    lambda s4:
                        (True, [(True if al_equal(al_sub((nth(0, rinfo)), nth(1, rinfo), nth(2, rinfo)), s4) else None)])
                )((slice_to_string(d4) if al_truthy(slicep(d4)) else d4))
                if (stringp(d4) or al_truthy(slicep(d4)))
                else (True, [None])
            )
        )
    ) if al_equal(__xar_k, "rt_str_range_eq") else (xaire_req_arity(
        3,
        "rt_b_put",
        vals,
        xaire_ok_star_(
            (coll(xaire_deref_mem(nth(0, vals), dgen, mem)))(),
            (xaire_ok_star_(
                (_err(xaire_check_no_dead_wl([nth(1, vals)], dgen, agen)))(dk(xaire_deref_mem(nth(1, vals), dgen, mem))),
                (True, [xaire_wrap_arena(xaire_map_put_key(coll, dk, nth(2, vals), mem), astk)])
            ) if mapp(coll) else (xaire_ok_star_(
                (idx(xaire_resolve_idx(nth(1, vals), al_len(coll), "rt_b_put")))(),
                (True, [xaire_wrap_arena(vec_set(coll, idx, nth(2, vals)), astk)])
            ) if vecp(coll) else (xaire_call_packed_rt(rname, cons(3, put), vals, st) if (isinstance(coll, list) or
                isinstance(coll, list) or
                isinstance(coll, list) or
                isinstance(coll, list) or
                isinstance(coll, list)) else xaire_trap("type", "rt_b_put expects map or vec"))))
        )
    ) if al_equal(__xar_k, "rt_b_put") else ((
        lambda op:
            (
                xaire_trap("user", ("unknown runtime routine: " + rname))
                if (op is None)
                else xaire_rt_fx(op, vals, dgen)
            )
    )(xaire_rt_fx_name(rname)) if al_truthy(string_eq_at(rname, 0, "rt_b_fx")) else (
        lambda pspec:
            (
                xaire_call_packed_rt(rname, pspec, vals, st)
                if (not (pspec is None))
                else (
                    lambda bspec:
                        (
                            xaire_trap("user", ("unknown runtime routine: " + rname))
                            if (bspec is None)
                            else xaire_call_byte_op(bspec, vals, st)
                        )
                )(xaire_byte_op(rname))
            )
    )(xaire_packed_rt_spec(rname)))))))))))))(rname))

# Checks that every element in a list is a host string for string concatenation routines.
def xaire_all_strs_p(xs: XaaeAnyList) -> bool:
    return xaire_list_every((lambda x: stringp(x)), xs)

# Dereferences every element of a list against `dead-gens`, trapping immediately on any dead arena object.
def xaire_deref_list(xs: XaaeAnyList, dead_gens: XaaeGenSet, acc: XaaeAnyList) -> tuple[bool, Any]:
    if (xs is None):
        return (True, reverse(acc))
    else:
        ok, dv = xaire_deref(head(xs), dead_gens)
        if (ok is None):
            return (None, dv)
        else:
            return xaire_deref_list(tail(xs), dead_gens, cons(dv, acc))

# Check integer index (raw i64 or val int) and support negative indexing
def xaire_resolve_idx(iv: Any, len_n: int, opname: str):
    idx = xaire_unwrap_strict_int(iv)
    if (idx is None):
        return (None, [sym("trap"), "type", (opname + ": index must be integer")])
    else:
        idx1 = ((len_n + idx) if (idx < 0) else idx)
        if ((idx1 < 0) or (idx1 >= len_n)):
            return (None, [
                sym("trap"),
                "bounds",
                (opname + ": index " + (str(idx) + (" out of bounds [0.." + (str(len_n) + ")"))))
            ])
        else:
            return (True, idx1)

# Evaluate generic AIR-H arithmetic with the same integer/f64 split as native code.
def xaire_eval_h_num_op(op: str, a: Any, b: Any, astk: XaaeArenaStack):
    if (f64p(a) and f64p(b) and (not al_equal(op, "h.mod"))):
        return (True, xaire_boxed_f64_binop(op, a, b, astk))
    elif ((not numberp(a)) or (not numberp(b))):
        return (None, [sym("trap"), "type", (op + ": expected integer operands")])
    elif al_equal(op, "h.add"):
        r = (a + b)
        return (True, (r if al_truthy(xaire_fixnum_p(r)) else xaire_wrap_arena(r, astk)))
    elif al_equal(op, "h.sub"):
        r = (a - b)
        return (True, (r if al_truthy(xaire_fixnum_p(r)) else xaire_wrap_arena(r, astk)))
    elif al_equal(op, "h.mul"):
        r = (a * b)
        return (True, (r if al_truthy(xaire_fixnum_p(r)) else xaire_wrap_arena(r, astk)))
    elif al_equal(op, "h.div"):
        if al_num_eq(b, 0):
            return (None, [sym("trap"), "div0", "h.div division by zero"])
        else:
            r = al_div(a, b)
            return (True, (r if al_truthy(xaire_fixnum_p(r)) else xaire_wrap_arena(r, astk)))
    elif al_equal(op, "h.mod"):
        if al_num_eq(b, 0):
            return (None, [sym("trap"), "div0", "h.mod division by zero"])
        else:
            r = (a % b)
            return (True, (r if al_truthy(xaire_fixnum_p(r)) else xaire_wrap_arena(r, astk)))
    else:
        return (None, [sym("trap"), "user", ("unknown h num op " + op)])

# Evaluates 61-bit wrapping fixnum arithmetic and bitwise/shift-mod-64 ops (`h.fx.*`), trapping on non-fixnums or div0.
def xaire_eval_h_fx_op(op: str, a: Any, b: Any):
    if ((not al_truthy(xaire_fixnum_p(a))) or (not al_truthy(xaire_fixnum_p(b)))):
        return (None, [sym("trap"), "type", (op + ": expected fixnum operands")])
    elif al_equal(op, "h.fx.add"):
        return (True, xaire_fx_wrap((a + b)))
    elif al_equal(op, "h.fx.sub"):
        return (True, xaire_fx_wrap((a - b)))
    elif al_equal(op, "h.fx.mul"):
        return (True, xaire_fx_wrap((a * b)))
    elif al_equal(op, "h.fx.div"):
        if al_num_eq(b, 0):
            return (None, [sym("trap"), "div0", "h.fx.div division by zero"])
        else:
            return (True, xaire_fx_wrap(al_div(a, b)))
    elif al_equal(op, "h.fx.mod"):
        if al_num_eq(b, 0):
            return (None, [sym("trap"), "div0", "h.fx.mod division by zero"])
        else:
            return (True, xaire_fx_wrap((a % b)))
    elif al_equal(op, "h.fx.and"):
        return (True, (a & b))
    elif al_equal(op, "h.fx.or"):
        return (True, (a | b))
    elif al_equal(op, "h.fx.xor"):
        return (True, (a ^ b))
    elif al_equal(op, "h.fx.shl"):
        return (True, al_wrap((a << ((b & 63) & 63))))
    elif al_equal(op, "h.fx.shr"):
        return (True, (a >> ((b & 63) & 63)))
    else:
        return (None, [sym("trap"), "user", ("unknown h.fx op " + op)])

# Evaluate AIR-H identity, deep equality, and fixnum or generic numeric comparisons.
def xaire_eval_h_cmp(op: str, a: Any, b: Any, dead_gens: XaaeGenSet, mem: XaaeMemMap):
    match op:
        case "h.eq" | "h.ne":
            same = (
                (al_bool(al_num_eq(nth(1, a), nth(1, b))) and al_bool(al_num_eq(nth(2, a), nth(2, b))))
                if (al_truthy(xaire_tag_head_p(a, sym("xaire-href"))) and
                    al_truthy(xaire_tag_head_p(b, sym("xaire-href"))))
                else al_eq(a, b)
            )
            return (True, xaire_mk_b1((same if al_equal(op, "h.eq") else al_bool((not al_truthy(same))))))
        case "h.equal":
            return xaire_ok_star_((eqr(xaire_deep_equal_wl([cons(a, b)], dead_gens, mem)))(), (True, xaire_mk_b1(eqr)))
        case "h.fx.eq" | "h.fx.lt" | "h.fx.le" | "h.fx.gt" | "h.fx.ge":
            if ((not al_truthy(xaire_fixnum_p(a))) or (not al_truthy(xaire_fixnum_p(b)))):
                return xaire_trap("type", (op + ": expected fixnum operands"))
            else:
                return (True, xaire_mk_b1((lambda __xar_k: (al_bool(al_num_eq(a, b)) if al_equal(__xar_k, "h.fx.eq") else (al_bool((a < b)) if al_equal(__xar_k, "h.fx.lt") else (al_bool((a <= b)) if al_equal(__xar_k, "h.fx.le") else (al_bool((a > b)) if al_equal(__xar_k, "h.fx.gt") else al_bool((a >= b)))))))(op)))
        case _:
            return xaire_ok_star_(
                (aa(xaire_deref_mem(a, dead_gens, mem)))(bb(xaire_deref_mem(b, dead_gens, mem))),
                ((True, xaire_mk_b1((lambda __xar_k: (al_bool(al_num_eq(aa, bb)) if al_equal(__xar_k, "h.num.eq") else (al_bool((aa < bb)) if al_equal(__xar_k, "h.lt") else (al_bool((aa <= bb)) if al_equal(__xar_k, "h.le") else (al_bool((aa > bb)) if al_equal(__xar_k, "h.gt") else (al_bool((aa >= bb)) if al_equal(__xar_k, "h.ge") else None))))))(op))) if (numberp(aa) and numberp(bb)) else ((True, xaire_mk_b1(xaire_boxed_f64_cmp(op, aa, bb))) if ((al_equal(op, "h.num.eq") or al_equal(op, "h.lt") or al_equal(op, "h.gt")) and
                    f64p(aa) and
                    f64p(bb)) else xaire_trap("type", (op + ": expected integer operands"))))
            )

# Evaluates width-masked AIR-L binary integer ops, including `l.sdiv`/`l.srem` INT64_MIN/-1
# edge cases, 128-bit high-half multiplies (`l.mulh`/`l.umulh`), and `l.rotr32`.
def xaire_eval_l_int2(op: str, a: Any, b: Any, w: int):
    wty = ("i64" if al_num_eq(w, 64) else ("i" + str(w)))
    match op:
        case "l.add":
            return (True, xaire_mk_int_typed((a + b), wty))
        case "l.sub":
            return (True, xaire_mk_int_typed((a - b), wty))
        case "l.mul":
            return (True, xaire_mk_int_typed((a * b), wty))
        case "l.and":
            return (True, xaire_mk_int_typed(xaire_u64_and(a, b), wty))
        case "l.or":
            return (True, xaire_mk_int_typed(xaire_u64_or(a, b), wty))
        case "l.xor":
            return (True, xaire_mk_int_typed(xaire_u64_xor(a, b), wty))
        case "l.shl":
            return (True, xaire_mk_i64(xaire_int_wrap((xaire_uwrap(a, w) * xaire_pow2((b % 64))), w)))
        case "l.shr":
            return (True, xaire_mk_i64(xaire_int_wrap(al_div(xaire_uwrap(a, w), xaire_pow2((b % 64))), w)))
        case "l.sar":
            return (True, xaire_mk_i64(xaire_int_wrap(al_div(xaire_int_wrap(a, w), xaire_pow2((b % 64))), w)))
        case "l.sdiv" | "l.srem":
            sa = xaire_int_wrap(a, w)
            sb = xaire_int_wrap(b, w)
            wmin = (0 - xaire_pow2((w - 1)))
            if al_num_eq(sb, 0):
                return xaire_trap("div0", (op + " division by zero"))
            elif (al_num_eq(sa, wmin) and al_num_eq(sb, -1)):
                return (True, xaire_mk_i64((wmin if al_equal(op, "l.sdiv") else 0)))
            else:
                return (True, xaire_mk_i64(xaire_int_wrap((xaire_trunc_div(sa, sb) if al_equal(op, "l.sdiv") else xaire_trunc_rem(sa, sb)), w)))
        case "l.udiv" | "l.urem":
            ua = xaire_uwrap(a, w)
            ub = xaire_uwrap(b, w)
            if al_num_eq(ub, 0):
                return xaire_trap("div0", (op + " division by zero"))
            else:
                return (True, xaire_mk_i64(xaire_int_wrap((al_div(ua, ub) if al_equal(op, "l.udiv") else (ua % ub)), w)))
        case "l.mulh":
            return (True, xaire_mk_i64(xaire_i64_wrap(al_div((xaire_i64_wrap(a) * xaire_i64_wrap(b)), xaire_u64_mod()))))
        case "l.umulh":
            return (True, xaire_mk_i64(xaire_i64_wrap(al_div((xaire_uwrap(a, 64) * xaire_uwrap(b, 64)), xaire_u64_mod()))))
        case "l.rotr32":
            return (True, xaire_mk_i64(xaire_rotr32(a, b, w)))
        case _:
            return xaire_trap("user", ("unknown l int2 op " + op))

# Maps a host boxed tag-5 value (vec, struct, map, f64, typed vecs, etc.) to its Alien heap header subtag byte.
def xaire_host_tag5_subtag(dv):
    if vecp(dv):
        return 104
    elif al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))):
        ki = xaire_kind_info(nth(1, dv))
        if (ki is None):
            return 104
        else:
            return nth(0, ki)
    elif mapp(dv):
        return 168
    elif f64p(dv):
        return 216
    elif al_truthy(slicep(dv)):
        return 200
    elif al_truthy(strbufp(dv)):
        return 208
    elif isinstance(dv, list):
        return 56
    elif isinstance(dv, list):
        return 88
    elif isinstance(dv, list):
        return 136
    elif isinstance(dv, list):
        return 184
    elif isinstance(dv, list):
        return 248
    elif al_truthy(pidp(dv)):
        return 72
    elif (al_truthy(futurep(dv)) or al_truthy(xaire_tag_head_p(dv, sym("xaire-fut")))):
        return 176
    else:
        return None

# Fast-path `l.load*` over host-represented boxed values (pairs, closures, f64, vecs, strings, maps, headers at -5).
def xaire_host_load_shortcut(op: str, mty: Any, base: Any, off: Any, dgen: XaaeGenSet):
    if (not (al_equal(op, "l.load") or al_equal(op, "l.load.imm") or al_equal(op, "l.load.vol"))):
        return (None, None)
    else:
        okd, dv = xaire_deref(base, dgen)
        if (okd is None):
            return (sym("err"), dv)
        elif (pairp(dv) and (not al_truthy(xaire_raw_p(dv))) and (not al_truthy(xaire_special_val_p(dv)))):
            if al_num_eq(off, 7):
                return (True, head(dv))
            elif al_num_eq(off, 15):
                return (True, tail(dv))
            else:
                return (None, None)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-clo"))):
            if ((off >= 36) and al_num_eq(((off - 36) % 8), 0)):
                idx = al_div((off - 36), 8)
                caps = nth(2, dv)
                if ((idx >= 0) and (idx < xaire_list_len(caps))):
                    return (True, nth(idx, caps))
                else:
                    return (None, None)
            else:
                return (None, None)
        elif (f64p(dv) and al_num_eq(off, 3)):
            return (True, xaire_mk_f64(dv))
        elif (vecp(dv) and al_num_eq(off, 3)):
            return (True, xaire_mk_i64(al_len(dv)))
        elif (vecp(dv) and (off >= 11) and al_num_eq(((off - 11) % 8), 0)):
            idx = al_div((off - 11), 8)
            if ((idx >= 0) and (idx < al_len(dv))):
                return (True, al_vec_ref(dv, idx))
            else:
                return (None, None)
        elif (isinstance(dv, list) and al_num_eq(off, 3)):
            return (True, xaire_mk_i64(al_len(dv)))
        elif (isinstance(dv, list) and
            al_equal(mty, "i64") and
            (off >= 11) and
            al_num_eq(((off - 11) % 8), 0)):
            idx = al_div((off - 11), 8)
            if ((idx >= 0) and (idx < al_len(dv))):
                return (True, xaire_mk_i64(al_vec_ref(dv, idx)))
            else:
                return (None, None)
        elif (isinstance(dv, list) and al_num_eq(off, 3)):
            return (True, xaire_mk_i64(al_len(dv)))
        elif (isinstance(dv, list) and
            al_equal(mty, "f64") and
            (off >= 11) and
            al_num_eq(((off - 11) % 8), 0)):
            idx = al_div((off - 11), 8)
            if ((idx >= 0) and (idx < al_len(dv))):
                return (True, xaire_mk_f64(al_vec_ref(dv, idx)))
            else:
                return (None, None)
        elif (isinstance(dv, list) and al_num_eq(off, 3)):
            return (True, xaire_mk_i64(al_len(dv)))
        elif (isinstance(dv, list) and al_num_eq(off, 3)):
            return (True, xaire_mk_i64(al_len(dv)))
        elif (isinstance(dv, list) and al_num_eq(off, 3)):
            return (True, xaire_mk_i64(al_len(dv)))
        elif (stringp(dv) and al_num_eq(off, 6)):
            return (True, xaire_mk_i64(al_len(dv)))
        elif (stringp(dv) and al_equal(mty, "i8") and (off >= 14)):
            idx = (off - 14)
            if ((idx >= 0) and (idx < al_len(dv))):
                return (True, xaire_mk_int_typed(al_at(dv, idx), "i8"))
            elif al_num_eq(idx, al_len(dv)):
                return (True, xaire_mk_int_typed(0, "i8"))
            else:
                return (None, None)
        elif (stringp(dv) and al_equal(mty, "i64") and (off >= 14) and ((off - 14) < al_len(dv))):
            return (True, xaire_mk_i64(xaire_str_word(dv, (off - 14), 0, 1, 0)))
        elif (stringp(dv) and (al_equal(mty, "i16") or al_equal(mty, "i32") or al_equal(mty, "i64"))):
            word = xaire_host_str_load(dv, (off + 2), xaire_type_bytes(mty), 0, 0)
            if (word is None):
                return (None, None)
            else:
                return (True, xaire_mk_int_typed(word, mty))
        elif (stringp(dv) and
            (al_equal(mty, "f64") or al_equal(mty, "f32")) and
            (off >= 14) and
            (((off - 14) + (8 if al_equal(mty, "f64") else 4)) <= al_len(dv))):
            return (True, xaire_mk_f64((bytes_f64_at(dv, (off - 14)) if al_equal(mty, "f64") else bytes_f32_at(dv, (off - 14)))))
        elif (mapp(dv) and al_num_eq(off, 3)):
            return (True, xaire_mk_i64(xaire_map_count(dv)))
        elif (mapp(dv) and al_num_eq(off, 11)):
            if al_num_eq(xaire_map_count(dv), 0):
                return (True, None)
            else:
                return (True, [sym("xaire-hamt-fallback")])
        elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-hamt-fallback"))) and al_num_eq(off, 3)):
            return (True, xaire_mk_i64(4294967296))
        elif ((al_eq(dv, True) or ((not (dv is None)) and symbolp(dv))) and
            al_equal(mty, "val") and
            al_num_eq(off, 5)):
            return (True, ("t" if al_eq(dv, True) else string_downcase(symbol_to_string(dv))))
        elif ((not (dv is None)) and symbolp(dv) and al_num_eq(off, 13)):
            return (True, xaire_mk_i64(0))
        elif al_num_eq(off, -5):
            st5 = xaire_host_tag5_subtag(dv)
            if (st5 is None):
                return (None, None)
            else:
                totb = ((16 + (al_len(dv) * 8)) if vecp(dv) else ((
                    (16 + (xaire_list_len(nth(2, dv)) * 8))
                    if al_equal(nth(1, dv), "vec")
                    else ((1 + xaire_list_len(nth(2, dv))) * 8)
                ) if al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))) else 16))
                return (True, xaire_mk_i64(((totb * 256) + st5)))
        else:
            return (None, None)

# Byte at object offset `o` of a host string's heap image (header word, length word, payload, NUL terminator), or nil
# outside the object.
# local
def xaire_host_str_byte(s: str, o: int):
    n = al_len(s)
    if ((o < 0) or (o > (16 + n))):
        return None
    elif (o < 8):
        return (al_div(((((n + 24) - ((n + 24) % 8)) * 256) + 16), xaire_pow2((8 * o))) % 256)
    elif (o < 16):
        return (al_div(n, xaire_pow2((8 * (o - 8)))) % 256)
    elif (o < (16 + n)):
        return al_at(s, (o - 16))
    else:
        return 0

# Little-endian `w`-byte word at object offset `o` of a host string's heap image (the unaligned word loads read the
# length word and payload), or nil when any byte lies outside the object.
# local
def xaire_host_str_load(s: str, o: int, w: int, k: int, acc: Any):
    if (k >= w):
        return acc
    else:
        b = xaire_host_str_byte(s, (o + k))
        if (b is None):
            return None
        else:
            return xaire_host_str_load(s, o, w, (k + 1), (acc + (b * xaire_pow2((8 * k)))))

# Fast-path indexed `l.loadx` over host vectors (scale 8, disp 11) and strings (i8 payload bytes; i16, i32 and i64
# words anywhere in the string object; f64 and f32 payload floats, f32 held widened like every interpreted f32).
def xaire_host_loadx_shortcut(base: Any, idx: Any, scale: Any, disp: Any, mty: Any, dgen: XaaeGenSet):
    okd, dv = xaire_deref(base, dgen)
    if (okd is None):
        return (sym("err"), dv)
    elif (vecp(dv) and
        al_equal(mty, "val") and
        al_num_eq(scale, 8) and
        al_num_eq(disp, 11) and
        (idx >= 0) and
        (idx < al_len(dv))):
        return (True, al_vec_ref(dv, idx))
    elif (isinstance(dv, list) and
        al_equal(mty, "i64") and
        al_num_eq(scale, 8) and
        al_num_eq(disp, 11) and
        (idx >= 0) and
        (idx < al_len(dv))):
        return (True, xaire_mk_i64(al_vec_ref(dv, idx)))
    elif (isinstance(dv, list) and
        al_equal(mty, "f64") and
        al_num_eq(scale, 8) and
        al_num_eq(disp, 11) and
        (idx >= 0) and
        (idx < al_len(dv))):
        return (True, xaire_mk_f64(al_vec_ref(dv, idx)))
    elif (stringp(dv) and
        al_equal(mty, "i8") and
        al_num_eq(scale, 1) and
        ((idx + (disp - 14)) >= 0) and
        ((idx + (disp - 14)) <= al_len(dv))):
        p = (idx + (disp - 14))
        return (True, xaire_mk_int_typed((al_at(dv, p) if (p < al_len(dv)) else 0), "i8"))
    elif (stringp(dv) and (al_equal(mty, "i16") or al_equal(mty, "i32") or al_equal(mty, "i64"))):
        word = xaire_host_str_load(dv, ((idx * scale) + (disp + 2)), xaire_type_bytes(mty), 0, 0)
        if (word is None):
            return (sym("err"), [sym("trap"), "bounds", ("l.loadx " + str(mty) + " outside the string object")])
        else:
            return (True, xaire_mk_int_typed(word, mty))
    elif (stringp(dv) and (al_equal(mty, "f64") or al_equal(mty, "f32"))):
        p = (((idx * scale) + disp) - 14)
        if ((p < 0) or ((p + (8 if al_equal(mty, "f64") else 4)) > al_len(dv))):
            return (sym("err"), [sym("trap"), "bounds", ("l.loadx " + str(mty) + " outside the string payload")])
        else:
            return (True, xaire_mk_f64((bytes_f64_at(dv, p) if al_equal(mty, "f64") else bytes_f32_at(dv, p))))
    else:
        return (None, None)

# Evaluates 64-bit overflow- and carry/borrow-flagging ops (`l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`, `l.add.c`, `l.sub.c`).
def xaire_eval_l_ovf(op: str, a: Any, b: Any):
    sa = xaire_i64_wrap(a)
    sb = xaire_i64_wrap(b)
    if al_equal(op, "l.add.ovf"):
        sum_2 = (sa + sb)
        res = xaire_i64_wrap(sum_2)
        return (True, [xaire_mk_i64(res), xaire_mk_b1(al_bool((not al_num_eq(sum_2, res))))])
    elif al_equal(op, "l.sub.ovf"):
        diff = (sa - sb)
        res = xaire_i64_wrap(diff)
        return (True, [xaire_mk_i64(res), xaire_mk_b1(al_bool((not al_num_eq(diff, res))))])
    elif al_equal(op, "l.mul.ovf"):
        prod = (sa * sb)
        res = xaire_i64_wrap(prod)
        return (True, [xaire_mk_i64(res), xaire_mk_b1(al_bool((not al_num_eq(prod, res))))])
    elif al_equal(op, "l.add.c"):
        ua = xaire_uwrap(a, 64)
        ub = xaire_uwrap(b, 64)
        usum = (ua + ub)
        carry = al_bool((usum >= xaire_u64_mod()))
        return (True, [xaire_mk_i64(xaire_i64_wrap(usum)), xaire_mk_b1(carry)])
    elif al_equal(op, "l.sub.c"):
        ua = xaire_uwrap(a, 64)
        ub = xaire_uwrap(b, 64)
        borrow = al_bool((ua < ub))
        return (True, [xaire_mk_i64(xaire_i64_wrap((ua - ub))), xaire_mk_b1(borrow)])
    else:
        return (None, [sym("trap"), "user", ("unknown ovf op " + op)])

# Evaluates signed and unsigned 64-bit AIR-L integer comparisons (`l.eq`..`l.uge`) returning a `b1`.
def xaire_eval_l_cmp(op: str, a: Any, b: Any):
    sa = xaire_i64_wrap(a)
    sb = xaire_i64_wrap(b)
    ua = xaire_uwrap(a, 64)
    ub = xaire_uwrap(b, 64)
    return xaire_mk_b1((al_bool(al_num_eq(ua, ub)) if al_equal(op, "l.eq") else (al_bool((not al_num_eq(ua, ub))) if al_equal(op, "l.ne") else (al_bool((sa < sb)) if al_equal(op, "l.lt") else (al_bool((sa <= sb)) if al_equal(op, "l.le") else (al_bool((sa > sb)) if al_equal(op, "l.gt") else (al_bool((sa >= sb)) if al_equal(op, "l.ge") else (al_bool((ua < ub)) if al_equal(op, "l.ult") else (al_bool((ua <= ub)) if al_equal(op, "l.ule") else (al_bool((ua > ub)) if al_equal(op, "l.ugt") else (al_bool((ua >= ub)) if al_equal(op, "l.uge") else None)))))))))))

# Evaluates AIR-L scalar IEEE-754 f64/f32 arithmetic, sqrt, exact FMA, and float/int conversions with INT64_MIN sentinel.
def xaire_eval_l_float(op: str, args: XaaeAnyList, d0ty: Any):
    is_f32 = al_equal(d0ty, "f32")
    match op:
        case "l.fadd" | "l.fsub" | "l.fmul" | "l.fdiv":
            return xaire_req_min_arity(
                2,
                op,
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(b(xaire_req_f64(nth(1, args), op))),
                    (
                        lambda r:
                            (True, xaire_mk_f64((xaire_round_f32(r) if al_truthy(is_f32) else r)))
                    )((lambda __xar_k: ((a + b) if al_equal(__xar_k, "l.fadd") else ((a - b) if al_equal(__xar_k, "l.fsub") else ((a * b) if al_equal(__xar_k, "l.fmul") else al_div(float(a), float(b))))))(op))
                )
            )
        case "l.fmin" | "l.fmax":
            return xaire_req_min_arity(
                2,
                op,
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(b(xaire_req_f64(nth(1, args), op))),
                    (True, xaire_mk_f64((a if al_truthy(xaire_fcmp(("olt" if al_equal(op, "l.fmin") else "ogt"), a, b)) else b)))
                )
            )
        case "l.fsqrt":
            return xaire_req_min_arity(
                1,
                "l.fsqrt",
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(),
                    (lambda r: (True, xaire_mk_f64((xaire_round_f32(r) if al_truthy(is_f32) else r))))(f64sqrt(a))
                )
            )
        case "l.ffloor" | "l.fceil" | "l.ftrunc":
            return xaire_req_min_arity(
                1,
                op,
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(),
                    (
                        lambda r:
                            (True, xaire_mk_f64(r))
                    )((lambda __xar_k: (al_f64_floor(a) if al_equal(__xar_k, "l.ffloor") else (al_f64_ceil(a) if al_equal(__xar_k, "l.fceil") else al_f64_trunc(a))))(op))
                )
            )
        case "l.fma":
            return xaire_req_min_arity(
                3,
                "l.fma",
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(
                        b(xaire_req_f64(nth(1, args), op)),
                        c(xaire_req_f64(nth(2, args), op))
                    ),
                    (True, xaire_mk_f64((xaire_f32_fma(a, b, c) if al_truthy(is_f32) else xaire_f64_fma(a, b, c))))
                )
            )
        case "l.fmsub":
            return xaire_req_min_arity(
                3,
                "l.fmsub",
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(
                        b(xaire_req_f64(nth(1, args), op)),
                        c(xaire_req_f64(nth(2, args), op))
                    ),
                    (
                        lambda nb:
                            (True, xaire_mk_f64((xaire_f32_fma(a, nb, c) if al_truthy(is_f32) else xaire_f64_fma(a, nb, c))))
                    )(xaire_f64_neg_bits(b))
                )
            )
        case "l.f16.widen":
            return xaire_req_min_arity(
                1,
                op,
                args,
                xaire_ok_star_(
                    (h(xaire_req_int(head(args), op)))(),
                    (True, xaire_mk_f64(xaire_bits32_to_f64(xaire_f16_widen_bits(xaire_uwrap(h, 16)))))
                )
            )
        case "l.f16.narrow":
            return xaire_req_min_arity(
                1,
                op,
                args,
                xaire_ok_star_(
                    (f(xaire_req_f64(head(args), op)))(),
                    (True, xaire_mk_i64(xaire_f16_narrow_bits(xaire_f64_to_bits32(f))))
                )
            )
        case "l.cvt.i64.f64":
            return xaire_req_min_arity(
                1,
                "l.cvt.i64.f64",
                args,
                xaire_ok_star_(
                    (a(xaire_req_f64(nth(0, args), op)))(),
                    (True, xaire_mk_i64(xaire_cvt_f64_to_i64(a)))
                )
            )
        case "l.cvt.f64.i64":
            return xaire_req_min_arity(
                1,
                "l.cvt.f64.i64",
                args,
                xaire_ok_star_((a(xaire_req_int(nth(0, args), op)))(), (True, xaire_mk_f64(f64(xaire_i64_wrap(a)))))
            )
        case "l.cvt.f32.f64":
            return xaire_req_min_arity(
                1,
                "l.cvt.f32.f64",
                args,
                xaire_ok_star_((a(xaire_req_f64(nth(0, args), op)))(), (True, xaire_mk_f64(xaire_round_f32(a))))
            )
        case "l.cvt.f64.f32":
            return xaire_req_min_arity(
                1,
                "l.cvt.f64.f32",
                args,
                xaire_ok_star_((a(xaire_req_f64(nth(0, args), op)))(), (True, xaire_mk_f64(a)))
            )
        case _:
            return xaire_trap("user", ("unknown float op " + op))

# SIMD helpers (float lanes stored as raw bits u64/u32)
# Decodes a raw binary32 or binary64 SIMD lane bit pattern into a host f64.
def xaire_simd_lane_to_f64(ety: str, bits: Any) -> float:
    if al_equal(ety, "f32"):
        return xaire_bits32_to_f64(bits)
    else:
        return xaire_bits_to_f64(bits)

# Encodes a host f64 into a raw binary32 or binary64 SIMD lane bit pattern.
def xaire_simd_f64_to_lane(ety: str, fv: float):
    if al_equal(ety, "f32"):
        return xaire_f64_to_bits32(fv)
    else:
        return xaire_f64_to_bits(fv)

# Computes single-lane SIMD addition with binary32/binary64 float rounding or width-masked integer wrap.
def xaire_simd_lane_add(ety: str, a: Any, b: Any):
    if (al_equal(ety, "f64") or al_equal(ety, "f32")):
        fa = xaire_simd_lane_to_f64(ety, a)
        fb = xaire_simd_lane_to_f64(ety, b)
        return xaire_simd_f64_to_lane(ety, (lambda r: (xaire_round_f32(r) if al_equal(ety, "f32") else r))((fa + fb)))
    else:
        return xaire_int_wrap((a + b), xaire_type_bits(ety))

# Computes single-lane SIMD subtraction with binary32/binary64 float rounding or width-masked integer wrap.
def xaire_simd_lane_sub(ety: str, a: Any, b: Any):
    if (al_equal(ety, "f64") or al_equal(ety, "f32")):
        fa = xaire_simd_lane_to_f64(ety, a)
        fb = xaire_simd_lane_to_f64(ety, b)
        return xaire_simd_f64_to_lane(ety, (lambda r: (xaire_round_f32(r) if al_equal(ety, "f32") else r))((fa - fb)))
    else:
        return xaire_int_wrap((a - b), xaire_type_bits(ety))

# Computes single-lane SIMD multiplication with binary32/binary64 float rounding or width-masked integer wrap.
def xaire_simd_lane_mul(ety: str, a: Any, b: Any):
    if (al_equal(ety, "f64") or al_equal(ety, "f32")):
        fa = xaire_simd_lane_to_f64(ety, a)
        fb = xaire_simd_lane_to_f64(ety, b)
        return xaire_simd_f64_to_lane(ety, (lambda r: (xaire_round_f32(r) if al_equal(ety, "f32") else r))((fa * fb)))
    else:
        return xaire_int_wrap((a * b), xaire_type_bits(ety))

# Computes single-lane SIMD fused multiply-add using exact single-rounding FMA for floats or wrapped int math.
def xaire_simd_lane_fma(ety: str, a: Any, b: Any, c: Any):
    if (al_equal(ety, "f64") or al_equal(ety, "f32")):
        fa = xaire_simd_lane_to_f64(ety, a)
        fb = xaire_simd_lane_to_f64(ety, b)
        fc = xaire_simd_lane_to_f64(ety, c)
        return xaire_simd_f64_to_lane(ety, (xaire_f32_fma(fa, fb, fc) if al_equal(ety, "f32") else xaire_f64_fma(fa, fb, fc)))
    else:
        return xaire_int_wrap(((a * b) + c), xaire_type_bits(ety))

# Computes single-lane SIMD equality mask (all-ones bitmask on equal non-NaN lanes, 0 otherwise).
def xaire_simd_lane_cmpeq(ety: str, a: Any, b: Any):
    if (al_equal(ety, "f64") or al_equal(ety, "f32")):
        fa = xaire_simd_lane_to_f64(ety, a)
        fb = xaire_simd_lane_to_f64(ety, b)
        eqp = (al_bool(al_num_eq(fa, fa)) and (al_bool(al_num_eq(fb, fb)) and al_bool(al_num_eq(fa, fb))))
        if al_truthy(eqp):
            if al_equal(ety, "f32"):
                return 4294967295
            else:
                return 18446744073709551615
        else:
            return 0
    elif al_num_eq(a, b):
        return -1
    else:
        return 0

# Computes single-lane SIMD signed greater-than mask (all-ones bitmask on ordered a > b, 0 otherwise).
def xaire_simd_lane_cmpgt(ety: str, a: Any, b: Any):
    if (al_equal(ety, "f64") or al_equal(ety, "f32")):
        fa = xaire_simd_lane_to_f64(ety, a)
        fb = xaire_simd_lane_to_f64(ety, b)
        gtp = (al_bool(al_num_eq(fa, fa)) and (al_bool(al_num_eq(fb, fb)) and al_bool((fa > fb))))
        if al_truthy(gtp):
            if al_equal(ety, "f32"):
                return 4294967295
            else:
                return 18446744073709551615
        else:
            return 0
    elif (a > b):
        return -1
    else:
        return 0

# Computes single-lane SIMD min (`min-p = t`: a < b ? a : b) or max (`min-p = nil`: a > b ? a : b), matching SSE min/max.
def xaire_simd_lane_minmax(ety: str, a: Any, b: Any, min_p: bool):
    if (al_equal(ety, "f64") or al_equal(ety, "f32")):
        fa = xaire_simd_lane_to_f64(ety, a)
        fb = xaire_simd_lane_to_f64(ety, b)
        take_a = (
            (
                (al_bool((fa < fb)) if al_truthy(min_p) else al_bool((fa > fb)))
                if al_num_eq(fb, fb)
                else None
            )
            if al_num_eq(fa, fa)
            else None
        )
        if al_truthy(take_a):
            return a
        else:
            return b
    elif al_truthy(min_p):
        if (a < b):
            return a
        else:
            return b
    else:
        if (a > b):
            return a
        else:
            return b

# Applies a binary lane op (`v.add`, `v.mul`, `v.min`, `v.max`, `v.cmpeq`, `v.cmpgt`) pairwise across two SIMD lane lists.
def xaire_simd_map2(op: str, ety: str, xs: XaaeAnyList, ys: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList:
    if ((xs is None) or (ys is None)):
        return reverse(acc)
    else:
        a = head(xs)
        b = head(ys)
        r = (xaire_simd_lane_add(ety, a, b) if al_equal(op, "v.add") else (xaire_simd_lane_sub(ety, a, b) if al_equal(op, "v.sub") else (xaire_simd_lane_mul(ety, a, b) if al_equal(op, "v.mul") else (xaire_simd_lane_minmax(ety, a, b, True) if al_equal(op, "v.min") else (xaire_simd_lane_minmax(ety, a, b, None) if al_equal(op, "v.max") else (xaire_simd_lane_cmpgt(ety, a, b) if al_equal(op, "v.cmpgt") else xaire_simd_lane_cmpeq(ety, a, b)))))))
        return xaire_simd_map2(op, ety, tail(xs), tail(ys), cons(r, acc))

# Lane-wise `v.div` (xs[i] / ys[i]) or `v.sqrt` (sqrt of xs[i]) over f64 bit-pattern lanes, with the host IEEE-754
# `f64/` and `f64sqrt` that scalar `l.fdiv` / `l.fsqrt` use (so every lane is bit-identical to the scalar op).
def xaire_simd_fdiv_sqrt_loop(op: str, xs: XaaeAnyList, ys: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList:
    if ((xs is None) or (ys is None)):
        return reverse(acc)
    else:
        a = xaire_simd_lane_to_f64("f64", head(xs))
        r = (
            al_div(float(a), float(xaire_simd_lane_to_f64("f64", head(ys))))
            if al_equal(op, "v.div")
            else f64sqrt(a)
        )
        return xaire_simd_fdiv_sqrt_loop(op, tail(xs), tail(ys), cons(xaire_simd_f64_to_lane("f64", r), acc))

# Applies bitwise `v.or`/`v.and`/`v.xor` lane-wise on integer or raw float bit patterns.
def xaire_simd_bit_loop(op, ety, xs, ys, acc):
    if ((xs is None) or (ys is None)):
        return reverse(acc)
    else:
        k = (0 if al_equal(op, "v.and") else (1 if al_equal(op, "v.or") else 2))
        r = (
            xaire_u64_binop(head(xs), head(ys), k)
            if (al_equal(ety, "f64") or al_equal(ety, "f32"))
            else (
                lambda w:
                    xaire_int_wrap(xaire_u64_binop(xaire_uwrap(head(xs), w), xaire_uwrap(head(ys), w), k), w)
            )(xaire_type_bits(ety))
        )
        return xaire_simd_bit_loop(op, ety, tail(xs), tail(ys), cons(r, acc))

# Widens the n low lanes for `v.widen`: f32 bit patterns to f64 bit patterns, i32 lanes (already sign-wrapped) to i64.
def xaire_simd_widen_loop(sety, dety, xs, n, acc):
    if ((n <= 0) or (xs is None)):
        return reverse(acc)
    else:
        return xaire_simd_widen_loop(sety, dety, tail(xs), (n - 1), cons(
            (
                xaire_simd_f64_to_lane("f64", xaire_simd_lane_to_f64(sety, head(xs)))
                if al_equal(dety, "f64")
                else head(xs)
            ),
            acc
        ))

# Drops the first k lanes of a lane list.
def xaire_simd_drop(xs, k):
    if ((k <= 0) or (xs is None)):
        return xs
    else:
        return xaire_simd_drop(tail(xs), (k - 1))

# Takes the first n lanes of a lane list.
def xaire_simd_take(xs, n, acc):
    if ((n <= 0) or (xs is None)):
        return reverse(acc)
    else:
        return xaire_simd_take(tail(xs), (n - 1), cons(head(xs), acc))

# Applies `xaire-simd-lane-fma` element-wise across three SIMD lane lists for `v.fma`.
def xaire_simd_map3(ety: str, xs: XaaeAnyList, ys: XaaeAnyList, zs: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList:
    if ((xs is None) or (ys is None) or (zs is None)):
        return reverse(acc)
    else:
        return xaire_simd_map3(ety, tail(xs), tail(ys), tail(zs), cons(xaire_simd_lane_fma(ety, head(xs), head(ys), head(zs)), acc))

# Builds a lane list of length n filled with a single broadcast scalar value.
def xaire_simd_bcast_loop[A](n: int, v: A, acc: list[A]) -> list[A]:
    if (n <= 0):
        return acc
    else:
        return xaire_simd_bcast_loop((n - 1), v, cons(v, acc))

# Loads n contiguous little-endian SIMD lanes from virtual memory (keeping float lanes as raw bits).
def xaire_simd_load_loop(mem: XaaeMemMap, addr: Any, ety: str, eb: int, i: int, n: int, acc: XaaeAnyList) -> XaaeAnyList:
    if (i >= n):
        return reverse(acc)
    else:
        raw = (xaire_read_bytes_le_loop(mem, (addr + (i * eb)), 0, 8, 0) if al_equal(ety, "f64") else (xaire_read_bytes_le_loop(mem, (addr + (i * eb)), 0, 4, 0) if al_equal(ety, "f32") else xaire_unwrap_int(xaire_mem_load(mem, (addr + (i * eb)), ety))))
        return xaire_simd_load_loop(mem, addr, ety, eb, al_wrap((i + 1)), n, cons(raw, acc))

# Stores SIMD lane values contiguously into virtual memory in little-endian element order.
def xaire_simd_store_loop(mem: XaaeMemMap, addr: Any, ety: str, eb: int, elems: XaaeAnyList, i: int) -> XaaeMemMap:
    if (elems is None):
        return mem
    else:
        nm = (xaire_write_bytes_le_loop(mem, (addr + (i * eb)), head(elems), 0, 8) if al_equal(ety, "f64") else (xaire_write_bytes_le_loop(mem, (addr + (i * eb)), head(elems), 0, 4) if al_equal(ety, "f32") else xaire_mem_store(mem, (addr + (i * eb)), ety, xaire_mk_i64(head(elems)))))
        return xaire_simd_store_loop(nm, addr, ety, eb, tail(elems), al_wrap((i + 1)))

# Packs the sign/MSB bit of each SIMD lane into an integer bitmask for `v.movemask`.
def xaire_simd_movemask_loop(ety: str, elems: XaaeAnyList, bit: Any, acc: Any):
    if (elems is None):
        return acc
    else:
        el = head(elems)
        msb = (al_bool((xaire_uwrap(el, 64) >= xaire_i64_half())) if al_equal(ety, "f64") else (al_bool((xaire_uwrap(el, 32) >= 2147483648)) if al_equal(ety, "f32") else al_bool((xaire_int_wrap(el, xaire_type_bits(ety)) < 0))))
        return xaire_simd_movemask_loop(ety, tail(elems), (bit * 2), ((acc + bit) if al_truthy(msb) else acc))

# Verifies that a SIMD vector value matches an optional explicit `(vec ETY LANES)` type operand.
def xaire_simd_vec_matches_mty_p(v0: XaaeAnyList, mty: Any) -> bool:
    return (
        al_bool((mty is None)) or
        (
            pairp(mty) and
            (
                al_eq(head(mty), sym("vec")) and
                (
                    al_equal(nth(1, mty), nth(1, v0)) and
                    al_bool(al_num_eq(nth(2, mty), xaire_list_len(nth(2, v0))))
                )
            )
        )
    )

# Checks whether a horizontal `v.reduce` reduction operator is valid for integer or float lanes.
def xaire_simd_reduce_op_ok_p(rop: str, is_fl: bool) -> bool:
    if (al_equal(rop, "add") or al_equal(rop, "mul") or al_equal(rop, "min") or al_equal(rop, "max")):
        return True
    elif (al_equal(rop, "and") or al_equal(rop, "or") or al_equal(rop, "xor")):
        return al_bool((not al_truthy(is_fl)))
    else:
        return None

# Horizontally reduces SIMD lanes via add, mul, min, max, and, or, or xor for `v.reduce`.
# Float add/mul accumulate in f64 (one final f32 rounding in the caller), and float min/max propagate NaN from any lane.
def xaire_simd_reduce_loop(rop: str, ety: str, elems: XaaeAnyList, acc: Any):
    if (elems is None):
        return acc
    else:
        raw = head(elems)
        is_fl = (al_equal(ety, "f64") or al_equal(ety, "f32"))
        x = (xaire_simd_lane_to_f64(ety, raw) if al_truthy(is_fl) else raw)
        nxt = (((acc * x) if al_truthy(is_fl) else xaire_int_wrap((acc * x), xaire_type_bits(ety))) if al_equal(rop, "mul") else (((acc if (not al_num_eq(acc, acc)) else (x if (not al_num_eq(x, x)) else (x if (x < acc) else acc))) if al_truthy(is_fl) else (x if (x < acc) else acc)) if al_equal(rop, "min") else (((acc if (not al_num_eq(acc, acc)) else (x if (not al_num_eq(x, x)) else (x if (x > acc) else acc))) if al_truthy(is_fl) else (x if (x > acc) else acc)) if al_equal(rop, "max") else (xaire_int_wrap(xaire_u64_and(acc, x), xaire_type_bits(ety)) if al_equal(rop, "and") else (xaire_int_wrap(xaire_u64_or(acc, x), xaire_type_bits(ety)) if al_equal(rop, "or") else (xaire_int_wrap(xaire_u64_xor(acc, x), xaire_type_bits(ety)) if al_equal(rop, "xor") else ((acc + x) if al_truthy(is_fl) else xaire_int_wrap((acc + x), xaire_type_bits(ety)))))))))
        return xaire_simd_reduce_loop(rop, ety, tail(elems), nxt)

# Models baseline x86-64 ISA capabilities reported by `l.cpu.has` (avx2, fma, the vectorizer's `avx2-fma` select, sse2,
# sse4.2, lzcnt, tzcnt, popcnt, bmi1/2).
def xaire_cpu_has_p(feat: str) -> bool:
    f = string_downcase(feat)
    return (
        al_equal(f, "avx2") or
        (
            al_equal(f, "fma") or
            (
                al_equal(f, "avx2-fma") or
                (
                    al_equal(f, "sse2") or
                    (
                        al_equal(f, "sse4.2") or
                        (
                            al_equal(f, "lzcnt") or
                            (
                                al_equal(f, "tzcnt") or
                                (al_equal(f, "popcnt") or (al_equal(f, "bmi1") or al_equal(f, "bmi2")))
                            )
                        )
                    )
                )
            )
        )
    )

# Separates an optional leading `imm-type` operand from the remaining instruction operands.
def xaire_extract_mty_and_rest(args: XaaeAnyList, default_ty: Any) -> tuple[Any, XaaeAnyList]:
    if (pairp(args) and al_eq(head(head(args)), sym("imm-type"))):
        return cons(nth(1, head(args)), tail(args))
    else:
        return cons(default_ty, args)

# Performs width- and representation-exact equality comparison for atomic `l.cas` (bitwise for floats, width-masked for ints).
def xaire_cas_eq_p(mty: Any, cur: Any, expv: Any) -> bool:
    if al_equal(mty, "val"):
        if (al_truthy(xaire_tag_head_p(cur, sym("xaire-href"))) and
            al_truthy(xaire_tag_head_p(expv, sym("xaire-href")))):
            return (
                al_bool(al_num_eq(nth(1, cur), nth(1, expv))) and
                al_bool(al_num_eq(nth(2, cur), nth(2, expv)))
            )
        else:
            return al_eq(cur, expv)
    elif al_equal(mty, "f64"):
        fc = xaire_unwrap_f64(cur)
        fe = xaire_unwrap_f64(expv)
        return (f64p(fc) and (f64p(fe) and al_bool(al_num_eq(xaire_f64_to_bits(fc), xaire_f64_to_bits(fe)))))
    elif al_equal(mty, "f32"):
        fc = xaire_unwrap_f64(cur)
        fe = xaire_unwrap_f64(expv)
        return (
            f64p(fc) and
            (f64p(fe) and al_bool(al_num_eq(xaire_f64_to_bits32(fc), xaire_f64_to_bits32(fe))))
        )
    elif al_equal(mty, "b1"):
        return al_equal(xaire_b1_true_p(cur), xaire_b1_true_p(expv))
    else:
        w = xaire_type_bits(mty)
        ic = xaire_unwrap_int(cur)
        ie = xaire_unwrap_int(expv)
        return (numberp(ic) and (numberp(ie) and al_bool(al_num_eq(xaire_uwrap(ic, w), xaire_uwrap(ie, w)))))

# Binds instruction result values `rvals` to `dsts`, checks facts, and advances the interpreter PC by 1.
# local
def xaire_finish_vals(st: XaaeState, dsts: XaaeAnyList, rvals: XaaeAnyList, facts: XaaeAnyList):
    fn = xaire_st_fn(st)
    return xaire_ok_star_(
        (nenv(
            xaire_bind_dsts_loop(
                dsts,
                rvals,
                xaire_st_env(st),
                facts,
                xaire_st_chkf(st),
                xaire_st_dgen(st),
                xaire_st_mem(st),
                al_at(fn, 1)
            )
        ))(),
        (True, xaire_st_with_pc(st, fn, xaire_st_blk(st), al_wrap((xaire_st_pc(st) + 1)), nenv))
    )

# Binds a single instruction result value `res` to `dsts`, checks facts, and advances the interpreter PC by 1.
# local
def xaire_finish1(st: XaaeState, dsts: XaaeAnyList, res: Any, facts: XaaeAnyList):
    return xaire_finish_vals(st, dsts, [res], facts)

# Binds instruction results against updated memory `nm` and commits the new memory/heap/TC/fuel state.
# local
def xaire_finish_mem(st: XaaeState, dsts: XaaeAnyList, rvals: XaaeAnyList, facts: XaaeAnyList, agen: XaaeIntMap, nm: XaaeMemMap, hp: int, tc: XaaeMemMap, fcost: int, asize: XaaeIntMap):
    fn = xaire_st_fn(st)
    return xaire_ok_star_(
        (nenv(
            xaire_bind_dsts_loop(
                dsts,
                rvals,
                xaire_st_env(st),
                facts,
                xaire_st_chkf(st),
                xaire_st_dgen(st),
                nm,
                al_at(fn, 1)
            )
        ))(),
        (True, xaire_st_with_mem(st, al_wrap((xaire_st_pc(st) + 1)), nenv, agen, nm, hp, tc, fcost, asize))
    )

# Resolves a base pointer and byte offset into a live effective address, optionally enforcing atomic alignment `align-w`.
# local
def xaire_resolve_mem_addr(base_v: Any, off_v: Any, op: str, dgen: XaaeGenSet, agen: XaaeIntMap, align_w: Any):
    return xaire_ok_star_(
        (baddr(xaire_base_addr(base_v, dgen, agen)))(
            off(xaire_req_int(off_v, op)),
            eff(xaire_check_addr_live((baddr + off), dgen, agen))
        ),
        (
            xaire_trap("bounds", (op + ": unaligned atomic access"))
            if (al_truthy(align_w) and (not al_num_eq((eff % align_w), 0)))
            else (True, eff)
        )
    )

# Binds the operands, destination type and interpreter state fields shared by the AIR-L memory
# handlers `xaire-eval-l-mem` and `xaire-eval-l-mem-atomic` (expects `inst` and `st` in scope).
# macro
def xaire_with_lmem_ctx(*body):
    return [sym("let*"), [[sym("op"), [sym("nth"), 2, sym("inst")]], [sym("args"), [sym("nth"), 3, sym("inst")]], [sym("dsts"), [sym("nth"), 1, sym("inst")]], [sym("facts"), [sym("nth"), 4, sym("inst")]], [sym("d0ty"), [sym("if"), [sym("pairp"), sym("dsts")], [sym("nth"), 1, [sym("car"), sym("dsts")]], "i64"]], [sym("fn"), [sym("xaire-st-fn"), sym("st")]], [sym("pc"), [sym("xaire-st-pc"), sym("st")]], [sym("env"), [sym("xaire-st-env"), sym("st")]], [sym("vt"), [sym("at"), sym("fn"), 6]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("agen"), [sym("xaire-st-agen"), sym("st")]], [sym("asize"), [sym("xaire-st-asize"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]], [sym("hp"), [sym("xaire-st-hp"), sym("st")]], [sym("tc"), [sym("xaire-st-tc"), sym("st")]], [sym("mdata"), [sym("xaire-st-data"), sym("st")]]], *body]

# Executes AIR-L heap allocation, tagging, `l.addr` and plain/atomic loads and stores (incl. indexed),
# delegating atomics, memcpy/memset and TC slot ops to `xaire-eval-l-mem-atomic`.
def xaire_eval_l_mem(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_lmem_ctx((lambda __xar_k: ((
        lambda need:
            (
                xaire_trap("arity", (op + " missing args"))
                if (xaire_list_len(args) < need)
                else xaire_ok_star_(
                    (vals(xaire_eval_ops(args, env, mdata, vt)))(
                        sz(xaire_req_int(nth(0, vals), op)),
                        hdr(xaire_req_int(nth(1, vals), op))
                    ),
                    (
                        xaire_trap("bounds", "l.alloc negative size")
                        if (sz < 0)
                        else (
                            lambda asz:
                                (
                                    lambda fcost:
                                        (
                                            xaire_trap("fuel", (op + " fuel limit exhausted"))
                                            if ((xaire_st_fuel(st) - fcost) < 0)
                                            else (
                                                lambda base:
                                                    (
                                                        lambda m1:
                                                            (
                                                                lambda m2:
                                                                    (
                                                                        lambda agen1:
                                                                            xaire_finish_mem(st, dsts, [xaire_mk_ptr(base)], facts, agen1, m2, (hp + asz), tc, fcost, map_put(asize, base, asz))
                                                                    )((
                                                                            agen
                                                                            if (xaire_st_astk(st) is None)
                                                                            else xaire_record_alloc_gen(agen, base, 0, asz, head(head(xaire_st_astk(st))))
                                                                        ))
                                                            )((xaire_alloc_fill_loop(m1, base, 8, asz, nth(2, vals)) if al_equal(op, "l.alloc.fill") else m1))
                                                    )(xaire_mem_store(mem, base, "i64", xaire_mk_i64(hdr)))
                                            )(hp)
                                        )
                                )(((1 + al_div(asz, 8)) if al_equal(op, "l.alloc.fill") else 1))
                        )((lambda a: (8 if (a < 8) else a))((al_div((sz + 7), 8) * 8)))
                    )
                )
            )
    )((3 if al_equal(op, "l.alloc.fill") else 2)) if al_equal(__xar_k, "l.alloc") or al_equal(__xar_k, "l.alloc.fill") else (xaire_req_min_arity(
        2,
        "l.tag",
        args,
        xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(addr(xaire_base_addr(nth(0, vals), dgen, agen))),
            (
                lambda tg:
                    (
                        xaire_trap("bounds", "l.tag invalid tag")
                        if ((tg is None) or (tg < 0) or (tg > 7))
                        else xaire_finish1(st, dsts, xaire_mk_href(addr, tg), facts)
                    )
            )(xaire_unwrap_int(nth(1, vals)))
        )
    ) if al_equal(__xar_k, "l.tag") else (xaire_req_min_arity(
        1,
        "l.addr",
        args,
        xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(dv(xaire_deref(nth(0, vals), dgen))),
            (
                lambda addr:
                    xaire_finish1(st, dsts, xaire_mk_ptr(addr), facts)
            )((nth(1, dv) if al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) else ((lambda p: (p - (p % 8)))(nth(1, dv)) if al_truthy(xaire_tag_head_p(dv, sym("xaire-ptr"))) else (0 if (dv is None) else (xaire_uwrap((dv * 8), 64) if al_truthy(xaire_fixnum_p(dv)) else 0)))))
        )
    ) if al_equal(__xar_k, "l.addr") else ((
        lambda mr:
            (
                lambda mty:
                    (
                        lambda rem:
                            (
                                xaire_trap("arity", (op + " expects base and off"))
                                if (xaire_list_len(rem) < 2)
                                else xaire_ok_star_(
                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(off(xaire_req_int(nth(1, vals), op))),
                                    (
                                        lambda okh, hres:
                                            ((None, hres) if al_eq(okh, sym("err")) else (xaire_finish1(st, dsts, hres, facts) if (not (okh is None)) else (
                                                lambda is_atom:
                                                    xaire_ok_star_(
                                                        (baddr(xaire_base_addr(nth(0, vals), dgen, agen)))(eff(xaire_check_addr_live((baddr + off), dgen, agen))),
                                                        (
                                                            xaire_trap("bounds", (op + ": unaligned atomic access"))
                                                            if (al_truthy(is_atom) and (not al_num_eq((eff % xaire_type_bytes(mty)), 0)))
                                                            else xaire_finish1(st, dsts, xaire_mem_load(mem, eff, mty), facts)
                                                        )
                                                    )
                                            )((al_equal(op, "l.load.acq") or al_equal(op, "l.load.sc")))))
                                    )(*(xaire_host_load_shortcut(op, mty, nth(0, vals), off, dgen)))
                                )
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "l.load") or al_equal(__xar_k, "l.load.imm") or al_equal(__xar_k, "l.load.vol") or al_equal(__xar_k, "l.load.acq") or al_equal(__xar_k, "l.load.sc") else ((
        lambda mr:
            (
                lambda mty0:
                    (
                        lambda rem:
                            (
                                xaire_trap("arity", (op + " expects base, off, val"))
                                if (xaire_list_len(rem) < 3)
                                else xaire_ok_star_(
                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                                    (
                                        lambda mty:
                                            (
                                                lambda align_w:
                                                    xaire_ok_star_(
                                                        (eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, align_w)))(nm(xaire_mem_store_safe(mem, eff, mty, nth(2, vals), op))),
                                                        (True, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, nm, hp, tc, 1, asize))
                                                    )
                                            )((xaire_type_bytes(mty) if (al_equal(op, "l.store.rel") or al_equal(op, "l.store.sc")) else None))
                                    )((xaire_op_val_type(nth(2, rem), vt) if (mty0 is None) else mty0))
                                )
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, ("val" if al_equal(op, "l.store.wb") else None))) if al_equal(__xar_k, "l.store") or al_equal(__xar_k, "l.store.vol") or al_equal(__xar_k, "l.store.rel") or al_equal(__xar_k, "l.store.sc") or al_equal(__xar_k, "l.store.wb") else ((
        lambda mr:
            (
                lambda mty:
                    (
                        lambda rem:
                            (
                                xaire_trap("arity", "l.loadx expects base and idx")
                                if (xaire_list_len(rem) < 2)
                                else xaire_ok_star_(
                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(idx(xaire_req_int(nth(1, vals), op))),
                                    (
                                        lambda scale, disp:
                                            (
                                                xaire_trap("type", "l.loadx scale/disp must be integer")
                                                if ((scale is None) or (disp is None))
                                                else (
                                                    lambda okh, hres:
                                                        ((None, hres) if al_eq(okh, sym("err")) else (xaire_finish1(st, dsts, hres, facts) if (not (okh is None)) else xaire_ok_star_(
                                                            (baddr(xaire_base_addr(nth(0, vals), dgen, agen)))(eff(xaire_check_addr_live((baddr + ((idx * scale) + disp)), dgen, agen))),
                                                            xaire_finish1(st, dsts, xaire_mem_load(mem, eff, mty), facts)
                                                        )))
                                                )(*(xaire_host_loadx_shortcut(nth(0, vals), idx, scale, disp, mty, dgen)))
                                            )
                                    )((xaire_unwrap_int(nth(2, vals)) if (xaire_list_len(vals) >= 3) else 8), (xaire_unwrap_int(nth(3, vals)) if (xaire_list_len(vals) >= 4) else 0))
                                )
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "l.loadx") else ((
        lambda mr:
            (
                lambda mty0:
                    (
                        lambda rem:
                            (
                                xaire_trap("arity", "l.storex expects base, idx, val")
                                if (xaire_list_len(rem) < 3)
                                else xaire_ok_star_(
                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(
                                        baddr(xaire_base_addr(nth(0, vals), dgen, agen)),
                                        idx(xaire_req_int(nth(1, vals), op))
                                    ),
                                    (
                                        lambda nvals:
                                            (
                                                lambda scale:
                                                    (
                                                        lambda disp:
                                                            (
                                                                lambda sval:
                                                                    (
                                                                        lambda mty:
                                                                            (
                                                                                xaire_trap("type", "l.storex scale/disp must be integer")
                                                                                if ((scale is None) or (disp is None))
                                                                                else xaire_ok_star_(
                                                                                    (eff(xaire_check_addr_live((baddr + ((idx * scale) + disp)), dgen, agen)))(nm(xaire_mem_store_safe(mem, eff, mty, sval, op))),
                                                                                    (True, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, nm, hp, tc, 1, asize))
                                                                                )
                                                                            )
                                                                    )((xaire_op_val_type(head(reverse(rem)), vt) if (mty0 is None) else mty0))
                                                            )(head(reverse(vals)))
                                                    )((xaire_unwrap_int(nth(3, vals)) if (nvals >= 5) else 0))
                                            )((xaire_unwrap_int(nth(2, vals)) if (nvals >= 4) else 8))
                                    )(xaire_list_len(vals))
                                )
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, None)) if al_equal(__xar_k, "l.storex") else xaire_eval_l_mem_atomic(inst, st)))))))))(op))

# Executes AIR-L atomics (`l.cas`, `l.xchg`, `l.xadd`), fuel-charged `l.memcpy`/`l.memset`,
# and TC slot `l.tc.load`/`l.tc.store`, trapping on any other memory op.
# local
def xaire_eval_l_mem_atomic(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_lmem_ctx((lambda __xar_k: ((
        lambda mr:
            (
                lambda mty:
                    (
                        lambda rem:
                            (
                                xaire_trap("arity", "l.cas expects base, off, old, new")
                                if (xaire_list_len(rem) < 4)
                                else xaire_ok_star_(
                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, xaire_type_bytes(mty)))),
                                    (
                                        lambda cur:
                                            (
                                                lambda eqp:
                                                    xaire_ok_star_(
                                                        (nm((xaire_mem_store_safe(mem, eff, mty, nth(3, vals), op) if al_truthy(eqp) else (True, mem))))(),
                                                        (
                                                            lambda res:
                                                                xaire_finish_mem(st, dsts, res, facts, agen, nm, hp, tc, 1, asize)
                                                        )(([cur, xaire_mk_b1(eqp)] if al_num_eq(xaire_list_len(dsts), 2) else [cur]))
                                                    )
                                            )(xaire_cas_eq_p(mty, cur, nth(2, vals)))
                                    )(xaire_mem_load(mem, eff, mty))
                                )
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "l.cas") else ((
        lambda mr:
            (
                lambda mty:
                    (
                        lambda rem:
                            (
                                xaire_trap("arity", (op + " expects base, off, val"))
                                if (xaire_list_len(rem) < 3)
                                else xaire_ok_star_(
                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, xaire_type_bytes(mty)))),
                                    (
                                        lambda cur, arg:
                                            xaire_ok_star_(
                                                (newv(
                                                    (
                                                        (True, arg)
                                                        if al_equal(op, "l.xchg")
                                                        else xaire_ok_star_(
                                                            (ia(xaire_req_int(arg, op)))(),
                                                            (
                                                                lambda ic:
                                                                    (True, xaire_mk_int_typed(((ic if numberp(ic) else 0) + ia), mty))
                                                            )(xaire_unwrap_int(cur))
                                                        )
                                                    )
                                                ))(nm(xaire_mem_store_safe(mem, eff, mty, newv, op))),
                                                xaire_finish_mem(st, dsts, [cur], facts, agen, nm, hp, tc, 1, asize)
                                            )
                                    )(xaire_mem_load(mem, eff, mty), nth(2, vals))
                                )
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "l.xchg") or al_equal(__xar_k, "l.xadd") else (xaire_req_min_arity(
        3,
        op,
        args,
        xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(
                daddr(xaire_base_addr(nth(0, vals), dgen, agen)),
                arg1(
                    (
                        xaire_base_addr(nth(1, vals), dgen, agen)
                        if al_equal(op, "l.memcpy")
                        else xaire_req_int(nth(1, vals), op)
                    )
                ),
                n(xaire_req_int(nth(2, vals), op))
            ),
            (xaire_trap("bounds", (op + " negative length")) if (n < 0) else (xaire_trap("fuel", (op + " fuel limit exhausted")) if ((xaire_st_fuel(st) - (1 + n)) < 0) else (
                lambda nm:
                    (True, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, nm, hp, tc, (1 + n), asize))
            )((
                    xaire_memcpy(mem, daddr, arg1, n)
                    if al_equal(op, "l.memcpy")
                    else xaire_memset_loop(mem, daddr, arg1, 0, n)
                ))))
        )
    ) if al_equal(__xar_k, "l.memcpy") or al_equal(__xar_k, "l.memset") else ((
        lambda mr:
            (
                lambda mty:
                    (
                        lambda rem:
                            (
                                lambda nrem:
                                    (
                                        lambda sname:
                                            (
                                                lambda sinfo:
                                                    (
                                                        lambda qw:
                                                            (xaire_trap("user", ("unknown TC slot: " + sname)) if (sinfo is None) else (xaire_trap("arity", "l.tc.load expects slot [idx]") if ((not al_num_eq(nrem, 1)) and (not al_num_eq(nrem, 2))) else xaire_ok_star_(
                                                                (ivals(xaire_eval_ops(tail(rem), env, mdata, vt)))(idx((xaire_req_int(head(ivals), op) if pairp(ivals) else (True, 0)))),
                                                                (
                                                                    xaire_trap("bounds", ("l.tc.load index out of bounds for " + sname))
                                                                    if (pairp(ivals) and ((idx < 0) or (idx >= qw)))
                                                                    else (
                                                                        lambda raw_v:
                                                                            (
                                                                                lambda res:
                                                                                    xaire_finish1(st, dsts, res, facts)
                                                                            )((raw_v if (not (raw_v is None)) else (None if al_truthy(nth(1, sinfo)) else (None if al_equal(mty, "val") else (xaire_mk_ptr(0) if al_equal(mty, "ptr") else (xaire_mk_f64(f64(0)) if al_equal(mty, "f64") else xaire_mk_i64(0)))))))
                                                                    )(tc.get((nth(0, sinfo) + (idx * 8))))
                                                                )
                                                            )))
                                                    )(xaire_tc_slot_qwords(sname))
                                            )(xaire_tc_slot_info(sname))
                                    )((nth(1, head(rem)) if (pairp(rem) and pairp(head(rem))) else ""))
                            )(xaire_list_len(rem))
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "l.tc.load") else ((
        lambda mr:
            (
                lambda rem:
                    (
                        lambda sname:
                            (
                                lambda sinfo:
                                    (
                                        lambda qw:
                                            (
                                                xaire_trap("user", ("unknown TC slot: " + sname))
                                                if (sinfo is None)
                                                else xaire_ok_star_(
                                                    (vals(xaire_eval_ops(tail(rem), env, mdata, vt)))(),
                                                    (
                                                        lambda nvals:
                                                            (
                                                                xaire_trap("arity", "l.tc.store expects slot [idx] val")
                                                                if ((nvals < 1) or (nvals > 2))
                                                                else xaire_ok_star_(
                                                                    (idx((xaire_req_int(nth(0, vals), op) if al_num_eq(nvals, 2) else (True, 0))))(),
                                                                    (
                                                                        xaire_trap("bounds", ("l.tc.store index out of bounds for " + sname))
                                                                        if (al_num_eq(nvals, 2) and ((idx < 0) or (idx >= qw)))
                                                                        else (
                                                                            lambda sv:
                                                                                (
                                                                                    lambda ntc:
                                                                                        (True, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, mem, hp, ntc, 1, asize))
                                                                                )(map_put(tc, (nth(0, sinfo) + (idx * 8)), sv))
                                                                        )((nth(1, vals) if al_num_eq(nvals, 2) else nth(0, vals)))
                                                                    )
                                                                )
                                                            )
                                                    )(xaire_list_len(vals))
                                                )
                                            )
                                    )(xaire_tc_slot_qwords(sname))
                            )(xaire_tc_slot_info(sname))
                    )((nth(1, head(rem)) if (pairp(rem) and pairp(head(rem))) else ""))
            )(tail(mr))
    )(xaire_extract_mty_and_rest(args, None)) if al_equal(__xar_k, "l.tc.store") else xaire_trap("user", ("unhandled mem op " + op))))))))(op))

# Initializes payload slots (from offset 8 to limit) of an `l.alloc.fill` allocation with a repeated fill value.
def xaire_alloc_fill_loop(mem: XaaeMemMap, base: Any, off: Any, limit: Any, v: Any) -> XaaeMemMap:
    if (off >= limit):
        return mem
    else:
        return xaire_alloc_fill_loop(xaire_mem_store(mem, (base + off), "val", v), base, (off + 8), limit, v)

# Binds the operands, destination type and interpreter state fields shared by the AIR-L SIMD
# handlers `xaire-eval-simd` and `xaire-eval-simd-lanes` (expects `inst` and `st` in scope).
# macro
def xaire_with_simd_ctx(*body):
    return [sym("let*"), [[sym("op"), [sym("nth"), 2, sym("inst")]], [sym("args"), [sym("nth"), 3, sym("inst")]], [sym("dsts"), [sym("nth"), 1, sym("inst")]], [sym("facts"), [sym("nth"), 4, sym("inst")]], [sym("d0ty"), [sym("if"), [sym("pairp"), sym("dsts")], [sym("nth"), 1, [sym("car"), sym("dsts")]], None]], [sym("fn"), [sym("xaire-st-fn"), sym("st")]], [sym("blk"), [sym("xaire-st-blk"), sym("st")]], [sym("pc"), [sym("xaire-st-pc"), sym("st")]], [sym("env"), [sym("xaire-st-env"), sym("st")]], [sym("vt"), [sym("at"), sym("fn"), 6]], [sym("dgen"), [sym("xaire-st-dgen"), sym("st")]], [sym("agen"), [sym("xaire-st-agen"), sym("st")]], [sym("mem"), [sym("xaire-st-mem"), sym("st")]], [sym("mdata"), [sym("xaire-st-data"), sym("st")]]], *body]

# Sum a group of signed products exactly so the caller can wrap once at the specified output width.
# local
def xaire_sdot_sum(xs, ys, count, acc):
    if al_num_eq(count, 0):
        return acc
    else:
        return xaire_sdot_sum(tail(xs), tail(ys), al_wrap((count - 1)), (acc + (head(xs) * head(ys))))

# Walk the disjoint groups and accumulate modulo 2^32 in each output lane.
# local
def xaire_sdot_lanes(cs, xs, ys, count, out):
    if (cs is None):
        return reverse(out)
    else:
        return xaire_sdot_lanes(tail(cs), xaire_simd_drop(xs, count), xaire_simd_drop(ys, count), count, cons(xaire_int_wrap(xaire_sdot_sum(xs, ys, count, head(cs)), 32), out))

# Check operand lane kinds and widths before interpreting the signed-dot groups.
# local
def xaire_sdot(cs, xs, ys):
    ety = nth(1, xs)
    count = (4 if al_equal(ety, "i8") else (2 if al_equal(ety, "i16") else 0))
    if ((count > 0) and
        al_truthy(xaire_tag_head_p(cs, sym("xaire-vec"))) and
        al_truthy(xaire_tag_head_p(xs, sym("xaire-vec"))) and
        al_truthy(xaire_tag_head_p(ys, sym("xaire-vec"))) and
        al_equal(nth(1, cs), "i32") and
        al_equal(nth(1, ys), ety) and
        al_num_eq(xaire_list_len(nth(2, cs)), 4) and
        al_num_eq(xaire_list_len(nth(2, xs)), al_wrap((count * 4))) and
        al_num_eq(xaire_list_len(nth(2, ys)), al_wrap((count * 4)))):
        return (True, xaire_mk_vec("i32", xaire_sdot_lanes(nth(2, cs), nth(2, xs), nth(2, ys), count, None)))
    else:
        return xaire_trap("type", "v.sdot expects i32x4 and matching i8x16 or i16x8 operands")

# Convert raw lane bits directly so host float conversion cannot alter a NaN payload.
# local
def xaire_f16_lanes(widen: bool, xs: list[Any], n: int, out: list[Any]) -> list[Any]:
    if al_num_eq(n, 0):
        return reverse(out)
    else:
        bits = (
            xaire_f16_widen_bits(head(xs))
            if al_truthy(widen)
            else xaire_int_wrap(xaire_f16_narrow_bits(head(xs)), 16)
        )
        return xaire_f16_lanes(widen, tail(xs), al_wrap((n - 1)), cons(bits, out))

# Interpret both vector conversion shapes and reject invalid half selectors or lane types.
# local
def xaire_eval_v_f16(op: str, args: XaaeAnyList, env: Any, mdata: Any, vt: Any):
    return xaire_req_min_arity(
        2,
        op,
        args,
        xaire_ok_star_(
            (xs(xaire_eval_ops(args, env, mdata, vt)))(),
            (
                lambda lo, hi:
                    (xaire_ok_star_(
                        (half(xaire_req_int(hi, op)))(),
                        (
                            (True, xaire_mk_vec("f32", xaire_f16_lanes(True, xaire_simd_drop(nth(2, lo), (half * 4)), 4, None)))
                            if (al_truthy(xaire_tag_head_p(lo, sym("xaire-vec"))) and
                                al_truthy(xaire_simd_vec_matches_mty_p(lo, [sym("vec"), "i16", 8])) and
                                (al_num_eq(half, 0) or al_num_eq(half, 1)))
                            else xaire_trap("type", "v.f16.widen expects i16x8 and a half selector (0 or 1)")
                        )
                    ) if al_equal(op, "v.f16.widen") else ((True, xaire_mk_vec("i16", xaire_f16_lanes(None, append(nth(2, lo), nth(2, hi)), 8, None))) if (al_truthy(xaire_tag_head_p(lo, sym("xaire-vec"))) and
                        al_truthy(xaire_tag_head_p(hi, sym("xaire-vec"))) and
                        al_truthy(xaire_simd_vec_matches_mty_p(lo, [sym("vec"), "f32", 4])) and
                        al_truthy(xaire_simd_vec_matches_mty_p(hi, [sym("vec"), "f32", 4]))) else xaire_trap("type", "v.f16.narrow expects two f32x4 vectors")))
            )(nth(0, xs), nth(1, xs))
        )
    )

# Executes AIR-L SIMD memory, elementwise, fused and dot operations, delegating lane operations to
# `xaire-eval-simd-lanes`.
def xaire_eval_simd(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_simd_ctx((lambda __xar_k: ((
        lambda mr:
            (
                lambda vty:
                    (
                        lambda rem:
                            (
                                xaire_trap("type", "v.load invalid vector type or args")
                                if ((not (pairp(vty) and al_eq(head(vty), sym("vec")))) or (xaire_list_len(rem) < 2))
                                else (
                                    lambda ety:
                                        (
                                            lambda lanes:
                                                xaire_ok_star_(
                                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, None))),
                                                    xaire_finish1(st, dsts, xaire_mk_vec(ety, xaire_simd_load_loop(mem, eff, ety, xaire_type_bytes(ety), 0, lanes, None)), facts)
                                                )
                                        )(nth(2, vty))
                                )(nth(1, vty))
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "v.load") else ((
        lambda mr:
            (
                lambda rem:
                    (
                        xaire_trap("arity", "v.store expects base, off, vec")
                        if (xaire_list_len(rem) < 3)
                        else xaire_ok_star_(
                            (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                            (
                                lambda vv:
                                    (
                                        xaire_trap("type", "v.store expects vector value")
                                        if (not al_truthy(xaire_tag_head_p(vv, sym("xaire-vec"))))
                                        else xaire_ok_star_(
                                            (eff(xaire_resolve_mem_addr(nth(0, vals), nth(1, vals), op, dgen, agen, None)))(),
                                            (
                                                lambda ety:
                                                    (
                                                        lambda nm:
                                                            (True, xaire_st_with_mem(st, al_wrap((pc + 1)), env, agen, nm, st[11], st[12], 1, st[20]))
                                                    )(xaire_simd_store_loop(mem, eff, ety, xaire_type_bytes(ety), nth(2, vv), 0))
                                            )(nth(1, vv))
                                        )
                                    )
                            )(nth(2, vals))
                        )
                    )
            )(tail(mr))
    )(xaire_extract_mty_and_rest(args, None)) if al_equal(__xar_k, "v.store") else ((
        lambda mr:
            (
                lambda vty:
                    (
                        lambda rem:
                            (
                                xaire_trap("type", "v.broadcast invalid vector type or args")
                                if ((not (pairp(vty) and al_eq(head(vty), sym("vec")))) or (xaire_list_len(rem) < 1))
                                else (
                                    lambda ety, lanes:
                                        xaire_ok_star_(
                                            (vals(xaire_eval_ops(rem, env, mdata, vt)))(
                                                sv(
                                                    (
                                                        xaire_ok_star_(
                                                            (fv(xaire_req_f64(nth(0, vals), op)))(),
                                                            (True, xaire_simd_f64_to_lane(ety, (xaire_round_f32(fv) if al_equal(ety, "f32") else fv)))
                                                        )
                                                        if (al_equal(ety, "f64") or al_equal(ety, "f32"))
                                                        else xaire_ok_star_(
                                                            (iv(xaire_req_int(nth(0, vals), op)))(),
                                                            (True, xaire_int_wrap(iv, xaire_type_bits(ety)))
                                                        )
                                                    )
                                                )
                                            ),
                                            xaire_finish1(st, dsts, xaire_mk_vec(ety, xaire_simd_bcast_loop(lanes, sv, None)), facts)
                                        )
                                )(nth(1, vty), nth(2, vty))
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "v.broadcast") else ((
        xaire_trap("arity", (op + " expects 2 vectors"))
        if (xaire_list_len(args) < 2)
        else xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(),
            (
                lambda v0, v1:
                    (
                        xaire_trap("type", (op + " expects matching xaire-vec operands"))
                        if ((not al_truthy(xaire_tag_head_p(v0, sym("xaire-vec")))) or
                            (not al_truthy(xaire_tag_head_p(v1, sym("xaire-vec")))) or
                            (not al_equal(nth(1, v0), nth(1, v1))) or
                            (not al_num_eq(xaire_list_len(nth(2, v0)), xaire_list_len(nth(2, v1)))))
                        else (
                            lambda ety:
                                (
                                    lambda lanes:
                                        xaire_finish1(st, dsts, xaire_mk_vec(ety, lanes), facts)
                                )((
                                        xaire_simd_bit_loop(op, ety, nth(2, v0), nth(2, v1), None)
                                        if (al_equal(op, "v.or") or al_equal(op, "v.and") or al_equal(op, "v.xor"))
                                        else xaire_simd_map2(op, ety, nth(2, v0), nth(2, v1), None)
                                    ))
                        )(nth(1, v0))
                    )
            )(nth(0, vals), nth(1, vals))
        )
    ) if al_equal(__xar_k, "v.add") or al_equal(__xar_k, "v.sub") or al_equal(__xar_k, "v.mul") or al_equal(__xar_k, "v.min") or al_equal(__xar_k, "v.max") or al_equal(__xar_k, "v.cmpeq") or al_equal(__xar_k, "v.cmpgt") or al_equal(__xar_k, "v.or") or al_equal(__xar_k, "v.and") or al_equal(__xar_k, "v.xor") else (xaire_ok_star_(
        (vs(xaire_eval_ops(args, env, mdata, vt)))(v(xaire_sdot(nth(0, vs), nth(1, vs), nth(2, vs)))),
        xaire_finish1(st, dsts, v, facts)
    ) if al_equal(__xar_k, "v.sdot") else ((
        xaire_trap("arity", "v.fma expects 3 vectors")
        if (xaire_list_len(args) < 3)
        else xaire_ok_star_(
            (vals(xaire_eval_ops(args, env, mdata, vt)))(),
            (
                lambda v0, v1, v2:
                    (
                        xaire_trap("type", "v.fma expects matching xaire-vec operands")
                        if ((not al_truthy(xaire_tag_head_p(v0, sym("xaire-vec")))) or
                            (not al_truthy(xaire_tag_head_p(v1, sym("xaire-vec")))) or
                            (not al_truthy(xaire_tag_head_p(v2, sym("xaire-vec")))) or
                            (not al_equal(nth(1, v0), nth(1, v1))) or
                            (not al_equal(nth(1, v0), nth(1, v2))) or
                            (not al_num_eq(xaire_list_len(nth(2, v0)), xaire_list_len(nth(2, v1)))) or
                            (not al_num_eq(xaire_list_len(nth(2, v0)), xaire_list_len(nth(2, v2)))))
                        else (
                            lambda ety:
                                xaire_finish1(st, dsts, xaire_mk_vec(ety, xaire_simd_map3(ety, nth(2, v0), nth(2, v1), nth(2, v2), None)), facts)
                        )(nth(1, v0))
                    )
            )(nth(0, vals), nth(1, vals), nth(2, vals))
        )
    ) if al_equal(__xar_k, "v.fma") else ((
        lambda has_ty:
            (
                lambda mty:
                    (
                        lambda rem:
                            (
                                xaire_trap("arity", "v.movemask expects exactly 1 vector")
                                if (not al_num_eq(xaire_list_len(rem), 1))
                                else xaire_ok_star_(
                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                                    (
                                        lambda v0:
                                            (xaire_trap("type", "v.movemask expects xaire-vec") if (not al_truthy(xaire_tag_head_p(v0, sym("xaire-vec")))) else (xaire_trap("type", "v.movemask operand mismatches imm-type") if (not al_truthy(xaire_simd_vec_matches_mty_p(v0, mty))) else xaire_finish1(st, dsts, xaire_mk_i64(xaire_simd_movemask_loop(nth(1, v0), nth(2, v0), 1, 0)), facts)))
                                    )(nth(0, vals))
                                )
                            )
                    )((tail(args) if al_truthy(has_ty) else args))
            )((nth(1, head(args)) if al_truthy(has_ty) else None))
    )((pairp(args) and al_eq(head(head(args)), sym("imm-type")))) if al_equal(__xar_k, "v.movemask") else xaire_eval_simd_lanes(inst, st)))))))))(op))

# Executes the lane-wise SIMD ops `v.div`, `v.sqrt` (f64 lanes only), `v.reduce`, `v.widen`, `v.extract` and the
# no-op `v.zeroupper`, trapping on any other SIMD op.
# local
def xaire_eval_simd_lanes(inst: XaaeAnyList, st: XaaeState):
    return xaire_with_simd_ctx((lambda __xar_k: (xaire_ok_star_((v(xaire_eval_v_f16(op, args, env, mdata, vt)))(), xaire_finish1(st, dsts, v, facts)) if al_equal(__xar_k, "v.f16.widen") or al_equal(__xar_k, "v.f16.narrow") else ((
        lambda n:
            (
                xaire_trap("arity", (op + (" expects 2 vectors" if al_num_eq(n, 2) else " expects 1 vector")))
                if (not al_num_eq(xaire_list_len(args), n))
                else xaire_ok_star_(
                    (vals(xaire_eval_ops(args, env, mdata, vt)))(),
                    (
                        lambda v0, v1:
                            (
                                xaire_trap("type", (op + " expects matching f64 xaire-vec operands"))
                                if ((not al_truthy(xaire_tag_head_p(v0, sym("xaire-vec")))) or
                                    (not al_truthy(xaire_tag_head_p(v1, sym("xaire-vec")))) or
                                    (not al_equal(nth(1, v0), "f64")) or
                                    (not al_equal(nth(1, v1), "f64")) or
                                    (not al_num_eq(xaire_list_len(nth(2, v0)), xaire_list_len(nth(2, v1)))))
                                else xaire_finish1(st, dsts, xaire_mk_vec("f64", xaire_simd_fdiv_sqrt_loop(op, nth(2, v0), nth(2, v1), None)), facts)
                            )
                    )(nth(0, vals), nth(al_wrap((n - 1)), vals))
                )
            )
    )((2 if al_equal(op, "v.div") else 1)) if al_equal(__xar_k, "v.div") or al_equal(__xar_k, "v.sqrt") else ((
        lambda has_rop:
            (
                lambda rop:
                    (
                        lambda rem0:
                            (
                                lambda has_ty:
                                    (
                                        lambda mty:
                                            (
                                                lambda rem:
                                                    (
                                                        xaire_trap("arity", "v.reduce expects exactly 1 vector")
                                                        if (not al_num_eq(xaire_list_len(rem), 1))
                                                        else xaire_ok_star_(
                                                            (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                                                            (
                                                                lambda v0:
                                                                    (xaire_trap("type", "v.reduce expects non-empty xaire-vec") if ((not al_truthy(xaire_tag_head_p(v0, sym("xaire-vec")))) or (nth(2, v0) is None)) else (xaire_trap("type", "v.reduce operand mismatches imm-type") if (not al_truthy(xaire_simd_vec_matches_mty_p(v0, mty))) else (
                                                                        lambda ety:
                                                                            (
                                                                                lambda es:
                                                                                    (
                                                                                        lambda is_fl:
                                                                                            (
                                                                                                xaire_trap("type", ("v.reduce invalid reduction op " + rop))
                                                                                                if (not al_truthy(xaire_simd_reduce_op_ok_p(rop, is_fl)))
                                                                                                else (
                                                                                                    lambda init:
                                                                                                        (
                                                                                                            lambda red0:
                                                                                                                (
                                                                                                                    lambda red:
                                                                                                                        (
                                                                                                                            lambda res:
                                                                                                                                xaire_finish1(st, dsts, res, facts)
                                                                                                                        )((xaire_mk_f64(red) if al_truthy(is_fl) else xaire_mk_int_typed(red, ety)))
                                                                                                                )((xaire_round_f32(red0) if al_equal(ety, "f32") else red0))
                                                                                                        )(xaire_simd_reduce_loop(rop, ety, tail(es), init))
                                                                                                )((xaire_simd_lane_to_f64(ety, head(es)) if al_truthy(is_fl) else head(es)))
                                                                                            )
                                                                                    )((al_equal(ety, "f64") or al_equal(ety, "f32")))
                                                                            )(nth(2, v0))
                                                                    )(nth(1, v0))))
                                                            )(nth(0, vals))
                                                        )
                                                    )
                                            )((tail(rem0) if al_truthy(has_ty) else rem0))
                                    )((nth(1, head(rem0)) if al_truthy(has_ty) else None))
                            )((pairp(rem0) and al_eq(head(head(rem0)), sym("imm-type"))))
                    )((tail(args) if al_truthy(has_rop) else args))
            )((string_downcase(nth(1, head(args))) if al_truthy(has_rop) else "add"))
    )((pairp(args) and al_eq(head(head(args)), sym("imm-sym")))) if al_equal(__xar_k, "v.reduce") else ((
        lambda mr:
            (
                lambda vty:
                    (
                        lambda rem:
                            (
                                xaire_trap("type", "v.widen invalid vector type or args")
                                if ((not (pairp(vty) and al_eq(head(vty), sym("vec")))) or (not al_num_eq(xaire_list_len(rem), 1)))
                                else xaire_ok_star_(
                                    (vals(xaire_eval_ops(rem, env, mdata, vt)))(),
                                    (
                                        lambda v0:
                                            (
                                                xaire_trap("type", "v.widen expects a xaire-vec with enough lanes")
                                                if ((not al_truthy(xaire_tag_head_p(v0, sym("xaire-vec")))) or
                                                    (xaire_list_len(nth(2, v0)) < nth(2, vty)))
                                                else (
                                                    lambda res:
                                                        xaire_finish1(st, dsts, res, facts)
                                                )(xaire_mk_vec(
                                                        nth(1, vty),
                                                        xaire_simd_widen_loop(nth(1, v0), nth(1, vty), nth(2, v0), nth(2, vty), None)
                                                    ))
                                            )
                                    )(nth(0, vals))
                                )
                            )
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "v.widen") else ((
        lambda mr:
            (
                lambda rty:
                    (
                        lambda rem:
                            (
                                lambda k_op:
                                    (
                                        lambda k:
                                            (
                                                xaire_trap("type", "v.extract expects a type, a vector and an immediate index")
                                                if ((rty is None) or (k < 0) or (not al_num_eq(xaire_list_len(rem), 2)))
                                                else xaire_ok_star_(
                                                    (vals(xaire_eval_ops_loop([head(rem)], env, mdata, vt, None)))(),
                                                    (
                                                        lambda v0:
                                                            (
                                                                lambda ety:
                                                                    (
                                                                        lambda es:
                                                                            (
                                                                                lambda vec_p:
                                                                                    (
                                                                                        lambda m:
                                                                                            (
                                                                                                lambda first:
                                                                                                    (
                                                                                                        xaire_trap("type", "v.extract lane or part out of range")
                                                                                                        if ((ety is None) or ((first + m) > xaire_list_len(es)))
                                                                                                        else (
                                                                                                            lambda part:
                                                                                                                (
                                                                                                                    lambda lane:
                                                                                                                        (
                                                                                                                            lambda res:
                                                                                                                                xaire_finish1(st, dsts, res, facts)
                                                                                                                        )((xaire_mk_vec(ety, part) if al_truthy(vec_p) else (xaire_mk_f64(xaire_simd_lane_to_f64(ety, lane)) if (al_equal(ety, "f64") or al_equal(ety, "f32")) else xaire_mk_int_typed(lane, ety))))
                                                                                                                )(head(part))
                                                                                                        )(xaire_simd_take(xaire_simd_drop(es, first), m, None))
                                                                                                    )
                                                                                            )((k * m))
                                                                                    )((nth(2, rty) if al_truthy(vec_p) else 1))
                                                                            )((pairp(rty) and al_eq(head(rty), sym("vec"))))
                                                                    )((None if (ety is None) else nth(2, v0)))
                                                            )((nth(1, v0) if al_truthy(xaire_tag_head_p(v0, sym("xaire-vec"))) else None))
                                                    )(nth(0, vals))
                                                )
                                            )
                                    )((nth(1, k_op) if (pairp(k_op) and al_eq(head(k_op), sym("imm-i"))) else -1))
                            )((nth(1, rem) if (pairp(rem) and pairp(tail(rem))) else None))
                    )(tail(mr))
            )(head(mr))
    )(xaire_extract_mty_and_rest(args, d0ty)) if al_equal(__xar_k, "v.extract") else ((True, xaire_st_with_pc(st, fn, blk, al_wrap((pc + 1)), env)) if al_equal(__xar_k, "v.zeroupper") else xaire_trap("user", ("unknown simd op " + op)))))))))(op))

# Allocates a fresh mutable register-file `!vec` (for `nregs <= 48`) with slot 0 = nil, slot 1 = slot-map, slots 2..n-1 = unbound.
# !unique: -> (!vec any)
def xaire_new_regs_mut(nregs: int, smap: XaaeStrMap) -> list[Any]:
    v: list[Any] = ([xaire_missing_operand] * nregs)  # !unique
    return map_put(map_put(v, 0, None), 1, smap)

# Allocates an initial SSA environment: dense `vec` when `nregs` is in `2..48`, or empty `(map)` for large functions (`nregs == 0`).
def xaire_new_regs(nregs: int, smap: Any) -> XaaeEnvMap:
    if ((nregs >= 2) and (nregs <= 48)):
        v: list[Any] = ([xaire_missing_operand] * nregs)  # !unique
        return map_put(map_put(v, 0, None), 1, smap)
    else:
        return {}

# Resets SSA slots `i..n-1` of a reused register-file `!vec` back to unbound in place (zero allocation).
# local
# !unique: v: (!vec any), -> (!vec any)
def xaire_clear_regs_loop(v: list[Any], i: int, n: int) -> list[Any]:
    if (i >= n):
        return v
    else:
        return xaire_clear_regs_loop(map_put(v, i, xaire_missing_operand), al_wrap((i + 1)), n)

# Clears MV-count slot 0 and SSA slots `2..n-1` in place for zero-allocation self-tailcall reuse.
# !unique: v: (!vec any), -> (!vec any)
def xaire_clear_regs(v: list[Any], n: int) -> list[Any]:
    return xaire_clear_regs_loop(map_put(v, 0, None), 2, n)

# Copies elements `i..n-1` from an immutable register-file `vec` into a fresh mutable `!vec`.
# local
# !unique: dst: (!vec any), -> (!vec any)
def xaire_thaw_regs_loop(src: list[Any], dst: list[Any], i: int, n: int) -> list[Any]:
    if (i >= n):
        return dst
    else:
        return xaire_thaw_regs_loop(src, map_put(dst, i, al_at(src, i)), al_wrap((i + 1)), n)

# Thaws a snapshot register-file `vec` into a fresh `!vec` for in-place execution in `xaire-step-loop-fast`.
# !unique: -> (!vec any)
def xaire_thaw_regs(env: XaaeEnvMap) -> list[Any]:
    n = al_len(env)
    return xaire_thaw_regs_loop(env, ([xaire_missing_operand] * n), 0, n)

# Interns an SSA name into `smap` at dense slot `nxt` (`>= 2`) if absent.
# local
def xaire_slot_add(nm: str, smap: XaaeStrMap, nxt: int):
    if (nm in smap):
        return (smap, nxt)
    else:
        return (map_put(smap, nm, nxt), al_wrap((nxt + 1)))

# Assigns dense register slots to every parameter in `params`.
# local
def xaire_collect_params_slots(params: XaaeAnyList, smap: XaaeStrMap, nxt: int):
    if (params is None):
        return (smap, nxt)
    else:
        m1, n1 = xaire_slot_add(head(head(params)), smap, nxt)
        return xaire_collect_params_slots(tail(params), m1, n1)

# Assigns dense register slots to every instruction destination in `dsts`.
# local
def xaire_collect_dsts_slots(dsts: XaaeAnyList, smap: XaaeStrMap, nxt: int):
    if (dsts is None):
        return (smap, nxt)
    else:
        m1, n1 = xaire_slot_add(head(head(dsts)), smap, nxt)
        return xaire_collect_dsts_slots(tail(dsts), m1, n1)

# Assigns dense register slots to all instruction destinations in a block, bailing out early once `nxt > 48`.
# local
def xaire_collect_insts_slots(insts: XaaeAnyVec, i: int, n: int, smap: XaaeStrMap, nxt: int):
    if ((i >= n) or (nxt > 48)):
        return (smap, nxt)
    else:
        m1, n1 = xaire_collect_dsts_slots(nth(1, al_at(insts, i)), smap, nxt)
        return xaire_collect_insts_slots(insts, al_wrap((i + 1)), n, m1, n1)

# Walks blocks of a function assigning dense slots, bailing out immediately once `nxt > 48` (large function fallback).
# local
def xaire_collect_blks_slots(blks: XaaeAnyList, smap: XaaeStrMap, nxt: int):
    if ((blks is None) or (nxt > 48)):
        return (smap, nxt)
    else:
        blk = head(blks)
        insts = nth(3, blk)
        m1, n1 = xaire_collect_params_slots(nth(2, blk), smap, nxt)
        if (n1 > 48):
            return (m1, n1)
        else:
            m2, n2 = xaire_collect_insts_slots(insts, 0, al_len(insts), m1, n1)
            return xaire_collect_blks_slots(tail(blks), m2, n2)

# Attaches pre-resolved dense slots onto every `'var` operand (recursing into `blk-ref` and `sw-arm` args).
# local
def xaire_resolve_op(op: Any, smap: XaaeStrMap) -> Any:
    if (not pairp(op)):
        return op
    else:
        tag = head(op)
        if al_eq(tag, sym("var")):
            nm = head(tail(op))
            return [sym("var"), nm, al_map_get_or(smap, nm, -1)]
        elif al_eq(tag, sym("blk-ref")):
            return [sym("blk-ref"), head(tail(op)), xaire_resolve_ops(nth(2, op), smap, None)]
        elif al_eq(tag, sym("sw-arm")):
            return [sym("sw-arm"), head(tail(op)), xaire_resolve_op(nth(2, op), smap)]
        else:
            return op

# Maps `xaire-resolve-op` over an operand list, preserving order.
# local
def xaire_resolve_ops(ops: XaaeAnyList, smap: XaaeStrMap, acc: XaaeAnyList) -> XaaeAnyList:
    if (ops is None):
        return reverse(acc)
    else:
        return xaire_resolve_ops(tail(ops), smap, cons(xaire_resolve_op(head(ops), smap), acc))

# Attaches dense slots onto every parameter entry `(nm ty facts)` -> `(nm ty facts slot)`.
# local
def xaire_resolve_params(params: XaaeAnyList, smap: XaaeStrMap, acc: XaaeAnyList) -> XaaeAnyList:
    if (params is None):
        return reverse(acc)
    else:
        p = head(params)
        return xaire_resolve_params(tail(params), smap, cons([nth(0, p), nth(1, p), nth(2, p), al_map_get_or(smap, nth(0, p), -1)], acc))

# Attaches dense slots onto every destination entry `(nm ty)` -> `(nm ty slot)`.
# local
def xaire_resolve_dsts(dsts: XaaeAnyList, smap: XaaeStrMap, acc: XaaeAnyList) -> XaaeAnyList:
    if (dsts is None):
        return reverse(acc)
    else:
        d = head(dsts)
        return xaire_resolve_dsts(tail(dsts), smap, cons([nth(0, d), nth(1, d), al_map_get_or(smap, nth(0, d), -1)], acc))

# Collects the integer slot vector for a resolved parameter list.
# local
def xaire_param_slots_vec(params: XaaeAnyList, acc: XaaeAnyList) -> list[Any]:
    if (params is None):
        return xaire_list_to_vec(reverse(acc))
    else:
        return xaire_param_slots_vec(tail(params), cons(nth(3, head(params)), acc))

# Maps fast-path AIR-H and 64-bit AIR-L opcodes to dense integer jump-table tags (`0` = slow path).
# local
def xaire_fop_code(tag: Any, dty: Any) -> int:
    __xar_case_k = tag
    if al_equal(__xar_case_k, sym("h.const")):
        return 1
    elif al_equal(__xar_case_k, sym("h.add")):
        return 2
    elif al_equal(__xar_case_k, sym("h.sub")):
        return 3
    elif al_equal(__xar_case_k, sym("h.mul")):
        return 4
    elif al_equal(__xar_case_k, sym("h.div")):
        return 5
    elif al_equal(__xar_case_k, sym("h.mod")):
        return 6
    elif al_equal(__xar_case_k, sym("h.lt")):
        return 7
    elif al_equal(__xar_case_k, sym("h.le")):
        return 8
    elif al_equal(__xar_case_k, sym("h.gt")):
        return 9
    elif al_equal(__xar_case_k, sym("h.ge")):
        return 10
    elif al_equal(__xar_case_k, sym("h.num.eq")):
        return 11
    elif al_equal(__xar_case_k, sym("h.fx.add")):
        return 12
    elif al_equal(__xar_case_k, sym("h.fx.sub")):
        return 13
    elif al_equal(__xar_case_k, sym("h.fx.mul")):
        return 14
    elif al_equal(__xar_case_k, sym("h.fx.and")):
        return 15
    elif al_equal(__xar_case_k, sym("h.fx.or")):
        return 16
    elif al_equal(__xar_case_k, sym("h.fx.xor")):
        return 17
    elif al_equal(__xar_case_k, sym("h.fx.shl")):
        return 18
    elif al_equal(__xar_case_k, sym("h.fx.shr")):
        return 19
    elif al_equal(__xar_case_k, sym("h.fx.eq")):
        return 20
    elif al_equal(__xar_case_k, sym("h.fx.lt")):
        return 21
    elif al_equal(__xar_case_k, sym("h.fx.le")):
        return 22
    elif al_equal(__xar_case_k, sym("h.fx.gt")):
        return 23
    elif al_equal(__xar_case_k, sym("h.fx.ge")):
        return 24
    elif al_equal(__xar_case_k, sym("h.eq")):
        return 25
    elif al_equal(__xar_case_k, sym("h.ne")):
        return 26
    elif al_equal(__xar_case_k, sym("h.null?")):
        return 27
    elif al_equal(__xar_case_k, sym("l.add")):
        if al_equal(dty, "i64"):
            return 28
        else:
            return 0
    elif al_equal(__xar_case_k, sym("l.sub")):
        if al_equal(dty, "i64"):
            return 29
        else:
            return 0
    elif al_equal(__xar_case_k, sym("l.mul")):
        if al_equal(dty, "i64"):
            return 30
        else:
            return 0
    elif al_equal(__xar_case_k, sym("l.eq")):
        return 31
    elif al_equal(__xar_case_k, sym("l.ne")):
        return 32
    elif al_equal(__xar_case_k, sym("l.lt")):
        return 33
    elif al_equal(__xar_case_k, sym("l.le")):
        return 34
    elif al_equal(__xar_case_k, sym("l.gt")):
        return 35
    elif al_equal(__xar_case_k, sym("l.ge")):
        return 36
    else:
        return 0

# Extracts a resolved `'var` slot (`>= 2`), or `-1` for non-var/unresolved operands.
# local
def xaire_op_var_slot(op: Any) -> int:
    if (pairp(op) and al_eq(head(op), sym("var")) and pairp(tail(tail(op)))):
        return nth(2, op)
    else:
        return -1

# Extracts either a resolved `'var` slot (`>= 2`) or a pre-wrapped `imm-i` `(xaire-i64 val)` for AIR-L fast ops.
# local
def xaire_l_fast_opnd(op: Any) -> Any:
    if pairp(op):
        t0 = head(op)
        if (al_eq(t0, sym("var")) and pairp(tail(tail(op))) and (nth(2, op) >= 2)):
            return nth(2, op)
        elif al_eq(t0, sym("imm-i")):
            return xaire_mk_i64(head(tail(op)))
        else:
            return None
    else:
        return None

# Pre-compiles one resolved instruction into `#(fop dslot a0 a1)` for `xaire-step-fast-inst`, or `nil` for slow fallback.
# local
def xaire_compile_finst(inst: XaaeAnyList) -> Any:
    dsts = head(tail(inst))
    args = nth(3, inst)
    facts = nth(4, inst)
    if (not (pairp(dsts) and (tail(dsts) is None) and (facts is None))):
        return None
    else:
        d0 = head(dsts)
        dty = nth(1, d0)
        dsl = nth(2, d0)
        fop = xaire_fop_code(head(inst), dty)
        if ((fop <= 0) or (dsl < 2)):
            return None
        elif al_num_eq(fop, 1):
            if (pairp(args) and (tail(args) is None)):
                op0 = head(args)
                t0 = head(op0)
                if (al_eq(t0, sym("imm-i")) or
                    al_eq(t0, sym("imm-f")) or
                    al_eq(t0, sym("imm-str")) or
                    al_eq(t0, sym("imm-quote"))):
                    return [1, dsl, head(tail(op0)), 0]
                elif al_eq(t0, sym("imm-nil")):
                    return [1, dsl, None, 0]
                elif al_eq(t0, sym("imm-t")):
                    return [1, dsl, True, 0]
                else:
                    return None
            else:
                return None
        elif al_num_eq(fop, 27):
            if (pairp(args) and (tail(args) is None)):
                s0 = xaire_op_var_slot(head(args))
                if (s0 >= 2):
                    return [27, dsl, s0, 0]
                else:
                    return None
            else:
                return None
        elif (fop >= 28):
            if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
                o0 = xaire_l_fast_opnd(head(args))
                o1 = xaire_l_fast_opnd(head(tail(args)))
                if ((not (o0 is None)) and (not (o1 is None))):
                    return [fop, dsl, o0, o1]
                else:
                    return None
            else:
                return None
        elif (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None)):
            s0 = xaire_op_var_slot(head(args))
            s1 = xaire_op_var_slot(head(tail(args)))
            if ((s0 >= 2) and (s1 >= 2)):
                return [fop, dsl, s0, s1]
            else:
                return None
        else:
            return None

# Resolves all instructions of a block into `(values resolved-insts-vec finsts-vec)` using in-place `!vec` fills.
# local
# !unique: rvec: (!vec any), fvec: (!vec any)
def xaire_compile_insts_loop(src: list[Any], i: int, n: int, smap: XaaeStrMap, rvec: list[Any], fvec: list[Any]):
    if (i >= n):
        return (rvec, fvec)
    else:
        ins = al_at(src, i)
        rins = [
            nth(0, ins),
            xaire_resolve_dsts(nth(1, ins), smap, None),
            nth(2, ins),
            xaire_resolve_ops(nth(3, ins), smap, None),
            nth(4, ins),
            nth(5, ins),
            nth(6, ins)
        ]
        fi = xaire_compile_finst(rins)
        return xaire_compile_insts_loop(src, al_wrap((i + 1)), n, smap, map_put(rvec, i, rins), map_put(fvec, i, fi))

# Extracts a 0..3-element vector of resolved `'var` slot indices for fast edge/call binding, or `nil` on mismatch.
# local
def xaire_edge_arg_slots(aops: XaaeAnyList, want: int) -> Any:
    if al_num_eq(want, 0):
        if (aops is None):
            return []
        else:
            return None
    elif al_num_eq(want, 1):
        if (pairp(aops) and (tail(aops) is None)):
            s0 = xaire_op_var_slot(head(aops))
            if (s0 >= 2):
                return [s0]
            else:
                return None
        else:
            return None
    elif al_num_eq(want, 2):
        if (pairp(aops) and pairp(tail(aops)) and (tail(tail(aops)) is None)):
            s0 = xaire_op_var_slot(head(aops))
            s1 = xaire_op_var_slot(head(tail(aops)))
            if ((s0 >= 2) and (s1 >= 2)):
                return [s0, s1]
            else:
                return None
        else:
            return None
    elif al_num_eq(want, 3):
        if (pairp(aops) and
            pairp(tail(aops)) and
            pairp(tail(tail(aops))) and
            (tail(tail(tail(aops))) is None)):
            s0 = xaire_op_var_slot(head(aops))
            s1 = xaire_op_var_slot(head(tail(aops)))
            s2 = xaire_op_var_slot(nth(2, aops))
            if ((s0 >= 2) and (s1 >= 2) and (s2 >= 2)):
                return [s0, s1, s2]
            else:
                return None
        else:
            return None
    else:
        return None

# Pre-compiles a block terminator (`br`, `jump`, `tailcall*`) with direct target block IDs and slot vectors, or `nil`.
# local
def xaire_compile_fterm(fname: str, term: XaaeAnyList, bid_map: XaaeStrMap, bps_map: XaaeStrMap) -> Any:
    ttag = head(term)
    targs = nth(2, term)
    __xar_case_k = ttag
    if al_equal(__xar_case_k, sym("br")):
        if (pairp(targs) and pairp(tail(targs)) and pairp(tail(tail(targs)))):
            csl = xaire_op_var_slot(head(targs))
            bt = head(tail(targs))
            bf = nth(2, targs)
            idt = al_map_get_or(bid_map, head(tail(bt)), -1)
            idf = al_map_get_or(bid_map, head(tail(bf)), -1)
            if ((csl >= 2) and (idt >= 0) and (idf >= 0)):
                pst = bps_map.get(head(tail(bt)))
                psf = bps_map.get(head(tail(bf)))
                ast = xaire_edge_arg_slots(nth(2, bt), al_len(pst))
                asf = xaire_edge_arg_slots(nth(2, bf), al_len(psf))
                if ((not (ast is None)) and (not (asf is None))):
                    return [1, csl, idt, pst, ast, idf, psf, asf]
                else:
                    return None
            else:
                return None
        else:
            return None
    elif al_equal(__xar_case_k, sym("jump")):
        if (((nth(3, term) if pairp(tail(tail(tail(term)))) else None) is None) and
            pairp(targs) and
            al_eq(head(head(targs)), sym("blk-ref"))):
            br = head(targs)
            id = al_map_get_or(bid_map, head(tail(br)), -1)
            if (id >= 0):
                ps = bps_map.get(head(tail(br)))
                as_ = xaire_edge_arg_slots(nth(2, br), al_len(ps))
                if (not (as_ is None)):
                    return [2, id, ps, as_]
                else:
                    return None
            else:
                return None
        else:
            return None
    elif al_equal(__xar_case_k, sym("tailcall")) or al_equal(__xar_case_k, sym("tailcall.u")):
        if (((nth(3, term) if pairp(tail(tail(tail(term)))) else None) is None) and
            pairp(targs) and
            stringp(head(tail(head(targs))))):
            cname = head(tail(head(targs)))
            ca = tail(targs)
            na = xaire_list_len(ca)
            as_ = (xaire_edge_arg_slots(ca, na) if (na <= 3) else None)
            if (not (as_ is None)):
                if al_equal(cname, fname):
                    return [4, cname, as_]
                else:
                    return [3, cname, as_]
            else:
                return None
        else:
            return None
    else:
        return None

# Indexes parsed blocks by integer ID `0..nb-1` and pre-resolves each block's parameter slot vector.
# local
def xaire_index_blks_loop(blks: XaaeAnyList, bid: int, smap: XaaeStrMap, bid_map: XaaeStrMap, bps_map: XaaeStrMap):
    if (blks is None):
        return (bid_map, bps_map, bid)
    else:
        blk = head(blks)
        bn = nth(1, blk)
        rps = xaire_resolve_params(nth(2, blk), smap, None)
        return xaire_index_blks_loop(tail(blks), al_wrap((bid + 1)), smap, map_put(bid_map, bn, bid), map_put(bps_map, bn, xaire_param_slots_vec(rps, None)))

# Finalizes all blocks of a function into 8-slot `blk` vectors stored in both `blk-map` and `blks-vec`.
# local
# !unique: bvec: (!vec any)
def xaire_build_blks_loop(fname: str, blks: XaaeAnyList, bid: int, smap: XaaeStrMap, bid_map: XaaeStrMap, bps_map: XaaeStrMap, bmap: XaaeStrMap, bvec: list[Any]):
    if (blks is None):
        return (bmap, bvec)
    else:
        blk = head(blks)
        bn = nth(1, blk)
        rps = xaire_resolve_params(nth(2, blk), smap, None)
        insts = nth(3, blk)
        ni = al_len(insts)
        term0 = nth(4, blk)
        tattrs = (nth(3, term0) if pairp(tail(tail(tail(term0)))) else None)
        rterm = [nth(0, term0), nth(1, term0), xaire_resolve_ops(nth(2, term0), smap, None), tattrs]
        fterm = xaire_compile_fterm(fname, rterm, bid_map, bps_map)
        rinsts, finsts = xaire_compile_insts_loop(insts, 0, ni, smap, ([None] * ni), ([None] * ni))
        bobj = [sym("blk"), bn, rps, rinsts, rterm, finsts, fterm, bps_map.get(bn)]
        return xaire_build_blks_loop(fname, tail(blks), al_wrap((bid + 1)), smap, bid_map, bps_map, map_put(bmap, bn, bobj), map_put(bvec, bid, bobj))

# Builds lightweight 8-slot `blk` vectors in `blk-map` for large functions (`> 48` SSA slots) with zero per-instruction pre-pass.
# local
def xaire_build_raw_blks_loop(blks: XaaeAnyList, bmap: XaaeStrMap) -> XaaeStrMap:
    if (blks is None):
        return bmap
    else:
        blk = head(blks)
        bn = nth(1, blk)
        bobj = [sym("blk"), bn, nth(2, blk), nth(3, blk), nth(4, blk), None, None, None]
        return xaire_build_raw_blks_loop(tail(blks), map_put(bmap, bn, bobj))

# Compiles parsed function metadata and block list into a 13-slot `fn` vector: dense `!vec` slots + fast opcodes when
# `nregs <= 48`, or lightweight raw `blk` vectors (`nregs = 0`, string-map env) when `nregs > 48` with O(nb) cost.
def xaire_compile_fn(fname: str, fparams: XaaeAnyList, rets: XaaeAnyList, blks: XaaeAnyList, entry_bname: str, valtypes: XaaeStrMap, attrs: XaaeAnyList) -> list[Any]:
    sm0, n0 = xaire_collect_params_slots(fparams, {}, 2)
    smap, nregs = xaire_collect_blks_slots(blks, sm0, n0)
    if (nregs > 48):
        bmap = xaire_build_raw_blks_loop(blks, {})
        return [
            sym("fn"),
            fname,
            fparams,
            rets,
            bmap,
            entry_bname,
            valtypes,
            attrs,
            bmap.get(entry_bname),
            0,
            None,
            None,
            None
        ]
    else:
        rfparams = xaire_resolve_params(fparams, smap, None)
        fpslots = xaire_param_slots_vec(rfparams, None)
        bid_map, bps_map, nb = xaire_index_blks_loop(blks, 0, smap, {}, {})
        bmap, bvec = xaire_build_blks_loop(fname, blks, 0, smap, bid_map, bps_map, {}, ([None] * nb))
        return [
            sym("fn"),
            fname,
            rfparams,
            rets,
            bmap,
            entry_bname,
            valtypes,
            attrs,
            bmap.get(entry_bname),
            nregs,
            smap,
            fpslots,
            bvec
        ]

# Lazily compiles a parsed `fn` descriptor on first invocation (`slot 9 == -1`) and caches it in `fmap`.
def xaire_ensure_fn(fn: list[Any], fmap: XaaeStrMap):
    if (al_at(fn, 9) >= 0):
        return (fn, fmap)
    else:
        cfn = xaire_compile_fn(al_at(fn, 1), al_at(fn, 2), al_at(fn, 3), al_at(fn, 10), al_at(fn, 5), al_at(fn, 6), al_at(fn, 7))
        return (cfn, map_put(fmap, al_at(fn, 1), cfn))

