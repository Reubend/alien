# [Alien pure view (python) | 146 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Chase the `h.refine`/`h.check` substitution map up to 64 hops to find the underlying SSA value name.
def xa_air_h2l_resolve_var(vn, subst, steps):
    if (steps >= 64):
        return vn
    else:
        nv = xa_sb_get_val(vn, subst)
        if (nv is None):
            return vn
        else:
            return xa_air_h2l_resolve_var(nv, subst, al_wrap((steps + 1)))

# Rewrite SSA variable arguments inside a `blk-ref` operand through the substitution map.
def xa_air_h2l_subst_blkref(opnd, subst):
    if (pairp(opnd) and al_eq(head(opnd), sym("blk-ref"))):
        args = nth(2, opnd)
        next = xa_air_h2l_subst_ops(args, subst)
        if al_eq(args, next):
            return opnd
        else:
            return [sym("blk-ref"), nth(1, opnd), next]
    else:
        return opnd

# Rewrite a single AIR operand, keeping the original record when an alias does not change it.
def xa_air_h2l_subst_op(opnd, subst):
    if (not pairp(opnd)):
        return opnd
    else:
        tag = head(opnd)
        if al_eq(tag, sym("var")):
            v = head(tail(opnd))
            root = xa_air_h2l_resolve_var(v, subst, 0)
            if al_eq(v, root):
                return opnd
            else:
                return [sym("var"), root]
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_h2l_subst_blkref(opnd, subst)
        elif al_eq(tag, sym("sw-arm")):
            ref = nth(2, opnd)
            next = xa_air_h2l_subst_blkref(ref, subst)
            if al_eq(ref, next):
                return opnd
            else:
                return [sym("sw-arm"), nth(1, opnd), next]
        else:
            return opnd

# Copy the checked prefix only after finding a changed operand.
# local
def xa_air_h2l_subst_prefix(ops, stop, acc):
    if al_eq(ops, stop):
        return acc
    else:
        return xa_air_h2l_subst_prefix(tail(ops), stop, cons(head(ops), acc))

# Rewrite the suffix once the first alias is found.
# local
def xa_air_h2l_subst_tail(ops, subst, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_h2l_subst_tail(tail(ops), subst, cons(xa_air_h2l_subst_op(head(ops), subst), acc))

# Find the first changed operand, returning the input list without allocation if nothing changes.
# local
def xa_air_h2l_subst_scan(ops, orig, subst):
    if (ops is None):
        return orig
    else:
        next = xa_air_h2l_subst_op(head(ops), subst)
        if al_eq(next, head(ops)):
            return xa_air_h2l_subst_scan(tail(ops), orig, subst)
        else:
            return xa_air_h2l_subst_tail(tail(ops), subst, cons(next, xa_air_h2l_subst_prefix(orig, ops, None)))

# Reuse the original operand list unless the refine/check map actually rewrites it.
def xa_air_h2l_subst_ops(ops, subst):
    if ((ops is None) or al_num_eq(al_len(subst), 0)):
        return ops
    else:
        return xa_air_h2l_subst_scan(ops, ops, subst)

# Direct runtime-mapped H ops (fallback for larger vec.new or ops without inline fast paths)
def xa_air_h2l_rt_op_name(op, args):
    if al_equal(op, "h.div"):
        return "rt_div2"
    elif al_equal(op, "h.mod"):
        return "rt_mod2"
    elif al_equal(op, "h.vec.len"):
        return "rt_b_vec_len"
    elif al_equal(op, "h.vec.new"):
        return "rt_b_vec"
    elif al_equal(op, "h.vec.ref"):
        return "rt_b_vec_ref"
    elif al_equal(op, "h.vec.set"):
        return "rt_b_vec_set"
    elif al_equal(op, "h.vec.set.reuse"):
        return "rt_fbip_vec_set"
    elif al_equal(op, "h.str.len"):
        return "rt_b_string_length"
    elif al_equal(op, "h.str.byte"):
        return "rt_b_char_code_at"
    elif al_equal(op, "h.str.cat"):
        if al_num_eq(xa_list_len(args), 2):
            return "rt_str_append2"
        else:
            return "rt_b_string_append"
    elif al_equal(op, "h.map.get"):
        return "rt_b_map_get"
    elif al_equal(op, "h.map.put"):
        return "rt_b_map_put"
    elif al_equal(op, "h.map.put.reuse"):
        return "rt_fbip_map_put"
    elif al_equal(op, "h.rev.reuse"):
        return "rt_fbip_reverse"
    elif al_equal(op, "h.f64.box"):
        return "rt_f64_box"
    elif al_equal(op, "h.f64.unbox"):
        return "rt_f64_unbox"
    elif al_equal(op, "h.fuel"):
        return "rt_sandbox_tick"
    else:
        return None

# Pair alloc / car / cdr
# Lower `h.cons` into a 24-byte `l.alloc` (header 6152), car/cdr stores at offsets 8 and 16, and tag-1
# pointer tagging.
def xa_air_h2l_emit_cons(a_op, b_op, dst, facts, attrs, st):
    pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", [[sym("imm-i"), 24], [sym("imm-i"), 6152]], st)
    p = head(pr)
    __th_1 = xa_air_h2l_emit(
        None,
        "l.store",
        [[sym("imm-type"), "val"], [sym("var"), p], [sym("imm-i"), 8], a_op],
        None,
        tail(pr)
    )
    __th_2 = xa_air_h2l_emit(
        None,
        "l.store",
        [[sym("imm-type"), "val"], [sym("var"), p], [sym("imm-i"), 16], b_op],
        None,
        __th_1
    )
    return xa_air_h2l_emit_facts(
        [[dst, "val"]],
        "l.tag",
        [[sym("var"), p], [sym("imm-i"), 1]],
        facts,
        attrs,
        __th_2
    )

# Lower `h.car`/`h.cdr` into a direct `l.load` when known-pair, a tag-1 trap-pair check when proven
# non-nil, otherwise check tag 1, return `nil` on `nil` (word 7), or trap `pair`.
def xa_air_h2l_emit_car_cdr(off, x_op, dst, known_pair, non_nil_p, st):
    if al_truthy(known_pair):
        return xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.load",
            [[sym("imm-type"), "val"], x_op, [sym("imm-i"), off]],
            None,
            st
        )
    elif al_truthy(non_nil_p):
        src = xa_air_h2l_st_src(st)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
        tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
        ipr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 1]], tail(tgr))
        brp = xa_air_h2l_fresh_blk(tail(ipr))
        pblk = head(brp)
        brt = xa_air_h2l_ensure_type_trap_blk("pair", src, tail(brp))
        tblk = head(brt)
        __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ipr), pblk, None, tblk, None, src), tail(brt))
        __th_2 = xa_air_h2l_finish_local_trap_blk("pair", tblk, src, __th_1)
        __th_3 = xa_air_h2l_open_blk(pblk, None, None, __th_2)
        return xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.load",
            [[sym("imm-type"), "val"], x_op, [sym("imm-i"), off]],
            None,
            __th_3
        )
    else:
        src = xa_air_h2l_st_src(st)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
        w = head(wr)
        tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7]], tail(wr))
        ipr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 1]], tail(tgr))
        brp = xa_air_h2l_fresh_blk(tail(ipr))
        pblk = head(brp)
        brc = xa_air_h2l_fresh_blk(tail(brp))
        cblk = head(brc)
        brn = xa_air_h2l_fresh_blk(tail(brc))
        nblk = head(brn)
        brt = xa_air_h2l_ensure_type_trap_blk("pair", src, tail(brn))
        tblk = head(brt)
        brj = xa_air_h2l_fresh_blk(tail(brt))
        jblk = head(brj)
        st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ipr), pblk, None, cblk, None, src), tail(brj))
        st2 = xa_air_h2l_open_blk(pblk, None, None, st1)
        lr = xa_air_h2l_emit_fresh("val", "l.load", [[sym("imm-type"), "val"], x_op, [sym("imm-i"), off]], st2)
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(lr)], src), tail(lr))
        st4 = xa_air_h2l_open_blk(cblk, None, ["cold"], st3)
        inr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), w], [sym("imm-i"), 7]], st4)
        st5 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(inr), nblk, None, tblk, None, src), tail(inr))
        st5b = xa_air_h2l_finish_local_trap_blk("pair", tblk, src, st5)
        st6 = xa_air_h2l_open_blk(nblk, None, ["cold"], st5b)
        rnr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], st6)
        __th_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(rnr)], src), tail(rnr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, __th_1)

# For a proven pair-or-nil, branch on nil alone and retain the nil result without touching memory.
def xa_air_h2l_emit_list_field(off, x_op, dst, st):
    src = xa_air_h2l_st_src(st)
    wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
    nr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
    p = xa_air_h2l_fresh_blk(tail(nr))
    n = xa_air_h2l_fresh_blk(tail(p))
    j = xa_air_h2l_fresh_blk(tail(n))
    ps = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(p), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nr), head(n), None, head(p), None, src), __th_1))
    )(tail(j))
    lr = xa_air_h2l_emit_fresh("val", "l.load", [[sym("imm-type"), "val"], x_op, [sym("imm-i"), off]], ps)
    ns = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(n), None, ["cold"], __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(j), [head(lr)], src), __th_1))
    )(tail(lr))
    nv = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], ns)
    __th_1 = tail(nv)
    __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(j), [head(nv)], src), __th_1)
    return xa_air_h2l_open_blk(head(j), [[dst, "val", None]], None, __th_2)

# Lower pair access without computing arithmetic metadata, selecting the weakest check needed by the operand facts.
def xa_air_h2l_lower_car_cdr(op, dsts, orig_args, args, attrs, valtbl, blocks, st):
    x = head(args)
    o = head(orig_args)
    kmap = xa_air_h2l_st_kmap(st)
    k = xa_air_v_get_attr(attrs, "k0")
    nn = al_bool((not (xa_air_v_get_attr(attrs, "non-nil") is None)))
    dst = (head(head(dsts)) if pairp(dsts) else None)
    off = (7 if al_equal(op, "h.car") else 15)
    xk = xa_air_h2l_op_known_kind(x, kmap, valtbl, blocks)
    kp = (
        True
        if al_equal(tail(k), "pair")
        else al_or(
            xa_air_h2l_op_is_kind_p(o, kmap, "pair"),
            lambda: xa_air_h2l_op_is_kind_p(x, kmap, "pair")
        )
    )
    kl = (
        (
            True
            if al_equal(tail(k), "list")
            else al_or(
                xa_air_h2l_op_is_kind_p(o, kmap, "list"),
                lambda: xa_air_h2l_op_is_kind_p(x, kmap, "list")
            )
        )
        if (not al_truthy(kp))
        else None
    )
    if ((not al_truthy(kp)) and
        (not al_truthy(kl)) and
        (not al_truthy(xa_air_h2l_kind_may_be_p(xk, "pair")))):
        if al_equal(xk, "nil"):
            return xa_air_h2l_emit_dst(dst, "val", "h.const", [[sym("imm-nil")]], None, st)
        else:
            return xa_air_h2l_emit_facts(
                dsts,
                "call.rt",
                [[sym("imm-sym"), ("rt_b_car" if al_equal(op, "h.car") else "rt_b_cdr")], x],
                None,
                attrs,
                st
            )
    elif (al_truthy(kl) and (not al_truthy(nn))):
        return xa_air_h2l_emit_list_field(off, x, dst, st)
    else:
        return xa_air_h2l_emit_car_cdr(off, x, dst, (kp if al_truthy(kp) else (nn if al_truthy(kl) else None)), nn, st)

# Lower `(at x i)` of unknown kind: a plain vector (tag 5, subtag 104) with a fixnum 0 <= i < len loads inline; any
# other value or index takes a cold `rt_b_at` call, so results and errors are unchanged.
def xa_air_h2l_emit_at_fast(x_op, i_op, const_k, known_fix, dst, st):
    src = xa_air_h2l_st_src(st)
    brs = xa_air_h2l_fresh_blk(st)
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], tail(brj))
    tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
    i5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5]], tail(tgr))
    brh = xa_air_h2l_fresh_blk(tail(i5r))
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brh), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), head(brh), None, sblk, None, src), __th_1))
    )(tail(brh))
    hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), -5]], st1)
    subr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248]], tail(hdrr))
    isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104]], tail(subr))
    brl = xa_air_h2l_fresh_blk(tail(isr))
    st2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brl), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), head(brl), None, sblk, None, src), __th_1))
    )(tail(brl))
    st3 = (
        st2
        if ((not (const_k is None)) or al_truthy(known_fix))
        else (
            lambda wir:
                (
                    lambda itr:
                        (
                            lambda ifr:
                                (
                                    lambda bri:
                                        (
                                            lambda __th_1:
                                                (
                                                    lambda __th_2:
                                                        xa_air_h2l_open_blk(head(bri), None, None, __th_2)
                                                )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), head(bri), None, sblk, None, src), __th_1))
                                        )(tail(bri))
                                )(xa_air_h2l_fresh_blk(tail(ifr)))
                        )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0]], tail(itr)))
                )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7]], tail(wir)))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [i_op], st2))
    )
    uir = (
        cons([sym("imm-i"), const_k], st3)
        if (not (const_k is None))
        else (
            lambda wir:
                (
                    lambda sr:
                        cons([sym("var"), head(sr)], tail(sr))
                )(xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3]], tail(wir)))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [i_op], st3))
    )
    ui_op = head(uir)
    lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 3]],
        tail(uir)
    )
    bndr = xa_air_h2l_emit_fresh("b1", "l.ult", [ui_op, [sym("var"), head(lr)]], tail(lr))
    brf = xa_air_h2l_fresh_blk(tail(bndr))
    st4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brf), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), head(brf), None, sblk, None, src), __th_1))
    )(tail(brf))
    er = (
        xa_air_h2l_emit_fresh(
            "val",
            "l.load",
            [[sym("imm-type"), "val"], x_op, [sym("imm-i"), (11 + (8 * const_k))]],
            st4
        )
        if (not (const_k is None))
        else xa_air_h2l_emit_fresh(
            "val",
            "l.loadx",
            [[sym("imm-type"), "val"], x_op, ui_op, [sym("imm-i"), 8], [sym("imm-i"), 11]],
            st4
        )
    )
    st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(er)], src), tail(er))
    st6 = xa_air_h2l_open_blk(sblk, None, ["cold"], st5)
    svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_at"], x_op, i_op], st6)
    st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st7)

# Emit the tag-5 and header-subtag `sub` checks on `x-op`, branching to `fail-blk` on a mismatch; returns the state
# positioned in the block where both checks passed.
def xa_air_h2l_emit_subtag_guard(x_op, sub, fail_blk, src, st):
    wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
    tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
    i5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5]], tail(tgr))
    brh = xa_air_h2l_fresh_blk(tail(i5r))
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brh), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), head(brh), None, fail_blk, None, src), __th_1))
    )(tail(brh))
    hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), -5]], st1)
    subr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248]], tail(hdrr))
    isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), sub]], tail(subr))
    brl = xa_air_h2l_fresh_blk(tail(isr))
    __th_1 = tail(brl)
    __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), head(brl), None, fail_blk, None, src), __th_1)
    return xa_air_h2l_open_blk(head(brl), None, None, __th_2)

# Emit the fixnum-tag check on `i-op`, branching to `fail-blk` otherwise; returns the state positioned in the block
# where it passed.
def xa_air_h2l_emit_fix_guard(i_op, fail_blk, src, st):
    wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [i_op], st)
    itr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7]], tail(wir))
    ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0]], tail(itr))
    bri = xa_air_h2l_fresh_blk(tail(ifr))
    __th_1 = tail(bri)
    __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), head(bri), None, fail_blk, None, src), __th_1)
    return xa_air_h2l_open_blk(head(bri), None, None, __th_2)

# Continue in a fresh block after a successful runtime guard, or branch to the shared fallback.
def xa_air_h2l_guard(cmp, args, fail, src, st):
    test = xa_air_h2l_emit_fresh("b1", cmp, args, st)
    next = xa_air_h2l_fresh_blk(tail(test))
    __th_1 = tail(next)
    __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(test), head(next), None, fail, None, src), __th_1)
    return xa_air_h2l_open_blk(head(next), None, None, __th_2)

# Guard an inline FFI base pointer (and optional byte offset) as fixnums with `wp > 0` (and `wp + wo > 0`),
# branching to `fail` on any edge case and returning `(cons ptr-var st)` in the open fast block.
# local
def xa_air_h2l_emit_ffi_ptr_guard(p_op, off_op, kp, koff, fail, src, st):
    s0 = (st if al_truthy(kp) else xa_air_h2l_emit_fix_guard(p_op, fail, src, st))
    wpr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [p_op], s0)
    s1 = xa_air_h2l_guard("l.gt", [[sym("var"), head(wpr)], [sym("imm-i"), 0]], fail, src, tail(wpr))
    if (off_op is None):
        sr = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(wpr)], [sym("imm-i"), 3]], s1)
        return xa_air_h2l_emit_fresh_attrs(
            "ptr",
            "l.i64.to.ptr",
            [[sym("var"), head(sr)]],
            [["cap", "ffi"]],
            tail(sr)
        )
    else:
        s2 = (s1 if al_truthy(koff) else xa_air_h2l_emit_fix_guard(off_op, fail, src, s1))
        wor = xa_air_h2l_emit_fresh("i64", "l.val.bits", [off_op], s2)
        sumr = xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), head(wpr)], [sym("var"), head(wor)]], tail(wor))
        s3 = xa_air_h2l_guard("l.gt", [[sym("var"), head(sumr)], [sym("imm-i"), 0]], fail, src, tail(sumr))
        sr = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(sumr)], [sym("imm-i"), 3]], s3)
        return xa_air_h2l_emit_fresh_attrs(
            "ptr",
            "l.i64.to.ptr",
            [[sym("var"), head(sr)]],
            [["cap", "ffi"]],
            tail(sr)
        )

# Guard inline FFI base pointer and byte offset as fixnums with `wp > 0` and `wp + wo > 0`, returning
# `(list base-ptr off-i64 st)` in the open fast block so LICM hoists `base-ptr` and `l.loadx`/`l.storex` fold constants.
# local
def xa_air_h2l_emit_ffi_base_off(p_op, off_op, kp, koff, fail, src, st):
    s0 = (st if al_truthy(kp) else xa_air_h2l_emit_fix_guard(p_op, fail, src, st))
    wpr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [p_op], s0)
    s1 = xa_air_h2l_guard("l.gt", [[sym("var"), head(wpr)], [sym("imm-i"), 0]], fail, src, tail(wpr))
    s2 = (s1 if al_truthy(koff) else xa_air_h2l_emit_fix_guard(off_op, fail, src, s1))
    wor = xa_air_h2l_emit_fresh("i64", "l.val.bits", [off_op], s2)
    sumr = xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), head(wpr)], [sym("var"), head(wor)]], tail(wor))
    s3 = xa_air_h2l_guard("l.gt", [[sym("var"), head(sumr)], [sym("imm-i"), 0]], fail, src, tail(sumr))
    br = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(wpr)], [sym("imm-i"), 3]], s3)
    pr = xa_air_h2l_emit_fresh_attrs(
        "ptr",
        "l.i64.to.ptr",
        [[sym("var"), head(br)]],
        [["cap", "ffi"]],
        tail(br)
    )
    or1 = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wor)], [sym("imm-i"), 3]], tail(pr))
    return [head(pr), head(or1), tail(or1)]

# True for an `ffi-read-f64` / `ffi-read-f32` call lowered inline to an unboxed `f64` join.
def xa_air_h2l_ffi_f64_read_p(cname, args, valtbl):
    return (
        (al_equal(cname, "rt_ffi_read_f64") or al_equal(cname, "rt_ffi_read_f32")) and
        (
            al_bool(al_num_eq(xa_list_len(args), 3)) and
            (
                al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")
            )
        )
    )

# True for an `ffi-write-f64` / `ffi-write-f32` call lowered inline as an unboxed `f64` consumer.
def xa_air_h2l_ffi_f64_write_p(cname, args, valtbl):
    return (
        (al_equal(cname, "rt_ffi_write_f64") or al_equal(cname, "rt_ffi_write_f32")) and
        (
            al_bool(al_num_eq(xa_list_len(args), 4)) and
            (
                al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                (
                    al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
                    al_equal(xa_air_v_op_type(nth(3, args), valtbl), "val")
                )
            )
        )
    )

# True for an `ffi-f64-dot-ptr` call lowered through `rt_ffi_f64_dot_ptr_u` to an unboxed `f64`.
def xa_air_h2l_ffi_f64_dot_p(cname, args, dst, valtbl):
    return (
        al_bool((not (dst is None))) and
        (
            al_equal(cname, "rt_ffi_f64_dot_ptr") and
            (
                al_bool(al_num_eq(xa_list_len(args), 4)) and
                (
                    al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                    (
                        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
                        al_equal(xa_air_v_op_type(nth(3, args), valtbl), "val")
                    )
                )
            )
        )
    )

# Lower `(ffi-read-f64 p off)` / `(ffi-read-f32 p off)` inline with canonical sandbox/address guards into an
# unboxed `f64` join (`cvtss2sd`/`fcvt` widens f32), eliding heap boxing for f64 consumers.
# local
def xa_air_h2l_emit_ffi_f64_read(f32_p, args, orig_args, valtbl, blocks, kmap, dst, facts, attrs, st0):
    src = xa_air_h2l_st_src(st0)
    slow = xa_air_h2l_fresh_blk(st0)
    fail = head(slow)
    join = xa_air_h2l_fresh_blk(tail(slow))
    sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        tail(join)
    )
    sbc = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(sbm)], [sym("imm-i"), 2]], tail(sbm))
    sbo = xa_air_h2l_fresh_blk(tail(sbc))
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(sbo), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(sbc), fail, None, head(sbo), None, src), __th_1))
    )(tail(sbo))
    kp = xa_air_h2l_arg_fix_p(1, None, orig_args, args, kmap, valtbl, blocks)
    koff = xa_air_h2l_arg_fix_p(2, None, orig_args, args, kmap, valtbl, blocks)
    bo = xa_air_h2l_emit_ffi_base_off(nth(1, args), nth(2, args), kp, koff, fail, src, s0)
    mty = ("f32" if al_truthy(f32_p) else "f64")
    lr = xa_air_h2l_emit_fresh(
        mty,
        "l.loadx",
        [
            [sym("imm-type"), mty],
            [sym("var"), nth(0, bo)],
            [sym("var"), nth(1, bo)],
            [sym("imm-i"), 1],
            [sym("imm-i"), 0]
        ],
        nth(2, bo)
    )
    fr = (
        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[sym("var"), head(lr)]], tail(lr))
        if al_truthy(f32_p)
        else lr
    )
    s1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(fr)], src), tail(fr))
    s2 = xa_air_h2l_open_blk(fail, None, ["cold"], s1)
    cattrs = ([["cap", "ffi"]] if (attrs is None) else attrs)
    cv = xa_air_h2l_emit_fresh_attrs("val", "call.rt", args, cattrs, s2)
    uv = xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(cv)]],
        tail(cv)
    )
    s3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(uv)], src), tail(uv))
    fvr = xa_air_h2l_fresh_val(s3)
    s4 = xa_air_h2l_open_blk(head(join), [[head(fvr), "f64", None]], None, tail(fvr))
    return tail(xa_air_h2l_box_f64_to(head(fvr), dst, facts, None, s4))

# Lower `(ffi-write-f64 p off v)` / `(ffi-write-f32 p off v)` inline, reading unboxed `f64` directly from
# `f64-unbox-map` (re-boxing only on the cold fallback for sandbox/OOB/BigInt/non-f64 values).
# local
def xa_air_h2l_emit_ffi_f64_write(f32_p, args, orig_args, valtbl, blocks, kmap, dst, attrs, st0):
    x_op = nth(3, args)
    uv_x = xa_air_h2l_lookup_unboxed_f64(x_op, st0)
    src = xa_air_h2l_st_src(st0)
    slow = xa_air_h2l_fresh_blk(st0)
    fail = head(slow)
    join = xa_air_h2l_fresh_blk(tail(slow))
    sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        tail(join)
    )
    sbc = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(sbm)], [sym("imm-i"), 2]], tail(sbm))
    sbo = xa_air_h2l_fresh_blk(tail(sbc))
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(sbo), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(sbc), fail, None, head(sbo), None, src), __th_1))
    )(tail(sbo))
    kp = xa_air_h2l_arg_fix_p(1, None, orig_args, args, kmap, valtbl, blocks)
    koff = xa_air_h2l_arg_fix_p(2, None, orig_args, args, kmap, valtbl, blocks)
    bo = xa_air_h2l_emit_ffi_base_off(nth(1, args), nth(2, args), kp, koff, fail, src, s0)
    kx = (True if (not (uv_x is None)) else xa_air_h2l_arg_kind_p(3, None, orig_args, args, kmap, "f64"))
    fr = xa_air_h2l_unbox_f64_chk(x_op, kx, fail, src, nth(2, bo))
    lane = (
        xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", [[sym("var"), head(fr)]], tail(fr))
        if al_truthy(f32_p)
        else fr
    )
    mty = ("f32" if al_truthy(f32_p) else "f64")
    s1 = xa_air_h2l_emit_facts(
        None,
        "l.storex",
        [
            [sym("imm-type"), mty],
            [sym("var"), nth(0, bo)],
            [sym("var"), nth(1, bo)],
            [sym("imm-i"), 1],
            [sym("imm-i"), 0],
            [sym("var"), head(lane)]
        ],
        None,
        None,
        tail(lane)
    )
    nr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], s1)
    s2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(nr)], src), tail(nr))
    s3 = xa_air_h2l_open_blk(fail, None, ["cold"], s2)
    cattrs = ([["cap", "ffi"]] if (attrs is None) else attrs)
    ret = (
        (
            lambda bx:
                xa_air_h2l_emit_fresh_attrs(
                    "val",
                    "call.rt",
                    [nth(0, args), nth(1, args), nth(2, args), [sym("var"), head(bx)]],
                    cattrs,
                    tail(bx)
                )
        )(xa_air_h2l_box_f64_to(uv_x, None, None, None, s3))
        if (not (uv_x is None))
        else xa_air_h2l_emit_fresh_attrs("val", "call.rt", args, cattrs, s3)
    )
    s4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(ret)], src), tail(ret))
    return xa_air_h2l_open_blk(head(join), [[dst, "val", None]], None, s4)

# Lower `(ffi-f64-dot-ptr a b n)` through its zero-alloc raw-f64 entry `rt_ffi_f64_dot_ptr_u`.
# local
def xa_air_h2l_emit_ffi_f64_dot(args, dst, facts, attrs, st):
    cattrs = ([["cap", "ffi"]] if (attrs is None) else attrs)
    ur = xa_air_h2l_emit_fresh_attrs(
        "f64",
        "call.rt",
        cons([sym("imm-sym"), "rt_ffi_f64_dot_ptr_u"], tail(args)),
        cattrs,
        st
    )
    return tail(xa_air_h2l_box_f64_to(head(ur), dst, facts, None, tail(ur)))

# Inline constant-length (`0 <= klen <= 64`) `ffi-memcpy` / `ffi-copy-at` into `l.memcpy` with canonical
# `(tc.load sandbox == 2)` and address guards, falling back to the cold runtime routine on edge cases.
# local
def xa_air_h2l_emit_ffi_copy(copy_at_p, args, orig_args, klen, valtbl, blocks, kmap, dst, attrs, st0):
    src = xa_air_h2l_st_src(st0)
    slow = xa_air_h2l_fresh_blk(st0)
    fail = head(slow)
    join = xa_air_h2l_fresh_blk(tail(slow))
    sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        tail(join)
    )
    sbc = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(sbm)], [sym("imm-i"), 2]], tail(sbm))
    sbo = xa_air_h2l_fresh_blk(tail(sbc))
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(sbo), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(sbc), fail, None, head(sbo), None, src), __th_1))
    )(tail(sbo))
    kd = xa_air_h2l_arg_fix_p(1, None, orig_args, args, kmap, valtbl, blocks)
    kdo = (
        xa_air_h2l_arg_fix_p(2, None, orig_args, args, kmap, valtbl, blocks)
        if al_truthy(copy_at_p)
        else None
    )
    ks = xa_air_h2l_arg_fix_p((3 if al_truthy(copy_at_p) else 2), None, orig_args, args, kmap, valtbl, blocks)
    kso = (
        xa_air_h2l_arg_fix_p(4, None, orig_args, args, kmap, valtbl, blocks)
        if al_truthy(copy_at_p)
        else None
    )
    dr = xa_air_h2l_emit_ffi_ptr_guard(nth(1, args), (nth(2, args) if al_truthy(copy_at_p) else None), kd, kdo, fail, src, s0)
    sr = xa_air_h2l_emit_ffi_ptr_guard(nth((3 if al_truthy(copy_at_p) else 2), args), (nth(4, args) if al_truthy(copy_at_p) else None), ks, kso, fail, src, tail(dr))
    s1 = (
        xa_air_h2l_emit_facts(
            None,
            "l.memcpy",
            [[sym("var"), head(dr)], [sym("var"), head(sr)], [sym("imm-i"), klen]],
            None,
            None,
            tail(sr)
        )
        if (klen > 0)
        else tail(sr)
    )
    res = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-i"), klen]], s1)
    s2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(res)], src), tail(res))
    s3 = xa_air_h2l_open_blk(fail, None, ["cold"], s2)
    ret = xa_air_h2l_emit_fresh_attrs(
        "val",
        "call.rt",
        args,
        ([["cap", "ffi"]] if (attrs is None) else attrs),
        s3
    )
    s4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(ret)], src), tail(ret))
    return xa_air_h2l_open_blk(head(join), [[dst, "val", None]], None, s4)

# Inline certified affine `strbuf-push-byte!` updates for writable builders with spare capacity (the nursery or
# current arena, or old space outside arenas: `xa-air-h2l-word-owner-guard`, the test the runtime appends apply).
# Frozen, full, sandboxed, and ill-typed calls branch to the cold `rt_fbip_strbuf_push_byte` slow path. The byte's
# fixnum check (skipped when `kf` proves it) comes first and the builder's tag and subtag guards are skipped when
# `ksb` proves it a builder, so the sandbox check heads the checks the writable-flag pass (xa-air-opt-pwf-fn) elides.
# local
def xa_air_h2l_emit_strbuf_push_byte(args, kf, ksb, dst, st):
    sb_op = nth(1, args)
    b_op = nth(2, args)
    src = xa_air_h2l_st_src(st)
    slow = xa_air_h2l_fresh_blk(st)
    fail = head(slow)
    join = xa_air_h2l_fresh_blk(tail(slow))
    sf = (tail(join) if al_truthy(kf) else xa_air_h2l_emit_fix_guard(b_op, fail, src, tail(join)))
    sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        sf
    )
    s0 = xa_air_h2l_guard("l.ne", [[sym("var"), head(sbm)], [sym("imm-i"), 2]], fail, src, tail(sbm))
    s2 = (s0 if al_truthy(ksb) else xa_air_h2l_emit_subtag_guard(sb_op, 208, fail, src, s0))
    s3 = xa_air_h2l_word_owner_guard(sb_op, fail, src, s2)
    nr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], sb_op, [sym("imm-i"), 3]], s3)
    capr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], sb_op, [sym("imm-i"), 11]],
        tail(nr)
    )
    s4 = xa_air_h2l_guard("l.ult", [[sym("var"), head(nr)], [sym("var"), head(capr)]], fail, src, tail(capr))
    bw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [b_op], s4)
    raw = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(bw)], [sym("imm-i"), 3]], tail(bw))
    b8 = xa_air_h2l_emit_fresh(
        "i8",
        "l.trunc",
        [[sym("imm-type"), "i8"], [sym("var"), head(raw)]],
        tail(raw)
    )
    s5 = xa_air_h2l_emit_facts(
        None,
        "l.storex",
        [
            [sym("imm-type"), "i8"],
            sb_op,
            [sym("var"), head(nr)],
            [sym("imm-i"), 1],
            [sym("imm-i"), 19],
            [sym("var"), head(b8)]
        ],
        None,
        None,
        tail(b8)
    )
    n1 = xa_air_h2l_emit_fresh("i64", "l.add", [[sym("var"), head(nr)], [sym("imm-i"), 1]], s5)
    s6 = xa_air_h2l_emit_facts(
        None,
        "l.store",
        [[sym("imm-type"), "i64"], sb_op, [sym("imm-i"), 3], [sym("var"), head(n1)]],
        None,
        None,
        tail(n1)
    )
    s7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [xa_air_v_op_arg1(sb_op)], src), s6)
    s8 = xa_air_h2l_open_blk(fail, None, ["cold"], s7)
    ret = xa_air_h2l_emit_fresh("val", "call.rt", args, s8)
    s9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), [head(ret)], src), tail(ret))
    return xa_air_h2l_open_blk(head(join), [[dst, "val", None]], None, s9)

# Lower a length read whose exact value a dominating fact proved (a `len == N` guard edge, or an
# `h.vec.new` of `N` elements) as that fixnum constant: no header load at all. Alien vectors never change
# length, so the fact holds for every later read of the same value.
def xa_air_h2l_emit_const_len(nlen, dst, st):
    return xa_air_h2l_emit_dst(dst, "val", "h.const", [[sym("imm-i"), nlen]], None, st)

# Lower the length of a typed vector or map (`rt_b_len` on a known one, `rt_b_i64_vec_len`, `rt_b_f64_vec_len`) inline
# as the element count at +3, the runtime's own formula. Unless `known`, the tag-5/subtag-`sub` check comes first and a
# mismatch calls `rtn` (cold) for its result or error.
def xa_air_h2l_emit_tvec_len(x_op, sub, known, rtn, dst, st):
    if al_truthy(known):
        lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 3]], st)
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3]], tail(lr))
        return xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
    else:
        src = xa_air_h2l_st_src(st)
        brs = xa_air_h2l_fresh_blk(st)
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        st1 = xa_air_h2l_emit_subtag_guard(x_op, sub, sblk, src, tail(brj))
        lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 3]], st1)
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3]], tail(lr))
        fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
        st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
        st3 = xa_air_h2l_open_blk(sblk, None, ["cold"], st2)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], x_op], st3)
        st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st4)

# True when argument `j` of an instruction is known to have `kind`: its `kJ` attribute value `ak`, or the kind map
# entry of the operand before or after substitution.
def xa_air_h2l_arg_kind_p(j, ak, orig_args, args, kmap, kind):
    return (
        True
        if al_equal(ak, kind)
        else al_or(
            (
                xa_air_h2l_op_is_kind_p(nth(j, orig_args), kmap, kind)
                if (j < xa_list_len(orig_args))
                else None
            ),
            lambda: (xa_air_h2l_op_is_kind_p(nth(j, args), kmap, kind) if (j < xa_list_len(args)) else None)
        )
    )

# Header subtag of a typed vector or map kind whose length `rt_b_len` reads at +3, else nil.
def xa_air_h2l_tlen_subtag(k):
    if al_equal(k, "i64-vec"):
        return 136
    elif al_equal(k, "f64-vec"):
        return 56
    elif al_equal(k, "f32-vec"):
        return 88
    elif al_equal(k, "i32-vec"):
        return 184
    elif al_equal(k, "u8-vec"):
        return 248
    elif al_equal(k, "map"):
        return 168
    else:
        return None

# Proven typed vector or map kind (`xa-air-h2l-tlen-subtag`) of argument `j`, else nil.
def xa_air_h2l_arg_tlen_kind(j, ak, orig_args, args, kmap):
    oa = (nth(j, orig_args) if (j < xa_list_len(orig_args)) else None)
    a = (nth(j, args) if (j < xa_list_len(args)) else None)
    ko = (
        xa_sb_get_val(xa_air_v_op_arg1(oa), kmap)
        if ((not (oa is None)) and al_eq(xa_air_v_op_tag(oa), sym("var")))
        else None
    )
    ka = (
        xa_sb_get_val(xa_air_v_op_arg1(a), kmap)
        if ((not (a is None)) and al_eq(xa_air_v_op_tag(a), sym("var")))
        else None
    )
    if (not (xa_air_h2l_tlen_subtag(ak) is None)):
        return ak
    elif (not (xa_air_h2l_tlen_subtag(ko) is None)):
        return ko
    elif (not (xa_air_h2l_tlen_subtag(ka) is None)):
        return ka
    else:
        return None

# Lower `(nth k lst)` for a constant 0 <= k <= 3 inline: k pair-guarded cdr steps then a pair-guarded car, any
# non-pair yielding nil, exactly rt_b_nth's walk for a non-negative fixnum index; no allocation or call.
def xa_air_h2l_emit_nth(k, lst_op, dst, st):
    src = xa_air_h2l_st_src(st)
    brn = xa_air_h2l_fresh_blk(st)
    nblk = head(brn)
    brj = xa_air_h2l_fresh_blk(tail(brn))
    jblk = head(brj)
    r = xa_air_h2l_nth_steps(k, lst_op, nblk, src, tail(brj))
    lr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], head(r), [sym("imm-i"), 7]],
        tail(r)
    )
    st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(lr)], src), tail(lr))
    st2 = xa_air_h2l_open_blk(nblk, None, None, st1)
    rnr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], st2)
    __th_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(rnr)], src), tail(rnr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, __th_1)

# Emit the pair guard on `cur-op` (a non-pair jumps to `nblk`) and, while `k` > 0, a cdr step; returns the operand
# known to be a pair, with the state positioned after its guard.
def xa_air_h2l_nth_steps(k, cur_op, nblk, src, st):
    wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [cur_op], st)
    tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
    ipr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 1]], tail(tgr))
    brp = xa_air_h2l_fresh_blk(tail(ipr))
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brp), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ipr), head(brp), None, nblk, None, src), __th_1))
    )(tail(brp))
    if al_num_eq(k, 0):
        return cons(cur_op, st1)
    else:
        dr = xa_air_h2l_emit_fresh("val", "l.load", [[sym("imm-type"), "val"], cur_op, [sym("imm-i"), 15]], st1)
        return xa_air_h2l_nth_steps(al_wrap((k - 1)), [sym("var"), head(dr)], nblk, src, tail(dr))

# Inline vec.new / vec.len / vec.ref / str.len / str.byte
# Emit sequential `l.store` instructions writing vector element operands at byte offsets `16 + 8*i`.
def xa_air_h2l_store_vec_elems(p, elems, idx, st):
    if (elems is None):
        return st
    else:
        st1 = xa_air_h2l_emit(
            None,
            "l.store",
            [
                [sym("imm-type"), "val"],
                [sym("var"), p],
                [sym("imm-i"), al_wrap((16 + al_wrap((idx * 8))))],
                head(elems)
            ],
            None,
            st
        )
        return xa_air_h2l_store_vec_elems(p, tail(elems), al_wrap((idx + 1)), st1)

# Lower small `h.vec.new` (<= 12 elems) inline via `l.alloc` (subtag 104), length store at offset 8,
# element stores, and tag 5.
def xa_air_h2l_emit_vec_new(args, dst, facts, attrs, st):
    n = xa_list_len(args)
    totb = al_wrap((16 + al_wrap((n * 8))))
    hdr = al_wrap((al_wrap((totb * 256)) + 104))
    pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", [[sym("imm-i"), totb], [sym("imm-i"), hdr]], st)
    p = head(pr)
    __th_1 = xa_air_h2l_emit(
        None,
        "l.store",
        [[sym("imm-type"), "i64"], [sym("var"), p], [sym("imm-i"), 8], [sym("imm-i"), n]],
        None,
        tail(pr)
    )
    __th_2 = xa_air_h2l_store_vec_elems(p, args, 0, __th_1)
    return xa_air_h2l_emit_facts(
        [[dst, "val"]],
        "l.tag",
        [[sym("var"), p], [sym("imm-i"), 5]],
        facts,
        attrs,
        __th_2
    )

# Lower `rt_b_numberp` inline as `(tag == 0 || tag == 6)` (fixnum or bigint, excluding f64) into a
# boolean `val` via `l.select` so AIR-L jump-threading eliminates the select in branch positions.
def xa_air_h2l_emit_numberp(x_op, dst, st):
    src = xa_air_h2l_st_src(st)
    wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
    tr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
    tg = head(tr)
    f0r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 0]], tail(tr))
    is0 = head(f0r)
    br6 = xa_air_h2l_fresh_blk(tail(f0r))
    b6 = head(br6)
    brj = xa_air_h2l_fresh_blk(tail(br6))
    jblk = head(brj)
    st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(is0, jblk, [is0], b6, None, src), tail(brj))
    st2 = xa_air_h2l_open_blk(b6, None, None, st1)
    f6r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), tg], [sym("imm-i"), 6]], st2)
    st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(f6r)], src), tail(f6r))
    vr = xa_air_h2l_fresh_val(st3)
    rv = head(vr)
    st4 = xa_air_h2l_open_blk(jblk, [[rv, "b1", None]], None, tail(vr))
    tvr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-t")]], st4)
    nvr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], tail(tvr))
    return xa_air_h2l_emit_dst(
        dst,
        "val",
        "l.select",
        [[sym("var"), rv], [sym("var"), head(tvr)], [sym("var"), head(nvr)]],
        None,
        tail(nvr)
    )

# Lower `h.vec.len` inline for known `h.vec.new` (direct load), known `vec` (subtag 104 vs raw-struct
# 120/152 with zero runtime fallback), or general values falling back to `rt_b_vec_len`. A raw struct's length is its
# header size minus 8 (a multiple of 8, so already the tagged fixnum), but only the backend's `and -8` of an untagged
# `l.fix.word` shows that to the MIR verifier (no `tag0`): kept in a callee-saved GC root across a call, a
# `tag0`-trusted size fails R1 there (a newtype over a vector reaches these paths).
def xa_air_h2l_emit_vec_len(v_op, dst, known_vec_new, known_vec, st):
    if al_truthy(known_vec_new):
        lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]], st)
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3]], tail(lr))
        return xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
    elif al_truthy(known_vec):
        src = xa_air_h2l_st_src(st)
        hr = xa_air_h2l_vs_hdr(v_op, st)
        isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(hr)], [sym("imm-i"), 104]], tail(hr))
        brf = xa_air_h2l_fresh_blk(tail(isr))
        fblk = head(brf)
        brrb = xa_air_h2l_fresh_blk(tail(brf))
        rblk = head(brrb)
        brj = xa_air_h2l_fresh_blk(tail(brrb))
        jblk = head(brj)
        st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), fblk, None, rblk, None, src), tail(brj))
        st2 = xa_air_h2l_open_blk(fblk, None, None, st1)
        lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]], st2)
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3]], tail(lr))
        fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
        st4 = xa_air_h2l_open_blk(rblk, None, ["cold"], st3)
        hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), -5]], st4)
        szr = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(hdrr)], [sym("imm-i"), 8]], tail(hdrr))
        sub8 = xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("var"), head(szr)], [sym("imm-i"), 8]], tail(szr))
        fwr0 = xa_air_h2l_emit_fresh("val", "l.fix.word", [[sym("var"), head(sub8)]], tail(sub8))
        st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr0)], src), tail(fwr0))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st5)
    else:
        src = xa_air_h2l_st_src(st)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [v_op], st)
        tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
        i5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5]], tail(tgr))
        brh = xa_air_h2l_fresh_blk(tail(i5r))
        hblk = head(brh)
        brr = xa_air_h2l_fresh_blk(tail(brh))
        rcblk = head(brr)
        brr2 = xa_air_h2l_fresh_blk(tail(brr))
        rc2blk = head(brr2)
        brrb = xa_air_h2l_fresh_blk(tail(brr2))
        rblk = head(brrb)
        brf = xa_air_h2l_fresh_blk(tail(brrb))
        fblk = head(brf)
        brs = xa_air_h2l_fresh_blk(tail(brf))
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), hblk, None, sblk, None, src), tail(brj))
        st2 = xa_air_h2l_open_blk(hblk, None, None, st1)
        hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), -5]], st2)
        subr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248]], tail(hdrr))
        isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104]], tail(subr))
        st2a = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), fblk, None, rcblk, None, src), tail(isr))
        st2b = xa_air_h2l_open_blk(rcblk, None, None, st2a)
        i120r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 120]], st2b)
        st2b2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i120r), rblk, None, rc2blk, None, src), tail(i120r))
        st2b3 = xa_air_h2l_open_blk(rc2blk, None, None, st2b2)
        i152r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 152]], st2b3)
        st2c = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i152r), rblk, None, sblk, None, src), tail(i152r))
        st2d = xa_air_h2l_open_blk(rblk, None, None, st2c)
        szr = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(hdrr)], [sym("imm-i"), 8]], st2d)
        sub8 = xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("var"), head(szr)], [sym("imm-i"), 8]], tail(szr))
        fwr0 = xa_air_h2l_emit_fresh("val", "l.fix.word", [[sym("var"), head(sub8)]], tail(sub8))
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr0)], src), tail(fwr0))
        st4 = xa_air_h2l_open_blk(fblk, None, None, st3)
        lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]], st4)
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3]], tail(lr))
        fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
        st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
        st6 = xa_air_h2l_open_blk(sblk, None, ["cold"], st5)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_vec_len"], v_op], st6)
        st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st7)

# Re-box an unboxed `i64` index operand as a tagged fixnum `val` for slow-path runtime calls, clamping
# overflowing indices out of bounds.
def xa_air_h2l_box_i64_idx(idx_op, st):
    if al_eq(xa_air_v_op_tag(idx_op), sym("imm-i")):
        n = xa_air_v_op_arg1(idx_op)
        sn = (
            n
            if (numberp(n) and (not f64p(n)) and al_truthy(xa_air_l_fixnum_fits(n)))
            else 1152921504606846975
        )
        cr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-i"), sn]], st)
        return cons([sym("var"), head(cr)], tail(cr))
    else:
        shvr = xa_air_h2l_fresh_val(st)
        ovvr = xa_air_h2l_fresh_val(tail(shvr))
        st1 = xa_air_h2l_emit(
            [[head(shvr), "i64"], [head(ovvr), "b1"]],
            "l.mul.ovf",
            [idx_op, [sym("imm-i"), 8]],
            None,
            tail(ovvr)
        )
        selr = xa_air_h2l_emit_fresh(
            "i64",
            "l.select",
            [[sym("var"), head(ovvr)], [sym("imm-i"), 9223372036854775800], [sym("var"), head(shvr)]],
            st1
        )
        fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            [[sym("var"), head(selr)]],
            [["tag0", True]],
            tail(selr)
        )
        return cons([sym("var"), head(fwr)], tail(fwr))

# True when `idx-op` is a proven non-negative fixnum (constant `>= 0` or `(range lo hi)` fact with `lo >= 0`),
# so any OOB `vec-ref` on plain subtag-104 `vec` is always a fatal `bounds` trap with zero `rt_b_vec_ref` call.
# local
def xa_air_h2l_facts_nonneg_p(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        pairp(tail(head(fs))) and
        numberp(nth(1, head(fs))) and
        (not f64p(nth(1, head(fs)))) and
        (nth(1, head(fs)) >= 0)):
        return True
    else:
        return xa_air_h2l_facts_nonneg_p(tail(fs))

# If `v-op` is defined by `(h.const (data NAME))` referencing a static subtag-104 `vec` literal in `data-map`,
# returns `(cons vlen all-fix-p)`, else nil.
# local
def xa_air_h2l_const_vec_info(v_op, valtbl, blocks, st):
    if (not al_eq(xa_air_v_op_tag(v_op), sym("var"))):
        return None
    else:
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(v_op), valtbl)
        if ((ve is None) or (not al_equal(str(nth(5, ve)), "h.const"))):
            return None
        else:
            ins = xa_air_v_inst_at(xa_air_blk_insts(al_vec_ref(blocks, nth(3, ve))), nth(4, ve))
            args = xa_air_inst_args(ins)
            if (not (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")))):
                return None
            else:
                dn = str(xa_air_v_op_arg1(head(args)))
                dm = xa_air_h2l_st_dkmap(st)
                vl = xa_sb_get_val(("$vl:" + dn), dm)
                if (vl is None):
                    return None
                else:
                    return cons(vl, al_bool((not (xa_sb_get_val(("$vf:" + dn), dm) is None))))

# True when `idx-op` is produced by `h.str.byte` (always a fixnum byte in `0..255`).
# local
def xa_air_h2l_str_byte_idx_p(idx_op, valtbl):
    return (
        (
            lambda ve:
                (al_bool((not (ve is None))) and al_equal(str(nth(5, ve)), "h.str.byte"))
        )(xa_air_v_val_entry(xa_air_v_op_arg1(idx_op), valtbl))
        if al_eq(xa_air_v_op_tag(idx_op), sym("var"))
        else None
    )

# True when `idx-op` carries a proven non-negative range fact, is produced by `h.str.byte`, or is a non-negative const.
# local
def xa_air_h2l_idx_nonneg_p(idx_op, const_k, valtbl):
    return (
        True
        if (not (const_k is None))
        else al_or(
            xa_air_h2l_str_byte_idx_p(idx_op, valtbl),
            lambda: (
                xa_air_h2l_facts_nonneg_p(xa_air_v_val_facts(xa_air_v_op_arg1(idx_op), valtbl))
                if al_eq(xa_air_v_op_tag(idx_op), sym("var"))
                else None
            )
        )
    )

# Lower `h.vec.ref` into inline tag/subtag/bounds checks and `l.load`/`l.loadx` (emitting a single `l.load`/`l.loadx`
# with zero extra blocks when known plain subtag-104 vec + proven in-bounds index, skipping tag-5 checks when
# `known-vec`, trapping `bounds` directly for proven non-negative OOB, and omitting cold `rt_b_vec_ref` when unreachable).
def xa_air_h2l_emit_vec_ref(v_op, idx_op, is_i64_idx, known_fix_idx, nonneg_idx, known_vec_new, known_vec, const_k, cvi_inb, cvi_fix, dst, st):
    inb = (
        cvi_inb
        if al_truthy(cvi_inb)
        else (
            xa_air_h2l_vs_inb_p(dst, st)
            if ((not (const_k is None)) or (not al_truthy(is_i64_idx)))
            else None
        )
    )
    efacts = (["fix"] if al_truthy(cvi_fix) else None)
    if (al_truthy(known_vec_new) and al_truthy(inb) and (not (const_k is None))):
        return xa_air_h2l_emit_facts(
            [[dst, "val"]],
            "l.load",
            [[sym("imm-type"), "val"], v_op, [sym("imm-i"), (11 + (8 * const_k))]],
            efacts,
            None,
            st
        )
    elif (al_truthy(known_vec_new) and
        al_truthy(inb) and
        (al_truthy(is_i64_idx) or al_truthy(known_fix_idx))):
        uir = (
            cons(idx_op, st)
            if al_truthy(is_i64_idx)
            else (
                lambda wir:
                    cons([sym("var"), head(wir)], tail(wir))
            )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx_op], st))
        )
        return xa_air_h2l_emit_facts(
            [[dst, "val"]],
            "l.loadx",
            [
                [sym("imm-type"), "val"],
                v_op,
                head(uir),
                [sym("imm-i"), (8 if al_truthy(is_i64_idx) else 1)],
                [sym("imm-i"), 11]
            ],
            efacts,
            None,
            tail(uir)
        )
    else:
        src = xa_air_h2l_st_src(st)
        has_const_k = al_bool((not (const_k is None)))
        idx_known = (
            is_i64_idx
            if al_truthy(is_i64_idx)
            else (known_fix_idx if al_truthy(known_fix_idx) else has_const_k)
        )
        nn_trap = (idx_known if al_truthy(nonneg_idx) else None)
        no_sblk = al_or(
            (nn_trap if al_truthy(known_vec_new) else None),
            lambda: (
                (al_bool(al_num_eq(const_k, 0)) if al_truthy(has_const_k) else None)
                if al_truthy(known_vec)
                else None
            )
        )
        brf = xa_air_h2l_fresh_blk(st)
        fblk = head(brf)
        brs = (cons(None, tail(brf)) if al_truthy(no_sblk) else xa_air_h2l_fresh_blk(tail(brf)))
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        st1 = tail(brj)
        st4 = ((
            st1
            if al_truthy(idx_known)
            else (
                lambda brl:
                    (
                        lambda lblk:
                            (
                                lambda wir:
                                    (
                                        lambda itr:
                                            (
                                                lambda ifr:
                                                    (
                                                        lambda s0:
                                                            xa_air_h2l_open_blk(lblk, None, None, s0)
                                                    )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr)))
                                            )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0]], tail(itr)))
                                    )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7]], tail(wir)))
                            )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx_op], tail(brl)))
                    )(head(brl))
            )(xa_air_h2l_fresh_blk(st1))
        ) if al_truthy(known_vec_new) else ((
            lambda brl:
                (
                    lambda lblk:
                        (
                            lambda hr:
                                (
                                    lambda isr:
                                        (
                                            lambda s2:
                                                xa_air_h2l_open_blk(lblk, None, None, s2)
                                        )(((
                                                lambda br0:
                                                    (
                                                        lambda r0blk:
                                                            (
                                                                lambda s2a:
                                                                    (
                                                                        lambda s2d:
                                                                            (
                                                                                lambda er0:
                                                                                    xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(er0)], src), tail(er0))
                                                                            )(xa_air_h2l_emit_fresh("val", "l.load", [[sym("imm-type"), "val"], v_op, [sym("imm-i"), 3]], s2d))
                                                                    )(xa_air_h2l_open_blk(r0blk, None, ["cold"], s2a))
                                                            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), lblk, None, r0blk, None, src), tail(br0)))
                                                    )(head(br0))
                                            )(xa_air_h2l_fresh_blk(tail(isr))) if (al_truthy(has_const_k) and al_num_eq(const_k, 0)) else (xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), lblk, None, sblk, None, src), tail(isr)) if al_truthy(idx_known) else (
                                                lambda brix:
                                                    (
                                                        lambda ixblk:
                                                            (
                                                                lambda s2a:
                                                                    (
                                                                        lambda s2b:
                                                                            (
                                                                                lambda wir:
                                                                                    (
                                                                                        lambda itr:
                                                                                            (
                                                                                                lambda ifr:
                                                                                                    xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr))
                                                                                            )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0]], tail(itr)))
                                                                                    )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7]], tail(wir)))
                                                                            )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx_op], s2b))
                                                                    )(xa_air_h2l_open_blk(ixblk, None, None, s2a))
                                                            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), ixblk, None, sblk, None, src), tail(brix)))
                                                    )(head(brix))
                                            )(xa_air_h2l_fresh_blk(tail(isr))))))
                                )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(hr)], [sym("imm-i"), 104]], tail(hr)))
                        )(xa_air_h2l_vs_hdr(v_op, tail(brl)))
                )(head(brl))
        )(xa_air_h2l_fresh_blk(st1)) if al_truthy(known_vec) else (
            lambda wr:
                (
                    lambda tgr:
                        (
                            lambda i5r:
                                (
                                    lambda brh:
                                        (
                                            lambda hblk:
                                                (
                                                    lambda brl:
                                                        (
                                                            lambda lblk:
                                                                (
                                                                    lambda s0:
                                                                        (
                                                                            lambda s1:
                                                                                (
                                                                                    lambda hdrr:
                                                                                        (
                                                                                            lambda subr:
                                                                                                (
                                                                                                    lambda isr:
                                                                                                        (
                                                                                                            lambda s2:
                                                                                                                xa_air_h2l_open_blk(lblk, None, None, s2)
                                                                                                        )(((
                                                                                                                lambda brr:
                                                                                                                    (
                                                                                                                        lambda rchk_blk:
                                                                                                                            (
                                                                                                                                lambda brr2:
                                                                                                                                    (
                                                                                                                                        lambda rchk2_blk:
                                                                                                                                            (
                                                                                                                                                lambda br0:
                                                                                                                                                    (
                                                                                                                                                        lambda r0blk:
                                                                                                                                                            (
                                                                                                                                                                lambda s2a:
                                                                                                                                                                    (
                                                                                                                                                                        lambda s2b:
                                                                                                                                                                            (
                                                                                                                                                                                lambda i120r:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda s2b2:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda s2b3:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda i152r:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda s2c:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda s2d:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda er0:
                                                                                                                                                                                                                                    xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(er0)], src), tail(er0))
                                                                                                                                                                                                                            )(xa_air_h2l_emit_fresh("val", "l.load", [[sym("imm-type"), "val"], v_op, [sym("imm-i"), 3]], s2d))
                                                                                                                                                                                                                    )(xa_air_h2l_open_blk(r0blk, None, None, s2c))
                                                                                                                                                                                                            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i152r), r0blk, None, sblk, None, src), tail(i152r)))
                                                                                                                                                                                                    )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 152]], s2b3))
                                                                                                                                                                                            )(xa_air_h2l_open_blk(rchk2_blk, None, None, s2b2))
                                                                                                                                                                                    )(xa_air_h2l_close_blk(
                                                                                                                                                                                            xa_air_h2l_br_term(head(i120r), r0blk, None, rchk2_blk, None, src),
                                                                                                                                                                                            tail(i120r)
                                                                                                                                                                                        ))
                                                                                                                                                                            )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 120]], s2b))
                                                                                                                                                                    )(xa_air_h2l_open_blk(rchk_blk, None, None, s2a))
                                                                                                                                                            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), lblk, None, rchk_blk, None, src), tail(br0)))
                                                                                                                                                    )(head(br0))
                                                                                                                                            )(xa_air_h2l_fresh_blk(tail(brr2)))
                                                                                                                                    )(head(brr2))
                                                                                                                            )(xa_air_h2l_fresh_blk(tail(brr)))
                                                                                                                    )(head(brr))
                                                                                                            )(xa_air_h2l_fresh_blk(tail(isr))) if (al_truthy(has_const_k) and al_num_eq(const_k, 0)) else (xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), lblk, None, sblk, None, src), tail(isr)) if al_truthy(idx_known) else (
                                                                                                                lambda brix:
                                                                                                                    (
                                                                                                                        lambda ixblk:
                                                                                                                            (
                                                                                                                                lambda s2a:
                                                                                                                                    (
                                                                                                                                        lambda s2b:
                                                                                                                                            (
                                                                                                                                                lambda wir:
                                                                                                                                                    (
                                                                                                                                                        lambda itr:
                                                                                                                                                            (
                                                                                                                                                                lambda ifr:
                                                                                                                                                                    xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr))
                                                                                                                                                            )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(itr)], [sym("imm-i"), 0]], tail(itr)))
                                                                                                                                                    )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wir)], [sym("imm-i"), 7]], tail(wir)))
                                                                                                                                            )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx_op], s2b))
                                                                                                                                    )(xa_air_h2l_open_blk(ixblk, None, None, s2a))
                                                                                                                            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), ixblk, None, sblk, None, src), tail(brix)))
                                                                                                                    )(head(brix))
                                                                                                            )(xa_air_h2l_fresh_blk(tail(isr))))))
                                                                                                )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104]], tail(subr)))
                                                                                        )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248]], tail(hdrr)))
                                                                                )(xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), -5]], s1))
                                                                        )(xa_air_h2l_open_blk(hblk, None, None, s0))
                                                                )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), hblk, None, sblk, None, src), tail(brl)))
                                                        )(head(brl))
                                                )(xa_air_h2l_fresh_blk(tail(brh)))
                                        )(head(brh))
                                )(xa_air_h2l_fresh_blk(tail(i5r)))
                        )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5]], tail(tgr)))
                )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr)))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [v_op], st1))))
        uir = (cons([sym("imm-i"), const_k], st4) if al_truthy(has_const_k) else (cons(idx_op, st4) if al_truthy(is_i64_idx) else (
            lambda wir:
                cons([sym("var"), head(wir)], tail(wir))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [idx_op], st4))))
        ui_op = head(uir)
        bits_p = al_bool((not (al_truthy(has_const_k) or al_truthy(is_i64_idx))))
        st6 = (
            tail(uir)
            if al_truthy(inb)
            else (
                lambda lr0:
                    (
                        lambda lr:
                            (
                                lambda bndr:
                                    (
                                        lambda st5:
                                            xa_air_h2l_open_blk(fblk, None, None, st5)
                                    )((
                                            (
                                                lambda brt:
                                                    (
                                                        lambda tblk:
                                                            (
                                                                lambda __th_1:
                                                                    xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, __th_1)
                                                            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), fblk, None, tblk, None, src), tail(brt)))
                                                    )(head(brt))
                                            )(xa_air_h2l_ensure_type_trap_blk("bounds", src, tail(bndr)))
                                            if al_truthy(nn_trap)
                                            else xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), fblk, None, sblk, None, src), tail(bndr))
                                        ))
                            )(xa_air_h2l_emit_fresh("b1", "l.ult", [ui_op, [sym("var"), head(lr)]], tail(lr)))
                    )((
                            xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr0)], [sym("imm-i"), 3]], tail(lr0))
                            if al_truthy(bits_p)
                            else lr0
                        ))
            )(xa_air_h2l_emit_fresh(
                    "i64",
                    "l.load",
                    [[sym("imm-type"), "i64"], v_op, [sym("imm-i"), 3]],
                    tail(uir)
                ))
        )
        er = (
            xa_air_h2l_emit_fresh(
                "val",
                "l.load",
                [[sym("imm-type"), "val"], v_op, [sym("imm-i"), (11 + (8 * const_k))]],
                st6
            )
            if al_truthy(has_const_k)
            else xa_air_h2l_emit_fresh(
                "val",
                "l.loadx",
                [
                    [sym("imm-type"), "val"],
                    v_op,
                    ui_op,
                    [sym("imm-i"), (1 if al_truthy(bits_p) else 8)],
                    [sym("imm-i"), 11]
                ],
                st6
            )
        )
        st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(er)], src), tail(er))
        st9 = (
            st7
            if al_truthy(no_sblk)
            else (
                lambda st8:
                    (
                        lambda boxr:
                            (
                                lambda svr:
                                    xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
                            )(xa_air_h2l_emit_fresh(
                                    "val",
                                    "call.rt",
                                    [[sym("imm-sym"), "rt_b_vec_ref"], v_op, head(boxr)],
                                    tail(boxr)
                                ))
                    )((xa_air_h2l_box_i64_idx(idx_op, st8) if al_truthy(is_i64_idx) else cons(idx_op, st8)))
            )(xa_air_h2l_open_blk(sblk, None, ["cold"], st7))
        )
        return xa_air_h2l_open_blk(jblk, [[dst, "val", efacts]], None, st9)

# Lower `h.str.len` into a direct offset-6 length load shifted to fixnum when known-string, or tag-2
# check with cold `rt_b_string_length` fallback.
def xa_air_h2l_emit_str_len(s_op, dst, known_str, st):
    if al_truthy(known_str):
        lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], s_op, [sym("imm-i"), 6]], st)
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3]], tail(lr))
        return xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
    else:
        src = xa_air_h2l_st_src(st)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [s_op], st)
        tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
        i2r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 2]], tail(tgr))
        brf = xa_air_h2l_fresh_blk(tail(i2r))
        fblk = head(brf)
        brs = xa_air_h2l_fresh_blk(tail(brf))
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i2r), fblk, None, sblk, None, src), tail(brj))
        st2 = xa_air_h2l_open_blk(fblk, None, None, st1)
        lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], s_op, [sym("imm-i"), 6]], st2)
        shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3]], tail(lr))
        fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            [[sym("var"), head(shr)]],
            [["tag0", True]],
            tail(shr)
        )
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
        st4 = xa_air_h2l_open_blk(sblk, None, ["cold"], st3)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_string_length"], s_op], st4)
        st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st5)

# Inline a checked byte read, preserving char-code-at as the cold fallback.
def xa_air_h2l_emit_str_byte(s_op, idx_op, is_i64_idx, known_str, known_fix_idx, const_k, dst, st):
    return xa_air_h2l_emit_str_word(
        s_op,
        idx_op,
        is_i64_idx,
        known_str,
        known_fix_idx,
        const_k,
        "i8",
        "rt_b_char_code_at",
        dst,
        st
    )

# Tagged bits of an `h.const` fixnum or nil operand, or nil: `equal` against such a value is word identity, since
# rt_equal_bool treats equal words as equal for these kinds and differing words (any tag) as unequal.
def xa_air_h2l_eqv_imm_bits(opnd, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        c = xa_air_h2l_const_fixnum(opnd, valtbl, blocks)
        if pairp(c):
            return (tail(c) * 8)
        else:
            ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl)
            if ((ve is None) or
                (not al_equal(str(nth(5, ve)), "h.const")) or
                (not numberp(nth(3, ve))) or
                (not numberp(nth(4, ve))) or
                (nth(3, ve) < 0) or
                (nth(4, ve) < 0)):
                return None
            else:
                iargs = xa_air_inst_args(xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve)))
                if (pairp(iargs) and al_eq(xa_air_v_op_tag(head(iargs)), sym("imm-nil"))):
                    return 7
                else:
                    return None

# The payload of a short ASCII string constant operand (a var defined by `h.const` of string data kept in the
# data-kind map, see xa-air-h2l-build-data-kinds), or nil.
def xa_air_h2l_short_str_const(opnd, valtbl, blocks, dkmap):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl)
        if ((ve is None) or
            (not al_equal(str(nth(5, ve)), "h.const")) or
            (not numberp(nth(3, ve))) or
            (not numberp(nth(4, ve))) or
            (nth(3, ve) < 0) or
            (nth(4, ve) < 0)):
            return None
        else:
            inst = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve))
            iargs = xa_air_inst_args(inst)
            s = (
                xa_sb_get_val(("$s:" + str(xa_air_v_op_arg1(head(iargs)))), dkmap)
                if (pairp(iargs) and al_eq(xa_air_v_op_tag(head(iargs)), sym("imm-data")))
                else None
            )
            if (stringp(s) and al_truthy(xa_air_h2l_ascii_p(s, 0, al_len(s)))):
                return s
            else:
                return None

# True when every byte of `s` from index `i` is 7-bit ASCII.
def xa_air_h2l_ascii_p(s, i, n):
    if (i >= n):
        return True
    elif (al_at(s, i) >= 128):
        return None
    else:
        return xa_air_h2l_ascii_p(s, al_wrap((i + 1)), n)

# Little-endian word of the bytes of `s` from `off` (at most 8, fewer at the end; `mul` = 256^k); ASCII keeps it
# below 2^63.
def xa_air_h2l_str_word(s, off, k, n, mul, acc):
    if ((k >= 8) or (al_wrap((off + k)) >= n)):
        return acc
    else:
        return xa_air_h2l_str_word(s, off, al_wrap((k + 1)), n, (mul * 256), (acc + (al_at(s, al_wrap((off + k))) * mul)))

# Lower `(equal x "lit")` (short ASCII literal) inline as rt_equal_bool's string case: tag 2, equal length, equal data
# words (last one masked); each failing check passes its false condition to the join. No allocation or call.
def xa_air_h2l_emit_equal_str(x_op, s, dst, st):
    src = xa_air_h2l_st_src(st)
    brj = xa_air_h2l_fresh_blk(st)
    jblk = head(brj)
    wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], tail(brj))
    tr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
    cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 2]], tail(tr))
    brl = xa_air_h2l_fresh_blk(tail(cr))
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brl), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brl), None, jblk, [head(cr)], src), __th_1))
    )(tail(brl))
    lr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), 6]], st1)
    n = al_len(s)
    er = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(lr)], [sym("imm-i"), n]], tail(lr))
    st2 = xa_air_h2l_equal_str_words(x_op, s, 0, n, head(er), jblk, src, tail(er))
    return xa_air_h2l_open_blk(jblk, [[dst, "b1", None]], None, st2)

# Emit the word compares of xa-air-h2l-emit-equal-str from byte `off`; `cv` is the previous check's condition.
def xa_air_h2l_equal_str_words(x_op, s, off, n, cv, jblk, src, st):
    if (off >= n):
        return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [cv], src), st)
    else:
        brw = xa_air_h2l_fresh_blk(st)
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_air_h2l_open_blk(head(brw), None, None, __th_2)
                )(xa_air_h2l_close_blk(xa_air_h2l_br_term(cv, head(brw), None, jblk, [cv], src), __th_1))
        )(tail(brw))
        rem = al_wrap((n - off))
        wr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), al_wrap((14 + off))]],
            st1
        )
        mr = (
            wr
            if (rem >= 8)
            else xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                [[sym("var"), head(wr)], [sym("imm-i"), al_wrap((al_wrap((1 << (al_wrap((8 * rem)) & 63))) - 1))]],
                tail(wr)
            )
        )
        er = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            [[sym("var"), head(mr)], [sym("imm-i"), xa_air_h2l_str_word(s, off, 0, n, 1, 0)]],
            tail(mr)
        )
        return xa_air_h2l_equal_str_words(x_op, s, al_wrap((off + 8)), n, head(er), jblk, src, tail(er))

# Lower `bytes-skip-ws` inline for token boundaries (byte at idx > 32 -> idx; one space then > 32 -> idx + 1).
# In sandbox mode 2 use the cold runtime call even at a token boundary; it accounts for fuel as well as scanning.
def xa_air_h2l_emit_skip_ws(s_op, i_op, known_str, known_fix, dst, st):
    src = xa_air_h2l_st_src(st)
    i_nm = xa_air_v_op_arg1(i_op)
    brs = xa_air_h2l_fresh_blk(st)
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    brf = xa_air_h2l_fresh_blk(tail(brj))
    fblk = head(brf)
    sbr = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        tail(brf)
    )
    scr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(sbr)], [sym("imm-i"), 2]], tail(sbr))
    stf = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(fblk, None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(scr), sblk, None, fblk, None, src), __th_1))
    )(tail(scr))
    st1 = (
        stf
        if al_truthy(known_str)
        else (
            lambda brn:
                (
                    lambda wr:
                        (
                            lambda tr:
                                (
                                    lambda cr:
                                        (
                                            lambda __th_1:
                                                (
                                                    lambda __th_2:
                                                        xa_air_h2l_open_blk(head(brn), None, None, __th_2)
                                                )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brn), None, sblk, None, src), __th_1))
                                        )(tail(cr))
                                )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 2]], tail(tr)))
                        )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr)))
                )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [s_op], tail(brn)))
        )(xa_air_h2l_fresh_blk(stf))
    )
    wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [i_op], st1)
    wi_op = [sym("var"), head(wir)]
    st2 = (
        tail(wir)
        if al_truthy(known_fix)
        else (
            lambda brn:
                (
                    lambda tr:
                        (
                            lambda cr:
                                (
                                    lambda __th_1:
                                        (
                                            lambda __th_2:
                                                xa_air_h2l_open_blk(head(brn), None, None, __th_2)
                                        )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brn), None, sblk, None, src), __th_1))
                                )(tail(cr))
                        )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 0]], tail(tr)))
                )(xa_air_h2l_emit_fresh("i64", "l.and", [wi_op, [sym("imm-i"), 7]], tail(brn)))
        )(xa_air_h2l_fresh_blk(tail(wir)))
    )
    posr = xa_air_h2l_emit_fresh("i64", "l.sar", [wi_op, [sym("imm-i"), 3]], st2)
    pos_op = [sym("var"), head(posr)]
    lenr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], s_op, [sym("imm-i"), 6]],
        tail(posr)
    )
    len_op = [sym("var"), head(lenr)]
    in0r = xa_air_h2l_emit_fresh("b1", "l.ult", [pos_op, len_op], tail(lenr))
    br0 = xa_air_h2l_fresh_blk(tail(in0r))
    b0blk = head(br0)
    st3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(b0blk, None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(in0r), b0blk, None, sblk, None, src), __th_1))
    )(tail(br0))
    c0r = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [[sym("imm-type"), "i8"], s_op, pos_op, [sym("imm-i"), 1], [sym("imm-i"), 14]],
        st3
    )
    z0r = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        [[sym("imm-type"), "i64"], [sym("var"), head(c0r)]],
        tail(c0r)
    )
    z0_op = [sym("var"), head(z0r)]
    g0r = xa_air_h2l_emit_fresh("b1", "l.gt", [z0_op, [sym("imm-i"), 32]], tail(z0r))
    brsp = xa_air_h2l_fresh_blk(tail(g0r))
    spblk = head(brsp)
    st4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(spblk, None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(g0r), jblk, [i_nm], spblk, None, src), __th_1))
    )(tail(brsp))
    e0r = xa_air_h2l_emit_fresh("b1", "l.eq", [z0_op, [sym("imm-i"), 32]], st4)
    brn1 = xa_air_h2l_fresh_blk(tail(e0r))
    n1blk = head(brn1)
    st5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(n1blk, None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(e0r), n1blk, None, sblk, None, src), __th_1))
    )(tail(brn1))
    p1r = xa_air_h2l_emit_fresh("i64", "l.add", [pos_op, [sym("imm-i"), 1]], st5)
    p1_op = [sym("var"), head(p1r)]
    in1r = xa_air_h2l_emit_fresh("b1", "l.ult", [p1_op, len_op], tail(p1r))
    br1 = xa_air_h2l_fresh_blk(tail(in1r))
    b1blk = head(br1)
    st6 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(b1blk, None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(in1r), b1blk, None, sblk, None, src), __th_1))
    )(tail(br1))
    c1r = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [[sym("imm-type"), "i8"], s_op, p1_op, [sym("imm-i"), 1], [sym("imm-i"), 14]],
        st6
    )
    z1r = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        [[sym("imm-type"), "i64"], [sym("var"), head(c1r)]],
        tail(c1r)
    )
    g1r = xa_air_h2l_emit_fresh("b1", "l.gt", [[sym("var"), head(z1r)], [sym("imm-i"), 32]], tail(z1r))
    bra = xa_air_h2l_fresh_blk(tail(g1r))
    ablk = head(bra)
    st7 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(ablk, None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(g1r), ablk, None, sblk, None, src), __th_1))
    )(tail(bra))
    w8r = xa_air_h2l_emit_fresh("i64", "l.add", [wi_op, [sym("imm-i"), 8]], st7)
    fwr = xa_air_h2l_emit_fresh_attrs(
        "val",
        "l.fix.word",
        [[sym("var"), head(w8r)]],
        [["tag0", True]],
        tail(w8r)
    )
    st8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fwr)], src), tail(fwr))
    st9 = xa_air_h2l_open_blk(sblk, None, ["cold"], st8)
    svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_bytes_skip_ws"], s_op, i_op], st9)
    st10 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st10)

# Inline empty-root fast path for h.map.get when map kind is known and key is statically known non-symbol.
def xa_air_h2l_emit_map_get_raw(m_op, k_op, dst, st):
    src = xa_air_h2l_st_src(st)
    bre = xa_air_h2l_fresh_blk(st)
    eblk = head(bre)
    brs = xa_air_h2l_fresh_blk(tail(bre))
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], m_op, [sym("imm-i"), 11]],
        tail(brj)
    )
    rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(rootr)]], tail(rootr))
    ier = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(rwr)], [sym("imm-i"), 7]], tail(rwr))
    st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ier), eblk, None, sblk, None, src), tail(ier))
    st2 = xa_air_h2l_open_blk(eblk, None, None, st1)
    nilr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], st2)
    st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(nilr)], src), tail(nilr))
    st4 = xa_air_h2l_open_blk(sblk, None, None, st3)
    rvr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_map_get_raw"], m_op, k_op], st4)
    st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(rvr)], src), tail(rvr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st5)

# Keyed splitmix64 hash of tagged immediate/fixnum key `k-op` matching `rt_w1d_mix_i64`: `(h-var . st)`.
# local
def xa_air_h2l_emit_fix_hash(k_op, st):
    kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [k_op], st)
    sr = xa_air_h2l_emit_fresh("i64", "call.rt", [[sym("imm-sym"), "rt_w1d_hash_seed"]], tail(kwr))
    xr = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(kwr)], [sym("var"), head(sr)]], tail(sr))
    x1 = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(xr)], [sym("imm-i"), 30]], tail(xr))
    x2 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(xr)], [sym("var"), head(x1)]], tail(x1))
    yr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        [[sym("var"), head(x2)], [sym("imm-i"), -4658895280553007687]],
        tail(x2)
    )
    y1 = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(yr)], [sym("imm-i"), 27]], tail(yr))
    y2 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(yr)], [sym("var"), head(y1)]], tail(y1))
    zr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        [[sym("var"), head(y2)], [sym("imm-i"), -7723592293110705685]],
        tail(y2)
    )
    z1 = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), head(zr)], [sym("imm-i"), 31]], tail(zr))
    return xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(zr)], [sym("var"), head(z1)]], tail(z1))

# 128-bit wymix step `(a * b) ^ umulh(a, b)` matching `rt_w1d_map_get_str`: `(h-var . st)`.
# local
def xa_air_h2l_emit_wymix(a_op, b_op, st):
    lo = xa_air_h2l_emit_fresh("i64", "l.mul", [a_op, b_op], st)
    hi = xa_air_h2l_emit_fresh("i64", "l.umulh", [a_op, b_op], tail(lo))
    return xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(lo)], [sym("var"), head(hi)]], tail(hi))

# Keyed wymix hash of string key `k-op` of length `slen` in `0..16` (matching `rt_w1d_map_get_str`), opening a join
# block carrying `(h-var i64)` and returning `(h-var . st)`.
# local
def xa_air_h2l_emit_str_hash16(k_op, slen, src, st):
    br8 = xa_air_h2l_fresh_blk(st)
    brlt8 = xa_air_h2l_fresh_blk(tail(br8))
    br4 = xa_air_h2l_fresh_blk(tail(brlt8))
    brlt4 = xa_air_h2l_fresh_blk(tail(br4))
    br1 = xa_air_h2l_fresh_blk(tail(brlt4))
    br0 = xa_air_h2l_fresh_blk(tail(br1))
    brhj = xa_air_h2l_fresh_blk(tail(br0))
    hvr = xa_air_h2l_fresh_val(tail(brhj))
    hj = head(brhj)
    sdr = xa_air_h2l_emit_fresh("i64", "call.rt", [[sym("imm-sym"), "rt_w1d_hash_seed"]], tail(hvr))
    sd = [sym("var"), head(sdr)]
    sx = xa_air_h2l_emit_fresh("i64", "l.xor", [sd, [sym("var"), slen]], tail(sdr))
    snr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        [[sym("var"), head(sx)], [sym("imm-i"), -1800455987208640293]],
        tail(sx)
    )
    sn = [sym("var"), head(snr)]
    c8 = xa_air_h2l_emit_fresh("b1", "l.ge", [[sym("var"), slen], [sym("imm-i"), 8]], tail(snr))
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(br8), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c8), head(br8), None, head(brlt8), None, src), __th_1))
    )(tail(c8))
    l8a = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], k_op, [sym("imm-i"), 14]], s0)
    a8 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(l8a)], sd], tail(l8a))
    l8b = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        [[sym("imm-type"), "i64"], k_op, [sym("var"), slen], [sym("imm-i"), 1], [sym("imm-i"), 6]],
        tail(a8)
    )
    b8 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(l8b)], sn], tail(l8b))
    h8 = xa_air_h2l_emit_wymix([sym("var"), head(a8)], [sym("var"), head(b8)], tail(b8))
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brlt8), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, [head(h8)], src), __th_1))
    )(tail(h8))
    c4 = xa_air_h2l_emit_fresh("b1", "l.ge", [[sym("var"), slen], [sym("imm-i"), 4]], s1)
    s2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(br4), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c4), head(br4), None, head(brlt4), None, src), __th_1))
    )(tail(c4))
    l4a = xa_air_h2l_emit_fresh("i32", "l.load", [[sym("imm-type"), "i32"], k_op, [sym("imm-i"), 14]], s2)
    z4a = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        [[sym("imm-type"), "i64"], [sym("var"), head(l4a)]],
        tail(l4a)
    )
    a4 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(z4a)], sd], tail(z4a))
    l4b = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        [[sym("imm-type"), "i32"], k_op, [sym("var"), slen], [sym("imm-i"), 1], [sym("imm-i"), 10]],
        tail(a4)
    )
    z4b = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        [[sym("imm-type"), "i64"], [sym("var"), head(l4b)]],
        tail(l4b)
    )
    b4 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(z4b)], sn], tail(z4b))
    h4 = xa_air_h2l_emit_wymix([sym("var"), head(a4)], [sym("var"), head(b4)], tail(b4))
    s3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brlt4), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, [head(h4)], src), __th_1))
    )(tail(h4))
    c1 = xa_air_h2l_emit_fresh("b1", "l.gt", [[sym("var"), slen], [sym("imm-i"), 0]], s3)
    s4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(br1), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c1), head(br1), None, head(br0), None, src), __th_1))
    )(tail(c1))
    b0r = xa_air_h2l_emit_fresh("i8", "l.load", [[sym("imm-type"), "i8"], k_op, [sym("imm-i"), 14]], s4)
    z0r = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        [[sym("imm-type"), "i64"], [sym("var"), head(b0r)]],
        tail(b0r)
    )
    mdr = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), slen], [sym("imm-i"), 1]], tail(z0r))
    bmr = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [[sym("imm-type"), "i8"], k_op, [sym("var"), head(mdr)], [sym("imm-i"), 1], [sym("imm-i"), 14]],
        tail(mdr)
    )
    zmr = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        [[sym("imm-type"), "i64"], [sym("var"), head(bmr)]],
        tail(bmr)
    )
    smr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(zmr)], [sym("imm-i"), 8]], tail(zmr))
    blr = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [[sym("imm-type"), "i8"], k_op, [sym("var"), slen], [sym("imm-i"), 1], [sym("imm-i"), 13]],
        tail(smr)
    )
    zlr = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        [[sym("imm-type"), "i64"], [sym("var"), head(blr)]],
        tail(blr)
    )
    slr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(zlr)], [sym("imm-i"), 16]], tail(zlr))
    w1r = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(smr)], [sym("var"), head(slr)]], tail(slr))
    w2r = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(z0r)], [sym("var"), head(w1r)]], tail(w1r))
    a1 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(w2r)], sd], tail(w2r))
    h1 = xa_air_h2l_emit_wymix([sym("var"), head(a1)], sn, tail(a1))
    s5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(br0), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, [head(h1)], src), __th_1))
    )(tail(h1))
    h0 = xa_air_h2l_emit_wymix(sd, sn, s5)
    s6 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(hj, [[head(hvr), "i64", None]], None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, [head(h0)], src), __th_1))
    )(tail(h0))
    return cons(head(hvr), s6)

# Compare leaf key `ek` against string `k-op` of length `slen` (0..16), branching to `hit` or `miss`.
# local
def xa_air_h2l_emit_str_eq16(ek, k_op, slen, hit, miss, src, st):
    brt = xa_air_h2l_fresh_blk(st)
    br8 = xa_air_h2l_fresh_blk(tail(brt))
    brlt8 = xa_air_h2l_fresh_blk(tail(br8))
    br4 = xa_air_h2l_fresh_blk(tail(brlt8))
    brlt4 = xa_air_h2l_fresh_blk(tail(br4))
    br1 = xa_air_h2l_fresh_blk(tail(brlt4))
    ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), ek]], tail(br1))
    kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [k_op], tail(ekwr))
    peq = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(ekwr)], [sym("var"), head(kwr)]], tail(kwr))
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brt), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(peq), hit, None, head(brt), None, src), __th_1))
    )(tail(peq))
    etg = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(ekwr)], [sym("imm-i"), 7]], s0)
    s1 = xa_air_h2l_guard("l.eq", [[sym("var"), head(etg)], [sym("imm-i"), 2]], miss, src, tail(etg))
    elr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), ek], [sym("imm-i"), 6]],
        s1
    )
    s2 = xa_air_h2l_guard("l.eq", [[sym("var"), head(elr)], [sym("var"), slen]], miss, src, tail(elr))
    c8 = xa_air_h2l_emit_fresh("b1", "l.ge", [[sym("var"), slen], [sym("imm-i"), 8]], s2)
    s3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(br8), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c8), head(br8), None, head(brlt8), None, src), __th_1))
    )(tail(c8))
    a0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), ek], [sym("imm-i"), 14]],
        s3
    )
    b0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], k_op, [sym("imm-i"), 14]],
        tail(a0)
    )
    x0 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(a0)], [sym("var"), head(b0)]], tail(b0))
    a1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        [
            [sym("imm-type"), "i64"],
            [sym("var"), ek],
            [sym("var"), slen],
            [sym("imm-i"), 1],
            [sym("imm-i"), 6]
        ],
        tail(x0)
    )
    b1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        [[sym("imm-type"), "i64"], k_op, [sym("var"), slen], [sym("imm-i"), 1], [sym("imm-i"), 6]],
        tail(a1)
    )
    x1 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(a1)], [sym("var"), head(b1)]], tail(b1))
    d8 = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(x0)], [sym("var"), head(x1)]], tail(x1))
    q8 = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(d8)], [sym("imm-i"), 0]], tail(d8))
    s4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brlt8), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(q8), hit, None, miss, None, src), __th_1))
    )(tail(q8))
    c4 = xa_air_h2l_emit_fresh("b1", "l.ge", [[sym("var"), slen], [sym("imm-i"), 4]], s4)
    s5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(br4), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c4), head(br4), None, head(brlt4), None, src), __th_1))
    )(tail(c4))
    p0 = xa_air_h2l_emit_fresh(
        "i32",
        "l.load",
        [[sym("imm-type"), "i32"], [sym("var"), ek], [sym("imm-i"), 14]],
        s5
    )
    p0z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(p0)]], tail(p0))
    q0 = xa_air_h2l_emit_fresh(
        "i32",
        "l.load",
        [[sym("imm-type"), "i32"], k_op, [sym("imm-i"), 14]],
        tail(p0z)
    )
    q0z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(q0)]], tail(q0))
    y0 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(p0z)], [sym("var"), head(q0z)]], tail(q0z))
    p1 = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        [
            [sym("imm-type"), "i32"],
            [sym("var"), ek],
            [sym("var"), slen],
            [sym("imm-i"), 1],
            [sym("imm-i"), 10]
        ],
        tail(y0)
    )
    p1z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(p1)]], tail(p1))
    q1 = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        [[sym("imm-type"), "i32"], k_op, [sym("var"), slen], [sym("imm-i"), 1], [sym("imm-i"), 10]],
        tail(p1z)
    )
    q1z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(q1)]], tail(q1))
    y1 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(p1z)], [sym("var"), head(q1z)]], tail(q1z))
    d4 = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(y0)], [sym("var"), head(y1)]], tail(y1))
    eq4 = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(d4)], [sym("imm-i"), 0]], tail(d4))
    s6 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brlt4), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(eq4), hit, None, miss, None, src), __th_1))
    )(tail(eq4))
    c0 = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), slen], [sym("imm-i"), 0]], s6)
    s7 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(br1), None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c0), hit, None, head(br1), None, src), __th_1))
    )(tail(c0))
    e0 = xa_air_h2l_emit_fresh(
        "i8",
        "l.load",
        [[sym("imm-type"), "i8"], [sym("var"), ek], [sym("imm-i"), 14]],
        s7
    )
    e0z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(e0)]], tail(e0))
    k0 = xa_air_h2l_emit_fresh(
        "i8",
        "l.load",
        [[sym("imm-type"), "i8"], k_op, [sym("imm-i"), 14]],
        tail(e0z)
    )
    k0z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(k0)]], tail(k0))
    u0 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(e0z)], [sym("var"), head(k0z)]], tail(k0z))
    e1 = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [
            [sym("imm-type"), "i8"],
            [sym("var"), ek],
            [sym("var"), slen],
            [sym("imm-i"), 1],
            [sym("imm-i"), 13]
        ],
        tail(u0)
    )
    e1z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(e1)]], tail(e1))
    k1 = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [[sym("imm-type"), "i8"], k_op, [sym("var"), slen], [sym("imm-i"), 1], [sym("imm-i"), 13]],
        tail(e1z)
    )
    k1z = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(k1)]], tail(k1))
    u1 = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(e1z)], [sym("var"), head(k1z)]], tail(k1z))
    mr = xa_air_h2l_emit_fresh("i64", "l.shr", [[sym("var"), slen], [sym("imm-i"), 1]], tail(u1))
    em = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [
            [sym("imm-type"), "i8"],
            [sym("var"), ek],
            [sym("var"), head(mr)],
            [sym("imm-i"), 1],
            [sym("imm-i"), 14]
        ],
        tail(mr)
    )
    emz = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(em)]], tail(em))
    km = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [[sym("imm-type"), "i8"], k_op, [sym("var"), head(mr)], [sym("imm-i"), 1], [sym("imm-i"), 14]],
        tail(emz)
    )
    kmz = xa_air_h2l_emit_fresh("i64", "l.zext", [[sym("imm-type"), "i64"], [sym("var"), head(km)]], tail(km))
    um = xa_air_h2l_emit_fresh("i64", "l.xor", [[sym("var"), head(emz)], [sym("var"), head(kmz)]], tail(kmz))
    d1a = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(u0)], [sym("var"), head(u1)]], tail(um))
    d1b = xa_air_h2l_emit_fresh("i64", "l.or", [[sym("var"), head(d1a)], [sym("var"), head(um)]], tail(d1a))
    eq1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(d1b)], [sym("imm-i"), 0]], tail(d1b))
    return xa_air_h2l_close_blk(xa_air_h2l_br_term(head(eq1), hit, None, miss, None, src), tail(eq1))

# Probe one HAMT root slot for hash `h-var` in `root`, with a direct full-node fast path (`bm == 0xffffffff`):
# branches to `miss` on absent bit, `cold` on root collision, and `sub` (carrying `(subnode val)`) directly from
# both full and sparse arms when bit 2 is set; returns `(leaf-entry-var . st)` in an open leaf block (tag-1 pair).
# local
def xa_air_h2l_hamt_probe_slot(root, h_var, miss, sub, cold, src, st):
    brfl = xa_air_h2l_fresh_blk(st)
    brsp = xa_air_h2l_fresh_blk(tail(brfl))
    brlf = xa_air_h2l_fresh_blk(tail(brsp))
    evr = xa_air_h2l_fresh_val(tail(brlf))
    flblk = head(brfl)
    spblk = head(brsp)
    lfblk = head(brlf)
    ev = head(evr)
    bmr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), root], [sym("imm-i"), 3]],
        tail(evr)
    )
    idx5 = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), h_var], [sym("imm-i"), 31]], tail(bmr))
    fulp = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        [[sym("var"), head(bmr)], [sym("imm-i"), 4294967295]],
        tail(idx5)
    )
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(flblk, None, None, __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(fulp), flblk, None, spblk, None, src), __th_1))
    )(tail(fulp))
    fent = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        [
            [sym("imm-type"), "val"],
            [sym("var"), root],
            [sym("var"), head(idx5)],
            [sym("imm-i"), 8],
            [sym("imm-i"), 11]
        ],
        s0
    )
    few = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(fent)]], tail(fent))
    fsub = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(few)], [sym("imm-i"), 4]], tail(few))
    fiss = xa_air_h2l_emit_fresh("b1", "l.ne", [[sym("var"), head(fsub)], [sym("imm-i"), 0]], tail(fsub))
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(spblk, None, None, __th_2)
            )(xa_air_h2l_close_blk(
                    xa_air_h2l_br_term(head(fiss), sub, [head(fent)], lfblk, [head(fent)], src),
                    __th_1
                ))
    )(tail(fiss))
    colr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(bmr)], [sym("imm-i"), 4294967296]], s1)
    s2 = xa_air_h2l_guard("l.eq", [[sym("var"), head(colr)], [sym("imm-i"), 0]], cold, src, tail(colr))
    bitr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("imm-i"), 1], [sym("var"), head(idx5)]], s2)
    pres = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        [[sym("var"), head(bmr)], [sym("var"), head(bitr)]],
        tail(bitr)
    )
    s3 = xa_air_h2l_guard("l.ne", [[sym("var"), head(pres)], [sym("imm-i"), 0]], miss, src, tail(pres))
    msk = xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("var"), head(bitr)], [sym("imm-i"), 1]], s3)
    msd = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(bmr)], [sym("var"), head(msk)]], tail(msk))
    slr = xa_air_h2l_emit_fresh("i64", "l.popcnt", [[sym("var"), head(msd)]], tail(msd))
    sent = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        [
            [sym("imm-type"), "val"],
            [sym("var"), root],
            [sym("var"), head(slr)],
            [sym("imm-i"), 8],
            [sym("imm-i"), 11]
        ],
        tail(slr)
    )
    sew = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(sent)]], tail(sent))
    ssub = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(sew)], [sym("imm-i"), 4]], tail(sew))
    sislf = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(ssub)], [sym("imm-i"), 0]], tail(ssub))
    s4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(lfblk, [[ev, "val", None]], None, __th_2)
            )(xa_air_h2l_close_blk(
                    xa_air_h2l_br_term(head(sislf), lfblk, [head(sent)], sub, [head(sent)], src),
                    __th_1
                ))
    )(tail(sislf))
    return cons(ev, s4)

# Close block `blk` with a runtime call `rtn args...` (cold when `cold-p`) rejoining `jblk` with its result.
# local
def xa_air_h2l_call_join(blk, rtn, args, cold_p, jblk, src, st):
    cr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        cons([sym("imm-sym"), rtn], args),
        xa_air_h2l_open_blk(blk, None, (["cold"] if al_truthy(cold_p) else None), st)
    )
    return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))

# Close a non-cold sub-node continuation block `blk` (taking one `val` sub-node parameter) calling `rtn` with
# `(subnode k-op h-var)` and jumping to `jblk` with its result.
# local
def xa_air_h2l_sub_call_join(blk, rtn, k_op, h_var, jblk, src, st):
    nvr = xa_air_h2l_fresh_val(st)
    nv = head(nvr)
    s0 = xa_air_h2l_open_blk(blk, [[nv, "val", None]], None, tail(nvr))
    cr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        [[sym("imm-sym"), rtn], [sym("var"), nv], k_op, [sym("var"), h_var]],
        s0
    )
    return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))

# Inline 1-level HAMT root lookup for `h.map.get` with statically proven fixnum (`i64`) key, handing sub-nodes
# directly to non-cold `rt_b_map_get_id_sub` with the already-computed hash.
def xa_air_h2l_emit_map_get_fix(m_op, k_op, dst, st):
    src = xa_air_h2l_st_src(st)
    bre = xa_air_h2l_fresh_blk(st)
    brsub = xa_air_h2l_fresh_blk(tail(bre))
    brs = xa_air_h2l_fresh_blk(tail(brsub))
    brj = xa_air_h2l_fresh_blk(tail(brs))
    eblk = head(bre)
    subblk = head(brsub)
    sblk = head(brs)
    jblk = head(brj)
    rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], m_op, [sym("imm-i"), 11]],
        tail(brj)
    )
    rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(rootr)]], tail(rootr))
    s0 = xa_air_h2l_guard("l.ne", [[sym("var"), head(rwr)], [sym("imm-i"), 7]], eblk, src, tail(rwr))
    hr = xa_air_h2l_emit_fix_hash(k_op, s0)
    pr = xa_air_h2l_hamt_probe_slot(head(rootr), head(hr), eblk, subblk, sblk, src, tail(hr))
    ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 7]],
        tail(pr)
    )
    ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(ekr)]], tail(ekr))
    kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [k_op], tail(ekwr))
    s1 = xa_air_h2l_guard("l.eq", [[sym("var"), head(ekwr)], [sym("var"), head(kwr)]], eblk, src, tail(kwr))
    vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 15]],
        s1
    )
    s2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_air_h2l_cold_call_join(sblk, "rt_b_map_get_raw", [m_op, k_op], jblk, src, __th_4)
                            )(xa_air_h2l_sub_call_join(subblk, "rt_b_map_get_id_sub", k_op, head(hr), jblk, src, __th_3))
                    )(xa_air_h2l_const_join(eblk, [sym("imm-nil")], jblk, src, __th_2))
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(vr)], src), __th_1))
    )(tail(vr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, s2)

# Inline 1-level HAMT root lookup for `h.map.get` with statically proven string key (short strings `<= 16B`,
# unsandboxed); sub-nodes continue non-cold via `rt_b_map_get_str_sub` reusing the computed hash, while `> 16B`,
# sandbox mode 2 and root collisions delegate cold to `rt_b_map_get_raw`.
def xa_air_h2l_emit_map_get_str(m_op, k_op, dst, st):
    src = xa_air_h2l_st_src(st)
    bre = xa_air_h2l_fresh_blk(st)
    brsub = xa_air_h2l_fresh_blk(tail(bre))
    brs = xa_air_h2l_fresh_blk(tail(brsub))
    brv = xa_air_h2l_fresh_blk(tail(brs))
    brj = xa_air_h2l_fresh_blk(tail(brv))
    eblk = head(bre)
    subblk = head(brsub)
    sblk = head(brs)
    vblk = head(brv)
    jblk = head(brj)
    rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], m_op, [sym("imm-i"), 11]],
        tail(brj)
    )
    rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(rootr)]], tail(rootr))
    s0 = xa_air_h2l_guard("l.ne", [[sym("var"), head(rwr)], [sym("imm-i"), 7]], eblk, src, tail(rwr))
    sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
        s0
    )
    s1 = xa_air_h2l_guard("l.ne", [[sym("var"), head(sbm)], [sym("imm-i"), 2]], sblk, src, tail(sbm))
    slr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], k_op, [sym("imm-i"), 6]], s1)
    s2 = xa_air_h2l_guard("l.ule", [[sym("var"), head(slr)], [sym("imm-i"), 16]], sblk, src, tail(slr))
    hr = xa_air_h2l_emit_str_hash16(k_op, head(slr), src, s2)
    pr = xa_air_h2l_hamt_probe_slot(head(rootr), head(hr), eblk, subblk, sblk, src, tail(hr))
    ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 7]],
        tail(pr)
    )
    s3 = xa_air_h2l_emit_str_eq16(head(ekr), k_op, head(slr), vblk, eblk, src, tail(ekr))
    s4 = xa_air_h2l_open_blk(vblk, None, None, s3)
    vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 15]],
        s4
    )
    s5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_air_h2l_cold_call_join(sblk, "rt_b_map_get_raw", [m_op, k_op], jblk, src, __th_4)
                            )(xa_air_h2l_sub_call_join(subblk, "rt_b_map_get_str_sub", k_op, head(hr), jblk, src, __th_3))
                    )(xa_air_h2l_const_join(eblk, [sym("imm-nil")], jblk, src, __th_2))
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(vr)], src), __th_1))
    )(tail(vr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, s5)

# Inline 1-level HAMT root lookup for `h.map.get` when map kind is known: symbol-only when `known-sym`, else
# dispatches both tag-3 symbol and tag-0 fixnum keys into the shared 1-level probe; sub-nodes continue non-cold
# via `rt_b_map_get_id_sub` reusing the computed hash.
def xa_air_h2l_emit_map_get(m_op, k_op, known_sym, dst, st):
    src = xa_air_h2l_st_src(st)
    bre = xa_air_h2l_fresh_blk(st)
    brh = xa_air_h2l_fresh_blk(tail(bre))
    brsub = xa_air_h2l_fresh_blk(tail(brh))
    brs = xa_air_h2l_fresh_blk(tail(brsub))
    brj = xa_air_h2l_fresh_blk(tail(brs))
    eblk = head(bre)
    hblk = head(brh)
    subblk = head(brsub)
    sblk = head(brs)
    jblk = head(brj)
    hvr = (cons(None, tail(brj)) if al_truthy(known_sym) else xa_air_h2l_fresh_val(tail(brj)))
    rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], m_op, [sym("imm-i"), 11]],
        tail(hvr)
    )
    root = head(rootr)
    rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), root]], tail(rootr))
    ier = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(rwr)], [sym("imm-i"), 7]], tail(rwr))
    st1 = (
        xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ier), eblk, None, hblk, None, src), tail(ier))
        if al_truthy(known_sym)
        else (
            lambda brc:
                (
                    lambda brsy:
                        (
                            lambda brf:
                                (
                                    lambda brf2:
                                        (
                                            lambda s0:
                                                (
                                                    lambda kwr:
                                                        (
                                                            lambda ktg:
                                                                (
                                                                    lambda isr:
                                                                        (
                                                                            lambda s1:
                                                                                (
                                                                                    lambda sh:
                                                                                        (
                                                                                            lambda s2:
                                                                                                (
                                                                                                    lambda ifr:
                                                                                                        (
                                                                                                            lambda s3:
                                                                                                                (
                                                                                                                    lambda fh:
                                                                                                                        xa_air_h2l_close_blk(xa_air_h2l_jump_term(hblk, [head(fh)], src), tail(fh))
                                                                                                                )(xa_air_h2l_emit_fix_hash(k_op, s3))
                                                                                                        )((
                                                                                                                lambda __th_1:
                                                                                                                    (
                                                                                                                        lambda __th_2:
                                                                                                                            xa_air_h2l_open_blk(head(brf2), None, None, __th_2)
                                                                                                                    )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), head(brf2), None, sblk, None, src), __th_1))
                                                                                                            )(tail(ifr)))
                                                                                                )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(ktg)], [sym("imm-i"), 0]], s2))
                                                                                        )((
                                                                                                lambda __th_1:
                                                                                                    (
                                                                                                        lambda __th_2:
                                                                                                            xa_air_h2l_open_blk(head(brf), None, None, __th_2)
                                                                                                    )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(hblk, [head(sh)], src), __th_1))
                                                                                            )(tail(sh)))
                                                                                )(xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], k_op, [sym("imm-i"), 13]], s1))
                                                                        )((
                                                                                lambda __th_1:
                                                                                    (
                                                                                        lambda __th_2:
                                                                                            xa_air_h2l_open_blk(head(brsy), None, None, __th_2)
                                                                                    )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), head(brsy), None, head(brf), None, src), __th_1))
                                                                            )(tail(isr)))
                                                                )(xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(ktg)], [sym("imm-i"), 3]], tail(ktg)))
                                                        )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(kwr)], [sym("imm-i"), 7]], tail(kwr)))
                                                )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [k_op], s0))
                                        )((
                                                lambda __th_1:
                                                    (
                                                        lambda __th_2:
                                                            xa_air_h2l_open_blk(head(brc), None, None, __th_2)
                                                    )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ier), eblk, None, head(brc), None, src), __th_1))
                                            )(tail(brf2)))
                                )(xa_air_h2l_fresh_blk(tail(brf)))
                        )(xa_air_h2l_fresh_blk(tail(brsy)))
                )(xa_air_h2l_fresh_blk(tail(brc)))
        )(xa_air_h2l_fresh_blk(tail(ier)))
    )
    st2 = xa_air_h2l_open_blk(hblk, (None if al_truthy(known_sym) else [[head(hvr), "i64", None]]), None, st1)
    hr = (
        xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], k_op, [sym("imm-i"), 13]], st2)
        if al_truthy(known_sym)
        else cons(head(hvr), st2)
    )
    pr = xa_air_h2l_hamt_probe_slot(root, head(hr), eblk, subblk, sblk, src, tail(hr))
    ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 7]],
        tail(pr)
    )
    ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(ekr)]], tail(ekr))
    kwr2 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [k_op], tail(ekwr))
    st3 = xa_air_h2l_guard("l.eq", [[sym("var"), head(ekwr)], [sym("var"), head(kwr2)]], eblk, src, tail(kwr2))
    vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 15]],
        st3
    )
    st4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_air_h2l_call_join(sblk, ("rt_b_map_get_sym_raw" if al_truthy(known_sym) else "rt_b_map_get_raw"), [m_op, k_op], known_sym, jblk, src, __th_4)
                            )(xa_air_h2l_sub_call_join(subblk, "rt_b_map_get_id_sub", k_op, head(hr), jblk, src, __th_3))
                    )(xa_air_h2l_const_join(eblk, [sym("imm-nil")], jblk, src, __th_2))
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(vr)], src), __th_1))
    )(tail(vr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st4)

# Probe one HAMT level inline for symbol key `k-op` in the non-empty root node `root` (the `h.map.get` fast path): a
# collision node or a sub-node entry branches to `cold`, an absent bitmap bit or a different leaf key to `miss`. On a
# hit the block stays open and the result is `(leaf-entry-var . st)`.
# local
def xa_air_h2l_hamt_probe1(root, k_op, miss, cold, src, st):
    hr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], k_op, [sym("imm-i"), 13]], st)
    bmr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], [sym("var"), root], [sym("imm-i"), 3]],
        tail(hr)
    )
    colr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        [[sym("var"), head(bmr)], [sym("imm-i"), 4294967296]],
        tail(bmr)
    )
    s1 = xa_air_h2l_guard("l.eq", [[sym("var"), head(colr)], [sym("imm-i"), 0]], cold, src, tail(colr))
    idx5r = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hr)], [sym("imm-i"), 31]], s1)
    bitr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("imm-i"), 1], [sym("var"), head(idx5r)]], tail(idx5r))
    presr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        [[sym("var"), head(bmr)], [sym("var"), head(bitr)]],
        tail(bitr)
    )
    s2 = xa_air_h2l_guard("l.ne", [[sym("var"), head(presr)], [sym("imm-i"), 0]], miss, src, tail(presr))
    maskr = xa_air_h2l_emit_fresh("i64", "l.sub", [[sym("var"), head(bitr)], [sym("imm-i"), 1]], s2)
    maskedr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        [[sym("var"), head(bmr)], [sym("var"), head(maskr)]],
        tail(maskr)
    )
    slotr = xa_air_h2l_emit_fresh("i64", "l.popcnt", [[sym("var"), head(maskedr)]], tail(maskedr))
    entr = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        [
            [sym("imm-type"), "val"],
            [sym("var"), root],
            [sym("var"), head(slotr)],
            [sym("imm-i"), 8],
            [sym("imm-i"), 11]
        ],
        tail(slotr)
    )
    ewr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(entr)]], tail(entr))
    etgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(ewr)], [sym("imm-i"), 7]], tail(ewr))
    s3 = xa_air_h2l_guard("l.eq", [[sym("var"), head(etgr)], [sym("imm-i"), 1]], cold, src, tail(etgr))
    ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(entr)], [sym("imm-i"), 7]],
        s3
    )
    ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(ekr)]], tail(ekr))
    kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [k_op], tail(ekwr))
    s4 = xa_air_h2l_guard("l.eq", [[sym("var"), head(ekwr)], [sym("var"), head(kwr)]], miss, src, tail(kwr))
    return cons(head(entr), s4)

# Enter the inline map probe: unless proven, guard the map receiver (tag 5, subtag 168) and the symbol key (tag 3)
# into `full`; an empty root goes to `miss`. Returns `(root-var . st)` with the probe block open.
# local
def xa_air_h2l_hamt_enter(m_op, k_op, known_map, known_sym, miss, full, src, st):
    s1 = (st if al_truthy(known_map) else xa_air_h2l_emit_subtag_guard(m_op, 168, full, src, st))
    s2 = (
        s1
        if al_truthy(known_sym)
        else (
            lambda kwr:
                (
                    lambda ktr:
                        xa_air_h2l_guard("l.eq", [[sym("var"), head(ktr)], [sym("imm-i"), 3]], full, src, tail(ktr))
                )(xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(kwr)], [sym("imm-i"), 7]], tail(kwr)))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [k_op], s1))
    )
    rootr = xa_air_h2l_emit_fresh("val", "l.load", [[sym("imm-type"), "val"], m_op, [sym("imm-i"), 11]], s2)
    rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(rootr)]], tail(rootr))
    s3 = xa_air_h2l_guard("l.ne", [[sym("var"), head(rwr)], [sym("imm-i"), 7]], miss, src, tail(rwr))
    return cons(head(rootr), s3)

# Close the open block with a cold runtime call `rtn args...` that rejoins `jblk` with its result.
# local
def xa_air_h2l_cold_call_join(blk, rtn, args, jblk, src, st):
    cr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        cons([sym("imm-sym"), rtn], args),
        xa_air_h2l_open_blk(blk, None, ["cold"], st)
    )
    return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))

# Open `blk`, emit `h.const` operand `cop` and jump to `jblk` with it.
# local
def xa_air_h2l_const_join(blk, cop, jblk, src, st):
    cr = xa_air_h2l_emit_fresh("val", "h.const", [cop], xa_air_h2l_open_blk(blk, None, None, st))
    return xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))

# Lower `has`/`map-has` (`call.rt rt_b_map_has m k`) inline with the one-level HAMT probe of `h.map.get`: t on a leaf
# hit, nil for an empty map, an absent bit or another leaf key. An unproven non-map receiver or non-symbol key re-runs
# `rt_b_map_has` cold (its exact result or error); a collision node or deeper level takes `rt_b_map_has_sym_raw`.
def xa_air_h2l_emit_map_has(m_op, k_op, known_map, known_sym, dst, st):
    src = xa_air_h2l_st_src(st)
    brn = xa_air_h2l_fresh_blk(st)
    brc = xa_air_h2l_fresh_blk(tail(brn))
    brf = (
        cons(None, tail(brc))
        if (al_truthy(known_map) and al_truthy(known_sym))
        else xa_air_h2l_fresh_blk(tail(brc))
    )
    brj = xa_air_h2l_fresh_blk(tail(brf))
    jblk = head(brj)
    er = xa_air_h2l_hamt_enter(m_op, k_op, known_map, known_sym, head(brn), head(brf), src, tail(brj))
    pr = xa_air_h2l_hamt_probe1(head(er), k_op, head(brn), head(brc), src, tail(er))
    tr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-t")]], tail(pr))
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_air_h2l_cold_call_join(head(brc), "rt_b_map_has_sym_raw", [m_op, k_op], jblk, src, __th_3)
                    )(xa_air_h2l_const_join(head(brn), [sym("imm-nil")], jblk, src, __th_2))
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(tr)], src), __th_1))
    )(tail(tr))
    st2 = (
        st1
        if (head(brf) is None)
        else xa_air_h2l_cold_call_join(head(brf), "rt_b_map_has", [m_op, k_op], jblk, src, st1)
    )
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st2)

# Lower a call to the embedded stdlib `get-or`/`map-get-or` (marked `std-getor` by `xa-air-l-std-getor-p`) inline: the
# default is already evaluated, a one-level leaf hit returns its stored value (a present nil stays nil) and an empty
# map, absent bit or other leaf key returns the default. A collision node or deeper level takes the cold
# `rt_b_map_get_sym_raw` and keeps a non-nil result; an unproven receiver or key, or a nil deep result (absent or
# present-nil), re-runs the original call, so errors keep the callee's exact behavior.
def xa_air_h2l_emit_get_or(callee, m_op, k_op, d_op, known_map, known_sym, dst, attrs, st):
    src = xa_air_h2l_st_src(st)
    brm = xa_air_h2l_fresh_blk(st)
    brd = xa_air_h2l_fresh_blk(tail(brm))
    brc = xa_air_h2l_fresh_blk(tail(brd))
    brj = xa_air_h2l_fresh_blk(tail(brc))
    jblk = head(brj)
    er = xa_air_h2l_hamt_enter(m_op, k_op, known_map, known_sym, head(brm), head(brc), src, tail(brj))
    pr = xa_air_h2l_hamt_probe1(head(er), k_op, head(brm), head(brd), src, tail(er))
    vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [[sym("imm-type"), "val"], [sym("var"), head(pr)], [sym("imm-i"), 15]],
        tail(pr)
    )
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_air_h2l_open_blk(head(brd), None, ["cold"], __th_4)
                            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [xa_air_v_op_arg1(d_op)], src), __th_3))
                    )(xa_air_h2l_open_blk(head(brm), None, None, __th_2))
            )(xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(vr)], src), __th_1))
    )(tail(vr))
    dr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_map_get_sym_raw"], m_op, k_op], st1)
    dwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(dr)]], tail(dr))
    dnr = xa_air_h2l_emit_fresh("b1", "l.ne", [[sym("var"), head(dwr)], [sym("imm-i"), 7]], tail(dwr))
    st2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_air_h2l_open_blk(head(brc), None, ["cold"], __th_2)
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(head(dnr), jblk, [head(dr)], head(brc), None, src), __th_1))
    )(tail(dnr))
    cv = xa_air_h2l_fresh_val(st2)
    __th_1 = xa_air_h2l_emit(
        [[head(cv), "val"]],
        "call",
        [[sym("imm-sym"), callee], m_op, k_op, d_op],
        xa_air_h2l_drop_attr(attrs, "std-getor"),
        tail(cv)
    )
    __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cv)], src), __th_1)
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, __th_2)

# `attrs` without the entries keyed `k` (order kept).
def xa_air_h2l_drop_attr(attrs, k):
    return xa_air_h2l_drop_attr_loop(attrs, k, None)

# Tail-recursive worker of `xa-air-h2l-drop-attr`, accumulating kept entries in reverse.
def xa_air_h2l_drop_attr_loop(attrs, k, acc):
    if (attrs is None):
        return reverse(acc)
    elif (pairp(head(attrs)) and al_equal(head(head(attrs)), k)):
        return xa_air_h2l_drop_attr_loop(tail(attrs), k, acc)
    else:
        return xa_air_h2l_drop_attr_loop(tail(attrs), k, cons(head(attrs), acc))

# Callee name of a `call` the stdlib `get-or` fast path can lower (three variable `val` arguments, one `val` result,
# the `std-getor` attribute AST lowering puts on calls to the unshadowed stdlib body, a receiver/key that may be a
# map/symbol), else nil.
def xa_air_h2l_getor_callee(args, dsts, attrs, valtbl, blocks, st):
    cn = (
        str(xa_air_v_op_arg1(head(args)))
        if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        else ""
    )
    if ((al_equal(cn, "get-or") or al_equal(cn, "map-get-or")) and
        al_num_eq(xa_list_len(args), 4) and
        pairp(dsts) and
        (tail(dsts) is None) and
        ((xa_air_v_dst_type(head(dsts)) is None) or al_equal(xa_air_v_dst_type(head(dsts)), "val")) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(3, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(3, args), valtbl), "val") and
        (not (xa_air_v_get_attr(attrs, "std-getor") is None)) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), xa_air_h2l_st_kmap(st), valtbl, blocks, "map")) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(2, args), xa_air_h2l_st_kmap(st), valtbl, blocks, "symbol"))):
        return cn
    else:
        return None

# Resolve receiver/key facts for a stdlib `get-or` call and lower it with `xa-air-h2l-emit-get-or`.
def xa_air_h2l_lower_get_or(cn, dsts, args, attrs, st):
    kmap = xa_air_h2l_st_kmap(st)
    km = xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "map")
    ks = al_or(
        xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "symbol"),
        lambda: xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "sym")
    )
    return xa_air_h2l_emit_get_or(cn, nth(1, args), nth(2, args), nth(3, args), km, ks, nth(0, head(dsts)), attrs, st)

# Inline f64 math, comparisons & box/unbox
# Map binary f64 runtime builtin names (`rt_b_f64_{add,sub,mul,div}`) to their AIR-L floating-point opcodes.
def xa_air_h2l_f64_bin_lop(rtn):
    if al_equal(rtn, "rt_b_f64_add"):
        return "l.fadd"
    elif al_equal(rtn, "rt_b_f64_sub"):
        return "l.fsub"
    elif al_equal(rtn, "rt_b_f64_mul"):
        return "l.fmul"
    elif al_equal(rtn, "rt_b_f64_div"):
        return "l.fdiv"
    else:
        return None

# Find a contractible product used exactly once, counting edge arguments and terminators too.
def xa_air_h2l_contract_mul(a, uses, fn):
    if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(uses.get(nth(1, a)), 1)):
        site = xa_air_opt_licm_site(nth(1, a), xa_air_fn_valtbl(fn), xa_air_fn_blocks(fn))
        ins = nth(1, site)
        if (al_truthy(ins) and al_equal(str(xa_air_inst_op(ins)), "l.fmul")):
            return xa_air_inst_args(ins)
        else:
            return None
    else:
        return None

# Replace only add or subtract of a single-use product. FMSUB is c - a*b, never a*b - c.
def xa_air_h2l_contract_inst(ins, uses, fn):
    op = str(xa_air_inst_op(ins))
    if (al_equal(op, "l.fadd") or al_equal(op, "l.fsub")):
        as_ = xa_air_inst_args(ins)
        a = head(as_)
        b = nth(1, as_)
        left = (xa_air_h2l_contract_mul(a, uses, fn) if al_equal(op, "l.fadd") else None)
        right = (None if al_truthy(left) else xa_air_h2l_contract_mul(b, uses, fn))
        mp = (left if al_truthy(left) else right)
        if al_truthy(mp):
            return xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                ("l.fma" if al_equal(op, "l.fadd") else "l.fmsub"),
                [nth(0, mp), nth(1, mp), (b if al_truthy(left) else a)],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        else:
            return ins
    else:
        return ins

# Rewrite arithmetic sites in one block using the original SSA graph and use counts.
def xa_air_h2l_contract_insts(is_, i: int, n: int, uses, fn, acc):
    if al_num_eq(i, n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_h2l_contract_insts(is_, al_wrap((i + 1)), n, uses, fn, cons(xa_air_h2l_contract_inst(al_vec_ref(is_, i), uses, fn), acc))

# Keep CFG and block parameters unchanged while contracting arithmetic sites.
def xa_air_h2l_contract_blks(bs, i: int, n: int, uses, fn, acc):
    if al_num_eq(i, n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = al_vec_ref(bs, i)
        is_ = xa_air_blk_insts(b)
        return xa_air_h2l_contract_blks(bs, al_wrap((i + 1)), n, uses, fn, cons(
            xa_air_mk_blk(
                i,
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_h2l_contract_insts(is_, 0, al_len(is_), uses, fn, None),
                xa_air_blk_term(b),
                xa_air_blk_attrs(b)
            ),
            acc
        ))

# Contract before AIR-L optimization, so the scalar remainder and optimized vector lanes agree.
def xa_air_h2l_contract_fn(fn):
    if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "fp-contract-fast")):
        bs = xa_air_fn_blocks(fn)
        n = al_len(bs)
        uses = xa_air_opt_count_uses_blks(bs, 0, n, {})
        return xa_air_opt_rebuild_fn_bi(
            fn,
            xa_air_h2l_contract_blks(bs, 0, n, uses, fn, None),
            xa_air_fn_blkidx(fn)
        )
    else:
        return fn

# A typed FMA call can inline without changing runtime coercions or type errors.
def xa_air_h2l_fma_inline_p(cname, args, orig, kmap):
    return (
        (
            xa_air_h2l_fma_known_p(tail(args), tail(orig), kmap)
            if al_num_eq(xa_list_len(args), 4)
            else None
        )
        if (al_equal(cname, "rt_b_f64_fma") or al_equal(cname, "rt_b_f32_fma"))
        else None
    )

# Check both the original and substituted names for the f64 proofs used by the raw FMA path.
def xa_air_h2l_fma_known_p(args, orig, kmap):
    return (
        True
        if (args is None)
        else (
            xa_air_h2l_fma_known_p(tail(args), tail(orig), kmap)
            if al_truthy(al_or(
                xa_air_h2l_op_is_kind_p(head(orig), kmap, "f64"),
                lambda: xa_air_h2l_op_is_kind_p(head(args), kmap, "f64")
            ))
            else None
        )
    )

# Let each proven float input reach an inline FMA unboxed where its raw definition dominates.
def xa_air_h2l_mark_fma_args(args, orig, b, def_blk, kmap, pbox, must_box):
    if (args is None):
        return must_box
    else:
        return xa_air_h2l_mark_fma_args(tail(args), tail(orig), b, def_blk, kmap, pbox, xa_air_h2l_mark_f64_arg(head(args), head(orig), b, None, None, None, def_blk, kmap, pbox, must_box))

# Map f64 comparison runtime builtin names (`rt_b_f64_{lt,gt,eq}`) to ordered `l.fcmp` predicates
# (`olt`/`ogt`/`oeq`).
def xa_air_h2l_f64_cmp_pred(rtn):
    if al_equal(rtn, "rt_b_f64_lt"):
        return "olt"
    elif al_equal(rtn, "rt_b_f64_gt"):
        return "ogt"
    elif al_equal(rtn, "rt_b_f64_eq"):
        return "oeq"
    else:
        return None

# Look up whether a boxed `val` operand has an already-live unboxed `f64` SSA register in the current
# block's `f64-unbox-map`.
def xa_air_h2l_lookup_unboxed_f64(x_op, st):
    if al_eq(xa_air_v_op_tag(x_op), sym("var")):
        return xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_f64map(st))
    else:
        return None

# Obtain an unboxed `f64` SSA value by reusing `f64-unbox-map`, directly loading offset 3 if known-f64,
# or checking tag 5 / subtag 216 before loading.
def xa_air_h2l_unbox_f64_chk(x_op, known_f64, fail_blk, src, st):
    uv = xa_air_h2l_lookup_unboxed_f64(x_op, st)
    if (not (uv is None)):
        return cons(uv, st)
    elif al_truthy(known_f64):
        return xa_air_h2l_emit_fresh("f64", "l.load", [[sym("imm-type"), "f64"], x_op, [sym("imm-i"), 3]], st)
    else:
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st)
        tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7]], tail(wr))
        i5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 5]], tail(tgr))
        brh = xa_air_h2l_fresh_blk(tail(i5r))
        hblk = head(brh)
        bro = xa_air_h2l_fresh_blk(tail(brh))
        oblk = head(bro)
        st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), hblk, None, fail_blk, None, src), tail(bro))
        st2 = xa_air_h2l_open_blk(hblk, None, None, st1)
        hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [[sym("imm-type"), "i64"], x_op, [sym("imm-i"), -5]], st2)
        subr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248]], tail(hdrr))
        isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 216]], tail(subr))
        __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), oblk, None, fail_blk, None, src), tail(isr))
        __th_2 = xa_air_h2l_open_blk(oblk, None, None, __th_1)
        return xa_air_h2l_emit_fresh("f64", "l.load", [[sym("imm-type"), "f64"], x_op, [sym("imm-i"), 3]], __th_2)

# Box an `f64` SSA value into a 16-byte tag-5/header-4312 heap object, recording it in `f64-unbox-map`
# and skipping allocation when in `elide-box-set`.
def xa_air_h2l_box_f64_to(fvar, dst, facts, attrs, st):
    if (dst is None):
        pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", [[sym("imm-i"), 16], [sym("imm-i"), 4312]], st)
        p = head(pr)
        st1 = xa_air_h2l_emit(
            None,
            "l.store",
            [[sym("imm-type"), "f64"], [sym("var"), p], [sym("imm-i"), 8], [sym("var"), fvar]],
            None,
            tail(pr)
        )
        return xa_air_h2l_emit_fresh("val", "l.tag", [[sym("var"), p], [sym("imm-i"), 5]], st1)
    else:
        st_rec = xa_air_h2l_st_set_f64map(st, xa_sb_put(dst, fvar, xa_air_h2l_st_f64map(st)))
        if al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st_rec))):
            return cons(dst, st_rec)
        else:
            pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", [[sym("imm-i"), 16], [sym("imm-i"), 4312]], st_rec)
            p = head(pr)
            st1 = xa_air_h2l_emit(
                None,
                "l.store",
                [[sym("imm-type"), "f64"], [sym("var"), p], [sym("imm-i"), 8], [sym("var"), fvar]],
                None,
                tail(pr)
            )
            return cons(
                dst,
                xa_air_h2l_emit_facts(
                    [[dst, "val"]],
                    "l.tag",
                    [[sym("var"), p], [sym("imm-i"), 5]],
                    facts,
                    attrs,
                    st1
                )
            )

# Lower `(f64 x)` on a known fixnum via `l.cvt.f64.i64` followed by (potentially elided) f64 boxing.
def xa_air_h2l_emit_f64_from_fix(x_op, a_const, dst, facts, attrs, st):
    fr = (
        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[sym("imm-i"), tail(a_const)]], st)
        if (not (a_const is None))
        else (
            lambda wr:
                (
                    lambda sr:
                        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[sym("var"), head(sr)]], tail(sr))
                )(xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3]], tail(wr)))
        )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [x_op], st))
    )
    return tail(xa_air_h2l_box_f64_to(head(fr), dst, facts, attrs, tail(fr)))

# Selects the `f64->int` (`rt_b_f64_to_int`) and `int` (`rt_b_int`) sites the H-to-L lowering may take inline (one
# tagged operand and a destination). The box-elision scan applies the same test, so such a site reads its operand
# from `f64-unbox-map` when the producer's box was elided (`int` inlines only a proven or unboxed f64 operand).
def xa_air_h2l_f2i_p(cname, args, valtbl, dst):
    return (
        (al_equal(cname, "rt_b_f64_to_int") or al_equal(cname, "rt_b_int")) and
        (
            al_bool(al_num_eq(xa_list_len(args), 2)) and
            (al_bool((not (dst is None))) and al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val"))
        )
    )

# Lowers `(f64->int x)` (or `(int x)` on an f64) inline with no allocation: the unboxed f64 (an elided box's value,
# a proven f64's payload or a checked box) truncated by `l.cvt.i64.f64` and tagged in place when it round-trips the
# 3-bit tag shift (|x| < 2^60; NaN, infinities and |x| >= 2^63 truncate to INT64_MIN, which never does). Anything
# else joins from a cold `rtn` call on the original operand or a re-box of an elided one, so a BigInt from 2^60 up,
# the range error and a non-f64 operand stay exactly the runtime's.
def xa_air_h2l_emit_f64_to_int(rtn, x_op, kf, dst, st):
    uv = xa_air_h2l_lookup_unboxed_f64(x_op, st)
    src = xa_air_h2l_st_src(st)
    brs = xa_air_h2l_fresh_blk(st)
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    fr = xa_air_h2l_unbox_f64_chk(x_op, kf, sblk, src, tail(brj))
    ir = xa_air_h2l_emit_fresh("i64", "l.cvt.i64.f64", [[sym("var"), head(fr)]], tail(fr))
    shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(ir)], [sym("imm-i"), 3]], tail(ir))
    bkr = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(shr)], [sym("imm-i"), 3]], tail(shr))
    st1 = xa_air_h2l_word_guard(
        "l.eq",
        [[sym("var"), head(bkr)], [sym("var"), head(ir)]],
        sblk,
        src,
        tail(bkr)
    )
    wr = xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[sym("var"), head(shr)]], [["tag0", True]], st1)
    st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(wr)], src), tail(wr))
    st3 = xa_air_h2l_open_blk(sblk, None, ["cold"], st2)
    ar = (
        cons(x_op, st3)
        if (uv is None)
        else (
            lambda bx:
                cons([sym("var"), head(bx)], tail(bx))
        )(xa_air_h2l_box_f64_to(uv, None, None, None, st3))
    )
    cr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], head(ar)], tail(ar))
    st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))
    return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st4)

# Lower `(f64 x)` on a value proven non-string (`int`, `bigint`, `f64`, `number`, etc.) via inline fixnum
# conversion + cold `rt_b_f64_i64` (preserving `eq` on existing `f64` boxes with zero string-parser pull-in),
# delegating to unboxed lowering when `elidebox` hits.
def xa_air_h2l_emit_f64_num(num_op, dst, facts, attrs, st):
    if ((not (dst is None)) and al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st)))):
        return xa_air_h2l_emit_f64_dyn_unboxed_ex(num_op, dst, True, st)
    else:
        src = xa_air_h2l_st_src(st)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [num_op], st)
        w = head(wr)
        tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7]], tail(wr))
        ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 0]], tail(tgr))
        brf = xa_air_h2l_fresh_blk(tail(ifr))
        fblk = head(brf)
        brs = xa_air_h2l_fresh_blk(tail(brf))
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        rvr = (xa_air_h2l_fresh_val(tail(brj)) if (dst is None) else cons(dst, tail(brj)))
        r_dst = head(rvr)
        st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), fblk, None, sblk, None, src), tail(rvr))
        st2 = xa_air_h2l_open_blk(fblk, None, None, st1)
        sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3]], st2)
        cvr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[sym("var"), head(sr)]], tail(sr))
        bxr = xa_air_h2l_box_f64_to(head(cvr), None, None, None, tail(cvr))
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(bxr)], src), tail(bxr))
        st4 = xa_air_h2l_open_blk(sblk, None, ["cold"], st3)
        cr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_f64_i64"], num_op], st4)
        st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cr)], src), tail(cr))
        return xa_air_h2l_open_blk(jblk, [[r_dst, "val", None]], None, st5)

# Lower an elided-box `(f64 x)` on a dynamic value directly into an unboxed `f64` join value (inline
# fixnum convert or cold `rt_f64_from_i64_u` when `num-only-p`, else cold `rt_b_f64` + `rt_f64_unbox`).
def xa_air_h2l_emit_f64_dyn_unboxed_ex(num_op, dst, num_only_p, st):
    src = xa_air_h2l_st_src(st)
    wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [num_op], st)
    w = head(wr)
    tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[sym("var"), w], [sym("imm-i"), 7]], tail(wr))
    ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[sym("var"), head(tgr)], [sym("imm-i"), 0]], tail(tgr))
    brf = xa_air_h2l_fresh_blk(tail(ifr))
    fblk = head(brf)
    brs = xa_air_h2l_fresh_blk(tail(brf))
    sblk = head(brs)
    brj = xa_air_h2l_fresh_blk(tail(brs))
    jblk = head(brj)
    fvr = xa_air_h2l_fresh_val(tail(brj))
    f_res = head(fvr)
    st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), fblk, None, sblk, None, src), tail(fvr))
    st2 = xa_air_h2l_open_blk(fblk, None, None, st1)
    sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3]], st2)
    cvr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[sym("var"), head(sr)]], tail(sr))
    st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(cvr)], src), tail(cvr))
    st4 = xa_air_h2l_open_blk(sblk, None, ["cold"], st3)
    uvr = (
        xa_air_h2l_emit_fresh("f64", "call.rt", [[sym("imm-sym"), "rt_f64_from_i64_u"], num_op], st4)
        if al_truthy(num_only_p)
        else (
            lambda bvr:
                xa_air_h2l_emit_fresh(
                    "f64",
                    "call.rt",
                    [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(bvr)]],
                    tail(bvr)
                )
        )(xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), "rt_b_f64"], num_op], st4))
    )
    st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(uvr)], src), tail(uvr))
    st6 = xa_air_h2l_open_blk(jblk, [[f_res, "f64", None]], None, st5)
    return xa_air_h2l_st_set_f64map(st6, xa_sb_put(dst, f_res, xa_air_h2l_st_f64map(st6)))

# Legacy wrapper for `xa-air-h2l-emit-f64-dyn-unboxed-ex` using general `rt_b_f64`.
def xa_air_h2l_emit_f64_dyn_unboxed(num_op, dst, st):
    return xa_air_h2l_emit_f64_dyn_unboxed_ex(num_op, dst, None, st)

# True when `call.rt` target `rtn` always produces an integer or f64 value (never a string), so `(f64 x)` can use
# `rt_b_f64_i64` / `rt_f64_from_i64_u` without pulling `rt_f64_parse_str` into the binary.
# local
def xa_air_h2l_rt_num_ret_p(rtn):
    return (
        True
        if al_equal(rtn, "rt_add2")
        else (
            True
            if al_equal(rtn, "rt_sub2")
            else (
                True
                if al_equal(rtn, "rt_mul2")
                else (
                    True
                    if al_equal(rtn, "rt_div2")
                    else (
                        True
                        if al_equal(rtn, "rt_mod2")
                        else (
                            True
                            if al_equal(rtn, "rt_neg")
                            else (
                                True
                                if al_equal(rtn, "rt_i64_to_val")
                                else (
                                    True
                                    if al_equal(rtn, "rt_u64_to_val")
                                    else (
                                        True
                                        if al_equal(rtn, "rt_w1d_i64_to_val")
                                        else (
                                            True
                                            if al_equal(rtn, "rt_w1d_u64_to_val")
                                            else (
                                                True
                                                if al_equal(rtn, "rt_b_i64_vec_ref")
                                                else (
                                                    True
                                                    if al_equal(rtn, "rt_b_i32_vec_ref")
                                                    else (
                                                        True
                                                        if al_equal(rtn, "rt_b_u8_vec_ref")
                                                        else (
                                                            True
                                                            if al_equal(rtn, "rt_b_f64_vec_ref")
                                                            else (
                                                                True
                                                                if al_equal(rtn, "rt_b_f32_vec_ref")
                                                                else (
                                                                    True
                                                                    if al_equal(rtn, "rt_b_int")
                                                                    else (
                                                                        True
                                                                        if al_equal(rtn, "rt_b_f64_to_int")
                                                                        else (
                                                                            True
                                                                            if al_equal(rtn, "rt_b_f64")
                                                                            else (
                                                                                True
                                                                                if al_equal(rtn, "rt_b_f64_i64")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(rtn, "rt_b_f64_add")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(rtn, "rt_b_f64_sub")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(rtn, "rt_b_f64_mul")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(rtn, "rt_b_f64_div")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(rtn, "rt_b_f64_sqrt")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(rtn, "rt_b_f64_floor")
                                                                                                        else (
                                                                                                            True
                                                                                                            if al_equal(rtn, "rt_b_f64_ceil")
                                                                                                            else (
                                                                                                                True
                                                                                                                if al_equal(rtn, "rt_b_f64_trunc")
                                                                                                                else (
                                                                                                                    True
                                                                                                                    if al_equal(rtn, "rt_b_f64_vec_sum")
                                                                                                                    else (
                                                                                                                        True
                                                                                                                        if al_equal(rtn, "rt_b_f64_vec_dot")
                                                                                                                        else (
                                                                                                                            True
                                                                                                                            if al_equal(rtn, "rt_b_i64_vec_sum")
                                                                                                                            else (
                                                                                                                                True
                                                                                                                                if al_equal(rtn, "rt_b_i32_vec_sum")
                                                                                                                                else (
                                                                                                                                    True
                                                                                                                                    if al_equal(rtn, "rt_b_u8_vec_sum")
                                                                                                                                    else (
                                                                                                                                        True
                                                                                                                                        if al_equal(rtn, "rt_b_bytes_byte")
                                                                                                                                        else (
                                                                                                                                            True
                                                                                                                                            if al_equal(rtn, "rt_b_bytes_u16_at")
                                                                                                                                            else (
                                                                                                                                                True
                                                                                                                                                if al_equal(rtn, "rt_b_bytes_u32_at")
                                                                                                                                                else (
                                                                                                                                                    True
                                                                                                                                                    if al_equal(rtn, "rt_b_bytes_u56_at")
                                                                                                                                                    else (
                                                                                                                                                        True
                                                                                                                                                        if al_equal(rtn, "rt_b_bytes_u64_at")
                                                                                                                                                        else (
                                                                                                                                                            True
                                                                                                                                                            if al_equal(rtn, "rt_b_bytes_i64_at")
                                                                                                                                                            else (
                                                                                                                                                                True
                                                                                                                                                                if al_equal(rtn, "rt_b_length")
                                                                                                                                                                else (
                                                                                                                                                                    True
                                                                                                                                                                    if al_equal(rtn, "rt_b_len")
                                                                                                                                                                    else (
                                                                                                                                                                        True
                                                                                                                                                                        if al_equal(rtn, "rt_b_string_length")
                                                                                                                                                                        else (
                                                                                                                                                                            True
                                                                                                                                                                            if al_equal(rtn, "rt_b_vec_len")
                                                                                                                                                                            else (
                                                                                                                                                                                True
                                                                                                                                                                                if al_equal(rtn, "rt_b_map_len")
                                                                                                                                                                                else (
                                                                                                                                                                                    True
                                                                                                                                                                                    if al_equal(rtn, "rt_b_slice_len")
                                                                                                                                                                                    else (
                                                                                                                                                                                        True
                                                                                                                                                                                        if al_equal(rtn, "rt_b_char_code")
                                                                                                                                                                                        else (
                                                                                                                                                                                            True
                                                                                                                                                                                            if al_equal(rtn, "rt_b_char_code_at")
                                                                                                                                                                                            else (
                                                                                                                                                                                                True
                                                                                                                                                                                                if al_equal(rtn, "rt_b_i64_popcnt")
                                                                                                                                                                                                else (
                                                                                                                                                                                                    True
                                                                                                                                                                                                    if al_equal(rtn, "rt_b_i64_ctz")
                                                                                                                                                                                                    else (
                                                                                                                                                                                                        True
                                                                                                                                                                                                        if al_equal(rtn, "rt_b_i64_clz")
                                                                                                                                                                                                        else al_or(string_eq_at(rtn, 0, "rt_b_fx"), lambda: string_eq_at(rtn, 0, "rt_b_u64"))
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

# Check whether every incoming edge argument at parameter index `pos` of block `bname` is numeric (`xa-air-h2l-op-is-num-p`).
# local
def xa_air_h2l_phi_edges_num_p(ops, bname, pos, valtbl, blocks, kmap, fuel, seen_any):
    if (ops is None):
        return seen_any
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) and
        al_equal(xa_air_v_op_arg1(head(ops)), bname)):
        ea = xa_air_v_op_arg2(head(ops))
        if ((pos < xa_list_len(ea)) and
            al_truthy(xa_air_h2l_op_is_num_p(nth(pos, ea), valtbl, blocks, kmap, fuel))):
            return xa_air_h2l_phi_edges_num_p(tail(ops), bname, pos, valtbl, blocks, kmap, fuel, True)
        else:
            return sym("fail")
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return xa_air_h2l_phi_edges_num_p(cons(nth(2, head(ops)), tail(ops)), bname, pos, valtbl, blocks, kmap, fuel, seen_any)
    else:
        return xa_air_h2l_phi_edges_num_p(tail(ops), bname, pos, valtbl, blocks, kmap, fuel, seen_any)

# Scan blocks `b..nb-1` checking that every incoming edge to block `bname` passes a numeric arg at `pos`.
# local
def xa_air_h2l_phi_blks_num_p(blocks, b, nb, bname, pos, valtbl, kmap, fuel, seen_any):
    if (b >= nb):
        return seen_any
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        r = (
            seen_any
            if (tm is None)
            else xa_air_h2l_phi_edges_num_p(xa_air_term_args(tm), bname, pos, valtbl, blocks, kmap, fuel, seen_any)
        )
        if al_eq(r, sym("fail")):
            return None
        else:
            return xa_air_h2l_phi_blks_num_p(blocks, al_wrap((b + 1)), nb, bname, pos, valtbl, kmap, fuel, r)

# Return 0-based index of parameter `vn` in `bparams`, or -1 if absent.
# local
def xa_air_h2l_bparam_pos(bparams, vn, i):
    if (bparams is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(bparams)), vn):
        return i
    else:
        return xa_air_h2l_bparam_pos(tail(bparams), vn, al_wrap((i + 1)))

# True when AIR-H operand `opnd` is statically guaranteed to be an integer or f64 (never a string).
# local
def xa_air_h2l_op_is_num_p(opnd, valtbl, blocks, kmap, fuel):
    tg = xa_air_v_op_tag(opnd)
    if (al_eq(tg, sym("imm-i")) or al_eq(tg, sym("imm-f"))):
        return True
    elif (not al_eq(tg, sym("var"))):
        return None
    else:
        vn = xa_air_v_op_arg1(opnd)
        km = (None if (kmap is None) else kmap.get(vn))
        ve = xa_air_v_val_entry(vn, valtbl)
        if (al_equal(km, "fix") or al_equal(km, "f64") or al_equal(km, "bigint")):
            return True
        elif (ve is None):
            return None
        elif al_truthy((
            lambda kk:
                (
                    True
                    if al_equal(kk, "fix")
                    else (
                        True
                        if al_equal(kk, "f64")
                        else (True if al_equal(kk, "bigint") else xa_air_v_has_fact_p(nth(2, ve), "fix"))
                    )
                )
        )(xa_air_h2l_op_known_kind(opnd, kmap, valtbl, blocks))):
            return True
        elif (numberp(nth(3, ve)) and
            (nth(3, ve) >= 0) and
            numberp(nth(4, ve)) and
            (nth(4, ve) >= 0) and
            (not (blocks is None)) and
            (nth(3, ve) < al_len(blocks))):
            ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(3, ve))), nth(4, ve))
            op = str(xa_air_inst_op(ins))
            ias = xa_air_inst_args(ins)
            if (al_equal(op, "h.add") or
                al_equal(op, "h.sub") or
                al_equal(op, "h.mul") or
                al_equal(op, "h.div") or
                al_equal(op, "h.mod") or
                al_equal(op, "h.f64.box") or
                al_equal(op, "l.fix.word") or
                al_truthy(string_eq_at(op, 0, "h.fx."))):
                return True
            elif (al_equal(op, "h.const") and
                pairp(ias) and
                (al_eq(xa_air_v_op_tag(head(ias)), sym("imm-i")) or
                    al_eq(xa_air_v_op_tag(head(ias)), sym("imm-f")))):
                return True
            elif (al_equal(op, "call.rt") and pairp(ias) and al_eq(xa_air_v_op_tag(head(ias)), sym("imm-sym"))):
                return xa_air_h2l_rt_num_ret_p(str(xa_air_v_op_arg1(head(ias))))
            elif (al_equal(op, "l.select") and (fuel > 0) and al_num_eq(xa_list_len(ias), 3)):
                return xa_air_h2l_select_num_p(nth(1, ias), nth(2, ias), valtbl, blocks, kmap, al_wrap((fuel - 1)))
            elif ((al_equal(op, "h.refine") or al_equal(op, "h.check")) and (fuel > 0) and pairp(ias)):
                return xa_air_h2l_op_is_num_p((nth(1, ias) if al_equal(op, "h.check") else nth(0, ias)), valtbl, blocks, kmap, al_wrap((fuel - 1)))
            else:
                return None
        elif ((fuel > 0) and
            numberp(nth(3, ve)) and
            (nth(3, ve) > 0) and
            (nth(4, ve) < 0) and
            (not (blocks is None)) and
            (nth(3, ve) < al_len(blocks))):
            blk = al_vec_ref(blocks, nth(3, ve))
            pos = xa_air_h2l_bparam_pos(xa_air_blk_params(blk), vn, 0)
            return (
                (
                    xa_air_h2l_phi_blks_num_p(blocks, 0, al_len(blocks), xa_air_blk_name(blk), pos, valtbl, kmap, al_wrap((fuel - 1)), None)
                    if (pos >= 0)
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
                else None
            )
        else:
            return None

# Non-self-recursive helper checking both arms of `l.select` are numeric (keeps `xa-air-h2l-op-is-num-p` Stage-0 tail-only).
# local
def xa_air_h2l_select_num_p(a, b, valtbl, blocks, kmap, fuel):
    return (
        xa_air_h2l_op_is_num_p(b, valtbl, blocks, kmap, fuel)
        if al_truthy(xa_air_h2l_op_is_num_p(a, valtbl, blocks, kmap, fuel))
        else None
    )

# Lower `rt_b_f64_{add,sub,mul,div}` into inline unbox + `l.fadd/fsub/fmul/fdiv` + box (eliding
# guards/boxing when proven safe), with cold runtime fallback.
def xa_air_h2l_emit_f64_bin(lop, rtn, a_op, b_op, ka, kb, dst, facts, attrs, st):
    ka1 = (ka if al_truthy(ka) else al_bool((not (xa_air_h2l_lookup_unboxed_f64(a_op, st) is None))))
    kb1 = (kb if al_truthy(kb) else al_bool((not (xa_air_h2l_lookup_unboxed_f64(b_op, st) is None))))
    if (al_truthy(ka1) and al_truthy(kb1)):
        src = xa_air_h2l_st_src(st)
        ar = xa_air_h2l_unbox_f64_chk(a_op, True, None, src, st)
        br = xa_air_h2l_unbox_f64_chk(b_op, True, None, src, tail(ar))
        vr = xa_air_h2l_emit_fresh("f64", lop, [[sym("var"), head(ar)], [sym("var"), head(br)]], tail(br))
        return tail(xa_air_h2l_box_f64_to(head(vr), dst, facts, attrs, tail(vr)))
    else:
        src = xa_air_h2l_st_src(st)
        brs = xa_air_h2l_fresh_blk(st)
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        ar = xa_air_h2l_unbox_f64_chk(a_op, ka1, sblk, src, tail(brj))
        br = xa_air_h2l_unbox_f64_chk(b_op, kb1, sblk, src, tail(ar))
        vr = xa_air_h2l_emit_fresh("f64", lop, [[sym("var"), head(ar)], [sym("var"), head(br)]], tail(br))
        bxr = xa_air_h2l_box_f64_to(head(vr), None, None, None, tail(vr))
        st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(bxr)], src), tail(bxr))
        st2 = xa_air_h2l_open_blk(sblk, None, ["cold"], st1)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], a_op, b_op], st2)
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st3)

# Map unary boxed f64 runtime builtin name to its AIR-L opcode, or nil.
def xa_air_h2l_f64_un_lop(rtn):
    if al_equal(rtn, "rt_b_f64_sqrt"):
        return "l.fsqrt"
    elif al_equal(rtn, "rt_b_f64_floor"):
        return "l.ffloor"
    elif al_equal(rtn, "rt_b_f64_ceil"):
        return "l.fceil"
    elif al_equal(rtn, "rt_b_f64_trunc"):
        return "l.ftrunc"
    else:
        return None

# Lower unary f64 builtins (`rt_b_f64_{sqrt,floor,ceil,trunc}`) into inline unbox + AIR-L op + box with fallback.
def xa_air_h2l_emit_f64_unop(lop, rtn, a_op, ka, dst, facts, attrs, st):
    ka1 = (ka if al_truthy(ka) else al_bool((not (xa_air_h2l_lookup_unboxed_f64(a_op, st) is None))))
    if al_truthy(ka1):
        ar = xa_air_h2l_unbox_f64_chk(a_op, True, None, xa_air_h2l_st_src(st), st)
        vr = xa_air_h2l_emit_fresh("f64", lop, [[sym("var"), head(ar)]], tail(ar))
        return tail(xa_air_h2l_box_f64_to(head(vr), dst, facts, attrs, tail(vr)))
    else:
        src = xa_air_h2l_st_src(st)
        brs = xa_air_h2l_fresh_blk(st)
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        ar = xa_air_h2l_unbox_f64_chk(a_op, None, sblk, src, tail(brj))
        vr = xa_air_h2l_emit_fresh("f64", lop, [[sym("var"), head(ar)]], tail(ar))
        bxr = xa_air_h2l_box_f64_to(head(vr), None, None, None, tail(vr))
        st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(bxr)], src), tail(bxr))
        st2 = xa_air_h2l_open_blk(sblk, None, ["cold"], st1)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], a_op], st2)
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st3)

# Lower `rt_b_f64_{lt,gt,eq}` into inline unbox + `l.fcmp` + `l.select` of `t`/`nil`, with cold runtime
# fallback on non-f64 inputs.
def xa_air_h2l_emit_f64_cmp(pred, rtn, a_op, b_op, ka, kb, dst, st):
    ka1 = (ka if al_truthy(ka) else al_bool((not (xa_air_h2l_lookup_unboxed_f64(a_op, st) is None))))
    kb1 = (kb if al_truthy(kb) else al_bool((not (xa_air_h2l_lookup_unboxed_f64(b_op, st) is None))))
    if (al_truthy(ka1) and al_truthy(kb1)):
        src = xa_air_h2l_st_src(st)
        ar = xa_air_h2l_unbox_f64_chk(a_op, True, None, src, st)
        br = xa_air_h2l_unbox_f64_chk(b_op, True, None, src, tail(ar))
        cr = xa_air_h2l_emit_fresh(
            "b1",
            "l.fcmp",
            [[sym("imm-sym"), pred], [sym("var"), head(ar)], [sym("var"), head(br)]],
            tail(br)
        )
        tvr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-t")]], tail(cr))
        nvr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], tail(tvr))
        return xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.select",
            [[sym("var"), head(cr)], [sym("var"), head(tvr)], [sym("var"), head(nvr)]],
            None,
            tail(nvr)
        )
    else:
        src = xa_air_h2l_st_src(st)
        brs = xa_air_h2l_fresh_blk(st)
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        ar = xa_air_h2l_unbox_f64_chk(a_op, ka1, sblk, src, tail(brj))
        br = xa_air_h2l_unbox_f64_chk(b_op, kb1, sblk, src, tail(ar))
        cr = xa_air_h2l_emit_fresh(
            "b1",
            "l.fcmp",
            [[sym("imm-sym"), pred], [sym("var"), head(ar)], [sym("var"), head(br)]],
            tail(br)
        )
        tvr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-t")]], tail(cr))
        nvr = xa_air_h2l_emit_fresh("val", "h.const", [[sym("imm-nil")]], tail(tvr))
        selr = xa_air_h2l_emit_fresh(
            "val",
            "l.select",
            [[sym("var"), head(cr)], [sym("var"), head(tvr)], [sym("var"), head(nvr)]],
            tail(nvr)
        )
        st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(selr)], src), tail(selr))
        st2 = xa_air_h2l_open_blk(sblk, None, ["cold"], st1)
        svr = xa_air_h2l_emit_fresh("val", "call.rt", [[sym("imm-sym"), rtn], a_op, b_op], st2)
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st3)

# Lower `h.f64.unbox` by forwarding a cached unboxed `f64`, loading offset 3 for known f64, or guarding
# with cold `rt_f64_unbox` fallback.
def xa_air_h2l_emit_f64_unbox(x_op, known_f64, dst, st):
    uv = xa_air_h2l_lookup_unboxed_f64(x_op, st)
    if ((not (uv is None)) and
        (not (dst is None)) and
        al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_localf(st)))):
        return xa_air_h2l_st_set_subst(st, xa_sb_put(dst, uv, xa_air_h2l_st_subst(st)))
    elif (not (uv is None)):
        return xa_air_h2l_emit_dst(dst, "f64", "l.fsub", [[sym("var"), uv], [sym("imm-f"), "0.0"]], None, st)
    elif al_truthy(known_f64):
        return xa_air_h2l_emit_dst(
            dst,
            "f64",
            "l.load",
            [[sym("imm-type"), "f64"], x_op, [sym("imm-i"), 3]],
            None,
            st
        )
    else:
        src = xa_air_h2l_st_src(st)
        brs = xa_air_h2l_fresh_blk(st)
        sblk = head(brs)
        brj = xa_air_h2l_fresh_blk(tail(brs))
        jblk = head(brj)
        fr = xa_air_h2l_unbox_f64_chk(x_op, None, sblk, src, tail(brj))
        st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(fr)], src), tail(fr))
        st2 = xa_air_h2l_open_blk(sblk, None, ["cold"], st1)
        svr = xa_air_h2l_emit_fresh("f64", "call.rt", [[sym("imm-sym"), "rt_f64_unbox"], x_op], st2)
        st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [head(svr)], src), tail(svr))
        return xa_air_h2l_open_blk(jblk, [[dst, "f64", None]], None, st3)

# Re-box an `i64` index operand back to `val` before lowering container ops (`h.vec.ref`/`set`,
# `h.str.byte`) to runtime fallback calls.
def xa_air_h2l_box_i64_idx_op(op, args, valtbl, st):
    if ((al_equal(op, "h.vec.ref") or
            al_equal(op, "h.vec.set") or
            al_equal(op, "h.vec.set.reuse") or
            al_equal(op, "h.str.byte")) and
        pairp(args) and
        pairp(tail(args)) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "i64")):
        br = xa_air_h2l_box_i64_idx(nth(1, args), st)
        vop = head(br)
        nargs = (
            cons(nth(0, args), cons(vop, tail(tail(args))))
            if pairp(tail(tail(args)))
            else [nth(0, args), vop]
        )
        return cons(nargs, tail(br))
    else:
        return cons(args, st)

# Ensure FBIP in-place reuse ops (`*.reuse`) retain a `("reuse" t)` attribute when lowered to `call.rt`.
def xa_air_h2l_reuse_attrs(op, attrs):
    if ((al_equal(op, "h.vec.set.reuse") or
            al_equal(op, "h.map.put.reuse") or
            al_equal(op, "h.rev.reuse")) and
        (xa_air_v_get_attr(attrs, "reuse") is None) and
        (not al_truthy(xa_air_v_in_list_p("reuse", attrs)))):
        return cons(["reuse", True], attrs)
    else:
        return attrs

# Extract a compile-time non-negative index within `[0, max-k]` from an `i64` immediate or constant
# fixnum for direct-offset loads.
def xa_air_h2l_const_nonneg_idx(idx_op, is_i64, b_const, max_k):
    if al_truthy(is_i64):
        if al_eq(xa_air_v_op_tag(idx_op), sym("imm-i")):
            k = xa_air_v_op_arg1(idx_op)
            if (numberp(k) and (not f64p(k)) and (k >= 0) and (k <= max_k)):
                return k
            else:
                return None
        else:
            return None
    elif ((not (b_const is None)) and (tail(b_const) >= 0) and (tail(b_const) <= max_k)):
        return tail(b_const)
    else:
        return None

# Lower `rt_b_f64_to_str` to `rt_f64_to_str_raw` when the input is an unboxed/known f64 or known fixnum,
# avoiding intermediate boxing.
def xa_air_h2l_emit_f64_to_str(ins, args, orig_args, dsts, facts, attrs, kmap, kfix1, b_const, src, st):
    a0 = nth(1, args)
    oa0 = (nth(1, orig_args) if (pairp(orig_args) and pairp(tail(orig_args))) else a0)
    uv = xa_air_h2l_lookup_unboxed_f64(a0, st)
    kf = al_or(
        xa_air_h2l_op_is_kind_p(oa0, kmap, "f64"),
        lambda: xa_air_h2l_op_is_kind_p(a0, kmap, "f64")
    )
    if (not (uv is None)):
        return xa_air_h2l_emit_facts(
            dsts,
            "call.rt",
            [[sym("imm-sym"), "rt_f64_to_str_raw"], [sym("var"), uv]],
            facts,
            attrs,
            st
        )
    elif al_truthy(kf):
        fr = xa_air_h2l_emit_fresh("f64", "l.load", [[sym("imm-type"), "f64"], a0, [sym("imm-i"), 3]], st)
        return xa_air_h2l_emit_facts(
            dsts,
            "call.rt",
            [[sym("imm-sym"), "rt_f64_to_str_raw"], [sym("var"), head(fr)]],
            facts,
            attrs,
            tail(fr)
        )
    elif al_truthy(kfix1):
        fr = (
            xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[sym("imm-i"), tail(b_const)]], st)
            if (not (b_const is None))
            else (
                lambda wr:
                    (
                        lambda sr:
                            xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[sym("var"), head(sr)]], tail(sr))
                    )(xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(wr)], [sym("imm-i"), 3]], tail(wr)))
            )(xa_air_h2l_emit_fresh("i64", "l.val.bits", [a0], st))
        )
        return xa_air_h2l_emit_facts(
            dsts,
            "call.rt",
            [[sym("imm-sym"), "rt_f64_to_str_raw"], [sym("var"), head(fr)]],
            facts,
            attrs,
            tail(fr)
        )
    else:
        return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st)

# True when the H->L kind map proves variable `x-op` is an `f64` or a fixnum, the exact kinds a `h.check` of that kind
# tests (its result is already substituted by its source): the same map licenses every consumer's unchecked fast path,
# and an inlined `f64` helper's parameter guard on a typed-vector element read is the case AIR-H facts cannot see.
def xa_air_h2l_check_known_p(kind, x_op, kmap):
    return (
        al_eq(xa_air_v_op_tag(x_op), sym("var")) and
        (
            (al_equal(kind, "f64") or al_equal(kind, "fix")) and
            al_equal(xa_sb_get_val(xa_air_v_op_arg1(x_op), kmap), kind)
        )
    )

# Dispatch one AIR-H instruction via O(1) flat-vector field reads; forward unchanged instructions verbatim.
def xa_air_h2l_inst(ins, valtbl, blocks, st):
    isv = vecp(ins)
    dsts = (ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins))
    op0 = (ins[2] if al_truthy(isv) else xa_air_inst_op(ins))
    op = (op0 if stringp(op0) else str(op0))
    src = (ins[5] if al_truthy(isv) else xa_air_inst_src(ins))
    c0st = st[5]
    st0 = (st if al_eq(c0st[3], src) else xa_air_h2l_st_set_src(st, src))
    vs = xa_air_h2l_st_vs(st0)
    action = (None if (vs is None) else xa_air_h2l_vs_action(dsts, vs))
    if al_eq(action, sym("skip")):
        return st0
    elif (not (action is None)):
        return xa_air_h2l_emit_dst(
            head(head(dsts)),
            "b1",
            "l.eq",
            [[sym("imm-i"), 0], [sym("imm-i"), (0 if al_eq(action, True) else 1)]],
            None,
            st0
        )
    else:
        orig_args = (ins[3] if al_truthy(isv) else xa_air_inst_args(ins))
        subst = st0[5][2]
        args = (
            orig_args
            if ((orig_args is None) or al_num_eq(al_len(subst), 0))
            else xa_air_h2l_subst_scan(orig_args, orig_args, subst)
        )
        c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
        if (al_num_eq(c0, 104) and al_equal(op, "h.const")):
            st1 = xa_air_h2l_emit_inst(ins, st0)
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-data"))):
                return xa_air_h2l_f64_const_raw(dsts, args, st1)
            else:
                return st1
        elif (al_num_eq(c0, 99) and al_equal(op, "call")):
            a0 = (ins[6] if al_truthy(isv) else xa_air_inst_attrs(ins))
            gc = xa_air_h2l_getor_callee(args, dsts, a0, valtbl, blocks, st0)
            if (not (gc is None)):
                return xa_air_h2l_lower_get_or(gc, dsts, args, a0, st0)
            else:
                a1 = (
                    xa_air_h2l_drop_attr(a0, "bmask")
                    if ((not (a0 is None)) and (not (xa_air_v_get_attr(a0, "bmask") is None)))
                    else a0
                )
                return xa_air_h2l_emit_inst(
                    (
                        ins
                        if (al_eq(args, orig_args) and al_eq(a1, a0))
                        else xa_air_mk_inst(dsts, op0, args, (ins[4] if al_truthy(isv) else xa_air_inst_facts(ins)), src, a1)
                    ),
                    st0
                )
        elif ((al_num_eq(c0, 108) and al_truthy(string_eq_at(op, 0, "l."))) or
            (al_num_eq(c0, 99) and al_equal(op, "call.clo"))):
            return xa_air_h2l_emit_inst(
                (
                    ins
                    if al_eq(args, orig_args)
                    else xa_air_mk_inst(
                        dsts,
                        op0,
                        args,
                        (ins[4] if al_truthy(isv) else xa_air_inst_facts(ins)),
                        src,
                        (ins[6] if al_truthy(isv) else xa_air_inst_attrs(ins))
                    )
                ),
                st0
            )
        else:
            return xa_air_h2l_inst_h(ins, op0, op, dsts, orig_args, args, (ins[4] if al_truthy(isv) else xa_air_inst_facts(ins)), src, (ins[6] if al_truthy(isv) else xa_air_inst_attrs(ins)), subst, valtbl, blocks, st0)

# After an `h.const` of an interned `f64` datum, materialize its raw IEEE-754 bits once with an `l.bitcast` of the
# exact pattern (`-0.0` keeps its sign bit; a NaN keeps the load) and record them in `f64-unbox-map`: every inline f64
# consumer the definition dominates uses that register instead of loading through the boxed constant, which DCE then
# drops when nothing needs the box.
def xa_air_h2l_f64_const_raw(dsts, args, st):
    a = (head(args) if pairp(args) else None)
    fv = (
        xa_sb_get_val(("$f:" + str(xa_air_v_op_arg1(a))), xa_air_h2l_st_dkmap(st))
        if (al_eq(xa_air_v_op_tag(a), sym("imm-data")) and pairp(dsts) and (tail(dsts) is None))
        else None
    )
    if ((not f64p(fv)) or (not al_num_eq(fv, fv))):
        return st
    else:
        r = xa_air_h2l_emit_fresh(
            "f64",
            "l.bitcast",
            [[sym("imm-type"), "f64"], [sym("imm-i"), xa_be_a64_f64_to_bits(fv)]],
            st
        )
        return xa_air_h2l_st_set_f64map(
            tail(r),
            xa_sb_put(head(head(dsts)), head(r), xa_air_h2l_st_f64map(tail(r)))
        )

# Lower simple H-ops before handing arithmetic and runtime specializations to the slow dispatch.
# local
def xa_air_h2l_inst_h(ins, op0, op, dsts, orig_args, args, facts, src, attrs, subst, valtbl, blocks, st0):
    if al_equal(op, "h.refine"):
        a0 = nth(0, args)
        if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
            pairp(dsts) and
            (xa_sb_get_val(head(head(dsts)), subst) is None)):
            return xa_air_h2l_emit_inst(
                (ins if al_eq(args, orig_args) else xa_air_mk_inst(dsts, op0, args, facts, src, attrs)),
                st0
            )
        elif al_eq(xa_air_v_op_tag(a0), sym("var")):
            return st0
        else:
            d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
            ty = ("val" if (d0ty is None) else d0ty)
            if al_equal(ty, "i64"):
                return xa_air_h2l_emit_facts(dsts, "l.add", [a0, [sym("imm-i"), 0]], facts, attrs, st0)
            else:
                return xa_air_h2l_emit_facts(dsts, "h.const", [a0], facts, attrs, st0)
    elif (al_equal(op, "h.check") and
        al_truthy(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), xa_air_h2l_st_kmap(st0)))):
        return st0
    elif al_equal(op, "h.check"):
        kind = xa_air_v_op_arg1(nth(0, args))
        x_op = nth(1, args)
        is_var = al_eq(xa_air_v_op_tag(x_op), sym("var"))
        imr = (cons(None, st0) if al_truthy(is_var) else xa_air_h2l_emit_fresh("val", "h.const", [x_op], st0))
        chk_op = (x_op if al_truthy(is_var) else [sym("var"), head(imr)])
        ir = xa_air_h2l_emit_is(kind, chk_op, None, tail(imr))
        cvar = head(ir)
        bro = xa_air_h2l_fresh_blk(tail(ir))
        oblk = head(bro)
        i64_p = al_equal(kind, "fix")
        brt = (
            xa_air_h2l_fresh_blk(tail(bro))
            if al_truthy(i64_p)
            else xa_air_h2l_ensure_type_trap_blk("type", src, tail(bro))
        )
        tblk = head(brt)
        st1 = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_air_h2l_open_blk(oblk, None, None, __th_2)
                    )(xa_air_h2l_emit_trap_blk_val(tblk, "i64", chk_op, src, __th_1))
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(cvar, oblk, None, tblk, None, src), tail(brt)))
            if al_truthy(i64_p)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_air_h2l_open_blk(oblk, None, None, __th_2)
                    )(xa_air_h2l_finish_local_trap_blk("type", tblk, src, __th_1))
            )(xa_air_h2l_close_blk(xa_air_h2l_br_term(cvar, oblk, None, tblk, None, src), tail(brt)))
        )
        if al_truthy(is_var):
            return st1
        else:
            return xa_air_h2l_emit_facts(dsts, "h.const", [x_op], facts, attrs, st1)
    elif al_equal(op, "h.null?"):
        dst = (nth(0, head(dsts)) if pairp(dsts) else None)
        wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [nth(0, args)], st0)
        return xa_air_h2l_emit_dst(dst, "b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), 7]], attrs, tail(wr))
    elif (al_equal(op, "h.eq") or al_equal(op, "h.ne")):
        dst = (nth(0, head(dsts)) if pairp(dsts) else None)
        lcmp = ("l.eq" if al_equal(op, "h.eq") else "l.ne")
        ar = xa_air_h2l_emit_fresh("i64", "l.val.bits", [nth(0, args)], st0)
        br = xa_air_h2l_emit_fresh("i64", "l.val.bits", [nth(1, args)], tail(ar))
        return xa_air_h2l_emit_dst(
            dst,
            "b1",
            lcmp,
            [[sym("var"), head(ar)], [sym("var"), head(br)]],
            attrs,
            tail(br)
        )
    elif al_equal(op, "h.is"):
        dst = (nth(0, head(dsts)) if pairp(dsts) else None)
        kind = xa_air_v_op_arg1(nth(0, args))
        x_op = nth(1, args)
        return tail(xa_air_h2l_emit_is(kind, x_op, dst, st0))
    elif al_equal(op, "h.cons"):
        return xa_air_h2l_emit_cons(nth(0, args), nth(1, args), (nth(0, head(dsts)) if pairp(dsts) else None), facts, attrs, st0)
    elif al_equal(op, "h.equal"):
        dst = (nth(0, head(dsts)) if pairp(dsts) else None)
        has_a0 = pairp(args)
        has_a1 = (pairp(tail(args)) if al_truthy(has_a0) else None)
        dkm = xa_air_h2l_st_dkmap(st0)
        kb1 = (xa_air_h2l_eqv_imm_bits(nth(1, args), valtbl, blocks) if al_truthy(has_a1) else None)
        kb0 = (
            xa_air_h2l_eqv_imm_bits(nth(0, args), valtbl, blocks)
            if ((kb1 is None) and al_truthy(has_a0))
            else None
        )
        s1 = (xa_air_h2l_short_str_const(nth(1, args), valtbl, blocks, dkm) if al_truthy(has_a1) else None)
        s0 = (
            xa_air_h2l_short_str_const(nth(0, args), valtbl, blocks, dkm)
            if ((s1 is None) and al_truthy(has_a0))
            else None
        )
        if ((not (kb1 is None)) and al_truthy(has_a0) and al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))):
            wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [nth(0, args)], st0)
            return xa_air_h2l_emit_dst(
                dst,
                "b1",
                "l.eq",
                [[sym("var"), head(wr)], [sym("imm-i"), kb1]],
                attrs,
                tail(wr)
            )
        elif ((not (kb0 is None)) and al_truthy(has_a1) and al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))):
            wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [nth(1, args)], st0)
            return xa_air_h2l_emit_dst(
                dst,
                "b1",
                "l.eq",
                [[sym("var"), head(wr)], [sym("imm-i"), kb0]],
                attrs,
                tail(wr)
            )
        elif ((not (s1 is None)) and
            al_truthy(has_a0) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_truthy(xa_air_h2l_op_may_be_kind_p(nth(0, args), xa_air_h2l_st_kmap(st0), valtbl, blocks, "string"))):
            return xa_air_h2l_emit_equal_str(nth(0, args), s1, dst, st0)
        elif ((not (s0 is None)) and
            al_truthy(has_a1) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), xa_air_h2l_st_kmap(st0), valtbl, blocks, "string"))):
            return xa_air_h2l_emit_equal_str(nth(1, args), s0, dst, st0)
        else:
            srr = xa_air_h2l_emit_fresh("val", "call.rt", cons([sym("imm-sym"), "rt_b_equal"], args), st0)
            swr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[sym("var"), head(srr)]], tail(srr))
            return xa_air_h2l_emit_dst(
                dst,
                "b1",
                "l.ne",
                [[sym("var"), head(swr)], [sym("imm-i"), 7]],
                attrs,
                tail(swr)
            )
    elif (al_equal(op, "h.car") or al_equal(op, "h.cdr")):
        return xa_air_h2l_lower_car_cdr(op, dsts, orig_args, args, attrs, valtbl, blocks, st0)
    elif (al_equal(op, "h.vec.new") and (xa_list_len(args) <= 12)):
        return xa_air_h2l_emit_vec_new(args, (nth(0, head(dsts)) if pairp(dsts) else None), facts, attrs, st0)
    else:
        return xa_air_h2l_inst_slow(ins, op, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0)

# Check the kind attribute and the operand's aliases before looking up its defining AIR instruction.
def xa_air_h2l_arg_fix_p(j, ak, orig_args, args, kmap, valtbl, blocks):
    return (
        True
        if al_equal(ak, "fix")
        else al_or(
            xa_air_h2l_op_is_kind_p(nth(j, orig_args), kmap, "fix"),
            lambda: (
                lambda a:
                    al_or(
                        xa_air_h2l_op_is_kind_p(a, kmap, "fix"),
                        lambda: xa_air_h2l_op_known_fix_p(a, valtbl, blocks)
                    )
            )(nth(j, args))
        )
    )

# Choose the vector length fast path from known allocation, kind, or a published header.
# local
def xa_air_h2l_lower_vec_len_op(orig_args, args, valtbl, st0, kmap, dst, has_a0, ak0):
    kvn = al_or(xa_air_h2l_known_vec_new_p(nth(0, args), valtbl), lambda: xa_air_h2l_vs_plain_p(dst, st0))
    kv = (
        kvn
        if al_truthy(kvn)
        else (
            True
            if al_equal(ak0, "vec")
            else al_or(
                (xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "vec") if pairp(orig_args) else None),
                lambda: al_or(
                    (xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "vec") if al_truthy(has_a0) else None),
                    lambda: (
                        al_bool((not (xa_air_h2l_vs_hdr_get(nth(0, args), st0) is None)))
                        if al_truthy(has_a0)
                        else None
                    )
                )
            )
        )
    )
    return xa_air_h2l_emit_vec_len(nth(0, args), dst, kvn, kv, st0)

# Resolve the vector and index facts, including normalized negative constant indices.
# local
def xa_air_h2l_lower_vec_ref_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a0, ak0, ak1):
    is_i64 = al_equal(xa_air_v_op_type(nth(1, args), valtbl), "i64")
    b_const = (None if al_truthy(is_i64) else xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks))
    kfix1 = (
        True
        if (not (b_const is None))
        else xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
    )
    cvi = xa_air_h2l_const_vec_info(nth(0, args), valtbl, blocks, st0)
    kvn = (
        True
        if (not (cvi is None))
        else al_or(xa_air_h2l_known_vec_new_p(nth(0, args), valtbl), lambda: xa_air_h2l_vs_plain_p(dst, st0))
    )
    kv = (
        kvn
        if al_truthy(kvn)
        else (
            True
            if al_equal(ak0, "vec")
            else al_or(
                (xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "vec") if pairp(orig_args) else None),
                lambda: al_or(
                    (xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "vec") if al_truthy(has_a0) else None),
                    lambda: (
                        al_bool((not (xa_air_h2l_vs_hdr_get(nth(0, args), st0) is None)))
                        if al_truthy(has_a0)
                        else None
                    )
                )
            )
        )
    )
    ck0 = xa_air_h2l_const_nonneg_idx(nth(1, args), is_i64, b_const, 268435454)
    ck = (xa_air_h2l_vs_negk(dst, st0) if (ck0 is None) else ck0)
    nn = xa_air_h2l_idx_nonneg_p(nth(1, args), ck, valtbl)
    cvi_inb = (
        (
            True
            if ((not (ck is None)) and (ck < head(cvi)))
            else (
                al_bool((head(cvi) >= 256))
                if al_truthy(xa_air_h2l_str_byte_idx_p(nth(1, args), valtbl))
                else None
            )
        )
        if (not (cvi is None))
        else None
    )
    cvi_fix = (tail(cvi) if (not (cvi is None)) else None)
    return xa_air_h2l_emit_vec_ref(nth(0, args), nth(1, args), is_i64, kfix1, nn, kvn, kv, ck, cvi_inb, cvi_fix, dst, st0)

# Use a known string kind to omit the redundant length guard.
# local
def xa_air_h2l_lower_str_len_op(orig_args, args, st0, kmap, dst, has_a0, ak0):
    ks = (
        True
        if al_equal(ak0, "string")
        else al_or(
            (xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "string") if pairp(orig_args) else None),
            lambda: (xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "string") if al_truthy(has_a0) else None)
        )
    )
    return xa_air_h2l_emit_str_len(nth(0, args), dst, ks, st0)

# Resolve string and byte-index facts before emitting the guarded byte load.
# local
def xa_air_h2l_lower_str_byte_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a0, ak0, ak1):
    ks = (
        True
        if al_equal(ak0, "string")
        else al_or(
            (xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "string") if pairp(orig_args) else None),
            lambda: (xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "string") if al_truthy(has_a0) else None)
        )
    )
    is_i64 = al_equal(xa_air_v_op_type(nth(1, args), valtbl), "i64")
    b_const = (None if al_truthy(is_i64) else xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks))
    kfix1 = (
        True
        if (not (b_const is None))
        else xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
    )
    ck = xa_air_h2l_const_nonneg_idx(nth(1, args), is_i64, b_const, 2147483600)
    return xa_air_h2l_emit_str_byte(nth(0, args), nth(1, args), is_i64, ks, kfix1, ck, dst, st0)

# Dispatch `h.map.get` to its specialized 1-level inline HAMT fast path (`-O2` non-compact: symbol, fixnum,
# short-string, or dynamic; `-O1`/`--wasm-compact`: symbol-only inline, delegating other keys to `rt_b_map_get_raw`).
# local
def xa_air_h2l_lower_map_get_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a1, ak1):
    a1 = (nth(1, args) if al_truthy(has_a1) else None)
    oa1 = (nth(1, orig_args) if (pairp(orig_args) and pairp(tail(orig_args))) else None)
    o2_p = xa_air_h2l_st_o2_p(st0)
    ksym = (
        True
        if al_equal(ak1, "symbol")
        else (
            True
            if al_equal(ak1, "sym")
            else al_or(
                (
                    al_or(
                        xa_air_h2l_op_is_kind_p(oa1, kmap, "symbol"),
                        lambda: xa_air_h2l_op_is_kind_p(oa1, kmap, "sym")
                    )
                    if (not (oa1 is None))
                    else None
                ),
                lambda: (
                    al_or(
                        xa_air_h2l_op_is_kind_p(a1, kmap, "symbol"),
                        lambda: xa_air_h2l_op_is_kind_p(a1, kmap, "sym")
                    )
                    if al_truthy(has_a1)
                    else None
                )
            )
        )
    )
    kfix = (
        (
            (
                (
                    True
                    if al_equal(ak1, "fix")
                    else (
                        True
                        if (not (xa_air_h2l_const_fixnum(a1, valtbl, blocks) is None))
                        else xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
                    )
                )
                if al_truthy(has_a1)
                else None
            )
            if (not al_truthy(ksym))
            else None
        )
        if al_truthy(o2_p)
        else None
    )
    kstr = (
        (
            (
                (
                    (
                        True
                        if al_equal(ak1, "string")
                        else (
                            True
                            if al_equal(ak1, "str")
                            else al_or(
                                (
                                    al_or(
                                        xa_air_h2l_op_is_kind_p(oa1, kmap, "string"),
                                        lambda: xa_air_h2l_op_is_kind_p(oa1, kmap, "str")
                                    )
                                    if (not (oa1 is None))
                                    else None
                                ),
                                lambda: al_or(
                                    xa_air_h2l_op_is_kind_p(a1, kmap, "string"),
                                    lambda: xa_air_h2l_op_is_kind_p(a1, kmap, "str")
                                )
                            )
                        )
                    )
                    if al_truthy(has_a1)
                    else None
                )
                if (not al_truthy(kfix))
                else None
            )
            if (not al_truthy(ksym))
            else None
        )
        if al_truthy(o2_p)
        else None
    )
    may_id = (
        (
            True
            if (not al_truthy(has_a1))
            else al_or(
                xa_air_h2l_op_may_be_kind_p(a1, kmap, valtbl, blocks, "symbol"),
                lambda: xa_air_h2l_op_may_be_kind_p(a1, kmap, valtbl, blocks, "fix")
            )
        )
        if al_truthy(o2_p)
        else None
    )
    if al_truthy(ksym):
        return xa_air_h2l_emit_map_get(nth(0, args), a1, True, dst, st0)
    elif al_truthy(kfix):
        return xa_air_h2l_emit_map_get_fix(nth(0, args), a1, dst, st0)
    elif al_truthy(kstr):
        return xa_air_h2l_emit_map_get_str(nth(0, args), a1, dst, st0)
    elif al_truthy(may_id):
        return xa_air_h2l_emit_map_get(nth(0, args), a1, None, dst, st0)
    else:
        return xa_air_h2l_emit_map_get_raw(nth(0, args), a1, dst, st0)

# Resolve the map receiver and symbol key facts of a runtime `has` call and lower it inline.
# local
def xa_air_h2l_lower_map_has_op(orig_args, args, st0, kmap, dst, ak1, ak2):
    oa = (orig_args if (pairp(orig_args) and al_num_eq(xa_list_len(orig_args), 3)) else args)
    km = (
        True
        if al_equal(ak1, "map")
        else al_or(
            xa_air_h2l_op_is_kind_p(nth(1, oa), kmap, "map"),
            lambda: xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "map")
        )
    )
    ks = (
        True
        if al_equal(ak2, "symbol")
        else (
            True
            if al_equal(ak2, "sym")
            else al_or(
                xa_air_h2l_op_is_kind_p(nth(2, oa), kmap, "symbol"),
                lambda: al_or(
                    xa_air_h2l_op_is_kind_p(nth(2, oa), kmap, "sym"),
                    lambda: al_or(
                        xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "symbol"),
                        lambda: xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "sym")
                    )
                )
            )
        )
    )
    return xa_air_h2l_emit_map_has(nth(1, args), nth(2, args), km, ks, dst, st0)

# Reuse the raw f64 SSA value when it is a variable, otherwise call the boxer.
# local
def xa_air_h2l_lower_f64_box_op(dsts, args, facts, attrs, st0, dst):
    fv = (xa_air_v_op_arg1(nth(0, args)) if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) else None)
    if (fv is None):
        return xa_air_h2l_emit_facts(
            dsts,
            "call.rt",
            cons([sym("imm-sym"), "rt_f64_box"], args),
            facts,
            attrs,
            st0
        )
    else:
        return tail(xa_air_h2l_box_f64_to(fv, dst, facts, attrs, st0))

# Pass the proven f64 kind to the unbox emitter when a redundant check can be skipped.
# local
def xa_air_h2l_lower_f64_unbox_op(orig_args, args, st0, kmap, dst, has_a0, ak0):
    kf = (
        True
        if al_equal(ak0, "f64")
        else al_or(
            (xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "f64") if pairp(orig_args) else None),
            lambda: (xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "f64") if al_truthy(has_a0) else None)
        )
    )
    return xa_air_h2l_emit_f64_unbox(nth(0, args), kf, dst, st0)

# Resolve an exact typed vector kind and lower its runtime length call.
# local
def xa_air_h2l_lower_rt_tvec_len(orig_args, args, st0, kmap, dst, ak1, cname):
    kd = xa_air_h2l_tvec_len_kind(cname)
    return xa_air_h2l_emit_tvec_len(nth(1, args), xa_air_h2l_tlen_subtag(kd), xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, kd), cname, dst, st0)

# Use kind, index, and bounds facts to lower a runtime typed vector read.
# local
def xa_air_h2l_lower_rt_tvec_ref(orig_args, args, facts, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2, cname, tvk, tvk0):
    a1 = nth(2, args)
    c2 = xa_air_h2l_const_fixnum(a1, valtbl, blocks)
    kf2 = (
        True
        if al_equal(ak2, "fix")
        else (
            True
            if (not (c2 is None))
            else al_or(
                xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
                lambda: xa_air_h2l_op_known_fix_p(a1, valtbl, blocks)
            )
        )
    )
    ck1 = xa_air_h2l_const_nonneg_idx(a1, None, c2, 268435454)
    ck = (xa_air_h2l_vs_negk(dst, st0) if (ck1 is None) else ck1)
    known = (
        al_bool((not (tvk0 is None)))
        if al_equal(cname, "rt_b_at")
        else xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, xa_air_h2l_tvec_kind_str(tvk))
    )
    vinb = xa_air_h2l_vs_inb_p(dst, st0)
    inb = (vinb if (not (ck is None)) else (sym("var") if al_truthy(vinb) else None))
    return xa_air_h2l_emit_tvec_ref(tvk, cname, nth(1, args), a1, known, ck, kf2, inb, dst, facts, attrs, st0)

# Dispatch polymorphic len using known string, vector, or typed-vector facts.
# local
def xa_air_h2l_lower_rt_len(ins, dsts, orig_args, args, facts, src, attrs, valtbl, st0, kmap, dst, ak1, cname):
    a0 = nth(1, args)
    oa0 = (nth(1, orig_args) if (pairp(orig_args) and pairp(tail(orig_args))) else a0)
    ks = (
        True
        if al_equal(ak1, "string")
        else al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
            lambda: al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
                lambda: al_or(
                    xa_air_h2l_op_is_kind_p(a0, kmap, "string"),
                    lambda: xa_air_h2l_op_is_kind_p(a0, kmap, "str")
                )
            )
        )
    )
    kvn = al_or(xa_air_h2l_known_vec_new_p(a0, valtbl), lambda: xa_air_h2l_vs_plain_p(dst, st0))
    kv = (
        kvn
        if al_truthy(kvn)
        else (
            True
            if al_equal(ak1, "vec")
            else al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "vec"),
                lambda: al_or(
                    xa_air_h2l_op_is_kind_p(a0, kmap, "vec"),
                    lambda: al_bool((not (xa_air_h2l_vs_hdr_get(a0, st0) is None)))
                )
            )
        )
    )
    tl = xa_air_h2l_arg_tlen_kind(1, ak1, orig_args, args, kmap)
    if al_truthy(ks):
        return xa_air_h2l_emit_str_len(a0, dst, True, st0)
    elif al_truthy(kv):
        return xa_air_h2l_emit_vec_len(a0, dst, kvn, True, st0)
    elif ((not (tl is None)) and (not (dst is None))):
        return xa_air_h2l_emit_tvec_len(a0, xa_air_h2l_tlen_subtag(tl), True, cname, dst, st0)
    else:
        return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st0)

# Dispatch polymorphic at to the best known string or vector path, or keep the call.
# local
def xa_air_h2l_lower_rt_at(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2):
    a0 = nth(1, args)
    a1 = nth(2, args)
    oa0 = (nth(1, orig_args) if (pairp(orig_args) and pairp(tail(orig_args))) else a0)
    ks = (
        True
        if al_equal(ak1, "string")
        else al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
            lambda: al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
                lambda: al_or(
                    xa_air_h2l_op_is_kind_p(a0, kmap, "string"),
                    lambda: xa_air_h2l_op_is_kind_p(a0, kmap, "str")
                )
            )
        )
    )
    kvn = al_or(xa_air_h2l_known_vec_new_p(a0, valtbl), lambda: xa_air_h2l_vs_plain_p(dst, st0))
    kv = (
        kvn
        if al_truthy(kvn)
        else (
            True
            if al_equal(ak1, "vec")
            else al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "vec"),
                lambda: al_or(
                    xa_air_h2l_op_is_kind_p(a0, kmap, "vec"),
                    lambda: al_bool((not (xa_air_h2l_vs_hdr_get(a0, st0) is None)))
                )
            )
        )
    )
    c2 = xa_air_h2l_const_fixnum(a1, valtbl, blocks)
    kf2 = (
        True
        if al_equal(ak2, "fix")
        else (
            True
            if (not (c2 is None))
            else al_or(
                xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
                lambda: xa_air_h2l_op_known_fix_p(a1, valtbl, blocks)
            )
        )
    )
    ck = xa_air_h2l_const_nonneg_idx(a1, None, c2, 268435454)
    if al_truthy(ks):
        return xa_air_h2l_emit_str_byte(a0, a1, None, True, kf2, ck, dst, st0)
    elif al_truthy(kv):
        cvi = xa_air_h2l_const_vec_info(a0, valtbl, blocks, st0)
        kvn1 = (kvn if al_truthy(kvn) else al_bool((not (cvi is None))))
        cvi_inb = (
            (
                True
                if ((not (ck is None)) and (ck < head(cvi)))
                else (al_bool((head(cvi) >= 256)) if al_truthy(xa_air_h2l_str_byte_idx_p(a1, valtbl)) else None)
            )
            if (not (cvi is None))
            else None
        )
        cvi_fix = (tail(cvi) if (not (cvi is None)) else None)
        return xa_air_h2l_emit_vec_ref(a0, a1, None, kf2, xa_air_h2l_idx_nonneg_p(a1, ck, valtbl), kvn1, True, ck, cvi_inb, cvi_fix, dst, st0)
    elif (al_eq(xa_air_v_op_tag(a0), sym("var")) and
        al_eq(xa_air_v_op_tag(a1), sym("var")) and
        (not (dst is None)) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(a0, kmap, valtbl, blocks, "vec"))):
        return xa_air_h2l_emit_at_fast(a0, a1, ck, kf2, dst, st0)
    else:
        return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st0)

# Skip integer validation for the buffer mutation when the byte is a known fixnum, and the builder guards when a
# dominating fact proves the builder.
# local
def xa_air_h2l_lower_rt_push_byte(orig_args, args, valtbl, blocks, st0, kmap, dst, ak1, ak2):
    b_op = nth(2, args)
    kf = (
        True
        if al_equal(ak2, "fix")
        else al_or(
            xa_air_h2l_op_is_kind_p(b_op, kmap, "fix"),
            lambda: xa_air_h2l_op_known_fix_p(b_op, valtbl, blocks)
        )
    )
    return xa_air_h2l_emit_strbuf_push_byte(args, kf, xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "strbuf"), dst, st0)

# Resolve string and fixnum kind facts before entering the inline whitespace scan.
# local
def xa_air_h2l_lower_rt_skip_ws(orig_args, args, valtbl, blocks, st0, kmap, dst, ak1, ak2):
    a0 = nth(1, args)
    a1 = nth(2, args)
    oa0 = (nth(1, orig_args) if (pairp(orig_args) and pairp(tail(orig_args))) else a0)
    oa1 = (
        nth(2, orig_args)
        if (pairp(orig_args) and pairp(tail(orig_args)) and pairp(tail(tail(orig_args))))
        else a1
    )
    ks = (
        True
        if al_equal(ak1, "string")
        else al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
            lambda: al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
                lambda: al_or(
                    xa_air_h2l_op_is_kind_p(a0, kmap, "string"),
                    lambda: xa_air_h2l_op_is_kind_p(a0, kmap, "str")
                )
            )
        )
    )
    kf = (
        True
        if al_equal(ak2, "fix")
        else al_or(
            xa_air_h2l_op_is_kind_p(oa1, kmap, "fix"),
            lambda: al_or(
                xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
                lambda: xa_air_h2l_op_known_fix_p(a1, valtbl, blocks)
            )
        )
    )
    return xa_air_h2l_emit_skip_ws(a0, a1, ks, kf, dst, st0)

# Unbox an explicit FP operation's operand, retaining the checked runtime conversion for unknown numeric values.
# local
def xa_air_h2l_fpx_arg(op, single, orig, kmap, st):
    known = al_or(
        xa_air_h2l_op_is_kind_p(op, kmap, "f64"),
        lambda: al_or(
            xa_air_h2l_op_is_kind_p(orig, kmap, "f64"),
            lambda: al_bool((not (xa_air_h2l_lookup_unboxed_f64(op, st) is None)))
        )
    )
    raw = (
        xa_air_h2l_unbox_f64_chk(op, True, None, xa_air_h2l_st_src(st), st)
        if al_truthy(known)
        else xa_air_h2l_emit_fresh("f64", "call.rt", [[sym("imm-sym"), "rt_f64_unbox"], op], st)
    )
    if al_truthy(single):
        return xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", [[sym("var"), head(raw)]], tail(raw))
    else:
        return raw

# Emit one explicitly fused operation; binary32 rounds operands first and widens only the result for boxing.
# local
def xa_air_h2l_fpx_fma(single, args, orig, kmap, dst, facts, attrs, st):
    a = xa_air_h2l_fpx_arg(nth(1, args), single, nth(1, orig), kmap, st)
    b = xa_air_h2l_fpx_arg(nth(2, args), single, nth(2, orig), kmap, tail(a))
    c = xa_air_h2l_fpx_arg(nth(3, args), single, nth(3, orig), kmap, tail(b))
    f = xa_air_h2l_emit_fresh(
        ("f32" if al_truthy(single) else "f64"),
        "l.fma",
        [[sym("var"), head(a)], [sym("var"), head(b)], [sym("var"), head(c)]],
        tail(c)
    )
    r = (
        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[sym("var"), head(f)]], tail(f))
        if al_truthy(single)
        else f
    )
    return tail(xa_air_h2l_box_f64_to(head(r), dst, facts, attrs, tail(r)))

# Convert a checked integer's low 16 bits and box the widened result without intervening arithmetic.
# local
def xa_air_h2l_fpx_widen(op, known, dst, facts, attrs, st):
    w = (
        xa_air_h2l_emit_fresh("i64", "l.val.bits", [op], st)
        if al_truthy(known)
        else xa_air_h2l_emit_fresh("i64", "call.rt", [[sym("imm-sym"), "rt_val_to_i64"], op], st)
    )
    i = (
        xa_air_h2l_emit_fresh("i64", "l.sar", [[sym("var"), head(w)], [sym("imm-i"), 3]], tail(w))
        if al_truthy(known)
        else w
    )
    f = xa_air_h2l_emit_fresh("f32", "l.f16.widen", [[sym("var"), head(i)]], tail(i))
    r = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[sym("var"), head(f)]], tail(f))
    return tail(xa_air_h2l_box_f64_to(head(r), dst, facts, attrs, tail(r)))

# The narrowed unsigned 16-bit pattern always fits in a fixnum, so no integer allocation is needed.
# local
def xa_air_h2l_fpx_narrow(op, orig, kmap, dst, st):
    f = xa_air_h2l_fpx_arg(op, True, orig, kmap, st)
    h = xa_air_h2l_emit_fresh("i64", "l.f16.narrow", [[sym("var"), head(f)]], tail(f))
    w = xa_air_h2l_emit_fresh("i64", "l.shl", [[sym("var"), head(h)], [sym("imm-i"), 3]], tail(h))
    return xa_air_h2l_emit_dst(dst, "val", "l.fix.word", [[sym("var"), head(w)]], [["tag0", True]], tail(w))

# Specialize numeric runtime calls when operand facts justify a fast path.
# Otherwise preserve the original call with its rewritten operands.
# local
def xa_air_h2l_lower_rt_number(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, cname, blop, cpred):
    if (al_truthy(dst) and
        (al_equal(cname, "rt_b_f64_fma") or al_equal(cname, "rt_b_f32_fma")) and
        al_num_eq(xa_list_len(args), 4)):
        return xa_air_h2l_fpx_fma(al_equal(cname, "rt_b_f32_fma"), args, orig_args, kmap, dst, facts, attrs, st0)
    elif (al_truthy(dst) and al_equal(cname, "rt_b_f16_bits_to_f32") and al_num_eq(xa_list_len(args), 2)):
        return xa_air_h2l_fpx_widen(nth(1, args), xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks), dst, facts, attrs, st0)
    elif (al_truthy(dst) and al_equal(cname, "rt_b_f32_to_f16_bits") and al_num_eq(xa_list_len(args), 2)):
        return xa_air_h2l_fpx_narrow(nth(1, args), nth(1, orig_args), kmap, dst, st0)
    elif (al_truthy(xa_air_h2l_f2i_p(cname, args, valtbl, dst)) and
        (al_equal(cname, "rt_b_f64_to_int") or
            (not (xa_air_h2l_lookup_unboxed_f64(nth(1, args), st0) is None)) or
            al_truthy(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64")))):
        return xa_air_h2l_emit_f64_to_int(cname, nth(1, args), xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64"), dst, st0)
    elif ((al_equal(cname, "rt_b_f64") or al_equal(cname, "rt_b_f64_i64")) and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
        b_const = xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks)
        kfix1 = (
            True
            if (not (b_const is None))
            else xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
        )
        uvf = xa_air_h2l_lookup_unboxed_f64(nth(1, args), st0)
        kf64 = (True if (not (uvf is None)) else xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64"))
        non_str = (
            al_bool((not al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, orig_args), kmap, valtbl, blocks, "string")))) or
            al_bool((not al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "string"))))
        )
        num_p = (
            True
            if al_equal(cname, "rt_b_f64_i64")
            else (
                non_str
                if al_truthy(non_str)
                else al_or(
                    xa_air_h2l_op_is_num_p(nth(1, orig_args), valtbl, blocks, kmap, 3),
                    lambda: xa_air_h2l_op_is_num_p(nth(1, args), valtbl, blocks, kmap, 3)
                )
            )
        )
        if al_truthy(kfix1):
            return xa_air_h2l_emit_f64_from_fix(nth(1, args), b_const, dst, facts, attrs, st0)
        elif al_truthy(kf64):
            a1 = nth(1, args)
            elide_d = (xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0)) if (not (dst is None)) else None)
            is_var = al_eq(xa_air_v_op_tag(a1), sym("var"))
            elide_s = (xa_sb_has_p(xa_air_v_op_arg1(a1), xa_air_h2l_st_elidebox(st0)) if al_truthy(is_var) else None)
            if (dst is None):
                return st0
            elif (al_truthy(is_var) and (not al_truthy(elide_d)) and (not al_truthy(elide_s))):
                brj = xa_air_h2l_fresh_blk(st0)
                jblk = head(brj)
                st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, [xa_air_v_op_arg1(a1)], src), tail(brj))
                st2 = xa_air_h2l_open_blk(jblk, [[dst, "val", None]], None, st1)
                if (uvf is None):
                    return st2
                else:
                    return xa_air_h2l_st_set_f64map(st2, xa_sb_put(dst, uvf, xa_air_h2l_st_f64map(st2)))
            else:
                fr = xa_air_h2l_unbox_f64_chk(a1, True, None, src, st0)
                return tail(xa_air_h2l_box_f64_to(head(fr), dst, facts, attrs, tail(fr)))
        elif ((not (dst is None)) and al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0)))):
            return xa_air_h2l_emit_f64_dyn_unboxed_ex(nth(1, args), dst, num_p, st0)
        elif al_truthy(num_p):
            return xa_air_h2l_emit_f64_num(nth(1, args), dst, facts, attrs, st0)
        else:
            return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st0)
    elif (al_equal(cname, "rt_b_f64_to_str") and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
        b_const = xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks)
        kfix1 = (
            True
            if (not (b_const is None))
            else xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
        )
        return xa_air_h2l_emit_f64_to_str(ins, args, orig_args, dsts, facts, attrs, kmap, kfix1, b_const, src, st0)
    elif ((not (blop is None)) and
        al_num_eq(xa_list_len(args), 3) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "f64")) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(2, args), kmap, valtbl, blocks, "f64"))):
        ka = al_or(
            xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
            lambda: xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
        )
        kb = al_or(
            xa_air_h2l_op_is_kind_p(nth(2, orig_args), kmap, "f64"),
            lambda: xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "f64")
        )
        return xa_air_h2l_emit_f64_bin(blop, cname, nth(1, args), nth(2, args), ka, kb, dst, facts, attrs, st0)
    elif ((not (xa_air_h2l_f64_un_lop(cname) is None)) and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "f64"))):
        ka = al_or(
            xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
            lambda: xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
        )
        return xa_air_h2l_emit_f64_unop(xa_air_h2l_f64_un_lop(cname), cname, nth(1, args), ka, dst, facts, attrs, st0)
    elif ((not (cpred is None)) and
        al_num_eq(xa_list_len(args), 3) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "f64")) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(2, args), kmap, valtbl, blocks, "f64"))):
        ka = al_or(
            xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
            lambda: xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
        )
        kb = al_or(
            xa_air_h2l_op_is_kind_p(nth(2, orig_args), kmap, "f64"),
            lambda: xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "f64")
        )
        return xa_air_h2l_emit_f64_cmp(cpred, cname, nth(1, args), nth(2, args), ka, kb, dst, st0)
    else:
        return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st0)

# True for an `f64-vec-sum` / `f64-vec-dot` runtime call with a destination and val operands: it lowers through the
# raw-f64 entry (`xa-air-h2l-emit-f64v-red`), and the box-elision scan treats its result as an f64 box candidate.
def xa_air_h2l_f64v_red_p(cname, args, dst, valtbl):
    return (
        (
            True
            if (al_equal(cname, "rt_b_f64_vec_sum") and
                al_num_eq(xa_list_len(args), 2) and
                al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val"))
            else (
                True
                if (al_equal(cname, "rt_b_f64_vec_dot") and
                    al_num_eq(xa_list_len(args), 3) and
                    al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
                    al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val"))
                else (
                    (xa_air_h2l_all_val_ops_p(tail(args), valtbl) if al_num_eq(xa_list_len(args), 5) else None)
                    if (al_equal(cname, "rt_ext_bytes_f32_dot_at") or al_equal(cname, "rt_ext_bytes_f32_l2_at"))
                    else None
                )
            )
        )
        if (not (dst is None))
        else None
    )

# Lower `f64-vec-sum` / `f64-vec-dot` through its raw-f64 runtime entry (`rt_b_f64_vec_sum_u` / `_dot_u`, the same
# checks and charges): the result joins `f64-unbox-map`, and its box is built only when a boxed use remains.
def xa_air_h2l_emit_f64v_red(cname, args, dst, facts, attrs, st):
    ur = xa_air_h2l_emit_fresh("f64", "call.rt", cons([sym("imm-sym"), (cname + "_u")], tail(args)), st)
    return tail(xa_air_h2l_box_f64_to(head(ur), dst, facts, attrs, tail(ur)))

# `(kind . entry)` for an `f64-vec-axpy` (allocating or in-place) or `f64-vec-scale` runtime call with a destination
# and val operands: kind 'f64-sc1 (the scalar is operand 1, axpy) or 'f64-sc2 (operand 2, scale) and the raw-scalar
# runtime entry `xa-air-h2l-emit-f64v-sc` lowers it through, else nil. The box-elision scans treat the scalar
# operand as an unboxed f64 consumer and the vector operands as boxed uses.
def xa_air_h2l_f64v_sc_site(cname, args, dst, valtbl):
    n = xa_list_len(args)
    if ((dst is None) or
        (n < 3) or
        (n > 4) or
        (not al_truthy(xa_air_h2l_all_val_ops_p(tail(args), valtbl)))):
        return None
    elif (al_num_eq(n, 4) and al_equal(cname, "rt_b_f64_vec_axpy")):
        return cons(sym("f64-sc1"), "rt_b_f64_vec_axpy_u")
    elif (al_num_eq(n, 4) and al_equal(cname, "rt_fbip_f64_vec_axpy")):
        return cons(sym("f64-sc1"), "rt_fbip_f64_vec_axpy_u")
    elif (al_num_eq(n, 3) and al_equal(cname, "rt_b_f64_vec_scale")):
        return cons(sym("f64-sc2"), "rt_b_f64_vec_scale_u")
    else:
        return None

# True when every operand in `ops` has type `val`.
def xa_air_h2l_all_val_ops_p(ops, valtbl):
    if (ops is None):
        return True
    elif (not al_equal(xa_air_v_op_type(head(ops), valtbl), "val")):
        return None
    else:
        return xa_air_h2l_all_val_ops_p(tail(ops), valtbl)

# Operand index of the f64 scalar of an `xa-air-h2l-f64v-sc-site` kind.
def xa_air_h2l_f64v_sc_idx(kind):
    if al_eq(kind, sym("f64-sc1")):
        return 1
    else:
        return 2

# The vector operands (all but the callee symbol and the scalar) of an `xa-air-h2l-f64v-sc-site` call.
def xa_air_h2l_f64v_sc_rest(kind, args):
    if al_eq(kind, sym("f64-sc1")):
        return [nth(2, args), nth(3, args)]
    else:
        return [nth(1, args)]

# Lower an `xa-air-h2l-f64v-sc-site` call through its raw-scalar entry when the scalar is unboxed in `f64-unbox-map`
# (its box may be elided) or proven `f64` (its payload is read directly), so neither the caller nor the runtime boxes
# or re-checks it; any other scalar keeps the boxed call, whose scalar check raises "expected an f64 value".
def xa_air_h2l_emit_f64v_sc(site, ins, dsts, orig_args, args, facts, src, attrs, kmap, st):
    si = xa_air_h2l_f64v_sc_idx(head(site))
    sc_op = nth(si, args)
    uv = xa_air_h2l_lookup_unboxed_f64(sc_op, st)
    if ((uv is None) and
        (not al_truthy(xa_air_h2l_arg_kind_p(si, None, orig_args, args, kmap, "f64")))):
        return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st)
    else:
        fr = (
            xa_air_h2l_emit_fresh("f64", "l.load", [[sym("imm-type"), "f64"], sc_op, [sym("imm-i"), 3]], st)
            if (uv is None)
            else cons(uv, st)
        )
        rv = [sym("var"), head(fr)]
        uargs = (
            [[sym("imm-sym"), tail(site)], rv, nth(2, args), nth(3, args)]
            if al_num_eq(si, 1)
            else [[sym("imm-sym"), tail(site)], nth(1, args), rv]
        )
        return xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, "call.rt", uargs, facts, src, attrs), tail(fr))

# Specialize runtime container and byte operations before trying the numeric paths.
# local
def xa_air_h2l_lower_rt_access(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2, cname, tvk, tvk0, blop, cpred):
    if al_truthy(xa_air_h2l_f64v_red_p(cname, args, dst, valtbl)):
        return xa_air_h2l_emit_f64v_red(cname, args, dst, facts, attrs, st0)
    elif (not (xa_air_h2l_f64v_sc_site(cname, args, dst, valtbl) is None)):
        return xa_air_h2l_emit_f64v_sc(xa_air_h2l_f64v_sc_site(cname, args, dst, valtbl), ins, dsts, orig_args, args, facts, src, attrs, kmap, st0)
    elif (al_equal(cname, "rt_b_map_has") and
        al_num_eq(xa_list_len(args), 3) and
        (not (dst is None)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "map")) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(2, args), kmap, valtbl, blocks, "symbol"))):
        return xa_air_h2l_lower_map_has_op(orig_args, args, st0, kmap, dst, ak1, ak2)
    elif (al_equal(cname, "rt_b_numberp") and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
        if al_truthy(xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)):
            return xa_air_h2l_emit_dst(dst, "val", "h.const", [[sym("imm-t")]], None, st0)
        else:
            return xa_air_h2l_emit_numberp(nth(1, args), dst, st0)
    elif ((not (dst is None)) and
        (not (xa_air_h2l_vs_len_known(dst, st0) is None)) and
        (al_truthy(xa_air_h2l_vs_tlen_rt_p(cname)) or al_equal(cname, "rt_b_len")) and
        al_num_eq(xa_list_len(args), 2)):
        return xa_air_h2l_emit_const_len(xa_air_h2l_vs_len_known(dst, st0), dst, st0)
    elif ((not (xa_air_h2l_tvec_len_kind(cname) is None)) and
        al_num_eq(xa_list_len(args), 2) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        (not (dst is None)) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, xa_air_h2l_tvec_len_kind(cname)))):
        return xa_air_h2l_lower_rt_tvec_len(orig_args, args, st0, kmap, dst, ak1, cname)
    elif ((not (tvk is None)) and
        (((not (dst is None)) and al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0)))) or
            al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, xa_air_h2l_tvec_kind_str(tvk))))):
        return xa_air_h2l_lower_rt_tvec_ref(orig_args, args, facts, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2, cname, tvk, tvk0)
    elif (al_equal(cname, "rt_b_len") and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val")):
        return xa_air_h2l_lower_rt_len(ins, dsts, orig_args, args, facts, src, attrs, valtbl, st0, kmap, dst, ak1, cname)
    elif (al_equal(cname, "rt_b_nth") and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(2, args), kmap, valtbl, blocks, "pair")) and
        al_truthy((
            lambda c:
                (pairp(c) and (al_bool((tail(c) >= 0)) and al_bool((tail(c) <= 3))))
        )(xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks)))):
        return xa_air_h2l_emit_nth(tail(xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks)), nth(2, args), dst, st0)
    elif (al_equal(cname, "rt_b_at") and
        al_num_eq(xa_list_len(args), 3) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")):
        return xa_air_h2l_lower_rt_at(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2)
    elif ((not (dst is None)) and
        (not (xa_air_h2l_packed_set_kind(cname) is None)) and
        al_num_eq(xa_list_len(args), 4) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(3, args), valtbl), "val")):
        ek = xa_air_h2l_packed_set_kind(cname)
        kv = xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, xa_air_h2l_tvec_kind_str(ek))
        ki = xa_air_h2l_arg_fix_p(2, ak2, orig_args, args, kmap, valtbl, blocks)
        kx = (
            xa_air_h2l_arg_kind_p(3, None, orig_args, args, kmap, "f64")
            if al_truthy(xa_air_h2l_tvec_float_p(ek))
            else xa_air_h2l_arg_fix_p(3, None, orig_args, args, kmap, valtbl, blocks)
        )
        return xa_air_h2l_emit_packed_set(ek, args, kv, ki, kx, dst, st0)
    elif ((not (dst is None)) and
        (xa_word_u8set_width(cname) > 0) and
        al_num_eq(xa_list_len(args), 4) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(3, args), valtbl), "val")):
        w = xa_word_u8set_width(cname)
        kv = xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "u8-vec")
        ck = xa_air_h2l_const_nonneg_idx(nth(2, args), None, xa_air_h2l_const_fixnum(nth(2, args), valtbl, blocks), 268435450)
        ki = (
            True
            if (not (ck is None))
            else xa_air_h2l_arg_fix_p(2, ak2, orig_args, args, kmap, valtbl, blocks)
        )
        kx = xa_air_h2l_arg_fix_p(3, None, orig_args, args, kmap, valtbl, blocks)
        return xa_air_h2l_word_emit_u8set(w, args, kv, ki, kx, ck, dst, st0)
    elif (al_equal(cname, "rt_fbip_strbuf_push_byte") and
        (not (dst is None)) and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val")):
        return xa_air_h2l_lower_rt_push_byte(orig_args, args, valtbl, blocks, st0, kmap, dst, ak1, ak2)
    elif al_truthy(xa_air_h2l_word_f2b_p(cname, args, valtbl, dst)):
        return xa_air_h2l_word_emit_f2b(
            nth(1, args),
            xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64"),
            dst,
            st0
        )
    elif al_truthy(xa_air_h2l_word_bitop_p(cname, args, valtbl, dst)):
        return xa_air_h2l_word_emit_bitop(
            cname,
            nth(1, args),
            xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks),
            dst,
            st0
        )
    elif al_truthy(xa_air_h2l_word_b2f_p(cname, args, valtbl)):
        return xa_air_h2l_word_emit_b2f(
            nth(1, args),
            xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks),
            dst,
            facts,
            attrs,
            st0
        )
    elif al_truthy(xa_air_h2l_word_f64_p(cname, args, valtbl)):
        return xa_air_h2l_word_emit_f64(
            cname,
            args,
            orig_args,
            ak1,
            ak2,
            kmap,
            valtbl,
            blocks,
            dst,
            facts,
            attrs,
            st0
        )
    elif al_truthy(xa_air_h2l_word_p(cname, args, orig_args, ak1, kmap, valtbl, dst)):
        return xa_air_h2l_word_emit(cname, args, orig_args, ak1, ak2, kmap, valtbl, blocks, dst, st0)
    elif al_truthy(xa_word_u64_call_p(cname, args, dst, valtbl)):
        return xa_word_u64_emit(cname, args, orig_args, kmap, valtbl, blocks, dst, st0)
    elif (al_equal(cname, "rt_b_bytes_skip_ws") and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "string"))):
        return xa_air_h2l_lower_rt_skip_ws(orig_args, args, valtbl, blocks, st0, kmap, dst, ak1, ak2)
    else:
        return xa_air_h2l_lower_rt_number(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, cname, blop, cpred)

# Resolve the eligible runtime callee and carry its kind and unboxed-f64 hints into specialization.
# local
def xa_air_h2l_lower_rt_call(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2):
    cname = str(xa_air_v_op_arg1(nth(0, args)))
    f64_name = string_eq_at(cname, 0, "rt_b_f64_")
    blop = (xa_air_h2l_f64_bin_lop(cname) if al_truthy(f64_name) else None)
    cpred = (xa_air_h2l_f64_cmp_pred(cname) if al_truthy(f64_name) else None)
    tvk0 = xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, attrs, kmap, valtbl)
    tvk = (
        sym("f64")
        if ((tvk0 is None) and
            (not (dst is None)) and
            al_num_eq(xa_list_len(args), 3) and
            (al_equal(cname, "rt_b_at") or al_equal(cname, "rt_b_f64_vec_ref")) and
            al_truthy(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0))))
        else tvk0
    )
    return xa_air_h2l_lower_rt_access(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2, cname, tvk, tvk0, blop, cpred)

# Specialize arithmetic and comparisons, or emit the runtime or unchanged instruction fallback.
# local
def xa_air_h2l_lower_arith_or_rt(ins, op, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, has_a0, has_a1, ak0, ak1):
    fx_p = string_eq_at(op, 0, "h.fx.")
    gai = (None if al_truthy(fx_p) else xa_air_h2l_gen_arith_info_attrs(op, attrs))
    gci = (None if al_truthy(fx_p) else xa_air_h2l_gen_cmp_info(op))
    if ((al_truthy(fx_p) and
            ((not (xa_air_h2l_fx_bin_l_op(op) is None)) or
                (not (xa_air_h2l_fx_cmp_l_op(op) is None)) or
                al_equal(op, "h.fx.mul") or
                al_equal(op, "h.fx.shl") or
                al_equal(op, "h.fx.shr") or
                al_equal(op, "h.fx.div") or
                al_equal(op, "h.fx.mod"))) or
        (not (gai is None)) or
        (not (gci is None)) or
        al_equal(op, "h.div") or
        al_equal(op, "h.mod")):
        a_const = (xa_air_h2l_const_fixnum(nth(0, args), valtbl, blocks) if al_truthy(has_a0) else None)
        b_const = (xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks) if al_truthy(has_a1) else None)
        kfix0 = (
            True
            if (not (a_const is None))
            else xa_air_h2l_arg_fix_p(0, ak0, orig_args, args, kmap, valtbl, blocks)
        )
        kfix1 = (
            True
            if (not (b_const is None))
            else xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
        )
        dvp = (
            xa_air_h2l_fx_eq0_mod(orig_args, args, a_const, b_const, valtbl, blocks, xa_air_h2l_st_subst(st0))
            if (al_equal(op, "h.fx.eq") and (not (dst is None)))
            else None
        )
        if (not (dvp is None)):
            return xa_air_h2l_emit_fx_divisible(head(dvp), tail(dvp), dst, st0)
        elif (not (gai is None)):
            return xa_air_h2l_emit_gen_arith(gai, nth(0, args), nth(1, args), dst, kfix0, kfix1, a_const, b_const, st0)
        elif (not (gci is None)):
            return xa_air_h2l_emit_gen_cmp(gci, nth(0, args), nth(1, args), dst, kfix0, kfix1, a_const, b_const, st0)
        elif (al_equal(op, "h.div") or al_equal(op, "h.mod")):
            return xa_air_h2l_emit_gen_divmod(
                al_equal(op, "h.div"),
                nth(0, args),
                nth(1, args),
                dst,
                kfix0,
                kfix1,
                a_const,
                b_const,
                st0
            )
        else:
            return xa_air_h2l_emit_fx(op, nth(0, args), nth(1, args), dst, attrs, kfix0, kfix1, a_const, b_const, st0)
    else:
        rtn = xa_air_h2l_rt_op_name(op, args)
        if (rtn is None):
            return xa_air_h2l_emit_inst(
                (
                    ins
                    if al_eq(args, orig_args)
                    else xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs)
                ),
                st0
            )
        else:
            br = xa_air_h2l_box_i64_idx_op(op, args, valtbl, st0)
            rargs = head(br)
            st1 = tail(br)
            rattrs = xa_air_h2l_reuse_attrs(op, attrs)
            return xa_air_h2l_emit_facts(dsts, "call.rt", cons([sym("imm-sym"), rtn], rargs), facts, rattrs, st1)

# Legalize container reads and f64 boxing, then dispatch runtime calls and arithmetic.
def xa_air_h2l_inst_slow(ins, op, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0):
    kmap = xa_air_h2l_st_kmap(st0)
    dst = (nth(0, head(dsts)) if pairp(dsts) else None)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    has_a0 = pairp(args)
    has_a1 = (pairp(tail(args)) if al_truthy(has_a0) else None)
    ak0 = (None if (attrs is None) else tail(xa_air_v_get_attr(attrs, "k0")))
    ak1 = (None if (attrs is None) else tail(xa_air_v_get_attr(attrs, "k1")))
    ak2 = (None if (attrs is None) else tail(xa_air_v_get_attr(attrs, "k2")))
    if (al_equal(op, "h.vec.len") and (not (xa_air_h2l_vs_len_known(dst, st0) is None))):
        return xa_air_h2l_emit_const_len(xa_air_h2l_vs_len_known(dst, st0), dst, st0)
    elif (al_equal(op, "h.vec.len") and
        al_truthy(has_a0) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "vec"))):
        return xa_air_h2l_lower_vec_len_op(orig_args, args, valtbl, st0, kmap, dst, has_a0, ak0)
    elif (al_equal(op, "h.vec.ref") and
        al_truthy(has_a0) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "vec"))):
        return xa_air_h2l_lower_vec_ref_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a0, ak0, ak1)
    elif (al_equal(op, "h.str.len") and
        al_truthy(has_a0) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "string"))):
        return xa_air_h2l_lower_str_len_op(orig_args, args, st0, kmap, dst, has_a0, ak0)
    elif (al_equal(op, "h.str.byte") and
        al_truthy(has_a0) and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "string"))):
        return xa_air_h2l_lower_str_byte_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a0, ak0, ak1)
    elif (al_equal(op, "h.map.get") and
        (al_equal(ak0, "map") or
            (pairp(orig_args) and al_truthy(xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "map"))) or
            (al_truthy(has_a0) and al_truthy(xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "map"))))):
        return xa_air_h2l_lower_map_get_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a1, ak1)
    elif (al_equal(op, "h.f64.box") and
        al_num_eq(xa_list_len(args), 1) and
        al_equal(xa_air_v_op_type(nth(0, args), valtbl), "f64") and
        ((d0ty is None) or al_equal(d0ty, "val"))):
        return xa_air_h2l_lower_f64_box_op(dsts, args, facts, attrs, st0, dst)
    elif (al_equal(op, "h.f64.unbox") and
        al_num_eq(xa_list_len(args), 1) and
        al_equal(xa_air_v_op_type(nth(0, args), valtbl), "val") and
        al_equal(d0ty, "f64") and
        al_truthy(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "f64"))):
        return xa_air_h2l_lower_f64_unbox_op(orig_args, args, st0, kmap, dst, has_a0, ak0)
    elif (al_equal(op, "call.rt") and
        pairp(dsts) and
        (tail(dsts) is None) and
        ((d0ty is None) or al_equal(d0ty, "val")) and
        pairp(args) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) and
        al_truthy((
            lambda cn, ca:
                (
                    al_or(
                        xa_air_h2l_ffi_f64_read_p(cn, args, valtbl),
                        lambda: al_or(
                            xa_air_h2l_ffi_f64_write_p(cn, args, valtbl),
                            lambda: xa_air_h2l_ffi_f64_dot_p(cn, args, dst, valtbl)
                        )
                    )
                    if ((ca is None) or al_equal(str(tail(ca)), "ffi"))
                    else None
                )
        )(str(xa_air_v_op_arg1(nth(0, args))), xa_air_v_get_attr(attrs, "cap")))):
        cn = str(xa_air_v_op_arg1(nth(0, args)))
        if al_truthy(xa_air_h2l_ffi_f64_read_p(cn, args, valtbl)):
            return xa_air_h2l_emit_ffi_f64_read(al_equal(cn, "rt_ffi_read_f32"), args, orig_args, valtbl, blocks, kmap, dst, facts, attrs, st0)
        elif al_truthy(xa_air_h2l_ffi_f64_write_p(cn, args, valtbl)):
            return xa_air_h2l_emit_ffi_f64_write(al_equal(cn, "rt_ffi_write_f32"), args, orig_args, valtbl, blocks, kmap, dst, attrs, st0)
        else:
            return xa_air_h2l_emit_ffi_f64_dot(args, dst, facts, attrs, st0)
    elif (al_equal(op, "call.rt") and
        pairp(dsts) and
        (tail(dsts) is None) and
        ((d0ty is None) or al_equal(d0ty, "val")) and
        pairp(args) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) and
        al_truthy((
            lambda cn:
                al_or(
                    (
                        (
                            (
                                lambda kc:
                                    (al_bool((not (kc is None))) and (al_bool((tail(kc) >= 0)) and al_bool((tail(kc) <= 64))))
                            )(xa_air_h2l_const_fixnum(nth(3, args), valtbl, blocks))
                            if al_num_eq(xa_list_len(args), 4)
                            else None
                        )
                        if al_equal(cn, "rt_ffi_memcpy")
                        else None
                    ),
                    lambda: (
                        (
                            (
                                lambda kc:
                                    (al_bool((not (kc is None))) and (al_bool((tail(kc) >= 0)) and al_bool((tail(kc) <= 64))))
                            )(xa_air_h2l_const_fixnum(nth(5, args), valtbl, blocks))
                            if al_num_eq(xa_list_len(args), 6)
                            else None
                        )
                        if al_equal(cn, "rt_ffi_copy_at")
                        else None
                    )
                )
        )(str(xa_air_v_op_arg1(nth(0, args)))))):
        cat_p = al_equal(str(xa_air_v_op_arg1(nth(0, args))), "rt_ffi_copy_at")
        return xa_air_h2l_emit_ffi_copy(cat_p, args, orig_args, tail(xa_air_h2l_const_fixnum(nth((5 if al_truthy(cat_p) else 3), args), valtbl, blocks)), valtbl, blocks, kmap, dst, attrs, st0)
    elif (al_equal(op, "call.rt") and
        ((dsts is None) or ((tail(dsts) is None) and ((d0ty is None) or al_equal(d0ty, "val")))) and
        pairp(args) and
        al_num_eq(xa_list_len(args), 2) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) and
        al_truthy((
            lambda cn:
                (al_equal(cn, "rt_b_print") or al_equal(cn, "rt_b_print_err"))
        )(str(xa_air_v_op_arg1(nth(0, args))))) and
        al_truthy(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "string"))):
        cn = (
            "rt_b_print_str"
            if al_equal(str(xa_air_v_op_arg1(nth(0, args))), "rt_b_print")
            else "rt_b_print_err_str"
        )
        return xa_air_h2l_emit_inst(
            xa_air_mk_inst(dsts, "call.rt", [[sym("imm-sym"), cn], nth(1, args)], facts, src, attrs),
            st0
        )
    elif (al_equal(op, "call.rt") and
        pairp(dsts) and
        (tail(dsts) is None) and
        ((d0ty is None) or al_equal(d0ty, "val")) and
        (xa_air_v_get_attr(attrs, "cap") is None) and
        pairp(args) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))):
        return xa_air_h2l_lower_rt_call(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2)
    else:
        return xa_air_h2l_lower_arith_or_rt(ins, op, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, has_a0, has_a1, ak0, ak1)

# Skip a read replaced by a dominating one, fold a decided length comparison ('t / 'f), or lower normally (nil).
# local
def xa_air_h2l_vs_action(dsts, vs):
    if ((not (vs is None)) and pairp(dsts) and (tail(dsts) is None)):
        dst = head(head(dsts))
        if al_truthy(xa_sb_has_p(dst, vs[0])):
            return sym("skip")
        else:
            return xa_sb_get_val(dst, vs[5])
    else:
        return None

# True when operand list `args` references SSA variable `vn`.
# local
def xa_air_h2l_args_has_var_p(args, vn):
    if (args is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and al_equal(xa_air_v_op_arg1(head(args)), vn)):
        return True
    else:
        return xa_air_h2l_args_has_var_p(tail(args), vn)

# True when `insts[j..lim)` reaches an `h.fx.*` instruction consuming `dst` after only pure non-trapping `h.const`/`copy` ops.
# local
def xa_air_h2l_fx_next_p(insts, j, lim, dst):
    if (j >= lim):
        return None
    else:
        ni = al_vec_ref(insts, j)
        nop = str(xa_air_inst_op(ni))
        if (al_equal(nop, "h.const") or al_equal(nop, "h.copy") or al_equal(nop, "l.copy")):
            return xa_air_h2l_fx_next_p(insts, al_wrap((j + 1)), lim, dst)
        elif (al_truthy(string_eq_at(nop, 0, "h.fx.")) and
            ((not (xa_air_h2l_fx_bin_l_op(nop) is None)) or
                (not (xa_air_h2l_fx_cmp_l_op(nop) is None)) or
                al_equal(nop, "h.fx.mul") or
                al_equal(nop, "h.fx.shl") or
                al_equal(nop, "h.fx.shr") or
                al_equal(nop, "h.fx.div") or
                al_equal(nop, "h.fx.mod")) and
            al_truthy(xa_air_h2l_args_has_var_p(xa_air_inst_args(ni), dst))):
            return True
        else:
            return None

# Tag an `rt_b_i64_vec_ref` call with transient `fxuse` when its result is immediately consumed by `h.fx.*`
# (after only pure constants/copies) and the receiver may be an `i64-vec`, so out-of-range lanes trap `int` directly.
def xa_air_h2l_maybe_fxuse_inst(ins, insts, i, n, valtbl, blocks, st):
    op = str(xa_air_inst_op(ins))
    dsts = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    if (al_equal(op, "call.rt") and
        pairp(dsts) and
        (tail(dsts) is None) and
        (not (nth(0, head(dsts)) is None)) and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, args))), "rt_b_i64_vec_ref") and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_equal(xa_air_v_op_type(nth(1, args), valtbl), "val") and
        al_equal(xa_air_v_op_type(nth(2, args), valtbl), "val") and
        al_truthy(xa_air_h2l_op_may_be_kind_p(
            xa_air_h2l_subst_op(nth(1, args), xa_air_h2l_st_subst(st)),
            xa_air_h2l_st_kmap(st),
            valtbl,
            blocks,
            "i64-vec"
        )) and
        al_truthy(xa_air_h2l_fx_next_p(insts, al_wrap((i + 1)), (al_wrap((i + 6)) if (al_wrap((i + 6)) < n) else n), nth(0, head(dsts))))):
        return xa_air_mk_inst(
            dsts,
            xa_air_inst_op(ins),
            args,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            cons(["fxuse", True], xa_air_inst_attrs(ins))
        )
    else:
        return ins

