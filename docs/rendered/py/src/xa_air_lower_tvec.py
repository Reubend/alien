# [Alien pure view (python) | 270 fns, 0 structs | 0 effectful]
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

# Element kind name string for packed vector kind tag ('f64 'f32 'i64 'i32 'u8).
def xa_air_h2l_tvec_kind_str(ek):
    if al_eq(ek, sym("f64")):
        return "f64-vec"
    elif al_eq(ek, sym("f32")):
        return "f32-vec"
    elif al_eq(ek, sym("i64")):
        return "i64-vec"
    elif al_eq(ek, sym("i32")):
        return "i32-vec"
    elif al_eq(ek, sym("u8")):
        return "u8-vec"
    else:
        return None

# Packed vector runtime subtag for element kind tag ('f64 'f32 'i64 'i32 'u8).
def xa_air_h2l_tvec_subtag(ek):
    if al_eq(ek, sym("f64")):
        return 56
    elif al_eq(ek, sym("f32")):
        return 88
    elif al_eq(ek, sym("i64")):
        return 136
    elif al_eq(ek, sym("i32")):
        return 184
    elif al_eq(ek, sym("u8")):
        return 248
    else:
        return 0

# Packed vector element byte stride for element kind tag ('f64 'f32 'i64 'i32 'u8).
def xa_air_h2l_tvec_scale(ek):
    if (al_eq(ek, sym("f64")) or al_eq(ek, sym("i64"))):
        return 8
    elif (al_eq(ek, sym("f32")) or al_eq(ek, sym("i32"))):
        return 4
    else:
        return 1

# Packed vector raw AIR element type string for element kind tag ('f64 'f32 'i64 'i32 'u8).
def xa_air_h2l_tvec_ety(ek):
    if al_eq(ek, sym("f64")):
        return "f64"
    elif al_eq(ek, sym("f32")):
        return "f32"
    elif al_eq(ek, sym("i64")):
        return "i64"
    elif al_eq(ek, sym("i32")):
        return "i32"
    else:
        return "i8"

# True when element kind tag produces a boxed/unboxed f64 result ('f64 or 'f32).
def xa_air_h2l_tvec_float_p(ek):
    return (al_eq(ek, sym("f64")) or al_eq(ek, sym("f32")))

# Packed vector kind tag for certified affine FBIP setter routine name, else nil.
def xa_air_h2l_packed_set_kind(cname):
    if al_equal(cname, "rt_fbip_i64_vec_set"):
        return sym("i64")
    elif al_equal(cname, "rt_fbip_f64_vec_set"):
        return sym("f64")
    elif al_equal(cname, "rt_fbip_i32_vec_set"):
        return sym("i32")
    elif al_equal(cname, "rt_fbip_f32_vec_set"):
        return sym("f32")
    elif al_equal(cname, "rt_fbip_u8_vec_set"):
        return sym("u8")
    else:
        return None

# Packed vector kind name for explicit `rt_b_*_vec_len` routine name, else nil.
def xa_air_h2l_tvec_len_kind(cname):
    if al_equal(cname, "rt_b_i64_vec_len"):
        return "i64-vec"
    elif al_equal(cname, "rt_b_f64_vec_len"):
        return "f64-vec"
    elif al_equal(cname, "rt_b_i32_vec_len"):
        return "i32-vec"
    elif al_equal(cname, "rt_b_f32_vec_len"):
        return "f32-vec"
    elif al_equal(cname, "rt_b_u8_vec_len"):
        return "u8-vec"
    else:
        return None

# Typed element read lowered by `xa-air-h2l-emit-tvec-ref`: 'f64/'f32/'i64/'i32/'u8 for an explicit
# typed vector reader or `at` on a vector of known typed-vector kind, else nil.
def xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, attrs, kmap, valtbl):
    if (not ((al_equal(cname, "rt_b_at") or
            al_equal(cname, "rt_b_f64_vec_ref") or
            al_equal(cname, "rt_b_i64_vec_ref") or
            al_equal(cname, "rt_b_i32_vec_ref") or
            al_equal(cname, "rt_b_f32_vec_ref") or
            al_equal(cname, "rt_b_u8_vec_ref")) and
        al_num_eq(xa_list_len(args), 3) and
        pairp(dsts) and
        (tail(dsts) is None) and
        (not (nth(0, head(dsts)) is None)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val"))):
        return None
    elif al_equal(cname, "rt_b_f64_vec_ref"):
        return sym("f64")
    elif al_equal(cname, "rt_b_f32_vec_ref"):
        return sym("f32")
    elif al_equal(cname, "rt_b_i64_vec_ref"):
        return sym("i64")
    elif al_equal(cname, "rt_b_i32_vec_ref"):
        return sym("i32")
    elif al_equal(cname, "rt_b_u8_vec_ref"):
        return sym("u8")
    else:
        ak1h = xa_air_v_get_attr(attrs, "k1")
        ak1 = (None if (ak1h is None) else tail(ak1h))
        if al_truthy(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64-vec")):
            return sym("f64")
        elif al_truthy(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f32-vec")):
            return sym("f32")
        elif al_truthy(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "i64-vec")):
            return sym("i64")
        elif al_truthy(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "i32-vec")):
            return sym("i32")
        elif al_truthy(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "u8-vec")):
            return sym("u8")
        else:
            return None

# True for 8-byte lanes (f64/i64 and boxed `vec` slots): a tagged fixnum index's raw bits (`i << 3`) are already the
# lane's byte offset, so the read indexes with scale 1 and needs no untagging `l.sar`.
def xa_air_h2l_tvec_bits_idx_p(ek):
    return al_bool(al_num_eq(xa_air_h2l_tvec_scale(ek), 8))

# Emit the raw element load (constant offset or indexed SIB) for a packed typed vector read; an 8-byte lane takes
# `ui-op` as the tagged index bits (byte offset, scale 1), narrower lanes the untagged index.
# local
def xa_air_h2l_tvec_load_raw(ek, x_op, ui_op, const_k, st):
    ety = xa_air_h2l_tvec_ety(ek)
    sc = xa_air_h2l_tvec_scale(ek)
    if (not (const_k is None)):
        return xa_air_h2l_emit_fresh(
            ety,
            "l.load",
            [[sym("imm-type"), ety], x_op, [sym("imm-i"), al_wrap((11 + al_wrap((sc * const_k))))]],
            st
        )
    else:
        return xa_air_h2l_emit_fresh(
            ety,
            "l.loadx",
            [
                [sym("imm-type"), ety],
                x_op,
                ui_op,
                [sym("imm-i"), (1 if al_num_eq(sc, 8) else sc)],
                [sym("imm-i"), 11]
            ],
            st
        )

# Lower an element read of a packed typed vector inline: fixnum index, unsigned bounds check
# against count at +3, raw element load at +11. Float elements ('f64/'f32) join unboxed into
# `f64-unbox-map`; narrow integers ('i32/'u8) sign/zero-extend directly to fixnums without an
# overflow branch.
def xa_air_h2l_emit_tvec_ref(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st):
    if (al_truthy(inb) and
        al_truthy(known) and
        (not (const_k is None)) and
        ((not al_eq(ek, sym("i64"))) or al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st))))):
        er = xa_air_h2l_tvec_load_raw(ek, x_op, None, const_k, st)
        if al_eq(ek, sym("i64")):
            return xa_word_u64_put_map(dst, head(er), True, tail(er))
        elif al_eq(ek, sym("f64")):
            return tail(xa_air_h2l_box_f64_to(head(er), dst, facts, attrs, tail(er)))
        elif al_eq(ek, sym("f32")):
            wr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[sym("var"), head(er)]], tail(er))
            return tail(xa_air_h2l_box_f64_to(head(wr), dst, facts, attrs, tail(wr)))
        else:
            extop = ("l.zext" if al_eq(ek, sym("u8")) else "l.sext")
            xr = xa_air_h2l_emit_fresh("i64", extop, [[sym("imm-type"), "i64"], [sym("var"), head(er)]], tail(er))
            sr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(xr)], [sym("imm-i"), 3]], tail(xr))
            return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", True]], tail(sr))
    else:
        return xa_air_h2l_emit_tvec_ref_chk(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st)

# Finish the checked element read once the raw lane value `er` has been loaded.
# local
def xa_air_h2l_tvec_ref_finish(ek, rtn, x_op, i_op, er, sblk, jblk, src, dst, facts, attrs, st):
    if al_truthy(xa_air_h2l_tvec_float_p(ek)):
        fr = (
            xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[sym("var"), head(er)]], st)
            if al_eq(ek, sym("f32"))
            else cons(head(er), st)
        )
        st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fr)], src), tail(fr))
        st5 = xa_air_h2l_open_blk(sblk, None, ["cold"], st4)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], x_op, i_op], st5)
        uvr = xa_air_h2l_emit_fresh(
            "f64",
            "call.rt",
            [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(svr)]],
            tail(svr)
        )
        st6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(uvr)], src), tail(uvr))
        fvr = xa_air_h2l_fresh_val(st6)
        st7 = xa_air_h2l_open_blk(jblk, [[head(fvr), "f64", None]], None, tail(fvr))
        return tail(xa_air_h2l_box_f64_to(head(fvr), dst, facts, attrs, st7))
    elif (al_eq(ek, sym("i32")) or al_eq(ek, sym("u8"))):
        extop = ("l.zext" if al_eq(ek, sym("u8")) else "l.sext")
        xr = xa_air_h2l_emit_fresh("i64", extop, [[sym("imm-type"), "i64"], [sym("var"), head(er)]], st)
        sxr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(xr)], [sym("imm-i"), 3]], tail(xr))
        fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            [[sym("var"), head(sxr)]],
            [["tag0", True]],
            tail(sxr)
        )
        st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
        st6 = xa_air_h2l_open_blk(sblk, None, ["cold"], st5)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], x_op, i_op], st6)
        st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st7)
    else:
        sxv = xa_air_h2l_fresh_val(st)
        ovv = xa_air_h2l_fresh_val(tail(sxv))
        s1 = xa_air_h2l_emit(
            [[head(sxv), "i64"], [head(ovv), "b1"]],
            "l.mul.ovf",
            [[sym("var"), head(er)], [sym("imm-i"), 8]],
            None,
            tail(ovv)
        )
        bro = xa_air_h2l_fresh_blk(s1)
        st4 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_air_h2l_open_blk(head(bro), None, None, __th_2)
                )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ovv), sblk, None, head(bro), None, src), __th_1))
        )(tail(bro))
        fwr = xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[sym("var"), head(sxv)]], [["tag0", True]], st4)
        st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
        st6 = xa_air_h2l_open_blk(sblk, None, ["cold"], st5)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], x_op, i_op], st6)
        st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st7)

# Emit the checked form of a typed element read (`xa-air-h2l-emit-tvec-ref`), skipping the bounds comparison when
# `inb` proves the constant index in range; a read whose every failing check raises takes the call-free trap form.
def xa_air_h2l_emit_tvec_ref_chk(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st):
    if al_truthy(xa_air_h2l_tvec_trap_p(ek, rtn, known, attrs, dst, st)):
        return xa_air_h2l_emit_tvec_ref_trap(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st)
    else:
        return xa_air_h2l_emit_tvec_ref_join(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st)

# True when every failing check of a typed element read raises (an explicit `rt_b_*_vec_ref`, or `at` on a proven
# receiver) and no lane needs a returning call: an i64 lane outside the fixnum range boxes through `rtn` unless
# `fxuse` proves an `h.fx.*` consumer or `elide-u64` elides the box for a `u64` consumer.
# local
def xa_air_h2l_tvec_trap_p(ek, rtn, known, attrs, dst, st):
    return (
        (known if al_truthy(known) else al_bool((not al_equal(rtn, "rt_b_at"))))
        if al_truthy((
            True
            if (not al_eq(ek, sym("i64")))
            else (
                True
                if (not (xa_air_v_get_attr(attrs, "fxuse") is None))
                else xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st))
            )
        ))
        else None
    )

# Typed element read whose slow path only raises: a bad index reaches the shared `bounds` trap (the readers' own
# error), a negative one is rebased in a cold block, and a wrong receiver re-runs `rtn` in a never-returning block.
# An `inb` of `'var` (a variable index the vector shape facts proved within `[0, count)`) drops only the bounds
# comparison: the receiver and fixnum index checks stay.
def xa_air_h2l_emit_tvec_ref_trap(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st):
    src = xa_air_h2l_st_src(st)
    brg = xa_air_h2l_fresh_blk(st)
    gblk = head(brg)
    bce = al_or(
        (al_bool((not (const_k is None))) if al_truthy(inb) else None),
        lambda: (known_fix if al_eq(inb, sym("var")) else None)
    )
    brt = (
        cons(None, tail(brg))
        if al_truthy(bce)
        else xa_air_h2l_ensure_type_trap_blk("bounds", src, tail(brg))
    )
    tblk = head(brt)
    st1 = (
        tail(brt)
        if al_truthy(known)
        else xa_air_h2l_emit_subtag_guard(x_op, xa_air_h2l_tvec_subtag(ek), gblk, src, tail(brt))
    )
    st2 = (
        st1
        if ((not (const_k is None)) or al_truthy(known_fix))
        else xa_air_h2l_emit_fix_guard(i_op, tblk, src, st1)
    )
    cr = (xa_air_h2l_tvec_vidx_inb(ek, i_op, src, st2) if ((const_k is None) and al_eq(inb, sym("var"))) else (xa_air_h2l_tvec_vidx_chk(ek, x_op, i_op, tblk, src, st2) if (const_k is None) else (xa_air_h2l_tvec_cidx_chk(const_k, x_op, tblk, src, st2) if (not al_truthy(inb)) else (None if al_truthy(known) else (
        lambda brl:
            cons(
                head(brl),
                cons(None, xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brl), None, src), tail(brl)))
            )
    )(xa_air_h2l_fresh_blk(st2))))))
    st3 = (
        st2
        if (cr is None)
        else (
            lambda s0:
                (
                    lambda s1:
                        xa_air_h2l_open_blk(
                            head(cr),
                            (None if (nth(1, cr) is None) else [[nth(1, cr), "i64", None]]),
                            None,
                            s1
                        )
                )((s0 if al_truthy(known) else xa_air_h2l_tvec_emit_trap_blk(gblk, rtn, x_op, i_op, src, s0)))
        )((
                tail(tail(cr))
                if al_truthy(bce)
                else xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, tail(tail(cr)))
            ))
    )
    ui_op = ([sym("var"), nth(1, cr)] if ((not (cr is None)) and (not (nth(1, cr) is None))) else None)
    er = xa_air_h2l_tvec_load_raw(ek, x_op, ui_op, const_k, st3)
    return xa_air_h2l_tvec_ref_finish_tr(ek, er, dst, facts, attrs, tail(er))

# Bounds check of a variable fixnum index: below the count, or negative and rebased by `+ n` in a cold block, it
# enters the load block, else the `bounds` trap `tblk`. An 8-byte lane compares the tagged bits against `n << 3` and
# passes them on as the byte offset. Leaves no block open; returns `(load-blk index-param . st)`.
# local
def xa_air_h2l_tvec_vidx_chk(ek, x_op, i_op, tblk, src, st):
    bits_p = xa_air_h2l_tvec_bits_idx_p(ek)
    wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [i_op], st)
    sr = (
        wir
        if al_truthy(bits_p)
        else xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3]], tail(wir))
    )
    lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 3]],
        tail(sr)
    )
    l8r = (
        xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3]], tail(lr))
        if al_truthy(bits_p)
        else lr
    )
    cr = xa_air_h2l_emit_fresh("b1", "l.ult", [[sym("var"), head(sr)], [sym("var"), head(l8r)]], tail(l8r))
    brl = xa_air_h2l_fresh_blk(tail(cr))
    brn = xa_air_h2l_fresh_blk(tail(brl))
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brn), None, ["cold"], __th_2)
            )(xa_air_h2l_close_blk(
                    xa_air_h2l_br_term(head(cr), head(brl), [head(sr)], head(brn), None, src),
                    __th_1
                ))
    )(tail(brn))
    ur = (
        xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3]], st1)
        if al_truthy(bits_p)
        else cons(head(sr), st1)
    )
    ar = xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), head(ur)], [sym("var"), head(lr)]], tail(ur))
    c2r = xa_air_h2l_emit_fresh("b1", "l.ult", [[sym("var"), head(ar)], [sym("var"), head(lr)]], tail(ar))
    pxr = (
        xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(ar)], [sym("imm-i"), 3]], tail(c2r))
        if al_truthy(bits_p)
        else cons(head(ar), tail(c2r))
    )
    st2 = xa_air_h2l_close_blk(
        xa_air_h2l_br_term(head(c2r), head(brl), [head(pxr)], tblk, None, src),
        tail(pxr)
    )
    pr = xa_air_h2l_fresh_val(st2)
    return cons(head(brl), cons(head(pr), tail(pr)))

# Variable fixnum index proven within `[0, count)`: enter the load block with no comparison, passing the tagged bits
# for an 8-byte lane (already the byte offset) or the untagged index otherwise. Leaves no block open; returns
# `(load-blk index-param . st)` like `xa-air-h2l-tvec-vidx-chk`.
# local
def xa_air_h2l_tvec_vidx_inb(ek, i_op, src, st):
    wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [i_op], st)
    sr = (
        wir
        if al_truthy(xa_air_h2l_tvec_bits_idx_p(ek))
        else xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3]], tail(wir))
    )
    brl = xa_air_h2l_fresh_blk(tail(sr))
    st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(brl), [head(sr)], src), tail(brl))
    pr = xa_air_h2l_fresh_val(st1)
    return cons(head(brl), cons(head(pr), tail(pr)))

# Bounds check of a constant non-negative index (past the count it branches to `tblk`). Leaves no block open;
# returns `(load-blk nil . st)`.
# local
def xa_air_h2l_tvec_cidx_chk(const_k, x_op, tblk, src, st):
    lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 3]], st)
    cr = xa_air_h2l_emit_fresh("b1", "l.ult", [[sym("imm-i"), const_k], [sym("var"), head(lr)]], tail(lr))
    brl = xa_air_h2l_fresh_blk(tail(cr))
    return cons(
        head(brl),
        cons(
            None,
            xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brl), None, tblk, None, src), tail(brl))
        )
    )

# Cold block `tblk` of a failed receiver guard: `rtn` on the original operands raises the exact type error.
# local
def xa_air_h2l_tvec_emit_trap_blk(tblk, rtn, x_op, i_op, src, st):
    return xa_air_h2l_close_trap_call(rtn, x_op, i_op, src, xa_air_h2l_open_blk(tblk, None, ["cold"], st))

# Close the open cold block with `rtn x i`, a runtime reader call on operands it rejects (it raises and never
# returns), then `unreachable`. Shared by the typed-vector and string reads.
def xa_air_h2l_close_trap_call(rtn, x_op, i_op, src, st):
    cr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], x_op, i_op], st)
    return xa_air_h2l_close_blk(xa_air_mk_term("unreachable", None, src, None), tail(cr))

# Finish a trap-form read in its load block: floats join the unboxed-f64 map, i32/u8 lanes become `tag0`
# fixnums directly in `dst`, and fixnum-consumed i64 lanes check 61-bit range with `l.mul.ovf` and trap `int`.
# local
def xa_air_h2l_tvec_ref_finish_tr(ek, er, dst, facts, attrs, st):
    if al_eq(ek, sym("f64")):
        return tail(xa_air_h2l_box_f64_to(head(er), dst, facts, attrs, st))
    elif al_eq(ek, sym("f32")):
        wr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[sym("var"), head(er)]], st)
        return tail(xa_air_h2l_box_f64_to(head(wr), dst, facts, attrs, tail(wr)))
    elif (al_eq(ek, sym("i64")) and al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elideu64(st)))):
        return xa_word_u64_put_map(dst, head(er), True, st)
    elif al_eq(ek, sym("i64")):
        src = xa_air_h2l_st_src(st)
        brt = xa_air_h2l_ensure_type_trap_blk("int", src, st)
        itblk = head(brt)
        sxv = xa_air_h2l_fresh_val(tail(brt))
        ovv = xa_air_h2l_fresh_val(tail(sxv))
        s1 = xa_air_h2l_emit(
            [[head(sxv), "i64"], [head(ovv), "b1"]],
            "l.mul.ovf",
            [[sym("var"), head(er)], [sym("imm-i"), 8]],
            None,
            tail(ovv)
        )
        bro = xa_air_h2l_fresh_blk(s1)
        s2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ovv), itblk, None, head(bro), None, src), tail(bro))
        s3 = xa_air_h2l_finish_local_trap_blk("int", itblk, src, s2)
        s4 = xa_air_h2l_open_blk(head(bro), None, None, s3)
        s5 = xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(sxv)]], [["tag0", True]], s4)
        return xa_air_h2l_st_set_kinds(s5, xa_sb_put(dst, "fix", xa_air_h2l_st_kmap(s5)), xa_air_h2l_st_dkmap(s5))
    else:
        xr = xa_air_h2l_emit_fresh(
            "i64",
            ("l.zext" if al_eq(ek, sym("u8")) else "l.sext"),
            [[sym("imm-type"), "i64"], [sym("var"), head(er)]],
            st
        )
        sr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(xr)], [sym("imm-i"), 3]], tail(xr))
        return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", True]], tail(sr))

# Checked typed element read whose slow path may return (an i64 lane, or `at` on an unproven receiver): every
# failing check calls `rtn` in one cold block that rejoins the fast path's result.
def xa_air_h2l_emit_tvec_ref_join(ek, rtn, x_op, i_op, known, const_k, known_fix, inb, dst, facts, attrs, st):
    src = xa_air_h2l_st_src(st)
    brs = xa_air_h2l_fresh_blk(st)
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    st1 = (
        tail(brj)
        if al_truthy(known)
        else xa_air_h2l_emit_subtag_guard(x_op, xa_air_h2l_tvec_subtag(ek), sblk, src, tail(brj))
    )
    st2 = (
        st1
        if ((not (const_k is None)) or al_truthy(known_fix))
        else xa_air_h2l_emit_fix_guard(i_op, sblk, src, st1)
    )
    bits_p = (xa_air_h2l_tvec_bits_idx_p(ek) if (const_k is None) else None)
    uir = (
        cons([sym("imm-i"), const_k], st2)
        if (not (const_k is None))
        else (
            lambda wir:
                (
                    lambda sr:
                        cons([sym("var"), head(sr)], tail(sr))
                )((
                        wir
                        if al_truthy(bits_p)
                        else xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3]], tail(wir))
                    ))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [i_op], st2))
    )
    ui_op = head(uir)
    bce = al_or(
        (al_bool((not (const_k is None))) if al_truthy(inb) else None),
        lambda: al_eq(inb, sym("var"))
    )
    st3 = (
        tail(uir)
        if al_truthy(bce)
        else (
            lambda lr0:
                (
                    lambda lr:
                        (
                            lambda bndr:
                                (
                                    lambda brf:
                                        (
                                            lambda __th_1:
                                                (
                                                    lambda __th_2:
                                                        xa_air_h2l_open_blk(head(brf), None, None, __th_2)
                                                )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), head(brf), None, sblk, None, src), __th_1))
                                        )(tail(brf))
                                )(xa_air_h2l_fresh_blk(tail(bndr)))
                        )(xa_air_h2l_emit_fresh("b1", "l.ult", [ui_op, [sym("var"), head(lr)]], tail(lr)))
                )((
                        xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr0)], [sym("imm-i"), 3]], tail(lr0))
                        if al_truthy(bits_p)
                        else lr0
                    ))
        )(xa_air_h2l_emit_fresh(
                "i64",
                "l.load",
                [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 3]],
                tail(uir)
            ))
    )
    er = xa_air_h2l_tvec_load_raw(ek, x_op, ui_op, const_k, st3)
    return xa_air_h2l_tvec_ref_finish(ek, rtn, x_op, i_op, er, sblk, jblk, src, dst, facts, attrs, tail(er))

# Unbox/validate lane value `x` for packed setter of kind `ek` and emit `l.storex`. For 8-byte lanes (`f64`/`i64`),
# `i-var` holds the tagged fixnum bits (byte offset, scale 1) matching `xa-air-h2l-tvec-load-raw`.
# local
def xa_air_h2l_emit_packed_set_store(ek, v, i_var, x, known_x, fail, src, st):
    ty = xa_air_h2l_tvec_ety(ek)
    sc0 = xa_air_h2l_tvec_scale(ek)
    sc = (1 if al_num_eq(sc0, 8) else sc0)
    if al_truthy(xa_air_h2l_tvec_float_p(ek)):
        fr = xa_air_h2l_unbox_f64_chk(x, known_x, fail, src, st)
        lane = (
            xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", [[sym("var"), head(fr)]], tail(fr))
            if al_eq(ek, sym("f32"))
            else fr
        )
        return xa_air_h2l_emit_facts(
            None,
            "l.storex",
            [
                [sym("imm-type"), ty],
                v,
                [sym("var"), i_var],
                [sym("imm-i"), sc],
                [sym("imm-i"), 11],
                [sym("var"), head(lane)]
            ],
            None,
            None,
            tail(lane)
        )
    elif (al_eq(ek, sym("i64")) and
        al_eq(xa_air_v_op_tag(x), sym("var")) and
        al_truthy(xa_sb_has_p(xa_air_v_op_arg1(x), xa_air_h2l_st_elideu64(st))) and
        (not (xa_word_u64_lookup_signed(x, st) is None))):
        return xa_air_h2l_emit_facts(
            None,
            "l.storex",
            [
                [sym("imm-type"), ty],
                v,
                [sym("var"), i_var],
                [sym("imm-i"), sc],
                [sym("imm-i"), 11],
                [sym("var"), xa_word_u64_lookup_signed(x, st)]
            ],
            None,
            None,
            st
        )
    else:
        s6 = (st if al_truthy(known_x) else xa_air_h2l_emit_fix_guard(x, fail, src, st))
        xw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x], s6)
        raw = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(xw)], [sym("imm-i"), 3]], tail(xw))
        lane = ((
            lambda ok:
                xa_air_h2l_emit_fresh("i8", "l.trunc", [[sym("imm-type"), "i8"], [sym("var"), head(raw)]], ok)
        )(xa_air_h2l_guard("l.ule", [[sym("var"), head(raw)], [sym("imm-i"), 255]], fail, src, tail(raw))) if al_eq(ek, sym("u8")) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_air_h2l_emit_fresh("i32", "l.trunc", [[sym("imm-type"), "i32"], [sym("var"), head(raw)]], __th_2)
                )(xa_air_h2l_guard("l.le", [[sym("var"), head(raw)], [sym("imm-i"), 2147483647]], fail, src, __th_1))
        )(xa_air_h2l_guard(
                "l.ge",
                [[sym("var"), head(raw)], [sym("imm-i"), -2147483648]],
                fail,
                src,
                tail(raw)
            )) if al_eq(ek, sym("i32")) else raw))
        return xa_air_h2l_emit_facts(
            None,
            "l.storex",
            [
                [sym("imm-type"), ty],
                v,
                [sym("var"), i_var],
                [sym("imm-i"), sc],
                [sym("imm-i"), 11],
                [sym("var"), head(lane)]
            ],
            None,
            None,
            tail(lane)
        )

# Inline certified affine packed vector setters (`rt_fbip_{i64,f64,i32,f32,u8}_vec_set`).
# Checks sandbox != 2, subtag (skipped if `known-v`), in-place ownership via `rt_w1d_vec_writable` (the nursery or
# current arena, or old space outside arenas: the exact test the FBIP routines apply, so large vectors stay inline;
# expanded inline on x86-64, zero privileged TC slot reads in user AIR!), non-negative in-bounds fixnum index, and raw
# lane value (consuming `f64-unbox-map` directly for f64/f32 so box allocation is elided). For 8-byte lanes (`i64`/`f64`),
# checks the tagged fixnum bits directly against `len << 3` and stores with scale 1, sharing the exact bounds expression
# and byte offset with `i64-vec-ref`/`f64-vec-ref`. Cold slow path re-boxes elided f64 if needed and delegates to the
# full FBIP routine for frozen/sandboxed/negative-index/fixnum-to-f64/error cases.
def xa_air_h2l_emit_packed_set(ek, args, known_v, known_i, known_x, dst, st):
    v = nth(1, args)
    idx = nth(2, args)
    x = nth(3, args)
    uv_x = (xa_air_h2l_lookup_unboxed_f64(x, st) if al_truthy(xa_air_h2l_tvec_float_p(ek)) else None)
    u64_x = (
        xa_word_u64_lookup_signed(x, st)
        if (al_eq(ek, sym("i64")) and
            al_eq(xa_air_v_op_tag(x), sym("var")) and
            al_truthy(xa_sb_has_p(xa_air_v_op_arg1(x), xa_air_h2l_st_elideu64(st))))
        else None
    )
    bits_p = xa_air_h2l_tvec_bits_idx_p(ek)
    src = xa_air_h2l_st_src(st)
    slow = xa_air_h2l_fresh_blk(st)
    fail = head(slow)
    join = xa_air_h2l_fresh_blk(tail(slow))
    sb = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        tail(join)
    )
    s0 = xa_air_h2l_guard("l.ne", [[sym("var"), head(sb)], [sym("imm-i"), 2]], fail, src, tail(sb))
    s1 = (
        s0
        if al_truthy(known_v)
        else xa_air_h2l_emit_subtag_guard(v, xa_air_h2l_tvec_subtag(ek), fail, src, s0)
    )
    vw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [v], s1)
    obj = xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("var"), head(vw)], [sym("imm-i"), 5]], tail(vw))
    owner = xa_air_h2l_emit_fresh(
        "i64",
        "call.rt",
        [[sym("imm-sym"), "rt_w1d_vec_writable"], [sym("var"), head(obj)]],
        tail(obj)
    )
    s3 = xa_air_h2l_guard("l.ne", [[sym("var"), head(owner)], [sym("imm-i"), 0]], fail, src, tail(owner))
    s4 = (s3 if al_truthy(known_i) else xa_air_h2l_emit_fix_guard(idx, fail, src, s3))
    iw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx], s4)
    i = (
        iw
        if al_truthy(bits_p)
        else xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(iw)], [sym("imm-i"), 3]], tail(iw))
    )
    lenr0 = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v, [sym("imm-i"), 3]], tail(i))
    lenr = (
        xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lenr0)], [sym("imm-i"), 3]], tail(lenr0))
        if al_truthy(bits_p)
        else lenr0
    )
    s5 = xa_air_h2l_guard("l.ult", [[sym("var"), head(i)], [sym("var"), head(lenr)]], fail, src, tail(lenr))
    s7 = xa_air_h2l_emit_packed_set_store(ek, v, head(i), x, (known_x if al_truthy(known_x) else al_bool((not (uv_x is None)))), fail, src, s5)
    s8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [xa_air_v_op_arg1(v)], src), s7)
    s9 = xa_air_h2l_open_blk(fail, None, ["cold"], s8)
    ret = ((
        lambda bx:
            xa_air_h2l_emit_fresh("val", "call.rt", [nth(0, args), v, idx, [sym("var"), head(bx)]], tail(bx))
    )(xa_air_h2l_box_f64_to(uv_x, None, None, None, s9)) if (not (uv_x is None)) else ((
        lambda bx:
            xa_air_h2l_emit_fresh("val", "call.rt", [nth(0, args), v, idx, [sym("var"), head(bx)]], tail(bx))
    )(xa_air_h2l_emit_fresh(
            "val",
            "call.rt",
            [[sym("imm-sym"), "rt_w1d_i64_to_val"], [sym("var"), u64_x]],
            s9
        )) if (not (u64_x is None)) else xa_air_h2l_emit_fresh("val", "call.rt", args, s9)))
    s10 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(ret)], src), tail(ret))
    return xa_air_h2l_open_blk(head(join), [[dst, "val", None]], None, s10)

# Reserved data-kinds key of the certificate table (a leading space keeps it apart from every legal data name).
def xa_air_wproof_tbl_key():
    return " wproof"

# Certificate table (function name -> entry) that `data-kinds` carries, or nil when the module has none.
def xa_air_wproof_tbl(dk):
    if (dk is None):
        return None
    else:
        return xa_sb_get_val(xa_air_wproof_tbl_key(), dk)

# Name of the guard-free twin of function `nm`.
def xa_air_wproof_twin_name(nm):
    return ("__air_u_" + nm)

# True for a worker symbol only a certified direct call may name: a twin (`__air_u_`) or an unchecked f64 worker.
def xa_air_wproof_worker_sym_p(s):
    return (
        al_or(string_eq_at(s, 0, "__air_u_"), lambda: string_eq_at(s, 0, "__air_lamu_"))
        if stringp(s)
        else None
    )

# Checked same-rep partner of worker symbol `s` (a twin's `<name>`, the raw-only `__air_lam_<name>_f64` of an
# unchecked f64 worker), else nil.
def xa_air_wproof_partner(s):
    if (not stringp(s)):
        return None
    elif al_truthy(string_eq_at(s, 0, "__air_u_")):
        return al_sub(s, 8, al_len(s))
    elif al_truthy(string_eq_at(s, 0, "__air_lamu_")):
        return ("__air_lam_" + al_sub(s, 11, al_len(s)))
    else:
        return None

# True when `n` is a canonical constant `K` the schema and the Pillar C arithmetic bound both accept.
def xa_air_wproof_k_ok_p(n):
    return xa_air_lin_ok_p(n)

# True when `c` is a peer coefficient `1 <= C <= 2^16`.
def xa_air_wproof_c_ok_p(c):
    return ((al_bool((c >= 1)) and al_bool((c <= 65536))) if al_truthy(xa_air_lin_ok_p(c)) else None)

# Insert `(k . c)` into the index-sorted term list `ts` (merging an equal index, dropping a zero sum); `acc` holds
# the passed smaller terms in reverse.
def xa_air_wproof_ins_term(k, c, ts, acc):
    if (ts is None):
        return xa_rev_prepend(acc, [cons(k, c)])
    elif al_num_eq(head(head(ts)), k):
        nc = (c + tail(head(ts)))
        if al_num_eq(nc, 0):
            return xa_rev_prepend(acc, tail(ts))
        else:
            return xa_rev_prepend(acc, cons(cons(k, nc), tail(ts)))
    elif (k < head(head(ts))):
        return xa_rev_prepend(acc, cons(cons(k, c), ts))
    else:
        return xa_air_wproof_ins_term(k, c, tail(ts), cons(head(ts), acc))

# Terms `ts` renamed through `ren` (root -> index; nil keeps indices) and sorted, or 'bad for an unmapped root or a
# coefficient outside the Pillar C bound.
def xa_air_wproof_canon_loop(ts, ren, acc):
    if (ts is None):
        return acc
    else:
        k0 = head(head(ts))
        k = (k0 if (ren is None) else xa_sb_get_val(k0, ren))
        c = tail(head(ts))
        if ((not numberp(k)) or (not al_truthy(xa_air_lin_ok_p(c)))):
            return sym("bad")
        else:
            return xa_air_wproof_canon_loop(tail(ts), ren, xa_air_wproof_ins_term(k, c, acc, None))

# Pillar C canonical form of normal form `e` (`(c0 . ((root . c) ...))`) after renaming roots through the peer map
# `ren` and sorting the terms by index: nil when a root has no peer or a constant or coefficient leaves the
# xa-air-lin-ok-p bound. Two facts are equal exactly when their canonical forms are `equal`.
def xa_air_wproof_lin_canon(e, ren):
    if ((e is None) or (not al_truthy(xa_air_lin_ok_p(head(e))))):
        return None
    else:
        ts = xa_air_wproof_canon_loop(tail(e), ren, None)
        if al_eq(ts, sym("bad")):
            return None
        else:
            return cons(head(e), ts)

# Coefficient of `root` in the Pillar C term list `ts`, 0 when absent.
def xa_air_wproof_coef(root, ts):
    if (ts is None):
        return 0
    elif al_equal(head(head(ts)), root):
        return tail(head(ts))
    else:
        return xa_air_wproof_coef(root, tail(ts))

# Peer terms of `len(r) = sign*(rest)` for the solved position `i`: each other root of `ts` mapped to its argument
# position through `pos` with coefficient `sign*c` (which must be a valid peer coefficient), sorted; 'bad otherwise.
def xa_air_wproof_solve_terms(ts, r, sign, pos, i, acc):
    if (ts is None):
        return acc
    elif al_equal(head(head(ts)), r):
        return xa_air_wproof_solve_terms(tail(ts), r, sign, pos, i, acc)
    else:
        j = xa_sb_get_val(head(head(ts)), pos)
        c = (sign * tail(head(ts)))
        if ((not numberp(j)) or al_num_eq(j, i) or (not al_truthy(xa_air_wproof_c_ok_p(c)))):
            return sym("bad")
        else:
            return xa_air_wproof_solve_terms(tail(ts), r, sign, pos, i, xa_air_wproof_ins_term(j, c, acc, None))

# Fact `(i . (K . terms))` the exact relation `d = 0` (a normal form over length roots) gives the parameter at
# position `i` whose argument root is `r`, peers mapped through `pos` (root -> first position): solvable only when
# `r` has coefficient +-1, every peer coefficient is in `1 .. 2^16`, at most 4 peers, and `K >= 0` without peers.
def xa_air_wproof_solve_at(d, r, i, pos):
    a = xa_air_wproof_coef(r, tail(d))
    if (not (al_num_eq(a, 1) or al_num_eq(a, -1))):
        return None
    else:
        sign = (-1 if al_num_eq(a, 1) else 1)
        k = (sign * head(d))
        cn = xa_air_wproof_solve_terms(tail(d), r, sign, pos, i, None)
        if al_eq(cn, sym("bad")):
            return None
        elif (not al_truthy(xa_air_wproof_k_ok_p(k))):
            return None
        elif ((cn is None) and (k < 0)):
            return None
        elif (xa_list_len(cn) > 4):
            return None
        else:
            return cons(i, cons(k, cn))

# Member test of a canonical `(I . canon)` fact in `fs`.
def xa_air_wproof_fact_mem_p(f, fs):
    if (fs is None):
        return None
    elif al_equal(head(fs), f):
        return True
    else:
        return xa_air_wproof_fact_mem_p(f, tail(fs))

# Facts of `a` that `b` also holds, in `a`'s order.
def xa_air_wproof_facts_and(a, b, acc):
    if (a is None):
        return reverse(acc)
    elif al_truthy(xa_air_wproof_fact_mem_p(head(a), b)):
        return xa_air_wproof_facts_and(tail(a), b, cons(head(a), acc))
    else:
        return xa_air_wproof_facts_and(tail(a), b, acc)

# True when every fact of `need` is in `have`.
def xa_air_wproof_facts_sub_p(need, have):
    if (need is None):
        return True
    elif al_truthy(xa_air_wproof_fact_mem_p(head(need), have)):
        return xa_air_wproof_facts_sub_p(tail(need), have)
    else:
        return None

# `fs` with each fact of `xs` it lacks appended (at most 16 facts are kept).
def xa_air_wproof_facts_union(fs, xs):
    if ((xs is None) or (xa_list_len(fs) >= 16)):
        return fs
    elif al_truthy(xa_air_wproof_fact_mem_p(head(xs), fs)):
        return xa_air_wproof_facts_union(fs, tail(xs))
    else:
        return xa_air_wproof_facts_union(xa_append_fast(fs, [head(xs)]), tail(xs))

# Map from each argument root of `roots` (a list, position order) to its first position.
def xa_air_wproof_pos_map(roots, i, acc):
    if (roots is None):
        return acc
    elif (stringp(head(roots)) and (not al_truthy(xa_sb_has_p(head(roots), acc)))):
        return xa_air_wproof_pos_map(tail(roots), al_wrap((i + 1)), xa_sb_put(head(roots), i, acc))
    else:
        return xa_air_wproof_pos_map(tail(roots), al_wrap((i + 1)), acc)

# Facts the relation `d = 0` gives every argument position `i..` of `rs` (remaining roots), consed onto `acc`.
def xa_air_wproof_solve_rel(d, rs, i, pos, acc):
    if (rs is None):
        return acc
    else:
        f = (xa_air_wproof_solve_at(d, head(rs), i, pos) if stringp(head(rs)) else None)
        return xa_air_wproof_solve_rel(d, tail(rs), al_wrap((i + 1)), pos, (acc if ((f is None) or al_truthy(xa_air_wproof_fact_mem_p(f, acc))) else cons(f, acc)))

# Facts every relation of `rels` gives the argument roots `roots` of one site.
def xa_air_wproof_solve_rels(rels, roots, pos, acc):
    if (rels is None):
        return reverse(acc)
    else:
        return xa_air_wproof_solve_rels(tail(rels), roots, pos, xa_air_wproof_solve_rel(head(rels), roots, 0, pos, acc))

# True when the relations `d1 = 0` and `d2 = 0` are the same equation (`d1 = d2` or `d1 = -d2` exactly).
def xa_air_wproof_rel_eq_p(d1, d2):
    if ((d1 is None) or (d2 is None)):
        return None
    else:
        a = xa_air_lin_sub(d1, d2, 0)
        b = xa_air_lin_sub(d1, xa_air_lin_sub(cons(0, None), d2, 0), 0)
        return (
            (pairp(a) and (al_bool(al_num_eq(head(a), 0)) and al_bool((tail(a) is None)))) or
            (pairp(b) and (al_bool(al_num_eq(head(b), 0)) and al_bool((tail(b) is None))))
        )

# Member test of relation `d` in `ds` (as the same equation).
def xa_air_wproof_rel_mem_p(d, ds):
    if (ds is None):
        return None
    elif al_truthy(xa_air_wproof_rel_eq_p(d, head(ds))):
        return True
    else:
        return xa_air_wproof_rel_mem_p(d, tail(ds))

# Relations of `a` that `b` also holds.
def xa_air_wproof_rels_and(a, b, acc):
    if (a is None):
        return reverse(acc)
    elif al_truthy(xa_air_wproof_rel_mem_p(head(a), b)):
        return xa_air_wproof_rels_and(tail(a), b, cons(head(a), acc))
    else:
        return xa_air_wproof_rels_and(tail(a), b, acc)

# `a` with each relation of `xs` it lacks appended, keeping at most 16 relations.
def xa_air_wproof_rels_union(a, xs):
    if ((xs is None) or (xa_list_len(a) >= 16)):
        return a
    elif ((head(xs) is None) or
        (tail(head(xs)) is None) or
        al_truthy(xa_air_wproof_rel_mem_p(head(xs), a))):
        return xa_air_wproof_rels_union(a, tail(xs))
    else:
        return xa_air_wproof_rels_union(xa_append_fast(a, [head(xs)]), tail(xs))

# Named fact of canonical form `cn`: `("len-lin" K (C peer) ...)`, peers named through parameter list `ps`, or
# `("shape" S)` for a `shape` fact.
def xa_air_wproof_named_fact(cn, ps):
    if al_truthy(xa_air_wproof_shape_p(cn)):
        return ["shape", nth(1, cn)]
    else:
        return cons("len-lin", cons(head(cn), xa_air_wproof_named_terms(tail(cn), ps, None)))

# `(C name)` peer terms of canonical terms `ts`, named through parameter list `ps`.
def xa_air_wproof_named_terms(ts, ps, acc):
    if (ts is None):
        return reverse(acc)
    else:
        return xa_air_wproof_named_terms(tail(ts), ps, cons([tail(head(ts)), xa_air_v_param_name(nth(head(head(ts)), ps))], acc))

# Refine/check substitution of the instructions `i..n-1` (`h.refine` and `h.check` results map to their source).
def xa_air_wproof_subst_insts(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        src = (xa_air_v_op_arg1(head(args)) if (al_equal(op, "h.refine") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else (xa_air_v_op_arg1(nth(1, args)) if (al_equal(op, "h.check") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) else None))
        return xa_air_wproof_subst_insts(insts, al_wrap((i + 1)), n, (
            xa_sb_put(head(head(dsts)), src, acc)
            if (stringp(src) and pairp(dsts) and (tail(dsts) is None))
            else acc
        ))

# Length-read map of the instructions `i..n-1`: result name -> `(root . kind)` by H2L's own read classification.
def xa_air_wproof_lenof_insts(insts, i, n, subst, valtbl, blocks, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        desc = xa_air_h2l_vs_desc(str(xa_air_inst_op(ins)), ins, subst, valtbl, blocks)
        kt = (None if (desc is None) else xa_air_h2l_vs_tag_kt(head(desc)))
        return xa_air_wproof_lenof_insts(insts, al_wrap((i + 1)), n, subst, valtbl, blocks, (
            acc
            if (kt is None)
            else xa_sb_put(head(head(xa_air_inst_dsts(ins))), cons(nth(1, desc), kt), acc)
        ))

# `subst` over every block of `blocks` from index `b` (no length-read scan).
# local
def xa_air_wproof_scan_subst_blks(blocks, b, nb, subst):
    if (b >= nb):
        return subst
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_wproof_scan_subst_blks(blocks, al_wrap((b + 1)), nb, xa_air_wproof_subst_insts(insts, 0, al_len(insts), subst))

# `lenof` over every block of `blocks` from index `b` using precomputed substitution `subst`.
# local
def xa_air_wproof_scan_lenof_blks(blocks, b, nb, valtbl, subst, lenof):
    if (b >= nb):
        return lenof
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_wproof_scan_lenof_blks(blocks, al_wrap((b + 1)), nb, valtbl, subst, xa_air_wproof_lenof_insts(insts, 0, al_len(insts), subst, valtbl, blocks, lenof))

# Analysis record `(vec fn blocks valtbl subst lenof preds rpo idom ctx ws succs dag-rnv)` of an AIR-H function; the
# substitution, length map, dense successor vector, and DAG rank vector are computed once before any query.
def xa_air_wproof_h_info(fn):
    return xa_air_wproof_h_info_opts(fn, True, True)

# Exact Pillar C normal form of AIR-H operand `op` in the function of analysis record `fi`, or nil.
def xa_air_wproof_h_eval(fi, op):
    return xa_air_lin_eval_stk([[1, op, 0]], 0, None, 0, fi[3], fi[2], fi[1], fi[4])

# True for a runtime routine that writes no heap memory a witness depends on (the ACR poll `rt_acr_poll` only yields).
def xa_air_wproof_safe_rt_p(cn):
    return (
        True
        if al_equal(cn, "rt_b_len")
        else al_or(
            xa_air_h2l_vs_tlen_rt_p(cn),
            lambda: (
                True
                if al_equal(cn, "rt_b_add")
                else (
                    True
                    if al_equal(cn, "rt_b_sub")
                    else (
                        True
                        if al_equal(cn, "rt_b_mul")
                        else (
                            True
                            if al_equal(cn, "rt_b_num_eq")
                            else (
                                True
                                if al_equal(cn, "rt_b_lt")
                                else (
                                    True
                                    if al_equal(cn, "rt_b_le")
                                    else (
                                        True
                                        if al_equal(cn, "rt_b_gt")
                                        else (
                                            True
                                            if al_equal(cn, "rt_b_ge")
                                            else (
                                                True
                                                if al_equal(cn, "rt_b_at")
                                                else al_or(
                                                    xa_air_h2l_vs_tref_rt_p(cn),
                                                    lambda: al_or(
                                                        xa_air_wproof_make_rt_p(cn),
                                                        lambda: (
                                                            al_equal(cn, "rt_add2") or
                                                            (
                                                                al_equal(cn, "rt_sub2") or
                                                                (
                                                                    al_equal(cn, "rt_mul2") or
                                                                    (
                                                                        al_equal(cn, "rt_b_vec_ref") or
                                                                        (
                                                                            al_equal(cn, "rt_b_f64_add") or
                                                                            (
                                                                                al_equal(cn, "rt_b_f64_sub") or
                                                                                (al_equal(cn, "rt_b_f64_mul") or (al_equal(cn, "rt_b_f64_div") or al_equal(cn, "rt_acr_poll")))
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

# True for a packed or plain vector constructor routine whose result has exactly its first argument's length.
def xa_air_wproof_make_rt_p(cn):
    return (
        al_equal(cn, "rt_b_f64_vec_make") or
        (
            al_equal(cn, "rt_b_i64_vec_make") or
            (
                al_equal(cn, "rt_b_f32_vec_make") or
                (al_equal(cn, "rt_b_i32_vec_make") or al_equal(cn, "rt_b_u8_vec_make"))
            )
        )
    )

# True when AIR-H or AIR-L instruction `ins` cannot invalidate a length relation: no direct, closure or unknown
# runtime call, no FBIP reuse, and no heap `write` in its op-table effect mask.
def xa_air_wproof_safe_inst_p(ins):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    info = xa_air_op_info(op)
    if al_equal(op, "call.rt"):
        return (
            (
                xa_air_wproof_safe_rt_p(str(xa_air_v_op_arg1(head(args))))
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                else None
            )
            if pairp(args)
            else None
        )
    elif (al_equal(op, "call") or
        al_equal(op, "call.u") or
        al_equal(op, "call.clo") or
        al_equal(op, "call.ext") or
        al_equal(op, "h.mv.call")):
        return None
    elif (info is None):
        return None
    elif (not numberp(nth(4, info))):
        return None
    else:
        return al_bool(al_num_eq((nth(4, info) & 2), 0))

# True when instructions `i..n-1` are all kill-free.
def xa_air_wproof_safe_insts_p(insts, i, n):
    if (i >= n):
        return True
    elif al_truthy(xa_air_wproof_safe_inst_p(al_vec_ref(insts, i))):
        return xa_air_wproof_safe_insts_p(insts, al_wrap((i + 1)), n)
    else:
        return None

# Relations that `br` condition `c-op` having value `truth` establishes on AIR-H: a true `h.num.eq A B` gives the
# exact `eval(A) - eval(B) = 0` when both sides normalize (exact promoting arithmetic only; `h.fx.*`, `h.eq` and
# ordered comparisons give none).
def xa_air_wproof_h_cond_rels(fi, c_op, truth):
    ins = (
        xa_air_h2l_vs_def_inst(xa_air_v_op_arg1(c_op), fi[2], fi[1])
        if (al_truthy(truth) and al_eq(xa_air_v_op_tag(c_op), sym("var")))
        else None
    )
    if ((ins is None) or
        (not al_equal(str(xa_air_inst_op(ins)), "h.num.eq")) or
        (not al_num_eq(xa_list_len(xa_air_inst_args(ins)), 2))):
        return None
    else:
        ea = xa_air_wproof_h_eval(fi, nth(0, xa_air_inst_args(ins)))
        eb = (None if (ea is None) else xa_air_wproof_h_eval(fi, nth(1, xa_air_inst_args(ins))))
        d = (None if (eb is None) else xa_air_lin_sub(ea, eb, 0))
        if (pairp(d) and pairp(tail(d))):
            return [d]
        else:
            return None

# Truth value the edge from `br` terminator arguments `targs` into the block named `bname` gives the condition:
# 't on the true target only, 'f on the false target only, else nil.
def xa_air_wproof_edge_truth(targs, bname):
    if ((not al_num_eq(xa_list_len(targs), 3)) or
        (not al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")))):
        return None
    else:
        tn = nth(1, nth(1, targs))
        fname = nth(1, nth(2, targs))
        if (al_equal(tn, bname) and (not al_equal(fname, bname))):
            return True
        elif (al_equal(fname, bname) and (not al_equal(tn, bname))):
            return sym("f")
        else:
            return None

# Relations the edge from block `p` into block `x` establishes (its `br` condition), read by the AIR-L patterns when
# `lvl` is set and by the AIR-H `h.num.eq` reader otherwise; none unless every witness origin of the condition (its
# length reads and their operands) reaches the branch kill-free, so a length read before a kill is never current.
def xa_air_wproof_edge_rels(fi, p, x, lvl):
    blocks = fi[1]
    term = xa_air_blk_term(al_vec_ref(blocks, p))
    targs = (None if (term is None) else xa_air_term_args(term))
    tr = (
        xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(blocks, x)))
        if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br"))
        else None
    )
    rs = (None if (tr is None) else (xa_air_wproof_l_cond_rels(fi, nth(0, targs), al_eq(tr, True)) if al_truthy(lvl) else xa_air_wproof_h_cond_rels(fi, nth(0, targs), al_eq(tr, True))))
    if (pairp(rs) and al_truthy(xa_air_wproof_ops_kf_p(fi, lvl, [nth(0, targs)], p, -1))):
        return rs
    else:
        return None

# Entry relations of block `x` from its predecessors `ps` given the entry relations `ins` (block -> list) of the
# blocks already walked; 'none when a predecessor is not walked yet (a back edge), else the intersection over every
# predecessor edge of `in(p)` plus the relation its branch establishes, both dropped when `p` holds a kill (the
# compared lengths may change before the branch).
def xa_air_wproof_preds_rels(fi, ps, x, ins, lvl, acc, first):
    if (ps is None):
        return acc
    else:
        p = head(ps)
        if (not (p in ins)):
            return sym("none")
        else:
            blk = al_vec_ref(fi[1], p)
            insts = xa_air_blk_insts(blk)
            safe = xa_air_wproof_safe_insts_p(insts, 0, al_len(insts))
            out = (
                xa_air_wproof_rels_union(ins.get(p), xa_air_wproof_edge_rels(fi, p, x, lvl))
                if al_truthy(safe)
                else None
            )
            return xa_air_wproof_preds_rels(fi, tail(ps), x, ins, lvl, (out if al_truthy(first) else xa_air_wproof_rels_and(acc, out, None)), None)

# Forward dataflow over the reverse postorder `rpo`: entry relations of every reached block (`in`, block -> list);
# the entry block and a block entered by an unwalked back edge start with none.
def xa_air_wproof_rels_walk(fi, rpo, lvl, ins):
    if (rpo is None):
        return ins
    else:
        x = head(rpo)
        ps = fi[5].get(x)
        r = (
            None
            if (al_num_eq(x, 0) or (ps is None))
            else xa_air_wproof_preds_rels(fi, ps, x, ins, lvl, None, True)
        )
        return xa_air_wproof_rels_walk(fi, tail(rpo), lvl, map_put(ins, x, (None if al_eq(r, sym("none")) else r)))

# W1 relation of the value `r` an AIR-H constructor defines: `len(r) = eval(N)` for `*-vec-make N fill`, `len(r) = k`
# for a `k`-element `h.vec.new`; nil otherwise.
def xa_air_wproof_h_ctor_rel(fi, r):
    ins = xa_air_h2l_vs_def_inst(r, fi[2], fi[1])
    op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    if al_equal(op, "h.vec.new"):
        return cons((0 - xa_list_len(args)), [cons(r, 1)])
    elif (al_equal(op, "call.rt") and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        al_truthy(xa_air_wproof_make_rt_p(str(xa_air_v_op_arg1(head(args)))))):
        en = xa_air_wproof_h_eval(fi, nth(1, args))
        if (en is None):
            return None
        else:
            return xa_air_lin_sub(cons(0, [cons(r, 1)]), en, 0)
    else:
        return None

# W1 relations of every argument root of `roots` whose constructor and length operands reach the site before
# instruction `i` of block `b` kill-free.
def xa_air_wproof_ctor_rels(fi, roots, lvl, b, i, acc):
    if (roots is None):
        return acc
    else:
        d0 = (None if (not stringp(head(roots))) else (xa_air_wproof_l_ctor_rel(fi, head(roots)) if al_truthy(lvl) else xa_air_wproof_h_ctor_rel(fi, head(roots))))
        d = (
            d0
            if (pairp(d0) and al_truthy(xa_air_wproof_ops_kf_p(fi, lvl, [[sym("var"), head(roots)]], b, i)))
            else None
        )
        return xa_air_wproof_ctor_rels(fi, tail(roots), lvl, b, i, (acc if (d is None) else xa_air_wproof_rels_union(acc, [d])))

# Argument roots of call operands `args` (position order): the substituted SSA name of a `var`, else nil.
def xa_air_wproof_arg_roots(args, subst, acc):
    if (args is None):
        return reverse(acc)
    else:
        return xa_air_wproof_arg_roots(tail(args), subst, cons(xa_air_h2l_vs_root(head(args), subst), acc))

# W1/W2 facts at the call in block `b` before instruction `i` (`-1` for terminator), skipping `shape-raw` when
# `need-shape-p` is nil (the callee has no struct shape needs).
# local
def xa_air_wproof_site_facts_opt(fi, b, i, args, ins, lvl, need_shape_p):
    insts = xa_air_blk_insts(al_vec_ref(fi[1], b))
    upto = (al_len(insts) if (i < 0) else i)
    roots = xa_air_wproof_arg_roots(args, fi[3], None)
    pos = xa_air_wproof_pos_map(roots, 0, {})
    r0 = (ins.get(b) if al_truthy(xa_air_wproof_safe_insts_p(insts, 0, upto)) else None)
    rels = xa_air_wproof_ctor_rels(fi, roots, lvl, b, i, r0)
    base = xa_air_wproof_solve_rels(rels, roots, pos, None)
    if al_truthy(need_shape_p):
        return xa_air_wproof_shape_raw(fi, roots, lvl, b, i, 0, base)
    else:
        return base

# W1/W2 facts at the call in block `b` whose instructions before position `i` (all of them for a terminator, `i` =
# -1) must be kill-free, with argument operands `args`, given the entry relations `ins` of the walk: the solved
# `len-lin` facts and, per argument, the raw `shape` atoms its constructor and dominating guards establish.
def xa_air_wproof_site_facts(fi, b, i, args, ins, lvl):
    return xa_air_wproof_site_facts_opt(fi, b, i, args, ins, lvl, True)

# Scan `insts[i..n)` collecting module call sites and witness-source bitmask (1: `h.num.eq`, 2: len ctor, 4: callee in `nm`).
# local
def xa_air_wproof_inst_sites_fl(insts, i: int, n: int, b: int, names, nm, acc, fl: int):
    if (i >= n):
        return cons(acc, fl)
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        cn = (xa_air_v_callee_name(args) if (al_equal(op, "call") or al_equal(op, "call.u")) else None)
        hit = (
            (
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                if al_truthy(xa_sb_has_p(cn, names))
                else None
            )
            if stringp(cn)
            else None
        )
        f1 = ((fl | 1) if al_equal(op, "h.num.eq") else ((fl | 2) if (al_equal(op, "h.vec.new") or
            (al_equal(op, "call.rt") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                al_truthy(xa_air_wproof_make_rt_p(str(xa_air_v_op_arg1(head(args))))))) else fl))
        f2 = ((f1 | 4) if (al_truthy(hit) and al_num_eq((f1 & 4), 0) and (not (nm.get(cn) is None))) else f1)
        return xa_air_wproof_inst_sites_fl(insts, al_wrap((i + 1)), n, b, names, nm, (cons([b, i, cn, tail(args)], acc) if al_truthy(hit) else acc), f2)

# Scan blocks `b..nb-1` collecting `(sites . flags)` in one pass for `xa-air-wproof-fn-sites`.
# local
def xa_air_wproof_blk_sites_fl(blocks, b: int, nb: int, names, nm, acc, fl: int):
    if (b >= nb):
        return cons(reverse(acc), fl)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_wproof_inst_sites_fl(insts, 0, al_len(insts), b, names, nm, acc, fl)
        a1 = head(r)
        f1 = tail(r)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        cn = (
            xa_air_v_callee_name(targs)
            if (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))
            else None
        )
        hit = (
            (
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))
                if al_truthy(xa_sb_has_p(cn, names))
                else None
            )
            if stringp(cn)
            else None
        )
        f2 = ((f1 | 4) if (al_truthy(hit) and al_num_eq((f1 & 4), 0) and (not (nm.get(cn) is None))) else f1)
        return xa_air_wproof_blk_sites_fl(blocks, al_wrap((b + 1)), nb, names, nm, (cons([b, -1, cn, tail(targs)], a1) if al_truthy(hit) else a1), f2)

# Attach nil facts to every site in `ss` when the caller has neither W1/W2 length sources nor any shape-needing callee.
# local
def xa_air_wproof_nil_sites(ss, acc):
    if (ss is None):
        return reverse(acc)
    else:
        s = head(ss)
        return xa_air_wproof_nil_sites(tail(ss), cons([s[0], s[1], s[2], s[3], None], acc))

# Sites of one function with their W1/W2 facts: `(vec b i callee args facts)`; `nm` maps a callee to the `shape`
# facts its struct guards need (xa-air-wproof-shape-needs).
def xa_air_wproof_fn_sites(fn, names, nm):
    blocks = xa_air_fn_blocks(fn)
    sr = xa_air_wproof_blk_sites_fl(blocks, 0, al_len(blocks), names, nm, None, 0)
    ss = head(sr)
    fl = tail(sr)
    if (ss is None):
        return None
    elif al_num_eq(fl, 0):
        return xa_air_wproof_nil_sites(ss, None)
    else:
        has_eq = al_bool((not al_num_eq((fl & 1), 0)))
        has_len = al_bool((not al_num_eq((fl & 3), 0)))
        has_sh = al_bool((not al_num_eq((fl & 4), 0)))
        fi = xa_air_wproof_h_info_opts(fn, has_eq, has_sh)
        ins = (xa_air_wproof_rels_walk(fi, fi[6], None, {}) if al_truthy(has_eq) else {})
        return xa_air_wproof_sites_facts_fl(fi, ss, ins, nm, has_len, None)

# Attach the W1/W2 facts of each site of `ss`, skipping length solving when `has-len` is nil and skipping `shape-raw`
# when the callee declares no struct shape needs in `nm`.
# local
def xa_air_wproof_sites_facts_fl(fi, ss, ins, nm, has_len, acc):
    if (ss is None):
        return reverse(acc)
    else:
        s = head(ss)
        cneeds = nm.get(s[2])
        fs = (xa_air_wproof_site_facts_opt(fi, s[0], s[1], s[3], ins, None, al_bool((not (cneeds is None)))) if al_truthy(has_len) else (None if (cneeds is None) else xa_air_wproof_shape_raw(fi, xa_air_wproof_arg_roots(s[3], fi[3], None), None, s[0], s[1], 0, None)))
        return xa_air_wproof_sites_facts_fl(fi, tail(ss), ins, nm, has_len, cons(
            [
                s[0],
                s[1],
                s[2],
                s[3],
                (
                    fs
                    if (cneeds is None)
                    else xa_air_wproof_facts_union(fs, xa_air_wproof_shape_up(cneeds, fs, None))
                )
            ],
            acc
        ))

# Candidate entry facts per callee: the intersection of the facts of every site that witnesses at least one, over
# the site lists `sl` (`(caller . sites)`), into `em` (callee -> facts).
def xa_air_wproof_entry_facts(sl, em):
    if (sl is None):
        return em
    else:
        return xa_air_wproof_entry_facts(tail(sl), xa_air_wproof_entry_sites(tail(head(sl)), em))

# Fold the sites `ss` of one caller into the candidate entry-fact map `em`.
def xa_air_wproof_entry_sites(ss, em):
    if (ss is None):
        return em
    else:
        s = head(ss)
        f = s[2]
        fs = xa_air_wproof_cooked(s[4], None)
        cur = em.get(f)
        return xa_air_wproof_entry_sites(tail(ss), (em if (fs is None) else (map_put(em, f, cons(sym("set"), fs)) if (cur is None) else map_put(em, f, cons(sym("set"), xa_air_wproof_facts_and(tail(cur), fs, None))))))

# True when argument `j` of every edge into block 0 (the loop back edges of a self-tail-recursive body) is the
# block-0 parameter `pn` itself, so an entry fact on it holds on every iteration.
def xa_air_wproof_back_id_p(blocks, b, nb, bname, j, pn):
    if (b >= nb):
        return True
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        eds = (None if (term is None) else xa_air_wproof_edges_to(xa_air_term_args(term), bname, None))
        if al_truthy(xa_air_wproof_args_id_p(eds, j, pn)):
            return xa_air_wproof_back_id_p(blocks, al_wrap((b + 1)), nb, bname, j, pn)
        else:
            return None

# Argument lists of the `blk-ref` operands of `ops` (switch arms included) that target the block named `bname`.
def xa_air_wproof_edges_to(ops, bname, acc):
    if (ops is None):
        return acc
    else:
        o = head(ops)
        if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) and al_equal(nth(1, o), bname)):
            return xa_air_wproof_edges_to(tail(ops), bname, cons(nth(2, o), acc))
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_air_wproof_edges_to(cons(nth(2, o), tail(ops)), bname, acc)
        else:
            return xa_air_wproof_edges_to(tail(ops), bname, acc)

# True when argument `j` of every argument list of `eds` is the variable `pn`.
def xa_air_wproof_args_id_p(eds, j, pn):
    if (eds is None):
        return True
    elif ((j < xa_list_len(head(eds))) and
        al_eq(xa_air_v_op_tag(nth(j, head(eds))), sym("var")) and
        al_equal(xa_air_v_op_arg1(nth(j, head(eds))), pn)):
        return xa_air_wproof_args_id_p(tail(eds), j, pn)
    else:
        return None

# True when fact `(I . (K . terms))` (or a `shape` fact on `I`) fits callee `fn`: every named position is a `val`
# entry parameter that each back edge into block 0 passes unchanged.
def xa_air_wproof_fact_fits_p(f, fn):
    return xa_air_wproof_idxs_fit_p((
        [head(f)]
        if al_truthy(xa_air_wproof_shape_p(tail(f)))
        else cons(head(f), xa_air_wproof_term_idxs(tail(tail(f)), None))
    ), fn)

# Indices of canonical terms `ts`.
def xa_air_wproof_term_idxs(ts, acc):
    if (ts is None):
        return reverse(acc)
    else:
        return xa_air_wproof_term_idxs(tail(ts), cons(head(head(ts)), acc))

# True when every index of `js` names a `val` block-0 parameter of `fn` that block 0's back edges keep.
def xa_air_wproof_idxs_fit_p(js, fn):
    if (js is None):
        return True
    else:
        blocks = xa_air_fn_blocks(fn)
        b0 = blocks[0]
        ps = xa_air_blk_params(b0)
        j = head(js)
        p = (nth(j, ps) if (j < xa_list_len(ps)) else None)
        return (
            (
                (
                    (
                        (
                            xa_air_wproof_idxs_fit_p(tail(js), fn)
                            if al_truthy(xa_air_wproof_back_id_p(blocks, 0, al_len(blocks), xa_air_blk_name(b0), j, xa_air_v_param_name(p)))
                            else None
                        )
                        if al_equal(xa_air_v_param_name(p), xa_air_v_param_name(nth(j, xa_air_fn_params(fn))))
                        else None
                    )
                    if al_equal(str(xa_air_v_param_type(p)), "val")
                    else None
                )
                if al_num_eq(xa_list_len(ps), xa_list_len(xa_air_fn_params(fn)))
                else None
            )
            if (not (p is None))
            else None
        )

# Facts of `fs` that fit callee `fn`.
def xa_air_wproof_fit_facts(fs, fn, acc):
    if (fs is None):
        return reverse(acc)
    elif al_truthy(xa_air_wproof_fact_fits_p(head(fs), fn)):
        return xa_air_wproof_fit_facts(tail(fs), fn, cons(head(fs), acc))
    else:
        return xa_air_wproof_fit_facts(tail(fs), fn, acc)

# Twin of AIR-H function `fn` with entry facts `efs`: `__air_u_<name>`, the same body, parameters and reps, no external
# entry attributes, the `ipa-owner` of `<name>` (backtraces) and `(wproof-body twin (entry (I . canon) ...))`.
def xa_air_wproof_mk_twin(fn, efs):
    attrs = xa_air_ipa_twin_attrs(xa_air_fn_attrs(fn))
    return xa_air_mk_fn(
        xa_air_wproof_twin_name(xa_air_fn_name(fn)),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        xa_air_fn_blocks(fn),
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        cons(
            ["wproof-body", ["twin", cons("entry", efs)]],
            cons(["ipa-owner", xa_air_ipa_origin_name(fn)], attrs)
        )
    )

# Entry facts `(I . canon)` of a twin function (its `wproof-body` attribute), nil for any other function.
def xa_air_wproof_twin_facts(fn):
    a = xa_air_v_get_attr(xa_air_fn_attrs(fn), "wproof-body")
    if (pairp(a) and pairp(tail(a)) and al_equal(head(tail(a)), "twin") and pairp(tail(tail(a)))):
        return tail(nth(1, tail(a)))
    else:
        return None

# Total instruction count of a lowered function (the twin trial metric).
def xa_air_wproof_ninsts(fn):
    return xa_air_wproof_ninsts_loop(xa_air_fn_blocks(fn), 0, 0)

# Instruction count of blocks `b..`.
def xa_air_wproof_ninsts_loop(blocks, b, acc):
    if (b >= al_len(blocks)):
        return acc
    else:
        return xa_air_wproof_ninsts_loop(blocks, al_wrap((b + 1)), al_wrap((acc + al_len(xa_air_blk_insts(al_vec_ref(blocks, b))))))

# Table entry `(vec role fp facts sites owner)`: `role` 'twin, 'base or 'seen, `fp` the pinned AIR-H text (nil when
# nothing relies on the body), `facts` a twin's entry facts, `sites` (`"b:i"` -> `(target wits)`), `owner` the twin
# of a base or the base of a twin.
def xa_air_wproof_entry(role, fn, facts, sites, owner):
    return [
        role,
        (xa_air_print_fn(fn) if (al_eq(role, sym("twin")) or pairp(sites) or stringp(owner)) else None),
        facts,
        sites,
        owner
    ]

# True when the guard-free twin of callee `fn` (entry facts `efs`) lowers to fewer AIR-L instructions than `fn` (after
# the AIR-L cleanup core when a `shape` fact folds guard branches, whose dead blocks only that cleanup removes).
def xa_air_wproof_trial_p(fn, efs, dk):
    tw = xa_air_wproof_mk_twin(fn, efs)
    tbl = xa_sb_put(
        xa_air_fn_name(tw),
        xa_air_wproof_entry(sym("twin"), tw, efs, None, xa_air_fn_name(fn)),
        xa_sb_put(xa_air_fn_name(fn), xa_air_wproof_entry(sym("seen"), fn, None, None, None), {})
    )
    dk1 = xa_sb_put(xa_air_wproof_tbl_key(), tbl, dk)
    sh = xa_air_wproof_any_shape_p(efs)
    l0 = xa_air_h2l_fn_with_data(fn, dk1)
    l1 = xa_air_h2l_fn_with_data(tw, dk1)
    if al_truthy(sh):
        return al_bool((xa_air_wproof_ninsts(xa_air_opt_l_fn_core(l1)) < xa_air_wproof_ninsts(xa_air_opt_l_fn_core(l0))))
    else:
        return al_bool((xa_air_wproof_ninsts(l1) < xa_air_wproof_ninsts(l0)))

# True for a twin candidate: an `-O2` (`loop-opt`) function with a loop header or a direct user call (a recursion),
# the kernels whose repeated checks a certified entry fact can remove (straight-line leaves and `-O1` code keep a
# single checked body).
def xa_air_wproof_loop_kernel_p(fn):
    return (
        xa_air_wproof_has_loop_p(xa_air_fn_blocks(fn), 0)
        if al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))
        else None
    )

# True when a block of `blocks` from index `b` carries the `loop-header` attribute or a direct `call`.
def xa_air_wproof_has_loop_p(blocks, b):
    if (b >= al_len(blocks)):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header")):
        return True
    elif al_truthy(xa_air_wproof_has_call_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0)):
        return True
    else:
        return xa_air_wproof_has_loop_p(blocks, al_wrap((b + 1)))

# True when an instruction of `insts` from index `i` is a direct `call`.
def xa_air_wproof_has_call_p(insts, i):
    if (i >= al_len(insts)):
        return None
    elif al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), "call"):
        return True
    else:
        return xa_air_wproof_has_call_p(insts, al_wrap((i + 1)))

# Twins worth building: callee -> entry facts, for each loop-kernel candidate of `ks` whose fitting facts are
# non-empty, whose twin name is free, and whose trial removes code.
def xa_air_wproof_pick_twins(ks, em, fm, dk, acc):
    if (ks is None):
        return acc
    else:
        f = head(ks)
        fn = fm.get(f)
        efs = (
            None
            if ((fn is None) or
                al_truthy(xa_sb_has_p(xa_air_wproof_twin_name(f), fm)) or
                (not al_truthy(xa_air_wproof_loop_kernel_p(fn))))
            else xa_air_wproof_fit_facts(tail(em.get(f)), fn, None)
        )
        return xa_air_wproof_pick_twins(tail(ks), em, fm, dk, (
            map_put(acc, f, efs)
            if (pairp(efs) and al_truthy(xa_air_wproof_trial_p(fn, efs, dk)))
            else acc
        ))

# W3 facts a twin body with entry facts `gefs` forwards at a site: for each entry fact of a caller parameter passed
# unchanged at callee position `I`, the same relation with every caller peer mapped to the callee position that
# receives it (`pos`), and a `shape` fact as it is; a fact whose peer reaches no position is not forwarded.
def xa_air_wproof_w3_facts(gefs, cps, roots, pos, acc):
    if (gefs is None):
        return acc
    else:
        gf = head(gefs)
        pn = xa_air_v_param_name(nth(head(gf), cps))
        i = (xa_sb_get_val(pn, pos) if stringp(pn) else None)
        sh = xa_air_wproof_shape_p(tail(gf))
        ren = (
            xa_air_wproof_peer_ren(tail(tail(gf)), cps, pos, {})
            if (numberp(i) and (not al_truthy(sh)))
            else None
        )
        cn = (None if (ren is None) else xa_air_wproof_lin_canon(cons(head(tail(gf)), tail(tail(gf))), ren))
        f = (cons(i, tail(gf)) if (al_truthy(sh) and numberp(i)) else (cons(i, cn) if (pairp(cn) and al_truthy(xa_air_wproof_term_idx_free_p(tail(cn), i))) else None))
        return xa_air_wproof_w3_facts(tail(gefs), cps, roots, pos, (acc if ((f is None) or al_truthy(xa_air_wproof_fact_mem_p(f, acc))) else cons(f, acc)))

# Peer renaming (caller parameter index -> callee position) of canonical terms `ts`, nil when a peer is not passed.
def xa_air_wproof_peer_ren(ts, cps, pos, acc):
    if (ts is None):
        return acc
    else:
        pn = xa_air_v_param_name(nth(head(head(ts)), cps))
        j = (xa_sb_get_val(pn, pos) if stringp(pn) else None)
        if numberp(j):
            return xa_air_wproof_peer_ren(tail(ts), cps, pos, map_put(acc, head(head(ts)), j))
        else:
            return None

# True when no term of `ts` names position `i`.
def xa_air_wproof_term_idx_free_p(ts, i):
    if (ts is None):
        return True
    elif al_num_eq(head(head(ts)), i):
        return None
    else:
        return xa_air_wproof_term_idx_free_p(tail(ts), i)

# Site key of block `b` and instruction index `i` (-1 for the terminator).
def xa_air_wproof_site_key(b, i):
    return (str(b) + (":" + str(i)))

# True when `fs` already holds at least one raw `("shape" "*" ...)` site atom set.
# local
def xa_air_wproof_has_raw_shape_p(fs):
    if (fs is None):
        return None
    elif (al_truthy(xa_air_wproof_shape_p(tail(head(fs)))) and al_equal(nth(1, tail(head(fs))), "*")):
        return True
    else:
        return xa_air_wproof_has_raw_shape_p(tail(fs))

# True when any site in `ss` calls a callee present in twin map `tw`.
# local
def xa_air_wproof_sites_hit_tw_p(ss, tw):
    if (ss is None):
        return None
    elif (head(ss)[2] in tw):
        return True
    else:
        return xa_air_wproof_sites_hit_tw_p(tail(ss), tw)

# Retargeted sites of one body: map `"b:i"` -> `(twin wits)` for each site of `ss` whose callee has a twin
# (`tw`: callee -> entry facts) and whose witnessed facts (W1/W2, plus the W3 facts of a twin body with entry facts
# `gefs` and parameters `cps`, only when the entry reaches the site kill-free in the twin's record `fi`) contain every entry fact of that
# twin, a `shape` entry fact by containment of its atoms.
def xa_air_wproof_retarget(ss, tw, gefs, cps, subst, fi, acc):
    return xa_air_wproof_retarget_fn_opt(ss, tw, gefs, cps, subst, fi, None, acc)

# `xa-air-wproof-retarget` with lazy `shape-raw` fallback via `fn` if a W3 twin carries a shape fact for a non-`nm` callee.
# local
def xa_air_wproof_retarget_fn_opt(ss, tw, gefs, cps, subst, fi, fn, acc):
    if (ss is None):
        return acc
    else:
        s = head(ss)
        efs = tw.get(s[2])
        if (efs is None):
            return xa_air_wproof_retarget_fn_opt(tail(ss), tw, gefs, cps, subst, fi, fn, acc)
        else:
            roots = xa_air_wproof_arg_roots(s[3], subst, None)
            w3 = (
                None
                if ((gefs is None) or (not al_truthy(xa_air_wproof_kf_p(fi, {}, 0, -1, s[0], s[1]))))
                else xa_air_wproof_w3_facts(gefs, cps, roots, xa_air_wproof_pos_map(roots, 0, {}), None)
            )
            sfs0 = s[4]
            sfs = (
                xa_air_wproof_shape_raw(
                    (xa_air_wproof_h_info(fn) if (fi is None) else fi),
                    roots,
                    None,
                    s[0],
                    s[1],
                    0,
                    sfs0
                )
                if ((not (fn is None)) and
                    al_truthy(xa_air_wproof_any_shape_p(efs)) and
                    (not al_truthy(xa_air_wproof_has_raw_shape_p(sfs0))))
                else sfs0
            )
            sfs1 = (
                xa_air_wproof_facts_union(sfs, xa_air_wproof_shape_up(efs, sfs, None))
                if ((gefs is None) and al_truthy(xa_air_wproof_any_shape_p(efs)))
                else sfs
            )
            have0 = xa_air_wproof_facts_union(sfs1, w3)
            have = xa_air_wproof_facts_union(have0, xa_air_wproof_shape_up(efs, have0, None))
            return xa_air_wproof_retarget_fn_opt(tail(ss), tw, gefs, cps, subst, fi, fn, (
                map_put(acc, xa_air_wproof_site_key(s[0], s[1]), [xa_air_wproof_twin_name(s[2]), xa_air_wproof_wits(efs, sfs1, None)])
                if al_truthy(xa_air_wproof_facts_sub_p(efs, have))
                else acc
            ))

# Witness entries `(I KIND FACT)` of entry facts `efs` (`w12` when a constructor or guard proved it, else `w3`).
def xa_air_wproof_wits(efs, w12, acc):
    if (efs is None):
        return reverse(acc)
    else:
        return xa_air_wproof_wits(tail(efs), w12, cons(
            [
                head(head(efs)),
                ("w12" if al_truthy(xa_air_wproof_fact_mem_p(head(efs), w12)) else "w3"),
                tail(head(efs))
            ],
            acc
        ))

# Retarget maps of every body: base `f` -> map, and twin `__air_u_f` -> map for the twins in `tw`, skipping callers with
# no call targeting `tw`.
def xa_air_wproof_all_sites(sl, fm, tw, acc):
    if (sl is None):
        return acc
    else:
        f = head(head(sl))
        ss = tail(head(sl))
        if (not al_truthy(xa_air_wproof_sites_hit_tw_p(ss, tw))):
            return xa_air_wproof_all_sites(tail(sl), fm, tw, acc)
        else:
            fn = fm.get(f)
            subst = xa_air_wproof_subst_of(fn)
            gefs = tw.get(f)
            bm = xa_air_wproof_retarget_fn_opt(ss, tw, None, None, subst, None, fn, {})
            a1 = (map_put(acc, f, bm) if (al_len(bm) > 0) else acc)
            return xa_air_wproof_all_sites(tail(sl), fm, tw, (
                a1
                if (gefs is None)
                else (
                    lambda tm:
                        (map_put(a1, xa_air_wproof_twin_name(f), tm) if (al_len(tm) > 0) else a1)
                )(xa_air_wproof_retarget_fn_opt(ss, tw, gefs, xa_air_fn_params(fn), subst, xa_air_wproof_h_info(fn), fn, {}))
            ))

# Refine/check substitution of AIR-H or AIR-L function `fn`, extended with its copy parameters
# (xa-air-wproof-param-alias).
def xa_air_wproof_subst_of(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    s0 = xa_air_wproof_scan_subst_blks(blocks, 0, nb, {})
    return xa_air_wproof_param_alias(blocks, 1, nb, xa_air_wproof_l_edges(blocks, 0, nb, {}), s0)

# `subst` extended, for blocks `b..nb-1` in order, with every parameter that each incoming edge binds to one same
# root (edges passing the parameter itself, the back edges of a loop that keeps it, are ignored): such a parameter
# always holds that root's value (a `body_0` copy of an entry parameter, say).
def xa_air_wproof_param_alias(blocks, b, nb, eds, subst):
    if (b >= nb):
        return subst
    else:
        blk = al_vec_ref(blocks, b)
        es = xa_sb_get_val(xa_air_blk_name(blk), eds)
        return xa_air_wproof_param_alias(blocks, al_wrap((b + 1)), nb, eds, (subst if (es is None) else xa_air_wproof_alias_ps(xa_air_blk_params(blk), 0, es, subst)))

# Alias the parameters `ps` (position `j` on) whose incoming arguments over edges `es` resolve to one root.
def xa_air_wproof_alias_ps(ps, j, es, subst):
    if (ps is None):
        return subst
    else:
        pn = xa_air_v_param_name(head(ps))
        r = (xa_air_wproof_alias_root(es, j, pn, subst, None) if stringp(pn) else None)
        return xa_air_wproof_alias_ps(tail(ps), al_wrap((j + 1)), es, (xa_sb_put(pn, r, subst) if stringp(r) else subst))

# The one root argument `j` of every edge of `es` resolves to (ignoring edges that pass `pn` itself), else nil.
def xa_air_wproof_alias_root(es, j, pn, subst, acc):
    if (es is None):
        return acc
    else:
        args = tail(head(es))
        a = (nth(j, args) if (j < xa_list_len(args)) else None)
        r = (
            xa_air_h2l_resolve_var(xa_air_v_op_arg1(a), subst, 0)
            if al_eq(xa_air_v_op_tag(a), sym("var"))
            else None
        )
        if (not stringp(r)):
            return None
        elif al_equal(r, pn):
            return xa_air_wproof_alias_root(tail(es), j, pn, subst, acc)
        elif ((acc is None) or al_equal(r, acc)):
            return xa_air_wproof_alias_root(tail(es), j, pn, subst, r)
        else:
            return None

# Twins (callee names) that retargeted sites of the bodies `ks` (`sm`: body -> retarget map) enter, added to `acc`.
def xa_air_wproof_targets(ks, sm, acc):
    if (ks is None):
        return acc
    else:
        m = sm.get(head(ks))
        return xa_air_wproof_targets(tail(ks), sm, (acc if (m is None) else xa_air_wproof_map_targets(map_keys(m), m, acc)))

# Twin targets of the retarget map `m` (keys `ks`), added to `acc`.
def xa_air_wproof_map_targets(ks, m, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_wproof_map_targets(tail(ks), m, map_put(acc, head(m.get(head(ks))), True))

# Least set of live twins: those a checked body enters, then those a live twin's body enters, until stable.
def xa_air_wproof_live(base_ks, sm, live):
    nl = xa_air_wproof_targets(xa_air_wproof_live_bodies(map_keys(live), None), sm, xa_air_wproof_targets(base_ks, sm, {}))
    if al_num_eq(al_len(nl), al_len(live)):
        return live
    else:
        return xa_air_wproof_live(base_ks, sm, nl)

# Twin names of `ks` as body keys.
def xa_air_wproof_live_bodies(ks, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_wproof_live_bodies(tail(ks), cons(head(ks), acc))

# Output function list (the live twins after every original function) and certificate table over `fns`.
def xa_air_wproof_assemble(fns, tw, sm, live, accf, tbl):
    if (fns is None):
        return cons(xa_append_fast(reverse(accf), xa_air_wproof_twins_of(reverse(accf), tw, live, None)), tbl)
    else:
        fn = head(fns)
        f = xa_air_fn_name(fn)
        tn = xa_air_wproof_twin_name(f)
        has_tw = xa_sb_has_p(tn, live)
        bs = sm.get(f)
        role = (
            sym("base")
            if (al_truthy(has_tw) or ((not (bs is None)) and (al_len(bs) > 0)))
            else sym("seen")
        )
        t1 = xa_sb_put(
            f,
            xa_air_wproof_entry(role, fn, None, (bs if ((not (bs is None)) and (al_len(bs) > 0)) else None), (tn if al_truthy(has_tw) else None)),
            tbl
        )
        if (not al_truthy(has_tw)):
            return xa_air_wproof_assemble(tail(fns), tw, sm, live, cons(fn, accf), t1)
        else:
            twn = xa_air_wproof_mk_twin(fn, tw.get(f))
            ts = sm.get(tn)
            return xa_air_wproof_assemble(tail(fns), tw, sm, live, cons(fn, accf), xa_sb_put(
                tn,
                xa_air_wproof_entry(sym("twin"), twn, tw.get(f), (ts if ((not (ts is None)) and (al_len(ts) > 0)) else None), f),
                t1
            ))

# Candidate entry facts (callee -> `('set . facts)`) of callees without a twin, from the sites of the caller bodies
# in `sl` that have a twin in `tw` (facts witnessed there by W1/W2 or forwarded by W3).
def xa_air_wproof_w3_cands(sl, fm, tw, em, nm):
    if (sl is None):
        return em
    else:
        g = head(head(sl))
        gefs = tw.get(g)
        fn = fm.get(g)
        return xa_air_wproof_w3_cands(tail(sl), fm, tw, (
            em
            if (gefs is None)
            else xa_air_wproof_w3_cand_sites(tail(head(sl)), tw, gefs, xa_air_fn_params(fn), xa_air_wproof_h_info(fn), em, nm)
        ), nm)

# Fold the sites `ss` of one twin body (entry facts `gefs`, parameters `cps`, analysis record `fi`) into the W3
# candidate map `em`; W3 counts only at a site the entry reaches kill-free, and `shape` facts are matched against the
# callee's needs (`nm`).
def xa_air_wproof_w3_cand_sites(ss, tw, gefs, cps, fi, em, nm):
    if (ss is None):
        return em
    else:
        s = head(ss)
        f = s[2]
        roots = xa_air_wproof_arg_roots(s[3], fi[3], None)
        w3 = (
            xa_air_wproof_w3_facts(gefs, cps, roots, xa_air_wproof_pos_map(roots, 0, {}), None)
            if al_truthy(xa_air_wproof_kf_p(fi, {}, 0, -1, s[0], s[1]))
            else None
        )
        h0 = xa_air_wproof_facts_union(s[4], w3)
        have = (
            xa_air_wproof_cooked(xa_air_wproof_facts_union(h0, xa_air_wproof_shape_up(nm.get(f), h0, None)), None)
            if (tw.get(f) is None)
            else None
        )
        cur = em.get(f)
        return xa_air_wproof_w3_cand_sites(tail(ss), tw, gefs, cps, fi, (em if (have is None) else (map_put(em, f, cons(sym("set"), have)) if (cur is None) else map_put(em, f, cons(sym("set"), xa_air_wproof_facts_and(tail(cur), have, None))))), nm)

# Live twins of the bases among `fns`, in module order (appended after every original function, so lifted-lambda
# numbering and `-g` names of the original functions do not move).
def xa_air_wproof_twins_of(fns, tw, live, acc):
    if (fns is None):
        return reverse(acc)
    elif al_truthy(xa_sb_has_p(xa_air_wproof_twin_name(xa_air_fn_name(head(fns))), live)):
        return xa_air_wproof_twins_of(tail(fns), tw, live, cons(xa_air_wproof_mk_twin(head(fns), tw.get(xa_air_fn_name(head(fns)))), acc))
    else:
        return xa_air_wproof_twins_of(tail(fns), tw, live, acc)

# Site lists `(caller . sites-with-facts)` of every function of `fns` (module function names `names`, callee `shape`
# needs `nm`).
def xa_air_wproof_site_lists(fns, names, nm, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_wproof_site_lists(tail(fns), names, nm, cons(cons(xa_air_fn_name(head(fns)), xa_air_wproof_fn_sites(head(fns), names, nm)), acc))

# Mark an optimized AIR-H function final (`h-final`), so the per-function pipeline lowers exactly the certified text.
def xa_air_wproof_mark_final(fn):
    if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final")):
        return fn
    else:
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            cons("h-final", xa_air_fn_attrs(fn))
        )

# Optimize and finalize the functions of one task `(fns . data-kinds)` in order.
def xa_air_wproof_final_chunk(task):
    return xa_air_wproof_final_loop(head(task), tail(task), None)

# Final AIR-H of each function of `fns` (`xa-air-opt-h-fn-dk`, then `h-final`), in order.
def xa_air_wproof_final_loop(fns, dk, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_wproof_final_loop(tail(fns), dk, cons(xa_air_wproof_mark_final(xa_air_opt_h_fn_dk(head(fns), dk)), acc))

# W3 rounds starting from Stage-A `sl-w` and `tw0`, computing site lists only for twins not already in `sl-w`.
# When `k` hits 0, still populate `sl` for any twins newly picked in the final round so their call sites retarget.
# local
def xa_air_wproof_w3_rounds_inc(sl, sl_m, fm, dk, tw, k, nm):
    sl1 = xa_air_wproof_sl_add_twins(map_keys(tw), fm, nm, sl_m, sl)
    if (k <= 0):
        return cons(tw, sl1)
    else:
        sl_m1 = xa_air_wproof_sl_keys(sl1, {})
        em = xa_air_wproof_w3_cands(sl1, fm, tw, {}, nm)
        ntw = (tw if al_num_eq(al_len(em), 0) else xa_air_wproof_pick_twins(map_keys(em), em, fm, dk, tw))
        if al_num_eq(al_len(ntw), al_len(tw)):
            return cons(tw, sl1)
        else:
            return xa_air_wproof_w3_rounds_inc(sl1, sl_m1, fm, dk, ntw, al_wrap((k - 1)), nm)

# Two-stage lazy certifier: finalizes only potential witness callers and struct-guard functions first, then only
# candidate loop-kernel callees in `em`, reusing Stage-A `nm`, `sl-w`, and `tw0` if any twin survives trial.
# local
def xa_air_wproof_certify_core(fns, data_kinds, keep_fin):
    fm0 = xa_air_wproof_fn_map_u(fns, {})
    sfs_m = xa_air_wproof_struct_set(fns, {})
    has_st = al_bool((al_len(sfs_m) > 0))
    sp = xa_air_wproof_stage_a_split(fns, fm0, sfs_m, has_st, None, None, None)
    stg = nth(0, sp)
    wcs = nth(1, sp)
    sfs = nth(2, sp)
    if (wcs is None):
        return cons(fns, data_kinds)
    else:
        fin_m0 = xa_air_wproof_final_h_map(stg, data_kinds, {})
        nm = (
            {}
            if (sfs is None)
            else xa_air_wproof_needs_map(xa_air_wproof_lookup_fns(sfs, fin_m0, None), {})
        )
        sl_w = xa_air_wproof_site_lists(xa_air_wproof_lookup_fns(wcs, fin_m0, None), fm0, nm, None)
        em = xa_air_wproof_entry_facts(sl_w, {})
        if al_num_eq(al_len(em), 0):
            return cons((xa_air_wproof_merge_final(fns, fin_m0, None) if al_truthy(keep_fin) else fns), data_kinds)
        else:
            eks = xa_air_wproof_free_keys(map_keys(em), fm0, None)
            pc = xa_air_wproof_pick_cands(eks, fm0, fin_m0, None)
            fin_m1 = (fin_m0 if (pc is None) else xa_air_wproof_final_h_map(pc, data_kinds, fin_m0))
            tw0 = xa_air_wproof_pick_twins(eks, em, fin_m1, data_kinds, {})
            if al_num_eq(al_len(tw0), 0):
                return cons((xa_air_wproof_merge_final(fns, fin_m1, None) if al_truthy(keep_fin) else fns), data_kinds)
            else:
                rest = xa_air_wproof_unfinalized(fns, fin_m1, None)
                fin_m2 = (fin_m1 if (rest is None) else xa_air_wproof_final_h_map(rest, data_kinds, fin_m1))
                fns1 = xa_air_wproof_merge_final(fns, fin_m2, None)
                wr = xa_air_wproof_w3_rounds_inc(sl_w, xa_air_wproof_sl_keys(sl_w, {}), fin_m2, data_kinds, tw0, 4, nm)
                tw = head(wr)
                sl = xa_air_wproof_sl_add_extra_shape(fns1, fin_m2, nm, tw, sfs_m, tail(wr))
                sm = xa_air_wproof_all_sites(sl, fin_m2, tw, {})
                live = xa_air_wproof_live(map_keys(fin_m2), sm, {})
                if al_num_eq(al_len(live), 0):
                    return cons((fns1 if al_truthy(keep_fin) else fns), data_kinds)
                else:
                    r = xa_air_wproof_assemble(fns1, tw, sm, live, None, {})
                    return cons(head(r), xa_sb_put(xa_air_wproof_tbl_key(), tail(r), data_kinds))

# Module-wide certifier on final AIR-H, run before any chunk split, slice split or LPT partition: `(fns . data-kinds)`
# with the live twins inserted and the certificate table under the reserved data-kinds key. A module without a
# certifiable site, or whose analysis keeps no twin, comes back unchanged (byte identity).
def xa_air_wproof_certify_fns(fns, data_kinds):
    return xa_air_wproof_certify_core(fns, data_kinds, None)

# Optimizing-pipeline certifier: identical to xa-air-wproof-certify-fns, except when no twin survives it retains any
# already-finalized `h-final` functions so the caller skips re-running `xa-air-opt-h-fn-dk` on them.
def xa_air_wproof_certify_fns_opt(fns, data_kinds):
    return xa_air_wproof_certify_core(fns, data_kinds, True)

# True for a W13-C claim fact the gate strips from parameters (`len-lin`, `shape`, the internal `cert` wrapper).
def xa_air_wproof_claim_p(f):
    return (
        (
            lambda h:
                (al_equal(h, "len-lin") or (al_equal(h, "shape") or al_equal(h, "cert")))
        )(str(head(f)))
        if pairp(f)
        else None
    )

# True when some parameter of `ps` carries a claim fact.
def xa_air_wproof_params_claim_p(ps):
    if (ps is None):
        return None
    elif al_truthy(xa_air_wproof_facts_claim_p(xa_air_v_param_facts(head(ps)))):
        return True
    else:
        return xa_air_wproof_params_claim_p(tail(ps))

# True when the fact list `fs` holds a claim fact.
def xa_air_wproof_facts_claim_p(fs):
    if (fs is None):
        return None
    elif al_truthy(xa_air_wproof_claim_p(head(fs))):
        return True
    else:
        return xa_air_wproof_facts_claim_p(tail(fs))

# Fact list `fs` without claim facts.
def xa_air_wproof_strip_facts(fs, acc):
    if (fs is None):
        return reverse(acc)
    elif al_truthy(xa_air_wproof_claim_p(head(fs))):
        return xa_air_wproof_strip_facts(tail(fs), acc)
    else:
        return xa_air_wproof_strip_facts(tail(fs), cons(head(fs), acc))

# Parameters `ps` (index `i` on) without claim facts, each `(I . canon)` of `efs` at its index added as a
# `("cert" FACT)` wrapper named through the parameter list `all`.
def xa_air_wproof_reparam(ps, i, efs, all, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        fs0 = xa_air_wproof_strip_facts(xa_air_v_param_facts(p), None)
        fs = xa_air_wproof_cert_facts(efs, i, all, fs0)
        return xa_air_wproof_reparam(tail(ps), al_wrap((i + 1)), efs, all, cons(([nth(0, p), nth(1, p)] if (fs is None) else [nth(0, p), nth(1, p), fs]), acc))

# Fact list `fs` plus the `cert` wrapper of every entry fact of `efs` on parameter index `i`.
def xa_air_wproof_cert_facts(efs, i, all, fs):
    if (efs is None):
        return fs
    elif al_num_eq(head(head(efs)), i):
        return xa_air_wproof_cert_facts(tail(efs), i, all, xa_append_fast(fs, [["cert", xa_air_wproof_named_fact(tail(head(efs)), all)]]))
    else:
        return xa_air_wproof_cert_facts(tail(efs), i, all, fs)

# Attribute list `attrs` without the internal `h-final` marker.
def xa_air_wproof_drop_final(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif al_equal(str(head(attrs)), "h-final"):
        return xa_air_wproof_drop_final(tail(attrs), acc)
    else:
        return xa_air_wproof_drop_final(tail(attrs), cons(head(attrs), acc))

# `fn` with parameter claims removed (and `efs` seeded as `cert` facts on the function and block-0 parameters) and
# without `h-final`; `fn` itself when nothing changes.
def xa_air_wproof_reshape(fn, efs):
    attrs = xa_air_fn_attrs(fn)
    hf = xa_air_v_has_attr_p(attrs, "h-final")
    blocks = xa_air_fn_blocks(fn)
    b0 = (blocks[0] if (al_len(blocks) > 0) else None)
    cp = (
        True
        if pairp(efs)
        else al_or(
            xa_air_wproof_params_claim_p(xa_air_fn_params(fn)),
            lambda: (xa_air_wproof_params_claim_p(xa_air_blk_params(b0)) if (not (b0 is None)) else None)
        )
    )
    if (not (al_truthy(hf) or al_truthy(cp))):
        return fn
    else:
        ps = xa_air_fn_params(fn)
        nps = (xa_air_wproof_reparam(ps, 0, efs, ps, None) if al_truthy(cp) else ps)
        nb0 = (
            b0
            if ((not al_truthy(cp)) or (b0 is None))
            else xa_air_mk_blk(
                xa_air_blk_id(b0),
                xa_air_blk_name(b0),
                xa_air_wproof_reparam(xa_air_blk_params(b0), 0, efs, ps, None),
                xa_air_blk_insts(b0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        )
        nblocks = (blocks if al_eq(nb0, b0) else xa_air_wproof_vec_with(blocks, 0, nb0))
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            nps,
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            nblocks,
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_wproof_drop_final(attrs, None)
        )

# Parameters `ps` without W13-C claim facts (C-F2: no `cert`, `len-lin` or `shape` fact reaches AIR-L); `ps` itself
# when none carries one.
def xa_air_wproof_strip_ps(ps):
    if al_truthy(xa_air_wproof_params_claim_p(ps)):
        return xa_air_wproof_reparam(ps, 0, None, ps, None)
    else:
        return ps

# Raw H2L blocks `(name params insts term attrs)` with claim facts (C-F2) stripped from their parameters and from
# their instructions' facts.
def xa_air_wproof_strip_raw(blks):
    if al_truthy(xa_air_wproof_raw_claim_p(blks)):
        return xa_air_wproof_strip_raw_loop(blks, None)
    else:
        return blks

# True when a raw block of `blks` has a parameter or an instruction with a claim fact.
def xa_air_wproof_raw_claim_p(blks):
    if (blks is None):
        return None
    elif (al_truthy(xa_air_wproof_params_claim_p(nth(1, head(blks)))) or
        al_truthy(xa_air_wproof_insts_claim_p(nth(2, head(blks))))):
        return True
    else:
        return xa_air_wproof_raw_claim_p(tail(blks))

# True when an instruction of the list `xs` carries a claim fact.
def xa_air_wproof_insts_claim_p(xs):
    if (not pairp(xs)):
        return None
    elif al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(head(xs)))):
        return True
    else:
        return xa_air_wproof_insts_claim_p(tail(xs))

# Instruction list `xs` with claim facts removed from every instruction.
def xa_air_wproof_strip_insts(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        x = head(xs)
        return xa_air_wproof_strip_insts(tail(xs), cons(
            (
                xa_air_mk_inst(
                    xa_air_inst_dsts(x),
                    xa_air_inst_op(x),
                    xa_air_inst_args(x),
                    xa_air_wproof_strip_facts(xa_air_inst_facts(x), None),
                    xa_air_inst_src(x),
                    xa_air_inst_attrs(x)
                )
                if al_truthy(xa_air_wproof_facts_claim_p(xa_air_inst_facts(x)))
                else x
            ),
            acc
        ))

# Strip loop of xa-air-wproof-strip-raw.
def xa_air_wproof_strip_raw_loop(blks, acc):
    if (blks is None):
        return reverse(acc)
    else:
        b = head(blks)
        return xa_air_wproof_strip_raw_loop(tail(blks), cons(
            [
                nth(0, b),
                xa_air_wproof_strip_ps(nth(1, b)),
                (
                    xa_air_wproof_strip_insts(nth(2, b), None)
                    if al_truthy(xa_air_wproof_insts_claim_p(nth(2, b)))
                    else nth(2, b)
                ),
                nth(3, b),
                nth(4, b)
            ],
            acc
        ))

# Copy of vector `v` with slot `i` replaced by `x`.
def xa_air_wproof_vec_with(v, i, x):
    return xa_air_list_to_vec(xa_air_wproof_vec_with_loop(v, al_wrap((al_len(v) - 1)), i, x, None))

# Slots `0..k` of `v` as a list, slot `i` replaced by `x`.
def xa_air_wproof_vec_with_loop(v, k, i, x, acc):
    if (k < 0):
        return acc
    else:
        return xa_air_wproof_vec_with_loop(v, al_wrap((k - 1)), i, x, cons((x if al_num_eq(k, i) else al_vec_ref(v, k)), acc))

# True when a call or tailcall of `fn` names a twin of `tbl` or, with `bases`, a function the table gave a twin.
def xa_air_wproof_refs_cert_p(fn, tbl, bases):
    blocks = xa_air_fn_blocks(fn)
    return xa_air_wproof_refs_blks(blocks, 0, al_len(blocks), tbl, bases)

# Scan of blocks `b..nb-1` for `xa-air-wproof-refs-cert-p`.
def xa_air_wproof_refs_blks(blocks, b, nb, tbl, bases):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        insts = xa_air_blk_insts(blk)
        return al_or(
            (
                xa_air_wproof_cert_callee_p(xa_air_v_callee_name(xa_air_term_args(term)), tbl, bases)
                if (not (term is None))
                else None
            ),
            lambda: al_or(
                xa_air_wproof_refs_insts(insts, 0, al_len(insts), tbl, bases),
                lambda: xa_air_wproof_refs_blks(blocks, al_wrap((b + 1)), nb, tbl, bases)
            )
        )

# Scan of instructions `i..n-1` for `xa-air-wproof-refs-cert-p`.
def xa_air_wproof_refs_insts(insts, i, n, tbl, bases):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        isv = vecp(ins)
        o0 = (ins[2] if al_truthy(isv) else xa_air_inst_op(ins))
        o = (o0 if stringp(o0) else str(o0))
        if ((al_equal(o, "call") or al_equal(o, "call.u")) and
            al_truthy(xa_air_wproof_cert_callee_p(xa_air_v_callee_name((ins[3] if al_truthy(isv) else xa_air_inst_args(ins))), tbl, bases))):
            return True
        else:
            return xa_air_wproof_refs_insts(insts, al_wrap((i + 1)), n, tbl, bases)

# True when callee name `cn` is a twin of the table `tbl` or, with `bases`, a base the table gave a twin. A user
# function whose name merely looks like a worker (`__air_u_x`) is an ordinary table entry and neither.
def xa_air_wproof_cert_callee_p(cn, tbl, bases):
    if ((not stringp(cn)) or
        ((bases is None) and
            (not ((al_len(cn) >= 8) and
                al_num_eq(al_at(cn, 0), 95) and
                al_truthy(string_eq_at(cn, 0, "__air_u_")))))):
        return None
    else:
        e = xa_sb_get_val(cn, tbl)
        return (
            (
                True
                if al_eq(e[0], sym("twin"))
                else ((al_eq(e[0], sym("base")) and stringp(e[4])) if al_truthy(bases) else None)
            )
            if (not (e is None))
            else None
        )

# First step of the H2L funnel (xa-air-h2l-fn-with-data): with no certificate table every claim is inert and no site
# is retargeted; with an entry whose pinned text differs from `fn`, or with no entry while `fn` calls a certified
# function or a twin (or a body certified with no retargeted site now names a twin), compilation stops (`wproof: <fn>
# changed after certification`); otherwise a twin gets its entry facts as `cert` facts and its certified struct
# guards folded (xa-air-l-worker-drop-guards), and every certified site of `fn` is retargeted with its clause.
def xa_air_wproof_gate(fn, data_map):
    tbl = xa_air_wproof_tbl(data_map)
    if (tbl is None):
        return xa_air_wproof_reshape(fn, None)
    else:
        nm = xa_air_fn_name(fn)
        e = xa_sb_get_val(nm, tbl)
        if (((e is None) and al_truthy(xa_air_wproof_refs_cert_p(fn, tbl, True))) or
            ((not (e is None)) and stringp(e[1]) and (not al_equal(e[1], xa_air_print_fn(fn)))) or
            ((not (e is None)) and
                al_eq(e[0], sym("seen")) and
                al_truthy(xa_air_wproof_refs_cert_p(fn, tbl, None)))):
            raise RuntimeError(("wproof: " + (nm + " changed after certification")))
        elif (e is None):
            return xa_air_wproof_reshape(fn, None)
        else:
            tw_p = al_eq(e[0], sym("twin"))
            f0 = xa_air_wproof_reshape(fn, (e[2] if al_truthy(tw_p) else None))
            f1 = (xa_air_l_worker_drop_guards(f0) if al_truthy(tw_p) else f0)
            if (e[3] is None):
                return f1
            else:
                return xa_air_wproof_retarget_fn(f1, e[3])

# `fn` with every site of the retarget map `sm` calling its twin and carrying the `(wproof ID (ops ...) (wit ...))`
# clause (an in-memory `wproof` attribute; no parser accepts it), and the function attribute `(wproof-calls T ...)`
# naming those twins, so AIR-L revalidation knows which callees are workers.
def xa_air_wproof_retarget_fn(fn, sm):
    blocks = xa_air_fn_blocks(fn)
    return xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        xa_air_fn_effects(fn),
        xa_air_fn_caps(fn),
        xa_air_list_to_vec(xa_air_wproof_rt_blks(blocks, 0, al_len(blocks), xa_air_fn_name(fn), sm, None)),
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        cons(
            cons("wproof-calls", map_keys(xa_air_wproof_map_targets(map_keys(sm), sm, {}))),
            xa_air_fn_attrs(fn)
        )
    )

# Retargeted copies of blocks `b..nb-1`.
def xa_air_wproof_rt_blks(blocks, b, nb, fname, sm, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        te = (None if (term is None) else sm.get(xa_air_wproof_site_key(b, -1)))
        nterm = (
            term
            if (te is None)
            else xa_air_mk_term(
                xa_air_term_op(term),
                xa_air_wproof_rt_args(xa_air_term_args(term), te),
                xa_air_term_src(term),
                xa_append_fast(
                    xa_air_term_attrs(term),
                    [xa_air_wproof_clause(fname, xa_air_wproof_site_key(b, -1), xa_air_term_args(term), te)]
                )
            )
        )
        return xa_air_wproof_rt_blks(blocks, al_wrap((b + 1)), nb, fname, sm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(xa_air_wproof_rt_insts(insts, 0, al_len(insts), b, fname, sm, None)),
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Retargeted copies of instructions `i..n-1` of block `b`.
def xa_air_wproof_rt_insts(insts, i, n, b, fname, sm, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(insts, i)
        k = xa_air_wproof_site_key(b, i)
        se = sm.get(k)
        return xa_air_wproof_rt_insts(insts, al_wrap((i + 1)), n, b, fname, sm, cons(
            (
                ins
                if (se is None)
                else xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_wproof_rt_args(xa_air_inst_args(ins), se),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_append_fast(xa_air_inst_attrs(ins), [xa_air_wproof_clause(fname, k, xa_air_inst_args(ins), se)])
                )
            ),
            acc
        ))

# Call operands `args` with the callee replaced by the twin of site entry `se`.
def xa_air_wproof_rt_args(args, se):
    return cons([xa_air_v_op_tag(head(args)), head(se)], tail(args))

# The `("wproof" (ID ("ops" V ...) ("wit" (I KIND FACT) ...)))` attribute of a retargeted site.
def xa_air_wproof_clause(fname, key, args, se):
    return [
        "wproof",
        [
            (fname + ("@" + key)),
            cons("ops", xa_air_wproof_op_names(tail(args), None)),
            cons("wit", nth(1, se))
        ]
    ]

# SSA names of the `var` operands of `args` (nil for any other operand).
def xa_air_wproof_op_names(args, acc):
    if (args is None):
        return reverse(acc)
    else:
        return xa_air_wproof_op_names(tail(args), cons(
            (xa_air_v_op_arg1(head(args)) if al_eq(xa_air_v_op_tag(head(args)), sym("var")) else None),
            acc
        ))

# `(C name)` peer terms of a named `len-lin` fact as a Pillar C term list over parameter names, starting from `ts`.
def xa_air_wproof_seed_terms(xs, ts):
    if al_eq(ts, sym("bad")):
        return sym("bad")
    elif (xs is None):
        return ts
    elif (not (pairp(head(xs)) and numberp(nth(0, head(xs))) and stringp(nth(1, head(xs))))):
        return sym("bad")
    else:
        return xa_air_wproof_seed_terms(tail(xs), xa_air_lin_add_term(nth(1, head(xs)), (0 - nth(0, head(xs))), ts, None))

# H2L consumer of a certified entry fact (`(cert FACT)` on parameter `pn`): seeds the H2L-local Pillar C bound state
# exactly as a true `h.num.eq` guard does (both differences through xa-air-lin-record-ge), and an exact length for a
# peer-free fact; anything else leaves `ml` unchanged.
def xa_air_wproof_seed_cert(pn, f, ml):
    if (not (pairp(f) and
        al_equal(head(f), "len-lin") and
        pairp(tail(f)) and
        numberp(nth(1, f)) and
        stringp(pn))):
        return ml
    else:
        k = nth(1, f)
        ts = xa_air_wproof_seed_terms(tail(tail(f)), [cons(pn, 1)])
        d1 = (None if al_eq(ts, sym("bad")) else cons((0 - k), ts))
        d2 = (None if (d1 is None) else xa_air_lin_sub(cons(0, None), d1, 0))
        ml1 = (ml if (d2 is None) else xa_air_lin_record_ge(d2, xa_air_lin_record_ge(d1, ml)))
        if ((tail(tail(f)) is None) and (k >= 0) and al_truthy(xa_air_lin_ok_p(k))):
            return xa_air_h2l_vs_set_exact(pn, "gen", k, xa_air_h2l_vs_raise(pn, k, ml1))
        else:
            return ml1

# Value paired with `k` in the association list `al`, else nil.
def xa_air_wproof_assoc(k, al):
    if (al is None):
        return None
    elif al_equal(head(head(al)), k):
        return tail(head(al))
    else:
        return xa_air_wproof_assoc(k, tail(al))

# Record `len(p) >= len(q) + c` (`c >= 1`) under ` lin+:q` for the offset-aware bound of xa-air-wproof-lin-add-off.
def xa_air_wproof_lin_put_off(p, q, c, ml):
    if ((p is None) or (q is None) or al_equal(p, q) or (not al_truthy(xa_air_lin_ok_p(c))) or (c < 1)):
        return ml
    else:
        k = (" lin+:" + q)
        cur = xa_sb_get_val(k, ml)
        old = xa_air_wproof_assoc(p, cur)
        if ((numberp(old) and (old >= c)) or (xa_list_len(cur) >= 16)):
            return ml
        else:
            return xa_sb_put(k, cons(cons(p, c), cur), ml)

# Offset-aware bound of `d = x + k` (`1 <= k <= 1024`, either operand order): for every `s` with `x < len(s)` and
# every recorded `len(p) >= len(s) + c` with `c >= k`, record `d < len(p)`; the sum neither wraps nor goes negative.
def xa_air_wproof_lin_add_off(op, ins, subst, valtbl, blocks, ml):
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    if (not ((al_equal(op, "h.fx.add") or al_equal(op, "h.add")) and
        al_num_eq(xa_list_len(args), 2) and
        pairp(dsts) and
        (tail(dsts) is None))):
        return ml
    else:
        kb = xa_air_h2l_bce_const(nth(1, args), valtbl, blocks)
        k = (xa_air_h2l_bce_const(nth(0, args), valtbl, blocks) if (kb is None) else kb)
        x = (nth(1, args) if (kb is None) else nth(0, args))
        xr = xa_air_h2l_vs_root(x, subst)
        bs = (None if (xr is None) else xa_sb_get_val(("B|" + xr), ml))
        if ((k is None) or
            (k < 1) or
            (k > 1024) or
            (bs is None) or
            (xa_sb_get_val(("Z|" + head(head(dsts))), ml) is None)):
            return ml
        else:
            return xa_air_wproof_off_ub(head(head(dsts)), k, bs, ml)

# Record `d < len(p)` for each `len(p) >= len(s) + c` (`c >= k`) of every `s` of `bs`.
def xa_air_wproof_off_ub(d, k, bs, ml):
    if (bs is None):
        return ml
    else:
        return xa_air_wproof_off_ub(d, k, tail(bs), xa_air_wproof_off_ub_one(d, k, xa_sb_get_val((" lin+:" + head(bs)), ml), ml))

# Record `d < len(p)` for each `(p . c)` of `ents` with `c >= k`.
def xa_air_wproof_off_ub_one(d, k, ents, ml):
    if (ents is None):
        return ml
    elif (tail(head(ents)) >= k):
        return xa_air_wproof_off_ub_one(d, k, tail(ents), xa_air_h2l_bce_add_ub(d, head(head(ents)), ml))
    else:
        return xa_air_wproof_off_ub_one(d, k, tail(ents), ml)

# Vector-family header subtags (plain vector and the packed families), whose count word sits at +3.
def xa_air_wproof_vec_subtag_p(k):
    return (
        numberp(k) and
        (
            al_bool(al_num_eq(k, 104)) or
            (
                al_bool(al_num_eq(k, 56)) or
                (
                    al_bool(al_num_eq(k, 88)) or
                    (al_bool(al_num_eq(k, 136)) or (al_bool(al_num_eq(k, 184)) or al_bool(al_num_eq(k, 248))))
                )
            )
        )
    )

# Block-parameter definitions (name -> `(block . position)`) of blocks `b..nb-1` using in-place `!map`.
# !unique: acc: !map, -> !map
def xa_air_wproof_l_pdefs(blocks, b, nb, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return acc
    else:
        return xa_air_wproof_l_pdefs(blocks, al_wrap((b + 1)), nb, xa_air_wproof_l_pdef_ps(xa_air_blk_params(al_vec_ref(blocks, b)), b, 0, acc))

# Definitions of the parameters `ps` (position `j` on) of block `b`.
# !unique: acc: !map, -> !map
def xa_air_wproof_l_pdef_ps(ps, b, j, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ps is None):
        return acc
    else:
        return xa_air_wproof_l_pdef_ps(tail(ps), b, al_wrap((j + 1)), map_put(acc, xa_air_v_param_name(head(ps)), cons(b, j)))

# Incoming edges (block name -> list of `(pred . args)`) of blocks `b..nb-1` using in-place `!map`.
# !unique: acc: !map, -> !map
def xa_air_wproof_l_edges(blocks, b, nb, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return acc
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_wproof_l_edges(blocks, al_wrap((b + 1)), nb, (acc if (term is None) else xa_air_wproof_l_edge_ops(xa_air_term_args(term), b, acc)))

# Record the `blk-ref` operands of `ops` (switch arms included) as incoming edges from block `b`.
# !unique: acc: !map, -> !map
def xa_air_wproof_l_edge_ops(ops, b, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ops is None):
        return acc
    else:
        o = head(ops)
        if al_eq(xa_air_v_op_tag(o), sym("blk-ref")):
            k = nth(1, o)
            return xa_air_wproof_l_edge_ops(tail(ops), b, map_put(acc, k, cons(cons(b, nth(2, o)), acc.get(k))))
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_air_wproof_l_edge_ops(cons(nth(2, o), tail(ops)), b, acc)
        else:
            return xa_air_wproof_l_edge_ops(tail(ops), b, acc)

# AIR-L analysis record: as xa-air-wproof-h-info, with slot 4 holding `(pdefs . edges)` instead of a length map.
def xa_air_wproof_l_info(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    cr = xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn))
    preds = nth(0, cr)
    rpo = nth(1, cr)
    sm = xa_air_wproof_succs_v(preds, 0, nb, xa_air_mk_vec_fill(nb, None))
    dag_rnv = (
        (
            lambda rnv:
                (rnv if al_truthy(xa_air_wproof_dag_p(sm, rnv, 0, nb)) else None)
        )(xa_air_opt_rpo_rank(rpo, nb))
        if (nb <= xa_air_opt_dense_cap())
        else None
    )
    return [
        fn,
        blocks,
        xa_air_fn_valtbl(fn),
        xa_air_wproof_subst_of(fn),
        cons(xa_air_wproof_l_pdefs(blocks, 0, nb, {}), xa_air_wproof_l_edges(blocks, 0, nb, {})),
        preds,
        rpo,
        nth(2, cr),
        -1,
        {},
        sm,
        dag_rnv
    ]

# Copy of AIR-L analysis record `fi` whose context block (slot 8, where a value word is used) is `b`.
def xa_air_wproof_fi_at(fi, b):
    return [
        fi[0],
        fi[1],
        fi[2],
        fi[3],
        fi[4],
        fi[5],
        fi[6],
        fi[7],
        b,
        fi[9],
        (fi[10] if (al_len(fi) > 10) else None),
        (fi[11] if (al_len(fi) > 11) else None)
    ]

# Copy of AIR-L analysis record `fi` with the worker set (slot 9) `ws`.
def xa_air_wproof_fi_ws(fi, ws):
    return [
        fi[0],
        fi[1],
        fi[2],
        fi[3],
        fi[4],
        fi[5],
        fi[6],
        fi[7],
        fi[8],
        ws,
        (fi[10] if (al_len(fi) > 10) else None),
        (fi[11] if (al_len(fi) > 11) else None)
    ]

# True when the value `v` is a fixnum on entry to block `b`: some block on its dominator chain is entered only
# through the true edge of `l.eq (l.and W 7) 0` where `W` is `v`'s value word (or an `l.or` of it with another word).
def xa_air_wproof_l_tag0_p(fi, v, b, steps):
    if ((not numberp(b)) or (b < 0) or (steps <= 0)):
        return None
    else:
        ps = fi[5].get(b)
        if (pairp(ps) and
            (tail(ps) is None) and
            al_truthy(xa_air_wproof_l_tag0_edge_p(fi, head(ps), b, v))):
            return True
        elif al_num_eq(b, 0):
            return None
        else:
            d = fi[7].get(b)
            if ((d is None) or al_num_eq(d, b)):
                return None
            else:
                return xa_air_wproof_l_tag0_p(fi, v, d, al_wrap((steps - 1)))

# True when the edge `p -> b` is the true edge of a fixnum tag test of `v`'s value word.
def xa_air_wproof_l_tag0_edge_p(fi, p, b, v):
    term = xa_air_blk_term(al_vec_ref(fi[1], p))
    targs = (None if (term is None) else xa_air_term_args(term))
    tr = (
        xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(fi[1], b)))
        if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br"))
        else None
    )
    c = (xa_air_wproof_l_def(fi, nth(0, targs)) if al_eq(tr, True) else None)
    ca = (None if (c is None) else xa_air_inst_args(c))
    a = (
        xa_air_wproof_l_def(fi, nth(0, ca))
        if ((not (c is None)) and
            al_equal(str(xa_air_inst_op(c)), "l.eq") and
            al_num_eq(xa_list_len(ca), 2) and
            al_truthy(xa_air_wproof_imm_p(nth(1, ca), 0)))
        else None
    )
    w = (
        xa_air_wproof_l_def(fi, nth(0, xa_air_inst_args(a)))
        if ((not (a is None)) and
            al_equal(str(xa_air_inst_op(a)), "l.and") and
            al_truthy(xa_air_wproof_imm_p(nth(1, xa_air_inst_args(a)), 7)))
        else None
    )
    vr = xa_air_h2l_vs_root(v, fi[3])
    if (w is None):
        return None
    elif al_equal(str(xa_air_inst_op(w)), "l.val.bits"):
        return al_equal(xa_air_h2l_vs_root(head(xa_air_inst_args(w)), fi[3]), vr)
    elif al_equal(str(xa_air_inst_op(w)), "l.or"):
        return xa_air_wproof_l_bits_of_p(fi, xa_air_inst_args(w), vr)
    else:
        return None

# True when one of the operands `ops` is the value word of root `vr`.
def xa_air_wproof_l_bits_of_p(fi, ops, vr):
    if (ops is None):
        return None
    elif al_truthy((
        lambda d:
            (
                al_bool((not (d is None))) and
                (
                    al_equal(str(xa_air_inst_op(d)), "l.val.bits") and
                    al_equal(xa_air_h2l_vs_root(head(xa_air_inst_args(d)), fi[3]), vr)
                )
            )
    )(xa_air_wproof_l_def(fi, head(ops)))):
        return True
    else:
        return xa_air_wproof_l_bits_of_p(fi, tail(ops), vr)

# Defining instruction of the root of AIR-L operand `op`, or nil (parameters, immediates).
def xa_air_wproof_l_def(fi, op):
    r = xa_air_h2l_vs_root(op, fi[3])
    if (r is None):
        return None
    else:
        return xa_air_h2l_vs_def_inst(r, fi[2], fi[1])

# Call target of `call.rt` instruction `ins`, else nil.
def xa_air_wproof_rt_name(ins):
    args = (None if (ins is None) else xa_air_inst_args(ins))
    if ((not (ins is None)) and
        al_equal(str(xa_air_inst_op(ins)), "call.rt") and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
        return str(xa_air_v_op_arg1(head(args)))
    else:
        return None

# True for an immediate operand `(i k)` with value `k`.
def xa_air_wproof_imm_p(op, k):
    return (
        al_eq(xa_air_v_op_tag(op), sym("imm-i")) and
        (numberp(xa_air_v_op_arg1(op)) and al_bool(al_num_eq(xa_air_v_op_arg1(op), k)))
    )

# Index of the block that defines root `r` of an AIR-L value, else -1.
def xa_air_wproof_l_def_blk(fi, r):
    ve = xa_air_v_val_entry(r, fi[2])
    vb = (nth(3, ve) if pairp(ve) else None)
    if numberp(vb):
        return vb
    else:
        return -1

# True when the value `x` is proven a vector-family object on entry to block `b`: some block on its dominator chain
# is entered only through the true edge of `l.eq (l.and (l.load X -5) 248) SUB` with a vector subtag `SUB`.
def xa_air_wproof_l_vec_p(fi, x, b, steps):
    if ((b < 0) or (steps <= 0)):
        return None
    else:
        ps = fi[5].get(b)
        hit = (
            (xa_air_wproof_l_subtag_edge_p(fi, head(ps), b, x) if (tail(ps) is None) else None)
            if pairp(ps)
            else None
        )
        if al_truthy(hit):
            return True
        elif al_num_eq(b, 0):
            return None
        else:
            d = fi[7].get(b)
            if ((d is None) or al_num_eq(d, b)):
                return None
            else:
                return xa_air_wproof_l_vec_p(fi, x, d, al_wrap((steps - 1)))

# True when root `x` carries a compiler-proven vector-family kind fact (a parameter or value fact H2L and the
# closed-world analysis maintain; no AIR-L pass weakens it), so its count word at +3 is its length.
def xa_air_wproof_l_vec_kind_p(fi, x):
    fs = xa_air_v_val_facts(x, fi[2])
    return al_or(
        xa_air_h2l_bce_mem_fact_p(["kind", "vec"], fs),
        lambda: al_or(
            xa_air_h2l_bce_mem_fact_p(["kind", "f64-vec"], fs),
            lambda: al_or(
                xa_air_h2l_bce_mem_fact_p(["kind", "i64-vec"], fs),
                lambda: al_or(
                    xa_air_h2l_bce_mem_fact_p(["kind", "f32-vec"], fs),
                    lambda: al_or(
                        xa_air_h2l_bce_mem_fact_p(["kind", "i32-vec"], fs),
                        lambda: xa_air_h2l_bce_mem_fact_p(["kind", "u8-vec"], fs)
                    )
                )
            )
        )
    )

# True when the edge `p -> b` is the true edge of a vector subtag test of `x`.
def xa_air_wproof_l_subtag_edge_p(fi, p, b, x):
    term = xa_air_blk_term(al_vec_ref(fi[1], p))
    targs = (None if (term is None) else xa_air_term_args(term))
    tr = (
        xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(fi[1], b)))
        if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br"))
        else None
    )
    c = (xa_air_wproof_l_def(fi, nth(0, targs)) if al_eq(tr, True) else None)
    ca = (None if (c is None) else xa_air_inst_args(c))
    a = (
        xa_air_wproof_l_def(fi, nth(0, ca))
        if ((not (c is None)) and
            al_equal(str(xa_air_inst_op(c)), "l.eq") and
            al_num_eq(xa_list_len(ca), 2) and
            al_eq(xa_air_v_op_tag(nth(1, ca)), sym("imm-i")) and
            al_truthy(xa_air_wproof_vec_subtag_p(xa_air_v_op_arg1(nth(1, ca)))))
        else None
    )
    h = (
        xa_air_wproof_l_def(fi, nth(0, xa_air_inst_args(a)))
        if ((not (a is None)) and
            al_equal(str(xa_air_inst_op(a)), "l.and") and
            al_truthy(xa_air_wproof_imm_p(nth(1, xa_air_inst_args(a)), 248)))
        else None
    )
    return (
        (
            (
                (
                    al_equal(xa_air_h2l_vs_root(nth(1, xa_air_inst_args(h)), fi[3]), x)
                    if al_truthy(xa_air_wproof_imm_p(nth(2, xa_air_inst_args(h)), -5))
                    else None
                )
                if al_num_eq(xa_list_len(xa_air_inst_args(h)), 3)
                else None
            )
            if al_equal(str(xa_air_inst_op(h)), "l.load")
            else None
        )
        if (not (h is None))
        else None
    )

# True when AIR-L value operand `op` is a fixnum by construction: a length routine result, an integer constant, an
# `l.fix.word`, a value H2L tagged `fix`, or a join parameter every incoming argument of which is one of those.
def xa_air_wproof_l_fix_p(fi, op):
    ins = xa_air_wproof_l_def(fi, op)
    r = xa_air_h2l_vs_root(op, fi[3])
    if (not (ins is None)):
        return xa_air_wproof_l_fix_def_p(ins)
    else:
        pd = (None if (r is None) else xa_sb_get_val(r, head(fi[4])))
        eds = (
            None
            if (pd is None)
            else xa_sb_get_val(xa_air_blk_name(al_vec_ref(fi[1], head(pd))), tail(fi[4]))
        )
        return (
            (xa_air_wproof_l_fix_eds_p(fi, eds, tail(pd)) if (not al_num_eq(head(pd), 0)) else None)
            if pairp(eds)
            else None
        )

# True when argument `j` of every incoming edge of `eds` has a fixnum-producing definition.
def xa_air_wproof_l_fix_eds_p(fi, eds, j):
    if (eds is None):
        return True
    elif al_truthy((
        lambda args:
            (
                (
                    lambda d:
                        (xa_air_wproof_l_fix_def_p(d) if (not (d is None)) else None)
                )(xa_air_wproof_l_def(fi, nth(j, args)))
                if (j < xa_list_len(args))
                else None
            )
    )(tail(head(eds)))):
        return xa_air_wproof_l_fix_eds_p(fi, tail(eds), j)
    else:
        return None

# True when AIR-L instruction `ins` always defines a fixnum (see xa-air-wproof-l-fix-p).
def xa_air_wproof_l_fix_def_p(ins):
    o = str(xa_air_inst_op(ins))
    cn = xa_air_wproof_rt_name(ins)
    return (
        True
        if al_equal(o, "l.fix.word")
        else (
            True
            if (al_equal(o, "h.const") and al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i")))
            else al_or(
                ((True if al_equal(cn, "rt_b_len") else xa_air_h2l_vs_tlen_rt_p(cn)) if stringp(cn) else None),
                lambda: xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix")
            )
        )
    )

# True when block `b` (where the result of the checked `l.{add,sub,mul}.ovf` instruction `ovf` is used) is dominated
# by that operation's no-overflow (false) flag edge: some block on `b`'s dominator chain is entered only through it.
def xa_air_wproof_l_noovf_p(fi, ovf, b):
    fl = nth(1, xa_air_inst_dsts(ovf))
    return (xa_air_wproof_l_noovf_at(fi, head(fl), b, 64) if pairp(fl) else None)

# Dominator walk of xa-air-wproof-l-noovf-p for flag name `flag` from block `b`.
def xa_air_wproof_l_noovf_at(fi, flag, b, steps):
    if ((not numberp(b)) or (b < 0) or (steps <= 0)):
        return None
    else:
        ps = fi[5].get(b)
        if (pairp(ps) and
            (tail(ps) is None) and
            al_truthy(xa_air_wproof_l_false_edge_p(fi, head(ps), b, flag))):
            return True
        elif al_num_eq(b, 0):
            return None
        else:
            d = fi[7].get(b)
            if ((d is None) or al_num_eq(d, b)):
                return None
            else:
                return xa_air_wproof_l_noovf_at(fi, flag, d, al_wrap((steps - 1)))

# True when the edge `p -> b` is the false edge of a `br` on the variable `flag`.
def xa_air_wproof_l_false_edge_p(fi, p, b, flag):
    term = xa_air_blk_term(al_vec_ref(fi[1], p))
    targs = (None if (term is None) else xa_air_term_args(term))
    return (
        al_bool((not (term is None))) and
        (
            al_equal(str(xa_air_term_op(term)), "br") and
            (
                al_eq(xa_air_wproof_edge_truth(targs, xa_air_blk_name(al_vec_ref(fi[1], b))), sym("f")) and
                (
                    al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, targs)), flag)
                )
            )
        )
    )

# Linear sum `ea + s*eb` of two normal forms (`s` = 1 or -1), nil past the Pillar C bound.
def xa_air_wproof_nf_add(ea, eb, s):
    if ((ea is None) or (eb is None)):
        return None
    elif al_num_eq(s, 1):
        return xa_air_lin_sub(ea, xa_air_lin_sub(cons(0, None), eb, 0), 0)
    else:
        return xa_air_lin_sub(ea, eb, 0)

# Normal form `k * e`, nil past the bound.
def xa_air_wproof_nf_scale(e, k, acc):
    if (e is None):
        return None
    else:
        return xa_air_wproof_nf_scale_ts(tail(e), k, (k * head(e)), None)

# Scale loop of xa-air-wproof-nf-scale over terms `ts`.
def xa_air_wproof_nf_scale_ts(ts, k, c0, acc):
    if (not al_truthy(xa_air_lin_ok_p(c0))):
        return None
    elif (ts is None):
        return cons(c0, reverse(acc))
    elif (not al_truthy(xa_air_lin_ok_p((k * tail(head(ts)))))):
        return None
    else:
        return xa_air_wproof_nf_scale_ts(tail(ts), k, c0, cons(cons(head(head(ts)), (k * tail(head(ts)))), acc))

# Exact normal form of the AIR-L `val` operand `op` (a fixnum value over length roots), or nil; `fuel` bounds the
# definition chain (joins evaluate every incoming argument and must agree).
def xa_air_wproof_l_eval(fi, op, fuel):
    r = xa_air_h2l_vs_root(op, fi[3])
    ins = (None if ((r is None) or (fuel <= 0)) else xa_air_h2l_vs_def_inst(r, fi[2], fi[1]))
    o = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    cn = xa_air_wproof_rt_name(ins)
    if ((r is None) or (fuel <= 0)):
        return None
    elif (ins is None):
        return xa_air_wproof_l_eval_param(fi, r, fuel)
    elif (al_equal(o, "h.const") and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) and
        al_truthy(xa_air_lin_ok_p(xa_air_v_op_arg1(head(args))))):
        return cons(xa_air_v_op_arg1(head(args)), None)
    elif (stringp(cn) and
        (al_equal(cn, "rt_b_len") or al_truthy(xa_air_h2l_vs_tlen_rt_p(cn))) and
        al_num_eq(xa_list_len(args), 2)):
        x = xa_air_h2l_vs_root(nth(1, args), fi[3])
        if (x is None):
            return None
        else:
            return cons(0, [cons(x, 1)])
    elif (stringp(cn) and
        al_num_eq(xa_list_len(args), 3) and
        (al_equal(cn, "rt_add2") or al_equal(cn, "rt_b_add"))):
        return xa_air_wproof_nf_add(xa_air_wproof_l_ev(fi, nth(1, args), fuel), xa_air_wproof_l_ev(fi, nth(2, args), fuel), 1)
    elif (stringp(cn) and
        al_num_eq(xa_list_len(args), 3) and
        (al_equal(cn, "rt_sub2") or al_equal(cn, "rt_b_sub"))):
        return xa_air_wproof_nf_add(xa_air_wproof_l_ev(fi, nth(1, args), fuel), xa_air_wproof_l_ev(fi, nth(2, args), fuel), -1)
    elif (stringp(cn) and
        al_num_eq(xa_list_len(args), 3) and
        (al_equal(cn, "rt_mul2") or al_equal(cn, "rt_b_mul"))):
        return xa_air_wproof_l_eval_mul(fi, nth(1, args), nth(2, args), fuel)
    elif (al_equal(o, "h.refine") and pairp(args)):
        return xa_air_wproof_l_ev(fi, head(args), fuel)
    elif al_equal(o, "l.fix.word"):
        e = xa_air_wproof_l_ieval(xa_air_wproof_fi_at(fi, xa_air_wproof_l_def_blk(fi, r)), head(args), al_wrap((fuel - 1)))
        if (pairp(e) and al_num_eq(head(e), 8)):
            return tail(e)
        else:
            return None
    else:
        return None

# Sub-evaluation step of xa-air-wproof-l-eval with one unit of fuel spent (keeps the walk tail-call shaped).
def xa_air_wproof_l_ev(fi, op, fuel):
    return xa_air_wproof_l_eval(fi, op, al_wrap((fuel - 1)))

# Sub-evaluation step of xa-air-wproof-l-ieval with one unit of fuel spent.
def xa_air_wproof_l_iev(fi, op, fuel):
    return xa_air_wproof_l_ieval(fi, op, al_wrap((fuel - 1)))

# Normal form of a multiplication by an integer constant (either operand order), or nil.
def xa_air_wproof_l_eval_mul(fi, a, b, fuel):
    ea = xa_air_wproof_l_eval(fi, a, al_wrap((fuel - 1)))
    eb = xa_air_wproof_l_eval(fi, b, al_wrap((fuel - 1)))
    if ((ea is None) or (eb is None)):
        return None
    elif (tail(ea) is None):
        return xa_air_wproof_nf_scale(eb, head(ea), None)
    elif (tail(eb) is None):
        return xa_air_wproof_nf_scale(ea, head(eb), None)
    else:
        return None

# Normal form of block parameter `r`: every incoming edge's argument at its position evaluates to one equal form.
def xa_air_wproof_l_eval_param(fi, r, fuel):
    pd = xa_sb_get_val(r, head(fi[4]))
    eds = (
        None
        if (pd is None)
        else xa_sb_get_val(xa_air_blk_name(al_vec_ref(fi[1], head(pd))), tail(fi[4]))
    )
    if ((eds is None) or al_num_eq(head(pd), 0)):
        return None
    else:
        return xa_air_wproof_l_eval_eds(fi, eds, tail(pd), fuel, None, True)

# Common normal form of argument `j` over incoming edges `eds`, or nil when one differs or does not evaluate.
def xa_air_wproof_l_eval_eds(fi, eds, j, fuel, acc, first):
    if (eds is None):
        return acc
    else:
        args = tail(head(eds))
        e = (
            xa_air_wproof_l_eval(fi, nth(j, args), al_wrap((fuel - 1)))
            if (j < xa_list_len(args))
            else None
        )
        if (e is None):
            return None
        elif (al_truthy(first) or al_equal(e, acc)):
            return xa_air_wproof_l_eval_eds(fi, tail(eds), j, fuel, e, None)
        elif al_truthy((
            lambda d:
                (pairp(d) and (al_bool(al_num_eq(head(d), 0)) and al_bool((tail(d) is None))))
        )(xa_air_lin_sub(e, acc, 0))):
            return xa_air_wproof_l_eval_eds(fi, tail(eds), j, fuel, acc, None)
        else:
            return None

# `(scale . form)` of the raw AIR-L `i64` operand `op`, whose value is `scale * form` (scale 8 for fixnum value words,
# 1 for raw counts), or nil. A checked `*.ovf` result counts only where its no-overflow edge dominates the context
# block (slot 8), and `l.shl 3` only over a small form that cannot wrap.
def xa_air_wproof_l_ieval(fi, op, fuel):
    ins = (None if (fuel <= 0) else xa_air_wproof_l_def(fi, op))
    o = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    if (ins is None):
        return None
    elif ((al_equal(o, "l.add.ovf") or al_equal(o, "l.sub.ovf") or al_equal(o, "l.mul.ovf")) and
        (not al_truthy(xa_air_wproof_l_noovf_p(fi, ins, fi[8])))):
        return None
    elif al_equal(o, "l.val.bits"):
        if (al_truthy(xa_air_wproof_l_fix_p(fi, head(args))) or
            al_truthy(xa_air_wproof_l_tag0_p(fi, head(args), fi[8], 64))):
            e = xa_air_wproof_l_eval(fi, head(args), al_wrap((fuel - 1)))
            if (e is None):
                return None
            else:
                return cons(8, e)
        else:
            return None
    elif (al_equal(o, "l.load") and
        al_num_eq(xa_list_len(args), 3) and
        al_truthy(xa_air_wproof_imm_p(nth(2, args), 3))):
        x = xa_air_h2l_vs_root(nth(1, args), fi[3])
        if ((not (x is None)) and
            (al_truthy(xa_air_wproof_l_vec_kind_p(fi, x)) or
                al_truthy(xa_air_wproof_l_vec_p(fi, x, xa_air_wproof_l_def_blk(fi, head(head(xa_air_inst_dsts(ins)))), 64)))):
            return cons(1, cons(0, [cons(x, 1)]))
        else:
            return None
    elif (al_equal(o, "l.shl") and al_truthy(xa_air_wproof_imm_p(nth(1, args), 3))):
        e = xa_air_wproof_l_iev(fi, head(args), fuel)
        if (pairp(e) and al_num_eq(head(e), 1) and al_truthy(xa_air_wproof_small_nf_p(tail(e)))):
            return cons(8, tail(e))
        else:
            return None
    elif (al_equal(o, "l.sar") and al_truthy(xa_air_wproof_imm_p(nth(1, args), 3))):
        e = xa_air_wproof_l_iev(fi, head(args), fuel)
        if (pairp(e) and al_num_eq(head(e), 8)):
            return cons(1, tail(e))
        else:
            return None
    elif (al_equal(o, "l.add.ovf") or al_equal(o, "l.sub.ovf") or al_equal(o, "l.add")):
        return xa_air_wproof_l_ieval_add(fi, o, args, fuel)
    elif al_equal(o, "l.mul.ovf"):
        return xa_air_wproof_l_ieval_mul(fi, args, fuel)
    else:
        return None

# `(scale . form)` of an AIR-L integer add or subtract: both operands at one scale, or an immediate (either order for
# an add) divisible by the scale; a wrapping `l.add` only over small length forms (no `i64` wrap is possible).
def xa_air_wproof_l_ieval_add(fi, o, args0, fuel):
    args = (
        [nth(1, args0), nth(0, args0)]
        if ((not al_equal(o, "l.sub.ovf")) and al_eq(xa_air_v_op_tag(nth(0, args0)), sym("imm-i")))
        else args0
    )
    ea = xa_air_wproof_l_ieval(fi, nth(0, args), al_wrap((fuel - 1)))
    b = nth(1, args)
    eb = (None if (ea is None) else ((
        lambda m:
            (
                cons(head(ea), cons(al_wrap((m // head(ea))), None))
                if (numberp(m) and
                    al_num_eq((m % head(ea)), 0) and
                    al_truthy(xa_air_lin_ok_p(al_wrap((m // head(ea))))))
                else None
            )
    )(xa_air_v_op_arg1(b)) if al_eq(xa_air_v_op_tag(b), sym("imm-i")) else xa_air_wproof_l_ieval(fi, b, al_wrap((fuel - 1)))))
    s = (-1 if al_equal(o, "l.sub.ovf") else 1)
    sum_2 = (
        None
        if ((eb is None) or (not al_num_eq(head(ea), head(eb))))
        else xa_air_wproof_nf_add(tail(ea), tail(eb), s)
    )
    if (sum_2 is None):
        return None
    elif (al_equal(o, "l.add") and (not al_truthy(xa_air_wproof_small_nf_p(sum_2)))):
        return None
    else:
        return cons(head(ea), sum_2)

# `(scale . form)` of a checked AIR-L multiply by an immediate (either order): `m * scale * form`, at scale 8 when that
# factor is a multiple of 8, else at scale 1.
def xa_air_wproof_l_ieval_mul(fi, args, fuel):
    a = nth(0, args)
    b = nth(1, args)
    imm_a = al_eq(xa_air_v_op_tag(a), sym("imm-i"))
    m = (xa_air_v_op_arg1(a) if al_truthy(imm_a) else (xa_air_v_op_arg1(b) if al_eq(xa_air_v_op_tag(b), sym("imm-i")) else None))
    e = (xa_air_wproof_l_iev(fi, (b if al_truthy(imm_a) else a), fuel) if numberp(m) else None)
    f = (0 if (e is None) else (m * head(e)))
    if ((e is None) or (not al_truthy(xa_air_lin_ok_p(f)))):
        return None
    elif al_num_eq((f % 8), 0):
        x = xa_air_wproof_nf_scale(tail(e), al_wrap((f // 8)), None)
        if (x is None):
            return None
        else:
            return cons(8, x)
    else:
        x = xa_air_wproof_nf_scale(tail(e), f, None)
        if (x is None):
            return None
        else:
            return cons(1, x)

# True for a normal form whose raw `i64` sum of two or `l.shl 3` scaling cannot wrap: at most 4 terms, coefficient
# magnitudes summing to at most 1024, and a Pillar C bounded constant (lengths stay below 2^48, value below 2^59).
def xa_air_wproof_small_nf_p(e):
    return (
        (
            al_bool((xa_air_wproof_small_ts_p(tail(e), 0) <= 1024))
            if al_truthy(xa_air_lin_ok_p(head(e)))
            else None
        )
        if (xa_list_len(tail(e)) <= 4)
        else None
    )

# Sum of the coefficient magnitudes of `ts` (from `acc`).
def xa_air_wproof_small_ts_p(ts, acc):
    if (ts is None):
        return acc
    else:
        return xa_air_wproof_small_ts_p(tail(ts), (acc + ((0 - tail(head(ts))) if (tail(head(ts)) < 0) else tail(head(ts)))))

# Relations the AIR-L condition `c-op` having value `truth` establishes (the H2L lowering patterns of `h.num.eq`).
def xa_air_wproof_l_cond_rels(fi, c_op, truth):
    ins = xa_air_wproof_l_def(fi, c_op)
    r = (xa_air_h2l_vs_root(c_op, fi[3]) if (ins is None) else None)
    if ((ins is None) and stringp(r)):
        return xa_air_wproof_l_join_rels(fi, r, truth)
    else:
        return xa_air_wproof_l_cmp_rels(fi, ins, truth)

# Relations of a `b1` join parameter `r`: those every incoming argument establishes with value `truth`.
def xa_air_wproof_l_join_rels(fi, r, truth):
    pd = xa_sb_get_val(r, head(fi[4]))
    eds = (
        None
        if (pd is None)
        else xa_sb_get_val(xa_air_blk_name(al_vec_ref(fi[1], head(pd))), tail(fi[4]))
    )
    if (eds is None):
        return None
    else:
        return xa_air_wproof_l_join_eds(fi, eds, tail(pd), truth, None, True)

# Intersection over incoming edges `eds` of the relations their argument `j` establishes.
def xa_air_wproof_l_join_eds(fi, eds, j, truth, acc, first):
    if (eds is None):
        return acc
    else:
        args = tail(head(eds))
        rs = (
            xa_air_wproof_l_cmp_rels(fi, xa_air_wproof_l_def(fi, nth(j, args)), truth)
            if (j < xa_list_len(args))
            else None
        )
        if (rs is None):
            return None
        else:
            return xa_air_wproof_l_join_eds(fi, tail(eds), j, truth, (rs if al_truthy(first) else xa_air_wproof_rels_and(acc, rs, None)), None)

# Relations of one AIR-L comparison instruction `ins` with value `truth`.
def xa_air_wproof_l_cmp_rels(fi0, ins, truth):
    fi = (
        fi0
        if (ins is None)
        else xa_air_wproof_fi_at(fi0, xa_air_wproof_l_def_blk(fi0, head(head(xa_air_inst_dsts(ins)))))
    )
    o = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    a = (xa_air_wproof_l_def(fi, nth(0, args)) if al_num_eq(xa_list_len(args), 2) else None)
    b = (xa_air_wproof_l_def(fi, nth(1, args)) if al_num_eq(xa_list_len(args), 2) else None)
    if (not al_num_eq(xa_list_len(args), 2)):
        return None
    elif (al_equal(o, "l.eq") and
        al_truthy(truth) and
        (not (a is None)) and
        (not (b is None)) and
        al_equal(str(xa_air_inst_op(a)), "l.val.bits") and
        al_equal(str(xa_air_inst_op(b)), "l.val.bits")):
        return xa_air_wproof_l_diff_rel(xa_air_wproof_l_eval(fi, head(xa_air_inst_args(a)), 32), xa_air_wproof_l_eval(fi, head(xa_air_inst_args(b)), 32))
    elif (al_equal(o, "l.eq") and al_truthy(truth)):
        ea = xa_air_wproof_l_ieval(fi, nth(0, args), 32)
        eb = xa_air_wproof_l_ieval(fi, nth(1, args), 32)
        if (pairp(ea) and pairp(eb) and al_num_eq(head(ea), head(eb))):
            return xa_air_wproof_l_diff_rel(tail(ea), tail(eb))
        else:
            return None
    elif (((al_equal(o, "l.ne") and al_truthy(truth)) or (al_equal(o, "l.eq") and (not al_truthy(truth)))) and
        al_truthy(xa_air_wproof_imm_p(nth(1, args), 7)) and
        (not (a is None)) and
        al_equal(str(xa_air_inst_op(a)), "l.val.bits")):
        q = xa_air_wproof_l_def(fi, head(xa_air_inst_args(a)))
        qa = (None if (q is None) else xa_air_inst_args(q))
        if (al_equal(xa_air_wproof_rt_name(q), "rt_b_num_eq") and al_num_eq(xa_list_len(qa), 3)):
            return xa_air_wproof_l_diff_rel(xa_air_wproof_l_eval(fi, nth(1, qa), 32), xa_air_wproof_l_eval(fi, nth(2, qa), 32))
        else:
            return None
    else:
        return None

# `(list ea - eb)` when both forms exist and the difference has a length term, else nil.
def xa_air_wproof_l_diff_rel(ea, eb):
    d = (None if ((ea is None) or (eb is None)) else xa_air_lin_sub(ea, eb, 0))
    if (pairp(d) and pairp(tail(d))):
        return [d]
    else:
        return None

# W1 relation of the AIR-L value `r` defined by a surviving `*-vec-make N fill` (`len(r) = eval(N)`), or by the
# lowered `h.vec.new` (a plain vector `l.alloc` with subtag 104 whose count word holds `k`: `len(r) = k`), else nil.
def xa_air_wproof_l_ctor_rel(fi, r):
    ins = xa_air_h2l_vs_def_inst(r, fi[2], fi[1])
    cn = xa_air_wproof_rt_name(ins)
    args = (None if (ins is None) else xa_air_inst_args(ins))
    k = (
        xa_air_wproof_vec_count(xa_air_wproof_obj_atoms(fi, r))
        if ((not (ins is None)) and al_equal(str(xa_air_inst_op(ins)), "l.tag"))
        else None
    )
    if numberp(k):
        return cons((0 - k), [cons(r, 1)])
    elif (stringp(cn) and al_truthy(xa_air_wproof_make_rt_p(cn)) and al_num_eq(xa_list_len(args), 3)):
        en = xa_air_wproof_l_eval(fi, nth(1, args), 32)
        if (en is None):
            return None
        else:
            return xa_air_lin_sub(cons(0, [cons(r, 1)]), en, 0)
    else:
        return None

# `(t . clause)` of the `wproof` attribute in an instruction or terminator attribute list, else nil.
def xa_air_wproof_clause_of(attrs):
    return xa_air_v_get_attr(attrs, "wproof")

# Attribute list `attrs` without its `wproof` clause.
def xa_air_wproof_drop_clause(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif (pairp(head(attrs)) and al_equal(str(head(head(attrs))), "wproof")):
        return xa_air_wproof_drop_clause(tail(attrs), acc)
    else:
        return xa_air_wproof_drop_clause(tail(attrs), cons(head(attrs), acc))

# Entry facts `(I . canon)` that the witness list `wits` (`(I KIND FACT)`) claims.
def xa_air_wproof_wit_facts(wits, acc):
    if (wits is None):
        return reverse(acc)
    else:
        w = head(wits)
        if (pairp(w) and
            numberp(nth(0, w)) and
            pairp(tail(w)) and
            pairp(tail(tail(w))) and
            pairp(nth(2, w))):
            return xa_air_wproof_wit_facts(tail(wits), cons(cons(nth(0, w), nth(2, w)), acc))
        else:
            return xa_air_wproof_wit_facts(tail(wits), cons(sym("bad"), acc))

# True when the site in block `b` (instruction `i`, -1 for the terminator) of the AIR-L function of record `fi`, with
# call operands `args` and `wproof` clause `cl`, re-derives every claimed fact from the final AIR-L: W1/W2 relations
# through xa-air-wproof-site-facts (a `shape` fact by containment of its atoms), and W3 only from the entry facts of a
# `(wproof-body twin ...)` function whose parameters block 0 never rebinds and whose entry reaches the site kill-free.
def xa_air_wproof_l_site_ok_p(fi, b, i, args, cl, ins):
    wits = (tail(nth(2, cl)) if (pairp(cl) and pairp(tail(cl)) and pairp(nth(2, cl))) else None)
    need = xa_air_wproof_wit_facts(wits, None)
    fn = fi[0]
    if ((need is None) or al_truthy(xa_air_wproof_fact_mem_p(sym("bad"), need))):
        return None
    else:
        w12 = xa_air_wproof_site_facts(fi, b, i, args, ins, True)
        gefs = xa_air_wproof_fit_facts(xa_air_wproof_twin_facts(fn), fn, None)
        roots = (None if (gefs is None) else xa_air_wproof_arg_roots(args, fi[3], None))
        w3 = (
            None
            if ((gefs is None) or (not al_truthy(xa_air_wproof_kf_p(fi, {}, 0, -1, b, i))))
            else xa_air_wproof_w3_facts(gefs, xa_air_fn_params(fn), roots, xa_air_wproof_pos_map(roots, 0, {}), None)
        )
        have = xa_air_wproof_facts_union(w12, w3)
        return xa_air_wproof_facts_sub_p(need, xa_air_wproof_facts_union(have, xa_air_wproof_shape_up(need, have, None)))

# Checked operands, callee and attributes of one AIR-L call site `(callee-op args attrs)`: unchanged when its clause
# re-derives (operand names refreshed in `ops`), else demoted to the checked same-rep partner without a clause;
# `strict` collects an error instead of demoting. Returns `(vec args attrs err)`.
def xa_air_wproof_l_site(fi, b, i, args, attrs, ins, strict):
    cn = xa_air_v_callee_name(args)
    cl = xa_air_wproof_clause_of(attrs)
    fname = xa_air_fn_name(fi[0])
    ok = (xa_air_wproof_l_site_ok_p(fi, b, i, tail(args), tail(cl), ins) if pairp(cl) else None)
    pt = xa_air_wproof_partner(cn)
    if al_truthy(ok):
        return [
            args,
            xa_append_fast(
                xa_air_wproof_drop_clause(attrs, None),
                [
                    [
                        "wproof",
                        [head(tail(cl)), cons("ops", xa_air_wproof_op_names(tail(args), None)), nth(2, tail(cl))]
                    ]
                ]
            ),
            None
        ]
    elif al_truthy(strict):
        return [
            args,
            attrs,
            ("[AIR verify] " + (fname + (": call of worker " + (cn + " without a valid (wproof ...) witness (C-U1/C-U2)"))))
        ]
    elif (pt is None):
        raise RuntimeError(("wproof: no same-rep demotion target for " + fname))
    else:
        return [cons([xa_air_v_op_tag(head(args)), pt], tail(args)), xa_air_wproof_drop_clause(attrs, None), None]

# True when operands `args` of opcode `op` are a direct call of a worker in `ws` (the twins the gate retargeted this
# function to, plus every module twin for the backstop); a merely worker-named user function is never a worker.
def xa_air_wproof_worker_call_p(op, args, ws):
    return (
        (
            (
                xa_sb_has_p(xa_air_v_callee_name(args), ws)
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                else None
            )
            if pairp(args)
            else None
        )
        if (al_equal(op, "call") or
            al_equal(op, "call.u") or
            al_equal(op, "tailcall") or
            al_equal(op, "tailcall.u"))
        else None
    )

# Worker set of function `fn`: the targets its `wproof-calls` attribute names, added to `acc`.
def xa_air_wproof_fn_workers(fn, acc):
    return xa_air_wproof_names_set(xa_air_wproof_calls_of(fn), acc)

# Names of the `wproof-calls` attribute of `fn`.
def xa_air_wproof_calls_of(fn):
    return xa_air_wproof_attr_tail(xa_air_fn_attrs(fn), "wproof-calls")

# Tail (after the key) of the first list attribute `(key ...)` of `attrs`, else nil.
def xa_air_wproof_attr_tail(attrs, k):
    if (attrs is None):
        return None
    elif (pairp(head(attrs)) and al_equal(str(head(head(attrs))), k)):
        return tail(head(attrs))
    else:
        return xa_air_wproof_attr_tail(tail(attrs), k)

# Set `acc` with every string of `xs` added.
def xa_air_wproof_names_set(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_wproof_names_set(tail(xs), (xa_sb_put(head(xs), True, acc) if stringp(head(xs)) else acc))

# True when some instruction or terminator of `fn` calls a worker of `ws` or carries a `wproof` clause.
def xa_air_wproof_l_has_sites_p(fn, ws):
    blocks = xa_air_fn_blocks(fn)
    return xa_air_wproof_l_has_blks(blocks, 0, al_len(blocks), ws)

# Scan of blocks `b..nb-1` for xa-air-wproof-l-has-sites-p.
def xa_air_wproof_l_has_blks(blocks, b, nb, ws):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        insts = xa_air_blk_insts(blk)
        return al_or(
            (
                al_or(
                    xa_air_wproof_worker_call_p(str(xa_air_term_op(term)), xa_air_term_args(term), ws),
                    lambda: pairp(xa_air_wproof_clause_of(xa_air_term_attrs(term)))
                )
                if (not (term is None))
                else None
            ),
            lambda: al_or(
                xa_air_wproof_l_has_insts(insts, 0, al_len(insts), ws),
                lambda: xa_air_wproof_l_has_blks(blocks, al_wrap((b + 1)), nb, ws)
            )
        )

# Scan of instructions `i..n-1` for xa-air-wproof-l-has-sites-p.
def xa_air_wproof_l_has_insts(insts, i, n, ws):
    if (i >= n):
        return None
    elif al_truthy((
        lambda ins:
            al_or(
                xa_air_wproof_worker_call_p(str(xa_air_inst_op(ins)), xa_air_inst_args(ins), ws),
                lambda: pairp(xa_air_wproof_clause_of(xa_air_inst_attrs(ins)))
            )
    )(al_vec_ref(insts, i))):
        return True
    else:
        return xa_air_wproof_l_has_insts(insts, al_wrap((i + 1)), n, ws)

# Checked copies of instructions `i..n-1` of block `b`: `(insts . errs)`.
def xa_air_wproof_l_insts(fi, insts, i, n, b, ins, strict, acc, errs):
    if (i >= n):
        return cons(reverse(acc), errs)
    else:
        x = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(x))
        args = xa_air_inst_args(x)
        site = al_or(
            xa_air_wproof_worker_call_p(op, args, fi[9]),
            lambda: pairp(xa_air_wproof_clause_of(xa_air_inst_attrs(x)))
        )
        r = (
            xa_air_wproof_l_site(fi, b, i, args, xa_air_inst_attrs(x), ins, strict)
            if al_truthy(site)
            else None
        )
        return xa_air_wproof_l_insts(fi, insts, al_wrap((i + 1)), n, b, ins, strict, cons(
            (
                x
                if (r is None)
                else xa_air_mk_inst(
                    xa_air_inst_dsts(x),
                    xa_air_inst_op(x),
                    r[0],
                    xa_air_inst_facts(x),
                    xa_air_inst_src(x),
                    r[1]
                )
            ),
            acc
        ), (cons(r[2], errs) if ((not (r is None)) and stringp(r[2])) else errs))

# Checked copies of blocks `b..nb-1`: `(blocks . errs)`.
def xa_air_wproof_l_blks(fi, b, nb, ins, strict, acc, errs):
    if (b >= nb):
        return cons(reverse(acc), errs)
    else:
        blk = al_vec_ref(fi[1], b)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_wproof_l_insts(fi, insts, 0, al_len(insts), b, ins, strict, None, errs)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        tsite = (
            al_or(
                xa_air_wproof_worker_call_p(top, xa_air_term_args(term), fi[9]),
                lambda: pairp(xa_air_wproof_clause_of(xa_air_term_attrs(term)))
            )
            if (not (term is None))
            else None
        )
        tr = (
            xa_air_wproof_l_site(fi, b, -1, xa_air_term_args(term), xa_air_term_attrs(term), ins, strict)
            if al_truthy(tsite)
            else None
        )
        nterm = (
            term
            if (tr is None)
            else xa_air_mk_term(xa_air_term_op(term), tr[0], xa_air_term_src(term), tr[1])
        )
        return xa_air_wproof_l_blks(fi, al_wrap((b + 1)), nb, ins, strict, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(head(ir)),
                nterm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ), (cons(tr[2], tail(ir)) if ((not (tr is None)) and stringp(tr[2])) else tail(ir)))

# `(fn' . errs)` after re-deriving every `wproof` site of AIR-L function `fn` whose callee is in the worker set `ws`
# or that carries a clause (demoting, or with `strict` reporting).
def xa_air_wproof_l_run(fn, strict, ws):
    if (not al_truthy(xa_air_wproof_l_has_sites_p(fn, ws))):
        return cons(fn, None)
    else:
        fi = xa_air_wproof_fi_ws(xa_air_wproof_l_info(fn), ws)
        ins = xa_air_wproof_rels_walk(fi, fi[6], True, {})
        r = xa_air_wproof_l_blks(fi, 0, al_len(fi[1]), ins, strict, None, None)
        return cons(
            xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_air_list_to_vec(head(r)),
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                xa_air_fn_attrs(fn)
            ),
            tail(r)
        )

# AIR-L revalidation, the last step of `xa-air-opt-l-fn`: a `wproof` site whose witness no longer re-derives is
# demoted to its checked same-rep partner (`<name>` for `__air_u_<name>`); a function without sites is unchanged.
def xa_air_wproof_l_check(lfn):
    return head(xa_air_wproof_l_run(lfn, None, xa_air_wproof_fn_workers(lfn, {})))

# Symbol operands of `ops` naming a worker of `ws` outside the callee position (C-U2), as errors consed onto `acc`.
def xa_air_wproof_u2_ops(ops, fname, ws, acc):
    if (ops is None):
        return acc
    else:
        o = head(ops)
        return xa_air_wproof_u2_ops(tail(ops), fname, ws, (
            cons(
                ("[AIR verify] " + (fname + (": worker " + (str(nth(1, o)) + " referenced outside a direct call (C-U2)")))),
                acc
            )
            if (pairp(o) and
                (al_eq(head(o), sym("imm-sym")) or al_eq(head(o), sym("imm-str"))) and
                al_truthy(xa_sb_has_p(str(nth(1, o)), ws)))
            else acc
        ))

# C-U2 errors of blocks `b..nb-1`: a worker of `ws` named by any operand other than a direct call's callee.
def xa_air_wproof_u2_blks(blocks, b, nb, fname, ws, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        a1 = (
            acc
            if (term is None)
            else xa_air_wproof_u2_ops((
                tail(xa_air_term_args(term))
                if al_truthy(xa_air_wproof_worker_call_p(str(xa_air_term_op(term)), xa_air_term_args(term), ws))
                else xa_air_term_args(term)
            ), fname, ws, acc)
        )
        return xa_air_wproof_u2_blks(blocks, al_wrap((b + 1)), nb, fname, ws, xa_air_wproof_u2_insts(xa_air_blk_insts(blk), 0, fname, ws, a1))

# C-U2 errors of instructions `i..`.
def xa_air_wproof_u2_insts(insts, i, fname, ws, acc):
    if (i >= al_len(insts)):
        return acc
    else:
        x = al_vec_ref(insts, i)
        args = xa_air_inst_args(x)
        return xa_air_wproof_u2_insts(insts, al_wrap((i + 1)), fname, ws, xa_air_wproof_u2_ops((
            tail(args)
            if al_truthy(xa_air_wproof_worker_call_p(str(xa_air_inst_op(x)), args, ws))
            else args
        ), fname, ws, acc))

# Verifier backstop over a module's functions `fns` (C-U1, C-U2, C-F1..C-F3, C-N1) given the module's twins `tm`:
# every call of a worker (a module twin or a target the function's `wproof-calls` names) must re-derive its `wproof`
# clause (rejecting instead of demoting), no operand names a worker outside a direct call, and the claim facts obey
# xa-air-wproof-fact-errs; errors are consed onto `errs`.
def xa_air_wproof_verify_fns(fns, tm, errs):
    if (fns is None):
        return errs
    else:
        fn = head(fns)
        blocks = xa_air_fn_blocks(fn)
        fname = str(xa_air_fn_name(fn))
        ws = xa_air_wproof_fn_workers(fn, tm)
        e1 = (
            xa_append_fast(tail(xa_air_wproof_l_run(fn, True, ws)), errs)
            if (vecp(blocks) and al_truthy(xa_air_wproof_l_has_sites_p(fn, ws)))
            else errs
        )
        e2 = (xa_air_wproof_u2_blks(blocks, 0, al_len(blocks), fname, ws, e1) if vecp(blocks) else e1)
        e3 = (
            cons(("[AIR verify] " + (fname + ": internal (cert ...) fact on a parameter (C-F2)")), e2)
            if al_truthy(xa_air_wproof_cert_left_p(xa_air_fn_params(fn)))
            else e2
        )
        e4 = (xa_air_wproof_fact_errs(fn, fname, e3) if vecp(blocks) else e3)
        return xa_air_wproof_verify_fns(tail(fns), tm, e4)

# Map of every twin of `fns` (name -> its `wproof-body` entry facts).
def xa_air_wproof_twin_map(fns, acc):
    if (fns is None):
        return acc
    else:
        efs = xa_air_wproof_twin_facts(head(fns))
        return xa_air_wproof_twin_map(tail(fns), (acc if (efs is None) else xa_sb_put(xa_air_fn_name(head(fns)), efs, acc)))

# Errors for the sites among `ops`-carrying instructions `xs` (instructions or terminators as `(op args attrs)`)
# whose clause facts differ from the entry list of the twin they enter (`tm`).
def xa_air_wproof_xchk(xs, tm, fname, acc):
    if (xs is None):
        return acc
    else:
        x = head(xs)
        cl = xa_air_wproof_clause_of(nth(2, x))
        cn = xa_air_v_callee_name(nth(1, x))
        want = (xa_sb_get_val(cn, tm) if stringp(cn) else None)
        have = (
            xa_air_wproof_wit_facts(tail(nth(2, tail(cl))), None)
            if (pairp(cl) and pairp(tail(cl)) and pairp(tail(tail(cl))) and pairp(nth(2, tail(cl))))
            else None
        )
        return xa_air_wproof_xchk(tail(xs), tm, fname, (
            cons(
                ("[AIR verify] " + (fname + (": wproof site of " + (cn + " does not match its twin entry facts")))),
                acc
            )
            if (pairp(cl) and
                pairp(want) and
                (not (al_truthy(xa_air_wproof_facts_sub_p(want, have)) and
                    al_truthy(xa_air_wproof_facts_sub_p(have, want)))))
            else acc
        ))

# `(op args attrs)` triples of every instruction and terminator of blocks `b..nb-1`.
def xa_air_wproof_triples(blocks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        a1 = (
            acc
            if (term is None)
            else cons([xa_air_term_op(term), xa_air_term_args(term), xa_air_term_attrs(term)], acc)
        )
        return xa_air_wproof_triples(blocks, al_wrap((b + 1)), nb, xa_air_wproof_triples_insts(xa_air_blk_insts(blk), 0, a1))

# Triples of instructions `i..`.
def xa_air_wproof_triples_insts(insts, i, acc):
    if (i >= al_len(insts)):
        return acc
    else:
        x = al_vec_ref(insts, i)
        return xa_air_wproof_triples_insts(insts, al_wrap((i + 1)), cons([xa_air_inst_op(x), xa_air_inst_args(x), xa_air_inst_attrs(x)], acc))

# Module backstop: xa-air-wproof-verify-fns over `fns`, plus every `wproof` site's facts against the entry list of the
# twin it enters (a twin whose entry list claims a fact one of its sites does not witness is rejected).
def xa_air_wproof_verify_mod(fns, errs):
    tm = xa_air_wproof_twin_map(fns, {})
    return xa_air_wproof_verify_xmod(fns, tm, xa_air_wproof_verify_fns(fns, tm, errs))

# Cross-check loop of xa-air-wproof-verify-mod.
def xa_air_wproof_verify_xmod(fns, tm, errs):
    if ((fns is None) or al_num_eq(al_len(tm), 0)):
        return errs
    else:
        blocks = xa_air_fn_blocks(head(fns))
        return xa_air_wproof_verify_xmod(tail(fns), tm, (
            xa_air_wproof_xchk(xa_air_wproof_triples(blocks, 0, al_len(blocks), None), tm, str(xa_air_fn_name(head(fns))), errs)
            if vecp(blocks)
            else errs
        ))

# True when a parameter of `ps` carries an internal `cert` wrapper.
def xa_air_wproof_cert_left_p(ps):
    if (ps is None):
        return None
    elif al_truthy(xa_air_wproof_cert_in_p(xa_air_v_param_facts(head(ps)))):
        return True
    else:
        return xa_air_wproof_cert_left_p(tail(ps))

# True when the fact list `fs` holds a `cert` wrapper.
def xa_air_wproof_cert_in_p(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and al_equal(str(head(head(fs))), "cert")):
        return True
    else:
        return xa_air_wproof_cert_in_p(tail(fs))

# True when instruction `i` of `insts` cannot kill a witness whose operand chain holds the roots of `own`: a safe
# instruction (xa-air-wproof-safe-inst-p), or a store into a still-unescaped fresh allocation outside that chain.
def xa_air_wproof_kf_inst_p(fi, own, insts, i):
    ins = al_vec_ref(insts, i)
    args = xa_air_inst_args(ins)
    b = (
        xa_air_h2l_vs_root(nth(1, args), fi[3])
        if (al_equal(str(xa_air_inst_op(ins)), "l.store") and pairp(args) and pairp(tail(args)))
        else None
    )
    ve = (None if ((b is None) or (b in own)) else xa_air_v_val_entry(b, fi[2]))
    d = (xa_air_h2l_vs_def_inst(b, fi[2], fi[1]) if pairp(ve) else None)
    o = ("" if (d is None) else str(xa_air_inst_op(d)))
    return al_or(
        xa_air_wproof_safe_inst_p(ins),
        lambda: (
            (
                (
                    (
                        xa_air_wproof_noesc_p(fi, b, insts, al_wrap((nth(4, ve) + 1)), i)
                        if (nth(4, ve) < i)
                        else None
                    )
                    if al_eq(xa_air_blk_insts(al_vec_ref(fi[1], nth(3, ve))), insts)
                    else None
                )
                if al_truthy(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(d), b))
                else None
            )
            if (al_equal(o, "l.alloc") or al_equal(o, "l.alloc.fill"))
            else None
        )
    )

# True when instructions `k..i` of `insts` use the allocation `b` only as an `l.store` base: no tag, call, stored
# value, address arithmetic or other alias of it exists yet, so a store into it cannot reach a witnessed value.
def xa_air_wproof_noesc_p(fi, b, insts, k, i):
    x = (None if (k > i) else al_vec_ref(insts, k))
    as_ = (None if (x is None) else xa_air_inst_args(x))
    st = (
        al_bool((not (x is None))) and
        (al_equal(str(xa_air_inst_op(x)), "l.store") and (pairp(as_) and pairp(tail(as_))))
    )
    if (x is None):
        return True
    elif al_truthy(xa_air_wproof_esc_p((cons(head(as_), tail(tail(as_))) if al_truthy(st) else as_), b, fi[3])):
        return None
    else:
        return xa_air_wproof_noesc_p(fi, b, insts, al_wrap((k + 1)), i)

# True when an operand of `ops` (nested lists included) is a variable whose root is `b`.
def xa_air_wproof_esc_p(ops, b, subst):
    if (not pairp(ops)):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and
        al_equal(xa_air_h2l_vs_root(head(ops), subst), b)):
        return True
    elif (pairp(head(ops)) and (not al_eq(xa_air_v_op_tag(head(ops)), sym("var")))):
        return xa_air_wproof_esc_p(append(head(ops), tail(ops)), b, subst)
    else:
        return xa_air_wproof_esc_p(tail(ops), b, subst)

# True when instructions `i..n-1` of `insts` are kill-free for the chain `own`.
def xa_air_wproof_kf_insts_p(fi, own, insts, i, n):
    if (i >= n):
        return True
    elif al_truthy(xa_air_wproof_kf_inst_p(fi, own, insts, i)):
        return xa_air_wproof_kf_insts_p(fi, own, insts, al_wrap((i + 1)), n)
    else:
        return None

# Adds block `x` as a successor of each predecessor in `ps` inside dense `!vec` `sm`.
# local
# !unique: sm: !vec, -> !vec
def xa_air_wproof_succ_add_v(ps, x: int, sm: list[Any]) -> list[Any]:
    if (ps is None):
        return sm
    else:
        p = head(ps)
        return xa_air_wproof_succ_add_v(tail(ps), x, vec_set(sm, p, cons(x, al_vec_ref(sm, p))))

# Builds a dense successor vector (length `nb`) once from predecessor map `preds`.
# local
# !unique: sm: !vec, -> !vec
def xa_air_wproof_succs_v(preds, b: int, nb: int, sm: list[Any]) -> list[Any]:
    if (b >= nb):
        return sm
    else:
        return xa_air_wproof_succs_v(preds, al_wrap((b + 1)), nb, xa_air_wproof_succ_add_v(preds.get(b), b, sm))

# Dense `!i64-vec` forward reachability marking `seen` on push so each block enters `work` at most once.
# local
# !unique: seen: !i64-vec
def xa_air_wproof_reach_v_push(ns, work, nbr: list[Any], seen: list[int], acc):
    if pairp(ns):
        y = head(ns)
        if al_num_eq(al_vec_ref(seen, y), 0):
            return xa_air_wproof_reach_v_push(tail(ns), cons(y, work), nbr, i64_vec_set(seen, y, 1), cons(y, acc))
        else:
            return xa_air_wproof_reach_v_push(tail(ns), work, nbr, seen, acc)
    elif (work is None):
        return cons(seen, acc)
    else:
        return xa_air_wproof_reach_v_push(al_vec_ref(nbr, head(work)), tail(work), nbr, seen, acc)

# Dense `!i64-vec` forward reachability from `work` through neighbor vector `nbr`; returns `(seen-vec . visited-list)`.
# local
# !unique: seen: !i64-vec
def xa_air_wproof_reach_v(work, nbr: list[Any], seen: list[int], acc):
    return xa_air_wproof_reach_v_push(work, None, nbr, seen, acc)

# Dense `!i64-vec` backward reachability marking `seen` on push through predecessor map `nbr`.
# local
# !unique: seen: !i64-vec, -> !i64-vec
def xa_air_wproof_reach_m_push(ns, work, nbr, seen: list[int]) -> list[int]:
    if pairp(ns):
        y = head(ns)
        if al_num_eq(al_vec_ref(seen, y), 0):
            return xa_air_wproof_reach_m_push(tail(ns), cons(y, work), nbr, i64_vec_set(seen, y, 1))
        else:
            return xa_air_wproof_reach_m_push(tail(ns), work, nbr, seen)
    elif (work is None):
        return seen
    else:
        return xa_air_wproof_reach_m_push(nbr.get(head(work)), tail(work), nbr, seen)

# Dense `!i64-vec` backward reachability from `work` through predecessor map `nbr`.
# local
# !unique: seen: !i64-vec, -> !i64-vec
def xa_air_wproof_reach_m(work, nbr, seen: list[int]) -> list[int]:
    return xa_air_wproof_reach_m_push(work, None, nbr, seen)

# True when every block of `ks` that can also reach the target (dense `bk` vector) is kill-free as a whole.
# local
def xa_air_wproof_mid_kf_v(fi, own, ks, bk: list[int]):
    if (ks is None):
        return True
    elif ((not al_num_eq(al_vec_ref(bk, head(ks)), 0)) and
        al_truthy((
            lambda is_:
                al_bool((not al_truthy(xa_air_wproof_kf_insts_p(fi, own, is_, 0, al_len(is_)))))
        )(xa_air_blk_insts(al_vec_ref(fi[1], head(ks)))))):
        return None
    else:
        return xa_air_wproof_mid_kf_v(fi, own, tail(ks), bk)

# True when no instruction that may kill a witness with chain `own` lies on any path from just after instruction `j`
# of block `q` (-1: the block start) to just before instruction `upto` of block `p` (-1: its terminator); false when
# no such path exists. Blocks on a path through a cycle are checked whole.
def xa_air_wproof_kf_p(fi, own, q, j, p, upto):
    blocks = fi[1]
    nb = al_len(blocks)
    qis = xa_air_blk_insts(al_vec_ref(blocks, q))
    pis = xa_air_blk_insts(al_vec_ref(blocks, p))
    pn = (al_len(pis) if (upto < 0) else upto)
    direct = (al_bool(al_num_eq(q, p)) and al_bool((j < pn)))
    if (al_truthy(direct) and
        (not al_truthy(xa_air_wproof_kf_insts_p(fi, own, qis, al_wrap((j + 1)), pn)))):
        return None
    else:
        dr = (fi[11] if (al_len(fi) > 11) else None)
        if ((not (dr is None)) and (al_vec_ref(dr, q) >= 0) and (al_vec_ref(dr, q) >= al_vec_ref(dr, p))):
            return direct
        else:
            sm = (
                fi[10]
                if ((al_len(fi) > 10) and vecp(fi[10]))
                else xa_air_wproof_succs_v(fi[5], 0, nb, xa_air_mk_vec_fill(nb, None))
            )
            qsuccs = al_vec_ref(sm, q)
            if (qsuccs is None):
                return direct
            else:
                fwr = xa_air_wproof_reach_v(qsuccs, sm, ([0] * nb), None)
                around = al_bool((not al_num_eq(al_vec_ref(head(fwr), p), 0)))
                if (not al_truthy(around)):
                    return direct
                else:
                    return (
                        (
                            xa_air_wproof_mid_kf_v(fi, own, tail(fwr), xa_air_wproof_reach_m(fi[5].get(p), fi[5], ([0] * nb)))
                            if al_truthy(xa_air_wproof_kf_insts_p(fi, own, pis, 0, pn))
                            else None
                        )
                        if al_truthy(xa_air_wproof_kf_insts_p(fi, own, qis, al_wrap((j + 1)), al_len(qis)))
                        else None
                    )

# `(positions . own)` of the witness origins in the operand chains of `ops`: the `(b . i)` of every defining
# non-`h.const` instruction (through refine/check substitution, operands and AIR-L join arguments), `own` the roots
# seen; `l.tag X 5` owns `X` without walking its construction stores. 'bad past `fuel` or for an unknown position.
def xa_air_wproof_anchors(fi, lvl, ops, fuel, own, acc):
    if (ops is None):
        return cons(acc, own)
    elif (fuel <= 0):
        return sym("bad")
    else:
        r = (
            xa_air_h2l_vs_root(head(ops), fi[3])
            if al_eq(xa_air_v_op_tag(head(ops)), sym("var"))
            else None
        )
        if ((r is None) or (r in own)):
            return xa_air_wproof_anchors(fi, lvl, tail(ops), fuel, own, acc)
        else:
            ins = xa_air_h2l_vs_def_inst(r, fi[2], fi[1])
            o = ("" if (ins is None) else str(xa_air_inst_op(ins)))
            pos = (None if ((ins is None) or al_equal(o, "h.const")) else xa_air_wproof_def_pos(fi, r))
            tag_x = (xa_air_h2l_vs_root(head(xa_air_inst_args(ins)), fi[3]) if al_equal(o, "l.tag") else None)
            more = (None if stringp(tag_x) else (xa_air_inst_args(ins) if (not (ins is None)) else (xa_air_wproof_join_args(fi, r) if al_truthy(lvl) else None)))
            if ((not (ins is None)) and (not al_equal(o, "h.const")) and (pos is None)):
                return sym("bad")
            else:
                return xa_air_wproof_anchors(fi, lvl, xa_append_fast(more, tail(ops)), al_wrap((fuel - 1)), map_put((map_put(own, tag_x, True) if stringp(tag_x) else own), r, True), (acc if (pos is None) else cons(pos, acc)))

# Incoming arguments of AIR-L join parameter `r` over every edge (none for an entry or unknown parameter).
def xa_air_wproof_join_args(fi, r):
    pd = xa_sb_get_val(r, head(fi[4]))
    eds = (
        None
        if ((pd is None) or al_num_eq(head(pd), 0))
        else xa_sb_get_val(xa_air_blk_name(al_vec_ref(fi[1], head(pd))), tail(fi[4]))
    )
    return xa_air_wproof_nth_args(eds, tail(pd), None)

# Argument `j` of each edge `(pred . args)` of `eds`.
def xa_air_wproof_nth_args(eds, j, acc):
    if (eds is None):
        return acc
    elif (j < xa_list_len(tail(head(eds)))):
        return xa_air_wproof_nth_args(tail(eds), j, cons(nth(j, tail(head(eds))), acc))
    else:
        return xa_air_wproof_nth_args(tail(eds), j, acc)

# `(b . i)` of the instruction defining root `r`, else nil (O(1) via `valtbl` index with scan fallback).
def xa_air_wproof_def_pos(fi, r):
    ve = xa_air_v_val_entry(r, fi[2])
    blocks = fi[1]
    b = (nth(3, ve) if (pairp(ve) and numberp(nth(3, ve))) else -1)
    if ((b < 0) or (b >= al_len(blocks))):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        vi = (nth(3, (tail(ve) if pairp(ve) else None)) if pairp(ve) else None)
        if (numberp(vi) and
            (vi >= 0) and
            (vi < al_len(insts)) and
            al_truthy(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(al_vec_ref(insts, vi)), r))):
            return cons(b, vi)
        else:
            i = xa_air_wproof_dst_idx(insts, 0, r)
            if (i < 0):
                return None
            else:
                return cons(b, i)

# Index of the instruction of `insts` (from `i`) that defines `r`, else -1.
def xa_air_wproof_dst_idx(insts, i, r):
    if (i >= al_len(insts)):
        return -1
    elif al_truthy(xa_air_wproof_dsts_have_p(xa_air_inst_dsts(al_vec_ref(insts, i)), r)):
        return i
    else:
        return xa_air_wproof_dst_idx(insts, al_wrap((i + 1)), r)

# True when the destination list `ds` names `r`.
def xa_air_wproof_dsts_have_p(ds, r):
    if (ds is None):
        return None
    elif (pairp(head(ds)) and al_equal(head(head(ds)), r)):
        return True
    else:
        return xa_air_wproof_dsts_have_p(tail(ds), r)

# True when every witness origin of the operand chains of `ops` reaches the point before instruction `i` of block `b`
# (-1: its terminator) along kill-free paths only.
def xa_air_wproof_ops_kf_p(fi, lvl, ops, b, i):
    a = xa_air_wproof_anchors(fi, lvl, ops, 64, {}, None)
    return (xa_air_wproof_poss_kf_p(fi, tail(a), head(a), b, i) if (not al_eq(a, sym("bad"))) else None)

# True when each origin `(q . j)` of `as` reaches the target kill-free.
def xa_air_wproof_poss_kf_p(fi, own, as_, b, i):
    if (as_ is None):
        return True
    elif al_truthy(xa_air_wproof_kf_p(fi, own, head(head(as_)), tail(head(as_)), b, i)):
        return xa_air_wproof_poss_kf_p(fi, own, tail(as_), b, i)
    else:
        return None

# True for a canonical `shape` fact (the other canonical facts are `len-lin` forms `(K . terms)`).
def xa_air_wproof_shape_p(cn):
    return (pairp(cn) and al_equal(head(cn), "shape"))

# True when one fact `(I . canon)` of `fs` is a `shape` fact.
def xa_air_wproof_any_shape_p(fs):
    if (fs is None):
        return None
    elif al_truthy(xa_air_wproof_shape_p(tail(head(fs)))):
        return True
    else:
        return xa_air_wproof_any_shape_p(tail(fs))

# Facts of `fs` without the raw `("shape" "*" ...)` site atom sets.
def xa_air_wproof_cooked(fs, acc):
    if (fs is None):
        return reverse(acc)
    elif (al_truthy(xa_air_wproof_shape_p(tail(head(fs)))) and al_equal(nth(1, tail(head(fs))), "*")):
        return xa_air_wproof_cooked(tail(fs), acc)
    else:
        return xa_air_wproof_cooked(tail(fs), cons(head(fs), acc))

# Atom `"w:O:K:V"` of the word at tagged offset `o`.
def xa_air_wproof_w_atom(o, k, v):
    return ("w:" + (str(o) + (":" + (k + (":" + v)))))

# Struct symbol a constant operand names (`h.const (sym S)`, through `l.val.bits` on AIR-L), else nil.
def xa_air_wproof_sym_of(fi, op):
    d = (xa_air_wproof_l_def(fi, op) if al_eq(xa_air_v_op_tag(op), sym("var")) else None)
    o = ("" if (d is None) else str(xa_air_inst_op(d)))
    a = (None if (d is None) else head(xa_air_inst_args(d)))
    if (al_equal(o, "h.const") and al_eq(xa_air_v_op_tag(a), sym("imm-sym"))):
        return str(xa_air_v_op_arg1(a))
    elif al_equal(o, "l.val.bits"):
        return xa_air_wproof_sym_of(fi, a)
    else:
        return None

# Integer a constant operand names (an immediate or `h.const (i K)`), else nil.
def xa_air_wproof_int_of(fi, op):
    d = (xa_air_wproof_l_def(fi, op) if al_eq(xa_air_v_op_tag(op), sym("var")) else None)
    a = (
        head(xa_air_inst_args(d))
        if ((not (d is None)) and al_equal(str(xa_air_inst_op(d)), "h.const"))
        else op
    )
    if (al_eq(xa_air_v_op_tag(a), sym("imm-i")) and numberp(xa_air_v_op_arg1(a))):
        return xa_air_v_op_arg1(a)
    else:
        return None

# Layout atoms the constructor of root `r` establishes: an AIR-H `h.vec.new` (a struct is a vector whose slot 0 is its
# symbol) or a fresh `l.alloc` that `l.tag X 5` tags, with its header word and the constant words stored into it
# before tagging; nil otherwise.
def xa_air_wproof_obj_atoms(fi, r):
    ins = xa_air_h2l_vs_def_inst(r, fi[2], fi[1])
    o = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    if al_equal(o, "h.vec.new"):
        s = (xa_air_wproof_sym_of(fi, head(args)) if pairp(args) else None)
        return cons(
            "tag5",
            cons(
                "sub:104",
                cons(
                    xa_air_wproof_w_atom(3, "i", str(xa_list_len(args))),
                    ([xa_air_wproof_w_atom(11, "s", s)] if stringp(s) else None)
                )
            )
        )
    elif (al_equal(o, "l.tag") and
        al_num_eq(xa_list_len(args), 2) and
        al_truthy(xa_air_wproof_imm_p(nth(1, args), 5))):
        return xa_air_wproof_alloc_atoms(fi, r, head(args))
    else:
        return None

# Atoms of the tagged allocation `xop` that `l.tag` defines as `r`: the `l.alloc (i SIZE) (i HDR)` in the same block
# and every store into it between the allocation and the tag; nil when the pointer escapes before the tag.
def xa_air_wproof_alloc_atoms(fi, r, xop):
    x = (xa_air_v_op_arg1(xop) if al_eq(xa_air_v_op_tag(xop), sym("var")) else None)
    ap = (None if (x is None) else xa_air_wproof_def_pos(fi, x))
    tp = xa_air_wproof_def_pos(fi, r)
    insts = (None if (ap is None) else xa_air_blk_insts(al_vec_ref(fi[1], head(ap))))
    a = (None if (ap is None) else al_vec_ref(insts, tail(ap)))
    aa = (None if (a is None) else xa_air_inst_args(a))
    if ((a is None) or
        (tp is None) or
        (not al_num_eq(head(ap), head(tp))) or
        (not al_equal(str(xa_air_inst_op(a)), "l.alloc")) or
        (not al_num_eq(xa_list_len(aa), 2)) or
        (not al_eq(xa_air_v_op_tag(nth(1, aa)), sym("imm-i")))):
        return None
    else:
        h = xa_air_v_op_arg1(nth(1, aa))
        return xa_air_wproof_store_atoms(fi, insts, al_wrap((tail(ap) + 1)), tail(tp), x, ["tag5", ("sub:" + str((h & 248))), ("hsz:" + str((h >> 8)))])

# Atoms `acc` updated by the instructions `i..n-1` before the tag of allocation `x`: a constant store at a fixed
# offset sets that word's atom, any other store there clears it, and any other use of `x` (an escape) gives nil.
def xa_air_wproof_store_atoms(fi, insts, i, n, x, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        st = (
            al_equal(str(xa_air_inst_op(ins)), "l.store") and
            (
                al_bool(al_num_eq(xa_list_len(args), 4)) and
                (
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, args)), x)
                )
            )
        )
        if (al_truthy(st) and al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i"))):
            o = al_wrap((xa_air_v_op_arg1(nth(2, args)) - 5))
            kept = xa_air_wproof_drop_pfx(acc, ("w:" + (str(o) + ":")), None)
            iv = xa_air_wproof_int_of(fi, nth(3, args))
            sv = xa_air_wproof_sym_of(fi, nth(3, args))
            at = (xa_air_wproof_w_atom(o, "i", str(iv)) if (numberp(iv) and al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i"))) else (xa_air_wproof_w_atom(o, "s", sv) if stringp(sv) else None))
            return xa_air_wproof_store_atoms(fi, insts, al_wrap((i + 1)), n, x, (kept if (at is None) else cons(at, kept)))
        elif al_truthy(xa_air_wproof_uses_p(args, x)):
            return None
        else:
            return xa_air_wproof_store_atoms(fi, insts, al_wrap((i + 1)), n, x, acc)

# Atoms of `as` that do not start with `pfx`.
def xa_air_wproof_drop_pfx(as_, pfx, acc):
    if (as_ is None):
        return reverse(acc)
    elif al_truthy(string_eq_at(head(as_), 0, pfx)):
        return xa_air_wproof_drop_pfx(tail(as_), pfx, acc)
    else:
        return xa_air_wproof_drop_pfx(tail(as_), pfx, cons(head(as_), acc))

# True when an operand of `args` is the variable `x`.
def xa_air_wproof_uses_p(args, x):
    if (args is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and al_equal(xa_air_v_op_arg1(head(args)), x)):
        return True
    else:
        return xa_air_wproof_uses_p(tail(args), x)

# Element count `k` of a plain vector whose atoms `as` hold subtag 104 and the count word `w:3:i:k`, else nil.
def xa_air_wproof_vec_count(as_):
    c = xa_air_wproof_atom_tail(as_, "w:3:i:")
    n = (
        string_to_number(c)
        if (stringp(c) and al_truthy(xa_air_wproof_atom_mem_p("sub:104", as_)))
        else None
    )
    if (numberp(n) and (not f64p(n)) and (n >= 0) and al_truthy(xa_air_lin_ok_p(n))):
        return n
    else:
        return None

# Tail after `pfx` of the first atom of `as` starting with it, else nil.
def xa_air_wproof_atom_tail(as_, pfx):
    if (as_ is None):
        return None
    elif al_truthy(string_eq_at(head(as_), 0, pfx)):
        return al_sub(head(as_), al_len(pfx), al_len(head(as_)))
    else:
        return xa_air_wproof_atom_tail(tail(as_), pfx)

# Member test of atom `a` in `as`.
def xa_air_wproof_atom_mem_p(a, as_):
    if (as_ is None):
        return None
    elif al_equal(head(as_), a):
        return True
    else:
        return xa_air_wproof_atom_mem_p(a, tail(as_))

# True when every atom of `as` is in `bs`.
def xa_air_wproof_atoms_sub_p(as_, bs):
    if (as_ is None):
        return True
    elif al_truthy(xa_air_wproof_atom_mem_p(head(as_), bs)):
        return xa_air_wproof_atoms_sub_p(tail(as_), bs)
    else:
        return None

# `acc` with every atom of `as` it lacks appended.
def xa_air_wproof_atoms_union(acc, as_):
    if (as_ is None):
        return acc
    elif al_truthy(xa_air_wproof_atom_mem_p(head(as_), acc)):
        return xa_air_wproof_atoms_union(acc, tail(as_))
    else:
        return xa_air_wproof_atoms_union(xa_append_fast(acc, [head(as_)]), tail(as_))

# Atoms of branch condition `c-op` on root `r` when true (AIR-H and AIR-L guards: `h.is` kinds, the tag, header subtag
# and size tests, the vector count, a slot word against a struct symbol); nil otherwise. `h.is (kind vec)` also admits
# raw structs (subtags 120, 152), so as a witness (`wit`) it gives only `tag5`; to fold or as a need it adds `sub:104`.
def xa_air_wproof_cond_atoms(fi, c_op, r, wit):
    ins = xa_air_wproof_l_def(fi, c_op)
    o = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    if (not al_num_eq(xa_list_len(args), 2)):
        return None
    elif al_equal(o, "h.is"):
        k = (
            str(xa_air_v_op_arg1(nth(0, args)))
            if al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-kind"))
            else ""
        )
        if (not al_equal(xa_air_h2l_vs_root(nth(1, args), fi[3]), r)):
            return None
        elif al_equal(k, "vec"):
            if al_truthy(wit):
                return ["tag5"]
            else:
                return ["tag5", "sub:104"]
        elif al_equal(k, "raw-f64-struct"):
            return ["tag5", "sub:120"]
        else:
            return None
    elif (al_equal(o, "l.eq") or al_equal(o, "h.fx.eq") or al_equal(o, "h.eq")):
        a = xa_air_wproof_eq_atom(fi, nth(0, args), nth(1, args), r)
        if stringp(a):
            return [a]
        elif stringp(xa_air_wproof_eq_atom(fi, nth(1, args), nth(0, args), r)):
            return [xa_air_wproof_eq_atom(fi, nth(1, args), nth(0, args), r)]
        else:
            return None
    else:
        return None

# Atom of the equality `probe = konst` on root `r` (see xa-air-wproof-cond-atoms), else nil.
def xa_air_wproof_eq_atom(fi, probe, konst, r):
    pr = xa_air_wproof_probe(fi, probe, r)
    k = (None if (pr is None) else xa_air_wproof_int_of(fi, konst))
    sy = (None if (pr is None) else xa_air_wproof_sym_of(fi, konst))
    if (pr is None):
        return None
    elif (al_equal(head(pr), "tag") and numberp(k) and al_num_eq(k, 5)):
        return "tag5"
    elif (al_equal(head(pr), "sub") and numberp(k)):
        return ("sub:" + str(k))
    elif (al_equal(head(pr), "hsz") and numberp(k)):
        return ("hsz:" + str(k))
    elif (al_equal(head(pr), "cnt8") and numberp(k) and al_num_eq((k & 7), 0)):
        return xa_air_wproof_w_atom(3, "i", str((k >> 3)))
    elif (al_equal(head(pr), "cnt") and numberp(k)):
        return xa_air_wproof_w_atom(3, "i", str(k))
    elif (al_equal(head(pr), "w") and stringp(sy)):
        return xa_air_wproof_w_atom(nth(1, pr), "s", sy)
    else:
        return None

# Probe shape of operand `op` on root `r`: `("tag")`, `("sub")`, `("hsz")`, `("cnt8")`, `("cnt")` or `("w" O)`.
def xa_air_wproof_probe(fi, op, r):
    d = xa_air_wproof_l_def(fi, op)
    o = ("" if (d is None) else str(xa_air_inst_op(d)))
    as_ = (None if (d is None) else xa_air_inst_args(d))
    h = (xa_air_wproof_l_def(fi, nth(0, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
    ho = ("" if (h is None) else str(xa_air_inst_op(h)))
    if (d is None):
        return None
    elif (al_equal(o, "h.vec.len") and al_equal(xa_air_h2l_vs_root(head(as_), fi[3]), r)):
        return ["cnt"]
    elif (al_equal(o, "h.vec.ref") and
        al_num_eq(xa_list_len(as_), 2) and
        al_equal(xa_air_h2l_vs_root(head(as_), fi[3]), r) and
        al_equal(xa_air_wproof_int_of(fi, nth(1, as_)), 0)):
        return ["w", 11]
    elif al_equal(o, "l.load"):
        if al_truthy(xa_air_wproof_load_of_p(fi, d, r)):
            return ["w", xa_air_v_op_arg1(nth(2, as_))]
        else:
            return None
    elif al_equal(o, "l.val.bits"):
        q = xa_air_wproof_l_def(fi, head(as_))
        if ((not (q is None)) and al_truthy(xa_air_wproof_load_of_p(fi, q, r))):
            return ["w", xa_air_v_op_arg1(nth(2, xa_air_inst_args(q)))]
        else:
            return None
    elif (h is None):
        return None
    elif (al_equal(o, "l.and") and
        al_truthy(xa_air_wproof_imm_p(nth(1, as_), 7)) and
        al_equal(ho, "l.val.bits") and
        al_equal(xa_air_h2l_vs_root(head(xa_air_inst_args(h)), fi[3]), r)):
        return ["tag"]
    elif (not (al_equal(ho, "l.load") and al_truthy(xa_air_wproof_load_of_p(fi, h, r)))):
        return None
    elif (al_equal(o, "l.and") and
        al_truthy(xa_air_wproof_imm_p(nth(1, as_), 248)) and
        al_truthy(xa_air_wproof_imm_p(nth(2, xa_air_inst_args(h)), -5))):
        return ["sub"]
    elif (al_equal(o, "l.shr") and
        al_truthy(xa_air_wproof_imm_p(nth(1, as_), 8)) and
        al_truthy(xa_air_wproof_imm_p(nth(2, xa_air_inst_args(h)), -5))):
        return ["hsz"]
    elif (al_equal(o, "l.shl") and
        al_truthy(xa_air_wproof_imm_p(nth(1, as_), 3)) and
        al_truthy(xa_air_wproof_imm_p(nth(2, xa_air_inst_args(h)), 3))):
        return ["cnt8"]
    else:
        return None

