# [Alien pure view (python) | 236 fns, 0 structs | 0 effectful]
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Function context #(blocks blkidx valtbl preds rpo idom nil rpo-num) in the layout of xa-air-opt-loop-fcx, so the
# loop pass's definition and immediate helpers apply to it.
def xa_air_opt_bw_cx(fn):
    blocks = xa_air_fn_blocks(fn)
    blkidx = xa_air_fn_blkidx(fn)
    pri = xa_air_opt_blks_pri(blocks, blkidx)
    return [
        blocks,
        blkidx,
        xa_air_fn_valtbl(fn),
        nth(0, pri),
        nth(1, pri),
        nth(2, pri),
        None,
        xa_air_opt_build_rpo_num(nth(1, pri), 0, {})
    ]

# Block record of block id `b`.
def xa_air_opt_bw_blk(b: int, cx):
    return al_vec_ref(cx[0], b)

# Block id of the target of operand `r` when it is a `blk-ref`, else nil.
def xa_air_opt_bw_rid(r, cx):
    if al_truthy(xa_air_opt_loop_ref_p(r)):
        return cx[1].get(nth(1, r))
    else:
        return None

# True when block id `b` carries the `cold` attribute.
def xa_air_opt_bw_cold_p(b, cx):
    return (
        xa_air_opt_licm_tag_p(xa_air_blk_attrs(xa_air_opt_bw_blk(b, cx)), "cold")
        if numberp(b)
        else None
    )

# `(root . k)` when |k| < 2^20, else nil.
def xa_air_opt_bw_lk(root, k):
    if ((k < 1048576) and (k > -1048576)):
        return cons(root, k)
    else:
        return None

# `(root . k)` of integer operand `a` read as `root + k` (wrapping) through `l.add`/`l.sub` of constants and the
# `l.val.bits` of a `tag0` `l.fix.word` (see the section notes), |k| < 2^20: root is an SSA name, `(bits x)` for the
# raw word of a non-pointer value x (one root however many `l.val.bits x` compute it), or nil for a constant.
def xa_air_opt_bw_lin(a, cx, k, d: int):
    c = xa_air_opt_loop_imm(a)
    if (not (c is None)):
        return xa_air_opt_bw_lk(None, (k + c))
    elif (not al_truthy(xa_air_opt_licm_var_p(a))):
        return None
    elif (d > 8):
        return xa_air_opt_bw_lk(nth(1, a), k)
    else:
        op = xa_air_opt_loop_def_op(a, cx)
        as_ = xa_air_opt_loop_def_args(a, cx)
        n = xa_list_len(as_)
        c1 = (xa_air_opt_loop_imm(nth(1, as_)) if al_num_eq(n, 2) else None)
        c0 = (xa_air_opt_loop_imm(nth(0, as_)) if al_num_eq(n, 2) else None)
        if (al_equal(op, "l.add") and numberp(c1) and al_truthy(xa_air_opt_licm_var_p(nth(0, as_)))):
            return xa_air_opt_bw_lin(nth(0, as_), cx, (k + c1), al_wrap((d + 1)))
        elif (al_equal(op, "l.add") and numberp(c0) and al_truthy(xa_air_opt_licm_var_p(nth(1, as_)))):
            return xa_air_opt_bw_lin(nth(1, as_), cx, (k + c0), al_wrap((d + 1)))
        elif (al_equal(op, "l.sub") and numberp(c1) and al_truthy(xa_air_opt_licm_var_p(nth(0, as_)))):
            return xa_air_opt_bw_lin(nth(0, as_), cx, (k - c1), al_wrap((d + 1)))
        elif (al_equal(op, "l.or") and
            numberp(c1) and
            al_truthy(xa_air_opt_or_disjoint_p(nth(0, as_), c1, cx))):
            return xa_air_opt_bw_lin(nth(0, as_), cx, (k + c1), al_wrap((d + 1)))
        elif (al_equal(op, "l.or") and
            numberp(c0) and
            al_truthy(xa_air_opt_or_disjoint_p(nth(1, as_), c0, cx))):
            return xa_air_opt_bw_lin(nth(1, as_), cx, (k + c0), al_wrap((d + 1)))
        elif (al_equal(op, "l.val.bits") and
            al_num_eq(n, 1) and
            al_truthy(xa_air_opt_bw_tag0_fw_p(nth(0, as_), cx))):
            return xa_air_opt_bw_lin(head(xa_air_opt_loop_def_args(nth(0, as_), cx)), cx, k, al_wrap((d + 1)))
        elif (al_equal(op, "l.val.bits") and
            al_num_eq(n, 1) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, as_))) and
            al_truthy(xa_air_opt_bw_nonptr_p(nth(1, nth(0, as_)), cx))):
            return xa_air_opt_bw_lk([sym("bits"), nth(1, nth(0, as_))], k)
        else:
            return xa_air_opt_bw_lk(nth(1, a), k)

# True when operand `a` is defined by an `l.fix.word` with `(attr tag0 t)`, whose input has clear low three bits,
# so the word equals that input (without the attribute the backend emits `and -8`, which changes the low bits).
def xa_air_opt_bw_tag0_fw_p(a, cx):
    ins = (xa_air_opt_loop_def(nth(1, a), cx) if al_truthy(xa_air_opt_licm_var_p(a)) else None)
    return (
        (
            (
                xa_air_opt_tags_has_p(xa_air_inst_attrs(ins), "tag0")
                if al_num_eq(xa_list_len(xa_air_inst_args(ins)), 1)
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word")
            else None
        )
        if (not (ins is None))
        else None
    )

# True when `val` value `vn` is a proven non-pointer word (a fixnum or immediate fact, or an `l.fix.word` or integer
# or nil `h.const` definition): a moving GC changes a pointer's bits, so only such a value has one `(bits x)` root.
def xa_air_opt_bw_nonptr_p(vn, cx):
    ins = xa_air_opt_loop_def(vn, cx)
    return al_or(
        xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(vn, cx[2])),
        lambda: (
            xa_air_opt_licm_nonptr_def_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
            if (not (ins is None))
            else None
        )
    )

# True when the facts of SSA value `vn` prove a packed vector, whose element count at +3 never changes, or a
# dominator of block `b` proves a packed or plain vector by a subtag test (xa-air-opt-bw-kind-dom-p). A `(kind vec)`
# fact alone does not do: it also holds for a raw struct (subtags 120 and 152), whose word at +3 is no length.
def xa_air_opt_bw_vec_p(vn, b: int, cx):
    return al_or(
        xa_air_opt_licm_pvec_kind_p(xa_air_opt_licm_facts_of(vn, cx[2])),
        lambda: xa_air_opt_bw_kind_dom_p(xa_air_opt_bw_unref(vn, cx, 0), b, cx, 64)
    )

# Root of SSA name `vn` through `h.refine` copies.
def xa_air_opt_bw_unref(vn, cx, d: int):
    r = [sym("var"), vn]
    if ((d < 8) and
        al_equal(xa_air_opt_loop_def_op(r, cx), "h.refine") and
        al_truthy(xa_air_opt_licm_var_p(head(xa_air_opt_loop_def_args(r, cx))))):
        return xa_air_opt_bw_unref(nth(1, head(xa_air_opt_loop_def_args(r, cx))), cx, al_wrap((d + 1)))
    else:
        return vn

# True when operand `a` is the constant `k`.
def xa_air_opt_bw_imm_is_p(a, k):
    return al_equal(xa_air_opt_loop_imm(a), k)

# True when `b1` operand `c` tests that the value whose root is `vr` has a vector subtag:
# `(l.eq (l.and (l.load i64 V -5) 248) K)` (either operand order) with K one of 56 88 104 136 184 248.
def xa_air_opt_bw_subtag_test_p(c, vr, cx):
    as_ = (xa_air_opt_loop_def_args(c, cx) if al_equal(xa_air_opt_loop_def_op(c, cx), "l.eq") else None)
    k = (None if (not al_num_eq(xa_list_len(as_), 2)) else (xa_air_opt_loop_imm(nth(1, as_)) if numberp(xa_air_opt_loop_imm(nth(1, as_))) else xa_air_opt_loop_imm(nth(0, as_))))
    x = (nth(0, as_) if numberp(xa_air_opt_loop_imm(nth(1, as_))) else nth(1, as_))
    ms = (xa_air_opt_loop_def_args(x, cx) if al_equal(xa_air_opt_loop_def_op(x, cx), "l.and") else None)
    ld = (None if (not al_num_eq(xa_list_len(ms), 2)) else (nth(0, ms) if al_truthy(xa_air_opt_bw_imm_is_p(nth(1, ms), 248)) else (nth(1, ms) if al_truthy(xa_air_opt_bw_imm_is_p(nth(0, ms), 248)) else None)))
    la = (
        xa_air_opt_loop_def_args(ld, cx)
        if al_equal(xa_air_opt_loop_def_op(ld, cx), "l.load")
        else None
    )
    return (
        (
            (
                (
                    (
                        (
                            al_equal(xa_air_opt_bw_unref(nth(1, nth(1, la)), cx, 0), vr)
                            if al_truthy(xa_air_opt_bw_imm_is_p(nth(2, la), -5))
                            else None
                        )
                        if al_truthy(xa_air_opt_licm_var_p(nth(1, la)))
                        else None
                    )
                    if al_equal(str(nth(1, nth(0, la))), "i64")
                    else None
                )
                if pairp(nth(0, la))
                else None
            )
            if al_num_eq(xa_list_len(la), 3)
            else None
        )
        if al_truthy(xa_air_opt_licm_str_in_p(str(k), ["56", "88", "104", "136", "184", "248"]))
        else None
    )

# True when a dominator of block `b` (up to `n` steps) ends in a `br` whose true arm is the next block down the
# dominator chain, entered from nowhere else, on a subtag test (xa-air-opt-bw-subtag-test-p) of the value rooted `vr`:
# a value's kind never changes, so it is then a vector at `b`.
def xa_air_opt_bw_kind_dom_p(vr, b: int, cx, n: int):
    p = cx[5].get(b)
    tm = (None if ((p is None) or al_num_eq(p, b)) else xa_air_blk_term(xa_air_opt_bw_blk(p, cx)))
    as_ = (None if (tm is None) else xa_air_term_args(tm))
    if ((tm is None) or (n <= 0)):
        return None
    elif (al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") and
        al_num_eq(xa_list_len(as_), 3) and
        al_equal(xa_air_opt_bw_rid(nth(1, as_), cx), b) and
        (not al_equal(xa_air_opt_bw_rid(nth(2, as_), cx), b)) and
        al_equal(cx[3].get(b), [p]) and
        al_truthy(xa_air_opt_bw_subtag_test_p(nth(0, as_), vr, cx))):
        return True
    else:
        return xa_air_opt_bw_kind_dom_p(vr, p, cx, al_wrap((n - 1)))

# True when operand `o` names the slow path of an inline packed-vector setter, `rt_fbip_<kind>_vec_set`, whose
# result is as long as its first argument (`<kind>-vec-set` keeps the length) or which does not return.
def xa_air_opt_bw_lset_p(o):
    return (
        (
            xa_air_opt_licm_str_in_p(
                str(nth(1, o)),
                [
                    "rt_fbip_f64_vec_set",
                    "rt_fbip_i64_vec_set",
                    "rt_fbip_i32_vec_set",
                    "rt_fbip_f32_vec_set",
                    "rt_fbip_u8_vec_set",
                    "rt_fbip_u8_vec_set_u16",
                    "rt_fbip_u8_vec_set_u32",
                    "rt_fbip_u8_vec_set_u56"
                ]
            )
            if al_eq(head(o), sym("imm-sym"))
            else None
        )
        if pairp(o)
        else None
    )

# Length root of SSA name `vn`: the value whose element count it shares, through `h.refine` copies, setter slow
# paths (xa-air-opt-bw-lset-p) and block parameters whose incoming values all share one root; `vn` itself
# otherwise. A parameter met again while it is being resolved (`stk`) keeps its own name, so a loop-carried vector
# is its own root. The root of every value a parameter receives dominates each edge into it, so between the root's
# definition and any use of the parameter the root is never redefined without the parameter being set again.
def xa_air_opt_bw_lroot(vn, cx, d: int, stk):
    p = xa_air_opt_bw_peel(vn, cx, 0)
    if ((d > 6) or al_truthy(xa_air_opt_licm_str_in_p(p, stk))):
        return p
    elif (xa_air_opt_loop_def_op([sym("var"), p], cx) is None):
        return xa_air_opt_bw_plroot(p, cx, d, stk)
    else:
        return p

# Name `vn` past `h.refine` copies and setter slow paths (the steps of xa-air-opt-bw-lroot through instructions).
def xa_air_opt_bw_peel(vn, cx, d: int):
    r = [sym("var"), vn]
    op = (None if (d > 16) else xa_air_opt_loop_def_op(r, cx))
    as_ = (None if (op is None) else xa_air_opt_loop_def_args(r, cx))
    if (al_equal(op, "h.refine") and al_truthy(xa_air_opt_licm_var_p(head(as_)))):
        return xa_air_opt_bw_peel(nth(1, head(as_)), cx, al_wrap((d + 1)))
    elif (al_equal(op, "call.rt") and
        al_truthy(xa_air_opt_bw_lset_p(head(as_))) and
        pairp(tail(as_)) and
        al_truthy(xa_air_opt_licm_var_p(nth(1, as_)))):
        return xa_air_opt_bw_peel(nth(1, nth(1, as_)), cx, al_wrap((d + 1)))
    else:
        return vn

# Length root of block parameter `vn` (xa-air-opt-bw-lroot): the root all its incoming values share, else `vn`. A
# parameter of the entry block is its own root: the function's arguments reach it too, along no edge, and a self
# tail call can make the entry block a loop header whose only edges are back edges (functions with handler blocks,
# also entered along no edge, never reach this pass).
def xa_air_opt_bw_plroot(vn, cx, d: int, stk):
    b = xa_air_opt_loop_dblk(vn, cx)
    blk = (xa_air_opt_bw_blk(b, cx) if (numberp(b) and (not al_num_eq(b, 0))) else None)
    j = (None if (blk is None) else xa_air_opt_bw_pidx(xa_air_blk_params(blk), vn, 0))
    args = (
        None
        if (j is None)
        else xa_air_opt_bw_in_args(cx[3].get(b), xa_air_blk_name(blk), j, cx, None)
    )
    ns = (None if (args is None) else xa_air_opt_bw_peel_all(args, cx, None))
    r = (
        None
        if (ns is None)
        else xa_air_opt_bw_lroot_all(ns, cx, al_wrap((d + 1)), cons(vn, stk), None)
    )
    if stringp(r):
        return r
    else:
        return vn

# Distinct names (xa-air-opt-bw-peel) of the operands `as`, onto `acc`; nil when one is not an SSA name.
def xa_air_opt_bw_peel_all(as_, cx, acc):
    if (as_ is None):
        return acc
    elif (not al_truthy(xa_air_opt_licm_var_p(head(as_)))):
        return None
    else:
        p = xa_air_opt_bw_peel(nth(1, head(as_)), cx, 0)
        return xa_air_opt_bw_peel_all(tail(as_), cx, (acc if al_truthy(xa_air_opt_licm_str_in_p(p, acc)) else cons(p, acc)))

# Index of parameter `vn` in the `(name type ...)` entries `ps`, counting from `j`, or nil.
def xa_air_opt_bw_pidx(ps, vn, j: int):
    if (ps is None):
        return None
    elif al_equal(head(head(ps)), vn):
        return j
    else:
        return xa_air_opt_bw_pidx(tail(ps), vn, al_wrap((j + 1)))

# Operands the edges from the predecessor blocks `ps` into block `bn` pass at parameter `j`, onto `acc`; nil when
# a predecessor's terminator is not a `jump` or `br` or an edge passes no such operand.
def xa_air_opt_bw_in_args(ps, bn, j: int, cx, acc):
    if (ps is None):
        return acc
    else:
        tm = xa_air_blk_term(xa_air_opt_bw_blk(head(ps), cx))
        op = ("" if (tm is None) else xa_air_opt_licm_opstr(xa_air_term_op(tm)))
        xs = (
            xa_air_opt_bw_edge_args(xa_air_term_args(tm), bn, j, None)
            if (al_equal(op, "jump") or al_equal(op, "br"))
            else None
        )
        if ((xs is None) or al_truthy(xa_air_opt_bw_any_nil_p(xs))):
            return None
        else:
            return xa_air_opt_bw_in_args(tail(ps), bn, j, cx, xa_append_fast(xs, acc))

# Operand `j` of every `blk-ref` operand of `os` targeting block `bn`, onto `acc` (nil for a missing operand).
def xa_air_opt_bw_edge_args(os, bn, j: int, acc):
    if (not pairp(os)):
        return acc
    elif (al_truthy(xa_air_opt_loop_ref_p(head(os))) and al_equal(nth(1, head(os)), bn)):
        return xa_air_opt_bw_edge_args(tail(os), bn, j, cons((nth(j, nth(2, head(os))) if (j < xa_list_len(nth(2, head(os)))) else None), acc))
    else:
        return xa_air_opt_bw_edge_args(tail(os), bn, j, acc)

# True when some element of list `xs` is nil.
def xa_air_opt_bw_any_nil_p(xs):
    if (xs is None):
        return None
    elif (head(xs) is None):
        return True
    else:
        return xa_air_opt_bw_any_nil_p(tail(xs))

# Length root shared by every SSA name of `ns`, else nil.
def xa_air_opt_bw_lroot_all(ns, cx, d: int, stk, r):
    if (ns is None):
        return r
    else:
        x = xa_air_opt_bw_lroot(head(ns), cx, d, stk)
        if ((r is None) or al_equal(x, r)):
            return xa_air_opt_bw_lroot_all(tail(ns), cx, d, stk, x)
        else:
            return None

# True when the facts of SSA value `vn` prove an immutable string, whose byte length at +6 never changes.
def xa_air_opt_bw_str_p(vn, cx):
    return xa_air_opt_licm_str_kind_p(xa_air_opt_licm_facts_of(vn, cx[2]))

# Length root (xa-air-opt-bw-lroot) of S when operand `n` is `(l.load (type i64) S (i 6))` and that root is a string
# proven by its facts (xa-air-opt-bw-str-p), so `n` is its byte length; else nil.
def xa_air_opt_bw_str_count(n, cx):
    as_ = xa_air_opt_loop_def_args(n, cx)
    vr = (
        xa_air_opt_bw_lroot(nth(1, nth(1, as_)), cx, 0, None)
        if (al_equal(xa_air_opt_loop_def_op(n, cx), "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            pairp(nth(0, as_)) and
            al_eq(head(nth(0, as_)), sym("imm-type")) and
            al_equal(str(nth(1, nth(0, as_))), "i64") and
            al_truthy(xa_air_opt_licm_var_p(nth(1, as_))) and
            al_equal(xa_air_opt_loop_imm(nth(2, as_)), 6))
        else None
    )
    if (stringp(vr) and al_truthy(xa_air_opt_bw_str_p(vr, cx))):
        return vr
    else:
        return None

# Length root (xa-air-opt-bw-lroot) of V when operand `n` is `(l.load (type i64) V (i 3))` and that root is a vector
# proven at block `b` (xa-air-opt-bw-vec-p), so `n` is its element count; else nil.
def xa_air_opt_bw_count(n, b: int, cx):
    as_ = xa_air_opt_loop_def_args(n, cx)
    vr = (
        xa_air_opt_bw_lroot(nth(1, nth(1, as_)), cx, 0, None)
        if (al_equal(xa_air_opt_loop_def_op(n, cx), "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            pairp(nth(0, as_)) and
            al_eq(head(nth(0, as_)), sym("imm-type")) and
            al_equal(str(nth(1, nth(0, as_))), "i64") and
            al_truthy(xa_air_opt_licm_var_p(nth(1, as_))) and
            al_equal(xa_air_opt_loop_imm(nth(2, as_)), 3))
        else None
    )
    if (stringp(vr) and al_truthy(xa_air_opt_bw_vec_p(vr, b, cx))):
        return vr
    else:
        return None

# `(V . lk)` of bound operand `n` of a check in block `b`: lk 'r/'rs for the raw length of a vector/string, 't/'ts for
# that count shifted left by 3 (the bound of a tagged index). Nil for any other bound.
def xa_air_opt_bw_bound(n, b: int, cx):
    op = xa_air_opt_loop_def_op(n, cx)
    as_ = xa_air_opt_loop_def_args(n, cx)
    if (al_equal(op, "l.shl") and
        al_num_eq(xa_list_len(as_), 2) and
        al_equal(xa_air_opt_loop_imm(nth(1, as_)), 3)):
        v = xa_air_opt_bw_count(nth(0, as_), b, cx)
        if (not (v is None)):
            return cons(v, True)
        else:
            sv = xa_air_opt_bw_str_count(nth(0, as_), cx)
            if (sv is None):
                return None
            else:
                return cons(sv, sym("ts"))
    elif (al_equal(op, "l.sub") and
        al_num_eq(xa_list_len(as_), 2) and
        al_truthy(xa_air_opt_licm_var_p(nth(0, as_)))):
        k = xa_air_opt_loop_imm(nth(1, as_))
        v = xa_air_opt_bw_count(nth(0, as_), b, cx)
        if (numberp(k) and
            (k >= 1) and
            (k <= 15) and
            (not (v is None)) and
            al_truthy(xa_air_opt_bw_ule_dom_p(v, k, b, cx, 16))):
            return cons(v, k)
        else:
            return None
    else:
        v = xa_air_opt_bw_count(n, b, cx)
        if (not (v is None)):
            return cons(v, sym("r"))
        else:
            sv = xa_air_opt_bw_str_count(n, cx)
            if (sv is None):
                return None
            else:
                return cons(sv, sym("rs"))

# `(form root k)` of the index `a` of a check against a bound of shape `lk`: 't a tagged root + k (for 't/'ts bounds),
# 's an untagged `(l.sar root+k 3)` (including `(l.add (l.sar W 3) d)` -> `root + (k + 8*d)` for |d| <= 131071),
# 'p a raw root + k, 'c a constant k in [0, 2^31). Nil otherwise.
def xa_air_opt_bw_form(a, lk, cx):
    l = xa_air_opt_bw_lin(a, cx, 0, 0)
    if (l is None):
        return None
    elif (al_eq(lk, True) or al_eq(lk, sym("ts"))):
        if (head(l) is None):
            return None
        else:
            return [True, head(l), tail(l)]
    elif (head(l) is None):
        if ((tail(l) >= 0) and (tail(l) < 2147483648)):
            return [sym("c"), None, tail(l)]
        else:
            return None
    else:
        r = [sym("var"), head(l)]
        d = tail(l)
        as_ = xa_air_opt_loop_def_args(r, cx)
        w = (
            xa_air_opt_bw_lin(nth(0, as_), cx, al_wrap((d * 8)), 0)
            if (numberp(d) and
                (d >= -131071) and
                (d <= 131071) and
                al_equal(xa_air_opt_loop_def_op(r, cx), "l.sar") and
                al_num_eq(xa_list_len(as_), 2) and
                al_equal(xa_air_opt_loop_imm(nth(1, as_)), 3))
            else None
        )
        if ((not (w is None)) and
            (not (head(w) is None)) and
            (tail(w) >= -1048576) and
            (tail(w) <= 1048576)):
            return [sym("s"), head(w), tail(w)]
        else:
            return [sym("p"), head(l), tail(l)]

# Bounds-check site of block `b`: its `br` tests `(l.ult A L)` defined in `b`, with a cold false arm and a non-cold
# true arm, L a bound of xa-air-opt-bw-bound and A an index of xa-air-opt-bw-form. Returns
# (b cname t-ref f-ref V lk form root k lname) or nil.
def xa_air_opt_bw_site(b: int, cx):
    tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx))
    as_ = (None if (tm is None) else xa_air_term_args(tm))
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xa_air_opt_bw_cold_p(xa_air_opt_bw_rid(nth(1, as_), cx), cx)))) and
                                (
                                    al_equal(xa_air_opt_loop_dblk(nth(1, nth(0, as_)), cx), b) and
                                    al_equal(xa_air_opt_loop_def_op(nth(0, as_), cx), "l.ult")
                                )
                            )
                            if al_truthy(xa_air_opt_bw_cold_p(xa_air_opt_bw_rid(nth(2, as_), cx), cx))
                            else None
                        )
                        if numberp(xa_air_opt_bw_rid(nth(1, as_), cx))
                        else None
                    )
                    if al_truthy(xa_air_opt_licm_var_p(nth(0, as_)))
                    else None
                )
                if al_num_eq(xa_list_len(as_), 3)
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")
            else None
        )
        if (not (tm is None))
        else None
    )
    ca = (xa_air_opt_loop_def_args(nth(0, as_), cx) if al_truthy(ok) else None)
    bd = (
        xa_air_opt_bw_bound(nth(1, ca), b, cx)
        if (al_num_eq(xa_list_len(ca), 2) and al_truthy(xa_air_opt_licm_var_p(nth(1, ca))))
        else None
    )
    fm = (None if (bd is None) else xa_air_opt_bw_form(nth(0, ca), tail(bd), cx))
    if (fm is None):
        return None
    else:
        return [
            b,
            nth(1, nth(0, as_)),
            nth(1, as_),
            nth(2, as_),
            head(bd),
            tail(bd),
            nth(0, fm),
            nth(1, fm),
            nth(2, fm),
            nth(1, nth(1, ca))
        ]

# Group key of site `s`: the members of one group share the vector, the bound shape, the index form and the root.
# Every part is length-prefixed (xa-air-opt-bw-kpart), so distinct parts never spell one key whatever the names hold.
def xa_air_opt_bw_key(s):
    return (xa_air_opt_bw_kpart(nth(4, s)) + xa_air_opt_bw_kpart(str(nth(5, s))) + xa_air_opt_bw_kpart(str(nth(6, s))) + xa_air_opt_bw_kroot(nth(7, s)))

# Sign key of site `s`: one per root over the byte offsets of a tagged root ('t, 's) or the element offsets of a raw
# root ('p); nil for a constant index, which needs no lower bound.
def xa_air_opt_bw_skey(s):
    if (al_eq(nth(6, s), True) or al_eq(nth(6, s), sym("s"))):
        return ("B" + xa_air_opt_bw_kroot(nth(7, s)))
    elif al_eq(nth(6, s), sym("p")):
        return ("E" + xa_air_opt_bw_kroot(nth(7, s)))
    else:
        return None

# String `x` as a key part: its length, a colon, then `x`, so a concatenation of parts parses back uniquely.
def xa_air_opt_bw_kpart(x):
    return (number_to_string(al_len(x)) + ":" + x)

# Index root `r` as a key part: `C` for none (a constant index), `V` and the part of an SSA name, `B` and the part of
# the value of a `(bits x)` root.
def xa_air_opt_bw_kroot(r):
    if (r is None):
        return "C"
    elif stringp(r):
        return ("V" + xa_air_opt_bw_kpart(r))
    else:
        return ("B" + xa_air_opt_bw_kpart(str(nth(1, r))))

# True when every block of `ps` is one of the block ids `ok` or is cold.
def xa_air_opt_bw_cold_preds_p(ps, ok, cx):
    if (ps is None):
        return True
    elif (al_truthy(xa_air_opt_int_in_list_p(head(ps), ok)) or
        al_truthy(xa_air_opt_bw_cold_p(head(ps), cx))):
        return xa_air_opt_bw_cold_preds_p(tail(ps), ok, cx)
    else:
        return None

# Target block id of block `b`'s terminator when it is a plain `jump`, else nil.
def xa_air_opt_bw_jump_to(b: int, cx):
    tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx))
    as_ = (None if (tm is None) else xa_air_term_args(tm))
    if ((not (tm is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "jump") and
        al_num_eq(xa_list_len(as_), 1)):
        return xa_air_opt_bw_rid(nth(0, as_), cx)
    else:
        return None

# True when block `b` carries no attribute.
def xa_air_opt_bw_bare_p(b: int, cx):
    return al_bool((xa_air_blk_attrs(xa_air_opt_bw_blk(b, cx)) is None))

# Join of the two non-cold arms `x`, `y` of the branch ending block `b`: a diamond whose arms, each entered only from
# `b`, jump to one block J, or a triangle whose arm entered only from `b` jumps to the other arm J. J is neither `b`
# nor `h`, has no attribute and no non-cold predecessor but the diamond's. Nil otherwise.
def xa_air_opt_bw_join(b: int, x: int, y: int, h: int, cx):
    jx = xa_air_opt_bw_jump_to(x, cx)
    jy = xa_air_opt_bw_jump_to(y, cx)
    sx = (xa_air_opt_bw_bare_p(x, cx) if al_equal(cx[3].get(x), [b]) else None)
    sy = (xa_air_opt_bw_bare_p(y, cx) if al_equal(cx[3].get(y), [b]) else None)
    jp = (cons(jx, [x, y]) if (al_truthy(sx) and al_truthy(sy) and numberp(jx) and al_equal(jx, jy)) else (cons(y, [b, x]) if (al_truthy(sx) and al_equal(jx, y)) else (cons(x, [b, y]) if (al_truthy(sy) and al_equal(jy, x)) else None)))
    if ((not (jp is None)) and
        (not al_num_eq(head(jp), b)) and
        (not al_num_eq(head(jp), h)) and
        al_truthy(xa_air_opt_bw_bare_p(head(jp), cx)) and
        al_truthy(xa_air_opt_bw_cold_preds_p(cx[3].get(head(jp)), tail(jp), cx))):
        return head(jp)
    else:
        return None

# Next hot-spine block after block `b` (never the head `h`): its sole non-cold successor (a jump target, or the
# non-cold arm of a branch whose other arm is cold) when that block has no attributes and every other predecessor is
# cold, or the join of a two-armed diamond or triangle (xa-air-opt-bw-join). Nil otherwise.
def xa_air_opt_bw_next(b: int, h: int, cx):
    tm = xa_air_blk_term(xa_air_opt_bw_blk(b, cx))
    op = ("" if (tm is None) else xa_air_opt_licm_opstr(xa_air_term_op(tm)))
    as_ = (None if (tm is None) else xa_air_term_args(tm))
    x = (
        xa_air_opt_bw_rid(nth(1, as_), cx)
        if (al_equal(op, "br") and al_num_eq(xa_list_len(as_), 3))
        else None
    )
    y = (
        xa_air_opt_bw_rid(nth(2, as_), cx)
        if (al_equal(op, "br") and al_num_eq(xa_list_len(as_), 3))
        else None
    )
    cx1 = xa_air_opt_bw_cold_p(x, cx)
    cy = xa_air_opt_bw_cold_p(y, cx)
    r = (xa_air_opt_bw_rid(nth(0, as_), cx) if (al_equal(op, "jump") and al_num_eq(xa_list_len(as_), 1)) else (None if ((x is None) or (y is None) or al_num_eq(x, y)) else (x if (al_truthy(cy) and (not al_truthy(cx1))) else (y if (al_truthy(cx1) and (not al_truthy(cy))) else None))))
    if (numberp(r) and
        (not al_num_eq(r, b)) and
        (not al_num_eq(r, h)) and
        al_truthy(xa_air_opt_bw_bare_p(r, cx)) and
        al_truthy(xa_air_opt_bw_cold_preds_p(cx[3].get(r), [b], cx))):
        return r
    elif ((r is None) and
        numberp(x) and
        numberp(y) and
        (not al_num_eq(x, y)) and
        (not al_truthy(cx1)) and
        (not al_truthy(cy))):
        return xa_air_opt_bw_join(b, x, y, h, cx)
    else:
        return None

# Blocks of the hot spine from block `b` below head `h`, in order, within `nlim` blocks and `ilim` instructions.
def xa_air_opt_bw_spine(b: int, h: int, cx, nlim: int, ilim: int, acc):
    nx = (None if ((nlim <= 1) or (ilim <= 0)) else xa_air_opt_bw_next(b, h, cx))
    if (nx is None):
        return reverse(cons(b, acc))
    else:
        return xa_air_opt_bw_spine(nx, h, cx, al_wrap((nlim - 1)), al_wrap((ilim - al_len(xa_air_blk_insts(xa_air_opt_bw_blk(nx, cx))))), cons(b, acc))

# Sites of the spine blocks `bs`, in order.
def xa_air_opt_bw_sites(bs, cx, acc):
    if (bs is None):
        return reverse(acc)
    else:
        s = xa_air_opt_bw_site(head(bs), cx)
        return xa_air_opt_bw_sites(tail(bs), cx, (acc if (s is None) else cons(s, acc)))

# True when SSA value `vn` is available at the end of block `h`: defined in a block that dominates `h`.
def xa_air_opt_bw_avail_p(vn, h: int, cx):
    d = (xa_air_opt_loop_dblk(vn, cx) if stringp(vn) else None)
    return (xa_air_v_dom_p(d, h, cx[5]) if numberp(d) else None)

# True when index root `r` (an SSA name or `(bits x)`) is available at the end of block `h`.
def xa_air_opt_bw_root_avail_p(r, h: int, cx):
    return xa_air_opt_bw_avail_p((nth(1, r) if pairp(r) else r), h, cx)

# True when a guard at the end of head block `h` can evaluate member site `s`: its root is available there (or it
# has none), and so is its bound, or else its vector/string, proven there too, whose count the guard then reads.
def xa_air_opt_bw_elig_p(s, h: int, cx):
    return (
        (
            al_or(
                xa_air_opt_bw_avail_p(nth(9, s), h, cx),
                lambda: (
                    (
                        xa_air_opt_bw_str_p(nth(4, s), cx)
                        if (al_eq(nth(5, s), sym("rs")) or al_eq(nth(5, s), sym("ts")))
                        else xa_air_opt_bw_vec_p(nth(4, s), h, cx)
                    )
                    if al_truthy(xa_air_opt_bw_avail_p(nth(4, s), h, cx))
                    else None
                )
            )
            if al_truthy((True if (not numberp(nth(5, s))) else xa_air_opt_bw_ule_dom_p(nth(4, s), nth(5, s), h, cx, 16)))
            else None
        )
        if al_truthy((True if (nth(7, s) is None) else xa_air_opt_bw_root_avail_p(nth(7, s), h, cx)))
        else None
    )

# Groups of the eligible sites `ss` as `(key . members)` in first-seen key order, members in spine order.
def xa_air_opt_bw_groups(ss, h: int, cx, gm, keys):
    if (ss is None):
        return xa_air_opt_bw_group_list(reverse(keys), gm, None)
    elif (not (al_num_eq(head(head(ss)), h) or al_truthy(xa_air_opt_bw_elig_p(head(ss), h, cx)))):
        return xa_air_opt_bw_groups(tail(ss), h, cx, gm, keys)
    else:
        k = xa_air_opt_bw_key(head(ss))
        old = gm.get(k)
        return xa_air_opt_bw_groups(tail(ss), h, cx, map_put(gm, k, cons(head(ss), (None if (old is None) else old))), (cons(k, keys) if (old is None) else keys))

# `(key . members)` pairs of the grouped sites, members back in spine order.
def xa_air_opt_bw_group_list(keys, gm, acc):
    if (keys is None):
        return reverse(acc)
    else:
        return xa_air_opt_bw_group_list(tail(keys), gm, cons(cons(head(keys), reverse(gm.get(head(keys)))), acc))

# Member of `ss` with the greatest offset (the first such), or `best`.
def xa_air_opt_bw_top(ss, best):
    if (ss is None):
        return best
    elif ((best is None) or (nth(8, head(ss)) > nth(8, best))):
        return xa_air_opt_bw_top(tail(ss), head(ss))
    else:
        return xa_air_opt_bw_top(tail(ss), best)

# `(hi top-site)` conditions of the groups `gs`, skipping a group whose top member is the head check itself.
def xa_air_opt_bw_hconds(gs, hs, acc):
    if (gs is None):
        return acc
    else:
        top = xa_air_opt_bw_top(tail(head(gs)), None)
        return xa_air_opt_bw_hconds(tail(gs), hs, (
            acc
            if ((top is None) or (al_num_eq(head(top), head(hs)) and al_equal(nth(8, top), nth(8, hs))))
            else cons([sym("hi"), top], acc)
        ))

# Map sign key -> `(least-offset site . greatest offset)` over the members of groups `gs`, keys listed in `ord`.
def xa_air_opt_bw_smap(ss, sm, ord):
    if (ss is None):
        return cons(sm, ord)
    else:
        s = head(ss)
        sk = xa_air_opt_bw_skey(s)
        old = (None if (sk is None) else sm.get(sk))
        if (sk is None):
            return xa_air_opt_bw_smap(tail(ss), sm, ord)
        elif (old is None):
            return xa_air_opt_bw_smap(tail(ss), map_put(sm, sk, cons(s, nth(8, s))), cons(sk, ord))
        else:
            return xa_air_opt_bw_smap(tail(ss), map_put(sm, sk, cons(
                (s if (nth(8, s) < nth(8, head(old))) else head(old)),
                (nth(8, s) if (nth(8, s) > tail(old)) else tail(old))
            )), ord)

# Members of groups `gs`, concatenated.
def xa_air_opt_bw_members(gs, acc):
    if (gs is None):
        return acc
    else:
        return xa_air_opt_bw_members(tail(gs), xa_append_fast(tail(head(gs)), acc))

# `(sign site)` conditions for the sign keys `ks` of map `sm`, skipping a key the head check covers (same key, offset
# no greater than the least) or the root's range facts prove non-negative over the key's offsets.
def xa_air_opt_bw_sconds(ks, sm, hs, cx, acc):
    if (ks is None):
        return acc
    else:
        e = sm.get(head(ks))
        s = head(e)
        hk = xa_air_opt_bw_skey(hs)
        cov = (
            True
            if (al_equal(hk, head(ks)) and (nth(8, hs) <= nth(8, s)))
            else xa_air_opt_bw_nonneg_p(nth(7, s), nth(8, s), tail(e), cx)
        )
        return xa_air_opt_bw_sconds(tail(ks), sm, hs, cx, (acc if al_truthy(cov) else cons([sym("sign"), s], acc)))

# Guard conditions of the groups `gs` under head site `hs`: one compare each on the hot path.
def xa_air_opt_bw_conds(gs, hs, cx):
    sm = xa_air_opt_bw_smap(xa_air_opt_bw_members(gs, None), {}, None)
    return reverse(xa_air_opt_bw_sconds(reverse(tail(sm)), head(sm), hs, cx, xa_air_opt_bw_hconds(gs, hs, None)))

# Hot-path compares saved by guarding the groups `gs`: their members, less the head check that stays, less the guard.
def xa_air_opt_bw_gain(gs, hs, cx):
    return ((xa_list_len(xa_air_opt_bw_members(gs, None)) - 1) - xa_list_len(xa_air_opt_bw_conds(gs, hs, cx)))

# Groups to guard: the head group, then each later group in spine order that raises the gain without a sign test of
# another root (xa-air-opt-bw-foreign-sign-p).
def xa_air_opt_bw_pick(gs, inc, hs, cx):
    if (gs is None):
        return reverse(inc)
    else:
        with_ = xa_append_fast(inc, [head(gs)])
        return xa_air_opt_bw_pick(tail(gs), (
            with_
            if ((xa_air_opt_bw_gain(with_, hs, cx) > xa_air_opt_bw_gain(inc, hs, cx)) and
                (not al_truthy(xa_air_opt_bw_foreign_sign_p(xa_air_opt_bw_conds(with_, hs, cx), xa_air_opt_bw_skey(hs)))))
            else inc
        ), hs, cx)

# True when the conditions `cs` test the sign of a root other than the head's (sign key `hk`). Negative indices are
# legitimate (a typed read wraps them, and code reads lane -1 of an unused slot), so such a test can fail on the hot
# path every time, running the guard and then the whole original region; the head's own root reaches the region
# only after its check has proven it non-negative, so only offsets below the head's can fail there.
def xa_air_opt_bw_foreign_sign_p(cs, hk):
    if (cs is None):
        return None
    elif (al_eq(head(head(cs)), sym("sign")) and
        (not al_equal(xa_air_opt_bw_skey(nth(1, head(cs))), hk))):
        return True
    else:
        return xa_air_opt_bw_foreign_sign_p(tail(cs), hk)

# `(lo . hi)` of a `(range LO HI)` fact in `fs`, or nil.
def xa_air_opt_bw_range_fact(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        al_num_eq(xa_list_len(head(fs)), 3) and
        numberp(nth(1, head(fs))) and
        numberp(nth(2, head(fs)))):
        return cons(nth(1, head(fs)), nth(2, head(fs)))
    else:
        return xa_air_opt_bw_range_fact(tail(fs))

# `(lo . hi)` when both lie within +-2^62, else nil.
def xa_air_opt_bw_rok(lo, hi):
    if (numberp(lo) and
        numberp(hi) and
        (lo <= hi) and
        (lo >= -4611686018427387904) and
        (hi <= 4611686018427387904)):
        return cons(lo, hi)
    else:
        return None

# Exact interval `(lo . hi)` of integer operand `a`: constants; the `l.val.bits` of a fixnum with a `(range LO HI)`
# fact (eight times its range) or an `i64` with one; `l.add`, and `l.shl`/`l.mul`/`l.sar` of a non-negative interval
# by a small constant. Nil when unbounded or beyond +-2^62.
def xa_air_opt_bw_rng(a, cx, d: int):
    c = xa_air_opt_loop_imm(a)
    if (not (c is None)):
        return xa_air_opt_bw_rok(c, c)
    elif ((not al_truthy(xa_air_opt_licm_var_p(a))) or (d > 6)):
        return None
    else:
        op = xa_air_opt_loop_def_op(a, cx)
        as_ = xa_air_opt_loop_def_args(a, cx)
        fs = xa_air_opt_licm_facts_of(nth(1, a), cx[2])
        if (al_equal(op, "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, as_)))):
            return xa_air_opt_bw_bits_rng(nth(1, nth(0, as_)), cx)
        elif (not (xa_air_opt_bw_range_fact(fs) is None)):
            if al_equal(xa_air_opt_licm_type_of(nth(1, a), cx[2]), "i64"):
                r = xa_air_opt_bw_range_fact(fs)
                return xa_air_opt_bw_rok(head(r), tail(r))
            else:
                return None
        elif al_num_eq(xa_list_len(as_), 2):
            return xa_air_opt_bw_rng2(op, nth(0, as_), nth(1, as_), cx, d)
        else:
            return None

# Interval of the raw word of fixnum value `x`: eight times its `(range LO HI)` fact, or nil.
def xa_air_opt_bw_bits_rng(x, cx):
    vf = xa_air_opt_licm_facts_of(x, cx[2])
    r = (xa_air_opt_bw_range_fact(vf) if al_truthy(xa_air_opt_licm_tag_p(vf, "fix")) else None)
    if (r is None):
        return None
    else:
        return xa_air_opt_bw_rok((8 * head(r)), (8 * tail(r)))

# Binary step of xa-air-opt-bw-rng.
def xa_air_opt_bw_rng2(op, x, y, cx, d: int):
    rx = xa_air_opt_bw_rng(x, cx, al_wrap((d + 1)))
    c = xa_air_opt_loop_imm(y)
    ry = (None if (rx is None) else xa_air_opt_bw_rng(y, cx, al_wrap((d + 1))))
    if ((rx is None) or (ry is None)):
        return None
    elif al_equal(op, "l.add"):
        return xa_air_opt_bw_rok((head(rx) + head(ry)), (tail(rx) + tail(ry)))
    elif ((c is None) or (head(rx) < 0) or (c < 0)):
        return None
    elif (al_equal(op, "l.shl") and (c <= 16)):
        return xa_air_opt_bw_rok((head(rx) * xa_air_opt_kb_pow2(c)), (tail(rx) * xa_air_opt_kb_pow2(c)))
    elif (al_equal(op, "l.mul") and (c < 1048576)):
        return xa_air_opt_bw_rok((head(rx) * c), (tail(rx) * c))
    elif (al_equal(op, "l.sar") and (c < 63)):
        return xa_air_opt_bw_rok(xa_air_opt_kb_sar(head(rx), c), xa_air_opt_kb_sar(tail(rx), c))
    else:
        return None

# True when the range facts prove `root + kmin >= 0` with `root + kmax` below 2^62, so no offset of the key wraps.
def xa_air_opt_bw_nonneg_p(root, kmin, kmax, cx):
    r = (xa_air_opt_bw_rng([sym("var"), root], cx, 0) if stringp(root) else (xa_air_opt_bw_bits_rng(nth(1, root), cx) if pairp(root) else None))
    return (
        al_bool((not (r is None))) and
        (al_bool(((head(r) + kmin) >= 0)) and al_bool(((tail(r) + kmax) < 4611686018427387904)))
    )

# Successor block ids of block `b`.
def xa_air_opt_bw_succs(b: int, cx):
    return xa_air_opt_blk_succs(xa_air_opt_bw_blk(b, cx), cx[1])

# Blocks reached from work list `wl` without passing merge block `m`: `(rset . xset)`, rset holding the blocks with
# successors and xset the successor-free ones. Nil when the walk meets head `h` or exceeds 320 blocks.
def xa_air_opt_bw_walk(wl, h: int, m: int, cx, rset, xset, n: int):
    if (wl is None):
        return cons(rset, xset)
    elif (n > 320):
        return None
    elif (al_num_eq(head(wl), m) or (head(wl) in rset) or (head(wl) in xset)):
        return xa_air_opt_bw_walk(tail(wl), h, m, cx, rset, xset, n)
    elif al_num_eq(head(wl), h):
        return None
    else:
        ss = xa_air_opt_bw_succs(head(wl), cx)
        if (ss is None):
            return xa_air_opt_bw_walk(tail(wl), h, m, cx, rset, map_put(xset, head(wl), True), al_wrap((n + 1)))
        else:
            return xa_air_opt_bw_walk(xa_append_fast(ss, tail(wl)), h, m, cx, map_put(rset, head(wl), True), xset, al_wrap((n + 1)))

# True when every block of `ps` is in `rset`.
def xa_air_opt_bw_preds_in_p(ps, rset):
    if (ps is None):
        return True
    elif (head(ps) in rset):
        return xa_air_opt_bw_preds_in_p(tail(ps), rset)
    else:
        return None

# Splits the successor-free blocks `xs`: one that reads a value the region defines (`dm`) joins the region when only
# region blocks precede it, one that reads none stays a shared exit. `(rset . shared)`, or nil when a block that
# reads a region value has another predecessor.
def xa_air_opt_bw_absorb(xs, cx, rset, dm, shared):
    if (xs is None):
        return cons(rset, shared)
    elif (xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(head(xs), cx), dm) is None):
        return xa_air_opt_bw_absorb(tail(xs), cx, rset, dm, cons(head(xs), shared))
    elif al_truthy(xa_air_opt_bw_preds_in_p(cx[3].get(head(xs)), rset)):
        return xa_air_opt_bw_absorb(tail(xs), cx, map_put(rset, head(xs), True), dm, shared)
    else:
        return None

# True when instruction vector `insts` from `i` holds no catch, case or arena instruction.
def xa_air_opt_bw_plain_insts_p(insts: list[Any], i: int):
    if (i >= al_len(insts)):
        return True
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))
        if (al_equal(op, "h.case") or
            al_truthy(string_eq_at(op, 0, "h.catch")) or
            al_truthy(string_eq_at(op, 0, "h.arena"))):
            return None
        else:
            return xa_air_opt_bw_plain_insts_p(insts, al_wrap((i + 1)))

# True when attribute list `as` holds only `cold`.
def xa_air_opt_bw_cold_only_p(as_):
    if (as_ is None):
        return True
    elif al_equal(str(head(as_)), "cold"):
        return xa_air_opt_bw_cold_only_p(tail(as_))
    else:
        return None

# True when each region block of `bs` has no attribute but `cold`, does not end in a `switch` and holds no catch,
# case or arena instruction.
def xa_air_opt_bw_region_ok_p(bs, cx):
    if (bs is None):
        return True
    else:
        blk = xa_air_opt_bw_blk(head(bs), cx)
        tm = xa_air_blk_term(blk)
        return (
            (
                (
                    xa_air_opt_bw_region_ok_p(tail(bs), cx)
                    if al_truthy(xa_air_opt_bw_plain_insts_p(xa_air_blk_insts(blk), 0))
                    else None
                )
                if (not ((not (tm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "switch")))
                else None
            )
            if al_truthy(xa_air_opt_bw_cold_only_p(xa_air_blk_attrs(blk)))
            else None
        )

# True when no block of `rset` dominates block `b` (walking its immediate dominators up to the entry).
def xa_air_opt_bw_idoms_clear_p(b: int, rset, idom, n: int):
    p = idom.get(b)
    if ((n <= 0) or (p is None) or al_num_eq(p, b)):
        return al_bool((n > 0))
    elif (p in rset):
        return None
    else:
        return xa_air_opt_bw_idoms_clear_p(p, rset, idom, al_wrap((n - 1)))

# Blocks reachable from work list `wl` without entering head `h` or a block of `rset`, as `(seen . zset)` (maps to
# t), zset holding the region blocks the walk reached; nil when more than `n` would have to be visited.
def xa_air_opt_bw_after(wl, h: int, cx, rset, seen, zset, n: int):
    if (wl is None):
        return cons(seen, zset)
    elif (n <= 0):
        return None
    elif (al_num_eq(head(wl), h) or (head(wl) in seen) or (head(wl) in zset)):
        return xa_air_opt_bw_after(tail(wl), h, cx, rset, seen, zset, n)
    elif (head(wl) in rset):
        return xa_air_opt_bw_after(tail(wl), h, cx, rset, seen, map_put(zset, head(wl), True), n)
    else:
        return xa_air_opt_bw_after(xa_append_fast(xa_air_opt_bw_succs(head(wl), cx), tail(wl)), h, cx, rset, map_put(seen, head(wl), True), zset, al_wrap((n - 1)))

# Map of every SSA name the blocks `bs` define (parameters and instruction results) to t, built in-place via `!map`.
# !unique: acc: !map, -> !map
def xa_air_opt_bw_defs(bs, cx, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (bs is None):
        return acc
    else:
        blk = xa_air_opt_bw_blk(head(bs), cx)
        return xa_air_opt_bw_defs(tail(bs), cx, xa_air_opt_bw_def_insts(xa_air_blk_insts(blk), 0, xa_air_opt_bw_put_names(xa_air_blk_params(blk), acc)))

# `acc` with the names of the `(name type ...)` entries `ds` mapped to t.
# !unique: acc: !map, -> !map
def xa_air_opt_bw_put_names(ds, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ds is None):
        return acc
    else:
        return xa_air_opt_bw_put_names(tail(ds), map_put(acc, head(head(ds)), True))

# `acc` with the destinations of instructions `insts` from `i` mapped to t.
# !unique: acc: !map, -> !map
def xa_air_opt_bw_def_insts(insts: list[Any], i: int, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= al_len(insts)):
        return acc
    else:
        return xa_air_opt_bw_def_insts(insts, al_wrap((i + 1)), xa_air_opt_bw_put_names(xa_air_inst_dsts(al_vec_ref(insts, i)), acc))

# `acc` (a list) extended with the names of `dm` that operand `o` mentions, through block arguments, switch arms and
# `len-of` fact operands.
def xa_air_opt_bw_op_uses(o, dm, acc):
    if (not pairp(o)):
        return acc
    elif al_eq(head(o), sym("var")):
        if (nth(1, o) in dm):
            return cons(nth(1, o), acc)
        else:
            return acc
    elif al_eq(head(o), sym("blk-ref")):
        return xa_air_opt_bw_ops_uses(nth(2, o), dm, acc)
    elif al_eq(head(o), sym("sw-arm")):
        return xa_air_opt_bw_op_uses(nth(2, o), dm, acc)
    elif al_eq(head(o), sym("imm-fact")):
        return xa_air_opt_bw_fact_uses(tail(o), dm, acc)
    else:
        return acc

# xa-air-opt-bw-op-uses over the operand list `os`.
def xa_air_opt_bw_ops_uses(os, dm, acc):
    if (not pairp(os)):
        return acc
    else:
        return xa_air_opt_bw_ops_uses(tail(os), dm, xa_air_opt_bw_op_uses(head(os), dm, acc))

# `acc` extended with the names of `dm` that `len-of` facts in `fs` mention.
def xa_air_opt_bw_fact_uses(fs, dm, acc):
    if (not pairp(fs)):
        return acc
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "len-of") and
        pairp(tail(head(fs))) and
        (nth(1, head(fs)) in dm)):
        return xa_air_opt_bw_fact_uses(tail(fs), dm, cons(nth(1, head(fs)), acc))
    else:
        return xa_air_opt_bw_fact_uses(tail(fs), dm, acc)

# `acc` extended with the names of `dm` that instructions `insts` from `i` read (operands and `len-of` facts).
def xa_air_opt_bw_insts_uses(insts: list[Any], i: int, dm, acc):
    if (i >= al_len(insts)):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_bw_insts_uses(insts, al_wrap((i + 1)), dm, xa_air_opt_bw_fact_uses(xa_air_inst_facts(ins), dm, xa_air_opt_bw_ops_uses(xa_air_inst_args(ins), dm, acc)))

# Names of `dm` that block `blk` reads: instruction operands, `len-of` facts of its parameters and instructions, and
# its terminator's operands.
def xa_air_opt_bw_blk_uses(blk, dm):
    tm = xa_air_blk_term(blk)
    return xa_air_opt_bw_insts_uses(xa_air_blk_insts(blk), 0, dm, xa_air_opt_bw_param_uses(xa_air_blk_params(blk), dm, (None if (tm is None) else xa_air_opt_bw_ops_uses(xa_air_term_args(tm), dm, None))))

# `acc` extended with the names of `dm` that `len-of` facts of parameters `ps` mention.
def xa_air_opt_bw_param_uses(ps, dm, acc):
    if (ps is None):
        return acc
    else:
        return xa_air_opt_bw_param_uses(tail(ps), dm, xa_air_opt_bw_fact_uses(xa_air_v_param_facts(head(ps)), dm, acc))

# Live-out values of the region: the names of `dm` read by the blocks `bs` (outside `rset`), in first-seen order.
# Nil (failure) when a shared exit of `shared`, or a block merge block `m` does not dominate, reads one, or when a
# live-out is a raw `ptr`. Only blocks reachable from `m` without passing the head, and the shared exits, can read
# a region value (each read is dominated by its definition), so `bs` lists just those.
def xa_air_opt_bw_liveouts(bs, cx, rset, shared, m: int, dm, seen, acc):
    if (bs is None):
        return cons(True, reverse(acc))
    elif (head(bs) in rset):
        return xa_air_opt_bw_liveouts(tail(bs), cx, rset, shared, m, dm, seen, acc)
    else:
        us = xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(head(bs), cx), dm)
        if (us is None):
            return xa_air_opt_bw_liveouts(tail(bs), cx, rset, shared, m, dm, seen, acc)
        elif (al_truthy(xa_air_opt_int_in_list_p(head(bs), shared)) or
            (not al_truthy(xa_air_v_dom_p(m, head(bs), cx[5])))):
            return cons(None, None)
        else:
            r = xa_air_opt_bw_add_new(us, seen, acc, cx)
            if (r is None):
                return cons(None, None)
            else:
                return xa_air_opt_bw_liveouts(tail(bs), cx, rset, shared, m, dm, head(r), tail(r))

# True when the live-outs `los` hold more than 6 `f64` values, or when they and the `f64` values live across the
# region (defined in head block `h` or a dominator of it and read in `af`, the merge block and what it reaches)
# number more than 10. Every such value stays live through both copies of the region, so where the vector registers
# are that crowded the register allocator spills on the hot path, costing more than the saved compares.
def xa_air_opt_bw_f64_crowded_p(los, af, h: int, cx):
    nf = xa_air_opt_bw_nf64(los, cx, 0)
    return (
        al_bool((nf > 6)) or
        al_bool((al_wrap((nf + al_len(xa_air_opt_bw_f64_in(map_keys(af), xa_air_opt_bw_doms(h, cx, {}), cx, {})))) > 10))
    )

# Map (to t) of block `b` and its dominators.
def xa_air_opt_bw_doms(b: int, cx, acc):
    p = cx[5].get(b)
    if ((p is None) or al_num_eq(p, b) or (p in acc)):
        return map_put(acc, b, True)
    else:
        return xa_air_opt_bw_doms(p, cx, map_put(acc, b, True))

# Map (to t) of the `f64` SSA names the blocks `bs` read that a block of `in` defines, added to `acc`.
def xa_air_opt_bw_f64_in(bs, in_, cx, acc):
    if (bs is None):
        return acc
    else:
        blk = xa_air_opt_bw_blk(head(bs), cx)
        tm = xa_air_blk_term(blk)
        return xa_air_opt_bw_f64_in(tail(bs), in_, cx, xa_air_opt_bw_f64_insts(xa_air_blk_insts(blk), 0, in_, cx, (acc if (tm is None) else xa_air_opt_bw_f64_ops(xa_air_term_args(tm), in_, cx, acc))))

# xa-air-opt-bw-f64-in over the operands of instructions `insts` from `i`.
def xa_air_opt_bw_f64_insts(insts: list[Any], i: int, in_, cx, acc):
    if (i >= al_len(insts)):
        return acc
    else:
        return xa_air_opt_bw_f64_insts(insts, al_wrap((i + 1)), in_, cx, xa_air_opt_bw_f64_ops(xa_air_inst_args(al_vec_ref(insts, i)), in_, cx, acc))

# xa-air-opt-bw-f64-in over the operand list `os`, through block arguments and switch arms.
def xa_air_opt_bw_f64_ops(os, in_, cx, acc):
    if (not pairp(os)):
        return acc
    else:
        return xa_air_opt_bw_f64_ops(tail(os), in_, cx, xa_air_opt_bw_f64_op(head(os), in_, cx, acc))

# xa-air-opt-bw-f64-in of operand `o`.
def xa_air_opt_bw_f64_op(o, in_, cx, acc):
    if (not pairp(o)):
        return acc
    elif al_eq(head(o), sym("var")):
        d = xa_air_opt_loop_dblk(nth(1, o), cx)
        if ((not (nth(1, o) in acc)) and
            numberp(d) and
            (d in in_) and
            al_equal(str(xa_air_opt_licm_type_of(nth(1, o), cx[2])), "f64")):
            return map_put(acc, nth(1, o), True)
        else:
            return acc
    elif al_eq(head(o), sym("blk-ref")):
        return xa_air_opt_bw_f64_ops(nth(2, o), in_, cx, acc)
    elif al_eq(head(o), sym("sw-arm")):
        return xa_air_opt_bw_f64_ops(tail(tail(o)), in_, cx, acc)
    else:
        return acc

# Number of `f64` names in `los`.
def xa_air_opt_bw_nf64(los, cx, acc: int):
    if (los is None):
        return acc
    elif al_equal(str(xa_air_opt_licm_type_of(head(los), cx[2])), "f64"):
        return xa_air_opt_bw_nf64(tail(los), cx, al_wrap((acc + 1)))
    else:
        return xa_air_opt_bw_nf64(tail(los), cx, acc)

# `(seen . acc)` with the unseen names of `us` added to both, or nil when one is a raw `ptr`.
def xa_air_opt_bw_add_new(us, seen, acc, cx):
    if (us is None):
        return cons(seen, acc)
    elif (head(us) in seen):
        return xa_air_opt_bw_add_new(tail(us), seen, acc, cx)
    elif al_equal(str(xa_air_opt_licm_type_of(head(us), cx[2])), "ptr"):
        return None
    else:
        return xa_air_opt_bw_add_new(tail(us), map_put(seen, head(us), True), cons(head(us), acc), cx)

# Last site of `ss` whose group key is one of the guarded groups `gs`, or `best`.
def xa_air_opt_bw_last(ss, gs, best):
    if (ss is None):
        return best
    elif al_truthy(xa_air_opt_bw_gkey_in_p(xa_air_opt_bw_key(head(ss)), gs)):
        return xa_air_opt_bw_last(tail(ss), gs, head(ss))
    else:
        return xa_air_opt_bw_last(tail(ss), gs, best)

# True when `k` keys one of the groups `gs`.
def xa_air_opt_bw_gkey_in_p(k, gs):
    if (gs is None):
        return None
    elif al_equal(head(head(gs)), k):
        return True
    else:
        return xa_air_opt_bw_gkey_in_p(k, tail(gs))

# Map of the member blocks of groups `gs` other than head `h` to t.
def xa_air_opt_bw_mem_set(ss, h: int, acc):
    if (ss is None):
        return acc
    elif al_num_eq(head(head(ss)), h):
        return xa_air_opt_bw_mem_set(tail(ss), h, acc)
    else:
        return xa_air_opt_bw_mem_set(tail(ss), h, map_put(acc, head(head(ss)), True))

# Versioning plan of head check block `h`: #(h head-site conds merge rset shared live-outs members recheck), or nil
# when no group selection saves a compare or no merge block among the first 4 spine blocks past the last member
# closes a valid region. `recheck` is nil, or `(region-block-names . region-defs)` for xa-air-opt-bw-zcheck-blks.
def xa_air_opt_bw_plan(h: int, cx):
    bs = xa_air_opt_bw_spine(h, h, cx, 192, 1600, None)
    ss = xa_air_opt_bw_sites(bs, cx, None)
    hs = head(ss)
    gs = (
        None
        if ((hs is None) or (not al_num_eq(head(hs), h)) or (tail(ss) is None))
        else xa_air_opt_bw_groups(ss, h, cx, {}, None)
    )
    h0 = (None if (gs is None) else xa_air_opt_bw_head_group(gs, xa_air_opt_bw_key(hs)))
    inc = (
        None
        if (h0 is None)
        else xa_air_opt_bw_pick(xa_air_opt_bw_other_groups(gs, head(h0), None), [h0], hs, cx)
    )
    last = (
        None
        if ((inc is None) or (xa_air_opt_bw_gain(inc, hs, cx) < 1))
        else xa_air_opt_bw_last(ss, inc, None)
    )
    after = (
        None
        if ((last is None) or al_num_eq(head(last), h))
        else tail(xa_air_opt_bw_from(bs, head(last)))
    )
    if ((last is None) or al_num_eq(head(last), h)):
        return None
    else:
        return xa_air_opt_bw_try_ms(([xa_air_opt_bw_rid(nth(2, last), cx)] if (after is None) else after), 4, h, hs, inc, xa_air_opt_bw_members(inc, None), al_wrap((24 + al_wrap((24 * xa_air_opt_bw_gain(inc, hs, cx))))), cx, None)

# Suffix of list `bs` starting at element `b`.
def xa_air_opt_bw_from(bs, b: int):
    if (bs is None):
        return None
    elif al_num_eq(head(bs), b):
        return bs
    else:
        return xa_air_opt_bw_from(tail(bs), b)

# First valid region plan over the merge candidates `ms` (at most `n` of them) whose region holds at most `ilim`
# instructions (a budget the plan's gain scales, bounding the code each saved compare duplicates), preferring one
# that needs no recheck (xa-air-opt-bw-zcheck-blks) to `alt`, the first one that does.
def xa_air_opt_bw_try_ms(ms, n: int, h: int, hs, inc, mems, ilim: int, cx, alt):
    if ((ms is None) or (n <= 0) or (not numberp(head(ms)))):
        return alt
    else:
        pl = xa_air_opt_bw_plan_region(h, hs, inc, head(ms), mems, ilim, cx)
        if (pl is None):
            return xa_air_opt_bw_try_ms(tail(ms), al_wrap((n - 1)), h, hs, inc, mems, ilim, cx, alt)
        elif (pl[8] is None):
            return pl
        else:
            return xa_air_opt_bw_try_ms(tail(ms), al_wrap((n - 1)), h, hs, inc, mems, ilim, cx, (pl if (alt is None) else alt))

# The group of `gs` keyed `k`, or nil.
def xa_air_opt_bw_head_group(gs, k):
    if (gs is None):
        return None
    elif al_equal(head(head(gs)), k):
        return head(gs)
    else:
        return xa_air_opt_bw_head_group(tail(gs), k)

# Groups of `gs` other than the one keyed `k`, in order.
def xa_air_opt_bw_other_groups(gs, k, acc):
    if (gs is None):
        return reverse(acc)
    elif al_equal(head(head(gs)), k):
        return xa_air_opt_bw_other_groups(tail(gs), k, acc)
    else:
        return xa_air_opt_bw_other_groups(tail(gs), k, cons(head(gs), acc))

# Region half of xa-air-opt-bw-plan for head `h`, head site `hs`, groups `inc` with members `mems` and merge block
# `m`: the region is everything reached from the head's true arm before `m`, at most `ilim` instructions. Only
# region blocks may precede `m`, and no region block may dominate `h`, so values the original copy reads from earlier
# region blocks are never taken from around a loop. The original copy may have other entries (a shared slow path
# from above the head); when one is reachable from `m` without passing `h`, the plan asks the rounds to recheck the
# versioned function (xa-air-opt-bw-zcheck-blks) before keeping it. At most 16 live-outs, and few `f64` ones where the
# vector registers are crowded (xa-air-opt-bw-f64-crowded-p).
def xa_air_opt_bw_plan_region(h: int, hs, inc, m: int, mems, ilim: int, cx):
    w = xa_air_opt_bw_walk([xa_air_opt_bw_rid(nth(2, hs), cx)], h, m, cx, {}, {}, 0)
    wk = (None if (w is None) else map_keys(head(w)))
    w_ok = (al_bool((not (w is None))) and al_bool((xa_air_opt_bw_ninsts(wk, cx, 0) <= ilim)))
    dm = (xa_air_opt_bw_defs(wk, cx, {}) if al_truthy(w_ok) else None)
    ab = (xa_air_opt_bw_absorb(map_keys(tail(w)), cx, head(w), dm, None) if al_truthy(w_ok) else None)
    rset = (None if (ab is None) else head(ab))
    same_rset = (al_bool((not (ab is None))) and al_bool(al_num_eq(al_len(rset), al_len(head(w)))))
    rl = (None if (ab is None) else (wk if al_truthy(same_rset) else map_keys(rset)))
    ok = (
        (
            (
                (
                    (
                        xa_air_opt_bw_idoms_clear_p(h, rset, cx[5], al_len(cx[0]))
                        if al_truthy(xa_air_opt_bw_region_ok_p(rl, cx))
                        else None
                    )
                    if al_truthy(xa_air_opt_bw_mems_in_p(mems, rset, h))
                    else None
                )
                if al_truthy((same_rset if al_truthy(same_rset) else al_bool((xa_air_opt_bw_ninsts(rl, cx, 0) <= ilim))))
                else None
            )
            if al_truthy(xa_air_opt_bw_preds_in_p(cx[3].get(m), rset))
            else None
        )
        if (not (ab is None))
        else None
    )
    af = (
        xa_air_opt_bw_after(xa_air_opt_bw_succs(m, cx), h, cx, rset, map_put({}, m, True), {}, al_len(cx[0]))
        if al_truthy(ok)
        else None
    )
    dr = (None if (af is None) else (dm if al_truthy(same_rset) else xa_air_opt_bw_defs(rl, cx, {})))
    lo = (
        None
        if (af is None)
        else xa_air_opt_bw_liveouts(xa_append_fast(tail(ab), map_keys(head(af))), cx, rset, tail(ab), m, dr, {}, None)
    )
    if ((lo is None) or
        (not al_truthy(head(lo))) or
        (xa_list_len(tail(lo)) > 16) or
        al_truthy(xa_air_opt_bw_f64_crowded_p(tail(lo), head(af), h, cx))):
        return None
    else:
        return [
            h,
            hs,
            xa_air_opt_bw_conds(inc, hs, cx),
            m,
            rset,
            tail(ab),
            tail(lo),
            xa_air_opt_bw_mem_set(mems, h, {}),
            (None if al_num_eq(al_len(tail(af)), 0) else cons(xa_air_opt_bw_blk_names_of(rl, cx, None), dr))
        ]

# Names of the block ids `bs`.
def xa_air_opt_bw_blk_names_of(bs, cx, acc):
    if (bs is None):
        return acc
    else:
        return xa_air_opt_bw_blk_names_of(tail(bs), cx, cons(xa_air_blk_name(xa_air_opt_bw_blk(head(bs), cx)), acc))

# True when, in the versioned function of context `cx`, every use in the original region blocks named `rns` of a
# value the region defines (map `dm`) is dominated by its definition. Plans whose merge block can reach region
# blocks again (a shared slow path entering the region from above the head, run on a later loop trip) need this:
# since no region block dominates the head, a definition that dominates a use here also ran after the last hot copy
# before it, so no original block reads a value that only the hot copy computed.
def xa_air_opt_bw_zcheck_blks(rns, dm, cx):
    if (rns is None):
        return True
    else:
        b = cx[1].get(head(rns))
        us = (xa_air_opt_bw_blk_uses(xa_air_opt_bw_blk(b, cx), dm) if numberp(b) else None)
        return (
            (
                xa_air_opt_bw_zcheck_blks(tail(rns), dm, cx)
                if al_truthy(xa_air_opt_bw_zuses_ok(us, b, cx))
                else None
            )
            if numberp(b)
            else None
        )

# True when the definition of each SSA name of `us` dominates block `b`.
def xa_air_opt_bw_zuses_ok(us, b: int, cx):
    if (us is None):
        return True
    else:
        d = xa_air_opt_loop_dblk(head(us), cx)
        return (
            (xa_air_opt_bw_zuses_ok(tail(us), b, cx) if al_truthy(xa_air_v_dom_p(d, b, cx[5])) else None)
            if numberp(d)
            else None
        )

# Total instruction count of the blocks `bs`.
def xa_air_opt_bw_ninsts(bs, cx, acc: int):
    if (bs is None):
        return acc
    else:
        return xa_air_opt_bw_ninsts(tail(bs), cx, al_wrap((acc + al_len(xa_air_blk_insts(xa_air_opt_bw_blk(head(bs), cx))))))

# True when every member site of `ss` other than the head `h` lies in `rset`.
def xa_air_opt_bw_mems_in_p(ss, rset, h: int):
    if (ss is None):
        return True
    elif (al_num_eq(head(head(ss)), h) or (head(head(ss)) in rset)):
        return xa_air_opt_bw_mems_in_p(tail(ss), rset, h)
    else:
        return None

# Next head check after the blocks of RPO list `rpo`: the first non-cold site block not listed in `failed` (block
# names) whose plan exists. Returns `(plan . failed)`, the failed set extended with every head tried in vain.
def xa_air_opt_bw_find(rpo, cx, failed, budget: int):
    if ((rpo is None) or (budget <= 0)):
        return cons(None, failed)
    else:
        b = head(rpo)
        nm = xa_air_blk_name(xa_air_opt_bw_blk(b, cx))
        try_ = (
            al_bool((not (nm in failed))) and
            (
                al_bool((not al_truthy(xa_air_opt_bw_cold_p(b, cx)))) and
                al_bool((not (xa_air_opt_bw_site(b, cx) is None)))
            )
        )
        pl = (xa_air_opt_bw_plan(b, cx) if al_truthy(try_) else None)
        if (not (pl is None)):
            return cons(pl, failed)
        elif al_truthy(try_):
            return xa_air_opt_bw_find(tail(rpo), cx, map_put(failed, nm, True), al_wrap((budget - 1)))
        else:
            return xa_air_opt_bw_find(tail(rpo), cx, failed, budget)

# True when no key in map `m` starts with `pfx` (O(|m|) unordered `map-fold`, zero `map-keys` sort).
def xa_air_opt_bw_pfx_free_m(m, pfx: str) -> bool:
    return al_map_fold((lambda ok, k, _v: (
        None
        if (al_truthy(ok) and al_truthy(string_eq_at((k if stringp(k) else str(k)), 0, pfx)))
        else ok
    )), True, m)

# Prefix `bw<k>#` that starts no block name and no SSA name of the function, from `k` up. When `fresh` (the function
# held no name starting `bw` before round 0, so only the rounds' own `bw<j>#` names, j < k, can start so), `bw<k>#`
# itself without a scan.
def xa_air_opt_bw_pick_pfx(k: int, cx, fresh):
    pfx = ("bw" + str(k) + "#")
    if (al_truthy(fresh) or
        (al_truthy(xa_air_opt_bw_pfx_free_m(cx[1], pfx)) and
            al_truthy(xa_air_opt_bw_pfx_free_m(cx[2], pfx)))):
        return pfx
    else:
        return xa_air_opt_bw_pick_pfx(al_wrap((k + 1)), cx, None)

# Operand `o` with SSA names renamed through `vren` (name -> operand) and block names through `bren` (name -> name),
# through block arguments, switch arms and `len-of` fact operands.
def xa_air_opt_bw_ren_op(o, vren, bren):
    if (not pairp(o)):
        return o
    elif al_eq(head(o), sym("var")):
        h = vren.get(nth(1, o))
        if (h is None):
            return o
        else:
            return h
    elif al_eq(head(o), sym("blk-ref")):
        nb = bren.get(nth(1, o))
        return [
            sym("blk-ref"),
            (nth(1, o) if (nb is None) else nb),
            xa_air_opt_bw_ren_ops(nth(2, o), vren, bren, None)
        ]
    elif al_eq(head(o), sym("sw-arm")):
        return cons(sym("sw-arm"), cons(nth(1, o), xa_air_opt_bw_ren_ops(tail(tail(o)), vren, bren, None)))
    elif al_eq(head(o), sym("imm-fact")):
        return cons(sym("imm-fact"), xa_air_opt_bw_ren_facts(tail(o), vren, None))
    else:
        return o

# xa-air-opt-bw-ren-op over the operand list `os`.
def xa_air_opt_bw_ren_ops(os, vren, bren, acc):
    if (not pairp(os)):
        return reverse(acc)
    else:
        return xa_air_opt_bw_ren_ops(tail(os), vren, bren, cons(xa_air_opt_bw_ren_op(head(os), vren, bren), acc))

# Facts `fs` with the value named by each `len-of` fact renamed through `vren`.
def xa_air_opt_bw_ren_facts(fs, vren, acc):
    if (not pairp(fs)):
        return reverse(acc)
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "len-of") and
        pairp(tail(head(fs))) and
        (nth(1, head(fs)) in vren)):
        return xa_air_opt_bw_ren_facts(tail(fs), vren, cons([head(head(fs)), nth(1, vren.get(nth(1, head(fs))))], acc))
    else:
        return xa_air_opt_bw_ren_facts(tail(fs), vren, cons(head(fs), acc))

# `(name type ...)` entries `ds` renamed through `vren` (their facts too).
def xa_air_opt_bw_ren_defs(ds, vren, acc):
    if (ds is None):
        return reverse(acc)
    else:
        d = head(ds)
        h = vren.get(head(d))
        nm = (head(d) if (h is None) else nth(1, h))
        return xa_air_opt_bw_ren_defs(tail(ds), vren, cons(
            (
                [nm, nth(1, d), xa_air_opt_bw_ren_facts(nth(2, d), vren, None)]
                if pairp(tail(tail(d)))
                else [nm, nth(1, d)]
            ),
            acc
        ))

# Instructions `insts` from `i` with destinations, operands and `len-of` facts renamed through `vren`/`bren`.
def xa_air_opt_bw_ren_insts(insts: list[Any], i: int, vren, bren, acc):
    if (i >= al_len(insts)):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_bw_ren_insts(insts, al_wrap((i + 1)), vren, bren, cons(
            xa_air_mk_inst(
                xa_air_opt_bw_ren_defs(xa_air_inst_dsts(ins), vren, None),
                xa_air_inst_op(ins),
                xa_air_opt_bw_ren_ops(xa_air_inst_args(ins), vren, bren, None),
                xa_air_opt_bw_ren_facts(xa_air_inst_facts(ins), vren, None),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# Terminator operands `as` renamed through `vren`/`bren`, each edge to merge block `mname` given the extra arguments
# `extra` after its own.
def xa_air_opt_bw_ren_targs(as_, vren, bren, mname, extra, acc):
    if (not pairp(as_)):
        return reverse(acc)
    elif (al_truthy(xa_air_opt_loop_ref_p(head(as_))) and al_equal(nth(1, head(as_)), mname)):
        return xa_air_opt_bw_ren_targs(tail(as_), vren, bren, mname, extra, cons(
            [
                sym("blk-ref"),
                mname,
                xa_append_fast(xa_air_opt_bw_ren_ops(nth(2, head(as_)), vren, bren, None), extra)
            ],
            acc
        ))
    else:
        return xa_air_opt_bw_ren_targs(tail(as_), vren, bren, mname, extra, cons(xa_air_opt_bw_ren_op(head(as_), vren, bren), acc))

# Terminator `tm` renamed through xa-air-opt-bw-ren-targs.
def xa_air_opt_bw_ren_term(tm, vren, bren, mname, extra):
    if (tm is None):
        return None
    else:
        return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_bw_ren_targs(xa_air_term_args(tm), vren, bren, mname, extra, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )

# `(insts . operand)` of the word `root + k` (the root itself when k is 0) emitted as `gname` (a `(bits x)` root as
# `gname`b first), insts reversed onto `acc`.
def xa_air_opt_bw_g_add(root, k, gname, acc):
    acc1 = (
        cons(
            xa_air_mk_inst(
                [[(gname + "b"), "i64"]],
                "l.val.bits",
                [[sym("var"), nth(1, root)]],
                None,
                None,
                None
            ),
            acc
        )
        if pairp(root)
        else acc
    )
    r = ([sym("var"), (gname + "b")] if pairp(root) else [sym("var"), root])
    if al_equal(k, 0):
        return cons(acc1, r)
    else:
        return cons(
            cons(xa_air_mk_inst([[gname, "i64"]], "l.add", [r, [sym("imm-i"), k]], None, None, None), acc1),
            [sym("var"), gname]
        )

# `(insts . operand)` of site `s`'s bound at head `h`: its own bound when available there, else the count word of its
# vector (+3) or string (+6) (shifted left by 3 for a 't/'ts bound) emitted as `gname` and `gname`s.
def xa_air_opt_bw_g_bound(s, h: int, cx, gname, acc):
    if al_truthy(xa_air_opt_bw_avail_p(nth(9, s), h, cx)):
        return cons(acc, [sym("var"), nth(9, s)])
    else:
        lk = nth(5, s)
        off = (6 if (al_eq(lk, sym("rs")) or al_eq(lk, sym("ts"))) else 3)
        ld = xa_air_mk_inst(
            [[gname, "i64"]],
            "l.load",
            [[sym("imm-type"), "i64"], [sym("var"), nth(4, s)], [sym("imm-i"), off]],
            None,
            None,
            None
        )
        op2 = ("l.shl" if (al_eq(lk, True) or al_eq(lk, sym("ts"))) else ("l.sub" if numberp(lk) else None))
        if (op2 is None):
            return cons(cons(ld, acc), [sym("var"), gname])
        else:
            return cons(
                cons(
                    xa_air_mk_inst(
                        [[(gname + "s"), "i64"]],
                        op2,
                        [[sym("var"), gname], [sym("imm-i"), (lk if numberp(lk) else 3)]],
                        None,
                        None,
                        None
                    ),
                    cons(ld, acc)
                ),
                [sym("var"), (gname + "s")]
            )

# Instructions of guard condition `cd` at head `h` with fresh names `gp`<...>, ending in the `b1` named `gp`c:
# `(hi s)` is `A(kmax) <u L` of site s, `(sign s)` is `root + kmin >= 0`.
def xa_air_opt_bw_g_insts(cd, h: int, cx, gp):
    s = nth(1, cd)
    form = nth(6, s)
    cn = (gp + "c")
    ix = (cons(None, [sym("imm-i"), nth(8, s)]) if al_eq(form, sym("c")) else (xa_air_opt_bw_g_add(nth(7, s), nth(8, s), (gp + "a"), None) if al_eq(head(cd), sym("sign")) else ((
        lambda a:
            cons(
                cons(
                    xa_air_mk_inst([[(gp + "x"), "i64"]], "l.sar", [tail(a), [sym("imm-i"), 3]], None, None, None),
                    head(a)
                ),
                [sym("var"), (gp + "x")]
            )
    )(xa_air_opt_bw_g_add(nth(7, s), nth(8, s), (gp + "a"), None)) if al_eq(form, sym("s")) else xa_air_opt_bw_g_add(nth(7, s), nth(8, s), (gp + "a"), None))))
    if al_eq(head(cd), sym("sign")):
        return reverse(
            cons(
                xa_air_mk_inst([[cn, "b1"]], "l.ge", [tail(ix), [sym("imm-i"), 0]], None, None, None),
                head(ix)
            )
        )
    else:
        bd = xa_air_opt_bw_g_bound(s, h, cx, (gp + "n"), head(ix))
        return reverse(cons(xa_air_mk_inst([[cn, "b1"]], "l.ult", [tail(ix), tail(bd)], None, None, None), head(bd)))

# Guard blocks `gpfx`<i> for conditions `cds` (numbered from `i`): each tests one condition and falls back to the
# head's original true arm `tref`; the last enters the hot copy through `hot`. Returns the blocks in order.
def xa_air_opt_bw_g_blocks(cds, i: int, h: int, cx, gpfx, tref, hot, acc):
    if (cds is None):
        return reverse(acc)
    else:
        gp = (gpfx + str(i))
        next = (hot if (tail(cds) is None) else [sym("blk-ref"), (gpfx + str(al_wrap((i + 1)))), None])
        blk = xa_air_mk_blk(
            -1,
            gp,
            None,
            xa_air_list_to_vec(xa_air_opt_bw_g_insts(head(cds), h, cx, gp)),
            xa_air_mk_term("br", [[sym("var"), (gp + "c")], next, tref], None, None),
            None
        )
        return xa_air_opt_bw_g_blocks(tail(cds), al_wrap((i + 1)), h, cx, gpfx, tref, hot, cons(blk, acc))

# Hot copy of region block `blk`: names renamed through `vren`/`bren`, a member's check (`mem-p`) folded to a jump to
# its true arm, edges to merge block `mname` extended with `extra` (the copies of the live-out values).
def xa_air_opt_bw_clone_blk(blk, mem_p, vren, bren, mname, extra):
    tm = xa_air_blk_term(blk)
    ntm = (
        xa_air_mk_term(
            "jump",
            xa_air_opt_bw_ren_targs([nth(1, xa_air_term_args(tm))], vren, bren, mname, extra, None),
            xa_air_term_src(tm),
            None
        )
        if al_truthy(mem_p)
        else xa_air_opt_bw_ren_term(tm, vren, bren, mname, extra)
    )
    return xa_air_mk_blk(
        -1,
        bren.get(xa_air_blk_name(blk)),
        xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, None),
        xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), 0, vren, bren, None),
        ntm,
        xa_air_blk_attrs(blk)
    )

# Original region block `blk`, now the cold fallback: edges to merge block `mname` pass the live-out values `extra`.
def xa_air_opt_bw_cold_blk(blk, mname, extra):
    as_ = xa_air_blk_attrs(blk)
    return xa_air_mk_blk(
        -1,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_blk_insts(blk),
        xa_air_opt_bw_ren_term(xa_air_blk_term(blk), {}, {}, mname, extra),
        (as_ if al_truthy(xa_air_opt_licm_tag_p(as_, "cold")) else cons("cold", as_))
    )

# Block `blk` outside the region with live-out reads renamed through `mren` (unchanged when `mren` is empty).
def xa_air_opt_bw_out_blk(blk, mren):
    if al_num_eq(al_len(mren), 0):
        return blk
    else:
        return xa_air_mk_blk(
            -1,
            xa_air_blk_name(blk),
            xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), mren, None),
            xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), 0, mren, {}, None),
            xa_air_opt_bw_ren_term(xa_air_blk_term(blk), mren, {}, "", None),
            xa_air_blk_attrs(blk)
        )

# Rename maps `(vren . bren)` sending each name defined in, and each block of, the region blocks `bs` to its `cp`
# prefixed copy.
def xa_air_opt_bw_ren_maps(bs, cx, cp, vren, bren):
    if (bs is None):
        return cons(vren, bren)
    else:
        blk = xa_air_opt_bw_blk(head(bs), cx)
        dm = xa_air_opt_bw_defs([head(bs)], cx, {})
        return xa_air_opt_bw_ren_maps(tail(bs), cx, cp, xa_air_opt_bw_pfx_vars(map_keys(dm), cp, vren), map_put(bren, xa_air_blk_name(blk), (cp + xa_air_blk_name(blk))))

# `vren` with each name of `ns` sent to `(var cp<name>)`.
def xa_air_opt_bw_pfx_vars(ns, cp, vren):
    if (ns is None):
        return vren
    else:
        return xa_air_opt_bw_pfx_vars(tail(ns), cp, map_put(vren, head(ns), [sym("var"), (cp + head(ns))]))

# Facts `fs` of a live-out minus the allocation-site facts (`young`, `unique`, `noescape`) a merged parameter cannot
# keep and the `len-of` facts naming a value of `dm` (the region's definitions) that `mren` does not rename.
def xa_air_opt_bw_merge_facts(fs, mren, dm, acc):
    if (not pairp(fs)):
        return reverse(acc)
    elif al_truthy((
        lambda k:
            (
                al_equal(k, "young") or
                (
                    al_equal(k, "unique") or
                    (
                        al_equal(k, "noescape") or
                        (
                            al_equal(k, "len-of") and
                            (
                                pairp(head(fs)) and
                                (
                                    pairp(tail(head(fs))) and
                                    (al_bool((nth(1, head(fs)) in dm)) and al_bool((not (nth(1, head(fs)) in mren))))
                                )
                            )
                        )
                    )
                )
            )
    )(str((head(head(fs)) if pairp(head(fs)) else head(fs))))):
        return xa_air_opt_bw_merge_facts(tail(fs), mren, dm, acc)
    else:
        return xa_air_opt_bw_merge_facts(tail(fs), mren, dm, cons(head(fs), acc))

# Merge parameters `(mp<v> type facts)` for the live-out values `los`. A `len-of` fact naming a value the region
# defines (`dm`) that is no live-out is dropped: that value does not dominate the merge block, and a live-out it names
# is renamed to its own merge parameter.
def xa_air_opt_bw_merge_params(los, mp, cx, mren, dm, acc):
    if (los is None):
        return reverse(acc)
    else:
        vn = head(los)
        return xa_air_opt_bw_merge_params(tail(los), mp, cx, mren, dm, cons(
            [
                (mp + vn),
                xa_air_opt_licm_type_of(vn, cx[2]),
                xa_air_opt_bw_ren_facts(xa_air_opt_bw_merge_facts(xa_air_opt_licm_facts_of(vn, cx[2]), mren, dm, None), mren, None)
            ],
            acc
        ))

# Operands `(var x)` for each name of `ns` renamed through `ren` (identity when absent).
def xa_air_opt_bw_var_ops(ns, ren, acc):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_air_opt_bw_var_ops(tail(ns), ren, cons((lambda h: ([sym("var"), head(ns)] if (h is None) else h))(ren.get(head(ns))), acc))

# Region blocks the hot copy reaches from work list `wl` (a map `acc` of block ids): every successor in `rset`, but only
# the true arm of a member check (`mems`), whose other arm the copy folds away.
def xa_air_opt_bw_hot_set(wl, rset, mems, cx, acc):
    if (wl is None):
        return acc
    elif ((head(wl) in acc) or (not (head(wl) in rset))):
        return xa_air_opt_bw_hot_set(tail(wl), rset, mems, cx, acc)
    elif (head(wl) in mems):
        tm = xa_air_blk_term(xa_air_opt_bw_blk(head(wl), cx))
        return xa_air_opt_bw_hot_set(cons(xa_air_opt_bw_rid(nth(1, xa_air_term_args(tm)), cx), tail(wl)), rset, mems, cx, map_put(acc, head(wl), True))
    else:
        return xa_air_opt_bw_hot_set(xa_append_fast(xa_air_opt_bw_succs(head(wl), cx), tail(wl)), rset, mems, cx, map_put(acc, head(wl), True))

# Hot copies of the region blocks of `blocks` from block `b` on, in order, members (`mems`) folded.
def xa_air_opt_bw_clones(blocks: list[Any], b: int, rset, mems, vren, bren, mname, extra, acc):
    if (b >= al_len(blocks)):
        return reverse(acc)
    else:
        return xa_air_opt_bw_clones(blocks, al_wrap((b + 1)), rset, mems, vren, bren, mname, extra, (
            cons(
                xa_air_opt_bw_clone_blk(al_vec_ref(blocks, b), al_bool((b in mems)), vren, bren, mname, extra),
                acc
            )
            if (b in rset)
            else acc
        ))

# `acc` with the elements of `xs` consed on in order, so that the final reverse keeps their order.
def xa_air_opt_bw_rev_onto(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_opt_bw_rev_onto(tail(xs), cons(head(xs), acc))

# Blocks of the versioned function from block `b` on: head `h` with terminator `hterm` followed by the guard blocks
# and the hot copy (`after`), merge block `m` with the new parameters `mps`, every other block with its live-out reads
# renamed through `mren`, and last the region blocks as cold fallbacks (`colds`, reversed), out of the hot code's way.
def xa_air_opt_bw_assemble(blocks: list[Any], b: int, h: int, hterm, after, rset, m: int, mps, mname, extra, mren, acc, colds):
    if (b >= al_len(blocks)):
        return xa_air_opt_bw_rev_onto(acc, reverse(colds))
    else:
        blk = al_vec_ref(blocks, b)
        if (b in rset):
            return xa_air_opt_bw_assemble(blocks, al_wrap((b + 1)), h, hterm, after, rset, m, mps, mname, extra, mren, acc, cons(xa_air_opt_bw_cold_blk(blk, mname, extra), colds))
        else:
            return xa_air_opt_bw_assemble(blocks, al_wrap((b + 1)), h, hterm, after, rset, m, mps, mname, extra, mren, (xa_air_opt_bw_rev_onto(after, cons(
                xa_air_mk_blk(
                    -1,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    hterm,
                    xa_air_blk_attrs(blk)
                ),
                acc
            )) if al_num_eq(b, h) else ((
                lambda ob:
                    cons(
                        xa_air_mk_blk(
                            -1,
                            xa_air_blk_name(ob),
                            xa_append_fast(xa_air_blk_params(ob), mps),
                            xa_air_blk_insts(ob),
                            xa_air_blk_term(ob),
                            xa_air_blk_attrs(ob)
                        ),
                        acc
                    )
            )(xa_air_opt_bw_out_blk(blk, mren)) if al_num_eq(b, m) else cons(xa_air_opt_bw_out_blk(blk, mren), acc))), colds)

# Names of the blocks `bs`.
def xa_air_opt_bw_blk_names(bs, acc):
    if (bs is None):
        return acc
    else:
        return xa_air_opt_bw_blk_names(tail(bs), cons(xa_air_blk_name(head(bs)), acc))

# Applies plan `pl` (xa-air-opt-bw-plan) of round `k` to `fn` with context `cx` (`fresh` as in
# xa-air-opt-bw-pick-pfx). Returns `(new-fn . names)`, names being the head and guard blocks, which later rounds must
# not take as heads again.
def xa_air_opt_bw_apply(fn, cx, pl, k: int, fresh):
    h = pl[0]
    hs = pl[1]
    m = pl[3]
    rset = pl[4]
    los = pl[6]
    blocks = cx[0]
    pfx = xa_air_opt_bw_pick_pfx(k, cx, fresh)
    rm = xa_air_opt_bw_ren_maps(map_keys(rset), cx, (pfx + "c"), {}, {})
    mren = xa_air_opt_bw_pfx_vars(los, (pfx + "m"), {})
    mname = xa_air_blk_name(al_vec_ref(blocks, m))
    hot_ref = head(xa_air_opt_bw_ren_targs([nth(2, hs)], head(rm), tail(rm), "", None, None))
    gbs = xa_air_opt_bw_g_blocks(pl[2], 1, h, cx, (pfx + "g"), nth(2, hs), hot_ref, None)
    htm = xa_air_blk_term(al_vec_ref(blocks, h))
    hterm = xa_air_mk_term(
        "br",
        [
            [sym("var"), nth(1, hs)],
            (hot_ref if (gbs is None) else [sym("blk-ref"), (pfx + "g1"), None]),
            nth(3, hs)
        ],
        xa_air_term_src(htm),
        xa_air_term_attrs(htm)
    )
    hot = xa_air_opt_bw_clones(blocks, 0, xa_air_opt_bw_hot_set([xa_air_opt_bw_rid(nth(2, hs), cx)], rset, pl[7], cx, {}), pl[7], head(rm), tail(rm), mname, xa_air_opt_bw_var_ops(los, head(rm), None), None)
    all = xa_air_opt_bw_assemble(blocks, 0, h, hterm, xa_append_fast(gbs, hot), rset, m, xa_air_opt_bw_merge_params(los, (pfx + "m"), cx, mren, head(rm), None), mname, xa_air_opt_bw_var_ops(los, {}, None), mren, None, None)
    return cons(
        xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(all)),
        cons(xa_air_blk_name(al_vec_ref(blocks, h)), xa_air_opt_bw_blk_names(gbs, None))
    )

# `m` with each string of `xs` mapped to t.
def xa_air_opt_bw_put_strs(xs, m):
    if (xs is None):
        return m
    else:
        return xa_air_opt_bw_put_strs(tail(xs), map_put(m, head(xs), True))

# Rounds of xa-air-opt-bw-fn from round `n` while the block count stays within `cap`: each versions the region of the
# first head in RPO (skipping the blocks named in `failed`) whose plan saves a compare. `fresh` is nil in round 0 and
# computed there (xa-air-opt-bw-pick-pfx); `cx0` is the context of `fn` when a recheck already computed it, else nil.
def xa_air_opt_bw_rounds(fn, n: int, cap: int, failed, fresh, cx0):
    if ((n >= 24) or (al_len(xa_air_fn_blocks(fn)) > cap)):
        return fn
    else:
        cx = (xa_air_opt_bw_cx(fn) if (cx0 is None) else cx0)
        fr = xa_air_opt_bw_find(cx[4], cx, failed, 256)
        fr0 = (fresh if ((head(fr) is None) or (n > 0)) else (
            xa_air_opt_bw_pfx_free_m(cx[2], "bw")
            if al_truthy(xa_air_opt_bw_pfx_free_m(cx[1], "bw"))
            else None
        ))
        if (head(fr) is None):
            return fn
        else:
            pl = head(fr)
            ar = xa_air_opt_bw_apply(fn, cx, pl, n, fr0)
            zc = pl[8]
            cx2 = (None if (zc is None) else xa_air_opt_bw_cx(head(ar)))
            if ((zc is None) or al_truthy(xa_air_opt_bw_zcheck_blks(head(zc), tail(zc), cx2))):
                return xa_air_opt_bw_rounds(head(ar), al_wrap((n + 1)), cap, xa_air_opt_bw_put_strs(tail(ar), tail(fr)), fr0, cx2)
            else:
                return xa_air_opt_bw_rounds(fn, al_wrap((n + 1)), cap, map_put(tail(fr), xa_air_blk_name(xa_air_opt_bw_blk(pl[0], cx)), True), fr0, cx)

# Cleanup of a versioned function: xa-air-opt-l-fn-core without its known-bits, dominator-propagation and guard
# positioning passes, which already ran on the code the copies came from. Strength reduction, jump threading,
# block-parameter elimination with jump merging, GVN, diamond fusion, pruning, DCE and allocation coalescing merge
# each hot copy's straight-line blocks and share the guard's index words with it.
def xa_air_opt_bw_tidy(fn):
    blocks0 = xa_air_fn_blocks(fn)
    valtbl0 = xa_air_fn_valtbl(fn)
    blkidx0 = xa_air_fn_blkidx(fn)
    sr = xa_air_opt_l_sr_with_rpo_opt(blocks0, valtbl0, blkidx0, None)
    hc = nth(3, sr)
    tr = xa_air_opt_l_jump_thread_core_opt(nth(0, sr), hc)
    sc = xa_air_opt_l_simp_cfg_core(
        head(tr),
        blocks0,
        blkidx0,
        valtbl0,
        (None if (al_truthy(tail(tr)) or al_truthy(hc)) else nth(2, sr)),
        hc,
        hc
    )
    gv = xa_air_opt_gvn_jt(nth(0, sc), nth(1, sc), nth(3, sc), None, valtbl0, None, hc)
    tr1 = (
        xa_air_opt_l_jump_thread_core_opt(head(gv), hc)
        if al_truthy(nth(2, gv))
        else cons(head(gv), None)
    )
    fd = xa_air_opt_l_fuse_diamonds_core(head(tr1), nth(1, sc), None, hc)
    pr = xa_air_opt_prune_unreachable_with_rpo(
        head(fd),
        nth(1, sc),
        (None if (al_truthy(tail(tr1)) or al_truthy(tail(fd))) else nth(3, gv))
    )
    dr = xa_air_opt_dce_after_prune(pr, hc)
    cr = xa_air_opt_l_coalesce_blks(head(dr), 0, al_len(head(dr)), None, None)
    return xa_air_opt_rebuild_fn_bi(fn, head(cr), nth(1, pr))

# True when instructions `insts` below index `i` define `cn` by an `l.ult`.
def xa_air_opt_bw_ult_def_p(insts: list[Any], i: int, cn):
    ds = (None if (i < 0) else xa_air_inst_dsts(al_vec_ref(insts, i)))
    if (i < 0):
        return None
    elif (pairp(ds) and al_equal(head(head(ds)), cn)):
        return al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))), "l.ult")
    else:
        return xa_air_opt_bw_ult_def_p(insts, al_wrap((i - 1)), cn)

# True when at least `k` blocks of `blocks` from `b` on end in a `br` on an `l.ult` of their own, the shape of every
# bounds check: a cheap filter before the pass computes any CFG facts.
def xa_air_opt_bw_has_checks_p(blocks: list[Any], b: int, k: int):
    if (k <= 0):
        return True
    elif (b >= al_len(blocks)):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        as_ = (None if (tm is None) else xa_air_term_args(tm))
        hit = (
            (
                (
                    (
                        xa_air_opt_bw_ult_def_p(xa_air_blk_insts(blk), al_wrap((al_len(xa_air_blk_insts(blk)) - 1)), nth(1, head(as_)))
                        if al_truthy(xa_air_opt_licm_var_p(head(as_)))
                        else None
                    )
                    if pairp(as_)
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")
                else None
            )
            if (not (tm is None))
            else None
        )
        return xa_air_opt_bw_has_checks_p(blocks, al_wrap((b + 1)), (al_wrap((k - 1)) if al_truthy(hit) else k))

# Straight-line bounds-check window coalescing of one `loop-opt` AIR-L function (see the section notes). A function
# with exception handlers, under 3 or over 3000 blocks, or fewer than two bounds-check shaped branches is returned
# unchanged, a versioned one after xa-air-opt-bw-tidy.
def xa_air_opt_bw_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 3) or
        (nb > 3000) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (not al_truthy(xa_air_opt_bw_has_checks_p(blocks, 0, 2))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        r = xa_air_opt_bw_rounds(fn, 0, al_wrap((al_wrap((nb * 4)) + 256)), {}, None, None)
        if al_eq(r, fn):
            return fn
        else:
            return xa_air_opt_bw_tidy(r)

# Rebase arm `name` of a tagged f64 read at index word `w` against count `n`, entering `ld` (or the shared trap).
def xa_air_opt_bw_st_rb(name, w, ld):
    return ("    (block " + name + " () (attrs cold)\n" + "      (= (" + name + "r i64) (l.sar " + w + " (i 3)))\n      (= (" + name + "s i64) (l.add " + name + "r n))\n" + "      (= (" + name + "k b1) (l.ult " + name + "s n))\n      (= (" + name + "o i64) (l.shl " + name + "s (i 3)))\n" + "      (br " + name + "k (" + ld + " " + name + "o) oob))\n")

# Read of lane word `w` of `v` in block `blk`: its check `cname`, then the load block `ld` (parameter `p`) holding `x`.
def xa_air_opt_bw_st_rd(blk, w, cname, ld, p, x, body):
    return ("      (= (" + cname + " b1) (l.ult " + w + " l))\n      (br " + cname + " (" + ld + " " + w + ") " + blk + "rb))\n" + xa_air_opt_bw_st_rb((blk + "rb"), w, ld) + "    (block " + ld + " ((" + p + " i64))\n      (= (" + x + " f64) (l.loadx (type f64) v " + p + " (i 1) (i 11)))\n" + body)

# Header and entry block of window fixture `name`: f64 vector `v`, fixnum base `b`, its word `w`, the count `n` and
# the tagged bound `l`.
def xa_air_opt_bw_st_hd(name):
    return ("  (func " + name + " ((v val ((kind f64-vec))) (b val (fix))) -> (f64)\n" + "    (attrs (effects read trap noreturn) loop-opt)\n" + "    (block entry ((v val ((kind f64-vec))) (b val (fix)))\n" + "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n" + "      (= (l i64) (l.shl n (i 3)))\n")

# Window fixtures: `bw_xyz` reads lanes b, b+1, b+2 (versioned: two hot checks), `bw_two` lanes b, b+1 (kept: no
# compare to save), `bw_desc` lanes b+2, b+1, b (versioned with a sign test), and `bw_join` lanes b, b+1, b+2 whose
# middle read has a slow arm joining after the window, so the merge point must move past that join.
def xa_air_opt_bw_st_src():
    tl = "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n"
    return (xa_air_opt_bw_st_hd("bw_xyz") + xa_air_opt_bw_st_rd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n") + xa_air_opt_bw_st_rd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (w2 i64) (l.add w (i 16)))\n") + xa_air_opt_bw_st_rd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n") + tl + xa_air_opt_bw_st_hd("bw_two") + xa_air_opt_bw_st_rd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n") + xa_air_opt_bw_st_rd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (t1 f64) (l.fadd x0 x1))\n      (ret t1))\n") + tl + xa_air_opt_bw_st_hd("bw_desc") + "      (= (w2 i64) (l.add w (i 16)))\n" + xa_air_opt_bw_st_rd("entry", "w2", "c2", "ld2", "p2", "x2", "      (= (w1 i64) (l.add w (i 8)))\n") + xa_air_opt_bw_st_rd("ld2", "w1", "c1", "ld1", "p1", "x1", "") + xa_air_opt_bw_st_rd("ld1", "w", "c0", "ld0", "p0", "x0", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n") + tl + xa_air_opt_bw_st_hd("bw_join") + xa_air_opt_bw_st_rd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n") + "      (= (c1 b1) (l.ult w1 l))\n      (br c1 (ld1 w1) sl1))\n" + "    (block sl1 () (attrs cold)\n      (= (z f64) (l.bitcast (type f64) (i 0)))\n      (jump jn z))\n" + "    (block ld1 ((p1 i64))\n      (= (x1 f64) (l.loadx (type f64) v p1 (i 1) (i 11)))\n      (= (w2 i64) (l.add w (i 16)))\n" + xa_air_opt_bw_st_rd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (jump jn t0))\n") + "    (block jn ((y f64))\n      (= (t1 f64) (l.fadd x0 y))\n      (ret t1))\n" + tl)

# Soundness fixtures, three-lane windows: `bw_rv` over a value with only a `(kind vec)` fact (a raw struct has no
# length at +3), `bw_ft` whose first word is the `l.val.bits` of an `l.fix.word` without `tag0` (`and -8`, so not
# the raw word `r` the other lanes add to) and `bw_ft0` the same with `tag0`, and `bw_pb` taking the bits of a value
# that may be a pointer through two `l.val.bits` (a moving GC may change them in between, so no shared root).
def xa_air_opt_bw_st_src2():
    tl = "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n"
    nl = "      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n"
    return (xa_air_opt_bw_st_fhd("bw_rv", "(v val ((kind vec))) (b val (fix))") + "      (= (w i64) (l.val.bits b))\n" + nl + xa_air_opt_bw_st_lanes("w", "w") + tl + xa_air_opt_bw_st_fhd("bw_ft", "(v val ((kind f64-vec))) (r i64)") + "      (= (f val) (l.fix.word r))\n      (= (u i64) (l.val.bits f))\n" + nl + xa_air_opt_bw_st_lanes("u", "r") + tl + xa_air_opt_bw_st_fhd("bw_ft0", "(v val ((kind f64-vec))) (r i64)") + "      (= (f val) (l.fix.word r) (attr tag0 t))\n      (= (u i64) (l.val.bits f))\n" + nl + xa_air_opt_bw_st_lanes("u", "r") + tl + xa_air_opt_bw_st_fhd("bw_pb", "(v val ((kind f64-vec))) (q val)") + "      (= (u i64) (l.val.bits q))\n      (= (r i64) (l.val.bits q))\n" + nl + xa_air_opt_bw_st_lanes("u", "r") + tl)

# Header and entry block line of fixture `name` with parameters `ps`.
def xa_air_opt_bw_st_fhd(name, ps):
    return ("  (func " + name + " (" + ps + ") -> (f64)\n    (attrs (effects read trap noreturn) loop-opt)\n    (block entry (" + ps + ")\n")

# Fixture `bw_ent` (Opus R113): the entry block is the header of a self-tail loop whose back edge passes `v` for `u`,
# so `u` holds the caller's vector on the first trip. Lanes b and b+1 of `v` and lane b+2 of `u` must not form one
# window, whose guard would test b+2 against `v`'s count and drop `u`'s own check.
def xa_air_opt_bw_st_src3():
    return ("  (func bw_ent ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix))) -> (f64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix)))\n" + "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n" + xa_air_opt_bw_st_rd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n") + xa_air_opt_bw_st_rd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (w2 i64) (l.add w (i 16)))\n") + "      (= (m i64) (l.load (type i64) u (i 3)))\n      (= (k i64) (l.shl m (i 3)))\n" + "      (= (c2 b1) (l.ult w2 k))\n      (br c2 (ld2 w2) urb))\n" + "    (block urb () (attrs cold)\n      (= (urbr i64) (l.sar w2 (i 3)))\n      (= (urbs i64) (l.add urbr m))\n" + "      (= (urbk b1) (l.ult urbs m))\n      (= (urbo i64) (l.shl urbs (i 3)))\n      (br urbk (ld2 urbo) oob))\n" + "    (block ld2 ((p2 i64))\n      (= (x2 f64) (l.loadx (type f64) u p2 (i 1) (i 11)))\n" + "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (= (c3 b1) (l.lt w (i 0)))\n" + "      (br c3 back done))\n    (block back ()\n      (jump entry v v b))\n    (block done ()\n      (ret t1))\n" + "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n")

# Diamond string float load steps `i`..7 at constant offsets 1+8*i (cold arms join with no shared trap block).
def xa_air_opt_bw_st_abs_rds(i: int, acc):
    if (i >= 8):
        return acc
    else:
        k = str(i)
        return xa_air_opt_bw_st_abs_rds(al_wrap((i + 1)), (acc + "      (= (c" + k + " b1) (l.ult (i " + str(al_wrap((1 + al_wrap((i * 8))))) + ") n))\n" + "      (br c" + k + " ld" + k + " sl" + k + "))\n" + "    (block ld" + k + " ()\n      (= (x" + k + " f64) (l.load (type f64) s (i " + str(al_wrap((15 + al_wrap((i * 8))))) + ")))\n      (jump jn" + k + " x" + k + "))\n" + "    (block sl" + k + " () (attrs cold)\n      (= (z" + k + " f64) (l.bitcast (type f64) (i 0)))\n      (jump jn" + k + " z" + k + "))\n" + "    (block jn" + k + " ((v" + k + " f64))\n"))

# Fixture `bw_abs`: 8 diamond string float loads with no shared trap block before a branch into an absorbed return
# block reading 7 live-out f64 values; `m = ld7` is the recheck fallback once `jn7` and `done` fail f64 crowding, so
# `same-rset` must keep the absorbed block in `rl` for `zcheck-blks` to reject it before `jn0` versions the tail.
def xa_air_opt_bw_st_src4():
    return ("  (func bw_abs ((s val ((kind string)))) -> (f64)\n" + "    (attrs (effects read) loop-opt)\n" + "    (block entry ((s val ((kind string))))\n      (= (n i64) (l.load (type i64) s (i 6)))\n" + xa_air_opt_bw_st_abs_rds(0, "") + "      (= (eq7 b1) (l.fcmp (sym oeq) v7 v7))\n      (br eq7 (done v7) alt))\n" + "    (block alt ()\n      (= (za f64) (l.bitcast (type f64) (i 0)))\n      (jump done za))\n" + "    (block done ((vy f64))\n" + "      (= (s0 f64) (l.fadd v0 v1))\n      (= (s1 f64) (l.fadd s0 v2))\n      (= (s2 f64) (l.fadd s1 v3))\n" + "      (= (s3 f64) (l.fadd s2 v4))\n      (= (s4 f64) (l.fadd s3 v5))\n      (= (s5 f64) (l.fadd s4 v6))\n" + "      (= (s6 f64) (l.fadd s5 vy))\n      (ret s6)))\n")

# Blocks reading lane words `w0`, `w`+8 and `w`+16 of `v` from the entry block on and returning their sum.
def xa_air_opt_bw_st_lanes(w0, w):
    return (xa_air_opt_bw_st_rd("entry", w0, "c0", "ld0", "p0", "x0", ("      (= (w1 i64) (l.add " + w + " (i 8)))\n")) + xa_air_opt_bw_st_rd("ld0", "w1", "c1", "ld1", "p1", "x1", ("      (= (w2 i64) (l.add " + w + " (i 16)))\n")) + xa_air_opt_bw_st_rd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n"))

# Unit checks: names holding the old separator spell distinct keys, a `(bits x)` root differs from an SSA name
# spelled as its printed form, a merge parameter drops a `len-of` fact naming a region value that is no live-out, and
# a `len-of` fact operand (`imm-fact`) counts as a use and is renamed.
def xa_air_opt_bw_st_units():
    s1 = [0, "c", None, None, "a|wt", sym("w"), True, "b", 0, "l"]
    s2 = [0, "c", None, None, "a", sym("w"), True, "wt|b", 0, "l"]
    s3 = [0, "c", None, None, "a", sym("w"), True, [sym("bits"), "x"], 0, "l"]
    s4 = [0, "c", None, None, "a", sym("w"), True, str([sym("bits"), "x"]), 0, "l"]
    dm = map_put(map_put({}, "x", True), "y", True)
    mren = map_put({}, "y", [sym("var"), "mpy"])
    return [
        xa_air_opt_licm_st_check(
            al_bool((not al_equal(xa_air_opt_bw_key(s1), xa_air_opt_bw_key(s2)))),
            "bw-key-injective"
        ),
        xa_air_opt_licm_st_check(
            al_bool((not al_equal(xa_air_opt_bw_key(s3), xa_air_opt_bw_key(s4)))),
            "bw-key-bits-root"
        ),
        xa_air_opt_licm_st_check(
            al_bool((not al_equal(xa_air_opt_bw_skey(s3), xa_air_opt_bw_skey(s4)))),
            "bw-skey-bits-root"
        ),
        xa_air_opt_licm_st_check(
            al_equal(xa_air_opt_bw_merge_facts([["len-of", "x"], ["len-of", "y"], ["len-of", "z"]], mren, dm, None), [["len-of", "y"], ["len-of", "z"]]),
            "bw-merge-drops-region-len-of"
        ),
        xa_air_opt_licm_st_check(
            al_equal(xa_air_opt_bw_op_uses([sym("imm-fact"), ["len-of", "x"]], dm, None), ["x"]),
            "bw-imm-fact-use"
        ),
        xa_air_opt_licm_st_check(
            al_equal(xa_air_opt_bw_ren_op([sym("imm-fact"), ["len-of", "y"]], mren, {}), [sym("imm-fact"), ["len-of", "mpy"]]),
            "bw-imm-fact-ren"
        )
    ]

# Count of `op` instructions in the non-cold blocks of function `fname` of module `m`, or -1 when it is missing.
def xa_air_opt_bw_st_hot(m, fname, op):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    if (fn is None):
        return -1
    else:
        return xa_air_opt_bw_st_hot_blks(xa_air_fn_blocks(fn), 0, op, 0)

# Loop of xa-air-opt-bw-st-hot over the blocks from `b`.
def xa_air_opt_bw_st_hot_blks(blocks: list[Any], b: int, op, acc: int):
    if (b >= al_len(blocks)):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        return xa_air_opt_bw_st_hot_blks(blocks, al_wrap((b + 1)), op, (
            acc
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))
            else xa_air_opt_loop_st_nop_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), op, acc)
        ))

# Module `m` with xa-air-opt-bw-fn applied to every function.
def xa_air_opt_bw_st_mod(m):
    return xa_air_mk_mod(
        xa_air_mod_name(m),
        xa_air_mod_data(m),
        xa_air_opt_bw_st_fns(xa_air_mod_funcs(m), None),
        xa_air_mod_attrs(m)
    )

# xa-air-opt-bw-fn over the functions `fns`.
def xa_air_opt_bw_st_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_bw_st_fns(tail(fns), cons(xa_air_opt_bw_fn(head(fns)), acc))

# Window self-test (part of xa-air-opt-lv-selftest): the fixtures verify before and after the pass, three reads keep
# two hot checks (the head's and one guard), two reads stay as they were, a descending window adds a sign test, a
# window whose slow arm joins later still verifies, the soundness fixtures (xa-air-opt-bw-st-src2) keep all three
# checks but `bw_ft0`, `bw_ent` keeps all three (xa-air-opt-bw-st-src3), `bw_abs` rejects the invalid absorbed-exit
# fallback and versions its 7-load tail to 3 hot checks (xa-air-opt-bw-st-src4), and the unit checks hold
# (xa-air-opt-bw-st-units). Returns the failing check names.
def xa_air_opt_bw_selftest():
    pr = xa_air_parse_str(("(air-module bw_st (attrs privileged)\n" + xa_air_opt_bw_st_src() + xa_air_opt_bw_st_src2() + xa_air_opt_bw_st_src3() + xa_air_opt_bw_st_src4() + ")\n"))
    if al_truthy(xa_air_err_p(pr)):
        return [("bw-parse: " + str(tail(pr)))]
    else:
        m = xa_air_opt_bw_st_mod(tail(pr))
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_licm_st_check(
                    al_bool((not (head(xa_air_verify_mod_opts(tail(pr), True)) is None))),
                    "bw-fixture-verify"
                ),
                xa_air_opt_licm_st_check(
                    al_bool((not (head(xa_air_verify_mod_opts(m, True)) is None))),
                    "bw-out-verify"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(tail(pr), "bw_xyz", "l.ult"), 3)),
                    "bw-xyz-before"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_xyz", "l.ult"), 2)),
                    "bw-xyz-two-hot-checks"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_two", "l.ult"), 2)),
                    "bw-two-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "bw_two", "l.ult"), 4)),
                    "bw-two-unversioned"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_desc", "l.ult"), 1)),
                    "bw-desc-one-ult"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_desc", "l.ge"), 1)),
                    "bw-desc-sign"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_join", "l.ult"), 2)),
                    "bw-join-versioned"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_rv", "l.ult"), 3)),
                    "bw-rv-kind-vec-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_ft", "l.ult"), 3)),
                    "bw-ft-untagged-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_ft0", "l.ult"), 2)),
                    "bw-ft0-tag0-versioned"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_pb", "l.ult"), 3)),
                    "bw-pb-pointer-bits-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_ent", "l.ult"), 3)),
                    "bw-ent-entry-param-own-root"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_opt_bw_st_hot(m, "bw_abs", "l.ult"), 3)),
                    "bw-abs-safe-tail-versioned"
                )
            ],
            xa_air_opt_licm_st_fails(xa_air_opt_bw_st_units(), None)
        )

# True when `op` is a pure privileged address-computation op safe to duplicate across unroll steps (never `l.alloca` or I/O).
# local
def xa_air_opt_su_priv_addr_op_p(op):
    return (
        al_equal(op, "l.ptr.add") or
        (
            al_equal(op, "l.ptr.to.i64") or
            (al_equal(op, "l.i64.to.ptr") or (al_equal(op, "l.sym.addr") or al_equal(op, "l.val.from.i64")))
        )
    )

# True when `ins` is a pure scalar/address op or plain non-volatile/non-atomic `l.load` safe to clone across steps.
# local
def xa_air_opt_su_inst_ok_p(ins):
    op = str(xa_air_inst_op(ins))
    attrs = xa_air_inst_attrs(ins)
    facts = xa_air_inst_facts(ins)
    ds = xa_air_inst_dsts(ins)
    info = xa_air_op_info(op)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_bool((not al_equal(op, "l.tc.load")))
                                        if al_truthy((True if al_num_eq((nth(5, info) & 1024), 0) else xa_air_opt_su_priv_addr_op_p(op)))
                                        else None
                                    )
                                    if al_num_eq((nth(5, info) & 1007), 0)
                                    else None
                                )
                                if al_num_eq((nth(4, info) & 510), 0)
                                else None
                            )
                            if al_equal(nth(0, info), "l")
                            else None
                        )
                        if (not (info is None))
                        else None
                    )
                    if (attrs is None)
                    else None
                )
                if (facts is None)
                else None
            )
            if (tail(ds) is None)
            else None
        )
        if pairp(ds)
        else None
    )

# Constant non-negative byte offset (`0..1048576`) of `(l.add g c)` or `(l.load ty ptr c)` for disp8 unroll sizing.
# local
def xa_air_opt_su_inst_off(ins, g):
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    if (al_equal(op, "l.add") and pairp(as_) and pairp(tail(as_))):
        a = head(as_)
        b = nth(1, as_)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_equal(xa_air_v_op_arg1(a), g) and
            al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(b)) and
            (not f64p(xa_air_v_op_arg1(b))) and
            (xa_air_v_op_arg1(b) >= 0)):
            if (xa_air_v_op_arg1(b) > 1048576):
                return 1048576
            else:
                return xa_air_v_op_arg1(b)
        elif (al_eq(xa_air_v_op_tag(b), sym("var")) and
            al_equal(xa_air_v_op_arg1(b), g) and
            al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(a)) and
            (not f64p(xa_air_v_op_arg1(a))) and
            (xa_air_v_op_arg1(a) >= 0)):
            if (xa_air_v_op_arg1(a) > 1048576):
                return 1048576
            else:
                return xa_air_v_op_arg1(a)
        else:
            return 0
    elif (al_equal(op, "l.load") and
        pairp(as_) and
        pairp(tail(as_)) and
        pairp(tail(tail(as_))) and
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
        numberp(xa_air_v_op_arg1(nth(2, as_))) and
        (not f64p(xa_air_v_op_arg1(nth(2, as_)))) and
        (xa_air_v_op_arg1(nth(2, as_)) >= 0)):
        k = xa_air_v_op_arg1(nth(2, as_))
        if (k > 1048576):
            return 1048576
        else:
            return k
    else:
        return 0

# Checks all instructions of body `B` for scan-unroll eligibility and records max constant byte offset (`>= 0`).
# local
def xa_air_opt_su_body_scan(insts: list[Any], i: int, n: int, g, max_off: int):
    if (i >= n):
        return max_off
    else:
        ins = al_vec_ref(insts, i)
        if (not al_truthy(xa_air_opt_su_inst_ok_p(ins))):
            return -1
        else:
            off = xa_air_opt_su_inst_off(ins, g)
            return xa_air_opt_su_body_scan(insts, al_wrap((i + 1)), n, g, (off if (off > max_off) else max_off))

# Checks a single simple operand (non-blk-ref) against `def-set` and `g`.
# local
def xa_air_opt_su_simple_ok_p(op, def_set, g, allow_g):
    if (pairp(op) and al_eq(head(op), sym("var"))):
        vn = nth(1, op)
        return (
            (allow_g if al_truthy(allow_g) else al_bool((not al_equal(vn, g))))
            if (not (vn in def_set))
            else None
        )
    else:
        return True

# Tail-recursively checks a flat list of simple operands against `def-set` and `g`.
# local
def xa_air_opt_su_simple_list_ok_p(xs, def_set, g, allow_g):
    if (not pairp(xs)):
        return True
    elif (not al_truthy(xa_air_opt_su_simple_ok_p(head(xs), def_set, g, allow_g))):
        return None
    else:
        return xa_air_opt_su_simple_list_ok_p(tail(xs), def_set, g, allow_g)

# Tail-recursively checks an instruction or terminator operand list (including `blk-ref` and `sw-arm` arg lists).
# local
def xa_air_opt_su_ops_ok_p(ops, def_set, g, allow_g):
    if (not pairp(ops)):
        return True
    else:
        o = head(ops)
        ok = (True if (not pairp(o)) else (xa_air_opt_su_simple_list_ok_p(nth(2, o), def_set, g, allow_g) if al_eq(head(o), sym("blk-ref")) else ((
            lambda br:
                (
                    xa_air_opt_su_simple_list_ok_p(nth(2, br), def_set, g, allow_g)
                    if (pairp(br) and al_eq(head(br), sym("blk-ref")))
                    else True
                )
        )(nth(2, o)) if al_eq(head(o), sym("sw-arm")) else xa_air_opt_su_simple_ok_p(o, def_set, g, allow_g))))
        if al_truthy(ok):
            return xa_air_opt_su_ops_ok_p(tail(ops), def_set, g, allow_g)
        else:
            return None

# Checks all instructions of one block for disallowed external uses of loop-local SSA names or `g`.
# local
def xa_air_opt_su_blk_uses_ok_p(insts: list[Any], i: int, n: int, def_set, g, allow_g):
    if (i >= n):
        return True
    elif al_truthy(xa_air_opt_su_ops_ok_p(xa_air_inst_args(al_vec_ref(insts, i)), def_set, g, allow_g)):
        return xa_air_opt_su_blk_uses_ok_p(insts, al_wrap((i + 1)), n, def_set, g, allow_g)
    else:
        return None

# Verifies no block outside `{h, b, l}` uses any value in `def-set`, and every external use of `g` lies in `dom(e)`.
# local
def xa_air_opt_su_ext_ok_p(blocks: list[Any], i: int, nb: int, h, b, l, e, idom, def_set, g):
    if (i >= nb):
        return True
    elif (al_num_eq(i, h) or al_num_eq(i, b) or al_num_eq(i, l)):
        return xa_air_opt_su_ext_ok_p(blocks, al_wrap((i + 1)), nb, h, b, l, e, idom, def_set, g)
    else:
        blk = al_vec_ref(blocks, i)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        allow_g = xa_air_v_dom_p(e, i, idom)
        if (al_truthy(xa_air_opt_su_blk_uses_ok_p(insts, 0, al_len(insts), def_set, g, allow_g)) and
            ((tm is None) or al_truthy(xa_air_opt_su_ops_ok_p(xa_air_term_args(tm), def_set, g, allow_g)))):
            return xa_air_opt_su_ext_ok_p(blocks, al_wrap((i + 1)), nb, h, b, l, e, idom, def_set, g)
        else:
            return None

# Collects all single-dst SSA names defined in `insts[i..n)` into set `m`.
# local
def xa_air_opt_su_add_defs(insts: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ds = xa_air_inst_dsts(al_vec_ref(insts, i))
        return xa_air_opt_su_add_defs(insts, al_wrap((i + 1)), n, (map_put(m, xa_air_v_dst_name(head(ds)), True) if pairp(ds) else m))

# Checks every predecessor of `h` other than `l` is not dominated by `h` (so `l` is the sole backedge).
# local
def xa_air_opt_su_sole_be_p(ps, h, l, idom):
    if (ps is None):
        return True
    elif al_num_eq(head(ps), l):
        return xa_air_opt_su_sole_be_p(tail(ps), h, l, idom)
    elif al_truthy(xa_air_v_dom_p(h, head(ps), idom)):
        return None
    else:
        return xa_air_opt_su_sole_be_p(tail(ps), h, l, idom)

# Recognizes a 3-block counted early-exit scan loop `(H, B, L)` at header `h`, returning a plan vector or nil.
# local
def xa_air_opt_su_match(h: int, blocks, blkidx, pred_cnt, preds_m, idom):
    hblk = al_vec_ref(blocks, h)
    hattrs = xa_air_blk_attrs(hblk)
    hparams = xa_air_blk_params(hblk)
    hinsts = xa_air_blk_insts(hblk)
    htm = xa_air_blk_term(hblk)
    if (not ((h > 0) and
        al_truthy(xa_air_opt_tags_has_p(hattrs, "loop-header")) and
        (not al_truthy(xa_air_opt_tags_has_p(hattrs, "cold"))) and
        (not al_truthy(xa_air_opt_tags_has_p(hattrs, "handler"))) and
        pairp(hparams) and
        (tail(hparams) is None) and
        al_equal(str(xa_air_v_param_type(head(hparams))), "i64") and
        (xa_air_v_param_facts(head(hparams)) is None) and
        al_num_eq(al_len(hinsts), 1) and
        (not (htm is None)) and
        al_equal(str(xa_air_term_op(htm)), "br"))):
        return None
    else:
        g = xa_air_v_param_name(head(hparams))
        hi0 = hinsts[0]
        hop = str(xa_air_inst_op(hi0))
        has = xa_air_inst_args(hi0)
        hds = xa_air_inst_dsts(hi0)
        htargs = xa_air_term_args(htm)
        inv_h = (al_equal(hop, "l.gt") or al_equal(hop, "l.ge"))
        ok_h = (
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
                                                        al_eq(xa_air_v_op_tag(head(htargs)), sym("var")) and
                                                        al_equal(xa_air_v_op_arg1(head(htargs)), xa_air_v_dst_name(head(hds)))
                                                    )
                                                    if al_truthy((
                                                        lambda lim:
                                                            (
                                                                numberp(lim) and
                                                                (
                                                                    al_bool((not f64p(lim))) and
                                                                    (al_bool((lim >= -4611686018427387904)) and al_bool((lim <= 4611686018427387903)))
                                                                )
                                                            )
                                                    )(xa_air_v_op_arg1(nth(1, has))))
                                                    else None
                                                )
                                                if al_eq(xa_air_v_op_tag(nth(1, has)), sym("imm-i"))
                                                else None
                                            )
                                            if al_equal(xa_air_v_op_arg1(head(has)), g)
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(head(has)), sym("var"))
                                        else None
                                    )
                                    if pairp(tail(has))
                                    else None
                                )
                                if pairp(has)
                                else None
                            )
                            if (tail(hds) is None)
                            else None
                        )
                        if pairp(hds)
                        else None
                    )
                    if (xa_air_inst_facts(hi0) is None)
                    else None
                )
                if (xa_air_inst_attrs(hi0) is None)
                else None
            )
            if al_truthy((True if al_equal(hop, "l.le") else (True if al_equal(hop, "l.lt") else inv_h)))
            else None
        )
        bref = ((nth(2, htargs) if al_truthy(inv_h) else nth(1, htargs)) if al_truthy(ok_h) else None)
        bid = (
            blkidx.get(xa_air_v_op_arg1(bref))
            if (al_truthy(bref) and
                al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) and
                (xa_air_v_op_arg2(bref) is None))
            else None
        )
        if ((bid is None) or al_num_eq(bid, h) or (not al_equal(pred_cnt.get(bid), 1))):
            return None
        else:
            return xa_air_opt_su_match_body(h, bid, g, hop, xa_air_v_op_arg1(nth(1, has)), inv_h, blocks, blkidx, pred_cnt, preds_m, idom)

# Completes scan-loop pattern matching on body `b`, latch `l`, and early-exit `e`.
# local
def xa_air_opt_su_match_body(h: int, b: int, g, hop, lim, inv_h, blocks, blkidx, pred_cnt, preds_m, idom):
    bblk = al_vec_ref(blocks, b)
    binsts = xa_air_blk_insts(bblk)
    bn = al_len(binsts)
    btm = xa_air_blk_term(bblk)
    battrs = xa_air_blk_attrs(bblk)
    max_off = (
        xa_air_opt_su_body_scan(binsts, 0, bn, g, 0)
        if ((xa_air_blk_params(bblk) is None) and
            (bn >= 1) and
            (bn <= 16) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "cold"))) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "handler"))) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header"))) and
            (not (btm is None)) and
            al_equal(str(xa_air_term_op(btm)), "br"))
        else -1
    )
    if (max_off < 0):
        return None
    else:
        btargs = xa_air_term_args(btm)
        t1 = nth(1, btargs)
        f1 = nth(2, btargs)
        tid1 = (
            blkidx.get(xa_air_v_op_arg1(t1))
            if (al_eq(xa_air_v_op_tag(t1), sym("blk-ref")) and (xa_air_v_op_arg2(t1) is None))
            else None
        )
        fid1 = (
            blkidx.get(xa_air_v_op_arg1(f1))
            if (al_eq(xa_air_v_op_tag(f1), sym("blk-ref")) and (xa_air_v_op_arg2(f1) is None))
            else None
        )
        hname = xa_air_blk_name(al_vec_ref(blocks, h))
        l_t = (
            (
                (
                    (
                        xa_air_opt_su_latch_step(al_vec_ref(blocks, tid1), hname, g)
                        if al_equal(pred_cnt.get(tid1), 1)
                        else None
                    )
                    if (not al_num_eq(tid1, b))
                    else None
                )
                if (not al_num_eq(tid1, h))
                else None
            )
            if (not (tid1 is None))
            else None
        )
        l_f = (
            (
                (
                    (
                        (
                            xa_air_opt_su_latch_step(al_vec_ref(blocks, fid1), hname, g)
                            if al_equal(pred_cnt.get(fid1), 1)
                            else None
                        )
                        if (not al_num_eq(fid1, b))
                        else None
                    )
                    if (not al_num_eq(fid1, h))
                    else None
                )
                if (not (fid1 is None))
                else None
            )
            if (not al_truthy(l_t))
            else None
        )
        step = (l_t if al_truthy(l_t) else l_f)
        l_on_t = al_bool((not (l_t is None)))
        l = (tid1 if al_truthy(l_on_t) else fid1)
        eeref = (f1 if al_truthy(l_on_t) else t1)
        e = (
            blkidx.get(xa_air_v_op_arg1(eeref))
            if (al_truthy(step) and al_eq(xa_air_v_op_tag(eeref), sym("blk-ref")))
            else None
        )
        if ((step is None) or
            (e is None) or
            al_num_eq(e, h) or
            al_num_eq(e, b) or
            al_num_eq(e, l) or
            (not al_equal(pred_cnt.get(e), 1)) or
            (not al_truthy(xa_air_opt_su_sole_be_p(preds_m.get(h), h, l, idom)))):
            return None
        else:
            uf = (4 if ((bn <= 12) and (((3 * step) + max_off) <= 127)) else (2 if ((step + max_off) <= 127) else 0))
            defs0 = xa_air_opt_su_add_defs(xa_air_blk_insts(al_vec_ref(blocks, h)), 0, 1, {})
            bdefs = xa_air_opt_su_add_defs(binsts, 0, bn, {})
            defs1 = xa_air_opt_su_add_defs(binsts, 0, bn, defs0)
            defs2 = xa_air_opt_su_add_defs(xa_air_blk_insts(al_vec_ref(blocks, l)), 0, 1, defs1)
            bc = head(btargs)
            bc_in_b = (al_eq(xa_air_v_op_tag(bc), sym("var")) and al_bool((xa_air_v_op_arg1(bc) in bdefs)))
            if (al_num_eq(uf, 0) or
                (not al_truthy(bc_in_b)) or
                (not al_truthy(xa_air_opt_su_blk_uses_ok_p(binsts, 0, bn, defs0, "", True))) or
                (not al_truthy(xa_air_opt_su_ops_ok_p(btargs, defs0, "", True))) or
                (not al_truthy(xa_air_opt_su_ops_ok_p(xa_air_v_op_arg2(eeref), defs1, "", True))) or
                (not al_truthy(xa_air_opt_su_ext_ok_p(blocks, 0, al_len(blocks), h, b, l, e, idom, defs2, g)))):
                return None
            else:
                return [h, b, l, e, g, hop, lim, inv_h, step, l_on_t, eeref, uf]

# Returns positive step `S <= 64` if block `lblk` is a clean single-instruction latch `g2 = g + S; jump (hname g2)`.
# local
def xa_air_opt_su_latch_step(lblk, hname, g):
    li = xa_air_blk_insts(lblk)
    ltm = xa_air_blk_term(lblk)
    lattrs = xa_air_blk_attrs(lblk)
    if (not ((xa_air_blk_params(lblk) is None) and
        al_num_eq(al_len(li), 1) and
        (not al_truthy(xa_air_opt_tags_has_p(lattrs, "cold"))) and
        (not al_truthy(xa_air_opt_tags_has_p(lattrs, "handler"))) and
        (not al_truthy(xa_air_opt_tags_has_p(lattrs, "loop-header"))) and
        (not (ltm is None)) and
        al_equal(str(xa_air_term_op(ltm)), "jump"))):
        return None
    else:
        ins = li[0]
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        op = str(xa_air_inst_op(ins))
        tref = head(xa_air_term_args(ltm))
        ta = (xa_air_v_op_arg2(tref) if al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) else None)
        if (al_equal(op, "l.add") and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            pairp(tail(as_)) and
            al_eq(xa_air_v_op_tag(tref), sym("blk-ref")) and
            al_equal(xa_air_v_op_arg1(tref), hname) and
            pairp(ta) and
            (tail(ta) is None) and
            al_eq(xa_air_v_op_tag(head(ta)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(ta)), xa_air_v_dst_name(head(ds)))):
            a = head(as_)
            b = nth(1, as_)
            if (al_eq(xa_air_v_op_tag(a), sym("var")) and
                al_equal(xa_air_v_op_arg1(a), g) and
                al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
                numberp(xa_air_v_op_arg1(b)) and
                (not f64p(xa_air_v_op_arg1(b))) and
                (xa_air_v_op_arg1(b) > 0) and
                (xa_air_v_op_arg1(b) <= 64)):
                return xa_air_v_op_arg1(b)
            elif (al_eq(xa_air_v_op_tag(b), sym("var")) and
                al_equal(xa_air_v_op_arg1(b), g) and
                al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
                numberp(xa_air_v_op_arg1(a)) and
                (not f64p(xa_air_v_op_arg1(a))) and
                (xa_air_v_op_arg1(a) > 0) and
                (xa_air_v_op_arg1(a) <= 64)):
                return xa_air_v_op_arg1(a)
            else:
                return None
        else:
            return None

# Picks a fresh `su#<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
# local
def xa_air_opt_su_fresh_pfx(k: int, names):
    pfx = ("su#" + str(k) + "#")
    if al_truthy(xa_air_opt_su_pfx_free_p(names, pfx)):
        return pfx
    else:
        return xa_air_opt_su_fresh_pfx(al_wrap((k + 1)), names)

# True when no string in `names` begins with `pfx`.
# local
def xa_air_opt_su_pfx_free_p(names, pfx):
    if (names is None):
        return True
    elif ((al_len(head(names)) >= al_len(pfx)) and al_equal(al_sub(head(names), 0, al_len(pfx)), pfx)):
        return None
    else:
        return xa_air_opt_su_pfx_free_p(tail(names), pfx)

# Clones body instructions `insts[i..n)` for unroll step `j` with `delta = j * step`, folding `g + c` directly.
# Cloned defs use `spfx ++ "v#" ++ dn` and pass temporaries use `spfx ++ "t#*"`, so names never collide.
# local
def xa_air_opt_su_clone_insts(insts: list[Any], i: int, n: int, g, g_u, delta: int, spfx, sm, acc, off_v):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), sm)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        dn = xa_air_v_dst_name(head(ds))
        ndn = (spfx + "v#" + dn)
        nds = [[ndn, xa_air_v_dst_type(head(ds)), None]]
        as_ = xa_air_inst_args(ins)
        sm1 = map_put(sm, dn, [sym("var"), ndn])
        if ((delta > 0) and
            al_equal(op, "l.add") and
            al_equal(str(xa_air_v_dst_type(head(ds))), "i64") and
            pairp(as_) and
            pairp(tail(as_)) and
            ((al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(head(as_)), g) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    numberp(xa_air_v_op_arg1(nth(1, as_))) and
                    (not f64p(xa_air_v_op_arg1(nth(1, as_)))) and
                    (xa_air_v_op_arg1(nth(1, as_)) >= -1048576) and
                    (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), g) and
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
                    numberp(xa_air_v_op_arg1(head(as_))) and
                    (not f64p(xa_air_v_op_arg1(head(as_)))) and
                    (xa_air_v_op_arg1(head(as_)) >= -1048576) and
                    (xa_air_v_op_arg1(head(as_)) <= 1048576)))):
            c = (
                xa_air_v_op_arg1(head(as_))
                if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i"))
                else xa_air_v_op_arg1(nth(1, as_))
            )
            nins = xa_air_mk_inst(
                nds,
                "l.add",
                [[sym("var"), g_u], [sym("imm-i"), (c + delta)]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_opt_su_clone_insts(insts, al_wrap((i + 1)), n, g, g_u, delta, spfx, sm1, cons(nins, acc), off_v)
        else:
            uses_g = (al_bool((delta > 0)) and al_bool((not al_truthy(xa_air_opt_su_ops_ok_p(as_, {}, g, None)))))
            need_off = (al_bool((off_v is None)) if al_truthy(uses_g) else None)
            ov = ((spfx + "t#g") if al_truthy(need_off) else off_v)
            acc0 = (
                cons(
                    xa_air_mk_inst(
                        [[ov, "i64", None]],
                        "l.add",
                        [[sym("var"), g_u], [sym("imm-i"), delta]],
                        None,
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                )
                if al_truthy(need_off)
                else acc
            )
            sm_cur = map_put(sm, g, [sym("var"), (ov if (delta > 0) else g_u)])
            nas = xa_air_opt_subst_ops(as_, sm_cur, None)
            nins = xa_air_mk_inst(nds, op, nas, None, xa_air_inst_src(ins), None)
            return xa_air_opt_su_clone_insts(insts, al_wrap((i + 1)), n, g, g_u, delta, spfx, sm1, cons(nins, acc0), ov)

# Builds unrolled step blocks `step_0..step_{U-1}` and early-exit stubs `exit_0..exit_{U-1}` in order.
# local
def xa_air_opt_su_build_steps(j: int, uf: int, plan, pfx, g_u, bblk, ename, acc):
    if (j >= uf):
        return reverse(acc)
    else:
        g = al_at(plan, 4)
        step = al_at(plan, 8)
        l_on_t = al_at(plan, 9)
        eeref = al_at(plan, 10)
        delta = al_wrap((j * step))
        spfx = (pfx + str(j) + "#")
        bname = (spfx + "b")
        exname = (spfx + "ex")
        next_name = ((pfx + str(al_wrap((j + 1))) + "#b") if (al_wrap((j + 1)) < uf) else (pfx + "lat"))
        binsts = xa_air_blk_insts(bblk)
        cr = xa_air_opt_su_clone_insts(binsts, 0, al_len(binsts), g, g_u, delta, spfx, {}, None, None)
        bcond = head(xa_air_term_args(xa_air_blk_term(bblk)))
        nbcond = xa_air_opt_subst_op(bcond, tail(cr))
        nref = [sym("blk-ref"), next_name, None]
        exref = [sym("blk-ref"), exname, None]
        bterm = xa_air_mk_term(
            "br",
            ([nbcond, nref, exref] if al_truthy(l_on_t) else [nbcond, exref, nref]),
            xa_air_term_src(xa_air_blk_term(bblk)),
            None
        )
        sblk = xa_air_mk_blk(0, bname, None, head(cr), bterm, None)
        ge_nm = (g_u if al_num_eq(delta, 0) else (spfx + "t#ge"))
        ex_insts = (
            []
            if al_num_eq(delta, 0)
            else [
                xa_air_mk_inst(
                    [[ge_nm, "i64", None]],
                    "l.add",
                    [[sym("var"), g_u], [sym("imm-i"), delta]],
                    None,
                    None,
                    None
                )
            ]
        )
        ee_args0 = xa_air_opt_subst_ops(xa_air_v_op_arg2(eeref), map_put({}, g, [sym("var"), ge_nm]), None)
        ex_term = xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), ename, xa_append_fast(ee_args0, [[sym("var"), ge_nm]])]],
            None,
            None
        )
        exblk = xa_air_mk_blk(0, exname, None, ex_insts, ex_term, None)
        return xa_air_opt_su_build_steps(al_wrap((j + 1)), uf, plan, pfx, g_u, bblk, ename, cons(exblk, cons(sblk, acc)))

# Retargets `blk-ref`s naming `old-name` to `new-name` inside terminator operand list `ops`.
# local
def xa_air_opt_su_retarget_ops(ops, old_name, new_name, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        return xa_air_opt_su_retarget_ops(tail(ops), old_name, new_name, cons(
            ([sym("blk-ref"), new_name, xa_air_v_op_arg2(o)] if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) and al_equal(xa_air_v_op_arg1(o), old_name)) else ([sym("sw-arm"), nth(1, o), [sym("blk-ref"), new_name, xa_air_v_op_arg2(nth(2, o))]] if (al_eq(xa_air_v_op_tag(o), sym("sw-arm")) and
                al_eq(xa_air_v_op_tag(nth(2, o)), sym("blk-ref")) and
                al_equal(xa_air_v_op_arg1(nth(2, o)), old_name)) else o)),
            acc
        ))

# Rewrites original blocks: entries to `h` -> `hu`, `b`'s early exit passes `g`, `e` gains param `g-ee`, `dom(e)` uses `g-ee`.
# local
def xa_air_opt_su_rw_blks(blocks: list[Any], i: int, nb: int, plan, idom, hname, huname, ename, g_ee, acc):
    if (i >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, i)
        h = al_at(plan, 0)
        b = al_at(plan, 1)
        l = al_at(plan, 2)
        e = al_at(plan, 3)
        g = al_at(plan, 4)
        l_on_t = al_at(plan, 9)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        dom_e = xa_air_v_dom_p(e, i, idom)
        sm_e = (map_put({}, g, [sym("var"), g_ee]) if al_truthy(dom_e) else None)
        insts1 = (
            xa_air_opt_subst_insts_if_changed(insts, 0, al_len(insts), sm_e)
            if al_truthy(dom_e)
            else insts
        )
        params1 = (
            xa_append_fast(xa_air_blk_params(blk), [[g_ee, "i64", None]])
            if al_num_eq(i, e)
            else xa_air_blk_params(blk)
        )
        tm1 = (None if (tm is None) else ((
            lambda ta:
                (
                    lambda eeref:
                        (
                            lambda neeref:
                                (
                                    lambda nta:
                                        xa_air_mk_term("br", nta, xa_air_term_src(tm), xa_air_term_attrs(tm))
                                )(([nth(0, ta), nth(1, ta), neeref] if al_truthy(l_on_t) else [nth(0, ta), neeref, nth(2, ta)]))
                        )([sym("blk-ref"), ename, xa_append_fast(xa_air_v_op_arg2(eeref), [[sym("var"), g]])])
                )((nth(2, ta) if al_truthy(l_on_t) else nth(1, ta)))
        )(xa_air_term_args(tm)) if al_num_eq(i, b) else (
            lambda t0:
                (
                    t0
                    if al_num_eq(i, l)
                    else xa_air_mk_term(
                        xa_air_term_op(t0),
                        xa_air_opt_su_retarget_ops(xa_air_term_args(t0), hname, huname, None),
                        xa_air_term_src(t0),
                        xa_air_term_attrs(t0)
                    )
                )
        )((xa_air_opt_subst_term(tm, sm_e) if al_truthy(dom_e) else tm))))
        nblk = xa_air_mk_blk(0, xa_air_blk_name(blk), params1, insts1, tm1, xa_air_blk_attrs(blk))
        return xa_air_opt_su_rw_blks(blocks, al_wrap((i + 1)), nb, plan, idom, hname, huname, ename, g_ee, cons(nblk, acc))

# Applies one scan-loop unroll plan `plan` to function `fn` and returns the rebuilt function.
# local
def xa_air_opt_su_apply(fn, plan, idom):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    h = al_at(plan, 0)
    b = al_at(plan, 1)
    e = al_at(plan, 3)
    hop = al_at(plan, 5)
    lim = al_at(plan, 6)
    inv_h = al_at(plan, 7)
    step = al_at(plan, 8)
    uf = al_at(plan, 11)
    hblk = al_vec_ref(blocks, h)
    bblk = al_vec_ref(blocks, b)
    eblk = al_vec_ref(blocks, e)
    hname = xa_air_blk_name(hblk)
    ename = xa_air_blk_name(eblk)
    names = xa_append_fast(map_keys(xa_air_fn_valtbl(fn)), map_keys(xa_air_fn_blkidx(fn)))
    pfx = xa_air_opt_su_fresh_pfx(0, names)
    huname = (pfx + "hdr")
    g_u = (pfx + "gu")
    c_u = (pfx + "cu")
    g_ee = (pfx + "gee")
    ulim = (lim - ((uf - 1) * step))
    h_insts = [
        xa_air_mk_inst(
            [[c_u, "b1", None]],
            hop,
            [[sym("var"), g_u], [sym("imm-i"), ulim]],
            None,
            None,
            None
        )
    ]
    s0ref = [sym("blk-ref"), (pfx + "0#b"), None]
    tref = [sym("blk-ref"), hname, [[sym("var"), g_u]]]
    h_term = xa_air_mk_term(
        "br",
        ([[sym("var"), c_u], tref, s0ref] if al_truthy(inv_h) else [[sym("var"), c_u], s0ref, tref]),
        None,
        None
    )
    hublk = xa_air_mk_blk(0, huname, [[g_u, "i64", None]], h_insts, h_term, ["loop-header"])
    lat_g = (pfx + "gn")
    latblk = xa_air_mk_blk(
        0,
        (pfx + "lat"),
        None,
        [
            xa_air_mk_inst(
                [[lat_g, "i64", None]],
                "l.add",
                [[sym("var"), g_u], [sym("imm-i"), al_wrap((uf * step))]],
                None,
                None,
                None
            )
        ],
        xa_air_mk_term("jump", [[sym("blk-ref"), huname, [[sym("var"), lat_g]]]], None, None),
        None
    )
    steps = xa_air_opt_su_build_steps(0, uf, plan, pfx, g_u, bblk, ename, None)
    orig_rw = xa_air_opt_su_rw_blks(blocks, 0, nb, plan, idom, hname, huname, ename, g_ee, None)
    return xa_air_opt_rebuild_fn(
        fn,
        xa_air_list_to_vec(xa_append_fast(orig_rw, cons(hublk, xa_append_fast(steps, [latblk]))))
    )

# Finds the first eligible counted early-exit scan loop in `blocks[i..nb)`.
# local
def xa_air_opt_su_find(i: int, nb: int, blocks, blkidx, pred_cnt, preds_m, idom):
    if (i >= nb):
        return None
    else:
        p = xa_air_opt_su_match(i, blocks, blkidx, pred_cnt, preds_m, idom)
        if (not (p is None)):
            return p
        else:
            return xa_air_opt_su_find(al_wrap((i + 1)), nb, blocks, blkidx, pred_cnt, preds_m, idom)

# True when no instruction in `blocks[b..nb)` is an abnormal control-flow op (`h.case` or `h.catch.enter`).
# local
def xa_air_opt_su_no_abn_blks_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return True
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_opt_su_no_abn_insts_p(insts, 0, al_len(insts))):
            return xa_air_opt_su_no_abn_blks_p(blocks, al_wrap((b + 1)), nb)
        else:
            return None

# Scans `insts[i..n)` rejecting `h.case` and `h.catch.enter`.
# local
def xa_air_opt_su_no_abn_insts_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(insts, i)))
        if (al_equal(op, "h.case") or al_equal(op, "h.catch.enter")):
            return None
        else:
            return xa_air_opt_su_no_abn_insts_p(insts, al_wrap((i + 1)), n)

# O(nb) zero-alloc precheck: true iff some non-entry block matches the minimal `xa-air-opt-su-match` header shape
# (1 plain `i64` param, 1 instruction, `loop-header` attr, `br` terminator). Avoids `blks-pri` on 99% of functions.
# local
def xa_air_opt_su_has_cand_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        if (pairp(ps) and
            (tail(ps) is None) and
            al_num_eq(al_len(xa_air_blk_insts(blk)), 1) and
            al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "loop-header")) and
            al_truthy((lambda ty: al_equal((ty if stringp(ty) else str(ty)), "i64"))(xa_air_v_param_type(head(ps))))):
            return True
        else:
            return xa_air_opt_su_has_cand_p(blocks, al_wrap((b + 1)), nb)

# Unrolls small counted early-exit scan loops (2x or 4x with exact tail) in AIR-L function `fn`.
def xa_air_opt_l_unroll_scan_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 5) or
        (not al_truthy(xa_air_opt_su_has_cand_p(blocks, 1, nb))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        (not al_truthy(xa_air_opt_su_no_abn_blks_p(blocks, 0, nb)))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        preds_m = nth(0, pri)
        idom = nth(2, pri)
        pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
        plan = xa_air_opt_su_find(1, nb, blocks, blkidx, pred_cnt, preds_m, idom)
        if (plan is None):
            return fn
        else:
            return xa_air_opt_su_apply(fn, plan, idom)

# Fixtures for scan-loop unrolling soundness & edge cases (name collision `g`/`ge`, 2x fallback, inverted `l.gt`, `l.alloca` reject).
# local
def xa_air_opt_su_st_src():
    return ("(air-module su_st (attrs privileged)\n" + "  (func su_name_clash ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n" + "    (block body () (= (g i64) (l.load (type i64) p iv)) (= (ge i64) (l.add g (i 1)))\n" + "      (= (z b1) (l.eq ge (i 1))) (br z lat hit))\n" + "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n" + "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func su_u2_fb ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 320))) (br c body (dn (i -1))))\n" + "    (block body () (= (q ptr) (l.ptr.add p iv)) (= (w i64) (l.load (type i64) q (i 24)))\n" + "      (= (z b1) (l.eq w (i 0))) (br z lat hit))\n" + "    (block lat () (= (iv2 i64) (l.add iv (i 40))) (jump (hdr iv2)))\n" + "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func su_inv_gt ((b i64) (init i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64) (init i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr init)))\n" + "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.gt iv (i 256))) (br c (dn (i -1)) body))\n" + "    (block body () (= (w i64) (l.load (type i64) p iv)) (= (z b1) (l.eq w (i 0))) (br z lat hit))\n" + "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n" + "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func su_alloca_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n" + "    (block body () (= (sp ptr) (l.alloca (i 8))) (= (w i64) (l.load (type i64) p iv))\n" + "      (= (pi i64) (l.ptr.to.i64 sp)) (= (o i64) (l.and w pi)) (= (z b1) (l.eq o (i 0))) (br z lat hit))\n" + "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n" + "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r))))\n")

# Unit & IR checks for scan-loop unrolling (body var `g`/`ge` hygiene, 2x fallback, inverted `l.gt`, `l.alloca` reject).
def xa_air_opt_su_selftest():
    pr = xa_air_parse_str(xa_air_opt_su_st_src())
    if al_truthy(xa_air_err_p(pr)):
        return [("su-parse: " + str(tail(pr)))]
    else:
        m0 = tail(pr)
        v0 = xa_air_verify_mod_opts(m0, True)
        lo = xa_air_opt_l_mod(m0)
        m = (None if al_truthy(xa_air_err_p(lo)) else tail(lo))
        v1 = ([None, None] if (m is None) else xa_air_verify_mod_opts(m, True))
        f_cl = (None if (m is None) else xa_air_opt_licm_st_find_fn(m, "su_name_clash"))
        f_u2 = (None if (m is None) else xa_air_opt_licm_st_find_fn(m, "su_u2_fb"))
        f_inv = (None if (m is None) else xa_air_opt_licm_st_find_fn(m, "su_inv_gt"))
        f_al = (None if (m is None) else xa_air_opt_licm_st_find_fn(m, "su_alloca_keep"))
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_licm_st_check(al_bool((not (head(v0) is None))), "su-in-verify"),
                xa_air_opt_licm_st_check(al_bool((not (head(v1) is None))), "su-out-verify"),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "su_name_clash", "l.load"), 5))
                        if al_truthy(f_cl)
                        else None
                    ),
                    "su-name-clash-u4"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "su_u2_fb", "l.load"), 3))
                        if al_truthy(f_u2)
                        else None
                    ),
                    "su-u2-fallback"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "su_inv_gt", "l.load"), 5))
                        if al_truthy(f_inv)
                        else None
                    ),
                    "su-inv-gt-u4"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "su_alloca_keep", "l.load"), 1))
                        if al_truthy(f_al)
                        else None
                    ),
                    "su-alloca-kept"
                )
            ],
            None
        )

# Signed 64-bit interval endpoints (`MIN64` and `MAX64`).
# local
def xa_air_opt_kd_min64():
    return -9223372036854775808

# local
def xa_air_opt_kd_max64():
    return 9223372036854775807

# Construct a normalized signed 64-bit interval `(lo . hi)`, or `nil` for unknown/top.
# local
def xa_air_opt_kd_mk(lo, hi):
    mn = xa_air_opt_kd_min64()
    mx = xa_air_opt_kd_max64()
    if (lo > hi):
        return None
    elif ((lo <= mn) and (hi >= mx)):
        return None
    else:
        return cons((mn if (lo < mn) else lo), (mx if (hi > mx) else hi))

# Least upper bound (union) of two intervals.
# local
def xa_air_opt_kd_join(a, b):
    if ((a is None) or (b is None)):
        return None
    else:
        return xa_air_opt_kd_mk((head(a) if (head(a) < head(b)) else head(b)), (tail(a) if (tail(a) > tail(b)) else tail(b)))

# Greatest lower bound (intersection) of two intervals (for branch refinement).
# local
def xa_air_opt_kd_meet(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    else:
        lo = (head(a) if (head(a) > head(b)) else head(b))
        hi = (tail(a) if (tail(a) < tail(b)) else tail(b))
        if (lo > hi):
            return None
        else:
            return xa_air_opt_kd_mk(lo, hi)

# True when interval `a` is contained in interval `b` (`a <= b` in the interval lattice).
# local
def xa_air_opt_kd_le_p(a, b):
    if (b is None):
        return True
    elif (a is None):
        return None
    else:
        return (al_bool((head(a) >= head(b))) and al_bool((tail(a) <= tail(b))))

# Interval of an AIR operand under `rng-m`: integer/nil immediates are point intervals, SSA vars read `rng-m`.
# local
def xa_air_opt_kd_opnd(op, rng_m):
    tag = xa_air_v_op_tag(op)
    if al_eq(tag, sym("var")):
        return rng_m.get(xa_air_v_op_arg1(op))
    elif al_eq(tag, sym("imm-i")):
        c = xa_air_v_op_arg1(op)
        if (numberp(c) and (not f64p(c))):
            w = xa_air_opt_kb_wrap(c)
            return cons(w, w)
        else:
            return None
    elif al_eq(tag, sym("imm-nil")):
        return cons(7, 7)
    else:
        return None

# Fast scan checking whether any block in `blocks[b..nb)` contains an `l.sdiv`/`l.udiv`/`l.srem`/`l.urem`.
# local
def xa_air_opt_kd_has_div_insts(insts: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        if (al_equal(op, "l.sdiv") or
            al_equal(op, "l.udiv") or
            al_equal(op, "l.srem") or
            al_equal(op, "l.urem")):
            return True
        else:
            return xa_air_opt_kd_has_div_insts(insts, al_wrap((i + 1)), n)

# local
def xa_air_opt_kd_has_div_blks(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_opt_kd_has_div_insts(insts, 0, al_len(insts))):
            return True
        else:
            return xa_air_opt_kd_has_div_blks(blocks, al_wrap((b + 1)), nb)

# Predecessor count map across all reachable blocks `rpo` (counting every `blk-ref`/`sw-arm` terminator target).
# local
def xa_air_opt_kd_pred_args(args, blkidx, pm):
    if (args is None):
        return pm
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        bref = (a if al_eq(tag, sym("blk-ref")) else (nth(2, a) if al_eq(tag, sym("sw-arm")) else None))
        s = (
            blkidx.get(xa_air_v_op_arg1(bref))
            if (pairp(bref) and al_eq(head(bref), sym("blk-ref")))
            else None
        )
        return xa_air_opt_kd_pred_args(tail(args), blkidx, (pm if (s is None) else map_put(pm, s, al_wrap(((pm.get(s) if (s in pm) else 0) + 1)))))

# local
def xa_air_opt_kd_preds(rpo, blocks, blkidx, pm):
    if (rpo is None):
        return pm
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, head(rpo)))
        return xa_air_opt_kd_preds(tail(rpo), blocks, blkidx, (pm if (term is None) else xa_air_opt_kd_pred_args(xa_air_term_args(term), blkidx, pm)))

# Apply an alist of single-predecessor branch refinements `((var . rng) ...)` onto `rng-m` (intersection).
# local
def xa_air_opt_kd_apply_refs(refs, rng_m):
    if (refs is None):
        return rng_m
    else:
        e = head(refs)
        v = head(e)
        nr = xa_air_opt_kd_meet(rng_m.get(v), tail(e))
        return xa_air_opt_kd_apply_refs(tail(refs), (rng_m if (nr is None) else map_put(rng_m, v, nr)))

# Binary arithmetic/bitwise/shift interval transfer function for `xa-air-opt-kd-xfer`.
# local
def xa_air_opt_kd_binop(opstr, o0, o1, rng_m):
    ra = xa_air_opt_kd_opnd(o0, rng_m)
    rb = xa_air_opt_kd_opnd(o1, rng_m)
    ca = (head(ra) if (pairp(ra) and al_num_eq(head(ra), tail(ra))) else None)
    cb = (head(rb) if (pairp(rb) and al_num_eq(head(rb), tail(rb))) else None)
    mn = xa_air_opt_kd_min64()
    mx = xa_air_opt_kd_max64()
    if (al_equal(opstr, "l.add") or al_equal(opstr, "l.sub")):
        if ((ra is None) or (rb is None)):
            return None
        else:
            sub_p = al_equal(opstr, "l.sub")
            lo = ((head(ra) - tail(rb)) if al_truthy(sub_p) else (head(ra) + head(rb)))
            hi = ((tail(ra) - head(rb)) if al_truthy(sub_p) else (tail(ra) + tail(rb)))
            if ((lo >= mn) and (hi <= mx)):
                return xa_air_opt_kd_mk(lo, hi)
            else:
                return None
    elif al_equal(opstr, "l.mul"):
        if ((ra is None) or (rb is None)):
            return None
        else:
            p1 = (head(ra) * head(rb))
            p2 = (head(ra) * tail(rb))
            p3 = (tail(ra) * head(rb))
            p4 = (tail(ra) * tail(rb))
            lo = (((p1 if (p1 < p4) else p4) if (p1 < p3) else (p3 if (p3 < p4) else p4)) if (p1 < p2) else ((p2 if (p2 < p4) else p4) if (p2 < p3) else (p3 if (p3 < p4) else p4)))
            hi = (((p1 if (p1 > p4) else p4) if (p1 > p3) else (p3 if (p3 > p4) else p4)) if (p1 > p2) else ((p2 if (p2 > p4) else p4) if (p2 > p3) else (p3 if (p3 > p4) else p4)))
            if ((lo >= mn) and (hi <= mx)):
                return xa_air_opt_kd_mk(lo, hi)
            else:
                return None
    elif al_equal(opstr, "l.and"):
        if ((not (cb is None)) and (cb >= 0)):
            return xa_air_opt_kd_mk(0, (tail(ra) if (pairp(ra) and (head(ra) >= 0) and (tail(ra) < cb)) else cb))
        elif ((not (ca is None)) and (ca >= 0)):
            return xa_air_opt_kd_mk(0, (tail(rb) if (pairp(rb) and (head(rb) >= 0) and (tail(rb) < ca)) else ca))
        elif ((not (cb is None)) and (cb < 0) and pairp(ra) and (head(ra) >= 0)):
            lo = (head(ra) - (-1 - cb))
            return xa_air_opt_kd_mk((0 if (lo < 0) else lo), tail(ra))
        elif ((not (ca is None)) and (ca < 0) and pairp(rb) and (head(rb) >= 0)):
            lo = (head(rb) - (-1 - ca))
            return xa_air_opt_kd_mk((0 if (lo < 0) else lo), tail(rb))
        elif (pairp(ra) and pairp(rb) and (head(ra) >= 0) and (head(rb) >= 0)):
            return xa_air_opt_kd_mk(0, (tail(ra) if (tail(ra) < tail(rb)) else tail(rb)))
        else:
            return None
    elif (al_equal(opstr, "l.shl") and (not (cb is None)) and pairp(ra)):
        k = xa_air_opt_kb_shcount(cb)
        p = xa_air_opt_kb_pow2(k)
        lo = (head(ra) * p)
        hi = (tail(ra) * p)
        if ((lo >= mn) and (hi <= mx)):
            return xa_air_opt_kd_mk(lo, hi)
        else:
            return None
    elif (al_equal(opstr, "l.sar") and (not (cb is None))):
        k = xa_air_opt_kb_shcount(cb)
        la = (mn if (ra is None) else head(ra))
        ha = (mx if (ra is None) else tail(ra))
        return xa_air_opt_kd_mk(xa_air_opt_kb_sar(la, k), xa_air_opt_kb_sar(ha, k))
    elif (al_equal(opstr, "l.shr") and (not (cb is None))):
        k = xa_air_opt_kb_shcount(cb)
        if al_num_eq(k, 0):
            return ra
        elif (pairp(ra) and (head(ra) >= 0)):
            return xa_air_opt_kd_mk(xa_air_opt_kb_shr(head(ra), k), xa_air_opt_kb_shr(tail(ra), k))
        else:
            return xa_air_opt_kd_mk(0, xa_air_opt_kb_shr(-1, k))
    elif ((al_equal(opstr, "l.or") or al_equal(opstr, "l.xor")) and
        pairp(ra) and
        pairp(rb) and
        (head(ra) >= 0) and
        (head(rb) >= 0)):
        hm = (tail(ra) if (tail(ra) > tail(rb)) else tail(rb))
        cv = xa_air_opt_kb_cover(hm)
        if (cv <= mx):
            return xa_air_opt_kd_mk(((head(ra) if (head(ra) > head(rb)) else head(rb)) if al_equal(opstr, "l.or") else 0), cv)
        else:
            return None
    else:
        return None

# Static truth ('true, 'false, or nil) of signed comparison `ra op rb`.
# local
def xa_air_opt_kd_cmp_eval(opstr, ra, rb):
    if ((ra is None) or (rb is None)):
        return None
    else:
        la = head(ra)
        ha = tail(ra)
        lb = head(rb)
        hb = tail(rb)
        if al_equal(opstr, "l.lt"):
            if (ha < lb):
                return sym("true")
            elif (la >= hb):
                return sym("false")
            else:
                return None
        elif al_equal(opstr, "l.le"):
            if (ha <= lb):
                return sym("true")
            elif (la > hb):
                return sym("false")
            else:
                return None
        elif al_equal(opstr, "l.gt"):
            if (la > hb):
                return sym("true")
            elif (ha <= lb):
                return sym("false")
            else:
                return None
        elif al_equal(opstr, "l.ge"):
            if (la >= hb):
                return sym("true")
            elif (ha < lb):
                return sym("false")
            else:
                return None
        elif al_equal(opstr, "l.eq"):
            if (al_num_eq(la, ha) and al_num_eq(lb, hb) and al_num_eq(la, lb)):
                return sym("true")
            elif ((ha < lb) or (hb < la)):
                return sym("false")
            else:
                return None
        elif al_equal(opstr, "l.ne"):
            if ((ha < lb) or (hb < la)):
                return sym("true")
            elif (al_num_eq(la, ha) and al_num_eq(lb, hb) and al_num_eq(la, lb)):
                return sym("false")
            else:
                return None
        else:
            return None

# Flip a comparison opcode when swapping operands (`k op v` -> `v flip(op) k`).
# local
def xa_air_opt_kd_flip_cmp(opstr):
    if al_equal(opstr, "l.lt"):
        return "l.gt"
    elif al_equal(opstr, "l.le"):
        return "l.ge"
    elif al_equal(opstr, "l.gt"):
        return "l.lt"
    elif al_equal(opstr, "l.ge"):
        return "l.le"
    else:
        return opstr

# Compute `(true-rng . false-rng)` bounds on variable `v` implied by `v op k`.
# local
def xa_air_opt_kd_cmp_bounds(opstr, k):
    mn = xa_air_opt_kd_min64()
    mx = xa_air_opt_kd_max64()
    if al_equal(opstr, "l.lt"):
        return cons((xa_air_opt_kd_mk(mn, (k - 1)) if (k > mn) else None), xa_air_opt_kd_mk(k, mx))
    elif al_equal(opstr, "l.le"):
        return cons(xa_air_opt_kd_mk(mn, k), (xa_air_opt_kd_mk((k + 1), mx) if (k < mx) else None))
    elif al_equal(opstr, "l.gt"):
        return cons((xa_air_opt_kd_mk((k + 1), mx) if (k < mx) else None), xa_air_opt_kd_mk(mn, k))
    elif al_equal(opstr, "l.ge"):
        return cons(xa_air_opt_kd_mk(k, mx), (xa_air_opt_kd_mk(mn, (k - 1)) if (k > mn) else None))
    elif al_equal(opstr, "l.eq"):
        return cons(cons(k, k), None)
    elif al_equal(opstr, "l.ne"):
        return cons(None, cons(k, k))
    else:
        return cons(None, None)

# Check whether `(l.sub a p)` is the exact non-negative remainder `a - trunc(a / b) * b` with `a >= 0, b >= 1`.
# local
def xa_air_opt_kd_rem_rng(a, p, mul_m, div_m):
    if (not al_eq(xa_air_v_op_tag(p), sym("var"))):
        return None
    else:
        mp = mul_m.get(xa_air_v_op_arg1(p))
        if (mp is None):
            return None
        else:
            x = head(mp)
            y = tail(mp)
            dx = (div_m.get(xa_air_v_op_arg1(x)) if al_eq(xa_air_v_op_tag(x), sym("var")) else None)
            dy = (
                div_m.get(xa_air_v_op_arg1(y))
                if ((dx is None) and al_eq(xa_air_v_op_tag(y), sym("var")))
                else None
            )
            de = (dx if (not (dx is None)) else dy)
            bop = (y if (not (dx is None)) else x)
            if ((not (de is None)) and al_equal(a, nth(0, de)) and al_equal(bop, nth(1, de))):
                return xa_air_opt_kd_mk(0, (nth(2, de) - 1))
            else:
                return None

# True when the FIRST matching `key` entry in `attrs` enables boolean flag `key` (exact first-entry
# lookup matching backend `xa-be-{x64,a64}-attr-flag-p` so `(attr tag0 nil) (attr tag0 t)` returns nil).
def xa_air_opt_kd_attr_true_p(attrs, key):
    if (not pairp(attrs)):
        return None
    else:
        a = head(attrs)
        if (pairp(a) and al_equal(str(head(a)), key)):
            return (pairp(tail(a)) and al_bool((not (head(tail(a)) is None))))
        elif ((not pairp(a)) and al_equal(str(a), key)):
            return True
        else:
            return xa_air_opt_kd_attr_true_p(tail(attrs), key)

# Step one instruction in block `b`, updating state vec:
#   0: rng-m (global def ranges)  1: loc-rng (with block refs)  2: fold-m  3: cmp-m
#   4: vbits-m (word -> alias vars: l.val.bits src & l.fix.word tag0 dsts)  5: div-m  6: mul-m  7: div-rw-m
# local
def xa_air_opt_kd_add_alias(m, k, v):
    return map_put(m, k, cons(v, m.get(k)))

# local
def xa_air_opt_kd_add_ref_aliases(as_, r, acc):
    if (as_ is None):
        return acc
    else:
        return xa_air_opt_kd_add_ref_aliases(tail(as_), r, cons(cons(head(as_), r), acc))

# local
def xa_air_opt_kd_step_inst(ins, valtbl, st):
    dsts = xa_air_inst_dsts(ins)
    dn = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
    dty = ("" if (dn is None) else str(xa_air_v_dst_type(head(dsts))))
    opstr = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    rng_m = st[0]
    loc_rng = st[1]
    fold_m = st[2]
    cmp_m = st[3]
    vbits_m = st[4]
    div_m = st[5]
    mul_m = st[6]
    div_rw_m = st[7]
    if (dn is None):
        return st
    elif (al_equal(dty, "b1") and
        pairp(args) and
        pairp(tail(args)) and
        (al_equal(opstr, "l.lt") or
            al_equal(opstr, "l.le") or
            al_equal(opstr, "l.gt") or
            al_equal(opstr, "l.ge") or
            al_equal(opstr, "l.eq") or
            al_equal(opstr, "l.ne")) and
        al_truthy((
            lambda t0, t1:
                ((al_equal(t0, "i64") or al_equal(t0, "val")) and (al_equal(t1, "i64") or al_equal(t1, "val")))
        )(str(xa_air_v_op_type(nth(0, args), valtbl)), str(xa_air_v_op_type(nth(1, args), valtbl))))):
        a0 = nth(0, args)
        a1 = nth(1, args)
        ra = xa_air_opt_kd_opnd(a0, loc_rng)
        rb = xa_air_opt_kd_opnd(a1, loc_rng)
        tv = xa_air_opt_kd_cmp_eval(opstr, ra, rb)
        nf = (fold_m if (tv is None) else map_put(fold_m, dn, tv))
        nc = map_put(cmp_m, dn, [opstr, a0, a1])
        return [rng_m, loc_rng, nf, nc, vbits_m, div_m, mul_m, div_rw_m]
    elif (al_equal(dty, "i64") and
        (al_equal(opstr, "l.sdiv") or al_equal(opstr, "l.udiv")) and
        pairp(args) and
        pairp(tail(args)) and
        al_equal(str(xa_air_v_op_type(nth(0, args), valtbl)), "i64")):
        a0 = nth(0, args)
        a1 = nth(1, args)
        ra = xa_air_opt_kd_opnd(a0, loc_rng)
        rb = xa_air_opt_kd_opnd(a1, loc_rng)
        if (pairp(ra) and pairp(rb) and (head(ra) >= 0) and (head(rb) >= 1)):
            qr = xa_air_opt_kd_mk(al_div(head(ra), tail(rb)), al_div(tail(ra), head(rb)))
            u32_p = (al_bool((tail(ra) <= 4294967295)) and al_bool((tail(rb) <= 4294967295)))
            nr0 = (rng_m if (qr is None) else map_put(rng_m, dn, qr))
            nr1 = (loc_rng if (qr is None) else map_put(loc_rng, dn, qr))
            return [
                nr0,
                nr1,
                fold_m,
                cmp_m,
                vbits_m,
                map_put(div_m, dn, [a0, a1, tail(rb)]),
                mul_m,
                map_put(div_rw_m, dn, xa_air_opt_kd_drw(opstr, u32_p, ra, rb, dn, valtbl))
            ]
        else:
            return st
    elif (al_equal(dty, "i64") and
        (al_equal(opstr, "l.srem") or al_equal(opstr, "l.urem")) and
        pairp(args) and
        pairp(tail(args)) and
        al_equal(str(xa_air_v_op_type(nth(0, args), valtbl)), "i64")):
        return xa_air_opt_kd_rem_st(
            st,
            dn,
            opstr,
            xa_air_opt_kd_opnd(nth(0, args), loc_rng),
            xa_air_opt_kd_opnd(nth(1, args), loc_rng),
            valtbl
        )
    elif (al_equal(dty, "i64") or al_equal(dty, "val")):
        rem_r = (
            xa_air_opt_kd_rem_rng(nth(0, args), nth(1, args), mul_m, div_m)
            if (al_equal(opstr, "l.sub") and pairp(args) and pairp(tail(args)))
            else None
        )
        rv = (rem_r if (not (rem_r is None)) else (xa_air_opt_kd_binop(opstr, nth(0, args), nth(1, args), loc_rng) if (pairp(args) and pairp(tail(args)) and al_truthy(xa_air_opt_l_bin_op_p(opstr))) else (xa_air_opt_kd_opnd(head(args), loc_rng) if (al_equal(opstr, "l.val.bits") or al_equal(opstr, "h.refine")) else ((
            lambda r0:
                (None if (r0 is None) else (r0 if al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")) else ((lambda lo: xa_air_opt_kd_mk((0 if (lo < 0) else lo), tail(r0)))((head(r0) - 7)) if (head(r0) >= 0) else None)))
        )(xa_air_opt_kd_opnd(head(args), loc_rng)) if al_equal(opstr, "l.fix.word") else ((lambda w: cons(w, w))((8 * xa_air_v_op_arg1(head(args)))) if (al_equal(opstr, "h.const") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) and
            al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args))))) else ((
            lambda w:
                (xa_air_opt_kd_mk(0, (xa_air_opt_kb_pow2(w) - 1)) if (w > 0) else None)
        )(xa_air_opt_kb_width(xa_air_v_op_type(nth(1, args), valtbl))) if (al_equal(opstr, "l.zext") and pairp(args) and pairp(tail(args))) else ((
            lambda cv:
                (xa_air_opt_kd_opnd(nth(1, args), loc_rng) if al_eq(cv, sym("true")) else (xa_air_opt_kd_opnd(nth(2, args), loc_rng) if al_eq(cv, sym("false")) else xa_air_opt_kd_join(xa_air_opt_kd_opnd(nth(1, args), loc_rng), xa_air_opt_kd_opnd(nth(2, args), loc_rng))))
        )((
                fold_m.get(xa_air_v_op_arg1(head(args)))
                if al_eq(xa_air_v_op_tag(head(args)), sym("var"))
                else None
            )) if (al_equal(opstr, "l.select") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))) else None)))))))
        nvb = (xa_air_opt_kd_add_alias(vbits_m, dn, xa_air_v_op_arg1(head(args))) if (al_equal(opstr, "l.val.bits") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else (xa_air_opt_kd_add_alias(vbits_m, xa_air_v_op_arg1(head(args)), dn) if (al_equal(opstr, "l.fix.word") and
            al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else vbits_m))
        nmul = (
            map_put(mul_m, dn, cons(nth(0, args), nth(1, args)))
            if (al_equal(opstr, "l.mul") and
                pairp(args) and
                pairp(tail(args)) and
                ((al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and (xa_air_v_op_arg1(nth(0, args)) in div_m)) or
                    (al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and (xa_air_v_op_arg1(nth(1, args)) in div_m))))
            else mul_m
        )
        nr0 = (rng_m if (rv is None) else map_put(rng_m, dn, rv))
        nr1 = (loc_rng if (rv is None) else map_put(loc_rng, dn, rv))
        return [nr0, nr1, fold_m, cmp_m, nvb, div_m, nmul, div_rw_m]
    else:
        return st

# Walk all instructions of one block.
# local
def xa_air_opt_kd_insts(insts: list[Any], i: int, n: int, valtbl, st):
    if (i >= n):
        return st
    else:
        return xa_air_opt_kd_insts(insts, al_wrap((i + 1)), n, valtbl, xa_air_opt_kd_step_inst(al_vec_ref(insts, i), valtbl, st))

# Evaluate edge argument intervals under `loc-rng` (returns list of intervals, or `'top` if all nil).
# local
def xa_air_opt_kd_arg_rngs(args, loc_rng, acc, any):
    if (args is None):
        if al_truthy(any):
            return reverse(acc)
        else:
            return sym("top")
    else:
        r = xa_air_opt_kd_opnd(head(args), loc_rng)
        return xa_air_opt_kd_arg_rngs(tail(args), loc_rng, cons(r, acc), (any if al_truthy(any) else al_bool((not (r is None)))))

# Record one outgoing edge `bref` from block at RPO rank `r` into `pend-m` (forward) or `bpend-m` (back),
# and propagate single-predecessor branch refinements `srefs` into `ref-m`. Returns `(pend-m bpend-m ref-m)`.
# local
def xa_air_opt_kd_record_edge(bref, r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, srefs, pend_m, bpend_m, ref_m):
    s = (
        blkidx.get(xa_air_v_op_arg1(bref))
        if (pairp(bref) and al_eq(head(bref), sym("blk-ref")))
        else None
    )
    if (s is None):
        return [pend_m, bpend_m, ref_m]
    else:
        rs = xa_air_opt_rn_get(rn, s)
        args = xa_air_v_op_arg2(bref)
        evs = (None if (args is None) else xa_air_opt_kd_arg_rngs(args, loc_rng, None, None))
        if ((rs is None) or (rs <= r)):
            return [pend_m, map_put(bpend_m, s, cons(evs, bpend_m.get(s))), ref_m]
        else:
            sblk = al_vec_ref(blocks, s)
            can_ref = (
                al_bool(al_num_eq((pred_m.get(s) if (s in pred_m) else 0), 1)) and
                (
                    al_bool((not (s in back_m))) and
                    (
                        al_bool((not (s in spec_m))) and
                        al_bool((not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(sblk), "handler"))))
                    )
                )
            )
            nref = (map_put(ref_m, s, srefs) if (al_truthy(can_ref) and (not (srefs is None))) else ref_m)
            return [map_put(pend_m, s, cons(evs, pend_m.get(s))), bpend_m, nref]

# Compute `(t-refs . f-refs)` from branch condition `c` under `cmp-m`, `vbits-m`, and `loc-rng`.
# Single orientation choice ensures `(v, k, nop)` never mixes operands when both sides have point ranges.
# local
def xa_air_opt_kd_br_refs(c, cmp_m, vbits_m, loc_rng, cur_refs):
    ce = (cmp_m.get(xa_air_v_op_arg1(c)) if al_eq(xa_air_v_op_tag(c), sym("var")) else None)
    if (ce is None):
        return cons(cur_refs, cur_refs)
    else:
        op = nth(0, ce)
        a0 = nth(1, ce)
        a1 = nth(2, ce)
        r0 = xa_air_opt_kd_opnd(a0, loc_rng)
        r1 = xa_air_opt_kd_opnd(a1, loc_rng)
        c0 = (head(r0) if (pairp(r0) and al_num_eq(head(r0), tail(r0))) else None)
        c1 = (head(r1) if (pairp(r1) and al_num_eq(head(r1), tail(r1))) else None)
        orient = ([xa_air_v_op_arg1(a0), c1, op] if (al_eq(xa_air_v_op_tag(a0), sym("var")) and (not (c1 is None))) else ([xa_air_v_op_arg1(a1), c0, xa_air_opt_kd_flip_cmp(op)] if (al_eq(xa_air_v_op_tag(a1), sym("var")) and (not (c0 is None))) else None))
        if (orient is None):
            return cons(cur_refs, cur_refs)
        else:
            v = nth(0, orient)
            k = nth(1, orient)
            nop = nth(2, orient)
            bs = xa_air_opt_kd_cmp_bounds(nop, k)
            tr = head(bs)
            fr = tail(bs)
            vb = vbits_m.get(v)
            trs0 = (cur_refs if (tr is None) else cons(cons(v, tr), cur_refs))
            trs = (
                xa_air_opt_kd_add_ref_aliases(vb, tr, trs0)
                if ((not (tr is None)) and (not (vb is None)))
                else trs0
            )
            frs0 = (cur_refs if (fr is None) else cons(cons(v, fr), cur_refs))
            frs = (
                xa_air_opt_kd_add_ref_aliases(vb, fr, frs0)
                if ((not (fr is None)) and (not (vb is None)))
                else frs0
            )
            return cons(trs, frs)

# Record all live outgoing edges of `term`.
# local
def xa_air_opt_kd_edges_all(args, r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m):
    if (args is None):
        return [pend_m, bpend_m, ref_m]
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        bref = (a if al_eq(tag, sym("blk-ref")) else (nth(2, a) if al_eq(tag, sym("sw-arm")) else None))
        er = (
            [pend_m, bpend_m, ref_m]
            if (bref is None)
            else xa_air_opt_kd_record_edge(bref, r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m)
        )
        return xa_air_opt_kd_edges_all(tail(args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, nth(0, er), nth(1, er), nth(2, er))

# local
def xa_air_opt_kd_edges(term, r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, fold_m, cmp_m, vbits_m, cur_refs, pend_m, bpend_m, ref_m):
    if (term is None):
        return [pend_m, bpend_m, ref_m]
    else:
        op = str(xa_air_term_op(term))
        args = xa_air_term_args(term)
        if (al_equal(op, "br") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
            cv = (
                fold_m.get(xa_air_v_op_arg1(head(args)))
                if al_eq(xa_air_v_op_tag(head(args)), sym("var"))
                else None
            )
            if al_eq(cv, sym("true")):
                return xa_air_opt_kd_record_edge(nth(1, args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m)
            elif al_eq(cv, sym("false")):
                return xa_air_opt_kd_record_edge(nth(2, args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m)
            else:
                brs = xa_air_opt_kd_br_refs(head(args), cmp_m, vbits_m, loc_rng, cur_refs)
                tloc = xa_air_opt_kd_apply_refs(head(brs), loc_rng)
                floc = xa_air_opt_kd_apply_refs(tail(brs), loc_rng)
                e1 = xa_air_opt_kd_record_edge(nth(1, args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, tloc, head(brs), pend_m, bpend_m, ref_m)
                return xa_air_opt_kd_record_edge(nth(2, args), r, rn, blkidx, pred_m, back_m, spec_m, blocks, floc, tail(brs), nth(0, e1), nth(1, e1), nth(2, e1))
        else:
            return xa_air_opt_kd_edges_all(args, r, rn, blkidx, pred_m, back_m, spec_m, blocks, loc_rng, cur_refs, pend_m, bpend_m, ref_m)

# Join incoming edge argument tuples `edges` into one list of intervals per block parameter.
# local
def xa_air_opt_kd_join_col(edges, acc):
    if (edges is None):
        return acc
    elif (acc is None):
        return None
    else:
        return xa_air_opt_kd_join_col(tail(edges), xa_air_opt_kd_join(acc, head(head(edges))))

# local
def xa_air_opt_kd_join_edges(params, edges, acc):
    if (params is None):
        return reverse(acc)
    else:
        j = (None if (edges is None) else xa_air_opt_kd_join_col(tail(edges), head(head(edges))))
        return xa_air_opt_kd_join_edges(tail(params), (None if (edges is None) else xa_air_opt_kb_tails(edges, None)), cons(j, acc))

# Bind a list of parameter intervals `pvals` into `rng-m`.
# local
def xa_air_opt_kd_bind_params(params, pvals, rng_m):
    if ((params is None) or (pvals is None)):
        return rng_m
    else:
        v = head(pvals)
        return xa_air_opt_kd_bind_params(tail(params), tail(pvals), (rng_m if (v is None) else map_put(rng_m, xa_air_v_param_name(head(params)), v)))

# Single RPO walk for `xa-air-opt-kd-fn`; returns `(rng-m fold-m div-rw-m live-m seen-hdr-m bpend-m pend-m)`.
# local
def xa_air_opt_kd_walk(rpo, blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, hdr_in_m, st, pend_m, bpend_m, ref_m, live_m, seen_hdr_m):
    if (rpo is None):
        return [st[0], st[2], st[7], live_m, seen_hdr_m, bpend_m, pend_m]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        edges = pend_m.get(b)
        seeded0 = (al_bool(al_num_eq(b, 0)) and al_bool((0 in hdr_in_m)))
        special = (
            True
            if (al_num_eq(b, 0) and (not al_truthy(seeded0)))
            else (True if (b in spec_m) else xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))
        )
        is_hdr = (al_bool((not al_truthy(special))) and al_bool((b in back_m)))
        if ((not al_truthy(special)) and
            (not al_truthy(seeded0)) and
            (edges is None) and
            (not al_truthy(is_hdr))):
            return xa_air_opt_kd_walk(tail(rpo), blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, hdr_in_m, st, pend_m, bpend_m, ref_m, live_m, seen_hdr_m)
        else:
            params = xa_air_blk_params(blk)
            pvals = (None if (params is None) else (None if al_truthy(special) else (hdr_in_m.get(b) if ((al_truthy(is_hdr) or al_truthy(seeded0)) and (b in hdr_in_m)) else (None if ((edges is None) or al_truthy(xa_air_opt_kb_any_top_p(edges))) else xa_air_opt_kd_join_edges(params, edges, None)))))
            nseen = (map_put(seen_hdr_m, b, pvals) if al_truthy(is_hdr) else seen_hdr_m)
            rng1 = xa_air_opt_kd_bind_params(params, pvals, st[0])
            cur_refs = ref_m.get(b)
            loc1 = xa_air_opt_kd_apply_refs(cur_refs, rng1)
            st0 = [rng1, loc1, st[2], st[3], st[4], st[5], st[6], st[7]]
            insts = xa_air_blk_insts(blk)
            st1 = xa_air_opt_kd_insts(insts, 0, al_len(insts), valtbl, st0)
            er = xa_air_opt_kd_edges(xa_air_blk_term(blk), xa_air_opt_rn_get(rn, b), rn, blkidx, pred_m, back_m, spec_m, blocks, st1[1], st1[2], st1[3], st1[4], cur_refs, pend_m, bpend_m, ref_m)
            return xa_air_opt_kd_walk(tail(rpo), blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, hdr_in_m, st1, nth(0, er), nth(1, er), nth(2, er), map_put(live_m, b, True), nseen)

# Widen one header parameter from `old` to `joined` at pass `step` (1..3: exact join so multi-mode FSMs wake up,
# 4..5: widen moving ends keeping >=0, 6+: top).
# local
def xa_air_opt_kd_widen_one(old, j, step: int):
    if al_truthy(xa_air_opt_kd_le_p(j, old)):
        return old
    elif ((j is None) or (step >= 6)):
        return None
    elif ((old is None) or (step <= 3)):
        return j
    else:
        nlo = (head(old) if (head(j) >= head(old)) else (0 if (head(j) >= 0) else xa_air_opt_kd_min64()))
        nhi = (tail(old) if (tail(j) <= tail(old)) else xa_air_opt_kd_max64())
        return xa_air_opt_kd_mk(nlo, nhi)

# Check whether all parameters of one header converged (`joined <= seed`), building widened tuple if not.
# local
def xa_air_opt_kd_check_hdr_ps(params, seed, bvals, step: int, acc, ok):
    if (params is None):
        return cons(ok, reverse(acc))
    else:
        s0 = (head(seed) if pairp(seed) else None)
        j0 = (xa_air_opt_kd_join(s0, head(bvals)) if pairp(bvals) else s0)
        ok1 = (xa_air_opt_kd_le_p(j0, s0) if al_truthy(ok) else None)
        w = xa_air_opt_kd_widen_one(s0, j0, step)
        return xa_air_opt_kd_check_hdr_ps(tail(params), (tail(seed) if pairp(seed) else None), (tail(bvals) if pairp(bvals) else None), step, cons(w, acc), ok1)

# Verify all loop headers in `hdrs` against ALL incoming edges (forward `pend-m`, back `bpend-m`, and
# entry seed `entry-seed` when `h == 0`); returns `(all-ok . next-hdr-m)`.
# local
def xa_air_opt_kd_check_hdrs(hdrs, blocks, seen_hdr_m, bpend_m, pend_m, entry_seed, step: int, next_m, ok):
    if (hdrs is None):
        return cons(ok, next_m)
    else:
        h = head(hdrs)
        blk = al_vec_ref(blocks, h)
        params = xa_air_blk_params(blk)
        fedges = pend_m.get(h)
        bedges = bpend_m.get(h)
        all0 = xa_append_fast(fedges, bedges)
        all_edges = (cons(entry_seed, all0) if (al_num_eq(h, 0) and (not (entry_seed is None))) else all0)
        if ((params is None) or (all_edges is None)):
            return xa_air_opt_kd_check_hdrs(tail(hdrs), blocks, seen_hdr_m, bpend_m, pend_m, entry_seed, step, next_m, ok)
        elif al_truthy(xa_air_opt_kb_any_top_p(all_edges)):
            seed = seen_hdr_m.get(h)
            all_top = xa_air_opt_kd_all_nil_p(seed)
            zeros = xa_air_opt_kd_nils(params, None)
            return xa_air_opt_kd_check_hdrs(tail(hdrs), blocks, seen_hdr_m, bpend_m, pend_m, entry_seed, step, map_put(next_m, h, zeros), (all_top if al_truthy(ok) else None))
        else:
            seed = seen_hdr_m.get(h)
            aj = xa_air_opt_kd_join_edges(params, all_edges, None)
            cr = xa_air_opt_kd_check_hdr_ps(params, seed, aj, step, None, True)
            return xa_air_opt_kd_check_hdrs(tail(hdrs), blocks, seen_hdr_m, bpend_m, pend_m, entry_seed, step, map_put(next_m, h, tail(cr)), (head(cr) if al_truthy(ok) else None))

# local
def xa_air_opt_kd_all_nil_p(xs):
    if (xs is None):
        return True
    elif (not (head(xs) is None)):
        return None
    else:
        return xa_air_opt_kd_all_nil_p(tail(xs))

# local
def xa_air_opt_kd_nils(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_opt_kd_nils(tail(xs), cons(None, acc))

# Bounded fixed-point driver (up to 9 walks; returns nil conservatively if any header does not reach a
# verified post-fixed-point across all forward, back, and entry-seed edges).
# local
def xa_air_opt_kd_fp(rpo, blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, entry_seed, hdr_in_m, step: int):
    st0 = [{}, {}, {}, {}, {}, {}, {}, {}]
    wr = xa_air_opt_kd_walk(rpo, blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, hdr_in_m, st0, {}, {}, {}, {}, {})
    if al_num_eq(al_len(back_m), 0):
        return wr
    else:
        init_m = ({} if (entry_seed is None) else map_put({}, 0, entry_seed))
        cr = xa_air_opt_kd_check_hdrs(map_keys(back_m), blocks, nth(4, wr), nth(5, wr), nth(6, wr), entry_seed, step, init_m, True)
        if al_truthy(head(cr)):
            return wr
        elif (step >= 9):
            return None
        else:
            return xa_air_opt_kd_fp(rpo, blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, entry_seed, tail(cr), al_wrap((step + 1)))

# Rewrite instructions of one live block from verified `xa-air-opt-kd-fp` output.
# local
def xa_air_opt_kd_rw_insts(insts: list[Any], i: int, n: int, rng_m, fold_m, div_rw_m, acc, chg):
    if (i >= n):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        opstr = str(xa_air_inst_op(ins))
        tv = (None if (dn is None) else fold_m.get(dn))
        drw = (None if (dn is None) else div_rw_m.get(dn))
        rv = (None if (dn is None) else rng_m.get(dn))
        nins = (None if (dn is None) else (xa_air_opt_l_b1_fold_inst(
            dsts,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins),
            al_eq(tv, sym("true"))
        ) if (not (tv is None)) else (xa_air_opt_kd_div_rw(ins, opstr, drw) if (not (drw is None)) else (xa_air_mk_inst(
            dsts,
            "l.add",
            [[sym("imm-i"), head(rv)], [sym("imm-i"), 0]],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            None
        ) if (al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
            pairp(rv) and
            al_num_eq(head(rv), tail(rv)) and
            al_truthy(xa_air_l_fixnum_fits(head(rv))) and
            (al_truthy(xa_air_opt_kb_int_op_p(opstr)) or al_equal(opstr, "l.val.bits")) and
            (not al_truthy(xa_air_opt_kb_const_form_p(ins, head(rv))))) else None))))
        return xa_air_opt_kd_rw_insts(insts, al_wrap((i + 1)), n, rng_m, fold_m, div_rw_m, (xa_append_fast(nins, acc) if pairp(nins) else cons((ins if (nins is None) else nins), acc)), (chg if al_truthy(chg) else al_bool((not (nins is None)))))

# local
def xa_air_opt_kd_rw_blks(rpo, blocks, live_m, rng_m, fold_m, div_rw_m, blks_m, folded):
    if (rpo is None):
        return cons(blks_m, folded)
    else:
        b = head(rpo)
        if (not (b in live_m)):
            return xa_air_opt_kd_rw_blks(tail(rpo), blocks, live_m, rng_m, fold_m, div_rw_m, blks_m, folded)
        else:
            blk = al_vec_ref(blocks, b)
            insts = xa_air_blk_insts(blk)
            ni = xa_air_opt_kd_rw_insts(insts, 0, al_len(insts), rng_m, fold_m, div_rw_m, None, None)
            term = xa_air_blk_term(blk)
            nterm = xa_air_opt_cfold_term(term, fold_m)
            tchg = al_bool((not al_eq(nterm, term)))
            return xa_air_opt_kd_rw_blks(tail(rpo), blocks, live_m, rng_m, fold_m, div_rw_m, (
                blks_m
                if ((ni is None) and (not al_truthy(tchg)))
                else map_put(blks_m, b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    (insts if (ni is None) else ni),
                    nterm,
                    xa_air_blk_attrs(blk)
                ))
            ), (folded if al_truthy(folded) else tchg))

# Public entry: range-aware division narrowing + floor-div sign-adjust folding + branch-refined constant folding.
# Optional `entry-seed` (list of initial parameter intervals for verified non-escaping `mod-local` functions) seeds block 0.
def xa_air_opt_kd_fn_seeded(fn, entry_seed):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if (al_num_eq(nb, 0) or
        ((not al_truthy(xa_air_opt_kd_has_div_blks(blocks, 0, nb))) and
            ((entry_seed is None) or (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or (nb > 128)))):
        return fn
    else:
        valtbl = xa_air_fn_valtbl(fn)
        blkidx = xa_air_fn_blkidx(fn)
        has_hnd = xa_air_opt_has_handler_p(blocks, 0, nb)
        rr = xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd)
        rpo = head(rr)
        rn = tail(rr)
        back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, {})
        spec_m = xa_air_opt_kb_spec_scan(rpo, blocks, blkidx, {})
        pred_m = xa_air_opt_kd_preds(rpo, blocks, blkidx, {})
        hdr0 = ({} if (entry_seed is None) else map_put({}, 0, entry_seed))
        wr = xa_air_opt_kd_fp(rpo, blocks, blkidx, rn, valtbl, pred_m, back_m, spec_m, entry_seed, hdr0, 1)
        if ((wr is None) or
            ((entry_seed is None) and al_num_eq(al_len(nth(1, wr)), 0) and al_num_eq(al_len(nth(2, wr)), 0))):
            return fn
        else:
            rw = xa_air_opt_kd_rw_blks(rpo, blocks, nth(3, wr), nth(0, wr), nth(1, wr), nth(2, wr), {}, None)
            if al_num_eq(al_len(head(rw)), 0):
                return fn
            elif al_truthy(tail(rw)):
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn_bi(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, head(rw), None), blkidx))
            else:
                return xa_air_opt_rebuild_fn_bi(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, head(rw), None), blkidx)

def xa_air_opt_kd_fn(fn):
    return xa_air_opt_kd_fn_seeded(fn, None)

# Match constant multipliers `2^k - 1` (`sub`), `2^k + 1` (`add`), or `(2^k - 1) * 8` (`sub8`) for `k in 2..16`.
def xa_air_opt_l_mul_k_shape(c):
    if ((not numberp(c)) or f64p(c) or (c <= 2) or (c > 524280)):
        return None
    elif al_truthy((lambda k: (al_bool((k >= 2)) and al_bool((k <= 16))))(xa_air_opt_pow2_exp((c + 1)))):
        return [sym("sub"), xa_air_opt_pow2_exp((c + 1))]
    elif al_truthy((lambda k: (al_bool((k >= 2)) and al_bool((k <= 16))))(xa_air_opt_pow2_exp((c - 1)))):
        return [sym("add"), xa_air_opt_pow2_exp((c - 1))]
    elif (al_num_eq((c % 8), 0) and
        al_truthy((lambda k: (al_bool((k >= 2)) and al_bool((k <= 16))))(xa_air_opt_pow2_exp((al_div(c, 8) + 1))))):
        return [sym("sub8"), xa_air_opt_pow2_exp((al_div(c, 8) + 1))]
    else:
        return None

# Match `l.mul` by `2^k +/- 1` or tagged `(l.sar tag0_y 3) * (8 * C)`:
#   - `C = 2^k - 1`: returns `("l.sub" y k t)` (replaces sar+mul with `(y << k) - y`)
#   - general `C` fitting signed 32-bit (`|C| > 1`): returns `("l.mul" y C t)` (drops `asr 3` + shrinks imm64 -> imm32!)
#   - plain `2^k +/- 1`: returns `("l.sub"/"l.add" x k tag0-p)`.
def xa_air_opt_l_match_mul_k(opstr, a0, a1, ca, cb, def_m, tag0_m):
    if (not al_equal(opstr, "l.mul")):
        return None
    else:
        right_p = (al_bool((not (cb is None))) and al_bool((ca is None)))
        left_p = (al_bool((not (ca is None))) and al_bool((cb is None)))
        x_op = (a0 if al_truthy(right_p) else (a1 if al_truthy(left_p) else None))
        c = (tail(cb) if al_truthy(right_p) else (tail(ca) if al_truthy(left_p) else 0))
        sh = (None if (x_op is None) else xa_air_opt_l_mul_k_shape(c))
        if ((not (sh is None)) and al_eq(head(sh), sym("sub8"))):
            dx = (def_m.get(xa_air_v_op_arg1(x_op)) if al_eq(xa_air_v_op_tag(x_op), sym("var")) else None)
            if (pairp(dx) and
                al_eq(head(dx), sym("sar")) and
                al_num_eq(nth(2, dx), 3) and
                al_truthy(xa_air_opt_l_op_tag0_p(nth(1, dx), tag0_m))):
                return ["l.sub", nth(1, dx), nth(1, sh), True]
            else:
                return None
        elif (not (sh is None)):
            return [
                ("l.sub" if al_eq(head(sh), sym("sub")) else "l.add"),
                x_op,
                nth(1, sh),
                xa_air_opt_l_op_tag0_p(x_op, tag0_m)
            ]
        elif ((not (x_op is None)) and
            numberp(c) and
            (not f64p(c)) and
            al_num_eq((c % 8), 0) and
            al_truthy((
                lambda q:
                    (
                        (
                            (xa_air_opt_kb_imm32_p(q) if (not al_num_eq(q, -1)) else None)
                            if (not al_num_eq(q, 1))
                            else None
                        )
                        if (not al_num_eq(q, 0))
                        else None
                    )
            )(al_div(c, 8)))):
            dx = (def_m.get(xa_air_v_op_arg1(x_op)) if al_eq(xa_air_v_op_tag(x_op), sym("var")) else None)
            if (pairp(dx) and
                al_eq(head(dx), sym("sar")) and
                al_num_eq(nth(2, dx), 3) and
                al_truthy(xa_air_opt_l_op_tag0_p(nth(1, dx), tag0_m))):
                return ["l.mul", nth(1, dx), al_div(c, 8), True]
            else:
                return None
        else:
            return None

# Emit the strength-reduced `l.mul` rewrite matched by `xa-air-opt-l-match-mul-k` and resume `xa-air-opt-l-sr-insts`.
def xa_air_opt_l_sr_mul_k(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, d0, dsts, facts, isrc, attrs, mk):
    nt0 = (map_put(tag0_m, d0, True) if al_truthy(nth(3, mk)) else tag0_m)
    if al_equal(nth(0, mk), "l.mul"):
        nins = xa_air_mk_inst(dsts, "l.mul", [nth(1, mk), [sym("imm-i"), nth(2, mk)]], facts, isrc, attrs)
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nt0,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True),
            True
        )
    else:
        tr = xa_air_opt_fresh_var("_sr_mk_", tmp_id, valtbl)
        tv = head(tr)
        i1 = xa_air_mk_inst([[tv, "i64"]], "l.shl", [nth(1, mk), [sym("imm-i"), nth(2, mk)]], None, isrc, None)
        i2 = xa_air_mk_inst(dsts, nth(0, mk), [[sym("var"), tv], nth(1, mk)], facts, isrc, attrs)
        acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
        return xa_air_opt_l_sr_insts(
            insts,
            al_wrap((i + 1)),
            n,
            valtbl,
            blocks,
            nt0,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tail(tr),
            cons(i2, cons(i1, acc0)),
            True
        )

# Call-free natural-loop non-imm32 constant hoisting (`xa-air-opt-l-hoist-imm64-fn`):
# Hoists up to 2 repeated or multi-insn non-imm32 `imm-i` constants (`> 32-bit`) out of call-free loops into the
# loop preheader (never crossing a GC safepoint).
# local
def xa_air_opt_lh_blk_safe_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return True
    elif al_truthy(xa_air_opt_ci64_barrier_p(al_vec_ref(insts, i))):
        return None
    else:
        return xa_air_opt_lh_blk_safe_p(insts, al_wrap((i + 1)), n)

def xa_air_opt_lh_loop_safe_p(bids, bm):
    if (bids is None):
        return True
    elif al_truthy((
        lambda iv:
            al_bool((not al_truthy(xa_air_opt_lh_blk_safe_p(iv, 0, al_len(iv)))))
    )(bm.get(head(bids)))):
        return None
    else:
        return xa_air_opt_lh_loop_safe_p(tail(bids), bm)

# Hoist non-imm32 constants from 64-bit multiplies and wrapping ALU (`l.add`/`l.sub`/`l.xor`): keeps
# 1-insn AArch64 bitmask immediates (`and-bm`) and `tag0` bitmask proofs from `l.fix.word` untouched.
# local
def xa_air_opt_lh_op_ok_p(op):
    return (
        al_equal(op, "l.umulh") or
        (
            al_equal(op, "l.mulh") or
            (
                al_equal(op, "l.mul") or
                (al_equal(op, "l.add") or (al_equal(op, "l.sub") or al_equal(op, "l.xor")))
            )
        )
    )

# local
def xa_air_opt_lh_count_insts(insts: list[Any], i: int, n: int, cnt_m, ks):
    if (i >= n):
        return cons(cnt_m, ks)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        if (al_truthy(xa_air_opt_lh_op_ok_p(op)) and
            pairp(dsts) and
            al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
            pairp(args) and
            pairp(tail(args)) and
            (not (al_equal(op, "l.add") and al_equal(nth(1, args), [sym("imm-i"), 0]))) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
            c = xa_air_v_op_arg1(nth(1, args))
            if (numberp(c) and (not f64p(c)) and (not al_truthy(xa_air_opt_kb_imm32_p(c)))):
                w = (6 if (al_equal(op, "l.umulh") or al_equal(op, "l.mulh") or al_equal(op, "l.mul")) else 2)
                prev = (cnt_m.get(c) if (c in cnt_m) else 0)
                nks = (cons(c, ks) if al_num_eq(prev, 0) else ks)
                return xa_air_opt_lh_count_insts(insts, al_wrap((i + 1)), n, map_put(cnt_m, c, al_wrap((prev + w))), nks)
            else:
                return xa_air_opt_lh_count_insts(insts, al_wrap((i + 1)), n, cnt_m, ks)
        else:
            return xa_air_opt_lh_count_insts(insts, al_wrap((i + 1)), n, cnt_m, ks)

# local
def xa_air_opt_lh_count_blks(bids, bm, cnt_m, ks):
    if (bids is None):
        return cons(cnt_m, ks)
    else:
        iv = bm.get(head(bids))
        r = xa_air_opt_lh_count_insts(iv, 0, al_len(iv), cnt_m, ks)
        return xa_air_opt_lh_count_blks(tail(bids), bm, head(r), tail(r))

# local
def xa_air_opt_lh_pick_best(ks, cnt_m, taken, best_k, best_w: int):
    if (ks is None):
        return best_k
    else:
        k = head(ks)
        w = cnt_m.get(k)
        if ((not (k in taken)) and (w > best_w)):
            return xa_air_opt_lh_pick_best(tail(ks), cnt_m, taken, k, w)
        else:
            return xa_air_opt_lh_pick_best(tail(ks), cnt_m, taken, best_k, best_w)

# local
def xa_air_opt_lh_pick_n(ks, cnt_m, valtbl, rem: int, id: int, km, ins_acc):
    if (rem <= 0):
        return [km, reverse(ins_acc), id]
    else:
        bk = xa_air_opt_lh_pick_best(ks, cnt_m, km, None, 1)
        if (bk is None):
            return [km, reverse(ins_acc), id]
        else:
            fr = xa_air_opt_fresh_var("_lhk_", id, valtbl)
            vn = head(fr)
            mi = xa_air_mk_inst([[vn, "i64"]], "l.add", [[sym("imm-i"), bk], [sym("imm-i"), 0]], None, None, None)
            return xa_air_opt_lh_pick_n(ks, cnt_m, valtbl, al_wrap((rem - 1)), tail(fr), map_put(km, bk, vn), cons(mi, ins_acc))

# local
def xa_air_opt_lh_rw_insts(insts: list[Any], i: int, n: int, km, acc, chg):
    if (i >= n):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        hit = (
            (
                pairp(dsts) and
                (
                    al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                    (
                        pairp(args) and
                        (
                            pairp(tail(args)) and
                            (
                                al_bool((not (al_equal(op, "l.add") and al_equal(nth(1, args), [sym("imm-i"), 0])))) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                                    al_bool((xa_air_v_op_arg1(nth(1, args)) in km))
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(xa_air_opt_lh_op_ok_p(op))
            else None
        )
        if al_truthy(hit):
            vn = km.get(xa_air_v_op_arg1(nth(1, args)))
            nargs = cons(nth(0, args), cons([sym("var"), vn], tail(tail(args))))
            nins = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                nargs,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_opt_lh_rw_insts(insts, al_wrap((i + 1)), n, km, cons(nins, acc), True)
        else:
            return xa_air_opt_lh_rw_insts(insts, al_wrap((i + 1)), n, km, cons(ins, acc), chg)

# local
def xa_air_opt_lh_rw_blks(bids, bm, km):
    if (bids is None):
        return bm
    else:
        b = head(bids)
        iv = bm.get(b)
        nv = xa_air_opt_lh_rw_insts(iv, 0, al_len(iv), km, None, None)
        return xa_air_opt_lh_rw_blks(tail(bids), (bm if (nv is None) else map_put(bm, b, nv)), km)

# Zero-alloc pre-check: true when `insts` contains an `l.mul`/`l.mulh`/`l.umulh` with a non-imm32 `imm-i` operand.
# local
def xa_air_opt_lh_insts_cand_p(insts: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        if (al_truthy(xa_air_opt_lh_op_ok_p(op)) and
            al_truthy((
                lambda args:
                    (
                        (
                            (
                                (
                                    lambda c:
                                        (numberp(c) and (al_bool((not f64p(c))) and al_bool((not al_truthy(xa_air_opt_kb_imm32_p(c))))))
                                )(xa_air_v_op_arg1(nth(1, args)))
                                if al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))
                                else None
                            )
                            if pairp(tail(args))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
            )(xa_air_inst_args(ins)))):
            return True
        else:
            return xa_air_opt_lh_insts_cand_p(insts, al_wrap((i + 1)), n)

# Zero-alloc pre-check across blocks `b..nb-1` before running RPO/dominator analysis for imm64 loop hoisting.
# local
def xa_air_opt_lh_has_cand_p(blocks: list[Any], b: int, nb: int) -> bool:
    if (b >= nb):
        return None
    elif al_truthy((
        lambda is_:
            xa_air_opt_lh_insts_cand_p(is_, 0, al_len(is_))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_opt_lh_has_cand_p(blocks, al_wrap((b + 1)), nb)

# Hoist up to 2 non-imm32 constants from call-free natural loops into loop preheaders.
def xa_air_opt_l_hoist_imm64_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    blkidx = xa_air_fn_blkidx(fn)
    if ((nb <= 1) or
        (blkidx is None) or
        (not al_truthy(xa_air_opt_lh_has_cand_p(blocks, 0, nb))) or
        (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks))):
        return fn
    else:
        valtbl = xa_air_fn_valtbl(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, {})
        if al_num_eq(al_len(hm), 0):
            return fn
        else:
            rn = xa_air_opt_build_rpo_num(rpo, 0, {})
            bm0 = xa_air_opt_licm_bm_init(blocks, 0, nb, {})
            hdrs = xa_air_opt_licm_headers(rpo, hm, None)
            res = xa_air_opt_lh_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm0, None, 0, None)
            if (not al_truthy(nth(3, res))):
                return fn
            else:
                blks = xa_air_opt_licm_blks_from_bm(blocks, 0, nb, nth(0, res), None)
                blks2 = (
                    blks
                    if (nth(1, res) is None)
                    else xa_air_opt_licm_entry_pre(blks, nth(1, res), blkidx, valtbl)
                )
                return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(blks2))

# local
def xa_air_opt_lh_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id: int, chg):
    if (hdrs is None):
        return [bm, entry_ins, id, chg]
    else:
        h = head(hdrs)
        li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl)
        bids = nth(1, li)
        pre = nth(2, li)
        if ((pre is None) or
            (numberp(pre) and (pre in hm)) or
            (not al_truthy(xa_air_opt_lh_loop_safe_p(bids, bm)))):
            return xa_air_opt_lh_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id, chg)
        else:
            cr = xa_air_opt_lh_count_blks(bids, bm, {}, None)
            pr = xa_air_opt_lh_pick_n(tail(cr), head(cr), valtbl, 4, id, {}, None)
            km = nth(0, pr)
            pins = nth(1, pr)
            if (pins is None):
                return xa_air_opt_lh_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, nth(2, pr), chg)
            else:
                bm1 = xa_air_opt_lh_rw_blks(bids, bm, km)
                if al_eq(pre, sym("entry")):
                    return xa_air_opt_lh_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm1, xa_append_fast(entry_ins, pins), nth(2, pr), True)
                else:
                    pv = bm1.get(pre)
                    npv = xa_air_opt_licm_vec_append(pv, 0, al_len(pv), pins, None)
                    return xa_air_opt_lh_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, map_put(bm1, pre, npv), entry_ins, nth(2, pr), True)

