# [Alien pure view (python) | 194 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Mask limit 2^58 (strictly inside 61-bit positive fixnums so all mask ops stay fixnum-exact).
# local
def xa_air_opt_l_dm_lim():
    return 288230376151711744

# Trailing-zero bitmask `(2^k - 1)` for non-negative `i64` constant `c` (`0 < c < 2^58`); 0 for odd, `2^58 - 1` for 0.
# True when `v` is an unboxed Alien fixnum integer (never an f64 or bignum, safe for `fx*` ops).
# local
def xa_air_opt_l_dm_fx_p(v):
    return ((xa_air_l_fixnum_fits(v) if (not f64p(v)) else None) if numberp(v) else None)

# Bitmask of guaranteed trailing zeros of constant `c` within `[0, 2^58)`, or `0` otherwise.
# local
def xa_air_opt_l_dm_tzm(c):
    if (not al_truthy(xa_air_opt_l_dm_fx_p(c))):
        return 0
    elif al_num_eq(c, 0):
        return al_wrap((xa_air_opt_l_dm_lim() - 1))
    elif ((c < 0) or (c >= xa_air_opt_l_dm_lim())):
        return 0
    else:
        return al_wrap(((c & al_wrap((0 - c))) - 1))

# Fill all bits below MSB of positive mask `m < 2^58` -> `(2^(msb(m)+1) - 1)`, or `'all` if outside range.
# local
def xa_air_opt_l_dm_fill_low(m):
    if al_eq(m, sym("all")):
        return sym("all")
    elif al_num_eq(m, 0):
        return 0
    elif ((m < 0) or (m >= xa_air_opt_l_dm_lim())):
        return sym("all")
    else:
        x1 = (m | (m >> 1))
        x2 = (x1 | (x1 >> 2))
        x3 = (x2 | (x2 >> 4))
        x4 = (x3 | (x3 >> 8))
        x5 = (x4 | (x4 >> 16))
        return (x5 | (x5 >> 32))

# Trailing-zero mask of operand `opnd` from `lzm`, or 0.
# local
def xa_air_opt_l_dm_op_lz(opnd, lzm):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        return xa_air_opt_l_dm_tzm(xa_air_v_op_arg1(opnd))
    elif al_eq(tg, sym("var")):
        z = lzm.get(xa_air_v_op_arg1(opnd))
        if numberp(z):
            return z
        else:
            return 0
    else:
        return 0

# True when fact list `fl` contains any `(range ...)` fact (so narrow demand must not drop high-bit masks).
# local
def xa_air_opt_l_dm_has_range_p(fl):
    if (fl is None):
        return None
    elif (pairp(head(fl)) and al_equal(head(head(fl)), "range")):
        return True
    else:
        return xa_air_opt_l_dm_has_range_p(tail(fl))

# Forward pass over instructions `i..n-1` recording guaranteed trailing-zero masks in `lzm`.
# local
def xa_air_opt_l_dm_lz_insts(insts, i, n, valtbl, lzm):
    if (i >= n):
        return lzm
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        d0 = (head(dsts) if (pairp(dsts) and (tail(dsts) is None)) else None)
        dnm = (None if (d0 is None) else xa_air_v_dst_name(d0))
        dty = ("" if (d0 is None) else str(xa_air_v_dst_type(d0)))
        z = (0 if (dnm is None) else ((xa_air_opt_l_dm_op_lz(head(args), lzm) | 7) if (al_equal(op, "l.fix.word") and al_equal(dty, "val") and pairp(args)) else ((xa_air_opt_l_dm_op_lz(nth(1, args), lzm) & xa_air_opt_l_dm_op_lz(nth(2, args), lzm)) if (al_equal(op, "l.select") and
            (al_equal(dty, "i64") or al_equal(dty, "val")) and
            pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args)))) else (0 if (not al_equal(dty, "i64")) else ((
            lambda z0, fxp:
                ((z0 | 7) if al_truthy(fxp) else z0)
        )(xa_air_opt_l_dm_op_lz(head(args), lzm), xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(args)), valtbl), "fix")) if (al_equal(op, "l.val.bits") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else ((xa_air_opt_l_dm_op_lz(nth(0, args), lzm) & xa_air_opt_l_dm_op_lz(nth(1, args), lzm)) if ((al_equal(op, "l.add") or
                al_equal(op, "l.sub") or
                al_equal(op, "l.or") or
                al_equal(op, "l.xor")) and
            pairp(args) and
            pairp(tail(args))) else ((xa_air_opt_l_dm_op_lz(nth(0, args), lzm) | xa_air_opt_l_dm_op_lz(nth(1, args), lzm)) if (al_equal(op, "l.mul") and pairp(args) and pairp(tail(args))) else ((xa_air_opt_l_dm_op_lz(nth(0, args), lzm) | xa_air_opt_l_dm_op_lz(nth(1, args), lzm)) if (al_equal(op, "l.and") and pairp(args) and pairp(tail(args))) else ((
            lambda k:
                (
                    (
                        lambda lim1:
                            (
                                lambda z0:
                                    (
                                        lambda low:
                                            (lambda hi: (low | hi))(al_wrap(((z0 & (lim1 >> (k & 63))) << (k & 63))))
                                    )(al_wrap((al_wrap((1 << (k & 63))) - 1)))
                            )(xa_air_opt_l_dm_op_lz(nth(0, args), lzm))
                    )(al_wrap((xa_air_opt_l_dm_lim() - 1)))
                    if (al_truthy(xa_air_opt_l_dm_fx_p(k)) and (k >= 0) and (k < 57))
                    else 0
                )
        )(xa_air_v_op_arg1(nth(1, args))) if (al_equal(op, "l.shl") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) else 0)))))))))
        return xa_air_opt_l_dm_lz_insts(insts, al_wrap((i + 1)), n, valtbl, (map_put(lzm, dnm, z) if (z > 0) else lzm))

# If block `blk` ends in a fixnum entry-guard (`l.and x 7 == 0` branching to `next` vs `trap`), record `x -> 7` in `lzm`.
# local
def xa_air_opt_l_dm_lz_guard(blk, blocks, blkidx, lzm):
    g = xa_air_opt_l_sl_fix_guard(blk, blocks, blkidx)
    if (g is None):
        return lzm
    else:
        d0 = head(xa_air_inst_dsts(nth(2, g)))
        return map_put(lzm, xa_air_v_dst_name(d0), 7)

# Compute forward trailing-zero map across all blocks `b..nb-1`.
# local
def xa_air_opt_l_dm_lz_blks(blocks, b, nb, blkidx, valtbl, lzm):
    if (b >= nb):
        return lzm
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        __th_1 = lzm
        __th_2 = xa_air_opt_l_dm_lz_insts(insts, 0, al_len(insts), valtbl, __th_1)
        __th_3 = xa_air_opt_l_dm_lz_guard(blk, blocks, blkidx, __th_2)
        return xa_air_opt_l_dm_lz_blks(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, __th_3)

# Merge demand `d` into demand map `dm` for SSA var `nm` (`'all` dominates); returns `(dm . changed)`.
# local
def xa_air_opt_l_dm_add(dm, nm, d, chg):
    cur = dm.get(nm)
    if al_eq(cur, sym("all")):
        return cons(dm, chg)
    elif al_eq(d, sym("all")):
        return cons(map_put(dm, nm, sym("all")), True)
    elif al_num_eq(d, 0):
        return cons(dm, chg)
    elif (cur is None):
        return cons(map_put(dm, nm, d), True)
    else:
        nv = (cur | d)
        if al_num_eq(nv, cur):
            return cons(dm, chg)
        else:
            return cons(map_put(dm, nm, nv), True)

# Merge demand `d` onto a flat list of `'var` operands `vs` (used inside `'blk-ref` args).
# local
def xa_air_opt_l_dm_mark_vars(vs, d, dm, chg):
    if (vs is None):
        return cons(dm, chg)
    else:
        o = head(vs)
        if al_eq(xa_air_v_op_tag(o), sym("var")):
            r = xa_air_opt_l_dm_add(dm, xa_air_v_op_arg1(o), d, chg)
            return xa_air_opt_l_dm_mark_vars(tail(vs), d, head(r), tail(r))
        else:
            return xa_air_opt_l_dm_mark_vars(tail(vs), d, dm, chg)

# Merge demand `d` onto all `'var` operands in `ops`; returns `(dm . changed)`.
# local
def xa_air_opt_l_dm_mark_ops(ops, d, dm, chg):
    if (ops is None):
        return cons(dm, chg)
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("var")):
            r = xa_air_opt_l_dm_add(dm, xa_air_v_op_arg1(o), d, chg)
            return xa_air_opt_l_dm_mark_ops(tail(ops), d, head(r), tail(r))
        elif al_eq(tg, sym("blk-ref")):
            r = xa_air_opt_l_dm_mark_vars(nth(2, o), d, dm, chg)
            return xa_air_opt_l_dm_mark_ops(tail(ops), d, head(r), tail(r))
        elif (al_eq(tg, sym("sw-arm")) and pairp(nth(2, o)) and al_eq(head(nth(2, o)), sym("blk-ref"))):
            r = xa_air_opt_l_dm_mark_vars(nth(2, nth(2, o)), d, dm, chg)
            return xa_air_opt_l_dm_mark_ops(tail(ops), d, head(r), tail(r))
        else:
            return xa_air_opt_l_dm_mark_ops(tail(ops), d, dm, chg)

# Propagate backward bit demand across one instruction `ins`; returns `(dm . changed)`.
# local
def xa_air_opt_l_dm_back_inst(ins, valtbl, dm, chg):
    dsts = xa_air_inst_dsts(ins)
    op0 = xa_air_inst_op(ins)
    op = (op0 if stringp(op0) else str(op0))
    args = xa_air_inst_args(ins)
    d0 = (head(dsts) if (pairp(dsts) and (tail(dsts) is None)) else None)
    dnm = (None if (d0 is None) else xa_air_v_dst_name(d0))
    dty = ("" if (d0 is None) else str(xa_air_v_dst_type(d0)))
    od0 = (sym("all") if (dnm is None) else (lambda v: (0 if (v is None) else v))(dm.get(dnm)))
    od = (
        sym("all")
        if (stringp(dnm) and al_truthy(xa_air_opt_l_dm_has_range_p(xa_air_v_val_facts(dnm, valtbl))))
        else od0
    )
    if (dnm is None):
        return xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
    elif (al_equal(op, "l.fix.word") and al_equal(dty, "val") and pairp(args)):
        nd = ((od | 7) if numberp(od) else sym("all"))
        return xa_air_opt_l_dm_mark_ops([nth(0, args)], nd, dm, chg)
    elif (al_equal(op, "l.val.bits") and al_equal(dty, "i64") and pairp(args)):
        return xa_air_opt_l_dm_mark_ops([nth(0, args)], od, dm, chg)
    elif (al_equal(op, "l.select") and
        (al_equal(dty, "i64") or al_equal(dty, "val")) and
        pairp(args) and
        pairp(tail(args)) and
        pairp(tail(tail(args)))):
        r1 = xa_air_opt_l_dm_mark_ops([nth(0, args)], sym("all"), dm, chg)
        return xa_air_opt_l_dm_mark_ops(tail(args), od, head(r1), tail(r1))
    elif (not al_equal(dty, "i64")):
        return xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
    elif (al_equal(op, "l.and") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
        c = xa_air_v_op_arg1(nth(1, args))
        if (al_truthy(xa_air_opt_l_dm_fx_p(c)) and (c >= 0) and (c < xa_air_opt_l_dm_lim())):
            nd = (c if al_eq(od, sym("all")) else (od & c))
            return xa_air_opt_l_dm_mark_ops([nth(0, args)], nd, dm, chg)
        else:
            return xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
    elif ((al_equal(op, "l.or") or al_equal(op, "l.xor")) and pairp(args) and pairp(tail(args))):
        return xa_air_opt_l_dm_mark_ops(args, od, dm, chg)
    elif ((al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            al_equal(op, "l.mul") or
            al_equal(op, "l.neg")) and
        pairp(args)):
        return xa_air_opt_l_dm_mark_ops(args, xa_air_opt_l_dm_fill_low(od), dm, chg)
    elif (al_equal(op, "l.shl") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
        k = xa_air_v_op_arg1(nth(1, args))
        if (al_truthy(xa_air_opt_l_dm_fx_p(k)) and (k >= 0) and (k < 58) and numberp(od)):
            return xa_air_opt_l_dm_mark_ops([nth(0, args)], (od >> (k & 63)), dm, chg)
        else:
            return xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
    else:
        return xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)

# Backward pass over instructions `i` down to `0`; returns `(dm . changed)`.
# local
def xa_air_opt_l_dm_back_insts(insts, i, valtbl, dm, chg):
    if (i < 0):
        return cons(dm, chg)
    else:
        r = xa_air_opt_l_dm_back_inst(al_vec_ref(insts, i), valtbl, dm, chg)
        return xa_air_opt_l_dm_back_insts(insts, al_wrap((i - 1)), valtbl, head(r), tail(r))

# Backward pass over blocks `b` down to `0`; returns `(dm . changed)`.
# local
def xa_air_opt_l_dm_back_blks(blocks, b, valtbl, dm, chg):
    if (b < 0):
        return cons(dm, chg)
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        r1 = (
            cons(dm, chg)
            if (tm is None)
            else xa_air_opt_l_dm_mark_ops(xa_air_term_args(tm), sym("all"), dm, chg)
        )
        insts = xa_air_blk_insts(blk)
        r2 = xa_air_opt_l_dm_back_insts(insts, al_wrap((al_len(insts) - 1)), valtbl, head(r1), tail(r1))
        return xa_air_opt_l_dm_back_blks(blocks, al_wrap((b - 1)), valtbl, head(r2), tail(r2))

# Run backward demand propagation to fixpoint (up to `left` sweeps); returns converged map or nil if unconverged.
# local
def xa_air_opt_l_dm_back_fix(blocks, nb, valtbl, dm, left):
    if (left <= 0):
        return None
    else:
        r = xa_air_opt_l_dm_back_blks(blocks, al_wrap((nb - 1)), valtbl, dm, None)
        if (tail(r) is None):
            return head(r)
        else:
            return xa_air_opt_l_dm_back_fix(blocks, nb, valtbl, head(r), al_wrap((left - 1)))

# Find the FIRST redundant `(= (v i64) (l.and x (i M)))` in `insts[i..n-1]`; returns `(cons vnm x-op)` or nil.
# Committing one mask removal per sweep and recomputing `lzm`/`dm` prevents simultaneous removals from invalidating each other.
# local
def xa_air_opt_l_dm_find_one_insts(insts, i, n, lzm, dm):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "l.and") and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
            vnm = xa_air_v_dst_name(head(dsts))
            m = xa_air_v_op_arg1(nth(1, args))
            d = dm.get(vnm)
            if (al_truthy(xa_air_opt_l_dm_fx_p(m)) and
                (m > 0) and
                (m < xa_air_opt_l_dm_lim()) and
                numberp(d) and
                (d > 0) and
                (d < xa_air_opt_l_dm_lim())):
                cleared = al_wrap((d - (d & m)))
                lzx = xa_air_opt_l_dm_op_lz(nth(0, args), lzm)
                if al_num_eq((cleared & lzx), cleared):
                    return cons(vnm, nth(0, args))
                else:
                    return xa_air_opt_l_dm_find_one_insts(insts, al_wrap((i + 1)), n, lzm, dm)
            else:
                return xa_air_opt_l_dm_find_one_insts(insts, al_wrap((i + 1)), n, lzm, dm)
        else:
            return xa_air_opt_l_dm_find_one_insts(insts, al_wrap((i + 1)), n, lzm, dm)

# Find the FIRST redundant mask across blocks `b..nb-1`; returns `(cons vnm x-op)` or nil.
# local
def xa_air_opt_l_dm_find_one_blks(blocks, b, nb, lzm, dm):
    if (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        hit = xa_air_opt_l_dm_find_one_insts(insts, 0, al_len(insts), lzm, dm)
        if (not (hit is None)):
            return hit
        else:
            return xa_air_opt_l_dm_find_one_blks(blocks, al_wrap((b + 1)), nb, lzm, dm)

# Drop the single dead `(= (vnm ...) ...)` definition across blocks `b..nb-1` immediately after substituting `vnm -> x`.
# local
def xa_air_opt_l_dm_drop_def_insts(insts, i, n, vnm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        match_p = (
            pairp(dsts) and
            (al_bool((tail(dsts) is None)) and al_equal(xa_air_v_dst_name(head(dsts)), vnm))
        )
        return xa_air_opt_l_dm_drop_def_insts(insts, al_wrap((i + 1)), n, vnm, (acc if al_truthy(match_p) else cons(ins, acc)))

# local
def xa_air_opt_l_dm_drop_def_blks(blocks, b, nb, vnm, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        ni = xa_air_opt_l_dm_drop_def_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), vnm, None)
        return xa_air_opt_l_dm_drop_def_blks(blocks, al_wrap((b + 1)), nb, vnm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Iterate single-mask removals up to `rem` sweeps, recomputing `lzm` and `dm` fresh after every removal.
# local
def xa_air_opt_l_dm_elim_iter(blocks, nb, blkidx, vt, rem, chg):
    if (rem <= 0):
        return cons(blocks, chg)
    else:
        lzm = xa_air_opt_l_dm_lz_blks(blocks, 0, nb, blkidx, vt, {})
        dm1 = xa_air_opt_l_dm_back_fix(blocks, nb, vt, {}, 8)
        hit = (None if (dm1 is None) else xa_air_opt_l_dm_find_one_blks(blocks, 0, nb, lzm, dm1))
        if (hit is None):
            return cons(blocks, chg)
        else:
            rep = map_put({}, head(hit), tail(hit))
            b1 = xa_air_opt_l_sl_apply_sm(blocks, 0, nb, rep, None)
            b2 = xa_air_opt_l_dm_drop_def_blks(b1, 0, nb, head(hit), None)
            return xa_air_opt_l_dm_elim_iter(b2, nb, blkidx, vt, al_wrap((rem - 1)), True)

# Stamp `(attr tag0 t)` onto any `(l.fix.word x)` lacking `tag0` whose input `x` has proven `lz >= 7` in `lzm`.
# local
def xa_air_opt_l_dm_tag0_insts(insts, i, n, lzm, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        at = xa_air_inst_attrs(ins)
        add_t0 = (
            al_equal(op, "l.fix.word") and
            (
                pairp(args) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "tag0")))) and
                    al_bool(al_num_eq((xa_air_opt_l_dm_op_lz(head(args), lzm) & 7), 7))
                )
            )
        )
        nins = (
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op0,
                args,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                cons(["tag0", True], at)
            )
            if al_truthy(add_t0)
            else ins
        )
        return xa_air_opt_l_dm_tag0_insts(insts, al_wrap((i + 1)), n, lzm, cons(nins, acc), (chg if al_truthy(chg) else add_t0))

# Apply `xa-air-opt-l-dm-tag0-insts` across blocks `b..nb-1`; returns `(blocks1 . changed)`.
# local
def xa_air_opt_l_dm_tag0_blks(blocks, b, nb, lzm, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_opt_l_dm_tag0_insts(insts, 0, al_len(insts), lzm, None, None)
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
        return xa_air_opt_l_dm_tag0_blks(blocks, al_wrap((b + 1)), nb, lzm, cons(nblk, acc), (chg if al_truthy(chg) else tail(r)))

# Public AIR-L pass: eliminate `i64` `l.and x (i M)` masks one-at-a-time with fresh demand/known-zero recomputation,
# then compute fresh `lzm` on the rewritten IR before re-stamping proven `(attr tag0 t)` on `l.fix.word`.
def xa_air_opt_l_demanded_mask_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if (nb <= 0):
        return fn
    else:
        vt = xa_air_fn_valtbl(fn)
        bi = xa_air_fn_blkidx(fn)
        er = xa_air_opt_l_dm_elim_iter(blocks, nb, bi, vt, 64, None)
        b1 = head(er)
        lzm_final = xa_air_opt_l_dm_lz_blks(b1, 0, nb, bi, vt, {})
        t0r = xa_air_opt_l_dm_tag0_blks(b1, 0, nb, lzm_final, None, None)
        if ((tail(er) is None) and (tail(t0r) is None)):
            return fn
        else:
            return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, head(t0r), bi))

# Check if block `blk` is a pure 3-inst fixnum type-guard (`l.val.bits p; l.and 7; l.eq 0; br c next trap`).
# Returns `(list pnm next-id bits-inst m1-nm c2-nm)` or nil.
def xa_air_opt_l_sl_fix_guard(blk, blks, blkidx):
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    if ((not al_num_eq(al_len(insts), 3)) or
        (tm is None) or
        al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")) or
        (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return None
    else:
        i0 = insts[0]
        i1 = insts[1]
        i2 = insts[2]
        targs = xa_air_term_args(tm)
        if (al_equal(str(xa_air_inst_op(i0)), "l.val.bits") and
            al_equal(str(xa_air_inst_op(i1)), "l.and") and
            al_equal(str(xa_air_inst_op(i2)), "l.eq") and
            al_num_eq(xa_list_len(targs), 3) and
            al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) and
            (nth(2, nth(1, targs)) is None) and
            al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")) and
            (nth(2, nth(2, targs)) is None) and
            pairp(xa_air_inst_args(i0)) and
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i0))), sym("var"))):
            b0 = xa_air_v_dst_name(head(xa_air_inst_dsts(i0)))
            a1 = xa_air_inst_args(i1)
            m1 = xa_air_v_dst_name(head(xa_air_inst_dsts(i1)))
            a2 = xa_air_inst_args(i2)
            c2 = xa_air_v_dst_name(head(xa_air_inst_dsts(i2)))
            tid = blkidx.get(nth(1, nth(1, targs)))
            fid = blkidx.get(nth(1, nth(2, targs)))
            if (pairp(a1) and
                pairp(tail(a1)) and
                al_equal(nth(0, a1), [sym("var"), b0]) and
                al_equal(nth(1, a1), [sym("imm-i"), 7]) and
                pairp(a2) and
                pairp(tail(a2)) and
                al_equal(nth(0, a2), [sym("var"), m1]) and
                al_equal(nth(1, a2), [sym("imm-i"), 0]) and
                al_equal(nth(0, targs), [sym("var"), c2]) and
                numberp(tid) and
                numberp(fid) and
                al_truthy((
                    lambda fb:
                        (
                            lambda ft:
                                (
                                    al_bool(al_num_eq(al_len(xa_air_blk_insts(fb)), 0)) and
                                    (al_bool((not (ft is None))) and al_equal(str(xa_air_term_op(ft)), "trap"))
                                )
                        )(xa_air_blk_term(fb))
                )(al_vec_ref(blks, fid)))):
                return [xa_air_v_op_arg1(head(xa_air_inst_args(i0))), tid, i0, m1, c2]
            else:
                return None
        else:
            return None

# True when none of the dropped peeled-guard temporary SSA names in `drops` are referenced by `insts` or `rv`.
# local
def xa_air_opt_l_sl_drops_unused_p(drops, insts, rv):
    if (drops is None):
        return True
    elif (al_truthy(xa_air_opt_l_ic_ops_use_p([rv], head(drops))) or
        al_truthy(xa_air_opt_l_ic_vec_uses_p(insts, 0, al_len(insts), head(drops)))):
        return None
    else:
        return xa_air_opt_l_sl_drops_unused_p(tail(drops), insts, rv)

# Walk linear fixnum entry-guard blocks from `bid` to a single pure straight-line body block.
# Returns `(list body-blk guarded-pnames-set hoisted-bits-insts-fwd)` or nil.
# local
def xa_air_opt_l_sl_peel_guards(bid, blks, blkidx, left, gp_m, bits_acc, drops):
    if (left <= 0):
        return None
    else:
        blk = al_vec_ref(blks, bid)
        rv = xa_air_opt_l_ic_ret1(blk)
        if (not (rv is None)):
            insts = xa_air_blk_insts(blk)
            if ((al_len(insts) <= 280) and
                al_eq(xa_air_v_op_tag(rv), sym("var")) and
                (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))) and
                al_truthy(xa_air_opt_l_ic_arm_ok_p(insts, 0, al_len(insts))) and
                al_truthy(xa_air_opt_l_sl_drops_unused_p(drops, insts, rv))):
                return [blk, gp_m, reverse(bits_acc)]
            else:
                return None
        else:
            g = xa_air_opt_l_sl_fix_guard(blk, blks, blkidx)
            if (g is None):
                return None
            else:
                return xa_air_opt_l_sl_peel_guards(nth(1, g), blks, blkidx, al_wrap((left - 1)), map_put(gp_m, nth(0, g), True), cons(nth(2, g), bits_acc), cons(nth(3, g), cons(nth(4, g), drops)))

# True when fact list `fs` contains only `"fix"` and/or `("range" lo hi)` facts (never var-referencing facts like `len-of`).
# Allow `"fix"`, `(range lo hi)`, `(len-is K)`, and `(kind T)` facts on loop-splice candidates.
# local
def xa_air_opt_l_sl_facts_ok_p(fs):
    if (fs is None):
        return True
    elif al_equal(str(head(fs)), "fix"):
        return xa_air_opt_l_sl_facts_ok_p(tail(fs))
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        pairp(tail(head(fs))) and
        pairp(tail(tail(head(fs)))) and
        numberp(nth(1, head(fs))) and
        numberp(nth(2, head(fs)))):
        return xa_air_opt_l_sl_facts_ok_p(tail(fs))
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "len-is") and
        pairp(tail(head(fs))) and
        (tail(tail(head(fs))) is None) and
        numberp(nth(1, head(fs)))):
        return xa_air_opt_l_sl_facts_ok_p(tail(fs))
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "kind") and
        pairp(tail(head(fs))) and
        (tail(tail(head(fs))) is None)):
        return xa_air_opt_l_sl_facts_ok_p(tail(fs))
    else:
        return None

# Seed `gp-m` with every parameter in `ps` that carries `"fix"`, returning `'reject` on any non-fix/non-range fact.
# local
def xa_air_opt_l_sl_seed_param_fix(ps, gp_m):
    if (ps is None):
        return gp_m
    else:
        p = head(ps)
        fs = xa_air_v_param_facts(p)
        if (fs is None):
            return xa_air_opt_l_sl_seed_param_fix(tail(ps), gp_m)
        elif al_truthy(xa_air_opt_l_sl_facts_ok_p(fs)):
            return xa_air_opt_l_sl_seed_param_fix(tail(ps), (
                map_put(gp_m, xa_air_v_param_name(p), True)
                if al_truthy(xa_air_v_has_fact_p(fs, "fix"))
                else gp_m
            ))
        else:
            return sym("reject")

# True when every parameter in `ps` carries only plain, `(fix)`, or `(range lo hi)` facts.
# local
def xa_air_opt_l_sl_params_fix_only_p(ps):
    return al_bool((not al_eq(xa_air_opt_l_sl_seed_param_fix(ps, {}), sym("reject"))))

# Collect `l.fix.word` and fixnum `h.const` definitions across `insts[i..n-1]` into `gp`.
# local
def xa_air_opt_l_sl_fix_insts(insts, i, n, gp):
    if (i >= n):
        return gp
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        d0 = (head(dsts) if (pairp(dsts) and (tail(dsts) is None)) else None)
        dnm = (None if (d0 is None) else xa_air_v_dst_name(d0))
        is_fx = (
            (
                True
                if al_equal(op, "l.fix.word")
                else (
                    (
                        (
                            (
                                xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))
                                if numberp(xa_air_v_op_arg1(head(args)))
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
                    if al_equal(op, "h.const")
                    else None
                )
            )
            if stringp(dnm)
            else None
        )
        return xa_air_opt_l_sl_fix_insts(insts, al_wrap((i + 1)), n, (map_put(gp, dnm, True) if al_truthy(is_fx) else gp))

# Collect `l.fix.word` and fixnum `h.const` definitions across `blks[b..nb-1]` into `gp`.
# local
def xa_air_opt_l_sl_fix_blks(blks, b, nb, gp):
    if (b >= nb):
        return gp
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_opt_l_sl_fix_blks(blks, al_wrap((b + 1)), nb, xa_air_opt_l_sl_fix_insts(insts, 0, al_len(insts), gp))

# Candidate descriptor `(list fn body-blk gp-m bits-insts)` for a straight-line pure helper, or nil.
# local
def xa_air_opt_l_sl_cand_desc(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    vt = xa_air_fn_valtbl(fn)
    if ((nb <= 0) or
        (not mapp(xa_air_fn_blkidx(fn))) or
        (not mapp(vt)) or
        (not al_equal(xa_air_fn_caps(fn), 0)) or
        al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)) or
        (not al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(fn), vt))) or
        (not al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1))):
        return None
    else:
        ep = xa_air_blk_params(blks[0])
        bps = (xa_air_fn_params(fn) if (ep is None) else ep)
        gp0 = xa_air_opt_l_sl_seed_param_fix(bps, {})
        if al_eq(gp0, sym("reject")):
            return None
        else:
            r = xa_air_opt_l_sl_peel_guards(0, blks, xa_air_fn_blkidx(fn), 8, gp0, None, None)
            if (r is None):
                return None
            else:
                return [fn, nth(0, r), nth(1, r), nth(2, r)]

# Index pure straight-line helpers (incl. guarded `ffi-export` helpers) by function name.
# local
def xa_air_opt_l_sl_collect(fns, m):
    if (fns is None):
        return m
    else:
        d = xa_air_opt_l_sl_cand_desc(head(fns))
        return xa_air_opt_l_sl_collect(tail(fns), (m if (d is None) else map_put(m, str(xa_air_fn_name(head(fns))), d)))

# Check that every caller argument's type in `caller-vt` matches its corresponding callee parameter type.
# local
def xa_air_opt_l_sl_args_ty_ok_p(ps, args, caller_vt):
    if ((ps is None) and (args is None)):
        return True
    elif ((ps is None) or (args is None)):
        return None
    else:
        aty = xa_air_v_op_type(head(args), caller_vt)
        if ((not (aty is None)) and al_equal(str(aty), str(xa_air_v_param_type(head(ps))))):
            return xa_air_opt_l_sl_args_ty_ok_p(tail(ps), tail(args), caller_vt)
        else:
            return None

# Walk linear single-pred entry fixnum guards of a caller function to collect entry-proved fixnum params.
# local
def xa_air_opt_l_sl_entry_fix_walk(bid, blks, blkidx, ic, seen, left, fm):
    if ((left <= 0) or (bid in seen)):
        return fm
    else:
        g = xa_air_opt_l_sl_fix_guard(al_vec_ref(blks, bid), blks, blkidx)
        if (g is None):
            return fm
        else:
            nid = nth(1, g)
            if (al_num_eq(nid, 0) or (not al_num_eq(ic.get(nid), 1))):
                return fm
            else:
                return xa_air_opt_l_sl_entry_fix_walk(nid, blks, blkidx, ic, map_put(seen, bid, True), al_wrap((left - 1)), map_put(fm, nth(0, g), True))

# Collect vars in `insts[i..n-1]` statically known to hold tagged fixnums (`l.fix.word`, integer `h.const`, or `l.select`).
# local
def xa_air_opt_l_sl_insts_fix(insts, i, n, fm):
    if (i >= n):
        return fm
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        if (not (pairp(dsts) and (tail(dsts) is None))):
            return xa_air_opt_l_sl_insts_fix(insts, al_wrap((i + 1)), n, fm)
        else:
            dn = xa_air_v_dst_name(head(dsts))
            op0 = xa_air_inst_op(ins)
            op = (op0 if stringp(op0) else str(op0))
            args = xa_air_inst_args(ins)
            is_fx = (True if al_equal(op, "l.fix.word") else (True if (al_equal(op, "h.const") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) and
                al_truthy((
                    lambda k:
                        (
                            numberp(k) and
                            (
                                al_bool((not f64p(k))) and
                                (al_bool((k >= -1152921504606846976)) and al_bool((k <= 1152921504606846975)))
                            )
                        )
                )(xa_air_v_op_arg1(head(args))))) else (True if (al_equal(op, "l.select") and
                al_num_eq(xa_list_len(args), 3) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
                (xa_air_v_op_arg1(nth(1, args)) in fm) and
                al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) and
                (xa_air_v_op_arg1(nth(2, args)) in fm)) else None)))
            return xa_air_opt_l_sl_insts_fix(insts, al_wrap((i + 1)), n, (map_put(fm, dn, True) if al_truthy(is_fx) else fm))

# Sweep all blocks `b..nb-1` to collect known-fixnum SSA vars into `fm`.
# local
def xa_air_opt_l_sl_blks_fix(blks, b, nb, fm):
    if (b >= nb):
        return fm
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_opt_l_sl_blks_fix(blks, al_wrap((b + 1)), nb, xa_air_opt_l_sl_insts_fix(insts, 0, al_len(insts), fm))

# Build caller known-fixnum var map (entry-guarded params when no catch handler exists + `l.fix.word` + int `h.const` + `l.select`).
# Note: `xa-air-opt-l-sl-fix-guard` requires every failure edge to be an empty 0-inst `(trap ...)` block with 0 successors,
# and each peeled guard block has strictly 3 pure ALU ops (0 calls), so every call in `fn` is strictly dominated by all peeled guards.
# local
def xa_air_opt_l_sl_caller_fix_map(fn, blks, nb):
    bi = xa_air_fn_blkidx(fn)
    ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, {})
    __th_1 = (
        xa_air_opt_l_sl_entry_fix_walk(0, blks, bi, ic, {}, 8, {})
        if ((nb > 0) and (not al_truthy(xa_air_opt_has_handler_p(blks, 0, nb))))
        else {}
    )
    __th_2 = xa_air_opt_l_sl_blks_fix(blks, 0, nb, __th_1)
    return xa_air_opt_l_sl_blks_fix(blks, 0, nb, __th_2)

# Check that every guarded or `(fix)`-annotated parameter in `gp-m` receives a caller argument proven `fix` in `caller-vt` or `caller-fm`.
# local
def xa_air_opt_l_sl_args_fix_p(ps, args, gp_m, caller_vt, caller_fm):
    if ((ps is None) or (args is None)):
        return True
    elif (xa_air_v_param_name(head(ps)) in gp_m):
        if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            al_truthy((
                lambda an:
                    (True if (an in caller_fm) else xa_air_v_has_fact_p(xa_air_v_val_facts(an, caller_vt), "fix"))
            )(xa_air_v_op_arg1(head(args))))):
            return xa_air_opt_l_sl_args_fix_p(tail(ps), tail(args), gp_m, caller_vt, caller_fm)
        else:
            return None
    else:
        return xa_air_opt_l_sl_args_fix_p(tail(ps), tail(args), gp_m, caller_vt, caller_fm)

# Substitute one AIR operand through var-replacement map `sm` (var-name -> operand).
# local
def xa_air_opt_l_sl_sub_op(o, sm):
    tg = xa_air_v_op_tag(o)
    if al_eq(tg, sym("var")):
        h = sm.get(xa_air_v_op_arg1(o))
        if (h is None):
            return o
        else:
            return h
    elif al_eq(tg, sym("blk-ref")):
        return [sym("blk-ref"), nth(1, o), xa_air_opt_l_sl_sub_ops(nth(2, o), sm, None)]
    elif (al_eq(tg, sym("sw-arm")) and pairp(nth(2, o)) and al_eq(head(nth(2, o)), sym("blk-ref"))):
        br = nth(2, o)
        return [
            sym("sw-arm"),
            nth(1, o),
            [sym("blk-ref"), nth(1, br), xa_air_opt_l_sl_sub_ops(nth(2, br), sm, None)]
        ]
    else:
        return o

# Substitute an operand list through `sm`.
# local
def xa_air_opt_l_sl_sub_ops(ops, sm, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_opt_l_sl_sub_ops(tail(ops), sm, cons(xa_air_opt_l_sl_sub_op(head(ops), sm), acc))

# Seed parameter substitution map `p_i -> arg_i`.
# local
def xa_air_opt_l_sl_bind_params(ps, args, sm):
    if ((ps is None) or (args is None)):
        return sm
    else:
        return xa_air_opt_l_sl_bind_params(tail(ps), tail(args), map_put(sm, xa_air_v_param_name(head(ps)), head(args)))

# Splice renamed callee instructions `i..n-1` onto `acc`, extending local rename map `lm`.
# local
def xa_air_opt_l_sl_splice(cinsts, i, n, pfx, lm, acc):
    if (i >= n):
        return cons(acc, lm)
    else:
        ins = al_vec_ref(cinsts, i)
        d0 = head(xa_air_inst_dsts(ins))
        onm = xa_air_v_dst_name(d0)
        nnm = (pfx + onm)
        nargs = xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), lm, None)
        nins = xa_air_mk_inst(
            [[nnm, xa_air_v_dst_type(d0)]],
            xa_air_inst_op(ins),
            nargs,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
        return xa_air_opt_l_sl_splice(cinsts, al_wrap((i + 1)), n, pfx, map_put(lm, onm, [sym("var"), nnm]), cons(nins, acc))

# Splice renamed callee list instructions onto `acc`, extending local rename map `lm`.
# local
def xa_air_opt_l_sl_splice_list(xs, pfx, lm, acc):
    if (xs is None):
        return cons(acc, lm)
    else:
        ins = head(xs)
        d0 = head(xa_air_inst_dsts(ins))
        onm = xa_air_v_dst_name(d0)
        nnm = (pfx + onm)
        nargs = xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), lm, None)
        nins = xa_air_mk_inst(
            [[nnm, xa_air_v_dst_type(d0)]],
            xa_air_inst_op(ins),
            nargs,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
        return xa_air_opt_l_sl_splice_list(tail(xs), pfx, map_put(lm, onm, [sym("var"), nnm]), cons(nins, acc))

# True when no key in `ks` starts with string prefix `pfx`.
# local
def xa_air_opt_l_sl_pfx_free_keys_p(ks, pfx, plen):
    if (ks is None):
        return True
    elif al_truthy((
        lambda k:
            ((string_eq_at(k, 0, pfx) if (al_len(k) >= plen) else None) if stringp(k) else None)
    )(head(ks))):
        return None
    else:
        return xa_air_opt_l_sl_pfx_free_keys_p(tail(ks), pfx, plen)

# Choose a fresh prefix `<base><k>_` guaranteed unused as a prefix of any SSA var or block label in `fn`.
# local
def xa_air_opt_l_sl_fresh_pfx(base, vks, bks, k):
    pfx = (base + (str(k) + "_"))
    if (al_truthy(xa_air_opt_l_sl_pfx_free_keys_p(vks, pfx, al_len(pfx))) and
        al_truthy(xa_air_opt_l_sl_pfx_free_keys_p(bks, pfx, al_len(pfx)))):
        return pfx
    else:
        return xa_air_opt_l_sl_fresh_pfx(base, vks, bks, al_wrap((k + 1)))

# True when a direct `call`/`call.u` instruction has no attributes or ownership facts blocking AIR-L splicing
# (a `(ret-guard "fix")` attr is allowed iff the callee's return value is independently proved `"fix"` at the splice site).
# local
def xa_air_opt_l_sl_call_attrs_ok_p(ins, caller_vt):
    attrs = xa_air_inst_attrs(ins)
    facts = xa_air_inst_facts(ins)
    rg = xa_air_v_get_attr(attrs, "ret-guard")
    return (
        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "noinline")))) and
        (
            al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "cap")))) and
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "caps")))) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "abi")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "handler")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))) and
                            (
                                (al_bool((rg is None)) or al_equal(tail(rg), "fix")) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_fact_p(facts, "unique")))) and
                                    (
                                        al_bool((not al_truthy(xa_air_v_has_fact_p(facts, "consuming")))) and
                                        al_bool((not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), caller_vt))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when any parameter in `ps` carries declared AIR facts that caller arguments must cover.
# local
def xa_air_opt_l_sl_params_have_facts_p(ps):
    if (ps is None):
        return None
    elif (not (xa_air_v_param_facts(head(ps)) is None)):
        return True
    else:
        return xa_air_opt_l_sl_params_have_facts_p(tail(ps))

# Tighten `[lo . hi]` range `r` of var `vn` using dominating single-pred branch bounds `(lo-m . hi-m)` in `dom-b`.
# local
def xa_air_opt_l_sl_apply_dom_b(vn, r, dom_b):
    if ((r is None) or (dom_b is None)):
        return r
    else:
        lo_m = head(dom_b)
        hi_m = tail(dom_b)
        lo0 = head(r)
        hi0 = tail(r)
        lo1 = ((lambda dl: (dl if (dl > lo0) else lo0))(lo_m.get(vn)) if (vn in lo_m) else lo0)
        hi1 = ((lambda dh: (dh if (dh < hi0) else hi0))(hi_m.get(vn)) if (vn in hi_m) else hi0)
        if (lo1 <= hi1):
            return cons(lo1, hi1)
        else:
            return r

# Extract proven `[lo . hi]` untagged fixnum range from a leaf `i64` bits operand (`l.val.bits` or `imm-i` mult-of-8).
# local
def xa_air_opt_l_sl_bits_leaf(opnd, valtbl, blocks, dom_b):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(opnd)
        if (numberp(k) and (not f64p(k)) and al_num_eq((k % 8), 0) and al_truthy(xa_air_opt_l_af_s60_p(k))):
            return cons(al_div(k, 8), al_div(k, 8))
        else:
            return None
    elif al_eq(tg, sym("var")):
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl)
        b = (-1 if (ve is None) else nth(3, ve))
        idx = (-1 if (ve is None) else nth(4, ve))
        if (not (numberp(b) and (b >= 0) and numberp(idx) and (idx >= 0))):
            return None
        else:
            ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx)
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (al_equal(op, "l.val.bits") and pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
                vn = xa_air_v_op_arg1(head(as_))
                return xa_air_opt_l_sl_apply_dom_b(vn, xa_air_opt_kb_param_rng(xa_air_v_val_facts(vn, valtbl)), dom_b)
            else:
                return None
    else:
        return None

# Extract proven `[lo . hi]` untagged fixnum range from a leaf or `l.add`/`l.sub` of two leaf `i64` bits operands.
# local
def xa_air_opt_l_sl_bits_range(opnd, valtbl, blocks, dom_b):
    r0 = xa_air_opt_l_sl_bits_leaf(opnd, valtbl, blocks, dom_b)
    if pairp(r0):
        return r0
    elif (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl)
        b = (-1 if (ve is None) else nth(3, ve))
        idx = (-1 if (ve is None) else nth(4, ve))
        if (not (numberp(b) and (b >= 0) and numberp(idx) and (idx >= 0))):
            return None
        else:
            ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx)
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(xa_list_len(as_), 2)):
                r1 = xa_air_opt_l_sl_bits_leaf(nth(0, as_), valtbl, blocks, dom_b)
                r2 = xa_air_opt_l_sl_bits_leaf(nth(1, as_), valtbl, blocks, dom_b)
                if (pairp(r1) and pairp(r2)):
                    nlo = ((head(r1) + head(r2)) if al_equal(op, "l.add") else (head(r1) - tail(r2)))
                    nhi = ((tail(r1) + tail(r2)) if al_equal(op, "l.add") else (tail(r1) - head(r2)))
                    if (al_truthy(xa_air_opt_l_af_s60_p(nlo)) and al_truthy(xa_air_opt_l_af_s60_p(nhi))):
                        return cons(nlo, nhi)
                    else:
                        return None
                else:
                    return None
            else:
                return None

# Extract proven `[lo . hi]` fixnum range from constant `h.const`/`imm-i`, `l.fix.word (l.and _ (i 8*m))`,
# or `l.fix.word` of ranged `l.val.bits` / `l.add`/`l.sub` expression (tightened by `dom-b`), or nil.
# local
def xa_air_opt_l_sl_arg_range_leaf(a, valtbl, blocks, dom_b):
    if (al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
        al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(a)))):
        return cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(a))
    elif al_eq(xa_air_v_op_tag(a), sym("var")):
        an = xa_air_v_op_arg1(a)
        pr = xa_air_opt_l_sl_apply_dom_b(an, xa_air_opt_kb_param_rng(xa_air_v_val_facts(an, valtbl)), dom_b)
        if pairp(pr):
            return pr
        else:
            ve = xa_air_v_val_entry(an, valtbl)
            b = (-1 if (ve is None) else nth(3, ve))
            idx = (-1 if (ve is None) else nth(4, ve))
            if (numberp(b) and (b >= 0) and numberp(idx) and (idx >= 0)):
                ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx)
                op = str(xa_air_inst_op(ins))
                as_ = xa_air_inst_args(ins)
                if (al_equal(op, "h.const") and
                    pairp(as_) and
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
                    al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(head(as_))))):
                    return cons(xa_air_v_op_arg1(head(as_)), xa_air_v_op_arg1(head(as_)))
                elif (al_equal(op, "l.fix.word") and pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
                    br = xa_air_opt_l_sl_bits_range(head(as_), valtbl, blocks, dom_b)
                    if pairp(br):
                        return br
                    else:
                        ve2 = xa_air_v_val_entry(xa_air_v_op_arg1(head(as_)), valtbl)
                        b2 = (-1 if (ve2 is None) else nth(3, ve2))
                        i2 = (-1 if (ve2 is None) else nth(4, ve2))
                        if (numberp(b2) and (b2 >= 0) and numberp(i2) and (i2 >= 0)):
                            in2 = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b2)), i2)
                            vi = (
                                xa_air_opt_l_af_var_imm(xa_air_inst_args(in2))
                                if al_equal(str(xa_air_inst_op(in2)), "l.and")
                                else None
                            )
                            if ((not (vi is None)) and
                                al_truthy(xa_air_opt_l_af_u60_p(tail(vi))) and
                                al_num_eq((tail(vi) % 8), 0)):
                                return cons(0, al_div(tail(vi), 8))
                            else:
                                return None
                        else:
                            return None
                else:
                    return None
            else:
                return None
    else:
        return None

# Extend `xa-air-opt-l-sl-arg-range-leaf` by one `l.select` join (`min(lo1, lo2) .. max(hi1, hi2)`).
# local
def xa_air_opt_l_sl_arg_range_dh(a, valtbl, blocks, dom_hi):
    r0 = xa_air_opt_l_sl_arg_range_leaf(a, valtbl, blocks, dom_hi)
    if (not (r0 is None)):
        return r0
    elif (not al_eq(xa_air_v_op_tag(a), sym("var"))):
        return None
    else:
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(a), valtbl)
        b = (-1 if (ve is None) else nth(3, ve))
        idx = (-1 if (ve is None) else nth(4, ve))
        if (not (numberp(b) and (b >= 0) and numberp(idx) and (idx >= 0))):
            return None
        else:
            ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx)
            as_ = xa_air_inst_args(ins)
            if (al_equal(str(xa_air_inst_op(ins)), "l.select") and al_num_eq(xa_list_len(as_), 3)):
                r1 = xa_air_opt_l_sl_arg_range_leaf(nth(1, as_), valtbl, blocks, dom_hi)
                r2 = xa_air_opt_l_sl_arg_range_leaf(nth(2, as_), valtbl, blocks, dom_hi)
                if ((not (r1 is None)) and (not (r2 is None))):
                    return cons(
                        (head(r1) if (head(r1) < head(r2)) else head(r2)),
                        (tail(r1) if (tail(r1) > tail(r2)) else tail(r2))
                    )
                else:
                    return None
            else:
                return None

# local
def xa_air_opt_l_sl_arg_range(a, valtbl, blocks):
    return xa_air_opt_l_sl_arg_range_dh(a, valtbl, blocks, None)

# True when every fact in `need` is covered by `caller-fm` (`"fix"`), proven range `cr` (`(range lo hi)`/`"fix"`), or `caller-vt`.
# local
def xa_air_opt_l_sl_need_covered_p(need, a, bp, caller_vt, caller_blks, caller_fm, cr):
    if (need is None):
        return True
    else:
        f = head(need)
        if ((al_equal(f, "fix") and
                ((not (cr is None)) or
                    (al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in caller_fm)))) or
            ((not (cr is None)) and
                pairp(f) and
                al_equal(str(head(f)), "range") and
                al_num_eq(xa_list_len(f), 3) and
                numberp(nth(1, f)) and
                numberp(nth(2, f)) and
                (head(cr) >= nth(1, f)) and
                (tail(cr) <= nth(2, f))) or
            (al_eq(xa_air_v_op_tag(a), sym("var")) and
                al_truthy(xa_air_opt_licm_facts_sub_p([f], xa_air_v_val_facts(xa_air_v_op_arg1(a), caller_vt))))):
            return xa_air_opt_l_sl_need_covered_p(tail(need), a, bp, caller_vt, caller_blks, caller_fm, cr)
        else:
            return None

# Verify caller arguments cover callee parameter facts (with optional dominating-guard `dom-hi` range tightening).
# local
def xa_air_opt_l_sl_args_facts_ok_dh(cargs, bps, caller_vt, caller_blks, caller_fm, dom_hi):
    if ((cargs is None) or (bps is None)):
        return (al_bool((cargs is None)) and al_bool((bps is None)))
    else:
        a = head(cargs)
        bp = head(bps)
        need = xa_air_v_param_facts(bp)
        aty = xa_air_v_op_type(a, caller_vt)
        pty = xa_air_v_param_type(bp)
        cr = (None if (need is None) else xa_air_opt_l_sl_arg_range_dh(a, caller_vt, caller_blks, dom_hi))
        if ((not (aty is None)) and
            al_truthy(xa_air_type_eq_p(aty, pty)) and
            ((need is None) or
                al_truthy(xa_air_opt_ll_args_ok_p([a], [bp], caller_vt, caller_blks)) or
                al_truthy(xa_air_opt_l_sl_need_covered_p(need, a, bp, caller_vt, caller_blks, caller_fm, cr)))):
            return xa_air_opt_l_sl_args_facts_ok_dh(tail(cargs), tail(bps), caller_vt, caller_blks, caller_fm, dom_hi)
        else:
            return None

# local
def xa_air_opt_l_sl_args_facts_ok_p(cargs, bps, caller_vt, caller_blks, caller_fm):
    return xa_air_opt_l_sl_args_facts_ok_dh(cargs, bps, caller_vt, caller_blks, caller_fm, None)

# Verify caller arguments cover callee parameter facts (when any parameter declares facts).
# local
def xa_air_opt_l_sl_pfs_ok_p(bps, cargs, caller_vt, caller_blks, caller_fm):
    if (not al_truthy(xa_air_opt_l_sl_params_have_facts_p(bps))):
        return True
    else:
        return xa_air_opt_l_sl_args_facts_ok_p(cargs, bps, caller_vt, caller_blks, caller_fm)

# True when `need` destination facts on a call are covered by the callee's return operand or its substituted caller var.
# local
def xa_air_opt_l_sl_ret_facts_ok_p(need, rv_cal, rv_sub, callee, caller_vt):
    callee_vt = xa_air_fn_valtbl(callee)
    cblks = xa_air_fn_blocks(callee)
    if (need is None):
        return True
    elif (al_eq(xa_air_v_op_tag(rv_cal), sym("var")) and
        al_truthy(xa_air_opt_l_sl_need_covered_p(need, rv_cal, None, callee_vt, cblks, xa_air_opt_l_sl_caller_fix_map(callee, cblks, al_len(cblks)), xa_air_opt_l_sl_arg_range(rv_cal, callee_vt, cblks)))):
        return True
    elif (al_eq(xa_air_v_op_tag(rv_sub), sym("var")) and
        al_truthy(xa_air_opt_licm_facts_sub_p(need, xa_air_v_val_facts(xa_air_v_op_arg1(rv_sub), caller_vt)))):
        return True
    else:
        return None

# Scan one block's instructions `i..n-1`, splicing calls to straight-line pure helpers in `cands`.
# local
def xa_air_opt_l_sl_blk_insts(insts, i, n, cands, self_nm, caller_vt, caller_blks, caller_fm, max_sz, pfx0, sm, cnt, acc, chg):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), sm, cnt, chg, caller_fm]
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        cal_nm = (
            xa_air_v_callee_name(args)
            if ((al_equal(op, "call") or al_equal(op, "call.u")) and
                pairp(dsts) and
                (tail(dsts) is None) and
                pairp(args) and
                al_truthy(xa_air_opt_l_sl_call_attrs_ok_p(ins, caller_vt)))
            else None
        )
        desc = (cands.get(cal_nm) if (stringp(cal_nm) and (not al_equal(cal_nm, self_nm))) else None)
        callee = (None if (desc is None) else nth(0, desc))
        cargs = (None if (desc is None) else xa_air_opt_l_sl_sub_ops(tail(args), sm, None))
        bps = (
            None
            if (desc is None)
            else (
                lambda cb0:
                    (lambda ep: (xa_air_fn_params(callee) if (ep is None) else ep))(xa_air_blk_params(cb0))
            )(xa_air_fn_blocks(callee)[0])
        )
        body_b = (None if (desc is None) else nth(1, desc))
        rv0 = (None if (body_b is None) else xa_air_opt_l_ic_ret1(body_b))
        need_f0 = xa_air_inst_facts(ins)
        need_f = (
            cons("fix", need_f0)
            if ((not (xa_air_v_get_attr(xa_air_inst_attrs(ins), "ret-guard") is None)) and
                (not al_truthy(xa_air_v_has_fact_p(need_f0, "fix"))))
            else need_f0
        )
        if ((not (desc is None)) and
            (al_len(xa_air_blk_insts(nth(1, desc))) <= max_sz) and
            al_num_eq(xa_list_len(cargs), xa_list_len(bps)) and
            al_equal(str(xa_air_v_dst_type(head(dsts))), str(head(xa_air_fn_rets(callee)))) and
            al_truthy(xa_air_opt_l_sl_args_ty_ok_p(bps, tail(args), caller_vt)) and
            al_truthy(xa_air_opt_l_sl_args_fix_p(bps, cargs, nth(2, desc), caller_vt, caller_fm)) and
            al_truthy(xa_air_opt_l_sl_pfs_ok_p(bps, cargs, caller_vt, caller_blks, caller_fm)) and
            al_truthy(xa_air_opt_l_sl_ret_facts_ok_p(need_f, rv0, xa_air_opt_l_sl_sub_op(rv0, xa_air_opt_l_sl_bind_params(bps, cargs, {})), callee, caller_vt))):
            lm0 = xa_air_opt_l_sl_bind_params(bps, cargs, {})
            pfx = (pfx0 + (str(cnt) + "_"))
            sp0 = xa_air_opt_l_sl_splice_list(nth(3, desc), pfx, lm0, acc)
            sp = xa_air_opt_l_sl_splice(xa_air_blk_insts(body_b), 0, al_len(xa_air_blk_insts(body_b)), pfx, tail(sp0), head(sp0))
            rv = xa_air_opt_l_sl_sub_op(rv0, tail(sp))
            if al_eq(xa_air_v_op_tag(rv), sym("var")):
                fm1 = (
                    map_put(caller_fm, xa_air_v_op_arg1(rv), True)
                    if al_truthy(xa_air_opt_l_sl_ret_facts_ok_p(["fix"], rv0, xa_air_opt_l_sl_sub_op(rv0, lm0), callee, caller_vt))
                    else caller_fm
                )
                return xa_air_opt_l_sl_blk_insts(insts, al_wrap((i + 1)), n, cands, self_nm, caller_vt, caller_blks, fm1, max_sz, pfx0, map_put(sm, xa_air_v_dst_name(head(dsts)), rv), al_wrap((cnt + 1)), head(sp), True)
            else:
                nins = (
                    ins
                    if al_num_eq(al_len(sm), 0)
                    else xa_air_mk_inst(
                        dsts,
                        op0,
                        xa_air_opt_l_sl_sub_ops(args, sm, None),
                        need_f0,
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                )
                return xa_air_opt_l_sl_blk_insts(insts, al_wrap((i + 1)), n, cands, self_nm, caller_vt, caller_blks, caller_fm, max_sz, pfx0, sm, cnt, cons(nins, acc), chg)
        else:
            nins = (
                ins
                if al_num_eq(al_len(sm), 0)
                else xa_air_mk_inst(
                    dsts,
                    op0,
                    xa_air_opt_l_sl_sub_ops(args, sm, None),
                    need_f0,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            )
            return xa_air_opt_l_sl_blk_insts(insts, al_wrap((i + 1)), n, cands, self_nm, caller_vt, caller_blks, caller_fm, max_sz, pfx0, sm, cnt, cons(nins, acc), chg)

# Apply accumulated substitution `sm` across all blocks of `fn` when any splice occurred.
# local
def xa_air_opt_l_sl_apply_sm(blocks, b, nb, sm, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        ninsts = xa_air_opt_l_sl_apply_insts(insts, 0, ni, sm, None)
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_l_sl_sub_ops(xa_air_term_args(tm), sm, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_opt_l_sl_apply_sm(blocks, al_wrap((b + 1)), nb, sm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                ntm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Helper for `xa-air-opt-l-sl-apply-sm` over one block's instructions.
# local
def xa_air_opt_l_sl_apply_insts(insts, i, n, sm, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_l_sl_apply_insts(insts, al_wrap((i + 1)), n, sm, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), sm, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# Inline a plain `tailcall`/`tailcall.u` terminator (no `ret-guard`/ABI/handler attrs) into `blk` if its callee is in `cands`.
# local
def xa_air_opt_l_sl_try_tail(blk, cands, self_nm, caller_vt, caller_blks, caller_fm, max_sz, caller_ret, pfx0, sm, cnt):
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(tm)))
    targs = (None if (tm is None) else xa_air_term_args(tm))
    if (not ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
        (xa_air_term_attrs(tm) is None) and
        pairp(targs) and
        stringp(caller_ret))):
        return None
    else:
        cal_nm = xa_air_v_callee_name(targs)
        desc = (cands.get(cal_nm) if (stringp(cal_nm) and (not al_equal(cal_nm, self_nm))) else None)
        callee = (None if (desc is None) else nth(0, desc))
        cargs = (None if (desc is None) else xa_air_opt_l_sl_sub_ops(tail(targs), sm, None))
        bps = (
            None
            if (desc is None)
            else (
                lambda cb0:
                    (lambda ep: (xa_air_fn_params(callee) if (ep is None) else ep))(xa_air_blk_params(cb0))
            )(xa_air_fn_blocks(callee)[0])
        )
        if ((not (desc is None)) and
            (al_len(xa_air_blk_insts(nth(1, desc))) <= max_sz) and
            al_num_eq(xa_list_len(cargs), xa_list_len(bps)) and
            al_equal(caller_ret, str(head(xa_air_fn_rets(callee)))) and
            al_truthy(xa_air_opt_l_sl_args_ty_ok_p(bps, tail(targs), caller_vt)) and
            al_truthy(xa_air_opt_l_sl_args_fix_p(bps, cargs, nth(2, desc), caller_vt, caller_fm)) and
            al_truthy(xa_air_opt_l_sl_pfs_ok_p(bps, cargs, caller_vt, caller_blks, caller_fm))):
            body_b = nth(1, desc)
            lm0 = xa_air_opt_l_sl_bind_params(bps, cargs, {})
            pfx = (pfx0 + (str(cnt) + "_"))
            cur_i = xa_air_blk_insts(blk)
            acc0 = xa_air_opt_l_ic_push_vec(cur_i, 0, al_len(cur_i), None)
            sp0 = xa_air_opt_l_sl_splice_list(nth(3, desc), pfx, lm0, acc0)
            sp = xa_air_opt_l_sl_splice(xa_air_blk_insts(body_b), 0, al_len(xa_air_blk_insts(body_b)), pfx, tail(sp0), head(sp0))
            rv = xa_air_opt_l_sl_sub_op(xa_air_opt_l_ic_ret1(body_b), tail(sp))
            nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(reverse(head(sp))),
                xa_air_mk_term("ret", [rv], xa_air_term_src(tm), None),
                xa_air_blk_attrs(blk)
            )
            return [nblk, al_wrap((cnt + 1)), True]
        else:
            return None

# Transitively resolve variable substitution chain `sm` (so out-of-order block vectors `[entry, use, def]` never leave dangling deleted defs).
# local
def xa_air_opt_l_sl_res_op(o, sm, left):
    if (not al_eq(xa_air_v_op_tag(o), sym("var"))):
        return o
    else:
        h = sm.get(xa_air_v_op_arg1(o))
        if (h is None):
            return o
        elif (left <= 0):
            return None
        else:
            return xa_air_opt_l_sl_res_op(h, sm, al_wrap((left - 1)))

# Flatten `sm` so every mapped key resolves directly to its final non-deleted operand.
# local
def xa_air_opt_l_sl_flatten_sm(ks, sm, lim, out):
    if (ks is None):
        return out
    else:
        rv = xa_air_opt_l_sl_res_op(sm.get(head(ks)), sm, lim)
        if (rv is None):
            return None
        else:
            return xa_air_opt_l_sl_flatten_sm(tail(ks), sm, lim, map_put(out, head(ks), rv))

# Inline straight-line pure-ALU helpers across one caller function, then run ifconv + algebraic + demanded-mask cleanup.
# local
def xa_air_opt_l_sl_inline_fn(fn, cands):
    if ((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt"))) or
        (not mapp(xa_air_fn_valtbl(fn))) or
        (not mapp(xa_air_fn_blkidx(fn)))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        self_nm = str(xa_air_fn_name(fn))
        caller_vt = xa_air_fn_valtbl(fn)
        caller_bi = xa_air_fn_blkidx(fn)
        caller_fm = xa_air_opt_l_sl_caller_fix_map(fn, blks, nb)
        max_sz = (240 if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wasm-compact")) else 280)
        rets = xa_air_fn_rets(fn)
        caller_ret = (str(head(rets)) if (pairp(rets) and (tail(rets) is None)) else None)
        pfx0 = xa_air_opt_l_sl_fresh_pfx("_sl", map_keys(caller_vt), map_keys(caller_bi), 0)
        r = xa_air_opt_l_sl_blks(blks, 0, nb, cands, self_nm, caller_vt, caller_fm, max_sz, caller_ret, pfx0, {}, 0, None, None)
        if (nth(2, r) is None):
            return fn
        else:
            b1 = xa_air_list_to_vec(reverse(nth(0, r)))
            sm0 = nth(1, r)
            sm_n = al_len(sm0)
            sm1 = (
                sm0
                if al_num_eq(sm_n, 0)
                else xa_air_opt_l_sl_flatten_sm(map_keys(sm0), sm0, al_wrap((sm_n + 1)), {})
            )
            if (sm1 is None):
                return fn
            else:
                b2 = (b1 if al_num_eq(sm_n, 0) else xa_air_opt_l_sl_apply_sm(b1, 0, nb, sm1, None))
                return xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn_bi(fn, b2, caller_bi)))))

# Loop over blocks `b..nb-1` splicing calls and tailcalls to straight-line pure helpers.
# local
def xa_air_opt_l_sl_blks(blks, b, nb, cands, self_nm, caller_vt, caller_fm, max_sz, caller_ret, pfx0, sm, cnt, acc, chg):
    if (b >= nb):
        return [acc, sm, chg]
    else:
        blk = al_vec_ref(blks, b)
        r = xa_air_opt_l_sl_blk_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), cands, self_nm, caller_vt, blks, caller_fm, max_sz, pfx0, sm, cnt, None, None)
        nblk0 = xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            nth(0, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )
        tr = xa_air_opt_l_sl_try_tail(nblk0, cands, self_nm, caller_vt, blks, nth(4, r), max_sz, caller_ret, pfx0, nth(1, r), nth(2, r))
        nblk = (nblk0 if (tr is None) else nth(0, tr))
        cnt1 = (nth(2, r) if (tr is None) else nth(1, tr))
        chg1 = (chg if al_truthy(chg) else al_or(nth(3, r), lambda: al_bool((not (tr is None)))))
        return xa_air_opt_l_sl_blks(blks, al_wrap((b + 1)), nb, cands, self_nm, caller_vt, nth(4, r), max_sz, caller_ret, pfx0, nth(1, r), cnt1, cons(nblk, acc), chg1)

# One sweep of straight-line pure-ALU helper inlining across `fns`; returns `(fns1 . changed)`.
# local
def xa_air_opt_l_sl_mod_sweep(fns, cands, acc, chg):
    if (fns is None):
        return cons(reverse(acc), chg)
    else:
        f0 = head(fns)
        f1 = xa_air_opt_l_sl_inline_fn(f0, cands)
        return xa_air_opt_l_sl_mod_sweep(tail(fns), cands, cons(f1, acc), (chg if al_truthy(chg) else al_bool((not al_eq(f1, f0)))))

# True when AIR-L opcode string `op` is a safe `nogc` memory/FP/ALU op allowed inside spliced loops.
# local
def xa_air_opt_l_sl_mem_op_p(op):
    return (
        al_equal(op, "l.load") or
        (
            al_equal(op, "l.loadx") or
            (
                al_equal(op, "l.store") or
                (
                    al_equal(op, "l.storex") or
                    (
                        al_equal(op, "l.fadd") or
                        (
                            al_equal(op, "l.fsub") or
                            (
                                al_equal(op, "l.fmul") or
                                (
                                    al_equal(op, "l.fdiv") or
                                    (
                                        al_equal(op, "l.fsqrt") or
                                        (
                                            al_equal(op, "l.ffloor") or
                                            (
                                                al_equal(op, "l.fceil") or
                                                (
                                                    al_equal(op, "l.ftrunc") or
                                                    (
                                                        al_equal(op, "l.fma") or
                                                        (
                                                            al_equal(op, "l.fmsub") or
                                                            (
                                                                al_equal(op, "l.fmin") or
                                                                (
                                                                    al_equal(op, "l.fmax") or
                                                                    (
                                                                        al_equal(op, "l.fcmp") or
                                                                        (
                                                                            al_equal(op, "l.bitcast") or
                                                                            (
                                                                                al_equal(op, "l.cvt.f64.i64") or
                                                                                (
                                                                                    al_equal(op, "l.cvt.i64.f64") or
                                                                                    (
                                                                                        al_equal(op, "l.add.ovf") or
                                                                                        (al_equal(op, "l.sub.ovf") or (al_equal(op, "l.umulh") or al_equal(op, "l.mulh")))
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

# Build unique-predecessor map `tid -> pred-bid` (or `-1` if multi-pred) for dominating-guard range tightening.
# Sound because callers with handlers or catch/arena regions are rejected by `xa-air-opt-l-sl-tail-loop-fn`.
# local
def xa_air_opt_l_sl_pred_ops(ops, b, blkidx, pm):
    if (ops is None):
        return pm
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("blk-ref")):
            tid = blkidx.get(nth(1, o))
            return xa_air_opt_l_sl_pred_ops(tail(ops), b, blkidx, (pm if (tid is None) else map_put(pm, tid, (-1 if (tid in pm) else b))))
        elif (al_eq(tg, sym("sw-arm")) and pairp(nth(2, o))):
            return xa_air_opt_l_sl_pred_ops(cons(nth(2, o), tail(ops)), b, blkidx, pm)
        else:
            return xa_air_opt_l_sl_pred_ops(tail(ops), b, blkidx, pm)

# Map each block ID in `blks[b..nb-1]` to its unique CFG predecessor block ID, or `-1` if multi-pred.
# local
def xa_air_opt_l_sl_uniq_preds(blks, b, nb, blkidx, pm):
    if (b >= nb):
        return pm
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        return xa_air_opt_l_sl_uniq_preds(blks, al_wrap((b + 1)), nb, blkidx, (pm if (tm is None) else xa_air_opt_l_sl_pred_ops(xa_air_term_args(tm), b, blkidx, pm)))

# Extract `(list dir var-name bound)` (`'hi` or `'lo`) proved on the false edge of `br c other child`.
# local
def xa_air_opt_l_sl_br_false_bnd(pblk, child_nm, blks, valtbl):
    tm = xa_air_blk_term(pblk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    ta = (None if (tm is None) else xa_air_term_args(tm))
    if (not (al_equal(top, "br") and
        al_num_eq(xa_list_len(ta), 3) and
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) and
        al_equal(str(nth(1, nth(2, ta))), child_nm))):
        return None
    else:
        ve = xa_air_v_val_entry(xa_air_v_op_arg1(nth(0, ta)), valtbl)
        cb = (-1 if (ve is None) else nth(3, ve))
        ci = (-1 if (ve is None) else nth(4, ve))
        if (not (numberp(cb) and (cb >= 0) and numberp(ci) and (ci >= 0))):
            return None
        else:
            cins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, cb)), ci)
            cop = str(xa_air_inst_op(cins))
            cas = xa_air_inst_args(cins)
            if (not ((al_equal(cop, "l.gt") or
                    al_equal(cop, "l.ge") or
                    al_equal(cop, "l.eq") or
                    al_equal(cop, "l.lt") or
                    al_equal(cop, "l.le")) and
                al_num_eq(xa_list_len(cas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")))):
                return None
            else:
                k = xa_air_v_op_arg1(nth(1, cas))
                if (not (al_truthy(xa_air_opt_l_af_s60_p(k)) and al_num_eq((k % 8), 0))):
                    return None
                else:
                    ve2 = xa_air_v_val_entry(xa_air_v_op_arg1(nth(0, cas)), valtbl)
                    b2 = (-1 if (ve2 is None) else nth(3, ve2))
                    i2 = (-1 if (ve2 is None) else nth(4, ve2))
                    if (not (numberp(b2) and (b2 >= 0) and numberp(i2) and (i2 >= 0))):
                        return None
                    else:
                        bi = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, b2)), i2)
                        bas = xa_air_inst_args(bi)
                        if (not (al_equal(str(xa_air_inst_op(bi)), "l.val.bits") and
                            pairp(bas) and
                            al_eq(xa_air_v_op_tag(head(bas)), sym("var")))):
                            return None
                        else:
                            vn = xa_air_v_op_arg1(head(bas))
                            qk = al_div(k, 8)
                            if al_equal(cop, "l.gt"):
                                return [sym("hi"), vn, qk]
                            elif al_equal(cop, "l.ge"):
                                return [sym("hi"), vn, (qk - 1)]
                            elif al_equal(cop, "l.lt"):
                                return [sym("lo"), vn, qk]
                            elif al_equal(cop, "l.le"):
                                return [sym("lo"), vn, (qk + 1)]
                            elif al_equal(cop, "l.eq"):
                                pr = xa_air_opt_kb_param_rng(xa_air_v_val_facts(vn, valtbl))
                                if (pairp(pr) and al_num_eq(head(pr), qk)):
                                    return [sym("lo"), vn, (qk + 1)]
                                elif (pairp(pr) and al_num_eq(tail(pr), qk)):
                                    return [sym("hi"), vn, (qk - 1)]
                                else:
                                    return None
                            else:
                                return None

# Walk up single-pred chain (up to `left` hops) from block `bid`, accumulating `(lo-m . hi-m)` dominating bounds.
# local
def xa_air_opt_l_sl_dom_hi_walk(bid, blks, upred, valtbl, left, bnds):
    if ((left <= 0) or (bid <= 0)):
        return bnds
    else:
        pb = upred.get(bid)
        if ((pb is None) or (pb < 0)):
            return bnds
        else:
            h = xa_air_opt_l_sl_br_false_bnd(al_vec_ref(blks, pb), str(xa_air_blk_name(al_vec_ref(blks, bid))), blks, valtbl)
            lo_m = head(bnds)
            hi_m = tail(bnds)
            bnds1 = (bnds if (h is None) else ((
                lambda old:
                    cons(lo_m, (map_put(hi_m, nth(1, h), nth(2, h)) if ((old is None) or (nth(2, h) < old)) else hi_m))
            )(hi_m.get(nth(1, h))) if al_eq(nth(0, h), sym("hi")) else (
                lambda old:
                    cons((map_put(lo_m, nth(1, h), nth(2, h)) if ((old is None) or (nth(2, h) > old)) else lo_m), hi_m)
            )(lo_m.get(nth(1, h)))))
            return xa_air_opt_l_sl_dom_hi_walk(pb, blks, upred, valtbl, al_wrap((left - 1)), bnds1)

# Verify all instructions in `insts[i..n-1]` are safe `nogc` ALU/mem/FP ops (or optional mutual call to `mut-cal`).
# Returns `(cons ok-p mut-callee-name-or-nil)` where `mut-callee` is `'none` (no calls), a string (1 target), or `'bad`.
# local
def xa_air_opt_l_sl_mem_insts_ok_p(insts, i, n, allow_mut_p, mut_tgt):
    if (i >= n):
        return cons(True, mut_tgt)
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        if (al_truthy(xa_air_opt_l_ic_op_ok_p(op)) or al_truthy(xa_air_opt_l_sl_mem_op_p(op))):
            return xa_air_opt_l_sl_mem_insts_ok_p(insts, al_wrap((i + 1)), n, allow_mut_p, mut_tgt)
        elif (al_truthy(allow_mut_p) and
            (al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(xa_air_inst_args(ins))):
            cnm = xa_air_v_callee_name(xa_air_inst_args(ins))
            if (stringp(cnm) and (al_eq(mut_tgt, sym("none")) or al_equal(mut_tgt, cnm))):
                return xa_air_opt_l_sl_mem_insts_ok_p(insts, al_wrap((i + 1)), n, allow_mut_p, cnm)
            else:
                return cons(None, sym("bad"))
        else:
            return cons(None, sym("bad"))

# Verify all blocks `bi..nb-1` of a loop candidate contain only allowed ops, safe param facts, and valid terms.
# Returns `(cons ok-p mut-tgt)` (`'none` = 0 calls; string = tail-only mutual call target).
# local
def xa_air_opt_l_sl_loop_blks_ok_p(blks, bi, nb, tot, max_ins, allow_mem_p, mut_tgt):
    if (bi >= nb):
        return cons(al_bool((tot <= max_ins)), mut_tgt)
    else:
        blk = al_vec_ref(blks, bi)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        tok = (
            True
            if (al_equal(top, "ret") and pairp(targs) and (tail(targs) is None))
            else (
                True
                if (al_equal(top, "jump") and
                    pairp(targs) and
                    (tail(targs) is None) and
                    al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))
                else (
                    True
                    if (al_equal(top, "br") and
                        al_num_eq(xa_list_len(targs), 3) and
                        al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) and
                        al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")))
                    else (
                        al_or(xa_air_opt_nonuser_trap_p(top, targs), lambda: al_equal(top, "unreachable"))
                        if al_truthy(allow_mem_p)
                        else None
                    )
                )
            )
        )
        ir = (
            xa_air_opt_l_sl_mem_insts_ok_p(insts, 0, ni, True, mut_tgt)
            if al_truthy(allow_mem_p)
            else cons(xa_air_opt_l_ic_arm_ok_p(insts, 0, ni), sym("none"))
        )
        if (al_truthy(tok) and
            al_truthy(head(ir)) and
            al_truthy(xa_air_opt_l_sl_params_fix_only_p(xa_air_blk_params(blk))) and
            al_truthy((
                lambda ba:
                    al_bool((not (al_truthy(xa_air_opt_tags_has_p(ba, "handler")) or
                        al_truthy(xa_air_opt_tags_has_p(ba, "lv-wfh")) or
                        al_truthy(xa_air_opt_tags_has_p(ba, "lv-wdisp")))))
            )(xa_air_blk_attrs(blk)))):
            return xa_air_opt_l_sl_loop_blks_ok_p(blks, al_wrap((bi + 1)), nb, al_wrap((tot + ni)), max_ins, allow_mem_p, tail(ir))
        else:
            return cons(None, sym("bad"))

# Increment call-site count for `nm` in `cm`.
# local
def xa_air_opt_l_sl_cc_inc(cm, nm):
    if (not stringp(nm)):
        return cm
    else:
        v = cm.get(nm)
        return map_put(cm, nm, (1 if (v is None) else al_wrap((v + 1))))

# Count direct calls across `insts[i..n-1]`.
# local
def xa_air_opt_l_sl_cc_insts(insts, i, n, cm):
    if (i >= n):
        return cm
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        cm1 = (
            xa_air_opt_l_sl_cc_inc(cm, xa_air_v_callee_name(xa_air_inst_args(ins)))
            if (al_equal(op, "call") or al_equal(op, "call.u"))
            else cm
        )
        return xa_air_opt_l_sl_cc_insts(insts, al_wrap((i + 1)), n, cm1)

# Count direct calls and tailcalls across `blks[b..nb-1]`.
# local
def xa_air_opt_l_sl_cc_blks(blks, b, nb, cm):
    if (b >= nb):
        return cm
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        cm1 = xa_air_opt_l_sl_cc_insts(insts, 0, al_len(insts), cm)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(tm)))
        cm2 = (
            xa_air_opt_l_sl_cc_inc(cm1, xa_air_v_callee_name(xa_air_term_args(tm)))
            if (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))
            else cm1
        )
        return xa_air_opt_l_sl_cc_blks(blks, al_wrap((b + 1)), nb, cm2)

# Count total direct call/tailcall sites per callee across `fns`.
# local
def xa_air_opt_l_sl_call_counts(fns, cm):
    if (fns is None):
        return cm
    else:
        blks = xa_air_fn_blocks(head(fns))
        return xa_air_opt_l_sl_call_counts(tail(fns), xa_air_opt_l_sl_cc_blks(blks, 0, al_len(blks), cm))

# True when `nm` ends in `"__pwf"` (PTW fast twin whose sole extra site is the wrapper tailcall).
# local
def xa_air_opt_l_sl_pwf_name_p(nm):
    return (
        (string_eq_at(nm, al_wrap((al_len(nm) - 5)), "__pwf") if (al_len(nm) >= 5) else None)
        if stringp(nm)
        else None
    )

# Structural `nogc` proof for a function `fn` in mutual pair `{self-nm, partner-nm}`:
# verifies every block contains zero allocations, zero GC runtime calls (only cold `rt_err_*`/`rt_prim_*` before
# `unreachable`), and zero calls/tailcalls outside `{self-nm, partner-nm}`.
# local
def xa_air_opt_l_sl_insts_nogc_p(insts, i, n, self_nm, partner_nm, term_unreach_p):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_truthy(xa_air_opt_l_ic_op_ok_p(op)) or al_truthy(xa_air_opt_l_sl_mem_op_p(op))):
            return xa_air_opt_l_sl_insts_nogc_p(insts, al_wrap((i + 1)), n, self_nm, partner_nm, term_unreach_p)
        elif ((al_equal(op, "call") or al_equal(op, "call.u")) and pairp(as_)):
            cnm = xa_air_v_callee_name(as_)
            if (stringp(cnm) and (al_equal(cnm, self_nm) or al_equal(cnm, partner_nm))):
                return xa_air_opt_l_sl_insts_nogc_p(insts, al_wrap((i + 1)), n, self_nm, partner_nm, term_unreach_p)
            else:
                return None
        elif (al_truthy(term_unreach_p) and
            al_equal(op, "call.rt") and
            al_num_eq(al_wrap((i + 1)), n) and
            pairp(as_)):
            rtn = xa_air_v_callee_name(as_)
            return (
                al_or(string_eq_at(rtn, 0, "rt_err_"), lambda: string_eq_at(rtn, 0, "rt_prim_"))
                if stringp(rtn)
                else None
            )
        else:
            return None

# local
def xa_air_opt_l_sl_blks_nogc_p(blks, bi, nb, self_nm, partner_nm):
    if (bi >= nb):
        return True
    else:
        blk = al_vec_ref(blks, bi)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        tok = (True if (al_equal(top, "ret") or
            al_equal(top, "jump") or
            al_equal(top, "br") or
            al_equal(top, "trap") or
            al_equal(top, "unreachable")) else ((
            lambda cnm:
                (stringp(cnm) and (al_equal(cnm, self_nm) or al_equal(cnm, partner_nm)))
        )(xa_air_v_callee_name(targs)) if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and pairp(targs)) else None))
        if (al_truthy(tok) and
            (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))) and
            al_truthy(xa_air_opt_l_sl_insts_nogc_p(insts, 0, al_len(insts), self_nm, partner_nm, al_equal(top, "unreachable")))):
            return xa_air_opt_l_sl_blks_nogc_p(blks, al_wrap((bi + 1)), nb, self_nm, partner_nm)
        else:
            return None

# local
def xa_air_opt_l_sl_fn_nogc_p(fn, self_nm, partner_nm):
    blks = xa_air_fn_blocks(fn)
    return xa_air_opt_l_sl_blks_nogc_p(blks, 0, al_len(blks), self_nm, partner_nm)

# Collect pure-scalar & structurally verified `nogc` memory-loop helpers for tail/single-site splicing.
# Note: splicing clones the callee without deleting it; `pwf-twin-p` (`__pwf`, `cnt == 2`) keeps the wrapper's tailcall intact.
# local
def xa_air_opt_l_sl_loop_collect(fns, cc, m):
    if (fns is None):
        return m
    else:
        f = head(fns)
        nm = str(xa_air_fn_name(f))
        blks = xa_air_fn_blocks(f)
        nb = al_len(blks)
        at = xa_air_fn_attrs(f)
        vt = xa_air_fn_valtbl(f)
        cnt = (lambda v: (0 if (v is None) else v))(cc.get(nm))
        single_p = al_bool(al_num_eq(cnt, 1))
        pwf_twin_p = (al_bool(al_num_eq(cnt, 2)) if al_truthy(xa_air_opt_l_sl_pwf_name_p(nm)) else None)
        mem_p = (single_p if al_truthy(single_p) else pwf_twin_p)
        max_b = (20 if al_truthy(mem_p) else 16)
        max_i = (160 if al_truthy(mem_p) else 140)
        bps = (None if (nb <= 0) else xa_air_opt_l_sl_callee_bps(f))
        gp_m = (xa_air_opt_l_sl_seed_param_fix(bps, {}) if (nb >= 2) else sym("reject"))
        br = (
            xa_air_opt_l_sl_loop_blks_ok_p(blks, 0, nb, 0, max_i, mem_p, sym("none"))
            if ((nb >= 2) and
                (nb <= max_b) and
                mapp(vt) and
                (not al_eq(gp_m, sym("reject"))) and
                al_equal(xa_air_fn_caps(f), 0) and
                (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(f))) and
                (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export"))) and
                al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(f), vt)) and
                al_num_eq(xa_list_len(xa_air_fn_rets(f)), 1))
            else cons(None, sym("bad"))
        )
        ok = (
            (al_eq(tail(br), sym("none")) or (stringp(tail(br)) and al_bool((not al_equal(tail(br), nm)))))
            if al_truthy(head(br))
            else None
        )
        return xa_air_opt_l_sl_loop_collect(tail(fns), cc, (
            map_put(m, nm, [f, (al_eq(tail(br), sym("none")) if al_truthy(mem_p) else None), bps, gp_m, tail(br)])
            if al_truthy(ok)
            else m
        ))

# Prefix block-ref target names (with disjoint `"b_"` namespace) and SSA var names across an operand for loop splicing.
# local
def xa_air_opt_l_sl_ren_op(o, pfx):
    tg = xa_air_v_op_tag(o)
    if al_eq(tg, sym("var")):
        return [sym("var"), (pfx + xa_air_v_op_arg1(o))]
    elif al_eq(tg, sym("blk-ref")):
        return [sym("blk-ref"), (pfx + ("b_" + nth(1, o))), xa_air_opt_l_sl_ren_ops(nth(2, o), pfx, None)]
    else:
        return o

# Prefix all operands in `ops` with `pfx`.
# local
def xa_air_opt_l_sl_ren_ops(ops, pfx, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_opt_l_sl_ren_ops(tail(ops), pfx, cons(xa_air_opt_l_sl_ren_op(head(ops), pfx), acc))

# Filter param facts keeping verified `"fix"`, `(len-is K)`, and `(kind T)` (dropping `(range ...)`).
# local
def xa_air_opt_l_sl_keep_facts(fs, acc):
    if (fs is None):
        return reverse(acc)
    else:
        f = head(fs)
        return xa_air_opt_l_sl_keep_facts(tail(fs), (
            cons(f, acc)
            if (al_equal(str(f), "fix") or
                (pairp(f) and (al_equal(str(head(f)), "len-is") or al_equal(str(head(f)), "kind"))))
            else acc
        ))

# Prefix all parameter names in `ps` with `pfx`, preserving only verified `"fix"` / `(len-is K)` / `(kind T)` facts.
# local
def xa_air_opt_l_sl_ren_params(ps, pfx, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        nnm = (pfx + xa_air_v_param_name(p))
        ty = xa_air_v_param_type(p)
        kfs = xa_air_opt_l_sl_keep_facts(xa_air_v_param_facts(p), None)
        np = ([nnm, ty] if (kfs is None) else [nnm, ty, kfs])
        return xa_air_opt_l_sl_ren_params(tail(ps), pfx, cons(np, acc))

# Prefix every dst descriptor in `ds` (handles 0-dst stores, 1-dst ops, and 2-dst `l.*.ovf`).
# local
def xa_air_opt_l_sl_ren_dsts(ds, pfx, acc):
    if (ds is None):
        return reverse(acc)
    else:
        d = head(ds)
        return xa_air_opt_l_sl_ren_dsts(tail(ds), pfx, cons([(pfx + xa_air_v_dst_name(d)), xa_air_v_dst_type(d)], acc))

# Prefix dst names and operand names across `insts[i..n-1]`.
# local
def xa_air_opt_l_sl_ren_insts(insts, i, n, pfx, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        ndsts = xa_air_opt_l_sl_ren_dsts(xa_air_inst_dsts(ins), pfx, None)
        nins = xa_air_mk_inst(
            ndsts,
            xa_air_inst_op(ins),
            xa_air_opt_l_sl_ren_ops(xa_air_inst_args(ins), pfx, None),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        )
        return xa_air_opt_l_sl_ren_insts(insts, al_wrap((i + 1)), n, pfx, cons(nins, acc))

# Clone callee blocks `bi..nb-1` with prefix `pfx` and IDs from `next-id`; if `ret-cont` is non-nil, rewrite `ret v` -> `jump ret-cont v`.
# local
def xa_air_opt_l_sl_clone_loop_blks(cblks, bi, nb, pfx, fn_ps, ret_cont, next_id, acc):
    if (bi >= nb):
        return reverse(acc)
    else:
        b = al_vec_ref(cblks, bi)
        bps0 = (fn_ps if (al_num_eq(bi, 0) and (xa_air_blk_params(b) is None)) else xa_air_blk_params(b))
        nbps = xa_air_opt_l_sl_ren_params(bps0, pfx, None)
        ninsts = xa_air_opt_l_sl_ren_insts(xa_air_blk_insts(b), 0, al_len(xa_air_blk_insts(b)), pfx, None)
        tm = xa_air_blk_term(b)
        top0 = xa_air_term_op(tm)
        top = (top0 if stringp(top0) else str(top0))
        rargs = xa_air_opt_l_sl_ren_ops(xa_air_term_args(tm), pfx, None)
        ntm = (
            xa_air_mk_term("jump", [[sym("blk-ref"), ret_cont, rargs]], xa_air_term_src(tm), None)
            if (stringp(ret_cont) and al_equal(top, "ret"))
            else xa_air_mk_term(top0, rargs, xa_air_term_src(tm), xa_air_term_attrs(tm))
        )
        nb1 = xa_air_mk_blk(next_id, (pfx + ("b_" + xa_air_blk_name(b))), nbps, ninsts, ntm, xa_air_blk_attrs(b))
        return xa_air_opt_l_sl_clone_loop_blks(cblks, al_wrap((bi + 1)), nb, pfx, fn_ps, ret_cont, al_wrap((next_id + 1)), cons(nb1, acc))

# Copy slice `insts[i..end-1]` into a vector.
# local
def xa_air_opt_l_sl_slice_insts(insts, i, end, acc):
    if (i >= end):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_l_sl_slice_insts(insts, al_wrap((i + 1)), end, cons(al_vec_ref(insts, i), acc))

# True when any instruction in `insts[i..n-1]` opens/closes a catch/arena region or is an `h.case`.
# local
def xa_air_opt_l_sl_insts_region_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda o:
            (
                lambda s:
                    (
                        True
                        if al_equal(s, "h.case")
                        else al_or(string_eq_at(s, 0, "h.catch"), lambda: string_eq_at(s, 0, "h.arena"))
                    )
            )((o if stringp(o) else str(o)))
    )(xa_air_inst_op(al_vec_ref(insts, i)))):
        return True
    else:
        return xa_air_opt_l_sl_insts_region_p(insts, al_wrap((i + 1)), n)

# True when any block in `blks[b..nb-1]` contains a catch/arena region or `h.case` instruction.
# local
def xa_air_opt_l_sl_has_region_p(blks, b, nb):
    if (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        if al_truthy(xa_air_opt_l_sl_insts_region_p(insts, 0, al_len(insts))):
            return True
        else:
            return xa_air_opt_l_sl_has_region_p(blks, al_wrap((b + 1)), nb)

# Return entry block parameters of `callee`, falling back to function-level parameters when entry block omits them.
# local
def xa_air_opt_l_sl_callee_bps(callee):
    ep = xa_air_blk_params(xa_air_fn_blocks(callee)[0])
    if (ep is None):
        return xa_air_fn_params(callee)
    else:
        return ep

# Verify every `ret` operand across `cblks[bi..cnb-1]` covers `need` facts after `ren-params` cloning.
# local
def xa_air_opt_l_sl_loop_rets_ok_p(cblks, bi, cnb, callee_vt, need):
    if ((need is None) or (bi >= cnb)):
        return True
    else:
        rv = xa_air_opt_l_ic_ret1(al_vec_ref(cblks, bi))
        if (rv is None):
            return xa_air_opt_l_sl_loop_rets_ok_p(cblks, al_wrap((bi + 1)), cnb, callee_vt, need)
        elif al_eq(xa_air_v_op_tag(rv), sym("var")):
            ve = xa_air_v_val_entry(xa_air_v_op_arg1(rv), callee_vt)
            fs = (None if (ve is None) else nth(2, ve))
            idx = (-1 if (ve is None) else nth(4, ve))
            pfs = (fs if (numberp(idx) and (idx >= 0)) else xa_air_opt_l_sl_keep_facts(fs, None))
            if al_truthy(xa_air_opt_licm_facts_sub_p(need, pfs)):
                return xa_air_opt_l_sl_loop_rets_ok_p(cblks, al_wrap((bi + 1)), cnb, callee_vt, need)
            else:
                return None
        else:
            return None

# Find the first non-tail `(call (sym single-site-loop) ...)` in `insts[i..n-1]`; returns `(list i callee dst args facts)` or nil.
# local
def xa_air_opt_l_sl_find_nt_loop(insts, i, n, lcands, self_nm, caller_vt, caller_blks, caller_fm, dom_hi):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(dsts) and
            (tail(dsts) is None) and
            pairp(args) and
            al_truthy(xa_air_opt_l_sl_call_attrs_ok_p(ins, caller_vt))):
            cnm = xa_air_v_callee_name(args)
            ent = (lcands.get(cnm) if (stringp(cnm) and (not al_equal(cnm, self_nm))) else None)
            d0 = head(dsts)
            if (pairp(ent) and
                (not (nth(1, ent) is None)) and
                al_truthy((
                    lambda cfn:
                        (
                            lambda bps:
                                (
                                    lambda gp_m:
                                        (
                                            lambda cblks:
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    xa_air_opt_l_sl_loop_rets_ok_p(cblks, 0, al_len(cblks), xa_air_fn_valtbl(cfn), xa_air_inst_facts(ins))
                                                                    if al_truthy(xa_air_opt_l_sl_args_facts_ok_dh(tail(args), bps, caller_vt, caller_blks, caller_fm, dom_hi))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_air_opt_l_sl_args_fix_p(bps, tail(args), gp_m, caller_vt, caller_fm))
                                                                else None
                                                            )
                                                            if al_truthy(xa_air_opt_l_sl_args_ty_ok_p(bps, tail(args), caller_vt))
                                                            else None
                                                        )
                                                        if al_equal(str(xa_air_v_dst_type(d0)), str(head(xa_air_fn_rets(cfn))))
                                                        else None
                                                    )
                                                    if al_num_eq(xa_list_len(tail(args)), xa_list_len(bps))
                                                    else None
                                                )
                                        )(xa_air_fn_blocks(cfn))
                                )(nth(3, ent))
                        )(nth(2, ent))
                )(nth(0, ent)))):
                return [i, nth(0, ent), d0, tail(args), xa_air_inst_facts(ins)]
            else:
                return xa_air_opt_l_sl_find_nt_loop(insts, al_wrap((i + 1)), n, lcands, self_nm, caller_vt, caller_blks, caller_fm, dom_hi)
        else:
            return xa_air_opt_l_sl_find_nt_loop(insts, al_wrap((i + 1)), n, lcands, self_nm, caller_vt, caller_blks, caller_fm, dom_hi)

# Merge effects of all spliced cyclic callees in `cfns` onto `fn` (including `div` bit 64 unless `fn` is `total`).
# local
def xa_air_opt_l_sl_merge_effs(fn, cfns):
    if (cfns is None):
        return fn
    else:
        return xa_air_opt_l_sl_merge_effs(xa_air_opt_ll_merge_eff(fn, head(cfns)), tail(cfns))

# Splice pure-scalar / single-site `nogc` memory-loop tailcalls and non-tail loop calls into `fn`.
# local
def xa_air_opt_l_sl_tail_loop_fn(fn, lcands):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if ((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt"))) or
        al_truthy(xa_air_ipa_top_init_p(fn)) or
        (not mapp(xa_air_fn_valtbl(fn))) or
        (not mapp(xa_air_fn_blkidx(fn))) or
        (nb > 56) or
        al_truthy(xa_air_opt_has_handler_p(blks, 0, nb)) or
        al_truthy(xa_air_opt_l_sl_has_region_p(blks, 0, nb))):
        return fn
    else:
        self_nm = str(xa_air_fn_name(fn))
        caller_vt = xa_air_fn_valtbl(fn)
        caller_bi = xa_air_fn_blkidx(fn)
        caller_fm = xa_air_opt_l_sl_caller_fix_map(fn, blks, nb)
        upred = xa_air_opt_l_sl_uniq_preds(blks, 0, nb, caller_bi, {})
        rets = xa_air_fn_rets(fn)
        cret = (str(head(rets)) if (pairp(rets) and (tail(rets) is None)) else None)
        pfx0 = xa_air_opt_l_sl_fresh_pfx("_lp", map_keys(caller_vt), map_keys(caller_bi), 0)
        r = xa_air_opt_l_sl_tl_scan(fn, blks, 0, nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, nb, 0, None, None, None, None)
        if (nth(2, r) is None):
            return fn
        else:
            all_b = xa_air_list_to_vec(xa_append_fast(reverse(nth(0, r)), nth(1, r)))
            fn1 = xa_air_opt_l_sl_merge_effs(xa_air_opt_rebuild_fn(fn, all_b), nth(2, r))
            fn2 = xa_air_opt_l_fn_core(fn1)
            fn3 = (fn2 if al_truthy(nth(3, r)) else xa_air_opt_licm_fn(fn2))
            return xa_air_opt_unbox_tag_iv_fn(xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_alg_fold_fn(fn3)))

# Scan blocks `b..nb-1` for single-site non-tail loop calls or plain/mutual tailcall loops; returns `(list upd-rev app-fwd cfns has-mut-call)`.
# local
def xa_air_opt_l_sl_tl_scan(caller_fn, blks, b, nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, next_id, cnt, bacc, app_acc, cfns, has_mut):
    if (b >= nb):
        return [bacc, app_acc, cfns, has_mut]
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        dom_hi = xa_air_opt_l_sl_dom_hi_walk(b, blks, upred, caller_vt, 4, cons({}, {}))
        nt = (
            xa_air_opt_l_sl_find_nt_loop(insts, 0, ni, lcands, self_nm, caller_vt, blks, caller_fm, dom_hi)
            if (next_id < 60)
            else None
        )
        if (not (nt is None)):
            ci = nth(0, nt)
            callee = nth(1, nt)
            d0 = nth(2, nt)
            cargs = nth(3, nt)
            dfacts = nth(4, nt)
            cblks = xa_air_fn_blocks(callee)
            cnb = al_len(cblks)
            pfx = (pfx0 + (str(cnt) + "_"))
            cont_nm = (pfx + "_cont")
            cloned = xa_air_opt_l_sl_clone_loop_blks(cblks, 0, cnb, pfx, xa_air_fn_params(callee), cont_nm, next_id, None)
            b0_nm = (pfx + ("b_" + xa_air_blk_name(cblks[0])))
            b_pre = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_opt_l_sl_slice_insts(insts, 0, ci, None),
                xa_air_mk_term("jump", [[sym("blk-ref"), b0_nm, cargs]], None, None),
                xa_air_blk_attrs(blk)
            )
            cparam = (
                [xa_air_v_dst_name(d0), xa_air_v_dst_type(d0)]
                if (dfacts is None)
                else [xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), dfacts]
            )
            b_cont = xa_air_mk_blk(
                al_wrap((next_id + cnb)),
                cont_nm,
                [cparam],
                xa_air_opt_l_sl_slice_insts(insts, al_wrap((ci + 1)), ni, None),
                xa_air_blk_term(blk),
                None
            )
            return xa_air_opt_l_sl_tl_scan(caller_fn, blks, al_wrap((b + 1)), nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, al_wrap((al_wrap((next_id + cnb)) + 1)), al_wrap((cnt + 1)), cons(b_pre, bacc), xa_append_fast(app_acc, xa_append_fast(cloned, [b_cont])), cons(callee, cfns), has_mut)
        else:
            tm = xa_air_blk_term(blk)
            top = ("" if (tm is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(tm)))
            targs = (None if (tm is None) else xa_air_term_args(tm))
            cal_nm = (
                xa_air_v_callee_name(targs)
                if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                    (xa_air_term_attrs(tm) is None) and
                    pairp(targs) and
                    stringp(cret))
                else None
            )
            ent = (
                lcands.get(cal_nm)
                if (stringp(cal_nm) and (not al_equal(cal_nm, self_nm)) and (next_id < 60))
                else None
            )
            callee = (nth(0, ent) if pairp(ent) else None)
            bps = (nth(2, ent) if pairp(ent) else None)
            gp_m = (nth(3, ent) if pairp(ent) else None)
            mut_tgt = (nth(4, ent) if pairp(ent) else sym("bad"))
            mut_ok = (
                True
                if al_eq(mut_tgt, sym("none"))
                else (
                    (
                        xa_air_opt_l_sl_fn_nogc_p(callee, cal_nm, self_nm)
                        if al_truthy(xa_air_opt_l_sl_fn_nogc_p(caller_fn, self_nm, cal_nm))
                        else None
                    )
                    if al_equal(mut_tgt, self_nm)
                    else None
                )
            )
            if ((not (callee is None)) and
                al_truthy(mut_ok) and
                al_num_eq(xa_list_len(tail(targs)), xa_list_len(bps)) and
                al_equal(cret, str(head(xa_air_fn_rets(callee)))) and
                al_truthy(xa_air_opt_l_sl_args_ty_ok_p(bps, tail(targs), caller_vt)) and
                al_truthy(xa_air_opt_l_sl_args_fix_p(bps, tail(targs), gp_m, caller_vt, caller_fm)) and
                al_truthy(xa_air_opt_l_sl_args_facts_ok_dh(tail(targs), bps, caller_vt, blks, caller_fm, dom_hi))):
                cblks = xa_air_fn_blocks(callee)
                cnb = al_len(cblks)
                pfx = (pfx0 + (str(cnt) + "_"))
                cloned = xa_air_opt_l_sl_clone_loop_blks(cblks, 0, cnb, pfx, xa_air_fn_params(callee), None, next_id, None)
                b0_nm = (pfx + ("b_" + xa_air_blk_name(cblks[0])))
                nblk = xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    insts,
                    xa_air_mk_term("jump", [[sym("blk-ref"), b0_nm, tail(targs)]], xa_air_term_src(tm), None),
                    xa_air_blk_attrs(blk)
                )
                return xa_air_opt_l_sl_tl_scan(caller_fn, blks, al_wrap((b + 1)), nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, al_wrap((next_id + cnb)), al_wrap((cnt + 1)), cons(nblk, bacc), xa_append_fast(app_acc, cloned), cons(callee, cfns), (has_mut if al_truthy(has_mut) else al_bool((not al_eq(mut_tgt, sym("none"))))))
            else:
                return xa_air_opt_l_sl_tl_scan(caller_fn, blks, al_wrap((b + 1)), nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, next_id, cnt, cons(blk, bacc), app_acc, cfns, has_mut)

# One sweep of loop splicing across `fns`.
# local
def xa_air_opt_l_sl_tl_sweep(fns, lcands, acc, chg):
    if (fns is None):
        return cons(reverse(acc), chg)
    else:
        f0 = head(fns)
        f1 = xa_air_opt_l_sl_tail_loop_fn(f0, lcands)
        return xa_air_opt_l_sl_tl_sweep(tail(fns), lcands, cons(f1, acc), (chg if al_truthy(chg) else al_bool((not al_eq(f1, f0)))))

# Bounded loop splice fixpoint (up to `rem` sweeps so nested pure loops collapse into their entry export).
# local
def xa_air_opt_l_sl_tl_iter(fns, rem):
    if (rem <= 0):
        return fns
    else:
        cc = xa_air_opt_l_sl_call_counts(fns, {})
        lc = xa_air_opt_l_sl_loop_collect(fns, cc, {})
        if al_num_eq(al_len(lc), 0):
            return fns
        else:
            r = xa_air_opt_l_sl_tl_sweep(fns, lc, None, None)
            if (tail(r) is None):
                return head(r)
            else:
                return xa_air_opt_l_sl_tl_iter(head(r), al_wrap((rem - 1)))

# Bounded straight-line inlining fixpoint (up to `rem` sweeps so 3-4 level pure-ALU helper chains collapse completely).
# local
def xa_air_opt_l_sl_mod_iter(fns, rem):
    if (rem <= 0):
        return fns
    else:
        cands = xa_air_opt_l_sl_collect(fns, {})
        if al_num_eq(al_len(cands), 0):
            return fns
        else:
            s = xa_air_opt_l_sl_mod_sweep(fns, cands, None, None)
            if (tail(s) is None):
                return head(s)
            else:
                return xa_air_opt_l_sl_mod_iter(head(s), al_wrap((rem - 1)))

# Post-PTW/loop-versioning/splice algebraic fold + unbox-tag-iv pass over `fns`.
# local
def xa_air_opt_l_sl_post_alg(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        f0 = head(fns)
        f1 = xa_air_opt_l_alg_fold_fn(f0)
        f2 = xa_air_opt_unbox_tag_iv_fn(f1)
        f3 = (f2 if al_eq(f2, f1) else xa_air_opt_l_alg_fold_fn(f2))
        return xa_air_opt_l_sl_post_alg(tail(fns), cons(f3, acc))

# Pre-splice tagged-IV unboxing pass over `fns` so loop callees unbox while retaining IPA `(range ...)` facts.
# local
def xa_air_opt_l_sl_pre_uiv(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_l_sl_pre_uiv(tail(fns), cons(xa_air_opt_unbox_tag_iv_fn(head(fns)), acc))

# Module pass: inline pure-ALU straight-line helpers, pre-unbox tagged IVs, splice loops, and run post-LV/PTW algebraic folds.
def xa_air_opt_l_inline_straight_mod(fns):
    return xa_air_opt_l_sl_post_alg(xa_air_opt_l_sl_tl_iter(xa_air_opt_l_sl_pre_uiv(xa_air_opt_l_sl_mod_iter(fns, 4), None), 4), None)

# Whitelist of pure, trap-free, cheap scalar ALU opcodes safe to speculate across a branch into `l.select`.
# local
def xa_air_opt_l_ic_op_ok_p(op):
    return (
        al_equal(op, "h.const") or
        (
            al_equal(op, "l.val.bits") or
            (
                al_equal(op, "l.fix.word") or
                (
                    al_equal(op, "l.select") or
                    (
                        al_equal(op, "l.add") or
                        (
                            al_equal(op, "l.sub") or
                            (
                                al_equal(op, "l.mul") or
                                (
                                    al_equal(op, "l.and") or
                                    (
                                        al_equal(op, "l.or") or
                                        (
                                            al_equal(op, "l.xor") or
                                            (
                                                al_equal(op, "l.shl") or
                                                (
                                                    al_equal(op, "l.shr") or
                                                    (
                                                        al_equal(op, "l.sar") or
                                                        (
                                                            al_equal(op, "l.neg") or
                                                            (
                                                                al_equal(op, "l.not") or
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
                                                                                                        (al_equal(op, "l.zext") or (al_equal(op, "l.sext") or al_equal(op, "l.trunc")))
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

# Scalar value types accepted by `l.select` across x86-64, AArch64, and Wasm32 backends.
# local
def xa_air_opt_l_ic_sel_ty_p(ty):
    ts = (ty if stringp(ty) else str(ty))
    return (
        al_equal(ts, "i64") or
        (
            al_equal(ts, "i32") or
            (
                al_equal(ts, "i16") or
                (
                    al_equal(ts, "i8") or
                    (
                        al_equal(ts, "b1") or
                        (al_equal(ts, "val") or (al_equal(ts, "ptr") or (al_equal(ts, "f64") or al_equal(ts, "f32"))))
                    )
                )
            )
        )
    )

# True when `op` is an integer comparison whose output fuses with an immediately following `l.select`.
# local
def xa_air_opt_l_ic_cmp_op_p(op):
    return (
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
                                (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
                            )
                        )
                    )
                )
            )
        )
    )

# Verify all instructions `i..n-1` of a candidate arm are pure, single-dst, trap-free scalar ALU ops.
# local
def xa_air_opt_l_ic_arm_ok_p(insts, i, n):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        if (not (pairp(dsts) and (tail(dsts) is None))):
            return None
        elif (not al_truthy(xa_air_opt_l_ic_op_ok_p(op))):
            return None
        elif al_equal(op, "h.const"):
            a0 = (head(args) if pairp(args) else None)
            if (pairp(a0) and
                (al_eq(head(a0), sym("imm-i")) or
                    al_eq(head(a0), sym("imm-nil")) or
                    al_eq(head(a0), sym("imm-t")))):
                return xa_air_opt_l_ic_arm_ok_p(insts, al_wrap((i + 1)), n)
            else:
                return None
        elif (al_equal(op, "l.shl") or al_equal(op, "l.shr") or al_equal(op, "l.sar")):
            a1 = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
            if (pairp(a1) and
                al_eq(head(a1), sym("imm-i")) and
                al_truthy(xa_air_opt_l_dm_fx_p(nth(1, a1))) and
                (nth(1, a1) >= 0) and
                (nth(1, a1) < 64)):
                return xa_air_opt_l_ic_arm_ok_p(insts, al_wrap((i + 1)), n)
            else:
                return None
        else:
            return xa_air_opt_l_ic_arm_ok_p(insts, al_wrap((i + 1)), n)

# Strip branch-predicated facts/attrs from hoisted instructions (except unconditional `h.const` facts).
# local
def xa_air_opt_l_ic_strip_inst(ins):
    op0 = xa_air_inst_op(ins)
    op = (op0 if stringp(op0) else str(op0))
    if al_equal(op, "h.const"):
        return ins
    else:
        return xa_air_mk_inst(xa_air_inst_dsts(ins), op0, xa_air_inst_args(ins), None, xa_air_inst_src(ins), None)

# True when any operand in `ops` is `(var nm)`.
# local
def xa_air_opt_l_ic_ops_use_p(ops, nm):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and al_equal(xa_air_v_op_arg1(head(ops)), nm)):
        return True
    else:
        return xa_air_opt_l_ic_ops_use_p(tail(ops), nm)

# True when any instruction in `insts[i..n-1]` uses `(var nm)`.
# local
def xa_air_opt_l_ic_vec_uses_p(insts, i, n, nm):
    if (i >= n):
        return None
    elif al_truthy(xa_air_opt_l_ic_ops_use_p(xa_air_inst_args(al_vec_ref(insts, i)), nm)):
        return True
    else:
        return xa_air_opt_l_ic_vec_uses_p(insts, al_wrap((i + 1)), n, nm)

# Collect single-dst type bindings from an arm instruction vector into `tm`.
# local
def xa_air_opt_l_ic_arm_types(insts, i, n, tm):
    if (i >= n):
        return tm
    else:
        d0 = head(xa_air_inst_dsts(al_vec_ref(insts, i)))
        return xa_air_opt_l_ic_arm_types(insts, al_wrap((i + 1)), n, map_put(tm, xa_air_v_dst_name(d0), str(xa_air_v_dst_type(d0))))

# Resolve type string of `'var` operand `opnd` from `valtbl` or hoisted-arm type map `tm`, else nil.
# local
def xa_air_opt_l_ic_var_ty(opnd, valtbl, tm):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        nm = xa_air_v_op_arg1(opnd)
        t0 = tm.get(nm)
        if stringp(t0):
            return t0
        else:
            ty = xa_air_v_op_type(opnd, valtbl)
            if (ty is None):
                return None
            elif stringp(ty):
                return ty
            else:
                return str(ty)

# First fresh SSA name `ic_s_<n>` absent from `valtbl`, `blkidx`, and `used`.
# local
def xa_air_opt_l_ic_fresh(n, valtbl, blkidx, used):
    nm = ("ic_s_" + str(n))
    if ((not (valtbl.get(nm) is None)) or (not (blkidx.get(nm) is None)) or (nm in used)):
        return xa_air_opt_l_ic_fresh(al_wrap((n + 1)), valtbl, blkidx, used)
    else:
        return cons(nm, al_wrap((n + 1)))

# True when `opnd` is proven `fix` in `valtbl` or `fm` (from `l.fix.word` / integer `h.const`).
# local
def xa_air_opt_l_ic_fix_p(opnd, valtbl, fm):
    return (
        (
            lambda nm:
                (True if (nm in fm) else xa_air_v_has_fact_p(xa_air_v_val_facts(nm, valtbl), "fix"))
        )(xa_air_v_op_arg1(opnd))
        if al_eq(xa_air_v_op_tag(opnd), sym("var"))
        else None
    )

# Collect proven-`fix` dst names from pure arm instructions `i..n-1` into `fm`.
# local
def xa_air_opt_l_ic_arm_fix(insts, i, n, valtbl, fm):
    if (i >= n):
        return fm
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
        args = xa_air_inst_args(ins)
        is_fx = (
            True
            if al_equal(op, "l.fix.word")
            else al_or(
                (
                    (
                        (
                            xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))
                            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))
                            else None
                        )
                        if pairp(args)
                        else None
                    )
                    if al_equal(op, "h.const")
                    else None
                ),
                lambda: (
                    (
                        (
                            (
                                (
                                    xa_air_opt_l_ic_fix_p(nth(2, args), valtbl, fm)
                                    if al_truthy(xa_air_opt_l_ic_fix_p(nth(1, args), valtbl, fm))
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
                    if al_equal(op, "l.select")
                    else None
                )
            )
        )
        return xa_air_opt_l_ic_arm_fix(insts, al_wrap((i + 1)), n, valtbl, (map_put(fm, dnm, True) if al_truthy(is_fx) else fm))

# Build select instructions and final arg list for join parameters `jps`, true-args `tas`, false-args `fas`.
# Returns `(list sel-insts-fwd final-args next-n used1)` or nil if any operand pair is incompatible.
# local
def xa_air_opt_l_ic_build_sels(c_op, jps, tas, fas, src, valtbl, blkidx, tm, fm, n, used, sels, args):
    if (jps is None):
        return [reverse(sels), reverse(args), n, used]
    elif ((tas is None) or (fas is None)):
        return None
    else:
        ta = head(tas)
        fa = head(fas)
        pty = (head(jps) if stringp(head(jps)) else str(xa_air_v_param_type(head(jps))))
        if al_equal(ta, fa):
            return xa_air_opt_l_ic_build_sels(c_op, tail(jps), tail(tas), tail(fas), src, valtbl, blkidx, tm, fm, n, used, sels, cons(ta, args))
        else:
            tt = xa_air_opt_l_ic_var_ty(ta, valtbl, tm)
            ft = xa_air_opt_l_ic_var_ty(fa, valtbl, tm)
            if (stringp(tt) and
                stringp(ft) and
                al_equal(tt, pty) and
                al_equal(ft, pty) and
                al_truthy(xa_air_opt_l_ic_sel_ty_p(pty))):
                fr = xa_air_opt_l_ic_fresh(n, valtbl, blkidx, used)
                snm = head(fr)
                fcts = (
                    ["fix"]
                    if (al_equal(pty, "val") and
                        al_truthy(xa_air_opt_l_ic_fix_p(ta, valtbl, fm)) and
                        al_truthy(xa_air_opt_l_ic_fix_p(fa, valtbl, fm)))
                    else None
                )
                si = xa_air_mk_inst([[snm, pty]], "l.select", [c_op, ta, fa], fcts, src, None)
                return xa_air_opt_l_ic_build_sels(c_op, tail(jps), tail(tas), tail(fas), src, valtbl, blkidx, tm, (map_put(fm, snm, True) if pairp(fcts) else fm), tail(fr), map_put(used, snm, True), cons(si, sels), cons([sym("var"), snm], args))
            else:
                return None

# Append stripped instructions from `vec[i..n-1]` onto reversed accumulator `acc`.
# local
def xa_air_opt_l_ic_push_arm(v, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_opt_l_ic_push_arm(v, al_wrap((i + 1)), n, cons(xa_air_opt_l_ic_strip_inst(al_vec_ref(v, i)), acc))

# Push list `xs` in order onto reversed accumulator `acc`.
# local
def xa_air_opt_l_ic_push_list(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_opt_l_ic_push_list(tail(xs), cons(head(xs), acc))

# Push vector slice `v[i..n-1]` verbatim onto reversed accumulator `acc`.
def xa_air_opt_l_ic_push_vec(v, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_opt_l_ic_push_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Combine `p-insts` with hoisted `t-insts`/`e-insts` and `sel-insts`, placing arms before a trailing `c = l.<cmp>`
# when neither arm references `c` so backends fuse `cmp` + `cmovcc`/`csel` directly.
# local
def xa_air_opt_l_ic_splice_insts(p_insts, c_name, t_insts, e_insts, sel_insts):
    np = al_len(p_insts)
    nt = (0 if (t_insts is None) else al_len(t_insts))
    ne = (0 if (e_insts is None) else al_len(e_insts))
    last_i = (al_vec_ref(p_insts, al_wrap((np - 1))) if (np > 0) else None)
    l_dsts = (None if (last_i is None) else xa_air_inst_dsts(last_i))
    l_op = ("" if (last_i is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_inst_op(last_i)))
    hoist_before_cmp = (
        (
            (
                (
                    (
                        (
                            (
                                al_bool(al_num_eq(nt, 0)) or
                                al_bool((not al_truthy(xa_air_opt_l_ic_vec_uses_p(t_insts, 0, nt, c_name))))
                            ) and
                            (
                                al_bool(al_num_eq(ne, 0)) or
                                al_bool((not al_truthy(xa_air_opt_l_ic_vec_uses_p(e_insts, 0, ne, c_name))))
                            )
                        )
                        if al_truthy(xa_air_opt_l_ic_cmp_op_p(l_op))
                        else None
                    )
                    if al_equal(xa_air_v_dst_name(head(l_dsts)), c_name)
                    else None
                )
                if (tail(l_dsts) is None)
                else None
            )
            if pairp(l_dsts)
            else None
        )
        if (np > 0)
        else None
    )
    if al_truthy(hoist_before_cmp):
        a0 = xa_air_opt_l_ic_push_vec(p_insts, 0, al_wrap((np - 1)), None)
        a1 = (a0 if al_num_eq(nt, 0) else xa_air_opt_l_ic_push_arm(t_insts, 0, nt, a0))
        __th_1 = (a1 if al_num_eq(ne, 0) else xa_air_opt_l_ic_push_arm(e_insts, 0, ne, a1))
        __th_2 = cons(last_i, __th_1)
        __th_3 = xa_air_opt_l_ic_push_list(sel_insts, __th_2)
        __th_4 = reverse(__th_3)
        return xa_air_list_to_vec(__th_4)
    else:
        a0 = xa_air_opt_l_ic_push_vec(p_insts, 0, np, None)
        a1 = (a0 if al_num_eq(nt, 0) else xa_air_opt_l_ic_push_arm(t_insts, 0, nt, a0))
        __th_1 = (a1 if al_num_eq(ne, 0) else xa_air_opt_l_ic_push_arm(e_insts, 0, ne, a1))
        __th_2 = xa_air_opt_l_ic_push_list(sel_insts, __th_1)
        __th_3 = reverse(__th_2)
        return xa_air_list_to_vec(__th_3)

# True when block `blk` (id `bid`) is a valid single-predecessor pure-ALU arm (`<= 5` insts, no params/attrs).
# local
def xa_air_opt_l_ic_valid_arm_p(blk, bid, p_id, ic, dead, mod_m):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda ni:
                                        (xa_air_opt_l_ic_arm_ok_p(xa_air_blk_insts(blk), 0, ni) if (ni <= 18) else None)
                                )(al_len(xa_air_blk_insts(blk)))
                                if al_truthy(xa_air_opt_l_fd_plain_blk_p(blk))
                                else None
                            )
                            if (xa_air_blk_params(blk) is None)
                            else None
                        )
                        if al_equal(ic.get(bid), 1)
                        else None
                    )
                    if (not (bid in mod_m))
                    else None
                )
                if (not (bid in dead))
                else None
            )
            if (not al_num_eq(bid, 0))
            else None
        )
        if (not al_num_eq(bid, p_id))
        else None
    )

# If `blk` is a shared (`ic > 1`) plain 0-param block whose sole instruction is `(= (d val) (h.const (i K)))`
# ending in `(ret d)`, clone that single const instruction with a fresh SSA name; returns `(list insts-vec ret-op next-n used1)` or nil.
# local
def xa_air_opt_l_ic_shared_cret(blk, bid, p_id, dead, mod_m, valtbl, blkidx, n, used):
    if (al_num_eq(bid, p_id) or
        al_num_eq(bid, 0) or
        (bid in dead) or
        (bid in mod_m) or
        (not (xa_air_blk_params(blk) is None)) or
        (not al_truthy(xa_air_opt_l_fd_plain_blk_p(blk)))):
        return None
    else:
        rv = xa_air_opt_l_ic_ret1(blk)
        insts = xa_air_blk_insts(blk)
        if ((not (rv is None)) and al_eq(xa_air_v_op_tag(rv), sym("var")) and al_num_eq(al_len(insts), 1)):
            ins = insts[0]
            dsts = xa_air_inst_dsts(ins)
            op0 = xa_air_inst_op(ins)
            op = (op0 if stringp(op0) else str(op0))
            args = xa_air_inst_args(ins)
            if (al_equal(op, "h.const") and
                pairp(dsts) and
                (tail(dsts) is None) and
                al_equal(xa_air_v_dst_name(head(dsts)), xa_air_v_op_arg1(rv)) and
                pairp(args) and
                al_eq(head(head(args)), sym("imm-i"))):
                fr = xa_air_opt_l_ic_fresh(n, valtbl, blkidx, used)
                fnm = head(fr)
                nins = xa_air_mk_inst(
                    [[fnm, xa_air_v_dst_type(head(dsts))]],
                    xa_air_inst_op(ins),
                    args,
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return [xa_air_list_to_vec([nins]), [sym("var"), fnm], tail(fr), map_put(used, fnm, True)]
            else:
                return None
        else:
            return None

# Handle 2-ret if-conversion where at least one arm is a shared 1-inst `h.const` ret block (cloned with a fresh SSA name).
# local
def xa_air_opt_l_ic_try_ret2_shared(blk, b, bt, be, t_id, e_id, t_ok, e_ok, c_op, c_name, src, valtbl, blkidx, dead, mod_m, n, used):
    vt0 = (xa_air_opt_l_ic_ret1(bt) if al_truthy(t_ok) else None)
    ve0 = (xa_air_opt_l_ic_ret1(be) if al_truthy(e_ok) else None)
    ct = (
        None
        if (not (vt0 is None))
        else xa_air_opt_l_ic_shared_cret(bt, t_id, b, dead, mod_m, valtbl, blkidx, n, used)
    )
    n1 = (n if (ct is None) else nth(2, ct))
    u1 = (used if (ct is None) else nth(3, ct))
    ce = (
        None
        if (not (ve0 is None))
        else xa_air_opt_l_ic_shared_cret(be, e_id, b, dead, mod_m, valtbl, blkidx, n1, u1)
    )
    if (al_num_eq(t_id, e_id) or ((vt0 is None) and (ct is None)) or ((ve0 is None) and (ce is None))):
        return None
    else:
        ti = (xa_air_blk_insts(bt) if (ct is None) else nth(0, ct))
        ei = (xa_air_blk_insts(be) if (ce is None) else nth(0, ce))
        vt = (vt0 if (ct is None) else nth(1, ct))
        ve = (ve0 if (ce is None) else nth(1, ce))
        n2 = (n1 if (ce is None) else nth(2, ce))
        u2 = (u1 if (ce is None) else nth(3, ce))
        dids = xa_append_fast(([t_id] if (ct is None) else None), ([e_id] if (ce is None) else None))
        if (al_wrap((al_len(ti) + al_len(ei))) > 28):
            return None
        else:
            tm1 = xa_air_opt_l_ic_arm_types(ei, 0, al_len(ei), xa_air_opt_l_ic_arm_types(ti, 0, al_len(ti), {}))
            fm1 = xa_air_opt_l_ic_arm_fix(ei, 0, al_len(ei), valtbl, xa_air_opt_l_ic_arm_fix(ti, 0, al_len(ti), valtbl, {}))
            rty = xa_air_opt_l_ic_var_ty(vt, valtbl, tm1)
            sr = (
                xa_air_opt_l_ic_build_sels(c_op, [rty], [vt], [ve], src, valtbl, blkidx, tm1, fm1, n2, u2, None, None)
                if stringp(rty)
                else None
            )
            if (sr is None):
                return None
            else:
                ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, ti, ei, nth(0, sr))
                nterm = xa_air_mk_term("ret", nth(1, sr), src, None)
                return [
                    xa_air_mk_blk(
                        xa_air_blk_id(blk),
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        ninsts,
                        nterm,
                        xa_air_blk_attrs(blk)
                    ),
                    dids,
                    nth(2, sr),
                    nth(3, sr)
                ]

# Single-value `ret` operand of `blk`, or nil.
# local
def xa_air_opt_l_ic_ret1(blk):
    tm = xa_air_blk_term(blk)
    op = ("" if (tm is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(tm)))
    args = (None if (tm is None) else xa_air_term_args(tm))
    if (al_equal(op, "ret") and pairp(args) and (tail(args) is None)):
        return head(args)
    else:
        return None

# Attempt to if-convert block `b` into straight-line `l.select` (diamond to J, triangle to J, or 2-ret diamond).
# Returns `(list new-blk dead-ids next-n used1)` or nil.
# local
def xa_air_opt_l_ic_try_blk(blk, b, blocks, blkidx, valtbl, ic, dead, mod_m, n, used):
    tm = xa_air_blk_term(blk)
    op = ("" if (tm is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_term_op(tm)))
    targs = (xa_air_term_args(tm) if al_equal(op, "br") else None)
    if (not (pairp(targs) and
        al_num_eq(xa_list_len(targs), 3) and
        al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) and
        al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")))):
        return None
    else:
        c_op = nth(0, targs)
        c_name = xa_air_v_op_arg1(c_op)
        t_ref = nth(1, targs)
        e_ref = nth(2, targs)
        t_id = blkidx.get(nth(1, t_ref))
        e_id = blkidx.get(nth(1, e_ref))
        t_ea = nth(2, t_ref)
        e_ea = nth(2, e_ref)
        src = xa_air_term_src(tm)
        if ((t_id is None) or (e_id is None) or al_num_eq(t_id, b) or al_num_eq(e_id, b)):
            return None
        else:
            bt = al_vec_ref(blocks, t_id)
            be = al_vec_ref(blocks, e_id)
            t_ok = (xa_air_opt_l_ic_valid_arm_p(bt, t_id, b, ic, dead, mod_m) if (t_ea is None) else None)
            e_ok = (xa_air_opt_l_ic_valid_arm_p(be, e_id, b, ic, dead, mod_m) if (e_ea is None) else None)
            tj = (xa_air_opt_l_fd_jump(bt, blkidx) if al_truthy(t_ok) else None)
            ej = (xa_air_opt_l_fd_jump(be, blkidx) if al_truthy(e_ok) else None)
            if (al_truthy(t_ok) and
                al_truthy(e_ok) and
                (not al_num_eq(t_id, e_id)) and
                (not (tj is None)) and
                (not (ej is None)) and
                al_num_eq(head(tj), head(ej))):
                j_id = head(tj)
                bj = al_vec_ref(blocks, j_id)
                jps = xa_air_blk_params(bj)
                ti = xa_air_blk_insts(bt)
                ei = xa_air_blk_insts(be)
                if ((not al_num_eq(j_id, b)) and
                    (not al_num_eq(j_id, 0)) and
                    (not al_num_eq(j_id, t_id)) and
                    (not al_num_eq(j_id, e_id)) and
                    pairp(jps) and
                    (xa_list_len(jps) <= 2) and
                    (al_wrap((al_len(ti) + al_len(ei))) <= 14)):
                    tm1 = xa_air_opt_l_ic_arm_types(ei, 0, al_len(ei), xa_air_opt_l_ic_arm_types(ti, 0, al_len(ti), {}))
                    fm1 = xa_air_opt_l_ic_arm_fix(ei, 0, al_len(ei), valtbl, xa_air_opt_l_ic_arm_fix(ti, 0, al_len(ti), valtbl, {}))
                    sr = xa_air_opt_l_ic_build_sels(c_op, jps, tail(tj), tail(ej), src, valtbl, blkidx, tm1, fm1, n, used, None, None)
                    if (sr is None):
                        return None
                    else:
                        ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, ti, ei, nth(0, sr))
                        nterm = xa_air_mk_term("jump", [[sym("blk-ref"), xa_air_blk_name(bj), nth(1, sr)]], src, None)
                        return [
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                ninsts,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            [t_id, e_id],
                            nth(2, sr),
                            nth(3, sr)
                        ]
                else:
                    return None
            elif ((t_ea is None) and
                (e_ea is None) and
                (not al_num_eq(t_id, e_id)) and
                (not (xa_air_opt_l_ic_ret1(bt) is None)) and
                (not (xa_air_opt_l_ic_ret1(be) is None))):
                return xa_air_opt_l_ic_try_ret2_shared(blk, b, bt, be, t_id, e_id, t_ok, e_ok, c_op, c_name, src, valtbl, blkidx, dead, mod_m, n, used)
            elif (al_truthy(t_ok) and
                (not (tj is None)) and
                al_num_eq(head(tj), e_id) and
                (not al_num_eq(e_id, 0))):
                bj = be
                jps = xa_air_blk_params(bj)
                ti = xa_air_blk_insts(bt)
                if (pairp(jps) and (xa_list_len(jps) <= 2)):
                    tm1 = xa_air_opt_l_ic_arm_types(ti, 0, al_len(ti), {})
                    fm1 = xa_air_opt_l_ic_arm_fix(ti, 0, al_len(ti), valtbl, {})
                    sr = xa_air_opt_l_ic_build_sels(c_op, jps, tail(tj), e_ea, src, valtbl, blkidx, tm1, fm1, n, used, None, None)
                    if (sr is None):
                        return None
                    else:
                        ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, ti, None, nth(0, sr))
                        nterm = xa_air_mk_term("jump", [[sym("blk-ref"), xa_air_blk_name(bj), nth(1, sr)]], src, None)
                        return [
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                ninsts,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            [t_id],
                            nth(2, sr),
                            nth(3, sr)
                        ]
                else:
                    return None
            elif (al_truthy(e_ok) and
                (not (ej is None)) and
                al_num_eq(head(ej), t_id) and
                (not al_num_eq(t_id, 0))):
                bj = bt
                jps = xa_air_blk_params(bj)
                ei = xa_air_blk_insts(be)
                if (pairp(jps) and (xa_list_len(jps) <= 2)):
                    tm1 = xa_air_opt_l_ic_arm_types(ei, 0, al_len(ei), {})
                    fm1 = xa_air_opt_l_ic_arm_fix(ei, 0, al_len(ei), valtbl, {})
                    sr = xa_air_opt_l_ic_build_sels(c_op, jps, t_ea, tail(ej), src, valtbl, blkidx, tm1, fm1, n, used, None, None)
                    if (sr is None):
                        return None
                    else:
                        ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, None, ei, nth(0, sr))
                        nterm = xa_air_mk_term("jump", [[sym("blk-ref"), xa_air_blk_name(bj), nth(1, sr)]], src, None)
                        return [
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                ninsts,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            [e_id],
                            nth(2, sr),
                            nth(3, sr)
                        ]
                else:
                    return None
            elif (al_num_eq(t_id, e_id) and (not al_num_eq(t_id, 0))):
                bj = bt
                jps = xa_air_blk_params(bj)
                if (pairp(jps) and (xa_list_len(jps) <= 2)):
                    sr = xa_air_opt_l_ic_build_sels(c_op, jps, t_ea, e_ea, src, valtbl, blkidx, {}, {}, n, used, None, None)
                    if (sr is None):
                        return None
                    else:
                        ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, None, None, nth(0, sr))
                        nterm = xa_air_mk_term("jump", [[sym("blk-ref"), xa_air_blk_name(bj), nth(1, sr)]], src, None)
                        return [
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                ninsts,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            None,
                            nth(2, sr),
                            nth(3, sr)
                        ]
                else:
                    return None
            else:
                return None

# Add block IDs in `ids` to map `m`.
# local
def xa_air_opt_l_ic_mark_dead(ids, m):
    if (ids is None):
        return m
    else:
        return xa_air_opt_l_ic_mark_dead(tail(ids), map_put(m, head(ids), True))

# Compute incoming edge count map across all blocks `b..nb-1`.
def xa_air_opt_l_ic_incnts(blocks, b, nb, blkidx, ic):
    if (b >= nb):
        return ic
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_opt_l_ic_incnts(blocks, al_wrap((b + 1)), nb, blkidx, (ic if (tm is None) else xa_air_opt_l_fd_incnt_ops(xa_air_term_args(tm), blkidx, ic)))

# Scan all blocks for one if-conversion pass: `(list blks-m changed)`.
# local
def xa_air_opt_l_ic_scan(blocks, b, nb, blkidx, valtbl, ic, dead, mod_m, n, used, chg):
    if (b >= nb):
        return cons(mod_m, chg)
    elif (b in dead):
        return xa_air_opt_l_ic_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, ic, dead, mod_m, n, used, chg)
    else:
        r = xa_air_opt_l_ic_try_blk(al_vec_ref(blocks, b), b, blocks, blkidx, valtbl, ic, dead, mod_m, n, used)
        if (r is None):
            return xa_air_opt_l_ic_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, ic, dead, mod_m, n, used, chg)
        else:
            return xa_air_opt_l_ic_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, ic, xa_air_opt_l_ic_mark_dead(nth(1, r), dead), map_put(mod_m, b, nth(0, r)), nth(2, r), nth(3, r), True)

# One bounded fixpoint iteration of pure-ALU diamond/triangle/2-ret if-conversion on `fn`.
# True when any block in `blocks[b..nb-1]` contains an `h.case` body-edge instruction.
# local
def xa_air_opt_l_ic_insts_hcase_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda o:
            al_equal((o if stringp(o) else str(o)), "h.case")
    )(xa_air_inst_op(al_vec_ref(insts, i)))):
        return True
    else:
        return xa_air_opt_l_ic_insts_hcase_p(insts, al_wrap((i + 1)), n)

def xa_air_opt_l_ic_has_hcase_p(blocks, b, nb):
    if (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_opt_l_ic_insts_hcase_p(insts, 0, al_len(insts))):
            return True
        else:
            return xa_air_opt_l_ic_has_hcase_p(blocks, al_wrap((b + 1)), nb)

# local
def xa_air_opt_l_ifconv_iter(fn, left):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((left <= 0) or
        (nb < 3) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_l_ic_has_hcase_p(blocks, 0, nb))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        ic = xa_air_opt_l_ic_incnts(blocks, 0, nb, blkidx, {})
        r = xa_air_opt_l_ic_scan(blocks, 0, nb, blkidx, valtbl, ic, {}, {}, 0, {}, None)
        if (tail(r) is None):
            return fn
        else:
            nblks = xa_air_opt_l_fd_rebuild(blocks, 0, nb, head(r), None)
            fn1 = xa_air_opt_l_fn_core(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn, nblks, blkidx)))
            return xa_air_opt_l_ifconv_iter(fn1, al_wrap((left - 1)))

# Public AIR-L pass: convert small pure-ALU diamonds, triangles, and 2-ret diamonds into branchless `l.select`.
def xa_air_opt_l_ifconv_fn(fn):
    if (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt"))):
        return fn
    else:
        return xa_air_opt_l_ifconv_iter(fn, 6)

# Self-test Cycle 3 AIR-L straight-line/loop-splice guards: forged `(fix)` param facts and immediate-return identity calls stay sound.
def xa_air_opt_l_c3_selftest():
    s1 = ("(air-module c3_sl_fix\n" + "  (func h_fix ((x val (fix))) -> (val) (attrs loop-opt)\n" + "    (block e ((x val (fix))) (= (b i64) (l.val.bits x)) (= (r val) (l.fix.word b) (attr tag0 t)) (ret r)))\n" + "  (func id_i ((x i64)) -> (i64) (attrs loop-opt)\n" + "    (block e ((x i64)) (ret x)))\n" + "  (func lp_fix ((x val (fix)) (n i64)) -> (val) (attrs (effects div) loop-opt)\n" + "    (block e ((x val (fix)) (n i64)) (jump (h x n)))\n" + "    (block h ((px val (fix)) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n" + "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n" + "    (block d () (ret px)))\n" + "  (func caller ((v val) (c b1) (y i64) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n" + "    (block e ((v val) (c b1) (y i64) (n i64))\n" + "      (= (a val) (call (sym h_fix) v))\n" + "      (= (k i64) (call (sym id_i) (i 42)))\n" + "      (= (z i64) (l.select c k y))\n" + "      (= (b val) (call (sym lp_fix) a z))\n" + "      (ret b))))\n")
    p1 = xa_air_parse_str(s1)
    fns1 = (
        None
        if al_truthy(xa_air_err_p(p1))
        else xa_air_opt_l_inline_straight_mod(xa_air_mod_funcs(tail(p1)))
    )
    fc = (None if (fns1 is None) else xa_air_opt_st_find_fn_loop(fns1, "caller"))
    vr = (None if (fns1 is None) else xa_air_verify_mod(xa_air_mk_mod("c3_sl_fix", None, fns1, None)))
    ok = (
        al_bool((not (fc is None))) and
        (
            al_bool((not (vr is None))) and
            (
                al_bool((not (head(vr) is None))) and
                (
                    al_bool(al_num_eq(xa_air_opt_st_count_callee(fc, "h_fix"), 1)) and
                    (
                        al_bool(al_num_eq(xa_air_opt_st_count_callee(fc, "id_i"), 1)) and
                        al_bool(al_num_eq(xa_air_opt_st_count_callee(fc, "lp_fix"), 1))
                    )
                )
            )
        )
    )
    return append(
        xa_air_opt_licm_st_fails([xa_air_opt_licm_st_check(ok, "c3-sl-fix-imm-loop-guards")], None),
        xa_air_opt_r2_selftest()
    )

# True when `v` is a non-negative 60-bit fixnum safe for `fxand`/`fxor` (bitwise OR) without sign/bignum overflow.
# local
def xa_air_opt_l_af_u60_p(v):
    return (
        numberp(v) and
        (al_bool((not f64p(v))) and (al_bool((v >= 0)) and al_bool((v <= 1152921504606846975))))
    )

# True when `v` is a signed 60-bit fixnum.
def xa_air_opt_l_af_s60_p(v):
    return (
        numberp(v) and
        (
            al_bool((not f64p(v))) and
            (al_bool((v >= -1152921504606846976)) and al_bool((v <= 1152921504606846975)))
        )
    )

# True when `m` is an exact power of two in `[1, 2^60 - 1]`.
# local
def xa_air_opt_l_af_pow2_p(m):
    return (
        (al_bool((m > 0)) and al_bool(al_num_eq((m & al_wrap((m - 1))), 0)))
        if al_truthy(xa_air_opt_l_af_u60_p(m))
        else None
    )

# Shift non-negative 60-bit mask `m` left by `sh` bits (`0 < sh < 60`), returning nil on overflow past bit 59.
# local
def xa_air_opt_l_af_shl_u60(m, sh):
    if ((not al_truthy(xa_air_opt_l_af_u60_p(m))) or
        (not numberp(sh)) or
        f64p(sh) or
        (sh <= 0) or
        (sh >= 60)):
        return None
    elif (m <= (1152921504606846975 >> (sh & 63))):
        return al_wrap((m << (sh & 63)))
    else:
        return None

# Allocate a fresh SSA name `_af_<k>` absent from `valtbl` and `used`. Returns `(list name next-k used1)`.
# local
def xa_air_opt_l_af_fresh(pfx, k, valtbl, used):
    nm = (pfx + str(k))
    if ((nm in valtbl) or (nm in used)):
        return xa_air_opt_l_af_fresh(pfx, al_wrap((k + 1)), valtbl, used)
    else:
        return [nm, al_wrap((k + 1)), map_put(used, nm, True)]

# Build function-wide single-dst SSA definition map `var-name -> inst` across blocks `b..nb-1`.
# local
def xa_air_opt_l_af_fdef_insts(insts, i, n, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        return xa_air_opt_l_af_fdef_insts(insts, al_wrap((i + 1)), n, (
            map_put(m, xa_air_v_dst_name(head(dsts)), ins)
            if (pairp(dsts) and (tail(dsts) is None))
            else m
        ))

def xa_air_opt_l_af_fdef_blks(blks, b, nb, m):
    if (b >= nb):
        return m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_opt_l_af_fdef_blks(blks, al_wrap((b + 1)), nb, xa_air_opt_l_af_fdef_insts(insts, 0, al_len(insts), m))

# Match `(var, imm-i)` in either order of binary `args`; returns `(cons var-name imm-val)` or nil.
def xa_air_opt_l_af_var_imm(args):
    if (not (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None))):
        return None
    else:
        a0 = nth(0, args)
        a1 = nth(1, args)
        if (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_eq(xa_air_v_op_tag(a1), sym("imm-i"))):
            return cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))
        elif (al_eq(xa_air_v_op_tag(a1), sym("var")) and al_eq(xa_air_v_op_tag(a0), sym("imm-i"))):
            return cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0))
        else:
            return None

# Tail-recursively decompose `opnd` into `(list base-var mask-bits const-bits)` over `l.and`/`l.or` with u60 masks.
# local
def xa_air_opt_l_af_or_decomp_wl(wl, fdef, x_acc, m_acc, k_acc, rem):
    if (wl is None):
        return [x_acc, m_acc, k_acc]
    elif (rem <= 0):
        return None
    else:
        opnd = head(wl)
        rest = tail(wl)
        tg = xa_air_v_op_tag(opnd)
        if al_eq(tg, sym("imm-i")):
            k = xa_air_v_op_arg1(opnd)
            if al_truthy(xa_air_opt_l_af_u60_p(k)):
                return xa_air_opt_l_af_or_decomp_wl(rest, fdef, x_acc, m_acc, (k_acc | k), al_wrap((rem - 1)))
            else:
                return None
        elif al_eq(tg, sym("var")):
            di = fdef.get(xa_air_v_op_arg1(opnd))
            if (di is None):
                return None
            else:
                op0 = xa_air_inst_op(di)
                op = (op0 if stringp(op0) else str(op0))
                as_ = xa_air_inst_args(di)
                if al_equal(op, "l.and"):
                    vi = xa_air_opt_l_af_var_imm(as_)
                    if ((not (vi is None)) and
                        al_truthy(xa_air_opt_l_af_u60_p(tail(vi))) and
                        ((x_acc is None) or al_equal(x_acc, head(vi)))):
                        return xa_air_opt_l_af_or_decomp_wl(rest, fdef, head(vi), (m_acc | tail(vi)), k_acc, al_wrap((rem - 1)))
                    else:
                        return None
                elif (al_equal(op, "l.or") and al_num_eq(xa_list_len(as_), 2)):
                    return xa_air_opt_l_af_or_decomp_wl(cons(nth(0, as_), cons(nth(1, as_), rest)), fdef, x_acc, m_acc, k_acc, al_wrap((rem - 1)))
                else:
                    return None
        else:
            return None

# local
def xa_air_opt_l_af_or_decomp(opnd, fdef, depth):
    return xa_air_opt_l_af_or_decomp_wl([opnd], fdef, None, 0, 0, al_wrap((depth * 4)))

# Try 4A.1 OR-mask merge on `ins`; returns `(list rev-new-insts next-k used1)` or nil.
# local
def xa_air_opt_l_af_try_or_mask(ins, d0, fdef, valtbl, k, used):
    as_ = xa_air_inst_args(ins)
    if (not (al_equal(str(xa_air_v_dst_type(d0)), "i64") and al_num_eq(xa_list_len(as_), 2))):
        return None
    else:
        r0 = xa_air_opt_l_af_or_decomp(nth(0, as_), fdef, 10)
        if (r0 is None):
            return None
        else:
            r1 = xa_air_opt_l_af_or_decomp(nth(1, as_), fdef, 10)
            if (r1 is None):
                return None
            else:
                x0 = nth(0, r0)
                x1 = nth(0, r1)
                x = (x1 if (x0 is None) else x0)
                if ((x is None) or ((not (x0 is None)) and (not (x1 is None)) and (not al_equal(x0, x1)))):
                    return None
                else:
                    m_raw = (nth(1, r0) | nth(1, r1))
                    k0 = nth(2, r0)
                    k1 = nth(2, r1)
                    k_raw = (k0 | k1)
                    m_eff = al_wrap((m_raw - (m_raw & k_raw)))
                    worth = (
                        (al_bool((not (x0 is None))) and al_bool((not (x1 is None)))) or
                        (
                            al_bool((not al_num_eq((m_raw & k_raw), 0))) or
                            (al_bool((not al_num_eq(k0, 0))) and al_bool((not al_num_eq(k1, 0))))
                        )
                    )
                    src = xa_air_inst_src(ins)
                    dsts = xa_air_inst_dsts(ins)
                    if (not al_truthy(worth)):
                        return None
                    elif al_num_eq(m_eff, 0):
                        return [
                            [xa_air_mk_inst(dsts, "l.or", [[sym("imm-i"), k_raw], [sym("imm-i"), 0]], None, src, None)],
                            k,
                            used
                        ]
                    elif al_num_eq(k_raw, 0):
                        return [
                            [xa_air_mk_inst(dsts, "l.and", [[sym("var"), x], [sym("imm-i"), m_eff]], None, src, None)],
                            k,
                            used
                        ]
                    else:
                        fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
                        i1 = xa_air_mk_inst(
                            [[nth(0, fr), "i64"]],
                            "l.and",
                            [[sym("var"), x], [sym("imm-i"), m_eff]],
                            None,
                            src,
                            None
                        )
                        i2 = xa_air_mk_inst(dsts, "l.or", [[sym("var"), nth(0, fr)], [sym("imm-i"), k_raw]], None, src, None)
                        return [[i2, i1], nth(1, fr), nth(2, fr)]

# Try 4A.2 shifted single-bit equality fold `((x >> sh) & m) == {0, m}` -> `(x & (m << sh)) {==, !=} 0`.
# local
def xa_air_opt_l_af_try_shbit(ins, op, d0, fdef, valtbl, k, used):
    vi = xa_air_opt_l_af_var_imm(xa_air_inst_args(ins))
    if ((vi is None) or (not al_equal(str(xa_air_v_dst_type(d0)), "b1"))):
        return None
    else:
        kv = tail(vi)
        ai = fdef.get(head(vi))
        aop = ("" if (ai is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_inst_op(ai)))
        if (not al_equal(aop, "l.and")):
            return None
        else:
            avi = xa_air_opt_l_af_var_imm(xa_air_inst_args(ai))
            if ((avi is None) or
                (not al_truthy(xa_air_opt_l_af_pow2_p(tail(avi)))) or
                (not (al_num_eq(kv, 0) or al_num_eq(kv, tail(avi))))):
                return None
            else:
                m = tail(avi)
                si = fdef.get(head(avi))
                sop = ("" if (si is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_inst_op(si)))
                sas = (None if (si is None) else xa_air_inst_args(si))
                if (not ((al_equal(sop, "l.sar") or al_equal(sop, "l.shr")) and
                    al_num_eq(xa_list_len(sas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")))):
                    return None
                else:
                    xv = xa_air_v_op_arg1(nth(0, sas))
                    sh = xa_air_v_op_arg1(nth(1, sas))
                    m2 = (
                        xa_air_opt_l_af_shl_u60(m, sh)
                        if al_equal(str(xa_air_v_op_type(nth(0, sas), valtbl)), "i64")
                        else None
                    )
                    if (m2 is None):
                        return None
                    else:
                        fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
                        src = xa_air_inst_src(ins)
                        nop = (op if al_num_eq(kv, 0) else ("l.ne" if al_equal(op, "l.eq") else "l.eq"))
                        i1 = xa_air_mk_inst(
                            [[nth(0, fr), "i64"]],
                            "l.and",
                            [[sym("var"), xv], [sym("imm-i"), m2]],
                            None,
                            src,
                            None
                        )
                        i2 = xa_air_mk_inst(
                            xa_air_inst_dsts(ins),
                            nop,
                            [[sym("var"), nth(0, fr)], [sym("imm-i"), 0]],
                            None,
                            src,
                            None
                        )
                        return [[i2, i1], nth(1, fr), nth(2, fr)]

# Match a constant `0` or `1` operand of type `val` (`h.const (i 0|1)`) or `i64` (`imm-i 0|1`).
# local
def xa_air_opt_l_af_const_01(opnd, ty, fdef):
    if al_equal(ty, "i64"):
        if (al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) and
            (al_num_eq(xa_air_v_op_arg1(opnd), 0) or al_num_eq(xa_air_v_op_arg1(opnd), 1))):
            return xa_air_v_op_arg1(opnd)
        else:
            return None
    elif (al_equal(ty, "val") and al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        di = fdef.get(xa_air_v_op_arg1(opnd))
        if ((not (di is None)) and
            al_equal(str(xa_air_inst_op(di)), "h.const") and
            pairp(xa_air_inst_args(di)) and
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(di))), sym("imm-i"))):
            v = xa_air_v_op_arg1(head(xa_air_inst_args(di)))
            if (al_num_eq(v, 0) or al_num_eq(v, 1)):
                return v
            else:
                return None
        else:
            return None
    else:
        return None

# Walk a conjunction `l.select` chain rooted at `ins` returning `{1, 0}` of type `ty` (`val` or `i64`).
# Returns reversed list of `b1` condition var-names (len >= 2) or nil.
# local
def xa_air_opt_l_af_sel_chain(ins, ty, bdef, acc, depth):
    if ((ins is None) or (depth <= 0)):
        return None
    else:
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        as_ = xa_air_inst_args(ins)
        if (not (al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))):
            return None
        else:
            cn = xa_air_v_op_arg1(nth(0, as_))
            ta = nth(1, as_)
            fa = nth(2, as_)
            if (not al_equal(xa_air_opt_l_af_const_01(fa, ty, bdef), 0)):
                return None
            else:
                tv = xa_air_opt_l_af_const_01(ta, ty, bdef)
                if al_equal(tv, 1):
                    if pairp(acc):
                        return cons(cn, acc)
                    else:
                        return None
                elif al_eq(xa_air_v_op_tag(ta), sym("var")):
                    return xa_air_opt_l_af_sel_chain(bdef.get(xa_air_v_op_arg1(ta)), ty, bdef, cons(cn, acc), al_wrap((depth - 1)))
                else:
                    return None

# Collect inner `l.select` var names consumed by another `l.select` in the same block so only chain roots rewrite.
# local
def xa_air_opt_l_af_sel_inner(insts, i, n, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        as_ = xa_air_inst_args(ins)
        return xa_air_opt_l_af_sel_inner(insts, al_wrap((i + 1)), n, (
            map_put(m, xa_air_v_op_arg1(nth(1, as_)), True)
            if (al_equal(op, "l.select") and
                al_num_eq(xa_list_len(as_), 3) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))
            else m
        ))

# Match `c = (l.ge (var x) (imm-i 0))` or `(l.le (imm-i 0) (var x))` on `i64` `x`; returns `x` or nil.
# local
def xa_air_opt_l_af_ge0_var(cn, fdef, valtbl):
    di = fdef.get(cn)
    if (di is None):
        return None
    else:
        op0 = xa_air_inst_op(di)
        op = (op0 if stringp(op0) else str(op0))
        as_ = xa_air_inst_args(di)
        if (al_equal(op, "l.ge") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(nth(1, as_), [sym("imm-i"), 0]) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), valtbl)), "i64")):
            return xa_air_v_op_arg1(nth(0, as_))
        elif (al_equal(op, "l.le") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(0, as_), [sym("imm-i"), 0]) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(1, as_), valtbl)), "i64")):
            return xa_air_v_op_arg1(nth(1, as_))
        else:
            return None

# Partition condition vars `cs` into `(cons ge0-xs other-cs)`.
# local
def xa_air_opt_l_af_part_ge0(cs, fdef, valtbl, gx, oc):
    if (cs is None):
        return cons(reverse(gx), reverse(oc))
    else:
        x = xa_air_opt_l_af_ge0_var(head(cs), fdef, valtbl)
        if (x is None):
            return xa_air_opt_l_af_part_ge0(tail(cs), fdef, valtbl, gx, cons(head(cs), oc))
        else:
            return xa_air_opt_l_af_part_ge0(tail(cs), fdef, valtbl, cons(x, gx), oc)

# Emit `l.or` chain over `xs` (`len >= 2`) onto `acc`; returns `(list res-var rev-acc next-k used1)`.
# local
def xa_air_opt_l_af_emit_or_xs(cur, xs, src, valtbl, k, used, acc):
    if (xs is None):
        return [cur, acc, k, used]
    else:
        fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
        ni = xa_air_mk_inst(
            [[nth(0, fr), "i64"]],
            "l.or",
            [[sym("var"), cur], [sym("var"), head(xs)]],
            None,
            src,
            None
        )
        return xa_air_opt_l_af_emit_or_xs(nth(0, fr), tail(xs), src, valtbl, nth(1, fr), nth(2, fr), cons(ni, acc))

# Emit `l.zext b1 -> i64` + `l.and` conjunction over `cs` (`len >= 1`); returns `(list res-var rev-acc next-k used1)`.
# local
def xa_air_opt_l_af_emit_and_cs(cur, cs, src, valtbl, k, used, acc):
    if (cs is None):
        return [cur, acc, k, used]
    else:
        f1 = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
        iz = xa_air_mk_inst(
            [[nth(0, f1), "i64"]],
            "l.zext",
            [[sym("imm-type"), "i64"], [sym("var"), head(cs)]],
            None,
            src,
            None
        )
        if (cur is None):
            return xa_air_opt_l_af_emit_and_cs(nth(0, f1), tail(cs), src, valtbl, nth(1, f1), nth(2, f1), cons(iz, acc))
        else:
            f2 = xa_air_opt_l_af_fresh("_af_", nth(1, f1), valtbl, nth(2, f1))
            ia = xa_air_mk_inst(
                [[nth(0, f2), "i64"]],
                "l.and",
                [[sym("var"), cur], [sym("var"), nth(0, f1)]],
                None,
                src,
                None
            )
            return xa_air_opt_l_af_emit_and_cs(nth(0, f2), tail(cs), src, valtbl, nth(1, f2), nth(2, f2), cons(ia, cons(iz, acc)))

# Try 4A.4 boolean `l.select` conjunction + sign-bit OR fold on root `ins`.
# local
def xa_air_opt_l_af_try_bool_sel(ins, d0, bdef, fdef, inner, valtbl, k, used):
    dn = xa_air_v_dst_name(d0)
    ty = str(xa_air_v_dst_type(d0))
    if ((dn in inner) or (not (al_equal(ty, "val") or al_equal(ty, "i64")))):
        return None
    else:
        cs = xa_air_opt_l_af_sel_chain(ins, ty, bdef, None, 16)
        if ((cs is None) or (xa_list_len(cs) < 2)):
            return None
        else:
            pt = xa_air_opt_l_af_part_ge0(cs, fdef, valtbl, None, None)
            gx = head(pt)
            oc = tail(pt)
            src = xa_air_inst_src(ins)
            r_ge = (
                (
                    lambda ro:
                        (
                            lambda fc:
                                (
                                    lambda ic:
                                        [cons(nth(0, fc), oc), cons(ic, nth(1, ro)), nth(1, fc), nth(2, fc)]
                                )(xa_air_mk_inst(
                                        [[nth(0, fc), "b1"]],
                                        "l.ge",
                                        [[sym("var"), nth(0, ro)], [sym("imm-i"), 0]],
                                        None,
                                        src,
                                        None
                                    ))
                        )(xa_air_opt_l_af_fresh("_af_", nth(2, ro), valtbl, nth(3, ro)))
                )(xa_air_opt_l_af_emit_or_xs(head(gx), tail(gx), src, valtbl, k, used, None))
                if (xa_list_len(gx) >= 2)
                else [cs, None, k, used]
            )
            ra = xa_air_opt_l_af_emit_and_cs(None, nth(0, r_ge), src, valtbl, nth(2, r_ge), nth(3, r_ge), nth(1, r_ge))
            if al_equal(ty, "i64"):
                icp = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.or",
                    [[sym("var"), nth(0, ra)], [sym("imm-i"), 0]],
                    None,
                    src,
                    None
                )
                return [cons(icp, nth(1, ra)), nth(2, ra), nth(3, ra)]
            else:
                fsh = xa_air_opt_l_af_fresh("_af_", nth(2, ra), valtbl, nth(3, ra))
                ish = xa_air_mk_inst(
                    [[nth(0, fsh), "i64"]],
                    "l.shl",
                    [[sym("var"), nth(0, ra)], [sym("imm-i"), 3]],
                    None,
                    src,
                    None
                )
                ifx = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.fix.word",
                    [[sym("var"), nth(0, fsh)]],
                    ["fix"],
                    src,
                    [["tag0", True]]
                )
                return [cons(ifx, cons(ish, nth(1, ra))), nth(1, fsh), nth(2, fsh)]

# Try B2.1 two-constant `l.add.ovf`/`l.sub.ovf` fold (s60 operands guarantee zero 64-bit signed overflow).
# local
def xa_air_opt_l_af_try_const_ovf(ins, op, dsts, k, used):
    as_ = xa_air_inst_args(ins)
    if (not ((al_equal(op, "l.add.ovf") or al_equal(op, "l.sub.ovf")) and
        al_num_eq(xa_list_len(dsts), 2) and
        al_num_eq(xa_list_len(as_), 2) and
        (xa_air_inst_facts(ins) is None) and
        (xa_air_inst_attrs(ins) is None) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_equal(str(xa_air_v_dst_type(nth(0, dsts))), "i64") and
        al_equal(str(xa_air_v_dst_type(nth(1, dsts))), "b1"))):
        return None
    else:
        a = xa_air_v_op_arg1(nth(0, as_))
        b = xa_air_v_op_arg1(nth(1, as_))
        if (not (al_truthy(xa_air_opt_l_af_s60_p(a)) and al_truthy(xa_air_opt_l_af_s60_p(b)))):
            return None
        else:
            res = ((a + b) if al_equal(op, "l.add.ovf") else (a - b))
            src = xa_air_inst_src(ins)
            i1 = xa_air_mk_inst([nth(0, dsts)], "l.or", [[sym("imm-i"), res], [sym("imm-i"), 0]], None, src, None)
            i2 = xa_air_mk_inst([nth(1, dsts)], "l.ne", [[sym("imm-i"), 0], [sym("imm-i"), 0]], None, src, None)
            return [[i2, i1], k, used]

# True when `vn` is defined by `(l.sext (type i64) i32_var)` (strictly `[-2^31, 2^31-1]`).
# local
def xa_air_opt_l_af_sext32_p(vn, fdef, valtbl):
    di = fdef.get(vn)
    return (
        (
            (
                lambda as_:
                    (
                        al_bool(al_num_eq(xa_list_len(as_), 2)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                            al_equal(str(xa_air_v_op_type(nth(1, as_), valtbl)), "i32")
                        )
                    )
            )(xa_air_inst_args(di))
            if al_equal(str(xa_air_inst_op(di)), "l.sext")
            else None
        )
        if (not (di is None))
        else None
    )

# Strictly tail-recursive worklist check that every var in `wl` lies in `[-2^32, 2^32]`
# (`sext i32`, `add`/`sub` of two `sext i32`, negated, or `l.select` of two).
# local
def xa_air_opt_l_af_s32x_wl(wl, fdef, valtbl, rem):
    if (wl is None):
        return True
    elif (rem <= 0):
        return None
    elif al_truthy(xa_air_opt_l_af_sext32_p(head(wl), fdef, valtbl)):
        return xa_air_opt_l_af_s32x_wl(tail(wl), fdef, valtbl, al_wrap((rem - 1)))
    else:
        di = fdef.get(head(wl))
        if (di is None):
            return None
        else:
            op = str(xa_air_inst_op(di))
            as_ = xa_air_inst_args(di)
            if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_truthy(xa_air_opt_l_af_sext32_p(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl)) and
                al_truthy(xa_air_opt_l_af_sext32_p(xa_air_v_op_arg1(nth(1, as_)), fdef, valtbl))):
                return xa_air_opt_l_af_s32x_wl(tail(wl), fdef, valtbl, al_wrap((rem - 1)))
            elif (al_equal(op, "l.sub") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
                al_num_eq(xa_air_v_op_arg1(nth(0, as_)), 0) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                return xa_air_opt_l_af_s32x_wl(cons(xa_air_v_op_arg1(nth(1, as_)), tail(wl)), fdef, valtbl, al_wrap((rem - 1)))
            elif (al_equal(op, "l.select") and
                al_num_eq(xa_list_len(as_), 3) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var"))):
                return xa_air_opt_l_af_s32x_wl(cons(xa_air_v_op_arg1(nth(1, as_)), cons(xa_air_v_op_arg1(nth(2, as_)), tail(wl))), fdef, valtbl, al_wrap((rem - 1)))
            else:
                return None

# local
def xa_air_opt_l_af_s32x_p(vn, fdef, valtbl):
    return xa_air_opt_l_af_s32x_wl([vn], fdef, valtbl, 16)

# If `vn` is `(l.shl src (i 3))` with `s32x` `src`, return `src` var name; else nil.
# local
def xa_air_opt_l_af_shl3_s32x(vn, fdef, valtbl):
    di = fdef.get(vn)
    if (di is None):
        return None
    else:
        op = str(xa_air_inst_op(di))
        as_ = xa_air_inst_args(di)
        if (al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_num_eq(xa_air_v_op_arg1(nth(1, as_)), 3) and
            al_truthy(xa_air_opt_l_af_s32x_p(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl))):
            return xa_air_v_op_arg1(nth(0, as_))
        else:
            return None

# Try B2.3 `sext i32` + `l.shl _ 3` shift cancellation (`add`/`sub 0`/`select`/`sar`/`cmp`).
# local
def xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used):
    as_ = xa_air_inst_args(ins)
    src = xa_air_inst_src(ins)
    dsts = xa_air_inst_dsts(ins)
    if (al_equal(op, "l.add") and
        al_equal(str(xa_air_v_dst_type(d0)), "i64") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl)
        b = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(1, as_)), fdef, valtbl)
        if ((not (a is None)) and
            (not (b is None)) and
            al_truthy(xa_air_opt_l_af_sext32_p(a, fdef, valtbl)) and
            al_truthy(xa_air_opt_l_af_sext32_p(b, fdef, valtbl))):
            fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
            i1 = xa_air_mk_inst([[nth(0, fr), "i64"]], "l.add", [[sym("var"), a], [sym("var"), b]], None, src, None)
            i2 = xa_air_mk_inst(dsts, "l.shl", [[sym("var"), nth(0, fr)], [sym("imm-i"), 3]], None, src, None)
            return [[i2, i1], nth(1, fr), nth(2, fr)]
        else:
            return None
    elif (al_equal(op, "l.sub") and
        al_equal(str(xa_air_v_dst_type(d0)), "i64") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(nth(0, as_)), 0) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(1, as_)), fdef, valtbl)
        if (a is None):
            return None
        else:
            fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
            i1 = xa_air_mk_inst(
                [[nth(0, fr), "i64"]],
                "l.sub",
                [[sym("imm-i"), 0], [sym("var"), a]],
                None,
                src,
                None
            )
            i2 = xa_air_mk_inst(dsts, "l.shl", [[sym("var"), nth(0, fr)], [sym("imm-i"), 3]], None, src, None)
            return [[i2, i1], nth(1, fr), nth(2, fr)]
    elif (al_equal(op, "l.select") and
        al_equal(str(xa_air_v_dst_type(d0)), "i64") and
        al_num_eq(xa_list_len(as_), 3) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var"))):
        a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(1, as_)), fdef, valtbl)
        b = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(2, as_)), fdef, valtbl)
        if ((not (a is None)) and (not (b is None))):
            fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
            i1 = xa_air_mk_inst(
                [[nth(0, fr), "i64"]],
                "l.select",
                [nth(0, as_), [sym("var"), a], [sym("var"), b]],
                None,
                src,
                None
            )
            i2 = xa_air_mk_inst(dsts, "l.shl", [[sym("var"), nth(0, fr)], [sym("imm-i"), 3]], None, src, None)
            return [[i2, i1], nth(1, fr), nth(2, fr)]
        else:
            return None
    elif (al_equal(op, "l.sar") and
        al_equal(str(xa_air_v_dst_type(d0)), "i64") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(nth(1, as_)), 3)):
        a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl)
        if (a is None):
            return None
        else:
            return [[xa_air_mk_inst(dsts, "l.or", [[sym("var"), a], [sym("imm-i"), 0]], None, src, None)], k, used]
    elif (al_equal(str(xa_air_v_dst_type(d0)), "b1") and
        al_num_eq(xa_list_len(as_), 2) and
        (al_equal(op, "l.ge") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "l.ule") or
            al_equal(op, "l.ult")) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
        a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl)
        kv = xa_air_v_op_arg1(nth(1, as_))
        if ((not (a is None)) and
            al_truthy(xa_air_opt_l_af_s60_p(kv)) and
            al_num_eq((kv % 8), 0) and
            ((not (al_equal(op, "l.ule") or al_equal(op, "l.ult"))) or (kv >= 0))):
            return [
                [xa_air_mk_inst(dsts, op, [[sym("var"), a], [sym("imm-i"), al_div(kv, 8)]], None, src, None)],
                k,
                used
            ]
        else:
            return None
    else:
        return None

# Rewrite instructions `i..n-1` of one block with 4A.1 (OR-mask), 4A.2 (shifted bit cmp), 4A.4 (bool select),
# B2.1 (two-const `l.add.ovf`/`l.sub.ovf`), and B2.3 (`sext i32` + `l.shl 3` cancellation).
# local
def xa_air_opt_l_af_rw_insts(insts, i, n, bdef, fdef, inner, valtbl, k, used, acc, chg):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), fdef, k, used, chg]
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (head(dsts) if al_truthy(one) else None)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        rw = (xa_air_opt_l_af_try_const_ovf(ins, op, dsts, k, used) if (not al_truthy(one)) else (xa_air_opt_l_af_try_or_mask(ins, d0, fdef, valtbl, k, used) if al_equal(op, "l.or") else (al_or(
            xa_air_opt_l_af_try_shbit(ins, op, d0, fdef, valtbl, k, used),
            lambda: xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used)
        ) if (al_equal(op, "l.eq") or al_equal(op, "l.ne")) else (al_or(
            xa_air_opt_l_af_try_bool_sel(ins, d0, bdef, fdef, inner, valtbl, k, used),
            lambda: xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used)
        ) if al_equal(op, "l.select") else (xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used) if (al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            al_equal(op, "l.sar") or
            al_equal(op, "l.ge") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.ule") or
            al_equal(op, "l.ult")) else None)))))
        if (rw is None):
            return xa_air_opt_l_af_rw_insts(insts, al_wrap((i + 1)), n, bdef, fdef, inner, valtbl, k, used, cons(ins, acc), chg)
        else:
            rnew = nth(0, rw)
            fdef1 = xa_air_opt_l_af_fdef_list(rnew, fdef)
            return xa_air_opt_l_af_rw_insts(insts, al_wrap((i + 1)), n, bdef, fdef1, inner, valtbl, nth(1, rw), nth(2, rw), xa_append_fast(rnew, acc), True)

# Add newly generated instructions in list `xs` to `fdef`.
# local
def xa_air_opt_l_af_fdef_list(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        dsts = xa_air_inst_dsts(ins)
        return xa_air_opt_l_af_fdef_list(tail(xs), (
            map_put(m, xa_air_v_dst_name(head(dsts)), ins)
            if (pairp(dsts) and (tail(dsts) is None))
            else m
        ))

# Sweep all blocks `b..nb-1` for algebraic instruction folds (4A.1, 4A.2, 4A.4).
# local
def xa_air_opt_l_af_inst_blks(blks, b, nb, fdef, valtbl, k, used, acc, chg):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), chg]
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        bdef = xa_air_opt_l_af_fdef_insts(insts, 0, ni, {})
        inner = xa_air_opt_l_af_sel_inner(insts, 0, ni, {})
        r = xa_air_opt_l_af_rw_insts(insts, 0, ni, bdef, fdef, inner, valtbl, k, used, None, None)
        nblk = (
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(nth(4, r))
            else blk
        )
        return xa_air_opt_l_af_inst_blks(blks, al_wrap((b + 1)), nb, nth(1, r), valtbl, nth(2, r), nth(3, r), cons(nblk, acc), (chg if al_truthy(chg) else nth(4, r)))

# Count references to SSA var names inside operand list `ops` (strictly tail-recursive over `blk-ref`/`sw-arm`).
# local
def xa_air_opt_l_af_add_op_uses(ops, bid, m):
    if (ops is None):
        return m
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("var")):
            vn = xa_air_v_op_arg1(o)
            old = m.get(vn)
            return xa_air_opt_l_af_add_op_uses(tail(ops), bid, map_put(m, vn, (bid if (old is None) else (bid if al_num_eq(old, bid) else -1))))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_opt_l_af_add_op_uses(xa_append_fast(nth(2, o), tail(ops)), bid, m)
        elif (al_eq(tg, sym("sw-arm")) and pairp(nth(2, o)) and al_eq(head(nth(2, o)), sym("blk-ref"))):
            return xa_air_opt_l_af_add_op_uses(xa_append_fast(nth(2, nth(2, o)), tail(ops)), bid, m)
        else:
            return xa_air_opt_l_af_add_op_uses(tail(ops), bid, m)

# local
def xa_air_opt_l_af_blk_uses_i(insts, i, n, bid, m):
    if (i >= n):
        return m
    else:
        return xa_air_opt_l_af_blk_uses_i(insts, al_wrap((i + 1)), n, bid, xa_air_opt_l_af_add_op_uses(xa_air_inst_args(al_vec_ref(insts, i)), bid, m))

# Map each used var to its sole using block index, or `-1` if used in multiple blocks.
def xa_air_opt_l_af_var_ublk(blks, b, nb, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        m1 = xa_air_opt_l_af_blk_uses_i(insts, 0, al_len(insts), b, m)
        m2 = (m1 if (tm is None) else xa_air_opt_l_af_add_op_uses(xa_air_term_args(tm), b, m1))
        return xa_air_opt_l_af_var_ublk(blks, al_wrap((b + 1)), nb, m2)

# Verify all instructions in block `bid` are pure bit-test ops whose defs are never used outside `bid`.
# local
def xa_air_opt_l_af_pure_local_p(insts, i, n, bid, ublk):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        dsts = xa_air_inst_dsts(ins)
        if ((al_equal(op, "l.and") or
                al_equal(op, "l.eq") or
                al_equal(op, "l.ne") or
                al_equal(op, "l.val.bits")) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_truthy((
                lambda u:
                    (al_bool((u is None)) or al_bool(al_num_eq(u, bid)))
            )(ublk.get(xa_air_v_dst_name(head(dsts)))))):
            return xa_air_opt_l_af_pure_local_p(insts, al_wrap((i + 1)), n, bid, ublk)
        else:
            return None

# Extract normalized bit-test `(list x m k)` meaning `jump-target iff (x & m) != k`, for condition `cn`
# with `jump-on-true-p`. Supports `(x & m) != k`, `(x & m) == k` (flipped), and single-bit `(x & m) == 0`.
# local
def xa_air_opt_l_af_bittest_of(cn, jump_on_true_p, fdef, valtbl):
    ci = fdef.get(cn)
    if (ci is None):
        return None
    else:
        op0 = xa_air_inst_op(ci)
        op = (op0 if stringp(op0) else str(op0))
        vi = (
            xa_air_opt_l_af_var_imm(xa_air_inst_args(ci))
            if (al_equal(op, "l.eq") or al_equal(op, "l.ne"))
            else None
        )
        if ((vi is None) or (not al_truthy(xa_air_opt_l_af_u60_p(tail(vi))))):
            return None
        else:
            ai = fdef.get(head(vi))
            aop = ("" if (ai is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_inst_op(ai)))
            avi = (xa_air_opt_l_af_var_imm(xa_air_inst_args(ai)) if al_equal(aop, "l.and") else None)
            if ((avi is None) or
                (not al_truthy(xa_air_opt_l_af_u60_p(tail(avi)))) or
                (not al_equal(str(xa_air_v_op_type([sym("var"), head(avi)], valtbl)), "i64"))):
                return None
            else:
                x = head(avi)
                m = tail(avi)
                kv = tail(vi)
                ne_jump = (al_equal(op, "l.ne") if al_truthy(jump_on_true_p) else al_equal(op, "l.eq"))
                if (al_truthy(ne_jump) and al_num_eq((kv & m), kv)):
                    return [x, m, kv]
                elif ((not al_truthy(ne_jump)) and al_num_eq(kv, 0) and al_truthy(xa_air_opt_l_af_pow2_p(m))):
                    return [x, m, m]
                elif ((not al_truthy(ne_jump)) and al_num_eq(kv, m) and al_truthy(xa_air_opt_l_af_pow2_p(m))):
                    return [x, m, 0]
                else:
                    return None

# Try 4A.3 disjoint bit-test branch fusion on block `b`. Returns `(list new-blk dead-nid next-k used1)` or nil.
# local
def xa_air_opt_l_af_try_btbr(blk, b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used):
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    ta = (None if (tm is None) else xa_air_term_args(tm))
    if (not (al_equal(top, "br") and
        al_num_eq(xa_list_len(ta), 3) and
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")))):
        return None
    else:
        cn1 = xa_air_v_op_arg1(nth(0, ta))
        tref = nth(1, ta)
        eref = nth(2, ta)
        return al_or(
            xa_air_opt_l_af_btbr_dir(blk, b, cn1, True, tref, eref, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used),
            lambda: xa_air_opt_l_af_btbr_dir(blk, b, cn1, None, eref, tref, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used)
        )

# Directional helper for 4A.3: `b` jumps to `tref` when `cn1 == jtrue1`, else falls to single-pred `nref`.
# local
def xa_air_opt_l_af_btbr_dir(blk, b, cn1, jtrue1, tref, nref, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used):
    if (not (nth(2, nref) is None)):
        return None
    else:
        nid = blkidx.get(nth(1, nref))
        if ((nid is None) or
            al_num_eq(nid, b) or
            al_num_eq(nid, 0) or
            (nid in dead) or
            (not al_num_eq(ic.get(nid), 1))):
            return None
        else:
            nb = al_vec_ref(blks, nid)
            ninsts = xa_air_blk_insts(nb)
            ntm = xa_air_blk_term(nb)
            ntop = ("" if (ntm is None) else str(xa_air_term_op(ntm)))
            nta = (None if (ntm is None) else xa_air_term_args(ntm))
            if (not ((xa_air_blk_params(nb) is None) and
                al_equal(ntop, "br") and
                al_num_eq(xa_list_len(nta), 3) and
                al_eq(xa_air_v_op_tag(nth(0, nta)), sym("var")) and
                al_truthy(xa_air_opt_l_af_pure_local_p(ninsts, 0, al_len(ninsts), nid, ublk)))):
                return None
            else:
                bt1 = xa_air_opt_l_af_bittest_of(cn1, jtrue1, fdef, valtbl)
                nt1 = nth(1, nta)
                ne1 = nth(2, nta)
                m_true = al_equal(nt1, tref)
                m_false = (al_bool((not al_truthy(m_true))) and al_equal(ne1, tref))
                if ((bt1 is None) or ((not al_truthy(m_true)) and (not al_truthy(m_false)))):
                    return None
                else:
                    bt2 = xa_air_opt_l_af_bittest_of(xa_air_v_op_arg1(nth(0, nta)), m_true, fdef, valtbl)
                    fin_ref = (ne1 if al_truthy(m_true) else nt1)
                    if ((bt2 is None) or
                        (not (nth(2, fin_ref) is None)) or
                        (not (nth(2, tref) is None)) or
                        (not al_equal(nth(0, bt1), nth(0, bt2))) or
                        (not al_num_eq((nth(1, bt1) & nth(1, bt2)), 0)) or
                        al_equal(nth(1, fin_ref), xa_air_blk_name(nb))):
                        return None
                    else:
                        f1 = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
                        f2 = xa_air_opt_l_af_fresh("_af_", nth(1, f1), valtbl, nth(2, f1))
                        src = xa_air_term_src(xa_air_blk_term(blk))
                        ia = xa_air_mk_inst(
                            [[nth(0, f1), "i64"]],
                            "l.and",
                            [[sym("var"), nth(0, bt1)], [sym("imm-i"), (nth(1, bt1) | nth(1, bt2))]],
                            None,
                            src,
                            None
                        )
                        icm = xa_air_mk_inst(
                            [[nth(0, f2), "b1"]],
                            "l.ne",
                            [[sym("var"), nth(0, f1)], [sym("imm-i"), (nth(2, bt1) | nth(2, bt2))]],
                            None,
                            src,
                            None
                        )
                        bi = xa_air_blk_insts(blk)
                        nvec = xa_air_list_to_vec(reverse(cons(icm, cons(ia, xa_air_opt_l_ic_push_vec(bi, 0, al_len(bi), None)))))
                        nterm = xa_air_mk_term("br", [[sym("var"), nth(0, f2)], tref, fin_ref], src, None)
                        return [
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                nvec,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            nid,
                            nth(1, f2),
                            nth(2, f2)
                        ]

# Try B2.2 signed-range unsigned compare fusion `(x >= 0) && (x <= K)` -> `(l.ule x (i K))` (or `< K` -> `l.ult`).
# local
def xa_air_opt_l_af_try_rngbr(blk, b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used):
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    ta = (None if (tm is None) else xa_air_term_args(tm))
    if (not (al_equal(top, "br") and
        al_num_eq(xa_list_len(ta), 3) and
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) and
        (nth(2, nth(1, ta)) is None))):
        return None
    else:
        cn1 = xa_air_v_op_arg1(nth(0, ta))
        nref = nth(1, ta)
        fref = nth(2, ta)
        ci1 = fdef.get(cn1)
        nid = blkidx.get(nth(1, nref))
        if ((ci1 is None) or
            (nid is None) or
            al_num_eq(nid, b) or
            al_num_eq(nid, 0) or
            (nid in dead) or
            (not al_num_eq(ic.get(nid), 1))):
            return None
        else:
            op1 = str(xa_air_inst_op(ci1))
            as1 = xa_air_inst_args(ci1)
            x = (xa_air_v_op_arg1(nth(0, as1)) if (al_equal(op1, "l.ge") and
                al_num_eq(xa_list_len(as1), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as1)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as1)), sym("imm-i")) and
                al_num_eq(xa_air_v_op_arg1(nth(1, as1)), 0)) else (xa_air_v_op_arg1(nth(0, as1)) if (al_equal(op1, "l.gt") and
                al_num_eq(xa_list_len(as1), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as1)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as1)), sym("imm-i")) and
                al_num_eq(xa_air_v_op_arg1(nth(1, as1)), -1)) else None))
            nb = al_vec_ref(blks, nid)
            ninsts = xa_air_blk_insts(nb)
            ntm = xa_air_blk_term(nb)
            ntop = ("" if (ntm is None) else str(xa_air_term_op(ntm)))
            nta = (None if (ntm is None) else xa_air_term_args(ntm))
            if ((x is None) or
                (not al_equal(str(xa_air_v_op_type([sym("var"), x], valtbl)), "i64")) or
                (not (xa_air_blk_params(nb) is None)) or
                (not (xa_air_blk_attrs(nb) is None)) or
                (not al_num_eq(al_len(ninsts), 1)) or
                (not al_equal(ntop, "br")) or
                (not al_num_eq(xa_list_len(nta), 3)) or
                (not al_eq(xa_air_v_op_tag(nth(0, nta)), sym("var"))) or
                (not al_eq(xa_air_v_op_tag(nth(1, nta)), sym("blk-ref"))) or
                (not (nth(2, nth(1, nta)) is None)) or
                (not (nth(2, fref) is None)) or
                (not al_equal(nth(2, nta), fref)) or
                al_equal(nth(1, nth(1, nta)), xa_air_blk_name(nb))):
                return None
            else:
                ci2 = ninsts[0]
                ds2 = xa_air_inst_dsts(ci2)
                cn2 = xa_air_v_op_arg1(nth(0, nta))
                op2 = str(xa_air_inst_op(ci2))
                as2 = xa_air_inst_args(ci2)
                if (not (pairp(ds2) and
                    (tail(ds2) is None) and
                    al_equal(xa_air_v_dst_name(head(ds2)), cn2) and
                    al_truthy((lambda u: (al_bool((u is None)) or al_bool(al_num_eq(u, nid))))(ublk.get(cn2))) and
                    (al_equal(op2, "l.le") or al_equal(op2, "l.lt")) and
                    al_num_eq(xa_list_len(as2), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, as2)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, as2)), x) and
                    al_eq(xa_air_v_op_tag(nth(1, as2)), sym("imm-i")))):
                    return None
                else:
                    kv = xa_air_v_op_arg1(nth(1, as2))
                    if (not (al_truthy(xa_air_opt_l_af_s60_p(kv)) and
                        al_truthy((al_bool((kv >= 0)) if al_equal(op2, "l.le") else al_bool((kv > 0)))))):
                        return None
                    else:
                        fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used)
                        src = xa_air_term_src(tm)
                        uop = ("l.ule" if al_equal(op2, "l.le") else "l.ult")
                        icm = xa_air_mk_inst([[nth(0, fr), "b1"]], uop, [[sym("var"), x], [sym("imm-i"), kv]], None, src, None)
                        bi = xa_air_blk_insts(blk)
                        nvec = xa_air_list_to_vec(reverse(cons(icm, xa_air_opt_l_ic_push_vec(bi, 0, al_len(bi), None))))
                        nterm = xa_air_mk_term("br", [[sym("var"), nth(0, fr)], nth(1, nta), fref], src, None)
                        return [
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                nvec,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            nid,
                            nth(1, fr),
                            nth(2, fr)
                        ]

# One pass of 4A.3 disjoint bit-test branch fusion + B2.2 signed-range unsigned fusion across `blks[b..nb-1]`.
# local
def xa_air_opt_l_af_btbr_scan(blks, b, nb, blkidx, ic, ublk, fdef, valtbl, dead, mod_m, k, used, chg):
    if (b >= nb):
        return cons(mod_m, chg)
    elif (b in dead):
        return xa_air_opt_l_af_btbr_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, ublk, fdef, valtbl, dead, mod_m, k, used, chg)
    else:
        r = al_or(
            xa_air_opt_l_af_try_btbr(al_vec_ref(blks, b), b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used),
            lambda: xa_air_opt_l_af_try_rngbr(al_vec_ref(blks, b), b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used)
        )
        if (r is None):
            return xa_air_opt_l_af_btbr_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, ublk, fdef, valtbl, dead, mod_m, k, used, chg)
        else:
            return xa_air_opt_l_af_btbr_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, ublk, fdef, valtbl, map_put(dead, nth(1, r), True), map_put(mod_m, b, nth(0, r)), nth(2, r), nth(3, r), True)

# local
def xa_air_opt_l_af_btbr_iter(fn, left):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if ((left <= 0) or (nb < 3)):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, {})
        ub = xa_air_opt_l_af_var_ublk(blks, 0, nb, {})
        fdef = xa_air_opt_l_af_fdef_blks(blks, 0, nb, {})
        r = xa_air_opt_l_af_btbr_scan(blks, 0, nb, bi, ic, ub, fdef, vt, {}, {}, 0, {}, None)
        if (tail(r) is None):
            return fn
        else:
            nblks = xa_air_opt_l_fd_rebuild(blks, 0, nb, head(r), None)
            fn1 = xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn, nblks, bi)))
            return xa_air_opt_l_af_btbr_iter(fn1, al_wrap((left - 1)))

# Match a block's final `br` as `(list scrut-var key-imm arm-ref next-ref cond-name)` for 4A.5, or nil.
# local
def xa_air_opt_l_af_eq_br(blk, b, fdef, valtbl, ublk, single_inst_p):
    insts = xa_air_blk_insts(blk)
    ni = al_len(insts)
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    ta = (None if (tm is None) else xa_air_term_args(tm))
    if (not (al_equal(top, "br") and
        al_num_eq(xa_list_len(ta), 3) and
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) and
        al_truthy((al_bool(al_num_eq(ni, 1)) if al_truthy(single_inst_p) else al_bool((ni >= 1)))))):
        return None
    else:
        cn = xa_air_v_op_arg1(nth(0, ta))
        ci = (insts[0] if al_truthy(single_inst_p) else fdef.get(cn))
        cop = ("" if (ci is None) else (lambda o: (o if stringp(o) else str(o)))(xa_air_inst_op(ci)))
        vi = (
            xa_air_opt_l_af_var_imm(xa_air_inst_args(ci))
            if (al_equal(cop, "l.eq") or al_equal(cop, "l.ne"))
            else None
        )
        if ((vi is None) or
            (not al_truthy(xa_air_opt_l_af_s60_p(tail(vi)))) or
            (not al_equal(str(xa_air_v_op_type([sym("var"), head(vi)], valtbl)), "i64")) or
            (al_truthy(single_inst_p) and
                al_truthy((
                    lambda ds:
                        al_bool((not (pairp(ds) and
                            (tail(ds) is None) and
                            al_equal(xa_air_v_dst_name(head(ds)), cn) and
                            al_truthy((lambda u: (al_bool((u is None)) or al_bool(al_num_eq(u, b))))(ublk.get(cn))))))
                )(xa_air_inst_dsts(ci))))):
            return None
        elif al_equal(cop, "l.eq"):
            return [head(vi), tail(vi), nth(1, ta), nth(2, ta), cn]
        else:
            return [head(vi), tail(vi), nth(2, ta), nth(1, ta), cn]

# Walk linear `l.eq` chain from `nid` collecting `(arms-rev chain-ids-map default-ref)`.
# local
def xa_air_opt_l_af_eq_walk(nid, scrut, blks, blkidx, ic, fdef, valtbl, ublk, keys, arms, cids):
    blk = al_vec_ref(blks, nid)
    if (al_num_eq(nid, 0) or
        (nid in cids) or
        (not al_num_eq(ic.get(nid), 1)) or
        (not (xa_air_blk_params(blk) is None))):
        return [arms, cids, [sym("blk-ref"), xa_air_blk_name(blk), None]]
    else:
        eb = xa_air_opt_l_af_eq_br(blk, nid, fdef, valtbl, ublk, True)
        if ((eb is None) or
            (not al_equal(nth(0, eb), scrut)) or
            (nth(1, eb) in keys) or
            (not (nth(2, nth(2, eb)) is None)) or
            (not (nth(2, nth(3, eb)) is None))):
            return [arms, cids, [sym("blk-ref"), xa_air_blk_name(blk), None]]
        else:
            nref = nth(3, eb)
            arms1 = cons(cons(nth(1, eb), nth(2, eb)), arms)
            cids1 = map_put(cids, nid, True)
            keys1 = map_put(keys, nth(1, eb), True)
            nxt = blkidx.get(nth(1, nref))
            if (nxt is None):
                return [arms1, cids1, nref]
            else:
                return xa_air_opt_l_af_eq_walk(nxt, scrut, blks, blkidx, ic, fdef, valtbl, ublk, keys1, arms1, cids1)

# Tail-recursive insertion-sort for `(key . arm-ref)` pairs in ascending `key` order.
# local
def xa_air_opt_l_af_ins_arm(item, xs, pref):
    if (xs is None):
        return xa_rev_prepend(pref, [item])
    elif (head(item) < head(head(xs))):
        return xa_rev_prepend(pref, cons(item, xs))
    else:
        return xa_air_opt_l_af_ins_arm(item, tail(xs), cons(head(xs), pref))

def xa_air_opt_l_af_sort_arms(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_opt_l_af_sort_arms(tail(xs), xa_air_opt_l_af_ins_arm(head(xs), acc, None))

# Verify no arm or default target jumps back into any consumed chain block in `cids`.
def xa_air_opt_l_af_targets_safe_p(arms, dref, cids, blkidx):
    if (arms is None):
        id = blkidx.get(nth(1, dref))
        return (al_bool((id is None)) or al_bool((not (id in cids))))
    else:
        id = blkidx.get(nth(1, tail(head(arms))))
        if ((not (id is None)) and (id in cids)):
            return None
        else:
            return xa_air_opt_l_af_targets_safe_p(tail(arms), dref, cids, blkidx)

# Allocate a fresh block name `_afb_<k>` absent from `blkidx` and `bused`.
# local
def xa_air_opt_l_af_fresh_blk(k, blkidx, bused):
    nm = ("_afb_" + str(k))
    if ((nm in blkidx) or (nm in bused)):
        return xa_air_opt_l_af_fresh_blk(al_wrap((k + 1)), blkidx, bused)
    else:
        return [nm, al_wrap((k + 1)), map_put(bused, nm, True)]

# Split list `xs` at index `n` into `(cons prefix suffix)`.
# local
def xa_air_opt_l_af_split_n(xs, n, acc):
    if ((n <= 0) or (xs is None)):
        return cons(reverse(acc), xs)
    else:
        return xa_air_opt_l_af_split_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Tail-recursive worklist builder for balanced binary decision tree over sorted `arms` (`len >= 1`).
# Each work item is `(list is-root bid bnm sub-arms)`. Returns `(list root-insts root-term new-blks-rev)`.
# local
def xa_air_opt_l_af_bt_wl(wl, scrut, dref, src, nbid, vk, bk, vt, blkidx, vused, bused, r_insts, r_term, blks_acc):
    if (wl is None):
        return [r_insts, r_term, blks_acc]
    else:
        it = head(wl)
        rest = tail(wl)
        is_root = nth(0, it)
        bid = nth(1, it)
        bnm = nth(2, it)
        arms = nth(3, it)
        len_a = xa_list_len(arms)
        if al_num_eq(len_a, 1):
            fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused)
            ic = xa_air_mk_inst(
                [[nth(0, fc), "b1"]],
                "l.eq",
                [[sym("var"), scrut], [sym("imm-i"), head(head(arms))]],
                None,
                src,
                None
            )
            tm = xa_air_mk_term("br", [[sym("var"), nth(0, fc)], tail(head(arms)), dref], src, None)
            if al_truthy(is_root):
                return xa_air_opt_l_af_bt_wl(rest, scrut, dref, src, nbid, nth(1, fc), bk, vt, blkidx, nth(2, fc), bused, [ic], tm, blks_acc)
            else:
                nb = xa_air_mk_blk(bid, bnm, None, xa_air_list_to_vec([ic]), tm, None)
                return xa_air_opt_l_af_bt_wl(rest, scrut, dref, src, nbid, nth(1, fc), bk, vt, blkidx, nth(2, fc), bused, r_insts, r_term, cons(nb, blks_acc))
        elif al_num_eq(len_a, 2):
            rb = xa_air_opt_l_af_fresh_blk(bk, blkidx, bused)
            rnm = nth(0, rb)
            rid = nbid
            fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused)
            ic = xa_air_mk_inst(
                [[nth(0, fc), "b1"]],
                "l.eq",
                [[sym("var"), scrut], [sym("imm-i"), head(head(arms))]],
                None,
                src,
                None
            )
            tm = xa_air_mk_term(
                "br",
                [[sym("var"), nth(0, fc)], tail(head(arms)), [sym("blk-ref"), rnm, None]],
                src,
                None
            )
            wl1 = cons([None, rid, rnm, tail(arms)], rest)
            if al_truthy(is_root):
                return xa_air_opt_l_af_bt_wl(wl1, scrut, dref, src, al_wrap((nbid + 1)), nth(1, fc), nth(1, rb), vt, blkidx, nth(2, fc), nth(2, rb), [ic], tm, blks_acc)
            else:
                nb = xa_air_mk_blk(bid, bnm, None, xa_air_list_to_vec([ic]), tm, None)
                return xa_air_opt_l_af_bt_wl(wl1, scrut, dref, src, al_wrap((nbid + 1)), nth(1, fc), nth(1, rb), vt, blkidx, nth(2, fc), nth(2, rb), r_insts, r_term, cons(nb, blks_acc))
        else:
            sp = xa_air_opt_l_af_split_n(arms, al_wrap((len_a // 2)), None)
            l_arms = head(sp)
            r_arms = tail(sp)
            piv = head(head(r_arms))
            lb = xa_air_opt_l_af_fresh_blk(bk, blkidx, bused)
            rb = xa_air_opt_l_af_fresh_blk(nth(1, lb), blkidx, nth(2, lb))
            lnm = nth(0, lb)
            rnm = nth(0, rb)
            lid = nbid
            rid = al_wrap((nbid + 1))
            fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused)
            ic = xa_air_mk_inst(
                [[nth(0, fc), "b1"]],
                "l.lt",
                [[sym("var"), scrut], [sym("imm-i"), piv]],
                None,
                src,
                None
            )
            tm = xa_air_mk_term(
                "br",
                [[sym("var"), nth(0, fc)], [sym("blk-ref"), lnm, None], [sym("blk-ref"), rnm, None]],
                src,
                None
            )
            wl1 = cons([None, lid, lnm, l_arms], cons([None, rid, rnm, r_arms], rest))
            if al_truthy(is_root):
                return xa_air_opt_l_af_bt_wl(wl1, scrut, dref, src, al_wrap((nbid + 2)), nth(1, fc), nth(1, rb), vt, blkidx, nth(2, fc), nth(2, rb), [ic], tm, blks_acc)
            else:
                nb = xa_air_mk_blk(bid, bnm, None, xa_air_list_to_vec([ic]), tm, None)
                return xa_air_opt_l_af_bt_wl(wl1, scrut, dref, src, al_wrap((nbid + 2)), nth(1, fc), nth(1, rb), vt, blkidx, nth(2, fc), nth(2, rb), r_insts, r_term, cons(nb, blks_acc))

# Try 4A.5 balanced binary search tree conversion on linear `>= 5`-arm `l.eq` chain rooted at `b`.
# local
def xa_air_opt_l_af_bsearch_scan(blks, b, nb, blkidx, ic, fdef, vt, ublk):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        eb = xa_air_opt_l_af_eq_br(blk, b, fdef, vt, ublk, None)
        if ((eb is None) or (not (nth(2, nth(2, eb)) is None)) or (not (nth(2, nth(3, eb)) is None))):
            return xa_air_opt_l_af_bsearch_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
        else:
            nid = blkidx.get(nth(1, nth(3, eb)))
            if (nid is None):
                return xa_air_opt_l_af_bsearch_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
            else:
                wk = xa_air_opt_l_af_eq_walk(nid, nth(0, eb), blks, blkidx, ic, fdef, vt, ublk, map_put({}, nth(1, eb), True), [cons(nth(1, eb), nth(2, eb))], map_put({}, b, True))
                arms = nth(0, wk)
                cids = nth(1, wk)
                dref = nth(2, wk)
                if ((xa_list_len(arms) >= 5) and
                    al_truthy(xa_air_opt_l_af_targets_safe_p(arms, dref, cids, blkidx))):
                    return [b, nth(0, eb), xa_air_opt_l_af_sort_arms(arms, None), dref]
                else:
                    return xa_air_opt_l_af_bsearch_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)

# local
def xa_air_opt_l_af_bsearch_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if (nb < 6):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, {})
        fdef = xa_air_opt_l_af_fdef_blks(blks, 0, nb, {})
        ub = xa_air_opt_l_af_var_ublk(blks, 0, nb, {})
        hit = xa_air_opt_l_af_bsearch_scan(blks, 0, nb, bi, ic, fdef, vt, ub)
        if (hit is None):
            return fn
        else:
            b0 = nth(0, hit)
            blk = al_vec_ref(blks, b0)
            bt = xa_air_opt_l_af_bt_wl([[True, b0, xa_air_blk_name(blk), nth(2, hit)]], nth(1, hit), nth(3, hit), xa_air_term_src(xa_air_blk_term(blk)), nb, 0, 0, vt, bi, {}, {}, None, None, None)
            bi0 = xa_air_blk_insts(blk)
            ni0 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_l_ic_push_vec(bi0, 0, al_len(bi0), None)), nth(0, bt)))
            nblk0 = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni0,
                nth(1, bt),
                xa_air_blk_attrs(blk)
            )
            base = xa_air_opt_l_fd_rebuild(blks, 0, nb, map_put({}, b0, nblk0), None)
            all_b = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_l_ic_push_vec(base, 0, al_len(base), None)), reverse(nth(2, bt))))
            return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn, all_b)))

# Sink single-use `br` comparison `cn` to the end of `blk` past pure intervening instructions (restores cmp+jcc fusion).
# local
def xa_air_opt_l_af_sink_brcmp_blk(blk):
    insts = xa_air_blk_insts(blk)
    ni = al_len(insts)
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    ta = (None if (tm is None) else xa_air_term_args(tm))
    if (not ((ni >= 2) and
        al_equal(top, "br") and
        al_num_eq(xa_list_len(ta), 3) and
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")))):
        return None
    else:
        cn = xa_air_v_op_arg1(nth(0, ta))
        last_i = al_vec_ref(insts, al_wrap((ni - 1)))
        lds = xa_air_inst_dsts(last_i)
        if (pairp(lds) and (tail(lds) is None) and al_equal(xa_air_v_dst_name(head(lds)), cn)):
            return None
        else:
            ci = xa_air_opt_l_af_find_cmp_idx(insts, 0, al_wrap((ni - 1)), cn)
            if ((ci < 0) or
                (not al_truthy(xa_air_opt_l_af_tail_pure_no_use_p(insts, al_wrap((ci + 1)), ni, cn)))):
                return None
            else:
                cins = al_vec_ref(insts, ci)
                pre = xa_air_opt_l_ic_push_vec(insts, 0, ci, None)
                mid = xa_air_opt_l_ic_push_vec(insts, al_wrap((ci + 1)), ni, pre)
                nvec = xa_air_list_to_vec(reverse(cons(cins, mid)))
                return xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nvec,
                    tm,
                    xa_air_blk_attrs(blk)
                )

# local
def xa_air_opt_l_af_find_cmp_idx(insts, i, lim, cn):
    if (i >= lim):
        return -1
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            al_equal(xa_air_v_dst_name(head(ds)), cn) and
            al_truthy(xa_air_opt_l_cmp_op_p(str(xa_air_inst_op(ins))))):
            return i
        else:
            return xa_air_opt_l_af_find_cmp_idx(insts, al_wrap((i + 1)), lim, cn)

# local
def xa_air_opt_l_af_tail_pure_no_use_p(insts, i, n, cn):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        if (al_truthy(xa_air_opt_l_ic_op_ok_p(op)) and
            (not al_truthy(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), cn, "__none__")))):
            return xa_air_opt_l_af_tail_pure_no_use_p(insts, al_wrap((i + 1)), n, cn)
        else:
            return None

# local
def xa_air_opt_l_af_sink_blks(blks, b, nb, acc, chg):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        blk = al_vec_ref(blks, b)
        nb1 = xa_air_opt_l_af_sink_brcmp_blk(blk)
        return xa_air_opt_l_af_sink_blks(blks, al_wrap((b + 1)), nb, cons((blk if (nb1 is None) else nb1), acc), (chg if al_truthy(chg) else al_bool((not (nb1 is None)))))

# Public AIR-L pass: algebraic folds (OR-mask merge, shifted bit-test, bool select + sign-bit OR,
# two-const `l.*.ovf`, `sext i32` + `l.shl 3` cancellation, disjoint bit-test & signed-range branch fusion,
# balanced binary search for dense `l.eq` chains, and branch-compare sinking).
def xa_air_opt_l_alg_fold_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if ((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "loop-opt"))) or
        (nb <= 0) or
        al_truthy(xa_air_opt_has_handler_p(blks, 0, nb)) or
        al_truthy(xa_air_opt_l_ic_has_hcase_p(blks, 0, nb))):
        return fn
    else:
        fdef = xa_air_opt_l_af_fdef_blks(blks, 0, nb, {})
        vt = xa_air_fn_valtbl(fn)
        r1 = xa_air_opt_l_af_inst_blks(blks, 0, nb, fdef, vt, 0, {}, None, None)
        fn1 = (
            xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, nth(0, r1), xa_air_fn_blkidx(fn)))
            if al_truthy(nth(1, r1))
            else fn
        )
        fn2 = xa_air_opt_l_af_btbr_iter(fn1, 4)
        fn3 = xa_air_opt_l_af_bsearch_fn(fn2)
        fn4 = (fn if (al_eq(fn1, fn) and al_eq(fn2, fn1) and al_eq(fn3, fn2)) else xa_air_opt_l_fn_core(fn3))
        b4 = xa_air_fn_blocks(fn4)
        sr = xa_air_opt_l_af_sink_blks(b4, 0, al_len(b4), None, None)
        if al_truthy(tail(sr)):
            return xa_air_opt_rebuild_fn_bi(fn4, head(sr), xa_air_fn_blkidx(fn4))
        else:
            return fn4

# Rewrite the cloned `l.eq`/`l.ne` loop guard instruction `cn` to `l.uge`/`l.ult` with IV `xn` on the left.
# local
def xa_air_opt_loop_eq2u_insts(insts, i: int, n: int, cn, xn, eop, nop, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        op = (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) if al_equal(d0, cn) else None)
        as_ = (xa_air_inst_args(ins) if al_equal(op, eop) else None)
        nins = (xa_air_mk_inst(ds, nop, as_, xa_air_inst_facts(ins), xa_air_inst_src(ins), None) if (al_num_eq(xa_list_len(as_), 2) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, as_))) and
            al_equal(nth(1, nth(0, as_)), xn)) else (xa_air_mk_inst(
            ds,
            nop,
            [nth(1, as_), nth(0, as_)],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            None
        ) if (al_num_eq(xa_list_len(as_), 2) and
            al_truthy(xa_air_opt_licm_var_p(nth(1, as_))) and
            al_equal(nth(1, nth(1, as_)), xn)) else ins))
        return xa_air_opt_loop_eq2u_insts(insts, al_wrap((i + 1)), n, cn, xn, eop, nop, cons(nins, acc))

# Walk fast-clone blocks `blks` to rewrite guard block `gbn`'s `l.eq`/`l.ne` guard to `l.uge`/`l.ult`.
# local
def xa_air_opt_loop_eq2u_blks(blks, gbn, cn, xn, eop, nop, acc):
    if (blks is None):
        return reverse(acc)
    else:
        b = head(blks)
        b1 = (
            (
                lambda is_:
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        xa_air_blk_name(b),
                        xa_air_blk_params(b),
                        xa_air_opt_loop_eq2u_insts(is_, 0, al_len(is_), cn, xn, eop, nop, None),
                        xa_air_blk_term(b),
                        xa_air_blk_attrs(b)
                    )
            )(xa_air_blk_insts(b))
            if al_equal(xa_air_blk_name(b), gbn)
            else b
        )
        return xa_air_opt_loop_eq2u_blks(tail(blks), gbn, cn, xn, eop, nop, cons(b1, acc))

# Rewrite the cloned `l.eq`/`l.ne` loop guard in `cblks` to `l.uge`/`l.ult` once the BCE dispatch proved
# `0 <= b0 < lim`, `lim + c > lim`, and `(lim - b0) & (c - 1) = 0`, exposing `0 <=u iv <u lim` to AIR-L/MIR CT checks.
def xa_air_opt_loop_eq_to_u(cblks, lp, iv, dk, fx, blocks, bmap, vmap):
    gbn = (
        bmap.get(xa_air_blk_name(al_vec_ref(blocks, iv[12])))
        if (al_truthy(iv[15]) and (iv[13] is None) and al_num_eq(iv[14], 0))
        else None
    )
    cv = (None if (gbn is None) else vmap.get(iv[10]))
    cn = (nth(1, cv) if al_truthy(xa_air_opt_licm_var_p(cv)) else None)
    x = iv[3]
    xn = (
        (
            lambda rx:
                (nth(1, rx) if al_truthy(xa_air_opt_licm_var_p(rx)) else nth(1, x))
        )(vmap.get(nth(1, x)))
        if ((not (cn is None)) and al_truthy(xa_air_opt_licm_var_p(x)))
        else None
    )
    if (xn is None):
        return cblks
    else:
        inv = iv[11]
        return xa_air_opt_loop_eq2u_blks(cblks, gbn, cn, xn, ("l.eq" if al_truthy(inv) else "l.ne"), ("l.uge" if al_truthy(inv) else "l.ult"), None)

