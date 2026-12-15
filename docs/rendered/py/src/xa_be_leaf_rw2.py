# [Alien pure view (python) | 296 fns, 0 structs | 0 effectful]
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

# Match `n1` of an `int` type guard: either `(= g1 (l.eq tn 6))` alone, OR recomputed `w2 = (l.val.bits r); t2 = (l.and w2 7); g1 = (l.eq t2 6)`
# congruent to `w`, all local to `n1`; returns `(g1 . extra-sweep-names)` or nil.
def xa_be_leaf_rw_int_guard_n1(ref, nb, nta, tn, w):
    g1 = (xa_be_leaf_rw_vname(head(nta)) if al_truthy(nta) else None)
    g1i = xa_be_leaf_rw_dop(ref, g1, "l.eq")
    is_ = xa_be_leaf_rb_insts(nb)
    if ((g1i is None) or
        (not al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(g1i, 1), 6))) or
        (not al_num_eq(xa_be_leaf_rw_nuses(ref, g1), 1))):
        return None
    elif (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, 0), tn)) and al_equal(is_, [g1i])):
        return cons(g1, None)
    elif (al_num_eq(xa_list_len(is_), 3) and al_equal(nth(2, is_), g1i)):
        i0 = nth(0, is_)
        i1 = nth(1, is_)
        w2 = xa_be_leaf_rw_d0(i0)
        t2 = xa_be_leaf_rw_d0(i1)
        if (al_equal(xa_be_leaf_rw_op(i0), "l.val.bits") and
            al_truthy(xa_be_leaf_rw_word_eq_p(ref, w2, w)) and
            al_equal(xa_be_leaf_rw_op(i1), "l.and") and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, 0), w2)) and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i1, 1), 7)) and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(g1i, 0), t2)) and
            al_num_eq(xa_be_leaf_rw_nuses(ref, w2), 1) and
            al_num_eq(xa_be_leaf_rw_nuses(ref, t2), 1)):
            return cons(g1, [w2, t2])
        else:
            return None
    else:
        return None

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
    m1 = (xa_be_leaf_rw_int_guard_n1(ref, nb, nta, tn, w) if al_truthy(nta) else None)
    tr = (nth(1, nth(2, nta)) if al_truthy(nta) else None)
    trb = (xa_be_leaf_rw_blk(ref, tr) if al_truthy(tr) else None)
    if (al_truthy(m1) and
        al_equal(nth(1, nth(1, nta)), ok) and
        (nth(2, nth(1, ta)) is None) and
        (nth(2, nth(1, nta)) is None) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, n1, hn, 2)) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, tr, n1, 2)) and
        al_truthy(trb) and
        al_truthy(xa_be_leaf_rw_cold_p(trb)) and
        (xa_be_leaf_rb_insts(trb) is None) and
        al_truthy(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(trb)))):
        return [hn, n1, tr, tn, g0, head(m1)]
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
# True when operand `o` is a valid `val-bool` word operand for `l.select`: `w`, `nil`=7, `t`=15, a `bool-word-canon`,
# or (recursively up to depth 3) a single-use `i64` `l.select` of two valid `val-bool` word operands (tail-recursive
# worklist; single-use guarantees the sibling producer can be rewritten in place to `{0, 1}` with zero external users).
def xa_be_leaf_rw_bool_sel_op_p(ref, pset, o, w):
    return xa_be_leaf_rw_bool_sel_op_wl(ref, pset, w, [cons(o, 3)], {})

def xa_be_leaf_rw_bool_sel_op_wl(ref, pset, w, wl, seen):
    if (wl is None):
        return True
    else:
        o = head(head(wl))
        depth = tail(head(wl))
        rest = tail(wl)
        if (al_truthy(xa_be_leaf_rw_var_p(o, w)) or
            al_truthy(xa_be_leaf_rw_imm_p(o, 7)) or
            al_truthy(xa_be_leaf_rw_imm_p(o, 15)) or
            (not (xa_be_leaf_rw_bool_word_canon(ref, pset, o) is None))):
            return xa_be_leaf_rw_bool_sel_op_wl(ref, pset, w, rest, seen)
        elif (depth <= 0):
            return None
        else:
            sn = xa_be_leaf_rw_vname(o)
            si = (
                xa_be_leaf_rw_dop(ref, sn, "l.select")
                if (al_truthy(sn) and (not (sn in seen)) and al_num_eq(xa_be_leaf_rw_nuses(ref, sn), 1))
                else None
            )
            if (al_truthy(si) and
                al_equal(xa_be_leaf_rw_dty(si), "i64") and
                (not al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(si, 0), w)))):
                d1 = al_wrap((depth - 1))
                return xa_be_leaf_rw_bool_sel_op_wl(ref, pset, w, cons(cons(xa_be_leaf_rw_arg(si, 1), d1), cons(cons(xa_be_leaf_rw_arg(si, 2), d1), rest)), map_put(seen, sn, True))
            else:
                return None

# True when every site of `val-bool` word `w` is a truthiness/bool-eq comparison or a `l.select` of `val-bool` words
# whose own uses recursively satisfy this predicate (bounded depth, tail-recursive worklist).
def xa_be_leaf_rw_bool_word_ok_p(ref, pset, ss, w):
    return xa_be_leaf_rw_bool_word_ok_wl(ref, pset, [[ss, w, 4]])

def xa_be_leaf_rw_bool_word_ok_wl(ref, pset, wl):
    if (wl is None):
        return True
    else:
        item = head(wl)
        ss = nth(0, item)
        w = nth(1, item)
        depth = nth(2, item)
        rest = tail(wl)
        if (ss is None):
            return xa_be_leaf_rw_bool_word_ok_wl(ref, pset, rest)
        elif (depth < 0):
            return None
        else:
            i = nth(2, head(ss))
            op = (xa_be_leaf_rw_op(i) if al_eq(nth(1, head(ss)), sym("inst")) else "")
            as_ = (xa_air_inst_args(i) if al_eq(nth(1, head(ss)), sym("inst")) else None)
            a0 = (head(as_) if pairp(as_) else None)
            a1 = (nth(1, as_) if (pairp(as_) and pairp(tail(as_))) else None)
            a2 = (nth(2, as_) if (pairp(as_) and pairp(tail(as_)) and pairp(tail(tail(as_)))) else None)
            tail_2 = cons([tail(ss), w, depth], rest)
            if ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
                ((al_truthy(xa_be_leaf_rw_var_p(a0, w)) and
                        (al_truthy(xa_be_leaf_rw_imm_p(a1, 7)) or
                            al_truthy(xa_be_leaf_rw_imm_p(a1, 15)) or
                            (not (xa_be_leaf_rw_bool_word_canon(ref, pset, a1) is None)))) or
                    (al_truthy(xa_be_leaf_rw_var_p(a1, w)) and
                        (al_truthy(xa_be_leaf_rw_imm_p(a0, 7)) or
                            al_truthy(xa_be_leaf_rw_imm_p(a0, 15)) or
                            (not (xa_be_leaf_rw_bool_word_canon(ref, pset, a0) is None)))))):
                return xa_be_leaf_rw_bool_word_ok_wl(ref, pset, tail_2)
            elif (al_equal(op, "l.select") and
                al_equal(xa_be_leaf_rw_dty(i), "i64") and
                (not al_truthy(xa_be_leaf_rw_var_p(a0, w))) and
                al_truthy(xa_be_leaf_rw_bool_sel_op_p(ref, pset, a1, w)) and
                al_truthy(xa_be_leaf_rw_bool_sel_op_p(ref, pset, a2, w))):
                d = xa_be_leaf_rw_d0(i)
                return xa_be_leaf_rw_bool_word_ok_wl(ref, pset, cons([xa_be_leaf_rw_sites(ref, d), d, al_wrap((depth - 1))], tail_2))
            else:
                return None

# Rewrite every truthiness, bool-eq, or `l.select` read of words ws (`(q . w)`) to canonical `{0, 1}` words and delete
# the `l.val.bits` words (R7/R7b consumers).
def xa_be_leaf_rw_bool_words_rw(ref, pset, ws):
    if (ws is None):
        return ref
    else:
        q = head(head(ws))
        w = tail(head(ws))
        r1 = xa_be_leaf_rw_bool_word_sites(ref, pset, xa_be_leaf_rw_sites(ref, w), q, w, 4)
        return xa_be_leaf_rw_bool_words_rw(xa_be_leaf_rw_del_def(r1, w, sym("r7")), pset, tail(ws))

def xa_be_leaf_rw_bool_word_sites(ref, pset, ss, q, w, depth):
    return xa_be_leaf_rw_bool_word_sites_wl(ref, pset, [[ss, q, w, depth]])

def xa_be_leaf_rw_bool_word_sites_wl(ref, pset, wl):
    if (wl is None):
        return ref
    else:
        item = head(wl)
        ss = nth(0, item)
        q = nth(1, item)
        w = nth(2, item)
        depth = nth(3, item)
        rest = tail(wl)
        if ((ss is None) or (depth < 0)):
            return xa_be_leaf_rw_bool_word_sites_wl(ref, pset, rest)
        else:
            bn = nth(0, head(ss))
            i = nth(2, head(ss))
            op = xa_be_leaf_rw_op(i)
            tail_2 = cons([tail(ss), q, w, depth], rest)
            if al_equal(op, "l.select"):
                d = xa_be_leaf_rw_d0(i)
                ci = xa_be_leaf_rw_dinst(ref, d)
                a0 = xa_be_leaf_rw_arg(ci, 0)
                a1 = xa_be_leaf_rw_arg(ci, 1)
                a2 = xa_be_leaf_rw_arg(ci, 2)
                r0 = xa_be_leaf_rw_bool_sel_sib_rw(ref, pset, a1, q, w, 3)
                r0b = xa_be_leaf_rw_bool_sel_sib_rw(r0, pset, a2, q, w, 3)
                na1 = xa_be_leaf_rw_bool_op_rw(r0b, pset, a1, q, w)
                na2 = xa_be_leaf_rw_bool_op_rw(r0b, pset, a2, q, w)
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ci),
                    xa_air_inst_op(ci),
                    [a0, na1, na2],
                    xa_air_inst_facts(ci),
                    xa_air_inst_src(ci),
                    xa_air_inst_attrs(ci)
                )
                r1 = xa_be_leaf_rw_repl_inst(r0b, bn, ci, ni)
                return xa_be_leaf_rw_bool_word_sites_wl(r1, pset, cons([xa_be_leaf_rw_sites(r1, d), d, d, al_wrap((depth - 1))], tail_2))
            else:
                d = xa_be_leaf_rw_d0(i)
                ci = xa_be_leaf_rw_dinst(ref, d)
                if (ci is None):
                    return xa_be_leaf_rw_bool_word_sites_wl(ref, pset, tail_2)
                else:
                    a0 = xa_be_leaf_rw_arg(ci, 0)
                    a1 = xa_be_leaf_rw_arg(ci, 1)
                    na0 = xa_be_leaf_rw_bool_op_rw(ref, pset, a0, q, w)
                    na1 = xa_be_leaf_rw_bool_op_rw(ref, pset, a1, q, w)
                    ni = xa_air_mk_inst(
                        xa_air_inst_dsts(ci),
                        xa_air_inst_op(ci),
                        [na0, na1],
                        xa_air_inst_facts(ci),
                        xa_air_inst_src(ci),
                        xa_air_inst_attrs(ci)
                    )
                    return xa_be_leaf_rw_bool_word_sites_wl(xa_be_leaf_rw_repl_inst(ref, bn, ci, ni), pset, tail_2)

# Rewrite any single-use sibling `i64` `l.select` tree feeding an R7b select from tagged `{7, 15}` to `{0, 1}` (tail-recursive worklist).
def xa_be_leaf_rw_bool_sel_sib_rw(ref, pset, o, q, w, depth):
    return xa_be_leaf_rw_bool_sel_sib_wl(ref, pset, q, w, [cons(o, depth)], {})

def xa_be_leaf_rw_bool_sel_sib_wl(ref, pset, q, w, wl, seen):
    if (wl is None):
        return ref
    else:
        o = head(head(wl))
        depth = tail(head(wl))
        rest = tail(wl)
        sn = (
            xa_be_leaf_rw_vname(o)
            if ((depth > 0) and
                (not al_truthy(xa_be_leaf_rw_var_p(o, w))) and
                (xa_be_leaf_rw_bool_word_canon(ref, pset, o) is None))
            else None
        )
        si = (xa_be_leaf_rw_dop(ref, sn, "l.select") if (al_truthy(sn) and (not (sn in seen))) else None)
        if ((si is None) or (not al_equal(xa_be_leaf_rw_dty(si), "i64"))):
            return xa_be_leaf_rw_bool_sel_sib_wl(ref, pset, q, w, rest, seen)
        else:
            sbn = head(xa_be_leaf_rw_def(ref, sn))
            a0 = xa_be_leaf_rw_arg(si, 0)
            a1 = xa_be_leaf_rw_arg(si, 1)
            a2 = xa_be_leaf_rw_arg(si, 2)
            na1 = xa_be_leaf_rw_bool_op_rw(ref, pset, a1, q, w)
            na2 = xa_be_leaf_rw_bool_op_rw(ref, pset, a2, q, w)
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(si),
                xa_air_inst_op(si),
                [a0, na1, na2],
                xa_air_inst_facts(si),
                xa_air_inst_src(si),
                xa_air_inst_attrs(si)
            )
            r1 = xa_be_leaf_rw_repl_inst(ref, sbn, si, ni)
            d1 = al_wrap((depth - 1))
            return xa_be_leaf_rw_bool_sel_sib_wl(r1, pset, q, w, cons(cons(a1, d1), cons(cons(a2, d1), rest)), map_put(seen, sn, True))

def xa_be_leaf_rw_bool_op_rw(ref, pset, o, q, w):
    if al_truthy(xa_be_leaf_rw_var_p(o, w)):
        return [sym("var"), q]
    elif al_truthy(xa_be_leaf_rw_imm_p(o, 7)):
        return [sym("imm-i"), 0]
    elif al_truthy(xa_be_leaf_rw_imm_p(o, 15)):
        return [sym("imm-i"), 1]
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

# Scan block `abn` after `p = (l.alloc sz hdr)` (`16 <= sz <= 64`, `sz mod 8 == 0`, `hdr != 4312`) for immutable
# initialization stores `(l.store ty p off val_op)` strictly preceding a single tag `b = (l.tag p tbits)` (`tbits`
# in `{1, 5}`), OR a completely dead allocation whose ONLY uses are initialization `l.store`s (after `l.tag` was DCE'd).
# Returns `(b-or-nil tbits hdr fmap stores tag-inst-or-nil alloc-inst)` or nil.
def xa_be_leaf_rw_r5s_info(ref, abn, p):
    ai = xa_be_leaf_rw_dop(ref, p, "l.alloc")
    a0 = (xa_be_leaf_rw_arg(ai, 0) if al_truthy(ai) else None)
    a1 = (xa_be_leaf_rw_arg(ai, 1) if al_truthy(ai) else None)
    sz = (nth(1, a0) if (pairp(a0) and al_eq(head(a0), sym("imm-i"))) else -1)
    hdr = (nth(1, a1) if (pairp(a1) and al_eq(head(a1), sym("imm-i"))) else None)
    if (not (al_truthy(ai) and
        al_truthy(hdr) and
        (al_num_eq(hdr, 6152) or al_num_eq((hdr & 248), 104)) and
        (sz >= 16) and
        (sz <= 64) and
        al_num_eq((sz & 7), 0))):
        return None
    else:
        is_ = xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, abn))
        tail_2 = xa_be_leaf_rw_r5s_after(is_, p)
        sc = (xa_be_leaf_rw_r5s_scan(tail_2, p, sz, {}, None) if al_truthy(tail_2) else None)
        nu = xa_be_leaf_rw_nuses(ref, p)
        if (al_truthy(sc) and
            al_truthy(nth(0, sc)) and
            al_num_eq(nu, al_wrap((xa_list_len(nth(3, sc)) + 1)))):
            return [nth(0, sc), nth(1, sc), hdr, nth(2, sc), nth(3, sc), nth(4, sc), ai]
        elif (al_truthy(sc) and (nth(0, sc) is None) and al_num_eq(nu, xa_list_len(nth(3, sc)))):
            return [None, 0, hdr, nth(2, sc), nth(3, sc), None, ai]
        else:
            return None

def xa_be_leaf_rw_r5s_after(is_, p):
    if (is_ is None):
        return None
    elif al_equal(xa_be_leaf_rw_d0(head(is_)), p):
        return tail(is_)
    else:
        return xa_be_leaf_rw_r5s_after(tail(is_), p)

def xa_be_leaf_rw_r5s_scan(is_, p, sz, fmap, sts):
    if (is_ is None):
        return [None, 0, fmap, reverse(sts), None]
    else:
        i = head(is_)
        op = xa_be_leaf_rw_op(i)
        if (al_equal(op, "l.store") and al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 1), p))):
            ta = xa_be_leaf_rw_arg(i, 0)
            ty = (str(nth(1, ta)) if (pairp(ta) and al_eq(head(ta), sym("imm-type"))) else "")
            oa = xa_be_leaf_rw_arg(i, 2)
            off = (nth(1, oa) if (pairp(oa) and al_eq(head(oa), sym("imm-i"))) else -1)
            vop = xa_be_leaf_rw_arg(i, 3)
            if (al_truthy(member(ty, ["i64", "val", "f64"])) and
                (off >= 8) and
                (off < sz) and
                al_num_eq((off & 7), 0) and
                (not (off in fmap))):
                return xa_be_leaf_rw_r5s_scan(tail(is_), p, sz, map_put(fmap, off, cons(ty, vop)), cons(i, sts))
            else:
                return None
        elif (al_equal(op, "l.tag") and al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), p))):
            tb = xa_be_leaf_rw_arg(i, 1)
            tbits = (nth(1, tb) if (pairp(tb) and al_eq(head(tb), sym("imm-i"))) else -1)
            if (al_num_eq(tbits, 1) or al_num_eq(tbits, 5)):
                return [xa_be_leaf_rw_d0(i), tbits, fmap, reverse(sts), i]
            else:
                return None
        else:
            return xa_be_leaf_rw_r5s_scan(tail(is_), p, sz, fmap, sts)

# True when every use of tagged value `b` is strictly a direct non-escaping read-only `l.load` or a tag-only
# `l.val.bits` (whose uses are solely `(l.and w 7)` or `(l.eq|l.ne w imm)`): rejects all stores, calls, selects,
# and terminator/block-param escapes that could alias and mutate a subtag-104 vector/struct.
def xa_be_leaf_rw_r5s_immut_p(ref, b, ss):
    if (ss is None):
        return True
    else:
        s = head(ss)
        kind = nth(1, s)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(kind, sym("inst")) else "")
        return (
            xa_be_leaf_rw_r5s_immut_p(ref, b, tail(ss))
            if al_truthy(al_or(
                (xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 1), b) if al_equal(op, "l.load") else None),
                lambda: (
                    (
                        xa_be_leaf_rw_r5s_w_ok_p(xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)))
                        if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), b))
                        else None
                    )
                    if al_equal(op, "l.val.bits")
                    else None
                )
            ))
            else None
        )

def xa_be_leaf_rw_r5s_w_ok_p(w, ss):
    if (ss is None):
        return True
    else:
        s = head(ss)
        kind = nth(1, s)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(kind, sym("inst")) else "")
        as_ = (xa_air_inst_args(i) if al_eq(kind, sym("inst")) else None)
        a0 = (head(as_) if pairp(as_) else None)
        a1 = (nth(1, as_) if (pairp(as_) and pairp(tail(as_))) else None)
        return (
            xa_be_leaf_rw_r5s_w_ok_p(w, tail(ss))
            if al_truthy(al_or(
                (
                    al_or(
                        (xa_be_leaf_rw_imm_p(a1, 7) if al_truthy(xa_be_leaf_rw_var_p(a0, w)) else None),
                        lambda: (xa_be_leaf_rw_imm_p(a0, 7) if al_truthy(xa_be_leaf_rw_var_p(a1, w)) else None)
                    )
                    if al_equal(op, "l.and")
                    else None
                ),
                lambda: (
                    al_or(
                        (
                            (pairp(a1) and al_eq(head(a1), sym("imm-i")))
                            if al_truthy(xa_be_leaf_rw_var_p(a0, w))
                            else None
                        ),
                        lambda: (
                            (pairp(a0) and al_eq(head(a0), sym("imm-i")))
                            if al_truthy(xa_be_leaf_rw_var_p(a1, w))
                            else None
                        )
                    )
                    if (al_equal(op, "l.eq") or al_equal(op, "l.ne"))
                    else None
                )
            ))
            else None
        )

# Symbol name of `(h.const (imm-sym S))` defining `v`, or nil.
def xa_be_leaf_rw_sym_const(ref, o):
    vn = xa_be_leaf_rw_vname(o)
    wi = (xa_be_leaf_rw_dop(ref, vn, "l.val.bits") if al_truthy(vn) else None)
    sv = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, 0)) if al_truthy(wi) else vn)
    ci = (xa_be_leaf_rw_dop(ref, sv, "h.const") if al_truthy(sv) else None)
    a0 = (xa_be_leaf_rw_arg(ci, 0) if al_truthy(ci) else None)
    if (pairp(a0) and al_eq(head(a0), sym("imm-sym"))):
        return str(nth(1, a0))
    else:
        return None

# Fold `(l.eq|l.ne (l.val.bits (h.const (imm-sym S1))) (l.val.bits (h.const (imm-sym S2))))` on uses of forwarded `val` `d`.
def xa_be_leaf_rw_r5s_fold_symeq(ref, v):
    return xa_be_leaf_rw_r5s_fsy_w(ref, xa_be_leaf_rw_sites(ref, v))

def xa_be_leaf_rw_r5s_fsy_w(ref, ss):
    if (ss is None):
        return ref
    else:
        s = head(ss)
        i = nth(2, s)
        if (al_eq(nth(1, s), sym("inst")) and al_equal(xa_be_leaf_rw_op(i), "l.val.bits")):
            return xa_be_leaf_rw_r5s_fsy_w(xa_be_leaf_rw_r5s_fsy_c(ref, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))), tail(ss))
        else:
            return xa_be_leaf_rw_r5s_fsy_w(ref, tail(ss))

def xa_be_leaf_rw_r5s_fsy_c(ref, ss):
    if (ss is None):
        return ref
    else:
        s = head(ss)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(nth(1, s), sym("inst")) else "")
        if (al_equal(op, "l.eq") or al_equal(op, "l.ne")):
            s0 = xa_be_leaf_rw_sym_const(ref, xa_be_leaf_rw_arg(i, 0))
            s1 = xa_be_leaf_rw_sym_const(ref, xa_be_leaf_rw_arg(i, 1))
            if (al_truthy(s0) and al_truthy(s1)):
                eqp = al_equal(s0, s1)
                kv = ((1 if al_truthy(eqp) else 0) if al_equal(op, "l.eq") else (0 if al_truthy(eqp) else 1))
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(i),
                    "l.eq",
                    [[sym("imm-i"), kv], [sym("imm-i"), 1]],
                    xa_air_inst_facts(i),
                    xa_air_inst_src(i),
                    xa_air_inst_attrs(i)
                )
                return xa_be_leaf_rw_r5s_fsy_c(xa_be_leaf_rw_repl_inst(ref, nth(0, s), i, ni), tail(ss))
            else:
                return xa_be_leaf_rw_r5s_fsy_c(ref, tail(ss))
        else:
            return xa_be_leaf_rw_r5s_fsy_c(ref, tail(ss))

# Forward dominated `l.load` and tag-check sites of fresh immutable allocation `b` (returns `(ref . changed-p)`).
def xa_be_leaf_rw_r5s_fwd_sites(ref, idom, abi, b, tbits, hdr, fmap, ss, chg):
    if (ss is None):
        return cons(ref, chg)
    else:
        s = head(ss)
        bn = nth(0, s)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(nth(1, s), sym("inst")) else "")
        bi = xa_be_leaf_iv_bidx(ref.get("an"), bn)
        dom_p = (xa_be_leaf_iv_dom_p(idom, abi, bi) if al_truthy(bi) else None)
        if (al_truthy(dom_p) and
            al_equal(op, "l.load") and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 1), b))):
            ta = xa_be_leaf_rw_arg(i, 0)
            ty = (str(nth(1, ta)) if (pairp(ta) and al_eq(head(ta), sym("imm-type"))) else "")
            oa = xa_be_leaf_rw_arg(i, 2)
            off = (al_wrap((nth(1, oa) + tbits)) if (pairp(oa) and al_eq(head(oa), sym("imm-i"))) else -1)
            dn = xa_be_leaf_rw_d0(i)
            rep = ([sym("imm-i"), hdr] if (al_num_eq(off, 0) and al_equal(ty, "i64")) else (tail(fmap.get(off)) if ((off in fmap) and al_equal(head(fmap.get(off)), ty)) else None))
            if (rep is None):
                return xa_be_leaf_rw_r5s_fwd_sites(ref, idom, abi, b, tbits, hdr, fmap, tail(ss), chg)
            else:
                r1 = xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, dn, rep), dn, sym("r5s"))
                rv = xa_be_leaf_rw_vname(rep)
                r2 = (xa_be_leaf_rw_r5s_fold_symeq(r1, rv) if (al_truthy(rv) and al_equal(ty, "val")) else r1)
                return xa_be_leaf_rw_r5s_fwd_sites(r2, idom, abi, b, tbits, hdr, fmap, tail(ss), True)
        elif (al_truthy(dom_p) and
            al_equal(op, "l.val.bits") and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), b))):
            res = xa_be_leaf_rw_r5s_fold_tag(ref, xa_be_leaf_rw_d0(i), tbits)
            return xa_be_leaf_rw_r5s_fwd_sites(head(res), idom, abi, b, tbits, hdr, fmap, tail(ss), (chg if al_truthy(chg) else tail(res)))
        else:
            return xa_be_leaf_rw_r5s_fwd_sites(ref, idom, abi, b, tbits, hdr, fmap, tail(ss), chg)

def xa_be_leaf_rw_r5s_fold_tag(ref, w, tbits):
    return xa_be_leaf_rw_r5s_ft_a(ref, xa_be_leaf_rw_sites(ref, w), tbits, None)

def xa_be_leaf_rw_r5s_ft_a(ref, ss, tbits, chg):
    if (ss is None):
        return cons(ref, chg)
    else:
        s = head(ss)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(nth(1, s), sym("inst")) else "")
        if (al_equal(op, "l.and") and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7))):
            r1 = xa_be_leaf_rw_r5s_ft_eq(ref, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)), tbits, chg)
            return xa_be_leaf_rw_r5s_ft_a(head(r1), tail(ss), tbits, tail(r1))
        elif ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            pairp(xa_be_leaf_rw_arg(i, 1)) and
            al_eq(head(xa_be_leaf_rw_arg(i, 1)), sym("imm-i")) and
            (not al_num_eq((nth(1, xa_be_leaf_rw_arg(i, 1)) % 8), tbits))):
            kv = (0 if al_equal(op, "l.eq") else 1)
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(i),
                "l.eq",
                [[sym("imm-i"), kv], [sym("imm-i"), 1]],
                xa_air_inst_facts(i),
                xa_air_inst_src(i),
                xa_air_inst_attrs(i)
            )
            return xa_be_leaf_rw_r5s_ft_a(xa_be_leaf_rw_repl_inst(ref, nth(0, s), i, ni), tail(ss), tbits, True)
        else:
            return xa_be_leaf_rw_r5s_ft_a(ref, tail(ss), tbits, chg)

def xa_be_leaf_rw_r5s_ft_eq(ref, ss, tbits, chg):
    if (ss is None):
        return cons(ref, chg)
    else:
        s = head(ss)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(nth(1, s), sym("inst")) else "")
        if ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            pairp(xa_be_leaf_rw_arg(i, 1)) and
            al_eq(head(xa_be_leaf_rw_arg(i, 1)), sym("imm-i"))):
            k = nth(1, xa_be_leaf_rw_arg(i, 1))
            eqp = al_bool(al_num_eq(k, tbits))
            kv = ((1 if al_truthy(eqp) else 0) if al_equal(op, "l.eq") else (0 if al_truthy(eqp) else 1))
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(i),
                "l.eq",
                [[sym("imm-i"), kv], [sym("imm-i"), 1]],
                xa_air_inst_facts(i),
                xa_air_inst_src(i),
                xa_air_inst_attrs(i)
            )
            return xa_be_leaf_rw_r5s_ft_eq(xa_be_leaf_rw_repl_inst(ref, nth(0, s), i, ni), tail(ss), tbits, True)
        else:
            return xa_be_leaf_rw_r5s_ft_eq(ref, tail(ss), tbits, chg)

# (R5s) Scalar-replace a fresh immutable `l.alloc` `p` (cons pair tag 1 or struct/ADT tag 5): forwards all dominated
# header/field `l.load`s and tag checks (plus interned symbol `l.eq`/`l.ne`), and deletes `b`, init `l.store`s, and `p`
# once `b` has zero remaining uses.
def xa_be_leaf_rw_r5s(ref, p):
    d = xa_be_leaf_rw_def(ref, p)
    abn = (head(d) if (al_truthy(d) and (not al_eq(tail(d), sym("param")))) else None)
    info = (xa_be_leaf_rw_r5s_info(ref, abn, p) if al_truthy(abn) else None)
    if (info is None):
        return sym("fail")
    else:
        b = nth(0, info)
        tbits = nth(1, info)
        hdr = nth(2, info)
        fmap = nth(3, info)
        sts = nth(4, info)
        ti = nth(5, info)
        ai = nth(6, info)
        if (b is None):
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(xa_be_leaf_rw_del_insts(ref, abn, xa_append_fast(sts, [ai])), [sym("r5s"), p]))
        else:
            bss = xa_be_leaf_rw_sites(ref, b)
            if (not al_truthy(xa_be_leaf_rw_r5s_immut_p(ref, b, bss))):
                return sym("fail")
            else:
                ra = xa_be_leaf_rw_an(ref)
                ref1 = head(ra)
                an = tail(ra)
                abi = (None if al_eq(an, sym("fail")) else xa_be_leaf_iv_bidx(an, abn))
                if (abi is None):
                    return sym("fail")
                else:
                    fw = xa_be_leaf_rw_r5s_fwd_sites(ref1, an.get("idom"), abi, b, tbits, hdr, fmap, bss, None)
                    r1 = head(fw)
                    chg = tail(fw)
                    dead_p = al_bool(al_num_eq(xa_be_leaf_rw_nuses(r1, b), 0))
                    r2 = (
                        xa_be_leaf_rw_del_insts(r1, abn, cons(ti, xa_append_fast(sts, [ai])))
                        if al_truthy(dead_p)
                        else r1
                    )
                    if (al_truthy(chg) or al_truthy(dead_p)):
                        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, [sym("r5s"), p]))
                    else:
                        return sym("fail")

# Insert new block `blk` into `ref` immediately after `after` in block order.
def xa_be_leaf_rw_add_blk(ref, after, blk):
    r1 = xa_be_leaf_rw_put_blk(ref, blk)
    return map_put(r1, "order", xa_be_leaf_rw_splice(r1.get("order"), after, [after, xa_be_leaf_rb_name(blk)]))

# Static BigInt integer value of SSA name `n` (via `h.const (imm-data lbl)`), or nil.
def xa_be_leaf_rw_r5u64a_big(ref, n):
    hi = (xa_be_leaf_rw_dop(ref, n, "h.const") if al_truthy(n) else None)
    a0 = (xa_be_leaf_rw_arg(hi, 0) if al_truthy(hi) else None)
    bigs = ref.get("bigs")
    if (pairp(a0) and al_eq(head(a0), sym("imm-data")) and mapp(bigs) and (str(nth(1, a0)) in bigs)):
        return bigs.get(str(nth(1, a0)))
    else:
        return None

# Signed 64-bit two's-complement word `(imm-i s64)` of integer `v` in `[-2^63, 2^64 - 1]`.
def xa_be_leaf_rw_r5u64a_imm(v):
    return [sym("imm-i"), head(xa_be_leaf_iv_word(v))]

# True when `v` is an exact static `u64` constant in `[0, 2^64 - 1]`.
def xa_be_leaf_rw_r5u64a_uconst(ref, n):
    b = xa_be_leaf_rw_r5u64a_big(ref, n)
    if (al_truthy(b) and (b >= 0) and (b <= 18446744073709551615)):
        return b
    else:
        return None

# True when `v` is an exact static signed `i64` constant in `[-2^63, 2^63 - 1]`.
def xa_be_leaf_rw_r5u64a_sconst(ref, n):
    b = xa_be_leaf_rw_r5u64a_big(ref, n)
    if (al_truthy(b) and (b >= -9223372036854775808) and (b <= 9223372036854775807)):
        return b
    else:
        return None

# True when `n` is a proven fixnum (`Z`) at `bn`, returning `(lo_int . hi_int)` or nil.
def xa_be_leaf_rw_r5u64a_fx_rng(an, bn, n):
    av = xa_be_leaf_rw_av(an, bn, [sym("var"), n])
    if al_truthy(xa_be_leaf_iv_z(av)):
        return cons(xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(av), 8), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(av), 8))
    else:
        return None

# Extract tag-0 head `(fn cn c tt mv)` of a numeric-op diamond at `hn`, or nil.
def xa_be_leaf_rw_r5u64a_head(ref, hn):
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
    mv = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0))
        if (al_truthy(ti) and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)))
        else None
    )
    fn = (nth(1, nth(1, ta)) if al_truthy(ta) else None)
    cn = (nth(1, nth(2, ta)) if al_truthy(ta) else None)
    if (al_truthy(mv) and
        al_truthy(fn) and
        al_truthy(cn) and
        (not al_equal(fn, cn)) and
        (nth(2, nth(1, ta)) is None) and
        (nth(2, nth(2, ta)) is None)):
        return [fn, cn, c, tt, mv]
    else:
        return None

# Extract `(rsym a b jn)` from a cold arithmetic block `cb`, or nil.
def xa_be_leaf_rw_r5u64a_cold_call(ref, cb):
    cis = (
        xa_be_leaf_rb_insts(cb)
        if (al_truthy(cb) and
            al_truthy(xa_be_leaf_rw_cold_p(cb)) and
            al_equal(xa_be_leaf_rw_top(cb), "jump") and
            al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb)))
        else None
    )
    call = (head(cis) if (pairp(cis) and (tail(cis) is None)) else (nth(1, cis) if (pairp(cis) and
        pairp(tail(cis)) and
        (tail(tail(cis)) is None) and
        al_equal(xa_be_leaf_rw_op(head(cis)), "h.const")) else None))
    rsym = (
        xa_be_leaf_rw_rt_sym(call)
        if (al_truthy(call) and al_num_eq(xa_list_len(xa_air_inst_args(call)), 3))
        else ""
    )
    jn = (
        xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(cb), xa_be_leaf_rw_d0(call))
        if al_truthy(call)
        else None
    )
    a = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(call, 1)) if al_truthy(jn) else None)
    b = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(call, 2)) if al_truthy(jn) else None)
    if (al_truthy(a) and
        al_truthy(b) and
        al_truthy(xa_be_x64_leaf_in_p(rsym, ["rt_div2", "rt_sub2", "rt_mul2", "rt_add2"]))):
        return [rsym, a, b, jn]
    else:
        return None

# True when `c2` is a cold copy of `csig = (rsym a b jn)` (produced by R0 cold splitting).
def xa_be_leaf_rw_r5u64a_same_cold_p(ref, c2, csig):
    s2 = xa_be_leaf_rw_r5u64a_cold_call(ref, xa_be_leaf_rw_blk(ref, c2))
    return (
        (
            (
                (
                    (
                        True
                        if al_equal(nth(2, s2), nth(2, csig))
                        else (
                            lambda k1, k2:
                                (
                                    (al_bool(al_num_eq(nth(1, k1), nth(1, k2))) if al_truthy(k2) else None)
                                    if al_truthy(k1)
                                    else None
                                )
                        )(xa_be_leaf_rw_u64_const(ref, nth(2, csig)), xa_be_leaf_rw_u64_const(ref, nth(2, s2)))
                    )
                    if al_equal(nth(3, s2), nth(3, csig))
                    else None
                )
                if al_equal(nth(1, s2), nth(1, csig))
                else None
            )
            if al_equal(nth(0, s2), nth(0, csig))
            else None
        )
        if al_truthy(s2)
        else None
    )

# True when every instruction destination defined in blocks `bs` is used ONLY inside blocks in `inm`.
def xa_be_leaf_rw_r5u64a_defs_in_p(ref, bs, inm):
    if (bs is None):
        return True
    else:
        return (
            xa_be_leaf_rw_r5u64a_defs_in_p(ref, tail(bs), inm)
            if al_truthy(xa_be_leaf_rw_r5u64a_bdefs_ok_p(ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(bs))), inm))
            else None
        )

def xa_be_leaf_rw_r5u64a_bdefs_ok_p(ref, is_, inm):
    if (is_ is None):
        return True
    else:
        return (
            xa_be_leaf_rw_r5u64a_bdefs_ok_p(ref, tail(is_), inm)
            if al_truthy(xa_be_leaf_rw_r5u64a_ds_in_p(ref, xa_air_inst_dsts(head(is_)), inm))
            else None
        )

def xa_be_leaf_rw_r5u64a_ds_in_p(ref, ds, inm):
    if (ds is None):
        return True
    else:
        return (
            xa_be_leaf_rw_r5u64a_ds_in_p(ref, tail(ds), inm)
            if al_truthy(xa_be_leaf_rw_r5u64a_ss_in_p(xa_be_leaf_rw_sites(ref, xa_air_v_dst_name(head(ds))), inm))
            else None
        )

def xa_be_leaf_rw_r5u64a_ss_in_p(ss, inm):
    if (ss is None):
        return True
    elif (nth(0, head(ss)) in inm):
        return xa_be_leaf_rw_r5u64a_ss_in_p(tail(ss), inm)
    else:
        return None

# Collect all internal fast-arm and split-cold blocks of a binary arithmetic diamond starting at `fn`, verifying every
# path exits ONLY to `cn` (or an R0 cold copy matching `csig`) or `jn` (1 arg), and all internal defs stay in diamond.
def xa_be_leaf_rw_r5u64a_fblks(ref, hn, fn, cn, jn, csig, wl, seen, colds, fuel):
    if (wl is None):
        fs = map_keys(seen)
        cs = map_keys(colds)
        inm = xa_be_leaf_rw_set_add(seen, cs)
        if al_truthy(xa_be_leaf_rw_r5u64a_defs_in_p(ref, fs, inm)):
            return cons(fs, cs)
        else:
            return None
    elif (fuel <= 0):
        return None
    else:
        bn = head(wl)
        b = xa_be_leaf_rw_blk(ref, bn)
        if ((b is None) or
            (not al_truthy(xa_be_leaf_rw_r5u64a_preds_in_p(xa_be_leaf_rw_refs_to(ref, bn), hn, seen)))):
            return None
        else:
            top = xa_be_leaf_rw_top(b)
            ta = xa_air_term_args(xa_be_leaf_rb_term(b))
            nx = ([head(ta)] if al_equal(top, "jump") else ([nth(1, ta), nth(2, ta)] if al_equal(top, "br") else None))
            if (nx is None):
                return None
            else:
                w1 = xa_be_leaf_rw_r5u64a_step_nx(ref, nx, cn, jn, csig, seen, colds, tail(wl))
                if al_eq(w1, sym("bad")):
                    return None
                else:
                    return xa_be_leaf_rw_r5u64a_fblks(ref, hn, fn, cn, jn, csig, nth(0, w1), nth(1, w1), nth(2, w1), al_wrap((fuel - 1)))

def xa_be_leaf_rw_r5u64a_preds_in_p(rs, hn, seen):
    if (rs is None):
        return True
    elif (al_equal(nth(0, head(rs)), hn) or (nth(0, head(rs)) in seen)):
        return xa_be_leaf_rw_r5u64a_preds_in_p(tail(rs), hn, seen)
    else:
        return None

def xa_be_leaf_rw_r5u64a_step_nx(ref, refs, cn, jn, csig, seen, colds, wl):
    if (refs is None):
        return [wl, seen, colds]
    else:
        r = head(refs)
        t0 = (nth(1, r) if (pairp(r) and al_eq(head(r), sym("blk-ref"))) else None)
        as_ = (nth(2, r) if al_truthy(t0) else None)
        if (t0 is None):
            return sym("bad")
        elif (al_equal(t0, cn) and (as_ is None)):
            return xa_be_leaf_rw_r5u64a_step_nx(ref, tail(refs), cn, jn, csig, seen, colds, wl)
        elif ((as_ is None) and al_truthy(xa_be_leaf_rw_r5u64a_same_cold_p(ref, t0, csig))):
            return xa_be_leaf_rw_r5u64a_step_nx(ref, tail(refs), cn, jn, csig, seen, map_put(colds, t0, True), wl)
        elif (al_equal(t0, jn) and pairp(as_) and (tail(as_) is None)):
            return xa_be_leaf_rw_r5u64a_step_nx(ref, tail(refs), cn, jn, csig, seen, colds, wl)
        elif ((as_ is None) and (t0 in seen)):
            return xa_be_leaf_rw_r5u64a_step_nx(ref, tail(refs), cn, jn, csig, seen, colds, wl)
        elif (as_ is None):
            return xa_be_leaf_rw_r5u64a_step_nx(ref, tail(refs), cn, jn, csig, map_put(seen, t0, True), colds, cons(t0, wl))
        else:
            return sym("bad")

# Verify every cold block in `cblks` has predecessors strictly inside `{hn} U fblks U cblks`, and every external
# predecessor of join `jn` (outside the diamond) passes a same-sort `'s`/`'u` value or matching static 64-bit BigInt.
def xa_be_leaf_rw_r5u64a_rsort(ref, rsym, b):
    if al_equal(rsym, "rt_add2"):
        return sym("s")
    elif (al_equal(rsym, "rt_sub2") and (xa_be_leaf_rw_r5u64a_big(ref, b) is None)):
        return sym("s")
    else:
        return sym("u")

def xa_be_leaf_rw_r5u64a_closed_dia_p(ref, hn, cblks, jn, fblks, cm, st):
    okm = xa_be_leaf_rw_set_add(xa_be_leaf_rw_set_add(map_put({}, hn, True), fblks), cblks)
    return (
        xa_be_leaf_rw_r5u64a_jpreds_ok_p(ref, xa_be_leaf_rw_refs_to(ref, jn), okm, cm, st)
        if al_truthy(xa_be_leaf_rw_r5u64a_cpreds_ok_p(ref, cblks, okm))
        else None
    )

def xa_be_leaf_rw_r5u64a_jpreds_ok_p(ref, rs, okm, cm, st):
    if (rs is None):
        return True
    else:
        r = head(rs)
        p = nth(0, r)
        as_ = nth(2, r)
        vn = (xa_be_leaf_rw_vname(head(as_)) if (pairp(as_) and (tail(as_) is None)) else None)
        return (
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(ref, tail(rs), okm, cm, st)
            if al_truthy((
                True
                if (p in okm)
                else (
                    (
                        (al_bool((vn in cm)) and al_eq(cm.get(vn), st)) or
                        (
                            (al_eq(st, sym("s")) and al_bool((not (xa_be_leaf_rw_r5u64a_sconst(ref, vn) is None)))) or
                            (al_eq(st, sym("u")) and al_bool((not (xa_be_leaf_rw_r5u64a_uconst(ref, vn) is None))))
                        )
                    )
                    if al_truthy(vn)
                    else None
                )
            ))
            else None
        )

def xa_be_leaf_rw_r5u64a_cpreds_ok_p(ref, cs, okm):
    if (cs is None):
        return True
    elif al_truthy(xa_be_leaf_rw_r5u64a_ss_in_p(xa_be_leaf_rw_refs_to(ref, head(cs)), okm)):
        return xa_be_leaf_rw_r5u64a_cpreds_ok_p(ref, tail(cs), okm)
    else:
        return None

# True when `hn` is a cold block still targeted by a `br` diamond (so diamond matching owns it, not straight-line).
def xa_be_leaf_rw_r5u64a_in_br_dia_p(ref, hn, b):
    return (
        xa_be_leaf_rw_r5u64a_any_br_pred_p(ref, xa_be_leaf_rw_refs_to(ref, hn))
        if al_truthy(xa_be_leaf_rw_cold_p(b))
        else None
    )

def xa_be_leaf_rw_r5u64a_any_br_pred_p(ref, rs):
    if (rs is None):
        return None
    elif al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, nth(0, head(rs)))), "br"):
        return True
    else:
        return xa_be_leaf_rw_r5u64a_any_br_pred_p(ref, tail(rs))

# Match a straight-line (post-R1bt) `call.rt` (`rt_div2`/`rt_sub2`/`rt_add2`) in block `hn`, returning
# `(kind sort hn call-inst dst nil a b extra)` or nil.
def xa_be_leaf_rw_r5u64a_sline(ref, an, tch, cm, hn):
    b = xa_be_leaf_rw_blk(ref, hn)
    is_ = (
        xa_be_leaf_rb_insts(b)
        if (al_truthy(b) and (not al_truthy(xa_be_leaf_rw_r5u64a_in_br_dia_p(ref, hn, b))))
        else None
    )
    return xa_be_leaf_rw_r5u64a_sl_is(ref, an, tch, cm, hn, is_)

def xa_be_leaf_rw_r5u64a_sl_is(ref, an, tch, cm, hn, is_):
    if (is_ is None):
        return None
    else:
        i = head(is_)
        rsym = (xa_be_leaf_rw_rt_sym(i) if al_num_eq(xa_list_len(xa_air_inst_args(i)), 3) else "")
        dn = (
            xa_be_leaf_rw_d0(i)
            if al_truthy(xa_be_x64_leaf_in_p(rsym, ["rt_div2", "rt_sub2", "rt_add2"]))
            else None
        )
        if ((dn is None) or (dn in cm)):
            return xa_be_leaf_rw_r5u64a_sl_is(ref, an, tch, cm, hn, tail(is_))
        else:
            a = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 1))
            b = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 2))
            au = (
                (
                    (al_bool((a in cm)) and al_eq(cm.get(a), sym("u"))) or
                    al_bool((not (xa_be_leaf_rw_r5u64a_uconst(ref, a) is None)))
                )
                if al_truthy(a)
                else None
            )
            bu = ((al_bool((b in cm)) and al_eq(cm.get(b), sym("u"))) if al_truthy(b) else None)
            ar = (xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a) if al_truthy(a) else None)
            br = (xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b) if al_truthy(b) else None)
            ab = (xa_be_leaf_rw_r5u64a_big(ref, a) if al_truthy(a) else None)
            bb = (xa_be_leaf_rw_r5u64a_big(ref, b) if al_truthy(b) else None)
            if (al_equal(rsym, "rt_div2") and al_truthy(au) and (al_truthy(bu) or al_truthy(br))):
                return [
                    sym("sl-udiv"),
                    sym("u"),
                    hn,
                    i,
                    dn,
                    None,
                    a,
                    b,
                    cons((sym("u") if al_truthy(bu) else sym("fx")), True)
                ]
            elif (al_equal(rsym, "rt_sub2") and
                al_truthy(ar) and
                al_truthy(bb) and
                ((head(ar) - bb) >= 0) and
                ((tail(ar) - bb) <= 18446744073709551615)):
                return [sym("sl-usub"), sym("u"), hn, i, dn, None, a, b, bb]
            elif (al_equal(rsym, "rt_add2") and
                al_truthy(ab) and
                al_num_eq(ab, -9223372036854775808) and
                al_truthy(bu)):
                return [sym("sl-sadd"), sym("s"), hn, i, dn, None, b, a, ab]
            elif (al_equal(rsym, "rt_add2") and
                al_truthy(bb) and
                al_num_eq(bb, -9223372036854775808) and
                (a in cm) and
                al_eq(cm.get(a), sym("u"))):
                return [sym("sl-sadd"), sym("s"), hn, i, dn, None, a, b, bb]
            else:
                return xa_be_leaf_rw_r5u64a_sl_is(ref, an, tch, cm, hn, tail(is_))

# True when operand `o` is the tagged word of SSA `val` `v` (`l.val.bits v` or `(imm-i 8*k)` for fixnum `h.const k`).
def xa_be_leaf_rw_r5u64a_wop_p(ref, o, v):
    if (not pairp(o)):
        return None
    elif al_eq(head(o), sym("var")):
        return xa_be_leaf_rw_word_of_p(ref, nth(1, o), v)
    elif (al_eq(head(o), sym("imm-i")) and numberp(nth(1, o))):
        hi = xa_be_leaf_rw_dop(ref, v, "h.const")
        a0 = (xa_be_leaf_rw_arg(hi, 0) if al_truthy(hi) else None)
        return (
            (
                (
                    (
                        al_bool(al_num_eq(nth(1, o), (8 * nth(1, a0))))
                        if al_truthy(xa_be_leaf_iv_fix_p(nth(1, a0)))
                        else None
                    )
                    if numberp(nth(1, a0))
                    else None
                )
                if al_eq(head(a0), sym("imm-i"))
                else None
            )
            if pairp(a0)
            else None
        )
    else:
        return None

# True when operand `o` is the untagged `i64` fixnum value of `v` (`(l.sar (word v) 3)` or `(imm-i k)` for `h.const k`).
def xa_be_leaf_rw_r5u64a_rop_p(ref, o, v):
    if (not pairp(o)):
        return None
    elif al_eq(head(o), sym("var")):
        si = xa_be_leaf_rw_dop(ref, nth(1, o), "l.sar")
        return (
            (
                xa_be_leaf_rw_r5u64a_wop_p(ref, xa_be_leaf_rw_arg(si, 0), v)
                if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(si, 1), 3))
                else None
            )
            if al_truthy(si)
            else None
        )
    elif (al_eq(head(o), sym("imm-i")) and numberp(nth(1, o))):
        hi = xa_be_leaf_rw_dop(ref, v, "h.const")
        a0 = (xa_be_leaf_rw_arg(hi, 0) if al_truthy(hi) else None)
        return (
            (
                (
                    (
                        al_bool(al_num_eq(nth(1, o), nth(1, a0)))
                        if al_truthy(xa_be_leaf_iv_fix_p(nth(1, a0)))
                        else None
                    )
                    if numberp(nth(1, a0))
                    else None
                )
                if al_eq(head(a0), sym("imm-i"))
                else None
            )
            if pairp(a0)
            else None
        )
    else:
        return None

# True when `v` is a static 61-bit fixnum `(h.const (imm-i k))`.
def xa_be_leaf_rw_r5u64a_fixconst_p(ref, v):
    hi = xa_be_leaf_rw_dop(ref, v, "h.const")
    a0 = (xa_be_leaf_rw_arg(hi, 0) if al_truthy(hi) else None)
    return (
        (
            (xa_be_leaf_iv_fix_p(nth(1, a0)) if numberp(nth(1, a0)) else None)
            if al_eq(head(a0), sym("imm-i"))
            else None
        )
        if pairp(a0)
        else None
    )

# True when diamond head tag word `mv` proves both `a` and `b` are tag-0 fixnums on the true edge of `(l.eq (l.and mv 7) 0)`.
def xa_be_leaf_rw_r5u64a_mv_ok_p(ref, an, hn, mv, a, b):
    oi = xa_be_leaf_rw_dop(ref, mv, "l.or")
    if (al_truthy(oi) and al_num_eq(xa_list_len(xa_air_inst_args(oi)), 2)):
        o0 = xa_be_leaf_rw_arg(oi, 0)
        o1 = xa_be_leaf_rw_arg(oi, 1)
        return al_or(
            (
                xa_be_leaf_rw_r5u64a_wop_p(ref, o1, b)
                if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, o0, a))
                else None
            ),
            lambda: (
                xa_be_leaf_rw_r5u64a_wop_p(ref, o1, a)
                if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, o0, b))
                else None
            )
        )
    elif (al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, [sym("var"), mv], a)) and
        ((not (xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b) is None)) or
            al_truthy(xa_be_leaf_rw_r5u64a_fixconst_p(ref, b)))):
        return True
    elif (al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, [sym("var"), mv], b)) and
        ((not (xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a) is None)) or
            al_truthy(xa_be_leaf_rw_r5u64a_fixconst_p(ref, a)))):
        return True
    else:
        return None

# True when `q` is directly `(l.sdiv ra rb)` matching `(a, b)`.
def xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, q, a, b):
    qi = (xa_be_leaf_rw_dop(ref, q, "l.sdiv") if al_truthy(q) else None)
    return (
        (
            xa_be_leaf_rw_r5u64a_rop_p(ref, xa_be_leaf_rw_arg(qi, 1), b)
            if al_truthy(xa_be_leaf_rw_r5u64a_rop_p(ref, xa_be_leaf_rw_arg(qi, 0), a))
            else None
        )
        if al_truthy(qi)
        else None
    )

# True when `q` is `(l.sdiv ra rb)` or its floored-division adjustment (`l.add q0 mask` or `l.select`) matching `(a, b)`.
def xa_be_leaf_rw_r5u64a_sdiv_of_p(ref, q, a, b):
    qi = (xa_be_leaf_rw_dinst(ref, q) if al_truthy(q) else None)
    if (qi is None):
        return None
    elif al_equal(xa_be_leaf_rw_op(qi), "l.sdiv"):
        return xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, q, a, b)
    elif al_equal(xa_be_leaf_rw_op(qi), "l.add"):
        return al_or(
            xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 0)), a, b),
            lambda: xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 1)), a, b)
        )
    elif al_equal(xa_be_leaf_rw_op(qi), "l.select"):
        q1 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 1))
        q2 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(qi, 2))
        return al_or(
            xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, q2, a, b),
            lambda: xa_be_leaf_rw_r5u64a_sdiv_inst_p(ref, q1, a, b)
        )
    else:
        return None

# True when fast-arm result `vout` passed to join `jn` computes the exact fixnum op matching `rsym` on `(a, b)`.
def xa_be_leaf_rw_r5u64a_fval_ok_p(ref, vout, rsym, a, b):
    vn = xa_be_leaf_rw_vname(vout)
    fi = xa_be_leaf_rw_dop(ref, vn, "l.fix.word")
    rw = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0)) if al_truthy(fi) else None)
    ri = (xa_be_leaf_rw_dinst(ref, rw) if al_truthy(rw) else None)
    rop = (xa_be_leaf_rw_op(ri) if al_truthy(ri) else "")
    if (ri is None):
        return None
    elif (al_equal(rsym, "rt_add2") and (al_equal(rop, "l.add.ovf") or al_equal(rop, "l.add"))):
        o0 = xa_be_leaf_rw_arg(ri, 0)
        o1 = xa_be_leaf_rw_arg(ri, 1)
        return al_or(
            (
                xa_be_leaf_rw_r5u64a_wop_p(ref, o1, b)
                if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, o0, a))
                else None
            ),
            lambda: (
                xa_be_leaf_rw_r5u64a_wop_p(ref, o1, a)
                if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, o0, b))
                else None
            )
        )
    elif (al_equal(rsym, "rt_sub2") and (al_equal(rop, "l.sub.ovf") or al_equal(rop, "l.sub"))):
        return (
            xa_be_leaf_rw_r5u64a_wop_p(ref, xa_be_leaf_rw_arg(ri, 1), b)
            if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, xa_be_leaf_rw_arg(ri, 0), a))
            else None
        )
    elif (al_equal(rsym, "rt_mul2") and (al_equal(rop, "l.mul.ovf") or al_equal(rop, "l.mul"))):
        o0 = xa_be_leaf_rw_arg(ri, 0)
        o1 = xa_be_leaf_rw_arg(ri, 1)
        return al_or(
            (
                xa_be_leaf_rw_r5u64a_wop_p(ref, o1, b)
                if al_truthy(xa_be_leaf_rw_r5u64a_rop_p(ref, o0, a))
                else None
            ),
            lambda: al_or(
                (
                    xa_be_leaf_rw_r5u64a_rop_p(ref, o1, b)
                    if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, o0, a))
                    else None
                ),
                lambda: al_or(
                    (
                        xa_be_leaf_rw_r5u64a_wop_p(ref, o1, a)
                        if al_truthy(xa_be_leaf_rw_r5u64a_rop_p(ref, o0, b))
                        else None
                    ),
                    lambda: (
                        xa_be_leaf_rw_r5u64a_rop_p(ref, o1, a)
                        if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, o0, b))
                        else None
                    )
                )
            )
        )
    elif al_equal(rsym, "rt_div2"):
        if (al_equal(rop, "l.shl") and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ri, 1), 3))):
            return xa_be_leaf_rw_r5u64a_sdiv_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ri, 0)), a, b)
        elif (al_equal(rop, "l.and") and al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ri, 1), -8))):
            si = xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ri, 0)), "l.sar")
            k = (
                nth(1, xa_be_leaf_rw_arg(si, 1))
                if (al_truthy(si) and
                    pairp(xa_be_leaf_rw_arg(si, 1)) and
                    al_eq(head(xa_be_leaf_rw_arg(si, 1)), sym("imm-i")))
                else -1
            )
            bc = xa_be_leaf_rw_u64_const(ref, b)
            return (
                (
                    (
                        (
                            (
                                xa_be_leaf_rw_r5u64a_wop_p(ref, xa_be_leaf_rw_arg(si, 0), a)
                                if al_num_eq(nth(1, bc), xa_be_leaf_iv_pow2(k))
                                else None
                            )
                            if (k <= 60)
                            else None
                        )
                        if (k >= 1)
                        else None
                    )
                    if al_truthy(bc)
                    else None
                )
                if al_truthy(si)
                else None
            )
        else:
            return None
    else:
        return None

# True when every block in `fblks` contains only pure (or `l.sdiv`/`l.srem` for `rt_div2`) ops and every edge to `jn`
# passes the matching fixnum computation on `(a, b)`.
def xa_be_leaf_rw_r5u64a_fblks_ok_p(ref, fblks, jn, rsym, a, b):
    if (fblks is None):
        return True
    else:
        blk = xa_be_leaf_rw_blk(ref, head(fblks))
        return (
            (
                (
                    xa_be_leaf_rw_r5u64a_fblks_ok_p(ref, tail(fblks), jn, rsym, a, b)
                    if al_truthy(xa_be_leaf_rw_r5u64a_frefs_ok_p(ref, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(blk)), jn, rsym, a, b))
                    else None
                )
                if al_truthy(xa_be_leaf_rw_r5u64a_fis_ok_p(xa_be_leaf_rb_insts(blk), al_equal(rsym, "rt_div2")))
                else None
            )
            if al_truthy(blk)
            else None
        )

def xa_be_leaf_rw_r5u64a_fis_ok_p(is_, div_p):
    if (is_ is None):
        return True
    elif (al_truthy(xa_be_leaf_rw_pure_p(head(is_))) or
        (al_truthy(div_p) and
            (al_equal(xa_be_leaf_rw_op(head(is_)), "l.sdiv") or
                al_equal(xa_be_leaf_rw_op(head(is_)), "l.srem")))):
        return xa_be_leaf_rw_r5u64a_fis_ok_p(tail(is_), div_p)
    else:
        return None

def xa_be_leaf_rw_r5u64a_frefs_ok_p(ref, rs, jn, rsym, a, b):
    if (rs is None):
        return True
    elif al_equal(nth(1, head(rs)), jn):
        return (
            (
                (
                    xa_be_leaf_rw_r5u64a_frefs_ok_p(ref, tail(rs), jn, rsym, a, b)
                    if al_truthy(xa_be_leaf_rw_r5u64a_fval_ok_p(ref, head(nth(2, head(rs))), rsym, a, b))
                    else None
                )
                if (tail(nth(2, head(rs))) is None)
                else None
            )
            if pairp(nth(2, head(rs)))
            else None
        )
    else:
        return xa_be_leaf_rw_r5u64a_frefs_ok_p(ref, tail(rs), jn, rsym, a, b)

# True when comparison fast arm `fb` contains only pure ops and its `br` condition `fc` matches `rsym` on `(a, b)`.
def xa_be_leaf_rw_r5u64a_cmp_fb_ok_p(ref, fb, fc, rsym, a, b):
    fci = xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(fc))
    fop = (xa_be_leaf_rw_op(fci) if al_truthy(fci) else "")
    exp = xa_be_leaf_rw_r5u64a_cmp_op(rsym, None)
    flp = ("l.gt" if al_equal(exp, "l.lt") else ("l.ge" if al_equal(exp, "l.le") else ("l.lt" if al_equal(exp, "l.gt") else ("l.le" if al_equal(exp, "l.ge") else ("l.eq" if al_equal(exp, "l.eq") else None)))))
    return (
        (
            (
                (
                    lambda o0, o1:
                        al_or(
                            (
                                al_or(
                                    (
                                        xa_be_leaf_rw_r5u64a_wop_p(ref, o1, b)
                                        if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, o0, a))
                                        else None
                                    ),
                                    lambda: (
                                        xa_be_leaf_rw_r5u64a_rop_p(ref, o1, b)
                                        if al_truthy(xa_be_leaf_rw_r5u64a_rop_p(ref, o0, a))
                                        else None
                                    )
                                )
                                if al_equal(fop, exp)
                                else None
                            ),
                            lambda: (
                                al_or(
                                    (
                                        xa_be_leaf_rw_r5u64a_wop_p(ref, o1, a)
                                        if al_truthy(xa_be_leaf_rw_r5u64a_wop_p(ref, o0, b))
                                        else None
                                    ),
                                    lambda: (
                                        xa_be_leaf_rw_r5u64a_rop_p(ref, o1, a)
                                        if al_truthy(xa_be_leaf_rw_r5u64a_rop_p(ref, o0, b))
                                        else None
                                    )
                                )
                                if al_equal(fop, flp)
                                else None
                            )
                        )
                )(xa_be_leaf_rw_arg(fci, 0), xa_be_leaf_rw_arg(fci, 1))
                if al_num_eq(xa_list_len(xa_air_inst_args(fci)), 2)
                else None
            )
            if al_truthy(xa_be_leaf_rw_r5u64a_fis_ok_p(xa_be_leaf_rb_insts(fb), None))
            else None
        )
        if al_truthy(fci)
        else None
    )

# Match one 64-bit arithmetic diamond (or post-R1bt straight-line call) at `hn` under `an`, `tch`, and `cm`.
# Returns `(kind sort hn jn-or-inst jp dead-blks a b c-extra)` or nil.
def xa_be_leaf_rw_r5u64a_arith(ref, an, tch, cm, hn):
    hd = xa_be_leaf_rw_r5u64a_head(ref, hn)
    if (hd is None):
        return xa_be_leaf_rw_r5u64a_sline(ref, an, tch, cm, hn)
    else:
        fn = nth(0, hd)
        cn = nth(1, hd)
        mv = nth(4, hd)
        cb = xa_be_leaf_rw_blk(ref, cn)
        csig = xa_be_leaf_rw_r5u64a_cold_call(ref, cb)
        rsym = (nth(0, csig) if al_truthy(csig) else "")
        a = (nth(1, csig) if al_truthy(csig) else None)
        b = (nth(2, csig) if al_truthy(csig) else None)
        jn = (nth(3, csig) if al_truthy(csig) else None)
        jb = (xa_be_leaf_rw_blk(ref, jn) if al_truthy(jn) else None)
        jps = (xa_be_leaf_rb_params(jb) if al_truthy(jb) else None)
        jp = (
            xa_air_v_param_name(head(jps))
            if (pairp(jps) and (tail(jps) is None) and al_equal(str(xa_air_v_param_type(head(jps))), "val"))
            else None
        )
        fres = (
            xa_be_leaf_rw_r5u64a_fblks(ref, hn, fn, cn, jn, csig, [fn], map_put({}, fn, True), map_put({}, cn, True), 8)
            if (al_truthy(jp) and al_truthy(xa_be_leaf_rw_r5u64a_mv_ok_p(ref, an, hn, mv, a, b)))
            else None
        )
        fblks = (head(fres) if al_truthy(fres) else None)
        cblks = (tail(fres) if al_truthy(fres) else None)
        if ((fres is None) or
            (not al_truthy(xa_be_leaf_rw_r5u64a_fblks_ok_p(ref, fblks, jn, rsym, a, b))) or
            (not al_truthy(xa_be_leaf_rw_r5u64a_closed_dia_p(ref, hn, cblks, jn, fblks, cm, xa_be_leaf_rw_r5u64a_rsort(ref, rsym, b))))):
            if (csig is None):
                return xa_be_leaf_rw_r5u64a_sline(ref, an, tch, cm, hn)
            else:
                return None
        else:
            dead = xa_append_fast(cblks, fblks)
            au = (
                (al_bool((a in cm)) and al_eq(cm.get(a), sym("u"))) or
                al_bool((not (xa_be_leaf_rw_r5u64a_uconst(ref, a) is None)))
            )
            bu = (al_bool((b in cm)) and al_eq(cm.get(b), sym("u")))
            as_ = (al_bool((a in cm)) and al_eq(cm.get(a), sym("s")))
            ar = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a)
            br = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b)
            ab = xa_be_leaf_rw_r5u64a_big(ref, a)
            bb = xa_be_leaf_rw_r5u64a_big(ref, b)
            bc = xa_be_leaf_rw_u64_const(ref, b)
            if (al_equal(rsym, "rt_div2") and al_truthy(au) and (al_truthy(bu) or al_truthy(br))):
                return [
                    sym("udiv"),
                    sym("u"),
                    hn,
                    jn,
                    jp,
                    dead,
                    a,
                    b,
                    cons((sym("u") if al_truthy(bu) else sym("fx")), True)
                ]
            elif (al_equal(rsym, "rt_sub2") and
                al_truthy(ar) and
                al_truthy(bb) and
                ((head(ar) - bb) >= 0) and
                ((tail(ar) - bb) <= 18446744073709551615)):
                return [sym("usub"), sym("u"), hn, jn, jp, dead, a, b, bb]
            elif (al_equal(rsym, "rt_mul2") and (a in cm) and al_eq(cm.get(a), sym("u")) and al_truthy(br)):
                return [sym("umul"), sym("u"), hn, jn, jp, dead, a, b, (sym("nn") if (head(br) >= 0) else sym("chk"))]
            elif (al_equal(rsym, "rt_mul2") and al_truthy(bu) and al_truthy(ar)):
                return [sym("umul"), sym("u"), hn, jn, jp, dead, b, a, (sym("nn") if (head(ar) >= 0) else sym("chk"))]
            elif (al_equal(rsym, "rt_add2") and
                al_truthy(ab) and
                al_num_eq(ab, -9223372036854775808) and
                al_truthy(bu)):
                return [sym("sadd"), sym("s"), hn, jn, jp, dead, b, a, ab]
            elif (al_equal(rsym, "rt_add2") and
                al_truthy(bb) and
                al_num_eq(bb, -9223372036854775808) and
                (a in cm) and
                al_eq(cm.get(a), sym("u"))):
                return [sym("sadd"), sym("s"), hn, jn, jp, dead, a, b, bb]
            elif (al_equal(rsym, "rt_sub2") and al_truthy(as_) and al_truthy(bc) and al_num_eq(nth(1, bc), 1)):
                return [sym("ssub1"), sym("s"), hn, jn, jp, dead, a, b, 1]
            else:
                return None

# Map runtime comparison symbol to unsigned or signed AIR-L comparison opcode (nil if unknown).
def xa_be_leaf_rw_r5u64a_cmp_op(rsym, uns_p):
    if al_equal(rsym, "rt_b_lt"):
        if al_truthy(uns_p):
            return "l.ult"
        else:
            return "l.lt"
    elif al_equal(rsym, "rt_b_le"):
        if al_truthy(uns_p):
            return "l.ule"
        else:
            return "l.le"
    elif al_equal(rsym, "rt_b_gt"):
        if al_truthy(uns_p):
            return "l.ugt"
        else:
            return "l.gt"
    elif al_equal(rsym, "rt_b_ge"):
        if al_truthy(uns_p):
            return "l.uge"
        else:
            return "l.ge"
    elif al_equal(rsym, "rt_b_num_eq"):
        return "l.eq"
    else:
        return None

# Match one 64-bit unsigned or signed comparison diamond headed by `hn` under `an` and `cm`.
# Returns `(kind lop hn fn cn a b ak bk tref fref rebox-info)` or nil.
def xa_be_leaf_rw_r5u64a_cmp(ref, an, cm, hn):
    hd = xa_be_leaf_rw_r5u64a_head(ref, hn)
    if (hd is None):
        return None
    else:
        fn = nth(0, hd)
        cn = nth(1, hd)
        mv = nth(4, hd)
        fb = xa_be_leaf_rw_blk(ref, fn)
        cb = xa_be_leaf_rw_blk(ref, cn)
        if (not (al_truthy(fb) and
            al_truthy(cb) and
            (not al_truthy(xa_be_leaf_rw_cold_p(fb))) and
            al_truthy(xa_be_leaf_rw_cold_p(cb)) and
            al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, 1)) and
            al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, 2)) and
            al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb)) and
            al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb)) and
            al_equal(xa_be_leaf_rw_top(fb), "br") and
            al_equal(xa_be_leaf_rw_top(cb), "br"))):
            return None
        else:
            fta = xa_air_term_args(xa_be_leaf_rb_term(fb))
            cta = xa_air_term_args(xa_be_leaf_rb_term(cb))
            cis = xa_be_leaf_rb_insts(cb)
            nc = xa_list_len(cis)
            i0 = (nth(0, cis) if al_num_eq(nc, 3) else (nth(1, cis) if (al_num_eq(nc, 4) and al_equal(xa_be_leaf_rw_op(nth(0, cis)), "h.const")) else None))
            i1 = (nth(1, cis) if al_num_eq(nc, 3) else (nth(2, cis) if al_num_eq(nc, 4) else None))
            i2 = (nth(2, cis) if al_num_eq(nc, 3) else (nth(3, cis) if al_num_eq(nc, 4) else None))
            rsym = (
                xa_be_leaf_rw_rt_sym(i0)
                if (al_truthy(i0) and al_num_eq(xa_list_len(xa_air_inst_args(i0)), 3))
                else ""
            )
            ok_cold = (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_be_leaf_rw_var_p(head(cta), xa_be_leaf_rw_d0(i2))
                                            if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, 1), 7))
                                            else None
                                        )
                                        if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, 0), xa_be_leaf_rw_d0(i1)))
                                        else None
                                    )
                                    if al_equal(xa_be_leaf_rw_op(i2), "l.ne")
                                    else None
                                )
                                if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, 0), xa_be_leaf_rw_d0(i0)))
                                else None
                            )
                            if al_equal(xa_be_leaf_rw_op(i1), "l.val.bits")
                            else None
                        )
                        if al_equal(nth(2, fta), nth(2, cta))
                        else None
                    )
                    if al_equal(nth(1, fta), nth(1, cta))
                    else None
                )
                if al_truthy(i0)
                else None
            )
            a = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 1)) if al_truthy(ok_cold) else None)
            b = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 2)) if al_truthy(ok_cold) else None)
            if (not (al_truthy(a) and
                al_truthy(b) and
                al_truthy(xa_be_leaf_rw_r5u64a_cmp_op(rsym, True)) and
                al_truthy(xa_be_leaf_rw_r5u64a_mv_ok_p(ref, an, hn, mv, a, b)) and
                al_truthy(xa_be_leaf_rw_r5u64a_cmp_fb_ok_p(ref, fb, head(fta), rsym, a, b)))):
                return None
            else:
                au = (al_bool((a in cm)) and al_eq(cm.get(a), sym("u")))
                bu = (al_bool((b in cm)) and al_eq(cm.get(b), sym("u")))
                as_ = (al_bool((a in cm)) and al_eq(cm.get(a), sym("s")))
                bs = (al_bool((b in cm)) and al_eq(cm.get(b), sym("s")))
                ar = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, a)
                br = xa_be_leaf_rw_r5u64a_fx_rng(an, hn, b)
                if ((al_truthy(au) or al_truthy(bu)) and
                    (al_truthy(au) or (al_truthy(ar) and (head(ar) >= 0))) and
                    (al_truthy(bu) or (al_truthy(br) and (head(br) >= 0)))):
                    lop = xa_be_leaf_rw_r5u64a_cmp_op(rsym, True)
                    rb = (cons(sym("f"), a) if (al_truthy(au) and (not al_truthy(bu)) and al_equal(rsym, "rt_b_ge")) else (cons(True, a) if (al_truthy(au) and (not al_truthy(bu)) and al_equal(rsym, "rt_b_lt")) else None))
                    return [
                        sym("ucmp"),
                        lop,
                        hn,
                        fn,
                        cn,
                        a,
                        b,
                        (sym("raw") if al_truthy(au) else sym("fx")),
                        (sym("raw") if al_truthy(bu) else sym("fx")),
                        nth(1, fta),
                        nth(2, fta),
                        rb
                    ]
                elif ((al_truthy(as_) or al_truthy(bs)) and
                    (al_truthy(as_) or al_truthy(ar)) and
                    (al_truthy(bs) or al_truthy(br))):
                    return [
                        sym("scmp"),
                        xa_be_leaf_rw_r5u64a_cmp_op(rsym, None),
                        hn,
                        fn,
                        cn,
                        a,
                        b,
                        (sym("raw") if al_truthy(as_) else sym("fx")),
                        (sym("raw") if al_truthy(bs) else sym("fx")),
                        nth(1, fta),
                        nth(2, fta),
                        None
                    ]
                else:
                    return None

# Grow candidate `(cm . arith-map)` to a fixpoint over arithmetic diamonds and same-sort non-entry `val` params.
def xa_be_leaf_rw_r5u64a_grow(ref, an, tch, cm, am):
    r1 = xa_be_leaf_rw_r5u64a_grow_ar(ref, an, tch, ref.get("order"), cm, am)
    cm1 = head(r1)
    am1 = tail(r1)
    cm2 = xa_be_leaf_rw_r5u64a_grow_ps(ref, tail(ref.get("order")), cm1)
    if al_num_eq(al_len(cm2), al_len(cm)):
        return cons(cm2, am1)
    else:
        return xa_be_leaf_rw_r5u64a_grow(ref, an, tch, cm2, am1)

def xa_be_leaf_rw_r5u64a_grow_ar(ref, an, tch, ns, cm, am):
    if (ns is None):
        return cons(cm, am)
    else:
        m = xa_be_leaf_rw_r5u64a_arith(ref, an, tch, cm, head(ns))
        if (al_truthy(m) and (not (nth(4, m) in cm))):
            return xa_be_leaf_rw_r5u64a_grow_ar(ref, an, tch, tail(ns), map_put(cm, nth(4, m), nth(1, m)), map_put(am, nth(4, m), m))
        else:
            return xa_be_leaf_rw_r5u64a_grow_ar(ref, an, tch, tail(ns), cm, am)

def xa_be_leaf_rw_r5u64a_grow_ps(ref, ns, cm):
    if (ns is None):
        return cm
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        ps = xa_be_leaf_rb_params(b)
        rs = (xa_be_leaf_rw_refs_to(ref, bn) if pairp(ps) else None)
        return xa_be_leaf_rw_r5u64a_grow_ps(ref, tail(ns), (xa_be_leaf_rw_r5u64a_gp(ref, ps, 0, rs, cm) if pairp(rs) else cm))

def xa_be_leaf_rw_r5u64a_gp(ref, ps, j, rs, cm):
    if (ps is None):
        return cm
    else:
        pn = xa_air_v_param_name(head(ps))
        st = (
            xa_be_leaf_rw_r5u64a_pargs_sort(ref, rs, j, cm, None, None)
            if (al_equal(str(xa_air_v_param_type(head(ps))), "val") and (not (pn in cm)))
            else None
        )
        return xa_be_leaf_rw_r5u64a_gp(ref, tail(ps), al_wrap((j + 1)), rs, (map_put(cm, pn, st) if al_truthy(st) else cm))

def xa_be_leaf_rw_r5u64a_pargs_sort(ref, rs, j, cm, cur, has_cm):
    if (rs is None):
        if al_truthy(has_cm):
            return cur
        else:
            return None
    else:
        a = nth(j, nth(2, head(rs)))
        vn = xa_be_leaf_rw_vname(a)
        if (al_truthy(vn) and (vn in cm)):
            s = cm.get(vn)
            if ((cur is None) or al_eq(cur, s)):
                return xa_be_leaf_rw_r5u64a_pargs_sort(ref, tail(rs), j, cm, s, True)
            else:
                return None
        elif (al_truthy(vn) and
            ((cur is None) or al_eq(cur, sym("s"))) and
            al_truthy(xa_be_leaf_rw_r5u64a_sconst(ref, vn))):
            return xa_be_leaf_rw_r5u64a_pargs_sort(ref, tail(rs), j, cm, sym("s"), has_cm)
        elif (al_truthy(vn) and
            ((cur is None) or al_eq(cur, sym("u"))) and
            al_truthy(xa_be_leaf_rw_r5u64a_uconst(ref, vn))):
            return xa_be_leaf_rw_r5u64a_pargs_sort(ref, tail(rs), j, cm, sym("u"), has_cm)
        else:
            return None

# Collect all matched comparison diamonds under `cm`, returning a list of cmp descriptors.
def xa_be_leaf_rw_r5u64a_cmps(ref, an, cm, ns, acc):
    if (ns is None):
        return reverse(acc)
    else:
        m = xa_be_leaf_rw_r5u64a_cmp(ref, an, cm, head(ns))
        return xa_be_leaf_rw_r5u64a_cmps(ref, an, cm, tail(ns), (cons(m, acc) if al_truthy(m) else acc))

# Build ownership maps `(del-own sl-own hd-own cmp-map)` for matched arith/cmp diamonds: `del-own` holds ONLY deleted
# arm blocks (never head `hn`), `sl-own` holds matched straight-line `call.rt` dsts, `hd-own` holds matched diamond
# heads (for tag-check sweeps only), and `cmp-map` maps deleted `fn`/`cn` blocks to their cmp descriptor.
def xa_be_leaf_rw_r5u64a_owned(am, ks, cmps):
    r1 = xa_be_leaf_rw_r5u64a_own_ar(am, ks, {}, {}, {})
    return xa_be_leaf_rw_r5u64a_own_cmp(cmps, nth(0, r1), nth(1, r1), nth(2, r1), {})

def xa_be_leaf_rw_r5u64a_own_ar(am, ks, delm, slm, hdm):
    if (ks is None):
        return [delm, slm, hdm]
    else:
        d = am.get(head(ks))
        if (d is None):
            return xa_be_leaf_rw_r5u64a_own_ar(am, tail(ks), delm, slm, hdm)
        elif (al_eq(nth(0, d), sym("sl-udiv")) or
            al_eq(nth(0, d), sym("sl-usub")) or
            al_eq(nth(0, d), sym("sl-sadd"))):
            return xa_be_leaf_rw_r5u64a_own_ar(am, tail(ks), delm, map_put(slm, nth(4, d), True), hdm)
        else:
            return xa_be_leaf_rw_r5u64a_own_ar(am, tail(ks), xa_be_leaf_rw_set_add(delm, nth(5, d)), slm, map_put(hdm, nth(2, d), True))

def xa_be_leaf_rw_r5u64a_own_cmp(cs, delm, slm, hdm, cmpm):
    if (cs is None):
        return [delm, slm, hdm, cmpm]
    else:
        c = head(cs)
        return xa_be_leaf_rw_r5u64a_own_cmp(tail(cs), map_put(map_put(delm, nth(3, c), True), nth(4, c), True), slm, map_put(hdm, nth(2, c), True), map_put(map_put(cmpm, nth(3, c), c), nth(4, c), c))

# True when every occurrence of `v` in `bref = (blk-ref tgt args)` targets either a same-sort param in `cm` or (when
# `rebox-ok` is true) a non-`cm` `val` param that `maybe-rebox` will rebox.
def xa_be_leaf_rw_r5u64a_bref_ok_p(ref, cm, vs, v, bref, rebox_ok):
    tb = xa_be_leaf_rw_blk(ref, nth(1, bref))
    return (
        xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, nth(2, bref), xa_be_leaf_rb_params(tb), rebox_ok)
        if al_truthy(tb)
        else None
    )

def xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, as_, ps, rebox_ok):
    if (as_ is None):
        return True
    elif (ps is None):
        return None
    elif al_truthy(xa_be_leaf_rw_var_p(head(as_), v)):
        pn = xa_air_v_param_name(head(ps))
        return (
            xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, tail(as_), tail(ps), rebox_ok)
            if al_truthy((
                True
                if ((pn in cm) and al_eq(cm.get(pn), vs))
                else (al_bool((not (pn in cm))) if al_truthy(rebox_ok) else None)
            ))
            else None
        )
    else:
        return xa_be_leaf_rw_r5u64a_bargs_ok_p(cm, vs, v, tail(as_), tail(ps), rebox_ok)

# True when terminator `tm` only passes `v` as `blk-ref` edge arguments targeting same-sort params in `cm`.
def xa_be_leaf_rw_r5u64a_term_ok_p(ref, cm, vs, v, tm):
    op = str(xa_air_term_op(tm))
    return (
        xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, xa_air_term_args(tm))
        if (not al_equal(op, "ret"))
        else None
    )

def xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, os):
    if (os is None):
        return True
    elif (not pairp(head(os))):
        return xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, tail(os))
    elif al_truthy(xa_be_leaf_rw_var_p(head(os), v)):
        return None
    elif al_eq(head(head(os)), sym("blk-ref")):
        return (
            xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, tail(os))
            if al_truthy(xa_be_leaf_rw_r5u64a_bref_ok_p(ref, cm, vs, v, head(os), None))
            else None
        )
    elif al_eq(head(head(os)), sym("sw-arm")):
        return xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, xa_append_fast(tail(tail(head(os))), tail(os)))
    else:
        return xa_be_leaf_rw_r5u64a_tops_ok_p(ref, cm, vs, v, tail(os))

# True when a `l.and w 7` tag extraction is strictly used by `(l.eq t 0)` in a matched diamond head `hd-own` or an int guard.
def xa_be_leaf_rw_r5u64a_tag_ok_p(ref, delm, hdm, tnm, ss):
    if (ss is None):
        return True
    else:
        s = head(ss)
        bn = nth(0, s)
        kind = nth(1, s)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(kind, sym("inst")) else "")
        return (
            xa_be_leaf_rw_r5u64a_tag_ok_p(ref, delm, hdm, tnm, tail(ss))
            if al_truthy((
                True
                if (bn in delm)
                else (
                    (
                        xa_be_leaf_rw_r5u64a_eq_br_ok_p(delm, hdm, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)))
                        if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 0))
                        else None
                    )
                    if al_equal(op, "l.eq")
                    else None
                )
            ))
            else None
        )

def xa_be_leaf_rw_r5u64a_eq_br_ok_p(delm, hdm, ss):
    if (ss is None):
        return True
    elif ((nth(0, head(ss)) in delm) or
        (al_eq(nth(1, head(ss)), sym("term")) and (nth(0, head(ss)) in hdm))):
        return xa_be_leaf_rw_r5u64a_eq_br_ok_p(delm, hdm, tail(ss))
    else:
        return None

# True when every site of `v` in `cm` is strictly consumed by a deleted arith/cmp arm, a matched straight-line `call.rt`,
# a same-sort param in `cm`, a bounded `maybe-rebox` cmp arm, or an owned tag test / exempt `int` guard on `v`.
def xa_be_leaf_rw_r5u64a_uses_ok_p(ref, cm, own, v, ss):
    if (ss is None):
        return True
    else:
        s = head(ss)
        bn = nth(0, s)
        kind = nth(1, s)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(kind, sym("inst")) else "")
        delm = nth(0, own)
        slm = nth(1, own)
        hdm = nth(2, own)
        cmpm = nth(3, own)
        vs = cm.get(v)
        return (
            xa_be_leaf_rw_r5u64a_uses_ok_p(ref, cm, own, v, tail(ss))
            if al_truthy(((
                lambda c:
                    (
                        lambda rb:
                            (
                                xa_be_leaf_rw_r5u64a_bref_ok_p(ref, cm, vs, v, nth(10, c), ((al_eq(head(rb), sym("f")) and al_equal(tail(rb), v)) if al_truthy(rb) else None))
                                if al_truthy(xa_be_leaf_rw_r5u64a_bref_ok_p(ref, cm, vs, v, nth(9, c), ((al_eq(head(rb), True) and al_equal(tail(rb), v)) if al_truthy(rb) else None)))
                                else None
                            )
                    )(nth(11, c))
            )(cmpm.get(bn)) if (al_eq(kind, sym("term")) and (bn in cmpm)) else (True if (bn in delm) else (True if (al_eq(kind, sym("inst")) and (xa_be_leaf_rw_d0(i) in slm)) else (xa_be_leaf_rw_r5u64a_w_ok_p(ref, delm, hdm, xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i))) if (al_eq(kind, sym("inst")) and al_equal(op, "l.val.bits")) else (xa_be_leaf_rw_r5u64a_term_ok_p(ref, cm, vs, v, i) if al_eq(kind, sym("term")) else None))))))
            else None
        )

def xa_be_leaf_rw_r5u64a_w_ok_p(ref, delm, hdm, w, ss):
    if (ss is None):
        return True
    else:
        s = head(ss)
        bn = nth(0, s)
        kind = nth(1, s)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(kind, sym("inst")) else "")
        return (
            xa_be_leaf_rw_r5u64a_w_ok_p(ref, delm, hdm, w, tail(ss))
            if al_truthy((
                True
                if (bn in delm)
                else al_or(
                    (
                        (
                            (
                                True
                                if (not (xa_be_leaf_rw_int_guard(ref, w) is None))
                                else xa_be_leaf_rw_r5u64a_tag_ok_p(ref, delm, hdm, xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)))
                            )
                            if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7))
                            else None
                        )
                        if al_equal(op, "l.and")
                        else None
                    ),
                    lambda: (
                        xa_be_leaf_rw_r5u64a_or_ok_p(ref, delm, hdm, xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)))
                        if al_equal(op, "l.or")
                        else None
                    )
                )
            ))
            else None
        )

def xa_be_leaf_rw_r5u64a_or_ok_p(ref, delm, hdm, ss):
    if (ss is None):
        return True
    else:
        s = head(ss)
        bn = nth(0, s)
        kind = nth(1, s)
        i = nth(2, s)
        op = (xa_be_leaf_rw_op(i) if al_eq(kind, sym("inst")) else "")
        return (
            xa_be_leaf_rw_r5u64a_or_ok_p(ref, delm, hdm, tail(ss))
            if al_truthy((
                True
                if (bn in delm)
                else (
                    (
                        xa_be_leaf_rw_r5u64a_tag_ok_p(ref, delm, hdm, xa_be_leaf_rw_d0(i), xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(i)))
                        if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 7))
                        else None
                    )
                    if al_equal(op, "l.and")
                    else None
                )
            ))
            else None
        )

# Prune `cm` to the greatest closed subset whose producers and consumers are all admitted.
def xa_be_leaf_rw_r5u64a_prune(ref, an, tch, cm, am):
    cmps = xa_be_leaf_rw_r5u64a_cmps(ref, an, cm, ref.get("order"), None)
    own = xa_be_leaf_rw_r5u64a_owned(am, map_keys(cm), cmps)
    cm1 = xa_be_leaf_rw_r5u64a_keep(ref, an, tch, cm, am, own, map_keys(cm), {})
    if al_num_eq(al_len(cm1), al_len(cm)):
        return [cm1, am, cmps]
    else:
        return xa_be_leaf_rw_r5u64a_prune(ref, an, tch, cm1, am)

def xa_be_leaf_rw_r5u64a_keep(ref, an, tch, cm, am, own, ks, acc):
    if (ks is None):
        return acc
    else:
        v = head(ks)
        prod_ok = (
            al_bool((not (xa_be_leaf_rw_r5u64a_arith(ref, an, tch, map_del(cm, v), nth(2, am.get(v))) is None)))
            if (v in am)
            else (
                lambda d:
                    (
                        lambda b:
                            (
                                lambda j:
                                    (
                                        al_eq(xa_be_leaf_rw_r5u64a_pargs_sort(ref, xa_be_leaf_rw_refs_to(ref, head(d)), j, cm, None, None), cm.get(v))
                                        if al_truthy(j)
                                        else None
                                    )
                            )((xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(b), v, 0) if al_truthy(b) else None))
                    )((xa_be_leaf_rw_blk(ref, head(d)) if (al_truthy(d) and al_eq(tail(d), sym("param"))) else None))
            )(xa_be_leaf_rw_def(ref, v))
        )
        return xa_be_leaf_rw_r5u64a_keep(ref, an, tch, cm, am, own, tail(ks), (
            map_put(acc, v, cm.get(v))
            if (al_truthy(prod_ok) and
                al_truthy(xa_be_leaf_rw_r5u64a_uses_ok_p(ref, cm, own, v, xa_be_leaf_rw_sites(ref, v))))
            else acc
        ))

# Emit raw `i64` operand for `n` in `cm` (or static BigInt, or `fx` via `l.val.bits`+`l.sar 3`): returns `(ref op insts)`.
def xa_be_leaf_rw_r5u64a_raw(ref, pfx, n, kind):
    if al_eq(kind, sym("raw")):
        return [ref, [sym("var"), n], None]
    elif al_eq(kind, sym("uconst")):
        return [ref, xa_be_leaf_rw_r5u64a_imm(xa_be_leaf_rw_r5u64a_uconst(ref, n)), None]
    elif al_eq(kind, sym("sconst")):
        return [ref, xa_be_leaf_rw_r5u64a_imm(xa_be_leaf_rw_r5u64a_sconst(ref, n)), None]
    else:
        fr = xa_be_leaf_rw_freshes(ref, [(pfx + "_w"), (pfx + "_u")], None)
        wn = nth(0, head(fr))
        un = nth(1, head(fr))
        return [
            tail(fr),
            [sym("var"), un],
            [
                xa_be_leaf_rw_mk(wn, "i64", "l.val.bits", [[sym("var"), n]]),
                xa_be_leaf_rw_mk(un, "i64", "l.sar", [[sym("var"), wn], [sym("imm-i"), 3]])
            ]
        ]

# Rewrite all matched comparison diamonds `cmps` (inserting bounded `< fx` fixnum rebox trampoline when needed).
def xa_be_leaf_rw_r5u64a_apply_cmps(ref, cm, cmps):
    if (cmps is None):
        return ref
    else:
        c = head(cmps)
        lop = nth(1, c)
        hn = nth(2, c)
        fn = nth(3, c)
        cn = nth(4, c)
        a = nth(5, c)
        b = nth(6, c)
        ak = nth(7, c)
        bk = nth(8, c)
        tr0 = nth(9, c)
        fr0 = nth(10, c)
        rb = nth(11, c)
        hb = xa_be_leaf_rw_blk(ref, hn)
        if (hb is None):
            return xa_be_leaf_rw_r5u64a_apply_cmps(ref, cm, tail(cmps))
        else:
            ra = xa_be_leaf_rw_r5u64a_raw(ref, (hn + "_ca"), a, ak)
            rb0 = xa_be_leaf_rw_r5u64a_raw(nth(0, ra), (hn + "_cb"), b, bk)
            fr1 = xa_be_leaf_rw_fresh(nth(0, rb0), (hn + "_cc"))
            cnm = head(fr1)
            r0 = tail(fr1)
            is_ = xa_append_fast(
                nth(2, ra),
                xa_append_fast(nth(2, rb0), [xa_be_leaf_rw_mk(cnm, "b1", lop, [nth(1, ra), nth(1, rb0)])])
            )
            tr_rb = xa_be_leaf_rw_r5u64a_maybe_rebox(r0, cm, hn, tr0, (tail(rb) if (al_truthy(rb) and al_eq(head(rb), True)) else None))
            fr_rb = xa_be_leaf_rw_r5u64a_maybe_rebox(head(tr_rb), cm, hn, fr0, (tail(rb) if (al_truthy(rb) and al_eq(head(rb), sym("f"))) else None))
            r1 = xa_be_leaf_rw_put_blk(
                head(fr_rb),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), is_),
                    xa_air_mk_term("br", [[sym("var"), cnm], tail(tr_rb), tail(fr_rb)], None, None),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
            r2 = xa_be_leaf_rw_rm_blks(r1, [fn, cn])
            return xa_be_leaf_rw_r5u64a_apply_cmps(r2, cm, tail(cmps))

def xa_be_leaf_rw_r5u64a_maybe_rebox(ref, cm, hn, bref, uv):
    tb = (xa_be_leaf_rw_blk(ref, nth(1, bref)) if al_truthy(uv) else None)
    ps = (xa_be_leaf_rb_params(tb) if al_truthy(tb) else None)
    if ((uv is None) or (not al_truthy(xa_be_leaf_rw_r5u64a_needs_rebox_p(cm, nth(2, bref), ps, uv)))):
        return cons(ref, bref)
    else:
        fr = xa_be_leaf_rw_freshes(ref, [(hn + "_rbx"), (hn + "_rbs"), (hn + "_rbf")], None)
        rbn = nth(0, head(fr))
        sh = nth(1, head(fr))
        fx = nth(2, head(fr))
        nargs = xa_be_leaf_rw_r5u64a_subst_as(cm, nth(2, bref), ps, uv, [sym("var"), fx], None)
        rblk = xa_be_leaf_rb_mk(
            rbn,
            None,
            [
                xa_be_leaf_rw_mk(sh, "i64", "l.shl", [[sym("var"), uv], [sym("imm-i"), 3]]),
                xa_be_leaf_rw_mk(fx, "val", "l.fix.word", [[sym("var"), sh]])
            ],
            xa_air_mk_term("jump", [[sym("blk-ref"), nth(1, bref), nargs]], None, None),
            None
        )
        r1 = xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(tail(fr), hn, rblk), [sym("r6ok"), rbn])
        return cons(r1, [sym("blk-ref"), rbn, None])

def xa_be_leaf_rw_r5u64a_needs_rebox_p(cm, as_, ps, v):
    if ((as_ is None) or (ps is None)):
        return None
    elif (al_truthy(xa_be_leaf_rw_var_p(head(as_), v)) and (not (xa_air_v_param_name(head(ps)) in cm))):
        return True
    else:
        return xa_be_leaf_rw_r5u64a_needs_rebox_p(cm, tail(as_), tail(ps), v)

def xa_be_leaf_rw_r5u64a_subst_as(cm, as_, ps, v, rep, acc):
    if ((as_ is None) or (ps is None)):
        return xa_rev_prepend(acc, as_)
    else:
        hit = (
            al_bool((not (xa_air_v_param_name(head(ps)) in cm)))
            if al_truthy(xa_be_leaf_rw_var_p(head(as_), v))
            else None
        )
        return xa_be_leaf_rw_r5u64a_subst_as(cm, tail(as_), tail(ps), v, rep, cons((rep if al_truthy(hit) else head(as_)), acc))

# Rewrite all matched arithmetic diamonds in `am` whose destination `jp` survived in `cm`.
def xa_be_leaf_rw_r5u64a_apply_ar(ref, cm, am, ks):
    if (ks is None):
        return ref
    else:
        d = am.get(head(ks))
        if (d is None):
            return xa_be_leaf_rw_r5u64a_apply_ar(ref, cm, am, tail(ks))
        else:
            return xa_be_leaf_rw_r5u64a_apply_ar(xa_be_leaf_rw_r5u64a_one_ar(ref, cm, d), cm, am, tail(ks))

def xa_be_leaf_rw_r5u64a_one_ar(ref, cm, d):
    kind = nth(0, d)
    hn = nth(2, d)
    jn = nth(3, d)
    jp = nth(4, d)
    dead = nth(5, d)
    a = nth(6, d)
    b = nth(7, d)
    ex = nth(8, d)
    hb = xa_be_leaf_rw_blk(ref, hn)
    if (hb is None):
        return ref
    elif (al_eq(kind, sym("sl-udiv")) or al_eq(kind, sym("sl-usub")) or al_eq(kind, sym("sl-sadd"))):
        return xa_be_leaf_rw_r5u64a_one_sl(ref, cm, kind, hn, jn, jp, a, b, ex, hb)
    elif al_eq(kind, sym("udiv")):
        bk = head(ex)
        need_g = tail(ex)
        ra = xa_be_leaf_rw_r5u64a_raw(ref, (hn + "_da"), a, (sym("raw") if (a in cm) else sym("uconst")))
        rb = xa_be_leaf_rw_r5u64a_raw(nth(0, ra), (hn + "_db"), b, (sym("raw") if al_eq(bk, sym("u")) else sym("fx")))
        if (not al_truthy(need_g)):
            fr = xa_be_leaf_rw_fresh(nth(0, rb), (hn + "_dv"))
            dn = head(fr)
            is_ = xa_append_fast(
                nth(2, ra),
                xa_append_fast(nth(2, rb), [xa_be_leaf_rw_mk(dn, "i64", "l.udiv", [nth(1, ra), nth(1, rb)])])
            )
            r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), is_),
                    xa_air_mk_term("jump", [[sym("blk-ref"), jn, [[sym("var"), dn]]]], None, None),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
            return xa_be_leaf_rw_log(xa_be_leaf_rw_rm_blks(r1, dead), [sym("r5u64add"), hn, dn, "l.udiv", sym("add")])
        else:
            fr = xa_be_leaf_rw_freshes(nth(0, rb), [(hn + "_dc"), (hn + "_dv"), (hn + "_dok"), (hn + "_dbl")], None)
            dc = nth(0, head(fr))
            dn = nth(1, head(fr))
            okn = nth(2, head(fr))
            bln = nth(3, head(fr))
            his = xa_append_fast(
                nth(2, ra),
                xa_append_fast(
                    nth(2, rb),
                    [
                        xa_be_leaf_rw_mk(
                            dc,
                            "b1",
                            ("l.ne" if al_eq(bk, sym("u")) else "l.gt"),
                            [nth(1, rb), [sym("imm-i"), 0]]
                        )
                    ]
                )
            )
            r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), his),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), dc], [sym("blk-ref"), okn, None], [sym("blk-ref"), bln, None]],
                        None,
                        None
                    ),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
            okb = xa_be_leaf_rb_mk(
                okn,
                None,
                [xa_be_leaf_rw_mk(dn, "i64", "l.udiv", [nth(1, ra), nth(1, rb)])],
                xa_air_mk_term("jump", [[sym("blk-ref"), jn, [[sym("var"), dn]]]], None, None),
                None
            )
            blb = xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), ["cold"])
            r2 = xa_be_leaf_rw_log(
                xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), [sym("r6ok"), okn]), okn, blb),
                [sym("r8"), bln]
            )
            return xa_be_leaf_rw_log(xa_be_leaf_rw_rm_blks(r2, dead), [sym("r5u64add"), okn, dn, "l.udiv", sym("add")])
    elif al_eq(kind, sym("usub")):
        ra = xa_be_leaf_rw_r5u64a_raw(ref, (hn + "_sa"), a, sym("fx"))
        fr = xa_be_leaf_rw_fresh(nth(0, ra), (hn + "_sb"))
        dn = head(fr)
        is_ = xa_append_fast(
            nth(2, ra),
            [xa_be_leaf_rw_mk(dn, "i64", "l.sub", [nth(1, ra), xa_be_leaf_rw_r5u64a_imm(ex)])]
        )
        r1 = xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                hn,
                xa_be_leaf_rb_params(hb),
                xa_append_fast(xa_be_leaf_rb_insts(hb), is_),
                xa_air_mk_term("jump", [[sym("blk-ref"), jn, [[sym("var"), dn]]]], None, None),
                xa_be_leaf_rb_attrs(hb)
            )
        )
        return xa_be_leaf_rw_rm_blks(r1, dead)
    elif al_eq(kind, sym("sadd")):
        fr = xa_be_leaf_rw_fresh(ref, (hn + "_ad"))
        dn = head(fr)
        is_ = [xa_be_leaf_rw_mk(dn, "i64", "l.add", [xa_be_leaf_rw_r5u64a_imm(ex), [sym("var"), a]])]
        r1 = xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                hn,
                xa_be_leaf_rb_params(hb),
                xa_append_fast(xa_be_leaf_rb_insts(hb), is_),
                xa_air_mk_term("jump", [[sym("blk-ref"), jn, [[sym("var"), dn]]]], None, None),
                xa_be_leaf_rb_attrs(hb)
            )
        )
        return xa_be_leaf_rw_rm_blks(r1, dead)
    elif al_eq(kind, sym("umul")):
        rb = xa_be_leaf_rw_r5u64a_raw(ref, (hn + "_mb"), b, sym("fx"))
        fr = xa_be_leaf_rw_freshes(
            nth(0, rb),
            [
                (hn + "_mh"),
                (hn + "_mc"),
                (hn + "_mg"),
                (hn + "_mp"),
                (hn + "_mok1"),
                (hn + "_mok"),
                (hn + "_mbl")
            ],
            None
        )
        mh = nth(0, head(fr))
        mc = nth(1, head(fr))
        mg = nth(2, head(fr))
        mp = nth(3, head(fr))
        ok1 = nth(4, head(fr))
        okn = nth(5, head(fr))
        bln = nth(6, head(fr))
        blb = xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), ["cold"])
        okb = xa_be_leaf_rb_mk(
            okn,
            None,
            [xa_be_leaf_rw_mk(mp, "i64", "l.mul", [[sym("var"), a], nth(1, rb)])],
            xa_air_mk_term("jump", [[sym("blk-ref"), jn, [[sym("var"), mp]]]], None, None),
            None
        )
        if al_eq(ex, sym("chk")):
            his = xa_append_fast(nth(2, rb), [xa_be_leaf_rw_mk(mg, "b1", "l.ge", [nth(1, rb), [sym("imm-i"), 0]])])
            r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), his),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), mg], [sym("blk-ref"), ok1, None], [sym("blk-ref"), bln, None]],
                        None,
                        None
                    ),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
            o1b = xa_be_leaf_rb_mk(
                ok1,
                None,
                [
                    xa_be_leaf_rw_mk(mh, "i64", "l.umulh", [[sym("var"), a], nth(1, rb)]),
                    xa_be_leaf_rw_mk(mc, "b1", "l.eq", [[sym("var"), mh], [sym("imm-i"), 0]])
                ],
                xa_air_mk_term(
                    "br",
                    [[sym("var"), mc], [sym("blk-ref"), okn, None], [sym("blk-ref"), bln, None]],
                    None,
                    None
                ),
                None
            )
            r2 = xa_be_leaf_rw_log(
                xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(
                    xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, o1b), [sym("r6ok"), ok1]), ok1, okb),
                    [sym("r6ok"), okn]
                ), okn, blb),
                [sym("r8"), bln]
            )
            return xa_be_leaf_rw_rm_blks(r2, dead)
        else:
            his = xa_append_fast(
                nth(2, rb),
                [
                    xa_be_leaf_rw_mk(mh, "i64", "l.umulh", [[sym("var"), a], nth(1, rb)]),
                    xa_be_leaf_rw_mk(mc, "b1", "l.eq", [[sym("var"), mh], [sym("imm-i"), 0]])
                ]
            )
            r1 = xa_be_leaf_rw_put_blk(
                tail(fr),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(xa_be_leaf_rb_insts(hb), his),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), mc], [sym("blk-ref"), okn, None], [sym("blk-ref"), bln, None]],
                        None,
                        None
                    ),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
            r2 = xa_be_leaf_rw_log(
                xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), [sym("r6ok"), okn]), okn, blb),
                [sym("r8"), bln]
            )
            return xa_be_leaf_rw_rm_blks(r2, dead)
    elif al_eq(kind, sym("ssub1")):
        fr = xa_be_leaf_rw_freshes(ref, [(hn + "_sd"), (hn + "_so"), (hn + "_sok"), (hn + "_sbl")], None)
        sd = nth(0, head(fr))
        so = nth(1, head(fr))
        okn = nth(2, head(fr))
        bln = nth(3, head(fr))
        oi = xa_air_mk_inst(
            [[sd, "i64"], [so, "b1"]],
            "l.sub.ovf",
            [[sym("var"), a], [sym("imm-i"), 1]],
            None,
            None,
            None
        )
        r1 = xa_be_leaf_rw_put_blk(
            tail(fr),
            xa_be_leaf_rb_mk(
                hn,
                xa_be_leaf_rb_params(hb),
                xa_append_fast(xa_be_leaf_rb_insts(hb), [oi]),
                xa_air_mk_term(
                    "br",
                    [[sym("var"), so], [sym("blk-ref"), bln, None], [sym("blk-ref"), okn, None]],
                    None,
                    None
                ),
                xa_be_leaf_rb_attrs(hb)
            )
        )
        okb = xa_be_leaf_rb_mk(
            okn,
            None,
            None,
            xa_air_mk_term("jump", [[sym("blk-ref"), jn, [[sym("var"), sd]]]], None, None),
            None
        )
        blb = xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), ["cold"])
        r2 = xa_be_leaf_rw_log(
            xa_be_leaf_rw_add_blk(xa_be_leaf_rw_log(xa_be_leaf_rw_add_blk(r1, hn, okb), [sym("r6ok"), okn]), okn, blb),
            [sym("r8"), bln]
        )
        return xa_be_leaf_rw_rm_blks(r2, dead)
    else:
        return ref

# Rewrite one straight-line (post-R1bt) `call.rt` (`sl-udiv`/`sl-usub`/`sl-sadd`) in its current defining block,
# replacing `call-inst` in place (or splitting the block with an `R9g`-logged W2 nonzero bail guard for `sl-udiv`).
def xa_be_leaf_rw_r5u64a_one_sl(ref, cm, kind, _hn, call_i, jp, a, b, ex, _hb):
    df = xa_be_leaf_rw_def(ref, jp)
    hn = (head(df) if (al_truthy(df) and (not al_eq(tail(df), sym("param")))) else None)
    hb = (xa_be_leaf_rw_blk(ref, hn) if al_truthy(hn) else None)
    sp = (xa_be_leaf_rw_r9g_split(xa_be_leaf_rb_insts(hb), call_i, None) if al_truthy(hb) else None)
    if (sp is None):
        return ref
    else:
        pre = head(sp)
        post = tail(tail(sp))
        if al_eq(kind, sym("sl-usub")):
            r0 = xa_be_leaf_rw_log(ref, [sym("r5u64a"), hn, jp, "call.rt"])
            ra = xa_be_leaf_rw_r5u64a_raw(r0, (hn + "_sa"), a, sym("fx"))
            ni = xa_be_leaf_rw_mk(jp, "i64", "l.sub", [nth(1, ra), xa_be_leaf_rw_r5u64a_imm(ex)])
            return xa_be_leaf_rw_put_blk(
                nth(0, ra),
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(pre, xa_append_fast(nth(2, ra), cons(ni, post))),
                    xa_be_leaf_rb_term(hb),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
        elif al_eq(kind, sym("sl-sadd")):
            r0 = xa_be_leaf_rw_log(ref, [sym("r5u64a"), hn, jp, "call.rt"])
            ni = xa_be_leaf_rw_mk(jp, "i64", "l.add", [xa_be_leaf_rw_r5u64a_imm(ex), [sym("var"), a]])
            return xa_be_leaf_rw_put_blk(
                r0,
                xa_be_leaf_rb_mk(
                    hn,
                    xa_be_leaf_rb_params(hb),
                    xa_append_fast(pre, cons(ni, post)),
                    xa_be_leaf_rb_term(hb),
                    xa_be_leaf_rb_attrs(hb)
                )
            )
        elif al_eq(kind, sym("sl-udiv")):
            bk = head(ex)
            need_g = tail(ex)
            ra = xa_be_leaf_rw_r5u64a_raw(ref, (hn + "_da"), a, (sym("raw") if (a in cm) else sym("uconst")))
            rb = xa_be_leaf_rw_r5u64a_raw(nth(0, ra), (hn + "_db"), b, (sym("raw") if al_eq(bk, sym("u")) else sym("fx")))
            ni = xa_be_leaf_rw_mk(jp, "i64", "l.udiv", [nth(1, ra), nth(1, rb)])
            if (not al_truthy(need_g)):
                return xa_be_leaf_rw_log(
                    xa_be_leaf_rw_log(
                        xa_be_leaf_rw_put_blk(
                            nth(0, rb),
                            xa_be_leaf_rb_mk(
                                hn,
                                xa_be_leaf_rb_params(hb),
                                xa_append_fast(pre, xa_append_fast(nth(2, ra), xa_append_fast(nth(2, rb), cons(ni, post)))),
                                xa_be_leaf_rb_term(hb),
                                xa_be_leaf_rb_attrs(hb)
                            )
                        ),
                        [sym("r5u64a"), hn, jp, "call.rt"]
                    ),
                    [sym("r5u64add"), hn, jp, "l.udiv", sym("add")]
                )
            else:
                fr = xa_be_leaf_rw_freshes(nth(0, rb), [(hn + "_dc"), (hn + "_dok"), (hn + "_dbl")], None)
                dc = nth(0, head(fr))
                okn = nth(1, head(fr))
                bln = nth(2, head(fr))
                his = xa_append_fast(
                    pre,
                    xa_append_fast(
                        nth(2, ra),
                        xa_append_fast(
                            nth(2, rb),
                            [
                                xa_be_leaf_rw_mk(
                                    dc,
                                    "b1",
                                    ("l.ne" if al_eq(bk, sym("u")) else "l.gt"),
                                    [nth(1, rb), [sym("imm-i"), 0]]
                                )
                            ]
                        )
                    )
                )
                r1 = xa_be_leaf_rw_put_blk(
                    tail(fr),
                    xa_be_leaf_rb_mk(
                        hn,
                        xa_be_leaf_rb_params(hb),
                        his,
                        xa_air_mk_term(
                            "br",
                            [[sym("var"), dc], [sym("blk-ref"), okn, None], [sym("blk-ref"), bln, None]],
                            None,
                            None
                        ),
                        xa_be_leaf_rb_attrs(hb)
                    )
                )
                okb = xa_be_leaf_rb_mk(okn, None, cons(ni, post), xa_be_leaf_rb_term(hb), None)
                blb = xa_be_leaf_rb_mk(bln, None, None, xa_be_leaf_rw_bail_term(), ["cold"])
                r2 = xa_be_leaf_rw_log(
                    xa_be_leaf_rw_add_blk(xa_be_leaf_rw_add_blk(r1, hn, okb), okn, blb),
                    [sym("r9g"), hn, okn, bln, jp]
                )
                return xa_be_leaf_rw_log(
                    xa_be_leaf_rw_log(r2, [sym("r5u64a"), okn, jp, "call.rt"]),
                    [sym("r5u64add"), okn, jp, "l.udiv", sym("add")]
                )
        else:
            return ref

# Rewrite static BigInt edge arguments targeting `cm` params to `(imm-i word64)` and retype all `cm` params to `i64`.
def xa_be_leaf_rw_r5u64a_edges(ref, cm, ns):
    if (ns is None):
        return ref
    else:
        bn = head(ns)
        tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn))
        ntm = xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_rw_r5u64a_eops(ref, cm, xa_air_term_args(tm), None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
        return xa_be_leaf_rw_r5u64a_edges(xa_be_leaf_rw_set_term(ref, bn, ntm), cm, tail(ns))

def xa_be_leaf_rw_r5u64a_eops(ref, cm, os, acc):
    if (os is None):
        return reverse(acc)
    elif (pairp(head(os)) and al_eq(head(head(os)), sym("blk-ref"))):
        b = xa_be_leaf_rw_blk(ref, nth(1, head(os)))
        return xa_be_leaf_rw_r5u64a_eops(ref, cm, tail(os), cons(
            [
                sym("blk-ref"),
                nth(1, head(os)),
                xa_be_leaf_rw_r5u64a_eargs(ref, cm, nth(2, head(os)), xa_be_leaf_rb_params(b), None)
            ],
            acc
        ))
    else:
        return xa_be_leaf_rw_r5u64a_eops(ref, cm, tail(os), cons(head(os), acc))

def xa_be_leaf_rw_r5u64a_eargs(ref, cm, as_, ps, acc):
    if ((as_ is None) or (ps is None)):
        return reverse(acc)
    else:
        a = head(as_)
        pn = xa_air_v_param_name(head(ps))
        vn = (xa_be_leaf_rw_vname(a) if (pn in cm) else None)
        bv = (xa_be_leaf_rw_r5u64a_big(ref, vn) if (al_truthy(vn) and (not (vn in cm))) else None)
        return xa_be_leaf_rw_r5u64a_eargs(ref, cm, tail(as_), tail(ps), cons((xa_be_leaf_rw_r5u64a_imm(bv) if al_truthy(bv) else a), acc))

def xa_be_leaf_rw_r5u64a_retype(ref, ks):
    if (ks is None):
        return ref
    else:
        d = xa_be_leaf_rw_def(ref, head(ks))
        return xa_be_leaf_rw_r5u64a_retype((
            xa_be_leaf_rw_retype_param(ref, head(ks), "i64")
            if (al_truthy(d) and al_eq(tail(d), sym("param")))
            else ref
        ), tail(ks))

# Fold exempt `int` guards on every `v` in `ks`.
def xa_be_leaf_rw_r5u64a_guards(ref, ks):
    if (ks is None):
        return ref
    else:
        ws = xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(ref, head(ks)), None)
        gs = xa_be_leaf_rw_r5u64_guards(ref, ws, None)
        return xa_be_leaf_rw_r5u64a_guards(xa_be_leaf_rw_fold_guards(ref, gs), tail(ks))

# Sweep dead `l.val.bits` -> `l.or` -> `l.and` -> `l.eq` tag tests left behind by rewritten diamonds for `ks`.
def xa_be_leaf_rw_r5u64a_sweep(ref, ks):
    ws = xa_be_leaf_rw_r5u64a_all_words(ref, ks, None)
    ors = xa_be_leaf_rw_r5u64a_op_uses(ref, ws, "l.or", None)
    ands = xa_be_leaf_rw_r5u64a_op_uses(ref, xa_append_fast(ors, ws), "l.and", None)
    eqs = xa_be_leaf_rw_r5u64a_op_uses(ref, ands, "l.eq", None)
    return xa_be_leaf_rw_sweep(ref, xa_append_fast(eqs, xa_append_fast(ands, xa_append_fast(ors, ws))))

def xa_be_leaf_rw_r5u64a_all_words(ref, ks, acc):
    if (ks is None):
        return acc
    else:
        return xa_be_leaf_rw_r5u64a_all_words(ref, tail(ks), xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(ref, head(ks)), acc))

def xa_be_leaf_rw_r5u64a_op_uses(ref, vs, op, acc):
    if (vs is None):
        return acc
    else:
        return xa_be_leaf_rw_r5u64a_op_uses(ref, tail(vs), op, xa_be_leaf_rw_r5u64a_ou_ss(xa_be_leaf_rw_sites(ref, head(vs)), op, acc))

def xa_be_leaf_rw_r5u64a_ou_ss(ss, op, acc):
    if (ss is None):
        return acc
    elif (al_eq(nth(1, head(ss)), sym("inst")) and al_equal(xa_be_leaf_rw_op(nth(2, head(ss))), op)):
        d = xa_be_leaf_rw_d0(nth(2, head(ss)))
        return xa_be_leaf_rw_r5u64a_ou_ss(tail(ss), op, (acc if al_truthy(member(d, acc)) else cons(d, acc)))
    else:
        return xa_be_leaf_rw_r5u64a_ou_ss(tail(ss), op, acc)

# True when every `(trap "leaf_bail")` block of `ref` satisfies `touched-effect[bn] == false`.
def xa_be_leaf_rw_r5u64a_bails_ok_p(ref):
    rt = xa_be_leaf_rw_touched_res(xa_be_leaf_rw_dirty(ref))
    r1 = head(rt)
    tch = tail(rt)
    return xa_be_leaf_rw_r5u64a_bo_ns(r1, r1.get("order"), tch)

def xa_be_leaf_rw_r5u64a_bo_ns(ref, ns, tch):
    if (ns is None):
        return True
    elif (al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(ns))))) and
        (head(ns) in tch)):
        return None
    else:
        return xa_be_leaf_rw_r5u64a_bo_ns(ref, tail(ns), tch)

# (R5u64a) Closed-network 64-bit unsigned (`u64`) and signed-bias (`i64`) arithmetic/comparison unboxing: lowers
# `rt_div2`/`rt_sub2`/`rt_mul2`/`rt_add2`/`rt_b_*` diamonds over static 64-bit BigInt constants and fixnums directly
# to native `l.udiv`/`l.sub`/`l.umulh`+`l.mul`/`l.add`/`l.sub.ovf`/`l.u*`/`l.*` with zero heap allocation.
def xa_be_leaf_rw_r5u64a(ref):
    if al_num_eq(al_len(ref.get("bigs")), 0):
        return sym("fail")
    else:
        ra = xa_be_leaf_rw_an(ref)
        ref1 = head(ra)
        an = tail(ra)
        if al_eq(an, sym("fail")):
            return sym("fail")
        else:
            rt = xa_be_leaf_rw_touched_res(ref1)
            ref2 = head(rt)
            tch = tail(rt)
            gr = xa_be_leaf_rw_r5u64a_grow(ref2, an, tch, {}, {})
            pr = (
                None
                if al_num_eq(al_len(head(gr)), 0)
                else xa_be_leaf_rw_r5u64a_prune(ref2, an, tch, head(gr), tail(gr))
            )
            cm = (nth(0, pr) if al_truthy(pr) else {})
            am = (nth(1, pr) if al_truthy(pr) else {})
            cmps = (nth(2, pr) if al_truthy(pr) else None)
            if al_num_eq(al_len(cm), 0):
                return sym("fail")
            else:
                ks = map_keys(cm)
                r1 = xa_be_leaf_rw_r5u64a_guards(ref2, ks)
                r2 = xa_be_leaf_rw_r5u64a_apply_cmps(r1, cm, cmps)
                r3 = xa_be_leaf_rw_r5u64a_apply_ar(r2, cm, am, ks)
                r4 = xa_be_leaf_rw_r5u64a_edges(r3, cm, r3.get("order"))
                r5 = xa_be_leaf_rw_r5u64a_retype(r4, ks)
                r6 = xa_be_leaf_rw_r5u64a_sweep(r5, ks)
                if ((not al_truthy(xa_be_leaf_rw_closure_empty_p(r6, ks))) or
                    ((not al_truthy(xa_be_leaf_rw_r5u64a_bails_ok_p(r6))) and
                        al_truthy(xa_be_leaf_ub_has_mem_op_p(r6, r6.get("order"))))):
                    return sym("fail")
                else:
                    return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r6, [sym("r5u64a"), ks]))

# Use closure of a `raw-ptr56` carrier set P: each q in P is read only by single-operand `(l.val.bits q)` words and by
# edge arguments into P. Returns the word sites `(bn . ins)` or 'fail.
def xa_be_leaf_rw_ptr_closure(ref, pset, qs, acc):
    if (qs is None):
        return acc
    else:
        r = xa_be_leaf_rw_ptr_q(ref, pset, head(qs), xa_be_leaf_rw_sites(ref, head(qs)), acc)
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_rw_ptr_closure(ref, pset, tail(qs), r)

def xa_be_leaf_rw_ptr_q(ref, pset, q, ss, acc):
    if (ss is None):
        return acc
    else:
        s = head(ss)
        ins = nth(2, s)
        if al_truthy(xa_be_leaf_rw_edge_site_p(ref, s, q, pset)):
            return xa_be_leaf_rw_ptr_q(ref, pset, q, tail(ss), acc)
        elif (al_eq(nth(1, s), sym("inst")) and
            al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") and
            al_num_eq(xa_list_len(xa_air_inst_args(ins)), 1) and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), q)) and
            al_equal(xa_be_leaf_rw_dty(ins), "i64")):
            return xa_be_leaf_rw_ptr_q(ref, pset, q, tail(ss), cons(cons(nth(0, s), ins), acc))
        else:
            return sym("fail")

# Rewrite every word `(= (w i64) (l.val.bits q))` of ws to the bit-identical `(= (w i64) (l.shl q (i 3)))`.
def xa_be_leaf_rw_ptr_words(ref, ws):
    if (ws is None):
        return ref
    else:
        bn = head(head(ws))
        ins = tail(head(ws))
        ni = xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "l.shl",
            [xa_be_leaf_rw_arg(ins, 0), [sym("imm-i"), 3]],
            None,
            xa_air_inst_src(ins),
            None
        )
        return xa_be_leaf_rw_ptr_words(xa_be_leaf_rw_repl_inst(ref, bn, ins, ni), tail(ws))

# True when every name of qs is a block or function parameter of type `val`.
def xa_be_leaf_rw_val_params_p(ref, qs):
    if (qs is None):
        return True
    elif al_truthy((
        lambda d:
            (
                lambda b:
                    (
                        lambda p:
                            (al_equal(str(xa_air_v_param_type(p)), "val") if al_truthy(p) else None)
                    )((xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(b), head(qs)) if al_truthy(b) else None))
            )((xa_be_leaf_rw_blk(ref, head(d)) if (pairp(d) and al_eq(tail(d), sym("param"))) else None))
    )(xa_be_leaf_rw_def(ref, head(qs)))):
        return xa_be_leaf_rw_val_params_p(ref, tail(qs))
    else:
        return None

# Profitability filter of R11p, part 1: some word of ws is untagged for an address, i.e. read by `(l.shr w (i 3))`
# or `(l.sar w (i 3))`.
def xa_be_leaf_rw_ptr_deref_p(ref, ws):
    if (ws is None):
        return None
    elif al_truthy(xa_be_leaf_rw_untag3_p(xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(tail(head(ws)))))):
        return True
    else:
        return xa_be_leaf_rw_ptr_deref_p(ref, tail(ws))

def xa_be_leaf_rw_untag3_p(ss):
    if (ss is None):
        return None
    elif al_truthy((
        lambda i:
            (
                (
                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 3)
                    if (al_equal(xa_be_leaf_rw_op(i), "l.shr") or al_equal(xa_be_leaf_rw_op(i), "l.sar"))
                    else None
                )
                if al_eq(nth(1, head(ss)), sym("inst"))
                else None
            )
    )(nth(2, head(ss)))):
        return True
    else:
        return xa_be_leaf_rw_untag3_p(tail(ss))

# Profitability filter of R11p, part 2: every read of every word of ws is a right shift by 3 or a compare with an
# immediate, which R12 cancels or descales (an unused pointer has no words and qualifies). A pointer used only in
# tagged arithmetic fails both parts and keeps its tagged carrier and its exact code.
def xa_be_leaf_rw_ptr_free_p(ref, ws):
    if (ws is None):
        return True
    elif al_truthy(xa_be_leaf_rw_ptr_free_ss(xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(tail(head(ws)))))):
        return xa_be_leaf_rw_ptr_free_p(ref, tail(ws))
    else:
        return None

def xa_be_leaf_rw_ptr_free_ss(ss):
    if (ss is None):
        return True
    elif al_truthy((
        lambda i:
            (
                al_or(
                    (
                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), 3)
                        if (al_equal(xa_be_leaf_rw_op(i), "l.shr") or al_equal(xa_be_leaf_rw_op(i), "l.sar"))
                        else None
                    ),
                    lambda: (
                        al_or(
                            xa_be_leaf_rw_imm_s(xa_be_leaf_rw_arg(i, 0)),
                            lambda: xa_be_leaf_rw_imm_s(xa_be_leaf_rw_arg(i, 1))
                        )
                        if al_truthy(xa_be_leaf_iv_cmp_op_p(xa_be_leaf_rw_op(i)))
                        else None
                    )
                )
                if al_eq(nth(1, head(ss)), sym("inst"))
                else None
            )
    )(nth(2, head(ss)))):
        return xa_be_leaf_rw_ptr_free_ss(tail(ss))
    else:
        return None

# (R11p) `raw-ptr56` carrier transaction for a C `c-ptr` parameter pn (tag `tagged-56-ptr`): the `c-sym` entry keeps
# its `x >> 56 == 0` check but passes x raw instead of `x << 3`. Every read of the tagged word `(l.val.bits q)` (q the
# parameter or a pass-through parameter carrying it) becomes `(l.shl q (i 3))`, the same 64-bit value, and the
# carriers are retyped to `i64`. Any other read of the old `val` (call, store, `ret`, refinement), or failing both
# profitability filters, fails the transaction.
def xa_be_leaf_rw_r11_ptr(ref, pn):
    tg = ref.get("tags").get(pn)
    pset = (
        xa_be_leaf_rw_pass_closure(ref, [pn])
        if (al_equal(tg, "tagged-56-ptr") and al_truthy(xa_be_leaf_rw_entry_pass_p(ref, pn)))
        else None
    )
    ws = (
        xa_be_leaf_rw_ptr_closure(ref, pset, pset, None)
        if (al_truthy(pset) and al_truthy(xa_be_leaf_rw_val_params_p(ref, pset)))
        else sym("fail")
    )
    if (al_eq(ws, sym("fail")) or
        (not (al_truthy(xa_be_leaf_rw_ptr_deref_p(ref, ws)) or al_truthy(xa_be_leaf_rw_ptr_free_p(ref, ws))))):
        return sym("fail")
    else:
        r1 = xa_be_leaf_rw_retype_all(xa_be_leaf_rw_ptr_words(ref, ws), pset, "i64")
        if (not al_truthy(xa_be_leaf_rw_closure_empty_p(r1, pset))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    map_put(r1, "tags", map_put(r1.get("tags"), pn, "raw-ptr56")),
                    [sym("r11"), pn, "raw-ptr56"]
                )
            )

# `(x . a)` when w is defined by `(op x (i a))` with exactly two operands, an `i64` destination, an `i64` variable x,
# and `1 <= a <= amax`, else nil (a narrow shift wraps at its own width, so it never matches).
def xa_be_leaf_rw_shift_src(ref, w, op, amax):
    i = xa_be_leaf_rw_dop(ref, w, op)
    k = (xa_be_leaf_rw_arg(i, 1) if al_truthy(i) else None)
    x = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 0)) if al_truthy(i) else None)
    if (al_truthy(x) and
        al_num_eq(xa_list_len(xa_air_inst_args(i)), 2) and
        al_equal(xa_be_leaf_rw_dty(i), "i64") and
        al_equal(xa_be_leaf_rw_ty(ref, x), "i64") and
        pairp(k) and
        al_eq(head(k), sym("imm-i")) and
        numberp(nth(1, k)) and
        (nth(1, k) >= 1) and
        (nth(1, k) <= amax)):
        return cons(x, nth(1, k))
    else:
        return None

# `(x . a)` for an `i64` word `(l.shl x (i a))`, `1 <= a <= 62`, else nil.
def xa_be_leaf_rw_shl_src(ref, w):
    return xa_be_leaf_rw_shift_src(ref, w, "l.shl", 62)

# `(x . a)` for an `i64` word `(l.sar x (i a))`, `1 <= a <= 3`, else nil.
def xa_be_leaf_rw_sar_src(ref, w):
    return xa_be_leaf_rw_shift_src(ref, w, "l.sar", 3)

# Signed 64-bit machine word of operand o when it is an `(imm-i k)` (k reduced mod 2^64 first, Sol R4-1), else nil.
def xa_be_leaf_rw_imm_s(o):
    if (pairp(o) and al_eq(head(o), sym("imm-i")) and numberp(nth(1, o))):
        return head(xa_be_leaf_iv_word(nth(1, o)))
    else:
        return None

# Shift amount of operand o when it is `(imm-i b)` with `1 <= b <= 63`, else nil.
def xa_be_leaf_rw_shamt(o):
    if (pairp(o) and
        al_eq(head(o), sym("imm-i")) and
        numberp(nth(1, o)) and
        (nth(1, o) >= 1) and
        (nth(1, o) <= 63)):
        return nth(1, o)
    else:
        return None

# True when the signed view of x at block bn lies in [lo, hi].
def xa_be_leaf_rw_src_in_p(an, bn, x, lo, hi):
    v = xa_be_leaf_rw_av(an, bn, [sym("var"), x])
    return (
        al_bool((not al_eq(v, sym("bot")))) and
        (al_bool((xa_be_leaf_iv_lo(v) >= lo)) and al_bool((xa_be_leaf_iv_hi(v) <= hi)))
    )

# Descaled compare operand of o for R12 at shift a: `(src . (var x))` for a word `(l.shl x (i a))` with x in
# `[lo, 2^(63-a) - 1]` at bn; for an immediate, its signed 64-bit word s (and `s >= 0` for an unsigned compare, lo = 0,
# where the unsigned word then equals s) divided by 2^a under rounding rd: 'exact (s must be a multiple), 'floor or
# 'ceil, giving `(imm . (imm-i k'))`; else nil.
def xa_be_leaf_rw_r12_opnd(ref, an, bn, o, a, lo, rd):
    xs = xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(o))
    m = xa_be_leaf_iv_pow2(a)
    sw = xa_be_leaf_rw_imm_s(o)
    if (al_truthy(xs) and
        al_num_eq(tail(xs), a) and
        al_truthy(xa_be_leaf_rw_src_in_p(an, bn, head(xs), lo, (xa_be_leaf_iv_pow2(al_wrap((63 - a))) - 1)))):
        return cons(sym("src"), [sym("var"), head(xs)])
    elif ((sw is None) or ((lo >= 0) and (sw < 0))):
        return None
    elif al_eq(rd, sym("floor")):
        return cons(sym("imm"), [sym("imm-i"), xa_be_leaf_iv_fdiv(sw, m)])
    elif al_eq(rd, sym("ceil")):
        return cons(sym("imm"), [sym("imm-i"), (0 - xa_be_leaf_iv_fdiv((0 - sw), m))])
    elif al_num_eq((sw % m), 0):
        return cons(sym("imm"), [sym("imm-i"), al_div(sw, m)])
    else:
        return None

# Rounding of an immediate compared against a shift word x * 2^a under compare op, with the immediate on the right
# (`x*2^a op k`) when right-p, else on the left (`k op x*2^a`): `x*2^a < k` iff `x < ceil(k/2^a)`, `x*2^a <= k` iff
# `x <= floor(k/2^a)`, and symmetrically; equality needs an exact multiple.
def xa_be_leaf_rw_r12_round(op, right_p):
    if (al_equal(op, "l.eq") or al_equal(op, "l.ne")):
        return sym("exact")
    elif al_truthy(xa_be_x64_leaf_in_p(op, ["l.lt", "l.ult", "l.ge", "l.uge"])):
        if al_truthy(right_p):
            return sym("ceil")
        else:
            return sym("floor")
    else:
        if al_truthy(right_p):
            return sym("floor")
        else:
            return sym("ceil")

# True when every variable operand of os has AIR type `i64`.
def xa_be_leaf_rw_i64_opnds_p(ref, os):
    if (os is None):
        return True
    elif (al_truthy(xa_be_leaf_rw_vname(head(os))) and
        (not al_equal(xa_be_leaf_rw_ty(ref, xa_be_leaf_rw_vname(head(os))), "i64"))):
        return None
    else:
        return xa_be_leaf_rw_i64_opnds_p(ref, tail(os))

# Shift a of the first shift-word operand of a compare, or nil.
def xa_be_leaf_rw_r12_cmp_a(ref, os):
    if (os is None):
        return None
    elif al_truthy(xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(head(os)))):
        return tail(xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(head(os))))
    else:
        return xa_be_leaf_rw_r12_cmp_a(ref, tail(os))

# R12's in-place rewrites (shift cancellation and compare descale) keep the cached interval analysis: each preserves
# the value of every surviving SSA name (and the truth of every rewritten compare) and creates no name, so the
# analysis of the earlier program stays a sound over-approximation of the new one. The base R12 distribution creates a
# name and dirties the analysis; the R12g distribution keeps it (the rewritten name keeps its value, and its fresh names
# read as top) until the explicit `R12w` refresh steps that open each R12g pass and close the R12g fixpoint.
# `xa-be-leaf-rw-fresh` never hands out a name the cached analysis still knows (a name deleted since the last analysis
# keeps its old interval there). Search and replay both reuse the analysis computed at the last dirtying step, so they
# decide identically.
def xa_be_leaf_rw_keep_an(ref):
    return ref

# Replace nm's defining instruction ins (in bn) by `(= (nm i64) (op (var x) (i k)))`, or by x itself when k is 0.
def xa_be_leaf_rw_r12_set(ref, bn, ins, nm, op, x, k):
    return xa_be_leaf_rw_keep_an((
        xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, nm, [sym("var"), x]), nm, sym("r12"))
        if al_num_eq(k, 0)
        else xa_be_leaf_rw_log(
            xa_be_leaf_rw_repl_inst(
                ref,
                bn,
                ins,
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    [[sym("var"), x], [sym("imm-i"), k]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            ),
            [sym("r12"), bn, nm]
        )
    ))

# Shift-distribution operand of o at shift a for R12: `(var x)` for a single-use word `(l.shl x (i a))`, `(i k/2^a)`
# for an immediate multiple of 2^a, else nil.
def xa_be_leaf_rw_r12_dopnd(ref, o, a):
    xs = xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(o))
    if (al_truthy(xs) and
        al_num_eq(tail(xs), a) and
        al_num_eq(xa_be_leaf_rw_nuses(ref, xa_be_leaf_rw_vname(o)), 1)):
        return [sym("var"), head(xs)]
    elif (al_truthy(xa_be_leaf_rw_imm_s(o)) and
        al_num_eq((xa_be_leaf_rw_imm_s(o) % xa_be_leaf_iv_pow2(a)), 0)):
        return [sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(o), xa_be_leaf_iv_pow2(a))]
    else:
        return None

# True when every read of nm is an instruction `(l.sar nm (i a))` or `(l.shr nm (i a))`, or (g) an `i64` `l.add`,
# `l.sub`, `l.and`, `l.or` or `l.xor` (a distribution candidate itself, so a scaled chain unwinds bottom-up).
def xa_be_leaf_rw_sar_a_uses_p(ss, nm, a, g):
    if (ss is None):
        return True
    elif al_truthy((
        lambda i:
            (
                al_or(
                    (
                        (
                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i, 1), a)
                            if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i, 0), nm))
                            else None
                        )
                        if (al_equal(xa_be_leaf_rw_op(i), "l.sar") or al_equal(xa_be_leaf_rw_op(i), "l.shr"))
                        else None
                    ),
                    lambda: (
                        (
                            al_equal(xa_be_leaf_rw_dty(i), "i64")
                            if al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(i), ["l.add", "l.sub", "l.and", "l.or", "l.xor"]))
                            else None
                        )
                        if al_truthy(g)
                        else None
                    )
                )
                if al_eq(nth(1, head(ss)), sym("inst"))
                else None
            )
    )(nth(2, head(ss)))):
        return xa_be_leaf_rw_sar_a_uses_p(tail(ss), nm, a, g)
    else:
        return None

# Folded right shift of y by a for the R12 mask arm: `(l.sar x (i k+a))` when y is `(l.sar x (i k))`, `(l.shr x (i k+a))`
# when y is `(l.shr x (i k))` with `k >= 1` (both exact: shifts by k then a compose, a sar past 63 is a sar by 63),
# as `(op x k')`, else nil. The shifts are matched by `xa-be-leaf-rw-shift-src` (two operands, `i64` only).
def xa_be_leaf_rw_r12_yfold(ref, o, a):
    y = xa_be_leaf_rw_vname(o)
    si = (xa_be_leaf_rw_shift_src(ref, y, "l.sar", 63) if al_truthy(y) else None)
    hi = (xa_be_leaf_rw_shift_src(ref, y, "l.shr", 63) if (al_truthy(y) and (si is None)) else None)
    if al_truthy(si):
        return ["l.sar", head(si), xa_be_leaf_iv_min(63, al_wrap((tail(si) + a)))]
    elif (al_truthy(hi) and (al_wrap((tail(hi) + a)) <= 63)):
        return ["l.shr", head(hi), al_wrap((tail(hi) + a))]
    else:
        return None

# Mask immediate m = s / 2^a of operand o for the R12 mask arm: its signed word s is a multiple of 2^a with
# `0 <= s / 2^a < 2^(64-a)` (no bit at or above 64 - a, so the sign bits a right shift brings in are masked off), else nil.
def xa_be_leaf_rw_r12_mask(o, a):
    sw = xa_be_leaf_rw_imm_s(o)
    if (al_truthy(sw) and
        (sw >= 0) and
        al_num_eq((sw % xa_be_leaf_iv_pow2(a)), 0) and
        (al_div(sw, xa_be_leaf_iv_pow2(a)) < xa_be_leaf_iv_pow2(al_wrap((64 - a))))):
        return al_div(sw, xa_be_leaf_iv_pow2(a))
    else:
        return None

# (R12, distribution) `(op w0 w1)`, op one of `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`, over single-use shift words
# `(l.shl x (i a))` and immediate multiples of 2^a, becomes `t = (op x0 x1)` then `(l.shl t (i a))`: every op commutes
# with a left shift modulo 2^64. Mask arm: `(l.and y (i m * 2^a))` with y a right shift folded as above and
# `0 <= m < 2^(64-a)` becomes `t = (l.and (y >> a) m)`, `(l.shl t (i a))` (a defaults to 3 when no shift word is
# present). Applied only when every read of the result is a right shift by a or another distribution candidate.
def xa_be_leaf_rw_r12_dist(ref, bn, ins, nm, op, g):
    as_ = xa_air_inst_args(ins)
    a0 = xa_be_leaf_rw_r12_cmp_a(ref, as_)
    a = (a0 if al_truthy(a0) else (3 if (al_equal(op, "l.and") and
        (al_truthy(xa_be_leaf_rw_r12_mask(nth(0, as_), 3)) or
            al_truthy(xa_be_leaf_rw_r12_mask(nth(1, as_), 3)))) else None))
    p = (xa_be_leaf_rw_r12_dopnd(ref, nth(0, as_), a) if al_truthy(a) else None)
    q = (xa_be_leaf_rw_r12_dopnd(ref, nth(1, as_), a) if al_truthy(a) else None)
    fy = (None if ((a is None) or (not al_truthy(g)) or (not al_equal(op, "l.and"))) else (cons(0, xa_be_leaf_rw_r12_yfold(ref, nth(0, as_), a)) if ((p is None) and
        pairp(q) and
        al_eq(head(q), sym("imm-i")) and
        al_truthy(xa_be_leaf_rw_r12_mask(nth(1, as_), a))) else (cons(1, xa_be_leaf_rw_r12_yfold(ref, nth(1, as_), a)) if ((q is None) and
        pairp(p) and
        al_eq(head(p), sym("imm-i")) and
        al_truthy(xa_be_leaf_rw_r12_mask(nth(0, as_), a))) else None)))
    ss = xa_be_leaf_rw_sites(ref, nm)
    if ((a is None) or (not pairp(ss)) or (not al_truthy(xa_be_leaf_rw_sar_a_uses_p(ss, nm, a, g)))):
        return sym("fail")
    elif (al_truthy(p) and al_truthy(q) and (al_eq(head(p), sym("var")) or al_eq(head(q), sym("var")))):
        return xa_be_leaf_rw_r12_dist_emit(ref, bn, ins, nm, op, a, p, q, None, g)
    elif (al_truthy(fy) and al_truthy(tail(fy))):
        return xa_be_leaf_rw_r12_dist_mask(ref, bn, ins, nm, a, head(fy), tail(fy), (q if al_num_eq(head(fy), 0) else p))
    else:
        return sym("fail")

# Emit `[pre...] t = (op p q)`, `nm = (l.shl t (i a))` in place of ins. R12 dirties the analysis; R12g keeps it (nm keeps
# its value, and the fresh names, never known to the cached analysis, read as top until the explicit R12w refresh
# that starts the next R12g pass).
def xa_be_leaf_rw_r12_dist_emit(ref, bn, ins, nm, op, a, p, q, pre, g):
    fr = xa_be_leaf_rw_fresh(ref, (nm + "_r12t"))
    tn = head(fr)
    r1 = xa_be_leaf_rw_log(
        xa_be_leaf_rw_repl_inst_many(
            tail(fr),
            bn,
            ins,
            xa_append_fast(
                pre,
                [
                    xa_be_leaf_rw_mk(tn, "i64", op, [p, q]),
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "l.shl",
                        [[sym("var"), tn], [sym("imm-i"), a]],
                        None,
                        xa_air_inst_src(ins),
                        None
                    )
                ]
            )
        ),
        [sym("r12"), bn, nm]
    )
    if al_truthy(g):
        return xa_be_leaf_rw_keep_an(r1)
    else:
        return xa_be_leaf_rw_dirty(r1)

# Mask arm: `y' = (op x k)` (the folded right shift), then `t = (l.and y' m)` in the original operand order.
def xa_be_leaf_rw_r12_dist_mask(ref, bn, ins, nm, a, side, fold, m):
    fr = xa_be_leaf_rw_fresh(ref, (nm + "_r12y"))
    yn = head(fr)
    yi = xa_be_leaf_rw_mk(
        yn,
        "i64",
        nth(0, fold),
        [[sym("var"), nth(1, fold)], [sym("imm-i"), nth(2, fold)]]
    )
    if al_num_eq(side, 0):
        return xa_be_leaf_rw_r12_dist_emit(tail(fr), bn, ins, nm, "l.and", a, [sym("var"), yn], m, [yi], True)
    else:
        return xa_be_leaf_rw_r12_dist_emit(tail(fr), bn, ins, nm, "l.and", a, m, [sym("var"), yn], [yi], True)

# (R12) Exact shift-pair cancellation on `i64` words (Tier-1 untagging). With `w = (l.shl x (i a))`:
# `(l.sar w (i b))` for x in `[-2^(63-a), 2^(63-a) - 1]`, or `(l.shr w (i b))` for x in `[0, 2^(63-a) - 1]`, never
# drops a bit of x, so it equals `x` (a = b), `(l.shl x (i a-b))` (a > b), or `(op x (i b-a))` (a < b). With
# `w = (l.sar x (i a))`, `a <= 3`, and x proven `Z` (low 3 bits zero), `(l.shl w (i b))` equals `x`, `(l.shl x (i b-a))`,
# or `(l.sar x (i a-b))`. A compare of `(l.shl x (i a))` words (one shared a, all `i64`) and immediates equals the
# compare of the sources and the immediates' signed 64-bit words divided by 2^a (exactly for `l.eq`/`l.ne`, else
# rounded toward the side that keeps the order: `x*2^a < k` iff `x < ceil(k/2^a)`) when every source lies in
# `[-2^(63-a), 2^(63-a) - 1]` (unsigned compares: `[0, 2^(63-a) - 1]` and immediate words `>= 0`), because
# `x -> x * 2^a` is then exact and strictly monotonic in both views.
def xa_be_leaf_rw_r12(ref, nm):
    return xa_be_leaf_rw_r12_opt(ref, nm, None)

# R12 (g nil) or R12g (g t: the distribution also covers `l.and`/`l.or`/`l.xor`, the mask arm, and results read by
# further distribution candidates).
def xa_be_leaf_rw_r12_opt(ref, nm, g):
    ra = xa_be_leaf_rw_an(ref)
    ref1 = head(ra)
    an = tail(ra)
    d = (None if al_eq(an, sym("fail")) else xa_be_leaf_rw_def(ref1, nm))
    ins = (tail(d) if (pairp(d) and (not al_eq(tail(d), sym("param")))) else None)
    bn = (head(d) if al_truthy(ins) else None)
    op = (xa_be_leaf_rw_op(ins) if al_truthy(ins) else "")
    two = (
        (
            al_bool(al_num_eq(xa_list_len(xa_air_inst_args(ins)), 2)) and
            al_equal(xa_be_leaf_rw_dty(ins), ("b1" if al_truthy(xa_be_leaf_iv_cmp_op_p(op)) else "i64"))
        )
        if al_truthy(ins)
        else None
    )
    b = (xa_be_leaf_rw_shamt(xa_be_leaf_rw_arg(ins, 1)) if al_truthy(two) else None)
    w = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ins, 0)) if al_truthy(two) else None)
    if (al_truthy(b) and
        al_truthy(w) and
        (al_equal(op, "l.sar") or al_equal(op, "l.shr")) and
        al_truthy(xa_be_leaf_rw_shl_src(ref1, w))):
        xs = xa_be_leaf_rw_shl_src(ref1, w)
        x = head(xs)
        a = tail(xs)
        hi = (xa_be_leaf_iv_pow2(al_wrap((63 - a))) - 1)
        if (not al_truthy(xa_be_leaf_rw_src_in_p(an, bn, x, ((0 - xa_be_leaf_iv_pow2(al_wrap((63 - a)))) if al_equal(op, "l.sar") else 0), hi))):
            return sym("fail")
        elif (a >= b):
            return xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.shl", x, al_wrap((a - b)))
        else:
            return xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, op, x, al_wrap((b - a)))
    elif (al_truthy(b) and
        al_truthy(w) and
        al_equal(op, "l.shl") and
        al_truthy(xa_be_leaf_rw_sar_src(ref1, w))):
        xs = xa_be_leaf_rw_sar_src(ref1, w)
        x = head(xs)
        a = tail(xs)
        v = xa_be_leaf_rw_av(an, bn, [sym("var"), x])
        if (al_eq(v, sym("bot")) or (not al_truthy(xa_be_leaf_iv_z(v)))):
            return sym("fail")
        elif (b >= a):
            return xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.shl", x, al_wrap((b - a)))
        else:
            return xa_be_leaf_rw_r12_set(ref1, bn, ins, nm, "l.sar", x, al_wrap((a - b)))
    elif (al_truthy(two) and
        (al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            (al_truthy(g) and al_truthy(xa_be_x64_leaf_in_p(op, ["l.and", "l.or", "l.xor"]))))):
        return xa_be_leaf_rw_r12_dist(ref1, bn, ins, nm, op, g)
    elif (al_truthy(two) and
        al_truthy(xa_be_leaf_iv_cmp_op_p(op)) and
        al_truthy(xa_be_leaf_rw_r12_cmp_a(ref1, xa_air_inst_args(ins))) and
        al_truthy(xa_be_leaf_rw_i64_opnds_p(ref1, xa_air_inst_args(ins)))):
        a = xa_be_leaf_rw_r12_cmp_a(ref1, xa_air_inst_args(ins))
        lo = (
            0
            if al_truthy(xa_be_x64_leaf_in_p(op, ["l.ult", "l.ule", "l.ugt", "l.uge"]))
            else (0 - xa_be_leaf_iv_pow2(al_wrap((63 - a))))
        )
        p = xa_be_leaf_rw_r12_opnd(ref1, an, bn, xa_be_leaf_rw_arg(ins, 0), a, lo, xa_be_leaf_rw_r12_round(op, None))
        q = xa_be_leaf_rw_r12_opnd(ref1, an, bn, xa_be_leaf_rw_arg(ins, 1), a, lo, xa_be_leaf_rw_r12_round(op, True))
        if (al_truthy(p) and al_truthy(q) and (al_eq(head(p), sym("src")) or al_eq(head(q), sym("src")))):
            return xa_be_leaf_rw_keep_an(xa_be_leaf_rw_log(
                xa_be_leaf_rw_repl_inst(
                    ref1,
                    bn,
                    ins,
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        xa_air_inst_op(ins),
                        [tail(p), tail(q)],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                ),
                [sym("r12"), bn, nm]
            ))
        else:
            return sym("fail")
    else:
        return sym("fail")

# True when operand o is an `(imm-i k)` whose signed 64-bit word is a multiple of 8.
def xa_be_leaf_rw_imm8_p(o):
    return (
        al_bool(al_num_eq((xa_be_leaf_rw_imm_s(o) % 8), 0))
        if al_truthy(xa_be_leaf_rw_imm_s(o))
        else None
    )

# `(y . c)` when ins is `(l.add y (i c))`, `(l.add (i c) y)`, or `(l.sub y (i -c))` on `i64` with c a multiple of 8.
def xa_be_leaf_rw_iv8_step(ins):
    op = xa_be_leaf_rw_op(ins)
    as_ = xa_air_inst_args(ins)
    a0 = (head(as_) if pairp(as_) else None)
    a1 = (nth(1, as_) if (pairp(as_) and pairp(tail(as_))) else None)
    if ((not al_equal(xa_be_leaf_rw_dty(ins), "i64")) or (not al_num_eq(xa_list_len(as_), 2))):
        return None
    elif (al_equal(op, "l.add") and
        al_truthy(xa_be_leaf_rw_vname(a0)) and
        al_truthy(xa_be_leaf_rw_imm8_p(a1))):
        return cons(xa_be_leaf_rw_vname(a0), xa_be_leaf_rw_imm_s(a1))
    elif (al_equal(op, "l.add") and
        al_truthy(xa_be_leaf_rw_vname(a1)) and
        al_truthy(xa_be_leaf_rw_imm8_p(a0))):
        return cons(xa_be_leaf_rw_vname(a1), xa_be_leaf_rw_imm_s(a0))
    elif (al_equal(op, "l.sub") and
        al_truthy(xa_be_leaf_rw_vname(a0)) and
        al_truthy(xa_be_leaf_rw_imm8_p(a1))):
        return cons(xa_be_leaf_rw_vname(a0), (0 - xa_be_leaf_rw_imm_s(a1)))
    else:
        return None

# Closure state `(seen adds params consumers)` of R13 from the worklist: member block parameters `(bn . j)` (non-entry,
# `i64`) whose every incoming argument is a member, an immediate multiple of 8, or a word `(l.shl x (i 3))` with x in
# `[-2^60, 2^60 - 1]`; member steps `(bn . ins)` (`l.add`/`l.sub` by a multiple of 8 of a member, proven free of signed
# overflow); and consumers `(l.sar m (i 3))`. Every other read of a member fails ('fail).
def xa_be_leaf_rw_iv8_close(ref, an, work, st, fuel):
    if (work is None):
        return st
    elif (fuel <= 0):
        return sym("fail")
    elif (head(work) in nth(0, st)):
        return xa_be_leaf_rw_iv8_close(ref, an, tail(work), st, fuel)
    else:
        n = head(work)
        st1 = [map_put(nth(0, st), n, True), nth(1, st), nth(2, st), nth(3, st)]
        r = xa_be_leaf_rw_iv8_def(ref, an, n, st1)
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            u = xa_be_leaf_rw_iv8_uses(ref, n, xa_be_leaf_rw_sites(ref, n), head(r), tail(r))
            if al_eq(u, sym("fail")):
                return sym("fail")
            else:
                return xa_be_leaf_rw_iv8_close(ref, an, xa_append_fast(head(u), tail(work)), tail(u), al_wrap((fuel - 1)))

# Definition obligations of member n: `(new-work . st)` or 'fail.
def xa_be_leaf_rw_iv8_def(ref, an, n, st):
    d = xa_be_leaf_rw_def(ref, n)
    if (d is None):
        return sym("fail")
    elif al_eq(tail(d), sym("param")):
        bn = head(d)
        b = xa_be_leaf_rw_blk(ref, bn)
        ps = xa_be_leaf_rb_params(b)
        j = xa_be_leaf_rw_pidx(ps, n, 0)
        p = (nth(j, ps) if al_truthy(j) else None)
        if ((j is None) or
            al_equal(bn, head(ref.get("order"))) or
            (not al_equal(str(xa_air_v_param_type(p)), "i64"))):
            return sym("fail")
        else:
            w = xa_be_leaf_rw_iv8_ins(ref, an, xa_be_leaf_rw_refs_to(ref, bn), j, None)
            if al_eq(w, sym("fail")):
                return sym("fail")
            else:
                return cons(w, [nth(0, st), nth(1, st), cons(cons(bn, j), nth(2, st)), nth(3, st)])
    else:
        bn = head(d)
        ins = tail(d)
        yc = xa_be_leaf_rw_iv8_step(ins)
        v = (xa_be_leaf_rw_av(an, bn, [sym("var"), head(yc)]) if al_truthy(yc) else sym("bot"))
        if (al_eq(v, sym("bot")) or
            ((xa_be_leaf_iv_lo(v) + tail(yc)) < xa_be_leaf_iv_smin()) or
            ((xa_be_leaf_iv_hi(v) + tail(yc)) > xa_be_leaf_iv_smax())):
            return sym("fail")
        else:
            return cons([head(yc)], [nth(0, st), cons(cons(bn, ins), nth(1, st)), nth(2, st), nth(3, st)])

# Incoming arguments at position j over the references rs `(pbn slot args)`: member names to visit, or 'fail.
def xa_be_leaf_rw_iv8_ins(ref, an, rs, j, acc):
    if (rs is None):
        return acc
    else:
        a = nth(j, nth(2, head(rs)))
        y = xa_be_leaf_rw_vname(a)
        xs = (xa_be_leaf_rw_shl_src(ref, y) if al_truthy(y) else None)
        if al_truthy(xa_be_leaf_rw_imm8_p(a)):
            return xa_be_leaf_rw_iv8_ins(ref, an, tail(rs), j, acc)
        elif (al_truthy(xs) and
            al_num_eq(tail(xs), 3) and
            al_truthy(xa_be_leaf_rw_src_in_p(an, nth(0, head(rs)), head(xs), (0 - xa_be_leaf_iv_pow2(60)), (xa_be_leaf_iv_pow2(60) - 1)))):
            return xa_be_leaf_rw_iv8_ins(ref, an, tail(rs), j, acc)
        elif (al_truthy(y) and (not al_truthy(xs))):
            return xa_be_leaf_rw_iv8_ins(ref, an, tail(rs), j, cons(y, acc))
        else:
            return sym("fail")

# Read obligations of member n over its sites ss: `(new-work . st)` or 'fail.
def xa_be_leaf_rw_iv8_uses(ref, n, ss, work, st):
    if (ss is None):
        return cons(work, st)
    else:
        s = head(ss)
        ins = nth(2, s)
        op = (xa_be_leaf_rw_op(ins) if al_eq(nth(1, s), sym("inst")) else "")
        if (al_equal(op, "l.sar") and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), n)) and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ins, 1), 3)) and
            al_num_eq(xa_list_len(xa_air_inst_args(ins)), 2) and
            al_equal(xa_be_leaf_rw_dty(ins), "i64")):
            return xa_be_leaf_rw_iv8_uses(ref, n, tail(ss), work, [nth(0, st), nth(1, st), nth(2, st), cons(xa_be_leaf_rw_d0(ins), nth(3, st))])
        elif (al_equal(op, "l.add") and
            al_truthy(xa_be_leaf_rw_iv8_step(ins)) and
            al_equal(head(xa_be_leaf_rw_iv8_step(ins)), n) and
            al_num_eq(xa_be_leaf_rw_count_ops(xa_air_inst_args(ins), n, 0), 1)):
            return xa_be_leaf_rw_iv8_uses(ref, n, tail(ss), cons(xa_be_leaf_rw_d0(ins), work), st)
        elif (al_equal(op, "l.sub") and
            al_truthy(xa_be_leaf_rw_iv8_step(ins)) and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), n))):
            return xa_be_leaf_rw_iv8_uses(ref, n, tail(ss), cons(xa_be_leaf_rw_d0(ins), work), st)
        elif (al_eq(nth(1, s), sym("term")) and
            al_num_eq(xa_be_leaf_rw_count_ops(xa_air_term_args(ins), n, 0), xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(ins), n, 0))):
            return xa_be_leaf_rw_iv8_uses(ref, n, tail(ss), xa_be_leaf_rw_iv8_targets(ref, xa_be_leaf_iv_term_refs(ins), n, work), st)
        else:
            return sym("fail")

# Parameter names receiving n through the block references rs.
def xa_be_leaf_rw_iv8_targets(ref, rs, n, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_rw_iv8_targets(ref, tail(rs), n, xa_be_leaf_rw_iv8_tgt_ps(nth(2, head(rs)), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, nth(1, head(rs)))), n, acc))

def xa_be_leaf_rw_iv8_tgt_ps(as_, ps, n, acc):
    if ((as_ is None) or (ps is None)):
        return acc
    elif al_truthy(xa_be_leaf_rw_var_p(head(as_), n)):
        return xa_be_leaf_rw_iv8_tgt_ps(tail(as_), tail(ps), n, cons(head(head(ps)), acc))
    else:
        return xa_be_leaf_rw_iv8_tgt_ps(tail(as_), tail(ps), n, acc)

# Descaled incoming argument: `(i k/8)` for `(i k)`, x for a word `(l.shl x (i 3))`, else unchanged.
def xa_be_leaf_rw_iv8_arg(ref, a):
    xs = (
        xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(a))
        if al_truthy(xa_be_leaf_rw_vname(a))
        else None
    )
    if al_truthy(xa_be_leaf_rw_imm8_p(a)):
        return [sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(a), 8)]
    elif (al_truthy(xs) and al_num_eq(tail(xs), 3)):
        return [sym("var"), head(xs)]
    else:
        return a

def xa_be_leaf_rw_iv8_nth(ref, xs, j, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(j, 0):
        return xa_rev_prepend(acc, cons(xa_be_leaf_rw_iv8_arg(ref, head(xs)), tail(xs)))
    else:
        return xa_be_leaf_rw_iv8_nth(ref, tail(xs), al_wrap((j - 1)), cons(head(xs), acc))

def xa_be_leaf_rw_iv8_ops(ref, os, bn, j, acc):
    if (os is None):
        return reverse(acc)
    elif (pairp(head(os)) and al_eq(head(head(os)), sym("blk-ref")) and al_equal(nth(1, head(os)), bn)):
        return xa_be_leaf_rw_iv8_ops(ref, tail(os), bn, j, cons([sym("blk-ref"), bn, xa_be_leaf_rw_iv8_nth(ref, nth(2, head(os)), j, None)], acc))
    elif (pairp(head(os)) and
        al_eq(head(head(os)), sym("sw-arm")) and
        pairp(nth(2, head(os))) and
        al_equal(nth(1, nth(2, head(os))), bn)):
        return xa_be_leaf_rw_iv8_ops(ref, tail(os), bn, j, cons(
            [
                sym("sw-arm"),
                nth(1, head(os)),
                [sym("blk-ref"), bn, xa_be_leaf_rw_iv8_nth(ref, nth(2, nth(2, head(os))), j, None)]
            ],
            acc
        ))
    else:
        return xa_be_leaf_rw_iv8_ops(ref, tail(os), bn, j, cons(head(os), acc))

# Descale argument j of every reference to member parameter block bn (over its predecessors pns).
def xa_be_leaf_rw_iv8_edges(ref, pns, bn, j):
    if (pns is None):
        return ref
    else:
        tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(pns)))
        return xa_be_leaf_rw_iv8_edges(xa_be_leaf_rw_set_term(
            ref,
            head(pns),
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_be_leaf_rw_iv8_ops(ref, xa_air_term_args(tm), bn, j, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        ), tail(pns), bn, j)

def xa_be_leaf_rw_iv8_params(ref, ps):
    if (ps is None):
        return ref
    else:
        bn = head(head(ps))
        pr = ref.get("preds")
        pns = (map_keys(pr.get(bn)) if (bn in pr) else None)
        return xa_be_leaf_rw_iv8_params(xa_be_leaf_rw_iv8_edges(ref, pns, bn, tail(head(ps))), tail(ps))

def xa_be_leaf_rw_iv8_adds(ref, as_):
    if (as_ is None):
        return ref
    else:
        bn = head(head(as_))
        ins = tail(head(as_))
        nas = xa_be_leaf_rw_iv8_ops_imm(xa_air_inst_args(ins), None)
        return xa_be_leaf_rw_iv8_adds(xa_be_leaf_rw_repl_inst(
            ref,
            bn,
            ins,
            xa_air_mk_inst(xa_air_inst_dsts(ins), xa_air_inst_op(ins), nas, None, xa_air_inst_src(ins), None)
        ), tail(as_))

def xa_be_leaf_rw_iv8_ops_imm(os, acc):
    if (os is None):
        return reverse(acc)
    elif al_truthy(xa_be_leaf_rw_imm8_p(head(os))):
        return xa_be_leaf_rw_iv8_ops_imm(tail(os), cons([sym("imm-i"), al_div(xa_be_leaf_rw_imm_s(head(os)), 8)], acc))
    else:
        return xa_be_leaf_rw_iv8_ops_imm(tail(os), cons(head(os), acc))

def xa_be_leaf_rw_iv8_cons(ref, cs):
    if (cs is None):
        return ref
    else:
        ins = xa_be_leaf_rw_dinst(ref, head(cs))
        m = xa_be_leaf_rw_arg(ins, 0)
        return xa_be_leaf_rw_iv8_cons(xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, head(cs), m), head(cs), sym("r13")), tail(cs))

# (R13) Descale a scaled `i64` induction network seeded at block parameter q: every member m is a multiple of 8 whose
# only non-member reads are `(l.sar m (i 3))`. Each member is replaced by `sar(m, 3)` in place: parameters keep their
# names, entering immediates k become k/8, entering `(l.shl x (i 3))` words become x, steps `m +/- c` become `m +/- c/8`
# (exact because the old step is proven free of signed overflow), and every `(l.sar m (i 3))` read takes m directly.
def xa_be_leaf_rw_r13(ref, q):
    ra = xa_be_leaf_rw_an(ref)
    ref1 = head(ra)
    an = tail(ra)
    st = (
        sym("fail")
        if al_eq(an, sym("fail"))
        else xa_be_leaf_rw_iv8_close(ref1, an, [q], [{}, None, None, None], 64)
    )
    if (al_eq(st, sym("fail")) or (nth(3, st) is None) or (nth(2, st) is None)):
        return sym("fail")
    else:
        r1 = xa_be_leaf_rw_iv8_params(ref1, nth(2, st))
        r2 = xa_be_leaf_rw_iv8_adds(r1, nth(1, st))
        r3 = xa_be_leaf_rw_iv8_cons(r2, nth(3, st))
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, [sym("r13"), q]))

# Closure state `(seen members words)` of R14 from the worklist: member parameters are non-entry `val` block
# parameters connected through block edges (a member's incoming member arguments and the parameters its edges reach);
# every read of a member is a single-operand `(l.val.bits m)` word (collected as `(bn . ins)`) or an edge argument into
# a member; every incoming argument is a variable of type `val`. Anything else fails ('fail).
def xa_be_leaf_rw_r14_close(ref, work, st, fuel):
    if (work is None):
        return st
    elif (fuel <= 0):
        return sym("fail")
    elif (head(work) in nth(0, st)):
        return xa_be_leaf_rw_r14_close(ref, tail(work), st, fuel)
    else:
        n = head(work)
        d = xa_be_leaf_rw_def(ref, n)
        bn = (head(d) if (pairp(d) and al_eq(tail(d), sym("param"))) else None)
        j = (
            xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, bn)), n, 0)
            if al_truthy(bn)
            else None
        )
        if ((j is None) or
            al_equal(bn, head(ref.get("order"))) or
            (not al_equal(xa_be_leaf_rw_ty(ref, n), "val"))):
            return sym("fail")
        else:
            ins = xa_be_leaf_rw_r14_ins(ref, xa_be_leaf_rw_refs_to(ref, bn), j, None)
            us = (
                sym("fail")
                if al_eq(ins, sym("fail"))
                else xa_be_leaf_rw_r14_uses(ref, n, xa_be_leaf_rw_sites(ref, n), None, nth(2, st))
            )
            if al_eq(us, sym("fail")):
                return sym("fail")
            else:
                return xa_be_leaf_rw_r14_close(ref, xa_append_fast(ins, xa_append_fast(head(us), tail(work))), [map_put(nth(0, st), n, cons(bn, j)), cons(n, nth(1, st)), tail(us)], al_wrap((fuel - 1)))

# Incoming arguments at position j: the `val` parameters of non-entry blocks among them (to visit), or 'fail when an
# argument is not a `val` variable.
def xa_be_leaf_rw_r14_ins(ref, rs, j, acc):
    if (rs is None):
        return acc
    else:
        a = nth(j, nth(2, head(rs)))
        y = xa_be_leaf_rw_vname(a)
        d = (xa_be_leaf_rw_def(ref, y) if al_truthy(y) else None)
        if ((y is None) or (not al_equal(xa_be_leaf_rw_ty(ref, y), "val"))):
            return sym("fail")
        elif (pairp(d) and al_eq(tail(d), sym("param")) and (not al_equal(head(d), head(ref.get("order"))))):
            return xa_be_leaf_rw_r14_ins(ref, tail(rs), j, cons(y, acc))
        else:
            return xa_be_leaf_rw_r14_ins(ref, tail(rs), j, acc)

# Reads of member n over its sites ss: `(params-to-visit . words)` or 'fail.
def xa_be_leaf_rw_r14_uses(ref, n, ss, work, ws):
    if (ss is None):
        return cons(work, ws)
    else:
        s = head(ss)
        ins = nth(2, s)
        if (al_eq(nth(1, s), sym("inst")) and
            al_equal(xa_be_leaf_rw_op(ins), "l.val.bits") and
            al_num_eq(xa_list_len(xa_air_inst_args(ins)), 1) and
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(ins, 0), n)) and
            al_equal(xa_be_leaf_rw_dty(ins), "i64") and
            (not al_truthy(xa_be_leaf_rw_r14_cmp_read_p(xa_be_leaf_rw_sites(ref, xa_be_leaf_rw_d0(ins)))))):
            return xa_be_leaf_rw_r14_uses(ref, n, tail(ss), work, cons(cons(nth(0, s), ins), ws))
        elif (al_eq(nth(1, s), sym("term")) and
            (not al_equal(str(xa_air_term_op(ins)), "switch")) and
            al_num_eq(xa_be_leaf_rw_count_ops(xa_air_term_args(ins), n, 0), xa_be_leaf_rw_count_ref_args(xa_be_leaf_iv_term_refs(ins), n, 0))):
            return xa_be_leaf_rw_r14_uses(ref, n, tail(ss), xa_be_leaf_rw_iv8_targets(ref, xa_be_leaf_iv_term_refs(ins), n, work), ws)
        else:
            return sym("fail")

# True when some read in ss is a compare: a carrier whose word is compared is a loop counter or bound, which the
# interval analysis models as a counted-loop closed form over the tagged word, so R14 leaves it tagged.
def xa_be_leaf_rw_r14_cmp_read_p(ss):
    if (ss is None):
        return None
    elif (al_eq(nth(1, head(ss)), sym("inst")) and
        al_truthy(xa_be_leaf_iv_cmp_op_p(xa_be_leaf_rw_op(nth(2, head(ss)))))):
        return True
    else:
        return xa_be_leaf_rw_r14_cmp_read_p(tail(ss))

# Replace argument j of the block reference into bn at slot (the `xa-be-leaf-iv-term-refs` numbering: 0 jump, 1/2 br,
# 3.. switch targets over arms and default) of block pbn's terminator by operand o; 'fail unless exactly one reference
# sits at that slot, targets bn and has an argument j.
def xa_be_leaf_rw_r14_set_arg(ref, pbn, bn, slot, j, o):
    tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, pbn))
    op = str(xa_air_term_op(tm))
    ta = xa_air_term_args(tm)
    r = (xa_be_leaf_rw_r14_args(ta, 0, bn, slot, j, o, None, 0) if al_equal(op, "jump") else ((
        lambda rr:
            cons(cons(head(ta), head(rr)), tail(rr))
    )(xa_be_leaf_rw_r14_args(tail(ta), (1 if al_equal(op, "br") else 3), bn, slot, j, o, None, 0)) if ((al_equal(op, "br") or al_equal(op, "switch")) and pairp(ta)) else cons(None, 0)))
    if (not al_num_eq(tail(r), 1)):
        return sym("fail")
    else:
        return xa_be_leaf_rw_set_term(
            ref,
            pbn,
            xa_air_mk_term(xa_air_term_op(tm), head(r), xa_air_term_src(tm), xa_air_term_attrs(tm))
        )

# Walk terminator operands as from slot k like `xa-be-leaf-iv-brefs` (a bare `blk-ref` or a `sw-arm` around one takes a
# slot): `(operands . hits)` with the reference at slot rewritten when it targets bn and has an argument j.
def xa_be_leaf_rw_r14_args(as_, k, bn, slot, j, o, acc, hit):
    if (as_ is None):
        return cons(reverse(acc), hit)
    elif (pairp(head(as_)) and al_eq(head(head(as_)), sym("blk-ref"))):
        ok = (
            al_bool(al_num_eq(k, slot)) and
            (al_equal(nth(1, head(as_)), bn) and al_bool((j < xa_list_len(nth(2, head(as_))))))
        )
        return xa_be_leaf_rw_r14_args(tail(as_), al_wrap((k + 1)), bn, slot, j, o, cons(
            (
                [sym("blk-ref"), bn, xa_be_leaf_rw_r14_nth(nth(2, head(as_)), j, o, None)]
                if al_truthy(ok)
                else head(as_)
            ),
            acc
        ), (al_wrap((hit + 1)) if al_truthy(ok) else hit))
    elif (pairp(head(as_)) and
        al_eq(head(head(as_)), sym("sw-arm")) and
        pairp(tail(tail(head(as_)))) and
        pairp(nth(2, head(as_))) and
        al_eq(head(nth(2, head(as_))), sym("blk-ref"))):
        br = nth(2, head(as_))
        ok = (
            al_bool(al_num_eq(k, slot)) and
            (al_equal(nth(1, br), bn) and al_bool((j < xa_list_len(nth(2, br)))))
        )
        return xa_be_leaf_rw_r14_args(tail(as_), al_wrap((k + 1)), bn, slot, j, o, cons(
            (
                [
                    sym("sw-arm"),
                    nth(1, head(as_)),
                    [sym("blk-ref"), bn, xa_be_leaf_rw_r14_nth(nth(2, br), j, o, None)]
                ]
                if al_truthy(ok)
                else head(as_)
            ),
            acc
        ), (al_wrap((hit + 1)) if al_truthy(ok) else hit))
    else:
        return xa_be_leaf_rw_r14_args(tail(as_), k, bn, slot, j, o, cons(head(as_), acc), hit)

def xa_be_leaf_rw_r14_nth(xs, j, o, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(j, 0):
        return xa_rev_prepend(acc, cons(o, tail(xs)))
    else:
        return xa_be_leaf_rw_r14_nth(tail(xs), al_wrap((j - 1)), o, cons(head(xs), acc))

# Append instructions is to the end of block bn (before its terminator).
def xa_be_leaf_rw_append_insts(ref, bn, is_):
    b = xa_be_leaf_rw_blk(ref, bn)
    return xa_be_leaf_rw_put_blk(
        ref,
        xa_be_leaf_rb_mk(
            bn,
            xa_be_leaf_rb_params(b),
            xa_append_fast(xa_be_leaf_rb_insts(b), is_),
            xa_be_leaf_rb_term(b),
            xa_be_leaf_rb_attrs(b)
        )
    )

# Raw entering value of a non-member `val` argument y, computed at the end of predecessor pbn: the immediate n when y
# is the fixnum constant `(h.const (i n))`, `(l.sar w (i 3))` when y is `(l.fix.word w)` (whose bits are w with the
# low 3 bits cleared), else `(l.sar (l.val.bits y) (i 3))`. A `(attr tag0 t)` fix.word emits a plain move (its bits are
# w itself), so it is unwrapped only when the analysis an (of the ref before R14) proves `Z(w)`; otherwise the third
# form keeps y live, and the final obligations re-check it (`xa-be-leaf-ub-vals-fx-p`). Returns `(ref . operand)`.
def xa_be_leaf_rw_r14_raw(ref, an, pbn, y):
    fi = xa_be_leaf_rw_dop(ref, y, "l.fix.word")
    w0 = xa_be_leaf_rw_r14_fixw(ref, y)
    w = (
        w0
        if (al_truthy(w0) and
            ((not al_truthy(xa_be_x64_attr_flag_p(xa_air_inst_attrs(fi), "tag0"))) or
                al_truthy(xa_be_leaf_rw_r14_z_p(ref, an, y, w0))))
        else None
    )
    fr = xa_be_leaf_rw_freshes(ref, [(y + "_r14w"), (y + "_r14r")], None)
    wn = nth(0, head(fr))
    tn = nth(1, head(fr))
    if al_truthy(xa_be_leaf_rw_r14_const(ref, y)):
        return cons(ref, [sym("imm-i"), xa_be_leaf_rw_r14_const(ref, y)])
    elif al_truthy(w):
        return cons(
            xa_be_leaf_rw_append_insts(tail(fr), pbn, [xa_be_leaf_rw_mk(tn, "i64", "l.sar", [[sym("var"), w], [sym("imm-i"), 3]])]),
            [sym("var"), tn]
        )
    else:
        return cons(
            xa_be_leaf_rw_append_insts(tail(fr), pbn, [
                xa_be_leaf_rw_mk(wn, "i64", "l.val.bits", [[sym("var"), y]]),
                xa_be_leaf_rw_mk(tn, "i64", "l.sar", [[sym("var"), wn], [sym("imm-i"), 3]])
            ]),
            [sym("var"), tn]
        )

# The `i64` variable w when y is defined by `(l.fix.word w)` with exactly one operand, else nil (the one matcher of
# `xa-be-leaf-rw-r14-raw` and `xa-be-leaf-rw-r14-need-rs`).
def xa_be_leaf_rw_r14_fixw(ref, y):
    fi = (xa_be_leaf_rw_dop(ref, y, "l.fix.word") if al_truthy(y) else None)
    w = (
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0))
        if (al_truthy(fi) and al_num_eq(xa_list_len(xa_air_inst_args(fi)), 1))
        else None
    )
    if (al_truthy(w) and al_equal(xa_be_leaf_rw_ty(ref, w), "i64")):
        return w
    else:
        return None

# True when `Z(w)` (low 3 bits zero) holds: structurally for `(l.and x (i m))` with m a multiple of 8 or `(l.shl x (i k))`
# with `3 <= k <= 63`, else when the analysis an proves it at the block defining y (false when an is nil or 'fail).
def xa_be_leaf_rw_r14_z_p(ref, an, y, w):
    d = xa_be_leaf_rw_def(ref, y)
    return al_or(
        xa_be_leaf_rw_r14_zs_p(ref, w),
        lambda: (
            (
                (
                    (
                        xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, head(d), [sym("var"), w]))
                        if (not al_eq(xa_be_leaf_rw_av(an, head(d), [sym("var"), w]), sym("bot")))
                        else None
                    )
                    if pairp(d)
                    else None
                )
                if (not al_eq(an, sym("fail")))
                else None
            )
            if al_truthy(an)
            else None
        )
    )

# Structural `Z(w)`: w is an `i64` `(l.and x (i m))` (either operand order) with m's word a multiple of 8, or
# `(l.shl x (i k))` with `3 <= k <= 63`.
def xa_be_leaf_rw_r14_zs_p(ref, w):
    ai = xa_be_leaf_rw_dop(ref, w, "l.and")
    si = xa_be_leaf_rw_shift_src(ref, w, "l.shl", 63)
    return al_or(
        (al_bool((tail(si) >= 3)) if al_truthy(si) else None),
        lambda: (
            (
                (
                    al_or(
                        xa_be_leaf_rw_r14_m8_p(xa_be_leaf_rw_arg(ai, 0)),
                        lambda: xa_be_leaf_rw_r14_m8_p(xa_be_leaf_rw_arg(ai, 1))
                    )
                    if al_equal(xa_be_leaf_rw_dty(ai), "i64")
                    else None
                )
                if al_num_eq(xa_list_len(xa_air_inst_args(ai)), 2)
                else None
            )
            if al_truthy(ai)
            else None
        )
    )

def xa_be_leaf_rw_r14_m8_p(o):
    v = xa_be_leaf_rw_imm_s(o)
    return (al_bool(al_num_eq((v % 8), 0)) if al_truthy(v) else None)

# True when some non-member argument entering a member is a `tag0` fix.word whose `Z` is not structural (the
# analysis is then needed by `xa-be-leaf-rw-r14-raw`).
def xa_be_leaf_rw_r14_need_an_p(ref, mem, ms):
    if (ms is None):
        return None
    elif al_truthy(xa_be_leaf_rw_r14_need_rs(ref, mem, xa_be_leaf_rw_refs_to(ref, head(mem.get(head(ms)))), tail(mem.get(head(ms))))):
        return True
    else:
        return xa_be_leaf_rw_r14_need_an_p(ref, mem, tail(ms))

def xa_be_leaf_rw_r14_need_rs(ref, mem, rs, j):
    if (rs is None):
        return None
    else:
        y = xa_be_leaf_rw_vname(nth(j, nth(2, head(rs))))
        w = (xa_be_leaf_rw_r14_fixw(ref, y) if (al_truthy(y) and (not (y in mem))) else None)
        return al_or(
            (
                (
                    al_bool((not al_truthy(xa_be_leaf_rw_r14_zs_p(ref, w))))
                    if al_truthy(xa_be_x64_attr_flag_p(xa_air_inst_attrs(xa_be_leaf_rw_dop(ref, y, "l.fix.word")), "tag0"))
                    else None
                )
                if al_truthy(w)
                else None
            ),
            lambda: xa_be_leaf_rw_r14_need_rs(ref, mem, tail(rs), j)
        )

# The fixnum n of y when y is `(h.const (i n))` with n in the signed 61-bit range (its word is `n << 3`), else nil.
def xa_be_leaf_rw_r14_const(ref, y):
    i = xa_be_leaf_rw_dop(ref, y, "h.const")
    a = (xa_be_leaf_rw_arg(i, 0) if al_truthy(i) else None)
    if (pairp(a) and al_eq(head(a), sym("imm-i")) and al_truthy(xa_be_leaf_iv_fix_p(nth(1, a)))):
        return nth(1, a)
    else:
        return None

# Rewrite every non-member argument of every reference into member parameter (bn . j) to its raw entering value,
# deleting an argument definition (such as its `l.fix.word`) that is pure and left unread.
def xa_be_leaf_rw_r14_edges(ref, an, mem, ms):
    if (ms is None):
        return ref
    else:
        bj = mem.get(head(ms))
        r1 = xa_be_leaf_rw_r14_refs(ref, an, mem, head(bj), xa_be_leaf_rw_refs_to(ref, head(bj)), tail(bj))
        if al_eq(r1, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_rw_r14_edges(r1, an, mem, tail(ms))

# Rewrite the references rs `(pbn slot args)` into member parameter (bn . j); 'fail when one cannot be matched.
def xa_be_leaf_rw_r14_refs(ref, an, mem, bn, rs, j):
    if (rs is None):
        return ref
    else:
        r = head(rs)
        y = xa_be_leaf_rw_vname(nth(j, nth(2, r)))
        if (y in mem):
            return xa_be_leaf_rw_r14_refs(ref, an, mem, bn, tail(rs), j)
        else:
            rr = xa_be_leaf_rw_r14_raw(ref, an, nth(0, r), y)
            r1 = xa_be_leaf_rw_r14_set_arg(head(rr), nth(0, r), bn, nth(1, r), j, tail(rr))
            yi = (None if al_eq(r1, sym("fail")) else xa_be_leaf_rw_dinst(r1, y))
            if al_eq(r1, sym("fail")):
                return sym("fail")
            else:
                return xa_be_leaf_rw_r14_refs((
                    xa_be_leaf_rw_del_def(r1, y, sym("r14"))
                    if (al_truthy(yi) and
                        al_num_eq(xa_be_leaf_rw_nuses(r1, y), 0) and
                        al_truthy(xa_be_leaf_rw_pure_p(yi)))
                    else r1
                ), an, mem, bn, tail(rs), j)

# (R14) Raw loop-carried fixnum carriers: a closed network of non-entry `val` block parameters (seeded at q) whose
# only reads are `(l.val.bits m)` words and edges into the network becomes `i64` parameters holding `w >> 3` (w the
# fixnum word). Every word becomes `(l.shl m (i 3))`; every entering non-member argument becomes `(l.sar w (i 3))` of
# its fix.word operand or of its `l.val.bits`. Exact: a fixnum word has its low 3 bits zero (every `val` left in the
# clone is re-checked `Z` by the final obligations), so `shl (sar w 3) 3` is the word itself.
def xa_be_leaf_rw_r14(ref, q):
    st = xa_be_leaf_rw_r14_close(ref, [q], [{}, None, None], 64)
    if (al_eq(st, sym("fail")) or
        (nth(1, st) is None) or
        (not al_truthy(xa_be_leaf_rw_r14_closed_p(ref, nth(1, st), nth(1, st)))) or
        (not al_truthy(xa_be_leaf_rw_r14_loop_p(ref, nth(0, st), nth(1, st)))) or
        (not al_truthy(xa_be_leaf_rw_r14_masked_p(ref, nth(0, st), nth(1, st))))):
        return sym("fail")
    else:
        ra = (
            xa_be_leaf_rw_an(ref)
            if al_truthy(xa_be_leaf_rw_r14_need_an_p(ref, nth(0, st), nth(1, st)))
            else None
        )
        ref1 = (head(ra) if al_truthy(ra) else ref)
        an = (tail(ra) if al_truthy(ra) else None)
        r1 = xa_be_leaf_rw_r14_edges(ref1, an, nth(0, st), nth(1, st))
        r2 = (sym("fail") if al_eq(r1, sym("fail")) else xa_be_leaf_rw_ptr_words(r1, nth(2, st)))
        r3 = (sym("fail") if al_eq(r2, sym("fail")) else xa_be_leaf_rw_retype_all(r2, nth(1, st), "i64"))
        if (al_eq(r3, sym("fail")) or (not al_truthy(xa_be_leaf_rw_closure_empty_p(r3, nth(1, st))))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, [sym("r14"), q]))

# True when some member of ms is a parameter of a block on a CFG cycle (a loop-carried value; straight-line joins keep
# their tagged carriers, where the raw form only adds rescaling).
def xa_be_leaf_rw_r14_loop_p(ref, mem, ms):
    if (ms is None):
        return None
    elif al_truthy(xa_be_leaf_ub_cyclic_p(ref, head(mem.get(head(ms))))):
        return True
    else:
        return xa_be_leaf_rw_r14_loop_p(ref, mem, tail(ms))

# Profitability filter of R14: every non-member value entering a member from a predecessor on a CFG cycle is
# `(l.fix.word (l.and x (i m)))` with `m >= 0` (a masked value) or `(l.fix.word (l.shl x (i 3)))` (a re-tagged raw value),
# whose raw forms need no wrap normalization (an unmasked loop-carried sum keeps a `shl 3` / `sar 3` pair per iteration
# in raw form, so it stays tagged).
def xa_be_leaf_rw_r14_masked_p(ref, mem, ms):
    if (ms is None):
        return True
    elif al_truthy(xa_be_leaf_rw_r14_masked_rs(ref, mem, xa_be_leaf_rw_refs_to(ref, head(mem.get(head(ms)))), tail(mem.get(head(ms))))):
        return xa_be_leaf_rw_r14_masked_p(ref, mem, tail(ms))
    else:
        return None

def xa_be_leaf_rw_r14_masked_rs(ref, mem, rs, j):
    if (rs is None):
        return True
    else:
        y = xa_be_leaf_rw_vname(nth(j, nth(2, head(rs))))
        fi = (xa_be_leaf_rw_dop(ref, y, "l.fix.word") if al_truthy(y) else None)
        wn = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(fi, 0)) if al_truthy(fi) else None)
        ai = (xa_be_leaf_rw_dop(ref, wn, "l.and") if al_truthy(wn) else None)
        ok = (
            True
            if (y in mem)
            else (
                True
                if (not al_truthy(xa_be_leaf_ub_cyclic_p(ref, nth(0, head(rs)))))
                else al_or(
                    (
                        al_or(
                            xa_be_leaf_rw_r12_mask(xa_be_leaf_rw_arg(ai, 1), 0),
                            lambda: xa_be_leaf_rw_r12_mask(xa_be_leaf_rw_arg(ai, 0), 0)
                        )
                        if al_truthy(ai)
                        else None
                    ),
                    lambda: (
                        (
                            al_bool(al_num_eq(tail(xa_be_leaf_rw_shl_src(ref, wn)), 3))
                            if al_truthy(xa_be_leaf_rw_shl_src(ref, wn))
                            else None
                        )
                        if al_truthy(wn)
                        else None
                    )
                )
            )
        )
        return (xa_be_leaf_rw_r14_masked_rs(ref, mem, tail(rs), j) if al_truthy(ok) else None)

# True when every edge read of each member of ms passes it only into members of pset.
def xa_be_leaf_rw_r14_closed_p(ref, ms, pset):
    if (ms is None):
        return True
    elif al_truthy(xa_be_leaf_rw_r14_edges_in_p(ref, head(ms), xa_be_leaf_rw_sites(ref, head(ms)), pset)):
        return xa_be_leaf_rw_r14_closed_p(ref, tail(ms), pset)
    else:
        return None

def xa_be_leaf_rw_r14_edges_in_p(ref, n, ss, pset):
    if (ss is None):
        return True
    elif al_eq(nth(1, head(ss)), sym("inst")):
        return xa_be_leaf_rw_r14_edges_in_p(ref, n, tail(ss), pset)
    elif al_truthy(xa_be_leaf_rw_edge_site_p(ref, head(ss), n, pset)):
        return xa_be_leaf_rw_r14_edges_in_p(ref, n, tail(ss), pset)
    else:
        return None

