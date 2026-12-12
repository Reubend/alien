# [Alien pure view (python) | 49 fns, 0 structs | 0 effectful]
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

# Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1): tag-0 base and offset words, base
# `lo >= 8`, and an exact sum inside `[8, 2^63 - 8]` or a dominating positive `l.add` of congruent words.
def xa_be_leaf_rw_r3_safe_p(ref, an, m):
    ld = nth(5, m)
    lbn = head(xa_be_leaf_rw_def(ref, ld))
    ad = xa_be_leaf_rw_load_addr(ref, ld)
    cfg = an.get("cfg")
    pv = nth(7, m)
    ov = nth(8, m)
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
                        else al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, ad)), xa_be_leaf_iv_vkey(cfg, ovn))
                    )
                    if al_equal(xa_be_leaf_iv_ckey(cfg, nth(0, ad)), xa_be_leaf_iv_vkey(cfg, pvn))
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
                                                            al_equal(xa_be_leaf_iv_ckey(cfg, xa_be_leaf_rw_vname(b)), xa_be_leaf_iv_ckey(cfg, wo))
                                                            if al_truthy(xa_be_leaf_rw_vname(b))
                                                            else None
                                                        )
                                                    ))
                                                    else None
                                                )
                                                if al_equal(xa_be_leaf_iv_ckey(cfg, xa_be_leaf_rw_vname(a)), xa_be_leaf_iv_ckey(cfg, wp))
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
    ra = xa_be_leaf_rw_an(ref)
    ref1 = head(ra)
    an = tail(ra)
    m = (None if al_eq(an, sym("fail")) else xa_be_leaf_rw_r3_match(ref1, jn))
    r = (head(head(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref1, jn)))) if al_truthy(m) else None)
    pset = (xa_be_leaf_rw_pass_closure(ref1, [r]) if al_truthy(r) else None)
    cl = (
        xa_be_leaf_rw_r3_closure(ref1, pset, r, xa_be_leaf_rw_sites(ref1, r), None, None)
        if (al_truthy(m) and al_truthy(xa_be_leaf_rw_r3_safe_p(ref1, an, m)))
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
        ((bn in xa_be_leaf_rw_touched(ref1)) or al_truthy(xa_be_leaf_rw_nonpre_blk_p(b)))):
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

# W2 witness of divisor dv at block dbn: a surviving zero test `(l.ne x 0)` (true edge) / `(l.eq x 0)` (false edge)
# on dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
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
    op = (xa_be_leaf_rw_op(ci) if al_truthy(ci) else "")
    x = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
        if (al_truthy(ci) and
            (al_equal(op, "l.ne") or al_equal(op, "l.eq")) and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))
        else None
    )
    nz = (nth(1, (nth(1, ta) if al_equal(op, "l.ne") else nth(2, ta))) if al_truthy(x) else None)
    cfg = (None if al_eq(an, sym("fail")) else an.get("cfg"))
    si = xa_be_leaf_rw_dop(ref, dv, "l.sar")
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
        (al_equal(x, dv) or al_truthy(sar_p)) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, nz, tn, (1 if al_equal(op, "l.ne") else 2))) and
        al_truthy(xa_be_leaf_iv_bidx(an, nz)) and
        al_truthy(xa_be_leaf_iv_bidx(an, dbn)) and
        al_truthy(xa_be_leaf_iv_dom_p(an.get("idom"), xa_be_leaf_iv_bidx(an, nz), xa_be_leaf_iv_bidx(an, dbn)))):
        return cons(sym("w2"), sar_p)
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
        dvo = xa_be_leaf_rw_arg(i, 1)
        w1 = (
            pairp(dvo) and
            (
                al_eq(head(dvo), sym("imm-i")) and
                (numberp(nth(1, dvo)) and al_bool((not al_num_eq(tail(xa_be_leaf_iv_word(nth(1, dvo))), 0))))
            )
        )
        wit = (cons(sym("w1"), tail(xa_be_leaf_iv_word(nth(1, dvo)))) if al_truthy(w1) else (xa_be_leaf_rw_w2(ref1, an, head(d), xa_be_leaf_rw_alias_src(ref1, xa_be_leaf_rw_vname(dvo), 8)) if al_truthy(xa_be_leaf_rw_vname(dvo)) else None))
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

