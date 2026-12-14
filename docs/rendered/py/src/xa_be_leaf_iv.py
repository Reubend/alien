# [Alien pure view (python) | 257 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# 2^63, 2^64 and the signed/unsigned word bounds.
def xa_be_leaf_iv_p63():
    return 9223372036854775808

def xa_be_leaf_iv_p64():
    return 18446744073709551616

def xa_be_leaf_iv_smin():
    return -9223372036854775808

def xa_be_leaf_iv_smax():
    return 9223372036854775807

def xa_be_leaf_iv_umax():
    return 18446744073709551615

# Exact integer minimum / maximum.
def xa_be_leaf_iv_min(a, b):
    if (a < b):
        return a
    else:
        return b

def xa_be_leaf_iv_max(a, b):
    if (a < b):
        return b
    else:
        return a

# Exact 2^k for 0 <= k.
def xa_be_leaf_iv_pow2(k):
    return xa_be_leaf_iv_pow2_acc(k, 1)

def xa_be_leaf_iv_pow2_acc(k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_be_leaf_iv_pow2_acc(al_wrap((k - 1)), (2 * acc))

# Floor division of exact integer x by positive d (exact for negative x too).
def xa_be_leaf_iv_fdiv(x, d):
    return al_div((x - (x % d)), d)

# Round x up / down to a multiple of 8.
def xa_be_leaf_iv_ceil8(x):
    if al_num_eq((x % 8), 0):
        return x
    else:
        return (x + (8 - (x % 8)))

def xa_be_leaf_iv_floor8(x):
    return (x - (x % 8))

# Smallest 2^k - 1 >= max(a, b) for non-negative a, b (`bit_ceil_mask`).
def xa_be_leaf_iv_bcm(a, b):
    return xa_be_leaf_iv_bcm_loop(xa_be_leaf_iv_max(a, b), 0)

def xa_be_leaf_iv_bcm_loop(m, acc):
    if (m <= acc):
        return acc
    else:
        return xa_be_leaf_iv_bcm_loop(m, ((acc * 2) + 1))

# Put every `key value` pair of the flat list kvs into map m.
def xa_be_leaf_iv_puts(m, kvs):
    if ((kvs is None) or (tail(kvs) is None)):
        return m
    else:
        return xa_be_leaf_iv_puts(map_put(m, head(kvs), nth(1, kvs)), tail(tail(kvs)))

# Field accessors.
def xa_be_leaf_iv_lo(v):
    return v[0]

def xa_be_leaf_iv_hi(v):
    return v[1]

def xa_be_leaf_iv_ulo(v):
    return v[2]

def xa_be_leaf_iv_uhi(v):
    return v[3]

def xa_be_leaf_iv_z(v):
    return v[4]

# The top word `(top_s, top_u, Z = false)`.
def xa_be_leaf_iv_top():
    return [xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), None]

# True when AV v is the top word.
def xa_be_leaf_iv_top_p(v):
    return (
        vecp(v) and
        (
            al_bool(al_num_eq(xa_be_leaf_iv_lo(v), xa_be_leaf_iv_smin())) and
            (
                al_bool(al_num_eq(xa_be_leaf_iv_hi(v), xa_be_leaf_iv_smax())) and
                (
                    al_bool(al_num_eq(xa_be_leaf_iv_ulo(v), 0)) and
                    (
                        al_bool(al_num_eq(xa_be_leaf_iv_uhi(v), xa_be_leaf_iv_umax())) and
                        al_bool((not al_truthy(xa_be_leaf_iv_z(v))))
                    )
                )
            )
        )
    )

# One bridging + Z-rounding pass: `lo >= 0 -> U := U intersect S`, `uhi <= 2^63 - 1 -> S := S intersect U` (the ONLY
# cross-view inference), and `Z` rounds both views inward to multiples of 8.
def xa_be_leaf_iv_bridge(lo, hi, ulo, uhi, z):
    u1lo = (xa_be_leaf_iv_max(ulo, lo) if (lo >= 0) else ulo)
    u1hi = (xa_be_leaf_iv_min(uhi, hi) if (lo >= 0) else uhi)
    s1lo = (xa_be_leaf_iv_max(lo, u1lo) if (u1hi <= xa_be_leaf_iv_smax()) else lo)
    s1hi = (xa_be_leaf_iv_min(hi, u1hi) if (u1hi <= xa_be_leaf_iv_smax()) else hi)
    if al_truthy(z):
        return [
            xa_be_leaf_iv_ceil8(s1lo),
            xa_be_leaf_iv_floor8(s1hi),
            xa_be_leaf_iv_ceil8(u1lo),
            xa_be_leaf_iv_floor8(u1hi)
        ]
    else:
        return [s1lo, s1hi, u1lo, u1hi]

# Normalize raw bounds into an AV: clamp to the word ranges, bridge twice, and return 'bot when any view is empty
# (an inverted interval is never stored).
def xa_be_leaf_iv_norm(lo, hi, ulo, uhi, z):
    b1 = xa_be_leaf_iv_bridge(xa_be_leaf_iv_max(lo, xa_be_leaf_iv_smin()), xa_be_leaf_iv_min(hi, xa_be_leaf_iv_smax()), xa_be_leaf_iv_max(ulo, 0), xa_be_leaf_iv_min(uhi, xa_be_leaf_iv_umax()), z)
    b2 = xa_be_leaf_iv_bridge(nth(0, b1), nth(1, b1), nth(2, b1), nth(3, b1), z)
    if ((nth(0, b2) > nth(1, b2)) or (nth(2, b2) > nth(3, b2))):
        return sym("bot")
    else:
        return [nth(0, b2), nth(1, b2), nth(2, b2), nth(3, b2), (True if al_truthy(z) else None)]

# An AV from a signed interval only (top unsigned view), or top_s when `ok` is false or the bounds leave the word.
def xa_be_leaf_iv_sv(ok, lo, hi, z):
    if (al_truthy(ok) and (lo >= xa_be_leaf_iv_smin()) and (hi <= xa_be_leaf_iv_smax()) and (lo <= hi)):
        return xa_be_leaf_iv_norm(lo, hi, 0, xa_be_leaf_iv_umax(), z)
    else:
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), z)

# Combine an S result `sv` and a U result `(uok ulo uhi)` into one AV (each view keeps its own proof).
def xa_be_leaf_iv_su(sv, uok, ulo, uhi, z):
    u_ok = (
        (al_bool((ulo >= 0)) and (al_bool((uhi <= xa_be_leaf_iv_umax())) and al_bool((ulo <= uhi))))
        if al_truthy(uok)
        else None
    )
    if al_eq(sv, sym("bot")):
        return sym("bot")
    else:
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_lo(sv), xa_be_leaf_iv_hi(sv), (ulo if al_truthy(u_ok) else 0), (uhi if al_truthy(u_ok) else xa_be_leaf_iv_umax()), z)

# Hull (non-loop block-parameter join); 'bot is the identity.
def xa_be_leaf_iv_join(a, b):
    if al_eq(a, sym("bot")):
        return b
    elif al_eq(b, sym("bot")):
        return a
    else:
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_min(xa_be_leaf_iv_lo(a), xa_be_leaf_iv_lo(b)), xa_be_leaf_iv_max(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_hi(b)), xa_be_leaf_iv_min(xa_be_leaf_iv_ulo(a), xa_be_leaf_iv_ulo(b)), xa_be_leaf_iv_max(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_uhi(b)), (xa_be_leaf_iv_z(b) if al_truthy(xa_be_leaf_iv_z(a)) else None))

# Intersection (refinement); 'bot when empty.
def xa_be_leaf_iv_meet(a, b):
    if (al_eq(a, sym("bot")) or al_eq(b, sym("bot"))):
        return sym("bot")
    elif (a is None):
        return b
    elif (b is None):
        return a
    else:
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_max(xa_be_leaf_iv_lo(a), xa_be_leaf_iv_lo(b)), xa_be_leaf_iv_min(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_hi(b)), xa_be_leaf_iv_max(xa_be_leaf_iv_ulo(a), xa_be_leaf_iv_ulo(b)), xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_uhi(b)), al_or(xa_be_leaf_iv_z(a), lambda: xa_be_leaf_iv_z(b)))

# Containment `a subset-of b` (every concretization of a is one of b).
def xa_be_leaf_iv_leq(a, b):
    if al_eq(a, sym("bot")):
        return True
    elif al_eq(b, sym("bot")):
        return None
    else:
        return (
            (
                (
                    (
                        (True if (not al_truthy(xa_be_leaf_iv_z(b))) else xa_be_leaf_iv_z(a))
                        if (xa_be_leaf_iv_uhi(a) <= xa_be_leaf_iv_uhi(b))
                        else None
                    )
                    if (xa_be_leaf_iv_ulo(a) >= xa_be_leaf_iv_ulo(b))
                    else None
                )
                if (xa_be_leaf_iv_hi(a) <= xa_be_leaf_iv_hi(b))
                else None
            )
            if (xa_be_leaf_iv_lo(a) >= xa_be_leaf_iv_lo(b))
            else None
        )

# Exact equality of two AVs.
def xa_be_leaf_iv_eqv(a, b):
    return (xa_be_leaf_iv_leq(b, a) if al_truthy(xa_be_leaf_iv_leq(a, b)) else None)

# Raw `i64` immediate k normalized to its 64-bit machine word FIRST (Sol R4-1): `u = k mod 2^64`,
# `s = u - 2^64` if `u >= 2^63`; returns `(s . u)`.
def xa_be_leaf_iv_word(k):
    u = (k % xa_be_leaf_iv_p64())
    return cons(((u - xa_be_leaf_iv_p64()) if (u >= xa_be_leaf_iv_p63()) else u), u)

# The singleton AV of raw immediate k: `S = [s, s]`, `U = [u, u]`, `Z = ((u & 7) == 0)`.
def xa_be_leaf_iv_const(k):
    w = xa_be_leaf_iv_word(k)
    return [head(w), head(w), tail(w), tail(w), al_bool(al_num_eq((tail(w) % 8), 0))]

# Signed 61-bit fixnum range check of a raw `h.const` integer (NO wrapping: an out-of-range n is a BigInt).
def xa_be_leaf_iv_fix_p(n):
    return (numberp(n) and (al_bool((n >= -1152921504606846976)) and al_bool((n <= 1152921504606846975))))

# Representation-tag seed of a packed parameter word (Section 3.3 Seeds), or nil for a tag with no word seed.
def xa_be_leaf_iv_seed(tag):
    if al_equal(tag, "tagged-56-ptr"):
        return xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(59) - 8), 0, xa_be_leaf_iv_umax(), True)
    elif al_equal(tag, "tagged-61-signed"):
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), (xa_be_leaf_iv_p63() - 8), 0, xa_be_leaf_iv_umax(), True)
    elif al_equal(tag, "tagged-60-unsigned"):
        return xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_p63() - 8), 0, xa_be_leaf_iv_umax(), True)
    elif al_equal(tag, "raw-i32"):
        return xa_be_leaf_iv_norm((0 - xa_be_leaf_iv_pow2(34)), (xa_be_leaf_iv_pow2(34) - 8), 0, xa_be_leaf_iv_umax(), True)
    elif al_equal(tag, "raw-u32"):
        return xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(35) - 8), 0, xa_be_leaf_iv_umax(), True)
    elif al_equal(tag, "raw-u64-mod"):
        return xa_be_leaf_iv_top()
    elif al_equal(tag, "raw-bool"):
        return xa_be_leaf_iv_norm(0, 1, 0, 1, None)
    else:
        return None

# Normalized immediate shift count `u` when operand o is `(imm-i k)` with `0 <= u <= 63`, else nil (Sol R3-1).
def xa_be_leaf_iv_shcnt(o):
    if (pairp(o) and al_eq(head(o), sym("imm-i")) and numberp(nth(1, o))):
        u = tail(xa_be_leaf_iv_word(nth(1, o)))
        if (u <= 63):
            return u
        else:
            return None
    else:
        return None

# Normalized `(s . u)` word of operand o when it is an `(imm-i k)` immediate, else nil.
def xa_be_leaf_iv_immw(o):
    if (pairp(o) and al_eq(head(o), sym("imm-i")) and numberp(nth(1, o))):
        return xa_be_leaf_iv_word(nth(1, o))
    else:
        return None

# Bit width of a raw integer AIR type string (b1 counts as 1), or nil.
def xa_be_leaf_iv_width(ty):
    if al_equal(ty, "i8"):
        return 8
    elif al_equal(ty, "i16"):
        return 16
    elif al_equal(ty, "i32"):
        return 32
    elif al_equal(ty, "i64"):
        return 64
    elif al_equal(ty, "b1"):
        return 1
    else:
        return None

# `l.add` / `l.sub` exact S and U views with Z when both operands have Z.
def xa_be_leaf_iv_addsub(sub_p, a, b):
    lo = (
        (xa_be_leaf_iv_lo(a) - xa_be_leaf_iv_hi(b))
        if al_truthy(sub_p)
        else (xa_be_leaf_iv_lo(a) + xa_be_leaf_iv_lo(b))
    )
    hi = (
        (xa_be_leaf_iv_hi(a) - xa_be_leaf_iv_lo(b))
        if al_truthy(sub_p)
        else (xa_be_leaf_iv_hi(a) + xa_be_leaf_iv_hi(b))
    )
    z = (xa_be_leaf_iv_z(b) if al_truthy(xa_be_leaf_iv_z(a)) else None)
    sv = xa_be_leaf_iv_sv(True, lo, hi, z)
    if al_truthy(sub_p):
        return xa_be_leaf_iv_su(sv, al_bool((xa_be_leaf_iv_ulo(a) >= xa_be_leaf_iv_uhi(b))), (xa_be_leaf_iv_ulo(a) - xa_be_leaf_iv_uhi(b)), (xa_be_leaf_iv_uhi(a) - xa_be_leaf_iv_ulo(b)), z)
    else:
        return xa_be_leaf_iv_su(sv, True, (xa_be_leaf_iv_ulo(a) + xa_be_leaf_iv_ulo(b)), (xa_be_leaf_iv_uhi(a) + xa_be_leaf_iv_uhi(b)), z)

# Singleton normalized `(s . u)` word of AV v when either view is a singleton, else nil.
def xa_be_leaf_iv_singw(v):
    if (v is None):
        return None
    elif al_num_eq(xa_be_leaf_iv_lo(v), xa_be_leaf_iv_hi(v)):
        return xa_be_leaf_iv_word(xa_be_leaf_iv_lo(v))
    elif al_num_eq(xa_be_leaf_iv_ulo(v), xa_be_leaf_iv_uhi(v)):
        return xa_be_leaf_iv_word(xa_be_leaf_iv_ulo(v))
    else:
        return None

# `l.mul` (d): constant/singleton factor (either operand order) or general 4-corner exact interval multiply; Z when either.
def xa_be_leaf_iv_mul(a, b, oa, ob):
    wb = (lambda iw: (iw if al_truthy(iw) else xa_be_leaf_iv_singw(b)))(xa_be_leaf_iv_immw(ob))
    wa = (lambda iw: (iw if al_truthy(iw) else xa_be_leaf_iv_singw(a)))(xa_be_leaf_iv_immw(oa))
    x = (b if (wb is None) else a)
    w = (wa if (wb is None) else wb)
    z = al_or(xa_be_leaf_iv_z(a), lambda: xa_be_leaf_iv_z(b))
    if (w is None):
        la = xa_be_leaf_iv_lo(a)
        ha = xa_be_leaf_iv_hi(a)
        lb = xa_be_leaf_iv_lo(b)
        hb = xa_be_leaf_iv_hi(b)
        p1 = (la * lb)
        p2 = (la * hb)
        p3 = (ha * lb)
        p4 = (ha * hb)
        sv = xa_be_leaf_iv_sv(True, xa_be_leaf_iv_min(xa_be_leaf_iv_min(p1, p2), xa_be_leaf_iv_min(p3, p4)), xa_be_leaf_iv_max(xa_be_leaf_iv_max(p1, p2), xa_be_leaf_iv_max(p3, p4)), z)
        return xa_be_leaf_iv_su(sv, True, (xa_be_leaf_iv_ulo(a) * xa_be_leaf_iv_ulo(b)), (xa_be_leaf_iv_uhi(a) * xa_be_leaf_iv_uhi(b)), z)
    else:
        c = head(w)
        p1 = (xa_be_leaf_iv_lo(x) * c)
        p2 = (xa_be_leaf_iv_hi(x) * c)
        sv = xa_be_leaf_iv_sv(True, xa_be_leaf_iv_min(p1, p2), xa_be_leaf_iv_max(p1, p2), z)
        return xa_be_leaf_iv_su(sv, al_bool((c >= 0)), (xa_be_leaf_iv_ulo(x) * c), (xa_be_leaf_iv_uhi(x) * c), z)

# `l.and` with a constant/singleton mask (either order) or general intervals; Z(x) with mask in [0, 7] is 0.
# Exact 64-bit unsigned bitwise AND of non-negative integers `u1`, `u2` (Stage-0 BigInt-safe, zero 61-bit fixnum truncation).
def xa_be_leaf_iv_uand(u1, u2):
    return xa_be_leaf_iv_uand_acc(u1, u2, 1, 0)

def xa_be_leaf_iv_uand_acc(u1, u2, bit, acc):
    if (al_num_eq(u1, 0) or al_num_eq(u2, 0)):
        return acc
    else:
        return xa_be_leaf_iv_uand_acc(al_div(u1, 2), al_div(u2, 2), (bit * 2), ((acc + bit) if (al_num_eq((u1 % 2), 1) and al_num_eq((u2 % 2), 1)) else acc))

def xa_be_leaf_iv_and(a, b, oa, ob):
    wb = (lambda iw: (iw if al_truthy(iw) else xa_be_leaf_iv_singw(b)))(xa_be_leaf_iv_immw(ob))
    wa = (lambda iw: (iw if al_truthy(iw) else xa_be_leaf_iv_singw(a)))(xa_be_leaf_iv_immw(oa))
    x = (b if (wb is None) else a)
    w = (wa if (wb is None) else wb)
    if (al_truthy(wa) and al_truthy(wb)):
        return xa_be_leaf_iv_const(head(xa_be_leaf_iv_word(xa_be_leaf_iv_uand(tail(wa), tail(wb)))))
    elif (w is None):
        z = al_or(xa_be_leaf_iv_z(a), lambda: xa_be_leaf_iv_z(b))
        nn = (al_bool((xa_be_leaf_iv_lo(a) >= 0)) and al_bool((xa_be_leaf_iv_lo(b) >= 0)))
        sv = xa_be_leaf_iv_sv(nn, 0, xa_be_leaf_iv_min(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_hi(b)), z)
        return xa_be_leaf_iv_su(sv, True, 0, xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_uhi(b)), z)
    else:
        ms = head(w)
        mu = tail(w)
        z = al_or(xa_be_leaf_iv_z(x), lambda: al_bool(al_num_eq((mu % 8), 0)))
        if (al_truthy(xa_be_leaf_iv_z(x)) and (ms >= 0) and (ms <= 7)):
            return xa_be_leaf_iv_const(0)
        else:
            return xa_be_leaf_iv_su(xa_be_leaf_iv_sv(al_bool((ms >= 0)), 0, (xa_be_leaf_iv_min(xa_be_leaf_iv_hi(x), ms) if (xa_be_leaf_iv_lo(x) >= 0) else ms), z), True, 0, xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(x), mu), z)

# `l.or` / `l.xor` of non-negative signed intervals; `l.or` also has an unsigned rule. Z when both.
def xa_be_leaf_iv_orxor(xor_p, a, b):
    z = (xa_be_leaf_iv_z(b) if al_truthy(xa_be_leaf_iv_z(a)) else None)
    nn = (al_bool((xa_be_leaf_iv_lo(a) >= 0)) and al_bool((xa_be_leaf_iv_lo(b) >= 0)))
    sv = (
        xa_be_leaf_iv_sv(True, (0 if al_truthy(xor_p) else xa_be_leaf_iv_max(xa_be_leaf_iv_lo(a), xa_be_leaf_iv_lo(b))), xa_be_leaf_iv_bcm(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_hi(b)), z)
        if al_truthy(nn)
        else xa_be_leaf_iv_sv(None, 0, 0, z)
    )
    return xa_be_leaf_iv_su(sv, al_bool((not al_truthy(xor_p))), xa_be_leaf_iv_max(xa_be_leaf_iv_ulo(a), xa_be_leaf_iv_ulo(b)), xa_be_leaf_iv_bcm(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_uhi(b)), z)

# `l.shl` / `l.shr` / `l.sar` by a normalized immediate count `0 <= k <= 63` or a variable count whose proven unsigned
# interval lies inside `[0, 63]` (no mod-64 wrap); any out-of-range immediate count is top with NO Z (Sol R3-1).
def xa_be_leaf_iv_shift(op, a, ob):
    return xa_be_leaf_iv_shift2(op, a, None, ob)

def xa_be_leaf_iv_shift2(op, a, b, ob):
    imm_p = (pairp(ob) and al_eq(head(ob), sym("imm-i")))
    k = (xa_be_leaf_iv_shcnt(ob) if al_truthy(imm_p) else None)
    var_ok = (
        al_bool((not al_truthy(imm_p))) and
        (
            pairp(ob) and
            (
                al_eq(head(ob), sym("var")) and
                (al_bool((not (b is None))) and al_bool((xa_be_leaf_iv_uhi(b) <= 63)))
            )
        )
    )
    if (not (k is None)):
        return xa_be_leaf_iv_shift_rng(op, a, k, k)
    elif al_truthy(var_ok):
        return xa_be_leaf_iv_shift_rng(op, a, xa_be_leaf_iv_ulo(b), xa_be_leaf_iv_uhi(b))
    elif (al_equal(op, "l.shl") and
        pairp(ob) and
        al_eq(head(ob), sym("var")) and
        al_truthy(xa_be_leaf_iv_z(a))):
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), True)
    else:
        return xa_be_leaf_iv_top()

# Exact `l.shl` / `l.shr` / `l.sar` over proven shift-count range `0 <= klo <= khi <= 63`.
def xa_be_leaf_iv_shift_rng(op, a, klo, khi):
    plo = xa_be_leaf_iv_pow2(klo)
    phi = xa_be_leaf_iv_pow2(khi)
    if al_equal(op, "l.shl"):
        z = (True if (klo >= 3) else xa_be_leaf_iv_z(a))
        alo = xa_be_leaf_iv_lo(a)
        ahi = xa_be_leaf_iv_hi(a)
        slo = ((alo * plo) if (alo >= 0) else (alo * phi))
        shi = ((ahi * plo) if (ahi <= 0) else (ahi * phi))
        return xa_be_leaf_iv_su(xa_be_leaf_iv_sv(True, slo, shi, z), True, (xa_be_leaf_iv_ulo(a) * plo), (xa_be_leaf_iv_uhi(a) * phi), z)
    elif al_equal(op, "l.shr"):
        return xa_be_leaf_iv_su(xa_be_leaf_iv_sv(al_bool((xa_be_leaf_iv_lo(a) >= 0)), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(a), phi), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(a), plo), None), True, xa_be_leaf_iv_fdiv(xa_be_leaf_iv_ulo(a), phi), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_uhi(a), plo), None)
    else:
        return xa_be_leaf_iv_sv(True, xa_be_leaf_iv_min(xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(a), plo), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(a), phi)), xa_be_leaf_iv_max(xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(a), plo), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(a), phi)), None)

# Exact unbounded range of an overflow-checked op (c): `(lo . hi)`.
def xa_be_leaf_iv_ovf_range(op, a, b):
    if al_equal(op, "l.add.ovf"):
        return cons((xa_be_leaf_iv_lo(a) + xa_be_leaf_iv_lo(b)), (xa_be_leaf_iv_hi(a) + xa_be_leaf_iv_hi(b)))
    elif al_equal(op, "l.sub.ovf"):
        return cons((xa_be_leaf_iv_lo(a) - xa_be_leaf_iv_hi(b)), (xa_be_leaf_iv_hi(a) - xa_be_leaf_iv_lo(b)))
    else:
        p1 = (xa_be_leaf_iv_lo(a) * xa_be_leaf_iv_lo(b))
        p2 = (xa_be_leaf_iv_lo(a) * xa_be_leaf_iv_hi(b))
        p3 = (xa_be_leaf_iv_hi(a) * xa_be_leaf_iv_lo(b))
        p4 = (xa_be_leaf_iv_hi(a) * xa_be_leaf_iv_hi(b))
        return cons(
            xa_be_leaf_iv_min(xa_be_leaf_iv_min(p1, p2), xa_be_leaf_iv_min(p3, p4)),
            xa_be_leaf_iv_max(xa_be_leaf_iv_max(p1, p2), xa_be_leaf_iv_max(p3, p4))
        )

# True when the exact overflow-op range lies inside the signed word, so its flag is the constant false.
def xa_be_leaf_iv_ovf_fits_p(op, a, b):
    r = xa_be_leaf_iv_ovf_range(op, a, b)
    return (al_bool((head(r) >= xa_be_leaf_iv_smin())) and al_bool((tail(r) <= xa_be_leaf_iv_smax())))

# Result `r` of an overflow-checked op: the exact range when it fits, else top_s; Z per (e).
def xa_be_leaf_iv_ovf_val(op, a, b):
    r = xa_be_leaf_iv_ovf_range(op, a, b)
    z = (
        al_or(xa_be_leaf_iv_z(a), lambda: xa_be_leaf_iv_z(b))
        if al_equal(op, "l.mul.ovf")
        else (xa_be_leaf_iv_z(b) if al_truthy(xa_be_leaf_iv_z(a)) else None)
    )
    return xa_be_leaf_iv_sv(xa_be_leaf_iv_ovf_fits_p(op, a, b), head(r), tail(r), z)

# Transfer of one `i64`-destination ALU op over operand AVs `a`, `b` (operands `oa`, `ob`, source type `sty` of the
# first operand for `l.zext`/`l.sext`). Every op without an exact rule is top (Z false).
def xa_be_leaf_iv_xfer(op, a, b, oa, ob, sty):
    if al_equal(op, "l.add"):
        return xa_be_leaf_iv_addsub(None, a, b)
    elif al_equal(op, "l.sub"):
        return xa_be_leaf_iv_addsub(True, a, b)
    elif al_equal(op, "l.mul"):
        return xa_be_leaf_iv_mul(a, b, oa, ob)
    elif al_equal(op, "l.neg"):
        return xa_be_leaf_iv_sv(al_bool((xa_be_leaf_iv_lo(a) > xa_be_leaf_iv_smin())), (0 - xa_be_leaf_iv_hi(a)), (0 - xa_be_leaf_iv_lo(a)), xa_be_leaf_iv_z(a))
    elif al_equal(op, "l.not"):
        return xa_be_leaf_iv_norm((-1 - xa_be_leaf_iv_hi(a)), (-1 - xa_be_leaf_iv_lo(a)), (xa_be_leaf_iv_umax() - xa_be_leaf_iv_uhi(a)), (xa_be_leaf_iv_umax() - xa_be_leaf_iv_ulo(a)), None)
    elif al_equal(op, "l.and"):
        return xa_be_leaf_iv_and(a, b, oa, ob)
    elif al_equal(op, "l.or"):
        return xa_be_leaf_iv_orxor(None, a, b)
    elif al_equal(op, "l.xor"):
        return xa_be_leaf_iv_orxor(True, a, b)
    elif (al_equal(op, "l.shl") or al_equal(op, "l.shr") or al_equal(op, "l.sar")):
        return xa_be_leaf_iv_shift2(op, a, b, ob)
    elif al_equal(op, "l.urem"):
        if (al_truthy(b) and (xa_be_leaf_iv_ulo(b) >= 1)):
            return xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(a), (xa_be_leaf_iv_uhi(b) - 1)), None)
        else:
            return xa_be_leaf_iv_top()
    elif al_equal(op, "l.udiv"):
        if (al_truthy(b) and (xa_be_leaf_iv_ulo(b) >= 1)):
            return xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_ulo(a), xa_be_leaf_iv_uhi(b)), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_uhi(a), xa_be_leaf_iv_ulo(b)), None)
        else:
            return xa_be_leaf_iv_top()
    elif al_equal(op, "l.srem"):
        if (al_truthy(b) and (xa_be_leaf_iv_lo(b) >= 1)):
            return xa_be_leaf_iv_sv(True, (
                0
                if (xa_be_leaf_iv_lo(a) >= 0)
                else xa_be_leaf_iv_max(xa_be_leaf_iv_lo(a), (1 - xa_be_leaf_iv_hi(b)))
            ), (
                0
                if (xa_be_leaf_iv_hi(a) <= 0)
                else xa_be_leaf_iv_min(xa_be_leaf_iv_hi(a), (xa_be_leaf_iv_hi(b) - 1))
            ), None)
        else:
            return xa_be_leaf_iv_top()
    elif al_equal(op, "l.sdiv"):
        if (al_truthy(b) and (xa_be_leaf_iv_lo(a) >= 0) and (xa_be_leaf_iv_lo(b) >= 1)):
            return xa_be_leaf_iv_sv(True, xa_be_leaf_iv_fdiv(xa_be_leaf_iv_lo(a), xa_be_leaf_iv_hi(b)), xa_be_leaf_iv_fdiv(xa_be_leaf_iv_hi(a), xa_be_leaf_iv_lo(b)), None)
        else:
            return xa_be_leaf_iv_top()
    elif al_equal(op, "l.umulh"):
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_fdiv((xa_be_leaf_iv_uhi(a) * xa_be_leaf_iv_uhi(b)), xa_be_leaf_iv_p64()), None)
    elif (al_equal(op, "l.ctz") or al_equal(op, "l.clz")):
        if (not (al_equal(sty, "i64") and vecp(a))):
            return xa_be_leaf_iv_top()
        else:
            if (al_num_eq(xa_be_leaf_iv_ulo(a), 0) and al_num_eq(xa_be_leaf_iv_uhi(a), 0)):
                return xa_be_leaf_iv_const(64)
            elif ((xa_be_leaf_iv_ulo(a) >= 1) or (xa_be_leaf_iv_hi(a) < 0)):
                return xa_be_leaf_iv_norm(0, 63, 0, 63, None)
            else:
                return xa_be_leaf_iv_norm(0, 64, 0, 64, None)
    elif al_equal(op, "l.popcnt"):
        if (not (al_equal(sty, "i64") and vecp(a))):
            return xa_be_leaf_iv_top()
        else:
            if (al_num_eq(xa_be_leaf_iv_ulo(a), 0) and al_num_eq(xa_be_leaf_iv_uhi(a), 0)):
                return xa_be_leaf_iv_const(0)
            elif ((xa_be_leaf_iv_ulo(a) >= 1) or (xa_be_leaf_iv_hi(a) < 0)):
                return xa_be_leaf_iv_norm(1, 64, 1, 64, None)
            else:
                return xa_be_leaf_iv_norm(0, 64, 0, 64, None)
    elif al_equal(op, "l.zext"):
        w = xa_be_leaf_iv_width(sty)
        if (w is None):
            return xa_be_leaf_iv_top()
        elif al_num_eq(w, 64):
            return a
        else:
            return xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(w) - 1), 0, (xa_be_leaf_iv_pow2(w) - 1), None)
    elif al_equal(op, "l.sext"):
        w = xa_be_leaf_iv_width(sty)
        if ((w is None) or al_num_eq(w, 1)):
            return xa_be_leaf_iv_top()
        elif al_num_eq(w, 64):
            return a
        else:
            return xa_be_leaf_iv_sv(True, (0 - xa_be_leaf_iv_pow2(al_wrap((w - 1)))), (xa_be_leaf_iv_pow2(al_wrap((w - 1))) - 1), None)
    else:
        return xa_be_leaf_iv_top()

# Constrain the S (or U when `u-p`) view of v to [lo, hi].
def xa_be_leaf_iv_cs(v, u_p, lo, hi):
    if al_truthy(u_p):
        return xa_be_leaf_iv_meet(v, xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), lo, hi, None))
    else:
        return xa_be_leaf_iv_meet(v, xa_be_leaf_iv_norm(lo, hi, 0, xa_be_leaf_iv_umax(), None))

# Refine `x < y` (strict) or `x <= y` on the S or U view: `(x' . y')`, or 'bot when infeasible.
def xa_be_leaf_iv_rf_lt(x, y, strict, u_p):
    d = (1 if al_truthy(strict) else 0)
    xhi = (xa_be_leaf_iv_uhi(y) if al_truthy(u_p) else xa_be_leaf_iv_hi(y))
    ylo = (xa_be_leaf_iv_ulo(x) if al_truthy(u_p) else xa_be_leaf_iv_lo(x))
    x1 = xa_be_leaf_iv_cs(x, u_p, (0 if al_truthy(u_p) else xa_be_leaf_iv_smin()), (xhi - d))
    y1 = xa_be_leaf_iv_cs(y, u_p, (ylo + d), (xa_be_leaf_iv_umax() if al_truthy(u_p) else xa_be_leaf_iv_smax()))
    if (al_eq(x1, sym("bot")) or al_eq(y1, sym("bot"))):
        return sym("bot")
    else:
        return cons(x1, y1)

# Remove the single word of y from x on both views when y is a singleton in either view and the point sits on a bound
# (x != y). Both views name the SAME word, so a signed singleton c is the unsigned word `c mod 2^64` and an unsigned
# singleton u is the signed word `u - 2^64` when `u >= 2^63`: the unsigned point is never read from a U view that a
# transfer left at top_u (a computed negative singleton such as `(l.sub 0 8)` keeps `U = top_u`).
def xa_be_leaf_iv_rf_ne1(x, y):
    if (al_num_eq(xa_be_leaf_iv_lo(y), xa_be_leaf_iv_hi(y)) or
        al_num_eq(xa_be_leaf_iv_ulo(y), xa_be_leaf_iv_uhi(y))):
        s1 = al_bool(al_num_eq(xa_be_leaf_iv_lo(y), xa_be_leaf_iv_hi(y)))
        u1 = al_bool(al_num_eq(xa_be_leaf_iv_ulo(y), xa_be_leaf_iv_uhi(y)))
        c = (xa_be_leaf_iv_lo(y) if al_truthy(s1) else head(xa_be_leaf_iv_word(xa_be_leaf_iv_ulo(y))))
        cu = (xa_be_leaf_iv_ulo(y) if al_truthy(u1) else tail(xa_be_leaf_iv_word(xa_be_leaf_iv_lo(y))))
        lo = ((c + 1) if al_num_eq(xa_be_leaf_iv_lo(x), c) else xa_be_leaf_iv_lo(x))
        hi = ((c - 1) if al_num_eq(xa_be_leaf_iv_hi(x), c) else xa_be_leaf_iv_hi(x))
        ulo = ((cu + 1) if al_num_eq(xa_be_leaf_iv_ulo(x), cu) else xa_be_leaf_iv_ulo(x))
        uhi = ((cu - 1) if al_num_eq(xa_be_leaf_iv_uhi(x), cu) else xa_be_leaf_iv_uhi(x))
        return xa_be_leaf_iv_norm(lo, hi, ulo, uhi, xa_be_leaf_iv_z(x))
    else:
        return x

# Refine operand AVs `(x . y)` of compare op on edge truth `tv`: `(x' . y')`, 'bot when that edge is infeasible,
# or nil when op is not a refinable compare.
def xa_be_leaf_iv_refine(op, x, y, tv):
    u_p = (
        al_equal(op, "l.ult") or
        (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
    )
    if (al_equal(op, "l.lt") or al_equal(op, "l.ult")):
        if al_truthy(tv):
            return xa_be_leaf_iv_rf_lt(x, y, True, u_p)
        else:
            return xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(y, x, None, u_p))
    elif (al_equal(op, "l.le") or al_equal(op, "l.ule")):
        if al_truthy(tv):
            return xa_be_leaf_iv_rf_lt(x, y, None, u_p)
        else:
            return xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(y, x, True, u_p))
    elif (al_equal(op, "l.gt") or al_equal(op, "l.ugt")):
        if al_truthy(tv):
            return xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(y, x, True, u_p))
        else:
            return xa_be_leaf_iv_rf_lt(x, y, None, u_p)
    elif (al_equal(op, "l.ge") or al_equal(op, "l.uge")):
        if al_truthy(tv):
            return xa_be_leaf_iv_rf_swap(xa_be_leaf_iv_rf_lt(y, x, None, u_p))
        else:
            return xa_be_leaf_iv_rf_lt(x, y, True, u_p)
    elif ((al_equal(op, "l.eq") and al_truthy(tv)) or (al_equal(op, "l.ne") and (not al_truthy(tv)))):
        m = xa_be_leaf_iv_meet(x, y)
        if al_eq(m, sym("bot")):
            return sym("bot")
        else:
            return cons(m, m)
    elif (al_equal(op, "l.eq") or al_equal(op, "l.ne")):
        x1 = xa_be_leaf_iv_rf_ne1(x, y)
        y1 = xa_be_leaf_iv_rf_ne1(y, x)
        if (al_eq(x1, sym("bot")) or al_eq(y1, sym("bot"))):
            return sym("bot")
        else:
            return cons(x1, y1)
    else:
        return None

# Swap a refinement pair (or pass 'bot through).
def xa_be_leaf_iv_rf_swap(p):
    if al_eq(p, sym("bot")):
        return sym("bot")
    else:
        return cons(tail(p), head(p))

# Evaluate a compare to 'true / 'false / nil: an infeasible true edge proves false, an infeasible false edge true.
def xa_be_leaf_iv_cmp_eval(op, x, y):
    rt = xa_be_leaf_iv_refine(op, x, y, True)
    rf = xa_be_leaf_iv_refine(op, x, y, None)
    if ((rt is None) or (rf is None)):
        return None
    elif (al_eq(rt, sym("bot")) and al_eq(rf, sym("bot"))):
        return None
    elif al_eq(rt, sym("bot")):
        return sym("false")
    elif al_eq(rf, sym("bot")):
        return sym("true")
    else:
        return None

# True when op is an integer compare the domain refines.
def xa_be_leaf_iv_cmp_op_p(op):
    return xa_be_x64_leaf_in_p(
        op,
        ["l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"]
    )

# Collect `(slot name args)` for every block reference of terminator `tm` (slot 0 jump, 1/2 br true/false, 3.. switch).
def xa_be_leaf_iv_term_refs(tm):
    op = str(xa_air_term_op(tm))
    ta = xa_air_term_args(tm)
    if al_equal(op, "jump"):
        return xa_be_leaf_iv_brefs(ta, 0, None)
    elif al_equal(op, "br"):
        return xa_be_leaf_iv_brefs(tail(ta), 1, None)
    elif al_equal(op, "switch"):
        return xa_be_leaf_iv_brefs(tail(ta), 3, None)
    else:
        return None

# Walk operands `os` from slot `k`, collecting blk-refs directly or one level inside a switch arm.
def xa_be_leaf_iv_brefs(os, k, acc):
    if (os is None):
        return reverse(acc)
    elif (pairp(head(os)) and al_eq(head(head(os)), sym("blk-ref"))):
        return xa_be_leaf_iv_brefs(tail(os), al_wrap((k + 1)), cons([k, nth(1, head(os)), nth(2, head(os))], acc))
    elif (pairp(head(os)) and
        al_eq(head(head(os)), sym("sw-arm")) and
        pairp(tail(tail(head(os)))) and
        pairp(nth(2, head(os))) and
        al_eq(head(nth(2, head(os))), sym("blk-ref"))):
        r = nth(2, head(os))
        return xa_be_leaf_iv_brefs(tail(os), al_wrap((k + 1)), cons([k, nth(1, r), nth(2, r)], acc))
    else:
        return xa_be_leaf_iv_brefs(tail(os), k, acc)

# Index block names, instruction definitions, SSA types and use sites into a CFG map, or 'fail on an unknown target
# or a duplicate block/SSA name.
def xa_be_leaf_iv_cfg(fn):
    blks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blks)
    bi = xa_be_leaf_iv_cfg_names(blks, 0, nb, {})
    if al_eq(bi, sym("fail")):
        return sym("fail")
    else:
        c = xa_be_leaf_iv_cfg_blks(blks, 0, nb, bi, xa_be_leaf_iv_puts({}, [
            "nb",
            nb,
            "bidx",
            bi,
            "succ",
            {},
            "pred",
            {},
            "ins",
            {},
            "pblk",
            {},
            "ty",
            xa_be_leaf_iv_cfg_ptys(xa_air_fn_params(fn), {})
        ]))
        if al_eq(c, sym("fail")):
            return sym("fail")
        else:
            c1 = map_put(map_put(c, "blks", blks), "uses", xa_be_leaf_iv_cfg_uses(blks, 0, nb, {}))
            xu = xa_be_leaf_iv_cfg_xuses(c1, 0, nb, c1.get("uses"))
            return map_put(c1, "uses", xu)

# Map block names to indices, rejecting duplicates.
def xa_be_leaf_iv_cfg_names(blks, b, nb, m):
    if (b >= nb):
        return m
    else:
        nm = xa_air_blk_name(xa_air_v_blk_at(blks, b))
        if (nm in m):
            return sym("fail")
        else:
            return xa_be_leaf_iv_cfg_names(blks, al_wrap((b + 1)), nb, map_put(m, nm, b))

# Record function parameter types.
def xa_be_leaf_iv_cfg_ptys(ps, m):
    if (ps is None):
        return m
    else:
        return xa_be_leaf_iv_cfg_ptys(tail(ps), map_put(m, xa_air_v_param_name(head(ps)), str(xa_air_v_param_type(head(ps)))))

# Add one block's parameters, instructions and terminator edges to CFG map c.
def xa_be_leaf_iv_cfg_blks(blks, b, nb, bi, c):
    if (b >= nb):
        return c
    else:
        blk = xa_air_v_blk_at(blks, b)
        bps = xa_air_blk_params(blk)
        ty1 = xa_be_leaf_iv_cfg_bp_tys(bps, c.get("ty"), {}, al_bool(al_num_eq(b, 0)))
        pb1 = xa_be_leaf_iv_cfg_pblks(bps, b, c.get("pblk"))
        ii = (
            sym("fail")
            if al_eq(ty1, sym("fail"))
            else xa_be_leaf_iv_cfg_insts(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)), b, c.get("ins"), ty1)
        )
        refs = xa_be_leaf_iv_term_refs(xa_air_blk_term(blk))
        e = (
            sym("fail")
            if al_eq(ii, sym("fail"))
            else xa_be_leaf_iv_cfg_edges(refs, b, bi, c.get("succ"), c.get("pred"))
        )
        if al_eq(e, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_iv_cfg_blks(blks, al_wrap((b + 1)), nb, bi, map_put(map_put(map_put(map_put(map_put(c, "ins", head(ii)), "ty", tail(ii)), "pblk", pb1), "succ", head(e)), "pred", tail(e)))

# Record `param-name -> defining block index` for every block parameter (including block 0 and spliced headers).
def xa_be_leaf_iv_cfg_pblks(ps, b, m):
    if (ps is None):
        return m
    else:
        return xa_be_leaf_iv_cfg_pblks(tail(ps), b, map_put(m, xa_air_v_param_name(head(ps)), b))

# Record block-parameter types (the entry block's parameters mirror the function parameters).
def xa_be_leaf_iv_cfg_bp_tys(ps, ty, seen, entry_p):
    if (ps is None):
        return ty
    elif ((not al_truthy(entry_p)) and (xa_air_v_param_name(head(ps)) in ty)):
        return sym("fail")
    else:
        return xa_be_leaf_iv_cfg_bp_tys(tail(ps), map_put(ty, xa_air_v_param_name(head(ps)), str(xa_air_v_param_type(head(ps)))), seen, entry_p)

# Record `name -> (block . inst)` and destination types for instructions i..n-1 of block b.
def xa_be_leaf_iv_cfg_insts(insts, i, n, b, im, ty):
    if (i >= n):
        return cons(im, ty)
    else:
        ins = xa_air_v_inst_at(insts, i)
        r = xa_be_leaf_iv_cfg_dsts(xa_air_inst_dsts(ins), b, ins, im, ty)
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_iv_cfg_insts(insts, al_wrap((i + 1)), n, b, head(r), tail(r))

# Record each destination of one instruction.
def xa_be_leaf_iv_cfg_dsts(ds, b, ins, im, ty):
    if (ds is None):
        return cons(im, ty)
    elif ((xa_air_v_dst_name(head(ds)) is None) or (xa_air_v_dst_name(head(ds)) in ty)):
        return sym("fail")
    else:
        return xa_be_leaf_iv_cfg_dsts(tail(ds), b, ins, map_put(im, xa_air_v_dst_name(head(ds)), cons(b, ins)), map_put(ty, xa_air_v_dst_name(head(ds)), str(xa_air_v_dst_type(head(ds)))))

# Record successor refs `(slot tgt args)` of b and predecessor refs `(b slot args)` of each target.
def xa_be_leaf_iv_cfg_edges(refs, b, bi, sm, pm):
    if (refs is None):
        return cons((sm if (b in sm) else map_put(sm, b, None)), pm)
    else:
        r = head(refs)
        tgt = (bi.get(nth(1, r)) if (nth(1, r) in bi) else None)
        if (tgt is None):
            return sym("fail")
        else:
            return xa_be_leaf_iv_cfg_edges(tail(refs), b, bi, map_put(sm, b, xa_append_fast((sm.get(b) if (b in sm) else None), [[nth(0, r), tgt, nth(2, r)]])), map_put(pm, tgt, xa_append_fast((pm.get(tgt) if (tgt in pm) else None), [[b, nth(0, r), nth(2, r)]])))

# Map each SSA name to the list of block indices whose instructions or terminator read it.
def xa_be_leaf_iv_cfg_uses(blks, b, nb, um):
    if (b >= nb):
        return um
    else:
        blk = xa_air_v_blk_at(blks, b)
        u1 = xa_be_leaf_iv_uses_insts(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)), b, um)
        return xa_be_leaf_iv_cfg_uses(blks, al_wrap((b + 1)), nb, xa_be_leaf_iv_uses_ops(xa_air_term_args(xa_air_blk_term(blk)), b, u1))

# Add the reads of instructions i..n-1 of block b.
def xa_be_leaf_iv_uses_insts(insts, i, n, b, um):
    if (i >= n):
        return um
    else:
        return xa_be_leaf_iv_uses_insts(insts, al_wrap((i + 1)), n, b, xa_be_leaf_iv_uses_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), b, um))

# Add every `(var x)` inside operand list os (block-ref arguments included) as a read in block b.
def xa_be_leaf_iv_uses_ops(os, b, um):
    if (os is None):
        return um
    elif (not pairp(head(os))):
        return xa_be_leaf_iv_uses_ops(tail(os), b, um)
    elif (al_eq(head(head(os)), sym("var")) and stringp(nth(1, head(os)))):
        v = nth(1, head(os))
        return xa_be_leaf_iv_uses_ops(tail(os), b, map_put(um, v, cons(b, (um.get(v) if (v in um) else None))))
    elif al_eq(head(head(os)), sym("blk-ref")):
        return xa_be_leaf_iv_uses_ops(xa_append_fast(nth(2, head(os)), tail(os)), b, um)
    elif al_eq(head(head(os)), sym("sw-arm")):
        return xa_be_leaf_iv_uses_ops(xa_append_fast(tail(tail(head(os))), tail(os)), b, um)
    else:
        return xa_be_leaf_iv_uses_ops(tail(os), b, um)

# Add indirect SSA reads in block b (compare operands of `br`/`l.select`, 3-hop `select-eval` operands, and `mid`
# subtraction base) so the worklist always revisits b when an indirect input widens without changing intermediate facts.
def xa_be_leaf_iv_cfg_xuses(cfg, b, nb, um):
    if (b >= nb):
        return um
    else:
        blk = xa_air_v_blk_at(cfg.get("blks"), b)
        tm = xa_air_blk_term(blk)
        ta = xa_air_term_args(tm)
        u1 = (
            xa_be_leaf_iv_xuses_cmp(cfg, head(ta), b, um)
            if (al_equal(str(xa_air_term_op(tm)), "br") and pairp(ta))
            else um
        )
        insts = xa_air_blk_insts(blk)
        return xa_be_leaf_iv_cfg_xuses(cfg, al_wrap((b + 1)), nb, xa_be_leaf_iv_xuses_insts(cfg, insts, 0, xa_air_v_ninsts(insts), b, u1))

# Record block b as a reader of SSA name v without consecutive duplicates.
def xa_be_leaf_iv_uses_add(um, v, b):
    cur = (um.get(v) if (v in um) else None)
    if (pairp(cur) and al_num_eq(head(cur), b)):
        return um
    else:
        return map_put(um, v, cons(b, cur))

# Add operand o to block b's reader map when o is `(var x)`.
def xa_be_leaf_iv_xuses_op(o, b, um):
    if (pairp(o) and al_eq(head(o), sym("var")) and stringp(nth(1, o))):
        return xa_be_leaf_iv_uses_add(um, nth(1, o), b)
    else:
        return um

# Unwrap up to `fuel` single-predecessor non-entry block parameters (fuel is charged per parameter followed) to reach
# `(l.sar|l.shr (var w) (i 3))`: returns `(cons op wop)` or nil.
def xa_be_leaf_iv_sar3_src(cfg, vn, fuel):
    if (vn is None):
        return None
    else:
        ins = xa_be_leaf_iv_def(cfg, vn)
        if al_truthy(ins):
            op = str(xa_air_inst_op(ins))
            as_ = (xa_be_leaf_iv_vargs(ins) if (al_equal(op, "l.sar") or al_equal(op, "l.shr")) else None)
            if (pairp(as_) and
                pairp(tail(as_)) and
                al_equal(xa_be_leaf_iv_shcnt(nth(1, as_)), 3) and
                pairp(head(as_)) and
                al_eq(head(head(as_)), sym("var")) and
                al_equal(xa_be_leaf_iv_oty(cfg, head(as_)), "i64")):
                return cons(op, head(as_))
            else:
                return None
        else:
            pb = xa_be_leaf_iv_def_blk(cfg, vn)
            prs = (xa_be_leaf_iv_preds(cfg, pb) if (pb > 0) else None)
            if (pairp(prs) and (tail(prs) is None) and (fuel > 0)):
                bps = xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), pb))
                j = xa_be_leaf_iv_pidx(bps, vn, 0)
                a = (nth(j, nth(2, head(prs))) if (al_truthy(j) and (j < xa_list_len(nth(2, head(prs))))) else None)
                if (pairp(a) and al_eq(head(a), sym("var"))):
                    return xa_be_leaf_iv_sar3_src(cfg, nth(1, a), al_wrap((fuel - 1)))
                else:
                    return None
            else:
                return None

def xa_be_leaf_iv_pidx(ps, vn, i):
    if (ps is None):
        return None
    elif al_equal(xa_air_v_param_name(head(ps)), vn):
        return i
    else:
        return xa_be_leaf_iv_pidx(tail(ps), vn, al_wrap((i + 1)))

# Add compare operands of condition operand oc (when defined by a compare instruction) to block b's reader map,
# including the base word of `(l.sar|l.shr w 3)` so back-propagated refinements revisit b if `w` widens.
def xa_be_leaf_iv_xuses_cmp_op(cfg, o, b, um):
    u1 = xa_be_leaf_iv_xuses_op(o, b, um)
    sr = (
        xa_be_leaf_iv_sar3_src(cfg, nth(1, o), 4)
        if (pairp(o) and al_eq(head(o), sym("var")))
        else None
    )
    if al_truthy(sr):
        return xa_be_leaf_iv_xuses_op(tail(sr), b, u1)
    else:
        return u1

def xa_be_leaf_iv_xuses_cmp(cfg, oc, b, um):
    cv = (nth(1, oc) if (pairp(oc) and al_eq(head(oc), sym("var"))) else None)
    ci = (xa_be_leaf_iv_def(cfg, cv) if al_truthy(cv) else None)
    cop = (str(xa_air_inst_op(ci)) if al_truthy(ci) else "")
    cas = (xa_be_leaf_iv_vargs(ci) if al_truthy(ci) else None)
    if (al_truthy(ci) and al_truthy(xa_be_leaf_iv_cmp_op_p(cop)) and pairp(cas) and pairp(tail(cas))):
        return xa_be_leaf_iv_xuses_cmp_op(cfg, nth(1, cas), b, xa_be_leaf_iv_xuses_cmp_op(cfg, head(cas), b, um))
    else:
        return um

# Tail-recursive 3-hop `select-eval` indirect-reader collector over worklist wl of `(operand . fuel)` pairs.
def xa_be_leaf_iv_xuses_sel(cfg, wl, b, um):
    if (wl is None):
        return um
    else:
        o = head(head(wl))
        fuel = tail(head(wl))
        rest = tail(wl)
        if ((fuel <= 0) or (not (pairp(o) and al_eq(head(o), sym("var"))))):
            return xa_be_leaf_iv_xuses_sel(cfg, rest, b, um)
        else:
            k = xa_be_leaf_iv_ckey(cfg, nth(1, o))
            ins = xa_be_leaf_iv_def(cfg, k)
            op = (str(xa_air_inst_op(ins)) if al_truthy(ins) else "")
            as_ = (xa_be_leaf_iv_vargs(ins) if al_truthy(ins) else None)
            f1 = al_wrap((fuel - 1))
            if ((al_equal(op, "l.fix.word") or
                    al_equal(op, "l.sar") or
                    al_equal(op, "l.shr") or
                    al_equal(op, "l.shl")) and
                pairp(as_)):
                return xa_be_leaf_iv_xuses_sel(cfg, cons(cons(head(as_), f1), rest), b, xa_be_leaf_iv_xuses_op(head(as_), b, um))
            elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and pairp(as_) and pairp(tail(as_))):
                return xa_be_leaf_iv_xuses_sel(cfg, cons(cons(head(as_), f1), cons(cons(nth(1, as_), f1), rest)), b, xa_be_leaf_iv_xuses_op(nth(1, as_), b, xa_be_leaf_iv_xuses_op(head(as_), b, um)))
            else:
                return xa_be_leaf_iv_xuses_sel(cfg, rest, b, um)

# Add the indirect `b` operand of `mid`'s `(l.sub b a)` under `l.and`/`l.shl` + `l.sar` to block b's reader map.
def xa_be_leaf_iv_xuses_mid(cfg, om, b, um):
    if (not (pairp(om) and al_eq(head(om), sym("var")))):
        return um
    else:
        mi = xa_be_leaf_iv_def(cfg, nth(1, om))
        mop = (str(xa_air_inst_op(mi)) if al_truthy(mi) else "")
        mas = (xa_air_inst_args(mi) if al_truthy(mi) else None)
        hn = ((nth(1, head(mas)) if (pairp(head(mas)) and al_eq(head(head(mas)), sym("var"))) else (nth(1, nth(1, mas)) if (pairp(nth(1, mas)) and al_eq(head(nth(1, mas)), sym("var"))) else None)) if (al_equal(mop, "l.and") and pairp(mas) and pairp(tail(mas))) else (nth(1, head(mas)) if (al_equal(mop, "l.shl") and
            pairp(mas) and
            pairp(head(mas)) and
            al_eq(head(head(mas)), sym("var"))) else nth(1, om)))
        hi = (xa_be_leaf_iv_def(cfg, hn) if al_truthy(hn) else None)
        has = (
            xa_air_inst_args(hi)
            if (al_truthy(hi) and al_equal(str(xa_air_inst_op(hi)), "l.sar"))
            else None
        )
        di = (
            xa_be_leaf_iv_def(cfg, nth(1, head(has)))
            if (pairp(has) and pairp(head(has)) and al_eq(head(head(has)), sym("var")))
            else None
        )
        das = (
            xa_air_inst_args(di)
            if (al_truthy(di) and al_equal(str(xa_air_inst_op(di)), "l.sub"))
            else None
        )
        if pairp(das):
            return xa_be_leaf_iv_xuses_op(head(das), b, um)
        else:
            return um

# Add the indirect base operand `x` of a strength-reduced `(l.shl x (imm-i k))` operand to block b's reader map.
def xa_be_leaf_iv_xuses_sr(cfg, om, b, um):
    if (not (pairp(om) and al_eq(head(om), sym("var")))):
        return um
    else:
        si = xa_be_leaf_iv_def(cfg, nth(1, om))
        sas = (
            xa_air_inst_args(si)
            if (al_truthy(si) and al_equal(str(xa_air_inst_op(si)), "l.shl"))
            else None
        )
        if (pairp(sas) and pairp(tail(sas))):
            return xa_be_leaf_iv_xuses_op(head(sas), b, um)
        else:
            return um

# Scan instructions i..n-1 of block b for `l.select`, `mid`, and strength-reduced linear-combination indirect SSA reads.
def xa_be_leaf_iv_xuses_insts(cfg, insts, i, n, b, um):
    if (i >= n):
        return um
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_be_leaf_iv_vargs(ins)
        u1 = ((
            lambda u0:
                xa_be_leaf_iv_xuses_sel(cfg, [cons(nth(1, as_), 3), cons(nth(2, as_), 3)], b, u0)
        )(xa_be_leaf_iv_xuses_cmp(cfg, head(as_), b, um)) if (al_equal(op, "l.select") and pairp(as_) and pairp(tail(as_)) and pairp(tail(tail(as_)))) else ((
            lambda u0:
                xa_be_leaf_iv_xuses_sr(cfg, head(as_), b, xa_be_leaf_iv_xuses_sr(cfg, nth(1, as_), b, u0))
        )(xa_be_leaf_iv_xuses_mid(cfg, head(as_), b, xa_be_leaf_iv_xuses_mid(cfg, nth(1, as_), b, um))) if (al_equal(op, "l.add") and pairp(as_) and pairp(tail(as_))) else (xa_be_leaf_iv_xuses_sr(cfg, head(as_), b, xa_be_leaf_iv_xuses_sr(cfg, nth(1, as_), b, um)) if (al_equal(op, "l.sub") and pairp(as_) and pairp(tail(as_))) else um)))
        return xa_be_leaf_iv_xuses_insts(cfg, insts, al_wrap((i + 1)), n, b, u1)

# Successor refs / predecessor refs of block b.
def xa_be_leaf_iv_succs(cfg, b):
    m = cfg.get("succ")
    if (b in m):
        return m.get(b)
    else:
        return None

def xa_be_leaf_iv_preds(cfg, b):
    m = cfg.get("pred")
    if (b in m):
        return m.get(b)
    else:
        return None

# Reverse postorder of the blocks reachable from entry (iterative DFS).
def xa_be_leaf_iv_rpo(cfg):
    return xa_be_leaf_iv_rpo_loop(cfg, [cons(0, xa_be_leaf_iv_succs(cfg, 0))], map_put({}, 0, True), None)

def xa_be_leaf_iv_rpo_loop(cfg, stk, seen, post):
    if (stk is None):
        return post
    else:
        top = head(stk)
        b = head(top)
        rs = tail(top)
        if (rs is None):
            return xa_be_leaf_iv_rpo_loop(cfg, tail(stk), seen, cons(b, post))
        elif (nth(1, head(rs)) in seen):
            return xa_be_leaf_iv_rpo_loop(cfg, cons(cons(b, tail(rs)), tail(stk)), seen, post)
        else:
            s = nth(1, head(rs))
            return xa_be_leaf_iv_rpo_loop(cfg, cons(cons(s, xa_be_leaf_iv_succs(cfg, s)), cons(cons(b, tail(rs)), tail(stk))), map_put(seen, s, True), post)

# Map block -> RPO position.
def xa_be_leaf_iv_rpo_pos(rpo, i, m):
    if (rpo is None):
        return m
    else:
        return xa_be_leaf_iv_rpo_pos(tail(rpo), al_wrap((i + 1)), map_put(m, head(rpo), i))

# Immediate dominators over the RPO (Cooper-Harvey-Kennedy), restricted to reachable predecessors.
def xa_be_leaf_iv_idom(cfg, rpo, pos):
    return xa_be_leaf_iv_idom_fix(cfg, tail(rpo), pos, map_put({}, 0, 0), 0)

def xa_be_leaf_iv_idom_fix(cfg, rest, pos, idom, guard):
    r = xa_be_leaf_iv_idom_pass(cfg, rest, pos, idom, None)
    if ((not al_truthy(tail(r))) or (guard > 1024)):
        return head(r)
    else:
        return xa_be_leaf_iv_idom_fix(cfg, rest, pos, head(r), al_wrap((guard + 1)))

def xa_be_leaf_iv_idom_pass(cfg, bs, pos, idom, chg):
    if (bs is None):
        return cons(idom, chg)
    else:
        b = head(bs)
        nd = xa_be_leaf_iv_idom_preds(xa_be_leaf_iv_preds(cfg, b), pos, idom, None)
        if ((nd is None) or ((b in idom) and al_equal(idom.get(b), nd))):
            return xa_be_leaf_iv_idom_pass(cfg, tail(bs), pos, idom, chg)
        else:
            return xa_be_leaf_iv_idom_pass(cfg, tail(bs), pos, map_put(idom, b, nd), True)

def xa_be_leaf_iv_idom_preds(ps, pos, idom, acc):
    if (ps is None):
        return acc
    elif (not (head(head(ps)) in idom)):
        return xa_be_leaf_iv_idom_preds(tail(ps), pos, idom, acc)
    elif (acc is None):
        return xa_be_leaf_iv_idom_preds(tail(ps), pos, idom, head(head(ps)))
    else:
        return xa_be_leaf_iv_idom_preds(tail(ps), pos, idom, xa_be_leaf_iv_isect(head(head(ps)), acc, pos, idom))

def xa_be_leaf_iv_isect(a, b, pos, idom):
    if al_num_eq(a, b):
        return a
    elif (pos.get(a) > pos.get(b)):
        return xa_be_leaf_iv_isect(idom.get(a), b, pos, idom)
    else:
        return xa_be_leaf_iv_isect(a, idom.get(b), pos, idom)

# True when block a dominates block b (both reachable).
def xa_be_leaf_iv_dom_p(idom, a, b):
    if al_num_eq(a, b):
        return True
    elif ((not (b in idom)) or al_num_eq(b, 0)):
        return None
    else:
        return xa_be_leaf_iv_dom_p(idom, a, idom.get(b))

# Reducibility gate (Sol R3-5): every RPO-retreating edge must target a dominator of its source, which is
# equivalent to every cyclic SCC having a single dominating header at every nesting level.
def xa_be_leaf_iv_reducible_p(cfg, rpo, pos, idom):
    if (rpo is None):
        return True
    elif al_truthy(xa_be_leaf_iv_retreat_ok_p(xa_be_leaf_iv_succs(cfg, head(rpo)), head(rpo), pos, idom)):
        return xa_be_leaf_iv_reducible_p(cfg, tail(rpo), pos, idom)
    else:
        return None

def xa_be_leaf_iv_retreat_ok_p(rs, b, pos, idom):
    if (rs is None):
        return True
    elif ((pos.get(nth(1, head(rs))) <= pos.get(b)) and
        (not al_truthy(xa_be_leaf_iv_dom_p(idom, nth(1, head(rs)), b)))):
        return None
    else:
        return xa_be_leaf_iv_retreat_ok_p(tail(rs), b, pos, idom)

# Defining instruction of SSA name nm, or nil for a parameter.
def xa_be_leaf_iv_def(cfg, nm):
    m = cfg.get("ins")
    if (nm in m):
        return tail(m.get(nm))
    else:
        return None

# Defining block of nm (instruction def or block/function parameter; -1 only for unknown names).
def xa_be_leaf_iv_def_blk(cfg, nm):
    m = cfg.get("ins")
    pm = cfg.get("pblk")
    if (nm in m):
        return head(m.get(nm))
    elif (al_truthy(pm) and (nm in pm)):
        return pm.get(nm)
    else:
        return -1

# AIR type string of SSA name nm, or "".
def xa_be_leaf_iv_ty(cfg, nm):
    m = cfg.get("ty")
    if (nm in m):
        return m.get(nm)
    else:
        return ""

# Operand-1 SSA name of instruction ins when it is `(var x)`, else nil.
def xa_be_leaf_iv_a0var(ins):
    a = xa_air_inst_args(ins)
    if (pairp(a) and pairp(head(a)) and al_eq(head(head(a)), sym("var"))):
        return nth(1, head(a))
    else:
        return None

# vb-m key of an `i64` word: `(l.val.bits v)` shares the key of `v`; other names key themselves.
def xa_be_leaf_iv_key(cfg, nm):
    return xa_be_leaf_iv_key_f(cfg, nm, 64)

def xa_be_leaf_iv_key_f(cfg, nm, fuel):
    ins = xa_be_leaf_iv_def(cfg, nm)
    if (al_truthy(ins) and
        (fuel > 0) and
        al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
        al_truthy(xa_be_leaf_iv_a0var(ins))):
        return xa_be_leaf_iv_vkey_f(cfg, xa_be_leaf_iv_a0var(ins), al_wrap((fuel - 1)))
    else:
        return nm

# vb-m key of a `val`: `h.refine` is identity on the word; `l.fix.word` clears the low three bits and therefore
# keeps its own key (evaluated by `xa-be-leaf-iv-mask8` in `inst-eval`, never conflated with an unmasked input).
def xa_be_leaf_iv_vkey(cfg, v):
    return xa_be_leaf_iv_vkey_f(cfg, v, 64)

def xa_be_leaf_iv_vkey_f(cfg, v, fuel):
    ins = xa_be_leaf_iv_def(cfg, v)
    op = (str(xa_air_inst_op(ins)) if al_truthy(ins) else "")
    if ((ins is None) or (fuel <= 0) or (xa_be_leaf_iv_a0var(ins) is None)):
        return v
    elif al_equal(op, "h.refine"):
        return xa_be_leaf_iv_vkey_f(cfg, xa_be_leaf_iv_a0var(ins), al_wrap((fuel - 1)))
    else:
        return v

# Exact 64-bit `w & ~7` transfer for `l.fix.word`: Euclidean `floor8` matches two's-complement bit clearing on both
# signed and unsigned bounds and sets `Z = true`.
def xa_be_leaf_iv_mask8(a):
    return xa_be_leaf_iv_norm(xa_be_leaf_iv_floor8(xa_be_leaf_iv_lo(a)), xa_be_leaf_iv_floor8(xa_be_leaf_iv_hi(a)), xa_be_leaf_iv_floor8(xa_be_leaf_iv_ulo(a)), xa_be_leaf_iv_floor8(xa_be_leaf_iv_uhi(a)), True)

# Canonical key of any SSA name by its type (val names use the val congruence).
def xa_be_leaf_iv_ckey(cfg, nm):
    if al_equal(xa_be_leaf_iv_ty(cfg, nm), "val"):
        return xa_be_leaf_iv_vkey(cfg, nm)
    else:
        return xa_be_leaf_iv_key(cfg, nm)

# Stored base AV of key k (top when not yet computed).
def xa_be_leaf_iv_base(st, k):
    vals = st.get("vals")
    if (k in vals):
        return vals.get(k)
    else:
        return xa_be_leaf_iv_top()

# AV of operand o under refinement map env: immediates by their word, nil/val consts by their word.
def xa_be_leaf_iv_opv_env(st, env, o):
    if (pairp(o) and al_eq(head(o), sym("imm-i")) and numberp(nth(1, o))):
        return xa_be_leaf_iv_const(nth(1, o))
    elif (pairp(o) and al_eq(head(o), sym("var"))):
        k = xa_be_leaf_iv_ckey(st.get("cfg"), nth(1, o))
        b = xa_be_leaf_iv_base(st, k)
        if (al_truthy(env) and (k in env)):
            return xa_be_leaf_iv_meet(b, env.get(k))
        else:
            return b
    else:
        return xa_be_leaf_iv_top()

# Stored refinement map at the entry of block b.
def xa_be_leaf_iv_env(st, b):
    m = st.get("env")
    if (b in m):
        return m.get(b)
    else:
        return {}

# AV of operand o used in block b (base value met with every refinement dominating b).
def xa_be_leaf_iv_at(st, b, o):
    return xa_be_leaf_iv_opv_env(st, xa_be_leaf_iv_env(st, b), o)

# Operand type string (immediates are `i64`).
def xa_be_leaf_iv_oty(cfg, o):
    if (pairp(o) and al_eq(head(o), sym("imm-i"))):
        return "i64"
    elif (pairp(o) and al_eq(head(o), sym("var"))):
        return xa_be_leaf_iv_ty(cfg, nth(1, o))
    else:
        return ""

# Meet one refinement into a refinement map.
def xa_be_leaf_iv_env_add(env, k, v):
    if (k in env):
        return map_put(env, k, xa_be_leaf_iv_meet(env.get(k), v))
    else:
        return map_put(env, k, v)

# Meet every entry of refinement map b into a (either may be 'bot).
def xa_be_leaf_iv_env_merge(a, b):
    if (al_eq(a, sym("bot")) or al_eq(b, sym("bot"))):
        return sym("bot")
    else:
        return xa_be_leaf_iv_env_merge_ks(a, b, map_keys(b))

def xa_be_leaf_iv_env_merge_ks(a, b, ks):
    if (ks is None):
        return a
    else:
        a1 = xa_be_leaf_iv_env_add(a, head(ks), b.get(head(ks)))
        if al_eq(a1.get(head(ks)), sym("bot")):
            return sym("bot")
        else:
            return xa_be_leaf_iv_env_merge_ks(a1, b, tail(ks))

# Operand list of ins with a leading `(imm-type ...)` dropped.
def xa_be_leaf_iv_vargs(ins):
    a = xa_air_inst_args(ins)
    if (pairp(a) and pairp(head(a)) and al_eq(head(head(a)), sym("imm-type"))):
        return tail(a)
    else:
        return a

# Abstract result of one instruction under env: a list of `('av key AV)` / `('bc name const)` facts.
def xa_be_leaf_iv_inst_eval(st, env, ins):
    cfg = st.get("cfg")
    op = str(xa_air_inst_op(ins))
    ds = xa_air_inst_dsts(ins)
    d0 = (xa_air_v_dst_name(head(ds)) if pairp(ds) else None)
    dty = (str(xa_air_v_dst_type(head(ds))) if pairp(ds) else "")
    as_ = xa_be_leaf_iv_vargs(ins)
    oa = (head(as_) if pairp(as_) else None)
    ob = (nth(1, as_) if (pairp(as_) and pairp(tail(as_))) else None)
    if (d0 is None):
        return None
    elif (al_equal(op, "l.val.bits") or al_equal(op, "h.refine")):
        return None
    elif al_equal(op, "l.fix.word"):
        a = xa_be_leaf_iv_opv_env(st, env, oa)
        m = xa_be_leaf_iv_mask8(a)
        t0 = xa_be_x64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")
        return [
            [
                sym("av"),
                d0,
                (xa_be_leaf_iv_join(a, m) if (al_truthy(t0) and (not al_truthy(xa_be_leaf_iv_z(a)))) else m)
            ]
        ]
    elif (al_equal(op, "l.add.ovf") or al_equal(op, "l.sub.ovf") or al_equal(op, "l.mul.ovf")):
        a = xa_be_leaf_iv_opv_env(st, env, oa)
        b = xa_be_leaf_iv_opv_env(st, env, ob)
        if (pairp(tail(ds)) and
            al_equal(xa_be_leaf_iv_oty(cfg, oa), "i64") and
            al_equal(xa_be_leaf_iv_oty(cfg, ob), "i64")):
            return [
                [sym("av"), d0, xa_be_leaf_iv_ovf_val(op, a, b)],
                [
                    sym("bc"),
                    xa_air_v_dst_name(nth(1, ds)),
                    (sym("false") if al_truthy(xa_be_leaf_iv_ovf_fits_p(op, a, b)) else None)
                ]
            ]
        else:
            return [[sym("av"), d0, xa_be_leaf_iv_top()]]
    elif al_equal(dty, "b1"):
        if (al_truthy(xa_be_leaf_iv_cmp_op_p(op)) and
            al_equal(xa_be_leaf_iv_oty(cfg, oa), "i64") and
            al_equal(xa_be_leaf_iv_oty(cfg, ob), "i64")):
            return [
                [
                    sym("bc"),
                    d0,
                    xa_be_leaf_iv_cmp_eval(op, xa_be_leaf_iv_opv_env(st, env, oa), xa_be_leaf_iv_opv_env(st, env, ob))
                ]
            ]
        else:
            return [[sym("bc"), d0, None]]
    elif al_equal(op, "h.const"):
        return [[sym("av"), d0, xa_be_leaf_iv_hconst(oa, dty)]]
    elif (al_equal(op, "l.select") and (not (al_equal(dty, "i64") or al_equal(dty, "val")))):
        return [[sym("av"), d0, xa_be_leaf_iv_top()]]
    elif al_equal(op, "l.select"):
        c = xa_be_leaf_iv_b1_of(st, oa)
        if al_eq(c, sym("true")):
            return [[sym("av"), d0, xa_be_leaf_iv_opv_env(st, env, ob)]]
        elif al_eq(c, sym("false")):
            return [[sym("av"), d0, xa_be_leaf_iv_opv_env(st, env, nth(2, as_))]]
        else:
            return [[sym("av"), d0, xa_be_leaf_iv_select_eval(st, env, cfg, oa, ob, nth(2, as_))]]
    elif (al_equal(op, "l.zext") and al_equal(dty, "i64") and al_equal(xa_be_leaf_iv_oty(cfg, oa), "b1")):
        c = xa_be_leaf_iv_b1_of(st, oa)
        return [
            [
                sym("av"),
                d0,
                (xa_be_leaf_iv_const(1) if al_eq(c, sym("true")) else (xa_be_leaf_iv_const(0) if al_eq(c, sym("false")) else xa_be_leaf_iv_norm(0, 1, 0, 1, None)))
            ]
        ]
    elif al_equal(dty, "i64"):
        va = xa_be_leaf_iv_opv_env(st, env, oa)
        vb = (None if (ob is None) else xa_be_leaf_iv_opv_env(st, env, ob))
        r0 = xa_be_leaf_iv_xfer(op, va, vb, oa, ob, xa_be_leaf_iv_oty(cfg, oa))
        gm = (xa_be_leaf_iv_gm_rem(cfg, oa, ob, va) if al_equal(op, "l.sub") else None)
        mr = (xa_be_leaf_iv_mask_rem(cfg, oa, ob, va) if al_equal(op, "l.sub") else None)
        md = (xa_be_leaf_iv_mid(st, env, cfg, oa, ob) if al_equal(op, "l.add") else None)
        sr = (
            xa_be_leaf_iv_sr_lin(st, env, cfg, al_equal(op, "l.sub"), oa, ob)
            if (al_equal(op, "l.add") or al_equal(op, "l.sub"))
            else None
        )
        r1 = (xa_be_leaf_iv_meet(r0, gm) if al_truthy(gm) else r0)
        r2 = (xa_be_leaf_iv_meet(r1, mr) if al_truthy(mr) else r1)
        r3 = (xa_be_leaf_iv_meet(r2, md) if al_truthy(md) else r2)
        return [[sym("av"), d0, (xa_be_leaf_iv_meet(r3, sr) if al_truthy(sr) else r3)]]
    else:
        return [[sym("av"), d0, xa_be_leaf_iv_top()]]

# Decompose operand o as `(base-var-op . scale)` for strength-reduced `(l.shl x (imm-i k))` (`1 <= k <= 62`) or `x` (`scale = 1`).
def xa_be_leaf_iv_shl_factor(cfg, o):
    if (not (pairp(o) and al_eq(head(o), sym("var")))):
        return None
    else:
        si = xa_be_leaf_iv_def(cfg, nth(1, o))
        sas = (
            xa_air_inst_args(si)
            if (al_truthy(si) and al_equal(str(xa_air_inst_op(si)), "l.shl"))
            else None
        )
        k = (
            xa_be_leaf_iv_shcnt(nth(1, sas))
            if (pairp(sas) and pairp(tail(sas)) and pairp(head(sas)) and al_eq(head(head(sas)), sym("var")))
            else None
        )
        if ((not (k is None)) and (k >= 1) and (k <= 62)):
            return cons(head(sas), xa_be_leaf_iv_pow2(k))
        else:
            return cons(o, 1)

# Strength-reduced linear combination `(l.sub|l.add (l.shl x k1) (l.shl x k2))` / `(l.sub|l.add (l.shl x k) x)` / `(l.sub x x)`
# on the same canonical `vb-m` base key `x`: in Z / 2^64 Z, `(ca * x mod 2^64) +/- (cb * x mod 2^64) == ((ca +/- cb) * x) mod 2^64`,
# yielding exact signed and unsigned bounds whenever the combined product `c * x` does not wrap 64-bit bounds.
def xa_be_leaf_iv_sr_lin(st, env, cfg, sub_p, oa, ob):
    fa = xa_be_leaf_iv_shl_factor(cfg, oa)
    fb = xa_be_leaf_iv_shl_factor(cfg, ob)
    if (not (al_truthy(fa) and
        al_truthy(fb) and
        al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, head(fa))), xa_be_leaf_iv_ckey(cfg, nth(1, head(fb)))))):
        return None
    else:
        c = ((tail(fa) - tail(fb)) if al_truthy(sub_p) else (tail(fa) + tail(fb)))
        if (c <= 0):
            return None
        else:
            vx = xa_be_leaf_iv_opv_env(st, env, head(fa))
            z = al_or(xa_be_leaf_iv_z(vx), lambda: al_bool(al_num_eq((c % 8), 0)))
            sv = xa_be_leaf_iv_sv(True, (xa_be_leaf_iv_lo(vx) * c), (xa_be_leaf_iv_hi(vx) * c), z)
            return xa_be_leaf_iv_su(sv, True, (xa_be_leaf_iv_ulo(vx) * c), (xa_be_leaf_iv_uhi(vx) * c), z)

# Path-sensitive `l.select c x y`: when `c` is defined by an `i64` compare `(op a b)`, refine `env` for the true and
# false arms and re-evaluate `x` under `et` and `y` under `ef` (including up to 3 hops of pure local `l.sar`/`l.sub`/
# `l.add`/`l.fix.word` expressions so `(select (x >= 2^31) (x - 2^32) x)` and `(select (r < n) r 0)` keep exact bounds).
def xa_be_leaf_iv_select_eval(st, env, cfg, oc, ox, oy):
    cv = (nth(1, oc) if (pairp(oc) and al_eq(head(oc), sym("var"))) else None)
    ci = (xa_be_leaf_iv_def(cfg, cv) if al_truthy(cv) else None)
    cop = (str(xa_air_inst_op(ci)) if al_truthy(ci) else "")
    cas = (xa_be_leaf_iv_vargs(ci) if al_truthy(ci) else None)
    cmp_p = (
        (
            (
                pairp(cas) and
                (
                    pairp(tail(cas)) and
                    (
                        al_equal(xa_be_leaf_iv_oty(cfg, head(cas)), "i64") and
                        al_equal(xa_be_leaf_iv_oty(cfg, nth(1, cas)), "i64")
                    )
                )
            )
            if al_truthy(xa_be_leaf_iv_cmp_op_p(cop))
            else None
        )
        if al_truthy(ci)
        else None
    )
    if (not al_truthy(cmp_p)):
        return xa_be_leaf_iv_join(xa_be_leaf_iv_opv_env(st, env, ox), xa_be_leaf_iv_opv_env(st, env, oy))
    else:
        xv = xa_be_leaf_iv_opv_env(st, env, head(cas))
        yv = xa_be_leaf_iv_opv_env(st, env, nth(1, cas))
        rt = (
            sym("bot")
            if (al_eq(xv, sym("bot")) or al_eq(yv, sym("bot")))
            else xa_be_leaf_iv_rf_map(st, env, cfg, cas, xa_be_leaf_iv_refine(cop, xv, yv, True))
        )
        rf = (
            sym("bot")
            if (al_eq(xv, sym("bot")) or al_eq(yv, sym("bot")))
            else xa_be_leaf_iv_rf_map(st, env, cfg, cas, xa_be_leaf_iv_refine(cop, xv, yv, None))
        )
        et = (sym("bot") if al_eq(rt, sym("bot")) else xa_be_leaf_iv_env_merge(env, rt))
        ef = (sym("bot") if al_eq(rf, sym("bot")) else xa_be_leaf_iv_env_merge(env, rf))
        vx = (sym("bot") if al_eq(et, sym("bot")) else xa_be_leaf_iv_sel_op(st, et, cfg, ox, 3))
        vy = (sym("bot") if al_eq(ef, sym("bot")) else xa_be_leaf_iv_sel_op(st, ef, cfg, oy, 3))
        if al_eq(vx, sym("bot")):
            if al_eq(vy, sym("bot")):
                return xa_be_leaf_iv_top()
            else:
                return vy
        elif al_eq(vy, sym("bot")):
            return vx
        else:
            return xa_be_leaf_iv_join(vx, vy)

def xa_be_leaf_iv_sel_op(st, env, cfg, o, fuel):
    base = xa_be_leaf_iv_opv_env(st, env, o)
    if (al_eq(base, sym("bot")) or (fuel <= 0) or (not (pairp(o) and al_eq(head(o), sym("var"))))):
        return base
    else:
        r = xa_be_leaf_iv_sel_op_step(st, env, cfg, xa_be_leaf_iv_ckey(cfg, nth(1, o)), al_wrap((fuel - 1)))
        if al_truthy(r):
            return xa_be_leaf_iv_meet(base, r)
        else:
            return base

def xa_be_leaf_iv_sel_op_step(st, env, cfg, k, fuel):
    ins = xa_be_leaf_iv_def(cfg, k)
    op = (str(xa_air_inst_op(ins)) if al_truthy(ins) else "")
    as_ = (xa_be_leaf_iv_vargs(ins) if al_truthy(ins) else None)
    if (al_equal(op, "l.fix.word") and pairp(as_)):
        a = xa_be_leaf_iv_sel_op(st, env, cfg, head(as_), fuel)
        if al_eq(a, sym("bot")):
            return sym("bot")
        else:
            m = xa_be_leaf_iv_mask8(a)
            t0 = xa_be_x64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")
            if (al_truthy(t0) and (not al_truthy(xa_be_leaf_iv_z(a)))):
                return xa_be_leaf_iv_join(a, m)
            else:
                return m
    elif ((al_equal(op, "l.sar") or al_equal(op, "l.shr") or al_equal(op, "l.shl")) and
        pairp(as_) and
        pairp(tail(as_))):
        a = xa_be_leaf_iv_sel_op(st, env, cfg, head(as_), fuel)
        if al_eq(a, sym("bot")):
            return sym("bot")
        else:
            return xa_be_leaf_iv_shift(op, a, nth(1, as_))
    elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and pairp(as_) and pairp(tail(as_))):
        a = xa_be_leaf_iv_sel_op(st, env, cfg, head(as_), fuel)
        b = xa_be_leaf_iv_sel_op(st, env, cfg, nth(1, as_), fuel)
        if (al_eq(a, sym("bot")) or al_eq(b, sym("bot"))):
            return sym("bot")
        else:
            return xa_be_leaf_iv_addsub(al_equal(op, "l.sub"), a, b)
    else:
        return None

# Verify exact Granlund-Montgomery constant-divisor unsigned remainder `x - q * d` (from `-O2` strength reduction of
# `l.urem` by constant d >= 2): checks exact arbitrary-precision bounds proving `q == floor(x / d)` for every unsigned
# word x <= uhi(x) (this analysis's own bound, so bounded-dividend magics from `xa-air-opt-kd-div-rw` qualify),
# returning `U = [0, min(uhi(x), d - 1)]`, or nil when the shape or inequality does not hold.
def xa_be_leaf_iv_gm_rem(cfg, oa, ob, va):
    xk = (xa_be_leaf_iv_ckey(cfg, nth(1, oa)) if (pairp(oa) and al_eq(head(oa), sym("var"))) else None)
    qdi = (
        xa_be_leaf_iv_def(cfg, nth(1, ob))
        if (al_truthy(xk) and pairp(ob) and al_eq(head(ob), sym("var")))
        else None
    )
    dw = xa_be_leaf_iv_gm_qd(cfg, qdi)
    q = (
        nth(1, head(dw))
        if (al_truthy(dw) and (tail(dw) >= 2) and pairp(head(dw)) and al_eq(head(head(dw)), sym("var")))
        else None
    )
    d = (tail(dw) if al_truthy(q) else None)
    if (al_truthy(q) and
        al_truthy(xa_be_leaf_iv_gm_q_ok_p(cfg, q, xk, d, (xa_be_leaf_iv_uhi(va) if vecp(va) else None)))):
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(va), (d - 1)), None)
    else:
        return None

# `(q-op . d)` when instruction `qdi` computes `q * d` (mod 2^64) for a constant d: `(l.mul q d)` (either order), or
# the strength-reduced `(l.add (l.shl q k) q)` (d = 2^k + 1, either add order) or `(l.sub (l.shl q k) q)` (d = 2^k - 1).
# Every matched product instruction must have one full-width `i64` destination (a narrow one would wrap).
def xa_be_leaf_iv_gm_qd(cfg, qdi):
    op = (str(xa_air_inst_op(qdi)) if al_truthy(qdi) else "")
    as_ = (xa_air_inst_args(qdi) if al_truthy(qdi) else None)
    if (not (pairp(as_) and pairp(tail(as_)) and al_truthy(xa_be_leaf_iv_gm_i64_dst_p(qdi)))):
        return None
    elif al_equal(op, "l.mul"):
        if al_truthy(xa_be_leaf_iv_immw(nth(1, as_))):
            return cons(head(as_), tail(xa_be_leaf_iv_immw(nth(1, as_))))
        elif al_truthy(xa_be_leaf_iv_immw(head(as_))):
            return cons(nth(1, as_), tail(xa_be_leaf_iv_immw(head(as_))))
        else:
            return None
    elif al_equal(op, "l.sub"):
        return xa_be_leaf_iv_gm_shq(cfg, head(as_), nth(1, as_), True)
    elif al_equal(op, "l.add"):
        r = xa_be_leaf_iv_gm_shq(cfg, head(as_), nth(1, as_), None)
        if al_truthy(r):
            return r
        else:
            return xa_be_leaf_iv_gm_shq(cfg, nth(1, as_), head(as_), None)
    else:
        return None

# `(qop . 2^k -/+ 1)` when `sop` names `(l.shl q (imm k))` for the same SSA variable q as `qop` and 1 <= k <= 62.
def xa_be_leaf_iv_gm_shq(cfg, sop, qop, sub_p):
    si = (xa_be_leaf_iv_def(cfg, nth(1, sop)) if (pairp(sop) and al_eq(head(sop), sym("var"))) else None)
    sas = (
        xa_air_inst_args(si)
        if (al_truthy(si) and
            al_equal(str(xa_air_inst_op(si)), "l.shl") and
            al_truthy(xa_be_leaf_iv_gm_i64_dst_p(si)))
        else None
    )
    k = (xa_be_leaf_iv_shcnt(nth(1, sas)) if (pairp(sas) and pairp(tail(sas))) else None)
    if (al_truthy(k) and
        (k >= 1) and
        (k <= 62) and
        pairp(qop) and
        al_eq(head(qop), sym("var")) and
        pairp(head(sas)) and
        al_eq(head(head(sas)), sym("var")) and
        al_equal(nth(1, head(sas)), nth(1, qop))):
        return cons(qop, ((xa_be_leaf_iv_pow2(k) - 1) if al_truthy(sub_p) else (xa_be_leaf_iv_pow2(k) + 1)))
    else:
        return None

# True when instruction `i` has exactly one destination and its type is `i64`.
def xa_be_leaf_iv_gm_i64_dst_p(i):
    ds = xa_air_inst_dsts(i)
    return (
        pairp(ds) and
        (al_bool((tail(ds) is None)) and al_equal(str(xa_air_v_dst_type(head(ds))), "i64"))
    )

# True when SSA name q computes exact `floor(x / d)` for every u64 word x <= xhi by either the simple
# `(umulh x m) >> sh` or add-shift `(t1 + ((x - t1) >> 1)) >> sh` Granlund-Montgomery sequence, every step `i64`.
def xa_be_leaf_iv_gm_q_ok_p(cfg, q, xk, d, xhi):
    qi = xa_be_leaf_iv_def(cfg, q)
    qop = (str(xa_air_inst_op(qi)) if al_truthy(qi) else "")
    qas = (xa_air_inst_args(qi) if al_truthy(qi) else None)
    sh = (
        xa_be_leaf_iv_shcnt(nth(1, qas))
        if (al_equal(qop, "l.shr") and
            pairp(qas) and
            pairp(tail(qas)) and
            pairp(head(qas)) and
            al_eq(head(head(qas)), sym("var")))
        else None
    )
    sh_ok = (True if (sh is None) else xa_be_leaf_iv_gm_i64_dst_p(qi))
    src = (nth(1, head(qas)) if (not (sh is None)) else q)
    shn = (sh if (not (sh is None)) else 0)
    m1 = xa_be_leaf_iv_gm_umulh(cfg, src, xk)
    m2 = (None if al_truthy(m1) else xa_be_leaf_iv_gm_addsh(cfg, src, xk))
    if (not al_truthy(sh_ok)):
        return None
    elif (not (m1 is None)):
        return xa_be_leaf_iv_gm_ineq(m1, xa_be_leaf_iv_pow2(al_wrap((64 + shn))), d, xhi)
    elif (not (m2 is None)):
        return xa_be_leaf_iv_gm_ineq((xa_be_leaf_iv_p64() + m2), xa_be_leaf_iv_pow2(al_wrap((65 + shn))), d, xhi)
    else:
        return None

# Exact GM inequality for effective multiplier M and power P: `M * d >= P` and `kmax * (M * d - P) + (d - 1) * M < P`
# with kmax = floor(min(xhi, 2^64 - 1) / d) for dividends x <= xhi (x = k*d + r, k <= kmax, r <= d - 1).
def xa_be_leaf_iv_gm_ineq(m, p, d, xhi):
    md = (m * d)
    xm = (
        xhi
        if (numberp(xhi) and (xhi >= 0) and (xhi < xa_be_leaf_iv_umax()))
        else xa_be_leaf_iv_umax()
    )
    return (al_bool((md >= p)) and al_bool((((xa_be_leaf_iv_fdiv(xm, d) * (md - p)) + ((d - 1) * m)) < p)))

# Match `src = (l.umulh x (imm-i m))` (either operand order) for key xk, returning unsigned m or nil.
def xa_be_leaf_iv_gm_umulh(cfg, src, xk):
    i = xa_be_leaf_iv_def(cfg, src)
    as_ = (
        xa_air_inst_args(i)
        if (al_truthy(i) and
            al_equal(str(xa_air_inst_op(i)), "l.umulh") and
            al_truthy(xa_be_leaf_iv_gm_i64_dst_p(i)))
        else None
    )
    if (not (pairp(as_) and pairp(tail(as_)))):
        return None
    elif (pairp(head(as_)) and
        al_eq(head(head(as_)), sym("var")) and
        al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, head(as_))), xk) and
        al_truthy(xa_be_leaf_iv_immw(nth(1, as_)))):
        return tail(xa_be_leaf_iv_immw(nth(1, as_)))
    elif (pairp(nth(1, as_)) and
        al_eq(head(nth(1, as_)), sym("var")) and
        al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, nth(1, as_))), xk) and
        al_truthy(xa_be_leaf_iv_immw(head(as_)))):
        return tail(xa_be_leaf_iv_immw(head(as_)))
    else:
        return None

# Match `src = (l.add t1 (l.shr (l.sub x t1) (i 1)))` (either add order) where `t1 = (l.umulh x m)`, returning m or nil.
def xa_be_leaf_iv_gm_addsh(cfg, src, xk):
    i = xa_be_leaf_iv_def(cfg, src)
    as_ = (
        xa_air_inst_args(i)
        if (al_truthy(i) and
            al_equal(str(xa_air_inst_op(i)), "l.add") and
            al_truthy(xa_be_leaf_iv_gm_i64_dst_p(i)))
        else None
    )
    if (pairp(as_) and
        pairp(tail(as_)) and
        pairp(head(as_)) and
        al_eq(head(head(as_)), sym("var")) and
        pairp(nth(1, as_)) and
        al_eq(head(nth(1, as_)), sym("var"))):
        a = xa_be_leaf_iv_gm_addsh1(cfg, nth(1, head(as_)), nth(1, nth(1, as_)), xk)
        if al_truthy(a):
            return a
        else:
            return xa_be_leaf_iv_gm_addsh1(cfg, nth(1, nth(1, as_)), nth(1, head(as_)), xk)
    else:
        return None

def xa_be_leaf_iv_gm_addsh1(cfg, t1, t3, xk):
    m = xa_be_leaf_iv_gm_umulh(cfg, t1, xk)
    i3 = (xa_be_leaf_iv_def(cfg, t3) if al_truthy(m) else None)
    a3 = (
        xa_air_inst_args(i3)
        if (al_truthy(i3) and
            al_equal(str(xa_air_inst_op(i3)), "l.shr") and
            al_truthy(xa_be_leaf_iv_gm_i64_dst_p(i3)))
        else None
    )
    t2 = (
        nth(1, head(a3))
        if (pairp(a3) and
            pairp(tail(a3)) and
            pairp(head(a3)) and
            al_eq(head(head(a3)), sym("var")) and
            al_equal(xa_be_leaf_iv_shcnt(nth(1, a3)), 1))
        else None
    )
    i2 = (xa_be_leaf_iv_def(cfg, t2) if al_truthy(t2) else None)
    a2 = (
        xa_air_inst_args(i2)
        if (al_truthy(i2) and
            al_equal(str(xa_air_inst_op(i2)), "l.sub") and
            al_truthy(xa_be_leaf_iv_gm_i64_dst_p(i2)))
        else None
    )
    if (pairp(a2) and
        pairp(tail(a2)) and
        pairp(head(a2)) and
        al_eq(head(head(a2)), sym("var")) and
        al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, head(a2))), xk) and
        pairp(nth(1, a2)) and
        al_eq(head(nth(1, a2)), sym("var")) and
        al_equal(nth(1, nth(1, a2)), t1)):
        return m
    else:
        return None

# Unwrap single-source non-entry block parameters and `l.val.bits`/`h.refine` congruence (up to `fuel` hops).
def xa_be_leaf_iv_ssrc(cfg, nm, fuel):
    k = xa_be_leaf_iv_ckey(cfg, nm)
    if (fuel <= 0):
        return k
    else:
        pb = cfg.get("pblk")
        b = (pb.get(k) if (k in pb) else None)
        if ((b is None) or al_num_eq(b, 0)):
            return k
        else:
            ps = xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), b))
            j = xa_be_leaf_iv_pidx_name(ps, k, 0)
            src = (xa_be_leaf_iv_single_edge_var(xa_be_leaf_iv_preds(cfg, b), j, None) if al_truthy(j) else None)
            if (al_truthy(src) and (not al_equal(src, k))):
                return xa_be_leaf_iv_ssrc(cfg, src, al_wrap((fuel - 1)))
            else:
                return k

def xa_be_leaf_iv_pidx_name(ps, nm, j):
    if (ps is None):
        return None
    elif al_equal(xa_air_v_param_name(head(ps)), nm):
        return j
    else:
        return xa_be_leaf_iv_pidx_name(tail(ps), nm, al_wrap((j + 1)))

def xa_be_leaf_iv_single_edge_var(pr, j, acc):
    if (pr is None):
        return acc
    else:
        a = nth(j, nth(2, head(pr)))
        vn = (nth(1, a) if (pairp(a) and al_eq(head(a), sym("var"))) else None)
        if (al_truthy(vn) and ((acc is None) or al_equal(vn, acc))):
            return xa_be_leaf_iv_single_edge_var(tail(pr), j, vn)
        else:
            return None

# Non-negative mask remainder `x - (x & m)` when `lo(x) >= 0`: since `0 <= (x & m) <= x` for every 64-bit mask `m`,
# `0 <= x - (x & m) <= x` (preserving `Z` when `x` and `m` preserve low 3 zero bits, and capping `hi <= (-m) - 1`
# when `m < 0` is `-2^k`, e.g. `m = -8` or `m = -64`). Follows single-source block parameters and `l.fix.word`.
def xa_be_leaf_iv_mask_rem(cfg, oa, ob, va):
    if (not ((xa_be_leaf_iv_lo(va) >= 0) and
        pairp(oa) and
        al_eq(head(oa), sym("var")) and
        pairp(ob) and
        al_eq(head(ob), sym("var")))):
        return None
    else:
        xk = xa_be_leaf_iv_ssrc(cfg, nth(1, oa), 8)
        bk0 = xa_be_leaf_iv_ssrc(cfg, nth(1, ob), 8)
        bi0 = xa_be_leaf_iv_def(cfg, bk0)
        fw_p = (
            (xa_be_leaf_iv_a0var(bi0) if al_equal(str(xa_air_inst_op(bi0)), "l.fix.word") else None)
            if al_truthy(bi0)
            else None
        )
        bk = (xa_be_leaf_iv_ssrc(cfg, xa_be_leaf_iv_a0var(bi0), 4) if al_truthy(fw_p) else bk0)
        bi = xa_be_leaf_iv_def(cfg, bk)
        bas = (
            xa_air_inst_args(bi)
            if (al_truthy(bi) and al_equal(str(xa_air_inst_op(bi)), "l.and"))
            else None
        )
        mw0 = (
            (head(xa_be_leaf_iv_immw(nth(1, bas))) if (pairp(head(bas)) and
                al_eq(head(head(bas)), sym("var")) and
                al_equal(xa_be_leaf_iv_ssrc(cfg, nth(1, head(bas)), 8), xk) and
                al_truthy(xa_be_leaf_iv_immw(nth(1, bas)))) else (head(xa_be_leaf_iv_immw(head(bas))) if (pairp(nth(1, bas)) and
                al_eq(head(nth(1, bas)), sym("var")) and
                al_equal(xa_be_leaf_iv_ssrc(cfg, nth(1, nth(1, bas)), 8), xk) and
                al_truthy(xa_be_leaf_iv_immw(head(bas)))) else None))
            if (pairp(bas) and pairp(tail(bas)))
            else None
        )
        mw = (None if (mw0 is None) else (xa_be_leaf_iv_floor8(mw0) if al_truthy(fw_p) else mw0))
        if (mw is None):
            return None
        else:
            neg_p = (al_bool((mw < 0)) and al_bool((mw > xa_be_leaf_iv_smin())))
            p = ((0 - mw) if al_truthy(neg_p) else 0)
            pow2_p = (
                (al_bool((p > 0)) and al_bool(al_num_eq(xa_be_leaf_iv_bcm((p - 1), 0), (p - 1))))
                if al_truthy(neg_p)
                else None
            )
            hi = (
                xa_be_leaf_iv_min(xa_be_leaf_iv_hi(va), (p - 1))
                if al_truthy(pow2_p)
                else xa_be_leaf_iv_hi(va)
            )
            return xa_be_leaf_iv_sv(True, 0, hi, (al_bool(al_num_eq((mw % 8), 0)) if al_truthy(xa_be_leaf_iv_z(va)) else None))

# Binary-search midpoint convexity bound for `a + ((b - a) >>_arith k)`, `a + (((b - a) >>_arith k) & -8)`, or
# `a + (((b - a) >>_arith k0) << 3)` (either operand order, `1 <= k <= 63`, `k0 > 3`): when `b - a` cannot overflow
# signed 64-bit, the result stays within `[min(lo(a), lo(b)), max(hi(a), hi(b) - step)]` where `step = 8` for masked
# or `<< 3` tag-0 words (`Z(a) && Z(b)`) and `1` otherwise (proven for both `a < b` and `a >= b`). Returns AV or nil.
def xa_be_leaf_iv_mid(st, env, cfg, oa, ob):
    r = xa_be_leaf_iv_mid1(st, env, cfg, oa, ob)
    if al_truthy(r):
        return r
    else:
        return xa_be_leaf_iv_mid1(st, env, cfg, ob, oa)

def xa_be_leaf_iv_mid1(st, env, cfg, oa, om):
    if (not (pairp(oa) and al_eq(head(oa), sym("var")) and pairp(om) and al_eq(head(om), sym("var")))):
        return None
    else:
        ak = xa_be_leaf_iv_ckey(cfg, nth(1, oa))
        mi = xa_be_leaf_iv_def(cfg, nth(1, om))
        mop = (str(xa_air_inst_op(mi)) if al_truthy(mi) else "")
        mas = (xa_air_inst_args(mi) if al_truthy(mi) else None)
        m8_p = (
            (
                (
                    al_or(
                        (
                            (
                                (
                                    al_bool(al_num_eq(head(xa_be_leaf_iv_immw(nth(1, mas))), -8))
                                    if al_truthy(xa_be_leaf_iv_immw(nth(1, mas)))
                                    else None
                                )
                                if al_eq(head(head(mas)), sym("var"))
                                else None
                            )
                            if pairp(head(mas))
                            else None
                        ),
                        lambda: (
                            (
                                (
                                    al_bool(al_num_eq(head(xa_be_leaf_iv_immw(head(mas))), -8))
                                    if al_truthy(xa_be_leaf_iv_immw(head(mas)))
                                    else None
                                )
                                if al_eq(head(nth(1, mas)), sym("var"))
                                else None
                            )
                            if pairp(nth(1, mas))
                            else None
                        )
                    )
                    if pairp(tail(mas))
                    else None
                )
                if pairp(mas)
                else None
            )
            if al_equal(mop, "l.and")
            else None
        )
        sh_s = (
            xa_be_leaf_iv_shcnt(nth(1, mas))
            if (al_equal(mop, "l.shl") and
                pairp(mas) and
                pairp(tail(mas)) and
                pairp(head(mas)) and
                al_eq(head(head(mas)), sym("var")))
            else None
        )
        sh_p = ((al_bool((sh_s >= 1)) and al_bool((sh_s <= 62))) if al_truthy(sh_s) else None)
        hn = ((
            nth(1, head(mas))
            if (pairp(head(mas)) and al_eq(head(head(mas)), sym("var")))
            else nth(1, nth(1, mas))
        ) if al_truthy(m8_p) else (nth(1, head(mas)) if al_truthy(sh_p) else nth(1, om)))
        hi = xa_be_leaf_iv_def(cfg, hn)
        has = (
            xa_air_inst_args(hi)
            if (al_truthy(hi) and al_equal(str(xa_air_inst_op(hi)), "l.sar"))
            else None
        )
        k0 = (
            xa_be_leaf_iv_shcnt(nth(1, has))
            if (pairp(has) and pairp(tail(has)) and pairp(head(has)) and al_eq(head(head(has)), sym("var")))
            else None
        )
        k = (None if (k0 is None) else ((al_wrap((k0 - sh_s)) if (k0 > sh_s) else None) if al_truthy(sh_p) else k0))
        align8_p = (m8_p if al_truthy(m8_p) else (al_bool(al_num_eq(sh_s, 3)) if al_truthy(sh_p) else None))
        di = (
            xa_be_leaf_iv_def(cfg, nth(1, head(has)))
            if (al_truthy(k) and (k >= 1) and (k <= 63))
            else None
        )
        das = (
            xa_air_inst_args(di)
            if (al_truthy(di) and al_equal(str(xa_air_inst_op(di)), "l.sub"))
            else None
        )
        if (pairp(das) and
            pairp(tail(das)) and
            pairp(nth(1, das)) and
            al_eq(head(nth(1, das)), sym("var")) and
            al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, nth(1, das))), ak)):
            va = xa_be_leaf_iv_opv_env(st, env, oa)
            vb = xa_be_leaf_iv_opv_env(st, env, head(das))
            if (al_eq(va, sym("bot")) or al_eq(vb, sym("bot"))):
                return None
            else:
                alo = xa_be_leaf_iv_lo(va)
                ahi = xa_be_leaf_iv_hi(va)
                blo = xa_be_leaf_iv_lo(vb)
                bhi = xa_be_leaf_iv_hi(vb)
                za = xa_be_leaf_iv_z(va)
                zb = xa_be_leaf_iv_z(vb)
                no_ovf = (
                    al_bool(((bhi - alo) <= xa_be_leaf_iv_smax())) and
                    al_bool(((blo - ahi) >= xa_be_leaf_iv_smin()))
                )
                if (not al_truthy(no_ovf)):
                    return None
                elif (al_truthy(align8_p) and al_truthy(za) and al_truthy(zb)):
                    return xa_be_leaf_iv_sv(True, xa_be_leaf_iv_min(alo, blo), xa_be_leaf_iv_max(ahi, (bhi - 8)), True)
                elif (not (al_truthy(m8_p) or al_truthy(sh_p))):
                    return xa_be_leaf_iv_sv(True, xa_be_leaf_iv_min(alo, blo), xa_be_leaf_iv_max(ahi, (bhi - 1)), None)
                else:
                    return None
        else:
            return None

# Word AV of an `h.const`: an in-range `val` fixnum is the word `8n` (Z), out-of-range `imm-i` is top (a BigInt),
# `imm-nil` is the word 7, `imm-t` is the symbolic `sym-t` (top, Z false); an `i64` immediate is its word.
def xa_be_leaf_iv_hconst(o, dty):
    if (pairp(o) and al_eq(head(o), sym("imm-i")) and al_equal(dty, "val")):
        if al_truthy(xa_be_leaf_iv_fix_p(nth(1, o))):
            return xa_be_leaf_iv_const((8 * nth(1, o)))
        else:
            return xa_be_leaf_iv_top()
    elif (pairp(o) and al_eq(head(o), sym("imm-i")) and numberp(nth(1, o))):
        return xa_be_leaf_iv_const(nth(1, o))
    elif (pairp(o) and al_eq(head(o), sym("imm-nil"))):
        return xa_be_leaf_iv_const(7)
    else:
        return xa_be_leaf_iv_top()

# Proven b1 constant of operand o ('true / 'false / nil).
def xa_be_leaf_iv_b1_of(st, o):
    if (pairp(o) and al_eq(head(o), sym("var"))):
        m = st.get("bc")
        if (nth(1, o) in m):
            return m.get(nth(1, o))
        else:
            return None
    else:
        return None

# Branch facts of block p: `(decision rf-true rf-false)`; decision 'true / 'false / nil, each rf a refinement map
# or 'bot. Rule (f) zero-trip continuation edges are 'bot and their continuation facts are met into their slot.
def xa_be_leaf_iv_br_info(st, p):
    cfg = st.get("cfg")
    tm = xa_air_blk_term(xa_air_v_blk_at(cfg.get("blks"), p))
    ta = xa_air_term_args(tm)
    cv = (
        nth(1, head(ta))
        if (al_equal(str(xa_air_term_op(tm)), "br") and
            pairp(ta) and
            pairp(head(ta)) and
            al_eq(head(head(ta)), sym("var")))
        else None
    )
    ins = (xa_be_leaf_iv_def(cfg, cv) if al_truthy(cv) else None)
    op = (str(xa_air_inst_op(ins)) if al_truthy(ins) else "")
    as_ = (xa_be_leaf_iv_vargs(ins) if al_truthy(ins) else None)
    cmp_p = (
        (
            (
                pairp(as_) and
                (
                    pairp(tail(as_)) and
                    (
                        al_equal(xa_be_leaf_iv_oty(cfg, head(as_)), "i64") and
                        al_equal(xa_be_leaf_iv_oty(cfg, nth(1, as_)), "i64")
                    )
                )
            )
            if al_truthy(xa_be_leaf_iv_cmp_op_p(op))
            else None
        )
        if al_truthy(ins)
        else None
    )
    env = xa_be_leaf_iv_env(st, p)
    xv = (xa_be_leaf_iv_opv_env(st, env, head(as_)) if al_truthy(cmp_p) else None)
    yv = (xa_be_leaf_iv_opv_env(st, env, nth(1, as_)) if al_truthy(cmp_p) else None)
    rt = (
        xa_be_leaf_iv_rf_map(st, env, cfg, as_, xa_be_leaf_iv_refine(op, xv, yv, True))
        if al_truthy(cmp_p)
        else {}
    )
    rf = (
        xa_be_leaf_iv_rf_map(st, env, cfg, as_, xa_be_leaf_iv_refine(op, xv, yv, None))
        if al_truthy(cmp_p)
        else {}
    )
    b1 = (None if (cv is None) else xa_be_leaf_iv_b1_of(st, head(ta)))
    d0 = (None if (cv is None) else (sym("false") if al_eq(rt, sym("bot")) else (sym("true") if al_eq(rf, sym("bot")) else b1)))
    ef = st.get("ef")
    e1 = (ef.get((str(p) + ":1")) if ((str(p) + ":1") in ef) else None)
    e2 = (ef.get((str(p) + ":2")) if ((str(p) + ":2") in ef) else None)
    rt1 = (sym("bot") if al_eq(d0, sym("false")) else (rt if (e1 is None) else xa_be_leaf_iv_env_merge(rt, e1)))
    rf1 = (sym("bot") if al_eq(d0, sym("true")) else (rf if (e2 is None) else xa_be_leaf_iv_env_merge(rf, e2)))
    return [
        ((d0 if al_eq(rf1, sym("bot")) else sym("false")) if al_eq(rt1, sym("bot")) else (sym("true") if al_eq(rf1, sym("bot")) else d0)),
        rt1,
        rf1
    ]

# Add `(ckey o) -> av` to refinement map `m`; when `o = (var vn)` is `(l.sar|l.shr (var w) (i 3))` with `Z(w) = true`
# under `(st, env)`, also back-propagate the exact 8x word bounds onto `ckey(w)`.
def xa_be_leaf_iv_rf_add(st, env, cfg, m, o, av):
    if (al_eq(m, sym("bot")) or al_eq(av, sym("bot"))):
        return sym("bot")
    elif (not (pairp(o) and al_eq(head(o), sym("var")))):
        return m
    else:
        vn = nth(1, o)
        k = xa_be_leaf_iv_ckey(cfg, vn)
        m1 = xa_be_leaf_iv_env_add(m, k, av)
        if al_eq(m1.get(k), sym("bot")):
            return sym("bot")
        else:
            sr = xa_be_leaf_iv_sar3_src(cfg, vn, 4)
            op = (head(sr) if al_truthy(sr) else "")
            wop = (tail(sr) if al_truthy(sr) else None)
            wv = (xa_be_leaf_iv_opv_env(st, env, wop) if al_truthy(wop) else None)
            if (vecp(wv) and al_truthy(xa_be_leaf_iv_z(wv))):
                wav = (
                    xa_be_leaf_iv_norm((8 * xa_be_leaf_iv_lo(av)), (8 * xa_be_leaf_iv_hi(av)), 0, xa_be_leaf_iv_umax(), True)
                    if al_equal(op, "l.sar")
                    else xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), (8 * xa_be_leaf_iv_ulo(av)), (8 * xa_be_leaf_iv_uhi(av)), True)
                )
                wk = xa_be_leaf_iv_ckey(cfg, nth(1, wop))
                m2 = (sym("bot") if al_eq(wav, sym("bot")) else xa_be_leaf_iv_env_add(m1, wk, wav))
                if (al_eq(m2, sym("bot")) or al_eq(m2.get(wk), sym("bot"))):
                    return sym("bot")
                else:
                    return m2
            else:
                return m1

# Refinement map `key -> AV` for the variable operands of a refined compare pair (or 'bot when same-key meet is empty).
def xa_be_leaf_iv_rf_map(st, env, cfg, as_, pr):
    if al_eq(pr, sym("bot")):
        return sym("bot")
    elif (pr is None):
        return {}
    else:
        return xa_be_leaf_iv_rf_add(st, env, cfg, xa_be_leaf_iv_rf_add(st, env, cfg, {}, head(as_), head(pr)), nth(1, as_), tail(pr))

# Refinement map of edge (p, slot), or 'bot when p is unreached or the edge is proven never taken.
def xa_be_leaf_iv_edge_rf(st, p, slot):
    if (not (p in st.get("reach"))):
        return sym("bot")
    elif (al_num_eq(slot, 1) or al_num_eq(slot, 2)):
        bi = xa_be_leaf_iv_br_info(st, p)
        if al_num_eq(slot, 1):
            return nth(1, bi)
        else:
            return nth(2, bi)
    else:
        return {}

# Refinement map in force on edge (p, slot) at the end of p (p's entry env met with the edge's own refinement, then
# closed under p's checked `n > 0 => ptr >= 8` implications).
def xa_be_leaf_iv_edge_env(st, p, slot):
    e0 = xa_be_leaf_iv_env_merge(xa_be_leaf_iv_env(st, p), xa_be_leaf_iv_edge_rf(st, p, slot))
    if al_eq(e0, sym("bot")):
        return sym("bot")
    else:
        return xa_be_leaf_iv_apply_imp(st, p, e0)

# Checked `n > 0 => p >= 8` implication map stored at block b (`n-ckey -> list of p-ckeys`).
def xa_be_leaf_iv_imp_of(st, b):
    m = st.get("imp")
    if (al_truthy(m) and (b in m)):
        return m.get(b)
    else:
        return {}

def xa_be_leaf_iv_imp_has_p(im, n, pk):
    return (xa_be_x64_leaf_in_p(pk, im.get(n)) if (n in im) else None)

# Modus ponens on edge env e0 at block p's exit using p's checked live-in implications `im`: tightens `pk` to
# `lo >= 8` whenever `lo(n) > 0` directly for `n` in `im`, or when a refined key `rk` in `e0` with `lo(rk) > 0`
# reaches a live-in parent `n` in `im` along a current-iteration non-negative sub-count chain.
def xa_be_leaf_iv_apply_imp(st, p, e0):
    im = xa_be_leaf_iv_imp_of(st, p)
    if al_num_eq(al_len(im), 0):
        return e0
    else:
        e1 = xa_be_leaf_iv_apply_imp_ks(st, im, map_keys(im), e0)
        if al_eq(e1, sym("bot")):
            return sym("bot")
        else:
            cfg = st.get("cfg")
            pm = xa_be_leaf_iv_imp_pidx(cfg, xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), p)), 0, {})
            return xa_be_leaf_iv_apply_imp_e0(cfg, st, p, pm, im, map_keys(e1), e1)

def xa_be_leaf_iv_apply_imp_ks(st, im, ks, e0):
    if ((ks is None) or al_eq(e0, sym("bot"))):
        return e0
    else:
        av = xa_be_leaf_iv_opv_env(st, e0, [sym("var"), head(ks)])
        if al_eq(av, sym("bot")):
            return sym("bot")
        elif (xa_be_leaf_iv_lo(av) > 0):
            return xa_be_leaf_iv_apply_imp_ks(st, im, tail(ks), xa_be_leaf_iv_apply_imp_ps(st, im.get(head(ks)), e0))
        else:
            return xa_be_leaf_iv_apply_imp_ks(st, im, tail(ks), e0)

def xa_be_leaf_iv_apply_imp_e0(cfg, st, p, pm, im, rks, e0):
    if ((rks is None) or al_eq(e0, sym("bot"))):
        return e0
    else:
        av = (None if (head(rks) in im) else xa_be_leaf_iv_opv_env(st, e0, [sym("var"), head(rks)]))
        if al_eq(av, sym("bot")):
            return sym("bot")
        elif (al_truthy(av) and (xa_be_leaf_iv_lo(av) > 0)):
            par = xa_be_leaf_iv_imp_chain_parent(cfg, st, p, pm, e0, im, head(rks), 4)
            return xa_be_leaf_iv_apply_imp_e0(cfg, st, p, pm, im, tail(rks), (xa_be_leaf_iv_apply_imp_ps(st, im.get(par), e0) if al_truthy(par) else e0))
        else:
            return xa_be_leaf_iv_apply_imp_e0(cfg, st, p, pm, im, tail(rks), e0)

# Find a live-in parent key `n` in `im` implied by `nk > 0` at block `p`'s exit under `e0`, or nil.
def xa_be_leaf_iv_imp_chain_parent(cfg, st, p, pm, e0, im, nk, fuel):
    if (al_truthy(xa_be_leaf_iv_imp_live_in_p(st, p, pm, nk)) and (nk in im)):
        return nk
    elif (fuel <= 0):
        return None
    else:
        db = xa_be_leaf_iv_def_blk(cfg, nk)
        if ((db >= 0) and al_truthy(xa_be_leaf_iv_dom_p(st.get("idom"), db, p))):
            par = xa_be_leaf_iv_imp_sub_src(cfg, st, e0, nk)
            if (al_truthy(par) and (not al_equal(par, nk))):
                return xa_be_leaf_iv_imp_chain_parent(cfg, st, p, pm, e0, im, par, al_wrap((fuel - 1)))
            else:
                return None
        else:
            return None

def xa_be_leaf_iv_apply_imp_ps(st, pks, e0):
    if ((pks is None) or al_eq(e0, sym("bot"))):
        return e0
    else:
        pk = head(pks)
        av = xa_be_leaf_iv_opv_env(st, e0, [sym("var"), pk])
        nv = (sym("bot") if al_eq(av, sym("bot")) else (av if (xa_be_leaf_iv_lo(av) >= 8) else xa_be_leaf_iv_cs(av, None, 8, xa_be_leaf_iv_smax())))
        if al_eq(nv, sym("bot")):
            return sym("bot")
        elif al_truthy(xa_be_leaf_iv_eqv(nv, av)):
            return xa_be_leaf_iv_apply_imp_ps(st, tail(pks), e0)
        else:
            return xa_be_leaf_iv_apply_imp_ps(st, tail(pks), xa_be_leaf_iv_env_add(e0, pk, nv))

# Candidate `tagged-56-ptr` pointer keys (entry `c-ptr` params plus pass-through block params receiving them).
def xa_be_leaf_iv_imp_seed_ps(cfg, seeds):
    p0 = xa_be_leaf_iv_imp_entry_ps(cfg, xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), 0)), seeds, None)
    if (p0 is None):
        return None
    else:
        return xa_be_leaf_iv_imp_grow_ps(cfg, p0, 8)

def xa_be_leaf_iv_imp_entry_ps(cfg, ps, seeds, acc):
    if (ps is None):
        return reverse(acc)
    else:
        pn = xa_air_v_param_name(head(ps))
        sv = (seeds.get(pn) if (pn in seeds) else None)
        ptr_p = (
            (
                (
                    al_bool(al_num_eq(xa_be_leaf_iv_lo(sv), 0)) and
                    al_bool(al_num_eq(xa_be_leaf_iv_hi(sv), 576460752303423480))
                )
                if al_truthy(xa_be_leaf_iv_z(sv))
                else None
            )
            if al_truthy(sv)
            else None
        )
        return xa_be_leaf_iv_imp_entry_ps(cfg, tail(ps), seeds, (cons(xa_be_leaf_iv_ckey(cfg, pn), acc) if al_truthy(ptr_p) else acc))

def xa_be_leaf_iv_imp_grow_ps(cfg, ks, fuel):
    if ((fuel <= 0) or (xa_list_len(ks) >= 12)):
        return ks
    else:
        ks1 = xa_be_leaf_iv_imp_grow_blks(cfg, 1, cfg.get("nb"), ks, True)
        if al_num_eq(xa_list_len(ks1), xa_list_len(ks)):
            return ks
        else:
            return xa_be_leaf_iv_imp_grow_ps(cfg, ks1, al_wrap((fuel - 1)))

def xa_be_leaf_iv_imp_grow_blks(cfg, b, nb, ks, strict_p):
    if ((b >= nb) or (xa_list_len(ks) >= (12 if al_truthy(strict_p) else 24))):
        return ks
    else:
        ps = xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), b))
        pr = xa_be_leaf_iv_preds(cfg, b)
        return xa_be_leaf_iv_imp_grow_blks(cfg, al_wrap((b + 1)), nb, xa_be_leaf_iv_imp_grow_ps1(cfg, ps, 0, pr, ks, strict_p), strict_p)

def xa_be_leaf_iv_imp_grow_ps1(cfg, ps, j, pr, ks, strict_p):
    if ((ps is None) or (xa_list_len(ks) >= (12 if al_truthy(strict_p) else 24))):
        return ks
    else:
        k = xa_be_leaf_iv_ckey(cfg, xa_air_v_param_name(head(ps)))
        add_p = (
            (
                xa_be_leaf_iv_imp_args_in_p(cfg, pr, j, ks, strict_p, None)
                if (not al_truthy(xa_be_x64_leaf_in_p(k, ks)))
                else None
            )
            if pairp(pr)
            else None
        )
        return xa_be_leaf_iv_imp_grow_ps1(cfg, tail(ps), al_wrap((j + 1)), pr, (cons(k, ks) if al_truthy(add_p) else ks), strict_p)

def xa_be_leaf_iv_imp_args_in_p(cfg, pr, j, ks, strict_p, hit):
    if (pr is None):
        return hit
    else:
        a = nth(j, nth(2, head(pr)))
        vn = (nth(1, a) if (pairp(a) and al_eq(head(a), sym("var"))) else None)
        ak = (xa_be_leaf_iv_ckey(cfg, vn) if al_truthy(vn) else None)
        c0 = (
            (
                (
                    lambda di:
                        (
                            (
                                al_equal(str(xa_air_inst_op(di)), "h.const") and
                                (
                                    pairp(head(xa_air_inst_args(di))) and
                                    (
                                        al_eq(head(head(xa_air_inst_args(di))), sym("imm-i")) and
                                        al_bool(al_num_eq(nth(1, head(xa_air_inst_args(di))), 0))
                                    )
                                )
                            )
                            if al_truthy(di)
                            else None
                        )
                )(xa_be_leaf_iv_def(cfg, vn))
                if al_truthy(vn)
                else None
            )
            if (not al_truthy(strict_p))
            else None
        )
        if (al_truthy(ak) and al_truthy(xa_be_x64_leaf_in_p(ak, ks))):
            return xa_be_leaf_iv_imp_args_in_p(cfg, tail(pr), j, ks, strict_p, True)
        elif al_truthy(c0):
            return xa_be_leaf_iv_imp_args_in_p(cfg, tail(pr), j, ks, strict_p, hit)
        else:
            return None

# Candidate length/count keys tested in `br` compares (plus pass-through copies, capped at 32).
def xa_be_leaf_iv_imp_seed_ns(cfg, pks):
    if (pks is None):
        return None
    else:
        n0 = xa_be_leaf_iv_imp_br_ns(cfg, 0, cfg.get("nb"), pks, None)
        if (n0 is None):
            return None
        else:
            return xa_be_leaf_iv_imp_grow_ns(cfg, n0, 8)

def xa_be_leaf_iv_imp_br_add(cfg, o, pks, acc):
    if (pairp(o) and al_eq(head(o), sym("var")) and (xa_list_len(acc) < 24)):
        k = xa_be_leaf_iv_ckey(cfg, nth(1, o))
        if ((not al_truthy(xa_be_x64_leaf_in_p(k, pks))) and (not al_truthy(xa_be_x64_leaf_in_p(k, acc)))):
            return cons(k, acc)
        else:
            return acc
    else:
        return acc

def xa_be_leaf_iv_imp_br_ns(cfg, b, nb, pks, acc):
    if ((b >= nb) or (xa_list_len(acc) >= 24)):
        return acc
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(cfg.get("blks"), b))
        ta = xa_air_term_args(tm)
        cv = (
            nth(1, head(ta))
            if (al_equal(str(xa_air_term_op(tm)), "br") and
                pairp(ta) and
                pairp(head(ta)) and
                al_eq(head(head(ta)), sym("var")))
            else None
        )
        ins = (xa_be_leaf_iv_def(cfg, cv) if al_truthy(cv) else None)
        op = (str(xa_air_inst_op(ins)) if al_truthy(ins) else "")
        as_ = (xa_be_leaf_iv_vargs(ins) if al_truthy(ins) else None)
        acc1 = (
            xa_be_leaf_iv_imp_br_add(cfg, nth(1, as_), pks, xa_be_leaf_iv_imp_br_add(cfg, head(as_), pks, acc))
            if (al_truthy(xa_be_leaf_iv_cmp_op_p(op)) and pairp(as_) and pairp(tail(as_)))
            else acc
        )
        return xa_be_leaf_iv_imp_br_ns(cfg, al_wrap((b + 1)), nb, pks, acc1)

def xa_be_leaf_iv_imp_grow_ns(cfg, ks, fuel):
    if ((fuel <= 0) or (xa_list_len(ks) >= 32)):
        return ks
    else:
        ks1 = xa_be_leaf_iv_imp_grow_blks(cfg, 1, cfg.get("nb"), ks, None)
        if al_num_eq(xa_list_len(ks1), xa_list_len(ks)):
            return ks
        else:
            return xa_be_leaf_iv_imp_grow_ns(cfg, ks1, al_wrap((fuel - 1)))

# True when AV `av` is non-bot with non-negative signed lower bound `lo(av) >= 0`.
def xa_be_leaf_iv_nonneg_p(av):
    return (al_bool((not al_eq(av, sym("bot")))) and al_bool((xa_be_leaf_iv_lo(av) >= 0)))

# Parent key `x` of non-negative sub-count `nm` (`y > 0 => x > 0`): `l.and x imm`, `l.sub x (imm >= 0)`,
# `l.shr`/`l.sar x imm`, `l.fix.word x` (Z), or non-wrapping `l.shl x imm` when `lo(x) >= 0` in `eenv`.
def xa_be_leaf_iv_imp_sub_src(cfg, st, eenv, nm):
    ins = xa_be_leaf_iv_def(cfg, nm)
    op = (str(xa_air_inst_op(ins)) if al_truthy(ins) else "")
    as_ = (xa_air_inst_args(ins) if al_truthy(ins) else None)
    a0 = (head(as_) if pairp(as_) else None)
    a1 = (nth(1, as_) if (pairp(as_) and pairp(tail(as_))) else None)
    xk = ((
        lambda av:
            (
                xa_be_leaf_iv_ckey(cfg, nth(1, a0))
                if (al_truthy(xa_be_leaf_iv_nonneg_p(av)) and al_truthy(xa_be_leaf_iv_z(av)))
                else None
            )
    )(xa_be_leaf_iv_opv_env(st, eenv, a0)) if (al_equal(op, "l.fix.word") and pairp(a0) and al_eq(head(a0), sym("var"))) else ((
        xa_be_leaf_iv_ckey(cfg, nth(1, a0))
        if al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a0)))
        else None
    ) if (al_equal(op, "l.and") and
        pairp(a0) and
        al_eq(head(a0), sym("var")) and
        al_truthy(xa_be_leaf_iv_immw(a1))) else ((
        xa_be_leaf_iv_ckey(cfg, nth(1, a1))
        if al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a1)))
        else None
    ) if (al_equal(op, "l.and") and
        pairp(a1) and
        al_eq(head(a1), sym("var")) and
        al_truthy(xa_be_leaf_iv_immw(a0))) else ((
        xa_be_leaf_iv_ckey(cfg, nth(1, a0))
        if al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a0)))
        else None
    ) if (al_equal(op, "l.sub") and
        pairp(a0) and
        al_eq(head(a0), sym("var")) and
        al_truthy(xa_be_leaf_iv_immw(a1)) and
        (head(xa_be_leaf_iv_immw(a1)) >= 0)) else ((
        xa_be_leaf_iv_ckey(cfg, nth(1, a0))
        if (al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a0))) and
            al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a1))))
        else None
    ) if (al_equal(op, "l.sub") and
        pairp(a0) and
        al_eq(head(a0), sym("var")) and
        pairp(a1) and
        al_eq(head(a1), sym("var"))) else ((
        xa_be_leaf_iv_ckey(cfg, nth(1, a0))
        if al_truthy(xa_be_leaf_iv_nonneg_p(xa_be_leaf_iv_opv_env(st, eenv, a0)))
        else None
    ) if ((al_equal(op, "l.shr") or al_equal(op, "l.sar")) and
        pairp(a0) and
        al_eq(head(a0), sym("var")) and
        al_truthy(xa_be_leaf_iv_shcnt(a1))) else ((
        lambda av, p2:
            (
                xa_be_leaf_iv_ckey(cfg, nth(1, a0))
                if (al_truthy(xa_be_leaf_iv_nonneg_p(av)) and
                    ((xa_be_leaf_iv_hi(av) * p2) <= xa_be_leaf_iv_smax()))
                else None
            )
    )(xa_be_leaf_iv_opv_env(st, eenv, a0), xa_be_leaf_iv_pow2(xa_be_leaf_iv_shcnt(a1))) if (al_equal(op, "l.shl") and
        pairp(a0) and
        al_eq(head(a0), sym("var")) and
        al_truthy(xa_be_leaf_iv_shcnt(a1))) else None)))))))
    return xk

# True when canonical key k is live-in at block b: either a block parameter of b (in pm) or defined in a block
# that strictly dominates b (never defined in b's own body or reaching b only around a backedge).
def xa_be_leaf_iv_imp_live_in_p(st, b, pm, k):
    return (
        True
        if (k in pm)
        else (
            lambda db:
                (
                    (xa_be_leaf_iv_dom_p(st.get("idom"), db, b) if (not al_num_eq(db, b)) else None)
                    if (db >= 0)
                    else None
                )
        )(xa_be_leaf_iv_def_blk(st.get("cfg"), k))
    )

# Follow derived non-negative sub-count parents from nk at src's exit; matches `im` (which describes src's entry)
# ONLY when both the matched count key and pointer key pk are live-in at src.
def xa_be_leaf_iv_imp_chain_has_p(cfg, st, src, src_pm, eenv, im, nk, pk, fuel):
    if (not al_truthy(xa_be_leaf_iv_imp_live_in_p(st, src, src_pm, pk))):
        return None
    elif (al_truthy(xa_be_leaf_iv_imp_live_in_p(st, src, src_pm, nk)) and
        al_truthy(xa_be_leaf_iv_imp_has_p(im, nk, pk))):
        return True
    elif (fuel <= 0):
        return None
    else:
        db = xa_be_leaf_iv_def_blk(cfg, nk)
        if ((db >= 0) and al_truthy(xa_be_leaf_iv_dom_p(st.get("idom"), db, src))):
            p = xa_be_leaf_iv_imp_sub_src(cfg, st, eenv, nk)
            if (al_truthy(p) and (not al_equal(p, nk))):
                return xa_be_leaf_iv_imp_chain_has_p(cfg, st, src, src_pm, eenv, im, p, pk, al_wrap((fuel - 1)))
            else:
                return None
        else:
            return None

# Map `ckey(param_j) -> j` for block b's parameter list.
def xa_be_leaf_iv_imp_pidx(cfg, ps, j, m):
    if (ps is None):
        return m
    else:
        return xa_be_leaf_iv_imp_pidx(cfg, tail(ps), al_wrap((j + 1)), map_put(m, xa_be_leaf_iv_ckey(cfg, xa_air_v_param_name(head(ps))), j))

# True when `(n => pk)` holds on EVERY feasible incoming edge e in frs for block b (with param-index map pm).
def xa_be_leaf_iv_imp_holds_p(st, pm, frs, n, pk):
    if (frs is None):
        return True
    elif al_truthy(xa_be_leaf_iv_imp_edge_ok_p(st, pm, head(frs), n, pk)):
        return xa_be_leaf_iv_imp_holds_p(st, pm, tail(frs), n, pk)
    else:
        return None

def xa_be_leaf_iv_imp_edge_ok_p(st, pm, e, n, pk):
    cfg = st.get("cfg")
    src = nth(0, e)
    args = nth(2, e)
    eenv = nth(3, e)
    on = (nth(pm.get(n), args) if (n in pm) else [sym("var"), n])
    op = (nth(pm.get(pk), args) if (pk in pm) else [sym("var"), pk])
    avn = xa_be_leaf_iv_opv_env(st, eenv, on)
    avp = xa_be_leaf_iv_opv_env(st, eenv, op)
    return (
        True
        if al_eq(avn, sym("bot"))
        else (
            True
            if al_eq(avp, sym("bot"))
            else (
                True
                if (xa_be_leaf_iv_hi(avn) <= 0)
                else (
                    True
                    if (xa_be_leaf_iv_lo(avp) >= 8)
                    else (
                        (
                            (
                                (
                                    (
                                        lambda src_pm:
                                            xa_be_leaf_iv_imp_chain_has_p(cfg, st, src, src_pm, eenv, xa_be_leaf_iv_imp_of(st, src), xa_be_leaf_iv_ckey(cfg, nth(1, on)), xa_be_leaf_iv_ckey(cfg, nth(1, op)), 4)
                                    )(xa_be_leaf_iv_imp_pidx(cfg, xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), src)), 0, {}))
                                    if al_eq(head(op), sym("var"))
                                    else None
                                )
                                if pairp(op)
                                else None
                            )
                            if al_eq(head(on), sym("var"))
                            else None
                        )
                        if pairp(on)
                        else None
                    )
                )
            )
        )
    )

# Compute the checked `n > 0 => p >= 8` implication map for block b from its feasible incoming edges frs,
# strictly admitting only live-in count and pointer keys at b.
def xa_be_leaf_iv_blk_imp(st, b, frs, env):
    pks = st.get("imp-ps")
    nks = st.get("imp-ns")
    if (al_num_eq(b, 0) or (pks is None) or (nks is None) or (frs is None)):
        return {}
    else:
        cfg = st.get("cfg")
        pm = xa_be_leaf_iv_imp_pidx(cfg, xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), b)), 0, {})
        return xa_be_leaf_iv_blk_imp_ns(st, b, pm, frs, env, nks, pks, {})

def xa_be_leaf_iv_blk_imp_ns(st, b, pm, frs, env, nks, pks, acc):
    if (nks is None):
        return acc
    else:
        n = head(nks)
        avn = (None if (n in pm) else xa_be_leaf_iv_opv_env(st, env, [sym("var"), n]))
        ps1 = (
            None
            if ((not al_truthy(xa_be_leaf_iv_imp_live_in_p(st, b, pm, n))) or
                ((not (n in pm)) and (al_eq(avn, sym("bot")) or (xa_be_leaf_iv_hi(avn) <= 0))))
            else xa_be_leaf_iv_blk_imp_ps(st, b, pm, frs, env, n, pks, None)
        )
        return xa_be_leaf_iv_blk_imp_ns(st, b, pm, frs, env, tail(nks), pks, (map_put(acc, n, ps1) if pairp(ps1) else acc))

def xa_be_leaf_iv_blk_imp_ps(st, b, pm, frs, env, n, pks, acc):
    if (pks is None):
        return reverse(acc)
    else:
        pk = head(pks)
        avp = (None if (pk in pm) else xa_be_leaf_iv_opv_env(st, env, [sym("var"), pk]))
        ok = (
            (
                (
                    xa_be_leaf_iv_imp_holds_p(st, pm, frs, n, pk)
                    if ((pk in pm) or ((not al_eq(avp, sym("bot"))) and (xa_be_leaf_iv_lo(avp) < 8)))
                    else None
                )
                if al_truthy(xa_be_leaf_iv_imp_live_in_p(st, b, pm, pk))
                else None
            )
            if (not al_equal(n, pk))
            else None
        )
        return xa_be_leaf_iv_blk_imp_ps(st, b, pm, frs, env, n, tail(pks), (cons(pk, acc) if al_truthy(ok) else acc))

# Equality and independent post-fixpoint soundness check for `imp` maps (independently enforcing live-in domination).
def xa_be_leaf_iv_imp_eq(a, b):
    return (xa_be_leaf_iv_imp_eq_ks(a, b, map_keys(a)) if al_num_eq(al_len(a), al_len(b)) else None)

def xa_be_leaf_iv_imp_eq_ks(a, b, ks):
    if (ks is None):
        return True
    elif ((head(ks) in b) and al_equal(a.get(head(ks)), b.get(head(ks)))):
        return xa_be_leaf_iv_imp_eq_ks(a, b, tail(ks))
    else:
        return None

def xa_be_leaf_iv_imp_sound_p(st, b, frs, im):
    if al_num_eq(al_len(im), 0):
        return True
    elif (al_num_eq(b, 0) or (frs is None)):
        return None
    else:
        cfg = st.get("cfg")
        pm = xa_be_leaf_iv_imp_pidx(cfg, xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), b)), 0, {})
        return xa_be_leaf_iv_imp_sound_ks(st, b, pm, frs, im, map_keys(im))

def xa_be_leaf_iv_imp_sound_ks(st, b, pm, frs, im, ks):
    if (ks is None):
        return True
    elif (al_truthy(xa_be_leaf_iv_imp_live_in_p(st, b, pm, head(ks))) and
        al_truthy(xa_be_leaf_iv_imp_sound_ps(st, b, pm, frs, head(ks), im.get(head(ks))))):
        return xa_be_leaf_iv_imp_sound_ks(st, b, pm, frs, im, tail(ks))
    else:
        return None

def xa_be_leaf_iv_imp_sound_ps(st, b, pm, frs, n, pks):
    if (pks is None):
        return True
    elif ((not al_equal(n, head(pks))) and
        al_truthy(xa_be_leaf_iv_imp_live_in_p(st, b, pm, head(pks))) and
        al_truthy(xa_be_leaf_iv_imp_holds_p(st, pm, frs, n, head(pks)))):
        return xa_be_leaf_iv_imp_sound_ps(st, b, pm, frs, n, tail(pks))
    else:
        return None

# Classify predecessor refs of header h into `(backs . ents)` (a backedge source is dominated by h).
def xa_be_leaf_iv_split_preds(ps, h, idom, reach, backs, ents):
    if (ps is None):
        return cons(reverse(backs), reverse(ents))
    elif (not (head(head(ps)) in idom)):
        return xa_be_leaf_iv_split_preds(tail(ps), h, idom, reach, backs, ents)
    elif al_truthy(xa_be_leaf_iv_dom_p(idom, h, head(head(ps)))):
        return xa_be_leaf_iv_split_preds(tail(ps), h, idom, reach, cons(head(ps), backs), ents)
    else:
        return xa_be_leaf_iv_split_preds(tail(ps), h, idom, reach, backs, cons(head(ps), ents))

# True when every backedge ref passes `(var pn)` itself at parameter position j (a pass-through parameter).
def xa_be_leaf_iv_pass_p(backs, j, pn):
    if (backs is None):
        return True
    elif al_truthy((
        lambda a:
            (pairp(a) and (al_eq(head(a), sym("var")) and al_equal(nth(1, a), pn)))
    )(nth(j, nth(2, head(backs))))):
        return xa_be_leaf_iv_pass_p(tail(backs), j, pn)
    else:
        return None

# Signed step of a backedge argument for loop header key xk: returns `(step . shl3-p)` or nil. Admits
# `(l.fix.word (l.add|l.sub X' (imm-i s)))` (for `val`, strictly requiring `s mod 8 == 0` so the tag mask is
# redundant once entry `Z` holds), `(l.add|l.sub X' (imm-i s))` (for `i64`), and the `-O2` `uiv2` unboxed-IV step
# `(l.sar (l.add|l.sub (l.shl X' 3) (imm-i 8*s)) 3)` (for `i64`, `shl3-p = t` so `closed-f` also verifies `8*X`
# never wraps). Any `l.add.ovf` join stays unmatched per Section 3.3 (f).
def xa_be_leaf_iv_step_of(cfg, a, xk, val_p):
    y = (nth(1, a) if (pairp(a) and al_eq(head(a), sym("var"))) else None)
    yi = (xa_be_leaf_iv_def(cfg, y) if al_truthy(y) else None)
    yop = (str(xa_air_inst_op(yi)) if al_truthy(yi) else "")
    z = (None if (yi is None) else (y if (not al_truthy(val_p)) else (xa_be_leaf_iv_a0var(yi) if al_equal(yop, "l.fix.word") else None)))
    s0 = xa_be_leaf_iv_step_addsub(cfg, z, xk, None)
    if ((not (s0 is None)) and ((not al_truthy(val_p)) or al_num_eq((s0 % 8), 0))):
        return cons(s0, None)
    elif ((not al_truthy(val_p)) and
        al_truthy(yi) and
        al_equal(yop, "l.sar") and
        al_equal(xa_be_leaf_iv_ty(cfg, y), "i64") and
        pairp(xa_air_inst_args(yi)) and
        pairp(tail(xa_air_inst_args(yi))) and
        al_equal(xa_be_leaf_iv_shcnt(nth(1, xa_air_inst_args(yi))), 3)):
        s1 = xa_be_leaf_iv_step_addsub(cfg, xa_be_leaf_iv_a0var(yi), xk, True)
        if (al_truthy(s1) and al_num_eq((s1 % 8), 0)):
            return cons(xa_be_leaf_iv_fdiv(s1, 8), True)
        else:
            return None
    else:
        return None

# Extract signed immediate step from `z = (l.add|l.sub base (imm-i s))` where base is congruent to xk (or `(l.shl X' 3)`
# when `shl3-p` is true).
def xa_be_leaf_iv_step_addsub(cfg, z, xk, shl3_p):
    zi = (xa_be_leaf_iv_def(cfg, z) if al_truthy(z) else None)
    zop = (str(xa_air_inst_op(zi)) if al_truthy(zi) else "")
    as_ = (xa_air_inst_args(zi) if al_truthy(zi) else None)
    if (not (al_truthy(zi) and
        al_equal(xa_be_leaf_iv_ty(cfg, z), "i64") and
        pairp(as_) and
        pairp(tail(as_)))):
        return None
    elif (al_equal(zop, "l.add") and
        al_truthy(xa_be_leaf_iv_step_base_p(cfg, head(as_), xk, shl3_p)) and
        al_truthy(xa_be_leaf_iv_immw(nth(1, as_)))):
        return head(xa_be_leaf_iv_immw(nth(1, as_)))
    elif (al_equal(zop, "l.add") and
        al_truthy(xa_be_leaf_iv_step_base_p(cfg, nth(1, as_), xk, shl3_p)) and
        al_truthy(xa_be_leaf_iv_immw(head(as_)))):
        return head(xa_be_leaf_iv_immw(head(as_)))
    elif (al_equal(zop, "l.sub") and
        al_truthy(xa_be_leaf_iv_step_base_p(cfg, head(as_), xk, shl3_p)) and
        al_truthy(xa_be_leaf_iv_immw(nth(1, as_)))):
        return (0 - head(xa_be_leaf_iv_immw(nth(1, as_))))
    else:
        return None

def xa_be_leaf_iv_step_base_p(cfg, o, xk, shl3_p):
    if (not (pairp(o) and al_eq(head(o), sym("var")))):
        return None
    elif (not al_truthy(shl3_p)):
        return al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, o)), xk)
    else:
        si = xa_be_leaf_iv_def(cfg, nth(1, o))
        sas = (
            xa_air_inst_args(si)
            if (al_truthy(si) and al_equal(str(xa_air_inst_op(si)), "l.shl"))
            else None
        )
        return (
            pairp(sas) and
            (
                pairp(tail(sas)) and
                (
                    pairp(head(sas)) and
                    (
                        al_eq(head(head(sas)), sym("var")) and
                        (
                            al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, head(sas))), xk) and
                            al_equal(xa_be_leaf_iv_shcnt(nth(1, sas)), 3)
                        )
                    )
                )
            )
        )

# Steps of every backedge at parameter j as `(steps . any-shl3-p)`, or nil when any backedge fails the step shape.
def xa_be_leaf_iv_steps(cfg, backs, j, xk, val_p, acc, shl3):
    if (backs is None):
        return cons(reverse(acc), shl3)
    else:
        sr = xa_be_leaf_iv_step_of(cfg, nth(j, nth(2, head(backs))), xk, val_p)
        if ((sr is None) or al_num_eq(head(sr), 0)):
            return None
        else:
            return xa_be_leaf_iv_steps(cfg, tail(backs), j, xk, val_p, cons(head(sr), acc), (shl3 if al_truthy(shl3) else tail(sr)))

# Canonical step operand of one rule (g) backedge argument `a` from latch block `lb` for parameter `qn` (`valp` when `val`):
# returns `('imm . c)` for immediate `c >= 0` (`c mod 8 == 0` for `val`), `('var . k)` for a loop-invariant `i64` operand
# whose `ckey` is `k`, or `('latch lb . sv)` for a loop-body `i64` operand `sv` (bounded at latch `lb`), else nil.
def xa_be_leaf_iv_qstep_one(cfg, idom, h, pass_, lb, a, qk, valp):
    y = (nth(1, a) if (pairp(a) and al_eq(head(a), sym("var"))) else None)
    yi = (xa_be_leaf_iv_def(cfg, y) if al_truthy(y) else None)
    z = (None if (yi is None) else (y if (not al_truthy(valp)) else (xa_be_leaf_iv_a0var(yi) if al_equal(str(xa_air_inst_op(yi)), "l.fix.word") else None)))
    zi = (xa_be_leaf_iv_def(cfg, z) if al_truthy(z) else None)
    as_ = (
        xa_air_inst_args(zi)
        if (al_truthy(zi) and
            al_equal(str(xa_air_inst_op(zi)), "l.add") and
            al_equal(xa_be_leaf_iv_ty(cfg, z), "i64"))
        else None
    )
    other = (None if (not (pairp(as_) and pairp(tail(as_)))) else (nth(1, as_) if (pairp(head(as_)) and
        al_eq(head(head(as_)), sym("var")) and
        al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, head(as_))), qk)) else (head(as_) if (pairp(nth(1, as_)) and
        al_eq(head(nth(1, as_)), sym("var")) and
        al_equal(xa_be_leaf_iv_ckey(cfg, nth(1, nth(1, as_))), qk)) else None)))
    if (other is None):
        return None
    elif al_truthy(xa_be_leaf_iv_immw(other)):
        c = head(xa_be_leaf_iv_immw(other))
        if ((c >= 0) and ((not al_truthy(valp)) or al_num_eq((c % 8), 0))):
            return cons(sym("imm"), c)
        else:
            return None
    elif (pairp(other) and
        al_eq(head(other), sym("var")) and
        al_equal(xa_be_leaf_iv_oty(cfg, other), "i64")):
        k = xa_be_leaf_iv_ckey(cfg, nth(1, other))
        if al_truthy(xa_be_leaf_iv_invariant_p(cfg, idom, h, other, pass_)):
            return cons(sym("var"), k)
        elif al_equal(k, qk):
            return None
        else:
            return cons(sym("latch"), cons(lb, nth(1, other)))
    else:
        return None

# Lockstep step of header parameter q across all backedges: returns `('imm . c)`, `('var . k)`, or `('latches . pairs)`, or nil.
def xa_be_leaf_iv_qstep_expand(lbs, sp, acc):
    if (lbs is None):
        return acc
    else:
        return xa_be_leaf_iv_qstep_expand(tail(lbs), sp, cons(cons(head(lbs), sp), acc))

def xa_be_leaf_iv_qstep(cfg, idom, h, pass_, backs, j, qk, valp, prev, prev_lbs):
    if (backs is None):
        return prev
    else:
        bk = head(backs)
        lb = head(bk)
        st = xa_be_leaf_iv_qstep_one(cfg, idom, h, pass_, lb, nth(j, nth(2, bk)), qk, valp)
        if (st is None):
            return None
        elif (prev is None):
            return xa_be_leaf_iv_qstep(cfg, idom, h, pass_, tail(backs), j, qk, valp, (cons(sym("latches"), [tail(st)]) if al_eq(head(st), sym("latch")) else st), [lb])
        elif ((not al_eq(head(prev), sym("latches"))) and al_equal(prev, st)):
            return xa_be_leaf_iv_qstep(cfg, idom, h, pass_, tail(backs), j, qk, valp, prev, cons(lb, prev_lbs))
        elif al_eq(head(prev), sym("latches")):
            p1 = (tail(st) if al_eq(head(st), sym("latch")) else cons(lb, st))
            return xa_be_leaf_iv_qstep(cfg, idom, h, pass_, tail(backs), j, qk, valp, cons(sym("latches"), cons(p1, tail(prev))), None)
        else:
            p0 = (tail(st) if al_eq(head(st), sym("latch")) else cons(lb, st))
            return xa_be_leaf_iv_qstep(cfg, idom, h, pass_, tail(backs), j, qk, valp, cons(sym("latches"), cons(p0, xa_be_leaf_iv_qstep_expand(prev_lbs, prev, None))), None)

# Index of the header parameter whose congruence key is xk, or nil.
def xa_be_leaf_iv_phi_idx(cfg, ps, xk, i):
    if (ps is None):
        return None
    elif al_equal(xa_be_leaf_iv_ckey(cfg, xa_air_v_param_name(head(ps))), xk):
        return i
    else:
        return xa_be_leaf_iv_phi_idx(cfg, tail(ps), xk, al_wrap((i + 1)))

# True when every element of xs satisfies the sign of `pos-p`.
def xa_be_leaf_iv_all_sign_p(xs, pos_p):
    if (xs is None):
        return True
    elif al_truthy((al_bool((head(xs) > 0)) if al_truthy(pos_p) else al_bool((head(xs) < 0)))):
        return xa_be_leaf_iv_all_sign_p(tail(xs), pos_p)
    else:
        return None

# True when every element of xs equals x.
def xa_be_leaf_iv_all_eq_p(xs, x):
    if (xs is None):
        return True
    elif al_num_eq(head(xs), x):
        return xa_be_leaf_iv_all_eq_p(tail(xs), x)
    else:
        return None

# Loop invariance of bound operand o at header h: an immediate, a key defined outside the loop (not dominated by h),
# or a pass-through parameter of h.
def xa_be_leaf_iv_invariant_p(cfg, idom, h, o, pass_names):
    if (pairp(o) and al_eq(head(o), sym("imm-i"))):
        return True
    elif (pairp(o) and al_eq(head(o), sym("var"))):
        k = xa_be_leaf_iv_ckey(cfg, nth(1, o))
        d = xa_be_leaf_iv_def_blk(cfg, k)
        if al_truthy(xa_be_x64_leaf_in_p(k, pass_names)):
            return True
        elif (d >= 0):
            return al_bool((not al_truthy(xa_be_leaf_iv_dom_p(idom, h, d))))
        else:
            return (xa_be_leaf_iv_entry_param_p(cfg, k) if (h > 0) else None)
    else:
        return None

# True when name k is a function (entry-block) parameter.
def xa_be_leaf_iv_entry_param_p(cfg, k):
    return xa_be_x64_leaf_in_p(
        k,
        xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), 0)), None)
    )

# Names of the pass-through parameters of header params ps.
def xa_be_leaf_iv_pass_names(ps, backs, j, acc):
    if (ps is None):
        return acc
    elif al_truthy(xa_be_leaf_iv_pass_p(backs, j, xa_air_v_param_name(head(ps)))):
        return xa_be_leaf_iv_pass_names(tail(ps), backs, al_wrap((j + 1)), cons(xa_air_v_param_name(head(ps)), acc))
    else:
        return xa_be_leaf_iv_pass_names(tail(ps), backs, al_wrap((j + 1)), acc)

# Collect rule (g) parameters `(j qname step-spec valp)` of header params ps (`i64` or `val`, not the loop word itself).
def xa_be_leaf_iv_gparams(cfg, idom, h, pass_, ps, backs, j, phi_j, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        valp = al_equal(pty, "val")
        ok = (
            (
                (valp if al_truthy(valp) else al_equal(pty, "i64"))
                if (not al_truthy(xa_be_x64_leaf_in_p(pn, pass_)))
                else None
            )
            if (not al_num_eq(j, phi_j))
            else None
        )
        sp = (
            xa_be_leaf_iv_qstep(cfg, idom, h, pass_, backs, j, xa_be_leaf_iv_ckey(cfg, pn), valp, None, None)
            if al_truthy(ok)
            else None
        )
        return xa_be_leaf_iv_gparams(cfg, idom, h, pass_, tail(ps), backs, al_wrap((j + 1)), phi_j, (acc if (sp is None) else cons([j, pn, sp, valp], acc)))

# Swap an ordered compare opcode when flipping operand order (`B op X` -> `X op' B`).
def xa_be_leaf_iv_flip_cmp(op):
    if al_equal(op, "l.lt"):
        return "l.gt"
    elif al_equal(op, "l.le"):
        return "l.ge"
    elif al_equal(op, "l.gt"):
        return "l.lt"
    elif al_equal(op, "l.ge"):
        return "l.le"
    else:
        return ""

# Match operand o as a non-pass-through header parameter `(j xk csh coff)`: direct phi `(j k nil 0)`, `-O2`
# unboxed-IV scaled form `(l.shl phi (imm-i 3))` `(ju ku t 0)`, or constant-offset `(l.add|l.sub X (imm-i c))`
# `(ja ka nil c)` / `(ja ka nil -c)` (chunked buffer loops `(<= (+ i k) n)`).
def xa_be_leaf_iv_hdr_phi(cfg, ps, pass_, o):
    if (pairp(o) and al_eq(head(o), sym("var"))):
        v = nth(1, o)
        k = xa_be_leaf_iv_ckey(cfg, v)
        j = xa_be_leaf_iv_phi_idx(cfg, ps, k, 0)
        if (al_truthy(j) and (not al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(nth(j, ps)), pass_)))):
            return [j, k, None, 0]
        else:
            si = xa_be_leaf_iv_def(cfg, v)
            sop = (str(xa_air_inst_op(si)) if al_truthy(si) else "")
            sas = (
                xa_air_inst_args(si)
                if (al_truthy(si) and al_equal(xa_be_leaf_iv_ty(cfg, v), "i64"))
                else None
            )
            if (al_equal(sop, "l.shl") and
                pairp(sas) and
                pairp(tail(sas)) and
                pairp(head(sas)) and
                al_eq(head(head(sas)), sym("var")) and
                al_equal(xa_be_leaf_iv_shcnt(nth(1, sas)), 3)):
                ku = xa_be_leaf_iv_ckey(cfg, nth(1, head(sas)))
                ju = xa_be_leaf_iv_phi_idx(cfg, ps, ku, 0)
                if (al_truthy(ju) and
                    al_equal(str(xa_air_v_param_type(nth(ju, ps))), "i64") and
                    (not al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(nth(ju, ps)), pass_)))):
                    return [ju, ku, True, 0]
                else:
                    return None
            elif ((al_equal(sop, "l.add") or al_equal(sop, "l.sub")) and pairp(sas) and pairp(tail(sas))):
                return xa_be_leaf_iv_hdr_off(cfg, ps, pass_, sop, head(sas), nth(1, sas))
            else:
                return None
    else:
        return None

# Match constant-offset `(l.add|l.sub X (imm-i c))` (either order for `l.add`) against header phi list ps.
def xa_be_leaf_iv_hdr_off(cfg, ps, pass_, op, a, b):
    wb = xa_be_leaf_iv_immw(b)
    wa = (xa_be_leaf_iv_immw(a) if ((wb is None) and al_equal(op, "l.add")) else None)
    vo = (a if al_truthy(wb) else (b if al_truthy(wa) else None))
    c = (((0 - head(wb)) if al_equal(op, "l.sub") else head(wb)) if al_truthy(wb) else (head(wa) if al_truthy(wa) else None))
    k = (
        xa_be_leaf_iv_ckey(cfg, nth(1, vo))
        if (al_truthy(c) and pairp(vo) and al_eq(head(vo), sym("var")))
        else None
    )
    j = (xa_be_leaf_iv_phi_idx(cfg, ps, k, 0) if al_truthy(k) else None)
    if (al_truthy(j) and (not al_truthy(xa_be_x64_leaf_in_p(xa_air_v_param_name(nth(j, ps)), pass_)))):
        return [j, k, None, c]
    else:
        return None

# Rule (f)/(g) shape match of header h: a map of the loop description, or a map with only "backs"/"pass" when the
# counted-loop rule is unmatched (its parameters then widen). Accepts `(op X B)`, `(op (l.shl X 3) B)`,
# `(op (l.add|l.sub X c) B)`, and symmetric forms.
def xa_be_leaf_iv_match_loop(cfg, idom, h, backs, ents):
    blk = xa_air_v_blk_at(cfg.get("blks"), h)
    ps = xa_air_blk_params(blk)
    pass_ = xa_be_leaf_iv_pass_names(ps, backs, 0, None)
    base = map_put(map_put(map_put({}, "backs", backs), "ents", ents), "pass", pass_)
    tm = xa_air_blk_term(blk)
    ta = xa_air_term_args(tm)
    cv = (
        nth(1, head(ta))
        if (al_equal(str(xa_air_term_op(tm)), "br") and
            pairp(ta) and
            pairp(head(ta)) and
            al_eq(head(head(ta)), sym("var")))
        else None
    )
    ci = (xa_be_leaf_iv_def(cfg, cv) if al_truthy(cv) else None)
    op0 = (str(xa_air_inst_op(ci)) if al_truthy(ci) else "")
    as_ = (xa_air_inst_args(ci) if al_truthy(ci) else None)
    ord_p = (
        (
            pairp(as_) and
            (
                pairp(tail(as_)) and
                (
                    al_equal(xa_be_leaf_iv_oty(cfg, head(as_)), "i64") and
                    al_equal(xa_be_leaf_iv_oty(cfg, nth(1, as_)), "i64")
                )
            )
        )
        if al_truthy(xa_be_x64_leaf_in_p(op0, ["l.lt", "l.le", "l.gt", "l.ge"]))
        else None
    )
    m0 = (xa_be_leaf_iv_hdr_phi(cfg, ps, pass_, head(as_)) if al_truthy(ord_p) else None)
    m1 = (
        xa_be_leaf_iv_hdr_phi(cfg, ps, pass_, nth(1, as_))
        if (al_truthy(ord_p) and (m0 is None))
        else None
    )
    flip = (al_bool((m0 is None)) and al_bool((not (m1 is None))))
    mh = (m1 if al_truthy(flip) else m0)
    op = (xa_be_leaf_iv_flip_cmp(op0) if al_truthy(flip) else op0)
    j = (nth(0, mh) if al_truthy(mh) else None)
    xk = (nth(1, mh) if al_truthy(mh) else None)
    csh = (nth(2, mh) if al_truthy(mh) else None)
    coff = (nth(3, mh) if al_truthy(mh) else 0)
    bop = ((head(as_) if al_truthy(flip) else nth(1, as_)) if al_truthy(ord_p) else None)
    pn = (xa_air_v_param_name(nth(j, ps)) if al_truthy(j) else None)
    valp = (al_equal(str(xa_air_v_param_type(nth(j, ps))), "val") if al_truthy(j) else None)
    sr = (xa_be_leaf_iv_steps(cfg, backs, j, xk, valp, None, None) if al_truthy(j) else None)
    steps = (head(sr) if al_truthy(sr) else None)
    shl3 = (tail(sr) if al_truthy(sr) else None)
    inc = (xa_be_leaf_iv_all_sign_p(steps, True) if al_truthy(steps) else None)
    dec = (xa_be_leaf_iv_all_sign_p(steps, None) if al_truthy(steps) else None)
    slot = (None if (steps is None) else ((1 if (al_equal(op, "l.lt") or al_equal(op, "l.le")) else 2) if al_truthy(inc) else ((1 if (al_equal(op, "l.gt") or al_equal(op, "l.ge")) else 2) if al_truthy(dec) else None)))
    strict = (
        (al_equal(op, "l.lt") or al_equal(op, "l.ge"))
        if al_truthy(inc)
        else (al_equal(op, "l.gt") or al_equal(op, "l.le"))
    )
    cref = (xa_be_leaf_iv_slot_ref(xa_be_leaf_iv_succs(cfg, h), slot) if al_truthy(slot) else None)
    c = (nth(1, cref) if al_truthy(cref) else None)
    if (al_truthy(c) and
        al_num_eq(xa_list_len(xa_be_leaf_iv_preds(cfg, c)), 1) and
        (xa_list_len(backs) > 0) and
        al_truthy(xa_be_leaf_iv_backs_dom_p(idom, c, backs)) and
        al_truthy(xa_be_leaf_iv_invariant_p(cfg, idom, h, bop, pass_)) and
        (not al_truthy(xa_be_x64_leaf_in_p(pn, pass_)))):
        return xa_be_leaf_iv_puts(base, [
            "f",
            True,
            "j",
            j,
            "pn",
            pn,
            "xk",
            xk,
            "bop",
            bop,
            "slot",
            slot,
            "strict",
            strict,
            "inc",
            inc,
            "steps",
            steps,
            "shl3",
            shl3,
            "csh",
            csh,
            "coff",
            coff,
            "valp",
            valp,
            "c",
            c,
            "g",
            (
                xa_be_leaf_iv_gparams(cfg, idom, h, pass_, ps, backs, 0, j, None)
                if (al_truthy(inc) and al_truthy(xa_be_leaf_iv_all_eq_p(steps, head(steps))))
                else None
            )
        ])
    else:
        return base

# The successor ref of slot k.
def xa_be_leaf_iv_slot_ref(rs, k):
    if (rs is None):
        return None
    elif al_num_eq(nth(0, head(rs)), k):
        return head(rs)
    else:
        return xa_be_leaf_iv_slot_ref(tail(rs), k)

# True when block c dominates every backedge source.
def xa_be_leaf_iv_backs_dom_p(idom, c, backs):
    if (backs is None):
        return True
    elif al_truthy(xa_be_leaf_iv_dom_p(idom, c, head(head(backs)))):
        return xa_be_leaf_iv_backs_dom_p(idom, c, tail(backs))
    else:
        return None

# Map every loop header (a block with a backedge predecessor) to its loop description.
def xa_be_leaf_iv_loops(cfg, rpo, idom, acc):
    if (rpo is None):
        return acc
    else:
        h = head(rpo)
        sp = xa_be_leaf_iv_split_preds(xa_be_leaf_iv_preds(cfg, h), h, idom, None, None, None)
        return xa_be_leaf_iv_loops(cfg, tail(rpo), idom, (
            acc
            if (head(sp) is None)
            else map_put(acc, h, xa_be_leaf_iv_match_loop(cfg, idom, h, head(sp), tail(sp)))
        ))

# Hull of a list of AVs ('bot when empty).
def xa_be_leaf_iv_hull(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_leaf_iv_hull(tail(xs), xa_be_leaf_iv_join(acc, head(xs)))

# Join of a list of b1 constants: the common constant, or nil.
def xa_be_leaf_iv_b1_join(xs):
    if (xs is None):
        return None
    elif (head(xs) is None):
        return None
    elif al_truthy(xa_be_leaf_iv_all_same_p(tail(xs), head(xs))):
        return head(xs)
    else:
        return None

def xa_be_leaf_iv_all_same_p(xs, x):
    if (xs is None):
        return True
    elif al_eq(head(xs), x):
        return xa_be_leaf_iv_all_same_p(tail(xs), x)
    else:
        return None

# Feasible incoming refs of block b: `(p slot args env)` for every reached predecessor whose edge is not 'bot.
def xa_be_leaf_iv_feasible(st, ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        r = head(ps)
        e = (
            xa_be_leaf_iv_edge_env(st, nth(0, r), nth(1, r))
            if (nth(0, r) in st.get("reach"))
            else sym("bot")
        )
        return xa_be_leaf_iv_feasible(st, tail(ps), (acc if al_eq(e, sym("bot")) else cons([nth(0, r), nth(1, r), nth(2, r), e], acc)))

# Contribution of argument a (to a parameter of type pty) evaluated at the end of its predecessor under env e.
def xa_be_leaf_iv_contrib(st, pty, a, e):
    if al_equal(pty, "b1"):
        return xa_be_leaf_iv_b1_of(st, a)
    else:
        return xa_be_leaf_iv_opv_env(st, e, a)

# Contributions at parameter position j from refs rs.
def xa_be_leaf_iv_contribs(st, rs, j, pty, acc):
    if (rs is None):
        return reverse(acc)
    else:
        return xa_be_leaf_iv_contribs(st, tail(rs), j, pty, cons(xa_be_leaf_iv_contrib(st, pty, nth(j, nth(2, head(rs))), nth(3, head(rs))), acc))

# Synthetic entry-edge seed of function parameter pn (Section 3.3): its representation-tag seed, top otherwise.
def xa_be_leaf_iv_seed_of(st, pn, pty):
    sd = st.get("seeds")
    if al_equal(pty, "b1"):
        return None
    elif ((pn in sd) and (not (sd.get(pn) is None))):
        return sd.get(pn)
    else:
        return xa_be_leaf_iv_top()

# Rule (f) closed form at header h from entry-side hull `eh` of the loop word and bound AV bv:
# `(hdr cont cont-bot xmax ilo)` or nil when the overflow precondition fails (rule unmatched).
def xa_be_leaf_iv_closed_f(lp, eh, bv):
    steps = lp.get("steps")
    shl3 = lp.get("shl3")
    csh = lp.get("csh")
    coff0 = lp.get("coff")
    coff = (coff0 if numberp(coff0) else 0)
    zs = xa_be_leaf_iv_steps_z8_p(steps)
    zx = (zs if al_truthy(xa_be_leaf_iv_z(eh)) else None)
    zb = xa_be_leaf_iv_z(bv)
    ilo = xa_be_leaf_iv_lo(eh)
    ihi = xa_be_leaf_iv_hi(eh)
    smin = xa_be_leaf_iv_smin()
    smax = xa_be_leaf_iv_smax()
    if (al_truthy(lp.get("valp")) and (not al_truthy(zx))):
        return None
    elif (al_truthy(csh) and (((8 * ilo) < smin) or ((8 * ihi) > smax))):
        return None
    elif ((not al_num_eq(coff, 0)) and (((ilo + coff) < smin) or ((ihi + coff) > smax))):
        return None
    elif al_truthy(lp.get("inc")):
        smx = xa_be_leaf_iv_list_max(steps)
        bhi = xa_be_leaf_iv_hi(bv)
        xmax = (xa_be_leaf_iv_fdiv(((bhi - 1) if al_truthy(lp.get("strict")) else bhi), 8) if al_truthy(csh) else ((bhi - coff) if (not al_truthy(lp.get("strict"))) else (((bhi - 8) - coff) if (al_truthy(zx) and al_truthy(zb) and al_num_eq((coff % 8), 0)) else ((bhi - 1) - coff))))
        hhi = xa_be_leaf_iv_max(ihi, (xmax + smx))
        coff_ok = (
            al_bool(al_num_eq(coff, 0)) or
            (al_bool(((ilo + coff) >= smin)) and al_bool(((hhi + coff) <= smax)))
        )
        sh_ok = ((al_bool(((8 * ilo) >= smin)) and al_bool(((8 * hhi) <= smax))) if al_truthy(csh) else ((al_bool(((8 * ilo) >= smin)) and al_bool(((8 * (xmax + smx)) <= smax))) if al_truthy(shl3) else True))
        if (xmax < ilo):
            return [xa_be_leaf_iv_sv(True, ilo, ihi, zx), sym("bot"), True, xmax, ilo]
        elif (al_truthy(coff_ok) and al_truthy(sh_ok) and ((xmax + smx) <= smax)):
            return [xa_be_leaf_iv_sv(True, ilo, hhi, zx), xa_be_leaf_iv_sv(True, ilo, xmax, zx), None, xmax, ilo]
        else:
            return None
    else:
        smn = xa_be_leaf_iv_list_min(steps)
        blo = xa_be_leaf_iv_lo(bv)
        xmin = (xa_be_leaf_iv_fdiv((blo + (8 if al_truthy(lp.get("strict")) else 7)), 8) if al_truthy(csh) else ((blo - coff) if (not al_truthy(lp.get("strict"))) else (((blo + 8) - coff) if (al_truthy(zx) and al_truthy(zb) and al_num_eq((coff % 8), 0)) else ((blo + 1) - coff))))
        hlo = xa_be_leaf_iv_min(ilo, (xmin + smn))
        coff_ok = (
            al_bool(al_num_eq(coff, 0)) or
            (al_bool(((hlo + coff) >= smin)) and al_bool(((ihi + coff) <= smax)))
        )
        sh_ok = ((al_bool(((8 * hlo) >= smin)) and al_bool(((8 * ihi) <= smax))) if al_truthy(csh) else ((al_bool(((8 * (xmin + smn)) >= smin)) and al_bool(((8 * ihi) <= smax))) if al_truthy(shl3) else True))
        if (xmin > ihi):
            return [xa_be_leaf_iv_sv(True, ilo, ihi, zx), sym("bot"), True, xmin, ihi]
        elif (al_truthy(coff_ok) and al_truthy(sh_ok) and ((xmin + smn) >= smin)):
            return [xa_be_leaf_iv_sv(True, hlo, ihi, zx), xa_be_leaf_iv_sv(True, xmin, ihi, zx), None, xmin, ihi]
        else:
            return None

# True when every step is a multiple of 8.
def xa_be_leaf_iv_steps_z8_p(xs):
    if (xs is None):
        return True
    elif al_num_eq((head(xs) % 8), 0):
        return xa_be_leaf_iv_steps_z8_p(tail(xs))
    else:
        return None

def xa_be_leaf_iv_list_max(xs):
    return xa_be_leaf_iv_list_ext(tail(xs), head(xs), True)

def xa_be_leaf_iv_list_ext(xs, acc, max_p):
    if (xs is None):
        return acc
    else:
        return xa_be_leaf_iv_list_ext(tail(xs), (xa_be_leaf_iv_max(acc, head(xs)) if al_truthy(max_p) else xa_be_leaf_iv_min(acc, head(xs))), max_p)

def xa_be_leaf_iv_list_min(xs):
    return xa_be_leaf_iv_list_ext(tail(xs), head(xs), None)

# Rule (g) closed form of a lockstep `i64` parameter with entry hull qh, step c, loop step s, and rule (f) result fr:
# `(hdr . cont)`, or nil when `qhi + c*(T + 1)` leaves the signed word (q then widens).
# Rule (g) closed form for lockstep parameter with entry hull `qh`, non-negative step AV `cav` (`valp` requires Z),
# loop step `s > 0`, and matched rule (f) result `fr`: `(hdr . cont)` or nil.
def xa_be_leaf_iv_closed_g(qh, cav, valp, s, fr):
    clo = xa_be_leaf_iv_lo(cav)
    chi = xa_be_leaf_iv_hi(cav)
    zq = (xa_be_leaf_iv_z(cav) if al_truthy(xa_be_leaf_iv_z(qh)) else None)
    qlo = xa_be_leaf_iv_lo(qh)
    qhi = xa_be_leaf_iv_hi(qh)
    if ((clo < 0) or (al_truthy(valp) and (not al_truthy(zq)))):
        return None
    elif al_truthy(nth(2, fr)):
        return cons(xa_be_leaf_iv_sv(True, qlo, qhi, zq), sym("bot"))
    else:
        tt = xa_be_leaf_iv_fdiv((nth(3, fr) - nth(4, fr)), s)
        top1 = (qhi + (chi * (tt + 1)))
        if (top1 <= xa_be_leaf_iv_smax()):
            return cons(xa_be_leaf_iv_sv(True, qlo, top1, zq), xa_be_leaf_iv_sv(True, qlo, (qhi + (chi * tt)), zq))
        else:
            return None

# Entry refinement map of block b from its feasible refs frs: the edge env of a single feasible ref (that edge
# dominates b), otherwise the env of b's immediate dominator; the entry block has none.
def xa_be_leaf_iv_blk_env(st, b, frs):
    if al_num_eq(b, 0):
        return {}
    elif (pairp(frs) and (tail(frs) is None)):
        return nth(3, head(frs))
    else:
        idom = st.get("idom")
        if (b in idom):
            return xa_be_leaf_iv_env(st, idom.get(b))
        else:
            return {}

# Refs among frs whose source is NOT dominated by header h (entry-side contributions).
def xa_be_leaf_iv_ents(st, h, frs, acc):
    if (frs is None):
        return reverse(acc)
    elif al_truthy(xa_be_leaf_iv_dom_p(st.get("idom"), h, nth(0, head(frs)))):
        return xa_be_leaf_iv_ents(st, h, tail(frs), acc)
    else:
        return xa_be_leaf_iv_ents(st, h, tail(frs), cons(head(frs), acc))

# Parameter results of block b: `(plist efacts)` where plist holds `(name type kind value)` (kind 'join / 'cf /
# 'widen) and efacts is nil or `(slot . refmap-or-bot)` for a matched counted loop's continuation edge.
def xa_be_leaf_iv_params_eval(st, b, frs, env):
    cfg = st.get("cfg")
    ps = xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), b))
    lps = st.get("loops")
    lp = (lps.get(b) if ((b in lps) and (not (b in st.get("um")))) else None)
    ents = (xa_be_leaf_iv_ents(st, b, frs, None) if al_truthy(lp) else frs)
    fp = (lp.get("f") if al_truthy(lp) else None)
    j0 = (lp.get("j") if al_truthy(fp) else -1)
    eh = (
        xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, ents, j0, ps), sym("bot"))
        if al_truthy(fp)
        else sym("bot")
    )
    fr = (
        xa_be_leaf_iv_closed_f(lp, eh, xa_be_leaf_iv_opv_env(st, env, lp.get("bop")))
        if (al_truthy(fp) and (not al_eq(eh, sym("bot"))))
        else None
    )
    gs = (
        xa_be_leaf_iv_gvals(st, b, ents, env, ps, lp, fr, lp.get("g"), None)
        if al_truthy(fr)
        else None
    )
    return [
        xa_be_leaf_iv_plist(st, b, frs, ents, ps, ps, 0, lp, fr, gs, None),
        (
            cons(
                lp.get("slot"),
                (
                    sym("bot")
                    if al_truthy(nth(2, fr))
                    else xa_be_leaf_iv_gfacts(cfg, gs, map_put({}, lp.get("xk"), nth(1, fr)))
                )
            )
            if al_truthy(fr)
            else None
        )
    ]

# Contributions at parameter j of block b from refs rs, plus the synthetic entry edge when b is the entry block.
def xa_be_leaf_iv_pcontribs(st, b, rs, j, ps):
    p = nth(j, ps)
    pty = str(xa_air_v_param_type(p))
    cs = xa_be_leaf_iv_contribs(st, rs, j, pty, None)
    if al_num_eq(b, 0):
        return cons(xa_be_leaf_iv_seed_of(st, xa_air_v_param_name(p), pty), cs)
    else:
        return cs

# Hull of step AVs across all latch entries `ps` (`(lb . sv-or-spec)`), or nil when any latch is unreachable yet.
def xa_be_leaf_iv_gstep_latches(st, env, ps, acc):
    if (ps is None):
        if al_eq(acc, sym("bot")):
            return None
        else:
            return acc
    else:
        it = head(ps)
        lb = head(it)
        sv = tail(it)
        if (not (lb in st.get("reach"))):
            return None
        else:
            av = (xa_be_leaf_iv_opv_env(st, xa_be_leaf_iv_env(st, lb), [sym("var"), sv]) if stringp(sv) else (xa_be_leaf_iv_const(tail(sv)) if (pairp(sv) and al_eq(head(sv), sym("imm"))) else (xa_be_leaf_iv_opv_env(st, env, [sym("var"), tail(sv)]) if (pairp(sv) and al_eq(head(sv), sym("var"))) else xa_be_leaf_iv_top())))
            return xa_be_leaf_iv_gstep_latches(st, env, tail(ps), xa_be_leaf_iv_join(acc, av))

# Rule (g) values `(j qname hdr cont)` of the lockstep parameters gl whose closed form exists.
def xa_be_leaf_iv_gvals(st, b, ents, env, ps, lp, fr, gl, acc):
    if (gl is None):
        return reverse(acc)
    else:
        g = head(gl)
        sp = nth(2, g)
        cav = (xa_be_leaf_iv_const(tail(sp)) if al_eq(head(sp), sym("imm")) else (xa_be_leaf_iv_opv_env(st, env, [sym("var"), tail(sp)]) if al_eq(head(sp), sym("var")) else (xa_be_leaf_iv_gstep_latches(st, env, tail(sp), sym("bot")) if al_eq(head(sp), sym("latches")) else None)))
        qh = xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, ents, nth(0, g), ps), sym("bot"))
        cg = (
            None
            if ((cav is None) or al_eq(qh, sym("bot")))
            else xa_be_leaf_iv_closed_g(qh, cav, nth(3, g), head(lp.get("steps")), fr)
        )
        return xa_be_leaf_iv_gvals(st, b, ents, env, ps, lp, fr, tail(gl), (acc if (cg is None) else cons([nth(0, g), nth(1, g), head(cg), tail(cg)], acc)))

# Add each rule (g) continuation fact to refinement map m.
def xa_be_leaf_iv_gfacts(cfg, gs, m):
    if (gs is None):
        return m
    else:
        return xa_be_leaf_iv_gfacts(cfg, tail(gs), map_put(m, xa_be_leaf_iv_ckey(cfg, nth(1, head(gs))), nth(3, head(gs))))

# Rule (g) entry for parameter index j, or nil.
def xa_be_leaf_iv_gfind(gs, j):
    if (gs is None):
        return None
    elif al_num_eq(nth(0, head(gs)), j):
        return head(gs)
    else:
        return xa_be_leaf_iv_gfind(tail(gs), j)

# Per-parameter results in order (aps is the full parameter list, ps its unvisited tail at index j).
def xa_be_leaf_iv_plist(st, b, frs, ents, aps, ps, j, lp, fr, gs, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        g = xa_be_leaf_iv_gfind(gs, j)
        r = ([sym("join"), xa_be_leaf_iv_b1_join(xa_be_leaf_iv_pcontribs(st, b, frs, j, aps))] if al_equal(pty, "b1") else ([sym("cf"), nth(0, fr)] if (al_truthy(fr) and al_num_eq(j, lp.get("j"))) else ([sym("cf"), nth(2, g)] if al_truthy(g) else ([sym("join"), xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, ents, j, aps), sym("bot"))] if (al_truthy(lp) and al_truthy(xa_be_x64_leaf_in_p(pn, lp.get("pass")))) else ([sym("widen"), xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, frs, j, aps), sym("bot"))] if al_truthy(lp) else [sym("join"), xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, frs, j, aps), sym("bot"))])))))
        return xa_be_leaf_iv_plist(st, b, frs, ents, aps, tail(ps), al_wrap((j + 1)), lp, fr, gs, cons([pn, pty, nth(0, r), nth(1, r)], acc))

# Store one block parameter result under the per-SSA widening budget (Neon R4-3): at most 4 `(S, U)` growths per
# round (a 5th is absorbing top), unmatched loop-header parameters widen still-growing bounds after 2 visits.
# Returns `(st . changed-p)`.
def xa_be_leaf_iv_put_param(st, pe):
    pn = nth(0, pe)
    pty = nth(1, pe)
    kind = nth(2, pe)
    val = nth(3, pe)
    if al_equal(pty, "b1"):
        bc = st.get("bc")
        old = (bc.get(pn) if (pn in bc) else sym("none"))
        v = (val if al_eq(old, sym("none")) else (val if al_eq(old, val) else None))
        return cons(map_put(st, "bc", map_put(bc, pn, v)), al_bool((not al_eq(old, v))))
    else:
        vals = st.get("vals")
        old = (vals.get(pn) if (pn in vals) else sym("bot"))
        nv = (xa_be_leaf_iv_top() if al_eq(val, sym("bot")) else val)
        v0 = (nv if al_eq(kind, sym("cf")) else xa_be_leaf_iv_join(old, nv))
        sug = (
            al_bool((not al_eq(old, sym("bot")))) and
            al_bool((not al_truthy(xa_be_leaf_iv_leq(xa_be_leaf_iv_norm(xa_be_leaf_iv_lo(v0), xa_be_leaf_iv_hi(v0), xa_be_leaf_iv_ulo(v0), xa_be_leaf_iv_uhi(v0), None), xa_be_leaf_iv_norm(xa_be_leaf_iv_lo(old), xa_be_leaf_iv_hi(old), xa_be_leaf_iv_ulo(old), xa_be_leaf_iv_uhi(old), None)))))
        )
        gm = st.get("grow")
        gn = (al_wrap(((gm.get(pn) if (pn in gm) else 0) + 1)) if al_truthy(sug) else (gm.get(pn) if (pn in gm) else 0))
        vm = st.get("vis")
        vn = al_wrap(((vm.get(pn) if (pn in vm) else 0) + 1))
        v = (xa_be_leaf_iv_top() if (gn > 4) else ((
            (
                lambda wlo:
                    (
                        lambda whi:
                            xa_be_leaf_iv_sv(True, wlo, whi, True)
                    )((
                            xa_be_leaf_iv_smax()
                            if (xa_be_leaf_iv_hi(v0) > xa_be_leaf_iv_hi(old))
                            else xa_be_leaf_iv_hi(old)
                        ))
            )((
                    xa_be_leaf_iv_smin()
                    if (xa_be_leaf_iv_lo(v0) < xa_be_leaf_iv_lo(old))
                    else xa_be_leaf_iv_lo(old)
                ))
            if al_truthy(xa_be_leaf_iv_z(v0))
            else xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), None)
        ) if (al_eq(kind, sym("widen")) and al_truthy(sug) and (gn > 1)) else v0))
        return cons(
            map_put(map_put(map_put(st, "vals", map_put(vals, pn, v)), "grow", map_put(gm, pn, gn)), "vis", map_put(vm, pn, vn)),
            al_bool((not ((not al_eq(old, sym("bot"))) and al_truthy(xa_be_leaf_iv_eqv(v, old)))))
        )

# Store all parameter results; `(st . changed-keys)`.
def xa_be_leaf_iv_put_params(st, pl, chg):
    if (pl is None):
        return cons(st, chg)
    else:
        r = xa_be_leaf_iv_put_param(st, head(pl))
        return xa_be_leaf_iv_put_params(head(r), tail(pl), (cons(nth(0, head(pl)), chg) if al_truthy(tail(r)) else chg))

# Store instruction facts monotonically (AVs join, a b1 constant that changes becomes unknown); `(st . changed-keys)`.
def xa_be_leaf_iv_put_facts(st, fs, chg):
    if (fs is None):
        return cons(st, chg)
    else:
        f = head(fs)
        if al_eq(nth(0, f), sym("bc")):
            bc = st.get("bc")
            old = (bc.get(nth(1, f)) if (nth(1, f) in bc) else sym("none"))
            v = (nth(2, f) if al_eq(old, sym("none")) else (old if al_eq(old, nth(2, f)) else None))
            return xa_be_leaf_iv_put_facts(map_put(st, "bc", map_put(bc, nth(1, f), v)), tail(fs), (cons(nth(1, f), chg) if (not al_eq(old, v)) else chg))
        else:
            vals = st.get("vals")
            old = (vals.get(nth(1, f)) if (nth(1, f) in vals) else sym("bot"))
            v = xa_be_leaf_iv_join(old, nth(2, f))
            return xa_be_leaf_iv_put_facts(map_put(st, "vals", map_put(vals, nth(1, f), v)), tail(fs), (
                cons(nth(1, f), chg)
                if (al_eq(old, sym("bot")) or (not al_truthy(xa_be_leaf_iv_eqv(v, old))))
                else chg
            ))

# Evaluate and store instructions i..n-1 of a block under env; `(st . changed-keys)`.
def xa_be_leaf_iv_put_insts(st, env, insts, i, n, chg):
    if (i >= n):
        return cons(st, chg)
    else:
        r = xa_be_leaf_iv_put_facts(st, xa_be_leaf_iv_inst_eval(st, env, xa_air_v_inst_at(insts, i)), chg)
        return xa_be_leaf_iv_put_insts(head(r), env, insts, al_wrap((i + 1)), n, tail(r))

# Equality of two refinement maps (or 'bot).
def xa_be_leaf_iv_env_eq(a, b):
    if (al_eq(a, sym("bot")) or al_eq(b, sym("bot"))):
        return al_eq(a, b)
    elif ((a is None) or (b is None)):
        return (al_bool((a is None)) and al_bool((b is None)))
    elif (not al_num_eq(al_len(a), al_len(b))):
        return None
    else:
        return xa_be_leaf_iv_env_eq_ks(a, b, map_keys(a))

def xa_be_leaf_iv_env_eq_ks(a, b, ks):
    if (ks is None):
        return True
    elif ((head(ks) in b) and al_truthy(xa_be_leaf_iv_eqv(a.get(head(ks)), b.get(head(ks))))):
        return xa_be_leaf_iv_env_eq_ks(a, b, tail(ks))
    else:
        return None

# Published outgoing edge-env list for block b (slots 1 and 2 for `br`, slot 0 for other blocks with successors).
def xa_be_leaf_iv_out_eenvs(st, b):
    cfg = st.get("cfg")
    tm = xa_air_blk_term(xa_air_v_blk_at(cfg.get("blks"), b))
    if al_equal(str(xa_air_term_op(tm)), "br"):
        return [xa_be_leaf_iv_edge_env(st, b, 1), xa_be_leaf_iv_edge_env(st, b, 2)]
    elif pairp(xa_be_leaf_iv_succs(cfg, b)):
        return [xa_be_leaf_iv_edge_env(st, b, 0)]
    else:
        return None

def xa_be_leaf_iv_eenvs_eq(a, b):
    if ((a is None) and (b is None)):
        return True
    elif ((a is None) or (b is None)):
        return None
    elif al_truthy(xa_be_leaf_iv_env_eq(head(a), head(b))):
        return xa_be_leaf_iv_eenvs_eq(tail(a), tail(b))
    else:
        return None

# Visit block b: recompute its env, parameters (joins, closed forms, budget), instruction facts, counted-loop
# continuation facts, and outgoing edge-envs. Returns `(st . blocks-to-enqueue)`.
def xa_be_leaf_iv_visit(st, b):
    cfg = st.get("cfg")
    frs = xa_be_leaf_iv_feasible(st, xa_be_leaf_iv_preds(cfg, b), None)
    if ((not al_num_eq(b, 0)) and (frs is None)):
        return cons(st, None)
    else:
        first = al_bool((not (b in st.get("reach"))))
        env = xa_be_leaf_iv_blk_env(st, b, frs)
        env_chg = (
            first
            if al_truthy(first)
            else al_bool((not al_truthy(xa_be_leaf_iv_env_eq(env, xa_be_leaf_iv_env(st, b)))))
        )
        imp1 = xa_be_leaf_iv_blk_imp(st, b, frs, env)
        imp_chg = (
            first
            if al_truthy(first)
            else al_bool((not al_truthy(xa_be_leaf_iv_imp_eq(imp1, xa_be_leaf_iv_imp_of(st, b)))))
        )
        st1 = map_put(map_put(map_put(st, "reach", map_put(st.get("reach"), b, True)), "env", map_put(st.get("env"), b, env)), "imp", map_put(st.get("imp"), b, imp1))
        pe = xa_be_leaf_iv_params_eval(st1, b, frs, env)
        r2 = xa_be_leaf_iv_put_params(st1, nth(0, pe), None)
        efk = ((str(b) + ":" + str(head(nth(1, pe)))) if al_truthy(nth(1, pe)) else None)
        ef0 = head(r2).get("ef")
        stale = xa_be_leaf_iv_ef_stale(ef0, b, efk)
        ef = xa_be_leaf_iv_ef_drop(ef0, stale)
        ef_chg = (
            True
            if pairp(stale)
            else (
                (
                    al_bool((not (efk in ef))) or
                    al_bool((not al_truthy(xa_be_leaf_iv_env_eq(ef.get(efk), tail(nth(1, pe))))))
                )
                if al_truthy(efk)
                else None
            )
        )
        st3 = map_put(head(r2), "ef", (map_put(ef, efk, tail(nth(1, pe))) if al_truthy(efk) else ef))
        insts = xa_air_blk_insts(xa_air_v_blk_at(cfg.get("blks"), b))
        r4 = xa_be_leaf_iv_put_insts(st3, env, insts, 0, xa_air_v_ninsts(insts), None)
        st4 = head(r4)
        ee = xa_be_leaf_iv_out_eenvs(st4, b)
        eem = st4.get("eenv")
        ee_chg = (
            first
            if al_truthy(first)
            else (al_bool((not (b in eem))) or al_bool((not al_truthy(xa_be_leaf_iv_eenvs_eq(ee, eem.get(b))))))
        )
        st5 = (map_put(st4, "eenv", map_put(eem, b, ee)) if al_truthy(ee_chg) else st4)
        ck = xa_append_fast(tail(r2), tail(r4))
        if (al_truthy(first) or
            al_truthy(env_chg) or
            al_truthy(imp_chg) or
            al_truthy(ef_chg) or
            al_truthy(ee_chg) or
            pairp(ck)):
            return cons(st5, xa_be_leaf_iv_dependents_ck(st5, b, ck))
        else:
            return cons(st5, None)

# Keys of the continuation-edge facts `b:1` / `b:2` stored in ef for header b other than efk (the slot the current
# visit matched, nil when rule (f) is unmatched or its closed form failed): every such fact is stale and must go.
def xa_be_leaf_iv_ef_stale(ef, b, efk):
    k1 = (str(b) + ":1")
    k2 = (str(b) + ":2")
    return xa_append_fast(
        ([k1] if ((k1 in ef) and (not al_equal(k1, efk))) else None),
        ([k2] if ((k2 in ef) and (not al_equal(k2, efk))) else None)
    )

# ef without the keys ks.
def xa_be_leaf_iv_ef_drop(ef, ks):
    if (ks is None):
        return ef
    else:
        return xa_be_leaf_iv_ef_drop(map_del(ef, head(ks)), tail(ks))

# Blocks to revisit after block b changed: CFG successors, dominator children (inheriting env/imp from b), and
# readers of only the keys `ck` whose stored `vals`/`bc` entry actually changed (preventing O(V^2) wakeups from
# unchanged `l.val.bits`/`h.refine` aliases).
def xa_be_leaf_iv_dependents_ck(st, b, ck):
    cfg = st.get("cfg")
    s1 = xa_be_leaf_iv_ref_tgts(xa_be_leaf_iv_succs(cfg, b), None)
    s2 = (s1 if (ck is None) else xa_be_leaf_iv_readers(st, ck, s1))
    kids = st.get("kids")
    return xa_append_fast((kids.get(b) if (b in kids) else None), s2)

# Targets of successor refs rs.
def xa_be_leaf_iv_ref_tgts(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_iv_ref_tgts(tail(rs), cons(nth(1, head(rs)), acc))

# Blocks reading any name congruent (same key) to a name of nms (including blocks whose `imp` map mentions key k).
def xa_be_leaf_iv_readers(st, nms, acc):
    if (nms is None):
        return acc
    else:
        ku = st.get("kuses")
        k = xa_be_leaf_iv_ckey(st.get("cfg"), head(nms))
        a1 = xa_append_fast((ku.get(k) if (k in ku) else None), acc)
        a2 = (
            xa_be_leaf_iv_imp_readers(st.get("imp"), map_keys(st.get("imp")), k, a1)
            if (al_truthy(xa_be_x64_leaf_in_p(k, st.get("imp-ns"))) or
                al_truthy(xa_be_x64_leaf_in_p(k, st.get("imp-ps"))))
            else a1
        )
        return xa_be_leaf_iv_readers(st, tail(nms), a2)

def xa_be_leaf_iv_imp_readers(imp, bs, k, acc):
    if (bs is None):
        return acc
    else:
        im = imp.get(head(bs))
        return xa_be_leaf_iv_imp_readers(imp, tail(bs), k, (
            cons(head(bs), acc)
            if ((al_len(im) > 0) and al_truthy(xa_be_leaf_iv_imp_mentions_p(im, map_keys(im), k)))
            else acc
        ))

def xa_be_leaf_iv_imp_mentions_p(im, ks, k):
    if (ks is None):
        return None
    elif (al_equal(head(ks), k) or al_truthy(xa_be_x64_leaf_in_p(k, im.get(head(ks))))):
        return True
    else:
        return xa_be_leaf_iv_imp_mentions_p(im, tail(ks), k)

# Insert the blocks of bs into the RPO-sorted, deduplicated worklist wl.
def xa_be_leaf_iv_wl_add(wl, bs, pos):
    if (bs is None):
        return wl
    else:
        return xa_be_leaf_iv_wl_add(xa_be_leaf_iv_wl_ins(wl, head(bs), pos), tail(bs), pos)

def xa_be_leaf_iv_wl_ins(wl, b, pos):
    return xa_be_leaf_iv_wl_ins_acc(wl, b, pos, None)

def xa_be_leaf_iv_wl_ins_acc(wl, b, pos, acc):
    if (not (b in pos)):
        return xa_rev_prepend(acc, wl)
    elif (wl is None):
        return reverse(cons(b, acc))
    elif al_num_eq(head(wl), b):
        return xa_rev_prepend(acc, wl)
    elif (pos.get(b) < pos.get(head(wl))):
        return xa_rev_prepend(acc, cons(b, wl))
    else:
        return xa_be_leaf_iv_wl_ins_acc(tail(wl), b, pos, cons(head(wl), acc))

# Deduplicated worklist that always pops the earliest queued block in RPO, hard-capped at `fuel` visits
# (reaching the cap is an implementation fault: 'fail declines cloning).
def xa_be_leaf_iv_wl(st, wl, fuel):
    if (wl is None):
        return st
    elif (fuel <= 0):
        return sym("fail")
    else:
        r = xa_be_leaf_iv_visit(st, head(wl))
        return xa_be_leaf_iv_wl(head(r), xa_be_leaf_iv_wl_add(tail(wl), tail(r), st.get("pos")), al_wrap((fuel - 1)))

# True when every key of the stored env `se` is refined at least as tightly by the recomputed env `re`.
def xa_be_leaf_iv_env_sound_p(re, se, ks):
    if (ks is None):
        return True
    elif al_eq(re, sym("bot")):
        return True
    elif ((head(ks) in re) and al_truthy(xa_be_leaf_iv_leq(re.get(head(ks)), se.get(head(ks))))):
        return xa_be_leaf_iv_env_sound_p(re, se, tail(ks))
    else:
        return None

# True when every AV of xs is contained in stored AV s.
def xa_be_leaf_iv_all_leq_p(xs, s):
    if (xs is None):
        return True
    elif al_truthy(xa_be_leaf_iv_leq(head(xs), s)):
        return xa_be_leaf_iv_all_leq_p(tail(xs), s)
    else:
        return None

# Check one recomputed parameter result against the stored state (closed forms must equal and contain every latch).
def xa_be_leaf_iv_chk_param(st, b, frs, ents, ps, j, pe):
    pn = nth(0, pe)
    pty = nth(1, pe)
    kind = nth(2, pe)
    val = nth(3, pe)
    if al_equal(pty, "b1"):
        bc = st.get("bc")
        return (al_bool((pn in bc)) and (al_bool((bc.get(pn) is None)) or al_eq(bc.get(pn), val)))
    else:
        vals = st.get("vals")
        return (
            (
                (
                    (
                        xa_be_leaf_iv_all_leq_p(xa_be_leaf_iv_contribs(st, xa_be_leaf_iv_minus_refs(frs, ents), j, pty, None), vals.get(pn))
                        if al_truthy(xa_be_leaf_iv_eqv(val, vals.get(pn)))
                        else None
                    )
                    if al_eq(kind, sym("cf"))
                    else xa_be_leaf_iv_leq(val, vals.get(pn))
                )
                if (not al_eq(vals.get(pn), sym("bot")))
                else None
            )
            if (pn in vals)
            else None
        )

# Refs of frs not in ents (by identity).
def xa_be_leaf_iv_minus_refs(frs, ents):
    return xa_be_leaf_iv_minus_refs_acc(frs, ents, None)

def xa_be_leaf_iv_minus_refs_acc(frs, ents, acc):
    if (frs is None):
        return reverse(acc)
    elif al_truthy(member(head(frs), ents)):
        return xa_be_leaf_iv_minus_refs_acc(tail(frs), ents, acc)
    else:
        return xa_be_leaf_iv_minus_refs_acc(tail(frs), ents, cons(head(frs), acc))

# Check every parameter result of block b.
def xa_be_leaf_iv_chk_params(st, b, frs, ents, ps, j, pl):
    if (pl is None):
        return True
    elif al_truthy(xa_be_leaf_iv_chk_param(st, b, frs, ents, ps, j, head(pl))):
        return xa_be_leaf_iv_chk_params(st, b, frs, ents, ps, al_wrap((j + 1)), tail(pl))
    else:
        return None

# Check recomputed instruction facts of insts i..n-1 against the stored ones.
def xa_be_leaf_iv_chk_insts(st, env, insts, i, n):
    if (i >= n):
        return True
    elif al_truthy(xa_be_leaf_iv_chk_facts(st, xa_be_leaf_iv_inst_eval(st, env, xa_air_v_inst_at(insts, i)))):
        return xa_be_leaf_iv_chk_insts(st, env, insts, al_wrap((i + 1)), n)
    else:
        return None

def xa_be_leaf_iv_chk_facts(st, fs):
    if (fs is None):
        return True
    elif al_eq(nth(0, head(fs)), sym("bc")):
        bc = st.get("bc")
        f = head(fs)
        return (
            (
                xa_be_leaf_iv_chk_facts(st, tail(fs))
                if ((bc.get(nth(1, f)) is None) or al_eq(bc.get(nth(1, f)), nth(2, f)))
                else None
            )
            if (nth(1, f) in bc)
            else None
        )
    else:
        vals = st.get("vals")
        f = head(fs)
        return (
            (
                xa_be_leaf_iv_chk_facts(st, tail(fs))
                if al_truthy(xa_be_leaf_iv_leq(nth(2, f), vals.get(nth(1, f))))
                else None
            )
            if (nth(1, f) in vals)
            else None
        )

# Checked post-fixpoint for block b (Opus R4-1, Neon R4-1, Sol R3-5): reachability agrees with stored facts, the
# stored env is sound, every parameter contains each reachable incoming contribution (closed forms equal), counted
# loop continuation facts equal their closed forms, and every transfer is contained in the stored value.
def xa_be_leaf_iv_chk_blk(st, b):
    cfg = st.get("cfg")
    frs = xa_be_leaf_iv_feasible(st, xa_be_leaf_iv_preds(cfg, b), None)
    now = (al_bool(al_num_eq(b, 0)) or pairp(frs))
    stored = al_bool((b in st.get("reach")))
    if (al_truthy(now) and (not al_truthy(stored))):
        return None
    elif (not al_truthy(stored)):
        return True
    else:
        env = xa_be_leaf_iv_blk_env(st, b, frs)
        senv = xa_be_leaf_iv_env(st, b)
        pe = xa_be_leaf_iv_params_eval(st, b, frs, senv)
        lps = st.get("loops")
        lp = (lps.get(b) if ((b in lps) and (not (b in st.get("um")))) else None)
        ents = (xa_be_leaf_iv_ents(st, b, frs, None) if al_truthy(lp) else frs)
        ps = xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), b))
        efk = ((str(b) + ":" + str(head(nth(1, pe)))) if al_truthy(nth(1, pe)) else None)
        insts = xa_air_blk_insts(xa_air_v_blk_at(cfg.get("blks"), b))
        return (
            (
                (
                    (
                        (
                            xa_be_leaf_iv_chk_insts(st, senv, insts, 0, xa_air_v_ninsts(insts))
                            if al_truthy((
                                True
                                if (efk is None)
                                else (
                                    xa_be_leaf_iv_env_eq(st.get("ef").get(efk), tail(nth(1, pe)))
                                    if (efk in st.get("ef"))
                                    else None
                                )
                            ))
                            else None
                        )
                        if (xa_be_leaf_iv_ef_stale(st.get("ef"), b, efk) is None)
                        else None
                    )
                    if al_truthy(xa_be_leaf_iv_chk_params(st, b, frs, ents, ps, 0, nth(0, pe)))
                    else None
                )
                if al_truthy(xa_be_leaf_iv_imp_sound_p(st, b, frs, xa_be_leaf_iv_imp_of(st, b)))
                else None
            )
            if al_truthy(xa_be_leaf_iv_env_sound_p(env, senv, map_keys(senv)))
            else None
        )

# Check every block of the RPO.
def xa_be_leaf_iv_chk_all(st, rpo):
    if (rpo is None):
        return True
    elif al_truthy(xa_be_leaf_iv_chk_blk(st, head(rpo))):
        return xa_be_leaf_iv_chk_all(st, tail(rpo))
    else:
        return None

# Map every key to the blocks reading any congruent name.
def xa_be_leaf_iv_kuses(cfg, ks, um, acc):
    if (ks is None):
        return acc
    else:
        k = xa_be_leaf_iv_ckey(cfg, head(ks))
        return xa_be_leaf_iv_kuses(cfg, tail(ks), um, map_put(acc, k, xa_append_fast(um.get(head(ks)), (acc.get(k) if (k in acc) else None))))

# Map every block to its dominator-tree children.
def xa_be_leaf_iv_kids(rpo, idom, acc):
    if (rpo is None):
        return acc
    else:
        b = head(rpo)
        return xa_be_leaf_iv_kids(tail(rpo), idom, (
            acc
            if al_num_eq(b, 0)
            else map_put(acc, idom.get(b), cons(b, (acc.get(idom.get(b)) if (idom.get(b) in acc) else None)))
        ))

# Total block-parameter count of blks.
def xa_be_leaf_iv_nparams(blks, b, nb, n):
    if (b >= nb):
        return n
    else:
        return xa_be_leaf_iv_nparams(blks, al_wrap((b + 1)), nb, al_wrap((n + xa_list_len(xa_air_blk_params(xa_air_v_blk_at(blks, b))))))

# One round of the Section 3.3 abstract interpretation on fn with parameter seeds `seeds` (name -> AV): the
# reducibility gate, the deduplicated RPO worklist under the 7-transition per-SSA budget and the
# `#blocks * (7 * #block-params + 1)` visit cap, then the checked post-fixpoint. Returns the analysis state or 'fail.
def xa_be_leaf_iv_analyze(fn, seeds):
    cfg = xa_be_leaf_iv_cfg(fn)
    if al_eq(cfg, sym("fail")):
        return sym("fail")
    else:
        rpo = xa_be_leaf_iv_rpo(cfg)
        pos = xa_be_leaf_iv_rpo_pos(rpo, 0, {})
        idom = xa_be_leaf_iv_idom(cfg, rpo, pos)
        if (not al_truthy(xa_be_leaf_iv_reducible_p(cfg, rpo, pos, idom))):
            return sym("fail")
        else:
            nb = cfg.get("nb")
            cap = al_wrap((nb * al_wrap((al_wrap((7 * xa_be_leaf_iv_nparams(cfg.get("blks"), 0, nb, 0))) + 1))))
            ips = xa_be_leaf_iv_imp_seed_ps(cfg, seeds)
            ins = xa_be_leaf_iv_imp_seed_ns(cfg, ips)
            st0 = xa_be_leaf_iv_puts({}, [
                "cfg",
                cfg,
                "rpo",
                rpo,
                "pos",
                pos,
                "idom",
                idom,
                "seeds",
                seeds,
                "loops",
                xa_be_leaf_iv_loops(cfg, rpo, idom, {}),
                "um",
                {},
                "kuses",
                xa_be_leaf_iv_kuses(cfg, map_keys(cfg.get("uses")), cfg.get("uses"), {}),
                "kids",
                xa_be_leaf_iv_kids(rpo, idom, {}),
                "imp-ps",
                ips,
                "imp-ns",
                ins,
                "imp",
                {},
                "vals",
                {},
                "bc",
                {},
                "env",
                {},
                "eenv",
                {},
                "reach",
                {},
                "grow",
                {},
                "vis",
                {},
                "ef",
                {}
            ])
            st1 = xa_be_leaf_iv_wl(st0, [0], cap)
            if (al_eq(st1, sym("fail")) or (not al_truthy(xa_be_leaf_iv_chk_all(st1, rpo)))):
                return sym("fail")
            else:
                return st1

# True when block b is reachable in analysis state st.
def xa_be_leaf_iv_reached_p(st, b):
    return al_bool((b in st.get("reach")))

# Proven branch decision of reachable block b ('true / 'false / nil): an infeasible or rule (f) 'bot edge is never
# taken.
def xa_be_leaf_iv_decision(st, b):
    if al_truthy(xa_be_leaf_iv_reached_p(st, b)):
        return nth(0, xa_be_leaf_iv_br_info(st, b))
    else:
        return None

# Block index of block name nm in analysis state st, or nil.
def xa_be_leaf_iv_bidx(st, nm):
    bi = st.get("cfg").get("bidx")
    if (nm in bi):
        return bi.get(nm)
    else:
        return None

