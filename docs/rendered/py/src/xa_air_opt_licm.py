# [Alien pure view (python) | 237 fns, 0 structs | 0 effectful]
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

# Normalizes an AIR opcode (string or symbol) to its string spelling.
def xa_air_opt_licm_opstr(op):
    if stringp(op):
        return op
    else:
        return str(op)

# Linear string membership over a short constant list.
def xa_air_opt_licm_str_in_p(s, xs):
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xa_air_opt_licm_str_in_p(s, tail(xs))

# Total, effect-free, non-trapping opcodes whose speculative execution in a preheader is always safe.
def xa_air_opt_licm_pure_ops():
    return [
        "l.add",
        "l.sub",
        "l.mul",
        "l.and",
        "l.or",
        "l.xor",
        "l.shl",
        "l.shr",
        "l.sar",
        "l.neg",
        "l.not",
        "l.mulh",
        "l.umulh",
        "l.select",
        "l.zext",
        "l.sext",
        "l.trunc",
        "l.val.bits",
        "l.fix.word",
        "l.fadd",
        "l.fsub",
        "l.fmul",
        "l.fdiv",
        "l.fsqrt",
        "l.ffloor",
        "l.fceil",
        "l.ftrunc",
        "l.fma",
        "l.fmsub",
        "l.fmin",
        "l.fmax",
        "l.cvt.i64.f64",
        "l.cvt.f64.i64",
        "l.cvt.f32.f64",
        "l.cvt.f64.f32",
        "l.bitcast",
        "l.popcnt",
        "l.clz",
        "l.ctz",
        "l.bswap",
        "l.rotr32",
        "l.ptr.add",
        "l.ptr.from.i64",
        "l.i64.to.ptr",
        "l.ptr.to.i64",
        "l.sym.addr",
        "h.const"
    ]

# True when an AIR fact list proves a packed typed vector kind (whose +8 length word is immutable forever).
def xa_air_opt_licm_pvec_kind_p(facts):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and al_equal(head(head(facts)), "kind") and pairp(tail(head(facts)))):
        k = nth(1, head(facts))
        if (al_equal(k, "i64-vec") or
            al_equal(k, "f64-vec") or
            al_equal(k, "i32-vec") or
            al_equal(k, "f32-vec") or
            al_equal(k, "u8-vec")):
            return True
        else:
            return xa_air_opt_licm_pvec_kind_p(tail(facts))
    else:
        return xa_air_opt_licm_pvec_kind_p(tail(facts))

# True when `l.tc.load` reads the immutable process-wide `sandbox` slot.
def xa_air_opt_licm_sandbox_tc_p(op, args):
    return (
        al_equal(op, "l.tc.load") and
        (
            pairp(args) and
            (
                pairp(tail(args)) and
                (al_eq(head(nth(1, args)), sym("imm-sym")) and al_equal(str(nth(1, nth(1, args))), "sandbox"))
            )
        )
    )

# True when `l.load` reads an immutable length word: offset 3 (+8 untagged) of a `val` with proven packed-vector
# kind, or offset 6 (+8 under the string tag) of a `val` with proven string kind.
def xa_air_opt_licm_vec_len_args_p(args, valtbl):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        lambda off, facts:
                                            (xa_air_opt_licm_pvec_kind_p(facts) if al_equal(off, 3) else (xa_air_opt_licm_str_kind_p(facts) if al_equal(off, 6) else None))
                                    )(nth(1, nth(2, args)), xa_air_opt_licm_facts_of(nth(1, nth(1, args)), valtbl))
                                    if numberp(nth(1, nth(2, args)))
                                    else None
                                )
                                if al_eq(head(nth(2, args)), sym("imm-i"))
                                else None
                            )
                            if al_truthy(xa_air_opt_licm_var_p(nth(1, args)))
                            else None
                        )
                        if al_equal(str(nth(1, nth(0, args))), "i64")
                        else None
                    )
                    if al_eq(head(nth(0, args)), sym("imm-type"))
                    else None
                )
                if pairp(tail(tail(args)))
                else None
            )
            if pairp(tail(args))
            else None
        )
        if pairp(args)
        else None
    )

# True when an AIR fact list proves a string (whose +8 length word never changes once the object is a string).
def xa_air_opt_licm_str_kind_p(facts):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and
        al_equal(head(head(facts)), "kind") and
        pairp(tail(head(facts))) and
        al_equal(nth(1, head(facts)), "string")):
        return True
    else:
        return xa_air_opt_licm_str_kind_p(tail(facts))

# Classifies an opcode as 'pure, 'div (traps only on a zero divisor), 'load (may fault), 'tc-load or nil.
def xa_air_opt_licm_op_class(op):
    if al_truthy(xa_air_opt_licm_str_in_p(op, xa_air_opt_licm_pure_ops())):
        return sym("pure")
    elif (al_equal(op, "l.sdiv") or
        al_equal(op, "l.udiv") or
        al_equal(op, "l.srem") or
        al_equal(op, "l.urem")):
        return sym("div")
    elif (al_equal(op, "l.load") or al_equal(op, "l.load.imm")):
        return sym("load")
    elif al_equal(op, "l.tc.load"):
        return sym("tc-load")
    else:
        return None

# Free re-tags that cost no machine work; like constants they move only to feed another hoisted instruction.
def xa_air_opt_licm_free_op_p(op):
    return (al_equal(op, "h.const") or (al_equal(op, "l.val.bits") or al_equal(op, "l.fix.word")))

# True when an operand is an SSA variable reference.
def xa_air_opt_licm_var_p(opnd):
    return (pairp(opnd) and al_eq(head(opnd), sym("var")))

# True when an operand list holds no SSA variable reference (an all-immediate constant computation).
def xa_air_opt_licm_no_vars_p(args):
    if (args is None):
        return True
    elif al_truthy(xa_air_opt_licm_var_p(head(args))):
        return None
    else:
        return xa_air_opt_licm_no_vars_p(tail(args))

# Bit mask of an integer type narrower than 64 bits, 0 for `i64` (full width) and -1 for any other type.
def xa_air_opt_licm_width_mask(dty):
    if al_equal(dty, "i8"):
        return 255
    elif al_equal(dty, "i16"):
        return 65535
    elif al_equal(dty, "i32"):
        return 4294967295
    elif al_equal(dty, "i64"):
        return 0
    else:
        return -1

# True when the divisor operand of a `dty` division is an integer immediate that stays non-zero after truncation
# to the `dty` width (so `(i 256)` divides an `i8` by zero and is rejected). Non-integer types, float immediates
# and narrow-type immediates outside +-2^32 are conservatively rejected.
def xa_air_opt_licm_nonzero_imm_p(opnd, dty):
    mask = xa_air_opt_licm_width_mask(dty)
    n = (
        nth(1, opnd)
        if (pairp(opnd) and al_eq(head(opnd), sym("imm-i")) and pairp(tail(opnd)))
        else None
    )
    if ((not numberp(n)) or f64p(n) or al_num_eq(mask, -1)):
        return None
    elif al_num_eq(mask, 0):
        return al_bool((not al_num_eq(n, 0)))
    elif ((n < -4294967296) or (n > 4294967296)):
        return None
    else:
        return al_bool((not al_num_eq((n & mask), 0)))

# True when an item list (attributes, facts) contains a bare or keyed entry named `key`.
def xa_air_opt_licm_tag_p(items, key):
    if (not pairp(items)):
        return None
    elif al_equal(str((head(head(items)) if pairp(head(items)) else head(items))), key):
        return True
    else:
        return xa_air_opt_licm_tag_p(tail(items), key)

# Fact list of an SSA value from the value table, or nil.
def xa_air_opt_licm_facts_of(vn, valtbl):
    e = (None if (valtbl is None) else valtbl.get(vn))
    if pairp(e):
        return nth(2, e)
    else:
        return None

# Type of an SSA value from the value table, or nil.
def xa_air_opt_licm_type_of(vn, valtbl):
    e = (None if (valtbl is None) else valtbl.get(vn))
    if pairp(e):
        return nth(1, e)
    else:
        return None

# True when every fact of `need` also appears in `have` (structural equality).
def xa_air_opt_licm_facts_sub_p(need, have):
    if (need is None):
        return True
    elif al_truthy(xa_air_opt_list_has_eq_p(have, head(need))):
        return xa_air_opt_licm_facts_sub_p(tail(need), have)
    else:
        return None

# True when a fact list proves its value a non-pointer word (fixnum, or tag 0 / tag 7 immediate).
def xa_air_opt_licm_nonptr_facts_p(facts):
    if (facts is None):
        return None
    elif al_equal(head(facts), "fix"):
        return True
    elif al_equal(head(facts), ["tag", 0]):
        return True
    elif al_equal(head(facts), ["tag", 7]):
        return True
    else:
        return xa_air_opt_licm_nonptr_facts_p(tail(facts))

# Fresh name `base` + `sfx` + n (n >= 0) not present in valtbl or the `taken` map.
def xa_air_opt_licm_fresh(base, sfx, n: int, valtbl, taken):
    cand = (base + (sfx + number_to_string(n)))
    if ((cand in valtbl) or (cand in taken)):
        return xa_air_opt_licm_fresh(base, sfx, al_wrap((n + 1)), valtbl, taken)
    else:
        return cand

# Fresh block name `pfx` + n not present in the block-name index.
def xa_air_opt_licm_fresh_blk(pfx, n: int, blkidx):
    cand = (pfx + number_to_string(n))
    if (cand in blkidx):
        return xa_air_opt_licm_fresh_blk(pfx, al_wrap((n + 1)), blkidx)
    else:
        return cand

# True when an instruction defines a word that is never a heap pointer: `l.fix.word`, or `h.const` of an integer
# or nil immediate.
def xa_air_opt_licm_nonptr_def_p(op, args):
    if al_equal(op, "l.fix.word"):
        return True
    elif al_equal(op, "h.const"):
        a = (head(args) if pairp(args) else None)
        return (pairp(a) and (al_eq(head(a), sym("imm-i")) or al_eq(head(a), sym("imm-nil"))))
    else:
        return None

# True when some id in a successor list is at or before block `b` (every CFG cycle has such an edge).
def xa_air_opt_licm_any_le_p(ss, b: int):
    if (ss is None):
        return None
    elif (head(ss) <= b):
        return True
    else:
        return xa_air_opt_licm_any_le_p(tail(ss), b)

# Cheap necessary condition for a natural loop: some terminator edge retreats in block order.
def xa_air_opt_licm_has_retreat_p(blocks, b: int, nb: int, blkidx):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_opt_licm_any_le_p(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), b)):
        return True
    else:
        return xa_air_opt_licm_has_retreat_p(blocks, al_wrap((b + 1)), nb, blkidx)

# Adds the backedges `b -> s` (s dominates b) of one block to the header -> latches map.
def xa_air_opt_licm_be_succs(ss, b, idom, hm):
    if (ss is None):
        return hm
    elif al_truthy(xa_air_v_dom_p(head(ss), b, idom)):
        h = head(ss)
        return xa_air_opt_licm_be_succs(tail(ss), b, idom, map_put(hm, h, cons(b, hm.get(h))))
    else:
        return xa_air_opt_licm_be_succs(tail(ss), b, idom, hm)

# Collects the header -> latches map over all reachable blocks in RPO.
def xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, hm):
    if (rpo is None):
        return hm
    else:
        b = head(rpo)
        return xa_air_opt_licm_backedges(tail(rpo), blocks, blkidx, idom, xa_air_opt_licm_be_succs(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), b, idom, hm))

# Loop headers in reverse RPO, so inner loops are processed before the loops that contain them.
def xa_air_opt_licm_headers(rpo, hm, acc):
    if (rpo is None):
        return acc
    elif (head(rpo) in hm):
        return xa_air_opt_licm_headers(tail(rpo), hm, cons(head(rpo), acc))
    else:
        return xa_air_opt_licm_headers(tail(rpo), hm, acc)

# Pushes the reachable predecessors of a block onto a worklist.
def xa_air_opt_licm_push_preds(ps, rn, wl):
    if (ps is None):
        return wl
    elif (head(ps) in rn):
        return xa_air_opt_licm_push_preds(tail(ps), rn, cons(head(ps), wl))
    else:
        return xa_air_opt_licm_push_preds(tail(ps), rn, wl)

# Grows a loop body backwards from its latches, stopping at blocks already in the body (the header first).
def xa_air_opt_licm_body_wl(wl, body, preds_m, rn):
    if (wl is None):
        return body
    elif (head(wl) in body):
        return xa_air_opt_licm_body_wl(tail(wl), body, preds_m, rn)
    else:
        b = head(wl)
        return xa_air_opt_licm_body_wl(xa_air_opt_licm_push_preds(preds_m.get(b), rn, tail(wl)), map_put(body, b, True), preds_m, rn)

# Body blocks in RPO order.
def xa_air_opt_licm_body_order(rpo, body, acc):
    if (rpo is None):
        return reverse(acc)
    elif (head(rpo) in body):
        return xa_air_opt_licm_body_order(tail(rpo), body, cons(head(rpo), acc))
    else:
        return xa_air_opt_licm_body_order(tail(rpo), body, acc)

# Predecessors of the header that lie outside the loop body (reachable or not).
def xa_air_opt_licm_outside_preds(ps, body, acc):
    if (ps is None):
        return acc
    elif (head(ps) in body):
        return xa_air_opt_licm_outside_preds(tail(ps), body, acc)
    else:
        return xa_air_opt_licm_outside_preds(tail(ps), body, cons(head(ps), acc))

# Folds one opcode into a loop summary `(sp mem bar call)`: safepoint/alloc, memory write/call/volatile, region
# barrier, and any call (including the safepoint-free raw C calls, which still clobber every caller-saved register).
# A three-element summary (the counted-loop pass's) reads its missing `call` slot as nil.
def xa_air_opt_licm_sum_op(op, sum_2):
    info = xa_air_op_info(op)
    call = al_or(
        nth(3, sum_2),
        lambda: (
            al_bool((al_len(op) >= 4)) and
            (
                al_bool(al_num_eq(al_at(op, 0), 99)) and
                (
                    al_bool(al_num_eq(al_at(op, 1), 97)) and
                    (al_bool(al_num_eq(al_at(op, 2), 108)) and al_bool(al_num_eq(al_at(op, 3), 108)))
                )
            )
        )
    )
    if (info is None):
        return [nth(0, sum_2), nth(1, sum_2), True, call]
    else:
        eff = nth(4, info)
        fl = nth(5, info)
        sp = (al_bool((not al_num_eq((fl & 1), 0))) or al_bool((not al_num_eq((eff & 28), 0))))
        mem = (al_bool((not al_num_eq((eff & 130), 0))) or al_bool((not al_num_eq((fl & 514), 0))))
        bar = al_bool((not al_num_eq((fl & 480), 0)))
        return [
            (sp if al_truthy(sp) else nth(0, sum_2)),
            (mem if al_truthy(mem) else nth(1, sum_2)),
            (bar if al_truthy(bar) else nth(2, sum_2)),
            call
        ]

# Folds every instruction of one block into a loop summary (`rt_w1d_hash_seed` is an inline pure read).
def xa_air_opt_licm_sum_insts(insts, i: int, n: int, sum_2):
    if (i >= n):
        return sum_2
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        return xa_air_opt_licm_sum_insts(insts, al_wrap((i + 1)), n, (
            sum_2
            if (al_equal(op, "call.rt") and
                al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_hash_seed"))
            else xa_air_opt_licm_sum_op(op, sum_2)
        ))

# Summary `(sp mem bar call hot-call)` of all loop body blocks; a terminator with effects counts as a barrier, and
# `hot-call` marks a call outside the `cold` blocks (whose calls save the caller-saved registers around themselves).
def xa_air_opt_licm_summary(bids, bm, blocks, sum_2):
    if (bids is None):
        return sum_2
    else:
        b = head(bids)
        insts = bm.get(b)
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        tinfo = (None if (term is None) else xa_air_op_info(xa_air_opt_licm_opstr(xa_air_term_op(term))))
        tbar = (al_bool((tinfo is None)) or al_bool((not al_num_eq(nth(4, tinfo), 0))))
        s1 = xa_air_opt_licm_sum_insts(insts, 0, al_len(insts), [nth(0, sum_2), nth(1, sum_2), nth(2, sum_2), None])
        hot = al_or(
            nth(4, sum_2),
            lambda: (
                al_bool((not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))))
                if al_truthy(nth(3, s1))
                else None
            )
        )
        return xa_air_opt_licm_summary(tail(bids), bm, blocks, [
            nth(0, s1),
            nth(1, s1),
            (tbar if al_truthy(tbar) else nth(2, s1)),
            al_or(nth(3, sum_2), lambda: nth(3, s1)),
            hot
        ])

# Edge-argument lists of every `blk-ref` / `sw-arm` operand of a terminator that targets block `hname`.
def xa_air_opt_licm_refs_to(args, hname, acc):
    if (args is None):
        return acc
    else:
        a = head(args)
        r = (a if (pairp(a) and al_eq(head(a), sym("blk-ref"))) else (nth(2, a) if (pairp(a) and al_eq(head(a), sym("sw-arm"))) else None))
        if (pairp(r) and al_eq(head(r), sym("blk-ref")) and al_equal(nth(1, r), hname)):
            return xa_air_opt_licm_refs_to(tail(args), hname, cons(nth(2, r), acc))
        else:
            return xa_air_opt_licm_refs_to(tail(args), hname, acc)

# Edge-argument lists of every edge from the blocks `bids` into the header `hname`.
def xa_air_opt_licm_edge_args(bids, blocks, hname, acc):
    if (bids is None):
        return acc
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, head(bids)))
        return xa_air_opt_licm_edge_args(tail(bids), blocks, hname, (acc if (term is None) else xa_air_opt_licm_refs_to(xa_air_term_args(term), hname, acc)))

# True when argument `k` of every edge-argument list is exactly the variable `pname`.
def xa_air_opt_licm_all_pass_p(arg_lists, k: int, pname):
    if (arg_lists is None):
        return True
    elif al_equal(nth(k, head(arg_lists)), [sym("var"), pname]):
        return xa_air_opt_licm_all_pass_p(tail(arg_lists), k, pname)
    else:
        return None

# True when argument `k` of every edge-argument list equals the operand `x`.
def xa_air_opt_licm_all_same_p(arg_lists, k: int, x):
    if (arg_lists is None):
        return True
    elif al_equal(nth(k, head(arg_lists)), x):
        return xa_air_opt_licm_all_same_p(tail(arg_lists), k, x)
    else:
        return None

# Maps each header parameter that every latch passes back unchanged to its preheader value: the variable on every
# preheader edge (same type, facts holding at `pre`), or the parameter itself for a new entry preheader.
def xa_air_opt_licm_inv_params(params, k: int, latch_args, pre_args, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl, ps):
    if (params is None):
        return ps
    else:
        p = head(params)
        pn = nth(0, p)
        pass_ = xa_air_opt_licm_all_pass_p(latch_args, k, pn)
        x = (None if (not al_truthy(pass_)) else ([sym("var"), pn] if al_truthy(entry_p) else (None if (pre_args is None) else nth(k, head(pre_args)))))
        ok = (
            (
                entry_p
                if al_truthy(entry_p)
                else (
                    (
                        (
                            xa_air_opt_licm_facts_at_pre_p(nth(2, p), nth(1, x), pre, blocks, blkidx, preds_m, idom, valtbl)
                            if al_equal(xa_air_opt_licm_type_of(nth(1, x), valtbl), nth(1, p))
                            else None
                        )
                        if al_truthy(xa_air_opt_licm_all_same_p(pre_args, k, x))
                        else None
                    )
                    if al_truthy(xa_air_opt_licm_var_p(x))
                    else None
                )
            )
            if (not (x is None))
            else None
        )
        return xa_air_opt_licm_inv_params(tail(params), al_wrap((k + 1)), latch_args, pre_args, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl, (map_put(ps, pn, x) if al_truthy(ok) else ps))

# Loop context: (vec body hoist-overrides param-subst valtbl blocks sp mem jump-p merged blkidx call hot-call), where
# `merged` maps every hoisted duplicate merged so far (section 6b) to the operand of the copy that replaced it, `call`
# marks a loop with any call and `hot-call` one with a call outside its `cold` blocks.
# Loop context with optional immutable-string in-bounds context `cstr-cx` (`(cons ib-m slen-m)`).
def xa_air_opt_licm_mk_cx_ex(body, ovr, ps, valtbl, blocks, sp, mem, jump_p, merged, blkidx, call, hot_call, cstr_cx):
    return [body, ovr, ps, valtbl, blocks, sp, mem, jump_p, merged, blkidx, call, hot_call, cstr_cx]

def xa_air_opt_licm_mk_cx(body, ovr, ps, valtbl, blocks, sp, mem, jump_p, merged, blkidx, call, hot_call):
    return [body, ovr, ps, valtbl, blocks, sp, mem, jump_p, merged, blkidx, call, hot_call, None]

# Name `vn` resolved through the merged-duplicate map (at most 64 hops, as xa-air-opt-subst-resolve).
def xa_air_opt_licm_resolve(vn, merged, k: int):
    if ((k >= 64) or (not (vn in merged))):
        return vn
    else:
        return xa_air_opt_licm_resolve(nth(1, merged.get(vn)), merged, al_wrap((k + 1)))

# True when a block parameter list declares `vn`.
def xa_air_opt_licm_param_has_p(params, vn):
    if (params is None):
        return None
    elif al_equal(nth(0, head(params)), vn):
        return True
    else:
        return xa_air_opt_licm_param_has_p(tail(params), vn)

# Validated definition site `(blk inst-or-nil)` of `vn`: the value-table coordinates, accepted only when the
# parameter list or instruction found there in the original blocks really defines `vn`; nil otherwise.
def xa_air_opt_licm_site(vn, valtbl, blocks):
    e = (None if (valtbl is None) else valtbl.get(vn))
    if (not (pairp(e) and
        numberp(nth(3, e)) and
        numberp(nth(4, e)) and
        (nth(3, e) >= 0) and
        (nth(3, e) < al_len(blocks)))):
        return None
    else:
        blk = al_vec_ref(blocks, nth(3, e))
        i = nth(4, e)
        if (i < 0):
            if al_truthy(xa_air_opt_licm_param_has_p(xa_air_blk_params(blk), vn)):
                return [nth(3, e), None]
            else:
                return None
        elif (i >= al_len(xa_air_blk_insts(blk))):
            return None
        else:
            ins = al_vec_ref(xa_air_blk_insts(blk), i)
            if al_truthy(xa_air_opt_licm_param_has_p(xa_air_inst_dsts(ins), vn)):
                return [nth(3, e), ins]
            else:
                return None

# Defining block of `vn`: the preheader it was hoisted into, else its validated site, else nil (loop variant).
def xa_air_opt_licm_dblk(vn, cx):
    if (vn in cx[1]):
        return cx[1].get(vn)
    else:
        site = xa_air_opt_licm_site(vn, cx[3], cx[4])
        if (site is None):
            return None
        else:
            return nth(0, site)

# True when `vn` is defined outside the loop body.
def xa_air_opt_licm_outside_p(vn, cx):
    db = xa_air_opt_licm_dblk(vn, cx)
    return (numberp(db) and al_bool((not (db in cx[0]))))

# True when the instruction defining `vn` yields a non-pointer word (see xa-air-opt-licm-nonptr-def-p).
def xa_air_opt_licm_nonptr_vn_p(vn, cx):
    site = xa_air_opt_licm_site(vn, cx[3], cx[4])
    ins = (None if (site is None) else nth(1, site))
    return (
        xa_air_opt_licm_nonptr_def_p(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
        if (not (ins is None))
        else None
    )

# Rewrites one operand through the merged-duplicate and invariant-parameter maps, or returns 'no when it is not
# loop invariant.
def xa_air_opt_licm_map_opnd(a, cx, sel):
    if (not al_truthy(xa_air_opt_licm_var_p(a))):
        return a
    else:
        vn0 = nth(1, a)
        merged = cx[8]
        vn = (vn0 if al_num_eq(al_len(merged), 0) else xa_air_opt_licm_resolve(vn0, merged, 0))
        a1 = (a if al_eq(vn, vn0) else [sym("var"), vn])
        ps = cx[2]
        if (vn in ps):
            return ps.get(vn)
        elif (vn in sel):
            return a1
        elif al_truthy(xa_air_opt_licm_outside_p(vn, cx)):
            return a1
        else:
            return sym("no")

# Rewrites an operand list for the preheader, or returns 'no when any operand varies inside the loop.
def xa_air_opt_licm_map_args(args, cx, sel, acc):
    if (args is None):
        return reverse(acc)
    else:
        m = xa_air_opt_licm_map_opnd(head(args), cx, sel)
        if al_eq(m, sym("no")):
            return sym("no")
        else:
            return xa_air_opt_licm_map_args(tail(args), cx, sel, cons(m, acc))

# True when every `len-of` fact names a value available in the preheader.
def xa_air_opt_licm_facts_ok_p(facts, cx, sel):
    if (facts is None):
        return True
    elif (pairp(head(facts)) and al_equal(head(head(facts)), "len-of")):
        vn = nth(1, head(facts))
        if ((vn in sel) or (al_truthy(xa_air_opt_licm_outside_p(vn, cx)) and (not (vn in cx[2])))):
            return xa_air_opt_licm_facts_ok_p(tail(facts), cx, sel)
        else:
            return None
    else:
        return xa_air_opt_licm_facts_ok_p(tail(facts), cx, sel)

# True when an operand of type `val` is a proven non-pointer, so its raw bits survive a moving GC.
def xa_air_opt_licm_stable_p(orig, mapped, cx):
    valtbl = cx[3]
    return (
        True
        if (not al_truthy(xa_air_opt_licm_var_p(mapped)))
        else (
            True
            if (not al_equal(xa_air_opt_licm_type_of(nth(1, mapped), valtbl), "val"))
            else al_or(
                xa_air_opt_licm_nonptr_vn_p(nth(1, mapped), cx),
                lambda: al_or(
                    xa_air_opt_licm_nonptr_vn_p(nth(1, orig), cx),
                    lambda: al_or(
                        xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(nth(1, orig), valtbl)),
                        lambda: xa_air_opt_licm_nonptr_facts_p(xa_air_opt_licm_facts_of(nth(1, mapped), valtbl))
                    )
                )
            )
        )
    )

# True when every original/mapped operand pair is GC-stable (see xa-air-opt-licm-stable-p).
def xa_air_opt_licm_all_stable_p(origs, mapped, cx):
    if (origs is None):
        return True
    elif al_truthy(xa_air_opt_licm_stable_p(head(origs), head(mapped), cx)):
        return xa_air_opt_licm_all_stable_p(tail(origs), tail(mapped), cx)
    else:
        return None

# True when the opcode class and loop summary allow executing the instruction once in the preheader.
def xa_air_opt_licm_class_ok_p(cls, args, dty, cx, prefix_ok):
    if al_eq(cls, sym("pure")):
        return True
    elif al_eq(cls, sym("div")):
        return (
            (xa_air_opt_licm_nonzero_imm_p(nth(1, args), dty) if pairp(tail(args)) else None)
            if pairp(args)
            else None
        )
    elif al_eq(cls, sym("load")):
        return (
            (
                (al_bool((not al_truthy(cx[5]))) and al_bool((not al_truthy(cx[6]))))
                if al_truthy(cx[7])
                else None
            )
            if al_truthy(prefix_ok)
            else None
        )
    else:
        return None

# The preheader copy of a loop-invariant instruction (operands rewritten through invariant parameters), or nil.
# The cheap destination test runs before the opcode classification.
def xa_air_opt_licm_cand(ins, cx, sel, prefix_ok):
    dsts = xa_air_inst_dsts(ins)
    d0 = (head(dsts) if (pairp(dsts) and (tail(dsts) is None)) else None)
    dty = (nth(1, d0) if pairp(d0) else None)
    if ((not stringp(dty)) or al_equal(dty, "b1") or (al_equal(dty, "ptr") and al_truthy(cx[5]))):
        return None
    else:
        return xa_air_opt_licm_cand_op(ins, dsts, dty, xa_air_opt_licm_opstr(xa_air_inst_op(ins)), cx, sel, prefix_ok)

# Second half of xa-air-opt-licm-cand for a single-result, non-`b1` instruction with opcode string `op`.
# Also hoists `(l.tc.load i64 sandbox)` when the loop has no non-nogc calls (so sandbox mode cannot toggle),
# and immutable length words (xa-air-opt-licm-vec-len-args-p) of invariant packed vectors and strings: from the
# header's load prefix, or from any block of a loop without calls outside its cold blocks (across a hot call the
# moved length would only trade the load from the object for a reload of its spill slot).
def xa_air_opt_licm_cand_op(ins, dsts, dty, op, cx, sel, prefix_ok):
    cls = xa_air_opt_licm_op_class(op)
    args = xa_air_inst_args(ins)
    hs_p = (
        al_equal(op, "call.rt") and
        (
            al_equal(dty, "i64") and
            (
                al_bool(al_num_eq(xa_list_len(args), 1)) and
                al_equal(xa_air_v_callee_name(args), "rt_w1d_hash_seed")
            )
        )
    )
    sb_p = (
        (xa_air_opt_licm_sandbox_tc_p(op, args) if al_eq(cls, sym("tc-load")) else None)
        if (not al_truthy(cx[5]))
        else None
    )
    vl_p = (
        (
            (
                (
                    al_bool((not al_truthy(cx[11]))) or
                    (
                        al_bool(al_num_eq(xa_list_len(args), 3)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) and
                            al_equal(xa_air_v_op_arg1(nth(2, args)), 6)
                        )
                    )
                )
                if al_truthy(xa_air_opt_licm_vec_len_args_p(args, cx[3]))
                else None
            )
            if al_equal(dty, "i64")
            else None
        )
        if al_equal(op, "l.load")
        else None
    )
    clx_p = (
        (
            (
                xa_air_opt_licm_cstr_loadx_ok_p(args, cx)
                if (not al_truthy(xa_air_opt_licm_tag_p(xa_air_inst_attrs(ins), "volatile")))
                else None
            )
            if al_equal(dty, "i8")
            else None
        )
        if al_equal(op, "l.loadx")
        else None
    )
    if (((cls is None) and (not al_truthy(hs_p)) and (not al_truthy(clx_p))) or
        ((not al_truthy(hs_p)) and
            (not al_truthy(sb_p)) and
            (not al_truthy(vl_p)) and
            (not al_truthy(clx_p)) and
            (not al_truthy(xa_air_opt_licm_class_ok_p(cls, args, dty, cx, prefix_ok)))) or
        (not al_truthy(xa_air_opt_licm_facts_ok_p(xa_air_inst_facts(ins), cx, sel)))):
        return None
    else:
        nargs = xa_air_opt_licm_map_args(args, cx, sel, None)
        if al_eq(nargs, sym("no")):
            return None
        elif (al_truthy(vl_p) and
            (not al_truthy(xa_air_opt_licm_vec_len_args_p(nargs, cx[3]))) and
            (not (nth(1, nth(1, args)) in cx[2]))):
            return None
        elif ((not al_truthy(hs_p)) and
            (not al_truthy(sb_p)) and
            (not al_truthy(vl_p)) and
            (not al_truthy(clx_p)) and
            al_truthy(cx[5]) and
            (not al_equal(dty, "val")) and
            (not al_truthy(xa_air_opt_licm_all_stable_p(args, nargs, cx)))):
            return None
        else:
            return xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                nargs,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )

# True when an instruction cannot fault or have effects, so a later header load may still be hoisted past it.
def xa_air_opt_licm_prefix_safe_p(ins):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    info = xa_air_op_info(op)
    return (
        al_bool((not (info is None))) and
        (
            al_bool(al_num_eq(nth(4, info), 0)) and
            al_bool((not al_eq(xa_air_opt_licm_op_class(op), sym("load"))))
        )
    )

# Walks one body block's instructions, collecting preheader copies of invariant instructions in order.
# State `st` is (list sel-rev sel-set want-set late-set); `skip-p` marks a cold block (only constant computations
# considered). `want-set` collects the `f64` constants that move on their own (xa-air-opt-licm-fconst-p) out of a
# non-cold block of a loop without calls or safepoints, `late-set` the length loads moved from outside the header's
# load prefix; both kinds are optional under the register budget (xa-air-opt-licm-budget).
def xa_air_opt_licm_sel_insts(insts, i: int, n: int, cx, st, prefix_ok, skip_p):
    if (i >= n):
        return st
    else:
        ins = al_vec_ref(insts, i)
        const_p = xa_air_opt_licm_no_vars_p(xa_air_inst_args(ins))
        c = (
            None
            if (al_truthy(skip_p) and (not al_truthy(const_p)))
            else xa_air_opt_licm_cand(ins, cx, nth(1, st), prefix_ok)
        )
        dn = (None if (c is None) else nth(0, head(xa_air_inst_dsts(ins))))
        want = xa_air_opt_licm_want_p(c, skip_p, cx)
        late = (
            al_bool((not (c is None))) and
            (
                al_bool((not al_truthy(prefix_ok))) and
                al_eq(xa_air_opt_licm_op_class(xa_air_opt_licm_opstr(xa_air_inst_op(c))), sym("load"))
            )
        )
        st1 = (
            st
            if (c is None)
            else [
                cons(c, nth(0, st)),
                map_put(nth(1, st), dn, True),
                (map_put(nth(2, st), dn, True) if al_truthy(want) else nth(2, st)),
                (map_put(nth(3, st), dn, True) if al_truthy(late) else nth(3, st))
            ]
        )
        pok = (
            (True if (not (c is None)) else xa_air_opt_licm_prefix_safe_p(ins))
            if al_truthy(prefix_ok)
            else None
        )
        return xa_air_opt_licm_sel_insts(insts, al_wrap((i + 1)), n, cx, st1, pok, skip_p)

# True for an `f64` constant materialization `(l.bitcast (type f64) (i bits))`: a two-instruction immediate load on
# x86-64 (`movabs` + `movq`) that a loop repeats on every iteration unless it moves to the preheader.
def xa_air_opt_licm_fconst_p(ins):
    dsts = xa_air_inst_dsts(ins)
    return (
        (
            (
                xa_air_opt_licm_no_vars_p(xa_air_inst_args(ins))
                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.bitcast")
                else None
            )
            if al_equal(nth(1, head(dsts)), "f64")
            else None
        )
        if pairp(dsts)
        else None
    )

# Walks the loop body in RPO; only the header starts with an open load prefix.
def xa_air_opt_licm_sel_blks(bids, hdr, bm, blocks, cx, st):
    if (bids is None):
        return st
    else:
        b = head(bids)
        insts = bm.get(b)
        cold = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold")
        return xa_air_opt_licm_sel_blks(tail(bids), hdr, bm, blocks, cx, xa_air_opt_licm_sel_insts(insts, 0, al_len(insts), cx, st, al_bool(al_num_eq(b, hdr)), cold))

# Adds the variable operands of an instruction to a name set.
def xa_air_opt_licm_add_uses(args, need):
    if (args is None):
        return need
    elif al_truthy(xa_air_opt_licm_var_p(head(args))):
        return xa_air_opt_licm_add_uses(tail(args), map_put(need, nth(1, head(args)), True))
    else:
        return xa_air_opt_licm_add_uses(tail(args), need)

# Adds the variables named by `len-of` facts to a name set (a hoisted fact must keep its referent dominating it).
def xa_air_opt_licm_add_fact_uses(facts, need):
    if (facts is None):
        return need
    elif (pairp(head(facts)) and al_equal(head(head(facts)), "len-of") and pairp(tail(head(facts)))):
        return xa_air_opt_licm_add_fact_uses(tail(facts), map_put(need, nth(1, head(facts)), True))
    else:
        return xa_air_opt_licm_add_fact_uses(tail(facts), need)

# Cost filter over the selection in reverse order (users before defs): constants and free re-tags stay only when a
# kept instruction uses them as an operand or `len-of` fact, or when they are wanted on their own (`want`, see
# xa-air-opt-licm-sel-insts). Loads are never free, since dropping one would let a later kept load move ahead of it.
# Returns the kept instructions in original order.
def xa_air_opt_licm_keep(sel_rev, need, acc, want):
    if (sel_rev is None):
        return acc
    else:
        ins = head(sel_rev)
        args = xa_air_inst_args(ins)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        dn = nth(0, head(xa_air_inst_dsts(ins)))
        free = (
            (
                (
                    al_bool((not (dn in want)))
                    if al_truthy(al_or(xa_air_opt_licm_no_vars_p(args), lambda: xa_air_opt_licm_free_op_p(op)))
                    else None
                )
                if (not al_eq(xa_air_opt_licm_op_class(op), sym("tc-load")))
                else None
            )
            if (not al_eq(xa_air_opt_licm_op_class(op), sym("load")))
            else None
        )
        if (al_truthy(free) and (not (dn in need))):
            return xa_air_opt_licm_keep(tail(sel_rev), need, acc, want)
        else:
            return xa_air_opt_licm_keep(tail(sel_rev), xa_air_opt_licm_add_fact_uses(xa_air_inst_facts(ins), xa_air_opt_licm_add_uses(args, need)), cons(ins, acc), want)

# Copies the instructions of a block whose single destination is not in the hoisted set.
def xa_air_opt_licm_drop_insts(insts, i: int, n: int, hs, acc, changed):
    if (i >= n):
        if al_truthy(changed):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return insts
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        hit = (pairp(dsts) and (al_bool((tail(dsts) is None)) and al_bool((nth(0, head(dsts)) in hs))))
        return xa_air_opt_licm_drop_insts(insts, al_wrap((i + 1)), n, hs, (acc if al_truthy(hit) else cons(ins, acc)), (changed if al_truthy(changed) else hit))

# Removes hoisted instructions from every body block in the block -> instructions map.
def xa_air_opt_licm_drop_blks(bids, bm, hs):
    if (bids is None):
        return bm
    else:
        insts = bm.get(head(bids))
        return xa_air_opt_licm_drop_blks(tail(bids), map_put(bm, head(bids), xa_air_opt_licm_drop_insts(insts, 0, al_len(insts), hs, None, None)), hs)

# Appends a list to the elements of a vector, returning a new vector.
def xa_air_opt_licm_vec_append(v, i: int, n: int, tail_2, acc):
    if (i >= n):
        return xa_air_list_to_vec(xa_rev_prepend(acc, tail_2))
    else:
        return xa_air_opt_licm_vec_append(v, al_wrap((i + 1)), n, tail_2, cons(al_vec_ref(v, i), acc))

# Loop analysis for header `h` (9-arg wrapper without dominator-guard fact recovery).
def xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl):
    return xa_air_opt_licm_loop_info_dom(h, hm, preds_m, rn, rpo, None, bm, blocks, blkidx, valtbl)

# Loop analysis for header `h` with dominator tree `idom`: `(body bids pre ps sp mem call hot-call)`.
def xa_air_opt_licm_loop_info_dom(h, hm, preds_m, rn, rpo, idom, bm, blocks, blkidx, valtbl):
    body = xa_air_opt_licm_body_wl(hm.get(h), map_put({}, h, True), preds_m, rn)
    bids = xa_air_opt_licm_body_order(rpo, body, None)
    outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None)
    entry_p = al_bool(al_num_eq(h, 0))
    pre = ((sym("entry") if (outs is None) else None) if al_truthy(entry_p) else (head(outs) if (pairp(outs) and (tail(outs) is None)) else None))
    sum_2 = xa_air_opt_licm_summary(bids, bm, blocks, [None, None, None, None, None])
    hblk = al_vec_ref(blocks, h)
    hname = xa_air_blk_name(hblk)
    latch_args = xa_air_opt_licm_edge_args(hm.get(h), blocks, hname, None)
    pre_args = (xa_air_opt_licm_edge_args([pre], blocks, hname, None) if numberp(pre) else None)
    ps = (
        {}
        if ((pre is None) or al_truthy(nth(2, sum_2)))
        else xa_air_opt_licm_inv_params(xa_air_blk_params(hblk), 0, latch_args, pre_args, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl, {})
    )
    return [
        body,
        bids,
        (None if al_truthy(nth(2, sum_2)) else pre),
        ps,
        nth(0, sum_2),
        nth(1, sum_2),
        nth(3, sum_2),
        nth(4, sum_2)
    ]

# True when the preheader's terminator is an unconditional `jump` (so its only successor is the header).
def xa_air_opt_licm_pre_jump_p(pre, blocks):
    if al_eq(pre, sym("entry")):
        return True
    else:
        term = xa_air_blk_term(al_vec_ref(blocks, pre))
        return (
            al_bool((not (term is None))) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump")
        )

# True when any instruction in list `xs` references SSA var `vn`.
# local
def xa_air_opt_licm_list_uses_p(xs, vn):
    if (xs is None):
        return None
    elif al_truthy(xa_air_opt_licm_args_use_p(xa_air_inst_args(head(xs)), vn)):
        return True
    else:
        return xa_air_opt_licm_list_uses_p(tail(xs), vn)

# True when operand list `args` mentions SSA var `vn`.
# local
def xa_air_opt_licm_args_use_p(args, vn):
    if (args is None):
        return None
    elif (al_truthy(xa_air_opt_licm_var_p(head(args))) and al_equal(nth(1, head(args)), vn)):
        return True
    else:
        return xa_air_opt_licm_args_use_p(tail(args), vn)

# Appends `kept` to preheader vector `pv`, placing it before a final `b1` compare that feeds `blk`'s `br` so
# backend `cmp + br` fusion is never split by hoisted instructions.
# local
def xa_air_opt_licm_append_pre(pv, blk, kept):
    n = al_len(pv)
    tm = xa_air_blk_term(blk)
    br_var = (
        nth(1, head(xa_air_term_args(tm)))
        if ((n > 0) and
            (not (tm is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") and
            pairp(xa_air_term_args(tm)) and
            al_truthy(xa_air_opt_licm_var_p(head(xa_air_term_args(tm)))))
        else None
    )
    last = (None if (br_var is None) else al_vec_ref(pv, al_wrap((n - 1))))
    ldsts = (None if (last is None) else xa_air_inst_dsts(last))
    keep_last = (
        al_bool((not (br_var is None))) and
        (
            pairp(ldsts) and
            (
                al_bool((tail(ldsts) is None)) and
                (
                    al_equal(nth(0, head(ldsts)), br_var) and
                    (
                        al_equal(str(nth(1, head(ldsts))), "b1") and
                        al_bool((not al_truthy(xa_air_opt_licm_list_uses_p(kept, br_var))))
                    )
                )
            )
        )
    )
    if al_truthy(keep_last):
        return xa_air_opt_licm_vec_append(pv, 0, al_wrap((n - 1)), xa_append_fast(kept, [last]), None)
    else:
        return xa_air_opt_licm_vec_append(pv, 0, n, kept, None)

# Processes one loop. State `gs` is (vec bm overrides entry-hoisted count merged); returns the updated state.
def xa_air_opt_licm_one(h, hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl, gs):
    bm = gs[0]
    dm = gs[1]
    li = xa_air_opt_licm_loop_info_dom(h, hm, preds_m, rn, rpo, idom, bm, blocks, blkidx, valtbl)
    pre = nth(2, li)
    if (pre is None):
        return gs
    else:
        cstr_cx = xa_air_opt_licm_cstr_ctx(pre, nth(1, li), preds_m, blocks, bm)
        cx = xa_air_opt_licm_mk_cx_ex(nth(0, li), dm, nth(3, li), valtbl, blocks, nth(4, li), nth(5, li), xa_air_opt_licm_pre_jump_p(pre, blocks), gs[4], blkidx, nth(6, li), nth(7, li), cstr_cx)
        st = xa_air_opt_licm_sel_blks(nth(1, li), h, bm, blocks, cx, [None, {}, {}, {}])
        kept = xa_air_opt_licm_keep(nth(0, st), {}, None, nth(2, st))
        if (kept is None):
            return gs
        else:
            dd = xa_air_opt_licm_dedupe(kept, {}, {}, {}, None)
            nomv = ((al_bool((not al_truthy(cx[11]))) if al_truthy(gs[5]) else None) if (al_len(gs) > 5) else None)
            late1 = (xa_air_opt_licm_drop_vl_late(nth(0, dd), nth(3, st), cx[3]) if al_truthy(nomv) else nth(3, st))
            return xa_air_opt_licm_commit(pre, nth(1, li), dd, xa_air_opt_licm_optional(nth(0, dd), nth(2, st), late1), bm, cx, gs)

# Removes immutable vector/string length loads from the optional `late` set in call-free `sv-nomv` loops.
# local
def xa_air_opt_licm_drop_vl_late(insts, late, valtbl):
    if ((insts is None) or al_num_eq(al_len(late), 0)):
        return late
    else:
        ins = head(insts)
        ds = xa_air_inst_dsts(ins)
        dn = (nth(0, head(ds)) if pairp(ds) else None)
        is_vl = (
            (
                (
                    xa_air_opt_licm_vec_len_args_p(xa_air_inst_args(ins), valtbl)
                    if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.load")
                    else None
                )
                if (dn in late)
                else None
            )
            if (not (dn is None))
            else None
        )
        return xa_air_opt_licm_drop_vl_late(tail(insts), (map_del(late, dn) if al_truthy(is_vl) else late), valtbl)

# Names of the optional moves of a deduplicated kept list: the new-kind length loads (`late`) and the wanted `f64`
# constants (`want`) that no other kept instruction reads (after merging, so a constant whose duplicate is read is
# not optional), i.e. those the original cost model would have left in the loop.
def xa_air_opt_licm_optional(kept, want, late):
    need = xa_air_opt_licm_need_set(kept, {})
    return xa_air_opt_licm_optional_loop(map_keys(want), need, ({} if al_num_eq(al_len(late), 0) else xa_air_opt_licm_name_set(map_keys(late), {})))

# Adds every wanted constant not in `need` to the optional set.
def xa_air_opt_licm_optional_loop(ws, need, opt):
    if (ws is None):
        return opt
    elif (head(ws) in need):
        return xa_air_opt_licm_optional_loop(tail(ws), need, opt)
    else:
        return xa_air_opt_licm_optional_loop(tail(ws), need, map_put(opt, head(ws), True))

# Names read (as operands or `len-of` facts) by the instructions of a list.
def xa_air_opt_licm_need_set(insts, need):
    if (insts is None):
        return need
    else:
        return xa_air_opt_licm_need_set(tail(insts), xa_air_opt_licm_add_fact_uses(xa_air_inst_facts(head(insts)), xa_air_opt_licm_add_uses(xa_air_inst_args(head(insts)), need)))

# Applies one loop's budgeted hoist (xa-air-opt-licm-budget over the merged list `dd` of xa-air-opt-licm-dedupe,
# with the optional names `opt`): drops the moved instructions and their merged duplicates from the body, appends
# the moved ones to the preheader (or records them for the new entry preheader), points their def-block overrides at
# it and records the merges.
def xa_air_opt_licm_commit(pre, bids, dd, opt, bm, cx, gs):
    groups = nth(2, dd)
    opt1 = xa_air_opt_licm_trim_opt(nth(0, dd), groups, nth(1, dd), opt, bids, bm, cx)
    us = xa_air_opt_licm_budget(nth(0, dd), groups, nth(1, dd), opt1, bids, bm, cx)
    if (us is None):
        return gs
    else:
        names = xa_air_opt_licm_dst_names(us, groups, None)
        bm1 = xa_air_opt_licm_drop_blks(bids, bm, xa_air_opt_licm_name_set(names, {}))
        merged = xa_air_opt_licm_merge_kept(us, groups, gs[4])
        cnt = al_wrap((gs[3] + xa_list_len(names)))
        if al_eq(pre, sym("entry")):
            return [bm1, gs[1], us, cnt, merged, (gs[5] if (al_len(gs) > 5) else None)]
        else:
            pv = bm1.get(pre)
            return [
                map_put(bm1, pre, xa_air_opt_licm_append_pre(pv, al_vec_ref(cx[4], pre), us)),
                xa_air_opt_licm_move_names(names, pre, gs[1]),
                gs[2],
                cnt,
                merged,
                (gs[5] if (al_len(gs) > 5) else None)
            ]

# Runs xa-air-opt-licm-one over the headers (inner loops first, the entry loop last).
def xa_air_opt_licm_loops(hdrs, hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl, gs):
    if (hdrs is None):
        return gs
    else:
        return xa_air_opt_licm_loops(tail(hdrs), hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl, xa_air_opt_licm_one(head(hdrs), hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl, gs))

# Initial block -> instructions map.
# !unique: bm: !map, -> !map
def xa_air_opt_licm_bm_init(blocks, b: int, nb: int, bm: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return bm
    else:
        return xa_air_opt_licm_bm_init(blocks, al_wrap((b + 1)), nb, map_put(bm, b, xa_air_blk_insts(al_vec_ref(blocks, b))))

# Rebuilds the block vector from the instruction map (blocks whose instructions did not change are reused).
def xa_air_opt_licm_blks_from_bm(blocks, b: int, nb: int, bm, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        insts = bm.get(b)
        nblk = (
            blk
            if al_eq(insts, xa_air_blk_insts(blk))
            else xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                insts,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        )
        return xa_air_opt_licm_blks_from_bm(blocks, al_wrap((b + 1)), nb, bm, cons(nblk, acc))

# Renames the old entry parameters to fresh names: returns `(new-params subst taken)`.
def xa_air_opt_licm_rename_params(params, valtbl, taken, subst, acc):
    if (params is None):
        return [reverse(acc), subst, taken]
    else:
        p = head(params)
        pn = nth(0, p)
        nn = xa_air_opt_licm_fresh(pn, "_lh", 0, valtbl, taken)
        return xa_air_opt_licm_rename_params(tail(params), valtbl, map_put(taken, nn, True), map_put(subst, pn, [sym("var"), nn]), cons(cons(nn, tail(p)), acc))

# Variable operands passing each entry parameter unchanged (the new preheader's jump arguments).
def xa_air_opt_licm_param_vars(params, acc):
    if (params is None):
        return reverse(acc)
    else:
        return xa_air_opt_licm_param_vars(tail(params), cons([sym("var"), nth(0, head(params))], acc))

# Creates the entry preheader holding `kept`: the new block 0 takes the function parameters and jumps to the old
# entry, whose parameters (and every use of them) are renamed. Returns the new block list.
def xa_air_opt_licm_entry_pre(blks, kept, blkidx, valtbl):
    old = head(blks)
    params = xa_air_blk_params(old)
    rn = xa_air_opt_licm_rename_params(params, valtbl, {}, {}, None)
    renamed = xa_air_mk_blk(
        xa_air_blk_id(old),
        xa_air_blk_name(old),
        nth(0, rn),
        xa_air_blk_insts(old),
        xa_air_blk_term(old),
        xa_air_blk_attrs(old)
    )
    bv = xa_air_list_to_vec(cons(renamed, tail(blks)))
    sv = xa_air_opt_apply_subst_blks(bv, 0, al_len(bv), nth(1, rn), None)
    pname = xa_air_opt_licm_fresh_blk("licm_pre", 0, blkidx)
    pterm = xa_air_mk_term(
        "jump",
        [[sym("blk-ref"), xa_air_blk_name(old), xa_air_opt_licm_param_vars(params, None)]],
        None,
        None
    )
    pblk = xa_air_mk_blk(-1, pname, params, xa_air_list_to_vec(kept), pterm, None)
    return cons(pblk, xa_air_opt_licm_vec_to_list(sv, al_wrap((al_len(sv) - 1)), None))

# Converts a vector to a list.
def xa_air_opt_licm_vec_to_list(v, i: int, acc):
    if (i < 0):
        return acc
    else:
        return xa_air_opt_licm_vec_to_list(v, al_wrap((i - 1)), cons(al_vec_ref(v, i), acc))

# Full analysis and rewrite of a multi-block function known to contain a retreating edge.
def xa_air_opt_licm_run(fn, blocks, blkidx, valtbl):
    nb = al_len(blocks)
    pri = xa_air_opt_blks_pri(blocks, blkidx)
    preds_m = nth(0, pri)
    rpo = nth(1, pri)
    idom = nth(2, pri)
    hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, {})
    if al_num_eq(al_len(hm), 0):
        return fn
    else:
        rn = xa_air_opt_build_rpo_num(rpo, 0, {})
        gs = xa_air_opt_licm_loops(xa_air_opt_licm_headers(rpo, hm, None), hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl, [
            xa_air_opt_licm_bm_init(blocks, 0, nb, {}),
            {},
            None,
            0,
            {},
            xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "sv-nomv")
        ])
        if al_num_eq(gs[3], 0):
            return fn
        else:
            blks = xa_air_opt_licm_blks_from_bm(blocks, 0, nb, gs[0], None)
            blks2 = (blks if (gs[2] is None) else xa_air_opt_licm_entry_pre(blks, gs[2], blkidx, valtbl))
            bv = xa_air_list_to_vec(blks2)
            merged = gs[4]
            return xa_air_opt_rebuild_fn(
                fn,
                (
                    bv
                    if al_num_eq(al_len(merged), 0)
                    else xa_air_opt_apply_subst_blks(bv, 0, al_len(bv), merged, None)
                )
            )

# Zero-alloc scan for `h.case` in one block's instruction vector.
# local
def xa_air_opt_licm_insts_hcase_p(insts: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        op = xa_air_inst_op(al_vec_ref(insts, i))
        if (al_equal(op, "h.case") or al_eq(op, sym("h.case"))):
            return True
        else:
            return xa_air_opt_licm_insts_hcase_p(insts, al_wrap((i + 1)), n)

# Zero-alloc scan for `h.case` across blocks `b..nb-1` (avoids allocating `iota` list in `xa-air-opt-licm-fn`).
# local
def xa_air_opt_licm_blks_hcase_p(blocks: list[Any], b: int, nb: int) -> bool:
    if (b >= nb):
        return None
    elif al_truthy((
        lambda is_:
            xa_air_opt_licm_insts_hcase_p(is_, 0, al_len(is_))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_opt_licm_blks_hcase_p(blocks, al_wrap((b + 1)), nb)

# Public AIR-L LICM entry point: hoists loop-invariant, speculation-safe instructions into loop preheaders.
# Returns the input function unchanged when nothing moves; skips handler and `h.case` functions entirely.
def xa_air_opt_licm_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    blkidx = xa_air_fn_blkidx(fn)
    if (nb <= 1):
        return fn
    elif (blkidx is None):
        return fn
    elif (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))):
        return fn
    elif al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)):
        return fn
    elif al_truthy(xa_air_opt_licm_blks_hcase_p(blocks, 0, nb)):
        return fn
    else:
        return xa_air_opt_licm_run(fn, blocks, blkidx, xa_air_fn_valtbl(fn))

# Block id list `[i, n)` in descending construction order (reversed back to ascending).
def xa_air_opt_licm_iota(i: int, n: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_opt_licm_iota(al_wrap((i + 1)), n, cons(i, acc))

# Applies xa-air-opt-licm-fn to every function of an AIR-L module record (verification is the caller's job).
def xa_air_opt_licm_mod(lmod):
    return xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_air_opt_licm_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )

# Tail-recursive function-list loop backing xa-air-opt-licm-mod.
def xa_air_opt_licm_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_licm_fns(tail(fns), cons(xa_air_opt_licm_fn(head(fns)), acc))

# Merge key of a hoisted instruction: opcode, preheader operands (GVN fragments, xa-air-opt-gvn-arith-key), result
# type, facts and attributes; nil (never merged) when an operand is neither a variable nor a plain immediate.
def xa_air_opt_licm_dd_key(ins):
    k = xa_air_opt_gvn_arith_key(xa_air_inst_args(ins), (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) + "|"))
    ty = nth(1, head(xa_air_inst_dsts(ins)))
    facts = xa_air_inst_facts(ins)
    attrs = xa_air_inst_attrs(ins)
    if (k is None):
        return None
    else:
        return (k + "|" + (ty if stringp(ty) else format_sexp(ty)) + "|" + ("" if (facts is None) else format_sexp(facts)) + "|" + ("" if (attrs is None) else format_sexp(attrs)))

# Merges identical instructions of the kept list in order (operands first rewritten through the merges so far):
# returns `(unique subst groups)`, where `subst` maps each merged duplicate to `(var first-copy)` and `groups` maps a
# first copy to its duplicates. Both copies compute the same invariant value in the same preheader.
def xa_air_opt_licm_dedupe(kept, seen, subst, groups, acc):
    if (kept is None):
        return [reverse(acc), subst, groups]
    else:
        ins = (head(kept) if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(head(kept), subst))
        dn = nth(0, head(xa_air_inst_dsts(ins)))
        key = xa_air_opt_licm_dd_key(ins)
        first = (None if (key is None) else seen.get(key))
        if (first is None):
            return xa_air_opt_licm_dedupe(tail(kept), (seen if (key is None) else map_put(seen, key, dn)), subst, groups, cons(ins, acc))
        else:
            return xa_air_opt_licm_dedupe(tail(kept), seen, map_put(subst, dn, [sym("var"), first]), map_put(groups, first, cons(dn, groups.get(first))), acc)

# Destination names of the moved instructions `us` followed by their merged duplicates (from `groups`).
def xa_air_opt_licm_dst_names(us, groups, acc):
    if (us is None):
        return acc
    else:
        dn = nth(0, head(xa_air_inst_dsts(head(us))))
        return xa_air_opt_licm_dst_names(tail(us), groups, cons(dn, xa_append_fast(groups.get(dn), acc)))

# Name set of a list of names.
def xa_air_opt_licm_name_set(names, m):
    if (names is None):
        return m
    else:
        return xa_air_opt_licm_name_set(tail(names), map_put(m, head(names), True))

# Points the def-block overrides of every name at the preheader `pre`.
def xa_air_opt_licm_move_names(names, pre, dm):
    if (names is None):
        return dm
    else:
        return xa_air_opt_licm_move_names(tail(names), pre, map_put(dm, head(names), pre))

# Adds the duplicates of every moved instruction of `us` to the function-wide merge map (duplicate -> `(var copy)`).
def xa_air_opt_licm_merge_kept(us, groups, merged):
    if (us is None):
        return merged
    else:
        dn = nth(0, head(xa_air_inst_dsts(head(us))))
        return xa_air_opt_licm_merge_kept(tail(us), groups, xa_air_opt_licm_merge_dups(groups.get(dn), dn, merged))

# Maps each duplicate name to `(var dn)`.
def xa_air_opt_licm_merge_dups(dups, dn, merged):
    if (dups is None):
        return merged
    else:
        return xa_air_opt_licm_merge_dups(tail(dups), dn, map_put(merged, head(dups), [sym("var"), dn]))

# Peak live-value caps of a loop for optional moves: x86-64 keeps hot-loop values in its 8 caller-saved GPRs (the
# 3 callee-saved root registers serve values live across calls, and cold calls save caller-saved registers around
# themselves), and has 15 SysV XMMs but only 6 on Win64, so both caps keep a margin on every target.
def xa_air_opt_licm_gp_cap() -> int:
    return 9

# FP register cap (see xa-air-opt-licm-gp-cap).
def xa_air_opt_licm_fp_cap() -> int:
    return 8

# Register class of a value type: 'fp for floats and SIMD vectors, nil for `b1` (flags) and unknown types, 'gp else.
def xa_air_opt_licm_rclass(ty):
    if pairp(ty):
        return sym("fp")
    elif (not stringp(ty)):
        return None
    elif (al_equal(ty, "f64") or al_equal(ty, "f32")):
        return sym("fp")
    elif al_equal(ty, "b1"):
        return None
    else:
        return sym("gp")

# Variable names read by terminator operands: the condition and every edge argument (a worklist, so edge argument
# lists are scanned without recursion).
def xa_air_opt_licm_term_vars(args, acc):
    if (args is None):
        return acc
    else:
        a = head(args)
        if al_truthy(xa_air_opt_licm_var_p(a)):
            return xa_air_opt_licm_term_vars(tail(args), cons(nth(1, a), acc))
        elif (pairp(a) and al_eq(head(a), sym("blk-ref"))):
            return xa_air_opt_licm_term_vars(xa_append_fast(nth(2, a), tail(args)), acc)
        elif (pairp(a) and
            al_eq(head(a), sym("sw-arm")) and
            pairp(nth(2, a)) and
            al_eq(head(nth(2, a)), sym("blk-ref"))):
            return xa_air_opt_licm_term_vars(xa_append_fast(nth(2, nth(2, a)), tail(args)), acc)
        else:
            return xa_air_opt_licm_term_vars(tail(args), acc)

# True when an instruction moves out of the loop (its single destination is in the hoisted set `hs`).
def xa_air_opt_licm_moved_p(ins, hs):
    dsts = xa_air_inst_dsts(ins)
    return (pairp(dsts) and (al_bool((tail(dsts) is None)) and al_bool((nth(0, head(dsts)) in hs))))

# Names of a destination or parameter list.
def xa_air_opt_licm_dst_list(dsts, acc):
    if (dsts is None):
        return acc
    else:
        return xa_air_opt_licm_dst_list(tail(dsts), cons(nth(0, head(dsts)), acc))

# Forward scan of a block's staying instructions: names read before any definition in the block are added to
# `uses` (resolved through the merge map `msub`), destinations to `defs`. Returns `(uses defs)`.
def xa_air_opt_licm_lv_insts(insts, i: int, n: int, hs, msub, uses, defs):
    if (i >= n):
        return [uses, defs]
    else:
        ins = al_vec_ref(insts, i)
        if al_truthy(xa_air_opt_licm_moved_p(ins, hs)):
            return xa_air_opt_licm_lv_insts(insts, al_wrap((i + 1)), n, hs, msub, uses, defs)
        else:
            return xa_air_opt_licm_lv_insts(insts, al_wrap((i + 1)), n, hs, msub, xa_air_opt_licm_lv_add_uses(xa_air_opt_licm_term_vars(xa_air_inst_args(ins), None), msub, uses, defs), xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), None), defs))

# Adds the names of `vs` (resolved through `msub`) that `defs` does not define to `uses`.
def xa_air_opt_licm_lv_add_uses(vs, msub, uses, defs):
    if (vs is None):
        return uses
    else:
        v = xa_air_opt_licm_resolve(head(vs), msub, 0)
        return xa_air_opt_licm_lv_add_uses(tail(vs), msub, (uses if (v in defs) else map_put(uses, v, True)), defs)

# Liveness summary `(vec uses defs succs exits)` of block `b` with the instructions of `hs` moved out: the names it
# reads before defining them, its parameters and staying destinations, and its successor ids inside and outside the
# loop `body`.
def xa_air_opt_licm_lv_blk(b, bm, blocks, blkidx, body, hs, msub):
    blk = al_vec_ref(blocks, b)
    insts = bm.get(b)
    term = xa_air_blk_term(blk)
    r = xa_air_opt_licm_lv_insts(insts, 0, al_len(insts), hs, msub, {}, xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_blk_params(blk), None), {}))
    uses = xa_air_opt_licm_lv_add_uses((None if (term is None) else xa_air_opt_licm_term_vars(xa_air_term_args(term), None)), msub, nth(0, r), nth(1, r))
    ss = xa_air_opt_blk_succs_opt(blk, blkidx, None)
    return [
        uses,
        nth(1, r),
        xa_air_opt_licm_lv_split(ss, body, True, None),
        xa_air_opt_licm_lv_split(ss, body, None, None)
    ]

# Successor ids inside (`in-p`) or outside the loop body.
def xa_air_opt_licm_lv_split(ss, body, in_p, acc):
    if (ss is None):
        return acc
    elif al_eq(al_bool((head(ss) in body)), in_p):
        return xa_air_opt_licm_lv_split(tail(ss), body, in_p, cons(head(ss), acc))
    else:
        return xa_air_opt_licm_lv_split(tail(ss), body, in_p, acc)

# Liveness summaries of the body blocks `bids` (map id -> summary), plus the exit blocks' read-before-definition
# sets under 'exit keys (map id -> uses), one level of the code after the loop.
def xa_air_opt_licm_lv_sums(bids, bm, blocks, blkidx, body, hs, msub, sums):
    if (bids is None):
        return sums
    else:
        s = xa_air_opt_licm_lv_blk(head(bids), bm, blocks, blkidx, body, hs, msub)
        return xa_air_opt_licm_lv_sums(tail(bids), bm, blocks, blkidx, body, hs, msub, xa_air_opt_licm_lv_exits(s[3], bm, blocks, blkidx, body, msub, map_put(sums, head(bids), s)))

# Records the read-before-definition set of every exit block not yet summarized (negative key -1 - id).
def xa_air_opt_licm_lv_exits(es, bm, blocks, blkidx, body, msub, sums):
    if (es is None):
        return sums
    elif (al_wrap((-1 - head(es))) in sums):
        return xa_air_opt_licm_lv_exits(tail(es), bm, blocks, blkidx, body, msub, sums)
    else:
        return xa_air_opt_licm_lv_exits(tail(es), bm, blocks, blkidx, body, msub, map_put(sums, al_wrap((-1 - head(es))), (xa_air_opt_licm_lv_blk(head(es), bm, blocks, blkidx, body, {}, msub))[0]))

# Adds every key of `src` to the set `dst` unless `minus` holds it.
def xa_air_opt_licm_lv_union(ks, src, minus, dst):
    if (ks is None):
        return dst
    elif ((head(ks) in minus) or (head(ks) in dst)):
        return xa_air_opt_licm_lv_union(tail(ks), src, minus, dst)
    else:
        return xa_air_opt_licm_lv_union(tail(ks), src, minus, map_put(dst, head(ks), True))

# Live-out set of a block: the live-in sets of its body successors and the uses of its exit blocks.
def xa_air_opt_licm_lv_out(succs, exits, sums, lin, acc):
    if (not (succs is None)):
        li = lin.get(head(succs))
        return xa_air_opt_licm_lv_out(tail(succs), exits, sums, lin, (acc if (li is None) else xa_air_opt_licm_lv_union(map_keys(li), li, {}, acc)))
    elif (not (exits is None)):
        eu = sums.get(al_wrap((-1 - head(exits))))
        return xa_air_opt_licm_lv_out(None, tail(exits), sums, lin, (acc if (eu is None) else xa_air_opt_licm_lv_union(map_keys(eu), eu, {}, acc)))
    else:
        return acc

# One backward pass over the body (`rbids`, reverse RPO): live-in = uses + (live-out - defs). Returns
# `(lin changed)`; sets only grow, so a size change is a change.
def xa_air_opt_licm_lv_pass(rbids, sums, lin, chg):
    if (rbids is None):
        return [lin, chg]
    else:
        b = head(rbids)
        s = sums.get(b)
        old = lin.get(b)
        out = xa_air_opt_licm_lv_out(s[2], s[3], sums, lin, {})
        li = xa_air_opt_licm_lv_union(map_keys(out), out, s[1], xa_air_opt_licm_lv_union(map_keys(s[0]), s[0], {}, {}))
        grew = (al_bool((old is None)) or al_bool((not al_num_eq(al_len(li), al_len(old)))))
        return xa_air_opt_licm_lv_pass(tail(rbids), sums, map_put(lin, b, li), (chg if al_truthy(chg) else grew))

# Iterates xa-air-opt-licm-lv-pass to a fixpoint (at most 24 passes).
def xa_air_opt_licm_lv_fix(rbids, sums, lin, k: int):
    r = xa_air_opt_licm_lv_pass(rbids, sums, lin, None)
    if ((not al_truthy(nth(1, r))) or (k >= 24)):
        return nth(0, r)
    else:
        return xa_air_opt_licm_lv_fix(rbids, sums, nth(0, r), al_wrap((k + 1)))

# Pressure counters `(vec live gp fp gpk fpk)` after making the names `vs` (resolved through `msub`) live.
def xa_air_opt_licm_pk_add(vs, msub, valtbl, pk):
    if (vs is None):
        return pk
    else:
        v = xa_air_opt_licm_resolve(head(vs), msub, 0)
        return xa_air_opt_licm_pk_add(tail(vs), msub, valtbl, (
            pk
            if (v in pk[0])
            else (
                lambda c:
                    [
                        map_put(pk[0], v, True),
                        (al_wrap((pk[1] + 1)) if al_eq(c, sym("gp")) else pk[1]),
                        (al_wrap((pk[2] + 1)) if al_eq(c, sym("fp")) else pk[2]),
                        pk[3],
                        pk[4]
                    ]
            )(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(v, valtbl)))
        ))

# Pressure counters after killing the destinations `ds` (not live above their definition).
def xa_air_opt_licm_pk_kill(ds, valtbl, pk):
    if (ds is None):
        return pk
    else:
        return xa_air_opt_licm_pk_kill(tail(ds), valtbl, (
            pk
            if (not (head(ds) in pk[0]))
            else (
                lambda c:
                    [
                        map_del(pk[0], head(ds)),
                        (al_wrap((pk[1] - 1)) if al_eq(c, sym("gp")) else pk[1]),
                        (al_wrap((pk[2] - 1)) if al_eq(c, sym("fp")) else pk[2]),
                        pk[3],
                        pk[4]
                    ]
            )(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(head(ds), valtbl)))
        ))

# Records the current counts in the peaks.
def xa_air_opt_licm_pk_mark(pk):
    return [pk[0], pk[1], pk[2], (pk[1] if (pk[1] > pk[3]) else pk[3]), (pk[2] if (pk[2] > pk[4]) else pk[4])]

# Backward walk over a block's staying instructions from index `i`, measuring the live counts above each one.
def xa_air_opt_licm_pk_back(insts, i: int, hs, msub, valtbl, pk):
    if (i < 0):
        return pk
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_licm_pk_back(insts, al_wrap((i - 1)), hs, msub, valtbl, (
            pk
            if al_truthy(xa_air_opt_licm_moved_p(ins, hs))
            else xa_air_opt_licm_pk_mark(xa_air_opt_licm_pk_add(xa_air_opt_licm_term_vars(xa_air_inst_args(ins), None), msub, valtbl, xa_air_opt_licm_pk_kill(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), None), valtbl, pk)))
        ))

# Peak GP/FP live counts `(gp . fp)` over the non-cold body blocks, from each block's live-out set backwards.
def xa_air_opt_licm_pk_blks(bids, bm, blocks, sums, lin, hs, msub, valtbl, gpk: int, fpk: int):
    if (bids is None):
        return cons(gpk, fpk)
    else:
        b = head(bids)
        blk = al_vec_ref(blocks, b)
        if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")):
            return xa_air_opt_licm_pk_blks(tail(bids), bm, blocks, sums, lin, hs, msub, valtbl, gpk, fpk)
        else:
            s = sums.get(b)
            out = xa_air_opt_licm_lv_out(s[2], s[3], sums, lin, {})
            term = xa_air_blk_term(blk)
            pk0 = xa_air_opt_licm_pk_mark(xa_air_opt_licm_pk_add(map_keys(out), {}, valtbl, xa_air_opt_licm_pk_add((None if (term is None) else xa_air_opt_licm_term_vars(xa_air_term_args(term), None)), msub, valtbl, [{}, 0, 0, 0, 0])))
            insts = bm.get(b)
            pk = xa_air_opt_licm_pk_back(insts, al_wrap((al_len(insts) - 1)), hs, msub, valtbl, pk0)
            return xa_air_opt_licm_pk_blks(tail(bids), bm, blocks, sums, lin, hs, msub, valtbl, (pk[3] if (pk[3] > gpk) else gpk), (pk[4] if (pk[4] > fpk) else fpk))

# Peak register pressure `(gp . fp)` of a loop whose instructions named in `hs` move out: a backward liveness
# fixpoint over the body (an invariant read anywhere in the loop is live around the whole cycle) and the largest
# number of simultaneously live GP and FP values at any point of a non-cold block.
def xa_air_opt_licm_pressure(bids, bm, blocks, blkidx, body, hs, msub, valtbl):
    amap = xa_air_opt_licm_alias_map(bids, bm, blocks, hs, msub)
    sums = xa_air_opt_licm_lv_sums(bids, bm, blocks, blkidx, body, hs, amap, {})
    lin = xa_air_opt_licm_lv_fix(reverse(bids), sums, {}, 0)
    return xa_air_opt_licm_pk_blks(bids, bm, blocks, sums, lin, hs, amap, valtbl, 0, 0)

# Indices (from the front) of the last `want` optional instructions of `rev` (the moved list reversed, `i` the index
# of its head) whose register class is `cls` and whose value the loop still reads (`need`), latest first.
def xa_air_opt_licm_victims(rev, i: int, cls, want: int, opt, need, valtbl, acc):
    if ((rev is None) or (want <= 0)):
        return acc
    else:
        dn = nth(0, head(xa_air_inst_dsts(head(rev))))
        hit = (
            al_bool((dn in opt)) and
            (
                al_bool((dn in need)) and
                al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(dn, valtbl)), cls)
            )
        )
        return xa_air_opt_licm_victims(tail(rev), al_wrap((i - 1)), cls, (al_wrap((want - 1)) if al_truthy(hit) else want), opt, need, valtbl, (map_put(acc, i, True) if al_truthy(hit) else acc))

# True when an instruction reads a name of the set `dropped`.
def xa_air_opt_licm_reads_p(args, dropped):
    if (args is None):
        return None
    elif (al_truthy(xa_air_opt_licm_var_p(head(args))) and (nth(1, head(args)) in dropped)):
        return True
    else:
        return xa_air_opt_licm_reads_p(tail(args), dropped)

# True when a fact list carries a `(len-of vn)` naming a value in `dropped`.
def xa_air_opt_licm_facts_read_p(facts, dropped):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and
        al_equal(head(head(facts)), "len-of") and
        pairp(tail(head(facts))) and
        (nth(1, head(facts)) in dropped)):
        return True
    else:
        return xa_air_opt_licm_facts_read_p(tail(facts), dropped)

# True when an instruction names a value in `dropped` as an operand or through a `len-of` fact: a moved
# instruction must never name a value that stays in the loop, which would not dominate it.
def xa_air_opt_licm_uses_dropped_p(ins, dropped):
    return al_or(
        xa_air_opt_licm_reads_p(xa_air_inst_args(ins), dropped),
        lambda: xa_air_opt_licm_facts_read_p(xa_air_inst_facts(ins), dropped)
    )

# The moved list without the instructions whose index is in `idx` and every later instruction that reads a dropped
# value (an instruction can move only with all its moved operands).
def xa_air_opt_licm_drop_idx(us, i: int, idx, dropped, acc):
    if (us is None):
        return reverse(acc)
    else:
        ins = head(us)
        drop = (True if (i in idx) else xa_air_opt_licm_uses_dropped_p(ins, dropped))
        return xa_air_opt_licm_drop_idx(tail(us), al_wrap((i + 1)), idx, (map_put(dropped, nth(0, head(xa_air_inst_dsts(ins))), True) if al_truthy(drop) else dropped), (acc if al_truthy(drop) else cons(ins, acc)))

# Register-pressure budget over the merged hoist list `us`: the loop's peak GP and FP pressure with `us` and its
# duplicates moved out (xa-air-opt-licm-pressure) is compared with the caps, and for each register over a cap the
# latest optional move (`opt`: a new-kind length load or a constant moved on its own) of that class whose value the
# loop reads stays in the loop instead (each one moved back frees a register around the whole cycle), together with
# every later move reading it. The other moves always happen: an invariant chain moved out saves its work on every
# iteration even when its result is spilled (one reload per use). Loops over the size bound
# (xa-air-opt-licm-small-p) drop every optional move without measuring: their pressure is high and one saved load
# is little next to their body. Returns the instructions to move, in order.
def xa_air_opt_licm_budget(us, groups, subst, opt, bids, bm, cx):
    if ((us is None) or al_num_eq(al_len(opt), 0)):
        return us
    elif (not al_truthy(xa_air_opt_licm_small_hot_p(bids, bm, cx[4], 0, 0))):
        return xa_air_opt_licm_drop_opt(us, opt, {}, None)
    else:
        return xa_air_opt_licm_budget_measure(us, groups, subst, opt, bids, bm, cx)

# True for a loop of at most 32 blocks and 320 instructions, the size the pressure liveness is computed for.
def xa_air_opt_licm_small_p(bids, bm, nb: int, ni: int):
    if ((nb > 32) or (ni > 320)):
        return None
    elif (bids is None):
        return True
    else:
        return xa_air_opt_licm_small_p(tail(bids), bm, al_wrap((nb + 1)), al_wrap((ni + al_len(bm.get(head(bids))))))

# The moved list without optional instructions (retaining immutable `(kind string)` length loads) and their dependents.
def xa_air_opt_licm_drop_opt(us, opt, dropped, acc):
    if (us is None):
        return reverse(acc)
    else:
        ins = head(us)
        dn = nth(0, head(xa_air_inst_dsts(ins)))
        slen_p = (
            (
                lambda as_:
                    (
                        al_bool(al_num_eq(xa_list_len(as_), 3)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                            al_equal(xa_air_v_op_arg1(nth(2, as_)), 6)
                        )
                    )
            )(xa_air_inst_args(ins))
            if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.load")
            else None
        )
        drop = (
            True
            if ((dn in opt) and (not al_truthy(slen_p)))
            else xa_air_opt_licm_uses_dropped_p(ins, dropped)
        )
        return xa_air_opt_licm_drop_opt(tail(us), opt, (map_put(dropped, dn, True) if al_truthy(drop) else dropped), (acc if al_truthy(drop) else cons(ins, acc)))

# Measuring half of xa-air-opt-licm-budget for a small loop.
def xa_air_opt_licm_budget_measure(us, groups, subst, opt, bids, bm, cx):
    us0 = (
        xa_air_opt_licm_drop_opt_dconst(us, opt, {}, None)
        if (al_truthy(cx[5]) and (xa_air_opt_licm_cnt_opt_dconst(us, opt, {}) > 2))
        else us
    )
    valtbl = cx[3]
    msub = xa_air_opt_licm_merge_subst(subst, cx[8])
    hs = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_names(us0, groups, None), {})
    pk = xa_air_opt_licm_pressure(bids, bm, cx[4], cx[9], cx[0], hs, msub, valtbl)
    gpx = al_wrap((head(pk) - xa_air_opt_licm_gp_cap()))
    fpx = al_wrap((tail(pk) - xa_air_opt_licm_fp_cap()))
    if ((gpx <= 0) and (fpx <= 0)):
        return us0
    else:
        need = xa_air_opt_licm_loop_reads(bids, bm, hs, msub, cx[4], {})
        rev = reverse(us0)
        top = al_wrap((xa_list_len(us0) - 1))
        vi = xa_air_opt_licm_victims(rev, top, sym("fp"), fpx, opt, need, valtbl, xa_air_opt_licm_victims(rev, top, sym("gp"), gpx, opt, need, valtbl, {}))
        if al_num_eq(al_len(vi), 0):
            return us0
        else:
            return xa_air_opt_licm_drop_idx(us0, 0, vi, {}, None)

# Names read (resolved through `msub`) by the staying instructions and terminators of the non-cold body blocks.
def xa_air_opt_licm_loop_reads(bids, bm, hs, msub, blocks, acc):
    if (bids is None):
        return acc
    else:
        blk = al_vec_ref(blocks, head(bids))
        insts = bm.get(head(bids))
        term = xa_air_blk_term(blk)
        return xa_air_opt_licm_loop_reads(tail(bids), bm, hs, msub, blocks, (
            acc
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))
            else xa_air_opt_licm_lv_add_uses((None if (term is None) else xa_air_opt_licm_term_vars(xa_air_term_args(term), None)), msub, xa_air_opt_licm_reads_insts(insts, 0, al_len(insts), hs, msub, acc), {})
        ))

# Adds the names read by a block's staying instructions to `acc`.
def xa_air_opt_licm_reads_insts(insts, i: int, n: int, hs, msub, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_licm_reads_insts(insts, al_wrap((i + 1)), n, hs, msub, (
            acc
            if al_truthy(xa_air_opt_licm_moved_p(ins, hs))
            else xa_air_opt_licm_lv_add_uses(xa_air_opt_licm_term_vars(xa_air_inst_args(ins), None), msub, acc, {})
        ))

# The merge map of this loop's duplicates (`subst`) layered over the function-wide one.
def xa_air_opt_licm_merge_subst(subst, merged):
    if al_num_eq(al_len(subst), 0):
        return merged
    else:
        return xa_air_opt_licm_merge_subst_loop(map_keys(subst), subst, merged)

# Tail-recursive key loop backing xa-air-opt-licm-merge-subst.
def xa_air_opt_licm_merge_subst_loop(ks, subst, m):
    if (ks is None):
        return m
    else:
        return xa_air_opt_licm_merge_subst_loop(tail(ks), subst, map_put(m, head(ks), subst.get(head(ks))))

# True when an operand is `(var name)`.
def xa_air_opt_licm_sink_var_is_p(op, name):
    return (al_eq(xa_air_v_op_tag(op), sym("var")) and al_equal(xa_air_v_op_arg1(op), name))

# True when an operand is the integer immediate `(i k)`.
def xa_air_opt_licm_sink_imm_is_p(op, k):
    return (al_eq(xa_air_v_op_tag(op), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op), k))

# Single destination `(name type ...)` of an instruction, or nil.
def xa_air_opt_licm_sink_dst(ins):
    ds = xa_air_inst_dsts(ins)
    if (pairp(ds) and (tail(ds) is None)):
        return head(ds)
    else:
        return None

# Box triple starting at insts[j] (see the section header): returns `(R . P)`, the box and its raw pointer, or nil.
def xa_air_opt_licm_sink_box_at(insts: list[Any], j: int, n: int):
    a = (None if (al_wrap((j + 3)) > n) else al_vec_ref(insts, j))
    ad = (None if (a is None) else xa_air_opt_licm_sink_dst(a))
    aa = (None if (ad is None) else xa_air_inst_args(a))
    if (not ((not (ad is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(a)), "l.alloc") and
        al_equal(str(xa_air_v_dst_type(ad)), "ptr") and
        (xa_air_inst_facts(a) is None) and
        al_num_eq(xa_list_len(aa), 2) and
        al_truthy(xa_air_opt_licm_sink_imm_is_p(head(aa), 16)) and
        al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(1, aa), 4312)))):
        return None
    else:
        p = xa_air_v_dst_name(ad)
        s = al_vec_ref(insts, al_wrap((j + 1)))
        sa = xa_air_inst_args(s)
        tg = al_vec_ref(insts, al_wrap((j + 2)))
        td = xa_air_opt_licm_sink_dst(tg)
        ta = xa_air_inst_args(tg)
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(s)), "l.store") and
            (xa_air_inst_dsts(s) is None) and
            al_num_eq(xa_list_len(sa), 4) and
            al_eq(xa_air_v_op_tag(head(sa)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(head(sa))), "f64") and
            al_truthy(xa_air_opt_licm_sink_var_is_p(nth(1, sa), p)) and
            al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(2, sa), 8)) and
            (not (td is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tg)), "l.tag") and
            al_equal(str(xa_air_v_dst_type(td)), "val") and
            al_num_eq(xa_list_len(ta), 2) and
            al_truthy(xa_air_opt_licm_sink_var_is_p(head(ta), p)) and
            al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(1, ta), 5))):
            return cons(xa_air_v_dst_name(td), p)
        else:
            return None

# True for an op that opens, closes or dispatches a region the sinking pass must not cross (`h.case`, catch, arena).
def xa_air_opt_licm_sink_bad_op_p(opstr):
    return al_or(
        string_eq_at(opstr, 0, "h.case"),
        lambda: al_or(string_eq_at(opstr, 0, "h.catch"), lambda: string_eq_at(opstr, 0, "h.arena"))
    )

# Adds every `ptr`-typed destination of dsts to pm (name -> defining block b).
def xa_air_opt_licm_sink_pdefs(dsts, b: int, pm):
    if (not pairp(dsts)):
        return pm
    elif al_equal(str(xa_air_v_dst_type(head(dsts))), "ptr"):
        return xa_air_opt_licm_sink_pdefs(tail(dsts), b, map_put(pm, xa_air_v_dst_name(head(dsts)), b))
    else:
        return xa_air_opt_licm_sink_pdefs(tail(dsts), b, pm)

# Scan of insts[i..n) of block b; st = `(cands bad pm)`: prepends `(R P b j)` for each box triple to cands, records
# `ptr` definitions in pm, and sets bad on a region op or a `young` fact.
def xa_air_opt_licm_sink_scan_insts(insts: list[Any], i: int, n: int, b: int, st):
    if ((i >= n) or al_truthy(nth(1, st))):
        return st
    else:
        ins = al_vec_ref(insts, i)
        opstr = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        bx = (
            xa_air_opt_licm_sink_box_at(insts, i, n)
            if al_truthy(xa_air_opt_licm_sink_alloc_op_p(opstr))
            else None
        )
        return xa_air_opt_licm_sink_scan_insts(insts, al_wrap((i + 1)), n, b, [
            (nth(0, st) if (bx is None) else cons([head(bx), tail(bx), b, i], nth(0, st))),
            al_or(
                (
                    (xa_air_opt_licm_sink_bad_op_p(opstr) if al_num_eq(al_at(opstr, 0), 104) else None)
                    if (al_len(opstr) > 2)
                    else None
                ),
                lambda: xa_air_opt_licm_tag_p(xa_air_inst_facts(ins), "young")
            ),
            xa_air_opt_licm_sink_pdefs(xa_air_inst_dsts(ins), b, nth(2, st))
        ])

# True for the `l.alloc` opcode, tested by length and third character before the string comparison.
def xa_air_opt_licm_sink_alloc_op_p(opstr):
    return (
        al_bool(al_num_eq(al_len(opstr), 7)) and
        (al_bool(al_num_eq(al_at(opstr, 2), 97)) and al_equal(opstr, "l.alloc"))
    )

# True when insts[i..n) hold a box triple (see xa-air-opt-licm-sink-box-at).
def xa_air_opt_licm_sink_has_box_insts_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return None
    elif (al_truthy(xa_air_opt_licm_sink_alloc_op_p(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))))) and
        (not (xa_air_opt_licm_sink_box_at(insts, i, n) is None))):
        return True
    else:
        return xa_air_opt_licm_sink_has_box_insts_p(insts, al_wrap((i + 1)), n)

# True when some block of blocks[b..nb) holds a box triple: the cheap gate before the full scan.
def xa_air_opt_licm_sink_has_box_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    elif al_truthy((
        lambda insts:
            xa_air_opt_licm_sink_has_box_insts_p(insts, 0, al_len(insts))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_opt_licm_sink_has_box_p(blocks, al_wrap((b + 1)), nb)

# True when a parameter list carries a `young` fact.
def xa_air_opt_licm_sink_young_params_p(ps):
    if (ps is None):
        return None
    elif al_truthy(xa_air_opt_licm_tag_p(xa_air_v_param_facts(head(ps)), "young")):
        return True
    else:
        return xa_air_opt_licm_sink_young_params_p(tail(ps))

# Function-wide scan of blocks[b..nb) (see xa-air-opt-licm-sink-scan-insts); block parameters add `ptr`
# definitions and `young` facts.
def xa_air_opt_licm_sink_scan(blocks: list[Any], b: int, nb: int, st):
    if ((b >= nb) or al_truthy(nth(1, st))):
        return st
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        insts = xa_air_blk_insts(blk)
        st1 = [nth(0, st), xa_air_opt_licm_sink_young_params_p(ps), xa_air_opt_licm_sink_pdefs(ps, b, nth(2, st))]
        return xa_air_opt_licm_sink_scan(blocks, al_wrap((b + 1)), nb, xa_air_opt_licm_sink_scan_insts(insts, 0, al_len(insts), b, st1))

# Operands naming the referents of the `len-of` facts of a fact list, prepended to acc.
def xa_air_opt_licm_sink_fact_ops(facts, acc):
    if (not pairp(facts)):
        return acc
    elif (pairp(head(facts)) and al_equal(str(head(head(facts))), "len-of") and pairp(tail(head(facts)))):
        return xa_air_opt_licm_sink_fact_ops(tail(facts), cons([sym("var"), nth(1, head(facts))], acc))
    else:
        return xa_air_opt_licm_sink_fact_ops(tail(facts), acc)

# Records the reads in block b of the names of `want` among operands ops (nested `blk-ref` and `sw-arm` arguments
# included) into um (name -> list of reading blocks), and flags a `ptr` of pm read outside its defining block.
# Returns `(um . bad)`.
def xa_air_opt_licm_sink_ops(ops, b: int, want, pm, um, bad):
    if (ops is None):
        return cons(um, bad)
    else:
        op = head(ops)
        if (not pairp(op)):
            return xa_air_opt_licm_sink_ops(tail(ops), b, want, pm, um, bad)
        elif al_eq(head(op), sym("var")):
            v = nth(1, op)
            return xa_air_opt_licm_sink_ops(tail(ops), b, want, pm, (map_put(um, v, cons(b, um.get(v))) if (v in want) else um), (bad if al_truthy(bad) else (al_bool((v in pm)) and al_bool((not al_equal(pm.get(v), b))))))
        elif al_eq(head(op), sym("blk-ref")):
            return xa_air_opt_licm_sink_ops(xa_rev_prepend(nth(2, op), tail(ops)), b, want, pm, um, bad)
        elif al_eq(head(op), sym("sw-arm")):
            return xa_air_opt_licm_sink_ops(cons(nth(2, op), tail(ops)), b, want, pm, um, bad)
        else:
            return xa_air_opt_licm_sink_ops(tail(ops), b, want, pm, um, bad)

# xa-air-opt-licm-sink-ops over the operands and `len-of` facts of insts[i..n) of block b; st = `(um . bad)`.
def xa_air_opt_licm_sink_use_insts(insts: list[Any], i: int, n: int, b: int, want, pm, st):
    if ((i >= n) or al_truthy(tail(st))):
        return st
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_licm_sink_use_insts(insts, al_wrap((i + 1)), n, b, want, pm, xa_air_opt_licm_sink_ops(xa_air_opt_licm_sink_fact_ops(xa_air_inst_facts(ins), xa_air_inst_args(ins)), b, want, pm, head(st), None))

# Reads of the `want` names over every block's parameter facts, instructions and terminator; st = `(um . bad)`.
def xa_air_opt_licm_sink_uses(blocks: list[Any], b: int, nb: int, want, pm, st):
    if ((b >= nb) or al_truthy(tail(st))):
        return st
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        st1 = xa_air_opt_licm_sink_use_insts(insts, 0, al_len(insts), b, want, pm, xa_air_opt_licm_sink_ops(xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), None), b, want, pm, head(st), None))
        st2 = (
            st1
            if (al_truthy(tail(st1)) or (term is None))
            else xa_air_opt_licm_sink_ops(xa_air_term_args(term), b, want, pm, head(st1), None)
        )
        return xa_air_opt_licm_sink_uses(blocks, al_wrap((b + 1)), nb, want, pm, st2)

# Operands naming the `len-of` referents of a parameter list's facts, prepended to acc.
def xa_air_opt_licm_sink_pfact_ops(ps, acc):
    if (ps is None):
        return acc
    else:
        return xa_air_opt_licm_sink_pfact_ops(tail(ps), xa_air_opt_licm_sink_fact_ops(xa_air_v_param_facts(head(ps)), acc))

# Nearest common dominator of block d and the blocks of us (all reachable), or -1.
def xa_air_opt_licm_sink_nca(d: int, us, idom, rn, fuel: int) -> int:
    if ((us is None) or (d < 0)):
        return d
    elif (xa_air_opt_rn_get(rn, head(us)) is None):
        return -1
    else:
        return xa_air_opt_licm_sink_nca(xa_air_opt_jt_isect(d, head(us), idom, rn, fuel), tail(us), idom, rn, fuel)

# True when a worklist walk over successors from wl reaches block d without entering block b: some cycle through d
# avoids b.
def xa_air_opt_licm_sink_cyc_p(wl, d: int, b: int, seen, blocks: list[Any], blkidx):
    if (wl is None):
        return None
    elif al_num_eq(head(wl), d):
        return True
    elif (al_num_eq(head(wl), b) or (head(wl) in seen)):
        return xa_air_opt_licm_sink_cyc_p(tail(wl), d, b, seen, blocks, blkidx)
    else:
        return xa_air_opt_licm_sink_cyc_p(xa_rev_prepend(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, head(wl)), blkidx, None), tail(wl)), d, b, map_put(seen, head(wl), True), blocks, blkidx)

# Sink target of box candidate c = `(R P b j)` under the use map um: the nearest common dominator D of R's reading
# blocks when P has exactly its store and tag reads, D lies strictly below b, D can take the box at its top (no raw
# pointer bits live there: D is not in the set unsafe, see xa-air-pwf-gc-unsafe), some hot path from b avoids
# D, and every cycle through D passes through b; else -1.
def xa_air_opt_licm_sink_target(c, um, idom, rn, blocks: list[Any], blkidx, fuel: int, unsafe) -> int:
    us = um.get(nth(0, c))
    b = nth(2, c)
    d = (
        -1
        if ((us is None) or
            (not al_truthy(xa_air_opt_licm_sink_ptr_ok_p(c, um))) or
            (xa_air_opt_rn_get(rn, head(us)) is None))
        else xa_air_opt_licm_sink_nca(head(us), tail(us), idom, rn, fuel)
    )
    if ((d < 0) or al_num_eq(d, b) or (xa_air_opt_rn_get(rn, b) is None) or (d in unsafe)):
        return -1
    elif (not al_truthy(xa_air_opt_jt_dom_p(b, d, idom, fuel))):
        return -1
    elif (not al_truthy(xa_air_opt_licm_sink_entry_ok_p(al_vec_ref(blocks, d), nth(0, c)))):
        return -1
    elif (not al_truthy(xa_air_opt_licm_sink_avoid_p(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), d, b, {}, blocks, blkidx))):
        return -1
    elif al_truthy(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, d), blkidx, None), d, b, {}, blocks, blkidx)):
        return -1
    else:
        return d

# True when the raw pointer of candidate c has exactly its two reads (the store and the tag), both in c's block.
def xa_air_opt_licm_sink_ptr_ok_p(c, um):
    pu = um.get(nth(1, c))
    return (
        al_bool(al_num_eq(xa_list_len(pu), 2)) and
        (al_bool(al_num_eq(head(pu), nth(2, c))) and al_bool(al_num_eq(nth(1, pu), nth(2, c))))
    )

# True when block blk can receive box r at its top: no parameter fact and no instruction of its pinned `h.refine`
# prefix reads r (the triple goes after that prefix).
def xa_air_opt_licm_sink_entry_ok_p(blk, r):
    insts = xa_air_blk_insts(blk)
    k = xa_air_opt_licm_sink_pfx(insts, 0, al_len(insts))
    w = map_put({}, r, True)
    return (
        al_bool(((head(xa_air_opt_licm_sink_ops(xa_air_opt_licm_sink_pfact_ops(xa_air_blk_params(blk), None), 0, w, {}, {}, None))).get(r) is None)) and
        al_bool(((head(xa_air_opt_licm_sink_use_insts(insts, 0, k, 0, w, {}, cons({}, None)))).get(r) is None))
    )

# True when some hot path from the successors wl of block b avoids block d and either returns to b or leaves the
# function through a `ret` or tail call: only then does moving b's box into d save allocations. `cold` blocks and
# paths ending in a trap do not count, since they rarely run; when every hot path from b passes through d, the box
# is still made on (nearly) every run of b, and moving it would only reorder the code.
def xa_air_opt_licm_sink_avoid_p(wl, d: int, b: int, seen, blocks: list[Any], blkidx):
    if (wl is None):
        return None
    elif al_num_eq(head(wl), b):
        return True
    elif (al_num_eq(head(wl), d) or (head(wl) in seen)):
        return xa_air_opt_licm_sink_avoid_p(tail(wl), d, b, seen, blocks, blkidx)
    else:
        blk = al_vec_ref(blocks, head(wl))
        ss = (
            None
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))
            else xa_air_opt_blk_succs_opt(blk, blkidx, None)
        )
        if ((ss is None) and
            (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))) and
            al_truthy(xa_air_opt_licm_sink_ret_p(blk))):
            return True
        else:
            return xa_air_opt_licm_sink_avoid_p(xa_rev_prepend(ss, tail(wl)), d, b, map_put(seen, head(wl), True), blocks, blkidx)

# True when a block leaves the function normally (`ret` or a tail call), not through a trap.
def xa_air_opt_licm_sink_ret_p(blk):
    term = xa_air_blk_term(blk)
    top = ("" if (term is None) else str(xa_air_term_op(term)))
    return (True if al_equal(top, "ret") else string_eq_at(top, 0, "tailcall"))

# rm (block -> index -> count of instructions removed from that index) with n instructions removed at block b, index i.
def xa_air_opt_licm_sink_rm_add(rm, b: int, i: int, n: int):
    return map_put(rm, b, map_put((lambda bm: ({} if (bm is None) else bm))(rm.get(b)), i, n))

# Targets of the candidates, in order: `(c . d)` with d the block c's box moves to, -2 when the box is deleted (each
# of its reads is a forwarded unboxing read, set fw, or it has none) and -1 when it stays.
def xa_air_opt_licm_sink_targets(cands, um, fw, idom, rn, blocks: list[Any], blkidx, fuel: int, unsafe, acc):
    if (cands is None):
        return reverse(acc)
    else:
        c = head(cands)
        r = nth(0, c)
        d = (-2 if (((r in fw) or (um.get(r) is None)) and al_truthy(xa_air_opt_licm_sink_ptr_ok_p(c, um))) else (-1 if (r in fw) else xa_air_opt_licm_sink_target(c, um, idom, rn, blocks, blkidx, fuel, unsafe)))
        return xa_air_opt_licm_sink_targets(tail(cands), um, fw, idom, rn, blocks, blkidx, fuel, unsafe, cons(cons(c, d), acc))

# Allocation index -> batch leader index of the coalesced allocation runs of insts (xa-air-opt-l-scan-coalesce): the
# allocations of one batch share one heap-limit check. An allocation outside every batch has no entry.
def xa_air_opt_licm_sink_leaders(insts: list[Any]):
    n = al_len(insts)
    return xa_air_opt_licm_sink_leaders_loop(0, n, xa_air_opt_l_scan_coalesce(insts, 0, n, -1, None, 0, None), -1, {})

# Tail-recursive walk backing xa-air-opt-licm-sink-leaders over the batch map bm (leader -> size, follower -> member).
def xa_air_opt_licm_sink_leaders_loop(i: int, n: int, bm, ld: int, acc):
    v = (None if ((bm is None) or (i >= n)) else bm.get(i))
    if (i >= n):
        return acc
    elif (v is None):
        return xa_air_opt_licm_sink_leaders_loop(al_wrap((i + 1)), n, bm, ld, acc)
    elif al_eq(v, sym("member")):
        return xa_air_opt_licm_sink_leaders_loop(al_wrap((i + 1)), n, bm, ld, map_put(acc, i, ld))
    else:
        return xa_air_opt_licm_sink_leaders_loop(al_wrap((i + 1)), n, bm, i, map_put(acc, i, i))

# Per-block maps of the targets tg: `(tm . lms)`, tm block -> allocation index -> target and lms block -> batch
# leaders (xa-air-opt-licm-sink-leaders).
def xa_air_opt_licm_sink_tmaps(tg, blocks: list[Any], tm, lms):
    if (tg is None):
        return cons(tm, lms)
    else:
        c = head(head(tg))
        b = nth(2, c)
        bm = tm.get(b)
        return xa_air_opt_licm_sink_tmaps(tail(tg), blocks, map_put(tm, b, map_put(({} if (bm is None) else bm), nth(3, c), tail(head(tg)))), (
            lms
            if (b in lms)
            else map_put(lms, b, xa_air_opt_licm_sink_leaders(xa_air_blk_insts(al_vec_ref(blocks, b))))
        ))

# Allocation indices among ks whose batch leader in lm is ld, prepended to acc.
def xa_air_opt_licm_sink_batch_of(ks, lm, ld: int, acc):
    if (ks is None):
        return acc
    elif al_num_eq(lm.get(head(ks)), ld):
        return xa_air_opt_licm_sink_batch_of(tail(ks), lm, ld, cons(head(ks), acc))
    else:
        return xa_air_opt_licm_sink_batch_of(tail(ks), lm, ld, acc)

# True when every allocation index of ks is a candidate box that is deleted or also moves to d (index -> target map bt).
def xa_air_opt_licm_sink_batch_with_p(ks, d: int, bt):
    if (ks is None):
        return True
    elif al_truthy((
        lambda x:
            (al_bool((not (x is None))) and (al_bool(al_num_eq(x, d)) or al_bool(al_num_eq(x, -2))))
    )(bt.get(head(ks)))):
        return xa_air_opt_licm_sink_batch_with_p(tail(ks), d, bt)
    else:
        return None

# True when block d surely runs less often than block b: d is `cold`, ends in a trap, or lies off every cycle while b
# is on one (a loop exit; every cycle through d would pass through b).
def xa_air_opt_licm_sink_colder_p(b: int, d: int, blocks: list[Any], blkidx):
    blk = al_vec_ref(blocks, d)
    return al_or(
        xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"),
        lambda: (
            True
            if ((xa_air_opt_blk_succs_opt(blk, blkidx, None) is None) and
                (not al_truthy(xa_air_opt_licm_sink_ret_p(blk))))
            else (
                al_bool((not al_truthy(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(blk, blkidx, None), d, -1, {}, blocks, blkidx))))
                if al_truthy(xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(al_vec_ref(blocks, b), blkidx, None), b, -1, {}, blocks, blkidx))
                else None
            )
        )
    )

# Batch rule for moving candidate c's box to d: kept when the box is not coalesced with another allocation of its
# block (leaders lm), when d surely runs less often (xa-air-opt-licm-sink-colder-p), or when its whole batch is deleted
# or moves to d (block target map bt). Otherwise the move would split the batch: the block keeps its heap-limit check
# and d pays a second one on each run that still takes it.
def xa_air_opt_licm_sink_batch_ok_p(c, d: int, lm, bt, blocks: list[Any], blkidx):
    ld = lm.get(nth(3, c))
    ks = (None if (ld is None) else xa_air_opt_licm_sink_batch_of(map_keys(lm), lm, ld, None))
    return (
        True
        if (tail(ks) is None)
        else al_or(
            xa_air_opt_licm_sink_colder_p(nth(2, c), d, blocks, blkidx),
            lambda: xa_air_opt_licm_sink_batch_with_p(ks, d, bt)
        )
    )

# Plan of the moves and deletions over the targets tg: `(rm . ins)`, rm removing each moved or deleted triple (see
# xa-air-opt-licm-sink-rm-add) and ins mapping each target block to its reversed list of arriving triples (allocation
# marks stripped), in candidate order; tms = `(tm . lms)` from xa-air-opt-licm-sink-tmaps.
def xa_air_opt_licm_sink_plan(tg, tms, blocks: list[Any], blkidx, rm, ins):
    if (tg is None):
        return cons(rm, ins)
    else:
        c = head(head(tg))
        d = tail(head(tg))
        b = nth(2, c)
        j = nth(3, c)
        if al_num_eq(d, -2):
            return xa_air_opt_licm_sink_plan(tail(tg), tms, blocks, blkidx, xa_air_opt_licm_sink_rm_add(rm, b, j, 3), ins)
        elif ((d < 0) or
            (not al_truthy(xa_air_opt_licm_sink_batch_ok_p(c, d, tail(tms).get(b), head(tms).get(b), blocks, blkidx)))):
            return xa_air_opt_licm_sink_plan(tail(tg), tms, blocks, blkidx, rm, ins)
        else:
            insts = xa_air_blk_insts(al_vec_ref(blocks, b))
            tri = [
                xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, j)),
                al_vec_ref(insts, al_wrap((j + 1))),
                al_vec_ref(insts, al_wrap((j + 2)))
            ]
            return xa_air_opt_licm_sink_plan(tail(tg), tms, blocks, blkidx, xa_air_opt_licm_sink_rm_add(rm, b, j, 3), map_put(ins, d, cons(tri, ins.get(d))))

# Number of leading pinned instructions (such as `h.refine`) of insts[i..n).
def xa_air_opt_licm_sink_pfx(insts: list[Any], i: int, n: int) -> int:
    if ((i < n) and al_truthy(xa_air_r1_pinned_inst_p(al_vec_ref(insts, i)))):
        return xa_air_opt_licm_sink_pfx(insts, al_wrap((i + 1)), n)
    else:
        return i

# insts[i..n), reversed onto acc, without the instructions bm (index -> count) removes and with the triples tris (in
# order) placed at index k (after the refinement prefix). Allocation marks are stripped for recoalescing.
def xa_air_opt_licm_sink_rw_insts(insts: list[Any], i: int, n: int, bm, k: int, tris, acc):
    cnt = (None if ((bm is None) or (i >= n)) else bm.get(i))
    if al_num_eq(i, k):
        return xa_air_opt_licm_sink_rw_insts(insts, i, n, bm, -1, None, xa_air_opt_licm_sink_push_tris(tris, acc))
    elif (i >= n):
        return acc
    elif (not (cnt is None)):
        return xa_air_opt_licm_sink_rw_insts(insts, al_wrap((i + cnt)), n, bm, k, tris, acc)
    else:
        return xa_air_opt_licm_sink_rw_insts(insts, al_wrap((i + 1)), n, bm, k, tris, cons(xa_air_opt_l_clear_batch_inst(al_vec_ref(insts, i)), acc))

# Prepends the instructions of the triples tris, in order, to the reversed list acc.
def xa_air_opt_licm_sink_push_tris(tris, acc):
    if (tris is None):
        return acc
    else:
        t3 = head(tris)
        return xa_air_opt_licm_sink_push_tris(tail(tris), cons(nth(2, t3), cons(nth(1, t3), cons(nth(0, t3), acc))))

# Rewritten block: the instructions bm removes dropped, arriving triples placed after its refinement prefix, and its
# allocation batches recomputed.
def xa_air_opt_licm_sink_rw_blk(blk, bm, tris):
    insts = xa_air_blk_insts(blk)
    n = al_len(insts)
    k = (-1 if (tris is None) else xa_air_opt_licm_sink_pfx(insts, 0, n))
    ni = xa_air_list_to_vec(reverse(xa_air_opt_licm_sink_rw_insts(insts, 0, n, bm, k, tris, None)))
    return head(xa_air_opt_l_coalesce_blk(
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ni,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )
    ))

# Applies `(rm . ins)` to blocks[b..nb): only the blocks losing or gaining instructions change.
def xa_air_opt_licm_sink_apply(blocks: list[Any], b: int, nb: int, rm, ins, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        bm = rm.get(b)
        tris = reverse(ins.get(b))
        return xa_air_opt_licm_sink_apply(blocks, al_wrap((b + 1)), nb, rm, ins, cons(
            (
                xa_air_opt_licm_sink_rw_blk(blk, bm, tris)
                if ((not (bm is None)) or (not (tris is None)))
                else blk
            ),
            acc
        ))

# Name set of the boxes and raw pointers of the candidates.
def xa_air_opt_licm_sink_want(cands, acc):
    if (cands is None):
        return acc
    else:
        return xa_air_opt_licm_sink_want(tail(cands), map_put(map_put(acc, nth(0, head(cands)), True), nth(1, head(cands)), True))

# Box -> raw payload operand map of the candidates whose stored value is an SSA variable.
def xa_air_opt_licm_sink_xmap(cands, blocks: list[Any], acc):
    if (cands is None):
        return acc
    else:
        c = head(cands)
        x = nth(
            3,
            xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(2, c))), al_wrap((nth(3, c) + 1))))
        )
        return xa_air_opt_licm_sink_xmap(tail(cands), blocks, (map_put(acc, nth(0, c), x) if al_eq(xa_air_v_op_tag(x), sym("var")) else acc))

# Box R of xm an instruction unboxes, `(= (U f64) (l.load (type f64) R (i 3)))` (or `l.load.imm`), or nil.
def xa_air_opt_licm_sink_unbox_of(ins, xm):
    ds = xa_air_opt_licm_sink_dst(ins)
    args = (None if (ds is None) else xa_air_inst_args(ins))
    op = ("" if (ds is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
    if ((al_equal(op, "l.load") or al_equal(op, "l.load.imm")) and
        al_equal(str(xa_air_v_dst_type(ds)), "f64") and
        al_num_eq(xa_list_len(args), 3) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(head(args))), "f64") and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
        al_truthy(xa_air_opt_licm_sink_imm_is_p(nth(2, args), 3)) and
        (xa_air_v_op_arg1(nth(1, args)) in xm)):
        return xa_air_v_op_arg1(nth(1, args))
    else:
        return None

# Unboxing-read scan of insts[i..n) of block b: prepends `(R U b i)` to acc for each read U of a box R of xm.
def xa_air_opt_licm_sink_fwd_insts(insts: list[Any], i: int, n: int, b: int, xm, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        r = xa_air_opt_licm_sink_unbox_of(ins, xm)
        return xa_air_opt_licm_sink_fwd_insts(insts, al_wrap((i + 1)), n, b, xm, (acc if (r is None) else cons([r, xa_air_v_dst_name(xa_air_opt_licm_sink_dst(ins)), b, i], acc)))

# xa-air-opt-licm-sink-fwd-insts over blocks[b..nb).
def xa_air_opt_licm_sink_fwd(blocks: list[Any], b: int, nb: int, xm, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_opt_licm_sink_fwd(blocks, al_wrap((b + 1)), nb, xm, xa_air_opt_licm_sink_fwd_insts(insts, 0, al_len(insts), b, xm, acc))

# Number of reads of each box among the unboxing reads rs, as a box -> count map.
def xa_air_opt_licm_sink_fwd_counts(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_air_opt_licm_sink_fwd_counts(tail(rs), map_put(acc, head(head(rs)), (lambda k: (1 if (k is None) else al_wrap((k + 1))))(acc.get(head(head(rs))))))

# Forwarding plan over the unboxing reads rs: `(fw subst rm)`. A box every read of which (per the use map um) is an
# unboxing read joins fw; each of its reads is removed in rm and its result maps to the raw payload in subst (exact:
# the box is immutable and holds those very bits), so the box itself becomes dead. A box with any other read keeps its
# reads: forwarding them would only stretch the raw value's live range, across calls included.
def xa_air_opt_licm_sink_fwd_plan(rs, cnt, um, xm, st):
    if (rs is None):
        return st
    else:
        r = head(rs)
        box = nth(0, r)
        return xa_air_opt_licm_sink_fwd_plan(tail(rs), cnt, um, xm, (
            [
                map_put(nth(0, st), box, True),
                map_put(nth(1, st), nth(1, r), xm.get(box)),
                xa_air_opt_licm_sink_rm_add(nth(2, st), nth(2, r), nth(3, r), 1)
            ]
            if al_num_eq(cnt.get(box), xa_list_len(um.get(box)))
            else st
        ))

# Candidates whose raw pointer has exactly its store and tag reads (xa-air-opt-licm-sink-ptr-ok-p) and whose payload
# is not tainted: only such a box holds its payload for good and has no alias, so it may move, die or be forwarded.
def xa_air_opt_licm_sink_clean_cands(cands, um, tm, blocks: list[Any], acc):
    if (cands is None):
        return reverse(acc)
    else:
        c = head(cands)
        x = nth(
            3,
            xa_air_inst_args(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(2, c))), al_wrap((nth(3, c) + 1))))
        )
        return xa_air_opt_licm_sink_clean_cands(tail(cands), um, tm, blocks, (
            cons(c, acc)
            if (al_truthy(xa_air_opt_licm_sink_ptr_ok_p(c, um)) and
                (not al_truthy(xa_air_pwf_gc_tainted_opnd_p(x, tm))))
            else acc
        ))

# Analysis and rewrite of a function with box candidates (see the section header). Only clean candidates count
# (xa-air-opt-licm-sink-clean-cands); memo edges that need not carry a box pass nil (xa-air-pwf-memo-run), then
# xa-air-opt-licm-sink-finish forwards, deletes and moves boxes. No new allocation lands where raw pointer bits are
# live (xa-air-pwf-gc-unsafe).
def xa_air_opt_licm_sink_run(fn, blocks0: list[Any], nb: int, cands0, pm):
    blkidx = xa_air_fn_blkidx(fn)
    us0 = xa_air_opt_licm_sink_uses(blocks0, 0, nb, xa_air_opt_licm_sink_want(cands0, {}), pm, cons({}, None))
    if al_truthy(tail(us0)):
        return fn
    else:
        valtbl = xa_air_fn_valtbl(fn)
        pri = xa_air_opt_blks_pri(blocks0, blkidx)
        tm = xa_air_pwf_gc_taint(blocks0, nb, xa_air_pwf_gc_np_blks(blocks0, 0, nb, {}), valtbl, blkidx, {})
        unsafe = ({} if al_num_eq(al_len(tm), 0) else xa_air_pwf_gc_unsafe(nth(1, pri), blocks0, blkidx, tm))
        cands = xa_air_opt_licm_sink_clean_cands(cands0, head(us0), tm, blocks0, None)
        blocks = (
            blocks0
            if (cands is None)
            else xa_air_pwf_memo_run(blocks0, nb, cands, blkidx, valtbl, unsafe)
        )
        us = (
            us0
            if al_eq(blocks, blocks0)
            else xa_air_opt_licm_sink_uses(blocks, 0, nb, xa_air_opt_licm_sink_want(cands, {}), pm, cons({}, None))
        )
        if ((cands is None) or al_truthy(tail(us))):
            return fn
        else:
            return xa_air_opt_licm_sink_finish(fn, blocks, al_bool((not al_eq(blocks, blocks0))), nb, cands, head(us), pri, unsafe)

# Rewrite stage of xa-air-opt-licm-sink-run over blocks (memo edges already applied, memo-p when that changed
# them) and the use map um: a box read only by unboxing reads is deleted with its reads forwarded to the raw payload
# (xa-air-opt-licm-sink-fwd-plan), then the other boxes are deleted (no read) or moved. The rewrite is kept only when
# every reachable use is still dominated by its definition (xa-air-opt-loop-fn-ok-p, a structural net).
def xa_air_opt_licm_sink_finish(fn, blocks: list[Any], memo_p, nb: int, cands, um, pri, unsafe):
    blkidx = xa_air_fn_blkidx(fn)
    xm = xa_air_opt_licm_sink_xmap(cands, blocks, {})
    rs = xa_air_opt_licm_sink_fwd(blocks, 0, nb, xm, None)
    fp = xa_air_opt_licm_sink_fwd_plan(rs, xa_air_opt_licm_sink_fwd_counts(rs, {}), um, xm, [{}, {}, {}])
    rn = xa_air_opt_build_rpo_num(nth(1, pri), 0, {})
    tg = xa_air_opt_licm_sink_targets(cands, um, nth(0, fp), nth(2, pri), rn, blocks, blkidx, al_wrap((nb + 2)), unsafe, None)
    pl = xa_air_opt_licm_sink_plan(tg, xa_air_opt_licm_sink_tmaps(tg, blocks, {}, {}), blocks, blkidx, nth(2, fp), {})
    if (al_num_eq(al_len(head(pl)), 0) and (not al_truthy(memo_p))):
        return fn
    else:
        nfn = xa_air_opt_rebuild_fn_bi(
            fn,
            xa_air_opt_apply_subst_blks(
                xa_air_opt_licm_sink_apply(blocks, 0, nb, head(pl), tail(pl), None),
                0,
                nb,
                nth(1, fp),
                None
            ),
            blkidx
        )
        if al_truthy(xa_air_opt_loop_fn_ok_p(nfn)):
            return nfn
        else:
            return fn

# Public cold-path `f64` box sinking over one function (see the section header): returns the rewritten function,
# or fn itself when it is not `loop-opt`, has no box triple, or nothing changes.
def xa_air_opt_licm_sink_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    st = (
        None
        if ((nb <= 1) or
            (xa_air_fn_blkidx(fn) is None) or
            (not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))) or
            (not al_truthy(xa_air_opt_licm_sink_has_box_p(blocks, 0, nb))))
        else xa_air_opt_licm_sink_scan(blocks, 0, nb, [None, None, {}])
    )
    if ((st is None) or
        (nth(0, st) is None) or
        al_truthy(nth(1, st)) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        return xa_air_opt_licm_sink_run(fn, blocks, nb, reverse(nth(0, st)), nth(2, st))

# Self-test assertion: nil on pass, the check name on failure.
def xa_air_opt_licm_st_check(ok, name):
    if al_truthy(ok):
        return None
    else:
        return name

# Failing check names of a self-test result list, in order.
def xa_air_opt_licm_st_fails(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (head(xs) is None):
        return xa_air_opt_licm_st_fails(tail(xs), acc)
    else:
        return xa_air_opt_licm_st_fails(tail(xs), cons(head(xs), acc))

# Function record named `fname` in a module's function list, or nil.
def xa_air_opt_licm_st_find_fn_loop(fns, fname):
    if (fns is None):
        return None
    elif al_equal(xa_air_fn_name(head(fns)), fname):
        return head(fns)
    else:
        return xa_air_opt_licm_st_find_fn_loop(tail(fns), fname)

# Function record named `fname` in an AIR module, or nil.
def xa_air_opt_licm_st_find_fn(mod, fname):
    return xa_air_opt_licm_st_find_fn_loop(xa_air_mod_funcs(mod), fname)

# True when an instruction vector defines `dn`.
def xa_air_opt_licm_st_insts_def_p(insts, i: int, n: int, dn):
    if (i >= n):
        return None
    elif al_truthy(xa_air_opt_licm_param_has_p(xa_air_inst_dsts(al_vec_ref(insts, i)), dn)):
        return True
    else:
        return xa_air_opt_licm_st_insts_def_p(insts, al_wrap((i + 1)), n, dn)

# Name of the block defining SSA value `dn` (parameter or instruction) among blocks `b..nb-1`, or nil.
def xa_air_opt_licm_st_def_loop(blocks, b: int, nb: int, dn):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        if (al_truthy(xa_air_opt_licm_param_has_p(xa_air_blk_params(blk), dn)) or
            al_truthy(xa_air_opt_licm_st_insts_def_p(insts, 0, al_len(insts), dn))):
            return xa_air_blk_name(blk)
        else:
            return xa_air_opt_licm_st_def_loop(blocks, al_wrap((b + 1)), nb, dn)

# Name of the block defining SSA value `dn` in a function, or nil.
def xa_air_opt_licm_st_def_blk(fn, dn):
    blocks = xa_air_fn_blocks(fn)
    return xa_air_opt_licm_st_def_loop(blocks, 0, al_len(blocks), dn)

# Positive fixtures: simple, entry-header, nested, constant-divisor, header-load and fixnum-bits hoisting.
def xa_air_opt_licm_st_pos_src():
    return ("  (func licm_simple ((n i64) (k i64)) -> (i64)\n" + "    (attrs (effects trap div))\n" + "    (block entry ((n i64) (k i64))\n" + "      (= (k3 i64) (l.mul k (i 3)))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (kk i64) (l.mul k (i 7)))\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (t1 i64) (l.add kk k3))\n" + "      (= (q5 i64) (l.sdiv t1 (i 5)))\n" + "      (= (t2 i64) (l.add acc q5))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 t2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_entry ((i i64) (n i64) (a i64) (acc i64)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((i i64) (n i64) (a i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (a2 i64) (l.mul a a))\n" + "      (= (a3 i64) (l.add a2 (i 5)))\n" + "      (= (s i64) (l.add acc a3))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (entry i2 n a s)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_nested ((n i64) (m i64) (k i64)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((n i64) (m i64) (k i64))\n" + "      (jump (oh (i 0) (i 0))))\n" + "    (block oh ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c opre done))\n" + "    (block opre ()\n" + "      (jump (ih (i 0) acc)))\n" + "    (block ih ((j i64) (acc2 i64)) (attrs loop-header)\n" + "      (= (c2 b1) (l.lt j m))\n" + "      (br c2 ibody olatch))\n" + "    (block ibody ()\n" + "      (= (kk i64) (l.mul k (i 9)))\n" + "      (= (ik i64) (l.mul i kk))\n" + "      (= (s i64) (l.add acc2 ik))\n" + "      (= (j2 i64) (l.add j (i 1)))\n" + "      (jump (ih j2 s)))\n" + "    (block olatch ()\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (oh i2 acc2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_load ((p ptr) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((p ptr) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (ln i64) (l.load (type i64) p (i 8)))\n" + "      (= (q ptr) (l.ptr.add p (i 16)))\n" + "      (= (c b1) (l.lt i ln))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (w i64) (l.load (type i64) q (i 0)))\n" + "      (= (s i64) (l.add acc w))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 s)))\n" + "    (block done ()\n" + "      (ret acc)))\n")

# Negative fixtures: guarded/zero division, loads across a store or call, missing preheader, GC-moved pointer bits.
def xa_air_opt_licm_st_neg_src():
    return ("  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n" + "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n" + "  (func licm_div ((n i64) (d i64)) -> (i64)\n" + "    (attrs (effects trap div))\n" + "    (block entry ((n i64) (d i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c chk done))\n" + "    (block chk ()\n" + "      (= (nz b1) (l.ne d (i 0)))\n" + "      (br nz dv skip))\n" + "    (block dv ()\n" + "      (= (qd i64) (l.sdiv n d))\n" + "      (= (q0 i64) (l.sdiv n (i 0)))\n" + "      (= (s i64) (l.add qd q0))\n" + "      (jump (lt s)))\n" + "    (block skip ()\n" + "      (jump (lt acc)))\n" + "    (block lt ((a2 i64))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_store ((p ptr) (n i64)) -> (i64)\n" + "    (attrs (effects read write div))\n" + "    (block entry ((p ptr) (n i64))\n" + "      (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (ln i64) (l.load (type i64) p (i 8)))\n" + "      (= (c b1) (l.lt i ln))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (l.store (type i64) p (i 8) i)\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2)))\n" + "    (block done ()\n" + "      (ret i)))\n" + "  (func licm_call ((x val) (fx val (fix)) (n i64)) -> (i64)\n" + "    (attrs (effects read alloc move hp trap div))\n" + "    (block entry ((x val) (fx val (fix)) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (ln i64) (l.load (type i64) x (i 7)))\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (xb i64) (l.val.bits x))\n" + "      (= (xm i64) (l.and xb (i 4095)))\n" + "      (= (fb i64) (l.val.bits fx))\n" + "      (= (fm i64) (l.sar fb (i 3)))\n" + "      (= (r val) (call helper x))\n" + "      (= (s1 i64) (l.add acc xm))\n" + "      (= (s2 i64) (l.add s1 fm))\n" + "      (= (s i64) (l.add s2 ln))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 s)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_nopre ((n i64) (k i64) (f b1)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((n i64) (k i64) (f b1))\n" + "      (br f a b))\n" + "    (block a ()\n" + "      (jump (hdr (i 0))))\n" + "    (block b ()\n" + "      (jump (hdr (i 1))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (kk i64) (l.mul k (i 7)))\n" + "      (= (i2 i64) (l.add i kk))\n" + "      (= (c b1) (l.lt i2 n))\n" + "      (br c (hdr i2) done))\n" + "    (block done ()\n" + "      (ret i)))\n")

# Round-2 regression fixtures: narrow divisors that truncate to zero, a hoisted `len-of` fact whose referent is a
# free re-tag, and an all-immediate header load ahead of a variable header load.
def xa_air_opt_licm_st_r2_src():
    return ("  (func licm_divw ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64)) -> (i64)\n" + "    (attrs (effects trap div))\n" + "    (block entry ((x8 i8) (x16 i16) (x32 i32) (x64 i64) (n i64))\n" + "      (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (q8 i8) (l.sdiv x8 (i 256)))\n" + "      (= (q16 i16) (l.udiv x16 (i 65536)))\n" + "      (= (q32 i32) (l.srem x32 (i 4294967296)))\n" + "      (= (q8n i8) (l.urem x8 (i -256)))\n" + "      (= (q8ok i8) (l.sdiv x8 (i 3)))\n" + "      (= (q64ok i64) (l.sdiv x64 (i 4294967296)))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2)))\n" + "    (block done ()\n" + "      (ret i)))\n" + "  (func licm_lenof ((x val) (k i64) (n i64)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((x val) (k i64) (n i64))\n" + "      (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (xb i64) (l.val.bits x))\n" + "      (= (y i64) (l.and k (i 7)) (facts (len-of xb)))\n" + "      (= (i2 i64) (l.add i y))\n" + "      (jump (hdr i2)))\n" + "    (block done ()\n" + "      (ret i)))\n" + "  (func licm_ldimm ((p ptr) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((p ptr) (n i64))\n" + "      (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header)\n" + "      (= (g i64) (l.load (type i64) (data licm_d) (i 0)))\n" + "      (= (ln i64) (l.load (type i64) p (i 8)))\n" + "      (= (c b1) (l.lt i ln))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2)))\n" + "    (block done ()\n" + "      (ret i)))\n")

# Round-3 fixtures: `f64` constants moved on their own (and kept in loops with calls), merged duplicates, length
# words of packed vectors and strings moved from body blocks (kept across hot calls and for non-length offsets), and
# a register-pressure-bound loop whose optional length load stays.
def xa_air_opt_licm_st_r3_src():
    return ("  (func licm_fc ((n i64) (x f64)) -> (f64)\n" + "    (attrs (effects div))\n" + "    (block entry ((n i64) (x f64))\n" + "      (jump (hdr (i 0) x)))\n" + "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (a1 f64) (l.fmul acc k1))\n" + "      (= (c2 b1) (l.lt i (i 7)))\n" + "      (br c2 two (lt a1)))\n" + "    (block two ()\n" + "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (a2 f64) (l.fadd a1 k2))\n" + "      (jump (lt a2)))\n" + "    (block lt ((a3 f64))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a3)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_fc_call ((n i64) (v val) (x f64)) -> (f64)\n" + "    (attrs (effects read alloc move hp trap div))\n" + "    (block entry ((n i64) (v val) (x f64))\n" + "      (jump (hdr (i 0) x)))\n" + "    (block hdr ((i i64) (acc f64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (kc f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (a1 f64) (l.fmul acc kc))\n" + "      (= (r val) (call helper v))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a1)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_len ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((v val ((kind f64-vec))) (s val ((kind string))) (w val ((kind f64-vec))) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (lv i64) (l.load (type i64) v (i 3)))\n" + "      (= (ls i64) (l.load (type i64) s (i 6)))\n" + "      (= (dw i64) (l.load (type i64) w (i 11)))\n" + "      (= (t1 i64) (l.add lv ls))\n" + "      (= (t2 i64) (l.add t1 dw))\n" + "      (= (a2 i64) (l.add acc t2))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func licm_len_call ((v val ((kind f64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read alloc move hp trap div))\n" + "    (block entry ((v val ((kind f64-vec))) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (lc i64) (l.load (type i64) v (i 3)))\n" + "      (= (r val) (call helper v))\n" + "      (= (a2 i64) (l.add acc lc))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + xa_air_opt_licm_st_press_src())

# A loop carrying nine `i64` values next to an invariant vector: its optional length load would push the GP pressure
# past the cap (xa-air-opt-licm-gp-cap), so it stays in the body.
def xa_air_opt_licm_st_press_src():
    return ("  (func licm_press ((v val ((kind f64-vec))) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((v val ((kind f64-vec))) (n i64))\n" + "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n" + "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n" + "      (= (cc b1) (l.lt i n))\n" + "      (br cc body done))\n" + "    (block body ()\n" + "      (= (lp i64) (l.load (type i64) v (i 3)))\n" + "      (= (b2 i64) (l.add b lp))\n" + "      (= (c2 i64) (l.add c b))\n" + "      (= (d2 i64) (l.add d c))\n" + "      (= (e2 i64) (l.add e d))\n" + "      (= (f2 i64) (l.add f e))\n" + "      (= (g2 i64) (l.add g f))\n" + "      (= (h2 i64) (l.add h g))\n" + "      (= (j2 i64) (l.add j h))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n" + "    (block done ()\n" + "      (ret j)))\n")

# Round-3 checks over the transformed module `m`.
def xa_air_opt_licm_st_r3_checks(m):
    fc = xa_air_opt_licm_st_find_fn(m, "licm_fc")
    return [
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_fc", "k1", "entry"), "licm-fconst-hoisted"),
        xa_air_opt_licm_st_check((al_bool((not (fc is None))) and al_bool((xa_air_opt_licm_st_def_blk(fc, "k2") is None))), "licm-fconst-merged"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_fc_call", "kc", "body"), "licm-fconst-call-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len", "lv", "entry"), "licm-vlen-late"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len", "ls", "entry"), "licm-slen-late"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len", "dw", "body"), "licm-vdata-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len", "t1", "entry"), "licm-vlen-user"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_len_call", "lc", "body"), "licm-vlen-hot-call"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_press", "lp", "body"), "licm-budget-keeps")
    ]

# Round-4 fixtures (budget drops and `len-of` facts): a moved instruction whose only link to a length load the
# budget leaves in the loop is a `(len-of ..)` fact, once under register pressure and once in a loop over the size
# bound; and an `f64` constant whose merged duplicate a moved addition reads, under FP pressure.
def xa_air_opt_licm_st_r4_src():
    return ("  (func licm_press_lenof ((v val ((kind string))) (k i64) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((v val ((kind string))) (k i64) (n i64))\n" + "      (jump (hdr (i 0) (i 1) (i 2) (i 3) (i 4) (i 5) (i 6) (i 7) (i 8))))\n" + "    (block hdr ((i i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64) (h i64) (j i64)) (attrs loop-header)\n" + "      (= (cc b1) (l.lt i n))\n" + "      (br cc body done))\n" + "    (block body ()\n" + "      (= (lp i64) (l.load (type i64) v (i 6)))\n" + "      (= (y i64) (l.add k (i 7)) (facts (len-of lp)))\n" + "      (= (b2 i64) (l.add b lp))\n" + "      (= (c2 i64) (l.add c y))\n" + "      (= (d2 i64) (l.add d c))\n" + "      (= (e2 i64) (l.add e d))\n" + "      (= (f2 i64) (l.add f e))\n" + "      (= (g2 i64) (l.add g f))\n" + "      (= (h2 i64) (l.add h g))\n" + "      (= (j2 i64) (l.add j h))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 b2 c2 d2 e2 f2 g2 h2 j2)))\n" + "    (block done ()\n" + "      (ret j)))\n" + "  (func licm_big_lenof ((v val ((kind f64-vec))) (k i64) (n i64)) -> (i64)\n" + "    (attrs (effects read div))\n" + "    (block entry ((v val ((kind f64-vec))) (k i64) (n i64))\n" + "      (jump (hdr (i 0) (i 0))))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (cc b1) (l.lt i n))\n" + "      (br cc body done))\n" + "    (block body ()\n" + "      (= (lq i64) (l.load (type i64) v (i 3)))\n" + "      (= (yq i64) (l.add k (i 7)) (facts (len-of lq)))\n" + "      (= (a2 i64) (l.add acc yq))\n" + "      (jump (c0)))\n" + xa_air_opt_licm_st_chain(0, 65, "") + "    (block c65 ()\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + xa_air_opt_licm_st_fdup_src())

# Blocks `c<k>` .. `c<n-1>` of a straight chain, each jumping to the next (so `c<n>` closes it).
def xa_air_opt_licm_st_chain(k: int, n: int, acc):
    if (k >= n):
        return acc
    else:
        return xa_air_opt_licm_st_chain(al_wrap((k + 1)), n, (acc + "    (block c" + str(k) + " ()\n      (jump (c" + str(al_wrap((k + 1))) + ")))\n"))

# Nine `f64` values carried around a loop that reads a constant twice: once by itself, once through an invariant
# addition; the merged constant is read by a moved instruction, so it is not an optional move.
def xa_air_opt_licm_st_fdup_src():
    return ("  (func licm_fdup ((x f64) (n i64)) -> (f64)\n" + "    (attrs (effects div))\n" + "    (block entry ((x f64) (n i64))\n" + "      (jump (hdr (i 0) x x x x x x x x x)))\n" + "    (block hdr ((i i64) (p0 f64) (p1 f64) (p2 f64) (p3 f64) (p4 f64) (p5 f64) (p6 f64) (p7 f64) (p8 f64))\n" + "      (attrs loop-header)\n" + "      (= (cc b1) (l.lt i n))\n" + "      (br cc body done))\n" + "    (block body ()\n" + "      (= (k1 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (q0 f64) (l.fmul p0 k1))\n" + "      (= (k2 f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (fa f64) (l.fadd x k2))\n" + "      (= (q1 f64) (l.fadd p1 fa))\n" + "      (= (q2 f64) (l.fadd p2 p1))\n" + "      (= (q3 f64) (l.fadd p3 p2))\n" + "      (= (q4 f64) (l.fadd p4 p3))\n" + "      (= (q5 f64) (l.fadd p5 p4))\n" + "      (= (q6 f64) (l.fadd p6 p5))\n" + "      (= (q7 f64) (l.fadd p7 p6))\n" + "      (= (q8 f64) (l.fadd p8 p7))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 q0 q1 q2 q3 q4 q5 q6 q7 q8)))\n" + "    (block done ()\n" + "      (ret p8)))\n" + xa_air_opt_licm_st_cstr_src())

# Round-4 checks over the transformed module `m`.
def xa_air_opt_licm_st_r4_checks(m):
    return [
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_press_lenof", "lp", "body"), "licm-press-lenof-victim"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_press_lenof", "y", "body"), "licm-press-lenof-fact"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_big_lenof", "lq", "body"), "licm-big-lenof-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_big_lenof", "yq", "body"), "licm-big-lenof-fact"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_fdup", "fa", "entry"), "licm-fdup-merged-need"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_cstr_ok", "b", "pre"), "licm-cstr-ok-hoists"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_cstr_both", "b", "body"), "licm-cstr-both-arms-stays"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_cstr_pre0", "b", "body"), "licm-cstr-pre0-stays")
    ]

# AIR-L GVN fixtures for arithmetic: a duplicate untag in one block, a dominating add reused by a later block, a
# duplicate kept across a call (raw bits die at a barrier), a pre-loop untag recomputed inside a loop and an untag a
# `cold` block recomputes rather than stretching the hot one across the hot path.
def xa_air_opt_licm_st_gvn_src():
    return ("(air-module licm_gvn_st (attrs privileged)\n" + "  (func helper ((x val)) -> (val) (attrs (effects alloc move hp) (caps))\n" + "    (block entry ((x val)) (= (c val) (h.cons x x)) (ret c)))\n" + "  (func g_dup ((x i64) (f b1)) -> (i64)\n" + "    (block entry ((x i64) (f b1))\n" + "      (= (s1 i64) (l.sar x (i 3)))\n" + "      (= (s2 i64) (l.sar x (i 3)))\n" + "      (= (a1 i64) (l.add x (i 8)))\n" + "      (= (m i64) (l.mul s1 s2))\n" + "      (br f yes no))\n" + "    (block yes ()\n" + "      (= (a2 i64) (l.add x (i 8)))\n" + "      (= (r1 i64) (l.add a2 m))\n" + "      (ret r1))\n" + "    (block no ()\n" + "      (= (r2 i64) (l.add a1 m))\n" + "      (ret r2)))\n" + "  (func g_call ((x i64) (v val)) -> (i64)\n" + "    (attrs (effects alloc move hp trap))\n" + "    (block entry ((x i64) (v val))\n" + "      (= (s1 i64) (l.shl x (i 3)))\n" + "      (= (r val) (call helper v))\n" + "      (= (s2 i64) (l.shl x (i 3)))\n" + "      (= (tt i64) (l.add s1 s2))\n" + "      (ret tt)))\n" + "  (func g_loop ((x i64) (n i64)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((x i64) (n i64))\n" + "      (= (s0 i64) (l.sar x (i 2)))\n" + "      (jump (hdr (i 0) s0)))\n" + "    (block hdr ((i i64) (acc i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (s3 i64) (l.sar x (i 2)))\n" + "      (= (a2 i64) (l.xor acc s3))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump (hdr i2 a2)))\n" + "    (block done ()\n" + "      (ret acc)))\n" + "  (func g_cold ((x i64) (f b1)) -> (i64)\n" + "    (block entry ((x i64) (f b1))\n" + "      (= (s1 i64) (l.sar x (i 3)))\n" + "      (= (n1 i64) (l.neg x))\n" + "      (= (f1 f64) (l.cvt.f64.i64 x))\n" + "      (br f hot slow))\n" + "    (block hot ()\n" + "      (= (h1 i64) (l.cvt.i64.f64 f1))\n" + "      (= (h2 i64) (l.add s1 n1))\n" + "      (= (h3 i64) (l.add h2 h1))\n" + "      (ret h3))\n" + "    (block slow () (attrs cold)\n" + "      (= (s2 i64) (l.sar x (i 3)))\n" + "      (= (n2 i64) (l.neg x))\n" + "      (= (f2 f64) (l.cvt.f64.i64 x))\n" + "      (= (k2 i64) (l.cvt.i64.f64 f2))\n" + "      (= (r1 i64) (l.add s2 n2))\n" + "      (= (r i64) (l.add r1 k2))\n" + "      (ret r))))\n")

# Runs the GVN fixtures through the AIR-L pipeline: returns failing check names (nil on success).
def xa_air_opt_licm_gvn_selftest():
    pr = xa_air_parse_str(xa_air_opt_licm_st_gvn_src())
    lr = (pr if al_truthy(xa_air_err_p(pr)) else xa_air_opt_l_mod(tail(pr)))
    m = (None if al_truthy(xa_air_err_p(lr)) else tail(lr))
    v = (None if (m is None) else head(xa_air_verify_mod_opts(m, True)))
    fd = (None if (m is None) else xa_air_opt_licm_st_find_fn(m, "g_dup"))
    fc = (None if (m is None) else xa_air_opt_licm_st_find_fn(m, "g_call"))
    fl = (None if (m is None) else xa_air_opt_licm_st_find_fn(m, "g_loop"))
    fk = (None if (m is None) else xa_air_opt_licm_st_find_fn(m, "g_cold"))
    if (m is None):
        return ["gvn-arith-parse"]
    else:
        return xa_air_opt_licm_st_fails([
            xa_air_opt_licm_st_check(al_bool((not (v is None))), "gvn-arith-verify"),
            xa_air_opt_licm_st_check((al_bool((not (fd is None))) and al_bool(al_num_eq(xa_air_opt_st_count_op(fd, "l.sar"), 1))), "gvn-arith-same-blk"),
            xa_air_opt_licm_st_check((al_bool((not (fd is None))) and al_bool((xa_air_opt_licm_st_def_blk(fd, "a2") is None))), "gvn-arith-dom"),
            xa_air_opt_licm_st_check((al_bool((not (fc is None))) and al_bool(al_num_eq(xa_air_opt_st_count_op(fc, "l.shl"), 2))), "gvn-arith-barrier"),
            xa_air_opt_licm_st_check((al_bool((not (fl is None))) and al_bool(al_num_eq(xa_air_opt_st_count_op(fl, "l.sar"), 2))), "gvn-arith-loop-hdr"),
            xa_air_opt_licm_st_check((al_bool((not (fk is None))) and al_bool(al_num_eq(xa_air_opt_st_count_op(fk, "l.sar"), 2))), "gvn-arith-cold"),
            xa_air_opt_licm_st_check((
                al_bool((not (fk is None))) and
                (
                    al_bool(al_num_eq(xa_air_opt_st_count_op(fk, "l.neg"), 2)) and
                    al_bool(al_num_eq(xa_air_opt_st_count_op(fk, "l.cvt.f64.i64"), 2))
                )
            ), "gvn-arith-cold-1arg")
        ], None)

# Parses, hoists and verifies the privileged fixture module, returning `(fn-or-nil verify-ok)` lookups by name.
def xa_air_opt_licm_st_mod():
    src = ("(air-module licm_st (attrs privileged) (data licm_d string \"abcdefgh\")\n" + (xa_air_opt_licm_st_pos_src() + (xa_air_opt_licm_st_neg_src() + (xa_air_opt_licm_st_r2_src() + (xa_air_opt_licm_st_r3_src() + (xa_air_opt_licm_st_r4_src() + ")\n"))))))
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return None
    else:
        m = xa_air_opt_licm_mod(tail(pr))
        v0 = xa_air_verify_mod_opts(tail(pr), True)
        v1 = xa_air_verify_mod_opts(m, True)
        return [m, al_bool((not (head(v0) is None))), al_bool((not (head(v1) is None)))]

# True when SSA value `dn` of function `fname` is defined in a block named `bname` (nil `bname`: any block 0).
def xa_air_opt_licm_st_at_p(m, fname, dn, bname):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    return (
        al_bool((not (fn is None))) and
        al_equal(xa_air_opt_licm_st_def_blk(fn, dn), (xa_air_blk_name(xa_air_fn_blocks(fn)[0]) if (bname is None) else bname))
    )

# Round-2 checks over the transformed module `m`: truncated-zero divisors stay, non-zero ones move, a `len-of`
# referent moves with its user, and an immediate header load stays ordered before the variable load it precedes.
def xa_air_opt_licm_st_r2_checks(m):
    return [
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q8", "body"), "licm-div-i8-256"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q16", "body"), "licm-div-i16-65536"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q32", "body"), "licm-div-i32-2^32"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q8n", "body"), "licm-div-i8-neg256"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q8ok", "entry"), "licm-div-i8-3"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_divw", "q64ok", "entry"), "licm-div-i64-2^32"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_lenof", "y", "entry"), "licm-lenof-user"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_lenof", "xb", "entry"), "licm-lenof-referent"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_ldimm", "g", "entry"), "licm-ldimm-kept"),
        xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_ldimm", "ln", "entry"), "licm-ldimm-next")
    ]

# Runs the LICM self-test: positive hoists land in the expected preheaders, every negative stays put, and the
# transformed module passes the privileged AIR verifier. Returns nil on success or a list of failing check names.
def xa_air_opt_licm_selftest():
    r = xa_air_opt_licm_st_mod()
    if (r is None):
        return ["licm-parse"]
    else:
        m = nth(0, r)
        entry_fn = xa_air_opt_licm_st_find_fn(m, "licm_entry")
        checks = [
            xa_air_opt_licm_st_check(nth(1, r), "licm-fixture-verify"),
            xa_air_opt_licm_st_check(nth(2, r), "licm-out-verify"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "kk", "entry"), "licm-simple-kk"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "t1", "entry"), "licm-simple-t1"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "q5", "entry"), "licm-simple-div5"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "c", "hdr"), "licm-simple-b1-stays"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_simple", "i2", "body"), "licm-simple-iv-stays"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_entry", "a3", None), "licm-entry-a3"),
            xa_air_opt_licm_st_check((
                al_bool((not (entry_fn is None))) and
                al_bool((not al_equal(xa_air_blk_name(xa_air_fn_blocks(entry_fn)[0]), "entry")))
            ), "licm-entry-preheader"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_nested", "kk", "entry"), "licm-nested-outer"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_nested", "ik", "opre"), "licm-nested-inner"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_load", "ln", "entry"), "licm-load-hdr"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_load", "q", "entry"), "licm-ptr-add"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_load", "w", "body"), "licm-load-body-stays"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_div", "qd", "dv"), "licm-div-guarded"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_div", "q0", "dv"), "licm-div-zero"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_store", "ln", "hdr"), "licm-load-store"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_call", "ln", "hdr"), "licm-load-call"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_call", "xm", "body"), "licm-gc-ptr-bits"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_call", "fm", "entry"), "licm-gc-fix-bits"),
            xa_air_opt_licm_st_check(xa_air_opt_licm_st_at_p(m, "licm_nopre", "kk", "hdr"), "licm-no-preheader")
        ]
        return append(
            xa_air_opt_licm_st_fails(append(
                checks,
                append(
                    xa_air_opt_licm_st_r2_checks(m),
                    append(xa_air_opt_licm_st_r3_checks(m), xa_air_opt_licm_st_r4_checks(m))
                )
            ), None),
            append(xa_air_opt_licm_gvn_selftest(), xa_air_opt_licm_sink_selftest())
        )

# True if every instruction in pure header `insts` is a single-dst trap-free scalar op safe to duplicate on entry.
# local
def xa_air_opt_l_hdr_pure_insts_p(insts, i, n):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            (al_equal(op, "l.val.bits") or
                al_equal(op, "l.fix.word") or
                al_equal(op, "h.const") or
                al_equal(op, "l.add") or
                al_equal(op, "l.sub") or
                al_equal(op, "l.and") or
                al_equal(op, "l.or") or
                al_equal(op, "l.xor") or
                al_equal(op, "l.shl") or
                al_equal(op, "l.shr") or
                al_equal(op, "l.sar") or
                al_equal(op, "l.lt") or
                al_equal(op, "l.le") or
                al_equal(op, "l.gt") or
                al_equal(op, "l.ge") or
                al_equal(op, "l.eq") or
                al_equal(op, "l.ne") or
                al_equal(op, "l.ult") or
                al_equal(op, "l.ule") or
                al_equal(op, "l.ugt") or
                al_equal(op, "l.uge"))):
            return xa_air_opt_l_hdr_pure_insts_p(insts, al_wrap((i + 1)), n)
        else:
            return None

# Clones pure header instructions with fresh SSA dst names and param/def substitution `sm`, returning `(vec . sm)`.
# local
def xa_air_opt_l_hdr_clone_insts(insts, i, n, dpfx, sm, acc):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), sm)
    else:
        ins = al_vec_ref(insts, i)
        d0 = head(xa_air_inst_dsts(ins))
        onm = xa_air_v_dst_name(d0)
        nnm = (dpfx + str(i))
        nargs = xa_air_opt_l_fd_subst_ops(xa_air_inst_args(ins), sm, None)
        nins = xa_air_mk_inst(
            [[nnm, xa_air_v_dst_type(d0)]],
            xa_air_inst_op(ins),
            nargs,
            None,
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
        return xa_air_opt_l_hdr_clone_insts(insts, al_wrap((i + 1)), n, dpfx, map_put(sm, onm, [sym("var"), nnm]), cons(nins, acc))

# Checks if block `b-body` (with 0 params) ends with a Tier-1 sandbox guard `(tc.load sandbox == 2) -> trap`
# preceded only by pure trap-free scalar ops (`xa-air-opt-l-hdr-pure-insts-p`).
# local
def xa_air_opt_l_hdr_sb_body_p(blocks, blkidx, b_body):
    if ((b_body is None) or (b_body <= 0)):
        return None
    else:
        blk = al_vec_ref(blocks, b_body)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        term = xa_air_blk_term(blk)
        if ((not (xa_air_blk_params(blk) is None)) or
            (ni < 2) or
            (ni > 8) or
            (term is None) or
            (not al_equal(str(xa_air_term_op(term)), "br")) or
            (not al_truthy(xa_air_opt_l_hdr_pure_insts_p(insts, 0, al_wrap((ni - 2)))))):
            return None
        else:
            i0 = al_vec_ref(insts, al_wrap((ni - 2)))
            i1 = al_vec_ref(insts, al_wrap((ni - 1)))
            d0s = xa_air_inst_dsts(i0)
            d1s = xa_air_inst_dsts(i1)
            vsb = (xa_air_v_dst_name(head(d0s)) if (pairp(d0s) and (tail(d0s) is None)) else None)
            veq = (xa_air_v_dst_name(head(d1s)) if (pairp(d1s) and (tail(d1s) is None)) else None)
            ta = xa_air_term_args(term)
            c0 = nth(0, ta)
            bt = nth(1, ta)
            bf = nth(2, ta)
            return (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                xa_air_opt_l_sbpos_is_sbtrap_blk_p(blocks, blkidx.get(xa_air_v_op_arg1(bt)))
                                                if al_eq(xa_air_v_op_tag(bf), sym("blk-ref"))
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(bt), sym("blk-ref"))
                                            else None
                                        )
                                        if al_equal(xa_air_v_op_arg1(c0), veq)
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(c0), sym("var"))
                                    else None
                                )
                                if al_equal(xa_air_opt_l_sbpos_var_imm(xa_air_inst_args(i1), 2), vsb)
                                else None
                            )
                            if al_equal(str(xa_air_inst_op(i1)), "l.eq")
                            else None
                        )
                        if al_truthy(xa_air_opt_l_sbpos_tc_sb_p(str(xa_air_inst_op(i0)), xa_air_inst_args(i0), xa_air_inst_attrs(i0)))
                        else None
                    )
                    if (not (veq is None))
                    else None
                )
                if (not (vsb is None))
                else None
            )

# True if `b-exit` is a 0-inst 0-param `(ret v)` block safe to clone onto the peeled 0-trip exit edge.
# local
def xa_air_opt_l_hdr_simple_ret_p(blocks, b_exit):
    if ((b_exit is None) or (b_exit <= 0)):
        return None
    else:
        blk = al_vec_ref(blocks, b_exit)
        tm = xa_air_blk_term(blk)
        return (
            al_bool((xa_air_blk_params(blk) is None)) and
            (
                al_bool(al_num_eq(al_len(xa_air_blk_insts(blk)), 0)) and
                (
                    al_bool((not (tm is None))) and
                    (
                        al_equal(str(xa_air_term_op(tm)), "ret") and
                        al_bool(al_num_eq(xa_list_len(xa_air_term_args(tm)), 1))
                    )
                )
            )
        )

# W13B: 0-trip-safe 1-hop counted-loop sandbox peeling: when pure loop header `B_hdr` has mixed `sb=nil`/`sb=t`
# preds and branches to a 0-inst `ret` exit vs a sandbox-checked loop body, peel `B_pre_hdr -> (ret | B_pre_sb -> B_hdr)`.
def xa_air_opt_l_sbpos_try_split_hdr(rpo, blocks, preds, in_m, out_m, blkidx, info, nb):
    if (rpo is None):
        return None
    else:
        b = head(rpo)
        st = in_m.get(b)
        ps = preds.get(b)
        if (al_num_eq(b, 0) or
            (st is None) or
            al_truthy(nth(0, st)) or
            al_eq(ps, sym("handler")) or
            (not pairp(ps)) or
            (not pairp(tail(ps)))):
            return xa_air_opt_l_sbpos_try_split_hdr(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
        else:
            blk = al_vec_ref(blocks, b)
            bn = xa_air_blk_name(blk)
            insts = xa_air_blk_insts(blk)
            ni = al_len(insts)
            term = xa_air_blk_term(blk)
            hnm = ("__sbhdr_" + str(nb))
            pnm = ("__sbpre_" + str(nb))
            tnm = ("__sbtrp_" + str(nb))
            enm = ("__sbex_" + str(nb))
            hpfx = ("__sbh_" + str(nb) + "_")
            ppfx = ("__sbp_" + str(nb) + "_")
            dpfx = ("__sbd_" + str(nb) + "_")
            vsb = ("__sbv_" + str(nb))
            veq = ("__sbe_" + str(nb))
            if ((ni > 8) or
                (term is None) or
                (not al_equal(str(xa_air_term_op(term)), "br")) or
                (hnm in blkidx) or
                (pnm in blkidx) or
                (tnm in blkidx) or
                (enm in blkidx) or
                al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(blocks, 0, nb, hpfx, al_len(hpfx), vsb, veq)) or
                al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(blocks, 0, nb, ppfx, al_len(ppfx), vsb, veq)) or
                al_truthy(xa_air_opt_l_sbpos_ssa_clash_p(blocks, 0, nb, dpfx, al_len(dpfx), vsb, veq)) or
                (not al_truthy(xa_air_opt_l_hdr_pure_insts_p(insts, 0, ni))) or
                (xa_air_opt_l_sbpos_pred_sb_mix(ps, b, blocks, out_m, blkidx, info, None, None) is None)):
                return xa_air_opt_l_sbpos_try_split_hdr(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
            else:
                ta = xa_air_term_args(term)
                c_op = nth(0, ta)
                bt_op = nth(1, ta)
                bf_op = nth(2, ta)
                bt = (blkidx.get(xa_air_v_op_arg1(bt_op)) if al_eq(xa_air_v_op_tag(bt_op), sym("blk-ref")) else None)
                bf = (blkidx.get(xa_air_v_op_arg1(bf_op)) if al_eq(xa_air_v_op_tag(bf_op), sym("blk-ref")) else None)
                body_t = (
                    (
                        (
                            (
                                (
                                    (
                                        xa_air_opt_l_hdr_simple_ret_p(blocks, bf)
                                        if al_truthy(xa_air_opt_l_hdr_sb_body_p(blocks, blkidx, bt))
                                        else None
                                    )
                                    if (xa_air_v_op_arg2(bf_op) is None)
                                    else None
                                )
                                if (xa_air_v_op_arg2(bt_op) is None)
                                else None
                            )
                            if (not al_equal(bt, bf))
                            else None
                        )
                        if (not al_equal(bf, b))
                        else None
                    )
                    if (not al_equal(bt, b))
                    else None
                )
                body_f = (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_air_opt_l_hdr_simple_ret_p(blocks, bt)
                                            if al_truthy(xa_air_opt_l_hdr_sb_body_p(blocks, blkidx, bf))
                                            else None
                                        )
                                        if (xa_air_v_op_arg2(bf_op) is None)
                                        else None
                                    )
                                    if (xa_air_v_op_arg2(bt_op) is None)
                                    else None
                                )
                                if (not al_equal(bt, bf))
                                else None
                            )
                            if (not al_equal(bf, b))
                            else None
                        )
                        if (not al_equal(bt, b))
                        else None
                    )
                    if (not al_truthy(body_t))
                    else None
                )
                if (not (al_truthy(body_t) or al_truthy(body_f))):
                    return xa_air_opt_l_sbpos_try_split_hdr(tail(rpo), blocks, preds, in_m, out_m, blkidx, info, nb)
                else:
                    b_ex = (bf if al_truthy(body_t) else bt)
                    bps = xa_air_blk_params(blk)
                    hp = xa_air_opt_l_sbpos_mk_pre_params(bps, hpfx, 0, None, None)
                    pp = xa_air_opt_l_sbpos_mk_pre_params(bps, ppfx, 0, None, None)
                    sm0 = xa_air_opt_l_fd_subst_map(bps, tail(hp), {})
                    cl = xa_air_opt_l_hdr_clone_insts(insts, 0, ni, dpfx, sm0, None)
                    c_pre = xa_air_opt_subst_op(c_op, tail(cl))
                    ex_tm = xa_air_blk_term(al_vec_ref(blocks, b_ex))
                    ex_ret = xa_air_opt_subst_op(head(xa_air_term_args(ex_tm)), tail(cl))
                    ref_sb = [sym("blk-ref"), pnm, tail(hp)]
                    ref_ex = [sym("blk-ref"), enm, None]
                    b_phdr = xa_air_mk_blk(
                        nb,
                        hnm,
                        head(hp),
                        head(cl),
                        xa_air_mk_term(
                            "br",
                            [c_pre, (ref_sb if al_truthy(body_t) else ref_ex), (ref_ex if al_truthy(body_t) else ref_sb)],
                            None,
                            None
                        ),
                        None
                    )
                    b_psb = xa_air_mk_blk(
                        al_wrap((nb + 1)),
                        pnm,
                        head(pp),
                        xa_air_list_to_vec(
                            [
                                xa_air_mk_inst(
                                    [[vsb, "i64"]],
                                    "l.tc.load",
                                    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
                                    None,
                                    None,
                                    None
                                ),
                                xa_air_mk_inst([[veq, "b1"]], "l.eq", [[sym("var"), vsb], [sym("imm-i"), 2]], None, None, None)
                            ]
                        ),
                        xa_air_mk_term(
                            "br",
                            [[sym("var"), veq], [sym("blk-ref"), tnm, None], [sym("blk-ref"), bn, tail(pp)]],
                            None,
                            None
                        ),
                        None
                    )
                    b_trp = xa_air_mk_blk(
                        al_wrap((nb + 2)),
                        tnm,
                        None,
                        xa_air_list_to_vec(None),
                        xa_air_mk_term("trap", [[sym("imm-sym"), "cap"]], None, None),
                        ["cold"]
                    )
                    b_pex = xa_air_mk_blk(
                        al_wrap((nb + 3)),
                        enm,
                        None,
                        xa_air_list_to_vec(None),
                        xa_air_mk_term("ret", [ex_ret], xa_air_term_src(ex_tm), xa_air_term_attrs(ex_tm)),
                        None
                    )
                    bm0 = xa_air_opt_l_sbpos_redir_preds(ps, b, hnm, blocks, out_m, blkidx, info, {})
                    merged = xa_air_opt_h_merge_blks(blocks, 0, nb, bm0, None)
                    return xa_air_opt_l_append_blks(merged, 0, nb, [b_phdr, b_psb, b_trp, b_pex], None)

# Return `(idx . ln)` when variable `cn` is defined as `(l.ult (var idx) (var ln))`, else nil.
# local
def xa_air_ni_ult_pair(cn, valtbl, blocks):
    site = xa_air_opt_licm_site(cn, valtbl, blocks)
    if ((site is None) or (nth(1, site) is None)):
        return None
    else:
        ins = nth(1, site)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.ult") and
            pairp(as_) and
            pairp(tail(as_)) and
            (tail(tail(as_)) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            return cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        else:
            return None

# True when `v` is defined in `blk` as `(l.add (var a) (var b))` (either order).
# local
def xa_air_ni_def_add_in_p(v, a, b, blk):
    insts = xa_air_blk_insts(blk)
    n = al_len(insts)
    return xa_air_ni_def_add_loop(insts, 0, n, v, a, b)

# local
def xa_air_ni_def_add_loop(insts: list[Any], i: int, n: int, v, a, b):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            al_equal(xa_air_v_dst_name(head(ds)), v) and
            al_equal(str(xa_air_inst_op(ins)), "l.add") and
            pairp(as_) and
            pairp(tail(as_)) and
            (tail(tail(as_)) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_truthy((
                lambda x, y:
                    ((al_equal(x, a) and al_equal(y, b)) or (al_equal(x, b) and al_equal(y, a)))
            )(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))))):
            return True
        else:
            return xa_air_ni_def_add_loop(insts, al_wrap((i + 1)), n, v, a, b)

# True when block `p1` contains ONLY `idx2 = l.add idx ln` and `c1 = l.ult idx2 ln` (zero side effects)
# and ends with `br c1 (jnm idx2) oob` (`oob != jnm`).
# local
def xa_air_ni_neg_step_p(p1, idx, ln, jnm, valtbl, blocks):
    tm = xa_air_blk_term(p1)
    insts = xa_air_blk_insts(p1)
    if ((tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not al_num_eq(al_len(insts), 2))):
        return None
    else:
        as_ = xa_air_term_args(tm)
        if ((not pairp(as_)) or
            (not pairp(tail(as_))) or
            (not pairp(tail(tail(as_)))) or
            (not al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))):
            return None
        else:
            cn = xa_air_v_op_arg1(nth(0, as_))
            up = xa_air_ni_ult_pair(cn, valtbl, blocks)
            tr = nth(1, as_)
            fr = nth(2, as_)
            ta = (xa_air_v_op_arg2(tr) if al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) else None)
            i0 = insts[0]
            i1 = insts[1]
            d0 = (
                lambda ds:
                    (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
            )(xa_air_inst_dsts(i0))
            d1 = (
                lambda ds:
                    (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
            )(xa_air_inst_dsts(i1))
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
                                                        xa_air_ni_def_add_in_p(head(up), idx, ln, p1)
                                                        if ((al_equal(d0, head(up)) and al_equal(d1, cn)) or (al_equal(d1, head(up)) and al_equal(d0, cn)))
                                                        else None
                                                    )
                                                    if (not al_equal(xa_air_v_op_arg1(fr), jnm))
                                                    else None
                                                )
                                                if al_eq(xa_air_v_op_tag(fr), sym("blk-ref"))
                                                else None
                                            )
                                            if al_equal(xa_air_v_op_arg1(head(ta)), head(up))
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(head(ta)), sym("var"))
                                        else None
                                    )
                                    if (tail(ta) is None)
                                    else None
                                )
                                if pairp(ta)
                                else None
                            )
                            if al_equal(xa_air_v_op_arg1(tr), jnm)
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(tr), sym("blk-ref"))
                        else None
                    )
                    if al_equal(tail(up), ln)
                    else None
                )
                if (not (up is None))
                else None
            )

# Check if `(p0, p1)` forms a normalized-index join into `jblk` (`((jidx i64))`); returns `(list idx ln jidx)` or nil.
# local
def xa_air_ni_try_join_pair(p0_id, p1_id, jblk, pred_cnt, blocks, blkidx, valtbl):
    p0 = al_vec_ref(blocks, p0_id)
    p1 = al_vec_ref(blocks, p1_id)
    tm0 = xa_air_blk_term(p0)
    jnm = xa_air_blk_name(jblk)
    p1nm = xa_air_blk_name(p1)
    if ((tm0 is None) or
        (not al_equal(str(xa_air_term_op(tm0)), "br")) or
        (not al_equal(pred_cnt.get(p1_id), 1))):
        return None
    else:
        as_ = xa_air_term_args(tm0)
        if ((not pairp(as_)) or
            (not pairp(tail(as_))) or
            (not pairp(tail(tail(as_)))) or
            (not al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))):
            return None
        else:
            up = xa_air_ni_ult_pair(xa_air_v_op_arg1(nth(0, as_)), valtbl, blocks)
            tr = nth(1, as_)
            fr = nth(2, as_)
            ta = (xa_air_v_op_arg2(tr) if al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) else None)
            if ((not (up is None)) and
                al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) and
                al_equal(xa_air_v_op_arg1(tr), jnm) and
                pairp(ta) and
                (tail(ta) is None) and
                al_eq(xa_air_v_op_tag(head(ta)), sym("var")) and
                al_equal(xa_air_v_op_arg1(head(ta)), head(up)) and
                al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) and
                al_equal(xa_air_v_op_arg1(fr), p1nm) and
                (xa_air_v_op_arg2(fr) is None) and
                al_truthy(xa_air_ni_neg_step_p(p1, head(up), tail(up), jnm, valtbl, blocks))):
                return [head(up), tail(up), xa_air_v_dst_name(head(xa_air_blk_params(jblk)))]
            else:
                return None

# Scan all blocks for 2-pred normalized-index joins `bid -> (list idx ln jidx)`.
# local
def xa_air_ni_scan_joins(blocks: list[Any], b: int, nb: int, preds_m, pred_cnt, blkidx, valtbl, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        pr = (
            preds_m.get(b)
            if (pairp(ps) and
                (tail(ps) is None) and
                al_equal(str(xa_air_v_dst_type(head(ps))), "i64") and
                al_equal(pred_cnt.get(b), 2))
            else None
        )
        hit = (
            (
                lambda h0:
                    (
                        h0
                        if (not (h0 is None))
                        else xa_air_ni_try_join_pair(nth(1, pr), nth(0, pr), blk, pred_cnt, blocks, blkidx, valtbl)
                    )
            )(xa_air_ni_try_join_pair(nth(0, pr), nth(1, pr), blk, pred_cnt, blocks, blkidx, valtbl))
            if (pairp(pr) and pairp(tail(pr)) and (tail(tail(pr)) is None))
            else None
        )
        return xa_air_ni_scan_joins(blocks, al_wrap((b + 1)), nb, preds_m, pred_cnt, blkidx, valtbl, (acc if (hit is None) else map_put(acc, b, hit)))

# Return `(sar-src)` when `v` is defined as `(l.sar (var x) (i 3))`, else nil.
# local
def xa_air_ni_sar3_src(v, valtbl, blocks):
    site = xa_air_opt_licm_site(v, valtbl, blocks)
    if ((site is None) or (nth(1, site) is None)):
        return None
    else:
        ins = nth(1, site)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.sar") and
            pairp(as_) and
            pairp(tail(as_)) and
            (tail(tail(as_)) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_v_op_arg1(nth(0, as_))
        else:
            return None

# True when `v` of type `T` (`"i32"`) is mathematically guaranteed to fit signed `i32`.
# local
def xa_air_ni_val_fits_p(v, ty, valtbl, blocks):
    site = xa_air_opt_licm_site(v, valtbl, blocks)
    if ((site is None) or (nth(1, site) is None)):
        return None
    else:
        ins = nth(1, site)
        as_ = xa_air_inst_args(ins)
        if (not (al_equal(str(xa_air_inst_op(ins)), "l.trunc") and
            pairp(as_) and
            pairp(tail(as_)) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))):
            return None
        else:
            src = xa_air_v_op_arg1(nth(1, as_))
            ss = xa_air_opt_licm_site(src, valtbl, blocks)
            sins = (nth(1, ss) if pairp(ss) else None)
            if (sins is None):
                return None
            else:
                sop = str(xa_air_inst_op(sins))
                sas = xa_air_inst_args(sins)
                if al_equal(ty, "i32"):
                    return al_or(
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
                                        )(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, sas)), valtbl))
                                        if al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var"))
                                        else None
                                    )
                                    if pairp(tail(sas))
                                    else None
                                )
                                if pairp(sas)
                                else None
                            )
                            if al_equal(sop, "l.sext")
                            else None
                        ),
                        lambda: al_or(
                            (
                                (
                                    (
                                        (
                                            (
                                                lambda st:
                                                    al_or(xa_air_v_type_is_p(st, "i16"), lambda: xa_air_v_type_is_p(st, "i8"))
                                            )(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, sas)), valtbl))
                                            if al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var"))
                                            else None
                                        )
                                        if pairp(tail(sas))
                                        else None
                                    )
                                    if pairp(sas)
                                    else None
                                )
                                if al_equal(sop, "l.zext")
                                else None
                            ),
                            lambda: (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        lambda ms:
                                                            (
                                                                lambda mi:
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            lambda m:
                                                                                                (numberp(m) and (al_bool((not f64p(m))) and (al_bool((m >= 0)) and al_bool((m <= 2147483640)))))
                                                                                        )(xa_air_v_op_arg1(nth(1, xa_air_inst_args(mi))))
                                                                                        if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(mi))), sym("imm-i"))
                                                                                        else None
                                                                                    )
                                                                                    if pairp(tail(xa_air_inst_args(mi)))
                                                                                    else None
                                                                                )
                                                                                if pairp(xa_air_inst_args(mi))
                                                                                else None
                                                                            )
                                                                            if al_equal(str(xa_air_inst_op(mi)), "l.and")
                                                                            else None
                                                                        )
                                                                        if (not (mi is None))
                                                                        else None
                                                                    )
                                                            )((nth(1, ms) if pairp(ms) else None))
                                                    )(xa_air_opt_licm_site(xa_air_v_op_arg1(nth(0, sas)), valtbl, blocks))
                                                    if al_equal(xa_air_v_op_arg1(nth(1, sas)), 3)
                                                    else None
                                                )
                                                if al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i"))
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var"))
                                            else None
                                        )
                                        if pairp(tail(sas))
                                        else None
                                    )
                                    if pairp(sas)
                                    else None
                                )
                                if al_equal(sop, "l.sar")
                                else None
                            )
                        )
                    )
                else:
                    return None

# Canonical source key for a truncated value `v` (used to verify `B_fast` and `ptw_cv` store the exact same value).
# local
def xa_air_ni_trunc_key(v, valtbl, blocks):
    site = xa_air_opt_licm_site(v, valtbl, blocks)
    if ((site is None) or (nth(1, site) is None)):
        return ("v:" + v)
    else:
        ins = nth(1, site)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.trunc") and
            pairp(as_) and
            pairp(tail(as_)) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            src = xa_air_v_op_arg1(nth(1, as_))
            s3 = xa_air_ni_sar3_src(src, valtbl, blocks)
            if (s3 is None):
                return ("t:" + src)
            else:
                return ("s3:" + s3)
        else:
            return ("v:" + v)

# Extract `(base . k)` if `v` is defined by `(l.add (var base) (imm-i k))`, else nil.
# local
def xa_air_ni_addk(v, valtbl, blocks):
    site = xa_air_opt_licm_site(v, valtbl, blocks)
    if ((site is None) or (nth(1, site) is None)):
        return None
    else:
        ins = nth(1, site)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.add") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
            return cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        else:
            return None

# True when `ci` and `idx` denote the exact same i64 index expression (same var, same `sar3`, or same `l.add base k`).
# local
def xa_air_ni_same_idx_p(ci, idx, valtbl, blocks):
    return (
        True
        if al_equal(ci, idx)
        else al_or(
            (
                lambda s1, s2:
                    (al_bool((not (s1 is None))) and al_equal(s1, s2))
            )(xa_air_ni_sar3_src(ci, valtbl, blocks), xa_air_ni_sar3_src(idx, valtbl, blocks)),
            lambda: (
                lambda a1, a2:
                    (al_bool((not (a1 is None))) and al_equal(a1, a2))
            )(xa_air_ni_addk(ci, valtbl, blocks), xa_air_ni_addk(idx, valtbl, blocks))
        )
    )

# Inspect `B_fast` for a single pure `l.storex` using `idx` (or `idx = base + k` folded into `disp = disp0 + k*sc`).
# local
def xa_air_ni_fast_store(blk, idx, valtbl, blocks):
    insts = xa_air_blk_insts(blk)
    ak = xa_air_ni_addk(idx, valtbl, blocks)
    return xa_air_ni_fast_store_loop(insts, 0, al_len(insts), idx, ak, None)

# local
def xa_air_ni_fast_store_loop(insts: list[Any], i: int, n: int, idx, ak, found):
    if (i >= n):
        return found
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if al_equal(op, "l.storex"):
            if ((not (found is None)) or
                (not al_num_eq(xa_list_len(as_), 6)) or
                (not al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type"))) or
                (not al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) or
                (not al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var"))) or
                (not al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i"))) or
                (not al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i"))) or
                (not al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var")))):
                return None
            else:
                iv = xa_air_v_op_arg1(nth(2, as_))
                sc = xa_air_v_op_arg1(nth(3, as_))
                dp = xa_air_v_op_arg1(nth(4, as_))
                ndp = (dp if al_equal(iv, idx) else ((dp - (tail(ak) * sc)) if (pairp(ak) and al_equal(iv, head(ak)) and numberp(sc) and numberp(dp) and numberp(tail(ak))) else None))
                if (ndp is None):
                    return None
                else:
                    return xa_air_ni_fast_store_loop(insts, al_wrap((i + 1)), n, idx, ak, [
                        i,
                        str(xa_air_v_op_arg1(nth(0, as_))),
                        xa_air_v_op_arg1(nth(1, as_)),
                        sc,
                        ndp,
                        xa_air_v_op_arg1(nth(5, as_))
                    ])
        elif (al_equal(op, "l.sar") or
            al_equal(op, "l.trunc") or
            al_equal(op, "l.and") or
            al_equal(op, "l.val.bits")):
            if al_truthy(xa_air_ni_ops_has_var_p(as_, idx)):
                return None
            else:
                return xa_air_ni_fast_store_loop(insts, al_wrap((i + 1)), n, idx, ak, found)
        else:
            return None

# local
def xa_air_ni_ops_has_var_p(as_, v):
    if (as_ is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and al_equal(xa_air_v_op_arg1(head(as_)), v)):
        return True
    else:
        return xa_air_ni_ops_has_var_p(tail(as_), v)

# Verify `ptw_st` matches `B_fast`'s `(ty base sc disp val)` store and exact same terminator.
# local
def xa_air_ni_check_ptw_st(st_blk, bi_nm, f_info, f_term, valtbl, blocks):
    insts = xa_air_blk_insts(st_blk)
    tm = xa_air_blk_term(st_blk)
    return (
        (
            (
                (
                    (
                        (
                            lambda ins:
                                (
                                    lambda as_:
                                        (
                                            al_equal(str(xa_air_inst_op(ins)), "l.storex") and
                                            (
                                                al_bool(al_num_eq(xa_list_len(as_), 6)) and
                                                (
                                                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                                                    (
                                                        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), nth(1, f_info)) and
                                                        (
                                                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                                                            (
                                                                al_equal(xa_air_v_op_arg1(nth(1, as_)), nth(2, f_info)) and
                                                                (
                                                                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                                                                    (
                                                                        al_equal(xa_air_v_op_arg1(nth(2, as_)), bi_nm) and
                                                                        (
                                                                            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
                                                                            (
                                                                                al_equal(xa_air_v_op_arg1(nth(3, as_)), nth(3, f_info)) and
                                                                                (
                                                                                    al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
                                                                                    (
                                                                                        al_equal(xa_air_v_op_arg1(nth(4, as_)), nth(4, f_info)) and
                                                                                        (
                                                                                            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var")) and
                                                                                            al_equal(xa_air_ni_trunc_key(xa_air_v_op_arg1(nth(5, as_)), valtbl, blocks), xa_air_ni_trunc_key(nth(5, f_info), valtbl, blocks))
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
                                )(xa_air_inst_args(ins))
                        )(insts[0])
                        if al_equal(xa_air_term_args(tm), xa_air_term_args(f_term))
                        else None
                    )
                    if al_equal(str(xa_air_term_op(tm)), str(xa_air_term_op(f_term)))
                    else None
                )
                if (not (f_term is None))
                else None
            )
            if (not (tm is None))
            else None
        )
        if al_num_eq(al_len(insts), 1)
        else None
    )

# True when every instruction in `blk` is strictly pure (zero memory/call/trap side effects).
# local
def xa_air_ni_blk_pure_p(blk):
    insts = xa_air_blk_insts(blk)
    return xa_air_ni_blk_pure_loop(insts, 0, al_len(insts))

# local
def xa_air_ni_blk_pure_loop(insts: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(insts, i)))
        if (al_equal(op, "l.sar") or
            al_equal(op, "l.ult") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.add") or
            al_equal(op, "l.val.bits") or
            al_equal(op, "l.trunc") or
            al_equal(op, "l.sext") or
            al_equal(op, "l.zext") or
            al_equal(op, "l.eq")):
            return xa_air_ni_blk_pure_loop(insts, al_wrap((i + 1)), n)
        else:
            return None

# True when `ng-blk`'s branch condition `cn` is literally `(l.lt (var ci) (i 0))`.
# local
def xa_air_ni_lt0_p(cn, ci, valtbl, blocks):
    site = xa_air_opt_licm_site(cn, valtbl, blocks)
    if ((site is None) or (nth(1, site) is None)):
        return None
    else:
        ins = nth(1, site)
        as_ = xa_air_inst_args(ins)
        return (
            al_equal(str(xa_air_inst_op(ins)), "l.lt") and
            (
                al_bool(al_num_eq(xa_list_len(as_), 2)) and
                (
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    (
                        al_equal(xa_air_v_op_arg1(nth(0, as_)), ci) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                            al_equal(xa_air_v_op_arg1(nth(1, as_)), 0)
                        )
                    )
                )
            )
        )

# True when `cv-blk`'s branch condition `cn` is literally `(l.eq sx iv)` where `sx = (l.sext i64 tr)` and
# `tr = (l.trunc i32 iv)` (exact i32 roundtrip range check on the stored value `st-val`).
# local
def xa_air_ni_i32_rok_p(cn, st_val, valtbl, blocks):
    site = xa_air_opt_licm_site(cn, valtbl, blocks)
    if ((site is None) or (nth(1, site) is None)):
        return None
    else:
        ins = nth(1, site)
        as_ = xa_air_inst_args(ins)
        if (not (al_equal(str(xa_air_inst_op(ins)), "l.eq") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))):
            return None
        else:
            v0 = xa_air_v_op_arg1(nth(0, as_))
            v1 = xa_air_v_op_arg1(nth(1, as_))
            s0 = xa_air_opt_licm_site(v0, valtbl, blocks)
            i0 = (nth(1, s0) if pairp(s0) else None)
            s1 = xa_air_opt_licm_site(v1, valtbl, blocks)
            i1 = (nth(1, s1) if pairp(s1) else None)
            sxi = (cons(i0, v1) if ((not (i0 is None)) and al_equal(str(xa_air_inst_op(i0)), "l.sext")) else (cons(i1, v0) if ((not (i1 is None)) and al_equal(str(xa_air_inst_op(i1)), "l.sext")) else None))
            sx_as = (None if (sxi is None) else xa_air_inst_args(head(sxi)))
            tr_nm = (
                xa_air_v_op_arg1(nth(1, sx_as))
                if (pairp(sx_as) and pairp(tail(sx_as)) and al_eq(xa_air_v_op_tag(nth(1, sx_as)), sym("var")))
                else None
            )
            ts = (None if (tr_nm is None) else xa_air_opt_licm_site(tr_nm, valtbl, blocks))
            ti = (nth(1, ts) if pairp(ts) else None)
            tas = (None if (ti is None) else xa_air_inst_args(ti))
            return (
                al_bool((not (tr_nm is None))) and
                (
                    al_equal(tr_nm, st_val) and
                    (
                        al_bool((not (ti is None))) and
                        (
                            al_equal(str(xa_air_inst_op(ti)), "l.trunc") and
                            (
                                al_bool(al_num_eq(xa_list_len(tas), 2)) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("var")) and
                                    al_equal(xa_air_v_op_arg1(nth(1, tas)), tail(sxi))
                                )
                            )
                        )
                    )
                )
            )

# Verify `ptw_neg -> ptw_ng2 -> ptw_cv -> ptw_st` tail matches `B_fast` (shared by 2-hop `B_cold` and direct `ptw_neg`).
# local
def xa_air_ni_ptw_neg_tail_ok_p(ng_blk, ci, ln, cv_id0, f_info, f_term, blocks, blkidx, valtbl):
    ng_tm = xa_air_blk_term(ng_blk)
    ng_as = (None if (ng_tm is None) else xa_air_term_args(ng_tm))
    ng2_id = (
        blkidx.get(xa_air_v_op_arg1(nth(1, ng_as)))
        if (al_truthy(xa_air_ni_blk_pure_p(ng_blk)) and
            (not (ng_tm is None)) and
            al_equal(str(xa_air_term_op(ng_tm)), "br") and
            pairp(ng_as) and
            pairp(tail(ng_as)) and
            al_eq(xa_air_v_op_tag(nth(0, ng_as)), sym("var")) and
            al_truthy(xa_air_ni_lt0_p(xa_air_v_op_arg1(nth(0, ng_as)), ci, valtbl, blocks)) and
            al_eq(xa_air_v_op_tag(nth(1, ng_as)), sym("blk-ref")))
        else None
    )
    ng2_blk = (None if (ng2_id is None) else al_vec_ref(blocks, ng2_id))
    ng2_tm = (None if (ng2_blk is None) else xa_air_blk_term(ng2_blk))
    ng2_as = (None if (ng2_tm is None) else xa_air_term_args(ng2_tm))
    cv_id = (cv_id0 if (not (cv_id0 is None)) else (blkidx.get(xa_air_v_op_arg1(nth(1, ng2_as))) if ((not (ng2_tm is None)) and
        al_equal(str(xa_air_term_op(ng2_tm)), "br") and
        pairp(ng2_as) and
        pairp(tail(ng2_as)) and
        al_eq(xa_air_v_op_tag(nth(1, ng2_as)), sym("blk-ref"))) else None))
    if ((ng2_blk is None) or (cv_id is None)):
        return None
    else:
        cv_blk = al_vec_ref(blocks, cv_id)
        cv_ps = xa_air_blk_params(cv_blk)
        bi_nm = (xa_air_v_dst_name(head(cv_ps)) if (pairp(cv_ps) and (tail(cv_ps) is None)) else None)
        cv_tm = xa_air_blk_term(cv_blk)
        cv_op = ("" if (cv_tm is None) else str(xa_air_term_op(cv_tm)))
        cv_as = (None if (cv_tm is None) else xa_air_term_args(cv_tm))
        st_id = (blkidx.get(xa_air_v_op_arg1(nth(1, cv_as))) if (al_equal(cv_op, "br") and
            pairp(cv_as) and
            pairp(tail(cv_as)) and
            al_eq(xa_air_v_op_tag(nth(0, cv_as)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, cv_as)), sym("blk-ref")) and
            al_truthy(xa_air_ni_val_fits_p(nth(5, f_info), nth(1, f_info), valtbl, blocks))) else (blkidx.get(xa_air_v_op_arg1(nth(0, cv_as))) if (al_equal(cv_op, "jump") and
            pairp(cv_as) and
            al_eq(xa_air_v_op_tag(nth(0, cv_as)), sym("blk-ref"))) else None))
        st_blk = (None if (st_id is None) else al_vec_ref(blocks, st_id))
        return (
            (
                (
                    (
                        (
                            (
                                True
                                if al_equal(cv_op, "jump")
                                else (
                                    lambda st_as:
                                        xa_air_ni_i32_rok_p(xa_air_v_op_arg1(nth(0, cv_as)), xa_air_v_op_arg1(nth(5, st_as)), valtbl, blocks)
                                )(xa_air_inst_args(xa_air_blk_insts(st_blk)[0]))
                            )
                            if al_truthy(xa_air_ni_check_ptw_st(st_blk, bi_nm, f_info, f_term, valtbl, blocks))
                            else None
                        )
                        if al_truthy(xa_air_ni_neg_step_p(ng2_blk, ci, ln, xa_air_blk_name(cv_blk), valtbl, blocks))
                        else None
                    )
                    if al_truthy(xa_air_ni_blk_pure_p(cv_blk))
                    else None
                )
                if (not (bi_nm is None))
                else None
            )
            if (not (st_blk is None))
            else None
        )

# Verify cold PTW fallback chain (`B_cold -> ptw_neg -> ...` OR direct `ptw_neg -> ...`) is strictly pure & matches `B_fast`.
# local
def xa_air_ni_ptw_cold_ok_p(c_blk, idx, ln, f_info, f_term, blocks, blkidx, valtbl):
    tm = xa_air_blk_term(c_blk)
    if ((tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not al_truthy(xa_air_ni_blk_pure_p(c_blk)))):
        return None
    else:
        as_ = xa_air_term_args(tm)
        if ((not pairp(as_)) or
            (not pairp(tail(as_))) or
            (not pairp(tail(tail(as_)))) or
            (not al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))):
            return None
        else:
            cn = xa_air_v_op_arg1(nth(0, as_))
            up = xa_air_ni_ult_pair(cn, valtbl, blocks)
            if ((not (up is None)) and
                al_equal(tail(up), ln) and
                al_truthy(xa_air_ni_same_idx_p(head(up), idx, valtbl, blocks)) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("blk-ref"))):
                cv_id = blkidx.get(xa_air_v_op_arg1(nth(1, as_)))
                ng_id = blkidx.get(xa_air_v_op_arg1(nth(2, as_)))
                return (
                    (
                        xa_air_ni_ptw_neg_tail_ok_p(al_vec_ref(blocks, ng_id), head(up), ln, cv_id, f_info, f_term, blocks, blkidx, valtbl)
                        if (not (ng_id is None))
                        else None
                    )
                    if (not (cv_id is None))
                    else None
                )
            elif al_truthy(xa_air_ni_lt0_p(cn, idx, valtbl, blocks)):
                return xa_air_ni_ptw_neg_tail_ok_p(c_blk, idx, ln, None, f_info, f_term, blocks, blkidx, valtbl)
            else:
                return None

# Rewrite index (and canonical `disp`) of `l.storex` at `si` in `blk` to `jidx`.
# local
def xa_air_ni_rw_fast_blk(blk, si: int, jidx, disp):
    insts = xa_air_blk_insts(blk)
    ins = al_vec_ref(insts, si)
    as_ = xa_air_inst_args(ins)
    nas = [nth(0, as_), nth(1, as_), [sym("var"), jidx], nth(3, as_), [sym("imm-i"), disp], nth(5, as_)]
    nins = xa_air_mk_inst(
        None,
        "l.storex",
        nas,
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
    )
    ninsts = xa_air_list_to_vec(xa_air_ni_vec_set_list(insts, 0, al_len(insts), si, nins, None))
    return xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ninsts,
        xa_air_blk_term(blk),
        xa_air_blk_attrs(blk)
    )

# local
def xa_air_ni_vec_set_list(v: list[Any], i: int, n: int, si: int, nv, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_ni_vec_set_list(v, al_wrap((i + 1)), n, si, nv, cons((nv if al_num_eq(i, si) else al_vec_ref(v, i)), acc))

# RPO dominator walk rewriting dominated `*-vec-ref` diamonds and `*-vec-set` fast+ptw_neg pairs.
# local
def xa_air_ni_rpo(rpo, blocks, blkidx, pred_cnt, idom, valtbl, join_m, env_m, edits):
    if (rpo is None):
        return edits
    else:
        b = head(rpo)
        blk = (edits.get(b) if (b in edits) else al_vec_ref(blocks, b))
        id = (idom.get(b) if (b > 0) else None)
        env0 = ({} if (id is None) else (lambda ev: ({} if (ev is None) else ev))(env_m.get(id)))
        jh = join_m.get(b)
        env = (
            env0
            if (jh is None)
            else map_put(env0, (number_to_string(al_len(nth(0, jh))) + ":" + nth(0, jh) + ":" + nth(1, jh)), nth(2, jh))
        )
        tm = xa_air_blk_term(blk)
        nedits = (
            edits
            if (al_num_eq(al_len(env), 0) or (tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br")))
            else (
                lambda as_:
                    (
                        edits
                        if ((not pairp(as_)) or
                            (not pairp(tail(as_))) or
                            (not pairp(tail(tail(as_)))) or
                            (not al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))))
                        else (
                            lambda up:
                                (
                                    lambda jidx:
                                        (
                                            lambda tr:
                                                (
                                                    lambda fr:
                                                        (edits if (jidx is None) else ((
                                                            lambda nt:
                                                                map_put(edits, b, xa_air_mk_blk(
                                                                    b,
                                                                    xa_air_blk_name(blk),
                                                                    xa_air_blk_params(blk),
                                                                    xa_air_blk_insts(blk),
                                                                    nt,
                                                                    xa_air_blk_attrs(blk)
                                                                ))
                                                        )(xa_air_mk_term(
                                                                "jump",
                                                                [[sym("blk-ref"), xa_air_v_op_arg1(tr), [[sym("var"), jidx]]]],
                                                                xa_air_term_src(tm),
                                                                xa_air_term_attrs(tm)
                                                            )) if (al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) and
                                                            al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) and
                                                            (xa_air_v_op_arg2(fr) is None) and
                                                            al_truthy((
                                                                lambda ta, fid:
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            xa_air_ni_neg_step_p(al_vec_ref(blocks, fid), head(up), tail(up), xa_air_v_op_arg1(tr), valtbl, blocks)
                                                                                            if al_equal(pred_cnt.get(fid), 1)
                                                                                            else None
                                                                                        )
                                                                                        if (not (fid is None))
                                                                                        else None
                                                                                    )
                                                                                    if al_equal(xa_air_v_op_arg1(head(ta)), head(up))
                                                                                    else None
                                                                                )
                                                                                if al_eq(xa_air_v_op_tag(head(ta)), sym("var"))
                                                                                else None
                                                                            )
                                                                            if (tail(ta) is None)
                                                                            else None
                                                                        )
                                                                        if pairp(ta)
                                                                        else None
                                                                    )
                                                            )(xa_air_v_op_arg2(tr), blkidx.get(xa_air_v_op_arg1(fr))))) else ((
                                                            lambda tid:
                                                                (
                                                                    lambda fid:
                                                                        (
                                                                            lambda fblk:
                                                                                (
                                                                                    lambda cblk:
                                                                                        (
                                                                                            lambda finfo:
                                                                                                (
                                                                                                    (
                                                                                                        lambda nt:
                                                                                                            map_put(map_put(edits, tid, xa_air_ni_rw_fast_blk(fblk, nth(0, finfo), jidx, nth(4, finfo))), b, xa_air_mk_blk(
                                                                                                                b,
                                                                                                                xa_air_blk_name(blk),
                                                                                                                xa_air_blk_params(blk),
                                                                                                                xa_air_blk_insts(blk),
                                                                                                                nt,
                                                                                                                xa_air_blk_attrs(blk)
                                                                                                            ))
                                                                                                    )(xa_air_mk_term(
                                                                                                            "jump",
                                                                                                            [[sym("blk-ref"), xa_air_v_op_arg1(tr), None]],
                                                                                                            xa_air_term_src(tm),
                                                                                                            xa_air_term_attrs(tm)
                                                                                                        ))
                                                                                                    if ((not (finfo is None)) and
                                                                                                        al_truthy(xa_air_ni_ptw_cold_ok_p(cblk, head(up), tail(up), finfo, xa_air_blk_term(fblk), blocks, blkidx, valtbl)))
                                                                                                    else edits
                                                                                                )
                                                                                        )((
                                                                                                xa_air_ni_fast_store(fblk, head(up), valtbl, blocks)
                                                                                                if ((not (fblk is None)) and (not (cblk is None)))
                                                                                                else None
                                                                                            ))
                                                                                )((al_vec_ref(blocks, fid) if ((not (fid is None)) and al_equal(pred_cnt.get(fid), 1)) else None))
                                                                        )((
                                                                                al_vec_ref(blocks, tid)
                                                                                if ((not (tid is None)) and al_equal(pred_cnt.get(tid), 1) and (not (tid in edits)))
                                                                                else None
                                                                            ))
                                                                )(blkidx.get(xa_air_v_op_arg1(fr)))
                                                        )(blkidx.get(xa_air_v_op_arg1(tr))) if (al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) and
                                                            (xa_air_v_op_arg2(tr) is None) and
                                                            al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) and
                                                            (xa_air_v_op_arg2(fr) is None)) else edits)))
                                                )(nth(2, as_))
                                        )(nth(1, as_))
                                )((
                                        None
                                        if (up is None)
                                        else env.get((number_to_string(al_len(head(up))) + ":" + head(up) + ":" + tail(up)))
                                    ))
                        )(xa_air_ni_ult_pair(xa_air_v_op_arg1(nth(0, as_)), valtbl, blocks))
                    )
            )(xa_air_term_args(tm))
        )
        return xa_air_ni_rpo(tail(rpo), blocks, blkidx, pred_cnt, idom, valtbl, join_m, map_put(env_m, b, env), nedits)

# Public entry: Normalized-index domination over `-O2` functions.
def xa_air_opt_l_norm_idx_fn(fn):
    attrs = xa_air_fn_attrs(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 4) or
        (not (al_truthy(xa_air_v_has_attr_p(attrs, "loop-opt")) or
            al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")) or
            al_truthy(xa_air_v_has_attr_p(attrs, "noguard"))))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
        join_m = xa_air_ni_scan_joins(blocks, 0, nb, preds_m, pred_cnt, blkidx, valtbl, {})
        if al_num_eq(al_len(join_m), 0):
            return fn
        else:
            edits = xa_air_ni_rpo(rpo, blocks, blkidx, pred_cnt, idom, valtbl, join_m, {}, {})
            if al_num_eq(al_len(edits), 0):
                return fn
            else:
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn_bi(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None), blkidx))

# Stamp `"fix"` onto any `val` param whose closed-world KD seed is a singleton tagged-fixnum constant `(w . w)` with `(w & 7) == 0`.
# local
def xa_air_opt_kd_stamp_fix_ps(ps, tup, acc, chg):
    if ((ps is None) or (tup is None)):
        return cons(reverse(acc), chg)
    else:
        p = head(ps)
        iv = head(tup)
        fs = xa_air_v_param_facts(p)
        add_p = (
            pairp(iv) and
            (
                al_equal(str(xa_air_v_param_type(p)), "val") and
                (
                    al_bool(al_num_eq(head(iv), tail(iv))) and
                    (
                        al_bool(al_num_eq(xa_air_opt_kb_and(head(iv), 7), 0)) and
                        al_bool((not al_truthy(xa_air_v_has_fact_p(fs, "fix"))))
                    )
                )
            )
        )
        np = ([xa_air_v_param_name(p), xa_air_v_param_type(p), cons("fix", fs)] if al_truthy(add_p) else p)
        return xa_air_opt_kd_stamp_fix_ps(tail(ps), tail(tup), cons(np, acc), (chg if al_truthy(chg) else add_p))

# Sync proven singleton-fixnum KD entry seeds onto `fn` and entry-block params when entry has no internal predecessors.
def xa_air_opt_kd_stamp_fix_fn(fn, tup):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if (al_num_eq(nb, 0) or
        al_truthy(xa_air_opt_h_inline_entry_has_pred_p(blks, 0, nb, xa_air_fn_blkidx(fn)))):
        return fn
    else:
        b0 = blks[0]
        fp = xa_air_opt_kd_stamp_fix_ps(xa_air_fn_params(fn), tup, None, None)
        bp = xa_air_opt_kd_stamp_fix_ps(xa_air_blk_params(b0), tup, None, None)
        if ((not al_truthy(tail(fp))) and (not al_truthy(tail(bp)))):
            return fn
        else:
            nb0 = xa_air_mk_blk(
                0,
                xa_air_blk_name(b0),
                head(bp),
                xa_air_blk_insts(b0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
            nblks = xa_air_opt_h_merge_blks(blks, 0, nb, map_put({}, 0, nb0), None)
            fn1 = xa_air_mk_fn(
                xa_air_fn_name(fn),
                head(fp),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                nblks,
                {},
                None,
                {},
                xa_air_fn_attrs(fn)
            )
            return xa_air_opt_rebuild_fn(fn1, nblks)

