# [Alien pure view (python) | 93 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Analysis AV of operand o at the block defining-or-using name bn (via the current ref analysis an).
def xa_be_leaf_rw_av(an, bn, o):
    bi = xa_be_leaf_iv_bidx(an, bn)
    if (bi is None):
        return xa_be_leaf_iv_top()
    else:
        return xa_be_leaf_iv_at(an, bi, o)

# Cold reread instruction of an R3 cold block `cb`: either `((call.rt ...))` or `((= c (h.const (i k))) (call.rt ... c))`
# where the cold-sunk pure fixnum offset constant `c` is used solely as the call's offset operand.
def xa_be_leaf_rw_r3_cold_call(ref, cb):
    ci = (xa_be_leaf_rb_insts(cb) if (al_truthy(cb) and al_truthy(xa_be_leaf_rw_cold_p(cb))) else None)
    if (pairp(ci) and (tail(ci) is None) and al_num_eq(xa_list_len(xa_air_inst_args(head(ci))), 3)):
        return head(ci)
    elif (pairp(ci) and pairp(tail(ci)) and (tail(tail(ci)) is None)):
        c0 = head(ci)
        call = nth(1, ci)
        ds = xa_air_inst_dsts(c0)
        cn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        a0 = (xa_be_leaf_rw_arg(c0, 0) if al_equal(xa_be_leaf_rw_op(c0), "h.const") else None)
        if (al_truthy(cn) and
            al_num_eq(xa_list_len(xa_air_inst_args(c0)), 1) and
            pairp(a0) and
            al_eq(head(a0), sym("imm-i")) and
            numberp(nth(1, a0)) and
            al_truthy(xa_be_leaf_iv_fix_p(nth(1, a0))) and
            al_num_eq(xa_list_len(xa_air_inst_args(call)), 3) and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(call, 2), cn)) and
            al_num_eq(xa_be_leaf_rw_nuses(ref, cn), 1)):
            return call
        else:
            return None
    else:
        return None

# Match the R3 transaction at join block jn: `(L O C sym w ld lb fits-names pv offv)` or nil.
def xa_be_leaf_rw_r3_match(ref, jn):
    jb = xa_be_leaf_rw_blk(ref, jn)
    rs = (xa_be_leaf_rw_refs_to(ref, jn) if al_truthy(jb) else None)
    two = (
        (
            al_bool(al_num_eq(xa_list_len(xa_be_leaf_rb_params(jb)), 1)) and
            al_bool(al_num_eq(xa_list_len(rs), 2))
        )
        if al_truthy(jb)
        else None
    )
    c1 = (xa_be_leaf_rw_blk(ref, nth(0, head(rs))) if al_truthy(two) else None)
    cold_first = (xa_be_leaf_rw_cold_p(c1) if al_truthy(c1) else None)
    cn = (nth(0, (head(rs) if al_truthy(cold_first) else nth(1, rs))) if al_truthy(two) else None)
    on = (nth(0, (nth(1, rs) if al_truthy(cold_first) else head(rs))) if al_truthy(two) else None)
    cb = (xa_be_leaf_rw_blk(ref, cn) if al_truthy(cn) else None)
    call = xa_be_leaf_rw_r3_cold_call(ref, cb)
    sym_2 = (xa_be_leaf_rw_rt_sym(call) if al_truthy(call) else "")
    crs = (xa_be_leaf_rw_refs_to(ref, cn) if al_truthy(cn) else None)
    ln = (
        nth(0, head(crs))
        if (pairp(crs) and (tail(crs) is None) and al_num_eq(nth(1, head(crs)), 2))
        else None
    )
    if (al_truthy(ln) and
        al_truthy(call) and
        (al_equal(sym_2, "rt_ffi_read_i64") or al_equal(sym_2, "rt_ffi_read_u64_be")) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, on, ln, 1)) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, ln, 2)) and
        al_equal(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb), xa_be_leaf_rw_d0(call)), jn)):
        return xa_be_leaf_rw_r3_match_load(ref, jn, ln, on, cn, sym_2, call)
    else:
        return None

# Match the load block ln, the exact pure `ffok_` arm on, the fits test and the load/address/endian flow.
def xa_be_leaf_rw_r3_match_load(ref, jn, ln, on, cn, sym_2, call):
    signed_p = al_equal(sym_2, "rt_ffi_read_i64")
    lb = xa_be_leaf_rw_blk(ref, ln)
    lta = xa_air_term_args(xa_be_leaf_rb_term(lb))
    fits = (xa_be_leaf_rw_vname(head(lta)) if al_equal(xa_be_leaf_rw_top(lb), "br") else None)
    fi = (xa_be_leaf_rw_dinst(ref, fits) if al_truthy(fits) else None)
    ob = xa_be_leaf_rw_blk(ref, on)
    oi = xa_be_leaf_rb_insts(ob)
    x = xa_be_leaf_rw_ffok_x(ref, oi, signed_p)
    w = (None if (fi is None) else (xa_be_leaf_rw_fits_i64_w(ref, fi, head(oi)) if al_truthy(signed_p) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0)) if (al_equal(xa_be_leaf_rw_op(fi), "l.ult") and
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(fi, 1), 1152921504606846976))) else None)))
    ld = (None if (w is None) else (w if al_truthy(signed_p) else (
        lambda bs:
            (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bs, 0)) if al_truthy(bs) else None)
    )(xa_be_leaf_rw_dop(ref, w, "l.bswap"))))
    u64_arm_ok = (
        signed_p
        if al_truthy(signed_p)
        else (xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(oi), 0), w) if al_truthy(x) else None)
    )
    if (al_truthy(x) and
        al_truthy(w) and
        al_truthy(ld) and
        al_truthy(u64_arm_ok) and
        al_truthy(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(ob), x)) and
        al_equal(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(ob), x), jn) and
        (nth(2, nth(1, lta)) is None) and
        (nth(2, nth(2, lta)) is None)):
        return [ln, on, cn, sym_2, w, ld, fits, xa_be_leaf_rw_arg(call, 1), xa_be_leaf_rw_arg(call, 2)]
    else:
        return None

# The `ffok_` arm body is EXACTLY `(= x (l.fix.word h))` (i64) or `(= h' (l.shl w 3)) (= x (l.fix.word h'))` (u64-be);
# returns x or nil (the `tag0` attribute is never trusted).
def xa_be_leaf_rw_ffok_x(ref, oi, signed_p):
    if (al_truthy(signed_p) and
        pairp(oi) and
        (tail(oi) is None) and
        al_equal(xa_be_leaf_rw_op(head(oi)), "l.fix.word")):
        return xa_be_leaf_rw_d0(head(oi))
    elif ((not al_truthy(signed_p)) and
        pairp(oi) and
        pairp(tail(oi)) and
        (tail(tail(oi)) is None) and
        al_equal(xa_be_leaf_rw_op(head(oi)), "l.shl") and
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(oi), 1), 3)) and
        al_equal(xa_be_leaf_rw_op(nth(1, oi)), "l.fix.word") and
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(nth(1, oi), 0), xa_be_leaf_rw_d0(head(oi))))):
        return xa_be_leaf_rw_d0(nth(1, oi))
    else:
        return None

# `rt_ffi_read_i64` fits test `(l.eq (l.sar h 3) w)` with `h = (l.shl w 3)` that the `ffok_` fix.word boxes; returns w.
def xa_be_leaf_rw_fits_i64_w(ref, fi, fx):
    s = (
        xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0)), "l.sar")
        if al_equal(xa_be_leaf_rw_op(fi), "l.eq")
        else None
    )
    h = (
        xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(s, 0)), "l.shl")
        if (al_truthy(s) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(s, 1), 3)))
        else None
    )
    w = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(h, 0))
        if (al_truthy(h) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, 1), 3)))
        else None
    )
    if (al_truthy(w) and
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fi, 1), w)) and
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(fx, 0), xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(s, 0))))):
        return w
    else:
        return None

# Address flow of load ld: `(base-word offset-word-or-nil disp-n)` for `(l.load i64 ptr d)` / `(l.loadx i64 ptr off 1 0)`
# with `ptr = (l.i64.to.ptr (l.shr wp 3))` carrying `("cap" "ffi")`, or nil.
def xa_be_leaf_rw_load_addr(ref, ld):
    li = xa_be_leaf_rw_dinst(ref, ld)
    op = (xa_be_leaf_rw_op(li) if al_truthy(li) else "")
    pi = (
        xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(li, 1)), "l.i64.to.ptr")
        if (al_truthy(li) and
            al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(li, 0), "i64")) and
            al_equal(xa_be_leaf_rw_dty(li), "i64"))
        else None
    )
    cap = (xa_air_v_get_attr(xa_air_inst_attrs(pi), "cap") if al_truthy(pi) else None)
    bi = (
        xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(pi, 0)), "l.shr")
        if (al_truthy(pi) and al_truthy(cap) and al_equal(str(tail(cap)), "ffi"))
        else None
    )
    wp = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bi, 0))
        if (al_truthy(bi) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, 1), 3)))
        else None
    )
    if (wp is None):
        return None
    elif (al_equal(op, "l.load") and
        al_num_eq(xa_list_len(xa_air_inst_args(li)), 3) and
        pairp(xa_be_leaf_rw_arg(li, 2)) and
        al_eq(head(xa_be_leaf_rw_arg(li, 2)), sym("imm-i"))):
        return [wp, None, nth(1, xa_be_leaf_rw_arg(li, 2))]
    elif (al_equal(op, "l.loadx") and
        al_num_eq(xa_list_len(xa_air_inst_args(li)), 5) and
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(li, 3), 1)) and
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(li, 4), 0))):
        oi = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(li, 2)), "l.sar")
        if (al_truthy(oi) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(oi, 1), 3))):
            return [wp, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)), None]
        else:
            return None
    else:
        return None

# Proven-Z congruence key for R3/R3w address matching: unwraps `(l.fix.word w)` strictly when `Z(w)` holds at `lbn`.
def xa_be_leaf_rw_zkey(cfg, an, lbn, nm):
    return xa_be_leaf_rw_zkey_f(cfg, an, lbn, nm, 16)

def xa_be_leaf_rw_zkey_f(cfg, an, lbn, nm, fuel):
    k = xa_be_leaf_iv_ckey(cfg, nm)
    ins = (xa_be_leaf_iv_def(cfg, k) if (fuel > 0) else None)
    w = (
        xa_be_leaf_iv_a0var(ins)
        if (al_truthy(ins) and al_equal(str(xa_air_inst_op(ins)), "l.fix.word"))
        else None
    )
    if (al_truthy(w) and al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, lbn, [sym("var"), w])))):
        return xa_be_leaf_rw_zkey_f(cfg, an, lbn, w, al_wrap((fuel - 1)))
    else:
        return k

# Nontrapping address proof (N1)-(N3) at block lbn for address tuple `(wp wo disp)` against cold call `(pv ov)`:
# tag-0 base and offset words, base `lo >= 8`, and exact sum in `[8, 2^63 - 8]` or a dominating positive `l.add`.
def xa_be_leaf_rw_addr_safe_p(ref, an, lbn, ad, pv, ov):
    cfg = an.get("cfg")
    pvn = xa_be_leaf_rw_vname(pv)
    ovn = xa_be_leaf_rw_vname(ov)
    oc = (xa_be_leaf_rw_dop(ref, ovn, "h.const") if al_truthy(ovn) else None)
    cn = (
        nth(1, xa_be_leaf_rw_arg(oc, 0))
        if (al_truthy(oc) and
            pairp(xa_be_leaf_rw_arg(oc, 0)) and
            al_eq(head(xa_be_leaf_rw_arg(oc, 0)), sym("imm-i")))
        else None
    )
    addr_ok = (
        (
            (
                (
                    (
                        (
                            (al_bool(al_num_eq(cn, nth(2, ad))) if al_truthy(xa_be_leaf_iv_fix_p(cn)) else None)
                            if al_truthy(cn)
                            else None
                        )
                        if (nth(1, ad) is None)
                        else al_equal(xa_be_leaf_rw_zkey(cfg, an, lbn, nth(1, ad)), xa_be_leaf_rw_zkey(cfg, an, lbn, ovn))
                    )
                    if al_equal(xa_be_leaf_rw_zkey(cfg, an, lbn, nth(0, ad)), xa_be_leaf_rw_zkey(cfg, an, lbn, pvn))
                    else None
                )
                if al_truthy(ovn)
                else None
            )
            if al_truthy(pvn)
            else None
        )
        if al_truthy(ad)
        else None
    )
    awp = (xa_be_leaf_rw_av(an, lbn, [sym("var"), nth(0, ad)]) if al_truthy(addr_ok) else None)
    awo = (None if (not al_truthy(addr_ok)) else (xa_be_leaf_iv_const((8 * cn)) if (nth(1, ad) is None) else xa_be_leaf_rw_av(an, lbn, [sym("var"), nth(1, ad)])))
    return (
        (
            (
                (
                    (
                        True
                        if (((xa_be_leaf_iv_lo(awp) + xa_be_leaf_iv_lo(awo)) >= 8) and
                            ((xa_be_leaf_iv_hi(awp) + xa_be_leaf_iv_hi(awo)) <= (xa_be_leaf_iv_p63() - 8)))
                        else xa_be_leaf_rw_sum_guard_p(ref, an, lbn, nth(0, ad), nth(1, ad), ((8 * cn) if (nth(1, ad) is None) else None))
                    )
                    if (xa_be_leaf_iv_lo(awp) >= 8)
                    else None
                )
                if al_truthy(xa_be_leaf_iv_z(awo))
                else None
            )
            if al_truthy(xa_be_leaf_iv_z(awp))
            else None
        )
        if al_truthy(addr_ok)
        else None
    )

# Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1).
def xa_be_leaf_rw_r3_safe_p(ref, an, m):
    ld = nth(5, m)
    lbn = head(xa_be_leaf_rw_def(ref, ld))
    return xa_be_leaf_rw_addr_safe_p(ref, an, lbn, xa_be_leaf_rw_load_addr(ref, ld), nth(7, m), nth(8, m))

# True when some `(= s (l.add a b))` with a congruent to the base word and b congruent to the offset word (or the
# immediate 8n), defined in a block that DOMINATES the load block, has `S(s) lo > 0` at the load block (a surviving
# dominating `(l.gt sum 0)` true edge). A sum computed in a sibling block carries that block's path refinement (for
# example `off > 0`), which never holds at a load the sibling does not dominate (Neon R1 CRITICAL-4).
def xa_be_leaf_rw_sum_guard_p(ref, an, lbn, wp, wo, k):
    return xa_be_leaf_rw_sum_guard_ns(ref, an, lbn, wp, wo, k, ref.get("order"))

def xa_be_leaf_rw_sum_guard_ns(ref, an, lbn, wp, wo, k, ns):
    if (ns is None):
        return None
    elif (al_truthy((
            lambda bidx, lidx:
                (
                    (xa_be_leaf_iv_dom_p(an.get("idom"), bidx, lidx) if al_truthy(lidx) else None)
                    if al_truthy(bidx)
                    else None
                )
        )(xa_be_leaf_iv_bidx(an, head(ns)), xa_be_leaf_iv_bidx(an, lbn))) and
        al_truthy(xa_be_leaf_rw_sum_guard_is(ref, an, lbn, wp, wo, k, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns)))))):
        return True
    else:
        return xa_be_leaf_rw_sum_guard_ns(ref, an, lbn, wp, wo, k, tail(ns))

def xa_be_leaf_rw_sum_guard_is(ref, an, lbn, wp, wo, k, is_):
    if (is_ is None):
        return None
    elif al_truthy((
        lambda i:
            (
                lambda cfg:
                    (
                        lambda a:
                            (
                                lambda b:
                                    (
                                        (
                                            (
                                                (
                                                    al_bool((xa_be_leaf_iv_lo(xa_be_leaf_rw_av(an, lbn, [sym("var"), xa_be_leaf_rw_d0(i)])) > 0))
                                                    if al_truthy((
                                                        xa_be_leaf_rw_imm_p(b, k)
                                                        if (wo is None)
                                                        else (
                                                            al_equal(xa_be_leaf_rw_zkey(cfg, an, lbn, xa_be_leaf_rw_vname(b)), xa_be_leaf_rw_zkey(cfg, an, lbn, wo))
                                                            if al_truthy(xa_be_leaf_rw_vname(b))
                                                            else None
                                                        )
                                                    ))
                                                    else None
                                                )
                                                if al_equal(xa_be_leaf_rw_zkey(cfg, an, lbn, xa_be_leaf_rw_vname(a)), xa_be_leaf_rw_zkey(cfg, an, lbn, wp))
                                                else None
                                            )
                                            if al_truthy(xa_be_leaf_rw_vname(a))
                                            else None
                                        )
                                        if al_equal(xa_be_leaf_rw_op(i), "l.add")
                                        else None
                                    )
                            )(xa_be_leaf_rw_arg(i, 1))
                    )(xa_be_leaf_rw_arg(i, 0))
            )(an.get("cfg"))
    )(head(is_))):
        return True
    else:
        return xa_be_leaf_rw_sum_guard_is(ref, an, lbn, wp, wo, k, tail(is_))

# Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
# `-> int` return-guard exemption, an R4 diamond head, or the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond (each
# head is then re-matched exactly by the collapse, and the empty-closure check rejects any arm left uncollapsed).
# Returns `(guards words tags)` (the R4 heads' tags, swept with their compares after the collapse) or 'fail.
def xa_be_leaf_rw_r3_closure(ref, pset, r, ss, gs, ws):
    return xa_be_leaf_rw_r3_closure_t(ref, pset, r, ss, gs, ws, None)

def xa_be_leaf_rw_r3_closure_t(ref, pset, r, ss, gs, ws, ts):
    if (ss is None):
        return [gs, ws, ts]
    else:
        s = head(ss)
        i = nth(2, s)
        if al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, r, pset)):
            return xa_be_leaf_rw_r3_closure_t(ref, pset, r, tail(ss), gs, ws, ts)
        elif (al_eq(nth(1, s), sym("term")) and al_equal(str(xa_air_term_op(i)), "ret")):
            return xa_be_leaf_rw_r3_closure_t(ref, pset, r, tail(ss), gs, ws, ts)
        elif (al_eq(nth(1, s), sym("inst")) and
            al_equal(xa_be_leaf_rw_op(i), "call.rt") and
            al_equal(xa_be_leaf_rw_rt_sym(i), "rt_w1d_val_to_low_u64")):
            return xa_be_leaf_rw_r3_closure_t(ref, pset, r, tail(ss), gs, ws, ts)
        elif (al_eq(nth(1, s), sym("inst")) and al_equal(xa_be_leaf_rw_op(i), "l.val.bits")):
            w = xa_be_leaf_rw_d0(i)
            g = xa_be_leaf_rw_int_guard(ref, w)
            wt = xa_be_leaf_rw_u64_w(ref, w, xa_be_leaf_rw_sites(ref, w), None)
            if ((g is None) and al_eq(wt, sym("fail"))):
                return sym("fail")
            else:
                return xa_be_leaf_rw_r3_closure_t(ref, pset, r, tail(ss), (cons(g, gs) if al_truthy(g) else gs), cons(w, ws), (ts if al_eq(wt, sym("fail")) else xa_append_fast(wt, ts)))
        else:
            return sym("fail")

# (R3) Wide-read collapse at join jn: replace the join parameter by the raw loaded word (sort `i64-raw`, return
# provenance signed for `rt_ffi_read_i64`, unsigned for `rt_ffi_read_u64_be`), delete the pure `ffok_` arm and the
# cold reread (unobservable under the stable-storage precondition and the nontrapping-read proof), and consume every
# use of the parameter in the same transaction.
def xa_be_leaf_rw_r3(ref, jn):
    m = xa_be_leaf_rw_r3_match(ref, jn)
    if (m is None):
        return sym("fail")
    else:
        ra = xa_be_leaf_rw_an(ref)
        ref1 = head(ra)
        an = tail(ra)
        r = (
            None
            if al_eq(an, sym("fail"))
            else head(head(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref1, jn))))
        )
        pset = (xa_be_leaf_rw_pass_closure(ref1, [r]) if al_truthy(r) else None)
        cl = (
            xa_be_leaf_rw_r3_closure(ref1, pset, r, xa_be_leaf_rw_sites(ref1, r), None, None)
            if (al_truthy(r) and al_truthy(xa_be_leaf_rw_r3_safe_p(ref1, an, m)))
            else sym("fail")
        )
        if al_eq(cl, sym("fail")):
            return sym("fail")
        else:
            w = nth(4, m)
            r1 = xa_be_leaf_rw_fold_guards(ref1, nth(0, cl))
            r2 = xa_be_leaf_rw_collapse_q(r1, r, xa_be_leaf_rw_diamond_heads(r1, r, r1.get("order"), None, None))
            sw = xa_append_fast(
                xa_be_leaf_rw_tag_eqs(ref1, nth(2, cl), None),
                xa_append_fast(nth(2, cl), nth(1, cl))
            )
            r3 = (
                sym("fail")
                if al_eq(r2, sym("fail"))
                else xa_be_leaf_rw_sweep(xa_be_leaf_rw_r3_apply(r2, jn, m, r, w), sw)
            )
            if (al_eq(r3, sym("fail")) or
                (not al_truthy(xa_be_leaf_rw_closure_empty_p(r3, cons(w, xa_be_leaf_rw_list_rm(pset, r)))))):
                return sym("fail")
            else:
                return xa_be_leaf_rw_dirty(
                    xa_be_leaf_rw_log(
                        map_put(xa_be_leaf_rw_retype_all(r3, xa_be_leaf_rw_list_rm(pset, r), "i64"), "rp", xa_be_leaf_rw_rp_all(r3.get("rp"), cons(w, xa_be_leaf_rw_list_rm(pset, r)), (sym("signed") if al_equal(nth(3, m), "rt_ffi_read_i64") else sym("unsigned")))),
                        [sym("r3"), jn, nth(3, m)]
                    )
                )

def xa_be_leaf_rw_rp_all(m, ns, v):
    if (ns is None):
        return m
    else:
        return xa_be_leaf_rw_rp_all(map_put(m, head(ns), v), tail(ns), v)

def xa_be_leaf_rw_fold_guards(ref, gs):
    if (gs is None):
        return ref
    else:
        return xa_be_leaf_rw_fold_guards(xa_be_leaf_rw_guard_fold_keep(ref, head(gs)), tail(gs))

# Apply the matched R3 footprint: L jumps to J, O and C are deleted, J's parameter becomes the word w, and the dead
# fits chain and the parameter's dead words are swept.
def xa_be_leaf_rw_r3_apply(ref, jn, m, r, w):
    jb = xa_be_leaf_rw_blk(ref, jn)
    r1 = xa_be_leaf_rw_put_blk(
        ref,
        xa_be_leaf_rb_mk(jn, None, xa_be_leaf_rb_insts(jb), xa_be_leaf_rb_term(jb), xa_be_leaf_rb_attrs(jb))
    )
    r2 = xa_be_leaf_rw_set_term(
        r1,
        nth(0, m),
        xa_air_mk_term("jump", [[sym("blk-ref"), jn, None]], None, None)
    )
    r3 = xa_be_leaf_rw_rm_blks(r2, [nth(1, m), nth(2, m)])
    r4 = xa_be_leaf_rw_subst(r3, r, [sym("var"), w])
    return xa_be_leaf_rw_sweep(r4, xa_be_leaf_rw_r3_chain(r4, nth(6, m), None))

# The fits compare and its pure operand chain (sar/shl of w), collected by name.
def xa_be_leaf_rw_r3_chain(ref, fits, acc):
    i = (xa_be_leaf_rw_dinst(ref, fits) if al_truthy(fits) else None)
    if ((i is None) or
        (not al_truthy(xa_be_leaf_rw_pure_p(i))) or
        al_truthy(member(fits, acc)) or
        (xa_list_len(acc) > 4)):
        return acc
    else:
        return xa_be_leaf_rw_r3_chain(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)), cons(fits, acc))

# Cold write call of an R3w cold block `cb`: either `((call.rt ...))` (4 args) or `((= c (h.const (i k))) (call.rt ... c ...))`
# where the cold-sunk pure fixnum offset constant c is used solely as arg 2 (offv).
def xa_be_leaf_rw_r3w_cold_call(ref, cb):
    ci = (xa_be_leaf_rb_insts(cb) if (al_truthy(cb) and al_truthy(xa_be_leaf_rw_cold_p(cb))) else None)
    if (pairp(ci) and (tail(ci) is None) and al_num_eq(xa_list_len(xa_air_inst_args(head(ci))), 4)):
        return head(ci)
    elif (pairp(ci) and pairp(tail(ci)) and (tail(tail(ci)) is None)):
        c0 = head(ci)
        call = nth(1, ci)
        ds = xa_air_inst_dsts(c0)
        cn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        a0 = (xa_be_leaf_rw_arg(c0, 0) if al_equal(xa_be_leaf_rw_op(c0), "h.const") else None)
        if (al_truthy(cn) and
            al_num_eq(xa_list_len(xa_air_inst_args(c0)), 1) and
            pairp(a0) and
            al_eq(head(a0), sym("imm-i")) and
            numberp(nth(1, a0)) and
            al_truthy(xa_be_leaf_iv_fix_p(nth(1, a0))) and
            al_num_eq(xa_list_len(xa_air_inst_args(call)), 4) and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(call, 2), cn)) and
            al_num_eq(xa_be_leaf_rw_nuses(ref, cn), 1)):
            return call
        else:
            return None
    else:
        return None

# True when terminator tm is `(jump jn)` (0 args) or `(jump jn x)` (1 arg).
def xa_be_leaf_rw_r3w_jmp_p(tm, jn):
    ta = xa_air_term_args(tm)
    return (
        al_equal(str(xa_air_term_op(tm)), "jump") and
        (
            pairp(ta) and
            (al_equal(nth(1, head(ta)), jn) and al_bool((xa_list_len(nth(2, head(ta))) <= 1)))
        )
    )

# Address and value operand of an `i64` `l.store`/`l.storex` instruction: `(wp wo-or-nil disp val-op)` or nil.
def xa_be_leaf_rw_store_addr(ref, st):
    op = xa_be_leaf_rw_op(st)
    as_ = xa_air_inst_args(st)
    pi = (
        xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(nth(1, as_)), "l.i64.to.ptr")
        if ((al_equal(op, "l.store") or al_equal(op, "l.storex")) and
            al_truthy(xa_be_leaf_op_ty_p(nth(0, as_), "i64")))
        else None
    )
    cap = (xa_air_v_get_attr(xa_air_inst_attrs(pi), "cap") if al_truthy(pi) else None)
    bi = (
        xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(pi, 0)), "l.shr")
        if (al_truthy(pi) and al_truthy(cap) and al_equal(str(tail(cap)), "ffi"))
        else None
    )
    wp = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bi, 0))
        if (al_truthy(bi) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(bi, 1), 3)))
        else None
    )
    if (wp is None):
        return None
    elif (al_equal(op, "l.store") and
        al_num_eq(xa_list_len(as_), 4) and
        pairp(nth(2, as_)) and
        al_eq(head(nth(2, as_)), sym("imm-i"))):
        return [wp, None, nth(1, nth(2, as_)), nth(3, as_)]
    elif (al_equal(op, "l.storex") and
        al_num_eq(xa_list_len(as_), 6) and
        al_truthy(xa_be_leaf_rw_imm_p(nth(3, as_), 1)) and
        al_truthy(xa_be_leaf_rw_imm_p(nth(4, as_), 0))):
        oi = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(nth(2, as_)), "l.sar")
        if (al_truthy(oi) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(oi, 1), 3))):
            return [wp, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)), None, nth(5, as_)]
        else:
            return None
    else:
        return None

# Single effect instruction of block sb (must be an `l.store`/`l.storex`, all other instructions pure), else nil.
def xa_be_leaf_rw_r3w_only_store(is_, found):
    if (is_ is None):
        return found
    elif (al_equal(xa_be_leaf_rw_op(head(is_)), "l.store") or
        al_equal(xa_be_leaf_rw_op(head(is_)), "l.storex")):
        if al_truthy(found):
            return None
        else:
            return xa_be_leaf_rw_r3w_only_store(tail(is_), head(is_))
    elif al_truthy(xa_be_leaf_rw_pure_p(head(is_))):
        return xa_be_leaf_rw_r3w_only_store(tail(is_), found)
    else:
        return None

# Unboxed word `(raw-name . rp)` of a boxed value `val-v` (`rt_w1d_u64_to_val` -> 'unsigned, `rt_w1d_i64_to_val` ->
# 'signed), verified within the value domain of write builtin sym at block ffo; nil when unprovable.
def xa_be_leaf_rw_r3w_raw(ref, an, ffo, sym_2, val_v):
    vn = xa_be_leaf_rw_vname(val_v)
    vi = (xa_be_leaf_rw_dinst(ref, vn) if al_truthy(vn) else None)
    rs = (xa_be_leaf_rw_rt_sym(vi) if al_truthy(vi) else "")
    rw = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(vi, 1))
        if (al_truthy(vi) and al_num_eq(xa_list_len(xa_air_inst_args(vi)), 2))
        else None
    )
    av = (
        xa_be_leaf_rw_av(an, ffo, [sym("var"), rw])
        if (al_truthy(rw) and al_equal(xa_be_leaf_rw_ty(ref, rw), "i64"))
        else None
    )
    if (av is None):
        return None
    elif (al_equal(sym_2, "rt_ffi_write_i64") and al_equal(rs, "rt_w1d_i64_to_val")):
        return cons(rw, vn)
    elif (al_equal(sym_2, "rt_ffi_write_i64") and
        al_equal(rs, "rt_w1d_u64_to_val") and
        (xa_be_leaf_iv_uhi(av) <= xa_be_leaf_iv_smax())):
        return cons(rw, vn)
    elif (al_equal(sym_2, "rt_ffi_write_u64_be") and al_equal(rs, "rt_w1d_u64_to_val")):
        return cons(rw, vn)
    elif (al_equal(sym_2, "rt_ffi_write_u64_be") and
        al_equal(rs, "rt_w1d_i64_to_val") and
        (xa_be_leaf_iv_lo(av) >= 0)):
        return cons(rw, vn)
    else:
        return None

# Split predecessors rs of join jn into `(non-cold-list . cold-list)`.
def xa_be_leaf_rw_r3w_split(ref, rs, nc, cl):
    if (rs is None):
        return cons(reverse(nc), reverse(cl))
    else:
        bn = nth(0, head(rs))
        b = xa_be_leaf_rw_blk(ref, bn)
        if al_truthy(xa_be_leaf_rw_cold_p(b)):
            return xa_be_leaf_rw_r3w_split(ref, tail(rs), nc, cons(bn, cl))
        else:
            return xa_be_leaf_rw_r3w_split(ref, tail(rs), cons(bn, nc), cl)

# Match the `rt_ffi_write_i64` or `rt_ffi_write_u64_be` value-tag diamond at join jn:
# `(ffo store-blk st-ins shift-name bswap-ins-or-nil raw-name box-name sweep-names)` or nil.
def xa_be_leaf_rw_r3w_match(ref, an, jn):
    jb = xa_be_leaf_rw_blk(ref, jn)
    ps = (xa_be_leaf_rb_params(jb) if al_truthy(jb) else None)
    p_ok = (
        (
            al_bool((ps is None)) or
            (
                al_bool((tail(ps) is None)) and
                al_bool(al_num_eq(xa_be_leaf_rw_nuses(ref, head(head(ps))), 0))
            )
        )
        if al_truthy(jb)
        else None
    )
    sp = (
        xa_be_leaf_rw_r3w_split(ref, xa_be_leaf_rw_refs_to(ref, jn), None, None)
        if al_truthy(p_ok)
        else None
    )
    nc = (head(sp) if al_truthy(sp) else None)
    cl = (tail(sp) if al_truthy(sp) else None)
    sbn = (head(nc) if (pairp(nc) and (tail(nc) is None)) else None)
    ncl = xa_list_len(cl)
    if ((sbn is None) or (not (al_num_eq(ncl, 1) or al_num_eq(ncl, 2)))):
        return None
    elif al_num_eq(ncl, 1):
        return xa_be_leaf_rw_r3w_i64(ref, an, jn, sbn, head(cl))
    else:
        return xa_be_leaf_rw_r3w_u64be(ref, an, jn, sbn, nth(0, cl), nth(1, cl))

# Match `rt_ffi_write_i64` shape: `ffo -(fvf)-> sbn, cn -> jn`.
def xa_be_leaf_rw_r3w_i64(ref, an, jn, sbn, cn):
    cb = xa_be_leaf_rw_blk(ref, cn)
    call = xa_be_leaf_rw_r3w_cold_call(ref, cb)
    crs = xa_be_leaf_rw_refs_to(ref, cn)
    ffo = (
        nth(0, head(crs))
        if (al_truthy(call) and
            al_equal(xa_be_leaf_rw_rt_sym(call), "rt_ffi_write_i64") and
            pairp(crs) and
            (tail(crs) is None) and
            al_num_eq(nth(1, head(crs)), 2))
        else None
    )
    sb = xa_be_leaf_rw_blk(ref, sbn)
    st = (
        xa_be_leaf_rw_r3w_only_store(xa_be_leaf_rb_insts(sb), None)
        if (al_truthy(ffo) and
            al_truthy(xa_be_leaf_rw_single_entry_p(ref, sbn, ffo, 1)) and
            al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, ffo, 2)) and
            al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(sb), jn)) and
            al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(cb), jn)))
        else None
    )
    ad = (xa_be_leaf_rw_store_addr(ref, st) if al_truthy(st) else None)
    val_v = (xa_be_leaf_rw_arg(call, 3) if al_truthy(call) else None)
    fvf = (xa_be_leaf_rw_r3w_tag_br(ref, ffo, xa_be_leaf_rw_vname(val_v)) if al_truthy(ffo) else None)
    shi = (xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(nth(3, ad)), "l.sar") if al_truthy(ad) else None)
    sh_ok = (
        (
            xa_be_leaf_rw_word_of_p(
                ref,
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(shi, 0)),
                xa_be_leaf_rw_vname(val_v)
            )
            if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(shi, 1), 3))
            else None
        )
        if al_truthy(shi)
        else None
    )
    raw = (
        xa_be_leaf_rw_r3w_raw(ref, an, ffo, "rt_ffi_write_i64", val_v)
        if (al_truthy(fvf) and
            al_truthy(sh_ok) and
            al_truthy(xa_be_leaf_rw_addr_safe_p(ref, an, sbn, ad, xa_be_leaf_rw_arg(call, 1), xa_be_leaf_rw_arg(call, 2))))
        else None
    )
    if al_truthy(raw):
        return [ffo, sbn, st, xa_be_leaf_rw_d0(shi), None, head(raw), tail(raw), fvf]
    else:
        return None

# Match `rt_ffi_write_u64_be` shape: `ffo -(fvf)-> ffv, c0; ffv -(ffq: fvw >= 0)-> sbn, c1 -> jn`.
def xa_be_leaf_rw_r3w_u64be(ref, an, jn, sbn, ca, cb0):
    sbrs = xa_be_leaf_rw_refs_to(ref, sbn)
    ffv = (
        nth(0, head(sbrs))
        if (pairp(sbrs) and (tail(sbrs) is None) and al_num_eq(nth(1, head(sbrs)), 1))
        else None
    )
    c1 = (ca if (al_truthy(ffv) and al_truthy(xa_be_leaf_rw_single_entry_p(ref, ca, ffv, 2))) else (cb0 if (al_truthy(ffv) and al_truthy(xa_be_leaf_rw_single_entry_p(ref, cb0, ffv, 2))) else None))
    c0 = ((cb0 if al_equal(c1, ca) else ca) if al_truthy(c1) else None)
    vrs = (xa_be_leaf_rw_refs_to(ref, ffv) if al_truthy(ffv) else None)
    ffo = (
        nth(0, head(vrs))
        if (al_truthy(c0) and
            pairp(vrs) and
            (tail(vrs) is None) and
            al_num_eq(nth(1, head(vrs)), 1) and
            al_truthy(xa_be_leaf_rw_single_entry_p(ref, c0, nth(0, head(vrs)), 2)))
        else None
    )
    b0 = (xa_be_leaf_rw_blk(ref, c0) if al_truthy(c0) else None)
    b1 = (xa_be_leaf_rw_blk(ref, c1) if al_truthy(c1) else None)
    k0 = xa_be_leaf_rw_r3w_cold_call(ref, b0)
    k1 = xa_be_leaf_rw_r3w_cold_call(ref, b1)
    val_v = (
        xa_be_leaf_rw_arg(k0, 3)
        if (al_truthy(k0) and
            al_truthy(k1) and
            al_equal(xa_be_leaf_rw_rt_sym(k0), "rt_ffi_write_u64_be") and
            al_equal(xa_be_leaf_rw_rt_sym(k1), "rt_ffi_write_u64_be") and
            al_equal(xa_be_leaf_rw_arg(k0, 1), xa_be_leaf_rw_arg(k1, 1)) and
            al_equal(xa_be_leaf_rw_arg(k0, 3), xa_be_leaf_rw_arg(k1, 3)))
        else None
    )
    vb = (xa_be_leaf_rw_blk(ref, ffv) if al_truthy(ffv) else None)
    vi = (xa_be_leaf_rb_insts(vb) if al_truthy(vb) else None)
    ffq = (
        xa_be_leaf_rw_d0(head(vi))
        if (al_truthy(val_v) and
            pairp(vi) and
            (tail(vi) is None) and
            al_equal(xa_be_leaf_rw_op(head(vi)), "l.ge") and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(vi), 1), 0)) and
            al_truthy(xa_be_leaf_rw_word_of_p(
                ref,
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(vi), 0)),
                xa_be_leaf_rw_vname(val_v)
            )) and
            al_equal(xa_be_leaf_rw_top(vb), "br") and
            al_truthy(xa_be_leaf_rw_var_p(head(xa_air_term_args(xa_be_leaf_rb_term(vb))), xa_be_leaf_rw_d0(head(vi)))))
        else None
    )
    sb = xa_be_leaf_rw_blk(ref, sbn)
    st = (
        xa_be_leaf_rw_r3w_only_store(xa_be_leaf_rb_insts(sb), None)
        if (al_truthy(ffo) and
            al_truthy(ffq) and
            al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(sb), jn)) and
            al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(b0), jn)) and
            al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(b1), jn)))
        else None
    )
    ad = (xa_be_leaf_rw_store_addr(ref, st) if al_truthy(st) else None)
    bsi = (xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(nth(3, ad)), "l.bswap") if al_truthy(ad) else None)
    shi = (
        xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(bsi, 0)), "l.shr")
        if al_truthy(bsi)
        else None
    )
    sh_ok = (
        (
            xa_be_leaf_rw_word_of_p(
                ref,
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(shi, 0)),
                xa_be_leaf_rw_vname(val_v)
            )
            if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(shi, 1), 3))
            else None
        )
        if al_truthy(shi)
        else None
    )
    fvf = (xa_be_leaf_rw_r3w_tag_br(ref, ffo, xa_be_leaf_rw_vname(val_v)) if al_truthy(ffo) else None)
    raw = (
        xa_be_leaf_rw_r3w_raw(ref, an, ffo, "rt_ffi_write_u64_be", val_v)
        if (al_truthy(fvf) and
            al_truthy(sh_ok) and
            al_truthy(xa_be_leaf_rw_addr_safe_p(ref, an, sbn, ad, xa_be_leaf_rw_arg(k0, 1), xa_be_leaf_rw_arg(k0, 2))) and
            al_truthy(xa_be_leaf_rw_addr_safe_p(ref, an, sbn, ad, xa_be_leaf_rw_arg(k1, 1), xa_be_leaf_rw_arg(k1, 2))))
        else None
    )
    if al_truthy(raw):
        return [ffo, sbn, st, xa_be_leaf_rw_d0(shi), bsi, head(raw), tail(raw), cons(ffq, fvf)]
    else:
        return None

# Match `br (l.eq (l.and (l.val.bits vn) 7) 0)` at block ffo; returns `(fvf fvt fvw)` or nil.
def xa_be_leaf_rw_r3w_tag_br(ref, ffo, vn):
    b = xa_be_leaf_rw_blk(ref, ffo)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(b))
        if (al_truthy(b) and al_equal(xa_be_leaf_rw_top(b), "br"))
        else None
    )
    c = (xa_be_leaf_rw_vname(head(ta)) if al_truthy(ta) else None)
    ci = xa_be_leaf_rw_dop(ref, c, "l.eq")
    t1 = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
        if (al_truthy(ci) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))
        else None
    )
    ti = xa_be_leaf_rw_dop(ref, t1, "l.and")
    w = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
        if (al_truthy(ti) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))
        else None
    )
    if (al_truthy(vn) and al_truthy(w) and al_truthy(xa_be_leaf_rw_word_of_p(ref, w, vn))):
        return [c, t1, w]
    else:
        return None

# Fast structural pre-check for R3w candidate join jn (avoids running `iv-analyze` on non-join blocks).
def xa_be_leaf_rw_r3w_pre_p(ref, jn):
    jb = xa_be_leaf_rw_blk(ref, jn)
    ps = (xa_be_leaf_rb_params(jb) if al_truthy(jb) else None)
    p_ok = (
        (
            al_bool((ps is None)) or
            (
                al_bool((tail(ps) is None)) and
                al_bool(al_num_eq(xa_be_leaf_rw_nuses(ref, head(head(ps))), 0))
            )
        )
        if al_truthy(jb)
        else None
    )
    sp = (
        xa_be_leaf_rw_r3w_split(ref, xa_be_leaf_rw_refs_to(ref, jn), None, None)
        if al_truthy(p_ok)
        else None
    )
    return (
        (
            pairp(head(sp)) and
            (
                al_bool((tail(head(sp)) is None)) and
                (al_bool(al_num_eq(xa_list_len(tail(sp)), 1)) or al_bool(al_num_eq(xa_list_len(tail(sp)), 2)))
            )
        )
        if al_truthy(sp)
        else None
    )

# (R3w) Wide-write collapse at join jn: replace the stored word directly by raw_w, fold `ffo` to `(jump store-blk)`,
# prune the cold write copy(s) and dead value checks, and delete/log the now-dead `rt_w1d_u64_to_val`/`i64_to_val` box.
def xa_be_leaf_rw_r3w(ref, jn):
    if (not al_truthy(xa_be_leaf_rw_r3w_pre_p(ref, jn))):
        return sym("fail")
    else:
        ra = xa_be_leaf_rw_an(ref)
        ref1 = head(ra)
        an = tail(ra)
        m = (None if al_eq(an, sym("fail")) else xa_be_leaf_rw_r3w_match(ref1, an, jn))
        if (m is None):
            return sym("fail")
        else:
            ffo = nth(0, m)
            sbn = nth(1, m)
            st = nth(2, m)
            shn = nth(3, m)
            bsi = nth(4, m)
            rw = nth(5, m)
            boxn = nth(6, m)
            sw = nth(7, m)
            r1 = (
                xa_be_leaf_rw_repl_inst(
                    ref1,
                    sbn,
                    bsi,
                    xa_air_mk_inst(
                        xa_air_inst_dsts(bsi),
                        xa_air_inst_op(bsi),
                        [[sym("var"), rw]],
                        None,
                        xa_air_inst_src(bsi),
                        xa_air_inst_attrs(bsi)
                    )
                )
                if al_truthy(bsi)
                else xa_be_leaf_rw_repl_inst(
                    ref1,
                    sbn,
                    st,
                    xa_air_mk_inst(
                        xa_air_inst_dsts(st),
                        xa_air_inst_op(st),
                        xa_be_leaf_rw_subst_ops(xa_air_inst_args(st), shn, [sym("var"), rw]),
                        None,
                        xa_air_inst_src(st),
                        xa_air_inst_attrs(st)
                    )
                )
            )
            r2 = xa_be_leaf_rw_prune(xa_be_leaf_rw_set_term(r1, ffo, xa_air_mk_term("jump", [[sym("blk-ref"), sbn, None]], None, None)))
            r3 = xa_be_leaf_rw_sweep(r2, cons(shn, sw))
            r4 = (
                xa_be_leaf_rw_del_def(r3, boxn, sym("r3w"))
                if al_num_eq(xa_be_leaf_rw_nuses(r3, boxn), 0)
                else r3
            )
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r4, [sym("r3w"), jn]))

# (R5) `(ret (call.rt (sym rt_w1d_u64_to_val) r))` whose box is read only by that `ret` of a C `-> u64` export:
# return r (sort `i64-raw`, `rp = unsigned`).
def xa_be_leaf_rw_r5(ref, bn):
    b = xa_be_leaf_rw_blk(ref, bn)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(b))
        if (al_truthy(b) and al_equal(xa_be_leaf_rw_top(b), "ret"))
        else None
    )
    v = (xa_be_leaf_rw_vname(head(ta)) if (al_truthy(ta) and (tail(ta) is None)) else None)
    ci = (xa_be_leaf_rw_dinst(ref, v) if al_truthy(v) else None)
    if ((ci is None) or
        (not al_equal(ref.get("cret"), "u64")) or
        (not al_equal(xa_be_leaf_rw_rt_sym(ci), "rt_w1d_u64_to_val")) or
        (not al_num_eq(xa_list_len(xa_air_inst_args(ci)), 2)) or
        (not al_num_eq(xa_be_leaf_rw_nuses(ref, v), 1)) or
        (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 1)) is None)):
        return sym("fail")
    else:
        x = xa_be_leaf_rw_arg(ci, 1)
        return xa_be_leaf_rw_dirty(
            xa_be_leaf_rw_log(
                map_put(xa_be_leaf_rw_del_def(
                    xa_be_leaf_rw_set_term(ref, bn, xa_air_mk_term("ret", [x], None, None)),
                    v,
                    sym("r5")
                ), "rp", map_put(ref.get("rp"), xa_be_leaf_rw_vname(x), sym("unsigned"))),
                [sym("r5"), bn]
            )
        )

# (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val) x))`:
# when `U(x) <= 2^60 - 1`, `rt_w1d_u64_to_val`'s fast path ALWAYS returns `(l.fix.word (l.shl x 3))` without
# allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5). Replaces the call in place and logs `call.rt`.
def xa_be_leaf_rw_r5u(ref, dn):
    d = xa_be_leaf_rw_def(ref, dn)
    ci = (tail(d) if (al_truthy(d) and (not al_eq(tail(d), sym("param")))) else None)
    xo = (
        xa_be_leaf_rw_arg(ci, 1)
        if (al_truthy(ci) and
            al_equal(xa_be_leaf_rw_rt_sym(ci), "rt_w1d_u64_to_val") and
            al_num_eq(xa_list_len(xa_air_inst_args(ci)), 2))
        else None
    )
    xn = (xa_be_leaf_rw_vname(xo) if al_truthy(xo) else None)
    if (not (al_truthy(xn) and al_equal(xa_be_leaf_rw_ty(ref, xn), "i64"))):
        return sym("fail")
    else:
        ra = xa_be_leaf_rw_an(ref)
        ref1 = head(ra)
        an = tail(ra)
        av = (None if al_eq(an, sym("fail")) else xa_be_leaf_rw_av(an, head(d), xo))
        if ((av is None) or (xa_be_leaf_iv_uhi(av) > 1152921504606846975)):
            return sym("fail")
        else:
            fr = xa_be_leaf_rw_fresh(ref1, (dn + "_fx"))
            sh = head(fr)
            i1 = xa_be_leaf_rw_mk(sh, "i64", "l.shl", [xo, [sym("imm-i"), 3]])
            i2 = xa_be_leaf_rw_mk(dn, "val", "l.fix.word", [[sym("var"), sh]])
            r1 = xa_be_leaf_rw_repl_inst_many(tail(fr), head(d), ci, [i1, i2])
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r1, [sym("r5u"), head(d), dn, "call.rt"]))

# Canonical `val-bool` immediate of a `h.const t` / `h.const nil` value name, or nil.
def xa_be_leaf_rw_bool_const(ref, n):
    i = xa_be_leaf_rw_dop(ref, n, "h.const")
    if (i is None):
        return None
    elif al_equal(xa_be_leaf_rw_arg(i, 0), [sym("imm-t")]):
        return [sym("imm-i"), 1]
    elif al_equal(xa_be_leaf_rw_arg(i, 0), [sym("imm-nil")]):
        return [sym("imm-i"), 0]
    else:
        return None

# Canonical operand of a `val-bool` producer operand o (constant or member of the `val-bool` set), or nil.
def xa_be_leaf_rw_vb_op(ref, o):
    n = xa_be_leaf_rw_vname(o)
    if (n is None):
        return None
    elif al_truthy(xa_be_leaf_rw_bool_const(ref, n)):
        return xa_be_leaf_rw_bool_const(ref, n)
    elif (n in ({} if (ref.get("vb") is None) else ref.get("vb"))):
        return o
    else:
        return None

# (R7) Canonicalize the `val` select sn of two `val-bool` operands to an `i64` select of `{0, 1}` words, rewriting its
# whole consumer closure (`ret`, truthiness tests) in the same transaction.
def xa_be_leaf_rw_r7(ref, sn):
    si = xa_be_leaf_rw_dop(ref, sn, "l.select")
    o1 = (xa_be_leaf_rw_vb_op(ref, xa_be_leaf_rw_arg(si, 1)) if al_truthy(si) else None)
    o2 = (xa_be_leaf_rw_vb_op(ref, xa_be_leaf_rw_arg(si, 2)) if al_truthy(si) else None)
    ws = (
        xa_be_leaf_rw_bool_closure(ref, [sn], [sn], None)
        if (al_truthy(o1) and al_truthy(o2) and al_equal(xa_be_leaf_rw_dty(si), "val"))
        else sym("fail")
    )
    if al_eq(ws, sym("fail")):
        return sym("fail")
    else:
        r1 = xa_be_leaf_rw_retype_dst(ref, sn, "i64", [xa_be_leaf_rw_arg(si, 0), o1, o2])
        r2 = xa_be_leaf_rw_truthy_rewrite(r1, ws)
        if (not al_truthy(xa_be_leaf_rw_closure_empty_p(r2, [sn]))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(map_put(r2, "vb", xa_be_leaf_rw_set_add(r2.get("vb"), [sn])), [sym("r7"), sn]))

# Canonical `val-bool` operand relative to candidate set C (`h.const t`/`nil`, `vb`, or in C), or nil.
def xa_be_leaf_rw_r7b_op(ref, cm, o):
    n = xa_be_leaf_rw_vname(o)
    if (n is None):
        return None
    elif al_truthy(xa_be_leaf_rw_bool_const(ref, n)):
        return xa_be_leaf_rw_bool_const(ref, n)
    elif (n in cm):
        return o
    elif (n in ({} if (ref.get("vb") is None) else ref.get("vb"))):
        return o
    else:
        return None

# Grow candidate `val-bool` set C: `val` `l.select` of two `val-bool` operands, and non-entry `val` block parameters
# with `>= 1` use whose EVERY incoming reference passes a `val-bool` operand.
def xa_be_leaf_rw_r7b_grow(ref, cm):
    cm1 = xa_be_leaf_rw_r7b_grow_ns(ref, ref.get("order"), cm)
    if al_num_eq(al_len(cm1), al_len(cm)):
        return cm
    else:
        return xa_be_leaf_rw_r7b_grow(ref, cm1)

def xa_be_leaf_rw_r7b_grow_ns(ref, ns, cm):
    if (ns is None):
        return cm
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        c1 = xa_be_leaf_rw_r7b_grow_is(ref, xa_be_leaf_rb_insts(b), cm)
        c2 = (
            c1
            if al_equal(bn, head(ref.get("order")))
            else xa_be_leaf_rw_r7b_grow_ps(ref, xa_be_leaf_rb_params(b), 0, xa_be_leaf_rw_refs_to(ref, bn), c1)
        )
        return xa_be_leaf_rw_r7b_grow_ns(ref, tail(ns), c2)

def xa_be_leaf_rw_r7b_grow_is(ref, is_, cm):
    if (is_ is None):
        return cm
    elif al_truthy((
        lambda i:
            (
                (
                    (
                        (
                            xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(i, 2))
                            if al_truthy(xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(i, 1)))
                            else None
                        )
                        if (not (xa_be_leaf_rw_d0(i) in cm))
                        else None
                    )
                    if al_equal(xa_be_leaf_rw_dty(i), "val")
                    else None
                )
                if al_equal(xa_be_leaf_rw_op(i), "l.select")
                else None
            )
    )(head(is_))):
        return xa_be_leaf_rw_r7b_grow_is(ref, tail(is_), map_put(cm, xa_be_leaf_rw_d0(head(is_)), sym("sel")))
    else:
        return xa_be_leaf_rw_r7b_grow_is(ref, tail(is_), cm)

def xa_be_leaf_rw_r7b_grow_ps(ref, ps, j, rs, cm):
    if (ps is None):
        return cm
    elif al_truthy((
        lambda pn:
            (
                (
                    (
                        (xa_be_leaf_rw_r7b_args_ok_p(ref, cm, rs, j) if (xa_be_leaf_rw_nuses(ref, pn) > 0) else None)
                        if (not (pn in cm))
                        else None
                    )
                    if al_equal(str(xa_air_v_param_type(head(ps))), "val")
                    else None
                )
                if pairp(rs)
                else None
            )
    )(head(head(ps)))):
        return xa_be_leaf_rw_r7b_grow_ps(ref, tail(ps), al_wrap((j + 1)), rs, map_put(cm, head(head(ps)), sym("param")))
    else:
        return xa_be_leaf_rw_r7b_grow_ps(ref, tail(ps), al_wrap((j + 1)), rs, cm)

def xa_be_leaf_rw_r7b_args_ok_p(ref, cm, rs, j):
    if (rs is None):
        return True
    elif al_truthy(xa_be_leaf_rw_r7b_op(ref, cm, nth(j, nth(2, head(rs))))):
        return xa_be_leaf_rw_r7b_args_ok_p(ref, cm, tail(rs), j)
    else:
        return None

# Prune C to the greatest closed subset whose every member has ONLY admitted `val-bool` producers and consumers.
def xa_be_leaf_rw_r7b_prune(ref, cm):
    cm1 = xa_be_leaf_rw_r7b_keep(ref, cm, map_keys(cm), {})
    if al_num_eq(al_len(cm1), al_len(cm)):
        return cm
    else:
        return xa_be_leaf_rw_r7b_prune(ref, cm1)

def xa_be_leaf_rw_r7b_keep(ref, cm, ks, acc):
    if (ks is None):
        return acc
    else:
        v = head(ks)
        return xa_be_leaf_rw_r7b_keep(ref, cm, tail(ks), (
            map_put(acc, v, cm.get(v))
            if (al_truthy(xa_be_leaf_rw_r7b_prod_ok_p(ref, cm, v)) and
                al_truthy(xa_be_leaf_rw_r7b_uses_ok_p(ref, cm, v, xa_be_leaf_rw_sites(ref, v))))
            else acc
        ))

def xa_be_leaf_rw_r7b_prod_ok_p(ref, cm, v):
    d = xa_be_leaf_rw_def(ref, v)
    if (d is None):
        return None
    elif al_eq(tail(d), sym("param")):
        b = xa_be_leaf_rw_blk(ref, head(d))
        j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(b), v, 0)
        return (
            xa_be_leaf_rw_r7b_args_ok_p(ref, cm, xa_be_leaf_rw_refs_to(ref, head(d)), j)
            if al_truthy(j)
            else None
        )
    else:
        return (
            xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(tail(d), 2))
            if al_truthy(xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(tail(d), 1)))
            else None
        )

def xa_be_leaf_rw_r7b_uses_ok_p(ref, cm, v, ss):
    if (ss is None):
        return True
    else:
        s = head(ss)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(nth(1, s), sym("inst")) else "")
        ks = map_keys(cm)
        return (
            xa_be_leaf_rw_r7b_uses_ok_p(ref, cm, v, tail(ss))
            if al_truthy((True if al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, v, ks)) else (True if (al_equal(op, "l.select") and
                (xa_be_leaf_rw_d0(i) in cm) and
                (not al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), v)))) else (True if (al_eq(nth(1, s), sym("term")) and
                al_equal(str(xa_air_term_op(i)), "ret") and
                (al_equal(ref.get("cret"), "bool") or al_equal(ref.get("cret"), "void"))) else (True if (al_equal(op, "l.val.bits") and
                al_truthy(xa_be_leaf_rw_bool_word_ok_p(
                    ref,
                    ks,
                    xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)),
                    xa_be_leaf_rw_d0(i)
                ))) else None)))))
            else None
        )

# Collect `(v . w)` for every `l.val.bits` word reading any v in ks.
def xa_be_leaf_rw_r7b_words(ref, ks, acc):
    if (ks is None):
        return acc
    else:
        return xa_be_leaf_rw_r7b_words(ref, tail(ks), xa_be_leaf_rw_r7b_words_v(head(ks), xa_be_leaf_rw_sites(ref, head(ks)), acc))

def xa_be_leaf_rw_r7b_words_v(v, ss, acc):
    if (ss is None):
        return acc
    elif (al_eq(nth(1, head(ss)), sym("inst")) and
        al_equal(xa_be_leaf_rw_op(nth(2, head(ss))), "l.val.bits")):
        return xa_be_leaf_rw_r7b_words_v(v, tail(ss), cons(cons(v, xa_be_leaf_rw_d0(nth(2, head(ss)))), acc))
    else:
        return xa_be_leaf_rw_r7b_words_v(v, tail(ss), acc)

# Rewrite `h.const t` / `h.const nil` edge arguments targeting block parameters in cm across all terminators.
def xa_be_leaf_rw_r7b_edges(ref, cm, ns):
    if (ns is None):
        return ref
    else:
        bn = head(ns)
        tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn))
        ntm = xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_rw_r7b_eops(ref, cm, xa_air_term_args(tm), None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
        return xa_be_leaf_rw_r7b_edges(xa_be_leaf_rw_set_term(ref, bn, ntm), cm, tail(ns))

def xa_be_leaf_rw_r7b_eops(ref, cm, os, acc):
    if (os is None):
        return reverse(acc)
    elif (pairp(head(os)) and al_eq(head(head(os)), sym("blk-ref"))):
        b = xa_be_leaf_rw_blk(ref, nth(1, head(os)))
        return xa_be_leaf_rw_r7b_eops(ref, cm, tail(os), cons(
            [
                sym("blk-ref"),
                nth(1, head(os)),
                xa_be_leaf_rw_r7b_eargs(ref, cm, nth(2, head(os)), xa_be_leaf_rb_params(b), None)
            ],
            acc
        ))
    elif (pairp(head(os)) and
        al_eq(head(head(os)), sym("sw-arm")) and
        pairp(nth(2, head(os))) and
        al_eq(head(nth(2, head(os))), sym("blk-ref"))):
        br = nth(2, head(os))
        b = xa_be_leaf_rw_blk(ref, nth(1, br))
        return xa_be_leaf_rw_r7b_eops(ref, cm, tail(os), cons(
            [
                sym("sw-arm"),
                nth(1, head(os)),
                [
                    sym("blk-ref"),
                    nth(1, br),
                    xa_be_leaf_rw_r7b_eargs(ref, cm, nth(2, br), xa_be_leaf_rb_params(b), None)
                ]
            ],
            acc
        ))
    else:
        return xa_be_leaf_rw_r7b_eops(ref, cm, tail(os), cons(head(os), acc))

def xa_be_leaf_rw_r7b_eargs(ref, cm, as_, ps, acc):
    if ((as_ is None) or (ps is None)):
        return reverse(acc)
    else:
        a = head(as_)
        pn = head(head(ps))
        na = ((lambda c: (c if al_truthy(c) else a))(xa_be_leaf_rw_r7b_op(ref, cm, a)) if (pn in cm) else a)
        return xa_be_leaf_rw_r7b_eargs(ref, cm, tail(as_), tail(ps), cons(na, acc))

# Retype every `l.select` and block parameter in cm to `i64` (rewriting select const operands to 0/1).
def xa_be_leaf_rw_r7b_retype(ref, cm, ks):
    if (ks is None):
        return ref
    else:
        v = head(ks)
        k = cm.get(head(ks))
        return xa_be_leaf_rw_r7b_retype((
            xa_be_leaf_rw_retype_param(ref, v, "i64")
            if al_eq(k, sym("param"))
            else (
                lambda si:
                    xa_be_leaf_rw_retype_dst(
                        ref,
                        v,
                        "i64",
                        [
                            xa_be_leaf_rw_arg(si, 0),
                            xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(si, 1)),
                            xa_be_leaf_rw_r7b_op(ref, cm, xa_be_leaf_rw_arg(si, 2))
                        ]
                    )
            )(xa_be_leaf_rw_dinst(ref, v))
        ), cm, tail(ks))

# (R7b) Promote the maximal closed `val-bool` network of `val` `l.select`s and non-entry `val` block parameters to
# canonical `{0, 1}` `i64` words (unlocking `-> bool` joins, boolean helpers, and `eq` of booleans without `rt_val_t`).
def xa_be_leaf_rw_r7b(ref):
    cm = xa_be_leaf_rw_r7b_prune(ref, xa_be_leaf_rw_r7b_grow(ref, {}))
    if al_num_eq(al_len(cm), 0):
        return sym("fail")
    else:
        ks = map_keys(cm)
        ws = xa_be_leaf_rw_r7b_words(ref, ks, None)
        r1 = xa_be_leaf_rw_r7b_edges(ref, cm, ref.get("order"))
        r2 = xa_be_leaf_rw_r7b_retype(r1, cm, ks)
        r3 = xa_be_leaf_rw_bool_words_rw(r2, ks, ws)
        if (not al_truthy(xa_be_leaf_rw_closure_empty_p(r3, ks))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(map_put(r3, "vb", xa_be_leaf_rw_set_add(r3.get("vb"), ks)), [sym("r7b"), ks]))

# Uniform AIR return type of C return type cret: `"f64"` for `f64`, `"i64"` for every other admitted type.
def xa_be_leaf_rw_uniform_ret(cret):
    if al_equal(cret, "f64"):
        return "f64"
    else:
        return "i64"

# AIR type of SSA name n in ref ("" when unknown).
def xa_be_leaf_rw_ty(ref, n):
    d = xa_be_leaf_rw_def(ref, n)
    if (d is None):
        return ""
    elif al_eq(tail(d), sym("param")):
        return str(xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(d))), n)))
    else:
        return xa_be_leaf_rw_dty(tail(d))

# Sort class of the `ret` operand name v at block bn: `('fx n-or-nil av)` (`val-fx`, with the constant n of an
# in-range `h.const`), `('vb)`, `('bool k)` (a `t`/`nil` constant), `('raw rp av)` (`i64-raw` with provenance),
# `('f64)`, or nil (no sort: declines).
def xa_be_leaf_rw_ret_class(ref, an, bn, v):
    ty = xa_be_leaf_rw_ty(ref, v)
    hc = xa_be_leaf_rw_dop(ref, v, "h.const")
    av = xa_be_leaf_rw_av(an, bn, [sym("var"), v])
    if al_equal(ty, "f64"):
        return [sym("f64")]
    elif (al_equal(ty, "i64") and (v in ({} if (ref.get("vb") is None) else ref.get("vb")))):
        return [sym("vb")]
    elif al_equal(ty, "i64"):
        if (v in ref.get("rp")):
            return [sym("raw"), ref.get("rp").get(v), av]
        else:
            return None
    elif (al_equal(ty, "val") and al_truthy(hc) and al_truthy(xa_be_leaf_rw_bool_const(ref, v))):
        return [sym("bool"), nth(1, xa_be_leaf_rw_bool_const(ref, v))]
    elif (al_equal(ty, "val") and
        al_truthy(hc) and
        pairp(xa_be_leaf_rw_arg(hc, 0)) and
        al_eq(head(xa_be_leaf_rw_arg(hc, 0)), sym("imm-i")) and
        al_truthy(xa_be_leaf_iv_fix_p(nth(1, xa_be_leaf_rw_arg(hc, 0))))):
        return [sym("fx"), nth(1, xa_be_leaf_rw_arg(hc, 0)), av]
    elif (al_equal(ty, "val") and al_truthy(xa_be_leaf_iv_z(av))):
        return [sym("fx"), None, av]
    else:
        return None

# Conversion plan of class cl for C return type cret: `('imm n)`, `('var)`, `('sar)`, `('chk-sar lo hi)` (tagged
# word range then `sar 3`), `('chk-s lo hi)` / `('chk-u hi)` (raw word range), or nil (declines).
def xa_be_leaf_rw_r6_plan(cl, cret):
    k = (head(cl) if pairp(cl) else None)
    if (k is None):
        if al_equal(cret, "void"):
            return [sym("imm"), 0]
        else:
            return None
    elif al_equal(cret, "void"):
        return [sym("imm"), 0]
    elif al_equal(cret, "f64"):
        if al_eq(k, sym("f64")):
            return [sym("var")]
        else:
            return None
    elif al_equal(cret, "bool"):
        if al_eq(k, sym("vb")):
            return [sym("var")]
        elif al_eq(k, sym("fx")):
            return [sym("imm"), 1]
        elif al_eq(k, sym("bool")):
            return [sym("imm"), nth(1, cl)]
        else:
            return None
    elif al_eq(k, sym("fx")):
        return xa_be_leaf_rw_r6_fx(nth(1, cl), nth(2, cl), cret)
    elif al_eq(k, sym("raw")):
        return xa_be_leaf_rw_r6_raw(nth(1, cl), nth(2, cl), cret)
    else:
        return None

def xa_be_leaf_rw_r6_fx(n, av, cret):
    rng = ([xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax()] if (al_equal(cret, "i64") or al_equal(cret, "int")) else ([0, xa_be_leaf_iv_smax()] if al_equal(cret, "u64") else ([(0 - xa_be_leaf_iv_pow2(34)), (xa_be_leaf_iv_pow2(34) - 8)] if al_equal(cret, "i32") else ([0, (xa_be_leaf_iv_pow2(35) - 8)] if al_equal(cret, "u32") else None))))
    lo = (nth(0, rng) if al_truthy(rng) else 0)
    hi = (nth(1, rng) if al_truthy(rng) else 0)
    if (rng is None):
        return None
    elif (al_truthy(n) and ((8 * n) >= lo) and ((8 * n) <= hi)):
        return [sym("imm"), n]
    elif ((xa_be_leaf_iv_lo(av) >= lo) and (xa_be_leaf_iv_hi(av) <= hi)):
        return [sym("sar")]
    else:
        return [sym("chk-sar"), lo, hi]

def xa_be_leaf_rw_s_in_p(av, lo, hi):
    return (al_bool((xa_be_leaf_iv_lo(av) >= lo)) and al_bool((xa_be_leaf_iv_hi(av) <= hi)))

def xa_be_leaf_rw_r6_raw(rp, av, cret):
    m63 = xa_be_leaf_iv_smax()
    m31 = (xa_be_leaf_iv_pow2(31) - 1)
    m32 = (xa_be_leaf_iv_pow2(32) - 1)
    n31 = (0 - xa_be_leaf_iv_pow2(31))
    if (al_equal(cret, "i64") or al_equal(cret, "int")):
        if al_eq(rp, sym("signed")):
            return [sym("var")]
        elif (xa_be_leaf_iv_uhi(av) <= m63):
            return [sym("var")]
        else:
            return [sym("chk-u"), m63]
    elif al_equal(cret, "u64"):
        if al_eq(rp, sym("unsigned")):
            return [sym("var")]
        elif (xa_be_leaf_iv_lo(av) >= 0):
            return [sym("var")]
        else:
            return [sym("chk-u"), m63]
    elif al_equal(cret, "i32"):
        if al_eq(rp, sym("signed")):
            if al_truthy(xa_be_leaf_rw_s_in_p(av, n31, m31)):
                return [sym("var")]
            else:
                return [sym("chk-s"), n31, m31]
        elif (xa_be_leaf_iv_uhi(av) <= m31):
            return [sym("var")]
        else:
            return [sym("chk-u"), m31]
    elif al_equal(cret, "u32"):
        if al_truthy((
            xa_be_leaf_rw_s_in_p(av, 0, m32)
            if al_eq(rp, sym("signed"))
            else al_bool((xa_be_leaf_iv_uhi(av) <= m32))
        )):
            return [sym("var")]
        else:
            return [sym("chk-u"), m32]
    else:
        return None

# Fresh names `(n1 n2 ...)` from bases, threading ref: returns `(names . ref)`.
def xa_be_leaf_rw_freshes(ref, bases, acc):
    if (bases is None):
        return cons(reverse(acc), ref)
    else:
        r = xa_be_leaf_rw_fresh(ref, head(bases))
        return xa_be_leaf_rw_freshes(tail(r), tail(bases), cons(head(r), acc))

# Instruction `(= (d ty) (op args...))`.
def xa_be_leaf_rw_mk(d, ty, op, args):
    return xa_air_mk_inst([[d, ty]], op, args, None, None, None)

# Range-check instructions on word operand x for `x in [lo, hi]` (signed view; `lo = 0` folds to one unsigned
# compare) or unsigned `x <= hi` (lo nil): `(insts . ck-name)`, threading fresh names from base.
def xa_be_leaf_rw_chk_insts(ref, base, x, lo, hi):
    fr = xa_be_leaf_rw_freshes(ref, [(base + "_rca"), (base + "_rck")], None)
    a = nth(0, head(fr))
    ck = nth(1, head(fr))
    if ((lo is None) or al_num_eq(lo, 0)):
        return [tail(fr), [xa_be_leaf_rw_mk(ck, "b1", "l.ule", [x, [sym("imm-i"), hi]])], ck]
    else:
        return [
            tail(fr),
            [
                xa_be_leaf_rw_mk(a, "i64", "l.sub", [x, [sym("imm-i"), lo]]),
                xa_be_leaf_rw_mk(ck, "b1", "l.ule", [[sym("var"), a], [sym("imm-i"), (hi - lo)]])
            ],
            ck
        ]

# (R6) Lower the C-ABI return conversion of the reachable `ret` of block bn in that block (Section 3.4 return matrix);
# an unproven range inserts a `PRE` range check whose failure edge enters a fresh cold `(trap "leaf_bail")` block
# (the R0 bail block), legal only at `touched-effect == false`.
def xa_be_leaf_rw_r6(ref, bn):
    ra = xa_be_leaf_rw_an(ref)
    ref1 = head(ra)
    an = tail(ra)
    b = xa_be_leaf_rw_blk(ref1, bn)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(b))
        if (al_truthy(b) and al_equal(xa_be_leaf_rw_top(b), "ret"))
        else None
    )
    v = (xa_be_leaf_rw_vname(head(ta)) if (al_truthy(ta) and (tail(ta) is None)) else None)
    done = al_bool((bn in ({} if (ref1.get("conv") is None) else ref1.get("conv"))))
    cret = ref1.get("cret")
    plan = (xa_be_leaf_rw_r6_plan(xa_be_leaf_rw_ret_class(ref1, an, bn, v), cret) if (al_truthy(v) and (not al_truthy(done)) and (not al_eq(an, sym("fail")))) else ([sym("imm"), 0] if (al_truthy(ta) and (not al_truthy(done)) and al_equal(cret, "void")) else None))
    if (plan is None):
        return sym("fail")
    elif ((al_len(str(head(plan))) >= 3) and
        al_equal(al_sub(str(head(plan)), 0, 3), "chk") and
        ((bn in xa_be_leaf_rw_touched(ref1)) or
            al_truthy(xa_be_leaf_rw_nonpre_blk_at_p(ref1, an, bn, b)))):
        return sym("fail")
    else:
        return xa_be_leaf_rw_dirty(
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_conv_add(xa_be_leaf_rw_r6_apply(ref1, bn, b, v, plan), bn),
                [sym("r6"), bn, head(plan)]
            )
        )

# Apply conversion plan to ret block bn returning v.
def xa_be_leaf_rw_r6_apply(ref, bn, b, v, plan):
    k = head(plan)
    is_ = xa_be_leaf_rb_insts(b)
    if al_eq(k, sym("imm")):
        return xa_be_leaf_rw_set_term(ref, bn, xa_air_mk_term("ret", [[sym("imm-i"), nth(1, plan)]], None, None))
    elif al_eq(k, sym("var")):
        return ref
    elif al_eq(k, sym("sar")):
        fr = xa_be_leaf_rw_freshes(ref, [(bn + "_rcw"), (bn + "_rcd")], None)
        w = nth(0, head(fr))
        d = nth(1, head(fr))
        return xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                bn,
                xa_be_leaf_rb_params(b),
                xa_append_fast(
                    is_,
                    [
                        xa_be_leaf_rw_mk(w, "i64", "l.val.bits", [[sym("var"), v]]),
                        xa_be_leaf_rw_mk(d, "i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3]])
                    ]
                ),
                xa_air_mk_term("ret", [[sym("var"), d]], None, None),
                xa_be_leaf_rb_attrs(b)
            )
        )
    else:
        return xa_be_leaf_rw_r6_chk(ref, bn, b, v, plan)

# Range-checked conversion: block bn ends `br ck ok bail`, `ok` returns the converted word, `bail` is cold
# `(trap "leaf_bail")`.
def xa_be_leaf_rw_r6_chk(ref, bn, b, v, plan):
    sar_p = al_eq(head(plan), sym("chk-sar"))
    fr = xa_be_leaf_rw_freshes(ref, [(bn + "_rcw"), (bn + "_rcd"), (bn + "_rok"), (bn + "_rbail")], None)
    w = nth(0, head(fr))
    d = nth(1, head(fr))
    okn = nth(2, head(fr))
    bln = nth(3, head(fr))
    x = ([sym("var"), w] if al_truthy(sar_p) else [sym("var"), v])
    ci = xa_be_leaf_rw_chk_insts(tail(fr), bn, x, (None if al_eq(head(plan), sym("chk-u")) else nth(1, plan)), (nth(1, plan) if al_eq(head(plan), sym("chk-u")) else nth(2, plan)))
    pre = ([xa_be_leaf_rw_mk(w, "i64", "l.val.bits", [[sym("var"), v]])] if al_truthy(sar_p) else None)
    r1 = xa_be_leaf_rw_put_blk(
        nth(0, ci),
        xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_append_fast(xa_be_leaf_rb_insts(b), xa_append_fast(pre, nth(1, ci))),
            xa_air_mk_term(
                "br",
                [[sym("var"), nth(2, ci)], [sym("blk-ref"), okn, None], [sym("blk-ref"), bln, None]],
                None,
                None
            ),
            xa_be_leaf_rb_attrs(b)
        )
    )
    r2 = xa_be_leaf_rw_put_blk(
        r1,
        xa_be_leaf_rb_mk(
            okn,
            None,
            (
                [xa_be_leaf_rw_mk(d, "i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3]])]
                if al_truthy(sar_p)
                else None
            ),
            xa_air_mk_term("ret", [([sym("var"), d] if al_truthy(sar_p) else [sym("var"), v])], None, None),
            None
        )
    )
    r3 = xa_be_leaf_rw_put_blk(r2, xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), ["cold"]))
    return xa_be_leaf_rw_conv_add(xa_be_leaf_rw_log(
        xa_be_leaf_rw_log(
            map_put(r3, "order", xa_be_leaf_rw_splice(r3.get("order"), bn, [bn, okn, bln])),
            [sym("r0"), bln, sym("bail")]
        ),
        [sym("r6ok"), okn]
    ), okn)

# Mark ret block bn converted.
def xa_be_leaf_rw_conv_add(ref, bn):
    return map_put(ref, "conv", map_put(({} if (ref.get("conv") is None) else ref.get("conv")), bn, True))

# Ret blocks of ref, in order.
def xa_be_leaf_rw_ret_blks(ref, ns):
    return xa_be_leaf_rw_ret_blks_acc(ref, ns, None)

def xa_be_leaf_rw_ret_blks_acc(ref, ns, acc):
    if (ns is None):
        return reverse(acc)
    elif al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, head(ns))), "ret"):
        return xa_be_leaf_rw_ret_blks_acc(ref, tail(ns), cons(head(ns), acc))
    else:
        return xa_be_leaf_rw_ret_blks_acc(ref, tail(ns), acc)

# True when the ret operand of block bn has the uniform type ty.
def xa_be_leaf_rw_ret_ty_ok_p(ref, bn, ty):
    ta = xa_air_term_args(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn)))
    o = (head(ta) if pairp(ta) else None)
    return (
        (
            (al_equal(ty, "i64") if (pairp(o) and al_eq(head(o), sym("imm-i"))) else (al_equal(xa_be_leaf_rw_ty(ref, xa_be_leaf_rw_vname(o)), ty) if al_truthy(xa_be_leaf_rw_vname(o)) else None))
            if (tail(ta) is None)
            else None
        )
        if pairp(ta)
        else None
    )

# (R6, final) Once every reachable `ret` is converted, the function return type becomes the uniform type.
def xa_be_leaf_rw_r6_final(ref):
    ty = xa_be_leaf_rw_uniform_ret(ref.get("cret"))
    rb = xa_be_leaf_rw_ret_blks(ref, ref.get("order"))
    conv = ({} if (ref.get("conv") is None) else ref.get("conv"))
    if (pairp(rb) and al_truthy(xa_be_leaf_rw_all_conv_p(ref, rb, conv, ty))):
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(map_put(ref, "rets", [ty]), [sym("r6"), sym("final"), ty]))
    else:
        return sym("fail")

def xa_be_leaf_rw_all_conv_p(ref, rb, conv, ty):
    if (rb is None):
        return True
    elif ((head(rb) in conv) and al_truthy(xa_be_leaf_rw_ret_ty_ok_p(ref, head(rb), ty))):
        return xa_be_leaf_rw_all_conv_p(ref, tail(rb), conv, ty)
    else:
        return None

# Instruction attrs without keys ks.
def xa_be_leaf_rw_attrs_rm(as_, ks):
    return xa_be_leaf_rw_attrs_rm_acc(as_, ks, None)

def xa_be_leaf_rw_attrs_rm_acc(as_, ks, acc):
    if (as_ is None):
        return reverse(acc)
    elif (pairp(head(as_)) and al_truthy(member(str(head(head(as_))), ks))):
        return xa_be_leaf_rw_attrs_rm_acc(tail(as_), ks, acc)
    elif al_truthy(member(str(head(as_)), ks)):
        return xa_be_leaf_rw_attrs_rm_acc(tail(as_), ks, acc)
    else:
        return xa_be_leaf_rw_attrs_rm_acc(tail(as_), ks, cons(head(as_), acc))

# Flip an integer compare opcode when swapping operands `(imm op x) -> (x op' imm)`.
def xa_be_leaf_rw_swap_cmp(op):
    if al_equal(op, "l.eq"):
        return "l.eq"
    elif al_equal(op, "l.ne"):
        return "l.ne"
    elif al_equal(op, "l.lt"):
        return "l.gt"
    elif al_equal(op, "l.le"):
        return "l.ge"
    elif al_equal(op, "l.gt"):
        return "l.lt"
    elif al_equal(op, "l.ge"):
        return "l.le"
    elif al_equal(op, "l.ult"):
        return "l.ugt"
    elif al_equal(op, "l.ule"):
        return "l.uge"
    elif al_equal(op, "l.ugt"):
        return "l.ult"
    elif al_equal(op, "l.uge"):
        return "l.ule"
    else:
        return ""

# Branch slot (`1` true edge, `2` false edge, or nil) of `(op x (imm-i k))` that proves 64-bit `x != 0`, restricted
# to immediate bounds lowered directly by x86-64 `cmp r, i32` / `test r, r` and AArch64 `cmp-i`/`cmn-i`/`cbz`/`tbz`.
# For `l.ne`/`l.eq` against 0, matches full-width zero tests; for ordered compares against small signed 32-bit
# immediates, matches exact sign/range proofs (`x > c >= 0`, `x >= c >= 1`, `x < c <= 0`, `x <= c <= -1`, `u(x) > u`,
# `u(x) >= u >= 1`) that both MIR verifiers independently re-verify on the final post-peephole machine stream.
def xa_be_leaf_rw_w2_slot(op, k):
    w = xa_be_leaf_iv_word(k)
    s = head(w)
    u = tail(w)
    i32_p = (al_bool((s >= -2147483648)) and al_bool((s <= 2147483647)))
    if (al_equal(op, "l.ne") and al_num_eq(u, 0)):
        return 1
    elif (al_equal(op, "l.eq") and al_num_eq(u, 0)):
        return 2
    elif (not al_truthy(i32_p)):
        return None
    elif (al_equal(op, "l.gt") and (s >= 0)):
        return 1
    elif (al_equal(op, "l.gt") and (s <= -1)):
        return 2
    elif (al_equal(op, "l.le") and (s >= 0)):
        return 2
    elif (al_equal(op, "l.le") and (s <= -1)):
        return 1
    elif (al_equal(op, "l.ge") and (s >= 1)):
        return 1
    elif (al_equal(op, "l.ge") and (s <= 0)):
        return 2
    elif (al_equal(op, "l.lt") and (s <= 0)):
        return 1
    elif (al_equal(op, "l.lt") and (s >= 1)):
        return 2
    elif al_equal(op, "l.ugt"):
        return 1
    elif al_equal(op, "l.ule"):
        return 2
    elif (al_equal(op, "l.uge") and (u >= 1)):
        return 1
    elif (al_equal(op, "l.ult") and (u >= 1)):
        return 2
    else:
        return None

# Extract `(x-name . nz-slot)` from a 64-bit compare instruction ci against an immediate proving `x != 0`, or nil.
def xa_be_leaf_rw_w2_cmp(ci):
    op = (xa_be_leaf_rw_op(ci) if al_truthy(ci) else "")
    as_ = (xa_air_inst_args(ci) if al_truthy(ci) else None)
    a0 = (head(as_) if pairp(as_) else None)
    a1 = (nth(1, as_) if (pairp(as_) and pairp(tail(as_))) else None)
    if (al_truthy(xa_be_leaf_rw_vname(a0)) and
        pairp(a1) and
        al_eq(head(a1), sym("imm-i")) and
        numberp(nth(1, a1))):
        sl = xa_be_leaf_rw_w2_slot(op, nth(1, a1))
        if al_truthy(sl):
            return cons(xa_be_leaf_rw_vname(a0), sl)
        else:
            return None
    elif (al_truthy(xa_be_leaf_rw_vname(a1)) and
        pairp(a0) and
        al_eq(head(a0), sym("imm-i")) and
        numberp(nth(1, a0))):
        sl = xa_be_leaf_rw_w2_slot(xa_be_leaf_rw_swap_cmp(op), nth(1, a0))
        if al_truthy(sl):
            return cons(xa_be_leaf_rw_vname(a1), sl)
        else:
            return None
    else:
        return None

# W2 witness of divisor dv at block dbn: a surviving nonzero compare (`l.ne`/`l.eq` 0, or ordered nonzero compare
# `l.gt`/`l.le`/`l.ge`/`l.lt`/`l.ugt`/`l.ule`/`l.uge`/`l.ult` against a signed 32-bit immediate) on a word congruent
# to dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
# that single incoming reference and dominates dbn. Returns `('w2 . sar-p)` or nil.
def xa_be_leaf_rw_w2(ref, an, dbn, dv):
    return xa_be_leaf_rw_w2_ns(ref, an, dbn, dv, ref.get("order"))

def xa_be_leaf_rw_w2_ns(ref, an, dbn, dv, ns):
    if (ns is None):
        return None
    else:
        r = xa_be_leaf_rw_w2_at(ref, an, dbn, dv, head(ns))
        if al_truthy(r):
            return r
        else:
            return xa_be_leaf_rw_w2_ns(ref, an, dbn, dv, tail(ns))

def xa_be_leaf_rw_w2_at(ref, an, dbn, dv, tn):
    b = xa_be_leaf_rw_blk(ref, tn)
    ta = (xa_air_term_args(xa_be_leaf_rb_term(b)) if al_equal(xa_be_leaf_rw_top(b), "br") else None)
    ci = (xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(head(ta))) if al_truthy(ta) else None)
    cm = xa_be_leaf_rw_w2_cmp(ci)
    x = (head(cm) if al_truthy(cm) else None)
    sl = (tail(cm) if al_truthy(cm) else None)
    nz = (nth(1, nth(sl, ta)) if al_truthy(sl) else None)
    cfg = (None if al_eq(an, sym("fail")) else an.get("cfg"))
    dir_p = (
        (
            (al_equal(x, dv) or al_equal(xa_be_leaf_iv_ckey(cfg, x), xa_be_leaf_iv_ckey(cfg, dv)))
            if al_truthy(cfg)
            else None
        )
        if al_truthy(x)
        else None
    )
    si = (None if al_truthy(dir_p) else xa_be_leaf_rw_dop(ref, dv, "l.sar"))
    sar_p = (
        (
            (
                (
                    (
                        (
                            xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, tn, [sym("var"), x]))
                            if al_equal(xa_be_leaf_iv_ckey(cfg, x), xa_be_leaf_iv_ckey(cfg, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0))))
                            else None
                        )
                        if al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0)))
                        else None
                    )
                    if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3))
                    else None
                )
                if al_truthy(si)
                else None
            )
            if al_truthy(cfg)
            else None
        )
        if al_truthy(x)
        else None
    )
    if (al_truthy(nz) and
        al_truthy(cfg) and
        (al_truthy(dir_p) or al_truthy(sar_p)) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, nz, tn, sl)) and
        al_truthy(xa_be_leaf_iv_bidx(an, nz)) and
        al_truthy(xa_be_leaf_iv_bidx(an, dbn)) and
        al_truthy(xa_be_leaf_iv_dom_p(an.get("idom"), xa_be_leaf_iv_bidx(an, nz), xa_be_leaf_iv_bidx(an, dbn)))):
        return cons(sym("w2"), sar_p)
    else:
        return None

# Index of candidate W2 nonzero-branch witnesses `ckey(x) -> list of (tn nz-bidx x sl)` under analysis an:
# walks `order` checking `single-entry-p` (constant for 0/1 pred at this two-edge `br` site; in general `refs-to`
# avoids an `order` scan for 0/1 distinct pred while inspecting terminator edges, and scans `order` on multi-pred joins).
def xa_be_leaf_rw_w2_index(ref, an):
    if al_eq(an, sym("fail")):
        return {}
    else:
        return xa_be_leaf_rw_w2i_ns(ref, an, an.get("cfg"), ref.get("order"), {})

def xa_be_leaf_rw_w2i_ns(ref, an, cfg, ns, wm):
    if (ns is None):
        return wm
    else:
        tn = head(ns)
        b = xa_be_leaf_rw_blk(ref, tn)
        ta = (
            xa_air_term_args(xa_be_leaf_rb_term(b))
            if (al_truthy(b) and al_equal(xa_be_leaf_rw_top(b), "br"))
            else None
        )
        ci = (xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(head(ta))) if al_truthy(ta) else None)
        cm = xa_be_leaf_rw_w2_cmp(ci)
        x = (head(cm) if al_truthy(cm) else None)
        sl = (tail(cm) if al_truthy(cm) else None)
        nz = (nth(1, nth(sl, ta)) if al_truthy(sl) else None)
        nzbi = (
            xa_be_leaf_iv_bidx(an, nz)
            if (al_truthy(nz) and al_truthy(xa_be_leaf_rw_single_entry_p(ref, nz, tn, sl)))
            else None
        )
        if al_truthy(nzbi):
            k = xa_be_leaf_iv_ckey(cfg, x)
            e = [tn, nzbi, x, sl]
            wm1 = map_put(wm, k, cons(e, (wm.get(k) if (k in wm) else None)))
            return xa_be_leaf_rw_w2i_ns(ref, an, cfg, tail(ns), wm1)
        else:
            return xa_be_leaf_rw_w2i_ns(ref, an, cfg, tail(ns), wm)

# Indexed W2 lookup for divisor dv at block dbn via `wm` (walks `idom` in `xa-be-leaf-iv-dom-p` per candidate): returns `('w2 . sar-p)` or nil.
def xa_be_leaf_rw_w2_wm(ref, an, wm, dbn, dv):
    dbi = (None if al_eq(an, sym("fail")) else xa_be_leaf_iv_bidx(an, dbn))
    if (dbi is None):
        return None
    else:
        cfg = an.get("cfg")
        idom = an.get("idom")
        dk = xa_be_leaf_iv_ckey(cfg, dv)
        d_hit = (xa_be_leaf_rw_w2i_hit(an, idom, dbi, wm.get(dk), None) if (dk in wm) else None)
        if al_truthy(d_hit):
            return cons(sym("w2"), None)
        else:
            si = xa_be_leaf_rw_dop(ref, dv, "l.sar")
            v0 = (
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0))
                if (al_truthy(si) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3)))
                else None
            )
            sk = (xa_be_leaf_iv_ckey(cfg, v0) if al_truthy(v0) else None)
            if (al_truthy(sk) and
                (sk in wm) and
                al_truthy(xa_be_leaf_rw_w2i_hit(an, idom, dbi, wm.get(sk), True))):
                return cons(sym("w2"), True)
            else:
                return None

def xa_be_leaf_rw_w2i_hit(an, idom, dbi, es, need_z):
    if (es is None):
        return None
    elif al_truthy((
        lambda e:
            (
                (
                    True
                    if (not al_truthy(need_z))
                    else xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, nth(0, e), [sym("var"), nth(2, e)]))
                )
                if al_truthy(xa_be_leaf_iv_dom_p(idom, nth(1, e), dbi))
                else None
            )
    )(head(es))):
        return nth(0, head(es))
    else:
        return xa_be_leaf_rw_w2i_hit(an, idom, dbi, tail(es), need_z)

# Return the SOLE W2 witness block name `tn` for divisor dv at block dbn via `wm` (walks `idom` per candidate), or nil when 0 or >= 2.
def xa_be_leaf_rw_w2_sole_wm(ref, an, wm, dbn, dv):
    dbi = (None if al_eq(an, sym("fail")) else xa_be_leaf_iv_bidx(an, dbn))
    if (dbi is None):
        return None
    else:
        cfg = an.get("cfg")
        idom = an.get("idom")
        dk = xa_be_leaf_iv_ckey(cfg, dv)
        acc1 = (xa_be_leaf_rw_w2i_collect(an, idom, dbi, wm.get(dk), None, None) if (dk in wm) else None)
        if (pairp(acc1) and pairp(tail(acc1))):
            return None
        else:
            si = xa_be_leaf_rw_dop(ref, dv, "l.sar")
            v0 = (
                xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(si, 0))
                if (al_truthy(si) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3)))
                else None
            )
            sk = (xa_be_leaf_iv_ckey(cfg, v0) if al_truthy(v0) else None)
            acc2 = (
                xa_be_leaf_rw_w2i_collect(an, idom, dbi, wm.get(sk), True, acc1)
                if (al_truthy(sk) and (sk in wm))
                else acc1
            )
            if (pairp(acc2) and (tail(acc2) is None)):
                return head(acc2)
            else:
                return None

def xa_be_leaf_rw_w2i_collect(an, idom, dbi, es, need_z, acc):
    if ((es is None) or (pairp(acc) and pairp(tail(acc)))):
        return acc
    elif al_truthy((
        lambda e:
            (
                (
                    (
                        True
                        if (not al_truthy(need_z))
                        else xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, nth(0, e), [sym("var"), nth(2, e)]))
                    )
                    if al_truthy(xa_be_leaf_iv_dom_p(idom, nth(1, e), dbi))
                    else None
                )
                if (not al_truthy(member(nth(0, e), acc)))
                else None
            )
    )(head(es))):
        return xa_be_leaf_rw_w2i_collect(an, idom, dbi, tail(es), need_z, cons(nth(0, head(es)), acc))
    else:
        return xa_be_leaf_rw_w2i_collect(an, idom, dbi, tail(es), need_z, acc)

# Indexed W1/W2 divisor witness derivation using precomputed `wm`.
def xa_be_leaf_rw_div_wit_wm(ref, an, wm, dbn, i):
    op = (xa_be_leaf_rw_op(i) if al_truthy(i) else "")
    if (not (al_truthy(i) and
        al_truthy(xa_be_x64_leaf_in_p(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) and
        al_equal(xa_be_leaf_rw_dty(i), "i64"))):
        return None
    else:
        dvo = xa_be_leaf_rw_arg(i, 1)
        w1 = (
            pairp(dvo) and
            (
                al_eq(head(dvo), sym("imm-i")) and
                (numberp(nth(1, dvo)) and al_bool((not al_num_eq(tail(xa_be_leaf_iv_word(nth(1, dvo))), 0))))
            )
        )
        if al_truthy(w1):
            return cons(sym("w1"), tail(xa_be_leaf_iv_word(nth(1, dvo))))
        elif ((not al_eq(an, sym("fail"))) and al_truthy(xa_be_leaf_rw_vname(dvo))):
            return xa_be_leaf_rw_w2_wm(ref, an, wm, dbn, xa_be_leaf_rw_alias_src(ref, xa_be_leaf_rw_vname(dvo), 8))
        else:
            return None

# Shared W1/W2 divisor witness derivation for a 64-bit integer division instruction `i` in block `dbn` of `ref`:
# returns `('w1 . u)` (u nonzero normalized word), `('w2 . sar-p)`, or nil.
def xa_be_leaf_rw_div_wit(ref, an, dbn, i):
    op = (xa_be_leaf_rw_op(i) if al_truthy(i) else "")
    if (not (al_truthy(i) and
        al_truthy(xa_be_x64_leaf_in_p(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) and
        al_equal(xa_be_leaf_rw_dty(i), "i64"))):
        return None
    else:
        dvo = xa_be_leaf_rw_arg(i, 1)
        w1 = (
            pairp(dvo) and
            (
                al_eq(head(dvo), sym("imm-i")) and
                (numberp(nth(1, dvo)) and al_bool((not al_num_eq(tail(xa_be_leaf_iv_word(nth(1, dvo))), 0))))
            )
        )
        if al_truthy(w1):
            return cons(sym("w1"), tail(xa_be_leaf_iv_word(nth(1, dvo))))
        elif ((not al_eq(an, sym("fail"))) and al_truthy(xa_be_leaf_rw_vname(dvo))):
            return xa_be_leaf_rw_w2(ref, an, dbn, xa_be_leaf_rw_alias_src(ref, xa_be_leaf_rw_vname(dvo), 8))
        else:
            return None

# The divisor value itself through single-source block parameters (a non-entry parameter every incoming reference
# of which passes the same SSA value is that value).
def xa_be_leaf_rw_alias_src(ref, nm, fuel):
    d = xa_be_leaf_rw_def(ref, nm)
    src = (
        xa_be_leaf_rw_single_src(xa_be_leaf_rw_refs_to(ref, head(d)), xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(d))), nm, 0), None)
        if (al_truthy(d) and
            al_eq(tail(d), sym("param")) and
            (not al_equal(head(d), head(ref.get("order")))) and
            (fuel > 0))
        else None
    )
    if al_truthy(src):
        return xa_be_leaf_rw_alias_src(ref, src, al_wrap((fuel - 1)))
    else:
        return nm

def xa_be_leaf_rw_single_src(rs, j, acc):
    if (rs is None):
        return acc
    elif al_truthy((
        lambda a:
            ((al_bool((acc is None)) or al_equal(a, acc)) if al_truthy(a) else None)
    )(xa_be_leaf_rw_vname(nth(j, nth(2, head(rs)))))):
        return xa_be_leaf_rw_single_src(tail(rs), j, xa_be_leaf_rw_vname(nth(j, nth(2, head(rs)))))
    else:
        return None

# (R9) Strip every `"u32"` attribute from division dn and attach `(attr nz t)` only with a re-derived full-width
# witness (inherited `"nz"` is never trusted). Records the witness for the MIR verifier: `('w1 . u)` with u the
# normalized nonzero divisor word, or `('w2 . sar-p)`.
def xa_be_leaf_rw_r9(ref, dn):
    ra = xa_be_leaf_rw_an(ref)
    ref1 = head(ra)
    an = tail(ra)
    d = xa_be_leaf_rw_def(ref1, dn)
    i = (tail(d) if (al_truthy(d) and (not al_eq(tail(d), sym("param")))) else None)
    op = (xa_be_leaf_rw_op(i) if al_truthy(i) else "")
    if ((i is None) or
        (not al_truthy(xa_be_x64_leaf_in_p(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) or
        (not al_equal(xa_be_leaf_rw_dty(i), "i64"))):
        return sym("fail")
    else:
        wit = xa_be_leaf_rw_div_wit(ref1, an, head(d), i)
        as_ = xa_be_leaf_rw_attrs_rm(xa_air_inst_attrs(i), ["u32", "nz"])
        ni = xa_air_mk_inst(
            xa_air_inst_dsts(i),
            xa_air_inst_op(i),
            xa_air_inst_args(i),
            xa_air_inst_facts(i),
            xa_air_inst_src(i),
            (xa_append_fast(as_, [["nz", True]]) if al_truthy(wit) else as_)
        )
        return xa_be_leaf_rw_log(
            map_put(xa_be_leaf_rw_repl_inst(ref1, head(d), i, ni), "nz", map_put(({} if (ref1.get("nz") is None) else ref1.get("nz")), dn, (wit if al_truthy(wit) else sym("none")))),
            [sym("r9"), dn, (head(wit) if al_truthy(wit) else sym("none"))]
        )

