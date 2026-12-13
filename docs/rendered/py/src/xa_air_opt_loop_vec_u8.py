# [Alien pure view (python) | 213 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Matches an `i8` load index as unit-stride `(cons 'zero nil)` or offset `(cons 'tag off)` / `(cons 'raw off)`.
def xa_air_opt_lv_u8_idx_off(idx, lp, iv, fx):
    pn = iv[1]
    pval = iv[2]
    op = xa_air_opt_loop_def_op(idx, fx)
    args = xa_air_opt_loop_def_args(idx, fx)
    if al_truthy(xa_air_opt_loop_u_p(idx, pn, pval, fx)):
        return cons(sym("zero"), None)
    elif (al_truthy(pval) and
        al_equal(op, "l.sar") and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(xa_air_opt_loop_imm(nth(1, args)), 3) and
        al_equal(xa_air_opt_loop_def_op(nth(0, args), fx), "l.add")):
        aa = xa_air_opt_loop_def_args(nth(0, args), fx)
        if (al_truthy(xa_air_opt_loop_x_p(nth(0, aa), pn, True, fx)) and
            al_truthy(xa_air_opt_loop_inv_i64_p(nth(1, aa), lp, fx))):
            return cons(sym("tag"), nth(1, aa))
        elif (al_truthy(xa_air_opt_loop_x_p(nth(1, aa), pn, True, fx)) and
            al_truthy(xa_air_opt_loop_inv_i64_p(nth(0, aa), lp, fx))):
            return cons(sym("tag"), nth(0, aa))
        else:
            return None
    elif (al_equal(op, "l.add") and al_num_eq(xa_list_len(args), 2)):
        if (al_truthy(xa_air_opt_loop_u_p(nth(0, args), pn, pval, fx)) and
            al_truthy(xa_air_opt_loop_inv_i64_p(nth(1, args), lp, fx))):
            return cons(sym("raw"), nth(1, args))
        elif (al_truthy(xa_air_opt_loop_u_p(nth(1, args), pn, pval, fx)) and
            al_truthy(xa_air_opt_loop_inv_i64_p(nth(0, args), lp, fx))):
            return cons(sym("raw"), nth(0, args))
        else:
            return None
    else:
        return None

# Matches `(l.loadx (type i8) base idx 1 11)` from invariant `u8-vec` with unit-stride or offset index.
def xa_air_opt_lv_u8_loadx_off(a, lp, iv, fx):
    ins = (xa_air_opt_loop_def(nth(1, a), fx) if al_truthy(xa_air_opt_licm_var_p(a)) else None)
    args = (
        xa_air_inst_args(ins)
        if ((not (ins is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.loadx"))
        else None
    )
    io = (
        xa_air_opt_lv_u8_idx_off(nth(2, args), lp, iv, fx)
        if (al_num_eq(xa_list_len(args), 5) and
            pairp(nth(0, args)) and
            al_eq(head(nth(0, args)), sym("imm-type")) and
            al_equal(str(nth(1, nth(0, args))), "i8") and
            al_equal(xa_air_opt_loop_imm(nth(3, args)), 1) and
            al_equal(xa_air_opt_loop_imm(nth(4, args)), 11) and
            al_truthy(xa_air_opt_licm_var_p(nth(1, args))) and
            al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, nth(1, args)), fx[2]), "u8-vec")) and
            al_truthy(xa_air_opt_loop_inv_p(nth(1, args), lp, fx)))
        else None
    )
    if (io is None):
        return None
    else:
        return cons(nth(1, args), io)

# Matches `(l.zext i64 ld)` (untagged) or `(l.shl (l.zext i64 ld) 3)` (tagged) over `u8-vec`: `(base . off)` or nil.
def xa_air_opt_lv_u8_zext_off(a, tag_p, lp, iv, fx):
    op = xa_air_opt_loop_def_op(a, fx)
    args = xa_air_opt_loop_def_args(a, fx)
    z = (a if (not al_truthy(tag_p)) else (nth(0, args) if (al_equal(op, "l.shl") and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(xa_air_opt_loop_imm(nth(1, args)), 3)) else None))
    za = (
        xa_air_opt_loop_def_args(z, fx)
        if ((not (z is None)) and al_equal(xa_air_opt_loop_def_op(z, fx), "l.zext"))
        else None
    )
    if (pairp(za) and al_num_eq(xa_list_len(za), 2)):
        return xa_air_opt_lv_u8_loadx_off(nth(1, za), lp, iv, fx)
    else:
        return None

# Matches a signed byte `s8` or masked u7 (`b & m`, `0 <= m <= 127`) `u8-vec` operand: `(list kind base off mask)`.
def xa_air_opt_lv_s8_term(a, tag_p, lp, iv, fx):
    op = xa_air_opt_loop_def_op(a, fx)
    args = xa_air_opt_loop_def_args(a, fx)
    bias = (1024 if al_truthy(tag_p) else 128)
    a0 = (nth(0, args) if pairp(args) else None)
    a1 = (nth(1, args) if (xa_list_len(args) >= 2) else None)
    k1 = (None if (a1 is None) else xa_air_opt_loop_imm(a1))
    if ((not al_truthy(tag_p)) and al_equal(op, "l.sar") and al_equal(k1, 3)):
        return xa_air_opt_lv_s8_term(a0, True, lp, iv, fx)
    elif (al_truthy(tag_p) and al_equal(op, "l.shl") and al_equal(k1, 3)):
        return xa_air_opt_lv_s8_term(a0, None, lp, iv, fx)
    elif (al_equal(op, "l.sub") and
        al_equal(k1, bias) and
        al_equal(xa_air_opt_loop_def_op(a0, fx), "l.xor")):
        xa = xa_air_opt_loop_def_args(a0, fx)
        y = (nth(0, xa) if al_equal(xa_air_opt_loop_imm(nth(1, xa)), bias) else (nth(1, xa) if al_equal(xa_air_opt_loop_imm(nth(0, xa)), bias) else None))
        ld = (None if (y is None) else xa_air_opt_lv_u8_zext_off(y, tag_p, lp, iv, fx))
        if (ld is None):
            return None
        else:
            return [sym("s8"), head(ld), tail(ld), None]
    elif ((not al_truthy(tag_p)) and al_equal(op, "l.sext") and al_num_eq(xa_list_len(args), 2)):
        ld = xa_air_opt_lv_u8_loadx_off(a1, lp, iv, fx)
        if (ld is None):
            return None
        else:
            return [sym("s8"), head(ld), tail(ld), None]
    elif ((not al_truthy(tag_p)) and
        al_equal(op, "l.sar") and
        al_equal(k1, 56) and
        al_equal(xa_air_opt_loop_def_op(a0, fx), "l.shl") and
        al_equal(xa_air_opt_loop_imm(nth(1, xa_air_opt_loop_def_args(a0, fx))), 56)):
        ld = xa_air_opt_lv_u8_zext_off(nth(0, xa_air_opt_loop_def_args(a0, fx)), None, lp, iv, fx)
        if (ld is None):
            return None
        else:
            return [sym("s8"), head(ld), tail(ld), None]
    elif (al_equal(op, "l.and") and al_num_eq(xa_list_len(args), 2)):
        k = (k1 if numberp(k1) else xa_air_opt_loop_imm(a0))
        y = (a0 if numberp(k1) else a1)
        m = (-1 if (not numberp(k)) else (((k >> 3) if al_num_eq((k & 7), 0) else -1) if al_truthy(tag_p) else k))
        ld = (xa_air_opt_lv_u8_zext_off(y, tag_p, lp, iv, fx) if ((m >= 0) and (m <= 127)) else None)
        if (ld is None):
            return None
        else:
            return [sym("mask"), head(ld), tail(ld), m]
    else:
        return None

# Matches `l.mul` operands `ma` of a Family-4 dot loop as signed-byte / masked-u7 `v.sdot` terms.
def xa_air_opt_lv_match_u8_mul(ma, k, aval, lp, iv, fx):
    s0 = xa_air_opt_lv_s8_term(nth(0, ma), None, lp, iv, fx)
    s1 = (None if (s0 is None) else xa_air_opt_lv_s8_term(nth(1, ma), aval, lp, iv, fx))
    t0 = (
        xa_air_opt_lv_s8_term(nth(0, ma), True, lp, iv, fx)
        if (al_truthy(aval) and ((s0 is None) or (s1 is None)))
        else None
    )
    t1 = (None if (t0 is None) else xa_air_opt_lv_s8_term(nth(1, ma), None, lp, iv, fx))
    if ((not (s0 is None)) and (not (s1 is None))):
        return [sym("u8sdot"), s0, s1, k, aval]
    elif ((not (t0 is None)) and (not (t1 is None))):
        return [sym("u8sdot"), t0, t1, k, aval]
    else:
        return None

# Emits overflow-free sum `(mo + hi)` and `(mo + lo)` bounds checks for an offset-indexed `u8-vec` term.
def xa_air_opt_lv_u8_chk_off(mb, os, pr, b0, lm1, iv, lp, fx, am, ms):
    mo = xa_air_opt_loop_mat(tail(os), lp, fx, am, ms, 0)
    if (mo is None):
        return None
    else:
        tag_p = al_eq(head(os), sym("tag"))
        u0 = (
            xa_air_opt_loop_emit(tail(mo), "lv_u0", "i64", "l.sar", [b0, [sym("imm-i"), 3]], fx)
            if ((not al_truthy(tag_p)) and al_truthy(iv[2]))
            else cons(b0, tail(mo))
        )
        lo_r = xa_air_opt_loop_emit2(
            tail(u0),
            "lv_ol",
            "i64",
            "lv_ov0",
            "b1",
            "l.add.ovf",
            [head(mo), head(u0)],
            fx
        )
        hi_r = xa_air_opt_loop_emit2(
            nth(2, lo_r),
            "lv_oh",
            "i64",
            "lv_ov1",
            "b1",
            "l.add.ovf",
            [head(mo), (lm1 if al_truthy(tag_p) else pr[3])],
            fx
        )
        z0 = xa_air_opt_loop_emit(
            nth(2, hi_r),
            "lv_z0",
            "i64",
            "l.zext",
            [[sym("imm-type"), "i64"], nth(1, lo_r)],
            fx
        )
        z1 = xa_air_opt_loop_emit(
            tail(z0),
            "lv_z1",
            "i64",
            "l.zext",
            [[sym("imm-type"), "i64"], nth(1, hi_r)],
            fx
        )
        zo = xa_air_opt_loop_emit(tail(z1), "lv_zo", "i64", "l.or", [head(z0), head(z1)], fx)
        c_ov = xa_air_opt_loop_emit(tail(zo), "lv_no", "b1", "l.eq", [head(zo), [sym("imm-i"), 0]], fx)
        ilo = (
            xa_air_opt_loop_emit(tail(c_ov), "lv_il", "i64", "l.sar", [nth(0, lo_r), [sym("imm-i"), 3]], fx)
            if al_truthy(tag_p)
            else cons(nth(0, lo_r), tail(c_ov))
        )
        ihi = (
            xa_air_opt_loop_emit(tail(ilo), "lv_ih", "i64", "l.sar", [nth(0, hi_r), [sym("imm-i"), 3]], fx)
            if al_truthy(tag_p)
            else cons(nth(0, hi_r), tail(ilo))
        )
        c_ge = xa_air_opt_loop_emit(tail(ihi), "lv_ge", "b1", "l.ge", [head(ilo), [sym("imm-i"), 0]], fx)
        c_lt = xa_air_opt_lv_chk_len(mb, 3, head(ihi), tail(c_ge), fx)
        ob = (
            xa_air_opt_loop_emit(tail(c_lt), "lv_ou", "i64", "l.sar", [head(mo), [sym("imm-i"), 3]], fx)
            if al_truthy(tag_p)
            else cons(head(mo), tail(c_lt))
        )
        boff = xa_air_opt_loop_emit(tail(ob), "lv_bo", "i64", "l.add", [head(ob), [sym("imm-i"), 11]], fx)
        cs0 = [head(c_ov), head(c_ge), head(c_lt)]
        if al_truthy(tag_p):
            al = xa_air_opt_loop_emit(tail(boff), "lv_oa", "i64", "l.and", [head(mo), [sym("imm-i"), 7]], fx)
            c_al = xa_air_opt_loop_emit(tail(al), "lv_oc", "b1", "l.eq", [head(al), [sym("imm-i"), 0]], fx)
            return [head(boff), cons(head(c_al), cs0), tail(c_al)]
        else:
            return [head(boff), cs0, tail(boff)]

# Materializes base, preheader bounds/overflow guards, byte offset and optional mask broadcast for one `v.sdot` term.
def xa_air_opt_lv_u8_chk_term(term, pr, b0, lm1, iv, lp, fx, am, ms):
    mb = xa_air_opt_loop_mat(nth(1, term), lp, fx, am, ms, 0)
    os = nth(2, term)
    vbty = [sym("vec"), "i8", 16]
    prep = (None if (mb is None) else ((
        lambda cl:
            [None, [head(cl)], tail(cl)]
    )(xa_air_opt_lv_chk_len(head(mb), 3, pr[3], tail(mb), fx)) if al_eq(head(os), sym("zero")) else xa_air_opt_lv_u8_chk_off(head(mb), os, pr, b0, lm1, iv, lp, fx, am, tail(mb))))
    if (prep is None):
        return None
    elif al_eq(head(term), sym("mask")):
        vm = xa_air_opt_loop_emit(
            nth(2, prep),
            "lv_vm",
            vbty,
            "v.broadcast",
            [[sym("imm-type"), vbty], [sym("imm-i"), nth(3, term)]],
            fx
        )
        return [head(mb), nth(0, prep), head(vm), nth(1, prep), tail(vm)]
    else:
        return [head(mb), nth(0, prep), None, nth(1, prep), nth(2, prep)]

# Checks `b0 >= 0`, `(b0 & 7) == 0`, and `tc <= max_tc`, then builds the 16-wide `v.sdot` loop: `(fn . vhdr)` or nil.
def xa_air_opt_lv_emit_u8_sdot(fn, fx, lp, iv, spec):
    dk = xa_air_opt_loop_disp(lp, fx, {})
    am = dk[2]
    pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, 16)
    b0 = (None if (pr is None) else xa_air_opt_loop_b0(iv, dk, pr[4], fx))
    lm1 = (
        None
        if (b0 is None)
        else xa_air_opt_loop_emit(tail(b0), "lv_lm", "i64", "l.sub", [pr[2], [sym("imm-i"), 1]], fx)
    )
    tc = (
        None
        if (lm1 is None)
        else xa_air_opt_loop_emit(tail(lm1), "lv_tc", "i64", "l.sub", [pr[2], head(b0)], fx)
    )
    c_tc = (
        None
        if (tc is None)
        else xa_air_opt_loop_emit(
            tail(tc),
            "lv_cm",
            "b1",
            "l.le",
            [head(tc), [sym("imm-i"), (4194176 if al_truthy(iv[2]) else 524272)]],
            fx
        )
    )
    c_al = (None if (c_tc is None) else ((
        lambda ba:
            xa_air_opt_loop_emit(tail(ba), "lv_bc", "b1", "l.eq", [head(ba), [sym("imm-i"), 0]], fx)
    )(xa_air_opt_loop_emit(tail(c_tc), "lv_ba", "i64", "l.and", [head(b0), [sym("imm-i"), 7]], fx)) if al_truthy(iv[2]) else cons(None, tail(c_tc))))
    ta = (
        None
        if (c_al is None)
        else xa_air_opt_lv_u8_chk_term(spec[1], pr, head(b0), head(lm1), iv, lp, fx, am, tail(c_al))
    )
    tb = (
        None
        if (ta is None)
        else xa_air_opt_lv_u8_chk_term(spec[2], pr, head(b0), head(lm1), iv, lp, fx, am, nth(4, ta))
    )
    if (tb is None):
        return None
    else:
        vty = [sym("vec"), "i32", 4]
        vz = xa_air_opt_loop_emit(
            nth(4, tb),
            "lv_vz",
            vty,
            "v.broadcast",
            [[sym("imm-type"), vty], [sym("imm-i"), 0]],
            fx
        )
        cs0 = append(nth(3, ta), append(nth(3, tb), cons(head(c_tc), pr[0])))
        all = xa_air_opt_loop_all((cs0 if (head(c_al) is None) else cons(head(c_al), cs0)), tail(vz), fx)
        tk0 = tail(all)[1]
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0)
        ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, True))
        tk1 = map_put(map_put(tk0, vb_nm, True), ve_nm, True)
        va_n = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], tk1)
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], [[va_n, vty]], vb_nm, ve_nm, map_put(tk1, va_n, True))
        vbody = xa_air_opt_lv_u8_sdot_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), ta, tb, iv, fx, nth(5, vh))
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        dterm = xa_air_mk_term(
            "br",
            [head(all), [sym("blk-ref"), nth(1, vh), append(dps, [head(vz)])], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        )
        return cons(
            xa_air_opt_loop_assemble(
                fn,
                fx,
                lp,
                {},
                [
                    xa_air_opt_loop_disp_blk(dk, tail(all), dterm),
                    nth(0, vh),
                    head(vbody),
                    xa_air_opt_lv_u8_sdot_exit(ve_nm, lp, spec, fx, tail(vbody))
                ],
                dk[0]
            ),
            nth(1, vh)
        )

# Builds the 16-wide `v.sdot` loop body block: returns `(blk . taken)`.
def xa_air_opt_lv_u8_sdot_body(vb_nm, vh_nm, hvars, evars, xv, ta, tb, iv, fx, taken):
    vbty = [sym("vec"), "i8", 16]
    vty = [sym("vec"), "i32", 4]
    ms0 = xa_air_opt_loop_ms(taken)
    u = (
        xa_air_opt_loop_emit(ms0, "lv_vu", "i64", "l.sar", [xv, [sym("imm-i"), 3]], fx)
        if al_truthy(iv[2])
        else cons(xv, ms0)
    )
    oa = xa_air_opt_loop_emit(
        tail(u),
        "lv_oa",
        "i64",
        "l.add",
        [head(u), ([sym("imm-i"), 11] if (nth(1, ta) is None) else nth(1, ta))],
        fx
    )
    ob = (
        oa
        if ((nth(1, ta) is None) and (nth(1, tb) is None))
        else xa_air_opt_loop_emit(
            tail(oa),
            "lv_ob",
            "i64",
            "l.add",
            [head(u), ([sym("imm-i"), 11] if (nth(1, tb) is None) else nth(1, tb))],
            fx
        )
    )
    la0 = xa_air_opt_loop_emit(
        tail(ob),
        "lv_la",
        vbty,
        "v.load",
        [[sym("imm-type"), vbty], nth(0, ta), head(oa)],
        fx
    )
    la = (
        la0
        if (nth(2, ta) is None)
        else xa_air_opt_loop_emit(tail(la0), "lv_ma", vbty, "v.and", [head(la0), nth(2, ta)], fx)
    )
    lb0 = xa_air_opt_loop_emit(
        tail(la),
        "lv_lb",
        vbty,
        "v.load",
        [[sym("imm-type"), vbty], nth(0, tb), head(ob)],
        fx
    )
    lb = (
        lb0
        if (nth(2, tb) is None)
        else xa_air_opt_loop_emit(tail(lb0), "lv_mb", vbty, "v.and", [head(lb0), nth(2, tb)], fx)
    )
    va2 = xa_air_opt_loop_emit(tail(lb), "lv_vd", vty, "v.sdot", [nth(0, evars), head(la), head(lb)], fx)
    in_ = xa_air_opt_lv_step_iv(xv, iv, 16, tail(va2), fx)
    blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump(
            [
                sym("blk-ref"),
                vh_nm,
                append(xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None), [head(va2)])
            ]
        ),
        None
    )
    return cons(blk, tail(in_)[1])

# Builds the `v.sdot` horizontal reduction exit block jumping to the scalar remainder loop.
def xa_air_opt_lv_u8_sdot_exit(ve_nm, lp, spec, fx, taken):
    vty = [sym("vec"), "i32", 4]
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    r = xa_air_opt_loop_name_vals(hps, fx, {}, taken)
    eps0 = xa_air_opt_loop_ren_params(hps, head(r), None)
    hvs = xa_air_opt_loop_param_vars(eps0, None)
    va_n = xa_air_opt_licm_fresh("lv_ea", "_", 0, fx[2], tail(r))
    sm = xa_air_opt_lv_red4_i32(
        [sym("var"), va_n],
        "l.add",
        xa_air_opt_loop_ms(map_put(tail(r), va_n, True)),
        fx
    )
    aidx = spec[3]
    comb = xa_air_opt_lv_add_acc(head(sm), nth(aidx, hvs), spec[4], tail(sm), fx)
    return xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, [[va_n, vty]]),
        xa_air_list_to_vec(reverse(tail(comb)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), lp[5], xa_air_opt_lv_set_nth(hvs, aidx, head(comb), 0, None)]),
        None
    )

# True when `op` with `attrs` is a plain non-safepoint memory store that cannot allocate, move objects, or run GC.
def xa_air_opt_gvn_store_only_p(op, attrs):
    return (
        al_bool((not al_truthy(xa_air_opt_gvn_special_attrs_p(attrs)))) and
        (al_equal(op, "l.store") or (al_equal(op, "l.storex") or al_equal(op, "v.store")))
    )

# True when GVN key `k` remains valid across a plain non-safepoint store.
# local
def xa_air_opt_gvn_store_keep_p(k, valtbl):
    if (not al_truthy(xa_air_opt_gvn_key_mem_p(k))):
        return True
    elif ((al_len(k) > 17) and al_truthy(string_eq_at(k, 0, "l.load:var:6:i64:"))):
        return xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(al_sub(k, 17, al_len(k)), valtbl))
    elif ((al_len(k) > 17) and al_truthy(string_eq_at(k, 0, "l.load:var:3:i64:"))):
        return xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(al_sub(k, 17, al_len(k)), valtbl))
    else:
        return None

# True when every key of `ks` survives a plain store, letting the caller reuse `av` without allocation.
# local
def xa_air_opt_gvn_store_all_p(ks, valtbl):
    if (ks is None):
        return True
    elif al_truthy(xa_air_opt_gvn_store_keep_p(head(ks), valtbl)):
        return xa_air_opt_gvn_store_all_p(tail(ks), valtbl)
    else:
        return None

# Rebuilds a GVN pmap keeping only keys that survive a plain non-safepoint store.
# local
def xa_air_opt_gvn_store_rebuild(ks, src, valtbl, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        keep = xa_air_opt_gvn_store_keep_p(k, valtbl)
        return xa_air_opt_gvn_store_rebuild(tail(ks), src, valtbl, (xa_air_opt_pmap_put(acc, k, src.get(k)) if al_truthy(keep) else acc))

# Handles a GVN barrier in `xa-air-opt-gvn-insts`.
def xa_air_opt_gvn_on_barrier(op, attrs, av, vctx, valtbl):
    if ((not (vctx is None)) and al_truthy(xa_air_opt_gvn_store_only_p(op, attrs))):
        m = av[0]
        ks = map_keys(m)
        if al_truthy(xa_air_opt_gvn_store_all_p(ks, valtbl)):
            return av
        else:
            pm = xa_air_opt_gvn_store_rebuild(ks, m, valtbl, xa_air_opt_pmap_empty())
            return [pm[0], pm[1], pm[2], xa_air_opt_gvn_av_safe(av)]
    else:
        return xa_air_opt_gvn_filter_pure(av)

# Extracts `(root-var . delta)` when `ins` is `(= (d i64) (l.add/l.sub (var x) (imm-i k)))` with `x : i64`, flattening `add-m`.
# local
def xa_air_opt_l_idx_add_entry(op, args, add_m, valtbl):
    if (not (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None))):
        return None
    else:
        a0 = nth(0, args)
        a1 = nth(1, args)
        t0 = xa_air_v_op_tag(a0)
        t1 = xa_air_v_op_tag(a1)
        pair = (cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)) if (al_equal(op, "l.add") and al_eq(t0, sym("var")) and al_eq(t1, sym("imm-i"))) else (cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0)) if (al_equal(op, "l.add") and al_eq(t0, sym("imm-i")) and al_eq(t1, sym("var"))) else ((
            lambda k:
                (
                    cons(xa_air_v_op_arg1(a0), (0 - k))
                    if (numberp(k) and (not f64p(k)) and al_truthy(xa_air_l_fixnum_fits(k)))
                    else None
                )
        )(xa_air_v_op_arg1(a1)) if (al_equal(op, "l.sub") and al_eq(t0, sym("var")) and al_eq(t1, sym("imm-i"))) else None)))
        if ((pair is None) or
            (not numberp(tail(pair))) or
            f64p(tail(pair)) or
            (not al_truthy(xa_air_l_fixnum_fits(tail(pair)))) or
            (not al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(head(pair), valtbl), "i64")))):
            return None
        else:
            prev = add_m.get(head(pair))
            if ((prev is None) or al_eq(head(prev), sym("shl"))):
                return pair
            else:
                sum_2 = (tail(prev) + tail(pair))
                if al_truthy(xa_air_l_fixnum_fits(sum_2)):
                    return cons(head(prev), sum_2)
                else:
                    return pair

# Returns native scaled-index byte scale `4` (`i32`, `k=2`) or `8` (`i64`/`val`/`ptr`/`f64`, `k=3`) for `(l.shl x k)`, else 0.
# local
def xa_air_opt_l_idx_shl_scale(tyop, k: int) -> int:
    ts = str(xa_air_v_op_arg1(tyop))
    if (al_num_eq(k, 2) and al_equal(ts, "i32")):
        return 4
    elif (al_num_eq(k, 3) and
        (al_equal(ts, "i64") or al_equal(ts, "val") or al_equal(ts, "ptr") or al_equal(ts, "f64"))):
        return 8
    else:
        return 0

# Folds `(l.loadx (type T) base (l.add x k) sc [d])` into `(l.loadx (type T) base x sc (d + k*sc))` when disp is 0..
# local
def xa_air_opt_l_idx_fold_loadx(ins, args, add_m):
    n = xa_list_len(args)
    if ((n < 4) or
        (n > 5) or
        (not al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, args)), sym("var"))) or
        (not al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i")))):
        return None
    else:
        hit = add_m.get(xa_air_v_op_arg1(nth(2, args)))
        sc = xa_air_v_op_arg1(nth(3, args))
        d = (0 if al_num_eq(n, 4) else (xa_air_v_op_arg1(nth(4, args)) if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) else None))
        if ((hit is None) or
            (d is None) or
            (not numberp(sc)) or
            f64p(sc) or
            (not al_truthy(xa_air_l_fixnum_fits(sc))) or
            (not numberp(d)) or
            f64p(d)):
            return None
        elif al_eq(head(hit), sym("shl")):
            nsc = (xa_air_opt_l_idx_shl_scale(nth(0, args), nth(2, hit)) if al_num_eq(sc, 1) else 0)
            if (nsc > 0):
                return xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.loadx",
                    (
                        [nth(0, args), nth(1, args), [sym("var"), nth(1, hit)], [sym("imm-i"), nsc], nth(4, args)]
                        if al_num_eq(n, 5)
                        else [nth(0, args), nth(1, args), [sym("var"), nth(1, hit)], [sym("imm-i"), nsc]]
                    ),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            else:
                return None
        elif (not (al_num_eq(sc, 1) or al_num_eq(sc, 2) or al_num_eq(sc, 4) or al_num_eq(sc, 8))):
            return None
        else:
            nd = (d + (tail(hit) * sc))
            if ((nd >= 0) and (nd <= 4095)):
                return xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.loadx",
                    [nth(0, args), nth(1, args), [sym("var"), head(hit)], nth(3, args), [sym("imm-i"), nd]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            else:
                return None

# Folds `(l.storex (type T) base (l.add x k) sc [d] val)` into `(l.storex (type T) base x sc (d + k*sc) val)`.
# local
def xa_air_opt_l_idx_fold_storex(ins, args, add_m):
    n = xa_list_len(args)
    if ((n < 5) or
        (n > 6) or
        (not al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, args)), sym("var"))) or
        (not al_eq(xa_air_v_op_tag(nth(3, args)), sym("imm-i")))):
        return None
    else:
        hit = add_m.get(xa_air_v_op_arg1(nth(2, args)))
        sc = xa_air_v_op_arg1(nth(3, args))
        d = (0 if al_num_eq(n, 5) else (xa_air_v_op_arg1(nth(4, args)) if al_eq(xa_air_v_op_tag(nth(4, args)), sym("imm-i")) else None))
        vop = (nth(5, args) if al_num_eq(n, 6) else nth(4, args))
        if ((hit is None) or
            al_eq(head(hit), sym("shl")) or
            (d is None) or
            (not numberp(sc)) or
            f64p(sc) or
            (not al_truthy(xa_air_l_fixnum_fits(sc))) or
            (not numberp(d)) or
            f64p(d) or
            (not (al_num_eq(sc, 1) or al_num_eq(sc, 2) or al_num_eq(sc, 4) or al_num_eq(sc, 8)))):
            return None
        else:
            nd = (d + (tail(hit) * sc))
            if ((nd >= 0) and (nd <= 4095)):
                return xa_air_mk_inst(
                    None,
                    "l.storex",
                    [nth(0, args), nth(1, args), [sym("var"), head(hit)], nth(3, args), [sym("imm-i"), nd], vop],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            else:
                return None

# Rewrites one block's indexed loads and stores without crossing any safepoint barrier.
# local
def xa_air_opt_l_idx_insts(insts: list[Any], i: int, n: int, valtbl, add_m, sar3_m, bsar_m, safe_m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        dsts = xa_air_inst_dsts(ins)
        rw0 = (None if al_num_eq(al_len(add_m), 0) else (xa_air_opt_l_idx_fold_loadx(ins, args, add_m) if al_equal(op, "l.loadx") else (xa_air_opt_l_idx_fold_storex(ins, args, add_m) if al_equal(op, "l.storex") else None)))
        sr = (
            xa_air_opt_l_idx_fold_sar3(ins, op, args, sar3_m, bsar_m, safe_m, valtbl)
            if ((rw0 is None) and
                (al_len(sar3_m) > 0) and
                (al_equal(op, "l.loadx") or al_equal(op, "l.storex")))
            else cons(None, bsar_m)
        )
        rw = (head(sr) if (rw0 is None) else rw0)
        bsar1 = tail(sr)
        ins1 = (ins if (rw is None) else rw)
        chg1 = (chg if al_truthy(chg) else al_bool((not (rw is None))))
        nacc = (cons(ins1, acc) if al_truthy(chg) else (cons(ins1, xa_air_opt_gvn_prefix(insts, 0, i, None)) if (not (rw is None)) else None))
        is_bar = (
            True
            if al_equal(op, "h.arena.exit")
            else (
                al_bool((not al_truthy(xa_air_opt_gvn_store_only_p(op, attrs))))
                if al_truthy(xa_air_opt_gvn_barrier_p(op, attrs))
                else None
            )
        )
        nadd = ({} if al_truthy(is_bar) else ((
            lambda e:
                (add_m if (e is None) else map_put(add_m, xa_air_v_dst_name(head(dsts)), e))
        )(xa_air_opt_l_idx_add_entry(op, args, add_m, valtbl)) if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(xa_air_v_dst_type(head(dsts)), "i64")) else (map_put(add_m, xa_air_v_dst_name(head(dsts)), [sym("shl"), xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args))]) if (al_equal(op, "l.shl") and
            (attrs is None) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(xa_air_v_dst_type(head(dsts)), "i64") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
            al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(nth(0, args)), valtbl), "i64")) and
            al_truthy((
                lambda k:
                    (
                        numberp(k) and
                        (al_bool((not f64p(k))) and (al_bool(al_num_eq(k, 2)) or al_bool(al_num_eq(k, 3))))
                    )
            )(xa_air_v_op_arg1(nth(1, args))))) else add_m)))
        nsar3 = ({} if al_truthy(is_bar) else ((
            lambda se:
                (sar3_m if (se is None) else map_put(sar3_m, xa_air_v_dst_name(head(dsts)), se))
        )(xa_air_opt_l_idx_sar3_entry(args, add_m, valtbl)) if (al_equal(op, "l.sar") and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(xa_air_v_dst_type(head(dsts)), "i64")) else sar3_m))
        nsafe = xa_air_opt_l_idx_safe_track(op, args, dsts, safe_m, valtbl)
        nbsar = ({} if al_truthy(is_bar) else bsar1)
        return xa_air_opt_l_idx_insts(insts, al_wrap((i + 1)), n, valtbl, nadd, nsar3, nbsar, nsafe, nacc, chg1)

# Applies `xa-air-opt-l-idx-insts` and `xa-air-opt-l-sink-cmp-sel` across blocks `b..nb-1`, returning `(blocks . changed)`.
# local
def xa_air_opt_l_idx_blks(blocks: list[Any], b: int, nb: int, valtbl, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r0 = xa_air_opt_l_idx_insts(insts, 0, al_len(insts), valtbl, {}, {}, {}, {}, None, None)
        r1 = xa_air_opt_l_sink_cmp_sel(head(r0), 0, al_len(head(r0)), None, None)
        bchg = al_or(tail(r0), lambda: tail(r1))
        nblk = (
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r1),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(bchg)
            else blk
        )
        return xa_air_opt_l_idx_blks(blocks, al_wrap((b + 1)), nb, valtbl, cons(nblk, acc), (chg if al_truthy(chg) else bchg))

# Post-loop `-O2` pass folding intra-block `(l.add x k)` offsets directly into `l.loadx`/`l.storex` displacements.
def xa_air_opt_l_idx_disp_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        r = xa_air_opt_l_idx_blks(blocks, 0, al_len(blocks), xa_air_fn_valtbl(fn), None, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, head(r), xa_air_fn_blkidx(fn)))

# True when `insts[i..n)` contains an overflow-checked arithmetic op (`l.add.ovf`, `l.sub.ovf`.
# local
def xa_air_opt_l_has_ovf_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))
        if (al_equal(op, "l.add.ovf") or al_equal(op, "l.sub.ovf") or al_equal(op, "l.mul.ovf")):
            return True
        else:
            return xa_air_opt_l_has_ovf_p(insts, al_wrap((i + 1)), n)

# Canonical string representation of one scalar operand (`var` or `imm-i`) for intra-block CSE keys, else nil.
# local
def xa_air_opt_l_ovf_op_str(opnd):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(opnd)
        return ("v" + str(al_len(vn)) + ":" + vn)
    elif al_eq(tg, sym("imm-i")):
        return ("i:" + str(xa_air_v_op_arg1(opnd)))
    elif al_eq(tg, sym("imm-type")):
        return ("t:" + str(xa_air_v_op_arg1(opnd)))
    else:
        return None

# Lexicographic `a > b` over strings in pure Stage-0 Lisp for canonicalizing commutative CSE keys.
# local
def xa_air_opt_l_ovf_str_gt_loop(a: str, b: str, i: int, na: int, nb: int) -> bool:
    if (i >= na):
        return None
    elif (i >= nb):
        return True
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if (ca > cb):
            return True
        elif (ca < cb):
            return None
        else:
            return xa_air_opt_l_ovf_str_gt_loop(a, b, al_wrap((i + 1)), na, nb)

# Builds a canonical key for a 1- or 2-arg pure op, ordering commutative operands lexicographically.
# local
def xa_air_opt_l_ovf_key(op, args, comm_p):
    if (not pairp(args)):
        return None
    elif (tail(args) is None):
        s0 = xa_air_opt_l_ovf_op_str(head(args))
        if (s0 is None):
            return None
        else:
            return (op + "|" + s0)
    elif (tail(tail(args)) is None):
        s0 = xa_air_opt_l_ovf_op_str(nth(0, args))
        s1 = xa_air_opt_l_ovf_op_str(nth(1, args))
        if ((s0 is None) or (s1 is None)):
            return None
        elif (al_truthy(comm_p) and
            al_truthy(xa_air_opt_l_ovf_str_gt_loop(s0, s1, 0, al_len(s0), al_len(s1)))):
            return (op + "|" + s1 + "|" + s0)
        else:
            return (op + "|" + s0 + "|" + s1)
    else:
        return None

# Merges two small variable sets (maps `v -> t`) up to cap 48 for `l.and`/`l.or` idempotence tracking.
# local
def xa_air_opt_l_ovf_set_merge(ks, m, cap):
    if ((ks is None) or (al_len(m) >= cap)):
        return m
    else:
        return xa_air_opt_l_ovf_set_merge(tail(ks), map_put(m, head(ks), True), cap)

# Returns the combined operand set of `(op va vb)` for associative/idempotent `l.and` or `l.or`.
# local
def xa_air_opt_l_ovf_chain_set(va, vb, cm):
    sa = cm.get(va)
    sb = cm.get(vb)
    m0 = map_put(map_put(({} if (sa is None) else sa), va, True), vb, True)
    if (sb is None):
        return m0
    else:
        return xa_air_opt_l_ovf_set_merge(map_keys(sb), m0, 48)

# Checks whether `(l.and va vb)` or `(l.or va vb)` is redundant with a same-typed operand already folded into the chain.
# local
def xa_air_opt_l_ovf_idemp(a0, a1, d0ty, cm, valtbl):
    if (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_eq(xa_air_v_op_tag(a1), sym("var"))):
        va = xa_air_v_op_arg1(a0)
        vb = xa_air_v_op_arg1(a1)
        sa = cm.get(va)
        sb = cm.get(vb)
        r = (a0 if al_equal(va, vb) else (a0 if ((not (sa is None)) and (vb in sa)) else (a1 if ((not (sb is None)) and (va in sb)) else None)))
        if ((not (r is None)) and
            al_truthy(xa_air_type_eq_p(d0ty, xa_air_v_val_type(xa_air_v_op_arg1(r), valtbl)))):
            return r
        else:
            return None
    else:
        return None

# Classifies pure 1-result ops eligible for intra-block CSE alongside `*.ovf` dispatch deduplication.
# local
def xa_air_opt_l_ovf_pure_comm(op):
    if (al_equal(op, "l.add") or
        al_equal(op, "l.mul") or
        al_equal(op, "l.and") or
        al_equal(op, "l.or") or
        al_equal(op, "l.eq") or
        al_equal(op, "l.ne")):
        return sym("comm")
    elif (al_equal(op, "l.zext") or
        al_equal(op, "l.sub") or
        al_equal(op, "l.lt") or
        al_equal(op, "l.le") or
        al_equal(op, "l.gt") or
        al_equal(op, "l.ge") or
        al_equal(op, "l.ult") or
        al_equal(op, "l.ule") or
        al_equal(op, "l.ugt") or
        al_equal(op, "l.uge") or
        al_equal(op, "l.sar") or
        al_equal(op, "l.shl")):
        return sym("ord")
    else:
        return None

# Deduplicates 2-result `*.ovf`, 1-result pure ops, and redundant `l.and`/`l.or` chain ops inside one block.
# local
def xa_air_opt_l_ovf_insts(insts: list[Any], i: int, n: int, valtbl, subst, ovf_m, pure_m, and_m, or_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), subst, chg]
    else:
        orig = al_vec_ref(insts, i)
        ins = (orig if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(orig, subst))
        sub_chg = al_bool((not al_eq(ins, orig)))
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        facts = xa_air_inst_facts(ins)
        attrs = xa_air_inst_attrs(ins)
        nacc_keep = (cons(ins, acc) if al_truthy(chg) else (cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(sub_chg) else None))
        chg_keep = (chg if al_truthy(chg) else sub_chg)
        if (al_equal(op, "h.arena.exit") or
            (al_truthy(xa_air_opt_gvn_barrier_p(op, attrs)) and
                (not al_truthy(xa_air_opt_gvn_store_only_p(op, attrs))))):
            return xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, subst, {}, {}, {}, {}, nacc_keep, chg_keep)
        elif ((attrs is None) and
            (al_equal(op, "l.add.ovf") or al_equal(op, "l.sub.ovf") or al_equal(op, "l.mul.ovf")) and
            pairp(dsts) and
            pairp(tail(dsts)) and
            (tail(tail(dsts)) is None)):
            k = xa_air_opt_l_ovf_key(op, args, al_bool((not al_equal(op, "l.sub.ovf"))))
            hit = (None if (k is None) else ovf_m.get(k))
            d0 = xa_air_v_dst_name(nth(0, dsts))
            d1 = xa_air_v_dst_name(nth(1, dsts))
            if ((not (hit is None)) and ((facts is None) or al_equal(facts, nth(2, hit)))):
                return xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, map_put(map_put(subst, d0, [sym("var"), nth(0, hit)]), d1, [sym("var"), nth(1, hit)]), ovf_m, pure_m, and_m, or_m, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            else:
                return xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, subst, (ovf_m if ((k is None) or (not (hit is None))) else map_put(ovf_m, k, [d0, d1, facts])), pure_m, and_m, or_m, nacc_keep, chg_keep)
        elif ((attrs is None) and pairp(dsts) and (tail(dsts) is None)):
            d0 = xa_air_v_dst_name(head(dsts))
            d0ty = xa_air_v_dst_type(head(dsts))
            is_and = (al_equal(op, "l.and") and (pairp(args) and pairp(tail(args))))
            is_or = (al_equal(op, "l.or") and (pairp(args) and pairp(tail(args))))
            idemp = (None if (not (facts is None)) else (xa_air_opt_l_ovf_idemp(nth(0, args), nth(1, args), d0ty, and_m, valtbl) if al_truthy(is_and) else (xa_air_opt_l_ovf_idemp(nth(0, args), nth(1, args), d0ty, or_m, valtbl) if al_truthy(is_or) else None)))
            pk = (None if (not (idemp is None)) else xa_air_opt_l_ovf_pure_comm(op))
            k0 = (None if (pk is None) else xa_air_opt_l_ovf_key(op, args, al_eq(pk, sym("comm"))))
            k = (None if (k0 is None) else (str(d0ty) + "|" + k0))
            hit = (None if (k is None) else pure_m.get(k))
            if (not (idemp is None)):
                return xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, map_put(subst, d0, idemp), ovf_m, pure_m, and_m, or_m, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            elif ((not (hit is None)) and
                al_truthy(xa_air_type_eq_p(d0ty, nth(1, hit))) and
                ((facts is None) or al_equal(facts, nth(2, hit)))):
                return xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, map_put(subst, d0, [sym("var"), nth(0, hit)]), ovf_m, pure_m, and_m, or_m, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            else:
                npure = (pure_m if ((k is None) or (not (hit is None))) else map_put(pure_m, k, [d0, d0ty, facts]))
                vv_same = (
                    (
                        (
                            (
                                xa_air_type_eq_p(d0ty, xa_air_v_val_type(xa_air_v_op_arg1(nth(1, args)), valtbl))
                                if al_truthy(xa_air_type_eq_p(d0ty, xa_air_v_val_type(xa_air_v_op_arg1(nth(0, args)), valtbl)))
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))
                        else None
                    )
                    if al_truthy((is_and if al_truthy(is_and) else is_or))
                    else None
                )
                nand = (
                    map_put(and_m, d0, xa_air_opt_l_ovf_chain_set(xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args)), and_m))
                    if (al_truthy(is_and) and al_truthy(vv_same))
                    else and_m
                )
                nor = (
                    map_put(or_m, d0, xa_air_opt_l_ovf_chain_set(xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args)), or_m))
                    if (al_truthy(is_or) and al_truthy(vv_same))
                    else or_m
                )
                return xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, subst, ovf_m, npure, nand, nor, nacc_keep, chg_keep)
        else:
            return xa_air_opt_l_ovf_insts(insts, al_wrap((i + 1)), n, valtbl, subst, ovf_m, pure_m, and_m, or_m, nacc_keep, chg_keep)

# Walks blocks `b..nb-1`, running `xa-air-opt-l-ovf-insts` on any block that contains a `*.ovf` instruction.
# local
def xa_air_opt_l_ovf_blks(blocks: list[Any], b: int, nb: int, valtbl, gsubst, acc, chg):
    if (b >= nb):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), gsubst, chg]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        if (not al_truthy(xa_air_opt_l_has_ovf_p(insts, 0, ni))):
            return xa_air_opt_l_ovf_blks(blocks, al_wrap((b + 1)), nb, valtbl, gsubst, cons(blk, acc), chg)
        else:
            r = xa_air_opt_l_ovf_insts(insts, 0, ni, valtbl, gsubst, {}, {}, {}, {}, None, None)
            nsubst = nth(1, r)
            term0 = xa_air_blk_term(blk)
            nterm = (term0 if al_num_eq(al_len(nsubst), 0) else xa_air_opt_subst_term(term0, nsubst))
            bchg = al_or(nth(2, r), lambda: al_bool((not al_eq(nterm, term0))))
            nblk = (
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, r),
                    nterm,
                    xa_air_blk_attrs(blk)
                )
                if al_truthy(bchg)
                else blk
            )
            return xa_air_opt_l_ovf_blks(blocks, al_wrap((b + 1)), nb, valtbl, nsubst, cons(nblk, acc), (chg if al_truthy(chg) else bchg))

# Post-loop `-O2` pass deduplicating 2-result `*.ovf` arithmetic and redundant `l.and`/`l.or` chains in dispatch blocks.
def xa_air_opt_l_ovf_cse_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        r = xa_air_opt_l_ovf_blks(blocks, 0, nb, xa_air_fn_valtbl(fn), {}, None, None)
        if (not al_truthy(nth(2, r))):
            return fn
        else:
            b1 = nth(0, r)
            gs = nth(1, r)
            b2 = (xa_air_opt_apply_subst_blks(b1, 0, nb, gs, None) if (al_len(gs) > 0) else b1)
            return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, b2, xa_air_fn_blkidx(fn)))

# True when any block of `blocks[b..nb)` contains an `l.fcmp` instruction (fast gate.
# local
def xa_air_opt_l_fabs_has_fcmp_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_opt_l_fabs_insts_fcmp_p(insts, 0, al_len(insts))):
            return True
        else:
            return xa_air_opt_l_fabs_has_fcmp_p(blocks, al_wrap((b + 1)), nb)

# True when `insts[i..n)` contains an `l.fcmp` instruction.
# local
def xa_air_opt_l_fabs_insts_fcmp_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return None
    elif al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))), "l.fcmp"):
        return True
    else:
        return xa_air_opt_l_fabs_insts_fcmp_p(insts, al_wrap((i + 1)), n)

# True when `op` is a `var` defined by `(l.bitcast (type f64) (i 0))` (exact IEEE-754 +0.0).
# local
def xa_air_opt_l_fabs_zero_p(op, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    else:
        ins = xa_air_opt_l_kgf_def(xa_air_v_op_arg1(op), valtbl, blocks)
        return (
            (
                (
                    lambda as_:
                        (
                            pairp(as_) and
                            (
                                pairp(tail(as_)) and
                                (
                                    al_bool((tail(tail(as_)) is None)) and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                                        (
                                            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "f64") and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                                al_equal(xa_air_v_op_arg1(nth(1, as_)), 0)
                                            )
                                        )
                                    )
                                )
                            )
                        )
                )(xa_air_inst_args(ins))
                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.bitcast")
                else None
            )
            if (not (ins is None))
            else None
        )

# Returns `(x-var z-var)` when `ins` is `(= (c b1) (l.fcmp (sym pred) (var x) (var z)))` with `z == +0.0`.
# local
def xa_air_opt_l_fabs_match_cmp(ins, pred, valtbl, blocks):
    if ((ins is None) or (not al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fcmp"))):
        return None
    else:
        as_ = xa_air_inst_args(ins)
        if (pairp(as_) and
            pairp(tail(as_)) and
            pairp(tail(tail(as_))) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), pred) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_truthy(xa_air_opt_l_fabs_zero_p(nth(2, as_), valtbl, blocks))):
            return cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)))
        else:
            return None

# True when `ins` is `(= (nx f64) (l.fsub (var z) (var x)))`, returning `nx` or nil.
# local
def xa_air_opt_l_fabs_fsub_dst(ins, x, z):
    if ((ins is None) or (not al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fsub"))):
        return None
    else:
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            pairp(tail(as_)) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), z) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), x)):
            return xa_air_v_dst_name(head(ds))
        else:
            return None

# True when `ins` is `(= (nv val) (h.const nil))`, returning `nv` or nil.
# local
def xa_air_opt_l_fabs_nil_dst(ins):
    if ((ins is None) or (not al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "h.const"))):
        return None
    else:
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-nil"))):
            return xa_air_v_dst_name(head(ds))
        else:
            return None

# Returns index where `xs` equals `(var vx)` and `ys` equals `(var vy)` with all other elements equal, else -1.
# local
def xa_air_opt_l_fabs_diff_pos(xs, ys, vx, vy, i: int, pos: int) -> int:
    if ((xs is None) and (ys is None)):
        return pos
    elif ((xs is None) or (ys is None)):
        return -1
    elif al_equal(head(xs), head(ys)):
        return xa_air_opt_l_fabs_diff_pos(tail(xs), tail(ys), vx, vy, al_wrap((i + 1)), pos)
    elif ((pos < 0) and al_equal(head(xs), [sym("var"), vx]) and al_equal(head(ys), [sym("var"), vy])):
        return xa_air_opt_l_fabs_diff_pos(tail(xs), tail(ys), vx, vy, al_wrap((i + 1)), i)
    else:
        return -1

# Replaces element `pos` of list `xs` with `nv`.
# local
def xa_air_opt_l_fabs_set_nth(xs, pos: int, nv, i: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_opt_l_fabs_set_nth(tail(xs), pos, nv, al_wrap((i + 1)), cons((nv if al_num_eq(i, pos) else head(xs)), acc))

# True when operand list `ops` references variable `vn` (directly, not inside blk-refs).
# local
def xa_air_opt_l_fabs_ops_has_p(ops, vn):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and al_equal(xa_air_v_op_arg1(head(ops)), vn)):
        return True
    else:
        return xa_air_opt_l_fabs_ops_has_p(tail(ops), vn)

# Collects target block parameter names that receive `vn` across `blk-ref` args in `ops`, or `'bad` on non-f64/other use.
# local
def xa_air_opt_l_fabs_bref_targets(bargs, params, vn, acc):
    if ((bargs is None) or (params is None)):
        return acc
    elif (al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(bargs)), vn)):
        if al_equal(xa_air_v_param_type(head(params)), "f64"):
            return xa_air_opt_l_fabs_bref_targets(tail(bargs), tail(params), vn, cons(xa_air_v_param_name(head(params)), acc))
        else:
            return sym("bad")
    else:
        return xa_air_opt_l_fabs_bref_targets(tail(bargs), tail(params), vn, acc)

# Walks `insts[i..n)` checking that every use of `vn` is an `l.fcmp` instruction.
# local
def xa_air_opt_l_fabs_insts_fcmp_only_p(insts: list[Any], i: int, n: int, vn):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        if (al_truthy(xa_air_opt_l_fabs_ops_has_p(xa_air_inst_args(ins), vn)) and
            (not al_equal(op, "l.fcmp"))):
            return None
        else:
            return xa_air_opt_l_fabs_insts_fcmp_only_p(insts, al_wrap((i + 1)), n, vn)

# Checks terminator uses of `vn` in block `blk`, pushing receiving `f64` block params onto `wl`, or returning `'bad`.
# local
def xa_air_opt_l_fabs_term_flow(term, vn, blocks, blkidx, wl):
    if (term is None):
        return wl
    else:
        op = xa_air_opt_licm_opstr(xa_air_term_op(term))
        args = xa_air_term_args(term)
        if (al_equal(op, "jump") or al_equal(op, "br")):
            return xa_air_opt_l_fabs_term_brefs(args, vn, blocks, blkidx, wl)
        elif al_truthy(xa_air_opt_licm_str_in_p(vn, xa_air_opt_licm_term_vars(args, None))):
            return sym("bad")
        else:
            return wl

# Walks `blk-ref` operands of a `jump`/`br` terminator collecting `f64` params receiving `vn`.
# local
def xa_air_opt_l_fabs_term_brefs(args, vn, blocks, blkidx, wl):
    if (args is None):
        return wl
    elif al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")):
        tid = blkidx.get(xa_air_v_op_arg1(head(args)))
        tblk = (None if (tid is None) else al_vec_ref(blocks, tid))
        r = (
            sym("bad")
            if (tblk is None)
            else xa_air_opt_l_fabs_bref_targets(xa_air_v_op_arg2(head(args)), xa_air_blk_params(tblk), vn, wl)
        )
        if al_eq(r, sym("bad")):
            return sym("bad")
        else:
            return xa_air_opt_l_fabs_term_brefs(tail(args), vn, blocks, blkidx, r)
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and al_equal(xa_air_v_op_arg1(head(args)), vn)):
        return sym("bad")
    else:
        return xa_air_opt_l_fabs_term_brefs(tail(args), vn, blocks, blkidx, wl)

# Scans all blocks `b..nb-1` checking that `vn` only feeds `l.fcmp` and `f64` block params (returning new `wl` or `'bad`).
# local
def xa_air_opt_l_fabs_scan_one(blocks: list[Any], b: int, nb: int, blkidx, vn, wl):
    if (b >= nb):
        return wl
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        if (not al_truthy(xa_air_opt_l_fabs_insts_fcmp_only_p(insts, 0, al_len(insts), vn))):
            return sym("bad")
        else:
            wl1 = xa_air_opt_l_fabs_term_flow(xa_air_blk_term(blk), vn, blocks, blkidx, wl)
            if al_eq(wl1, sym("bad")):
                return sym("bad")
            else:
                return xa_air_opt_l_fabs_scan_one(blocks, al_wrap((b + 1)), nb, blkidx, vn, wl1)

# True when `vn` (and every `f64` block parameter it flows into) is ONLY ever used by `l.fcmp` (bit-exact for -0.0 & -NaN).
# local
def xa_air_opt_l_fabs_fcmp_only_p(wl, seen, blocks, blkidx, fuel: int):
    if (wl is None):
        return True
    elif (fuel <= 0):
        return None
    elif (head(wl) in seen):
        return xa_air_opt_l_fabs_fcmp_only_p(tail(wl), seen, blocks, blkidx, fuel)
    else:
        r = xa_air_opt_l_fabs_scan_one(blocks, 0, al_len(blocks), blkidx, head(wl), tail(wl))
        if al_eq(r, sym("bad")):
            return None
        else:
            return xa_air_opt_l_fabs_fcmp_only_p(r, map_put(seen, head(wl), True), blocks, blkidx, al_wrap((fuel - 1)))

# True when `cvar` in `blk` is an ordered `l.fcmp` (`olt`/`ole`/`ogt`/`oge`/`oeq`) involving `vn` (so NaN is always false).
# local
def xa_air_opt_l_fabs_ord_cmp_p(blk, cvar, vn):
    insts = xa_air_blk_insts(blk)
    ci = xa_air_opt_l_fmm_def(insts, al_wrap((al_len(insts) - 1)), cvar)
    if ((ci is None) or (not al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ci)), "l.fcmp"))):
        return None
    else:
        as_ = xa_air_inst_args(ci)
        pr = (
            str(xa_air_v_op_arg1(nth(0, as_)))
            if (pairp(as_) and al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")))
            else ""
        )
        return (
            (
                al_equal(pr, "ogt") or
                (al_equal(pr, "oge") or (al_equal(pr, "olt") or (al_equal(pr, "ole") or al_equal(pr, "oeq"))))
            ) and
            (al_equal(nth(1, as_), [sym("var"), vn]) or al_equal(nth(2, as_), [sym("var"), vn]))
        )

# True when every use of `vn` in blocks `b..nb-1` is `l.fcmp` or on the TRUE arm of an ordered `l.fcmp` of `vn`.
# local
def xa_air_opt_l_fabs_no_nan_blks_p(blocks: list[Any], b: int, nb: int, vn):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        if (not al_truthy(xa_air_opt_l_fabs_insts_fcmp_only_p(insts, 0, al_len(insts), vn))):
            return None
        else:
            op = ("" if (term is None) else xa_air_opt_licm_opstr(xa_air_term_op(term)))
            as_ = (None if (term is None) else xa_air_term_args(term))
            ok = (True if (term is None) else ((
                lambda in_t, in_f:
                    (
                        (
                            True
                            if (not al_truthy(in_t))
                            else xa_air_opt_l_fabs_ord_cmp_p(blk, xa_air_v_op_arg1(nth(0, as_)), vn)
                        )
                        if (not al_truthy(in_f))
                        else None
                    )
            )(xa_air_opt_l_fabs_ops_has_p(xa_air_v_op_arg2(nth(1, as_)), vn), xa_air_opt_l_fabs_ops_has_p(xa_air_v_op_arg2(nth(2, as_)), vn)) if (al_equal(op, "br") and
                al_num_eq(xa_list_len(as_), 3) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("blk-ref"))) else al_bool((not al_truthy(xa_air_opt_licm_str_in_p(vn, xa_air_opt_licm_term_vars(as_, None)))))))
            if al_truthy(ok):
                return xa_air_opt_l_fabs_no_nan_blks_p(blocks, al_wrap((b + 1)), nb, vn)
            else:
                return None

# True when `b1` is the exact 3-inst f64-boxing return block storing companion `fvar`.
# local
def xa_air_opt_l_fabs_box_ret_p(b1, fvar):
    ins = xa_air_blk_insts(b1)
    tm = xa_air_blk_term(b1)
    if (not (al_num_eq(al_len(ins), 3) and
        (not (tm is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret"))):
        return None
    else:
        i0 = ins[0]
        i1 = ins[1]
        i2 = ins[2]
        p0 = xa_air_sroa_dst1(i0)
        r2 = xa_air_sroa_dst1(i2)
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i2)), "l.tag") and
                                    (
                                        al_equal(xa_air_inst_args(i2), [[sym("var"), p0], [sym("imm-i"), 5]]) and
                                        al_equal(xa_air_term_args(tm), [[sym("var"), r2]])
                                    )
                                )
                                if al_truthy((
                                    lambda a1:
                                        (
                                            al_bool(al_num_eq(xa_list_len(a1), 4)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type")) and
                                                (
                                                    al_equal(str(xa_air_v_op_arg1(nth(0, a1))), "f64") and
                                                    (
                                                        al_equal(nth(1, a1), [sym("var"), p0]) and
                                                        (al_equal(nth(2, a1), [sym("imm-i"), 8]) and al_equal(nth(3, a1), [sym("var"), fvar]))
                                                    )
                                                )
                                            )
                                        )
                                )(xa_air_inst_args(i1)))
                                else None
                            )
                            if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.store")
                            else None
                        )
                        if al_equal(xa_air_inst_args(i0), [[sym("imm-i"), 16], [sym("imm-i"), 4312]])
                        else None
                    )
                    if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.alloc")
                    else None
                )
                if (not (r2 is None))
                else None
            )
            if (not (p0 is None))
            else None
        )

# True when `blk` is a shadow-box nil-check block.
# local
def xa_air_opt_l_fabs_nil_check_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt):
    insts = xa_air_blk_insts(blk)
    ni = al_len(insts)
    term = xa_air_blk_term(blk)
    if (not (al_num_eq(ni, 2) and
        (not (term is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"))):
        return None
    else:
        i0 = insts[0]
        i1 = insts[1]
        d0 = xa_air_sroa_dst1(i0)
        d1 = xa_air_sroa_dst1(i1)
        ta = xa_air_term_args(term)
        t1 = (
            blkidx.get(xa_air_v_op_arg1(nth(1, ta)))
            if (al_num_eq(xa_list_len(ta), 3) and
                al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
                (xa_air_v_op_arg2(nth(1, ta)) is None))
            else None
        )
        t2 = (
            blkidx.get(xa_air_v_op_arg1(nth(2, ta)))
            if (al_num_eq(xa_list_len(ta), 3) and
                al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) and
                (xa_air_v_op_arg2(nth(2, ta)) is None))
            else None
        )
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            lambda b1:
                                                (
                                                    lambda b2:
                                                        (
                                                            lambda tm2:
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                xa_air_opt_l_fabs_box_ret_p(b1, fvar)
                                                                                if al_equal(xa_air_term_args(tm2), [[sym("var"), sb]])
                                                                                else None
                                                                            )
                                                                            if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm2)), "ret")
                                                                            else None
                                                                        )
                                                                        if (not (tm2 is None))
                                                                        else None
                                                                    )
                                                                    if al_num_eq(al_len(xa_air_blk_insts(b2)), 0)
                                                                    else None
                                                                )
                                                        )(xa_air_blk_term(b2))
                                                )(al_vec_ref(blocks, t2))
                                        )(al_vec_ref(blocks, t1))
                                        if al_equal(pred_cnt.get(t2), 1)
                                        else None
                                    )
                                    if (not (t2 is None))
                                    else None
                                )
                                if (not (t1 is None))
                                else None
                            )
                            if al_equal(nth(0, ta), [sym("var"), d1])
                            else None
                        )
                        if al_equal(xa_air_inst_args(i1), [[sym("var"), d0], [sym("imm-i"), 7]])
                        else None
                    )
                    if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.eq")
                    else None
                )
                if al_equal(xa_air_inst_args(i0), [[sym("var"), sb]])
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.val.bits")
            else None
        )

# True when `blk` is a bare `(ret sb)` block entered solely as the non-nil return arm of a verified nil-check block.
# local
def xa_air_opt_l_fabs_sb_ret_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt):
    tm = xa_air_blk_term(blk)
    return (
        (
            (
                (
                    xa_air_opt_l_fabs_any_nil_check_for_p(blocks, 0, al_len(blocks), xa_air_blk_name(blk), fvar, sb, blkidx, pred_cnt)
                    if al_equal(xa_air_term_args(tm), [[sym("var"), sb]])
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret")
                else None
            )
            if (not (tm is None))
            else None
        )
        if al_num_eq(al_len(xa_air_blk_insts(blk)), 0)
        else None
    )

# True when some block.
# local
def xa_air_opt_l_fabs_any_nil_check_for_p(blocks: list[Any], b: int, nb: int, rname, fvar, sb, blkidx, pred_cnt):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"))
            else None
        )
        if (al_num_eq(xa_list_len(ta), 3) and
            al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) and
            al_equal(xa_air_v_op_arg1(nth(2, ta)), rname) and
            al_truthy(xa_air_opt_l_fabs_nil_check_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt))):
            return True
        else:
            return xa_air_opt_l_fabs_any_nil_check_for_p(blocks, al_wrap((b + 1)), nb, rname, fvar, sb, blkidx, pred_cnt)

# Collects paired `(f64-param . val-param)` targets receiving `(fvar . sb)` across `blk-ref`s, or `'bad` on any other use.
# local
def xa_air_opt_l_fabs_sb_scan(blocks: list[Any], b: int, nb: int, blkidx, pred_cnt, fvar, sb, wl):
    if (b >= nb):
        return wl
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        used_i = xa_air_opt_l_fabs_insts_has_p(insts, 0, ni, sb)
        if (al_truthy(used_i) and
            (not al_truthy(xa_air_opt_l_fabs_nil_check_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt)))):
            return sym("bad")
        elif al_truthy(used_i):
            return xa_air_opt_l_fabs_sb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, fvar, sb, wl)
        elif al_truthy(xa_air_opt_l_fabs_sb_ret_blk_p(blk, fvar, sb, blocks, blkidx, pred_cnt)):
            return xa_air_opt_l_fabs_sb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, fvar, sb, wl)
        else:
            term = xa_air_blk_term(blk)
            op = ("" if (term is None) else xa_air_opt_licm_opstr(xa_air_term_op(term)))
            as_ = (None if (term is None) else xa_air_term_args(term))
            if ((term is None) or al_equal(op, "jump") or al_equal(op, "br")):
                wl1 = xa_air_opt_l_fabs_sb_brefs(as_, fvar, sb, blocks, blkidx, wl)
                if al_eq(wl1, sym("bad")):
                    return sym("bad")
                else:
                    return xa_air_opt_l_fabs_sb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, fvar, sb, wl1)
            elif al_truthy(xa_air_opt_licm_str_in_p(sb, xa_air_opt_licm_term_vars(as_, None))):
                return sym("bad")
            else:
                return xa_air_opt_l_fabs_sb_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, fvar, sb, wl)

# True when any instruction.
# local
def xa_air_opt_l_fabs_insts_has_p(insts: list[Any], i: int, n: int, vn):
    if (i >= n):
        return None
    elif al_truthy(xa_air_opt_l_fabs_ops_has_p(xa_air_inst_args(al_vec_ref(insts, i)), vn)):
        return True
    else:
        return xa_air_opt_l_fabs_insts_has_p(insts, al_wrap((i + 1)), n, vn)

# Finds an `f64` block parameter receiving `(var fvar)` on an edge, else nil.
# local
def xa_air_opt_l_fabs_find_fparam(bargs, params, fvar):
    if ((bargs is None) or (params is None)):
        return None
    elif (al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(bargs)), fvar) and
        al_equal(xa_air_v_param_type(head(params)), "f64")):
        return xa_air_v_param_name(head(params))
    else:
        return xa_air_opt_l_fabs_find_fparam(tail(bargs), tail(params), fvar)

# Collects paired `(f64 . val)` block params receiving `(fvar . sb)` across `blk-ref` operands.
# local
def xa_air_opt_l_fabs_sb_brefs(args, fvar, sb, blocks, blkidx, wl):
    if (args is None):
        return wl
    elif al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")):
        tid = blkidx.get(xa_air_v_op_arg1(head(args)))
        tblk = (None if (tid is None) else al_vec_ref(blocks, tid))
        bargs = xa_air_v_op_arg2(head(args))
        ps = (None if (tblk is None) else xa_air_blk_params(tblk))
        pf = (None if (tblk is None) else xa_air_opt_l_fabs_find_fparam(bargs, ps, fvar))
        r = (sym("bad") if (tblk is None) else xa_air_opt_l_fabs_sb_params(bargs, ps, sb, pf, wl))
        if al_eq(r, sym("bad")):
            return sym("bad")
        else:
            return xa_air_opt_l_fabs_sb_brefs(tail(args), fvar, sb, blocks, blkidx, r)
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and al_equal(xa_air_v_op_arg1(head(args)), sb)):
        return sym("bad")
    else:
        return xa_air_opt_l_fabs_sb_brefs(tail(args), fvar, sb, blocks, blkidx, wl)

# Collects paired `(pf . val-param)` entries for every `val` param receiving `sb` in one edge argument list.
# local
def xa_air_opt_l_fabs_sb_params(bargs, params, sb, pf, wl):
    if ((bargs is None) or (params is None)):
        return wl
    elif (al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(bargs)), sb)):
        if ((not (pf is None)) and al_equal(xa_air_v_param_type(head(params)), "val")):
            return xa_air_opt_l_fabs_sb_params(tail(bargs), tail(params), sb, pf, cons(cons(pf, xa_air_v_param_name(head(params))), wl))
        else:
            return sym("bad")
    else:
        return xa_air_opt_l_fabs_sb_params(tail(bargs), tail(params), sb, pf, wl)

# True when every `(fvar . sb)` pair is strictly a shadow-box phi only checked against `nil` before boxing `fvar`.
# local
def xa_air_opt_l_fabs_shadow_nil_p(wl, seen, blocks, blkidx, pred_cnt, fuel: int):
    if (wl is None):
        return True
    elif (fuel <= 0):
        return None
    else:
        it = head(wl)
        fv = head(it)
        sb = tail(it)
        sk = (fv + "|" + sb)
        if (sk in seen):
            return xa_air_opt_l_fabs_shadow_nil_p(tail(wl), seen, blocks, blkidx, pred_cnt, fuel)
        else:
            r = xa_air_opt_l_fabs_sb_scan(blocks, 0, al_len(blocks), blkidx, pred_cnt, fv, sb, tail(wl))
            if al_eq(r, sym("bad")):
                return None
            else:
                return xa_air_opt_l_fabs_shadow_nil_p(r, map_put(seen, sk, True), blocks, blkidx, pred_cnt, al_wrap((fuel - 1)))

# Matches Pattern A (2-arm `x < 0 ? 0 - x : x` with `fcmp`-only uses) or Pattern B.
# local
def xa_air_opt_l_fabs_match(blk, blocks, blkidx, valtbl, pred_cnt):
    term = xa_air_blk_term(blk)
    ta = (
        xa_air_term_args(term)
        if ((not (term is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"))
        else None
    )
    cvar = (
        xa_air_v_op_arg1(nth(0, ta))
        if (al_num_eq(xa_list_len(ta), 3) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")))
        else None
    )
    insts = xa_air_blk_insts(blk)
    ci = (None if (cvar is None) else xa_air_opt_l_fmm_def(insts, al_wrap((al_len(insts) - 1)), cvar))
    xz = xa_air_opt_l_fabs_match_cmp(ci, "olt", valtbl, blocks)
    tref = (None if (xz is None) else nth(1, ta))
    fref = (None if (xz is None) else nth(2, ta))
    tid = (
        blkidx.get(xa_air_v_op_arg1(tref))
        if ((not (tref is None)) and (xa_air_v_op_arg2(tref) is None))
        else None
    )
    tblk = (
        al_vec_ref(blocks, tid)
        if ((not (tid is None)) and
            (not al_num_eq(tid, xa_air_blk_id(blk))) and
            al_equal(pred_cnt.get(tid), 1) and
            (xa_air_blk_params(al_vec_ref(blocks, tid)) is None))
        else None
    )
    if (tblk is None):
        return None
    else:
        x = head(xz)
        z = tail(xz)
        tins = xa_air_blk_insts(tblk)
        tni = al_len(tins)
        ttm = xa_air_blk_term(tblk)
        tjump = (
            al_bool((not (ttm is None))) and
            (
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ttm)), "jump") and
                (
                    pairp(xa_air_term_args(ttm)) and
                    al_eq(xa_air_v_op_tag(head(xa_air_term_args(ttm))), sym("blk-ref"))
                )
            )
        )
        tjref = (head(xa_air_term_args(ttm)) if al_truthy(tjump) else None)
        nx = (
            xa_air_opt_l_fabs_fsub_dst(tins[0], x, z)
            if (al_truthy(tjump) and (tni >= 1) and (tni <= 2))
            else None
        )
        if (nx is None):
            return None
        elif (al_num_eq(tni, 1) and al_equal(xa_air_v_op_arg1(tjref), xa_air_v_op_arg1(fref))):
            pos = xa_air_opt_l_fabs_diff_pos(xa_air_v_op_arg2(tjref), xa_air_v_op_arg2(fref), nx, x, 0, -1)
            jid = (blkidx.get(xa_air_v_op_arg1(tjref)) if (pos >= 0) else None)
            jp = (None if (jid is None) else nth(pos, xa_air_blk_params(al_vec_ref(blocks, jid))))
            if ((not (jp is None)) and
                al_equal(xa_air_v_param_type(jp), "f64") and
                al_truthy(xa_air_opt_l_fabs_fcmp_only_p([xa_air_v_param_name(jp)], {}, blocks, blkidx, 64))):
                return [sym("a"), x, xa_air_v_op_arg1(tjref), xa_air_v_op_arg2(fref), pos]
            else:
                return None
        elif (xa_air_v_op_arg2(fref) is None):
            return xa_air_opt_l_fabs_match_b(xa_air_blk_id(blk), tid, x, z, nx, tins, tni, tjref, fref, blocks, blkidx, valtbl, pred_cnt)
        else:
            return None

# True when `zblk`'s 1-inst shadow-box value `zb` is either `(h.const nil)` or a proven `+0.0` `(h.const (data ...))`.
# local
def xa_air_opt_l_fabs_zbox_ok_p(zblk, zargs):
    if (not (pairp(zargs) and
        pairp(tail(zargs)) and
        (tail(tail(zargs)) is None) and
        al_eq(xa_air_v_op_tag(nth(1, zargs)), sym("var")))):
        return None
    else:
        zins = xa_air_blk_insts(zblk)
        zni = al_len(zins)
        zbv = xa_air_v_op_arg1(nth(1, zargs))
        if (not al_num_eq(zni, 1)):
            return None
        else:
            i0 = zins[0]
            as_ = xa_air_inst_args(i0)
            return (
                (
                    (
                        (
                            True
                            if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-nil"))
                            else (
                                xa_air_v_has_attr_p(xa_air_inst_attrs(i0), "f64-zero")
                                if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-data"))
                                else None
                            )
                        )
                        if pairp(as_)
                        else None
                    )
                    if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "h.const")
                    else None
                )
                if al_equal(xa_air_sroa_dst1(i0), zbv)
                else None
            )

# Matches Pattern B (`els_blk` testing `x == 0.0` -> `zero_blk` -> `J`) and checks NaN non-escape + shadow box.
# local
def xa_air_opt_l_fabs_match_b(bid: int, tid: int, x, z, nx, tins: list[Any], tni: int, tjref, fref, blocks, blkidx, valtbl, pred_cnt):
    fid = blkidx.get(xa_air_v_op_arg1(fref))
    fblk = (
        al_vec_ref(blocks, fid)
        if ((not (fid is None)) and
            (not al_num_eq(fid, bid)) and
            (not al_num_eq(fid, tid)) and
            al_equal(pred_cnt.get(fid), 1) and
            (xa_air_blk_params(al_vec_ref(blocks, fid)) is None))
        else None
    )
    fins = (None if (fblk is None) else xa_air_blk_insts(fblk))
    fni = (0 if (fins is None) else al_len(fins))
    ftm = (None if (fblk is None) else xa_air_blk_term(fblk))
    fta = (
        xa_air_term_args(ftm)
        if ((not (ftm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ftm)), "br"))
        else None
    )
    eq_xz = (
        xa_air_opt_l_fabs_match_cmp(fins[0], "oeq", valtbl, blocks)
        if ((fni >= 1) and
            (fni <= 2) and
            al_num_eq(xa_list_len(fta), 3) and
            al_eq(xa_air_v_op_tag(nth(0, fta)), sym("var")))
        else None
    )
    c2v = (None if (eq_xz is None) else xa_air_sroa_dst1(fins[0]))
    zref = (
        nth(1, fta)
        if ((not (c2v is None)) and
            al_equal(xa_air_v_op_arg1(nth(0, fta)), c2v) and
            al_equal(head(eq_xz), x) and
            al_equal(tail(eq_xz), z) and
            al_eq(xa_air_v_op_tag(nth(1, fta)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(1, fta)) is None) and
            al_eq(xa_air_v_op_tag(nth(2, fta)), sym("blk-ref")))
        else None
    )
    jnm = xa_air_v_op_arg1(tjref)
    zid = (
        blkidx.get(xa_air_v_op_arg1(zref))
        if ((not (zref is None)) and al_equal(xa_air_v_op_arg1(nth(2, fta)), jnm))
        else None
    )
    zblk = (
        al_vec_ref(blocks, zid)
        if ((not (zid is None)) and
            (not al_num_eq(zid, bid)) and
            (not al_num_eq(zid, tid)) and
            (not al_num_eq(zid, fid)) and
            al_equal(pred_cnt.get(zid), 1) and
            (xa_air_blk_params(al_vec_ref(blocks, zid)) is None))
        else None
    )
    ztm = (None if (zblk is None) else xa_air_blk_term(zblk))
    zjref = (
        head(xa_air_term_args(ztm))
        if ((not (ztm is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ztm)), "jump") and
            pairp(xa_air_term_args(ztm)) and
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(ztm))), sym("blk-ref")))
        else None
    )
    jid = (
        blkidx.get(jnm)
        if ((not (zjref is None)) and al_equal(xa_air_v_op_arg1(zjref), jnm))
        else None
    )
    jps = (None if (jid is None) else xa_air_blk_params(al_vec_ref(blocks, jid)))
    if (jps is None):
        return None
    elif (al_num_eq(tni, 1) and
        al_num_eq(fni, 1) and
        al_num_eq(al_len(xa_air_blk_insts(zblk)), 0) and
        al_num_eq(xa_list_len(jps), 1) and
        al_equal(xa_air_v_param_type(head(jps)), "f64") and
        al_equal(xa_air_v_op_arg2(tjref), [[sym("var"), nx]]) and
        al_equal(xa_air_v_op_arg2(nth(2, fta)), [[sym("var"), x]]) and
        al_equal(xa_air_v_op_arg2(zjref), [[sym("var"), z]]) and
        al_truthy(xa_air_opt_l_fabs_no_nan_blks_p(blocks, 0, al_len(blocks), xa_air_v_param_name(head(jps))))):
        return [sym("b1"), x, jnm, None, 0]
    elif (al_num_eq(tni, 2) and
        al_num_eq(fni, 2) and
        al_num_eq(al_len(xa_air_blk_insts(zblk)), 1) and
        al_num_eq(xa_list_len(jps), 2) and
        al_equal(xa_air_v_param_type(nth(0, jps)), "f64") and
        al_equal(xa_air_v_param_type(nth(1, jps)), "val") and
        al_truthy((
            lambda tn, fn:
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_air_opt_l_fabs_zbox_ok_p(zblk, xa_air_v_op_arg2(zjref))
                                        if al_equal(head(xa_air_v_op_arg2(zjref)), [sym("var"), z])
                                        else None
                                    )
                                    if pairp(xa_air_v_op_arg2(zjref))
                                    else None
                                )
                                if al_equal(xa_air_v_op_arg2(nth(2, fta)), [[sym("var"), x], [sym("var"), fn]])
                                else None
                            )
                            if al_equal(xa_air_v_op_arg2(tjref), [[sym("var"), nx], [sym("var"), tn]])
                            else None
                        )
                        if (not (fn is None))
                        else None
                    )
                    if (not (tn is None))
                    else None
                )
        )(xa_air_opt_l_fabs_nil_dst(tins[1]), xa_air_opt_l_fabs_nil_dst(fins[1]))) and
        al_truthy(xa_air_opt_l_fabs_no_nan_blks_p(blocks, 0, al_len(blocks), xa_air_v_param_name(nth(0, jps)))) and
        al_truthy(xa_air_opt_l_fabs_shadow_nil_p([cons(xa_air_v_param_name(nth(0, jps)), xa_air_v_param_name(nth(1, jps)))], {}, blocks, blkidx, pred_cnt, 64))):
        return [sym("b2"), x, jnm, None, 0]
    else:
        return None

# Emits branchless sign-bit clear (`l.bitcast i64`, `l.and 0x7fffffffffffffff`, `l.bitcast f64`) on block `blk`.
# local
def xa_air_opt_l_fabs_rewrite(blk, m, valtbl, taken):
    kind = nth(0, m)
    x = nth(1, m)
    jnm = nth(2, m)
    vi = xa_air_opt_licm_fresh("fa_i", "_", 0, valtbl, taken)
    t1 = map_put(taken, vi, True)
    va = xa_air_opt_licm_fresh("fa_a", "_", 0, valtbl, t1)
    t2 = map_put(t1, va, True)
    vr = xa_air_opt_licm_fresh("fa_r", "_", 0, valtbl, t2)
    t3 = map_put(t2, vr, True)
    vn = (xa_air_opt_licm_fresh("fa_n", "_", 0, valtbl, t3) if al_eq(kind, sym("b2")) else None)
    t4 = (t3 if (vn is None) else map_put(t3, vn, True))
    i1 = xa_air_mk_inst(
        [[vi, "i64"]],
        "l.bitcast",
        [[sym("imm-type"), "i64"], [sym("var"), x]],
        None,
        None,
        None
    )
    i2 = xa_air_mk_inst(
        [[va, "i64"]],
        "l.and",
        [[sym("var"), vi], [sym("imm-i"), 9223372036854775807]],
        None,
        None,
        None
    )
    i3 = xa_air_mk_inst(
        [[vr, "f64"]],
        "l.bitcast",
        [[sym("imm-type"), "f64"], [sym("var"), va]],
        None,
        None,
        None
    )
    added = (
        [i1, i2, i3]
        if (vn is None)
        else [i1, i2, i3, xa_air_mk_inst([[vn, "val"]], "h.const", [[sym("imm-nil")]], None, None, None)]
    )
    jargs = (xa_air_opt_l_fabs_set_nth(nth(3, m), nth(4, m), [sym("var"), vr], 0, None) if al_eq(kind, sym("a")) else ([[sym("var"), vr]] if al_eq(kind, sym("b1")) else [[sym("var"), vr], [sym("var"), vn]]))
    insts = xa_air_blk_insts(blk)
    nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_opt_licm_vec_append(insts, 0, al_len(insts), added, None),
        xa_air_mk_term("jump", [[sym("blk-ref"), jnm, jargs]], None, None),
        xa_air_blk_attrs(blk)
    )
    return cons(nblk, t4)

# Scans blocks `b..nb-1` rewriting every verified branchless `f64-abs` diamond.
# local
def xa_air_opt_l_fabs_scan(blocks: list[Any], b: int, nb: int, blkidx, valtbl, pred_cnt, taken, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        m = xa_air_opt_l_fabs_match(blk, blocks, blkidx, valtbl, pred_cnt)
        if (m is None):
            return xa_air_opt_l_fabs_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_cnt, taken, cons(blk, acc), chg)
        else:
            rw = xa_air_opt_l_fabs_rewrite(blk, m, valtbl, taken)
            return xa_air_opt_l_fabs_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_cnt, tail(rw), cons(head(rw), acc), True)

# Counts incoming CFG edges per block id across.
# local
# !unique: pm: !map, -> !map
def xa_air_opt_l_fabs_count_preds(blocks: list[Any], b: int, nb: int, blkidx, pm: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return pm
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_opt_l_fabs_count_preds(blocks, al_wrap((b + 1)), nb, blkidx, (pm if (tm is None) else xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm)))

# `-O2` branchless `f64-abs` lowering.
def xa_air_opt_l_fabs_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 3) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks)) or
        (not al_truthy(xa_air_opt_l_fabs_has_fcmp_p(blocks, 0, nb)))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        pc = xa_air_opt_l_fabs_count_preds(blocks, 0, nb, blkidx, {})
        r = xa_air_opt_l_fabs_scan(blocks, 0, nb, blkidx, valtbl, pc, {}, None, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn, head(r))))

# Matches a 2-instruction upper-bound check block.
# local
def xa_air_opt_l_ubnd_match_b2(blk):
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    if (not ((xa_air_blk_params(blk) is None) and
        al_num_eq(al_len(insts), 2) and
        (not (tm is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"))):
        return None
    else:
        i0 = insts[0]
        i1 = insts[1]
        ik = xa_air_sroa_dst1(i0)
        c2 = xa_air_sroa_dst1(i1)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        ta = xa_air_term_args(tm)
        if (not ((not (ik is None)) and
            (not (c2 is None)) and
            (xa_air_inst_attrs(i0) is None) and
            (xa_air_inst_attrs(i1) is None) and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.add") and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.ult") and
            al_num_eq(xa_list_len(a0), 2) and
            al_num_eq(xa_list_len(a1), 2) and
            al_num_eq(xa_list_len(ta), 3) and
            al_equal(nth(0, ta), [sym("var"), c2]) and
            al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) and
            al_equal(nth(0, a1), [sym("var"), ik]) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")))):
            return None
        else:
            p0 = nth(0, a0)
            p1 = nth(1, a0)
            ivk = (cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1)) if (al_eq(xa_air_v_op_tag(p0), sym("var")) and al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) else (cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0)) if (al_eq(xa_air_v_op_tag(p0), sym("imm-i")) and al_eq(xa_air_v_op_tag(p1), sym("var"))) else None))
            if ((not (ivk is None)) and
                numberp(tail(ivk)) and
                (not f64p(tail(ivk))) and
                al_truthy(xa_air_l_fixnum_fits(tail(ivk))) and
                (tail(ivk) >= 1) and
                (tail(ivk) <= 64)):
                return [head(ivk), tail(ivk), xa_air_v_op_arg1(nth(1, a1)), ik, c2, nth(1, ta), nth(2, ta)]
            else:
                return None

# Fast scan: true when any block.
# local
def xa_air_opt_l_ubnd_has_cand_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    elif (not (xa_air_opt_l_ubnd_match_b2(al_vec_ref(blocks, b)) is None)):
        return True
    else:
        return xa_air_opt_l_ubnd_has_cand_p(blocks, al_wrap((b + 1)), nb)

# Runs the KB abstract walk on `fn` and returns its `av-m` map (`var -> (src s m lo hi)`).
# local
def xa_air_opt_l_run_kb_av(blocks, blkidx, valtbl):
    rr = xa_air_opt_blks_rpo_opt(blocks, blkidx, None)
    rpo = head(rr)
    rn = tail(rr)
    back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, {})
    wr = xa_air_opt_kb_walk(rpo, blocks, blkidx, rn, valtbl, {}, {}, {}, {}, {}, back_m, {}, None)
    return head(wr)

# Returns a proven non-negative upper bound `<= max-hi` from KB abstract value `(src s m lo hi)`, using.
# local
def xa_air_opt_l_kb_nonneg_hi(av, max_hi):
    if (av is None):
        return None
    else:
        m = nth(2, av)
        lo0 = nth(3, av)
        hi0 = nth(4, av)
        m_ok = (numberp(m) and (al_bool((not f64p(m))) and al_bool((m >= 0))))
        lo_ok = (numberp(lo0) and al_bool((not f64p(lo0))))
        hi_ok = (numberp(hi0) and al_bool((not f64p(hi0))))
        lo = (lo0 if (al_truthy(lo_ok) and (lo0 >= 0)) else (0 if al_truthy(m_ok) else None))
        hi = ((hi0 if (hi0 < m) else m) if (al_truthy(hi_ok) and al_truthy(m_ok)) else (hi0 if al_truthy(hi_ok) else (m if al_truthy(m_ok) else None)))
        if ((not (lo is None)) and (not (hi is None)) and (lo >= 0) and (hi >= lo) and (hi <= max_hi)):
            return hi
        else:
            return None

# Scans blocks `b..nb-1` fusing redundant `br (l.ult idx slen) B2 Trap` + `B2: br (l.ult (idx+K) slen) B_load Trap`.
# local
def xa_air_opt_l_ubnd_scan(blocks: list[Any], b: int, nb: int, blkidx, valtbl, pred_cnt, av_m, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"))
            else None
        )
        b2id = (
            blkidx.get(xa_air_v_op_arg1(nth(1, ta)))
            if (al_num_eq(xa_list_len(ta), 3) and
                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
                (xa_air_v_op_arg2(nth(1, ta)) is None) and
                al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")))
            else None
        )
        b2 = (
            al_vec_ref(blocks, b2id)
            if ((not (b2id is None)) and (not al_num_eq(b2id, b)) and al_equal(pred_cnt.get(b2id), 1))
            else None
        )
        m2 = (None if (b2 is None) else xa_air_opt_l_ubnd_match_b2(b2))
        insts = xa_air_blk_insts(blk)
        c1i = (
            None
            if (m2 is None)
            else xa_air_opt_l_fmm_def_inst(xa_air_v_op_arg1(nth(0, ta)), blocks, valtbl)
        )
        ok = (
            al_bool((not (m2 is None))) and
            (
                al_bool((not (c1i is None))) and
                (
                    al_bool((xa_air_inst_attrs(c1i) is None)) and
                    (
                        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(c1i)), "l.ult") and
                        (
                            al_equal(xa_air_inst_args(c1i), [[sym("var"), nth(0, m2)], [sym("var"), nth(2, m2)]]) and
                            (
                                al_equal(nth(6, m2), nth(2, ta)) and
                                (
                                    al_bool((not (xa_air_opt_l_kb_nonneg_hi(av_m.get(nth(0, m2)), 4611686018427387903) is None))) and
                                    al_bool((not al_truthy(xa_air_opt_l_ubnd_used_outside_p(blocks, 0, nb, b2id, nth(3, m2), nth(4, m2)))))
                                )
                            )
                        )
                    )
                )
            )
        )
        if (not al_truthy(ok)):
            return xa_air_opt_l_ubnd_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_cnt, av_m, cons(blk, acc), chg)
        else:
            b2i = xa_air_blk_insts(b2)
            nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_opt_licm_vec_append(insts, 0, al_len(insts), [b2i[0], b2i[1]], None),
                xa_air_blk_term(b2),
                xa_air_blk_attrs(blk)
            )
            return xa_air_opt_l_ubnd_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_cnt, av_m, cons(nblk, acc), True)

# True when either `v1` or `v2` (defined in block `skip-b`) is referenced in any other block.
# local
def xa_air_opt_l_ubnd_used_outside_p(blocks: list[Any], b: int, nb: int, skip_b: int, v1, v2):
    if (b >= nb):
        return None
    elif al_num_eq(b, skip_b):
        return xa_air_opt_l_ubnd_used_outside_p(blocks, al_wrap((b + 1)), nb, skip_b, v1, v2)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        tm = xa_air_blk_term(blk)
        tvs = (None if (tm is None) else xa_air_opt_licm_term_vars(xa_air_term_args(tm), None))
        if (al_truthy(xa_air_opt_l_fabs_insts_has_p(insts, 0, ni, v1)) or
            al_truthy(xa_air_opt_l_fabs_insts_has_p(insts, 0, ni, v2)) or
            al_truthy(xa_air_opt_licm_str_in_p(v1, tvs)) or
            al_truthy(xa_air_opt_licm_str_in_p(v2, tvs))):
            return True
        else:
            return xa_air_opt_l_ubnd_used_outside_p(blocks, al_wrap((b + 1)), nb, skip_b, v1, v2)

# `-O2` KnownBits double-bounds-check fusion.
def xa_air_opt_l_ubnd_fuse_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 3) or
        (nb > 1500) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks)) or
        (not al_truthy(xa_air_opt_l_ubnd_has_cand_p(blocks, 0, nb)))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        av_m = xa_air_opt_l_run_kb_av(blocks, blkidx, valtbl)
        pc = xa_air_opt_l_fabs_count_preds(blocks, 0, nb, blkidx, {})
        r = xa_air_opt_l_ubnd_scan(blocks, 0, nb, blkidx, valtbl, pc, av_m, None, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn, head(r))))

# True when variable `v` is loop-invariant for header `h`.
# local
def xa_air_opt_l_lut_inv_var_p(v, h: int, body, largs, fx):
    db = xa_air_opt_loop_dblk(v, fx)
    if (db is None):
        return None
    elif (not (db in body)):
        return True
    elif al_num_eq(db, h):
        pi = xa_air_opt_bw_pidx(xa_air_blk_params(al_vec_ref(fx[0], h)), v, 0)
        return (
            (xa_air_opt_licm_all_pass_p(largs, pi, v) if pairp(largs) else None)
            if (not (pi is None))
            else None
        )
    else:
        return None

# Matches `len-op` as a direct `l.load` of an immutable string (`'str6`) or packed-vector (`'pvec3`) length word.
# local
def xa_air_opt_l_lut_load_spec(len_op, h: int, body, largs, fx):
    if (not al_eq(xa_air_v_op_tag(len_op), sym("var"))):
        return None
    else:
        valtbl = fx[2]
        ins = xa_air_opt_loop_def(xa_air_v_op_arg1(len_op), fx)
        op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        if (al_equal(op, "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"))):
            v = xa_air_v_op_arg1(nth(1, as_))
            off = xa_air_v_op_arg1(nth(2, as_))
            fs = xa_air_v_val_facts(v, valtbl)
            if (not al_truthy(xa_air_opt_l_lut_inv_var_p(v, h, body, largs, fx))):
                return None
            elif (al_equal(off, 6) and al_truthy(xa_air_opt_licm_str_kind_p(fs))):
                return cons(v, sym("str6"))
            elif (al_equal(off, 3) and al_truthy(xa_air_opt_licm_pvec_kind_p(fs))):
                return cons(v, sym("pvec3"))
            else:
                return None
        else:
            return None

# Matches `len-op` as an immutable length word of a loop-invariant string (`'str6`), packed vec (`'pvec3`).
# local
def xa_air_opt_l_lut_len_spec(len_op, h: int, body, largs, fx):
    direct = xa_air_opt_l_lut_load_spec(len_op, h, body, largs, fx)
    if (not (direct is None)):
        return direct
    elif (not al_eq(xa_air_v_op_tag(len_op), sym("var"))):
        return None
    else:
        ins = xa_air_opt_loop_def(xa_air_v_op_arg1(len_op), fx)
        op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        if (al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(1, as_), [sym("imm-i"), 3])):
            sub = xa_air_opt_l_lut_load_spec(nth(0, as_), h, body, largs, fx)
            if ((not (sub is None)) and al_eq(tail(sub), sym("pvec3"))):
                return cons(head(sub), sym("pvec3s"))
            else:
                return None
        else:
            return None

# Computes KnownBits upper bound `hi >= 0` for index operand `idx-op` (including `(l.add X K)` over KB-bounded `X`).
# local
def xa_air_opt_l_lut_idx_hi(idx_op, av_m, fx, max_hi: int):
    if (not al_eq(xa_air_v_op_tag(idx_op), sym("var"))):
        return None
    else:
        vn = xa_air_v_op_arg1(idx_op)
        h0 = xa_air_opt_l_kb_nonneg_hi(av_m.get(vn), max_hi)
        if (not (h0 is None)):
            return h0
        else:
            ins = xa_air_opt_loop_def(vn, fx)
            op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
            as_ = (None if (ins is None) else xa_air_inst_args(ins))
            if (al_equal(op, "l.add") and al_num_eq(xa_list_len(as_), 2)):
                p0 = nth(0, as_)
                p1 = nth(1, as_)
                vk = (cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1)) if (al_eq(xa_air_v_op_tag(p0), sym("var")) and al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) else (cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0)) if (al_eq(xa_air_v_op_tag(p0), sym("imm-i")) and al_eq(xa_air_v_op_tag(p1), sym("var"))) else None))
                hx = (
                    xa_air_opt_l_kb_nonneg_hi(av_m.get(head(vk)), max_hi)
                    if ((not (vk is None)) and
                        numberp(tail(vk)) and
                        (not f64p(tail(vk))) and
                        al_truthy(xa_air_l_fixnum_fits(tail(vk))) and
                        (tail(vk) >= 0) and
                        (tail(vk) <= 65536))
                    else None
                )
                if ((not (hx is None)) and ((hx + tail(vk)) <= max_hi)):
                    return (hx + tail(vk))
                else:
                    return None
            else:
                return None

# Collects KnownBits-bounded LUT bounds-check blocks in `bids` grouped by `container|form -> (v form umax bids)`.
# local
def xa_air_opt_l_lut_collect(bids, h: int, body, largs, fx, av_m, grp):
    if (bids is None):
        return grp
    else:
        b = head(bids)
        blk = al_vec_ref(fx[0], b)
        tm = xa_air_blk_term(blk)
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"))
            else None
        )
        ci = (
            xa_air_opt_loop_def(xa_air_v_op_arg1(nth(0, ta)), fx)
            if (al_num_eq(xa_list_len(ta), 3) and
                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) and
                (not al_equal(xa_air_v_op_arg1(nth(1, ta)), xa_air_v_op_arg1(nth(2, ta)))))
            else None
        )
        cas = (
            xa_air_inst_args(ci)
            if ((not (ci is None)) and
                (xa_air_inst_attrs(ci) is None) and
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ci)), "l.ult"))
            else None
        )
        ls = (
            xa_air_opt_l_lut_len_spec(nth(1, cas), h, body, largs, fx)
            if al_num_eq(xa_list_len(cas), 2)
            else None
        )
        hi = (
            None
            if (ls is None)
            else xa_air_opt_l_lut_idx_hi(nth(0, cas), av_m, fx, (8388608 if al_eq(tail(ls), sym("pvec3s")) else 1048576))
        )
        if (hi is None):
            return xa_air_opt_l_lut_collect(tail(bids), h, body, largs, fx, av_m, grp)
        else:
            gk = (head(ls) + "|" + str(tail(ls)))
            old = grp.get(gk)
            ne = (
                [head(ls), tail(ls), hi, [b]]
                if (old is None)
                else [head(ls), tail(ls), (hi if (hi > nth(2, old)) else nth(2, old)), cons(b, nth(3, old))]
            )
            return xa_air_opt_l_lut_collect(tail(bids), h, body, largs, fx, av_m, map_put(grp, gk, ne))

# Versions one natural loop header `h` for KnownBits-bounded LUT bounds checks, returning `new-fn` or nil.
# local
def xa_air_opt_l_lut_try_hdr(h, fn, fx, av_m):
    blocks = fx[0]
    preds_m = fx[3]
    latches = fx[6].get(h)
    body = xa_air_opt_licm_body_wl(latches, map_put({}, h, True), preds_m, fx[7])
    bids = xa_air_opt_licm_body_order(fx[4], body, None)
    outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None)
    hname = xa_air_blk_name(al_vec_ref(blocks, h))
    pre = (head(outs) if (pairp(outs) and (tail(outs) is None)) else None)
    if ((pre is None) or (xa_list_len(bids) > 160) or (string_find(hname, "_lut", 0) >= 0)):
        return None
    else:
        lp = [h, body, bids, head(latches), pre, hname, None, None]
        rg = xa_air_opt_loop_region(lp, fx)
        defs = xa_air_opt_loop_defs(tail(rg), blocks, {})
        out_us = map_keys(xa_air_opt_loop_out_uses(blocks, 0, al_len(blocks), head(rg), defs, {}))
        if (not (out_us is None)):
            return None
        else:
            largs = xa_air_opt_licm_edge_args(latches, blocks, hname, None)
            grp = xa_air_opt_l_lut_collect(bids, h, body, largs, fx, av_m, {})
            gs = xa_air_opt_l_lut_pick_groups(map_keys(grp), grp, None, 0, 0)
            if (gs is None):
                return None
            else:
                ck_bids = xa_air_opt_l_lut_all_bids(gs, None)
                dk = xa_air_opt_loop_disp(lp, fx, {})
                am = dk[2]
                ms0 = xa_air_opt_loop_ms(dk[3])
                ok = xa_air_opt_l_lut_emit_conds(gs, am, ms0, None, fx)
                cl = xa_air_opt_loop_clone(xa_air_opt_loop_cur_blks(tail(rg), {}, blocks, None), fx, "_lut", tail(ok)[1])
                bmap = cl[1]
                cblks = xa_air_opt_loop_force(cl[0], ck_bids, blocks, bmap, 1)
                fh = bmap.get(hname)
                dps = xa_air_opt_loop_param_vars(dk[1], None)
                dterm = xa_air_mk_term(
                    "br",
                    [head(ok), [sym("blk-ref"), fh, dps], [sym("blk-ref"), hname, dps]],
                    None,
                    None
                )
                dblk = xa_air_opt_loop_disp_blk(dk, tail(ok), dterm)
                nfn = xa_air_opt_loop_assemble(fn, fx, lp, {}, cons(dblk, cblks), dk[0])
                if al_truthy(xa_air_opt_loop_fn_ok_p(nfn)):
                    return nfn
                else:
                    return None

# Walks loop headers trying LUT versioning; canonicalizes an entry header (block 0) on demand.
# local
def xa_air_opt_l_lut_loop_hdrs(hdrs, fn, fx, av_m):
    if (hdrs is None):
        return None
    else:
        h = head(hdrs)
        if al_num_eq(h, 0):
            fn1 = xa_air_opt_loop_canon_entry(fn, fx)
            fx1 = xa_air_opt_loop_fcx(fn1)
            if (fx1 is None):
                return None
            else:
                av1 = xa_air_opt_l_run_kb_av(fx1[0], fx1[1], fx1[2])
                r = xa_air_opt_l_lut_try_hdr(1, fn1, fx1, av1)
                if (not (r is None)):
                    return r
                else:
                    return xa_air_opt_l_lut_loop_hdrs(tail(hdrs), fn, fx, av_m)
        else:
            r = xa_air_opt_l_lut_try_hdr(h, fn, fx, av_m)
            if (not (r is None)):
                return r
            else:
                return xa_air_opt_l_lut_loop_hdrs(tail(hdrs), fn, fx, av_m)

# `-O2` KnownBits-bounded LUT loop versioning.
def xa_air_opt_l_lut_bce_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    if ((nb < 3) or
        (nb > 250) or
        (blkidx is None) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks)) or
        (not al_truthy(xa_air_opt_bw_has_checks_p(blocks, 0, 3)))):
        return fn
    else:
        fx = xa_air_opt_loop_fcx(fn)
        if (fx is None):
            return fn
        else:
            av_m = xa_air_opt_l_run_kb_av(fx[0], fx[1], fx[2])
            hdrs = xa_air_opt_licm_headers(fx[4], fx[6], None)
            r = xa_air_opt_l_lut_loop_hdrs(hdrs, fn, fx, av_m)
            if (r is None):
                return fn
            else:
                return xa_air_opt_l_fn_core(r)

# Pre-loop `-O2` AIR-L passes (branchless `f64-abs`, KB double-bounds-check fusion, KB LUT loop versioning).
def xa_air_opt_l_o2_pre(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_opt_l_lut_bce_fn(xa_air_opt_l_ubnd_fuse_fn(xa_air_opt_l_fabs_fn(fn)))

# Post-loop `-O2` AIR-L passes (shift-through-bitwise factoring, 2-result `*.ovf` CSE, `l.loadx`/`l.storex` disp fold).
def xa_air_opt_l_o2_post(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(xa_air_opt_l_shl_factor_fn(xa_air_opt_l_norm_idx_fn(fn)))))

# Extracts a single verified scalar/container fact ("fix" or (kind K)) from a `ret` operand, else nil.
# local
def xa_air_opt_h_mv_op_fact(opnd, valtbl):
    tag = xa_air_v_op_tag(opnd)
    if al_eq(tag, sym("imm-i")):
        v = xa_air_v_op_arg1(opnd)
        if (numberp(v) and (not f64p(v)) and al_truthy(xa_air_l_fixnum_fits(v))):
            return "fix"
        else:
            return None
    elif (al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-t"))):
        return ["kind", "symbol"]
    elif al_eq(tag, sym("var")):
        return xa_air_opt_h_mv_pick_fact(xa_air_v_val_facts(xa_air_v_op_arg1(opnd), valtbl))
    else:
        return None

# Picks "fix" or a concrete container `(kind K)` from a verified AIR fact list, else nil.
# local
def xa_air_opt_h_mv_pick_fact(fl):
    if (fl is None):
        return None
    elif al_equal(head(fl), "fix"):
        return "fix"
    elif (pairp(head(fl)) and
        al_equal(head(head(fl)), "kind") and
        pairp(tail(head(fl))) and
        al_truthy(xa_air_opt_licm_str_in_p(
            nth(1, head(fl)),
            [
                "string",
                "map",
                "vec",
                "f64-vec",
                "i64-vec",
                "i32-vec",
                "f32-vec",
                "u8-vec",
                "strbuf",
                "pair",
                "symbol"
            ]
        ))):
        return head(fl)
    else:
        return xa_air_opt_h_mv_pick_fact(tail(fl))

# Lattice meet of two slot facts ('top = seed, nil = unknown, else exact fact match).
# local
def xa_air_opt_h_mv_meet1(a, b):
    if al_eq(a, sym("top")):
        return b
    elif al_eq(b, sym("top")):
        return a
    elif ((a is None) or (b is None)):
        return None
    elif al_equal(a, b):
        return a
    else:
        return None

# Elementwise meet of two equal-length slot fact lists.
# local
def xa_air_opt_h_mv_meet(xs, ys, acc):
    if ((xs is None) or (ys is None)):
        return reverse(acc)
    else:
        return xa_air_opt_h_mv_meet(tail(xs), tail(ys), cons(xa_air_opt_h_mv_meet1(head(xs), head(ys)), acc))

# Extracts per-slot facts for a `ret` operand list of length `nrets`.
# local
def xa_air_opt_h_mv_ret_args(args, valtbl, i: int, nrets: int, acc):
    if (i >= nrets):
        return reverse(acc)
    else:
        a = (nth(i, args) if (i < xa_list_len(args)) else None)
        return xa_air_opt_h_mv_ret_args(args, valtbl, al_wrap((i + 1)), nrets, cons((None if (a is None) else xa_air_opt_h_mv_op_fact(a, valtbl)), acc))

# Per-slot facts for one returning terminator (`ret` or direct `tailcall`/`tailcall.u`), else nil.
# local
def xa_air_opt_h_mv_term_facts(term, valtbl, fm, nrets: int):
    op = str(xa_air_term_op(term))
    args = xa_air_term_args(term)
    if al_equal(op, "ret"):
        return xa_air_opt_h_mv_ret_args(args, valtbl, 0, nrets, None)
    elif (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")):
        cn = (
            str(xa_air_v_op_arg1(head(args)))
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else None
        )
        entry = (None if (cn is None) else fm.get(cn))
        if ((not (entry is None)) and al_num_eq(xa_list_len(entry), nrets)):
            return entry
        else:
            return None
    else:
        return None

# Visits blocks `b..nb-1` of one function meeting per-slot facts across returning exits (`trap` never returns).
# local
def xa_air_opt_h_mv_visit_blks(blocks: list[Any], b: int, nb: int, valtbl, fm, nrets: int, acc):
    if (b >= nb):
        if (acc is None):
            return xa_air_opt_h_mkbs(nrets, None, None)
        else:
            return acc
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        op = (None if (term is None) else str(xa_air_term_op(term)))
        if ((op is None) or
            al_equal(op, "jump") or
            al_equal(op, "br") or
            al_equal(op, "switch") or
            al_equal(op, "trap")):
            return xa_air_opt_h_mv_visit_blks(blocks, al_wrap((b + 1)), nb, valtbl, fm, nrets, acc)
        elif (al_equal(op, "ret") or al_equal(op, "tailcall") or al_equal(op, "tailcall.u")):
            this = xa_air_opt_h_mv_term_facts(term, valtbl, fm, nrets)
            this2 = (xa_air_opt_h_mkbs(nrets, None, None) if (this is None) else this)
            nacc = (this2 if (acc is None) else xa_air_opt_h_mv_meet(acc, this2, None))
            return xa_air_opt_h_mv_visit_blks(blocks, al_wrap((b + 1)), nb, valtbl, fm, nrets, nacc)
        else:
            return xa_air_opt_h_mkbs(nrets, None, None)

# Seeds GFP map with `'top` per slot for every local multi-value function lacking `dynamic-ret`.
# local
# !unique: acc: !map, -> !map
def xa_air_opt_h_mv_init(funcs, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (funcs is None):
        return acc
    else:
        fn = head(funcs)
        nrets = xa_list_len(xa_air_fn_rets(fn))
        return xa_air_opt_h_mv_init(tail(funcs), (
            map_put(acc, xa_air_fn_name(fn), xa_air_opt_h_mkbs(nrets, sym("top"), None))
            if ((nrets >= 2) and (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "dynamic-ret"))))
            else acc
        ))

# One GFP iteration over multi-value functions `funcs`.
# local
# !unique: acc: !map
def xa_air_opt_h_mv_iter(funcs, acc: dict[Any, Any], chg, prev):
    if (funcs is None):
        return cons(acc, chg)
    else:
        fn = head(funcs)
        name = xa_air_fn_name(fn)
        nrets = xa_list_len(xa_air_fn_rets(fn))
        if (not (name in prev)):
            return xa_air_opt_h_mv_iter(tail(funcs), acc, chg, prev)
        else:
            blks = xa_air_fn_blocks(fn)
            bs = xa_air_opt_h_mv_visit_blks(blks, 0, al_len(blks), xa_air_fn_valtbl(fn), prev, nrets, None)
            return xa_air_opt_h_mv_iter(tail(funcs), map_put(acc, name, bs), (chg if al_truthy(chg) else al_bool((not al_equal(prev.get(name), bs)))), prev)

# Replaces any unconverged `'top` slot with nil and reports whether any slot holds a concrete fact.
# local
def xa_air_opt_h_mv_clean_slots(xs, acc, any):
    if (xs is None):
        if al_truthy(any):
            return reverse(acc)
        else:
            return None
    else:
        v = (None if al_eq(head(xs), sym("top")) else head(xs))
        return xa_air_opt_h_mv_clean_slots(tail(xs), cons(v, acc), (any if al_truthy(any) else al_bool((not (v is None)))))

# Filters converged GFP map `m` to entries with at least one proven slot fact.
# local
# !unique: acc: !map, -> !map
def xa_air_opt_h_mv_prune(ks, m, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return acc
    else:
        cs = xa_air_opt_h_mv_clean_slots(m.get(head(ks)), None, None)
        return xa_air_opt_h_mv_prune(tail(ks), m, (acc if (cs is None) else map_put(acc, head(ks), cs)))

# Bounded GFP (<=8 sweeps) computing verified per-slot return facts for local multi-value functions.
# local
def xa_air_opt_h_mv_fp(funcs, prev, iter: int):
    if (iter >= 8):
        return None
    else:
        r = xa_air_opt_h_mv_iter(funcs, {}, None, prev)
        if (not al_truthy(tail(r))):
            p = xa_air_opt_h_mv_prune(map_keys(head(r)), head(r), {})
            if (al_len(p) > 0):
                return p
            else:
                return None
        else:
            return xa_air_opt_h_mv_fp(funcs, head(r), al_wrap((iter + 1)))

# Attaches `-O2` multi-value return-slot facts onto `literals` under key `'mv-fix-m` when `loop-opt` fns exist.
def xa_air_opt_h_mv_attach_literals(literals, funcs):
    if (not al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))):
        return literals
    else:
        init = xa_air_opt_h_mv_init(funcs, {})
        if al_num_eq(al_len(init), 0):
            return literals
        else:
            mv_m = xa_air_opt_h_mv_fp(funcs, init, 0)
            if (mv_m is None):
                return literals
            else:
                return map_put(({} if (literals is None) else literals), sym("mv-fix-m"), mv_m)

# True when `insts[i..n)` contains a direct multi-value `call` targeting a callee in `mv-m`.
# local
def xa_air_opt_h_mv_insts_has_call_p(insts: list[Any], i: int, n: int, mv_m):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        if (al_equal(opstr, "call") and
            pairp(dsts) and
            pairp(tail(dsts)) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "ret-guard"))) and
            (str(xa_air_v_op_arg1(head(args))) in mv_m)):
            return True
        else:
            return xa_air_opt_h_mv_insts_has_call_p(insts, al_wrap((i + 1)), n, mv_m)

# True when any block in `blocks[b..nb)` calls a multi-value callee in `mv-m`.
# local
def xa_air_opt_h_mv_blks_has_call_p(blocks: list[Any], b: int, nb: int, mv_m):
    if (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_opt_h_mv_insts_has_call_p(insts, 0, al_len(insts), mv_m)):
            return True
        else:
            return xa_air_opt_h_mv_blks_has_call_p(blocks, al_wrap((b + 1)), nb, mv_m)

# Applies multi-value return-slot fact narrowing to every `loop-opt` caller in `funcs` with a call into `mv-m`.
# local
def xa_air_opt_h_mv_stamp_loop(funcs, orig, mv_m, acc, chg):
    if (funcs is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return orig
    else:
        fn = head(funcs)
        blks = xa_air_fn_blocks(fn)
        hit = (
            (
                xa_air_opt_h_mv_blks_has_call_p(blks, 0, al_len(blks), mv_m)
                if (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final")))
                else None
            )
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))
            else None
        )
        if (not al_truthy(hit)):
            return xa_air_opt_h_mv_stamp_loop(tail(funcs), orig, mv_m, cons(fn, acc), chg)
        else:
            pt = xa_air_opt_h_passthru_core(blks)
            fr = xa_air_opt_h_facts_with_rpo_mv(head(pt), xa_air_fn_blkidx(fn), mv_m)
            fchg = al_or(tail(pt), lambda: nth(1, fr))
            nfn = (xa_air_opt_rebuild_fn(fn, nth(0, fr)) if al_truthy(fchg) else fn)
            return xa_air_opt_h_mv_stamp_loop(tail(funcs), orig, mv_m, cons(nfn, acc), (chg if al_truthy(chg) else fchg))

# Runs intra-function AIR-H fact narrowing on multi-value candidate callees in `init` so `h.fx.*` results.
# local
def xa_air_opt_h_mv_prefact_loop(funcs, orig, init, acc, chg):
    if (funcs is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return orig
    else:
        fn = head(funcs)
        hit = (
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final"))))
                if al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))
                else None
            )
            if (xa_air_fn_name(fn) in init)
            else None
        )
        if (not al_truthy(hit)):
            return xa_air_opt_h_mv_prefact_loop(tail(funcs), orig, init, cons(fn, acc), chg)
        else:
            pt = xa_air_opt_h_passthru_core(xa_air_fn_blocks(fn))
            fr = xa_air_opt_h_facts_with_rpo_mv(head(pt), xa_air_fn_blkidx(fn), None)
            fchg = al_or(tail(pt), lambda: nth(1, fr))
            nfn = (xa_air_opt_rebuild_fn(fn, nth(0, fr)) if al_truthy(fchg) else fn)
            return xa_air_opt_h_mv_prefact_loop(tail(funcs), orig, init, cons(nfn, acc), (chg if al_truthy(chg) else fchg))

# Module-level `-O2` multi-value return-slot fact propagation for native pipelines.
def xa_air_opt_h_mv_stamp_fns(funcs):
    if (not al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))):
        return funcs
    else:
        init = xa_air_opt_h_mv_init(funcs, {})
        if al_num_eq(al_len(init), 0):
            return funcs
        else:
            funcs1 = xa_air_opt_h_mv_prefact_loop(funcs, funcs, init, None, None)
            mv_m = xa_air_opt_h_mv_fp(funcs1, init, 0)
            if (mv_m is None):
                return funcs1
            else:
                return xa_air_opt_h_mv_stamp_loop(funcs1, funcs1, mv_m, None, None)

# Extracts the module multi-value return-slot fact map for `fn` when `fn` carries `loop-opt`, else nil.
def xa_air_opt_h_mv_map_of(fn, literals):
    if ((not (literals is None)) and al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))):
        return literals.get(sym("mv-fix-m"))
    else:
        return None

# Seeds `fm` with verified per-slot facts for `val` destinations of a direct multi-value `call`.
def xa_air_opt_h_mv_seed_loop(dsts, fs, fm):
    if ((dsts is None) or (fs is None)):
        return fm
    else:
        d = head(dsts)
        f = head(fs)
        nfm = (
            xa_air_opt_fmap_add(fm, xa_air_v_dst_name(d), f)
            if ((not (f is None)) and al_equal(xa_air_v_dst_type(d), "val"))
            else fm
        )
        return xa_air_opt_h_mv_seed_loop(tail(dsts), tail(fs), nfm)

# Enriches `fm` with verified return-slot facts when `opstr` is a direct multi-value `call` in `mv-m`.
def xa_air_opt_h_mv_seed_fm(opstr, dsts, args, attrs, mv_m, fm):
    if ((not (mv_m is None)) and
        al_equal(opstr, "call") and
        pairp(dsts) and
        pairp(tail(dsts)) and
        pairp(args) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
        (not al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard")))):
        fs = mv_m.get(str(xa_air_v_op_arg1(head(args))))
        if (pairp(fs) and al_num_eq(xa_list_len(fs), xa_list_len(dsts))):
            return xa_air_opt_h_mv_seed_loop(dsts, fs, fm)
        else:
            return fm
    else:
        return fm

# Rewrite `(l.sar (l.add x (i 8*k)) (i 3))` -> `(l.add idx0 (i k))` inside one block when `x` is proven.
# local
def xa_word_l_fold_sar_insts(insts: list[Any], i: int, n: int, xnm, max_c: int, idx0, add_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), idx0, add_m, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        dn = (
            xa_air_v_dst_name(head(dsts))
            if (pairp(dsts) and (tail(dsts) is None) and al_equal(str(xa_air_v_dst_type(head(dsts))), "i64"))
            else None
        )
        if ((not (dn is None)) and
            al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(args), 2) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_equal(nth(1, args), [sym("imm-i"), 3])):
            sn = xa_air_v_op_arg1(nth(0, args))
            if al_equal(sn, xnm):
                return xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, (dn if (idx0 is None) else idx0), add_m, cons(ins, acc), chg)
            elif ((not (idx0 is None)) and (sn in add_m)):
                nins = xa_air_mk_inst(
                    dsts,
                    "l.add",
                    [[sym("var"), idx0], [sym("imm-i"), al_div(add_m.get(sn), 8)]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, add_m, cons(nins, acc), True)
            else:
                return xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, add_m, cons(ins, acc), chg)
        elif ((not (dn is None)) and
            al_equal(op, "l.add") and
            al_num_eq(xa_list_len(args), 2) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, args)), xnm) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
            c = xa_air_v_op_arg1(nth(1, args))
            if (numberp(c) and (not f64p(c)) and (c > 0) and (c <= max_c) and al_num_eq((c % 8), 0)):
                return xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, map_put(add_m, dn, c), cons(ins, acc), chg)
            else:
                return xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, add_m, cons(ins, acc), chg)
        else:
            return xa_word_l_fold_sar_insts(insts, al_wrap((i + 1)), n, xnm, max_c, idx0, add_m, cons(ins, acc), chg)

# Unroll factor of a canonical call/store/trap-free loop.
def xa_word_loop_unroll_factor(bids, blocks, n: int, sum_2, lp, fx):
    nb = xa_list_len(bids)
    if ((nb > 4) or al_truthy(nth(0, sum_2)) or al_truthy(nth(1, sum_2)) or al_truthy(nth(2, sum_2))):
        return 0
    elif (not al_truthy(xa_air_opt_loop_no_cold_p(bids, blocks))):
        return 0
    elif (not al_truthy(xa_air_opt_loop_closed_p(bids, lp[0], lp[1], blocks, fx[1]))):
        return 0
    elif ((n <= 10) or ((nb <= 2) and (n <= 12))):
        return 4
    elif ((n <= 16) or ((nb <= 2) and (n <= 36))):
        return 2
    else:
        return 0

# Walk single-predecessor unrolled chain starting at `b`, folding `(l.sar (l.add x 8*m) 3)` for `0 < 8*m <= max-c`.
# local
def xa_word_l_unroll_sar_chain(b, blocks, blkidx, in_cnt, xnm, max_c: int, idx0, add_m, bm, chg):
    blk = al_vec_ref(blocks, b)
    insts = xa_air_blk_insts(blk)
    r = xa_word_l_fold_sar_insts(insts, 0, al_len(insts), xnm, max_c, idx0, add_m, None, None)
    nbm = (
        map_put(bm, b, xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            nth(0, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        ))
        if al_truthy(nth(3, r))
        else bm
    )
    term = xa_air_blk_term(blk)
    nxt = (
        blkidx.get(xa_air_v_op_arg1(head(xa_air_term_args(term))))
        if ((not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "jump") and
            pairp(xa_air_term_args(term)) and
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(term))), sym("blk-ref")))
        else None
    )
    if (numberp(nxt) and
        (not al_num_eq(nxt, b)) and
        al_equal(in_cnt.get(nxt), 1) and
        (not (nxt in nbm))):
        return xa_word_l_unroll_sar_chain(nxt, blocks, blkidx, in_cnt, xnm, max_c, nth(1, r), nth(2, r), nbm, (chg if al_truthy(chg) else nth(3, r)))
    else:
        return cons(nbm, (chg if al_truthy(chg) else nth(3, r)))

# Scan `blocks` for unroll-guard `lv_lm = l.sub lim k` definitions (`var -> (lim k)`) and block in-degrees.
# local
def xa_word_l_unroll_scan_lm(blocks: list[Any], b: int, nb: int, blkidx, lm_m, in_cnt):
    if (b >= nb):
        return cons(lm_m, in_cnt)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        lm1 = xa_word_l_unroll_scan_lm_insts(insts, 0, al_len(insts), lm_m)
        term = xa_air_blk_term(blk)
        ic1 = (
            in_cnt
            if (term is None)
            else xa_word_l_unroll_inc_refs(xa_air_term_args(term), blkidx, in_cnt)
        )
        return xa_word_l_unroll_scan_lm(blocks, al_wrap((b + 1)), nb, blkidx, lm1, ic1)

# Collect `lv_lm = l.sub lim k` instructions (positive 8-aligned `k`) inside one block.
# local
def xa_word_l_unroll_scan_lm_insts(insts: list[Any], i: int, n: int, lm_m):
    if (i >= n):
        return lm_m
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        if (al_equal(op, "l.sub") and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_num_eq(xa_list_len(args), 2) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
            al_truthy((
                lambda c:
                    (
                        numberp(c) and
                        (al_bool((not f64p(c))) and (al_bool((c > 0)) and al_bool(al_num_eq((c % 8), 0))))
                    )
            )(xa_air_v_op_arg1(nth(1, args))))):
            return xa_word_l_unroll_scan_lm_insts(insts, al_wrap((i + 1)), n, map_put(lm_m, xa_air_v_dst_name(head(dsts)), [nth(0, args), xa_air_v_op_arg1(nth(1, args))]))
        else:
            return xa_word_l_unroll_scan_lm_insts(insts, al_wrap((i + 1)), n, lm_m)

# Increment target block in-degree counts across a terminator's operand list (including `sw-arm` nested `blk-ref`s).
# local
def xa_word_l_unroll_inc_refs(ops, blkidx, in_cnt):
    if (ops is None):
        return in_cnt
    else:
        a = head(ops)
        if (pairp(a) and al_eq(head(a), sym("blk-ref"))):
            id = blkidx.get(nth(1, a))
            if numberp(id):
                return xa_word_l_unroll_inc_refs(tail(ops), blkidx, map_put(in_cnt, id, al_wrap(((in_cnt.get(id) if (id in in_cnt) else 0) + 1))))
            else:
                return xa_word_l_unroll_inc_refs(tail(ops), blkidx, in_cnt)
        elif (pairp(a) and al_eq(head(a), sym("sw-arm")) and pairp(tail(a)) and pairp(tail(tail(a)))):
            return xa_word_l_unroll_inc_refs(cons(nth(2, a), tail(ops)), blkidx, in_cnt)
        else:
            return xa_word_l_unroll_inc_refs(tail(ops), blkidx, in_cnt)

# True when `cur` (the true target of `br (l.lt lv_lm lim)`) exclusively dominates `tgt` via single-pred `jump`.
# local
def xa_word_l_unroll_guard_reaches_p(cur, tgt, tbid, blocks, blkidx, in_cnt, fuel: int):
    if al_num_eq(cur, tgt):
        inc = in_cnt.get(tgt)
        return (
            al_equal(inc, 1) or
            (
                al_equal(inc, 2) and
                (
                    numberp(tbid) and
                    (
                        al_bool((not al_num_eq(tbid, tgt))) and
                        al_bool((not (xa_word_loop_pair_chain(tbid, blocks, blkidx, in_cnt, xa_air_blk_name(al_vec_ref(blocks, tgt)), None, {}, 8) is None)))
                    )
                )
            )
        )
    elif ((fuel <= 0) or (not al_equal(in_cnt.get(cur), 1))):
        return None
    else:
        bt = xa_air_blk_term(al_vec_ref(blocks, cur))
        bref = (
            head(xa_air_term_args(bt))
            if ((not (bt is None)) and
                al_equal(str(xa_air_term_op(bt)), "jump") and
                pairp(xa_air_term_args(bt)) and
                al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref")))
            else None
        )
        nxt = (None if (bref is None) else blkidx.get(xa_air_v_op_arg1(bref)))
        if (numberp(nxt) and (not al_num_eq(nxt, cur))):
            return xa_word_l_unroll_guard_reaches_p(nxt, tgt, tbid, blocks, blkidx, in_cnt, al_wrap((fuel - 1)))
        else:
            return None

# Find the instruction defining single destination `vn` inside.
# local
def xa_word_l_find_def(insts: list[Any], i: int, n: int, vn):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and (tail(ds) is None) and al_equal(xa_air_v_dst_name(head(ds)), vn)):
            return ins
        else:
            return xa_word_l_find_def(insts, al_wrap((i + 1)), n, vn)

# Fold `(l.sar (l.add x 8*m) 3)` along every unrolled body guarded by `br (l.lt x lv_lm) T ...` with non-underflowing `lv_lm`.
# local
def xa_word_l_unroll_sar_loop(blocks: list[Any], b: int, nb: int, blkidx, lm_m, ok_lm, in_cnt, bm, chg):
    if (b >= nb):
        return cons(bm, chg)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        term = xa_air_blk_term(blk)
        if ((ni > 0) and
            (not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(xa_air_term_args(term)), 3) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(term))), sym("var"))):
            targs = xa_air_term_args(term)
            last = xa_word_l_find_def(insts, 0, ni, xa_air_v_op_arg1(nth(0, targs)))
            lop = ("" if (last is None) else str(xa_air_inst_op(last)))
            largs = (None if (last is None) else xa_air_inst_args(last))
            tref = nth(1, targs)
            tbid = (blkidx.get(xa_air_v_op_arg1(tref)) if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) else None)
            ok_tbid = (
                ok_lm.get(xa_air_v_op_arg1(nth(1, largs)))
                if (al_equal(lop, "l.lt") and
                    al_num_eq(xa_list_len(largs), 2) and
                    al_eq(xa_air_v_op_tag(nth(1, largs)), sym("var")))
                else None
            )
            if (numberp(ok_tbid) and
                al_eq(xa_air_v_op_tag(nth(0, largs)), sym("var")) and
                numberp(tbid) and
                al_equal(in_cnt.get(tbid), 1) and
                al_truthy(xa_word_l_unroll_guard_reaches_p(ok_tbid, b, tbid, blocks, blkidx, in_cnt, 8))):
                k = nth(1, lm_m.get(xa_air_v_op_arg1(nth(1, largs))))
                cr = xa_word_l_unroll_sar_chain(tbid, blocks, blkidx, in_cnt, xa_air_v_op_arg1(nth(0, largs)), k, None, {}, bm, chg)
                return xa_word_l_unroll_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_lm, in_cnt, head(cr), tail(cr))
            else:
                return xa_word_l_unroll_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_lm, in_cnt, bm, chg)
        else:
            return xa_word_l_unroll_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_lm, in_cnt, bm, chg)

# Collect `lv_lm -> true_target_bid` for `lv_lm` variables guarded by `br (l.lt lv_lm lim) T F`.
# local
def xa_word_l_unroll_ok_lm(blocks: list[Any], b: int, nb: int, blkidx, lm_m, ok_m):
    if (b >= nb):
        return ok_m
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        term = xa_air_blk_term(blk)
        if ((ni > 0) and
            (not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(xa_air_term_args(term)), 3) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(term))), sym("var"))):
            targs = xa_air_term_args(term)
            last = xa_word_l_find_def(insts, 0, ni, xa_air_v_op_arg1(nth(0, targs)))
            largs = (None if (last is None) else xa_air_inst_args(last))
            tref = nth(1, targs)
            tbid = (blkidx.get(xa_air_v_op_arg1(tref)) if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) else None)
            if (numberp(tbid) and
                (not (last is None)) and
                al_equal(str(xa_air_inst_op(last)), "l.lt") and
                al_num_eq(xa_list_len(largs), 2) and
                al_eq(xa_air_v_op_tag(nth(0, largs)), sym("var")) and
                al_truthy((
                    lambda ent:
                        (al_bool((not (ent is None))) and al_equal(nth(0, ent), nth(1, largs)))
                )(lm_m.get(xa_air_v_op_arg1(nth(0, largs)))))):
                return xa_word_l_unroll_ok_lm(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, map_put(ok_m, xa_air_v_op_arg1(nth(0, largs)), tbid))
            else:
                return xa_word_l_unroll_ok_lm(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_m)
        else:
            return xa_word_l_unroll_ok_lm(blocks, al_wrap((b + 1)), nb, blkidx, lm_m, ok_m)

# Fold unroll-guarded `(l.sar (l.add x 8*m) 3)` chains across `fn`, returning the rebuilt function or `fn`.
# local
def xa_word_l_unroll_sar_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    sc = xa_word_l_unroll_scan_lm(blocks, 0, nb, blkidx, {}, map_put({}, 0, 1))
    lm_m = head(sc)
    if al_num_eq(al_len(lm_m), 0):
        return fn
    else:
        ok_lm = xa_word_l_unroll_ok_lm(blocks, 0, nb, blkidx, lm_m, {})
        if al_num_eq(al_len(ok_lm), 0):
            return fn
        else:
            r = xa_word_l_unroll_sar_loop(blocks, 0, nb, blkidx, lm_m, ok_lm, tail(sc), {}, None)
            if al_truthy(tail(r)):
                return xa_air_opt_rebuild_fn(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None))
            else:
                return fn

# Scan one block's instructions for `l.val.bits`, `l.add lim c` + `l.gt lc lim` guard facts, and conjunction propagation.
# local
def xa_word_l_bce_scan_insts(insts: list[Any], i: int, n: int, vb_m, add_m, gt_m):
    if (i >= n):
        return [vb_m, add_m, gt_m]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        dn = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        if (dn is None):
            return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, gt_m)
        elif (al_equal(op, "l.val.bits") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
            return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, map_put(vb_m, dn, xa_air_v_op_arg1(head(args))), add_m, gt_m)
        elif (al_equal(op, "l.add") and
            al_num_eq(xa_list_len(args), 2) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
            c = xa_air_v_op_arg1(nth(1, args))
            if (numberp(c) and (not f64p(c)) and (c > 0) and al_num_eq((c % 8), 0)):
                return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, map_put(add_m, dn, cons(xa_air_v_op_arg1(nth(0, args)), c)), gt_m)
            else:
                return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, gt_m)
        elif (al_equal(op, "l.gt") and
            al_num_eq(xa_list_len(args), 2) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))):
            ad = add_m.get(xa_air_v_op_arg1(nth(0, args)))
            if (pairp(ad) and al_equal(head(ad), xa_air_v_op_arg1(nth(1, args)))):
                return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, map_put(gt_m, dn, ad))
            else:
                return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, gt_m)
        elif (al_equal(op, "l.and") and al_num_eq(xa_list_len(args), 2)):
            g0 = (
                gt_m.get(xa_air_v_op_arg1(nth(0, args)))
                if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))
                else None
            )
            g1 = (
                gt_m.get(xa_air_v_op_arg1(nth(1, args)))
                if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
                else None
            )
            return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, (map_put(gt_m, dn, g0) if (not (g0 is None)) else (map_put(gt_m, dn, g1) if (not (g1 is None)) else gt_m)))
        elif (
            (
                al_equal(op, "l.zext") and
                (al_bool(al_num_eq(xa_list_len(args), 2)) and al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))
            ) or
            (
                al_equal(op, "l.ne") and
                (
                    al_bool(al_num_eq(xa_list_len(args), 2)) and
                    (al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and al_equal(nth(1, args), [sym("imm-i"), 0]))
                )
            )
        ):
            sv = xa_air_v_op_arg1((nth(1, args) if al_equal(op, "l.zext") else nth(0, args)))
            g0 = gt_m.get(sv)
            return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, (gt_m if (g0 is None) else map_put(gt_m, dn, g0)))
        else:
            return xa_word_l_bce_scan_insts(insts, al_wrap((i + 1)), n, vb_m, add_m, gt_m)

# Scan all blocks for `vb-m`, `gt-m`, and block in-degrees.
# local
def xa_word_l_bce_scan_blks(blocks: list[Any], b: int, nb: int, blkidx, vb_m, add_m, gt_m, in_cnt):
    if (b >= nb):
        return [vb_m, gt_m, in_cnt]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_word_l_bce_scan_insts(insts, 0, al_len(insts), vb_m, add_m, gt_m)
        term = xa_air_blk_term(blk)
        ic1 = (
            in_cnt
            if (term is None)
            else xa_word_l_unroll_inc_refs(xa_air_term_args(term), blkidx, in_cnt)
        )
        return xa_word_l_bce_scan_blks(blocks, al_wrap((b + 1)), nb, blkidx, nth(0, r), nth(1, r), nth(2, r), ic1)

# Find 0-based parameter index of `pname` in `params`, or -1.
# local
def xa_word_l_bce_param_idx(params, pname, k: int):
    if (params is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(params)), pname):
        return k
    else:
        return xa_word_l_bce_param_idx(tail(params), pname, al_wrap((k + 1)))

# True when `lim2` matches `lim-v` directly, via the same `fix` `val`, or via a loop-invariant header parameter.
# local
def xa_word_l_bce_lim_eq_p(lim2, lim_v, vb_m, hblk, d_args, b_args, valtbl, blocks):
    if al_equal(lim2, lim_v):
        return True
    elif ((lim2 in vb_m) and (lim_v in vb_m)):
        s1 = vb_m.get(lim_v)
        s2 = vb_m.get(lim2)
        if (al_equal(s1, s2) and al_truthy(xa_air_opt_l_val_has_fix_p([sym("var"), s2], valtbl, blocks))):
            return True
        else:
            k = xa_word_l_bce_param_idx(xa_air_blk_params(hblk), s2, 0)
            return (
                (
                    (
                        (
                            (
                                xa_air_opt_l_val_has_fix_p([sym("var"), s1], valtbl, blocks)
                                if al_equal(nth(k, b_args), [sym("var"), s2])
                                else None
                            )
                            if al_equal(nth(k, d_args), [sym("var"), s1])
                            else None
                        )
                        if (k < xa_list_len(b_args))
                        else None
                    )
                    if (k < xa_list_len(d_args))
                    else None
                )
                if (k >= 0)
                else None
            )
    else:
        return None

# Check whether header `hblk` branches on `x < lim` (`l.ge` false-edge or `l.lt` true-edge), returning.
# local
def xa_word_l_bce_hdr_match(hblk, blkidx):
    insts = xa_air_blk_insts(hblk)
    ni = al_len(insts)
    term = xa_air_blk_term(hblk)
    if ((ni <= 0) or
        (term is None) or
        (not al_equal(str(xa_air_term_op(term)), "br")) or
        (not al_num_eq(xa_list_len(xa_air_term_args(term)), 3))):
        return None
    else:
        last = al_vec_ref(insts, al_wrap((ni - 1)))
        lop = str(xa_air_inst_op(last))
        largs = xa_air_inst_args(last)
        ldsts = xa_air_inst_dsts(last)
        targs = xa_air_term_args(term)
        if (not ((al_equal(lop, "l.ge") or al_equal(lop, "l.lt")) and
            pairp(ldsts) and
            al_num_eq(xa_list_len(largs), 2) and
            al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, targs)), xa_air_v_dst_name(head(ldsts))) and
            al_eq(xa_air_v_op_tag(nth(0, largs)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, largs)), sym("var")))):
            return None
        else:
            bref = (nth(2, targs) if al_equal(lop, "l.ge") else nth(1, targs))
            bid = (blkidx.get(xa_air_v_op_arg1(bref)) if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) else None)
            if numberp(bid):
                return [xa_air_v_op_arg1(nth(0, largs)), bid, xa_air_v_op_arg1(nth(1, largs))]
            else:
                return None

# Fold `(l.sar (l.add x 8*k) 3)` in merged BCE fast loops whose dispatch verified `lim + c > lim`.
# local
def xa_word_l_bce_sar_loop(blocks: list[Any], b: int, nb: int, blkidx, valtbl, vb_m, gt_m, in_cnt, bm, chg):
    if (b >= nb):
        return cons(bm, chg)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        if ((not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(targs), 3) and
            al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, targs)) in gt_m) and
            al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))):
            gc = gt_m.get(xa_air_v_op_arg1(nth(0, targs)))
            hnm = xa_air_v_op_arg1(nth(1, targs))
            hid = blkidx.get(hnm)
            hblk = (
                al_vec_ref(blocks, hid)
                if (numberp(hid) and
                    (not al_num_eq(hid, b)) and
                    (not al_equal(hnm, xa_air_v_op_arg1(nth(2, targs)))) and
                    al_equal(in_cnt.get(hid), 2))
                else None
            )
            hm = (None if (hblk is None) else xa_word_l_bce_hdr_match(hblk, blkidx))
            bid = (nth(1, hm) if pairp(hm) else None)
            bblk = (
                al_vec_ref(blocks, bid)
                if (numberp(bid) and
                    (not al_num_eq(bid, b)) and
                    (not al_num_eq(bid, hid)) and
                    al_equal(in_cnt.get(bid), 1))
                else None
            )
            bt = (None if (bblk is None) else xa_air_blk_term(bblk))
            bref = (
                head(xa_air_term_args(bt))
                if ((not (bt is None)) and
                    al_equal(str(xa_air_term_op(bt)), "jump") and
                    pairp(xa_air_term_args(bt)) and
                    al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref")) and
                    al_equal(xa_air_v_op_arg1(head(xa_air_term_args(bt))), hnm))
                else None
            )
            lim_ok = (
                xa_word_l_bce_lim_eq_p(nth(2, hm), head(gc), vb_m, hblk, xa_air_v_op_arg2(nth(1, targs)), xa_air_v_op_arg2(bref), valtbl, blocks)
                if (not (bref is None))
                else None
            )
            if (not al_truthy(lim_ok)):
                return xa_word_l_bce_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, vb_m, gt_m, in_cnt, bm, chg)
            else:
                bi = xa_air_blk_insts(bblk)
                r = xa_word_l_fold_sar_insts(bi, 0, al_len(bi), nth(0, hm), tail(gc), None, {}, None, None)
                if al_truthy(nth(3, r)):
                    return xa_word_l_bce_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, vb_m, gt_m, in_cnt, map_put(bm, bid, xa_air_mk_blk(
                        xa_air_blk_id(bblk),
                        xa_air_blk_name(bblk),
                        xa_air_blk_params(bblk),
                        nth(0, r),
                        bt,
                        xa_air_blk_attrs(bblk)
                    )), True)
                else:
                    return xa_word_l_bce_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, vb_m, gt_m, in_cnt, bm, chg)
        else:
            return xa_word_l_bce_sar_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, vb_m, gt_m, in_cnt, bm, chg)

# Post-BCE sar-offset fold: runs after `fn-core` merges BCE clone blocks so all `l.val.bits i` are deduplicated.
def xa_word_l_bce_sar_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    sc = xa_word_l_bce_scan_blks(blocks, 0, nb, blkidx, {}, {}, {}, map_put({}, 0, 1))
    if al_num_eq(al_len(nth(1, sc)), 0):
        return fn
    else:
        r = xa_word_l_bce_sar_loop(blocks, 0, nb, blkidx, xa_air_fn_valtbl(fn), nth(0, sc), nth(1, sc), nth(2, sc), {}, None)
        if al_truthy(tail(r)):
            return xa_air_opt_rebuild_fn(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None))
        else:
            return fn

# Post-loop-pass cleanup.
# local
def xa_word_loop_post_iter(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        f1 = xa_air_opt_l_fn_core(fn)
        f2 = xa_word_l_unroll_sar_fn(f1)
        if (al_eq(f1, fn) and al_eq(f2, f1)):
            return f2
        else:
            return xa_word_loop_post_iter(f2, al_wrap((rem - 1)))

# Strip `(range ...)` facts from non-entry unrolled copy block parameters (`j >= 1`) so single-pred CFG.
# local
def xa_word_loop_strip_range_facts(fs, acc):
    if (fs is None):
        return reverse(acc)
    elif (pairp(head(fs)) and al_equal(str(head(head(fs))), "range")):
        return xa_word_loop_strip_range_facts(tail(fs), acc)
    else:
        return xa_word_loop_strip_range_facts(tail(fs), cons(head(fs), acc))

# Apply `xa-word-loop-strip-range-facts` across every parameter in list `ps`.
def xa_word_loop_strip_range_params(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        fs = xa_air_v_param_facts(p)
        nfs = (None if (fs is None) else xa_word_loop_strip_range_facts(fs, None))
        np = (
            [xa_air_v_param_name(p), xa_air_v_param_type(p)]
            if (nfs is None)
            else [xa_air_v_param_name(p), xa_air_v_param_type(p), nfs]
        )
        return xa_word_loop_strip_range_params(tail(ps), cons(np, acc))

# Count occurrences of `(var vn)` across.
# local
def xa_word_loop_count_var_uses(insts: list[Any], i: int, n: int, vn, cnt: int, last: int):
    if (i >= n):
        return cons(cnt, last)
    elif al_truthy(xa_word_l_ops_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vn)):
        return xa_word_loop_count_var_uses(insts, al_wrap((i + 1)), n, vn, al_wrap((cnt + 1)), i)
    else:
        return xa_word_loop_count_var_uses(insts, al_wrap((i + 1)), n, vn, cnt, last)

# Substitute `(var old-vn)` -> `(var new-vn)` in operand list `ops`.
# local
def xa_word_loop_subst_one(ops, old_vn, new_vn, acc):
    if (ops is None):
        return reverse(acc)
    else:
        a = head(ops)
        return xa_word_loop_subst_one(tail(ops), old_vn, new_vn, cons(
            (
                [sym("var"), new_vn]
                if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), old_vn))
                else a
            ),
            acc
        ))

# Rebuild `insts[i..n)` inserting `(=)` immediately before index `k` and replacing `old-vn` at `k`.
# local
def xa_word_loop_insert_remat(insts: list[Any], i: int, n: int, k: int, p, old_vn, rn, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        if al_num_eq(i, k):
            ri = xa_air_mk_inst([[rn, "i64"]], "l.val.bits", [[sym("var"), p]], None, None, None)
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_word_loop_subst_one(xa_air_inst_args(ins), old_vn, rn, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_word_loop_insert_remat(insts, al_wrap((i + 1)), n, k, p, old_vn, rn, cons(ni, cons(ri, acc)))
        else:
            return xa_word_loop_insert_remat(insts, al_wrap((i + 1)), n, k, p, old_vn, rn, cons(ins, acc))

# Follow a single-predecessor unconditional-jump chain from `cur` back to header `hnm` (up to `fuel` hops).
# local
def xa_word_loop_remat_chain(cur, blocks, blkidx, in_cnt, hnm, lx, tot: int, fuel: int):
    if ((fuel <= 0) or (not al_equal(in_cnt.get(cur), 1))):
        return None
    else:
        blk = al_vec_ref(blocks, cur)
        bi = xa_air_blk_insts(blk)
        bni = al_len(bi)
        ntot = al_wrap((tot + bni))
        bt = xa_air_blk_term(blk)
        bref = (
            head(xa_air_term_args(bt))
            if ((not (bt is None)) and
                al_equal(str(xa_air_term_op(bt)), "jump") and
                pairp(xa_air_term_args(bt)) and
                al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref")))
            else None
        )
        if (bref is None):
            return None
        else:
            tnm = xa_air_v_op_arg1(bref)
            u = xa_word_loop_count_var_uses(bi, 0, bni, lx, 0, -1)
            in_term = xa_word_l_ops_has_var_p(xa_air_v_op_arg2(bref), lx)
            if al_truthy(in_term):
                return None
            elif al_equal(tnm, hnm):
                if ((ntot >= 10) and al_num_eq(head(u), 1)):
                    return [cur, tail(u), ntot]
                else:
                    return None
            elif (head(u) > 0):
                return None
            else:
                nxt = blkidx.get(tnm)
                if (numberp(nxt) and (not al_num_eq(nxt, cur))):
                    return xa_word_loop_remat_chain(nxt, blocks, blkidx, in_cnt, hnm, lx, ntot, al_wrap((fuel - 1)))
                else:
                    return None

# Rematerialize header `(l.val.bits fix_param)` at the bottom IV increment of long call-free unrolled loop chains.
# local
def xa_word_loop_remat_iv_loop(blocks: list[Any], b: int, nb: int, blkidx, valtbl, in_cnt, bm, chg):
    if (b >= nb):
        return cons(bm, chg)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        term = xa_air_blk_term(blk)
        if ((ni >= 2) and
            (not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(xa_air_term_args(term)), 3)):
            i0 = insts[0]
            op0 = str(xa_air_inst_op(i0))
            d0s = xa_air_inst_dsts(i0)
            a0s = xa_air_inst_args(i0)
            tref = nth(1, xa_air_term_args(term))
            tbid = (blkidx.get(xa_air_v_op_arg1(tref)) if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) else None)
            if (numberp(tbid) and
                (not al_num_eq(tbid, b)) and
                al_equal(op0, "l.val.bits") and
                pairp(d0s) and
                (tail(d0s) is None) and
                pairp(a0s) and
                al_eq(xa_air_v_op_tag(head(a0s)), sym("var")) and
                al_truthy(xa_air_opt_l_val_has_fix_p(head(a0s), valtbl, blocks))):
                lx = xa_air_v_dst_name(head(d0s))
                pv = xa_air_v_op_arg1(head(a0s))
                ch = xa_word_loop_remat_chain(tbid, blocks, blkidx, in_cnt, xa_air_blk_name(blk), lx, 0, 8)
                if ((not (ch is None)) and (not (nth(0, ch) in bm))):
                    lbid = nth(0, ch)
                    lblk = al_vec_ref(blocks, lbid)
                    bi = xa_air_blk_insts(lblk)
                    rn = xa_air_opt_licm_fresh(lx, "_rm", 0, valtbl, {})
                    nbi = xa_word_loop_insert_remat(bi, 0, al_len(bi), nth(1, ch), pv, lx, rn, None)
                    return xa_word_loop_remat_iv_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, map_put(bm, lbid, xa_air_mk_blk(
                        xa_air_blk_id(lblk),
                        xa_air_blk_name(lblk),
                        xa_air_blk_params(lblk),
                        nbi,
                        xa_air_blk_term(lblk),
                        xa_air_blk_attrs(lblk)
                    )), True)
                else:
                    return xa_word_loop_remat_iv_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, bm, chg)
            else:
                return xa_word_loop_remat_iv_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, bm, chg)
        else:
            return xa_word_loop_remat_iv_loop(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, bm, chg)

# Function-level driver rematerializing header `(l.val.bits fix_param)` at unrolled loop latches.
# local
def xa_word_loop_remat_iv_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    sc = xa_word_l_unroll_scan_lm(blocks, 0, nb, blkidx, {}, map_put({}, 0, 1))
    r = xa_word_loop_remat_iv_loop(blocks, 0, nb, blkidx, xa_air_fn_valtbl(fn), tail(sc), {}, None)
    if al_truthy(tail(r)):
        return xa_air_opt_rebuild_fn(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None))
    else:
        return fn

# Collect distinct non-imm32 `imm-i` constants across.
# local
def xa_word_loop_imm64_insts(insts: list[Any], i: int, n: int, cm):
    if (i >= n):
        return cm
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        cm1 = (
            map_put(cm, number_to_string(xa_air_v_op_arg1(nth(1, args))), True)
            if (pairp(args) and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                al_truthy((
                    lambda c:
                        (numberp(c) and (al_bool((not f64p(c))) and al_bool((not al_truthy(xa_air_opt_kb_imm32_p(c))))))
                )(xa_air_v_op_arg1(nth(1, args)))))
            else cm
        )
        return xa_word_loop_imm64_insts(insts, al_wrap((i + 1)), n, cm1)

# Collect single-predecessor unrolled chain block IDs starting at `cur` ending at backedge to `hnm`, plus distinct imm64s.
# local
def xa_word_loop_pair_chain(cur, blocks, blkidx, in_cnt, hnm, acc, cm, fuel: int):
    if ((fuel <= 0) or (not al_equal(in_cnt.get(cur), 1))):
        return None
    else:
        blk = al_vec_ref(blocks, cur)
        bi = xa_air_blk_insts(blk)
        cm1 = xa_word_loop_imm64_insts(bi, 0, al_len(bi), cm)
        acc1 = cons(cur, acc)
        bt = xa_air_blk_term(blk)
        bref = (
            head(xa_air_term_args(bt))
            if ((not (bt is None)) and
                al_equal(str(xa_air_term_op(bt)), "jump") and
                pairp(xa_air_term_args(bt)) and
                al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref")))
            else None
        )
        if (bref is None):
            return None
        else:
            tnm = xa_air_v_op_arg1(bref)
            if al_equal(tnm, hnm):
                return cons(reverse(acc1), cm1)
            else:
                nxt = blkidx.get(tnm)
                if (numberp(nxt) and (not al_num_eq(nxt, cur))):
                    return xa_word_loop_pair_chain(nxt, blocks, blkidx, in_cnt, hnm, acc1, cm1, al_wrap((fuel - 1)))
                else:
                    return None

# Pair consecutive 64-bit constant stride additions `a1 = a0 + K; a2 = a1 + K` into `a2 = a0 + 2*K` across.
# local
def xa_word_loop_pair_add_insts(insts: list[Any], i: int, n: int, ak_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), ak_m, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.add") and
            pairp(ds) and
            (tail(ds) is None) and
            al_equal(str(xa_air_v_dst_type(head(ds))), "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
            dn = xa_air_v_dst_name(head(ds))
            sn = xa_air_v_op_arg1(nth(0, as_))
            k = xa_air_v_op_arg1(nth(1, as_))
            if ((not numberp(k)) or f64p(k) or al_truthy(xa_air_opt_kb_imm32_p(k))):
                return xa_word_loop_pair_add_insts(insts, al_wrap((i + 1)), n, ak_m, cons(ins, acc), chg)
            else:
                prev = ak_m.get(sn)
                if (pairp(prev) and al_num_eq(tail(prev), k)):
                    s0 = (k + k)
                    k2 = ((s0 + 18446744073709551616) if (s0 < -9223372036854775808) else ((s0 - 18446744073709551616) if (s0 > 9223372036854775807) else s0))
                    nins = xa_air_mk_inst(
                        ds,
                        "l.add",
                        [[sym("var"), head(prev)], [sym("imm-i"), k2]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                    return xa_word_loop_pair_add_insts(insts, al_wrap((i + 1)), n, ak_m, cons(nins, acc), True)
                else:
                    return xa_word_loop_pair_add_insts(insts, al_wrap((i + 1)), n, map_put(ak_m, dn, cons(sn, k)), cons(ins, acc), chg)
        else:
            return xa_word_loop_pair_add_insts(insts, al_wrap((i + 1)), n, ak_m, cons(ins, acc), chg)

# Walk chain blocks `bids`, applying 2-step `add K` pairing across consecutive unrolled copies.
# local
def xa_word_loop_pair_add_blks(bids, blocks, ak_m, bm, chg):
    if (bids is None):
        return cons(bm, chg)
    else:
        bid = head(bids)
        blk = al_vec_ref(blocks, bid)
        bi = xa_air_blk_insts(blk)
        r = xa_word_loop_pair_add_insts(bi, 0, al_len(bi), ak_m, None, None)
        nbm = (
            map_put(bm, bid, xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(nth(2, r))
            else bm
        )
        return xa_word_loop_pair_add_blks(tail(bids), blocks, nth(1, r), nbm, (chg if al_truthy(chg) else nth(2, r)))

# Apply 2-step `add K` pairing across unrolled loop chains that hold <= 2 distinct non-imm32 constants (no register spill).
# local
def xa_word_loop_pair_add_loop(blocks: list[Any], b: int, nb: int, blkidx, in_cnt, bm, chg):
    if (b >= nb):
        return cons(bm, chg)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        if ((not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(xa_air_term_args(term)), 3)):
            tref = nth(1, xa_air_term_args(term))
            tbid = (blkidx.get(xa_air_v_op_arg1(tref)) if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) else None)
            ch = (
                xa_word_loop_pair_chain(tbid, blocks, blkidx, in_cnt, xa_air_blk_name(blk), None, {}, 8)
                if (numberp(tbid) and (not al_num_eq(tbid, b)))
                else None
            )
            if (pairp(ch) and (xa_list_len(head(ch)) >= 2) and (al_len(tail(ch)) <= 2)):
                pr = xa_word_loop_pair_add_blks(head(ch), blocks, {}, bm, chg)
                return xa_word_loop_pair_add_loop(blocks, al_wrap((b + 1)), nb, blkidx, in_cnt, head(pr), tail(pr))
            else:
                return xa_word_loop_pair_add_loop(blocks, al_wrap((b + 1)), nb, blkidx, in_cnt, bm, chg)
        else:
            return xa_word_loop_pair_add_loop(blocks, al_wrap((b + 1)), nb, blkidx, in_cnt, bm, chg)

# Function-level driver pairing consecutive 64-bit constant stride additions across unrolled loop chains.
# local
def xa_word_loop_pair_add_k_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    sc = xa_word_l_unroll_scan_lm(blocks, 0, nb, blkidx, {}, map_put({}, 0, 1))
    r = xa_word_loop_pair_add_loop(blocks, 0, nb, blkidx, tail(sc), {}, None)
    if al_truthy(tail(r)):
        return xa_air_opt_rebuild_fn(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None))
    else:
        return fn

# Collect constant tagged fixnum definitions (`l.fix.word (i c0)` or `h.const (i k)`) into map `vname -> raw_bits`.
# local
def xa_word_ziv_fix_consts_insts(insts: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        m1 = ((
            lambda c:
                (
                    map_put(m, xa_air_v_dst_name(head(ds)), c)
                    if (numberp(c) and
                        (not f64p(c)) and
                        (c >= 0) and
                        (c <= 1152921504606846968) and
                        al_num_eq((c & 7), 0))
                    else m
                )
        )(xa_air_v_op_arg1(head(as_))) if (al_equal(op, "l.fix.word") and
            pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i"))) else ((
            lambda k:
                (
                    map_put(m, xa_air_v_dst_name(head(ds)), al_wrap((k * 8)))
                    if (numberp(k) and (not f64p(k)) and (k >= 0) and (k <= 144115188075855871))
                    else m
                )
        )(xa_air_v_op_arg1(head(as_))) if (al_equal(op, "h.const") and
            pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i"))) else m))
        return xa_word_ziv_fix_consts_insts(insts, al_wrap((i + 1)), n, m1)

# Collect constant non-negative fixnum definitions across all blocks `b..nb-1`.
# local
def xa_word_ziv_fix_consts(blocks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        bi = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_word_ziv_fix_consts(blocks, al_wrap((b + 1)), nb, xa_word_ziv_fix_consts_insts(bi, 0, al_len(bi), m))

# True when any operand in `ops` (including `blk-ref` and `sw-arm` argument lists) references a var in `ban-m`.
# local
def xa_word_ziv_ops_ref_p(ops, ban_m):
    if (ops is None):
        return None
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (al_eq(tg, sym("var")) and (xa_air_v_op_arg1(op) in ban_m)):
            return True
        elif al_eq(tg, sym("blk-ref")):
            return xa_word_ziv_ops_ref_p(xa_append_fast(xa_air_v_op_arg2(op), tail(ops)), ban_m)
        elif (al_eq(tg, sym("sw-arm")) and pairp(tail(op)) and pairp(tail(tail(op)))):
            return xa_word_ziv_ops_ref_p(cons(nth(2, op), tail(ops)), ban_m)
        else:
            return xa_word_ziv_ops_ref_p(tail(ops), ban_m)

# True when any block in `blocks` outside `skip-m` mentions any var in `ban-m`.
# local
def xa_word_ziv_other_ref_p(blocks: list[Any], b: int, nb: int, skip_m, ban_m):
    if (b >= nb):
        return None
    elif (b in skip_m):
        return xa_word_ziv_other_ref_p(blocks, al_wrap((b + 1)), nb, skip_m, ban_m)
    else:
        blk = al_vec_ref(blocks, b)
        bi = xa_air_blk_insts(blk)
        ni = al_len(bi)
        bt = xa_air_blk_term(blk)
        if (al_truthy(xa_word_ziv_insts_ref_p(bi, 0, ni, ban_m)) or
            ((not (bt is None)) and al_truthy(xa_word_ziv_ops_ref_p(xa_air_term_args(bt), ban_m)))):
            return True
        else:
            return xa_word_ziv_other_ref_p(blocks, al_wrap((b + 1)), nb, skip_m, ban_m)

# True when any instruction.
# local
def xa_word_ziv_insts_ref_p(insts: list[Any], i: int, n: int, ban_m):
    if (i >= n):
        return None
    elif al_truthy(xa_word_ziv_ops_ref_p(xa_air_inst_args(al_vec_ref(insts, i)), ban_m)):
        return True
    else:
        return xa_word_ziv_insts_ref_p(insts, al_wrap((i + 1)), n, ban_m)

# Locate and extract the pure IV increment sequence `(val.bits i_p)? + (l.add ib step) + (l.fix.word ib_next)`.
# local
def xa_word_ziv_split_latch(insts: list[Any], i: int, n: int, ip, ib, inext, rem_v, add_v, step, seen_fix, oth, ivs):
    if (i >= n):
        if (al_truthy(seen_fix) and numberp(step) and (step > 0) and (not (add_v is None)) and pairp(ivs)):
            ban = map_put(map_put(map_put(map_put(({} if (rem_v is None) else map_put({}, rem_v, True)), ip, True), ib, True), add_v, True), inext, True)
            ov = xa_air_list_to_vec(reverse(oth))
            if al_truthy(xa_word_ziv_insts_ref_p(ov, 0, al_len(ov), ban)):
                return None
            else:
                return [ov, reverse(ivs), step, ban]
        else:
            return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if (al_equal(op, "l.val.bits") and
            (not (dn is None)) and
            (rem_v is None) and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), ip)):
            return xa_word_ziv_split_latch(insts, al_wrap((i + 1)), n, ip, ib, inext, dn, add_v, step, seen_fix, oth, cons(ins, ivs))
        elif (al_equal(op, "l.add") and
            (not (dn is None)) and
            (add_v is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (al_equal(xa_air_v_op_arg1(nth(0, as_)), ib) or
                ((not (rem_v is None)) and al_equal(xa_air_v_op_arg1(nth(0, as_)), rem_v))) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
            st = xa_air_v_op_arg1(nth(1, as_))
            if (numberp(st) and (not f64p(st)) and (st >= 8) and (st <= 1048576) and al_num_eq((st & 7), 0)):
                return xa_word_ziv_split_latch(insts, al_wrap((i + 1)), n, ip, ib, inext, rem_v, dn, st, seen_fix, oth, cons(ins, ivs))
            else:
                return None
        elif ((not al_truthy(seen_fix)) and
            al_equal(op, "l.fix.word") and
            al_equal(dn, inext) and
            (not (add_v is None)) and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), add_v) and
            al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))):
            return xa_word_ziv_split_latch(insts, al_wrap((i + 1)), n, ip, ib, inext, rem_v, add_v, step, True, oth, cons(ins, ivs))
        else:
            return xa_word_ziv_split_latch(insts, al_wrap((i + 1)), n, ip, ib, inext, rem_v, add_v, step, seen_fix, cons(ins, oth), ivs)

# Find the index of parameter `nm` in `params`, or -1.
# local
def xa_word_ziv_param_idx(params, nm, idx: int):
    if (params is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(params)), nm):
        return idx
    else:
        return xa_word_ziv_param_idx(tail(params), nm, al_wrap((idx + 1)))

# Replace element `idx` in list `xs` with `val`.
# local
def xa_word_ziv_list_set(xs, idx: int, val, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(idx, 0):
        return xa_rev_prepend(acc, cons(val, tail(xs)))
    else:
        return xa_word_ziv_list_set(tail(xs), al_wrap((idx - 1)), val, cons(head(xs), acc))

# Replace every `(var old)` in `ops` with `(var new)`.
# local
def xa_word_ziv_subst_ops(ops, old, new, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        return xa_word_ziv_subst_ops(tail(ops), old, new, cons(
            (
                [sym("var"), new]
                if (al_eq(xa_air_v_op_tag(o), sym("var")) and al_equal(xa_air_v_op_arg1(o), old))
                else o
            ),
            acc
        ))

# Retain only the `"fix"` fact from fact list `fs` (dropping stale `(range ...)`, `"nonzero"`, etc.).
# local
def xa_word_ziv_keep_fix_facts(fs, acc):
    if (fs is None):
        return reverse(acc)
    elif ((not pairp(head(fs))) and al_equal(str(head(fs)), "fix")):
        return xa_word_ziv_keep_fix_facts(tail(fs), cons(head(fs), acc))
    else:
        return xa_word_ziv_keep_fix_facts(tail(fs), acc)

# Replace parameter `pidx` facts with `"fix"`-only facts, leaving all other parameters unchanged.
# local
def xa_word_ziv_strip_param_range(params, pidx: int, acc):
    if (params is None):
        return reverse(acc)
    else:
        p = head(params)
        np = (
            (
                lambda nfs:
                    (
                        [xa_air_v_param_name(p), xa_air_v_param_type(p)]
                        if (nfs is None)
                        else [xa_air_v_param_name(p), xa_air_v_param_type(p), nfs]
                    )
            )(xa_word_ziv_keep_fix_facts(xa_air_v_param_facts(p), None))
            if al_num_eq(pidx, 0)
            else p
        )
        return xa_word_ziv_strip_param_range(tail(params), al_wrap((pidx - 1)), cons(np, acc))

# Clear stale value facts on shifted IV instructions in `xs`.
# local
def xa_word_ziv_strip_insts_facts(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        return xa_word_ziv_strip_insts_facts(tail(xs), cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_inst_args(ins),
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# Find the unique non-latch preheader block `pbid` jumping directly to `hnm` (returns `pbid` or -1).
# local
def xa_word_ziv_find_pre(blocks: list[Any], b: int, nb: int, hnm, lbid, found):
    if (b >= nb):
        return found
    elif al_num_eq(b, lbid):
        return xa_word_ziv_find_pre(blocks, al_wrap((b + 1)), nb, hnm, lbid, found)
    else:
        bt = xa_air_blk_term(al_vec_ref(blocks, b))
        hit = (
            al_bool((not (bt is None))) and
            (
                al_equal(str(xa_air_term_op(bt)), "jump") and
                (
                    pairp(xa_air_term_args(bt)) and
                    (
                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(bt))), sym("blk-ref")) and
                        al_equal(xa_air_v_op_arg1(head(xa_air_term_args(bt))), hnm)
                    )
                )
            )
        )
        if al_truthy(hit):
            if (found >= 0):
                return -1
            else:
                return xa_word_ziv_find_pre(blocks, al_wrap((b + 1)), nb, hnm, lbid, b)
        else:
            return xa_word_ziv_find_pre(blocks, al_wrap((b + 1)), nb, hnm, lbid, found)

# Last element of a non-empty list.
# local
def xa_word_ziv_last(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xa_word_ziv_last(tail(xs))

# Convert vector slice.
# local
def xa_word_ziv_v2l(v: list[Any], i: int, n: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_word_ziv_v2l(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Build the transformed preheader, header, latch, and optional exit trampoline for a matched zero-IV loop.
# local
def xa_word_loop_zero_iv_build(blocks, nb, hbid, pbid, lbid, hblk, pblk, lblk, ip, pidx, c0, lim, d1, i0, i1, ta, tref, fref, pargs, sp, valtbl, blkidx, bm, extra, used):
    sfx = ("_" + number_to_string(hbid))
    hnm = xa_air_blk_name(hblk)
    ht = xa_air_blk_term(hblk)
    pt = xa_air_blk_term(pblk)
    lt = xa_air_blk_term(lblk)
    vn = xa_air_opt_licm_fresh("_ziv_v", sfx, 0, valtbl, used)
    u1 = map_put(used, vn, True)
    v_ins = xa_air_mk_inst(
        [[vn, "val"]],
        "l.fix.word",
        [[sym("imm-i"), al_wrap((c0 - lim))]],
        None,
        None,
        [["tag0", True]]
    )
    pi = xa_air_blk_insts(pblk)
    npi = xa_air_list_to_vec(xa_append_fast(xa_word_ziv_v2l(pi, 0, al_len(pi), None), [v_ins]))
    npt = xa_air_mk_term(
        "jump",
        [[sym("blk-ref"), hnm, xa_word_ziv_list_set(pargs, pidx, [sym("var"), vn], None)]],
        xa_air_term_src(pt),
        xa_air_term_attrs(pt)
    )
    npblk = xa_air_mk_blk(
        xa_air_blk_id(pblk),
        xa_air_blk_name(pblk),
        xa_air_blk_params(pblk),
        npi,
        npt,
        xa_air_blk_attrs(pblk)
    )
    ib = xa_air_v_dst_name(head(xa_air_inst_dsts(i0)))
    ni0 = xa_air_mk_inst(
        xa_air_inst_dsts(i0),
        xa_air_inst_op(i0),
        xa_air_inst_args(i0),
        None,
        xa_air_inst_src(i0),
        xa_air_inst_attrs(i0)
    )
    nhi = [
        ni0,
        xa_air_mk_inst(
            d1,
            "l.lt",
            [[sym("var"), ib], [sym("imm-i"), 0]],
            None,
            xa_air_inst_src(i1),
            xa_air_inst_attrs(i1)
        )
    ]
    fargs = xa_air_v_op_arg2(fref)
    need_ex = xa_word_ziv_ops_ref_p(fargs, map_put({}, ip, True))
    ex_nm = (xa_air_opt_licm_fresh("_ziv_ex", sfx, 0, blkidx, u1) if al_truthy(need_ex) else "")
    u2 = (map_put(u1, ex_nm, True) if al_truthy(need_ex) else u1)
    xb = (xa_air_opt_licm_fresh("_ziv_xb", sfx, 0, valtbl, u2) if al_truthy(need_ex) else "")
    u3 = (map_put(u2, xb, True) if al_truthy(need_ex) else u2)
    xr = (xa_air_opt_licm_fresh("_ziv_xr", sfx, 0, valtbl, u3) if al_truthy(need_ex) else "")
    u4 = (map_put(u3, xr, True) if al_truthy(need_ex) else u3)
    xv = (xa_air_opt_licm_fresh("_ziv_xv", sfx, 0, valtbl, u4) if al_truthy(need_ex) else "")
    u5 = (map_put(u4, xv, True) if al_truthy(need_ex) else u4)
    ex_blk = (
        (
            lambda ei0:
                (
                    lambda ei1:
                        (
                            lambda ei2:
                                (
                                    lambda et:
                                        xa_air_mk_blk(al_wrap((nb + xa_list_len(extra))), ex_nm, None, [ei0, ei1, ei2], et, ["cold"])
                                )(xa_air_mk_term(
                                        "jump",
                                        [[sym("blk-ref"), xa_air_v_op_arg1(fref), xa_word_ziv_subst_ops(fargs, ip, xv, None)]],
                                        None,
                                        None
                                    ))
                        )(xa_air_mk_inst([[xv, "val"]], "l.fix.word", [[sym("var"), xr]], None, None, [["tag0", True]]))
                )(xa_air_mk_inst([[xr, "i64"]], "l.add", [[sym("var"), xb], [sym("imm-i"), lim]], None, None, None))
        )(xa_air_mk_inst([[xb, "i64"]], "l.val.bits", [[sym("var"), ip]], None, None, None))
        if al_truthy(need_ex)
        else None
    )
    nht = (
        xa_air_mk_term(
            "br",
            [nth(0, ta), tref, [sym("blk-ref"), ex_nm, None]],
            xa_air_term_src(ht),
            xa_air_term_attrs(ht)
        )
        if al_truthy(need_ex)
        else ht
    )
    nhblk = xa_air_mk_blk(
        xa_air_blk_id(hblk),
        hnm,
        xa_word_ziv_strip_param_range(xa_air_blk_params(hblk), pidx, None),
        nhi,
        nht,
        xa_air_blk_attrs(hblk)
    )
    ov = nth(0, sp)
    nli = xa_air_list_to_vec(
        xa_append_fast(
            xa_word_ziv_v2l(ov, 0, al_len(ov), None),
            xa_word_ziv_strip_insts_facts(nth(1, sp), None)
        )
    )
    nlblk = xa_air_mk_blk(
        xa_air_blk_id(lblk),
        xa_air_blk_name(lblk),
        xa_air_blk_params(lblk),
        nli,
        lt,
        xa_air_blk_attrs(lblk)
    )
    bm1 = map_put(map_put(map_put(bm, pbid, npblk), hbid, nhblk), lbid, nlblk)
    return [bm1, (extra if (ex_blk is None) else cons(ex_blk, extra)), u5]

# Shift pure trip-counter loop IVs.
# local
def xa_word_loop_zero_iv_try(blocks: list[Any], nb: int, hbid: int, blkidx, valtbl, in_cnt, fconsts, bm, extra, used):
    hblk = al_vec_ref(blocks, hbid)
    hnm = xa_air_blk_name(hblk)
    hi = xa_air_blk_insts(hblk)
    ht = xa_air_blk_term(hblk)
    if (not ((hbid > 0) and
        al_equal(in_cnt.get(hbid), 2) and
        al_num_eq(al_len(hi), 2) and
        (not (ht is None)) and
        al_equal(str(xa_air_term_op(ht)), "br") and
        al_num_eq(xa_list_len(xa_air_term_args(ht)), 3))):
        return None
    else:
        i0 = hi[0]
        i1 = hi[1]
        d0 = xa_air_inst_dsts(i0)
        a0 = xa_air_inst_args(i0)
        d1 = xa_air_inst_dsts(i1)
        a1 = xa_air_inst_args(i1)
        ta = xa_air_term_args(ht)
        tref = nth(1, ta)
        fref = nth(2, ta)
        if (not (al_equal(str(xa_air_inst_op(i0)), "l.val.bits") and
            pairp(d0) and
            (tail(d0) is None) and
            pairp(a0) and
            (tail(a0) is None) and
            al_eq(xa_air_v_op_tag(head(a0)), sym("var")) and
            al_equal(str(xa_air_inst_op(i1)), "l.lt") and
            pairp(d1) and
            (tail(d1) is None) and
            al_num_eq(xa_list_len(a1), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, a1)), xa_air_v_dst_name(head(d0))) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, ta)), xa_air_v_dst_name(head(d1))) and
            al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) and
            (xa_air_v_op_arg2(tref) is None) and
            al_eq(xa_air_v_op_tag(fref), sym("blk-ref")))):
            return None
        else:
            ip = xa_air_v_op_arg1(head(a0))
            ib = xa_air_v_dst_name(head(d0))
            lim = xa_air_v_op_arg1(nth(1, a1))
            pidx = xa_word_ziv_param_idx(xa_air_blk_params(hblk), ip, 0)
            tbid = blkidx.get(xa_air_v_op_arg1(tref))
            if (not (numberp(lim) and
                (not f64p(lim)) and
                (lim >= 8) and
                (lim <= 1152921504606846968) and
                al_num_eq((lim & 7), 0) and
                (pidx >= 0) and
                al_equal(str(xa_air_v_param_type(nth(pidx, xa_air_blk_params(hblk)))), "val") and
                numberp(tbid) and
                (not al_num_eq(tbid, hbid)))):
                return None
            else:
                ch = xa_word_loop_pair_chain(tbid, blocks, blkidx, in_cnt, hnm, None, {}, 8)
                if ((ch is None) or (head(ch) is None)):
                    return None
                else:
                    cids = head(ch)
                    lbid = xa_word_ziv_last(cids)
                    pbid = xa_word_ziv_find_pre(blocks, 0, nb, hnm, lbid, -1)
                    if ((pbid < 0) or (pbid in bm) or (hbid in bm) or (lbid in bm)):
                        return None
                    else:
                        pblk = al_vec_ref(blocks, pbid)
                        pt = xa_air_blk_term(pblk)
                        pargs = xa_air_v_op_arg2(head(xa_air_term_args(pt)))
                        init_op = nth(pidx, pargs)
                        c0 = (
                            fconsts.get(xa_air_v_op_arg1(init_op))
                            if al_eq(xa_air_v_op_tag(init_op), sym("var"))
                            else None
                        )
                        lblk = al_vec_ref(blocks, lbid)
                        lt = xa_air_blk_term(lblk)
                        largs = xa_air_v_op_arg2(head(xa_air_term_args(lt)))
                        next_op = nth(pidx, largs)
                        if (not (numberp(c0) and al_eq(xa_air_v_op_tag(next_op), sym("var")))):
                            return None
                        else:
                            inext = xa_air_v_op_arg1(next_op)
                            sp = xa_word_ziv_split_latch(xa_air_blk_insts(lblk), 0, al_len(xa_air_blk_insts(lblk)), ip, ib, inext, None, None, 0, None, None, None)
                            skip_m = map_put(map_put({}, hbid, True), lbid, True)
                            if ((sp is None) or
                                al_truthy(xa_word_ziv_other_ref_p(blocks, 0, nb, skip_m, nth(3, sp))) or
                                al_truthy(xa_word_ziv_ops_ref_p(xa_air_v_op_arg2(fref), map_put({}, ib, True))) or
                                al_truthy(xa_word_ziv_ops_ref_p(xa_word_ziv_list_set(largs, pidx, [sym("imm-i"), 0], None), nth(3, sp)))):
                                return None
                            else:
                                return xa_word_loop_zero_iv_build(blocks, nb, hbid, pbid, lbid, hblk, pblk, lblk, ip, pidx, c0, lim, d1, i0, i1, ta, tref, fref, pargs, sp, valtbl, blkidx, bm, extra, used)

# Scan blocks `b..nb-1`, shifting eligible pure counted-loop IVs to zero-based `rem = i - L`.
# local
def xa_word_loop_zero_iv_scan(blocks: list[Any], b: int, nb: int, blkidx, valtbl, in_cnt, fconsts, bm, extra, used):
    if (b >= nb):
        return cons(bm, extra)
    else:
        r = xa_word_loop_zero_iv_try(blocks, nb, b, blkidx, valtbl, in_cnt, fconsts, bm, extra, used)
        if (r is None):
            return xa_word_loop_zero_iv_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, fconsts, bm, extra, used)
        else:
            return xa_word_loop_zero_iv_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, in_cnt, fconsts, nth(0, r), nth(1, r), nth(2, r))

# Function-level driver applying zero-based trip-counter IV shifting across `fn`.
# local
def xa_word_loop_zero_iv_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    valtbl = xa_air_fn_valtbl(fn)
    sc = xa_word_l_unroll_scan_lm(blocks, 0, nb, blkidx, {}, map_put({}, 0, 1))
    fc = xa_word_ziv_fix_consts(blocks, 0, nb, {})
    r = xa_word_loop_zero_iv_scan(blocks, 0, nb, blkidx, valtbl, tail(sc), fc, {}, None, {})
    if al_num_eq(al_len(head(r)), 0):
        return fn
    else:
        bl0 = xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None)
        bl1 = (
            bl0
            if (tail(r) is None)
            else xa_air_list_to_vec(xa_append_fast(xa_word_ziv_v2l(bl0, 0, al_len(bl0), None), reverse(tail(r))))
        )
        return xa_air_opt_rebuild_fn(fn, bl1)

# Public post-loop-pass cleanup driver called at the end of `xa-air-opt-loop-fn`, verified by `xa-air-opt-loop-fn-ok-p`.
def xa_word_loop_post_opt(fn):
    out = xa_word_loop_zero_iv_fn(xa_word_loop_remat_iv_fn(xa_air_opt_licm_fn(xa_word_loop_pair_add_k_fn(xa_word_loop_post_iter(fn, 4)))))
    if al_truthy(xa_air_opt_loop_fn_ok_p(out)):
        return out
    else:
        return fn

# Helper for `xa-word-loop-post-selftest`: parse one single-function AIR-L module, run `fn-op`, and return printed IR.
# local
def xa_word_loop_st_run(src, use_bce):
    pr = xa_air_parse_str(src)
    if (not al_truthy(head(pr))):
        return ""
    else:
        fn0 = head(xa_air_mod_funcs(tail(pr)))
        out = (xa_word_l_bce_sar_fn(fn0) if al_truthy(use_bce) else xa_word_loop_post_opt(fn0))
        return xa_air_print_fn(out)

# Soundness self-test for zero-IV, unroll/BCE sar folding (`in-cnt[0] = 1`, `seen-fix`, `largs` ban) and `mv-exact`.
def xa_word_loop_post_selftest():
    z1 = xa_word_loop_st_run("(air-module m (func f ((i val (fix)) (m i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((i val (fix)) (m i64)) (= (ib i64) (l.val.bits i)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (m2 i64) (l.add m (i 1))) (jump entry inext m2))\n                  (block done () (= (c2 b1) (l.eq m (i 0))) (br c2 pre retblk))\n                  (block pre () (= (z val) (h.const (i 0)) (facts fix)) (jump entry z (i 1)))\n                  (block retblk () (ret m))))", None)
    z2 = xa_word_loop_st_run("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t)) (jump hdr inext ib2))\n                  (block done () (ret k))))", None)
    z3 = xa_word_loop_st_run("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (= (c1 val) (h.const (i 10)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (jump hdr c1 ib2))\n                  (block done () (ret k))))", None)
    zp = xa_word_loop_st_run("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 1)))\n                  (block hdr ((ip val (fix)) (acc i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (acc2 i64) (l.add acc (i 13))) (jump hdr inext acc2))\n                  (block done () (ret acc))))", None)
    u1 = xa_word_loop_st_run("(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (lv i64) (l.sub lim (i 16))) (= (c b1) (l.lt x lv)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (= (g b1) (l.lt lv lim)) (br g (entry lim d) (done2 d)))\n                  (block done () (ret (i 0))) (block done2 ((r i64)) (ret r))))", None)
    b1 = xa_word_loop_st_run("(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (c b1) (l.lt x lim)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (jump entry lim d))\n                  (block done () (= (lc i64) (l.add lim (i 16))) (= (g b1) (l.gt lc lim)) (br g (entry lim x) retblk))\n                  (block retblk () (ret x))))", True)
    mp = xa_air_parse_str("(air-module m\n                  (func g ((x val)) -> (val val) (attrs noinline (effects div))\n                    (block entry ((x val)) (= (c val) (h.const (i 1))) (ret x c)))\n                  (func mid ((x val)) -> (val val) (attrs (effects div))\n                    (block entry ((x val)) (= (k b1) (h.null? x)) (br k fast slow))\n                    (block fast () (= (c val) (h.const (i 2))) (ret x c))\n                    (block slow () (tailcall (sym g) x)))\n                  (func top ((x val)) -> (val) (attrs (effects div))\n                    (block entry ((x val)) (= ((a val) (b val)) (call (sym mid) x) (attr mv-exact t)) (ret b))))")
    mo = (xa_air_opt_h_mod(tail(mp)) if al_truthy(head(mp)) else cons(None, None))
    mt = (xa_air_print_fn(nth(2, xa_air_mod_funcs(tail(mo)))) if al_truthy(head(mo)) else "")
    return (
        al_bool((string_find(z1, "(l.lt ib (i 80))", 0) >= 0)) and
        (
            al_bool((string_find(z2, "(l.lt ib (i 80))", 0) >= 0)) and
            (
                al_bool((string_find(z3, "(l.lt ib (i 80))", 0) >= 0)) and
                (
                    al_bool((string_find(zp, "(l.lt ib (i 0))", 0) >= 0)) and
                    (
                        al_bool((string_find(u1, "(l.sar x16 (i 3))", 0) >= 0)) and
                        (
                            al_bool((string_find(b1, "(l.sar x16 (i 3))", 0) >= 0)) and
                            (
                                al_bool((string_find(mt, "(call (sym g)", 0) >= 0)) and
                                al_bool((string_find(mt, "(attr mv-exact t)", 0) >= 0))
                            )
                        )
                    )
                )
            )
        )
    )

# True when a static `f64` data payload represents exact IEEE-754 `+0.0` (never `-0.0` or non-zero).
# local
def xa_air_opt_h_f64_pos_zero_p(payload):
    if f64p(payload):
        return (al_bool(al_num_eq(payload, 0.0)) and al_equal(f64_to_str(payload), "0.0"))
    elif stringp(payload):
        return (al_equal(payload, "0.0") or (al_equal(payload, "0") or al_equal(payload, "+0.0")))
    else:
        return None

# Records extra static-data metadata (`literal-vecs` and exact `+0.0` `f64-zeros`) into `data-kinds`.
# local
def xa_air_opt_h_dk_extra(next, acc, name, kind, payload):
    if (al_equal(kind, "vec") and vecp(payload)):
        old = acc.get(sym("literal-vecs"))
        return map_put(next, sym("literal-vecs"), map_put(({} if (old is None) else old), name, payload))
    elif (al_equal(kind, "f64") and al_truthy(xa_air_opt_h_f64_pos_zero_p(payload))):
        old = acc.get(sym("f64-zeros"))
        return map_put(next, sym("f64-zeros"), map_put(({} if (old is None) else old), name, True))
    else:
        return next

# Indexes static data kinds for cloning, boxed literal payloads, `+0.0` labels, and symbol escapes (`'data-esc`).
def xa_air_opt_h_inline_build_data_kinds(data_list, acc):
    if (data_list is None):
        return acc
    else:
        d = head(data_list)
        name = str(nth(0, d))
        kind = str(nth(1, d))
        payload = nth(2, d)
        acc0 = (
            map_put(acc, sym("data-esc"), xa_air_ipa2_scan_data(data_list, {}))
            if (acc.get(sym("data-esc")) is None)
            else acc
        )
        next = map_put(acc0, name, kind)
        return xa_air_opt_h_inline_build_data_kinds(tail(data_list), xa_air_opt_h_dk_extra(next, acc0, name, kind, payload))

# Stamps `(attr f64-zero t)` onto `(h.const (data lbl))` instructions whose label is in `f0m`.
# local
def xa_air_opt_h_stamp_f0_insts(insts: list[Any], i: int, n: int, f0m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        hit = (
            al_equal(opstr, "h.const") and
            (
                pairp(args) and
                (
                    al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) and
                    (
                        al_bool((str(xa_air_v_op_arg1(head(args))) in f0m)) and
                        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "f64-zero"))))
                    )
                )
            )
        )
        ins1 = (
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                args,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                cons(["f64-zero", True], attrs)
            )
            if al_truthy(hit)
            else ins
        )
        nacc = (cons(ins1, acc) if al_truthy(chg) else (cons(ins1, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(hit) else None))
        return xa_air_opt_h_stamp_f0_insts(insts, al_wrap((i + 1)), n, f0m, nacc, (chg if al_truthy(chg) else hit))

# Applies `xa-air-opt-h-stamp-f0-insts` across blocks `b..nb-1`, returning `(blocks . changed)`.
# local
def xa_air_opt_h_stamp_f0_blks(blocks: list[Any], b: int, nb: int, f0m, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_opt_h_stamp_f0_insts(insts, 0, al_len(insts), f0m, None, None)
        nblk = (
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(tail(r))
            else blk
        )
        return xa_air_opt_h_stamp_f0_blks(blocks, al_wrap((b + 1)), nb, f0m, cons(nblk, acc), (chg if al_truthy(chg) else tail(r)))

# Stamps verified `+0.0` data attributes on `loop-opt` functions for branchless `fabs` shadow-box soundness.
# local
def xa_air_opt_h_stamp_f0_fns(funcs, orig, f0m, acc, chg):
    if (funcs is None):
        if al_truthy(chg):
            return reverse(acc)
        else:
            return orig
    else:
        fn = head(funcs)
        ok = (
            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "h-final"))))
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))
            else None
        )
        r = (
            xa_air_opt_h_stamp_f0_blks(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)), f0m, None, None)
            if al_truthy(ok)
            else None
        )
        fchg = (tail(r) if (not (r is None)) else None)
        nfn = (xa_air_opt_rebuild_fn_bi(fn, head(r), xa_air_fn_blkidx(fn)) if al_truthy(fchg) else fn)
        return xa_air_opt_h_stamp_f0_fns(tail(funcs), orig, f0m, cons(nfn, acc), (chg if al_truthy(chg) else fchg))

# Runs `-O2` multi-value return-slot fact stamping and exact `+0.0` `f64` data tagging with zero `-O1` allocation.
def xa_air_opt_h_mv_stamp_fns_dk(funcs, data_kinds):
    if (not al_truthy(xa_air_opt_par_any_loop_opt_p(funcs))):
        return funcs
    else:
        f1 = xa_air_opt_h_mv_stamp_fns(funcs)
        f0m = (data_kinds.get(sym("f64-zeros")) if mapp(data_kinds) else None)
        if ((f0m is None) or al_num_eq(al_len(f0m), 0)):
            return f1
        else:
            return xa_air_opt_h_stamp_f0_fns(f1, f1, f0m, None, None)

# ---------------------------------------------------------------------------- Bit-Exact `(l.sar x (i 3))`.
def xa_air_s3_inst_uw(op, as_, uw_m, valtbl) -> int:
    if (al_equal(op, "l.ctz") or al_equal(op, "l.clz") or al_equal(op, "l.popcnt")):
        return 7
    elif (al_equal(op, "l.zext") and
        pairp(as_) and
        pairp(tail(as_)) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        st = xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), valtbl)
        if al_truthy(xa_air_v_type_is_p(st, "i8")):
            return 8
        elif al_truthy(xa_air_v_type_is_p(st, "i16")):
            return 16
        elif al_truthy(xa_air_v_type_is_p(st, "i32")):
            return 32
        else:
            return 64
    elif (al_equal(op, "l.shr") and
        pairp(as_) and
        pairp(tail(as_)) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
        k = xa_air_v_op_arg1(nth(1, as_))
        if (al_truthy(xa_air_s3_fixnum_p(k)) and (k >= 1) and (k <= 63)):
            return al_wrap((64 - k))
        else:
            return 64
    elif (al_equal(op, "l.and") and
        pairp(as_) and
        pairp(tail(as_)) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
        m = xa_air_v_op_arg1(nth(1, as_))
        if ((not numberp(m)) or f64p(m) or (m < 0)):
            return 64
        elif (m <= 255):
            return 8
        elif (m <= 65535):
            return 16
        elif (m <= 4294967295):
            return 32
        elif (m <= 1152921504606846975):
            return 60
        else:
            return 64
    elif ((al_equal(op, "l.or") or al_equal(op, "l.xor")) and
        pairp(as_) and
        pairp(tail(as_)) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        u0 = uw_m.get(xa_air_v_op_arg1(nth(0, as_)))
        u1 = uw_m.get(xa_air_v_op_arg1(nth(1, as_)))
        w0 = (u0 if ((not (u0 is None)) and (u0 >= 0) and (u0 <= 64)) else 64)
        w1 = (u1 if ((not (u1 is None)) and (u1 >= 0) and (u1 <= 64)) else 64)
        if (w0 > w1):
            return w0
        else:
            return w1
    elif (al_equal(op, "l.shl") and
        pairp(as_) and
        pairp(tail(as_)) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
        k = xa_air_v_op_arg1(nth(1, as_))
        u0 = uw_m.get(xa_air_v_op_arg1(nth(0, as_)))
        w0 = (u0 if ((not (u0 is None)) and (u0 >= 0) and (u0 <= 64)) else 64)
        if (al_truthy(xa_air_s3_fixnum_p(k)) and (k >= 0) and (k <= 63) and (al_wrap((w0 + k)) < 64)):
            return al_wrap((w0 + k))
        else:
            return 64
    else:
        return 64

# True when `(l.sar (l.shl v (i 3)) (i 3)) === v` for all values of `v` (signed or unsigned <= 60 bits).
def xa_air_s3_fits60_p(v, def_m, uw_m, valtbl):
    u = uw_m.get(v)
    return (
        True
        if ((not (u is None)) and (u >= 0) and (u <= 60))
        else (
            lambda ins:
                (
                    None
                    if (ins is None)
                    else (
                        lambda op, as_:
                            al_or(
                                (
                                    (
                                        (
                                            (
                                                (
                                                    lambda st:
                                                        al_or(
                                                            xa_air_v_type_is_p(st, "i32"),
                                                            lambda: al_or(xa_air_v_type_is_p(st, "i16"), lambda: xa_air_v_type_is_p(st, "i8"))
                                                        )
                                                )(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), valtbl))
                                                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                                                else None
                                            )
                                            if pairp(tail(as_))
                                            else None
                                        )
                                        if pairp(as_)
                                        else None
                                    )
                                    if al_equal(op, "l.sext")
                                    else None
                                ),
                                lambda: (
                                    (
                                        (
                                            (
                                                (
                                                    lambda k:
                                                        ((al_bool((k >= 3)) and al_bool((k <= 63))) if al_truthy(xa_air_s3_fixnum_p(k)) else None)
                                                )(xa_air_v_op_arg1(nth(1, as_)))
                                                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))
                                                else None
                                            )
                                            if pairp(tail(as_))
                                            else None
                                        )
                                        if pairp(as_)
                                        else None
                                    )
                                    if al_equal(op, "l.sar")
                                    else None
                                )
                            )
                    )(str(xa_air_inst_op(ins)), xa_air_inst_args(ins))
                )
        )(def_m.get(v))
    )

# Rewrite `(l.sar v (i 3))` in one block using intra-block `def-m`/`uw-m`.
def xa_air_s3_try_rw(v, def_m, uw_m, valtbl):
    ins = def_m.get(v)
    if (ins is None):
        return None
    else:
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.shl") and
            pairp(as_) and
            pairp(tail(as_)) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
            x = xa_air_v_op_arg1(nth(0, as_))
            k = xa_air_v_op_arg1(nth(1, as_))
            ux = uw_m.get(x)
            wx = (ux if ((not (ux is None)) and (ux >= 0) and (ux <= 64)) else 64)
            if (al_equal(k, 3) and al_truthy(xa_air_s3_fits60_p(x, def_m, uw_m, valtbl))):
                return [sym("copy"), x]
            elif (al_truthy(xa_air_s3_fixnum_p(k)) and (k > 3) and (k <= 60) and (al_wrap((wx + k)) <= 63)):
                return [sym("shl"), x, al_wrap((k - 3))]
            else:
                return None
        else:
            return None

# local
def xa_air_s3_rw_insts(insts: list[Any], i: int, n: int, def_m, uw_m, valtbl, pfx, sub_m, taken, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg, taken, sub_m]
    else:
        orig = al_vec_ref(insts, i)
        ins = (
            orig
            if al_num_eq(al_len(sub_m), 0)
            else xa_air_mk_inst(
                xa_air_inst_dsts(orig),
                xa_air_inst_op(orig),
                xa_air_opt_subst_ops(xa_air_inst_args(orig), sub_m, None),
                xa_air_inst_facts(orig),
                xa_air_inst_src(orig),
                xa_air_inst_attrs(orig)
            )
        )
        sub_c = (chg if al_truthy(chg) else al_bool((not al_eq(orig, ins))))
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (
            pairp(ds) and
            (al_bool((tail(ds) is None)) and al_equal(str(xa_air_v_dst_type(head(ds))), "i64"))
        )
        d0 = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        is_sar3 = (
            (
                al_equal(op, "l.sar") and
                (
                    pairp(as_) and
                    (
                        pairp(tail(as_)) and
                        (
                            al_bool((tail(tail(as_)) is None)) and
                            (
                                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                    al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(one)
            else None
        )
        r0 = (xa_air_s3_try_op(nth(0, as_), def_m, uw_m, valtbl, 2) if al_truthy(is_sar3) else None)
        base_acc = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
        cr = (
            None
            if (not (r0 is None))
            else xa_air_s3_try_cmp(
                ins,
                op,
                ds,
                as_,
                def_m,
                uw_m,
                valtbl,
                (pfx + number_to_string(i)),
                taken,
                base_acc
            )
        )
        if ((not (r0 is None)) and al_eq(head(r0), sym("copy"))):
            xn = nth(1, r0)
            nins = xa_air_mk_inst(
                ds,
                "l.add",
                [[sym("var"), xn], [sym("imm-i"), 0]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            ux = uw_m.get(xn)
            return xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, map_put(def_m, d0, nins), (uw_m if (ux is None) else map_put(uw_m, d0, ux)), valtbl, pfx, map_put(sub_m, d0, [sym("var"), xn]), taken, cons(nins, base_acc), True)
        elif ((not (r0 is None)) and al_eq(head(r0), sym("shl"))):
            nins = xa_air_mk_inst(
                ds,
                "l.shl",
                [[sym("var"), nth(1, r0)], [sym("imm-i"), nth(2, r0)]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            nw = xa_air_s3_inst_uw("l.shl", xa_air_inst_args(nins), uw_m, valtbl)
            return xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, map_put(def_m, d0, nins), (map_put(uw_m, d0, nw) if (nw < 64) else uw_m), valtbl, pfx, sub_m, taken, cons(nins, base_acc), True)
        elif ((not (r0 is None)) and al_eq(head(r0), sym("bw"))):
            ipfx = (pfx + number_to_string(i))
            ea = xa_air_s3_emit_r(nth(2, r0), (ipfx + "a"), valtbl, taken, base_acc)
            eb = xa_air_s3_emit_r(nth(3, r0), (ipfx + "b"), valtbl, nth(2, ea), nth(1, ea))
            nins = xa_air_mk_inst(
                ds,
                nth(1, r0),
                [nth(0, ea), nth(0, eb)],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, map_put(def_m, d0, nins), uw_m, valtbl, pfx, sub_m, nth(2, eb), cons(nins, nth(1, eb)), True)
        elif (not (cr is None)):
            return xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, def_m, uw_m, valtbl, pfx, sub_m, nth(1, cr), nth(0, cr), True)
        else:
            return xa_air_s3_rw_insts(insts, al_wrap((i + 1)), n, def_m, uw_m, valtbl, pfx, sub_m, taken, (cons(ins, acc) if al_truthy(chg) else (cons(ins, base_acc) if al_truthy(sub_c) else None)), sub_c)

# local
def xa_air_s3_rw_blks(blocks: list[Any], b: int, nb: int, def_m, uw_m, valtbl, taken, sub_m, acc, chg):
    if (b >= nb):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg, sub_m]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_s3_rw_insts(insts, 0, al_len(insts), def_m, uw_m, valtbl, ("_s3_" + number_to_string(b) + "_"), sub_m, taken, None, None)
        tm0 = xa_air_blk_term(blk)
        sm1 = nth(3, r)
        tm1 = (
            tm0
            if ((tm0 is None) or al_num_eq(al_len(sm1), 0))
            else xa_air_mk_term(
                xa_air_term_op(tm0),
                xa_air_opt_subst_ops(xa_air_term_args(tm0), sm1, None),
                xa_air_term_src(tm0),
                xa_air_term_attrs(tm0)
            )
        )
        bchg = al_or(nth(1, r), lambda: al_bool((not al_eq(tm0, tm1))))
        nblk = (
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                tm1,
                xa_air_blk_attrs(blk)
            )
            if al_truthy(bchg)
            else blk
        )
        return xa_air_s3_rw_blks(blocks, al_wrap((b + 1)), nb, def_m, uw_m, valtbl, nth(2, r), sm1, cons(nblk, acc), (chg if al_truthy(chg) else bchg))

# Public entry: Bit-exact cross-block `(l.sar x 3)` / `l.cmp (l.shl x 3)` cancel + BCE pair merge + raw IV unbox.
def xa_air_opt_sar3_cancel_fn(fn0):
    fn = xa_air_opt_unbox_sar_fn(xa_air_opt_bce_pair_fn(fn0))
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        vt = xa_air_fn_valtbl(fn)
        def_m = xa_air_s3_collect_defs(blocks, 0, nb, {})
        uw_m = xa_air_s3_prop_uw(blocks, 3, {}, vt)
        r = xa_air_s3_rw_blks(blocks, 0, nb, def_m, uw_m, vt, {}, {}, None, None)
        if (not al_truthy(nth(1, r))):
            return fn
        else:
            blks1 = nth(0, r)
            sm = nth(2, r)
            blks2 = (blks1 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None))
            return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, blks2, xa_air_fn_blkidx(fn)))

# Match an `i32` min/max `l.select` node (`tag-p = nil`, untagged `i64`), returning `('mm vop A B)` or nil.
def xa_air_opt_lv_mmt_i32_sel(b, d: int, lp, iv, fx):
    sa = (
        xa_air_opt_loop_def_args(b, fx)
        if ((d > 0) and al_equal(xa_air_opt_loop_def_op(b, fx), "l.select"))
        else None
    )
    cm = (xa_air_opt_lv_mmt_cmp(nth(0, sa), fx) if al_num_eq(xa_list_len(sa), 3) else None)
    c0 = (None if (cm is None) else nth(1, cm))
    c1 = (None if (cm is None) else nth(2, cm))
    ta = (None if (cm is None) else nth(1, sa))
    fa = (None if (cm is None) else nth(2, sa))
    ct = (None if (cm is None) else (c0 if al_truthy(xa_air_opt_lv_mmt_sel_same_p(ta, c0, lp, fx)) else (c1 if al_truthy(xa_air_opt_lv_mmt_sel_same_p(ta, c1, lp, fx)) else None)))
    cf = (None if (ct is None) else (c0 if al_truthy(xa_air_opt_lv_mmt_sel_same_p(fa, c0, lp, fx)) else (c1 if al_truthy(xa_air_opt_lv_mmt_sel_same_p(fa, c1, lp, fx)) else None)))
    dir = (
        None
        if ((cf is None) or al_equal(ct, cf))
        else xa_air_opt_lv_mm_dir(nth(0, cm), c0, c1, ct, cf, True)
    )
    na = (None if (dir is None) else xa_air_opt_lv_mmt_i32(ta, al_wrap((d - 1)), None, lp, iv, fx))
    nb = (None if (na is None) else xa_air_opt_lv_mmt_i32(fa, al_wrap((d - 1)), None, lp, iv, fx))
    if (nb is None):
        return None
    else:
        return [sym("mm"), head(dir), na, nb]

# `('mm vop A B)` of an `i32` diamond dm (children resolved by xa-air-opt-lv-mmt-i32 at depth d - 1), or nil.
def xa_air_opt_lv_mmt_i32_dm(dm, d: int, lp, iv, fx):
    ct = xa_air_opt_lv_mmt_corr(nth(3, dm), nth(1, dm), nth(2, dm), fx)
    cf = xa_air_opt_lv_mmt_corr(nth(4, dm), nth(1, dm), nth(2, dm), fx)
    dir = (
        None
        if ((ct is None) or (cf is None) or al_equal(ct, cf))
        else xa_air_opt_lv_mm_dir(nth(0, dm), nth(1, dm), nth(2, dm), ct, cf, True)
    )
    na = (None if (dir is None) else xa_air_opt_lv_mmt_i32(ct, al_wrap((d - 1)), True, lp, iv, fx))
    nb = (None if (na is None) else xa_air_opt_lv_mmt_i32(cf, al_wrap((d - 1)), True, lp, iv, fx))
    if (nb is None):
        return None
    else:
        return [sym("mm"), head(dir), na, nb]

# True when `bid` is a 3-inst `f64` rebox block of `anm` jumping to `jnm` with the fresh box, or returning it if `jnm` nil.
# local
def xa_air_opt_lv_mv_box_blk_p(bid, anm, jnm, blocks):
    blk = (al_vec_ref(blocks, bid) if numberp(bid) else None)
    ins = (None if (blk is None) else xa_air_blk_insts(blk))
    term = (None if (blk is None) else xa_air_blk_term(blk))
    p = (
        [sym("var"), nth(0, head(xa_air_inst_dsts(ins[0])))]
        if ((not (ins is None)) and al_num_eq(al_len(ins), 3))
        else None
    )
    sa = (None if (p is None) else xa_air_inst_args(ins[1]))
    bx = (None if (p is None) else [sym("var"), nth(0, head(xa_air_inst_dsts(ins[2])))])
    top = ("" if (term is None) else xa_air_opt_licm_opstr(xa_air_term_op(term)))
    tas = (None if (term is None) else xa_air_term_args(term))
    return (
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
                                                    (
                                                        (
                                                            (al_equal(top, "ret") and al_equal(tas, [bx]))
                                                            if (jnm is None)
                                                            else (
                                                                (
                                                                    (
                                                                        (al_equal(nth(1, head(tas)), jnm) and al_equal(nth(2, head(tas)), [bx]))
                                                                        if al_truthy(xa_air_opt_loop_ref_p(head(tas)))
                                                                        else None
                                                                    )
                                                                    if al_num_eq(xa_list_len(tas), 1)
                                                                    else None
                                                                )
                                                                if al_equal(top, "jump")
                                                                else None
                                                            )
                                                        )
                                                        if al_equal(xa_air_inst_args(ins[2]), [p, [sym("imm-i"), 5]])
                                                        else None
                                                    )
                                                    if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[2])), "l.tag")
                                                    else None
                                                )
                                                if al_equal(nth(3, sa), [sym("var"), anm])
                                                else None
                                            )
                                            if al_equal(xa_air_opt_loop_imm(nth(2, sa)), 8)
                                            else None
                                        )
                                        if al_equal(nth(1, sa), p)
                                        else None
                                    )
                                    if al_equal(str(nth(1, nth(0, sa))), "f64")
                                    else None
                                )
                                if pairp(nth(0, sa))
                                else None
                            )
                            if al_num_eq(xa_list_len(sa), 4)
                            else None
                        )
                        if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[1])), "l.store")
                        else None
                    )
                    if al_equal(xa_air_inst_args(ins[0]), [[sym("imm-i"), 16], [sym("imm-i"), 4312]])
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[0])), "l.alloc")
                else None
            )
            if (xa_air_blk_params(blk) is None)
            else None
        )
        if (not (p is None))
        else None
    )

# Walk a `raw-mv` exit chain from block `bid` collecting `(c-name . u-name)` pairs into `acc` (depth <= 6); else nil.
# local
def xa_air_opt_lv_mv_exit_walk(bid, blocks, blkidx, hps, d: int, acc):
    blk = (al_vec_ref(blocks, bid) if (numberp(bid) and (d <= 6)) else None)
    ins = (None if (blk is None) else xa_air_blk_insts(blk))
    term = (None if (blk is None) else xa_air_blk_term(blk))
    top = ("" if (term is None) else xa_air_opt_licm_opstr(xa_air_term_op(term)))
    ta = (None if (term is None) else xa_air_term_args(term))
    if (blk is None):
        return None
    elif (al_num_eq(al_len(ins), 0) and al_equal(top, "ret")):
        return acc
    elif (al_num_eq(al_len(ins), 2) and
        al_equal(top, "br") and
        al_num_eq(xa_list_len(ta), 3) and
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[0])), "l.val.bits") and
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[1])), "l.eq") and
        al_truthy(xa_air_opt_licm_var_p(head(xa_air_inst_args(ins[0])))) and
        al_equal(xa_air_inst_args(ins[1]), [[sym("var"), nth(0, head(xa_air_inst_dsts(ins[0])))], [sym("imm-i"), 7]]) and
        al_equal(nth(0, ta), [sym("var"), nth(0, head(xa_air_inst_dsts(ins[1])))]) and
        al_truthy(xa_air_opt_loop_ref_p(nth(1, ta))) and
        al_truthy(xa_air_opt_loop_ref_p(nth(2, ta))) and
        (nth(2, nth(1, ta)) is None)):
        cnm = nth(1, head(xa_air_inst_args(ins[0])))
        bbid = blkidx.get(nth(1, nth(1, ta)))
        jnm = nth(1, nth(2, ta))
        jbid = blkidx.get(jnm)
        jargs = nth(2, nth(2, ta))
        bblk = (al_vec_ref(blocks, bbid) if numberp(bbid) else None)
        bins = (None if (bblk is None) else xa_air_blk_insts(bblk))
        uop = (
            nth(3, xa_air_inst_args(bins[1]))
            if ((not (bins is None)) and al_num_eq(al_len(bins), 3))
            else None
        )
        unm = (nth(1, uop) if al_truthy(xa_air_opt_licm_var_p(uop)) else None)
        if ((unm is None) or (not numberp(jbid))):
            return None
        elif (al_equal(jargs, [[sym("var"), cnm]]) and
            al_num_eq(xa_list_len(xa_air_blk_params(al_vec_ref(blocks, jbid))), 1) and
            al_truthy(xa_air_opt_lv_mv_box_blk_p(bbid, unm, jnm, blocks))):
            return xa_air_opt_lv_mv_exit_walk(jbid, blocks, blkidx, hps, al_wrap((d + 1)), cons(cons(cnm, unm), acc))
        elif ((jargs is None) and
            al_truthy(xa_air_opt_lv_ret_blk_p(jbid, [sym("var"), cnm], blocks)) and
            al_truthy(xa_air_opt_lv_mv_box_blk_p(bbid, unm, None, blocks))):
            return cons(cons(cnm, unm), acc)
        else:
            return None
    else:
        return None

# Count operand occurrences of `cv` across blocks OUTSIDE `body` set.
# local
def xa_air_opt_lv_out_uses(blocks, b: int, nb: int, body, cv, acc: int):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        return xa_air_opt_lv_out_uses(blocks, al_wrap((b + 1)), nb, body, cv, (
            acc
            if (b in body)
            else xa_air_opt_lv_term_uses(
                (None if (term is None) else xa_air_term_args(term)),
                cv,
                xa_air_opt_lv_inst_uses(insts, 0, al_len(insts), cv, acc)
            )
        ))

# Validate `(cnm . unm)` pairs from exit walk against header params and preheader entry: map `cidx -> uidx`.
# local
def xa_air_opt_lv_mv_cache_val(prs, hps, lp, iv, fx, m):
    if (prs is None):
        return m
    else:
        cnm = head(head(prs))
        unm = tail(head(prs))
        cidx = xa_air_opt_loop_param_idx(hps, cnm, 0)
        uidx = xa_air_opt_loop_param_idx(hps, unm, 0)
        blocks = fx[0]
        nb = al_len(blocks)
        pc = (nth(cidx, lp[7]) if (cidx >= 0) else None)
        pu = (nth(uidx, lp[7]) if (uidx >= 0) else None)
        la = (None if (pu is None) else xa_air_opt_loop_def_args(pu, fx))
        pre_ok = (
            True
            if (al_equal(xa_air_opt_loop_def_op(pc, fx), "h.const") and
                al_equal(xa_air_opt_loop_def_args(pc, fx), [[sym("imm-nil")]]))
            else (
                (
                    al_equal(xa_air_opt_loop_def_op(pu, fx), "l.load") and
                    (
                        al_bool(al_num_eq(xa_list_len(la), 3)) and
                        (
                            pairp(nth(0, la)) and
                            (
                                al_equal(str(nth(1, nth(0, la))), "f64") and
                                (al_equal(nth(1, la), pc) and al_equal(xa_air_opt_loop_imm(nth(2, la)), 3))
                            )
                        )
                    )
                )
                if al_truthy(xa_air_opt_licm_var_p(pc))
                else None
            )
        )
        iv_idx = (-1 if (iv is None) else iv[0])
        out_u = (
            xa_air_opt_lv_out_uses(blocks, 0, nb, lp[1], [sym("var"), cnm], 0)
            if ((cidx >= 0) and
                (uidx >= 0) and
                (not al_num_eq(cidx, iv_idx)) and
                (not al_num_eq(uidx, iv_idx)) and
                al_equal(nth(1, nth(cidx, hps)), "val") and
                al_equal(nth(1, nth(uidx, hps)), "f64") and
                al_truthy(pre_ok))
            else -1
        )
        return xa_air_opt_lv_mv_cache_val(tail(prs), hps, lp, iv, fx, (map_put(m, cidx, uidx) if al_num_eq(out_u, 2) else m))

# Extract the exit `blk-ref` of header `H` (from `iv` if given, else the `br` arm outside `lp`'s body set).
# local
def xa_air_opt_lv_mv_eref(lp, iv, fx):
    if (not (iv is None)):
        return iv[7]
    else:
        tm = xa_air_blk_term(al_vec_ref(fx[0], lp[0]))
        ta = (
            xa_air_term_args(tm)
            if ((not (tm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"))
            else None
        )
        r1 = (nth(1, ta) if al_num_eq(xa_list_len(ta), 3) else None)
        r2 = (nth(2, ta) if al_num_eq(xa_list_len(ta), 3) else None)
        b1 = (fx[1].get(nth(1, r1)) if al_truthy(xa_air_opt_loop_ref_p(r1)) else None)
        b2 = (fx[1].get(nth(1, r2)) if al_truthy(xa_air_opt_loop_ref_p(r2)) else None)
        if (numberp(b1) and (not (b1 in lp[1]))):
            return r1
        elif (numberp(b2) and (not (b2 in lp[1]))):
            return r2
        else:
            return None

# Proven lazy-rebox `f64` cache map `cidx -> uidx` of loop `lp` (supports 1..6 `(values f64 ...)` exit chains).
def xa_air_opt_lv_mv_cache_map(lp, iv, fx):
    eref = xa_air_opt_lv_mv_eref(lp, iv, fx)
    eb = (fx[1].get(nth(1, eref)) if ((not (eref is None)) and (nth(2, eref) is None)) else None)
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    eblk = (al_vec_ref(fx[0], eb) if numberp(eb) else None)
    prs = (
        xa_air_opt_lv_mv_exit_walk(eb, fx[0], fx[1], hps, 0, None)
        if ((not (eblk is None)) and (xa_air_blk_params(eblk) is None))
        else None
    )
    return xa_air_opt_lv_mv_cache_val(prs, hps, lp, iv, fx, {})

# True when every attr in `ats` is an `alloc-batch-*` hint safe to strip when a batch member is deleted.
# local
def xa_air_opt_lv_alloc_attrs_ok_p(ats):
    if (ats is None):
        return True
    elif (pairp(head(ats)) and
        al_truthy((
            lambda k:
                (al_equal(k, "alloc-batch-total") or al_equal(k, "alloc-batch-member"))
        )(str(head(head(ats)))))):
        return xa_air_opt_lv_alloc_attrs_ok_p(tail(ats))
    else:
        return None

# Strip `alloc-batch-*` attrs from `ats` so surviving `l.alloc`s in the block keep standalone heap-limit checks.
# local
def xa_air_opt_lv_strip_batch(ats, acc):
    if (ats is None):
        return reverse(acc)
    elif (pairp(head(ats)) and
        al_truthy((
            lambda k:
                (al_equal(k, "alloc-batch-total") or al_equal(k, "alloc-batch-member"))
        )(str(head(head(ats)))))):
        return xa_air_opt_lv_strip_batch(tail(ats), acc)
    else:
        return xa_air_opt_lv_strip_batch(tail(ats), cons(head(ats), acc))

# Match a fresh 16-byte `f64` box `(alloc 16 4312; store f64 +8 fv; tag 5)` defining `rnm`: `(list pnm fv bid)` or nil.
# local
def xa_air_opt_lv_box_triple(rnm, lp, fx):
    blocks = fx[0]
    nb = al_len(blocks)
    tins = xa_air_opt_loop_def(rnm, fx)
    ta = (
        xa_air_inst_args(tins)
        if ((not (tins is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tins)), "l.tag"))
        else None
    )
    pnm = (
        nth(1, nth(0, ta))
        if (al_num_eq(xa_list_len(ta), 2) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, ta))) and
            al_equal(xa_air_opt_loop_imm(nth(1, ta)), 5))
        else None
    )
    ains = (None if (pnm is None) else xa_air_opt_loop_def(pnm, fx))
    asite = (None if (pnm is None) else xa_air_opt_licm_site(pnm, fx[2], blocks))
    tsite = (None if (pnm is None) else xa_air_opt_licm_site(rnm, fx[2], blocks))
    if (not ((not (ains is None)) and
        pairp(asite) and
        pairp(tsite) and
        al_num_eq(nth(0, asite), nth(0, tsite)) and
        (nth(0, asite) in lp[1]) and
        al_truthy(xa_air_opt_lv_alloc_attrs_ok_p(xa_air_inst_attrs(ains))) and
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ains)), "l.alloc") and
        al_equal(xa_air_inst_args(ains), [[sym("imm-i"), 16], [sym("imm-i"), 4312]]) and
        al_num_eq(xa_air_opt_lv_var_uses(blocks, 0, nb, [sym("var"), pnm], 0), 2))):
        return None
    else:
        fv = xa_air_opt_lv_box_find_st(xa_air_blk_insts(al_vec_ref(blocks, nth(0, asite))), 0, pnm)
        if (fv is None):
            return None
        else:
            return [pnm, fv, nth(0, asite)]

# Find `(l.store (type f64) (var pnm) (i 8) fv)` in `insts[i..)` returning `fv` (var of type `f64`), else nil.
# local
def xa_air_opt_lv_box_find_st(insts, i: int, pnm):
    if (i >= al_len(insts)):
        return None
    else:
        ins = al_vec_ref(insts, i)
        sa = xa_air_inst_args(ins)
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.store") and
            al_num_eq(xa_list_len(sa), 4) and
            pairp(nth(0, sa)) and
            al_equal(str(nth(1, nth(0, sa))), "f64") and
            al_equal(nth(1, sa), [sym("var"), pnm]) and
            al_equal(xa_air_opt_loop_imm(nth(2, sa)), 8) and
            al_truthy(xa_air_opt_licm_var_p(nth(3, sa)))):
            return nth(3, sa)
        else:
            return xa_air_opt_lv_box_find_st(insts, al_wrap((i + 1)), pnm)

# True when no instruction or block param in `blocks[b..nb)` holds a fact naming any var in `drop-m`.
# local
def xa_air_opt_lv_facts_clean_p(blocks, b: int, nb: int, drop_m):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        return (
            (
                xa_air_opt_lv_facts_clean_p(blocks, al_wrap((b + 1)), nb, drop_m)
                if al_truthy(xa_air_opt_lv_ifacts_clean_p(iv, 0, al_len(iv), drop_m))
                else None
            )
            if al_truthy(xa_air_opt_lv_pfacts_clean_p(xa_air_blk_params(blk), drop_m))
            else None
        )

# True when no param fact in `ps` references a var in `drop-m`.
# local
def xa_air_opt_lv_pfacts_clean_p(ps, drop_m):
    if (ps is None):
        return True
    else:
        return (
            xa_air_opt_lv_pfacts_clean_p(tail(ps), drop_m)
            if al_truthy(xa_air_opt_lv_flist_clean_p(xa_air_v_param_facts(head(ps)), drop_m))
            else None
        )

# True when no instruction fact in `iv[i..n)` references a var in `drop-m`.
# local
def xa_air_opt_lv_ifacts_clean_p(iv, i: int, n: int, drop_m):
    if (i >= n):
        return True
    else:
        return (
            xa_air_opt_lv_ifacts_clean_p(iv, al_wrap((i + 1)), n, drop_m)
            if al_truthy(xa_air_opt_lv_flist_clean_p(xa_air_inst_facts(al_vec_ref(iv, i)), drop_m))
            else None
        )

# True when no compound fact in `fs` (e.g. `(len-of v)`) names a var in `drop-m`.
# local
def xa_air_opt_lv_flist_clean_p(fs, drop_m):
    if (fs is None):
        return True
    elif (pairp(head(fs)) and
        pairp(tail(head(fs))) and
        stringp(nth(1, head(fs))) and
        (nth(1, head(fs)) in drop_m)):
        return None
    else:
        return xa_air_opt_lv_flist_clean_p(tail(fs), drop_m)

# Collect all `(l.load (type f64) (var bp) (i 3))` dst names in `blocks[b..nb)` into `lm`; nil if any has facts/attrs.
# local
def xa_air_opt_lv_f64_lds(blocks, b: int, nb: int, bp, lm):
    if (b >= nb):
        return lm
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_opt_lv_f64_lds_i(iv, 0, al_len(iv), bp, lm)
        if (r is None):
            return None
        else:
            return xa_air_opt_lv_f64_lds(blocks, al_wrap((b + 1)), nb, bp, r)

# Scan `iv[i..n)` for `(l.load (type f64) (var bp) (i 3))` instructions, adding dst names to `lm`.
# local
def xa_air_opt_lv_f64_lds_i(iv, i: int, n: int, bp, lm):
    if (i >= n):
        return lm
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            pairp(nth(0, as_)) and
            al_equal(str(nth(1, nth(0, as_))), "f64") and
            al_equal(nth(1, as_), [sym("var"), bp]) and
            al_equal(xa_air_opt_loop_imm(nth(2, as_)), 3) and
            pairp(ds) and
            (tail(ds) is None)):
            if ((not (xa_air_inst_facts(ins) is None)) or (not (xa_air_inst_attrs(ins) is None))):
                return None
            else:
                return xa_air_opt_lv_f64_lds_i(iv, al_wrap((i + 1)), n, bp, map_put(lm, nth(0, head(ds)), True))
        else:
            return xa_air_opt_lv_f64_lds_i(iv, al_wrap((i + 1)), n, bp, lm)

# Drop instructions whose dst is in `dd` or which are `(l.store ... (var pnm) ...)` from `iv[i..n)`.
# local
def xa_air_opt_lv_unbox_drop_i(iv, i: int, n: int, dd, pnm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        iop = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        drop_p = (
            (pairp(ds) and al_bool((nth(0, head(ds)) in dd))) or
            (
                al_bool((not (pnm is None))) and
                (
                    al_equal(iop, "l.store") and
                    (al_bool(al_num_eq(xa_list_len(as_), 4)) and al_equal(nth(1, as_), [sym("var"), pnm]))
                )
            )
        )
        ins2 = (
            xa_air_mk_inst(
                ds,
                xa_air_inst_op(ins),
                as_,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_opt_lv_strip_batch(xa_air_inst_attrs(ins), None)
            )
            if ((not al_truthy(drop_p)) and al_equal(iop, "l.alloc") and pairp(xa_air_inst_attrs(ins)))
            else ins
        )
        return xa_air_opt_lv_unbox_drop_i(iv, al_wrap((i + 1)), n, dd, pnm, (acc if al_truthy(drop_p) else cons(ins2, acc)))

# Rewrite terminator args `as`, replacing arg `k` of any `blk-ref` targeting `hnm` with `nv`.
# local
def xa_air_opt_lv_unbox_rw_ta(as_, hnm, k: int, nv, acc):
    if (as_ is None):
        return reverse(acc)
    else:
        a = head(as_)
        return xa_air_opt_lv_unbox_rw_ta(tail(as_), hnm, k, nv, cons(
            (
                [sym("blk-ref"), hnm, xa_air_opt_lv_set_nth(nth(2, a), k, nv, 0, None)]
                if (al_truthy(xa_air_opt_loop_ref_p(a)) and al_equal(nth(1, a), hnm))
                else a
            ),
            acc
        ))

# Replace operand `oldv` with `newv` in a flat operand list `as`.
# local
def xa_air_opt_lv_unbox_rw_ret(as_, oldv, newv, acc):
    if (as_ is None):
        return reverse(acc)
    else:
        return xa_air_opt_lv_unbox_rw_ret(tail(as_), oldv, newv, cons((newv if al_equal(head(as_), oldv) else head(as_)), acc))

# Find single external `ret` block id returning `(var bp)` once: returns `bid` or `-1` (none) or `-2` (multiple).
# local
def xa_air_opt_lv_unbox_find_ret(blocks, b: int, nb: int, body, bp, found: int):
    if (b >= nb):
        return found
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        cnt = (
            xa_air_opt_lv_flat_uses(xa_air_term_args(tm), [sym("var"), bp], 0)
            if ((not (b in body)) and
                (not (tm is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret"))
            else 0
        )
        if al_num_eq(cnt, 0):
            return xa_air_opt_lv_unbox_find_ret(blocks, al_wrap((b + 1)), nb, body, bp, found)
        elif (al_num_eq(cnt, 1) and (found < 0)):
            return xa_air_opt_lv_unbox_find_ret(blocks, al_wrap((b + 1)), nb, body, bp, b)
        else:
            return -2

# Rewrite one block for Pattern 1A boxed-`f64` unboxing (`info = #(hb pb lb rb k hnm bp bpu inu rbp rbx pa fv dd pnm)`).
# local
def xa_air_opt_lv_unbox_1a_blk(blk, b: int, info):
    hb = info[0]
    pb = info[1]
    lb = info[2]
    rb = info[3]
    k = info[4]
    hnm = info[5]
    bp = info[6]
    bpu = info[7]
    inu = info[8]
    rbp = info[9]
    rbx = info[10]
    ps = (
        xa_air_opt_lv_set_nth(xa_air_blk_params(blk), k, [bpu, "f64", None], 0, None)
        if al_num_eq(b, hb)
        else xa_air_blk_params(blk)
    )
    iv0 = xa_air_opt_lv_unbox_drop_i(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), info[13], info[14], None)
    iv = (xa_air_opt_licm_vec_append(
        iv0,
        0,
        al_len(iv0),
        [
            xa_air_mk_inst(
                [[inu, "f64"]],
                "l.load",
                [[sym("imm-type"), "f64"], info[11], [sym("imm-i"), 3]],
                None,
                None,
                None
            )
        ],
        None
    ) if al_num_eq(b, pb) else (xa_air_opt_licm_vec_append(
        iv0,
        0,
        al_len(iv0),
        [
            xa_air_mk_inst(
                [[rbp, "ptr"]],
                "l.alloc",
                [[sym("imm-i"), 16], [sym("imm-i"), 4312]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.store",
                [[sym("imm-type"), "f64"], [sym("var"), rbp], [sym("imm-i"), 8], [sym("var"), bpu]],
                None,
                None,
                None
            ),
            xa_air_mk_inst([[rbx, "val"]], "l.tag", [[sym("var"), rbp], [sym("imm-i"), 5]], None, None, None)
        ],
        None
    ) if ((rb >= 0) and al_num_eq(b, rb)) else iv0))
    tm0 = xa_air_blk_term(blk)
    ta = (None if (tm0 is None) else xa_air_term_args(tm0))
    tm = (xa_air_mk_term(
        xa_air_term_op(tm0),
        xa_air_opt_lv_unbox_rw_ta(ta, hnm, k, [sym("var"), inu], None),
        xa_air_term_src(tm0),
        xa_air_term_attrs(tm0)
    ) if (al_num_eq(b, pb) and (not (tm0 is None))) else (xa_air_opt_loop_jump([sym("blk-ref"), hnm, xa_air_opt_lv_set_nth(nth(2, head(ta)), k, info[12], 0, None)]) if (al_num_eq(b, lb) and pairp(ta) and al_truthy(xa_air_opt_loop_ref_p(head(ta)))) else (xa_air_mk_term(
        "ret",
        xa_air_opt_lv_unbox_rw_ret(ta, [sym("var"), bp], [sym("var"), rbx], None),
        xa_air_term_src(tm0),
        xa_air_term_attrs(tm0)
    ) if ((rb >= 0) and al_num_eq(b, rb) and (not (tm0 is None))) else tm0)))
    return xa_air_mk_blk(b, xa_air_blk_name(blk), ps, iv, tm, xa_air_blk_attrs(blk))

# Try Pattern 1A unboxing on header param `k` of canonical loop `lp` (`jump` or `br` preheader; optional exit `ret` rebox).
# local
def xa_air_opt_lv_unbox_1a_param(fn, fx, lp, hps, k: int):
    if (hps is None):
        return None
    else:
        p = head(hps)
        bp = nth(0, p)
        pre = lp[4]
        blocks = fx[0]
        nb = al_len(blocks)
        pblk = (al_vec_ref(blocks, pre) if numberp(pre) else None)
        ptm = (None if (pblk is None) else xa_air_blk_term(pblk))
        ptop = ("" if (ptm is None) else xa_air_opt_licm_opstr(xa_air_term_op(ptm)))
        pre_arg = nth(k, lp[7])
        lat_arg = nth(k, lp[6])
        rnm = (nth(1, lat_arg) if al_truthy(xa_air_opt_licm_var_p(lat_arg)) else None)
        ok0 = (
            (
                (
                    (
                        (
                            al_bool(al_num_eq(xa_air_opt_lv_var_uses(blocks, 0, nb, [sym("var"), rnm], 0), 1))
                            if al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, pre_arg), fx[2]), "f64"))
                            else None
                        )
                        if (not (rnm is None))
                        else None
                    )
                    if al_truthy(xa_air_opt_licm_var_p(pre_arg))
                    else None
                )
                if (al_equal(ptop, "jump") or al_equal(ptop, "br"))
                else None
            )
            if al_equal(nth(1, p), "val")
            else None
        )
        bt = (xa_air_opt_lv_box_triple(rnm, lp, fx) if al_truthy(ok0) else None)
        lds = (None if (bt is None) else xa_air_opt_lv_f64_lds(blocks, 0, nb, bp, {}))
        rb = (-2 if (lds is None) else xa_air_opt_lv_unbox_find_ret(blocks, 0, nb, lp[1], bp, -1))
        rb_ok = (
            True
            if (rb < 0)
            else (
                xa_air_opt_lv_closed_or_trap_p(lp[2], lp[0], lp[1], blocks, fx[1])
                if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, lp[0])), "lv-bce-fh"))
                else None
            )
        )
        ok = (
            (
                (
                    (
                        (
                            (
                                xa_air_opt_lv_facts_clean_p(blocks, 0, nb, map_put(map_put(map_put({}, bp, True), rnm, True), nth(0, bt), True))
                                if al_equal(xa_air_opt_licm_type_of(nth(1, nth(1, bt)), fx[2]), "f64")
                                else None
                            )
                            if al_num_eq(al_wrap((al_len(lds) + (1 if (rb >= 0) else 0))), xa_air_opt_lv_var_uses(blocks, 0, nb, [sym("var"), bp], 0))
                            else None
                        )
                        if al_truthy(rb_ok)
                        else None
                    )
                    if (not al_num_eq(rb, -2))
                    else None
                )
                if (al_len(lds) > 0)
                else None
            )
            if (not (lds is None))
            else None
        )
        if (not al_truthy(ok)):
            return xa_air_opt_lv_unbox_1a_param(fn, fx, lp, tail(hps), al_wrap((k + 1)))
        else:
            vt = fx[2]
            bpu = xa_air_opt_licm_fresh("lv_uf", "_", k, vt, {})
            t1 = map_put({}, bpu, True)
            inu = xa_air_opt_licm_fresh("lv_ui", "_", k, vt, t1)
            t2 = map_put(t1, inu, True)
            rbp = xa_air_opt_licm_fresh("lv_up", "_", k, vt, t2)
            rbx = xa_air_opt_licm_fresh("lv_ub", "_", k, vt, map_put(t2, rbp, True))
            dd = map_put(map_put(lds, nth(0, bt), True), rnm, True)
            sm = xa_air_opt_lv_unbox_sm(map_keys(lds), [sym("var"), bpu], {})
            info = [lp[0], pre, lp[3], rb, k, lp[5], bp, bpu, inu, rbp, rbx, pre_arg, nth(1, bt), dd, nth(0, bt)]
            blks1 = xa_air_opt_lv_unbox_1a_blks(blocks, 0, nb, info, None)
            blks2 = xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None)
            nfn = xa_air_opt_rebuild_fn(fn, blks2)
            if al_truthy(xa_air_opt_loop_fn_ok_p(nfn)):
                return nfn
            else:
                return None

# Build substitution map mapping every key in `ks` to `v`.
# local
def xa_air_opt_lv_unbox_sm(ks, v, m):
    if (ks is None):
        return m
    else:
        return xa_air_opt_lv_unbox_sm(tail(ks), v, map_put(m, head(ks), v))

# Map `xa-air-opt-lv-unbox-1a-blk` over `blocks[b..nb)`.
# local
def xa_air_opt_lv_unbox_1a_blks(blocks, b: int, nb: int, info, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_lv_unbox_1a_blks(blocks, al_wrap((b + 1)), nb, info, cons(xa_air_opt_lv_unbox_1a_blk(al_vec_ref(blocks, b), b, info), acc))

# Count `(l.select c rnm cnm)` uses of `rnm = box(fv)` matching `unm`'s update in `lset`.
# local
def xa_air_opt_lv_1b_sel_cnt(blocks, b: int, nb: int, rnm, fv, lset, fx, cnt: int):
    if (b >= nb):
        return cnt
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        c1 = xa_air_opt_lv_1b_sel_i(iv, 0, al_len(iv), rnm, fv, lset, fx, cnt)
        return xa_air_opt_lv_1b_sel_cnt(blocks, al_wrap((b + 1)), nb, rnm, fv, lset, fx, c1)

# Scan `iv[i..n)` for `l.select` instructions whose dst is in `lset` and whose condition/value match `unm`'s latch arg.
# local
def xa_air_opt_lv_1b_sel_i(iv, i: int, n: int, rnm, fv, lset, fx, cnt: int):
    if (i >= n):
        return cnt
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        dn = (nth(0, head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        ent = (
            lset.get(dn)
            if ((not (dn is None)) and
                (dn in lset) and
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.select") and
                al_num_eq(xa_list_len(as_), 3))
            else None
        )
        rt = (
            pairp(ent) and
            (al_equal(nth(1, as_), [sym("var"), rnm]) and al_equal(nth(2, as_), [sym("var"), nth(0, ent)]))
        )
        rf = (
            pairp(ent) and
            (al_equal(nth(2, as_), [sym("var"), rnm]) and al_equal(nth(1, as_), [sym("var"), nth(0, ent)]))
        )
        hit = (
            xa_air_opt_lv_cache_sel_match_p(nth(0, as_), rt, fv, nth(1, ent), nth(2, ent), fx)
            if al_truthy((rt if al_truthy(rt) else rf))
            else None
        )
        return xa_air_opt_lv_1b_sel_i(iv, al_wrap((i + 1)), n, rnm, fv, lset, fx, (al_wrap((cnt + 1)) if al_truthy(hit) else cnt))

# Build map `lnm -> (cnm unm ula)` of single-use cache latch vars whose cache param `cnm` has only 3 total uses.
# local
def xa_air_opt_lv_1b_sets(cks, cm, hps, lp, blocks, nb, lset):
    if (cks is None):
        return lset
    else:
        ci = head(cks)
        cnm = nth(0, nth(ci, hps))
        ui = cm.get(ci)
        la = nth(ci, lp[6])
        lnm = (nth(1, la) if al_truthy(xa_air_opt_licm_var_p(la)) else None)
        l1 = (
            map_put(lset, lnm, [cnm, nth(0, nth(ui, hps)), nth(ui, lp[6])])
            if ((not (lnm is None)) and
                al_num_eq(xa_air_opt_lv_var_uses(blocks, 0, nb, la, 0), 1) and
                al_num_eq(xa_air_opt_lv_var_uses(blocks, 0, nb, [sym("var"), cnm], 0), 3))
            else lset
        )
        return xa_air_opt_lv_1b_sets(tail(cks), cm, hps, lp, blocks, nb, l1)

# Try Pattern 1B lazy-cache `l.alloc` elimination on body blocks `bids` of loop `lp`: returns rewritten `fn` or nil.
# local
def xa_air_opt_lv_unbox_1b_bids(bids, fn, fx, lp, lset):
    if (bids is None):
        return None
    else:
        bid = head(bids)
        blk = al_vec_ref(fx[0], bid)
        hit = xa_air_opt_lv_unbox_1b_scan(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), lp, fx, lset)
        if (hit is None):
            return xa_air_opt_lv_unbox_1b_bids(tail(bids), fn, fx, lp, lset)
        else:
            pnm = nth(0, hit)
            rnm = nth(1, hit)
            blocks = fx[0]
            nb = al_len(blocks)
            nln = xa_air_opt_licm_fresh("lv_cn", "_", 0, fx[2], {})
            dd = map_put(map_put({}, pnm, True), rnm, True)
            blks1 = xa_air_opt_lv_unbox_1b_blks(blocks, 0, nb, bid, nln, dd, pnm, None)
            blks2 = xa_air_opt_apply_subst_blks(blks1, 0, nb, map_put({}, rnm, [sym("var"), nln]), None)
            nfn = xa_air_opt_rebuild_fn(fn, blks2)
            if al_truthy(xa_air_opt_loop_fn_ok_p(nfn)):
                return nfn
            else:
                return None

# Find a fresh `f64` box `rnm` in `iv[i..n)` used only in a matching cache-update `l.select`: `(list pnm rnm)` or nil.
# local
def xa_air_opt_lv_unbox_1b_scan(iv, i: int, n: int, lp, fx, lset):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        rnm = (
            nth(0, head(ds))
            if (pairp(ds) and
                (tail(ds) is None) and
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.tag"))
            else None
        )
        bt = (None if (rnm is None) else xa_air_opt_lv_box_triple(rnm, lp, fx))
        blocks = fx[0]
        nb = al_len(blocks)
        tu = (0 if (bt is None) else xa_air_opt_lv_var_uses(blocks, 0, nb, [sym("var"), rnm], 0))
        su = (
            xa_air_opt_lv_1b_sel_cnt(blocks, 0, nb, rnm, nth(1, bt), lset, fx, 0)
            if al_num_eq(tu, 1)
            else -1
        )
        if (al_num_eq(tu, 1) and
            al_num_eq(tu, su) and
            al_truthy(xa_air_opt_lv_facts_clean_p(blocks, 0, nb, map_put(map_put({}, nth(0, bt), True), rnm, True)))):
            return [nth(0, bt), rnm]
        else:
            return xa_air_opt_lv_unbox_1b_scan(iv, al_wrap((i + 1)), n, lp, fx, lset)

# Drop dead box triple and prepend `(= (nln val) (h.const nil))` into block `tbid` across `blocks[b..nb)`.
# local
def xa_air_opt_lv_unbox_1b_blks(blocks, b: int, nb: int, tbid: int, nln, dd, pnm, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        iv0 = xa_air_opt_lv_unbox_drop_i(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), dd, pnm, None)
        iv = (
            xa_air_list_to_vec(
                cons(
                    xa_air_mk_inst([[nln, "val"]], "h.const", [[sym("imm-nil")]], None, None, None),
                    xa_air_opt_lv_vec_to_list(iv0, 0, al_len(iv0), None)
                )
            )
            if al_num_eq(b, tbid)
            else iv0
        )
        return xa_air_opt_lv_unbox_1b_blks(blocks, al_wrap((b + 1)), nb, tbid, nln, dd, pnm, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                iv,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Convert instruction vector `iv[i..n)` to a list.
# local
def xa_air_opt_lv_vec_to_list(iv, i: int, n: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_opt_lv_vec_to_list(iv, al_wrap((i + 1)), n, cons(al_vec_ref(iv, i), acc))

# Try Pattern 1A or 1B unboxing across loop headers `hdrs`: returns rewritten `fn` or nil.
# local
def xa_air_opt_lv_unbox_hdrs(hdrs, fn, fx):
    if (hdrs is None):
        return None
    else:
        lp = xa_air_opt_loop_rec(head(hdrs), fx)
        iv = (None if (lp is None) else xa_air_opt_loop_iv(lp, fx))
        hps = (None if (lp is None) else xa_air_blk_params(al_vec_ref(fx[0], lp[0])))
        r1 = (None if (lp is None) else xa_air_opt_lv_unbox_1a_param(fn, fx, lp, hps, 0))
        if (not (r1 is None)):
            return r1
        else:
            cm = ({} if (lp is None) else xa_air_opt_lv_mv_cache_map(lp, iv, fx))
            lset = (
                None
                if al_num_eq(al_len(cm), 0)
                else xa_air_opt_lv_1b_sets(map_keys(cm), cm, hps, lp, fx[0], al_len(fx[0]), {})
            )
            r2 = (
                None
                if ((lset is None) or al_num_eq(al_len(lset), 0))
                else xa_air_opt_lv_unbox_1b_bids(lp[2], fn, fx, lp, lset)
            )
            if (not (r2 is None)):
                return r2
            else:
                return xa_air_opt_lv_unbox_hdrs(tail(hdrs), fn, fx)

# Unbox loop-carried boxed-`f64` accumulators (Pattern 1A) and `raw-mv` lazy-cache boxes (Pattern 1B), up to `rem` rounds.
def xa_air_opt_lv_unbox_f64_fn(fn, rem: int):
    fx = (None if ((rem <= 0) or (al_len(xa_air_fn_blocks(fn)) > 400)) else xa_air_opt_loop_fcx(fn))
    if (fx is None):
        return fn
    else:
        nfn = xa_air_opt_lv_unbox_hdrs(xa_air_opt_licm_headers(fx[4], fx[6], None), fn, fx)
        if (nfn is None):
            return fn
        else:
            return xa_air_opt_lv_unbox_f64_fn(nfn, al_wrap((rem - 1)))

# Sum invariant offset list `invs` via `l.add.ovf`: returns `(list mo ovfs ms)` or nil.
def xa_air_opt_lv_fr_sum_invs(invs, lp, fx, am, ms, cur, ovfs):
    if (invs is None):
        return [cur, ovfs, ms]
    else:
        m = xa_air_opt_loop_mat(head(invs), lp, fx, am, ms, 0)
        if (m is None):
            return None
        elif (cur is None):
            return xa_air_opt_lv_fr_sum_invs(tail(invs), lp, fx, am, tail(m), head(m), ovfs)
        else:
            ad = xa_air_opt_loop_emit2(tail(m), "lv_mo", "i64", "lv_mv", "b1", "l.add.ovf", [cur, head(m)], fx)
            return xa_air_opt_lv_fr_sum_invs(tail(invs), lp, fx, am, nth(2, ad), nth(0, ad), cons(nth(1, ad), ovfs))

# Emit bounds/overflow guards for each load `(base . invs)` in `lds`: `(list conds lmap ms)` or nil.
def xa_air_opt_lv_fr_chk_lds(lds, x0, hlim, iv, lp, fx, am, conds, lmap, ms):
    if (lds is None):
        return [conds, lmap, ms]
    else:
        lk = head(lds)
        mb = xa_air_opt_loop_mat(head(lk), lp, fx, am, ms, 0)
        pval = iv[2]
        if (mb is None):
            return None
        else:
            ln = xa_air_opt_loop_emit(
                tail(mb),
                "lv_ln",
                "i64",
                "l.load",
                [[sym("imm-type"), "i64"], head(mb), [sym("imm-i"), 3]],
                fx
            )
            lm = (
                xa_air_opt_loop_emit(tail(ln), "lv_l8", "i64", "l.shl", [head(ln), [sym("imm-i"), 3]], fx)
                if al_truthy(pval)
                else ln
            )
            if (tail(lk) is None):
                c0 = xa_air_opt_loop_emit(tail(lm), "lv_g0", "b1", "l.ge", [x0, [sym("imm-i"), 0]], fx)
                c1 = xa_air_opt_loop_emit(tail(c0), "lv_lt", "b1", "l.lt", [hlim, head(lm)], fx)
                return xa_air_opt_lv_fr_chk_lds(tail(lds), x0, hlim, iv, lp, fx, am, cons(head(c1), cons(head(c0), conds)), map_put(lmap, str(lk), cons(head(mb), None)), tail(c1))
            else:
                sm = xa_air_opt_lv_fr_sum_invs(tail(lk), lp, fx, am, tail(lm), None, None)
                if (sm is None):
                    return None
                else:
                    mo = nth(0, sm)
                    lo = xa_air_opt_loop_emit2(nth(2, sm), "lv_lo", "i64", "lv_o0", "b1", "l.add.ovf", [mo, x0], fx)
                    hi = xa_air_opt_loop_emit2(nth(2, lo), "lv_hi", "i64", "lv_o1", "b1", "l.add.ovf", [mo, hlim], fx)
                    ovfs = cons(nth(1, hi), cons(nth(1, lo), nth(1, sm)))
                    nf = xa_air_opt_lv_u_noflags(ovfs, nth(2, hi), fx, conds)
                    c0 = xa_air_opt_loop_emit(tail(nf), "lv_g0", "b1", "l.ge", [nth(0, lo), [sym("imm-i"), 0]], fx)
                    c1 = xa_air_opt_loop_emit(tail(c0), "lv_lt", "b1", "l.lt", [nth(0, hi), head(lm)], fx)
                    al = (
                        (
                            lambda an:
                                (
                                    lambda az:
                                        cons(cons(head(az), cons(head(c1), cons(head(c0), head(nf)))), tail(az))
                                )(xa_air_opt_loop_emit(tail(an), "lv_az", "b1", "l.eq", [head(an), [sym("imm-i"), 0]], fx))
                        )(xa_air_opt_loop_emit(tail(c1), "lv_an", "i64", "l.and", [nth(0, lo), [sym("imm-i"), 7]], fx))
                        if al_truthy(pval)
                        else cons(cons(head(c1), cons(head(c0), head(nf))), tail(c1))
                    )
                    mob = (
                        cons(mo, tail(al))
                        if al_truthy(pval)
                        else xa_air_opt_loop_emit(tail(al), "lv_mb", "i64", "l.shl", [mo, [sym("imm-i"), 3]], fx)
                    )
                    return xa_air_opt_lv_fr_chk_lds(tail(lds), x0, hlim, iv, lp, fx, am, head(al), map_put(lmap, str(lk), cons(head(mb), head(mob))), tail(mob))

# Materialize & broadcast invariant `f64` scalar leaves `scs` into `smap` at `(vec f64 2)`: `(smap . ms)` or nil.
def xa_air_opt_lv_fr_bcast(scs, vty, lp, fx, am, smap, ms):
    if (scs is None):
        return cons(smap, ms)
    else:
        sc = head(scs)
        m = (
            xa_air_opt_loop_emit(ms, "lv_kf", "f64", "l.bitcast", xa_air_opt_loop_def_args(sc, fx), fx)
            if (al_equal(xa_air_opt_loop_def_op(sc, fx), "l.bitcast") and
                al_num_eq(xa_list_len(xa_air_opt_loop_def_args(sc, fx)), 2) and
                numberp(xa_air_opt_loop_imm(nth(1, xa_air_opt_loop_def_args(sc, fx)))))
            else xa_air_opt_loop_mat(sc, lp, fx, am, ms, 0)
        )
        if (m is None):
            return None
        else:
            vb = xa_air_opt_loop_emit(tail(m), "lv_vs", vty, "v.broadcast", [[sym("imm-type"), vty], head(m)], fx)
            return xa_air_opt_lv_fr_bcast(tail(scs), vty, lp, fx, am, map_put(smap, str(sc), head(vb)), tail(vb))

# Finds the unique non-IV header parameter index modified on the latch edge of `lp`, or -1.
# local
def xa_air_opt_lv_beq_sel_aidx(hps, j: int, iv_idx: int, largs, found: int) -> int:
    if (hps is None):
        return found
    elif (al_num_eq(j, iv_idx) or al_equal(head(largs), [sym("var"), nth(0, head(hps))])):
        return xa_air_opt_lv_beq_sel_aidx(tail(hps), al_wrap((j + 1)), iv_idx, tail(largs), found)
    elif (found >= 0):
        return -1
    else:
        return xa_air_opt_lv_beq_sel_aidx(tail(hps), al_wrap((j + 1)), iv_idx, tail(largs), j)

# Recognizes a 2-block if-converted (`l.select`) byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
def xa_air_opt_lv_match_beq_sel(lp, iv, fx, tblk, tterm):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    aidx = (
        xa_air_opt_lv_beq_sel_aidx(hps, 0, iv[0], lp[6], -1)
        if ((not (tblk is None)) and
            al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) and
            (not (tterm is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "jump") and
            al_equal(xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0), cons(1, 0)))
        else -1
    )
    if (aidx < 0):
        return None
    else:
        hp = nth(aidx, hps)
        anm = nth(0, hp)
        aty = nth(1, hp)
        aval = al_equal(aty, "val")
        la = nth(aidx, lp[6])
        sa = (
            xa_air_opt_loop_def_args(la, fx)
            if al_equal(xa_air_opt_loop_def_op(la, fx), "l.select")
            else None
        )
        cop = (
            xa_air_opt_loop_def_op(nth(0, sa), fx)
            if (pairp(sa) and al_num_eq(xa_list_len(sa), 3))
            else ""
        )
        inc = (nth(1, sa) if (al_equal(cop, "l.eq") and al_equal(nth(2, sa), [sym("var"), anm])) else (nth(2, sa) if (al_equal(cop, "l.ne") and al_equal(nth(1, sa), [sym("var"), anm])) else None))
        eqa = (None if (inc is None) else xa_air_opt_loop_def_args(nth(0, sa), fx))
        ok2 = (pairp(eqa) and al_bool(al_num_eq(xa_list_len(eqa), 2)))
        b0 = (xa_air_opt_lv_byte_op(nth(0, eqa), "u8-vec", 11, lp, iv, fx) if al_truthy(ok2) else None)
        b1 = (
            xa_air_opt_lv_byte_op(nth(0, eqa), "string", 14, lp, iv, fx)
            if (al_truthy(ok2) and (b0 is None))
            else None
        )
        b2 = (
            xa_air_opt_lv_byte_op(nth(1, eqa), "u8-vec", 11, lp, iv, fx)
            if (al_truthy(ok2) and (b0 is None) and (b1 is None))
            else None
        )
        b3 = (
            xa_air_opt_lv_byte_op(nth(1, eqa), "string", 14, lp, iv, fx)
            if (al_truthy(ok2) and (b0 is None) and (b1 is None) and (b2 is None))
            else None
        )
        bt = (b0 if (not (b0 is None)) else (b1 if (not (b1 is None)) else (b2 if (not (b2 is None)) else b3)))
        str_p = (al_bool((not (b1 is None))) or al_bool((not (b3 is None))))
        tgt = (nth(1, eqa) if ((not (b0 is None)) or (not (b1 is None))) else nth(0, eqa))
        if ((not (bt is None)) and
            al_truthy(xa_air_opt_loop_inv_i64_p(tgt, lp, fx)) and
            (al_equal(aty, "i64") or
                (al_truthy(aval) and al_truthy(xa_air_opt_loop_fix_param_p(anm, lp, fx)))) and
            al_equal(xa_air_opt_loop_plain_step(inc, anm, aval, fx), (8 if al_truthy(aval) else 1))):
            return [
                head(bt),
                tgt,
                tail(bt),
                (14 if al_truthy(str_p) else 11),
                (6 if al_truthy(str_p) else 3),
                aidx,
                aval
            ]
        else:
            return None

