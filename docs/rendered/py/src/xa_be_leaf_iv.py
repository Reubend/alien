# [Alien pure view (python) | 191 fns, 0 structs | 0 effectful]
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

# `l.mul` (d): constant or singleton factor (either operand order) gives both views; otherwise top. Z when either.
def xa_be_leaf_iv_mul(a, b, oa, ob):
    wb = (lambda iw: (iw if al_truthy(iw) else xa_be_leaf_iv_singw(b)))(xa_be_leaf_iv_immw(ob))
    wa = (lambda iw: (iw if al_truthy(iw) else xa_be_leaf_iv_singw(a)))(xa_be_leaf_iv_immw(oa))
    x = (b if (wb is None) else a)
    w = (wa if (wb is None) else wb)
    z = al_or(xa_be_leaf_iv_z(a), lambda: xa_be_leaf_iv_z(b))
    if (w is None):
        return xa_be_leaf_iv_sv(None, 0, 0, z)
    else:
        c = head(w)
        p1 = (xa_be_leaf_iv_lo(x) * c)
        p2 = (xa_be_leaf_iv_hi(x) * c)
        sv = xa_be_leaf_iv_sv(True, xa_be_leaf_iv_min(p1, p2), xa_be_leaf_iv_max(p1, p2), z)
        return xa_be_leaf_iv_su(sv, al_bool((c >= 0)), (xa_be_leaf_iv_ulo(x) * c), (xa_be_leaf_iv_uhi(x) * c), z)

# `l.and` with a constant/singleton mask (either order) or general intervals; Z(x) with mask in [0, 7] is 0.
def xa_be_leaf_iv_and(a, b, oa, ob):
    wb = (lambda iw: (iw if al_truthy(iw) else xa_be_leaf_iv_singw(b)))(xa_be_leaf_iv_immw(ob))
    wa = (lambda iw: (iw if al_truthy(iw) else xa_be_leaf_iv_singw(a)))(xa_be_leaf_iv_immw(oa))
    x = (b if (wb is None) else a)
    w = (wa if (wb is None) else wb)
    if (w is None):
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
            return map_put(map_put(c, "blks", blks), "uses", xa_be_leaf_iv_cfg_uses(blks, 0, nb, {}))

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
        x = xa_be_leaf_iv_opv_env(st, env, ob)
        y = xa_be_leaf_iv_opv_env(st, env, nth(2, as_))
        return [
            [
                sym("av"),
                d0,
                (x if al_eq(c, sym("true")) else (y if al_eq(c, sym("false")) else xa_be_leaf_iv_join(x, y)))
            ]
        ]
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
        return [[sym("av"), d0, (xa_be_leaf_iv_meet(r0, gm) if al_truthy(gm) else r0)]]
    else:
        return [[sym("av"), d0, xa_be_leaf_iv_top()]]

# Verify exact Granlund-Montgomery constant-divisor unsigned remainder `x - q * d` (from `-O2` strength reduction of
# `l.urem` by constant d >= 2): checks exact arbitrary-precision bounds proving `q == floor(x / d)` for every 64-bit
# unsigned word x, returning `U = [0, min(uhi(x), d - 1)]`, or nil when the shape or inequality does not hold.
def xa_be_leaf_iv_gm_rem(cfg, oa, ob, va):
    xk = (xa_be_leaf_iv_ckey(cfg, nth(1, oa)) if (pairp(oa) and al_eq(head(oa), sym("var"))) else None)
    qdi = (
        xa_be_leaf_iv_def(cfg, nth(1, ob))
        if (al_truthy(xk) and pairp(ob) and al_eq(head(ob), sym("var")))
        else None
    )
    qdas = (
        xa_air_inst_args(qdi)
        if (al_truthy(qdi) and al_equal(str(xa_air_inst_op(qdi)), "l.mul"))
        else None
    )
    dw = (
        (cons(head(qdas), tail(xa_be_leaf_iv_immw(nth(1, qdas)))) if al_truthy(xa_be_leaf_iv_immw(nth(1, qdas))) else (cons(nth(1, qdas), tail(xa_be_leaf_iv_immw(head(qdas)))) if al_truthy(xa_be_leaf_iv_immw(head(qdas))) else None))
        if (pairp(qdas) and pairp(tail(qdas)))
        else None
    )
    q = (
        nth(1, head(dw))
        if (al_truthy(dw) and (tail(dw) >= 2) and pairp(head(dw)) and al_eq(head(head(dw)), sym("var")))
        else None
    )
    d = (tail(dw) if al_truthy(q) else None)
    if (al_truthy(q) and al_truthy(xa_be_leaf_iv_gm_q_ok_p(cfg, q, xk, d))):
        return xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_min(xa_be_leaf_iv_uhi(va), (d - 1)), None)
    else:
        return None

# True when SSA name q computes exact `floor(x / d)` for every u64 word x by either the simple `(umulh x m) >> sh`
# or add-shift `(t1 + ((x - t1) >> 1)) >> sh` Granlund-Montgomery sequence.
def xa_be_leaf_iv_gm_q_ok_p(cfg, q, xk, d):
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
    src = (nth(1, head(qas)) if (not (sh is None)) else q)
    shn = (sh if (not (sh is None)) else 0)
    m1 = xa_be_leaf_iv_gm_umulh(cfg, src, xk)
    m2 = (None if al_truthy(m1) else xa_be_leaf_iv_gm_addsh(cfg, src, xk))
    if (not (m1 is None)):
        return xa_be_leaf_iv_gm_ineq(m1, xa_be_leaf_iv_pow2(al_wrap((64 + shn))), d)
    elif (not (m2 is None)):
        return xa_be_leaf_iv_gm_ineq((xa_be_leaf_iv_p64() + m2), xa_be_leaf_iv_pow2(al_wrap((65 + shn))), d)
    else:
        return None

# Exact GM inequality for effective multiplier M and power P: `M * d >= P` and `kmax * (M * d - P) + (d - 1) * M < P`.
def xa_be_leaf_iv_gm_ineq(m, p, d):
    md = (m * d)
    return (
        al_bool((md >= p)) and
        al_bool((((xa_be_leaf_iv_fdiv(xa_be_leaf_iv_umax(), d) * (md - p)) + ((d - 1) * m)) < p))
    )

# Match `src = (l.umulh x (imm-i m))` (either operand order) for key xk, returning unsigned m or nil.
def xa_be_leaf_iv_gm_umulh(cfg, src, xk):
    i = xa_be_leaf_iv_def(cfg, src)
    as_ = (
        xa_air_inst_args(i)
        if (al_truthy(i) and al_equal(str(xa_air_inst_op(i)), "l.umulh"))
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
    as_ = (xa_air_inst_args(i) if (al_truthy(i) and al_equal(str(xa_air_inst_op(i)), "l.add")) else None)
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
        if (al_truthy(i3) and al_equal(str(xa_air_inst_op(i3)), "l.shr"))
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
        if (al_truthy(i2) and al_equal(str(xa_air_inst_op(i2)), "l.sub"))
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
        xa_be_leaf_iv_rf_map(cfg, as_, xa_be_leaf_iv_refine(op, xv, yv, True))
        if al_truthy(cmp_p)
        else {}
    )
    rf = (
        xa_be_leaf_iv_rf_map(cfg, as_, xa_be_leaf_iv_refine(op, xv, yv, None))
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

# Refinement map `key -> AV` for the variable operands of a refined compare pair (or 'bot when same-key meet is empty).
def xa_be_leaf_iv_rf_map(cfg, as_, pr):
    if al_eq(pr, sym("bot")):
        return sym("bot")
    elif (pr is None):
        return {}
    else:
        m1 = (
            map_put({}, xa_be_leaf_iv_ckey(cfg, nth(1, head(as_))), head(pr))
            if al_eq(head(head(as_)), sym("var"))
            else {}
        )
        o2 = nth(1, as_)
        if al_eq(head(o2), sym("var")):
            k2 = xa_be_leaf_iv_ckey(cfg, nth(1, o2))
            m2 = xa_be_leaf_iv_env_add(m1, k2, tail(pr))
            if al_eq(m2.get(k2), sym("bot")):
                return sym("bot")
            else:
                return m2
        else:
            return m1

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

# Refinement map in force on edge (p, slot) at the end of p (p's entry env met with the edge's own refinement).
def xa_be_leaf_iv_edge_env(st, p, slot):
    return xa_be_leaf_iv_env_merge(xa_be_leaf_iv_env(st, p), xa_be_leaf_iv_edge_rf(st, p, slot))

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

# Lockstep step `c >= 0` of an `i64` header parameter q every backedge passes as `(l.add q (imm-i c))` (either order), or nil.
def xa_be_leaf_iv_qstep(cfg, backs, j, qn, c):
    if (backs is None):
        return c
    else:
        a = nth(j, nth(2, head(backs)))
        yi = (xa_be_leaf_iv_def(cfg, nth(1, a)) if (pairp(a) and al_eq(head(a), sym("var"))) else None)
        as_ = (xa_air_inst_args(yi) if al_truthy(yi) else None)
        w = (None if (not (al_truthy(yi) and
            al_equal(str(xa_air_inst_op(yi)), "l.add") and
            al_equal(xa_be_leaf_iv_ty(cfg, nth(1, a)), "i64") and
            pairp(as_) and
            pairp(tail(as_)))) else (xa_be_leaf_iv_immw(nth(1, as_)) if (pairp(head(as_)) and al_eq(head(head(as_)), sym("var")) and al_equal(nth(1, head(as_)), qn)) else (xa_be_leaf_iv_immw(head(as_)) if (pairp(nth(1, as_)) and
            al_eq(head(nth(1, as_)), sym("var")) and
            al_equal(nth(1, nth(1, as_)), qn)) else None)))
        if (al_truthy(w) and (head(w) >= 0) and ((c is None) or al_num_eq(c, head(w)))):
            return xa_be_leaf_iv_qstep(cfg, tail(backs), j, qn, head(w))
        else:
            return None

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

# Collect rule (g) parameters `(j qname c)` of header params ps (all `i64`, not the loop word itself).
def xa_be_leaf_iv_gparams(cfg, ps, backs, j, phi_j, acc):
    if (ps is None):
        return reverse(acc)
    elif ((not al_num_eq(j, phi_j)) and al_equal(str(xa_air_v_param_type(head(ps))), "i64")):
        c = xa_be_leaf_iv_qstep(cfg, backs, j, xa_air_v_param_name(head(ps)), None)
        return xa_be_leaf_iv_gparams(cfg, tail(ps), backs, al_wrap((j + 1)), phi_j, (acc if (c is None) else cons([j, xa_air_v_param_name(head(ps)), c], acc)))
    else:
        return xa_be_leaf_iv_gparams(cfg, tail(ps), backs, al_wrap((j + 1)), phi_j, acc)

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
                xa_be_leaf_iv_gparams(cfg, ps, backs, 0, j, None)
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
def xa_be_leaf_iv_closed_g(qh, c, s, fr):
    zq = (al_bool(al_num_eq((c % 8), 0)) if al_truthy(xa_be_leaf_iv_z(qh)) else None)
    qlo = xa_be_leaf_iv_lo(qh)
    qhi = xa_be_leaf_iv_hi(qh)
    if al_truthy(nth(2, fr)):
        return cons(xa_be_leaf_iv_sv(True, qlo, qhi, zq), sym("bot"))
    else:
        tt = xa_be_leaf_iv_fdiv((nth(3, fr) - nth(4, fr)), s)
        top1 = (qhi + (c * (tt + 1)))
        if (top1 <= xa_be_leaf_iv_smax()):
            return cons(xa_be_leaf_iv_sv(True, qlo, top1, zq), xa_be_leaf_iv_sv(True, qlo, (qhi + (c * tt)), zq))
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
    gs = (xa_be_leaf_iv_gvals(st, b, ents, ps, lp, fr, lp.get("g"), None) if al_truthy(fr) else None)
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

# Rule (g) values `(j qname hdr cont)` of the lockstep parameters gl whose closed form exists.
def xa_be_leaf_iv_gvals(st, b, ents, ps, lp, fr, gl, acc):
    if (gl is None):
        return reverse(acc)
    else:
        g = head(gl)
        qh = xa_be_leaf_iv_hull(xa_be_leaf_iv_pcontribs(st, b, ents, nth(0, g), ps), sym("bot"))
        cg = (
            None
            if al_eq(qh, sym("bot"))
            else xa_be_leaf_iv_closed_g(qh, nth(2, g), head(lp.get("steps")), fr)
        )
        return xa_be_leaf_iv_gvals(st, b, ents, ps, lp, fr, tail(gl), (acc if (cg is None) else cons([nth(0, g), nth(1, g), head(cg), tail(cg)], acc)))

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
        v = (xa_be_leaf_iv_top() if (gn > 4) else (xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 0, xa_be_leaf_iv_umax(), xa_be_leaf_iv_z(v0)) if (al_eq(kind, sym("widen")) and al_truthy(sug) and (vn > 2)) else v0))
        return cons(
            map_put(map_put(map_put(st, "vals", map_put(vals, pn, v)), "grow", map_put(gm, pn, gn)), "vis", map_put(vm, pn, vn)),
            al_bool((not ((not al_eq(old, sym("bot"))) and al_truthy(xa_be_leaf_iv_eqv(v, old)))))
        )

# Store all parameter results; `(st . changed-p)`.
def xa_be_leaf_iv_put_params(st, pl, chg):
    if (pl is None):
        return cons(st, chg)
    else:
        r = xa_be_leaf_iv_put_param(st, head(pl))
        return xa_be_leaf_iv_put_params(head(r), tail(pl), (chg if al_truthy(chg) else tail(r)))

# Store instruction facts monotonically (AVs join, a b1 constant that changes becomes unknown); `(st . changed-p)`.
def xa_be_leaf_iv_put_facts(st, fs, chg):
    if (fs is None):
        return cons(st, chg)
    else:
        f = head(fs)
        if al_eq(nth(0, f), sym("bc")):
            bc = st.get("bc")
            old = (bc.get(nth(1, f)) if (nth(1, f) in bc) else sym("none"))
            v = (nth(2, f) if al_eq(old, sym("none")) else (old if al_eq(old, nth(2, f)) else None))
            return xa_be_leaf_iv_put_facts(map_put(st, "bc", map_put(bc, nth(1, f), v)), tail(fs), (chg if al_truthy(chg) else al_bool((not al_eq(old, v)))))
        else:
            vals = st.get("vals")
            old = (vals.get(nth(1, f)) if (nth(1, f) in vals) else sym("bot"))
            v = xa_be_leaf_iv_join(old, nth(2, f))
            return xa_be_leaf_iv_put_facts(map_put(st, "vals", map_put(vals, nth(1, f), v)), tail(fs), (
                chg
                if al_truthy(chg)
                else (al_eq(old, sym("bot")) or al_bool((not al_truthy(xa_be_leaf_iv_eqv(v, old)))))
            ))

# Evaluate and store instructions i..n-1 of a block under env; `(st . changed-p)`.
def xa_be_leaf_iv_put_insts(st, env, insts, i, n, chg):
    if (i >= n):
        return cons(st, chg)
    else:
        r = xa_be_leaf_iv_put_facts(st, xa_be_leaf_iv_inst_eval(st, env, xa_air_v_inst_at(insts, i)), None)
        return xa_be_leaf_iv_put_insts(head(r), env, insts, al_wrap((i + 1)), n, (chg if al_truthy(chg) else tail(r)))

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

# Visit block b: recompute its env, parameters (joins, closed forms, budget), instruction facts and counted-loop
# continuation facts. Returns `(st . blocks-to-enqueue)`.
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
        st1 = map_put(map_put(st, "reach", map_put(st.get("reach"), b, True)), "env", map_put(st.get("env"), b, env))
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
        if (al_truthy(first) or
            al_truthy(env_chg) or
            al_truthy(tail(r2)) or
            al_truthy(ef_chg) or
            al_truthy(tail(r4))):
            return cons(head(r4), xa_be_leaf_iv_dependents(head(r4), b, insts))
        else:
            return cons(head(r4), None)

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

# Blocks to revisit after block b changed: CFG successors, readers of b's parameters and definitions, dominator
# children (their env may inherit from b).
def xa_be_leaf_iv_dependents(st, b, insts):
    cfg = st.get("cfg")
    s1 = xa_be_leaf_iv_ref_tgts(xa_be_leaf_iv_succs(cfg, b), None)
    nms = xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(cfg.get("blks"), b)), None)
    s2 = xa_be_leaf_iv_readers(st, xa_be_leaf_iv_inst_names(insts, 0, xa_air_v_ninsts(insts), nms), s1)
    kids = st.get("kids")
    return xa_append_fast((kids.get(b) if (b in kids) else None), s2)

# Targets of successor refs rs.
def xa_be_leaf_iv_ref_tgts(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_iv_ref_tgts(tail(rs), cons(nth(1, head(rs)), acc))

# Destination names of instructions i..n-1 prepended onto acc.
def xa_be_leaf_iv_inst_names(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_leaf_iv_inst_names(insts, al_wrap((i + 1)), n, xa_rev_prepend(xa_be_x64_leaf_names(xa_air_inst_dsts(xa_air_v_inst_at(insts, i)), None), acc))

# Blocks reading any name congruent (same key) to a name of nms.
def xa_be_leaf_iv_readers(st, nms, acc):
    if (nms is None):
        return acc
    else:
        ku = st.get("kuses")
        k = xa_be_leaf_iv_ckey(st.get("cfg"), head(nms))
        return xa_be_leaf_iv_readers(st, tail(nms), xa_append_fast((ku.get(k) if (k in ku) else None), acc))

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
                "vals",
                {},
                "bc",
                {},
                "env",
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

