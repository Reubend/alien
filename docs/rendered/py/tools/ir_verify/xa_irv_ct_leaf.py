# [Alien pure view (python) | 145 fns, 0 structs | 5 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Public value with unsigned upper bound ub (-1 = unbounded; bounds past 2^32 widen to unbounded).
def xcl_pv(ub: int) -> int:
    if ((ub < 0) or (ub > 4294967296)):
        return 1
    else:
        return al_wrap((1 + al_wrap((8 * al_wrap((ub + 1))))))

# Kind of an abstract value.
def xcl_k(v: int) -> int:
    return (v & 7)

# Upper bound of a public value, -1 when unbounded or not a public scalar.
def xcl_ub(v: int) -> int:
    if al_num_eq(xcl_k(v), 1):
        return al_wrap(((v >> 3) - 1))
    else:
        return -1

# Stack pointer value with offset range [lo, hi] (X when out of range).
def xcl_spv(lo: int, hi: int) -> int:
    if ((lo < -1000000) or (hi > 1000000) or (lo > hi)):
        return 4
    else:
        return al_wrap((5 + al_wrap((8 * al_wrap((al_wrap((lo + 2097152)) + al_wrap((4194304 * al_wrap((hi + 2097152))))))))))

# Lowest offset of a stack pointer value.
def xcl_splo(v: int) -> int:
    return al_wrap((((v >> 3) & 4194303) - 2097152))

# Highest offset of a stack pointer value.
def xcl_sphi(v: int) -> int:
    return al_wrap(((v >> 25) - 2097152))

# True for stack pointer kinds (X or SP).
def xcl_stk_p(v: int) -> bool:
    return (al_bool(al_num_eq(xcl_k(v), 4)) or al_bool(al_num_eq(xcl_k(v), 5)))

# Smaller / larger of two integers.
def xcl_min(a: int, b: int) -> int:
    if (a < b):
        return a
    else:
        return b

def xcl_max(a: int, b: int) -> int:
    if (a > b):
        return a
    else:
        return b

# Least upper bound of two abstract values.
def xcl_join(a: int, b: int) -> int:
    if al_num_eq(a, b):
        return a
    elif (al_num_eq(a, 2) or al_num_eq(b, 2)):
        return 2
    elif (al_num_eq(xcl_k(a), 5) and al_num_eq(xcl_k(b), 5)):
        return xcl_spv(xcl_min(xcl_splo(a), xcl_splo(b)), xcl_max(xcl_sphi(a), xcl_sphi(b)))
    elif (al_truthy(xcl_stk_p(a)) or al_truthy(xcl_stk_p(b)) or al_num_eq(a, 7) or al_num_eq(b, 7)):
        return 4
    elif (al_truthy(xcl_global_p(a)) and al_truthy(xcl_global_p(b))):
        return 27
    elif (al_num_eq(a, 0) or al_num_eq(b, 0) or al_num_eq(xcl_k(a), 3) or al_num_eq(xcl_k(b), 3)):
        return 0
    elif (al_num_eq(xcl_k(a), 6) and al_num_eq(xcl_k(b), 6)):
        return 6
    elif (al_num_eq(a, 14) and al_num_eq(xcl_k(b), 1)):
        return xcl_join(xcl_pv(1), b)
    elif (al_num_eq(b, 14) and al_num_eq(xcl_k(a), 1)):
        return xcl_join(a, xcl_pv(1))
    elif (al_num_eq(xcl_k(a), 1) and al_num_eq(xcl_k(b), 1)):
        if ((xcl_ub(a) < 0) or (xcl_ub(b) < 0)):
            return 1
        else:
            return xcl_pv(xcl_max(xcl_ub(a), xcl_ub(b)))
    else:
        return 1

# Join with widening: a growing stack range becomes X and a growing public bound becomes unbounded.
def xcl_widen(old: int, new: int) -> int:
    j = xcl_join(old, new)
    if al_num_eq(j, old):
        return old
    elif al_num_eq(xcl_k(j), 5):
        return 4
    elif al_num_eq(xcl_k(j), 1):
        return 1
    else:
        return j

# Result of an arithmetic instruction over value v: stack pointers and wide-pointer upper sentinel (7) become X (4),
# context/global/TCB provenance (`k == 3` or `M = 0`) becomes M (0: loads as secret, forbids secret stores).
def xcl_norm(v: int) -> int:
    if al_num_eq(v, 2):
        return 2
    elif (al_truthy(xcl_stk_p(v)) or al_num_eq(v, 7)):
        return 4
    elif (al_num_eq(v, 0) or al_num_eq(xcl_k(v), 3)):
        return 0
    else:
        return 1

# Value of register key k.
def xcl_rv(st, k: int) -> int:
    return al_vec_ref(al_at(st, 0), k)

# State with register key k set to v.
def xcl_set(st, k: int, v: int):
    return [i64_vec_set(al_at(st, 0), k, v), al_at(st, 1)]

# Value of frame cell c (never-written cells are secret fail-closed).
def xcl_cget(st, c: int) -> int:
    return al_map_get_or(al_at(st, 1), c, 2)

# State with frame cell c set to v.
def xcl_cput(st, c: int, v: int):
    return [al_at(st, 0), map_put(al_at(st, 1), c, v)]

# Frame cell holding byte offset off (relative to the entry stack pointer).
def xcl_ckey(off: int) -> int:
    return (al_wrap((off + 1048576)) >> 2)

# Byte offset of the first byte of frame cell c.
def xcl_coff(c: int) -> int:
    return al_wrap((al_wrap((c * 4)) - 1048576))

# Entry state: every register public, the stack pointer at offset 0, argument registers from `args` (key . value).
# Slots 85 (`gs-tcb-active` = 0) and 86 (`active-catch-idx` = -1) track slow-shim %gs and catch-handler state.
def xcl_init_st(spk: int, args):
    st = xcl_set([([1] * 87), {}], spk, xcl_spv(0, 0))
    return xcl_set(xcl_set(xcl_set(xcl_set(xcl_set_args(st, args), 81, -1), 84, 0), 85, 0), 86, -1)

# State with every (key . value) of args written.
def xcl_set_args(st, args):
    if (args is None):
        return st
    else:
        return xcl_set_args(xcl_set(st, head(head(args)), tail(head(args))), tail(args))

# Pointwise join (widening when w) of frame cells over keys ks.
# Enforce lattice: public < absent (unwritten -> secret on read) < 2 (secret-written -> must wipe on ret).
def xcl_cjoin_keys(ks, acc, a, b, w: bool):
    if (ks is None):
        return acc
    else:
        c = head(ks)
        ha = al_bool((c in a))
        hb = al_bool((c in b))
        if (al_truthy(ha) and al_truthy(hb)):
            x = a.get(c)
            y = b.get(c)
            return xcl_cjoin_keys(tail(ks), map_put(acc, c, (xcl_widen(x, y) if al_truthy(w) else xcl_join(x, y))), a, b, w)
        elif ((al_truthy(ha) and al_num_eq(a.get(c), 2)) or (al_truthy(hb) and al_num_eq(b.get(c), 2))):
            return xcl_cjoin_keys(tail(ks), map_put(acc, c, 2), a, b, w)
        else:
            return xcl_cjoin_keys(tail(ks), acc, a, b, w)

# Pointwise join of register keys i..80 into the i64-vec acc.
def xcl_rjoin(acc, ra, rb, i: int, w: bool):
    if (i > 80):
        return acc
    else:
        x = al_vec_ref(ra, i)
        y = al_vec_ref(rb, i)
        v = (x if al_num_eq(x, y) else (xcl_widen(x, y) if al_truthy(w) else xcl_join(x, y)))
        return xcl_rjoin((acc if al_num_eq(v, x) else i64_vec_set(acc, i, v)), ra, rb, al_wrap((i + 1)), w)

# Join of two states (widening when w); the compare tuple (81..83) survives only when all three slots match.
def xcl_sjoin(a, b, w: bool):
    ra = al_at(a, 0)
    rb = al_at(b, 0)
    r0 = xcl_rjoin(ra, ra, rb, 0, w)
    cmp_ok = (
        al_bool(al_num_eq(ra[81], rb[81])) and
        (al_bool(al_num_eq(ra[82], rb[82])) and al_bool(al_num_eq(ra[83], rb[83])))
    )
    r1 = (r0 if al_truthy(cmp_ok) else i64_vec_set(i64_vec_set(i64_vec_set(r0, 81, -1), 82, -1), 83, 0))
    va = ra[84]
    vb = rb[84]
    r2 = (r1 if (va >= vb) else i64_vec_set(r1, 84, vb))
    ga = ra[85]
    gb = rb[85]
    r3 = i64_vec_set(r2, 85, xcl_min(ga, gb))
    ca = ra[86]
    cb = rb[86]
    r4 = i64_vec_set(r3, 86, (ca if al_num_eq(ca, cb) else -1))
    cs = xcl_cjoin_keys(map_keys(al_at(b, 1)), xcl_cjoin_keys(map_keys(al_at(a, 1)), {}, al_at(a, 1), al_at(b, 1), w), al_at(a, 1), al_at(b, 1), w)
    return [r4, cs]

# True when register vectors agree on keys i..86.
def xcl_req(ra, rb, i: int) -> bool:
    if (i > 86):
        return True
    elif al_num_eq(al_vec_ref(ra, i), al_vec_ref(rb, i)):
        return xcl_req(ra, rb, al_wrap((i + 1)))
    else:
        return None

# True when every cell of map a has the same value in b (-1 sentinel keeps absent distinct from public 1).
def xcl_ceq(ks, a, b) -> bool:
    if (ks is None):
        return True
    elif al_num_eq(al_map_get_or(a, head(ks), -1), al_map_get_or(b, head(ks), -1)):
        return xcl_ceq(tail(ks), a, b)
    else:
        return None

# State equality.
def xcl_seq(a, b) -> bool:
    return (
        (
            xcl_ceq(map_keys(al_at(b, 1)), al_at(b, 1), al_at(a, 1))
            if al_truthy(xcl_ceq(map_keys(al_at(a, 1)), al_at(a, 1), al_at(b, 1)))
            else None
        )
        if al_truthy(xcl_req(al_at(a, 0), al_at(b, 0), 0))
        else None
    )

# Classify the address of mem: (vec kind lo hi) with kind 0 = stack bytes [lo, hi] (first-byte offsets), 1 = stack
# at an unknown offset, 2 = context field lo, 3 = public pointer, 4 = pc-relative global, 5 = secret address.
def xcl_ea(st, mem):
    b = al_at(mem, 0)
    x = al_at(mem, 1)
    d = al_at(mem, 2)
    bv = (xcl_rv(st, b) if (b >= 0) else 1)
    xv = (xcl_rv(st, x) if (x >= 0) else xcl_pv(0))
    if (al_num_eq(bv, 2) or al_num_eq(xv, 2)):
        return [5, 0, 0]
    elif (al_num_eq(b, -2) or (al_num_eq(b, -1) and al_num_eq(x, -1))):
        return [4, 0, 0]
    elif al_truthy(xcl_stk_p(xv)):
        return [1, 0, 0]
    elif al_num_eq(xcl_k(bv), 5):
        u = xcl_ub(xv)
        if ((u < 0) or (u > 1000000) or (al_wrap((xcl_sphi(bv) - xcl_splo(bv))) > 1000000)):
            return [1, 0, 0]
        else:
            return [
                0,
                al_wrap((xcl_splo(bv) + d)),
                al_wrap((al_wrap((xcl_sphi(bv) + d)) + al_wrap((u * al_at(mem, 5)))))
            ]
    elif al_num_eq(bv, 4):
        return [1, 0, 0]
    elif (al_num_eq(bv, 0) or
        al_num_eq(xv, 0) or
        al_num_eq(bv, 43) or
        (al_num_eq(xcl_k(bv), 3) and (x >= 0)) or
        al_num_eq(xcl_k(xv), 3)):
        return [6, 0, 0]
    elif (al_num_eq(xcl_k(bv), 3) and (x < 0)):
        return [2, d, bv]
    else:
        return [3, 0, 0]

# Join of cells c..ce starting from acc.
def xcl_cjoin_range(st, c: int, ce: int, acc: int) -> int:
    if (c > ce):
        return acc
    else:
        return xcl_cjoin_range(st, al_wrap((c + 1)), ce, xcl_join(acc, xcl_cget(st, c)))

# Join of every recorded frame cell starting from acc.
def xcl_call_join(st, ks, acc: int) -> int:
    if (ks is None):
        return acc
    else:
        return xcl_call_join(st, tail(ks), xcl_join(acc, xcl_cget(st, head(ks))))

# Value loaded from address class ea with width w (pubm: every public pointer reads public data).
# SP(lo, hi) and C survive only across an exact 4-byte-aligned 8-byte reload whose upper cell holds the
# wide-pointer sentinel 7; all other loads normalize SP -> X and C/7 -> P.
def xcl_load(st, ea, w: int, pubm: bool) -> int:
    return xcl_load_ex(st, ea, w, pubm, 0)

# Policy-aware variant of `xcl-load`: enforces exact provenance subkinds for slow trampolines (`pk == 6`) and
# AArch64 TC save/restore helpers (`pk == 7`) without changing HW leaf (`pk 0..3`) behavior (`sub == 3`).
def xcl_load_ex(st, ea, w: int, pubm: bool, pk: int) -> int:
    k = al_at(ea, 0)
    if al_num_eq(k, 0):
        lo = al_at(ea, 1)
        exact = al_bool(al_num_eq(lo, al_at(ea, 2)))
        al = al_bool(al_num_eq((lo & 3), 0))
        c0 = xcl_ckey(lo)
        ce = xcl_ckey(al_wrap((al_at(ea, 2) + al_wrap((w - 1)))))
        v0 = xcl_cget(st, c0)
        if (al_truthy(exact) and
            al_truthy(al) and
            al_num_eq(w, 8) and
            (al_num_eq(xcl_k(v0), 3) or al_num_eq(xcl_k(v0), 5) or al_num_eq(xcl_k(v0), 6)) and
            al_num_eq(xcl_cget(st, al_wrap((c0 + 1))), 7)):
            return v0
        else:
            v = xcl_cjoin_range(st, al_wrap((c0 + 1)), ce, v0)
            if al_num_eq(v, 2):
                return 2
            elif (al_num_eq(xcl_k(v), 1) and (xcl_ub(v) >= 0)):
                if al_num_eq(c0, ce):
                    return v
                elif (al_truthy(exact) and
                    al_truthy(al) and
                    (w <= 8) and
                    al_num_eq(xcl_cjoin_range(st, al_wrap((c0 + 2)), ce, xcl_cget(st, al_wrap((c0 + 1)))), xcl_pv(0))):
                    return v0
                else:
                    return 1
            else:
                return xcl_norm(v)
    elif al_num_eq(k, 1):
        return 2
    elif al_num_eq(k, 2):
        d = al_at(ea, 1)
        sub = al_at(ea, 2)
        if al_num_eq(sub, 3):
            return 1
        elif al_num_eq(sub, 11):
            if al_num_eq(d, 0):
                return 11
            elif al_num_eq(d, 208):
                return 19
            elif al_num_eq(d, 344):
                return al_map_get_or(al_at(st, 1), -1, 1)
            elif al_num_eq(d, 352):
                return al_map_get_or(al_at(st, 1), -2, 1)
            elif al_num_eq(d, 360):
                return 27
            elif al_num_eq(d, 70032):
                return 43
            else:
                return 1
        elif al_num_eq(sub, 51):
            return 1
        elif al_truthy(xcl_global_p(sub)):
            return 1
        elif (al_num_eq(sub, 35) and al_num_eq(pk, 7) and (d >= 0) and (al_wrap((d + w)) <= 120)):
            if al_num_eq(d, 0):
                return 19
            elif al_num_eq(d, 48):
                return 27
            else:
                return 1
        else:
            return 2
    elif (al_num_eq(k, 4) or al_truthy(pubm)):
        return 1
    else:
        return 2

# Part of a store of v that lands in the cell at byte o: SP(lo, hi), C subkinds, and NZ/EXACT1 stay only on exact
# 4-byte-aligned 8-byte stores (low cell holds v, upper cell holds sentinel 7); bounds below 2^32 stay on the first
# cell with P(0) above; unaligned or mismatched-width stores normalize SP -> X and C/bounds -> P.
def xcl_cell_v(v: int, o: int, lo: int, w: int) -> int:
    k = xcl_k(v)
    if al_num_eq(k, 6):
        if (al_num_eq(w, 8) and al_num_eq((lo & 3), 0)):
            if al_num_eq(o, lo):
                return v
            else:
                return 7
        else:
            return 1
    elif (al_num_eq(k, 3) or al_num_eq(k, 5)):
        if (al_num_eq(w, 8) and al_num_eq((lo & 3), 0)):
            if al_num_eq(o, lo):
                return v
            else:
                return 7
        else:
            return xcl_norm(v)
    elif ((w > 4) and (not al_num_eq((lo & 3), 0))):
        if al_num_eq(v, xcl_pv(0)):
            return v
        else:
            return xcl_norm(v)
    elif ((w <= 4) or (not al_num_eq(k, 1)) or (xcl_ub(v) < 0)):
        return v
    elif (xcl_ub(v) >= 4294967296):
        return 1
    elif al_num_eq(o, lo):
        return v
    else:
        return xcl_pv(0)

# Store v over bytes [lo, hi + w): cells fully covered by an exact (lo = hi) store take v; weak stores join into
# already-written cells and record only secrets into previously unwritten cells (preserving unwritten-read secrecy).
def xcl_cstore(st, c: int, ce: int, lo: int, end: int, v: int, strong: bool):
    if (c > ce):
        return st
    else:
        o = xcl_coff(c)
        full = ((al_bool((o >= lo)) and al_bool((al_wrap((o + 4)) <= end))) if al_truthy(strong) else None)
        cv = xcl_cell_v(v, o, lo, al_wrap((end - lo)))
        nv = xcl_norm(v)
        st1 = (xcl_cput(st, c, cv) if al_truthy(full) else (xcl_cput(st, c, xcl_join(xcl_cget(st, c), nv)) if (c in al_at(st, 1)) else (xcl_cput(st, c, 2) if al_num_eq(nv, 2) else st)))
        return xcl_cstore(st1, al_wrap((c + 1)), ce, lo, end, v, strong)

# Join v into every frame cell from the stack pointer value sp up to the entry stack pointer and every recorded cell.
def xcl_smear(st, sp: int, v: int):
    lo = (xcl_splo(sp) if al_num_eq(xcl_k(sp), 5) else 0)
    st1 = xcl_cstore(st, xcl_ckey(lo), al_wrap((xcl_ckey(0) - 1)), lo, 0, v, None)
    return xcl_smear_keys(st1, map_keys(al_at(st1, 1)), v)

# Join v into every cell of ks.
def xcl_smear_keys(st, ks, v: int):
    if (ks is None):
        return st
    else:
        return xcl_smear_keys(xcl_cput(st, head(ks), xcl_join(xcl_cget(st, head(ks)), v)), tail(ks), v)

# Store v of width w at address class ea: (pair state error-or-nil).
def xcl_store(st, ea, w: int, v: int, sp: int):
    return xcl_store_ex(st, ea, w, v, sp, 0)

# Policy-aware variant of `xcl-store`: slow trampolines (`pk == 6`) may save `SP` (rbp/rsp/x29/sp) into TCB (`k == 2`),
# remembering TCB_TRAP_FP (344) / TCB_TRAP_SP (352) for catch-handler frame reload, and split `st[84]` on exact
# Policy-aware variant of `xcl-store`: enforces strict provenance separation on TCB (`11`), TCB_HI (`51`),
# write-only CATCH_REC (`19`), read-only GLOBAL (`27`), and bounded TC_SAVE_BUF (`35`), clears stale trap FP/SP
# (`-1`/`-2`) on non-SP stores, and splits `st[84]` ONLY on exact literal `EXACT1 (14)` (never `P(1)`).
def xcl_store_ex(st, ea, w: int, v: int, sp: int, pk: int):
    k = al_at(ea, 0)
    vk = xcl_k(v)
    if al_num_eq(k, 0):
        lo = al_at(ea, 1)
        end = al_wrap((al_at(ea, 2) + w))
        if (end > 0):
            return cons(st, "stack store above the entry stack pointer")
        else:
            exact = al_bool(al_num_eq(lo, al_at(ea, 2)))
            is_flag1 = (
                (
                    (
                        al_bool(al_num_eq(w, 8)) and
                        (al_bool(al_num_eq(v, 14)) and al_bool(al_num_eq(xcl_rv(st, 84), 0)))
                    )
                    if al_truthy(exact)
                    else None
                )
                if al_num_eq(pk, 6)
                else None
            )
            st1 = xcl_cstore(st, xcl_ckey(lo), xcl_ckey(al_wrap((end - 1))), lo, end, v, exact)
            return cons((xcl_set(st1, 84, 2) if al_truthy(is_flag1) else st1), None)
    elif al_num_eq(k, 1):
        return cons(
            xcl_smear(st, sp, v),
            ("secret stored to the stack at an unbounded offset" if al_num_eq(v, 2) else None)
        )
    elif (al_num_eq(k, 2) and (not al_num_eq(al_at(ea, 2), 3))):
        d = al_at(ea, 1)
        sub = al_at(ea, 2)
        pub_sc = (al_bool(al_num_eq(vk, 1)) or al_bool(al_num_eq(vk, 6)))
        if al_num_eq(v, 2):
            return cons(st, "secret stored into TCB/context memory")
        elif al_num_eq(sub, 11):
            if al_num_eq(d, 0):
                return cons(st, "TCB self-pointer [TCB+0] is read-only")
            elif al_num_eq(d, 208):
                if (al_num_eq(v, 19) or al_num_eq(v, xcl_pv(0))):
                    return cons(st, None)
                else:
                    return cons(st, "invalid non-CATCH_REC value stored to TCB catch-stack head [TCB+208]")
            elif (al_num_eq(d, 344) or al_num_eq(d, 352)):
                ck = (-1 if al_num_eq(d, 344) else -2)
                if (al_num_eq(w, 8) and al_num_eq(vk, 5)):
                    return cons(xcl_cput(st, ck, v), None)
                elif al_truthy(pub_sc):
                    return cons(xcl_cput(st, ck, 1), None)
                else:
                    return cons(st, "invalid value stored to TCB trap FP/SP")
            elif al_num_eq(d, 360):
                if al_truthy(xcl_global_p(v)):
                    ci = xcl_global_ci(v)
                    return cons((xcl_set(st, 86, ci) if (ci >= 0) else st), None)
                elif al_truthy(pub_sc):
                    return cons(st, None)
                else:
                    return cons(st, "invalid value stored to TCB trap IP [TCB+360]")
            elif al_num_eq(d, 70032):
                if (al_num_eq(v, 43) or al_truthy(pub_sc)):
                    return cons(st, None)
                else:
                    return cons(st, "invalid value stored to TCB saved gs_base")
            elif al_truthy(pub_sc):
                return cons(st, None)
            else:
                return cons(st, "pointer/SP value stored to scalar TCB slot")
        elif al_num_eq(sub, 51):
            if al_truthy(pub_sc):
                return cons(st, None)
            else:
                return cons(st, "non-scalar value stored to shifted TCB slot")
        elif al_num_eq(sub, 19):
            if (al_num_eq(d, 0) and (al_num_eq(v, 19) or al_num_eq(v, xcl_pv(0)))):
                return cons(st, None)
            elif ((al_num_eq(d, 8) or al_num_eq(d, 16)) and al_num_eq(vk, 5)):
                return cons(st, None)
            elif (al_num_eq(d, 24) and al_truthy(xcl_global_p(v))):
                return cons(st, None)
            else:
                return cons(st, "invalid offset or value stored to CATCH_REC")
        elif (al_num_eq(sub, 35) and al_num_eq(pk, 7)):
            if ((d < 0) or (al_wrap((d + w)) > 120)):
                return cons(st, "TC save buffer store outside [0, 120)")
            elif (al_num_eq(d, 0) and (al_num_eq(v, 19) or al_truthy(pub_sc))):
                return cons(st, None)
            elif (al_num_eq(d, 48) and (al_truthy(xcl_global_p(v)) or al_truthy(pub_sc))):
                return cons(st, None)
            elif al_truthy(pub_sc):
                return cons(st, None)
            else:
                return cons(st, "invalid value stored to TC save buffer")
        elif al_truthy(xcl_global_p(sub)):
            return cons(st, "plain store to GLOBAL memory forbidden")
        else:
            return cons(st, "store through disallowed context subkind")
    elif al_truthy(xcl_stk_p(v)):
        return cons(st, "stack pointer stored outside the frame")
    elif (al_num_eq(v, 2) and al_num_eq(k, 2)):
        return cons(st, "secret stored into the public context struct")
    elif (al_num_eq(v, 2) and al_num_eq(k, 4)):
        return cons(st, "secret stored to pc-relative global memory")
    elif (al_num_eq(v, 2) and al_num_eq(k, 6)):
        return cons(st, "secret stored through a pointer that may alias context or global memory")
    elif ((al_num_eq(vk, 3) or al_num_eq(v, 0)) and
        (al_num_eq(k, 2) or al_num_eq(k, 4) or al_num_eq(k, 6))):
        return cons(st, "context/global pointer stored into public-read memory")
    elif al_num_eq(k, 5):
        return cons(st, "secret-indexed memory access")
    else:
        return cons(st, None)

# Join of the values of register keys ks starting from acc (-1 = no value yet).
def xcl_jkeys(st, ks, acc: int) -> int:
    if (ks is None):
        return acc
    else:
        return xcl_jkeys(st, tail(ks), (lambda v: (v if al_num_eq(acc, -1) else xcl_join(acc, v)))(xcl_rv(st, head(ks))))

# Write v to every key of ks (the flags key fk records only public/secret) and refresh the compare slots.
def xcl_wkeys(st, ks, v: int, fk: int):
    if (ks is None):
        return st
    else:
        k = head(ks)
        st1 = xcl_set(st, k, ((2 if al_num_eq(v, 2) else 1) if al_num_eq(k, fk) else v))
        a = xcl_rv(st1, 81)
        return xcl_wkeys((
            xcl_set(st1, 81, -1)
            if ((a >= 0) and (not al_num_eq(k, fk)) and (al_num_eq(k, a) or al_num_eq(k, xcl_rv(st1, 82))))
            else st1
        ), tail(ks), v, fk)

# Record the compare facts of ins (a b imm) or clear them when ins writes the flags without a compare.
def xcl_cmp_slots(st, ins, fk: int):
    c = al_at(ins, 10)
    if (not (c is None)):
        return xcl_set(xcl_set(xcl_set(st, 81, al_at(c, 0)), 82, al_at(c, 1)), 83, al_at(c, 2))
    elif al_truthy(member(fk, al_at(ins, 2))):
        return xcl_set(st, 81, -1)
    else:
        return st

# Finish an instruction: write v to its destinations, zero its zero-destinations, store to memory when it writes
# memory, refresh compare facts. Returns (pair state errors).
def xcl_finish(st, ins, v: int, av, errs):
    fk = al_at(av, 1)
    pk = (al_at(al_at(av, 4), 0) if (al_len(av) > 4) else 0)
    st1 = xcl_wkeys(st, al_at(ins, 2), v, fk)
    st2 = xcl_wkeys(st1, (None if (al_at(ins, 8) is None) else al_at(ins, 8)), 1, fk)
    mem = al_at(ins, 4)
    r = (
        xcl_store_ex(st2, xcl_ea(st, mem), al_at(mem, 3), v, xcl_rv(st, al_at(av, 0)), pk)
        if ((not (mem is None)) and (al_at(mem, 4) >= 2))
        else cons(st2, None)
    )
    return cons(xcl_cmp_slots(head(r), ins, fk), (errs if (tail(r) is None) else cons(tail(r), errs)))

# Value read through the load operand of ins (or `none` when it has none), failing closed on secret-indexed
# addresses and (for secret-bearing leaves, pubm=nil) stack loads at or above the entry stack pointer
# (except exact incoming caller stack-arg slots on 12-arg AEAD C-ABI shims).
def xcl_mload(st, ins, pubm: bool) -> tuple[int, Any]:
    return xcl_mload_ex(st, ins, pubm, None, "")

# Policy-aware variant of `xcl-mload`.
def xcl_mload_ex(st, ins, pubm: bool, pol, arch: str) -> tuple[int, Any]:
    mem = al_at(ins, 4)
    if ((mem is None) or al_num_eq(al_at(mem, 4), 2)):
        return cons(-1, None)
    else:
        ea = xcl_ea(st, mem)
        pk = (0 if (pol is None) else al_at(pol, 0))
        if al_num_eq(al_at(ea, 0), 5):
            return cons(2, "secret-indexed memory access")
        elif (al_num_eq(al_at(ea, 0), 2) and
            al_num_eq(al_at(ea, 2), 19) and
            (not al_num_eq(al_at(mem, 4), 0))):
            return cons(2, "load from write-only CATCH_REC")
        elif (al_num_eq(al_at(ea, 0), 2) and
            al_num_eq(al_at(ea, 2), 35) and
            ((not al_num_eq(pk, 7)) or
                (al_at(ea, 1) < 0) or
                (al_wrap((al_at(ea, 1) + al_at(mem, 3))) > 120))):
            return cons(2, "TC save buffer load outside [0, 120)")
        elif ((not al_truthy(pubm)) and
            al_num_eq(al_at(ea, 0), 0) and
            (al_wrap((al_at(ea, 2) + al_at(mem, 3))) > 0)):
            if ((not (pol is None)) and
                al_num_eq(al_at(ea, 1), al_at(ea, 2)) and
                al_truthy(xcl_shim_stack_arg_ok_p(arch, pol, al_at(ea, 1), al_wrap((al_at(ea, 2) + al_at(mem, 3)))))):
                return cons(1, None)
            else:
                return cons(2, "stack load above the entry stack pointer")
        else:
            return cons((1 if al_truthy(pubm) else xcl_load_ex(st, ea, al_at(mem, 3), pubm, pk)), None)

# Store-address check for stores whose value is computed later: a secret base/index is an error.
def xcl_saddr_err(st, ins):
    mem = al_at(ins, 4)
    if ((not (mem is None)) and
        al_num_eq(al_at(mem, 4), 2) and
        al_num_eq(al_at(xcl_ea(st, mem), 0), 5)):
        return "secret-indexed memory access"
    else:
        return None

# Value of an add-immediate: stack offsets shift, context/global pointers downgrade to M (0) for HW leaves
# (or stay C for slow trampolines/TC helpers `pk >= 6` so TCB+imm accesses remain classified as TCB).
def xcl_addi_v(v: int, imm: int) -> int:
    return xcl_addi_v_ex(v, imm, 0)

# Policy-aware variant of `xcl-addi-v` with strict provenance transitions for TCB/CATCH_REC/GLOBAL/TCB_HI.
def xcl_addi_v_ex(v: int, imm: int, pk: int) -> int:
    if al_num_eq(xcl_k(v), 5):
        return xcl_spv(al_wrap((xcl_splo(v) + imm)), al_wrap((xcl_sphi(v) + imm)))
    elif al_num_eq(v, 2):
        return 2
    elif al_truthy(xcl_stk_p(v)):
        return 4
    elif ((pk >= 6) and al_num_eq(v, 11)):
        if (al_num_eq(imm, 8704) or al_num_eq(imm, 66624)):
            return 19
        elif (imm >= 4096):
            return 51
        else:
            return 0
    elif (al_num_eq(pk, 6) and al_num_eq(v, 51)):
        if (al_num_eq(imm, 512) or al_num_eq(imm, 1088)):
            return 19
        elif (imm >= 0):
            return 51
        else:
            return 0
    elif (al_num_eq(pk, 6) and al_num_eq(v, 19) and al_num_eq(imm, 32)):
        return 19
    elif ((pk >= 4) and al_truthy(xcl_global_p(v)) and (imm >= 0) and (imm < 4096)):
        return v
    elif (al_num_eq(xcl_k(v), 3) or al_num_eq(v, 0)):
        return 0
    elif ((imm >= 0) and (xcl_ub(v) >= 0)):
        return xcl_pv(al_wrap((xcl_ub(v) + imm)))
    else:
        return 1

# Value of a register add a + b: a stack pointer plus a bounded public index widens its range.
def xcl_add2_v(a: int, b: int) -> int:
    if (al_num_eq(a, 2) or al_num_eq(b, 2)):
        return 2
    elif (al_num_eq(xcl_k(a), 5) and (xcl_ub(b) >= 0)):
        return xcl_spv(xcl_splo(a), al_wrap((xcl_sphi(a) + xcl_ub(b))))
    elif (al_num_eq(xcl_k(b), 5) and (xcl_ub(a) >= 0)):
        return xcl_spv(xcl_splo(b), al_wrap((xcl_sphi(b) + xcl_ub(a))))
    elif ((xcl_ub(a) >= 0) and (xcl_ub(b) >= 0)):
        return xcl_pv(al_wrap((xcl_ub(a) + xcl_ub(b))))
    else:
        return xcl_norm(xcl_join(a, b))

# Value of `lea` of mem (materialized RIP-relative or context-derived addresses become M = 0 via xcl-norm/join;
# for shims `pk >= 4`, RIP-relative becomes GLOBAL (27), and `[TCB + 0x2200/0x10440]` / `[CATCH_REC + 32]` become CATCH_REC (19)).
def xcl_lea_v(st, mem) -> int:
    return xcl_lea_v_ex(st, mem, 0)

# Policy-aware variant of `xcl-lea-v`.
def xcl_lea_v_ex(st, mem, pk: int) -> int:
    b = al_at(mem, 0)
    x = al_at(mem, 1)
    d = al_at(mem, 2)
    bv = (xcl_rv(st, b) if (b >= 0) else 1)
    xv = (xcl_rv(st, x) if (x >= 0) else xcl_pv(0))
    if (al_num_eq(bv, 2) or al_num_eq(xv, 2)):
        return 2
    elif ((pk >= 4) and al_num_eq(b, -2)):
        return 27
    elif al_num_eq(b, -2):
        return 0
    elif (al_num_eq(pk, 6) and al_num_eq(bv, 11) and (x < 0)):
        if (al_num_eq(d, 8704) or al_num_eq(d, 66624)):
            return 19
        elif (d >= 4096):
            return 51
        else:
            return 0
    elif (al_num_eq(pk, 6) and al_num_eq(bv, 19) and (x < 0) and al_num_eq(d, 32)):
        return 19
    elif (al_num_eq(xcl_k(bv), 5) and (xcl_ub(xv) >= 0)):
        return xcl_spv(al_wrap((xcl_splo(bv) + d)), al_wrap((al_wrap((xcl_sphi(bv) + d)) + al_wrap((xcl_ub(xv) * al_at(mem, 5))))))
    else:
        return xcl_norm(xcl_join(bv, xv))

# Push/pop/stos transfer: (pair state errors).
def xcl_step_stack(st, ins, op: int, av):
    spk = al_at(av, 0)
    sp = xcl_rv(st, spk)
    if ((op < 10) and (not (al_num_eq(xcl_k(sp), 5) and al_num_eq(xcl_splo(sp), xcl_sphi(sp))))):
        return cons(st, ["push/pop with an untracked stack pointer"])
    elif al_num_eq(op, 8):
        o = al_wrap((xcl_splo(sp) - 8))
        return xcl_finish(xcl_set(st, spk, xcl_spv(o, o)), [0, 0, None, None, [spk, -1, 0, 8, 2, 1], -1, "", None, None, 0, None, 0], xcl_rv(st, head(al_at(ins, 3))), av, None)
    elif al_num_eq(op, 9):
        o = xcl_splo(sp)
        return cons(
            xcl_set(xcl_set(xcl_set(st, spk, xcl_spv(al_wrap((o + 8)), al_wrap((o + 8)))), head(al_at(ins, 2)), xcl_load(st, [0, o, o], 8, None)), 81, -1),
            None
        )
    else:
        dv = xcl_rv(st, 7)
        cv = xcl_rv(st, 1)
        if (al_num_eq(dv, 2) or al_num_eq(cv, 2)):
            return cons(st, ["secret-indexed memory access"])
        else:
            r = xcl_store(st, ([1, 0, 0] if al_truthy(xcl_stk_p(dv)) else ([6, 0, 0] if al_num_eq(dv, 0) else ([2, 0, 0] if al_num_eq(dv, 3) else [3, 0, 0]))), 1, xcl_rv(st, 0), xcl_rv(st, spk))
            return cons(
                xcl_set(xcl_set(xcl_set(head(r), 7, xcl_norm(dv)), 1, xcl_pv(0)), 81, -1),
                (None if (tail(r) is None) else [tail(r)])
            )

# AArch64 has no red zone: tracked stack accesses must fit in the currently allocated frame
# (except exact incoming caller stack-arg reads on 12-arg AEAD C-ABI shims).
def xcl_a64_frame_err(st, ins, av):
    mem = al_at(ins, 4)
    if ((mem is None) or (not al_num_eq(al_at(av, 0), 31))):
        return None
    else:
        ea = xcl_ea(st, mem)
        k = al_at(ea, 0)
        sp = xcl_rv(st, 31)
        pol = (al_at(av, 4) if (al_len(av) > 4) else None)
        if al_num_eq(k, 1):
            return "unbounded offset in AArch64 stack access"
        elif (al_num_eq(k, 0) and
            al_num_eq(al_at(mem, 4), 1) and
            (not (pol is None)) and
            al_num_eq(al_at(ea, 1), al_at(ea, 2)) and
            al_truthy(xcl_shim_stack_arg_ok_p("aarch64", pol, al_at(ea, 1), al_wrap((al_at(ea, 2) + al_at(mem, 3)))))):
            return None
        elif (al_num_eq(k, 0) and
            ((not al_num_eq(xcl_k(sp), 5)) or
                (al_at(ea, 1) < xcl_sphi(sp)) or
                (al_wrap((al_at(ea, 2) + al_at(mem, 3))) > 0))):
            return "stack access outside the allocated frame"
        else:
            return None

# Transfer of one non-branch instruction under arch info av (vec spk fk vkeys pubm [pol arch]): (pair state errors).
def xcl_step(st, ins, av):
    op = al_at(ins, 1)
    fk = al_at(av, 1)
    pubm = al_at(av, 3)
    pol = (al_at(av, 4) if (al_len(av) > 4) else None)
    pk = (0 if (pol is None) else al_at(pol, 0))
    arch = (al_at(av, 5) if (al_len(av) > 5) else "")
    ml = xcl_mload_ex(st, ins, pubm, pol, arch)
    lv = head(ml)
    tc_err = xcl_shim_tc_reg_err(arch, pk, ins)
    err = (
        tc_err
        if al_truthy(tc_err)
        else al_or(xcl_a64_frame_err(st, ins, av), lambda: al_or(tail(ml), lambda: xcl_saddr_err(st, ins)))
    )
    e0 = (None if (err is None) else [err])
    sv = xcl_jkeys(st, al_at(ins, 3), (-1 if al_num_eq(lv, -1) else lv))
    gv = (1 if al_num_eq(sv, -1) else sv)
    if al_num_eq(op, 14):
        return cons(st, None)
    elif (op >= 8):
        if (op <= 10):
            return xcl_step_stack(st, ins, op, av)
        elif al_num_eq(op, 11):
            return xcl_finish(st, ins, xcl_addi_v_ex(xcl_rv(st, head(al_at(ins, 3))), al_at(ins, 9), pk), av, e0)
        elif al_num_eq(op, 12):
            lv_2 = xcl_lea_v_ex(st, al_at(ins, 4), pk)
            return xcl_finish(st, ins, (lv_2 if (al_at(ins, 3) is None) else xcl_join(xcl_jkeys(st, al_at(ins, 3), -1), lv_2)), av, e0)
        elif al_num_eq(op, 13):
            return xcl_finish(st, ins, xcl_norm(gv), av, (cons("bit scan of a secret operand", e0) if al_num_eq(gv, 2) else e0))
        elif al_num_eq(op, 16):
            return xcl_finish(st, ins, (xcl_pv(al_at(ins, 9)) if al_num_eq(xcl_k(gv), 1) else xcl_norm(gv)), av, e0)
        elif al_num_eq(op, 17):
            return xcl_finish(st, ins, xcl_norm(gv), av, (cons("secret variable shift count", e0) if al_num_eq(xcl_rv(st, al_at(ins, 9)), 2) else e0))
        else:
            return xcl_finish(st, ins, xcl_add2_v(xcl_rv(st, head(al_at(ins, 3))), xcl_rv(st, nth(1, al_at(ins, 3)))), av, e0)
    elif al_num_eq(op, 2):
        return xcl_finish(st, ins, (14 if (al_num_eq(pk, 6) and al_num_eq(al_at(ins, 9), 1)) else xcl_pv(al_at(ins, 9))), av, e0)
    elif al_num_eq(op, 1):
        return xcl_finish(st, ins, (
            lambda v:
                (1 if (al_num_eq(xcl_k(v), 6) and (not al_num_eq(pk, 6))) else v)
        )((xcl_rv(st, head(al_at(ins, 3))) if al_num_eq(lv, -1) else lv)), av, e0)
    else:
        return xcl_finish(st, ins, xcl_norm(gv), av, e0)

# Refine the last unsigned compare a < b / a <= b on a branch edge (taken = t): class 1 jb/lo, 2 jae/hs, 3 jbe/ls,
# 4 ja/hi.
def xcl_refine(st, ins, taken: bool):
    cls = al_at(ins, 9)
    a = xcl_rv(st, 81)
    lt = (al_bool(al_num_eq(cls, 1)) if al_truthy(taken) else al_bool(al_num_eq(cls, 2)))
    le = (al_bool(al_num_eq(cls, 3)) if al_truthy(taken) else al_bool(al_num_eq(cls, 4)))
    if ((a < 0) or (not (al_truthy(lt) or al_truthy(le))) or (not al_num_eq(xcl_k(xcl_rv(st, a)), 1))):
        return st
    else:
        b = xcl_rv(st, 82)
        bound = (xcl_rv(st, 83) if (b < 0) else xcl_ub(xcl_rv(st, b)))
        nb = (al_wrap((bound - 1)) if al_truthy(lt) else bound)
        ua = xcl_ub(xcl_rv(st, a))
        if (bound < 0):
            return st
        else:
            return xcl_set(st, a, xcl_pv((xcl_max(nb, 0) if (ua < 0) else xcl_min(ua, xcl_max(nb, 0)))))

# Record error msg at instruction i under category key k: a later message of the same instruction and category
# (from a larger fixpoint state) replaces the earlier one.
def xcl_err_k(cx, i: int, k: str, msg: str):
    ins = cx.get("ins").get(i)
    key = (str(i) + ":" + k)
    m = ("+0x" + xcl_hex((cx.get("size") if (ins is None) else al_at(ins, 11))) + ("" if (ins is None) else (" " + al_at(ins, 6))) + ": " + msg)
    if (key in cx.get("eset")):
        return map_put(cx, "eset", map_put(cx.get("eset"), key, m))
    else:
        return map_put(map_put(cx, "eset", map_put(cx.get("eset"), key, m)), "errs", cons(key, cx.get("errs")))

# Record error msg at instruction i (deduplicated by message).
def xcl_err(cx, i: int, msg: str):
    return xcl_err_k(cx, i, msg, msg)

# Record every message of errs at instruction i.
def xcl_errs(cx, i: int, errs):
    if (errs is None):
        return cx
    else:
        return xcl_errs(xcl_err(cx, i, head(errs)), i, tail(errs))

# Join st into the state of leader j0 with st's verdict count (widening after 64 visits) and queue that key when it
# changed; a nil st (infeasible edge) is dropped.
def xcl_prop(cx, j0: int, st):
    if (st is None):
        return cx
    else:
        j = al_wrap((al_wrap((j0 * 8)) + xcl_rv(st, 84)))
        sts = cx.get("st")
        old = sts.get(j)
        vis = al_wrap((1 + al_map_get_or(cx.get("vis"), j, 0)))
        cx1 = map_put(cx, "vis", map_put(cx.get("vis"), j, vis))
        if (old is None):
            return map_put(map_put(cx1, "st", map_put(sts, j, st)), "wl", cons(j, cx1.get("wl")))
        else:
            nw = xcl_sjoin(old, st, al_bool((vis > 64)))
            if al_truthy(xcl_seq(nw, old)):
                return cx1
            else:
                return map_put(map_put(cx1, "st", map_put(sts, j, nw)), "wl", cons(j, cx1.get("wl")))

# Check that no branch can enter a verdict sequence after its first instruction.
def xcl_verdict_linear(lo: int, hi: int, leaders):
    return (
        True
        if (lo > hi)
        else (xcl_verdict_linear(al_wrap((lo + 1)), hi, leaders) if (not (lo in leaders)) else None)
    )

# The AArch64 ChaCha verdict must test both tag words from ctx+56. Pin the contiguous six-word sequence
# (tag pointer load, two tag loads, two XORs, ORR); the only variable encoding is the CBZ target.
def xcl_cc_verdict(cx, i: int, ins, st, key: int):
    sig = cx.get("cc-verdict")
    off = al_wrap((al_at(ins, 11) - 24))
    return (
        True
        if (sig is None)
        else (
            (
                (
                    (
                        (
                            string_eq_at(cx.get("code"), al_wrap((cx.get("base") + off)), sig)
                            if al_truthy(xcl_verdict_linear(al_wrap((i - 5)), i, cx.get("lead")))
                            else None
                        )
                        if al_num_eq(xcl_rv(st, 15), 3)
                        else None
                    )
                    if al_num_eq(al_at(ins, 9), 10)
                    else None
                )
                if al_num_eq(key, 8)
                else None
            )
            if (off >= 0)
            else None
        )
    )

# Check that a conditional branch tests public data, or directly tests a declared OR fold / vptest verdict.
# Both x86-64 (jz/jnz only) and AArch64 (cbz/cbnz only) require a zero test with no edge bypassing the fold.
def xcl_cond_chk(cx, i: int, ins, st, prev):
    fk = al_at(cx.get("av"), 1)
    key = (fk if al_num_eq(al_at(ins, 1), 3) else head(al_at(ins, 3)))
    if (not al_num_eq(xcl_rv(st, key), 2)):
        return cons(cx, None)
    elif ((not (prev is None)) and
        al_truthy(al_at(prev, 7)) and
        al_truthy(member(key, al_at(prev, 2))) and
        (al_at(cx.get("pol"), 1) > 0) and
        al_truthy((
            (al_bool((not (i in cx.get("lead")))) if al_truthy(member(al_at(ins, 9), [10, 11])) else None)
            if al_equal(cx.get("arch"), "aarch64")
            else (al_bool((not (i in cx.get("lead")))) if al_truthy(member(al_at(ins, 9), [5, 6])) else None)
        )) and
        al_truthy(xcl_cc_verdict(cx, i, ins, st, key))):
        return cons(map_put(cx, "vd", map_put(cx.get("vd"), i, True)), True)
    else:
        return cons(xcl_err(cx, i, "conditional branch on secret data"), None)

# Conditional branch at i: count a verdict on this path (failing when one path takes more than the declared number,
# e.g. a verdict inside an early-exit compare loop), then propagate both refined edges (or check external shim edge).
def xcl_walk_cbr(cx, i: int, ins, st, prev):
    r = xcl_cond_chk(cx, i, ins, st, prev)
    cx1 = head(r)
    st1 = (xcl_set(st, 84, al_wrap((1 + xcl_rv(st, 84)))) if al_truthy(tail(r)) else st)
    mx = al_at(cx.get("pol"), 1)
    tgt = al_at(ins, 5)
    if (al_truthy(tail(r)) and (xcl_rv(st1, 84) > mx)):
        return xcl_err(cx1, i, ("verdict branch inside a loop or taken more than the declared " + str(mx) + " time(s) on one path"))
    else:
        st_t = xcl_zref(xcl_refine(st1, ins, True), ins, True)
        st_f = xcl_zref(xcl_refine(st1, ins, None), ins, None)
        cx2 = ((cx1 if (st_t is None) else xcl_ret_ext(cx1, i, st_t)) if al_num_eq(tgt, -2) else (cx1 if al_num_eq(tgt, -3) else xcl_prop(cx1, tgt, st_t)))
        return xcl_prop(cx2, al_wrap((i + 1)), st_f)

# Zero/nonzero refinement of a public register on a cbz/cbnz edge (slot 9: 10..13) or x86-64 `test r, r; je/jne`
# edge (slot 9: 5 je, 6 jne with compare slot `st[83] == -2`): nil when the edge is infeasible.
def xcl_zref(st, ins, taken: bool):
    cls = al_at(ins, 9)
    if ((al_num_eq(cls, 5) or al_num_eq(cls, 6)) and
        (xcl_rv(st, 81) >= 0) and
        al_num_eq(xcl_rv(st, 82), -1) and
        al_num_eq(xcl_rv(st, 83), -2)):
        r = xcl_rv(st, 81)
        v = xcl_rv(st, r)
        zero = (taken if al_num_eq(cls, 5) else al_bool((not al_truthy(taken))))
        if (al_truthy(zero) and al_num_eq(xcl_k(v), 6)):
            return None
        elif ((not al_truthy(zero)) and al_num_eq(xcl_ub(v), 0)):
            return None
        else:
            return st
    elif ((cls < 10) or (cls > 13)):
        return st
    else:
        r = head(al_at(ins, 3))
        v = xcl_rv(st, r)
        zero = (taken if al_num_eq((cls & 1), 0) else al_bool((not al_truthy(taken))))
        if (al_truthy(zero) and (cls >= 12)):
            return st
        elif (al_truthy(zero) and al_num_eq(xcl_k(v), 6)):
            return None
        elif (al_truthy(zero) and al_num_eq(xcl_k(v), 1)):
            return xcl_set(st, r, xcl_pv(0))
        elif al_truthy(zero):
            return st
        elif al_num_eq(xcl_ub(v), 0):
            return None
        elif al_num_eq(v, 1):
            return xcl_set(st, r, 6)
        else:
            return st

# Register name of key k for diagnostics.
def xcl_kname(cx, k: int) -> str:
    if al_equal(cx.get("arch"), "aarch64"):
        if (k >= 32):
            return ("v" + str(al_wrap((k - 32))))
        else:
            return ("x" + str(k))
    elif (k < 16):
        return ("r" + str(k))
    elif (k < 48):
        return ("xmm" + str(al_wrap((k - 16))))
    else:
        return ("ymm" + str(al_wrap((k - 48))) + ".hi")

# Secret-holding keys among ks.
def xcl_sec_keys(st, ks, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xcl_sec_keys(st, tail(ks), (cons(head(ks), acc) if al_num_eq(xcl_rv(st, head(ks)), 2) else acc))

# ECC arithmetic leaves (`pk == 3`) and AArch64 TC helpers (`pk == 7`) must leave GPRs and flags free of secrets.
def xcl_ret_ecc(cx, i: int, st):
    pk = al_at(cx.get("pol"), 0)
    if al_num_eq(pk, 3):
        lim = (31 if al_equal(cx.get("arch"), "aarch64") else 16)
        ks = xcl_sec_keys(st, xcl_range(0, lim, [80]), None)
        if (ks is None):
            return cx
        else:
            return xcl_err_k(cx, i, "gpr", "missing zeroization: secret left in ECC registers or flags at ret")
    elif al_num_eq(pk, 7):
        ks = xcl_sec_keys(st, [16, 17, 80], None)
        if (ks is None):
            return cx
        else:
            return xcl_err_k(cx, i, "gpr", "missing zeroization: secret left in TC helper scratch registers or flags at ret")
    else:
        return cx

# External transfer check (tail-jump `tgt == -2` or `alien_<op>` fallthrough): enforces `xcl-ret` plus zero secrets
# in ALL GPRs and flags so a shim can never pass a secret scalar into a public-arg entry point or `rt_zc_*`.
def xcl_ret_ext(cx, i: int, st):
    cx1 = xcl_ret(cx, i, st)
    lim = (31 if al_equal(cx.get("arch"), "aarch64") else 16)
    ks = xcl_sec_keys(st, xcl_range(0, lim, [80]), None)
    if (ks is None):
        return cx1
    else:
        return xcl_err_k(cx1, i, "ext-gpr", "secret left in GPR or flags across external shim transfer")

# Check stack balance, AArch64 link register taint, and the register and frame wipe requirements at each return.
def xcl_ret(cx, i: int, st):
    av = cx.get("av")
    sp = xcl_rv(st, al_at(av, 0))
    cx0 = (cx if al_num_eq(sp, xcl_spv(0, 0)) else xcl_err(cx, i, "unbalanced stack pointer at ret"))
    cx1 = (
        xcl_err(cx0, i, "secret link register x30 at ret")
        if (al_equal(cx.get("arch"), "aarch64") and al_num_eq(xcl_rv(st, 30), 2))
        else cx0
    )
    cx1_2 = xcl_ret_ecc(cx1, i, st)
    vs = xcl_sec_keys(st, append(cx.get("wipe-gprs"), al_at(av, 2)), None)
    cx2 = (
        cx1_2
        if (vs is None)
        else xcl_err_k(cx1_2, i, "vec", ("missing zeroization: secret left in " + string_join(xcl_mapl((lambda k: xcl_kname(cx, k)), vs), ",") + " at ret"))
    )
    cs = xcl_sec_keys_c(st, map_keys(al_at(st, 1)), None)
    if (cs is None):
        return cx2
    else:
        return xcl_err_k(cx2, i, "stack", ("missing zeroization: " + str(xav_list_len(cs)) + " stack cells hold secret data at ret (" + xcl_cell_span(cs) + ")"))

# Secret frame cells among ks.
def xcl_sec_keys_c(st, ks, acc):
    if (ks is None):
        return acc
    else:
        return xcl_sec_keys_c(st, tail(ks), (cons(head(ks), acc) if al_num_eq(xcl_cget(st, head(ks)), 2) else acc))

# "entry_sp-0x..+0x.." span of cells cs.
def xcl_cell_span(cs) -> str:
    lo = xcl_lmin(cs, head(cs))
    hi = al_wrap((0 - xcl_lmin(xcl_mapl((lambda c: al_wrap((0 - c))), cs), al_wrap((0 - head(cs))))))
    return ("entry_sp-0x" + xcl_hex(al_wrap((0 - xcl_coff(lo)))) + " .. entry_sp-0x" + xcl_hex(al_wrap((0 - xcl_coff(hi)))))

# Walk from instruction i with state st (prev = previous instruction of this walk).
def xcl_walk(cx, i: int, st, prev):
    if (i >= cx.get("n")):
        if al_truthy(xcl_shim_fallthrough_ok_p(cx)):
            return xcl_ret_ext(cx, i, st)
        else:
            return xcl_err(cx, i, "execution falls off the end of the leaf")
    else:
        ins = cx.get("ins").get(i)
        op = al_at(ins, 1)
        pk = al_at(cx.get("pol"), 0)
        arch = cx.get("arch")
        tc_e = xcl_shim_tc_reg_err(arch, pk, ins)
        th_e = xcl_shim_tc_helper_err(pk, ins)
        cx0 = map_put(cx, "seen", map_put(cx.get("seen"), i, True))
        cx1 = (cx0 if (tc_e is None) else xcl_err(cx0, i, tc_e))
        cx_2 = (cx1 if (th_e is None) else xcl_err(cx1, i, th_e))
        if al_num_eq(op, 7):
            return xcl_err(cx_2, i, ("forbidden or unmodeled instruction: " + al_at(ins, 6)))
        elif al_num_eq(op, 6):
            return xcl_ret(cx_2, i, st)
        elif al_num_eq(op, 5):
            tgt = al_at(ins, 5)
            if al_num_eq(tgt, -2):
                return xcl_ret_ext(cx_2, i, st)
            elif al_num_eq(tgt, -3):
                return cx_2
            else:
                return xcl_prop(cx_2, tgt, st)
        elif (al_num_eq(op, 3) or al_num_eq(op, 4)):
            return xcl_walk_cbr(cx_2, i, ins, st, prev)
        else:
            r = (xcl_shim_step_call(st, ins, cx_2) if al_num_eq(op, 18) else (xcl_shim_step_op(st, ins, i, cx_2) if (op >= 19) else xcl_step(st, ins, cx_2.get("av"))))
            cm = cx_2.get("catch-map")
            ci = (None if (cm is None) else cm.get(i))
            st_nxt = (
                xcl_set(head(r), head(al_at(ins, 2)), xcl_global_with_ci(ci))
                if (al_num_eq(op, 12) and (not (ci is None)) and pairp(al_at(ins, 2)))
                else head(r)
            )
            cx1_2 = xcl_errs(cx_2, i, tail(r))
            cx2 = (xcl_shim_prop_catch(cx1_2, i, ins, st_nxt) if al_num_eq(op, 18) else cx1_2)
            j = al_wrap((i + 1))
            if (j in cx2.get("lead")):
                return xcl_prop(cx2, j, st_nxt)
            else:
                return xcl_walk(cx2, j, st_nxt, ins)

# Run the worklist to a fixpoint (fails closed after `fuel` walks).
def xcl_fix(cx, fuel: int):
    wl = cx.get("wl")
    if (wl is None):
        return cx
    elif (fuel <= 0):
        return xcl_err(map_put(cx, "wl", None), 0, "taint fixpoint did not converge")
    else:
        cx1 = map_put(cx, "wl", tail(wl))
        return xcl_fix(xcl_walk(cx1, (head(wl) >> 3), cx1.get("st").get(head(wl)), None), al_wrap((fuel - 1)))

# Instruction record constructor.
def xcl_ins(n: int, op: int, dsts, srcs, mem, tgt: int, txt: str):
    return [n, op, dsts, srcs, mem, tgt, txt, None, None, 0, None, 0]

# Forbidden / undecodable instruction of length n.
def xcl_bad(n: int, txt: str):
    return xcl_ins(n, 7, None, None, None, -1, txt)

# Public-constant instruction writing keys ds with constant imm (-1 = unknown).
def xcl_pub(n: int, ds, imm: int, txt: str):
    return vec_set(xcl_ins(n, 2, ds, None, None, -1, txt), 9, imm)

# Mem operand with width w and direction dir.
def xcl_memw(m, w: int, dir: int):
    return [al_at(m, 0), al_at(m, 1), al_at(m, 2), w, dir, al_at(m, 5)]

# Decode loop: records (map idx -> ins), offsets (map off -> idx), errors; stops at the first undecodable byte.
def xcl_dec_loop(code: str, p: int, end: int, base: int, addr: int, arch: str, i: int, im, om, errs):
    if (p >= end):
        return [im, om, i, errs]
    else:
        ins0 = (
            xcl_a64_dec(code, p, end, al_wrap((addr + al_wrap((p - base)))))
            if al_equal(arch, "aarch64")
            else xcl_x86_dec(code, p, end, al_wrap((addr + al_wrap((p - base)))))
        )
        n = al_at(ins0, 0)
        off = al_wrap((p - base))
        ins = vec_set(ins0, 11, off)
        e = (("+0x" + xcl_hex(off) + ": truncated or undecodable instruction bytes") if ((n <= 0) or (al_wrap((p + n)) > end)) else (("+0x" + xcl_hex(off) + " " + al_at(ins, 6) + ": forbidden or unmodeled instruction") if al_num_eq(al_at(ins, 1), 7) else None))
        if ((n <= 0) or (al_wrap((p + n)) > end)):
            return [im, om, i, cons(e, errs)]
        else:
            return xcl_dec_loop(code, al_wrap((p + n)), end, base, addr, arch, al_wrap((i + 1)), map_put(im, i, ins), map_put(om, off, i), (errs if (e is None) else cons(e, errs)))

# Resolve branch targets (absolute addresses -> instruction indices) and the leader set: (vec im lead errs).
# For C-ABI shims (`pk >= 4`), also validates exact-allowlisted external branches and direct `call`/`bl` targets.
def xcl_resolve(im, om, n: int, addr: int, i: int, lead, errs):
    return xcl_resolve_ex(im, om, n, addr, i, lead, errs, "", [2, 0], None)

# Policy- and symbol-aware branch/call resolver.
def xcl_resolve_ex(im, om, n: int, addr: int, i: int, lead, errs, arch: str, pol, asym):
    if (i >= n):
        return [im, lead, errs]
    else:
        ins = im.get(i)
        op = al_at(ins, 1)
        pk = al_at(pol, 0)
        br = (al_bool(al_num_eq(op, 3)) or (al_bool(al_num_eq(op, 4)) or al_bool(al_num_eq(op, 5))))
        ti = (om.get(al_wrap((al_at(ins, 5) - addr))) if al_truthy(br) else None)
        lead1 = (map_put(lead, al_wrap((i + 1)), True) if (al_truthy(br) or al_num_eq(op, 6)) else lead)
        if ((pk < 4) and (op >= 19)):
            return xcl_resolve_ex(im, om, n, addr, al_wrap((i + 1)), lead1, cons(
                ("+0x" + xcl_hex(al_at(ins, 11)) + " " + al_at(ins, 6) + ": forbidden or unmodeled instruction"),
                errs
            ), arch, pol, asym)
        elif al_num_eq(op, 18):
            tnm = (None if (asym is None) else asym.get(al_at(ins, 5)))
            ck = (xcl_shim_call_kind(arch, pol, tnm) if (pk >= 4) else None)
            if (ck is None):
                return xcl_resolve_ex(im, om, n, addr, al_wrap((i + 1)), lead1, cons(
                    ("+0x" + xcl_hex(al_at(ins, 11)) + " " + al_at(ins, 6) + (
                        " (leaves must not call out): forbidden or unmodeled instruction"
                        if (pk < 4)
                        else (": unallowlisted call target " + (("0x" + xcl_hex(al_at(ins, 5))) if (tnm is None) else tnm))
                    )),
                    errs
                ), arch, pol, asym)
            else:
                return xcl_resolve_ex(map_put(im, i, vec_set(ins, 10, ck)), om, n, addr, al_wrap((i + 1)), lead1, errs, arch, pol, asym)
        elif (not al_truthy(br)):
            return xcl_resolve_ex(im, om, n, addr, al_wrap((i + 1)), lead1, errs, arch, pol, asym)
        elif (ti is None):
            tnm = (None if (asym is None) else asym.get(al_at(ins, 5)))
            ek = (xcl_shim_ext_branch_kind(pol, op, tnm) if (pk >= 4) else -1)
            if (ek < -1):
                return xcl_resolve_ex(map_put(im, i, vec_set(ins, 5, ek)), om, n, addr, al_wrap((i + 1)), lead1, errs, arch, pol, asym)
            else:
                return xcl_resolve_ex(im, om, n, addr, al_wrap((i + 1)), lead1, cons(
                    ("+0x" + xcl_hex(al_at(ins, 11)) + " " + al_at(ins, 6) + ": branch target outside the leaf or inside an instruction"),
                    errs
                ), arch, pol, asym)
        else:
            return xcl_resolve_ex(map_put(im, i, vec_set(ins, 5, ti)), om, n, addr, al_wrap((i + 1)), map_put(lead1, ti, True), errs, arch, pol, asym)

# The x86-64 ECC arithmetic leaves share the stricter register scrub policy and allow no verdict branches.
def xcl_x64_ecc_leaves():
    return [
        "rt_fe25519_mul_hw",
        "rt_fe25519_sq_hw",
        "rt_fe25519_add_hw",
        "rt_fe25519_sub_hw",
        "rt_p256_mont_mul_hw",
        "rt_p256_mont_sq_hw",
        "rt_p256_add_hw",
        "rt_p256_sub_hw",
        "rt_p256_dbl_hw",
        "rt_p256_madd_hw",
        "rt_fe25519_ed_dbl_hw",
        "rt_fe25519_ed_add_hw",
        "rt_ecc_lookup_hw",
        "rt_p384_mont_mul_hw",
        "rt_p384_mont_sq_hw",
        "rt_p384_add_hw",
        "rt_p384_sub_hw",
        "rt_p384_lookup_hw",
        "rt_mont_mul_hw",
        "rt_mont_sqr_hw",
        "rt_mont_gather_hw",
        "rt_mont_rmodn_hw"
    ]

# Policy of a known leaf: (vec kind max-verdicts [strict-cc or GPR wipe list]), or nil for unknown symbols. Kind 0 is a
# probe (public inputs only), 1 is a context pointer in the first argument, 2 is pointer arguments, and 3 is
# pointer arguments with the ECC register and flag scrub.
def xcl_policy(arch: str, name: str):
    tbl = (
        [
            ["rt_aead_hw_probe", 0, 0],
            ["rt_sha512_hw_probe", 0, 0],
            ["rt_pqc_hw_probe", 0, 0],
            ["rt_aead_aes128_ecb_hw", 1, 0, [1, 2, 3, 4, 9]],
            ["rt_aead_aes_ecb_hw", 1, 0, [1, 2, 3, 4, 5, 6, 7, 8, 9]],
            ["rt_aead_aes128_cbcmac_hw", 1, 0, [1, 2, 3, 4, 9]],
            ["rt_aead_aes128_ctr_hw", 1, 0, [1, 2, 3, 4, 9, 13, 14]],
            ["rt_aead_aes128_gcm_hw", 1, 1],
            ["rt_aead_aes256_gcm_hw", 1, 1],
            ["rt_aead_chacha20_avx2", 1, 1, sym("strict-cc")],
            ["rt_sha512_blocks_hw", 2, 0],
            ["rt_keccak1x_hw", 2, 0],
            ["rt_sha256_blocks_shani", 2, 0],
            ["rt_sha1_blocks_shani", 2, 0],
            ["rt_ntt_a64", 2, 0],
            ["rt_pqmul_a64", 2, 0]
        ]
        if al_equal(arch, "aarch64")
        else [
            ["rt_aead_hw_probe", 0, 0],
            ["rt_sha512_hw_probe", 0, 0],
            ["rt_pqc_hw_probe", 0, 0],
            ["rt_aead_aes128_ecb_hw", 1, 0],
            ["rt_aead_aes_ecb_hw", 1, 0],
            ["rt_aead_aes128_cbcmac_hw", 1, 0],
            ["rt_aead_aes128_ctr_hw", 1, 0],
            ["rt_aead_aes128_gcm_hw", 1, 1],
            ["rt_aead_aes256_gcm_hw", 1, 1],
            ["rt_aead_chacha20_avx2", 1, 1],
            ["rt_aead_chacha20_avx512", 1, 1],
            ["rt_aead_aes256_gcm_siv_hw", 1, 1],
            ["rt_argon2_fill_block_avx512", 2, 0],
            ["rt_argon2_fill_block_avx2", 2, 0],
            ["rt_sha512_blocks_hw", 2, 0],
            ["rt_sha512_blocks_avx512", 2, 0],
            ["rt_keccak1x_hw", 2, 0],
            ["rt_keccak1x_avx512", 2, 0],
            ["rt_keccak1x_absorb_avx512", 2, 0],
            ["rt_keccak4x_hw", 2, 0],
            ["rt_ntt_avx2", 2, 4],
            ["rt_pqmul_avx2", 2, 2],
            ["rt_sha256_blocks_shani", 2, 0],
            ["rt_sha1_blocks_shani", 2, 0]
        ]
    )
    if (al_equal(arch, "x86-64") and
        (al_equal(name, "rt_ecc_hw_probe") or al_equal(name, "rt_modexp_hw_probe"))):
        return [0, 0]
    elif (al_equal(arch, "x86-64") and al_truthy(member(name, xcl_x64_ecc_leaves()))):
        return [3, 0]
    else:
        p = xcl_policy_find(tbl, name)
        if (p is None):
            return xcl_shim_policy(arch, name)
        else:
            return p

# Linear lookup in a policy table.
def xcl_policy_find(tbl, name: str):
    if (tbl is None):
        return None
    elif al_equal(caar(tbl), name):
        row = cdar(tbl)
        if (tail(tail(row)) is None):
            return [head(row), nth(1, row)]
        else:
            return [head(row), nth(1, row), nth(2, row)]
    else:
        return xcl_policy_find(tail(tbl), name)

# Every known leaf (and C-ABI crypto shim) name of arch.
def xcl_known_leaves(arch: str):
    return xav_append_fast(
        (
            [
                "rt_aead_hw_probe",
                "rt_sha512_hw_probe",
                "rt_pqc_hw_probe",
                "rt_aead_aes128_ecb_hw",
                "rt_aead_aes_ecb_hw",
                "rt_aead_aes128_cbcmac_hw",
                "rt_aead_aes128_ctr_hw",
                "rt_aead_aes128_gcm_hw",
                "rt_aead_aes256_gcm_hw",
                "rt_aead_chacha20_avx2",
                "rt_sha512_blocks_hw",
                "rt_keccak1x_hw",
                "rt_sha256_blocks_shani",
                "rt_sha1_blocks_shani",
                "rt_ntt_a64",
                "rt_pqmul_a64"
            ]
            if al_equal(arch, "aarch64")
            else xav_append_fast(
                [
                    "rt_aead_hw_probe",
                    "rt_sha512_hw_probe",
                    "rt_pqc_hw_probe",
                    "rt_aead_aes128_ecb_hw",
                    "rt_aead_aes_ecb_hw",
                    "rt_aead_aes128_cbcmac_hw",
                    "rt_aead_aes128_ctr_hw",
                    "rt_aead_aes128_gcm_hw",
                    "rt_aead_aes256_gcm_hw",
                    "rt_aead_chacha20_avx2",
                    "rt_aead_chacha20_avx512",
                    "rt_aead_aes256_gcm_siv_hw",
                    "rt_argon2_fill_block_avx512",
                    "rt_argon2_fill_block_avx2",
                    "rt_sha512_blocks_hw",
                    "rt_sha512_blocks_avx512",
                    "rt_keccak1x_hw",
                    "rt_keccak1x_avx512",
                    "rt_keccak1x_absorb_avx512",
                    "rt_keccak4x_hw",
                    "rt_ntt_avx2",
                    "rt_pqmul_avx2",
                    "rt_sha256_blocks_shani",
                    "rt_sha1_blocks_shani",
                    "rt_ecc_hw_probe",
                    "rt_modexp_hw_probe"
                ],
                xcl_x64_ecc_leaves()
            )
        ),
        xcl_shim_known_names(arch)
    )

# Arch info (vec sp-key flags-key vector-keys pubm [pol arch]) for policy kind pk.
def xcl_av(arch: str, pk: int):
    if al_equal(arch, "aarch64"):
        return [31, 80, xcl_range(32, 64, None), al_bool(al_num_eq(pk, 0))]
    else:
        return [4, 80, xcl_range(16, 80, None), al_bool(al_num_eq(pk, 0))]

# Policy-carrying variant of `xcl-av` used inside `xcl-audit-ex`.
# local
def xcl_av_pol(arch: str, pol):
    pk = al_at(pol, 0)
    if al_equal(arch, "aarch64"):
        return [31, 80, xcl_range(32, 64, None), al_bool(al_num_eq(pk, 0)), pol, arch]
    else:
        return [4, 80, xcl_range(16, 80, None), al_bool(al_num_eq(pk, 0)), pol, arch]

# List of (f x) for every x of xs.
def xcl_mapl(f, xs):
    return xcl_mapl_loop(f, xs, None)

# Accumulating loop of `xcl-mapl`.
def xcl_mapl_loop(f, xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xcl_mapl_loop(f, tail(xs), cons(f(head(xs)), acc))

# Minimum of the integers xs and m.
def xcl_lmin(xs, m: int) -> int:
    if (xs is None):
        return m
    else:
        return xcl_lmin(tail(xs), xcl_min(m, head(xs)))

# Print every string of xs indented.
# !caps: !io
def xcl_print_all(xs):
    if (xs is None):
        return 0
    else:
        print(("  " + head(xs)))
        return xcl_print_all(tail(xs))

# Integers lo..hi-1.
def xcl_range(lo: int, hi: int, acc):
    if (lo >= hi):
        return reverse(acc)
    else:
        return xcl_range(al_wrap((lo + 1)), hi, cons(lo, acc))

# Fail closed on instructions that no path reaches (other than nop padding): they may be inline data.
def xcl_unreached(cx, i: int, n: int, acc):
    if (i < n):
        return xcl_unreached(cx, al_wrap((i + 1)), n, (
            acc
            if ((i in cx.get("seen")) or al_num_eq(al_at(cx.get("ins").get(i), 1), 14))
            else cons(i, acc)
        ))
    elif (acc is None):
        return cx
    else:
        return xcl_err(cx, head(reverse(acc)), (str(xav_list_len(acc)) + " unreachable non-padding instruction(s) (possible inline data)"))

# Context map from a flat key/value list.
def xcl_cx_new(kv, m):
    if (kv is None):
        return m
    else:
        return xcl_cx_new(tail(tail(kv)), map_put(m, head(kv), head(tail(kv))))

# Insert every leader index of `xs` into leader map `m`.
# local
def xcl_add_leaders(m, xs):
    if (xs is None):
        return m
    else:
        return xcl_add_leaders(map_put(m, head(xs), True), tail(xs))

# Audit the leaf bytes code[p, p + size) at address addr: (vec ok-p errors n-insns n-verdicts).
def xcl_audit(code: str, p: int, size: int, addr: int, arch: str, sym_2: str, pol):
    return xcl_audit_ex(code, p, size, addr, arch, sym_2, pol, None, None)

# Symbol- and relocation-aware leaf/shim audit: `asym` maps address -> ELF symbol name, `relas` carries `.rela.text`.
def xcl_audit_ex(code: str, p: int, size: int, addr: int, arch: str, sym_2: str, pol, asym, relas):
    d = xcl_dec_loop(code, p, al_wrap((p + size)), p, addr, arch, 0, {}, {}, None)
    n = al_at(d, 2)
    pk = al_at(pol, 0)
    r = xcl_resolve_ex(al_at(d, 0), al_at(d, 1), n, addr, 0, map_put({}, 0, True), al_at(d, 3), arch, pol, asym)
    rc = xcl_shim_check_relas(relas, al_at(r, 0), al_at(d, 1), n, addr, size, arch, pk, asym)
    r_errs = xav_append_fast(al_at(rc, 2), al_at(r, 2))
    lead = xcl_add_leaders(al_at(r, 1), al_at(rc, 1))
    av = xcl_av_pol(arch, pol)
    ctxk = (0 if al_equal(arch, "aarch64") else 7)
    init_regs = ([cons(ctxk, 3)] if al_num_eq(pk, 1) else ([cons(28, 11), cons(9, 35)] if al_num_eq(pk, 7) else ([cons(2, 2)] if (al_equal(arch, "x86-64") and
        (al_equal(sym_2, "rt_p256_madd_hw") or
            al_equal(sym_2, "rt_fe25519_ed_add_hw") or
            al_equal(sym_2, "rt_mont_gather_hw") or
            al_equal(sym_2, "rt_p384_lookup_hw"))) else ([cons(8, 2)] if (al_equal(arch, "x86-64") and al_equal(sym_2, "rt_ecc_lookup_hw")) else None))))
    st0 = xcl_init_st(al_at(av, 0), init_regs)
    extra = (al_at(pol, 2) if ((pk < 4) and (al_len(pol) > 2)) else None)
    strict_cc = al_eq(extra, sym("strict-cc"))
    cc_sig = (
        xcl_unhex("ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa", 0, None)
        if al_truthy(strict_cc)
        else None
    )
    cx0 = xcl_cx_new([
        "cc-verdict",
        cc_sig,
        "wipe-gprs",
        (None if al_truthy(strict_cc) else extra),
        "code",
        code,
        "base",
        p,
        "addr",
        addr,
        "asym",
        asym,
        "catch-map",
        al_at(rc, 0),
        "ins",
        al_at(r, 0),
        "n",
        n,
        "lead",
        lead,
        "st",
        map_put({}, 0, st0),
        "vis",
        {},
        "wl",
        [0],
        "errs",
        None,
        "eset",
        {},
        "vd",
        {},
        "seen",
        {},
        "pol",
        pol,
        "av",
        av,
        "arch",
        arch,
        "sym",
        sym_2,
        "size",
        size
    ], {})
    cx = (cx0 if (al_num_eq(n, 0) or (not (r_errs is None))) else xcl_fix(cx0, 400000))
    cx_2 = (cx if (al_num_eq(n, 0) or (not (r_errs is None))) else xcl_unreached(cx, 0, n, None))
    nv = xav_list_len(map_keys(cx_2.get("vd")))
    errs = xcl_mapl((lambda e: (sym_2 + e)), xav_append_fast(
        reverse(r_errs),
        xcl_mapl((lambda k: cx_2.get("eset").get(k)), reverse(cx_2.get("errs")))
    ))
    errs2 = (cons((sym_2 + ": empty leaf"), errs) if al_num_eq(n, 0) else (cons((sym_2 + ": " + str(nv) + " verdict branches exceed the declared " + str(al_at(pol, 1))), errs) if (nv > al_at(pol, 1)) else errs))
    return [al_bool((errs2 is None)), errs2, n, nv]

# Signed 8-bit and 32-bit immediates at byte q.
def xcl_s8(code: str, q: int) -> int:
    b = al_at(code, q)
    if (b >= 128):
        return al_wrap((b - 256))
    else:
        return b

def xcl_s32(code: str, q: int) -> int:
    u = bytes_u32_at(code, q)
    if (u >= 2147483648):
        return al_wrap((u - 4294967296))
    else:
        return u

# ModRM displacement tail: (vec nbytes mod reg rmreg mem) with mem (vec base index disp 0 0 scale).
def xcl_disp(code: str, p: int, end: int, md: int, rg: int, base: int, idx: int, sc: int, nb: int):
    if al_num_eq(md, 0):
        return [nb, md, rg, -1, [base, idx, 0, 0, 0, sc]]
    elif al_num_eq(md, 1):
        if (p >= end):
            return None
        else:
            return [al_wrap((nb + 1)), md, rg, -1, [base, idx, xcl_s8(code, p), 0, 0, sc]]
    else:
        if (al_wrap((p + 4)) > end):
            return None
        else:
            return [al_wrap((nb + 4)), md, rg, -1, [base, idx, xcl_s32(code, p), 0, 0, sc]]

# SIB byte at p.
def xcl_sib(code: str, p: int, end: int, md: int, rg: int, bx: int, xx: int):
    if (p >= end):
        return None
    else:
        s = al_at(code, p)
        sc = al_wrap((1 << ((s >> 6) & 63)))
        ix = (((s >> 3) & 7) | xx)
        bs = (s & 7)
        idx = (-1 if al_num_eq(ix, 4) else ix)
        if (al_num_eq(md, 0) and al_num_eq(bs, 5)):
            if (al_wrap((p + 5)) > end):
                return None
            else:
                return [6, 0, rg, -1, [-1, idx, xcl_s32(code, al_wrap((p + 1))), 0, 0, sc]]
        else:
            return xcl_disp(code, al_wrap((p + 1)), end, md, rg, (bs | bx), idx, sc, 2)

# ModRM (+ SIB + displacement) at q under REX bits rex: (vec nbytes mod reg rmreg mem), nil when truncated.
def xcl_modrm(code: str, q: int, end: int, rex: int):
    if (q >= end):
        return None
    else:
        m = al_at(code, q)
        md = (m >> 6)
        rg = (((m >> 3) & 7) | (0 if al_num_eq((rex & 4), 0) else 8))
        rm = (m & 7)
        bx = (0 if al_num_eq((rex & 1), 0) else 8)
        xx = (0 if al_num_eq((rex & 2), 0) else 8)
        if al_num_eq(md, 3):
            return [1, 3, rg, (rm | bx), None]
        elif al_num_eq(rm, 4):
            return xcl_sib(code, al_wrap((q + 1)), end, md, rg, bx, xx)
        elif (al_num_eq(md, 0) and al_num_eq(rm, 5)):
            if (al_wrap((q + 5)) > end):
                return None
            else:
                return [5, 0, rg, -1, [-2, -1, xcl_s32(code, al_wrap((q + 1))), 0, 0, 1]]
        else:
            return xcl_disp(code, al_wrap((q + 1)), end, md, rg, (rm | bx), -1, 1, 1)

# Byte register key: without any REX prefix, 4..7 name ah..bh (parts of rax..rbx).
def xcl_b8(r: int, rex: int) -> int:
    if (al_num_eq(rex, 0) and (r >= 4) and (r < 8)):
        return al_wrap((r - 4))
    else:
        return r

# GPR operand width from prefixes.
def xcl_ow(pf: int, rex: int) -> int:
    if (not al_num_eq((rex & 8), 0)):
        return 8
    elif (not al_num_eq((pf & 1), 0)):
        return 2
    else:
        return 4

# Instruction over ModRM operand E (register keys ekl in register form): E is read when er and written when ew,
# plus destination keys ds and source keys ss.
def xcl_eop(n: int, op: int, mr, ekl, w: int, er, ew, ds, ss, txt: str):
    if al_num_eq(al_at(mr, 1), 3):
        return xcl_ins(n, op, (xav_append_fast(ekl, ds) if al_truthy(ew) else ds), (xav_append_fast(ekl, ss) if al_truthy(er) else ss), None, -1, txt)
    else:
        return xcl_ins(n, op, ds, ss, xcl_memw(al_at(mr, 4), w, (3 if (al_truthy(er) and al_truthy(ew)) else (2 if al_truthy(ew) else 1))), -1, txt)

# Base and index register keys of mem (pc-relative and absent ones dropped).
def xcl_mregs(m):
    return xav_append_fast(
        ([al_at(m, 0)] if (al_at(m, 0) >= 0) else None),
        ([al_at(m, 1)] if (al_at(m, 1) >= 0) else None)
    )

# Mark ins as a verdict-capable OR fold / vptest.
def xcl_vd(ins):
    return vec_set(ins, 7, True)

# Condition class of x86 condition code cc for compare refinement (1..4) and verdict zero-test (5=jz, 6=jnz).
def xcl_x86_cls(cc: int) -> int:
    if al_num_eq(cc, 2):
        return 1
    elif al_num_eq(cc, 3):
        return 2
    elif al_num_eq(cc, 6):
        return 3
    elif al_num_eq(cc, 7):
        return 4
    elif al_num_eq(cc, 4):
        return 5
    elif al_num_eq(cc, 5):
        return 6
    else:
        return 0

# Conditional branch record.
def xcl_jcc(n: int, tgt: int, cls: int, txt: str):
    return vec_set(xcl_ins(n, 3, None, [80], None, tgt, txt), 9, cls)

# Prefix scanner: pf bits 1 = 66, 2 = F2, 4 = F3, 8 = GS (0x65), 16 = LOCK (0xF0); rex = 256 | REX byte.
def xcl_x86_pfx(code: str, p0: int, q: int, end: int, addr: int, pf: int, rex: int):
    if ((q >= end) or (al_wrap((q - p0)) > 14)):
        return xcl_bad(0, "truncated")
    else:
        b = al_at(code, q)
        if al_num_eq(b, 102):
            return xcl_x86_pfx(code, p0, al_wrap((q + 1)), end, addr, (pf | 1), 0)
        elif al_num_eq(b, 242):
            return xcl_x86_pfx(code, p0, al_wrap((q + 1)), end, addr, (pf | 2), 0)
        elif al_num_eq(b, 243):
            return xcl_x86_pfx(code, p0, al_wrap((q + 1)), end, addr, (pf | 4), 0)
        elif al_num_eq(b, 101):
            return xcl_x86_pfx(code, p0, al_wrap((q + 1)), end, addr, (pf | 8), 0)
        elif al_num_eq(b, 240):
            return xcl_x86_pfx(code, p0, al_wrap((q + 1)), end, addr, (pf | 16), 0)
        elif ((b >= 64) and (b <= 79)):
            return xcl_x86_pfx(code, p0, al_wrap((q + 1)), end, addr, pf, (256 | b))
        elif (not al_num_eq((pf & 8), 0)):
            return xcl_x86_gs_dec(code, p0, q, end, pf, rex, b)
        elif (not al_num_eq((pf & 16), 0)):
            return xcl_x86_lock_dec(code, p0, q, end, pf, rex)
        elif (al_num_eq(b, 196) or al_num_eq(b, 197)):
            if ((not al_num_eq(pf, 0)) or (not al_num_eq(rex, 0))):
                return xcl_bad(1, "prefixed VEX")
            else:
                return xcl_x86_vex(code, p0, q, end)
        elif al_num_eq(b, 98):
            if ((not al_num_eq(pf, 0)) or (not al_num_eq(rex, 0))):
                return xcl_bad(1, "prefixed EVEX")
            else:
                return xcl_x86_evex(code, p0, q, end)
        elif al_num_eq(b, 15):
            return xcl_x86_0f(code, p0, al_wrap((q + 1)), end, addr, pf, rex)
        else:
            return xcl_x86_1b(code, p0, q, end, addr, pf, rex, b)

# Decode one x86-64 instruction at p (virtual address addr).
def xcl_x86_dec(code: str, p: int, end: int, addr: int):
    return xcl_x86_pfx(code, p, p, end, addr, 0, 0)

# Integer ALU source keys: adc / sbb (k = 2, 3) also read the flags.
def xcl_alu_ss(k: int, ss):
    if (al_num_eq(k, 2) or al_num_eq(k, 3)):
        return cons(80, ss)
    else:
        return ss

# Mnemonic of ALU group index k.
def xcl_alu_name(k: int) -> str:
    return nth(k, ["add", "or", "adc", "sbb", "and", "sub", "xor", "cmp"])

# ALU opcodes 00..3D (forms E,G / G,E / AL|eAX,imm).
def xcl_x86_alu(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    k = (b >> 3)
    form = (b & 7)
    byte = al_bool(al_num_eq((form & 1), 0))
    nm = xcl_alu_name(k)
    if (form >= 4):
        isz = (1 if al_truthy(byte) else (2 if al_num_eq(xcl_ow(pf, rex), 2) else 4))
        n = al_wrap((al_wrap((q - p0)) + al_wrap((1 + isz))))
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        elif al_num_eq(k, 7):
            return xcl_ins(n, 0, [80], [0], None, -1, nm)
        else:
            return xcl_ins(n, 0, [0, 80], xcl_alu_ss(k, [0]), None, -1, nm)
    else:
        mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
        if (mr is None):
            return xcl_bad(0, "truncated")
        else:
            n = al_wrap((al_wrap((q - p0)) + al_wrap((1 + al_at(mr, 0)))))
            w = (1 if al_truthy(byte) else xcl_ow(pf, rex))
            gk = (xcl_b8(al_at(mr, 2), rex) if al_truthy(byte) else al_at(mr, 2))
            ek = (xcl_b8(al_at(mr, 3), rex) if al_truthy(byte) else al_at(mr, 3))
            edst = al_bool((form < 2))
            r3 = al_bool(al_num_eq(al_at(mr, 1), 3))
            if (al_truthy(r3) and (al_num_eq(k, 5) or al_num_eq(k, 6)) and al_num_eq(gk, ek) and (w >= 4)):
                return xcl_pub(n, [ek, 80], 0, nm)
            elif (al_truthy(r3) and al_num_eq(k, 0) and al_num_eq(w, 8)):
                return xcl_ins(n, 15, [(ek if al_truthy(edst) else gk), 80], [ek, gk], None, -1, nm)
            elif al_num_eq(k, 7):
                ins = xcl_eop(n, 0, mr, [ek], w, True, None, [80], [gk], nm)
                if (al_truthy(r3) and al_num_eq(w, 8)):
                    return vec_set(ins, 10, [(ek if al_truthy(edst) else gk), (gk if al_truthy(edst) else ek), 0])
                else:
                    return ins
            else:
                ins = (
                    xcl_eop(n, 0, mr, [ek], w, True, True, [80], xcl_alu_ss(k, [gk]), nm)
                    if al_truthy(edst)
                    else xcl_eop(n, 0, mr, [ek], w, True, None, [gk, 80], xcl_alu_ss(k, [gk]), nm)
                )
                if (al_truthy(r3) and al_num_eq(k, 1) and al_num_eq(w, 8) and (not al_num_eq(gk, ek))):
                    return xcl_vd(ins)
                else:
                    return ins

# Group 1 (80, 81, 83): ALU E, imm; add/sub of a register is an add-immediate (tracks stack offsets and bounds).
def xcl_x86_grp1(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
    if ((mr is None) or al_num_eq(b, 130)):
        return xcl_bad(0, "truncated or invalid group 1")
    else:
        byte = al_bool(al_num_eq(b, 128))
        isz = ((2 if al_num_eq(xcl_ow(pf, rex), 2) else 4) if al_num_eq(b, 129) else 1)
        ip = al_wrap((al_wrap((q + 1)) + al_at(mr, 0)))
        n = al_wrap((al_wrap((ip - p0)) + isz))
        imm = (0 if (al_wrap((ip + isz)) > end) else (xcl_s32(code, ip) if al_num_eq(isz, 4) else (xcl_s8(code, ip) if al_num_eq(isz, 1) else (lambda u: (al_wrap((u - 65536)) if (u >= 32768) else u))(bytes_u16_at(code, ip)))))
        k = (al_at(mr, 2) & 7)
        w = (1 if al_truthy(byte) else xcl_ow(pf, rex))
        r3 = al_bool(al_num_eq(al_at(mr, 1), 3))
        ek = (xcl_b8(al_at(mr, 3), rex) if al_truthy(byte) else al_at(mr, 3))
        nm = xcl_alu_name(k)
        if (al_wrap((ip + isz)) > end):
            return xcl_bad(0, "truncated")
        elif al_num_eq(k, 7):
            ins = xcl_eop(n, 0, mr, [ek], w, True, None, [80], None, nm)
            if (al_truthy(r3) and al_num_eq(w, 8) and (imm >= 0)):
                return vec_set(ins, 10, [ek, -1, imm])
            else:
                return ins
        elif (al_truthy(r3) and al_num_eq(w, 8) and (al_num_eq(k, 0) or al_num_eq(k, 5))):
            return vec_set(
                xcl_ins(n, 11, [ek, 80], [ek], None, -1, nm),
                9,
                (al_wrap((0 - imm)) if al_num_eq(k, 5) else imm)
            )
        else:
            return xcl_eop(n, 0, mr, [ek], w, True, True, [80], xcl_alu_ss(k, None), nm)

# Shift group 2 (C0, C1, D0..D3): E <- shift(E) (D2/D3 count in cl); flags are read because a zero count keeps them.
def xcl_x86_grp2(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
    if (mr is None):
        return xcl_bad(0, "truncated")
    else:
        byte = (al_bool(al_num_eq(b, 192)) or (al_bool(al_num_eq(b, 208)) or al_bool(al_num_eq(b, 210))))
        isz = (1 if (b < 194) else 0)
        n = al_wrap((al_wrap((q - p0)) + al_wrap((1 + al_wrap((al_at(mr, 0) + isz))))))
        ek = (xcl_b8(al_at(mr, 3), rex) if al_truthy(byte) else al_at(mr, 3))
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        else:
            ins = xcl_eop(n, (17 if (b >= 210) else 0), mr, [ek], (1 if al_truthy(byte) else xcl_ow(pf, rex)), True, True, [80], ([1, 80] if (b >= 210) else [80]), "shift")
            if (b >= 210):
                return vec_set(ins, 9, 1)
            else:
                return ins

# Group 3 (F6, F7): test imm / not / neg / mul / imul; div and idiv are forbidden (variable latency).
def xcl_x86_grp3(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
    if (mr is None):
        return xcl_bad(0, "truncated")
    else:
        byte = al_bool(al_num_eq(b, 246))
        k = (al_at(mr, 2) & 7)
        isz = ((1 if al_truthy(byte) else (2 if al_num_eq(xcl_ow(pf, rex), 2) else 4)) if (k < 2) else 0)
        n = al_wrap((al_wrap((q - p0)) + al_wrap((1 + al_wrap((al_at(mr, 0) + isz))))))
        w = (1 if al_truthy(byte) else xcl_ow(pf, rex))
        ek = [(xcl_b8(al_at(mr, 3), rex) if al_truthy(byte) else al_at(mr, 3))]
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        elif (k < 2):
            return xcl_eop(n, 0, mr, ek, w, True, None, [80], None, "test")
        elif al_num_eq(k, 2):
            return xcl_eop(n, 0, mr, ek, w, True, True, None, None, "not")
        elif al_num_eq(k, 3):
            return xcl_eop(n, 0, mr, ek, w, True, True, [80], None, "neg")
        elif (k < 6):
            return xcl_eop(n, 0, mr, ek, w, True, None, ([0, 80] if al_truthy(byte) else [0, 2, 80]), ([0, 2] if al_num_eq(w, 2) else [0]), "mul")
        else:
            return xcl_bad(n, ("div (variable-latency divide)" if al_num_eq(k, 6) else "idiv (variable-latency divide)"))

# Groups 4/5 (FE, FF): inc / dec / push; call and jmp through registers or memory are forbidden.
def xcl_x86_grp5(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
    if (mr is None):
        return xcl_bad(0, "truncated")
    else:
        k = (al_at(mr, 2) & 7)
        n = al_wrap((al_wrap((q - p0)) + al_wrap((1 + al_at(mr, 0)))))
        byte = al_bool(al_num_eq(b, 254))
        ek = (xcl_b8(al_at(mr, 3), rex) if al_truthy(byte) else al_at(mr, 3))
        if (k < 2):
            return xcl_eop(n, 0, mr, [ek], (1 if al_truthy(byte) else xcl_ow(pf, rex)), True, True, [80], [80], ("inc" if al_num_eq(k, 0) else "dec"))
        elif (al_num_eq(k, 6) and (not al_truthy(byte)) and al_num_eq(al_at(mr, 1), 3)):
            if al_num_eq(xcl_ow(pf, rex), 2):
                return xcl_bad(n, "16-bit push")
            else:
                return xcl_ins(n, 8, None, [ek], None, -1, "push")
        else:
            return xcl_bad(n, "indirect call/jmp or unmodeled group 5")

# MOV / LEA / TEST forms with a ModRM operand (84, 85, 88..8B, 8D, C6, C7).
def xcl_x86_movs(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
    if (mr is None):
        return xcl_bad(0, "truncated")
    else:
        byte = (
            al_bool(al_num_eq(b, 132)) or
            (al_bool(al_num_eq(b, 136)) or (al_bool(al_num_eq(b, 138)) or al_bool(al_num_eq(b, 198))))
        )
        w = (1 if al_truthy(byte) else xcl_ow(pf, rex))
        gk = (xcl_b8(al_at(mr, 2), rex) if al_truthy(byte) else al_at(mr, 2))
        ek = [(xcl_b8(al_at(mr, 3), rex) if al_truthy(byte) else al_at(mr, 3))]
        isz = (1 if al_num_eq(b, 198) else ((2 if al_num_eq(xcl_ow(pf, rex), 2) else 4) if al_num_eq(b, 199) else 0))
        ip = al_wrap((al_wrap((q + 1)) + al_at(mr, 0)))
        n = al_wrap((al_wrap((ip - p0)) + isz))
        if (al_wrap((ip + isz)) > end):
            return xcl_bad(0, "truncated")
        elif (b < 134):
            ins = xcl_eop(n, 0, mr, ek, w, True, None, [80], [gk], "test")
            if (al_num_eq(al_at(mr, 1), 3) and al_num_eq(w, 8) and al_num_eq(gk, head(ek))):
                return vec_set(ins, 10, [gk, -1, -2])
            else:
                return ins
        elif ((b < 138) and (w < 4)):
            return xcl_eop(n, 0, mr, ek, w, True, True, None, [gk], "mov")
        elif ((b < 138) and al_num_eq(w, 8)):
            return xcl_eop(n, 1, mr, ek, w, None, True, None, [gk], "mov")
        elif (b < 138):
            return xcl_eop(n, 0, mr, ek, w, None, True, None, [gk], "mov")
        elif ((b < 140) and (w < 4)):
            return xcl_eop(n, 0, mr, ek, w, True, None, [gk], [gk], "mov")
        elif ((b < 140) and al_num_eq(w, 8)):
            return xcl_eop(n, 1, mr, ek, w, True, None, [gk], None, "mov")
        elif (b < 140):
            return xcl_eop(n, 0, mr, ek, w, True, None, [gk], None, "mov")
        elif al_num_eq(b, 141):
            if al_num_eq(al_at(mr, 1), 3):
                return xcl_bad(n, "lea with a register operand")
            elif (al_num_eq(w, 8) or al_num_eq(al_at(al_at(mr, 4), 0), -2)):
                return xcl_ins(n, 12, [gk], ([gk] if al_num_eq(w, 2) else None), xcl_memw(al_at(mr, 4), 0, 0), -1, "lea")
            elif al_num_eq(w, 2):
                return xcl_ins(n, 0, [gk], cons(gk, xcl_mregs(al_at(mr, 4))), None, -1, "lea")
            else:
                return xcl_ins(n, 0, [gk], xcl_mregs(al_at(mr, 4)), None, -1, "lea")
        elif (not al_num_eq((al_at(mr, 2) & 7), 0)):
            return xcl_bad(n, "unmodeled C6/C7")
        elif (al_num_eq(al_at(mr, 1), 3) and (w < 4)):
            return xcl_ins(n, 0, ek, ek, None, -1, "mov")
        elif al_num_eq(al_at(mr, 1), 3):
            return xcl_pub(n, ek, xcl_s32(code, ip), "mov")
        else:
            return vec_set(
                xcl_eop(n, 2, mr, ek, w, None, True, None, None, "mov"),
                9,
                (al_at(code, ip) if al_num_eq(isz, 1) else (bytes_u16_at(code, ip) if al_num_eq(isz, 2) else (bytes_u32_at(code, ip) if al_num_eq(w, 4) else xcl_s32(code, ip))))
            )

# One-byte opcode map.
def xcl_x86_1b(code: str, p0: int, q: int, end: int, addr: int, pf: int, rex: int, b: int):
    bx = (0 if al_num_eq((rex & 1), 0) else 8)
    n1 = al_wrap((al_wrap((q - p0)) + 1))
    if ((b < 64) and ((b & 7) < 6)):
        return xcl_x86_alu(code, p0, q, end, pf, rex, b)
    elif ((b >= 80) and (b < 88)):
        if al_num_eq(xcl_ow(pf, rex), 2):
            return xcl_bad(n1, "16-bit push")
        else:
            return xcl_ins(n1, 8, None, [(al_wrap((b - 80)) | bx)], None, -1, "push")
    elif ((b >= 88) and (b < 96)):
        if al_num_eq(xcl_ow(pf, rex), 2):
            return xcl_bad(n1, "16-bit pop")
        else:
            return xcl_ins(n1, 9, [(al_wrap((b - 88)) | bx)], None, None, -1, "pop")
    elif al_num_eq(b, 106):
        if al_num_eq(xcl_ow(pf, rex), 2):
            return xcl_bad(n1, "16-bit push imm8")
        elif (al_wrap((q + 1)) >= end):
            return xcl_bad(0, "truncated")
        else:
            return vec_set(
                xcl_ins(al_wrap((n1 + 1)), 19, None, None, None, -1, "push imm8"),
                9,
                xcl_s8(code, al_wrap((q + 1)))
            )
    elif ((not al_num_eq((pf & 1), 0)) and
        (((b >= 112) and (b < 128)) or
            al_num_eq(b, 195) or
            al_num_eq(b, 232) or
            al_num_eq(b, 233) or
            al_num_eq(b, 235))):
        return xcl_bad(n1, "operand-size prefixed near branch or return (vendor-dependent width)")
    elif ((b >= 112) and (b < 128)):
        if (al_wrap((q + 1)) >= end):
            return xcl_bad(0, "truncated")
        else:
            return xcl_jcc(al_wrap((n1 + 1)), al_wrap((al_wrap((addr + al_wrap((n1 + 1)))) + xcl_s8(code, al_wrap((q + 1))))), xcl_x86_cls(al_wrap((b - 112))), "jcc")
    elif ((b >= 128) and (b <= 131)):
        return xcl_x86_grp1(code, p0, q, end, pf, rex, b)
    elif (al_num_eq(b, 132) or
        al_num_eq(b, 133) or
        ((b >= 136) and (b <= 139)) or
        al_num_eq(b, 141) or
        al_num_eq(b, 198) or
        al_num_eq(b, 199)):
        return xcl_x86_movs(code, p0, q, end, pf, rex, b)
    elif (al_num_eq(b, 144) and al_num_eq(bx, 0)):
        return xcl_ins(n1, 14, None, None, None, -1, "nop")
    elif (al_num_eq(b, 46) and
        al_num_eq(pf, 1) and
        al_num_eq(rex, 0) and
        (al_wrap((q + 9)) <= end) and
        al_num_eq(al_at(code, al_wrap((q + 1))), 15) and
        al_num_eq(al_at(code, al_wrap((q + 2))), 31) and
        al_num_eq(al_at(code, al_wrap((q + 3))), 132) and
        al_num_eq(al_at(code, al_wrap((q + 4))), 0) and
        al_num_eq(al_at(code, al_wrap((q + 5))), 0) and
        al_num_eq(al_at(code, al_wrap((q + 6))), 0) and
        al_num_eq(al_at(code, al_wrap((q + 7))), 0) and
        al_num_eq(al_at(code, al_wrap((q + 8))), 0)):
        return xcl_ins(al_wrap((n1 + 8)), 14, None, None, None, -1, "nop")
    elif al_num_eq(b, 168):
        if (al_wrap((q + 1)) >= end):
            return xcl_bad(0, "truncated")
        else:
            return xcl_ins(al_wrap((n1 + 1)), 0, [80], [0], None, -1, "test")
    elif al_num_eq(b, 169):
        n = al_wrap((n1 + (2 if al_num_eq(xcl_ow(pf, rex), 2) else 4)))
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        else:
            return xcl_ins(n, 0, [80], [0], None, -1, "test")
    elif ((al_num_eq(b, 170) or al_num_eq(b, 171)) and al_num_eq((pf & 4), 0)):
        return xcl_bad(n1, "stos without rep (unmodeled)")
    elif (al_num_eq(b, 170) or al_num_eq(b, 171)):
        return xcl_ins(n1, 10, [7, 1], [0, 7, 1], None, -1, "rep stos")
    elif ((b >= 176) and (b < 184)):
        if (al_wrap((q + 1)) >= end):
            return xcl_bad(0, "truncated")
        else:
            r = [xcl_b8((al_wrap((b - 176)) | bx), rex)]
            return xcl_ins(al_wrap((n1 + 1)), 0, r, r, None, -1, "mov")
    elif ((b >= 184) and (b < 192)):
        isz = (8 if (not al_num_eq((rex & 8), 0)) else (2 if (not al_num_eq((pf & 1), 0)) else 4))
        n = al_wrap((n1 + isz))
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        elif al_num_eq(isz, 2):
            r = [(al_wrap((b - 184)) | bx)]
            return xcl_ins(n, 0, r, r, None, -1, "mov")
        else:
            return xcl_pub(n, [(al_wrap((b - 184)) | bx)], (bytes_u32_at(code, al_wrap((q + 1))) if al_num_eq(isz, 4) else -1), "mov")
    elif (al_num_eq(b, 192) or al_num_eq(b, 193) or ((b >= 208) and (b <= 211))):
        return xcl_x86_grp2(code, p0, q, end, pf, rex, b)
    elif al_num_eq(b, 195):
        return xcl_ins(n1, 6, None, None, None, -1, "ret")
    elif (al_num_eq(b, 233) or al_num_eq(b, 235)):
        n = al_wrap((n1 + (4 if al_num_eq(b, 233) else 1)))
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        else:
            return xcl_ins(n, 5, None, None, None, al_wrap((al_wrap((addr + n)) + (xcl_s32(code, al_wrap((q + 1))) if al_num_eq(b, 233) else xcl_s8(code, al_wrap((q + 1)))))), "jmp")
    elif (al_num_eq(b, 246) or al_num_eq(b, 247)):
        return xcl_x86_grp3(code, p0, q, end, pf, rex, b)
    elif (al_num_eq(b, 254) or al_num_eq(b, 255)):
        return xcl_x86_grp5(code, p0, q, end, pf, rex, b)
    elif al_num_eq(b, 232):
        n = al_wrap((n1 + 4))
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        else:
            return xcl_ins(n, 18, None, None, None, al_wrap((al_wrap((addr + n)) + xcl_s32(code, al_wrap((q + 1))))), "call")
    else:
        return xcl_bad(n1, ("unknown opcode 0x" + xcl_hex(b)))

# Two-byte opcode map (q = byte after 0F).
def xcl_x86_0f(code: str, p0: int, q: int, end: int, addr: int, pf: int, rex: int):
    if (q >= end):
        return xcl_bad(0, "truncated")
    else:
        b = al_at(code, q)
        n1 = al_wrap((al_wrap((q - p0)) + 1))
        if al_num_eq(b, 5):
            return xcl_ins(n1, 21, [0, 1, 11, 80], [0, 7, 6, 2, 10, 8, 9], None, -1, "syscall")
        elif (al_num_eq(b, 174) and
            al_num_eq(pf, 4) and
            (al_wrap((q + 1)) < end) and
            al_truthy((
                lambda mb:
                    (
                        al_bool((mb >= 192)) and
                        (al_bool(al_num_eq(((mb >> 3) & 7), 1)) or al_bool(al_num_eq(((mb >> 3) & 7), 3)))
                    )
            )(al_at(code, al_wrap((q + 1)))))):
            mb = al_at(code, al_wrap((q + 1)))
            rg = ((mb >> 3) & 7)
            rm = ((mb & 7) | (0 if al_num_eq((rex & 1), 0) else 8))
            if al_num_eq(rg, 1):
                return xcl_ins(al_wrap((n1 + 1)), 21, [rm], None, None, -1, "rdgsbase")
            else:
                return xcl_ins(al_wrap((n1 + 1)), 21, None, [rm], None, -1, "wrgsbase")
        elif al_num_eq(b, 31):
            mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
            if ((mr is None) or (not al_num_eq((al_at(mr, 2) & 7), 0))):
                return xcl_bad(n1, "unmodeled 0x0f 0x1f")
            else:
                return xcl_ins(al_wrap((n1 + al_at(mr, 0))), 14, None, None, None, -1, "nop")
        elif al_num_eq(b, 56):
            return xcl_x86_0f38(code, p0, al_wrap((q + 1)), end, pf, rex)
        elif al_num_eq(b, 58):
            return xcl_x86_0f3a(code, p0, al_wrap((q + 1)), end, pf, rex)
        elif al_num_eq(b, 162):
            return xcl_ins(n1, 0, [0, 1, 2, 3], [0, 1], None, -1, "cpuid")
        elif (al_num_eq(b, 1) and (al_wrap((q + 1)) < end) and al_num_eq(al_at(code, al_wrap((q + 1))), 208)):
            return xcl_ins(al_wrap((n1 + 1)), 0, [0, 2], [1], None, -1, "xgetbv")
        elif ((b >= 128) and (b < 144) and (not al_num_eq((pf & 1), 0))):
            return xcl_bad(n1, "operand-size prefixed near branch or return (vendor-dependent width)")
        elif ((b >= 128) and (b < 144)):
            if (al_wrap((q + 5)) > end):
                return xcl_bad(0, "truncated")
            else:
                return xcl_jcc(al_wrap((n1 + 4)), al_wrap((al_wrap((addr + al_wrap((n1 + 4)))) + xcl_s32(code, al_wrap((q + 1))))), xcl_x86_cls(al_wrap((b - 128))), "jcc")
        elif ((b >= 200) and (b < 208)):
            r = (al_wrap((b - 200)) | (0 if al_num_eq((rex & 1), 0) else 8))
            return xcl_ins(n1, 0, [r], [r], None, -1, "bswap")
        else:
            return xcl_x86_gpr0f(code, p0, q, end, pf, rex, b)

# Two-byte map GPR forms with ModRM (nop, cmov, setcc, imul, movzx/movsx, bsf/bsr/tzcnt/lzcnt, popcnt), else SSE.
def xcl_x86_gpr0f(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
    if (mr is None):
        return xcl_bad(0, "truncated")
    else:
        n = al_wrap((al_wrap((q - p0)) + al_wrap((1 + al_at(mr, 0)))))
        w = xcl_ow(pf, rex)
        gk = al_at(mr, 2)
        ek = [al_at(mr, 3)]
        bk = [xcl_b8(al_at(mr, 3), rex)]
        gs = ([gk] if al_num_eq(w, 2) else None)
        if (al_num_eq(b, 31) and al_num_eq((gk & 7), 0)):
            return xcl_ins(n, 14, None, None, None, -1, "nop")
        elif ((b >= 64) and (b < 80)):
            return xcl_eop(n, 0, mr, ek, w, True, None, [gk], [gk, 80], "cmov")
        elif ((b >= 144) and (b < 160)):
            return xcl_eop(n, 0, mr, bk, 1, True, True, None, [80], "setcc")
        elif al_num_eq(b, 175):
            return xcl_eop(n, 0, mr, ek, w, True, None, [gk, 80], [gk], "imul")
        elif (al_num_eq(b, 182) or al_num_eq(b, 190)):
            return xcl_eop(n, 0, mr, bk, 1, True, None, [gk], gs, "movzx")
        elif (al_num_eq(b, 183) or al_num_eq(b, 191)):
            return xcl_eop(n, 0, mr, ek, 2, True, None, [gk], gs, "movzx")
        elif (al_num_eq(b, 188) or al_num_eq(b, 189)):
            return xcl_eop(n, 13, mr, ek, w, True, None, [gk, 80], [gk], "bit scan")
        elif (al_num_eq(b, 184) and al_num_eq(pf, 4)):
            return xcl_eop(n, 0, mr, ek, w, True, None, [gk, 80], gs, "popcnt")
        else:
            return xcl_x86_sse(code, p0, q, end, pf, rex, b)

# Legacy SSE operation at opcode byte q (ModRM at q + 1) in mode 0 = G op= E, 1 = G <- E, 2 = E <- G, 3 = flags,
# 4 = shift E by imm; eg / gg select GPR (else xmm) operands; isz immediate bytes; xs extra sources.
def xcl_xop(code: str, p0: int, q: int, end: int, rex: int, mode: int, w: int, isz: int, txt: str, eg: bool, gg: bool, xs):
    mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
    if (mr is None):
        return xcl_bad(0, "truncated")
    else:
        n = al_wrap((al_wrap((q - p0)) + al_wrap((1 + al_wrap((al_at(mr, 0) + isz))))))
        gk = (al_at(mr, 2) if al_truthy(gg) else al_wrap((16 + al_at(mr, 2))))
        ek = (al_at(mr, 3) if al_truthy(eg) else al_wrap((16 + al_at(mr, 3))))
        r3 = al_bool(al_num_eq(al_at(mr, 1), 3))
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        elif al_num_eq(mode, 0):
            return xcl_eop(n, 0, mr, [ek], w, True, None, [gk], cons(gk, xs), txt)
        elif al_num_eq(mode, 1):
            return xcl_eop(n, 0, mr, [ek], w, True, None, [gk], xs, txt)
        elif al_num_eq(mode, 2):
            return xcl_eop(n, 0, mr, [ek], w, None, True, None, [gk], txt)
        elif al_num_eq(mode, 3):
            ins = xcl_eop(n, 0, mr, [ek], w, True, None, [80], [gk], txt)
            if (al_truthy(r3) and al_num_eq(gk, ek)):
                return xcl_vd(ins)
            else:
                return ins
        elif al_truthy(r3):
            return xcl_ins(n, 0, [ek], [ek], None, -1, txt)
        else:
            return xcl_bad(n, "shift with a memory operand")

# True when the ModRM at q + 1 is a register form whose reg and rm fields name the same register.
def xcl_same_rr(code: str, q: int, end: int) -> bool:
    return (
        (
            lambda m:
                (al_bool(al_num_eq((m >> 6), 3)) and al_bool(al_num_eq(((m >> 3) & 7), (m & 7))))
        )(al_at(code, al_wrap((q + 1))))
        if (al_wrap((q + 1)) < end)
        else None
    )

# Legacy SSE two-byte map (pxor/pand/por/padd*/punpck*, movdqa/movdqu, pshufd, shifts, movd/movq, movups/movaps).
def xcl_x86_sse(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    wq = (4 if al_num_eq((rex & 8), 0) else 8)
    rb = al_bool(al_num_eq((rex & 4), al_wrap(((rex & 1) << 2))))
    if (al_num_eq(pf, 1) and
        al_truthy(member(b, [239])) and
        al_truthy(xcl_same_rr(code, q, end)) and
        al_truthy(rb)):
        return xcl_pub(al_wrap((al_wrap((q - p0)) + 2)), [al_wrap((16 + (((al_at(code, al_wrap((q + 1))) >> 3) & 7) | (0 if al_num_eq((rex & 4), 0) else 8))))], 0, "pxor")
    elif (al_num_eq(pf, 1) and
        al_truthy(member(b, [212, 219, 223, 235, 239, 254, 250, 251, 108, 109, 98, 106, 97, 105, 244, 118, 102]))):
        return xcl_xop(code, p0, q, end, rex, 0, 16, 0, "sse", None, None, None)
    elif ((al_num_eq(pf, 1) or al_num_eq(pf, 4)) and al_num_eq(b, 111)):
        return xcl_xop(code, p0, q, end, rex, 1, 16, 0, "movdqu", None, None, None)
    elif ((al_num_eq(pf, 1) or al_num_eq(pf, 4)) and al_num_eq(b, 127)):
        return xcl_xop(code, p0, q, end, rex, 2, 16, 0, "movdqu", None, None, None)
    elif ((not al_num_eq(pf, 0)) and al_num_eq(b, 112)):
        return xcl_xop(code, p0, q, end, rex, 1, 16, 1, "pshufd", None, None, None)
    elif (al_num_eq(pf, 1) and (al_num_eq(b, 113) or al_num_eq(b, 114) or al_num_eq(b, 115))):
        return xcl_xop(code, p0, q, end, rex, 4, 16, 1, "psh", None, None, None)
    elif (al_num_eq(pf, 1) and al_num_eq(b, 110)):
        return xcl_xop(code, p0, q, end, rex, 1, wq, 0, "movd", True, None, None)
    elif (al_num_eq(pf, 1) and al_num_eq(b, 126)):
        return xcl_xop(code, p0, q, end, rex, 2, wq, 0, "movd", True, None, None)
    elif (al_num_eq(pf, 4) and al_num_eq(b, 126)):
        return xcl_xop(code, p0, q, end, rex, 1, 8, 0, "movq", None, None, None)
    elif (al_num_eq(pf, 1) and al_num_eq(b, 214)):
        return xcl_xop(code, p0, q, end, rex, 2, 8, 0, "movq", None, None, None)
    elif (al_num_eq(pf, 0) and (al_num_eq(b, 16) or al_num_eq(b, 40))):
        return xcl_xop(code, p0, q, end, rex, 1, 16, 0, "movups", None, None, None)
    elif (al_num_eq(pf, 0) and (al_num_eq(b, 17) or al_num_eq(b, 41))):
        return xcl_xop(code, p0, q, end, rex, 2, 16, 0, "movups", None, None, None)
    else:
        return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), ("unknown opcode 0x0f 0x" + xcl_hex(b)))

# ADX preserves every flag except its own carry bit. The shared flags key joins all flags, so it is both read
# and written, even when the two explicit operands are public.
def xcl_x86_adx(code: str, p0: int, q: int, end: int, pf: int, rex: int):
    mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
    if (mr is None):
        return xcl_bad(0, "truncated ADX operand")
    else:
        g = al_at(mr, 2)
        n = al_wrap((al_wrap((al_wrap((q - p0)) + 1)) + al_at(mr, 0)))
        return xcl_eop(n, 0, mr, [al_at(mr, 3)], (4 if al_num_eq((rex & 8), 0) else 8), True, None, [g, 80], [g, 80], ("adcx" if al_num_eq(pf, 1) else "adox"))

# Three-byte map 0F 38 (ADX, pshufb, aesenc*, aesimc, ptest, sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
def xcl_x86_0f38(code: str, p0: int, q: int, end: int, pf: int, rex: int):
    if (q >= end):
        return xcl_bad(0, "truncated")
    else:
        b = al_at(code, q)
        if (al_num_eq(b, 246) and (al_num_eq(pf, 1) or al_num_eq(pf, 4))):
            return xcl_x86_adx(code, p0, q, end, pf, rex)
        elif (al_num_eq(pf, 1) and al_truthy(member(b, [0, 220, 221, 222, 223, 4, 11, 28, 29, 30]))):
            return xcl_xop(code, p0, q, end, rex, 0, 16, 0, "sse38", None, None, None)
        elif (al_num_eq(pf, 1) and al_num_eq(b, 219)):
            return xcl_xop(code, p0, q, end, rex, 1, 16, 0, "aesimc", None, None, None)
        elif (al_num_eq(pf, 1) and al_num_eq(b, 23)):
            return xcl_xop(code, p0, q, end, rex, 3, 16, 0, "ptest", None, None, None)
        elif (al_num_eq(pf, 0) and (al_num_eq(b, 200) or al_num_eq(b, 201) or al_num_eq(b, 202))):
            return xcl_xop(code, p0, q, end, rex, 0, 16, 0, "sha1", None, None, None)
        elif (al_num_eq(pf, 0) and al_num_eq(b, 203)):
            return xcl_xop(code, p0, q, end, rex, 0, 16, 0, "sha256rnds2", None, None, [16])
        elif (al_num_eq(pf, 0) and (al_num_eq(b, 204) or al_num_eq(b, 205))):
            return xcl_xop(code, p0, q, end, rex, 0, 16, 0, "sha256msg", None, None, None)
        else:
            return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), ("unknown opcode 0x0f 0x38 0x" + xcl_hex(b)))

# Three-byte map 0F 3A (palignr, pclmulqdq, aeskeygenassist, pblendw, sha1rnds4).
def xcl_x86_0f3a(code: str, p0: int, q: int, end: int, pf: int, rex: int):
    if (q >= end):
        return xcl_bad(0, "truncated")
    else:
        b = al_at(code, q)
        if (al_num_eq(pf, 1) and al_truthy(member(b, [15, 68, 14]))):
            return xcl_xop(code, p0, q, end, rex, 0, 16, 1, "sse3a", None, None, None)
        elif (al_num_eq(pf, 1) and al_num_eq(b, 223)):
            return xcl_xop(code, p0, q, end, rex, 1, 16, 1, "aeskeygenassist", None, None, None)
        elif (al_num_eq(pf, 0) and al_num_eq(b, 204)):
            return xcl_xop(code, p0, q, end, rex, 0, 16, 1, "sha1rnds4", None, None, None)
        else:
            return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), ("unknown opcode 0x0f 0x3a 0x" + xcl_hex(b)))

# VEX prefix (C4 / C5 at q): decode the fields and dispatch the opcode.
def xcl_x86_vex(code: str, p0: int, q: int, end: int):
    three = al_bool(al_num_eq(al_at(code, q), 196))
    if (al_wrap((q + (4 if al_truthy(three) else 3))) >= end):
        return xcl_bad(0, "truncated")
    else:
        b1 = al_at(code, al_wrap((q + 1)))
        b2 = (al_at(code, al_wrap((q + 2))) if al_truthy(three) else b1)
        r = (4 if al_num_eq((b1 & 128), 0) else 0)
        x = (2 if (al_truthy(three) and al_num_eq((b1 & 64), 0)) else 0)
        bb = (1 if (al_truthy(three) and al_num_eq((b1 & 32), 0)) else 0)
        mm = ((b1 & 31) if al_truthy(three) else 1)
        w = (8 if (al_truthy(three) and (b2 >= 128)) else 0)
        vvvv = (((b2 >> 3) & 15) ^ 15)
        l = ((b2 >> 2) & 1)
        pp = (b2 & 3)
        return xcl_vex_op(code, p0, al_wrap((q + (3 if al_truthy(three) else 2))), end, (320 | (w | (r | (x | bb)))), mm, pp, l, vvvv)

# Vector operand keys of register n (both halves when l = 1).
def xcl_vk(n: int, l: int):
    if al_num_eq(l, 1):
        return [al_wrap((16 + n)), al_wrap((48 + n))]
    else:
        return [al_wrap((16 + n))]

# VEX operand form of (map, pp, opcode): 1 rvm, 2 rm, 3 vmi (shift imm), 4 mr (store / extract), 5 vptest,
# 6 rorx, 7 andn, 8 mulx, 9 vmovd/q xmm <- gpr, 10 vmovd/q gpr <- xmm; 0 unmodeled.
def xcl_vex_form(mm: int, pp: int, o: int) -> int:
    if (al_num_eq(mm, 1) and al_num_eq(pp, 1)):
        if al_truthy(member(
            o,
            [212, 219, 223, 235, 239, 254, 250, 251, 108, 109, 98, 106, 97, 105, 244, 118, 102, 252, 213, 214]
        )):
            if al_num_eq(o, 214):
                return 4
            else:
                return 1
        elif (al_num_eq(o, 111) or al_num_eq(o, 112)):
            return 2
        elif al_truthy(member(o, [113, 114, 115])):
            return 3
        elif al_num_eq(o, 127):
            return 4
        elif al_num_eq(o, 110):
            return 9
        elif al_num_eq(o, 126):
            return 10
        else:
            return 0
    elif (al_num_eq(mm, 1) and al_num_eq(pp, 2)):
        if (al_num_eq(o, 111) or al_num_eq(o, 126)):
            return 2
        elif al_num_eq(o, 127):
            return 4
        else:
            return 0
    elif (al_num_eq(mm, 1) and al_num_eq(pp, 0)):
        if al_num_eq(o, 87):
            return 1
        elif (al_num_eq(o, 16) or al_num_eq(o, 40)):
            return 2
        elif (al_num_eq(o, 17) or al_num_eq(o, 41)):
            return 4
        else:
            return 0
    elif (al_num_eq(mm, 2) and al_num_eq(pp, 1)):
        if al_truthy(member(
            o,
            [0, 220, 221, 222, 223, 40, 64, 54, 69, 70, 71, 11, 43, 57, 59, 61, 63, 62, 4, 28, 29, 30]
        )):
            return 1
        elif al_truthy(member(o, [88, 89, 90, 37, 24, 25, 32, 33, 35, 36])):
            return 2
        elif al_num_eq(o, 23):
            return 5
        else:
            return 0
    elif (al_num_eq(mm, 2) and al_num_eq(pp, 0) and al_num_eq(o, 242)):
        return 7
    elif (al_num_eq(mm, 2) and al_num_eq(pp, 3) and al_num_eq(o, 246)):
        return 8
    elif (al_num_eq(mm, 3) and al_num_eq(pp, 1)):
        if al_truthy(member(o, [15, 68, 70, 56, 2, 14, 0, 1])):
            if (o <= 1):
                return 2
            else:
                return 1
        elif al_num_eq(o, 57):
            return 4
        else:
            return 0
    elif (al_num_eq(mm, 3) and al_num_eq(pp, 3) and al_num_eq(o, 240)):
        return 6
    else:
        return 0

# VEX instruction at opcode byte q (rexlike carries W/R/X/B), length-checked.
def xcl_vex_op(code: str, p0: int, q: int, end: int, rx: int, mm: int, pp: int, l: int, v: int):
    o = al_at(code, q)
    n1 = al_wrap((al_wrap((q - p0)) + 1))
    if (al_num_eq(mm, 1) and al_num_eq(o, 119)):
        return xcl_pub(n1, (
            xcl_range(16, 32, reverse(xcl_range(48, 64, None)))
            if al_num_eq(l, 1)
            else xcl_range(48, 64, None)
        ), 0, ("vzeroall" if al_num_eq(l, 1) else "vzeroupper"))
    else:
        f = xcl_vex_form(mm, pp, o)
        mr = xcl_modrm(code, al_wrap((q + 1)), end, rx)
        if (al_num_eq(f, 0) or (mr is None) or (al_num_eq(f, 8) and (not al_num_eq(l, 0)))):
            return xcl_bad(n1, ("unmodeled VEX opcode map " + str(mm) + " 0x" + xcl_hex(o)))
        else:
            isz = (1 if (al_num_eq(mm, 3) or (al_num_eq(mm, 1) and (o >= 112) and (o <= 115))) else 0)
            n = al_wrap((n1 + al_wrap((al_at(mr, 0) + isz))))
            if (al_wrap((p0 + n)) > end):
                return xcl_bad(0, "truncated")
            else:
                return xcl_vex_build(n, f, mr, o, l, v, (4 if al_num_eq((rx & 8), 0) else 8), (
                    al_bool(al_num_eq(f, 1)) and
                    (al_bool(al_num_eq(mm, 1)) and (al_bool(al_num_eq(o, 239)) or al_bool(al_num_eq(o, 87))))
                ))

# Build the record of a decoded VEX instruction of form f (see `xcl-vex-form`).
def xcl_vex_build(n: int, f: int, mr, o: int, l: int, v: int, wq: int, zp: bool):
    g = al_at(mr, 2)
    e = al_at(mr, 3)
    r3 = al_bool(al_num_eq(al_at(mr, 1), 3))
    vw = (32 if al_num_eq(l, 1) else 16)
    zd = (None if al_num_eq(l, 1) else [al_wrap((48 + g))])
    ek = (xcl_vk(e, l) if al_truthy(r3) else None)
    if (al_truthy(zp) and al_truthy(r3) and al_num_eq(v, e)):
        return xcl_pub(n, [al_wrap((16 + g)), al_wrap((48 + g))], 0, "vpxor")
    elif al_num_eq(f, 1):
        return vec_set(xcl_eop(n, 0, mr, ek, vw, True, None, xcl_vk(g, l), xcl_vk(v, l), "vex"), 8, zd)
    elif al_num_eq(f, 2):
        return vec_set(
            xcl_eop(n, 0, mr, ek, (8 if al_num_eq(o, 126) else vw), True, None, xcl_vk(g, l), None, "vex"),
            8,
            zd
        )
    elif al_num_eq(f, 3):
        if al_truthy(r3):
            return vec_set(
                xcl_ins(n, 0, xcl_vk(v, l), ek, None, -1, "vshift"),
                8,
                (None if al_num_eq(l, 1) else [al_wrap((48 + v))])
            )
        else:
            return xcl_bad(n, "vex shift with memory")
    elif al_num_eq(f, 4):
        if al_num_eq(o, 57):
            return vec_set(
                xcl_eop(n, 0, mr, ([al_wrap((16 + e))] if al_truthy(r3) else None), 16, None, True, None, xcl_vk(g, 1), "vextracti128"),
                8,
                ([al_wrap((48 + e))] if al_truthy(r3) else None)
            )
        else:
            return vec_set(
                xcl_eop(n, 0, mr, ek, (8 if al_num_eq(o, 214) else vw), None, True, None, xcl_vk(g, l), "vmov"),
                8,
                ([al_wrap((48 + e))] if (al_truthy(r3) and al_num_eq(l, 0)) else None)
            )
    elif al_num_eq(f, 5):
        ins = xcl_eop(n, 0, mr, ek, vw, True, None, [80], xcl_vk(g, l), "vptest")
        if (al_truthy(r3) and al_num_eq(g, e)):
            return xcl_vd(ins)
        else:
            return ins
    elif al_num_eq(f, 6):
        return xcl_eop(n, 0, mr, [e], wq, True, None, [g], None, "rorx")
    elif al_num_eq(f, 7):
        return xcl_eop(n, 0, mr, [e], wq, True, None, [g, 80], [v], "andn")
    elif al_num_eq(f, 8):
        return xcl_eop(n, 0, mr, [e], wq, True, None, [g, v], [2], "mulx")
    elif al_num_eq(f, 9):
        return vec_set(
            xcl_eop(n, 0, mr, [e], wq, True, None, [al_wrap((16 + g))], None, "vmovd"),
            8,
            [al_wrap((48 + g))]
        )
    else:
        return xcl_eop(n, 0, mr, [e], wq, None, True, None, [al_wrap((16 + g))], "vmovd")

# EVEX (62 at q): unmasked, no broadcast / rounding, L'L <= 2 (xmm, ymm, zmm) and registers 0..31; the high key of a
# vector register covers all of its bits above 127. Only the opcodes of `xcl-evex-form` are modeled (fail closed).
def xcl_x86_evex(code: str, p0: int, q: int, end: int):
    if (al_wrap((q + 5)) >= end):
        return xcl_bad(0, "truncated")
    else:
        e0 = al_at(code, al_wrap((q + 1)))
        e1 = al_at(code, al_wrap((q + 2)))
        e2 = al_at(code, al_wrap((q + 3)))
        w = (e1 >> 7)
        ll = ((e2 >> 5) & 3)
        v = ((((e1 >> 3) & 15) ^ 15) | (16 if al_num_eq((e2 & 8), 0) else 0))
        rx = (320 | (al_wrap((w << 3)) | ((4 if al_num_eq((e0 & 128), 0) else 0) | ((2 if al_num_eq((e0 & 64), 0) else 0) | (1 if al_num_eq((e0 & 32), 0) else 0)))))
        if ((not al_num_eq((e0 & 12), 0)) or
            al_num_eq((e1 & 4), 0) or
            (not al_num_eq((e2 & 151), 0)) or
            (ll > 2)):
            return xcl_bad(al_wrap((al_wrap((q - p0)) + 5)), "unmodeled EVEX instruction (masking, broadcast, rounding or reserved bits)")
        else:
            return xcl_evex_op(code, p0, al_wrap((q + 4)), end, rx, (e0 & 3), (e1 & 3), ll, v, e0)

# EVEX operand form of (map, pp, opcode, w) as in `xcl-vex-form` (1 rvm, 2 rm, 3 vmi shift, 4 mr) and the memory operand
# size for vector length ll: (pair form size), form 0 = unmodeled. Full-vector operands have size 16 << ll; the
# 128 / 256-bit broadcast, insert and extract forms have their fixed tuple size, and W-sensitive T1S forms validate W.
def xcl_evex_form(mm: int, pp: int, o: int, ll: int, w: int) -> tuple[int, int]:
    fv = al_wrap((16 << (ll & 63)))
    w1 = al_bool((not al_num_eq(w, 0)))
    if (al_num_eq(mm, 1) and al_num_eq(pp, 1)):
        if al_truthy(member(o, [239, 254, 212, 219, 235, 223, 108, 109, 98, 106, 244, 250, 251])):
            return cons(1, fv)
        elif (al_num_eq(o, 111) or al_num_eq(o, 112)):
            return cons(2, fv)
        elif al_truthy(member(o, [113, 114, 115])):
            return cons(3, fv)
        elif al_num_eq(o, 127):
            return cons(4, fv)
        elif (al_num_eq(o, 214) and al_num_eq(ll, 0) and al_truthy(w1)):
            return cons(4, 8)
        elif (al_num_eq(o, 110) and al_num_eq(ll, 0)):
            return cons(9, (8 if al_truthy(w1) else 4))
        elif (al_num_eq(o, 126) and al_num_eq(ll, 0)):
            return cons(10, (8 if al_truthy(w1) else 4))
        else:
            return cons(0, 0)
    elif (al_num_eq(mm, 1) and al_num_eq(pp, 2)):
        if al_num_eq(o, 111):
            return cons(2, fv)
        elif (al_num_eq(o, 126) and al_num_eq(ll, 0) and al_truthy(w1)):
            return cons(2, 8)
        elif al_num_eq(o, 127):
            return cons(4, fv)
        else:
            return cons(0, 0)
    elif (al_num_eq(mm, 2) and al_num_eq(pp, 1)):
        if al_truthy(member(o, [0, 220, 221, 222, 223, 64, 180, 181])):
            return cons(1, fv)
        elif (al_num_eq(o, 88) and (not al_truthy(w1))):
            return cons(2, 4)
        elif (al_num_eq(o, 89) and al_truthy(w1)):
            return cons(2, 8)
        elif (al_num_eq(o, 90) and (ll > 0)):
            return cons(2, 16)
        else:
            return cons(0, 0)
    elif (al_num_eq(mm, 3) and al_num_eq(pp, 1)):
        if al_truthy(member(o, [68, 37, 67, 3, 15])):
            return cons(1, fv)
        elif (al_num_eq(o, 0) and (ll > 0) and al_truthy(w1)):
            return cons(2, fv)
        elif al_num_eq(o, 56):
            return cons(1, 16)
        elif al_num_eq(o, 58):
            return cons(1, 32)
        elif al_num_eq(o, 57):
            return cons(4, 16)
        elif al_num_eq(o, 59):
            return cons(4, 32)
        else:
            return cons(0, 0)
    else:
        return cons(0, 0)

# EVEX instruction at opcode byte q: extend ModRM.reg by EVEX.R' and a register rm by EVEX.X (rejecting EVEX.X == 0
# on GPR rm forms 9/10), scale a disp8 by the memory operand size, build through `xcl-vex-build`, then set the exact
# memory width; vpternlog and vpmadd52 also read their destination.
def xcl_evex_op(code: str, p0: int, q: int, end: int, rx: int, mm: int, pp: int, ll: int, v: int, e0: int):
    o = al_at(code, q)
    n1 = al_wrap((al_wrap((q - p0)) + 1))
    fs = xcl_evex_form(mm, pp, o, ll, ((rx >> 3) & 1))
    f = head(fs)
    nm = tail(fs)
    mr0 = xcl_modrm(code, al_wrap((q + 1)), end, rx)
    if (al_num_eq(f, 0) or
        (mr0 is None) or
        (al_num_eq(mm, 2) and al_num_eq(o, 90) and al_num_eq(al_at(mr0, 1), 3)) or
        ((al_num_eq(f, 9) or al_num_eq(f, 10)) and
            al_num_eq(al_at(mr0, 1), 3) and
            al_num_eq((e0 & 64), 0))):
        return xcl_bad(n1, ("unmodeled EVEX opcode map " + str(mm) + " 0x" + xcl_hex(o)))
    else:
        r3 = al_bool(al_num_eq(al_at(mr0, 1), 3))
        m0 = al_at(mr0, 4)
        l = (1 if (ll > 0) else 0)
        g = (al_at(mr0, 2) | (16 if al_num_eq((e0 & 16), 0) else 0))
        e = (
            (al_at(mr0, 3) | (16 if al_num_eq((e0 & 64), 0) else 0))
            if (al_truthy(r3) and (not (al_num_eq(f, 9) or al_num_eq(f, 10))))
            else al_at(mr0, 3)
        )
        mem = (
            vec_set(m0, 2, al_wrap((al_at(m0, 2) * nm)))
            if ((not al_truthy(r3)) and al_num_eq(al_at(mr0, 1), 1))
            else m0
        )
        isz = (1 if (al_num_eq(mm, 3) or (al_num_eq(mm, 1) and (o >= 112) and (o <= 115))) else 0)
        n = al_wrap((n1 + al_wrap((al_at(mr0, 0) + isz))))
        if (al_wrap((p0 + n)) > end):
            return xcl_bad(0, "truncated")
        else:
            ins = xcl_vex_build(n, f, [al_at(mr0, 0), al_at(mr0, 1), g, e, mem], o, l, v, 4, (al_bool(al_num_eq(f, 1)) and (al_bool(al_num_eq(mm, 1)) and al_bool(al_num_eq(o, 239)))))
            im = al_at(ins, 4)
            ins1 = (ins if (im is None) else vec_set(ins, 4, xcl_memw(im, nm, al_at(im, 4))))
            if ((al_num_eq(mm, 3) and al_num_eq(o, 37)) or
                (al_num_eq(mm, 2) and (al_num_eq(o, 180) or al_num_eq(o, 181)))):
                return vec_set(ins1, 3, xav_append_fast(xcl_vk(g, l), al_at(ins1, 3)))
            else:
                return ins1

# Lowercase hexadecimal rendering of a non-negative integer.
def xcl_hex(n: int) -> str:
    if (n < 16):
        return al_sub("0123456789abcdef", n, al_wrap((n + 1)))
    else:
        return (xcl_hex((n >> 4)) + xcl_hex((n & 15)))

# Bytes of an even-length hex string (whitespace ignored), nil when malformed.
def xcl_unhex(s: str, i: int, acc):
    if (i >= al_len(s)):
        return bytes_concat(reverse(acc))
    elif al_truthy(xav_is_ws(al_at(s, i))):
        return xcl_unhex(s, al_wrap((i + 1)), acc)
    elif ((al_wrap((i + 1)) < al_len(s)) and
        al_truthy(xav_is_hex_char_p(al_at(s, i))) and
        al_truthy(xav_is_hex_char_p(al_at(s, al_wrap((i + 1)))))):
        return xcl_unhex(s, al_wrap((i + 2)), cons(
            bytes_byte(al_wrap((al_wrap((16 * xav_hex_val(al_at(s, i)))) + xav_hex_val(al_at(s, al_wrap((i + 1))))))),
            acc
        ))
    else:
        return None

# NUL-terminated string at offset o.
def xcl_cstr(s: str, o: int) -> str:
    e = string_find(s, bytes_byte(0), o)
    if (e < 0):
        return ""
    else:
        return al_sub(s, o, e)

# Section header field reader: (vec type flags addr off size link) of section i.
def xcl_shdr(s: str, shoff: int, i: int):
    h = al_wrap((shoff + al_wrap((i * 64))))
    return [
        bytes_u32_at(s, al_wrap((h + 4))),
        bytes_u64_at(s, al_wrap((h + 8))),
        bytes_u64_at(s, al_wrap((h + 16))),
        bytes_u64_at(s, al_wrap((h + 24))),
        bytes_u64_at(s, al_wrap((h + 32))),
        bytes_u32_at(s, al_wrap((h + 40)))
    ]

# Index of the first SYMTAB section at or after i, or -1.
def xcl_find_symtab(s: str, shoff: int, i: int, n: int) -> int:
    if (i >= n):
        return -1
    elif al_num_eq(al_at(xcl_shdr(s, shoff, i), 0), 2):
        return i
    else:
        return xcl_find_symtab(s, shoff, al_wrap((i + 1)), n)

# Verify that virtual range [va, va + sz) maps uniquely into one executable file-backed PT_LOAD at file offset foff
# with no other PT_LOAD overlapping any 4 KiB loader page intersecting [va, va + sz).
def xcl_ptload_ok(s: str, phoff: int, phent: int, phnum: int, i: int, va: int, sz: int, foff: int, hits: int) -> bool:
    if (i >= phnum):
        return al_bool(al_num_eq(hits, 1))
    else:
        p = al_wrap((phoff + al_wrap((i * phent))))
        pt = bytes_u32_at(s, p)
        if (not al_num_eq(pt, 1)):
            return xcl_ptload_ok(s, phoff, phent, phnum, al_wrap((i + 1)), va, sz, foff, hits)
        else:
            pf = bytes_u32_at(s, al_wrap((p + 4)))
            po = bytes_u64_at(s, al_wrap((p + 8)))
            pv = bytes_u64_at(s, al_wrap((p + 16)))
            pfsz = bytes_u64_at(s, al_wrap((p + 32)))
            pmsz = bytes_u64_at(s, al_wrap((p + 40)))
            end = al_wrap((va + sz))
            pve = al_wrap((pv + pmsz))
            pfe = al_wrap((po + pfsz))
            va_pg = (va & -4096)
            end_pg = (al_wrap((end + 4095)) & -4096)
            pv_pg = (pv & -4096)
            pve_pg = (al_wrap((pve + 4095)) & -4096)
            if ((po < 0) or
                (pv < 0) or
                (pfsz < 0) or
                (pmsz < 0) or
                (pfsz > pmsz) or
                (pve < pv) or
                (pfe < po) or
                (pfe > al_len(s)) or
                (va < 0) or
                (end < va) or
                (end_pg < va_pg) or
                (pve_pg < pv_pg)):
                return None
            elif ((end_pg <= pv_pg) or (va_pg >= pve_pg)):
                return xcl_ptload_ok(s, phoff, phent, phnum, al_wrap((i + 1)), va, sz, foff, hits)
            elif ((not al_num_eq((pf & 1), 0)) and
                (va >= 0) and
                (end >= va) and
                (va >= pv) and
                (end <= al_wrap((pv + pfsz))) and
                al_num_eq(al_wrap((po + al_wrap((va - pv)))), foff)):
                return xcl_ptload_ok(s, phoff, phent, phnum, al_wrap((i + 1)), va, sz, foff, al_wrap((hits + 1)))
            else:
                return None

# Collect executable STT_FUNC symbols: map name -> (vec file-offset address size), or 'dup if distinct ranges share a name.
def xcl_syms(s: str, shoff: int, shnum: int, so: int, stro: int, phoff: int, phent: int, phnum: int, i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        e = al_wrap((so + al_wrap((i * 24))))
        shndx = bytes_u16_at(s, al_wrap((e + 6)))
        val = bytes_u64_at(s, al_wrap((e + 8)))
        sz = bytes_u64_at(s, al_wrap((e + 16)))
        ok = (
            al_bool(al_num_eq((al_at(s, al_wrap((e + 4))) & 15), 2)) and
            (al_bool((shndx > 0)) and al_bool((shndx < shnum)))
        )
        sh = (xcl_shdr(s, shoff, shndx) if al_truthy(ok) else None)
        foff = (al_wrap((al_at(sh, 3) + al_wrap((val - al_at(sh, 2))))) if al_truthy(ok) else 0)
        good = (
            (
                (
                    (
                        (
                            (
                                (True if al_num_eq(phnum, 0) else xcl_ptload_ok(s, phoff, phent, phnum, 0, val, sz, foff, 0))
                                if (al_wrap((foff + sz)) <= al_len(s))
                                else None
                            )
                            if (al_wrap((val + sz)) <= al_wrap((al_at(sh, 2) + al_at(sh, 4))))
                            else None
                        )
                        if (val >= al_at(sh, 2))
                        else None
                    )
                    if (sz > 0)
                    else None
                )
                if (not al_num_eq((al_at(sh, 1) & 4), 0))
                else None
            )
            if al_truthy(ok)
            else None
        )
        nm = (xcl_cstr(s, al_wrap((stro + bytes_u32_at(s, e)))) if al_truthy(ok) else "")
        rec = ([foff, val, sz, shndx] if al_truthy(good) else sym("bad"))
        prev = (acc.get(nm) if al_truthy(ok) else None)
        next_v = (sym("bad") if (not al_truthy(good)) else (sym("bad") if al_eq(prev, sym("bad")) else (rec if ((prev is None) or al_equal(prev, rec)) else sym("dup"))))
        return xcl_syms(s, shoff, shnum, so, stro, phoff, phent, phnum, al_wrap((i + 1)), n, (map_put(acc, nm, next_v) if (al_truthy(ok) and (al_len(nm) > 0)) else acc))

# Parse an ELF64 little-endian image: (vec arch syms) or an error string.
def xcl_elf(s: str):
    if ((al_len(s) < 64) or
        (not al_equal(al_sub(s, 0, 4), (bytes_byte(127) + "ELF"))) or
        (not al_num_eq(al_at(s, 4), 2)) or
        (not al_num_eq(al_at(s, 5), 1))):
        return "not an ELF64 little-endian file"
    else:
        etype = bytes_u16_at(s, 16)
        mach = bytes_u16_at(s, 18)
        phoff = bytes_u64_at(s, 32)
        phent = bytes_u16_at(s, 54)
        phnum = bytes_u16_at(s, 56)
        shoff = bytes_u64_at(s, 40)
        shnum = bytes_u16_at(s, 60)
        arch = ("x86-64" if al_num_eq(mach, 62) else ("aarch64" if al_num_eq(mach, 183) else None))
        if (arch is None):
            return "unsupported ELF machine (expected x86-64 or AArch64)"
        elif ((not al_num_eq(etype, 1)) and
            (al_num_eq(phnum, 0) or
                (phent < 56) or
                (phoff < 0) or
                (al_wrap((phnum * phent)) > al_wrap((al_len(s) - phoff))))):
            return "missing or truncated ELF program headers"
        elif al_num_eq(shnum, 0):
            return "no section headers and no .symtab (build the binary with -g)"
        elif (al_wrap((shoff + al_wrap((shnum * 64)))) > al_len(s)):
            return "truncated section headers"
        else:
            si = xcl_find_symtab(s, shoff, 0, shnum)
            if (si < 0):
                return "no .symtab (build the binary with -g)"
            else:
                sh = xcl_shdr(s, shoff, si)
                lk = al_at(sh, 5)
                if ((lk >= shnum) or (al_wrap((al_at(sh, 3) + al_at(sh, 4))) > al_len(s))):
                    return "corrupt .symtab"
                else:
                    return [
                        arch,
                        xcl_syms(s, shoff, shnum, al_at(sh, 3), al_at(xcl_shdr(s, shoff, lk), 3), phoff, phent, (0 if al_num_eq(etype, 1) else phnum), 0, al_wrap((al_at(sh, 4) // 24)), {}),
                        xcl_elf_text_relas(s, shoff, shnum, etype)
                    ]

# Print one leaf verdict line (and its errors); returns ok-p.
# !caps: !io
def xcl_report(arch: str, sym_2: str, r, size: int) -> bool:
    if al_truthy(al_at(r, 0)):
        print(("CT-LEAF PASS " + arch + " " + sym_2 + ": " + str(al_at(r, 2)) + " insns, " + str(size) + " B, " + str(al_at(r, 3)) + " verdict branch(es)"))
    else:
        print(("CT-LEAF FAIL " + arch + " " + sym_2 + ": " + str(xav_list_len(al_at(r, 1))) + " violation(s)"))
        xcl_print_all(al_at(r, 1))
    return al_at(r, 0)

# Audit each name of names found in syms; missing names fail when required.
# !caps: !io
def xcl_run_syms(s: str, arch: str, syms, asym, relas, names, req: bool, ok: bool, cnt: int) -> tuple[bool, int]:
    if (names is None):
        return cons(ok, cnt)
    else:
        nm = head(names)
        e = syms.get(head(names))
        if (e is None):
            if al_truthy(req):
                print(("CT-LEAF FAIL " + arch + " " + nm + ": symbol not found"))
                return xcl_run_syms(s, arch, syms, asym, relas, tail(names), req, None, cnt)
            else:
                return xcl_run_syms(s, arch, syms, asym, relas, tail(names), req, ok, cnt)
        elif al_eq(e, sym("dup")):
            print(("CT-LEAF FAIL " + arch + " " + nm + ": duplicate executable symbol definitions"))
            return xcl_run_syms(s, arch, syms, asym, relas, tail(names), req, None, al_wrap((cnt + 1)))
        elif al_eq(e, sym("bad")):
            print(("CT-LEAF FAIL " + arch + " " + nm + ": symbol failed executable PT_LOAD/section validation"))
            return xcl_run_syms(s, arch, syms, asym, relas, tail(names), req, None, al_wrap((cnt + 1)))
        else:
            pol = (lambda p: ([2, 0] if (p is None) else p))(xcl_policy(arch, nm))
            r = xcl_audit_ex(s, al_at(e, 0), al_at(e, 2), al_at(e, 1), arch, nm, pol, asym, relas)
            return xcl_run_syms(s, arch, syms, asym, relas, tail(names), req, (ok if al_truthy(xcl_report(arch, nm, r, al_at(e, 2))) else None), al_wrap((cnt + 1)))

# --ct-leaf <elf>: audit every known leaf present (and every --leaf name, which must be present). True on success.
# !caps: (!io !fs-ro !try)
def xcl_run_elf(path: str, want) -> bool:
    rf = xa_try((lambda : read_file(path)))
    if (not (vecp(rf) and al_eq(al_at(rf, 0), sym("ok")))):
        print(("CT-LEAF FAIL " + path + ": read error: " + str((al_at(rf, 1) if vecp(rf) else rf))))
        return None
    else:
        s = al_at(rf, 1)
        pe = xcl_elf(s)
        if stringp(pe):
            print(("CT-LEAF FAIL " + path + ": " + pe))
            return None
        else:
            arch = al_at(pe, 0)
            syms = al_at(pe, 1)
            relas = al_at(pe, 2)
            want_sh = (al_at(relas, 1) if (vecp(relas) and al_num_eq(al_at(relas, 0), 1)) else -1)
            asym = xcl_addr_sym_map_sec(syms, want_sh)
            r = (
                xcl_run_syms(s, arch, syms, asym, relas, xcl_known_leaves(arch), None, True, 0)
                if (want is None)
                else xcl_run_syms(s, arch, syms, asym, relas, want, True, True, 0)
            )
            print(("CT-LEAF SUMMARY " + arch + " " + path + ": " + str(tail(r)) + " leaves audited, " + ("all pass" if al_truthy(head(r)) else "FAIL")))
            return (al_bool((tail(r) > 0)) if al_truthy(head(r)) else None)

# --ct-leaf-hex <hex>: audit a raw instruction stream for arch under the policy of leaf name nm (default: pointer
# arguments, no verdict branches). True on success.
# !caps: !io
def xcl_run_hex(hex: str, arch: str, nm) -> bool:
    code = xcl_unhex(hex, 0, None)
    if ((code is None) or al_num_eq(al_len(code), 0)):
        print("CT-LEAF FAIL hex: malformed or empty hex stream")
        return None
    else:
        name = ("hex" if (nm is None) else nm)
        pol = (lambda p: ([2, 0] if (p is None) else p))((None if (nm is None) else xcl_policy(arch, nm)))
        return xcl_report(arch, name, xcl_audit(code, 0, al_len(code), 4194304, arch, name, pol), al_len(code))

