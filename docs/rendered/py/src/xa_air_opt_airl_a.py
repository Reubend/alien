# [Alien pure view (python) | 161 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Tag-0 & constant-i64 helpers
# Checks whether an i64 operand is provably a multiple of 8 (low 3 tag bits == 0) for tag0/mask optimizations.
def xa_air_opt_l_op_tag0_p(opnd, tag0_m):
    if (not pairp(opnd)):
        return None
    else:
        tag = head(opnd)
        if al_eq(tag, sym("imm-i")):
            return al_bool(al_num_eq((nth(1, opnd) % 8), 0))
        elif al_eq(tag, sym("var")):
            return al_bool((nth(1, opnd) in tag0_m))
        else:
            return None

# Tail-recursive helper searching for an unsigned 64-bit power-of-two exponent in 1..63, or -1.
def xa_air_opt_u64_pow2_exp_loop(n, p, k):
    if (k > 63):
        return -1
    elif al_num_eq(n, p):
        return k
    elif (n < p):
        return -1
    else:
        return xa_air_opt_u64_pow2_exp_loop(n, (p * 2), al_wrap((k + 1)))

# Returns the base-2 exponent for powers of two in 2..2^63, or -1; used by constant div/rem strength reduction.
def xa_air_opt_u64_pow2_exp(n):
    if ((not numberp(n)) or f64p(n) or (n < 2)):
        return -1
    else:
        return xa_air_opt_u64_pow2_exp_loop(n, 2, 1)

# Computes (ceil(log2(d)) . 2^ceil(log2(d))) for Granlund-Montgomery unsigned division magic synthesis.
def xa_air_opt_ceil_log2_pair(d, p, k):
    if (d < p):
        return cons(k, p)
    else:
        return xa_air_opt_ceil_log2_pair(d, (p * 2), al_wrap((k + 1)))

# Reinterprets a signed 64-bit integer as its unsigned [0, 2^64-1] value for udiv/urem constant folding.
def xa_air_opt_u64_wrap(n):
    if (n < 0):
        return (n + 18446744073709551616)
    else:
        return n

# Wraps an unsigned 64-bit value [0, 2^64-1] back into signed two's-complement 64-bit range.
def xa_air_opt_i64_wrap(n):
    if (n >= 9223372036854775808):
        return (n - 18446744073709551616)
    else:
        return n

# Allocates a fresh suffixed SSA or block name that does not collide with existing keys in valtbl.
def xa_air_opt_fresh_var(pfx, id, valtbl):
    cand = (pfx + number_to_string(id))
    if ((not (valtbl is None)) and (cand in valtbl)):
        return xa_air_opt_fresh_var(pfx, al_wrap((id + 1)), valtbl)
    else:
        return cons(cand, al_wrap((id + 1)))

# Classifies an AIR-L val operand as statically 'k-nil or 'k-non-nil to detect boolean l.select patterns.
def xa_air_opt_val_kind(opnd, def_m):
    if (not pairp(opnd)):
        return None
    else:
        tag = head(opnd)
        if al_eq(tag, sym("imm-nil")):
            return sym("k-nil")
        elif (al_eq(tag, sym("imm-t")) or
            al_eq(tag, sym("imm-sym")) or
            al_eq(tag, sym("imm-i")) or
            al_eq(tag, sym("imm-f")) or
            al_eq(tag, sym("imm-str")) or
            al_eq(tag, sym("imm-data"))):
            return sym("k-non-nil")
        elif al_eq(tag, sym("var")):
            d = def_m.get(nth(1, opnd))
            if (d is None):
                return None
            elif al_eq(head(d), sym("const-nil")):
                return sym("k-nil")
            elif (al_eq(head(d), sym("const-fix")) or
                al_eq(head(d), sym("const-non-nil")) or
                al_eq(head(d), sym("fix-word"))):
                return sym("k-non-nil")
            else:
                return None
        else:
            return None

# Matches (l.eq v 7) or (l.ne v 7) (either argument order) representing a runtime nil-tag test.
def xa_air_opt_match_eq7_var(opstr, args):
    if ((al_equal(opstr, "l.eq") or al_equal(opstr, "l.ne")) and
        pairp(args) and
        pairp(tail(args)) and
        (tail(tail(args)) is None)):
        a0 = nth(0, args)
        a1 = nth(1, args)
        if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
            al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
            al_num_eq(xa_air_v_op_arg1(a1), 7)):
            return xa_air_v_op_arg1(a0)
        elif (al_eq(xa_air_v_op_tag(a1), sym("var")) and
            al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
            al_num_eq(xa_air_v_op_arg1(a0), 7)):
            return xa_air_v_op_arg1(a1)
        else:
            return None
    else:
        return None

# Resolves an AIR-L i64 operand to a known integer constant from 'imm-i or the propagated ci64-m map.
def xa_air_opt_l_op_const_i64(opnd, ci64_m):
    if (not pairp(opnd)):
        return None
    else:
        tag = head(opnd)
        if al_eq(tag, sym("imm-i")):
            return cons(True, nth(1, opnd))
        elif al_eq(tag, sym("var")):
            return xa_sb_get(nth(1, opnd), ci64_m)
        else:
            return None

# Constant-folds AIR-L binary i64 arithmetic/bitwise/shift ops (61-bit fast path + full 64-bit bitwise/shift).
def xa_air_opt_l_eval_bin(opstr, a, b):
    if (not (al_truthy(xa_air_l_fixnum_fits(a)) and al_truthy(xa_air_l_fixnum_fits(b)))):
        return xa_air_opt_l_eval_bin64(opstr, a, b)
    elif al_equal(opstr, "l.add"):
        r = (a + b)
        return cons(True, (r if al_truthy(xa_air_l_fixnum_fits(r)) else xa_air_opt_kb_wrap(r)))
    elif al_equal(opstr, "l.sub"):
        r = (a - b)
        return cons(True, (r if al_truthy(xa_air_l_fixnum_fits(r)) else xa_air_opt_kb_wrap(r)))
    elif al_equal(opstr, "l.mul"):
        r = (a * b)
        return cons(True, (r if al_truthy(xa_air_l_fixnum_fits(r)) else xa_air_opt_kb_wrap(r)))
    elif al_equal(opstr, "l.and"):
        return cons(True, (a & b))
    elif al_equal(opstr, "l.or"):
        return cons(True, (a | b))
    elif al_equal(opstr, "l.xor"):
        return cons(True, (a ^ b))
    elif al_equal(opstr, "l.sar"):
        return cons(True, (a >> ((b & 63) & 63)))
    elif al_equal(opstr, "l.shr"):
        if (a >= 0):
            return cons(True, (a >> ((b & 63) & 63)))
        else:
            return xa_air_opt_l_eval_bin64(opstr, a, b)
    elif al_equal(opstr, "l.shl"):
        s = (b & 63)
        if al_num_eq(s, 0):
            return cons(True, a)
        elif al_num_eq(a, 0):
            return cons(True, 0)
        elif (s > 60):
            return xa_air_opt_l_eval_bin64(opstr, a, b)
        else:
            r = (a * xa_air_opt_pow2_val(s, 1))
            if al_truthy(xa_air_l_fixnum_fits(r)):
                return cons(True, r)
            else:
                return xa_air_opt_l_eval_bin64(opstr, a, b)
    else:
        return None

# Constant-folds signed and unsigned AIR-L integer comparisons (l.eq..l.uge) on two integer constants.
def xa_air_opt_l_eval_cmp(opstr, a, b):
    if al_equal(opstr, "l.eq"):
        return cons(True, al_bool(al_num_eq(a, b)))
    elif al_equal(opstr, "l.ne"):
        return cons(True, al_bool((not al_num_eq(a, b))))
    elif al_equal(opstr, "l.lt"):
        return cons(True, al_bool((a < b)))
    elif al_equal(opstr, "l.le"):
        return cons(True, al_bool((a <= b)))
    elif al_equal(opstr, "l.gt"):
        return cons(True, al_bool((a > b)))
    elif al_equal(opstr, "l.ge"):
        return cons(True, al_bool((a >= b)))
    elif al_equal(opstr, "l.ult"):
        return cons(True, xa_air_opt_u64_lt(a, b))
    elif al_equal(opstr, "l.ule"):
        return cons(True, (True if al_num_eq(a, b) else xa_air_opt_u64_lt(a, b)))
    elif al_equal(opstr, "l.ugt"):
        return cons(True, xa_air_opt_u64_lt(b, a))
    elif al_equal(opstr, "l.uge"):
        return cons(True, (True if al_num_eq(a, b) else xa_air_opt_u64_lt(b, a)))
    else:
        return None

# Returns the static boolean truth value for reflexive integer comparisons (x op x).
def xa_air_opt_l_same_cmp_truth(opstr):
    if (al_equal(opstr, "l.eq") or
        al_equal(opstr, "l.le") or
        al_equal(opstr, "l.ge") or
        al_equal(opstr, "l.ule") or
        al_equal(opstr, "l.uge")):
        return cons(True, True)
    elif (al_equal(opstr, "l.ne") or
        al_equal(opstr, "l.lt") or
        al_equal(opstr, "l.gt") or
        al_equal(opstr, "l.ult") or
        al_equal(opstr, "l.ugt")):
        return cons(True, None)
    else:
        return None

# Materializes a folded AIR-L b1 constant as (l.eq 0 0) for true or (l.eq 0 1) for false.
def xa_air_opt_l_b1_fold_inst(dsts, src, attrs, truth_p):
    rhs = (
        [[sym("imm-i"), 0], [sym("imm-i"), 0]]
        if al_truthy(truth_p)
        else [[sym("imm-i"), 0], [sym("imm-i"), 1]]
    )
    return xa_air_mk_inst(dsts, "l.eq", rhs, None, src, attrs)

# Recognizes values that have a fixnum fact or are made by l.fix.word, which masks off the tag bits.
def xa_air_opt_l_val_has_fix_p(opnd, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        vn = xa_air_v_op_arg1(opnd)
        ent = xa_air_v_val_entry(vn, valtbl)
        if (ent is None):
            return None
        elif al_truthy(xa_air_v_has_fact_p(nth(2, ent), "fix")):
            return True
        else:
            op0 = nth(5, ent)
            op = (op0 if stringp(op0) else str(op0))
            return (
                True
                if al_equal(op, "l.fix.word")
                else (
                    xa_air_v_chain_has_fact_loop(vn, "fix", valtbl, blocks, {}, 0)
                    if (al_equal(op, "h.refine") or al_equal(op, "h.check"))
                    else None
                )
            )

# Predicate matching the AIR-L binary i64 arithmetic, bitwise, and shift opcodes handled by strength reduction.
def xa_air_opt_l_bin_op_p(opstr):
    if ((al_len(opstr) < 3) or (not al_num_eq(al_at(opstr, 0), 108))):
        return None
    else:
        c2 = al_at(opstr, 2)
        if al_num_eq(c2, 97):
            return (al_equal(opstr, "l.add") or al_equal(opstr, "l.and"))
        elif al_num_eq(c2, 109):
            return al_equal(opstr, "l.mul")
        elif al_num_eq(c2, 111):
            return al_equal(opstr, "l.or")
        elif al_num_eq(c2, 115):
            return (
                al_equal(opstr, "l.sub") or
                (al_equal(opstr, "l.shl") or (al_equal(opstr, "l.sar") or al_equal(opstr, "l.shr")))
            )
        elif al_num_eq(c2, 120):
            return al_equal(opstr, "l.xor")
        else:
            return None

# Predicate matching the ten signed and unsigned AIR-L integer comparison opcodes.
def xa_air_opt_l_cmp_op_p(opstr):
    if ((al_len(opstr) < 3) or (not al_num_eq(al_at(opstr, 0), 108))):
        return None
    else:
        c2 = al_at(opstr, 2)
        if al_num_eq(c2, 101):
            return al_equal(opstr, "l.eq")
        elif al_num_eq(c2, 103):
            return (al_equal(opstr, "l.gt") or al_equal(opstr, "l.ge"))
        elif al_num_eq(c2, 108):
            return (al_equal(opstr, "l.lt") or al_equal(opstr, "l.le"))
        elif al_num_eq(c2, 110):
            return al_equal(opstr, "l.ne")
        elif al_num_eq(c2, 117):
            return (
                al_equal(opstr, "l.ult") or
                (al_equal(opstr, "l.ule") or (al_equal(opstr, "l.ugt") or al_equal(opstr, "l.uge")))
            )
        else:
            return None

# Identify comparison results that the native backends already materialize as full-width 0 or 1.
def xa_air_opt_l_cmp_result_p(op, valtbl):
    return (
        (
            lambda def_op:
                al_or(xa_air_opt_l_cmp_op_p(def_op), lambda: al_equal(def_op, "l.fcmp"))
        )(str(nth(5, xa_air_v_val_entry(xa_air_v_op_arg1(op), valtbl))))
        if al_eq(xa_air_v_op_tag(op), sym("var"))
        else None
    )

# Bypass an SSA count mask at the shift use. AIR reduces every shift count modulo 64,
# including shifts of narrow integers. Normal DCE handles an otherwise unused mask.
def xa_air_opt_l_unmask_shift_count(op, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return op
    else:
        ent = xa_air_v_val_entry(xa_air_v_op_arg1(op), valtbl)
        if (not al_equal(str(nth(5, ent)), "l.and")):
            return op
        else:
            blk = xa_air_v_blk_at(blocks, nth(3, ent))
            ins = xa_air_v_inst_at(xa_air_blk_insts(blk), nth(4, ent))
            args = xa_air_inst_args(ins)
            a = nth(0, args)
            b = nth(1, args)
            if al_equal(a, [sym("imm-i"), 63]):
                return b
            elif al_equal(b, [sym("imm-i"), 63]):
                return a
            else:
                return op

# Remove a nearby block from the remaining layout, rebuilding only the short prefix scanned.
def xa_air_opt_remove_nearby_block(ord, bid, budget, prefix):
    if ((ord is None) or al_num_eq(budget, 0)):
        return None
    elif al_num_eq(head(ord), bid):
        return cons(True, xa_rev_prepend(prefix, tail(ord)))
    else:
        return xa_air_opt_remove_nearby_block(tail(ord), bid, al_wrap((budget - 1)), cons(head(ord), prefix))

# Recognize a hot single-block loop whose body can fall through to the condition.
# Leave the exit immediately after the condition so the only loop branch is the backedge.
def xa_air_opt_loop_layout_body(head_2, ord, blks, bmap):
    term = xa_air_blk_term(head_2)
    args = xa_air_term_args(term)
    take = nth(1, args)
    if (al_equal(str(xa_air_term_op(term)), "br") and (xa_air_v_op_arg2(take) is None)):
        body_id = bmap.get(xa_air_v_op_arg1(take))
        exit_id = bmap.get(xa_air_v_op_arg1(nth(2, args)))
        rest = (
            None
            if ((body_id is None) or al_num_eq(body_id, 0))
            else xa_air_opt_remove_nearby_block(ord, body_id, 8, None)
        )
        if (pairp(tail(rest)) and al_equal(head(tail(rest)), exit_id)):
            body = xa_air_v_blk_at(blks, body_id)
            attrs = xa_air_blk_attrs(body)
            back = xa_air_blk_term(body)
            if ((xa_air_blk_params(body) is None) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "cold"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "handler"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "loop-header"))) and
                al_equal(str(xa_air_term_op(back)), "jump") and
                al_equal(xa_air_v_op_arg1(head(xa_air_term_args(back))), xa_air_blk_name(head_2))):
                return cons(body_id, tail(rest))
            else:
                return None
        else:
            return None
    else:
        return None

# Rotate native block layout while leaving every CFG edge and its copies in place.
# Record new loop-body alignment in the returned map for the x86-64 emitter.
def xa_air_opt_loop_layout(ord, blks, bmap, acc, align_m):
    if (ord is None):
        return cons(reverse(acc), align_m)
    else:
        bid = head(ord)
        blk = xa_air_v_blk_at(blks, bid)
        attrs = xa_air_blk_attrs(blk)
        rot = (
            xa_air_opt_loop_layout_body(blk, tail(ord), blks, bmap)
            if ((bid > 0) and
                pairp(attrs) and
                al_truthy(xa_air_v_has_attr_p(attrs, "loop-header")) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "cold"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "handler"))))
            else None
        )
        if (rot is None):
            return xa_air_opt_loop_layout(tail(ord), blks, bmap, cons(bid, acc), align_m)
        else:
            m = ({} if (align_m is None) else align_m)
            return xa_air_opt_loop_layout(tail(rot), blks, bmap, cons(bid, cons(head(rot), acc)), map_put(map_put(m, bid, sym("head")), head(rot), sym("body")))

# Checks whether a single fact ("fix" or fixnum-bounded range) proves an i64 value fits in signed 61 bits.
def xa_air_opt_l_fact_fit61_p(f):
    if al_equal(f, "fix"):
        return True
    elif (pairp(f) and al_equal(head(f), "range") and pairp(tail(f)) and pairp(tail(tail(f)))):
        return (xa_air_l_fixnum_fits(nth(2, f)) if al_truthy(xa_air_l_fixnum_fits(nth(1, f))) else None)
    else:
        return None

# Checks whether any fact in a list proves an i64 value fits in signed 61 bits.
def xa_air_opt_l_facts_fit61_p(flist):
    if (flist is None):
        return None
    elif al_truthy(xa_air_opt_l_fact_fit61_p(head(flist))):
        return True
    else:
        return xa_air_opt_l_facts_fit61_p(tail(flist))

# Tests whether an i64 operand is provably signed 61-bit so (l.sar (l.shl x 3) 3) can safely fold to x.
def xa_air_opt_l_op_fit61_p(opnd, fit61_m, valtbl):
    if (not pairp(opnd)):
        return None
    else:
        tag = head(opnd)
        if al_eq(tag, sym("imm-i")):
            return xa_air_l_fixnum_fits(nth(1, opnd))
        elif al_eq(tag, sym("var")):
            vn = nth(1, opnd)
            return (True if (vn in fit61_m) else xa_air_opt_l_facts_fit61_p(xa_air_v_val_facts(vn, valtbl)))
        else:
            return None

# Identifies instructions that may mutate heap memory or trigger GC/calls, invalidating intra-block f64 forwarding.
def xa_air_opt_l_sr_kills_mem_p(ins):
    op = xa_air_inst_op(ins)
    opstr = str(op)
    info = xa_air_op_info(op)
    if (info is None):
        return True
    else:
        eff = xa_air_opt_inst_eff_with_info(ins, info)
        return al_or(
            xa_air_v_any_call_op_p(opstr),
            lambda: (
                al_equal(opstr, "h.mv.call") or
                (
                    al_equal(opstr, "l.alloc.fill") or
                    (
                        al_equal(opstr, "l.store") or
                        (
                            al_equal(opstr, "l.storex") or
                            (
                                al_equal(opstr, "l.store.wb") or
                                (
                                    al_equal(opstr, "l.store.rel") or
                                    (
                                        al_equal(opstr, "l.store.sc") or
                                        (
                                            al_equal(opstr, "l.memcpy") or
                                            (
                                                al_equal(opstr, "l.memset") or
                                                (
                                                    al_equal(opstr, "l.tc.store") or
                                                    (
                                                        al_equal(opstr, "v.store") or
                                                        (
                                                            al_equal(opstr, "l.cas") or
                                                            (
                                                                al_equal(opstr, "l.xchg") or
                                                                (
                                                                    al_equal(opstr, "l.xadd") or
                                                                    (
                                                                        al_equal(opstr, "l.sys") or
                                                                        (
                                                                            al_equal(opstr, "h.arena.enter") or
                                                                            (
                                                                                al_equal(opstr, "h.arena.exit") or
                                                                                (
                                                                                    al_equal(opstr, "h.catch.enter") or
                                                                                    (
                                                                                        al_equal(opstr, "h.catch.exit") or
                                                                                        (al_bool((not al_equal(opstr, "l.alloc"))) and al_bool((not al_num_eq((eff & 130), 0))))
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

# Matches (l.val.bits (l.tag p k)) via def-m and returns tag k so (l.and ... 7) folds to a constant.
def xa_air_opt_l_match_tag_valbits(x_op, def_m):
    if (not al_eq(xa_air_v_op_tag(x_op), sym("var"))):
        return None
    else:
        dx = def_m.get(xa_air_v_op_arg1(x_op))
        if ((not (dx is None)) and
            al_eq(head(dx), sym("val-bits")) and
            al_eq(xa_air_v_op_tag(nth(1, dx)), sym("var"))):
            dv = def_m.get(xa_air_v_op_arg1(nth(1, dx)))
            if ((not (dv is None)) and al_eq(head(dv), sym("tag"))):
                return cons(True, nth(2, dv))
            else:
                return None
        else:
            return None

# Matches chained wrapping i64 l.add/l.sub with constants via def-m, returning (base-op combined-imm) when signed 32-bit.
def xa_air_opt_l_match_add_imm(opstr, a0, a1, ca, cb, def_m):
    if ((al_equal(opstr, "l.add") or al_equal(opstr, "l.sub")) and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        (not (cb is None)) and
        numberp(tail(cb)) and
        (not f64p(tail(cb)))):
        da = def_m.get(xa_air_v_op_arg1(a0))
        if ((not (da is None)) and al_eq(head(da), sym("add-imm"))):
            d1 = nth(2, da)
            k2 = tail(cb)
            comb = ((d1 + k2) if al_equal(opstr, "l.add") else (d1 - k2))
            if ((comb >= -2147483648) and (comb <= 2147483647)):
                return [nth(1, da), comb]
            else:
                return None
        else:
            return None
    elif (al_equal(opstr, "l.add") and
        al_eq(xa_air_v_op_tag(a1), sym("var")) and
        (not (ca is None)) and
        numberp(tail(ca)) and
        (not f64p(tail(ca)))):
        db = def_m.get(xa_air_v_op_arg1(a1))
        if ((not (db is None)) and al_eq(head(db), sym("add-imm"))):
            comb = (nth(2, db) + tail(ca))
            if ((comb >= -2147483648) and (comb <= 2147483647)):
                return [nth(1, db), comb]
            else:
                return None
        else:
            return None
    else:
        return None

# Matches an f64 l.load against a tracked f64 store to a fresh l.alloc (directly or via l.tag) for box forwarding.
def xa_air_opt_l_match_f64_load(args, valtbl, def_m, fstore_m):
    mops = xa_air_v_mem_operands(args)
    mty = nth(0, mops)
    base_op = nth(1, mops)
    off_op = nth(2, mops)
    if (((mty is None) or al_equal(str(mty), "f64")) and
        al_eq(xa_air_v_op_tag(base_op), sym("var")) and
        al_eq(xa_air_v_op_tag(off_op), sym("imm-i"))):
        bname = xa_air_v_op_arg1(base_op)
        loff = xa_air_v_op_arg1(off_op)
        dh = fstore_m.get(bname)
        if ((not (dh is None)) and al_num_eq(loff, head(dh))):
            return tail(dh)
        else:
            dv = def_m.get(bname)
            if ((not (dv is None)) and
                al_eq(head(dv), sym("tag")) and
                al_eq(xa_air_v_op_tag(nth(1, dv)), sym("var"))):
                th = fstore_m.get(xa_air_v_op_arg1(nth(1, dv)))
                if ((not (th is None)) and al_num_eq((loff + nth(2, dv)), head(th))):
                    return tail(th)
                else:
                    return None
            else:
                return None
    else:
        return None

# Tracks a single-entry f64 store to a freshly allocated l.alloc base at a constant offset for load forwarding.
def xa_air_opt_l_update_fstore(args, valtbl, alloc_m):
    if (alloc_m is None):
        return None
    else:
        mops = xa_air_v_mem_operands(args)
        mty = nth(0, mops)
        base_op = nth(1, mops)
        off_op = nth(2, mops)
        val_op = nth(3, mops)
        if (((mty is None) or al_equal(str(mty), "f64")) and
            (not (val_op is None)) and
            al_equal(str(xa_air_v_op_type(val_op, valtbl)), "f64") and
            al_eq(xa_air_v_op_tag(base_op), sym("var")) and
            al_eq(xa_air_v_op_tag(off_op), sym("imm-i")) and
            (xa_air_v_op_arg1(base_op) in alloc_m)):
            return map_put({}, xa_air_v_op_arg1(base_op), cons(xa_air_v_op_arg1(off_op), val_op))
        else:
            return None

# Records a type-safe copy/immediate replacement in subst and propagates tag0, ci64, def, and fit61 metadata.
def xa_air_opt_l_copy_to_op(d0, rep_op, d0ty, valtbl, tag0_m, ci64_m, def_m, fit61_m, subst):
    is_var = al_eq(xa_air_v_op_tag(rep_op), sym("var"))
    same_ty = (al_equal(str(xa_air_v_op_type(rep_op, valtbl)), d0ty) if al_truthy(is_var) else None)
    is_i64_imm = (al_equal(d0ty, "i64") and al_eq(xa_air_v_op_tag(rep_op), sym("imm-i")))
    is_f64_imm = (al_equal(d0ty, "f64") and al_eq(xa_air_v_op_tag(rep_op), sym("imm-f")))
    can_subst = (same_ty if al_truthy(same_ty) else (is_i64_imm if al_truthy(is_i64_imm) else is_f64_imm))
    nsubst = (map_put(subst, d0, rep_op) if al_truthy(can_subst) else subst)
    ntag0 = (
        map_put(tag0_m, d0, True)
        if (al_equal(d0ty, "i64") and al_truthy(xa_air_opt_l_op_tag0_p(rep_op, tag0_m)))
        else tag0_m
    )
    rc = xa_air_opt_l_op_const_i64(rep_op, ci64_m)
    nci64 = (map_put(ci64_m, d0, tail(rc)) if (al_equal(d0ty, "i64") and (not (rc is None))) else ci64_m)
    ndef = (
        (
            lambda d:
                (def_m if (d is None) else map_put(def_m, d0, d))
        )(def_m.get(xa_air_v_op_arg1(rep_op)))
        if al_truthy(is_var)
        else def_m
    )
    nfit = (
        map_put(fit61_m, d0, True)
        if (al_equal(d0ty, "i64") and al_truthy(xa_air_opt_l_op_fit61_p(rep_op, fit61_m, valtbl)))
        else fit61_m
    )
    return [nsubst, ntag0, nci64, ndef, nfit]

# Strength-reduces unsigned l.udiv/l.urem by constant d>1 into shift/mask (pow2) or Granlund-Montgomery
# l.umulh multiply-shift sequences (with a - q*d subtraction for remainder).
def xa_air_opt_l_emit_udivrem_sr(is_rem, dsts, a0, d, facts, src, attrs, valtbl, tmp_id, acc):
    p2k = xa_air_opt_u64_pow2_exp(d)
    if (p2k >= 1):
        nins = (
            xa_air_mk_inst(dsts, "l.and", [a0, [sym("imm-i"), (d - 1)]], facts, src, attrs)
            if al_truthy(is_rem)
            else xa_air_mk_inst(dsts, "l.shr", [a0, [sym("imm-i"), p2k]], facts, src, attrs)
        )
        return cons(cons(nins, acc), tmp_id)
    else:
        lp = xa_air_opt_ceil_log2_pair(d, 2, 1)
        l = head(lp)
        p_l = tail(lp)
        s = al_wrap((l - 1))
        p_s = al_div(p_l, 2)
        w64 = 18446744073709551616
        p64s = (w64 * p_s)
        r2 = (d - (p64s % d))
        nworst = ((w64 - 1) - (w64 % d))
        use_2op = al_bool(((nworst * r2) < p64s))
        qr = (xa_air_opt_fresh_var("_sr_q_", tmp_id, valtbl) if al_truthy(is_rem) else cons(None, tmp_id))
        qv = head(qr)
        id1 = tail(qr)
        q_dsts = ([[qv, "i64"]] if al_truthy(is_rem) else dsts)
        q_facts = (None if al_truthy(is_rem) else facts)
        q_attrs = (None if al_truthy(is_rem) else attrs)
        qres = (
            (
                lambda m2:
                    (
                        lambda tr1:
                            (
                                lambda t1:
                                    (
                                        lambda id2:
                                            (
                                                lambda i1:
                                                    (
                                                        lambda i2:
                                                            cons(cons(i2, cons(i1, acc)), id2)
                                                    )(xa_air_mk_inst(q_dsts, "l.shr", [[sym("var"), t1], [sym("imm-i"), s]], q_facts, src, q_attrs))
                                            )(xa_air_mk_inst([[t1, "i64"]], "l.umulh", [a0, [sym("imm-i"), m2]], None, src, None))
                                    )(tail(tr1))
                            )(head(tr1))
                    )(xa_air_opt_fresh_var("_sr_t_", id1, valtbl))
            )((al_div(p64s, d) + 1))
            if al_truthy(use_2op)
            else (
                lambda m1:
                    (
                        lambda tr1:
                            (
                                lambda t1:
                                    (
                                        lambda tr2:
                                            (
                                                lambda t2:
                                                    (
                                                        lambda tr3:
                                                            (
                                                                lambda t3:
                                                                    (
                                                                        lambda tr4:
                                                                            (
                                                                                lambda t4:
                                                                                    (
                                                                                        lambda id2:
                                                                                            (
                                                                                                lambda i1:
                                                                                                    (
                                                                                                        lambda i2:
                                                                                                            (
                                                                                                                lambda i3:
                                                                                                                    (
                                                                                                                        lambda i4:
                                                                                                                            (
                                                                                                                                lambda i5:
                                                                                                                                    cons(cons(i5, cons(i4, cons(i3, cons(i2, cons(i1, acc))))), id2)
                                                                                                                            )(xa_air_mk_inst(q_dsts, "l.shr", [[sym("var"), t4], [sym("imm-i"), s]], q_facts, src, q_attrs))
                                                                                                                    )(xa_air_mk_inst([[t4, "i64"]], "l.add", [[sym("var"), t1], [sym("var"), t3]], None, src, None))
                                                                                                            )(xa_air_mk_inst([[t3, "i64"]], "l.shr", [[sym("var"), t2], [sym("imm-i"), 1]], None, src, None))
                                                                                                    )(xa_air_mk_inst([[t2, "i64"]], "l.sub", [a0, [sym("var"), t1]], None, src, None))
                                                                                            )(xa_air_mk_inst([[t1, "i64"]], "l.umulh", [a0, [sym("imm-i"), m1]], None, src, None))
                                                                                    )(tail(tr4))
                                                                            )(head(tr4))
                                                                    )(xa_air_opt_fresh_var("_sr_t_", tail(tr3), valtbl))
                                                            )(head(tr3))
                                                    )(xa_air_opt_fresh_var("_sr_t_", tail(tr2), valtbl))
                                            )(head(tr2))
                                    )(xa_air_opt_fresh_var("_sr_t_", tail(tr1), valtbl))
                            )(head(tr1))
                    )(xa_air_opt_fresh_var("_sr_t_", id1, valtbl))
            )((al_div((w64 * (p_l - d)), d) + 1))
        )
        if (not al_truthy(is_rem)):
            return qres
        else:
            qdr = xa_air_opt_fresh_var("_sr_qd_", tail(qres), valtbl)
            qd = head(qdr)
            ir1 = xa_air_mk_inst([[qd, "i64"]], "l.mul", [[sym("var"), qv], [sym("imm-i"), d]], None, src, None)
            ir2 = xa_air_mk_inst(dsts, "l.sub", [a0, [sym("var"), qd]], facts, src, attrs)
            return cons(cons(ir2, cons(ir1, head(qres))), tail(qdr))

# Searches for the minimal shift and magic multiplier (s . m) for signed 64-bit division by constant d.
def xa_air_opt_sdiv_magic_loop(d, anc, p, p2):
    r = (p2 % d)
    e = (d - r)
    if ((p >= 127) or ((e * anc) < p2)):
        return cons(al_wrap((p - 64)), al_div((p2 + e), d))
    else:
        return xa_air_opt_sdiv_magic_loop(d, anc, al_wrap((p + 1)), (p2 * 2))

# Computes Hacker's Delight signed 64-bit division magic parameters for a positive constant divisor.
def xa_air_opt_sdiv_magic(d):
    h = 9223372036854775808
    anc = ((h - 1) - (h % d))
    return xa_air_opt_sdiv_magic_loop(d, anc, 64, 18446744073709551616)

# Truncate-toward-zero signed integer division matching x86-64 idiv semantics for l.sdiv constant folding.
def xa_air_opt_trunc_sdiv(a, d):
    if (a >= 0):
        return al_div(a, d)
    else:
        return (0 - al_div((0 - a), d))

# Truncate-toward-zero signed remainder matching x86-64 idiv semantics for l.srem constant folding.
def xa_air_opt_trunc_srem(a, d):
    if (a >= 0):
        return (a % d)
    else:
        return (0 - ((0 - a) % d))

# Strength-reduces signed l.sdiv/l.srem by constant d>1 into sign-biased shifts (pow2) or l.mulh plus
# sign-correction sequences (with a - q*d subtraction for remainder).
def xa_air_opt_l_emit_sdivrem_sr(is_rem, dsts, a0, d, facts, src, attrs, valtbl, tmp_id, acc):
    p2k = xa_air_opt_u64_pow2_exp(d)
    qr = (xa_air_opt_fresh_var("_sr_sq_", tmp_id, valtbl) if al_truthy(is_rem) else cons(None, tmp_id))
    qv = head(qr)
    id1 = tail(qr)
    q_dsts = ([[qv, "i64"]] if al_truthy(is_rem) else dsts)
    q_facts = (None if al_truthy(is_rem) else facts)
    q_attrs = (None if al_truthy(is_rem) else attrs)
    if (p2k >= 1):
        qres = (
            (
                lambda tr1:
                    (
                        lambda t1:
                            (
                                lambda tr2:
                                    (
                                        lambda t2:
                                            (
                                                lambda id2:
                                                    (
                                                        lambda i1:
                                                            (
                                                                lambda i2:
                                                                    (
                                                                        lambda i3:
                                                                            cons(cons(i3, cons(i2, cons(i1, acc))), id2)
                                                                    )(xa_air_mk_inst(q_dsts, "l.sar", [[sym("var"), t2], [sym("imm-i"), 1]], q_facts, src, q_attrs))
                                                            )(xa_air_mk_inst([[t2, "i64"]], "l.add", [a0, [sym("var"), t1]], None, src, None))
                                                    )(xa_air_mk_inst([[t1, "i64"]], "l.shr", [a0, [sym("imm-i"), 63]], None, src, None))
                                            )(tail(tr2))
                                    )(head(tr2))
                            )(xa_air_opt_fresh_var("_sr_st_", tail(tr1), valtbl))
                    )(head(tr1))
            )(xa_air_opt_fresh_var("_sr_st_", id1, valtbl))
            if al_num_eq(p2k, 1)
            else (
                lambda tr1:
                    (
                        lambda t1:
                            (
                                lambda tr2:
                                    (
                                        lambda t2:
                                            (
                                                lambda tr3:
                                                    (
                                                        lambda t3:
                                                            (
                                                                lambda id2:
                                                                    (
                                                                        lambda i1:
                                                                            (
                                                                                lambda i2:
                                                                                    (
                                                                                        lambda i3:
                                                                                            (
                                                                                                lambda i4:
                                                                                                    cons(cons(i4, cons(i3, cons(i2, cons(i1, acc)))), id2)
                                                                                            )(xa_air_mk_inst(q_dsts, "l.sar", [[sym("var"), t3], [sym("imm-i"), p2k]], q_facts, src, q_attrs))
                                                                                    )(xa_air_mk_inst([[t3, "i64"]], "l.add", [a0, [sym("var"), t2]], None, src, None))
                                                                            )(xa_air_mk_inst(
                                                                                    [[t2, "i64"]],
                                                                                    "l.shr",
                                                                                    [[sym("var"), t1], [sym("imm-i"), al_wrap((64 - p2k))]],
                                                                                    None,
                                                                                    src,
                                                                                    None
                                                                                ))
                                                                    )(xa_air_mk_inst([[t1, "i64"]], "l.sar", [a0, [sym("imm-i"), 63]], None, src, None))
                                                            )(tail(tr3))
                                                    )(head(tr3))
                                            )(xa_air_opt_fresh_var("_sr_st_", tail(tr2), valtbl))
                                    )(head(tr2))
                            )(xa_air_opt_fresh_var("_sr_st_", tail(tr1), valtbl))
                    )(head(tr1))
            )(xa_air_opt_fresh_var("_sr_st_", id1, valtbl))
        )
        if (not al_truthy(is_rem)):
            return qres
        else:
            qdr = xa_air_opt_fresh_var("_sr_sqd_", tail(qres), valtbl)
            qd = head(qdr)
            ir1 = xa_air_mk_inst([[qd, "i64"]], "l.shl", [[sym("var"), qv], [sym("imm-i"), p2k]], None, src, None)
            ir2 = xa_air_mk_inst(dsts, "l.sub", [a0, [sym("var"), qd]], facts, src, attrs)
            return cons(cons(ir2, cons(ir1, head(qres))), tail(qdr))
    else:
        mg = xa_air_opt_sdiv_magic(d)
        s = head(mg)
        ms = xa_air_opt_i64_wrap(tail(mg))
        tr0 = xa_air_opt_fresh_var("_sr_sm_", id1, valtbl)
        t0 = head(tr0)
        id2 = tail(tr0)
        i0 = xa_air_mk_inst([[t0, "i64"]], "l.mulh", [a0, [sym("imm-i"), ms]], None, src, None)
        acc0 = cons(i0, acc)
        fix_pair = (
            (
                lambda tr1:
                    (
                        lambda t1:
                            (
                                lambda ia:
                                    [t1, cons(ia, acc0), tail(tr1)]
                            )(xa_air_mk_inst([[t1, "i64"]], "l.add", [[sym("var"), t0], a0], None, src, None))
                    )(head(tr1))
            )(xa_air_opt_fresh_var("_sr_sm_", id2, valtbl))
            if (ms < 0)
            else [t0, acc0, id2]
        )
        v1 = nth(0, fix_pair)
        acc1 = nth(1, fix_pair)
        id3 = nth(2, fix_pair)
        sh_pair = (
            (
                lambda tr2:
                    (
                        lambda t2:
                            (
                                lambda ish:
                                    [t2, cons(ish, acc1), tail(tr2)]
                            )(xa_air_mk_inst([[t2, "i64"]], "l.sar", [[sym("var"), v1], [sym("imm-i"), s]], None, src, None))
                    )(head(tr2))
            )(xa_air_opt_fresh_var("_sr_sm_", id3, valtbl))
            if (s > 0)
            else [v1, acc1, id3]
        )
        v2 = nth(0, sh_pair)
        acc2 = nth(1, sh_pair)
        id4 = nth(2, sh_pair)
        trs = xa_air_opt_fresh_var("_sr_ss_", id4, valtbl)
        ts = head(trs)
        id5 = tail(trs)
        isgn = xa_air_mk_inst([[ts, "i64"]], "l.shr", [a0, [sym("imm-i"), 63]], None, src, None)
        iq = xa_air_mk_inst(q_dsts, "l.add", [[sym("var"), v2], [sym("var"), ts]], q_facts, src, q_attrs)
        qres = cons(cons(iq, cons(isgn, acc2)), id5)
        if (not al_truthy(is_rem)):
            return qres
        else:
            qdr = xa_air_opt_fresh_var("_sr_sqd_", tail(qres), valtbl)
            qd = head(qdr)
            ir1 = xa_air_mk_inst([[qd, "i64"]], "l.mul", [[sym("var"), qv], [sym("imm-i"), d]], None, src, None)
            ir2 = xa_air_mk_inst(dsts, "l.sub", [a0, [sym("var"), qd]], facts, src, attrs)
            return cons(cons(ir2, cons(ir1, head(qres))), tail(qdr))

# Finds the b1 underlying an i64 zero-extension tested against a bit constant.
def xa_air_opt_l_match_zext_b1(op, a, b, ca, cb, def_m):
    if (al_equal(op, "l.eq") or al_equal(op, "l.ne")):
        rhs_const = (al_bool((not (cb is None))) and al_eq(xa_air_v_op_tag(a), sym("var")))
        lhs_const = (al_bool((not (ca is None))) and al_eq(xa_air_v_op_tag(b), sym("var")))
        d = (def_m.get(xa_air_v_op_arg1(a)) if al_truthy(rhs_const) else (def_m.get(xa_air_v_op_arg1(b)) if al_truthy(lhs_const) else None))
        k = (cb if al_truthy(rhs_const) else ca)
        if (pairp(d) and
            al_eq(head(d), sym("zext-b1")) and
            (not (k is None)) and
            (al_num_eq(tail(k), 0) or al_num_eq(tail(k), 1))):
            return cons(nth(1, d), al_eq(al_equal(op, "l.eq"), al_bool(al_num_eq(tail(k), 1))))
        else:
            return None
    else:
        return None

# Appends an instruction into the lazy-copied block accumulator, materializing the prefix only on first edit.
def xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, new_chg):
    if al_truthy(chg):
        return cons(ins, acc)
    elif al_truthy(new_chg):
        return cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None))
    else:
        return None

# Intra-block AIR-L strength reduction and simplification: constant folding, algebraic identities, tag0/fit61
# tracking, val.bits/fix.word and sar/shl round-trips, add/sub reassociation, f64 box forwarding, and div/rem lowering.
def xa_air_opt_l_sr_insts(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext, tmp_id, acc, chg):
    if (i >= n):
        return [
            (xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts),
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            nth(0, ext),
            tmp_id,
            chg,
            (al_bool((not (nth(1, ext) is None))) and al_bool(("__hcase__" in nth(1, ext))))
        ]
    else:
        orig = al_vec_ref(insts, i)
        ins = (orig if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(orig, subst))
        sub_chg = al_bool((not al_eq(ins, orig)))
        dsts = xa_air_inst_dsts(ins)
        iop = xa_air_inst_op(ins)
        iargs = xa_air_inst_args(ins)
        ifacts = xa_air_inst_facts(ins)
        isrc = xa_air_inst_src(ins)
        iattrs = xa_air_inst_attrs(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
        fit61_m = nth(0, ext)
        alloc_m = nth(1, ext)
        fstore_m = nth(2, ext)
        if (not stringp(d0)):
            return xa_air_opt_l_sr_void_inst(
                insts,
                i,
                n,
                valtbl,
                blocks,
                tag0_m,
                ci64_m,
                cb1_m,
                not_b1_m,
                def_m,
                subst,
                ext,
                tmp_id,
                acc,
                chg,
                iop,
                iargs,
                ifacts,
                isrc,
                iattrs,
                ins,
                sub_chg,
                fit61_m,
                alloc_m,
                fstore_m
            )
        else:
            op = iop
            opstr = (op if stringp(op) else str(op))
            olen = al_len(opstr)
            c0 = (al_at(opstr, 0) if (olen >= 3) else 0)
            c2 = (al_at(opstr, 2) if (olen >= 3) else 0)
            args0 = iargs
            count0 = (
                nth(1, args0)
                if (al_num_eq(c0, 108) and
                    al_num_eq(c2, 115) and
                    (al_equal(opstr, "l.shl") or al_equal(opstr, "l.shr") or al_equal(opstr, "l.sar")))
                else None
            )
            count1 = (None if (count0 is None) else xa_air_opt_l_unmask_shift_count(count0, valtbl, blocks))
            args = (args0 if al_eq(count0, count1) else [head(args0), xa_air_opt_subst_op(count1, subst)])
            facts = ifacts
            attrs = iattrs
            sub_chg_2 = (sub_chg if al_truthy(sub_chg) else al_bool((not al_eq(args, args0))))
            ins_2 = (ins if al_eq(args, args0) else xa_air_mk_inst(dsts, op, args, facts, isrc, attrs))
            fstore1 = (
                None
                if ((not (fstore_m is None)) and al_truthy(xa_air_opt_l_sr_kills_mem_p(ins_2)))
                else fstore_m
            )
            ext1 = (ext if al_eq(fstore1, fstore_m) else [fit61_m, alloc_m, fstore1])
            acc_keep = xa_air_opt_l_sr_acc(insts, i, ins_2, acc, chg, sub_chg_2)
            nchg_keep = (chg if al_truthy(chg) else sub_chg_2)
            if al_num_eq(c0, 104):
                return xa_air_opt_l_sr_high(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, op, opstr, c2, args, facts, isrc, attrs, ins_2, sub_chg_2, fit61_m, alloc_m, fstore1)
            elif (not al_num_eq(c0, 108)):
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
            elif (al_num_eq(c2, 118) and al_equal(opstr, "l.val.bits") and pairp(args)):
                return xa_air_opt_l_sr_val_bits(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, facts, isrc, attrs, ins_2, fit61_m, alloc_m, fstore1)
            elif (al_num_eq(c2, 102) and al_equal(opstr, "l.fix.word") and pairp(args)):
                return xa_air_opt_l_sr_fix_word(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, op, args, facts, isrc, attrs, ins_2, sub_chg_2, fit61_m)
            elif (al_num_eq(c2, 97) and al_equal(opstr, "l.alloc")):
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, [fit61_m, map_put(({} if (alloc_m is None) else alloc_m), d0, True), fstore1], tmp_id, acc_keep, nchg_keep)
            elif (al_num_eq(c2, 116) and
                al_equal(opstr, "l.tag") and
                pairp(args) and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
                ndef = map_put(def_m, d0, [sym("tag"), nth(0, args), xa_air_v_op_arg1(nth(1, args))])
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
            elif (al_num_eq(c2, 108) and
                al_equal(opstr, "l.load") and
                (not (fstore1 is None)) and
                al_equal(str(xa_air_v_dst_type(head(dsts))), "f64") and
                pairp(args)):
                return xa_air_opt_l_sr_f64_load(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, args, ins_2, fit61_m, fstore1)
            elif (al_num_eq(c2, 108) and
                al_equal(opstr, "l.load") and
                al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), "i64")) and
                pairp(tail(tail(args))) and
                al_truthy(xa_air_opt_l_sr_len_load_fit61_p(args, valtbl))):
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, [map_put(fit61_m, d0, True), alloc_m, fstore1], tmp_id, acc_keep, nchg_keep)
            elif (al_num_eq(c2, 108) and al_equal(opstr, "l.loadx") and pairp(args)):
                lxf0 = xa_air_opt_l_fold_loadx_inst(dsts, args, facts, isrc, attrs, ci64_m)
                lxf = (xa_word_l_fold_loadx_add(dsts, args, facts, isrc, attrs, def_m) if (lxf0 is None) else lxf0)
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, (acc_keep if (lxf is None) else xa_air_opt_l_sr_acc(insts, i, lxf, acc, chg, True)), (nchg_keep if al_truthy(nchg_keep) else al_bool((not (lxf is None)))))
            elif (al_num_eq(c2, 117) and
                al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                (al_equal(opstr, "l.udiv") or al_equal(opstr, "l.urem") or al_equal(opstr, "l.umulh")) and
                pairp(args) and
                pairp(tail(args)) and
                al_equal(str(xa_air_v_op_type(nth(0, args), valtbl)), "i64")):
                return xa_air_opt_l_sr_unsigned_divrem(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1)
            elif (al_num_eq(c2, 115) and
                al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                (al_equal(opstr, "l.sdiv") or al_equal(opstr, "l.srem")) and
                pairp(args) and
                pairp(tail(args)) and
                al_equal(str(xa_air_v_op_type(nth(0, args), valtbl)), "i64")):
                return xa_air_opt_l_sr_signed_divrem(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1)
            elif (al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                pairp(args) and
                pairp(tail(args)) and
                al_truthy(xa_air_opt_l_bin_op_p(opstr))):
                return xa_air_opt_l_sr_binop(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, ins_2, fit61_m, alloc_m, fstore1)
            elif ((al_equal(opstr, "l.add.ovf") or al_equal(opstr, "l.sub.ovf") or al_equal(opstr, "l.mul.ovf")) and
                pairp(args) and
                pairp(tail(args))):
                return xa_air_opt_l_sr_overflow(
                    insts,
                    i,
                    n,
                    valtbl,
                    blocks,
                    tag0_m,
                    ci64_m,
                    cb1_m,
                    not_b1_m,
                    def_m,
                    subst,
                    ext1,
                    tmp_id,
                    acc,
                    chg,
                    acc_keep,
                    nchg_keep,
                    opstr,
                    args,
                    d0,
                    dsts,
                    ins_2,
                    fit61_m,
                    alloc_m,
                    fstore1
                )
            elif (pairp(args) and pairp(tail(args)) and al_truthy(xa_air_opt_l_cmp_op_p(opstr))):
                return xa_air_opt_l_sr_compare(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, isrc, attrs, ins_2, fit61_m)
            elif (al_num_eq(c2, 115) and
                al_equal(opstr, "l.select") and
                pairp(args) and
                pairp(tail(args)) and
                pairp(tail(tail(args)))):
                return xa_air_opt_l_sr_select(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, ins_2, fit61_m, alloc_m, fstore1)
            elif (al_num_eq(c2, 122) and
                al_equal(opstr, "l.zext") and
                al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                pairp(args)):
                return xa_air_opt_l_sr_zext(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1)
            elif (al_num_eq(c2, 115) and
                al_equal(opstr, "l.sext") and
                al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                pairp(args)):
                return xa_air_opt_l_sr_sext(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep, d0, args, fit61_m, alloc_m, fstore1)
            elif (al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
                pairp(args) and
                (al_equal(opstr, "l.ctz") or al_equal(opstr, "l.not"))):
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, map_put(def_m, d0, [(sym("ctz") if al_equal(opstr, "l.ctz") else sym("not")), nth(0, args)]), subst, ext1, tmp_id, acc_keep, nchg_keep)
            else:
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)

# Records high-level constant definitions and marks blocks containing h.case.
# local
def xa_air_opt_l_sr_high(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, op, opstr, c2, args, facts, isrc, attrs, ins, sub_chg, fit61_m, alloc_m, fstore1):
    if (al_num_eq(c2, 99) and al_equal(opstr, "h.const") and pairp(args)):
        a0 = nth(0, args)
        atag = xa_air_v_op_tag(a0)
        if (al_eq(atag, sym("imm-i")) and al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0)))):
            nval = xa_air_v_op_arg1(a0)
            nfacts = xa_air_opt_facts_add(facts, "fix")
            fchg = al_bool((not al_equal(nfacts, facts)))
            nins = (xa_air_mk_inst(dsts, op, args, nfacts, isrc, attrs) if al_truthy(fchg) else ins)
            ndef = map_put(def_m, d0, [sym("const-fix"), nval])
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, (sub_chg if al_truthy(sub_chg) else fchg)), (nchg_keep if al_truthy(nchg_keep) else fchg))
        elif al_eq(atag, sym("imm-nil")):
            ndef = map_put(def_m, d0, [sym("const-nil")])
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
        elif (al_eq(atag, sym("imm-t")) or
            al_eq(atag, sym("imm-sym")) or
            al_eq(atag, sym("imm-i")) or
            al_eq(atag, sym("imm-f")) or
            al_eq(atag, sym("imm-str")) or
            al_eq(atag, sym("imm-data"))):
            ndef = map_put(def_m, d0, [sym("const-non-nil")])
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
        else:
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
    elif (al_num_eq(c2, 99) and al_equal(opstr, "h.case")):
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, [fit61_m, map_put(({} if (alloc_m is None) else alloc_m), "__hcase__", True), fstore1], tmp_id, acc_keep, nchg_keep)
    else:
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)

# Folds fixnum and nil bit patterns and records facts for remaining l.val.bits.
# local
def xa_air_opt_l_sr_val_bits(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, facts, isrc, attrs, ins, fit61_m, alloc_m, fstore1):
    a0 = nth(0, args)
    a0_is_var = al_eq(xa_air_v_op_tag(a0), sym("var"))
    d = (def_m.get(xa_air_v_op_arg1(a0)) if al_truthy(a0_is_var) else None)
    if ((not (d is None)) and al_eq(head(d), sym("fix-word"))):
        w_op = nth(1, d)
        has_t0_attr = (nth(2, d) if pairp(tail(tail(d))) else None)
        if (al_truthy(xa_air_opt_l_op_tag0_p(w_op, tag0_m)) or al_truthy(has_t0_attr)):
            cr = xa_air_opt_l_copy_to_op(d0, w_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
            next = [nth(4, cr), alloc_m, fstore1]
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), next, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
        else:
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, map_put(tag0_m, d0, True), ci64_m, cb1_m, not_b1_m, map_put(def_m, d0, [sym("val-bits"), a0]), subst, ext1, tmp_id, acc_keep, nchg_keep)
    elif ((not (d is None)) and
        al_eq(head(d), sym("select-val")) and
        (attrs is None) and
        (not (xa_air_opt_l_fixword_tag0(nth(2, d), def_m, tag0_m) is None)) and
        (not (xa_air_opt_l_fixword_tag0(nth(3, d), def_m, tag0_m) is None))):
        c_op = nth(1, d)
        wa = xa_air_opt_l_fixword_tag0(nth(2, d), def_m, tag0_m)
        wb = xa_air_opt_l_fixword_tag0(nth(3, d), def_m, tag0_m)
        nins = xa_air_mk_inst(dsts, "l.select", [c_op, wa, wb], facts, isrc, None)
        ndef = map_put(def_m, d0, [sym("select-i64"), c_op, wa, wb])
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, map_put(tag0_m, d0, True), ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif ((not (d is None)) and
        al_eq(head(d), sym("select-val")) and
        (attrs is None) and
        al_truthy(xa_air_opt_l_diff_blk_p(nth(2, d), d0, valtbl)) and
        al_truthy(xa_air_opt_l_diff_blk_p(nth(3, d), d0, valtbl))):
        c_op = nth(1, d)
        sa = nth(2, d)
        sb = nth(3, d)
        tr1 = xa_air_opt_fresh_var("_sr_vb_", tmp_id, valtbl)
        t1 = head(tr1)
        tr2 = xa_air_opt_fresh_var("_sr_vb_", tail(tr1), valtbl)
        t2 = head(tr2)
        i1 = xa_air_mk_inst([[t1, "i64"]], "l.val.bits", [sa], None, isrc, None)
        i2 = xa_air_mk_inst([[t2, "i64"]], "l.val.bits", [sb], None, isrc, None)
        i3 = xa_air_mk_inst(dsts, "l.select", [c_op, [sym("var"), t1], [sym("var"), t2]], facts, isrc, None)
        acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
        nacc = cons(i3, cons(i2, cons(i1, acc0)))
        is_fix = al_or(
            xa_air_opt_l_val_has_fix_p(a0, valtbl, blocks),
            lambda: (
                xa_air_opt_l_val_has_fix_p(sb, valtbl, blocks)
                if al_truthy(xa_air_opt_l_val_has_fix_p(sa, valtbl, blocks))
                else None
            )
        )
        ntag0 = (map_put(tag0_m, d0, True) if al_truthy(is_fix) else tag0_m)
        ndef = map_put(map_put(map_put(def_m, t1, [sym("val-bits"), sa]), t2, [sym("val-bits"), sb]), d0, [sym("select-i64"), c_op, [sym("var"), t1], [sym("var"), t2]])
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tail(tr2), nacc, True)
    elif (((not (d is None)) and al_eq(head(d), sym("const-fix"))) or
        (not (xa_air_opt_l_hconst_fix(a0, valtbl, blocks) is None))):
        kv = (
            nth(1, d)
            if ((not (d is None)) and al_eq(head(d), sym("const-fix")))
            else xa_air_opt_l_hconst_fix(a0, valtbl, blocks)
        )
        w = (kv * 8)
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), w], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), w])
        nci64 = map_put(ci64_m, d0, w)
        ntag0 = map_put(tag0_m, d0, True)
        nfit = (map_put(fit61_m, d0, True) if al_truthy(xa_air_l_fixnum_fits(w)) else fit61_m)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif (al_eq(xa_air_v_op_tag(a0), sym("imm-nil")) or
        ((not (d is None)) and al_eq(head(d), sym("const-nil")))):
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), 7], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), 7])
        nci64 = map_put(ci64_m, d0, 7)
        nfit = map_put(fit61_m, d0, True)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif al_truthy(xa_air_opt_l_val_has_fix_p(a0, valtbl, blocks)):
        rk = (
            xa_air_opt_l_range_singleton(xa_air_v_val_facts(xa_air_v_op_arg1(a0), valtbl))
            if al_truthy(a0_is_var)
            else None
        )
        if (not (rk is None)):
            w = (rk * 8)
            nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), w], [sym("imm-i"), 0]], facts, isrc, attrs)
            nsubst = map_put(subst, d0, [sym("imm-i"), w])
            nci64 = map_put(ci64_m, d0, w)
            ntag0 = map_put(tag0_m, d0, True)
            nfit = (map_put(fit61_m, d0, True) if al_truthy(xa_air_l_fixnum_fits(w)) else fit61_m)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
        else:
            ntag0 = map_put(tag0_m, d0, True)
            ndef = map_put(def_m, d0, [sym("val-bits"), a0])
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)
    else:
        ndef = map_put(def_m, d0, [sym("val-bits"), a0])
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)

# Cancels a proven fixnum bit round-trip or records the l.fix.word definition.
# local
def xa_air_opt_l_sr_fix_word(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, op, args, facts, isrc, attrs, ins, sub_chg, fit61_m):
    a0 = nth(0, args)
    a0_is_var = al_eq(xa_air_v_op_tag(a0), sym("var"))
    d = (def_m.get(xa_air_v_op_arg1(a0)) if al_truthy(a0_is_var) else None)
    if ((not (d is None)) and
        al_eq(head(d), sym("val-bits")) and
        al_truthy(xa_air_opt_l_val_has_fix_p(nth(1, d), valtbl, blocks))):
        x_op = nth(1, d)
        cr = xa_air_opt_l_copy_to_op(d0, x_op, "val", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
    elif al_truthy(xa_air_opt_l_op_tag0_p(a0, tag0_m)):
        has_t0 = xa_air_opt_tags_has_p(attrs, "tag0")
        nattrs = (attrs if al_truthy(has_t0) else xa_air_opt_attrs_set(attrs, "tag0", True))
        nins = (ins if al_truthy(has_t0) else xa_air_mk_inst(dsts, op, args, facts, isrc, nattrs))
        ndef = map_put(def_m, d0, [sym("fix-word"), a0, True])
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, (sub_chg if al_truthy(sub_chg) else al_bool((not al_truthy(has_t0))))), (nchg_keep if al_truthy(nchg_keep) else al_bool((not al_truthy(has_t0)))))
    else:
        ndef = map_put(def_m, d0, [sym("fix-word"), a0, xa_air_opt_kd_attr_true_p(attrs, "tag0")])
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, acc_keep, nchg_keep)

# Forwards a tracked f64 box store to a matching load when available.
# local
def xa_air_opt_l_sr_f64_load(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, args, ins, fit61_m, fstore1):
    fwd = xa_air_opt_l_match_f64_load(args, valtbl, def_m, fstore1)
    if (fwd is None):
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
    else:
        cr = xa_air_opt_l_copy_to_op(d0, fwd, "f64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)

# Folds or lowers unsigned division and remainder by supported positive constants.
# local
def xa_air_opt_l_sr_unsigned_divrem(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1):
    a0 = nth(0, args)
    a1 = nth(1, args)
    ca = xa_air_opt_l_op_const_i64(a0, ci64_m)
    cb = xa_air_opt_l_op_const_i64(a1, ci64_m)
    d = (None if (cb is None) else tail(cb))
    d_ok = (
        al_bool((not (d is None))) and
        (
            numberp(d) and
            (al_bool((not f64p(d))) and (al_bool((d > 0)) and al_bool((d < 18446744073709551616))))
        )
    )
    is_rem = al_equal(opstr, "l.urem")
    if al_equal(opstr, "l.umulh"):
        return xa_word_l_sr_umulh_step(
            insts,
            i,
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            acc,
            chg,
            acc_keep,
            nchg_keep,
            d0,
            dsts,
            a0,
            a1,
            ca,
            cb,
            facts,
            isrc,
            attrs,
            fit61_m,
            alloc_m,
            fstore1
        )
    elif (not al_truthy(d_ok)):
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
    elif ((not (ca is None)) and
        numberp(tail(ca)) and
        (not f64p(tail(ca))) and
        (xa_air_opt_u64_wrap(tail(ca)) >= 0) and
        (xa_air_opt_u64_wrap(tail(ca)) < 18446744073709551616)):
        ua = xa_air_opt_u64_wrap(tail(ca))
        urv = ((ua % d) if al_truthy(is_rem) else al_div(ua, d))
        rv = xa_air_opt_i64_wrap(urv)
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), rv])
        nci64 = map_put(ci64_m, d0, rv)
        ntag0 = (map_put(tag0_m, d0, True) if al_num_eq((rv % 8), 0) else tag0_m)
        nfit = (map_put(fit61_m, d0, True) if al_truthy(xa_air_l_fixnum_fits(rv)) else fit61_m)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif al_num_eq(d, 1):
        if al_truthy(is_rem):
            nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), 0], [sym("imm-i"), 0]], facts, isrc, attrs)
            nsubst = map_put(subst, d0, [sym("imm-i"), 0])
            nci64 = map_put(ci64_m, d0, 0)
            ntag0 = map_put(tag0_m, d0, True)
            nfit = map_put(fit61_m, d0, True)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
        else:
            nins = xa_air_mk_inst(dsts, "l.add", [a0, [sym("imm-i"), 0]], facts, isrc, attrs)
            cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), [nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    else:
        acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
        sr = xa_air_opt_l_emit_udivrem_sr(is_rem, dsts, a0, d, facts, isrc, attrs, valtbl, tmp_id, acc0)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tail(sr), head(sr), True)

# Folds or lowers signed division and remainder by supported positive constants.
# local
def xa_air_opt_l_sr_signed_divrem(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1):
    a0 = nth(0, args)
    a1 = nth(1, args)
    ca = xa_air_opt_l_op_const_i64(a0, ci64_m)
    cb = xa_air_opt_l_op_const_i64(a1, ci64_m)
    d = (None if (cb is None) else xa_air_opt_i64_wrap(tail(cb)))
    d_ok = (
        al_bool((not (d is None))) and
        (
            numberp(d) and
            (al_bool((not f64p(d))) and (al_bool((d > 0)) and al_bool((d < 9223372036854775808))))
        )
    )
    is_rem = al_equal(opstr, "l.srem")
    if (not al_truthy(d_ok)):
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
    elif ((not (ca is None)) and numberp(tail(ca)) and (not f64p(tail(ca)))):
        sa = xa_air_opt_i64_wrap(tail(ca))
        rv = (xa_air_opt_trunc_srem(sa, d) if al_truthy(is_rem) else xa_air_opt_trunc_sdiv(sa, d))
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), rv])
        nci64 = map_put(ci64_m, d0, rv)
        ntag0 = (map_put(tag0_m, d0, True) if al_num_eq((rv % 8), 0) else tag0_m)
        nfit = (map_put(fit61_m, d0, True) if al_truthy(xa_air_l_fixnum_fits(rv)) else fit61_m)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif al_num_eq(d, 1):
        if al_truthy(is_rem):
            nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), 0], [sym("imm-i"), 0]], facts, isrc, attrs)
            nsubst = map_put(subst, d0, [sym("imm-i"), 0])
            nci64 = map_put(ci64_m, d0, 0)
            ntag0 = map_put(tag0_m, d0, True)
            nfit = map_put(fit61_m, d0, True)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
        else:
            nins = xa_air_mk_inst(dsts, "l.add", [a0, [sym("imm-i"), 0]], facts, isrc, attrs)
            cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), [nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    else:
        acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
        sr = xa_air_opt_l_emit_sdivrem_sr(is_rem, dsts, a0, d, facts, isrc, attrs, valtbl, tmp_id, acc0)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tail(sr), head(sr), True)

# Tracks tag0, defining operations, and fit61 on binops left unchanged.
# local
def xa_air_opt_l_sr_binop_facts(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep, d0, opstr, fit61_m, alloc_m, fstore1, a0, a1, ca, cb):
    is_t0 = (al_or(
        (
            (al_bool(((tail(cb) & 63) >= 3)) if al_truthy(xa_air_l_fixnum_fits(tail(cb))) else None)
            if (not (cb is None))
            else None
        ),
        lambda: xa_air_opt_l_op_tag0_p(a0, tag0_m)
    ) if al_equal(opstr, "l.shl") else (al_or(
        xa_air_opt_l_op_tag0_p(a0, tag0_m),
        lambda: al_or(
            xa_air_opt_l_op_tag0_p(a1, tag0_m),
            lambda: (
                (al_bool((not (ca is None))) and al_bool(al_num_eq((tail(ca) % 8), 0))) or
                (al_bool((not (cb is None))) and al_bool(al_num_eq((tail(cb) % 8), 0)))
            )
        )
    ) if (al_equal(opstr, "l.mul") or al_equal(opstr, "l.and")) else ((xa_air_opt_l_op_tag0_p(a1, tag0_m) if al_truthy(xa_air_opt_l_op_tag0_p(a0, tag0_m)) else None) if (al_equal(opstr, "l.add") or
        al_equal(opstr, "l.sub") or
        al_equal(opstr, "l.or") or
        al_equal(opstr, "l.xor")) else None)))
    ntag0 = (map_put(tag0_m, d0, True) if al_truthy(is_t0) else tag0_m)
    ndef = ((
        lambda sh:
            (
                map_put(map_put(def_m, d0, [sym("shl"), a0, sh]), "!s3!", True)
                if al_num_eq(sh, 3)
                else map_put(def_m, d0, [sym("shl"), a0, sh])
            )
    )((tail(cb) & 63)) if (al_equal(opstr, "l.shl") and (not (cb is None)) and al_truthy(xa_air_l_fixnum_fits(tail(cb)))) else ((
        lambda as3:
            (
                xa_air_opt_l_sr_record_bit_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl)
                if (as3 is None)
                else map_put(def_m, d0, as3)
            )
    )(xa_air_opt_l_match_and_shl3(a0, a1, ca, cb, def_m, valtbl)) if (al_equal(opstr, "l.and") and ("!s3!" in def_m)) else (map_put(def_m, d0, [sym("add-imm"), a0, tail(cb)]) if (al_equal(opstr, "l.add") and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        (not (cb is None)) and
        numberp(tail(cb)) and
        (not f64p(tail(cb))) and
        al_equal(str(xa_air_v_op_type(a0, valtbl)), "i64")) else (map_put(def_m, d0, [sym("add-imm"), a1, tail(ca)]) if (al_equal(opstr, "l.add") and
        al_eq(xa_air_v_op_tag(a1), sym("var")) and
        (not (ca is None)) and
        numberp(tail(ca)) and
        (not f64p(tail(ca))) and
        al_equal(str(xa_air_v_op_type(a1, valtbl)), "i64")) else (map_put(def_m, d0, [sym("add-imm"), a0, (0 - tail(cb))]) if (al_equal(opstr, "l.sub") and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        (not (cb is None)) and
        numberp(tail(cb)) and
        (not f64p(tail(cb))) and
        al_equal(str(xa_air_v_op_type(a0, valtbl)), "i64")) else xa_air_opt_l_sr_record_bit_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl))))))
    is_f61 = (al_or(
        (
            (al_bool(((tail(cb) & 63) >= 3)) if al_truthy(xa_air_l_fixnum_fits(tail(cb))) else None)
            if (not (cb is None))
            else None
        ),
        lambda: xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl)
    ) if al_equal(opstr, "l.sar") else ((
        (al_bool(((tail(cb) & 63) >= 4)) if al_truthy(xa_air_l_fixnum_fits(tail(cb))) else None)
        if (not (cb is None))
        else None
    ) if al_equal(opstr, "l.shr") else ((
        True
        if ((not (ca is None)) and (tail(ca) >= 0) and (tail(ca) <= 1152921504606846975))
        else (
            True
            if ((not (cb is None)) and (tail(cb) >= 0) and (tail(cb) <= 1152921504606846975))
            else (
                xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl)
                if al_truthy(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl))
                else None
            )
        )
    ) if al_equal(opstr, "l.and") else ((
        xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl)
        if al_truthy(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl))
        else None
    ) if (al_equal(opstr, "l.or") or al_equal(opstr, "l.xor")) else None))))
    nfit = (map_put(fit61_m, d0, True) if al_truthy(is_f61) else fit61_m)
    next = (ext1 if al_eq(nfit, fit61_m) else [nfit, alloc_m, fstore1])
    return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, next, tmp_id, acc_keep, nchg_keep)

# Applies tag and shift rewrites before falling back to binop fact tracking.
# local
def xa_air_opt_l_sr_binop_bits(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, facts, isrc, attrs, ins, fit61_m, alloc_m, fstore1, a0, a1, ca, cb):
    if (al_equal(opstr, "l.and") and
        (((not (cb is None)) and
                al_num_eq(tail(cb), 7) and
                (not (xa_air_opt_l_match_tag_valbits(a0, def_m) is None))) or
            ((not (ca is None)) and
                al_num_eq(tail(ca), 7) and
                (not (xa_air_opt_l_match_tag_valbits(a1, def_m) is None))))):
        tv = (
            xa_air_opt_l_match_tag_valbits(a0, def_m)
            if ((not (cb is None)) and al_num_eq(tail(cb), 7))
            else xa_air_opt_l_match_tag_valbits(a1, def_m)
        )
        rv = tail(tv)
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), rv])
        nci64 = map_put(ci64_m, d0, rv)
        nfit = map_put(fit61_m, d0, True)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif (al_equal(opstr, "l.and") and
        (((not (cb is None)) and
                (tail(cb) >= 0) and
                (tail(cb) <= 7) and
                al_truthy(xa_air_opt_l_op_tag0_p(a0, tag0_m))) or
            ((not (ca is None)) and
                (tail(ca) >= 0) and
                (tail(ca) <= 7) and
                al_truthy(xa_air_opt_l_op_tag0_p(a1, tag0_m))))):
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), 0], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), 0])
        nci64 = map_put(ci64_m, d0, 0)
        ntag0 = map_put(tag0_m, d0, True)
        nfit = map_put(fit61_m, d0, True)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif (al_equal(opstr, "l.sar") and
        (not (cb is None)) and
        al_num_eq(tail(cb), 3) and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        al_truthy((
            lambda da0:
                (
                    (
                        (xa_air_opt_l_op_fit61_p(nth(1, da0), fit61_m, valtbl) if al_num_eq(nth(2, da0), 3) else None)
                        if al_eq(head(da0), sym("shl"))
                        else None
                    )
                    if (not (da0 is None))
                    else None
                )
        )(def_m.get(xa_air_v_op_arg1(a0))))):
        x_op = nth(1, def_m.get(xa_air_v_op_arg1(a0)))
        cr = xa_air_opt_l_copy_to_op(d0, x_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), [nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
    elif (al_equal(opstr, "l.sar") and
        (not (cb is None)) and
        al_num_eq(tail(cb), 3) and
        (not (xa_air_opt_l_match_sar3_add_ext(a0, def_m, valtbl, blocks) is None))):
        mr = xa_air_opt_l_match_sar3_add_ext(a0, def_m, valtbl, blocks)
        nins = xa_air_mk_inst(dsts, "l.add", [head(mr), [sym("imm-i"), tail(mr)]], facts, isrc, attrs)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, map_put(def_m, d0, [sym("add-imm"), head(mr), tail(mr)]), subst, [map_put(fit61_m, d0, True), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif (al_equal(opstr, "l.sar") and
        (not (cb is None)) and
        (tail(cb) >= 1) and
        (tail(cb) <= 63) and
        (attrs is None) and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        al_truthy((
            lambda da0:
                (
                    (
                        (
                            xa_air_opt_l_sar_sel_arm_p(nth(3, da0), d0, def_m, valtbl)
                            if al_truthy(xa_air_opt_l_sar_sel_arm_p(nth(2, da0), d0, def_m, valtbl))
                            else None
                        )
                        if al_eq(head(da0), sym("select-i64"))
                        else None
                    )
                    if pairp(da0)
                    else None
                )
        )(def_m.get(xa_air_v_op_arg1(a0))))):
        da0 = def_m.get(xa_air_v_op_arg1(a0))
        k = tail(cb)
        c_op = nth(1, da0)
        sa = nth(2, da0)
        sb = nth(3, da0)
        tr1 = xa_air_opt_fresh_var("_sr_ss_", tmp_id, valtbl)
        t1 = head(tr1)
        tr2 = xa_air_opt_fresh_var("_sr_ss_", tail(tr1), valtbl)
        t2 = head(tr2)
        i1 = xa_air_mk_inst([[t1, "i64"]], "l.sar", [sa, [sym("imm-i"), k]], None, isrc, None)
        i2 = xa_air_mk_inst([[t2, "i64"]], "l.sar", [sb, [sym("imm-i"), k]], None, isrc, None)
        i3 = xa_air_mk_inst(dsts, "l.select", [c_op, [sym("var"), t1], [sym("var"), t2]], facts, isrc, None)
        acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
        nacc = cons(i3, cons(i2, cons(i1, acc0)))
        nfit = (map_put(map_put(map_put(fit61_m, t1, True), t2, True), d0, True) if (k >= 3) else fit61_m)
        ndef = map_put(def_m, d0, [sym("select-i64"), c_op, [sym("var"), t1], [sym("var"), t2]])
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, [nfit, alloc_m, fstore1], tail(tr2), nacc, True)
    elif (not (xa_air_opt_r2_match_mul_reassoc(opstr, a0, a1, ca, cb, def_m, attrs) is None)):
        return xa_air_opt_r2_emit_mul_reassoc(
            insts,
            i,
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            def_m,
            subst,
            ext1,
            tmp_id,
            acc,
            chg,
            d0,
            dsts,
            facts,
            isrc,
            attrs,
            ins,
            fit61_m,
            alloc_m,
            fstore1,
            xa_air_opt_r2_match_mul_reassoc(opstr, a0, a1, ca, cb, def_m, attrs)
        )
    elif (al_equal(opstr, "l.mul") and
        (((not (cb is None)) and (xa_air_opt_r2_pow2_exp64(tail(cb)) >= 1)) or
            ((not (ca is None)) and (xa_air_opt_r2_pow2_exp64(tail(ca)) >= 1)))):
        right_p = (al_bool((not (cb is None))) and al_bool((xa_air_opt_r2_pow2_exp64(tail(cb)) >= 1)))
        x_op = (a0 if al_truthy(right_p) else a1)
        k = xa_air_opt_r2_pow2_exp64((tail(cb) if al_truthy(right_p) else tail(ca)))
        nins = xa_air_mk_inst(dsts, "l.shl", [x_op, [sym("imm-i"), k]], facts, isrc, attrs)
        is_t0 = (True if (k >= 3) else xa_air_opt_l_op_tag0_p(x_op, tag0_m))
        ntag0 = (map_put(tag0_m, d0, True) if al_truthy(is_t0) else tag0_m)
        ndef = (
            lambda d1:
                (map_put(d1, "!s3!", True) if al_num_eq(k, 3) else d1)
        )(map_put(def_m, d0, [sym("shl"), x_op, k]))
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif (not (xa_air_opt_l_match_mul_k(opstr, a0, a1, ca, cb, def_m, tag0_m) is None)):
        return xa_air_opt_l_sr_mul_k(
            insts,
            i,
            n,
            valtbl,
            blocks,
            tag0_m,
            ci64_m,
            cb1_m,
            not_b1_m,
            xa_air_opt_r2_rec_mul_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl),
            subst,
            ext1,
            tmp_id,
            acc,
            chg,
            d0,
            dsts,
            facts,
            isrc,
            attrs,
            xa_air_opt_l_match_mul_k(opstr, a0, a1, ca, cb, def_m, tag0_m)
        )
    elif (not (xa_air_opt_l_match_bit_reassoc(opstr, a0, a1, ca, cb, def_m, tag0_m) is None)):
        br = xa_air_opt_l_match_bit_reassoc(opstr, a0, a1, ca, cb, def_m, tag0_m)
        bk = head(br)
        bx = nth(1, br)
        bv = nth(2, br)
        if al_eq(bk, sym("const")):
            nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), bv], [sym("imm-i"), 0]], facts, isrc, attrs)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, (map_put(tag0_m, d0, True) if al_num_eq((bv % 8), 0) else tag0_m), map_put(ci64_m, d0, bv), cb1_m, not_b1_m, def_m, map_put(subst, d0, [sym("imm-i"), bv]), [(map_put(fit61_m, d0, True) if al_truthy(xa_air_l_fixnum_fits(bv)) else fit61_m), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
        elif al_eq(bk, sym("copy")):
            cr = xa_air_opt_l_copy_to_op(d0, bx, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), [nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
        else:
            nins = xa_air_mk_inst(dsts, opstr, [bx, [sym("imm-i"), bv]], facts, isrc, attrs)
            ndef = xa_air_opt_l_sr_record_bit_def(
                def_m,
                d0,
                opstr,
                bx,
                [sym("imm-i"), bv],
                None,
                cons(True, bv),
                valtbl
            )
            nt0 = (
                map_put(tag0_m, d0, True)
                if ((al_equal(opstr, "l.shl") and (bv >= 3)) or
                    (al_equal(opstr, "l.and") and al_num_eq((bv % 8), 0)))
                else tag0_m
            )
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nt0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif (not (xa_air_opt_l_match_ctz_bit(opstr, a0, a1, def_m, valtbl) is None)):
        cm = xa_air_opt_l_match_ctz_bit(opstr, a0, a1, def_m, valtbl)
        w_op = tail(cm)
        tr = xa_air_opt_fresh_var("_sr_bt_", tmp_id, valtbl)
        tv = head(tr)
        i1 = xa_air_mk_inst(
            [[tv, "i64"]],
            ("l.add" if al_eq(head(cm), sym("set-low0")) else "l.sub"),
            [w_op, [sym("imm-i"), 1]],
            None,
            isrc,
            None
        )
        i2 = xa_air_mk_inst(dsts, opstr, [w_op, [sym("var"), tv]], facts, isrc, attrs)
        acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tail(tr), cons(i2, cons(i1, acc0)), True)
    else:
        return xa_air_opt_l_sr_binop_facts(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep, d0, opstr, fit61_m, alloc_m, fstore1, a0, a1, ca, cb)

# Folds raw integer binops and applies algebraic identities and reassociation first.
# local
def xa_air_opt_l_sr_binop(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, facts, isrc, attrs, ins, fit61_m, alloc_m, fstore1):
    a0 = nth(0, args)
    a1 = nth(1, args)
    ca = (
        None
        if al_truthy(xa_air_opt_r2_hoisted_op_p(a0))
        else xa_air_opt_l_op_const_i64_x(a0, ci64_m, valtbl, blocks)
    )
    cb = (
        None
        if al_truthy(xa_air_opt_r2_hoisted_op_p(a1))
        else xa_air_opt_l_op_const_i64_x(a1, ci64_m, valtbl, blocks)
    )
    cfold = (
        xa_air_opt_l_eval_bin(opstr, tail(ca), tail(cb))
        if ((not (ca is None)) and (not (cb is None)) and (not al_truthy(xa_air_opt_r2_hoisted_var_p(d0))))
        else None
    )
    add_re = (
        xa_air_opt_l_match_add_imm(opstr, a0, a1, ca, cb, def_m)
        if ((cfold is None) and (al_equal(opstr, "l.add") or al_equal(opstr, "l.sub")))
        else None
    )
    if (not (cfold is None)):
        rv = tail(cfold)
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), rv])
        nci64 = map_put(ci64_m, d0, rv)
        ntag0 = (map_put(tag0_m, d0, True) if al_num_eq((rv % 8), 0) else tag0_m)
        nfit = (map_put(fit61_m, d0, True) if al_truthy(xa_air_l_fixnum_fits(rv)) else fit61_m)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif ((al_equal(opstr, "l.mul") and
            (((not (ca is None)) and al_num_eq(tail(ca), 0)) or
                ((not (cb is None)) and al_num_eq(tail(cb), 0)))) or
        (al_equal(opstr, "l.and") and
            (((not (ca is None)) and al_num_eq(tail(ca), 0)) or
                ((not (cb is None)) and al_num_eq(tail(cb), 0)))) or
        ((al_equal(opstr, "l.sub") or al_equal(opstr, "l.xor")) and
            al_eq(xa_air_v_op_tag(a0), sym("var")) and
            al_eq(xa_air_v_op_tag(a1), sym("var")) and
            al_equal(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)))):
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), 0], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), 0])
        nci64 = map_put(ci64_m, d0, 0)
        ntag0 = map_put(tag0_m, d0, True)
        nfit = map_put(fit61_m, d0, True)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    elif (((al_equal(opstr, "l.add") or
                al_equal(opstr, "l.sub") or
                al_equal(opstr, "l.or") or
                al_equal(opstr, "l.xor")) and
            (not (cb is None)) and
            al_num_eq(tail(cb), 0)) or
        ((al_equal(opstr, "l.shl") or al_equal(opstr, "l.sar") or al_equal(opstr, "l.shr")) and
            (not (cb is None)) and
            al_truthy(xa_air_l_fixnum_fits(tail(cb))) and
            al_num_eq((tail(cb) & 63), 0)) or
        (al_equal(opstr, "l.mul") and (not (cb is None)) and al_num_eq(tail(cb), 1)) or
        (al_equal(opstr, "l.and") and (not (cb is None)) and al_num_eq(tail(cb), -1)) or
        ((al_equal(opstr, "l.and") or al_equal(opstr, "l.or")) and
            al_eq(xa_air_v_op_tag(a0), sym("var")) and
            al_eq(xa_air_v_op_tag(a1), sym("var")) and
            al_equal(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)))):
        cr = xa_air_opt_l_copy_to_op(d0, a0, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), [nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
    elif (((al_equal(opstr, "l.add") or al_equal(opstr, "l.or") or al_equal(opstr, "l.xor")) and
            (not (ca is None)) and
            al_num_eq(tail(ca), 0)) or
        (al_equal(opstr, "l.mul") and (not (ca is None)) and al_num_eq(tail(ca), 1)) or
        (al_equal(opstr, "l.and") and (not (ca is None)) and al_num_eq(tail(ca), -1))):
        cr = xa_air_opt_l_copy_to_op(d0, a1, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), [nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
    elif (not (add_re is None)):
        x_op = nth(0, add_re)
        comb = nth(1, add_re)
        if al_num_eq(comb, 0):
            cr = xa_air_opt_l_copy_to_op(d0, x_op, "i64", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), [nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
        else:
            use_sub = (al_bool((comb < 0)) and al_bool((comb >= -2147483647)))
            nins = (
                xa_air_mk_inst(dsts, "l.sub", [x_op, [sym("imm-i"), (0 - comb)]], facts, isrc, attrs)
                if al_truthy(use_sub)
                else xa_air_mk_inst(dsts, "l.add", [x_op, [sym("imm-i"), comb]], facts, isrc, attrs)
            )
            is_t0 = (al_bool(al_num_eq((comb % 8), 0)) if al_truthy(xa_air_opt_l_op_tag0_p(x_op, tag0_m)) else None)
            ntag0 = (map_put(tag0_m, d0, True) if al_truthy(is_t0) else tag0_m)
            ndef = map_put(def_m, d0, [sym("add-imm"), x_op, comb])
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, ntag0, ci64_m, cb1_m, not_b1_m, ndef, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    else:
        return xa_air_opt_l_sr_binop_bits(insts, i, n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, facts, isrc, attrs, ins, fit61_m, alloc_m, fstore1, a0, a1, ca, cb)

# Folds integer comparisons and tracks direct or negated b1 equivalents.
# local
def xa_air_opt_l_sr_compare(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, opstr, args, isrc, attrs, ins, fit61_m):
    a0 = nth(0, args)
    a1 = nth(1, args)
    ca = xa_air_opt_l_op_const_i64(a0, ci64_m)
    cb = xa_air_opt_l_op_const_i64(a1, ci64_m)
    res = (xa_air_opt_l_same_cmp_truth(opstr) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
        al_eq(xa_air_v_op_tag(a1), sym("var")) and
        al_equal(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))) else (xa_air_opt_l_eval_cmp(opstr, tail(ca), tail(cb)) if ((not (ca is None)) and
        (not (cb is None)) and
        al_truthy(xa_air_l_fixnum_fits(tail(ca))) and
        al_truthy(xa_air_l_fixnum_fits(tail(cb)))) else None))
    if (not (res is None)):
        truth = tail(res)
        nins = xa_air_opt_l_b1_fold_inst(dsts, isrc, attrs, truth)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, map_put(cb1_m, d0, (sym("true") if al_truthy(truth) else sym("false"))), not_b1_m, def_m, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
    else:
        zb = xa_air_opt_l_match_zext_b1(opstr, a0, a1, ca, cb, def_m)
        eq7v = (xa_air_opt_match_eq7_var(opstr, args) if (zb is None) else None)
        vb = (None if (eq7v is None) else def_m.get(eq7v))
        sel_op = (
            def_m.get(xa_air_v_op_arg1(nth(1, vb)))
            if ((not (vb is None)) and
                al_eq(head(vb), sym("val-bits")) and
                al_eq(xa_air_v_op_tag(nth(1, vb)), sym("var")))
            else None
        )
        shl3_r = (
            xa_air_opt_l_sr_cmp_shl3(opstr, a0, a1, ca, cb, attrs, def_m, fit61_m, valtbl, blocks)
            if ((zb is None) and (sel_op is None) and al_num_eq(al_len(opstr), 4) and ("!s3!" in def_m))
            else None
        )
        def_m1 = (head(shl3_r) if pairp(shl3_r) else def_m)
        shl3 = (tail(shl3_r) if pairp(shl3_r) else None)
        as3 = (
            xa_air_opt_l_match_cmp_and_shl3(opstr, a0, a1, ca, cb, def_m)
            if ((zb is None) and (sel_op is None) and (shl3 is None) and ("!s3!" in def_m))
            else None
        )
        if (pairp(zb) and al_truthy(tail(zb))):
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, map_put(subst, d0, head(zb)), ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
        elif pairp(zb):
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, map_put(not_b1_m, d0, head(zb)), def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
        elif ((not (sel_op is None)) and
            (al_eq(head(sel_op), sym("const-nil")) or
                al_eq(head(sel_op), sym("const-non-nil")) or
                al_eq(head(sel_op), sym("const-fix")))):
            is_nil_val = al_eq(head(sel_op), sym("const-nil"))
            truth = al_eq(al_equal(opstr, "l.eq"), is_nil_val)
            nins = xa_air_opt_l_b1_fold_inst(dsts, isrc, attrs, truth)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, map_put(cb1_m, d0, (sym("true") if al_truthy(truth) else sym("false"))), not_b1_m, def_m, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)
        elif ((not (sel_op is None)) and
            al_eq(head(sel_op), sym("select-bool")) and
            al_eq(xa_air_v_op_tag(nth(1, sel_op)), sym("var"))):
            flag_op = nth(1, sel_op)
            t_is_nil = nth(2, sel_op)
            is_eq = al_equal(opstr, "l.eq")
            if al_eq(is_eq, t_is_nil):
                cr = xa_air_opt_l_copy_to_op(d0, flag_op, "b1", valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
            else:
                return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, map_put(not_b1_m, d0, flag_op), def_m, subst, ext1, tmp_id, acc_keep, nchg_keep)
        elif (pairp(shl3) and al_eq(head(shl3), sym("const"))):
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, map_put(cb1_m, d0, (sym("true") if al_truthy(tail(shl3)) else sym("false"))), not_b1_m, def_m1, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, xa_air_opt_l_b1_fold_inst(dsts, isrc, None, tail(shl3)), acc, chg, True), True)
        elif (pairp(shl3) and al_eq(head(shl3), sym("cmp"))):
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m1, subst, ext1, tmp_id, xa_air_opt_l_sr_acc(insts, i, xa_air_mk_inst(dsts, nth(1, shl3), [nth(2, shl3), nth(3, shl3)], None, isrc, None), acc, chg, True), True)
        elif pairp(as3):
            tr = xa_air_opt_fresh_var("_sr_as_", tmp_id, valtbl)
            tv = head(tr)
            i1 = xa_air_mk_inst([[tv, "i64"]], "l.and", [nth(0, as3), [sym("imm-i"), nth(1, as3)]], None, isrc, None)
            i2 = xa_air_mk_inst(dsts, opstr, [[sym("var"), tv], [sym("imm-i"), 0]], None, isrc, None)
            acc1 = xa_air_opt_l_sr_acc(insts, i, i1, acc, chg, True)
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m1, subst, ext1, tail(tr), cons(i2, acc1), True)
        else:
            return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m1, subst, ext1, tmp_id, acc_keep, nchg_keep)

# Eliminates constant selects or records boolean and fit61 facts about their arms.
# local
def xa_air_opt_l_sr_select(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, ins, fit61_m, alloc_m, fstore1):
    c_op = nth(0, args)
    cv = (cb1_m.get(xa_air_v_op_arg1(c_op)) if al_eq(xa_air_v_op_tag(c_op), sym("var")) else None)
    if (not (cv is None)):
        arm = (nth(1, args) if al_eq(cv, sym("true")) else nth(2, args))
        cr = xa_air_opt_l_copy_to_op(d0, arm, str(xa_air_v_dst_type(head(dsts))), valtbl, tag0_m, ci64_m, def_m, fit61_m, subst)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, nth(1, cr), nth(2, cr), cb1_m, not_b1_m, nth(3, cr), nth(0, cr), [nth(4, cr), alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, ins, acc, chg, True), True)
    else:
        dty = str(xa_air_v_dst_type(head(dsts)))
        tk = xa_air_opt_val_kind(nth(1, args), def_m)
        fk = xa_air_opt_val_kind(nth(2, args), def_m)
        ndef = (map_put(def_m, d0, [sym("select-bool"), c_op, al_eq(tk, sym("k-nil"))]) if ((not (tk is None)) and (not (fk is None)) and (not al_eq(tk, fk))) else (map_put(def_m, d0, [sym("select-i64"), c_op, nth(1, args), nth(2, args)]) if al_equal(dty, "i64") else (map_put(def_m, d0, [sym("select-val"), c_op, nth(1, args), nth(2, args)]) if al_equal(dty, "val") else def_m)))
        nfit = (
            map_put(fit61_m, d0, True)
            if (al_equal(dty, "i64") and
                al_truthy(xa_air_opt_l_op_fit61_p(nth(1, args), fit61_m, valtbl)) and
                al_truthy(xa_air_opt_l_op_fit61_p(nth(2, args), fit61_m, valtbl)))
            else fit61_m
        )
        next = (ext1 if al_eq(nfit, fit61_m) else [nfit, alloc_m, fstore1])
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, next, tmp_id, acc_keep, nchg_keep)

# Folds zero-extended b1 constants and tracks the width of narrow extensions.
# local
def xa_air_opt_l_sr_zext(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc, chg, acc_keep, nchg_keep, d0, dsts, args, facts, isrc, attrs, fit61_m, alloc_m, fstore1):
    s_op = (nth(1, args) if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) else head(args))
    cv = (
        cb1_m.get(xa_air_v_op_arg1(s_op))
        if ((not (s_op is None)) and al_eq(xa_air_v_op_tag(s_op), sym("var")))
        else None
    )
    if (cv is None):
        sty = (None if (s_op is None) else str(xa_air_v_op_type(s_op, valtbl)))
        is_small = (al_equal(sty, "b1") or (al_equal(sty, "i8") or (al_equal(sty, "i16") or al_equal(sty, "i32"))))
        nfit = (map_put(fit61_m, d0, True) if al_truthy(is_small) else fit61_m)
        ndef = (
            map_put(def_m, d0, [sym("zext-b1"), s_op])
            if (al_equal(sty, "b1") and al_eq(xa_air_v_op_tag(s_op), sym("var")))
            else def_m
        )
        next = (ext1 if al_eq(nfit, fit61_m) else [nfit, alloc_m, fstore1])
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, ndef, subst, next, tmp_id, acc_keep, nchg_keep)
    else:
        rv = (1 if al_eq(cv, sym("true")) else 0)
        nins = xa_air_mk_inst(dsts, "l.add", [[sym("imm-i"), rv], [sym("imm-i"), 0]], facts, isrc, attrs)
        nsubst = map_put(subst, d0, [sym("imm-i"), rv])
        nci64 = map_put(ci64_m, d0, rv)
        nfit = map_put(fit61_m, d0, True)
        return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, nci64, cb1_m, not_b1_m, def_m, nsubst, [nfit, alloc_m, fstore1], tmp_id, xa_air_opt_l_sr_acc(insts, i, nins, acc, chg, True), True)

# Marks narrow sign extensions as fitting within a signed fixnum.
# local
def xa_air_opt_l_sr_sext(insts: list[Any], i: int, n: int, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, ext1, tmp_id, acc_keep, nchg_keep, d0, args, fit61_m, alloc_m, fstore1):
    s_op = (nth(1, args) if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) else head(args))
    sty = (None if (s_op is None) else str(xa_air_v_op_type(s_op, valtbl)))
    is_small = (al_equal(sty, "i8") or (al_equal(sty, "i16") or al_equal(sty, "i32")))
    nfit = (map_put(fit61_m, d0, True) if al_truthy(is_small) else fit61_m)
    next = (ext1 if al_eq(nfit, fit61_m) else [nfit, alloc_m, fstore1])
    return xa_air_opt_l_sr_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, next, tmp_id, acc_keep, nchg_keep)

# Inverts br targets when branching on a tracked negated b1, then folds constant branches into jumps.
def xa_air_opt_l_sr_term(term, not_b1_m, cb1_m):
    t1 = (
        (
            lambda args:
                (
                    lambda c_op:
                        (
                            (
                                lambda orig_c:
                                    (
                                        term
                                        if (orig_c is None)
                                        else xa_air_mk_term(
                                            "br",
                                            [orig_c, nth(2, args), nth(1, args)],
                                            xa_air_term_src(term),
                                            xa_air_term_attrs(term)
                                        )
                                    )
                            )(not_b1_m.get(xa_air_v_op_arg1(c_op)))
                            if al_eq(xa_air_v_op_tag(c_op), sym("var"))
                            else term
                        )
                )(nth(0, args))
        )(xa_air_term_args(term))
        if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br") and (al_len(not_b1_m) > 0))
        else term
    )
    return xa_air_opt_cfold_term(t1, cb1_m)

# Drives AIR-L strength reduction across blocks in RPO order while keeping alloc/fstore tracking block-local.
def xa_air_opt_l_sr_rpo_loop(rpo, blocks, valtbl, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, fit61_m, subst, tmp_id, blks_m, cfg_chg, has_hcase):
    if (rpo is None):
        return [subst, blks_m, cfg_chg, has_hcase]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        bname = xa_air_blk_name(blk)
        bparams = xa_air_blk_params(blk)
        insts = xa_air_blk_insts(blk)
        orig_term = xa_air_blk_term(blk)
        battrs = xa_air_blk_attrs(blk)
        ir = xa_air_opt_l_sr_insts(insts, 0, al_len(insts), valtbl, blocks, tag0_m, ci64_m, cb1_m, not_b1_m, def_m, subst, [fit61_m, None, None], tmp_id, None, None)
        ir1 = tail(ir)
        nt0 = head(ir1)
        ir2 = tail(ir1)
        nci = head(ir2)
        ir3 = tail(ir2)
        ncb1 = head(ir3)
        ir4 = tail(ir3)
        nnotb1 = head(ir4)
        ir5 = tail(ir4)
        ndef = head(ir5)
        ir6 = tail(ir5)
        nsubst = head(ir6)
        ir7 = tail(ir6)
        nfit = head(ir7)
        ir8 = tail(ir7)
        ntmp = head(ir8)
        ir9 = tail(ir8)
        ichg = head(ir9)
        nhcase = (has_hcase if al_truthy(has_hcase) else head(tail(ir9)))
        term0 = (orig_term if al_num_eq(al_len(nsubst), 0) else xa_air_opt_subst_term(orig_term, nsubst))
        nterm = xa_air_opt_l_sr_term(term0, nnotb1, ncb1)
        tchg = al_bool((not al_eq(nterm, term0)))
        bchg = (ichg if al_truthy(ichg) else al_bool((not al_eq(nterm, orig_term))))
        nblks_m = (
            map_put(blks_m, b, xa_air_mk_blk(b, bname, bparams, nth(0, ir), nterm, battrs))
            if al_truthy(bchg)
            else blks_m
        )
        return xa_air_opt_l_sr_rpo_loop(tail(rpo), blocks, valtbl, nt0, nci, ncb1, nnotb1, ndef, nfit, nsubst, ntmp, nblks_m, (cfg_chg if al_truthy(cfg_chg) else tchg), nhcase)

# Runs AIR-L strength reduction with a precomputed has-hnd flag so RPO avoids re-scanning handler attrs.
# Returns (blocks changed rpo-pair has-hcase).
def xa_air_opt_l_sr_with_rpo_opt(blocks, valtbl, blkidx, has_hnd):
    nb = al_len(blocks)
    if (nb <= 0):
        return [blocks, None, None, None]
    else:
        rpo_pair = (
            cons([0], map_put({}, 0, 0))
            if al_num_eq(nb, 1)
            else xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd)
        )
        rpo = head(rpo_pair)
        rr = xa_air_opt_l_sr_rpo_loop(rpo, blocks, valtbl, {}, {}, {}, {}, {}, {}, {}, 0, {}, None, None)
        subst = nth(0, rr)
        blks_m = nth(1, rr)
        cfg_chg = nth(2, rr)
        has_hcase = nth(3, rr)
        if (al_num_eq(al_len(blks_m), 0) and al_num_eq(al_len(subst), 0)):
            return [blocks, None, rpo_pair, has_hcase]
        else:
            blks0 = (
                blocks
                if al_num_eq(al_len(blks_m), 0)
                else xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None)
            )
            all_vis = al_bool(al_num_eq(xa_air_opt_rn_count(tail(rpo_pair)), nb))
            blks1 = (
                blks0
                if (al_num_eq(al_len(subst), 0) or al_truthy(all_vis))
                else xa_air_opt_apply_subst_blks(blks0, 0, al_len(blks0), subst, None)
            )
            return [blks1, True, (None if al_truthy(cfg_chg) else rpo_pair), has_hcase]

# Runs AIR-L strength reduction over a block vector, merges edited blocks, and applies deferred substitutions.
def xa_air_opt_l_sr_with_rpo(blocks, valtbl, blkidx):
    nb = al_len(blocks)
    return xa_air_opt_l_sr_with_rpo_opt(blocks, valtbl, blkidx, (None if (nb <= 1) else xa_air_opt_has_handler_p(blocks, 0, nb)))

# Runs AIR-L strength reduction and algebraic simplification over raw block arrays, returning `(blocks . changed-p)`.
def xa_air_opt_l_sr_core(blocks, valtbl, blkidx):
    sr = xa_air_opt_l_sr_with_rpo(blocks, valtbl, blkidx)
    return cons(nth(0, sr), nth(1, sr))

# Standalone AIR-L strength-reduction and algebraic-simplification pass on a function.
def xa_air_opt_l_sr(fn):
    sr = xa_air_opt_l_sr_core(xa_air_fn_blocks(fn), xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn))
    if (tail(sr) is None):
        return fn
    else:
        return xa_air_opt_rebuild_fn(fn, head(sr))

# True when some entry block parameter of `ps` has type `"val"`.
# local
def xa_air_pwf_ptw_val_param_p(ps):
    if (ps is None):
        return None
    elif al_equal(str(xa_air_v_param_type(head(ps))), "val"):
        return True
    else:
        return xa_air_pwf_ptw_val_param_p(tail(ps))

# Cheap AIR-H header screen matching `xa-air-ptw-analyze-fn` and `xa-air-ptw-forbid-attr-p` invariants.
# local
def xa_air_pwf_ptw_elig_p(fn):
    nm = xa_air_fn_name(fn)
    nl = al_len(nm)
    at = xa_air_fn_attrs(fn)
    bs = xa_air_fn_blocks(fn)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_air_pwf_ptw_val_param_p(xa_air_blk_params(bs[0]))
                                        if (not ((nl >= 5) and al_truthy(string_eq_at(nm, al_wrap((nl - 5)), "__pwf"))))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_ptw_forbid_attr_p(fn)))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(at, "wproof-calls")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "entry")))
                    else None
                )
                if al_truthy(xa_air_v_has_attr_p(at, "loop-opt"))
                else None
            )
            if (al_len(bs) >= 1)
            else None
        )
        if vecp(bs)
        else None
    )

# Scan AIR-H instructions `i..n-1` for packed-vector FBIP writes and direct call or closure-capture targets.
# local
def xa_air_pwf_ptw_scan_insts(insts, i, n, fb, cs):
    if (i >= n):
        return cons(fb, cs)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_pwf_op(ins)
        args = xa_air_inst_args(ins)
        if al_equal(op, "call.rt"):
            k = xa_air_pwf_rt_kind(xa_air_v_callee_name(args))
            return xa_air_pwf_ptw_scan_insts(insts, al_wrap((i + 1)), n, (
                fb
                if al_truthy(fb)
                else (al_bool((not (k is None))) and al_bool((not al_eq(k, sym("strbuf")))))
            ), cs)
        elif (al_truthy(xa_air_v_call_op_p(op)) or al_equal(op, "h.clo.new")):
            cn = xa_air_v_callee_name(args)
            return xa_air_pwf_ptw_scan_insts(insts, al_wrap((i + 1)), n, fb, (cons(cn, cs) if stringp(cn) else cs))
        else:
            return xa_air_pwf_ptw_scan_insts(insts, al_wrap((i + 1)), n, fb, cs)

# Scan AIR-H blocks `b..nb-1` for packed-vector FBIP writes and direct/tailcall/closure targets.
# local
def xa_air_pwf_ptw_scan_blks(blks, b, nb, fb, cs):
    if (b >= nb):
        return cons(fb, cs)
    else:
        blk = al_vec_ref(blks, b)
        ins = xa_air_blk_insts(blk)
        ir = xa_air_pwf_ptw_scan_insts(ins, 0, xa_air_v_ninsts(ins), fb, cs)
        term = xa_air_blk_term(blk)
        cn = (
            xa_air_v_callee_name(xa_air_term_args(term))
            if ((not (term is None)) and al_truthy(xa_air_v_call_op_p(str(xa_air_term_op(term)))))
            else None
        )
        return xa_air_pwf_ptw_scan_blks(blks, al_wrap((b + 1)), nb, head(ir), (cons(cn, tail(ir)) if stringp(cn) else tail(ir)))

# Record `caller` in the reverse-call adjacency map `rev` for each callee in `cs`.
# local
def xa_air_pwf_ptw_add_rev(cs, caller, rev):
    if (cs is None):
        return rev
    else:
        c = head(cs)
        old = rev.get(c)
        return xa_air_pwf_ptw_add_rev(tail(cs), caller, map_put(rev, c, cons(caller, (None if (old is None) else old))))

# Single-pass AIR-H module scan: builds `(all-names rev-calls fbip-seeds)` in O(insts).
# local
def xa_air_pwf_ptw_scan_all(fns, all_m, rev, seeds):
    if (fns is None):
        return [all_m, rev, seeds]
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        am = map_put(all_m, nm, True)
        if (not al_truthy(xa_air_pwf_ptw_elig_p(fn))):
            return xa_air_pwf_ptw_scan_all(tail(fns), am, rev, seeds)
        else:
            bs = xa_air_fn_blocks(fn)
            sr = xa_air_pwf_ptw_scan_blks(bs, 0, al_len(bs), None, None)
            return xa_air_pwf_ptw_scan_all(tail(fns), am, xa_air_pwf_ptw_add_rev(tail(sr), nm, rev), (cons(nm, seeds) if al_truthy(head(sr)) else seeds))

# Reverse-call BFS from packed-vector FBIP seeds, excluding names whose `<name>__pwf` collides with `all-m` or `flm0`.
# local
def xa_air_pwf_ptw_bfs(wl, rev, all_m, flm0, sel):
    if (wl is None):
        return sel
    else:
        x = head(wl)
        tw = (x + "__pwf")
        if ((x in sel) or (tw in all_m) or (not (xa_sb_get(tw, flm0) is None))):
            return xa_air_pwf_ptw_bfs(tail(wl), rev, all_m, flm0, sel)
        else:
            return xa_air_pwf_ptw_bfs(xa_rev_prepend(rev.get(x), tail(wl)), rev, all_m, flm0, map_put(sel, x, True))

# Partition `fns` into `(ptw-fns . rest-fns)` by membership in `sel`, preserving module order.
# local
def xa_air_pwf_ptw_part(fns, sel, pacc, racc):
    if (fns is None):
        return cons(reverse(pacc), reverse(racc))
    else:
        fn = head(fns)
        if (xa_air_fn_name(fn) in sel):
            return xa_air_pwf_ptw_part(tail(fns), sel, cons(fn, pacc), racc)
        else:
            return xa_air_pwf_ptw_part(tail(fns), sel, pacc, cons(fn, racc))

# True when unique-param list `pu` names a packed-vector base type (or external `!any`).
# local
def xa_air_pwf_pu_pvec_p(pu):
    if (not pairp(pu)):
        return None
    else:
        x = head(pu)
        if (stringp(x) and
            (al_equal(x, "i64-vec") or
                al_equal(x, "f64-vec") or
                al_equal(x, "i32-vec") or
                al_equal(x, "f32-vec") or
                al_equal(x, "u8-vec") or
                al_equal(x, "!any"))):
            return True
        else:
            return xa_air_pwf_pu_pvec_p(tail(pu))

# True when any function in `ks` declares a packed-vector `!`-parameter in `utbl`.
# local
def xa_air_pwf_utbl_ks_p(ks, utbl):
    if (ks is None):
        return None
    else:
        ent = xa_sb_get_val(head(ks), utbl)
        if (pairp(ent) and al_truthy(xa_air_pwf_pu_pvec_p(head(ent)))):
            return True
        else:
            return xa_air_pwf_utbl_ks_p(tail(ks), utbl)

# True when `utbl` declares at least one packed-vector `!`-parameter (fast-skips `!strbuf`/`!vec`/`!map`-only modules).
def xa_air_pwf_utbl_pvec_p(utbl):
    if (not al_truthy(xa_uq_utbl_nonempty_p(utbl))):
        return None
    else:
        return xa_air_pwf_utbl_ks_p((
            xa_sb_get_val(" ?uq_pfns", utbl)
            if al_truthy(xa_sb_has_p(" ?saw_fnmeta", utbl))
            else map_keys(utbl)
        ), utbl)

# Map of newly emitted twin names in `fns` (names absent from `all-m`), plus `nm -> fn` lookup from `pre`.
# local
def xa_air_pwf_ptw_fn_map(fns, acc):
    if (fns is None):
        return acc
    else:
        return xa_air_pwf_ptw_fn_map(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), head(fns)))

# Mark twin `nm` and every callee in `cs` that is also in `twm` as chained twins in `acc`.
# local
def xa_air_pwf_ptw_mark_cs(cs, nm, twm, acc):
    if (cs is None):
        return acc
    else:
        c = head(cs)
        return xa_air_pwf_ptw_mark_cs(tail(cs), nm, twm, (map_put(map_put(acc, nm, True), c, True) if (c in twm) else acc))

# Keep only twins participating in a multi-callee/recursive twin call edge (drops standalone single-fn self-loops).
# local
def xa_air_pwf_ptw_chained(fns, twm, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        if (not (nm in twm)):
            return xa_air_pwf_ptw_chained(tail(fns), twm, acc)
        else:
            bs = xa_air_fn_blocks(fn)
            sr = xa_air_pwf_ptw_scan_blks(bs, 0, al_len(bs), None, None)
            return xa_air_pwf_ptw_chained(tail(fns), twm, xa_air_pwf_ptw_mark_cs(tail(sr), nm, twm, acc))

# Keep wrapped originals for twins in `keep` (restoring unwrapped `prem` fns for dropped standalone twins) and tag
# kept twins with `("ipa-owner" orig)` for exact backtraces and `-g` symbols. Returns `(marked-fns . new-twins)`.
# local
def xa_air_pwf_ptw_filter_mark(fns, all_m, keep, prem, macc, tacc):
    if (fns is None):
        return cons(reverse(macc), reverse(tacc))
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        if (nm in all_m):
            return xa_air_pwf_ptw_filter_mark(tail(fns), all_m, keep, prem, cons((fn if ((nm + "__pwf") in keep) else prem.get(nm)), macc), tacc)
        elif (not (nm in keep)):
            return xa_air_pwf_ptw_filter_mark(tail(fns), all_m, keep, prem, macc, tacc)
        else:
            at = xa_air_fn_attrs(fn)
            nl = al_len(nm)
            fn1 = (
                xa_air_mk_fn(
                    nm,
                    xa_air_fn_params(fn),
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    xa_air_fn_blocks(fn),
                    xa_air_fn_valtbl(fn),
                    xa_air_fn_valord(fn),
                    xa_air_fn_blkidx(fn),
                    cons(["ipa-owner", al_sub(nm, 0, al_wrap((nl - 5)))], at)
                )
                if ((xa_air_v_get_attr(at, "ipa-owner") is None) and
                    (nl > 5) and
                    al_truthy(string_eq_at(nm, al_wrap((nl - 5)), "__pwf")))
                else fn
            )
            return xa_air_pwf_ptw_filter_mark(tail(fns), all_m, keep, prem, cons(fn1, macc), cons(fn1, tacc))

# Set of newly emitted twin names in `fns` (names absent from `all-m`).
# local
def xa_air_pwf_ptw_twin_set(fns, all_m, acc):
    if (fns is None):
        return acc
    else:
        nm = xa_air_fn_name(head(fns))
        return xa_air_pwf_ptw_twin_set(tail(fns), all_m, (acc if (nm in all_m) else map_put(acc, nm, True)))

# Wrap pre-lowered AIR-L functions `lfns` with `'ptw-l` tags so fused M4b workers run only `xa-air-opt-l-fn-post`.
def xa_air_pwf_ptw_tag(lfns, acc):
    if (lfns is None):
        return reverse(acc)
    else:
        return xa_air_pwf_ptw_tag(tail(lfns), cons(cons(sym("ptw-l"), head(lfns)), acc))

# True for the `__xa_vec_lit` / `__xa_map_lit` heads that make a quoted pair a vector or map literal.
def xa_qs_marker_p(hd):
    return (
        (
            (lambda s: (al_equal(s, "__xa_vec_lit") or al_equal(s, "__xa_map_lit")))(str(hd))
            if (not (hd is None))
            else None
        )
        if symbolp(hd)
        else None
    )

# Route a module with pending W-proof proposals or `-O2` packed-vector `!` signatures through AIR-H lowering and
# `xa-air-m4b-finish-hmod-par` so `xa-air-wproof-certify-fns-opt`, closed-world `mod-local` IPA, and `xa-air-pwf-ptw-par-prep` all run.
def xa_air_m4b_wproof_route(cmod, top_fn, prof, chk):
    sr = xa_air_l_scan_cmod(cmod, top_fn, None)
    sigs = (raise_err(tail(sr)) if al_truthy(xa_air_err_p(sr)) else nth(0, tail(sr)))
    hd = xa_air_m4b_lower_defs_par(nth(1, tail(sr)), sigs, top_fn, xa_air_l_cmod_pure_clo_p(cmod, True))
    hf0 = (
        xa_air_opt_h_known_clo_local(head(hd))
        if (al_truthy(xa_cmod_o2_p(cmod)) and
            (not al_truthy(xa_air_m4b_no_inline_p(cmod, prof))) and
            (not al_truthy(xa_air_wproof_module_proposals_p(cmod))))
        else head(hd)
    )
    hf = xa_air_l_tag_mod_locals(hf0, cmod, top_fn, None)
    return xa_air_m4b_finish_hmod_par(cmod, top_fn, prof, hf, tail(hd), chk)

# Record all `var` names appearing in operand list `ops` into `used-m`.
# local
def xa_air_dbp_mark_ops(ops, used_m):
    if (ops is None):
        return used_m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("var")):
            return xa_air_dbp_mark_ops(tail(ops), map_put(used_m, xa_air_v_op_arg1(op), True))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_dbp_mark_ops(xa_append_fast(nth(2, op), tail(ops)), used_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_dbp_mark_ops(cons(nth(2, op), tail(ops)), used_m)
        else:
            return xa_air_dbp_mark_ops(tail(ops), used_m)

# Collect any block target referenced inside an instruction operand (e.g. `h.catch.enter`) into `inst-tgt-m`.
# local
def xa_air_dbp_inst_tgts_ops(ops, m):
    if (ops is None):
        return m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            return xa_air_dbp_inst_tgts_ops(xa_append_fast(nth(2, op), tail(ops)), map_put(m, str(xa_air_v_op_arg1(op)), True))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_dbp_inst_tgts_ops(cons(nth(2, op), tail(ops)), m)
        else:
            return xa_air_dbp_inst_tgts_ops(tail(ops), m)

# Scan all instructions of `blks` collecting instruction-referenced block names into `m`.
# local
def xa_air_dbp_inst_tgts_blks(blks, b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        m1 = xa_air_dbp_inst_tgts_is(insts, 0, al_len(insts), m)
        return xa_air_dbp_inst_tgts_blks(blks, al_wrap((b + 1)), nb, m1)

# Scan instructions `i..n-1` for instruction-level `blk-ref` targets.
# local
def xa_air_dbp_inst_tgts_is(insts, i: int, n: int, m):
    if (i >= n):
        return m
    else:
        return xa_air_dbp_inst_tgts_is(insts, al_wrap((i + 1)), n, xa_air_dbp_inst_tgts_ops(xa_air_inst_args(al_vec_ref(insts, i)), m))

# Mark every string/symbol name referenced inside relational `facts` (e.g. `len-of`, `len-lin`) as used.
# local
def xa_air_dbp_mark_facts(stk, used_m):
    if (stk is None):
        return used_m
    else:
        x = head(stk)
        r = tail(stk)
        if stringp(x):
            return xa_air_dbp_mark_facts(r, map_put(used_m, x, True))
        elif (symbolp(x) and (not (x is None))):
            return xa_air_dbp_mark_facts(r, map_put(used_m, str(x), True))
        elif pairp(x):
            return xa_air_dbp_mark_facts(cons(head(x), cons(tail(x), r)), used_m)
        else:
            return xa_air_dbp_mark_facts(r, used_m)

# Mark all var names in `insts` args and relational facts.
# local
def xa_air_dbp_mark_insts(insts, i: int, n: int, used_m):
    if (i >= n):
        return used_m
    else:
        ins = al_vec_ref(insts, i)
        __th_1 = used_m
        __th_2 = xa_air_dbp_mark_ops(xa_air_inst_args(ins), __th_1)
        __th_3 = xa_air_dbp_mark_facts(xa_air_inst_facts(ins), __th_2)
        return xa_air_dbp_mark_insts(insts, al_wrap((i + 1)), n, __th_3)

# Mark param facts of `ps` into `used-m`.
# local
def xa_air_dbp_mark_pfacts(ps, used_m):
    if (ps is None):
        return used_m
    else:
        return xa_air_dbp_mark_pfacts(tail(ps), xa_air_dbp_mark_facts(xa_air_v_param_facts(head(ps)), used_m))

# Record non-self-identity uses of `blk-ref` args: passing `(var pn)` to param `pn` of `tbi` is self-only.
# local
def xa_air_dbp_mark_bref(targs, bps, used_m):
    if (targs is None):
        return used_m
    else:
        a = head(targs)
        pn = (xa_air_v_param_name(head(bps)) if pairp(bps) else None)
        self_id = (
            al_bool((not (pn is None))) and
            (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pn))
        )
        return xa_air_dbp_mark_bref(tail(targs), (tail(bps) if pairp(bps) else None), (used_m if al_truthy(self_id) else xa_air_dbp_mark_ops([a], used_m)))

# Record non-self-identity var uses across terminator operands `ops`.
# local
def xa_air_dbp_mark_term(ops, blkidx, blks, used_m):
    if (ops is None):
        return used_m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            tbi = blkidx.get(str(xa_air_v_op_arg1(op)))
            bps = (None if (tbi is None) else xa_air_blk_params(al_vec_ref(blks, tbi)))
            return xa_air_dbp_mark_term(tail(ops), blkidx, blks, xa_air_dbp_mark_bref(nth(2, op), bps, used_m))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_dbp_mark_term(cons(nth(2, op), tail(ops)), blkidx, blks, used_m)
        else:
            return xa_air_dbp_mark_term(tail(ops), blkidx, blks, xa_air_dbp_mark_ops([op], used_m))

# Collect all variables with at least one real (non-self-identity) use across `blks` (including relational facts).
# local
def xa_air_dbp_used_blks(blks, b: int, nb: int, blkidx, used_m):
    if (b >= nb):
        return used_m
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        u0 = xa_air_dbp_mark_pfacts(xa_air_blk_params(blk), used_m)
        u1 = xa_air_dbp_mark_insts(insts, 0, al_len(insts), u0)
        tm = xa_air_blk_term(blk)
        u2 = (u1 if (tm is None) else xa_air_dbp_mark_term(xa_air_term_args(tm), blkidx, blks, u1))
        return xa_air_dbp_used_blks(blks, al_wrap((b + 1)), nb, blkidx, u2)

# Build map `bname -> keep-bool-list` for non-entry, non-handler, non-inst-targeted blocks with >= 1 dead self-only param.
# local
def xa_air_dbp_plan(blks, b: int, nb: int, used_m, inst_tgts, drop_m):
    if (b >= nb):
        return drop_m
    else:
        blk = al_vec_ref(blks, b)
        bn = str(xa_air_blk_name(blk))
        bps = xa_air_blk_params(blk)
        if ((bps is None) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
            (bn in inst_tgts)):
            return xa_air_dbp_plan(blks, al_wrap((b + 1)), nb, used_m, inst_tgts, drop_m)
        else:
            kr = xa_air_dbp_keep_list(bps, used_m, None, None)
            return xa_air_dbp_plan(blks, al_wrap((b + 1)), nb, used_m, inst_tgts, (map_put(drop_m, bn, head(kr)) if al_truthy(tail(kr)) else drop_m))

# Build parallel keep-flags list for `ps` against `used-m`.
# local
def xa_air_dbp_keep_list(ps, used_m, acc, any_drop):
    if (ps is None):
        return cons(reverse(acc), any_drop)
    else:
        k = al_bool((not (used_m.get(xa_air_v_param_name(head(ps))) is None)))
        return xa_air_dbp_keep_list(tail(ps), used_m, cons(k, acc), (any_drop if al_truthy(any_drop) else al_bool((not al_truthy(k)))))

# Filter list `xs` by parallel boolean list `ks`.
# local
def xa_air_dbp_filter(xs, ks, acc):
    if ((xs is None) or (ks is None)):
        return reverse(acc)
    else:
        return xa_air_dbp_filter(tail(xs), tail(ks), (cons(head(xs), acc) if al_truthy(head(ks)) else acc))

# Rewrite one `blk-ref` operand according to `drop-m`, returning `(op1 . chg)`.
# local
def xa_air_dbp_rw_bref(op, drop_m):
    tbn = str(xa_air_v_op_arg1(op))
    ks = drop_m.get(tbn)
    if (ks is None):
        return cons(op, None)
    else:
        return cons([sym("blk-ref"), xa_air_v_op_arg1(op), xa_air_dbp_filter(nth(2, op), ks, None)], True)

# Rewrite `blk-ref`/`sw-arm` edge arg lists according to `drop-m`.
# local
def xa_air_dbp_rw_ops(ops, drop_m, acc, chg):
    if (ops is None):
        return cons(reverse(acc), chg)
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            rr = xa_air_dbp_rw_bref(op, drop_m)
            return xa_air_dbp_rw_ops(tail(ops), drop_m, cons(head(rr), acc), (chg if al_truthy(chg) else tail(rr)))
        elif al_eq(tg, sym("sw-arm")):
            rr = (
                xa_air_dbp_rw_bref(nth(2, op), drop_m)
                if al_eq(xa_air_v_op_tag(nth(2, op)), sym("blk-ref"))
                else cons(nth(2, op), None)
            )
            return xa_air_dbp_rw_ops(tail(ops), drop_m, cons(([sym("sw-arm"), nth(1, op), head(rr)] if al_truthy(tail(rr)) else op), acc), (chg if al_truthy(chg) else tail(rr)))
        else:
            return xa_air_dbp_rw_ops(tail(ops), drop_m, cons(op, acc), chg)

# Drop unused self-only block parameters (like loop-invariant `c_lh0` copied by LICM) to free live registers.
def xa_air_opt_drop_dead_bp_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if (nb <= 1):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        inst_tgts = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
        used_m = xa_air_dbp_used_blks(blks, 0, nb, blkidx, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
        drop_m = xa_air_dbp_plan(blks, 1, nb, used_m, inst_tgts, {})
        if al_num_eq(al_len(drop_m), 0):
            return fn
        else:
            nblks = xa_air_dbp_rw_blks(blks, 0, nb, drop_m, None)
            return xa_air_opt_rebuild_fn(fn, nblks)

# Rebuild all blocks applying `drop-m` to block params and terminator edges.
# local
def xa_air_dbp_rw_blks(blks, b: int, nb: int, drop_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        bn = str(xa_air_blk_name(blk))
        ks = drop_m.get(bn)
        nbp = (
            xa_air_blk_params(blk)
            if (ks is None)
            else xa_air_dbp_filter(xa_air_blk_params(blk), ks, None)
        )
        tm = xa_air_blk_term(blk)
        tr = (
            cons(None, None)
            if (tm is None)
            else xa_air_dbp_rw_ops(xa_air_term_args(tm), drop_m, None, None)
        )
        ntm = (
            xa_air_mk_term(xa_air_term_op(tm), head(tr), xa_air_term_src(tm), xa_air_term_attrs(tm))
            if al_truthy(tail(tr))
            else tm
        )
        return xa_air_dbp_rw_blks(blks, al_wrap((b + 1)), nb, drop_m, cons(
            (
                xa_air_mk_blk(b, xa_air_blk_name(blk), nbp, xa_air_blk_insts(blk), ntm, xa_air_blk_attrs(blk))
                if ((not (ks is None)) or al_truthy(tail(tr)))
                else blk
            ),
            acc
        ))

# Collect incoming edges to target block `hname`: returns list of `(from-bid . arg-at-pos)`.
def xa_air_uiv_in_edges(blks, b: int, nb: int, hname, pos: int, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        targs = (None if (tm is None) else xa_air_term_args(tm))
        return xa_air_uiv_in_edges(blks, al_wrap((b + 1)), nb, hname, pos, xa_air_uiv_in_ops(targs, b, hname, pos, acc))

# Collect incoming edges to target block `hname` from terminator operands `ops`.
# local
def xa_air_uiv_in_ops(ops, b: int, hname, pos: int, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(op)), hname)):
            return xa_air_uiv_in_ops(tail(ops), b, hname, pos, cons(cons(b, nth(pos, nth(2, op))), acc))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_uiv_in_ops(cons(nth(2, op), tail(ops)), b, hname, pos, acc)
        else:
            return xa_air_uiv_in_ops(tail(ops), b, hname, pos, acc)

# True when `vn` is defined inside `blks` with a single `l.val.bits` instruction of a `val (fix)` value,
# or is a constant immediate multiple of 8 (proven fit61).
# local
def xa_air_uiv_fix_bits_p(opnd, valtbl, blks):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(opnd)
        return (
            numberp(k) and
            (
                al_bool((not f64p(k))) and
                (
                    al_bool(al_num_eq((k % 8), 0)) and
                    (al_bool((k >= -4611686018427387904)) and al_bool((k <= 4611686018427387903)))
                )
            )
        )
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(opnd)
        site = xa_air_opt_licm_site(vn, valtbl, blks)
        return (
            (
                (
                    lambda ins:
                        (
                            lambda args:
                                (
                                    (
                                        (
                                            xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(args)), valtbl), "fix")
                                            if al_eq(xa_air_v_op_tag(head(args)), sym("var"))
                                            else None
                                        )
                                        if pairp(args)
                                        else None
                                    )
                                    if al_equal(str(xa_air_inst_op(ins)), "l.val.bits")
                                    else None
                                )
                        )(xa_air_inst_args(ins))
                )(nth(1, site))
                if (not (nth(1, site) is None))
                else None
            )
            if (not (site is None))
            else None
        )
    else:
        return None

# Scan all uses of `iv` and `iv-bits` across `blks` to verify strict unbox eligibility;
# returns `(list (add-var . step-op) sub8-list cmps sars)` or nil.
# local
def xa_air_uiv_check_uses(blks, nb: int, iv, iv_bits, back_var, valtbl):
    return xa_air_uiv_chk_blks(blks, 0, nb, iv, iv_bits, back_var, valtbl, None, None, None, None)

# Walk blocks `b..nb-1` checking all instruction and terminator uses of `iv` and `iv-bits`.
# local
def xa_air_uiv_chk_blks(blks, b: int, nb: int, iv, iv_bits, back_var, valtbl, step_op, sub8_m, cmps, sars):
    if (b >= nb):
        if ((not (step_op is None)) and (pairp(sub8_m) or pairp(sars))):
            return [step_op, sub8_m, cmps, sars]
        else:
            return None
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        ir = xa_air_uiv_chk_insts(insts, 0, al_len(insts), iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, sars)
        if (ir is None):
            return None
        else:
            tm = xa_air_blk_term(blk)
            targs = (None if (tm is None) else xa_air_term_args(tm))
            if al_truthy(xa_air_uiv_ops_mention_p(targs, iv, iv_bits)):
                return None
            else:
                return xa_air_uiv_chk_blks(blks, al_wrap((b + 1)), nb, iv, iv_bits, back_var, valtbl, nth(0, ir), nth(1, ir), nth(2, ir), nth(3, ir))

# True when operand list `ops` references variable `v1` or `v2` (recursing into `blk-ref`/`sw-arm`).
# local
def xa_air_uiv_ops_mention_p(ops, v1, v2):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and
        (al_equal(xa_air_v_op_arg1(head(ops)), v1) or al_equal(xa_air_v_op_arg1(head(ops)), v2))):
        return True
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")):
        return xa_air_uiv_ops_mention_p(xa_append_fast(nth(2, head(ops)), tail(ops)), v1, v2)
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return xa_air_uiv_ops_mention_p(cons(nth(2, head(ops)), tail(ops)), v1, v2)
    else:
        return xa_air_uiv_ops_mention_p(tail(ops), v1, v2)

# Classify every instruction use of `iv` and `iv-bits` in `insts[i..n)`, failing closed on any unknown use.
# local
def xa_air_uiv_chk_insts(insts, i: int, n: int, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, sars):
    if (i >= n):
        return [step_op, sub8_m, cmps, sars]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        has_iv = xa_air_uiv_ops_mention_p(args, iv, "__none__")
        has_b = xa_air_uiv_ops_mention_p(args, iv_bits, "__none__")
        if ((not al_truthy(has_iv)) and (not al_truthy(has_b))):
            return xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, sars)
        elif (al_truthy(has_iv) and
            (not al_truthy(has_b)) and
            al_truthy(one) and
            al_equal(d0, iv_bits) and
            al_equal(op, "l.val.bits")):
            return xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, sars)
        elif al_truthy(has_iv):
            return None
        elif (al_truthy(one) and
            (al_equal(op, "l.gt") or al_equal(op, "l.ge") or al_equal(op, "l.lt") or al_equal(op, "l.le")) and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, args)), iv_bits) and
            al_truthy(xa_air_uiv_fix_bits_p(nth(1, args), valtbl, blks))):
            return xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cons(cons(d0, nth(1, args)), cmps), sars)
        elif (al_truthy(one) and
            ((al_equal(op, "l.sub") and
                    pairp(args) and
                    pairp(tail(args)) and
                    al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, args)), iv_bits) and
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                    al_num_eq(xa_air_v_op_arg1(nth(1, args)), 8)) or
                (al_equal(op, "l.add") and
                    pairp(args) and
                    pairp(tail(args)) and
                    al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, args)), iv_bits) and
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, args)), iv_bits)))):
            return xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, cons(cons(d0, (sym("dbl") if al_equal(op, "l.add") else sym("sub1"))), sub8_m), cmps, sars)
        elif (al_truthy(one) and
            al_equal(op, "l.sar") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, args)), iv_bits) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
            al_num_eq(xa_air_v_op_arg1(nth(1, args)), 3)):
            return xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, step_op, sub8_m, cmps, cons(d0, sars))
        elif (al_truthy(one) and
            (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            (step_op is None) and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, args)), iv_bits) and
            al_truthy(xa_air_uiv_fix_bits_p(nth(1, args), valtbl, blks)) and
            al_truthy((
                lambda bsite:
                    (
                        al_bool((not (bsite is None))) and
                        (
                            al_bool((not (nth(1, bsite) is None))) and
                            (
                                al_equal(str(xa_air_inst_op(nth(1, bsite))), "l.fix.word") and
                                (
                                    pairp(xa_air_inst_args(nth(1, bsite))) and
                                    (
                                        al_eq(xa_air_v_op_tag(head(xa_air_inst_args(nth(1, bsite)))), sym("var")) and
                                        al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(nth(1, bsite)))), d0)
                                    )
                                )
                            )
                        )
                    )
            )(xa_air_opt_licm_site(back_var, valtbl, blks)))):
            return xa_air_uiv_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, back_var, valtbl, blks, cons(d0, nth(1, args)), sub8_m, cmps, sars)
        else:
            return None

# Lookup `vn` in `sub8-m` alist `((name . kind) ...)`, returning `'sub1`/`'dbl` or nil.
# local
def xa_air_uiv_sub8_kind(vn, sub8_m):
    if (sub8_m is None):
        return None
    elif al_equal(head(head(sub8_m)), vn):
        return tail(head(sub8_m))
    else:
        return xa_air_uiv_sub8_kind(vn, tail(sub8_m))

# local
def xa_air_uiv_sub8_names(sub8_m, acc):
    if (sub8_m is None):
        return acc
    else:
        return xa_air_uiv_sub8_names(tail(sub8_m), cons(head(head(sub8_m)), acc))

# Verify that every use of each `sub8` temp in `sub8-m` is strictly `(l.sar sub8 3)` (no other uses).
# local
def xa_air_uiv_check_sub8s(blks, b: int, nb: int, sub8_m, sar_m):
    if (b >= nb):
        return sar_m
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_uiv_chk_sub8_insts(insts, 0, al_len(insts), sub8_m, sar_m)
        if (r is None):
            return None
        else:
            tm = xa_air_blk_term(blk)
            targs = (None if (tm is None) else xa_air_term_args(tm))
            if al_truthy(xa_air_uiv_any_in_ops_p(targs, xa_air_uiv_sub8_names(sub8_m, None))):
                return None
            else:
                return xa_air_uiv_check_sub8s(blks, al_wrap((b + 1)), nb, sub8_m, r)

# True when any variable name in list `vs` appears in operand list `ops`.
# local
def xa_air_uiv_any_in_ops_p(ops, vs):
    if (vs is None):
        return None
    elif al_truthy(xa_air_uiv_ops_mention_p(ops, head(vs), "__none__")):
        return True
    else:
        return xa_air_uiv_any_in_ops_p(ops, tail(vs))

# Verify every use of `sub8-m` variables in `insts[i..n)` is `(l.sar sub8 3)` and record dsts in `sar-m`.
# local
def xa_air_uiv_chk_sub8_insts(insts, i: int, n: int, sub8_m, sar_m):
    if (i >= n):
        return sar_m
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        snames = xa_air_uiv_sub8_names(sub8_m, None)
        if (not al_truthy(xa_air_uiv_any_in_ops_p(args, snames))):
            return xa_air_uiv_chk_sub8_insts(insts, al_wrap((i + 1)), n, sub8_m, sar_m)
        elif (pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(op, "l.sar") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            (not (xa_air_uiv_sub8_kind(xa_air_v_op_arg1(nth(0, args)), sub8_m) is None)) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
            al_num_eq(xa_air_v_op_arg1(nth(1, args)), 3)):
            return xa_air_uiv_chk_sub8_insts(insts, al_wrap((i + 1)), n, sub8_m, map_put(sar_m, xa_air_v_dst_name(head(dsts)), xa_air_uiv_sub8_kind(xa_air_v_op_arg1(nth(0, args)), sub8_m)))
        else:
            return None

# Count total mentions of `vn` across operand list `ops` (recursing into `blk-ref`/`sw-arm`).
# local
def xa_air_uiv_count_ops(ops, vn, acc: int):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(op), vn)):
            return xa_air_uiv_count_ops(tail(ops), vn, al_wrap((acc + 1)))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_uiv_count_ops(xa_append_fast(nth(2, op), tail(ops)), vn, acc)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_uiv_count_ops(cons(nth(2, op), tail(ops)), vn, acc)
        else:
            return xa_air_uiv_count_ops(tail(ops), vn, acc)

# Verify `vn` has zero instruction uses (except optionally `allow-dst`) and exact required terminator count `want-tc`.
# local
def xa_air_uiv_single_use_p(blks, b: int, nb: int, vn, allow_dst, want_tc: int, tc: int):
    if (b >= nb):
        return al_bool(al_num_eq(tc, want_tc))
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        if (not al_truthy(xa_air_uiv_su_insts(insts, 0, al_len(insts), vn, allow_dst))):
            return None
        else:
            tm = xa_air_blk_term(blk)
            add_c = (0 if (tm is None) else xa_air_uiv_count_ops(xa_air_term_args(tm), vn, 0))
            if (al_wrap((tc + add_c)) > want_tc):
                return None
            else:
                return xa_air_uiv_single_use_p(blks, al_wrap((b + 1)), nb, vn, allow_dst, want_tc, al_wrap((tc + add_c)))

# Verify no instruction in `insts[i..n)` uses `vn` except optionally the single instruction defining `allow-dst`.
# local
def xa_air_uiv_su_insts(insts, i: int, n: int, vn, allow_dst):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        if (al_truthy(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), vn, "__none__")) and
            ((allow_dst is None) or (not al_equal(d0, allow_dst)))):
            return None
        else:
            return xa_air_uiv_su_insts(insts, al_wrap((i + 1)), n, vn, allow_dst)

# Extract proven `(lo . hi)` untagged integer range for a `step-src` (`imm`, `pre-val`, `pre-bits`), or nil.
# local
def xa_air_uiv_src_rng(src, valtbl):
    if al_eq(head(src), sym("imm")):
        return cons(tail(src), tail(src))
    elif (al_eq(head(src), sym("pre-val")) and al_eq(xa_air_v_op_tag(tail(src)), sym("var"))):
        return xa_air_opt_kb_param_rng(xa_air_v_val_facts(xa_air_v_op_arg1(tail(src)), valtbl))
    else:
        return None

# True when alist `sub8-m` contains any `'dbl` `(l.add iv-bits iv-bits)` entry.
# local
def xa_air_uiv_has_dbl_p(sub8_m):
    if (sub8_m is None):
        return None
    elif al_eq(tail(head(sub8_m)), sym("dbl")):
        return True
    else:
        return xa_air_uiv_has_dbl_p(tail(sub8_m))

# Prove zero 61-bit wraparound for `iv - 1`, `iv + step`, `iv - step`, and (when `has-dbl`) 64-bit `2 * (iv * 8)` (`|iv| <= 2^59 - 1`).
# local
def xa_air_uiv_nowrap_p(iv_fs, step_src, valtbl, has_dbl):
    ir = xa_air_opt_kb_param_rng(iv_fs)
    sr = xa_air_uiv_src_rng(step_src, valtbl)
    return (
        pairp(ir) and
        (
            pairp(sr) and
            (
                al_bool(((head(ir) - 1) >= -576460752303423488)) and
                (
                    al_bool(((head(ir) + head(sr)) >= -576460752303423488)) and
                    (
                        al_bool(((tail(ir) + tail(sr)) <= 576460752303423487)) and
                        (
                            al_bool(((head(ir) - tail(sr)) >= -576460752303423488)) and
                            (
                                al_bool(((tail(ir) - head(sr)) <= 576460752303423487)) and
                                (
                                    al_bool((not al_truthy(has_dbl))) or
                                    (al_bool((head(ir) >= -576460752303423487)) and al_bool((tail(ir) <= 576460752303423487)))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when `opnd` is loop-invariant wrt loop header `hbid` (defined in `pre-bid` or an immediate, or `l.val.bits` of a
# loop-invariant block param passed unchanged on the back-edge!).
# local
def xa_air_uiv_inv_src(opnd, pre_bid, hbid, blks, valtbl):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        return cons(sym("imm"), al_div(xa_air_v_op_arg1(opnd), 8))
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(opnd)
        site = xa_air_opt_licm_site(vn, valtbl, blks)
        if ((site is None) or (nth(1, site) is None)):
            return None
        else:
            ins = nth(1, site)
            src_op = head(xa_air_inst_args(ins))
            sbid = nth(0, site)
            if (not al_eq(xa_air_v_op_tag(src_op), sym("var"))):
                return None
            elif al_num_eq(sbid, pre_bid):
                return cons(sym("pre-bits"), vn)
            else:
                svn = xa_air_v_op_arg1(src_op)
                hblk = al_vec_ref(blks, hbid)
                hps = xa_air_blk_params(hblk)
                idx = xa_air_uiv_bp_idx(hps, svn, 0)
                if (idx < 0):
                    return None
                else:
                    eds = xa_air_uiv_in_edges(blks, 0, al_len(blks), str(xa_air_blk_name(hblk)), idx, None)
                    if (al_num_eq(xa_list_len(eds), 2) and
                        al_num_eq(head(nth(0, eds)), pre_bid) and
                        al_eq(xa_air_v_op_tag(tail(nth(1, eds))), sym("var")) and
                        al_equal(xa_air_v_op_arg1(tail(nth(1, eds))), svn)):
                        return cons(sym("pre-val"), tail(nth(0, eds)))
                    else:
                        return None
    else:
        return None

# Return 0-based index of parameter `nm` in `ps`, or -1 if absent.
# local
def xa_air_uiv_bp_idx(ps, nm, i: int):
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), nm):
        return i
    else:
        return xa_air_uiv_bp_idx(tail(ps), nm, al_wrap((i + 1)))

# Emit preheader untagging `(val -> bits -> sar 3)` for a loop-invariant `inv-src`, returning `(opnd . insts-rev)`.
# local
def xa_air_uiv_emit_pre(src, pfx, pre_rev):
    if al_eq(head(src), sym("imm")):
        return cons([sym("imm-i"), tail(src)], pre_rev)
    elif al_eq(head(src), sym("pre-bits")):
        un = (pfx + "_u")
        i1 = xa_air_mk_inst(
            [[un, "i64"]],
            "l.sar",
            [[sym("var"), tail(src)], [sym("imm-i"), 3]],
            None,
            None,
            None
        )
        return cons([sym("var"), un], cons(i1, pre_rev))
    else:
        bn = (pfx + "_b")
        un = (pfx + "_u")
        i1 = xa_air_mk_inst([[bn, "i64"]], "l.val.bits", [tail(src)], None, None, None)
        i2 = xa_air_mk_inst([[un, "i64"]], "l.sar", [[sym("var"), bn], [sym("imm-i"), 3]], None, None, None)
        return cons([sym("var"), un], cons(i2, cons(i1, pre_rev)))

# Rewrite instructions of one block for unboxed IV `iv_u`.
# local
def xa_air_uiv_rw_insts(insts, i: int, n: int, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        if (al_truthy(one) and
            (al_equal(d0, iv_bits) or
                al_equal(d0, back_var) or
                (not (xa_air_uiv_sub8_kind(d0, sub8_m) is None)))):
            return xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, acc)
        elif (al_truthy(one) and al_equal(d0, add_var)):
            nins = xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                [[sym("var"), iv_u], step_u],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(nins, acc))
        elif (al_truthy(one) and (not (sar_m.get(d0) is None))):
            sk = sar_m.get(d0)
            nins = (xa_air_mk_inst(
                dsts,
                "l.or",
                [[sym("var"), iv_u], [sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                None
            ) if al_eq(sk, sym("id")) else (xa_air_mk_inst(
                dsts,
                "l.add",
                [[sym("var"), iv_u], [sym("var"), iv_u]],
                None,
                xa_air_inst_src(ins),
                None
            ) if al_eq(sk, sym("dbl")) else xa_air_mk_inst(
                dsts,
                "l.sub",
                [[sym("var"), iv_u], [sym("imm-i"), 1]],
                None,
                xa_air_inst_src(ins),
                None
            )))
            return xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(nins, acc))
        elif (al_truthy(one) and (not (cmp_m.get(d0) is None))):
            nins = xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                [[sym("var"), iv_u], cmp_m.get(d0)],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(nins, acc))
        else:
            return xa_air_uiv_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(ins, acc))

# Replace element at 0-based index `pos` in list `xs` with `v`.
def xa_air_uiv_set_nth(xs, pos: int, v, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(pos, 0):
        return xa_air_uiv_set_nth(tail(xs), -1, v, cons(v, acc))
    else:
        return xa_air_uiv_set_nth(tail(xs), al_wrap((pos - 1)), v, cons(head(xs), acc))

# Rewrite terminator `tm` replacing arg `pos` on edges targeting `hname` with `new-op`.
# local
def xa_air_uiv_rw_term(tm, hname, pos: int, new_op):
    if (tm is None):
        return tm
    else:
        return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_uiv_rw_tops(xa_air_term_args(tm), hname, pos, new_op, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )

# Replace arg `pos` in one `blk-ref` targeting `hname` with `new-op`.
# local
def xa_air_uiv_rw_one_bref(op, hname, pos: int, new_op):
    if (al_eq(xa_air_v_op_tag(op), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(op)), hname)):
        return [sym("blk-ref"), xa_air_v_op_arg1(op), xa_air_uiv_set_nth(nth(2, op), pos, new_op, None)]
    else:
        return op

# Rewrite terminator operand list `ops` updating edges targeting `hname`.
# local
def xa_air_uiv_rw_tops(ops, hname, pos: int, new_op, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            return xa_air_uiv_rw_tops(tail(ops), hname, pos, new_op, cons(xa_air_uiv_rw_one_bref(op, hname, pos, new_op), acc))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_uiv_rw_tops(tail(ops), hname, pos, new_op, cons([sym("sw-arm"), nth(1, op), xa_air_uiv_rw_one_bref(nth(2, op), hname, pos, new_op)], acc))
        else:
            return xa_air_uiv_rw_tops(tail(ops), hname, pos, new_op, cons(op, acc))

# Collect all variable names referenced inside relational facts across `fn` (params + insts).
def xa_air_uiv_fact_refs(fn, blks, b: int, nb: int, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        __th_1 = acc
        __th_2 = xa_air_dbp_mark_pfacts(xa_air_blk_params(blk), __th_1)
        __th_3 = xa_air_uiv_fact_refs_is(insts, 0, al_len(insts), __th_2)
        return xa_air_uiv_fact_refs(fn, blks, al_wrap((b + 1)), nb, __th_3)

# Mark all strings/symbols inside instruction facts of `insts[i..n)` into `acc`.
# local
def xa_air_uiv_fact_refs_is(insts, i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_uiv_fact_refs_is(insts, al_wrap((i + 1)), n, xa_air_dbp_mark_facts(xa_air_inst_facts(al_vec_ref(insts, i)), acc))

# True when none of the variable names in `vs` appear in fact-reference map `fm`.
# local
def xa_air_uiv_no_fact_refs_p(vs, fm):
    if (vs is None):
        return True
    elif (head(vs) in fm):
        return None
    else:
        return xa_air_uiv_no_fact_refs_p(tail(vs), fm)

# Insert bare `(l.sar iv-bits 3)` dsts into `sar-m` mapped to `'id`.
# local
def xa_air_uiv_add_id_sars(sars, m):
    if (sars is None):
        return m
    else:
        return xa_air_uiv_add_id_sars(tail(sars), map_put(m, head(sars), sym("id")))

# Attempt to unbox one tagged-fixnum IV parameter of a single-preheader loop header `hbid` in `fn`.
# local
def xa_air_uiv_try_param(fn, blks, hbid, pre_bid, pos: int, valtbl):
    hblk = al_vec_ref(blks, hbid)
    hname = str(xa_air_blk_name(hblk))
    p = nth(pos, xa_air_blk_params(hblk))
    iv = xa_air_v_param_name(p)
    iv_fs = xa_air_v_param_facts(p)
    eds = xa_air_uiv_in_edges(blks, 0, al_len(blks), hname, pos, None)
    if (not (al_equal(str(xa_air_v_param_type(p)), "val") and
        al_truthy(xa_air_v_has_fact_p(iv_fs, "fix")) and
        (not (("uiv_" + iv) in valtbl)) and
        al_num_eq(xa_list_len(eds), 2) and
        al_num_eq(head(nth(0, eds)), pre_bid) and
        al_eq(xa_air_v_op_tag(tail(nth(1, eds))), sym("var")))):
        return None
    else:
        init_op = tail(nth(0, eds))
        back_bid = head(nth(1, eds))
        back_var = xa_air_v_op_arg1(tail(nth(1, eds)))
        hinsts = xa_air_blk_insts(hblk)
        iv_bits = xa_air_uiv_find_vbits(hinsts, 0, al_len(hinsts), iv)
        if ((iv_bits is None) or
            (not al_truthy(xa_air_uiv_single_use_p(blks, 0, al_len(blks), back_var, None, 1, 0)))):
            return None
        else:
            ur = xa_air_uiv_check_uses(blks, al_len(blks), iv, iv_bits, back_var, valtbl)
            if (ur is None):
                return None
            else:
                add_var = head(nth(0, ur))
                step_op = tail(nth(0, ur))
                sub8_m = nth(1, ur)
                cmps = nth(2, ur)
                sars = nth(3, ur)
                sar_m0 = xa_air_uiv_check_sub8s(blks, 0, al_len(blks), sub8_m, {})
                sar_m = (None if (sar_m0 is None) else xa_air_uiv_add_id_sars(sars, sar_m0))
                step_src = xa_air_uiv_inv_src(step_op, pre_bid, hbid, blks, valtbl)
                lim_r = xa_air_uiv_build_cmps(cmps, pre_bid, hbid, blks, valtbl, None)
                frefs = xa_air_uiv_fact_refs(fn, blks, 0, al_len(blks), xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
                if ((sar_m is None) or
                    (step_src is None) or
                    (lim_r is None) or
                    (not al_truthy(xa_air_uiv_nowrap_p(iv_fs, step_src, valtbl, xa_air_uiv_has_dbl_p(sub8_m)))) or
                    (not al_truthy(xa_air_uiv_no_fact_refs_p(cons(iv, cons(iv_bits, cons(add_var, cons(back_var, xa_air_uiv_sub8_names(sub8_m, None))))), frefs))) or
                    (not al_truthy(xa_air_uiv_fresh_names_p(iv, tail(lim_r), valtbl))) or
                    (not al_truthy(xa_air_uiv_single_use_p(blks, 0, al_len(blks), add_var, back_var, 0, 0)))):
                    return None
                else:
                    return xa_air_uiv_apply(fn, blks, hbid, pre_bid, back_bid, pos, iv, iv_bits, init_op, add_var, step_src, back_var, sub8_m, sar_m, lim_r)

# Verify none of the synthesized `uiv*` temp names already exist in `valtbl`.
# local
def xa_air_uiv_fresh_names_p(iv, lims, valtbl):
    return (
        (
            (
                (
                    xa_air_uiv_fresh_lims_p(iv, lims, 0, valtbl)
                    if (not (("uivs_" + (iv + "_u")) in valtbl))
                    else None
                )
                if (not (("uivs_" + (iv + "_b")) in valtbl))
                else None
            )
            if (not (("uivi_" + (iv + "_u")) in valtbl))
            else None
        )
        if (not (("uivi_" + (iv + "_b")) in valtbl))
        else None
    )

# Verify synthesized limit temp names `uivl_<iv>_<k>_{b,u}` are absent from `valtbl`.
# local
def xa_air_uiv_fresh_lims_p(iv, lims, k: int, valtbl):
    if (lims is None):
        return True
    else:
        pfx = ("uivl_" + (iv + ("_" + str(k))))
        if (((pfx + "_b") in valtbl) or ((pfx + "_u") in valtbl)):
            return None
        else:
            return xa_air_uiv_fresh_lims_p(iv, tail(lims), al_wrap((k + 1)), valtbl)

# Find the single `l.val.bits(iv)` instruction defining `iv-bits` in `insts`.
def xa_air_uiv_find_vbits(insts, i: int, n: int, iv):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            pairp(dsts) and
            (tail(dsts) is None) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(args)), iv)):
            return xa_air_v_dst_name(head(dsts))
        else:
            return xa_air_uiv_find_vbits(insts, al_wrap((i + 1)), n, iv)

# Collect loop-invariant `inv-src` descriptors for every comparison limit in `cmps`.
# local
def xa_air_uiv_build_cmps(cmps, pre_bid, hbid, blks, valtbl, acc):
    if (cmps is None):
        return cons(True, reverse(acc))
    else:
        src = xa_air_uiv_inv_src(tail(head(cmps)), pre_bid, hbid, blks, valtbl)
        if (src is None):
            return None
        else:
            return xa_air_uiv_build_cmps(tail(cmps), pre_bid, hbid, blks, valtbl, cons(cons(head(head(cmps)), src), acc))

# Apply the verified tagged-IV unboxing transformation and run `xa-air-opt-l-fn-pre` to fold offsets.
# local
def xa_air_uiv_apply(fn, blks, hbid, pre_bid, back_bid, pos, iv, iv_bits, init_op, add_var, step_src, back_var, sub8_m, sar_m, lim_r):
    hblk = al_vec_ref(blks, hbid)
    hname = str(xa_air_blk_name(hblk))
    pblk = al_vec_ref(blks, pre_bid)
    pinsts = xa_air_blk_insts(pblk)
    iv_u = ("uiv_" + iv)
    r0 = xa_air_uiv_emit_pre(cons(sym("pre-val"), init_op), ("uivi_" + iv), xa_air_opt_gvn_prefix(pinsts, 0, al_len(pinsts), None))
    init_u = head(r0)
    r1 = xa_air_uiv_emit_pre(step_src, ("uivs_" + iv), tail(r0))
    step_u = head(r1)
    r2 = xa_air_uiv_emit_lims(tail(lim_r), iv, 0, tail(r1), {})
    pre_insts = xa_air_list_to_vec(reverse(head(r2)))
    cmp_m = tail(r2)
    nb = al_len(blks)
    nblks = xa_air_uiv_rw_blks(blks, 0, nb, hbid, pre_bid, back_bid, hname, pos, pre_insts, init_u, iv_u, iv_bits, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, None)
    return xa_air_opt_l_fn_pre(xa_air_opt_rebuild_fn(fn, nblks))

# Emit preheader untagging for each comparison limit with separated `uivl_<iv>_<k>` names.
# local
def xa_air_uiv_emit_lims(lims, iv, k: int, pre_rev, cmp_m):
    if (lims is None):
        return cons(pre_rev, cmp_m)
    else:
        r = xa_air_uiv_emit_pre(tail(head(lims)), ("uivl_" + (iv + ("_" + str(k)))), pre_rev)
        return xa_air_uiv_emit_lims(tail(lims), iv, al_wrap((k + 1)), tail(r), map_put(cmp_m, head(head(lims)), head(r)))

# Rebuild all blocks replacing `iv` with `iv-u` and updating preheader/latch edges.
# local
def xa_air_uiv_rw_blks(blks, b: int, nb: int, hbid, pre_bid, back_bid, hname, pos, pre_insts, init_u, iv_u, iv_bits, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        nbp = (
            xa_air_uiv_set_nth(xa_air_blk_params(blk), pos, [iv_u, "i64", None], None)
            if al_num_eq(b, hbid)
            else xa_air_blk_params(blk)
        )
        nins = (
            pre_insts
            if al_num_eq(b, pre_bid)
            else xa_air_uiv_rw_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), iv_bits, iv_u, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, None)
        )
        tm = xa_air_blk_term(blk)
        ntm = (xa_air_uiv_rw_term(tm, hname, pos, init_u) if al_num_eq(b, pre_bid) else (xa_air_uiv_rw_term(tm, hname, pos, [sym("var"), add_var]) if al_num_eq(b, back_bid) else tm))
        return xa_air_uiv_rw_blks(blks, al_wrap((b + 1)), nb, hbid, pre_bid, back_bid, hname, pos, pre_insts, init_u, iv_u, iv_bits, add_var, step_u, back_var, sub8_m, sar_m, cmp_m, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nbp, nins, ntm, xa_air_blk_attrs(blk)), acc))

# Scan `fn` for eligible non-handler, non-inst-targeted `loop-header` blocks with single preheader (`b - 1`).
def xa_air_opt_unbox_tag_iv_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if (nb < 3):
        return fn
    else:
        return xa_air_uiv_scan_blks(fn, blks, 1, nb, xa_air_fn_valtbl(fn), xa_air_dbp_inst_tgts_blks(blks, 0, nb, {}))

# Walk blocks `b..nb-1` looking for one unboxable tagged-fixnum IV.
# local
def xa_air_uiv_scan_blks(fn, blks, b: int, nb: int, valtbl, inst_tgts):
    if (b >= nb):
        return fn
    else:
        blk = al_vec_ref(blks, b)
        bn = str(xa_air_blk_name(blk))
        pblk = al_vec_ref(blks, al_wrap((b - 1)))
        ptm = xa_air_blk_term(pblk)
        pre_ok = (
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) and
                (
                    al_bool((not (bn in inst_tgts))) and
                    (
                        al_bool((not (ptm is None))) and
                        (
                            al_equal(str(xa_air_term_op(ptm)), "jump") and
                            (
                                pairp(xa_air_term_args(ptm)) and
                                al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(ptm)))), bn)
                            )
                        )
                    )
                )
            )
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))
            else None
        )
        hit = (
            xa_air_uiv_scan_ps(fn, blks, b, al_wrap((b - 1)), 0, xa_list_len(xa_air_blk_params(blk)), valtbl)
            if al_truthy(pre_ok)
            else None
        )
        if (hit is None):
            return xa_air_uiv_scan_blks(fn, blks, al_wrap((b + 1)), nb, valtbl, inst_tgts)
        else:
            return hit

# Try unboxing each parameter `p..np-1` of header `hbid`.
# local
def xa_air_uiv_scan_ps(fn, blks, hbid, pre_bid, p: int, np: int, valtbl):
    if (p >= np):
        return None
    else:
        r = xa_air_uiv_try_param(fn, blks, hbid, pre_bid, p, valtbl)
        if (r is None):
            return xa_air_uiv_scan_ps(fn, blks, hbid, pre_bid, al_wrap((p + 1)), np, valtbl)
        else:
            return r

# Detect strictly length-preserving functions `fn`: every `ret` returns a vector provably sharing entry param 0's length.
# local
def xa_air_ipa_lr_lpres_insts(insts, i: int, n: int, fname, st):
    if (i >= n):
        return st
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        keep = (None if (not al_truthy(one)) else (al_bool((xa_air_v_op_arg1(head(args)) in st)) if ((al_equal(op, "l.copy") or al_equal(op, "h.refine")) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else (al_bool((xa_air_v_op_arg1(nth(1, args)) in st)) if (al_equal(op, "call.rt") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
            al_truthy(xa_air_ipa_lr_set_rt_p(str(xa_air_v_op_arg1(head(args))))) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) else (al_bool((xa_air_v_op_arg1(nth(1, args)) in st)) if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(args))), fname) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) else None))))
        st1 = (map_put(st, d0, True) if al_truthy(keep) else (st if (d0 is None) else (map_del(st, d0) if (d0 in st) else st)))
        return xa_air_ipa_lr_lpres_insts(insts, al_wrap((i + 1)), n, fname, st1)

# local
def xa_air_ipa_lr_lpres_edge(ref, blks, blkidx, st, bmap):
    if (not (pairp(ref) and al_eq(head(ref), sym("blk-ref")))):
        return bmap
    else:
        ti = blkidx.get(nth(1, ref))
        eargs = nth(2, ref)
        if (ti is None):
            return bmap
        else:
            return xa_air_ipa_lr_lpres_merge_bps(ti, xa_air_blk_params(al_vec_ref(blks, ti)), eargs, st, 0, bmap)

# local
def xa_air_ipa_lr_lpres_merge_bps(ti, bps, eargs, st, j: int, bmap):
    if (bps is None):
        return bmap
    else:
        k = (str(ti) + ":" + str(j))
        ok = (
            pairp(eargs) and
            (
                al_eq(xa_air_v_op_tag(head(eargs)), sym("var")) and
                al_bool((xa_air_v_op_arg1(head(eargs)) in st))
            )
        )
        cur = bmap.get(k)
        nv = (sym("bad") if al_eq(cur, sym("bad")) else (sym("ok") if al_truthy(ok) else sym("bad")))
        return xa_air_ipa_lr_lpres_merge_bps(ti, tail(bps), (tail(eargs) if pairp(eargs) else None), st, al_wrap((j + 1)), map_put(bmap, k, nv))

# local
def xa_air_ipa_lr_lpres_load_bps(ti, bps, j: int, bmap, st):
    if (bps is None):
        return st
    else:
        pn = xa_air_v_param_name(head(bps))
        v = bmap.get((str(ti) + ":" + str(j)))
        st1 = (map_put(st, pn, True) if al_eq(v, sym("ok")) else (map_del(st, pn) if (pn in st) else st))
        return xa_air_ipa_lr_lpres_load_bps(ti, tail(bps), al_wrap((j + 1)), bmap, st1)

# local
def xa_air_ipa_lr_lpres_pass(rpo, idom, blks, blkidx, fname, p0nm, bmap, ex_m, ok_p, ret_seen):
    if ((rpo is None) or (not al_truthy(ok_p))):
        return [ok_p, bmap, ret_seen]
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")):
            return [None, bmap, None]
        else:
            dom_st = (
                ({} if al_eq(bmap.get("0:0"), sym("bad")) else map_put({}, p0nm, True))
                if al_num_eq(b, 0)
                else (
                    lambda d:
                        ({} if (d is None) else (lambda s: ({} if (s is None) else s))(ex_m.get(d)))
                )(idom.get(b))
            )
            st0 = (
                dom_st
                if al_num_eq(b, 0)
                else xa_air_ipa_lr_lpres_load_bps(b, xa_air_blk_params(blk), 0, bmap, dom_st)
            )
            insts = xa_air_blk_insts(blk)
            st1 = xa_air_ipa_lr_lpres_insts(insts, 0, al_len(insts), fname, st0)
            ex1 = map_put(ex_m, b, st1)
            term = xa_air_blk_term(blk)
            top = ("" if (term is None) else str(xa_air_term_op(term)))
            targs = (None if (term is None) else xa_air_term_args(term))
            if (al_equal(top, "jump") and pairp(targs)):
                return xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, xa_air_ipa_lr_lpres_edge(head(targs), blks, blkidx, st1, bmap), ex1, True, ret_seen)
            elif (al_equal(top, "br") and (xa_list_len(targs) >= 3)):
                bm1 = xa_air_ipa_lr_lpres_edge(nth(1, targs), blks, blkidx, st1, bmap)
                bm2 = xa_air_ipa_lr_lpres_edge(nth(2, targs), blks, blkidx, st1, bm1)
                return xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, bm2, ex1, True, ret_seen)
            elif al_equal(top, "ret"):
                rok = (
                    pairp(targs) and
                    (
                        al_bool((tail(targs) is None)) and
                        (
                            al_eq(xa_air_v_op_tag(head(targs)), sym("var")) and
                            al_bool((xa_air_v_op_arg1(head(targs)) in st1))
                        )
                    )
                )
                return xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, rok, True)
            elif ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                pairp(targs) and
                pairp(tail(targs)) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) and
                al_equal(str(xa_air_v_op_arg1(head(targs))), fname) and
                al_eq(xa_air_v_op_tag(nth(1, targs)), sym("var")) and
                (xa_air_v_op_arg1(nth(1, targs)) in st1)):
                return xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, True, ret_seen)
            elif (al_equal(top, "trap") or al_equal(top, "unreachable")):
                return xa_air_ipa_lr_lpres_pass(tail(rpo), idom, blks, blkidx, fname, p0nm, bmap, ex1, True, ret_seen)
            else:
                return [None, bmap, None]

# local
def xa_air_ipa_lr_lpres_fp(rpo, idom, blks, blkidx, fname, p0nm, bmap, rem: int):
    if (rem <= 0):
        return None
    else:
        r = xa_air_ipa_lr_lpres_pass(rpo, idom, blks, blkidx, fname, p0nm, bmap, {}, True, None)
        if (not al_truthy(nth(0, r))):
            return None
        elif al_equal(nth(1, r), bmap):
            return nth(2, r)
        else:
            return xa_air_ipa_lr_lpres_fp(rpo, idom, blks, blkidx, fname, p0nm, nth(1, r), al_wrap((rem - 1)))

def xa_air_ipa_lr_lpres(fns, pris, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        blks = xa_air_fn_blocks(fn)
        pi = pris.get(nm)
        b0 = (blks[0] if (al_len(blks) > 0) else None)
        ps = (None if (b0 is None) else xa_air_blk_params(b0))
        p0 = (head(ps) if pairp(ps) else None)
        ok = (
            (
                (
                    (
                        xa_air_ipa_lr_lpres_fp(nth(0, pi), nth(1, pi), blks, xa_air_fn_blkidx(fn), nm, xa_air_v_param_name(p0), {}, 8)
                        if al_truthy(xa_air_dp_vec_kind_p(xa_air_v_param_facts(p0)))
                        else None
                    )
                    if (not (p0 is None))
                    else None
                )
                if al_num_eq(al_len(nth(3, pi)), 0)
                else None
            )
            if (not (pi is None))
            else None
        )
        return xa_air_ipa_lr_lpres(tail(fns), pris, (map_put(acc, nm, 0) if al_truthy(ok) else acc))

# Stamp converged `(len-is K)` and `(range lo hi)` onto direct `call`/`call.u` dsts returning known-length/range values.
def xa_air_ipa_lr_stamp_insts(insts, i: int, n: int, rlen, rrng, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), chg)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        fs0 = xa_air_inst_facts(ins)
        is_dc = (
            pairp(dsts) and
            (
                al_bool((tail(dsts) is None)) and
                (
                    (al_equal(op, "call") or al_equal(op, "call.u")) and
                    (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
                )
            )
        )
        tgt = (str(xa_air_v_op_arg1(head(args))) if al_truthy(is_dc) else None)
        lv = (
            rlen.get(tgt)
            if (al_truthy(is_dc) and
                al_truthy(xa_air_dp_vec_kind_p(fs0)) and
                (xa_air_dp_len_is_fact(fs0) is None))
            else None
        )
        add_l = (pairp(lv) and al_eq(head(lv), sym("len")))
        fs1 = (cons(["len-is", tail(lv)], fs0) if al_truthy(add_l) else fs0)
        rv = (rrng.get(tgt) if (al_truthy(is_dc) and al_truthy(xa_air_v_has_fact_p(fs1, "fix"))) else None)
        rr = (
            (
                lambda rlo, rhi:
                    (
                        xa_air_ipa_lr_add_rng(fs1, rlo, rhi)
                        if ((rlo <= rhi) and ((rlo > -1152921504606846976) or (rhi < 1152921504606846975)))
                        else cons(fs1, None)
                    )
            )((-1152921504606846976 if (head(rv) is None) else head(rv)), (1152921504606846975 if (tail(rv) is None) else tail(rv)))
            if pairp(rv)
            else cons(fs1, None)
        )
        ichg = (add_l if al_truthy(add_l) else tail(rr))
        nins = (
            xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                args,
                head(rr),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if al_truthy(ichg)
            else ins
        )
        nacc = (cons(nins, acc) if al_truthy(chg) else (cons(nins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(ichg) else None))
        return xa_air_ipa_lr_stamp_insts(insts, al_wrap((i + 1)), n, rlen, rrng, nacc, (chg if al_truthy(chg) else ichg))

# Pointwise intersection `m-old ∩ m-new` for sound Cousot narrowing `X_{k+1} = X_k ∩ F(X_k)`.
def xa_air_ipa_lr_narrow_inter(ks, m_old, m_new, out):
    if (ks is None):
        return out
    else:
        k = head(ks)
        ov = m_old.get(k)
        nv = m_new.get(k)
        if ((ov is None) or al_eq(ov, sym("bot"))):
            return xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, out)
        elif ((nv is None) or al_eq(nv, sym("bot"))):
            return xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, map_put(out, k, ov))
        elif al_eq(nv, sym("top")):
            return xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, map_put(out, k, ov))
        elif al_eq(ov, sym("top")):
            return xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, map_put(out, k, nv))
        elif (pairp(ov) and pairp(nv)):
            lo = (head(nv) if (head(ov) is None) else (head(ov) if (head(nv) is None) else (head(nv) if (head(nv) > head(ov)) else head(ov))))
            hi = (tail(nv) if (tail(ov) is None) else (tail(ov) if (tail(nv) is None) else (tail(nv) if (tail(nv) < tail(ov)) else tail(ov))))
            if al_truthy(xa_air_ipa_lr_rng_ok_p(lo, hi)):
                return xa_air_ipa_lr_narrow_inter(tail(ks), m_old, m_new, map_put(out, k, cons(lo, hi)))
            else:
                return None
        else:
            return None

# Box-forwarding fixtures, part 1: unboxes of a raw parameter's box in two blocks (forwarded, box deleted), a
# value-only re-box of a proven `f64` join parameter (replaced), the same re-box returned, consed or `eq`-compared
# (kept), and a re-box of a parameter not proven `f64` (kept with its unbox). Each re-boxed value is a parameter of a
# block the entry jumps to, so only the identity and proof rules can keep its box.
def xa_air_sroa_st_bx_src_a():
    hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    rb = "      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n"
    e1 = ("    (block entry ((v0 val ((kind f64))))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n" + rb)
    e2 = "      (jump k v0))\n    (block k ((v val"
    return ("  (func bx_fwd ((x f64) (c b1)) -> (f64)\n" + hd + "    (block entry ((x f64) (c b1))\n" + "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (br c l r))\n" + "    (block l ()\n      (= (u f64) (h.f64.unbox b))\n      (ret u))\n" + "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n" + "  (func bx_rebox ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n" + e2 + " ((kind f64))))\n" + rb + "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n" + "  (func bx_ret ((v0 val ((kind f64)))) -> (val)\n" + hd + e1 + "      (ret b)))\n" + "  (func bx_cons ((v0 val ((kind f64)))) -> (val)\n" + hd + e1 + "      (= (p val) (h.cons b v))\n      (ret p)))\n" + "  (func bx_eq ((v0 val ((kind f64)))) -> (val)\n" + hd + e1 + "      (= (e b1) (h.eq b v))\n      (br e y n))\n" + "    (block y ()\n      (= (t1 val) (h.const t))\n      (ret t1))\n" + "    (block n ()\n      (= (n1 val) (h.const nil))\n      (ret n1)))\n" + "  (func bx_unproven ((v0 val) (w val ((kind f64)))) -> (val)\n" + hd + "    (block entry ((v0 val) (w val ((kind f64))))\n" + e2 + "))\n" + rb + "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n")

# Box-forwarding fixtures, part 2: re-boxes merged at a join whose parameter only feeds an `f64` multiply (replaced)
# or is returned (kept), an unbox through an `h.check` alias (forwarded), a two-level box chain (forwarded to the raw
# value), an unbox of a re-box re-targeted to the boxed source in its own block, the re-box of a checked field read
# (not raw-available: kept, its unbox not re-targeted), and the same chain without `loop-opt` (untouched).
def xa_air_sroa_st_bx_src_b():
    hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    arms = ("    (block entry ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1))\n      (jump k v0 w0))\n" + "    (block k ((v val ((kind f64))) (w val ((kind f64))))\n      (br c l r))\n" + "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1))\n      (jump j b1))\n" + "    (block r ()\n      (= (u2 f64) (h.f64.unbox w))\n      (= (b2 val) (h.f64.box u2))\n      (jump j b2))\n")
    chain = ("    (block entry ((x f64))\n      (= (b1 val) (h.f64.box x))\n      (= (u1 f64) (h.f64.unbox b1))\n" + "      (= (b2 val) (h.f64.box u1))\n      (jump j))\n" + "    (block j ()\n      (= (u2 f64) (h.f64.unbox b2))\n      (ret u2)))\n")
    return ("  (func bx_join ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + arms + "    (block j ((p val))\n      (= (s val) (call.rt (sym rt_b_f64_mul) p p))\n      (= (o f64) (h.f64.unbox s))\n" + "      (ret o)))\n" + "  (func bx_join_ret ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (val)\n" + hd + arms + "    (block j ((p val))\n      (ret p)))\n" + "  (func bx_alias ((x f64)) -> (f64)\n" + hd + "    (block entry ((x f64))\n" + "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (= (c val) (h.check (kind f64) b))\n" + "      (= (u f64) (h.f64.unbox c))\n      (ret u)))\n" + "  (func bx_chain ((x f64)) -> (f64)\n" + hd + chain + "  (func bx_retarget ((v0 val) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val) (c b1))\n      (jump k v0))\n" + "    (block k ((v val))\n      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u))\n      (br c l r))\n" + "    (block l ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2))\n    (block r ()\n      (ret u)))\n" + "  (func bx_loaded ((p val) (w val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((p val) (w val ((kind f64))) (c b1))\n" + "      (= (f val) (l.load (type val) p (i 19)))\n      (= (g val) (h.check (kind f64) f))\n" + "      (= (u f64) (h.f64.unbox g))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n      (br c l r))\n" + "    (block l ()\n      (= (s val) (call.rt (sym rt_b_f64_add) b w))\n      (= (o f64) (h.f64.unbox s))\n      (ret o))\n" + "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n" + "  (func bx_noattr ((x f64)) -> (f64)\n    (attrs (effects read write alloc move hp trap div))\n" + chain)

# Text of the chained value-only re-boxes `u_i = unbox b_(i-1)`, `b_i = box u_i` for `i` from `i` to `n`.
def xa_air_sroa_st_bx_chain(i, n, acc):
    if (i > n):
        return acc
    else:
        return xa_air_sroa_st_bx_chain(al_wrap((i + 1)), n, (acc + "      (= (u" + str(i) + " f64) (h.f64.unbox b" + str(al_wrap((i - 1))) + "))\n      (= (b" + str(i) + " val) (h.f64.box u" + str(i) + ") (facts (kind f64)))\n"))

# Box-forwarding fixtures, part 3: a chain of 65 value-only re-boxes (every use resolves to the chain's root, not to a
# deleted link), and `unique` re-boxes merged into a `unique` join parameter (kept: the parameter's edges must stay
# unique).
def xa_air_sroa_st_bx_src_c():
    hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    return ("  (func bx_deep ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n      (jump k v0))\n    (block k ((b0 val ((kind f64))))\n" + xa_air_sroa_st_bx_chain(1, 65, "") + "      (= (r val) (call.rt (sym rt_b_f64_add) b65 w))\n      (ret r)))\n" + "  (func bx_unique ((v0 val ((kind f64))) (c b1)) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n      (br c l r))\n" + "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1) (facts (kind f64) unique))\n      (jump j b1))\n" + "    (block r ()\n      (= (u2 f64) (h.f64.unbox v))\n      (= (b2 val) (h.f64.box u2) (facts (kind f64) unique))\n      (jump j b2))\n" + "    (block j ((p val ((kind f64) unique)))\n      (= (s val) (call.rt (sym rt_b_f64_add) p p))\n      (ret s)))\n")

# Instruction `op` of function `fname` reads variable `vn` in some operand.
def xa_air_sroa_st_reads_p(m, fname, op, vn):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    return (
        xa_air_sroa_st_reads_blks(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)), op, vn)
        if (not (fn is None))
        else None
    )

# Block walk of `xa-air-sroa-st-reads-p`.
def xa_air_sroa_st_reads_blks(blocks, b, nb, op, vn):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_sroa_st_reads_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, op, vn)):
        return True
    else:
        return xa_air_sroa_st_reads_blks(blocks, al_wrap((b + 1)), nb, op, vn)

# Instruction walk of `xa-air-sroa-st-reads-p`.
def xa_air_sroa_st_reads_insts(insts, i, op, vn):
    if (i >= al_len(insts)):
        return None
    elif (al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), op) and
        al_truthy(xa_air_v_in_list_p([sym("var"), vn], xa_air_inst_args(al_vec_ref(insts, i))))):
        return True
    else:
        return xa_air_sroa_st_reads_insts(insts, al_wrap((i + 1)), op, vn)

# Box-forwarding fixtures, part 4: unreachable block and unreachable cycle with non-f64 facts (excluded from
# xa-air-opt-edge-fed-params), reachable contradicting h.refine and block-param facts (kept for l.load offset window),
# and a reachable all-f64 loop feeding rt_b_f64_vec_set (forwarded).
# local
def xa_air_sroa_st_bx_src_d():
    hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    return ("  (func bx_dead_efp ((v0 val ((kind f64)))) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n" + "    (block dead ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld)))\n" + "  (func bx_dead_cyc_efp ((v0 val ((kind f64)))) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n" + "    (block dead1 ((p1 val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p1))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (jump dead2 p1))\n" + "    (block dead2 ((p2 val ((kind pair) (tag 0))))\n      (jump dead1 p2)))\n" + "  (func bx_refine_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val))\n      (= (p1 val) (h.refine p (fact (kind pair))))\n" + "      (= (pr val) (h.refine p1 (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" + "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n" + "  (func bx_param_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" + "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n" + "  (func bx_efp_fset ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (jump lp v0 fv))\n" + "    (block lp ((p val) (cur val))\n      (= (u1 f64) (h.f64.unbox p))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n" + "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) cur ix b1))\n      (br c (lp p nv) (done nv)))\n" + "    (block done ((r val))\n      (ret r)))\n")

# Box-forwarding fixtures, part 5: payload loads through `h.refine` alias chains of forwarded boxes (F1 alias kind over
# tag-0 parent, F2 pair parent under tag-5 alias, F3 fact-free box under tag-2 alias, F4 transitive two-box chain where
# only the outer box can forward), plus a load-free `h.refine` alias feeding `rt_b_f64_vec_set` (forwarded).
# local
def xa_air_sroa_st_bx_src_e():
    hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    ex = "    (block exit ((z val ((kind f64))))\n      (= (u9 f64) (h.f64.unbox z))\n      (ret u9)))\n"
    return ("  (func bx_f1_alias_kind ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" + "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n" + "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" + ex + "  (func bx_f2_pair_tag5 ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val))\n      (= (pk val) (h.refine p (fact (kind pair))))\n      (= (u1 f64) (h.f64.unbox pk))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" + "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 5))))\n" + "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" + ex + "  (func bx_f3_nofacts_tag2 ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val ((kind f64))))\n      (= (u1 f64) (h.f64.unbox p))\n" + "      (= (b1 val) (h.f64.box u1))\n      (jump m))\n" + "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 2))))\n" + "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" + ex + "  (func bx_f4_trans ((v0 val ((kind f64))) (c b1)) -> (f64)\n" + hd + "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" + "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u0 f64) (h.f64.unbox pr))\n" + "      (= (b0 val) (h.f64.box u0) (facts (kind f64)))\n      (jump m))\n" + "    (block m ()\n      (= (w val) (h.refine b0 (fact (kind f64))))\n      (= (u1 f64) (h.f64.unbox w))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" + ex + "  (func bx_f6_lane_alias ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n" + hd + "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (br c (k v0) (exit fv)))\n" + "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" + "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" + "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n" + "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) fv ix b2))\n      (ret nv))\n" + "    (block exit ((z val))\n      (ret z)))\n")

# Runs the box-forwarding self-test over the five fixture parts. Returns the failing check names.
def xa_air_sroa_bx_selftest():
    pr = xa_air_parse_str(("(air-module st_bx\n" + xa_air_sroa_st_bx_src_a() + xa_air_sroa_st_bx_src_b() + xa_air_sroa_st_bx_src_c() + xa_air_sroa_st_bx_src_d() + xa_air_sroa_st_bx_src_e() + ")\n"))
    if al_truthy(xa_air_err_p(pr)):
        return [("bx-parse: " + str(tail(pr)))]
    else:
        m0 = tail(pr)
        m = xa_air_mk_mod(
            xa_air_mod_name(m0),
            xa_air_mod_data(m0),
            xa_air_sroa_st_map(xa_air_mod_funcs(m0), None),
            xa_air_mod_attrs(m0)
        )
        v0 = xa_air_verify_mod(m0)
        v1 = xa_air_verify_mod(m)
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_licm_st_check(al_bool((not (head(v0) is None))), "bx-fixture-verify"),
                xa_air_opt_licm_st_check(al_bool((not (head(v1) is None))), "bx-out-verify"),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_fwd", "h.f64.box"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_fwd", "h.f64.unbox"), 0))
                    ),
                    "bx-unbox-forwarded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (
                            xa_air_sroa_st_reads_p(m, "bx_rebox", "call.rt", "v")
                            if al_num_eq(xa_air_sroa_st_n(m, "bx_rebox", "h.f64.unbox"), 0)
                            else None
                        )
                        if al_num_eq(xa_air_sroa_st_n(m, "bx_rebox", "h.f64.box"), 0)
                        else None
                    ),
                    "bx-rebox-replaced"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_ret", "h.f64.box"), 1)),
                    "bx-returned-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_cons", "h.f64.box"), 1)),
                    "bx-consed-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        xa_air_sroa_st_reads_p(m, "bx_eq", "h.eq", "b")
                        if al_num_eq(xa_air_sroa_st_n(m, "bx_eq", "h.f64.box"), 1)
                        else None
                    ),
                    "bx-identity-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_unproven", "h.f64.box"), 1)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_unproven", "h.f64.unbox"), 1))
                    ),
                    "bx-unproven-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_join", "h.f64.box"), 0)),
                    "bx-join-replaced"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_join_ret", "h.f64.box"), 2)),
                    "bx-join-escape-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_alias", "h.f64.unbox"), 0)),
                    "bx-alias-forwarded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_chain", "h.f64.box"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_chain", "h.f64.unbox"), 0))
                    ),
                    "bx-chain-forwarded"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_retarget", "h.f64.box"), 0)) and
                        (
                            al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_retarget", "h.f64.unbox"), 2)) and
                            al_bool((not al_truthy(xa_air_sroa_st_reads_p(m, "bx_retarget", "h.f64.unbox", "b"))))
                        )
                    ),
                    "bx-unbox-retargeted"
                ),
                xa_air_opt_licm_st_check(
                    (
                        (
                            xa_air_sroa_st_reads_p(m, "bx_loaded", "call.rt", "b")
                            if al_truthy(xa_air_sroa_st_reads_p(m, "bx_loaded", "h.f64.unbox", "b"))
                            else None
                        )
                        if al_num_eq(xa_air_sroa_st_n(m, "bx_loaded", "h.f64.box"), 1)
                        else None
                    ),
                    "bx-loaded-rebox-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        xa_air_sroa_st_reads_p(m, "bx_deep", "call.rt", "b0")
                        if al_num_eq(xa_air_sroa_st_n(m, "bx_deep", "h.f64.box"), 0)
                        else None
                    ),
                    "bx-deep-chain-resolved"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_unique", "h.f64.box"), 2)),
                    "bx-unique-param-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_eq(xa_air_opt_licm_st_find_fn(m, "bx_noattr"), xa_air_opt_licm_st_find_fn(m0, "bx_noattr")),
                    "bx-no-attr-untouched"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_dead_efp", "h.f64.box"), 1)),
                    "bx-dead-efp-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_dead_cyc_efp", "h.f64.box"), 1)),
                    "bx-dead-cyc-efp-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_refine_win", "h.f64.box"), 1)),
                    "bx-refine-win-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_param_win", "h.f64.box"), 1)),
                    "bx-param-win-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        xa_air_sroa_st_reads_p(m, "bx_efp_fset", "call.rt", "p")
                        if al_num_eq(xa_air_sroa_st_n(m, "bx_efp_fset", "h.f64.box"), 0)
                        else None
                    ),
                    "bx-efp-fset-forwarded"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_f1_alias_kind", "h.f64.box"), 1)),
                    "bx-f1-alias-kind-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_f2_pair_tag5", "h.f64.box"), 1)),
                    "bx-f2-pair-tag5-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_f3_nofacts_tag2", "h.f64.box"), 1)),
                    "bx-f3-nofacts-tag2-kept"
                ),
                xa_air_opt_licm_st_check(
                    (
                        xa_air_sroa_st_reads_p(m, "bx_f4_trans", "l.load", "w")
                        if al_num_eq(xa_air_sroa_st_n(m, "bx_f4_trans", "h.f64.box"), 1)
                        else None
                    ),
                    "bx-f4-trans-inner-kept"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "bx_f6_lane_alias", "h.f64.box"), 0)),
                    "bx-f6-lane-alias-forwarded"
                )
            ],
            None
        )

# Fixtures for l.i64.to.ptr CSE, GVN l.le threading, loop-IV Tarski interval prover, and 4x scan-loop unrolling.
# local
def xa_air_opt_st_scan_iv_src():
    return ("(air-module st_scan_iv (attrs privileged)\n" + "  (func si_i2p_cse ((b i64)) -> (i64) (attrs (effects read write) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p1 ptr) (l.i64.to.ptr b)) (l.store (type i64) p1 (i 0) (i 7))\n" + "      (= (p2 ptr) (l.i64.to.ptr b)) (= (v i64) (l.load (type i64) p2 (i 8))) (ret v)))\n" + "  (func si_i2p_sp ((b i64) (x val)) -> (i64) (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((b i64) (x val)) (= (p1 ptr) (l.i64.to.ptr b)) (= (v1 i64) (l.load (type i64) p1 (i 0)))\n" + "      (= (r val) (call.rt (sym rt_b_cons) x x)) (= (p2 ptr) (l.i64.to.ptr b))\n" + "      (= (v2 i64) (l.load (type i64) p2 (i 8))) (= (s i64) (l.add v1 v2)) (ret s)))\n" + "  (func si_iv_bce ((b i64) (n i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" + "    (block entry ((b i64) (n i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n" + "      (br bad er ok))\n" + "    (block er () (ret (i -1)))\n" + "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp (i 0) (i 0))))\n" + "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n" + "    (block trp () (attrs cold) (trap (sym bounds)))\n" + "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n" + "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n" + "    (block dn ((res i64)) (ret res)))\n" + "  (func si_iv_neg_keep ((b i64) (n i64) (i0 i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" + "    (block entry ((b i64) (n i64) (i0 i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n" + "      (br bad er ok))\n" + "    (block er () (ret (i -1)))\n" + "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp i0 (i 0))))\n" + "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n" + "    (block trp () (attrs cold) (trap (sym bounds)))\n" + "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n" + "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n" + "    (block dn ((res i64)) (ret res)))\n" + "  (func si_ctz_nn ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (lp (i 0))))\n" + "    (block lp ((off i64)) (attrs loop-header) (= (w i64) (l.load (type i64) p off))\n" + "      (= (ne b1) (l.ne w (i -1))) (br ne hit nxt))\n" + "    (block hit () (= (sh i64) (l.shl off (i 3))) (= (nw i64) (l.xor w (i -1)))\n" + "      (= (tz i64) (l.ctz nw)) (= (r i64) (l.add sh tz)) (jump (chk r)))\n" + "    (block nxt () (= (o2 i64) (l.add off (i 8))) (= (go b1) (l.le o2 (i 1016))) (br go (lp o2) miss))\n" + "    (block miss () (ret (i -3)))\n" + "    (block chk ((v i64)) (= (neg b1) (l.lt v (i 0))) (br neg miss (ok v)))\n" + "    (block ok ((v2 i64)) (ret v2)))\n" + "  (func si_gvn_le_jt ((x i64) (y i64)) -> (i64) (attrs (effects) noguard no-tc)\n" + "    (block entry ((x i64) (y i64)) (= (c0 b1) (l.le x (i 4064))) (br c0 b1 jn))\n" + "    (block b1 () (= (c1 b1) (l.eq y (i 0))) (br c1 ret0 jn))\n" + "    (block ret0 () (ret (i 0)))\n" + "    (block jn () (= (c2 b1) (l.le x (i 4064))) (br c2 t2 f2))\n" + "    (block t2 () (ret (i 1)))\n" + "    (block f2 () (ret (i 2))))\n" + "  (func si_scan_u4 ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n" + "    (block body () (= (w0 i64) (l.load (type i64) p g)) (= (g1 i64) (l.add g (i 8)))\n" + "      (= (w1 i64) (l.load (type i64) p g1)) (= (o0 i64) (l.or w0 w1))\n" + "      (= (z b1) (l.eq o0 (i 0))) (br z lat hit))\n" + "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n" + "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func si_scan_vol_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n" + "    (block body () (= (w0 i64) (l.load (type i64) p g) (attr volatile t))\n" + "      (= (z b1) (l.eq w0 (i 0))) (br z lat hit))\n" + "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n" + "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func si_irred_keep ((b i64) (n i64) (f i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" + "    (block entry ((b i64) (n i64) (f i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 100)))\n" + "      (br bad er ok))\n" + "    (block er () (ret (i -1)))\n" + "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (hdr (i 0))))\n" + "    (block hdr ((i i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp disp))\n" + "    (block trp () (attrs cold) (trap (sym bounds)))\n" + "    (block disp () (= (cf b1) (l.eq f (i 0))) (br cf (ba i) (bb (i 200))))\n" + "    (block ba ((x i64)) (= (lt10 b1) (l.lt x (i 10))) (br lt10 (bb (i 500)) (hdr x)))\n" + "    (block bb ((y i64)) (= (gt300 b1) (l.gt y (i 300))) (br gt300 (ba y) (dn y)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func si_same_tgt_keep ((c i64)) -> (i64) (attrs (effects) noguard no-tc)\n" + "    (block entry ((c i64)) (= (b b1) (l.eq c (i 0))) (br b (jn (i 0)) (jn (i 100))))\n" + "    (block jn ((x i64)) (= (lt b1) (l.lt x (i 10))) (br lt t1 f1))\n" + "    (block t1 () (ret (i 1)))\n" + "    (block f1 () (ret (i 2))))\n" + "  (func si_gvn_attr_keep ((x i64)) -> (i64) (attrs (effects) noguard no-tc)\n" + "    (block entry ((x i64)) (= (c1 b1) (l.le x (i 10)) (attr ct secret))\n" + "      (= (c2 b1) (l.le x (i 10)) (attr ct secret)) (br c1 b1 b2))\n" + "    (block b1 () (br c2 t1 f1))\n" + "    (block b2 () (ret (i 0)))\n" + "    (block t1 () (ret (i 1)))\n" + "    (block f1 () (ret (i 2)))))\n")

# Unit checks for signed 64-bit interval arithmetic overflow guards at +-2^62 and INT64_MIN/MAX.
# local
def xa_air_opt_st_srng_binop_checks():
    p62 = 4611686018427387904
    n62 = -4611686018427387904
    imax = 9223372036854775807
    imin = -9223372036854775808
    return [
        xa_air_opt_licm_st_check(
            al_equal(xa_air_opt_l_dp_srng_binop(None, cons(0, p62), cons(0, (p62 - 1))), cons(0, imax)),
            "srng-add-2p62-ok"
        ),
        xa_air_opt_licm_st_check(
            al_bool((xa_air_opt_l_dp_srng_binop(None, cons(0, p62), cons(0, p62)) is None)),
            "srng-add-2p62-ovf"
        ),
        xa_air_opt_licm_st_check(
            al_equal(xa_air_opt_l_dp_srng_binop(None, cons(n62, 0), cons(n62, 0)), cons(imin, 0)),
            "srng-add-n2p62-ok"
        ),
        xa_air_opt_licm_st_check(
            al_bool((xa_air_opt_l_dp_srng_binop(None, cons(imin, 0), cons(-1, 0)) is None)),
            "srng-add-imin-ovf"
        ),
        xa_air_opt_licm_st_check(
            al_equal(xa_air_opt_l_dp_srng_binop(True, cons(-1, -1), cons(imin, imin)), cons(imax, imax)),
            "srng-sub-imin-ok"
        ),
        xa_air_opt_licm_st_check(
            al_bool((xa_air_opt_l_dp_srng_binop(True, cons(0, 0), cons(imin, imin)) is None)),
            "srng-sub-imin-ovf"
        ),
        xa_air_opt_licm_st_check(
            al_bool((xa_air_opt_l_dp_srng_binop(True, cons(-2, 0), cons(0, imax)) is None)),
            "srng-sub-imax-ovf"
        ),
        xa_air_opt_licm_st_check(
            al_bool((xa_air_opt_l_dp_srng_binop(None, cons(10, 5), cons(0, 1)) is None)),
            "srng-inv-lo-hi-reject"
        )
    ]

# Regression checks for l.i64.to.ptr CSE, GVN l.le threading, loop-IV BCE/ctz proofs, and 4x scan unrolling.
def xa_air_opt_st_scan_iv_selftest():
    pr = xa_air_parse_str(xa_air_opt_st_scan_iv_src())
    if al_truthy(xa_air_err_p(pr)):
        return [("scan-iv-parse: " + str(tail(pr)))]
    else:
        m0 = tail(pr)
        v0 = xa_air_verify_mod_opts(m0, True)
        lo = xa_air_opt_l_mod(m0)
        m = (None if al_truthy(xa_air_err_p(lo)) else tail(lo))
        v1 = ([None, None] if (m is None) else xa_air_verify_mod_opts(m, True))
        f_cse = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_i2p_cse"))
        f_sp = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_i2p_sp"))
        f_bce = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_iv_bce"))
        f_neg = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_iv_neg_keep"))
        f_ctz = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_ctz_nn"))
        f_gjt = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_gvn_le_jt"))
        f_u4 = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_scan_u4"))
        f_vol = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_scan_vol_keep"))
        f_irr = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_irred_keep"))
        f_same = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_same_tgt_keep"))
        f_attr = (None if (m is None) else xa_air_opt_st_find_fn(m, "si_gvn_attr_keep"))
        return xa_air_opt_licm_st_fails(
            append(
                [
                    xa_air_opt_licm_st_check(al_bool((not (head(v0) is None))), "scan-iv-in-verify"),
                    xa_air_opt_licm_st_check(al_bool((not (head(v1) is None))), "scan-iv-out-verify"),
                    xa_air_opt_licm_st_check(
                        (
                            al_bool(al_num_eq(xa_air_opt_st_count_op(f_cse, "l.i64.to.ptr"), 1))
                            if al_truthy(f_cse)
                            else None
                        ),
                        "scan-iv-i2p-cse"
                    ),
                    xa_air_opt_licm_st_check(
                        (
                            al_bool(al_num_eq(xa_air_opt_st_count_op(f_sp, "l.i64.to.ptr"), 2))
                            if al_truthy(f_sp)
                            else None
                        ),
                        "scan-iv-i2p-sp-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_bce, "l.ugt"), 0)) if al_truthy(f_bce) else None),
                        "scan-iv-bce-folded"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_neg, "l.ugt"), 1)) if al_truthy(f_neg) else None),
                        "scan-iv-neg-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_ctz, "l.lt"), 0)) if al_truthy(f_ctz) else None),
                        "scan-iv-ctz-nn-folded"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_gjt, "l.le"), 1)) if al_truthy(f_gjt) else None),
                        "scan-iv-gvn-le-jt"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_u4, "l.load"), 10)) if al_truthy(f_u4) else None),
                        "scan-iv-unroll4"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_vol, "l.load"), 1)) if al_truthy(f_vol) else None),
                        "scan-iv-vol-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_irr, "l.ugt"), 1)) if al_truthy(f_irr) else None),
                        "scan-iv-irred-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_same, "l.lt"), 1)) if al_truthy(f_same) else None),
                        "scan-iv-same-tgt-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (al_bool(al_num_eq(xa_air_opt_st_count_op(f_attr, "l.le"), 2)) if al_truthy(f_attr) else None),
                        "scan-iv-gvn-attr-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        al_equal(xa_be_x64_drop_dead_blks(
                            [[0, "fn"], [5, "e", 10], [4, 0, 1], [21], [4, 0, 99], [21], [0, 10], [4, 0, 2], [21]],
                            None
                        ), [[0, "fn"], [5, "e", 10], [4, 0, 1], [21], [0, 10], [4, 0, 2], [21]]),
                        "x64-ddb-unlabeled-bs"
                    ),
                    xa_air_opt_licm_st_check(
                        al_equal(xa_be_x64_drop_dead_blks(
                            [
                                [0, "fn"],
                                [5, "e", 100000],
                                [0, 1],
                                [4, 0, 1],
                                [21],
                                [4, 0, 99],
                                [21],
                                [0, 100000],
                                [4, 0, 2],
                                [21]
                            ],
                            None
                        ), [[0, "fn"], [5, "e", 100000], [0, 1], [4, 0, 1], [21], [0, 100000], [4, 0, 2], [21]]),
                        "x64-ddb-unlabeled-map"
                    ),
                    xa_air_opt_licm_st_check(
                        al_equal(xa_be_x64_drop_dead_blks(
                            [[0, "fn"], [4, 0, 1], [21], [0, 70000], [4, 0, 7], [21]],
                            map_put({}, 70000, True)
                        ), [[0, "fn"], [4, 0, 1], [21], [0, 70000], [4, 0, 7], [21]]),
                        "x64-ddb-ref0-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (
                            lambda p:
                                (
                                    lambda hm:
                                        (
                                            lambda fs:
                                                (
                                                    lambda fc:
                                                        (
                                                            lambda vr:
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                al_bool(al_num_eq(xa_air_opt_st_count_callee(fc, "m"), 0)) and
                                                                                al_bool(al_num_eq(xa_air_opt_st_count_callee(fc, "l"), 0))
                                                                            )
                                                                            if al_truthy(head(vr))
                                                                            else None
                                                                        )
                                                                        if (not (vr is None))
                                                                        else None
                                                                    )
                                                                    if (not (fc is None))
                                                                    else None
                                                                )
                                                        )((None if (fs is None) else xa_air_verify_mod(xa_air_mk_mod("o2fold", None, fs, None))))
                                                )((None if (fs is None) else xa_air_opt_st_find_fn_loop(fs, "c")))
                                        )((None if (hm is None) else xa_air_opt_h_inline_local_fns(xa_air_mod_funcs(hm), {})))
                                )((None if (head(p) is None) else tail(p)))
                        )(xa_air_parse_str(("(air-module o2fold " + "(func l ((a val) (b val)) -> (val) (attrs (effects trap) loop-opt) " + "(block e ((a val) (b val)) (= (a1 val) (h.check (kind fix) a)) (= (b1 val) (h.check (kind fix) b)) (jump b0 a1 b1)) " + "(block b0 ((p0 val) (p1 val)) (= (r val) (h.fx.add p0 p1)) (ret r))) " + "(func m ((x val) (y val)) -> (val) (attrs (effects trap) loop-opt) " + "(block e ((x val) (y val)) (= (x1 val) (h.check (kind fix) x)) (= (y1 val) (h.check (kind fix) y)) (jump b0 x1 y1)) " + "(block b0 ((q0 val) (q1 val)) (= (r val) (call (sym l) q0 q1)) (ret r))) " + "(func c ((z val)) -> (val) (attrs (effects trap) loop-opt) " + "(block e ((z val)) (= (k val) (h.const (i 7))) (jump b1)) " + "(block b1 () (= (k2 val) (h.refine k (fact fix))) (= (z2 val) (h.refine z (fact fix))) (= (r val) (call (sym m) k2 z2)) (ret r))))"))),
                        "o2-interpass-fold-3hop-verified"
                    ),
                    xa_air_opt_st_hcheck_bp_check()
                ],
                xa_air_opt_st_srng_binop_checks()
            ),
            append(
                xa_air_opt_su_selftest(),
                append(xa_air_opt_kd_selftest(), append(xa_air_opt_kd_rem_selftest(), xa_air_opt_r496_selftest()))
            )
        )

# Verify `-O2` AIR-H inter-pass folding preserves `(kind u8-vec)` loop-header block params fed by `h.check` or `h.refine`.
# local
def xa_air_opt_st_hcheck_bp_check():
    return xa_air_opt_licm_st_check(
        (
            lambda p:
                (
                    lambda hm:
                        (
                            lambda fs:
                                (
                                    lambda fl:
                                        (
                                            lambda bid:
                                                (
                                                    lambda b0:
                                                        (
                                                            lambda vr:
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                al_bool(al_num_eq(xa_air_opt_st_count_callee(fl, "h"), 0)) and
                                                                                al_bool(al_num_eq(xa_list_len(xa_air_blk_params(b0)), 3))
                                                                            )
                                                                            if al_truthy(head(vr))
                                                                            else None
                                                                        )
                                                                        if (not (vr is None))
                                                                        else None
                                                                    )
                                                                    if (not (b0 is None))
                                                                    else None
                                                                )
                                                        )((None if (fs is None) else xa_air_verify_mod(xa_air_mk_mod("o2hchk", None, fs, None))))
                                                )((al_vec_ref(xa_air_fn_blocks(fl), bid) if numberp(bid) else None))
                                        )((None if (fl is None) else xa_air_fn_blkidx(fl).get("body_0")))
                                )((None if (fs is None) else xa_air_opt_st_find_fn_loop(fs, "lp")))
                        )((None if (hm is None) else xa_air_opt_h_inline_local_fns(xa_air_mod_funcs(hm), {})))
                )((None if (head(p) is None) else tail(p)))
        )(xa_air_parse_str(("(air-module o2hchk " + "(func h ((x val)) -> (val) (attrs (effects trap) loop-opt) " + "(block e ((x val)) (= (k1 val) (h.const (i 1))) (= (r val) (h.fx.add x k1)) (ret r))) " + "(func lp ((w val) (a val) (i val)) -> (val) (attrs (effects read alloc move hp trap div noreturn) loop-opt) " + "(block e ((w val) (a val) (i val)) (= (w1 val) (h.check (kind u8-vec) w)) " + "(= (i1 val) (h.check (kind fix) i)) (= (ok b1) (h.is (kind u8-vec) a)) (br ok e2 bad)) " + "(block bad () (trap (sym type))) " + "(block e2 () (= (a1 val) (h.refine a (fact (kind u8-vec)))) (jump body_0 w1 a1 i1)) " + "(block body_0 ((bp_w val ((kind u8-vec))) (bp_a val ((kind u8-vec))) (bp_i val (fix))) (attrs loop-header) " + "(= (k8 val) (h.const (i 8))) (= (c b1) (h.fx.ge bp_i k8)) (br c done step)) " + "(block done () (= (pr val) (h.cons bp_w bp_a)) (ret pr)) " + "(block step () (= (ni val) (call (sym h) bp_i)) (jump body_0 bp_w bp_a ni))))"))),
        "o2-hcheck-hrefine-kind-bp-kept"
    )

# W13-C `wproof` revalidation regressions on in-memory AIR-L (clauses cannot be parsed): the certified site stays on
# its twin, and every weakening (another compared value, opposite polarity, another constant or peer, operand
# substitution, a kill or a hoist above the guard, a W3 clause outside a twin or with a wrong fact, a clause-less or
# address-taken worker) is demoted to the checked same-rep partner and rejected by the strict backstop; the AIR-L
# peer drop removes stale `len-of` facts. Returns the failing labels (nil when all pass).
def xa_air_wproof_selftest():
    site = "      (tailcall (sym __air_u_f) a b d))"
    w1 = [[0, "w12", cons(1, [cons(1, 1)])]]
    w2 = [[0, "w12", cons(2, [cons(1, 1)])]]
    tw = [cons(0, cons(1, [cons(1, 1)]))]
    f_ok = xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "", site))
    f3 = xa_air_wproof_st_fn(xa_air_wproof_st_src("r1", "ok bad", "", site))
    w3 = [[0, "w3", cons(1, [cons(1, 1)])]]
    cs = [
        cons("pos", xa_air_wproof_st_case_p(f_ok, w1, None, True, None)),
        cons(
            "other-value",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_fn(xa_air_wproof_st_src("r1", "ok bad", "", site)),
                w1,
                None,
                None,
                "f"
            )
        ),
        cons(
            "polarity",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "bad ok", "", site)),
                w1,
                None,
                None,
                "f"
            )
        ),
        cons("constant", xa_air_wproof_st_case_p(f_ok, w2, None, None, "f")),
        cons(
            "substitution",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "", "      (tailcall (sym __air_u_f) b a d))")),
                w1,
                None,
                None,
                "f"
            )
        ),
        cons(
            "kill",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "      (= (k val) (call (sym g) a))\n", site)),
                w1,
                None,
                None,
                "f"
            )
        ),
        cons(
            "no-clause",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_strip(xa_air_wproof_st_attach(f_ok, w1)),
                None,
                True,
                None,
                "f"
            )
        ),
        cons(
            "user-name",
            (
                lambda l:
                    (
                        al_equal(xa_air_wproof_st_callee(l, "ok"), "__air_u_f") and
                        al_bool((xa_air_wproof_verify_mod([f_ok], None) is None))
                    )
            )(xa_air_wproof_l_check(f_ok))
        ),
        cons("w3-twin", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(f3, tw), w3, None, True, None)),
        cons("w3-checked", xa_air_wproof_st_case_p(f3, w3, None, None, "f")),
        cons("w3-constant", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(f3, tw), w2, None, None, "f")),
        cons(
            "w3-peer",
            xa_air_wproof_st_case_p(
                xa_air_wproof_st_twin(f3, [cons(0, cons(1, [cons(2, 1)]))]),
                w3,
                None,
                None,
                "f"
            )
        ),
        cons(
            "partners",
            (
                al_equal(xa_air_wproof_partner("__air_u_f"), "f") and
                al_equal(xa_air_wproof_partner("__air_lamu_f_f64"), "__air_lam_f_f64")
            )
        ),
        cons(
            "u2",
            pairp(
                xa_air_wproof_verify_mod(
                    [
                        xa_air_wproof_st_fn(
                            xa_air_wproof_st_src(
                                "s",
                                "ok bad",
                                "      (= (k val) (l.sym.addr (sym __air_u_f)))\n",
                                "      (ret k))"
                            )
                        ),
                        xa_air_wproof_st_callee_twin()
                    ],
                    None
                )
            )
        ),
        cons(
            "cert-parse",
            al_bool((head(xa_air_parse_str(
                xa_air_wproof_st_src(
                    "s",
                    "ok bad",
                    "      (= (k val) (h.const (i 0)) (facts (cert (len-lin 1))))\n",
                    "      (ret k))"
                )
            )) is None))
        ),
        cons("bounds", xa_air_wproof_st_bounds_p()),
        cons("peer-drop", xa_air_wproof_st_peer_drop_p()),
        cons("ipa-partner", xa_air_wproof_ipa_st_p())
    ]
    return xa_air_wproof_st_fails(cs, None)

# Labels of the failing `(label . ok)` cases of `cs`.
def xa_air_wproof_st_fails(cs, acc):
    if (cs is None):
        return reverse(acc)
    elif al_truthy(tail(head(cs))):
        return xa_air_wproof_st_fails(tail(cs), acc)
    else:
        return xa_air_wproof_st_fails(tail(cs), cons(head(head(cs)), acc))

