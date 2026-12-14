# [Alien pure view (python) | 133 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when operand o is `(imm-i v)`.
def xa_be_leaf_rw_imm_p(o, v):
    return (
        pairp(o) and
        (al_eq(head(o), sym("imm-i")) and (numberp(nth(1, o)) and al_bool(al_num_eq(nth(1, o), v))))
    )

# Instruction defining nm when its opcode is op, else nil.
def xa_be_leaf_rw_dop(ref, nm, op):
    i = (xa_be_leaf_rw_dinst(ref, nm) if al_truthy(nm) else None)
    if (al_truthy(i) and al_equal(xa_be_leaf_rw_op(i), op)):
        return i
    else:
        return None

# `(call.rt (sym s) args...)` symbol name of ins, or "".
def xa_be_leaf_rw_rt_sym(ins):
    a = xa_air_inst_args(ins)
    if (al_equal(xa_be_leaf_rw_op(ins), "call.rt") and
        pairp(a) and
        pairp(head(a)) and
        al_eq(head(head(a)), sym("imm-sym"))):
        return str(nth(1, head(a)))
    else:
        return ""

# Operand i of ins.
def xa_be_leaf_rw_arg(ins, i):
    return nth(i, xa_air_inst_args(ins))

# Use sites of nm restricted to instructions.
def xa_be_leaf_rw_inst_sites(ss):
    return xa_be_leaf_rw_inst_sites_acc(ss, None)

def xa_be_leaf_rw_inst_sites_acc(ss, acc):
    if (ss is None):
        return reverse(acc)
    elif al_eq(nth(1, head(ss)), sym("inst")):
        return xa_be_leaf_rw_inst_sites_acc(tail(ss), cons(head(ss), acc))
    else:
        return xa_be_leaf_rw_inst_sites_acc(tail(ss), acc)

# True when the only reads of nm are the instructions/terminators whose identity is in allowed (a list of records).
def xa_be_leaf_rw_uses_within_p(ref, nm, allowed):
    return xa_be_leaf_rw_sites_in_p(xa_be_leaf_rw_sites(ref, nm), allowed)

def xa_be_leaf_rw_sites_in_p(ss, allowed):
    if (ss is None):
        return True
    elif al_truthy(xa_be_leaf_rw_memq(nth(2, head(ss)), allowed)):
        return xa_be_leaf_rw_sites_in_p(tail(ss), allowed)
    else:
        return None

def xa_be_leaf_rw_memq(x, xs):
    if (xs is None):
        return None
    elif al_eq(x, head(xs)):
        return True
    else:
        return xa_be_leaf_rw_memq(x, tail(xs))

# Block whose terminator is tm (by identity), or nil.
def xa_be_leaf_rw_term_blk(ref, tm):
    return xa_be_leaf_rw_term_blk_ns(ref, ref.get("order"), tm)

def xa_be_leaf_rw_term_blk_ns(ref, ns, tm):
    if (ns is None):
        return None
    elif al_eq(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(ns))), tm):
        return head(ns)
    else:
        return xa_be_leaf_rw_term_blk_ns(ref, tail(ns), tm)

# True when block bn has no parameters and exactly one incoming reference, from block pb slot k (calls `refs-to`,
# which avoids an `order` scan for 0 or 1 distinct predecessor block while still scanning that predecessor's
# terminator and matching edges, and scans `order` on multi-pred joins).
def xa_be_leaf_rw_single_entry_p(ref, bn, pb, k):
    b = xa_be_leaf_rw_blk(ref, bn)
    rs = xa_be_leaf_rw_refs_to(ref, bn)
    return (
        (
            al_bool((xa_be_leaf_rb_params(b) is None)) and
            (
                pairp(rs) and
                (
                    al_bool((tail(rs) is None)) and
                    (al_equal(nth(0, head(rs)), pb) and al_bool(al_num_eq(nth(1, head(rs)), k)))
                )
            )
        )
        if al_truthy(b)
        else None
    )

# Retype parameter pn to type ty in the function parameter list and in its defining block's parameter list.
def xa_be_leaf_rw_retype_param(ref, pn, ty):
    d = xa_be_leaf_rw_def(ref, pn)
    b = (xa_be_leaf_rw_blk(ref, head(d)) if al_truthy(d) else None)
    r1 = (
        map_put(ref, "params", xa_be_leaf_rw_retype_ps(ref.get("params"), pn, ty))
        if (al_truthy(b) and al_equal(head(d), head(ref.get("order"))))
        else ref
    )
    if (b is None):
        return r1
    else:
        return xa_be_leaf_rw_put_blk(
            r1,
            xa_be_leaf_rb_mk(
                head(d),
                xa_be_leaf_rw_retype_ps(xa_be_leaf_rb_params(b), pn, ty),
                xa_be_leaf_rb_insts(b),
                xa_be_leaf_rb_term(b),
                xa_be_leaf_rb_attrs(b)
            )
        )

def xa_be_leaf_rw_retype_ps(ps, pn, ty):
    return xa_be_leaf_rw_retype_ps_acc(ps, pn, ty, None)

def xa_be_leaf_rw_retype_ps_acc(ps, pn, ty, acc):
    if (ps is None):
        return reverse(acc)
    elif al_equal(head(head(ps)), pn):
        return xa_rev_prepend(acc, cons([pn, ty, None], tail(ps)))
    else:
        return xa_be_leaf_rw_retype_ps_acc(tail(ps), pn, ty, cons(head(ps), acc))

# Retype the (single) destination nm of its defining instruction to ty, optionally replacing its operands.
def xa_be_leaf_rw_retype_dst(ref, nm, ty, args):
    d = xa_be_leaf_rw_def(ref, nm)
    ins = tail(d)
    return xa_be_leaf_rw_repl_inst(
        ref,
        head(d),
        ins,
        xa_air_mk_inst(
            [[nm, ty]],
            xa_air_inst_op(ins),
            (xa_air_inst_args(ins) if (args is None) else args),
            None,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
    )

# Pass-through closure: P grows by every non-entry block parameter receiving `(var q)` with q in P on EVERY incoming
# reference (R10's enumeration). Returns the list.
def xa_be_leaf_rw_pass_closure(ref, pset):
    n = xa_be_leaf_rw_pass_step(ref, tail(ref.get("order")), pset)
    if al_num_eq(xa_list_len(n), xa_list_len(pset)):
        return pset
    else:
        return xa_be_leaf_rw_pass_closure(ref, n)

def xa_be_leaf_rw_pass_step(ref, ns, pset):
    if (ns is None):
        return pset
    else:
        b = xa_be_leaf_rw_blk(ref, head(ns))
        rs = xa_be_leaf_rw_refs_to(ref, head(ns))
        return xa_be_leaf_rw_pass_step(ref, tail(ns), xa_be_leaf_rw_pass_ps(xa_be_leaf_rb_params(b), 0, rs, pset))

def xa_be_leaf_rw_pass_ps(ps, j, rs, pset):
    if (ps is None):
        return pset
    elif (pairp(rs) and
        (not al_truthy(member(head(head(ps)), pset))) and
        al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, pset))):
        return xa_be_leaf_rw_pass_ps(tail(ps), al_wrap((j + 1)), rs, cons(head(head(ps)), pset))
    else:
        return xa_be_leaf_rw_pass_ps(tail(ps), al_wrap((j + 1)), rs, pset)

def xa_be_leaf_rw_all_args_in_p(rs, j, pset):
    if (rs is None):
        return True
    elif al_truthy((
        lambda a:
            (member(xa_be_leaf_rw_vname(a), pset) if al_truthy(xa_be_leaf_rw_vname(a)) else None)
    )(nth(j, nth(2, head(rs))))):
        return xa_be_leaf_rw_all_args_in_p(tail(rs), j, pset)
    else:
        return None

# True when site s is a terminator that passes nm only as block-reference arguments into parameters in P.
def xa_be_leaf_rw_edge_site_p(ref, s, nm, pset):
    return (
        (
            al_bool(al_num_eq(xa_be_leaf_rw_count_ops(xa_air_term_args(nth(2, s)), nm, 0), xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(nth(2, s)), nm, 0)))
            if al_truthy(xa_be_leaf_rw_edge_args_ok_p(ref, xa_be_leaf_iv_term_refs(nth(2, s)), nm, pset))
            else None
        )
        if al_eq(nth(1, s), sym("term"))
        else None
    )

def xa_be_leaf_rw_count_ref_args(rs, nm, n):
    if (rs is None):
        return n
    else:
        return xa_be_leaf_rw_count_ref_args(tail(rs), nm, xa_be_leaf_rw_count_ops(nth(2, head(rs)), nm, n))

def xa_be_leaf_rw_edge_args_ok_p(ref, rs, nm, pset):
    if (rs is None):
        return True
    elif al_truthy(xa_be_leaf_rw_edge_args_in_p(nth(2, head(rs)), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, nth(1, head(rs)))), nm, pset)):
        return xa_be_leaf_rw_edge_args_ok_p(ref, tail(rs), nm, pset)
    else:
        return None

def xa_be_leaf_rw_edge_args_in_p(as_, ps, nm, pset):
    if ((as_ is None) or (ps is None)):
        return True
    elif (al_truthy(xa_be_leaf_rw_var_p(head(as_), nm)) and
        (not al_truthy(member(head(head(ps)), pset)))):
        return None
    else:
        return xa_be_leaf_rw_edge_args_in_p(tail(as_), tail(ps), nm, pset)

# Match the R4 diamond headed by block hn on carrier name q (`(l.eq (l.and W 7) 0)` true -> F, false -> C):
# `(F C J tt c)` or nil. F is exactly `(= x (l.sar W' 3))` + `(jump J x)`, C a cold block holding exactly
# `(= y (call.rt rt_w1d_val_to_low_u64 q))` + `(jump J y)`, both parameterless single-entry arms, and J has exactly
# one parameter and exactly the two predecessors F and C.
def xa_be_leaf_rw_r4_match(ref, hn, q):
    h = xa_be_leaf_rw_blk(ref, hn)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(h))
        if (al_truthy(h) and al_equal(xa_be_leaf_rw_top(h), "br"))
        else None
    )
    c = (xa_be_leaf_rw_vname(head(ta)) if al_truthy(ta) else None)
    ci = xa_be_leaf_rw_dop(ref, c, "l.eq")
    tt = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0))
        if (al_truthy(ci) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))
        else None
    )
    ti = xa_be_leaf_rw_dop(ref, tt, "l.and")
    w = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
        if (al_truthy(ti) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))
        else None
    )
    fn = (nth(1, nth(1, ta)) if al_truthy(ta) else None)
    cn = (nth(1, nth(2, ta)) if al_truthy(ta) else None)
    fb = (xa_be_leaf_rw_blk(ref, fn) if al_truthy(fn) else None)
    cb = (xa_be_leaf_rw_blk(ref, cn) if al_truthy(cn) else None)
    if (al_truthy(w) and
        al_truthy(xa_be_leaf_rw_word_of_p(ref, w, q)) and
        al_truthy(fb) and
        al_truthy(cb) and
        (not al_equal(fn, cn)) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, 1)) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, 2)) and
        (nth(2, nth(1, ta)) is None) and
        (nth(2, nth(2, ta)) is None)):
        fi = xa_be_leaf_rb_insts(fb)
        ci2 = xa_be_leaf_rb_insts(cb)
        ftm = xa_be_leaf_rb_term(fb)
        ctm = xa_be_leaf_rb_term(cb)
        x = (
            xa_be_leaf_rw_d0(head(fi))
            if (pairp(fi) and
                (tail(fi) is None) and
                al_equal(xa_be_leaf_rw_op(head(fi)), "l.sar") and
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(fi), 1), 3)) and
                al_truthy(xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(fi), 0)), q)))
            else None
        )
        y = (
            xa_be_leaf_rw_d0(head(ci2))
            if (pairp(ci2) and
                (tail(ci2) is None) and
                al_truthy(xa_be_leaf_rw_cold_p(cb)) and
                al_equal(xa_be_leaf_rw_rt_sym(head(ci2)), "rt_w1d_val_to_low_u64") and
                al_num_eq(xa_list_len(xa_air_inst_args(head(ci2))), 2) and
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(ci2), 1), q)))
            else None
        )
        jn = xa_be_leaf_rw_jump_tgt(ftm, x)
        jb = (xa_be_leaf_rw_blk(ref, jn) if al_truthy(jn) else None)
        if (al_truthy(x) and
            al_truthy(y) and
            al_truthy(jn) and
            al_equal(jn, xa_be_leaf_rw_jump_tgt(ctm, y)) and
            al_truthy(jb) and
            al_num_eq(xa_list_len(xa_be_leaf_rb_params(jb)), 1) and
            al_num_eq(xa_list_len(xa_be_leaf_rw_refs_to(ref, jn)), 2)):
            return [fn, cn, jn, tt, c]
        else:
            return None
    else:
        return None

# Target of `(jump J (var v))` terminator tm passing exactly v, else nil.
def xa_be_leaf_rw_jump_tgt(tm, v):
    ta = xa_air_term_args(tm)
    if (al_truthy(v) and
        al_equal(str(xa_air_term_op(tm)), "jump") and
        pairp(ta) and
        pairp(nth(2, head(ta))) and
        (tail(nth(2, head(ta))) is None) and
        al_truthy(xa_be_leaf_rw_var_p(head(nth(2, head(ta))), v))):
        return nth(1, head(ta))
    else:
        return None

# True when i64 name w is `(l.val.bits q)` (the word of carrier q; vb-m congruent through h.refine) or q itself.
def xa_be_leaf_rw_word_of_p(ref, w, q):
    if (w is None):
        return None
    elif al_equal(w, q):
        return True
    else:
        i = xa_be_leaf_rw_dop(ref, w, "l.val.bits")
        return (xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), q) if al_truthy(i) else None)

# Apply a matched diamond `(F C J tt c)` headed by hn: J's parameter becomes the raw word `word` (operand), the head
# becomes `(jump J)`, and both arms are deleted (the dead tag test is left to the closure sweep).
def xa_be_leaf_rw_r4_apply(ref, hn, m, word):
    jn = nth(2, m)
    jb = xa_be_leaf_rw_blk(ref, jn)
    pn = head(head(xa_be_leaf_rb_params(jb)))
    r1 = xa_be_leaf_rw_put_blk(
        ref,
        xa_be_leaf_rb_mk(jn, None, xa_be_leaf_rb_insts(jb), xa_be_leaf_rb_term(jb), xa_be_leaf_rb_attrs(jb))
    )
    r2 = xa_be_leaf_rw_set_term(r1, hn, xa_air_mk_term("jump", [[sym("blk-ref"), jn, None]], None, None))
    r3 = xa_be_leaf_rw_rm_blks(r2, [nth(0, m), nth(1, m)])
    return xa_be_leaf_rw_log(xa_be_leaf_rw_subst(r3, pn, word), [sym("r4"), hn, jn])

# Match the exact `int` type guard on word w (`t = (l.and w 7)`, `(br (l.eq t 0) ok n1)`, `n1: (br (l.eq t 6) ok tr)`,
# tr a cold block holding only `(trap (sym type))` reachable only from n1's false edge, n1 reachable only from the
# head's false edge): `(head n1 tr t g0 g1)` or nil. The exemption's tag t may also feed R4 diamond heads.
def xa_be_leaf_rw_int_guard(ref, w):
    return xa_be_leaf_rw_int_guard_ns(ref, ref.get("order"), w)

def xa_be_leaf_rw_int_guard_ns(ref, ns, w):
    if (ns is None):
        return None
    else:
        m = xa_be_leaf_rw_int_guard_at(ref, head(ns), w)
        if al_truthy(m):
            return m
        else:
            return xa_be_leaf_rw_int_guard_ns(ref, tail(ns), w)

def xa_be_leaf_rw_int_guard_at(ref, hn, w):
    h = xa_be_leaf_rw_blk(ref, hn)
    ta = (xa_air_term_args(xa_be_leaf_rb_term(h)) if al_equal(xa_be_leaf_rw_top(h), "br") else None)
    g0 = (xa_be_leaf_rw_vname(head(ta)) if al_truthy(ta) else None)
    gi = xa_be_leaf_rw_dop(ref, g0, "l.eq")
    tn = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(gi, 0))
        if (al_truthy(gi) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(gi, 1), 0)))
        else None
    )
    ti = xa_be_leaf_rw_dop(ref, tn, "l.and")
    ok = (
        nth(1, nth(1, ta))
        if (al_truthy(ti) and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)) and
            al_truthy(xa_be_leaf_rw_word_eq_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)), w)))
        else None
    )
    n1 = (nth(1, nth(2, ta)) if al_truthy(ok) else None)
    nb = (xa_be_leaf_rw_blk(ref, n1) if al_truthy(n1) else None)
    nta = (
        xa_air_term_args(xa_be_leaf_rb_term(nb))
        if (al_truthy(nb) and al_equal(xa_be_leaf_rw_top(nb), "br"))
        else None
    )
    g1 = (xa_be_leaf_rw_vname(head(nta)) if al_truthy(nta) else None)
    g1i = xa_be_leaf_rw_dop(ref, g1, "l.eq")
    tr = (nth(1, nth(2, nta)) if al_truthy(nta) else None)
    trb = (xa_be_leaf_rw_blk(ref, tr) if al_truthy(tr) else None)
    if (al_truthy(g1i) and
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, 0), tn)) and
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(g1i, 1), 6)) and
        al_equal(nth(1, nth(1, nta)), ok) and
        (nth(2, nth(1, ta)) is None) and
        (nth(2, nth(1, nta)) is None) and
        al_equal(xa_be_leaf_rb_insts(nb), [xa_be_leaf_rw_dinst(ref, g1)]) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, n1, hn, 2)) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, tr, n1, 2)) and
        al_truthy(trb) and
        al_truthy(xa_be_leaf_rw_cold_p(trb)) and
        (xa_be_leaf_rb_insts(trb) is None) and
        al_truthy(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(trb))) and
        al_num_eq(xa_be_leaf_rw_nuses(ref, g0), 1) and
        al_num_eq(xa_be_leaf_rw_nuses(ref, g1), 1)):
        return [hn, n1, tr, tn, g0, g1]
    else:
        return None

# True when word names a and b are congruent (`l.val.bits` of the same val, or equal).
def xa_be_leaf_rw_word_eq_p(ref, a, b):
    if ((a is None) or (b is None)):
        return None
    elif al_equal(a, b):
        return True
    else:
        ia = xa_be_leaf_rw_dop(ref, a, "l.val.bits")
        ib = xa_be_leaf_rw_dop(ref, b, "l.val.bits")
        return (
            (al_equal(xa_be_leaf_rw_arg(ia, 0), xa_be_leaf_rw_arg(ib, 0)) if al_truthy(ib) else None)
            if al_truthy(ia)
            else None
        )

# True when tm is exactly `(trap (sym type))`.
def xa_be_leaf_rw_type_trap_p(tm):
    return (
        al_equal(str(xa_air_term_op(tm)), "trap") and
        (
            pairp(xa_air_term_args(tm)) and
            (
                al_bool((tail(xa_air_term_args(tm)) is None)) and
                al_equal(xa_air_v_trap_kind_norm(head(xa_air_term_args(tm))), "type")
            )
        )
    )

# Delete, to a fixpoint, every pure instruction among names ns that became dead.
def xa_be_leaf_rw_sweep(ref, ns):
    r = xa_be_leaf_rw_sweep_pass(ref, ns, None)
    if al_truthy(tail(r)):
        return xa_be_leaf_rw_sweep(head(r), ns)
    else:
        return head(r)

def xa_be_leaf_rw_sweep_pass(ref, ns, chg):
    if (ns is None):
        return cons(ref, chg)
    else:
        i = xa_be_leaf_rw_dinst(ref, head(ns))
        if (al_truthy(i) and
            al_truthy(xa_be_leaf_rw_pure_p(i)) and
            al_truthy(xa_be_leaf_rw_all_dead_p(ref, xa_be_x64_leaf_names(xa_air_inst_dsts(i), None)))):
            return xa_be_leaf_rw_sweep_pass(xa_be_leaf_rw_del_def(ref, head(ns), sym("r10")), tail(ns), True)
        else:
            return xa_be_leaf_rw_sweep_pass(ref, tail(ns), chg)

# Every SSA name defined by an instruction in ref.
def xa_be_leaf_rw_all_dsts(ref):
    return xa_be_leaf_rw_all_dsts_ns(ref, ref.get("order"), None)

def xa_be_leaf_rw_all_dsts_ns(ref, ns, acc):
    if (ns is None):
        return acc
    else:
        return xa_be_leaf_rw_all_dsts_ns(ref, tail(ns), xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), acc))

# True when every incoming reference to the entry block (a self-tail backedge) passes `(var pn)` at position j.
def xa_be_leaf_rw_entry_pass_p(ref, pn):
    en = head(ref.get("order"))
    j = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, en)), pn, 0)
    return (xa_be_leaf_rw_all_args_in_p(xa_be_leaf_rw_refs_to(ref, en), j, [pn]) if al_truthy(j) else None)

def xa_be_leaf_rw_pidx(ps, pn, i):
    if (ps is None):
        return None
    elif al_equal(head(head(ps)), pn):
        return i
    else:
        return xa_be_leaf_rw_pidx(tail(ps), pn, al_wrap((i + 1)))

# Classify the use closure of a `raw-u64-mod` carrier set P (Section 3.4 admission rule): each q in P is read only by
# `l.val.bits` words, the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond, and edge arguments into P; each word
# only by its tag `l.and w 7` or an R4 fast-arm `l.sar w 3`; each tag only by `l.eq t 0` / `l.eq t 6`. Returns
# `(words tags)` or 'fail.
def xa_be_leaf_rw_u64_closure(ref, pset, qs, ws, ts):
    if (qs is None):
        return [ws, ts]
    else:
        r = xa_be_leaf_rw_u64_q(ref, pset, head(qs), xa_be_leaf_rw_sites(ref, head(qs)), ws, ts)
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_rw_u64_closure(ref, pset, tail(qs), nth(0, r), nth(1, r))

def xa_be_leaf_rw_u64_q(ref, pset, q, ss, ws, ts):
    if (ss is None):
        return [ws, ts]
    else:
        s = head(ss)
        ins = nth(2, s)
        op = (xa_be_leaf_rw_op(ins) if al_eq(nth(1, s), sym("inst")) else "")
        if al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset)):
            return xa_be_leaf_rw_u64_q(ref, pset, q, tail(ss), ws, ts)
        elif (al_equal(op, "call.rt") and al_equal(xa_be_leaf_rw_rt_sym(ins), "rt_w1d_val_to_low_u64")):
            return xa_be_leaf_rw_u64_q(ref, pset, q, tail(ss), ws, ts)
        elif al_equal(op, "l.val.bits"):
            tr = xa_be_leaf_rw_u64_w(ref, xa_be_leaf_rw_d0(ins), xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)), ts)
            if al_eq(tr, sym("fail")):
                return sym("fail")
            else:
                return xa_be_leaf_rw_u64_q(ref, pset, q, tail(ss), cons(cons(q, xa_be_leaf_rw_d0(ins)), ws), tr)
        else:
            return sym("fail")

def xa_be_leaf_rw_u64_w(ref, w, ss, ts):
    if (ss is None):
        return ts
    else:
        ins = nth(2, head(ss))
        op = (xa_be_leaf_rw_op(ins) if al_eq(nth(1, head(ss)), sym("inst")) else "")
        if (al_equal(op, "l.and") and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), w)) and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, 1), 7)) and
            al_truthy(xa_be_leaf_rw_tag_uses_ok_p(ref, xa_be_leaf_rw_d0(ins)))):
            return xa_be_leaf_rw_u64_w(ref, w, tail(ss), cons(xa_be_leaf_rw_d0(ins), ts))
        elif (al_equal(op, "l.sar") and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), w)) and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, 1), 3))):
            return xa_be_leaf_rw_u64_w(ref, w, tail(ss), ts)
        else:
            return sym("fail")

def xa_be_leaf_rw_tag_uses_ok_p(ref, tn):
    return xa_be_leaf_rw_tag_sites_ok_p(xa_be_leaf_rw_sites(ref, tn), tn)

def xa_be_leaf_rw_tag_sites_ok_p(ss, tn):
    if (ss is None):
        return True
    elif al_truthy((
        lambda i:
            (
                (
                    (
                        al_or(
                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 0),
                            lambda: xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 6)
                        )
                        if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), tn))
                        else None
                    )
                    if al_equal(xa_be_leaf_rw_op(i), "l.eq")
                    else None
                )
                if al_eq(nth(1, head(ss)), sym("inst"))
                else None
            )
    )(nth(2, head(ss)))):
        return xa_be_leaf_rw_tag_sites_ok_p(tail(ss), tn)
    else:
        return None

# Heads of R4 diamonds on carrier q: blocks whose `br` condition is `(l.eq t 0)` over a tag of a word of q, except the
# entry-guard head g0name.
def xa_be_leaf_rw_diamond_heads(ref, q, ns, g0name, acc):
    if (ns is None):
        return reverse(acc)
    else:
        b = xa_be_leaf_rw_blk(ref, head(ns))
        ta = (xa_air_term_args(xa_be_leaf_rb_term(b)) if al_equal(xa_be_leaf_rw_top(b), "br") else None)
        c = (xa_be_leaf_rw_vname(head(ta)) if al_truthy(ta) else None)
        ci = xa_be_leaf_rw_dop(ref, c, "l.eq")
        ti = (
            xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0)), "l.and")
            if (al_truthy(ci) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)))
            else None
        )
        hit = (
            (
                xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)), q)
                if (not al_equal(c, g0name))
                else None
            )
            if al_truthy(ti)
            else None
        )
        return xa_be_leaf_rw_diamond_heads(ref, q, tail(ns), g0name, (cons(head(ns), acc) if al_truthy(hit) else acc))

# Collapse every R4 diamond on each carrier of qs (each re-matched on the current ref); 'fail when a head does not
# match exactly.
def xa_be_leaf_rw_collapse_all(ref, qs, g0name):
    if (qs is None):
        return ref
    else:
        r = xa_be_leaf_rw_collapse_q(ref, head(qs), xa_be_leaf_rw_diamond_heads(ref, head(qs), ref.get("order"), g0name, None))
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_rw_collapse_all(r, tail(qs), g0name)

def xa_be_leaf_rw_collapse_q(ref, q, heads):
    if (heads is None):
        return ref
    else:
        m = xa_be_leaf_rw_r4_match(ref, head(heads), q)
        if (m is None):
            return sym("fail")
        else:
            return xa_be_leaf_rw_collapse_q(xa_be_leaf_rw_r4_apply(ref, head(heads), m, [sym("var"), q]), q, tail(heads))

# True when no carrier of qs keeps an `l.val.bits`, `h.refine`, or `call.rt` read (empty old-val closure).
def xa_be_leaf_rw_closure_empty_p(ref, qs):
    if (qs is None):
        return True
    elif al_truthy(xa_be_leaf_rw_no_val_reads_p(xa_be_leaf_rw_sites(ref, head(qs)))):
        return xa_be_leaf_rw_closure_empty_p(ref, tail(qs))
    else:
        return None

def xa_be_leaf_rw_no_val_reads_p(ss):
    if (ss is None):
        return True
    elif (al_eq(nth(1, head(ss)), sym("inst")) and
        al_truthy(xa_be_x64_leaf_in_p(
            xa_be_leaf_rw_op(nth(2, head(ss))),
            ["l.val.bits", "h.refine", "call.rt", "l.store", "l.storex", "l.load", "l.loadx"]
        ))):
        return None
    else:
        return xa_be_leaf_rw_no_val_reads_p(tail(ss))

# Retype every name of qs (block or function parameters) to ty.
def xa_be_leaf_rw_retype_all(ref, qs, ty):
    if (qs is None):
        return ref
    else:
        return xa_be_leaf_rw_retype_all(xa_be_leaf_rw_retype_param(ref, head(qs), ty), tail(qs), ty)

# (R11) `raw-u64-mod` carrier transaction for C `u64` / `i64` / `int` parameter pn: retype the parameter and every
# pass-through parameter carrying it to `i64`, fold its exempt `int` entry guard to `jump ok`, collapse every R4
# diamond, and require the old-val use closure to be empty afterwards; 'fail otherwise (the parameter then keeps its
# tagged fallback tag).
def xa_be_leaf_rw_r11_u64(ref, pn):
    tg = ref.get("tags").get(pn)
    pset = (
        xa_be_leaf_rw_pass_closure(ref, [pn])
        if ((al_equal(tg, "tagged-60-unsigned") or al_equal(tg, "tagged-61-signed")) and
            al_truthy(xa_be_leaf_rw_entry_pass_p(ref, pn)))
        else None
    )
    cl = (xa_be_leaf_rw_u64_closure(ref, pset, pset, None, None) if al_truthy(pset) else sym("fail"))
    g = (None if al_eq(cl, sym("fail")) else xa_be_leaf_rw_u64_guard(ref, pn, nth(0, cl)))
    if (al_eq(cl, sym("fail")) or al_eq(g, sym("fail"))):
        return sym("fail")
    else:
        r1 = (ref if (g is None) else xa_be_leaf_rw_guard_fold_keep(ref, g))
        r2 = xa_be_leaf_rw_collapse_all(r1, pset, (nth(4, g) if al_truthy(g) else None))
        r3 = (
            sym("fail")
            if al_eq(r2, sym("fail"))
            else xa_be_leaf_rw_sweep(r2, xa_append_fast(
                xa_be_leaf_rw_tag_eqs(ref, nth(1, cl), None),
                xa_append_fast(nth(1, cl), xa_be_leaf_rw_cdrs(nth(0, cl), None))
            ))
        )
        r4 = (sym("fail") if al_eq(r3, sym("fail")) else xa_be_leaf_rw_retype_all(r3, pset, "i64"))
        if (al_eq(r4, sym("fail")) or (not al_truthy(xa_be_leaf_rw_closure_empty_p(r4, pset)))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(r4, "tags", map_put(r4.get("tags"), pn, "raw-u64-mod")),
                    [sym("r11"), pn, "raw-u64-mod"]
                )
            )

def xa_be_leaf_rw_cdrs(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_leaf_rw_cdrs(tail(xs), cons(tail(head(xs)), acc))

# Destinations of the `(l.eq t k)` tests of tags ts (the transaction's own head/guard compares).
def xa_be_leaf_rw_tag_eqs(ref, ts, acc):
    if (ts is None):
        return acc
    else:
        return xa_be_leaf_rw_tag_eqs(ref, tail(ts), xa_append_fast(xa_be_leaf_rw_site_dsts(xa_be_leaf_rw_sites(ref, head(ts))), acc))

def xa_be_leaf_rw_site_dsts(ss):
    return xa_be_leaf_rw_site_dsts_acc(ss, None)

def xa_be_leaf_rw_site_dsts_acc(ss, acc):
    if (ss is None):
        return reverse(acc)
    elif al_eq(nth(1, head(ss)), sym("inst")):
        return xa_be_leaf_rw_site_dsts_acc(tail(ss), cons(xa_be_leaf_rw_d0(nth(2, head(ss))), acc))
    else:
        return xa_be_leaf_rw_site_dsts_acc(tail(ss), acc)

# The exempt `int` entry guard of parameter pn among its words (at most one; nil when absent; 'fail when a word's
# tag test is a guard of any other shape, e.g. a narrow `(a i64)` tag-0-only guard).
def xa_be_leaf_rw_u64_guard(ref, pn, ws):
    return xa_be_leaf_rw_u64_guard_ws(ref, pn, ws, None)

def xa_be_leaf_rw_u64_guard_ws(ref, pn, ws, found):
    if (ws is None):
        return found
    else:
        g = (xa_be_leaf_rw_int_guard(ref, tail(head(ws))) if al_equal(head(head(ws)), pn) else None)
        if (al_truthy(g) and al_truthy(found) and (not al_equal(nth(0, g), nth(0, found)))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_u64_guard_ws(ref, pn, tail(ws), (g if al_truthy(g) else found))

# Fold an exempt guard (idempotent if already folded) but keep its tag value when an R4 diamond head still reads it.
def xa_be_leaf_rw_guard_fold_keep(ref, g):
    h = xa_be_leaf_rw_blk(ref, nth(0, g))
    if ((h is None) or (not al_equal(xa_be_leaf_rw_top(h), "br"))):
        return ref
    else:
        ok = nth(1, xa_air_term_args(xa_be_leaf_rb_term(h)))
        r1 = xa_be_leaf_rw_set_term(ref, nth(0, g), xa_air_mk_term("jump", [ok], None, None))
        return xa_be_leaf_rw_log(
            xa_be_leaf_rw_sweep(xa_be_leaf_rw_prune(r1), [nth(4, g), nth(3, g)]),
            [sym("guard"), nth(0, g)]
        )

# Classify the `raw-bool` closure of carrier set P: each q read only by truthiness words (`l.val.bits` whose only
# reads are `(l.eq w 7)` / `(l.ne w 7)`), edge arguments into P, and `ret`. Returns the word names or 'fail.
def xa_be_leaf_rw_bool_closure(ref, pset, qs, acc):
    if (qs is None):
        return acc
    else:
        r = xa_be_leaf_rw_bool_q(ref, pset, head(qs), xa_be_leaf_rw_sites(ref, head(qs)), acc)
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_rw_bool_closure(ref, pset, tail(qs), r)

def xa_be_leaf_rw_bool_q(ref, pset, q, ss, acc):
    if (ss is None):
        return acc
    else:
        s = head(ss)
        ins = nth(2, s)
        if al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset)):
            return xa_be_leaf_rw_bool_q(ref, pset, q, tail(ss), acc)
        elif (al_eq(nth(1, s), sym("term")) and al_equal(str(xa_air_term_op(ins)), "ret")):
            return xa_be_leaf_rw_bool_q(ref, pset, q, tail(ss), acc)
        elif (al_eq(nth(1, s), sym("inst")) and
            al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") and
            al_truthy(xa_be_leaf_rw_truthy_sites_p(xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)), xa_be_leaf_rw_d0(ins)))):
            return xa_be_leaf_rw_bool_q(ref, pset, q, tail(ss), cons(cons(q, xa_be_leaf_rw_d0(ins)), acc))
        else:
            return sym("fail")

def xa_be_leaf_rw_truthy_sites_p(ss, w):
    if (ss is None):
        return True
    elif al_truthy((
        lambda i:
            (
                (
                    (
                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7)
                        if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), w))
                        else None
                    )
                    if (al_equal(xa_be_leaf_rw_op(i), "l.eq") or al_equal(xa_be_leaf_rw_op(i), "l.ne"))
                    else None
                )
                if al_eq(nth(1, head(ss)), sym("inst"))
                else None
            )
    )(nth(2, head(ss)))):
        return xa_be_leaf_rw_truthy_sites_p(tail(ss), w)
    else:
        return None

# Rewrite every truthiness test `(l.eq|l.ne (l.val.bits v) 7)` of the words ws to `(l.eq|l.ne vb 0)` and delete the
# words (R7 consumers).
def xa_be_leaf_rw_truthy_rewrite(ref, ws):
    if (ws is None):
        return ref
    else:
        q = head(head(ws))
        w = tail(head(ws))
        r1 = xa_be_leaf_rw_truthy_sites(ref, xa_be_leaf_rw_sites(ref, w), q)
        return xa_be_leaf_rw_truthy_rewrite(xa_be_leaf_rw_del_def(r1, w, sym("r7")), tail(ws))

def xa_be_leaf_rw_truthy_sites(ref, ss, q):
    if (ss is None):
        return ref
    else:
        i = nth(2, head(ss))
        ni = xa_air_mk_inst(
            xa_air_inst_dsts(i),
            xa_air_inst_op(i),
            [[sym("var"), q], [sym("imm-i"), 0]],
            xa_air_inst_facts(i),
            xa_air_inst_src(i),
            xa_air_inst_attrs(i)
        )
        return xa_be_leaf_rw_truthy_sites(xa_be_leaf_rw_repl_inst(ref, nth(0, head(ss)), i, ni), tail(ss), q)

# (R11) `raw-bool` carrier transaction for C `bool` parameter pn: the closure is exactly the R7 consumers
# (truthiness tests, pass-through parameters, `ret`), rewritten in the same transaction; the carrier becomes `i64`
# (sort `val-bool`).
def xa_be_leaf_rw_r11_bool(ref, pn):
    tg = ref.get("tags").get(pn)
    pset = (
        xa_be_leaf_rw_pass_closure(ref, [pn])
        if (al_equal(tg, "val-bool-pending") and al_truthy(xa_be_leaf_rw_entry_pass_p(ref, pn)))
        else None
    )
    ws = (xa_be_leaf_rw_bool_closure(ref, pset, pset, None) if al_truthy(pset) else sym("fail"))
    if al_eq(ws, sym("fail")):
        return sym("fail")
    else:
        r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_truthy_rewrite(ref, ws), pset, "i64")
        if (not al_truthy(xa_be_leaf_rw_closure_empty_p(r1, pset))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(map_put(r1, "tags", map_put(r1.get("tags"), pn, "raw-bool")), "vb", xa_be_leaf_rw_set_add(r1.get("vb"), pset)),
                    [sym("r11"), pn, "raw-bool"]
                )
            )

# Canonical operand for a `val-bool` word w = `(l.val.bits v)` when v is in pset or a `t`/`nil` constant, else nil.
def xa_be_leaf_rw_bool_word_canon(ref, pset, o):
    wn = xa_be_leaf_rw_vname(o)
    wi = (xa_be_leaf_rw_dop(ref, wn, "l.val.bits") if al_truthy(wn) else None)
    vn = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, 0)) if al_truthy(wi) else None)
    if (vn is None):
        return None
    elif al_truthy(member(vn, pset)):
        return [sym("var"), vn]
    else:
        return xa_be_leaf_rw_bool_const(ref, vn)

# True when every read of `l.val.bits` word w is a truthiness test `(l.eq|l.ne w 7)` (either order) OR a boolean
# equality `(l.eq|l.ne w w2)` where w2 is also `(l.val.bits v2)` of a `val-bool` in pset or `h.const t`/`nil`.
def xa_be_leaf_rw_bool_word_ok_p(ref, pset, ss, w):
    if (ss is None):
        return True
    elif al_truthy((
        lambda i:
            (
                lambda op:
                    (
                        lambda a0:
                            (
                                lambda a1:
                                    (
                                        al_or(
                                            (
                                                al_or(
                                                    xa_be_leaf_rw_imm_p(a1, 7),
                                                    lambda: al_bool((not (xa_be_leaf_rw_bool_word_canon(ref, pset, a1) is None)))
                                                )
                                                if al_truthy(xa_be_leaf_rw_var_p(a0, w))
                                                else None
                                            ),
                                            lambda: (
                                                al_or(
                                                    xa_be_leaf_rw_imm_p(a0, 7),
                                                    lambda: al_bool((not (xa_be_leaf_rw_bool_word_canon(ref, pset, a0) is None)))
                                                )
                                                if al_truthy(xa_be_leaf_rw_var_p(a1, w))
                                                else None
                                            )
                                        )
                                        if (al_equal(op, "l.eq") or al_equal(op, "l.ne"))
                                        else None
                                    )
                            )((
                                    xa_be_leaf_rw_arg(i, 1)
                                    if (pairp(xa_air_inst_args(i)) and pairp(tail(xa_air_inst_args(i))))
                                    else None
                                ))
                    )((xa_be_leaf_rw_arg(i, 0) if pairp(xa_air_inst_args(i)) else None))
            )((xa_be_leaf_rw_op(i) if al_eq(nth(1, head(ss)), sym("inst")) else ""))
    )(nth(2, head(ss)))):
        return xa_be_leaf_rw_bool_word_ok_p(ref, pset, tail(ss), w)
    else:
        return None

# Rewrite every truthiness or bool-eq read of words ws (`(q . w)`) to canonical `{0, 1}` comparisons and delete the
# words (R7 consumers).
def xa_be_leaf_rw_bool_words_rw(ref, pset, ws):
    if (ws is None):
        return ref
    else:
        q = head(head(ws))
        w = tail(head(ws))
        r1 = xa_be_leaf_rw_bool_word_sites(ref, pset, xa_be_leaf_rw_sites(ref, w), q, w)
        return xa_be_leaf_rw_bool_words_rw(xa_be_leaf_rw_del_def(r1, w, sym("r7")), pset, tail(ws))

def xa_be_leaf_rw_bool_word_sites(ref, pset, ss, q, w):
    if (ss is None):
        return ref
    else:
        i = nth(2, head(ss))
        a0 = xa_be_leaf_rw_arg(i, 0)
        a1 = xa_be_leaf_rw_arg(i, 1)
        na0 = xa_be_leaf_rw_bool_op_rw(ref, pset, a0, q, w)
        na1 = xa_be_leaf_rw_bool_op_rw(ref, pset, a1, q, w)
        ni = xa_air_mk_inst(
            xa_air_inst_dsts(i),
            xa_air_inst_op(i),
            [na0, na1],
            xa_air_inst_facts(i),
            xa_air_inst_src(i),
            xa_air_inst_attrs(i)
        )
        return xa_be_leaf_rw_bool_word_sites(xa_be_leaf_rw_repl_inst(ref, nth(0, head(ss)), i, ni), pset, tail(ss), q, w)

def xa_be_leaf_rw_bool_op_rw(ref, pset, o, q, w):
    if al_truthy(xa_be_leaf_rw_var_p(o, w)):
        return [sym("var"), q]
    elif al_truthy(xa_be_leaf_rw_imm_p(o, 7)):
        return [sym("imm-i"), 0]
    elif al_truthy((
        lambda c:
            (al_eq(head(c), sym("imm-i")) if al_truthy(c) else None)
    )(xa_be_leaf_rw_bool_word_canon(ref, pset, o))):
        return xa_be_leaf_rw_bool_word_canon(ref, pset, o)
    else:
        return o

# Classify the extended `raw-bool` closure of carrier set P (admitting truthiness and bool-eq among P / t / nil).
def xa_be_leaf_rw_bool_closure_ext(ref, pset, qs, acc):
    if (qs is None):
        return acc
    else:
        r = xa_be_leaf_rw_bool_q_ext(ref, pset, head(qs), xa_be_leaf_rw_sites(ref, head(qs)), acc)
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_rw_bool_closure_ext(ref, pset, tail(qs), r)

def xa_be_leaf_rw_bool_q_ext(ref, pset, q, ss, acc):
    if (ss is None):
        return acc
    else:
        s = head(ss)
        ins = nth(2, s)
        if al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset)):
            return xa_be_leaf_rw_bool_q_ext(ref, pset, q, tail(ss), acc)
        elif (al_eq(nth(1, s), sym("term")) and al_equal(str(xa_air_term_op(ins)), "ret")):
            return xa_be_leaf_rw_bool_q_ext(ref, pset, q, tail(ss), acc)
        elif (al_eq(nth(1, s), sym("inst")) and
            al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") and
            al_truthy(xa_be_leaf_rw_bool_word_ok_p(ref, pset, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)), xa_be_leaf_rw_d0(ins)))):
            return xa_be_leaf_rw_bool_q_ext(ref, pset, q, tail(ss), cons(cons(q, xa_be_leaf_rw_d0(ins)), acc))
        else:
            return sym("fail")

# Pending `bool` parameters of ref.
def xa_be_leaf_rw_pending_bool(ref, ps):
    return xa_be_leaf_rw_pending_bool_acc(ref, ps, None)

def xa_be_leaf_rw_pending_bool_acc(ref, ps, acc):
    if (ps is None):
        return reverse(acc)
    elif al_equal(ref.get("tags").get(head(head(ps))), "val-bool-pending"):
        return xa_be_leaf_rw_pending_bool_acc(ref, tail(ps), cons(head(head(ps)), acc))
    else:
        return xa_be_leaf_rw_pending_bool_acc(ref, tail(ps), acc)

def xa_be_leaf_rw_all_entry_pass_p(ref, ps):
    if (ps is None):
        return True
    elif al_truthy(xa_be_leaf_rw_entry_pass_p(ref, head(ps))):
        return xa_be_leaf_rw_all_entry_pass_p(ref, tail(ps))
    else:
        return None

# (R11, joint `raw-bool` batch) over all pending `bool` parameters (needed when two bool parameters are compared with
# `(eq a b)`): rewrites truthiness and bool-eq comparisons atomically and retypes all carriers to `i64`.
def xa_be_leaf_rw_r11_bool_joint(ref):
    bpend = xa_be_leaf_rw_pending_bool(ref, ref.get("params"))
    pset = (
        xa_be_leaf_rw_pass_closure(ref, bpend)
        if (pairp(bpend) and al_truthy(xa_be_leaf_rw_all_entry_pass_p(ref, bpend)))
        else None
    )
    ws = (xa_be_leaf_rw_bool_closure_ext(ref, pset, pset, None) if al_truthy(pset) else sym("fail"))
    if al_eq(ws, sym("fail")):
        return sym("fail")
    else:
        r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_bool_words_rw(ref, pset, ws), pset, "i64")
        if (not al_truthy(xa_be_leaf_rw_closure_empty_p(r1, pset))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(map_put(r1, "tags", xa_be_leaf_rw_tag_all(r1.get("tags"), bpend, "raw-bool")), "vb", xa_be_leaf_rw_set_add(r1.get("vb"), pset)),
                    [sym("r11"), bpend, "raw-bool"]
                )
            )

def xa_be_leaf_rw_set_add(m, xs):
    if (xs is None):
        if (m is None):
            return {}
        else:
            return m
    else:
        return xa_be_leaf_rw_set_add(map_put(({} if (m is None) else m), head(xs), True), tail(xs))

# f64-typed operand check: an `f64` SSA value of ref.
def xa_be_leaf_rw_f64_var_p(ref, o):
    n = xa_be_leaf_rw_vname(o)
    return (
        (
            lambda d:
                (None if (d is None) else (al_equal(str(xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(d))), n))), "f64") if al_eq(tail(d), sym("param")) else al_equal(xa_be_leaf_rw_dty(tail(d)), "f64")))
        )(xa_be_leaf_rw_def(ref, n))
        if al_truthy(n)
        else None
    )

def xa_be_leaf_rw_find_param(ps, n):
    if (ps is None):
        return None
    elif al_equal(head(head(ps)), n):
        return head(ps)
    else:
        return xa_be_leaf_rw_find_param(tail(ps), n)

# Fresh non-escaping `f64` boxes of ref: `(b payload footprint-insts blk)` for the inline triple
# `p = l.alloc 16 4312; l.store f64 p 8 r; b = l.tag p 5` (one block, this order, p read only by the store and tag) or
# `b = call.rt rt_f64_box r`.
def xa_be_leaf_rw_boxes(ref):
    return xa_be_leaf_rw_boxes_ns(ref, ref.get("order"), None)

def xa_be_leaf_rw_boxes_ns(ref, ns, acc):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_be_leaf_rw_boxes_ns(ref, tail(ns), xa_be_leaf_rw_boxes_is(ref, head(ns), xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), acc))

def xa_be_leaf_rw_boxes_is(ref, bn, is_, acc):
    if (is_ is None):
        return acc
    else:
        i = head(is_)
        op = xa_be_leaf_rw_op(i)
        if (al_equal(xa_be_leaf_rw_rt_sym(i), "rt_f64_box") and
            al_num_eq(xa_list_len(xa_air_inst_args(i)), 2) and
            al_truthy(xa_be_leaf_rw_f64_var_p(ref, xa_be_leaf_rw_arg(i, 1)))):
            return xa_be_leaf_rw_boxes_is(ref, bn, tail(is_), cons([xa_be_leaf_rw_d0(i), xa_be_leaf_rw_arg(i, 1), [i], bn], acc))
        elif (al_equal(op, "l.alloc") and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 0), 16)) and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 4312))):
            m = xa_be_leaf_rw_box_tail(ref, xa_be_leaf_rw_d0(i), tail(is_), None)
            return xa_be_leaf_rw_boxes_is(ref, bn, tail(is_), (cons([nth(0, m), nth(1, m), cons(i, nth(2, m)), bn], acc) if al_truthy(m) else acc))
        else:
            return xa_be_leaf_rw_boxes_is(ref, bn, tail(is_), acc)

def xa_be_leaf_rw_box_tail(ref, p, is_, st):
    if (is_ is None):
        return None
    elif ((st is None) and
        al_equal(xa_be_leaf_rw_op(head(is_)), "l.store") and
        al_num_eq(xa_list_len(xa_air_inst_args(head(is_))), 4) and
        al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(head(is_), 0), "f64")) and
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(is_), 1), p)) and
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(is_), 2), 8)) and
        al_truthy(xa_be_leaf_rw_f64_var_p(ref, xa_be_leaf_rw_arg(head(is_), 3)))):
        return xa_be_leaf_rw_box_tail(ref, p, tail(is_), head(is_))
    elif (al_truthy(st) and
        al_equal(xa_be_leaf_rw_op(head(is_)), "l.tag") and
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(head(is_), 0), p)) and
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(is_), 1), 5)) and
        al_num_eq(xa_be_leaf_rw_nuses(ref, p), 2)):
        return [xa_be_leaf_rw_d0(head(is_)), xa_be_leaf_rw_arg(st, 3), [st, head(is_)]]
    else:
        return xa_be_leaf_rw_box_tail(ref, p, tail(is_), st)

# Admitted map name -> payload operand: raw-f64 parameters (payload themselves) and boxes (their `f64` payload),
# then promoted `f64` selects and block parameters to a fixpoint.
def xa_be_leaf_rw_f64_admit(ref, fpend, boxes):
    return xa_be_leaf_rw_f64_promote(ref, xa_be_leaf_rw_f64_admit_boxes(boxes, xa_be_leaf_rw_f64_admit_ps(fpend, {})))

def xa_be_leaf_rw_f64_admit_ps(ps, m):
    if (ps is None):
        return m
    else:
        return xa_be_leaf_rw_f64_admit_ps(tail(ps), map_put(m, head(ps), [sym("var"), head(ps)]))

def xa_be_leaf_rw_f64_admit_boxes(bs, m):
    if (bs is None):
        return m
    else:
        return xa_be_leaf_rw_f64_admit_boxes(tail(bs), map_put(m, nth(0, head(bs)), nth(1, head(bs))))

def xa_be_leaf_rw_f64_promote(ref, adm):
    adm1 = xa_be_leaf_rw_f64_promote_ns(ref, ref.get("order"), adm)
    if al_num_eq(al_len(adm1), al_len(adm)):
        return adm
    else:
        return xa_be_leaf_rw_f64_promote(ref, adm1)

def xa_be_leaf_rw_f64_promote_ns(ref, ns, adm):
    if (ns is None):
        return adm
    else:
        b = xa_be_leaf_rw_blk(ref, head(ns))
        adm1 = xa_be_leaf_rw_f64_promote_is(xa_be_leaf_rb_insts(b), adm)
        a2 = (
            adm1
            if al_equal(head(ns), head(ref.get("order")))
            else xa_be_leaf_rw_f64_promote_ps(xa_be_leaf_rb_params(b), 0, xa_be_leaf_rw_refs_to(ref, head(ns)), adm1)
        )
        return xa_be_leaf_rw_f64_promote_ns(ref, tail(ns), a2)

def xa_be_leaf_rw_f64_promote_is(is_, adm):
    if (is_ is None):
        return adm
    elif (al_equal(xa_be_leaf_rw_op(head(is_)), "l.select") and
        al_equal(xa_be_leaf_rw_dty(head(is_)), "val") and
        (not (xa_be_leaf_rw_d0(head(is_)) in adm)) and
        al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is_), 1))) and
        (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is_), 1)) in adm) and
        al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is_), 2))) and
        (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is_), 2)) in adm)):
        return xa_be_leaf_rw_f64_promote_is(tail(is_), map_put(adm, xa_be_leaf_rw_d0(head(is_)), [sym("var"), xa_be_leaf_rw_d0(head(is_))]))
    else:
        return xa_be_leaf_rw_f64_promote_is(tail(is_), adm)

def xa_be_leaf_rw_f64_promote_ps(ps, j, rs, adm):
    if (ps is None):
        return adm
    elif (pairp(rs) and
        al_equal(str(xa_air_v_param_type(head(ps))), "val") and
        (not (head(head(ps)) in adm)) and
        al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, map_keys(adm)))):
        return xa_be_leaf_rw_f64_promote_ps(tail(ps), al_wrap((j + 1)), rs, map_put(adm, head(head(ps)), [sym("var"), head(head(ps))]))
    else:
        return xa_be_leaf_rw_f64_promote_ps(tail(ps), al_wrap((j + 1)), rs, adm)

# Provenance-true check b1s of admitted values: `(l.eq (l.and (l.val.bits a) 7) 5)` (tag 5) and
# `(l.eq (l.and (l.load i64 a|alias -5) 248) 216)` (header 4312 subtag), proved by provenance, never by an interval.
def xa_be_leaf_rw_f64_trues(ref, adm, ns, acc):
    if (ns is None):
        return acc
    else:
        return xa_be_leaf_rw_f64_trues(ref, adm, tail(ns), xa_be_leaf_rw_f64_trues_is(ref, adm, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), acc))

def xa_be_leaf_rw_f64_trues_is(ref, adm, is_, acc):
    if (is_ is None):
        return acc
    else:
        return xa_be_leaf_rw_f64_trues_is(ref, adm, tail(is_), (
            cons(xa_be_leaf_rw_d0(head(is_)), acc)
            if al_truthy(xa_be_leaf_rw_f64_true_p(ref, adm, head(is_)))
            else acc
        ))

def xa_be_leaf_rw_f64_true_p(ref, adm, i):
    return (
        (
            lambda t1:
                (
                    ((
                        lambda w:
                            (xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(w, 0)) if al_truthy(w) else None)
                    )(xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(t1, 0)), "l.val.bits")) if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 5)) and
                        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(t1, 1), 7))) else ((
                        lambda h:
                            (xa_be_leaf_rw_hdr_load_p(ref, adm, h) if al_truthy(h) else None)
                    )(xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(t1, 0)), "l.load")) if (al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 216)) and
                        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(t1, 1), 248))) else None))
                    if al_truthy(t1)
                    else None
                )
        )(xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)), "l.and"))
        if al_equal(xa_be_leaf_rw_op(i), "l.eq")
        else None
    )

# Admitted base: an admitted value or an `h.refine` alias `(h.refine a (fact (tag 5)))` of one.
def xa_be_leaf_rw_f64_base_p(ref, adm, o):
    n = xa_be_leaf_rw_vname(o)
    if (n is None):
        return None
    elif (n in adm):
        return True
    else:
        r = xa_be_leaf_rw_dop(ref, n, "h.refine")
        return (al_bool((xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(r, 0)) in adm)) if al_truthy(r) else None)

def xa_be_leaf_rw_hdr_load_p(ref, adm, h):
    return (
        (
            (
                xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(h, 1))
                if al_num_eq(xa_list_len(xa_air_inst_args(h)), 3)
                else None
            )
            if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, 2), -5))
            else None
        )
        if al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(h, 0), "i64"))
        else None
    )

def xa_be_leaf_rw_pay_load_p(ref, adm, h):
    return (
        (
            (
                (
                    xa_be_leaf_rw_f64_base_p(ref, adm, xa_be_leaf_rw_arg(h, 1))
                    if al_num_eq(xa_list_len(xa_air_inst_args(h)), 3)
                    else None
                )
                if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(h, 2), 3))
                else None
            )
            if al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(h, 0), "f64"))
            else None
        )
        if al_equal(xa_be_leaf_rw_op(h), "l.load")
        else None
    )

# Fold every `br` whose condition is in the provenance-true set T to its true edge, propagate constant-`b1` block
# parameters (every remaining incoming argument true), and prune the false-edge blocks, to a fixpoint.
def xa_be_leaf_rw_fold_trues(ref, trues, fuel):
    r1 = xa_be_leaf_rw_prune(xa_be_leaf_rw_fold_trues_ns(ref, ref.get("order"), trues))
    trues1 = xa_be_leaf_rw_true_params(r1, tail(r1.get("order")), trues)
    if ((fuel <= 0) or al_num_eq(xa_list_len(trues1), xa_list_len(trues))):
        return r1
    else:
        return xa_be_leaf_rw_fold_trues(r1, trues1, al_wrap((fuel - 1)))

def xa_be_leaf_rw_fold_trues_ns(ref, ns, trues):
    if (ns is None):
        return ref
    else:
        b = xa_be_leaf_rw_blk(ref, head(ns))
        ta = (xa_air_term_args(xa_be_leaf_rb_term(b)) if al_equal(xa_be_leaf_rw_top(b), "br") else None)
        c = (xa_be_leaf_rw_vname(head(ta)) if al_truthy(ta) else None)
        return xa_be_leaf_rw_fold_trues_ns((
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_set_term(ref, head(ns), xa_air_mk_term("jump", [nth(1, ta)], None, None)),
                [sym("r11f"), head(ns)]
            )
            if (al_truthy(c) and al_truthy(member(c, trues)))
            else ref
        ), tail(ns), trues)

def xa_be_leaf_rw_true_params(ref, ns, trues):
    if (ns is None):
        return trues
    else:
        b = xa_be_leaf_rw_blk(ref, head(ns))
        rs = xa_be_leaf_rw_refs_to(ref, head(ns))
        return xa_be_leaf_rw_true_params(ref, tail(ns), xa_be_leaf_rw_true_ps(xa_be_leaf_rb_params(b), 0, rs, trues))

def xa_be_leaf_rw_true_ps(ps, j, rs, trues):
    if (ps is None):
        return trues
    elif (pairp(rs) and
        al_equal(str(xa_air_v_param_type(head(ps))), "b1") and
        (not al_truthy(member(head(head(ps)), trues))) and
        al_truthy(xa_be_leaf_rw_all_args_in_p(rs, j, trues))):
        return xa_be_leaf_rw_true_ps(tail(ps), al_wrap((j + 1)), rs, cons(head(head(ps)), trues))
    else:
        return xa_be_leaf_rw_true_ps(tail(ps), al_wrap((j + 1)), rs, trues)

# Classify every remaining read of admitted value a (after the provenance folds): `ret` of a C `-> f64` export, a
# value operand of an admitted select, an edge argument into an admitted parameter, or an unbox read (tag check word,
# `h.refine` alias, header load, payload load). Returns the list of unbox-read instructions or 'fail.
def xa_be_leaf_rw_f64_sites(ref, adm, trues, a, ss, acc):
    if (ss is None):
        return acc
    else:
        s = head(ss)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(nth(1, s), sym("inst")) else "")
        if al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, a, map_keys(adm))):
            return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, tail(ss), acc)
        elif (al_eq(nth(1, s), sym("term")) and
            al_equal(str(xa_air_term_op(i)), "ret") and
            al_equal(ref.get("cret"), "f64")):
            return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, tail(ss), acc)
        elif (al_equal(op, "l.select") and
            (xa_be_leaf_rw_d0(i) in adm) and
            (not al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), a)))):
            return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, tail(ss), acc)
        elif (al_equal(op, "l.val.bits") and
            al_truthy(xa_be_leaf_rw_tagword_ok_p(ref, trues, xa_be_leaf_rw_d0(i)))):
            return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, tail(ss), cons(i, acc))
        elif (al_equal(op, "h.refine") and
            al_truthy(xa_be_leaf_rw_refine_ok_p(ref, adm, trues, xa_be_leaf_rw_d0(i)))):
            return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, tail(ss), cons(i, acc))
        elif (al_equal(op, "l.load") and
            al_truthy(xa_be_leaf_rw_hdr_load_p(ref, adm, i)) and
            al_truthy(xa_be_leaf_rw_hdr_uses_ok_p(ref, trues, xa_be_leaf_rw_d0(i)))):
            return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, tail(ss), cons(i, acc))
        elif (al_equal(op, "l.load") and al_truthy(xa_be_leaf_rw_pay_load_p(ref, adm, i))):
            return xa_be_leaf_rw_f64_sites(ref, adm, trues, a, tail(ss), cons(i, acc))
        else:
            return sym("fail")

# A tag-check word: read only by `(l.and w 7)` tags read only by provenance-true `(l.eq t 5)` checks.
def xa_be_leaf_rw_tagword_ok_p(ref, trues, w):
    return xa_be_leaf_rw_chain_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, w), w, 7)

# A header word: read only by `(l.and h 248)` read only by provenance-true `(l.eq m 216)` checks.
def xa_be_leaf_rw_hdr_uses_ok_p(ref, trues, h):
    return xa_be_leaf_rw_chain_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, h), h, 248)

def xa_be_leaf_rw_chain_ok_p(ref, trues, ss, w, mask):
    if (ss is None):
        return True
    elif al_truthy((
        lambda i:
            (
                (
                    (
                        (
                            xa_be_leaf_rw_true_uses_ok_p(ref, trues, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)))
                            if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), mask))
                            else None
                        )
                        if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), w))
                        else None
                    )
                    if al_equal(xa_be_leaf_rw_op(i), "l.and")
                    else None
                )
                if al_eq(nth(1, head(ss)), sym("inst"))
                else None
            )
    )(nth(2, head(ss)))):
        return xa_be_leaf_rw_chain_ok_p(ref, trues, tail(ss), w, mask)
    else:
        return None

def xa_be_leaf_rw_true_uses_ok_p(ref, trues, ss):
    if (ss is None):
        return True
    elif (al_eq(nth(1, head(ss)), sym("inst")) and
        al_truthy(member(xa_be_leaf_rw_d0(nth(2, head(ss))), trues)) and
        al_truthy(xa_be_leaf_rw_true_edge_uses_ok_p(ref, trues, xa_be_leaf_rw_d0(nth(2, head(ss)))))):
        return xa_be_leaf_rw_true_uses_ok_p(ref, trues, tail(ss))
    else:
        return None

def xa_be_leaf_rw_true_edge_uses_ok_p(ref, trues, c):
    return xa_be_leaf_rw_true_edge_sites_p(ref, trues, xa_be_leaf_rw_sites(ref, c), c)

def xa_be_leaf_rw_true_edge_sites_p(ref, trues, ss, c):
    if (ss is None):
        return True
    elif al_truthy(xa_be_leaf_rw_edge_site_p(ref, head(ss), c, trues)):
        return xa_be_leaf_rw_true_edge_sites_p(ref, trues, tail(ss), c)
    else:
        return None

# An `h.refine` alias read only by header and payload loads.
def xa_be_leaf_rw_refine_ok_p(ref, adm, trues, r):
    return xa_be_leaf_rw_refine_sites_p(ref, adm, trues, xa_be_leaf_rw_sites(ref, r))

def xa_be_leaf_rw_refine_sites_p(ref, adm, trues, ss):
    if (ss is None):
        return True
    elif al_truthy((
        lambda i:
            (
                al_or(
                    (
                        (
                            xa_be_leaf_rw_hdr_uses_ok_p(ref, trues, xa_be_leaf_rw_d0(i))
                            if al_equal(xa_be_leaf_rw_op(i), "l.load")
                            else None
                        )
                        if al_truthy(xa_be_leaf_rw_hdr_load_p(ref, adm, i))
                        else None
                    ),
                    lambda: xa_be_leaf_rw_pay_load_p(ref, adm, i)
                )
                if al_eq(nth(1, head(ss)), sym("inst"))
                else None
            )
    )(nth(2, head(ss)))):
        return xa_be_leaf_rw_refine_sites_p(ref, adm, trues, tail(ss))
    else:
        return None

# Classify the reads of every admitted name; returns all unbox-read instructions or 'fail.
def xa_be_leaf_rw_f64_classify(ref, adm, trues, ks, acc):
    if (ks is None):
        return acc
    else:
        r = xa_be_leaf_rw_f64_sites(ref, adm, trues, head(ks), xa_be_leaf_rw_sites(ref, head(ks)), acc)
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_rw_f64_classify(ref, adm, trues, tail(ks), r)

# Payload operand of the admitted base of a payload/header load (through an `h.refine` alias).
def xa_be_leaf_rw_f64_payload(ref, adm, o):
    n = xa_be_leaf_rw_vname(o)
    if (n in adm):
        return adm.get(n)
    else:
        return adm.get(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(xa_be_leaf_rw_dop(ref, n, "h.refine"), 0)))

# Apply the transaction footprint: payload loads replaced by their payload, constant-`b1` parameters pruned on every
# incoming reference, the dead check chains, aliases and header loads deleted, boxes deleted and replaced by their
# payload, and admitted selects / parameters retyped to `f64`.
def xa_be_leaf_rw_f64_apply(ref, adm, trues, boxes, rule):
    r1 = xa_be_leaf_rw_f64_payloads(ref, adm, ref.get("order"))
    r2 = xa_be_leaf_rw_prune_true_params(r1, trues, tail(r1.get("order")))
    r3 = xa_be_leaf_rw_f64_del_chains(r2, adm)
    r4 = xa_be_leaf_rw_f64_del_boxes(r3, boxes)
    r5 = xa_be_leaf_rw_f64_retype(r4, map_keys(adm))
    return r5

def xa_be_leaf_rw_f64_payloads(ref, adm, ns):
    if (ns is None):
        return ref
    else:
        return xa_be_leaf_rw_f64_payloads(xa_be_leaf_rw_f64_payloads_is(ref, adm, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns)))), adm, tail(ns))

def xa_be_leaf_rw_f64_payloads_is(ref, adm, is_):
    if (is_ is None):
        return ref
    elif al_truthy(xa_be_leaf_rw_pay_load_p(ref, adm, head(is_))):
        f = xa_be_leaf_rw_d0(head(is_))
        pl = xa_be_leaf_rw_f64_payload(ref, adm, xa_be_leaf_rw_arg(head(is_), 1))
        return xa_be_leaf_rw_f64_payloads_is(xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, f, pl), f, sym("r11f")), adm, tail(is_))
    else:
        return xa_be_leaf_rw_f64_payloads_is(ref, adm, tail(is_))

def xa_be_leaf_rw_prune_true_params(ref, trues, ns):
    if (ns is None):
        return ref
    else:
        return xa_be_leaf_rw_prune_true_params(xa_be_leaf_rw_prune_tps(ref, head(ns), trues, 0), trues, tail(ns))

def xa_be_leaf_rw_prune_tps(ref, bn, trues, j):
    ps = xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, bn))
    if (j >= xa_list_len(ps)):
        return ref
    elif (al_truthy(member(head(nth(j, ps)), trues)) and
        al_num_eq(xa_be_leaf_rw_nuses(ref, head(nth(j, ps))), 0)):
        r = xa_be_leaf_rw_r10p(ref, bn, j)
        if al_eq(r, sym("fail")):
            return ref
        else:
            return xa_be_leaf_rw_prune_tps(r, bn, trues, j)
    else:
        return xa_be_leaf_rw_prune_tps(ref, bn, trues, al_wrap((j + 1)))

# Delete the provenance check chains, header loads and aliases now unread (checks, tags, words, loads, refines).
def xa_be_leaf_rw_f64_del_chains(ref, adm):
    r = xa_be_leaf_rw_f64_del_pass(ref, adm, xa_be_leaf_rw_all_dsts(ref), None)
    if al_truthy(tail(r)):
        return xa_be_leaf_rw_f64_del_chains(head(r), adm)
    else:
        return head(r)

def xa_be_leaf_rw_f64_del_pass(ref, adm, ns, chg):
    if (ns is None):
        return cons(ref, chg)
    else:
        i = xa_be_leaf_rw_dinst(ref, head(ns))
        if (al_truthy(i) and
            al_num_eq(xa_be_leaf_rw_nuses(ref, head(ns)), 0) and
            al_truthy(xa_be_leaf_rw_f64_chain_inst_p(ref, adm, i))):
            return xa_be_leaf_rw_f64_del_pass(xa_be_leaf_rw_del_def(ref, head(ns), sym("r11f")), adm, tail(ns), True)
        else:
            return xa_be_leaf_rw_f64_del_pass(ref, adm, tail(ns), chg)

def xa_be_leaf_rw_f64_chain_inst_p(ref, adm, i):
    op = xa_be_leaf_rw_op(i)
    return al_or(
        (xa_be_leaf_rw_hdr_load_p(ref, adm, i) if al_equal(op, "l.load") else None),
        lambda: (
            True
            if (al_equal(op, "h.refine") and (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)) in adm))
            else (
                True
                if (al_equal(op, "l.val.bits") and (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)) in adm))
                else (
                    (
                        (
                            lambda s:
                                (xa_be_leaf_rw_f64_chain_inst_p(ref, adm, s) if al_truthy(s) else None)
                        )(xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0))))
                        if al_truthy(xa_be_leaf_rw_pure_p(i))
                        else None
                    )
                    if (al_equal(op, "l.and") or al_equal(op, "l.eq"))
                    else None
                )
            )
        )
    )

def xa_be_leaf_rw_f64_del_boxes(ref, bs):
    if (bs is None):
        return ref
    else:
        b = xa_be_leaf_rw_box_named(xa_be_leaf_rw_boxes(ref), nth(0, head(bs)))
        r1 = (xa_be_leaf_rw_subst(ref, nth(0, b), nth(1, b)) if al_truthy(b) else ref)
        r2 = (
            xa_be_leaf_rw_del_insts(r1, nth(3, b), xa_be_leaf_rw_box_insts(r1, nth(3, b), nth(2, b)))
            if al_truthy(b)
            else r1
        )
        return xa_be_leaf_rw_f64_del_boxes(xa_be_leaf_rw_log(r2, [sym("r5f"), nth(0, head(bs))]), tail(bs))

# Box record named bn among bs, or nil.
def xa_be_leaf_rw_box_named(bs, bn):
    if (bs is None):
        return None
    elif al_equal(nth(0, head(bs)), bn):
        return head(bs)
    else:
        return xa_be_leaf_rw_box_named(tail(bs), bn)

# Current records (by destination name, or by identity for the 0-destination store) of footprint is in block bn.
def xa_be_leaf_rw_box_insts(ref, bn, is_):
    return is_

def xa_be_leaf_rw_del_insts(ref, bn, is_):
    if (is_ is None):
        return ref
    else:
        b = xa_be_leaf_rw_blk(ref, bn)
        return xa_be_leaf_rw_del_insts(xa_be_leaf_rw_log(
            xa_be_leaf_rw_put_blk(
                ref,
                xa_be_leaf_rb_mk(
                    bn,
                    xa_be_leaf_rb_params(b),
                    xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(b), head(is_), None),
                    xa_be_leaf_rb_term(b),
                    xa_be_leaf_rb_attrs(b)
                )
            ),
            [sym("r5f"), bn, xa_be_leaf_rw_d0(head(is_)), xa_be_leaf_rw_op(head(is_))]
        ), bn, tail(is_))

def xa_be_leaf_rw_f64_retype(ref, ks):
    if (ks is None):
        return ref
    else:
        d = xa_be_leaf_rw_def(ref, head(ks))
        return xa_be_leaf_rw_f64_retype((ref if (d is None) else (xa_be_leaf_rw_retype_param(ref, head(ks), "f64") if al_eq(tail(d), sym("param")) else (xa_be_leaf_rw_retype_dst(ref, head(ks), "f64", None) if al_equal(xa_be_leaf_rw_op(tail(d)), "l.select") else ref))), tail(ks))

# Joint `raw-f64` R11 batch over the pending `f64` parameters FP (or, with FP empty, a pure R5f transaction) together
# with every fresh box and every value they promote: fold the provenance-true checks, remove the false-edge blocks
# under (a), require the whole use closure to be admitted, then apply; all-or-nothing. The admission is recomputed on
# the folded function and must contain every value admitted before the fold; it may grow when a join parameter loses
# its only non-box incoming values with the removed false-edge copies (the untyped `(f64+ a b)` shape, whose shared
# `rt_b_f64_add` cold arm R0 split per edge feeds the result join).
def xa_be_leaf_rw_f64_tx(ref, fpend, rule):
    boxes = xa_be_leaf_rw_boxes(ref)
    adm = xa_be_leaf_rw_f64_admit(ref, fpend, boxes)
    trues = xa_be_leaf_rw_f64_trues(ref, adm, ref.get("order"), None)
    if ((fpend is None) and (boxes is None)):
        return sym("fail")
    else:
        r1 = xa_be_leaf_rw_fold_trues(ref, trues, 16)
        adm1 = xa_be_leaf_rw_f64_admit(r1, fpend, xa_be_leaf_rw_boxes(r1))
        trues1 = xa_be_leaf_rw_true_params(r1, tail(r1.get("order")), trues)
        cl = xa_be_leaf_rw_f64_classify(r1, adm1, trues1, map_keys(adm1), None)
        if (al_eq(cl, sym("fail")) or
            (al_len(adm1) < al_len(adm)) or
            (not al_truthy(xa_be_leaf_rw_adm_sub_p(adm, adm1, map_keys(adm))))):
            return sym("fail")
        else:
            r2 = xa_be_leaf_rw_f64_apply(r1, adm1, trues1, xa_be_leaf_rw_boxes(r1), rule)
            if ((not al_truthy(xa_be_leaf_rw_closure_empty_p(r2, xa_be_leaf_rw_f64_live(r2, map_keys(adm1))))) or
                (not al_truthy(xa_be_leaf_rw_boxes_gone_p(r2, boxes)))):
                return sym("fail")
            else:
                return xa_be_leaf_rw_dirty(
                    xa_be_leaf_rw_log(
                        map_put(r2, "tags", xa_be_leaf_rw_tag_all(r2.get("tags"), fpend, "raw-f64")),
                        [rule, fpend]
                    )
                )

# True when every key of ks (admitted in adm) is admitted in adm1.
def xa_be_leaf_rw_adm_sub_p(adm, adm1, ks):
    if (ks is None):
        return True
    elif (head(ks) in adm1):
        return xa_be_leaf_rw_adm_sub_p(adm, adm1, tail(ks))
    else:
        return None

def xa_be_leaf_rw_f64_live(ref, ks):
    return xa_be_leaf_rw_f64_live_acc(ref, ks, None)

def xa_be_leaf_rw_f64_live_acc(ref, ks, acc):
    if (ks is None):
        return reverse(acc)
    elif al_truthy(xa_be_leaf_rw_def(ref, head(ks))):
        return xa_be_leaf_rw_f64_live_acc(ref, tail(ks), cons(head(ks), acc))
    else:
        return xa_be_leaf_rw_f64_live_acc(ref, tail(ks), acc)

def xa_be_leaf_rw_boxes_gone_p(ref, bs):
    if (bs is None):
        return True
    elif (xa_be_leaf_rw_nuses(ref, nth(0, head(bs))) > 0):
        return None
    else:
        return xa_be_leaf_rw_boxes_gone_p(ref, tail(bs))

def xa_be_leaf_rw_tag_all(m, ps, tg):
    if (ps is None):
        return m
    else:
        return xa_be_leaf_rw_tag_all(map_put(m, head(ps), tg), tail(ps), tg)

# (R11, joint `raw-f64` batch) over every pending `f64` parameter.
def xa_be_leaf_rw_r11_f64(ref):
    fpend = xa_be_leaf_rw_pending_f64(ref, ref.get("params"))
    if (fpend is None):
        return sym("fail")
    else:
        return xa_be_leaf_rw_f64_tx(ref, fpend, sym("r11"))

def xa_be_leaf_rw_pending_f64(ref, ps):
    return xa_be_leaf_rw_pending_f64_acc(ref, ps, None)

def xa_be_leaf_rw_pending_f64_acc(ref, ps, acc):
    if (ps is None):
        return reverse(acc)
    elif al_equal(ref.get("tags").get(head(head(ps))), "f64-pending"):
        return xa_be_leaf_rw_pending_f64_acc(ref, tail(ps), cons(head(head(ps)), acc))
    else:
        return xa_be_leaf_rw_pending_f64_acc(ref, tail(ps), acc)

# (R5f) Box-only transaction (no pending `f64` parameter).
def xa_be_leaf_rw_r5f(ref):
    if pairp(xa_be_leaf_rw_pending_f64(ref, ref.get("params"))):
        return sym("fail")
    else:
        return xa_be_leaf_rw_f64_tx(ref, None, sym("r5f"))

