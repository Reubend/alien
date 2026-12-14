# [Alien pure view (python) | 261 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True for an integer that fits the 61-bit fixnum range (BigInt literals and floats are never fixnums).
def xct_fix_p(x) -> bool:
    return (numberp(x) and (al_bool((x >= -1152921504606846976)) and al_bool((x < 1152921504606846976))))

# Build a normalized abstract value: a fully known value is always public.
def xct_mk(s, kz: int, ko: int, hz, fx, rs, so):
    full = (al_bool(al_num_eq((kz | ko), 65535)) if al_truthy(hz) else None)
    return [
        (None if al_truthy(full) else s),
        kz,
        ko,
        hz,
        (True if al_truthy(full) else fx),
        rs,
        so,
        hz,
        None,
        None,
        None,
        None,
        None
    ]

# Secret flag of an abstract value.
def xct_s(v):
    return al_at(v, 0)

# Known-zero mask of bits 0..15.
def xct_kz(v) -> int:
    return al_at(v, 1)

# Known-one mask of bits 0..15.
def xct_ko(v) -> int:
    return al_at(v, 2)

# True when bits 16..63 are known zero.
def xct_hz(v):
    return al_at(v, 3)

# True when the value lies in the signed 61-bit fixnum range.
def xct_fx(v):
    return al_at(v, 4)

# Region set the value may point into (nil = not a pointer).
def xct_rs(v):
    return al_at(v, 5)

# Stack offset of a stack pointer (Level B), or nil.
def xct_so(v):
    return al_at(v, 6)

# True when the value is known non-negative.
def xct_nn(v):
    return al_at(v, 7)

# Object position of a pointer (exact, (lb) or nil).
def xct_po(v):
    return al_at(v, 8)

# Possible exact byte lengths of the string v points to, when v is a tagged string pointer (object position 2).
def xct_ln(v):
    if al_equal(xct_po(v), 2):
        return al_at(v, 9)
    else:
        return None

# True for an object length/capacity word: it counts elements of an allocated object, so it is below 2^57 (no
# virtual address space holds 2^57 bytes) and shifting it left by at most 3 stays a non-negative fixnum.
def xct_sm(v):
    return al_at(v, 10)

# Known signed lower bound of a non-negative fixnum scalar (Level B `xcb-sgn-refine`), or nil.
def xct_lb(v):
    return al_at(v, 11)

# Proven exclusive unsigned upper bound u > 0 (0 <=u v < u, Level B `xcb-uub-refine`), or nil.
def xct_uub(v):
    return al_at(v, 12)

# Effective exclusive unsigned upper bound u > 0 (0 <=u v < u) from slot 12 and known bits (hz + kz), or nil.
def xct_uub_of(v):
    u0 = xct_uub(v)
    kb = (al_wrap(((xct_kz(v) ^ 65535) + 1)) if al_truthy(xct_hz(v)) else None)
    if (numberp(u0) and numberp(kb)):
        if (u0 < kb):
            return u0
        else:
            return kb
    elif numberp(u0):
        return u0
    elif numberp(kb):
        return kb
    else:
        return None

# Effective lower bound of a non-negative scalar `v` (from slot 11 or exact known constant), or nil.
def xct_lb_of(v):
    if numberp(xct_lb(v)):
        return xct_lb(v)
    elif al_truthy(xct_known_p(v)):
        return xct_ko(v)
    else:
        return None

# Align an inclusive non-negative bound `m` down using trailing known-zero bits `kz` (up to 64-byte stride).
# local
def xct_align_max(m: int, kz: int) -> int:
    if al_num_eq((kz & 63), 63):
        return (m & -64)
    elif al_num_eq((kz & 31), 31):
        return (m & -32)
    elif al_num_eq((kz & 15), 15):
        return (m & -16)
    elif al_num_eq((kz & 7), 7):
        return (m & -8)
    elif al_num_eq((kz & 3), 3):
        return (m & -4)
    elif al_num_eq((kz & 1), 1):
        return (m & -2)
    else:
        return m

# Inclusive upper bound of a proven non-negative scalar `v` (from exclusive `xct-uub-of` and trailing known-zero
# alignment bits in `kz`), or nil when unbounded.
def xct_max_of(v):
    u = xct_uub_of(v)
    if ((not numberp(u)) or (u <= 0)):
        return None
    else:
        return xct_align_max(al_wrap((u - 1)), xct_kz(v))

# Copy v with length set ln.
def xct_with_ln(v, ln):
    return map_put(v, 9, ln)

# Join of two length sets: their union, or unknown (nil) when either is unknown or the union exceeds 8 lengths.
def xct_ln_join(a, b):
    if ((a is None) or (b is None)):
        return None
    else:
        u = xav_list_fold((lambda acc, k: map_put(acc, k, True)), a, map_keys(b))
        if (al_len(u) > 8):
            return None
        else:
            return u

# Copy v marked non-negative.
def xct_with_nn(v):
    return map_put(v, 7, True)

# Copy v with object position po.
def xct_with_po(v, po):
    return map_put(v, 8, po)

# The region set of an unattributed pointer.
def xct_unk_rs():
    return map_put({}, "unk", True)

# A public value with no known bits that is not a pointer.
def xct_pub():
    return xct_mk(None, 0, 0, None, None, None, None)

# Fail-closed top: a secret value that may point anywhere.
def xct_top():
    return xct_mk(True, 0, 0, None, None, xct_unk_rs(), None)

# A secret scalar with no known bits.
def xct_sec():
    return xct_mk(True, 0, 0, None, None, None, None)

# Abstract value of an integer constant (BigInt constants are public with no known bits).
def xct_const(c):
    if al_truthy(xct_fix_p(c)):
        lo = (c & 65535)
        v = xct_mk(None, (lo ^ 65535), lo, (al_bool((c >= 0)) and al_bool((c < 65536))), True, None, None)
        if (c >= 0):
            return xct_with_nn(v)
        else:
            return v
    else:
        return xct_pub()

# Copy v with a new secret flag.
def xct_with_s(v, s):
    return map_put(v, 0, (None if al_truthy(xct_known_p(v)) else s))

# Copy v with a new region set and stack offset.
def xct_with_rs(v, rs, so):
    return map_put(map_put(v, 5, rs), 6, so)

# True when every bit of v is known (v is a public constant).
def xct_known_p(v) -> bool:
    return (al_bool(al_num_eq((xct_kz(v) | xct_ko(v)), 65535)) if al_truthy(xct_hz(v)) else None)

# The low 3 bits (object tag) of v when all three are known, else -1.
def xct_low3(v) -> int:
    if al_num_eq(((xct_kz(v) | xct_ko(v)) & 7), 7):
        return (xct_ko(v) & 7)
    else:
        return -1

# True when v is statically a tagged fixnum (low 3 bits known zero), so type dispatch on it is public.
def xct_fixnum_p(v) -> bool:
    return al_bool(al_num_eq(xct_low3(v), 0))

# Number of consecutive known low bits of v (0..16).
def xct_tknown(v: Any, i: int) -> int:
    if (i >= 16):
        return 16
    elif al_num_eq((((xct_kz(v) | xct_ko(v)) >> (i & 63)) & 1), 0):
        return i
    else:
        return xct_tknown(v, al_wrap((i + 1)))

# Mask with the low n bits set (0 <= n <= 16).
def xct_lomask(n: int) -> int:
    return al_wrap((al_wrap((1 << (n & 63))) - 1))

# Union of two region sets where nil means not a pointer.
def xct_rs_union(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    else:
        return xav_map_union(a, b)

# Add the unattributed region to a region set.
def xct_rs_add_unk(rs):
    return map_put(({} if (rs is None) else rs), "unk", True)

# Region set of v once its bytes round-trip through memory or a partial rewrite: its own regions, plus the
# unattributed region for a stack address (the frame offset is lost).
def xct_mem_rs(v):
    if (xct_so(v) is None):
        return xct_rs(v)
    else:
        return xct_rs_add_unk(xct_rs(v))

# Region set rs of the words a memory access at byte offset off overlaps, as the accessed bytes carry it: an
# unaligned access mixes the bytes of a pointer with its neighbour's, so any pointer there becomes unattributed.
def xct_span_rs(rs, off: int):
    if ((rs is None) or al_num_eq((off & 7), 0)):
        return rs
    else:
        return xct_rs_add_unk(rs)

# Join of two region sets at a control-flow merge: a pointer joined with a non-pointer becomes unattributed.
def xct_rs_join(a, b):
    if ((a is None) and (b is None)):
        return None
    elif ((a is None) or (b is None)):
        return map_put(xct_rs_union(a, b), "unk", True)
    else:
        return xav_map_union(a, b)

# Monotonic finite-height upper-bound join for `slot 12` (`uub`): preserves exact `u` when both sides agree or one
# side is a known constant `< u`, otherwise jumps up through a 9-level power-of-two ladder to guarantee O(1) fixpoint.
# local
def xct_uub_ladder(u: int):
    if (u <= 16):
        return 16
    elif (u <= 32):
        return 32
    elif (u <= 64):
        return 64
    elif (u <= 128):
        return 128
    elif (u <= 256):
        return 256
    elif (u <= 512):
        return 512
    elif (u <= 1024):
        return 1024
    elif (u <= 4096):
        return 4096
    else:
        return None

# Join two optional exclusive unsigned upper bounds (`a`/`b` abstract values, `ua`/`ub` effective `xct-uub-of`).
# Keeps slot 12 nil when neither side carries an explicit bound (known bits already capture `0|k`), adopts an explicit
# bound `sb`/`sa` verbatim when it covers the other side's known-bit bound, and ladders distinct explicit bounds.
# local
def xct_uub_join(a, b, ua, ub):
    sa = xct_uub(a)
    sb = xct_uub(b)
    if ((not numberp(ua)) or (not numberp(ub))):
        return None
    elif ((sa is None) and (sb is None)):
        return None
    elif (numberp(sa) and ((sb is None) or (sb <= sa)) and (ub <= sa)):
        return sa
    elif ((sa is None) and numberp(sb) and (ua <= sb)):
        return sb
    elif (numberp(sa) and numberp(sb) and al_num_eq(sa, sb)):
        return sa
    elif al_num_eq(ua, ub):
        return ua
    elif (al_truthy(xct_known_p(a)) and (xct_ko(a) < ub)):
        return ub
    elif (al_truthy(xct_known_p(b)) and (xct_ko(b) < ua)):
        return ua
    else:
        return xct_uub_ladder((ua if (ua > ub) else ub))

# Least upper bound of two abstract values (nil is bottom = not yet reached).
# Joining a heap pointer with the exact tagged nil sentinel (word 7, modeled as "const" at Level A) keeps
# its region set plus "const" rather than widening to "unk".
def xct_join(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    elif al_truthy(xct_same_p(a, b)):
        return a
    else:
        so_a = xct_so(a)
        so_b = xct_so(b)
        so_eq = (
            al_bool((not (so_a is None))) and
            (al_bool((not (so_b is None))) and al_bool(al_num_eq(so_a, so_b)))
        )
        ra = (
            map_put({}, "const", True)
            if (al_truthy(xct_exact_nil_p(a)) and (not (xct_rs(b) is None)))
            else xct_rs(a)
        )
        rb = (
            map_put({}, "const", True)
            if (al_truthy(xct_exact_nil_p(b)) and (not (xct_rs(a) is None)))
            else xct_rs(b)
        )
        rs = xct_rs_join(ra, rb)
        rs2 = (
            xct_rs_add_unk(rs)
            if ((not al_truthy(so_eq)) and ((not (so_a is None)) or (not (so_b is None))))
            else rs
        )
        r = xct_mk(al_or(xct_s(a), lambda: xct_s(b)), (xct_kz(a) & xct_kz(b)), (xct_ko(a) & xct_ko(b)), (xct_hz(b) if al_truthy(xct_hz(a)) else None), (xct_fx(b) if al_truthy(xct_fx(a)) else None), rs2, (so_a if al_truthy(so_eq) else None))
        la = xct_lb_of(a)
        lb = xct_lb_of(b)
        ua = xct_uub_of(a)
        ub = xct_uub_of(b)
        return map_put(map_put(map_put(xct_with_ln(xct_with_po((xct_with_nn(r) if (al_truthy(xct_nn(a)) and al_truthy(xct_nn(b))) else r), xct_po_join(xct_po(a), xct_po(b))), xct_ln_join(xct_ln(a), xct_ln(b))), 10, (xct_sm(b) if al_truthy(xct_sm(a)) else None)), 11, (
            (la if (la < lb) else lb)
            if (numberp(la) and
                numberp(lb) and
                (numberp(xct_lb(a)) or numberp(xct_lb(b)) or (not al_num_eq(la, lb))))
            else None
        )), 12, xct_uub_join(a, b, ua, ub))

# Lower bound of an object position (nil when unknown).
def xct_po_lb(p):
    if (p is None):
        return None
    elif pairp(p):
        return head(p)
    else:
        return p

# Upper bound of an object position (exact integer or `(lo . hi)` finite interval; nil when unbounded/unknown).
def xct_po_ub(p):
    if numberp(p):
        return p
    elif (pairp(p) and numberp(tail(p))):
        return tail(p)
    else:
        return None

# Join of two object positions: equal exact or interval positions stay unchanged, otherwise the smaller lower bound.
def xct_po_join(a, b):
    if ((a is None) or (b is None)):
        return None
    elif al_equal(a, b):
        return a
    else:
        return [(xct_po_lb(a) if (xct_po_lb(a) < xct_po_lb(b)) else xct_po_lb(b))]

# Add two fixnums, returning nil if either operand or the sum leaves [-2^58, 2^58] so object positions stay below 2^63.
def xct_po_sum(a: int, b: int):
    lim = 288230376151711744
    if ((a < al_wrap((0 - lim))) or (a > lim) or (b < al_wrap((0 - lim))) or (b > lim)):
        return None
    else:
        s = al_wrap((a + b))
        if ((s < al_wrap((0 - lim))) or (s > lim)):
            return None
        else:
            return s

# Shift an object position by a constant (preserving exact integers and `(lo . hi)` intervals).
def xct_po_add(p, k: int):
    if (p is None):
        return None
    else:
        s = xct_po_sum(xct_po_lb(p), k)
        u = xct_po_ub(p)
        if (s is None):
            return None
        elif (not pairp(p)):
            return s
        elif numberp(u):
            su = xct_po_sum(u, k)
            if (su is None):
                return [s]
            else:
                return cons(s, su)
        else:
            return [s]

# Position of a + b (or a - b): pointer plus a known constant shifts it; a pointer with a known upper bound plus a
# bounded non-negative scalar keeps an exact `(lo . hi)` interval; an exact pointer plus an unbounded nn scalar
# keeps a lower bound `(lo)` (chaining a second unbounded nn offset fails closed against 2^64 wrap).
def xct_po_addsub(a, b, sub_p: bool):
    pa = xct_po(a)
    pb = xct_po(b)
    if ((not (pa is None)) and (pb is None) and al_truthy(xct_known_p(b))):
        return xct_po_add(pa, (al_wrap((0 - xct_ko(b))) if al_truthy(sub_p) else xct_ko(b)))
    elif ((not (pa is None)) and
        (pb is None) and
        (not al_truthy(sub_p)) and
        al_truthy(xct_nn(b)) and
        (xct_rs(b) is None)):
        ua = xct_po_ub(pa)
        mb = xct_max_of(b)
        lbb = xct_lb_of(b)
        if (numberp(ua) and numberp(mb) and (mb <= 67108864)):
            lo0 = (xct_po_sum(xct_po_lb(pa), lbb) if (numberp(lbb) and (lbb >= 0)) else xct_po_lb(pa))
            lo = (xct_po_lb(pa) if (lo0 is None) else lo0)
            hi = xct_po_sum(ua, mb)
            if (hi is None):
                return [lo]
            else:
                return cons(lo, hi)
        elif numberp(pa):
            return [pa]
        else:
            return None
    elif ((not al_truthy(sub_p)) and (not (pb is None)) and (pa is None) and al_truthy(xct_known_p(a))):
        return xct_po_add(pb, xct_ko(a))
    elif ((not al_truthy(sub_p)) and
        (not (pb is None)) and
        (pa is None) and
        al_truthy(xct_nn(a)) and
        (xct_rs(a) is None)):
        ub = xct_po_ub(pb)
        ma = xct_max_of(a)
        lba = xct_lb_of(a)
        if (numberp(ub) and numberp(ma) and (ma <= 67108864)):
            lo0 = (xct_po_sum(xct_po_lb(pb), lba) if (numberp(lba) and (lba >= 0)) else xct_po_lb(pb))
            lo = (xct_po_lb(pb) if (lo0 is None) else lo0)
            hi = xct_po_sum(ub, ma)
            if (hi is None):
                return [lo]
            else:
                return cons(lo, hi)
        elif numberp(pb):
            return [pb]
        else:
            return None
    else:
        return None

# Canonical string of a region set.
def xct_rs_ser(rs) -> str:
    if (rs is None):
        return "-"
    else:
        return str(map_keys(rs))

# Canonical string of an abstract value, used for change detection and call-context keys.
def xct_ser(v) -> str:
    if (v is None):
        return "_"
    else:
        return (("S" if al_truthy(xct_s(v)) else "P") + str(xct_kz(v)) + "/" + str(xct_ko(v)) + ("h" if al_truthy(xct_hz(v)) else "") + ("f" if al_truthy(xct_fx(v)) else "") + xct_rs_ser(xct_rs(v)) + ("" if (xct_so(v) is None) else ("@" + str(xct_so(v)))) + ("n" if al_truthy(xct_nn(v)) else "") + ("" if (xct_po(v) is None) else ("p" + str(xct_po(v)))) + ("" if (xct_ln(v) is None) else ("l" + str(map_keys(xct_ln(v))))) + ("q" if al_truthy(xct_sm(v)) else "") + ("" if (xct_lb(v) is None) else ("b" + str(xct_lb(v)))) + ("" if (xct_uub(v) is None) else ("u" + str(xct_uub(v)))))

# True when two abstract values are identical.
def xct_same_p(a, b) -> bool:
    return al_equal(xct_ser(a), xct_ser(b))

# Bitwise and: a bit is known zero when either side is, known one when both are. Masking with a value known to be
# a non-negative fixnum m gives a result in [0, m], and for any non-negative scalar `a` with `0 <= a < u`,
# `(a & b) <= a < u` preserves the exclusive upper bound `u` (and symmetrically for `b`).
def xct_and(a, b):
    hz = al_or(xct_hz(a), lambda: xct_hz(b))
    nfx = al_or(
        (xct_fx(a) if al_truthy(xct_nn(a)) else None),
        lambda: (xct_fx(b) if al_truthy(xct_nn(b)) else None)
    )
    r = xct_mk(al_or(xct_s(a), lambda: xct_s(b)), (xct_kz(a) | xct_kz(b)), (xct_ko(a) & xct_ko(b)), hz, (
        hz
        if al_truthy(hz)
        else (nfx if al_truthy(nfx) else (xct_fx(b) if al_truthy(xct_fx(a)) else None))
    ), xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)), None)
    r1 = (xct_with_nn(r) if (al_truthy(xct_nn(a)) or al_truthy(xct_nn(b))) else r)
    ua = (
        xct_uub(a)
        if (al_truthy(xct_nn(a)) and al_truthy(xct_scalar_p(a)) and al_truthy(xct_scalar_p(b)))
        else None
    )
    ub = (
        xct_uub(b)
        if (al_truthy(xct_nn(b)) and al_truthy(xct_scalar_p(a)) and al_truthy(xct_scalar_p(b)))
        else None
    )
    u = ((ua if (ua < ub) else ub) if (numberp(ua) and numberp(ub)) else (ua if numberp(ua) else (ub if numberp(ub) else None)))
    if (numberp(u) and (not al_truthy(xct_known_p(r1)))):
        return map_put(r1, 12, u)
    else:
        return r1

# Bitwise or.
def xct_or(a, b):
    return xct_mk(al_or(xct_s(a), lambda: xct_s(b)), (xct_kz(a) & xct_kz(b)), (xct_ko(a) | xct_ko(b)), (xct_hz(b) if al_truthy(xct_hz(a)) else None), (xct_fx(b) if al_truthy(xct_fx(a)) else None), xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)), None)

# Bitwise xor.
def xct_xor(a, b):
    kz = ((xct_kz(a) & xct_kz(b)) | (xct_ko(a) & xct_ko(b)))
    ko = ((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b)))
    return xct_mk(al_or(xct_s(a), lambda: xct_s(b)), kz, ko, (xct_hz(b) if al_truthy(xct_hz(a)) else None), (xct_fx(b) if al_truthy(xct_fx(a)) else None), xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)), None)

# True when v carries no pointer provenance (neither heap/global/TCB region set nor stack offset).
def xct_scalar_p(v) -> bool:
    return (al_bool((xct_rs(v) is None)) and al_bool((xct_so(v) is None)))

# Addition or subtraction: low bits stay known up to the first unknown bit of either operand. For pure non-pointer
# 64-bit scalars, adding two [0, 2^16) values stays in [0, 2^17 - 2] (nn and fx, not hz), and adding two non-negative
# fixnums [0, 2^60) stays in [0, 2^61 - 2] < 2^63 (nn only, fx cleared so sums cannot chain toward 2^63).
def xct_addsub(a, b, sub_p: bool):
    n = (xct_tknown(a, 0) if (xct_tknown(a, 0) < xct_tknown(b, 0)) else xct_tknown(b, 0))
    m = xct_lomask(n)
    r = ((al_wrap((xct_ko(a) - xct_ko(b))) if al_truthy(sub_p) else al_wrap((xct_ko(a) + xct_ko(b)))) & m)
    so = ((xcb_fx_sub(xct_so(a), xct_ko(b)) if al_truthy(sub_p) else xcb_fx_add(xct_so(a), xct_ko(b))) if ((not (xct_so(a) is None)) and al_truthy(xct_known_p(b))) else (xcb_fx_add(xct_so(b), xct_ko(a)) if ((not al_truthy(sub_p)) and (not (xct_so(b) is None)) and al_truthy(xct_known_p(a))) else None))
    rs = xct_rs_union(xct_rs(a), xct_rs(b))
    rs2 = (
        xct_rs_add_unk(rs)
        if ((so is None) and ((not (xct_so(a) is None)) or (not (xct_so(b) is None))))
        else rs
    )
    pure = (
        ((xct_scalar_p(b) if al_truthy(xct_scalar_p(a)) else None) if (so is None) else None)
        if (rs2 is None)
        else None
    )
    s = al_or(xct_s(a), lambda: xct_s(b))
    kz = ((r ^ m) & m)
    return xct_lb_sub(a, b, sub_p, xct_with_po((xct_with_rs(xct_const(((xct_ko(a) - xct_ko(b)) if al_truthy(sub_p) else (xct_ko(a) + xct_ko(b)))), rs2, so) if (al_truthy(xct_known_p(a)) and al_truthy(xct_known_p(b))) else (a if (al_truthy(xct_known_p(b)) and
        al_num_eq(xct_ko(b), 0) and
        (not al_truthy(xct_s(b))) and
        al_truthy(xct_scalar_p(b))) else (b if ((not al_truthy(sub_p)) and
        al_truthy(xct_known_p(a)) and
        al_num_eq(xct_ko(a), 0) and
        (not al_truthy(xct_s(a))) and
        al_truthy(xct_scalar_p(a))) else (xct_with_nn(xct_mk(s, kz, r, None, True, None, None)) if ((not al_truthy(sub_p)) and al_truthy(pure) and al_truthy(xct_hz(a)) and al_truthy(xct_hz(b))) else (xct_with_nn(xct_mk(s, kz, r, None, None, None, None)) if ((not al_truthy(sub_p)) and
        al_truthy(pure) and
        al_truthy(xct_nn(a)) and
        al_truthy(xct_fx(a)) and
        al_truthy(xct_nn(b)) and
        al_truthy(xct_fx(b))) else xct_mk(s, kz, r, None, None, rs2, so)))))), xct_po_addsub(a, b, sub_p)))

# Propagate lower bound (`lb`, slot 11) and exclusive unsigned upper bound (`uub`, slot 12) for pure scalar
# `a - k` (when `lb(a) >= k >= 0`) and `a + b` (when both `a` and `b` are non-negative with bounded `xct-max-of`).
def xct_lb_sub(a, b, sub_p: bool, r):
    pure = (xct_scalar_p(b) if al_truthy(xct_scalar_p(a)) else None)
    la = xct_lb_of(a)
    r1 = ((
        lambda k:
            (
                lambda r0:
                    (
                        lambda ma:
                            (
                                map_put(r0, 12, al_wrap((al_wrap((ma - k)) + 1)))
                                if (numberp(ma) and (ma <= 67108864) and (ma >= k))
                                else r0
                            )
                    )(xct_max_of(a))
            )(map_put(xct_with_nn(map_put(r, 4, True)), 11, al_wrap((la - k))))
    )(xct_ko(b)) if (al_truthy(sub_p) and al_truthy(xct_nfx_k_p(a, b)) and numberp(la) and (la >= xct_ko(b))) else (map_put(r, 11, la) if ((not al_truthy(sub_p)) and
        al_truthy(xct_nfx_k_p(a, b)) and
        numberp(la) and
        (la >= 0) and
        (xct_ko(b) >= 0) and
        (not al_truthy(xct_known_p(r)))) else r))
    if ((not al_truthy(sub_p)) and
        al_truthy(pure) and
        al_truthy(xct_nn(a)) and
        al_truthy(xct_nn(b)) and
        (not al_truthy(xct_known_p(r1)))):
        ma = xct_max_of(a)
        mb = xct_max_of(b)
        if (numberp(ma) and numberp(mb) and (ma <= 67108864) and (mb <= 67108864)):
            sm = al_wrap((ma + mb))
            r2 = map_put(xct_with_nn(r1), 4, True)
            r3 = (map_put(r2, 3, True) if (sm < 65536) else r2)
            if ((numberp(xct_uub(a)) or numberp(xct_uub(b))) and (sm <= 4096)):
                ea = (xct_align_max(al_wrap((xct_uub(a) - 1)), xct_kz(a)) if numberp(xct_uub(a)) else ma)
                eb = (xct_align_max(al_wrap((xct_uub(b) - 1)), xct_kz(b)) if numberp(xct_uub(b)) else mb)
                es = al_wrap((ea + eb))
                if (es <= 4096):
                    return map_put(r3, 12, al_wrap((es + 1)))
                else:
                    return r3
            else:
                return r3
        else:
            return r1
    else:
        return r1

# True when a is a non-negative fixnum scalar and b a known constant in [0, 2^16): a + b < 2^61 stays non-negative.
def xct_nfx_k_p(a, b) -> bool:
    return (
        (
            (
                (
                    (
                        (al_bool((xct_rs(b) is None)) and al_bool((xct_so(b) is None)))
                        if al_truthy(xct_known_p(b))
                        else None
                    )
                    if (xct_so(a) is None)
                    else None
                )
                if (xct_rs(a) is None)
                else None
            )
            if al_truthy(xct_fx(a))
            else None
        )
        if al_truthy(xct_nn(a))
        else None
    )

# Multiplication: trailing known-zero bits add up.
def xct_mul(a, b):
    za = xct_tz(a, 0)
    zb = xct_tz(b, 0)
    z = (16 if (al_wrap((za + zb)) > 16) else al_wrap((za + zb)))
    rs = xct_rs_union(xct_mem_rs(a), xct_mem_rs(b))
    if (al_truthy(xct_known_p(a)) and al_truthy(xct_known_p(b))):
        return xct_with_rs(xct_const((xct_ko(a) * xct_ko(b))), rs, None)
    else:
        return xct_mk(al_or(xct_s(a), lambda: xct_s(b)), xct_lomask(z), 0, None, None, rs, None)

# Number of consecutive known-zero low bits of v (0..16).
def xct_tz(v: Any, i: int) -> int:
    if (i >= 16):
        return 16
    elif al_num_eq(((xct_kz(v) >> (i & 63)) & 1), 0):
        return i
    else:
        return xct_tz(v, al_wrap((i + 1)))

# Shift a scalar by constant k, preserving non-negativity when the sign bit is proved zero.
# Keep the 16-bit bound only when the source bits that would leave the low 16 are also known zero.
def xct_shl_k(a, k: int):
    if (k <= 0):
        return a
    elif (al_truthy(xct_known_p(a)) and (k < 32) and (xct_rs(a) is None) and (xct_so(a) is None)):
        return xct_const(al_wrap((xct_ko(a) << (k & 63))))
    elif (k >= 16):
        return xct_mk(xct_s(a), 65535, 0, None, None, xct_mem_rs(a), None)
    else:
        hz_nn = (
            (al_bool((xct_rs(a) is None)) and al_bool((xct_so(a) is None)))
            if al_truthy(xct_hz(a))
            else None
        )
        hz = (
            al_bool(al_num_eq((xct_kz(a) >> (al_wrap((16 - k)) & 63)), xct_lomask(k)))
            if al_truthy(hz_nn)
            else None
        )
        fx_nn = (
            (
                (
                    (al_bool((xct_rs(a) is None)) and al_bool((xct_so(a) is None)))
                    if al_truthy(xct_fx(a))
                    else None
                )
                if al_truthy(xct_nn(a))
                else None
            )
            if (k <= 3)
            else None
        )
        r = xct_mk(xct_s(a), ((al_wrap((xct_kz(a) << (k & 63))) | xct_lomask(k)) & 65535), (al_wrap((xct_ko(a) << (k & 63))) & 65535), hz, (hz_nn if al_truthy(hz_nn) else (xct_sm(a) if al_truthy(fx_nn) else None)), xct_mem_rs(a), None)
        ua = (
            (xct_uub(a) if numberp(xct_uub(a)) else xct_uub_of(a))
            if (al_truthy(xct_nn(a)) and (xct_rs(a) is None) and (xct_so(a) is None))
            else None
        )
        nu = (
            al_wrap((ua << (k & 63)))
            if (numberp(ua) and (ua > 0) and (ua <= 67108864) and (al_wrap((ua << (k & 63))) <= 67108864))
            else None
        )
        r1 = (xct_with_nn(r) if (al_truthy(hz_nn) or al_truthy(fx_nn) or numberp(nu)) else r)
        if numberp(nu):
            return map_put(r1, 12, nu)
        else:
            return r1

# Arithmetic (arith-p) or logical right shift by the constant k; either shift keeps a non-negative value
# non-negative (the sign bit shifted in by sar is 0) and tightens any proven `uub`.
def xct_shr_k(a, k: int, arith_p: bool):
    fx = al_or(
        (al_bool((k >= 3)) if al_truthy(arith_p) else None),
        lambda: (True if (k >= 4) else al_or(xct_hz(a), lambda: (xct_fx(a) if al_truthy(arith_p) else None)))
    )
    rs = xct_mem_rs(a)
    ua = (
        xct_uub_of(a)
        if (al_truthy(xct_nn(a)) and (xct_rs(a) is None) and (xct_so(a) is None))
        else None
    )
    nu = (
        al_wrap(((al_wrap((ua - 1)) >> (k & 63)) + 1))
        if (numberp(ua) and (ua > 0) and (k < 16))
        else None
    )
    r = (a if (k <= 0) else (xct_with_rs(xct_const(0), rs, None) if ((k >= 16) and al_truthy(xct_hz(a))) else (xct_mk(xct_s(a), 0, 0, None, fx, rs, None) if (k >= 16) else (xct_mk(xct_s(a), ((xct_kz(a) >> (k & 63)) | (65535 ^ (65535 >> (k & 63)))), (xct_ko(a) >> (k & 63)), True, True, rs, None) if al_truthy(xct_hz(a)) else (xct_mk(xct_s(a), (xct_kz(a) >> (k & 63)), (xct_ko(a) >> (k & 63)), None, fx, rs, None) if (not al_truthy(xct_nn(a))) else xct_with_nn(xct_mk(xct_s(a), (xct_kz(a) >> (k & 63)), (xct_ko(a) >> (k & 63)), None, fx, rs, None)))))))
    if ((k > 0) and numberp(nu)):
        return map_put(r, 12, nu)
    else:
        return r

# Bitwise not.
def xct_not(a):
    return xct_mk(xct_s(a), xct_ko(a), xct_kz(a), None, xct_fx(a), xct_mem_rs(a), None)

# A data-dependent scalar result of the given operands with no known bits.
def xct_data(avs: list[Any]):
    rs = xav_list_fold((lambda acc, v: xct_rs_union(acc, xct_mem_rs(v))), None, avs)
    return xct_mk(xav_list_any_p((lambda v: al_bool((not (xct_s(v) is None)))), avs), 0, 0, None, None, rs, None)

# Zero-extension from a width in bits (8, 16 or 32; 1 for booleans).
def xct_zext(a, w: int):
    rs = xct_mem_rs(a)
    if (w <= 1):
        return xct_mk(xct_s(a), (xct_kz(a) | 65534), (xct_ko(a) & 1), True, True, rs, None)
    elif (w <= 8):
        return xct_mk(xct_s(a), (xct_kz(a) | 65280), (xct_ko(a) & 255), True, True, rs, None)
    elif (w <= 16):
        return xct_mk(xct_s(a), xct_kz(a), xct_ko(a), True, True, rs, None)
    elif (w <= 32):
        return xct_with_nn(xct_mk(xct_s(a), xct_kz(a), xct_ko(a), None, True, rs, None))
    else:
        return a

# Width in bits of an AIR scalar type name (64 when unknown).
def xct_ty_width(ty) -> int:
    if al_equal(ty, "b1"):
        return 1
    elif (al_equal(ty, "i8") or al_equal(ty, "u8")):
        return 8
    elif (al_equal(ty, "i16") or al_equal(ty, "u16")):
        return 16
    elif (al_equal(ty, "i32") or al_equal(ty, "u32") or al_equal(ty, "f32")):
        return 32
    else:
        return 64

# Decide a comparison: 1 = always true, 0 = always false, -1 = data dependent. same-p means both operands are the
# same dynamic value. Fully known operands are small non-negative integers, so signed and unsigned orders agree.
def xct_cmp_decide(op: str, a, b, same_p: bool) -> int:
    eqk = (1 if al_truthy(same_p) else ((1 if al_num_eq(xct_ko(a), xct_ko(b)) else 0) if (al_truthy(xct_known_p(a)) and al_truthy(xct_known_p(b))) else (0 if (not al_num_eq(((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b))), 0)) else -1)))
    lt = (0 if al_truthy(same_p) else ((1 if (xct_ko(a) < xct_ko(b)) else 0) if (al_truthy(xct_known_p(a)) and al_truthy(xct_known_p(b))) else -1))
    if al_equal(op, "eq"):
        return eqk
    elif al_equal(op, "ne"):
        if (eqk < 0):
            return -1
        else:
            return al_wrap((1 - eqk))
    elif (lt < 0):
        return -1
    elif (al_equal(op, "lt") or al_equal(op, "ult")):
        return lt
    elif (al_equal(op, "ge") or al_equal(op, "uge")):
        return al_wrap((1 - lt))
    elif (al_equal(op, "le") or al_equal(op, "ule")):
        if (al_num_eq(lt, 1) or al_num_eq(eqk, 1)):
            return 1
        else:
            return 0
    elif (al_equal(op, "gt") or al_equal(op, "ugt")):
        if (al_num_eq(lt, 1) or al_num_eq(eqk, 1)):
            return 0
        else:
            return 1
    else:
        return -1

# Boolean (b1) result of a comparison with decision d over operands a and b.
def xct_bool_av(d: int, a, b):
    if al_num_eq(d, 1):
        return xct_const(1)
    elif al_num_eq(d, 0):
        return xct_const(0)
    else:
        return xct_mk(al_or(xct_s(a), lambda: xct_s(b)), 65534, 0, True, True, None, None)

# Decide a b1 branch condition: 1 / 0 when the low bit is known, -1 otherwise.
def xct_b1_decide(c) -> int:
    if al_num_eq((xct_ko(c) & 1), 1):
        return 1
    elif al_num_eq((xct_kz(c) & 1), 1):
        return 0
    else:
        return -1

# Record a violation when the context is in its checking pass (deduplicated, insertion ordered).
def xct_viol(c: XaiCfgMap, msg: str) -> XaiCfgMap:
    if (not al_truthy(c.get("check"))):
        return c
    elif (msg in c.get("vseen")):
        return c
    else:
        return map_put(map_put(c, "vseen", map_put(c.get("vseen"), msg, True)), "viol", cons(msg, c.get("viol")))

# Region record for id: unattributed and unknown regions are fully secret; immutable constants default public,
# and absent mutable globals ("g:*") default public only while no unattributed secret store ("unkst") occurred.
# The thread control block ("tcb") always reads as fully secret: its record joins only stores through TCB pointers,
# while secrets stored at exact offsets live in the "gs" map, and a read through a TCB pointer at an offset a runtime
# helper picks may leave the 128 KiB block (exact TCB loads read "gs" instead, xcb-tc-load-w).
def xct_rg_get(c: XaiCfgMap, id: str):
    r = c.get("store").get(id)
    if al_equal(id, "tcb"):
        return [True, True, None, "obj"]
    elif (not (r is None)):
        return r
    elif al_equal(id, "const"):
        return [None, None, True, "obj"]
    elif al_equal(id, "cstr"):
        return [None, None, True, "str"]
    elif (al_truthy(xav_str_starts_with_p(id, "g:")) and
        (al_truthy(xct_const_cell_p(al_sub(id, 2, al_len(id)))) or (not al_truthy(c.get("unkst"))))):
        return [None, None, True, "obj"]
    else:
        return [True, True, None, "obj"]

# Weakly join a region record into the store, flagging a store change.
def xct_rg_put(c: XaiCfgMap, id: str, ms, cs, cfx, kind: str) -> XaiCfgMap:
    if al_equal(id, "unk"):
        return c
    else:
        old = c.get("store").get(id)
        nr = (
            [ms, cs, cfx, kind]
            if (old is None)
            else [
                (ms if al_truthy(ms) else al_at(old, 0)),
                (cs if al_truthy(cs) else al_at(old, 1)),
                (al_at(old, 2) if al_truthy(cfx) else None),
                (kind if al_equal(kind, al_at(old, 3)) else "obj")
            ]
        )
        if ((not (old is None)) and al_equal(old, nr)):
            return c
        else:
            return map_put(map_put(c, "store", map_put(c.get("store"), id, nr)), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))

# True for region kinds whose header and length words are laid out separately from the content.
def xct_meta_kind_p(kind) -> bool:
    return (al_equal(kind, "str") or (al_equal(kind, "i64vec") or al_equal(kind, "sbuf")))

# End of the header/length words of a region kind (strbufs also keep their capacity in the header).
def xct_meta_end(kind: str) -> int:
    if al_equal(kind, "sbuf"):
        return 24
    else:
        return 16

# Classify an access at object-relative offset objrel (an exact offset, (lb) for an indexed access known to lie at
# or above lb, or nil when unknown) into 0 meta, 1 content or 2 both.
def xct_cls(kind: str, objrel) -> int:
    if (not al_truthy(xct_meta_kind_p(kind))):
        return 2
    elif (objrel is None):
        return 2
    elif pairp(objrel):
        if (head(objrel) >= xct_meta_end(kind)):
            return 1
        else:
            return 2
    elif (objrel < 0):
        return 2
    elif (objrel < xct_meta_end(kind)):
        return 0
    else:
        return 1

# Object-relative offset of [base + disp (+ idx*scale)] from the base's object position: exact, (lb) when adding
# one proven non-negative index to an exact base position (never chaining onto a lower-bounded base), or nil.
def xct_objrel(base, disp, idx_p: bool, idx_nn: bool):
    p = xct_po(base)
    if ((p is None) or (not al_truthy(xct_fix_p(disp)))):
        return None
    elif (al_truthy(idx_p) and (not al_truthy(idx_nn))):
        return None
    elif al_truthy(idx_p):
        if numberp(p):
            s = xct_po_sum(p, disp)
            if (s is None):
                return None
            else:
                return [s]
        else:
            return None
    else:
        return xct_po_add(p, disp)

# Widen an exact object-relative offset of a w-byte access that straddles a header/content boundary (16 for
# strings and i64 vectors, 24 for strbufs) to the lower bound (lb), so it touches both header and content.
def xct_orel_w(objrel, w: int):
    if (not numberp(objrel)):
        return objrel
    elif (objrel < 0):
        return None
    elif (((objrel < 16) and (al_wrap((objrel + w)) > 16)) or
        ((objrel < 24) and (al_wrap((objrel + w)) > 24))):
        return [objrel]
    else:
        return objrel

# True when an aligned 8-byte load at [base + objrel] reads a real header/length word of every region in base.
def xct_meta_load_p(c: XaiCfgMap, base, objrel, w: int) -> bool:
    return (
        (
            (
                (
                    (
                        xav_list_all_p(
                            (lambda id: (
                                lambda k:
                                    (al_bool((objrel < xct_meta_end(k))) if al_truthy(xct_meta_kind_p(k)) else None)
                            )(al_at(xct_rg_get(c, id), 3))),
                            map_keys(xct_rs(base))
                        )
                        if (not (xct_rs(base) is None))
                        else None
                    )
                    if al_num_eq((objrel & 7), 0)
                    else None
                )
                if (objrel >= 0)
                else None
            )
            if numberp(objrel)
            else None
        )
        if al_num_eq(w, 8)
        else None
    )

# Tag an untainted aligned metadata word load as non-negative, and as a fixnum length/capacity word when objrel >= 8.
def xct_meta_av(v, objrel):
    if al_truthy(xct_s(v)):
        return v
    else:
        return xct_with_nn((map_put(map_put(v, 4, True), 10, True) if (numberp(objrel) and (objrel >= 8)) else v))

# Region ids of a base value; a non-pointer base is unattributed.
def xct_base_ids(base) -> XaiStrList:
    if (xct_rs(base) is None):
        return ["unk"]
    else:
        return map_keys(xct_rs(base))

# Read through base: returns (values s fx). Unattributed regions read as secret. A region-wide read of an inline
# bump object ("hp@...") also reads the shared "hp" region, which absorbs stores made through the heap pointer.
def xct_rg_read_loop(c: XaiCfgMap, ids: XaiStrList, objrel, s, fx):
    if (ids is None):
        return (s, fx)
    else:
        r = xct_rg_get(c, head(ids))
        k = xct_cls(al_at(r, 3), objrel)
        ids_2 = (
            cons(head(ids), cons("hp", tail(ids)))
            if al_truthy(xav_str_starts_with_p(head(ids), "hp@"))
            else ids
        )
        if al_num_eq(k, 0):
            return xct_rg_read_loop(c, tail(ids_2), objrel, (s if al_truthy(s) else al_at(r, 0)), fx)
        elif al_num_eq(k, 1):
            return xct_rg_read_loop(c, tail(ids_2), objrel, (s if al_truthy(s) else al_at(r, 1)), (al_at(r, 2) if al_truthy(fx) else None))
        else:
            return xct_rg_read_loop(c, tail(ids_2), objrel, (s if al_truthy(s) else al_or(al_at(r, 0), lambda: al_at(r, 1))), (al_at(r, 2) if al_truthy(fx) else None))

# Read the length word (object offset 8) through regions ids: (values s fx), exact from the field slots when every
# region tracks it (an inline-allocated string or vector keeps its public length there), else the region-wide bits.
def xct_rg_read_meta(c: XaiCfgMap, ids: XaiStrList):
    return xct_rg_read_word(c, ids, 8, 8)

# Read the header word (object offset 0) through regions ids: (values s fx).
def xct_rg_read_hdr(c: XaiCfgMap, ids: XaiStrList):
    return xct_rg_read_word(c, ids, 0, 8)

# True when any metadata word (header at 0, length at 8, and for sbufs capacity at 16) of regions ids is secret.
def xct_rg_meta_sec_p(c: XaiCfgMap, ids: XaiStrList, sbuf_p: bool) -> bool:
    hs, _hf = xct_rg_read_hdr(c, ids)
    ms, _mf = xct_rg_read_meta(c, ids)
    if (al_truthy(hs) or al_truthy(ms)):
        return True
    elif al_truthy(sbuf_p):
        cs, _cf = xct_rg_read_word(c, ids, 16, 8)
        return cs
    else:
        return None

# Taint and range flag of a w-byte read at objrel through regions ids: (values s fx), per region from its exact field
# slot when it tracks one there, else from its region-wide bits.
def xct_rg_read_word(c: XaiCfgMap, ids: XaiStrList, objrel, w: int):
    r = xav_list_fold(
        (lambda acc, id: (
            lambda fv:
                (
                    lambda s, fx:
                        cons(al_or(head(acc), lambda: s), (fx if al_truthy(tail(acc)) else None))
                )(*((xct_rg_read_loop(c, [id], objrel, None, True) if (fv is None) else (xct_s(fv), xct_fx(fv)))))
        )(xct_fld_load(c, [id], objrel, w))),
        cons(None, True),
        ids
    )
    return (head(r), tail(r))

# Join a stored value's taint into every region of ids (weak update), splitting metadata from content, and drop the
# field-sensitive slots of each written region (the store is not an exact aligned word write).
def xct_rg_write_loop(c: XaiCfgMap, ids: XaiStrList, objrel, s, fx) -> XaiCfgMap:
    return xct_rg_join_loop(xav_list_fold((lambda acc, id: xct_fld_kill(acc, id)), c, ids), ids, objrel, s, fx)

# True when a heap store at object-relative offset objrel is not provably at offset >= 8 (so it may overwrite [obj-8] or [obj+0]).
def xct_hdr_touch_p(objrel) -> bool:
    return al_bool((not ((numberp(objrel) and (objrel >= 8)) or (pairp(objrel) and (head(objrel) >= 8)))))

# Mark region id as having had a store that may touch bytes < 8 (refcount or header word), flagging a store change.
def xct_mark_dhdr(c: XaiCfgMap, id: str) -> XaiCfgMap:
    dm = c.get("dhdr")
    if ((not (dm is None)) and (id in dm)):
        return c
    else:
        return map_put(map_put(c, "dhdr", map_put(({} if (dm is None) else dm), id, True)), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))

# Region-wide weak join of a store into every region of ids (field slots untouched). A store into an inline-bump
# object ("hp@...") also joins into the shared "hp" region, so reads through the heap pointer itself stay sound;
# a store through the heap pointer itself ("hp") may reach any bump object, so it kills and joins into every one.
def xct_rg_join_loop(c: XaiCfgMap, ids: XaiStrList, objrel, s, fx) -> XaiCfgMap:
    if (ids is None):
        return c
    else:
        id = head(ids)
        r = xct_rg_get(c, id)
        k = xct_cls(al_at(r, 3), objrel)
        c1 = (xct_rg_put(c, "hp", s, s, fx, "obj") if al_truthy(xav_str_starts_with_p(id, "hp@")) else (xct_hp_join_all(c, s, fx) if al_equal(id, "hp") else c))
        c2 = ((
            lambda cu0:
                (
                    lambda cu:
                        (
                            map_put(map_put(cu, "unkst", True), "sver", al_wrap((al_map_get_or(cu, "sver", 0) + 1)))
                            if (al_truthy(s) and (not al_truthy(cu.get("unkst"))))
                            else cu
                        )
                )((
                        cu0
                        if al_truthy(cu0.get("unkdhdr"))
                        else map_put(map_put(cu0, "unkdhdr", True), "sver", al_wrap((al_map_get_or(cu0, "sver", 0) + 1)))
                    ))
        )(xct_rg_write_all(c1, map_keys(c1.get("store")), s, fx)) if al_equal(id, "unk") else (xct_rg_put(c1, id, s, None, True, al_at(r, 3)) if al_num_eq(k, 0) else (xct_rg_put(c1, id, None, s, fx, al_at(r, 3)) if al_num_eq(k, 1) else xct_rg_put(c1, id, s, s, fx, al_at(r, 3)))))
        c3 = (
            xct_mark_dhdr(c2, id)
            if ((not al_equal(id, "unk")) and al_truthy(xct_hdr_touch_p(objrel)))
            else c2
        )
        return xct_rg_join_loop(c3, tail(ids), objrel, s, fx)

# Join a store through the heap pointer into every inline bump object region, dropping their field slots.
def xct_hp_join_all(c: XaiCfgMap, s, fx) -> XaiCfgMap:
    return xav_list_fold(
        (lambda acc, id: (
            xct_rg_put(xct_fld_kill(acc, id), id, s, s, fx, "obj")
            if al_truthy(xav_str_starts_with_p(id, "hp@"))
            else acc
        )),
        c,
        map_keys(c.get("store"))
    )

# A store through an unattributed pointer may alias every region: join into all of them and drop all field slots.
def xct_rg_write_all(c: XaiCfgMap, ids: XaiStrList, s, fx) -> XaiCfgMap:
    if (ids is None):
        return c
    else:
        r = xct_rg_get(c, head(ids))
        return xct_rg_write_all(xct_rg_put(xct_fld_kill(c, head(ids)), head(ids), s, s, fx, al_at(r, 3)), tail(ids), s, fx)

# True for an exact, non-negative, 8-byte aligned word access (the only shape a field slot tracks).
def xct_fld_word_p(objrel, w: int) -> bool:
    return (
        numberp(objrel) and
        (al_bool(al_num_eq(w, 8)) and (al_bool((objrel >= 0)) and al_bool(al_num_eq((objrel & 7), 0))))
    )

# Start tracking the field slots of region id with initial slots m (no-op when already tracked or killed).
def xct_fld_init(c: XaiCfgMap, id: str, m: XctAmap) -> XaiCfgMap:
    if (id in c.get("fld")):
        return c
    else:
        return map_put(c, "fld", map_put(c.get("fld"), id, m))

# True when region id has live field slots.
def xct_fld_live_p(c: XaiCfgMap, id: str) -> bool:
    m = c.get("fld").get(id)
    return (al_bool((not (m is None))) and al_bool((not stringp(m))))

# Stop tracking region id's slots (its loads fall back to the region-wide bits), flagging a store change.
def xct_fld_kill(c: XaiCfgMap, id: str) -> XaiCfgMap:
    if al_truthy(xct_fld_live_p(c, id)):
        return map_put(map_put(c, "fld", map_put(c.get("fld"), id, "x")), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))
    else:
        return c

# Weakly join v into slot off of region id, flagging a store change. A stack pointer (whose frame offset is only
# meaningful in the storing function) is not tracked: the region falls back to its region-wide bits.
def xct_fld_put(c: XaiCfgMap, id: str, off: int, v) -> XaiCfgMap:
    if (not al_truthy(xct_fld_live_p(c, id))):
        return c
    elif (not (xct_so(v) is None)):
        return xct_fld_kill(c, id)
    else:
        m = c.get("fld").get(id)
        old = m.get(off)
        nv = xct_join(old, v)
        if ((not (old is None)) and al_truthy(xct_same_p(old, nv))):
            return c
        else:
            return map_put(map_put(c, "fld", map_put(c.get("fld"), id, map_put(m, off, nv))), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))

# Heap store of v (taint s, range flag fx) through regions ids: an exact aligned word store updates the field slots
# of every tracked region and joins the region-wide bits; any other store (or one through an unattributed pointer)
# drops the slots of every region it may reach.
def xct_heap_store(c: XaiCfgMap, ids: XaiStrList, objrel, w: int, v, s, fx) -> XaiCfgMap:
    if (al_truthy(xct_fld_word_p(objrel, w)) and
        (not al_truthy(xav_list_any_p((lambda id: al_equal(id, "unk")), ids)))):
        return xav_list_fold(
            (lambda acc, id: xct_fld_put(acc, id, objrel, v)),
            xct_rg_join_loop(c, ids, objrel, s, fx),
            ids
        )
    else:
        return xct_rg_write_loop(c, ids, objrel, s, fx)

# Exact value of an aligned word load at objrel through regions ids: the join of their slots when every region is
# tracked and holds that slot, else nil (the caller uses the region-wide bits).
def xct_fld_load(c: XaiCfgMap, ids: XaiStrList, objrel, w: int):
    if (al_truthy(xct_fld_word_p(objrel, w)) and
        al_truthy(xav_list_all_p(
            (lambda id: (al_bool((objrel in c.get("fld").get(id))) if al_truthy(xct_fld_live_p(c, id)) else None)),
            ids
        ))):
        return xav_list_fold((lambda acc, id: xct_join(acc, c.get("fld").get(id).get(objrel))), None, ids)
    else:
        return None

# True when a store of v to the exact thread-context byte offset off is a GC-scanned value slot write that carries
# no secret type information: off is one of the four x86-64 multi-value roots gs:[232..264) or an aligned word of the
# extra-argument area [512..8704), and v is statically a tagged fixnum word (low 3 bits known zero; the region set of
# a raw address it may carry travels with it through the "gs" map).
# The root scanner's type dispatch on such a word is public, as for a secret fixnum in a GC frame slot or an
# xct-need-fixnum heap store; every other secret TC store stays a sink, and the slot keeps v's taint for reloads.
def xct_tc_fix_slot_p(off: int, v) -> bool:
    return (xct_fixnum_p(v) if al_truthy(xct_tc_val_slot_p(off)) else None)

# True for the exact GC-scanned value-slot words of xct-tc-fix-slot-p (multi-value roots and extra arguments).
def xct_tc_val_slot_p(off: int) -> bool:
    return (
        al_bool(al_num_eq((off & 7), 0)) and
        (
            (al_bool((off >= 232)) and al_bool((off < 264))) or
            (al_bool((off >= 512)) and al_bool((off < 8704)))
        )
    )

# True when the w bytes at thread-context offset off lie inside the 128 KiB block (docs/ACR.md): the memory around it
# belongs to other mappings (another thread's block in the ACR pool), which no compiled code reaches through it.
def xct_tc_in_block_p(off: int, w: int) -> bool:
    return (al_bool((off >= 0)) and al_bool((al_wrap((off + w)) <= 131072)))

# Initial content of thread-context word off, which the runtime owns: public (it predates the analyzed code, whose
# secret TCB stores are sinks or set "unkst", which xca-tc-region-join adds), but possibly a pointer: a GC heap
# address or a stale value in the plain-data words (xav-tc-clean-p, mv-roots and the extra-argument area included),
# and in every other word also a frame or TCB address (the catch chain, the stack limits, the arena and FFI frames).
# A pointer derived from it is unattributed, so it reads and writes nothing as another region's data, and outside
# the plain-data words it may also reach the TCB (xca-tc-p).
def xct_tc_init_av(off: int):
    return xct_mk(None, 0, 0, None, None, (xct_unk_rs() if al_truthy(xav_tc_clean_p(off, 8)) else map_put(xct_unk_rs(), "tcb", True)), None)

# Abstract load of thread-context word off from the "gs" map: (values c av). The map joins every analyzed store,
# wherever it ran, and the word may still hold its initial content (xct-tc-init-av) where none reached it first, so
# the result joins that content too. A value slot no analyzed code has written (and the entry function did not
# receive) reads as a public tagged fixnum so a caller's later store does not join stale unknown bits into it while
# the rounds converge, and records a violation: in the final round the map holds every store of the converged
# analysis, so such a read is a genuinely unwritten slot (fail closed).
def xct_tc_load(c: XaiCfgMap, off: int, where: str):
    v = c.get("gs").get(off)
    if (not (v is None)):
        return (c, xct_join(v, xct_tc_init_av(off)))
    elif al_truthy(xct_tc_val_slot_p(off)):
        return (xct_viol(c, (where + ": read of thread-context value slot " + str(off) + " that no analyzed code writes (fail closed)")), xct_mk(None, 7, 0, None, True, None, None))
    else:
        return (c, xct_tc_init_av(off))

# Taint and region-set union of the "gs" slots in slots: (values c s rs). Each slot reads through xct-tc-load (an
# unwritten value slot fails closed) and contributes its region set as its bytes carry it (xct-mem-rs).
def xct_tc_load_span_loop(c: XaiCfgMap, slots: list[Any], where: str, s, rs):
    if (slots is None):
        return (c, s, rs)
    else:
        c1, v = xct_tc_load(c, head(slots), where)
        return xct_tc_load_span_loop(c1, tail(slots), where, (s if al_truthy(s) else al_bool((not (xct_s(v) is None)))), xct_rs_union(rs, xct_mem_rs(v)))

# Width- and alignment-aware TCB load over every 8-byte aligned slot overlapping [off, off + w): (values c av). It
# joins the taint of every overlapped slot and strips exact bit-level facts (overlapping writes to adjacent aligned
# slots cannot be laundered, and no flow-insensitive "gs" word is ever read verbatim), but keeps their region sets
# (xct-span-rs): a 16-byte or unaligned reload of a public pointer to secret data still reaches it.
def xct_tc_load_span(c: XaiCfgMap, off: int, w: int, where: str):
    c1, s, rs = xct_tc_load_span_loop(c, xcb_span(off, w), where, None, None)
    return (c1, xct_mk(s, 0, 0, None, al_bool((w <= 4)), xct_span_rs(rs, off), None))

# True for a rip-relative / literal-pool value cell of an immutable constant: a quoted literal (xq_*), an
# interned symbol (xsym_*), a BigInt literal (xbig_*) or the runtime's frozen empty-string root (rt_val_empty_str).
# The value it holds points into constant data, which no code writes (the Level B counterpart of a Level A h.const).
def xct_const_cell_p(lbl) -> bool:
    return (
        al_or(
            xav_str_starts_with_p(lbl, "xq_"),
            lambda: al_or(
                xav_str_starts_with_p(lbl, "xsym_"),
                lambda: al_or(xav_str_starts_with_p(lbl, "xbig_"), lambda: al_equal(lbl, "rt_val_empty_str"))
            )
        )
        if stringp(lbl)
        else None
    )

# Abstract value loaded from the value cell lbl: the cell's own taint, and for an immutable constant cell a
# pointer into the public "const" region, a tagged string of length 0 for the empty-string root (any other cell
# may hold a pointer anywhere: unattributed).
def xct_cell_load_av(c: XaiCfgMap, lbl):
    s, fx = xct_rg_read_loop(c, [("g:" + str(lbl))], None, None, True)
    if ((s is None) and al_truthy(xct_const_cell_p(lbl))):
        if al_equal(lbl, "rt_val_empty_str"):
            return xct_with_ln(xct_ptr_av("cstr", "str"), map_put({}, 0, True))
        else:
            return xct_ptr_av("const", "obj")
    else:
        return xct_mk(s, 0, 0, None, fx, xct_unk_rs(), None)

# True when the value or anything it may point to is secret (fail closed for unattributed pointers).
def xct_reach_secret_p(c: XaiCfgMap, v) -> bool:
    if (v is None):
        return None
    elif al_truthy(xct_s(v)):
        return True
    elif (xct_rs(v) is None):
        return None
    else:
        return xav_list_any_p(
            (lambda id: (
                lambda r:
                    (al_bool((not (al_at(r, 0) is None))) or al_bool((not (al_at(r, 1) is None))))
            )(xct_rg_get(c, id))),
            map_keys(xct_rs(v))
        )

# Abstract tag value for a pointer to a region kind (string tag 2, i64-vec tag 5), unknown otherwise.
def xct_kind_tag(kind: str) -> int:
    if al_equal(kind, "str"):
        return 2
    elif (al_equal(kind, "i64vec") or al_equal(kind, "sbuf")):
        return 5
    else:
        return -1

# Public pointer to region id with the tag implied by kind.
def xct_ptr_av(id: str, kind: str):
    tg = xct_kind_tag(kind)
    if (tg < 0):
        return xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, id, True), None), (None if al_equal(kind, "obj") else 0))
    else:
        return xct_with_po(xct_mk(None, (tg ^ 7), tg, None, None, map_put({}, id, True), None), tg)

# The pinned heap pointer (x86-64 r12, AArch64 x27): a public pointer into the "hp" region, which holds every object
# allocated inline by bumping it (its content taint is the join of all their stores; object positions are unknown).
# Object position 0 marks it fresh: no live copy of its current value exists (see xct-hp-fresh-p).
def xct_hp_av():
    return xct_ptr_av("hp", "obj")

# The pinned heap pointer at a function entry: fresh (no copy of its value is live yet).
def xct_hp_entry_av():
    return xct_with_po(xct_hp_av(), 0)

# Register the "hp" region as initially public (an unknown region would read as fully secret).
def xct_hp_init(c: XaiCfgMap) -> XaiCfgMap:
    return xct_rg_put(c, "hp", None, None, True, "obj")

# True when v is exactly the public pinned heap pointer (region set {"hp"}).
def xct_hp_reg_p(v) -> bool:
    return (
        al_bool((not al_truthy(xct_s(v)))) and
        (
            al_bool((not (xct_rs(v) is None))) and
            (al_bool(("hp" in xct_rs(v))) and al_bool(al_num_eq(al_len(map_keys(xct_rs(v))), 1)))
        )
    )

# True when v is the fresh pinned heap pointer: a copy of it starts a new object that no other pointer reaches.
def xct_hp_fresh_p(v) -> bool:
    return (al_equal(xct_po(v), 0) if al_truthy(xct_hp_reg_p(v)) else None)

# Copy of the pinned heap pointer at instruction idx (the start of an inline bump allocation): (values c av), a public
# pointer at object position 0 into the fresh field-tracked region "hp@<fn>@<idx>", whose stores also join into
# "hp". The object is reached only through this copy until it is tagged, as compiled bump sequences guarantee; callers
# take it only from a fresh heap pointer (xcb-hp-copy), so two copies of one value never become two objects.
def xct_hp_copy(c: XaiCfgMap, idx: int):
    site = ("hp@" + c.get("fn") + "@" + str(idx))
    return (xct_fld_init(xct_rg_put(c, site, None, None, True, "obj"), site, {}), xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, site, True), None), 0))

# Public tagged fixnum result with taint s (low 3 bits known zero).
def xct_fixnum_av(s):
    return xct_mk(s, 7, 0, None, None, None, None)

# Explicit M4b x86-64 JIT compatibility trap aliases (`rt_err_i64_r0..15` -> `rt_err_not_num`,
# `src/xa_comp_mod_m4b.aln:671-678`), audited by exact name with zero prefix wildcards.
# local
def xct_rt_err_r_alias_p(name: str) -> bool:
    return (
        (
            (
                (
                    al_equal(name, "rt_err_i64_r0") or
                    (
                        al_equal(name, "rt_err_i64_r1") or
                        (
                            al_equal(name, "rt_err_i64_r2") or
                            (
                                al_equal(name, "rt_err_i64_r3") or
                                (
                                    al_equal(name, "rt_err_i64_r4") or
                                    (
                                        al_equal(name, "rt_err_i64_r5") or
                                        (
                                            al_equal(name, "rt_err_i64_r6") or
                                            (
                                                al_equal(name, "rt_err_i64_r7") or
                                                (
                                                    al_equal(name, "rt_err_i64_r8") or
                                                    (
                                                        al_equal(name, "rt_err_i64_r9") or
                                                        (
                                                            al_equal(name, "rt_err_i64_r10") or
                                                            (
                                                                al_equal(name, "rt_err_i64_r11") or
                                                                (
                                                                    al_equal(name, "rt_err_i64_r12") or
                                                                    (
                                                                        al_equal(name, "rt_err_i64_r13") or
                                                                        (al_equal(name, "rt_err_i64_r14") or al_equal(name, "rt_err_i64_r15"))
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
                if al_truthy(string_eq_at(name, 0, "rt_err_i64_r"))
                else None
            )
            if (al_len(name) <= 14)
            else None
        )
        if (al_len(name) >= 13)
        else None
    )

# Explicit audited `rt_err_*` noreturn trap definitions across core/Wave-1 runtimes (`src/xa_air_rt_{core,w1_data,w1_num_big,w1_sys_gc}.aln`)
# and M4b `rt_err_i64_r0..15` aliases; explicitly excludes returning helper `rt_err_i64_msg` and rejects unknown names.
# local
def xct_rt_err_abort_p(name: str) -> bool:
    return (
        (
            (
                True
                if al_equal(name, "rt_err_pair")
                else (
                    True
                    if al_equal(name, "rt_err_pair_val")
                    else (
                        True
                        if al_equal(name, "rt_err_not_num")
                        else (
                            True
                            if al_equal(name, "rt_err_not_num_val")
                            else (
                                True
                                if al_equal(name, "rt_err_not_str")
                                else (
                                    True
                                    if al_equal(name, "rt_err_not_str_val")
                                    else (
                                        True
                                        if al_equal(name, "rt_err_not_vec")
                                        else (
                                            True
                                            if al_equal(name, "rt_err_str_big")
                                            else (
                                                True
                                                if al_equal(name, "rt_err_str_big_val")
                                                else (
                                                    True
                                                    if al_equal(name, "rt_err_arity")
                                                    else (
                                                        True
                                                        if al_equal(name, "rt_err_arity_clo")
                                                        else (
                                                            True
                                                            if al_equal(name, "rt_err_notfn")
                                                            else (
                                                                True
                                                                if al_equal(name, "rt_err_user")
                                                                else (
                                                                    True
                                                                    if al_equal(name, "rt_err_type")
                                                                    else (
                                                                        True
                                                                        if al_equal(name, "rt_err_type_val")
                                                                        else (
                                                                            True
                                                                            if al_equal(name, "rt_err_i64raw_ovf")
                                                                            else (
                                                                                True
                                                                                if al_equal(name, "rt_err_i64_val")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(name, "rt_err_catch_depth")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(name, "rt_err_expects")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(name, "rt_err_len_type")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(name, "rt_err_not_map")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(name, "rt_err_not_slice")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(name, "rt_err_depth")
                                                                                                        else (
                                                                                                            True
                                                                                                            if al_equal(name, "rt_err_i32_rng")
                                                                                                            else (
                                                                                                                True
                                                                                                                if al_equal(name, "rt_err_u8_rng")
                                                                                                                else (
                                                                                                                    True
                                                                                                                    if al_equal(name, "rt_err_vsz")
                                                                                                                    else (
                                                                                                                        True
                                                                                                                        if al_equal(name, "rt_err_not_f64")
                                                                                                                        else (
                                                                                                                            True
                                                                                                                            if al_equal(name, "rt_err_not_i64v")
                                                                                                                            else (
                                                                                                                                True
                                                                                                                                if al_equal(name, "rt_err_not_f64v")
                                                                                                                                else (
                                                                                                                                    True
                                                                                                                                    if al_equal(name, "rt_err_not_f32v")
                                                                                                                                    else (
                                                                                                                                        True
                                                                                                                                        if al_equal(name, "rt_err_not_i32v")
                                                                                                                                        else (
                                                                                                                                            True
                                                                                                                                            if al_equal(name, "rt_err_not_u8v")
                                                                                                                                            else (
                                                                                                                                                True
                                                                                                                                                if al_equal(name, "rt_err_f32add_len")
                                                                                                                                                else (
                                                                                                                                                    True
                                                                                                                                                    if al_equal(name, "rt_err_i32add_len")
                                                                                                                                                    else (
                                                                                                                                                        True
                                                                                                                                                        if al_equal(name, "rt_err_nul")
                                                                                                                                                        else (
                                                                                                                                                            True
                                                                                                                                                            if al_equal(name, "rt_err_io")
                                                                                                                                                            else (
                                                                                                                                                                True
                                                                                                                                                                if al_equal(name, "rt_err_f64_int")
                                                                                                                                                                else (True if al_equal(name, "rt_err_arena_depth") else xct_rt_err_r_alias_p(name))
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
            if al_truthy(string_eq_at(name, 0, "rt_err_"))
            else None
        )
        if (al_len(name) >= 9)
        else None
    )

# Explicit audited noreturn runtime abort traps and aliases across supported runtimes (zero prefix wildcards;
# excludes returning helpers such as `rt_err_i64_msg` and fails closed on unknown or non-trap names).
def xct_rt_abort_p(name: str) -> bool:
    return (
        (
            (
                True
                if al_equal(name, "rt_prim_oob")
                else (
                    True
                    if al_equal(name, "rt_prim_oob_val")
                    else (
                        True
                        if al_equal(name, "rt_div_zero")
                        else (
                            True
                            if al_equal(name, "rt_b_error")
                            else (
                                True
                                if al_equal(name, "rt_sb_stack_err")
                                else (
                                    True
                                    if al_equal(name, "rt_sb_cap_err")
                                    else (
                                        True
                                        if al_equal(name, "rt_sandbox_fuel_err")
                                        else (
                                            True
                                            if al_equal(name, "rt_sandbox_stack_err")
                                            else (
                                                True
                                                if al_equal(name, "rt_sandbox_mem_err")
                                                else (
                                                    True
                                                    if al_equal(name, "rt_gc_oom")
                                                    else (
                                                        True
                                                        if al_equal(name, "rt_fatal_str")
                                                        else (
                                                            True
                                                            if al_equal(name, "rt_fatal_str_plain")
                                                            else (
                                                                True
                                                                if al_equal(name, "rt_bad_ret")
                                                                else (True if al_equal(name, "rt_bytes_notstr") else xct_rt_err_abort_p(name))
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
            if al_truthy(string_eq_at(name, 0, "rt_"))
            else None
        )
        if (al_len(name) >= 9)
        else None
    )

# Summary class of a runtime helper, or nil when it has no audited constant-time summary.
def xct_rt_kind(name: str):
    if (al_equal(name, "rt_b_len") or
        al_equal(name, "rt_b_length") or
        al_equal(name, "rt_b_string_length") or
        al_equal(name, "rt_b_vec_len") or
        al_equal(name, "rt_b_i64_vec_len")):
        return "len"
    elif (al_equal(name, "rt_b_at") or al_equal(name, "rt_b_i64_vec_ref")):
        return "at"
    elif (al_equal(name, "rt_b_bytes_u32_at") or
        al_equal(name, "rt_b_bytes_u16_at") or
        al_equal(name, "rt_b_bytes_u56_at") or
        al_equal(name, "rt_b_bytes_u16be_at") or
        al_equal(name, "rt_b_bytes_u32be_at") or
        al_equal(name, "rt_b_char_code_at")):
        return "bytes"
    elif (al_equal(name, "rt_b_put") or
        al_equal(name, "rt_fbip_i64_vec_set") or
        al_equal(name, "rt_b_i64_vec_set")):
        return "vset"
    elif al_equal(name, "rt_b_i64_vec_make"):
        return "vmake"
    elif al_equal(name, "rt_b_i64_vec_from_list"):
        return "vlist"
    elif (al_equal(name, "rt_b_i64_vec_ntt") or al_equal(name, "rt_fbip_i64_vec_ntt")):
        return "vntt"
    elif (al_equal(name, "rt_b_i64_vec_pqmul") or al_equal(name, "rt_fbip_i64_vec_pqmul")):
        return "vpqmul"
    elif (al_equal(name, "rt_b_i64_vec_ecc") or al_equal(name, "rt_fbip_i64_vec_ecc")):
        return "vecc"
    elif (al_equal(name, "rt_b_bytes_keccak_f1600") or
        al_equal(name, "rt_b_bytes_keccak_absorb") or
        al_equal(name, "rt_b_bytes_keccak_sponge") or
        al_equal(name, "rt_b_bytes_sha512") or
        al_equal(name, "rt_b_bytes_sha384") or
        al_equal(name, "rt_b_bytes_sha1") or
        al_equal(name, "rt_b_bytes_hmac_sha256_init") or
        al_equal(name, "rt_b_sha256") or
        al_equal(name, "rt_b_bytes_sha256_midstate") or
        al_equal(name, "rt_b_bytes_keccak_f1600_4x") or
        al_equal(name, "rt_b_bytes_keccak_xof4x")):
        return "keccak"
    elif (al_equal(name, "rt_b_hmac_sha256") or
        al_equal(name, "rt_b_bytes_hmac_sha1") or
        al_equal(name, "rt_b_bytes_hmac_sha256_mac")):
        return "hmac"
    elif al_equal(name, "rt_b_bytes_sha256_from_midstate"):
        return "sha256-mid"
    elif (al_equal(name, "rt_b_bytes_blake2b") or al_equal(name, "rt_b_bytes_blake2b_param")):
        return "blake2b"
    elif (al_equal(name, "rt_b_bytes_aes128_ecb_block") or
        al_equal(name, "rt_b_bytes_aes256_ecb_block") or
        al_equal(name, "rt_b_bytes_aes128_ecb_decrypt_block") or
        al_equal(name, "rt_b_bytes_aes256_ecb_decrypt_block")):
        return "aead-ecb"
    elif al_equal(name, "rt_b_bytes_aes128_cbc_mac"):
        return "aead-cbcmac"
    elif al_equal(name, "rt_b_bytes_aes128_ctr32be"):
        return "aead-ctr"
    elif (al_equal(name, "rt_b_bytes_aes128_gcm_seal") or
        al_equal(name, "rt_b_bytes_aes256_gcm_seal") or
        al_equal(name, "rt_b_bytes_aes128_gcm_seal_iv") or
        al_equal(name, "rt_b_bytes_aes256_gcm_seal_iv") or
        al_equal(name, "rt_b_bytes_chacha20_poly1305_seal") or
        al_equal(name, "rt_b_bytes_aes256_gcm_siv_seal")):
        return "aead-seal"
    elif (al_equal(name, "rt_b_bytes_aes128_gcm_open") or
        al_equal(name, "rt_b_bytes_aes256_gcm_open") or
        al_equal(name, "rt_b_bytes_aes128_gcm_open_iv") or
        al_equal(name, "rt_b_bytes_aes256_gcm_open_iv") or
        al_equal(name, "rt_b_bytes_chacha20_poly1305_open") or
        al_equal(name, "rt_b_bytes_aes256_gcm_siv_open")):
        return "aead-open"
    elif (al_equal(name, "rt_b_secret_slot_aead_seal_into") or
        al_equal(name, "rt_fbip_secret_slot_aead_seal_into")):
        return "sslot-seal-into"
    elif (al_equal(name, "rt_b_secret_slot_aead_open_into") or
        al_equal(name, "rt_fbip_secret_slot_aead_open_into")):
        return "sslot-open-into"
    elif (al_equal(name, "rt_b_secret_slot_quic_1rtt_seal_into") or
        al_equal(name, "rt_fbip_secret_slot_quic_1rtt_seal_into")):
        return "sslot-quic-seal"
    elif (al_equal(name, "rt_b_secret_slot_quic_1rtt_open_into") or
        al_equal(name, "rt_fbip_secret_slot_quic_1rtt_open_into")):
        return "sslot-quic-open"
    elif al_equal(name, "rt_b_secret_slot_tls13_seal"):
        return "sslot-tls13-seal"
    elif al_equal(name, "rt_b_secret_slot_tls13_open"):
        return "sslot-tls13-open"
    elif (al_equal(name, "rt_b_i32_vec_argon2_fill_block") or
        al_equal(name, "rt_fbip_i32_vec_argon2_fill_block")):
        return "argon2-fill"
    elif al_equal(name, "rt_b_bytes_modexp_ct"):
        return "modexp"
    elif al_equal(name, "rt_b_strbuf_new"):
        return "sbnew"
    elif al_equal(name, "rt_alloc"):
        return "alloc"
    elif (al_equal(name, "rt_fbip_strbuf_push_u56") or
        al_equal(name, "rt_fbip_strbuf_push_u32") or
        al_equal(name, "rt_fbip_strbuf_push_u16") or
        al_equal(name, "rt_fbip_strbuf_push_byte")):
        return "sbpush"
    elif (al_equal(name, "rt_b_strbuf_push_str") or al_equal(name, "rt_fbip_strbuf_push_str")):
        return "sbpush-str"
    elif (al_equal(name, "rt_b_strbuf_push_slice") or al_equal(name, "rt_fbip_strbuf_push_slice")):
        return "sbpush-slice"
    elif (al_equal(name, "rt_b_strbuf_to_str") or al_equal(name, "rt_fbip_strbuf_to_str")):
        return "sbstr"
    elif (al_equal(name, "rt_str_append2") or al_equal(name, "rt_b_substring")):
        return "strcopy"
    elif al_equal(name, "rt_b_bytes_patch_u32"):
        return "patch32"
    elif (al_equal(name, "rt_w1d_vec_writable") or
        al_equal(name, "rt_w1d_strbuf_writable") or
        al_equal(name, "rt_w1d_in_nursery") or
        al_equal(name, "rt_w1d_hash_seed")):
        return "meta0"
    elif al_equal(name, "rt_b_fxmulhi"):
        return "mulhi"
    elif al_equal(name, "rt_val_to_raw_i64"):
        return "unbox"
    elif al_equal(name, "rt_i64_to_val"):
        return "box"
    elif al_equal(name, "rt_aead_hw_probe"):
        return "hw-probe"
    elif (al_equal(name, "rt_aead_aes128_gcm_hw") or al_equal(name, "rt_aead_aes256_gcm_hw")):
        return "zc-gcm-hw"
    elif (al_equal(name, "rt_aead_chacha20_avx2") or al_equal(name, "rt_aead_chacha20_avx512")):
        return "zc-cc-hw"
    elif al_equal(name, "rt_sha256_blocks_shani"):
        return "zc-shani"
    elif (al_equal(name, "rt_ffi_zc_sha256") or al_equal(name, "rt_ffi_zc_hmac_sha256")):
        return "zc-ffi-hash"
    elif (al_equal(name, "rt_ffi_zc_aes128_gcm_seal") or
        al_equal(name, "rt_ffi_zc_aes128_gcm_open") or
        al_equal(name, "rt_ffi_zc_aes256_gcm_seal") or
        al_equal(name, "rt_ffi_zc_aes256_gcm_open") or
        al_equal(name, "rt_ffi_zc_chacha20_poly1305_seal") or
        al_equal(name, "rt_ffi_zc_chacha20_poly1305_open")):
        return "zc-ffi-aead"
    elif al_truthy(xct_rt_abort_p(name)):
        return "abort"
    else:
        return None

# Argument n of a helper call (public when absent).
def xct_arg(args: list[Any], n: int):
    v = nth(n, args)
    if (v is None):
        return xct_pub()
    else:
        return v

# Require a public argument for a helper, recording a violation otherwise.
def xct_need_pub(c: XaiCfgMap, v, what: str, where: str) -> XaiCfgMap:
    if al_truthy(xct_s(v)):
        return xct_viol(c, (where + ": secret " + what))
    else:
        return c

# Require that a value stored by a helper has a public type tag (a secret non-fixnum would be boxed or dispatched).
def xct_need_fixnum(c: XaiCfgMap, v, name: str, where: str) -> XaiCfgMap:
    if (al_truthy(xct_s(v)) and (not al_truthy(xct_fixnum_p(v)))):
        return xct_viol(c, (where + ": secret value of unproven type passed to " + name + " (secret-dependent dispatch or boxing)"))
    else:
        return c

# True when every region v may point into has a proven O(1) raw-buffer layout (str, i64vec or sbuf).
def xct_base_meta_p(c: XaiCfgMap, v) -> bool:
    return (
        xav_list_all_p((lambda id: xct_meta_kind_p(al_at(xct_rg_get(c, id), 3))), map_keys(xct_rs(v)))
        if (not (xct_rs(v) is None))
        else None
    )

# True when every region v may point into is proven to be an i64-vec.
def xct_base_i64vec_p(c: XaiCfgMap, v) -> bool:
    return (
        xav_list_all_p((lambda id: al_equal(al_at(xct_rg_get(c, id), 3), "i64vec")), map_keys(xct_rs(v)))
        if (not (xct_rs(v) is None))
        else None
    )

# Apply the CT summary of a reading helper class (len, at, bytes) to args. The O(1) len/at summaries apply only
# when every base region is proven str, i64vec or sbuf; otherwise polymorphic helpers may walk a list or dispatch
# on object headers, so any reachable secret fails closed. Runtime readers branch on header/length words (and
# compute negative-index addresses from length), so bytes/at require public header and length metadata, and len
# helpers that dispatch on the header word require a public header word.
def xct_rt_read(c: XaiCfgMap, kind: str, name: str, args: list[Any], where: str):
    v = xct_arg(args, 0)
    i = xct_arg(args, 1)
    c1 = xct_need_pub(c, v, ("object pointer passed to " + name), where)
    c2 = (c1 if al_equal(kind, "len") else xct_need_pub(c1, i, ("index passed to " + name), where))
    ids = xct_base_ids(v)
    if ((al_equal(kind, "len") or al_equal(kind, "at")) and (not al_truthy(xct_base_meta_p(c2, v)))):
        if al_truthy(xct_reach_secret_p(c2, v)):
            return (xct_viol(c2, (where + ": " + name + " on unproven container kind reaching secret data (may walk a list or dispatch on secret header, fail closed)")), xct_top())
        else:
            return (c2, (
                xct_with_nn(xct_mk(None, 7, 0, None, None, None, None))
                if al_equal(kind, "len")
                else xct_mk(None, 0, 0, None, None, xct_unk_rs(), None)
            ))
    else:
        s, fx = (
    xct_rg_read_meta(c2, ids)
    if al_equal(kind, "len")
    else xct_rg_read_loop(c2, ids, None, None, True)
)
        if al_equal(kind, "len"):
            hdr_disp = (
                al_bool((not al_equal(name, "rt_b_string_length"))) and
                al_bool((not ((al_equal(name, "rt_b_len") or al_equal(name, "rt_b_length")) and al_num_eq(xct_low3(v), 2))))
            )
            hs, _hf = (xct_rg_read_hdr(c2, ids) if al_truthy(hdr_disp) else (None, True))
            c3 = (
                xct_viol(c2, (where + ": secret container header passed to " + name + " (header-dependent dispatch)"))
                if al_truthy(hs)
                else c2
            )
            return (c3, xct_with_nn(xct_mk(s, 7, 0, None, None, None, None)))
        elif al_equal(kind, "bytes"):
            c3 = (
                xct_viol(c2, (where + ": secret container length or metadata passed to " + name + " (length-dependent bounds check or negative-index address)"))
                if al_truthy(xct_rg_meta_sec_p(c2, ids, None))
                else c2
            )
            return (c3, xct_fixnum_av(s))
        else:
            c3 = (
                xct_viol(c2, (where + ": secret container length or metadata passed to " + name + " (header dispatch, length-dependent bounds check or negative-index address)"))
                if al_truthy(xct_rg_meta_sec_p(c2, ids, None))
                else c2
            )
            if (al_truthy(s) and (not al_truthy(fx))):
                return (xct_viol(c3, (where + ": " + name + " on secret content of unproven fixnum range (secret-dependent boxing)")), xct_top())
            else:
                return (c3, (xct_fixnum_av(s) if al_truthy(fx) else xct_mk(s, 0, 0, None, None, xct_unk_rs(), None)))

# Only the fixnum fast path of `rt_val_to_raw_i64` is modeled (an arithmetic shift by 3 keeping taint and provenance);
# an unproven tag may take the BigInt path, which reads through the pointer and is not modeled: fail closed.
def xct_rt_unbox(c: XaiCfgMap, v, name: str, where: str):
    return ((
        c
        if al_truthy(xct_fixnum_p(v))
        else xct_viol(c, (where + ": value of unproven type passed to " + name + " (BigInt path not modeled, fail closed)"))
    ), xct_shr_k(v, 3, True), True)

# Only the non-allocating path of `rt_i64_to_val` is modeled (a shift by 3 keeping taint and provenance); a raw value
# outside proven signed 61-bit range may allocate a BigInt and run the GC, which is not modeled: fail closed.
def xct_rt_box(c: XaiCfgMap, r, name: str, where: str):
    return ((
        c
        if al_truthy(xct_fx(r))
        else xct_viol(c, (where + ": raw value of unproven fixnum range passed to " + name + " (allocating path not modeled, fail closed)"))
    ), xct_shl_k(r, 3), True)

# Apply the CT summary of a writing or allocating helper class to args; site names a fresh region.
def xct_rt_write(c: XaiCfgMap, kind: str, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    if al_equal(kind, "vset"):
        c1 = xct_need_pub(xct_need_pub(c, a0, ("object pointer passed to " + name), where), a1, ("index passed to " + name), where)
        ids = xct_base_ids(a0)
        if (al_equal(name, "rt_b_put") and (not al_truthy(xct_base_i64vec_p(c1, a0)))):
            c2 = (xct_viol(c1, (where + ": secret value passed to polymorphic rt_b_put on unproven container kind (may range-trap or dispatch on secret, fail closed)")) if al_truthy(xct_store_taint(c1, a2)) else (xct_viol(c1, (where + ": polymorphic rt_b_put on unproven container reaching secret data (fail closed)")) if al_truthy(xct_reach_secret_p(c1, a0)) else c1))
            return (xct_rg_write_loop(c2, ids, None, xct_store_taint(c2, a2), None), a0)
        else:
            c2 = xct_need_fixnum(c1, a2, name, where)
            c3 = (
                xct_viol(c2, (where + ": secret vector length or metadata passed to " + name))
                if al_truthy(xct_rg_meta_sec_p(c2, ids, None))
                else c2
            )
            return (xct_rg_write_loop(c3, ids, 16, xct_store_taint(c3, a2), xct_fixnum_p(a2)), a0)
    elif al_equal(kind, "vntt"):
        return xct_rt_ntt(c, name, args, site, where)
    elif al_equal(kind, "vpqmul"):
        return xct_rt_pqmul(c, name, args, site, where)
    elif al_equal(kind, "vecc"):
        return xct_rt_ecc(c, name, args, site, where)
    elif al_equal(kind, "keccak"):
        return xct_rt_keccak(c, name, args, site, where)
    elif al_equal(kind, "hmac"):
        return xct_rt_hmac(c, name, args, site, where)
    elif al_equal(kind, "sha256-mid"):
        return xct_rt_sha256_mid(c, name, args, site, where)
    elif al_equal(kind, "blake2b"):
        return xct_rt_blake2b(c, name, args, site, where)
    elif (al_equal(kind, "aead-ecb") or
        al_equal(kind, "aead-cbcmac") or
        al_equal(kind, "aead-ctr") or
        al_equal(kind, "aead-seal") or
        al_equal(kind, "aead-open")):
        return xct_rt_aead(c, kind, name, args, site, where)
    elif (al_equal(kind, "sslot-seal-into") or al_equal(kind, "sslot-open-into")):
        return xct_rt_sslot_aead_into(c, al_equal(kind, "sslot-open-into"), name, args, site, where)
    elif (al_equal(kind, "sslot-quic-seal") or al_equal(kind, "sslot-quic-open")):
        return xct_rt_sslot_quic(c, al_equal(kind, "sslot-quic-open"), name, args, site, where)
    elif (al_equal(kind, "sslot-tls13-seal") or al_equal(kind, "sslot-tls13-open")):
        return xct_rt_sslot_tls13(c, al_equal(kind, "sslot-tls13-open"), name, args, site, where)
    elif al_equal(kind, "argon2-fill"):
        return xct_rt_argon2_fill(c, name, args, site, where)
    elif al_equal(kind, "modexp"):
        return xct_rt_modexp(c, name, args, site, where)
    elif al_equal(kind, "strcopy"):
        return xct_rt_strcopy(c, name, args, site, where)
    elif al_equal(kind, "patch32"):
        c1 = xct_need_pub(xct_need_pub(c, a0, ("string pointer passed to " + name), where), a1, ("offset passed to " + name), where)
        c2 = xct_need_fixnum(c1, a2, name, where)
        ids = xct_base_ids(a0)
        ms, mfx = xct_rg_read_meta(c2, ids)
        cs, cfx = xct_rg_read_loop(c2, ids, 16, None, True)
        return (xct_rg_put((xct_viol(c2, (where + ": secret string length passed to " + name)) if al_truthy(ms) else c2), site, None, (cs if al_truthy(cs) else xct_s(a2)), None, "str"), xct_with_ln(xct_ptr_av(site, "str"), xct_ln(a0)))
    elif al_equal(kind, "vmake"):
        c1 = xct_need_fixnum(xct_need_pub(c, a0, ("allocation length passed to " + name), where), a1, name, where)
        return (xct_rg_put(c1, site, None, xct_s(a1), xct_fixnum_p(a1), "i64vec"), xct_ptr_av(site, "i64vec"))
    elif al_equal(kind, "sbnew"):
        return (xct_rg_put(xct_need_pub(c, a0, ("capacity passed to " + name), where), site, None, None, None, "sbuf"), xct_ptr_av(site, "sbuf"))
    elif al_equal(kind, "vlist"):
        c0 = xct_need_pub(c, a0, ("list pointer passed to " + name), where)
        c1 = (
            xct_viol(c0, (where + ": secret list content passed to " + name + " (secret-dependent spine walk, allocation length and element tag dispatch)"))
            if al_truthy(xct_reach_secret_p(c0, a0))
            else c0
        )
        return (xct_rg_put(c1, site, None, None, None, "i64vec"), xct_ptr_av(site, "i64vec"))
    elif al_equal(kind, "alloc"):
        return (xct_fld_init(xct_rg_put(xct_need_pub(c, a0, ("allocation length passed to " + name), where), site, None, None, None, "obj"), site, {}), xct_with_po(xct_ptr_av(site, "obj"), 0))
    elif al_equal(kind, "sbpush"):
        c1 = xct_need_fixnum(xct_need_pub(c, a0, ("buffer pointer passed to " + name), where), a1, name, where)
        ids = xct_base_ids(a0)
        c2 = (
            xct_viol(c1, (where + ": secret buffer metadata or length passed to " + name))
            if al_truthy(xct_rg_meta_sec_p(c1, ids, True))
            else c1
        )
        return (xct_rg_write_loop(c2, ids, 24, xct_s(a1), None), a0)
    elif (al_equal(kind, "sbpush-str") or al_equal(kind, "sbpush-slice")):
        return xct_rt_sbpush_span(c, al_equal(kind, "sbpush-slice"), name, args, site, where)
    else:
        return xct_rt_sbstr(c, name, a0, site, where)

# CT summary of `strbuf-push-str!` / `strbuf-push-slice!` (`rt_b_` copy, `rt_fbip_` in place): builder pointer,
# source string pointer, builder metadata (header/len/cap), source string metadata (header/len), and slice bounds
# must all be public (they govern capacity checks, range checks and copy widths); byte content copies are
# data-independent (zero rt_d_byte_strs lookup), so source content taint joins into the builder / fresh result.
def xct_rt_sbpush_span(c: XaiCfgMap, slice_p: bool, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    c1 = xct_need_pub(xct_need_pub(c, a0, ("buffer pointer passed to " + name), where), a1, ("string pointer passed to " + name), where)
    c2 = (
        xct_need_pub(xct_need_pub(c1, xct_arg(args, 2), ("start passed to " + name), where), xct_arg(args, 3), ("end passed to " + name), where)
        if al_truthy(slice_p)
        else c1
    )
    ids = xct_base_ids(a0)
    sids = xct_base_ids(a1)
    fb = xav_str_starts_with_p(name, "rt_fbip_")
    bc, _bfx = xct_rg_read_loop(c2, ids, 24, None, True)
    sc, _sfx = xct_rg_read_loop(c2, sids, 16, None, True)
    c3 = (
        xct_viol(c2, (where + ": secret buffer metadata or length passed to " + name))
        if al_truthy(xct_rg_meta_sec_p(c2, ids, True))
        else c2
    )
    c4 = (
        xct_viol(c3, (where + ": secret string length or metadata passed to " + name))
        if al_truthy(xct_rg_meta_sec_p(c3, sids, None))
        else c3
    )
    taint = (bc if al_truthy(bc) else sc)
    c5 = (xct_rg_write_loop(c4, ids, 24, sc, None) if al_truthy(fb) else c4)
    c6 = xct_rg_put(c5, site, None, taint, None, "sbuf")
    sv = xct_ptr_av(site, "sbuf")
    return (c6, (xct_with_rs(sv, xct_rs_union(xct_rs(sv), xct_mem_rs(a0)), None) if al_truthy(fb) else sv))

# CT summary of `strbuf-to-str`: the builder pointer and its length must be public (the length fixes the copy), and
# the result string takes the builder's taints. The copying `rt_b_strbuf_to_str` returns a fresh string; the
# consuming `rt_fbip_strbuf_to_str` retags the builder's block in place (its header, length and capacity words and the
# last content word, src/xa_air_rt_w1_data_str.aln) and returns a pointer into it, so it writes the builder's regions
# (dropping their field slots) and its result also points into them. Level B then retires every pointer to the
# consumed block (xcb-rt-consume), whose tail the allocator may hand out again.
def xct_rt_sbstr(c: XaiCfgMap, name: str, a0, site: str, where: str):
    c1 = xct_need_pub(c, a0, ("buffer pointer passed to " + name), where)
    ids = xct_base_ids(a0)
    fb = al_equal(name, "rt_fbip_strbuf_to_str")
    cs, cfx = xct_rg_read_loop(c1, ids, 24, None, True)
    ms = xct_rg_meta_sec_p(c1, ids, True)
    c2 = (
        xct_viol(c1, (where + ": secret buffer length passed to " + name + " (length-dependent copy)"))
        if al_truthy(ms)
        else c1
    )
    c3 = (
        xct_rg_write_loop(xct_rg_write_loop(c2, ids, 8, ms, True), ids, 24, cs, None)
        if al_truthy(fb)
        else c2
    )
    sv = xct_ptr_av(site, "str")
    return (xct_rg_put(c3, site, ms, cs, None, "str"), (xct_with_rs(sv, xct_rs_union(xct_rs(sv), xct_mem_rs(a0)), None) if al_truthy(fb) else sv))

# CT summary of two-string `cat` (rt_str_append2) and `sub` (rt_b_substring): the string pointers, their lengths and
# the substring bounds must be public (they fix every branch, copy length and allocation); the bytes are copied with
# data-independent control flow into a fresh string, or the result shares an operand (an empty side, a full range)
# or the constant empty string, so it may point into any of those regions. A 1-byte substring is interned through a
# lookup in rt_d_byte_strs indexed by its byte, so a secret source fails unless every possible length rules it out.
def xct_rt_strcopy(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    cat_p = al_equal(name, "rt_str_append2")
    srcs = ([xct_arg(args, 0), xct_arg(args, 1)] if al_truthy(cat_p) else [xct_arg(args, 0)])
    c1 = xav_list_fold(
        (lambda acc, v: xct_need_pub(acc, v, ("string pointer passed to " + name), where)),
        c,
        srcs
    )
    c2 = (
        c1
        if al_truthy(cat_p)
        else xct_need_pub(xct_need_pub(c1, xct_arg(args, 1), ("start passed to " + name), where), xct_arg(args, 2), ("end passed to " + name), where)
    )
    ids = xav_list_fold((lambda acc, v: append(xct_base_ids(v), acc)), None, srcs)
    ln = (
        xct_ln_sums(xct_ln(xct_arg(args, 0)), xct_ln(xct_arg(args, 1)))
        if al_truthy(cat_p)
        else xct_sub_lens(xct_ln(xct_arg(args, 0)), xct_arg(args, 1), xct_arg(args, 2))
    )
    cs, cfx = xct_rg_read_loop(c2, ids, 16, None, True)
    ms = xct_rg_meta_sec_p(c2, ids, None)
    rs = xav_list_fold(
        (lambda acc, v: xct_rs_union(acc, xct_mem_rs(v))),
        map_put(map_put({}, site, True), "cstr", True),
        srcs
    )
    c3 = (xct_viol(c2, (where + ": secret string length passed to " + name)) if al_truthy(ms) else c2)
    c4 = (
        xct_viol(c3, (where + ": secret string passed to " + name + " with a possible 1-byte result" + " (interned by a secret-indexed rt_d_byte_strs lookup)"))
        if (al_truthy(cs) and
            (not al_truthy(cat_p)) and
            ((ln is None) or al_num_eq(al_len(ln), 0) or (1 in ln)))
        else c3
    )
    return (xct_rg_put(c4, site, None, cs, None, "str"), xct_with_ln(xct_with_rs(xct_ptr_av(site, "str"), rs, None), ln))

# Length set of a two-string concatenation: every pairwise sum, or nil when either side is unknown.
def xct_ln_sums(a, b):
    if ((a is None) or (b is None)):
        return None
    else:
        return xav_list_fold(
            (lambda acc, x: xct_ln_join(acc, xav_list_fold((lambda m, y: map_put(m, al_wrap((x + y)), True)), {}, map_keys(b)))),
            {},
            map_keys(a)
        )

# Length set of (sub s start end) for the length set ln of s and known non-negative fixnum bounds: the runtime clamps
# both bounds to the length, so each result is max(0, min(end, n) - min(start, n)); nil when anything is unknown.
def xct_sub_lens(ln, a1, a2):
    if ((ln is None) or
        (not al_truthy(xct_known_p(a1))) or
        (not al_truthy(xct_known_p(a2))) or
        (not al_num_eq((xct_ko(a1) & 7), 0)) or
        (not al_num_eq((xct_ko(a2) & 7), 0))):
        return None
    else:
        s = (xct_ko(a1) >> 3)
        e = (xct_ko(a2) >> 3)
        return xav_list_fold(
            (lambda m, n: (
                lambda d:
                    map_put(m, (d if (d > 0) else 0), True)
            )(al_wrap(((e if (e < n) else n) - (s if (s < n) else n))))),
            {},
            map_keys(ln)
        )

# CT summary of `i64-vec-ntt` (`rt_b_` copy, `rt_fbip_` in place): the vector pointer, mode, offset and count must be
# public (the runtime's loop bounds, indices and twiddles depend on nothing else); every output lane depends on every
# input lane, so the content taint joins into the whole result. Lanes outside the transformed window keep their
# raw input bits, so the result is in fixnum range only when the input was; a secret vector length also fails.
def xct_rt_ntt(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    c1 = xct_need_pub(xct_need_pub(c, a0, ("object pointer passed to " + name), where), xct_arg(args, 1), ("mode passed to " + name), where)
    c2 = xct_need_pub(xct_need_pub(c1, xct_arg(args, 2), ("offset passed to " + name), where), xct_arg(args, 3), ("polynomial count passed to " + name), where)
    s, fx = xct_rg_read_loop(c2, xct_base_ids(a0), 16, None, True)
    ms = xct_rg_meta_sec_p(c2, xct_base_ids(a0), None)
    c3 = (
        xct_viol(c2, (where + ": secret vector length or metadata passed to " + name))
        if al_truthy(ms)
        else c2
    )
    if al_equal(name, "rt_fbip_i64_vec_ntt"):
        return (xct_rg_write_loop(c3, xct_base_ids(a0), 16, s, fx), a0)
    else:
        return (xct_rg_put(c3, site, None, s, fx, "i64vec"), xct_ptr_av(site, "i64vec"))

# CT summary of `i64-vec-pqmul` (`rt_b_` copy, `rt_fbip_` in place): the three vector pointers and the spec (mode,
# term count and polynomial indices) must be public, as must the three vector lengths; the product reads every lane of
# the addressed operand polynomials with data-independent control flow, so the content taint of the destination and
# both operands joins into the result, whose untouched lanes keep the destination's fixnum-range status.
def xct_rt_pqmul(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    c1 = xct_need_pub(xct_need_pub(c, a0, ("object pointer passed to " + name), where), a1, ("operand pointer passed to " + name), where)
    c2 = xct_need_pub(xct_need_pub(c1, a2, ("operand pointer passed to " + name), where), xct_arg(args, 3), ("spec passed to " + name), where)
    s, fx = xct_rg_read_loop(c2, xct_base_ids(a0), 16, None, True)
    so, ofx = xct_rg_read_loop(c2, append(xct_base_ids(a1), xct_base_ids(a2)), 16, None, True)
    ms = xct_rg_meta_sec_p(c2, append(xct_base_ids(a0), append(xct_base_ids(a1), xct_base_ids(a2))), None)
    c3 = (
        xct_viol(c2, (where + ": secret vector length or metadata passed to " + name))
        if al_truthy(ms)
        else c2
    )
    taint = (s if al_truthy(s) else so)
    if al_equal(name, "rt_fbip_i64_vec_pqmul"):
        return (xct_rg_write_loop(c3, xct_base_ids(a0), 16, taint, fx), a0)
    else:
        return (xct_rg_put(c3, site, None, taint, fx, "i64vec"), xct_ptr_av(site, "i64vec"))

# CT summary of `i64-vec-ecc` (`rt_b_` copy, `rt_fbip_` in place): the state pointer and length, the program
# string (pointer, length and content: it fixes every lane and code address) and lo / hi must be public; the field
# VM touches lanes at program-fixed addresses only, so the state content taint carries over. Lanes are provably in
# fixnum range afterwards only when hi carries the statically known sanitize bit (4096 -> tagged bit 32768), which
# makes the runtime mask every lane to 52 bits ([0, 2^52)) before returning.
def xct_rt_ecc(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a3 = xct_arg(args, 3)
    san = (al_bool((not al_num_eq((xct_ko(a3) & 32768), 0))) if al_truthy(xct_known_p(a3)) else None)
    c1 = xct_need_pub(xct_need_pub(c, a0, ("object pointer passed to " + name), where), a1, ("program pointer passed to " + name), where)
    c2 = xct_need_pub(xct_need_pub(c1, xct_arg(args, 2), ("range passed to " + name), where), a3, ("range passed to " + name), where)
    ms, mfx = xct_rg_read_loop(c2, append(xct_base_ids(a0), xct_base_ids(a1)), 8, None, True)
    ps, pfx = xct_rg_read_loop(c2, xct_base_ids(a1), 16, None, True)
    s, fx = xct_rg_read_loop(c2, xct_base_ids(a0), 16, None, True)
    c3 = (
        xct_viol(c2, (where + ": secret vector or program length passed to " + name))
        if al_truthy(ms)
        else c2
    )
    c4 = (xct_viol(c3, (where + ": secret program passed to " + name)) if al_truthy(ps) else c3)
    if ((san is None) and al_equal(name, "rt_fbip_i64_vec_ecc")):
        return (xct_rg_write_loop(c4, xct_base_ids(a0), 16, s, None), a0)
    else:
        return (xct_rg_put(c4, site, None, s, san, "i64vec"), xct_ptr_av(site, "i64vec"))

# CT summary of the Keccak builtins (`bytes-keccak-f1600`, `-absorb`, `-sponge`, the 4-way `bytes-keccak-f1600-4x`
# and `bytes-keccak-xof4x`) and the SHA-2 builtins
# (`bytes-sha512`, `bytes-sha384`, `sha256`): the string pointer, its length, rate, domain byte and output length must be public
# (they fix every loop bound, block count and allocation); the compression reads every message byte with data-
# independent control flow, so the message content taint joins into the content of the fresh result.
def xct_rt_keccak(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    na = (1 if (al_equal(name, "rt_b_bytes_keccak_f1600") or
        al_equal(name, "rt_b_bytes_sha512") or
        al_equal(name, "rt_b_sha256") or
        al_equal(name, "rt_b_bytes_sha384") or
        al_equal(name, "rt_b_bytes_sha1") or
        al_equal(name, "rt_b_bytes_hmac_sha256_init") or
        al_equal(name, "rt_b_bytes_sha256_midstate") or
        al_equal(name, "rt_b_bytes_keccak_f1600_4x")) else (3 if al_equal(name, "rt_b_bytes_keccak_absorb") else 4))
    c1 = xct_need_pub(c, a0, ("string pointer passed to " + name), where)
    c2 = (
        c1
        if (na < 3)
        else xct_need_pub(xct_need_pub(c1, xct_arg(args, 1), ("rate passed to " + name), where), xct_arg(args, 2), ("domain byte passed to " + name), where)
    )
    c3 = (
        c2
        if (na < 4)
        else xct_need_pub(c2, xct_arg(args, 3), ("output length passed to " + name), where)
    )
    ms, mfx = xct_rg_read_meta(c3, xct_base_ids(a0))
    cs, cfx = xct_rg_read_loop(c3, xct_base_ids(a0), 16, None, True)
    return (xct_rg_put((xct_viol(c3, (where + ": secret message length passed to " + name)) if al_truthy(ms) else c3), site, None, cs, None, "str"), xct_with_ln(xct_ptr_av(site, "str"), xct_hash_ln(name, xct_arg(args, 3))))

# CT summary of `hmac-sha256`, `bytes-hmac-sha1` and `bytes-hmac-sha256-mac`: both string pointers and lengths must
# be public (they select the key/state path and fix the block count and padding); the hash compression is
# data-independent, so key/midstate and message content join into the fixed-size digest (32 or 20 bytes).
def xct_rt_hmac(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    k = xct_base_ids(xct_arg(args, 0))
    m = xct_base_ids(xct_arg(args, 1))
    c1 = xct_need_pub(xct_need_pub(c, xct_arg(args, 0), ("key pointer passed to " + name), where), xct_arg(args, 1), ("message pointer passed to " + name), where)
    ks, kfx = xct_rg_read_meta(c1, k)
    ms, mfx = xct_rg_read_meta(c1, m)
    kc, kcfx = xct_rg_read_loop(c1, k, 16, None, True)
    mc, mcfx = xct_rg_read_loop(c1, m, 16, None, True)
    c2 = (xct_viol(c1, (where + ": secret key length passed to " + name)) if al_truthy(ks) else c1)
    c3 = (xct_viol(c2, (where + ": secret message length passed to " + name)) if al_truthy(ms) else c2)
    dlen = (20 if al_equal(name, "rt_b_bytes_hmac_sha1") else 32)
    return (xct_rg_put(c3, site, None, (kc if al_truthy(kc) else mc), None, "str"), xct_with_ln(xct_ptr_av(site, "str"), map_put({}, dlen, True)))

# CT summary of `bytes-sha256-from-midstate`: all three string pointers/lengths, prefix-bytes, and out-len must be
# public (they fix block counts, padding, and allocation); compression is data-independent, so content taints of
# st32, hdr, and msg join into the fresh out-len-byte digest string. Each string's region list is read independently
# so an unknown (nil) region on one operand never collapses into another operand's known public region.
def xct_rt_sha256_mid(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    a3 = xct_arg(args, 3)
    a4 = xct_arg(args, 4)
    c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, ("midstate pointer passed to " + name), where), a1, ("header pointer passed to " + name), where), a2, ("message pointer passed to " + name), where)
    c2 = xct_need_pub(xct_need_pub(c1, a3, ("prefix length passed to " + name), where), a4, ("output length passed to " + name), where)
    i0 = xct_base_ids(a0)
    i1 = xct_base_ids(a1)
    i2 = xct_base_ids(a2)
    ln = (
        map_put({}, (xct_ko(a4) >> 3), True)
        if (al_truthy(xct_known_p(a4)) and
            al_num_eq((xct_ko(a4) & 7), 0) and
            ((xct_ko(a4) >> 3) >= 1) and
            ((xct_ko(a4) >> 3) <= 32))
        else None
    )
    ms0, mfx0 = xct_rg_read_meta(c2, i0)
    ms1, mfx1 = xct_rg_read_meta(c2, i1)
    ms2, mfx2 = xct_rg_read_meta(c2, i2)
    cs0, cfx0 = xct_rg_read_loop(c2, i0, 16, None, True)
    cs1, cfx1 = xct_rg_read_loop(c2, i1, 16, None, True)
    cs2, cfx2 = xct_rg_read_loop(c2, i2, 16, None, True)
    ms = (ms0 if al_truthy(ms0) else (ms1 if al_truthy(ms1) else ms2))
    cs = (cs0 if al_truthy(cs0) else (cs1 if al_truthy(cs1) else cs2))
    return (xct_rg_put((xct_viol(c2, (where + ": secret string length passed to " + name)) if al_truthy(ms) else c2), site, None, cs, None, "str"), xct_with_ln(xct_ptr_av(site, "str"), ln))

# CT summary of `bytes-blake2b` and `bytes-blake2b-param`: all string pointers/lengths and `out-len` must be public
# (they fix the block count, padding and allocation); the 12-round compression is data-independent, so content taints
# of data, key (and salt/personal for `-param`) join into the fresh digest string.
def xct_rt_blake2b(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    p5 = al_equal(name, "rt_b_bytes_blake2b_param")
    a3 = (xct_arg(args, 3) if al_truthy(p5) else None)
    a4 = (xct_arg(args, 4) if al_truthy(p5) else None)
    c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, ("data pointer passed to " + name), where), a1, ("output length passed to " + name), where), a2, ("key pointer passed to " + name), where)
    c2 = (
        c1
        if (not al_truthy(p5))
        else xct_need_pub(xct_need_pub(c1, a3, ("salt pointer passed to " + name), where), a4, ("personal pointer passed to " + name), where)
    )
    ids0 = xct_base_ids(a0)
    ids2 = xct_base_ids(a2)
    ids = (
        append(ids0, append(ids2, append(xct_base_ids(a3), xct_base_ids(a4))))
        if al_truthy(p5)
        else append(ids0, ids2)
    )
    ln = (
        map_put({}, (xct_ko(a1) >> 3), True)
        if (al_truthy(xct_known_p(a1)) and
            al_num_eq((xct_ko(a1) & 7), 0) and
            ((xct_ko(a1) >> 3) >= 1) and
            ((xct_ko(a1) >> 3) <= 64))
        else None
    )
    ms, mfx = xct_rg_read_meta(c2, ids)
    cs, cfx = xct_rg_read_loop(c2, ids, 16, None, True)
    return (xct_rg_put((xct_viol(c2, (where + ": secret string length passed to " + name)) if al_truthy(ms) else c2), site, None, cs, None, "str"), xct_with_ln(xct_ptr_av(site, "str"), ln))

# CT summary of the AEAD and AES-ECB builtins (`bytes-aes128-ecb-block`, `bytes-aes{128,256}-gcm-{seal,open}{,-iv}`,
# `bytes-chacha20-poly1305-{seal,open}`): all input string pointers and lengths must be public (they determine key/IV
# length checks, GHASH/CTR/Poly1305 block counts and allocation sizes); all byte processing is constant-time, so input
# content taints join into the fresh result string. `open` returns `str | nil` (declassified auth verdict, unknown tag
# bits so callers may branch on `(null pt)` while the plaintext bytes remain secret-tainted).
def xct_rt_aead(c: XaiCfgMap, kind: str, name: str, args: list[Any], site: str, where: str):
    ecb = al_equal(kind, "aead-ecb")
    cbc = al_equal(kind, "aead-cbcmac")
    ctr = al_equal(kind, "aead-ctr")
    opn = al_equal(kind, "aead-open")
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = (None if al_truthy(ecb) else xct_arg(args, 2))
    a3 = (None if (al_truthy(ecb) or al_truthy(cbc) or al_truthy(ctr)) else xct_arg(args, 3))
    c1 = xct_need_pub(xct_need_pub(c, a0, ("key pointer passed to " + name), where), a1, (("block" if al_truthy(ecb) else "nonce/iv") + " pointer passed to " + name), where)
    c2 = (c1 if al_truthy(ecb) else (xct_need_pub(c1, a2, ("data pointer passed to " + name), where) if (al_truthy(cbc) or al_truthy(ctr)) else xct_need_pub(xct_need_pub(c1, a2, ("aad pointer passed to " + name), where), a3, (("ciphertext" if al_truthy(opn) else "plaintext") + " pointer passed to " + name), where)))
    ids0 = append(xct_base_ids(a0), xct_base_ids(a1))
    ids = (ids0 if al_truthy(ecb) else (append(ids0, xct_base_ids(a2)) if (al_truthy(cbc) or al_truthy(ctr)) else append(ids0, append(xct_base_ids(a2), xct_base_ids(a3)))))
    ln = (map_put({}, 16, True) if (al_truthy(ecb) or al_truthy(cbc)) else (xct_ln(a2) if al_truthy(ctr) else (xav_list_fold((lambda m, n: map_put(m, al_wrap((n + 16)), True)), {}, map_keys(xct_ln(a3))) if ((not al_truthy(opn)) and (not (xct_ln(a3) is None))) else None)))
    ms, mfx = xct_rg_read_meta(c2, ids)
    cs, cfx = xct_rg_read_loop(c2, ids, 16, None, True)
    c3 = xct_rg_put((xct_viol(c2, (where + ": secret string length passed to " + name)) if al_truthy(ms) else c2), site, None, cs, None, "str")
    ret = (
        xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, site, True), None), 2)
        if al_truthy(opn)
        else xct_with_ln(xct_ptr_av(site, "str"), ln)
    )
    return (c3, ret)

# True when v is statically known to be the exact tagged `nil` sentinel (word 7, non-pointer).
def xct_exact_nil_p(v) -> bool:
    return (
        (al_bool(al_num_eq(xct_ko(v), 7)) and al_bool((xct_rs(v) is None)))
        if al_truthy(xct_known_p(v))
        else None
    )

# CT summary of `i32-vec-argon2-fill-block`: vector pointers, offsets, and xor flag must be public; joins input
# content taints (skipping exact `nil` zero-block sentinels) and returns an `i64vec`-kinded result with public length.
def xct_rt_argon2_fill(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    a3 = xct_arg(args, 3)
    a4 = xct_arg(args, 4)
    a5 = xct_arg(args, 5)
    a6 = (xct_top() if (al_len(args) < 7) else xct_arg(args, 6))
    c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, ("dst pointer passed to " + name), where), a1, ("dst offset passed to " + name), where), a2, ("prev pointer passed to " + name), where)
    c2 = xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(c1, a3, ("prev offset passed to " + name), where), a4, ("ref pointer passed to " + name), where), a5, ("ref offset passed to " + name), where), a6, ("xor flag passed to " + name), where)
    dids = xct_base_ids(a0)
    pids = (None if al_truthy(xct_exact_nil_p(a2)) else xct_base_ids(a2))
    rids = (None if al_truthy(xct_exact_nil_p(a4)) else xct_base_ids(a4))
    ids = append(dids, append(pids, rids))
    fb = xav_str_starts_with_p(name, "rt_fbip_")
    s, fx = xct_rg_read_loop(c2, ids, 16, None, True)
    ms = xct_rg_meta_sec_p(c2, ids, None)
    c3 = (
        xct_viol(c2, (where + ": secret length or metadata passed to " + name))
        if al_truthy(ms)
        else c2
    )
    c4 = (xct_rg_write_loop(c3, dids, 16, s, None) if al_truthy(fb) else c3)
    c5 = xct_rg_put(c4, site, None, s, None, "i64vec")
    rs = (
        xct_rs_union(map_put({}, site, True), xct_mem_rs(a0))
        if al_truthy(fb)
        else map_put({}, site, True)
    )
    return (c5, xct_with_rs(xct_ptr_av(site, "i64vec"), rs, None))

# CT summary of `secret-slot-aead-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): dst/src/nonce/aad pointers,
# alg, handle, lengths and src-len must all be public; secret SecretSlot key + src/aad/nonce content taint dst bytes
# (with `open-into` returning a declassified `u8-vec | nil` verdict while keeping plaintext bytes secret-tainted).
def xct_rt_sslot_aead_into(c: XaiCfgMap, opn: bool, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    a3 = xct_arg(args, 3)
    a4 = xct_arg(args, 4)
    a5 = xct_arg(args, 5)
    a6 = (xct_top() if (al_len(args) < 7) else xct_arg(args, 6))
    c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, ("dst pointer passed to " + name), where), a1, ("alg passed to " + name), where), a2, ("secret-slot handle passed to " + name), where)
    c2 = xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(c1, a3, ("nonce pointer passed to " + name), where), a4, ("aad pointer passed to " + name), where), a5, ("src pointer passed to " + name), where), a6, ("src-len passed to " + name), where)
    dids = xct_base_ids(a0)
    ids = append(dids, append(xct_base_ids(a3), append(xct_base_ids(a4), xct_base_ids(a5))))
    fb = xav_str_starts_with_p(name, "rt_fbip_")
    ms = xct_rg_meta_sec_p(c2, ids, None)
    c3 = (
        xct_viol(c2, (where + ": secret length or metadata passed to " + name))
        if al_truthy(ms)
        else c2
    )
    c4 = (xct_rg_write_loop(c3, dids, 16, True, None) if al_truthy(fb) else c3)
    c5 = xct_rg_put(c4, site, None, True, None, "obj")
    rs = (
        xct_rs_union(map_put({}, site, True), xct_mem_rs(a0))
        if al_truthy(fb)
        else map_put({}, site, True)
    )
    ret = (
        xct_with_po(xct_mk(None, 0, 0, None, None, rs, None), 5)
        if al_truthy(opn)
        else xct_with_rs(xct_ptr_av(site, "obj"), rs, None)
    )
    return (c5, ret)

# CT summary of `secret-slot-quic-1rtt-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): all buffer pointers,
# suite, handle, packet numbers, offsets, lengths, and container metadata must be public; SecretSlot key + input bytes
# taint output bytes (`open-into` returns a declassified `u8-vec | nil` verdict while keeping plaintext secret-tainted).
def xct_rt_sslot_quic(c: XaiCfgMap, opn: bool, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    a3 = xct_arg(args, 3)
    a4 = xct_arg(args, 4)
    a5 = xct_arg(args, 5)
    a6 = (xct_top() if (al_len(args) < 7) else xct_arg(args, 6))
    a7 = (xct_pub() if al_truthy(opn) else (xct_top() if (al_len(args) < 8) else xct_arg(args, 7)))
    c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, ("dst pointer passed to " + name), where), a1, ("suite passed to " + name), where), a2, ("secret-slot handle passed to " + name), where)
    c2 = (
        xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(c1, a3, ("largest-pn passed to " + name), where), a4, ("pn-off passed to " + name), where), a5, ("pkt pointer passed to " + name), where), a6, ("pkt-len passed to " + name), where)
        if al_truthy(opn)
        else xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(c1, a3, ("pn passed to " + name), where), a4, ("pn-off passed to " + name), where), a5, ("pn-len passed to " + name), where), a6, ("pt pointer passed to " + name), where), a7, ("pt-len passed to " + name), where)
    )
    dids = xct_base_ids(a0)
    sids = xct_base_ids((a5 if al_truthy(opn) else a6))
    ids = append(dids, sids)
    fb = xav_str_starts_with_p(name, "rt_fbip_")
    ms = xct_rg_meta_sec_p(c2, ids, None)
    c3 = (
        xct_viol(c2, (where + ": secret length or metadata passed to " + name))
        if al_truthy(ms)
        else c2
    )
    c4 = (xct_rg_write_loop(c3, dids, 16, True, None) if al_truthy(fb) else c3)
    c5 = xct_rg_put(c4, site, None, True, None, "i64vec")
    rs = (
        xct_rs_union(map_put({}, site, True), xct_mem_rs(a0))
        if al_truthy(fb)
        else map_put({}, site, True)
    )
    ret = (
        xct_with_po(xct_mk(None, 0, 0, None, None, rs, None), 5)
        if al_truthy(opn)
        else xct_with_rs(xct_ptr_av(site, "i64vec"), rs, None)
    )
    return (c5, ret)

# CT summary of `secret-slot-tls13-{seal,open}`: suite, handle, seq, ict (for seal), and body/rec pointer & length
# must be public; SecretSlot traffic key taints output bytes (`open` returns a declassified `str | nil` verdict).
def xct_rt_sslot_tls13(c: XaiCfgMap, opn: bool, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    a3 = xct_arg(args, 3)
    str_a = (a3 if al_truthy(opn) else xct_arg(args, 4))
    c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, ("suite passed to " + name), where), a1, ("secret-slot handle passed to " + name), where), a2, ("seq passed to " + name), where)
    c2 = (
        xct_need_pub(c1, a3, ("record pointer passed to " + name), where)
        if al_truthy(opn)
        else xct_need_pub(xct_need_pub(c1, a3, ("content-type passed to " + name), where), str_a, ("body pointer passed to " + name), where)
    )
    sids = xct_base_ids(str_a)
    ms, _mfx = xct_rg_read_meta(c2, sids)
    c3 = (xct_viol(c2, (where + ": secret length passed to " + name)) if al_truthy(ms) else c2)
    bsite = (site + "_b")
    c4 = (
        (
            lambda cb:
                (
                    lambda cp:
                        (
                            lambda fm:
                                xct_fld_init(cp, site, fm)
                        )(map_put(map_put({}, 8, xct_mk(True, 0, 0, None, True, None, None)), 16, xct_with_rs(xct_ptr_av(bsite, "str"), map_put({}, bsite, True), None)))
                )(xct_rg_put(cb, site, None, True, None, "obj"))
        )(xct_rg_put(c3, bsite, True, True, None, "str"))
        if al_truthy(opn)
        else xct_rg_put(c3, site, None, True, None, "str")
    )
    rs = map_put({}, site, True)
    ret = (
        xct_with_po(xct_mk(None, 0, 0, None, None, rs, None), 1)
        if al_truthy(opn)
        else xct_with_rs(xct_ptr_av(site, "str"), rs, None)
    )
    return (c4, ret)

# CT summary of `bytes-modexp-ct`: all three string pointers (`base`, `exp`, `mod`) and their lengths must be public
# (lengths fix the limb count, fixed-window iterations, and allocation); Montgomery exponentiation with constant-time
# linear table gather is data-independent, so content taints of base, exp, and mod join into the fresh len(mod)-byte result.
def xct_rt_modexp(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    a0 = xct_arg(args, 0)
    a1 = xct_arg(args, 1)
    a2 = xct_arg(args, 2)
    c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, ("base pointer passed to " + name), where), a1, ("exponent pointer passed to " + name), where), a2, ("modulus pointer passed to " + name), where)
    ids = append(xct_base_ids(a0), append(xct_base_ids(a1), xct_base_ids(a2)))
    ms, mfx = xct_rg_read_meta(c1, ids)
    cs, cfx = xct_rg_read_loop(c1, ids, 16, None, True)
    return (xct_rg_put((xct_viol(c1, (where + ": secret string length passed to " + name)) if al_truthy(ms) else c1), site, None, cs, None, "str"), xct_with_ln(xct_ptr_av(site, "str"), xct_ln(a2)))

# Length set of a SHA-1, SHA-2 or sponge digest: 64, 48, 32 or 20 bytes, or the sponge's known positive output length (else nil).
def xct_hash_ln(name: str, a3):
    if al_equal(name, "rt_b_bytes_sha1"):
        return map_put({}, 20, True)
    elif al_equal(name, "rt_b_bytes_hmac_sha256_init"):
        return map_put({}, 64, True)
    elif (al_equal(name, "rt_b_sha256") or al_equal(name, "rt_b_bytes_sha256_midstate")):
        return map_put({}, 32, True)
    elif al_equal(name, "rt_b_bytes_sha512"):
        return map_put({}, 64, True)
    elif al_equal(name, "rt_b_bytes_sha384"):
        return map_put({}, 48, True)
    elif (al_equal(name, "rt_b_bytes_keccak_sponge") and
        al_truthy(xct_known_p(a3)) and
        al_num_eq((xct_ko(a3) & 7), 0) and
        (xct_ko(a3) > 0)):
        return map_put({}, (xct_ko(a3) >> 3), True)
    else:
        return None

# Apply a runtime helper call: (values c result handled-p); result nil means the helper never returns.
# Helpers without a summary fail closed when any input (or anything it points to) is secret.
def xct_rt_apply(c: XaiCfgMap, name: str, args: list[Any], site: str, where: str):
    kind = xct_rt_kind(name)
    if (kind is None):
        return (c, xct_top(), None)
    elif al_equal(kind, "abort"):
        return (c, None, True)
    elif (al_equal(kind, "len") or al_equal(kind, "at") or al_equal(kind, "bytes")):
        c2, r = xct_rt_read(c, kind, name, args, where)
        return (c2, r, True)
    elif al_equal(kind, "meta0"):
        return (xct_need_pub(c, xct_arg(args, 0), ("pointer passed to " + name), where), xct_mk(None, 65534, 0, True, True, None, None), True)
    elif al_equal(kind, "mulhi"):
        return (xct_need_fixnum(xct_need_fixnum(c, xct_arg(args, 0), name, where), xct_arg(args, 1), name, where), xct_fixnum_av(al_or(xct_s(xct_arg(args, 0)), lambda: xct_s(xct_arg(args, 1)))), True)
    elif al_equal(kind, "unbox"):
        return xct_rt_unbox(c, xct_arg(args, 0), name, where)
    elif al_equal(kind, "box"):
        return xct_rt_box(c, xct_arg(args, 0), name, where)
    elif al_equal(kind, "hw-probe"):
        if (not al_truthy(c.get("rt-mode"))):
            return (xct_viol(c, (where + ": privileged HW probe " + name + " forbidden outside --ct-rt (fail closed)")), xct_top(), None)
        else:
            return (xct_need_pub(c, xct_arg(args, 0), ("argument passed to " + name), where), xct_pub(), True)
    elif (al_equal(kind, "zc-gcm-hw") or al_equal(kind, "zc-cc-hw")):
        if (not al_truthy(c.get("rt-mode"))):
            return (xct_viol(c, (where + ": privileged HW crypto leaf " + name + " forbidden outside --ct-rt (fail closed)")), xct_sec(), None)
        else:
            c2, r = xct_rt_zc_aead_hw(c, al_equal(kind, "zc-gcm-hw"), name, args, where)
            return (c2, r, True)
    elif al_equal(kind, "zc-shani"):
        if (not al_truthy(c.get("rt-mode"))):
            return (xct_viol(c, (where + ": privileged HW crypto leaf " + name + " forbidden outside --ct-rt (fail closed)")), xct_sec(), None)
        else:
            c2, r = xct_rt_zc_shani(c, name, args, where)
            return (c2, r, True)
    elif (al_equal(kind, "zc-ffi-hash") or al_equal(kind, "zc-ffi-aead")):
        c2, r = xct_rt_zc_ffi(c, name, args, where)
        return (c2, r, True)
    else:
        c2, r = xct_rt_write(c, kind, name, args, site, where)
        return (c2, r, True)

# Parse "fn:i,j,..." into (values ok-p fn-name index-list kind-overrides err). Each index may carry a kind
# suffix declaring the parameter's type precondition: s = string with secret bytes, v = i64-vec with secret
# elements, n = i64-vec with secret fixnum-range elements, x = secret fixnum, or a struct field list ("[...]" boxed,
# "r[...]" raw i64, see xct-parse-struct); without a suffix the kind comes from the AIR-L parameter facts (unknown =
# secret value and content, fail closed).
def xct_parse_spec(spec: str):
    k = xct_last_colon(spec, al_wrap((al_len(spec) - 1)))
    if (k < 1):
        return (None, None, None, None, ("invalid --ct-check spec (expected <fn>:<i,j,...>): " + spec))
    else:
        r = xct_parse_idx_list(al_sub(spec, al_wrap((k + 1)), al_len(spec)), 0, 0, None, None, {})
        if al_eq(r, sym("bad")):
            return (None, None, None, None, ("invalid secret parameter index list in --ct-check spec: " + spec))
        else:
            return (True, al_sub(spec, 0, k), head(r), tail(r), None)

# Index of the last ':' in s at or before i, or -1.
def xct_last_colon(s: str, i: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 58):
        return i
    else:
        return xct_last_colon(s, al_wrap((i - 1)))

# Kind named by a spec suffix byte, or nil (`p` = borrowed secret raw buffer, `P` = borrowed public raw buffer).
def xct_suffix_kind(b: int):
    if al_num_eq(b, 115):
        return "str"
    elif al_num_eq(b, 118):
        return "i64vec"
    elif al_num_eq(b, 110):
        return "i64fix"
    elif al_num_eq(b, 120):
        return "fix"
    elif al_num_eq(b, 112):
        return "rawbuf-s"
    elif al_num_eq(b, 80):
        return "rawbuf-p"
    else:
        return None

# Parse a comma-separated list of decimal indices with optional kind suffixes (empty allowed); returns
# (indices . overrides) or 'bad.
def xct_parse_idx_list(s: str, i: int, acc: int, have: bool, out: list[Any], ovr: XctAmap):
    if (i >= al_len(s)):
        if al_truthy(have):
            return cons(reverse(cons(acc, out)), ovr)
        elif (out is None):
            return cons(None, ovr)
        else:
            return sym("bad")
    elif al_num_eq(al_at(s, i), 44):
        if al_truthy(have):
            return xct_parse_idx_list(s, al_wrap((i + 1)), 0, None, cons(acc, out), ovr)
        else:
            return sym("bad")
    elif ((al_at(s, i) >= 48) and (al_at(s, i) <= 57) and (acc < 100000)):
        return xct_parse_idx_list(s, al_wrap((i + 1)), al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))), True, out, ovr)
    elif (al_truthy(have) and
        (not (xct_suffix_kind(al_at(s, i)) is None)) and
        (al_num_eq(al_wrap((i + 1)), al_len(s)) or al_num_eq(al_at(s, al_wrap((i + 1))), 44))):
        return xct_parse_idx_list(s, al_wrap((i + 1)), acc, have, out, map_put(ovr, acc, xct_suffix_kind(al_at(s, i))))
    elif (al_truthy(have) and al_truthy(xct_struct_open_p(s, i))):
        r = xct_parse_struct(s, i)
        if (pairp(r) and (al_num_eq(tail(r), al_len(s)) or al_num_eq(al_at(s, tail(r)), 44))):
            return xct_parse_idx_list(s, tail(r), acc, have, out, map_put(ovr, acc, head(r)))
        else:
            return sym("bad")
    else:
        return sym("bad")

# True when a struct field list opens at i: "[" (boxed struct), "r[" (raw Alien struct), or "c[" (raw C-ABI struct).
def xct_struct_open_p(s: str, i: int) -> bool:
    return (
        al_bool((i < al_len(s))) and
        (
            al_bool(al_num_eq(al_at(s, i), 91)) or
            (
                (al_bool(al_num_eq(al_at(s, i), 114)) or al_bool(al_num_eq(al_at(s, i), 99))) and
                (al_bool((al_wrap((i + 1)) < al_len(s))) and al_bool(al_num_eq(al_at(s, al_wrap((i + 1))), 91)))
            )
        )
    )

# Parse a struct parameter spec at i into ((list mode fields) . next-index) or 'bad, with mode nil (boxed Alien),
# t (raw Alien `r[...]`), or `'c` (raw C-ABI `c[...]`).
def xct_parse_struct(s: str, i: int):
    mode = (sym("c") if al_num_eq(al_at(s, i), 99) else (True if al_num_eq(al_at(s, i), 114) else None))
    return xct_parse_fields(s, (al_wrap((i + 1)) if (mode is None) else al_wrap((i + 2))), mode, None)

# Index just past the decimal digit run of s starting at i.
def xct_digits_end(s: str, i: int) -> int:
    if ((i < al_len(s)) and (al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xct_digits_end(s, al_wrap((i + 1)))
    else:
        return i

# Decimal value of the digits s[i..e).
def xct_digits_val(s: str, i: int, e: int, acc: int) -> int:
    if (i >= e):
        return acc
    else:
        return xct_digits_val(s, al_wrap((i + 1)), e, al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))))

# Field-list loop of xct-parse-struct (fields accumulated in reverse).
def xct_parse_fields(s: str, i: int, mode, acc: list[Any]):
    c_p = al_eq(mode, sym("c"))
    raw_p = al_eq(mode, True)
    if (i >= al_len(s)):
        return sym("bad")
    elif al_num_eq(al_at(s, i), 93):
        return cons([mode, reverse(acc)], al_wrap((i + 1)))
    elif al_num_eq(al_at(s, i), 46):
        return xct_parse_fields(s, al_wrap((i + 1)), mode, acc)
    elif ((al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        e = xct_digits_end(s, i)
        if (al_wrap((e - i)) > 6):
            return sym("bad")
        else:
            return xct_parse_fields(s, e, mode, cons(xct_digits_val(s, i, e, 0), acc))
    elif ((not al_truthy(raw_p)) and
        al_truthy(xct_struct_open_p(s, i)) and
        ((not al_truthy(c_p)) or al_num_eq(al_at(s, i), 99))):
        r = xct_parse_struct(s, i)
        if pairp(r):
            return xct_parse_fields(s, tail(r), mode, cons(head(r), acc))
        else:
            return sym("bad")
    elif al_truthy(xav_list_any_p(
        (lambda b: al_bool(al_num_eq(b, al_at(s, i)))),
        ([112, 120, 98, 66] if al_truthy(c_p) else ([112, 120] if al_truthy(raw_p) else [112, 120, 80, 115, 83, 118, 86, 110]))
    )):
        return xct_parse_fields(s, al_wrap((i + 1)), mode, cons(al_sub(s, i, al_wrap((i + 1))), acc))
    else:
        return sym("bad")

# True when the function name matches the requested name exactly or after a module "/" prefix.
def xct_name_match_p(fname: str, want: str) -> bool:
    return (True if al_equal(fname, want) else xav_str_ends_with_p(fname, ("/" + want)))

# Kind of an AIR parameter form: "raw" for unboxed scalars, "fix", "str", "i64vec", or "val" when unknown.
def xct_param_kind(p) -> str:
    ty = (xav_air_type_str(nth(1, p)) if (pairp(p) and pairp(tail(p))) else "val")
    fs = (nth(2, p) if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))) else None)
    if (not al_equal(ty, "val")):
        return "raw"
    elif al_truthy(xct_facts_has_p(fs, "fix")):
        return "fix"
    elif al_truthy(xct_facts_kind_p(fs, "string")):
        return "str"
    elif (al_truthy(xct_facts_kind_p(fs, "i64-vec")) or
        al_truthy(xct_facts_kind_p(fs, "i32-vec")) or
        al_truthy(xct_facts_kind_p(fs, "u8-vec"))):
        return "i64vec"
    else:
        return "val"

# True when an AIR facts list contains the bare fact key.
def xct_facts_has_p(fs, key: str) -> bool:
    return (xav_list_any_p((lambda f: al_equal(xav_air_id(f), key)), fs) if pairp(fs) else None)

# True when an AIR facts list contains (kind k).
def xct_facts_kind_p(fs, k: str) -> bool:
    return (
        xav_list_any_p(
            (lambda f: (
                pairp(f) and
                (
                    al_equal(xav_air_id(head(f)), "kind") and
                    (pairp(tail(f)) and al_equal(xav_air_id(nth(1, f)), k))
                )
            )),
            fs
        )
        if pairp(fs)
        else None
    )

# Maps keyed by registers, stack offsets, parameter indices or instruction indices.
type XctAmap = dict[Any, Any]

# Initial abstract argument i of the entry function: (values c av). Secret pointers keep a public address and
# length but secret content; secret scalars and unknown-kind values are fully secret.
def xct_entry_arg(c: XaiCfgMap, kind, i: int, secret: bool):
    return xct_entry_av(c, kind, ("arg" + str(i)), secret)

# Initial abstract value of an entry value of the given kind rooted at region id: (values c av). A struct spec
# (list raw-p fields) builds a field-tracked region whose header, length and type-symbol words are public.
def xct_entry_av(c: XaiCfgMap, kind, id: str, secret: bool):
    if pairp(kind):
        return xct_entry_struct(c, kind, id)
    elif al_equal(kind, "raw"):
        return (c, (xct_sec() if al_truthy(secret) else xct_pub()))
    elif al_equal(kind, "fix"):
        return (c, xct_mk(secret, 7, 0, None, None, None, None))
    elif al_equal(kind, "str"):
        return (xct_rg_put(c, id, None, secret, None, "str"), xct_ptr_av(id, "str"))
    elif al_equal(kind, "i64vec"):
        return (xct_rg_put(c, id, None, secret, None, "i64vec"), xct_ptr_av(id, "i64vec"))
    elif al_equal(kind, "i64fix"):
        return (xct_rg_put(c, id, None, secret, True, "i64vec"), xct_ptr_av(id, "i64vec"))
    elif al_equal(kind, "rawbuf-s"):
        return (xct_rg_put(c, id, True, True, None, "obj"), xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, id, True), None), 0))
    elif al_equal(kind, "rawbuf-p"):
        return (xct_rg_put(c, id, None, None, None, "obj"), xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, id, True), None), 0))
    else:
        return (xct_rg_put(c, id, secret, secret, None, "obj"), xct_mk(secret, 0, 0, None, None, map_put({}, id, True), None))

# Entry struct region id for spec (list mode fields): mode `'c` builds a raw C-ABI struct (`xct-entry-c-struct`),
# mode `t` builds a raw Alien struct, and mode `nil` builds a boxed Alien struct.
def xct_entry_struct(c: XaiCfgMap, spec, id: str):
    if al_eq(nth(0, spec), sym("c")):
        return xct_entry_c_struct(c, nth(1, spec), id)
    else:
        raw_p = nth(0, spec)
        n = xav_list_len(nth(1, spec))
        hdr = (
            (al_wrap((al_wrap((16 + al_wrap((8 * n)))) << 8)) | 152)
            if al_truthy(raw_p)
            else (al_wrap((al_wrap((24 + al_wrap((8 * n)))) << 8)) | 104)
        )
        m0 = map_put(map_put({}, 0, xct_const(hdr)), 8, (xct_ptr_av("const", "obj") if al_truthy(raw_p) else xct_const(al_wrap((n + 1)))))
        m1 = (m0 if al_truthy(raw_p) else map_put(m0, 16, xct_ptr_av("const", "obj")))
        c2, m = xct_entry_fields(c, nth(1, spec), id, raw_p, (16 if al_truthy(raw_p) else 24), 0, m1)
        return (xct_fld_init(map_put(xct_rg_put(c2, id, None, True, None, "obj"), "sspec", True), id, m), xct_with_po(xct_mk(None, 2, 5, None, None, map_put({}, id, True), None), 5))

# Build the slots of the struct fields from byte offset off: (values c slots).
def xct_entry_fields(c: XaiCfgMap, fs: list[Any], id: str, raw_p: bool, off: int, k: int, m: XctAmap):
    if (fs is None):
        return (c, m)
    else:
        c2, v = xct_entry_field(c, head(fs), (id + "." + str(k)), raw_p)
        return xct_entry_fields(c2, tail(fs), id, raw_p, al_wrap((off + 8)), al_wrap((k + 1)), map_put(m, off, v))

# Abstract value of one struct field spec (raw fields are untagged i64 words in fixnum range, boxed scalars tagged
# fixnums): (values c av).
def xct_entry_field(c: XaiCfgMap, f, id: str, raw_p: bool):
    if pairp(f):
        return xct_entry_struct(c, f, id)
    elif numberp(f):
        return (c, (xct_const(f) if al_truthy(raw_p) else xct_hconst_int(f)))
    elif al_equal(f, "p"):
        return (c, (xct_mk(None, 0, 0, None, True, None, None) if al_truthy(raw_p) else xct_fixnum_av(None)))
    elif al_equal(f, "x"):
        return (c, (xct_mk(True, 0, 0, None, True, None, None) if al_truthy(raw_p) else xct_fixnum_av(True)))
    elif al_equal(f, "P"):
        return xct_entry_av(c, "val", id, None)
    elif al_equal(f, "n"):
        return xct_entry_av(c, "i64fix", id, True)
    else:
        return xct_entry_av(c, ("str" if (al_equal(f, "s") or al_equal(f, "S")) else "i64vec"), id, (al_equal(f, "s") or al_equal(f, "v")))

# Build the entry argument list for parameter kinds against the secret index list: (values c avs).
def xct_entry_args_loop(c: XaiCfgMap, kinds: XaiStrList, i: int, idxs: list[Any], ovr: XctAmap, acc: list[Any]):
    if (kinds is None):
        return (c, reverse(acc))
    else:
        c2, av = xct_entry_arg(c, al_map_get_or(ovr, i, head(kinds)), i, xav_list_any_p((lambda j: al_bool(al_num_eq(j, i))), idxs))
        return xct_entry_args_loop(c2, tail(kinds), al_wrap((i + 1)), idxs, ovr, cons(av, acc))

# Fresh analysis context map shared by both levels.
def xct_new_ctx(declass: list[Any]) -> XaiCfgMap:
    c = {}
    c_2 = map_put(c, "store", {})
    c_3 = map_put(c_2, "sver", 0)
    c_4 = map_put(c_3, "viol", None)
    c_5 = map_put(c_4, "vseen", {})
    c_6 = map_put(c_5, "check", None)
    c_7 = map_put(c_6, "memo", {})
    c_8 = map_put(c_7, "rdone", {})
    c_9 = map_put(c_8, "inprog", {})
    c_10 = map_put(c_9, "nctx", {})
    c_11 = map_put(c_10, "mchg", None)
    c_12 = map_put(c_11, "dhdr", {})
    c_13 = map_put(c_12, "fld", {})
    return map_put(c_13, "declass", xav_build_set_loop(declass, {}))

# True when fname is named by a --ct-declassify entry (exact or module-suffix match).
def xct_declass_p(c: XaiCfgMap, fname: str) -> bool:
    return xav_list_any_p((lambda d: xct_name_match_p(fname, d)), map_keys(c.get("declass")))

# Parse the instruction forms of a block body into (values ok insts term err), the last form being the terminator.
def xct_parse_body(forms: Any, acc: list[Any]):
    if (forms is None):
        return (None, None, None, "block has no terminator")
    elif (not pairp(forms)):
        return (None, None, None, "malformed block body")
    elif (pairp(head(forms)) and al_equal(xav_air_id(head(head(forms))), "attrs")):
        return xct_parse_body(tail(forms), acc)
    else:
        ok, p, err = xav_air_parse_inst(head(forms))
        if (ok is None):
            return (None, None, None, err)
        elif (tail(forms) is None):
            if al_truthy(xav_air_term_op_p(nth(1, p))):
                return (True, reverse(acc), p, None)
            else:
                return (None, None, None, "block does not end in a terminator")
        else:
            return xct_parse_body(tail(forms), cons(p, acc))

# Parse one (block name (params) body...) form into (vec name param-names insts term) or an error string.
def xct_parse_block(b):
    if (not (pairp(b) and al_equal(xav_air_id(head(b)), "block") and (xav_list_len(b) >= 4))):
        return "malformed AIR block"
    else:
        okp, ps, errp = xav_air_parse_params_loop(nth(2, b), None)
        if (okp is None):
            return errp
        else:
            ok, insts, term, err = xct_parse_body(tail(tail(tail(b))), None)
            if (ok is None):
                return ("block " + str(nth(1, b)) + ": " + err)
            else:
                return [xav_air_id(nth(1, b)), xct_cars(ps, None), insts, term]

# Parse a (func name (params) -> (rets) [attrs] blocks...) form into (vec name params blocks blkmap) or an error.
def xct_parse_func(f):
    bforms = xav_list_fold(
        (lambda acc, x: (cons(x, acc) if (pairp(x) and al_equal(xav_air_id(head(x)), "block")) else acc)),
        None,
        tail(tail(tail(f)))
    )
    return xct_parse_blocks_loop(reverse(bforms), None, {}, xav_air_id(nth(1, f)), nth(2, f))

# Parse block forms in order into a function record.
def xct_parse_blocks_loop(bs: list[Any], acc: list[Any], bm: XaiCfgMap, name: str, params):
    if (bs is None):
        if (acc is None):
            return (name + ": function has no blocks")
        elif al_truthy(xct_ssa_err(reverse(acc))):
            return (name + ": " + xct_ssa_err(reverse(acc)))
        else:
            return [name, params, reverse(acc), bm]
    else:
        b = xct_parse_block(head(bs))
        if stringp(b):
            return (name + ": " + b)
        else:
            return xct_parse_blocks_loop(tail(bs), cons(b, acc), map_put(bm, al_at(b, 0), b), name, params)

# SSA precondition of the persistent identity map: every block parameter and instruction destination is defined
# once, and no name contains "@" or ":" (reserved for synthesized "root@+k" identities and map key prefixes).
# Returns the first error string, or nil.
def xct_ssa_err(blocks: list[Any]):
    return xct_ssa_names_err(xav_list_fold(
        (lambda acc, b: xav_list_fold(
            (lambda l, ins: append(xct_cars(nth(0, ins), None), l)),
            append(al_at(b, 1), acc),
            al_at(b, 2)
        )),
        None,
        blocks
    ), {})

# First duplicate or reserved-character name of names (seen holds the names already defined), or nil.
def xct_ssa_names_err(names: list[Any], seen: XctAmap):
    if (names is None):
        return None
    else:
        nm = str(head(names))
        if (nm in seen):
            return ("duplicate SSA definition of '" + nm + "' (CT check needs SSA)")
        elif ((string_find(nm, "@", 0) >= 0) or (string_find(nm, ":", 0) >= 0)):
            return ("value name '" + nm + "' contains a reserved character (@ or :)")
        else:
            return xct_ssa_names_err(tail(names), map_put(seen, nm, True))

# Index the funcs of an (air-module ...) form by name: (values ok fns-map ordered-names err).
def xct_index_funcs(forms: Any, m: XaiCfgMap, names: list[Any]):
    if (forms is None):
        return (True, m, reverse(names), None)
    elif (not pairp(forms)):
        return (None, None, None, "malformed AIR module")
    elif (pairp(head(forms)) and
        al_equal(xav_air_id(head(head(forms))), "func") and
        (xav_list_len(head(forms)) >= 3)):
        nm = xav_air_id(nth(1, head(forms)))
        return xct_index_funcs(tail(forms), map_put(m, nm, head(forms)), cons(nm, names))
    else:
        return xct_index_funcs(tail(forms), m, names)

# Resolve a requested function name against the ordered names: (values name-or-nil err).
def xct_resolve_name(names: list[Any], want: str):
    hits = xav_list_fold(
        (lambda acc, n: (cons(n, acc) if al_truthy(xct_name_match_p(n, want)) else acc)),
        None,
        names
    )
    if (hits is None):
        return (None, ("function not found: " + want))
    elif al_truthy(xav_list_any_p((lambda n: al_equal(n, want)), hits)):
        return (want, None)
    elif (tail(hits) is None):
        return (head(hits), None)
    else:
        return (None, ("ambiguous function name " + want + ": " + str(hits)))

# Abstract value of an operand in the current block: SSA names read the value map (nil = not yet computed).
def xct_opnd(c: XaiCfgMap, x):
    if symbolp(x):
        if ((x is None) or al_eq(x, True)):
            return xct_ptr_av("const", "obj")
        else:
            return xct_tag0_refine(c, str(x), c.get("vals").get(str(x)))
    elif (pairp(x) and al_equal(xav_air_id(head(x)), "i") and pairp(tail(x))):
        return xct_const(nth(1, x))
    elif (pairp(x) and al_equal(xav_air_id(head(x)), "f")):
        return xct_pub()
    elif numberp(x):
        return xct_const(x)
    else:
        return xct_pub()

# Value of SSA name n refined by dominating "t0:n" (tag-0 fixnum word), "fx:n" (0 <= n < 2^60), and "ub:n"
# (0 <= n < 2^16) branch facts for public pure scalars. Secret values and pointers are never narrowed by range facts.
def xct_tag0_refine(c: XaiCfgMap, n: str, v):
    if (v is None):
        return v
    else:
        f = c.get("facts")
        vn = al_map_get_or(c.get("loc"), n, n)
        v1 = (
            (
                lambda r:
                    xct_with_po((xct_with_nn(r) if al_truthy(xct_nn(v)) else r), xct_po(v))
            )(xct_mk(xct_s(v), (xct_kz(v) | 7), (xct_ko(v) & 65528), xct_hz(v), xct_fx(v), xct_rs(v), xct_so(v)))
            if (("t0:" + n) in f)
            else v
        )
        v2 = (
            xct_with_nn(map_put(v1, 4, True))
            if ((not al_truthy(xct_s(v1))) and
                al_truthy(xct_scalar_p(v1)) and
                ((("fx:" + n) in f) or (("fx:" + vn) in f)))
            else v1
        )
        if ((not al_truthy(xct_s(v2))) and
            al_truthy(xct_nn(v2)) and
            al_truthy(xct_scalar_p(v2)) and
            ((("ub:" + n) in f) or (("ub:" + vn) in f))):
            return xct_with_nn(xct_mk(None, xct_kz(v2), xct_ko(v2), True, True, None, None))
        else:
            return v2

# Identity of an operand: its block-local alias (an "al:" cdefs entry valid only under this block's abstract state),
# else its SSA-wide alias recorded by xct-loc-alias, else its own name.
def xct_vn(c: XaiCfgMap, x):
    if (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        return al_map_get_or(c.get("cdefs"), ("al:" + str(x)), al_map_get_or(c.get("loc"), str(x), str(x)))
    else:
        return None

# True when operand x's identity is block-local (derived from the current abstract state, not from SSA structure).
def xct_vn_local_p(c: XaiCfgMap, x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_bool((("al:" + str(x)) in c.get("cdefs")))))

# Join av into SSA value name, flagging a change.
def xct_def(c: XaiCfgMap, name: str, av) -> XaiCfgMap:
    old = c.get("vals").get(name)
    nv = xct_join(old, av)
    if ((not (old is None)) and al_truthy(xct_same_p(old, nv))):
        return c
    else:
        return map_put(map_put(c, "vals", map_put(c.get("vals"), name, nv)), "chg", True)

# Define every destination of an instruction with the same abstract value.
def xct_def_dsts(c: XaiCfgMap, dsts: list[Any], av) -> XaiCfgMap:
    if ((dsts is None) or (av is None)):
        return c
    else:
        return xct_def_dsts(xct_def(c, head(head(dsts)), av), tail(dsts), av)

# Record an identity fact name == vn: SSA-wide in "loc" (it persists across blocks and fixpoint passes, so it may
# only follow from SSA structure), or block-local in "cdefs" when local-p (it depends on the current abstract state).
def xct_loc_alias(c: XaiCfgMap, name: str, vn, local_p: bool) -> XaiCfgMap:
    if (vn is None):
        return c
    elif al_truthy(local_p):
        return map_put(c, "cdefs", map_put(c.get("cdefs"), ("al:" + name), vn))
    else:
        return map_put(c, "loc", map_put(c.get("loc"), name, vn))

# Location string for violation messages.
def xct_where(c: XaiCfgMap) -> str:
    return ("[A] " + c.get("fn") + ": block " + c.get("blk"))

# True when all operand values are computed.
def xct_all_p(avs: list[Any]) -> bool:
    return xav_list_all_p((lambda v: al_bool((not (v is None)))), avs)

# Operand values of a list of operand forms.
def xct_opnds(c: XaiCfgMap, xs: list[Any]) -> list[Any]:
    return reverse(xav_list_fold((lambda acc, x: cons(xct_opnd(c, x), acc)), None, xs))

# The cars of a list of pairs, in order.
def xct_cars(xs: list[Any], acc: list[Any]) -> list[Any]:
    if (xs is None):
        return reverse(acc)
    else:
        return xct_cars(tail(xs), cons(head(head(xs)), acc))

# Last element of a list (nil when empty).
def xct_last(xs):
    if (xs is None):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return xct_last(tail(xs))

# The integer of an (i N) operand, or nil.
def xct_imm(x):
    if (pairp(x) and
        al_equal(xav_air_id(head(x)), "i") and
        pairp(tail(x)) and
        al_truthy(xct_fix_p(nth(1, x)))):
        return nth(1, x)
    else:
        return None

# The type name of a (type T) operand, or "i64".
def xct_type_of(x) -> str:
    if (pairp(x) and al_equal(xav_air_id(head(x)), "type") and pairp(tail(x))):
        return xav_air_type_str(nth(1, x))
    else:
        return "i64"

# Loaded value for type ty with region taint s and content range flag fx. Signed sub-64-bit loads (i8/i16/i32)
# sign-extend into 64-bit registers (fx = t, no hz/nn); f32/f64 loads carry arbitrary float bits (no zext/fx).
def xct_loaded(ty: str, s, fx):
    w = xct_ty_width(ty)
    if (al_equal(ty, "val") or al_equal(ty, "ptr")):
        return xct_mk(s, 0, 0, None, None, xct_unk_rs(), None)
    elif (al_equal(ty, "f32") or al_equal(ty, "f64")):
        return xct_mk(s, 0, 0, None, None, None, None)
    elif (al_equal(ty, "i8") or al_equal(ty, "i16") or al_equal(ty, "i32")):
        return xct_mk(s, 0, 0, None, True, None, None)
    elif (w < 64):
        return xct_zext(xct_mk(s, 0, 0, None, None, None, None), w)
    elif (al_equal(ty, "i64") or al_equal(ty, "u64")):
        return xct_mk(s, 0, 0, None, fx, None, None)
    else:
        return xct_mk(s, 0, 0, None, None, None, None)

# Operand forms of a memory op as (base idx scale disp val) following xa_irv_air.aln: l.load* / l.store* are
# ((type T) base off [val]) with off an immediate or a dynamic SSA offset, l.loadx is ((type T) base idx scale
# [disp]), l.storex is ((type T) base idx scale [disp] val) and l.store.wb is ([(type val)] base off val).
def xct_mem_shape(op: str, args: list[Any]) -> list[Any]:
    typed = (pairp(head(args)) and al_equal(xav_air_id(head(head(args))), "type"))
    rem = (args if (al_equal(op, "l.store.wb") and (not al_truthy(typed))) else tail(args))
    n = xav_list_len(rem)
    if al_equal(op, "l.loadx"):
        return [nth(0, rem), nth(1, rem), nth(2, rem), nth(3, rem), None]
    elif al_equal(op, "l.storex"):
        return [
            nth(0, rem),
            nth(1, rem),
            nth(2, rem),
            (nth(3, rem) if (n > 4) else None),
            nth(al_wrap((n - 1)), rem)
        ]
    else:
        return [nth(0, rem), None, None, nth(1, rem), nth(2, rem)]

# Displacement of a memory operand: 0 when absent, the immediate, or nil for a dynamic offset (unknown position).
def xct_disp_of(x):
    if (x is None):
        return 0
    elif al_truthy(xct_imm(x)):
        return xct_imm(x)
    else:
        return None

# Abstract value of a memory op's dynamic offset/displacement operand (public constant when absent or immediate).
def xct_disp_av(c: XaiCfgMap, x):
    if ((x is None) or al_truthy(xct_imm(x))):
        return xct_const(0)
    else:
        return xct_opnd(c, x)

# Address sink checks shared by loads and stores: secret base, index or dynamic offset leak the address.
def xct_addr_check(c: XaiCfgMap, op: str, base, idx, dav) -> XaiCfgMap:
    c1 = (
        xct_viol(c, (xct_where(c) + ": secret base address in " + op))
        if al_truthy(xct_s(base))
        else c
    )
    c2 = (
        xct_viol(c1, (xct_where(c) + ": secret index in " + op + " (secret table lookup)"))
        if al_truthy(xct_s(idx))
        else c1
    )
    if al_truthy(xct_s(dav)):
        return xct_viol(c2, (xct_where(c) + ": secret address offset in " + op + " (secret table lookup)"))
    else:
        return c2

# Known fixnum byte scale of l.loadx/l.storex (immediate or fully-known constant SSA value), or nil when dynamic.
def xct_idx_scale(sc_op, scav):
    ki = xct_imm(sc_op)
    if (not (ki is None)):
        return ki
    elif ((not (scav is None)) and al_truthy(xct_known_p(scav))):
        return xct_ko(scav)
    else:
        return None

# True when non-negative index idx (proven by nn0) scaled by byte multiplier sc cannot wrap signed 64-bit arithmetic:
# scale 0 or 1 never wraps; larger positive scales require a pure scalar with a proven upper bound below 2^63 / sc.
def xct_scaled_idx_nn_p(idx, nn0: bool, sc) -> bool:
    if ((not al_truthy(nn0)) or (not al_truthy(fixnump(sc))) or (sc < 0)):
        return None
    elif (sc <= 1):
        return True
    elif (not al_truthy(xct_scalar_p(idx))):
        return None
    elif (al_truthy(xct_hz(idx)) and (sc <= 65536)):
        return True
    elif (al_truthy(xct_sm(idx)) and (sc <= 32)):
        return True
    elif (al_truthy(xct_fx(idx)) and (sc <= 8)):
        return True
    else:
        return None

# Transfer and sink checks for l.load / l.loadx and their ordered variants.
def xct_eval_load(c: XaiCfgMap, op: str, dsts: list[Any], args: list[Any]):
    sh = xct_mem_shape(op, args)
    indexed = al_equal(op, "l.loadx")
    ty = xct_type_of(nth(0, args))
    base = xct_opnd(c, nth(0, sh))
    idx = (xct_opnd(c, nth(1, sh)) if al_truthy(indexed) else xct_const(0))
    scav = (xct_opnd(c, nth(2, sh)) if al_truthy(indexed) else xct_const(1))
    dav = xct_disp_av(c, nth(3, sh))
    if (not al_truthy(xct_all_p([base, idx, scav, dav]))):
        return c
    else:
        c2a = xct_addr_check(c, op, base, idx, dav)
        c2 = (
            xct_viol(c2a, (xct_where(c2a) + ": secret scale in " + op + " (secret table lookup)"))
            if (al_truthy(indexed) and al_truthy(xct_s(scav)))
            else c2a
        )
        idx_nn = (
            xct_scaled_idx_nn_p(idx, xct_idx_nn_p(c, nth(1, sh), idx), xct_idx_scale(nth(2, sh), scav))
            if al_truthy(indexed)
            else None
        )
        orel = xct_orel_w(xct_objrel(base, xct_disp_of(nth(3, sh)), indexed, idx_nn), (al_wrap((xct_ty_width(ty) + 7)) >> 3))
        s, fx = xct_rg_read_word(c2, xct_base_ids(base), orel, (0 if al_truthy(indexed) else (al_wrap((xct_ty_width(ty) + 7)) >> 3)))
        v = xct_loaded(ty, s, fx)
        fv = (
            None
            if (al_truthy(indexed) or (not al_truthy(xct_word_ty_p(ty))))
            else xct_fld_load(c2, xct_base_ids(base), orel, 8)
        )
        return xct_def_dsts(c2, dsts, (fv if (not (fv is None)) else (xct_meta_av(v, orel) if ((not al_truthy(indexed)) and
            (al_equal(ty, "i64") or al_equal(ty, "u64")) and
            al_truthy(xct_meta_load_p(c2, base, orel, 8))) else v)))

# True for the integer and pointer word types whose loads may read an exact field slot back.
def xct_word_ty_p(ty: str) -> bool:
    return (al_equal(ty, "i64") or (al_equal(ty, "u64") or (al_equal(ty, "val") or al_equal(ty, "ptr"))))

# True when an index operand (or its block-local alias) is proven non-negative by its value or a dominating bounds check.
def xct_idx_nn_p(c: XaiCfgMap, x, idx) -> bool:
    vn = xct_vn(c, x)
    return al_or(
        xct_nn(idx),
        lambda: (
            True
            if (symbolp(x) and (not (x is None)) and (str(x) in c.get("facts")))
            else ((True if (vn in c.get("facts")) else xct_off_nn_p(c, vn)) if (not (vn is None)) else None)
        )
    )

# Transfer and sink checks for l.store / l.storex / l.store.wb and ordered variants.
def xct_eval_store(c: XaiCfgMap, op: str, args: list[Any]):
    sh = xct_mem_shape(op, args)
    indexed = al_equal(op, "l.storex")
    ty = ("val" if al_equal(op, "l.store.wb") else xct_type_of(nth(0, args)))
    base = xct_opnd(c, nth(0, sh))
    idx = (xct_opnd(c, nth(1, sh)) if al_truthy(indexed) else xct_const(0))
    scav = (xct_opnd(c, nth(2, sh)) if al_truthy(indexed) else xct_const(1))
    dav = xct_disp_av(c, nth(3, sh))
    val = (None if (nth(4, sh) is None) else xct_opnd(c, nth(4, sh)))
    if (nth(4, sh) is None):
        return xct_viol(c, (xct_where(c) + ": malformed " + op + " (no stored value)"))
    elif (not al_truthy(xct_all_p([base, idx, scav, dav, val]))):
        return c
    else:
        c2a = xct_addr_check(c, op, base, idx, dav)
        c2 = (
            xct_viol(c2a, (xct_where(c2a) + ": secret scale in " + op + " (secret table lookup)"))
            if (al_truthy(indexed) and al_truthy(xct_s(scav)))
            else c2a
        )
        fx = (xct_fx(val) if al_equal(ty, "i64") else None)
        w = (al_wrap((xct_ty_width(ty) + 7)) >> 3)
        idx_nn = (
            xct_scaled_idx_nn_p(idx, xct_idx_nn_p(c, nth(1, sh), idx), xct_idx_scale(nth(2, sh), scav))
            if al_truthy(indexed)
            else None
        )
        orel = xct_orel_w(xct_objrel(base, xct_disp_of(nth(3, sh)), indexed, idx_nn), w)
        return xct_heap_store(c2, xct_base_ids(base), orel, (0 if (al_truthy(indexed) or (not al_truthy(xct_word_ty_p(ty)))) else w), val, xct_store_taint(c2, val), fx)

# True when v is secret or a pointer to anything secret: the taint of the data a store exposes, which the thread
# control block sinks check (a frame address is public there only as the multi-value marker, xcb-tc-store-check).
def xct_reach_taint(c: XaiCfgMap, v) -> bool:
    return (
        True
        if (not (xct_s(v) is None))
        else (xct_reach_secret_p(c, v) if (not (xct_rs(v) is None)) else None)
    )

# Taint a store joins into the target regions: xct-reach-taint, or secret for a stack address or a pointer that may
# reach the thread control block (pointees of stored pointers are not tracked, and a partial, indexed or raw reload
# drops a frame offset or the "tcb" attribution, after which xor with another pointer re-attributes it, so loads and
# stores through the reloaded pointer must stay secret; compiled code stores neither into the heap or a global).
def xct_store_taint(c: XaiCfgMap, v) -> bool:
    return al_or(
        xct_reach_taint(c, v),
        lambda: (
            al_bool((not (xct_so(v) is None))) or
            (al_bool((not (xct_rs(v) is None))) and al_bool(("tcb" in xct_rs(v))))
        )
    )

# Shift transfer: 64-bit constants (count reduced mod 64 per AIR/ISA semantics) keep known bits and the
# block-local shl/sar identity, plus non-wrapping public pure-scalar shl-3 metadata for UB back-propagation.
# Narrow results can sign-extend, so keep only their taint. Secret variable counts remain sinks.
def xct_eval_shift(c: XaiCfgMap, op: str, dst: str, args: list[Any]):
    a = xct_opnd(c, nth(0, args))
    ki = xct_imm(nth(1, args))
    k = (None if (ki is None) else (ki & 63))
    cnt = xct_opnd(c, nth(1, args))
    narrow = al_bool((xct_ty_width(al_map_get_or(c.get("tys"), dst, "i64")) < 64))
    if (not al_truthy(xct_all_p([a, cnt]))):
        return c
    elif (k is None):
        r0 = xct_data([a, cnt])
        r = (
            map_put(r0, 4, True)
            if ((not al_truthy(narrow)) and al_equal(op, "l.sar") and al_truthy(xct_fx(a)))
            else r0
        )
        return xct_def((
            xct_viol(c, (xct_where(c) + ": secret variable shift count in " + op))
            if al_truthy(xct_s(cnt))
            else c
        ), dst, r)
    elif al_truthy(narrow):
        return xct_def(c, dst, xct_data([a, cnt]))
    elif al_equal(op, "l.shl"):
        x0 = nth(0, args)
        c1 = (
            map_put(c, "cdefs", map_put(c.get("cdefs"), ("sh3:" + dst), xct_vn(c, x0)))
            if (al_num_eq(k, 3) and al_truthy(xct_fx(a)))
            else c
        )
        c2 = (
            map_put(c1, "cdefs", map_put(c1.get("cdefs"), ("sh3u:" + dst), [str(x0), xct_vn(c, x0)]))
            if (al_num_eq(k, 3) and
                symbolp(x0) and
                (not (x0 is None)) and
                (not al_eq(x0, True)) and
                (not al_truthy(xct_s(a))) and
                al_truthy(xct_scalar_p(a)) and
                al_truthy(xct_nn(a)) and
                al_truthy(xct_fx(a)))
            else c1
        )
        return xct_def(c2, dst, xct_shl_k(a, k))
    else:
        src = xct_vn(c, nth(0, args))
        orig = (
            c.get("cdefs").get(("sh3:" + src))
            if (al_equal(op, "l.sar") and al_num_eq(k, 3) and (not (src is None)))
            else None
        )
        c1 = (c if (orig is None) else xct_loc_alias(c, dst, orig, True))
        return xct_def(c1, dst, xct_shr_k(a, k, al_equal(op, "l.sar")))

# Abstract sum a + b for 64-bit pure scalars, non-negative when one operand (or its block-local alias) is non-negative
# and below a constant (a "ub:" branch fact) and the other is a known constant below 2^16: their sum cannot wrap.
def xct_add_nn(c: XaiCfgMap, xa, a, xb, b):
    r = xct_addsub(a, b, None)
    ub_p = (lambda x, v: (
        lambda vn:
            (
                (
                    al_bool((not al_truthy(xct_s(v)))) and
                    (
                        (symbolp(x) and (al_bool((not (x is None))) and al_bool((("ub:" + str(x)) in c.get("facts"))))) or
                        (al_bool((not (vn is None))) and al_bool((("ub:" + vn) in c.get("facts"))))
                    )
                )
                if al_truthy(xct_nn(v))
                else None
            )
    )(xct_vn(c, x)))
    if (al_truthy(xct_scalar_p(a)) and
        al_truthy(xct_scalar_p(b)) and
        ((al_truthy(ub_p(xa, a)) and al_truthy(xct_known_p(b)) and al_truthy(xct_nn(b))) or
            (al_truthy(ub_p(xb, b)) and al_truthy(xct_known_p(a)) and al_truthy(xct_nn(a))))):
        return xct_with_nn(r)
    else:
        return r

# Record dst = x + k (k negated for sub, offsets of offsets folded) for a constant k as the identity "root@+k", with
# "o:root@+k" -> (root . k), so recomputed offsets of one SSA value share facts (both sides wrap identically).
def xct_off_alias(c: XaiCfgMap, dst: str, x, y, sub_p: bool) -> XaiCfgMap:
    k = xct_imm(y)
    vn = xct_vn(c, x)
    o = (None if (vn is None) else c.get("loc").get(("o:" + vn)))
    k2 = (
        0
        if (k is None)
        else al_wrap(((0 if (o is None) else tail(o)) + (al_wrap((0 - k)) if al_truthy(sub_p) else k)))
    )
    if ((k is None) or (vn is None) or (k2 > 4294967296) or (k2 < -4294967296)):
        return c
    elif al_num_eq(k2, 0):
        return xct_loc_alias(c, dst, (vn if (o is None) else head(o)), xct_vn_local_p(c, x))
    else:
        root = (vn if (o is None) else head(o))
        nv = (root + "@+" + str(k2))
        c1 = xct_loc_alias(c, dst, nv, xct_vn_local_p(c, x))
        return map_put(c1, "loc", map_put(c1.get("loc"), ("o:" + nv), cons(root, k2)))

# True when identity vn = root + k lies between two offsets of root proven non-negative, root + lo and root + hi with
# lo <= k <= hi: a = root + lo and a + (hi - lo) are both in [0, 2^63) with hi - lo < 2^33, so a + (k - lo) is too.
def xct_off_nn_p(c: XaiCfgMap, vn: str) -> bool:
    loc = c.get("loc")
    o = loc.get(("o:" + vn))
    root = (vn if (o is None) else head(o))
    k = (0 if (o is None) else tail(o))
    lh = xav_list_fold(
        (lambda acc, fk: (
            lambda fv:
                (
                    lambda fo:
                        (
                            lambda kk:
                                (
                                    acc
                                    if (kk is None)
                                    else [al_or(head(acc), lambda: al_bool((kk <= k))), al_or(nth(1, acc), lambda: al_bool((kk >= k)))]
                                )
                        )(((tail(fo) if al_equal(head(fo), root) else None) if (not (fo is None)) else (0 if al_equal(fv, root) else None)))
                )(loc.get(("o:" + fv)))
        )(al_map_get_or(loc, fk, fk))),
        [None, None],
        map_keys(c.get("facts"))
    )
    return (nth(1, lh) if al_truthy(head(lh)) else None)

# Binary arithmetic/logic transfer (add, sub, mul, and, or, xor; divisions and dynamic rotr32 counts are sinks on secrets).
# Sub-64-bit integer results wrap and sign-extend to destination width, so fail closed on narrow widths.
def xct_eval_binop(c: XaiCfgMap, op: str, dst: str, args: list[Any]):
    a = xct_opnd(c, nth(0, args))
    b = xct_opnd(c, nth(1, args))
    narrow = al_bool((xct_ty_width(al_map_get_or(c.get("tys"), dst, "i64")) < 64))
    if (not al_truthy(xct_all_p([a, b]))):
        return c
    elif (al_equal(op, "l.add") or al_equal(op, "l.ptr.add")):
        if al_truthy(narrow):
            return xct_def(c, dst, xct_data([a, b]))
        else:
            return xct_def(xct_off_alias(c, dst, nth(0, args), nth(1, args), None), dst, xct_add_nn(c, nth(0, args), a, nth(1, args), b))
    elif al_equal(op, "l.sub"):
        if al_truthy(narrow):
            return xct_def(c, dst, xct_data([a, b]))
        else:
            return xct_def(xct_off_alias(c, dst, nth(0, args), nth(1, args), True), dst, xct_addsub(a, b, True))
    elif al_equal(op, "l.mul"):
        return xct_def(c, dst, (xct_data([a, b]) if al_truthy(narrow) else xct_mul(a, b)))
    elif al_equal(op, "l.and"):
        if al_truthy(narrow):
            return xct_def(c, dst, xct_data([a, b]))
        else:
            return xct_def((
                map_put(c, "cdefs", map_put(c.get("cdefs"), ("t7:" + dst), str(nth(0, args))))
                if (symbolp(nth(0, args)) and
                    (not (nth(0, args) is None)) and
                    al_truthy(xct_known_p(b)) and
                    al_num_eq(xct_ko(b), 7))
                else c
            ), dst, xct_and(a, b))
    elif al_equal(op, "l.or"):
        return xct_def(c, dst, (xct_data([a, b]) if al_truthy(narrow) else xct_or(a, b)))
    elif al_equal(op, "l.xor"):
        return xct_def(c, dst, (xct_data([a, b]) if al_truthy(narrow) else xct_xor(a, b)))
    elif (al_equal(op, "l.rotr32") and (xct_imm(nth(1, args)) is None) and al_truthy(xct_s(b))):
        return xct_def(xct_viol(c, (xct_where(c) + ": secret variable shift count in " + op)), dst, xct_data([a, b]))
    elif (al_equal(op, "l.sdiv") or
        al_equal(op, "l.udiv") or
        al_equal(op, "l.srem") or
        al_equal(op, "l.urem")):
        return xct_def((
            xct_viol(c, (xct_where(c) + ": secret operand to variable-latency " + op))
            if (al_truthy(xct_s(a)) or al_truthy(xct_s(b)))
            else c
        ), dst, xct_data([a, b]))
    else:
        return xct_def(c, dst, xct_data([a, b]))

# Comparison transfer with block-local identity (the fixnum range check (sar (shl x 3) 3) == x is decided).
def xct_eval_cmp(c: XaiCfgMap, op: str, dst: str, args: list[Any]):
    a = xct_opnd(c, nth(0, args))
    b = xct_opnd(c, nth(1, args))
    va = xct_vn(c, nth(0, args))
    vb = xct_vn(c, nth(1, args))
    if (not al_truthy(xct_all_p([a, b]))):
        return c
    else:
        same = (al_bool((not (va is None))) and al_equal(va, vb))
        c1 = (
            map_put(c, "cdefs", map_put(c.get("cdefs"), dst, [al_sub(op, 2, al_len(op)), str(nth(0, args)), b, va, a]))
            if (symbolp(nth(0, args)) and (not (nth(0, args) is None)))
            else c
        )
        return xct_def(c1, dst, xct_bool_av(xct_cmp_decide(al_sub(op, 2, al_len(op)), a, b, same), a, b))

# Copy-like and conversion transfers (val.bits, fix.word, refine, addr, bitcast, tag, zext/sext/trunc, unary ops).
# Sub-64-bit l.trunc, narrow l.not, narrow l.bitcast, and non-widening narrow l.zext sign-extend, so fail closed.
# l.fix.word without tag0 lowers to and -8 (clearing low 3 bits without aliasing), and l.tag lowers as p + tg.
def xct_eval_unop(c: XaiCfgMap, op: str, dst: str, args: list[Any], cls):
    if (args is None):
        return xct_viol(c, (xct_where(c) + ": malformed " + op + " (no operand)"))
    else:
        last_p = (
            al_equal(op, "l.zext") or
            (al_equal(op, "l.sext") or (al_equal(op, "l.trunc") or al_equal(op, "l.bitcast")))
        )
        src_op = (xct_last(args) if al_truthy(last_p) else head(args))
        a = xct_opnd(c, src_op)
        dty = al_map_get_or(c.get("tys"), dst, "i64")
        dw = xct_ty_width(dty)
        narrow = al_bool((dw < 64))
        if (a is None):
            return c
        elif (al_equal(op, "l.val.bits") or
            al_equal(op, "h.refine") or
            al_equal(op, "l.i64.to.ptr") or
            al_equal(op, "l.ptr.to.i64")):
            return xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a)
        elif al_equal(op, "l.fix.word"):
            if (al_truthy(xct_fixnum_p(a)) or al_truthy(xav_air_clauses_has_attr_p(cls, "tag0"))):
                return xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a)
            else:
                pa = xct_po(a)
                npo = (al_wrap((pa - (pa & 7))) if (numberp(pa) and (pa >= 0)) else None)
                r = xct_mk(xct_s(a), (xct_kz(a) | 7), (xct_ko(a) & 65528), xct_hz(a), xct_fx(a), xct_mem_rs(a), None)
                return xct_def(c, dst, xct_with_po((xct_with_nn(r) if al_truthy(xct_nn(a)) else r), npo))
        elif al_equal(op, "l.addr"):
            pa = xct_po(a)
            npo = (al_wrap((pa - (pa & 7))) if (numberp(pa) and (pa >= 0)) else None)
            r = xct_mk(xct_s(a), (xct_kz(a) | 7), (xct_ko(a) & 65528), xct_hz(a), xct_fx(a), xct_mem_rs(a), None)
            return xct_def(c, dst, xct_with_po((xct_with_nn(r) if al_truthy(xct_nn(a)) else r), npo))
        elif al_equal(op, "l.bitcast"):
            tw = (xct_ty_width(xct_type_of(head(args))) if (pairp(tail(args)) and pairp(head(args))) else 64)
            if (al_truthy(narrow) or (tw < 64) or al_equal(dty, "f64") or al_equal(dty, "f32")):
                return xct_def(c, dst, xct_data([a]))
            else:
                return xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a)
        elif al_equal(op, "l.tag"):
            tg = (xct_imm(nth(1, args)) if al_num_eq(xav_list_len(args), 2) else None)
            if ((tg is None) or (tg < 1) or (tg > 6)):
                return xct_def(xct_viol(c, (xct_where(c) + ": invalid l.tag immediate (expected tag in 1..6, fail closed)")), dst, xct_top())
            elif al_num_eq((xct_kz(a) & 7), 7):
                return xct_def(c, dst, xct_with_po(xct_mk(xct_s(a), ((xct_kz(a) & 65528) | (tg ^ 7)), ((xct_ko(a) & 65528) | tg), xct_hz(a), None, xct_mem_rs(a), None), xct_po_add(xct_po(a), tg)))
            else:
                r = xct_addsub(a, xct_const(tg), None)
                return xct_def(c, dst, xct_with_rs(r, xct_mem_rs(r), None))
        elif al_equal(op, "l.zext"):
            sw = xct_ty_width(al_map_get_or(c.get("tys"), str(src_op), "i64"))
            return xct_def(c, dst, (xct_data([a]) if (al_truthy(narrow) and (sw >= dw)) else xct_zext(a, sw)))
        elif al_equal(op, "l.trunc"):
            return xct_def(c, dst, xct_data([a]))
        elif al_equal(op, "l.not"):
            return xct_def(c, dst, (xct_data([a]) if al_truthy(narrow) else xct_not(a)))
        else:
            return xct_def(c, dst, xct_data([a]))

# l.select is the constant-time conditional move: the result joins both arms and the condition taint.
def xct_eval_select(c: XaiCfgMap, dst: str, args: list[Any]):
    cc = xct_opnd(c, nth(0, args))
    a = xct_opnd(c, nth(1, args))
    b = xct_opnd(c, nth(2, args))
    if (not al_truthy(xct_all_p([cc, a, b]))):
        return c
    elif al_num_eq(xct_b1_decide(cc), 1):
        return xct_def(c, dst, a)
    elif al_num_eq(xct_b1_decide(cc), 0):
        return xct_def(c, dst, b)
    else:
        j = xct_join(a, b)
        return xct_def(c, dst, xct_with_s(j, al_or(xct_s(j), lambda: xct_s(cc))))

# Allocation transfer: a public size gives a fresh region per site (header taint joined region-wide and into slot 0);
# a secret size is a sink.
def xct_eval_alloc(c: XaiCfgMap, op: str, dst: str, args: list[Any]):
    sz = xct_opnd(c, nth(0, args))
    site = (c.get("fn") + "@" + dst)
    if (sz is None):
        return c
    else:
        c1 = (
            xct_viol(c, (xct_where(c) + ": secret allocation size in " + op))
            if al_truthy(xct_s(sz))
            else c
        )
        if al_equal(op, "l.alloc.fill"):
            return xct_eval_alloc_fill(c1, dst, site, args)
        else:
            hdr = xct_opnd(c1, nth(1, args))
            if (hdr is None):
                return c1
            else:
                return xct_def(xct_fld_put(xct_fld_init(xct_rg_put(c1, site, xct_store_taint(c1, hdr), None, None, "obj"), site, {}), site, 0, hdr), dst, xct_with_po(xct_mk(None, 7, 0, None, None, map_put({}, site, True), None), 0))

# l.alloc.fill N HDR v: the header word carries HDR's taint and every content word holds v.
def xct_eval_alloc_fill(c: XaiCfgMap, dst: str, site: str, args: list[Any]) -> XaiCfgMap:
    hdr = xct_opnd(c, nth(1, args))
    v = xct_opnd(c, nth(2, args))
    if (not al_truthy(xct_all_p([hdr, v]))):
        return c
    else:
        return xct_def(xct_rg_put(c, site, xct_s(hdr), xct_store_taint(c, v), None, "obj"), dst, xct_with_po(xct_mk(None, 7, 0, None, None, map_put({}, site, True), None), 0))

# Floating-point and conversion ops: data flow on public operands, a sink on secret ones (variable latency).
def xct_eval_float(c: XaiCfgMap, op: str, dsts: list[Any], args: list[Any]):
    avs = xct_opnds(c, xav_list_fold(
        (lambda acc, x: (acc if (pairp(x) and al_equal(xav_air_id(head(x)), "type")) else cons(x, acc))),
        None,
        args
    ))
    if (not al_truthy(xct_all_p(avs))):
        return c
    else:
        r = xct_data(avs)
        return xct_def_dsts((
            xct_viol(c, (xct_where(c) + ": secret operand to floating-point " + op))
            if al_truthy(xct_s(r))
            else c
        ), dsts, r)

# Op-name predicates used by the instruction dispatcher.
def xct_load_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.load") or
        (
            al_equal(op, "l.loadx") or
            (
                al_equal(op, "l.load.imm") or
                (al_equal(op, "l.load.vol") or (al_equal(op, "l.load.acq") or al_equal(op, "l.load.sc")))
            )
        )
    )

# Store ops handled by xct-eval-store.
def xct_store_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.store") or
        (
            al_equal(op, "l.storex") or
            (al_equal(op, "l.store.wb") or (al_equal(op, "l.store.rel") or al_equal(op, "l.store.sc")))
        )
    )

# Comparison ops handled by xct-eval-cmp.
def xct_cmp_op_p(op: str) -> bool:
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

# Floating-point ops handled by xct-eval-float.
def xct_float_op_p(op: str) -> bool:
    return (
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
                                                            al_equal(op, "l.cvt.i64.f64") or
                                                            (
                                                                al_equal(op, "l.cvt.f64.i64") or
                                                                (al_equal(op, "l.cvt.f32.f64") or al_equal(op, "l.cvt.f64.f32"))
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

# Data-flow-only unary ops handled by xct-eval-unop.
def xct_unop_p(op: str) -> bool:
    return (
        al_equal(op, "l.val.bits") or
        (
            al_equal(op, "l.fix.word") or
            (
                al_equal(op, "h.refine") or
                (
                    al_equal(op, "l.addr") or
                    (
                        al_equal(op, "l.bitcast") or
                        (
                            al_equal(op, "l.i64.to.ptr") or
                            (
                                al_equal(op, "l.ptr.to.i64") or
                                (
                                    al_equal(op, "l.tag") or
                                    (
                                        al_equal(op, "l.zext") or
                                        (
                                            al_equal(op, "l.sext") or
                                            (
                                                al_equal(op, "l.trunc") or
                                                (
                                                    al_equal(op, "l.not") or
                                                    (
                                                        al_equal(op, "l.neg") or
                                                        (
                                                            al_equal(op, "l.popcnt") or
                                                            (al_equal(op, "l.clz") or (al_equal(op, "l.ctz") or al_equal(op, "l.bswap")))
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

# Binary ops handled by xct-eval-binop.
def xct_binop_p(op: str) -> bool:
    return (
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
                                al_equal(op, "l.sdiv") or
                                (
                                    al_equal(op, "l.udiv") or
                                    (
                                        al_equal(op, "l.srem") or
                                        (
                                            al_equal(op, "l.urem") or
                                            (
                                                al_equal(op, "l.mulh") or
                                                (
                                                    al_equal(op, "l.umulh") or
                                                    (
                                                        al_equal(op, "l.rotr32") or
                                                        (
                                                            al_equal(op, "l.ptr.add") or
                                                            (
                                                                al_equal(op, "l.add.ovf") or
                                                                (
                                                                    al_equal(op, "l.sub.ovf") or
                                                                    (al_equal(op, "l.mul.ovf") or (al_equal(op, "l.add.c") or al_equal(op, "l.sub.c")))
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

# h.const transfer: a fixnum literal n is the public tagged word 8n (a public tagged fixnum with unknown high bits
# when 8n leaves the 61-bit range), a BigInt literal is a public pointer of unknown tag, and data/symbols/t/nil are
# public pointers into constant data.
def xct_eval_hconst(c: XaiCfgMap, dst: str, args: list[Any]):
    x = head(args)
    return xct_def(c, dst, (xct_hconst_int(nth(1, x)) if (pairp(x) and al_equal(xav_air_id(head(x)), "i")) else (xct_ptr_av("cstr", "str") if (pairp(x) and al_equal(xav_air_id(head(x)), "str")) else xct_ptr_av("const", "obj"))))

# Abstract value of the h.const integer literal n (the tagged word 8n of a fixnum, else a BigInt pointer).
def xct_hconst_int(n):
    if (not al_truthy(xct_fix_p(n))):
        return xct_ptr_av("const", "obj")
    elif al_truthy(xct_fix_p((n * 8))):
        return xct_const((n * 8))
    else:
        return xct_mk(None, 7, 0, None, None, None, None)

# Evaluate one parsed AIR-L instruction (list dsts op args clauses); unmodeled ops fail closed.
def xct_eval_inst(c: XaiCfgMap, ins) -> XaiCfgMap:
    dsts = nth(0, ins)
    op = nth(1, ins)
    args = nth(2, ins)
    dst = ("" if (dsts is None) else head(head(dsts)))
    c_2 = (c if (dsts is None) else map_put(c, "tys", map_put(c.get("tys"), dst, tail(head(dsts)))))
    if al_equal(op, "h.const"):
        return xct_eval_hconst(c_2, dst, args)
    elif al_truthy(xct_load_op_p(op)):
        return xct_eval_load(c_2, op, dsts, args)
    elif al_truthy(xct_store_op_p(op)):
        return xct_eval_store(c_2, op, args)
    elif (al_equal(op, "l.shl") or al_equal(op, "l.shr") or al_equal(op, "l.sar")):
        return xct_eval_shift(c_2, op, dst, args)
    elif al_truthy(xct_binop_p(op)):
        if (xav_list_len(dsts) > 1):
            return xct_eval_multi(c_2, op, dsts, args)
        else:
            return xct_eval_binop(c_2, op, dst, args)
    elif al_truthy(xct_cmp_op_p(op)):
        return xct_eval_cmp(c_2, op, dst, args)
    elif al_truthy(xct_unop_p(op)):
        return xct_eval_unop(c_2, op, dst, args, nth(3, ins))
    elif al_equal(op, "l.select"):
        return xct_eval_select(c_2, dst, args)
    elif (al_equal(op, "l.alloc") or al_equal(op, "l.alloc.fill")):
        return xct_eval_alloc(c_2, op, dst, args)
    elif al_equal(op, "l.alloca"):
        return xct_eval_alloca(c_2, dst, args)
    elif al_equal(op, "v.load"):
        return xct_eval_vload(c_2, dsts, args)
    elif al_equal(op, "v.store"):
        return xct_eval_vstore(c_2, args)
    elif al_equal(op, "call.ext.raw"):
        return xct_eval_ext_raw(c_2, dsts, args)
    elif al_truthy(xct_float_op_p(op)):
        return xct_eval_float(c_2, op, dsts, args)
    elif al_equal(op, "l.tc.load"):
        return xct_def_dsts(c_2, dsts, (xct_top() if al_truthy(c_2.get("unkst")) else xct_pub()))
    elif (al_equal(op, "l.cycles") or al_equal(op, "l.cpu.has")):
        return xct_def_dsts(c_2, dsts, xct_pub())
    elif (al_equal(op, "l.fence") or al_equal(op, "l.spin-hint")):
        return c_2
    elif al_equal(op, "l.tc.store"):
        return xct_eval_tcstore(c_2, args)
    elif (al_equal(op, "l.memcpy") or al_equal(op, "l.memset")):
        return xct_eval_mem(c_2, op, args)
    elif al_equal(op, "l.sym.addr"):
        return xct_def(c_2, dst, xct_ptr_av(("g:" + str(xct_sym_name(head(args)))), "obj"))
    elif (al_equal(op, "call") or al_equal(op, "call.rt")):
        return xct_eval_call(c_2, op, dsts, args)
    else:
        return xct_viol(c_2, (xct_where(c_2) + ": unmodeled AIR-L opcode " + op + " (fail closed)"))

# True when multiplying signed 61-bit fixnum a by small non-negative constant b (0..8) cannot overflow signed i64.
def xct_fix_mul_no_ovf_p(a, b) -> bool:
    return (
        (
            (al_bool((xct_ko(b) >= 0)) and al_bool((xct_ko(b) <= 8)))
            if al_truthy(xct_known_p(b))
            else None
        )
        if al_truthy(xct_fx(a))
        else None
    )

# Multi-destination arithmetic (overflow/carry pairs): l.mul.ovf of a proven fixnum by 0..8 cannot overflow signed i64
# (the RT-4 i64-vec lane tag check `l.mul.ovf lane 8`), so its overflow flag is public 0; other pairs join taint.
def xct_eval_multi(c: XaiCfgMap, op: str, dsts: list[Any], args: list[Any]):
    avs = xct_opnds(c, args)
    if (not al_truthy(xct_all_p(avs))):
        return c
    elif (al_equal(op, "l.mul.ovf") and
        al_num_eq(xav_list_len(dsts), 2) and
        al_num_eq(xav_list_len(avs), 2) and
        (al_truthy(xct_fix_mul_no_ovf_p(nth(0, avs), nth(1, avs))) or
            al_truthy(xct_fix_mul_no_ovf_p(nth(1, avs), nth(0, avs))))):
        a = nth(0, avs)
        b = nth(1, avs)
        prod = (xct_shl_k(a, 3) if (al_truthy(xct_known_p(b)) and al_num_eq(xct_ko(b), 8)) else (xct_shl_k(b, 3) if (al_truthy(xct_known_p(a)) and al_num_eq(xct_ko(a), 8)) else xct_mul(a, b)))
        c1 = xct_def(c, head(nth(0, dsts)), prod)
        return xct_def(c1, head(nth(1, dsts)), xct_const(0))
    else:
        return xct_def_dsts(c, dsts, xct_data(avs))

# A secret store (or pointer to secret data) into the thread control block would make later runtime decisions secret: fail closed.
def xct_eval_tcstore(c: XaiCfgMap, args: list[Any]):
    v = xct_opnd(c, xct_last(args))
    if ((not (v is None)) and al_truthy(xct_store_taint(c, v))):
        return xct_viol(c, (xct_where(c) + ": secret store into the thread control block"))
    else:
        return c

# memcpy/memset: a secret length or pointer is a sink; contents flow into the destination regions.
def xct_eval_mem(c: XaiCfgMap, op: str, args: list[Any]):
    d = xct_opnd(c, nth(0, args))
    sv = xct_opnd(c, nth(1, args))
    n = xct_opnd(c, nth(2, args))
    if (not al_truthy(xct_all_p([d, sv, n]))):
        return c
    else:
        c1 = (
            xct_viol(c, (xct_where(c) + ": secret pointer or length in " + op))
            if (al_truthy(xct_s(d)) or
                al_truthy(xct_s(n)) or
                (al_equal(op, "l.memcpy") and al_truthy(xct_s(sv))))
            else c
        )
        s = (
            (lambda rs, rfx: rs)(*(xct_rg_read_loop(c1, xct_base_ids(sv), None, None, True)))
            if al_equal(op, "l.memcpy")
            else xct_s(sv)
        )
        return xct_rg_write_loop(c1, xct_base_ids(d), None, s, None)

# Name string of a (sym NAME) operand, or nil.
def xct_sym_name(x):
    if (pairp(x) and al_equal(xav_air_id(head(x)), "sym") and pairp(tail(x))):
        return xav_air_id(nth(1, x))
    else:
        return None

# Call transfer: module functions are analyzed in context, runtime helpers use audited summaries; returns c.
def xct_eval_call(c: XaiCfgMap, op: str, dsts: list[Any], args: list[Any]):
    c2, r = xct_do_call(c, op, args, ("" if (dsts is None) else head(head(dsts))))
    return xct_def_dsts(c2, dsts, r)

# Shared call logic for call/call.rt/tailcall/tailcall.rt: (values c result) with result nil when it never returns.
# A helper without a CT summary may still write public values through any pointer it reaches (an argument, or one
# stored in memory, such as `rt_b_vec_set`), so it drops every field slot: no exact slot value outlives the call.
def xct_do_call(c: XaiCfgMap, op: str, args: list[Any], dst: str):
    name = xct_sym_name(head(args))
    avs = xct_opnds(c, tail(args))
    where = xct_where(c)
    if (not al_truthy(xct_all_p(avs))):
        return (c, None)
    elif (name is None):
        return (xct_viol(c, (where + ": indirect call (unaudited control transfer)")), xct_top())
    elif ((al_equal(op, "call") or
            al_equal(op, "tailcall") or
            (al_truthy(c.get("rt-mode")) and (al_equal(op, "call.rt") or al_equal(op, "tailcall.rt")))) and
        (name in c.get("fns"))):
        return xct_call_fn(c, name, avs)
    elif al_equal(name, "rt_x64_wr_slow"):
        return (xct_viol(c, (where + ": direct AIR call to MIR-only private leaf rt_x64_wr_slow (fail closed)")), xct_top())
    else:
        c2, r, handled = xct_rt_apply(c, name, avs, (c.get("fn") + "@" + dst), where)
        if al_truthy(handled):
            return (c2, r)
        elif al_truthy(xav_list_any_p((lambda v: xct_reach_secret_p(c2, v)), avs)):
            return (xct_viol(c2, (where + ": call to non-CT-summarized function " + name + " with secret input")), r)
        else:
            return (xav_list_fold((lambda acc, id: xct_fld_kill(acc, id)), c2, map_keys(c2.get("fld"))), r)

# Bind block parameters of bname to the edge arguments and mark the block reached (skipped while an argument is
# not yet computed). A branch fact about a target parameter (a loop header testing its own parameter) describes the
# value being replaced, so it is dropped: only xct-param-nn, judged on the outgoing argument, reaches the parameter.
def xct_edge(c: XaiCfgMap, bname: str, argforms: list[Any], extra: list[Any]) -> XaiCfgMap:
    b = (al_at(c.get("pf"), 3)).get(bname)
    avs = xct_opnds(c, argforms)
    if (b is None):
        return xct_viol(c, (xct_where(c) + ": edge to unknown block " + bname))
    elif (not al_truthy(xct_all_p(avs))):
        return c
    elif (not al_num_eq(xav_list_len(avs), xav_list_len(al_at(b, 1)))):
        return xct_viol(c, (xct_where(c) + ": block argument count mismatch for " + bname))
    else:
        ps = xav_list_fold((lambda acc, p: map_put(acc, p, True)), {}, al_at(b, 1))
        cx = map_put(c, "facts", xav_list_fold((lambda acc, n: map_put(acc, n, True)), c.get("facts"), extra))
        nn = xct_param_nn(cx, al_at(b, 1), argforms, avs, None)
        ex = xav_list_fold(
            (lambda acc, k: (acc if al_truthy(xct_fact_redef_p(ps, k)) else cons(k, acc))),
            None,
            extra
        )
        c1 = xct_bind_params(xct_edge_facts(c, bname, append(ex, nn), ps), al_at(b, 1), avs)
        reach = c1.get("reach")
        if (bname in reach):
            return c1
        else:
            return map_put(map_put(c1, "reach", map_put(reach, bname, True)), "chg", True)

# Target parameters whose edge argument is proven non-negative (by value, fact or bracketing offsets).
def xct_param_nn(c: XaiCfgMap, ps: list[Any], args: list[Any], avs: list[Any], acc: list[Any]) -> list[Any]:
    if ((ps is None) or (args is None)):
        return acc
    else:
        return xct_param_nn(c, tail(ps), tail(args), tail(avs), (cons(head(ps), acc) if al_truthy(xct_idx_nn_p(c, head(args), head(avs))) else acc))

# Flow the current block's non-negativity facts, minus facts about the target's parameters ps (they are rebound), plus
# the edge's extra facts into target bname: the target's entry facts are the intersection over all incoming edges
# (absent = not yet reached).
def xct_edge_facts(c: XaiCfgMap, bname: str, extra: list[Any], ps: XctAmap) -> XaiCfgMap:
    kept = xav_list_fold(
        (lambda acc, k: (acc if al_truthy(xct_fact_redef_p(ps, k)) else map_put(acc, k, True))),
        {},
        map_keys(c.get("facts"))
    )
    out = xav_list_fold((lambda acc, n: map_put(acc, n, True)), kept, extra)
    old = c.get("bfacts").get(bname)
    nf = (
        out
        if (old is None)
        else xav_list_fold((lambda acc, k: (map_put(acc, k, True) if (k in out) else acc)), {}, map_keys(old))
    )
    if ((not (old is None)) and al_num_eq(xav_list_len(map_keys(old)), xav_list_len(map_keys(nf)))):
        return c
    else:
        return map_put(map_put(c, "bfacts", map_put(c.get("bfacts"), bname, nf)), "chg", True)

# Join each argument into its block parameter.
def xct_bind_params(c: XaiCfgMap, ps: list[Any], avs: list[Any]) -> XaiCfgMap:
    if (ps is None):
        return c
    else:
        return xct_bind_params(xct_def(c, head(ps), head(avs)), tail(ps), tail(avs))

# True when block bname only materializes constants and returns them (directly or via jumps, depth-bounded):
# a secret branch into such tails only selects the declassified return value.
def xct_result_tail_p(c: XaiCfgMap, bname: str, depth: int) -> bool:
    b = (al_at(c.get("pf"), 3)).get(bname)
    return (
        (
            (
                (
                    lambda tm:
                        (True if al_equal(nth(1, tm), "ret") else (xct_result_tail_p(c, xav_air_id(head(nth(2, tm))), al_wrap((depth + 1))) if al_equal(nth(1, tm), "jump") else None))
                )(al_at(b, 3))
                if al_truthy(xav_list_all_p((lambda ins: al_equal(nth(1, ins), "h.const")), al_at(b, 2)))
                else None
            )
            if (depth < 4)
            else None
        )
        if (not (b is None))
        else None
    )

# br terminator: a known condition prunes the dead edge; an unknown secret condition is a sink unless the function's
# result is declassified and both targets are pure result-selection tails.
def xct_eval_br(c: XaiCfgMap, args: list[Any]) -> XaiCfgMap:
    cv = xct_opnd(c, nth(0, args))
    ok1, r1, e1 = xav_air_parse_blk_ref(nth(1, args))
    ok2, r2, e2 = xav_air_parse_blk_ref(nth(2, args))
    if ((ok1 is None) or (ok2 is None)):
        return xct_viol(c, (xct_where(c) + ": malformed br"))
    elif (cv is None):
        return c
    else:
        d = xct_b1_decide(cv)
        sel = (
            (xct_result_tail_p(c, head(r2), 0) if al_truthy(xct_result_tail_p(c, head(r1), 0)) else None)
            if al_truthy(xct_declass_p(c, c.get("fn")))
            else None
        )
        c1 = (
            xct_viol(c, (xct_where(c) + ": secret branch condition (br " + str(nth(0, args)) + ")"))
            if ((d < 0) and al_truthy(xct_s(cv)) and (not al_truthy(sel)))
            else c
        )
        fs = xct_br_facts(c, nth(0, args))
        c2 = (c1 if al_num_eq(d, 0) else xct_edge(c1, head(r1), tail(r1), head(fs)))
        if al_num_eq(d, 1):
            return c2
        else:
            return xct_edge(c2, head(r2), tail(r2), tail(fs))

# Extra "ub:" facts back-propagated from a block-local non-wrapping 64-bit shift y = x << 3 when y <= K < 2^16:
# 0 <= x < 2^60 implies 0 <= 8*x = y < 2^16, so 0 <= x < 2^13 < 2^16.
def xct_sh3_ub_facts(c: XaiCfgMap, nm: str, va) -> list[Any]:
    cdefs = c.get("cdefs")
    sh = al_or(cdefs.get(("sh3u:" + nm)), lambda: (None if (va is None) else cdefs.get(("sh3u:" + va))))
    if (sh is None):
        return None
    else:
        xnm = nth(0, sh)
        xvn = nth(1, sh)
        ov = xct_tag0_refine(c, xnm, c.get("vals").get(xnm))
        if ((not (ov is None)) and
            (not al_truthy(xct_s(ov))) and
            al_truthy(xct_scalar_p(ov)) and
            al_truthy(xct_nn(ov)) and
            al_truthy(xct_fx(ov))):
            if ((not (xvn is None)) and (not al_equal(xvn, xnm))):
                vv = xct_tag0_refine(c, xvn, c.get("vals").get(xvn))
                if ((vv is None) or
                    ((not al_truthy(xct_s(vv))) and
                        al_truthy(xct_scalar_p(vv)) and
                        al_truthy(xct_nn(vv)) and
                        al_truthy(xct_fx(vv)))):
                    return [("ub:" + xnm), ("ub:" + xvn)]
                else:
                    return [("ub:" + xnm)]
            else:
                return [("ub:" + xnm)]
        else:
            return None

# Facts a br on a compare establishes: (then-names . else-names). x <u n or x <=u n with n non-negative proves x
# non-negative on the edge where the comparison holds; a signed public pure-scalar compare x < K or x <= K (or the
# failing edge of x >= K or x > K) against a public scalar K in [0, 2^16) records "ub:x" (plus "ub:orig" when x is a
# block-local non-wrapping 64-bit orig << 3) and the other edge proves x non-negative; the true edge of a tag test
# t == 0 with t = (l.and x (i 7)) in the same block records "t0:x" (x is a tagged fixnum word there).
def xct_br_facts(c: XaiCfgMap, cond_x) -> tuple[list[Any], list[Any]]:
    d = (
        c.get("cdefs").get(str(cond_x))
        if (symbolp(cond_x) and (not (cond_x is None)) and (str(cond_x) in c.get("bdefs")))
        else None
    )
    if (d is None):
        return cons(None, None)
    else:
        nm = nth(1, d)
        b = nth(2, d)
        va = nth(3, d)
        a = nth(4, d)
        both = (lambda pfx: ([(pfx + nm), (pfx + va)] if ((not (va is None)) and (not al_equal(va, nm))) else [(pfx + nm)]))
        ubs = (lambda : append(both("ub:"), xct_sh3_ub_facts(c, nm, va)))
        ufx = (lambda : (
            append(both(""), both("fx:"))
            if ((not al_truthy(xct_s(b))) and
                al_truthy(xct_scalar_p(b)) and
                al_truthy(xct_fx(b)) and
                (not al_truthy(xct_s(a))) and
                al_truthy(xct_scalar_p(a)))
            else both("")
        ))
        if (al_equal(head(d), "eq") and
            al_truthy(xct_known_p(b)) and
            al_num_eq(xct_ko(b), 0) and
            (("t7:" + nm) in c.get("cdefs"))):
            return cons([("t0:" + c.get("cdefs").get(("t7:" + nm)))], None)
        elif (not al_truthy(xct_nn(b))):
            return cons(None, None)
        elif (al_equal(head(d), "ult") or al_equal(head(d), "ule")):
            return cons(ufx(), None)
        elif (al_equal(head(d), "uge") or al_equal(head(d), "ugt")):
            return cons(None, ufx())
        elif (not ((al_truthy(xct_known_p(b)) or al_truthy(xct_hz(b))) and
            (not al_truthy(xct_s(b))) and
            al_truthy(xct_scalar_p(b)) and
            (not al_truthy(xct_s(a))) and
            al_truthy(xct_scalar_p(a)))):
            return cons(None, None)
        elif (al_equal(head(d), "lt") or al_equal(head(d), "le")):
            return cons(ubs(), both(""))
        elif (al_equal(head(d), "ge") or al_equal(head(d), "gt")):
            return cons(both(""), ubs())
        else:
            return cons(None, None)

# switch terminator: a secret scrutinee is a sink (jump table index); every arm is reachable.
def xct_eval_switch(c: XaiCfgMap, term) -> XaiCfgMap:
    v = xct_opnd(c, nth(0, nth(2, term)))
    ok, tgts, vs, err = xav_air_term_info(term)
    if (ok is None):
        return xct_viol(c, (xct_where(c) + ": malformed switch: " + err))
    elif (v is None):
        return c
    else:
        return xav_list_fold(
            (lambda acc, tg: xct_edge(acc, head(tg), tail(tg), None)),
            (
                xct_viol(c, (xct_where(c) + ": secret switch scrutinee (jump table index)"))
                if al_truthy(xct_s(v))
                else c
            ),
            tgts
        )

# Join a returned value into the function result.
def xct_add_ret(c: XaiCfgMap, r) -> XaiCfgMap:
    if (r is None):
        return c
    else:
        old = c.get("ret")
        nv = xct_join(old, r)
        if ((not (old is None)) and al_truthy(xct_same_p(old, nv))):
            return c
        else:
            return map_put(map_put(c, "ret", nv), "chg", True)

# Evaluate a block terminator.
def xct_eval_term(c: XaiCfgMap, term) -> XaiCfgMap:
    op = nth(1, term)
    args = nth(2, term)
    if al_equal(op, "jump"):
        return xct_edge(c, xav_air_id(head(args)), tail(args), None)
    elif al_equal(op, "br"):
        return xct_eval_br(c, args)
    elif al_equal(op, "switch"):
        return xct_eval_switch(c, term)
    elif al_equal(op, "ret"):
        avs = xct_opnds(c, args)
        if al_truthy(xct_all_p(avs)):
            return xct_add_ret(c, (xct_const(0) if (avs is None) else xav_list_fold((lambda acc, v: xct_join(acc, v)), None, avs)))
        else:
            return c
    elif (al_equal(op, "tailcall") or al_equal(op, "tailcall.rt")):
        c2, r = xct_do_call(c, ("call" if al_equal(op, "tailcall") else "call.rt"), args, "tail")
        return xct_add_ret(c2, r)
    elif al_equal(op, "trap"):
        if al_truthy(xav_list_any_p((lambda v: (xct_s(v) if (not (v is None)) else None)), xct_opnds(c, tail(args)))):
            return xct_viol(c, (xct_where(c) + ": secret payload passed to trap"))
        else:
            return c
    elif al_equal(op, "unreachable"):
        return c
    else:
        return xct_viol(c, (xct_where(c) + ": unmodeled terminator " + op + " (fail closed)"))

# True when fact key k ("x", "ub:x", "t0:x", "fx:x", optionally with an "@+k" offset) is about a value defs redefines.
def xct_fact_redef_p(defs: XctAmap, k: str) -> bool:
    k1 = (
        al_sub(k, 3, al_len(k))
        if (al_truthy(xav_str_starts_with_p(k, "ub:")) or
            al_truthy(xav_str_starts_with_p(k, "t0:")) or
            al_truthy(xav_str_starts_with_p(k, "fx:")))
        else k
    )
    at_i = string_find(k1, "@+", 0)
    return (
        al_bool((k in defs)) or
        (al_bool((k1 in defs)) or (al_bool((at_i >= 0)) and al_bool((al_sub(k1, 0, at_i) in defs))))
    )

# Evaluate one block: instructions in order with the entry facts minus facts about values the block redefines
# (including "x@+k" offsets of them), then the terminator. Identities are SSA facts, so they persist across blocks.
def xct_run_block(c: XaiCfgMap, b) -> XaiCfgMap:
    defs = xav_list_fold(
        (lambda acc, ins: xav_list_fold((lambda a2, d: map_put(a2, head(d), True)), acc, nth(0, ins))),
        {},
        al_at(b, 2)
    )
    inf = al_map_get_or(c.get("bfacts"), al_at(b, 0), {})
    facts = xav_list_fold(
        (lambda acc, k: (acc if al_truthy(xct_fact_redef_p(defs, k)) else map_put(acc, k, True))),
        {},
        map_keys(inf)
    )
    c1 = map_put(map_put(map_put(map_put(c, "blk", al_at(b, 0)), "bdefs", defs), "facts", facts), "cdefs", {})
    return xct_eval_term(xav_list_fold((lambda acc, ins: xct_eval_inst(acc, ins)), c1, al_at(b, 2)), al_at(b, 3))

# One round-robin pass over the reached blocks; a store change also counts as a change.
def xct_pass(c: XaiCfgMap) -> XaiCfgMap:
    sv = al_map_get_or(c, "sver", 0)
    c1 = xav_list_fold(
        (lambda acc, b: (xct_run_block(acc, b) if (al_at(b, 0) in acc.get("reach")) else acc)),
        map_put(c, "chg", None),
        al_at(c.get("pf"), 2)
    )
    if al_num_eq(sv, al_map_get_or(c1, "sver", 0)):
        return c1
    else:
        return map_put(c1, "chg", True)

# Iterate passes to the monotone fixpoint (bounded; failing to converge is a violation).
def xct_fix_loop(c: XaiCfgMap, n: int) -> XaiCfgMap:
    c1 = xct_pass(c)
    if (not al_truthy(c1.get("chg"))):
        return c1
    elif (n > 400):
        return xct_viol(map_put(c1, "check", True), ("[A] " + c.get("fn") + ": taint fixpoint did not converge (fail closed)"))
    else:
        return xct_fix_loop(c1, al_wrap((n + 1)))

# Keys of the per-function analysis frame saved around nested calls.
def xct_frame_keys() -> XaiStrList:
    return [
        "fn",
        "blk",
        "vals",
        "reach",
        "ret",
        "chg",
        "loc",
        "tys",
        "pf",
        "check",
        "bfacts",
        "facts",
        "bdefs",
        "cdefs"
    ]

# Copy the frame keys from src into dst.
def xct_copy_keys(dst: XaiCfgMap, src: XaiCfgMap, ks: XaiStrList) -> XaiCfgMap:
    if (ks is None):
        return dst
    else:
        return xct_copy_keys(map_put(dst, head(ks), src.get(head(ks))), src, tail(ks))

# Analyze parsed function pf for argument values avs to its fixpoint plus one checking pass: (values c ret).
def xct_run_fn(c: XaiCfgMap, pf, avs: list[Any]):
    entry = head(al_at(pf, 2))
    c0 = xct_copy_keys({}, c, xct_frame_keys())
    c1 = map_put(map_put(map_put(map_put(map_put(c, "fn", al_at(pf, 0)), "pf", pf), "ret", None), "loc", {}), "tys", {})
    c2 = map_put(map_put(map_put(map_put(c1, "vals", {}), "reach", map_put({}, al_at(entry, 0), True)), "check", None), "bfacts", map_put({}, al_at(entry, 0), {}))
    if (not al_num_eq(xav_list_len(avs), xav_list_len(al_at(entry, 1)))):
        return (xct_copy_keys(xct_viol(map_put(c2, "check", True), ("[A] " + al_at(pf, 0) + ": argument count mismatch")), c0, xct_frame_keys()), xct_top())
    else:
        c3 = xct_fix_loop(xct_bind_params(c2, al_at(entry, 1), avs), 0)
        c4 = xct_pass(map_put(c3, "check", True))
        r = c4.get("ret")
        return (xct_copy_keys(c4, c0, xct_frame_keys()), r)

# Parsed record of module function name (cached); an unparsable body yields its error string.
def xct_get_parsed(c: XaiCfgMap, name: str):
    hit = c.get("pfs").get(name)
    if (not (hit is None)):
        return (c, hit)
    else:
        pf = xct_parse_func(c.get("fns").get(name))
        return (map_put(c, "pfs", map_put(c.get("pfs"), name, pf)), pf)

# Widen call-context arguments (keep only tag bits, and an object position only when it is an exact tag offset 0..7)
# once a function has many contexts, bounding recursion: the widened values range over a finite set.
def xct_widen(v):
    p = xct_po(v)
    r = xct_mk(xct_s(v), (xct_kz(v) & 7), (xct_ko(v) & 7), xct_hz(v), xct_fx(v), xct_rs(v), xct_so(v))
    return xct_with_po((xct_with_nn(r) if al_truthy(xct_nn(v)) else r), (p if (numberp(p) and (p >= 0) and (p < 8)) else None))

# Serialize an argument list into a context key suffix.
def xct_ser_list(avs: list[Any]) -> str:
    return xav_list_fold((lambda acc, v: (acc + "," + xct_ser(v))), "", avs)

# Interprocedural call of module function name: per-round memoized by context; a context already on the call
# stack (recursion) uses the previous round's summary, and the round loop iterates until summaries are stable.
def xct_call_fn(c: XaiCfgMap, name: str, avs0: list[Any]):
    n = al_map_get_or(c.get("nctx"), name, 0)
    avs = (
        reverse(xav_list_fold((lambda acc, v: cons(xct_widen(v), acc)), None, avs0))
        if (n >= 16)
        else avs0
    )
    key = (name + "|" + xct_ser_list(avs))
    if ((key in c.get("rdone")) or (key in c.get("inprog"))):
        return (c, c.get("memo").get(key))
    else:
        c1, pf = xct_get_parsed(map_put(map_put(c, "nctx", map_put(c.get("nctx"), name, al_wrap((n + 1)))), "inprog", map_put(c.get("inprog"), key, True)), name)
        if stringp(pf):
            return (map_put(xct_viol(map_put(c1, "check", True), ("[A] unparsable AIR-L function " + pf)), "check", c1.get("check")), xct_top())
        else:
            c2, r = xct_run_fn(c1, pf, avs)
            old = c2.get("memo").get(key)
            c3 = (
                c2
                if ((key in c2.get("memo")) and al_equal(xct_ser(old), xct_ser(r)))
                else map_put(c2, "mchg", True)
            )
            return (map_put(map_put(map_put(c3, "memo", map_put(c3.get("memo"), key, r)), "rdone", map_put(c3.get("rdone"), key, True)), "inprog", map_del(c3.get("inprog"), key)), r)

# Run analysis rounds from the entry until the region store and all call summaries are stable (bounded).
def xct_rounds(c: XaiCfgMap, name: str, avs: list[Any], n: int) -> XaiCfgMap:
    sv = al_map_get_or(c, "sver", 0)
    c1 = map_put(map_put(map_put(map_put(map_put(map_put(c, "viol", None), "vseen", {}), "rdone", {}), "mchg", None), "inprog", {}), "nctx", {})
    c2, r = xct_call_fn(c1, name, avs)
    if ((not al_truthy(c2.get("mchg"))) and al_num_eq(sv, al_map_get_or(c2, "sver", 0))):
        return xct_noret_check(c2, ("[A] " + name), r)
    elif (n > 40):
        return map_put(c2, "viol", cons(
            ("[A] " + name + ": interprocedural taint rounds did not converge (fail closed)"),
            c2.get("viol")
        ))
    else:
        return xct_rounds(c2, name, avs, al_wrap((n + 1)))

# A struct parameter spec whose field list does not match the struct layout makes the struct's own shape checks
# trap on every path, so an entry that never returns under such a spec fails closed instead of passing vacuously.
def xct_noret_check(c: XaiCfgMap, who: str, r) -> XaiCfgMap:
    if (al_truthy(c.get("sspec")) and (r is None)):
        return map_put(c, "viol", cons(
            (who + ": never returns under the struct parameter spec (field list does not match the struct layout?) (fail closed)"),
            c.get("viol")
        ))
    else:
        return c

# Level A entry point with explicit `rt-mode` (opt-in privileged runtime checking):
# returns `(values ok-p message violations resolved-name)`.
def xct_check_air_opts(lmod, want: str, idxs: list[Any], ovr: XctAmap, declass: list[Any], rt_mode: bool):
    ok, fns, names, err = xct_index_funcs((tail(lmod) if pairp(lmod) else None), {}, None)
    if (ok is None):
        return (None, err, None, None)
    else:
        name, rerr = xct_resolve_name(names, want)
        if (name is None):
            return (None, rerr, None, None)
        else:
            f = fns.get(name)
            kinds = reverse(xav_list_fold((lambda acc, p: cons(xct_param_kind(p), acc)), None, nth(2, f)))
            bad = xav_list_any_p((lambda i: al_bool((i >= xav_list_len(kinds)))), idxs)
            if al_truthy(bad):
                return (None, (name + ": secret parameter index out of range (arity " + str(xav_list_len(kinds)) + ")"), None, name)
            else:
                c0, avs = xct_entry_args_loop(map_put(map_put(map_put(xct_new_ctx(declass), "rt-mode", rt_mode), "fns", fns), "pfs", {}), kinds, 0, idxs, ovr, None)
                viols = reverse((xct_rounds(c0, name, avs, 0)).get("viol"))
                return (al_bool((viols is None)), ("OK" if (viols is None) else head(viols)), viols, name)

# Level A entry point: check function want of AIR-L module lmod with secret parameter indices idxs.
# Returns (values ok-p message violations resolved-name).
def xct_check_air(lmod, want: str, idxs: list[Any], ovr: XctAmap, declass: list[Any]):
    return xct_check_air_opts(lmod, want, idxs, ovr, declass, None)

