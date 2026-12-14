# [Alien pure view (python) | 52 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True for an accepted legacy prefix byte (lock, rep, segment and operand size). The address-size prefix `67` is
# rejected: no emitter uses it and it changes the length of `moffs` and ModRM forms, so accepting it could desync.
def xa_xao_ae_legacy_pfx_p(b: int) -> bool:
    return (
        al_bool(al_num_eq(b, 240)) or
        (
            al_bool(al_num_eq(b, 242)) or
            (
                al_bool(al_num_eq(b, 243)) or
                (
                    al_bool(al_num_eq(b, 46)) or
                    (
                        al_bool(al_num_eq(b, 54)) or
                        (
                            al_bool(al_num_eq(b, 62)) or
                            (
                                al_bool(al_num_eq(b, 38)) or
                                (al_bool(al_num_eq(b, 100)) or (al_bool(al_num_eq(b, 101)) or al_bool(al_num_eq(b, 102))))
                            )
                        )
                    )
                )
            )
        )
    )

# Byte length of the ModRM operand (ModRM, SIB and displacement) at `p` of `t` bounded by `n`, as `(vec len dlen)`
# with the displacement length, or nil when truncated.
def xa_xao_ae_modrm(tx: str, p: int, n: int) -> Any:
    if (p >= n):
        return None
    else:
        m = al_at(tx, p)
        md = (m >> 6)
        rm = (m & 7)
        sib = (al_bool((not al_num_eq(md, 3))) and al_bool(al_num_eq(rm, 4)))
        base = ((al_at(tx, al_wrap((p + 1))) & 7) if (al_truthy(sib) and (al_wrap((p + 1)) < n)) else -1)
        dl = (0 if al_num_eq(md, 3) else (1 if al_num_eq(md, 1) else (4 if al_num_eq(md, 2) else (4 if (al_num_eq(md, 0) and al_num_eq(rm, 5)) else (4 if (al_num_eq(md, 0) and al_truthy(sib) and al_num_eq(base, 5)) else 0)))))
        ln = al_wrap((1 + al_wrap(((1 if al_truthy(sib) else 0) + dl))))
        if ((al_truthy(sib) and (al_wrap((p + 1)) >= n)) or (al_wrap((p + ln)) > n)):
            return None
        else:
            return [ln, dl]

# Operand shape of one-byte opcode `b` as `(vec modrm-p imm-len)` given REX.W `w` and an operand-size prefix `o16`,
# or nil for an opcode invalid in 64-bit mode. A negative immediate length `-k` marks `F6`/`F7`, whose `/0` and `/1`
# (`test`) carry a `k`-byte immediate. REX.W overrides `66`, so a 16-bit immediate needs `66` without REX.W; a
# `66`-prefixed `E8`/`E9` (a `rel16` form) is rejected outright.
def xa_xao_ae_op1(b: int, w: bool, o16: bool) -> Any:
    iz = (2 if (al_truthy(o16) and (not al_truthy(w))) else 4)
    if (b < 64):
        lo = (b & 7)
        if (al_num_eq(b, 6) or
            al_num_eq(b, 7) or
            al_num_eq(b, 14) or
            al_num_eq(b, 22) or
            al_num_eq(b, 23) or
            al_num_eq(b, 30) or
            al_num_eq(b, 31) or
            al_num_eq(b, 39) or
            al_num_eq(b, 47) or
            al_num_eq(b, 55) or
            al_num_eq(b, 63) or
            al_num_eq(b, 15)):
            return None
        elif (lo < 4):
            return [True, 0]
        elif al_num_eq(lo, 4):
            return [None, 1]
        elif al_num_eq(lo, 5):
            return [None, iz]
        else:
            return None
    elif (b < 80):
        return None
    elif (b < 96):
        return [None, 0]
    elif al_num_eq(b, 99):
        return [True, 0]
    elif al_num_eq(b, 104):
        return [None, iz]
    elif al_num_eq(b, 105):
        return [True, iz]
    elif al_num_eq(b, 106):
        return [None, 1]
    elif al_num_eq(b, 107):
        return [True, 1]
    elif ((b >= 108) and (b <= 111)):
        return [None, 0]
    elif ((b >= 112) and (b <= 127)):
        return [None, 1]
    elif (al_num_eq(b, 128) or al_num_eq(b, 131)):
        return [True, 1]
    elif al_num_eq(b, 129):
        return [True, iz]
    elif ((b >= 132) and (b <= 143)):
        return [True, 0]
    elif ((b >= 144) and (b <= 153)):
        return [None, 0]
    elif ((b >= 155) and (b <= 159)):
        return [None, 0]
    elif ((b >= 160) and (b <= 163)):
        return [None, 8]
    elif ((b >= 164) and (b <= 167)):
        return [None, 0]
    elif al_num_eq(b, 168):
        return [None, 1]
    elif al_num_eq(b, 169):
        return [None, iz]
    elif ((b >= 170) and (b <= 175)):
        return [None, 0]
    elif ((b >= 176) and (b <= 183)):
        return [None, 1]
    elif ((b >= 184) and (b <= 191)):
        return [None, (8 if al_truthy(w) else iz)]
    elif (al_num_eq(b, 192) or al_num_eq(b, 193) or al_num_eq(b, 198)):
        return [True, 1]
    elif al_num_eq(b, 194):
        return [None, 2]
    elif al_num_eq(b, 195):
        return [None, 0]
    elif al_num_eq(b, 199):
        return [True, iz]
    elif al_num_eq(b, 200):
        return [None, 3]
    elif (al_num_eq(b, 201) or al_num_eq(b, 203) or al_num_eq(b, 204) or al_num_eq(b, 207)):
        return [None, 0]
    elif al_num_eq(b, 202):
        return [None, 2]
    elif al_num_eq(b, 205):
        return [None, 1]
    elif ((b >= 208) and (b <= 211)):
        return [True, 0]
    elif al_num_eq(b, 215):
        return [None, 0]
    elif ((b >= 216) and (b <= 223)):
        return [True, 0]
    elif ((b >= 224) and (b <= 231)):
        return [None, 1]
    elif (al_num_eq(b, 232) or al_num_eq(b, 233)):
        if al_truthy(o16):
            return None
        else:
            return [None, 4]
    elif al_num_eq(b, 235):
        return [None, 1]
    elif ((b >= 236) and (b <= 239)):
        return [None, 0]
    elif (al_num_eq(b, 241) or al_num_eq(b, 244) or al_num_eq(b, 245)):
        return [None, 0]
    elif al_num_eq(b, 246):
        return [True, -1]
    elif al_num_eq(b, 247):
        return [True, al_wrap((0 - iz))]
    elif ((b >= 248) and (b <= 253)):
        return [None, 0]
    elif (al_num_eq(b, 254) or al_num_eq(b, 255)):
        return [True, 0]
    else:
        return None

# Operand shape of two-byte opcode `0F b` (as xa-xao-ae-op1; 0F 38 / 0F 3A are handled by the caller), or nil for
# an opcode outside the accepted set (system, invalid or unused encodings) or a `66`-prefixed `jcc rel16`.
def xa_xao_ae_op2(b: int, o16: bool) -> Any:
    if (al_truthy(o16) and (b >= 128) and (b <= 143)):
        return None
    elif (al_num_eq(b, 5) or
        al_num_eq(b, 11) or
        al_num_eq(b, 49) or
        al_num_eq(b, 162) or
        al_num_eq(b, 119)):
        return [None, 0]
    elif al_num_eq(b, 1):
        return [True, 0]
    elif al_num_eq(b, 13):
        return [True, 0]
    elif ((b >= 16) and (b <= 31)):
        return [True, 0]
    elif ((b >= 40) and (b <= 47)):
        return [True, 0]
    elif ((b >= 64) and (b <= 79)):
        return [True, 0]
    elif ((b >= 80) and (b <= 111)):
        return [True, 0]
    elif ((b >= 112) and (b <= 115)):
        return [True, 1]
    elif ((b >= 116) and (b <= 118)):
        return [True, 0]
    elif ((b >= 124) and (b <= 127)):
        return [True, 0]
    elif ((b >= 128) and (b <= 143)):
        return [None, 4]
    elif ((b >= 144) and (b <= 159)):
        return [True, 0]
    elif (al_num_eq(b, 163) or
        al_num_eq(b, 165) or
        al_num_eq(b, 171) or
        al_num_eq(b, 173) or
        al_num_eq(b, 174) or
        al_num_eq(b, 175)):
        return [True, 0]
    elif (al_num_eq(b, 164) or
        al_num_eq(b, 172) or
        al_num_eq(b, 186) or
        al_num_eq(b, 194) or
        al_num_eq(b, 196) or
        al_num_eq(b, 197) or
        al_num_eq(b, 198)):
        return [True, 1]
    elif (al_num_eq(b, 176) or
        al_num_eq(b, 177) or
        al_num_eq(b, 179) or
        al_num_eq(b, 182) or
        al_num_eq(b, 183) or
        al_num_eq(b, 184)):
        return [True, 0]
    elif ((b >= 187) and (b <= 193)):
        return [True, 0]
    elif (al_num_eq(b, 195) or al_num_eq(b, 199)):
        return [True, 0]
    elif ((b >= 200) and (b <= 207)):
        return [None, 0]
    elif ((b >= 208) and (b <= 254)):
        return [True, 0]
    else:
        return None

# Decoded instruction (see the section comment) from the operand shape `sh` of the opcode whose last byte sits at
# `q - 1` (`op` its class), the instruction starting at `s`; nil when truncated, past 15 bytes, or invalid (`FF /7`,
# `FE /2..7`, `8F /1..7`, `C6`/`C7` with a nonzero reg).
def xa_xao_ae_finish(tx: str, s: int, q: int, n: int, sh, op: int) -> Any:
    if (sh is None):
        return None
    else:
        mr = (xa_xao_ae_modrm(tx, q, n) if al_truthy(al_at(sh, 0)) else None)
        reg = (((al_at(tx, q) >> 3) & 7) if (al_truthy(al_at(sh, 0)) and (q < n)) else 0)
        bad = al_or(
            (al_bool((mr is None)) if al_truthy(al_at(sh, 0)) else None),
            lambda: (
                (al_bool(al_num_eq(op, 255)) and al_bool(al_num_eq(reg, 7))) or
                (
                    (al_bool(al_num_eq(op, 254)) and al_bool((reg > 1))) or
                    (
                        (al_bool(al_num_eq(op, 143)) and al_bool((reg > 0))) or
                        ((al_bool(al_num_eq(op, 198)) or al_bool(al_num_eq(op, 199))) and al_bool((reg > 0)))
                    )
                )
            )
        )
        ml = (0 if (mr is None) else al_at(mr, 0))
        il0 = al_at(sh, 1)
        il = ((al_wrap((0 - il0)) if (reg <= 1) else 0) if (il0 < 0) else il0)
        e = al_wrap((q + al_wrap((ml + il))))
        if (al_truthy(bad) or (e > n) or (al_wrap((e - s)) > 15)):
            return None
        else:
            return [
                s,
                al_wrap((e - s)),
                (
                    -1
                    if ((mr is None) or al_num_eq(al_at(mr, 1), 0))
                    else al_wrap((al_wrap((q + ml)) - al_at(mr, 1)))
                ),
                (0 if (mr is None) else al_at(mr, 1)),
                (-1 if al_num_eq(il, 0) else al_wrap((q + ml))),
                il,
                op
            ]

# Decoded VEX instruction at `s` whose VEX prefix byte (`C4` or `C5`) sits at `p`, or nil.
def xa_xao_ae_vex(tx: str, s: int, p: int, n: int) -> Any:
    c4 = al_bool(al_num_eq(al_at(tx, p), 196))
    mp = (1 if (not al_truthy(c4)) else ((al_at(tx, al_wrap((p + 1))) & 31) if (al_wrap((p + 1)) < n) else -1))
    o = al_wrap((p + (3 if al_truthy(c4) else 2)))
    if ((mp < 1) or (mp > 3) or (o >= n)):
        return None
    else:
        b = al_at(tx, o)
        nomr = (al_bool(al_num_eq(mp, 1)) and al_bool(al_num_eq(b, 119)))
        imm = (
            al_bool(al_num_eq(mp, 3)) or
            (
                al_bool(al_num_eq(mp, 1)) and
                (
                    (al_bool((b >= 112)) and al_bool((b <= 115))) or
                    (
                        al_bool(al_num_eq(b, 194)) or
                        (al_bool(al_num_eq(b, 196)) or (al_bool(al_num_eq(b, 197)) or al_bool(al_num_eq(b, 198))))
                    )
                )
            )
        )
        return xa_xao_ae_finish(tx, s, al_wrap((o + 1)), n, [al_bool((not al_truthy(nomr))), (1 if al_truthy(imm) else 0)], al_wrap((512 + b)))

# Decoded EVEX (AVX-512) instruction at `s` whose `62` prefix byte sits at `p`: three payload bytes, an opcode in map
# 1, 2 or 3 (`0F`, `0F38`, `0F3A`), a ModRM operand (a compressed `disp8*N` is still one byte), and an `imm8` for map 3
# and the immediate forms of map 1 (map 2 has none); nil otherwise, so the unused `MAP5`/`MAP6` fail closed.
def xa_xao_ae_evex(tx: str, s: int, p: int, n: int) -> Any:
    if (al_wrap((p + 4)) >= n):
        return None
    else:
        p0 = al_at(tx, al_wrap((p + 1)))
        p1 = al_at(tx, al_wrap((p + 2)))
        mp = (p0 & 7)
        b = al_at(tx, al_wrap((p + 4)))
        imm = (
            al_bool(al_num_eq(mp, 3)) or
            (
                al_bool(al_num_eq(mp, 1)) and
                (
                    (al_bool((b >= 112)) and al_bool((b <= 115))) or
                    (
                        al_bool(al_num_eq(b, 194)) or
                        (al_bool(al_num_eq(b, 196)) or (al_bool(al_num_eq(b, 197)) or al_bool(al_num_eq(b, 198))))
                    )
                )
            )
        )
        if ((not al_num_eq((p0 & 12), 0)) or
            al_num_eq((p1 & 4), 0) or
            (not (al_num_eq(mp, 1) or al_num_eq(mp, 2) or al_num_eq(mp, 3)))):
            return None
        else:
            return xa_xao_ae_finish(tx, s, al_wrap((p + 5)), n, [True, (1 if al_truthy(imm) else 0)], al_wrap((1280 + b)))

# Decoded instruction at offset `s` of text `t` (length `n`), or nil for an unknown, invalid or truncated encoding.
def xa_xao_ae_decode(tx: str, s: int, n: int) -> Any:
    return xa_xao_ae_decode_pfx(tx, s, s, n, None, None, 0)

# Prefix scan of xa-xao-ae-decode at `p` (`o16` operand-size prefix seen, `rex` the REX byte or nil, `k` prefixes).
def xa_xao_ae_decode_pfx(tx: str, s: int, p: int, n: int, o16: bool, rex, k: int) -> Any:
    if ((p >= n) or (k > 14)):
        return None
    else:
        b = al_at(tx, p)
        if ((rex is None) and al_truthy(xa_xao_ae_legacy_pfx_p(b))):
            return xa_xao_ae_decode_pfx(tx, s, al_wrap((p + 1)), n, (o16 if al_truthy(o16) else al_bool(al_num_eq(b, 102))), None, al_wrap((k + 1)))
        elif ((rex is None) and (b >= 64) and (b <= 79)):
            return xa_xao_ae_decode_pfx(tx, s, al_wrap((p + 1)), n, o16, b, al_wrap((k + 1)))
        elif (al_num_eq(b, 196) or al_num_eq(b, 197)):
            if ((not (rex is None)) or (k > 0)):
                return None
            else:
                return xa_xao_ae_vex(tx, s, p, n)
        elif al_num_eq(b, 98):
            if ((not (rex is None)) or (k > 0)):
                return None
            else:
                return xa_xao_ae_evex(tx, s, p, n)
        elif al_num_eq(b, 15):
            return xa_xao_ae_decode_0f(tx, s, al_wrap((p + 1)), n, o16)
        else:
            return xa_xao_ae_finish(tx, s, al_wrap((p + 1)), n, xa_xao_ae_op1(b, (al_bool((not (rex is None))) and al_bool(al_num_eq((rex & 8), 8))), o16), b)

# Two- and three-byte (`0F 38`, `0F 3A`) opcodes whose `0F` escape ends at `p` (`o16`: a `66` prefix was seen).
def xa_xao_ae_decode_0f(tx: str, s: int, p: int, n: int, o16: bool) -> Any:
    if (p >= n):
        return None
    else:
        b = al_at(tx, p)
        if al_num_eq(b, 56):
            if (al_wrap((p + 1)) >= n):
                return None
            else:
                return xa_xao_ae_finish(tx, s, al_wrap((p + 2)), n, [True, 0], al_wrap((768 + al_at(tx, al_wrap((p + 1))))))
        elif al_num_eq(b, 58):
            if (al_wrap((p + 1)) >= n):
                return None
            else:
                return xa_xao_ae_finish(tx, s, al_wrap((p + 2)), n, [True, 1], al_wrap((1024 + al_at(tx, al_wrap((p + 1))))))
        else:
            return xa_xao_ae_finish(tx, s, al_wrap((p + 1)), n, xa_xao_ae_op2(b, o16), al_wrap((256 + b)))

# Linear decode of `t` from offset `s` to exactly `n`: `(vec insts nil)` with the instructions in order (a vector), or
# `(vec nil off)` with the offset of the first byte no valid instruction covers.
def xa_xao_ae_decode_all(tx: str, s: int, n: int, acc: list[Any]) -> list[Any]:
    if (s >= n):
        return [vec(*reverse(acc)), None]
    else:
        ins = xa_xao_ae_decode(tx, s, n)
        if (ins is None):
            return [None, s]
        else:
            return xa_xao_ae_decode_all(tx, al_wrap((s + al_at(ins, 1))), n, cons(ins, acc))

# Index of the decoded instruction (of `iv`, sorted by start) containing byte offset `off`, else -1.
def xa_xao_ae_find(iv: list[Any], off: int, lo: int, hi: int) -> int:
    if (lo > hi):
        return -1
    else:
        mid = al_wrap((al_wrap((lo + hi)) // 2))
        ins = al_at(iv, mid)
        s = al_at(ins, 0)
        if (off < s):
            return xa_xao_ae_find(iv, off, lo, al_wrap((mid - 1)))
        elif (off >= al_wrap((s + al_at(ins, 1)))):
            return xa_xao_ae_find(iv, off, al_wrap((mid + 1)), hi)
        else:
            return mid

# True when `off` is the start of a decoded instruction of `iv`.
def xa_xao_ae_boundary_p(iv: list[Any], off: int) -> bool:
    k = xa_xao_ae_find(iv, off, 0, al_wrap((al_len(iv) - 1)))
    return (al_bool((k >= 0)) and al_bool(al_num_eq(al_at(al_at(iv, k), 0), off)))

# True when the 4-byte field at `off` is exactly the displacement or the 32-bit immediate of one decoded instruction.
def xa_xao_ae_field_ok_p(iv: list[Any], off: int) -> bool:
    k = xa_xao_ae_find(iv, off, 0, al_wrap((al_len(iv) - 1)))
    return (
        (
            lambda ins:
                (
                    (al_bool(al_num_eq(al_at(ins, 2), off)) and al_bool(al_num_eq(al_at(ins, 3), 4))) or
                    (al_bool(al_num_eq(al_at(ins, 4), off)) and al_bool(al_num_eq(al_at(ins, 5), 4)))
                )
        )(al_at(iv, k))
        if (k >= 0)
        else None
    )

# True when the field at `off` is the `rel32` of a 5-byte unprefixed `E8` / `E9` that starts at `off - 1`.
def xa_xao_ae_direct_p(iv: list[Any], off: int) -> bool:
    k = xa_xao_ae_find(iv, off, 0, al_wrap((al_len(iv) - 1)))
    return (
        (
            lambda ins:
                (
                    al_bool(al_num_eq(al_at(ins, 0), al_wrap((off - 1)))) and
                    (
                        al_bool(al_num_eq(al_at(ins, 1), 5)) and
                        (al_bool(al_num_eq(al_at(ins, 6), 232)) or al_bool(al_num_eq(al_at(ins, 6), 233)))
                    )
                )
        )(al_at(iv, k))
        if (k >= 0)
        else None
    )

# Index of `sym` in the packed external symbol table `bin` (`[u32 slen, bytes]*`) from position `pos`, else -1.
def xa_xao_ae_sym_idx(bin: str, pos: int, n: int, k: int, sym_2: str) -> int:
    if (pos >= n):
        return -1
    else:
        s, npos = xal_read_str_at(bin, pos)
        if al_equal(s, sym_2):
            return k
        else:
            return xa_xao_ae_sym_idx(bin, npos, n, al_wrap((k + 1)), sym_2)

# Offsets (raw packed offset words) of the `[u32 off, u32 target]` relocations of `rbin` (from `pos`) whose target
# code is the external symbol index `k`.
def xa_xao_ae_rels_to(rbin: str, pos: int, k: int, acc: list[Any]) -> list[Any]:
    if (al_wrap((pos + 8)) > al_len(rbin)):
        return reverse(acc)
    else:
        return xa_xao_ae_rels_to(rbin, al_wrap((pos + 8)), k, (
            cons(bytes_u32_at(rbin, pos), acc)
            if al_num_eq(bytes_u32_at(rbin, al_wrap((pos + 4))), k)
            else acc
        ))

# Every relocation field offset of the packed text relocation table `rbin` (x86-64: raw offsets).
def xa_xao_ae_all_offs(rbin: str, pos: int, acc: list[Any]) -> list[Any]:
    if (al_wrap((pos + 8)) > al_len(rbin)):
        return reverse(acc)
    else:
        return xa_xao_ae_all_offs(rbin, al_wrap((pos + 8)), cons(bytes_u32_at(rbin, pos), acc))

# Local `.text` targets (`bit31` set, section 0) of the relocations of `rbin` (text or cdata), as offsets.
def xa_xao_ae_local_text_tgts(rbin: str, pos: int, acc: list[Any]) -> list[Any]:
    if (al_wrap((pos + 8)) > al_len(rbin)):
        return acc
    else:
        tc = bytes_u32_at(rbin, al_wrap((pos + 4)))
        return xa_xao_ae_local_text_tgts(rbin, al_wrap((pos + 8)), (
            cons((tc & 536870911), acc)
            if (al_num_eq(((tc >> 31) & 1), 1) and al_num_eq(((tc >> 29) & 3), 0))
            else acc
        ))

# Offsets of the global definitions of the packed table `bin` (`[u32 off, u32 slen, sym]*`), returning `(vec ok offs)`
# and failing closed (`ok = nil`) on truncated headers or overflowing `slen` instead of silently dropping entries.
def xa_xao_ae_def_offs(bin: str, pos: int, acc: list[Any]) -> list[Any]:
    n = al_len(bin)
    if al_num_eq(pos, n):
        return [True, acc]
    elif (al_wrap((pos + 8)) > n):
        return [None, None]
    else:
        slen = bytes_u32_at(bin, al_wrap((pos + 4)))
        if ((slen < 0) or (slen > al_wrap((n - al_wrap((pos + 8)))))):
            return [None, None]
        else:
            return xa_xao_ae_def_offs(bin, al_wrap((al_wrap((pos + 8)) + slen)), cons(bytes_u32_at(bin, pos), acc))

# First offset of `offs` that is not a decoded instruction boundary of `iv`, else -1.
def xa_xao_ae_off_not_boundary(iv: list[Any], offs: list[Any]) -> int:
    if (offs is None):
        return -1
    elif al_truthy(xa_xao_ae_boundary_p(iv, head(offs))):
        return xa_xao_ae_off_not_boundary(iv, tail(offs))
    else:
        return head(offs)

# First relocation field offset of `offs` not lying on a decoded displacement or 32-bit immediate, else -1.
def xa_xao_ae_field_bad(iv: list[Any], offs: list[Any]) -> int:
    if (offs is None):
        return -1
    elif al_truthy(xa_xao_ae_field_ok_p(iv, head(offs))):
        return xa_xao_ae_field_bad(iv, tail(offs))
    else:
        return head(offs)

# Diagnostic (or nil) of the x86-64 text layout of object `obj` (steps 1 to 3 of Section 7.4): one uninterrupted
# linear decode of `[0, |text|)`, every text definition and local text target on a decoded boundary, and every
# `text-rel32` field wholly inside one instruction's displacement or immediate. Also returns the decode: `(vec err iv)`.
def xa_xao_ae_x64_layout(obj: list[Any]) -> list[Any]:
    tx = al_at(obj, 3)
    d = xa_xao_ae_decode_all(tx, 0, al_len(tx), None)
    oid = str(al_at(obj, 0))
    if (al_at(d, 0) is None):
        return [
            ("Link error: " + (oid + (": .text does not decode as one linear instruction chain at offset " + str(al_at(d, 1))))),
            None
        ]
    else:
        iv = al_at(d, 0)
        dr = xa_xao_ae_def_offs(al_at(obj, 7), 0, xa_xao_ae_local_text_tgts(al_at(obj, 11), 0, xa_xao_ae_local_text_tgts(al_at(obj, 12), 0, None)))
        defs_ok = al_at(dr, 0)
        nb = (xa_xao_ae_off_not_boundary(iv, al_at(dr, 1)) if al_truthy(defs_ok) else -1)
        fb = (
            xa_xao_ae_field_bad(iv, xa_xao_ae_all_offs(al_at(obj, 11), 0, None))
            if (al_truthy(defs_ok) and (nb < 0))
            else -1
        )
        if (not al_truthy(defs_ok)):
            return [("Link error: " + (oid + ": malformed or truncated text_defs table")), iv]
        elif (nb >= 0):
            return [
                ("Link error: " + (oid + (": text definition at " + (str(nb) + " is not on a decoded instruction boundary")))),
                iv
            ]
        elif (fb >= 0):
            return [
                ("Link error: " + (oid + (": text relocation at " + (str(fb) + " splits a decoded instruction")))),
                iv
            ]
        else:
            return [None, iv]

# Diagnostic (or nil) for the relocation fields `offs` of `obj` against a worker alias on x86-64 (step 4).
def xa_xao_ae_x64_direct(iv: list[Any], offs: list[Any], oid: str, sym_2: str) -> Any:
    if (offs is None):
        return None
    elif al_truthy(xa_xao_ae_direct_p(iv, head(offs))):
        return xa_xao_ae_x64_direct(iv, tail(offs), oid, sym_2)
    else:
        return ("Link error: relocation against guard-eliding worker alias " + (sym_2 + (" in " + (oid + (" at " + (str(head(offs)) + " is not the rel32 of a direct call or jump"))))))

# Diagnostic (or nil) for the packed AArch64 relocations `raws` of `obj` against a worker alias: kind `CALL26` (0) on
# a `bl` word or `JUMP26` (1) on a `b` word, 4-aligned and inside `.text`; `ADR21`, `ABS64` and mismatches fail.
def xa_xao_ae_a64_direct(tx: str, raws: list[Any], oid: str, sym_2: str) -> Any:
    if (raws is None):
        return None
    else:
        raw = head(raws)
        kind = (raw >> 29)
        off = (raw & 536870911)
        w = (
            bytes_u32_at(tx, off)
            if (al_num_eq((off & 3), 0) and (al_wrap((off + 4)) <= al_len(tx)))
            else -1
        )
        top = (-1 if (w < 0) else (w & 4227858432))
        ok = (
            (al_bool(al_num_eq(kind, 0)) and al_bool(al_num_eq(top, 2483027968))) or
            (al_bool(al_num_eq(kind, 1)) and al_bool(al_num_eq(top, 335544320)))
        )
        if al_truthy(ok):
            return xa_xao_ae_a64_direct(tx, tail(raws), oid, sym_2)
        else:
            return ("Link error: AArch64 relocation against guard-eliding worker alias " + (sym_2 + (" in " + (oid + " is not a CALL26 bl or JUMP26 b"))))

# Emitter descriptor (`abi-desc`) the provider object `prov` carries for worker alias `sym`, or nil. The object
# format has no descriptor slot before W13-Z (B's `xa-air-dual-abi-desc` emits none), so every lookup fails closed.
def xa_xao_ae_provider_desc(prov: list[Any], sym_2: str) -> Any:
    return None

# Cached x86-64 layout lookup for object `obj` (index `oi`), decoding `.text` at most once per object index.
def xa_xao_ae_x64_layout_cached(oi: int, obj: list[Any], lcache: dict[int, list[Any]]) -> tuple[list[Any], dict[int, list[Any]]]:
    if (oi in lcache):
        return (lcache.get(oi), lcache)
    else:
        lay = xa_xao_ae_x64_layout(obj)
        return (lay, map_put(lcache, oi, lay))

# Memoized diagnostic (or nil) plus updated layout cache for relocations against worker alias `sym` in `obj` (`oi`).
def xa_xao_ae_rel_diag_cached(sym_2: str, oi: int, obj: list[Any], ctx: list[Any], lcache: dict[int, list[Any]]) -> tuple[Any, dict[int, list[Any]]]:
    k = xa_xao_ae_sym_idx(al_at(obj, 13), 0, al_len(al_at(obj, 13)), 0, sym_2)
    trels = (None if (k < 0) else xa_xao_ae_rels_to(al_at(obj, 11), 0, k, None))
    crels = (None if (k < 0) else xa_xao_ae_rels_to(al_at(obj, 12), 0, k, None))
    owner = (al_at(ctx, 2)).get(sym_2)
    oid = str(al_at(obj, 0))
    is_a64 = al_at(ctx, 1)
    if pairp(crels):
        return (("Link error: data relocation against guard-eliding worker alias " + (sym_2 + (" in " + oid))), lcache)
    elif (owner is None):
        return (("Link error: guard-eliding worker alias " + (sym_2 + " has no defining object")), lcache)
    elif al_num_eq(owner, oi):
        return (("Link error: object " + (oid + (" references its own worker alias " + sym_2))), lcache)
    elif al_truthy(is_a64):
        derr = xa_xao_ae_a64_direct(al_at(obj, 3), trels, oid, sym_2)
        if al_truthy(derr):
            return (derr, lcache)
        else:
            return xa_xao_ae_provider_diag_cached(sym_2, owner, ctx, lcache)
    else:
        lay, lc1 = xa_xao_ae_x64_layout_cached(oi, obj, lcache)
        derr = al_or(al_at(lay, 0), lambda: xa_xao_ae_x64_direct(al_at(lay, 1), trels, oid, sym_2))
        if al_truthy(derr):
            return (derr, lc1)
        else:
            return xa_xao_ae_provider_diag_cached(sym_2, owner, ctx, lc1)

# Memoized diagnostic (or nil) plus updated layout cache for the provider object `owner` of worker alias `sym`.
def xa_xao_ae_provider_diag_cached(sym_2: str, owner: int, ctx: list[Any], lcache: dict[int, list[Any]]) -> tuple[Any, dict[int, list[Any]]]:
    prov = xa_xao_ae_obj_at(al_at(ctx, 0), owner)
    if (prov is None):
        return (("Link error: provider of guard-eliding worker alias " + (sym_2 + " is not linked")), lcache)
    elif (not al_truthy(al_at(ctx, 1))):
        lay, lc1 = xa_xao_ae_x64_layout_cached(owner, prov, lcache)
        if stringp(al_at(lay, 0)):
            return (al_at(lay, 0), lc1)
        elif (xa_xao_ae_provider_desc(prov, sym_2) is None):
            return (("Link error: stale abi-entry for " + (sym_2 + ("; rebuild " + (str(al_at(prov, 0)) + " importers (provider has no abi-desc)")))), lc1)
        else:
            return (None, lc1)
    elif (xa_xao_ae_provider_desc(prov, sym_2) is None):
        return (("Link error: stale abi-entry for " + (sym_2 + ("; rebuild " + (str(al_at(prov, 0)) + " importers (provider has no abi-desc)")))), lcache)
    else:
        return (None, lcache)

# Linked object with index `oi` among `iobjs`, else nil.
def xa_xao_ae_obj_at(iobjs: list[XalIdxobjpair], oi: int) -> Any:
    if (iobjs is None):
        return None
    elif al_num_eq(head(head(iobjs)), oi):
        return tail(head(iobjs))
    else:
        return xa_xao_ae_obj_at(tail(iobjs), oi)

# True when every `M` line of the XIF1 interface `text` from position `pos` that holds an `abi-entry` form (head in
# any case, any spacing) is exactly one well-formed current record (xa-xao-abi-entry-form-ok-p); other lines are left
# to the interface parser.
def xa_xao_abi_entry_check_at(text: str, pos: int) -> bool:
    if (pos >= al_len(text)):
        return True
    else:
        le0 = string_find(text, "\n", pos)
        le = (al_len(text) if (le0 < 0) else le0)
        return (
            xa_xao_abi_entry_check_at(text, al_wrap((le + 1)))
            if al_truthy(xa_xao_ae_line_ok_p(text, pos, le))
            else None
        )

# True unless line `[s, e)` of an interface is an `M` line naming an `abi-entry` that is not one valid record.
def xa_xao_ae_line_ok_p(text: str, s: int, e: int) -> bool:
    m_p = (string_eq_at(text, s, "M ") if (al_wrap((e - s)) > 2) else None)
    body = (xal_xif_unesc_line(text, al_wrap((s + 2)), e) if al_truthy(m_p) else None)
    r = (try_parse_lisp(body) if stringp(body) else None)
    fs = (al_at(r, 1) if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))) else None)
    if (not al_truthy(xa_xao_ae_any_entry_p(fs))):
        return True
    elif pairp(tail(fs)):
        return None
    else:
        return xa_xao_abi_entry_form_ok_p(head(fs))

# True when a form of `fs` is a list whose head symbol is `abi-entry` in any case.
def xa_xao_ae_any_entry_p(fs) -> bool:
    if (not pairp(fs)):
        return None
    elif (pairp(head(fs)) and
        symbolp(head(head(fs))) and
        al_equal(string_downcase(str(head(head(fs)))), "abi-entry")):
        return True
    else:
        return xa_xao_ae_any_entry_p(tail(fs))

# Field `(k ...)` (head compared in lower case) of the record field list `fs`, else nil.
def xa_xao_ae_field(fs, k: str) -> Any:
    if (not pairp(fs)):
        return None
    elif (pairp(head(fs)) and
        symbolp(head(head(fs))) and
        al_equal(string_downcase(str(head(head(fs)))), k)):
        return head(fs)
    else:
        return xa_xao_ae_field(tail(fs), k)

# True when every field of `fs` is a proper list with one of the nine record heads and no head repeats.
def xa_xao_ae_fields_ok_p(fs, seen) -> bool:
    if (fs is None):
        return al_bool(al_num_eq(al_len(seen), 9))
    elif (not (pairp(fs) and
        pairp(head(fs)) and
        al_truthy(xal_xif_proper_list_p(head(fs))) and
        symbolp(head(head(fs))))):
        return None
    else:
        h = string_downcase(str(head(head(fs))))
        return (
            (
                xa_xao_ae_fields_ok_p(tail(fs), map_put(seen, h, True))
                if (al_equal(h, "abi") or
                    al_equal(h, "provider") or
                    al_equal(h, "target") or
                    al_equal(h, "opts") or
                    al_equal(h, "obj") or
                    al_equal(h, "worker-kind") or
                    al_equal(h, "params") or
                    al_equal(h, "rets") or
                    al_equal(h, "dropped-guards"))
                else None
            )
            if (not (h in seen))
            else None
        )

# True when field `f` is `(k "<non-empty string>")`.
def xa_xao_ae_str1_p(f) -> bool:
    return (
        pairp(f) and
        (
            pairp(tail(f)) and
            (al_bool((tail(tail(f)) is None)) and (stringp(nth(1, f)) and al_bool((al_len(nth(1, f)) > 0))))
        )
    )

# True when every element of `xs` is a rep symbol `val`, `i64` or `f64`.
def xa_xao_ae_reps_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not (pairp(xs) and symbolp(head(xs)))):
        return None
    elif al_truthy((lambda r: (al_equal(r, "val") or (al_equal(r, "i64") or al_equal(r, "f64"))))(str(head(xs)))):
        return xa_xao_ae_reps_p(tail(xs))
    else:
        return None

# True when every element of `xs` is a dropped guard `(I FACT)` with a fixnum `I >= 0`.
def xa_xao_ae_guards_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not (pairp(xs) and pairp(head(xs)) and pairp(tail(head(xs))) and (tail(tail(head(xs))) is None))):
        return None
    elif (numberp(head(head(xs))) and (not f64p(head(head(xs)))) and (head(head(xs)) >= 0)):
        return xa_xao_ae_guards_p(tail(xs))
    else:
        return None

# True when `s` is 64 lowercase hex digits.
def xa_xao_ae_hex64_p(s) -> bool:
    return ((xa_xao_ae_hex_from_p(s, 0) if al_num_eq(al_len(s), 64) else None) if stringp(s) else None)

# True when bytes `i..` of `s` are lowercase hex digits.
def xa_xao_ae_hex_from_p(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return True
    elif al_truthy((
        lambda c:
            ((al_bool((c >= 48)) and al_bool((c <= 57))) or (al_bool((c >= 97)) and al_bool((c <= 102))))
    )(al_at(s, i))):
        return xa_xao_ae_hex_from_p(s, al_wrap((i + 1)))
    else:
        return None

# Lowercase hex text of bytes `[i, n)` of the byte string `b`.
def xa_xao_ae_hex(b: str, i: int, n: int, acc: list[Any]) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        return xa_xao_ae_hex(b, al_wrap((i + 1)), n, cons(
            al_sub("0123456789abcdef", (al_at(b, i) & 15), al_wrap(((al_at(b, i) & 15) + 1))),
            cons(al_sub("0123456789abcdef", (al_at(b, i) >> 4), al_wrap(((al_at(b, i) >> 4) + 1))), acc)
        ))

# Record fields `fs` without the `obj` field, in order.
def xa_xao_ae_no_obj(fs, acc: list[Any]) -> list[Any]:
    if (fs is None):
        return reverse(acc)
    elif (pairp(head(fs)) and al_equal(string_downcase(str(head(head(fs)))), "obj")):
        return xa_xao_ae_no_obj(tail(fs), acc)
    else:
        return xa_xao_ae_no_obj(tail(fs), cons(head(fs), acc))

# Alias `__air_w_<h16>_<name>` recomputed from record `f` with the builtin `sha256` over the same canonical text the
# compiler hashes (xa-xif-abi-entry-h16: the record without its worker symbol and `obj`, provider identity included).
def xa_xao_ae_alias(f) -> str:
    d = sha256(format_sexp(cons(sym("abi-entry"), cons(nth(1, f), xa_xao_ae_no_obj(tail(tail(tail(f))), None)))))
    return ("__air_w_" + (xa_xao_ae_hex(d, 0, 8, None) + ("_" + nth(1, f))))

# Count `(ngpr . nfp)` representations in rep list `rs`.
# local
def xa_xao_ae_cnt_reps(rs, ng: int, nf: int) -> XalIntpair:
    if (rs is None):
        return cons(ng, nf)
    elif al_equal(str(head(rs)), "f64"):
        return xa_xao_ae_cnt_reps(tail(rs), ng, al_wrap((nf + 1)))
    else:
        return xa_xao_ae_cnt_reps(tail(rs), al_wrap((ng + 1)), nf)

# True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
# local
def xa_xao_ae_worker_kind_ok_p(k: str, tgt: str, ps, rs) -> bool:
    nrs = al_len(rs)
    nps = al_len(ps)
    rc = xa_xao_ae_cnt_reps(rs, 0, 0)
    ng = head(rc)
    nf = tail(rc)
    win64 = (al_bool((string_find(tgt, "windows", 0) >= 0)) or al_equal(tgt, "win64"))
    x64 = (
        win64
        if al_truthy(win64)
        else (al_bool((string_find(tgt, "x86_64", 0) >= 0)) or al_bool((string_find(tgt, "x86-64", 0) >= 0)))
    )
    mv_ok = (
        al_bool((nrs >= 2)) and
        (
            al_bool((nrs <= 8)) and
            (
                (al_bool((not al_truthy(x64))) or al_bool((ng <= 4))) and
                (al_bool((not al_truthy(win64))) or al_bool((nf <= 6)))
            )
        )
    )
    v2_ok = (
        al_bool((not al_truthy(win64))) and
        (al_bool((nps <= 32)) and al_bool((tail(xa_xao_ae_cnt_reps(ps, 0, 0)) > 0)))
    )
    if (al_equal(k, "raw-f64") or al_equal(k, "raw-f64+unchecked")):
        return (
            al_bool(al_num_eq(nrs, 1)) and
            (al_bool((tail(xa_xao_ae_cnt_reps(ps, 0, 0)) > 0)) or al_bool((nf > 0)))
        )
    elif al_equal(k, "unchecked"):
        return al_bool(al_num_eq(nrs, 1))
    elif (al_equal(k, "raw-f64-v2") or al_equal(k, "raw-f64-v2+unchecked")):
        return (v2_ok if al_num_eq(nrs, 1) else None)
    elif (al_equal(k, "raw-mv") or al_equal(k, "raw-mv+unchecked")):
        return mv_ok
    elif (al_equal(k, "raw-f64-v2+raw-mv") or al_equal(k, "raw-f64-v2+raw-mv+unchecked")):
        return (v2_ok if al_truthy(mv_ok) else None)
    else:
        return None

# True for a well-formed current `(abi-entry "<name>" "<worker-sym>" FIELD ...)` record: the full schema (each of the
# nine fields exactly once, ABI 1, non-empty provider, target and opts, a 64-hex `obj`, a known worker kind matching
# its target and rep lists, dropped guards) and a worker symbol equal to the recomputed alias.
def xa_xao_abi_entry_form_ok_p(f) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda fs:
                                        (
                                            lambda ab:
                                                (
                                                    lambda ob:
                                                        (
                                                            lambda tg:
                                                                (
                                                                    lambda wk:
                                                                        (
                                                                            lambda pf:
                                                                                (
                                                                                    lambda rf:
                                                                                        (
                                                                                            lambda ps:
                                                                                                (
                                                                                                    lambda rs:
                                                                                                        (
                                                                                                            lambda k:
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
                                                                                                                                                            (
                                                                                                                                                                (
                                                                                                                                                                    (
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(nth(2, f), xa_xao_ae_alias(f))
                                                                                                                                                                            if al_truthy(xa_xao_ae_guards_p(tail(xa_xao_ae_field(fs, "dropped-guards"))))
                                                                                                                                                                            else None
                                                                                                                                                                        )
                                                                                                                                                                        if al_truthy(xa_xao_ae_worker_kind_ok_p(k, nth(1, tg), ps, rs))
                                                                                                                                                                        else None
                                                                                                                                                                    )
                                                                                                                                                                    if (tail(tail(wk)) is None)
                                                                                                                                                                    else None
                                                                                                                                                                )
                                                                                                                                                                if al_truthy(xa_xao_ae_reps_p(rs))
                                                                                                                                                                else None
                                                                                                                                                            )
                                                                                                                                                            if al_truthy(xa_xao_ae_reps_p(ps))
                                                                                                                                                            else None
                                                                                                                                                        )
                                                                                                                                                        if al_truthy(xa_xao_ae_hex64_p(nth(1, ob)))
                                                                                                                                                        else None
                                                                                                                                                    )
                                                                                                                                                    if al_truthy(xa_xao_ae_str1_p(ob))
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_truthy(xa_xao_ae_str1_p(xa_xao_ae_field(fs, "opts")))
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if al_truthy(xa_xao_ae_str1_p(tg))
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if al_truthy(xa_xao_ae_str1_p(xa_xao_ae_field(fs, "provider")))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if (tail(tail(ab)) is None)
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_equal(nth(1, ab), 1)
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if pairp(tail(ab))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if pairp(ab)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_truthy(xa_xao_ae_fields_ok_p(fs, {}))
                                                                                                                    else None
                                                                                                                )
                                                                                                        )((str(nth(1, wk)) if (pairp(wk) and pairp(tail(wk)) and symbolp(nth(1, wk))) else ""))
                                                                                                )((tail(rf) if pairp(rf) else None))
                                                                                        )((tail(pf) if pairp(pf) else None))
                                                                                )(xa_xao_ae_field(fs, "rets"))
                                                                        )(xa_xao_ae_field(fs, "params"))
                                                                )(xa_xao_ae_field(fs, "worker-kind"))
                                                        )(xa_xao_ae_field(fs, "target"))
                                                )(xa_xao_ae_field(fs, "obj"))
                                        )(xa_xao_ae_field(fs, "abi"))
                                )(tail(tail(tail(f))))
                                if (al_len(nth(1, f)) > 0)
                                else None
                            )
                            if stringp(nth(2, f))
                            else None
                        )
                        if stringp(nth(1, f))
                        else None
                    )
                    if pairp(tail(tail(f)))
                    else None
                )
                if pairp(tail(f))
                else None
            )
            if al_truthy(xal_xif_proper_list_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# Vet the `abi-entry` records of one XIF1 interface text before it is parsed.
def xa_xao_abi_entry_check(text: str) -> bool:
    return xa_xao_abi_entry_check_at(text, 0)

# `(vec owners err)` after recording every `__air_w_*` definition of the packed `[u32 off, u32 slen, sym]*` table
# `bin` of object `oi` in `owners`; `err` names any duplicate definition (same or foreign object), else nil.
def xa_xao_abi_entry_owners_bin(bin: str, pos: int, n: int, oi: int, owners: XalIntmap) -> list[Any]:
    if (pos >= n):
        return [owners, None]
    else:
        slen = xal_read_u32_at(bin, al_wrap((pos + 4)))
        s0 = al_wrap((pos + 8))
        sym_2 = xal_read_slice_at(bin, s0, slen, "def sym")
        w_p = string_eq_at(sym_2, 0, "__air_w_")
        prev = (owners.get(sym_2) if al_truthy(w_p) else None)
        if (not al_truthy(w_p)):
            return xa_xao_abi_entry_owners_bin(bin, al_wrap((s0 + slen)), n, oi, owners)
        elif (not (prev is None)):
            return [
                owners,
                ("Link error: guard-eliding worker alias " + sym_2 + " is defined twice or by a foreign object")
            ]
        else:
            return xa_xao_abi_entry_owners_bin(bin, al_wrap((s0 + slen)), n, oi, map_put(owners, sym_2, oi))

# `(vec owners err)` over the global text and deferred closure definition tables of every non-runtime object of
# `iobjs`, pinning each worker alias to its one defining object (including objects lacking a local prefix).
def xa_xao_abi_entry_owners(iobjs: list[XalIdxobjpair], owners: XalIntmap) -> list[Any]:
    if (iobjs is None):
        return [owners, None]
    else:
        oi = head(head(iobjs))
        obj = tail(head(iobjs))
        if al_truthy(al_at(obj, 2)):
            return xa_xao_abi_entry_owners(tail(iobjs), owners)
        else:
            r1 = xa_xao_abi_entry_owners_bin(al_at(obj, 7), 0, al_len(al_at(obj, 7)), oi, owners)
            r2 = (
                r1
                if al_truthy(al_at(r1, 1))
                else xa_xao_abi_entry_owners_bin(al_at(obj, 15), 0, al_len(al_at(obj, 15)), oi, al_at(r1, 0))
            )
            if al_truthy(al_at(r2, 1)):
                return r2
            else:
                return xa_xao_abi_entry_owners(tail(iobjs), al_at(r2, 0))

# First diagnostic (plus updated layout cache) for a relocation of object `obj` (`oi`) against a worker alias.
def xa_xao_abi_entry_obj_rels(rbin: str, pos: int, n: int, oi: int, obj: list[Any], ctx: list[Any], lcache: dict[int, list[Any]]) -> tuple[Any, dict[int, list[Any]]]:
    if (pos >= n):
        return (None, lcache)
    else:
        sym_2, npos = xal_read_str_at(rbin, pos)
        if al_truthy(string_eq_at(sym_2, 0, "__air_w_")):
            err, lc1 = xa_xao_ae_rel_diag_cached(sym_2, oi, obj, ctx, lcache)
            if al_truthy(err):
                return (err, lc1)
            else:
                return xa_xao_abi_entry_obj_rels(rbin, npos, n, oi, obj, ctx, lc1)
        else:
            return xa_xao_abi_entry_obj_rels(rbin, npos, n, oi, obj, ctx, lcache)

# First relocation diagnostic over the final packed relocation tables of the objects `xs` (fresh or decoded), or nil.
def xa_xao_abi_entry_rels_loop(xs: list[XalIdxobjpair], ctx: list[Any], lcache: dict[int, list[Any]]) -> Any:
    if (xs is None):
        return None
    else:
        oi = head(head(xs))
        obj = tail(head(xs))
        err, lc1 = xa_xao_abi_entry_obj_rels(al_at(obj, 13), 0, al_len(al_at(obj, 13)), oi, obj, ctx, lcache)
        if al_truthy(err):
            return err
        else:
            return xa_xao_abi_entry_rels_loop(tail(xs), ctx, lc1)

# Full `abi-entry` link check over every linked object `iobjs` for the target `is-a64`: pin each worker alias to one
# defining object, then check every relocation against one; returns the first diagnostic or nil.
def xa_xao_abi_entry_verify_links(iobjs: list[XalIdxobjpair], is_a64: bool) -> Any:
    ow = xa_xao_abi_entry_owners(iobjs, {})
    if al_truthy(al_at(ow, 1)):
        return al_at(ow, 1)
    else:
        return xa_xao_abi_entry_rels_loop(iobjs, [iobjs, is_a64, al_at(ow, 0)], {})

