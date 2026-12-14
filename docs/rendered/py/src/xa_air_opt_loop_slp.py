# [Alien pure view (python) | 205 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Normalized relation (rel . t-on-true) of a header comparison `cop` read as `A rel B` with A its first operand, or
# its second when `swapped` (`(l.lt B A)` is `not (A <= B)`); nil for any other opcode.
def xa_air_opt_lv_u_rel(cop, swapped):
    if al_equal(cop, "l.lt"):
        if al_truthy(swapped):
            return cons(sym("le"), None)
        else:
            return cons(sym("lt"), True)
    elif al_equal(cop, "l.le"):
        if al_truthy(swapped):
            return cons(sym("lt"), None)
        else:
            return cons(sym("le"), True)
    elif al_equal(cop, "l.gt"):
        if al_truthy(swapped):
            return cons(sym("lt"), True)
        else:
            return cons(sym("le"), None)
    elif al_equal(cop, "l.ge"):
        if al_truthy(swapped):
            return cons(sym("le"), True)
        else:
            return cons(sym("lt"), None)
    else:
        return None

# IV side of a guard operand.
def xa_air_opt_lv_u_xside(a, h, fx):
    op = xa_air_opt_loop_def_op(a, fx)
    aa = (xa_air_opt_loop_def_args(a, fx) if al_equal(op, "l.add") else None)
    c0 = (xa_air_opt_loop_imm(nth(1, aa)) if al_num_eq(xa_list_len(aa), 2) else None)
    c1 = (xa_air_opt_loop_imm(nth(0, aa)) if al_num_eq(xa_list_len(aa), 2) else None)
    xc = (cons(nth(0, aa), c0) if numberp(c0) else (cons(nth(1, aa), c1) if numberp(c1) else cons(a, 0)))
    x = head(xc)
    hps = xa_air_blk_params(al_vec_ref(fx[0], h))
    xop = xa_air_opt_loop_def_op(x, fx)
    pv = (None if (not al_truthy(xa_air_opt_licm_var_p(x))) else (head(xa_air_opt_loop_def_args(x, fx)) if al_equal(xop, "l.val.bits") else x))
    k = (xa_air_opt_loop_param_idx(hps, nth(1, pv), 0) if al_truthy(xa_air_opt_licm_var_p(pv)) else -1)
    pty = (None if (k < 0) else nth(1, nth(k, hps)))
    tagged = (
        (xa_air_opt_licm_tag_p(nth(2, nth(k, hps)), "fix") if al_equal(xop, "l.val.bits") else None)
        if al_equal(pty, "val")
        else None
    )
    c = tail(xc)
    if ((k >= 0) and
        (c >= 0) and
        (c < 1048576) and
        (al_truthy(tagged) or (al_equal(pty, "i64") and (not al_equal(xop, "l.val.bits")))) and
        ((not al_truthy(tagged)) or al_num_eq((c & 7), 0)) and
        (not al_truthy(xa_air_opt_loop_all_latches_inv_p(
            fx[6].get(h),
            xa_air_blk_name(al_vec_ref(fx[0], h)),
            nth(1, pv),
            k,
            fx[0]
        )))):
        return [k, nth(1, pv), tagged, c, x]
    else:
        return None

# Guard of a two-latch header `h`: #(t-ref e-ref pidx pname tagged c rel l-opnd x-opnd) where the main arm T runs
# while `X + c REL L` (REL 'lt or 'le) holds and E is the remainder arm, or nil.
def xa_air_opt_lv_u_guard(h, fx):
    term = xa_air_blk_term(al_vec_ref(fx[0], h))
    args = (None if (term is None) else xa_air_term_args(term))
    ok = (
        (
            (
                (
                    (
                        (
                            al_equal(xa_air_opt_loop_dblk(nth(1, nth(0, args)), fx), h)
                            if al_truthy(xa_air_opt_loop_ref_p(nth(2, args)))
                            else None
                        )
                        if al_truthy(xa_air_opt_loop_ref_p(nth(1, args)))
                        else None
                    )
                    if al_truthy(xa_air_opt_licm_var_p(nth(0, args)))
                    else None
                )
                if al_num_eq(xa_list_len(args), 3)
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br")
            else None
        )
        if (not (term is None))
        else None
    )
    cop = (xa_air_opt_loop_def_op(nth(0, args), fx) if al_truthy(ok) else None)
    ca = (xa_air_opt_loop_def_args(nth(0, args), fx) if al_truthy(ok) else None)
    s0 = (xa_air_opt_lv_u_xside(nth(0, ca), h, fx) if al_num_eq(xa_list_len(ca), 2) else None)
    s1 = (
        xa_air_opt_lv_u_xside(nth(1, ca), h, fx)
        if ((s0 is None) and al_num_eq(xa_list_len(ca), 2))
        else None
    )
    rl = (xa_air_opt_lv_u_rel(cop, None) if (not (s0 is None)) else (xa_air_opt_lv_u_rel(cop, True) if (not (s1 is None)) else None))
    xs = (s1 if (s0 is None) else s0)
    if (rl is None):
        return None
    else:
        return [
            nth((1 if al_truthy(tail(rl)) else 2), args),
            nth((2 if al_truthy(tail(rl)) else 1), args),
            nth(0, xs),
            nth(1, xs),
            nth(2, xs),
            nth(3, xs),
            head(rl),
            (nth(0, ca) if (s0 is None) else nth(1, ca)),
            nth(4, xs)
        ]

# True when no block of `bids` other than `h` lies in the block-id map `other`.
def xa_air_opt_lv_u_disj_p(bids, h: int, other):
    if (bids is None):
        return True
    elif ((not al_num_eq(head(bids), h)) and (head(bids) in other)):
        return None
    else:
        return xa_air_opt_lv_u_disj_p(tail(bids), h, other)

# Virtual canonical loop #(h body bids latch pre hname la pa) of the main arm of two-latch header `h` with guard.
def xa_air_opt_lv_u_rec(h, g, fx):
    blocks = fx[0]
    preds_m = fx[3]
    latches = fx[6].get(h)
    ti = fx[1].get(nth(1, g[0]))
    ei = fx[1].get(nth(1, g[1]))
    two = (
        pairp(latches) and
        (
            pairp(tail(latches)) and
            (al_bool((tail(tail(latches)) is None)) and (numberp(ti) and numberp(ei)))
        )
    )
    b1 = (
        xa_air_opt_licm_body_wl([head(latches)], map_put({}, h, True), preds_m, fx[7])
        if al_truthy(two)
        else None
    )
    b2 = (
        xa_air_opt_licm_body_wl([nth(1, latches)], map_put({}, h, True), preds_m, fx[7])
        if al_truthy(two)
        else None
    )
    m1 = (
        (
            al_bool((ti in b1)) and
            (al_bool((not (ei in b1))) and (al_bool((ei in b2)) and al_bool((not (ti in b2)))))
        )
        if al_truthy(two)
        else None
    )
    m2 = (
        (
            al_bool((ti in b2)) and
            (al_bool((not (ei in b2))) and (al_bool((ei in b1)) and al_bool((not (ti in b1)))))
        )
        if al_truthy(two)
        else None
    )
    bm = (b1 if al_truthy(m1) else (b2 if al_truthy(m2) else None))
    bo = (b2 if al_truthy(m1) else b1)
    bids = (None if (bm is None) else xa_air_opt_licm_body_order(fx[4], bm, None))
    outs = (
        None
        if (bm is None)
        else xa_air_opt_licm_outside_preds(xa_air_opt_licm_outside_preds(preds_m.get(h), bm, None), bo, None)
    )
    pre = (None if (bm is None) else ((sym("entry") if (outs is None) else None) if al_num_eq(h, 0) else (head(outs) if (pairp(outs) and (tail(outs) is None)) else None)))
    lat = (head(latches) if al_truthy(m1) else nth(1, latches))
    hname = xa_air_blk_name(al_vec_ref(blocks, h))
    if ((pre is None) or
        (xa_list_len(bids) > 96) or
        (not al_truthy(xa_air_opt_lv_u_disj_p(bids, h, bo))) or
        (not al_equal(preds_m.get(ti), [h])) or
        al_truthy(xa_air_opt_loop_nested_p(bids, h, fx[6]))):
        return None
    elif al_eq(pre, sym("entry")):
        return sym("entry")
    else:
        la = xa_air_opt_loop_edge_args(al_vec_ref(blocks, lat), hname)
        pa = xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hname)
        if (al_eq(la, sym("no")) or al_eq(pa, sym("no"))):
            return None
        else:
            return [h, bm, bids, lat, pre, hname, la, pa]

# IV record #(pidx pname pval x l step t-ref e-ref 'add nil nil nil k span) of a two-latch main arm, whose latch.
def xa_air_opt_lv_u_iv(lp, g, fx):
    pidx = g[2]
    pval = g[4]
    d = xa_air_opt_loop_plain_step(nth(pidx, lp[6]), g[3], pval, fx)
    c = g[5]
    kg = (al_wrap((c + (8 if al_truthy(pval) else 1))) if al_eq(g[6], sym("lt")) else c)
    k = (d if (numberp(d) and (d > kg)) else kg)
    if numberp(d):
        return [pidx, g[3], pval, g[8], g[7], d, g[0], g[1], sym("add"), None, None, None, k, 0]
    else:
        return None

# Operand `a` resolved through the hot-path block-parameter bindings `pb`.
def xa_air_opt_lv_u_res(a, pb, d: int):
    if (al_truthy(xa_air_opt_licm_var_p(a)) and (nth(1, a) in pb) and (d < 64)):
        return xa_air_opt_lv_u_res(pb.get(nth(1, a)), pb, al_wrap((d + 1)))
    else:
        return a

# True when `(l.load (type f64|f32) V (i off))` reads an immutable constant datum (`(h.const (data ...))`) at off >= 0.
# local
def xa_air_opt_lv_u_constld_p(args, pb, fx):
    return (
        (
            (
                (
                    (
                        lambda v:
                            (
                                lambda off:
                                    (
                                        lambda dins:
                                            (
                                                lambda da:
                                                    (
                                                        numberp(off) and
                                                        (
                                                            al_bool((off >= 0)) and
                                                            (
                                                                pairp(da) and
                                                                (al_bool((tail(da) is None)) and (pairp(head(da)) and al_eq(head(head(da)), sym("imm-data"))))
                                                            )
                                                        )
                                                    )
                                            )((
                                                    xa_air_inst_args(dins)
                                                    if ((not (dins is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(dins)), "h.const"))
                                                    else None
                                                ))
                                    )((xa_air_opt_loop_def(nth(1, v), fx) if al_truthy(xa_air_opt_licm_var_p(v)) else None))
                            )(xa_air_opt_loop_imm(nth(2, args)))
                    )(xa_air_opt_lv_u_res(nth(1, args), pb, 0))
                    if al_truthy((lambda ty: (al_equal(ty, "f64") or al_equal(ty, "f32")))(str(nth(1, nth(0, args)))))
                    else None
                )
                if al_eq(head(nth(0, args)), sym("imm-type"))
                else None
            )
            if pairp(nth(0, args))
            else None
        )
        if al_num_eq(xa_list_len(args), 3)
        else None
    )

# True when `(l.load (type T) V (i off))` reads an immutable packed-vector/string length word or constant float datum.
def xa_air_opt_lv_u_lenld_p(args, pb, fx):
    return al_or(
        xa_air_opt_lv_u_constld_p(args, pb, fx),
        lambda: (
            (
                (
                    (
                        (
                            lambda v:
                                (
                                    lambda f:
                                        (
                                            lambda off:
                                                al_or(
                                                    (xa_air_opt_licm_pvec_kind_p(f) if al_equal(off, 3) else None),
                                                    lambda: (xa_air_opt_loop_kind_p(f, "string") if al_equal(off, 6) else None)
                                                )
                                        )(xa_air_opt_loop_imm(nth(2, args)))
                                )((xa_air_opt_licm_facts_of(nth(1, v), fx[2]) if al_truthy(xa_air_opt_licm_var_p(v)) else None))
                        )(xa_air_opt_lv_u_res(nth(1, args), pb, 0))
                        if al_equal(str(nth(1, nth(0, args))), "i64")
                        else None
                    )
                    if al_eq(head(nth(0, args)), sym("imm-type"))
                    else None
                )
                if pairp(nth(0, args))
                else None
            )
            if al_num_eq(xa_list_len(args), 3)
            else None
        )
    )

# Walk class of a main-arm instruction.
def xa_air_opt_lv_u_class(ins, pb, fx):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    if (al_eq(xa_air_opt_licm_op_class(op), sym("pure")) and (not al_equal(op, "l.sym.addr"))):
        return sym("emit")
    elif al_truthy(xa_air_opt_lv_cmp_op_p(op)):
        return sym("emit")
    elif al_equal(op, "l.load"):
        if al_truthy(xa_air_opt_lv_u_lenld_p(args, pb, fx)):
            return sym("emit")
        else:
            return None
    elif al_equal(op, "l.loadx"):
        return sym("ld")
    elif al_equal(op, "l.storex"):
        if (al_num_eq(xa_list_len(args), 6) and
            pairp(nth(0, args)) and
            al_eq(head(nth(0, args)), sym("imm-type")) and
            al_truthy(xa_air_opt_licm_str_in_p(str(nth(1, nth(0, args))), ["f64", "i64", "i32", "i16", "i8", "f32"]))):
            return sym("st")
        else:
            return None
    elif (al_equal(op, "call.rt") and al_equal(xa_air_v_callee_name(args), "rt_w1d_vec_writable")):
        return sym("wr")
    elif al_truthy(xa_air_opt_licm_sandbox_tc_p(op, args)):
        return sym("sb")
    else:
        return None

# Walk state #(env pb items lds sts chks taken n la lar) with field `i` replaced by `v`.
def xa_air_opt_lv_u_ws(ws, i: int, v):
    return [
        (v if al_num_eq(i, 0) else ws[0]),
        (v if al_num_eq(i, 1) else ws[1]),
        (v if al_num_eq(i, 2) else ws[2]),
        (v if al_num_eq(i, 3) else ws[3]),
        (v if al_num_eq(i, 4) else ws[4]),
        (v if al_num_eq(i, 5) else ws[5]),
        (v if al_num_eq(i, 6) else ws[6]),
        (v if al_num_eq(i, 7) else ws[7]),
        (v if al_num_eq(i, 8) else ws[8]),
        (v if al_num_eq(i, 9) else ws[9])
    ]

# Appends main-arm instruction `ins` of class `cls` to the walk state.
def xa_air_opt_lv_u_inst(ins, cls, ws, fx):
    ds = xa_air_inst_dsts(ins)
    if (al_eq(cls, sym("wr")) or al_eq(cls, sym("sb"))):
        if (pairp(ds) and (tail(ds) is None)):
            return xa_air_opt_lv_u_ws(ws, 0, map_put(ws[0], nth(0, head(ds)), [sym("imm-i"), (1 if al_eq(cls, sym("wr")) else 0)]))
        else:
            return None
    else:
        r = xa_air_opt_loop_name_vals(ds, fx, ws[0], ws[6])
        si = xa_air_opt_subst_inst(ins, ws[0])
        ni = xa_air_mk_inst(
            xa_air_opt_loop_ren_ds(xa_air_inst_dsts(si), head(r), None),
            xa_air_inst_op(si),
            xa_air_inst_args(si),
            xa_air_inst_facts(si),
            xa_air_inst_src(si),
            xa_air_inst_attrs(si)
        )
        pos = ws[7]
        return [
            head(r),
            ws[1],
            cons(cons(cls, ni), ws[2]),
            (
                map_put(ws[3], nth(0, head(ds)), cons(pos, ins))
                if (al_eq(cls, sym("ld")) and pairp(ds))
                else ws[3]
            ),
            (cons(cons(pos, ins), ws[4]) if al_eq(cls, sym("st")) else ws[4]),
            ws[5],
            tail(r),
            al_wrap((pos + 1)),
            ws[8],
            ws[9]
        ]

# Appends the instructions.
def xa_air_opt_lv_u_insts(insts, i: int, n: int, ws, fx):
    if (i >= n):
        return ws
    else:
        ins = al_vec_ref(insts, i)
        cls = xa_air_opt_lv_u_class(ins, ws[1], fx)
        w1 = (None if (cls is None) else xa_air_opt_lv_u_inst(ins, cls, ws, fx))
        if (w1 is None):
            return None
        else:
            return xa_air_opt_lv_u_insts(insts, al_wrap((i + 1)), n, w1, fx)

# Byte width of a supported SLP vector element type (`f64`/`i64` = 8, `f32`/`i32` = 4, `i8` = 1), else 0.
# local
def xa_air_opt_lv_eb(ety):
    if (al_equal(ety, "f64") or al_equal(ety, "i64")):
        return 8
    elif (al_equal(ety, "f32") or al_equal(ety, "i32")):
        return 4
    elif al_equal(ety, "i8"):
        return 1
    else:
        return 0

# 128-bit lane count of a supported SLP vector element type (`f64`/`i64` = 2, `f32`/`i32` = 4, `i8` = 16), else 0.
# local
def xa_air_opt_lv_vf(ety):
    if (al_equal(ety, "f64") or al_equal(ety, "i64")):
        return 2
    elif (al_equal(ety, "f32") or al_equal(ety, "i32")):
        return 4
    elif al_equal(ety, "i8"):
        return 16
    else:
        return 0

# Map of `pwfc-<name>` proven-writable flag header parameter names of header block `hblk`.
# local
def xa_air_opt_lv_u_pwf_map(hps, attrs, m):
    if (hps is None):
        return m
    elif al_truthy(xa_air_opt_licm_tag_p(attrs, ("pwfc-" + nth(0, head(hps))))):
        return xa_air_opt_lv_u_pwf_map(tail(hps), attrs, map_put(m, nth(0, head(hps)), True))
    else:
        return xa_air_opt_lv_u_pwf_map(tail(hps), attrs, m)

# True when block `bid` is a pure check-only PWF slow-check chain (`sandbox != 2` / `rt_w1d_vec_writable`, cold fail)
# joining directly into `fnm` within `steps` blocks (no loads or stores).
# local
def xa_air_opt_lv_u_pwf_ok_p(bid: int, fnm, pb, fx, steps: int):
    if (steps <= 0):
        return None
    else:
        blk = al_vec_ref(fx[0], bid)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        args = (None if (term is None) else xa_air_term_args(term))
        if (not ((xa_air_blk_params(blk) is None) and
            (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) and
            al_truthy(xa_air_opt_lv_u_pwf_insts_p(insts, 0, al_len(insts), pb, fx)) and
            (not (term is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(args), 3) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, args))) and
            al_truthy(xa_air_opt_loop_ref_p(nth(1, args))) and
            (nth(2, nth(1, args)) is None) and
            al_truthy(xa_air_opt_loop_ref_p(nth(2, args))))):
            return None
        else:
            fi = fx[1].get(nth(1, nth(2, args)))
            ck = xa_air_opt_lv_u_chk(nth(0, args), pb, fx)
            tnm = nth(1, nth(1, args))
            if (not (numberp(fi) and
                al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], fi)), "cold")) and
                pairp(ck) and
                (al_eq(head(ck), sym("s")) or al_eq(head(ck), sym("w"))))):
                return None
            elif al_equal(tnm, fnm):
                return True
            else:
                ti = fx[1].get(tnm)
                return (xa_air_opt_lv_u_pwf_ok_p(ti, fnm, pb, fx, al_wrap((steps - 1))) if numberp(ti) else None)

# True when every instruction.
# local
def xa_air_opt_lv_u_pwf_insts_p(insts, i: int, n: int, pb, fx):
    if (i >= n):
        return True
    else:
        cls = xa_air_opt_lv_u_class(al_vec_ref(insts, i), pb, fx)
        if (al_eq(cls, sym("emit")) or al_eq(cls, sym("wr")) or al_eq(cls, sym("sb"))):
            return xa_air_opt_lv_u_pwf_insts_p(insts, al_wrap((i + 1)), n, pb, fx)
        else:
            return None

# Check record of hot-path branch condition `c`.
def xa_air_opt_lv_u_chk(c, pb, fx):
    cop = xa_air_opt_loop_def_op(c, fx)
    ca = xa_air_opt_loop_def_args(c, fx)
    c0 = (nth(0, ca) if al_num_eq(xa_list_len(ca), 2) else None)
    w = (xa_air_opt_loop_def(nth(1, c0), fx) if al_truthy(xa_air_opt_licm_var_p(c0)) else None)
    wop = ("" if (w is None) else xa_air_opt_licm_opstr(xa_air_inst_op(w)))
    wa = (None if (w is None) else xa_air_inst_args(w))
    if (not al_num_eq(xa_list_len(ca), 2)):
        return None
    elif al_equal(cop, "l.ult"):
        return [sym("b"), nth(0, ca), nth(1, ca)]
    elif (al_equal(cop, "l.ge") and al_equal(nth(1, ca), [sym("imm-i"), -2147483648])):
        return [sym("r32-lo"), xa_air_opt_lv_u_res(nth(0, ca), pb, 0)]
    elif (al_equal(cop, "l.le") and al_equal(nth(1, ca), [sym("imm-i"), 2147483647])):
        return [sym("r32-hi"), xa_air_opt_lv_u_res(nth(0, ca), pb, 0)]
    elif (al_equal(cop, "l.ule") and al_equal(nth(1, ca), [sym("imm-i"), 255])):
        return [sym("r8"), xa_air_opt_lv_u_res(nth(0, ca), pb, 0)]
    elif (not al_equal(cop, "l.ne")):
        return None
    elif (al_equal(nth(1, ca), [sym("imm-i"), 0]) and
        al_equal(wop, "call.rt") and
        al_equal(xa_air_v_callee_name(wa), "rt_w1d_vec_writable") and
        al_num_eq(xa_list_len(wa), 2) and
        al_equal(xa_air_opt_loop_def_op(nth(1, wa), fx), "l.sub") and
        al_equal(nth(1, xa_air_opt_loop_def_args(nth(1, wa), fx)), [sym("imm-i"), 5]) and
        al_equal(xa_air_opt_loop_def_op(nth(0, xa_air_opt_loop_def_args(nth(1, wa), fx)), fx), "l.val.bits")):
        return [
            sym("w"),
            xa_air_opt_lv_u_res(head(xa_air_opt_loop_def_args(nth(0, xa_air_opt_loop_def_args(nth(1, wa), fx)), fx)), pb, 0)
        ]
    elif (al_equal(nth(1, ca), [sym("imm-i"), 2]) and
        (not (w is None)) and
        al_truthy(xa_air_opt_licm_sandbox_tc_p(wop, wa))):
        return [sym("s")]
    else:
        return None

# Hot-path successor of main-arm block `blk`.
def xa_air_opt_lv_u_next(blk, pb, pwfm, fx):
    term = xa_air_blk_term(blk)
    op = ("" if (term is None) else xa_air_opt_licm_opstr(xa_air_term_op(term)))
    args = (None if (term is None) else xa_air_term_args(term))
    if (al_equal(op, "jump") and
        al_num_eq(xa_list_len(args), 1) and
        al_truthy(xa_air_opt_loop_ref_p(head(args)))):
        return cons(head(args), None)
    elif (not (al_equal(op, "br") and
        al_num_eq(xa_list_len(args), 3) and
        al_truthy(xa_air_opt_licm_var_p(nth(0, args))) and
        al_truthy(xa_air_opt_loop_ref_p(nth(1, args))) and
        al_truthy(xa_air_opt_loop_ref_p(nth(2, args))))):
        return None
    else:
        fi = fx[1].get(nth(1, nth(2, args)))
        ck = xa_air_opt_lv_u_chk(nth(0, args), pb, fx)
        if (numberp(fi) and
            (not (ck is None)) and
            al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], fi)), "cold"))):
            return cons(nth(1, args), ck)
        elif ((al_len(pwfm) > 0) and
            (nth(2, nth(1, args)) is None) and
            (nth(2, nth(2, args)) is None) and
            al_equal(xa_air_opt_loop_def_op(nth(0, args), fx), "l.eq") and
            al_truthy((
                lambda ea:
                    (
                        (
                            (
                                lambda rv:
                                    (al_bool((nth(1, rv) in pwfm)) if al_truthy(xa_air_opt_licm_var_p(rv)) else None)
                            )(xa_air_opt_lv_u_res(nth(0, ea), pb, 0))
                            if al_equal(nth(1, ea), [sym("imm-i"), 0])
                            else None
                        )
                        if al_num_eq(xa_list_len(ea), 2)
                        else None
                    )
            )(xa_air_opt_loop_def_args(nth(0, args), fx)))):
            ti = fx[1].get(nth(1, nth(1, args)))
            if (numberp(ti) and al_truthy(xa_air_opt_lv_u_pwf_ok_p(ti, nth(1, nth(2, args)), pb, fx, 2))):
                return cons(nth(1, args), None)
            else:
                return None
        else:
            return None

# Binds hot-path block parameters `ps` to edge arguments `as`, resolved through the bindings, in both the binding map
# and the rename environment: returns the state or nil on an arity mismatch.
def xa_air_opt_lv_u_bind(ps, as_, ws):
    if ((ps is None) and (as_ is None)):
        return ws
    elif ((ps is None) or (as_ is None)):
        return None
    else:
        ra = xa_air_opt_lv_u_res(head(as_), ws[1], 0)
        pn = nth(0, head(ps))
        return xa_air_opt_lv_u_bind(tail(ps), tail(as_), xa_air_opt_lv_u_ws(xa_air_opt_lv_u_ws(ws, 0, map_put(ws[0], pn, xa_air_opt_subst_op(ra, ws[0]))), 1, map_put(ws[1], pn, ra)))

# Resolved (through the bindings) or renamed (through the environment) forms of the operands `as`.
def xa_air_opt_lv_u_args(as_, ws, ren, acc):
    if (as_ is None):
        return reverse(acc)
    else:
        ra = xa_air_opt_lv_u_res(head(as_), ws[1], 0)
        return xa_air_opt_lv_u_args(tail(as_), ws, ren, cons((xa_air_opt_subst_op(ra, ws[0]) if al_truthy(ren) else ra), acc))

# Walks the hot path of the main arm from block `b` up to the main latch's jump to the header (at most 160 blocks and
# 400 instructions): returns the final state carrying the resolved and renamed latch arguments, or nil.
def xa_air_opt_lv_u_walk(b: int, ws, lp, pwfm, fx, steps: int):
    if ((steps > 160) or
        (ws[7] > 400) or
        (not (b in lp[1])) or
        al_num_eq(b, lp[0]) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], b)), "cold"))):
        return None
    else:
        blk = al_vec_ref(fx[0], b)
        w1 = xa_air_opt_lv_u_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), ws, fx)
        nx = (None if (w1 is None) else xa_air_opt_lv_u_next(blk, w1[1], pwfm, fx))
        ref = (None if (nx is None) else head(nx))
        tid = (None if (ref is None) else fx[1].get(nth(1, ref)))
        if (ref is None):
            return None
        elif al_equal(nth(1, ref), lp[5]):
            if (al_num_eq(b, lp[3]) and (tail(nx) is None)):
                return xa_air_opt_lv_u_ws(xa_air_opt_lv_u_ws(w1, 8, xa_air_opt_lv_u_args(nth(2, ref), w1, None, None)), 9, xa_air_opt_lv_u_args(nth(2, ref), w1, True, None))
            else:
                return None
        elif (not numberp(tid)):
            return None
        else:
            w2 = xa_air_opt_lv_u_bind(xa_air_blk_params(al_vec_ref(fx[0], tid)), nth(2, ref), (w1 if (tail(nx) is None) else xa_air_opt_lv_u_ws(w1, 5, cons(tail(nx), w1[5]))))
            if (w2 is None):
                return None
            else:
                return xa_air_opt_lv_u_walk(tid, w2, lp, pwfm, fx, al_wrap((steps + 1)))

# Runs the hot-path walk of the main arm (the header's instructions, then T onwards) with initial rename environment
# `env0` and name map `taken`: returns the final walk state or nil.
def xa_air_opt_lv_u_run(lp, iv, fx, env0, taken):
    hblk = al_vec_ref(fx[0], lp[0])
    pwfm = xa_air_opt_lv_u_pwf_map(xa_air_blk_params(hblk), xa_air_blk_attrs(hblk), {})
    w0 = [env0, {}, None, {}, None, None, taken, 0, None, None]
    w1 = xa_air_opt_lv_u_insts(xa_air_blk_insts(hblk), 0, al_len(xa_air_blk_insts(hblk)), w0, fx)
    tref = iv[6]
    ti = fx[1].get(nth(1, tref))
    w2 = (
        None
        if ((w1 is None) or (not numberp(ti)))
        else xa_air_opt_lv_u_bind(xa_air_blk_params(al_vec_ref(fx[0], ti)), nth(2, tref), w1)
    )
    if (w2 is None):
        return None
    else:
        return xa_air_opt_lv_u_walk(ti, w2, lp, pwfm, fx, 0)

# Count of `pwfc-` header parameters whose resolved latch argument is `(imm-i 1)` (excluding IV `pidx`).
# local
def xa_air_opt_lv_u_pwf_cnt(hps, la, k: int, pidx: int, pwfm, n: int):
    if ((hps is None) or (la is None)):
        return n
    elif ((not al_num_eq(k, pidx)) and
        (nth(0, head(hps)) in pwfm) and
        al_equal(head(la), [sym("imm-i"), 1])):
        return xa_air_opt_lv_u_pwf_cnt(tail(hps), tail(la), al_wrap((k + 1)), pidx, pwfm, al_wrap((n + 1)))
    else:
        return xa_air_opt_lv_u_pwf_cnt(tail(hps), tail(la), al_wrap((k + 1)), pidx, pwfm, n)

# Header-parameter map of the names the resolved main latch arguments `la` pass back unchanged (the IV excluded).
def xa_air_opt_lv_u_hinv(hps, la, k: int, pidx: int, m):
    if ((hps is None) or (la is None)):
        return m
    elif ((not al_num_eq(k, pidx)) and al_equal(head(la), [sym("var"), nth(0, head(hps))])):
        return xa_air_opt_lv_u_hinv(tail(hps), tail(la), al_wrap((k + 1)), pidx, map_put(m, nth(0, head(hps)), True))
    else:
        return xa_air_opt_lv_u_hinv(tail(hps), tail(la), al_wrap((k + 1)), pidx, m)

# Materializes main-arm operand `a` in the dispatch (context #(lp fx am pb ivname tagged hinv)) with the raw IV.
def xa_air_opt_lv_ev(a, cx, xv, ms, flags, d: int):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    dkey = (
        (nth(1, r) + ("@" + str(xv)))
        if (al_truthy(xa_air_opt_licm_var_p(r)) and (not (xv is None)))
        else ""
    )
    if (not al_truthy(xa_air_opt_licm_var_p(r))):
        return [r, ms, flags, None]
    elif (d > 20):
        return None
    elif (nth(1, r) in ms[2]):
        return [ms[2].get(nth(1, r)), ms, flags, None]
    elif (dkey in ms[2]):
        return [ms[2].get(dkey), ms, flags, True]
    else:
        return xa_air_opt_lv_ev_var(nth(1, r), cx, xv, ms, flags, d)

# Variable case of xa-air-opt-lv-ev: outside values stay, hot-invariant header parameters read the dispatch copies,
# an untagged IV reads `xv`, and main-arm instructions go to xa-air-opt-lv-ev-ins.
def xa_air_opt_lv_ev_var(vn, cx, xv, ms, flags, d: int):
    lp = cx[0]
    fx = cx[1]
    site = xa_air_opt_licm_site(vn, fx[2], fx[0])
    if (site is None):
        return None
    elif (not (nth(0, site) in lp[1])):
        return [[sym("var"), vn], ms, flags, None]
    elif (not (nth(1, site) is None)):
        return xa_air_opt_lv_ev_ins(nth(1, site), cx, xv, ms, flags, d)
    elif (not al_num_eq(nth(0, site), lp[0])):
        return None
    elif al_equal(vn, cx[4]):
        if (al_truthy(cx[5]) or (xv is None)):
            return None
        else:
            return [xv, ms, flags, True]
    elif (vn in cx[6]):
        return [cx[2].get(vn), ms, flags, None]
    else:
        return None

# Instruction case of xa-air-opt-lv-ev (one non-pointer, non-`b1` result).
def xa_air_opt_lv_ev_ins(ins, cx, xv, ms, flags, d: int):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    dty = (nth(1, head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
    if (not (stringp(dty) and (not al_equal(dty, "ptr")) and (not al_equal(dty, "b1")))):
        return None
    elif (al_equal(op, "l.val.bits") and
        al_truthy(cx[5]) and
        al_equal(xa_air_opt_lv_u_res(head(args), cx[3], 0), [sym("var"), cx[4]])):
        if (xv is None):
            return None
        else:
            return [xv, ms, flags, True]
    elif ((al_eq(xa_air_opt_licm_op_class(op), sym("pure")) and (not al_equal(op, "l.sym.addr"))) or
        (al_equal(op, "l.load") and al_truthy(xa_air_opt_lv_u_lenld_p(args, cx[3], cx[1])))):
        r = xa_air_opt_lv_ev_args(args, cx, xv, ms, flags, d, None, 0, 0, -1)
        if (r is None):
            return None
        else:
            return xa_air_opt_lv_ev_op(op, nth(0, head(ds)), dty, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), ("" if (xv is None) else (nth(0, head(ds)) + ("@" + str(xv)))), cx[1])
    else:
        return None

# Materializes an operand list for xa-air-opt-lv-ev: (list ops ms flags ndep dpos), with ndep the number of
# IV-dependent operands and dpos the index of the last one, or nil.
def xa_air_opt_lv_ev_args(args, cx, xv, ms, flags, d: int, acc, k: int, ndep: int, dpos: int):
    if (args is None):
        return [reverse(acc), ms, flags, ndep, dpos]
    else:
        r = xa_air_opt_lv_ev(head(args), cx, xv, ms, flags, al_wrap((d + 1)))
        if (r is None):
            return None
        else:
            return xa_air_opt_lv_ev_args(tail(args), cx, xv, nth(1, r), nth(2, r), d, cons(nth(0, r), acc), al_wrap((k + 1)), (al_wrap((ndep + 1)) if al_truthy(nth(3, r)) else ndep), (k if al_truthy(nth(3, r)) else dpos))

# Small constant factor (|c| in 1..64) of a `l.mul` with its other operand at `dpos`, or 2^s of `l.shl` by 0 <= s <= 6.
def xa_air_opt_lv_ev_factor(op, ops, dpos: int):
    c = xa_air_opt_loop_imm(nth((1 if al_num_eq(dpos, 0) else 0), ops))
    if (not numberp(c)):
        return None
    elif al_equal(op, "l.shl"):
        if (al_num_eq(dpos, 0) and (c >= 0) and (c <= 6)):
            return al_wrap((1 << (c & 63)))
        else:
            return None
    elif al_equal(op, "l.mul"):
        if ((c >= -64) and (c <= 64) and (not al_num_eq(c, 0))):
            return c
        else:
            return None
    else:
        return None

# Emits one evaluated instruction for xa-air-opt-lv-ev.
def xa_air_opt_lv_ev_op(op, dn, dty, ops, ms, flags, ndep: int, dpos: int, dkey, fx):
    fac = (xa_air_opt_lv_ev_factor(op, ops, dpos) if al_num_eq(ndep, 1) else None)
    e = ((lambda e0: [head(e0), None, tail(e0)])(xa_air_opt_loop_emit(ms, dn, dty, op, ops, fx)) if al_num_eq(ndep, 0) else (None if (not (al_num_eq(ndep, 1) and al_equal(dty, "i64"))) else (xa_air_opt_loop_emit2(ms, dn, "i64", "lv_of", "b1", (op + ".ovf"), ops, fx) if (al_equal(op, "l.add") or al_equal(op, "l.sub")) else ((lambda e0: [head(e0), None, tail(e0)])(xa_air_opt_loop_emit(ms, dn, "i64", op, ops, fx)) if (al_equal(op, "l.sar") and al_num_eq(dpos, 0) and numberp(xa_air_opt_loop_imm(nth(1, ops)))) else (xa_air_opt_loop_emit2(
        ms,
        dn,
        "i64",
        "lv_of",
        "b1",
        "l.mul.ovf",
        [nth(dpos, ops), [sym("imm-i"), fac]],
        fx
    ) if numberp(fac) else None)))))
    m2 = (None if (e is None) else nth(2, e))
    if (e is None):
        return None
    else:
        return [
            nth(0, e),
            [m2[0], m2[1], map_put(m2[2], (dn if al_num_eq(ndep, 0) else dkey), nth(0, e))],
            (flags if (nth(1, e) is None) else cons(nth(1, e), flags)),
            al_bool((ndep > 0))
        ]

# One condition `no flag of fs is set` (their zero-extensions or-ed together and compared with 0) added to `conds`:
# returns (conds . ms).
def xa_air_opt_lv_u_noflags(fs, ms, fx, conds):
    if (fs is None):
        return cons(conds, ms)
    else:
        o = xa_air_opt_loop_fold("l.or", fs, ms, fx)
        e = xa_air_opt_loop_emit(tail(o), "lv_nf", "b1", "l.eq", [head(o), [sym("imm-i"), 0]], fx)
        return cons(cons(head(e), conds), tail(e))

# Structural key of main-arm operand `a`: immediates as is, outside values and parameters by name, pure ops and
# length words of the main arm as (op keys...), anything else by name.
def xa_air_opt_lv_sk(a, cx, d: int):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    fx = cx[1]
    site = (xa_air_opt_licm_site(nth(1, r), fx[2], fx[0]) if al_truthy(xa_air_opt_licm_var_p(r)) else None)
    ins = (None if ((site is None) or (not (nth(0, site) in cx[0][1]))) else nth(1, site))
    op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
    if (not al_truthy(xa_air_opt_licm_var_p(r))):
        return r
    elif ((ins is None) or
        (d > 8) or
        (not ((al_eq(xa_air_opt_licm_op_class(op), sym("pure")) and (not al_equal(op, "l.sym.addr"))) or
            (al_equal(op, "l.load") and
                al_truthy(xa_air_opt_lv_u_lenld_p(xa_air_inst_args(ins), cx[3], fx)))))):
        return [sym("n"), nth(1, r)]
    else:
        return cons(op, xa_air_opt_lv_sks(xa_air_inst_args(ins), cx, al_wrap((d + 1)), None))

# Structural keys of an operand list (xa-air-opt-lv-sk).
def xa_air_opt_lv_sks(as_, cx, d: int, acc):
    if (as_ is None):
        return reverse(acc)
    else:
        return xa_air_opt_lv_sks(tail(as_), cx, d, cons(xa_air_opt_lv_sk(head(as_), cx, d), acc))

# Constant `c` when |c| < 2^20, else nil.
def xa_air_opt_lv_small(c):
    if (numberp(c) and (c < 1048576) and (c > -1048576)):
        return c
    else:
        return None

# Group record (key base s c n) of bounds check ('b I N).
def xa_air_opt_lv_u_bkey(ck, cx):
    r = xa_air_opt_lv_u_res(nth(1, ck), cx[3], 0)
    fx = cx[1]
    s = (
        al_equal(xa_air_opt_loop_def_op(r, fx), "l.sar") and
        al_equal(nth(1, xa_air_opt_loop_def_args(r, fx)), [sym("imm-i"), 3])
    )
    in_ = xa_air_opt_lv_u_res((head(xa_air_opt_loop_def_args(r, fx)) if al_truthy(s) else r), cx[3], 0)
    op = xa_air_opt_loop_def_op(in_, fx)
    ia = xa_air_opt_loop_def_args(in_, fx)
    c1 = (
        xa_air_opt_lv_small(xa_air_opt_loop_imm(nth(1, ia)))
        if al_num_eq(xa_list_len(ia), 2)
        else None
    )
    c0 = (
        xa_air_opt_lv_small(xa_air_opt_loop_imm(nth(0, ia)))
        if (al_equal(op, "l.add") and al_num_eq(xa_list_len(ia), 2))
        else None
    )
    bc = (cons(nth(0, ia), c1) if (al_equal(op, "l.add") and numberp(c1)) else (cons(nth(0, ia), al_wrap((0 - c1))) if (al_equal(op, "l.sub") and numberp(c1)) else (cons(nth(1, ia), c0) if numberp(c0) else cons(in_, 0))))
    return [
        str([xa_air_opt_lv_sk(head(bc), cx, 0), s, xa_air_opt_lv_sk(nth(2, ck), cx, 0)]),
        head(bc),
        s,
        tail(bc),
        nth(2, ck)
    ]

# Groups the bounds checks of `chks` by key: returns (groups . keys) with groups mapping a key to (base s n cmin
# cmax) and keys in first-seen order.
def xa_air_opt_lv_u_bgroups(chks, cx, gm, keys):
    if (chks is None):
        return cons(gm, keys)
    elif (not al_eq(head(head(chks)), sym("b"))):
        return xa_air_opt_lv_u_bgroups(tail(chks), cx, gm, keys)
    else:
        b = xa_air_opt_lv_u_bkey(head(chks), cx)
        k = nth(0, b)
        c = nth(3, b)
        old = gm.get(k)
        if (old is None):
            return xa_air_opt_lv_u_bgroups(tail(chks), cx, map_put(gm, k, [nth(1, b), nth(2, b), nth(4, b), c, c]), cons(k, keys))
        else:
            return xa_air_opt_lv_u_bgroups(tail(chks), cx, map_put(gm, k, [
                nth(0, old),
                nth(1, old),
                nth(2, old),
                (c if (c < nth(3, old)) else nth(3, old)),
                (c if (c > nth(4, old)) else nth(4, old))
            ]), keys)

# Index `base + c` (a plain wrapping add, as in the trace), untagged when `s`, at IV bits `xv`: returns (list opnd ms
# flags dep) or nil. The base itself is evaluated with flag-checked arithmetic.
def xa_air_opt_lv_u_bidx(base, s, c: int, cx, xv, ms, flags):
    fx = cx[1]
    rb = xa_air_opt_lv_ev(base, cx, xv, ms, flags, 0)
    ra = (rb if ((rb is None) or al_num_eq(c, 0)) else (
        lambda e:
            [head(e), tail(e), nth(2, rb), nth(3, rb)]
    )(xa_air_opt_loop_emit(nth(1, rb), "lv_bc", "i64", "l.add", [nth(0, rb), [sym("imm-i"), c]], fx)))
    if ((ra is None) or (not al_truthy(s))):
        return ra
    else:
        e = xa_air_opt_loop_emit(nth(1, ra), "lv_bs", "i64", "l.sar", [nth(0, ra), [sym("imm-i"), 3]], fx)
        return [head(e), tail(e), nth(2, ra), nth(3, ra)]

# Dispatch conditions of the bounds-check groups `keys` of `gm`, each with N invariant and below 2^58.
def xa_air_opt_lv_u_bconds(keys, gm, cx, x0, xl, ms, conds, flags):
    if (keys is None):
        return [conds, ms, flags]
    else:
        g = gm.get(head(keys))
        fx = cx[1]
        rn = xa_air_opt_lv_ev(nth(2, g), cx, None, ms, flags, 0)
        cb = (
            None
            if ((rn is None) or al_truthy(nth(3, rn)))
            else xa_air_opt_loop_emit(
                nth(1, rn),
                "lv_nb",
                "b1",
                "l.ult",
                [nth(0, rn), [sym("imm-i"), 288230376151711744]],
                fx
            )
        )
        bn = xa_air_opt_lv_cn(nth(0, g), cx, 0)
        dv = (xa_air_opt_lv_dv(head(bn), cx, 8, 0) if pairp(bn) else None)
        l0 = (
            None
            if (cb is None)
            else xa_air_opt_lv_u_bidx(nth(0, g), nth(1, g), nth(3, g), cx, x0, tail(cb), nth(2, rn))
        )
        h0 = (
            None
            if (l0 is None)
            else xa_air_opt_lv_u_bidx(nth(0, g), nth(1, g), nth(4, g), cx, x0, nth(1, l0), nth(2, l0))
        )
        dep = (al_or(nth(3, l0), lambda: nth(3, h0)) if (not (h0 is None)) else None)
        l1 = (
            xa_air_opt_lv_u_bidx(nth(0, g), nth(1, g), nth(3, g), cx, xl, nth(1, h0), nth(2, h0))
            if al_truthy(dep)
            else h0
        )
        h1 = (
            xa_air_opt_lv_u_bidx(nth(0, g), nth(1, g), nth(4, g), cx, xl, nth(1, l1), nth(2, l1))
            if (al_truthy(dep) and (not (l1 is None)))
            else l1
        )
        is_ = (None if (h1 is None) else ([nth(0, l0), nth(0, h0)] if (not al_truthy(dep)) else ([nth(0, l0), nth(0, h1)] if (numberp(dv) and (dv > 0)) else ([nth(0, l1), nth(0, h0)] if (numberp(dv) and (dv < 0)) else [nth(0, l0), nth(0, h0), nth(0, l1), nth(0, h1)]))))
        if (is_ is None):
            return None
        else:
            cs = xa_air_opt_lv_u_ults(is_, nth(0, rn), nth(1, h1), fx, cons(head(cb), conds))
            return xa_air_opt_lv_u_bconds(tail(keys), gm, cx, x0, xl, tail(cs), head(cs), nth(2, h1))

# Conditions `(l.ult i n)` for every index operand of `is` (duplicates skipped): returns (conds . ms).
def xa_air_opt_lv_u_ults(is_, n, ms, fx, conds):
    if (is_ is None):
        return cons(conds, ms)
    elif al_truthy(xa_air_opt_lv_mem_op_p(head(is_), tail(is_))):
        return xa_air_opt_lv_u_ults(tail(is_), n, ms, fx, conds)
    else:
        e = xa_air_opt_loop_emit(ms, "lv_bk", "b1", "l.ult", [head(is_), n], fx)
        return xa_air_opt_lv_u_ults(tail(is_), n, tail(e), fx, cons(head(e), conds))

# One `rt_w1d_vec_writable` probe per stored vector of the 'w checks in `chks` (keyed in `seen`), emitted before any
# raw pointer bits are taken; then one sandbox test when an 's check exists. Returns (conds . ms) or nil.
def xa_air_opt_lv_u_wchks(chks, cx, ms, conds, seen):
    if (chks is None):
        if ("s" in seen):
            fx = cx[1]
            sb = xa_air_opt_loop_emit(
                ms,
                "lv_sb",
                "i64",
                "l.tc.load",
                [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
                fx
            )
            cs = xa_air_opt_loop_emit(tail(sb), "lv_ns", "b1", "l.ne", [head(sb), [sym("imm-i"), 2]], fx)
            return cons(cons(head(cs), conds), tail(cs))
        else:
            return cons(conds, ms)
    else:
        ck = head(chks)
        fx = cx[1]
        key = ("w:" + str(nth(1, ck)))
        if al_eq(head(ck), sym("s")):
            return xa_air_opt_lv_u_wchks(tail(chks), cx, ms, conds, map_put(seen, "s", True))
        elif ((not al_eq(head(ck), sym("w"))) or (key in seen)):
            return xa_air_opt_lv_u_wchks(tail(chks), cx, ms, conds, seen)
        else:
            rd = xa_air_opt_lv_ev(nth(1, ck), cx, None, ms, None, 0)
            bits = (
                None
                if ((rd is None) or al_truthy(nth(3, rd)))
                else xa_air_opt_loop_emit(nth(1, rd), "lv_d0", "i64", "l.val.bits", [nth(0, rd)], fx)
            )
            dp = (
                None
                if (bits is None)
                else xa_air_opt_loop_emit(tail(bits), "lv_dp", "i64", "l.sub", [head(bits), [sym("imm-i"), 5]], fx)
            )
            wr = (
                None
                if (dp is None)
                else xa_air_opt_loop_emit(
                    tail(dp),
                    "lv_wr",
                    "i64",
                    "call.rt",
                    [[sym("imm-sym"), "rt_w1d_vec_writable"], head(dp)],
                    fx
                )
            )
            cw = (
                None
                if (wr is None)
                else xa_air_opt_loop_emit(tail(wr), "lv_cw", "b1", "l.ne", [head(wr), [sym("imm-i"), 0]], fx)
            )
            if (cw is None):
                return None
            else:
                return xa_air_opt_lv_u_wchks(tail(chks), cx, tail(cw), cons(head(cw), conds), map_put(seen, key, True))

# Tail-recursive worklist proof that every `(opnd tag-p depth)` item in `wl` stays inside signed `i32`.
# local
def xa_air_opt_lv_in_range_p(wl, is_u8, cx, lds, acc):
    if (wl is None):
        return cons(True, acc)
    else:
        it = head(wl)
        r = xa_air_opt_lv_u_res(nth(0, it), cx[3], 0)
        tag_p = nth(1, it)
        d = nth(2, it)
        fx = cx[1]
        ev = (xa_air_opt_lv_ev(r, cx, None, xa_air_opt_loop_ms({}), None, 0) if (d < 10) else None)
        if (d > 10):
            return None
        elif (pairp(ev) and (nth(3, ev) is None)):
            return xa_air_opt_lv_in_range_p(tail(wl), is_u8, cx, lds, cons(cons(r, tag_p), acc))
        elif (not al_truthy(xa_air_opt_licm_var_p(r))):
            return None
        else:
            op = xa_air_opt_loop_def_op(r, fx)
            args = xa_air_opt_loop_def_args(r, fx)
            msk = (2040 if al_truthy(tag_p) else 255)
            if ((not al_truthy(tag_p)) and
                al_equal(op, "l.sar") and
                al_num_eq(xa_list_len(args), 2) and
                al_equal(nth(1, args), [sym("imm-i"), 3])):
                return xa_air_opt_lv_in_range_p(cons([nth(0, args), True, al_wrap((d + 1))], tail(wl)), is_u8, cx, lds, acc)
            elif (al_truthy(tag_p) and
                al_equal(op, "l.shl") and
                al_num_eq(xa_list_len(args), 2) and
                al_equal(nth(1, args), [sym("imm-i"), 3])):
                return xa_air_opt_lv_in_range_p(cons([nth(0, args), None, al_wrap((d + 1))], tail(wl)), is_u8, cx, lds, acc)
            elif (al_truthy(is_u8) and
                al_equal(op, "l.and") and
                al_num_eq(xa_list_len(args), 2) and
                (al_equal(xa_air_opt_loop_imm(nth(1, args)), msk) or
                    al_equal(xa_air_opt_loop_imm(nth(0, args)), msk))):
                return xa_air_opt_lv_in_range_p(tail(wl), is_u8, cx, lds, acc)
            elif ((not al_truthy(tag_p)) and
                al_equal(op, ("l.zext" if al_truthy(is_u8) else "l.sext")) and
                al_num_eq(xa_list_len(args), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(1, args))) and
                (nth(1, nth(1, args)) in lds) and
                al_equal(str(nth(1, nth(0, xa_air_inst_args(tail(lds.get(nth(1, nth(1, args)))))))), ("i8" if al_truthy(is_u8) else "i32"))):
                return xa_air_opt_lv_in_range_p(tail(wl), is_u8, cx, lds, acc)
            elif ((al_equal(op, "l.xor") or al_equal(op, "l.and") or al_equal(op, "l.or")) and
                al_num_eq(xa_list_len(args), 2)):
                return xa_air_opt_lv_in_range_p(cons(
                    [nth(0, args), tag_p, al_wrap((d + 1))],
                    cons([nth(1, args), tag_p, al_wrap((d + 1))], tail(wl))
                ), is_u8, cx, lds, acc)
            else:
                return None

# Emit D2 range checks for each `(op . tag-p)` scalar leaf of a proven `i32` (`is-u8 = nil`) or `u8` (`is-u8 = t`)
# expression: returns `(conds . ms)` or nil.
# local
def xa_air_opt_lv_u_rsc_chks(scs, is_u8, cx, ms, conds, seen):
    if (scs is None):
        return cons(conds, ms)
    else:
        sc = head(scs)
        key = (("ru8:" if al_truthy(is_u8) else "ri32:") + str(sc))
        fx = cx[1]
        if (key in seen):
            return xa_air_opt_lv_u_rsc_chks(tail(scs), is_u8, cx, ms, conds, seen)
        else:
            ri = xa_air_opt_lv_ev(head(sc), cx, None, ms, None, 0)
            if ((ri is None) or al_truthy(nth(3, ri))):
                return None
            else:
                tag_p = tail(sc)
                tl = (
                    xa_air_opt_loop_emit(nth(1, ri), "lv_tl", "i64", "l.and", [nth(0, ri), [sym("imm-i"), 7]], fx)
                    if al_truthy(tag_p)
                    else None
                )
                ct = (
                    xa_air_opt_loop_emit(tail(tl), "lv_tf", "b1", "l.eq", [head(tl), [sym("imm-i"), 0]], fx)
                    if al_truthy(tag_p)
                    else None
                )
                su = (
                    xa_air_opt_loop_emit(tail(ct), "lv_su", "i64", "l.sar", [nth(0, ri), [sym("imm-i"), 3]], fx)
                    if al_truthy(tag_p)
                    else cons(nth(0, ri), nth(1, ri))
                )
                cs0 = (cons(head(ct), conds) if al_truthy(tag_p) else conds)
                if al_truthy(is_u8):
                    cu = xa_air_opt_loop_emit(tail(su), "lv_r8", "b1", "l.ult", [head(su), [sym("imm-i"), 256]], fx)
                    return xa_air_opt_lv_u_rsc_chks(tail(scs), is_u8, cx, tail(cu), cons(head(cu), cs0), map_put(seen, key, True))
                else:
                    c1 = xa_air_opt_loop_emit(tail(su), "lv_r1", "b1", "l.ge", [head(su), [sym("imm-i"), -2147483648]], fx)
                    c2 = xa_air_opt_loop_emit(tail(c1), "lv_r2", "b1", "l.le", [head(su), [sym("imm-i"), 2147483647]], fx)
                    return xa_air_opt_lv_u_rsc_chks(tail(scs), is_u8, cx, tail(c2), cons(head(c2), cons(head(c1), cs0)), map_put(seen, key, True))

# Hoist or statically discharge every `'r32-lo`/`'r32-hi`/`'r8` value-range check in `chks` (SLP plans only): returns
# `(conds . ms)` or nil.
# local
def xa_air_opt_lv_u_rchks(chks, cx, lds, slp_p, ms, conds, seen):
    if (chks is None):
        return cons(conds, ms)
    else:
        ck = head(chks)
        k = head(ck)
        if (not (al_eq(k, sym("r32-lo")) or al_eq(k, sym("r32-hi")) or al_eq(k, sym("r8")))):
            return xa_air_opt_lv_u_rchks(tail(chks), cx, lds, slp_p, ms, conds, seen)
        elif (not al_truthy(slp_p)):
            return None
        else:
            is_u8 = al_eq(k, sym("r8"))
            pr = xa_air_opt_lv_in_range_p([[nth(1, ck), None, 0]], is_u8, cx, lds, None)
            if (pr is None):
                return None
            else:
                rc = xa_air_opt_lv_u_rsc_chks(tail(pr), is_u8, cx, ms, conds, seen)
                if (rc is None):
                    return None
                else:
                    return xa_air_opt_lv_u_rchks(tail(chks), cx, lds, slp_p, tail(rc), head(rc), seen)

# Hoists every recorded check of a trace into dispatch conditions.
def xa_air_opt_lv_u_hoist(chks, cx, x0, xl, ms, lds, slp_p):
    hw = xa_air_opt_lv_u_wchks(chks, cx, ms, None, {})
    hr = (None if (hw is None) else xa_air_opt_lv_u_rchks(chks, cx, lds, slp_p, tail(hw), head(hw), {}))
    gk = (None if (hr is None) else xa_air_opt_lv_u_bgroups(chks, cx, {}, None))
    hb = (
        None
        if (hr is None)
        else xa_air_opt_lv_u_bconds(reverse(tail(gk)), head(gk), cx, x0, xl, tail(hr), head(hr), None)
    )
    if (hb is None):
        return None
    else:
        return xa_air_opt_lv_u_noflags(nth(2, hb), nth(1, hb), cx[1], nth(0, hb))

# Canonical index form (root . c) of main-arm integer operand `a`, its value being root + c.
def xa_air_opt_lv_cn(a, cx, d: int):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    if numberp(xa_air_opt_loop_imm(r)):
        return cons(None, xa_air_opt_loop_imm(r))
    elif (not al_truthy(xa_air_opt_licm_var_p(r))):
        return None
    elif (d > 12):
        return cons([sym("v"), nth(1, r)], 0)
    else:
        return xa_air_opt_lv_cn_var(nth(1, r), cx, d)

# Variable case of xa-air-opt-lv-cn.
def xa_air_opt_lv_cn_var(vn, cx, d: int):
    fx = cx[1]
    site = xa_air_opt_licm_site(vn, fx[2], fx[0])
    ins = (None if (site is None) else nth(1, site))
    op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    two = al_bool(al_num_eq(xa_list_len(args), 2))
    if (site is None):
        return None
    elif (not (nth(0, site) in cx[0][1])):
        return cons([sym("o"), vn], 0)
    elif (ins is None):
        return cons([sym("hp"), vn], 0)
    elif (al_truthy(two) and al_equal(op, "l.add")):
        return xa_air_opt_lv_cn_comb(xa_air_opt_lv_cn(nth(0, args), cx, al_wrap((d + 1))), xa_air_opt_lv_cn(nth(1, args), cx, al_wrap((d + 1))), 1)
    elif (al_truthy(two) and al_equal(op, "l.sub")):
        return xa_air_opt_lv_cn_comb(xa_air_opt_lv_cn(nth(0, args), cx, al_wrap((d + 1))), xa_air_opt_lv_cn(nth(1, args), cx, al_wrap((d + 1))), -1)
    elif (al_truthy(two) and al_equal(op, "l.sar") and al_equal(xa_air_opt_loop_imm(nth(1, args)), 3)):
        return xa_air_opt_lv_cn_sar(xa_air_opt_lv_cn(nth(0, args), cx, al_wrap((d + 1))), cx)
    elif (al_equal(op, "l.val.bits") and pairp(args)):
        x = xa_air_opt_lv_cn(head(args), cx, al_wrap((d + 1)))
        if (pairp(x) and (not (head(x) is None)) and al_num_eq(tail(x), 0)):
            return cons([sym("bits"), head(x)], 0)
        else:
            return cons([sym("v"), vn], 0)
    else:
        return cons([sym("v"), vn], 0)

# Sum (sgn 1) or difference (sgn -1) of two canonical index forms, or nil.
def xa_air_opt_lv_cn_comb(x, y, sgn: int):
    if ((x is None) or (y is None)):
        return None
    elif (head(y) is None):
        return cons(head(x), al_wrap((tail(x) + al_wrap((sgn * tail(y))))))
    elif ((head(x) is None) and al_num_eq(sgn, 1)):
        return cons(head(y), al_wrap((tail(x) + tail(y))))
    else:
        return cons(
            [(sym("add") if al_num_eq(sgn, 1) else sym("sub")), head(x), head(y)],
            al_wrap((tail(x) + al_wrap((sgn * tail(y)))))
        )

# Split of an untagging `(l.sar x 3)` of a canonical form: (('sar r) . c/8) when c is a multiple of 8, since floor((r
# + 8k) / 8) = floor(r / 8) + k for the overflow-free indices the dispatch proves; else an opaque root.
def xa_air_opt_lv_cn_sar(x, cx):
    if (x is None):
        return None
    elif al_num_eq((tail(x) & 7), 0):
        return cons((None if (head(x) is None) else [sym("sar"), head(x)]), al_wrap((tail(x) // 8)))
    else:
        return cons([sym("sar3"), head(x), tail(x)], 0)

# True when every root of the worklist `wl` is a multiple of 8: raw bits of a `fix` value, or sums and differences.
def xa_air_opt_lv_m8_p(wl, cx):
    if (wl is None):
        return True
    else:
        r = head(wl)
        if (r is None):
            return xa_air_opt_lv_m8_p(tail(wl), cx)
        elif (al_eq(head(r), sym("add")) or al_eq(head(r), sym("sub"))):
            return xa_air_opt_lv_m8_p(cons(nth(1, r), cons(nth(2, r), tail(wl))), cx)
        elif (al_eq(head(r), sym("bits")) and
            pairp(nth(1, r)) and
            (al_eq(head(nth(1, r)), sym("hp")) or al_eq(head(nth(1, r)), sym("o"))) and
            al_truthy(xa_air_opt_licm_tag_p(xa_air_opt_licm_facts_of(nth(1, nth(1, r)), cx[1][2]), "fix"))):
            return xa_air_opt_lv_m8_p(tail(wl), cx)
        else:
            return None

# Byte position (root . c) of an `l.loadx`/`l.storex` address `base + idx * sc` relative to its base.
def xa_air_opt_lv_bpos(idx, sc: int, cx):
    x = xa_air_opt_lv_cn(idx, cx, 0)
    if (x is None):
        return None
    elif al_num_eq(sc, 1):
        return x
    elif al_num_eq(sc, 4):
        if (head(x) is None):
            return cons(None, al_wrap((4 * tail(x))))
        else:
            return cons([sym("x4"), head(x)], al_wrap((4 * tail(x))))
    elif (not al_num_eq(sc, 8)):
        return None
    elif (head(x) is None):
        return cons(None, al_wrap((8 * tail(x))))
    elif (al_eq(head(head(x)), sym("sar")) and al_truthy(xa_air_opt_lv_m8_p([nth(1, head(x))], cx))):
        return cons(nth(1, head(x)), al_wrap((8 * tail(x))))
    else:
        return cons([sym("x8"), head(x)], al_wrap((8 * tail(x))))

# Fields (ety vterm root cb sc off val idx) of a raw packed-vector `l.loadx`/`l.storex`.
def xa_air_opt_lv_mem(ins, cx):
    args = xa_air_inst_args(ins)
    st = al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.storex")
    ok = al_bool(al_num_eq(xa_list_len(args), (6 if al_truthy(st) else 5)))
    ety = (
        str(nth(1, nth(0, args)))
        if (al_truthy(ok) and pairp(nth(0, args)) and al_eq(head(nth(0, args)), sym("imm-type")))
        else ""
    )
    eb = xa_air_opt_lv_eb(ety)
    vt = (xa_air_opt_lv_cn(nth(1, args), cx, 0) if (al_truthy(ok) and (eb > 0)) else None)
    sc = (xa_air_opt_loop_imm(nth(3, args)) if (al_truthy(ok) and (eb > 0)) else None)
    off = (xa_air_opt_loop_imm(nth(4, args)) if (al_truthy(ok) and (eb > 0)) else None)
    sc_ok = (
        numberp(sc) and
        (al_bool(al_num_eq(sc, eb)) or (al_bool(al_num_eq(eb, 8)) and al_bool(al_num_eq(sc, 1))))
    )
    bp = (xa_air_opt_lv_bpos(nth(2, args), sc, cx) if al_truthy(sc_ok) else None)
    if ((eb > 0) and
        pairp(vt) and
        pairp(head(vt)) and
        al_num_eq(tail(vt), 0) and
        (al_eq(head(head(vt)), sym("o")) or
            (al_eq(head(head(vt)), sym("hp")) and (nth(1, head(vt)) in cx[6]))) and
        al_equal(xa_air_opt_licm_type_of(nth(1, head(vt)), cx[1][2]), "val") and
        pairp(bp) and
        numberp(off)):
        return [
            ety,
            head(vt),
            head(bp),
            al_wrap((tail(bp) + off)),
            sc,
            off,
            (nth(5, args) if al_truthy(st) else None),
            xa_air_opt_lv_u_res(nth(2, args), cx[3], 0)
        ]
    else:
        return None

# Build an `'l` trace-load leaf `(list 'l vterm root cb sc off pos idx load-nm)` for load variable `lnm` of type
# `ety`, or nil if `lnm` is not a matching trace load.
# local
def xa_air_opt_lv_vt_ld(lnm, cx, ety, lds):
    if (not (lnm in lds)):
        return None
    else:
        m = xa_air_opt_lv_mem(tail(lds.get(lnm)), cx)
        if (pairp(m) and al_equal(nth(0, m), ety)):
            return [
                sym("l"),
                nth(1, m),
                nth(2, m),
                nth(3, m),
                nth(4, m),
                nth(5, m),
                head(lds.get(lnm)),
                nth(7, m),
                lnm
            ]
        else:
            return None

# True when operand `r` is IV-free in `cx` (can be materialized in the dispatch block).
# local
def xa_air_opt_lv_vt_inv_p(r, cx):
    e = xa_air_opt_lv_ev(r, cx, None, xa_air_opt_loop_ms({}), None, 0)
    return (pairp(e) and al_bool((nth(3, e) is None)))

# Match one leaf of a widened `f32` op (`l.cvt.f64.f32` of a trace `f32` load, or an IV-free `f64` scalar guarded to
# exact `f32` round-trip in D2): returns `'l` or `('if32 r)` or nil.
# local
def xa_air_opt_lv_vt_f32_leaf(a, cx, lds):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    fx = cx[1]
    if (al_truthy(xa_air_opt_licm_var_p(r)) and
        al_equal(xa_air_opt_loop_def_op(r, fx), "l.cvt.f64.f32")):
        la = xa_air_opt_lv_u_res(head(xa_air_opt_loop_def_args(r, fx)), cx[3], 0)
        if al_truthy(xa_air_opt_licm_var_p(la)):
            return xa_air_opt_lv_vt_ld(nth(1, la), cx, "f32", lds)
        else:
            return None
    elif (((not al_truthy(xa_air_opt_licm_var_p(r))) or
            al_equal(xa_air_opt_licm_type_of(nth(1, r), fx[2]), "f64")) and
        al_truthy(xa_air_opt_lv_vt_inv_p(r, cx))):
        return [sym("if32"), r]
    else:
        return None

# Match one operand of an explicit `f32` `l.fma` (raw trace `f32` load or IV-free `f32`): returns `'l`, `('i r)`, or nil.
# local
def xa_air_opt_lv_vt_f32_raw(a, cx, lds):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    fx = cx[1]
    if (al_truthy(xa_air_opt_licm_var_p(r)) and (nth(1, r) in lds)):
        return xa_air_opt_lv_vt_ld(nth(1, r), cx, "f32", lds)
    elif (al_truthy(xa_air_opt_licm_var_p(r)) and
        al_equal(xa_air_opt_licm_type_of(nth(1, r), fx[2]), "f32") and
        al_truthy(xa_air_opt_lv_vt_inv_p(r, cx))):
        return [sym("i"), r]
    else:
        return None

# Value tree of a stored `f32` operand `a`: IV-free `f32` fill, direct/widened-narrowed `f32` copy, single widened
# `f64` op (`+`/`-`/`*`/`min`/`max`, zero double-rounding on `f32` leaves), or explicit `f32` `l.fma`.
# local
def xa_air_opt_lv_vt_f32(a, cx, lds):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    fx = cx[1]
    ty = (xa_air_opt_licm_type_of(nth(1, r), fx[2]) if al_truthy(xa_air_opt_licm_var_p(r)) else None)
    if (not al_equal(ty, "f32")):
        return None
    elif al_truthy(xa_air_opt_lv_vt_inv_p(r, cx)):
        return [sym("i"), r]
    elif (nth(1, r) in lds):
        return xa_air_opt_lv_vt_ld(nth(1, r), cx, "f32", lds)
    elif (al_equal(xa_air_opt_loop_def_op(r, fx), "l.fma") and
        al_num_eq(xa_list_len(xa_air_opt_loop_def_args(r, fx)), 3)):
        fa = xa_air_opt_loop_def_args(r, fx)
        x = xa_air_opt_lv_vt_f32_raw(nth(0, fa), cx, lds)
        y = (xa_air_opt_lv_vt_f32_raw(nth(1, fa), cx, lds) if al_truthy(x) else None)
        z = (xa_air_opt_lv_vt_f32_raw(nth(2, fa), cx, lds) if al_truthy(y) else None)
        if al_truthy(z):
            return [sym("f"), "v.fma", x, y, z]
        else:
            return None
    elif al_equal(xa_air_opt_loop_def_op(r, fx), "l.cvt.f32.f64"):
        w = xa_air_opt_lv_u_res(head(xa_air_opt_loop_def_args(r, fx)), cx[3], 0)
        wop = (xa_air_opt_loop_def_op(w, fx) if al_truthy(xa_air_opt_licm_var_p(w)) else "")
        wa = (xa_air_opt_loop_def_args(w, fx) if al_truthy(xa_air_opt_licm_var_p(w)) else None)
        if al_equal(wop, "l.cvt.f64.f32"):
            ld = xa_air_opt_lv_u_res(head(wa), cx[3], 0)
            if (al_truthy(xa_air_opt_licm_var_p(ld)) and (nth(1, ld) in lds)):
                ll = xa_air_opt_lv_vt_ld(nth(1, ld), cx, "f32", lds)
                if al_truthy(ll):
                    return [sym("o"), "v.add", ll, [sym("if32-nz")]]
                else:
                    return None
            elif (al_truthy(xa_air_opt_licm_var_p(ld)) and al_equal(xa_air_opt_loop_def_op(ld, fx), "l.fma")):
                return xa_air_opt_lv_vt_f32(ld, cx, lds)
            else:
                return None
        elif (al_num_eq(xa_list_len(wa), 2) and
            (al_equal(wop, "l.fadd") or
                al_equal(wop, "l.fsub") or
                al_equal(wop, "l.fmul") or
                al_equal(wop, "l.fmin") or
                al_equal(wop, "l.fmax"))):
            vop = xa_air_opt_lv_map_vop(wop, "f32")
            lx = xa_air_opt_lv_vt_f32_leaf(nth(0, wa), cx, lds)
            ly0 = xa_air_opt_lv_vt_f32_leaf(nth(1, wa), cx, lds)
            ly = (
                [sym("o"), "v.add", ly0, [sym("if32-nz")]]
                if (pairp(ly0) and
                    al_eq(head(ly0), sym("l")) and
                    (al_equal(vop, "v.min") or al_equal(vop, "v.max")))
                else ly0
            )
            if (al_truthy(vop) and al_truthy(lx) and al_truthy(ly)):
                return [sym("o"), vop, lx, ly]
            else:
                return None
        else:
            return None
    else:
        return None

# Value tree inside a peeled `i32` (`is-u8 = nil`) or `i8` (`is-u8 = t`) expression of `i64` ops.
# local
def xa_air_opt_lv_vt_subint(a, is_u8, tag_p, wrap_p, cx, lds, d: int):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    fx = cx[1]
    ety = ("i8" if al_truthy(is_u8) else "i32")
    if (d > 10):
        return None
    elif ((numberp(xa_air_opt_loop_imm(r)) or
            (al_truthy(xa_air_opt_licm_var_p(r)) and
                al_equal(xa_air_opt_licm_type_of(nth(1, r), fx[2]), "i64"))) and
        al_truthy(xa_air_opt_lv_vt_inv_p(r, cx))):
        return [
            (sym("ii32") if (not al_truthy(is_u8)) else (sym("ii8w") if al_truthy(wrap_p) else sym("ii8"))),
            r,
            tag_p
        ]
    elif (not al_truthy(xa_air_opt_licm_var_p(r))):
        return None
    else:
        op = xa_air_opt_loop_def_op(r, fx)
        args = xa_air_opt_loop_def_args(r, fx)
        if (al_truthy(tag_p) and
            al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(args), 2) and
            al_equal(nth(1, args), [sym("imm-i"), 3])):
            return xa_air_opt_lv_vt_subint(nth(0, args), is_u8, None, wrap_p, cx, lds, al_wrap((d + 1)))
        elif ((not al_truthy(tag_p)) and
            al_equal(op, ("l.zext" if al_truthy(is_u8) else "l.sext")) and
            al_num_eq(xa_list_len(args), 2)):
            la = xa_air_opt_lv_u_res(nth(1, args), cx[3], 0)
            if al_truthy(xa_air_opt_licm_var_p(la)):
                return xa_air_opt_lv_vt_ld(nth(1, la), cx, ety, lds)
            else:
                return None
        elif (al_truthy(is_u8) and
            (not al_truthy(wrap_p)) and
            al_num_eq(d, 0) and
            al_equal(op, "l.and") and
            al_num_eq(xa_list_len(args), 2) and
            al_truthy((
                lambda msk:
                    (
                        al_equal(xa_air_opt_loop_imm(nth(1, args)), msk) or
                        al_equal(xa_air_opt_loop_imm(nth(0, args)), msk)
                    )
            )((2040 if al_truthy(tag_p) else 255)))):
            msk = (2040 if al_truthy(tag_p) else 255)
            in_ = (nth(0, args) if al_equal(xa_air_opt_loop_imm(nth(1, args)), msk) else nth(1, args))
            if al_equal(xa_air_opt_loop_def_op(in_, fx), "l.add"):
                return xa_air_opt_lv_vt_subint(in_, True, tag_p, True, cx, lds, al_wrap((d + 1)))
            else:
                return None
        elif (al_num_eq(xa_list_len(args), 2) and
            (al_equal(op, "l.xor") or
                al_equal(op, "l.and") or
                al_equal(op, "l.or") or
                (al_truthy(is_u8) and al_truthy(wrap_p) and al_equal(op, "l.add")))):
            return xa_air_opt_lv_vt_subint_bin(op, args, ety, is_u8, tag_p, wrap_p, cx, lds, d)
        else:
            return None

# Mutual helper for binary ops inside `xa-air-opt-lv-vt-subint` (keeps `vt-subint` free of non-tail self-recursion).
# local
def xa_air_opt_lv_vt_subint_bin(op, args, ety, is_u8, tag_p, wrap_p, cx, lds, d: int):
    vop = ("v.add" if al_equal(op, "l.add") else xa_air_opt_lv_map_vop(op, ety))
    lx = xa_air_opt_lv_vt_subint(nth(0, args), is_u8, tag_p, wrap_p, cx, lds, al_wrap((d + 1)))
    ly = xa_air_opt_lv_vt_subint(nth(1, args), is_u8, tag_p, wrap_p, cx, lds, al_wrap((d + 1)))
    if (al_truthy(vop) and al_truthy(lx) and al_truthy(ly)):
        return [sym("o"), vop, lx, ly]
    else:
        return None

# Value tree of a stored `i32` or `i8` operand `a`: direct trace load, or `(l.trunc ety x)` (peeling `(l.sar y 3)`).
# local
def xa_air_opt_lv_vt_int(a, cx, ety, lds):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    fx = cx[1]
    is_u8 = al_equal(ety, "i8")
    ty = (xa_air_opt_licm_type_of(nth(1, r), fx[2]) if al_truthy(xa_air_opt_licm_var_p(r)) else None)
    if (not al_equal(ty, ety)):
        return None
    elif (nth(1, r) in lds):
        return xa_air_opt_lv_vt_ld(nth(1, r), cx, ety, lds)
    elif (al_equal(xa_air_opt_loop_def_op(r, fx), "l.trunc") and
        al_num_eq(xa_list_len(xa_air_opt_loop_def_args(r, fx)), 2)):
        ta = xa_air_opt_lv_u_res(nth(1, xa_air_opt_loop_def_args(r, fx)), cx[3], 0)
        sar_p = (
            (
                al_equal(xa_air_opt_loop_def_op(ta, fx), "l.sar") and
                al_equal(nth(1, xa_air_opt_loop_def_args(ta, fx)), [sym("imm-i"), 3])
            )
            if al_truthy(xa_air_opt_licm_var_p(ta))
            else None
        )
        v0 = (nth(0, xa_air_opt_loop_def_args(ta, fx)) if al_truthy(sar_p) else ta)
        return xa_air_opt_lv_vt_subint(v0, is_u8, sar_p, None, cx, lds, 0)
    elif al_truthy(xa_air_opt_lv_vt_inv_p(r, cx)):
        return [sym("i"), r]
    else:
        return None

# Value tree of lane operand `a` for SLP matching over element type `ety`.
def xa_air_opt_lv_vt(a, cx, ety, lds, d: int):
    if al_equal(ety, "f32"):
        if al_num_eq(d, 0):
            return xa_air_opt_lv_vt_f32(a, cx, lds)
        else:
            return None
    elif (al_equal(ety, "i32") or al_equal(ety, "i8")):
        if al_num_eq(d, 0):
            return xa_air_opt_lv_vt_int(a, cx, ety, lds)
        else:
            return None
    else:
        r = xa_air_opt_lv_u_res(a, cx[3], 0)
        fx = cx[1]
        ty = (xa_air_opt_licm_type_of(nth(1, r), fx[2]) if al_truthy(xa_air_opt_licm_var_p(r)) else ("i64" if numberp(xa_air_opt_loop_imm(r)) else None))
        inv = ((xa_air_opt_lv_vt_inv_p(r, cx) if (d < 18) else None) if al_equal(ty, ety) else None)
        if ((d > 18) or (not al_equal(ty, ety))):
            return None
        elif al_truthy(inv):
            return [sym("i"), r]
        elif (nth(1, r) in lds):
            return xa_air_opt_lv_vt_ld(nth(1, r), cx, ety, lds)
        else:
            return xa_air_opt_lv_vt_op(r, cx, ety, lds, d)

# Arithmetic node case of xa-air-opt-lv-vt. A negative product can only feed a store because it is emitted per lane.
def xa_air_opt_lv_vt_op(r, cx, ety, lds, d: int):
    ins = xa_air_opt_loop_def(nth(1, r), cx[1])
    op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    vop = (
        "l.fmsub"
        if (al_equal(ety, "f64") and al_equal(op, "l.fmsub") and al_num_eq(d, 0))
        else xa_air_opt_lv_map_vop(op, ety)
    )
    un = al_equal(vop, "v.sqrt")
    ternary = (al_equal(vop, "v.fma") or al_equal(vop, "l.fmsub"))
    site = xa_air_opt_licm_site(nth(1, r), cx[1][2], cx[1][0])
    if ((vop is None) or
        (not al_num_eq(xa_list_len(args), (1 if al_truthy(un) else (3 if al_truthy(ternary) else 2)))) or
        (site is None) or
        (not (nth(0, site) in cx[0][1]))):
        return None
    else:
        x = xa_air_opt_lv_vt(nth(0, args), cx, ety, lds, al_wrap((d + 1)))
        y = (None if al_truthy(un) else xa_air_opt_lv_vt(nth(1, args), cx, ety, lds, al_wrap((d + 1))))
        z = (xa_air_opt_lv_vt(nth(2, args), cx, ety, lds, al_wrap((d + 1))) if al_truthy(ternary) else None)
        if (x is None):
            return None
        elif al_truthy(un):
            return [sym("u"), vop, x]
        elif (y is None):
            return None
        elif al_truthy(ternary):
            if (z is None):
                return None
            else:
                return [sym("f"), vop, x, y, z]
        else:
            return [sym("o"), vop, x, y]

# True when `node` is any SLP invariant leaf (`'i`, `'if32`, `'if32-nz`, `'ii32`, `'ii8`, or `'ii8w`).
# local
def xa_air_opt_lv_vt_inv_node_p(node):
    return (
        pairp(node) and
        (
            al_eq(head(node), sym("i")) or
            (
                al_eq(head(node), sym("if32")) or
                (
                    al_eq(head(node), sym("if32-nz")) or
                    (
                        al_eq(head(node), sym("ii32")) or
                        (al_eq(head(node), sym("ii8")) or al_eq(head(node), sym("ii8w")))
                    )
                )
            )
        )
    )

# Dispatch-table invariant payload for an invariant leaf node: operand itself for `'i`, whole node for typed scalars.
# local
def xa_air_opt_lv_vt_inv_key(node):
    if al_eq(head(node), sym("i")):
        return nth(1, node)
    else:
        return node

# True when value tree `y` of lane l equals tree `x` of lane 0 with every load's byte position advanced by `eb * l`
# (worklist `wl` of tree pairs).
def xa_air_opt_lv_vt_eq(wl, l: int, eb: int):
    if (wl is None):
        return True
    else:
        x = head(head(wl))
        y = tail(head(wl))
        if ((x is None) or (y is None) or (not al_eq(head(x), head(y)))):
            return None
        elif al_truthy(xa_air_opt_lv_vt_inv_node_p(x)):
            if al_equal(x, y):
                return xa_air_opt_lv_vt_eq(tail(wl), l, eb)
            else:
                return None
        elif al_eq(head(x), sym("l")):
            if (al_equal(nth(1, x), nth(1, y)) and
                al_equal(nth(2, x), nth(2, y)) and
                al_num_eq(al_wrap((nth(3, x) + al_wrap((eb * l)))), nth(3, y)) and
                al_equal(nth(4, x), nth(4, y))):
                return xa_air_opt_lv_vt_eq(tail(wl), l, eb)
            else:
                return None
        elif (al_eq(head(x), sym("o")) or al_eq(head(x), sym("f"))):
            if al_equal(nth(1, x), nth(1, y)):
                rest = (cons(cons(nth(4, x), nth(4, y)), tail(wl)) if al_eq(head(x), sym("f")) else tail(wl))
                return xa_air_opt_lv_vt_eq(cons(cons(nth(2, x), nth(2, y)), cons(cons(nth(3, x), nth(3, y)), rest)), l, eb)
            else:
                return None
        elif al_eq(head(x), sym("u")):
            if al_equal(nth(1, x), nth(1, y)):
                return xa_air_opt_lv_vt_eq(cons(cons(nth(2, x), nth(2, y)), tail(wl)), l, eb)
            else:
                return None
        else:
            return None

# Load leaves ('l ...) and invariant leaves of the value trees in worklist `wl` (a unary node's missing second child
# is nil and skipped): returns (loads . invs).
def xa_air_opt_lv_vt_leaves(wl, lds, invs):
    if (wl is None):
        return cons(lds, invs)
    elif (head(wl) is None):
        return xa_air_opt_lv_vt_leaves(tail(wl), lds, invs)
    elif al_eq(head(head(wl)), sym("l")):
        return xa_air_opt_lv_vt_leaves(tail(wl), cons(head(wl), lds), invs)
    elif al_truthy(xa_air_opt_lv_vt_inv_node_p(head(wl))):
        return xa_air_opt_lv_vt_leaves(tail(wl), lds, cons(xa_air_opt_lv_vt_inv_key(head(wl)), invs))
    elif al_eq(head(head(wl)), sym("f")):
        return xa_air_opt_lv_vt_leaves(append(tail(tail(head(wl))), tail(wl)), lds, invs)
    else:
        return xa_air_opt_lv_vt_leaves(cons(nth(2, head(wl)), cons(nth(3, head(wl)), tail(wl))), lds, invs)

# Store entries `(pos inst ety vterm root cb sc off val idx)` of the trace store records `sts`.
def xa_air_opt_lv_slp_ents(sts, cx, acc):
    if (sts is None):
        return reverse(acc)
    else:
        m = xa_air_opt_lv_mem(tail(head(sts)), cx)
        if ((m is None) or (nth(6, m) is None)):
            return None
        else:
            return xa_air_opt_lv_slp_ents(tail(sts), cx, cons(cons(head(head(sts)), cons(tail(head(sts)), m)), acc))

# Store entry of `es` with the least byte position (ties keep the earlier one).
def xa_air_opt_lv_slp_min(es, best):
    if (es is None):
        return best
    elif (nth(5, head(es)) < nth(5, best)):
        return xa_air_opt_lv_slp_min(tail(es), head(es))
    else:
        return xa_air_opt_lv_slp_min(tail(es), best)

# Lane map ((cb - c0) / eb -> store entry) when every entry of `es` shares the element type, vector, root, scale and
# displacement of `first` and the byte positions are distinct multiples of `eb` above c0 within g lanes; else nil.
def xa_air_opt_lv_slp_lanes(es, first, c0: int, g: int, eb: int, m):
    if (es is None):
        return m
    else:
        e = head(es)
        dc = al_wrap((nth(5, e) - c0))
        k = al_wrap((dc // eb))
        if ((not al_num_eq(al_wrap((k * eb)), dc)) or
            (k < 0) or
            (k >= g) or
            (k in m) or
            (not al_equal(nth(2, e), nth(2, first))) or
            (not al_equal(nth(3, e), nth(3, first))) or
            (not al_equal(nth(4, e), nth(4, first))) or
            (not al_equal(nth(6, e), nth(6, first)))):
            return None
        else:
            return xa_air_opt_lv_slp_lanes(tail(es), first, c0, g, eb, map_put(m, k, e))

# Value trees of lanes l..g-1, each checked against lane 0's tree `t0` advanced by its lane: returns all trees or nil.
def xa_air_opt_lv_slp_trees(lanes, l: int, g: int, eb: int, cx, ety, lds, t0, acc):
    if (l >= g):
        return acc
    else:
        tl = xa_air_opt_lv_vt(nth(8, lanes.get(l)), cx, ety, lds, 0)
        if ((not (tl is None)) and al_truthy(xa_air_opt_lv_vt_eq([cons(t0, tl)], l, eb))):
            return xa_air_opt_lv_slp_trees(lanes, al_wrap((l + 1)), g, eb, cx, ety, lds, t0, cons(tl, acc))
        else:
            return None

# True when no store entry of `es` before trace position `pos` writes byte position `c`.
def xa_air_opt_lv_slp_unwritten_p(es, pos: int, c: int):
    if (es is None):
        return True
    elif ((nth(0, head(es)) < pos) and al_num_eq(nth(5, head(es)), c)):
        return None
    else:
        return xa_air_opt_lv_slp_unwritten_p(tail(es), pos, c)

# Same-vector screen of load leaf `x` against the lane group `gr` (#(g lanes dterm droot trees es c0 early)).
def xa_air_opt_lv_ms_same_p(x, gr, mode, u: int, eb: int):
    e = head(gr[5])
    dc = al_wrap((gr[6] - nth(3, x)))
    k = al_wrap((dc // eb))
    return (
        (
            (xa_air_opt_lv_slp_unwritten_p(gr[5], nth(6, x), nth(3, x)) if al_eq(mode, sym("u")) else ((
                al_bool((not ((k >= 1) and (k < al_wrap((2 * u))))))
                if al_truthy(xa_air_opt_lv_slp_unwritten_p(gr[5], nth(6, x), nth(3, x)))
                else None
            ) if al_eq(mode, sym("s2")) else al_bool((not (((k >= 1) and (k < u)) or (al_num_eq(k, 0) and (nth(6, x) > nth(0, e))))))))
            if al_num_eq(al_wrap((k * eb)), dc)
            else None
        )
        if al_equal(nth(2, x), gr[3])
        else None
    )

# Vector pair list `ps` with the unordered pair (a . b) added unless present.
def xa_air_opt_lv_pair_plus_(a, b, ps):
    if (al_truthy(xa_air_opt_lv_mem_op_p(cons(a, b), ps)) or
        al_truthy(xa_air_opt_lv_mem_op_p(cons(b, a), ps))):
        return ps
    else:
        return cons(cons(a, b), ps)

# Same-vector runtime non-overlap guard record `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` for a single-latch
# `'s` load `x` reading group `gr`'s vector at a distinct root advancing `eb` bytes/iter; nil when unsupported.
# local
def xa_air_opt_lv_ms_noov(x, gr, eb: int, vf: int):
    e = head(gr[5])
    wbytes = al_wrap((al_wrap((2 * vf)) * eb))
    if ((wbytes > 0) and (not (nth(9, e) is None)) and (not (nth(7, x) is None))):
        return [
            sym("noov"),
            nth(9, e),
            nth(6, e),
            nth(7, e),
            nth(7, x),
            nth(4, x),
            nth(5, x),
            wbytes,
            al_bool((nth(6, x) < nth(0, e)))
        ]
    else:
        return None

# Load leaf `x` against the lane groups `gs`: a group whose vector it reads must pass xa-air-opt-lv-ms-same-p (or emit
# a `'noov` runtime offset guard on `'s`), every other group's vector is paired for a dispatch inequality test.
def xa_air_opt_lv_ms_x(x, gs, mode, u: int, eb: int, vf: int, ps):
    if (gs is None):
        return ps
    elif al_equal(nth(1, x), head(gs)[2]):
        if al_truthy(xa_air_opt_lv_ms_same_p(x, head(gs), mode, u, eb)):
            return xa_air_opt_lv_ms_x(x, tail(gs), mode, u, eb, vf, ps)
        elif al_eq(mode, sym("s")):
            nv = xa_air_opt_lv_ms_noov(x, head(gs), eb, vf)
            if (nv is None):
                return sym("no")
            else:
                return xa_air_opt_lv_ms_x(x, tail(gs), mode, u, eb, vf, (ps if al_truthy(xa_air_opt_lv_mem_op_p(nv, ps)) else cons(nv, ps)))
        else:
            return sym("no")
    else:
        return xa_air_opt_lv_ms_x(x, tail(gs), mode, u, eb, vf, xa_air_opt_lv_pair_plus_([sym("var"), nth(1, head(gs)[2])], [sym("var"), nth(1, nth(1, x))], ps))

# Alias and coverage screen of the load leaves `ls` against the lane groups `gs` (xa-air-opt-lv-ms-x).
def xa_air_opt_lv_ms_alias(ls, gs, mode, cx, c: int, u: int, eb: int, vf: int, chk, poss, ps):
    if (ls is None):
        return cons(poss, ps)
    else:
        x = head(ls)
        ok = (al_bool((xa_air_opt_lv_slp_idx_key(nth(7, x), cx[3], cx[1]) in chk)) if al_eq(mode, sym("u")) else (al_equal(xa_air_opt_lv_dv(nth(2, x), cx, c, 0), al_wrap((2 * eb))) if al_eq(mode, sym("s2")) else al_equal(xa_air_opt_lv_dv(nth(2, x), cx, c, 0), eb)))
        p2 = (xa_air_opt_lv_ms_x(x, gs, mode, u, eb, vf, ps) if al_truthy(ok) else sym("no"))
        if al_eq(p2, sym("no")):
            return None
        else:
            return xa_air_opt_lv_ms_alias(tail(ls), gs, mode, cx, c, u, eb, vf, chk, map_put(poss, nth(6, x), True), p2)

# Inequality pairs `ps` extended with every pair of lane-group vectors (`rest` the groups after the first of `gs`):
# 'no when two groups store the same vector, which a dispatch could not order.
def xa_air_opt_lv_ms_gpairs(gs, rest, ps):
    if (gs is None):
        return ps
    elif (rest is None):
        return xa_air_opt_lv_ms_gpairs(tail(gs), (tail(tail(gs)) if pairp(tail(gs)) else None), ps)
    elif al_equal(head(gs)[2], head(rest)[2]):
        return sym("no")
    else:
        return xa_air_opt_lv_ms_gpairs(gs, tail(rest), xa_air_opt_lv_pair_plus_([sym("var"), nth(1, head(gs)[2])], [sym("var"), nth(1, head(rest)[2])], ps))

# Value trees of every lane group of `gs`, appended in group order.
def xa_air_opt_lv_ms_trees(gs, acc):
    if (gs is None):
        return acc
    else:
        return xa_air_opt_lv_ms_trees(tail(gs), append(acc, head(gs)[4]))

# True when a load leaf of `ls` reads vector `dterm`.
def xa_air_opt_lv_ms_ld_p(ls, dterm):
    if (ls is None):
        return None
    elif al_equal(nth(1, head(ls)), dterm):
        return True
    else:
        return xa_air_opt_lv_ms_ld_p(tail(ls), dterm)

# Lane groups `gs` with field 7 set: true when a single-latch group's vector no later group's value trees load, so
# its stores may follow its own values at once (other vectors are proven distinct); two-latch groups store last.
def xa_air_opt_lv_ms_early(gs, mode, acc):
    if (gs is None):
        return reverse(acc)
    else:
        gr = head(gs)
        ok = (
            al_eq(mode, sym("s")) and
            al_bool((not al_truthy(xa_air_opt_lv_ms_ld_p(head(xa_air_opt_lv_vt_leaves(xa_air_opt_lv_ms_trees(tail(gs), None), None, None)), gr[2]))))
        )
        return xa_air_opt_lv_ms_early(tail(gs), mode, cons([gr[0], gr[1], gr[2], gr[3], gr[4], gr[5], gr[6], ok], acc))

# Invariant first operands (deduplicated) of the `v.add`/`v.mul` nodes of the value trees in worklist `wl`.
def xa_air_opt_lv_nn_scan(wl, acc):
    if (wl is None):
        return acc
    elif (head(wl) is None):
        return xa_air_opt_lv_nn_scan(tail(wl), acc)
    elif al_eq(head(head(wl)), sym("o")):
        x = head(wl)
        a = nth(2, x)
        hit = (
            (al_equal(nth(1, x), "v.add") or al_equal(nth(1, x), "v.mul")) and
            (al_eq(head(a), sym("i")) and al_bool((not al_truthy(xa_air_opt_lv_mem_op_p(nth(1, a), acc)))))
        )
        return xa_air_opt_lv_nn_scan(cons(nth(2, x), cons(nth(3, x), tail(wl))), (cons(nth(1, a), acc) if al_truthy(hit) else acc))
    elif al_eq(head(head(wl)), sym("u")):
        return xa_air_opt_lv_nn_scan(cons(nth(2, head(wl)), tail(wl)), acc)
    else:
        return xa_air_opt_lv_nn_scan(tail(wl), acc)

# Plan #(ety u groups pairs invs mode nn) of the lane groups `gs` (nil on failure) whose load leaves pass the alias.
def xa_air_opt_lv_ms_plan(gs, ety, u: int, mode, cx, c: int, chk, lds):
    eb = xa_air_opt_lv_eb(ety)
    vf = xa_air_opt_lv_vf(ety)
    ts = (None if ((gs is None) or (eb <= 0)) else xa_air_opt_lv_ms_trees(gs, None))
    lv = (None if (ts is None) else xa_air_opt_lv_vt_leaves(ts, None, None))
    gp = (sym("no") if (ts is None) else xa_air_opt_lv_ms_gpairs(gs, tail(gs), None))
    al = (
        None
        if al_eq(gp, sym("no"))
        else xa_air_opt_lv_ms_alias(head(lv), gs, mode, cx, c, u, eb, vf, chk, {}, gp)
    )
    if ((al is None) or (not al_num_eq(al_len(head(al)), al_len(lds)))):
        return None
    else:
        return [
            ety,
            u,
            xa_air_opt_lv_ms_early(gs, mode, None),
            tail(al),
            tail(lv),
            mode,
            (xa_air_opt_lv_nn_scan(ts, None) if (al_equal(ety, "f64") or al_equal(ety, "f32")) else None)
        ]

# Canonical bounds-check key for `op`: normalizes `(l.val.bits v)` of a non-pointer `v` to `"vb:<v>"`.
def xa_air_opt_lv_slp_idx_key(op, pb, fx):
    da = (
        xa_air_opt_loop_def_args(op, fx)
        if al_equal(xa_air_opt_loop_def_op(op, fx), "l.val.bits")
        else None
    )
    v = (xa_air_opt_lv_u_res(head(da), pb, 0) if (pairp(da) and (tail(da) is None)) else None)
    if (al_truthy(xa_air_opt_licm_var_p(v)) and al_truthy(xa_air_opt_bw_nonptr_p(nth(1, v), fx))):
        return ("vb:" + nth(1, v))
    else:
        return str(op)

# Map of the resolved index operands (canonicalized keys) of the bounds checks among `chks`.
def xa_air_opt_lv_slp_chk(chks, pb, fx, m):
    if (chks is None):
        return m
    elif al_eq(head(head(chks)), sym("b")):
        return xa_air_opt_lv_slp_chk(tail(chks), pb, fx, map_put(m, xa_air_opt_lv_slp_idx_key(xa_air_opt_lv_u_res(nth(1, head(chks)), pb, 0), pb, fx), True))
    else:
        return xa_air_opt_lv_slp_chk(tail(chks), pb, fx, m)

# True when the index of every store entry of `es` is a checked index of `chk`.
def xa_air_opt_lv_slp_st_chk_p(es, chk, pb, fx):
    if (es is None):
        return True
    elif (xa_air_opt_lv_slp_idx_key(nth(9, head(es)), pb, fx) in chk):
        return xa_air_opt_lv_slp_st_chk_p(tail(es), chk, pb, fx)
    else:
        return None

# True when operand `a` is in the list `xs`.
def xa_air_opt_lv_mem_op_p(a, xs):
    if (xs is None):
        return None
    elif al_equal(a, head(xs)):
        return True
    else:
        return xa_air_opt_lv_mem_op_p(a, tail(xs))

# Store entries `es` (in trace order) partitioned by element type, vector, root, scale and displacement into
# lane-group candidates, in first-seen order (`keys` reversed), entries in trace order.
def xa_air_opt_lv_slp_part(es, keys, m):
    if (es is None):
        return xa_air_opt_lv_slp_part_out(keys, m, None)
    else:
        e = head(es)
        k = str([nth(2, e), nth(3, e), nth(4, e), nth(6, e)])
        return xa_air_opt_lv_slp_part(tail(es), (keys if (k in m) else cons(k, keys)), map_put(m, k, cons(e, m.get(k))))

# Partitions of `m` for the reversed key list `rk`, returned in first-seen order with entries in trace order.
def xa_air_opt_lv_slp_part_out(rk, m, acc):
    if (rk is None):
        return acc
    else:
        return xa_air_opt_lv_slp_part_out(tail(rk), m, cons(reverse(m.get(head(rk))), acc))

# Lane groups #(g lanes dterm droot trees es c0 early) of the store partitions `ps` of a two-latch trace.
def xa_air_opt_lv_slp_gbuild(ps, cx, ety, lds, acc):
    if (ps is None):
        return reverse(acc)
    else:
        eb = xa_air_opt_lv_eb(ety)
        vf = xa_air_opt_lv_vf(ety)
        es = head(ps)
        g = xa_list_len(es)
        first = xa_air_opt_lv_slp_min(tail(es), head(es))
        lanes = (
            xa_air_opt_lv_slp_lanes(es, first, nth(5, first), g, eb, {})
            if ((eb > 0) and
                (g >= vf) and
                (g <= al_wrap((8 * vf))) and
                al_num_eq((g % vf), 0) and
                al_equal(nth(2, first), ety))
            else None
        )
        t0 = (None if (lanes is None) else xa_air_opt_lv_vt(nth(8, lanes.get(0)), cx, ety, lds, 0))
        ts = (None if (t0 is None) else xa_air_opt_lv_slp_trees(lanes, 1, g, eb, cx, ety, lds, t0, [t0]))
        if (ts is None):
            return None
        else:
            return xa_air_opt_lv_slp_gbuild(tail(ps), cx, ety, lds, cons([g, lanes, nth(3, first), nth(4, first), ts, es, nth(5, first), None], acc))

# SLP plan (xa-air-opt-lv-ms-plan) of a two-latch trace with walk state `ws`.
def xa_air_opt_lv_slp_plan(ws, cx):
    es = xa_air_opt_lv_slp_ents(reverse(ws[4]), cx, None)
    chk = xa_air_opt_lv_slp_chk(ws[5], ws[1], cx[1], {})
    ety = (nth(2, head(es)) if pairp(es) else "")
    ps = (
        xa_air_opt_lv_slp_part(es, None, {})
        if (pairp(es) and al_truthy(xa_air_opt_lv_slp_st_chk_p(es, chk, ws[1], cx[1])))
        else None
    )
    gs = (
        xa_air_opt_lv_slp_gbuild(ps, cx, ety, ws[3], None)
        if (pairp(ps) and (xa_list_len(ps) <= 4))
        else None
    )
    return xa_air_opt_lv_ms_plan(gs, ety, 0, sym("u"), cx, 0, chk, ws[3])

# Byte offset `idx * sc + off` of renamed element index `idx` (`sc` 1, 4, or 8): returns (opnd . ms).
def xa_air_opt_lv_sv_boff(idx, sc: int, off: int, env, pb, ms, fx):
    ri = xa_air_opt_subst_op(xa_air_opt_lv_u_res(idx, pb, 0), env)
    sh = (xa_air_opt_loop_emit(ms, "lv_sh", "i64", "l.shl", [ri, [sym("imm-i"), 3]], fx) if al_num_eq(sc, 8) else (xa_air_opt_loop_emit(ms, "lv_s4", "i64", "l.shl", [ri, [sym("imm-i"), 2]], fx) if al_num_eq(sc, 4) else cons(ri, ms)))
    return xa_air_opt_loop_emit(tail(sh), "lv_bo", "i64", "l.add", [head(sh), [sym("imm-i"), off]], fx)

# Rematerializable `f64` constant descriptor `('bc imm-i)` or `('dl imm-data off)` for in-body broadcast, else nil.
# local
def xa_air_opt_lv_kc_info(op, fx):
    ins = (xa_air_opt_loop_def(nth(1, op), fx) if al_truthy(xa_air_opt_licm_var_p(op)) else None)
    iop = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
    ia = (None if (ins is None) else xa_air_inst_args(ins))
    if (al_equal(iop, "l.bitcast") and
        al_num_eq(xa_list_len(ia), 2) and
        pairp(nth(1, ia)) and
        al_eq(head(nth(1, ia)), sym("imm-i"))):
        return [sym("bc"), nth(1, ia)]
    elif (al_equal(iop, "l.load") and
        al_num_eq(xa_list_len(ia), 3) and
        al_truthy(xa_air_opt_licm_var_p(nth(1, ia))) and
        numberp(xa_air_opt_loop_imm(nth(2, ia)))):
        di = xa_air_opt_loop_def(nth(1, nth(1, ia)), fx)
        da = (
            xa_air_inst_args(di)
            if ((not (di is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(di)), "h.const"))
            else None
        )
        if (pairp(da) and
            (tail(da) is None) and
            pairp(head(da)) and
            al_eq(head(head(da)), sym("imm-data"))):
            return [sym("dl"), head(da), nth(2, ia)]
        else:
            return None
    else:
        return None

# Emit in-body scalar constant + `v.broadcast` for descriptor `kc` (`('bc imm)` or `('dl data off)`): returns `(op . ms)`.
# local
def xa_air_opt_lv_sv_kc(kc, vty, ms, fx):
    sc = (
        xa_air_opt_loop_emit(ms, "lv_kf", "f64", "l.bitcast", [[sym("imm-type"), "f64"], nth(1, kc)], fx)
        if al_eq(head(kc), sym("bc"))
        else (
            lambda dc:
                xa_air_opt_loop_emit(
                    tail(dc),
                    "lv_kl",
                    "f64",
                    "l.load",
                    [[sym("imm-type"), "f64"], head(dc), nth(2, kc)],
                    fx
                )
        )(xa_air_opt_loop_emit(ms, "lv_kd", "val", "h.const", [nth(1, kc)], fx))
    )
    return xa_air_opt_loop_emit(tail(sc), "lv_kv", vty, "v.broadcast", [[sym("imm-type"), vty], head(sc)], fx)

# Vector value of lane operand `a` for the sub-group that starts at its lane.
def xa_air_opt_lv_sv(a, cx, env, bm, lds, vty, ms, d: int):
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    fx = cx[1]
    key = str(r)
    if (d > 20):
        return None
    elif (key in bm):
        return cons(bm.get(key), ms)
    elif (("kc:" + key) in bm):
        return xa_air_opt_lv_sv_kc(bm.get(("kc:" + key)), vty, ms, fx)
    elif (not al_truthy(xa_air_opt_licm_var_p(r))):
        return None
    elif (nth(1, r) in ms[2]):
        return cons(ms[2].get(nth(1, r)), ms)
    else:
        e = (
            (
                lambda args:
                    (
                        lambda bo:
                            (
                                lambda vb:
                                    xa_air_opt_loop_emit(tail(bo), "lv_vl", vty, "v.load", [[sym("imm-type"), vty], vb, head(bo)], fx)
                            )(xa_air_opt_subst_op(xa_air_opt_lv_u_res(nth(1, args), cx[3], 0), env))
                    )(xa_air_opt_lv_sv_boff(nth(2, args), xa_air_opt_loop_imm(nth(3, args)), xa_air_opt_loop_imm(nth(4, args)), env, cx[3], ms, fx))
            )(xa_air_inst_args(tail(lds.get(nth(1, r)))))
            if (nth(1, r) in lds)
            else xa_air_opt_lv_sv_op(r, cx, env, bm, lds, vty, ms, d)
        )
        if (e is None):
            return None
        else:
            return cons(head(e), [tail(e)[0], tail(e)[1], map_put(tail(e)[2], nth(1, r), head(e))])

# Unary-, binary-, and ternary-op case of xa-air-opt-lv-sv (evaluates `v.fma` arg 2 first so Horner chains need <= 4 YMMs).
def xa_air_opt_lv_sv_op(r, cx, env, bm, lds, vty, ms, d: int):
    ins = xa_air_opt_loop_def(nth(1, r), cx[1])
    args = (None if (ins is None) else xa_air_inst_args(ins))
    vop = (
        None
        if (ins is None)
        else xa_air_opt_lv_map_vop(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), nth(1, vty))
    )
    un = al_equal(vop, "v.sqrt")
    ternary = al_equal(vop, "v.fma")
    ok = (
        al_bool((not (vop is None))) and
        al_bool(al_num_eq(xa_list_len(args), (1 if al_truthy(un) else (3 if al_truthy(ternary) else 2))))
    )
    if (not al_truthy(ok)):
        return None
    elif al_truthy(ternary):
        z = xa_air_opt_lv_sv(nth(2, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1)))
        x = (
            xa_air_opt_lv_sv(nth(0, args), cx, env, bm, lds, vty, tail(z), al_wrap((d + 1)))
            if al_truthy(z)
            else None
        )
        y = (
            xa_air_opt_lv_sv(nth(1, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1)))
            if al_truthy(x)
            else None
        )
        if (y is None):
            return None
        else:
            return xa_air_opt_loop_emit(tail(y), "lv_vo", vty, vop, [head(x), head(y), head(z)], cx[1])
    else:
        cm = (xa_air_opt_lv_sv_comm_p(nth(0, args), vop, cx, bm, vty) if (not al_truthy(un)) else None)
        rb = (
            xa_air_opt_lv_sv_rebc(nth(0, args), cx, env, bm, vty, ms)
            if ((not al_truthy(un)) and (not al_truthy(cm)))
            else None
        )
        x = (xa_air_opt_lv_sv(nth(1, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1))) if al_truthy(cm) else (rb if (not (rb is None)) else xa_air_opt_lv_sv(nth(0, args), cx, env, bm, lds, vty, ms, al_wrap((d + 1)))))
        y = (x if ((x is None) or al_truthy(un)) else (xa_air_opt_lv_sv(nth(0, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1))) if al_truthy(cm) else xa_air_opt_lv_sv(nth(1, args), cx, env, bm, lds, vty, tail(x), al_wrap((d + 1)))))
        if (y is None):
            return None
        else:
            return xa_air_opt_loop_emit(
                tail(y),
                "lv_vo",
                vty,
                vop,
                ([head(x)] if al_truthy(un) else [head(x), head(y)]),
                cx[1]
            )

# Pack the three vector inputs of a store-root FMSUB for ordered, fused lane stores.
def xa_air_opt_lv_sv_fmsub(args, cx, env, bm, lds, vty, ms, acc):
    if (args is None):
        return cons(cons(sym("fmsub"), reverse(acc)), ms)
    else:
        r = xa_air_opt_lv_sv(head(args), cx, env, bm, lds, vty, ms, 1)
        if (r is None):
            return None
        else:
            return xa_air_opt_lv_sv_fmsub(tail(args), cx, env, bm, lds, vty, tail(r), cons(head(r), acc))

# True when the body may compute `a vop b` as `b vop a` with the hoisted broadcast of the invariant.
def xa_air_opt_lv_sv_comm_p(a, vop, cx, bm, vty):
    key = str(xa_air_opt_lv_u_res(a, cx[3], 0))
    return (
        (
            (
                ((al_equal(vop, "v.add") or al_equal(vop, "v.mul")) and al_bool((("nn:" + key) in bm)))
                if (al_equal(nth(1, vty), "f64") or al_equal(nth(1, vty), "f32"))
                else (
                    al_equal(vop, "v.add") or
                    (al_equal(vop, "v.and") or (al_equal(vop, "v.or") or al_equal(vop, "v.xor")))
                )
            )
            if (key in bm)
            else None
        )
        if ("cm" in bm)
        else None
    )

# Emit vector value directly from a parsed `f32`/`i32`/`i8` value tree `node`, memoizing trace loads by load name in
# `ms[2]` so multi-store bodies share loads across stores. Returns `(opnd . ms)` or nil.
# local
def xa_air_opt_lv_sv_tree(node, cx, env, bm, lds, vty, ms, d: int):
    fx = cx[1]
    if ((node is None) or (d > 12)):
        return None
    elif al_truthy(xa_air_opt_lv_vt_inv_node_p(node)):
        key = str(xa_air_opt_lv_vt_inv_key(node))
        if (key in bm):
            return cons(bm.get(key), ms)
        else:
            return None
    elif al_eq(head(node), sym("l")):
        lnm = nth(8, node)
        if (lnm in ms[2]):
            return cons(ms[2].get(lnm), ms)
        elif (not (lnm in lds)):
            return None
        else:
            args = xa_air_inst_args(tail(lds.get(lnm)))
            bo = xa_air_opt_lv_sv_boff(nth(2, args), xa_air_opt_loop_imm(nth(3, args)), xa_air_opt_loop_imm(nth(4, args)), env, cx[3], ms, fx)
            vb = xa_air_opt_subst_op(xa_air_opt_lv_u_res(nth(1, args), cx[3], 0), env)
            e = xa_air_opt_loop_emit(tail(bo), "lv_vl", vty, "v.load", [[sym("imm-type"), vty], vb, head(bo)], fx)
            return cons(head(e), [tail(e)[0], tail(e)[1], map_put(tail(e)[2], lnm, head(e))])
    elif (al_eq(head(node), sym("f")) or al_eq(head(node), sym("o"))):
        return xa_air_opt_lv_sv_tree_op(node, cx, env, bm, lds, vty, ms, d)
    else:
        return None

# Mutual helper for `'f` and `'o` nodes of `xa-air-opt-lv-sv-tree` (keeps `sv-tree` free of non-tail self-recursion).
# local
def xa_air_opt_lv_sv_tree_op(node, cx, env, bm, lds, vty, ms, d: int):
    fx = cx[1]
    if al_eq(head(node), sym("f")):
        rx = xa_air_opt_lv_sv_tree(nth(2, node), cx, env, bm, lds, vty, ms, al_wrap((d + 1)))
        ry = (
            xa_air_opt_lv_sv_tree(nth(3, node), cx, env, bm, lds, vty, tail(rx), al_wrap((d + 1)))
            if al_truthy(rx)
            else None
        )
        rz = (
            xa_air_opt_lv_sv_tree(nth(4, node), cx, env, bm, lds, vty, tail(ry), al_wrap((d + 1)))
            if al_truthy(ry)
            else None
        )
        if al_truthy(rz):
            return xa_air_opt_loop_emit(tail(rz), "lv_vo", vty, nth(1, node), [head(rx), head(ry), head(rz)], fx)
        else:
            return None
    else:
        vop = nth(1, node)
        nx = nth(2, node)
        ny = nth(3, node)
        xkey = (str(xa_air_opt_lv_vt_inv_key(nx)) if al_truthy(xa_air_opt_lv_vt_inv_node_p(nx)) else "")
        cm = (
            (
                (
                    (
                        ((al_equal(vop, "v.add") or al_equal(vop, "v.mul")) and al_bool((("nn:" + xkey) in bm)))
                        if al_equal(nth(1, vty), "f32")
                        else (
                            al_equal(vop, "v.add") or
                            (al_equal(vop, "v.and") or (al_equal(vop, "v.or") or al_equal(vop, "v.xor")))
                        )
                    )
                    if (xkey in bm)
                    else None
                )
                if ("cm" in bm)
                else None
            )
            if al_truthy(xa_air_opt_lv_vt_inv_node_p(nx))
            else None
        )
        r0 = xa_air_opt_lv_sv_tree((ny if al_truthy(cm) else nx), cx, env, bm, lds, vty, ms, al_wrap((d + 1)))
        r1 = (
            xa_air_opt_lv_sv_tree((nx if al_truthy(cm) else ny), cx, env, bm, lds, vty, tail(r0), al_wrap((d + 1)))
            if al_truthy(r0)
            else None
        )
        if al_truthy(r1):
            return xa_air_opt_loop_emit(tail(r1), "lv_vo", vty, vop, [head(r0), head(r1)], fx)
        else:
            return None

# In-body `v.broadcast` of an invariant first operand `a` that is a header parameter or an outside value.
def xa_air_opt_lv_sv_rebc(a, cx, env, bm, vty, ms):
    fx = cx[1]
    r = xa_air_opt_lv_u_res(a, cx[3], 0)
    nm = (nth(1, r) if al_truthy(xa_air_opt_licm_var_p(r)) else "")
    site = (xa_air_opt_licm_site(nm, fx[2], fx[0]) if al_truthy(xa_air_opt_licm_var_p(r)) else None)
    inv_ok = (
        pairp(site) and
        (
            al_bool((str(r) in bm)) and
            (al_bool((not (nth(0, site) in cx[0][1]))) or al_bool((nm in cx[6])))
        )
    )
    if al_truthy(inv_ok):
        return xa_air_opt_loop_emit(
            ms,
            "lv_vr",
            vty,
            "v.broadcast",
            [[sym("imm-type"), vty], xa_air_opt_subst_op(r, env)],
            fx
        )
    else:
        return None

# Trace items kept by an SLP body from the item list `items` in trace order.
def xa_air_opt_lv_slp_keep(items, dropped, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        ins = tail(it)
        ds = xa_air_inst_dsts(ins)
        iop = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        fconst = (
            pairp(ds) and
            (
                (al_equal(nth(1, head(ds)), "f64") or al_equal(nth(1, head(ds)), "f32")) and
                (al_equal(iop, "l.bitcast") or al_equal(iop, "l.load"))
            )
        )
        ok = (
            al_eq(head(it), sym("emit")) and
            (
                al_bool((not al_truthy(fconst))) and
                al_bool((not al_truthy(xa_air_opt_lv_uses_any_p(xa_air_inst_args(ins), dropped))))
            )
        )
        if al_truthy(ok):
            return xa_air_opt_lv_slp_keep(tail(items), dropped, cons(ins, acc))
        else:
            return xa_air_opt_lv_slp_keep(tail(items), xa_air_opt_lv_put_ds(ds, dropped), acc)

# True when an operand list names a variable of the map `m`.
def xa_air_opt_lv_uses_any_p(args, m):
    if (args is None):
        return None
    elif (al_truthy(xa_air_opt_licm_var_p(head(args))) and (nth(1, head(args)) in m)):
        return True
    else:
        return xa_air_opt_lv_uses_any_p(tail(args), m)

# The map `m` with every destination name of `ds` added.
def xa_air_opt_lv_put_ds(ds, m):
    if (ds is None):
        return m
    else:
        return xa_air_opt_lv_put_ds(tail(ds), map_put(m, nth(0, head(ds)), True))

# Materialize and guard one invariant payload of `invs` (`'if32`, `'if32-nz`, `'ii32`, `'ii8`, `'ii8w`, or plain
# operand): returns `(list scalar-op conds ms nn-p)` or nil.
# local
def xa_air_opt_lv_slp_inv_one(inv, cx, ms, conds):
    fx = cx[1]
    tag = (head(inv) if pairp(inv) else None)
    if al_eq(tag, sym("if32-nz")):
        f0 = xa_air_opt_loop_emit(
            ms,
            "lv_nz",
            "f64",
            "l.bitcast",
            [[sym("imm-type"), "f64"], [sym("imm-i"), -9223372036854775808]],
            fx
        )
        s32 = xa_air_opt_loop_emit(tail(f0), "lv_nf", "f32", "l.cvt.f32.f64", [head(f0)], fx)
        return [head(s32), conds, tail(s32), True]
    elif al_eq(tag, sym("if32")):
        ri = xa_air_opt_lv_ev(nth(1, inv), cx, None, ms, None, 0)
        if ((ri is None) or al_truthy(nth(3, ri))):
            return None
        else:
            s32 = xa_air_opt_loop_emit(nth(1, ri), "lv_sf", "f32", "l.cvt.f32.f64", [nth(0, ri)], fx)
            sb = xa_air_opt_loop_emit(tail(s32), "lv_sb", "f64", "l.cvt.f64.f32", [head(s32)], fx)
            ceq = xa_air_opt_loop_emit(
                tail(sb),
                "lv_se",
                "b1",
                "l.fcmp",
                [[sym("imm-sym"), "oeq"], head(sb), nth(0, ri)],
                fx
            )
            return [head(s32), cons(head(ceq), conds), tail(ceq), True]
    elif (al_eq(tag, sym("ii32")) or al_eq(tag, sym("ii8")) or al_eq(tag, sym("ii8w"))):
        ri = xa_air_opt_lv_ev(nth(1, inv), cx, None, ms, None, 0)
        if ((ri is None) or al_truthy(nth(3, ri))):
            return None
        else:
            tp = nth(2, inv)
            tl = (
                xa_air_opt_loop_emit(nth(1, ri), "lv_tl", "i64", "l.and", [nth(0, ri), [sym("imm-i"), 7]], fx)
                if al_truthy(tp)
                else None
            )
            ct = (
                xa_air_opt_loop_emit(tail(tl), "lv_tf", "b1", "l.eq", [head(tl), [sym("imm-i"), 0]], fx)
                if al_truthy(tp)
                else None
            )
            su = (
                xa_air_opt_loop_emit(tail(ct), "lv_su", "i64", "l.sar", [nth(0, ri), [sym("imm-i"), 3]], fx)
                if al_truthy(tp)
                else cons(nth(0, ri), nth(1, ri))
            )
            cs0 = (cons(head(ct), conds) if al_truthy(tp) else conds)
            if al_eq(tag, sym("ii8w")):
                return [head(su), cs0, tail(su), None]
            elif al_eq(tag, sym("ii8")):
                cu = xa_air_opt_loop_emit(tail(su), "lv_s8", "b1", "l.ult", [head(su), [sym("imm-i"), 256]], fx)
                return [head(su), cons(head(cu), cs0), tail(cu), None]
            else:
                c1 = xa_air_opt_loop_emit(tail(su), "lv_s1", "b1", "l.ge", [head(su), [sym("imm-i"), -2147483648]], fx)
                c2 = xa_air_opt_loop_emit(tail(c1), "lv_s2", "b1", "l.le", [head(su), [sym("imm-i"), 2147483647]], fx)
                return [head(su), cons(head(c2), cons(head(c1), cs0)), tail(c2), None]
    else:
        ri = xa_air_opt_lv_ev(inv, cx, None, ms, None, 0)
        if ((ri is None) or al_truthy(nth(3, ri))):
            return None
        else:
            return [nth(0, ri), conds, nth(1, ri), None]

# Materialize and guard all invariant leaves `invs` once in D2: returns `(list conds ms scmap bm)` or nil.
# local
def xa_air_opt_lv_slp_inv_prep(invs, cx, ms, conds, scmap, bm):
    if (invs is None):
        return [conds, ms, scmap, bm]
    elif (str(head(invs)) in scmap):
        return xa_air_opt_lv_slp_inv_prep(tail(invs), cx, ms, conds, scmap, bm)
    else:
        r = xa_air_opt_lv_slp_inv_one(head(invs), cx, ms, conds)
        if (r is None):
            return None
        else:
            k = str(head(invs))
            bm1 = (map_put(bm, ("nn:" + k), True) if al_truthy(nth(3, r)) else bm)
            return xa_air_opt_lv_slp_inv_prep(tail(invs), cx, nth(2, r), nth(1, r), map_put(scmap, k, nth(0, r)), bm1)

# Broadcast each pre-materialized invariant of `invs` (looked up in `scmap`) at vector type `vty`: returns `(ms . bm)`.
# Under `ibc` (high-degree `f64` polynomials with > 6 invariants when `cm` is off), rematerializable constants go in-body.
# local
def xa_air_opt_lv_slp_bcast(invs, scmap, vty, ms, bm, fx):
    if (invs is None):
        return cons(ms, bm)
    elif ((str(head(invs)) in bm) or (("kc:" + str(head(invs))) in bm)):
        return xa_air_opt_lv_slp_bcast(tail(invs), scmap, vty, ms, bm, fx)
    else:
        k = str(head(invs))
        kc = (
            xa_air_opt_lv_kc_info(head(invs), fx)
            if (("ibc" in bm) and al_equal(nth(1, vty), "f64"))
            else None
        )
        if (not (kc is None)):
            return xa_air_opt_lv_slp_bcast(tail(invs), scmap, vty, ms, map_put(bm, ("kc:" + k), kc), fx)
        else:
            vb = xa_air_opt_loop_emit(ms, "lv_vs", vty, "v.broadcast", [[sym("imm-type"), vty], scmap.get(k)], fx)
            return xa_air_opt_lv_slp_bcast(tail(invs), scmap, vty, tail(vb), map_put(map_put(bm, k, head(vb)), ("bc:" + nth(1, head(vb))), True), fx)

# Evaluate one byte offset `idx * sc + off` at entry IV `x0`: returns `(list opnd ms flags)` or nil.
# local
def xa_air_opt_lv_noov_off(idx, sc: int, off: int, cx, x0, ms, flags):
    ri = xa_air_opt_lv_ev(idx, cx, x0, ms, flags, 0)
    if (ri is None):
        return None
    else:
        fx = cx[1]
        sh = (xa_air_opt_loop_emit(nth(1, ri), "lv_ns", "i64", "l.shl", [nth(0, ri), [sym("imm-i"), 3]], fx) if al_num_eq(sc, 8) else (xa_air_opt_loop_emit(nth(1, ri), "lv_ns", "i64", "l.shl", [nth(0, ri), [sym("imm-i"), 2]], fx) if al_num_eq(sc, 4) else cons(nth(0, ri), nth(1, ri))))
        ad = xa_air_opt_loop_emit(tail(sh), "lv_no", "i64", "l.add", [head(sh), [sym("imm-i"), off]], fx)
        return [head(ad), tail(ad), nth(2, ri)]

# Emit one same-vector non-overlap guard `('noov d-idx d-sc d-off l-idx l-sc l-off wbytes lbef)` at `x0`: `(conds . ms)` or nil.
# local
def xa_air_opt_lv_noov_chk(rec, cx, x0, ms, conds):
    fx = cx[1]
    rd = xa_air_opt_lv_noov_off(nth(1, rec), nth(2, rec), nth(3, rec), cx, x0, ms, None)
    rl = (
        None
        if (rd is None)
        else xa_air_opt_lv_noov_off(nth(4, rec), nth(5, rec), nth(6, rec), cx, x0, nth(1, rd), nth(2, rd))
    )
    if (rl is None):
        return None
    else:
        nf = xa_air_opt_lv_u_noflags(nth(2, rl), nth(1, rl), fx, conds)
        df = xa_air_opt_loop_emit(tail(nf), "lv_nd", "i64", "l.sub", [nth(0, rd), nth(0, rl)], fx)
        wb = nth(7, rec)
        ok = (
            (
                lambda dm:
                    xa_air_opt_loop_emit(
                        tail(dm),
                        "lv_nk",
                        "b1",
                        "l.uge",
                        [head(dm), [sym("imm-i"), al_wrap((wb - 1))]],
                        fx
                    )
            )(xa_air_opt_loop_emit(tail(df), "lv_nm", "i64", "l.sub", [head(df), [sym("imm-i"), 1]], fx))
            if al_truthy(nth(8, rec))
            else xa_air_opt_loop_emit(tail(df), "lv_nk", "b1", "l.uge", [head(df), [sym("imm-i"), wb]], fx)
        )
        return cons(cons(head(ok), head(nf)), tail(ok))

# SLP dispatch extras after the hoisted checks: vector disjointness / `'noov` offset guards for `pairs`, guarded
# materialization + optional `v.broadcast` (`vty` non-nil) per invariant leaf of `invs`, and NaN tests for `nn`.
def xa_air_opt_lv_slp_pre(pairs, invs, nn, cx, vty, x0, ms, conds, bm):
    fx = cx[1]
    if (pairp(pairs) and pairp(head(pairs)) and al_eq(head(head(pairs)), sym("noov"))):
        nv = xa_air_opt_lv_noov_chk(head(pairs), cx, x0, ms, conds)
        if (nv is None):
            return None
        else:
            return xa_air_opt_lv_slp_pre(tail(pairs), invs, nn, cx, vty, x0, tail(nv), head(nv), bm)
    elif pairp(pairs):
        rd = xa_air_opt_lv_ev(head(head(pairs)), cx, None, ms, None, 0)
        rs = (
            None
            if ((rd is None) or al_truthy(nth(3, rd)))
            else xa_air_opt_lv_ev(tail(head(pairs)), cx, None, nth(1, rd), None, 0)
        )
        db = (
            None
            if ((rs is None) or al_truthy(nth(3, rs)))
            else xa_air_opt_loop_emit(nth(1, rs), "lv_db", "i64", "l.val.bits", [nth(0, rd)], fx)
        )
        sb = (
            None
            if (db is None)
            else xa_air_opt_loop_emit(tail(db), "lv_sb", "i64", "l.val.bits", [nth(0, rs)], fx)
        )
        ne = (
            None
            if (sb is None)
            else xa_air_opt_loop_emit(tail(sb), "lv_dj", "b1", "l.ne", [head(db), head(sb)], fx)
        )
        if (ne is None):
            return None
        else:
            return xa_air_opt_lv_slp_pre(tail(pairs), invs, nn, cx, vty, x0, tail(ne), cons(head(ne), conds), bm)
    else:
        ip = xa_air_opt_lv_slp_inv_prep(invs, cx, ms, conds, {}, bm)
        if (ip is None):
            return None
        else:
            bc = (
                cons(nth(1, ip), nth(3, ip))
                if (vty is None)
                else xa_air_opt_lv_slp_bcast(invs, nth(2, ip), vty, nth(1, ip), nth(3, ip), fx)
            )
            sn = xa_air_opt_lv_slp_nn(nn, invs, cx, head(bc), nth(0, ip), tail(bc))
            return [nth(0, sn), nth(1, sn), nth(2, sn), nth(2, ip)]

# Sub-group vector values (sub-group index k from 0, w = the lane count of `vty`) of every lane group of the plan.
def xa_air_opt_lv_slp_groups(plan, k: int, cx, env, bm, lds, vty, ms, acc):
    r = xa_air_opt_lv_slp_gk(plan[2], k, cx, env, bm, lds, vty, [ms[0], ms[1], {}], acc, None)
    if (r is None):
        return None
    elif al_truthy(nth(2, r)):
        return xa_air_opt_lv_slp_groups(plan, al_wrap((k + 1)), cx, env, bm, lds, vty, nth(0, r), nth(1, r))
    else:
        return xa_air_opt_lv_slp_stores(reverse(nth(1, r)), cx, env, vty, nth(0, r))

# Sub-group k of each lane group of `gs`: its vector value (xa-air-opt-lv-sv for 8-byte lanes, xa-air-opt-lv-sv-tree
# for sub-64-bit lanes), stored at once for an early group or queued in `acc`. Returns (list ms acc any) or nil.
def xa_air_opt_lv_slp_gk(gs, k: int, cx, env, bm, lds, vty, ms, acc, any):
    w = nth(2, vty)
    ety = nth(1, vty)
    if (gs is None):
        return [ms, acc, any]
    elif (al_wrap((k * w)) >= head(gs)[0]):
        return xa_air_opt_lv_slp_gk(tail(gs), k, cx, env, bm, lds, vty, ms, acc, any)
    else:
        e = head(gs)[1].get(al_wrap((k * w)))
        a = xa_air_opt_lv_u_res(nth(8, e), cx[3], 0)
        fx = cx[1]
        v = (xa_air_opt_lv_sv_tree(xa_air_opt_lv_vt(a, cx, ety, lds, 0), cx, env, bm, lds, vty, ms, 0) if (al_equal(ety, "f32") or al_equal(ety, "i32") or al_equal(ety, "i8")) else (xa_air_opt_lv_sv_fmsub(xa_air_opt_loop_def_args(a, fx), cx, env, bm, lds, vty, ms, None) if al_equal(xa_air_opt_loop_def_op(a, fx), "l.fmsub") else xa_air_opt_lv_sv(a, cx, env, bm, lds, vty, ms, 0)))
        if (v is None):
            return None
        elif al_truthy(head(gs)[7]):
            return xa_air_opt_lv_slp_gk(tail(gs), k, cx, env, bm, lds, vty, xa_air_opt_lv_slp_stores([cons(e, head(v))], cx, env, vty, tail(v)), acc, True)
        else:
            return xa_air_opt_lv_slp_gk(tail(gs), k, cx, env, bm, lds, vty, tail(v), cons(cons(e, head(v)), acc), True)

# Emits the `v.store` of each (store-entry . vector) pair at its first lane's byte offset: returns ms.
def xa_air_opt_lv_slp_stores(evs, cx, env, vty, ms):
    if (evs is None):
        return ms
    else:
        e = head(head(evs))
        args = xa_air_inst_args(nth(1, e))
        bo = xa_air_opt_lv_sv_boff(nth(2, args), nth(6, e), nth(7, e), env, cx[3], ms, cx[1])
        db = xa_air_opt_subst_op(xa_air_opt_lv_u_res(nth(1, args), cx[3], 0), env)
        v = tail(head(evs))
        m1 = tail(bo)
        m2 = (
            xa_air_opt_lv_fmsub_stores(tail(v), db, head(bo), vty, 0, m1, cx[1])
            if al_eq(head(v), sym("fmsub"))
            else (
                lambda si:
                    [cons(si, m1[0]), m1[1], m1[2]]
            )(xa_air_mk_inst(None, "v.store", [[sym("imm-type"), vty], db, head(bo), v], None, None, None))
        )
        return xa_air_opt_lv_slp_stores(tail(evs), cx, env, vty, m2)

# Constant addend (y . c) of a trace instruction `(l.add y (i c))`, `(l.add (i c) y)` or `(l.sub y (i c))` with an
# `i64` result and |c| < 2^20, or nil.
def xa_air_opt_lv_u_addk(ins):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    c1 = (xa_air_opt_loop_imm(nth(1, args)) if al_num_eq(xa_list_len(args), 2) else None)
    c0 = (xa_air_opt_loop_imm(nth(0, args)) if al_num_eq(xa_list_len(args), 2) else None)
    r = (None if (not (pairp(ds) and (tail(ds) is None) and al_equal(nth(1, head(ds)), "i64"))) else (cons(nth(0, args), c1) if (al_equal(op, "l.add") and numberp(c1) and al_truthy(xa_air_opt_licm_var_p(nth(0, args)))) else (cons(nth(1, args), c0) if (al_equal(op, "l.add") and numberp(c0) and al_truthy(xa_air_opt_licm_var_p(nth(1, args)))) else (cons(nth(0, args), al_wrap((0 - c1))) if (al_equal(op, "l.sub") and numberp(c1) and al_truthy(xa_air_opt_licm_var_p(nth(0, args)))) else None))))
    if (pairp(r) and (tail(r) < 1048576) and (tail(r) > -1048576)):
        return r
    else:
        return None

# Index operand `idx` and displacement `off` of an access with scale `sc` after folding the constant addends.
def xa_air_opt_lv_u_fold_idx(idx, sc: int, off: int, adds, d: int):
    a = (adds.get(nth(1, idx)) if (al_truthy(xa_air_opt_licm_var_p(idx)) and (d < 4)) else None)
    if (pairp(a) and
        (al_wrap((off + al_wrap((sc * tail(a))))) < 1073741824) and
        (al_wrap((off + al_wrap((sc * tail(a))))) > -1073741824)):
        return xa_air_opt_lv_u_fold_idx(head(a), sc, al_wrap((off + al_wrap((sc * tail(a))))), adds, al_wrap((d + 1)))
    else:
        return cons(idx, off)

# Instructions of the reversed trace item list `items` in trace order, every `l.loadx`/`l.storex` index's constant
# addends folded into its displacement (xa-air-opt-lv-u-fold-idx).
def xa_air_opt_lv_u_items(items, acc):
    return xa_air_opt_lv_u_fold(reverse(items), {}, None)

# Forward fold loop of xa-air-opt-lv-u-items over trace items `its` in order: returns the instruction list.
def xa_air_opt_lv_u_fold(its, adds, acc):
    if (its is None):
        return reverse(acc)
    else:
        ins = tail(head(its))
        args = xa_air_inst_args(ins)
        ak = xa_air_opt_lv_u_addk(ins)
        sc = (xa_air_opt_loop_imm(nth(3, args)) if (xa_list_len(args) >= 5) else None)
        off = (xa_air_opt_loop_imm(nth(4, args)) if (xa_list_len(args) >= 5) else None)
        mem = (
            (al_eq(head(head(its)), sym("ld")) or al_eq(head(head(its)), sym("st"))) and
            (numberp(sc) and numberp(off))
        )
        fo = (xa_air_opt_lv_u_fold_idx(nth(2, args), sc, off, adds, 0) if al_truthy(mem) else None)
        ni = (
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_opt_lv_set_nth(
                    xa_air_opt_lv_set_nth(args, 2, head(fo), 0, None),
                    4,
                    [sym("imm-i"), tail(fo)],
                    0,
                    None
                ),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if (al_truthy(mem) and (not al_equal(tail(fo), off)))
            else ins
        )
        return xa_air_opt_lv_u_fold(tail(its), (adds if (ak is None) else map_put(adds, nth(0, head(xa_air_inst_dsts(ins))), ak)), cons(ni, acc))

# Vector-loop body block.
def xa_air_opt_lv_u_body(vb_nm, vh, wc, plan, cx, bm, iv, w: int):
    fx = cx[1]
    ms = (
        None
        if (plan is None)
        else xa_air_opt_lv_slp_groups(plan, 0, cx, wc[0], bm, wc[3], [sym("vec"), plan[0], w], [xa_air_opt_lv_slp_keep(reverse(wc[2]), {}, None), wc[6], {}], None)
    )
    sv = (al_bool((not (ms is None))) and (al_eq(plan[5], sym("s")) or al_eq(plan[5], sym("s2"))))
    in_ = (xa_air_opt_lv_step_iv(nth(4, vh), iv, plan[1], ms, fx) if al_truthy(sv) else None)
    ms2 = (tail(in_) if al_truthy(sv) else ms)
    args = (xa_air_opt_lv_set_nth(nth(2, vh), iv[0], head(in_), 0, None) if al_truthy(sv) else wc[9])
    term = xa_air_opt_loop_jump([sym("blk-ref"), nth(1, vh), args])
    if (plan is None):
        return cons(
            xa_air_mk_blk(-1, vb_nm, None, xa_air_list_to_vec(xa_air_opt_lv_u_items(wc[2], None)), term, None),
            wc[6]
        )
    elif (ms2 is None):
        return None
    else:
        return cons(
            xa_air_mk_blk(
                -1,
                vb_nm,
                None,
                xa_air_list_to_vec(xa_air_opt_lv_u_sink(reverse(ms2[0]), args)),
                term,
                None
            ),
            ms2[1]
        )

# SLP body instructions `insts` (in order) with every pure integer instruction whose results only the latch jump.
def xa_air_opt_lv_u_sink(insts, jargs):
    lat = xa_air_opt_lv_u_sink_scan(reverse(insts), xa_air_opt_lv_u_sink_names(jargs, {}), {}, {})
    if al_num_eq(al_len(lat), 0):
        return insts
    else:
        return append(
            xa_air_opt_lv_u_sink_pick(insts, lat, None, None),
            xa_air_opt_lv_u_sink_pick(insts, lat, True, None)
        )

# The map `m` with the variable names among operands `as` added.
def xa_air_opt_lv_u_sink_names(as_, m):
    if (as_ is None):
        return m
    elif al_truthy(xa_air_opt_licm_var_p(head(as_))):
        return xa_air_opt_lv_u_sink_names(tail(as_), map_put(m, nth(1, head(as_)), True))
    else:
        return xa_air_opt_lv_u_sink_names(tail(as_), m)

# Backward scan of xa-air-opt-lv-u-sink over the reversed instructions `rv`: `luse` holds the names the latch jump or
# a latch-only instruction reads, `nuse` the names any other instruction reads.
def xa_air_opt_lv_u_sink_scan(rv, luse, nuse, lat):
    if (rv is None):
        return lat
    else:
        ins = head(rv)
        ds = xa_air_inst_dsts(ins)
        nm = (nth(0, head(ds)) if pairp(ds) else None)
        ok = (
            (
                (
                    (
                        xa_air_opt_lv_u_sink_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
                        if (not (nm in nuse))
                        else None
                    )
                    if (nm in luse)
                    else None
                )
                if (tail(ds) is None)
                else None
            )
            if stringp(nm)
            else None
        )
        if al_truthy(ok):
            return xa_air_opt_lv_u_sink_scan(tail(rv), xa_air_opt_lv_u_sink_names(xa_air_inst_args(ins), luse), nuse, map_put(lat, nm, True))
        else:
            return xa_air_opt_lv_u_sink_scan(tail(rv), luse, xa_air_opt_lv_u_sink_names(xa_air_inst_args(ins), nuse), lat)

# True for the pure, trap-free integer ops an SLP body may move toward its latch.
def xa_air_opt_lv_u_sink_op_p(op):
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.shl") or
                (
                    al_equal(op, "l.sar") or
                    (
                        al_equal(op, "l.and") or
                        (
                            al_equal(op, "l.or") or
                            (al_equal(op, "l.xor") or (al_equal(op, "l.fix.word") or al_equal(op, "l.val.bits")))
                        )
                    )
                )
            )
        )
    )

# Instructions of `insts` in order whose first destination is (`moved` true) or is not (`moved` nil) in `lat`.
def xa_air_opt_lv_u_sink_pick(insts, lat, moved, acc):
    if (insts is None):
        return reverse(acc)
    else:
        ds = xa_air_inst_dsts(head(insts))
        in_p = (pairp(ds) and al_bool((nth(0, head(ds)) in lat)))
        return xa_air_opt_lv_u_sink_pick(tail(insts), lat, moved, (cons(head(insts), acc) if al_eq((True if al_truthy(in_p) else None), moved) else acc))

# First dispatch stage of a trace or SLP rewrite.
def xa_air_opt_lv_u_d1(iv, dk, cx, fx, m: int):
    b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(dk[3]), fx)
    rl = xa_air_opt_lv_ev(iv[4], cx, None, tail(b0), None, 0)
    xl = (
        None
        if ((rl is None) or al_truthy(nth(3, rl)))
        else xa_air_opt_loop_emit2(
            nth(1, rl),
            "lv_xl",
            "i64",
            "lv_xo",
            "b1",
            "l.sub.ovf",
            [nth(0, rl), [sym("imm-i"), iv[12]]],
            fx
        )
    )
    xm = (
        None
        if (xl is None)
        else xa_air_opt_loop_emit2(
            nth(2, xl),
            "lv_xm",
            "i64",
            "lv_xo",
            "b1",
            "l.sub.ovf",
            [nth(0, xl), [sym("imm-i"), al_wrap((al_wrap((m - 1)) * iv[12]))]],
            fx
        )
    )
    if (xm is None):
        return None
    else:
        nf = xa_air_opt_lv_u_noflags([nth(1, xl), nth(1, xm)], nth(2, xm), fx, None)
        c1 = xa_air_opt_loop_emit(tail(nf), "lv_x1", "b1", "l.le", [head(b0), nth(0, xm)], fx)
        a1 = xa_air_opt_loop_all([head(head(nf)), head(c1)], tail(c1), fx)
        return [head(b0), nth(0, xl), head(a1), tail(a1), nth(0, xm)]

# Adds (name . entry-operand) for the vector operand of trace access `ins` to `acc` (deduplicated) when it resolves.
def xa_air_opt_lv_u_route(ins, cx, hps, dps, acc):
    fx = cx[1]
    v = xa_air_opt_lv_u_res(nth(1, xa_air_inst_args(ins)), cx[3], 0)
    nm = (nth(1, v) if al_truthy(xa_air_opt_licm_var_p(v)) else "")
    site = (xa_air_opt_licm_site(nm, fx[2], fx[0]) if al_truthy(xa_air_opt_licm_var_p(v)) else None)
    j = xa_air_opt_loop_param_idx(hps, nm, 0)
    op = (None if ((site is None) or (nm in acc) or (not al_equal(xa_air_opt_licm_type_of(nm, fx[2]), "val"))) else (v if (not (nth(0, site) in cx[0][1])) else (nth(j, dps) if ((j >= 0) and (nm in cx[6])) else None)))
    if (op is None):
        return acc
    else:
        return map_put(acc, nm, op)

# Map name -> entry operand of the outside or hot-invariant `val` vectors the trace's loads (keys `ks` of `lds`) and
# stores (`sts`) address (for xa-air-opt-lv-u-rsel).
def xa_air_opt_lv_u_routes(ks, lds, sts, cx, hps, dps, acc):
    if pairp(ks):
        return xa_air_opt_lv_u_routes(tail(ks), lds, sts, cx, hps, dps, xa_air_opt_lv_u_route(tail(lds.get(head(ks))), cx, hps, dps, acc))
    elif pairp(sts):
        return xa_air_opt_lv_u_routes(None, lds, tail(sts), cx, hps, dps, xa_air_opt_lv_u_route(tail(head(sts)), cx, hps, dps, acc))
    else:
        return acc

# Rebinds every routed vector (names `ns` of map `rm`) in the dispatch block as `(l.select c v v)`.
def xa_air_opt_lv_u_rsel(ns, rm, c, hps, ms, fx, env, args):
    if (ns is None):
        return [env, args, ms]
    else:
        e = xa_air_opt_loop_emit(ms, "lv_rb", "val", "l.select", [c, rm.get(head(ns)), rm.get(head(ns))], fx)
        j = xa_air_opt_loop_param_idx(hps, head(ns), 0)
        return xa_air_opt_lv_u_rsel(tail(ns), rm, c, hps, tail(e), fx, (env if (j >= 0) else map_put(env, head(ns), head(e))), (xa_air_opt_lv_set_nth(args, j, head(e), 0, None) if (j >= 0) else args))

# Environment `env` extended with the entries `ks` of map `m`.
def xa_air_opt_lv_u_env_plus_(ks, m, env):
    if (ks is None):
        return env
    else:
        return xa_air_opt_lv_u_env_plus_(tail(ks), m, map_put(env, head(ks), m.get(head(ks))))

# Shared dispatch prefix of a trace or SLP rewrite: stage D1 (xa-air-opt-lv-u-d1, at least `m` vector iterations) and
# the trace checks hoisted into D2 over IV bits [X0, XL + span]. Returns (list d1 hb), hb = (conds . ms), or nil.
def xa_air_opt_lv_u_pfx(fx, iv, dk, cx, wa, slp_p, m: int):
    d1 = xa_air_opt_lv_u_d1(iv, dk, cx, fx, m)
    ms1 = (None if (d1 is None) else nth(3, d1))
    xs = (None if (d1 is None) else (cons(nth(1, d1), [None, ms1[1], ms1[2]]) if al_num_eq(iv[13], 0) else xa_air_opt_loop_emit(
        [None, ms1[1], ms1[2]],
        "lv_xs",
        "i64",
        "l.add",
        [nth(1, d1), [sym("imm-i"), iv[13]]],
        fx
    )))
    hb = (
        None
        if (xs is None)
        else xa_air_opt_lv_u_hoist(wa[5], cx, nth(0, d1), head(xs), tail(xs), wa[3], slp_p)
    )
    if (hb is None):
        return None
    else:
        return [d1, hb]

# D2 tail shared by the single- and dual-width builds over the D2 conditions `conds` and state `ms`.
def xa_air_opt_lv_u_d2(fx, lp, dk, cx, wa, conds, ms, c1):
    a2 = (None if (conds is None) else xa_air_opt_loop_all(conds, ms, fx))
    ms2a = (ms if (a2 is None) else tail(a2))
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    dps = xa_air_opt_loop_param_vars(dk[1], None)
    rm = xa_air_opt_lv_u_routes(map_keys(wa[3]), wa[3], wa[4], cx, hps, dps, {})
    return [
        a2,
        xa_air_opt_lv_u_rsel(map_keys(rm), rm, (c1 if (a2 is None) else head(a2)), hps, ms2a, fx, {}, dps),
        dps
    ]

# Builds and assembles a trace or SLP rewrite.
def xa_air_opt_lv_u_build(fn, fx, lp, iv, dk, cx, plan, wa, cm):
    w128 = (2 if (plan is None) else xa_air_opt_lv_vf(plan[0]))
    pf = xa_air_opt_lv_u_pfx(fx, iv, dk, cx, wa, al_bool((not (plan is None))), (3 if (plan is None) else (1 if (w128 >= 16) else 2)))
    d1 = head(pf)
    hb = nth(1, pf)
    vty = (None if (plan is None) else [sym("vec"), plan[0], w128])
    sp = (None if (pf is None) else ([head(hb), tail(hb), {}] if (plan is None) else xa_air_opt_lv_slp_pre(plan[3], plan[4], (plan[6] if al_truthy(cm) else None), cx, vty, nth(0, d1), tail(hb), head(hb), (map_put({}, "cm", True) if al_truthy(cm) else (map_put({}, "ibc", True) if (al_equal(plan[0], "f64") and (xa_list_len(plan[4]) > 6)) else {})))))
    if (sp is None):
        return None
    else:
        tk0 = (nth(1, sp))[1]
        d2_nm = xa_air_opt_loop_fresh_blk(lp[5], "_lve", 0, fx[1], tk0)
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], map_put(tk0, d2_nm, True))
        d2 = xa_air_opt_lv_u_d2(fx, lp, dk, cx, wa, nth(0, sp), nth(1, sp), nth(2, d1))
        a2 = nth(0, d2)
        rsel = nth(1, d2)
        dps = nth(2, d2)
        ms2 = nth(2, rsel)
        hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
        vh = xa_air_opt_lv_mk_vhdr(
            lp,
            iv,
            fx,
            nth(1, d1),
            None,
            vb_nm,
            None,
            map_put(map_put(ms2[1], d2_nm, True), vb_nm, True)
        )
        env0 = xa_air_opt_lv_u_env_plus_(map_keys(nth(0, rsel)), nth(0, rsel), xa_air_opt_loop_am_from(hps, nth(2, vh), {}))
        wc = xa_air_opt_lv_u_run(lp, iv, fx, env0, nth(5, vh))
        vbr = (None if (wc is None) else xa_air_opt_lv_u_body(vb_nm, vh, wc, plan, cx, nth(2, sp), iv, w128))
        vb0 = (None if (vbr is None) else head(vbr))
        vb = (
            vb0
            if ((vb0 is None) or
                (plan is None) or
                al_truthy(xa_air_opt_lv_press_ok_p(vb0, vh, nth(2, sp), fx, cm, pairp(tail(plan[2])))))
            else None
        )
        if (vb is None):
            return None
        else:
            href = [sym("blk-ref"), lp[5], dps]
            vref = [sym("blk-ref"), nth(1, vh), nth(1, rsel)]
            wf = (xa_air_opt_lv_u_has_w_p(wa[5]) if (not (a2 is None)) else None)
            b1 = xa_air_opt_loop_disp_blk(
                dk,
                nth(3, d1),
                xa_air_mk_term("br", [nth(2, d1), [sym("blk-ref"), d2_nm, None], href], None, None)
            )
            b2 = xa_air_mk_blk(
                -1,
                d2_nm,
                None,
                xa_air_list_to_vec(reverse(ms2[0])),
                (
                    xa_air_opt_loop_jump(vref)
                    if (a2 is None)
                    else xa_air_mk_term("br", [head(a2), vref, href], None, None)
                ),
                (["lv-wdisp"] if al_truthy(wf) else None)
            )
            vhb = (xa_air_opt_lv_mark_wfh(nth(0, vh)) if al_truthy(wf) else nth(0, vh))
            return cons(xa_air_opt_loop_assemble(fn, fx, lp, {}, [b1, b2, vhb, vb], dk[0]), nth(1, vh))

# NaN tests of a dual-width SLP dispatch: an ordered self-comparison per plain scalar of `nn` that is an invariant
# leaf of `invs`, marked "nn:" in `bm` for xa-air-opt-lv-sv-comm-p (skipping keys already marked).
def xa_air_opt_lv_slp_nn(nn, invs, cx, ms, conds, bm):
    if (nn is None):
        return [conds, ms, bm]
    else:
        key = str(head(nn))
        ri = (
            xa_air_opt_lv_ev(head(nn), cx, None, ms, None, 0)
            if ((not (("nn:" + key) in bm)) and al_truthy(xa_air_opt_lv_mem_op_p(head(nn), invs)))
            else None
        )
        ce = (
            None
            if ((ri is None) or al_truthy(nth(3, ri)))
            else xa_air_opt_loop_emit(
                nth(1, ri),
                "lv_nn",
                "b1",
                "l.fcmp",
                [[sym("imm-sym"), "oeq"], nth(0, ri), nth(0, ri)],
                cx[1]
            )
        )
        if (ce is None):
            return xa_air_opt_lv_slp_nn(tail(nn), invs, cx, ms, conds, bm)
        else:
            return xa_air_opt_lv_slp_nn(tail(nn), invs, cx, tail(ce), cons(head(ce), conds), map_put(bm, ("nn:" + key), True))

# One arm of a dual-width SLP rewrite at `w` lanes per vector.
def xa_air_opt_lv_u_arm(fx, lp, iv, cx, plan, w: int, lim, pre_nm, vb_nm, vz_nm, bm0, scmap, rsel, memo, taken):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, lim, None, vb_nm, None, taken)
    bc = xa_air_opt_lv_slp_bcast(plan[4], scmap, [sym("vec"), plan[0], w], [None, nth(5, vh), memo], bm0, fx)
    bm = tail(bc)
    env0 = xa_air_opt_lv_u_env_plus_(map_keys(nth(0, rsel)), nth(0, rsel), xa_air_opt_loop_am_from(hps, nth(2, vh), {}))
    wc = xa_air_opt_lv_u_run(lp, iv, fx, env0, head(bc)[1])
    vbr = (None if (wc is None) else xa_air_opt_lv_u_body(vb_nm, vh, wc, plan, cx, bm, iv, w))
    wide_p = al_bool((w > xa_air_opt_lv_vf(plan[0])))
    if ((vbr is None) or
        (not al_truthy(xa_air_opt_lv_press_ok_p(head(vbr), vh, bm, fx, (wide_p if al_truthy(wide_p) else al_bool(("cm" in bm))), pairp(tail(plan[2])))))):
        return None
    else:
        return [
            (nth(0, vh) if (vz_nm is None) else xa_air_opt_lv_avx2_hexit(nth(0, vh), vz_nm)),
            xa_air_mk_blk(
                -1,
                pre_nm,
                None,
                xa_air_list_to_vec(reverse(head(bc)[0])),
                xa_air_opt_loop_jump([sym("blk-ref"), nth(1, vh), nth(1, rsel)]),
                None
            ),
            head(vbr),
            nth(1, vh),
            tail(vbr),
            nth(2, vh)
        ]

# Fresh block names #(d2 sel p4 p2 vb4 vb2 vz taken) of a dual-width rewrite of loop `lp`, `taken` extended with all.
def xa_air_opt_lv_u_dual_names(lp, fx, taken):
    h = lp[5]
    bi = fx[1]
    n0 = xa_air_opt_loop_fresh_blk(h, "_lve", 0, bi, taken)
    t0 = map_put(taken, n0, True)
    n1 = xa_air_opt_loop_fresh_blk(h, "_lvx", 0, bi, t0)
    t1 = map_put(t0, n1, True)
    n2 = xa_air_opt_loop_fresh_blk(h, "_vp", 0, bi, t1)
    t2 = map_put(t1, n2, True)
    n3 = xa_air_opt_loop_fresh_blk(h, "_vp", 0, bi, t2)
    t3 = map_put(t2, n3, True)
    n4 = xa_air_opt_loop_fresh_blk(h, "_vb", 0, bi, t3)
    t4 = map_put(t3, n4, True)
    n5 = xa_air_opt_loop_fresh_blk(h, "_vb", 0, bi, t4)
    t5 = map_put(t4, n5, True)
    n6 = xa_air_opt_loop_fresh_blk(h, "_vz", 0, bi, t5)
    return [n0, n1, n2, n3, n4, n5, n6, map_put(t5, n6, True)]

# Dual-width SLP rewrite of `plan` (128-bit, `w128` lanes) and `plan4` (256-bit, `2 * w128` lanes).
def xa_air_opt_lv_u_dual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, cm):
    w128 = xa_air_opt_lv_vf(plan[0])
    pf = xa_air_opt_lv_u_pfx(fx, iv, dk, cx, wa, True, 2)
    d1 = head(pf)
    hb = nth(1, pf)
    sp = (
        None
        if (pf is None)
        else xa_air_opt_lv_slp_pre(plan[3], plan[4], (plan[6] if al_truthy(cm) else None), cx, None, nth(0, d1), tail(hb), head(hb), (map_put({}, "cm", True) if al_truthy(cm) else (map_put({}, "ibc", True) if (al_equal(plan[0], "f64") and (xa_list_len(plan[4]) > 6)) else {})))
    )
    if (sp is None):
        return None
    else:
        d2 = xa_air_opt_lv_u_d2(fx, lp, dk, cx, wa, nth(0, sp), nth(1, sp), nth(2, d1))
        rsel = nth(1, d2)
        ms2 = nth(2, rsel)
        nm = xa_air_opt_lv_u_dual_names(lp, fx, ms2[1])
        arm2 = xa_air_opt_lv_u_arm(fx, lp, iv, cx, plan, w128, nth(1, d1), nm[3], nm[5], None, nth(2, sp), nth(3, sp), rsel, ms2[2], nm[7])
        lim4 = (nth(4, d1) if (al_eq(plan[5], sym("s")) or al_eq(plan4[5], sym("s2"))) else nth(1, d1))
        arm4 = (
            None
            if (arm2 is None)
            else xa_air_opt_lv_u_arm(fx, lp, iv, cx, plan4, al_wrap((2 * w128)), lim4, nm[2], nm[4], nm[6], nth(2, sp), nth(3, sp), rsel, ms2[2], nth(4, arm2))
        )
        if (arm4 is None):
            return None
        else:
            return xa_air_opt_lv_u_dual_asm(fn, fx, lp, dk, wa, d1, d2, nm, arm2, arm4)

# Blocks of a dual-width rewrite.
def xa_air_opt_lv_u_dual_asm(fn, fx, lp, dk, wa, d1, d2, nm, arm2, arm4):
    a2 = nth(0, d2)
    ms2 = nth(2, nth(1, d2))
    href = [sym("blk-ref"), lp[5], nth(2, d2)]
    sref = [sym("blk-ref"), nm[1], None]
    wf = (xa_air_opt_lv_u_has_w_p(wa[5]) if (not (a2 is None)) else None)
    sel = xa_air_opt_lv_avx2_sel(nm[1], nm[2], nm[3], nth(4, arm4), fx)
    b1 = xa_air_opt_loop_disp_blk(
        dk,
        nth(3, d1),
        xa_air_mk_term("br", [nth(2, d1), [sym("blk-ref"), nm[0], None], href], None, None)
    )
    b2 = xa_air_mk_blk(
        -1,
        nm[0],
        None,
        xa_air_list_to_vec(reverse(ms2[0])),
        (
            xa_air_opt_loop_jump(sref)
            if (a2 is None)
            else xa_air_mk_term("br", [head(a2), sref, href], None, None)
        ),
        (["lv-wdisp"] if al_truthy(wf) else None)
    )
    vz = xa_air_opt_lv_avx2_vz(nm[6], lp[5], nth(5, arm4))
    h4 = (xa_air_opt_lv_mark_wfh(nth(0, arm4)) if al_truthy(wf) else nth(0, arm4))
    h2 = (xa_air_opt_lv_mark_wfh(nth(0, arm2)) if al_truthy(wf) else nth(0, arm2))
    return cons(
        xa_air_opt_lv_avx2_eff(
            xa_air_opt_loop_assemble(
                fn,
                fx,
                lp,
                {},
                [b1, b2, head(sel), nth(1, arm4), h4, nth(2, arm4), vz, nth(1, arm2), h2, nth(2, arm2)],
                dk[0]
            )
        ),
        [nth(3, arm2), nth(3, arm4)]
    )

# Vector header block `b` with the `lv-wfh` mark added (the fast header ACR revocation must find unreachable).
def xa_air_opt_lv_mark_wfh(b):
    return xa_air_mk_blk(
        xa_air_blk_id(b),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        xa_air_blk_term(b),
        cons("lv-wfh", xa_air_blk_attrs(b))
    )

# True when the check records `chks` hold a writability probe ('w): the dispatch then proves ownership once for the
# whole vector loop, so ACR revocation (xa-air-opt-loop-unforce-fn) must be able to route it to the checked loop.
def xa_air_opt_lv_u_has_w_p(chks):
    if (chks is None):
        return None
    elif al_eq(head(head(chks)), sym("w")):
        return True
    else:
        return xa_air_opt_lv_u_has_w_p(tail(chks))

# SLP rewrite of `plan`.
def xa_air_opt_lv_u_slp(fn, fx, lp, iv, dk, cx, plan, wa, plan4):
    d0 = (
        None
        if (plan4 is None)
        else xa_air_opt_lv_u_dual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, True)
    )
    d = (
        d0
        if ((not (d0 is None)) or (plan4 is None))
        else xa_air_opt_lv_u_dual(fn, fx, lp, iv, dk, cx, plan, plan4, wa, None)
    )
    if (not (d is None)):
        return d
    else:
        r = xa_air_opt_lv_u_build(fn, fx, lp, iv, dk, cx, plan, wa, True)
        if (r is None):
            return xa_air_opt_lv_u_build(fn, fx, lp, iv, dk, cx, plan, wa, None)
        else:
            return r

# The plan of a two-latch trace when it also runs 256-bit vectors (every lane group a multiple of 2*vf lanes and
# every value-tree op supported at 256-bit width by xa-air-opt-lv-w4-ety-p), else nil.
def xa_air_opt_lv_w4_plan(plan):
    if ((not (plan is None)) and
        al_truthy(xa_air_opt_lv_w4_ety_p(plan[0], plan[2])) and
        al_truthy(xa_air_opt_lv_w4_gs_p(plan[2], al_wrap((2 * xa_air_opt_lv_vf(plan[0])))))):
        return plan
    else:
        return None

# True when lane groups `gs` of element type `ety` have a register-resident 256-bit form for every value-tree op: any
# `f64` tree, `i64` add/xor/or, `f32` add/mul/fma, or `i32`/`i8` xor/or (copies and fills always qualify).
def xa_air_opt_lv_w4_ety_p(ety, gs):
    if al_equal(ety, "f64"):
        return True
    elif al_equal(ety, "i64"):
        return xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(gs, None), ["v.add", "v.xor", "v.or"])
    elif al_equal(ety, "f32"):
        return xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(gs, None), ["v.add", "v.mul", "v.fma"])
    elif (al_equal(ety, "i32") or al_equal(ety, "i8")):
        return xa_air_opt_lv_w4_ops_p(xa_air_opt_lv_ms_trees(gs, None), ["v.xor", "v.or"])
    else:
        return None

# True when every op node of the value trees in worklist `wl` is in `allow` (no unary node).
def xa_air_opt_lv_w4_ops_p(wl, allow):
    if (wl is None):
        return True
    elif (head(wl) is None):
        return xa_air_opt_lv_w4_ops_p(tail(wl), allow)
    elif al_eq(head(head(wl)), sym("o")):
        return (
            xa_air_opt_lv_w4_ops_p(cons(nth(2, head(wl)), cons(nth(3, head(wl)), tail(wl))), allow)
            if al_truthy(xa_air_opt_licm_str_in_p(nth(1, head(wl)), allow))
            else None
        )
    elif al_eq(head(head(wl)), sym("f")):
        return (
            xa_air_opt_lv_w4_ops_p(append(tail(tail(head(wl))), tail(wl)), allow)
            if al_truthy(xa_air_opt_licm_str_in_p(nth(1, head(wl)), allow))
            else None
        )
    elif al_eq(head(head(wl)), sym("u")):
        return None
    else:
        return xa_air_opt_lv_w4_ops_p(tail(wl), allow)

# True when every lane group of `gs` holds a multiple of `w256` lanes.
def xa_air_opt_lv_w4_gs_p(gs, w256: int):
    if (gs is None):
        return True
    elif ((w256 > 0) and al_num_eq((head(gs)[0] % w256), 0)):
        return xa_air_opt_lv_w4_gs_p(tail(gs), w256)
    else:
        return None

# True when the vector body `vb` under the vector header `vh` fits the register budget (xa-air-opt-lv-press).
def xa_air_opt_lv_press_ok_p(vb, vh, bm, fx, strict, multi):
    p = xa_air_opt_lv_press(vb, vh, bm, fx)
    return (
        (al_bool((not (al_truthy(strict) or al_truthy(multi)))) or al_bool((head(p) <= 14))) and
        (al_bool((not al_truthy(multi))) or al_bool((tail(p) <= 11)))
    )

# Peak register demand (xmm . gpr) of the vector body `vb` under the vector header `vh`, after the repeated pure.
def xa_air_opt_lv_press(vb, vh, bm, fx):
    hi = xa_air_blk_insts(nth(0, vh))
    hg = xa_air_opt_lv_press_gvn(hi, 0, al_len(hi), {}, {}, None)
    bi = xa_air_blk_insts(vb)
    g = xa_air_opt_lv_press_gvn(bi, 0, al_len(bi), nth(1, hg), nth(2, hg), None)
    insts = xa_air_list_to_vec(reverse(nth(0, g)))
    n = al_len(insts)
    bt = xa_air_opt_lv_press_defs(insts, 0, n, {})
    pt = xa_air_opt_lv_press_ds(xa_air_blk_params(nth(0, vh)), {})
    ta = xa_air_term_args(xa_air_blk_term(vb))
    ja = (
        xa_air_opt_subst_ops(nth(2, head(ta)), nth(1, g), None)
        if al_truthy(xa_air_opt_loop_ref_p(head(ta)))
        else None
    )
    s0 = xa_air_opt_lv_press_use(ja, bt, pt, bm, fx, [{}, {}, {}, {}, 0, 0])
    s = xa_air_opt_lv_press_scan(insts, n, bt, pt, bm, fx, s0)
    return cons(al_wrap((s[4] + al_len(s[2]))), al_wrap((al_wrap((s[5] + al_len(s[3]))) + 1)))

# Instructions of insts[i..n) (renamed through `cn`) without the repeats of a pure single-result computation (same.
def xa_air_opt_lv_press_gvn(insts, i: int, n: int, cn, seen, acc):
    if (i >= n):
        return [acc, cn, seen]
    else:
        si = xa_air_opt_subst_inst(al_vec_ref(insts, i), cn)
        ds = xa_air_inst_dsts(si)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(si))
        key = (
            str([op, xa_air_inst_args(si), xa_air_inst_attrs(si)])
            if (pairp(ds) and (tail(ds) is None) and al_eq(xa_air_opt_licm_op_class(op), sym("pure")))
            else None
        )
        old = (None if (key is None) else seen.get(key))
        if (not (old is None)):
            return xa_air_opt_lv_press_gvn(insts, al_wrap((i + 1)), n, map_put(cn, nth(0, head(ds)), old), seen, acc)
        elif (key is None):
            return xa_air_opt_lv_press_gvn(insts, al_wrap((i + 1)), n, cn, seen, cons(si, acc))
        else:
            return xa_air_opt_lv_press_gvn(insts, al_wrap((i + 1)), n, cn, map_put(seen, key, [sym("var"), nth(0, head(ds))]), cons(si, acc))

# Backward pressure scan over insts[0..i) from state #(lx lg ox og px.
def xa_air_opt_lv_press_scan(insts, i: int, bt, pt, bm, fx, s):
    if (i <= 0):
        return s
    else:
        ins = al_vec_ref(insts, al_wrap((i - 1)))
        ds = xa_air_opt_lv_press_dnames(xa_air_inst_dsts(ins), None)
        if (pairp(ds) and (not al_truthy(xa_air_opt_lv_press_live_p(ds, s)))):
            return xa_air_opt_lv_press_scan(insts, al_wrap((i - 1)), bt, pt, bm, fx, s)
        else:
            s1 = xa_air_opt_lv_press_use(ds, bt, pt, bm, fx, s)
            nx = al_len(s1[0])
            ng = al_len(s1[1])
            s2 = xa_air_opt_lv_press_kill(ds, [s1[0], s1[1], s1[2], s1[3], (nx if (nx > s1[4]) else s1[4]), (ng if (ng > s1[5]) else s1[5])])
            return xa_air_opt_lv_press_scan(insts, al_wrap((i - 1)), bt, pt, bm, fx, xa_air_opt_lv_press_use(xa_air_inst_args(ins), bt, pt, bm, fx, s2))

# True when a destination operand of `ds` is live in the body sets of scan state `s`.
def xa_air_opt_lv_press_live_p(ds, s):
    if (ds is None):
        return None
    elif ((nth(1, head(ds)) in s[0]) or (nth(1, head(ds)) in s[1])):
        return True
    else:
        return xa_air_opt_lv_press_live_p(tail(ds), s)

# Scan state `s` after the operands `as` are read: body values (typed in `bt`) join the live sets lx (XMM) / lg
# (GPR), values from outside the body the whole-loop sets ox / og (classes from xa-air-opt-lv-press-of).
def xa_air_opt_lv_press_use(as_, bt, pt, bm, fx, s):
    if (as_ is None):
        return s
    elif (not al_truthy(xa_air_opt_licm_var_p(head(as_)))):
        return xa_air_opt_lv_press_use(tail(as_), bt, pt, bm, fx, s)
    else:
        nm = nth(1, head(as_))
        c = xa_air_opt_lv_press_of(nm, bt, pt, bm, fx)
        j = ((0 if (nm in bt) else 2) if al_eq(c, sym("x")) else (1 if (nm in bt) else 3))
        return xa_air_opt_lv_press_use(tail(as_), bt, pt, bm, fx, xa_air_opt_lv_ps_set(s, j, map_put(al_vec_ref(s, j), nm, True)))

# Scan state `s` with the destination operands `ds` removed from the live body sets.
def xa_air_opt_lv_press_kill(ds, s):
    if (ds is None):
        return s
    else:
        nm = nth(1, head(ds))
        return xa_air_opt_lv_press_kill(tail(ds), [
            (map_del(s[0], nm) if (nm in s[0]) else s[0]),
            (map_del(s[1], nm) if (nm in s[1]) else s[1]),
            s[2],
            s[3],
            s[4],
            s[5]
        ])

# Pressure scan state `s` with field j (0..5) replaced by `v`.
def xa_air_opt_lv_ps_set(s, j: int, v):
    return [
        (v if al_num_eq(j, 0) else s[0]),
        (v if al_num_eq(j, 1) else s[1]),
        (v if al_num_eq(j, 2) else s[2]),
        (v if al_num_eq(j, 3) else s[3]),
        (v if al_num_eq(j, 4) else s[4]),
        (v if al_num_eq(j, 5) else s[5])
    ]

# Operands `(var name)` of the destination list `ds`.
def xa_air_opt_lv_press_dnames(ds, acc):
    if (ds is None):
        return reverse(acc)
    else:
        return xa_air_opt_lv_press_dnames(tail(ds), cons([sym("var"), nth(0, head(ds))], acc))

# Type map (name -> type) of the destinations.
def xa_air_opt_lv_press_defs(insts, i: int, n: int, m):
    if (i >= n):
        return m
    else:
        return xa_air_opt_lv_press_defs(insts, al_wrap((i + 1)), n, xa_air_opt_lv_press_ds(xa_air_inst_dsts(al_vec_ref(insts, i)), m))

# Type map `m` extended with the (name type ...) entries of a destination or parameter list.
def xa_air_opt_lv_press_ds(ds, m):
    if (ds is None):
        return m
    else:
        return xa_air_opt_lv_press_ds(tail(ds), map_put(m, nth(0, head(ds)), nth(1, head(ds))))

# Register class ('x XMM or 'g GPR) of a value the vector body reads: its body type (`bt`), else its vector-header
# parameter type (`pt`), a hoisted broadcast (marked "bc:" in `bm`), else its function-wide type.
def xa_air_opt_lv_press_of(nm, bt, pt, bm, fx):
    return xa_air_opt_lv_press_cls((bt.get(nm) if (nm in bt) else (pt.get(nm) if (nm in pt) else ([sym("vec")] if (("bc:" + nm) in bm) else xa_air_opt_licm_type_of(nm, fx[2])))))

# Register class of a value type: 'x for vector and floating-point types, else 'g (`b1` results live in GPRs too).
def xa_air_opt_lv_press_cls(ty):
    if pairp(ty):
        return sym("x")
    elif (al_equal(ty, "f64") or al_equal(ty, "f32")):
        return sym("x")
    else:
        return sym("g")

# Per-iteration change of byte-position root `r` (a canonical form) when the IV's raw bits advance by `c`.
def xa_air_opt_lv_dv(r, cx, c: int, d: int):
    if (r is None):
        return 0
    elif (d > 12):
        return None
    elif (al_eq(head(r), sym("bits")) and al_equal(nth(1, r), [sym("hp"), cx[4]])):
        if al_truthy(cx[5]):
            return c
        else:
            return None
    elif (al_eq(head(r), sym("hp")) and al_equal(nth(1, r), cx[4])):
        if al_truthy(cx[5]):
            return None
        else:
            return c
    elif (al_eq(head(r), sym("add")) or al_eq(head(r), sym("sub"))):
        return xa_air_opt_lv_dv2(r, cx, c, d)
    elif (al_eq(head(r), sym("sar")) or al_eq(head(r), sym("x8")) or al_eq(head(r), sym("x4"))):
        return xa_air_opt_lv_dv1(r, cx, c, d)
    elif (al_eq(head(r), sym("o")) or al_eq(head(r), sym("hp"))):
        return 0
    elif (al_eq(head(r), sym("bits")) and
        pairp(nth(1, r)) and
        (al_eq(head(nth(1, r)), sym("o")) or al_eq(head(nth(1, r)), sym("hp")))):
        return 0
    elif (al_eq(head(r), sym("v")) and
        al_truthy((
            lambda e:
                (pairp(e) and al_bool((nth(3, e) is None)))
        )(xa_air_opt_lv_ev([sym("var"), nth(1, r)], cx, None, xa_air_opt_loop_ms({}), None, 0)))):
        return 0
    else:
        return None

# Change of an untagging ('sar r) (exact when the inner change is a multiple of 8) or a scaling ('x8 / 'x4 r) for
# xa-air-opt-lv-dv.
def xa_air_opt_lv_dv1(r, cx, c: int, d: int):
    x = xa_air_opt_lv_dv(nth(1, r), cx, c, al_wrap((d + 1)))
    if (not numberp(x)):
        return None
    elif al_eq(head(r), sym("x8")):
        return al_wrap((8 * x))
    elif al_eq(head(r), sym("x4")):
        return al_wrap((4 * x))
    elif al_num_eq((x & 7), 0):
        return al_wrap((x // 8))
    else:
        return None

# Change of a sum or difference root for xa-air-opt-lv-dv.
def xa_air_opt_lv_dv2(r, cx, c: int, d: int):
    x = xa_air_opt_lv_dv(nth(1, r), cx, c, al_wrap((d + 1)))
    y = xa_air_opt_lv_dv(nth(2, r), cx, c, al_wrap((d + 1)))
    if (numberp(x) and numberp(y)):
        if al_eq(head(r), sym("add")):
            return al_wrap((x + y))
        else:
            return al_wrap((x - y))
    else:
        return None

# One-lane groups #(u lanes dterm droot trees es c0 early) of the single-latch store entries `es`: each stores
# element type `ety` at a root advancing `eb` bytes per iteration (IV raw step `c`) and has a value tree.
def xa_air_opt_lv_s_gbuild(es, cx, c: int, u: int, eb: int, ety, lds, acc):
    if (es is None):
        return reverse(acc)
    else:
        e = head(es)
        t0 = (
            xa_air_opt_lv_vt(nth(8, e), cx, ety, lds, 0)
            if (al_equal(nth(2, e), ety) and al_equal(xa_air_opt_lv_dv(nth(4, e), cx, c, 0), eb))
            else None
        )
        if (t0 is None):
            return None
        else:
            return xa_air_opt_lv_s_gbuild(tail(es), cx, c, u, eb, ety, lds, cons([u, map_put({}, 0, e), nth(3, e), nth(4, e), [t0], [e], nth(5, e), None], acc))

# SLP plan (xa-air-opt-lv-ms-plan) of a single-latch trace whose lanes are `u` consecutive iterations.
def xa_air_opt_lv_s_plan(ws, cx, c: int, u: int):
    es = xa_air_opt_lv_slp_ents(reverse(ws[4]), cx, None)
    ety = (nth(2, head(es)) if pairp(es) else "")
    eb = xa_air_opt_lv_eb(ety)
    gs = (
        xa_air_opt_lv_s_gbuild(es, cx, c, u, eb, ety, ws[3], None)
        if (pairp(es) and (eb > 0) and (xa_list_len(es) <= 4))
        else None
    )
    return xa_air_opt_lv_ms_plan(gs, ety, u, sym("s"), cx, c, {}, ws[3])

# Element type of the first store in walk state `wa`, or "".
# local
def xa_air_opt_lv_s_ety(wa):
    sts = wa[4]
    s0 = (tail(head(sts)) if pairp(sts) else None)
    a0 = (None if (s0 is None) else head(xa_air_inst_args(s0)))
    if (pairp(a0) and al_eq(head(a0), sym("imm-type"))):
        return str(nth(1, a0))
    else:
        return ""

# Validate/resize 2-lane groups `gs` for `u` iterations (1 -> 2 lanes, 2 -> 4 lanes) advancing `2*eb` bytes per iter.
# local
def xa_air_opt_lv_s2_gs(gs, cx, c: int, u: int, eb: int, acc):
    if (gs is None):
        return reverse(acc)
    else:
        gr = head(gs)
        if (al_num_eq(gr[0], 2) and al_equal(xa_air_opt_lv_dv(gr[3], cx, c, 0), al_wrap((2 * eb)))):
            return xa_air_opt_lv_s2_gs(tail(gs), cx, c, u, eb, cons([al_wrap((2 * u)), gr[1], gr[2], gr[3], gr[4], gr[5], gr[6], None], acc))
        else:
            return None

# 2x-unrolled single-latch SLP plan (`mode = 's2`, `u = 1` for 128-bit or `u = 2` for 256-bit) over 2-lane groups.
# local
def xa_air_opt_lv_s2_plan(ws, cx, c: int, u: int):
    es = xa_air_opt_lv_slp_ents(reverse(ws[4]), cx, None)
    ety = (nth(2, head(es)) if pairp(es) else "")
    eb = xa_air_opt_lv_eb(ety)
    ps = (
        xa_air_opt_lv_slp_part(es, None, {})
        if (pairp(es) and al_num_eq(xa_air_opt_lv_vf(ety), 2))
        else None
    )
    gs0 = (
        xa_air_opt_lv_slp_gbuild(ps, cx, ety, ws[3], None)
        if (pairp(ps) and (xa_list_len(ps) <= 4))
        else None
    )
    gs = (None if (gs0 is None) else xa_air_opt_lv_s2_gs(gs0, cx, c, u, eb, None))
    return xa_air_opt_lv_ms_plan(gs, ety, u, sym("s2"), cx, c, {}, ws[3])

# 256-bit `s2` plan doubling a 2-lane two-latch `plan` across 2 iterations when `iv.k == iv.step` and ops fit 256-bit.
# local
def xa_air_opt_lv_w4_s2_plan(plan, ws, cx, iv):
    ety = ("" if (plan is None) else plan[0])
    eb = xa_air_opt_lv_eb(ety)
    c = iv[5]
    if ((not (plan is None)) and
        al_num_eq(xa_air_opt_lv_vf(ety), 2) and
        al_num_eq(iv[12], c) and
        al_truthy(xa_air_opt_lv_w4_ety_p(ety, plan[2]))):
        gs = xa_air_opt_lv_s2_gs(plan[2], cx, c, 2, eb, None)
        if (gs is None):
            return None
        else:
            return xa_air_opt_lv_ms_plan(gs, ety, 2, sym("s2"), cx, c, {}, ws[3])
    else:
        return None

# True when every dispatch pair or `'noov` guard of `ps` is in `qs` (so a 256-bit arm never drops a guard).
# local
def xa_air_opt_lv_sub_p(ps, qs):
    return (
        True
        if (ps is None)
        else (xa_air_opt_lv_sub_p(tail(ps), qs) if al_truthy(xa_air_opt_lv_mem_op_p(head(ps), qs)) else None)
    )

# Attempts the iteration-lane SLP rewrite of a canonical single-latch loop (`lp`, `iv`, `step = 1` or 2x-unrolled `step = 2`).
def xa_air_opt_lv_s_try(fn, fx, lp, iv):
    c = iv[5]
    unit = (8 if al_truthy(iv[2]) else 1)
    s2_p = al_bool(al_num_eq(c, al_wrap((2 * unit))))
    wa = (xa_air_opt_lv_u_run(lp, iv, fx, {}, {}) if al_eq(iv[8], sym("add")) else None)
    vf = (0 if (wa is None) else xa_air_opt_lv_vf(xa_air_opt_lv_s_ety(wa)))
    if ((vf <= 0) or (al_truthy(s2_p) and (not al_num_eq(vf, 2)))):
        return None
    else:
        lp2 = [lp[0], lp[1], lp[2], lp[3], lp[4], lp[5], wa[8], lp[7]]
        iv2 = [
            iv[0],
            iv[1],
            iv[2],
            iv[3],
            iv[4],
            c,
            iv[6],
            iv[7],
            sym("add"),
            None,
            None,
            None,
            (c if al_truthy(s2_p) else al_wrap((vf * c))),
            (0 if al_truthy(s2_p) else al_wrap((al_wrap((vf - 1)) * c)))
        ]
        hblk = al_vec_ref(fx[0], lp[0])
        hps = xa_air_blk_params(hblk)
        pwfm = xa_air_opt_lv_u_pwf_map(hps, xa_air_blk_attrs(hblk), {})
        hinv = xa_air_opt_lv_u_hinv(hps, lp2[6], 0, iv[0], {})
        npwf = xa_air_opt_lv_u_pwf_cnt(hps, lp2[6], 0, iv[0], pwfm, 0)
        dk = xa_air_opt_loop_disp(lp2, fx, {})
        cx = [lp2, fx, dk[2], wa[1], iv[1], iv[2], hinv]
        inv_ok = al_bool(al_num_eq(al_wrap((al_len(hinv) + npwf)), al_wrap((xa_list_len(hps) - 1))))
        plan = (None if (not al_truthy(inv_ok)) else (xa_air_opt_lv_s2_plan(wa, cx, c, 1) if al_truthy(s2_p) else xa_air_opt_lv_s_plan(wa, cx, c, vf)))
        p4 = (
            (
                xa_air_opt_lv_s2_plan(wa, cx, c, 2)
                if al_truthy(s2_p)
                else xa_air_opt_lv_s_plan(wa, cx, c, al_wrap((2 * vf)))
            )
            if ((not (plan is None)) and al_truthy(xa_air_opt_lv_w4_ety_p(plan[0], plan[2])))
            else None
        )
        plan4 = (p4 if ((not (p4 is None)) and al_truthy(xa_air_opt_lv_sub_p(p4[3], plan[3]))) else None)
        if (plan is None):
            return None
        else:
            return xa_air_opt_lv_u_slp(fn, fx, lp2, iv2, dk, cx, plan, wa, plan4)

# True when a header parameter other than the IV (index `pidx`) is a loop-carried `f64` (not in `hinv`).
def xa_air_opt_lv_u_facc_p(hps, hinv, pidx: int, k: int):
    if (hps is None):
        return None
    elif ((not al_num_eq(k, pidx)) and
        al_equal(nth(1, head(hps)), "f64") and
        (not (nth(0, head(hps)) in hinv))):
        return True
    else:
        return xa_air_opt_lv_u_facc_p(tail(hps), hinv, pidx, al_wrap((k + 1)))

# Attempts the hot-path trace / SLP rewrite of the two-latch loop headed by `h`.
def xa_air_opt_lv_u_try(fn, fx, h: int):
    g = (
        None
        if al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "acr-preempt"))
        else xa_air_opt_lv_u_guard(h, fx)
    )
    lp0 = (None if (g is None) else xa_air_opt_lv_u_rec(h, g, fx))
    iv = (None if ((lp0 is None) or al_eq(lp0, sym("entry"))) else xa_air_opt_lv_u_iv(lp0, g, fx))
    wa = (None if (iv is None) else xa_air_opt_lv_u_run(lp0, iv, fx, {}, {}))
    if al_eq(lp0, sym("entry")):
        return sym("entry")
    elif (wa is None):
        return None
    else:
        lp = [lp0[0], lp0[1], lp0[2], lp0[3], lp0[4], lp0[5], wa[8], lp0[7]]
        hps = xa_air_blk_params(al_vec_ref(fx[0], h))
        hinv = xa_air_opt_lv_u_hinv(hps, lp[6], 0, iv[0], {})
        dk = xa_air_opt_loop_disp(lp, fx, {})
        cx = [lp, fx, dk[2], wa[1], iv[1], iv[2], hinv]
        plan = (
            xa_air_opt_lv_slp_plan(wa, cx)
            if al_num_eq(al_len(hinv), al_wrap((xa_list_len(hps) - 1)))
            else None
        )
        p4a = xa_air_opt_lv_w4_plan(plan)
        p4b = (p4a if (not (p4a is None)) else xa_air_opt_lv_w4_s2_plan(plan, wa, cx, iv))
        p4 = (p4b if ((not (p4b is None)) and al_truthy(xa_air_opt_lv_sub_p(p4b[3], plan[3]))) else None)
        r = (None if (plan is None) else xa_air_opt_lv_u_slp(fn, fx, lp, iv, dk, cx, plan, wa, p4))
        if (not (r is None)):
            return r
        elif ((not (plan is None)) and (tail(plan[2]) is None)):
            return None
        elif ((wa[5] is None) or al_truthy(xa_air_opt_lv_u_facc_p(hps, hinv, iv[0], 0))):
            return None
        else:
            return xa_air_opt_lv_u_build(fn, fx, lp, iv, dk, cx, None, wa, None)

# True when `insts[i..n)` contains a `call.rt` to an `rt_ffi_*` routine.
# local
def xa_air_opt_loop_ffi_has_rt_p(insts, i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        if (al_equal(op, "call.rt") and
            al_truthy((
                lambda cn:
                    (string_eq_at(cn, 0, "rt_ffi_") if stringp(cn) else None)
            )(xa_air_v_callee_name(xa_air_inst_args(ins))))):
            return True
        else:
            return xa_air_opt_loop_ffi_has_rt_p(insts, al_wrap((i + 1)), n)

# True when block id `bid` is a cold block containing a `call.rt rt_ffi_*`.
def xa_air_opt_loop_ffi_cold_p(bid, blocks):
    if (not numberp(bid)):
        return None
    else:
        blk = al_vec_ref(blocks, bid)
        insts = xa_air_blk_insts(blk)
        return (
            xa_air_opt_loop_ffi_has_rt_p(insts, 0, al_len(insts))
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))
            else None
        )

# Returns `(op . need-fix-p)` when `a` is an invariant `i64` (already materializable, `need-fix-p = nil`) or
# `(l.val.bits pv)` for an invariant `val` var `pv` (`need-fix-p = t`), else nil.
# local
def xa_air_opt_loop_ffi_inv_wp(a, lp, fx):
    if al_truthy(xa_air_opt_loop_inv_i64_p(a, lp, fx)):
        return cons(a, None)
    elif (al_equal(xa_air_opt_loop_def_op(a, fx), "l.val.bits") and
        al_truthy((
            lambda va:
                (
                    (
                        xa_air_opt_loop_inv_p(va, lp, fx)
                        if al_equal(xa_air_opt_licm_type_of(nth(1, va), fx[2]), "val")
                        else None
                    )
                    if al_truthy(xa_air_opt_licm_var_p(va))
                    else None
                )
        )(head(xa_air_opt_loop_def_args(a, fx))))):
        return cons(head(xa_air_opt_loop_def_args(a, fx)), True)
    else:
        return None

# True when operand `a` is `(l.tc.load (type i64) (sym sandbox))`.
# local
def xa_air_opt_loop_ffi_sb_op_p(a, fx):
    ins = (xa_air_opt_loop_def(nth(1, a), fx) if al_truthy(xa_air_opt_licm_var_p(a)) else None)
    return (
        xa_air_opt_licm_sandbox_tc_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
        if (not (ins is None))
        else None
    )

# Match `(l.add a0 a1)` as `(wp-spec . wo-spec)` with one invariant base and one linear offset (`sar = nil`, <= 1 term).
# local
def xa_air_opt_loop_ffi_sum_parts(a0, a1, lp, iv, fx):
    w0 = xa_air_opt_loop_ffi_inv_wp(a0, lp, fx)
    s1 = (None if (w0 is None) else xa_air_opt_loop_idx(a1, lp, iv, fx))
    if ((not (s1 is None)) and (not al_truthy(nth(2, s1))) and (xa_list_len(nth(2, nth(0, s1))) <= 1)):
        return cons(w0, s1)
    else:
        w1 = xa_air_opt_loop_ffi_inv_wp(a1, lp, fx)
        s0 = (None if (w1 is None) else xa_air_opt_loop_idx(a0, lp, iv, fx))
        if ((not (s0 is None)) and (not al_truthy(nth(2, s0))) and (xa_list_len(nth(2, nth(0, s0))) <= 1)):
            return cons(w1, s0)
        else:
            return None

# Inspect non-cold body block `b` for an FFI guard branching to a cold `rt_ffi_*` block: returns `(kind bid pass-arm
# wp-spec extra)` or nil.
def xa_air_opt_loop_ffi_check(b, lp, iv, fx):
    blocks = fx[0]
    blkidx = fx[1]
    term = xa_air_blk_term(al_vec_ref(blocks, b))
    targs = (None if (term is None) else xa_air_term_args(term))
    c = (
        nth(0, targs)
        if ((not (term is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(targs), 3) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, targs))))
        else None
    )
    cop = ("" if (c is None) else xa_air_opt_loop_def_op(c, fx))
    ca = (None if (c is None) else xa_air_opt_loop_def_args(c, fx))
    tbid = (None if (c is None) else blkidx.get(nth(1, nth(1, targs))))
    fbid = (None if (c is None) else blkidx.get(nth(1, nth(2, targs))))
    if ((c is None) or (not al_num_eq(xa_list_len(ca), 2))):
        return None
    elif (al_equal(cop, "l.eq") and
        al_equal(xa_air_opt_loop_imm(nth(1, ca)), 2) and
        al_truthy(xa_air_opt_loop_ffi_sb_op_p(nth(0, ca), fx)) and
        al_truthy(xa_air_opt_loop_ffi_cold_p(tbid, blocks))):
        return [sym("sb"), b, 2, None, None]
    elif (al_equal(cop, "l.ne") and
        al_equal(xa_air_opt_loop_imm(nth(1, ca)), 2) and
        al_truthy(xa_air_opt_loop_ffi_sb_op_p(nth(0, ca), fx)) and
        al_truthy(xa_air_opt_loop_ffi_cold_p(fbid, blocks))):
        return [sym("sb"), b, 1, None, None]
    elif (not al_truthy(xa_air_opt_loop_ffi_cold_p(fbid, blocks))):
        return None
    elif (al_equal(cop, "l.eq") and
        al_equal(xa_air_opt_loop_imm(nth(1, ca)), 0) and
        al_equal(xa_air_opt_loop_def_op(nth(0, ca), fx), "l.and") and
        al_truthy((
            lambda aa:
                (al_bool(al_num_eq(xa_list_len(aa), 2)) and al_equal(xa_air_opt_loop_imm(nth(1, aa)), 7))
        )(xa_air_opt_loop_def_args(nth(0, ca), fx)))):
        ws = xa_air_opt_loop_ffi_inv_wp(nth(0, xa_air_opt_loop_def_args(nth(0, ca), fx)), lp, fx)
        if (ws is None):
            return None
        else:
            return [sym("fix"), b, 1, ws, None]
    elif ((al_equal(cop, "l.gt") or al_equal(cop, "l.ge")) and
        al_equal(xa_air_opt_loop_imm(nth(1, ca)), 0)):
        lhs = nth(0, ca)
        ge_p = al_equal(cop, "l.ge")
        ws = xa_air_opt_loop_ffi_inv_wp(lhs, lp, fx)
        if (not (ws is None)):
            return [sym("pos"), b, 1, ws, ge_p]
        elif (al_equal(xa_air_opt_loop_def_op(lhs, fx), "l.add") and
            al_num_eq(xa_list_len(xa_air_opt_loop_def_args(lhs, fx)), 2)):
            la = xa_air_opt_loop_def_args(lhs, fx)
            sp = xa_air_opt_loop_ffi_sum_parts(nth(0, la), nth(1, la), lp, iv, fx)
            if (sp is None):
                return None
            else:
                return [sym("sum"), b, 1, head(sp), [tail(sp), ge_p]]
        else:
            return None
    else:
        return None

# Collect FFI guards across non-cold body blocks dominated by the loop guard's continuing arm (up to 64).
def xa_air_opt_loop_ffi_checks(bids, lp, iv, fx, acc):
    if ((bids is None) or (xa_list_len(acc) >= 64)):
        return reverse(acc)
    elif (al_num_eq(head(bids), lp[0]) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], head(bids))), "cold")) or
        (not al_truthy(xa_air_v_dom_p(fx[1].get(nth(1, iv[6])), head(bids), fx[5])))):
        return xa_air_opt_loop_ffi_checks(tail(bids), lp, iv, fx, acc)
    else:
        ck = xa_air_opt_loop_ffi_check(head(bids), lp, iv, fx)
        return xa_air_opt_loop_ffi_checks(tail(bids), lp, iv, fx, (acc if (ck is None) else cons(ck, acc)))

# Record each FFI guard's forced pass arm in forcing map `m`.
def xa_air_opt_loop_ffi_fmap(fcks, m):
    if (fcks is None):
        return m
    else:
        return xa_air_opt_loop_ffi_fmap(tail(fcks), map_put(m, nth(1, head(fcks)), nth(2, head(fcks))))

# Force each FFI guard block in cloned blocks `cblks` to jump along its pass arm.
def xa_air_opt_loop_ffi_force(fcks, cblks, blocks, bmap):
    if (fcks is None):
        return cblks
    else:
        fc = head(fcks)
        return xa_air_opt_loop_ffi_force(tail(fcks), xa_air_opt_loop_force(cblks, [nth(1, fc)], blocks, bmap, nth(2, fc)), blocks, bmap)

# Materialize FFI base `ws = (op . need-fix-p)` into dispatch state `st`, adding `mwp & 7 == 0` when `need-fix-p`.
# local
def xa_air_opt_loop_ffi_mat_wp(ws, lp, fx, am, st):
    r = xa_air_opt_loop_mat(head(ws), lp, fx, am, st[2], 0)
    if (r is None):
        return None
    else:
        st1 = [st[0], st[1], tail(r)]
        if (not al_truthy(tail(ws))):
            return cons(head(r), st1)
        else:
            vb = xa_air_opt_loop_semit(st1, "lv_fw", "i64", "l.val.bits", [head(r)], fx)
            tg = xa_air_opt_loop_semit(tail(vb), "lv_ft", "i64", "l.and", [head(vb), [sym("imm-i"), 7]], fx)
            st2 = xa_air_opt_loop_good("l.eq", head(tg), [sym("imm-i"), 0], tail(tg), fx)
            return cons(head(vb), st2)

# Emit dispatch check for one FFI guard `fc` into `(st . seen)`, or nil if an operand cannot materialize.
# local
def xa_air_opt_loop_ffi_cond1(fc, lp, iv, fx, am, ep, st, seen):
    k = nth(0, fc)
    if al_eq(k, sym("sb")):
        if ("sb" in seen):
            return cons(st, seen)
        else:
            sb = xa_air_opt_loop_semit(
                st,
                "lv_sb",
                "i64",
                "l.tc.load",
                [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
                fx
            )
            st1 = xa_air_opt_loop_good("l.ne", head(sb), [sym("imm-i"), 2], tail(sb), fx)
            return cons(st1, map_put(seen, "sb", True))
    elif al_eq(k, sym("fix")):
        mw = xa_air_opt_loop_ffi_mat_wp(nth(3, fc), lp, fx, am, st)
        if (mw is None):
            return None
        else:
            key = ("fx:" + str(head(mw)))
            if (key in seen):
                return cons(tail(mw), seen)
            else:
                tg = xa_air_opt_loop_semit(tail(mw), "lv_ft", "i64", "l.and", [head(mw), [sym("imm-i"), 7]], fx)
                st1 = xa_air_opt_loop_good("l.eq", head(tg), [sym("imm-i"), 0], tail(tg), fx)
                return cons(st1, map_put(seen, key, True))
    elif al_eq(k, sym("pos")):
        mw = xa_air_opt_loop_ffi_mat_wp(nth(3, fc), lp, fx, am, st)
        if (mw is None):
            return None
        else:
            op = ("l.ge" if al_truthy(nth(4, fc)) else "l.gt")
            key = (op + (":" + str(head(mw))))
            if (key in seen):
                return cons(tail(mw), seen)
            else:
                return cons(xa_air_opt_loop_good(op, head(mw), [sym("imm-i"), 0], tail(mw), fx), map_put(seen, key, True))
    else:
        mw = xa_air_opt_loop_ffi_mat_wp(nth(3, fc), lp, fx, am, st)
        sp = nth(0, nth(4, fc))
        ge_p = nth(1, nth(4, fc))
        l = nth(0, sp)
        rs = (
            (None if (mw is None) else cons(None, tail(mw)[2]))
            if ((mw is None) or (nth(1, l) is None))
            else xa_air_opt_loop_mat(nth(1, l), lp, fx, am, tail(mw)[2], 0)
        )
        rt = (None if (rs is None) else xa_air_opt_loop_mat_ts(nth(2, l), lp, fx, am, tail(rs), None))
        if (rt is None):
            return None
        else:
            st0 = [tail(mw)[0], tail(mw)[1], tail(rt)]
            sv = head(rs)
            s = nth(0, l)
            bx = al_eq(nth(1, sp), sym("x"))
            st1 = (st0 if (sv is None) else xa_air_opt_loop_good("l.ge", sv, [sym("imm-i"), 0], st0, fx))
            w0 = (
                cons(al_vec_ref(ep, (0 if al_truthy(bx) else 2)), st1)
                if (sv is None)
                else xa_air_opt_loop_ovf("l.mul.ovf", al_vec_ref(ep, (0 if al_truthy(bx) else 2)), sv, st1, fx)
            )
            w1 = (
                cons(al_vec_ref(ep, (1 if al_truthy(bx) else 3)), tail(w0))
                if (sv is None)
                else xa_air_opt_loop_ovf("l.mul.ovf", al_vec_ref(ep, (1 if al_truthy(bx) else 3)), sv, tail(w0), fx)
            )
            tt = xa_air_opt_loop_tsum(head(rt), None, tail(w1), fx)
            lo = xa_air_opt_loop_gend(head((w1 if (s < 0) else w0)), s, head(tt), nth(3, l), None, tail(tt), fx)
            hi = xa_air_opt_loop_gend(head((w0 if (s < 0) else w1)), s, head(tt), nth(3, l), None, tail(lo), fx)
            sl = xa_air_opt_loop_ovf("l.add.ovf", head(mw), head(lo), tail(hi), fx)
            sh = xa_air_opt_loop_ovf("l.add.ovf", head(mw), head(hi), tail(sl), fx)
            op = ("l.ge" if al_truthy(ge_p) else "l.gt")
            st2 = xa_air_opt_loop_good(
                op,
                head(sh),
                [sym("imm-i"), 0],
                xa_air_opt_loop_good(op, head(sl), [sym("imm-i"), 0], tail(sh), fx),
                fx
            )
            return cons(st2, seen)

# Emit dispatch checks for all FFI guards `fcks` into `st`, returning updated state or nil.
def xa_air_opt_loop_ffi_conds(fcks, lp, iv, fx, am, ep, st, seen):
    if ((fcks is None) or (st is None)):
        return st
    else:
        r = xa_air_opt_loop_ffi_cond1(head(fcks), lp, iv, fx, am, ep, st, seen)
        if (r is None):
            return None
        else:
            return xa_air_opt_loop_ffi_conds(tail(fcks), lp, iv, fx, am, ep, head(r), tail(r))

# True when `args` forwards `ps` unchanged (`((var p0) ... (var pk))`) and (when `uses` is non-nil) every param has
# at most one operand use.
def xa_air_opt_lv_id_fwd_p(ps, args, uses):
    if ((ps is None) and (args is None)):
        return True
    elif ((ps is None) or (args is None)):
        return None
    elif al_truthy((
        lambda pn:
            (
                (True if (uses is None) else (lambda c: (numberp(c) and al_bool((c <= 1))))(uses.get(pn)))
                if al_equal(head(args), [sym("var"), pn])
                else None
            )
    )(xa_air_v_param_name(head(ps)))):
        return xa_air_opt_lv_id_fwd_p(tail(ps), tail(args), uses)
    else:
        return None

# True when any non-entry block has parameters, 0 insts, no attrs, and a `jump` forwarding its params unchanged.
def xa_air_opt_lv_any_tramp_p(blocks, b, nb):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        if (pairp(ps) and
            al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(blk)), 0) and
            (xa_air_blk_attrs(blk) is None) and
            (not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "jump") and
            pairp(targs) and
            (tail(targs) is None) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) and
            al_truthy(xa_air_opt_lv_id_fwd_p(ps, xa_air_v_op_arg2(head(targs)), None))):
            return True
        else:
            return xa_air_opt_lv_any_tramp_p(blocks, al_wrap((b + 1)), nb)

# Map of back-edge identity jump trampolines `B -> T`.
def xa_air_opt_lv_id_tramps(blocks, b, nb, idom, irr, uses, blkidx, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        bref = (
            head(targs)
            if (pairp(ps) and
                (not (b in irr)) and
                al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(blk)), 0) and
                (xa_air_blk_attrs(blk) is None) and
                (not (term is None)) and
                al_equal(str(xa_air_term_op(term)), "jump") and
                pairp(targs) and
                (tail(targs) is None) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))
            else None
        )
        tn = (None if (bref is None) else xa_air_v_op_arg1(bref))
        ti = (None if (tn is None) else blkidx.get(tn))
        return xa_air_opt_lv_id_tramps(blocks, al_wrap((b + 1)), nb, idom, irr, uses, blkidx, (
            map_put(m, xa_air_blk_name(blk), tn)
            if (numberp(ti) and
                (not al_num_eq(ti, b)) and
                al_truthy(xa_air_v_dom_p(ti, b, idom)) and
                al_truthy(xa_air_opt_lv_id_fwd_p(ps, xa_air_v_op_arg2(bref), uses)))
            else m
        ))

# Follows trampoline chains in `tm` from `nm` up to `left` steps; returns nil if a cycle or step cap is hit.
def xa_air_opt_lv_tramp_tgt(nm, tm, seen, left: int):
    nx = tm.get(nm)
    if (nx is None):
        return nm
    elif ((left <= 0) or (nx in seen)):
        return None
    else:
        return xa_air_opt_lv_tramp_tgt(nx, tm, map_put(seen, nm, True), al_wrap((left - 1)))

# Resolves every key `ks` of `tm` to its final target, dropping any cycle or self-mapping entry.
def xa_air_opt_lv_tramp_res(ks, tm, acc):
    if (ks is None):
        return acc
    else:
        t1 = xa_air_opt_lv_tramp_tgt(head(ks), tm, map_put({}, head(ks), True), 16)
        return xa_air_opt_lv_tramp_res(tail(ks), tm, (acc if ((t1 is None) or al_equal(t1, head(ks))) else map_put(acc, head(ks), t1)))

# Retargets terminators of `blocks[b..nb-1]` through trampoline map `tm`.
def xa_air_opt_lv_tramp_rw(blocks, b, nb, tm, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_lv_tramp_rw(blocks, al_wrap((b + 1)), nb, tm, cons(xa_air_opt_loop_retarget(al_vec_ref(blocks, b), tm, None, None), acc))

# Collapses back-edge parameterized identity jump trampolines (merged-latch forwarders left by loop BCE).
def xa_air_opt_lv_id_tramp_fn(fn):
    b0 = xa_air_fn_blocks(fn)
    n0 = (al_len(b0) if vecp(b0) else 0)
    if ((n0 < 3) or
        (n0 > 600) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (not al_truthy(xa_air_opt_lv_any_tramp_p(b0, 1, n0)))):
        return fn
    else:
        pr0 = xa_air_opt_prune_unreachable_core(b0, xa_air_fn_blkidx(fn))
        f0 = (xa_air_opt_rebuild_fn(fn, head(pr0)) if al_truthy(nth(2, pr0)) else fn)
        blks = xa_air_fn_blocks(f0)
        nb = al_len(blks)
        bi = xa_air_fn_blkidx(f0)
        cfg = xa_air_pwf_cfg(blks, 0, nb, bi, {}, {})
        idom = nth(2, xa_air_opt_blks_pri(blks, bi))
        tm0 = xa_air_opt_lv_id_tramps(blks, 1, nb, idom, tail(cfg), xa_air_pwf_uses(blks, 0, nb, {}), bi, {})
        tm = (tm0 if al_num_eq(al_len(tm0), 0) else xa_air_opt_lv_tramp_res(map_keys(tm0), tm0, {}))
        if al_num_eq(al_len(tm), 0):
            return fn
        else:
            f1 = xa_air_opt_rebuild_fn(f0, xa_air_opt_lv_tramp_rw(blks, 0, nb, tm, None))
            pr1 = xa_air_opt_prune_unreachable_core(xa_air_fn_blocks(f1), xa_air_fn_blkidx(f1))
            f2 = (xa_air_opt_rebuild_fn(f1, head(pr1)) if al_truthy(nth(2, pr1)) else f1)
            if al_truthy(xa_air_opt_loop_fn_ok_p(f2)):
                return f2
            else:
                return fn

# Emit a `(vec f64 2)` tree `nd` inside the loop body, memoizing loads in `ms[2]`: `(op . ms)`.
# local
def xa_air_opt_lv_fr_emit_tree(nd, off, lmap, smap, vty, ms, fx):
    tg = head(nd)
    if al_eq(tg, sym("sc")):
        return cons(smap.get(str(nth(1, nd))), ms)
    elif al_eq(tg, sym("ld")):
        k = str(cons(nth(1, nd), nth(2, nd)))
        if (k in ms[2]):
            return cons(ms[2].get(k), ms)
        else:
            ent = lmap.get(k)
            bo = (
                cons(off, ms)
                if (tail(ent) is None)
                else xa_air_opt_loop_emit(ms, "lv_lo", "i64", "l.add", [off, tail(ent)], fx)
            )
            ld = xa_air_opt_loop_emit(
                tail(bo),
                "lv_vl",
                vty,
                "v.load",
                [[sym("imm-type"), vty], head(ent), head(bo)],
                fx
            )
            return cons(head(ld), [tail(ld)[0], tail(ld)[1], map_put(tail(ld)[2], k, head(ld))])
    else:
        return xa_air_opt_lv_fr_emit_op(nd, off, lmap, smap, vty, ms, fx)

# Arithmetic node emitter for `xa-air-opt-lv-fr-emit-tree` (mutual helper, zero non-tail self-recursion).
# local
def xa_air_opt_lv_fr_emit_op(nd, off, lmap, smap, vty, ms, fx):
    tg = head(nd)
    if al_eq(tg, sym("un")):
        rx = xa_air_opt_lv_fr_emit_tree(nth(2, nd), off, lmap, smap, vty, ms, fx)
        return xa_air_opt_loop_emit(tail(rx), "lv_vo", vty, nth(1, nd), [head(rx)], fx)
    elif al_eq(tg, sym("bin")):
        rx = xa_air_opt_lv_fr_emit_tree(nth(2, nd), off, lmap, smap, vty, ms, fx)
        ry = xa_air_opt_lv_fr_emit_tree(nth(3, nd), off, lmap, smap, vty, tail(rx), fx)
        return xa_air_opt_loop_emit(tail(ry), "lv_vo", vty, nth(1, nd), [head(rx), head(ry)], fx)
    else:
        rx = xa_air_opt_lv_fr_emit_tree(nth(1, nd), off, lmap, smap, vty, ms, fx)
        ry = xa_air_opt_lv_fr_emit_tree(nth(2, nd), off, lmap, smap, vty, tail(rx), fx)
        rz = xa_air_opt_lv_fr_emit_tree(nth(3, nd), off, lmap, smap, vty, tail(ry), fx)
        return xa_air_opt_loop_emit(tail(rz), "lv_vf", vty, "v.fma", [head(rx), head(ry), head(rz)], fx)

# Preheader init & bit-equality guards for Mode A pairs `prs`: `(list conds vinits ms)`.
# local
def xa_air_opt_lv_fr_a_inits(prs, dps, vty, conds, vinits, ms, fx):
    if (prs is None):
        return [conds, reverse(vinits), ms]
    else:
        a0 = nth(nth(0, head(prs)), dps)
        a1 = nth(nth(1, head(prs)), dps)
        b0 = xa_air_opt_loop_emit(ms, "lv_b0", "i64", "l.bitcast", [[sym("imm-type"), "i64"], a0], fx)
        b1 = xa_air_opt_loop_emit(tail(b0), "lv_b1", "i64", "l.bitcast", [[sym("imm-type"), "i64"], a1], fx)
        eq = xa_air_opt_loop_emit(tail(b1), "lv_eq", "b1", "l.eq", [head(b0), head(b1)], fx)
        vi = xa_air_opt_loop_emit(tail(eq), "lv_vi", vty, "v.broadcast", [[sym("imm-type"), vty], a0], fx)
        return xa_air_opt_lv_fr_a_inits(tail(prs), dps, vty, cons(head(eq), conds), cons(head(vi), vinits), tail(vi), fx)

# Emit Mode A body updates for pairs `prs` over vector acc vars `evars`: `(rev-new-vas . ms)`.
# local
def xa_air_opt_lv_fr_a_steps(prs, evars, off, lmap, smap, vty, ms, fx, acc):
    if (prs is None):
        return cons(reverse(acc), ms)
    else:
        u = nth(2, head(prs))
        va = head(evars)
        r = (
            (
                lambda rx:
                    (
                        lambda ry:
                            xa_air_opt_loop_emit(tail(ry), "lv_va", vty, "v.fma", [head(rx), head(ry), va], fx)
                    )(xa_air_opt_lv_fr_emit_tree(nth(2, u), off, lmap, smap, vty, tail(rx), fx))
            )(xa_air_opt_lv_fr_emit_tree(nth(1, u), off, lmap, smap, vty, ms, fx))
            if al_eq(head(u), sym("ufma"))
            else (
                lambda rt:
                    (
                        lambda as_:
                            xa_air_opt_loop_emit(tail(rt), "lv_va", vty, nth(1, u), as_, fx)
                    )(([va, head(rt)] if al_truthy(nth(2, u)) else [head(rt), va]))
            )(xa_air_opt_lv_fr_emit_tree(nth(3, u), off, lmap, smap, vty, ms, fx))
        )
        return xa_air_opt_lv_fr_a_steps(tail(prs), tail(evars), off, lmap, smap, vty, tail(r), fx, cons(head(r), acc))

# Emit Mode B body updates (exact lane 0 then lane 1 fold) for `bspecs`: `(hvars' . ms)`.
# local
def xa_air_opt_lv_fr_b_steps(bspecs, hvars, off, lmap, smap, vty, ms, fx):
    if (bspecs is None):
        return cons(hvars, ms)
    else:
        sp = head(bspecs)
        k = nth(0, sp)
        sop = nth(1, sp)
        af = nth(2, sp)
        ak = nth(k, hvars)
        rt = xa_air_opt_lv_fr_emit_tree(nth(3, sp), off, lmap, smap, vty, ms, fx)
        e0 = xa_air_opt_loop_emit(
            tail(rt),
            "lv_e0",
            "f64",
            "v.extract",
            [[sym("imm-type"), "f64"], head(rt), [sym("imm-i"), 0]],
            fx
        )
        e1 = xa_air_opt_loop_emit(
            tail(e0),
            "lv_e1",
            "f64",
            "v.extract",
            [[sym("imm-type"), "f64"], head(rt), [sym("imm-i"), 1]],
            fx
        )
        a1 = xa_air_opt_loop_emit(
            tail(e1),
            "lv_a1",
            "f64",
            sop,
            ([ak, head(e0)] if al_truthy(af) else [head(e0), ak]),
            fx
        )
        a2 = xa_air_opt_loop_emit(
            tail(a1),
            "lv_a2",
            "f64",
            sop,
            ([head(a1), head(e1)] if al_truthy(af) else [head(e1), head(a1)]),
            fx
        )
        return xa_air_opt_lv_fr_b_steps(tail(bspecs), xa_air_opt_lv_set_nth(hvars, k, head(a2), 0, None), off, lmap, smap, vty, tail(a2), fx)

# Set every cache index in `cidxs` of `hvs` to `nl`.
# local
def xa_air_opt_lv_fr_zero_caches(cidxs, hvs, nl):
    if (cidxs is None):
        return hvs
    else:
        return xa_air_opt_lv_fr_zero_caches(tail(cidxs), xa_air_opt_lv_set_nth(hvs, head(cidxs), nl, 0, None), nl)

# Extract lanes 0 and 1 of each Mode A exit vector acc `evars` into `hvs`: `(hvs' . ms)`.
# local
def xa_air_opt_lv_fr_a_ex(prs, evars, hvs, ms, fx):
    if (prs is None):
        return cons(hvs, ms)
    else:
        p = head(prs)
        e0 = xa_air_opt_loop_emit(
            ms,
            "lv_x0",
            "f64",
            "v.extract",
            [[sym("imm-type"), "f64"], head(evars), [sym("imm-i"), 0]],
            fx
        )
        e1 = xa_air_opt_loop_emit(
            tail(e0),
            "lv_x1",
            "f64",
            "v.extract",
            [[sym("imm-type"), "f64"], head(evars), [sym("imm-i"), 1]],
            fx
        )
        h1 = xa_air_opt_lv_set_nth(
            xa_air_opt_lv_set_nth(hvs, nth(0, p), head(e0), 0, None),
            nth(1, p),
            head(e1),
            0,
            None
        )
        return xa_air_opt_lv_fr_a_ex(tail(prs), tail(evars), h1, tail(e1), fx)

# Allocate fresh `(name (vec f64 2))` header params for Mode A pairs: `(eps . taken)`.
# local
def xa_air_opt_lv_fr_eps(prs, vty, fx, taken, acc):
    if (prs is None):
        return cons(reverse(acc), taken)
    else:
        nm = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], taken)
        return xa_air_opt_lv_fr_eps(tail(prs), vty, fx, map_put(taken, nm, True), cons([nm, vty], acc))

# Emit Mode A or Mode B `(vec f64 2)` reduction loop with D1 trip-count fast filter and optional 2x body unroll (4 elems/iter).
# local
def xa_air_opt_lv_fr_emit(fn, fx, lp, iv, mode, specs, cidxs, lds, scs, nacc: int):
    vty = [sym("vec"), "f64", 2]
    unit = (8 if al_truthy(iv[2]) else 1)
    dk = xa_air_opt_loop_disp(lp, fx, {})
    u2 = (al_bool((xa_list_len(lds) <= 4)) and al_bool((nacc <= 2)))
    ve = (4 if al_truthy(u2) else 2)
    min_e = (32 if al_eq(mode, sym("b")) else 16)
    am = dk[2]
    b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(dk[3]), fx)
    ml = xa_air_opt_loop_mat(iv[4], lp, fx, am, tail(b0), 0)
    vl = (
        None
        if (ml is None)
        else xa_air_opt_loop_emit2(
            tail(ml),
            "lv_vl",
            "i64",
            "lv_vo",
            "b1",
            "l.sub.ovf",
            [head(ml), [sym("imm-i"), al_wrap((ve * unit))]],
            fx
        )
    )
    ml2 = (
        None
        if (vl is None)
        else xa_air_opt_loop_emit2(
            nth(2, vl),
            "lv_ml",
            "i64",
            "lv_mo",
            "b1",
            "l.sub.ovf",
            [head(ml), [sym("imm-i"), al_wrap((min_e * unit))]],
            fx
        )
    )
    nf1 = (
        None
        if (ml2 is None)
        else xa_air_opt_lv_u_noflags([nth(1, vl), nth(1, ml2)], nth(2, ml2), fx, None)
    )
    c1 = (
        None
        if (nf1 is None)
        else xa_air_opt_loop_emit(tail(nf1), "lv_ge", "b1", "l.le", [head(b0), nth(0, ml2)], fx)
    )
    a1 = (None if (c1 is None) else xa_air_opt_loop_all(cons(head(c1), head(nf1)), tail(c1), fx))
    hl = (
        None
        if (a1 is None)
        else xa_air_opt_loop_emit(
            xa_air_opt_loop_ms(tail(a1)[1]),
            "lv_hl",
            "i64",
            "l.add",
            [nth(0, vl), [sym("imm-i"), al_wrap((al_wrap((ve - 1)) * unit))]],
            fx
        )
    )
    cl = (
        None
        if (hl is None)
        else xa_air_opt_lv_fr_chk_lds(lds, head(b0), head(hl), iv, lp, fx, am, None, {}, tail(hl))
    )
    sb = (None if (cl is None) else xa_air_opt_lv_fr_bcast(scs, vty, lp, fx, am, {}, nth(2, cl)))
    if (sb is None):
        return None
    else:
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        ai = (
            xa_air_opt_lv_fr_a_inits(specs, dps, vty, nth(0, cl), None, tail(sb), fx)
            if al_eq(mode, sym("a"))
            else [nth(0, cl), None, tail(sb)]
        )
        all = xa_air_opt_loop_all(nth(0, ai), nth(2, ai), fx)
        tk0 = tail(all)[1]
        need_ex = (al_eq(mode, sym("a")) or pairp(cidxs))
        d2_nm = xa_air_opt_loop_fresh_blk(lp[5], "_lve", 0, fx[1], tk0)
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], map_put(tk0, d2_nm, True))
        ve_nm = (
            xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(map_put(tk0, d2_nm, True), vb_nm, True))
            if al_truthy(need_ex)
            else None
        )
        tk1 = (
            map_put(map_put(map_put(tk0, d2_nm, True), vb_nm, True), ve_nm, True)
            if al_truthy(need_ex)
            else map_put(map_put(tk0, d2_nm, True), vb_nm, True)
        )
        epr = (xa_air_opt_lv_fr_eps(specs, vty, fx, tk1, None) if al_eq(mode, sym("a")) else cons(None, tk1))
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, nth(0, vl), head(epr), vb_nm, ve_nm, tail(epr))
        off = xa_air_opt_lv_byte_off(nth(4, vh), iv, 8, 11, xa_air_opt_loop_ms(nth(5, vh)), fx)
        st1 = (
            xa_air_opt_lv_fr_a_steps(specs, nth(3, vh), head(off), nth(1, cl), head(sb), vty, tail(off), fx, None)
            if al_eq(mode, sym("a"))
            else xa_air_opt_lv_fr_b_steps(specs, nth(2, vh), head(off), nth(1, cl), head(sb), vty, tail(off), fx)
        )
        st = (
            st1
            if (not al_truthy(u2))
            else (
                lambda m1:
                    (
                        lambda o2:
                            (
                                xa_air_opt_lv_fr_a_steps(specs, head(st1), head(o2), nth(1, cl), head(sb), vty, tail(o2), fx, None)
                                if al_eq(mode, sym("a"))
                                else xa_air_opt_lv_fr_b_steps(specs, head(st1), head(o2), nth(1, cl), head(sb), vty, tail(o2), fx)
                            )
                    )(xa_air_opt_loop_emit(m1, "lv_o2", "i64", "l.add", [head(off), [sym("imm-i"), 16]], fx))
            )([tail(st1)[0], tail(st1)[1], {}])
        )
        in_ = xa_air_opt_lv_step_iv(
            nth(4, vh),
            iv,
            ((2 if al_truthy(u2) else 1) if al_eq(mode, sym("a")) else (4 if al_truthy(u2) else 2)),
            tail(st),
            fx
        )
        jargs = (
            append(xa_air_opt_lv_set_nth(nth(2, vh), iv[0], head(in_), 0, None), head(st))
            if al_eq(mode, sym("a"))
            else xa_air_opt_lv_set_nth(head(st), iv[0], head(in_), 0, None)
        )
        vbody = xa_air_mk_blk(
            -1,
            vb_nm,
            None,
            xa_air_list_to_vec(reverse(tail(in_)[0])),
            xa_air_opt_loop_jump([sym("blk-ref"), nth(1, vh), jargs]),
            None
        )
        vexit = (
            None
            if (not al_truthy(need_ex))
            else xa_air_opt_lv_fr_mk_exit(ve_nm, lp, mode, specs, cidxs, vty, fx, tail(in_)[1])
        )
        href = [sym("blk-ref"), lp[5], dps]
        dblk = xa_air_opt_loop_disp_blk(
            dk,
            tail(a1),
            xa_air_mk_term("br", [head(a1), [sym("blk-ref"), d2_nm, None], href], None, None)
        )
        d2blk = xa_air_mk_blk(
            -1,
            d2_nm,
            None,
            xa_air_list_to_vec(reverse(tail(all)[0])),
            xa_air_mk_term(
                "br",
                [head(all), [sym("blk-ref"), nth(1, vh), append(dps, nth(1, ai))], href],
                None,
                None
            ),
            None
        )
        nblks = (
            [dblk, d2blk, nth(0, vh), vbody, vexit]
            if al_truthy(need_ex)
            else [dblk, d2blk, nth(0, vh), vbody]
        )
        return cons(xa_air_opt_loop_assemble(fn, fx, lp, {}, nblks, dk[0]), nth(1, vh))

# Build exit block `ve-nm` for Mode A (extract paired lanes) and/or lazy-rebox caches (reset `cidxs` to `nil`).
# local
def xa_air_opt_lv_fr_mk_exit(ve_nm, lp, mode, specs, cidxs, vty, fx, taken):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    rn = xa_air_opt_loop_name_vals(hps, fx, {}, taken)
    eps0 = xa_air_opt_loop_ren_params(hps, head(rn), None)
    hvs0 = xa_air_opt_loop_param_vars(eps0, None)
    epr = (
        xa_air_opt_lv_fr_eps(specs, vty, fx, tail(rn), None)
        if al_eq(mode, sym("a"))
        else cons(None, tail(rn))
    )
    ms0 = xa_air_opt_loop_ms(tail(epr))
    ex1 = (
        xa_air_opt_lv_fr_a_ex(specs, xa_air_opt_loop_param_vars(head(epr), None), hvs0, ms0, fx)
        if al_eq(mode, sym("a"))
        else cons(hvs0, ms0)
    )
    nl = (
        xa_air_opt_loop_emit(tail(ex1), "lv_nl", "val", "h.const", [[sym("imm-nil")]], fx)
        if pairp(cidxs)
        else cons(None, tail(ex1))
    )
    hvs2 = (xa_air_opt_lv_fr_zero_caches(cidxs, head(ex1), head(nl)) if pairp(cidxs) else head(ex1))
    return xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, head(epr)),
        xa_air_list_to_vec(reverse(tail(nl)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), lp[5], hvs2]),
        None
    )

# Collect all expression trees from Mode A pairs or Mode B specs for `xa-air-opt-lv-fr-scan`.
# local
def xa_air_opt_lv_fr_trees(mode, specs, acc):
    if (specs is None):
        return acc
    elif al_eq(mode, sym("a")):
        u = nth(2, head(specs))
        return xa_air_opt_lv_fr_trees(mode, tail(specs), (cons(nth(1, u), cons(nth(2, u), acc)) if al_eq(head(u), sym("ufma")) else cons(nth(3, u), acc)))
    else:
        return xa_air_opt_lv_fr_trees(mode, tail(specs), cons(nth(3, head(specs)), acc))

# Count loads in `lds` carrying non-empty invariant offset addends (`invs`).
# local
def xa_air_opt_lv_fr_noffs(lds, n: int):
    if (lds is None):
        return n
    else:
        return xa_air_opt_lv_fr_noffs(tail(lds), (al_wrap((n + 1)) if pairp(tail(head(lds))) else n))

# Try bit-exact `(vec f64 2)` reduction vectorization (Mode A: 2x-unrolled paired accs; Mode B: `2..4` acc term SIMD).
def xa_air_opt_lv_try_f64_red(fn, fx, lp, iv):
    blocks = fx[0]
    bids = lp[2]
    unit = (8 if al_truthy(iv[2]) else 1)
    mode = (sym("a") if al_num_eq(iv[5], al_wrap((2 * unit))) else (sym("b") if al_num_eq(iv[5], unit) else None))
    tbid = fx[1].get(nth(1, iv[6]))
    tblk = (
        al_vec_ref(blocks, tbid)
        if ((not (mode is None)) and al_num_eq(xa_list_len(bids), 2) and numberp(tbid))
        else None
    )
    mc = (
        xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0)
        if ((not (tblk is None)) and al_truthy(xa_air_opt_lv_pure_blk_p(tblk)))
        else None
    )
    if (not (pairp(mc) and (head(mc) >= 1) and al_num_eq(tail(mc), 0))):
        return None
    else:
        hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
        cmap = xa_air_opt_lv_mv_cache_map(lp, iv, fx)
        pr = xa_air_opt_lv_fr_params(hps, 0, iv, lp, cmap, fx, None, None)
        accs = (None if (pr is None) else head(pr))
        nacc = xa_list_len(accs)
        if ((pr is None) or (nacc < 2) or (nacc > 4)):
            return None
        elif al_eq(mode, sym("a")):
            sp = (
                xa_air_opt_lv_fr_split_a(accs, hps, lp, iv, fx, None, None)
                if (al_num_eq(nacc, 2) or al_num_eq(nacc, 4))
                else None
            )
            prs = (
                xa_air_opt_lv_fr_pair_a(head(sp), tail(sp), {}, None)
                if (pairp(sp) and al_num_eq(xa_list_len(head(sp)), xa_list_len(tail(sp))))
                else None
            )
            sc = (
                xa_air_opt_lv_fr_scan(xa_air_opt_lv_fr_trees(sym("a"), prs, None), None, None, None, 0)
                if pairp(prs)
                else None
            )
            if (pairp(sc) and
                (xa_list_len(nth(0, sc)) >= 1) and
                (xa_list_len(nth(0, sc)) <= 5) and
                (xa_list_len(nth(1, sc)) <= 6)):
                return xa_air_opt_lv_fr_emit(fn, fx, lp, iv, sym("a"), prs, tail(pr), nth(0, sc), nth(1, sc), nacc)
            else:
                return None
        else:
            bs = xa_air_opt_lv_fr_match_b(accs, hps, lp, iv, fx, None)
            sc = (
                xa_air_opt_lv_fr_scan(xa_air_opt_lv_fr_trees(sym("b"), bs, None), None, None, None, 0)
                if pairp(bs)
                else None
            )
            nlds = (xa_list_len(nth(0, sc)) if pairp(sc) else 0)
            noffs = (xa_air_opt_lv_fr_noffs(nth(0, sc), 0) if pairp(sc) else 0)
            if (pairp(sc) and
                (al_wrap((nlds + nth(3, sc))) > al_wrap((noffs + nacc))) and
                (nlds >= 1) and
                (nlds <= 5) and
                (xa_list_len(nth(1, sc)) <= 4)):
                return xa_air_opt_lv_fr_emit(fn, fx, lp, iv, sym("b"), bs, tail(pr), nth(0, sc), nth(1, sc), nacc)
            else:
                return None

# True when a cache `l.select` with condition `cond-op` and new/nil on true arm iff `arm-t` matches `ula` of `unm`.
def xa_air_opt_lv_cache_sel_match_p(cond_op, arm_t, fv_or_nil, unm, ula, fx):
    uop = xa_air_opt_loop_def_op(ula, fx)
    uas = xa_air_opt_loop_def_args(ula, fx)
    uv = [sym("var"), unm]
    if (al_equal(uop, "l.select") and
        al_num_eq(xa_list_len(uas), 3) and
        al_equal(nth(0, uas), cond_op)):
        if al_truthy(arm_t):
            return (
                al_equal(nth(2, uas), uv) and
                (al_bool((fv_or_nil is None)) or al_equal(nth(1, uas), fv_or_nil))
            )
        else:
            return (
                al_equal(nth(1, uas), uv) and
                (al_bool((fv_or_nil is None)) or al_equal(nth(2, uas), fv_or_nil))
            )
    elif ((al_equal(uop, "l.fmin") or al_equal(uop, "l.fmax")) and
        al_num_eq(xa_list_len(uas), 2) and
        al_equal(nth(1, uas), uv) and
        ((fv_or_nil is None) or al_equal(nth(0, uas), fv_or_nil)) and
        al_equal(xa_air_opt_loop_def_op(cond_op, fx), "l.fcmp")):
        fa = xa_air_opt_loop_def_args(cond_op, fx)
        cc = (
            str(nth(1, nth(0, fa)))
            if (al_num_eq(xa_list_len(fa), 3) and
                pairp(nth(0, fa)) and
                al_eq(head(nth(0, fa)), sym("imm-sym")))
            else None
        )
        vop = ("v.min" if al_equal(uop, "l.fmin") else "v.max")
        return (
            (al_equal(cc, "olt") or al_equal(cc, "ogt")) and
            al_equal(xa_air_opt_lv_mm_dir(cc, nth(1, fa), nth(2, fa), nth(0, uas), uv, arm_t), cons(vop, None))
        )
    else:
        return None

# True when `la` resets cache `cnm` (3 total uses) to `nil` on the exact min/max update condition of `uidx`.
def xa_air_opt_lv_fmm_cache_la_ok_p(la, cnm, uidx: int, lp, fx):
    blocks = fx[0]
    hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
    as_ = (
        xa_air_opt_loop_def_args(la, fx)
        if al_equal(xa_air_opt_loop_def_op(la, fx), "l.select")
        else None
    )
    cv = [sym("var"), cnm]
    nl_t = (
        al_bool(al_num_eq(xa_list_len(as_), 3)) and
        (
            al_equal(nth(2, as_), cv) and
            (
                al_equal(xa_air_opt_loop_def_op(nth(1, as_), fx), "h.const") and
                al_equal(xa_air_opt_loop_def_args(nth(1, as_), fx), [[sym("imm-nil")]])
            )
        )
    )
    nl_f = (
        al_bool(al_num_eq(xa_list_len(as_), 3)) and
        (
            al_equal(nth(1, as_), cv) and
            (
                al_equal(xa_air_opt_loop_def_op(nth(2, as_), fx), "h.const") and
                al_equal(xa_air_opt_loop_def_args(nth(2, as_), fx), [[sym("imm-nil")]])
            )
        )
    )
    return (
        (
            xa_air_opt_lv_cache_sel_match_p(nth(0, as_), nl_t, None, nth(0, nth(uidx, hps)), nth(uidx, lp[6]), fx)
            if al_num_eq(xa_air_opt_lv_var_uses(blocks, 0, al_len(blocks), cv, 0), 3)
            else None
        )
        if al_truthy((nl_t if al_truthy(nl_t) else nl_f))
        else None
    )

# True when every `(cidx . uidx)` pair in `cidxs` targets a matched accumulator `uidx` in `items`.
def xa_air_opt_lv_fmm_cidxs_ok_p(cidxs, items):
    return (
        True
        if (cidxs is None)
        else (
            xa_air_opt_lv_fmm_cidxs_ok_p(tail(cidxs), items)
            if al_truthy(xa_air_opt_lv_fmm_has_uidx_p(tail(head(cidxs)), items))
            else None
        )
    )

# True when accumulator index `uidx` appears in Family 5 `items`.
# local
def xa_air_opt_lv_fmm_has_uidx_p(uidx: int, items):
    return (
        (
            True
            if al_num_eq(nth(2, head(items)), uidx)
            else xa_air_opt_lv_fmm_has_uidx_p(uidx, tail(items))
        )
        if pairp(items)
        else None
    )

