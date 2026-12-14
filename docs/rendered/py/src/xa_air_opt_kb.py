# [Alien pure view (python) | 265 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Modulus 2^64 of AIR-L integer arithmetic.
def xa_air_opt_kb_two64():
    return 18446744073709551616

# Bound 2^63 of the signed word range [-2^63, 2^63).
def xa_air_opt_kb_two63():
    return 9223372036854775808

# Exact 2^k for 0 <= k <= 64: a fixnum shift up to 2^59, doubling beyond it.
def xa_air_opt_kb_pow2(k: int):
    if (k <= 59):
        return al_wrap((1 << (k & 63)))
    else:
        return (576460752303423488 * xa_air_opt_pow2_val(al_wrap((k - 59)), 1))

# Signed two's complement view of an exact integer reduced modulo 2^64.
def xa_air_opt_kb_wrap(n):
    if al_truthy(xa_air_l_fixnum_fits(n)):
        return n
    else:
        r = (n % xa_air_opt_kb_two64())
        if (r >= xa_air_opt_kb_two63()):
            return (r - xa_air_opt_kb_two64())
        else:
            return r

# Unsigned view [0, 2^64) of a signed word.
def xa_air_opt_kb_u64(w):
    if (w < 0):
        return (w + xa_air_opt_kb_two64())
    else:
        return w

# True for an exact integer inside the signed word range.
def xa_air_opt_kb_word_p(n):
    return (al_bool((n >= -9223372036854775808)) and al_bool((n < xa_air_opt_kb_two63())))

# Bitwise AND (and-p) or OR of two signed words, combining the 32-bit halves of their unsigned views.
def xa_air_opt_kb_bits_slow(a, b, and_p):
    h = 4294967296
    ua = xa_air_opt_kb_u64(a)
    ub = xa_air_opt_kb_u64(b)
    ah = al_div(ua, h)
    al = (ua % h)
    bh = al_div(ub, h)
    bl = (ub % h)
    return xa_air_opt_kb_wrap(((((ah & bh) if al_truthy(and_p) else (ah | bh)) * h) + ((al & bl) if al_truthy(and_p) else (al | bl))))

# Bitwise AND of two signed words; two fixnums AND directly, their 64-bit forms being sign extensions.
def xa_air_opt_kb_and(a, b):
    if (al_truthy(xa_air_l_fixnum_fits(a)) and al_truthy(xa_air_l_fixnum_fits(b))):
        return (a & b)
    else:
        return xa_air_opt_kb_bits_slow(a, b, True)

# Bitwise OR of two signed words.
def xa_air_opt_kb_or(a, b):
    if (al_truthy(xa_air_l_fixnum_fits(a)) and al_truthy(xa_air_l_fixnum_fits(b))):
        return (a | b)
    else:
        return xa_air_opt_kb_bits_slow(a, b, None)

# Bitwise NOT of a signed word.
def xa_air_opt_kb_not(w):
    return (-1 - w)

# True when no bit set in word a is outside mask m.
def xa_air_opt_kb_sub_p(a, m):
    return al_bool(al_num_eq(xa_air_opt_kb_and(a, xa_air_opt_kb_not(m)), 0))

# Word shifted left by k in 0..63, modulo 2^64.
def xa_air_opt_kb_shl(w, k: int):
    if al_num_eq(k, 0):
        return w
    else:
        return xa_air_opt_kb_wrap((w * xa_air_opt_kb_pow2(k)))

# Arithmetic right shift by k in 0..63: fixnum shift fast path avoids BigInt division on 61-bit words.
def xa_air_opt_kb_sar(w, k: int):
    if al_num_eq(k, 0):
        return w
    elif al_truthy(xa_air_l_fixnum_fits(w)):
        return (w >> ((60 if (k > 60) else k) & 63))
    else:
        return al_div(w, xa_air_opt_kb_pow2(k))

# Logical right shift by k in 0..63 of the unsigned view, avoiding BigInt divmod whenever the result fits a fixnum.
def xa_air_opt_kb_shr(w, k: int):
    if al_num_eq(k, 0):
        return w
    elif (al_truthy(xa_air_l_fixnum_fits(w)) and (w >= 0)):
        if (k >= 60):
            return 0
        else:
            return (w >> (k & 63))
    elif (al_truthy(xa_air_l_fixnum_fits(w)) and (k >= 5)):
        return al_wrap((al_wrap((1 << (al_wrap((64 - k)) & 63))) + (w >> (k & 63))))
    else:
        return al_div(xa_air_opt_kb_u64(w), xa_air_opt_kb_pow2(k))

# Smallest all-ones mask 2^j - 1 that is at least the non-negative integer n.
def xa_air_opt_kb_cover(n):
    return xa_air_opt_kb_cover_loop(n, 0)

# Doubling loop of xa-air-opt-kb-cover.
def xa_air_opt_kb_cover_loop(n, acc):
    if (n <= acc):
        return acc
    else:
        return xa_air_opt_kb_cover_loop(n, ((acc * 2) + 1))

# Fixnum trailing-zero counter avoiding BigInt mod/div on 61-bit words.
# local
def xa_air_opt_kb_tz_fx(w: int, k: int) -> int:
    if (not al_num_eq((w & 1), 0)):
        return k
    else:
        return xa_air_opt_kb_tz_fx((w >> 1), al_wrap((k + 1)))

# Number of trailing zero bits of a signed word (64 for zero).
def xa_air_opt_kb_tz(w):
    if al_num_eq(w, 0):
        return 64
    elif al_truthy(xa_air_l_fixnum_fits(w)):
        return xa_air_opt_kb_tz_fx(w, 0)
    else:
        return xa_air_opt_kb_tz_loop(w, 0)

# Halving loop of xa-air-opt-kb-tz (floor division keeps negative words exact).
def xa_air_opt_kb_tz_loop(w, k: int):
    if al_num_eq((w % 2), 1):
        return k
    else:
        return xa_air_opt_kb_tz_loop(al_div(w, 2), al_wrap((k + 1)))

# Mask of the bit positions at and above k: the possible ones of a word with k known trailing zeros.
def xa_air_opt_kb_high_mask(k: int):
    if (k >= 64):
        return 0
    else:
        return (0 - xa_air_opt_kb_pow2(k))

# Shift count k mod 64 of a word immediate, as AIR defines every shift count.
def xa_air_opt_kb_shcount(c) -> int:
    return (c % 64)

# True when a word fits a sign-extended 32-bit immediate (one x86-64 `and r, imm32`).
def xa_air_opt_kb_imm32_p(w):
    return (al_bool((w >= -2147483648)) and al_bool((w <= 2147483647)))

# Source of an abstract value: an `i64` SSA name, the symbol `k`, or nil (also for the unknown value nil).
def xa_air_opt_kb_src(av):
    if pairp(av):
        return head(av)
    else:
        return None

# Source shift of an abstract value.
def xa_air_opt_kb_s(av):
    if pairp(av):
        return nth(1, av)
    else:
        return 0

# Possible-ones mask of an abstract value (every bit for the unknown value).
def xa_air_opt_kb_m(av):
    if pairp(av):
        return nth(2, av)
    else:
        return -1

# Signed lower bound of an abstract value, or nil when unbounded.
def xa_air_opt_kb_lo(av):
    if pairp(av):
        return nth(3, av)
    else:
        return None

# Signed upper bound of an abstract value, or nil when unbounded.
def xa_air_opt_kb_hi(av):
    if pairp(av):
        return head(tail(tail(tail(tail(av)))))
    else:
        return None

# The word of a constant abstract value, else nil.
def xa_air_opt_kb_const(av):
    if (pairp(av) and al_eq(head(av), sym("k"))):
        return nth(2, av)
    else:
        return None

# Constant abstract value of word c.
def xa_air_opt_kb_k(c):
    return [sym("k"), 0, c, c, c]

# Normalized abstract value: a non-negative mask bounds the range to [0, m], a bounded non-negative range narrows
# the mask, low-zero mask bits align non-negative bounds to multiples of `2^k`, a one-point range or zero mask becomes
# a constant, a trivial value becomes nil (unknown), and an empty range gives up to nil.
def xa_air_opt_kb_mk(src, s: int, m, lo, hi):
    if al_eq(src, sym("k")):
        return xa_air_opt_kb_k(m)
    elif al_num_eq(m, 0):
        return xa_air_opt_kb_k(0)
    else:
        pos = al_bool((m >= 0))
        step = (xa_air_opt_kb_low_step(m, 1) if al_num_eq((m % 2), 0) else 1)
        lo0 = (0 if (al_truthy(pos) and ((lo is None) or (lo < 0))) else lo)
        hi0 = (m if (al_truthy(pos) and ((hi is None) or (hi > m))) else hi)
        lo1 = (xa_air_opt_kb_align_lo(lo0, step) if (step > 1) else lo0)
        hi1 = (xa_air_opt_kb_align_hi(hi0, step) if (step > 1) else hi0)
        both = (al_bool((not (lo1 is None))) and al_bool((not (hi1 is None))))
        if ((not (lo1 is None)) and (lo1 > 9223372036854775807)):
            return None
        elif (al_truthy(both) and (lo1 > hi1)):
            return None
        elif (al_truthy(both) and al_num_eq(lo1, hi1)):
            return xa_air_opt_kb_k(lo1)
        elif (al_truthy(both) and (lo1 >= 0)):
            return [src, s, xa_air_opt_kb_and(m, xa_air_opt_kb_cover(hi1)), lo1, hi1]
        elif ((src is None) and al_num_eq(m, -1) and (lo1 is None) and (hi1 is None)):
            return None
        else:
            return [src, s, m, lo1, hi1]

# Bitfield view of the `i64` SSA value x whose abstract value is av: x itself stands in for a missing source.
def xa_air_opt_kb_bf(x, av):
    if (xa_air_opt_kb_src(av) is None):
        return [x, 0, xa_air_opt_kb_m(av), xa_air_opt_kb_lo(av), xa_air_opt_kb_hi(av)]
    else:
        return av

# Smaller of two optional lower bounds (an unbounded one absorbs).
def xa_air_opt_kb_lo2(a, b):
    if ((a is None) or (b is None)):
        return None
    elif (a < b):
        return a
    else:
        return b

# Larger of two optional upper bounds (an unbounded one absorbs).
def xa_air_opt_kb_hi2(a, b):
    if ((a is None) or (b is None)):
        return None
    elif (a > b):
        return a
    else:
        return b

# Least upper bound of two abstract values at a join. A bitfield is an exact equation, so its SSA source, shift and
# mask survive only when both sides agree on all three; otherwise the value becomes its own source and the possible
# ones unite.
def xa_air_opt_kb_join(a, b):
    if ((a is None) or (b is None)):
        return None
    else:
        sa = head(a)
        same = (
            stringp(sa) and
            (
                al_equal(sa, head(b)) and
                (al_bool(al_num_eq(nth(1, a), nth(1, b))) and al_bool(al_num_eq(nth(2, a), nth(2, b))))
            )
        )
        return xa_air_opt_kb_mk((sa if al_truthy(same) else None), (nth(1, a) if al_truthy(same) else 0), xa_air_opt_kb_or(nth(2, a), nth(2, b)), xa_air_opt_kb_lo2(nth(3, a), nth(3, b)), xa_air_opt_kb_hi2(xa_air_opt_kb_hi(a), xa_air_opt_kb_hi(b)))

# Abstract value of an operand: `imm-i` and `imm-nil` immediates are constant words, SSA vars read av-m.
def xa_air_opt_kb_opnd(op, av_m):
    tag = xa_air_v_op_tag(op)
    if al_eq(tag, sym("var")):
        return av_m.get(xa_air_v_op_arg1(op))
    elif al_eq(tag, sym("imm-i")):
        c = xa_air_v_op_arg1(op)
        if (numberp(c) and (not f64p(c))):
            return xa_air_opt_kb_k(xa_air_opt_kb_wrap(c))
        else:
            return None
    elif al_eq(tag, sym("imm-nil")):
        return xa_air_opt_kb_k(7)
    else:
        return None

# Bitfield view of an `i64` operand (an SSA var with no source is its own source), or nil for other operands.
def xa_air_opt_kb_opnd_bf(op, av_m):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_air_opt_kb_bf(xa_air_v_op_arg1(op), av_m.get(xa_air_v_op_arg1(op)))
    else:
        return xa_air_opt_kb_opnd(op, av_m)

# Abstract value of the raw bits of an operand: its tracked value, else tag bits zero for a `fix` fact.
def xa_air_opt_kb_word(op, av_m, valtbl):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return xa_air_opt_kb_opnd(op, av_m)
    else:
        av = av_m.get(xa_air_v_op_arg1(op))
        if (not (av is None)):
            return av
        elif al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(op), valtbl), "fix")):
            return [None, 0, -8, None, None]
        else:
            return None

# `f & c` for a bitfield f and word c: exact on the mask. A non-negative c bounds the result to [0, c] (and to f's
# bound when f is non-negative); a negative c only clears non-sign bits, so the result is in [f - ~c, f].
def xa_air_opt_kb_and_c(f, c):
    if al_eq(head(f), sym("k")):
        return xa_air_opt_kb_k(xa_air_opt_kb_and(nth(2, f), c))
    elif al_equal(xa_air_opt_kb_and(nth(2, f), c), nth(2, f)):
        return f
    else:
        lo = nth(3, f)
        hi = xa_air_opt_kb_hi(f)
        return xa_air_opt_kb_mk(head(f), nth(1, f), xa_air_opt_kb_and(nth(2, f), c), (0 if (c >= 0) else (None if (lo is None) else (lo - xa_air_opt_kb_and(nth(2, f), xa_air_opt_kb_not(c))))), (hi if (c < 0) else (hi if ((not (lo is None)) and (lo >= 0) and (not (hi is None)) and (hi < c)) else c)))

# `a & b` of two non-constant words: masks intersect and a non-negative operand bounds the result by its bound.
def xa_air_opt_kb_and_vv(a, b):
    la = nth(3, a)
    lb = nth(3, b)
    ha = (xa_air_opt_kb_hi(a) if ((not (la is None)) and (la >= 0)) else None)
    hb = (xa_air_opt_kb_hi(b) if ((not (lb is None)) and (lb >= 0)) else None)
    return xa_air_opt_kb_mk(None, 0, xa_air_opt_kb_and(nth(2, a), nth(2, b)), None, (hb if (ha is None) else (ha if (hb is None) else (ha if (ha < hb) else hb))))

# `f << k` for k in 0..63, modulo 2^64: the source shift drops by k and the mask moves up; the range scales only
# when neither scaled bound leaves the word range.
def xa_air_opt_kb_shl_c(f, k: int):
    if al_num_eq(k, 0):
        return f
    elif al_eq(head(f), sym("k")):
        return xa_air_opt_kb_k(xa_air_opt_kb_shl(nth(2, f), k))
    elif (al_wrap((nth(1, f) - k)) < -63):
        return xa_air_opt_kb_k(0)
    else:
        p = xa_air_opt_kb_pow2(k)
        lo = nth(3, f)
        hi = xa_air_opt_kb_hi(f)
        ok = (
            (
                (xa_air_opt_kb_word_p((hi * p)) if al_truthy(xa_air_opt_kb_word_p((lo * p))) else None)
                if (not (hi is None))
                else None
            )
            if (not (lo is None))
            else None
        )
        return xa_air_opt_kb_mk(head(f), al_wrap((nth(1, f) - k)), xa_air_opt_kb_shl(nth(2, f), k), ((lo * p) if al_truthy(ok) else None), ((hi * p) if al_truthy(ok) else None))

# `f >>a k` for k in 0..63: exact while bit 63 of f is known, that is when the mask leaves it clear or the source is
# read at a non-negative shift (bit 63 is then the source's own sign); otherwise V becomes its own source with the
# arithmetically shifted mask. Bounds shift as floor divisions.
def xa_air_opt_kb_sar_c(f, k: int):
    if al_num_eq(k, 0):
        return f
    elif al_eq(head(f), sym("k")):
        return xa_air_opt_kb_k(xa_air_opt_kb_sar(nth(2, f), k))
    else:
        m = nth(2, f)
        lo = nth(3, f)
        hi = xa_air_opt_kb_hi(f)
        exact = (al_bool((m >= 0)) or al_bool((nth(1, f) >= 0)))
        s = al_wrap((nth(1, f) + k))
        return xa_air_opt_kb_mk((head(f) if al_truthy(exact) else None), ((63 if (s > 63) else s) if al_truthy(exact) else 0), xa_air_opt_kb_sar(m, k), xa_air_opt_kb_sar((-9223372036854775808 if (lo is None) else lo), k), xa_air_opt_kb_sar((9223372036854775807 if (hi is None) else hi), k))

# `f >>l k` for k in 0..63: always exact, the shifted mask having its top k bits clear; a non-negative f keeps its
# shifted bounds.
def xa_air_opt_kb_shr_c(f, k: int):
    if al_num_eq(k, 0):
        return f
    elif al_eq(head(f), sym("k")):
        return xa_air_opt_kb_k(xa_air_opt_kb_shr(nth(2, f), k))
    else:
        lo = nth(3, f)
        hi = xa_air_opt_kb_hi(f)
        nonneg = (al_bool((not (lo is None))) and al_bool((lo >= 0)))
        s = al_wrap((nth(1, f) + k))
        return xa_air_opt_kb_mk(head(f), (63 if (s > 63) else s), xa_air_opt_kb_shr(nth(2, f), k), (xa_air_opt_kb_shr(lo, k) if al_truthy(nonneg) else 0), (xa_air_opt_kb_shr(hi, k) if (al_truthy(nonneg) and (not (hi is None))) else None))

# Shift of f by an unknown count: a right shift keeps a non-negative word within [0, f's bound]; else unknown.
def xa_air_opt_kb_shift_var(opstr, f):
    if ((not al_equal(opstr, "l.shl")) and (not (nth(3, f) is None)) and (nth(3, f) >= 0)):
        return xa_air_opt_kb_mk(None, 0, -1, 0, xa_air_opt_kb_hi(f))
    else:
        return None

# Interval of a + b (sub-p: a - b) when every bound is finite and neither end leaves the word range, as
# `(lo . hi)`; nil when the operation may wrap.
def xa_air_opt_kb_rng_addsub(a, b, sub_p):
    la = nth(3, a)
    ha = xa_air_opt_kb_hi(a)
    lb = nth(3, b)
    hb = xa_air_opt_kb_hi(b)
    if ((la is None) or (ha is None) or (lb is None) or (hb is None)):
        return None
    else:
        lo = ((la - hb) if al_truthy(sub_p) else (la + lb))
        hi = ((ha - lb) if al_truthy(sub_p) else (ha + hb))
        if (al_truthy(xa_air_opt_kb_word_p(lo)) and al_truthy(xa_air_opt_kb_word_p(hi))):
            return cons(lo, hi)
        else:
            return None

# Interval of a * b from its four corner products when all are words (so no product in the box wraps), else nil.
def xa_air_opt_kb_rng_mul(a, b):
    la = nth(3, a)
    ha = xa_air_opt_kb_hi(a)
    lb = nth(3, b)
    hb = xa_air_opt_kb_hi(b)
    if ((la is None) or (ha is None) or (lb is None) or (hb is None)):
        return None
    else:
        p1 = (la * lb)
        p2 = (la * hb)
        p3 = (ha * lb)
        p4 = (ha * hb)
        lo = xa_air_opt_kb_lo2(xa_air_opt_kb_lo2(p1, p2), xa_air_opt_kb_lo2(p3, p4))
        hi = xa_air_opt_kb_hi2(xa_air_opt_kb_hi2(p1, p2), xa_air_opt_kb_hi2(p3, p4))
        if (al_truthy(xa_air_opt_kb_word_p(lo)) and al_truthy(xa_air_opt_kb_word_p(hi))):
            return cons(lo, hi)
        else:
            return None

# `a op b` for l.add / l.sub / l.mul: constants fold modulo 2^64; otherwise V is its own source with the known
# trailing zero bits (the fewer of the two for add/sub, their sum for mul) and the exact interval when no wrap
# is possible.
def xa_air_opt_kb_arith(opstr, a, b):
    ca = xa_air_opt_kb_const(a)
    cb = xa_air_opt_kb_const(b)
    mul_p = al_equal(opstr, "l.mul")
    sub_p = al_equal(opstr, "l.sub")
    if ((not (ca is None)) and (not (cb is None))):
        return xa_air_opt_kb_k(xa_air_opt_kb_wrap(((ca * cb) if al_truthy(mul_p) else ((ca - cb) if al_truthy(sub_p) else (ca + cb)))))
    else:
        ta = xa_air_opt_kb_tz(nth(2, a))
        tb = xa_air_opt_kb_tz(nth(2, b))
        tz = (al_wrap((ta + tb)) if al_truthy(mul_p) else (ta if (ta < tb) else tb))
        r = (xa_air_opt_kb_rng_mul(a, b) if al_truthy(mul_p) else xa_air_opt_kb_rng_addsub(a, b, sub_p))
        return xa_air_opt_kb_mk(None, 0, xa_air_opt_kb_high_mask(tz), (None if (r is None) else head(r)), (None if (r is None) else tail(r)))

# `a | b` (or-p) or `a ^ b`: constants fold; otherwise the masks unite, and an OR of two non-negative words is at
# least the larger lower bound.
def xa_air_opt_kb_orxor(or_p, a, b):
    ca = xa_air_opt_kb_const(a)
    cb = xa_air_opt_kb_const(b)
    la = nth(3, a)
    lb = nth(3, b)
    if ((not (ca is None)) and (not (cb is None))):
        return xa_air_opt_kb_k((
            xa_air_opt_kb_or(ca, cb)
            if al_truthy(or_p)
            else xa_air_opt_kb_wrap((xa_air_opt_kb_or(ca, cb) - xa_air_opt_kb_and(ca, cb)))
        ))
    else:
        return xa_air_opt_kb_mk(None, 0, xa_air_opt_kb_or(nth(2, a), nth(2, b)), (
            (la if (la > lb) else lb)
            if (al_truthy(or_p) and (not (la is None)) and (not (lb is None)) and (la >= 0) and (lb >= 0))
            else None
        ), None)

# Abstract result of a two-operand integer op over operands o0 and o1 (nil when not modelled).
def xa_air_opt_kb_binop(opstr, o0, o1, av_m):
    a = xa_air_opt_kb_opnd_bf(o0, av_m)
    b = xa_air_opt_kb_opnd_bf(o1, av_m)
    ca = xa_air_opt_kb_const(a)
    cb = xa_air_opt_kb_const(b)
    if ((a is None) or (b is None)):
        return None
    elif al_equal(opstr, "l.and"):
        if (not (cb is None)):
            return xa_air_opt_kb_and_c(a, cb)
        elif (not (ca is None)):
            return xa_air_opt_kb_and_c(b, ca)
        else:
            return xa_air_opt_kb_and_vv(a, b)
    elif al_equal(opstr, "l.shl"):
        if (cb is None):
            return None
        else:
            return xa_air_opt_kb_shl_c(a, xa_air_opt_kb_shcount(cb))
    elif al_equal(opstr, "l.sar"):
        if (cb is None):
            return xa_air_opt_kb_shift_var(opstr, a)
        else:
            return xa_air_opt_kb_sar_c(a, xa_air_opt_kb_shcount(cb))
    elif al_equal(opstr, "l.shr"):
        if (cb is None):
            return xa_air_opt_kb_shift_var(opstr, a)
        else:
            return xa_air_opt_kb_shr_c(a, xa_air_opt_kb_shcount(cb))
    elif al_equal(opstr, "l.or"):
        return xa_air_opt_kb_orxor(True, a, b)
    elif al_equal(opstr, "l.xor"):
        return xa_air_opt_kb_orxor(None, a, b)
    elif (al_equal(opstr, "l.add") or al_equal(opstr, "l.sub") or al_equal(opstr, "l.mul")):
        return xa_air_opt_kb_arith(opstr, a, b)
    else:
        return None

# Width in bits of a narrow integer type (b1 i8 i16 i32), else 0.
def xa_air_opt_kb_width(ty) -> int:
    s = ("" if (ty is None) else str(ty))
    if al_equal(s, "b1"):
        return 1
    elif al_equal(s, "i8"):
        return 8
    elif al_equal(s, "i16"):
        return 16
    elif al_equal(s, "i32"):
        return 32
    else:
        return 0

# `(l.zext (type i64) x)` is in [0, 2^w - 1] and `(l.sext (type i64) x)` in [-2^(w-1), 2^(w-1) - 1] for the
# width w of x's type.
def xa_air_opt_kb_ext(zext_p, args, valtbl):
    w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, args), valtbl))
    if al_num_eq(w, 0):
        return None
    elif al_truthy(zext_p):
        return xa_air_opt_kb_mk(None, 0, (xa_air_opt_kb_pow2(w) - 1), 0, (xa_air_opt_kb_pow2(w) - 1))
    else:
        return xa_air_opt_kb_mk(None, 0, -1, (0 - xa_air_opt_kb_pow2(al_wrap((w - 1)))), (xa_air_opt_kb_pow2(al_wrap((w - 1))) - 1))

# `(l.load (type i64) s (i 6))` reads the length word of string s: a constant for an `h.const` string whose byte
# length slen-m records. `(l.load (type i64) v (i 3))` on a proven packed vector is non-negative (`[0, 2^50]`).
def xa_air_opt_kb_load(args, slen_m, valtbl):
    ty = head(args)
    base = nth(1, args)
    off = nth(2, args)
    if (al_eq(xa_air_v_op_tag(ty), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(ty)), "i64") and
        al_eq(xa_air_v_op_tag(base), sym("var")) and
        al_equal(off, [sym("imm-i"), 6])):
        n = slen_m.get(xa_air_v_op_arg1(base))
        if (n is None):
            return None
        else:
            return xa_air_opt_kb_k(n)
    elif (al_eq(xa_air_v_op_tag(ty), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(ty)), "i64") and
        al_eq(xa_air_v_op_tag(base), sym("var")) and
        al_equal(off, [sym("imm-i"), 3]) and
        al_truthy(xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(base), valtbl)))):
        return xa_air_opt_kb_mk(None, 0, 2251799813685247, 0, 1125899906842624)
    else:
        return None

# Abstract value of a `val` constant's word: a fixnum n is n << 3 and nil is 7.
def xa_air_opt_kb_hconst(args):
    a0 = head(args)
    if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
        numberp(xa_air_v_op_arg1(a0)) and
        (not f64p(xa_air_v_op_arg1(a0))) and
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0)))):
        return xa_air_opt_kb_k(xa_air_opt_kb_wrap((8 * xa_air_v_op_arg1(a0))))
    elif al_eq(xa_air_v_op_tag(a0), sym("imm-nil")):
        return xa_air_opt_kb_k(7)
    else:
        return None

# Abstract value of the single destination of instruction op/args (nil when unknown): integer ops, the free
# re-tags `l.val.bits` (same bits) and `l.fix.word` (bits AND -8), `h.refine`, `l.select` and constants.
def xa_air_opt_kb_xfer(opstr, args, av_m, fold_m, slen_m, valtbl):
    if (pairp(args) and pairp(tail(args)) and al_truthy(xa_air_opt_l_bin_op_p(opstr))):
        return xa_air_opt_kb_binop(opstr, head(args), nth(1, args), av_m)
    elif al_equal(opstr, "l.val.bits"):
        return xa_air_opt_kb_word(head(args), av_m, valtbl)
    elif al_equal(opstr, "l.fix.word"):
        f = xa_air_opt_kb_opnd_bf(head(args), av_m)
        if (f is None):
            return None
        else:
            return xa_air_opt_kb_and_c(f, -8)
    elif al_equal(opstr, "h.refine"):
        return xa_air_opt_kb_word(head(args), av_m, valtbl)
    elif al_equal(opstr, "h.const"):
        return xa_air_opt_kb_hconst(args)
    elif al_equal(opstr, "l.zext"):
        return xa_air_opt_kb_ext(True, args, valtbl)
    elif al_equal(opstr, "l.sext"):
        return xa_air_opt_kb_ext(None, args, valtbl)
    elif al_equal(opstr, "l.load"):
        return xa_air_opt_kb_load(args, slen_m, valtbl)
    elif (al_equal(opstr, "call.rt") and pairp(args)):
        rtn = xa_air_v_callee_name(args)
        if al_equal(rtn, "rt_b_i32_vec_ref"):
            return xa_air_opt_kb_mk(None, 0, -8, -17179869184, 17179869176)
        elif al_equal(rtn, "rt_b_u8_vec_ref"):
            return xa_air_opt_kb_mk(None, 0, 2040, 0, 2040)
        else:
            return None
    elif (al_equal(opstr, "l.select") and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
        cv = (
            fold_m.get(xa_air_v_op_arg1(head(args)))
            if al_eq(xa_air_v_op_tag(head(args)), sym("var"))
            else None
        )
        if al_eq(cv, sym("true")):
            return xa_air_opt_kb_word(nth(1, args), av_m, valtbl)
        elif al_eq(cv, sym("false")):
            return xa_air_opt_kb_word(nth(2, args), av_m, valtbl)
        else:
            return xa_air_opt_kb_join(xa_air_opt_kb_word(nth(1, args), av_m, valtbl), xa_air_opt_kb_word(nth(2, args), av_m, valtbl))
    else:
        return None

# Signed `a < b` (or-eq: `a <= b`) decided by the bounds: 'true, 'false or nil.
def xa_air_opt_kb_cmp_lt(a, b, or_eq):
    la = xa_air_opt_kb_lo(a)
    ha = xa_air_opt_kb_hi(a)
    lb = xa_air_opt_kb_lo(b)
    hb = xa_air_opt_kb_hi(b)
    if ((not (ha is None)) and
        (not (lb is None)) and
        al_truthy((al_bool((ha <= lb)) if al_truthy(or_eq) else al_bool((ha < lb))))):
        return sym("true")
    elif ((not (la is None)) and
        (not (hb is None)) and
        al_truthy((al_bool((la > hb)) if al_truthy(or_eq) else al_bool((la >= hb))))):
        return sym("false")
    else:
        return None

# Unsigned `a <u b` (or-eq: `<=u`): the signed test when both words are non-negative, and by sign when exactly one
# is known negative, a negative word being at least 2^63 unsigned.
def xa_air_opt_kb_cmp_ult(a, b, or_eq):
    la = xa_air_opt_kb_lo(a)
    ha = xa_air_opt_kb_hi(a)
    lb = xa_air_opt_kb_lo(b)
    hb = xa_air_opt_kb_hi(b)
    if ((not (la is None)) and (la >= 0) and (not (lb is None)) and (lb >= 0)):
        return xa_air_opt_kb_cmp_lt(a, b, or_eq)
    elif ((not (ha is None)) and (ha < 0) and (not (lb is None)) and (lb >= 0)):
        return sym("false")
    elif ((not (la is None)) and (la >= 0) and (not (hb is None)) and (hb < 0)):
        return sym("true")
    else:
        return None

# `a == b`: false for disjoint ranges or a constant with a bit the other side never sets, true for equal constants.
def xa_air_opt_kb_cmp_eq(a, b):
    ca = xa_air_opt_kb_const(a)
    cb = xa_air_opt_kb_const(b)
    la = xa_air_opt_kb_lo(a)
    ha = xa_air_opt_kb_hi(a)
    lb = xa_air_opt_kb_lo(b)
    hb = xa_air_opt_kb_hi(b)
    if ((not (ca is None)) and (not (cb is None))):
        if al_num_eq(ca, cb):
            return sym("true")
        else:
            return sym("false")
    elif ((not (ha is None)) and (not (lb is None)) and (ha < lb)):
        return sym("false")
    elif ((not (hb is None)) and (not (la is None)) and (hb < la)):
        return sym("false")
    elif ((not (ca is None)) and (not al_truthy(xa_air_opt_kb_sub_p(ca, xa_air_opt_kb_m(b))))):
        return sym("false")
    elif ((not (cb is None)) and (not al_truthy(xa_air_opt_kb_sub_p(cb, xa_air_opt_kb_m(a))))):
        return sym("false")
    else:
        return None

# Static truth ('true or 'false) of the integer comparison `a opstr b` from its operands' values, else nil.
def xa_air_opt_kb_cmp(opstr, a, b):
    if ((a is None) or (b is None)):
        return None
    elif al_equal(opstr, "l.lt"):
        return xa_air_opt_kb_cmp_lt(a, b, None)
    elif al_equal(opstr, "l.le"):
        return xa_air_opt_kb_cmp_lt(a, b, True)
    elif al_equal(opstr, "l.gt"):
        return xa_air_opt_kb_cmp_lt(b, a, None)
    elif al_equal(opstr, "l.ge"):
        return xa_air_opt_kb_cmp_lt(b, a, True)
    elif al_equal(opstr, "l.ult"):
        return xa_air_opt_kb_cmp_ult(a, b, None)
    elif al_equal(opstr, "l.ule"):
        return xa_air_opt_kb_cmp_ult(a, b, True)
    elif al_equal(opstr, "l.ugt"):
        return xa_air_opt_kb_cmp_ult(b, a, None)
    elif al_equal(opstr, "l.uge"):
        return xa_air_opt_kb_cmp_ult(b, a, True)
    elif al_equal(opstr, "l.eq"):
        return xa_air_opt_kb_cmp_eq(a, b)
    elif al_equal(opstr, "l.ne"):
        r = xa_air_opt_kb_cmp_eq(a, b)
        if al_eq(r, sym("true")):
            return sym("false")
        elif al_eq(r, sym("false")):
            return sym("true")
        else:
            return None
    else:
        return None

# Integer attribute `key` of an instruction attribute list, else nil.
def xa_air_opt_kb_attr_int(attrs, key):
    if (not pairp(attrs)):
        return None
    elif (pairp(head(attrs)) and
        al_equal(str(head(head(attrs))), key) and
        pairp(tail(head(attrs))) and
        numberp(nth(1, head(attrs))) and
        (not f64p(nth(1, head(attrs))))):
        return nth(1, head(attrs))
    else:
        return xa_air_opt_kb_attr_int(tail(attrs), key)

# Marks the targets of the `blk-ref` / `sw-arm` operands of an `h.case` or `h.catch.enter` in spec-m: they are
# entered without visible edge arguments, so their parameters stay unknown.
def xa_air_opt_kb_mark_refs(args, blkidx, spec_m):
    if (args is None):
        return spec_m
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        bref = (a if al_eq(tag, sym("blk-ref")) else (nth(2, a) if al_eq(tag, sym("sw-arm")) else None))
        bid = (
            blkidx.get(xa_air_v_op_arg1(bref))
            if (pairp(bref) and al_eq(head(bref), sym("blk-ref")))
            else None
        )
        return xa_air_opt_kb_mark_refs(tail(args), blkidx, (spec_m if (bid is None) else map_put(spec_m, bid, True)))

# True for the integer ops whose result the rewriter may replace: and/or/xor/add/sub/mul, shifts, extensions and
# loads.
def xa_air_opt_kb_int_op_p(opstr):
    return al_or(
        xa_air_opt_l_bin_op_p(opstr),
        lambda: (al_equal(opstr, "l.load") or (al_equal(opstr, "l.zext") or al_equal(opstr, "l.sext")))
    )

# True for an AIR operand that is the immediate `(imm-i c)`.
def xa_air_opt_kb_imm_p(op, c):
    return (al_eq(xa_air_v_op_tag(op), sym("imm-i")) and al_equal(xa_air_v_op_arg1(op), c))

# True when ins already is the strength-reduction constant form `(l.add (imm-i c) (imm-i 0))`.
def xa_air_opt_kb_const_form_p(ins, c):
    args = xa_air_inst_args(ins)
    return (
        (
            (
                (
                    xa_air_opt_kb_imm_p(nth(1, args), 0)
                    if al_truthy(xa_air_opt_kb_imm_p(head(args), c))
                    else None
                )
                if pairp(tail(args))
                else None
            )
            if pairp(args)
            else None
        )
        if al_equal(str(xa_air_inst_op(ins)), "l.add")
        else None
    )

# Operand that a chain link reads, as an SSA name: the non-constant operand of an `l.and` with a constant, the
# shifted operand of a shift by a constant count, or the operand of a free re-tag; nil for any other instruction.
def xa_air_opt_kb_link_src(ins, av_m):
    op = xa_air_inst_op(ins)
    opstr = (op if stringp(op) else str(op))
    args = xa_air_inst_args(ins)
    a = head(args)
    b = (head(tail(args)) if pairp(args) else None)
    va = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
    vb = (xa_air_v_op_arg1(b) if al_eq(xa_air_v_op_tag(b), sym("var")) else None)
    if (al_equal(opstr, "l.val.bits") or al_equal(opstr, "l.fix.word")):
        return va
    elif (b is None):
        return None
    elif al_equal(opstr, "l.and"):
        if ((not (va is None)) and (not (xa_air_opt_kb_const(xa_air_opt_kb_opnd(b, av_m)) is None))):
            return va
        elif ((not (vb is None)) and (not (xa_air_opt_kb_const(xa_air_opt_kb_opnd(a, av_m)) is None))):
            return vb
        else:
            return None
    elif (al_equal(opstr, "l.shl") or al_equal(opstr, "l.sar") or al_equal(opstr, "l.shr")):
        if ((not (va is None)) and (not (xa_air_opt_kb_const(xa_air_opt_kb_opnd(b, av_m)) is None))):
            return va
        else:
            return None
    else:
        return None

# True when instruction ins, whose result has abstract value av, may be rewritten: a constant integer result not
# yet in constant form, or a link reading a source at least two links back or masking nothing.
def xa_air_opt_kb_cand_p(ins, opstr, av, av_m):
    c = xa_air_opt_kb_const(av)
    if (not al_truthy(xa_air_opt_kb_int_op_p(opstr))):
        return None
    elif (not (c is None)):
        return (
            al_bool((not al_truthy(xa_air_opt_kb_const_form_p(ins, c))))
            if al_truthy(xa_air_l_fixnum_fits(c))
            else None
        )
    else:
        x = xa_air_opt_kb_link_src(ins, av_m)
        src = xa_air_opt_kb_src(av)
        return (
            (
                (
                    True
                    if (not al_equal(src, x))
                    else (
                        xa_air_opt_kb_sub_p(xa_air_opt_kb_m(av_m.get(x)), nth(2, av))
                        if al_equal(opstr, "l.and")
                        else None
                    )
                )
                if stringp(src)
                else None
            )
            if (not (x is None))
            else None
        )

# Walk step for an `l.*` instruction with one destination: a decided comparison enters fold-m, and an `i64` or
# `val` result with a known abstract value enters av-m. Returns the new (av-m fold-m slen-m spec-m cand), or nil.
def xa_air_opt_kb_step_l(ins, opstr, valtbl, av_m, fold_m, slen_m, spec_m, cand):
    dsts = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    if ((dsts is None) or (not (tail(dsts) is None))):
        return None
    else:
        dn = xa_air_v_dst_name(head(dsts))
        dty = str(xa_air_v_dst_type(head(dsts)))
        if al_equal(dty, "b1"):
            if (pairp(args) and pairp(tail(args)) and al_truthy(xa_air_opt_l_cmp_op_p(opstr))):
                tv = xa_air_opt_kb_cmp(opstr, xa_air_opt_kb_word(head(args), av_m, valtbl), xa_air_opt_kb_word(nth(1, args), av_m, valtbl))
                if (tv is None):
                    return None
                else:
                    return [av_m, map_put(fold_m, dn, tv), slen_m, spec_m, True]
            else:
                return None
        elif (al_equal(dty, "i64") or al_equal(dty, "val")):
            if al_truthy(xa_air_opt_r2_hoisted_var_p(dn)):
                return None
            else:
                av = xa_air_opt_kb_xfer(opstr, args, av_m, fold_m, slen_m, valtbl)
                if (av is None):
                    return None
                else:
                    return [
                        map_put(av_m, dn, av),
                        fold_m,
                        slen_m,
                        spec_m,
                        (cand if al_truthy(cand) else xa_air_opt_kb_cand_p(ins, opstr, av, av_m))
                    ]
        else:
            return None

# Walk step for an `h.*` instruction: `h.case` / `h.catch.enter` targets enter spec-m, an `h.const` string its
# length into slen-m, and `h.const` / `h.refine` words into av-m. Returns the new state list, or nil.
def xa_air_opt_kb_step_h(ins, opstr, blkidx, valtbl, av_m, fold_m, slen_m, spec_m, cand):
    if (al_equal(opstr, "h.case") or al_equal(opstr, "h.catch.enter")):
        return [av_m, fold_m, slen_m, xa_air_opt_kb_mark_refs(xa_air_inst_args(ins), blkidx, spec_m), cand]
    elif (not (al_equal(opstr, "h.const") or al_equal(opstr, "h.refine"))):
        return None
    else:
        dsts = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        sl = (
            xa_air_opt_kb_attr_int(xa_air_inst_attrs(ins), "slen")
            if ((not (dn is None)) and al_equal(opstr, "h.const"))
            else None
        )
        av = (
            None
            if (dn is None)
            else xa_air_opt_kb_xfer(opstr, xa_air_inst_args(ins), av_m, fold_m, slen_m, valtbl)
        )
        if ((sl is None) and (av is None)):
            return None
        else:
            return [
                (av_m if (av is None) else map_put(av_m, dn, av)),
                fold_m,
                (slen_m if (sl is None) else map_put(slen_m, dn, sl)),
                spec_m,
                cand
            ]

# Abstract interpretation of insts[i..n), threading (av-m fold-m slen-m spec-m cand); cand records that some
# rewrite may apply. Returns that list.
def xa_air_opt_kb_insts(insts: list[Any], i: int, n: int, blkidx, valtbl, av_m, fold_m, slen_m, spec_m, cand):
    if (i >= n):
        return [av_m, fold_m, slen_m, spec_m, cand]
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        c0 = (al_at(opstr, 0) if (al_len(opstr) >= 4) else 0)
        r = (xa_air_opt_kb_step_l(ins, opstr, valtbl, av_m, fold_m, slen_m, spec_m, cand) if al_num_eq(c0, 108) else (xa_air_opt_kb_step_h(ins, opstr, blkidx, valtbl, av_m, fold_m, slen_m, spec_m, cand) if al_num_eq(c0, 104) else (xa_air_opt_kb_step_l(ins, opstr, valtbl, av_m, fold_m, slen_m, spec_m, cand) if (al_num_eq(c0, 99) and al_equal(opstr, "call.rt")) else None)))
        if (r is None):
            return xa_air_opt_kb_insts(insts, al_wrap((i + 1)), n, blkidx, valtbl, av_m, fold_m, slen_m, spec_m, cand)
        else:
            return xa_air_opt_kb_insts(insts, al_wrap((i + 1)), n, blkidx, valtbl, head(r), nth(1, r), nth(2, r), nth(3, r), head(tail(tail(tail(tail(r))))))

# Abstract values of a list of edge arguments, or the symbol `top` when none is known.
def xa_air_opt_kb_arg_avs(args, av_m, valtbl, acc, any):
    if (args is None):
        if al_truthy(any):
            return reverse(acc)
        else:
            return sym("top")
    else:
        av = xa_air_opt_kb_word(head(args), av_m, valtbl)
        return xa_air_opt_kb_arg_avs(tail(args), av_m, valtbl, cons(av, acc), (any if al_truthy(any) else al_bool((not (av is None)))))

# Records one forward edge `bref` (a `blk-ref`) leaving the block of RPO rank r: the target's pend-m entry gains the
# edge's argument values. Back edges (to a rank at or before r) add nothing; their targets' parameters are unknown.
def xa_air_opt_kb_edge(bref, r, rn, blkidx, av_m, valtbl, pend_m):
    s = (
        blkidx.get(xa_air_v_op_arg1(bref))
        if (pairp(bref) and al_eq(head(bref), sym("blk-ref")))
        else None
    )
    if (s is None):
        return pend_m
    else:
        rs = xa_air_opt_rn_get(rn, s)
        if ((rs is None) or (rs <= r)):
            return pend_m
        else:
            args = xa_air_v_op_arg2(bref)
            return map_put(pend_m, s, cons(
                (None if (args is None) else xa_air_opt_kb_arg_avs(args, av_m, valtbl, None, None)),
                pend_m.get(s)
            ))

# Records every `blk-ref` and `sw-arm` target among terminator operands as a live edge.
def xa_air_opt_kb_edges_all(args, r, rn, blkidx, av_m, valtbl, pend_m):
    if (args is None):
        return pend_m
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        bref = (a if al_eq(tag, sym("blk-ref")) else (nth(2, a) if al_eq(tag, sym("sw-arm")) else None))
        return xa_air_opt_kb_edges_all(tail(args), r, rn, blkidx, av_m, valtbl, (pend_m if (bref is None) else xa_air_opt_kb_edge(bref, r, rn, blkidx, av_m, valtbl, pend_m)))

# Records the live out-edges of a terminator: a `br` on a decided condition keeps only its taken edge.
def xa_air_opt_kb_edges(term, r, rn, blkidx, av_m, fold_m, valtbl, pend_m):
    args = (None if (term is None) else xa_air_term_args(term))
    cv = (
        fold_m.get(xa_air_v_op_arg1(head(args)))
        if ((not (term is None)) and
            al_equal(str(xa_air_term_op(term)), "br") and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")))
        else None
    )
    if al_eq(cv, sym("true")):
        return xa_air_opt_kb_edge(nth(1, args), r, rn, blkidx, av_m, valtbl, pend_m)
    elif al_eq(cv, sym("false")):
        return xa_air_opt_kb_edge(nth(2, args), r, rn, blkidx, av_m, valtbl, pend_m)
    else:
        return xa_air_opt_kb_edges_all(args, r, rn, blkidx, av_m, valtbl, pend_m)

# True when some edge record is `top` (every argument unknown).
def xa_air_opt_kb_any_top_p(edges):
    if (edges is None):
        return None
    elif al_eq(head(edges), sym("top")):
        return True
    else:
        return xa_air_opt_kb_any_top_p(tail(edges))

# Join of the head elements of the edge argument lists (nil when there is no edge).
def xa_air_opt_kb_join_heads(edges, acc):
    if (edges is None):
        return acc
    elif (acc is None):
        return None
    else:
        return xa_air_opt_kb_join_heads(tail(edges), xa_air_opt_kb_join(acc, head(head(edges))))

# Each edge argument list without its head element.
def xa_air_opt_kb_tails(edges, acc):
    if (edges is None):
        return reverse(acc)
    else:
        return xa_air_opt_kb_tails(tail(edges), cons(tail(head(edges)), acc))

# Extract `(lo . hi)` from a `(range lo hi)` fact on a parameter, or nil.
def xa_air_opt_kb_param_rng(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        pairp(tail(head(fs))) and
        pairp(tail(tail(head(fs)))) and
        numberp(nth(1, head(fs))) and
        (not f64p(nth(1, head(fs)))) and
        numberp(nth(2, head(fs))) and
        (not f64p(nth(2, head(fs)))) and
        (nth(1, head(fs)) <= nth(2, head(fs)))):
        return cons(nth(1, head(fs)), nth(2, head(fs)))
    else:
        return xa_air_opt_kb_param_rng(tail(fs))

# Abstract values of a block's parameters: the join of the live incoming edges' arguments, or for blocks with
# unknown inputs (edges nil) the declared facts (`fix` on a `val` clears the tag bits; `range` narrows [lo, hi]).
def xa_air_opt_kb_params(params, edges, av_m):
    if (params is None):
        return av_m
    else:
        p = head(params)
        j = (None if (edges is None) else xa_air_opt_kb_join_heads(tail(edges), head(head(edges))))
        fs = xa_air_v_param_facts(p)
        av = (j if (not (j is None)) else ((
            lambda rg:
                (
                    (
                        lambda lo8, hi8:
                            xa_air_opt_kb_mk(None, 0, (9223372036854775800 if (lo8 >= 0) else -8), lo8, hi8)
                    )((head(rg) * 8), (tail(rg) * 8))
                    if ((not (rg is None)) and
                        ((head(rg) * 8) >= -9223372036854775808) and
                        ((tail(rg) * 8) <= 9223372036854775807))
                    else [None, 0, -8, None, None]
                )
        )(xa_air_opt_kb_param_rng(fs)) if (al_equal(str(xa_air_v_param_type(p)), "val") and al_truthy(xa_air_v_has_fact_p(fs, "fix"))) else None))
        return xa_air_opt_kb_params(tail(params), (None if (edges is None) else xa_air_opt_kb_tails(edges, None)), (av_m if (av is None) else map_put(av_m, xa_air_v_param_name(p), av)))

# Marks every target of a terminator operand (`blk-ref` or `sw-arm`) at or before RPO rank r as a back-edge
# target in back-m.
def xa_air_opt_kb_back_args(args, r, rn, blkidx, back_m):
    if (args is None):
        return back_m
    else:
        a = head(args)
        tag = xa_air_v_op_tag(a)
        bref = (a if al_eq(tag, sym("blk-ref")) else (nth(2, a) if al_eq(tag, sym("sw-arm")) else None))
        s = (
            blkidx.get(xa_air_v_op_arg1(bref))
            if (pairp(bref) and al_eq(head(bref), sym("blk-ref")))
            else None
        )
        rs = (None if (s is None) else xa_air_opt_rn_get(rn, s))
        return xa_air_opt_kb_back_args(tail(args), r, rn, blkidx, (map_put(back_m, s, True) if ((not (rs is None)) and (rs <= r)) else back_m))

# spec-m extended by every block a non-terminator instruction of insts[i..n) targets (`h.case` arms, catch handlers).
def xa_air_opt_kb_spec_insts(insts: list[Any], i: int, n: int, blkidx, spec_m):
    if (i >= n):
        return spec_m
    else:
        return xa_air_opt_kb_spec_insts(insts, al_wrap((i + 1)), n, blkidx, xa_air_opt_kb_mark_refs(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, spec_m))

# Pre-scan of the reachable blocks rpo for instruction-level block targets: such a block is entered with unknown
# values from wherever its `h.case` or `h.catch.enter` sits, before or after it in RPO.
def xa_air_opt_kb_spec_scan(rpo, blocks, blkidx, spec_m):
    if (rpo is None):
        return spec_m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)))
        return xa_air_opt_kb_spec_scan(tail(rpo), blocks, blkidx, xa_air_opt_kb_spec_insts(insts, 0, al_len(insts), blkidx, spec_m))

# Back-edge targets (loop headers) of the reachable blocks rpo.
def xa_air_opt_kb_back(rpo, blocks, rn, blkidx, back_m):
    if (rpo is None):
        return back_m
    else:
        b = head(rpo)
        term = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_opt_kb_back(tail(rpo), blocks, rn, blkidx, (
            back_m
            if (term is None)
            else xa_air_opt_kb_back_args(xa_air_term_args(term), xa_air_opt_rn_get(rn, b), rn, blkidx, back_m)
        ))

# Forward walk over the blocks rpo. A block is live when it is the entry, a handler, a special target (pre-scanned
# into spec-m), a back-edge target (its back edge may come from a live block visited later) or has a live forward
# incoming edge; other blocks are dead and skipped. Returns (av-m fold-m live-m cand).
def xa_air_opt_kb_walk(rpo, blocks, blkidx, rn, valtbl, av_m, fold_m, slen_m, spec_m, pend_m, back_m, live_m, cand):
    if (rpo is None):
        return [av_m, fold_m, live_m, cand]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        edges = pend_m.get(b)
        special = (
            True
            if al_num_eq(b, 0)
            else (True if (b in spec_m) else xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))
        )
        if ((not al_truthy(special)) and (edges is None) and (not (b in back_m))):
            return xa_air_opt_kb_walk(tail(rpo), blocks, blkidx, rn, valtbl, av_m, fold_m, slen_m, spec_m, pend_m, back_m, live_m, cand)
        else:
            params = xa_air_blk_params(blk)
            unknown = (special if al_truthy(special) else (True if (b in back_m) else xa_air_opt_kb_any_top_p(edges)))
            av1 = (
                av_m
                if (params is None)
                else xa_air_opt_kb_params(params, (None if al_truthy(unknown) else edges), av_m)
            )
            insts = xa_air_blk_insts(blk)
            ir = xa_air_opt_kb_insts(insts, 0, al_len(insts), blkidx, valtbl, av1, fold_m, slen_m, spec_m, cand)
            av2 = head(ir)
            fold2 = nth(1, ir)
            pend2 = xa_air_opt_kb_edges(xa_air_blk_term(blk), xa_air_opt_rn_get(rn, b), rn, blkidx, av2, fold2, valtbl, pend_m)
            return xa_air_opt_kb_walk(tail(rpo), blocks, blkidx, rn, valtbl, av2, fold2, nth(2, ir), nth(3, ir), pend2, back_m, map_put(live_m, b, True), head(tail(tail(tail(tail(ir))))))

# Adds the operand uses of insts[i..n) to uses; a decided comparison's operands are not counted.
def xa_air_opt_kb_count_insts(insts: list[Any], i: int, n: int, fold_m, uses):
    if (i >= n):
        return uses
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        folded = (
            pairp(dsts) and
            (al_bool((tail(dsts) is None)) and al_bool((xa_air_v_dst_name(head(dsts)) in fold_m)))
        )
        return xa_air_opt_kb_count_insts(insts, al_wrap((i + 1)), n, fold_m, (uses if al_truthy(folded) else xa_air_opt_count_uses_ops(xa_air_inst_args(ins), uses)))

# Use counts over the live blocks of rpo, terminators included.
def xa_air_opt_kb_count(rpo, blocks, live_m, fold_m, uses):
    if (rpo is None):
        return uses
    else:
        b = head(rpo)
        if (not (b in live_m)):
            return xa_air_opt_kb_count(tail(rpo), blocks, live_m, fold_m, uses)
        else:
            blk = al_vec_ref(blocks, b)
            insts = xa_air_blk_insts(blk)
            term = xa_air_blk_term(blk)
            u1 = xa_air_opt_kb_count_insts(insts, 0, al_len(insts), fold_m, uses)
            return xa_air_opt_kb_count(tail(rpo), blocks, live_m, fold_m, (u1 if (term is None) else xa_air_opt_count_uses_ops(xa_air_term_args(term), u1)))

# Backward sweep over insts[i] down to index 0: an effect-free instruction whose results are all unused releases
# its operand uses (decided comparisons never counted theirs).
def xa_air_opt_kb_sweep_insts(insts: list[Any], i: int, fold_m, uses):
    if (i < 0):
        return uses
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        folded = (
            pairp(dsts) and
            (al_bool((tail(dsts) is None)) and al_bool((xa_air_v_dst_name(head(dsts)) in fold_m)))
        )
        return xa_air_opt_kb_sweep_insts(insts, al_wrap((i - 1)), fold_m, (
            xa_air_opt_dec_uses_ops(xa_air_inst_args(ins), uses)
            if ((not al_truthy(folded)) and al_truthy(xa_air_opt_dce_droppable_p(ins, uses)))
            else uses
        ))

# Releases the operand uses of dead instructions over the live blocks in reverse RPO (rev-rpo), so that a use count
# reflects only code that survives dead-code elimination.
def xa_air_opt_kb_sweep(rev_rpo, blocks, live_m, fold_m, uses):
    if (rev_rpo is None):
        return uses
    else:
        b = head(rev_rpo)
        return xa_air_opt_kb_sweep(tail(rev_rpo), blocks, live_m, fold_m, (
            (
                lambda insts:
                    xa_air_opt_kb_sweep_insts(insts, al_wrap((al_len(insts) - 1)), fold_m, uses)
            )(xa_air_blk_insts(al_vec_ref(blocks, b)))
            if (b in live_m)
            else uses
        ))

# Machine instructions a chain link costs: re-tags are free, except an `l.fix.word` the backend must mask.
def xa_air_opt_kb_link_cost(ins, av_m) -> int:
    op = xa_air_inst_op(ins)
    opstr = (op if stringp(op) else str(op))
    if al_equal(opstr, "l.val.bits"):
        return 0
    elif al_equal(opstr, "l.fix.word"):
        if (al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(ins), "tag0")) or
            al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_m(xa_air_opt_kb_opnd(head(xa_air_inst_args(ins)), av_m)), -8))):
            return 0
        else:
            return 1
    else:
        return 1

# Instructions that die when chain value vn is recomputed from src, added to acc: the links toward src (starting at
# vn's own operand) that share the source and whose only use is the next link. ctx = (av-m fold-m uses blocks
# valtbl).
def xa_air_opt_kb_old_cost(vn, src, ctx, acc: int) -> int:
    av_m = head(ctx)
    blocks = nth(3, ctx)
    valtbl = head(tail(tail(tail(tail(ctx)))))
    ins = xa_air_opt_l_kgf_def(vn, valtbl, blocks)
    x = (None if (ins is None) else xa_air_opt_kb_link_src(ins, av_m))
    xi = (
        None
        if ((x is None) or al_equal(x, src) or (not al_equal((nth(2, ctx)).get(x), 1)))
        else xa_air_opt_l_kgf_def(x, valtbl, blocks)
    )
    if ((xi is None) or
        (xa_air_opt_kb_link_src(xi, av_m) is None) or
        (not al_equal(xa_air_opt_kb_src(av_m.get(x)), src))):
        return acc
    else:
        return xa_air_opt_kb_old_cost(x, src, ctx, al_wrap((acc + xa_air_opt_kb_link_cost(xi, av_m))))

# Cheapest canonical form of chain value av = (src s m ...) as (cost op shift mask), or nil when none applies: op
# 'copy (src itself), 'and (`src & m`), 'sar / 'shr / 'shl (the shift alone already equals the value), 'sar-and /
# 'shl-and (shift, then mask). A mask outside the sign-extended imm32 range costs one more instruction, and one
# outside the fixnum range is never emitted. A tagged value (tag bits known zero) must end in an instruction the
# MIR verifier's R1 rule accepts as a fixnum witness: a mask with clear tag bits, a left shift by 3 or more, or a
# copy of the source when src-bits says it is the word of a `val` (never a bare right shift or short left shift).
def xa_air_opt_kb_plan(av, av_m, src_bits):
    src = head(av)
    s = nth(1, av)
    m = nth(2, av)
    poss = xa_air_opt_kb_m(av_m.get(src))
    tagged = xa_air_opt_kb_sub_p(m, -8)
    mc = (1 if al_truthy(xa_air_opt_kb_imm32_p(m)) else (2 if al_truthy(xa_air_l_fixnum_fits(m)) else 0))
    if al_num_eq(s, 0):
        if (al_truthy(xa_air_opt_kb_sub_p(poss, m)) and ((not al_truthy(tagged)) or al_truthy(src_bits))):
            return [0, sym("copy"), 0, m]
        elif al_num_eq(mc, 0):
            return None
        else:
            return [mc, sym("and"), 0, m]
    elif (s > 0):
        if ((not al_truthy(tagged)) and al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_sar(poss, s), m))):
            return [1, sym("sar"), s, m]
        elif ((not al_truthy(tagged)) and
            al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_shr(poss, s), m)) and
            al_num_eq(xa_air_opt_kb_shr(m, al_wrap((64 - s))), 0)):
            return [1, sym("shr"), s, m]
        elif al_num_eq(mc, 0):
            return None
        else:
            return [al_wrap((1 + mc)), sym("sar-and"), s, m]
    elif (al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_shl(poss, al_wrap((0 - s))), m)) and
        ((not al_truthy(tagged)) or (s <= -3))):
        return [1, sym("shl"), al_wrap((0 - s)), m]
    elif al_num_eq(mc, 0):
        return None
    else:
        return [al_wrap((1 + mc)), sym("shl-and"), al_wrap((0 - s)), m]

# Prepends the instructions of plan pl (from source src into ins's destination) to the reversed list acc, with a
# fresh temporary for the shift of a two-step plan; returns (acc . tmp).
def xa_air_opt_kb_emit(pl, src, ins, valtbl, tmp, acc):
    dsts = xa_air_inst_dsts(ins)
    facts = xa_air_inst_facts(ins)
    isrc = xa_air_inst_src(ins)
    kind = nth(1, pl)
    sv = [sym("var"), src]
    sh = [sym("imm-i"), nth(2, pl)]
    mk = [sym("imm-i"), nth(3, pl)]
    if al_eq(kind, sym("copy")):
        return cons(cons(xa_air_mk_inst(dsts, "l.add", [sv, [sym("imm-i"), 0]], facts, isrc, None), acc), tmp)
    elif al_eq(kind, sym("and")):
        return cons(cons(xa_air_mk_inst(dsts, "l.and", [sv, mk], facts, isrc, None), acc), tmp)
    elif al_eq(kind, sym("sar")):
        return cons(cons(xa_air_mk_inst(dsts, "l.sar", [sv, sh], facts, isrc, None), acc), tmp)
    elif al_eq(kind, sym("shr")):
        return cons(cons(xa_air_mk_inst(dsts, "l.shr", [sv, sh], facts, isrc, None), acc), tmp)
    elif al_eq(kind, sym("shl")):
        return cons(cons(xa_air_mk_inst(dsts, "l.shl", [sv, sh], facts, isrc, None), acc), tmp)
    else:
        fr = xa_air_opt_fresh_var("kb_", tmp, valtbl)
        t1 = xa_air_mk_inst(
            [[head(fr), "i64"]],
            ("l.sar" if al_eq(kind, sym("sar-and")) else "l.shl"),
            [sv, sh],
            None,
            isrc,
            None
        )
        t2 = xa_air_mk_inst(dsts, "l.and", [[sym("var"), head(fr)], mk], facts, isrc, None)
        return cons(cons(t2, cons(t1, acc)), tail(fr))

# Rewrites one `i64` result dn of ins with abstract value av: a constant becomes the constant form, and a chain
# value whose plan is cheaper than the links that die is recomputed from its source. Returns (acc . tmp), or nil
# when ins stays.
def xa_air_opt_kb_rw_int(ins, dn, av, ctx, tmp, acc):
    av_m = head(ctx)
    c = xa_air_opt_kb_const(av)
    src = xa_air_opt_kb_src(av)
    if (not (dn in nth(2, ctx))):
        return None
    elif (not (c is None)):
        if ((not al_truthy(xa_air_l_fixnum_fits(c))) or al_truthy(xa_air_opt_kb_const_form_p(ins, c))):
            return None
        else:
            return cons(
                cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "l.add",
                        [[sym("imm-i"), c], [sym("imm-i"), 0]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                ),
                tmp
            )
    elif ((not stringp(src)) or al_equal(src, dn) or (xa_air_opt_kb_link_src(ins, av_m) is None)):
        return None
    else:
        valtbl = head(tail(tail(tail(tail(ctx)))))
        d = xa_air_opt_kb_def_of([sym("var"), src], valtbl, nth(3, ctx))
        pl = xa_air_opt_kb_plan(av, av_m, (pairp(d) and al_equal(head(d), "l.val.bits")))
        if ((not (pl is None)) and (head(pl) < xa_air_opt_kb_old_cost(dn, src, ctx, 1))):
            return xa_air_opt_kb_emit(pl, src, ins, valtbl, tmp, acc)
        else:
            return None

# Rewrites insts[i..n) under ctx = (av-m fold-m uses blocks valtbl): decided comparisons become b1 constants, then
# constant and chain results as above. Returns (insts-or-nil . tmp), nil when unchanged.
def xa_air_opt_kb_rw_insts(insts: list[Any], i: int, n: int, ctx, tmp, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else None), tmp)
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        tv = (None if (dn is None) else (nth(1, ctx)).get(dn))
        r = (None if (dn is None) else (cons(
            cons(
                xa_air_opt_l_b1_fold_inst(
                    dsts,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins),
                    al_eq(tv, sym("true"))
                ),
                acc
            ),
            tmp
        ) if (not (tv is None)) else ((
            lambda av:
                (None if (av is None) else xa_air_opt_kb_rw_int(ins, dn, av, ctx, tmp, acc))
        )(head(ctx).get(dn)) if (al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
            al_truthy(xa_air_opt_kb_int_op_p(opstr))) else None)))
        if (r is None):
            return xa_air_opt_kb_rw_insts(insts, al_wrap((i + 1)), n, ctx, tmp, cons(ins, acc), chg)
        else:
            return xa_air_opt_kb_rw_insts(insts, al_wrap((i + 1)), n, ctx, tail(r), head(r), True)

# Rewrites the live blocks of rpo, turning each `br` on a decided condition into a jump to its taken target, so the
# CFG keeps exactly the edges the walk found live and every value a rewrite reads still dominates its use. Returns
# (changed-block-map tmp folded), the map from block index to new block and whether a terminator folded.
def xa_air_opt_kb_rw_blks(rpo, blocks, live_m, ctx, tmp, blks_m, folded):
    if (rpo is None):
        return [blks_m, tmp, folded]
    else:
        b = head(rpo)
        if (not (b in live_m)):
            return xa_air_opt_kb_rw_blks(tail(rpo), blocks, live_m, ctx, tmp, blks_m, folded)
        else:
            blk = al_vec_ref(blocks, b)
            insts = xa_air_blk_insts(blk)
            r = xa_air_opt_kb_rw_insts(insts, 0, al_len(insts), ctx, tmp, None, None)
            term = xa_air_blk_term(blk)
            nterm = xa_air_opt_cfold_term(term, nth(1, ctx))
            tchg = al_bool((not al_eq(nterm, term)))
            return xa_air_opt_kb_rw_blks(tail(rpo), blocks, live_m, ctx, tail(r), (
                blks_m
                if ((head(r) is None) and (not al_truthy(tchg)))
                else map_put(blks_m, b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    (insts if (head(r) is None) else head(r)),
                    nterm,
                    xa_air_blk_attrs(blk)
                ))
            ), (folded if al_truthy(folded) else tchg))

# True for an and or shift whose second operand (for an `l.and`, either operand) is an `imm-i`: a chain link shape.
def xa_air_opt_kb_link_shape_p(opstr, args):
    return (
        pairp(args) and
        (
            pairp(tail(args)) and
            (
                (
                    al_equal(opstr, "l.and") and
                    (
                        al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) or
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))
                    )
                ) or
                (
                    (al_equal(opstr, "l.sar") or (al_equal(opstr, "l.shr") or al_equal(opstr, "l.shl"))) and
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))
                )
            )
        )
    )

# Defining op and instruction of SSA operand op, as (opstr . ins), or nil for params, immediates and unknown names.
def xa_air_opt_kb_def_of(op, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    else:
        ins = xa_air_opt_l_kgf_def(xa_air_v_op_arg1(op), valtbl, blocks)
        if (ins is None):
            return None
        else:
            return cons(xa_air_opt_l_kgf_op(ins), ins)

# Instruction among the three before insts[i] that defines SSA operand op, as (index . ins), or nil.
def xa_air_opt_kb_near_ins(insts: list[Any], i: int, op):
    j = (
        xa_air_opt_kb_near_def(insts, i, xa_air_v_op_arg1(op), 3)
        if al_eq(xa_air_v_op_tag(op), sym("var"))
        else -1
    )
    if (j < 0):
        return None
    else:
        return cons(j, al_vec_ref(insts, j))

# Opcode string of instruction ins.
def xa_air_opt_kb_op_of(ins):
    op = xa_air_inst_op(ins)
    if stringp(op):
        return op
    else:
        return str(op)

# True when the link insts[i] reads a value computed just before it by another link, directly or through an
# `l.val.bits` of an `l.fix.word` (each definition within three instructions of its use, as the lowering emits
# chains). Chains spread further apart are still folded when another reason brings the function to the walk.
def xa_air_opt_kb_chain_p(insts: list[Any], i: int, args):
    x = (head(args) if al_eq(xa_air_v_op_tag(head(args)), sym("var")) else nth(1, args))
    d = xa_air_opt_kb_near_ins(insts, i, x)
    op = ("" if (d is None) else xa_air_opt_kb_op_of(tail(d)))
    d2 = (
        xa_air_opt_kb_near_ins(insts, head(d), head(xa_air_inst_args(tail(d))))
        if al_equal(op, "l.val.bits")
        else None
    )
    d3 = (
        xa_air_opt_kb_near_ins(insts, head(d2), head(xa_air_inst_args(tail(d2))))
        if (pairp(d2) and al_equal(xa_air_opt_kb_op_of(tail(d2)), "l.fix.word"))
        else d
    )
    return (
        al_or(
            xa_air_opt_kb_link_shape_p(xa_air_opt_kb_op_of(tail(d3)), xa_air_inst_args(tail(d3))),
            lambda: al_equal(xa_air_opt_kb_op_of(tail(d3)), "l.mul")
        )
        if pairp(d3)
        else None
    )

# True for `(l.load (type i64) v (i 6))` reading the length word of an `h.const` string with a recorded length.
def xa_air_opt_kb_const_len_load_p(args, valtbl, blocks):
    return (
        (
            (
                (
                    (
                        lambda d:
                            (
                                pairp(d) and
                                (
                                    al_equal(head(d), "h.const") and
                                    al_bool((not (xa_air_opt_kb_attr_int(xa_air_inst_attrs(tail(d)), "slen") is None)))
                                )
                            )
                    )(xa_air_opt_kb_def_of(nth(1, args), valtbl, blocks))
                    if al_equal(nth(2, args), [sym("imm-i"), 6])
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

# Opcodes whose result range can decide a comparison by themselves (masks, shifts, extensions, arithmetic).
def xa_air_opt_kb_range_op_p(opstr):
    return (
        al_equal(opstr, "l.and") or
        (
            al_equal(opstr, "l.shr") or
            (
                al_equal(opstr, "l.sar") or
                (
                    al_equal(opstr, "l.shl") or
                    (
                        al_equal(opstr, "l.zext") or
                        (
                            al_equal(opstr, "l.add") or
                            (
                                al_equal(opstr, "l.sub") or
                                (al_equal(opstr, "l.mul") or (al_equal(opstr, "l.or") or al_equal(opstr, "l.xor")))
                            )
                        )
                    )
                )
            )
        )
    )

# Index of the instruction among the k before insts[i] whose single destination is name, or -1.
def xa_air_opt_kb_near_def(insts: list[Any], i: int, name, k: int) -> int:
    if ((k <= 0) or (i <= 0)):
        return -1
    elif al_truthy((
        lambda ds:
            (pairp(ds) and (al_bool((tail(ds) is None)) and al_equal(xa_air_v_dst_name(head(ds)), name)))
    )(xa_air_inst_dsts(al_vec_ref(insts, al_wrap((i - 1)))))):
        return al_wrap((i - 1))
    else:
        return xa_air_opt_kb_near_def(insts, al_wrap((i - 1)), name, al_wrap((k - 1)))

# Abstract value of operand v at insts[i] from the definitions just before it (each within three instructions of its
# use, at most depth deep): range ops and the `l.fix.word` / `l.val.bits` re-tags of the lowering, every other input
# unknown. The scan's cheap view of a value the walk computes at least as precisely.
def xa_air_opt_kb_near_av(insts: list[Any], i: int, v, valtbl, depth: int):
    j = (
        xa_air_opt_kb_near_def(insts, i, xa_air_v_op_arg1(v), 3)
        if ((depth > 0) and al_eq(xa_air_v_op_tag(v), sym("var")))
        else -1
    )
    d = (None if (j < 0) else al_vec_ref(insts, j))
    op0 = ("" if (d is None) else xa_air_inst_op(d))
    op = (op0 if stringp(op0) else str(op0))
    if (not al_eq(xa_air_v_op_tag(v), sym("var"))):
        return xa_air_opt_kb_opnd(v, {})
    elif al_equal(op, "call.rt"):
        return xa_air_opt_kb_xfer(op, xa_air_inst_args(d), {}, {}, {}, valtbl)
    elif ((d is None) or
        (not (al_truthy(xa_air_opt_kb_range_op_p(op)) or
            al_equal(op, "l.fix.word") or
            al_equal(op, "l.val.bits")))):
        return None
    else:
        args = xa_air_inst_args(d)
        return xa_air_opt_kb_xfer(op, args, xa_air_opt_kb_near_args(insts, j, args, valtbl, al_wrap((depth - 1)), {}), {}, {}, valtbl)

# av-m holding the near abstract value (xa-air-opt-kb-near-av) at insts[j] of every SSA operand among args.
def xa_air_opt_kb_near_args(insts: list[Any], j: int, args, valtbl, depth: int, av_m):
    if (args is None):
        return av_m
    elif al_eq(xa_air_v_op_tag(head(args)), sym("var")):
        av = xa_air_opt_kb_near_av(insts, j, head(args), valtbl, depth)
        return xa_air_opt_kb_near_args(insts, j, tail(args), valtbl, depth, (av_m if (av is None) else map_put(av_m, xa_air_v_op_arg1(head(args)), av)))
    else:
        return xa_air_opt_kb_near_args(insts, j, tail(args), valtbl, depth, av_m)

# True when operand v of insts[i] is a tag extraction `(l.and w (i m))` with 0 <= m <= 7 computed just before it:
# its test depends on w's tag bits, which the cheap scan never knows, so no abstract value is built for it.
def xa_air_opt_kb_tag_test_p(insts: list[Any], i: int, v):
    d = xa_air_opt_kb_near_ins(insts, i, v)
    args = (None if (d is None) else xa_air_inst_args(tail(d)))
    b = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
    return (
        pairp(d) and
        (
            al_equal(xa_air_opt_kb_op_of(tail(d)), "l.and") and
            (
                al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
                (
                    numberp(xa_air_v_op_arg1(b)) and
                    (
                        al_bool((not f64p(xa_air_v_op_arg1(b)))) and
                        (al_bool((xa_air_v_op_arg1(b) >= 0)) and al_bool((xa_air_v_op_arg1(b) <= 7)))
                    )
                )
            )
        )
    )

# Single-step abstract value of SSA operand v from its global defining instruction in valtbl/blocks (used when the
# local near-def window misses a cross-block definition such as a masked slice index checked in a later block).
def xa_air_opt_kb_def_av(v, valtbl, blocks):
    d = xa_air_opt_kb_def_of(v, valtbl, blocks)
    if (d is None):
        return None
    else:
        op = head(d)
        args = xa_air_inst_args(tail(d))
        if (al_equal(op, "l.and") or
            al_equal(op, "l.shr") or
            al_equal(op, "l.sar") or
            al_equal(op, "l.shl") or
            al_equal(op, "l.mul") or
            al_equal(op, "l.zext") or
            al_equal(op, "l.sext") or
            al_equal(op, "call.rt")):
            return xa_air_opt_kb_xfer(op, args, {}, {}, {}, valtbl)
        else:
            return None

# True for an integer comparison insts[i] against an immediate that the near abstract value of its other operand
# (a mask, shift, extension or arithmetic result computed just before it, or its cross-block defining instruction)
# already decides, so the walk will fold it.
def xa_air_opt_kb_cmp_decided_p(opstr, insts: list[Any], i: int, valtbl, blocks):
    args = xa_air_inst_args(al_vec_ref(insts, i))
    return (
        (
            (
                lambda a:
                    (
                        lambda b:
                            (
                                lambda imm_b:
                                    (
                                        lambda v:
                                            (
                                                lambda av0:
                                                    (
                                                        lambda av:
                                                            (
                                                                lambda k:
                                                                    (
                                                                        al_bool((not (av is None))) and
                                                                        al_bool((not ((xa_air_opt_kb_cmp(opstr, av, k) if al_truthy(imm_b) else xa_air_opt_kb_cmp(opstr, k, av)) is None)))
                                                                    )
                                                            )((None if (av is None) else xa_air_opt_kb_opnd((b if al_truthy(imm_b) else a), {})))
                                                    )((av0 if ((not (av0 is None)) or (v is None)) else xa_air_opt_kb_def_av(v, valtbl, blocks)))
                                            )((
                                                    None
                                                    if ((v is None) or al_truthy(xa_air_opt_kb_tag_test_p(insts, i, v)))
                                                    else xa_air_opt_kb_near_av(insts, i, v, valtbl, 6)
                                                ))
                                    )((a if al_truthy(imm_b) else (b if al_eq(xa_air_v_op_tag(a), sym("imm-i")) else None)))
                            )(al_eq(xa_air_v_op_tag(b), sym("imm-i")))
                    )(nth(1, args))
            )(head(args))
            if pairp(tail(args))
            else None
        )
        if pairp(args)
        else None
    )

# True for the integer comparison opcodes xa-air-opt-kb-cmp decides (c2 is the opcode's third character).
def xa_air_opt_kb_cmp_op_p(opstr, c2: int):
    return (
        al_bool((al_len(opstr) <= 5)) and
        (
            al_bool(al_num_eq(al_at(opstr, 0), 108)) and
            (
                (
                    al_bool(al_num_eq(c2, 108)) or
                    (
                        al_bool(al_num_eq(c2, 103)) or
                        (al_bool(al_num_eq(c2, 101)) or (al_bool(al_num_eq(c2, 110)) or al_bool(al_num_eq(c2, 117))))
                    )
                ) and
                (
                    al_equal(opstr, "l.lt") or
                    (
                        al_equal(opstr, "l.le") or
                        (
                            al_equal(opstr, "l.gt") or
                            (
                                al_equal(opstr, "l.ge") or
                                (
                                    al_equal(opstr, "l.eq") or
                                    (
                                        al_equal(opstr, "l.ne") or
                                        (
                                            al_equal(opstr, "l.ult") or
                                            (al_equal(opstr, "l.ule") or (al_equal(opstr, "l.ugt") or al_equal(opstr, "l.uge")))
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

# Scan of insts[i..n) accumulating flag bits: 1 for a reason to analyze (the length load of a constant string, so a
# bounds check may fold; a link fed by another link, so a chain may fold; or a comparison its operands' local values
# decide), 2 for an `h.case` or `h.catch.enter`, whose targets the RPO must follow.
def xa_air_opt_kb_scan_insts(insts: list[Any], i: int, n: int, valtbl, blocks, flags: int) -> int:
    if (i >= n):
        return flags
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        c2 = (al_at(opstr, 2) if (al_len(opstr) >= 4) else 0)
        if (al_num_eq(c2, 99) and
            ((al_num_eq(al_len(opstr), 6) and al_equal(opstr, "h.case")) or
                al_equal(opstr, "h.catch.enter"))):
            return xa_air_opt_kb_scan_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, (flags | 2))
        elif (al_num_eq((flags & 1), 0) and
            ((al_num_eq(c2, 108) and
                    al_equal(opstr, "l.load") and
                    al_truthy(xa_air_opt_kb_const_len_load_p(xa_air_inst_args(ins), valtbl, blocks))) or
                ((al_num_eq(c2, 97) or al_num_eq(c2, 115)) and
                    al_truthy(xa_air_opt_kb_link_shape_p(opstr, xa_air_inst_args(ins))) and
                    al_truthy(xa_air_opt_kb_chain_p(insts, i, xa_air_inst_args(ins)))) or
                al_truthy(xa_air_opt_r2_kb_mul_trig_p(opstr, c2, ins, valtbl, blocks)) or
                (al_truthy(xa_air_opt_kb_cmp_op_p(opstr, c2)) and
                    al_truthy(xa_air_opt_kb_cmp_decided_p(opstr, insts, i, valtbl, blocks))))):
            return xa_air_opt_kb_scan_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, (flags | 1))
        else:
            return xa_air_opt_kb_scan_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, flags)

# xa-air-opt-kb-scan-insts over blocks[b..nb).
def xa_air_opt_kb_scan(blocks: list[Any], b: int, nb: int, valtbl, flags: int) -> int:
    if (b >= nb):
        return flags
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_opt_kb_scan(blocks, al_wrap((b + 1)), nb, valtbl, xa_air_opt_kb_scan_insts(insts, 0, al_len(insts), valtbl, blocks, flags))

# Counts uses and rewrites the live blocks of a walked function (wr = (av-m fold-m live-m cand)); returns the rebuilt
# function, or fn itself when nothing changes. When a branch folded, the blocks it orphaned are pruned at once
# (xa-air-opt-l-cfg-dce), so the result passes the AIR verifier with no catch handler left untargeted.
def xa_air_opt_kb_apply(fn, blocks, blkidx, valtbl, rpo, wr):
    live_m = nth(2, wr)
    fold_m = nth(1, wr)
    u0 = xa_air_opt_kb_count(rpo, blocks, live_m, fold_m, {})
    uses = xa_air_opt_kb_sweep(reverse(rpo), blocks, live_m, fold_m, u0)
    rw = xa_air_opt_kb_rw_blks(rpo, blocks, live_m, [head(wr), fold_m, uses, blocks, valtbl], 0, {}, None)
    if al_num_eq(al_len(head(rw)), 0):
        return fn
    elif al_truthy(nth(2, rw)):
        return xa_air_opt_l_cfg_dce(
            xa_air_opt_rebuild_fn_bi(
                fn,
                xa_air_opt_h_merge_blks(blocks, 0, al_len(blocks), head(rw), None),
                blkidx
            )
        )
    else:
        return xa_air_opt_rebuild_fn_bi(
            fn,
            xa_air_opt_h_merge_blks(blocks, 0, al_len(blocks), head(rw), None),
            blkidx
        )

# AIR-L known-bits pass over one function (see the module header): folds the comparisons, constants and and/shift
# chains its analysis decides and returns the rebuilt function, or fn itself when nothing changes. Functions with
# neither a constant string nor a link chain are skipped, and the rewrite phase runs only when the walk saw a
# candidate.
def xa_air_opt_kb_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    valtbl = xa_air_fn_valtbl(fn)
    flags = (0 if al_num_eq(nb, 0) else xa_air_opt_kb_scan(blocks, 0, nb, valtbl, 0))
    if al_num_eq((flags & 1), 0):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        rr = xa_air_opt_blks_rpo_opt(
            blocks,
            blkidx,
            (True if al_num_eq((flags & 2), 2) else xa_air_opt_has_handler_p(blocks, 0, nb))
        )
        rpo = head(rr)
        rn = tail(rr)
        back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, {})
        spec_m = (xa_air_opt_kb_spec_scan(rpo, blocks, blkidx, {}) if al_num_eq((flags & 2), 2) else {})
        wr = xa_air_opt_kb_walk(rpo, blocks, blkidx, rn, valtbl, {}, {}, {}, spec_m, {}, back_m, {}, None)
        if (nth(3, wr) is None):
            return fn
        else:
            return xa_air_opt_kb_apply(fn, blocks, blkidx, valtbl, rpo, wr)

# Self-test assertion: nil on pass, the check name on failure.
def xa_air_opt_kb_st_check(ok, name):
    if al_truthy(ok):
        return None
    else:
        return name

# Concrete AIR-L result of `op` ('and 'shl 'sar 'shr) with immediate k on word x, computed directly from the
# definitions (mod 2^64 product, floor quotients, bitwise AND) as the reference for the abstract transfers.
def xa_air_opt_kb_st_conc(op, k, x):
    if al_eq(op, sym("and")):
        return xa_air_opt_kb_and(x, xa_air_opt_kb_wrap(k))
    elif al_eq(op, sym("shl")):
        return xa_air_opt_kb_wrap((x * xa_air_opt_kb_pow2((k % 64))))
    elif al_eq(op, sym("sar")):
        return al_div(x, xa_air_opt_kb_pow2((k % 64)))
    else:
        return al_div(xa_air_opt_kb_u64(x), xa_air_opt_kb_pow2((k % 64)))

# Abstract transfer of `op` with immediate k over abstract value f (a bitfield).
def xa_air_opt_kb_st_abs(op, k, f):
    if al_eq(op, sym("and")):
        return xa_air_opt_kb_and_c(f, xa_air_opt_kb_wrap(k))
    elif al_eq(op, sym("shl")):
        return xa_air_opt_kb_shl_c(f, xa_air_opt_kb_shcount(k))
    elif al_eq(op, sym("sar")):
        return xa_air_opt_kb_sar_c(f, xa_air_opt_kb_shcount(k))
    else:
        return xa_air_opt_kb_shr_c(f, xa_air_opt_kb_shcount(k))

# Folds a chain of (op . k) steps over the concrete word x and over its abstract value av; returns
# (concrete . abstract), the abstract side nil once it is unknown (nil, or self-sourced: the result is checked by
# mask and bounds only).
def xa_air_opt_kb_st_run(steps, x, av):
    if (steps is None):
        return cons(x, av)
    else:
        st = head(steps)
        cx = xa_air_opt_kb_st_conc(head(st), tail(st), x)
        f = (None if (av is None) else (xa_air_opt_kb_bf("self", av) if (head(av) is None) else av))
        ax = (None if (f is None) else xa_air_opt_kb_st_abs(head(st), tail(st), f))
        return xa_air_opt_kb_st_run(tail(steps), cx, (cons(None, tail(ax)) if (pairp(ax) and al_equal(head(ax), "self")) else ax))

# True when concrete word v is a member of abstract value av for source word x (named "x"): inside the bounds, no
# bit outside the mask, and equal to the canonical shift-and-mask of x for a source "x" (or to the constant).
def xa_air_opt_kb_st_member_p(v, av, x):
    lo = xa_air_opt_kb_lo(av)
    hi = xa_air_opt_kb_hi(av)
    src = xa_air_opt_kb_src(av)
    s = xa_air_opt_kb_s(av)
    m = xa_air_opt_kb_m(av)
    return (
        (
            (
                (al_bool(al_num_eq(v, m)) if al_eq(src, sym("k")) else (al_bool(al_num_eq(v, xa_air_opt_kb_and((xa_air_opt_kb_sar(x, s) if (s >= 0) else xa_air_opt_kb_shl(x, al_wrap((0 - s)))), m))) if al_equal(src, "x") else True))
                if al_truthy(xa_air_opt_kb_sub_p(v, m))
                else None
            )
            if ((hi is None) or (v <= hi))
            else None
        )
        if ((lo is None) or (v >= lo))
        else None
    )

# Checks every chain over every word of xs against its abstract fold (see xa-air-opt-kb-st-xs); returns the
# accumulated failing check names.
def xa_air_opt_kb_st_chains(chains, xs, ranged, acc):
    if (chains is None):
        return acc
    else:
        return xa_air_opt_kb_st_chains(tail(chains), xs, ranged, xa_air_opt_kb_st_xs(head(chains), xs, ranged, acc))

# Checks one chain over the words xs (when ranged, the start value also bounds x to [0, 4095]).
def xa_air_opt_kb_st_xs(chain, xs, ranged, acc):
    if (xs is None):
        return acc
    else:
        x = head(xs)
        use = (al_bool((not al_truthy(ranged))) or (al_bool((x >= 0)) and al_bool((x <= 4095))))
        av0 = (["x", 0, 4095, 0, 4095] if al_truthy(ranged) else ["x", 0, -1, None, None])
        r = (xa_air_opt_kb_st_run(chain, x, av0) if al_truthy(use) else None)
        ok = (
            True
            if (not al_truthy(use))
            else (True if (tail(r) is None) else xa_air_opt_kb_st_member_p(head(r), tail(r), x))
        )
        return xa_air_opt_kb_st_xs(chain, tail(xs), ranged, (acc if al_truthy(ok) else cons(("kb-transfer " + format_sexp(chain) + " x=" + str(x)), acc)))

# Chains of and/shift steps (constant masks and counts, counts reduced mod 64) used by the transfer self-test.
def xa_air_opt_kb_st_chain_list():
    return [
        [
            cons(sym("and"), 32760),
            cons(sym("sar"), 3),
            cons(sym("sar"), 6),
            cons(sym("shl"), 3),
            cons(sym("and"), 120),
            cons(sym("sar"), 3)
        ],
        [cons(sym("sar"), 3), cons(sym("sar"), 12), cons(sym("shl"), 3), cons(sym("and"), 504)],
        [cons(sym("and"), 2040), cons(sym("shl"), 4), cons(sym("shl"), 1), cons(sym("sar"), 3)],
        [cons(sym("shl"), 61), cons(sym("sar"), 61)],
        [cons(sym("shl"), 60), cons(sym("sar"), 63)],
        [cons(sym("shl"), 3), cons(sym("sar"), 3)],
        [cons(sym("sar"), 3), cons(sym("shl"), 3)],
        [cons(sym("and"), -8), cons(sym("sar"), 3), cons(sym("shl"), 64)],
        [cons(sym("shr"), 1), cons(sym("sar"), 62)],
        [cons(sym("sar"), 63), cons(sym("shr"), 60), cons(sym("and"), 15)],
        [cons(sym("and"), -9223372036854775808), cons(sym("sar"), 59), cons(sym("shl"), 2)],
        [cons(sym("shl"), 32), cons(sym("sar"), 32), cons(sym("and"), 4294967295)],
        [cons(sym("shr"), 4), cons(sym("shl"), 8), cons(sym("sar"), 2), cons(sym("shr"), 1)],
        [cons(sym("and"), 1152921504606846975), cons(sym("shl"), 3), cons(sym("sar"), 1)],
        [cons(sym("sar"), 127), cons(sym("shl"), -1), cons(sym("shr"), 65)],
        [cons(sym("and"), 255), cons(sym("shl"), 56), cons(sym("sar"), 56)],
        [cons(sym("and"), 4095), cons(sym("shr"), 5), cons(sym("shl"), 58), cons(sym("sar"), 60)]
    ]

# Words, including sign and fixnum boundaries, fed to every self-test chain.
def xa_air_opt_kb_st_words():
    return [
        0,
        1,
        -1,
        7,
        8,
        -8,
        9,
        255,
        256,
        4095,
        4096,
        -4096,
        2147483647,
        -2147483648,
        576460752303423488,
        1152921504606846975,
        -1152921504606846976,
        4611686018427387904,
        -9223372036854775808,
        9223372036854775807,
        81985529216486895,
        -81985529216486895,
        3000,
        1234
    ]

# AIR-L fixtures: a masked read of a 16-byte constant table (folds), the same read able to reach the length
# (stays), a tagged `(fxshr (fxand x 4095) 6)` chain (two instructions), and a raw `(x << 61) >>a 61` sign
# extension (no exact form, left unchanged).
def xa_air_opt_kb_st_src():
    return ("(air-module kb_st (data kbs string \"0123456789abcdef\")\n" + "  (func kb_bce ((x val (fix))) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val (fix)))\n" + "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n" + "      (= (w i64) (l.val.bits x))\n" + "      (= (m i64) (l.and w (i 120)))\n" + "      (= (mv val) (l.fix.word m) (attr tag0 t))\n" + "      (= (i i64) (l.sar m (i 3)))\n" + "      (= (n i64) (l.load (type i64) s (i 6)))\n" + "      (= (c b1) (l.ult i n))\n" + "      (br c ok slow))\n" + "    (block ok ()\n" + "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n" + "      (= (z i64) (l.zext (type i64) b))\n" + "      (= (t3 i64) (l.shl z (i 3)))\n" + "      (= (r val) (l.fix.word t3) (attr tag0 t))\n" + "      (jump done r))\n" + "    (block slow ()\n" + "      (attrs cold)\n" + "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n" + "      (jump done q))\n" + "    (block done ((v val))\n" + "      (ret v)))\n" + xa_air_opt_kb_st_src2())

# Second half of the fixture module: the reachable-length read, the tagged chain and the raw sign extension.
def xa_air_opt_kb_st_src2():
    return ("  (func kb_edge ((x val (fix))) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val (fix)))\n" + "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n" + "      (= (w i64) (l.val.bits x))\n" + "      (= (m i64) (l.and w (i 128)))\n" + "      (= (mv val) (l.fix.word m) (attr tag0 t))\n" + "      (= (i i64) (l.sar m (i 3)))\n" + "      (= (n i64) (l.load (type i64) s (i 6)))\n" + "      (= (c b1) (l.ult i n))\n" + "      (br c ok slow))\n" + "    (block ok ()\n" + "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n" + "      (= (z i64) (l.zext (type i64) b))\n" + "      (= (t3 i64) (l.shl z (i 3)))\n" + "      (= (r val) (l.fix.word t3) (attr tag0 t))\n" + "      (jump done r))\n" + "    (block slow ()\n" + "      (attrs cold)\n" + "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n" + "      (jump done q))\n" + "    (block done ((v val))\n" + "      (ret v)))\n" + "  (func kb_chain ((x val (fix))) -> (val)\n" + "    (block entry ((x val (fix)))\n" + "      (= (w i64) (l.val.bits x))\n" + "      (= (a i64) (l.and w (i 32760)))\n" + "      (= (u i64) (l.sar a (i 3)))\n" + "      (= (s6 i64) (l.sar u (i 6)))\n" + "      (= (t3 i64) (l.shl s6 (i 3)))\n" + "      (= (r val) (l.fix.word t3) (attr tag0 t))\n" + "      (ret r)))\n" + "  (func kb_sext ((x i64)) -> (i64)\n" + "    (block entry ((x i64))\n" + "      (= (h i64) (l.shl x (i 61)))\n" + "      (= (g i64) (l.sar h (i 61)))\n" + "      (= (k i64) (l.and g (i 255)))\n" + "      (ret k)))\n" + xa_air_opt_kb_st_src3())

# Review fixtures: joins of different masks of one source (a select and a block parameter), a block whose only live
# entry is a back edge, an `h.case` target ahead of its `h.case`, a folded branch whose dead arm still reaches a
# join, and a right shift feeding an untagged `l.fix.word`.
def xa_air_opt_kb_st_src3():
    return ("  (func kb_sel ((x i64) (cond b1)) -> (i64)\n" + "    (block entry ((x i64) (cond b1))\n" + "      (= (a i64) (l.and x (i 15)))\n" + "      (= (b i64) (l.and x (i 240)))\n" + "      (= (p i64) (l.select cond a b))\n" + "      (= (s1 i64) (l.sar p (i 2)))\n" + "      (= (s2 i64) (l.sar s1 (i 2)))\n" + "      (= (r i64) (l.and s2 (i 15)))\n" + "      (ret r)))\n" + "  (func kb_join ((x i64) (cond b1)) -> (i64)\n" + "    (block entry ((x i64) (cond b1))\n" + "      (br cond lt rt))\n" + "    (block lt ()\n" + "      (= (a i64) (l.and x (i 15)))\n" + "      (jump jn a))\n" + "    (block rt ()\n" + "      (= (b i64) (l.and x (i 240)))\n" + "      (jump jn b))\n" + "    (block jn ((p i64))\n" + "      (= (s1 i64) (l.sar p (i 2)))\n" + "      (= (s2 i64) (l.sar s1 (i 2)))\n" + "      (= (r i64) (l.and s2 (i 15)))\n" + "      (ret r)))\n" + "  (func kb_irr ((x i64) (flag b1) (flag2 b1)) -> (i64)\n" + "    (attrs (effects div))\n" + "    (block entry ((x i64) (flag b1) (flag2 b1))\n" + "      (= (m i64) (l.and x (i 15)))\n" + "      (= (c b1) (l.gt m (i 15)))\n" + "      (br c (bb1 (i 0)) bb2))\n" + "    (block bb1 ((v i64))\n" + "      (br flag2 bb2 (join v)))\n" + "    (block bb2 ()\n" + "      (br flag (join (i 0)) (bb1 (i 999))))\n" + "    (block join ((p i64))\n" + "      (= (is0 b1) (l.eq p (i 0)))\n" + "      (= (res i64) (l.select is0 (i 111) (i 222)))\n" + "      (ret res)))\n" + xa_air_opt_kb_st_src4())

# Remaining review fixtures, then the 105-link chain whose mask leaves the fixnum range and the module end.
def xa_air_opt_kb_st_src4():
    return ("  (func kb_hcase ((x i64) (y val) (flag b1)) -> (i64)\n" + "    (attrs (effects trap div))\n" + "    (block entry ((x i64) (y val) (flag b1))\n" + "      (= (m i64) (l.and x (i 15)))\n" + "      (= (c b1) (l.gt m (i 15)))\n" + "      (br c dead_b (arm_blk (i 0))))\n" + "    (block dead_b ()\n" + "      (ret (i 0)))\n" + "    (block arm_blk ((v i64))\n" + "      (= (is0 b1) (l.eq v (i 0)))\n" + "      (= (res i64) (l.select is0 (i 111) (i 222)))\n" + "      (br flag case_blk (done res)))\n" + "    (block case_blk ()\n" + "      (= (rc val) (h.case y ((1 (arm_blk (i 999)))) (default (arm_blk (i 888)))))\n" + "      (ret (i 777)))\n" + "    (block done ((rv i64))\n" + "      (ret rv)))\n" + "  (func kb_dom ((x i64) (flag b1)) -> (i64)\n" + "    (block entry ((x i64) (flag b1))\n" + "      (= (m i64) (l.and x (i 15)))\n" + "      (= (c b1) (l.gt m (i 15)))\n" + "      (br flag s1 s2))\n" + "    (block s1 ()\n" + "      (= (u1 i64) (l.add x (i 3)))\n" + "      (jump mid u1))\n" + "    (block s2 ()\n" + "      (= (u2 i64) (l.add x (i 5)))\n" + "      (jump mid u2))\n" + "    (block mid ((u i64))\n" + "      (br c dead_arm live_arm))\n" + "    (block dead_arm ()\n" + "      (jump join u))\n" + "    (block live_arm ()\n" + "      (= (loc i64) (l.add u (i 1)))\n" + "      (= (a i64) (l.and loc (i 255)))\n" + "      (jump join a))\n" + "    (block join ((p i64))\n" + "      (= (q1 i64) (l.sar p (i 1)))\n" + "      (= (q2 i64) (l.sar q1 (i 1)))\n" + "      (= (r i64) (l.shl q2 (i 1)))\n" + "      (ret r)))\n" + "  (func kb_fixw ((x i64)) -> (val)\n" + "    (block entry ((x i64))\n" + "      (= (s1 i64) (l.shl x (i 6)))\n" + "      (= (s2 i64) (l.sar s1 (i 3)))\n" + "      (= (v val) (l.fix.word s2))\n" + "      (ret v)))\n" + "  (func kb_long ((x i64)) -> (i64)\n" + "    (block entry ((x i64))\n" + "      (= (a0 i64) (l.and x (i -9223372036854775808)))\n" + xa_air_opt_kb_st_long_links(1, 105, "") + "      (ret a104)))\n" + ")\n")

# Text of the chain links a<i>..a<n-1>, each masking its predecessor by -2^63, appended to acc.
def xa_air_opt_kb_st_long_links(i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_opt_kb_st_long_links(al_wrap((i + 1)), n, (acc + "      (= (a" + str(i) + " i64) (l.and a" + str(al_wrap((i - 1))) + " (i -9223372036854775808)))\n"))

# Number of instructions with opcode op in a function's blocks b..nb-1.
def xa_air_opt_kb_st_count_op(blocks, b: int, nb: int, op, acc: int) -> int:
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_opt_kb_st_count_op(blocks, al_wrap((b + 1)), nb, op, al_wrap((acc + xa_air_opt_kb_st_count_insts(insts, 0, al_len(insts), op, 0))))

# Number of instructions with opcode op in insts[i..n).
def xa_air_opt_kb_st_count_insts(insts: list[Any], i: int, n: int, op, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        return xa_air_opt_kb_st_count_insts(insts, al_wrap((i + 1)), n, op, (al_wrap((acc + 1)) if al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), op) else acc))

# Number of `op` instructions in function fname of module m (-1 when it is missing).
def xa_air_opt_kb_st_ops(m, fname, op) -> int:
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    if (fn is None):
        return -1
    else:
        bs = xa_air_fn_blocks(fn)
        return xa_air_opt_kb_st_count_op(bs, 0, al_len(bs), op, 0)

# Module m with xa-air-opt-kb-fn applied to every function, as the first AIR-L pass leaves it.
def xa_air_opt_kb_st_kb_mod(m):
    return xa_air_mk_mod(
        xa_air_mod_name(m),
        xa_air_mod_data(m),
        xa_air_opt_kb_st_kb_fns(xa_air_mod_funcs(m), None),
        xa_air_mod_attrs(m)
    )

# xa-air-opt-kb-fn over a function list.
def xa_air_opt_kb_st_kb_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_kb_st_kb_fns(tail(fns), cons(xa_air_opt_kb_fn(head(fns)), acc))

# Defining instruction of SSA value dn in function fname of module m, or nil.
def xa_air_opt_kb_st_def(m, fname, dn):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    if (fn is None):
        return None
    else:
        return xa_air_opt_l_kgf_def(dn, xa_air_fn_valtbl(fn), xa_air_fn_blocks(fn))

# True when the instruction defining dn in function fname reads only immediates (a comparison folded to a constant).
def xa_air_opt_kb_st_folded_p(m, fname, dn):
    ins = xa_air_opt_kb_st_def(m, fname, dn)
    args = (None if (ins is None) else xa_air_inst_args(ins))
    return (
        pairp(args) and
        (
            pairp(tail(args)) and
            (
                al_bool((not al_eq(xa_air_v_op_tag(head(args)), sym("var")))) and
                al_bool((not al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))))
            )
        )
    )

# True when an instruction of the block named bname in function fname reads SSA value vname.
def xa_air_opt_kb_st_blk_reads_p(m, fname, bname, vname):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    return (
        xa_air_opt_kb_st_blks_read_p(xa_air_fn_blocks(fn), 0, bname, vname)
        if (not (fn is None))
        else None
    )

# xa-air-opt-kb-st-blk-reads-p over blocks[b..].
def xa_air_opt_kb_st_blks_read_p(blocks: list[Any], b: int, bname, vname):
    if (b >= al_len(blocks)):
        return None
    elif al_equal(xa_air_blk_name(al_vec_ref(blocks, b)), bname):
        return xa_air_opt_kb_st_insts_read_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, vname)
    else:
        return xa_air_opt_kb_st_blks_read_p(blocks, al_wrap((b + 1)), bname, vname)

# True when some instruction of insts[i..] has the operand `(var vname)`.
def xa_air_opt_kb_st_insts_read_p(insts: list[Any], i: int, vname):
    if (i >= al_len(insts)):
        return None
    elif al_truthy(xa_air_opt_kb_st_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vname)):
        return True
    else:
        return xa_air_opt_kb_st_insts_read_p(insts, al_wrap((i + 1)), vname)

# True when the operand list args holds `(var vname)`.
def xa_air_opt_kb_st_has_var_p(args, vname):
    if (args is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(args)), vname)):
        return True
    else:
        return xa_air_opt_kb_st_has_var_p(tail(args), vname)

# Checks from the soundness review on the fixture module m0, its kb-only rewrite mk and its full AIR-L
# optimization m: joins of different masks keep their select or branch, back-edge and `h.case` targets are not
# folded, the kb-only module verifies (SSA dominance, no orphaned handler), no `tag0` is invented, an out-of-range
# mask is never emitted, and tagged plans keep an R1 fixnum witness.
def xa_air_opt_kb_st_review_checks(m0, mk, m):
    long0 = xa_air_opt_licm_st_find_fn(m0, "kb_long")
    fw = xa_air_opt_kb_st_def(mk, "kb_fixw", "v")
    am = map_put({}, "w", [None, 0, -8, None, None])
    am6 = map_put({}, "w", [None, 0, -512, None, None])
    return [
        xa_air_opt_kb_st_check(al_bool((not (head(xa_air_verify_mod(mk)) is None))), "kb-verify-after-kb"),
        xa_air_opt_kb_st_check(al_bool((xa_air_opt_kb_st_ops(m, "kb_sel", "l.select") >= 1)), "kb-select-join-kept"),
        xa_air_opt_kb_st_check(al_bool((not al_truthy(xa_air_opt_kb_st_blk_reads_p(mk, "kb_join", "jn", "x")))), "kb-param-join-kept"),
        xa_air_opt_kb_st_check(al_bool((not al_truthy(xa_air_opt_kb_st_folded_p(mk, "kb_irr", "is0")))), "kb-back-edge-target-live"),
        xa_air_opt_kb_st_check(al_bool((not al_truthy(xa_air_opt_kb_st_folded_p(mk, "kb_hcase", "is0")))), "kb-hcase-target-prescan"),
        xa_air_opt_kb_st_check((
            al_bool((not (fw is None))) and
            al_bool((not al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(fw), "tag0"))))
        ), "kb-no-invented-tag0"),
        xa_air_opt_kb_st_check((al_bool((not (long0 is None))) and al_eq(xa_air_opt_kb_fn(long0), long0)), "kb-no-nonfixnum-mask"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(["w", 3, -64, None, None], am6, None)), sym("sar-and")), "kb-tagged-sar-keeps-mask"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(["w", -2, -32, None, None], am, None)), sym("shl-and")), "kb-tagged-short-shl-keeps-mask"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(["w", 0, -8, None, None], am, None)), sym("and")), "kb-tagged-copy-needs-val-bits"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(["w", 0, -8, None, None], am, True)), sym("copy")), "kb-tagged-copy-of-val-bits"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(["w", -3, -64, None, None], am, None)), sym("shl")), "kb-tagged-shl3-witness"),
        xa_air_opt_kb_st_check(al_bool((xa_air_opt_kb_plan(["w", 1, -9223372036854775808, None, None], am, None) is None)), "kb-plan-rejects-nonfixnum")
    ]

# Known-bits self-test: abstract transfers agree with concrete words on every chain, the fixture module optimizes
# to the expected shapes, and both the fixture and the optimized module pass the AIR verifier; also runs the f64 and
# non-imm32 constant CSE self-tests. Returns the failing check names.
def xa_air_opt_kb_selftest():
    return append(
        xa_air_opt_kb_selftest_core(),
        append(xa_air_opt_kb_f64_selftest(), xa_air_opt_ci64_selftest())
    )

# Known-bits fixture checks of xa-air-opt-kb-selftest (transfer agreement, fixture rewrites, review checks).
def xa_air_opt_kb_selftest_core():
    tr = xa_air_opt_kb_st_chains(xa_air_opt_kb_st_chain_list(), xa_air_opt_kb_st_words(), None, xa_air_opt_kb_st_chains(xa_air_opt_kb_st_chain_list(), xa_air_opt_kb_st_words(), True, None))
    pr = xa_air_parse_str(xa_air_opt_kb_st_src())
    if al_truthy(xa_air_err_p(pr)):
        return cons("kb-parse", tr)
    else:
        m0 = tail(pr)
        or1 = xa_air_opt_l_mod(m0)
        m = (None if al_truthy(xa_air_err_p(or1)) else tail(or1))
        mk = xa_air_opt_kb_st_kb_mod(m0)
        sext0 = xa_air_opt_licm_st_find_fn(m0, "kb_sext")
        if (m is None):
            return cons("kb-opt", tr)
        else:
            return xa_air_opt_licm_st_fails(
                append(
                    tr,
                    [
                        xa_air_opt_kb_st_check(al_bool((not (head(xa_air_verify_mod(m0)) is None))), "kb-fixture-verify"),
                        xa_air_opt_kb_st_check(al_bool((not (head(xa_air_verify_mod(m)) is None))), "kb-out-verify"),
                        xa_air_opt_kb_st_check(al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "kb_bce", "l.ult"), 0)), "kb-bce-folds"),
                        xa_air_opt_kb_st_check(al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "kb_bce", "call.rt"), 0)), "kb-bce-cold-gone"),
                        xa_air_opt_kb_st_check(al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "kb_edge", "l.ult"), 1)), "kb-edge-check-stays"),
                        xa_air_opt_kb_st_check(al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "kb_edge", "call.rt"), 1)), "kb-edge-cold-stays"),
                        xa_air_opt_kb_st_check((
                            al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "kb_chain", "l.sar"), 1)) and
                            (
                                al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "kb_chain", "l.and"), 1)) and
                                al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "kb_chain", "l.shl"), 0))
                            )
                        ), "kb-chain-two-ops"),
                        xa_air_opt_kb_st_check((al_bool((not (sext0 is None))) and al_eq(xa_air_opt_kb_fn(sext0), sext0)), "kb-sext-unchanged")
                    ],
                    xa_air_opt_kb_st_review_checks(m0, mk, m)
                ),
                None
            )

# Bitwise XOR of two signed 64-bit integers using BigInt-safe 64-bit two's-complement wrap.
def xa_air_opt_l_xor64(a, b):
    if (al_truthy(xa_air_l_fixnum_fits(a)) and al_truthy(xa_air_l_fixnum_fits(b))):
        return (a ^ b)
    else:
        return xa_air_opt_kb_wrap((xa_air_opt_kb_or(a, b) - xa_air_opt_kb_and(a, b)))

# Evaluates 64-bit bitwise/shift constant folds for operands outside 61-bit fixnums (or shifts > 60).
def xa_air_opt_l_eval_bin64(opstr, a, b):
    if (not (al_truthy(xa_air_opt_kb_word_p(a)) and al_truthy(xa_air_opt_kb_word_p(b)))):
        return None
    elif al_equal(opstr, "l.and"):
        return cons(True, xa_air_opt_kb_and(a, b))
    elif al_equal(opstr, "l.or"):
        return cons(True, xa_air_opt_kb_or(a, b))
    elif al_equal(opstr, "l.xor"):
        return cons(True, xa_air_opt_l_xor64(a, b))
    elif al_equal(opstr, "l.shl"):
        return cons(True, xa_air_opt_kb_shl(a, xa_air_opt_kb_shcount(b)))
    elif al_equal(opstr, "l.shr"):
        return cons(True, xa_air_opt_kb_shr(a, xa_air_opt_kb_shcount(b)))
    elif al_equal(opstr, "l.sar"):
        return cons(True, xa_air_opt_kb_sar(a, xa_air_opt_kb_shcount(b)))
    else:
        return xa_air_opt_r2_eval_bin64_arith(opstr, a, b)

# Records extra defining shapes (`not`, `shl1`, `shr`, `sar`, `or`, `or-imm`, `and-imm`, `xor-imm`) into `def-m`.
def xa_air_opt_l_sr_record_bit_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl):
    if (al_equal(opstr, "l.shl") and
        (not (ca is None)) and
        al_num_eq(tail(ca), 1) and
        al_eq(xa_air_v_op_tag(a1), sym("var"))):
        return map_put(def_m, d0, [sym("shl1"), a1])
    elif ((al_equal(opstr, "l.shl") or al_equal(opstr, "l.shr") or al_equal(opstr, "l.sar")) and
        (not (cb is None)) and
        al_truthy(xa_air_opt_kb_word_p(tail(cb))) and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        al_equal(str(xa_air_v_op_type(a0, valtbl)), "i64")):
        return map_put(def_m, d0, [
            (sym("shl") if al_equal(opstr, "l.shl") else (sym("shr") if al_equal(opstr, "l.shr") else sym("sar"))),
            a0,
            xa_air_opt_kb_shcount(tail(cb))
        ])
    elif (al_equal(opstr, "l.xor") and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        (not (cb is None)) and
        al_num_eq(tail(cb), -1)):
        return map_put(def_m, d0, [sym("not"), a0])
    elif (al_equal(opstr, "l.xor") and
        al_eq(xa_air_v_op_tag(a1), sym("var")) and
        (not (ca is None)) and
        al_num_eq(tail(ca), -1)):
        return map_put(def_m, d0, [sym("not"), a1])
    elif ((al_equal(opstr, "l.or") or al_equal(opstr, "l.and") or al_equal(opstr, "l.xor")) and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        (not (cb is None)) and
        al_truthy(xa_air_opt_kb_word_p(tail(cb))) and
        al_equal(str(xa_air_v_op_type(a0, valtbl)), "i64")):
        return map_put(def_m, d0, [
            (sym("or-imm") if al_equal(opstr, "l.or") else (sym("and-imm") if al_equal(opstr, "l.and") else sym("xor-imm"))),
            a0,
            tail(cb)
        ])
    elif ((al_equal(opstr, "l.or") or al_equal(opstr, "l.and") or al_equal(opstr, "l.xor")) and
        al_eq(xa_air_v_op_tag(a1), sym("var")) and
        (not (ca is None)) and
        al_truthy(xa_air_opt_kb_word_p(tail(ca))) and
        al_equal(str(xa_air_v_op_type(a1, valtbl)), "i64")):
        return map_put(def_m, d0, [
            (sym("or-imm") if al_equal(opstr, "l.or") else (sym("and-imm") if al_equal(opstr, "l.and") else sym("xor-imm"))),
            a1,
            tail(ca)
        ])
    elif (al_equal(opstr, "l.or") and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        al_eq(xa_air_v_op_tag(a1), sym("var")) and
        al_equal(str(xa_air_v_op_type(a0, valtbl)), "i64") and
        al_equal(str(xa_air_v_op_type(a1, valtbl)), "i64")):
        return map_put(def_m, d0, [sym("or"), a0, a1])
    else:
        return xa_air_opt_r2_rec_mul_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl)

# Matches associative constant folds for `l.or`/`l.and`/`l.xor`, chained constant shifts, and `(a | b) & mask`
# where `b` has no bits in `mask`. Returns `(kind opnd val)` with kind in `'const`, `'copy`, or `'bin`, else nil.
def xa_air_opt_l_match_bit_reassoc(opstr, a0, a1, ca, cb, def_m, tag0_m):
    var_first = (
        (xa_air_opt_kb_word_p(tail(cb)) if (not (cb is None)) else None)
        if al_eq(xa_air_v_op_tag(a0), sym("var"))
        else None
    )
    var_second = (
        (
            (xa_air_opt_kb_word_p(tail(ca)) if (not (ca is None)) else None)
            if al_eq(xa_air_v_op_tag(a1), sym("var"))
            else None
        )
        if (not al_truthy(var_first))
        else None
    )
    vop = (a0 if al_truthy(var_first) else (a1 if al_truthy(var_second) else None))
    k2 = (tail(cb) if al_truthy(var_first) else (tail(ca) if al_truthy(var_second) else None))
    dv = (None if (vop is None) else def_m.get(xa_air_v_op_arg1(vop)))
    if (dv is None):
        return None
    elif (al_equal(opstr, "l.or") and al_eq(head(dv), sym("or-imm"))):
        c = xa_air_opt_kb_or(nth(2, dv), k2)
        if al_num_eq(c, -1):
            return [sym("const"), None, -1]
        elif al_num_eq(c, 0):
            return [sym("copy"), nth(1, dv), 0]
        else:
            return [sym("bin"), nth(1, dv), c]
    elif (al_equal(opstr, "l.and") and al_eq(head(dv), sym("and-imm"))):
        c = xa_air_opt_kb_and(nth(2, dv), k2)
        if al_num_eq(c, 0):
            return [sym("const"), None, 0]
        elif al_num_eq(c, -1):
            return [sym("copy"), nth(1, dv), 0]
        else:
            return [sym("bin"), nth(1, dv), c]
    elif (al_equal(opstr, "l.xor") and al_eq(head(dv), sym("xor-imm"))):
        c = xa_air_opt_l_xor64(nth(2, dv), k2)
        if al_num_eq(c, 0):
            return [sym("copy"), nth(1, dv), 0]
        else:
            return [sym("bin"), nth(1, dv), c]
    elif (al_equal(opstr, "l.and") and
        al_eq(head(dv), sym("or-imm")) and
        al_num_eq(xa_air_opt_kb_and(nth(2, dv), k2), 0)):
        return [sym("bin"), nth(1, dv), k2]
    elif (al_equal(opstr, "l.and") and al_eq(head(dv), sym("or")) and (k2 >= 0) and (k2 <= 7)):
        if al_truthy(xa_air_opt_l_op_tag0_p(nth(2, dv), tag0_m)):
            return [sym("bin"), nth(1, dv), k2]
        elif al_truthy(xa_air_opt_l_op_tag0_p(nth(1, dv), tag0_m)):
            return [sym("bin"), nth(2, dv), k2]
        else:
            return None
    elif (al_truthy(var_first) and al_equal(opstr, "l.shr") and al_eq(head(dv), sym("shr"))):
        s = al_wrap((nth(2, dv) + xa_air_opt_kb_shcount(k2)))
        if (s >= 64):
            return [sym("const"), None, 0]
        else:
            return [sym("bin"), nth(1, dv), s]
    elif (al_truthy(var_first) and al_equal(opstr, "l.shl") and al_eq(head(dv), sym("shl"))):
        s = al_wrap((nth(2, dv) + xa_air_opt_kb_shcount(k2)))
        if (s >= 64):
            return [sym("const"), None, 0]
        else:
            return [sym("bin"), nth(1, dv), s]
    elif (al_truthy(var_first) and al_equal(opstr, "l.sar") and al_eq(head(dv), sym("sar"))):
        s = al_wrap((nth(2, dv) + xa_air_opt_kb_shcount(k2)))
        return [sym("bin"), nth(1, dv), (63 if (s >= 64) else s)]
    else:
        return None

# Checks whether `s-op` computes `(l.shl 1 (l.ctz (l.not w-name)))` in `def-m`.
# local
def xa_air_opt_l_ctz_set0_p(s_op, w_name, def_m):
    if (not al_eq(xa_air_v_op_tag(s_op), sym("var"))):
        return None
    else:
        ds = def_m.get(xa_air_v_op_arg1(s_op))
        if (pairp(ds) and al_eq(head(ds), sym("shl1")) and al_eq(xa_air_v_op_tag(nth(1, ds)), sym("var"))):
            dc = def_m.get(xa_air_v_op_arg1(nth(1, ds)))
            if (pairp(dc) and al_eq(head(dc), sym("ctz")) and al_eq(xa_air_v_op_tag(nth(1, dc)), sym("var"))):
                dn = def_m.get(xa_air_v_op_arg1(nth(1, dc)))
                return (
                    pairp(dn) and
                    (
                        al_eq(head(dn), sym("not")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, dn)), sym("var")) and
                            al_equal(xa_air_v_op_arg1(nth(1, dn)), w_name)
                        )
                    )
                )
            else:
                return None
        else:
            return None

# Checks whether `m-op` computes `(l.not (l.shl 1 (l.ctz w-name)))` in `def-m`.
# local
def xa_air_opt_l_ctz_clr1_p(m_op, w_name, def_m):
    if (not al_eq(xa_air_v_op_tag(m_op), sym("var"))):
        return None
    else:
        dm = def_m.get(xa_air_v_op_arg1(m_op))
        if (pairp(dm) and al_eq(head(dm), sym("not")) and al_eq(xa_air_v_op_tag(nth(1, dm)), sym("var"))):
            ds = def_m.get(xa_air_v_op_arg1(nth(1, dm)))
            if (pairp(ds) and al_eq(head(ds), sym("shl1")) and al_eq(xa_air_v_op_tag(nth(1, ds)), sym("var"))):
                dc = def_m.get(xa_air_v_op_arg1(nth(1, ds)))
                return (
                    pairp(dc) and
                    (
                        al_eq(head(dc), sym("ctz")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, dc)), sym("var")) and
                            al_equal(xa_air_v_op_arg1(nth(1, dc)), w_name)
                        )
                    )
                )
            else:
                return None
        else:
            return None

# Matches exact 64-bit bit-twiddling identities:
#   `w | (1 << ctz(~w))` -> `('set-low0 . w)` (`w | (w + 1)`),
#   `w & ~(1 << ctz(w))` -> `('clr-low1 . w)` (`w & (w - 1)`).
def xa_air_opt_l_match_ctz_bit(opstr, a0, a1, def_m, valtbl):
    if (not (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_eq(xa_air_v_op_tag(a1), sym("var")))):
        return None
    else:
        v0 = xa_air_v_op_arg1(a0)
        v1 = xa_air_v_op_arg1(a1)
        if al_equal(opstr, "l.or"):
            if (al_equal(str(xa_air_v_op_type(a0, valtbl)), "i64") and
                al_truthy(xa_air_opt_l_ctz_set0_p(a1, v0, def_m))):
                return cons(sym("set-low0"), a0)
            elif (al_equal(str(xa_air_v_op_type(a1, valtbl)), "i64") and
                al_truthy(xa_air_opt_l_ctz_set0_p(a0, v1, def_m))):
                return cons(sym("set-low0"), a1)
            else:
                return None
        elif al_equal(opstr, "l.and"):
            if (al_equal(str(xa_air_v_op_type(a0, valtbl)), "i64") and
                al_truthy(xa_air_opt_l_ctz_clr1_p(a1, v0, def_m))):
                return cons(sym("clr-low1"), a0)
            elif (al_equal(str(xa_air_v_op_type(a1, valtbl)), "i64") and
                al_truthy(xa_air_opt_l_ctz_clr1_p(a0, v1, def_m))):
                return cons(sym("clr-low1"), a1)
            else:
                return None
        else:
            return None

# True when `op` is a pure `i64` arithmetic/bitwise/compare op whose non-imm32 `imm-i` operands can be CSE'd.
# local
def xa_air_opt_ci64_op_p(op):
    return (
        True
        if al_equal(op, "l.and")
        else (
            True
            if al_equal(op, "l.or")
            else (
                True
                if al_equal(op, "l.xor")
                else (
                    True
                    if al_equal(op, "l.add")
                    else (
                        True
                        if al_equal(op, "l.sub")
                        else (True if al_equal(op, "l.mul") else xa_air_opt_l_cmp_op_p(op))
                    )
                )
            )
        )
    )

# True when `opnd` is a signed 64-bit `imm-i` outside signed 32-bit range (requiring `movabs`/`mov r32` load).
# local
def xa_air_opt_ci64_big_imm_p(opnd):
    return (
        (
            lambda k:
                (
                    (al_bool((k < -2147483648)) or al_bool((k > 2147483647)))
                    if al_truthy(xa_air_opt_kb_word_p(k))
                    else None
                )
        )(xa_air_v_op_arg1(opnd))
        if al_eq(xa_air_v_op_tag(opnd), sym("imm-i"))
        else None
    )

# xa-air-opt-ci64-big-imm-p except the free `l.and` mask 0xffffffff (x86-64 `mov r32, r32`): sharing adds spills.
# local
def xa_air_opt_ci64_imm_p(opnd, op):
    return (
        al_bool((not (al_equal(op, "l.and") and al_num_eq(xa_air_v_op_arg1(opnd), 4294967295))))
        if al_truthy(xa_air_opt_ci64_big_imm_p(opnd))
        else None
    )

# True when instruction `ins` is an eligible `i64` binop/cmp (excluding constant-form `l.add imm 0`).
# local
def xa_air_opt_ci64_inst_ok_p(ins, valtbl):
    op = str(xa_air_inst_op(ins))
    dsts = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    True
                                    if al_equal(str(xa_air_v_dst_type(head(dsts))), "i64")
                                    else (
                                        (
                                            xa_air_opt_l_dp_i64_op_p(nth(1, args), valtbl)
                                            if al_truthy(xa_air_opt_l_dp_i64_op_p(head(args), valtbl))
                                            else None
                                        )
                                        if al_equal(str(xa_air_v_dst_type(head(dsts))), "b1")
                                        else None
                                    )
                                )
                                if (not (al_equal(op, "l.add") and al_equal(nth(1, args), [sym("imm-i"), 0])))
                                else None
                            )
                            if al_truthy(xa_air_opt_ci64_op_p(op))
                            else None
                        )
                        if (tail(tail(args)) is None)
                        else None
                    )
                    if pairp(tail(args))
                    else None
                )
                if pairp(args)
                else None
            )
            if (tail(dsts) is None)
            else None
        )
        if pairp(dsts)
        else None
    )

# Counts non-imm32 `imm-i` occurrences across eligible instructions of a block into `(cnt-m . ord-rev)`.
# local
def xa_air_opt_ci64_count(insts: list[Any], i: int, n: int, valtbl, cnt_m, ord_rev):
    if (i >= n):
        return cons(cnt_m, reverse(ord_rev))
    else:
        ins = al_vec_ref(insts, i)
        if (not al_truthy(xa_air_opt_ci64_inst_ok_p(ins, valtbl))):
            return xa_air_opt_ci64_count(insts, al_wrap((i + 1)), n, valtbl, cnt_m, ord_rev)
        else:
            args = xa_air_inst_args(ins)
            a0 = head(args)
            a1 = nth(1, args)
            r1 = (
                (
                    lambda k:
                        (
                            lambda c:
                                cons(
                                    map_put(cnt_m, k, al_wrap(((0 if (c is None) else c) + 1))),
                                    (cons(k, ord_rev) if (c is None) else ord_rev)
                                )
                        )(cnt_m.get(k))
                )(xa_air_v_op_arg1(a0))
                if al_truthy(xa_air_opt_ci64_imm_p(a0, str(xa_air_inst_op(ins))))
                else cons(cnt_m, ord_rev)
            )
            r2 = (
                (
                    lambda k:
                        (
                            lambda c:
                                cons(
                                    map_put(head(r1), k, al_wrap(((0 if (c is None) else c) + 1))),
                                    (cons(k, tail(r1)) if (c is None) else tail(r1))
                                )
                        )(head(r1).get(k))
                )(xa_air_v_op_arg1(a1))
                if al_truthy(xa_air_opt_ci64_imm_p(a1, str(xa_air_inst_op(ins))))
                else r1
            )
            return xa_air_opt_ci64_count(insts, al_wrap((i + 1)), n, valtbl, head(r2), tail(r2))

# Selects up to `lim` non-imm32 constants occurring >= 2 times in a block, mapping `k -> fresh-var`.
# local
def xa_air_opt_ci64_pick(ks, cnt_m, valtbl, id, lim: int, km):
    if ((ks is None) or (lim <= 0)):
        return cons(km, id)
    else:
        k = head(ks)
        c = cnt_m.get(k)
        if ((not (c is None)) and (c >= 2)):
            fr = xa_air_opt_fresh_var("_c64_", id, valtbl)
            return xa_air_opt_ci64_pick(tail(ks), cnt_m, valtbl, tail(fr), al_wrap((lim - 1)), map_put(km, k, head(fr)))
        else:
            return xa_air_opt_ci64_pick(tail(ks), cnt_m, valtbl, id, lim, km)

# Rewrites the instructions `insts[i..n)` onto `acc` (reversed), materializing each chosen constant right before its
# first use.
# local
def xa_air_opt_ci64_rw_insts(insts: list[Any], i: int, n: int, valtbl, km, emitted, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        if (not al_truthy(xa_air_opt_ci64_inst_ok_p(ins, valtbl))):
            return xa_air_opt_ci64_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, emitted, cons(ins, acc))
        else:
            args = xa_air_inst_args(ins)
            a0 = head(args)
            a1 = nth(1, args)
            v0 = (
                km.get(xa_air_v_op_arg1(a0))
                if al_truthy(xa_air_opt_ci64_imm_p(a0, str(xa_air_inst_op(ins))))
                else None
            )
            v1 = (
                km.get(xa_air_v_op_arg1(a1))
                if al_truthy(xa_air_opt_ci64_imm_p(a1, str(xa_air_inst_op(ins))))
                else None
            )
            acc0 = (
                cons(
                    xa_air_mk_inst([[v0, "i64"]], "l.add", [a0, [sym("imm-i"), 0]], None, xa_air_inst_src(ins), None),
                    acc
                )
                if ((not (v0 is None)) and (not (v0 in emitted)))
                else acc
            )
            em0 = (map_put(emitted, v0, True) if (not (v0 is None)) else emitted)
            acc1 = (
                cons(
                    xa_air_mk_inst([[v1, "i64"]], "l.add", [a1, [sym("imm-i"), 0]], None, xa_air_inst_src(ins), None),
                    acc0
                )
                if ((not (v1 is None)) and (not (v1 in em0)))
                else acc0
            )
            em1 = (map_put(em0, v1, True) if (not (v1 is None)) else em0)
            nins = (
                ins
                if ((v0 is None) and (v1 is None))
                else xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    [(a0 if (v0 is None) else [sym("var"), v0]), (a1 if (v1 is None) else [sym("var"), v1])],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            )
            return xa_air_opt_ci64_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, em1, cons(nins, acc1))

# True when `ins` ends a constant-sharing run: a call, an allocation, a barrier store or a region/safepoint AIR-H op
# (xa-air-l-r1w-call-ins-p, except the code-free `h.const` and `h.refine`). A shared constant live across one would
# take a callee-saved register or a spill and reload, which cost more than a second `movabs`, and alien-ir-verify
# treats a raw spill slot left unscanned across a GC call as stale, so an `l.and` by a constant reloaded there no
# longer proves the `tag0` of the fixnum it builds (R1 at a later GC root count).
# local
def xa_air_opt_ci64_barrier_p(ins):
    o = str(xa_air_inst_op(ins))
    return (
        (xa_air_l_r1w_call_ins_p(ins) if (not al_equal(o, "h.refine")) else None)
        if (not al_equal(o, "h.const"))
        else None
    )

# Index of the first instruction of `insts[i..n)` that ends a constant-sharing run (xa-air-opt-ci64-barrier-p), or `n`.
# local
def xa_air_opt_ci64_run_end(insts: list[Any], i: int, n: int) -> int:
    if (i >= n):
        return n
    elif al_truthy(xa_air_opt_ci64_barrier_p(al_vec_ref(insts, i))):
        return i
    else:
        return xa_air_opt_ci64_run_end(insts, al_wrap((i + 1)), n)

# Rewrites `insts[i..n)` onto `acc` (reversed) one barrier-free run at a time, each run sharing only its own repeated
# constants (at most 2, xa-air-opt-ci64-pick) and each barrier copied unchanged: `(acc id changed)`.
# local
def xa_air_opt_ci64_runs(insts: list[Any], i: int, n: int, valtbl, id, acc, chg):
    if (i >= n):
        return [acc, id, chg]
    else:
        e = xa_air_opt_ci64_run_end(insts, i, n)
        cr = xa_air_opt_ci64_count(insts, i, e, valtbl, {}, None)
        pr = xa_air_opt_ci64_pick(tail(cr), head(cr), valtbl, id, 2, {})
        km = head(pr)
        acc1 = xa_air_opt_ci64_rw_insts(insts, i, e, valtbl, km, {}, acc)
        return xa_air_opt_ci64_runs(insts, al_wrap((e + 1)), n, valtbl, tail(pr), (cons(al_vec_ref(insts, e), acc1) if (e < n) else acc1), (chg if al_truthy(chg) else al_bool((al_len(km) > 0))))

# True when some constant of `ks` occurs at least twice in `cnt-m` (xa-air-opt-ci64-count), so a run may share it.
# local
def xa_air_opt_ci64_rep_p(ks, cnt_m):
    if (ks is None):
        return None
    elif (cnt_m.get(head(ks)) >= 2):
        return True
    else:
        return xa_air_opt_ci64_rep_p(tail(ks), cnt_m)

# Zero-alloc pre-check: true when `insts` contains at least 2 non-imm32 `imm-i` operands (needed for intra-block CSE).
# local
def xa_air_opt_ci64_has2_p(insts: list[Any], i: int, n: int, seen: int) -> bool:
    if (seen >= 2):
        return True
    elif (i >= n):
        return None
    else:
        args = xa_air_inst_args(al_vec_ref(insts, i))
        s1 = (
            al_wrap((seen + al_wrap(((1 if al_truthy(xa_air_opt_ci64_big_imm_p(head(args))) else 0) + (1 if al_truthy(xa_air_opt_ci64_big_imm_p(head(tail(args)))) else 0)))))
            if (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None))
            else seen
        )
        return xa_air_opt_ci64_has2_p(insts, al_wrap((i + 1)), n, s1)

# Copies unchanged blocks `0..end-1` in reverse onto `acc` on the first edited block in `xa-air-opt-ci64-blks`.
# local
def xa_air_opt_ci64_blk_pfx(blocks: list[Any], i: int, end: int, acc):
    if (i >= end):
        return acc
    else:
        return xa_air_opt_ci64_blk_pfx(blocks, al_wrap((i + 1)), end, cons(al_vec_ref(blocks, i), acc))

# Walks blocks `b..nb-1` materializing the non-imm32 `imm-i` constants repeated within one barrier-free run of a
# block (xa-air-opt-ci64-runs), skipping map/list allocations on blocks without at least two big immediates.
# local
def xa_air_opt_ci64_blks(blocks: list[Any], b: int, nb: int, valtbl, id, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ni = al_len(insts)
        r = (
            None
            if ((ni < 2) or (not al_truthy(xa_air_opt_ci64_has2_p(insts, 0, ni, 0))))
            else (
                lambda cr:
                    (
                        xa_air_opt_ci64_runs(insts, 0, ni, valtbl, id, None, None)
                        if al_truthy(xa_air_opt_ci64_rep_p(tail(cr), head(cr)))
                        else None
                    )
            )(xa_air_opt_ci64_count(insts, 0, ni, valtbl, {}, None))
        )
        if ((r is None) or (not al_truthy(nth(2, r)))):
            return xa_air_opt_ci64_blks(blocks, al_wrap((b + 1)), nb, valtbl, (id if (r is None) else nth(1, r)), (cons(blk, acc) if al_truthy(chg) else acc), chg)
        else:
            pfx = (acc if al_truthy(chg) else xa_air_opt_ci64_blk_pfx(blocks, 0, b, None))
            return xa_air_opt_ci64_blks(blocks, al_wrap((b + 1)), nb, valtbl, nth(1, r), cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(reverse(nth(0, r))),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                pfx
            ), True)

# Intra-block CSE for non-imm32 64-bit `imm-i` constants repeated between two calls or safepoints (max 2 per run,
# xa-air-opt-ci64-barrier-p), avoiding repeated `movabs` without keeping a constant live across a call.
def xa_air_opt_l_cse_imm64_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if al_num_eq(nb, 0):
        return fn
    else:
        r = xa_air_opt_ci64_blks(blocks, 0, nb, xa_air_fn_valtbl(fn), 0, None, None)
        if (tail(r) is None):
            return fn
        else:
            return xa_air_opt_rebuild_fn_bi(fn, head(r), xa_air_fn_blkidx(fn))

# AIR-L fixture of xa-air-opt-l-cse-imm64-fn: `ci_run` masks two words by 0x7FFFFFFF8 with no call between (one shared
# constant), `ci_call` masks before and after a call, `ci_zx` masks by 0xffffffff (each use keeps its immediate).
def xa_air_opt_ci64_st_src():
    return ("(air-module ci64_st\n" + "  (func ci_run ((x val (fix)) (y val (fix))) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val (fix)) (y val (fix)))\n" + "      (= (w i64) (l.val.bits x))\n" + "      (= (u i64) (l.val.bits y))\n" + "      (= (a i64) (l.and w (i 34359738360)))\n" + "      (= (b i64) (l.and u (i 34359738360)))\n" + "      (= (c i64) (l.or a b))\n" + "      (= (r val) (l.fix.word c) (attr tag0 t))\n" + "      (ret r)))\n" + "  (func ci_call ((x val (fix))) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val (fix)))\n" + "      (= (w i64) (l.val.bits x))\n" + "      (= (a i64) (l.and w (i 34359738360)))\n" + "      (= (q val) (call (sym ci_run) x x))\n" + "      (= (k i64) (l.val.bits q))\n" + "      (= (b i64) (l.and k (i 34359738360)))\n" + "      (= (c i64) (l.or a b))\n" + "      (= (r val) (l.fix.word c) (attr tag0 t))\n" + "      (ret r)))\n" + "  (func ci_zx ((x i64) (y i64)) -> (i64) (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x i64) (y i64)) (= (a i64) (l.and x (i 4294967295))) (= (b i64) (l.and y (i 4294967295)))\n" + "      (= (c i64) (l.or a b)) (ret c))))\n")

# xa-air-opt-l-cse-imm64-fn over a function list.
def xa_air_opt_ci64_st_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_ci64_st_fns(tail(fns), cons(xa_air_opt_l_cse_imm64_fn(head(fns)), acc))

# Non-imm32 constant CSE self-test: the call-free pair shares one materialized constant, the pair split by a call
# and the 0xffffffff masks share none, and the rewritten module verifies. Returns the failing check names.
def xa_air_opt_ci64_selftest():
    pr = xa_air_parse_str(xa_air_opt_ci64_st_src())
    if al_truthy(xa_air_err_p(pr)):
        return ["ci64-parse"]
    else:
        m0 = tail(pr)
        m = xa_air_mk_mod(
            xa_air_mod_name(m0),
            xa_air_mod_data(m0),
            xa_air_opt_ci64_st_fns(xa_air_mod_funcs(m0), None),
            xa_air_mod_attrs(m0)
        )
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_kb_st_check(al_bool((not (head(xa_air_verify_mod(m)) is None))), "ci64-out-verify"),
                xa_air_opt_kb_st_check(al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "ci_run", "l.add"), 1)), "ci64-call-free-pair-shared"),
                xa_air_opt_kb_st_check(al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "ci_call", "l.add"), 0)), "ci64-no-constant-across-call"),
                xa_air_opt_kb_st_check(al_bool(al_num_eq(xa_air_opt_kb_st_ops(m, "ci_zx", "l.add"), 0)), "ci64-zext32-mask-not-shared")
            ],
            None
        )

# Collects entry-block `i64` parameter names into a map.
# local
def xa_air_opt_us_entry_i64(params, m):
    if (params is None):
        return m
    else:
        p = head(params)
        return xa_air_opt_us_entry_i64(tail(params), (
            map_put(m, xa_air_v_param_name(p), True)
            if al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(p), "i64"))
            else m
        ))

# Returns `(v . k)` when block `blk` tests `(l.lt (var v) (imm-i k))` (`v` in `e64`, `1 <= k <= 4096`) in its `br`, else nil.
# local
def xa_air_opt_us_blk_guard(blk, e64):
    tm = xa_air_blk_term(blk)
    if (not ((not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "br") and
        pairp(xa_air_term_args(tm)) and
        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("var")))):
        return None
    else:
        cn = xa_air_v_op_arg1(head(xa_air_term_args(tm)))
        insts = xa_air_blk_insts(blk)
        return xa_air_opt_us_find_lt(insts, al_wrap((al_len(insts) - 1)), cn, e64)

# Scans block `insts` backwards for `(= (cn b1) (l.lt (var v) (imm-i k)))` with `v` in `e64` and `1 <= k <= 4096`.
# local
def xa_air_opt_us_find_lt(insts: list[Any], i: int, cn, e64):
    if (i < 0):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and (tail(ds) is None) and al_equal(xa_air_v_dst_name(head(ds)), cn)):
            args = xa_air_inst_args(ins)
            if (al_equal(str(xa_air_inst_op(ins)), "l.lt") and
                pairp(args) and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                (xa_air_v_op_arg1(head(args)) in e64) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
                k = xa_air_v_op_arg1(nth(1, args))
                if (numberp(k) and (not f64p(k)) and (k >= 1) and (k <= 4096)):
                    return cons(xa_air_v_op_arg1(head(args)), k)
                else:
                    return None
            else:
                return None
        else:
            return xa_air_opt_us_find_lt(insts, al_wrap((i - 1)), cn, e64)

# Scans blocks `b..nb-1` validating no `handler`/`switch`/`h.case`/`h.catch.enter` and grouping `(v . k)` guard sites.
# local
def xa_air_opt_us_scan(blocks: list[Any], b: int, nb: int, e64, grp, ord):
    if (b >= nb):
        return cons(grp, reverse(ord))
    else:
        blk = al_vec_ref(blocks, b)
        attrs = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (al_truthy(xa_air_opt_tags_has_p(attrs, "handler")) or
            al_equal(top, "switch") or
            al_truthy(xa_air_opt_us_has_abn_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk))))):
            return None
        else:
            g = (
                None
                if (al_num_eq(b, 0) or al_truthy(xa_air_opt_tags_has_p(attrs, "cold")))
                else xa_air_opt_us_blk_guard(blk, e64)
            )
            if (g is None):
                return xa_air_opt_us_scan(blocks, al_wrap((b + 1)), nb, e64, grp, ord)
            else:
                key = (head(g) + ":" + str(tail(g)))
                prev = grp.get(key)
                return xa_air_opt_us_scan(blocks, al_wrap((b + 1)), nb, e64, map_put(grp, key, ([head(g), tail(g), [b]] if (prev is None) else [head(g), tail(g), cons(b, nth(2, prev))])), (cons(key, ord) if (prev is None) else ord))

# True when any instruction in `insts[i..n)` is `h.case`/`h.catch.enter`, volatile/fence I/O, or carries facts.
# local
def xa_air_opt_us_has_abn_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        if (al_equal(op, "h.case") or
            al_equal(op, "h.catch.enter") or
            al_equal(op, "l.load.vol") or
            al_equal(op, "l.store.vol") or
            al_equal(op, "l.fence") or
            (not (xa_air_inst_facts(ins) is None))):
            return True
        else:
            return xa_air_opt_us_has_abn_p(insts, al_wrap((i + 1)), n)

# First candidate `(v k bids)` from `ks` appearing in >= 2 non-cold blocks, else nil.
# local
def xa_air_opt_us_pick(ks, grp):
    if (ks is None):
        return None
    else:
        ent = grp.get(head(ks))
        if ((not (ent is None)) and pairp(tail(nth(2, ent)))):
            return ent
        else:
            return xa_air_opt_us_pick(tail(ks), grp)

# Lowest common dominator of two blocks `a` and `b` using `idom` and `rpo-pos`.
# local
def xa_air_opt_us_lca2(a: int, b: int, idom, rpo_pos, fuel: int) -> int:
    if al_num_eq(a, b):
        return a
    elif (fuel <= 0):
        return 0
    else:
        ra = xa_air_opt_rn_get(rpo_pos, a)
        rb = xa_air_opt_rn_get(rpo_pos, b)
        if ((ra is None) or (rb is None)):
            return 0
        elif (ra > rb):
            pa = idom.get(a)
            if ((pa is None) or al_num_eq(pa, a)):
                return 0
            else:
                return xa_air_opt_us_lca2(pa, b, idom, rpo_pos, al_wrap((fuel - 1)))
        else:
            pb = idom.get(b)
            if ((pb is None) or al_num_eq(pb, b)):
                return 0
            else:
                return xa_air_opt_us_lca2(a, pb, idom, rpo_pos, al_wrap((fuel - 1)))

# Lowest common dominator of block list `bs`.
# local
def xa_air_opt_us_lca(bs, cur, idom, rpo_pos, fuel: int) -> int:
    if (bs is None):
        return cur
    else:
        return xa_air_opt_us_lca(tail(bs), xa_air_opt_us_lca2(cur, head(bs), idom, rpo_pos, fuel), idom, rpo_pos, fuel)

# Collects all blocks `b..nb-1` dominated by `s` into map `reg-m`, verifying block params carry no facts.
# local
def xa_air_opt_us_dom_set(blocks: list[Any], b: int, nb: int, s: int, idom, reg_m):
    if (b >= nb):
        return reg_m
    elif al_truthy(xa_air_v_dom_p(s, b, idom)):
        if al_truthy(xa_air_opt_us_params_facts_p(xa_air_blk_params(al_vec_ref(blocks, b)))):
            return None
        else:
            return xa_air_opt_us_dom_set(blocks, al_wrap((b + 1)), nb, s, idom, map_put(reg_m, b, True))
    else:
        return xa_air_opt_us_dom_set(blocks, al_wrap((b + 1)), nb, s, idom, reg_m)

# True when any block parameter carries refinement facts.
# local
def xa_air_opt_us_params_facts_p(ps):
    if (ps is None):
        return None
    elif (not (xa_air_v_param_facts(head(ps)) is None)):
        return True
    else:
        return xa_air_opt_us_params_facts_p(tail(ps))

# True when no string in `ks` begins with `pfx`.
# local
def xa_air_opt_us_pfx_free_p(ks, pfx):
    if (ks is None):
        return True
    elif ((al_len(head(ks)) >= al_len(pfx)) and al_equal(al_sub(head(ks), 0, al_len(pfx)), pfx)):
        return None
    else:
        return xa_air_opt_us_pfx_free_p(tail(ks), pfx)

# Picks prefix `"us<k>#"` unused as a prefix by any block name in `blkidx` or SSA var in `valtbl`.
# local
def xa_air_opt_us_pick_pfx(k: int, blkidx, valtbl):
    pfx = ("us" + str(k) + "#")
    if (al_truthy(xa_air_opt_us_pfx_free_p(map_keys(blkidx), pfx)) and
        al_truthy(xa_air_opt_us_pfx_free_p(map_keys(valtbl), pfx))):
        return pfx
    else:
        return xa_air_opt_us_pick_pfx(al_wrap((k + 1)), blkidx, valtbl)

# Builds `(bren-m . vren-m)` renaming maps for every block and SSA definition inside `reg-m`.
# local
def xa_air_opt_us_ren_maps(blocks: list[Any], b: int, nb: int, reg_m, pfx, bren, vren):
    if (b >= nb):
        return cons(bren, vren)
    elif (not (b in reg_m)):
        return xa_air_opt_us_ren_maps(blocks, al_wrap((b + 1)), nb, reg_m, pfx, bren, vren)
    else:
        blk = al_vec_ref(blocks, b)
        bren1 = map_put(bren, xa_air_blk_name(blk), (pfx + xa_air_blk_name(blk)))
        vren1 = xa_air_opt_us_ren_params(xa_air_blk_params(blk), pfx, vren)
        insts = xa_air_blk_insts(blk)
        vren2 = xa_air_opt_us_ren_insts(insts, 0, al_len(insts), pfx, vren1)
        return xa_air_opt_us_ren_maps(blocks, al_wrap((b + 1)), nb, reg_m, pfx, bren1, vren2)

# Adds param-name renamings `pn -> (var (cat pfx pn))` to `vren`.
# local
def xa_air_opt_us_ren_params(ps, pfx, vren):
    if (ps is None):
        return vren
    else:
        pn = xa_air_v_param_name(head(ps))
        return xa_air_opt_us_ren_params(tail(ps), pfx, map_put(vren, pn, [sym("var"), (pfx + pn)]))

# Adds instruction-dst renamings `dn -> (var (cat pfx dn))` to `vren`.
# local
def xa_air_opt_us_ren_insts(insts: list[Any], i: int, n: int, pfx, vren):
    if (i >= n):
        return vren
    else:
        return xa_air_opt_us_ren_insts(insts, al_wrap((i + 1)), n, pfx, xa_air_opt_us_ren_dsts(xa_air_inst_dsts(al_vec_ref(insts, i)), pfx, vren))

# Adds one instruction's destination names to `vren`.
# local
def xa_air_opt_us_ren_dsts(ds, pfx, vren):
    if (ds is None):
        return vren
    else:
        dn = xa_air_v_dst_name(head(ds))
        return xa_air_opt_us_ren_dsts(tail(ds), pfx, map_put(vren, dn, [sym("var"), (pfx + dn)]))

# Renames `(name type ...)` param or dst tuples with `pfx`.
# local
def xa_air_opt_us_pfx_defs(ds, pfx, acc):
    if (ds is None):
        return reverse(acc)
    else:
        return xa_air_opt_us_pfx_defs(tail(ds), pfx, cons(cons((pfx + head(head(ds))), tail(head(ds))), acc))

# Clones an operand tree renaming vars via `vren` and `blk-ref` targets via `bren`.
# local
def xa_air_opt_us_clone_op(o, vren, bren):
    if (not pairp(o)):
        return o
    else:
        tg = head(o)
        if al_eq(tg, sym("var")):
            h = vren.get(nth(1, o))
            if (h is None):
                return o
            else:
                return h
        elif al_eq(tg, sym("blk-ref")):
            nh = bren.get(nth(1, o))
            return [
                sym("blk-ref"),
                (nth(1, o) if (nh is None) else nh),
                xa_air_opt_us_clone_ops(nth(2, o), vren, bren, None)
            ]
        else:
            return o

# Clones an operand list via `xa-air-opt-us-clone-op`.
# local
def xa_air_opt_us_clone_ops(ops, vren, bren, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_opt_us_clone_ops(tail(ops), vren, bren, cons(xa_air_opt_us_clone_op(head(ops), vren, bren), acc))

# Clones one block's instruction vector with renamed dsts and operands.
# local
def xa_air_opt_us_clone_insts(insts: list[Any], i: int, n: int, pfx, vren, bren, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        return xa_air_opt_us_clone_insts(insts, al_wrap((i + 1)), n, pfx, vren, bren, cons(
            xa_air_mk_inst(
                xa_air_opt_us_pfx_defs(xa_air_inst_dsts(ins), pfx, None),
                xa_air_inst_op(ins),
                xa_air_opt_us_clone_ops(xa_air_inst_args(ins), vren, bren, None),
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# Rewrites outside-region blocks to redirect `sname -> gname`, and builds cold clones of `reg-m`.
# local
def xa_air_opt_us_assemble(blocks: list[Any], b: int, nb: int, reg_m, sname, gname, pfx, bren, vren, hot_acc, cold_acc):
    if (b >= nb):
        return cons(reverse(hot_acc), reverse(cold_acc))
    else:
        blk = al_vec_ref(blocks, b)
        if (not (b in reg_m)):
            tm = xa_air_blk_term(blk)
            ntm = (
                None
                if (tm is None)
                else xa_air_mk_term(
                    xa_air_term_op(tm),
                    xa_air_opt_us_clone_ops(xa_air_term_args(tm), {}, map_put({}, sname, gname), None),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            )
            nblk = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                ntm,
                xa_air_blk_attrs(blk)
            )
            return xa_air_opt_us_assemble(blocks, al_wrap((b + 1)), nb, reg_m, sname, gname, pfx, bren, vren, cons(nblk, hot_acc), cold_acc)
        else:
            tm = xa_air_blk_term(blk)
            ctm = (
                None
                if (tm is None)
                else xa_air_mk_term(
                    xa_air_term_op(tm),
                    xa_air_opt_us_clone_ops(xa_air_term_args(tm), vren, bren, None),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            )
            attrs = xa_air_blk_attrs(blk)
            cattrs = (attrs if al_truthy(xa_air_opt_tags_has_p(attrs, "cold")) else cons("cold", attrs))
            cblk = xa_air_mk_blk(
                -1,
                bren.get(xa_air_blk_name(blk)),
                xa_air_opt_us_pfx_defs(xa_air_blk_params(blk), pfx, None),
                xa_air_opt_us_clone_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), pfx, vren, bren, None),
                ctm,
                cattrs
            )
            return xa_air_opt_us_assemble(blocks, al_wrap((b + 1)), nb, reg_m, sname, gname, pfx, bren, vren, cons(blk, hot_acc), cons(cblk, cold_acc))

# Unswitches repeated entry-parameter length guards `(l.lt v K)` in `no-tc` raw functions by placing a single
# dominating guard at the lowest common dominator `S` and cloning `S`'s dominated subtree as cold (`v < K`).
def xa_air_opt_l_unswitch_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 4) or (nb > 128) or (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "no-tc")))):
        return fn
    else:
        e64 = xa_air_opt_us_entry_i64(xa_air_blk_params(blocks[0]), {})
        sc = (None if al_num_eq(al_len(e64), 0) else xa_air_opt_us_scan(blocks, 0, nb, e64, {}, None))
        cand = (None if (sc is None) else xa_air_opt_us_pick(tail(sc), head(sc)))
        if (cand is None):
            return fn
        else:
            v = nth(0, cand)
            k = nth(1, cand)
            bids = nth(2, cand)
            blkidx = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blocks, blkidx)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            rpo_pos = xa_air_opt_build_rpo_num(rpo, 0, {})
            s = xa_air_opt_us_lca(tail(bids), head(bids), idom, rpo_pos, al_wrap((nb + 2)))
            reg_m = (None if (s <= 0) else xa_air_opt_us_dom_set(blocks, 0, nb, s, idom, {}))
            if ((reg_m is None) or (al_len(reg_m) > 80)):
                return fn
            else:
                pfx = xa_air_opt_us_pick_pfx(0, blkidx, xa_air_fn_valtbl(fn))
                sblk = al_vec_ref(blocks, s)
                sname = xa_air_blk_name(sblk)
                gname = (pfx + "guard")
                cnm = (pfx + "c")
                gparams = xa_air_opt_us_pfx_defs(xa_air_blk_params(sblk), (pfx + "p_"), None)
                gargs = xa_air_opt_licm_param_vars(gparams, None)
                rm = xa_air_opt_us_ren_maps(blocks, 0, nb, reg_m, pfx, {}, {})
                bren = head(rm)
                vren = tail(rm)
                gblk = xa_air_mk_blk(
                    -1,
                    gname,
                    gparams,
                    [xa_air_mk_inst([[cnm, "b1"]], "l.lt", [[sym("var"), v], [sym("imm-i"), k]], None, None, None)],
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), cnm], [sym("blk-ref"), bren.get(sname), gargs], [sym("blk-ref"), sname, gargs]],
                        None,
                        None
                    ),
                    None
                )
                ab = xa_air_opt_us_assemble(blocks, 0, nb, reg_m, sname, gname, pfx, bren, vren, None, None)
                all_blks = xa_air_list_to_vec(xa_append_fast(head(ab), cons(gblk, tail(ab))))
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, all_blks))

# Bit pattern of the binary64 constant 2.0, the multiplier that `l.fmul x 2.0` -> `l.fadd x x` removes.
def xa_air_opt_kb_f64_two_bits():
    return 4611686018427387904

# 2^52, the weight of the lowest biased-exponent bit of a binary64 pattern.
def xa_air_opt_kb_f64_p52():
    return 4503599627370496

# Fields `(neg e m)` of a signed 64-bit binary64 pattern: the sign flag, the biased exponent 0..2047 and the 52
# significand bits.
def xa_air_opt_kb_f64_fields(b):
    neg = al_bool((b < 0))
    mag = ((b + xa_air_opt_kb_two63()) if al_truthy(neg) else b)
    e = al_div(mag, xa_air_opt_kb_f64_p52())
    return [neg, e, (mag - (e * xa_air_opt_kb_f64_p52()))]

# Exact binary64 value of a signed 64-bit pattern, or nil for a NaN pattern. Only power-of-two scaling of an integer
# below 2^53 is used (xa-be-a64-f64-ldexp), and every intermediate value is representable, so no step rounds.
def xa_air_opt_kb_f64_of_bits(b):
    fl = xa_air_opt_kb_f64_fields(b)
    e = nth(1, fl)
    m = nth(2, fl)
    if (al_num_eq(e, 2047) and (not al_num_eq(m, 0))):
        return None
    else:
        v = (f64("inf") if al_num_eq(e, 2047) else (xa_be_a64_f64_ldexp(f64(m), -1074) if al_num_eq(e, 0) else xa_be_a64_f64_ldexp(f64((m + xa_air_opt_kb_f64_p52())), (e - 1075))))
        if al_truthy(nth(0, fl)):
            return (v * f64(-1))
        else:
            return v

# Pattern of 1/c for a constant pattern c = +-2^k with -1022 <= k <= 1022 (zero significand, biased exponent e in
# 1..2045, so 1/c = +-2^-k has biased exponent 2046 - e and is normal too), or nil for any other pattern.
def xa_air_opt_kb_f64_recip_pow2(b):
    fl = xa_air_opt_kb_f64_fields(b)
    e = nth(1, fl)
    if ((not al_num_eq(nth(2, fl), 0)) or (e < 1) or (e > 2045)):
        return None
    else:
        r = ((2046 - e) * xa_air_opt_kb_f64_p52())
        if al_truthy(nth(0, fl)):
            return (r - xa_air_opt_kb_two63())
        else:
            return r

# Pattern of a folded result, or nil when it is a NaN (whose sign is target-specific).
def xa_air_opt_kb_f64_result(r):
    if al_num_eq(r, r):
        return xa_be_a64_f64_to_bits(r)
    else:
        return None

# Folds `l.fadd`/`l.fsub`/`l.fmul`/`l.fdiv` over two constant patterns with the compiler's IEEE-754 arithmetic, or
# nil when an operand or the result is a NaN.
def xa_air_opt_kb_f64_bin(opstr, ba, bb):
    x = xa_air_opt_kb_f64_of_bits(ba)
    y = xa_air_opt_kb_f64_of_bits(bb)
    if ((x is None) or (y is None)):
        return None
    elif al_equal(opstr, "l.fadd"):
        return xa_air_opt_kb_f64_result((x + y))
    elif al_equal(opstr, "l.fsub"):
        return xa_air_opt_kb_f64_result((x - y))
    elif al_equal(opstr, "l.fmul"):
        return xa_air_opt_kb_f64_result((x * y))
    else:
        return xa_air_opt_kb_f64_result(al_div(float(x), float(y)))

# Folds `l.fsqrt` of a constant pattern (correctly rounded on every host; sqrt(-0) = -0), or nil for a NaN operand or
# a negative one (NaN result).
def xa_air_opt_kb_f64_sqrt(ba):
    x = xa_air_opt_kb_f64_of_bits(ba)
    if (x is None):
        return None
    else:
        return xa_air_opt_kb_f64_result(f64sqrt(x))

# Truth ('true or 'false) of `l.fcmp pred` over two non-NaN constant patterns, or nil for a NaN operand or an unknown
# predicate. With no NaN, every ordered and unordered predicate reduces to the plain comparison (x <= y is not y < x).
def xa_air_opt_kb_f64_cmp(pred, ba, bb):
    x = xa_air_opt_kb_f64_of_bits(ba)
    y = xa_air_opt_kb_f64_of_bits(bb)
    if ((x is None) or (y is None)):
        return None
    elif (al_equal(pred, "olt") or al_equal(pred, "lt")):
        if (x < y):
            return sym("true")
        else:
            return sym("false")
    elif (al_equal(pred, "ogt") or al_equal(pred, "gt")):
        if (y < x):
            return sym("true")
        else:
            return sym("false")
    elif (al_equal(pred, "ole") or al_equal(pred, "le")):
        if (y < x):
            return sym("false")
        else:
            return sym("true")
    elif (al_equal(pred, "oge") or al_equal(pred, "ge")):
        if (x < y):
            return sym("false")
        else:
            return sym("true")
    elif (al_equal(pred, "oeq") or al_equal(pred, "eq") or al_equal(pred, "ueq")):
        if al_num_eq(x, y):
            return sym("true")
        else:
            return sym("false")
    elif (al_equal(pred, "one") or al_equal(pred, "une") or al_equal(pred, "ne")):
        if al_num_eq(x, y):
            return sym("false")
        else:
            return sym("true")
    else:
        return None

# Constant pattern of an operand under the constant map cm (an `f64` SSA name -> its pattern), or nil.
def xa_air_opt_kb_f64_opnd(op, cm):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return cm.get(xa_air_v_op_arg1(op))
    else:
        return None

# Pattern an instruction defines when it is an `f64` constant `(l.bitcast (type f64) (i BITS))`, or nil.
def xa_air_opt_kb_f64_const_of(ins, opstr):
    args = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    if (al_equal(opstr, "l.bitcast") and
        pairp(ds) and
        (tail(ds) is None) and
        al_equal(str(xa_air_v_dst_type(head(ds))), "f64") and
        pairp(args) and
        pairp(tail(args)) and
        (tail(tail(args)) is None) and
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(head(args))), "f64") and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        numberp(xa_air_v_op_arg1(nth(1, args))) and
        (not f64p(xa_air_v_op_arg1(nth(1, args)))) and
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args))))):
        return xa_air_v_op_arg1(nth(1, args))
    else:
        return None

# True for the float ops this section rewrites.
def xa_air_opt_kb_f64_op_p(opstr):
    return (
        al_equal(opstr, "l.fdiv") or
        (
            al_equal(opstr, "l.fmul") or
            (
                al_equal(opstr, "l.fadd") or
                (al_equal(opstr, "l.fsub") or (al_equal(opstr, "l.fsqrt") or al_equal(opstr, "l.fcmp")))
            )
        )
    )

# Scan of insts[i..n) adding every `f64` constant to cm and setting the flag once a rewritable float op appears;
# returns `(cm . flag)`.
def xa_air_opt_kb_f64_scan_insts(insts: list[Any], i: int, n: int, cm, flag):
    if (i >= n):
        return cons(cm, flag)
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        c = (
            None
            if ((al_len(opstr) < 4) or (not al_num_eq(al_at(opstr, 2), 98)))
            else xa_air_opt_kb_f64_const_of(ins, opstr)
        )
        return xa_air_opt_kb_f64_scan_insts(insts, al_wrap((i + 1)), n, (cm if (c is None) else map_put(cm, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), c)), (
            flag
            if al_truthy(flag)
            else (
                (xa_air_opt_kb_f64_op_p(opstr) if al_num_eq(al_at(opstr, 2), 102) else None)
                if (al_len(opstr) >= 5)
                else None
            )
        ))

# xa-air-opt-kb-f64-scan-insts over blocks[b..nb).
def xa_air_opt_kb_f64_scan(blocks: list[Any], b: int, nb: int, cm, flag):
    if (b >= nb):
        return cons(cm, flag)
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_opt_kb_f64_scan_insts(insts, 0, al_len(insts), cm, flag)
        return xa_air_opt_kb_f64_scan(blocks, al_wrap((b + 1)), nb, head(r), tail(r))

# `f64` constant instruction defining dsts as the pattern bits, keeping the replaced instruction's source.
def xa_air_opt_kb_f64_const_inst(dsts, bits, isrc):
    return xa_air_mk_inst(
        dsts,
        "l.bitcast",
        [[sym("imm-type"), "f64"], [sym("imm-i"), bits]],
        None,
        isrc,
        None
    )

# Rewrite of one binary `f64` op (dst d, operands a and b): a folded constant (outside loops, lp nil), `x / 2^k` as
# `x * 2^-k` (with a fresh constant from tmp) or `x * 2.0` as `x + x`. Returns `(acc cm tmp)` with the replacement
# prepended to the reversed list acc, or nil when the instruction stays.
def xa_air_opt_kb_f64_rw_bin(ins, opstr, d, a, b, cm, valtbl, tmp, acc, lp):
    ca = xa_air_opt_kb_f64_opnd(a, cm)
    cb = xa_air_opt_kb_f64_opnd(b, cm)
    dsts = xa_air_inst_dsts(ins)
    isrc = xa_air_inst_src(ins)
    fv = (
        None
        if (al_truthy(lp) or (ca is None) or (cb is None))
        else xa_air_opt_kb_f64_bin(opstr, ca, cb)
    )
    rb = (
        None
        if ((not (fv is None)) or (cb is None) or (not al_equal(opstr, "l.fdiv")))
        else xa_air_opt_kb_f64_recip_pow2(cb)
    )
    if (not (fv is None)):
        return [cons(xa_air_opt_kb_f64_const_inst(dsts, fv, isrc), acc), map_put(cm, d, fv), tmp]
    elif (not (rb is None)):
        fr = xa_air_opt_fresh_var("kf_", tmp, valtbl)
        return [
            cons(
                xa_air_mk_inst(
                    dsts,
                    "l.fmul",
                    [a, [sym("var"), head(fr)]],
                    xa_air_inst_facts(ins),
                    isrc,
                    xa_air_inst_attrs(ins)
                ),
                cons(xa_air_opt_kb_f64_const_inst([[head(fr), "f64"]], rb, isrc), acc)
            ),
            cm,
            tail(fr)
        ]
    elif (not al_equal(opstr, "l.fmul")):
        return None
    elif ((not (cb is None)) and al_num_eq(cb, xa_air_opt_kb_f64_two_bits())):
        return [
            cons(
                xa_air_mk_inst(dsts, "l.fadd", [a, a], xa_air_inst_facts(ins), isrc, xa_air_inst_attrs(ins)),
                acc
            ),
            cm,
            tmp
        ]
    elif ((not (ca is None)) and al_num_eq(ca, xa_air_opt_kb_f64_two_bits())):
        return [
            cons(
                xa_air_mk_inst(dsts, "l.fadd", [b, b], xa_air_inst_facts(ins), isrc, xa_air_inst_attrs(ins)),
                acc
            ),
            cm,
            tmp
        ]
    else:
        return None

# Rewrite of one instruction (see xa-air-opt-kb-f64-rw-bin; `l.fsqrt` folds outside loops, `l.fcmp` anywhere).
# Returns `(acc cm tmp)` or nil when the instruction stays.
def xa_air_opt_kb_f64_rw(ins, cm, valtbl, tmp, acc, lp):
    ds = xa_air_inst_dsts(ins)
    dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
    dty = ("" if (dn is None) else str(xa_air_v_dst_type(head(ds))))
    op = xa_air_inst_op(ins)
    opstr = (op if stringp(op) else str(op))
    args = xa_air_inst_args(ins)
    na = xa_list_len(args)
    if ((dn is None) or
        (al_len(opstr) < 6) or
        (not al_num_eq(al_at(opstr, 2), 102)) or
        (not al_truthy(xa_air_opt_kb_f64_op_p(opstr)))):
        return None
    elif al_equal(opstr, "l.fcmp"):
        tv = (
            xa_air_opt_kb_f64_cmp(str(xa_air_v_op_arg1(head(args))), xa_air_opt_kb_f64_opnd(nth(1, args), cm), xa_air_opt_kb_f64_opnd(nth(2, args), cm))
            if (al_equal(dty, "b1") and
                al_num_eq(na, 3) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                (not (xa_air_opt_kb_f64_opnd(nth(1, args), cm) is None)) and
                (not (xa_air_opt_kb_f64_opnd(nth(2, args), cm) is None)))
            else None
        )
        if (tv is None):
            return None
        else:
            return [
                cons(
                    xa_air_opt_l_b1_fold_inst(ds, xa_air_inst_src(ins), xa_air_inst_attrs(ins), al_eq(tv, sym("true"))),
                    acc
                ),
                cm,
                tmp
            ]
    elif (not al_equal(dty, "f64")):
        return None
    elif al_equal(opstr, "l.fsqrt"):
        ca = (xa_air_opt_kb_f64_opnd(head(args), cm) if (al_num_eq(na, 1) and (not al_truthy(lp))) else None)
        fv = (None if (ca is None) else xa_air_opt_kb_f64_sqrt(ca))
        if (fv is None):
            return None
        else:
            return [cons(xa_air_opt_kb_f64_const_inst(ds, fv, xa_air_inst_src(ins)), acc), map_put(cm, dn, fv), tmp]
    elif al_num_eq(na, 2):
        return xa_air_opt_kb_f64_rw_bin(ins, opstr, dn, head(args), nth(1, args), cm, valtbl, tmp, acc, lp)
    else:
        return None

# Rewrites insts[i..n) under cm (lp: the block lies on a cycle); returns `(insts-or-nil cm tmp)`, the new vector
# being nil when nothing changed.
def xa_air_opt_kb_f64_rw_insts(insts: list[Any], i: int, n: int, cm, valtbl, tmp, acc, chg, lp):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else None), cm, tmp]
    else:
        ins = al_vec_ref(insts, i)
        r = xa_air_opt_kb_f64_rw(ins, cm, valtbl, tmp, acc, lp)
        if (r is None):
            return xa_air_opt_kb_f64_rw_insts(insts, al_wrap((i + 1)), n, cm, valtbl, tmp, cons(ins, acc), chg, lp)
        else:
            return xa_air_opt_kb_f64_rw_insts(insts, al_wrap((i + 1)), n, nth(1, r), valtbl, nth(2, r), head(r), True, lp)

# True when insts[i..n) hold an `f64` arithmetic op or square root whose operands are all constants under cm (a
# fold candidate).
def xa_air_opt_kb_f64_cc_p(insts: list[Any], i: int, n: int, cm):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        opstr = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_truthy(xa_air_opt_kb_f64_op_p(opstr)) and
            (not al_equal(opstr, "l.fcmp")) and
            pairp(args) and
            (not (xa_air_opt_kb_f64_opnd(head(args), cm) is None)) and
            ((tail(args) is None) or (not (xa_air_opt_kb_f64_opnd(nth(1, args), cm) is None)))):
            return True
        else:
            return xa_air_opt_kb_f64_cc_p(insts, al_wrap((i + 1)), n, cm)

# Rewrites the reachable blocks in reverse post-order, so a constant folded in a dominator feeds its users; returns
# the block index -> rewritten block map. Arithmetic folds only in blocks off every cycle: inside a loop, LICM already
# computes an invariant constant expression once in the preheader, while a folded constant becomes an optional move
# that LICM's register-pressure budget may keep in the loop, rematerialized on every iteration.
def xa_air_opt_kb_f64_rw_blks(rpo, blocks: list[Any], blkidx, cm, valtbl, tmp, blks_m):
    if (rpo is None):
        return blks_m
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        lp = (
            xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(blk, blkidx, None), b, -1, {}, blocks, blkidx)
            if al_truthy(xa_air_opt_kb_f64_cc_p(insts, 0, al_len(insts), cm))
            else None
        )
        r = xa_air_opt_kb_f64_rw_insts(insts, 0, al_len(insts), cm, valtbl, tmp, None, None, lp)
        return xa_air_opt_kb_f64_rw_blks(tail(rpo), blocks, blkidx, nth(1, r), valtbl, nth(2, r), (
            blks_m
            if (head(r) is None)
            else map_put(blks_m, head(rpo), xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        ))

# Exact f64 constant folding and strength reduction over one `loop-opt` function (see the section header): returns
# the rebuilt function, or fn itself when it has no `f64` constant feeding a rewritable float op.
def xa_air_opt_kb_f64_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    sc = (
        None
        if (al_num_eq(nb, 0) or (not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "loop-opt"))))
        else xa_air_opt_kb_f64_scan(blocks, 0, nb, {}, None)
    )
    if ((sc is None) or (tail(sc) is None) or al_num_eq(al_len(head(sc)), 0)):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        rpo = head(xa_air_opt_blks_rpo_opt(blocks, blkidx, xa_air_opt_has_handler_p(blocks, 0, nb)))
        bm = xa_air_opt_kb_f64_rw_blks(rpo, blocks, blkidx, head(sc), xa_air_fn_valtbl(fn), 0, {})
        if al_num_eq(al_len(bm), 0):
            return fn
        else:
            return xa_air_opt_rebuild_fn_bi(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, bm, None), blkidx)

# Non-NaN bit patterns the f64 self-test round-trips: both zeros, the smallest and largest positive subnormals,
# the smallest normal, +-1.0, 0.1, 1e-300, 2^1023, +-DBL_MAX, both infinities and the smallest negative subnormal.
def xa_air_opt_kb_f64_st_pats():
    return [
        0,
        -9223372036854775808,
        1,
        4503599627370495,
        4503599627370496,
        4607182418800017408,
        -4616189618054758400,
        4591870180066957722,
        118622047889322841,
        9214364837600034816,
        9218868437227405311,
        -4503599627370497,
        9218868437227405312,
        -4503599627370496,
        -9223372036854775807
    ]

# NaN bit patterns (quiet, signaling, negative quiet, all ones): none may decode or fold.
def xa_air_opt_kb_f64_st_nans():
    return [9221120237041090560, 9218868437227405313, -2251799813685248, -1]

# Failing pattern of a list whose decode and re-encode is not the identity, or nil.
def xa_air_opt_kb_f64_st_rt(ps):
    if (ps is None):
        return None
    elif al_truthy((
        lambda v:
            (al_bool((not (v is None))) and al_bool(al_num_eq(xa_be_a64_f64_to_bits(v), head(ps))))
    )(xa_air_opt_kb_f64_of_bits(head(ps)))):
        return xa_air_opt_kb_f64_st_rt(tail(ps))
    else:
        return head(ps)

# True when no pattern of the list decodes (all are NaNs).
def xa_air_opt_kb_f64_st_nan_p(ps):
    if (ps is None):
        return True
    elif (xa_air_opt_kb_f64_of_bits(head(ps)) is None):
        return xa_air_opt_kb_f64_st_nan_p(tail(ps))
    else:
        return None

# Pattern of +-2^k for -1074 <= k <= 1023 (negative when neg).
def xa_air_opt_kb_f64_st_pow2(k: int, neg):
    m = (
        (al_wrap((k + 1023)) * xa_air_opt_kb_f64_p52())
        if (k >= -1022)
        else xa_air_opt_kb_pow2(al_wrap((k + 1074)))
    )
    if al_truthy(neg):
        return (m - xa_air_opt_kb_two63())
    else:
        return m

# True when, for every x pattern, x / c and x * c' have equal bits, x * 2 equals x + x, and c' is 1/c for c = +-2^k.
def xa_air_opt_kb_f64_st_ident_p(xs, c, rc):
    if (xs is None):
        return True
    else:
        x = xa_air_opt_kb_f64_of_bits(head(xs))
        cv = xa_air_opt_kb_f64_of_bits(c)
        rv = xa_air_opt_kb_f64_of_bits(rc)
        return (
            (
                xa_air_opt_kb_f64_st_ident_p(tail(xs), c, rc)
                if al_num_eq(xa_be_a64_f64_to_bits((x * f64(2))), xa_be_a64_f64_to_bits((x + x)))
                else None
            )
            if al_num_eq(xa_be_a64_f64_to_bits(al_div(float(x), float(cv))), xa_be_a64_f64_to_bits((x * rv)))
            else None
        )

# True when every exponent k of ks (and -k) has a reciprocal pattern 2^-k that also satisfies the identities.
def xa_air_opt_kb_f64_st_recip_p(ks, neg):
    if (ks is None):
        return True
    else:
        c = xa_air_opt_kb_f64_st_pow2(head(ks), neg)
        rc = xa_air_opt_kb_f64_recip_pow2(c)
        return (
            (
                (
                    xa_air_opt_kb_f64_st_recip_p(tail(ks), neg)
                    if al_truthy(xa_air_opt_kb_f64_st_ident_p(xa_air_opt_kb_f64_st_pats(), c, rc))
                    else None
                )
                if al_num_eq(rc, xa_air_opt_kb_f64_st_pow2(al_wrap((0 - head(ks))), neg))
                else None
            )
            if (not (rc is None))
            else None
        )

# Fixture functions of the f64 folding self-test: reducible and irreducible divisions, doubling, constant folds
# (finite, subnormal, overflowing, signed-zero) and NaN-producing operations that must stay, and a folded compare.
def xa_air_opt_kb_f64_st_src():
    return ("(air-module kbf_st\n" + "  (func kbf_div ((x f64)) -> (f64)\n" + "    (attrs loop-opt)\n" + "    (block entry ((x f64))\n" + "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n" + "      (= (q1 f64) (l.fdiv x c2))\n" + "      (= (cq f64) (l.bitcast (type f64) (i -4625196817309499392)))\n" + "      (= (q2 f64) (l.fdiv q1 cq))\n" + "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n" + "      (= (q3 f64) (l.fdiv q2 c3))\n" + "      (= (cb f64) (l.bitcast (type f64) (i 9214364837600034816)))\n" + "      (= (q4 f64) (l.fdiv q3 cb))\n" + "      (= (cs f64) (l.bitcast (type f64) (i 2251799813685248)))\n" + "      (= (q5 f64) (l.fdiv q4 cs))\n" + "      (= (cz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n" + "      (= (q6 f64) (l.fdiv q5 cz))\n" + "      (= (q7 f64) (l.fdiv c2 q6))\n" + "      (ret q7)))\n" + "  (func kbf_mul ((x f64)) -> (f64)\n" + "    (attrs loop-opt)\n" + "    (block entry ((x f64))\n" + "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n" + "      (= (m1 f64) (l.fmul x c2))\n" + "      (= (m2 f64) (l.fmul c2 m1))\n" + "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n" + "      (= (m3 f64) (l.fmul m2 c3))\n" + "      (ret m3)))\n" + "  (func kbf_fold () -> (f64)\n" + "    (attrs loop-opt)\n" + "    (block entry ()\n" + "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n" + "      (= (c f64) (l.bitcast (type f64) (i 4613937818241073152)))\n" + "      (= (p f64) (l.fmul b c))\n" + "      (= (s f64) (l.fadd a p))\n" + "      (= (o1 f64) (l.bitcast (type f64) (i 4591870180066957722)))\n" + "      (= (o2 f64) (l.bitcast (type f64) (i 4596373779694328218)))\n" + "      (= (o3 f64) (l.fadd o1 o2))\n" + "      (= (g f64) (l.bitcast (type f64) (i 4612248968380809216)))\n" + "      (= (sq f64) (l.fsqrt g))\n" + "      (= (d f64) (l.fdiv s sq))\n" + "      (= (e f64) (l.fsub d o3))\n" + "      (ret e)))\n" + "  (func kbf_edge () -> (f64)\n" + "    (attrs loop-opt)\n" + "    (block entry ()\n" + "      (= (mn f64) (l.bitcast (type f64) (i 4503599627370496)))\n" + "      (= (c4 f64) (l.bitcast (type f64) (i 4616189618054758400)))\n" + "      (= (sn f64) (l.fdiv mn c4))\n" + "      (= (h f64) (l.bitcast (type f64) (i 9094988921128908188)))\n" + "      (= (ov f64) (l.fmul h h))\n" + "      (= (nz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n" + "      (= (zz f64) (l.fadd nz nz))\n" + "      (= (z f64) (l.bitcast (type f64) (i 0)))\n" + "      (= (nn f64) (l.fdiv z z))\n" + "      (= (iv f64) (l.bitcast (type f64) (i 9218868437227405312)))\n" + "      (= (ni f64) (l.fsub iv iv))\n" + "      (= (m1 f64) (l.bitcast (type f64) (i -4616189618054758400)))\n" + "      (= (sr f64) (l.fsqrt m1))\n" + "      (= (qn f64) (l.bitcast (type f64) (i 9221120237041090561)))\n" + "      (= (pn f64) (l.fadd qn z))\n" + "      (= (t1 f64) (l.fadd sn ov))\n" + "      (= (t2 f64) (l.fadd t1 zz))\n" + "      (= (t3 f64) (l.fadd t2 nn))\n" + "      (= (t4 f64) (l.fadd t3 ni))\n" + "      (= (t5 f64) (l.fadd t4 sr))\n" + "      (= (t6 f64) (l.fadd t5 pn))\n" + "      (ret t6)))\n" + "  (func kbf_cmp () -> (i64)\n" + "    (attrs loop-opt)\n" + "    (block entry ()\n" + "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" + "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n" + "      (= (k1 b1) (l.fcmp (sym olt) a b))\n" + "      (= (k2 b1) (l.fcmp (sym oge) a b))\n" + "      (= (one i64) (l.add (i 1) (i 0)))\n" + "      (= (two i64) (l.add (i 2) (i 0)))\n" + "      (br k1 yes no))\n" + "    (block yes () (ret one))\n" + "    (block no () (ret two))))\n")

# Number of instructions of function fname in module m whose op is op, after xa-air-opt-kb-f64-fn.
def xa_air_opt_kb_f64_st_ops(m, fname, op) -> int:
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    if (fn is None):
        return -1
    else:
        bs = xa_air_fn_blocks(fn)
        return xa_air_opt_kb_st_count_op(bs, 0, al_len(bs), op, 0)

# Constant pattern now defining dn in function fname of module m, or nil when dn is not an `f64` constant.
def xa_air_opt_kb_f64_st_bits(m, fname, dn):
    ins = xa_air_opt_kb_st_def(m, fname, dn)
    if (ins is None):
        return None
    else:
        return xa_air_opt_kb_f64_const_of(ins, str(xa_air_inst_op(ins)))

# True when an instruction of function fname multiplies by an `f64` constant of pattern bits.
def xa_air_opt_kb_f64_st_mul_by_p(m, fname, bits):
    fn = xa_air_opt_licm_st_find_fn(m, fname)
    return (
        xa_air_opt_kb_f64_st_mul_insts_p(xa_air_blk_insts(xa_air_fn_blocks(fn)[0]), 0, m, fname, bits)
        if (not (fn is None))
        else None
    )

# xa-air-opt-kb-f64-st-mul-by-p over insts[i..].
def xa_air_opt_kb_f64_st_mul_insts_p(insts: list[Any], i: int, m, fname, bits):
    if (i >= al_len(insts)):
        return None
    elif (al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), "l.fmul") and
        al_truthy((
            lambda a1:
                (
                    al_eq(xa_air_v_op_tag(a1), sym("var")) and
                    al_equal(xa_air_opt_kb_f64_st_bits(m, fname, xa_air_v_op_arg1(a1)), bits)
                )
        )(nth(1, xa_air_inst_args(al_vec_ref(insts, i)))))):
        return True
    else:
        return xa_air_opt_kb_f64_st_mul_insts_p(insts, al_wrap((i + 1)), m, fname, bits)

# f64 folding self-test: exact pattern decoding, the reciprocal rule and its identities on the host's own IEEE-754
# arithmetic (signed zeros, subnormals, DBL_MAX and infinities included), and the fixture's rewrites. Returns the
# failing check names.
def xa_air_opt_kb_f64_selftest():
    pr = xa_air_parse_str(xa_air_opt_kb_f64_st_src())
    m0 = (None if al_truthy(xa_air_err_p(pr)) else tail(pr))
    m = (
        None
        if (m0 is None)
        else xa_air_mk_mod(
            xa_air_mod_name(m0),
            xa_air_mod_data(m0),
            xa_air_opt_kb_f64_st_fns(xa_air_mod_funcs(m0), None),
            xa_air_mod_attrs(m0)
        )
    )
    ks = [1, 2, 3, 100, 1022, 0]
    if (m is None):
        return ["kbf-parse"]
    else:
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_kb_st_check(al_bool((xa_air_opt_kb_f64_st_rt(xa_air_opt_kb_f64_st_pats()) is None)), "kbf-roundtrip"),
                xa_air_opt_kb_st_check(xa_air_opt_kb_f64_st_nan_p(xa_air_opt_kb_f64_st_nans()), "kbf-nan-no-decode"),
                xa_air_opt_kb_st_check((
                    (
                        (
                            xa_air_opt_kb_f64_st_recip_p([-1, -3, -100, -1022], True)
                            if al_truthy(xa_air_opt_kb_f64_st_recip_p([-1, -3, -100, -1022], None))
                            else None
                        )
                        if al_truthy(xa_air_opt_kb_f64_st_recip_p(ks, True))
                        else None
                    )
                    if al_truthy(xa_air_opt_kb_f64_st_recip_p(ks, None))
                    else None
                ), "kbf-recip-identities"),
                xa_air_opt_kb_st_check((
                    al_bool((xa_air_opt_kb_f64_recip_pow2(9214364837600034816) is None)) and
                    (
                        al_bool((xa_air_opt_kb_f64_recip_pow2(2251799813685248) is None)) and
                        (
                            al_bool((xa_air_opt_kb_f64_recip_pow2(4613937818241073152) is None)) and
                            (
                                al_bool((xa_air_opt_kb_f64_recip_pow2(-9223372036854775808) is None)) and
                                al_bool((xa_air_opt_kb_f64_recip_pow2(9218868437227405312) is None))
                            )
                        )
                    )
                ), "kbf-recip-rejects"),
                xa_air_opt_kb_st_check(al_bool((not (head(xa_air_verify_mod(m0)) is None))), "kbf-fixture-verify"),
                xa_air_opt_kb_st_check(al_bool((not (head(xa_air_verify_mod(m)) is None))), "kbf-out-verify"),
                xa_air_opt_kb_st_check((
                    (
                        (
                            xa_air_opt_kb_f64_st_mul_by_p(m, "kbf_div", -4607182418800017408)
                            if al_truthy(xa_air_opt_kb_f64_st_mul_by_p(m, "kbf_div", 4602678819172646912))
                            else None
                        )
                        if al_num_eq(xa_air_opt_kb_f64_st_ops(m, "kbf_div", "l.fmul"), 2)
                        else None
                    )
                    if al_num_eq(xa_air_opt_kb_f64_st_ops(m, "kbf_div", "l.fdiv"), 5)
                    else None
                ), "kbf-div-pow2"),
                xa_air_opt_kb_st_check((
                    al_bool(al_num_eq(xa_air_opt_kb_f64_st_ops(m, "kbf_mul", "l.fadd"), 2)) and
                    al_bool(al_num_eq(xa_air_opt_kb_f64_st_ops(m, "kbf_mul", "l.fmul"), 1))
                ), "kbf-mul2-add"),
                xa_air_opt_kb_st_check((
                    al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "s"), 4620130267728707584) and
                    (
                        al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "o3"), 4599075939470750516) and
                        (
                            al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "sq"), 4609434218613702656) and
                            al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "e"), 4616977747989548237)
                        )
                    )
                ), "kbf-fold-chain"),
                xa_air_opt_kb_st_check((
                    al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "sn"), 1125899906842624) and
                    (
                        al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "ov"), 9218868437227405312) and
                        (
                            al_equal(xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "zz"), -9223372036854775808) and
                            (
                                al_bool((xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "nn") is None)) and
                                (
                                    al_bool((xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "ni") is None)) and
                                    (
                                        al_bool((xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "sr") is None)) and
                                        al_bool((xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "pn") is None))
                                    )
                                )
                            )
                        )
                    )
                ), "kbf-fold-edges"),
                xa_air_opt_kb_st_check((
                    xa_air_opt_kb_st_folded_p(m, "kbf_cmp", "k2")
                    if al_truthy(xa_air_opt_kb_st_folded_p(m, "kbf_cmp", "k1"))
                    else None
                ), "kbf-fcmp-fold")
            ],
            None
        )

# xa-air-opt-kb-f64-fn over a function list.
def xa_air_opt_kb_f64_st_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_kb_f64_st_fns(tail(fns), cons(xa_air_opt_kb_f64_fn(head(fns)), acc))

# Key of the struct shape proof list of SSA value `v` in the known-struct map.
def xa_air_opt_kb_sp_key(v):
    return (v + " sp")

# Known-struct map (FBIP slot 2) of lowering state `st`, or nil.
def xa_air_opt_kb_sp_km(st):
    return xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2)

# Store `val` under key `k` of the known-struct map of `st`.
def xa_air_opt_kb_sp_put(k, val, st):
    return xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(k, val, xa_air_opt_kb_sp_km(st)))

# First `n` elements of list `xs` (prepended to `acc` in reverse, then restored).
def xa_air_opt_kb_sp_take(xs, n: int, acc):
    if ((not pairp(xs)) or (n <= 0)):
        return reverse(acc)
    else:
        return xa_air_opt_kb_sp_take(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Record proof `(kind nf tag c f)` for SSA value `v`, keeping its 8 newest proofs.
def xa_air_opt_kb_sp_add(v, kind, nf, tag, c, f, st):
    if ((not stringp(v)) or (not numberp(nf)) or (not stringp(tag))):
        return st
    else:
        old = xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st))
        return xa_air_opt_kb_sp_put(xa_air_opt_kb_sp_key(v), cons([kind, nf, tag, c, f], xa_air_opt_kb_sp_take(old, 7, None)), st)

# True when the string `s` is a member of list `xs`.
def xa_air_opt_kb_sp_mem_p(s, xs):
    if (not pairp(xs)):
        return None
    elif al_equal(head(xs), s):
        return True
    else:
        return xa_air_opt_kb_sp_mem_p(s, tail(xs))

# Block names the `blk-ref` operands of `args` name, directly or one level down (`sw-arm`), prepended to `acc`.
def xa_air_opt_kb_sp_refs(args, acc):
    if (not pairp(args)):
        return acc
    else:
        a = head(args)
        return xa_air_opt_kb_sp_refs(tail(args), (acc if (not pairp(a)) else ((cons(nth(1, a), acc) if stringp(nth(1, a)) else acc) if al_eq(head(a), sym("blk-ref")) else xa_air_opt_kb_sp_refs1(a, acc))))

# Block names of the `blk-ref` elements of the operand list `xs`, prepended to `acc`.
def xa_air_opt_kb_sp_refs1(xs, acc):
    if (not pairp(xs)):
        return acc
    elif (pairp(head(xs)) and al_eq(head(head(xs)), sym("blk-ref")) and stringp(nth(1, head(xs)))):
        return xa_air_opt_kb_sp_refs1(tail(xs), cons(nth(1, head(xs)), acc))
    else:
        return xa_air_opt_kb_sp_refs1(tail(xs), acc)

# Successor names of a finished block `(name params insts term attrs)`: its terminator's and instructions' block refs.
def xa_air_opt_kb_sp_succs(fblk):
    term = nth(3, fblk)
    return xa_air_opt_kb_sp_inst_refs(nth(2, fblk), (xa_air_opt_kb_sp_refs(xa_air_term_args(term), None) if (not (term is None)) else None))

# Block refs of every instruction operand list in `insts`, prepended to `acc`.
def xa_air_opt_kb_sp_inst_refs(insts, acc):
    if (not pairp(insts)):
        return acc
    else:
        return xa_air_opt_kb_sp_inst_refs(tail(insts), xa_air_opt_kb_sp_refs(xa_air_inst_args(head(insts)), acc))

# Add block `name` as a predecessor of every name in `ss` in map `pm`.
def xa_air_opt_kb_sp_add_preds(ss, name, pm):
    if (not pairp(ss)):
        return pm
    else:
        return xa_air_opt_kb_sp_add_preds(tail(ss), name, map_put(pm, head(ss), cons(name, pm.get(head(ss)))))

# Fold finished blocks `fbs` into `(pm . hm)`: predecessor map and handler-block set.
def xa_air_opt_kb_sp_cfg_add(fbs, pm, hm):
    if (not pairp(fbs)):
        return cons(pm, hm)
    else:
        fb = head(fbs)
        return xa_air_opt_kb_sp_cfg_add(tail(fbs), xa_air_opt_kb_sp_add_preds(xa_air_opt_kb_sp_succs(fb), head(fb), pm), (
            map_put(hm, head(fb), True)
            if al_truthy(xa_air_opt_kb_sp_mem_p("handler", nth(4, fb)))
            else hm
        ))

# Blocks of the finished-block list `fbs` in front of the cell `head`, and whether `head` was reached: `(hit . new)`.
def xa_air_opt_kb_sp_new_blks(fbs, head_2, acc):
    if al_eq(fbs, head_2):
        return cons(True, acc)
    elif (not pairp(fbs)):
        return cons(None, acc)
    else:
        return xa_air_opt_kb_sp_new_blks(tail(fbs), head_2, cons(head(fbs), acc))

# CFG summary `(head pm hm)` of the finished blocks of `st`, extended from the cached one: `(cfg . st)`.
def xa_air_opt_kb_sp_cfg(st):
    fbs = xa_air_l_st_fblks(st)
    c = xa_sb_get_val(" sp-cfg", xa_air_opt_kb_sp_km(st))
    if (pairp(c) and al_eq(head(c), fbs)):
        return cons(c, st)
    else:
        nw = xa_air_opt_kb_sp_new_blks(fbs, (head(c) if pairp(c) else None), None)
        keep = (head(nw) if pairp(c) else None)
        r = xa_air_opt_kb_sp_cfg_add(tail(nw), (nth(1, c) if al_truthy(keep) else {}), (nth(2, c) if al_truthy(keep) else {}))
        nc = [fbs, head(r), tail(r)]
        return cons(nc, xa_air_opt_kb_sp_put(" sp-cfg", nc, st))

# Push the names `ps` onto worklist `wl`, skipping `skip`.
def xa_air_opt_kb_sp_push(ps, skip, wl):
    if (not pairp(ps)):
        return wl
    elif al_equal(head(ps), skip):
        return xa_air_opt_kb_sp_push(tail(ps), skip, wl)
    else:
        return xa_air_opt_kb_sp_push(tail(ps), skip, cons(head(ps), wl))

# Backward walk from worklist `wl`: true when every path from `entry` into it crosses the edge `c -> f` (any edge
# into `f` when `c` is nil); fails on `entry`, a handler, a block without predecessors or exhausted fuel.
def xa_air_opt_kb_sp_walk(wl, vis, c, f, pm, hm, fuel: int):
    if (not pairp(wl)):
        return True
    elif (fuel <= 0):
        return None
    else:
        x = head(wl)
        if (x in vis):
            return xa_air_opt_kb_sp_walk(tail(wl), vis, c, f, pm, hm, fuel)
        elif (x in hm):
            return None
        elif al_equal(x, f):
            return xa_air_opt_kb_sp_walk((tail(wl) if (c is None) else xa_air_opt_kb_sp_push(pm.get(x), c, tail(wl))), map_put(vis, x, True), c, f, pm, hm, al_wrap((fuel - 1)))
        elif al_equal(x, "entry"):
            return None
        elif (not pairp(pm.get(x))):
            return None
        else:
            return xa_air_opt_kb_sp_walk(xa_air_opt_kb_sp_push(pm.get(x), None, tail(wl)), map_put(vis, x, True), c, f, pm, hm, al_wrap((fuel - 1)))

# Whether proof scope `c`/`f` covers the open block of `st`: `(bool . st)`.
def xa_air_opt_kb_sp_dom_p(c, f, st):
    b = xa_air_l_st_bname(st)
    if al_eq(c, sym("all")):
        return cons(True, st)
    elif ((not stringp(b)) or
        (not stringp(f)) or
        al_truthy(xa_air_opt_kb_sp_mem_p("handler", xa_air_l_st_battrs(st)))):
        return cons(None, st)
    elif ((c is None) and al_equal(b, f)):
        return cons(True, st)
    else:
        cr = xa_air_opt_kb_sp_cfg(st)
        return cons(xa_air_opt_kb_sp_walk([b], {}, c, f, nth(1, head(cr)), nth(2, head(cr)), 256), tail(cr))

# First proof in `ps` of kind `kind` (and shape `nf`/`tag` unless `nf` is nil) covering the open block: `(p . st)`.
def xa_air_opt_kb_sp_find_loop(ps, kind, nf, tag, st):
    if (not pairp(ps)):
        return cons(None, st)
    else:
        p = head(ps)
        if (al_eq(head(p), kind) and
            ((nf is None) or (al_equal(nth(1, p), nf) and al_equal(nth(2, p), tag)))):
            dr = xa_air_opt_kb_sp_dom_p(nth(3, p), nth(4, p), st)
            if al_truthy(head(dr)):
                return cons(p, tail(dr))
            else:
                return xa_air_opt_kb_sp_find_loop(tail(ps), kind, nf, tag, tail(dr))
        else:
            return xa_air_opt_kb_sp_find_loop(tail(ps), kind, nf, tag, st)

# First proof of SSA value `v` of kind `kind` covering the open block, as `(proof-or-nil . st)`.
def xa_air_opt_kb_sp_find(v, kind, nf, tag, st):
    if stringp(v):
        return xa_air_opt_kb_sp_find_loop(xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st)), kind, nf, tag, st)
    else:
        return cons(None, st)

# `(nf . tag)` of a nullable exact boxed struct guard descriptor `(opt (struct nf tag))`, else nil.
def xa_air_opt_kb_sp_opt_struct(gk):
    if (pairp(gk) and al_eq(head(gk), sym("opt"))):
        d = xa_air_l_gk_opt_inner(gk)
        if (pairp(d) and al_eq(head(d), sym("struct")) and numberp(nth(1, d)) and stringp(nth(2, d))):
            return cons(nth(1, d), nth(2, d))
        else:
            return None
    else:
        return None

# `xa-air-l-finish-args` for a planned call: a covering `st` proof proves an -O2 accessor's argument (a temporary
# `xa-air-l-sacc-key` entry), and an `sp-call` frame records the proofs the returning call yields.
def xa_air_opt_kb_sp_call(ctag, cdata, vnames, env, kstk, st):
    cf = al_eq(ctag, sym("call-fn"))
    sacc = (xa_air_l_nth_or_nil(cdata, 8) if al_truthy(cf) else None)
    obj = (
        head(vnames)
        if (pairp(sacc) and pairp(vnames) and (tail(vnames) is None) and stringp(head(vnames)))
        else None
    )
    rgs = (xa_air_l_nth_or_nil(cdata, 5) if al_truthy(cf) else None)
    og = (xa_air_opt_kb_sp_opt_struct(head(rgs)) if (pairp(rgs) and (tail(rgs) is None)) else None)
    if ((obj is None) and (og is None)):
        return xa_air_l_finish_args(ctag, cdata, vnames, env, kstk, st)
    else:
        nf = (None if (obj is None) else nth(1, sacc))
        tag = (None if (obj is None) else nth(2, sacc))
        pr = (
            cons(None, st)
            if ((obj is None) or al_truthy(xa_air_l_sacc_proven_p(obj, nf, tag, st)))
            else xa_air_opt_kb_sp_find(obj, sym("st"), nf, tag, st)
        )
        tmp = al_bool((not (head(pr) is None)))
        k = (None if (obj is None) else xa_air_l_sacc_key(obj))
        prev = (xa_sb_get_val(k, xa_air_opt_kb_sp_km(st)) if al_truthy(tmp) else None)
        st1 = (xa_air_opt_kb_sp_put(k, cons(nf, tag), tail(pr)) if al_truthy(tmp) else tail(pr))
        return xa_air_l_finish_args(
            ctag,
            cdata,
            vnames,
            env,
            cons([sym("sp-call"), obj, nf, tag, tmp, og, prev], kstk),
            st1
        )

# Resume after a call planned by xa-air-opt-kb-sp-call: drop its temporary accessor proof, then record that the
# accessor's argument is its struct where the call returned and that a `(? S)` guarded result is nil or an `S`.
def xa_air_opt_kb_sp_call_done(vres, fr, rem, st):
    obj = nth(1, fr)
    og = nth(5, fr)
    st1 = (xa_air_opt_kb_sp_put(xa_air_l_sacc_key(obj), nth(6, fr), st) if al_truthy(nth(4, fr)) else st)
    b = xa_air_l_st_bname(st1)
    ok = (al_eq(head(vres), sym("ok")) and stringp(b))
    st2 = (
        xa_air_opt_kb_sp_add(obj, sym("st"), nth(2, fr), nth(3, fr), None, b, st1)
        if (al_truthy(ok) and stringp(obj))
        else st1
    )
    st3 = (
        xa_air_opt_kb_sp_add(nth(1, vres), sym("ost"), head(og), tail(og), sym("all"), None, st2)
        if (al_truthy(ok) and pairp(og))
        else st2
    )
    return xa_air_l_cont(vres, rem, st3)

# Before the branch on `(h.null? v)` closes the open block: a covering `ost` proof of `v` becomes an `st` proof on
# the edge to the non-nil target `nn-b` (none when both targets coincide).
def xa_air_opt_kb_sp_narrow(v, nn_b, nil_b, st):
    if ((not stringp(v)) or
        al_equal(nn_b, nil_b) or
        (not stringp(xa_air_l_st_bname(st))) or
        (xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st)) is None)):
        return st
    else:
        pr = xa_air_opt_kb_sp_find(v, sym("ost"), None, None, st)
        if (head(pr) is None):
            return tail(pr)
        else:
            return xa_air_opt_kb_sp_add(v, sym("st"), nth(1, head(pr)), nth(2, head(pr)), xa_air_l_st_bname(st), nn_b, tail(pr))

# `(nf . tag)` when `e` is the synthesized boxed struct shape test `(and (__xa_plain_vec_p p) (__xa_b_fx=
# (__xa_b_vec-len p) K) (__xa_b_eq (__xa_b_vec-ref p 0) (quote TAG)))` of symbol `p` (nf = K - 1), else nil.
def xa_air_opt_kb_sp_shape(e, p):
    if (al_truthy(xa_air_proper_list_p(e)) and
        al_num_eq(xa_list_len(e), 4) and
        al_eq(head(e), sym("and"))):
        a = nth(1, e)
        b = nth(2, e)
        c = nth(3, e)
        if (al_equal(a, [sym("__xa_plain_vec_p"), p]) and
            al_truthy(xa_air_proper_list_p(b)) and
            al_num_eq(xa_list_len(b), 3) and
            al_eq(head(b), sym("__xa_b_fx=")) and
            al_equal(nth(1, b), [sym("__xa_b_vec-len"), p]) and
            numberp(nth(2, b)) and
            (not f64p(nth(2, b))) and
            (nth(2, b) >= 1) and
            al_truthy(xa_air_proper_list_p(c)) and
            al_num_eq(xa_list_len(c), 3) and
            al_eq(head(c), sym("__xa_b_eq")) and
            al_equal(nth(1, c), [sym("__xa_b_vec-ref"), p, 0]) and
            al_truthy(xa_air_proper_list_p(nth(2, c))) and
            al_num_eq(xa_list_len(nth(2, c)), 2) and
            al_eq(head(nth(2, c)), sym("quote")) and
            symbolp(nth(1, nth(2, c))) and
            (not (nth(1, nth(2, c)) is None))):
            return cons(al_wrap((nth(2, b) - 1)), symbol_to_string(nth(1, nth(2, c))))
        else:
            return None
    else:
        return None

# Record the shape proof an `if` test `tst` gives its then block `thn-b`: `(or (__xa_b_null p) SHAPE)` proves the
# value of symbol `p` nil or the struct (`ost`), `SHAPE` alone proves the struct (`st`).
def xa_air_opt_kb_sp_guard(tst, env, thn_b, st):
    orp = (
        (
            (
                (
                    (
                        al_bool(al_num_eq(xa_list_len(nth(1, tst)), 2)) and
                        al_eq(head(nth(1, tst)), sym("__xa_b_null"))
                    )
                    if al_truthy(xa_air_proper_list_p(nth(1, tst)))
                    else None
                )
                if al_eq(head(tst), sym("or"))
                else None
            )
            if al_num_eq(xa_list_len(tst), 3)
            else None
        )
        if al_truthy(xa_air_proper_list_p(tst))
        else None
    )
    p = (nth(1, nth(1, tst)) if al_truthy(orp) else (nth(1, nth(1, tst)) if (al_truthy(xa_air_proper_list_p(tst)) and al_num_eq(xa_list_len(tst), 4) and pairp(nth(1, tst))) else None))
    s = (
        xa_air_opt_kb_sp_shape((nth(2, tst) if al_truthy(orp) else tst), p)
        if (symbolp(p) and (not (p is None)) and (not al_eq(p, True)))
        else None
    )
    v = (None if (s is None) else xa_sb_get_val(symbol_to_string(p), env))
    if stringp(v):
        return xa_air_opt_kb_sp_add(v, (sym("ost") if al_truthy(orp) else sym("st")), head(s), tail(s), None, thn_b, st)
    else:
        return st

# True when `op` is a 100% pure, non-memory, non-trapping AIR-L op safe to sink down the dominator tree.
# local
def xa_air_cs_pure_op_p(op):
    n = al_len(op)
    if (n < 4):
        return None
    else:
        c0 = al_at(op, 0)
        c2 = al_at(op, 2)
        if al_num_eq(c0, 104):
            return al_equal(op, "h.const")
        elif (not (al_num_eq(c0, 108) and al_num_eq(al_at(op, 1), 46))):
            return None
        elif al_num_eq(c2, 97):
            return (al_equal(op, "l.add") or al_equal(op, "l.and"))
        elif al_num_eq(c2, 101):
            return al_equal(op, "l.eq")
        elif al_num_eq(c2, 102):
            return al_equal(op, "l.fix.word")
        elif al_num_eq(c2, 103):
            return (al_equal(op, "l.gt") or al_equal(op, "l.ge"))
        elif al_num_eq(c2, 108):
            return (al_equal(op, "l.lt") or al_equal(op, "l.le"))
        elif al_num_eq(c2, 110):
            return (al_equal(op, "l.ne") or (al_equal(op, "l.neg") or al_equal(op, "l.not")))
        elif al_num_eq(c2, 111):
            return al_equal(op, "l.or")
        elif al_num_eq(c2, 115):
            return (
                al_equal(op, "l.shl") or
                (
                    al_equal(op, "l.sar") or
                    (al_equal(op, "l.shr") or (al_equal(op, "l.sub") or al_equal(op, "l.sext")))
                )
            )
        elif al_num_eq(c2, 116):
            return al_equal(op, "l.trunc")
        elif al_num_eq(c2, 117):
            return (
                al_equal(op, "l.ult") or
                (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
            )
        elif al_num_eq(c2, 118):
            return al_equal(op, "l.val.bits")
        elif al_num_eq(c2, 120):
            return al_equal(op, "l.xor")
        elif al_num_eq(c2, 122):
            return al_equal(op, "l.zext")
        else:
            return None

# Count `'var` operands in `ops`.
# local
def xa_air_cs_var_cnt(ops, acc: int):
    if (ops is None):
        return acc
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("var")):
        return xa_air_cs_var_cnt(tail(ops), al_wrap((acc + 1)))
    else:
        return xa_air_cs_var_cnt(tail(ops), acc)

# Update `ub-m` (`var -> (map blk-id -> count)`) adding `delta` (`+1` or `-1`) at block `b` for each `'var` in `ops`.
# local
def xa_air_cs_add_ops(ops, b: int, delta: int, ub_m):
    if (ops is None):
        return ub_m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("var")):
            vn = xa_air_v_op_arg1(op)
            bm0 = ub_m.get(vn)
            bm = ({} if (bm0 is None) else bm0)
            c0 = (lambda v: (0 if (v is None) else v))(bm.get(b))
            c1 = al_wrap((c0 + delta))
            bm1 = (map_del(bm, b) if (c1 <= 0) else map_put(bm, b, c1))
            return xa_air_cs_add_ops(tail(ops), b, delta, map_put(ub_m, vn, bm1))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_cs_add_ops(xa_append_fast(nth(2, op), tail(ops)), b, delta, ub_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_cs_add_ops(cons(nth(2, op), tail(ops)), b, delta, ub_m)
        else:
            return xa_air_cs_add_ops(tail(ops), b, delta, ub_m)

# Build initial `ub-m` across all blocks in `rpo`.
# local
def xa_air_cs_build_ub(rpo, blocks: list[Any], ub_m):
    if (rpo is None):
        return ub_m
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        m1 = xa_air_cs_build_ub_is(iv, 0, al_len(iv), b, ub_m)
        tm = xa_air_blk_term(blk)
        m2 = (m1 if (tm is None) else xa_air_cs_add_ops(xa_air_term_args(tm), b, 1, m1))
        return xa_air_cs_build_ub(tail(rpo), blocks, m2)

# Records per-block operand use counts from instruction vector `iv` into `ub-m`.
# local
def xa_air_cs_build_ub_is(iv: list[Any], i: int, n: int, b: int, ub_m):
    if (i >= n):
        return ub_m
    else:
        return xa_air_cs_build_ub_is(iv, al_wrap((i + 1)), n, b, xa_air_cs_add_ops(xa_air_inst_args(al_vec_ref(iv, i)), b, 1, ub_m))

# Collect natural-loop back-edge sources grouped by header block ID `h -> (list u ...)`.
# local
def xa_air_cs_back_edges(rpo, blocks: list[Any], blkidx, idom, acc):
    if (rpo is None):
        return acc
    else:
        u = head(rpo)
        tm = xa_air_blk_term(al_vec_ref(blocks, u))
        acc1 = (acc if (tm is None) else xa_air_cs_be_ops(xa_air_term_args(tm), u, blkidx, idom, acc))
        return xa_air_cs_back_edges(tail(rpo), blocks, blkidx, idom, acc1)

# Collects retreating back-edges `b -> h` from terminator operands `ops` using dominator relation `idom`.
# local
def xa_air_cs_be_ops(ops, u: int, blkidx, idom, acc):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            h = blkidx.get(str(xa_air_v_op_arg1(op)))
            return xa_air_cs_be_ops(tail(ops), u, blkidx, idom, (
                map_put(acc, h, cons(u, acc.get(h)))
                if ((not (h is None)) and al_truthy(xa_air_v_dom_p(h, u, idom)))
                else acc
            ))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_cs_be_ops(cons(nth(2, op), tail(ops)), u, blkidx, idom, acc)
        else:
            return xa_air_cs_be_ops(tail(ops), u, blkidx, idom, acc)

# Compute exact natural-loop nesting depth per block ID from header -> back-edge-srcs map `be-m`.
# local
def xa_air_cs_loop_depths(hdrs, be_m, preds_m, dm):
    if (hdrs is None):
        return dm
    else:
        h = head(hdrs)
        body = xa_air_cs_loop_bfs(be_m.get(h), h, preds_m, map_put({}, h, True))
        return xa_air_cs_loop_depths(tail(hdrs), be_m, preds_m, xa_air_cs_inc_depth(map_keys(body), dm))

# Computes the natural-loop block set of header `h` by reverse BFS from its back-edge sources.
# local
def xa_air_cs_loop_bfs(wl, h: int, preds_m, seen):
    if (wl is None):
        return seen
    else:
        x = head(wl)
        if (x in seen):
            return xa_air_cs_loop_bfs(tail(wl), h, preds_m, seen)
        else:
            return xa_air_cs_loop_bfs(xa_append_fast(preds_m.get(x), tail(wl)), h, preds_m, map_put(seen, x, True))

# Increments loop nesting depth in `dm` for every block in one natural loop body.
# local
def xa_air_cs_inc_depth(ks, dm):
    if (ks is None):
        return dm
    else:
        k = head(ks)
        return xa_air_cs_inc_depth(tail(ks), map_put(dm, k, al_wrap(((lambda v: (0 if (v is None) else v))(dm.get(k)) + 1))))

# Dominator-tree LCA of block IDs `a` and `b` using `idom` and `rpo-pos`.
# local
def xa_air_cs_lca2(a: int, b: int, idom, rpo_pos):
    if al_num_eq(a, b):
        return a
    elif (rpo_pos.get(a) > rpo_pos.get(b)):
        return xa_air_cs_lca2(idom.get(a), b, idom, rpo_pos)
    else:
        return xa_air_cs_lca2(a, idom.get(b), idom, rpo_pos)

# Computes the dominator-tree LCA of a non-empty list of user block ids.
# local
def xa_air_cs_lca_list(bs, cur, idom, rpo_pos):
    if (bs is None):
        return cur
    else:
        return xa_air_cs_lca_list(tail(bs), xa_air_cs_lca2(cur, head(bs), idom, rpo_pos), idom, rpo_pos)

# Sink pure instructions in reverse-RPO + reverse-inst order down to their dominator-tree LCA target `T`.
# True when `iv` contains a `call.rt` to `rt_fbip_*_vec_set` (never sink into PTW vector-set fallback blocks before PTW runs!).
# local
def xa_air_cs_has_fbip_p(iv: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call.rt") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_truthy((
                lambda rn:
                    (
                        al_equal(rn, "rt_fbip_i32_vec_set") or
                        (
                            al_equal(rn, "rt_fbip_i64_vec_set") or
                            (
                                al_equal(rn, "rt_fbip_u8_vec_set") or
                                (
                                    al_equal(rn, "rt_fbip_f64_vec_set") or
                                    (al_equal(rn, "rt_fbip_f32_vec_set") or al_equal(rn, "rt_fbip_vec_set"))
                                )
                            )
                        )
                    )
            )(str(xa_air_v_op_arg1(head(as_)))))):
            return True
        else:
            return xa_air_cs_has_fbip_p(iv, al_wrap((i + 1)), n)

# True when `attrs` contains only ordinary fixnum/tag0 annotations (excludes CT/secret or special attributes).
# local
def xa_air_cs_attrs_ok_p(attrs):
    if (attrs is None):
        return True
    elif (pairp(head(attrs)) and
        al_truthy((
            lambda k:
                (al_equal(k, "k0") or (al_equal(k, "k1") or al_equal(k, "tag0")))
        )(str(head(head(attrs)))))):
        return xa_air_cs_attrs_ok_p(tail(attrs))
    else:
        return None

# True when any block in `blocks[b..nb)` contains `h.arena.exit` (prevents sinking any load across an arena exit).
# local
def xa_air_cs_has_aexit_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_cs_blk_aexit_p(iv, 0, al_len(iv))):
            return True
        else:
            return xa_air_cs_has_aexit_p(blocks, al_wrap((b + 1)), nb)

# Scans one block's instructions for `h.arena.exit`.
# local
def xa_air_cs_blk_aexit_p(iv: list[Any], i: int, n: int):
    if (i >= n):
        return None
    elif al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(iv, i))), "h.arena.exit"):
        return True
    else:
        return xa_air_cs_blk_aexit_p(iv, al_wrap((i + 1)), n)

# Walks blocks in reverse RPO, sinking eligible pure instructions toward their user-block LCA.
# local
def xa_air_cs_rrpo(rrpo, blocks: list[Any], valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, ub_m, sunk_m, keep_m, chg):
    if (rrpo is None):
        return [sunk_m, keep_m, chg]
    else:
        b = head(rrpo)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        db = (lambda v: (0 if (v is None) else v))(dm.get(b))
        r = xa_air_cs_scan_blk(iv, al_wrap((al_len(iv) - 1)), b, db, blocks, valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, ub_m, sunk_m, None, None)
        return xa_air_cs_rrpo(tail(rrpo), blocks, valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, nth(0, r), nth(1, r), (map_put(keep_m, b, nth(2, r)) if al_truthy(nth(3, r)) else keep_m), (chg if al_truthy(chg) else nth(3, r)))

# Scans block `b` backward and sinks pure single-result instructions into dominated colder/lower-depth blocks.
# local
def xa_air_cs_scan_blk(iv: list[Any], i: int, b: int, db: int, blocks: list[Any], valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, ub_m, sunk_m, kept, bchg):
    if (i < 0):
        return [ub_m, sunk_m, kept, bchg]
    else:
        ins = al_vec_ref(iv, i)
        dsts = xa_air_inst_dsts(ins)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        imm_str_len = (
            (
                (
                    (
                        xa_air_opt_licm_vec_len_args_p(as_, valtbl)
                        if al_equal(nth(2, as_), [sym("imm-i"), 6])
                        else None
                    )
                    if al_num_eq(xa_list_len(as_), 3)
                    else None
                )
                if al_equal(op, "l.load")
                else None
            )
            if (not al_truthy(has_aexit))
            else None
        )
        one = (
            (
                (
                    (
                        al_or(xa_air_cs_pure_op_p(op), lambda: imm_str_len)
                        if al_truthy(xa_air_cs_attrs_ok_p(xa_air_inst_attrs(ins)))
                        else None
                    )
                    if (xa_air_inst_facts(ins) is None)
                    else None
                )
                if (tail(dsts) is None)
                else None
            )
            if pairp(dsts)
            else None
        )
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        dty = (str(xa_air_v_dst_type(head(dsts))) if al_truthy(one) else "")
        bm = (ub_m.get(d0) if (al_truthy(one) and (not (d0 in frefs))) else None)
        uks = (map_keys(bm) if ((not (bm is None)) and (al_len(bm) > 0)) else None)
        tgt = (xa_air_cs_lca_list(tail(uks), head(uks), idom, rpo_pos) if pairp(uks) else None)
        dt = (9999 if (tgt is None) else (lambda v: (0 if (v is None) else v))(dm.get(tgt)))
        tblk = (None if (tgt is None) else al_vec_ref(blocks, tgt))
        tattrs = (None if (tblk is None) else xa_air_blk_attrs(tblk))
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            True
                                            if (dt < db)
                                            else al_or(xa_air_v_has_attr_p(tattrs, "cold"), lambda: xa_air_v_has_attr_p(tattrs, "pwf-cold"))
                                        )
                                        if (not al_truthy(xa_air_cs_has_fbip_p(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)))))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, tgt, d0)))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(tattrs, "handler")))
                                else None
                            )
                            if al_truthy((nomv if al_truthy(nomv) else (al_bool((dt < db)) or al_bool((not al_equal(dty, "val"))))))
                            else None
                        )
                        if al_truthy(xa_air_v_dom_p(b, tgt, idom))
                        else None
                    )
                    if (dt <= db)
                    else None
                )
                if (not al_num_eq(tgt, b))
                else None
            )
            if (not (tgt is None))
            else None
        )
        if al_truthy(ok):
            ub1 = xa_air_cs_add_ops(as_, tgt, 1, xa_air_cs_add_ops(as_, b, -1, ub_m))
            sm1 = map_put(sunk_m, tgt, cons(ins, sunk_m.get(tgt)))
            return xa_air_cs_scan_blk(iv, al_wrap((i - 1)), b, db, blocks, valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, ub1, sm1, kept, True)
        else:
            return xa_air_cs_scan_blk(iv, al_wrap((i - 1)), b, db, blocks, valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, ub_m, sunk_m, cons(ins, kept), bchg)

# Rebuilds the block vector by removing sunk instructions from source blocks and inserting them after target pinned prefixes.
# local
def xa_air_cs_rebuild_blks(blocks: list[Any], b: int, nb: int, sunk_m, keep_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        sk = sunk_m.get(b)
        has_k = al_bool((b in keep_m))
        return xa_air_cs_rebuild_blks(blocks, al_wrap((b + 1)), nb, sunk_m, keep_m, cons(
            (
                blk
                if ((sk is None) and (not al_truthy(has_k)))
                else (
                    lambda body:
                        (
                            lambda nins:
                                xa_air_mk_blk(
                                    b,
                                    xa_air_blk_name(blk),
                                    xa_air_blk_params(blk),
                                    nins,
                                    xa_air_blk_term(blk),
                                    xa_air_blk_attrs(blk)
                                )
                        )(xa_air_list_to_vec((body if (sk is None) else xa_air_r1_prepend_list(sk, body))))
                )((
                        keep_m.get(b)
                        if al_truthy(has_k)
                        else reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), None))
                    ))
            ),
            acc
        ))

# `-O2` general pure cold/exit code sinking pass: sinks pure non-memory ops to dominator-tree LCA (`depth[T] <= depth[B]`).
def xa_air_opt_l_cold_sink_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if ((nb <= 2) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_cs_has_aexit_p(blocks, 0, nb))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if ((not al_num_eq(xa_list_len(rpo), nb)) or al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))):
            return fn
        else:
            rpo_pos = xa_air_opt_build_rpo_num(rpo, 0, {})
            be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, {})
            dm = xa_air_cs_loop_depths(map_keys(be_m), be_m, preds_m, {})
            frefs = xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            ub_m = xa_air_cs_build_ub(rpo, blocks, {})
            nomv = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "sv-nomv")
            has_aexit = xa_air_cs_has_aexit_p(blocks, 0, nb)
            r = xa_air_cs_rrpo(reverse(rpo), blocks, xa_air_fn_valtbl(fn), nomv, has_aexit, idom, rpo_pos, dm, frefs, ub_m, {}, {}, None)
            if (not al_truthy(nth(2, r))):
                return fn
            else:
                return xa_air_opt_rebuild_fn_bi(
                    fn,
                    xa_air_cs_rebuild_blks(blocks, 0, nb, nth(0, r), nth(1, r), None),
                    blkidx
                )

