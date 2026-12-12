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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when the function carries the `loop-opt` attribute that enables this pass.
def xa_air_opt_loop_enabled_p(fn):
    return xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt")

# True when an operand is a block reference.
def xa_air_opt_loop_ref_p(a):
    return (pairp(a) and al_eq(head(a), sym("blk-ref")))

# Integer value of an `imm-i` operand that is a 61-bit fixnum, or nil (a wider BigInt immediate, such as a 64-bit
# magic multiplier of a divisibility test, is not a usable step or factor).
def xa_air_opt_loop_imm(a):
    v = (nth(1, a) if (pairp(a) and al_eq(head(a), sym("imm-i")) and pairp(tail(a))) else None)
    if (numberp(v) and (not f64p(v)) and (v >= -1152921504606846976) and (v <= 1152921504606846975)):
        return v
    else:
        return None

# Instruction defining SSA value `vn` (validated against the blocks), or nil for parameters and unknown names.
def xa_air_opt_loop_def(vn, fx):
    site = xa_air_opt_licm_site(vn, fx[2], fx[0])
    if (site is None):
        return None
    else:
        return nth(1, site)

# Defining block id of SSA value `vn`, or nil.
def xa_air_opt_loop_dblk(vn, fx):
    site = xa_air_opt_licm_site(vn, fx[2], fx[0])
    if (site is None):
        return None
    else:
        return nth(0, site)

# Opcode string of the instruction defining operand `a`, or nil.
def xa_air_opt_loop_def_op(a, fx):
    ins = (xa_air_opt_loop_def(nth(1, a), fx) if al_truthy(xa_air_opt_licm_var_p(a)) else None)
    if (ins is None):
        return None
    else:
        return xa_air_opt_licm_opstr(xa_air_inst_op(ins))

# Operand list of the instruction defining operand `a`, or nil.
def xa_air_opt_loop_def_args(a, fx):
    ins = (xa_air_opt_loop_def(nth(1, a), fx) if al_truthy(xa_air_opt_licm_var_p(a)) else None)
    if (ins is None):
        return None
    else:
        return xa_air_inst_args(ins)

# True when a fact list carries `(kind k)` for the kind string `k`.
def xa_air_opt_loop_kind_p(facts, k):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and
        al_equal(str(head(head(facts))), "kind") and
        pairp(tail(head(facts))) and
        al_equal(str(nth(1, head(facts))), k)):
        return True
    else:
        return xa_air_opt_loop_kind_p(tail(facts), k)

# Index of the parameter named `vn` in a parameter list, or -1.
def xa_air_opt_loop_param_idx(params, vn, k: int):
    if (params is None):
        return -1
    elif al_equal(nth(0, head(params)), vn):
        return k
    else:
        return xa_air_opt_loop_param_idx(tail(params), vn, al_wrap((k + 1)))

# Fresh block name `base` + `sfx` + n not present in the block index or the `taken` map.
def xa_air_opt_loop_fresh_blk(base, sfx, n: int, blkidx, taken):
    cand = (base + (sfx + number_to_string(n)))
    if ((cand in blkidx) or (cand in taken)):
        return xa_air_opt_loop_fresh_blk(base, sfx, al_wrap((n + 1)), blkidx, taken)
    else:
        return cand

# Variable operands naming each parameter of a parameter list, in order.
def xa_air_opt_loop_param_vars(params, acc):
    if (params is None):
        return reverse(acc)
    else:
        return xa_air_opt_loop_param_vars(tail(params), cons([sym("var"), nth(0, head(params))], acc))

# Number of code-emitting instructions (free re-tags and constants excluded) of the blocks `bids`.
def xa_air_opt_loop_ninsts(bids, blocks, acc: int):
    if (bids is None):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, head(bids)))
        return xa_air_opt_loop_ninsts(tail(bids), blocks, xa_air_opt_loop_ncost(insts, 0, al_len(insts), acc))

# Adds the code-emitting instructions of insts[i..n) to a count.
def xa_air_opt_loop_ncost(insts, i: int, n: int, acc: int):
    if (i >= n):
        return acc
    else:
        return xa_air_opt_loop_ncost(insts, al_wrap((i + 1)), n, (
            acc
            if al_truthy(xa_air_opt_licm_free_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))))
            else al_wrap((acc + 1))
        ))

# Facts of a fact list without `len-of` entries (which would name values of another scope).
def xa_air_opt_loop_local_facts(facts, acc):
    if (facts is None):
        return reverse(acc)
    elif (pairp(head(facts)) and al_equal(str(head(head(facts))), "len-of")):
        return xa_air_opt_loop_local_facts(tail(facts), acc)
    else:
        return xa_air_opt_loop_local_facts(tail(facts), cons(head(facts), acc))

# Block references of a terminator operand list (`blk-ref` operands and `sw-arm` targets), in order.
def xa_air_opt_loop_refs(args, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        r = (a if al_truthy(xa_air_opt_loop_ref_p(a)) else (nth(2, a) if (pairp(a) and al_eq(head(a), sym("sw-arm"))) else None))
        return xa_air_opt_loop_refs(tail(args), (cons(r, acc) if al_truthy(xa_air_opt_loop_ref_p(r)) else acc))

# Block references of a block's terminator.
def xa_air_opt_loop_blk_refs(blk):
    term = xa_air_blk_term(blk)
    if (term is None):
        return None
    else:
        return xa_air_opt_loop_refs(xa_air_term_args(term), None)

# Block references among `refs` that target block `name`.
def xa_air_opt_loop_refs_to(refs, name, acc):
    if (refs is None):
        return reverse(acc)
    elif al_equal(nth(1, head(refs)), name):
        return xa_air_opt_loop_refs_to(tail(refs), name, cons(head(refs), acc))
    else:
        return xa_air_opt_loop_refs_to(tail(refs), name, acc)

# Edge arguments of the single edge from block `blk` to block `name`, or 'no when there is not exactly one.
def xa_air_opt_loop_edge_args(blk, name):
    rs = xa_air_opt_loop_refs_to(xa_air_opt_loop_blk_refs(blk), name, None)
    if (pairp(rs) and (tail(rs) is None)):
        return nth(2, head(rs))
    else:
        return sym("no")

# Rewrites one block reference: its target renamed through `bmap`, and `extra` appended to its arguments when it
# targets `ext-name`.
def xa_air_opt_loop_rt_ref(r, bmap, ext_name, extra):
    args = (append(nth(2, r), extra) if al_equal(nth(1, r), ext_name) else nth(2, r))
    return [sym("blk-ref"), (bmap.get(nth(1, r)) if (nth(1, r) in bmap) else nth(1, r)), args]

# Rewrites the block references of a terminator operand list (see xa-air-opt-loop-rt-ref).
def xa_air_opt_loop_rt_args(args, bmap, ext_name, extra, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        na = (xa_air_opt_loop_rt_ref(a, bmap, ext_name, extra) if al_truthy(xa_air_opt_loop_ref_p(a)) else ([sym("sw-arm"), nth(1, a), xa_air_opt_loop_rt_ref(nth(2, a), bmap, ext_name, extra)] if (pairp(a) and al_eq(head(a), sym("sw-arm")) and al_truthy(xa_air_opt_loop_ref_p(nth(2, a)))) else a))
        return xa_air_opt_loop_rt_args(tail(args), bmap, ext_name, extra, cons(na, acc))

# Terminator with its targets renamed through `bmap` and `extra` arguments appended on the edge to `ext-name`.
def xa_air_opt_loop_rt_term(term, bmap, ext_name, extra):
    if (term is None):
        return term
    else:
        return xa_air_mk_term(
            xa_air_term_op(term),
            xa_air_opt_loop_rt_args(xa_air_term_args(term), bmap, ext_name, extra, None),
            xa_air_term_src(term),
            xa_air_term_attrs(term)
        )

# Block with a replaced instruction vector and terminator.
def xa_air_opt_loop_with(blk, insts, term):
    return xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        insts,
        term,
        xa_air_blk_attrs(blk)
    )

# Block whose terminator is renamed through `bmap` (see xa-air-opt-loop-rt-term).
def xa_air_opt_loop_retarget(blk, bmap, ext_name, extra):
    return xa_air_opt_loop_with(blk, xa_air_blk_insts(blk), xa_air_opt_loop_rt_term(xa_air_blk_term(blk), bmap, ext_name, extra))

# `jump` terminator along block reference `r`.
def xa_air_opt_loop_jump(r):
    return xa_air_mk_term("jump", [r], None, None)

# True when every successor of the blocks `bids` other than the header lies in the loop body.
def xa_air_opt_loop_closed_p(bids, h, body, blocks, blkidx):
    if (bids is None):
        return True
    elif al_num_eq(head(bids), h):
        return xa_air_opt_loop_closed_p(tail(bids), h, body, blocks, blkidx)
    elif al_truthy(xa_air_opt_loop_refs_in_p(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, head(bids))), body, blkidx)):
        return xa_air_opt_loop_closed_p(tail(bids), h, body, blocks, blkidx)
    else:
        return None

# True when every block reference targets a body block.
def xa_air_opt_loop_refs_in_p(refs, body, blkidx):
    if (refs is None):
        return True
    elif (blkidx.get(nth(1, head(refs))) in body):
        return xa_air_opt_loop_refs_in_p(tail(refs), body, blkidx)
    else:
        return None

# Function context #(blocks blkidx valtbl preds-m rpo idom hm rn), or nil when the function has no natural loop.
def xa_air_opt_loop_fcx(fn):
    blocks = xa_air_fn_blocks(fn)
    blkidx = xa_air_fn_blkidx(fn)
    pri = xa_air_opt_blks_pri(blocks, blkidx)
    rpo = nth(1, pri)
    idom = nth(2, pri)
    hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, {})
    if al_num_eq(al_len(hm), 0):
        return None
    else:
        return [
            blocks,
            blkidx,
            xa_air_fn_valtbl(fn),
            nth(0, pri),
            rpo,
            idom,
            hm,
            xa_air_opt_build_rpo_num(rpo, 0, {})
        ]

# True when a non-header block of `bids` is itself a loop header (the loop is not innermost).
def xa_air_opt_loop_nested_p(bids, h, hm):
    if (bids is None):
        return None
    elif ((not al_num_eq(head(bids), h)) and (head(bids) in hm)):
        return True
    else:
        return xa_air_opt_loop_nested_p(tail(bids), h, hm)

# Canonical innermost loop of at most 24 body blocks (the strength-reduction, unrolling and vectorizer limit).
def xa_air_opt_loop_rec(h, fx):
    return xa_air_opt_loop_rec_n(h, fx, 24)

# Canonical innermost loop #(h body bids latch pre hname latch-args pre-args) of at most `lim` body blocks for header
# `h`, or nil. `pre` is the unique outside predecessor, or 'entry for an entry-block header (which needs a preheader
# before any rewrite).
def xa_air_opt_loop_rec_n(h, fx, lim: int):
    blocks = fx[0]
    preds_m = fx[3]
    latches = fx[6].get(h)
    body = xa_air_opt_licm_body_wl(latches, map_put({}, h, True), preds_m, fx[7])
    bids = xa_air_opt_licm_body_order(fx[4], body, None)
    outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None)
    hname = xa_air_blk_name(al_vec_ref(blocks, h))
    pre = ((sym("entry") if (outs is None) else None) if al_num_eq(h, 0) else (head(outs) if (pairp(outs) and (tail(outs) is None)) else None))
    la = (
        xa_air_opt_loop_edge_args(al_vec_ref(blocks, head(latches)), hname)
        if (pairp(latches) and (tail(latches) is None))
        else sym("no")
    )
    pa = (xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hname) if numberp(pre) else None)
    if ((pre is None) or
        al_eq(la, sym("no")) or
        al_eq(pa, sym("no")) or
        (xa_list_len(bids) > lim) or
        al_truthy(xa_air_opt_loop_nested_p(bids, h, fx[6]))):
        return None
    else:
        return [h, body, bids, head(latches), pre, hname, la, pa]

# Incoming edge arguments for a parameter `u` of a non-header body block of `lp`, or nil.
def xa_air_opt_loop_join_in_args(u, lp, fx):
    site = (xa_air_opt_licm_site(nth(1, u), fx[2], fx[0]) if al_truthy(xa_air_opt_licm_var_p(u)) else None)
    m = (nth(0, site) if (pairp(site) and (nth(1, site) is None)) else None)
    mb = (al_vec_ref(fx[0], m) if numberp(m) else None)
    as_ = (
        sym("no")
        if ((mb is None) or al_num_eq(m, lp[0]) or (not (m in lp[1])))
        else xa_air_opt_loop_in_args(xa_air_opt_loop_param_idx(xa_air_blk_params(mb), nth(1, u), 0), fx[3].get(m), fx[0], xa_air_blk_name(mb), None)
    )
    if (al_eq(as_, sym("no")) or (as_ is None)):
        return None
    else:
        return as_

# True when every operand of worklist `ws` equals `want`, directly or through non-header body joins of `lp`.
def xa_air_opt_loop_inv_wl(ws, want, lp, fx, seen, n: int):
    if (ws is None):
        return True
    elif al_equal(head(ws), want):
        return xa_air_opt_loop_inv_wl(tail(ws), want, lp, fx, seen, n)
    elif ((n > 16) or (not al_truthy(xa_air_opt_licm_var_p(head(ws))))):
        return None
    elif (nth(1, head(ws)) in seen):
        return xa_air_opt_loop_inv_wl(tail(ws), want, lp, fx, seen, n)
    else:
        as_ = xa_air_opt_loop_join_in_args(head(ws), lp, fx)
        if (as_ is None):
            return None
        else:
            return xa_air_opt_loop_inv_wl(append(as_, tail(ws)), want, lp, fx, map_put(seen, nth(1, head(ws)), True), al_wrap((n + 1)))

# True when header parameter `vn` (at index k) is passed back unchanged by the latch (directly or through
# non-header body joins, as xa-air-opt-loop-fwd's merged latch).
def xa_air_opt_loop_inv_param_p(vn, lp, fx):
    k = xa_air_opt_loop_param_idx(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), vn, 0)
    la = (None if (k < 0) else nth(k, lp[6]))
    want = [sym("var"), vn]
    return (
        (True if al_equal(la, want) else xa_air_opt_loop_inv_wl([la], want, lp, fx, {}, 0))
        if (k >= 0)
        else None
    )

# Fresh materialization state over the `taken` name map.
def xa_air_opt_loop_ms(taken):
    return [None, taken, {}]

# Appends `(= (fresh dty) (op args...))` to the state: returns (operand . state).
def xa_air_opt_loop_emit(ms, base, dty, op, args, fx):
    nn = xa_air_opt_licm_fresh(base, "_lv", 0, fx[2], ms[1])
    return cons(
        [sym("var"), nn],
        [
            cons(xa_air_mk_inst([[nn, dty]], op, args, None, None, None), ms[0]),
            map_put(ms[1], nn, True),
            ms[2]
        ]
    )

# Appends a two-destination instruction `(= (fresh1 dty1) (fresh2 dty2) (op args...))` to the state: returns
# (list op1 op2 state).
def xa_air_opt_loop_emit2(ms, b1, t1, b2, t2, op, args, fx):
    n1 = xa_air_opt_licm_fresh(b1, "_lv", 0, fx[2], ms[1])
    tk1 = map_put(ms[1], n1, True)
    n2 = xa_air_opt_licm_fresh(b2, "_lv", 0, fx[2], tk1)
    return [
        [sym("var"), n1],
        [sym("var"), n2],
        [
            cons(xa_air_mk_inst([[n1, t1], [n2, t2]], op, args, None, None, None), ms[0]),
            map_put(tk1, n2, True),
            ms[2]
        ]
    ]

# True when `(l.load (type i64) V (i off))` reads the immutable length word of a packed vector (off 3) or string
# (off 6) whose kind V's facts prove.
def xa_air_opt_loop_len_load_p(op, args, fx):
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda f, off:
                                    al_or(
                                        (xa_air_opt_licm_pvec_kind_p(f) if al_equal(off, 3) else None),
                                        lambda: (xa_air_opt_loop_kind_p(f, "string") if al_equal(off, 6) else None)
                                    )
                            )(xa_air_opt_licm_facts_of(nth(1, nth(1, args)), fx[2]), xa_air_opt_loop_imm(nth(2, args)))
                            if al_truthy(xa_air_opt_licm_var_p(nth(1, args)))
                            else None
                        )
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
        if al_equal(op, "l.load")
        else None
    )

# True when a fact list carries `(len-of V)` where V is a proven packed vector or string that is loop invariant.
def xa_air_opt_loop_len_fact_p(facts, lp, fx):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and al_equal(str(head(head(facts))), "len-of") and pairp(tail(head(facts)))):
        vn = nth(1, head(facts))
        vf = xa_air_opt_licm_facts_of(vn, fx[2])
        if ((al_truthy(xa_air_opt_licm_pvec_kind_p(vf)) or al_truthy(xa_air_opt_loop_kind_p(vf, "string"))) and
            al_truthy(xa_air_opt_loop_inv_p([sym("var"), vn], lp, fx))):
            return True
        else:
            return xa_air_opt_loop_len_fact_p(tail(facts), lp, fx)
    else:
        return xa_air_opt_loop_len_fact_p(tail(facts), lp, fx)

# True when variable operand `n` of loop `lp` is the length word of a loop-invariant or length-stable
# (xa-air-opt-loop-lenstable-p) packed vector or string (loaded or carrying a propagated `(len-of V)` fact), or that
# word shifted left by 3 (the limit a raw tagged index is checked against).
def xa_air_opt_loop_len_opnd_p(n, lp, fx, d: int):
    ni = xa_air_opt_loop_def(nth(1, n), fx)
    nop = ("" if (ni is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ni)))
    nargs = (None if (ni is None) else xa_air_inst_args(ni))
    if al_truthy(xa_air_opt_loop_len_fact_p(xa_air_opt_licm_facts_of(nth(1, n), fx[2]), lp, fx)):
        return True
    elif (ni is None):
        return None
    elif (al_truthy(xa_air_opt_loop_len_load_p(nop, nargs, fx)) or
        al_truthy(xa_air_opt_loop_hoisted_len_p(nth(1, n), nop, nargs, lp, fx)) or
        (not (xa_air_opt_loop_stable_len_hp(nop, nargs, lp, fx, xa_air_opt_loop_identity_am(lp, fx)) is None))):
        return True
    else:
        return (
            (
                (
                    (
                        xa_air_opt_loop_len_opnd_p(nth(0, nargs), lp, fx, 1)
                        if al_truthy((
                            True
                            if (al_equal(nop, "l.shl") and al_equal(xa_air_opt_loop_imm(nth(1, nargs)), 3))
                            else (
                                (
                                    lambda k:
                                        (numberp(k) and (al_bool((k >= 1)) and al_bool((k <= 15))))
                                )(xa_air_opt_loop_imm(nth(1, nargs)))
                                if al_equal(nop, "l.sub")
                                else None
                            )
                        ))
                        else None
                    )
                    if al_truthy(xa_air_opt_licm_var_p(nth(0, nargs)))
                    else None
                )
                if al_num_eq(xa_list_len(nargs), 2)
                else None
            )
            if al_num_eq(d, 0)
            else None
        )

# Materializes operand `a` at the loop entry: (operand . state), or nil when `a` varies in the loop.
def xa_air_opt_loop_mat(a, lp, fx, am, ms, d: int):
    if (not al_truthy(xa_air_opt_licm_var_p(a))):
        return cons(a, ms)
    elif (d > 6):
        return None
    elif (nth(1, a) in ms[2]):
        return cons(ms[2].get(nth(1, a)), ms)
    else:
        return xa_air_opt_loop_mat_var(nth(1, a), lp, fx, am, ms, d)

# Variable case of xa-air-opt-loop-mat: outside values stay, invariant header parameters map through `am`, and pure
# or length-word instructions of the body are re-emitted over materialized operands.
def xa_air_opt_loop_mat_var(vn, lp, fx, am, ms, d):
    site = xa_air_opt_licm_site(vn, fx[2], fx[0])
    if (site is None):
        return None
    elif (not (nth(0, site) in lp[1])):
        return cons([sym("var"), vn], ms)
    elif (not (nth(1, site) is None)):
        return xa_air_opt_loop_mat_ins(nth(1, site), lp, fx, am, ms, d)
    elif (al_num_eq(nth(0, site), lp[0]) and
        (vn in am) and
        al_truthy(xa_air_opt_loop_inv_param_p(vn, lp, fx))):
        return cons(am.get(vn), ms)
    else:
        return None

# True unless `(l.val.bits A)` reads a `val` not proven a non-pointer (by a fact or a dominating tag test) in a loop
# with a safepoint (or an unknown or region op): the raw bits of a heap pointer taken at the loop entry go stale once
# the loop moves the object, the rule LICM follows (xa-air-opt-licm-stable-p).
def xa_air_opt_loop_bits_ok_p(op, args, lp, fx):
    return (
        True
        if (not al_equal(op, "l.val.bits"))
        else al_or(
            (
                (
                    al_or(
                        xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(nth(1, head(args)), fx[2])),
                        lambda: xa_air_opt_loop_imm_dom_p(nth(1, head(args)), lp, fx, lp[0], 0)
                    )
                    if al_truthy(xa_air_opt_licm_var_p(head(args)))
                    else None
                )
                if pairp(args)
                else None
            ),
            lambda: (
                lambda blocks:
                    (
                        lambda sum_2:
                            al_bool((not (al_truthy(nth(0, sum_2)) or al_truthy(nth(2, sum_2)))))
                    )(xa_air_opt_licm_summary(
                            lp[2],
                            xa_air_opt_licm_bm_init(blocks, 0, al_len(blocks), {}),
                            blocks,
                            [None, None, None]
                        ))
            )(fx[0])
        )
    )

# True when a branch on a dominator of block `b` (at most 32 up) tests the low tag bits of the `val` named `an` against
# 0 or 7 (an immediate, as the entry checks of an `i64` parameter do) and the loop header is reached only through its
# true arm: the true block is the header entered from outside only from the branch, or a block other than the entry
# (whose implicit function-entry edge no predecessor list shows) that the branch alone enters and that dominates the
# header. A then never moves, so its raw bits are stable across safepoints.
def xa_air_opt_loop_imm_dom_p(an, lp, fx, b: int, n: int):
    d = xa_sb_get_val(b, fx[5])
    term = (xa_air_blk_term(al_vec_ref(fx[0], d)) if (numberp(d) and (not al_num_eq(d, b))) else None)
    args = (None if (term is None) else xa_air_term_args(term))
    br = (
        (
            (
                (
                    xa_air_opt_loop_ref_p(nth(2, args))
                    if al_truthy(xa_air_opt_loop_ref_p(nth(1, args)))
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
    x = (fx[1].get(nth(1, nth(1, args))) if al_truthy(br) else None)
    h = lp[0]
    if (numberp(x) and
        (not al_equal(x, fx[1].get(nth(1, nth(2, args))))) and
        al_truthy(xa_air_opt_loop_tag_test_p(nth(0, args), an, fx)) and
        al_truthy((
            al_equal(lp[4], d)
            if al_num_eq(x, h)
            else (
                (xa_air_v_dom_p(x, h, fx[5]) if al_equal(fx[3].get(x), [d]) else None)
                if (not al_num_eq(x, 0))
                else None
            )
        ))):
        return True
    elif ((not numberp(d)) or al_num_eq(d, b) or (n >= 32)):
        return None
    else:
        return xa_air_opt_loop_imm_dom_p(an, lp, fx, d, al_wrap((n + 1)))

# True when operand `c` is `(l.eq (l.and (l.val.bits A) 7) k)` with k 0 or 7 and A the `val` named `an`.
def xa_air_opt_loop_tag_test_p(c, an, fx):
    ca = (xa_air_opt_loop_def_args(c, fx) if al_equal(xa_air_opt_loop_def_op(c, fx), "l.eq") else None)
    k = xa_air_opt_loop_imm(nth(1, ca))
    m = (
        xa_air_opt_loop_def_args(nth(0, ca), fx)
        if al_equal(xa_air_opt_loop_def_op(nth(0, ca), fx), "l.and")
        else None
    )
    w = (nth(0, m) if al_equal(xa_air_opt_loop_imm(nth(1, m)), 7) else None)
    va = (
        nth(0, xa_air_opt_loop_def_args(w, fx))
        if al_equal(xa_air_opt_loop_def_op(w, fx), "l.val.bits")
        else None
    )
    return (
        (al_equal(nth(1, va), an) if al_truthy(xa_air_opt_licm_var_p(va)) else None)
        if (al_equal(k, 0) or al_equal(k, 7))
        else None
    )

# Instruction case of xa-air-opt-loop-mat (single non-`b1`, non-`ptr` result; total pure op or length word; raw
# bits only of a proven non-pointer). The length word of a vector length-equal to a length-stable header parameter
# reads that parameter's entry operand (xa-air-opt-loop-stable-len-hp). Equal re-emitted instructions are shared.
def xa_air_opt_loop_mat_ins(ins, lp, fx, am, ms, d):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    dsts = xa_air_inst_dsts(ins)
    dty = (nth(1, head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
    args = xa_air_inst_args(ins)
    if (not (stringp(dty) and
        (not al_equal(dty, "b1")) and
        (not al_equal(dty, "ptr")) and
        al_truthy(xa_air_opt_loop_bits_ok_p(op, args, lp, fx)) and
        (al_eq(xa_air_opt_licm_op_class(op), sym("pure")) or
            al_truthy(xa_air_opt_loop_len_load_p(op, args, fx)) or
            (not (xa_air_opt_loop_stable_len_hp(op, args, lp, fx, am) is None))))):
        return None
    else:
        hp = xa_air_opt_loop_stable_len_hp(op, args, lp, fx, am)
        r = (
            xa_air_opt_loop_mat_args(args, lp, fx, am, ms, al_wrap((d + 1)), None)
            if (hp is None)
            else cons([nth(0, args), am.get(hp), nth(2, args)], ms)
        )
        if (r is None):
            return None
        else:
            sig = ("#" + str([op, dty, head(r)]))
            hit = tail(r)[2].get(sig)
            e = (
                xa_air_opt_loop_emit(tail(r), nth(0, head(dsts)), dty, xa_air_inst_op(ins), head(r), fx)
                if (hit is None)
                else cons(hit, tail(r))
            )
            ms2 = tail(e)
            return cons(head(e), [ms2[0], ms2[1], map_put(map_put(ms2[2], nth(0, head(dsts)), head(e)), sig, head(e))])

# Materializes an operand list: (operands . state), or nil when any operand varies.
def xa_air_opt_loop_mat_args(args, lp, fx, am, ms, d, acc):
    if (args is None):
        return cons(reverse(acc), ms)
    else:
        r = xa_air_opt_loop_mat(head(args), lp, fx, am, ms, d)
        if (r is None):
            return None
        else:
            return xa_air_opt_loop_mat_args(tail(args), lp, fx, am, tail(r), d, cons(head(r), acc))

# True when operand `a` is loop invariant (a dry materialization succeeds).
def xa_air_opt_loop_inv_p(a, lp, fx):
    return al_bool((not (xa_air_opt_loop_mat(a, lp, fx, xa_air_opt_loop_identity_am(lp, fx), xa_air_opt_loop_ms({}), 0) is None)))

# Parameter map sending each header parameter to itself (for invariance probes).
def xa_air_opt_loop_identity_am(lp, fx):
    return xa_air_opt_loop_am_from(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), xa_air_opt_loop_param_vars(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), None), {})

# Map from each parameter name to the operand at the same position of `ops`.
def xa_air_opt_loop_am_from(params, ops, m):
    if ((params is None) or (ops is None)):
        return m
    else:
        return xa_air_opt_loop_am_from(tail(params), tail(ops), map_put(m, nth(0, head(params)), head(ops)))

# Continue relation ("lt" "le" "gt" "ge" "ne") of a loop that stays on the true arm of a compare `op` (on its false arm
# when `inv`), or nil.
def xa_air_opt_loop_rel(op, inv):
    if al_equal(op, "l.lt"):
        if al_truthy(inv):
            return "ge"
        else:
            return "lt"
    elif al_equal(op, "l.le"):
        if al_truthy(inv):
            return "gt"
        else:
            return "le"
    elif al_equal(op, "l.gt"):
        if al_truthy(inv):
            return "le"
        else:
            return "gt"
    elif al_equal(op, "l.ge"):
        if al_truthy(inv):
            return "lt"
        else:
            return "ge"
    elif al_equal(op, "l.ne"):
        if al_truthy(inv):
            return None
        else:
            return "ne"
    elif al_equal(op, "l.eq"):
        if al_truthy(inv):
            return "ne"
        else:
            return None
    else:
        return None

# (Y . k) when operand `a` is `(l.add Y (i k))` (either order) with k in 1..2^20, else nil.
def xa_air_opt_loop_goff(a, fx):
    args = (xa_air_opt_loop_def_args(a, fx) if al_equal(xa_air_opt_loop_def_op(a, fx), "l.add") else None)
    k0 = xa_air_opt_loop_imm(nth(1, args))
    k1 = xa_air_opt_loop_imm(nth(0, args))
    k = (k0 if numberp(k0) else k1)
    if (al_num_eq(xa_list_len(args), 2) and numberp(k) and (k > 0) and (k <= 1048576)):
        return cons((nth(0, args) if numberp(k0) else nth(1, args)), k)
    else:
        return None

# (x l incl k eq) of continue relation `rel` over the compare operands (P Q): the loop runs while X + k < L (incl nil)
# or X + k <= L (incl t), or while X != L (eq t), L invariant. Mode 0 accepts only the strict k = 0 forms.
def xa_air_opt_loop_gform(rel, ca, lp, fx, gm: int):
    pq = (al_equal(rel, "lt") or al_equal(rel, "le"))
    ne = al_equal(rel, "ne")
    qi = xa_air_opt_loop_inv_p(nth(1, ca), lp, fx)
    a = (nth(0, ca) if (al_truthy(pq) or (al_truthy(ne) and al_truthy(qi))) else nth(1, ca))
    l = (nth(1, ca) if (al_truthy(pq) or (al_truthy(ne) and al_truthy(qi))) else nth(0, ca))
    incl = (al_equal(rel, "le") or al_equal(rel, "ge"))
    ao = (None if (al_truthy(ne) or al_num_eq(gm, 0)) else xa_air_opt_loop_goff(a, fx))
    if ((al_num_eq(gm, 0) and (al_truthy(incl) or al_truthy(ne))) or
        al_truthy(xa_air_opt_loop_inv_p(a, lp, fx))):
        return None
    elif (not al_truthy(xa_air_opt_loop_inv_p(l, lp, fx))):
        return None
    elif (ao is None):
        return [a, l, incl, 0, ne]
    else:
        return [head(ao), l, incl, tail(ao), None]

# Guard (cname x-opnd l-opnd t-ref e-ref inv-p gblk incl k eq) ending block `b` of loop `lp`: `br c A B` with c defined
# in b, one arm T in the body entered only from b, the other E outside, and the loop continuing on T while X and L
# satisfy the relation of xa-air-opt-loop-gform. inv-p marks continuing on the false arm: mode 0 accepts `l.lt X L`
# or `l.gt L X`, or the inverted `l.ge X L` or `l.le L X` that `(if (>= i n) done ...)` lowers to; mode 1 adds
# inclusive, offset (`(fx<= (fx+ i 4) n)`) and `l.eq`/`l.ne` guards. Else nil.
def xa_air_opt_loop_guard_at(b, lp, fx, gm: int):
    term = xa_air_blk_term(al_vec_ref(fx[0], b))
    args = (None if (term is None) else xa_air_term_args(term))
    if (not ((not (term is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
        al_num_eq(xa_list_len(args), 3) and
        al_truthy(xa_air_opt_licm_var_p(nth(0, args))) and
        al_truthy(xa_air_opt_loop_ref_p(nth(1, args))) and
        al_truthy(xa_air_opt_loop_ref_p(nth(2, args))) and
        al_equal(xa_air_opt_loop_dblk(nth(1, nth(0, args)), fx), b))):
        return None
    else:
        a1 = fx[1].get(nth(1, nth(1, args)))
        inv = al_bool((not (a1 in lp[1])))
        ti = fx[1].get(nth(1, nth((2 if al_truthy(inv) else 1), args)))
        ei = fx[1].get(nth(1, nth((1 if al_truthy(inv) else 2), args)))
        tps = (fx[3].get(ti) if numberp(ti) else None)
        rel = xa_air_opt_loop_rel(xa_air_opt_loop_def_op(nth(0, args), fx), inv)
        ca = xa_air_opt_loop_def_args(nth(0, args), fx)
        f = (
            xa_air_opt_loop_gform(rel, ca, lp, fx, gm)
            if (stringp(rel) and al_num_eq(xa_list_len(ca), 2))
            else None
        )
        if ((not (f is None)) and
            numberp(ti) and
            numberp(ei) and
            (ti in lp[1]) and
            (not (ei in lp[1])) and
            pairp(tps) and
            (tail(tps) is None) and
            al_num_eq(head(tps), b)):
            return [
                nth(1, nth(0, args)),
                nth(0, f),
                nth(1, f),
                nth((2 if al_truthy(inv) else 1), args),
                nth((1 if al_truthy(inv) else 2), args),
                inv,
                b,
                nth(2, f),
                nth(3, f),
                nth(4, f)
            ]
        else:
            return None

# Next block of the header's spine after body block `b` of loop `lp`: b ends in a branch with one arm outside the
# body and the other entering a non-header block that b alone enters, which is returned; else nil.
def xa_air_opt_loop_spine_next(b, lp, fx):
    rs = xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], b))
    r1 = (fx[1].get(nth(1, nth(0, rs))) if al_num_eq(xa_list_len(rs), 2) else None)
    r2 = (fx[1].get(nth(1, nth(1, rs))) if al_num_eq(xa_list_len(rs), 2) else None)
    i1 = (numberp(r1) and al_bool((r1 in lp[1])))
    i2 = (numberp(r2) and al_bool((r2 in lp[1])))
    nx = (r1 if (al_truthy(i1) and (not al_truthy(i2))) else (r2 if (al_truthy(i2) and (not al_truthy(i1))) else None))
    ps = (fx[3].get(nx) if numberp(nx) else None)
    if (pairp(ps) and (tail(ps) is None) and al_num_eq(head(ps), b) and (not al_num_eq(nx, lp[0]))):
        return nx
    else:
        return None

# Guard of loop `lp` at block `b` (xa-air-opt-loop-guard-at) or, in mode 2, at a block of the header's spine
# (xa-air-opt-loop-spine-next, at most 4 deep), a deeper ordered guard beating the first `l.ne` one (`best`): the body
# past the guard is entered only through its continuing arm, and earlier spine exits just leave the loop sooner.
def xa_air_opt_loop_guard_sp(b, lp, fx, gm: int, n: int, best):
    g = xa_air_opt_loop_guard_at(b, lp, fx, (1 if (gm > 1) else gm))
    nx = (None if ((gm < 2) or (n >= 4)) else xa_air_opt_loop_spine_next(b, lp, fx))
    if (pairp(g) and (not al_truthy(nth(9, g)))):
        return g
    elif (nx is None):
        if (best is None):
            return g
        else:
            return best
    else:
        return xa_air_opt_loop_guard_sp(nx, lp, fx, gm, al_wrap((n + 1)), (g if (best is None) else best))

# True when operand `a` is the IV value X of parameter `p`: `(l.val.bits p)` for a tagged p, p itself otherwise.
def xa_air_opt_loop_x_p(a, p, pval, fx):
    if al_truthy(pval):
        return (
            al_equal(xa_air_opt_loop_def_op(a, fx), "l.val.bits") and
            al_equal(head(xa_air_opt_loop_def_args(a, fx)), [sym("var"), p])
        )
    else:
        return al_equal(a, [sym("var"), p])

# Step c of `(l.add X (i c))` or `(l.add (i c) X)` over the IV value of `p`, or nil (c > 0, below 2^20, a
# multiple of 8 when p is tagged).
def xa_air_opt_loop_add_step(op, args, p, pval, fx):
    c0 = (xa_air_opt_loop_imm(nth(1, args)) if al_num_eq(xa_list_len(args), 2) else None)
    c1 = (xa_air_opt_loop_imm(nth(0, args)) if al_num_eq(xa_list_len(args), 2) else None)
    c = (c0 if (numberp(c0) and al_truthy(xa_air_opt_loop_x_p(nth(0, args), p, pval, fx))) else (c1 if (numberp(c1) and al_truthy(xa_air_opt_loop_x_p(nth(1, args), p, pval, fx))) else None))
    if ((al_equal(op, "l.add") or al_equal(op, "l.add.ovf")) and
        numberp(c) and
        (c > 0) and
        (c < 1048576) and
        ((not al_truthy(pval)) or al_num_eq((c & 7), 0))):
        return c
    else:
        return None

# Step of a plain-add latch value `u` of the IV `p`: `(l.add X (i c))`, or `(l.fix.word w)` of one for tagged p.
def xa_air_opt_loop_plain_step(u, p, pval, fx):
    if (not al_truthy(xa_air_opt_licm_var_p(u))):
        return None
    elif (not al_truthy(pval)):
        if al_equal(xa_air_opt_loop_def_op(u, fx), "l.add"):
            return xa_air_opt_loop_add_step("l.add", xa_air_opt_loop_def_args(u, fx), p, None, fx)
        else:
            return None
    elif al_equal(xa_air_opt_loop_def_op(u, fx), "l.fix.word"):
        w = head(xa_air_opt_loop_def_args(u, fx))
        if al_equal(xa_air_opt_loop_def_op(w, fx), "l.add"):
            return xa_air_opt_loop_add_step("l.add", xa_air_opt_loop_def_args(w, fx), p, True, fx)
        else:
            return None
    else:
        return None

# Step `(c ovf-p slow-rs)` shared by every operand of worklist `ws` (walking non-header body joins of `lp`), each
# operand a plain step (or, when `pval`, an overflow-merge step) with the same step `c`, or nil.
def xa_air_opt_loop_join_iv(ws, p, pval, lp, fx, c, ovf, rs, seen, n: int):
    if (ws is None):
        if numberp(c):
            return [c, ovf, rs]
        else:
            return None
    elif ((n > 16) or (not al_truthy(xa_air_opt_licm_var_p(head(ws))))):
        return None
    else:
        a = head(ws)
        c1 = xa_air_opt_loop_plain_step(a, p, pval, fx)
        ov = (None if (numberp(c1) or (not al_truthy(pval))) else xa_air_opt_loop_ovf_step(a, lp, p, fx))
        if (numberp(c1) and ((c is None) or al_equal(c, c1))):
            return xa_air_opt_loop_join_iv(tail(ws), p, pval, lp, fx, c1, ovf, rs, seen, n)
        elif (pairp(ov) and ((c is None) or al_equal(c, nth(0, ov)))):
            return xa_air_opt_loop_join_iv(tail(ws), p, pval, lp, fx, nth(0, ov), True, append(nth(1, ov), rs), seen, n)
        elif (nth(1, a) in seen):
            return xa_air_opt_loop_join_iv(tail(ws), p, pval, lp, fx, c, ovf, rs, seen, n)
        else:
            nx = xa_air_opt_loop_join_in_args(a, lp, fx)
            if (nx is None):
                return None
            else:
                return xa_air_opt_loop_join_iv(append(nx, tail(ws)), p, pval, lp, fx, c, ovf, rs, map_put(seen, nth(1, a), True), al_wrap((n + 1)))

# Classifies one incoming edge `q -> M` of an overflow-merge latch value: ('fast c flag) for `(l.fix.word w)` of a
# `l.add.ovf` result, ('slow r flag) when q is reached only from the true arm of `br flag` in block r, else nil.
def xa_air_opt_loop_ovf_edge(q, mname, j, lp, p, fx):
    blocks = fx[0]
    al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, q), mname)
    a = (None if (al_eq(al, sym("no")) or (j >= xa_list_len(al))) else nth(j, al))
    w = (
        head(xa_air_opt_loop_def_args(a, fx))
        if al_equal(xa_air_opt_loop_def_op(a, fx), "l.fix.word")
        else None
    )
    wi = (xa_air_opt_loop_def(nth(1, w), fx) if al_truthy(xa_air_opt_licm_var_p(w)) else None)
    wds = (None if (wi is None) else xa_air_inst_dsts(wi))
    qps = fx[3].get(q)
    if ((not (wi is None)) and
        al_num_eq(xa_list_len(wds), 2) and
        al_equal(nth(0, head(wds)), nth(1, w)) and
        numberp(xa_air_opt_loop_add_step(xa_air_opt_licm_opstr(xa_air_inst_op(wi)), xa_air_inst_args(wi), p, True, fx)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(wi)), "l.add.ovf")):
        return [
            sym("fast"),
            xa_air_opt_loop_add_step("l.add.ovf", xa_air_inst_args(wi), p, True, fx),
            nth(0, nth(1, wds))
        ]
    elif (pairp(qps) and
        (tail(qps) is None) and
        (head(qps) in lp[1]) and
        (not al_num_eq(head(qps), lp[0]))):
        return xa_air_opt_loop_slow_edge(q, head(qps), blocks)
    else:
        return None

# ('slow r flag) when block r ends in `br flag Q X` whose true arm is block q and false arm another block.
def xa_air_opt_loop_slow_edge(q, r, blocks):
    term = xa_air_blk_term(al_vec_ref(blocks, r))
    args = (None if (term is None) else xa_air_term_args(term))
    qn = xa_air_blk_name(al_vec_ref(blocks, q))
    if ((not (term is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
        al_num_eq(xa_list_len(args), 3) and
        al_truthy(xa_air_opt_licm_var_p(nth(0, args))) and
        al_truthy(xa_air_opt_loop_ref_p(nth(1, args))) and
        al_truthy(xa_air_opt_loop_ref_p(nth(2, args))) and
        al_equal(nth(1, nth(1, args)), qn) and
        (not al_equal(nth(1, nth(2, args)), qn))):
        return [sym("slow"), r, nth(1, nth(0, args))]
    else:
        return None

# Folds the edge classes of an overflow-merge latch value into (c flag slow-rs), or nil when inconsistent.
def xa_air_opt_loop_ovf_fold(qs, mname, j, lp, p, fx, c, flag, rs):
    if (qs is None):
        if (numberp(c) and (not (flag is None))):
            return [c, flag, rs]
        else:
            return None
    else:
        e = (xa_air_opt_loop_ovf_edge(head(qs), mname, j, lp, p, fx) if (head(qs) in lp[1]) else None)
        if (e is None):
            return None
        elif al_eq(nth(0, e), sym("fast")):
            if (((c is None) or al_equal(c, nth(1, e))) and ((flag is None) or al_equal(flag, nth(2, e)))):
                return xa_air_opt_loop_ovf_fold(tail(qs), mname, j, lp, p, fx, nth(1, e), nth(2, e), rs)
            else:
                return None
        elif ((flag is None) or al_equal(flag, nth(2, e))):
            return xa_air_opt_loop_ovf_fold(tail(qs), mname, j, lp, p, fx, c, nth(2, e), cons(nth(1, e), rs))
        else:
            return None

# Overflow-merge step (c slow-rs) of a tagged latch value `u` that is a body block parameter, or nil.
def xa_air_opt_loop_ovf_step(u, lp, p, fx):
    site = (xa_air_opt_licm_site(nth(1, u), fx[2], fx[0]) if al_truthy(xa_air_opt_licm_var_p(u)) else None)
    m = (nth(0, site) if (pairp(site) and (nth(1, site) is None)) else None)
    if ((m is None) or al_num_eq(m, lp[0]) or (not (m in lp[1]))):
        return None
    else:
        mblk = al_vec_ref(fx[0], m)
        j = xa_air_opt_loop_param_idx(xa_air_blk_params(mblk), nth(1, u), 0)
        r = xa_air_opt_loop_ovf_fold(fx[3].get(m), xa_air_blk_name(mblk), j, lp, p, fx, None, None, None)
        if (r is None):
            return None
        else:
            return [nth(0, r), nth(2, r)]

# Induction record #(pidx pname pval x l c t-ref e-ref form slow-rs cname inv-p gblk incl k eq) of a canonical loop with
# a mode-0 header guard (xa-air-opt-loop-iv-x), or nil.
def xa_air_opt_loop_iv(lp, fx):
    return xa_air_opt_loop_iv_x(lp, fx, 0)

# Induction record of loop `lp` under guard mode `gm` (xa-air-opt-loop-guard-sp), or nil. A tagged IV must carry the
# `fix` fact: its raw bits then never move under a GC, so every `(l.val.bits p)` agrees. inv-p marks an inverted
# guard (exit on the true arm), gblk is the guard block; an `l.ne`/`l.eq` guard needs a power-of-two step.
def xa_air_opt_loop_iv_x(lp, fx, gm: int):
    g = xa_air_opt_loop_guard_sp(lp[0], lp, fx, gm, 0, None)
    h = lp[0]
    hps = xa_air_blk_params(al_vec_ref(fx[0], h))
    x = (None if (g is None) else nth(1, g))
    xop = xa_air_opt_loop_def_op(x, fx)
    pv = (None if (not al_truthy(xa_air_opt_licm_var_p(x))) else (head(xa_air_opt_loop_def_args(x, fx)) if al_equal(xop, "l.val.bits") else x))
    pn = (nth(1, pv) if al_truthy(xa_air_opt_licm_var_p(pv)) else None)
    k = (-1 if (pn is None) else xa_air_opt_loop_param_idx(hps, pn, 0))
    pty = (None if (k < 0) else nth(1, nth(k, hps)))
    pval = al_equal(pty, "val")
    if ((k < 0) or
        (not (al_truthy(pval) or al_equal(pty, "i64"))) or
        (al_truthy(pval) and
            (not (al_equal(xop, "l.val.bits") and al_truthy(xa_air_opt_licm_tag_p(nth(2, nth(k, hps)), "fix")))))):
        return None
    else:
        u = nth(k, lp[6])
        c1 = xa_air_opt_loop_plain_step(u, pn, pval, fx)
        ov0 = (None if (numberp(c1) or (not al_truthy(pval))) else xa_air_opt_loop_ovf_step(u, lp, pn, fx))
        jv = (
            None
            if (numberp(c1) or pairp(ov0) or al_num_eq(gm, 0))
            else (
                lambda as_:
                    (
                        None
                        if (as_ is None)
                        else xa_air_opt_loop_join_iv(as_, pn, pval, lp, fx, None, None, None, {}, 0)
                    )
            )(xa_air_opt_loop_join_in_args(u, lp, fx))
        )
        c = (c1 if numberp(c1) else (nth(0, ov0) if pairp(ov0) else (nth(0, jv) if pairp(jv) else None)))
        ovp = (True if pairp(ov0) else (nth(1, jv) if pairp(jv) else None))
        rs = (nth(1, ov0) if pairp(ov0) else (nth(2, jv) if pairp(jv) else None))
        if (al_truthy(nth(9, g)) and numberp(c) and (not al_num_eq((c & al_wrap((c - 1))), 0))):
            return None
        elif numberp(c):
            return [
                k,
                pn,
                pval,
                x,
                nth(2, g),
                c,
                nth(3, g),
                nth(4, g),
                (sym("ovf") if al_truthy(ovp) else sym("add")),
                rs,
                nth(0, g),
                nth(5, g),
                nth(6, g),
                nth(7, g),
                nth(8, g),
                nth(9, g)
            ]
        else:
            return None

# Adds fresh names for the parameters or instruction destinations `ds` to the value map: returns (vmap . taken).
def xa_air_opt_loop_name_vals(ds, fx, vmap, taken):
    if (ds is None):
        return cons(vmap, taken)
    else:
        nn = xa_air_opt_licm_fresh(nth(0, head(ds)), "_lc", 0, fx[2], taken)
        return xa_air_opt_loop_name_vals(tail(ds), fx, map_put(vmap, nth(0, head(ds)), [sym("var"), nn]), map_put(taken, nn, True))

# Adds fresh names for the destinations of insts[i..n) to the value map: returns (vmap . taken).
def xa_air_opt_loop_name_insts(insts, i: int, n: int, fx, vmap, taken):
    if (i >= n):
        return cons(vmap, taken)
    else:
        r = xa_air_opt_loop_name_vals(xa_air_inst_dsts(al_vec_ref(insts, i)), fx, vmap, taken)
        return xa_air_opt_loop_name_insts(insts, al_wrap((i + 1)), n, fx, head(r), tail(r))

# Fresh block and value names for a clone of `blks` (block records): returns #(bmap vmap taken).
def xa_air_opt_loop_name_blks(blks, fx, sfx, bmap, vmap, taken):
    if (blks is None):
        return [bmap, vmap, taken]
    else:
        blk = head(blks)
        bn = xa_air_opt_loop_fresh_blk(xa_air_blk_name(blk), sfx, 0, fx[1], taken)
        r1 = xa_air_opt_loop_name_vals(xa_air_blk_params(blk), fx, vmap, map_put(taken, bn, True))
        insts = xa_air_blk_insts(blk)
        r2 = xa_air_opt_loop_name_insts(insts, 0, al_len(insts), fx, head(r1), tail(r1))
        return xa_air_opt_loop_name_blks(tail(blks), fx, sfx, map_put(bmap, xa_air_blk_name(blk), bn), head(r2), tail(r2))

# Destinations or parameters renamed through the value map.
def xa_air_opt_loop_ren_ds(ds, vmap, acc):
    if (ds is None):
        return reverse(acc)
    else:
        d = head(ds)
        return xa_air_opt_loop_ren_ds(tail(ds), vmap, cons((cons(nth(1, vmap.get(nth(0, d))), tail(d)) if (nth(0, d) in vmap) else d), acc))

# Block parameters renamed through the value map, their `len-of` facts rewritten too.
def xa_air_opt_loop_ren_params(ps, vmap, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        nn = (nth(1, vmap.get(nth(0, p))) if (nth(0, p) in vmap) else nth(0, p))
        return xa_air_opt_loop_ren_params(tail(ps), vmap, cons(
            (
                [nn, nth(1, p), xa_air_opt_subst_facts(nth(2, p), vmap, None)]
                if pairp(tail(tail(p)))
                else cons(nn, tail(p))
            ),
            acc
        ))

# Instructions of a cloned block: operands substituted and destinations renamed.
def xa_air_opt_loop_ren_insts(insts, i: int, n: int, vmap, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = xa_air_opt_subst_inst(al_vec_ref(insts, i), vmap)
        return xa_air_opt_loop_ren_insts(insts, al_wrap((i + 1)), n, vmap, cons(
            xa_air_mk_inst(
                xa_air_opt_loop_ren_ds(xa_air_inst_dsts(ins), vmap, None),
                xa_air_inst_op(ins),
                xa_air_inst_args(ins),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# Clone of one block under (bmap vmap): renamed parameters, instructions, edge arguments and in-loop targets.
def xa_air_opt_loop_clone_blk(blk, bmap, vmap):
    insts = xa_air_blk_insts(blk)
    return xa_air_mk_blk(
        -1,
        bmap.get(xa_air_blk_name(blk)),
        xa_air_opt_loop_ren_params(xa_air_blk_params(blk), vmap, None),
        xa_air_opt_loop_ren_insts(insts, 0, al_len(insts), vmap, None),
        xa_air_opt_loop_rt_term(xa_air_opt_subst_term(xa_air_blk_term(blk), vmap), bmap, None, None),
        xa_air_blk_attrs(blk)
    )

# Clones the blocks `blks`: returns #(new-blocks bmap vmap taken), new blocks in the order of `blks`.
def xa_air_opt_loop_clone(blks, fx, sfx, taken):
    nm = xa_air_opt_loop_name_blks(blks, fx, sfx, {}, {}, taken)
    return [xa_air_opt_loop_clone_list(blks, nm[0], nm[1], None), nm[0], nm[1], nm[2]]

# Tail-recursive list loop of xa-air-opt-loop-clone.
def xa_air_opt_loop_clone_list(blks, bmap, vmap, acc):
    if (blks is None):
        return reverse(acc)
    else:
        return xa_air_opt_loop_clone_list(tail(blks), bmap, vmap, cons(xa_air_opt_loop_clone_blk(head(blks), bmap, vmap), acc))

# Current block records of `bids` from the working replacement map `rm` (falling back to the original blocks).
def xa_air_opt_loop_cur_blks(bids, rm, blocks, acc):
    if (bids is None):
        return reverse(acc)
    else:
        return xa_air_opt_loop_cur_blks(tail(bids), rm, blocks, cons((rm.get(head(bids)) if (head(bids) in rm) else al_vec_ref(blocks, head(bids))), acc))

# Replaces, in a block list, the block named `name` by the block record `nblk`.
def xa_air_opt_loop_replace_named(blks, name, nblk, acc):
    if (blks is None):
        return reverse(acc)
    elif al_equal(xa_air_blk_name(head(blks)), name):
        return xa_air_opt_loop_replace_named(tail(blks), name, nblk, cons(nblk, acc))
    else:
        return xa_air_opt_loop_replace_named(tail(blks), name, nblk, cons(head(blks), acc))

# Block named `name` in a block list, or nil.
def xa_air_opt_loop_find_named(blks, name):
    if (blks is None):
        return None
    elif al_equal(xa_air_blk_name(head(blks)), name):
        return head(blks)
    else:
        return xa_air_opt_loop_find_named(tail(blks), name)

# Dispatch skeleton #(dname dparams am taken): fresh copies of the header parameters (facts kept) mapping each header
# parameter name to its copy.
def xa_air_opt_loop_disp(lp, fx, taken):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    dn = xa_air_opt_loop_fresh_blk(lp[5], "_lvd", 0, fx[1], taken)
    r = xa_air_opt_loop_name_vals(hps, fx, {}, map_put(taken, dn, True))
    dps = xa_air_opt_loop_ren_params(hps, head(r), None)
    return [dn, dps, xa_air_opt_loop_am_from(hps, xa_air_opt_loop_param_vars(dps, None), {}), tail(r)]

# New function from the original blocks with replacements `rm` (id -> block) and appended blocks `extra`; the
# preheader's edge to the header is redirected to the block named `dname`.
def xa_air_opt_loop_assemble(fn, fx, lp, rm, extra, dname):
    pre = lp[4]
    pblk = (rm.get(pre) if (pre in rm) else al_vec_ref(fx[0], pre))
    rm2 = map_put(rm, pre, xa_air_opt_loop_retarget(pblk, map_put({}, lp[5], dname), None, None))
    return xa_air_opt_rebuild_fn(
        fn,
        xa_air_list_to_vec(xa_air_opt_loop_blk_list(fx[0], 0, al_len(fx[0]), rm2, extra, None))
    )

# Tail-recursive block list builder of xa-air-opt-loop-assemble.
def xa_air_opt_loop_blk_list(blocks, i: int, n: int, rm, extra, acc):
    if (i >= n):
        return xa_rev_prepend(acc, extra)
    else:
        return xa_air_opt_loop_blk_list(blocks, al_wrap((i + 1)), n, rm, extra, cons((rm.get(i) if (i in rm) else al_vec_ref(blocks, i)), acc))

# Dispatch block from a skeleton, the materialization state's instructions and a terminator.
def xa_air_opt_loop_disp_blk(dk, ms, term):
    return xa_air_mk_blk(-1, dk[0], dk[1], xa_air_list_to_vec(reverse(ms[0])), term, None)

# Entry IV value B0 at the dispatch block: the raw bits of the entry operand of a tagged IV, the operand otherwise.
def xa_air_opt_loop_b0(iv, dk, ms, fx):
    a0 = dk[2].get(iv[1])
    if al_truthy(iv[2]):
        return xa_air_opt_loop_emit(ms, "lv_b0", "i64", "l.val.bits", [a0], fx)
    else:
        return cons(a0, ms)

# Conjunction of `b1` operands as one `b1` value: zero-extended, and-ed (xa-air-opt-loop-fold), compared with 0.
# Returns (operand . state).
def xa_air_opt_loop_all(cs, ms, fx):
    if (tail(cs) is None):
        return cons(head(cs), ms)
    else:
        a = xa_air_opt_loop_fold("l.and", cs, ms, fx)
        return xa_air_opt_loop_emit(tail(a), "lv_ok", "b1", "l.ne", [head(a), [sym("imm-i"), 0]], fx)

# Bitwise `op` (`l.and` or `l.or`) of the zero-extended `b1` operands `cs` (duplicates once) as one `i64` operand, each
# extension and fold step placed right after the instruction of state `ms` that defines its operand (operands defined
# outside `ms` fold first). Every flag of a dispatch then dies where it is made instead of all of them staying live,
# and spilled, until one chain at the end; the value is the same (`and` / `or` are associative, commutative and
# idempotent). Returns (operand . state).
def xa_air_opt_loop_fold(op, cs, ms, fx):
    defs = xa_air_opt_loop_fold_defs(ms[0], {})
    s0 = xa_air_opt_loop_fold_outs(op, cs, defs, {}, cons(None, [None, ms[1], ms[2]]), fx)
    return xa_air_opt_loop_fold_walk(op, reverse(ms[0]), xa_air_opt_loop_fold_pend(cs, defs, {}), head(s0), tail(s0), fx)

# Map of every destination name of the instructions `insts`.
def xa_air_opt_loop_fold_defs(insts, m):
    if (insts is None):
        return m
    else:
        return xa_air_opt_loop_fold_defs(tail(insts), xa_air_opt_loop_fold_ds(xa_air_inst_dsts(head(insts)), m))

# The map `m` with the names of destinations `ds` added.
def xa_air_opt_loop_fold_ds(ds, m):
    if (ds is None):
        return m
    else:
        return xa_air_opt_loop_fold_ds(tail(ds), map_put(m, nth(0, head(ds)), True))

# Map of the variable operands of `cs` that `defs` defines (folded during the walk).
def xa_air_opt_loop_fold_pend(cs, defs, m):
    if (cs is None):
        return m
    elif (al_truthy(xa_air_opt_licm_var_p(head(cs))) and (nth(1, head(cs)) in defs)):
        return xa_air_opt_loop_fold_pend(tail(cs), defs, map_put(m, nth(1, head(cs)), True))
    else:
        return xa_air_opt_loop_fold_pend(tail(cs), defs, m)

# Folds the operands of `cs` that `defs` does not define (each distinct one once, `seen` by text) into the pair
# (acc . state), acc nil before the first. Returns the pair.
def xa_air_opt_loop_fold_outs(op, cs, defs, seen, s, fx):
    if (cs is None):
        return s
    elif ((str(head(cs)) in seen) or
        (al_truthy(xa_air_opt_licm_var_p(head(cs))) and (nth(1, head(cs)) in defs))):
        return xa_air_opt_loop_fold_outs(op, tail(cs), defs, seen, s, fx)
    else:
        return xa_air_opt_loop_fold_outs(op, tail(cs), defs, map_put(seen, str(head(cs)), True), xa_air_opt_loop_fold_one(op, head(cs), head(s), tail(s), fx), fx)

# Zero-extension of `c` folded into `acc` (nil: the extension itself becomes the accumulator). Returns (acc . state).
def xa_air_opt_loop_fold_one(op, c, acc, ms, fx):
    z = xa_air_opt_loop_emit(ms, "lv_z", "i64", "l.zext", [[sym("imm-type"), "i64"], c], fx)
    if (acc is None):
        return z
    else:
        return xa_air_opt_loop_emit(tail(z), ("lv_a" if al_equal(op, "l.and") else "lv_or"), "i64", op, [acc, head(z)], fx)

# Forward walk of xa-air-opt-loop-fold over the instructions `insts` in order: each is re-emitted, then every pending
# flag among its destinations is folded once. Returns (acc . state).
def xa_air_opt_loop_fold_walk(op, insts, pend, acc, ms, fx):
    if (insts is None):
        return cons(acc, ms)
    else:
        r = xa_air_opt_loop_fold_dsts(op, xa_air_inst_dsts(head(insts)), pend, acc, [cons(head(insts), ms[0]), ms[1], ms[2]], fx)
        return xa_air_opt_loop_fold_walk(op, tail(insts), r[0], r[1], r[2], fx)

# Folds the pending flags among destinations `ds` (removing them from `pend`): returns #(pend acc state).
def xa_air_opt_loop_fold_dsts(op, ds, pend, acc, ms, fx):
    if (ds is None):
        return [pend, acc, ms]
    elif (nth(0, head(ds)) in pend):
        f = xa_air_opt_loop_fold_one(op, [sym("var"), nth(0, head(ds))], acc, ms, fx)
        return xa_air_opt_loop_fold_dsts(op, tail(ds), map_del(pend, nth(0, head(ds))), head(f), tail(f), fx)
    else:
        return xa_air_opt_loop_fold_dsts(op, tail(ds), pend, acc, ms, fx)

# True when every latch block in `latches` passes `(var pname)` unchanged at parameter index `k` of header `hname`.
def xa_air_opt_loop_all_latches_inv_p(latches, hname, pname, k: int, blocks):
    if (latches is None):
        return True
    else:
        al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, head(latches)), hname)
        if ((not al_eq(al, sym("no"))) and
            (k < xa_list_len(al)) and
            al_equal(nth(k, al), [sym("var"), pname])):
            return xa_air_opt_loop_all_latches_inv_p(tail(latches), hname, pname, k, blocks)
        else:
            return None

# Common variable name passed at parameter index `k` by all outside predecessors `outs` into `hname`, or nil.
def xa_air_opt_loop_outs_same_var(outs, hname, k: int, blocks, cur):
    if (outs is None):
        return cur
    else:
        al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, head(outs)), hname)
        a = (nth(k, al) if ((not al_eq(al, sym("no"))) and (k < xa_list_len(al))) else None)
        if (al_truthy(xa_air_opt_licm_var_p(a)) and ((cur is None) or al_equal(cur, nth(1, a)))):
            return xa_air_opt_loop_outs_same_var(tail(outs), hname, k, blocks, nth(1, a))
        else:
            return None

# True when fact `f` is already present in `facts`.
def xa_air_opt_loop_fact_mem_p(f, facts):
    if (facts is None):
        return None
    elif al_equal(head(facts), f):
        return True
    else:
        return xa_air_opt_loop_fact_mem_p(f, tail(facts))

# Merges propagatable facts (`fix`, `kind`, and dominating `len-of`) from `src-facts` into `dst-facts`.
def xa_air_opt_loop_merge_facts(src_facts, dst_facts, pty, h, fx, changed):
    if (src_facts is None):
        return cons(dst_facts, changed)
    else:
        f = head(src_facts)
        ok = (None if al_truthy(xa_air_opt_loop_fact_mem_p(f, dst_facts)) else (True if (al_equal(pty, "val") and al_equal(str(f), "fix")) else (True if (al_equal(pty, "val") and pairp(f) and al_equal(str(head(f)), "kind")) else ((
            lambda vb:
                (xa_air_v_dom_p(vb, h, fx[5]) if numberp(vb) else None)
        )(xa_air_opt_loop_dblk(nth(1, f), fx)) if (al_equal(pty, "i64") and pairp(f) and al_equal(str(head(f)), "len-of") and pairp(tail(f))) else None))))
        return xa_air_opt_loop_merge_facts(tail(src_facts), (cons(f, dst_facts) if al_truthy(ok) else dst_facts), pty, h, fx, (changed if al_truthy(changed) else ok))

# Propagates invariant facts into the parameters of one loop header `h`: returns (new-params extra-fm changed-p).
def xa_air_opt_loop_prop_params(ps, k: int, h, hname, latches, outs, fx, fm, acc, changed):
    if (ps is None):
        return [reverse(acc), fm, changed]
    else:
        p = head(ps)
        pn = nth(0, p)
        pty = nth(1, p)
        pfs = (nth(2, p) if pairp(tail(tail(p))) else None)
        src = (
            xa_air_opt_loop_outs_same_var(outs, hname, k, fx[0], None)
            if ((al_equal(pty, "val") or al_equal(pty, "i64")) and
                al_truthy(xa_air_opt_loop_all_latches_inv_p(latches, hname, pn, k, fx[0])))
            else None
        )
        sfs = (None if (src is None) else (fm.get(src) if (src in fm) else xa_air_opt_licm_facts_of(src, fx[2])))
        mg = (cons(pfs, None) if (sfs is None) else xa_air_opt_loop_merge_facts(sfs, pfs, pty, h, fx, None))
        np = ([pn, pty, head(mg)] if al_truthy(tail(mg)) else p)
        fm2 = (map_put(fm, pn, head(mg)) if al_truthy(tail(mg)) else fm)
        return xa_air_opt_loop_prop_params(tail(ps), al_wrap((k + 1)), h, hname, latches, outs, fx, fm2, cons(np, acc), (changed if al_truthy(changed) else tail(mg)))

# Walks RPO headers (outer before inner) propagating invariant `kind`, `fix` and `len-of` facts across nested loops.
def xa_air_opt_loop_prop_hdrs(rpo, fx, rm, fm, changed):
    if (rpo is None):
        return cons(rm, changed)
    else:
        h = head(rpo)
        if (not (h in fx[6])):
            return xa_air_opt_loop_prop_hdrs(tail(rpo), fx, rm, fm, changed)
        else:
            blocks = fx[0]
            latches = fx[6].get(h)
            body = xa_air_opt_licm_body_wl(latches, map_put({}, h, True), fx[3], fx[7])
            outs = xa_air_opt_licm_outside_preds(fx[3].get(h), body, None)
            hblk = al_vec_ref(blocks, h)
            res = (
                None
                if (outs is None)
                else xa_air_opt_loop_prop_params(xa_air_blk_params(hblk), 0, h, xa_air_blk_name(hblk), latches, outs, fx, fm, None, None)
            )
            if ((not (res is None)) and al_truthy(nth(2, res))):
                h2 = xa_air_mk_blk(
                    h,
                    xa_air_blk_name(hblk),
                    nth(0, res),
                    xa_air_blk_insts(hblk),
                    xa_air_blk_term(hblk),
                    xa_air_blk_attrs(hblk)
                )
                return xa_air_opt_loop_prop_hdrs(tail(rpo), fx, map_put(rm, h, h2), nth(1, res), True)
            else:
                return xa_air_opt_loop_prop_hdrs(tail(rpo), fx, rm, (fm if (res is None) else nth(1, res)), changed)

# Propagates invariant vector/string `kind`, `fix`, and dominating `len-of` facts across the nested loop headers of
# `fn`, given its already built (non-nil) function context `fx`.
def xa_air_opt_loop_prop_facts_fx(fn, fx):
    r = xa_air_opt_loop_prop_hdrs(fx[4], fx, {}, {}, None)
    if (not al_truthy(tail(r))):
        return fn
    else:
        return xa_air_opt_opt_rebuild_or_noop(fn, fx, head(r))

# Rebuilds `fn` from `fx` with replaced blocks `rm`.
def xa_air_opt_opt_rebuild_or_noop(fn, fx, rm):
    return xa_air_opt_rebuild_fn(
        fn,
        xa_air_list_to_vec(xa_air_opt_loop_blk_list(fx[0], 0, al_len(fx[0]), rm, None, None))
    )

# True when operand `a` is the untagged IV `u`: `(l.sar X 3)` for a tagged IV, `(var pn)` otherwise.
def xa_air_opt_loop_u_p(a, pn, pval, fx):
    if al_truthy(pval):
        return (
            (
                xa_air_opt_loop_x_p(nth(0, xa_air_opt_loop_def_args(a, fx)), pn, True, fx)
                if al_equal(nth(1, xa_air_opt_loop_def_args(a, fx)), [sym("imm-i"), 3])
                else None
            )
            if al_equal(xa_air_opt_loop_def_op(a, fx), "l.sar")
            else None
        )
    else:
        return al_equal(a, [sym("var"), pn])

# True when operand `k` is a loop-invariant `i64` constant or variable.
def xa_air_opt_loop_inv_i64_p(k, lp, fx):
    return (
        True
        if numberp(xa_air_opt_loop_imm(k))
        else (
            (
                xa_air_opt_loop_inv_p(k, lp, fx)
                if al_equal(xa_air_opt_licm_type_of(nth(1, k), fx[2]), "i64")
                else None
            )
            if al_truthy(xa_air_opt_licm_var_p(k))
            else None
        )
    )

# Linear form (s S ts c), S dropped when s = 0, or nil past the small ranges the dispatch assumes (|s|, |k| <= 2^20,
# |c| <= 2^32, at most 4 terms).
def xa_air_opt_loop_lin_mk(s: int, sv, ts, c: int):
    if ((s > 1048576) or
        (s < -1048576) or
        (c > 4294967296) or
        (c < -4294967296) or
        (xa_list_len(ts) > 4) or
        (not al_truthy(xa_air_opt_loop_lin_small_p(ts)))):
        return None
    else:
        return [s, (None if al_num_eq(s, 0) else sv), ts, c]

# True when every term coefficient of `ts` lies in -2^20..2^20.
def xa_air_opt_loop_lin_small_p(ts):
    if (ts is None):
        return True
    elif ((head(head(ts)) > 1048576) or (head(head(ts)) < -1048576)):
        return None
    else:
        return xa_air_opt_loop_lin_small_p(tail(ts))

# Term list `ts` with `(k . a)` added: k joins the coefficient of an equal operand (a zero sum drops the term).
def xa_air_opt_loop_lin_t1(ts, k: int, a, acc):
    if (ts is None):
        if al_num_eq(k, 0):
            return reverse(acc)
        else:
            return reverse(cons(cons(k, a), acc))
    elif al_equal(tail(head(ts)), a):
        return xa_rev_prepend(
            acc,
            (
                tail(ts)
                if al_num_eq(al_wrap((k + head(head(ts)))), 0)
                else cons(cons(al_wrap((k + head(head(ts)))), a), tail(ts))
            )
        )
    else:
        return xa_air_opt_loop_lin_t1(tail(ts), k, a, cons(head(ts), acc))

# Term list `ts` plus every term of `us` scaled by `k`.
def xa_air_opt_loop_lin_ts(ts, us, k: int):
    if (us is None):
        return ts
    else:
        return xa_air_opt_loop_lin_ts(xa_air_opt_loop_lin_t1(ts, al_wrap((k * head(head(us)))), tail(head(us)), None), tail(us), k)

# Linear form l1 + k*l2 (|k| at most 2^20), or nil when either is nil or both scale the base by different strides.
def xa_air_opt_loop_lin_add(l1, l2, k: int):
    if ((l1 is None) or
        (l2 is None) or
        ((not al_num_eq(nth(0, l1), 0)) and
            (not al_num_eq(nth(0, l2), 0)) and
            (not al_equal(nth(1, l1), nth(1, l2))))):
        return None
    else:
        return xa_air_opt_loop_lin_mk(al_wrap((nth(0, l1) + al_wrap((k * nth(0, l2))))), (nth(1, l2) if al_num_eq(nth(0, l1), 0) else nth(1, l1)), xa_air_opt_loop_lin_ts(nth(2, l1), nth(2, l2), k), al_wrap((nth(3, l1) + al_wrap((k * nth(3, l2))))))

# Form (s y nil 0) when `l` is a pure multiple (s nil nil 0) of the base and `y` an invariant `i64` operand, else nil.
def xa_air_opt_loop_lin_str(l, y, lp, fx):
    if (pairp(l) and
        (not al_num_eq(nth(0, l), 0)) and
        (nth(1, l) is None) and
        (nth(2, l) is None) and
        al_num_eq(nth(3, l), 0) and
        al_truthy(xa_air_opt_loop_inv_i64_p(y, lp, fx))):
        return [nth(0, l), y, None, 0]
    else:
        return None

# Linear form (s S ts c) of `i64` operand `a` over IV base B (`b` 'u: untagged, 'x: raw tagged bits): s*B (times the
# invariant stride S) + sum of k*t over the invariant terms (k . t) of ts + c, through sums, differences, shifts,
# disjoint-bit `l.or`, and constant multiples, and a pure multiple of B times one invariant operand; else nil.
def xa_air_opt_loop_lin(a, b, lp, iv, fx, d: int):
    op = xa_air_opt_loop_def_op(a, fx)
    args = xa_air_opt_loop_def_args(a, fx)
    x = nth(0, args)
    y = nth(1, args)
    ky = xa_air_opt_loop_imm(y)
    kx = xa_air_opt_loop_imm(x)
    ka = xa_air_opt_loop_imm(a)
    if numberp(ka):
        return xa_air_opt_loop_lin_mk(0, None, None, ka)
    elif al_truthy((
        xa_air_opt_loop_u_p(a, iv[1], iv[2], fx)
        if al_eq(b, sym("u"))
        else xa_air_opt_loop_x_p(a, iv[1], True, fx)
    )):
        return [1, None, None, 0]
    elif al_truthy(xa_air_opt_loop_inv_i64_p(a, lp, fx)):
        return [0, None, [cons(1, a)], 0]
    elif ((d > 8) or (not al_num_eq(xa_list_len(args), 2))):
        return None
    elif (al_equal(op, "l.add") or al_equal(op, "l.sub")):
        return xa_air_opt_loop_lin_add(xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), (1 if al_equal(op, "l.add") else -1))
    elif (al_equal(op, "l.or") and numberp(ky) and al_truthy(xa_air_opt_or_disjoint_p(x, ky, fx))):
        return xa_air_opt_loop_lin_add(xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), xa_air_opt_loop_lin_mk(0, None, None, ky), 1)
    elif (al_equal(op, "l.or") and numberp(kx) and al_truthy(xa_air_opt_or_disjoint_p(y, kx, fx))):
        return xa_air_opt_loop_lin_add(xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), xa_air_opt_loop_lin_mk(0, None, None, kx), 1)
    elif (al_equal(op, "l.shl") and numberp(ky) and (ky >= 0) and (ky <= 20)):
        return xa_air_opt_loop_lin_add([0, None, None, 0], xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), al_wrap((1 << (ky & 63))))
    elif (not al_equal(op, "l.mul")):
        return None
    elif (numberp(ky) and (ky <= 1048576) and (ky >= -1048576)):
        return xa_air_opt_loop_lin_add([0, None, None, 0], xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), ky)
    elif (numberp(kx) and (kx <= 1048576) and (kx >= -1048576)):
        return xa_air_opt_loop_lin_add([0, None, None, 0], xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), kx)
    else:
        s1 = xa_air_opt_loop_lin_str(xa_air_opt_loop_lin1(x, b, lp, iv, fx, d), y, lp, fx)
        if (s1 is None):
            return xa_air_opt_loop_lin_str(xa_air_opt_loop_lin1(y, b, lp, iv, fx, d), x, lp, fx)
        else:
            return s1

# Linear form (xa-air-opt-loop-lin) of the subexpression `a` one level deeper.
def xa_air_opt_loop_lin1(a, b, lp, iv, fx, d: int):
    return xa_air_opt_loop_lin(a, b, lp, iv, fx, al_wrap((d + 1)))

# Index spec (l base sar) of bounds-check index `i`: its linear form (xa-air-opt-loop-lin) over the untagged IV
# ('u), or for a tagged IV over its raw bits ('x), inside `(l.sar W 3)` (sar t) or raw (checked against the length
# shifted left by 3); else nil.
def xa_air_opt_loop_idx(i, lp, iv, fx):
    l = xa_air_opt_loop_lin(i, sym("u"), lp, iv, fx, 0)
    su = (xa_air_opt_loop_idx_sar_u(i, iv, fx) if al_truthy(iv[2]) else None)
    sa = xa_air_opt_loop_def_args(i, fx)
    if (not (l is None)):
        return [l, sym("u"), None]
    elif (not (su is None)):
        return [su, sym("u"), None]
    elif (not al_truthy(iv[2])):
        return None
    elif (al_equal(xa_air_opt_loop_def_op(i, fx), "l.sar") and al_equal(nth(1, sa), [sym("imm-i"), 3])):
        w = xa_air_opt_loop_lin(head(sa), sym("x"), lp, iv, fx, 0)
        if (w is None):
            return None
        else:
            return [w, sym("x"), True]
    else:
        w = xa_air_opt_loop_lin(i, sym("x"), lp, iv, fx, 0)
        if (w is None):
            return None
        else:
            return [w, sym("x"), None]

# Bounds check `(bid cname n-opnd spec)` of body block `b`: it ends in `br (l.ult I N) ...` defined in b, with I an
# index of spec xa-air-opt-loop-idx (not a negative constant, which always wraps from the end) and N an invariant
# length operand; else nil.
def xa_air_opt_loop_check(b, lp, iv, fx):
    term = xa_air_blk_term(al_vec_ref(fx[0], b))
    args = (None if (term is None) else xa_air_term_args(term))
    c = (
        nth(0, args)
        if ((not (term is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
            al_num_eq(xa_list_len(args), 3) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, args))))
        else None
    )
    cop = (
        xa_air_opt_loop_def_op(c, fx)
        if ((not (c is None)) and al_equal(xa_air_opt_loop_dblk(nth(1, c), fx), b))
        else ""
    )
    ca = (
        xa_air_opt_loop_def_args(c, fx)
        if (al_equal(cop, "l.ult") or al_equal(cop, "l.ule"))
        else None
    )
    n = (nth(1, ca) if pairp(ca) else None)
    k0 = (xa_air_opt_loop_imm(nth(0, ca)) if (al_equal(cop, "l.ule") and pairp(ca)) else None)
    sp = (None if (not pairp(ca)) else (xa_air_opt_loop_idx(nth(0, ca), lp, iv, fx) if al_equal(cop, "l.ult") else ([[0, None, None, al_wrap((k0 - 1))], sym("u"), None] if (numberp(k0) and (k0 >= 1) and (k0 <= 15)) else None)))
    n_ok = al_or(
        (
            (
                xa_air_opt_loop_inv_p(n, lp, fx)
                if al_truthy(xa_air_opt_loop_len_opnd_p(n, lp, fx, (1 if al_equal(cop, "l.ule") else 0)))
                else None
            )
            if al_truthy(xa_air_opt_licm_var_p(n))
            else None
        ),
        lambda: (
            (lambda kn: (numberp(kn) and al_bool((kn > 0))))(xa_air_opt_loop_imm(n))
            if al_equal(cop, "l.ult")
            else None
        )
    )
    if ((not (sp is None)) and
        al_truthy(n_ok) and
        ((not al_num_eq(nth(0, head(sp)), 0)) or pairp(nth(2, head(sp))) or (nth(3, head(sp)) >= 0))):
        return [b, nth(1, c), n, sp]
    else:
        return None

# Bounds checks of the non-cold body blocks `bids` past the guard (dominated by its continuing arm, so the IV stays
# below its limit there), at most 64. Cold negative-index wraparound blocks (e.g. `i + len <u len`) are skipped so
# they never pollute the fast-path dispatch conjunction.
def xa_air_opt_loop_checks(bids, lp, iv, fx, acc):
    if ((bids is None) or (xa_list_len(acc) >= 64)):
        return reverse(acc)
    elif (al_num_eq(head(bids), lp[0]) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(fx[0], head(bids))), "cold")) or
        (not al_truthy(xa_air_v_dom_p(fx[1].get(nth(1, iv[6])), head(bids), fx[5])))):
        return xa_air_opt_loop_checks(tail(bids), lp, iv, fx, acc)
    else:
        ck = xa_air_opt_loop_check(head(bids), lp, iv, fx)
        return xa_air_opt_loop_checks(tail(bids), lp, iv, fx, (acc if (ck is None) else cons(ck, acc)))

# Appends `(= (fresh dty) (op args...))` to the dispatch state #(good bad ms): returns (operand . state).
def xa_air_opt_loop_semit(st, base, dty, op, args, fx):
    e = xa_air_opt_loop_emit(st[2], base, dty, op, args, fx)
    return cons(head(e), [st[0], st[1], tail(e)])

# Emits the test `(op a b)` into the dispatch state, its result joining the terms that must hold: returns the state.
def xa_air_opt_loop_good(op, a, b, st, fx):
    e = xa_air_opt_loop_semit(st, "lv_c", "b1", op, [a, b], fx)
    return [cons(head(e), tail(e)[0]), tail(e)[1], tail(e)[2]]

# Emits `(op a b)` with its signed-overflow flag (op `l.add.ovf`, `l.sub.ovf` or `l.mul.ovf`), the flag joining the
# terms that must not hold: returns (result . state). Adding a zero constant emits nothing.
def xa_air_opt_loop_ovf(op, a, b, st, fx):
    if (al_equal(op, "l.add.ovf") and al_equal(b, [sym("imm-i"), 0])):
        return cons(a, st)
    else:
        e = xa_air_opt_loop_emit2(st[2], "lv_r", "i64", "lv_o", "b1", op, [a, b], fx)
        return cons(nth(0, e), [st[0], cons(nth(1, e), st[1]), nth(2, e)])

# Adds one term holding when no overflow flag of the state's `bad` list is set: returns the state (nil stays nil).
def xa_air_opt_loop_nobad(st, fx):
    if ((st is None) or (st[1] is None)):
        return st
    else:
        o = xa_air_opt_loop_fold("l.or", st[1], st[2], fx)
        e = xa_air_opt_loop_emit(tail(o), "lv_nov", "b1", "l.eq", [head(o), [sym("imm-i"), 0]], fx)
        return [cons(head(e), st[0]), None, tail(e)]

# Effective exclusive IV limit L': L, else L - k (+ 1 when inclusive), wrapping for the short-trip test; with `ck` it
# and L + c are redone overflow-checked, so `X + k` never wraps below L' + c. A constant L' is folded only inside the
# fixnum range the compiler computes in. Returns (limit . state), or nil for a BigInt L or an out-of-range constant.
def xa_air_opt_loop_leff(iv, l, st, fx, ck):
    k = iv[14]
    incl = iv[13]
    lv = xa_air_opt_loop_imm(l)
    if (al_num_eq(k, 0) and (not al_truthy(incl))):
        return cons(l, st)
    elif numberp(lv):
        if ((lv < al_wrap((-1152921504606846976 + k))) or
            (al_truthy(incl) and al_num_eq(k, 0) and al_num_eq(lv, 1152921504606846975))):
            return None
        else:
            return cons([sym("imm-i"), al_wrap((al_wrap((lv - k)) + (1 if al_truthy(incl) else 0)))], st)
    elif (not al_truthy(xa_air_opt_licm_var_p(l))):
        return None
    else:
        lk = (
            cons(l, st)
            if al_num_eq(k, 0)
            else xa_air_opt_loop_op2(ck, "l.sub", l, [sym("imm-i"), k], st, fx)
        )
        li = (
            xa_air_opt_loop_op2(ck, "l.add", head(lk), [sym("imm-i"), 1], tail(lk), fx)
            if al_truthy(incl)
            else lk
        )
        if al_truthy(ck):
            return cons(head(li), tail(xa_air_opt_loop_ovf("l.add.ovf", l, [sym("imm-i"), iv[5]], tail(li), fx)))
        else:
            return li

# `(op a b)` into the dispatch state: overflow-checked (xa-air-opt-loop-ovf) when `ck`, else wrapping.
def xa_air_opt_loop_op2(ck, op, a, b, st, fx):
    if al_truthy(ck):
        return xa_air_opt_loop_ovf((op + ".ovf"), a, b, st, fx)
    else:
        return xa_air_opt_loop_semit(st, "lv_le", "i64", op, [a, b], fx)

# Materialized terms ((k . operand) ...) of the term list `ts` at the dispatch: (terms . state), or nil.
def xa_air_opt_loop_mat_ts(ts, lp, fx, am, ms, acc):
    if (ts is None):
        return cons(reverse(acc), ms)
    else:
        r = xa_air_opt_loop_mat(tail(head(ts)), lp, fx, am, ms, 0)
        if (r is None):
            return None
        else:
            return xa_air_opt_loop_mat_ts(tail(ts), lp, fx, am, tail(r), cons(cons(head(head(ts)), head(r)), acc))

# Group list `gs` of (key cmin cmax) with the constant `c` joined to the group of `key` (a new one when absent).
def xa_air_opt_loop_gput(gs, key, c: int, acc):
    if (gs is None):
        return reverse(cons([key, c, c], acc))
    elif al_equal(head(head(gs)), key):
        g = head(gs)
        return xa_rev_prepend(
            acc,
            cons([key, (c if (c < nth(1, g)) else nth(1, g)), (c if (c > nth(2, g)) else nth(2, g))], tail(gs))
        )
    else:
        return xa_air_opt_loop_gput(tail(gs), key, c, cons(head(gs), acc))

# Dispatch groups (key cmin cmax) of the checks `cks`: checks of one length N whose indices differ only in c share
# the key (N base sar s S terms) of materialized operands. Returns (groups . ms), or nil.
def xa_air_opt_loop_groups(cks, lp, fx, am, ms, acc):
    if (cks is None):
        return cons(acc, ms)
    else:
        sp = nth(3, head(cks))
        l = nth(0, sp)
        rn = xa_air_opt_loop_mat(nth(2, head(cks)), lp, fx, am, ms, 0)
        rs = (
            rn
            if ((rn is None) or (nth(1, l) is None))
            else xa_air_opt_loop_mat(nth(1, l), lp, fx, am, tail(rn), 0)
        )
        rt = (None if (rs is None) else xa_air_opt_loop_mat_ts(nth(2, l), lp, fx, am, tail(rs), None))
        if (rt is None):
            return None
        else:
            return xa_air_opt_loop_groups(tail(cks), lp, fx, am, tail(rt), xa_air_opt_loop_gput(acc, [head(rn), nth(1, sp), nth(2, sp), nth(0, l), (None if (nth(1, l) is None) else head(rs)), head(rt)], nth(3, l), None))

# Sum of the materialized terms `ts` ((k . operand) ...) added to operand `acc` (nil when none yet), overflow-checked:
# returns (operand-or-nil . state).
def xa_air_opt_loop_tsum(ts, acc, st, fx):
    if (ts is None):
        return cons(acc, st)
    else:
        p = (
            cons(tail(head(ts)), st)
            if al_num_eq(head(head(ts)), 1)
            else xa_air_opt_loop_ovf("l.mul.ovf", tail(head(ts)), [sym("imm-i"), head(head(ts))], st, fx)
        )
        s = (p if (acc is None) else xa_air_opt_loop_ovf("l.add.ovf", acc, head(p), tail(p), fx))
        return xa_air_opt_loop_tsum(tail(ts), head(s), tail(s), fx)

# Group endpoint s*W + T + c (W the IV endpoint already times the stride, T the term sum or nil), shifted right by 3
# under `sar`, overflow-checked: returns (operand . state), an immediate when s = 0 and T is nil.
def xa_air_opt_loop_gend(w, s: int, tt, c: int, sar, st, fx):
    p = (
        cons((None if al_num_eq(s, 0) else w), st)
        if (al_num_eq(s, 0) or al_num_eq(s, 1))
        else xa_air_opt_loop_ovf("l.mul.ovf", w, [sym("imm-i"), s], st, fx)
    )
    q = (
        cons((tt if (head(p) is None) else head(p)), tail(p))
        if ((head(p) is None) or (tt is None))
        else xa_air_opt_loop_ovf("l.add.ovf", head(p), tt, tail(p), fx)
    )
    e = (
        cons(
            [sym("imm-i"), (c if (not al_truthy(sar)) else (-1 if (c < 0) else al_wrap((c // 8))))],
            tail(q)
        )
        if (head(q) is None)
        else xa_air_opt_loop_ovf("l.add.ovf", head(q), [sym("imm-i"), c], tail(q), fx)
    )
    if (al_truthy(sar) and (not (head(q) is None))):
        return xa_air_opt_loop_semit(tail(e), "lv_ix", "i64", "l.sar", [head(e), [sym("imm-i"), 3]], fx)
    else:
        return e

# Dispatch terms of group `g` over the IV endpoints `ep` #(b0 xhi ulo uhi): S >= 0 for a stride S, lo = s*Wlo + T +
# cmin >= 0 and hi = s*Whi + T + cmax < N (W the endpoints times S, swapped for s < 0; shifted right by 3 under sar),
# exactly the conjunction of its checks. Returns the state, or nil for a negative constant endpoint.
def xa_air_opt_loop_gcond(g, ep, st, fx):
    key = nth(0, g)
    s = nth(3, key)
    sv = nth(4, key)
    bx = al_eq(nth(1, key), sym("x"))
    st1 = (st if (sv is None) else xa_air_opt_loop_good("l.ge", sv, [sym("imm-i"), 0], st, fx))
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
    tt = xa_air_opt_loop_tsum(nth(5, key), None, tail(w1), fx)
    lo = xa_air_opt_loop_gend(head((w1 if (s < 0) else w0)), s, head(tt), nth(1, g), nth(2, key), tail(tt), fx)
    hi = xa_air_opt_loop_gend(head((w0 if (s < 0) else w1)), s, head(tt), nth(2, g), nth(2, key), tail(lo), fx)
    lv = xa_air_opt_loop_imm(head(lo))
    hv = xa_air_opt_loop_imm(head(hi))
    nv = xa_air_opt_loop_imm(nth(0, key))
    st2 = (
        tail(hi)
        if numberp(lv)
        else xa_air_opt_loop_good("l.ge", head(lo), [sym("imm-i"), 0], tail(hi), fx)
    )
    if (numberp(lv) and (lv < 0)):
        return None
    elif (numberp(hv) and numberp(nv)):
        if (hv < nv):
            return st2
        else:
            return None
    elif numberp(hv):
        return xa_air_opt_loop_good("l.gt", nth(0, key), head(hi), st2, fx)
    else:
        return xa_air_opt_loop_good("l.lt", head(hi), nth(0, key), st2, fx)

# Dispatch terms of every group: returns the state or nil.
def xa_air_opt_loop_gconds(gs, ep, st, fx):
    if ((gs is None) or (st is None)):
        return st
    else:
        return xa_air_opt_loop_gconds(tail(gs), ep, xa_air_opt_loop_gcond(head(gs), ep, st, fx), fx)

# BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < 8c`, L' of xa-air-opt-loop-leff) by the first
# True when any check in `cks` has a constant positive length immediate `(i K)`.
# local
def xa_air_opt_loop_has_clen_p(cks):
    if (cks is None):
        return None
    elif numberp(xa_air_opt_loop_imm(nth(2, head(cks)))):
        return True
    else:
        return xa_air_opt_loop_has_clen_p(tail(cks))

# True when a read-only loop (`wf` nil) merits a low short-trip cutoff (`mt = 2`): constant-length LUT checks
# where eliminating invariant string checks also unlocks LICM hoisting of the LUT decode chain.
# local
def xa_air_opt_loop_low_mt_p(cks, wf, lp, iv, fx):
    return (xa_air_opt_loop_has_clen_p(cks) if (wf is None) else None)

# Emit pure unsigned remainder `rd mod c` (`c > 1`, non-power-of-two) via Granlund-Montgomery `l.umulh`+shifts so
# exact strided BCE works on every function regardless of whether its effect set carries `div`.
# local
def xa_air_opt_loop_semit_urem(st, rd, c: int, fx):
    lp = xa_air_opt_ceil_log2_pair(c, 2, 1)
    l = head(lp)
    p_l = tail(lp)
    s = al_wrap((l - 1))
    p_s = al_div(p_l, 2)
    w64 = 18446744073709551616
    p64s = (w64 * p_s)
    r2 = (c - (p64s % c))
    nworst = ((w64 - 1) - (w64 % c))
    q = (
        (
            lambda t1:
                xa_air_opt_loop_semit(tail(t1), "lv_uq", "i64", "l.shr", [head(t1), [sym("imm-i"), s]], fx)
        )(xa_air_opt_loop_semit(st, "lv_um", "i64", "l.umulh", [rd, [sym("imm-i"), (al_div(p64s, c) + 1)]], fx))
        if ((nworst * r2) < p64s)
        else (
            lambda m1:
                (
                    lambda t1:
                        (
                            lambda t2:
                                (
                                    lambda t3:
                                        (
                                            lambda t4:
                                                xa_air_opt_loop_semit(tail(t4), "lv_uq", "i64", "l.shr", [head(t4), [sym("imm-i"), s]], fx)
                                        )(xa_air_opt_loop_semit(tail(t3), "lv_ua", "i64", "l.add", [head(t1), head(t3)], fx))
                                )(xa_air_opt_loop_semit(tail(t2), "lv_uh", "i64", "l.shr", [head(t2), [sym("imm-i"), 1]], fx))
                        )(xa_air_opt_loop_semit(tail(t1), "lv_ud", "i64", "l.sub", [rd, head(t1)], fx))
                )(xa_air_opt_loop_semit(st, "lv_um", "i64", "l.umulh", [rd, [sym("imm-i"), m1]], fx))
        )((al_div((w64 * (p_l - c)), c) + 1))
    )
    qd = xa_air_opt_loop_semit(tail(q), "lv_qd", "i64", "l.mul", [head(q), [sym("imm-i"), c]], fx)
    return xa_air_opt_loop_semit(tail(qd), "lv_rm", "i64", "l.sub", [rd, head(qd)], fx)

# BCE dispatch state `#(ok sm k ms)`: `sm` tests a short trip (`L' - B0 < mt*c`, L' of xa-air-opt-loop-leff) by the first
# `k` instructions; the IV spans B0 to its last value below L', exactly `L' - 1 - ((L' - 1 - B0) mod c)` for any
# constant positive stride c (power-of-two via bitmask, non-power-of-two via pure Granlund-Montgomery `l.umulh`),
# else `L' - 1` (tagged: & -8). `ok` conjoins `B0 < L'`, `L' + c > L'`, `B0 >= 0` and `(L' - B0) & (c - 1) = 0` under
# an `l.ne`/`l.eq` guard (`k = 0`, `incl = nil`), every group test (xa-air-opt-loop-gcond) free of signed overflow,
# and the writable plan's probes (`wf`). Returns nil when a term cannot be materialized.
def xa_air_opt_loop_bce_cond(cks, fcks, wf, lp, iv, fx, dk):
    return xa_air_opt_loop_bce_cond_ex(cks, fcks, wf, lp, iv, fx, dk, True)

def xa_air_opt_loop_bce_cond_ex(cks, fcks, wf, lp, iv, fx, dk, trap_ok):
    am = dk[2]
    pval = iv[2]
    c = iv[5]
    b0 = xa_air_opt_loop_b0_lp(lp, iv, dk, xa_air_opt_loop_ms(dk[3]), fx)
    ml = xa_air_opt_loop_mat(iv[4], lp, fx, am, tail(b0), 0)
    mt = (3 if (xa_list_len(cks) >= 4) else (2 if al_truthy(xa_air_opt_loop_low_mt_p(cks, wf, lp, iv, fx)) else 8))
    le = (None if (ml is None) else xa_air_opt_loop_leff(iv, head(ml), [None, None, tail(ml)], fx, None))
    if ((le is None) or al_truthy(xa_air_opt_loop_short_trip_p(head(le), iv, fx, c, mt))):
        return None
    else:
        lim = head(le)
        tc = xa_air_opt_loop_semit(tail(le), "lv_tc", "i64", "l.sub", [lim, head(b0)], fx)
        sm = xa_air_opt_loop_semit(tail(tc), "lv_sm", "b1", "l.lt", [head(tc), [sym("imm-i"), al_wrap((mt * c))]], fx)
        k = xa_list_len(tail(sm)[2][0])
        lc = xa_air_opt_loop_semit(xa_air_opt_loop_good("l.lt", head(b0), lim, tail(xa_air_opt_loop_leff(iv, head(ml), tail(sm), fx, True)), fx), "lv_lc", "i64", "l.add", [lim, [sym("imm-i"), c]], fx)
        s2 = xa_air_opt_loop_good("l.gt", head(lc), lim, tail(lc), fx)
        dv = (
            cons(None, s2)
            if ((not al_truthy(iv[15])) or al_num_eq(c, 1))
            else xa_air_opt_loop_semit(s2, "lv_dv", "i64", "l.and", [head(tc), [sym("imm-i"), al_wrap((c - 1))]], fx)
        )
        s3b = (
            tail(dv)
            if (head(dv) is None)
            else xa_air_opt_loop_good("l.eq", head(dv), [sym("imm-i"), 0], tail(dv), fx)
        )
        s3 = (
            xa_air_opt_loop_good("l.ge", head(b0), [sym("imm-i"), 0], s3b, fx)
            if (al_truthy(iv[15]) and (iv[13] is None) and al_num_eq(iv[14], 0))
            else s3b
        )
        lim_t0 = (
            lambda lv:
                (al_bool(al_num_eq((lv % 8), 0)) if numberp(lv) else xa_air_opt_tag0_i64_p(iv[4], fx))
        )(xa_air_opt_loop_imm(lim))
        t0_s8 = (
            (
                (
                    ((lim_t0 if al_equal(head(b0), [sym("imm-i"), 0]) else None) if al_num_eq(iv[14], 0) else None)
                    if (not al_truthy(iv[13]))
                    else None
                )
                if al_num_eq(c, 8)
                else None
            )
            if al_truthy(pval)
            else None
        )
        lm1 = (
            None
            if al_truthy(t0_s8)
            else xa_air_opt_loop_semit(s3, "lv_lm1", "i64", "l.sub", [lim, [sym("imm-i"), 1]], fx)
        )
        p2 = (
            al_bool((not al_truthy(t0_s8))) and
            (al_bool((c > 1)) and al_bool(al_num_eq((c & al_wrap((c - 1))), 0)))
        )
        np2 = (
            al_bool((not al_truthy(t0_s8))) and
            (al_bool((not al_truthy(p2))) and al_bool((c > (8 if al_truthy(pval) else 1))))
        )
        rd = (
            xa_air_opt_loop_semit(tail(lm1), "lv_rd", "i64", "l.sub", [head(lm1), head(b0)], fx)
            if (al_truthy(p2) or al_truthy(np2))
            else lm1
        )
        rm = (xa_air_opt_loop_semit(tail(rd), "lv_rm", "i64", "l.and", [head(rd), [sym("imm-i"), al_wrap((c - 1))]], fx) if al_truthy(p2) else (xa_air_opt_loop_semit_urem(tail(rd), head(rd), c, fx) if al_truthy(np2) else rd))
        xhi = (xa_air_opt_loop_semit(s3, "lv_xh", "i64", "l.sub", [lim, [sym("imm-i"), 8]], fx) if al_truthy(t0_s8) else (xa_air_opt_loop_semit(tail(rm), "lv_xh", "i64", "l.sub", [head(lm1), head(rm)], fx) if (al_truthy(p2) or al_truthy(np2)) else (xa_air_opt_loop_semit(tail(lm1), "lv_xh", "i64", "l.and", [head(lm1), [sym("imm-i"), -8]], fx) if al_truthy(pval) else lm1)))
        ulo = (
            xa_air_opt_loop_semit(tail(xhi), "lv_ul", "i64", "l.sar", [head(b0), [sym("imm-i"), 3]], fx)
            if al_truthy(pval)
            else cons(head(b0), tail(xhi))
        )
        uhi = (
            xa_air_opt_loop_semit(tail(ulo), "lv_uh", "i64", "l.sar", [head(xhi), [sym("imm-i"), 3]], fx)
            if al_truthy(pval)
            else cons(head(xhi), tail(ulo))
        )
        ep = [head(b0), head(xhi), head(ulo), head(uhi)]
        gs = xa_air_opt_loop_groups(cks, lp, fx, am, tail(uhi)[2], None)
        st0 = (
            None
            if (gs is None)
            else xa_air_opt_loop_gconds(head(gs), ep, [tail(uhi)[0], tail(uhi)[1], tail(gs)], fx)
        )
        st1 = (None if (st0 is None) else xa_air_opt_loop_ffi_conds(fcks, lp, iv, fx, am, ep, st0, {}))
        st = (None if (st1 is None) else xa_air_opt_loop_nobad(st1, fx))
        wc = (None if (st is None) else (cons(st[0], st[2]) if (wf is None) else xa_air_opt_loop_wf_conds(wf, am, st[2], st[0], fx)))
        ok = (None if (wc is None) else xa_air_opt_loop_all(head(wc), tail(wc), fx))
        if (ok is None):
            return None
        else:
            return [head(ok), head(sm), k, tail(ok)]

# The first `k` elements of `xs` and the rest: (head . tail).
def xa_air_opt_loop_split(xs, k: int, acc):
    if ((xs is None) or (k <= 0)):
        return cons(reverse(acc), xs)
    else:
        return xa_air_opt_loop_split(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))

# Names of the values defined in the blocks `bids` (parameters and instruction destinations) as a set.
def xa_air_opt_loop_defs(bids, blocks, m):
    if (bids is None):
        return m
    else:
        blk = al_vec_ref(blocks, head(bids))
        return xa_air_opt_loop_defs(tail(bids), blocks, xa_air_opt_loop_dset_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), xa_air_opt_loop_dset(xa_air_blk_params(blk), m)))

# Adds the destination names of insts[i..n) to a set.
def xa_air_opt_loop_dset_insts(insts, i: int, n: int, m):
    if (i >= n):
        return m
    else:
        return xa_air_opt_loop_dset_insts(insts, al_wrap((i + 1)), n, xa_air_opt_loop_dset(xa_air_inst_dsts(al_vec_ref(insts, i)), m))

# Adds the names of parameters or destinations to a set.
def xa_air_opt_loop_dset(ds, m):
    if (ds is None):
        return m
    else:
        return xa_air_opt_loop_dset(tail(ds), map_put(m, nth(0, head(ds)), True))

# Adds to `acc` (a set) the names of `defs` read by the operands, edge arguments or `len-of` facts in `ops`.
def xa_air_opt_loop_uses_ops(ops, defs, acc):
    if (ops is None):
        return acc
    else:
        a = head(ops)
        if al_truthy(xa_air_opt_loop_ref_p(a)):
            return xa_air_opt_loop_uses_ops(append(nth(2, a), tail(ops)), defs, acc)
        elif (pairp(a) and al_eq(head(a), sym("sw-arm"))):
            return xa_air_opt_loop_uses_ops(cons(nth(2, a), tail(ops)), defs, acc)
        elif (al_truthy(xa_air_opt_licm_var_p(a)) and (nth(1, a) in defs)):
            return xa_air_opt_loop_uses_ops(tail(ops), defs, map_put(acc, nth(1, a), True))
        elif (pairp(a) and al_equal(str(head(a)), "len-of") and pairp(tail(a)) and (nth(1, a) in defs)):
            return xa_air_opt_loop_uses_ops(tail(ops), defs, map_put(acc, nth(1, a), True))
        else:
            return xa_air_opt_loop_uses_ops(tail(ops), defs, acc)

# Adds the uses of `defs` by insts[i..n) to a set.
def xa_air_opt_loop_uses_insts(insts, i: int, n: int, defs, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_loop_uses_insts(insts, al_wrap((i + 1)), n, defs, xa_air_opt_loop_uses_ops(xa_air_inst_facts(ins), defs, xa_air_opt_loop_uses_ops(xa_air_inst_args(ins), defs, acc)))

# Set of loop-defined names used by blocks outside the loop body (blocks b..nb-1).
def xa_air_opt_loop_out_uses(blocks, b: int, nb: int, body, defs, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        acc1 = (
            acc
            if (b in body)
            else xa_air_opt_loop_uses_ops((None if (term is None) else xa_air_term_args(term)), defs, xa_air_opt_loop_uses_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), defs, xa_air_opt_loop_uses_params(xa_air_blk_params(blk), defs, acc)))
        )
        return xa_air_opt_loop_out_uses(blocks, al_wrap((b + 1)), nb, body, defs, acc1)

# Adds the uses of `defs` by the `len-of` facts of block parameters to a set.
def xa_air_opt_loop_uses_params(ps, defs, acc):
    if (ps is None):
        return acc
    else:
        return xa_air_opt_loop_uses_params(tail(ps), defs, (xa_air_opt_loop_uses_ops(nth(2, head(ps)), defs, acc) if pairp(tail(tail(head(ps)))) else acc))

# Exit parameters for the loop values `us` used after the loop: returns (params subst taken) with fresh names, the
# values' types and their facts minus `len-of`.
def xa_air_opt_loop_exit_params(us, fx, taken, ps, subst):
    if (us is None):
        return [reverse(ps), subst, taken]
    else:
        u = head(us)
        nn = xa_air_opt_licm_fresh(u, "_lx", 0, fx[2], taken)
        fs = xa_air_opt_loop_local_facts(xa_air_opt_licm_facts_of(u, fx[2]), None)
        return xa_air_opt_loop_exit_params(tail(us), fx, map_put(taken, nn, True), cons([nn, xa_air_opt_licm_type_of(u, fx[2]), fs], ps), map_put(subst, u, [sym("var"), nn]))

# Rewrites every block outside the loop body through `subst`, into the replacement map.
def xa_air_opt_loop_subst_out(blocks, b: int, nb: int, body, subst, rm):
    if (b >= nb):
        return rm
    else:
        blk = (rm.get(b) if (b in rm) else al_vec_ref(blocks, b))
        one = xa_air_opt_apply_subst_blks([blk], 0, 1, subst, None)
        return xa_air_opt_loop_subst_out(blocks, al_wrap((b + 1)), nb, body, subst, (rm if (b in body) else map_put(rm, b, one[0])))

# Exit SSA repair for versioning region `rg` = (set . ids): loop values used outside it become new parameters of
# dedicated exit blocks entered only from `rg` (single guard-only exit fast path, or disjoint multi-exit LCSSA).
# Returns (replacements . taken), or 'no when exits share outside blocks or have outside predecessors.
def xa_air_opt_loop_lcssa(lp, iv, fx, rg, taken, multi_ok):
    blocks = fx[0]
    h = iv[12]
    defs = xa_air_opt_loop_defs(tail(rg), blocks, {})
    us = map_keys(xa_air_opt_loop_out_uses(blocks, 0, al_len(blocks), head(rg), defs, {}))
    en = nth(1, iv[7])
    ei = fx[1].get(en)
    eps = fx[3].get(ei)
    if (us is None):
        return cons({}, taken)
    elif (pairp(eps) and
        (tail(eps) is None) and
        al_num_eq(head(eps), h) and
        al_truthy(xa_air_opt_loop_shut_p(tail(rg), h, head(rg), blocks, fx[1], defs)) and
        al_truthy(xa_air_opt_loop_all_in_p(us, h, lp, fx))):
        ep = xa_air_opt_loop_exit_params(us, fx, taken, None, {})
        eblk = al_vec_ref(blocks, ei)
        rm0 = xa_air_opt_loop_subst_out(blocks, 0, al_len(blocks), head(rg), nth(1, ep), {})
        e2 = rm0.get(ei)
        hblk = al_vec_ref(blocks, h)
        return cons(
            map_put(map_put(rm0, ei, xa_air_mk_blk(
                xa_air_blk_id(eblk),
                en,
                append(xa_air_blk_params(eblk), nth(0, ep)),
                xa_air_blk_insts(e2),
                xa_air_blk_term(e2),
                xa_air_blk_attrs(eblk)
            )), h, xa_air_opt_loop_retarget(hblk, {}, en, xa_air_opt_loop_name_vars(us, None))),
            nth(2, ep)
        )
    elif al_truthy(multi_ok):
        return xa_air_opt_loop_lcssa_multi(lp, fx, rg, defs, taken)
    else:
        return sym("no")

# True when block `s` outside `rg-set` is a pure zero-use trap sink (no successors and uses no def of `defs`).
# local
def xa_air_opt_loop_ztrap_p(s: int, rg_set, blocks, defs):
    return (
        al_bool((xa_air_opt_loop_blk_refs(al_vec_ref(blocks, s)) is None)) and
        al_bool(al_num_eq(al_len(xa_air_opt_loop_out_uses(blocks, s, al_wrap((s + 1)), rg_set, defs, {})), 0))
    )

# Collect non-ztrap exit targets `(exit-id . pred-id)` from refs `refs` of region block `b`.
# local
def xa_air_opt_loop_exits_refs(refs, b: int, rg_set, blocks, blkidx, defs, seen, acc):
    if (refs is None):
        return cons(seen, acc)
    else:
        s = blkidx.get(nth(1, head(refs)))
        if ((not numberp(s)) or
            (s in rg_set) or
            (s in seen) or
            al_truthy(xa_air_opt_loop_ztrap_p(s, rg_set, blocks, defs))):
            return xa_air_opt_loop_exits_refs(tail(refs), b, rg_set, blocks, blkidx, defs, seen, acc)
        else:
            return xa_air_opt_loop_exits_refs(tail(refs), b, rg_set, blocks, blkidx, defs, map_put(seen, s, True), cons(cons(s, b), acc))

# Collect all unique non-ztrap outside exit blocks `(exit-id . pred-id)` leaving region `bids`.
# local
def xa_air_opt_loop_exits_blks(bids, rg_set, blocks, blkidx, defs, seen, acc):
    if (bids is None):
        return reverse(acc)
    else:
        b = head(bids)
        r = xa_air_opt_loop_exits_refs(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b)), b, rg_set, blocks, blkidx, defs, seen, acc)
        return xa_air_opt_loop_exits_blks(tail(bids), rg_set, blocks, blkidx, defs, head(r), tail(r))

# BFS outside `rg-set` starting from `wl` (skipping ztraps), returning reachable block set or `'fail` if any block is in `used`.
# local
def xa_air_opt_loop_exit_reach(wl, rg_set, blocks, blkidx, defs, used, acc):
    if (wl is None):
        return acc
    else:
        b = head(wl)
        if ((not numberp(b)) or
            (b in rg_set) or
            (b in acc) or
            al_truthy(xa_air_opt_loop_ztrap_p(b, rg_set, blocks, defs))):
            return xa_air_opt_loop_exit_reach(tail(wl), rg_set, blocks, blkidx, defs, used, acc)
        elif (b in used):
            return sym("fail")
        else:
            nw = xa_air_opt_loop_ref_ids(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b)), blkidx, tail(wl))
            return xa_air_opt_loop_exit_reach(nw, rg_set, blocks, blkidx, defs, used, map_put(acc, b, True))

# Collect region `defs` used in blocks listed in `bids`.
# local
def xa_air_opt_loop_uses_in_bids(bids, blocks, rg_set, defs, acc):
    if (bids is None):
        return acc
    else:
        b = head(bids)
        return xa_air_opt_loop_uses_in_bids(tail(bids), blocks, rg_set, defs, xa_air_opt_loop_out_uses(blocks, b, al_wrap((b + 1)), rg_set, defs, acc))

# Substitute `subst` into every block in `bids` (starting from current replacement in `rm` or `blocks`).
# local
def xa_air_opt_loop_subst_bids(bids, blocks, subst, rm):
    if (bids is None):
        return rm
    else:
        b = head(bids)
        blk = (rm.get(b) if (b in rm) else al_vec_ref(blocks, b))
        one = xa_air_opt_apply_subst_blks([blk], 0, 1, subst, None)
        return xa_air_opt_loop_subst_bids(tail(bids), blocks, subst, map_put(rm, b, one[0]))

# Verify no block outside `rg-set` and outside `covered` reads any value in `defs`.
# local
def xa_air_opt_loop_uncovered_clean_p(blocks, b: int, nb: int, rg_set, covered, defs):
    if (b >= nb):
        return True
    elif ((b in rg_set) or (b in covered)):
        return xa_air_opt_loop_uncovered_clean_p(blocks, al_wrap((b + 1)), nb, rg_set, covered, defs)
    elif (al_len(xa_air_opt_loop_out_uses(blocks, b, al_wrap((b + 1)), rg_set, defs, {})) > 0):
        return None
    else:
        return xa_air_opt_loop_uncovered_clean_p(blocks, al_wrap((b + 1)), nb, rg_set, covered, defs)

# Repair all dedicated exits in `exits` (`((ei . pi) ...)`), accumulating `(rm . taken)` or returning `'no`.
# local
def xa_air_opt_loop_lcssa_multi_step(exits, lp, fx, rg_set, defs, covered, rm, taken):
    if (exits is None):
        if al_truthy(xa_air_opt_loop_uncovered_clean_p(fx[0], 0, al_len(fx[0]), rg_set, covered, defs)):
            return cons(rm, taken)
        else:
            return sym("no")
    else:
        blocks = fx[0]
        ei = head(head(exits))
        pi = tail(head(exits))
        eps = fx[3].get(ei)
        if (not (pairp(eps) and (tail(eps) is None) and al_num_eq(head(eps), pi) and (pi in rg_set))):
            return sym("no")
        else:
            reach = xa_air_opt_loop_exit_reach([ei], rg_set, blocks, fx[1], defs, covered, {})
            if al_eq(reach, sym("fail")):
                return sym("no")
            else:
                rbids = map_keys(reach)
                cov2 = xa_air_opt_loop_put_all(rbids, covered)
                us = map_keys(xa_air_opt_loop_uses_in_bids(rbids, blocks, rg_set, defs, {}))
                if (us is None):
                    return xa_air_opt_loop_lcssa_multi_step(tail(exits), lp, fx, rg_set, defs, cov2, rm, taken)
                elif (not al_truthy(xa_air_opt_loop_all_in_p(us, pi, lp, fx))):
                    return sym("no")
                else:
                    ep = xa_air_opt_loop_exit_params(us, fx, taken, None, {})
                    rm1 = xa_air_opt_loop_subst_bids(rbids, blocks, nth(1, ep), rm)
                    e2 = rm1.get(ei)
                    en = xa_air_blk_name(e2)
                    pblk = (rm1.get(pi) if (pi in rm1) else al_vec_ref(blocks, pi))
                    rm2 = map_put(map_put(rm1, ei, xa_air_mk_blk(
                        xa_air_blk_id(e2),
                        en,
                        append(xa_air_blk_params(e2), nth(0, ep)),
                        xa_air_blk_insts(e2),
                        xa_air_blk_term(e2),
                        xa_air_blk_attrs(e2)
                    )), pi, xa_air_opt_loop_retarget(pblk, {}, en, xa_air_opt_loop_name_vars(us, None)))
                    return xa_air_opt_loop_lcssa_multi_step(tail(exits), lp, fx, rg_set, defs, cov2, rm2, nth(2, ep))

# Add all keys in `ks` to set `m`.
# local
def xa_air_opt_loop_put_all(ks, m):
    if (ks is None):
        return m
    else:
        return xa_air_opt_loop_put_all(tail(ks), map_put(m, head(ks), True))

# Multi-exit LCSSA driver for loops with multiple dedicated single-pred exits (e.g. early-exit search loops).
# local
def xa_air_opt_loop_lcssa_multi(lp, fx, rg, defs, taken):
    exits = xa_air_opt_loop_exits_blks(tail(rg), head(rg), fx[0], fx[1], defs, {}, None)
    if (exits is None):
        return sym("no")
    else:
        return xa_air_opt_loop_lcssa_multi_step(exits, lp, fx, head(rg), defs, {}, {}, taken)

# True when every successor of the region blocks `bids` but the guard block `g` lies in the region `set` or is a
# terminal block reading no region value `defs` (a shared trap, which both copies may then enter).
def xa_air_opt_loop_shut_p(bids, g: int, set_2, blocks, blkidx, defs):
    if (bids is None):
        return True
    elif (al_num_eq(head(bids), g) or
        al_truthy(xa_air_opt_loop_shut_refs_p(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, head(bids))), set_2, blocks, blkidx, defs))):
        return xa_air_opt_loop_shut_p(tail(bids), g, set_2, blocks, blkidx, defs)
    else:
        return None

# Successor test of xa-air-opt-loop-shut-p over the block references `refs`.
def xa_air_opt_loop_shut_refs_p(refs, set_2, blocks, blkidx, defs):
    s = (None if (refs is None) else blkidx.get(nth(1, head(refs))))
    if (refs is None):
        return True
    elif ((s in set_2) or
        (numberp(s) and
            (xa_air_opt_loop_blk_refs(al_vec_ref(blocks, s)) is None) and
            al_num_eq(al_len(xa_air_opt_loop_out_uses(blocks, s, al_wrap((s + 1)), set_2, defs, {})), 0))):
        return xa_air_opt_loop_shut_refs_p(tail(refs), set_2, blocks, blkidx, defs)
    else:
        return None

# Variable operands of a name list.
def xa_air_opt_loop_name_vars(ns, acc):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_air_opt_loop_name_vars(tail(ns), cons([sym("var"), head(ns)], acc))

# True when every name is defined in a body block of loop `lp` that dominates block `g`.
def xa_air_opt_loop_all_in_p(ns, g, lp, fx):
    d = (None if (ns is None) else xa_air_opt_loop_dblk(head(ns), fx))
    if (ns is None):
        return True
    elif (numberp(d) and (d in lp[1]) and al_truthy(xa_air_v_dom_p(d, g, fx[5]))):
        return xa_air_opt_loop_all_in_p(tail(ns), g, lp, fx)
    else:
        return None

# Turns, in the cloned blocks, the terminator of the clone of each block id in `bids` from `br c A B` into a jump
# along arm `arm` (1 = true arm, 2 = false arm).
def xa_air_opt_loop_force(cblks, bids, blocks, bmap, arm):
    if (bids is None):
        return cblks
    else:
        cn = bmap.get(xa_air_blk_name(al_vec_ref(blocks, head(bids))))
        cb = xa_air_opt_loop_find_named(cblks, cn)
        term = xa_air_blk_term(cb)
        br_p = (al_bool((not (term is None))) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"))
        return xa_air_opt_loop_force((
            xa_air_opt_loop_replace_named(cblks, cn, xa_air_opt_loop_with(cb, xa_air_blk_insts(cb), xa_air_opt_loop_jump(nth(arm, xa_air_term_args(term)))), None)
            if al_truthy(br_p)
            else cblks
        ), tail(bids), blocks, bmap, arm)

# Block ids of a check list.
def xa_air_opt_loop_ck_bids(cks, acc):
    if (cks is None):
        return reverse(acc)
    else:
        return xa_air_opt_loop_ck_bids(tail(cks), cons(nth(0, head(cks)), acc))

# Loop BCE versioning of one canonical loop with at least one bounds check.
def xa_air_opt_loop_bce(fn, fx, lp, iv):
    return xa_air_opt_loop_bce_n(fn, fx, lp, iv, 1)

# Loop BCE/FFI versioning of one canonical loop with at least `mn` bounds or FFI guards: returns (new-fn . header-names)
# or nil. When every inline setter of the loop qualifies (xa-air-opt-loop-wf-plan), the dispatch also proves their
# containers writable and the clone drops their sandbox and ownership checks with the bounds and FFI checks.
def xa_air_opt_loop_bce_n(fn, fx, lp, iv, mn: int):
    cks = xa_air_opt_loop_checks(lp[2], lp, iv, fx, None)
    fcks = xa_air_opt_loop_ffi_checks(lp[2], lp, iv, fx, None)
    if (al_wrap((xa_list_len(cks) + xa_list_len(fcks))) < mn):
        return None
    else:
        rg = xa_air_opt_loop_region(lp, fx)
        multi_ok = (
            True
            if (xa_list_len(cks) >= 2)
            else (True if (xa_list_len(fcks) >= 2) else xa_air_opt_loop_has_clen_p(cks))
        )
        lc = xa_air_opt_loop_lcssa(lp, iv, fx, rg, {}, multi_ok)
        if al_eq(lc, sym("no")):
            return None
        else:
            wf = xa_air_opt_loop_wf_plan(fx, lp, iv, cks, fcks)
            dk = xa_air_opt_loop_disp(lp, fx, tail(lc))
            cr = xa_air_opt_loop_bce_cond_ex(cks, fcks, wf, lp, iv, fx, dk, True)
            if (cr is None):
                return None
            else:
                return xa_air_opt_loop_bce_apply(fn, fx, lp, iv, cks, fcks, head(lc), dk, cr, tail(rg), wf)

# Versioned region (set . ids): every block the header dominates when that subtree is small (its values are used
# nowhere else, so cloning it needs no SSA repair), else the loop body plus the terminal exits entered only from it.
def xa_air_opt_loop_region(lp, fx):
    dt = xa_air_opt_loop_domtree(fx[4], lp[0], fx, {}, None, 0)
    if pairp(dt):
        return dt
    else:
        return xa_air_opt_loop_sinks(lp[2], lp, fx, lp[1], reverse(lp[2]))

# Blocks of `rpo` dominated by `h` as (set . ids), or nil above 40 blocks or 400 instructions.
def xa_air_opt_loop_domtree(rpo, h, fx, set_2, rev, ni: int):
    if ((xa_list_len(rev) > 40) or (ni > 400)):
        return None
    elif (rpo is None):
        return cons(set_2, reverse(rev))
    elif al_truthy(xa_air_v_dom_p(h, head(rpo), fx[5])):
        return xa_air_opt_loop_domtree(tail(rpo), h, fx, map_put(set_2, head(rpo), True), cons(head(rpo), rev), al_wrap((ni + al_len(xa_air_blk_insts(al_vec_ref(fx[0], head(rpo)))))))
    else:
        return xa_air_opt_loop_domtree(tail(rpo), h, fx, set_2, rev, ni)

# Tail-recursive scan of xa-air-opt-loop-region over the body ids.
def xa_air_opt_loop_sinks(bids, lp, fx, set_2, rev):
    if (bids is None):
        return cons(set_2, reverse(rev))
    else:
        r = xa_air_opt_loop_sinks_refs(xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], head(bids))), lp, fx, set_2, rev)
        return xa_air_opt_loop_sinks(tail(bids), lp, fx, head(r), tail(r))

# Adds the terminal targets among `refs` whose predecessors all lie in the body to the region: returns (set . ids-rev).
# A sink also reached from outside the body would stay reachable from the clone through that path.
def xa_air_opt_loop_sinks_refs(refs, lp, fx, set_2, rev):
    if (refs is None):
        return cons(set_2, rev)
    else:
        s = fx[1].get(nth(1, head(refs)))
        if (numberp(s) and
            (not (s in set_2)) and
            (xa_list_len(rev) < 160) and
            (xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], s)) is None) and
            al_truthy(xa_air_opt_loop_all_in_set_p(fx[3].get(s), lp[1]))):
            return xa_air_opt_loop_sinks_refs(tail(refs), lp, fx, map_put(set_2, s, True), cons(s, rev))
        else:
            return xa_air_opt_loop_sinks_refs(tail(refs), lp, fx, set_2, rev)

# True when every id of a list is in the set.
def xa_air_opt_loop_all_in_set_p(ids, set_2):
    if (ids is None):
        return True
    elif (head(ids) in set_2):
        return xa_air_opt_loop_all_in_set_p(tail(ids), set_2)
    else:
        return None

# Rewriting half of xa-air-opt-loop-bce: clones the loop (after the exit repair `rm`), forces the checks, the IV
# overflow branches and the planned setter sites (`wf`) of the clone, and routes the preheader through the dispatch:
# its first block sends short trips to the original loop, its second block (marked `lv-wdisp` under a writable plan,
# for the ACR revocation xa-air-opt-loop-unforce-fn) picks the clone when every term `cr` holds.
# Inside a BCE fast clone whose tagged fixnum IV `ivp` has proven no-overflow `iv + c` (`lim + c > lim` in dispatch),
# emit `(= (iv_sar0 i64) (l.sar iv_x 3))` in cloned header `fh` and rewrite every `(l.sar (l.add y (i 8*K)) 3)`
# (where `y` is `iv_x` or `(l.val.bits ivp)` and `0 < 8*K <= c`) to `(l.add iv_sar0 (i K))`, unlocking `l.loadx`/`l.storex`
# immediate displacement folding in `xa-air-opt-l-idx-disp-fn`.
# local
def xa_air_opt_loop_iv_sar_collect(blks, ivp, ivx, c: int, bits_m, add_m):
    if (blks is None):
        return cons(bits_m, add_m)
    else:
        insts = xa_air_blk_insts(head(blks))
        r = xa_air_opt_loop_iv_sar_cinsts(insts, 0, al_len(insts), ivp, ivx, c, bits_m, add_m)
        return xa_air_opt_loop_iv_sar_collect(tail(blks), ivp, ivx, c, head(r), tail(r))

# local
def xa_air_opt_loop_iv_sar_cinsts(insts: list[Any], i: int, n: int, ivp, ivx, c: int, bits_m, add_m):
    if (i >= n):
        return cons(bits_m, add_m)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (d0 is None)) and
            al_equal(op, "l.val.bits") and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), ivp)):
            return xa_air_opt_loop_iv_sar_cinsts(insts, al_wrap((i + 1)), n, ivp, ivx, c, map_put(bits_m, d0, True), add_m)
        elif ((not (d0 is None)) and
            al_equal(op, "l.add") and
            pairp(as_) and
            pairp(tail(as_)) and
            (tail(tail(as_)) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy((
                lambda vn, m:
                    (
                        (
                            (
                                (
                                    (al_bool((m > 0)) and (al_bool((m <= c)) and al_bool(al_num_eq((m & 7), 0))))
                                    if al_truthy(xa_air_l_fixnum_fits(m))
                                    else None
                                )
                                if (not f64p(m))
                                else None
                            )
                            if numberp(m)
                            else None
                        )
                        if (al_equal(vn, ivx) or (vn in bits_m))
                        else None
                    )
            )(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))))):
            return xa_air_opt_loop_iv_sar_cinsts(insts, al_wrap((i + 1)), n, ivp, ivx, c, bits_m, map_put(add_m, d0, (xa_air_v_op_arg1(nth(1, as_)) >> 3)))
        else:
            return xa_air_opt_loop_iv_sar_cinsts(insts, al_wrap((i + 1)), n, ivp, ivx, c, bits_m, add_m)

# local
def xa_air_opt_loop_iv_sar_rw_insts(insts: list[Any], i: int, n: int, ivx, sar0, bits_m, add_m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        ok = (
            al_equal(op, "l.sar") and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_equal(str(xa_air_v_dst_type(head(ds))), "i64") and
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
                )
            )
        )
        sn = (xa_air_v_op_arg1(nth(0, as_)) if al_truthy(ok) else None)
        k = (None if (not al_truthy(ok)) else (add_m.get(sn) if (sn in add_m) else (0 if (al_equal(sn, ivx) or (sn in bits_m)) else None)))
        nins = (
            ins
            if (k is None)
            else xa_air_mk_inst(
                ds,
                "l.add",
                [[sym("var"), sar0], [sym("imm-i"), k]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        )
        chg1 = (chg if al_truthy(chg) else al_bool((not (k is None))))
        return xa_air_opt_loop_iv_sar_rw_insts(insts, al_wrap((i + 1)), n, ivx, sar0, bits_m, add_m, (cons(nins, acc) if al_truthy(chg) else (cons(nins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if (not (k is None)) else None)), chg1)

# Rewrite `(l.sar ... 3)` only in cloned blocks strictly dominated by the loop guard's continuing arm (`ok-blks`),
# never in `fh`, pre-guard spine blocks, or loop-termination exit blocks where `iv >= lim` can wrap `iv + 8*K`.
# local
def xa_air_opt_loop_iv_sar_rw_blks(blks, fh, ok_blks, ivx, sar0, bits_m, add_m, acc, chg):
    if (blks is None):
        return cons(reverse(acc), chg)
    else:
        blk = head(blks)
        bn = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        if (al_equal(bn, fh) or (not (bn in ok_blks))):
            return xa_air_opt_loop_iv_sar_rw_blks(tail(blks), fh, ok_blks, ivx, sar0, bits_m, add_m, cons(blk, acc), chg)
        else:
            r = xa_air_opt_loop_iv_sar_rw_insts(insts, 0, al_len(insts), ivx, sar0, bits_m, add_m, None, None)
            nblk = (
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    bn,
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
                if al_truthy(tail(r))
                else blk
            )
            return xa_air_opt_loop_iv_sar_rw_blks(tail(blks), fh, ok_blks, ivx, sar0, bits_m, add_m, cons(nblk, acc), (chg if al_truthy(chg) else tail(r)))

# Cloned block names whose original block in `rids` is dominated by the loop guard's continuing arm `ti`.
# local
def xa_air_opt_loop_iv_sar_ok_blks(rids, ti, blocks, idom, bmap, acc):
    if (rids is None):
        return acc
    else:
        b = head(rids)
        cn = (
            bmap.get(xa_air_blk_name(al_vec_ref(blocks, b)))
            if al_truthy(xa_air_v_dom_p(ti, b, idom))
            else None
        )
        return xa_air_opt_loop_iv_sar_ok_blks(tail(rids), ti, blocks, idom, bmap, (acc if (cn is None) else map_put(acc, cn, True)))

# local
def xa_air_opt_loop_iv_sar_ins_hdr(blks, fh, ivx, sar0, acc):
    if (blks is None):
        return reverse(acc)
    else:
        blk = head(blks)
        if (not al_equal(xa_air_blk_name(blk), fh)):
            return xa_air_opt_loop_iv_sar_ins_hdr(tail(blks), fh, ivx, sar0, cons(blk, acc))
        else:
            insts = xa_air_blk_insts(blk)
            sins = xa_air_mk_inst([[sar0, "i64"]], "l.sar", [[sym("var"), ivx], [sym("imm-i"), 3]], None, None, None)
            ninsts = xa_air_list_to_vec(reverse(cons(sins, xa_air_opt_gvn_prefix(insts, 0, al_len(insts), None))))
            nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                fh,
                xa_air_blk_params(blk),
                ninsts,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            return xa_air_opt_loop_iv_sar_ins_hdr(tail(blks), fh, ivx, sar0, cons(nblk, acc))

# Locate block named `nm` in list `blks`, else nil.
# local
def xa_air_opt_loop_find_blk(blks, nm):
    if (blks is None):
        return None
    elif al_equal(xa_air_blk_name(head(blks)), nm):
        return head(blks)
    else:
        return xa_air_opt_loop_find_blk(tail(blks), nm)

# Locate the first `(= (dst i64) (l.val.bits ivp))` destination name in `insts[i..n)`, else nil.
def xa_air_opt_loop_find_ivx(insts: list[Any], i: int, n: int, ivp):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), ivp)):
            return xa_air_v_dst_name(head(ds))
        else:
            return xa_air_opt_loop_find_ivx(insts, al_wrap((i + 1)), n, ivp)

# local
def xa_air_opt_loop_fold_iv_sar(cblks, fh, iv, fn, fx, rids, bmap, taken):
    pval = iv[2]
    c = iv[5]
    pidx = iv[0]
    ti = fx[1].get(nth(1, iv[6]))
    fblk = (xa_air_opt_loop_find_blk(cblks, fh) if (al_truthy(pval) and (c > 8) and numberp(ti)) else None)
    fps = (None if (fblk is None) else xa_air_blk_params(fblk))
    ivp = (
        xa_air_v_dst_name(nth(pidx, fps))
        if (pairp(fps) and (pidx >= 0) and (pidx < xa_list_len(fps)))
        else None
    )
    ivx = (
        None
        if (ivp is None)
        else (lambda fi: xa_air_opt_loop_find_ivx(fi, 0, al_len(fi), ivp))(xa_air_blk_insts(fblk))
    )
    if ((ivp is None) or (ivx is None)):
        return cblks
    else:
        ok_blks = xa_air_opt_loop_iv_sar_ok_blks(rids, ti, fx[0], fx[5], bmap, {})
        col = (
            None
            if al_num_eq(al_len(ok_blks), 0)
            else xa_air_opt_loop_iv_sar_collect(cblks, ivp, ivx, c, map_put({}, ivx, True), {})
        )
        bits_m = (None if (col is None) else head(col))
        add_m = (None if (col is None) else tail(col))
        if ((add_m is None) or al_num_eq(al_len(add_m), 0)):
            return cblks
        else:
            sar0 = xa_air_opt_loop_fresh_blk("lv_s", "", 0, xa_air_fn_valtbl(fn), taken)
            rw = xa_air_opt_loop_iv_sar_rw_blks(cblks, fh, ok_blks, ivx, sar0, bits_m, add_m, None, None)
            if al_truthy(tail(rw)):
                return xa_air_opt_loop_iv_sar_ins_hdr(head(rw), fh, ivx, sar0, None)
            else:
                return cblks

# Stamp `"lv-bce-fh"` on BCE fast-clone header `fh` (whose dispatch proved `lim + c > lim` and `B0 < lim`).
# local
def xa_air_opt_loop_tag_bce_fh(blks, fh, acc):
    if (blks is None):
        return reverse(acc)
    else:
        b = head(blks)
        b1 = (
            xa_air_mk_blk(
                xa_air_blk_id(b),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_blk_insts(b),
                xa_air_blk_term(b),
                cons("lv-bce-fh", xa_air_blk_attrs(b))
            )
            if al_equal(xa_air_blk_name(b), fh)
            else b
        )
        return xa_air_opt_loop_tag_bce_fh(tail(blks), fh, cons(b1, acc))

# Emit dispatch blocks + fast clone for one BCE'd loop.
def xa_air_opt_loop_bce_apply(fn, fx, lp, iv, cks, fcks, rm, dk, cr, rids, wf):
    blocks = fx[0]
    ms = cr[3]
    cl = xa_air_opt_loop_clone(xa_air_opt_loop_cur_blks(rids, rm, blocks, None), fx, "_lf", ms[1])
    bmap = cl[1]
    cb1 = xa_air_opt_loop_ffi_force(
        fcks,
        xa_air_opt_loop_force(cl[0], xa_air_opt_loop_ck_bids(cks, None), blocks, bmap, 1),
        blocks,
        bmap
    )
    cb2 = xa_air_opt_loop_force(cb1, iv[9], blocks, bmap, 2)
    hn = lp[5]
    fh = bmap.get(hn)
    cb3a = (
        cb2
        if (wf is None)
        else xa_air_opt_loop_mark_fh(xa_air_opt_loop_wf_force(nth(0, wf), cb2, blocks, bmap, nth(3, wf)), fh)
    )
    cb3b = xa_air_opt_loop_eq_to_u(cb3a, lp, iv, dk, fx, blocks, bmap, cl[2])
    cb3c = xa_air_opt_loop_fold_iv_sar(cb3b, fh, iv, fn, fx, rids, bmap, cl[3])
    cb3d = xa_air_opt_loop_fold_cks_sar(cb3c, fh, bmap.get(nth(1, iv[6])), cks, cl[2], fx)
    cb3 = xa_air_opt_loop_tag_bce_fh(cb3d, fh, None)
    dps = xa_air_opt_loop_param_vars(dk[1], None)
    sp = xa_air_opt_loop_split(reverse(ms[0]), cr[2], None)
    tn = xa_air_opt_loop_fresh_blk(dk[0], "_t", 0, fx[1], cl[3])
    d0 = xa_air_mk_blk(
        -1,
        dk[0],
        dk[1],
        xa_air_list_to_vec(head(sp)),
        xa_air_mk_term("br", [cr[1], [sym("blk-ref"), hn, dps], [sym("blk-ref"), tn, None]], None, None),
        None
    )
    d1 = xa_air_mk_blk(
        -1,
        tn,
        None,
        xa_air_list_to_vec(tail(sp)),
        xa_air_mk_term("br", [cr[0], [sym("blk-ref"), fh, dps], [sym("blk-ref"), hn, dps]], None, None),
        (None if (wf is None) else ["lv-wdisp"])
    )
    return cons(xa_air_opt_loop_assemble(fn, fx, lp, rm, cons(d0, cons(d1, cb3)), dk[0]), [hn, fh])

# True when `rtn` names a packed setter routine (`rt_fbip_*_vec_set`, `rt_b_*_vec_set` of the five packed kinds): it
# stores in place and returns its vector, returns a copy of the same length, or raises.
def xa_air_opt_loop_set_rt_p(rtn):
    return (
        stringp(rtn) and
        (
            al_equal(rtn, "rt_fbip_i64_vec_set") or
            (
                al_equal(rtn, "rt_fbip_f64_vec_set") or
                (
                    al_equal(rtn, "rt_fbip_i32_vec_set") or
                    (
                        al_equal(rtn, "rt_fbip_f32_vec_set") or
                        (
                            al_equal(rtn, "rt_fbip_u8_vec_set") or
                            (
                                al_equal(rtn, "rt_fbip_u8_vec_set_u16") or
                                (
                                    al_equal(rtn, "rt_fbip_u8_vec_set_u32") or
                                    (
                                        al_equal(rtn, "rt_fbip_u8_vec_set_u56") or
                                        (
                                            al_equal(rtn, "rt_b_i64_vec_set") or
                                            (
                                                al_equal(rtn, "rt_b_f64_vec_set") or
                                                (
                                                    al_equal(rtn, "rt_b_i32_vec_set") or
                                                    (
                                                        al_equal(rtn, "rt_b_f32_vec_set") or
                                                        (
                                                            al_equal(rtn, "rt_b_u8_vec_set") or
                                                            (
                                                                al_equal(rtn, "rt_b_u8_vec_set_u16") or
                                                                (al_equal(rtn, "rt_b_u8_vec_set_u32") or al_equal(rtn, "rt_b_u8_vec_set_u56"))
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

# Arguments at parameter index `j` of the edges from the blocks `preds` into the block named `bname`, consed onto
# `acc`, or 'no when an index is out of range or a predecessor has no single edge there.
def xa_air_opt_loop_in_args(j: int, preds, blocks, bname, acc):
    if (preds is None):
        return acc
    else:
        al = xa_air_opt_loop_edge_args(al_vec_ref(blocks, head(preds)), bname)
        if ((j < 0) or al_eq(al, sym("no")) or (j >= xa_list_len(al))):
            return sym("no")
        else:
            return xa_air_opt_loop_in_args(j, tail(preds), blocks, bname, cons(nth(j, al), acc))

# Operands whose length the value `vn` of loop `lp` has (see xa-air-opt-loop-leneq-p), or 'no.
def xa_air_opt_loop_leneq_srcs(vn, lp, fx):
    site = xa_air_opt_licm_site(vn, fx[2], fx[0])
    b = (nth(0, site) if pairp(site) else None)
    ins = (nth(1, site) if pairp(site) else None)
    op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
    args = (None if (ins is None) else xa_air_inst_args(ins))
    if ((b is None) or (not (b in lp[1]))):
        return sym("no")
    elif (ins is None):
        if al_num_eq(b, lp[0]):
            return sym("no")
        else:
            blk = al_vec_ref(fx[0], b)
            return xa_air_opt_loop_in_args(xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, 0), fx[3].get(b), fx[0], xa_air_blk_name(blk), None)
    elif ((al_equal(op, "h.refine") or al_equal(op, "l.copy")) and pairp(args)):
        return [head(args)]
    elif (al_equal(op, "call.rt") and
        (xa_list_len(args) >= 2) and
        al_truthy(xa_air_opt_loop_set_rt_p(xa_air_v_callee_name(args)))):
        return [nth(1, args)]
    else:
        return sym("no")

# True when every operand of the worklist `ws` has the length of header parameter `pn` on every path of one
# iteration: `pn` itself, or a value all of whose sources (xa-air-opt-loop-leneq-srcs) do. `seen` skips values already
# expanded; at most 48 values are examined.
def xa_air_opt_loop_leneq_p(ws, pn, lp, fx, seen, n: int):
    if (ws is None):
        return True
    elif ((n > 48) or (not al_truthy(xa_air_opt_licm_var_p(head(ws))))):
        return None
    elif (al_equal(nth(1, head(ws)), pn) or (nth(1, head(ws)) in seen)):
        return xa_air_opt_loop_leneq_p(tail(ws), pn, lp, fx, seen, n)
    else:
        nx = xa_air_opt_loop_leneq_srcs(nth(1, head(ws)), lp, fx)
        if al_eq(nx, sym("no")):
            return None
        else:
            return xa_air_opt_loop_leneq_p(append(nx, tail(ws)), pn, lp, fx, map_put(seen, nth(1, head(ws)), True), al_wrap((n + 1)))

# True when header parameter `pn` of loop `lp` holds a packed vector of one length on every iteration: it carries a
# packed kind fact and its latch argument is length-equal to it (xa-air-opt-loop-leneq-p).
def xa_air_opt_loop_lenstable_p(pn, lp, fx):
    k = xa_air_opt_loop_param_idx(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), pn, 0)
    return (
        (
            xa_air_opt_loop_leneq_p([nth(k, lp[6])], pn, lp, fx, {}, 0)
            if al_truthy(xa_air_opt_licm_pvec_kind_p(xa_air_opt_licm_facts_of(pn, fx[2])))
            else None
        )
        if (k >= 0)
        else None
    )

# Length-stable header parameter P of loop `lp` (xa-air-opt-loop-lenstable-p), covered by the parameter map `am`,
# whose length the vector V of the load `(l.load (type i64) V (i 3))` (`op`, `args`) has on every path, else nil:
# the word then materializes from P's entry. V is P or length-equal to it (xa-air-opt-loop-leneq-p), as a setter
# chain's later updates are; every such value is a vector of P's packed kind (a setter returns its vector or a copy
# of it, or raises), so offset 3 is its length word even when V itself carries no kind fact.
def xa_air_opt_loop_stable_len_hp(op, args, lp, fx, am):
    if (al_equal(op, "l.load") and
        al_num_eq(xa_list_len(args), 3) and
        pairp(nth(0, args)) and
        al_eq(head(nth(0, args)), sym("imm-type")) and
        al_equal(str(nth(1, nth(0, args))), "i64") and
        al_truthy(xa_air_opt_licm_var_p(nth(1, args))) and
        al_equal(xa_air_opt_loop_imm(nth(2, args)), 3)):
        return xa_air_opt_loop_len_hp(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), nth(1, args), lp, fx, am)
    else:
        return None

# First header parameter of `ps` that `am` covers, that is length-stable, and that operand `v` is length-equal to.
def xa_air_opt_loop_len_hp(ps, v, lp, fx, am):
    if (ps is None):
        return None
    elif al_truthy((
        lambda pn:
            (
                (
                    xa_air_opt_loop_leneq_p([v], pn, lp, fx, {}, 0)
                    if al_truthy(xa_air_opt_loop_lenstable_p(pn, lp, fx))
                    else None
                )
                if (pn in am)
                else None
            )
    )(nth(0, head(ps)))):
        return nth(0, head(ps))
    else:
        return xa_air_opt_loop_len_hp(tail(ps), v, lp, fx, am)

# Forcing map `m` with arm `arm` (1 true, 2 false) set for every block id of `ids`.
def xa_air_opt_loop_fmap_arm(ids, arm, m):
    if (ids is None):
        return m
    else:
        return xa_air_opt_loop_fmap_arm(tail(ids), arm, map_put(m, head(ids), arm))

# Forcing map `m` with the check block H and the probe block W of every site forced to their pass arm (1).
def xa_air_opt_loop_fmap_sites(sites, m):
    if (sites is None):
        return m
    else:
        return xa_air_opt_loop_fmap_sites(tail(sites), map_put(map_put(m, nth(0, head(sites)), 1), nth(1, head(sites)), 1))

# Block ids of the block references `refs` pushed onto the worklist `wl`.
def xa_air_opt_loop_ref_ids(refs, blkidx, wl):
    if (refs is None):
        return wl
    else:
        return xa_air_opt_loop_ref_ids(tail(refs), blkidx, cons(blkidx.get(nth(1, head(refs))), wl))

# Blocks of the body set `body` reachable from the worklist `wl` when each block of the forcing map `fm` follows only
# the forced arm of its `br`: a set.
def xa_air_opt_loop_reach(wl, fm, blocks, blkidx, body, seen):
    if (wl is None):
        return seen
    elif ((not numberp(head(wl))) or (head(wl) in seen) or (not (head(wl) in body))):
        return xa_air_opt_loop_reach(tail(wl), fm, blocks, blkidx, body, seen)
    else:
        b = head(wl)
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        arm = fm.get(b)
        refs = (
            [nth(arm, xa_air_term_args(term))]
            if (numberp(arm) and
                (not (term is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
                al_num_eq(xa_list_len(xa_air_term_args(term)), 3))
            else xa_air_opt_loop_blk_refs(al_vec_ref(blocks, b))
        )
        return xa_air_opt_loop_reach(xa_air_opt_loop_ref_ids(refs, blkidx, tail(wl)), fm, blocks, blkidx, body, map_put(seen, b, True))

# True when every instruction of insts[i..n) keeps a pwf proof (xa-air-pwf-safe-inst-p).
def xa_air_opt_loop_safe_insts_p(insts, i: int, n: int):
    if (i >= n):
        return True
    elif al_truthy(xa_air_pwf_safe_inst_p(al_vec_ref(insts, i))):
        return xa_air_opt_loop_safe_insts_p(insts, al_wrap((i + 1)), n)
    else:
        return None

# True when every instruction of the blocks `ids` keeps a pwf proof.
def xa_air_opt_loop_safe_blks_p(ids, blocks):
    if (ids is None):
        return True
    elif al_truthy((
        lambda insts:
            xa_air_opt_loop_safe_insts_p(insts, 0, al_len(insts))
    )(xa_air_blk_insts(al_vec_ref(blocks, head(ids))))):
        return xa_air_opt_loop_safe_blks_p(tail(ids), blocks)
    else:
        return None

# The ids of `ids` in the set `rs`.
def xa_air_opt_loop_in_set(ids, rs, acc):
    if (ids is None):
        return reverse(acc)
    elif (head(ids) in rs):
        return xa_air_opt_loop_in_set(tail(ids), rs, cons(head(ids), acc))
    else:
        return xa_air_opt_loop_in_set(tail(ids), rs, acc)

# Header parameter that the value `v` is on every path reachable under the forcing (the set `rs`), or nil: `v` itself
# when it is a length-stable header parameter, else, for a parameter of a non-header body block, the one such
# parameter that every reachable in-edge passes (at most 8 joins deep).
def xa_air_opt_loop_ident(v, lp, fx, rs, n: int):
    site = xa_air_opt_licm_site(v, fx[2], fx[0])
    b = (nth(0, site) if pairp(site) else None)
    if ((b is None) or (not (nth(1, site) is None)) or (n > 8)):
        return None
    elif al_num_eq(b, lp[0]):
        if al_truthy(xa_air_opt_loop_lenstable_p(v, lp, fx)):
            return v
        else:
            return None
    elif (not (b in lp[1])):
        return None
    else:
        blk = al_vec_ref(fx[0], b)
        as_ = xa_air_opt_loop_in_args(xa_air_opt_loop_param_idx(xa_air_blk_params(blk), v, 0), xa_air_opt_loop_in_set(fx[3].get(b), rs, None), fx[0], xa_air_blk_name(blk), None)
        if (al_eq(as_, sym("no")) or (as_ is None)):
            return None
        else:
            return xa_air_opt_loop_ident_all(as_, lp, fx, rs, al_wrap((n + 1)), None)

# Common header parameter (xa-air-opt-loop-ident) of the operands `as` (seeded by `hp`), or nil.
def xa_air_opt_loop_ident_all(as_, lp, fx, rs, n: int, hp):
    if (as_ is None):
        return hp
    else:
        h1 = (
            xa_air_opt_loop_ident(nth(1, head(as_)), lp, fx, rs, n)
            if al_truthy(xa_air_opt_licm_var_p(head(as_)))
            else None
        )
        if ((h1 is None) or ((not (hp is None)) and (not al_equal(h1, hp)))):
            return None
        else:
            return xa_air_opt_loop_ident_all(tail(as_), lp, fx, rs, n, h1)

# True when the string `s` is an element of the list `xs`.
def xa_air_opt_loop_str_mem_p(s, xs):
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xa_air_opt_loop_str_mem_p(s, tail(xs))

# Distinct container header parameters of `sites` (xa-air-opt-loop-ident under the reachable set `rs`) consed onto
# `acc`, or 'no when some container is not one or its latch argument is not that very parameter.
def xa_air_opt_loop_wf_hps(sites, lp, fx, rs, acc):
    if (sites is None):
        return acc
    else:
        hp = xa_air_opt_loop_ident(nth(4, head(sites)), lp, fx, rs, 0)
        k = (
            -1
            if (hp is None)
            else xa_air_opt_loop_param_idx(xa_air_blk_params(al_vec_ref(fx[0], lp[0])), hp, 0)
        )
        la = (None if (k < 0) else nth(k, lp[6]))
        if ((hp is None) or
            (not al_truthy(xa_air_opt_licm_var_p(la))) or
            (not al_equal((hp if al_equal(nth(1, la), hp) else xa_air_opt_loop_ident(nth(1, la), lp, fx, rs, 0)), hp))):
            return sym("no")
        elif al_truthy(xa_air_opt_loop_str_mem_p(hp, acc)):
            return xa_air_opt_loop_wf_hps(tail(sites), lp, fx, rs, acc)
        else:
            return xa_air_opt_loop_wf_hps(tail(sites), lp, fx, rs, cons(hp, acc))

# Setter sites (pwf records `(h w p f v kind guards)`) of the body blocks `bids` consed onto `acc`, or 'no when one has
# subtag guards (an unproven container kind) or a block outside the body set `body`.
def xa_air_opt_loop_wf_sites(bids, blocks, preds, defs, uses, blkidx, body, acc):
    if (bids is None):
        return acc
    else:
        s = xa_air_pwf_site(blocks, head(bids), preds, defs, uses, blkidx)
        if (s is None):
            return xa_air_opt_loop_wf_sites(tail(bids), blocks, preds, defs, uses, blkidx, body, acc)
        elif ((not (nth(6, s) is None)) or
            (not (nth(0, s) in body)) or
            (not (nth(2, s) in body)) or
            (not (nth(3, s) in body))):
            return sym("no")
        else:
            return xa_air_opt_loop_wf_sites(tail(bids), blocks, preds, defs, uses, blkidx, body, cons(s, acc))

# Map from each site's check block H to the length of its trailing single-use sandbox test (xa-air-pwf-sb-tail),
# which the forced clone drops.
def xa_air_opt_loop_hdrop(sites, blocks, uses, m):
    if (sites is None):
        return m
    else:
        h = nth(0, head(sites))
        hb = al_vec_ref(blocks, h)
        return xa_air_opt_loop_hdrop(tail(sites), blocks, uses, map_put(m, h, xa_air_pwf_sb_tail(
            xa_air_blk_insts(hb),
            xa_air_pwf_var(head(xa_air_term_args(xa_air_blk_term(hb)))),
            uses
        )))

# Writable-versioning plan (sites hps fmap hdrop) of a loop with bounds checks `cks`, or nil (see the section
# header): the body's setter sites, their distinct container parameters, the forcing map and the check-block test
# lengths (xa-air-opt-loop-hdrop).
def xa_air_opt_loop_wf_plan(fx, lp, iv, cks, fcks):
    blocks = fx[0]
    nb = al_len(blocks)
    blkidx = fx[1]
    any = xa_air_pwf_any_probe_p(blocks, 0, nb)
    preds = (head(xa_air_pwf_cfg(blocks, 0, nb, blkidx, {}, {})) if al_truthy(any) else None)
    uses = (xa_air_pwf_uses(blocks, 0, nb, {}) if al_truthy(any) else None)
    sites = (
        xa_air_opt_loop_wf_sites(lp[2], blocks, preds, xa_air_pwf_defs(blocks, 0, nb, None, 0, {}), uses, blkidx, lp[1], None)
        if al_truthy(any)
        else None
    )
    if ((sites is None) or al_eq(sites, sym("no"))):
        return None
    else:
        fm = xa_air_opt_loop_fmap_sites(sites, xa_air_opt_loop_ffi_fmap(
            fcks,
            xa_air_opt_loop_fmap_arm(xa_air_opt_loop_ck_bids(cks, None), 1, xa_air_opt_loop_fmap_arm(iv[9], 2, {}))
        ))
        rs = xa_air_opt_loop_reach([lp[0]], fm, blocks, blkidx, lp[1], {})
        hps = (
            xa_air_opt_loop_wf_hps(sites, lp, fx, rs, None)
            if al_truthy(xa_air_opt_loop_safe_blks_p(map_keys(rs), blocks))
            else sym("no")
        )
        if (al_eq(hps, sym("no")) or (hps is None)):
            return None
        else:
            return [sites, hps, fm, xa_air_opt_loop_hdrop(sites, blocks, uses, {})]

# Appends to the dispatch terms `terms` the writable plan's container terms: `sandbox != 2`, then per container
# parameter `rt_w1d_vec_writable(obj) != 0` on its entry value (the setters' own probe). Returns (terms . state).
def xa_air_opt_loop_wf_conds(wf, am, ms, terms, fx):
    sb = xa_air_opt_loop_emit(ms, "lv_sb", "i64", "l.tc.load", [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]], fx)
    cs = xa_air_opt_loop_emit(tail(sb), "lv_sbok", "b1", "l.ne", [head(sb), [sym("imm-i"), 2]], fx)
    return xa_air_opt_loop_wr_conds(nth(1, wf), am, tail(cs), append(terms, [head(cs)]), fx)

# Per-parameter ownership probes of xa-air-opt-loop-wf-conds over the container parameter names `hps`.
def xa_air_opt_loop_wr_conds(hps, am, ms, terms, fx):
    if (hps is None):
        return cons(terms, ms)
    else:
        vw = xa_air_opt_loop_emit(ms, "lv_vw", "i64", "l.val.bits", [am.get(head(hps))], fx)
        ob = xa_air_opt_loop_emit(tail(vw), "lv_ob", "i64", "l.sub", [head(vw), [sym("imm-i"), 5]], fx)
        ow = xa_air_opt_loop_emit(tail(ob), "lv_ow", "i64", "call.rt", [[sym("imm-sym"), "rt_w1d_vec_writable"], head(ob)], fx)
        cw = xa_air_opt_loop_emit(tail(ow), "lv_wok", "b1", "l.ne", [head(ow), [sym("imm-i"), 0]], fx)
        return xa_air_opt_loop_wr_conds(tail(hps), am, tail(cw), append(terms, [head(cw)]), fx)

# Cloned blocks `cblks` with every site of `sites` forced: its check block H jumps to its pass arm without its
# trailing sandbox test (`hdrop`), and its probe block W, whose values are local guard computations only (pwf site
# rule), becomes an empty jump to the in-place block P. The forced clone header is marked `lv-wfh`.
def xa_air_opt_loop_wf_force(sites, cblks, blocks, bmap, hdrop):
    if (sites is None):
        return cblks
    else:
        s = head(sites)
        hn = bmap.get(xa_air_blk_name(al_vec_ref(blocks, nth(0, s))))
        wn = bmap.get(xa_air_blk_name(al_vec_ref(blocks, nth(1, s))))
        hb = xa_air_opt_loop_find_named(cblks, hn)
        wb = xa_air_opt_loop_find_named(cblks, wn)
        hi = xa_air_blk_insts(hb)
        h2 = xa_air_opt_loop_with(hb, xa_air_pwf_take(hi, 0, al_wrap((al_len(hi) - hdrop.get(nth(0, s)))), None, None), xa_air_opt_loop_jump(nth(1, xa_air_term_args(xa_air_blk_term(hb)))))
        w2 = xa_air_opt_loop_with(wb, xa_air_list_to_vec(None), xa_air_opt_loop_jump(nth(1, xa_air_term_args(xa_air_blk_term(wb)))))
        return xa_air_opt_loop_wf_force(tail(sites), xa_air_opt_loop_replace_named(xa_air_opt_loop_replace_named(cblks, hn, h2, None), wn, w2, None), blocks, bmap, hdrop)

# Cloned blocks with the fast header named `fh` carrying the `lv-wfh` mark (xa-air-opt-loop-unforce-fn).
def xa_air_opt_loop_mark_fh(cblks, fh):
    b = xa_air_opt_loop_find_named(cblks, fh)
    return xa_air_opt_loop_replace_named(cblks, fh, xa_air_mk_blk(
        xa_air_blk_id(b),
        fh,
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        xa_air_blk_term(b),
        cons("lv-wfh", xa_air_blk_attrs(b))
    ), None)

# True when some block of `b..nb-1` carries the attribute `key`.
def xa_air_opt_loop_attr_any_p(blocks, b: int, nb: int, key):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), key)):
        return True
    else:
        return xa_air_opt_loop_attr_any_p(blocks, al_wrap((b + 1)), nb, key)

# The blocks `b..nb-1` with every `lv-wdisp` dispatch `br c F S` replaced by an unmarked `jump S` that keeps its
# parameters and instructions, as a list: LICM or GVN may have placed values there that the original loop uses.
def xa_air_opt_loop_unforce_blks(blocks, b: int, nb: int, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        return xa_air_opt_loop_unforce_blks(blocks, al_wrap((b + 1)), nb, cons(
            (
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_opt_loop_jump(nth(2, targs)),
                    None
                )
                if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "lv-wdisp")) and
                    (not (term is None)) and
                    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
                    al_num_eq(xa_list_len(targs), 3))
                else blk
            ),
            acc
        ))

# Names of the `lv-wdisp` blocks of `b..nb-1` as a set.
def xa_air_opt_loop_wdisp_names(blocks, b: int, nb: int, m):
    if (b >= nb):
        return m
    elif al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-wdisp")):
        return xa_air_opt_loop_wdisp_names(blocks, al_wrap((b + 1)), nb, map_put(m, xa_air_blk_name(al_vec_ref(blocks, b)), True))
    else:
        return xa_air_opt_loop_wdisp_names(blocks, al_wrap((b + 1)), nb, m)

# True when instruction `ins` only computes its result (a pure op, a comparison, a load, a thread-context read, the
# ownership probe or a CPU-feature query), so it can go once nothing uses that result.
def xa_air_opt_loop_dead_op_p(ins):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    k = xa_air_opt_licm_op_class(op)
    return (
        al_eq(k, sym("pure")) or
        (
            al_eq(k, sym("load")) or
            (
                al_eq(k, sym("tc-load")) or
                (
                    al_equal(op, "l.cpu.has") or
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
                                                (
                                                    al_equal(op, "l.ule") or
                                                    (
                                                        al_equal(op, "l.ugt") or
                                                        (
                                                            al_equal(op, "l.uge") or
                                                            (
                                                                al_equal(op, "call.rt") and
                                                                al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_vec_writable")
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

# Use counts `uses` with one use of every variable operand of `args` taken back.
def xa_air_opt_loop_unuse(args, uses):
    if (args is None):
        return uses
    elif al_truthy(xa_air_opt_licm_var_p(head(args))):
        c = uses.get(nth(1, head(args)))
        return xa_air_opt_loop_unuse(tail(args), (uses if (c is None) else map_put(uses, nth(1, head(args)), al_wrap((c - 1)))))
    else:
        return xa_air_opt_loop_unuse(tail(args), uses)

# Instructions insts[0..i] of a revoked dispatch, scanned last to first, minus those whose single result has no use
# left and whose op only computes it (xa-air-opt-loop-dead-op-p): the dispatch tests die with its branch, a value
# the loop uses stays. Returns (kept instructions in order . uses).
def xa_air_opt_loop_dce_insts(insts, i: int, uses, acc):
    if (i < 0):
        return cons(acc, uses)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (nth(0, head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        c = (None if (dn is None) else uses.get(dn))
        if ((not (dn is None)) and ((c is None) or (c <= 0)) and al_truthy(xa_air_opt_loop_dead_op_p(ins))):
            return xa_air_opt_loop_dce_insts(insts, al_wrap((i - 1)), xa_air_opt_loop_unuse(xa_air_inst_args(ins), uses), acc)
        else:
            return xa_air_opt_loop_dce_insts(insts, al_wrap((i - 1)), uses, cons(ins, acc))

# The blocks `b..nb-1` with the dead dispatch instructions of the blocks named in `rw` removed, as a list.
def xa_air_opt_loop_dce_blks(blocks, b: int, nb: int, rw, uses, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        if (not (xa_air_blk_name(blk) in rw)):
            return xa_air_opt_loop_dce_blks(blocks, al_wrap((b + 1)), nb, rw, uses, cons(blk, acc))
        else:
            insts = xa_air_blk_insts(blk)
            r = xa_air_opt_loop_dce_insts(insts, al_wrap((al_len(insts) - 1)), uses, None)
            return xa_air_opt_loop_dce_blks(blocks, al_wrap((b + 1)), nb, rw, tail(r), cons(xa_air_opt_loop_with(blk, xa_air_list_to_vec(head(r)), xa_air_blk_term(blk)), acc))

# ACR revocation of the writable-versioned loops of AIR-L function `fn`: every `lv-wdisp` dispatch jumps straight to
# its original, fully checked loop, the unreachable fast clones are removed, and so are the dispatch tests nothing
# uses any more. The ACR pass calls this before it puts a preemption poll, a GC safepoint, at every cycle header, so
# no forced store runs after a safepoint that follows its dispatch probe. A forced clone that is still reachable
# afterwards is a compiler error (fail closed).
def xa_air_opt_loop_unforce_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if (not al_truthy(xa_air_opt_loop_attr_any_p(blocks, 0, nb, "lv-wfh"))):
        return fn
    else:
        rw = xa_air_opt_loop_wdisp_names(blocks, 0, nb, {})
        f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_air_opt_loop_unforce_blks(blocks, 0, nb, None))))
        b1 = xa_air_fn_blocks(f1)
        n1 = al_len(b1)
        f2 = xa_air_opt_rebuild_fn(
            f1,
            xa_air_list_to_vec(xa_air_opt_loop_dce_blks(b1, 0, n1, rw, xa_air_pwf_uses(b1, 0, n1, {}), None))
        )
        if al_truthy(xa_air_opt_loop_attr_any_p(b1, 0, n1, "lv-wfh")):
            raise RuntimeError(("loop-opt: writable-versioned loop not revocable for ACR in " + str(xa_air_fn_name(fn))))
        else:
            return f2

# True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
def xa_air_opt_loop_lsr_cold_dom_p(b: int, h: int, blocks, idom, fuel: int):
    at = xa_air_blk_attrs(al_vec_ref(blocks, b))
    p = idom.get(b)
    if (al_truthy(xa_air_opt_licm_tag_p(at, "cold")) or
        al_truthy(xa_air_opt_licm_tag_p(at, "pwf-cold"))):
        return True
    elif (al_num_eq(b, h) or (fuel <= 0) or (p is None) or al_num_eq(p, b)):
        return None
    else:
        return xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_wrap((fuel - 1)))

# Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
def xa_air_opt_loop_lsr_csp_scan(blocks, b: int, nb: int, i: int, insts, ni: int):
    if (i < ni):
        op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))
        return (
            xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_wrap((i + 1)), insts, ni)
            if (not (al_equal(op, "h.catch.enter") or al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit")))
            else None
        )
    elif (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        return (
            xa_air_opt_loop_lsr_csp_scan(blocks, al_wrap((b + 1)), nb, 0, is_, al_len(is_))
            if (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler")))
            else None
        )

# Caller-saved GPR clobber width (0..8); `csp-here` applies only in `cold` blocks of CSP-eligible fns.
def xa_air_opt_loop_lsr_inst_clob(ins, csp_here) -> int:
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    c0 = (al_at(op, 0) if (al_len(op) > 0) else 0)
    if al_num_eq(c0, 108):
        if (al_equal(op, "l.store.wb") or
            al_equal(op, "l.alloc.fill") or
            al_equal(op, "l.memset") or
            al_equal(op, "l.sys")):
            return 8
        elif al_equal(op, "l.memcpy"):
            return 4
        elif al_equal(op, "l.cpu.has"):
            return 3
        elif al_equal(op, "l.isa"):
            ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa")
            if (pairp(ka) and (al_equal(tail(ka), "a64-hvc0") or al_equal(tail(ka), "a64-smc0"))):
                return 8
            else:
                return 3
        elif (al_equal(op, "l.alloc") or
            al_equal(op, "l.sdiv") or
            al_equal(op, "l.udiv") or
            al_equal(op, "l.srem") or
            al_equal(op, "l.urem") or
            al_equal(op, "l.mulh") or
            al_equal(op, "l.umulh") or
            al_equal(op, "l.cycles")):
            return 2
        elif (al_equal(op, "l.cas") or
            ((al_equal(op, "l.shl") or al_equal(op, "l.shr") or al_equal(op, "l.sar")) and
                al_truthy((
                    lambda as_:
                        (
                            pairp(as_) and
                            (pairp(tail(as_)) and al_bool((not al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")))))
                        )
                )(xa_air_inst_args(ins))))):
            return 1
        else:
            return 0
    elif al_num_eq(c0, 118):
        return 0
    elif al_num_eq(c0, 104):
        info = xa_air_op_info(op)
        if ((info is None) or (not al_num_eq((nth(5, info) & 497), 0))):
            return 8
        else:
            return 0
    elif al_num_eq(c0, 99):
        if (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw") or al_equal(op, "call.clo")):
            return 8
        elif al_equal(op, "call.rt"):
            as_ = xa_air_inst_args(ins)
            nm = xa_air_v_callee_name(as_)
            na = xa_list_len(as_)
            nd = xa_list_len(xa_air_inst_dsts(ins))
            if (al_equal(nm, "rt_w1d_hash_seed") and al_num_eq(na, 1) and al_num_eq(nd, 1)):
                return 0
            elif ((al_equal(nm, "rt_w1d_in_nursery") or al_equal(nm, "rt_w1d_vec_writable")) and
                al_num_eq(na, 2) and
                al_num_eq(nd, 1)):
                return 1
            elif (al_truthy(csp_here) and
                (not al_truthy(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins))))):
                return 0
            else:
                return 8
        elif (al_truthy(csp_here) and (al_equal(op, "call") or al_equal(op, "call.u"))):
            return 0
        else:
            return 8
    else:
        return 8

# Maximum caller-saved GPR clobber width (0..8) across `bids`; computes function CSP eligibility lazily on cold blocks.
def xa_air_opt_loop_lsr_clob(bids, fn, blocks, csp, mx: int, i: int, insts, ni: int, csp_here) -> int:
    if (mx >= 8):
        return 8
    elif (i < ni):
        k = xa_air_opt_loop_lsr_inst_clob(al_vec_ref(insts, i), csp_here)
        return xa_air_opt_loop_lsr_clob(bids, fn, blocks, csp, (k if (k > mx) else mx), al_wrap((i + 1)), insts, ni, csp_here)
    elif (bids is None):
        return mx
    else:
        blk = al_vec_ref(blocks, head(bids))
        dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")
        fa = xa_air_fn_attrs(fn)
        is_ = xa_air_blk_insts(blk)
        csp1 = (
            (
                (
                    xa_air_opt_loop_lsr_csp_scan(blocks, 0, al_len(blocks), 0, None, 0)
                    if (not al_truthy(xa_air_opt_licm_tag_p(fa, "acr-preempt")))
                    else None
                )
                if (not al_truthy(xa_air_opt_licm_tag_p(fa, "isr")))
                else None
            )
            if (al_truthy(dc) and al_eq(csp, sym("unk")))
            else csp
        )
        return xa_air_opt_loop_lsr_clob(tail(bids), fn, blocks, csp1, mx, 0, is_, al_len(is_), (csp1 if al_truthy(dc) else None))

# Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
def xa_air_opt_loop_lsr_hdr_gp(ps, n: int) -> int:
    if (ps is None):
        return n
    else:
        return xa_air_opt_loop_lsr_hdr_gp(tail(ps), (al_wrap((n + 1)) if al_eq(xa_air_opt_licm_rclass(nth(1, head(ps))), sym("gp")) else n))

# Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
def xa_air_opt_loop_lsr_canon_var(vn, fx, d: int):
    ins = (None if (d >= 8) else xa_air_opt_loop_def(vn, fx))
    if (ins is None):
        return vn
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (pairp(as_) and
            al_truthy(xa_air_opt_licm_var_p(head(as_))) and
            (al_equal(op, "l.val.bits") or
                al_equal(op, "l.fix.word") or
                al_equal(op, "l.copy") or
                al_equal(op, "h.refine"))):
            return xa_air_opt_loop_lsr_canon_var(nth(1, head(as_)), fx, al_wrap((d + 1)))
        else:
            return vn

# True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
def xa_air_opt_loop_lsr_remat_p(ins):
    return (
        (
            lambda op, as_:
                al_or(
                    (
                        (
                            (
                                (
                                    lambda tg:
                                        (
                                            al_eq(tg, sym("imm-nil")) or
                                            (
                                                al_eq(tg, sym("imm-t")) or
                                                (
                                                    al_eq(tg, sym("imm-i")) and
                                                    (
                                                        numberp(nth(1, head(as_))) and
                                                        (al_bool((nth(1, head(as_)) >= -268435456)) and al_bool((nth(1, head(as_)) < 268435456)))
                                                    )
                                                )
                                            )
                                        )
                                )(head(head(as_)))
                                if pairp(head(as_))
                                else None
                            )
                            if pairp(as_)
                            else None
                        )
                        if al_equal(op, "h.const")
                        else None
                    ),
                    lambda: (xa_air_opt_licm_no_vars_p(as_) if al_equal(op, "l.add") else None)
                )
        )(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
        if (not (ins is None))
        else None
    )

# Counts distinct meaningful live-through invariant `'gp` values read in non-cold-dominated blocks of `bids`.
def xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, ops, i: int, insts, ni: int, inv) -> int:
    if pairp(ops):
        a = head(ops)
        if al_truthy(xa_air_opt_licm_var_p(a)):
            u = xa_air_opt_loop_lsr_canon_var(nth(1, a), fx, 0)
            vt = fx[2]
            st = (
                xa_air_opt_licm_site(u, vt, fx[0])
                if ((not (u in inv)) and al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(u, vt)), sym("gp")))
                else None
            )
            add = (
                pairp(st) and
                (
                    al_bool((not (nth(0, st) in lp[1]))) and
                    al_bool((not al_truthy(xa_air_opt_loop_lsr_remat_p(nth(1, st)))))
                )
            )
            return xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, tail(ops), i, insts, ni, (map_put(inv, u, True) if al_truthy(add) else inv))
        elif (pairp(a) and al_eq(head(a), sym("blk-ref"))):
            tid = fx[1].get(nth(1, a))
            return xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, (xa_append_fast(nth(2, a), tail(ops)) if (numberp(tid) and (tid in lp[1])) else tail(ops)), i, insts, ni, inv)
        elif (pairp(a) and al_eq(head(a), sym("sw-arm"))):
            return xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, cons(nth(2, a), tail(ops)), i, insts, ni, inv)
        else:
            return xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, tail(ops), i, insts, ni, inv)
    elif (i < ni):
        return xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, xa_air_inst_args(al_vec_ref(insts, i)), al_wrap((i + 1)), insts, ni, inv)
    elif (bids is None):
        return al_len(inv)
    else:
        b = head(bids)
        blocks = fx[0]
        if al_truthy(xa_air_opt_loop_lsr_cold_dom_p(b, lp[0], blocks, fx[5], 32)):
            return xa_air_opt_loop_lsr_inv_gp(tail(bids), lp, fx, None, 0, None, 0, inv)
        else:
            blk = al_vec_ref(blocks, b)
            is_ = xa_air_blk_insts(blk)
            tm = xa_air_blk_term(blk)
            return xa_air_opt_loop_lsr_inv_gp(tail(bids), lp, fx, (None if (tm is None) else xa_air_term_args(tm)), 0, is_, al_len(is_), inv)

# Strength-reduction spec of `ins` for `mode` ('mul or 'shl), or nil: ('b K) for X*K / X<<s, ('s K) for (l.sar X 3)*K.
def xa_air_opt_loop_sr_spec(ins, lp, iv, fx, mode):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    if (not (pairp(ds) and
        (tail(ds) is None) and
        al_equal(nth(1, head(ds)), "i64") and
        al_num_eq(xa_list_len(args), 2))):
        return None
    elif (al_eq(mode, sym("mul")) and al_equal(op, "l.mul")):
        r = xa_air_opt_loop_sr_mul(nth(0, args), nth(1, args), lp, iv, fx)
        if (r is None):
            return xa_air_opt_loop_sr_mul(nth(1, args), nth(0, args), lp, iv, fx)
        else:
            return r
    elif (al_eq(mode, sym("shl")) and al_equal(op, "l.shl")):
        s = xa_air_opt_loop_imm(nth(1, args))
        if (numberp(s) and (s >= 1) and (s <= 30)):
            return xa_air_opt_loop_sr_mul(nth(0, args), [sym("imm-i"), xa_air_opt_pow2_val(s, 1)], lp, iv, fx)
        else:
            return None
    else:
        return None

# Multiplier spec of `x * k` (see xa-air-opt-loop-sr-spec), or nil.
def xa_air_opt_loop_sr_mul(x, k, lp, iv, fx):
    pn = iv[1]
    pval = iv[2]
    kc = xa_air_opt_loop_imm(k)
    xa = xa_air_opt_loop_def_args(x, fx)
    kok = (
        numberp(kc) and
        (
            al_bool((kc < 2147483648)) and
            (
                al_bool((kc > -2147483648)) and
                (al_bool((not al_num_eq(kc, 0))) and al_bool((not al_num_eq(kc, 1))))
            )
        )
    )
    if al_truthy(xa_air_opt_loop_x_p(x, pn, pval, fx)):
        if al_truthy(kok):
            return [sym("b"), kc]
        elif (al_truthy(xa_air_opt_licm_var_p(k)) and
            al_equal(xa_air_opt_licm_type_of(nth(1, k), fx[2]), "i64") and
            al_truthy(xa_air_opt_loop_inv_p(k, lp, fx))):
            return [sym("b"), k]
        else:
            return None
    elif (al_truthy(pval) and
        al_truthy(kok) and
        al_num_eq((kc & 7), 0) and
        al_equal(xa_air_opt_loop_def_op(x, fx), "l.sar") and
        al_equal(nth(1, xa), [sym("imm-i"), 3]) and
        al_truthy(xa_air_opt_loop_x_p(nth(0, xa), pn, True, fx)) and
        al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx))):
        return [sym("s"), kc]
    else:
        return None

# True when header parameter `pn` carries the `fix` fact (tagged fixnum, raw bits a multiple of 8).
def xa_air_opt_loop_fix_param_p(pn, lp, fx):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    k = xa_air_opt_loop_param_idx(hps, pn, 0)
    return (xa_air_opt_licm_tag_p(nth(2, nth(k, hps)), "fix") if (k >= 0) else None)

# Fused scan of strength-reduction candidates (dst-name spec) over non-cold-dominated blocks of `bids`, up to `lim`.
def xa_air_opt_loop_sr_cands(bids, lp, iv, fx, lim: int, mode, i: int, insts, ni: int, acc):
    if (lim <= xa_list_len(acc)):
        return acc
    elif (i < ni):
        ins = al_vec_ref(insts, i)
        sp = xa_air_opt_loop_sr_spec(ins, lp, iv, fx, mode)
        return xa_air_opt_loop_sr_cands(bids, lp, iv, fx, lim, mode, al_wrap((i + 1)), insts, ni, (acc if (sp is None) else cons([nth(0, head(xa_air_inst_dsts(ins))), sp], acc)))
    elif (bids is None):
        return acc
    else:
        b = head(bids)
        blocks = fx[0]
        if al_truthy(xa_air_opt_loop_lsr_cold_dom_p(b, lp[0], blocks, fx[5], 32)):
            return xa_air_opt_loop_sr_cands(tail(bids), lp, iv, fx, lim, mode, 0, None, 0, acc)
        else:
            is_ = xa_air_blk_insts(al_vec_ref(blocks, b))
            return xa_air_opt_loop_sr_cands(tail(bids), lp, iv, fx, lim, mode, 0, is_, al_len(is_), acc)

# Emits entry value Q0 and step S of one candidate at the dispatch block: returns ((q0 s) . state).
def xa_air_opt_loop_sr_init(cand, b0, lp, iv, fx, am, ms):
    sp = nth(1, cand)
    k = nth(1, sp)
    c = iv[5]
    cs = (al_wrap((c // 8)) if al_eq(nth(0, sp), sym("s")) else c)
    x0 = (
        xa_air_opt_loop_emit(ms, "lv_x0", "i64", "l.sar", [b0, [sym("imm-i"), 3]], fx)
        if al_eq(nth(0, sp), sym("s"))
        else cons(b0, ms)
    )
    km = (
        cons([sym("imm-i"), k], tail(x0))
        if numberp(k)
        else xa_air_opt_loop_mat(k, lp, fx, am, tail(x0), 0)
    )
    q0 = xa_air_opt_loop_emit(tail(km), "lv_q0", "i64", "l.mul", [head(x0), head(km)], fx)
    st = (
        cons([sym("imm-i"), al_wrap((cs * k))], tail(q0))
        if numberp(k)
        else xa_air_opt_loop_emit(tail(q0), "lv_qs", "i64", "l.mul", [head(km), [sym("imm-i"), cs]], fx)
    )
    return cons([head(q0), head(st)], tail(st))

# Emits Q0 and S for every candidate: returns (((q0 s) ...) . state).
def xa_air_opt_loop_sr_inits(cands, b0, lp, iv, fx, am, ms, acc):
    if (cands is None):
        return cons(reverse(acc), ms)
    else:
        r = xa_air_opt_loop_sr_init(head(cands), b0, lp, iv, fx, am, ms)
        return xa_air_opt_loop_sr_inits(tail(cands), b0, lp, iv, fx, am, tail(r), cons(head(r), acc))

# New header params (q i64), latch increments `(= (qn i64) (l.add q s))`, latch extra args, subst, and taken.
def xa_air_opt_loop_sr_names(cands, qs, fx, taken, ps, incs, las, subst):
    if (cands is None):
        return [reverse(ps), reverse(incs), reverse(las), subst, taken]
    else:
        q = xa_air_opt_licm_fresh("lv_q", "_", 0, fx[2], taken)
        qn = xa_air_opt_licm_fresh("lv_qn", "_", 0, fx[2], map_put(taken, q, True))
        return xa_air_opt_loop_sr_names(tail(cands), tail(qs), fx, map_put(map_put(taken, q, True), qn, True), cons([q, "i64"], ps), cons(
            xa_air_mk_inst([[qn, "i64"]], "l.add", [[sym("var"), q], nth(1, head(qs))], None, None, None),
            incs
        ), cons([sym("var"), qn], las), map_put(subst, nth(0, head(cands)), [sym("var"), q]))

# Removes instructions whose single destination is in `dead` from insts[i..n).
def xa_air_opt_loop_drop(insts, i: int, n: int, dead, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        return xa_air_opt_loop_drop(insts, al_wrap((i + 1)), n, dead, (acc if (pairp(ds) and (tail(ds) is None) and (nth(0, head(ds)) in dead)) else cons(ins, acc)))

# Strength reduction of one plain-add loop: admits `l.mul` up to `room`, then `l.shl` within x86-64 caller-saved GPR
# headroom `7 - clob - gp_live` (keeps 1-cycle shifts when `gp_live >= 7` instead of assuming root sharing or 16 GPRs).
def xa_air_opt_loop_lsr(fn, fx, lp, iv):
    blocks = fx[0]
    bids = lp[2]
    gp_hps = xa_air_opt_loop_lsr_hdr_gp(xa_air_blk_params(al_vec_ref(blocks, lp[0])), 0)
    room = ((2 if (gp_hps < 8) else al_wrap((10 - gp_hps))) if al_eq(iv[8], sym("add")) else 0)
    clob = (
        xa_air_opt_loop_lsr_clob(bids, fn, blocks, sym("unk"), 0, 0, None, 0, None)
        if (room > 0)
        else 8
    )
    gp_live = (
        al_wrap((gp_hps + xa_air_opt_loop_lsr_inv_gp(bids, lp, fx, None, 0, None, 0, {})))
        if (al_wrap((clob + gp_hps)) < 7)
        else 8
    )
    avail = al_wrap((al_wrap((7 - clob)) - gp_live))
    shl_room = (0 if (avail <= 0) else (avail if (avail < room) else room))
    c1 = (
        xa_air_opt_loop_sr_cands(bids, lp, iv, fx, room, sym("mul"), 0, None, 0, None)
        if (room > 0)
        else None
    )
    cands = reverse(
        (
            xa_air_opt_loop_sr_cands(bids, lp, iv, fx, shl_room, sym("shl"), 0, None, 0, c1)
            if (xa_list_len(c1) < shl_room)
            else c1
        )
    )
    if (cands is None):
        return None
    else:
        dk = xa_air_opt_loop_disp(lp, fx, {})
        b0 = xa_air_opt_loop_b0_lp(lp, iv, dk, xa_air_opt_loop_ms(dk[3]), fx)
        ir = xa_air_opt_loop_sr_inits(cands, head(b0), lp, iv, fx, dk[2], tail(b0), None)
        return xa_air_opt_loop_lsr_apply(fn, fx, lp, cands, dk, ir)

# Rewriting half of xa-air-opt-loop-lsr: adds Q header params and latch increments, drops candidates, substitutes uses.
def xa_air_opt_loop_lsr_apply(fn, fx, lp, cands, dk, ir):
    blocks = fx[0]
    h = lp[0]
    la = lp[3]
    ms = tail(ir)
    dead = xa_air_opt_loop_cand_set(cands, {})
    nm = xa_air_opt_loop_sr_names(cands, head(ir), fx, ms[1], None, None, None, {})
    hblk = al_vec_ref(blocks, h)
    lblk = al_vec_ref(blocks, la)
    lins = xa_air_blk_insts(lblk)
    h2 = xa_air_mk_blk(
        h,
        xa_air_blk_name(hblk),
        append(xa_air_blk_params(hblk), nth(0, nm)),
        xa_air_blk_insts(hblk),
        xa_air_blk_term(hblk),
        xa_air_blk_attrs(hblk)
    )
    l2 = xa_air_opt_loop_with(lblk, xa_air_list_to_vec(append(xa_air_opt_loop_drop(lins, 0, al_len(lins), dead, None), nth(1, nm))), xa_air_opt_loop_rt_term(xa_air_blk_term(lblk), {}, lp[5], nth(2, nm)))
    rm = xa_air_opt_loop_drop_blks(lp[2], blocks, dead, map_put(map_put({}, la, l2), h, h2))
    dterm = xa_air_opt_loop_jump([
        sym("blk-ref"),
        lp[5],
        append(xa_air_opt_loop_param_vars(dk[1], None), xa_air_opt_loop_q0s(head(ir), None))
    ])
    dblk = xa_air_opt_loop_disp_blk(dk, [ms[0], nth(4, nm), ms[2]], dterm)
    f1 = xa_air_opt_loop_assemble(fn, fx, lp, rm, [dblk], dk[0])
    bs = xa_air_fn_blocks(f1)
    return cons(
        xa_air_opt_rebuild_fn(f1, xa_air_opt_apply_subst_blks(bs, 0, al_len(bs), nth(3, nm), None)),
        [lp[5]]
    )

# Entry values Q0 of the candidate inits.
def xa_air_opt_loop_q0s(inits, acc):
    if (inits is None):
        return reverse(acc)
    else:
        return xa_air_opt_loop_q0s(tail(inits), cons(nth(0, head(inits)), acc))

# Set of candidate destination names.
def xa_air_opt_loop_cand_set(cands, m):
    if (cands is None):
        return m
    else:
        return xa_air_opt_loop_cand_set(tail(cands), map_put(m, nth(0, head(cands)), True))

# Drops the candidate instructions from every loop block into the replacement map (keeping prior replacements).
def xa_air_opt_loop_drop_blks(bids, blocks, dead, rm):
    if (bids is None):
        return rm
    else:
        blk = (rm.get(head(bids)) if (head(bids) in rm) else al_vec_ref(blocks, head(bids)))
        is_ = xa_air_blk_insts(blk)
        return xa_air_opt_loop_drop_blks(tail(bids), blocks, dead, map_put(rm, head(bids), xa_air_opt_loop_with(blk, xa_air_list_to_vec(xa_air_opt_loop_drop(is_, 0, al_len(is_), dead, None)), xa_air_blk_term(blk))))

# True when no loop block is `cold` (tiny hot loops only).
def xa_air_opt_loop_no_cold_p(bids, blocks):
    if (bids is None):
        return True
    elif al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, head(bids))), "cold")):
        return None
    else:
        return xa_air_opt_loop_no_cold_p(tail(bids), blocks)

# Unroll factor of a canonical loop with induction record `iv`: 4, 2, or 0 when the loop is not a tiny pure loop.
def xa_air_opt_loop_factor(lp, iv, fx):
    blocks = fx[0]
    bids = lp[2]
    n = xa_air_opt_loop_ninsts(bids, blocks, 0)
    sum_2 = xa_air_opt_licm_summary(
        bids,
        xa_air_opt_licm_bm_init(blocks, 0, al_len(blocks), {}),
        blocks,
        [None, None, None]
    )
    return xa_word_loop_unroll_factor(bids, blocks, n, sum_2, lp, fx)

# Clones the loop `f` times: returns (copies . taken) with copies a list of #(blocks bmap vmap).
def xa_air_opt_loop_copies(blks, fx, f: int, taken, acc):
    if (f <= 0):
        return cons(reverse(acc), taken)
    else:
        cl = xa_air_opt_loop_clone(blks, fx, "_lu", taken)
        return xa_air_opt_loop_copies(blks, fx, al_wrap((f - 1)), cl[3], cons(cl, acc))

# Rewrites copy j of the unrolled body: its header ends in `br (l.lt X_j Lm) T_j H` for j = 0 and in a jump to T_j
# otherwise, and its latch edge enters the header of the next copy (copy 0 after the last).
def xa_air_opt_loop_unroll_copy(cl, next_hn, lp, iv, fx, lm, cu):
    bmap = cl[1]
    vmap = cl[2]
    hn = bmap.get(lp[5])
    ln = bmap.get(xa_air_blk_name(al_vec_ref(fx[0], lp[3])))
    hb = xa_air_opt_loop_find_named(cl[0], hn)
    tref = nth((2 if al_truthy(iv[11]) else 1), xa_air_term_args(xa_air_blk_term(hb)))
    hb2 = (
        xa_air_mk_blk(
            -1,
            xa_air_blk_name(hb),
            xa_word_loop_strip_range_params(xa_air_blk_params(hb), None),
            xa_air_blk_insts(hb),
            xa_air_opt_loop_jump(tref),
            xa_air_blk_attrs(hb)
        )
        if (cu is None)
        else xa_air_opt_loop_unroll_head(hb, tref, lp, iv, vmap, lm, cu)
    )
    b0 = xa_air_opt_loop_replace_named(cl[0], hn, hb2, None)
    b1 = (b0 if (cu is None) else xa_air_opt_loop_move_tick(b0, hn, nth(1, tref)))
    lb = xa_air_opt_loop_find_named(b1, ln)
    return xa_air_opt_loop_replace_named(b1, ln, xa_air_opt_loop_retarget(lb, map_put({}, hn, next_hn), None, None), None)

# Attribute list without `loop-header` items.
def xa_air_opt_loop_no_lh(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif al_equal(str(head(attrs)), "loop-header"):
        return xa_air_opt_loop_no_lh(tail(attrs), acc)
    else:
        return xa_air_opt_loop_no_lh(tail(attrs), cons(head(attrs), acc))

# Moves the `loop-header` mark of copy 0 from its header `hn` to its guard's true block `tn`: the sandbox fuel tick then runs
# once per iteration, and a failing guard reaches the original header (which ticks) without a second tick. A header
# without the mark leaves `blks` unchanged.
def xa_air_opt_loop_move_tick(blks, hn, tn):
    hb = xa_air_opt_loop_find_named(blks, hn)
    tb = xa_air_opt_loop_find_named(blks, tn)
    if (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(hb), "loop-header"))):
        return blks
    else:
        h2 = xa_air_mk_blk(
            -1,
            xa_air_blk_name(hb),
            xa_air_blk_params(hb),
            xa_air_blk_insts(hb),
            xa_air_blk_term(hb),
            xa_air_opt_loop_no_lh(xa_air_blk_attrs(hb), None)
        )
        t2 = xa_air_mk_blk(
            -1,
            tn,
            xa_air_blk_params(tb),
            xa_air_blk_insts(tb),
            xa_air_blk_term(tb),
            cons("loop-header", xa_air_opt_loop_no_lh(xa_air_blk_attrs(tb), None))
        )
        return xa_air_opt_loop_replace_named(xa_air_opt_loop_replace_named(blks, hn, h2, None), tn, t2, None)

# Header of copy 0: appends `(= (cu b1) (l.lt X_0 Lm))` and branches to T_0 or to the original header.
def xa_air_opt_loop_unroll_head(hb, tref, lp, iv, vmap, lm, cu):
    x = iv[3]
    x0 = (vmap.get(nth(1, x)) if (nth(1, x) in vmap) else x)
    ci = xa_air_mk_inst([[cu, "b1"]], "l.lt", [x0, lm], None, None, None)
    insts = xa_air_blk_insts(hb)
    return xa_air_opt_loop_with(hb, xa_air_opt_licm_vec_append(insts, 0, al_len(insts), [ci], None), xa_air_mk_term(
        "br",
        [
            [sym("var"), cu],
            tref,
            [sym("blk-ref"), lp[5], xa_air_opt_loop_param_vars(xa_air_blk_params(hb), None)]
        ],
        None,
        None
    ))

# Rewrites every copy (j = 0..f-1, `hs` the headers from copy j on, `h0` the header of copy 0) and concatenates
# their blocks.
def xa_air_opt_loop_unroll_all(cls, hs, h0, lp, iv, fx, lm, cu, j: int, acc):
    if (cls is None):
        return acc
    else:
        next = (h0 if (tail(hs) is None) else nth(1, hs))
        return xa_air_opt_loop_unroll_all(tail(cls), tail(hs), h0, lp, iv, fx, lm, cu, al_wrap((j + 1)), append(
            acc,
            xa_air_opt_loop_unroll_copy(head(cls), next, lp, iv, fx, lm, (cu if al_num_eq(j, 0) else None))
        ))

# Copy header names of the clone list.
def xa_air_opt_loop_copy_hns(cls, hn, acc):
    if (cls is None):
        return reverse(acc)
    else:
        return xa_air_opt_loop_copy_hns(tail(cls), hn, cons(head(cls)[1].get(hn), acc))

# Unrolling of one tiny canonical loop: returns (new-fn . header-names) or nil.
def xa_air_opt_loop_unroll(fn, fx, lp, iv):
    f = xa_air_opt_loop_factor(lp, iv, fx)
    k = al_wrap((al_wrap((f - 1)) * iv[5]))
    if (al_num_eq(f, 0) or (k >= 1048576)):
        return None
    else:
        dk = xa_air_opt_loop_disp(lp, fx, {})
        ml = xa_air_opt_loop_mat(iv[4], lp, fx, dk[2], xa_air_opt_loop_ms(dk[3]), 0)
        if (ml is None):
            return None
        else:
            lm = xa_air_opt_loop_emit(tail(ml), "lv_lm", "i64", "l.sub", [head(ml), [sym("imm-i"), k]], fx)
            ok = xa_air_opt_loop_emit(tail(lm), "lv_uk", "b1", "l.lt", [head(lm), head(ml)], fx)
            return xa_air_opt_loop_unroll_apply(fn, fx, lp, iv, f, dk, head(lm), ok)

# Rewriting half of xa-air-opt-loop-unroll: builds the copies, chains them, and dispatches on the wrap test.
def xa_air_opt_loop_unroll_apply(fn, fx, lp, iv, f, dk, lm, ok):
    blocks = fx[0]
    ms = tail(ok)
    cp = xa_air_opt_loop_copies(xa_air_opt_loop_cur_blks(lp[2], {}, blocks, None), fx, f, ms[1], None)
    cu = xa_air_opt_licm_fresh("lv_cu", "_", 0, fx[2], tail(cp))
    hns = xa_air_opt_loop_copy_hns(head(cp), lp[5], None)
    cblks = xa_air_opt_loop_unroll_all(head(cp), hns, head(hns), lp, iv, fx, lm, cu, 0, None)
    dps = xa_air_opt_loop_param_vars(dk[1], None)
    dterm = xa_air_mk_term(
        "br",
        [head(ok), [sym("blk-ref"), head(hns), dps], [sym("blk-ref"), lp[5], dps]],
        None,
        None
    )
    dblk = xa_air_opt_loop_disp_blk(dk, ms, dterm)
    return cons(xa_air_opt_loop_assemble(fn, fx, lp, {}, cons(dblk, cblks), dk[0]), cons(lp[5], hns))

# True when operand `a` (a variable, edge reference or switch arm, recursively) only reads values that dominate
# position `i` of reachable block `b` (block parameters sit at position -1) and every edge matches its target's arity.
def xa_air_opt_loop_dom_ops_p(ops, b, i: int, fx):
    if (ops is None):
        return True
    else:
        a = head(ops)
        if al_truthy(xa_air_opt_loop_ref_p(a)):
            return (
                xa_air_opt_loop_dom_ops_p(append(nth(2, a), tail(ops)), b, i, fx)
                if al_truthy(xa_air_opt_loop_arity_p(a, fx))
                else None
            )
        elif (pairp(a) and al_eq(head(a), sym("sw-arm"))):
            return xa_air_opt_loop_dom_ops_p(cons(nth(2, a), tail(ops)), b, i, fx)
        elif (not al_truthy(xa_air_opt_licm_var_p(a))):
            return xa_air_opt_loop_dom_ops_p(tail(ops), b, i, fx)
        elif al_truthy(xa_air_opt_loop_dom_use_p(fx[2].get(nth(1, a)), b, i, fx)):
            return xa_air_opt_loop_dom_ops_p(tail(ops), b, i, fx)
        else:
            return None

# True when block reference `r` names an existing block and passes one argument of the right type per parameter.
def xa_air_opt_loop_arity_p(r, fx):
    t0 = fx[1].get(nth(1, r))
    return (
        (
            xa_air_opt_loop_arg_types_p(nth(2, r), xa_air_blk_params(al_vec_ref(fx[0], t0)), fx)
            if al_num_eq(xa_list_len(nth(2, r)), xa_list_len(xa_air_blk_params(al_vec_ref(fx[0], t0))))
            else None
        )
        if numberp(t0)
        else None
    )

# True when every variable edge argument has its target parameter's type (immediates are not checked).
def xa_air_opt_loop_arg_types_p(args, ps, fx):
    if ((args is None) or (ps is None)):
        return True
    elif (al_truthy(xa_air_opt_licm_var_p(head(args))) and
        (not al_equal(xa_air_opt_licm_type_of(nth(1, head(args)), fx[2]), nth(1, head(ps))))):
        return None
    else:
        return xa_air_opt_loop_arg_types_p(tail(args), tail(ps), fx)

# True when the value-table entry `e` of a used value defines it before position `i` of block `b` or in a dominator.
def xa_air_opt_loop_dom_use_p(e, b, i: int, fx):
    return (
        (
            (
                (al_bool((nth(4, e) < i)) if al_num_eq(nth(3, e), b) else xa_air_v_dom_p(nth(3, e), b, fx[5]))
                if numberp(nth(4, e))
                else None
            )
            if numberp(nth(3, e))
            else None
        )
        if pairp(e)
        else None
    )

# True when every instruction and the terminator of reachable block `b` read only dominating values.
def xa_air_opt_loop_dom_insts_p(insts, i: int, n: int, b, fx):
    if (i >= n):
        return True
    else:
        return (
            xa_air_opt_loop_dom_insts_p(insts, al_wrap((i + 1)), n, b, fx)
            if al_truthy(xa_air_opt_loop_dom_ops_p(xa_air_inst_args(al_vec_ref(insts, i)), b, i, fx))
            else None
        )

# SSA safety net over the reachable blocks `rpo` of a rewritten function: every use is dominated by its definition.
def xa_air_opt_loop_ssa_ok_p(rpo, fx):
    if (rpo is None):
        return True
    else:
        blk = al_vec_ref(fx[0], head(rpo))
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        term = xa_air_blk_term(blk)
        return (
            (
                xa_air_opt_loop_ssa_ok_p(tail(rpo), fx)
                if al_truthy(xa_air_opt_loop_dom_ops_p((None if (term is None) else xa_air_term_args(term)), head(rpo), n, fx))
                else None
            )
            if al_truthy(xa_air_opt_loop_dom_insts_p(insts, 0, n, head(rpo), fx))
            else None
        )

# True when a rewritten function keeps SSA dominance on its reachable blocks (checked before it is accepted).
def xa_air_opt_loop_fn_ok_p(fn):
    blocks = xa_air_fn_blocks(fn)
    blkidx = xa_air_fn_blkidx(fn)
    pri = xa_air_opt_blks_pri(blocks, blkidx)
    fx = [blocks, blkidx, xa_air_fn_valtbl(fn), nth(0, pri), nth(1, pri), nth(2, pri), None, None]
    return xa_air_opt_loop_ssa_ok_p(nth(1, pri), fx)

# Applies transformation `kind` ('bce, 'lsr or 'unroll) to a canonical loop: (new-fn . header-names) or nil.
def xa_air_opt_loop_apply(kind, fn, fx, lp, iv):
    if al_eq(kind, sym("bce")):
        return xa_air_opt_loop_bce(fn, fx, lp, iv)
    elif al_eq(kind, sym("lsr")):
        return xa_air_opt_loop_lsr(fn, fx, lp, iv)
    else:
        return xa_air_opt_loop_unroll(fn, fx, lp, iv)

# Marks `kind` done for every header name.
def xa_air_opt_loop_mark(kind, names, done):
    if (names is None):
        return done
    else:
        return xa_air_opt_loop_mark(kind, tail(names), map_put(done, (str(kind) + (":" + head(names))), True))

# Gives an entry-block loop header a fresh empty preheader so the header has a unique outside predecessor.
def xa_air_opt_loop_canon_entry(fn, fx):
    blks = xa_air_opt_licm_vec_to_list(fx[0], al_wrap((al_len(fx[0]) - 1)), None)
    return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_air_opt_licm_entry_pre(blks, None, fx[1], fx[2])))

# Function `fn` with a fresh block O passing its parameters (copies of header h's, facts kept) on to h, entered instead
# of h by the predecessors `ps`: the outside ones and all latches but one (that latch alone then closes an inner loop
# nested in O's, as LLVM's loop-simplify separates nested loops), or every latch (O then is the only latch).
def xa_air_opt_loop_fwd(fn, fx, h: int, ps):
    blocks = fx[0]
    hb = al_vec_ref(blocks, h)
    on = xa_air_opt_loop_fresh_blk(xa_air_blk_name(hb), "_lo", 0, fx[1], {})
    r = xa_air_opt_loop_name_vals(xa_air_blk_params(hb), fx, {}, map_put({}, on, True))
    ops = xa_air_opt_loop_ren_params(xa_air_blk_params(hb), head(r), None)
    ob = xa_air_mk_blk(
        -1,
        on,
        ops,
        xa_air_list_to_vec(None),
        xa_air_opt_loop_jump([sym("blk-ref"), xa_air_blk_name(hb), xa_air_opt_loop_param_vars(ops, None)]),
        None
    )
    return xa_air_opt_rebuild_fn(
        fn,
        xa_air_list_to_vec(xa_air_opt_loop_blk_list(blocks, 0, al_len(blocks), xa_air_opt_loop_fwd_rm(ps, blocks, map_put({}, xa_air_blk_name(hb), on), {}), [ob], None))
    )

# Replacement map retargeting, through `bm`, the edges of every block of `ps`.
def xa_air_opt_loop_fwd_rm(ps, blocks, bm, rm):
    if (ps is None):
        return rm
    else:
        return xa_air_opt_loop_fwd_rm(tail(ps), blocks, bm, map_put(rm, head(ps), xa_air_opt_loop_retarget(al_vec_ref(blocks, head(ps)), bm, None, None)))

# True when block `tgt` is reachable from worklist `wl` without passing through blocks `s1` or `s2`.
def xa_air_opt_loop_reaches_p(wl, tgt: int, s1: int, s2: int, fx, seen):
    if (wl is None):
        return None
    else:
        b = head(wl)
        if (not numberp(b)):
            return xa_air_opt_loop_reaches_p(tail(wl), tgt, s1, s2, fx, seen)
        elif al_num_eq(b, tgt):
            return True
        elif (al_num_eq(b, s1) or al_num_eq(b, s2) or (b in seen)):
            return xa_air_opt_loop_reaches_p(tail(wl), tgt, s1, s2, fx, seen)
        else:
            return xa_air_opt_loop_reaches_p(xa_air_opt_loop_ref_ids(xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], b)), fx[1], tail(wl)), tgt, s1, s2, fx, map_put(seen, b, True))

# BCE of a loop of header `h` with the latches `ls`, rebuilt by xa-air-opt-loop-fwd: first with every latch merged
# (the paths of one loop body), then (two latches) with each latch in turn, largest natural loop first, closing an
# inner loop whose guard exit reaches the separated outer latch: (new-fn . header-names) or nil. `cs` lists
# `(preds . outer-latch)` candidates; an inner loop needs at least `mn` (4) checks to pay for its per-outer-trip guard.
def xa_air_opt_loop_sep_bce(cs, fn, fx, h: int, mn: int):
    if (cs is None):
        return None
    else:
        cand = head(cs)
        f1 = xa_air_opt_loop_fwd(fn, fx, h, head(cand))
        fx1 = xa_air_opt_loop_fcx(f1)
        lp = (None if (fx1 is None) else xa_air_opt_loop_rec_n(h, fx1, 128))
        iv = (xa_air_opt_loop_iv_x(lp, fx1, 2) if ((not (lp is None)) and numberp(lp[4])) else None)
        ok = (
            (
                True
                if (tail(cand) is None)
                else xa_air_opt_loop_reaches_p([fx1[1].get(nth(1, iv[7]))], tail(cand), h, lp[4], fx1, {})
            )
            if (not (iv is None))
            else None
        )
        r = (None if (not al_truthy(ok)) else xa_air_opt_loop_bce_n(f1, fx1, lp, iv, mn))
        if (r is None):
            return xa_air_opt_loop_sep_bce(tail(cs), fn, fx, h, 4)
        else:
            return r

# Candidate `(preds . outer-latch)` entries of xa-air-opt-loop-sep-bce for header `h` with latches `ls`: all latches
# merged (`outer-latch` nil), then, for two latches only, each by decreasing natural-loop size with every other pred.
def xa_air_opt_loop_sep_sets(ls, fx, h: int):
    return cons(
        cons(ls, None),
        (
            None
            if pairp(tail(tail(ls)))
            else (
                lambda ord, ps:
                    [
                        cons(xa_air_opt_licm_outside_preds(ps, map_put({}, nth(0, ord), True), None), nth(1, ord)),
                        cons(xa_air_opt_licm_outside_preds(ps, map_put({}, nth(1, ord), True), None), nth(0, ord))
                    ]
            )(xa_air_opt_loop_by_size(ls, fx, h, None), fx[3].get(h))
        )
    )

# Latches `ls` of header `h` by decreasing natural-loop size, inserted as (latch size) into `acc`.
def xa_air_opt_loop_by_size(ls, fx, h: int, acc):
    if (ls is None):
        return xa_air_opt_loop_ck_bids(acc, None)
    else:
        sz = xa_air_opt_loop_ninsts(map_keys(xa_air_opt_licm_body_wl([head(ls)], map_put({}, h, True), fx[3], fx[7])), fx[0], 0)
        return xa_air_opt_loop_by_size(tail(ls), fx, h, xa_air_opt_loop_ins_desc([head(ls), sz], acc, None))

# List `ps` of (latch size) with `x` inserted before the first entry of a smaller size.
def xa_air_opt_loop_ins_desc(x, ps, acc):
    if ((ps is None) or (nth(1, x) > nth(1, head(ps)))):
        return xa_rev_prepend(acc, cons(x, ps))
    else:
        return xa_air_opt_loop_ins_desc(x, tail(ps), cons(head(ps), acc))

# Tries `kind` on the headers `hdrs` (inner loops first): returns (fn done real-p), or nil when no header is left.
# BCE takes loops of up to 128 blocks and guards down the header's spine, and 'mbce only multi-latch loops (2 to 4
# latches, xa-air-opt-loop-sep-bce); strength reduction takes the mode-1 guards, unrolling only the mode-0 ones.
def xa_air_opt_loop_try(kind, hdrs, fn, fx, done):
    if (hdrs is None):
        return None
    else:
        h = head(hdrs)
        hn = xa_air_blk_name(al_vec_ref(fx[0], h))
        bi = fx[1]
        key = (str(kind) + (":" + hn))
        bce = (al_eq(kind, sym("bce")) or al_eq(kind, sym("mbce")))
        skip = (
            True
            if (key in done)
            else al_or(
                (
                    (al_bool(((hn + "_lf0") in bi)) or al_bool(((hn + "_lve0") in bi)))
                    if al_truthy(bce)
                    else None
                ),
                lambda: (al_eq(kind, sym("unroll")) and al_bool(((hn + "_lu0") in bi)))
            )
        )
        ls = fx[6].get(h)
        lp = (None if al_truthy(skip) else xa_air_opt_loop_rec_n(h, fx, (128 if al_truthy(bce) else 24)))
        iv = (
            None
            if (lp is None)
            else xa_air_opt_loop_iv_x(lp, fx, (2 if al_truthy(bce) else (1 if al_eq(kind, sym("lsr")) else 0)))
        )
        if al_truthy(skip):
            return xa_air_opt_loop_try(kind, tail(hdrs), fn, fx, map_put(done, key, True))
        elif (al_eq(kind, sym("mbce")) and (lp is None) and pairp(tail(ls)) and (xa_list_len(ls) <= 4)):
            if al_num_eq(h, 0):
                return [xa_air_opt_loop_canon_entry(fn, fx), done, None]
            else:
                return xa_air_opt_loop_took(kind, xa_air_opt_loop_sep_bce(xa_air_opt_loop_sep_sets(ls, fx, h), fn, fx, h, 1), hdrs, fn, fx, done, key)
        elif ((iv is None) or al_eq(kind, sym("mbce"))):
            return xa_air_opt_loop_try(kind, tail(hdrs), fn, fx, map_put(done, key, True))
        elif al_eq(lp[4], sym("entry")):
            return [xa_air_opt_loop_canon_entry(fn, fx), done, None]
        else:
            return xa_air_opt_loop_took(kind, xa_air_opt_loop_apply(kind, fn, fx, lp, iv), hdrs, fn, fx, done, key)

# Outcome of xa-air-opt-loop-try for the rewrite `r` (or nil) of loop `key`: (fn done t) when it keeps SSA dominance
# (xa-air-opt-loop-fn-ok-p), else the search goes on past the loop.
def xa_air_opt_loop_took(kind, r, hdrs, fn, fx, done, key):
    if ((r is None) or (not al_truthy(xa_air_opt_loop_fn_ok_p(head(r))))):
        return xa_air_opt_loop_try(kind, tail(hdrs), fn, fx, map_put(done, key, True))
    else:
        return [head(r), xa_air_opt_loop_mark(kind, tail(r), map_put(done, key, True)), True]

# Runs `kind` until no loop is left, the budget is spent or the function has grown past 600 blocks: (fn done count).
def xa_air_opt_loop_phase(kind, fn, done, cnt: int, left: int):
    r = xa_air_opt_loop_phase_c(kind, fn, done, cnt, left, None)
    return [nth(0, r), nth(1, r), nth(2, r)]

# Function context of `fn` (xa-air-opt-loop-fcx), reusing `cache` `(fn0 . fx0)` when `fn` is still the very function
# `fx0` was built for: a phase that rewrites nothing hands its context on, so a loop-carrying function whose loops no
# phase transforms builds its CFG, RPO and dominator tables once instead of once per phase.
def xa_air_opt_loop_fcx_c(fn, cache):
    if (pairp(cache) and al_eq(head(cache), fn)):
        return tail(cache)
    else:
        return xa_air_opt_loop_fcx(fn)

# xa-air-opt-loop-phase threading the context cache `cache` (or nil): (fn done count cache), the returned cache
# holding the context of the returned function when one was built for it.
def xa_air_opt_loop_phase_c(kind, fn, done, cnt: int, left: int, cache):
    fx = (
        None
        if ((left <= 0) or (al_len(xa_air_fn_blocks(fn)) > 600))
        else xa_air_opt_loop_fcx_c(fn, cache)
    )
    if (fx is None):
        return [fn, done, cnt, (cache if (pairp(cache) and al_eq(head(cache), fn)) else None)]
    else:
        r = xa_air_opt_loop_try(kind, xa_air_opt_licm_headers(fx[4], fx[6], None), fn, fx, done)
        if (r is None):
            return [fn, done, cnt, cons(fn, fx)]
        else:
            return xa_air_opt_loop_phase_c(kind, nth(0, r), nth(1, r), (al_wrap((cnt + 1)) if al_truthy(nth(2, r)) else cnt), al_wrap((left - 1)), None)

# Runs nested fact propagation, BCE, 128-bit SIMD vectorization (skipped for functions marked `no-loop-vec`; every
# target, wasm32 SIMD128 included, lowers the vector ops), multi-latch BCE (only when vectorization, whose two-latch trace and SLP forms
# serve those loops better, rewrote nothing), strength-reduction and unrolling phases: returns (fn count). Phases share
# one function context while none of them rewrites the function (xa-air-opt-loop-fcx-c).
def xa_air_opt_loop_phases(fn):
    fx0 = xa_air_opt_loop_fcx(fn)
    f0 = (fn if (fx0 is None) else xa_air_opt_loop_prop_facts_fx(fn, fx0))
    p1 = xa_air_opt_loop_phase_c(sym("bce"), f0, {}, 0, 6, (cons(fn, fx0) if al_eq(f0, fn) else None))
    f1a = (xa_air_opt_l_fn_core(nth(0, p1)) if (nth(2, p1) > 0) else nth(0, p1))
    f1b = (xa_word_l_bce_sar_fn(f1a) if (nth(2, p1) > 0) else f1a)
    f1 = (f1a if al_eq(f1b, f1a) else xa_air_opt_l_fn_core(f1b))
    no_vec = al_or(
        xa_air_opt_licm_tag_p(xa_air_fn_attrs(f1), "no-loop-vec"),
        lambda: xa_air_opt_licm_tag_p(xa_air_fn_attrs(f1), "opt-size")
    )
    pv = (
        [f1, nth(1, p1), nth(2, p1)]
        if al_truthy(no_vec)
        else xa_air_opt_loop_vec_phase_all(f1, nth(1, p1), nth(2, p1), 4)
    )
    vd = al_bool((nth(2, pv) > nth(2, p1)))
    f2 = (xa_air_opt_l_fn_core(nth(0, pv)) if al_truthy(vd) else nth(0, pv))
    pm = (
        [f2, nth(1, pv), nth(2, pv), None]
        if al_truthy(vd)
        else xa_air_opt_loop_phase_c(sym("mbce"), f2, nth(1, pv), nth(2, pv), 6, nth(3, p1))
    )
    f3 = (xa_air_opt_l_fn_core(nth(0, pm)) if (nth(2, pm) > nth(2, pv)) else nth(0, pm))
    p2 = xa_air_opt_loop_phase_c(sym("lsr"), f3, nth(1, pm), nth(2, pm), 6, nth(3, pm))
    p3 = xa_air_opt_loop_phase_c(sym("unroll"), nth(0, p2), nth(1, p2), nth(2, p2), 6, nth(3, p2))
    return [nth(0, p3), nth(2, p3)]

# Public AIR-L loop pass: loop BCE versioning, IV strength reduction and selective unrolling on `loop-opt`
# functions, followed by the AIR-L core cleanup and LICM. Returns the input function unchanged when nothing applies.
def xa_air_opt_loop_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    blkidx = xa_air_fn_blkidx(fn)
    if ((nb <= 1) or (nb > 800) or (blkidx is None)):
        return fn
    elif (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    elif (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))):
        return fn
    elif al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)):
        return fn
    elif al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks)):
        return fn
    else:
        r = ([fn, 0] if (nb > 400) else xa_air_opt_loop_phases(fn))
        f1 = (fn if al_num_eq(nth(1, r), 0) else xa_word_loop_post_opt(nth(0, r)))
        f2 = xa_air_opt_r3_ml_loop_fn(f1)
        if al_eq(f2, f1):
            return f1
        else:
            return xa_word_loop_post_opt(f2)

# Applies xa-air-opt-loop-fn to every function of an AIR-L module record.
def xa_air_opt_loop_mod(lmod):
    return xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_air_opt_loop_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )

# Tail-recursive function-list loop backing xa-air-opt-loop-mod.
def xa_air_opt_loop_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_loop_fns(tail(fns), cons(xa_air_opt_loop_fn(head(fns)), acc))

# Unwrap loop-invariant header params and single-predecessor block params to their canonical incoming operand (depth <= 8).
def xa_air_opt_lv_mmt_unwrap_inv(op, lp, fx, d: int):
    if ((d >= 8) or (not al_truthy(xa_air_opt_licm_var_p(op)))):
        return op
    else:
        vn = nth(1, op)
        blocks = fx[0]
        site = xa_air_opt_licm_site(vn, fx[2], blocks)
        bid = (nth(0, site) if (pairp(site) and (nth(1, site) is None)) else -1)
        blk = (al_vec_ref(blocks, bid) if (bid >= 0) else None)
        k = (-1 if (blk is None) else xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, 0))
        preds = (None if (k < 0) else fx[3].get(bid))
        pid = (lp[4] if (al_num_eq(bid, lp[0]) and
            al_truthy(xa_air_opt_loop_inv_param_p(vn, lp, fx)) and
            numberp(lp[4])) else (head(preds) if ((bid > 0) and pairp(preds) and (tail(preds) is None)) else -1))
        arg = (
            None
            if (pid < 0)
            else xa_air_opt_lv_uniq_refs_arg(
                xa_air_opt_loop_blk_refs(al_vec_ref(blocks, pid)),
                xa_air_blk_name(blk),
                k,
                None
            )
        )
        if ((arg is None) or al_eq(arg, sym("many")) or al_equal(arg, op)):
            return op
        else:
            return xa_air_opt_lv_mmt_unwrap_inv(arg, lp, fx, al_wrap((d + 1)))

# Whether untagged `i64` select operand `arg` matches compare operand `c` (untagged `i64` or tagged `8*x`).
def xa_air_opt_lv_mmt_sel_same_p(arg, c, lp, fx):
    if al_equal(arg, c):
        return True
    elif (pairp(arg) and
        al_eq(head(arg), sym("imm-i")) and
        numberp(nth(1, arg)) and
        al_equal(c, [sym("imm-i"), (8 * nth(1, arg))])):
        return True
    elif (al_equal(xa_air_opt_loop_def_op(c, fx), "l.shl") and
        al_equal(xa_air_opt_loop_def_args(c, fx), [arg, [sym("imm-i"), 3]])):
        return True
    elif (al_equal(xa_air_opt_loop_def_op(arg, fx), "l.sar") and
        al_equal(nth(1, xa_air_opt_loop_def_args(arg, fx)), [sym("imm-i"), 3])):
        sa = nth(0, xa_air_opt_loop_def_args(arg, fx))
        return (
            al_equal(sa, c) or
            (
                al_equal(xa_air_opt_loop_def_op(sa, fx), "l.val.bits") and
                (
                    al_equal(xa_air_opt_loop_def_op(c, fx), "l.val.bits") and
                    al_equal(xa_air_opt_lv_mmt_unwrap_inv(head(xa_air_opt_loop_def_args(sa, fx)), lp, fx, 0), xa_air_opt_lv_mmt_unwrap_inv(head(xa_air_opt_loop_def_args(c, fx)), lp, fx, 0))
                )
            )
        )
    elif (al_equal(xa_air_opt_loop_def_op(arg, fx), "l.select") and
        al_equal(xa_air_opt_loop_def_op(c, fx), "l.val.bits")):
        sa = xa_air_opt_loop_def_args(arg, fx)
        cv = head(xa_air_opt_loop_def_args(c, fx))
        ca = (
            xa_air_opt_loop_def_args(cv, fx)
            if al_equal(xa_air_opt_loop_def_op(cv, fx), "l.select")
            else None
        )
        return (
            (
                (
                    (
                        xa_air_opt_lv_mmt_val_pair_p(nth(2, sa), nth(2, ca), lp, fx)
                        if al_truthy(xa_air_opt_lv_mmt_val_pair_p(nth(1, sa), nth(1, ca), lp, fx))
                        else None
                    )
                    if al_equal(nth(0, sa), nth(0, ca))
                    else None
                )
                if al_num_eq(xa_list_len(ca), 3)
                else None
            )
            if al_num_eq(xa_list_len(sa), 3)
            else None
        )
    else:
        return None

# Whether untagged `i64` operand `u` represents the same value as tagged `val` operand `v`.
def xa_air_opt_lv_mmt_val_pair_p(u, v, lp, fx):
    if (al_equal(xa_air_opt_loop_def_op(v, fx), "l.fix.word") and
        al_truthy(xa_air_opt_lv_mmt_sel_same_p(u, head(xa_air_opt_loop_def_args(v, fx)), lp, fx))):
        return True
    elif (al_equal(xa_air_opt_loop_def_op(u, fx), "l.sar") and
        al_equal(nth(1, xa_air_opt_loop_def_args(u, fx)), [sym("imm-i"), 3]) and
        al_equal(xa_air_opt_loop_def_op(nth(0, xa_air_opt_loop_def_args(u, fx)), fx), "l.val.bits") and
        al_equal(xa_air_opt_lv_mmt_unwrap_inv(head(xa_air_opt_loop_def_args(nth(0, xa_air_opt_loop_def_args(u, fx)), fx)), lp, fx, 0), xa_air_opt_lv_mmt_unwrap_inv(v, lp, fx, 0))):
        return True
    elif (pairp(u) and
        al_eq(head(u), sym("imm-i")) and
        numberp(nth(1, u)) and
        ((al_equal(xa_air_opt_loop_def_op(v, fx), "h.const") and
                al_equal(head(xa_air_opt_loop_def_args(v, fx)), u)) or
            (al_truthy(xa_air_opt_licm_var_p(v)) and
                al_truthy((
                    lambda ve:
                        (
                            lambda rg:
                                (pairp(rg) and (al_equal(head(rg), nth(1, u)) and al_equal(tail(rg), nth(1, u))))
                        )((xa_air_opt_bw_range_fact(nth(2, ve)) if pairp(ve) else None))
                )(fx[2].get(nth(1, v))))))):
        return True
    else:
        return None

# Resolves `i32` operand `b` (tagged `tag-p = t` or untagged `tag-p = nil`): diamond join parameter or `l.select`
# becomes `('mm vop A B)` (depth `d` left; integer min/max is exact in either operand order), else an i32 map leaf.
def xa_air_opt_lv_mmt_i32(b, d: int, tag_p, lp, iv, fx):
    if (not al_truthy(tag_p)):
        sl = xa_air_opt_lv_mmt_i32_sel(b, d, lp, iv, fx)
        if (not (sl is None)):
            return sl
        else:
            return xa_air_opt_lv_map_leaf(b, "i32", "i32-vec", 4, None, lp, iv, fx)
    else:
        pa = (
            head(xa_air_opt_loop_def_args(b, fx))
            if al_equal(xa_air_opt_loop_def_op(b, fx), "l.val.bits")
            else None
        )
        hit = (
            xa_air_opt_lv_find_bparam(lp[2], lp[0], fx[0], nth(1, pa))
            if ((d > 0) and al_truthy(xa_air_opt_licm_var_p(pa)))
            else None
        )
        dm = (xa_air_opt_lv_mmt_dmd(head(hit), lp, fx) if (not (hit is None)) else ((
            lambda sa:
                (
                    lambda cm:
                        (None if (cm is None) else [nth(0, cm), nth(1, cm), nth(2, cm), nth(1, sa), nth(2, sa)])
                )((xa_air_opt_lv_mmt_cmp(nth(0, sa), fx) if al_num_eq(xa_list_len(sa), 3) else None))
        )(xa_air_opt_loop_def_args(pa, fx)) if ((d > 0) and (not (pa is None)) and al_equal(xa_air_opt_loop_def_op(pa, fx), "l.select")) else None))
        if (not (dm is None)):
            return xa_air_opt_lv_mmt_i32_dm(dm, d, lp, iv, fx)
        elif (not (hit is None)):
            return None
        else:
            return xa_air_opt_lv_map_leaf(b, "i32", "i32-vec", 4, True, lp, iv, fx)

