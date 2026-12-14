# [Alien pure view (python) | 133 fns, 0 structs | 4 effectful]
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

# Read unsigned byte at offset `p` in `s`.
# local
def xav_fp_u8(s: str, p: int) -> int:
    return al_at(s, p)

# Read signed 8-bit integer at offset `p` in `s`.
# local
def xav_fp_i8(s: str, p: int) -> int:
    b = al_at(s, p)
    if (b >= 128):
        return al_wrap((b - 256))
    else:
        return b

# Read unsigned 32-bit little-endian integer at offset `p` in `s`.
# local
def xav_fp_u32(s: str, p: int) -> int:
    return (al_at(s, p) | (al_wrap((al_at(s, al_wrap((p + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((p + 2))) << 16)) | al_wrap((al_at(s, al_wrap((p + 3))) << 24)))))

# Read signed 32-bit little-endian integer at offset `p` in `s`.
# local
def xav_fp_i32(s: str, p: int) -> int:
    u = xav_fp_u32(s, p)
    if (u >= 2147483648):
        return al_wrap((u - 4294967296))
    else:
        return u

# Read unsigned 64-bit little-endian word at offset `p` in `s` (returns big int if >= 2^61).
# local
def xav_fp_u64(s: str, p: int) -> Any:
    return (xav_fp_u32(s, p) + (xav_fp_u32(s, al_wrap((p + 4))) * 4294967296))

# Convert a raw byte string to lowercase hexadecimal.
# local
def xav_fp_hex_loop(s: str, i: int, n: int, acc: list[Any]) -> str:
    if (i >= n):
        return string_join(reverse(acc), "")
    else:
        b = al_at(s, i)
        dig = "0123456789abcdef"
        hi = al_sub(dig, (b >> 4), al_wrap(((b >> 4) + 1)))
        lo = al_sub(dig, (b & 15), al_wrap(((b & 15) + 1)))
        return xav_fp_hex_loop(s, al_wrap((i + 1)), n, cons((hi + lo), acc))

# Genuine SHA-256 lowercase 64-char hex digest of raw bytes `s` for item MACH-SHA binding.
# local
def xav_fp_sha256_hex(s: str) -> str:
    return xav_fp_hex_loop(sha256(s), 0, 32, None)

# Decode one hex nibble character to 0..15.
# local
def xav_fp_hex_nib(c: int) -> int:
    if ((c >= 48) and (c <= 57)):
        return al_wrap((c - 48))
    elif ((c >= 97) and (c <= 102)):
        return al_wrap((c - 87))
    else:
        return al_wrap((c - 55))

# Binary search sorted item vector `#(name kind start end extra sha edges)` for `va` in `[start, end)`.
# local
def xav_fp_find_item(iv: list[Any], lo: int, hi: int, va: int) -> Any:
    if (lo >= hi):
        return None
    else:
        mid = (al_wrap((lo + hi)) >> 1)
        it = al_at(iv, mid)
        st = al_at(it, 2)
        en = al_at(it, 3)
        if (va < st):
            return xav_fp_find_item(iv, lo, mid, va)
        elif (va >= en):
            return xav_fp_find_item(iv, al_wrap((mid + 1)), hi, va)
        else:
            return it

# True when `va` lies inside the 8-byte flag word `[g, g + 8)`.
# local
def xav_fp_in_flag_p(va, g: int) -> bool:
    return (al_bool((va >= g)) and al_bool((va < (g + 8))))

# True when `[va, va + w)` overlaps `[g, g + 8)`.
# local
def xav_fp_overlap_flag_p(va, w: int, g: int) -> bool:
    return (al_bool((va < (g + 8))) and al_bool(((va + w) > g)))

# True when bytes `[p, end)` of `s` are decoded x86-64 alignment padding (nop, 66 90, 0f 1f ..., int3).
# local
def xav_fp_pad_bytes_p(s: str, p: int, end: int) -> bool:
    if (p >= end):
        return True
    else:
        b0 = al_at(s, p)
        if (al_num_eq(b0, 144) or al_num_eq(b0, 204)):
            return xav_fp_pad_bytes_p(s, al_wrap((p + 1)), end)
        elif (al_num_eq(b0, 102) and (al_wrap((p + 1)) < end) and al_num_eq(al_at(s, al_wrap((p + 1))), 144)):
            return xav_fp_pad_bytes_p(s, al_wrap((p + 2)), end)
        elif (al_num_eq(b0, 15) and (al_wrap((p + 2)) < end) and al_num_eq(al_at(s, al_wrap((p + 1))), 31)):
            mrm = al_at(s, al_wrap((p + 2)))
            mod = (mrm >> 6)
            rm = (mrm & 7)
            sib = (1 if ((mod < 3) and al_num_eq(rm, 4)) else 0)
            disp = (1 if al_num_eq(mod, 1) else (4 if (al_num_eq(mod, 2) or (al_num_eq(mod, 0) and al_num_eq(rm, 5))) else 0))
            nxt = al_wrap((p + al_wrap((3 + al_wrap((sib + disp))))))
            if (nxt <= end):
                return xav_fp_pad_bytes_p(s, nxt, end)
            else:
                return None
        elif (al_num_eq(b0, 102) and
            (al_wrap((p + 2)) < end) and
            al_num_eq(al_at(s, al_wrap((p + 1))), 15) and
            al_num_eq(al_at(s, al_wrap((p + 2))), 31)):
            return xav_fp_pad_bytes_p(s, al_wrap((p + 1)), end)
        elif (al_num_eq(b0, 102) and
            (al_wrap((p + 3)) < end) and
            al_num_eq(al_at(s, al_wrap((p + 1))), 46) and
            al_num_eq(al_at(s, al_wrap((p + 2))), 15) and
            al_num_eq(al_at(s, al_wrap((p + 3))), 31)):
            return xav_fp_pad_bytes_p(s, al_wrap((p + 2)), end)
        else:
            return None

# True when padding bytes `[p, end)` can fall through (no `int3` byte 0xCC in the padding span).
# local
def xav_fp_pad_falls_through_p(s: str, p: int, end: int) -> bool:
    if (p >= end):
        return True
    elif al_num_eq(al_at(s, p), 204):
        return None
    else:
        return xav_fp_pad_falls_through_p(s, al_wrap((p + 1)), end)

# Canonical 527-byte hex skeleton of `m4b_detect_cpu_features` with zeroed 4-byte open relocation fields.
# local
def xav_fp_det_canon_hex() -> str:
    return ("e80000000053b8000000004889050000000048890500000000488905000000000fa24989c04983f8010f82de010000b8010000000fa24989c94d89ca" + "4981e2000000384981fa00000038755a4831c90f01d04883e0064883f806754a4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d" + "1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201ebe3b801000000488905000000004983f8070f825d0100004d89ca49" + "81e2001000184981fa001000180f85af0000004831c90f01d04883e0064883f8060f859b000000b8070000004831c90fa2f6c3200f84880000004c8b" + "1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074544883c1014983c201ebe3" + "4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201" + "ebe3b801000000488905000000004d89ca4981e2000208004981fa000208000f8580000000b8070000004831c90fa248f7c3000000200f8469000000" + "4c8b05000000004983f80074504d8b084983f90074474983c0084c8d150000000041bb100000004983fb00741b490fb601490fb6124839d075d34983" + "c1014983c2014983eb01ebdf490fb6014883f831750b490fb641014883f800740cb801000000488905000000005bc3")

# Open 4-byte relocation field offsets within the 527-byte `m4b_detect_cpu_features` body.
# local
def xav_fp_det_open_offs() -> list[Any]:
    return [1, 14, 21, 28, 95, 121, 162, 241, 267, 303, 329, 370, 423, 449, 521]

# Canonical 408-byte hex skeleton of `m4b_detect_sse42` with zeroed 4-byte open fields at offsets 33, 180, 197, 374.
# local
def xav_fp_sse42_canon_hex() -> str:
    return ("53b8010000004831c90fa25bb80200000048f7c1000010000f84550100004c8b05000000004983f800745c4d8b084983f90074534983c0084c8d153c" + "01000041bb0f0000004983fb00741b490fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8" + "007402ebaeb802000000e9ec000000b801000000f6c1020f84de000000b8030000004989ca4981e2000000184981fa000000180f85c20000004c8b05" + "0000000041f6c0080f85ac0000004c8b05000000004983f80074594d8b084983f90074504983c0084c8d15a700000041bb0e0000004983fb00741b49" + "0fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8007402ebaeb803000000eb4b53b80000" + "00000fa24883f80772304831c90f01d04883e0064883f8067520b8070000004831c90fa2f6c320741148f7c10004000074085bb807000000eb0d5bb8" + "03000000eb05b80b00000048890500000000c3414c49454e5f4e4f5f53534534323d414c49454e5f4e4f5f415658323d")

# True when offset `i` lies inside one of the 4-byte open relocation fields `opens`.
# local
def xav_fp_in_open_p(i: int, opens: list[Any]) -> bool:
    if (opens is None):
        return None
    elif ((i >= head(opens)) and (i < al_wrap((head(opens) + 4)))):
        return True
    else:
        return xav_fp_in_open_p(i, tail(opens))

# Compare every pinned byte of a skeleton of length `n` against hex string `hex`, skipping `opens`.
# local
def xav_fp_match_skel(elf: str, foff: int, hex: str, opens: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(xav_fp_in_open_p(i, opens)):
        return xav_fp_match_skel(elf, foff, hex, opens, al_wrap((i + 1)), n)
    else:
        want = (al_wrap((xav_fp_hex_nib(al_at(hex, al_wrap((2 * i)))) << 4)) | xav_fp_hex_nib(al_at(hex, al_wrap((al_wrap((2 * i)) + 1)))))
        if al_num_eq(al_at(elf, al_wrap((foff + i))), want):
            return xav_fp_match_skel(elf, foff, hex, opens, al_wrap((i + 1)), n)
        else:
            return None

# Resolve a 4-byte RIP-relative displacement at offset `off` inside an item starting at `va`/`foff`.
# local
def xav_fp_det_rip(elf: str, va: int, foff: int, off: int) -> int:
    return al_wrap((al_wrap((va + al_wrap((off + 4)))) + xav_fp_i32(elf, al_wrap((foff + off)))))

# Verify pinned 408-byte `m4b_detect_sse42` body and its four open fields (`rt_cli_envp` x2, `rt_has_sse42` x2).
# local
def xav_fp_check_sse42(elf: str, vbase: int, dv: int, fb_end: int, sse_it: Any, envp_va: int, g_fma: int, g_f16: int, g_sha: int) -> str:
    if ((sse_it is None) or (not al_eq(al_at(sse_it, 1), sym("stub")))):
        return "missing canonical m4b_detect_sse42 stub"
    else:
        va = al_at(sse_it, 2)
        en = al_at(sse_it, 3)
        foff = al_wrap((va - vbase))
        if (not al_num_eq(al_wrap((en - va)), 408)):
            return "m4b_detect_sse42 length differs from canonical 408 bytes"
        elif (not al_truthy(xav_fp_match_skel(elf, foff, xav_fp_sse42_canon_hex(), [33, 180, 197, 374], 0, 408))):
            return "m4b_detect_sse42 bytes or internal CFG differ from canonical"
        else:
            e1_va = xav_fp_det_rip(elf, va, foff, 33)
            g_sse_r = xav_fp_det_rip(elf, va, foff, 180)
            e2_va = xav_fp_det_rip(elf, va, foff, 197)
            g_sse = xav_fp_det_rip(elf, va, foff, 374)
            if ((not al_num_eq(e1_va, envp_va)) or (not al_num_eq(e2_va, envp_va))):
                return "m4b_detect_sse42 rt_cli_envp target disagrees with detector"
            elif (not al_num_eq(g_sse_r, g_sse)):
                return "m4b_detect_sse42 rt_has_sse42 load and store targets disagree"
            elif (not al_num_eq((g_sse & 7), 0)):
                return "m4b_detect_sse42 flag word is not 8-byte aligned"
            elif ((g_sse < dv) or (al_wrap((g_sse + 8)) > fb_end)):
                return "m4b_detect_sse42 flag word is not file-backed in RW data"
            elif (al_num_eq(g_sse, g_fma) or al_num_eq(g_sse, g_f16) or al_num_eq(g_sse, g_sha)):
                return "m4b_detect_sse42 flag word overlaps FMA/F16C/SHA-NI guard flags"
            else:
                return ""

# Verify canonical `m4b_detect_cpu_features` + its sole callee `m4b_detect_sse42`; return `#(err g-fma g-f16 g-sha sse-st)`.
# local
def xav_fp_check_detector(elf: str, vbase: int, data_off: int, dv: int, data_filesz: int, data_memsz: int, iv: list[Any], niv: int, det_it: list[Any]) -> list[Any]:
    va = al_at(det_it, 2)
    en = al_at(det_it, 3)
    foff = al_wrap((va - vbase))
    rw_end = al_wrap((dv + data_memsz))
    fb_end = al_wrap((dv + data_filesz))
    if (not al_num_eq(al_wrap((en - va)), 527)):
        return ["m4b_detect_cpu_features length differs from canonical 527 bytes", 0, 0, 0, 0]
    elif (not al_truthy(xav_fp_match_skel(elf, foff, xav_fp_det_canon_hex(), xav_fp_det_open_offs(), 0, 527))):
        return ["m4b_detect_cpu_features bytes or internal CFG displacements differ from canonical", 0, 0, 0, 0]
    else:
        sse_va = xav_fp_det_rip(elf, va, foff, 1)
        sse_it = xav_fp_find_item(iv, 0, niv, sse_va)
        z_fma = xav_fp_det_rip(elf, va, foff, 14)
        z_f16 = xav_fp_det_rip(elf, va, foff, 21)
        z_sha = xav_fp_det_rip(elf, va, foff, 28)
        g_f16 = xav_fp_det_rip(elf, va, foff, 162)
        g_fma = xav_fp_det_rip(elf, va, foff, 370)
        g_sha = xav_fp_det_rip(elf, va, foff, 521)
        e1 = xav_fp_det_rip(elf, va, foff, 95)
        e2 = xav_fp_det_rip(elf, va, foff, 241)
        e3 = xav_fp_det_rip(elf, va, foff, 303)
        e4 = xav_fp_det_rip(elf, va, foff, 423)
        s1 = xav_fp_det_rip(elf, va, foff, 121)
        s2 = xav_fp_det_rip(elf, va, foff, 267)
        s3 = xav_fp_det_rip(elf, va, foff, 329)
        s4 = xav_fp_det_rip(elf, va, foff, 449)
        if ((sse_it is None) or (not al_num_eq(sse_va, al_at(sse_it, 2)))):
            return ["m4b_detect_cpu_features leading call does not target a stub start", 0, 0, 0, 0]
        elif (not (al_num_eq(z_fma, g_fma) and al_num_eq(z_f16, g_f16) and al_num_eq(z_sha, g_sha))):
            return ["m4b_detect_cpu_features zero-store and set-to-1 store targets disagree", 0, 0, 0, 0]
        elif (not (al_num_eq(e1, e2) and al_num_eq(e2, e3) and al_num_eq(e3, e4))):
            return ["m4b_detect_cpu_features rt_cli_envp loads disagree", 0, 0, 0, 0]
        elif (not (al_num_eq((g_fma & 7), 0) and al_num_eq((g_f16 & 7), 0) and al_num_eq((g_sha & 7), 0))):
            return ["detector flag word is not 8-byte aligned", 0, 0, 0, 0]
        elif (not ((g_fma >= dv) and
            (al_wrap((g_fma + 8)) <= fb_end) and
            (g_f16 >= dv) and
            (al_wrap((g_f16 + 8)) <= fb_end) and
            (g_sha >= dv) and
            (al_wrap((g_sha + 8)) <= fb_end))):
            return ["detector flag word is not file-backed in RW data", 0, 0, 0, 0]
        elif (al_num_eq(g_fma, g_f16) or al_num_eq(g_fma, g_sha) or al_num_eq(g_f16, g_sha)):
            return ["detector flag words overlap each other", 0, 0, 0, 0]
        elif (al_truthy(xav_fp_in_flag_p(e1, g_fma)) or
            al_truthy(xav_fp_in_flag_p(e1, g_f16)) or
            al_truthy(xav_fp_in_flag_p(s1, g_fma)) or
            al_truthy(xav_fp_in_flag_p(s1, g_f16)) or
            al_truthy(xav_fp_in_flag_p(s2, g_fma)) or
            al_truthy(xav_fp_in_flag_p(s2, g_f16)) or
            al_truthy(xav_fp_in_flag_p(s3, g_fma)) or
            al_truthy(xav_fp_in_flag_p(s3, g_f16)) or
            al_truthy(xav_fp_in_flag_p(s4, g_fma)) or
            al_truthy(xav_fp_in_flag_p(s4, g_f16)) or
            (e1 < dv) or
            (e1 >= rw_end) or
            (s1 < dv) or
            (s1 >= rw_end) or
            (s2 < dv) or
            (s2 >= rw_end) or
            (s3 < dv) or
            (s3 >= rw_end) or
            (s4 < dv) or
            (s4 >= rw_end)):
            return ["detector envp or override string reference overlaps a flag or leaves RW data", 0, 0, 0, 0]
        elif (not (al_equal(xav_fp_u64(elf, al_wrap((data_off + al_wrap((g_fma - dv))))), 0) and
            al_equal(xav_fp_u64(elf, al_wrap((data_off + al_wrap((g_f16 - dv))))), 0))):
            return ["detector flag word is nonzero in initial ELF image bytes", 0, 0, 0, 0]
        else:
            se = xav_fp_check_sse42(elf, vbase, dv, fb_end, sse_it, e1, g_fma, g_f16, g_sha)
            if al_equal(se, ""):
                return ["", g_fma, g_f16, g_sha, sse_va]
            else:
                return [se, 0, 0, 0, 0]

# Locate the single canonical detector item reached by a direct `call` from `_start` (never by name string).
# local
def xav_fp_find_det_from_start(insts: list[Any], i: int, n: int, iv: list[Any], niv: int, elf: str, vbase: int) -> Any:
    if (i >= n):
        return None
    else:
        ins = al_at(insts, i)
        kd = al_at(ins, 2)
        tgt = al_at(ins, 3)
        if al_eq(kd, sym("call")):
            tit = xav_fp_find_item(iv, 0, niv, tgt)
            if ((not (tit is None)) and
                al_eq(al_at(tit, 1), sym("stub")) and
                al_num_eq(tgt, al_at(tit, 2)) and
                al_num_eq(al_wrap((al_at(tit, 3) - al_at(tit, 2))), 527) and
                al_truthy(xav_fp_match_skel(elf, al_wrap((al_at(tit, 2) - vbase)), xav_fp_det_canon_hex(), xav_fp_det_open_offs(), 0, 527))):
                return tit
            else:
                return xav_fp_find_det_from_start(insts, al_wrap((i + 1)), n, iv, niv, elf, vbase)
        else:
            return xav_fp_find_det_from_start(insts, al_wrap((i + 1)), n, iv, niv, elf, vbase)

# Validate `(data-objs ...)` bounds, disjointness, unique names (disjoint from `iset`), and map `sym -> (base . size)`.
# local
def xav_fp_parse_data_objs(objs: list[Any], dv: int, rw_end: int, prev_end: int, iset: dict[Any, Any], m: dict[Any, Any], ranges: list[Any]) -> list[Any]:
    if (objs is None):
        return ["", m, reverse(ranges)]
    else:
        o = head(objs)
        if (not (pairp(o) and
            al_num_eq(xav_list_len(o), 3) and
            stringp(nth(0, o)) and
            al_truthy(fixnump(nth(1, o))) and
            al_truthy(fixnump(nth(2, o))))):
            return ["malformed data-objs entry", m, None]
        else:
            nm = nth(0, o)
            base = nth(1, o)
            sz = nth(2, o)
            en = al_wrap((base + sz))
            if (nm in m):
                return [("duplicate data-objs entry name: " + nm), m, None]
            elif (nm in iset):
                return [("data-objs entry name collides with code item: " + nm), m, None]
            elif ((sz < 0) or (base < dv) or (en > rw_end)):
                return [("data-objs entry out of RW segment bounds: " + nm), m, None]
            elif ((sz > 0) and (base < prev_end)):
                return [("data-objs entry overlaps a preceding object: " + nm), m, None]
            else:
                return xav_fp_parse_data_objs(tail(objs), dv, rw_end, (en if (sz > 0) else prev_end), iset, map_put(m, nm, cons(base, sz)), (cons(cons(base, en), ranges) if (sz > 0) else ranges))

# Rebuild relocated runtime BSS `(sym base size)` entries from `rt-bss-lbls` (`((sym off) ...)`) and `rt-bss-base`.
# local
def xav_fp_build_rt_bss_objs(lbls: list[Any], rt_bss_base: int, rt_bss_size: int, acc: list[Any]) -> list[Any]:
    if (lbls is None):
        return reverse(acc)
    else:
        e = head(lbls)
        nxt = tail(lbls)
        off = nth(1, e)
        end = (rt_bss_size if (nxt is None) else nth(1, head(nxt)))
        return xav_fp_build_rt_bss_objs(nxt, rt_bss_base, rt_bss_size, cons([nth(0, e), al_wrap((rt_bss_base + off)), al_wrap((end - off))], acc))

# Check that list `xs` starts with exact prefix `pfx`, returning `(ok . remainder)`.
# local
def xav_fp_match_prefix(xs: list[Any], pfx: list[Any]) -> tuple[bool, list[Any]]:
    if (pfx is None):
        return cons(True, xs)
    elif (xs is None):
        return cons(None, None)
    elif al_equal(head(xs), head(pfx)):
        return xav_fp_match_prefix(tail(xs), tail(pfx))
    else:
        return cons(None, None)

# Check that middle user data-objs lie strictly in `[min-va, max-va]` and end with exact `suffix`.
# local
def xav_fp_check_mid_and_suffix(xs: list[Any], nrem: int, nsuf: int, min_va: int, max_va: int, suf: list[Any]) -> str:
    if (nrem < nsuf):
        return "data-objs missing relocated runtime BSS suffix"
    elif al_num_eq(nrem, nsuf):
        if al_equal(xs, suf):
            return ""
        else:
            return "data-objs relocated runtime BSS entries do not match rebuilt layout"
    else:
        o = head(xs)
        base = nth(1, o)
        sz = nth(2, o)
        if ((base < min_va) or (al_wrap((base + sz)) > max_va)):
            return ("data-objs user entry overlaps runtime region: " + nth(0, o))
        else:
            return xav_fp_check_mid_and_suffix(tail(xs), al_wrap((nrem - 1)), nsuf, min_va, max_va, suf)

# Verify `data-objs` against independently rebuilt runtime file-backed + relocated BSS objects and detector flags.
# local
def xav_fp_check_grounded_dobjs(dobjs: list[Any], m: dict[Any, Any], dv: int, fb_end: int, rw_end: int, rt_fb: list[Any], rtdsz: int, rt_bss_sz: int, rt_bss_lbls: list[Any], g_fma: int, g_f16: int, g_sha: int) -> str:
    pr = xav_fp_match_prefix(dobjs, rt_fb)
    rt_bss_base = al_wrap((rw_end - rt_bss_sz))
    want_suf = xav_fp_build_rt_bss_objs(rt_bss_lbls, rt_bss_base, rt_bss_sz, None)
    fma = m.get("rt_has_avx2_fma")
    f16 = m.get("rt_has_f16c")
    sha = m.get("rt_has_sha_ni")
    s41 = m.get("rt_has_sse41")
    a512 = m.get("rt_has_avx512vl_dq")
    rs = m.get("rt_static_roots_start")
    re = m.get("rt_static_roots_end")
    if (not al_truthy(head(pr))):
        return "data-objs runtime file-backed prefix does not match rebuilt runtime data layout"
    elif (rt_bss_base < fb_end):
        return "data-objs relocated runtime BSS extends into file-backed data"
    elif ((fma is None) or (not al_num_eq(head(fma), g_fma)) or (not al_num_eq(tail(fma), 8))):
        return "data-objs missing dedicated 8-byte rt_has_avx2_fma at detector address"
    elif ((f16 is None) or (not al_num_eq(head(f16), g_f16)) or (not al_num_eq(tail(f16), 8))):
        return "data-objs missing dedicated 8-byte rt_has_f16c at detector address"
    elif ((sha is None) or (not al_num_eq(head(sha), g_sha)) or (not al_num_eq(tail(sha), 8))):
        return "data-objs missing dedicated 8-byte rt_has_sha_ni at detector address"
    elif ((not (s41 is None)) and
        ((not al_num_eq(tail(s41), 8)) or
            (not al_num_eq((head(s41) & 7), 0)) or
            (head(s41) < dv) or
            (al_wrap((head(s41) + 8)) > fb_end) or
            al_num_eq(head(s41), g_fma) or
            al_num_eq(head(s41), g_f16) or
            al_num_eq(head(s41), g_sha))):
        return "data-objs invalid rt_has_sse41 guard flag entry"
    elif ((not (a512 is None)) and
        ((not al_num_eq(tail(a512), 8)) or
            (not al_num_eq((head(a512) & 7), 0)) or
            (head(a512) < dv) or
            (al_wrap((head(a512) + 8)) > fb_end) or
            al_num_eq(head(a512), g_fma) or
            al_num_eq(head(a512), g_f16) or
            al_num_eq(head(a512), g_sha) or
            ((not (s41 is None)) and al_num_eq(head(a512), head(s41))))):
        return "data-objs invalid rt_has_avx512vl_dq guard flag entry"
    elif (pairp(rs) and
        pairp(re) and
        (((g_fma >= head(rs)) and (g_fma < head(re))) or
            ((g_f16 >= head(rs)) and (g_f16 < head(re))) or
            ((not (s41 is None)) and (head(s41) >= head(rs)) and (head(s41) < head(re))) or
            ((not (a512 is None)) and (head(a512) >= head(rs)) and (head(a512) < head(re))))):
        return "guard flag lies inside GC static root range"
    else:
        return xav_fp_check_mid_and_suffix(tail(pr), xav_list_len(tail(pr)), xav_list_len(want_suf), al_wrap((dv + rtdsz)), rt_bss_base, want_suf)

# True when `va` lies inside `[base, end]` of some nonempty object in `ranges` (one-past-end permitted).
# local
def xav_fp_in_data_objs_p(ranges: list[Any], va: int) -> bool:
    if (ranges is None):
        return None
    elif ((va >= head(head(ranges))) and (va <= tail(head(ranges)))):
        return True
    else:
        return xav_fp_in_data_objs_p(tail(ranges), va)

# Scan every 8-aligned word of `[data-off, data-off + (data-filesz & ~7))`, returning `#(err scan-list)`.
# local
def xav_fp_scan_s_loop(elf: str, doff: int, dv: int, j: int, end: int, iv: list[Any], niv: int, vbase: int, text_end: int, g_fma: int, g_f16: int, g_s41: int, g_512: int, acc: list[Any]) -> list[Any]:
    if (j >= end):
        return ["", reverse(acc)]
    else:
        w = xav_fp_u64(elf, al_wrap((doff + j)))
        if (al_truthy(xav_fp_in_flag_p(w, g_fma)) or
            al_truthy(xav_fp_in_flag_p(w, g_f16)) or
            ((g_s41 > 0) and al_truthy(xav_fp_in_flag_p(w, g_s41))) or
            ((g_512 > 0) and al_truthy(xav_fp_in_flag_p(w, g_512)))):
            return [("data word at " + str(al_wrap((dv + j))) + " names a guard flag address"), None]
        elif ((w >= vbase) and (w < al_wrap((vbase + 192)))):
            return [("data word at " + str(al_wrap((dv + j))) + " points into ELF header prefix"), None]
        elif ((w >= al_wrap((vbase + 192))) and (w < al_wrap((vbase + text_end)))):
            it = xav_fp_find_item(iv, 0, niv, w)
            if (it is None):
                return [("data word at " + str(al_wrap((dv + j))) + " points into an alignment gap"), None]
            else:
                return xav_fp_scan_s_loop(elf, doff, dv, al_wrap((j + 8)), end, iv, niv, vbase, text_end, g_fma, g_f16, g_s41, g_512, cons([al_wrap((dv + j)), al_at(it, 0), w], acc))
        else:
            return xav_fp_scan_s_loop(elf, doff, dv, al_wrap((j + 8)), end, iv, niv, vbase, text_end, g_fma, g_f16, g_s41, g_512, acc)

# Build `(name va)` label pairs from all items in `iv` and all `(sym base size)` entries in `dobjs`.
# local
def xav_fp_collect_lbl_pairs(iv: list[Any], i: int, n: int, dobjs: list[Any], acc: list[Any]) -> list[Any]:
    if (i < n):
        it = al_at(iv, i)
        return xav_fp_collect_lbl_pairs(iv, al_wrap((i + 1)), n, dobjs, cons([al_at(it, 0), al_at(it, 2)], acc))
    elif pairp(dobjs):
        o = head(dobjs)
        return xav_fp_collect_lbl_pairs(iv, i, n, tail(dobjs), cons([nth(0, o), nth(1, o)], acc))
    else:
        return reverse(acc)

# Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR.
# Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
# local
def xav_fp_user_insts_safe_p(insts: list[Any]) -> bool:
    if (insts is None):
        return True
    elif (not pairp(insts)):
        return None
    else:
        ins = head(insts)
        if (not (pairp(ins) and al_truthy(fixnump(head(ins))))):
            return None
        else:
            op = head(ins)
            if ((op >= 46) and (op <= 50)):
                return None
            elif al_num_eq(op, 51):
                if (tail(ins) is None):
                    return xav_fp_user_insts_safe_p(tail(insts))
                else:
                    return None
            elif al_num_eq(op, 191):
                if ((tail(ins) is None) or
                    (pairp(tail(ins)) and
                        (tail(tail(ins)) is None) and
                        al_truthy(fixnump(nth(1, ins))) and
                        (nth(1, ins) >= 0) and
                        (nth(1, ins) <= 31))):
                    return xav_fp_user_insts_safe_p(tail(insts))
                else:
                    return None
            else:
                return xav_fp_user_insts_safe_p(tail(insts))

# Extract `(flbl insts)` pairs from `USER-MIR`, validating list shape and rejecting raw-byte/malformed alignment ops.
# local
def xav_fp_extract_ufns(umir: Any, acc: list[Any]) -> tuple[bool, list[Any]]:
    if (umir is None):
        return cons(True, reverse(acc))
    elif (not pairp(umir)):
        return cons(None, None)
    else:
        fe = head(umir)
        if (not (pairp(fe) and
            (xav_list_len(fe) >= 5) and
            stringp(nth(0, fe)) and
            pairp(nth(4, fe)) and
            al_truthy(xav_fp_user_insts_safe_p(nth(4, fe))))):
            return cons(None, None)
        else:
            return xav_fp_extract_ufns(tail(umir), cons([nth(0, fe), nth(4, fe)], acc))

# Collect `(rt-name start-va)` pairs for all `rt` items in `iv`.
# local
def xav_fp_collect_rt_items(iv: list[Any], i: int, n: int, acc: list[Any]) -> list[Any]:
    if (i >= n):
        return reverse(acc)
    else:
        it = al_at(iv, i)
        return xav_fp_collect_rt_items(iv, al_wrap((i + 1)), n, (cons([al_at(it, 0), al_at(it, 2)], acc) if al_eq(al_at(it, 1), sym("rt")) else acc))

# True when `iv` contains a `'stub` item named `nm`.
# local
def xav_fp_has_stub_p(iv: list[Any], i: int, n: int, nm: str) -> bool:
    if (i >= n):
        return None
    elif (al_eq(al_at(al_at(iv, i), 1), sym("stub")) and al_equal(al_at(al_at(iv, i), 0), nm)):
        return True
    else:
        return xav_fp_has_stub_p(iv, al_wrap((i + 1)), n, nm)

# Invoke trusted `xa-m4b-verify-grounding` via `comp` and return `(ok . result-or-err)`.
# local
# !caps: (!fs !exec)
def xav_fp_run_grounding(comp: str, td: str, bclo: Any, jsyms: Any, dv: int, vbase: int, lbls: list[Any], ufns: list[Any], rt_items: list[Any], o2_p: bool, cli_main_p: bool, init_args: list[Any]) -> tuple[bool, Any]:
    req_p = xav_path_join(td, "fpre-ground-req.aln")
    out_p = xav_path_join(td, "fpre-ground-out.sexp")
    body = (format_sexp(bclo) + "\n" + format_sexp(jsyms) + "\n" + str(dv) + "\n" + str(vbase) + "\n" + format_sexp(lbls) + "\n" + format_sexp(ufns) + "\n" + format_sexp(rt_items) + "\n" + format_sexp([o2_p, cli_main_p]) + "\n" + format_sexp(init_args) + "\n")
    write_file(req_p, body)
    ok, why = xav_run_cmd(
    [comp, "--call", "xa-m4b-verify-grounding", "--aln-file-arg", req_p, "--out", out_p],
    "verify grounding"
)
    if (not al_truthy(ok)):
        return cons(None, ("trusted grounding failed: " + why))
    else:
        forms = parse_lisp(read_file(out_p))
        if (pairp(forms) and
            (tail(forms) is None) and
            pairp(head(forms)) and
            al_num_eq(xav_list_len(head(forms)), 12)):
            return cons(True, head(forms))
        else:
            return cons(None, "malformed grounding response from compiler")

# Build `flbl -> (reenc-st reenc-len reenc-sha256)` map from grounding `reenc` list.
# local
def xav_fp_reenc_map(xs: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return m
    else:
        e = head(xs)
        return xav_fp_reenc_map(tail(xs), map_put(m, nth(0, e), tail(e)))

# Build `rt-name -> (tmpl-len tmpl-sha open-offs)` map from grounding `rt-reenc` list.
# local
def xav_fp_rt_reenc_map(xs: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return m
    else:
        e = head(xs)
        return xav_fp_rt_reenc_map(tail(xs), map_put(m, nth(0, e), tail(e)))

# Build `stub-name -> stub-va` map from grounding `stub-vas` list.
# local
def xav_fp_stub_va_map(xs: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return m
    else:
        e = head(xs)
        return xav_fp_stub_va_map(tail(xs), map_put(m, nth(0, e), nth(1, e)))

# Verify rebuilt runtime file-backed data bytes match the ELF RW data prefix byte-for-byte.
# local
def xav_fp_check_rt_fb_bytes(elf: str, data_off: int, data_filesz: int, rtdsz: int, want_sha: str) -> str:
    if ((rtdsz < 0) or (rtdsz > data_filesz)):
        return "rebuilt runtime file-backed data size exceeds ELF data filesz"
    elif (not al_equal(xav_fp_sha256_hex(al_sub(elf, data_off, al_wrap((data_off + rtdsz)))), want_sha)):
        return "ELF runtime file-backed data bytes differ from rebuilt runtime data"
    else:
        return ""

# Verify every stub item (including `xa_init_program`) matches trusted regenerated bytes byte-for-byte.
# local
def xav_fp_check_stub_items(iv: list[Any], i: int, n: int, elf: str, vbase: int, tramp_end_va: int, sv_m: dict[Any, Any], init_va: int, init_len: int, init_sha: str, seen_init: bool) -> str:
    if (i >= n):
        if al_truthy(seen_init):
            return ""
        else:
            return "missing xa_init_program stub"
    else:
        it = al_at(iv, i)
        if (not al_eq(al_at(it, 1), sym("stub"))):
            return xav_fp_check_stub_items(iv, al_wrap((i + 1)), n, elf, vbase, tramp_end_va, sv_m, init_va, init_len, init_sha, seen_init)
        else:
            nm = al_at(it, 0)
            st = al_at(it, 2)
            en = al_at(it, 3)
            if al_equal(nm, "xa_init_program"):
                r_end = al_wrap((st + init_len))
                if al_truthy(seen_init):
                    return "duplicate xa_init_program stub"
                elif (not al_num_eq(init_va, st)):
                    return "regenerated xa_init_program start VA disagrees with item start"
                elif ((init_len <= 0) or (r_end > en)):
                    return "regenerated xa_init_program exceeds item bounds"
                elif (not al_truthy(xav_fp_pad_bytes_p(elf, al_wrap((r_end - vbase)), al_wrap((en - vbase))))):
                    return "non-padding trailing bytes after regenerated xa_init_program"
                elif (not al_equal(xav_fp_sha256_hex(al_sub(elf, al_wrap((st - vbase)), al_wrap((r_end - vbase)))), init_sha)):
                    return "ELF xa_init_program bytes differ from trusted init generator"
                else:
                    return xav_fp_check_stub_items(iv, al_wrap((i + 1)), n, elf, vbase, tramp_end_va, sv_m, init_va, init_len, init_sha, True)
            elif (not (nm in sv_m)):
                return ("stub not emitted by trusted trampoline generator: " + nm)
            elif (not al_num_eq(st, sv_m.get(nm))):
                return ("stub VA disagrees with trusted trampoline generator: " + nm)
            elif (st >= tramp_end_va):
                return ("stub starts past regenerated trampoline prefix: " + nm)
            elif ((en > tramp_end_va) and
                (not al_truthy(xav_fp_pad_bytes_p(elf, al_wrap((tramp_end_va - vbase)), al_wrap((en - vbase)))))):
                return ("non-padding bytes after regenerated trampoline prefix in " + nm)
            else:
                return xav_fp_check_stub_items(iv, al_wrap((i + 1)), n, elf, vbase, tramp_end_va, sv_m, init_va, init_len, init_sha, seen_init)

# Verify the contiguous trampoline/stub prefix bytes, `xa_init_program`, and every stub item record.
# local
def xav_fp_check_stub_pin(iv: list[Any], niv: int, elf: str, vbase: int, text_end: int, stub_pin: list[Any], init_pin: list[Any]) -> str:
    tlen = nth(0, stub_pin)
    tsha = nth(1, stub_pin)
    sv_m = xav_fp_stub_va_map(nth(2, stub_pin), {})
    tend_off = al_wrap((192 + tlen))
    iva = nth(0, init_pin)
    ilen = nth(1, init_pin)
    isha = nth(2, init_pin)
    if ((tlen <= 0) or (tend_off > text_end)):
        return "regenerated trampoline prefix exceeds text segment"
    elif (not al_equal(xav_fp_sha256_hex(al_sub(elf, 192, tend_off)), tsha)):
        return "ELF trampoline/stub bytes differ from trusted trampoline generator"
    else:
        return xav_fp_check_stub_items(iv, 0, niv, elf, vbase, al_wrap((vbase + tend_off)), sv_m, iva, ilen, isha, None)

# Verify that every open event-data rel32 in an `rt` template targets user data `[udata-lo, udata-hi)` in `dranges`.
# local
def xav_fp_check_rt_opens(raw: str, st: int, opens: list[Any], udata_lo: int, udata_hi: int, dranges: list[Any], nm: str) -> str:
    if (opens is None):
        return ""
    else:
        off = head(opens)
        tva = al_wrap((al_wrap((st + al_wrap((off + 4)))) + xav_fp_i32(raw, off)))
        if ((tva >= udata_lo) and (tva < udata_hi) and al_truthy(xav_fp_in_data_objs_p(dranges, tva))):
            return xav_fp_check_rt_opens(raw, st, tail(opens), udata_lo, udata_hi, dranges, nm)
        else:
            return ("rt template open data relocation targets outside user data in " + nm + " at +" + str(off))

# Mask out 4-byte open event-data rel32 offsets in `raw` with zero bytes for SHA-256 comparison against template.
# local
def xav_fp_mask_rt_opens(raw: str, opens: list[Any], pos: int, n: int, acc: list[Any]) -> str:
    if (opens is None):
        return bytes_concat(reverse((cons(al_sub(raw, pos, n), acc) if (pos < n) else acc)))
    else:
        off = head(opens)
        acc1 = (cons(al_sub(raw, pos, off), acc) if (off > pos) else acc)
        return xav_fp_mask_rt_opens(raw, tail(opens), al_wrap((off + 4)), n, cons(bytes_u32(0), acc1))

# Verify every `rt` item's ELF bytes match its trusted x86-64 template shard regeneration (plus optional padding).
# local
def xav_fp_check_rt_reenc(iv: list[Any], i: int, n: int, elf: str, vbase: int, rt_m: dict[Any, Any], udata_lo: int, udata_hi: int, dranges: list[Any]) -> str:
    if (i >= n):
        return ""
    else:
        it = al_at(iv, i)
        if (not al_eq(al_at(it, 1), sym("rt"))):
            return xav_fp_check_rt_reenc(iv, al_wrap((i + 1)), n, elf, vbase, rt_m, udata_lo, udata_hi, dranges)
        else:
            nm = al_at(it, 0)
            st = al_at(it, 2)
            en = al_at(it, 3)
            re = rt_m.get(nm)
            if (re is None):
                return ("rt item missing from template regeneration: " + nm)
            else:
                tlen = nth(0, re)
                tsha = nth(1, re)
                opens = nth(2, re)
                r_end = al_wrap((st + tlen))
                if (r_end > en):
                    return ("regenerated rt template exceeds item bounds for " + nm)
                elif (not al_truthy(xav_fp_pad_bytes_p(elf, al_wrap((r_end - vbase)), al_wrap((en - vbase))))):
                    return ("non-padding trailing bytes after regenerated rt template in " + nm)
                else:
                    raw = al_sub(elf, al_wrap((st - vbase)), al_wrap((r_end - vbase)))
                    oerr = xav_fp_check_rt_opens(raw, st, opens, udata_lo, udata_hi, dranges, nm)
                    chk_s = (raw if (opens is None) else xav_fp_mask_rt_opens(raw, opens, 0, tlen, None))
                    if (not al_equal(oerr, "")):
                        return oerr
                    elif (not al_equal(xav_fp_sha256_hex(chk_s), tsha)):
                        return ("ELF bytes differ from trusted x86-64 template shard for " + nm)
                    else:
                        return xav_fp_check_rt_reenc(iv, al_wrap((i + 1)), n, elf, vbase, rt_m, udata_lo, udata_hi, dranges)

# Verify every `user` item's ELF bytes match trusted re-encoded `MACH-INSTS` (plus optional trailing alignment padding).
# local
def xav_fp_check_user_reenc(iv: list[Any], i: int, n: int, elf: str, vbase: int, reenc_m: dict[Any, Any]) -> str:
    if (i >= n):
        return ""
    else:
        it = al_at(iv, i)
        if (not al_eq(al_at(it, 1), sym("user"))):
            return xav_fp_check_user_reenc(iv, al_wrap((i + 1)), n, elf, vbase, reenc_m)
        else:
            nm = al_at(it, 0)
            st = al_at(it, 2)
            en = al_at(it, 3)
            re = reenc_m.get(nm)
            if (re is None):
                return ("user item missing from USER-MIR re-encoding: " + nm)
            else:
                rst = nth(0, re)
                rlen = nth(1, re)
                rsha = nth(2, re)
                if (not al_num_eq(rst, st)):
                    return ("re-encoded USER-MIR start VA disagrees with item start for " + nm)
                elif (al_wrap((st + rlen)) > en):
                    return ("re-encoded USER-MIR exceeds item bounds for " + nm)
                elif (not al_truthy(xav_fp_pad_bytes_p(elf, al_wrap((al_wrap((st + rlen)) - vbase)), al_wrap((en - vbase))))):
                    return ("non-padding trailing bytes after re-encoded USER-MIR in " + nm)
                elif (not al_equal(xav_fp_sha256_hex(al_sub(elf, al_wrap((st - vbase)), al_wrap((al_wrap((st + rlen)) - vbase)))), rsha)):
                    return ("ELF bytes differ from trusted re-encoding of USER-MIR for " + nm)
                else:
                    return xav_fp_check_user_reenc(iv, al_wrap((i + 1)), n, elf, vbase, reenc_m)

# Decode ModRM + optional SIB + displacement starting at `p` (after opcode byte).
# Returns `#(next-p mod reg rm rip-p rip-disp rbp-p rbp-disp)`.
# local
def xav_fp_dec_modrm(s: str, p: int, end: int, rex_r: int, rex_b: int) -> list[Any]:
    if (p >= end):
        return [-1, 0, 0, 0, None, 0, None, 0]
    else:
        mrm = al_at(s, p)
        mod = (mrm >> 6)
        reg = (((mrm >> 3) & 7) | al_wrap((rex_r << 3)))
        rm_lo = (mrm & 7)
        rm = (rm_lo | al_wrap((rex_b << 3)))
        p1 = al_wrap((p + 1))
        if al_num_eq(mod, 3):
            return [p1, 3, reg, rm, None, 0, None, 0]
        elif (al_num_eq(mod, 0) and al_num_eq(rm_lo, 5)):
            if (al_wrap((p1 + 4)) > end):
                return [-1, 0, 0, 0, None, 0, None, 0]
            else:
                return [al_wrap((p1 + 4)), 0, reg, rm, True, xav_fp_i32(s, p1), None, 0]
        else:
            has_sib = al_bool(al_num_eq(rm_lo, 4))
            sib = (al_at(s, p1) if (al_truthy(has_sib) and (p1 < end)) else 0)
            p2 = (al_wrap((p1 + 1)) if al_truthy(has_sib) else p1)
            base_lo = ((sib & 7) if al_truthy(has_sib) else rm_lo)
            disp_len = (1 if al_num_eq(mod, 1) else (4 if al_num_eq(mod, 2) else (4 if (al_num_eq(mod, 0) and al_truthy(has_sib) and al_num_eq(base_lo, 5)) else 0)))
            p3 = al_wrap((p2 + disp_len))
            rbp_p = (
                al_bool((not al_truthy(has_sib))) and
                (al_bool(al_num_eq(rm, 5)) and (al_bool(al_num_eq(mod, 1)) or al_bool(al_num_eq(mod, 2))))
            )
            rbp_d = (
                (xav_fp_i8(s, p2) if al_num_eq(mod, 1) else xav_fp_i32(s, p2))
                if (al_truthy(rbp_p) and (p3 <= end))
                else 0
            )
            if ((al_truthy(has_sib) and (p1 >= end)) or (p3 > end)):
                return [-1, 0, 0, 0, None, 0, None, 0]
            else:
                return [p3, mod, reg, rm, None, 0, rbp_p, rbp_d]

# True when VEX/EVEX map-2 opcode `op` is any FMA3 instruction (`96..9F`, `A6..AF`, `B6..BF`).
# local
def xav_fp_fma3_op_p(op: int) -> bool:
    return (
        (al_bool((op >= 150)) and al_bool((op <= 159))) or
        (
            (al_bool((op >= 166)) and al_bool((op <= 175))) or
            (al_bool((op >= 182)) and al_bool((op <= 191)))
        )
    )

# True when VEX/EVEX map-1 opcode `op` takes an imm8 byte.
# local
def xav_fp_vex_m1_imm8_p(op: int) -> bool:
    return (
        (al_bool((op >= 112)) and al_bool((op <= 115))) or
        (
            al_bool(al_num_eq(op, 194)) or
            (al_bool(al_num_eq(op, 196)) or (al_bool(al_num_eq(op, 197)) or al_bool(al_num_eq(op, 198))))
        )
    )

# True when VEX.256 (`L=1`) map/opcode is a 256-bit AVX/AVX2 integer instruction the x86-64 backend emits only behind
# `rt_has_avx2_fma` (vpsubq/vpand/vpmuludq/vpunpcklqdq/shifts/vpshufd/vpbroadcastq/vinserti128/vextracti128 plus
# vpaddq/vpxor/vpor/vpcmpeqb and vmovdqu loads/stores).
# local
def xav_fp_avx2_int_op_p(map_sel: int, op: int) -> bool:
    return (
        (al_bool(al_num_eq(map_sel, 2)) and al_bool(al_num_eq(op, 89))) or
        (
            (al_bool(al_num_eq(map_sel, 3)) and (al_bool(al_num_eq(op, 56)) or al_bool(al_num_eq(op, 57)))) or
            (
                al_bool(al_num_eq(map_sel, 1)) and
                (
                    al_bool(al_num_eq(op, 251)) or
                    (
                        al_bool(al_num_eq(op, 219)) or
                        (
                            al_bool(al_num_eq(op, 244)) or
                            (
                                al_bool(al_num_eq(op, 108)) or
                                (
                                    al_bool(al_num_eq(op, 115)) or
                                    (
                                        al_bool(al_num_eq(op, 112)) or
                                        (
                                            al_bool(al_num_eq(op, 212)) or
                                            (
                                                al_bool(al_num_eq(op, 239)) or
                                                (
                                                    al_bool(al_num_eq(op, 235)) or
                                                    (al_bool(al_num_eq(op, 116)) or (al_bool(al_num_eq(op, 111)) or al_bool(al_num_eq(op, 127))))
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

# Decode a 2-byte (`C5`) or 3-byte (`C4`) VEX instruction starting at `p`.
# local
def xav_fp_dec_vex(s: str, p0: int, p: int, end: int, pc: int) -> list[Any]:
    v0 = al_at(s, p)
    vex3 = al_bool(al_num_eq(v0, 196))
    hdr = (3 if al_truthy(vex3) else 2)
    if (al_wrap((p + al_wrap((hdr + 1)))) > end):
        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
    else:
        b1 = al_at(s, al_wrap((p + 1)))
        map_sel = ((b1 & 31) if al_truthy(vex3) else 1)
        rex_r = (1 if al_num_eq((b1 & 128), 0) else 0)
        rex_b = (1 if (al_truthy(vex3) and al_num_eq((b1 & 32), 0)) else 0)
        vex_l = al_bool((not al_num_eq((al_at(s, al_wrap((p + (2 if al_truthy(vex3) else 1)))) & 4), 0)))
        op = al_at(s, al_wrap((p + hdr)))
        p_mrm = al_wrap((p + al_wrap((hdr + 1))))
        if ((map_sel < 1) or (map_sel > 3)):
            return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
        elif (al_num_eq(map_sel, 1) and al_num_eq(op, 119)):
            return [al_wrap((p_mrm - p0)), sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
        else:
            mr = xav_fp_dec_modrm(s, p_mrm, end, rex_r, rex_b)
            p_imm = al_at(mr, 0)
            has_imm = (
                True
                if al_num_eq(map_sel, 3)
                else (xav_fp_vex_m1_imm8_p(op) if al_num_eq(map_sel, 1) else None)
            )
            p_end = (al_wrap((p_imm + 1)) if ((p_imm >= 0) and al_truthy(has_imm)) else p_imm)
            fpx = (sym("fma") if (al_num_eq(map_sel, 2) and al_truthy(xav_fp_fma3_op_p(op))) else (sym("avx2") if (al_truthy(vex_l) and al_truthy(xav_fp_avx2_int_op_p(map_sel, op))) else (sym("avx2") if (al_truthy(vex3) and al_num_eq(map_sel, 1) and (al_num_eq(op, 110) or al_num_eq(op, 126))) else (sym("f16c") if ((al_num_eq(map_sel, 2) and al_num_eq(op, 19)) or (al_num_eq(map_sel, 3) and al_num_eq(op, 29))) else None))))
            wr_p = (
                al_bool(al_num_eq(map_sel, 1)) and
                (
                    al_bool(al_num_eq(op, 17)) or
                    (al_bool(al_num_eq(op, 127)) or (al_bool(al_num_eq(op, 41)) or al_bool(al_num_eq(op, 214))))
                )
            )
            rip_p = al_at(mr, 4)
            rip_a = (al_wrap((al_wrap((pc + al_wrap((p_end - p0)))) + al_at(mr, 5))) if al_truthy(rip_p) else 0)
            rk = ((sym("write") if al_truthy(wr_p) else sym("read")) if al_truthy(rip_p) else None)
            if ((p_imm < 0) or (p_end > end)):
                return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
            else:
                return [al_wrap((p_end - p0)), sym("other"), 0, 0, rk, rip_a, None, fpx, [sym("kill-all")]]

# Decode a 4-byte EVEX (`62 P0 P1 P2`) instruction starting at `p`.
# local
def xav_fp_dec_evex(s: str, p0: int, p: int, end: int, pc: int) -> list[Any]:
    if (al_wrap((p + 5)) > end):
        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
    else:
        e0 = al_at(s, al_wrap((p + 1)))
        e1 = al_at(s, al_wrap((p + 2)))
        map_sel = (e0 & 7)
        rex_r = (1 if al_num_eq((e0 & 128), 0) else 0)
        rex_b = (1 if al_num_eq((e0 & 32), 0) else 0)
        op = al_at(s, al_wrap((p + 4)))
        p_mrm = al_wrap((p + 5))
        if ((not al_num_eq((e0 & 8), 0)) or (not al_num_eq((e1 & 4), 4)) or (map_sel < 1) or (map_sel > 3)):
            return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
        else:
            mr = xav_fp_dec_modrm(s, p_mrm, end, rex_r, rex_b)
            p_imm = al_at(mr, 0)
            has_imm = (
                True
                if al_num_eq(map_sel, 3)
                else (xav_fp_vex_m1_imm8_p(op) if al_num_eq(map_sel, 1) else None)
            )
            p_end = (al_wrap((p_imm + 1)) if ((p_imm >= 0) and al_truthy(has_imm)) else p_imm)
            fpx = sym("avx512")
            wr_p = (
                al_bool(al_num_eq(map_sel, 1)) and
                (
                    al_bool(al_num_eq(op, 17)) or
                    (al_bool(al_num_eq(op, 127)) or (al_bool(al_num_eq(op, 41)) or al_bool(al_num_eq(op, 214))))
                )
            )
            rip_p = al_at(mr, 4)
            rip_a = (al_wrap((al_wrap((pc + al_wrap((p_end - p0)))) + al_at(mr, 5))) if al_truthy(rip_p) else 0)
            rk = ((sym("write") if al_truthy(wr_p) else sym("read")) if al_truthy(rip_p) else None)
            if ((p_imm < 0) or (p_end > end)):
                return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
            else:
                return [al_wrap((p_end - p0)), sym("other"), 0, 0, rk, rip_a, None, fpx, [sym("kill-all")]]

# True when `0F <op>` is an allowed ModRM instruction in our fail-closed x86-64 decoder.
# local
def xav_fp_0f_modrm_ok_p(op: int) -> bool:
    return (
        (al_bool((op >= 16)) and al_bool((op <= 23))) or
        (
            al_bool(al_num_eq(op, 31)) or
            (
                (al_bool((op >= 40)) and al_bool((op <= 47))) or
                (
                    (al_bool((op >= 64)) and al_bool((op <= 118))) or
                    (
                        al_bool(al_num_eq(op, 126)) or
                        (
                            al_bool(al_num_eq(op, 127)) or
                            (
                                (al_bool((op >= 144)) and al_bool((op <= 159))) or
                                (
                                    al_bool(al_num_eq(op, 163)) or
                                    (
                                        al_bool(al_num_eq(op, 164)) or
                                        (
                                            al_bool(al_num_eq(op, 165)) or
                                            (
                                                al_bool(al_num_eq(op, 171)) or
                                                (
                                                    al_bool(al_num_eq(op, 172)) or
                                                    (
                                                        al_bool(al_num_eq(op, 173)) or
                                                        (
                                                            al_bool(al_num_eq(op, 174)) or
                                                            (
                                                                al_bool(al_num_eq(op, 175)) or
                                                                (
                                                                    al_bool(al_num_eq(op, 176)) or
                                                                    (
                                                                        al_bool(al_num_eq(op, 177)) or
                                                                        (
                                                                            al_bool(al_num_eq(op, 179)) or
                                                                            (
                                                                                al_bool(al_num_eq(op, 182)) or
                                                                                (
                                                                                    al_bool(al_num_eq(op, 183)) or
                                                                                    (
                                                                                        al_bool(al_num_eq(op, 184)) or
                                                                                        (
                                                                                            al_bool(al_num_eq(op, 186)) or
                                                                                            (
                                                                                                al_bool(al_num_eq(op, 187)) or
                                                                                                (
                                                                                                    al_bool(al_num_eq(op, 188)) or
                                                                                                    (
                                                                                                        al_bool(al_num_eq(op, 189)) or
                                                                                                        (
                                                                                                            al_bool(al_num_eq(op, 190)) or
                                                                                                            (
                                                                                                                al_bool(al_num_eq(op, 191)) or
                                                                                                                (
                                                                                                                    al_bool(al_num_eq(op, 192)) or
                                                                                                                    (
                                                                                                                        al_bool(al_num_eq(op, 193)) or
                                                                                                                        (
                                                                                                                            al_bool(al_num_eq(op, 194)) or
                                                                                                                            (
                                                                                                                                al_bool(al_num_eq(op, 196)) or
                                                                                                                                (
                                                                                                                                    al_bool(al_num_eq(op, 197)) or
                                                                                                                                    (al_bool(al_num_eq(op, 198)) or (al_bool((op >= 208)) and al_bool((op <= 255))))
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

# Decode a 2-byte `0F <op2>` instruction starting at `p2` (byte after `0F`), fail-closed on unknown opcodes.
# local
def xav_fp_dec_0f(s: str, p0: int, p2: int, end: int, pc: int, rex_r: int, rex_b: int) -> list[Any]:
    if (p2 >= end):
        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
    else:
        op = al_at(s, p2)
        p3 = al_wrap((p2 + 1))
        if ((op >= 128) and (op <= 143)):
            if (al_wrap((p3 + 4)) > end):
                return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
            else:
                ln = al_wrap((al_wrap((p3 + 4)) - p0))
                return [
                    ln,
                    sym("jcc"),
                    al_wrap((al_wrap((pc + ln)) + xav_fp_i32(s, p3))),
                    (op & 15),
                    None,
                    0,
                    None,
                    None,
                    [sym("nop")]
                ]
        elif (al_num_eq(op, 11) or al_num_eq(op, 5) or al_num_eq(op, 162) or al_num_eq(op, 49)):
            return [
                al_wrap((p3 - p0)),
                (sym("trap") if al_num_eq(op, 11) else sym("other")),
                0,
                0,
                None,
                0,
                None,
                None,
                ([sym("nop")] if al_num_eq(op, 11) else [sym("kill-all")])
            ]
        elif (al_num_eq(op, 1) and (p3 < end) and al_num_eq(al_at(s, p3), 208)):
            return [al_wrap((al_wrap((p3 + 1)) - p0)), sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
        elif ((op >= 200) and (op <= 207)):
            return [
                al_wrap((p3 - p0)),
                sym("other"),
                0,
                0,
                None,
                0,
                None,
                None,
                [sym("kill-r"), (al_wrap((op - 200)) | al_wrap((rex_b << 3))), True]
            ]
        elif (al_num_eq(op, 56) or al_num_eq(op, 58)):
            if (p3 >= end):
                return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
            else:
                op3 = al_at(s, p3)
                mr = xav_fp_dec_modrm(s, al_wrap((p3 + 1)), end, rex_r, rex_b)
                pe = (al_wrap((al_at(mr, 0) + 1)) if al_num_eq(op, 58) else al_at(mr, 0))
                fpx = (sym("sse41") if (al_num_eq(op, 58) and al_num_eq(op3, 11)) else None)
                if ((al_at(mr, 0) < 0) or (pe > end)):
                    return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                else:
                    return [
                        al_wrap((pe - p0)),
                        sym("other"),
                        0,
                        0,
                        (sym("read") if al_truthy(al_at(mr, 4)) else None),
                        (al_wrap((al_wrap((pc + al_wrap((pe - p0)))) + al_at(mr, 5))) if al_truthy(al_at(mr, 4)) else 0),
                        None,
                        fpx,
                        [sym("kill-all")]
                    ]
        elif (not al_truthy(xav_fp_0f_modrm_ok_p(op))):
            return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
        else:
            mr = xav_fp_dec_modrm(s, p3, end, rex_r, rex_b)
            p_imm = al_at(mr, 0)
            has_i8 = (
                al_bool(al_num_eq(op, 112)) or
                (
                    al_bool(al_num_eq(op, 113)) or
                    (
                        al_bool(al_num_eq(op, 114)) or
                        (
                            al_bool(al_num_eq(op, 115)) or
                            (
                                al_bool(al_num_eq(op, 164)) or
                                (
                                    al_bool(al_num_eq(op, 172)) or
                                    (
                                        al_bool(al_num_eq(op, 186)) or
                                        (
                                            al_bool(al_num_eq(op, 194)) or
                                            (al_bool(al_num_eq(op, 196)) or (al_bool(al_num_eq(op, 197)) or al_bool(al_num_eq(op, 198))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            pe = (al_wrap((p_imm + 1)) if ((p_imm >= 0) and al_truthy(has_i8)) else p_imm)
            wr_p = (
                al_bool(al_num_eq(op, 17)) or
                (
                    al_bool(al_num_eq(op, 41)) or
                    (
                        al_bool(al_num_eq(op, 127)) or
                        (
                            al_bool(al_num_eq(op, 176)) or
                            (
                                al_bool(al_num_eq(op, 177)) or
                                (
                                    al_bool(al_num_eq(op, 192)) or
                                    (
                                        al_bool(al_num_eq(op, 193)) or
                                        (al_bool(al_num_eq(op, 214)) or (al_bool((op >= 144)) and al_bool((op <= 159))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            rip_p = al_at(mr, 4)
            rip_a = (al_wrap((al_wrap((pc + al_wrap((pe - p0)))) + al_at(mr, 5))) if al_truthy(rip_p) else 0)
            rop = ([sym("nop")] if (al_num_eq(op, 31) or
                al_num_eq(op, 16) or
                al_num_eq(op, 40) or
                ((op >= 81) and (op <= 95)) or
                al_num_eq(op, 110) or
                al_num_eq(op, 111)) else ([sym("kill-r"), al_at(mr, 2), True] if (al_num_eq(op, 182) or
                al_num_eq(op, 183) or
                al_num_eq(op, 190) or
                al_num_eq(op, 191) or
                ((op >= 64) and (op <= 79))) else ([sym("kill-r"), al_at(mr, 2), None] if (al_num_eq(op, 175) or al_num_eq(op, 184) or al_num_eq(op, 188) or al_num_eq(op, 189)) else ([sym("kill-flags")] if (al_num_eq(op, 46) or al_num_eq(op, 47)) else [sym("kill-all")]))))
            if ((p_imm < 0) or (pe > end)):
                return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
            else:
                return [
                    al_wrap((pe - p0)),
                    (sym("nop") if al_num_eq(op, 31) else sym("other")),
                    0,
                    0,
                    ((sym("write") if al_truthy(wr_p) else sym("read")) if al_truthy(rip_p) else None),
                    rip_a,
                    None,
                    None,
                    rop
                ]

# True when 1-byte `op` is an ALU `r/m, r` opcode (`00,01,08,09,10,11,18,19,20,21,28,29,30,31,38,39`).
# local
def xav_fp_alu_mr_p(op: int) -> bool:
    return (al_bool((op <= 57)) and al_bool(((op & 7) <= 1)))

# True when 1-byte `op` is an ALU `r, r/m` opcode (`02,03,0A,0B,12,13,1A,1B,22,23,2A,2B,32,33,3A,3B`).
# local
def xav_fp_alu_rm_p(op: int) -> bool:
    return (
        (lambda lo: (al_bool(al_num_eq(lo, 2)) or al_bool(al_num_eq(lo, 3))))((op & 7))
        if (op <= 59)
        else None
    )

# True when 1-byte `op` (with ModRM `reg-lo`) is an allowed 1-byte ModRM opcode in our fail-closed decoder.
# local
def xav_fp_1b_modrm_ok_p(op: int, reg_lo: int) -> bool:
    return al_or(
        xav_fp_alu_mr_p(op),
        lambda: al_or(
            xav_fp_alu_rm_p(op),
            lambda: (
                al_bool(al_num_eq(op, 99)) or
                (
                    al_bool(al_num_eq(op, 105)) or
                    (
                        al_bool(al_num_eq(op, 107)) or
                        (
                            al_bool(al_num_eq(op, 128)) or
                            (
                                al_bool(al_num_eq(op, 129)) or
                                (
                                    al_bool(al_num_eq(op, 131)) or
                                    (
                                        al_bool(al_num_eq(op, 132)) or
                                        (
                                            al_bool(al_num_eq(op, 133)) or
                                            (
                                                al_bool(al_num_eq(op, 134)) or
                                                (
                                                    al_bool(al_num_eq(op, 135)) or
                                                    (
                                                        al_bool(al_num_eq(op, 136)) or
                                                        (
                                                            al_bool(al_num_eq(op, 137)) or
                                                            (
                                                                al_bool(al_num_eq(op, 138)) or
                                                                (
                                                                    al_bool(al_num_eq(op, 139)) or
                                                                    (
                                                                        al_bool(al_num_eq(op, 141)) or
                                                                        (
                                                                            (al_bool(al_num_eq(op, 143)) and al_bool(al_num_eq(reg_lo, 0))) or
                                                                            (
                                                                                al_bool(al_num_eq(op, 192)) or
                                                                                (
                                                                                    al_bool(al_num_eq(op, 193)) or
                                                                                    (
                                                                                        ((al_bool(al_num_eq(op, 198)) or al_bool(al_num_eq(op, 199))) and al_bool(al_num_eq(reg_lo, 0))) or
                                                                                        (
                                                                                            al_bool(al_num_eq(op, 208)) or
                                                                                            (
                                                                                                al_bool(al_num_eq(op, 209)) or
                                                                                                (
                                                                                                    al_bool(al_num_eq(op, 210)) or
                                                                                                    (
                                                                                                        al_bool(al_num_eq(op, 211)) or
                                                                                                        (
                                                                                                            al_bool(al_num_eq(op, 246)) or
                                                                                                            (
                                                                                                                al_bool(al_num_eq(op, 247)) or
                                                                                                                (
                                                                                                                    (al_bool(al_num_eq(op, 254)) and al_bool((reg_lo <= 1))) or
                                                                                                                    (
                                                                                                                        al_bool(al_num_eq(op, 255)) and
                                                                                                                        (al_bool((reg_lo <= 2)) or (al_bool(al_num_eq(reg_lo, 4)) or al_bool(al_num_eq(reg_lo, 6))))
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

# True when 1-byte `op` operates on 8-bit register/memory operands (legacy high-byte AH/CH/DH/BH risk).
# local
def xav_fp_8bit_op_p(op: int) -> bool:
    return (
        True
        if al_num_eq(op, 128)
        else (
            True
            if al_num_eq(op, 134)
            else (
                True
                if al_num_eq(op, 136)
                else (
                    True
                    if al_num_eq(op, 138)
                    else (
                        True
                        if al_num_eq(op, 192)
                        else (
                            True
                            if al_num_eq(op, 198)
                            else (
                                True
                                if al_num_eq(op, 208)
                                else (
                                    True
                                    if al_num_eq(op, 210)
                                    else (
                                        True
                                        if al_num_eq(op, 246)
                                        else (
                                            True
                                            if al_num_eq(op, 254)
                                            else (
                                                al_bool(al_num_eq((op & 1), 0))
                                                if al_truthy(al_or(xav_fp_alu_mr_p(op), lambda: xav_fp_alu_rm_p(op)))
                                                else None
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

# Compute strict-allowlist `reg-op` for a validated 1-byte ModRM instruction (conservative on 8-bit reg writes & FS/GS).
# local
def xav_fp_1b_rop(op: int, mod: int, reg: int, rm: int, reg_lo: int, rex_w: int, p66: bool, pseg: bool, rip_p: bool, rk: Any, rip_a: int, rbp_p: bool, rbp_d: int, wr_p: bool, iv: int) -> list[Any]:
    is8 = xav_fp_8bit_op_p(op)
    w_sz = (1 if al_truthy(is8) else (8 if al_num_eq(rex_w, 1) else (2 if al_truthy(p66) else 4)))
    cmp_p = (
        al_bool(al_num_eq(op, 56)) or
        (
            al_bool(al_num_eq(op, 57)) or
            (
                al_bool(al_num_eq(op, 58)) or
                (
                    al_bool(al_num_eq(op, 59)) or
                    (
                        al_bool(al_num_eq(op, 132)) or
                        (
                            al_bool(al_num_eq(op, 133)) or
                            (
                                (
                                    (al_bool(al_num_eq(op, 128)) or (al_bool(al_num_eq(op, 129)) or al_bool(al_num_eq(op, 131)))) and
                                    al_bool(al_num_eq(reg_lo, 7))
                                ) or
                                ((al_bool(al_num_eq(op, 246)) or al_bool(al_num_eq(op, 247))) and al_bool((reg_lo <= 1)))
                            )
                        )
                    )
                )
            )
        )
    )
    if (al_num_eq(op, 255) and al_num_eq(reg_lo, 2)):
        return [sym("kill-all")]
    elif (al_num_eq(op, 255) and al_num_eq(reg_lo, 4)):
        return [sym("nop")]
    elif (al_num_eq(op, 134) or al_num_eq(op, 135)):
        return [sym("xchg")]
    elif ((al_num_eq(op, 246) or al_num_eq(op, 247)) and (reg_lo >= 4)):
        return [sym("kill-all")]
    elif al_truthy(pseg):
        if al_truthy(rip_p):
            return [sym("kill-all")]
        elif al_truthy(wr_p):
            return [sym("kill-all")]
        elif ((not al_truthy(is8)) and (al_num_eq(op, 139) or al_num_eq(op, 141) or al_num_eq(op, 99))):
            return [sym("kill-r"), reg, True]
        else:
            return [sym("kill-all")]
    elif (al_truthy(rip_p) and al_eq(rk, sym("load"))):
        return [sym("load-flag"), reg, rip_a]
    elif (al_truthy(rip_p) and al_eq(rk, sym("cmp0"))):
        return [sym("cmp-m0"), rip_a]
    elif (al_truthy(rip_p) and al_num_eq(op, 141)):
        return [sym("lea-rip"), reg]
    elif (al_num_eq(op, 141) and (not al_num_eq(mod, 3))):
        return [sym("lea-reg"), reg, rm]
    elif (al_num_eq(op, 137) and al_num_eq(rex_w, 1) and al_num_eq(mod, 3)):
        return [sym("mov-rr"), rm, reg]
    elif (al_num_eq(op, 139) and al_num_eq(rex_w, 1) and al_num_eq(mod, 3)):
        return [sym("mov-rr"), reg, rm]
    elif (al_num_eq(op, 137) and al_num_eq(rex_w, 1) and al_truthy(rbp_p)):
        return [sym("spill"), rbp_d, reg]
    elif (al_num_eq(op, 139) and al_num_eq(rex_w, 1) and al_truthy(rbp_p)):
        return [sym("reload"), reg, rbp_d]
    elif (al_num_eq(op, 137) and (not al_num_eq(mod, 3)) and al_num_eq(rm, 4)):
        return [sym("stk-store"), reg]
    elif (al_num_eq(op, 133) and al_num_eq(rex_w, 1) and al_num_eq(mod, 3) and al_num_eq(reg, rm)):
        return [sym("test-r"), reg]
    elif ((al_num_eq(op, 131) or al_num_eq(op, 129)) and
        al_num_eq(rex_w, 1) and
        al_num_eq(mod, 3) and
        al_num_eq(reg_lo, 7) and
        al_num_eq(iv, 0)):
        return [sym("cmp-r0"), rm]
    elif al_truthy(cmp_p):
        return [sym("kill-flags")]
    elif (al_truthy(is8) and (al_num_eq(mod, 3) or al_truthy(xav_fp_alu_rm_p(op)) or al_num_eq(op, 138))):
        return [sym("kill-all")]
    elif (al_num_eq(op, 139) or al_num_eq(op, 141) or al_num_eq(op, 99)):
        return [sym("kill-r"), reg, True]
    elif (al_truthy(xav_fp_alu_rm_p(op)) or al_num_eq(op, 105) or al_num_eq(op, 107)):
        return [sym("kill-r"), reg, None]
    elif (al_num_eq(mod, 3) and (al_num_eq(op, 137) or al_num_eq(op, 199) or al_num_eq(op, 143))):
        return [sym("kill-r"), rm, True]
    elif (al_num_eq(mod, 3) and (not al_num_eq(op, 255))):
        return [sym("kill-r"), rm, None]
    elif (al_num_eq(mod, 3) and al_num_eq(op, 255) and (reg_lo <= 1)):
        return [sym("kill-r"), rm, None]
    elif (al_num_eq(op, 255) and al_num_eq(reg_lo, 6)):
        return [sym("kill-mem"), True]
    elif (al_truthy(wr_p) and al_truthy(rbp_p)):
        return [
            sym("kill-slot"),
            rbp_d,
            w_sz,
            (
                al_bool(al_num_eq(op, 136)) or
                (al_bool(al_num_eq(op, 137)) or (al_bool(al_num_eq(op, 198)) or al_bool(al_num_eq(op, 199))))
            )
        ]
    elif al_truthy(wr_p):
        return [
            sym("kill-mem"),
            (
                al_bool(al_num_eq(op, 136)) or
                (al_bool(al_num_eq(op, 137)) or (al_bool(al_num_eq(op, 198)) or al_bool(al_num_eq(op, 199))))
            )
        ]
    else:
        return [sym("kill-all")]

# Decode a 1-byte x86-64 opcode with ModRM (strict allowlist; fails closed on unknown opcodes).
# local
def xav_fp_dec_1b_modrm(s: str, p0: int, op: int, p: int, end: int, pc: int, rex_w: int, rex_r: int, rex_b: int, p66: bool, plock: bool, pseg: bool) -> list[Any]:
    mr = xav_fp_dec_modrm(s, p, end, rex_r, rex_b)
    p_imm = al_at(mr, 0)
    mod = al_at(mr, 1)
    reg = al_at(mr, 2)
    rm = al_at(mr, 3)
    rip_p = al_at(mr, 4)
    rbp_p = al_at(mr, 6)
    rbp_d = al_at(mr, 7)
    reg_lo = (reg & 7)
    if ((p_imm < 0) or (not al_truthy(xav_fp_1b_modrm_ok_p(op, reg_lo)))):
        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
    else:
        imm_sz = (1 if (al_num_eq(op, 128) or
            al_num_eq(op, 131) or
            al_num_eq(op, 192) or
            al_num_eq(op, 193) or
            al_num_eq(op, 198) or
            al_num_eq(op, 107)) else (1 if (al_num_eq(op, 246) and (reg_lo <= 1)) else ((2 if (al_truthy(p66) and al_num_eq(rex_w, 0)) else 4) if (al_num_eq(op, 129) or
            al_num_eq(op, 199) or
            al_num_eq(op, 105) or
            (al_num_eq(op, 247) and (reg_lo <= 1))) else 0)))
        pe = al_wrap((p_imm + imm_sz))
        if (pe > end):
            return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
        else:
            ln = al_wrap((pe - p0))
            iv = (0 if al_num_eq(imm_sz, 0) else ((
                al_at(s, p_imm)
                if (al_num_eq(op, 192) or al_num_eq(op, 193) or al_num_eq(op, 246))
                else xav_fp_i8(s, p_imm)
            ) if al_num_eq(imm_sz, 1) else ((al_at(s, p_imm) | al_wrap((al_at(s, al_wrap((p_imm + 1))) << 8))) if al_num_eq(imm_sz, 2) else xav_fp_i32(s, p_imm))))
            imms = ([iv] if (imm_sz > 0) else None)
            rip_a = (al_wrap((al_wrap((pc + ln)) + al_at(mr, 5))) if al_truthy(rip_p) else 0)
            wr_p = (
                plock
                if al_truthy(plock)
                else (
                    True
                    if al_num_eq(op, 136)
                    else (
                        True
                        if al_num_eq(op, 137)
                        else (
                            True
                            if al_num_eq(op, 198)
                            else (
                                True
                                if al_num_eq(op, 199)
                                else (
                                    True
                                    if al_num_eq(op, 134)
                                    else (
                                        True
                                        if al_num_eq(op, 135)
                                        else al_or(
                                            (
                                                (al_bool((not al_num_eq(op, 56))) and al_bool((not al_num_eq(op, 57))))
                                                if al_truthy(xav_fp_alu_mr_p(op))
                                                else None
                                            ),
                                            lambda: (
                                                al_bool(al_num_eq(op, 192)) or
                                                (
                                                    al_bool(al_num_eq(op, 193)) or
                                                    (
                                                        al_bool(al_num_eq(op, 208)) or
                                                        (
                                                            al_bool(al_num_eq(op, 209)) or
                                                            (
                                                                al_bool(al_num_eq(op, 210)) or
                                                                (
                                                                    al_bool(al_num_eq(op, 211)) or
                                                                    (
                                                                        (
                                                                            (al_bool(al_num_eq(op, 128)) or (al_bool(al_num_eq(op, 129)) or al_bool(al_num_eq(op, 131)))) and
                                                                            al_bool((not al_num_eq(reg_lo, 7)))
                                                                        ) or
                                                                        (
                                                                            (
                                                                                (al_bool(al_num_eq(op, 246)) or al_bool(al_num_eq(op, 247))) and
                                                                                (al_bool((reg_lo >= 2)) and al_bool((reg_lo <= 3)))
                                                                            ) or
                                                                            (al_bool(al_num_eq(op, 254)) or (al_bool(al_num_eq(op, 255)) and al_bool((reg_lo <= 1))))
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
            rk = (None if (not al_truthy(rip_p)) else ((sym("write") if al_truthy(wr_p) else sym("read")) if al_truthy(pseg) else (sym("lea") if al_num_eq(op, 141) else (sym("write") if al_truthy(wr_p) else (sym("load") if (al_num_eq(op, 139) and al_num_eq(rex_w, 1)) else (sym("cmp0") if ((al_num_eq(op, 131) or al_num_eq(op, 129)) and
                al_num_eq(rex_w, 1) and
                al_num_eq(reg_lo, 7) and
                al_num_eq(iv, 0)) else (sym("test") if (al_num_eq(op, 133) or (al_num_eq(op, 247) and (reg_lo <= 1))) else sym("read"))))))))
            kind = (sym("icall") if (al_num_eq(op, 255) and al_num_eq(reg_lo, 2)) else (sym("ijmp") if (al_num_eq(op, 255) and al_num_eq(reg_lo, 4)) else sym("other")))
            rop = xav_fp_1b_rop(op, mod, reg, rm, reg_lo, rex_w, p66, pseg, rip_p, rk, rip_a, rbp_p, rbp_d, wr_p, iv)
            return [ln, kind, 0, 0, rk, rip_a, imms, None, rop]

# Consume legacy prefixes and optional REX byte, then dispatch to VEX / EVEX / 0F / 1-byte decoder (fail-closed).
# local
def xav_fp_dec_pfx(s: str, p0: int, p: int, end: int, pc: int, p66: bool, pf2: bool, pf3: bool, plock: bool, pseg: bool) -> list[Any]:
    if ((p >= end) or (al_wrap((p - p0)) > 4)):
        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
    else:
        b = al_at(s, p)
        if al_num_eq(b, 102):
            return xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, True, pf2, pf3, plock, pseg)
        elif al_num_eq(b, 242):
            return xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, p66, True, pf3, plock, pseg)
        elif al_num_eq(b, 243):
            return xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, p66, pf2, True, plock, pseg)
        elif al_num_eq(b, 240):
            return xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, p66, pf2, pf3, True, pseg)
        elif (al_num_eq(b, 101) or
            al_num_eq(b, 100) or
            al_num_eq(b, 46) or
            al_num_eq(b, 38) or
            al_num_eq(b, 54) or
            al_num_eq(b, 62)):
            return xav_fp_dec_pfx(s, p0, al_wrap((p + 1)), end, pc, p66, pf2, pf3, plock, True)
        elif (al_num_eq(b, 196) or al_num_eq(b, 197)):
            return xav_fp_dec_vex(s, p0, p, end, pc)
        elif al_num_eq(b, 98):
            return xav_fp_dec_evex(s, p0, p, end, pc)
        else:
            has_rex = (al_bool((b >= 64)) and al_bool((b <= 79)))
            rex_w = (((b >> 3) & 1) if al_truthy(has_rex) else 0)
            rex_r = (((b >> 2) & 1) if al_truthy(has_rex) else 0)
            rex_b = ((b & 1) if al_truthy(has_rex) else 0)
            p1 = (al_wrap((p + 1)) if al_truthy(has_rex) else p)
            if (p1 >= end):
                return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
            else:
                op = al_at(s, p1)
                p2 = al_wrap((p1 + 1))
                if al_num_eq(op, 15):
                    return xav_fp_dec_0f(s, p0, p2, end, pc, rex_r, rex_b)
                elif al_num_eq(op, 232):
                    if (al_wrap((p2 + 4)) > end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        ln = al_wrap((al_wrap((p2 + 4)) - p0))
                        tgt = al_wrap((al_wrap((pc + ln)) + xav_fp_i32(s, p2)))
                        return [ln, sym("call"), tgt, 0, None, 0, None, None, [sym("direct-call"), tgt]]
                elif al_num_eq(op, 233):
                    if (al_wrap((p2 + 4)) > end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        ln = al_wrap((al_wrap((p2 + 4)) - p0))
                        return [
                            ln,
                            sym("jmp"),
                            al_wrap((al_wrap((pc + ln)) + xav_fp_i32(s, p2))),
                            0,
                            None,
                            0,
                            None,
                            None,
                            [sym("nop")]
                        ]
                elif al_num_eq(op, 235):
                    if (p2 >= end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        ln = al_wrap((al_wrap((p2 + 1)) - p0))
                        return [
                            ln,
                            sym("jmp"),
                            al_wrap((al_wrap((pc + ln)) + xav_fp_i8(s, p2))),
                            0,
                            None,
                            0,
                            None,
                            None,
                            [sym("nop")]
                        ]
                elif ((op >= 112) and (op <= 127)):
                    if (p2 >= end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        ln = al_wrap((al_wrap((p2 + 1)) - p0))
                        return [
                            ln,
                            sym("jcc"),
                            al_wrap((al_wrap((pc + ln)) + xav_fp_i8(s, p2))),
                            (op & 15),
                            None,
                            0,
                            None,
                            None,
                            [sym("nop")]
                        ]
                elif al_num_eq(op, 195):
                    return [al_wrap((p2 - p0)), sym("ret"), 0, 0, None, 0, None, None, [sym("nop")]]
                elif al_num_eq(op, 204):
                    return [al_wrap((p2 - p0)), sym("trap"), 0, 0, None, 0, None, None, [sym("nop")]]
                elif al_num_eq(op, 144):
                    return [al_wrap((p2 - p0)), sym("nop"), 0, 0, None, 0, None, None, [sym("nop")]]
                elif (al_num_eq(op, 153) or
                    al_num_eq(op, 152) or
                    al_num_eq(op, 156) or
                    al_num_eq(op, 157) or
                    al_num_eq(op, 201) or
                    al_num_eq(op, 248) or
                    al_num_eq(op, 249) or
                    al_num_eq(op, 252) or
                    al_num_eq(op, 253) or
                    ((op >= 164) and (op <= 167)) or
                    ((op >= 170) and (op <= 175))):
                    return [al_wrap((p2 - p0)), sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                elif ((op >= 80) and (op <= 95)):
                    return [
                        al_wrap((p2 - p0)),
                        sym("other"),
                        0,
                        0,
                        None,
                        0,
                        None,
                        None,
                        (
                            [sym("pop-r"), (al_wrap((op - 88)) | al_wrap((rex_b << 3)))]
                            if (op >= 88)
                            else [sym("push-r"), (al_wrap((op - 80)) | al_wrap((rex_b << 3)))]
                        )
                    ]
                elif al_num_eq(op, 106):
                    if (p2 >= end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        return [
                            al_wrap((al_wrap((p2 + 1)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            [xav_fp_i8(s, p2)],
                            None,
                            [sym("push-imm")]
                        ]
                elif al_num_eq(op, 104):
                    if (al_wrap((p2 + 4)) > end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        return [
                            al_wrap((al_wrap((p2 + 4)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            [xav_fp_i32(s, p2)],
                            None,
                            [sym("push-imm")]
                        ]
                elif ((op >= 184) and (op <= 191)):
                    isz = (8 if al_num_eq(rex_w, 1) else 4)
                    r = (al_wrap((op - 184)) | al_wrap((rex_b << 3)))
                    if (al_wrap((p2 + isz)) > end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        iv = (xav_fp_u64(s, p2) if al_num_eq(isz, 8) else xav_fp_u32(s, p2))
                        return [
                            al_wrap((al_wrap((p2 + isz)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            [iv],
                            None,
                            [sym("kill-r"), r, True]
                        ]
                elif ((op >= 176) and (op <= 183)):
                    if (p2 >= end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        return [
                            al_wrap((al_wrap((p2 + 1)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            [al_at(s, p2)],
                            None,
                            [sym("kill-all")]
                        ]
                elif (al_num_eq(op, 5) or
                    al_num_eq(op, 13) or
                    al_num_eq(op, 21) or
                    al_num_eq(op, 29) or
                    al_num_eq(op, 37) or
                    al_num_eq(op, 45) or
                    al_num_eq(op, 53) or
                    al_num_eq(op, 61) or
                    al_num_eq(op, 169)):
                    if (al_wrap((p2 + 4)) > end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        return [
                            al_wrap((al_wrap((p2 + 4)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            [xav_fp_i32(s, p2)],
                            None,
                            ([sym("kill-flags")] if (al_num_eq(op, 61) or al_num_eq(op, 169)) else [sym("kill-r"), 0, None])
                        ]
                elif (al_num_eq(op, 4) or
                    al_num_eq(op, 12) or
                    al_num_eq(op, 20) or
                    al_num_eq(op, 28) or
                    al_num_eq(op, 36) or
                    al_num_eq(op, 44) or
                    al_num_eq(op, 52) or
                    al_num_eq(op, 60) or
                    al_num_eq(op, 168)):
                    if (p2 >= end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        return [
                            al_wrap((al_wrap((p2 + 1)) - p0)),
                            sym("other"),
                            0,
                            0,
                            None,
                            0,
                            [al_at(s, p2)],
                            None,
                            ([sym("kill-flags")] if (al_num_eq(op, 60) or al_num_eq(op, 168)) else [sym("kill-all")])
                        ]
                elif al_num_eq(op, 194):
                    if (al_wrap((p2 + 2)) > end):
                        return [-1, sym("other"), 0, 0, None, 0, None, None, [sym("kill-all")]]
                    else:
                        return [al_wrap((al_wrap((p2 + 2)) - p0)), sym("ret"), 0, 0, None, 0, None, None, [sym("nop")]]
                else:
                    return xav_fp_dec_1b_modrm(s, p0, op, p2, end, pc, rex_w, rex_r, rex_b, p66, plock, pseg)

# Decode one x86-64 instruction at file offset `p` (virtual address `pc`), returning the 9-element tuple.
def xav_fp_decode_one(s: str, p: int, end: int, pc: int) -> list[Any]:
    return xav_fp_dec_pfx(s, p, p, end, pc, None, None, None, None, None)

# Convert a list to a vector in O(N) via in-place `!vec` updates.
# local
# !unique: v: (!vec any)
def xav_fp_l2v_loop(xs: list[Any], v: list[Any], i: int) -> list[Any]:
    if (xs is None):
        return v
    else:
        return xav_fp_l2v_loop(tail(xs), map_put(v, i, head(xs)), al_wrap((i + 1)))

# Allocate and fill a vector from list `xs` in O(N).
# local
def xav_fp_list_to_vec(xs: list[Any]) -> list[Any]:
    return xav_fp_l2v_loop(xs, ([None] * xav_list_len(xs)), 0)

# Decode all instructions of item `[start-va, end-va)` from `elf`, returning `#(err insts-vec off-to-idx)`.
# local
def xav_fp_decode_item_loop(elf: str, p: int, end: int, vbase: int, idx: int, o2i: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (p >= end):
        return ["", xav_fp_list_to_vec(reverse(acc)), o2i]
    else:
        pc = al_wrap((vbase + p))
        d = xav_fp_decode_one(elf, p, end, pc)
        ln = al_at(d, 0)
        if ((ln <= 0) or (al_wrap((p + ln)) > end)):
            return [("failed to decode x86-64 instruction at VA " + str(pc)), [], o2i]
        else:
            return xav_fp_decode_item_loop(elf, al_wrap((p + ln)), end, vbase, al_wrap((idx + 1)), map_put(o2i, pc, idx), cons(
                [
                    pc,
                    ln,
                    al_at(d, 1),
                    al_at(d, 2),
                    al_at(d, 3),
                    al_at(d, 4),
                    al_at(d, 5),
                    al_at(d, 6),
                    al_at(d, 7),
                    al_at(d, 8)
                ],
                acc
            ))

# Trusted stub names allowed in `(stub NAME tramp ...)` records (all compiler trampolines + HW crypto/PQC/ECC/FFI leaves).
# local
def xav_fp_known_stub_p(nm: str) -> bool:
    return (
        al_equal(nm, "_start") or
        (
            al_equal(nm, "m4b_detect_cpu_features") or
            (
                al_equal(nm, "m4b_detect_sse42") or
                (
                    al_equal(nm, "m4b_detect_sse41") or
                    (
                        al_equal(nm, "m4b_detect_avx512vl_dq") or
                        (
                            al_equal(nm, "m4b_cstr_eq") or
                            (
                                al_equal(nm, "m4b_cstr_len") or
                                (
                                    al_equal(nm, "m4b_write_u64") or
                                    (
                                        al_equal(nm, "m4b_print_gc_stats") or
                                        (
                                            al_equal(nm, "m4b_parse_cli_dashdash") or
                                            (
                                                al_equal(nm, "m4b_run_cli_call") or
                                                (
                                                    al_equal(nm, "rt_gc_entry") or
                                                    (
                                                        al_equal(nm, "rt_call_clo") or
                                                        (
                                                            al_equal(nm, "rt_tail_guard") or
                                                            (
                                                                al_equal(nm, "rt_tail_guard_ret") or
                                                                (
                                                                    al_equal(nm, "rt_tail_guard_chk") or
                                                                    (
                                                                        al_equal(nm, "rt_x64_wr_slow") or
                                                                        (
                                                                            al_equal(nm, "rt_call_clo_vec") or
                                                                            (
                                                                                al_equal(nm, "rt_catch_barrier") or
                                                                                (
                                                                                    al_equal(nm, "rt_bad_ret") or
                                                                                    (
                                                                                        al_equal(nm, "rt_unwind_return") or
                                                                                        (
                                                                                            al_equal(nm, "rt_b_xa_try") or
                                                                                            (
                                                                                                al_equal(nm, "rt_try_catch") or
                                                                                                (
                                                                                                    al_equal(nm, "rt_m4b_ur_arena_r15") or
                                                                                                    (
                                                                                                        al_equal(nm, "rt_clone_thread") or
                                                                                                        (
                                                                                                            al_equal(nm, "rt_sb_longjmp") or
                                                                                                            (
                                                                                                                al_equal(nm, "rt_jit_invoke_tramp") or
                                                                                                                (
                                                                                                                    al_equal(nm, "rt_sb_catch") or
                                                                                                                    (
                                                                                                                        al_equal(nm, "rt_crc32c_hw") or
                                                                                                                        (
                                                                                                                            al_equal(nm, "rt_sandbox_worker_main") or
                                                                                                                            (
                                                                                                                                al_equal(nm, "rt_w2s_jit_cli_exec") or
                                                                                                                                (
                                                                                                                                    al_equal(nm, "rt_w2s_jit_cli_cleanup") or
                                                                                                                                    (
                                                                                                                                        al_equal(nm, "rt_b_xa_jit_call") or
                                                                                                                                        (
                                                                                                                                            al_equal(nm, "xa_init_program") or
                                                                                                                                            (
                                                                                                                                                al_equal(nm, "rt_w2s_unwind_try_jit") or
                                                                                                                                                (
                                                                                                                                                    al_equal(nm, "rt_thr_pthread_start") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(nm, "rt_sha256_blocks_shani") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(nm, "rt_sha1_blocks_shani") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(nm, "rt_aead_hw_probe") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(nm, "rt_aead_aes128_ecb_hw") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(nm, "rt_aead_aes_ecb_hw") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(nm, "rt_aead_aes128_cbcmac_hw") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(nm, "rt_aead_aes128_ctr_hw") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(nm, "rt_aead_aes128_gcm_hw") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(nm, "rt_aead_aes256_gcm_hw") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(nm, "rt_adler32_hw") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(nm, "rt_aead_aes256_gcm_siv_hw") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(nm, "rt_argon2_fill_block_avx512") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(nm, "rt_argon2_fill_block_avx2") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(nm, "rt_cg3_probe") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(nm, "rt_crc32_ieee_hw") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(nm, "rt_media_hw_probe") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(nm, "rt_aead_chacha20_avx2") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(nm, "rt_aead_chacha20_avx512") or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_equal(nm, "rt_aead_poly1305_x64") or
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_equal(nm, "rt_sha512_hw_probe") or
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_equal(nm, "rt_sha512_blocks_hw") or
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            al_equal(nm, "rt_sha512_blocks_avx512") or
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                al_equal(nm, "rt_pqc_hw_probe") or
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    al_equal(nm, "rt_keccak1x_hw") or
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        al_equal(nm, "rt_keccak1x_avx512") or
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            al_equal(nm, "rt_keccak1x_absorb_avx512") or
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                al_equal(nm, "rt_keccak4x_hw") or
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    al_equal(nm, "rt_ntt_avx2") or
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        al_equal(nm, "rt_pqmul_avx2") or
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            al_equal(nm, "rt_ecc_hw_probe") or
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                al_equal(nm, "rt_fe25519_mul_hw") or
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    al_equal(nm, "rt_fe25519_sq_hw") or
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        al_equal(nm, "rt_p256_mont_mul_hw") or
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            al_equal(nm, "rt_p256_mont_sq_hw") or
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                al_equal(nm, "rt_fe25519_add_hw") or
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    al_equal(nm, "rt_fe25519_sub_hw") or
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        al_equal(nm, "rt_p256_add_hw") or
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            al_equal(nm, "rt_p256_sub_hw") or
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                al_equal(nm, "rt_p256_dbl_hw") or
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    al_equal(nm, "rt_p256_madd_hw") or
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        al_equal(nm, "rt_fe25519_ed_dbl_hw") or
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            al_equal(nm, "rt_fe25519_ed_add_hw") or
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                al_equal(nm, "rt_ecc_lookup_hw") or
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    al_equal(nm, "rt_p384_mont_mul_hw") or
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        al_equal(nm, "rt_p384_mont_sq_hw") or
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            al_equal(nm, "rt_p384_add_hw") or
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                al_equal(nm, "rt_p384_sub_hw") or
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    al_equal(nm, "rt_p384_lookup_hw") or
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        al_equal(nm, "rt_modexp_hw_probe") or
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            al_equal(nm, "rt_mont_mul_hw") or
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                al_equal(nm, "rt_mont_sqr_hw") or
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    al_equal(nm, "rt_mont_gather_hw") or
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        al_equal(nm, "rt_mont_rmodn_hw") or
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            al_equal(nm, "rt_ffi_bmi2_probe") or
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                al_equal(nm, "rt_ffi_leb128_dec_bmi2") or
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    al_equal(nm, "rt_ffi_leb128_enc_bmi2") or
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        al_equal(nm, "rt_bytes_notstr") or
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            al_equal(nm, "rt_f64_xmm0_to_int") or
                                                                                                                                                                                                                                                                                                                                                                                            (al_bool((al_len(nm) >= 12)) and al_equal(al_sub(nm, 0, 12), "rt_err_i64_r"))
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

# Known trusted HW stubs gated by their own CPUID/XGETBV probe (AES-NI/VAES/VPCLMULQDQ/AVX2/AVX-512),
# allowed to execute non-FMA3/non-F16C AVX2 integer instructions (`'avx2`), never `'fma` or `'f16c`.
# local
def xav_fp_hw_avx2_stub_p(nm: str) -> bool:
    return (
        al_equal(nm, "rt_aead_aes128_gcm_hw") or
        (
            al_equal(nm, "rt_aead_aes256_gcm_hw") or
            (
                al_equal(nm, "rt_aead_aes256_gcm_siv_hw") or
                (
                    al_equal(nm, "rt_aead_chacha20_avx2") or
                    (
                        al_equal(nm, "rt_aead_chacha20_avx512") or
                        (
                            al_equal(nm, "rt_argon2_fill_block_avx2") or
                            (
                                al_equal(nm, "rt_argon2_fill_block_avx512") or
                                (
                                    al_equal(nm, "rt_sha512_blocks_avx512") or
                                    (
                                        al_equal(nm, "rt_keccak1x_avx512") or
                                        (
                                            al_equal(nm, "rt_keccak1x_absorb_avx512") or
                                            (
                                                al_equal(nm, "rt_keccak4x_hw") or
                                                (
                                                    al_equal(nm, "rt_ntt_avx2") or
                                                    (
                                                        al_equal(nm, "rt_pqmul_avx2") or
                                                        (al_equal(nm, "rt_adler32_hw") or al_equal(nm, "rt_crc32_ieee_hw"))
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

# Verifier's copy of `xa-be-x64-peep-rt-sv-p` (`RtSv`): rule (d) requires `P'` to be disjoint from `RtSv`.
# local
def xav_fp_rtsv_p(nm: str) -> bool:
    return (
        al_equal(nm, "rt_str_range_to_sym") or
        (
            al_equal(nm, "rt_b_string_append") or
            (
                al_equal(nm, "rt_b_string_length") or
                (
                    al_equal(nm, "rt_b_cons") or
                    (al_equal(nm, "rt_b_vec") or al_equal(nm, "rt_b_number_to_string"))
                )
            )
        )
    )

# Parse `(items ...)` into a sorted vector `#(name kind start end extra sha edges)`, enforcing unique names, tiling, and SHA-256.
# local
def xav_fp_parse_items(xs: list[Any], elf: str, vbase: int, text_end: int, prev_end: int, seen: dict[Any, Any], acc: list[Any]) -> list[Any]:
    if (xs is None):
        code_end_va = al_wrap((vbase + text_end))
        if (acc is None):
            return ["rt-air-v1 items list is empty", []]
        elif (al_wrap((code_end_va - prev_end)) > 15):
            return ["uncovered trailing executable bytes past last item", []]
        elif (not al_truthy(xav_fp_pad_bytes_p(elf, al_wrap((prev_end - vbase)), text_end))):
            return ["non-padding executable bytes after last tiled item", []]
        else:
            return ["", xav_fp_list_to_vec(reverse(acc))]
    else:
        it = head(xs)
        kd = (head(it) if pairp(it) else None)
        if (not (pairp(it) and (al_eq(kd, sym("stub")) or al_eq(kd, sym("rt")) or al_eq(kd, sym("user"))))):
            return ["malformed rt-air-v1 item record", []]
        else:
            nm = nth(1, it)
            st = nth(3, it)
            en = nth(4, it)
            ex = (nth(2, it) if al_eq(kd, sym("stub")) else (nth(5, it) if al_eq(kd, sym("rt")) else nth(2, it)))
            sh = (nth(5, it) if al_eq(kd, sym("stub")) else (nth(6, it) if al_eq(kd, sym("rt")) else nth(5, it)))
            ed = (nth(7, it) if (al_eq(kd, sym("rt")) and (xav_list_len(it) >= 8)) else (nth(6, it) if (al_eq(kd, sym("user")) and (xav_list_len(it) >= 7)) else None))
            if (not (stringp(nm) and
                al_truthy(fixnump(st)) and
                al_truthy(fixnump(en)) and
                stringp(sh) and
                (st < en))):
                return [("invalid item bounds or hash for " + str(nm)), []]
            elif (nm in seen):
                return [("duplicate rt-air-v1 item name: " + nm), []]
            elif ((st < al_wrap((vbase + 192))) or (en > al_wrap((vbase + text_end)))):
                return [("item outside executable code interval [192, text_end): " + nm), []]
            elif (st < prev_end):
                return [("overlapping tiled items at " + nm), []]
            elif (al_wrap((st - prev_end)) > 15):
                return [("gap > 15 bytes before tiled item " + nm), []]
            elif (not al_truthy(xav_fp_pad_bytes_p(elf, al_wrap((prev_end - vbase)), al_wrap((st - vbase))))):
                return [("non-padding executable bytes in gap before " + nm), []]
            elif (al_eq(kd, sym("stub")) and
                ((not al_eq(ex, sym("tramp"))) or (not al_truthy(xav_fp_known_stub_p(nm))))):
                return [("unknown or unsupported stub: " + nm), []]
            elif (not al_equal(xav_fp_sha256_hex(al_sub(elf, al_wrap((st - vbase)), al_wrap((en - vbase)))), sh)):
                return [("image bytes do not match recorded MACH-SHA for " + nm), []]
            else:
                return xav_fp_parse_items(tail(xs), elf, vbase, text_end, en, map_put(seen, nm, True), cons([nm, kd, st, en, ex, sh, ed], acc))

# Inspect immediate operands of one instruction: reject flag-word/detector-interior/gap immediates,
# and emit `(imm-addr callee pc)` into `cedges` for any immediate falling in `[vbase+192, vbase+text_end)`.
# local
def xav_fp_check_imms(imms: list[Any], nm: str, pc: int, iv: list[Any], niv: int, det_st: int, det_en: int, vbase: int, text_end: int, g_fma: int, g_f16: int, g_s41: int, g_512: int, cedges: list[Any]) -> tuple[str, list[Any]]:
    if (imms is None):
        return cons("", cedges)
    else:
        v = head(imms)
        if (al_truthy(xav_fp_in_flag_p(v, g_fma)) or
            al_truthy(xav_fp_in_flag_p(v, g_f16)) or
            ((g_s41 > 0) and al_truthy(xav_fp_in_flag_p(v, g_s41))) or
            ((g_512 > 0) and al_truthy(xav_fp_in_flag_p(v, g_512)))):
            return cons((nm + "@" + str(pc) + ": immediate operand lies in guard flag word [G, G+8)"), None)
        elif ((v >= al_wrap((vbase + 192))) and (v < al_wrap((vbase + text_end)))):
            tit = xav_fp_find_item(iv, 0, niv, v)
            if (tit is None):
                return cons((nm + "@" + str(pc) + ": immediate code address points into alignment gap"), None)
            elif ((v > det_st) and (v < det_en)):
                return cons((nm + "@" + str(pc) + ": immediate code address targets interior of detector"), None)
            else:
                return xav_fp_check_imms(tail(imms), nm, pc, iv, niv, det_st, det_en, vbase, text_end, g_fma, g_f16, g_s41, g_512, cons([sym("imm-addr"), al_at(tit, 0), pc], cedges))
        else:
            return xav_fp_check_imms(tail(imms), nm, pc, iv, niv, det_st, det_en, vbase, text_end, g_fma, g_f16, g_s41, g_512, cedges)

# Inspect all decoded instructions of one item: check immediates, exclusive flag writes/lea, RW data-objs,
# detector offset-0 rule (by canonical address `det-st`), mid-instruction targets, `M(f)` edges, and closure edges.
# Returns `#(err m-edges closure-edges interior-entries)`.
# local
def xav_fp_check_item_insts(insts: list[Any], o2i: dict[Any, Any], i: int, n: int, it: list[Any], iv: list[Any], niv: int, det_st: int, det_en: int, sse_st: int, vbase: int, text_end: int, dv: int, rw_end: int, g_fma: int, g_f16: int, g_s41: int, g_512: int, dranges: list[Any], edges: list[Any], cedges: list[Any], entries: list[Any]) -> list[Any]:
    if (i >= n):
        return ["", reverse(edges), reverse(cedges), entries]
    else:
        ins = al_at(insts, i)
        pc = al_at(ins, 0)
        kd = al_at(ins, 2)
        tgt = al_at(ins, 3)
        rk = al_at(ins, 5)
        ra = al_at(ins, 6)
        imms = al_at(ins, 7)
        fpx = al_at(ins, 8)
        nm = al_at(it, 0)
        ist = al_at(it, 2)
        ien = al_at(it, 3)
        det_p = al_bool(al_num_eq(ist, det_st))
        s41_det_p = (al_eq(al_at(it, 1), sym("stub")) and al_equal(nm, "m4b_detect_sse41"))
        a512_det_p = (al_eq(al_at(it, 1), sym("stub")) and al_equal(nm, "m4b_detect_avx512vl_dq"))
        ir = xav_fp_check_imms(imms, nm, pc, iv, niv, det_st, det_en, vbase, text_end, g_fma, g_f16, g_s41, g_512, cedges)
        if (not al_equal(head(ir), "")):
            return [head(ir), None, None, None]
        elif (al_eq(al_at(it, 1), sym("stub")) and
            (not (fpx is None)) and
            (not ((al_eq(fpx, sym("avx2")) or al_eq(fpx, sym("avx512"))) and
                al_truthy(xav_fp_hw_avx2_stub_p(nm))))):
            return [("stub " + nm + " contains forbidden FMA/F16C instruction"), None, None, None]
        elif ((not (rk is None)) and
            (al_truthy(xav_fp_overlap_flag_p(ra, 8, g_fma)) or
                al_truthy(xav_fp_overlap_flag_p(ra, 8, g_f16))) and
            (al_eq(rk, sym("lea")) or
                ((not al_truthy(det_p)) and al_eq(rk, sym("write"))) or
                ((not al_truthy(det_p)) and
                    (not (al_eq(rk, sym("load")) or al_eq(rk, sym("cmp0")) or al_eq(rk, sym("test"))))))):
            return [
                (nm + "@" + str(pc) + ": forbidden RIP-relative access to guard flag (" + str(rk) + ")"),
                None,
                None,
                None
            ]
        elif ((not (rk is None)) and
            (g_s41 > 0) and
            al_truthy(xav_fp_overlap_flag_p(ra, 8, g_s41)) and
            (al_eq(rk, sym("lea")) or
                ((not al_truthy(s41_det_p)) and al_eq(rk, sym("write"))) or
                ((not al_truthy(s41_det_p)) and
                    (not (al_eq(rk, sym("load")) or al_eq(rk, sym("cmp0")) or al_eq(rk, sym("test"))))))):
            return [
                (nm + "@" + str(pc) + ": forbidden RIP-relative access to guard flag (" + str(rk) + ")"),
                None,
                None,
                None
            ]
        elif ((not (rk is None)) and
            (g_512 > 0) and
            al_truthy(xav_fp_overlap_flag_p(ra, 8, g_512)) and
            (al_eq(rk, sym("lea")) or
                ((not al_truthy(a512_det_p)) and al_eq(rk, sym("write"))) or
                ((not al_truthy(a512_det_p)) and
                    (not (al_eq(rk, sym("load")) or al_eq(rk, sym("cmp0")) or al_eq(rk, sym("test"))))))):
            return [
                (nm + "@" + str(pc) + ": forbidden RIP-relative access to guard flag (" + str(rk) + ")"),
                None,
                None,
                None
            ]
        elif ((not (rk is None)) and
            (ra >= dv) and
            (ra < rw_end) and
            (not al_truthy(xav_fp_in_data_objs_p(dranges, ra)))):
            return [
                (nm + "@" + str(pc) + ": RIP-relative RW reference outside data-objs: " + str(ra)),
                None,
                None,
                None
            ]
        elif ((not (rk is None)) and (ra >= vbase) and (ra < al_wrap((vbase + 192)))):
            return [(nm + "@" + str(pc) + ": RIP-relative reference into ELF header prefix"), None, None, None]
        elif ((not (rk is None)) and (ra > det_st) and (ra < det_en)):
            return [(nm + "@" + str(pc) + ": RIP-relative reference targets interior of detector"), None, None, None]
        elif (al_eq(kd, sym("call")) or al_eq(kd, sym("jmp")) or al_eq(kd, sym("jcc"))):
            if ((tgt >= vbase) and (tgt < al_wrap((vbase + 192)))):
                return [(nm + "@" + str(pc) + ": branch/call targets ELF header prefix"), None, None, None]
            elif ((tgt >= ist) and (tgt < ien)):
                if (not (tgt in o2i)):
                    return [
                        (nm + "@" + str(pc) + ": intra-item branch/call targets mid-instruction offset " + str(tgt)),
                        None,
                        None,
                        None
                    ]
                elif (al_eq(kd, sym("call")) and
                    (not al_num_eq(tgt, ist)) and
                    (not al_eq(al_at(it, 1), sym("stub")))):
                    return [(nm + "@" + str(pc) + ": call targets nonzero interior offset of self"), None, None, None]
                elif al_eq(kd, sym("call")):
                    return xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, cons([sym("call"), nm, pc], edges), tail(ir), entries)
                else:
                    return xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, edges, tail(ir), entries)
            else:
                tit = xav_fp_find_item(iv, 0, niv, tgt)
                if (tit is None):
                    return [(nm + "@" + str(pc) + ": inter-item branch/call targets gap or outside text"), None, None, None]
                elif ((not al_num_eq(tgt, al_at(tit, 2))) and
                    (al_num_eq(al_at(tit, 2), det_st) or
                        (not (al_eq(al_at(it, 1), sym("stub")) and al_eq(al_at(tit, 1), sym("stub")))))):
                    return [
                        (nm + "@" + str(pc) + ": inter-item transfer targets interior offset of " + al_at(tit, 0)),
                        None,
                        None,
                        None
                    ]
                else:
                    ek = (sym("call") if al_eq(kd, sym("call")) else (sym("tail") if al_eq(kd, sym("jmp")) else sym("cjmp")))
                    en1 = (entries if al_num_eq(tgt, al_at(tit, 2)) else cons(cons(al_at(tit, 0), tgt), entries))
                    return xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, cons([ek, al_at(tit, 0), pc], edges), tail(ir), en1)
        elif ((not (rk is None)) and (ra >= al_wrap((vbase + 192))) and (ra < al_wrap((vbase + text_end)))):
            tit = xav_fp_find_item(iv, 0, niv, ra)
            if (tit is None):
                return [(nm + "@" + str(pc) + ": RIP-relative code address targets alignment gap"), None, None, None]
            else:
                e1 = cons([sym("addr"), al_at(tit, 0), pc], edges)
                en1 = (
                    entries
                    if (al_num_eq(ra, al_at(tit, 2)) or
                        (al_num_eq(ist, sse_st) and
                            (al_num_eq(ra, al_wrap((sse_st + 379))) or al_num_eq(ra, al_wrap((sse_st + 394))))))
                    else cons(cons(al_at(tit, 0), ra), entries)
                )
                return xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, e1, tail(ir), en1)
        else:
            return xav_fp_check_item_insts(insts, o2i, al_wrap((i + 1)), n, it, iv, niv, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, edges, tail(ir), entries)

# Intersect two register/slot flag-holding maps (a key stays only if both maps bind it to the same flag id).
# local
def xav_fp_meet_map(a: dict[Any, Any], b: dict[Any, Any], ks: list[Any], acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        va = a.get(k)
        vb = b.get(k)
        return xav_fp_meet_map(a, b, tail(ks), (map_put(acc, k, va) if ((not (va is None)) and al_equal(va, vb)) else acc))

# Meet two abstract states `#(gmask regs slots cc-flag)` at a CFG merge point.
# local
def xav_fp_meet_state(a: list[Any], b: list[Any]) -> list[Any]:
    gm = (al_at(a, 0) & al_at(b, 0))
    rm = xav_fp_meet_map(al_at(a, 1), al_at(b, 1), map_keys(al_at(a, 1)), {})
    sm = xav_fp_meet_map(al_at(a, 2), al_at(b, 2), map_keys(al_at(a, 2)), {})
    cc = (al_at(a, 3) if al_equal(al_at(a, 3), al_at(b, 3)) else 0)
    return [gm, rm, sm, cc]

# Remove every 8-byte spill slot `[d, d+8)` in `sm` that overlaps byte range `[wdisp, wdisp + wsz)`.
# local
def xav_fp_kill_overlap_slots(sm: dict[Any, Any], ks: list[Any], wdisp: int, wsz: int, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return acc
    else:
        d = head(ks)
        return xav_fp_kill_overlap_slots(sm, tail(ks), wdisp, wsz, (
            acc
            if ((d < al_wrap((wdisp + wsz))) and (al_wrap((d + 8)) > wdisp))
            else map_put(acc, d, sm.get(d))
        ))

# Retain only strictly caller-frame 8-byte `rbp`-negative spill slots (`disp <= -8`) from `sm`.
# local
def xav_fp_keep_neg_slots(sm: dict[Any, Any], ks: list[Any], acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return acc
    else:
        d = head(ks)
        return xav_fp_keep_neg_slots(sm, tail(ks), (map_put(acc, d, sm.get(d)) if (d <= -8) else acc))

# Build `start-va -> t` map for every verified/pinned/re-encoded item in `iv`.
# local
def xav_fp_call_ok_map(iv: list[Any], i: int, n: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    else:
        return xav_fp_call_ok_map(iv, al_wrap((i + 1)), n, map_put(m, al_at(al_at(iv, i), 2), True))

# Strict allowlist step of abstract state `st = #(gmask regs slots cc-flag)` across one decoded instruction `ins`.
# Any unrecognized/untracked instruction, `rbp`/`rsp` write, `pop`, `push`, or indirect/unknown call kills ALL spill slots;
# direct `call rel32` to a verified item in `call-ok-m` wipes registers/`cc` while preserving `rbp`-negative spill slots.
# local
def xav_fp_step_state(st: list[Any], ins: list[Any], g_fma: int, g_f16: int, g_s41: int, g_512: int, call_ok_m: dict[Any, Any]) -> list[Any]:
    gm = al_at(st, 0)
    rm = al_at(st, 1)
    sm = al_at(st, 2)
    cc = al_at(st, 3)
    rop = al_at(ins, 9)
    if (not pairp(rop)):
        return [gm, {}, {}, 0]
    else:
        tag = head(rop)
        if al_eq(tag, sym("nop")):
            return st
        elif al_eq(tag, sym("load-flag")):
            r = nth(1, rop)
            addr = nth(2, rop)
            fid = (1 if al_num_eq(addr, g_fma) else (2 if al_num_eq(addr, g_f16) else (3 if ((g_s41 > 0) and al_num_eq(addr, g_s41)) else (4 if ((g_512 > 0) and al_num_eq(addr, g_512)) else 0))))
            sm1 = ({} if (al_num_eq(r, 5) or al_num_eq(r, 4)) else sm)
            return [gm, (map_put(rm, r, fid) if (fid > 0) else map_del(rm, r)), sm1, cc]
        elif al_eq(tag, sym("mov-rr")):
            dst = nth(1, rop)
            src = nth(2, rop)
            v = rm.get(src)
            sm1 = ({} if (al_num_eq(dst, 5) or al_num_eq(dst, 4)) else sm)
            return [gm, (map_del(rm, dst) if (v is None) else map_put(rm, dst, v)), sm1, cc]
        elif al_eq(tag, sym("spill")):
            disp = nth(1, rop)
            src = nth(2, rop)
            v = rm.get(src)
            sm1 = xav_fp_kill_overlap_slots(sm, map_keys(sm), disp, 8, {})
            return [gm, rm, (sm1 if (v is None) else map_put(sm1, disp, v)), cc]
        elif al_eq(tag, sym("reload")):
            dst = nth(1, rop)
            disp = nth(2, rop)
            v = sm.get(disp)
            sm1 = ({} if (al_num_eq(dst, 5) or al_num_eq(dst, 4)) else sm)
            return [gm, (map_del(rm, dst) if (v is None) else map_put(rm, dst, v)), sm1, cc]
        elif (al_eq(tag, sym("test-r")) or al_eq(tag, sym("cmp-r0"))):
            return [gm, rm, sm, al_map_get_or(rm, nth(1, rop), 0)]
        elif al_eq(tag, sym("cmp-m0")):
            return [
                gm,
                rm,
                sm,
                (1 if al_num_eq(nth(1, rop), g_fma) else (2 if al_num_eq(nth(1, rop), g_f16) else (3 if ((g_s41 > 0) and al_num_eq(nth(1, rop), g_s41)) else (4 if ((g_512 > 0) and al_num_eq(nth(1, rop), g_512)) else 0))))
            ]
        elif al_eq(tag, sym("kill-r")):
            r = nth(1, rop)
            keep_f = nth(2, rop)
            sm1 = ({} if (al_num_eq(r, 5) or al_num_eq(r, 4)) else sm)
            return [gm, map_del(rm, r), sm1, (cc if al_truthy(keep_f) else 0)]
        elif (al_eq(tag, sym("lea-rip")) or al_eq(tag, sym("lea-reg"))):
            r = nth(1, rop)
            sm1 = ({} if (al_num_eq(r, 5) or al_num_eq(r, 4)) else sm)
            return [gm, map_del(rm, r), sm1, cc]
        elif al_eq(tag, sym("kill-slot")):
            sm1 = xav_fp_kill_overlap_slots(sm, map_keys(sm), nth(1, rop), nth(2, rop), {})
            return [gm, rm, sm1, (cc if al_truthy(nth(3, rop)) else 0)]
        elif al_eq(tag, sym("pop-r")):
            return [gm, map_del(rm, nth(1, rop)), {}, cc]
        elif (al_eq(tag, sym("push-r")) or al_eq(tag, sym("push-imm")) or al_eq(tag, sym("stk-store"))):
            return [gm, rm, {}, cc]
        elif al_eq(tag, sym("kill-mem")):
            return [gm, rm, {}, (cc if al_truthy(nth(1, rop)) else 0)]
        elif al_eq(tag, sym("kill-flags")):
            return [gm, rm, sm, 0]
        elif al_eq(tag, sym("direct-call")):
            if (nth(1, rop) in call_ok_m):
                return [gm, {}, xav_fp_keep_neg_slots(sm, map_keys(sm), {}), 0]
            else:
                return [gm, {}, {}, 0]
        else:
            return [gm, {}, {}, 0]

# Propagate state `st` to successor instruction index `dst` in `states`; return `(states1 . wl1)`.
# local
def xav_fp_prop_edge(dst: int, st: list[Any], states: list[Any], wl: list[Any]) -> tuple[list[Any], list[Any]]:
    if ((dst < 0) or (dst >= al_len(states))):
        return cons(states, wl)
    else:
        cur = al_at(states, dst)
        if (cur is None):
            return cons(vec_set(states, dst, st), cons(dst, wl))
        else:
            joined = xav_fp_meet_state(cur, st)
            if al_equal(joined, cur):
                return cons(states, wl)
            else:
                return cons(vec_set(states, dst, joined), cons(dst, wl))

# Fixed-point forward must-analysis over one item's decoded instructions, computing guarded flag masks per PC.
# local
def xav_fp_guard_wl(wl: list[Any], insts: list[Any], n: int, o2i: dict[Any, Any], states: list[Any], g_fma: int, g_f16: int, g_s41: int, g_512: int, call_ok_m: dict[Any, Any]) -> list[Any]:
    if (wl is None):
        return states
    else:
        i = head(wl)
        rem = tail(wl)
        st = al_at(states, i)
        ins = al_at(insts, i)
        kd = al_at(ins, 2)
        tgt = al_at(ins, 3)
        cc = al_at(ins, 4)
        st1 = xav_fp_step_state(st, ins, g_fma, g_f16, g_s41, g_512, call_ok_m)
        fall = (
            -1
            if (al_eq(kd, sym("jmp")) or
                al_eq(kd, sym("ret")) or
                al_eq(kd, sym("trap")) or
                al_eq(kd, sym("ijmp")))
            else al_wrap((i + 1))
        )
        ti = (al_map_get_or(o2i, tgt, -1) if (al_eq(kd, sym("jmp")) or al_eq(kd, sym("jcc"))) else -1)
        cc_f = al_at(st, 3)
        gbit = (9 if al_num_eq(cc_f, 4) else (al_wrap((1 << (al_wrap((cc_f - 1)) & 63))) if (cc_f > 0) else 0))
        st_t = (
            [(al_at(st1, 0) | gbit), al_at(st1, 1), al_at(st1, 2), 0]
            if (al_eq(kd, sym("jcc")) and al_num_eq(cc, 5) and (gbit > 0))
            else st1
        )
        st_f = (
            [(al_at(st1, 0) | gbit), al_at(st1, 1), al_at(st1, 2), 0]
            if (al_eq(kd, sym("jcc")) and al_num_eq(cc, 4) and (gbit > 0))
            else st1
        )
        r1 = (xav_fp_prop_edge(fall, st_f, states, rem) if (fall >= 0) else cons(states, rem))
        r2 = (xav_fp_prop_edge(ti, st_t, head(r1), tail(r1)) if (ti >= 0) else r1)
        return xav_fp_guard_wl(tail(r2), insts, n, o2i, head(r2), g_fma, g_f16, g_s41, g_512, call_ok_m)

# Seed guard dataflow from every interior entry PC of this item, rejecting any mid-instruction entry PC.
# local
def xav_fp_seed_entries(nm: str, pcs: list[Any], o2i: dict[Any, Any], states: list[Any], wl: list[Any]) -> list[Any]:
    if (pcs is None):
        return ["", states, wl]
    else:
        idx = al_map_get_or(o2i, head(pcs), -1)
        if (idx < 0):
            return [
                (nm + ": entry/reference PC " + str(head(pcs)) + " is not a decoded instruction boundary"),
                states,
                wl
            ]
        else:
            r = xav_fp_prop_edge(idx, [0, {}, {}, 0], states, wl)
            return xav_fp_seed_entries(nm, tail(pcs), o2i, head(r), tail(r))

# Scan one item's decoded instructions with computed guard states: unreachable code is UNGUARDED (`gm = 0`).
# local
def xav_fp_check_item_fpx(insts: list[Any], states: list[Any], i: int, n: int, nm: str, u_fma: bool, hw_stub: bool) -> list[Any]:
    if (i >= n):
        return ["", u_fma]
    else:
        ins = al_at(insts, i)
        fpx = al_at(ins, 8)
        st = al_at(states, i)
        gm = (0 if (st is None) else al_at(st, 0))
        if (al_eq(fpx, sym("f16c")) and al_num_eq((gm & 2), 0)):
            return [(nm + "@" + str(al_at(ins, 0)) + ": unguarded F16C instruction (never excused by fpre)"), None]
        elif (al_eq(fpx, sym("sse41")) and al_num_eq((gm & 4), 0)):
            return [
                (nm + "@" + str(al_at(ins, 0)) + ": unguarded SSE4.1 roundsd instruction (never excused by fpre)"),
                None
            ]
        elif (al_eq(fpx, sym("avx512")) and (not al_truthy(hw_stub)) and al_num_eq((gm & 8), 0)):
            return [
                (nm + "@" + str(al_at(ins, 0)) + ": unguarded AVX-512 EVEX instruction (never excused by fpre)"),
                None
            ]
        elif ((al_eq(fpx, sym("fma")) or al_eq(fpx, sym("avx2"))) and al_num_eq((gm & 1), 0)):
            return xav_fp_check_item_fpx(insts, states, al_wrap((i + 1)), n, nm, True, hw_stub)
        else:
            return xav_fp_check_item_fpx(insts, states, al_wrap((i + 1)), n, nm, u_fma, hw_stub)

# Check whether an item has any unguarded edge into `pprime` (unreachable PCs are treated as UNGUARDED `gm = 0`).
# local
def xav_fp_has_unguarded_to_pp(edges: list[Any], o2i: dict[Any, Any], states: list[Any], pp: dict[Any, Any]) -> bool:
    if (edges is None):
        return None
    else:
        e = head(edges)
        callee = nth(1, e)
        pc = nth(2, e)
        idx = al_map_get_or(o2i, pc, -1)
        st = (al_at(states, idx) if (idx >= 0) else None)
        gm = (0 if (st is None) else al_at(st, 0))
        if ((callee in pp) and al_num_eq((gm & 1), 0)):
            return True
        else:
            return xav_fp_has_unguarded_to_pp(tail(edges), o2i, states, pp)

# True when item `i` has a reachable non-terminator last instruction and a fall-through gap into `P'` member `i + 1` with `gm & 1 == 0`.
# local
def xav_fp_unguarded_fall_to_pp(i: int, n: int, iv: list[Any], insts_v: list[Any], states_v: list[Any], elf: str, vbase: int, pp: dict[Any, Any]) -> bool:
    if (al_wrap((i + 1)) >= n):
        return None
    else:
        it = al_at(iv, i)
        nxt = al_at(iv, al_wrap((i + 1)))
        if ((not (al_at(nxt, 0) in pp)) or
            (not al_truthy(xav_fp_pad_falls_through_p(elf, al_wrap((al_at(it, 3) - vbase)), al_wrap((al_at(nxt, 2) - vbase)))))):
            return None
        else:
            ins_v = al_at(insts_v, i)
            ni = al_len(ins_v)
            if al_num_eq(ni, 0):
                return True
            else:
                last_i = al_wrap((ni - 1))
                lkd = al_at(al_at(ins_v, last_i), 2)
                lst = al_at(al_at(states_v, i), last_i)
                return (
                    al_bool((not (lst is None))) and
                    (
                        al_bool((not (al_eq(lkd, sym("jmp")) or
                            al_eq(lkd, sym("ret")) or
                            al_eq(lkd, sym("trap")) or
                            al_eq(lkd, sym("ijmp"))))) and
                        al_bool(al_num_eq((al_at(lst, 0) & 1), 0))
                    )
                )

# Iterate `P'` least fixpoint over all items (including `M(f)`, `imm-addr`, and reachable fall-through edges).
# local
def xav_fp_close_pprime(iv: list[Any], insts_v: list[Any], edges_v: list[Any], cedges_v: list[Any], o2i_v: list[Any], states_v: list[Any], elf: str, vbase: int, pp: dict[Any, Any], i: int, n: int, changed: bool) -> dict[Any, Any]:
    if (i >= n):
        if al_truthy(changed):
            return xav_fp_close_pprime(iv, insts_v, edges_v, cedges_v, o2i_v, states_v, elf, vbase, pp, 0, n, None)
        else:
            return pp
    else:
        nm = al_at(al_at(iv, i), 0)
        if ((not (nm in pp)) and
            (al_truthy(xav_fp_has_unguarded_to_pp(al_at(edges_v, i), al_at(o2i_v, i), al_at(states_v, i), pp)) or
                al_truthy(xav_fp_has_unguarded_to_pp(al_at(cedges_v, i), al_at(o2i_v, i), al_at(states_v, i), pp)) or
                al_truthy(xav_fp_unguarded_fall_to_pp(i, n, iv, insts_v, states_v, elf, vbase, pp)))):
            return xav_fp_close_pprime(iv, insts_v, edges_v, cedges_v, o2i_v, states_v, elf, vbase, map_put(pp, nm, True), al_wrap((i + 1)), n, True)
        else:
            return xav_fp_close_pprime(iv, insts_v, edges_v, cedges_v, o2i_v, states_v, elf, vbase, pp, al_wrap((i + 1)), n, changed)

# Build set map `"kind:callee" -> t` from recorded `(kind callee)` edge list.
# local
def xav_fp_edge_set_from_rec(xs: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return m
    else:
        e = head(xs)
        return xav_fp_edge_set_from_rec(tail(xs), (
            map_put(m, (str(nth(0, e)) + ":" + str(nth(1, e))), True)
            if (pairp(e) and (xav_list_len(e) >= 2))
            else m
        ))

# Build set map `"kind:callee" -> t` from decoded `(kind callee pc)` edge list.
# local
def xav_fp_edge_set_from_m(xs: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return m
    else:
        e = head(xs)
        return xav_fp_edge_set_from_m(tail(xs), map_put(m, (str(nth(0, e)) + ":" + str(nth(1, e))), True))

# Check T3 (`recorded edges == M(f)` verbatim): REQUIRED on every `rt` and `user` item (never skipped).
# local
def xav_fp_check_t3(nm: str, kd: Any, rec_edges: Any, m_edges: list[Any]) -> str:
    if al_eq(kd, sym("stub")):
        return ""
    elif (not (pairp(rec_edges) and al_eq(head(rec_edges), sym("edges")))):
        return (nm + ": T3 failure: missing required (edges ...) clause")
    else:
        rec_m = xav_fp_edge_set_from_rec(tail(rec_edges), {})
        m_m = xav_fp_edge_set_from_m(m_edges, {})
        if al_equal(rec_m, m_m):
            return ""
        else:
            return (nm + ": T3 failure: recorded edges differ from decoded machine edges M(f)")

# Insert all string keys in `xs` into `m`.
# local
def xav_fp_put_list(xs: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return m
    else:
        return xav_fp_put_list(tail(xs), map_put(m, head(xs), True))

# Add backend-synthesized callees for a specific AIR-L opcode symbol `op` into `m`.
# local
def xav_fp_op_syn_targets(op: str, m: dict[Any, Any]) -> dict[Any, Any]:
    if (al_equal(op, "l.sdiv") or
        al_equal(op, "l.udiv") or
        al_equal(op, "l.srem") or
        al_equal(op, "l.urem")):
        return map_put(m, "rt_div_zero", True)
    elif (al_equal(op, "l.alloc") or al_equal(op, "l.alloc.fill")):
        return map_put(m, "rt_alloc", True)
    elif al_equal(op, "h.clo.new"):
        return map_put(m, "rt_alloc_clo", True)
    elif (al_equal(op, "call.clo") or al_equal(op, "tailcall.clo") or al_equal(op, "h.mv.call")):
        return map_put(m, "rt_call_clo", True)
    elif al_equal(op, "h.arena.enter"):
        return map_put(m, "rt_arena_enter", True)
    elif al_equal(op, "h.arena.exit"):
        return map_put(map_put(m, "rt_arena_exit", True), "rt_arena_exit_mv", True)
    elif al_equal(op, "h.catch.enter"):
        return map_put(m, "rt_err_catch_depth", True)
    elif al_equal(op, "h.catch-ret"):
        return map_put(map_put(m, "rt_unwind_return", True), "rt_arena_unwind_to", True)
    elif al_equal(op, "l.fma"):
        return map_put(map_put(m, "rt_fma_soft_f64", True), "rt_fma_soft_f32", True)
    elif al_equal(op, "l.fmsub"):
        return map_put(map_put(m, "rt_fmsub_soft_f64", True), "rt_fmsub_soft_f32", True)
    elif al_equal(op, "v.fma"):
        return map_put(map_put(map_put(map_put(m, "rt_fma_soft_v2f64", True), "rt_fma_soft_v4f32", True), "rt_fma_soft_f64", True), "rt_fma_soft_f32", True)
    elif al_equal(op, "l.f16.widen"):
        return map_put(m, "rt_f16_to_f32", True)
    elif al_equal(op, "l.f16.narrow"):
        return map_put(m, "rt_f32_to_f16", True)
    elif al_equal(op, "v.f16.widen"):
        return map_put(m, "rt_f16_widen_v", True)
    elif al_equal(op, "v.f16.narrow"):
        return map_put(m, "rt_f16_narrow_v", True)
    elif al_equal(op, "l.ffloor"):
        return map_put(m, "rt_soft_f64_floor", True)
    elif al_equal(op, "l.fceil"):
        return map_put(m, "rt_soft_f64_ceil", True)
    elif al_equal(op, "l.ftrunc"):
        return map_put(m, "rt_soft_f64_trunc", True)
    else:
        return m

# Walk an AIR-L S-expression collecting referenced runtime/user callee symbols and op-synthesized callees into `m`.
# local
def xav_fp_scan_sexp_syms(x, ulbl: dict[Any, Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if pairp(x):
        hd = head(x)
        if ((al_eq(hd, sym("sym")) or al_eq(hd, sym("fn")) or al_eq(hd, sym("label"))) and pairp(tail(x))):
            s = str(head(tail(x)))
            ul = ulbl.get(s)
            m1 = map_put((map_put(m, ul, True) if stringp(ul) else m), s, True)
            if al_equal(s, "rt_w1d_vec_writable"):
                return map_put(m1, "rt_x64_wr_slow", True)
            else:
                return m1
        elif symbolp(hd):
            return xav_fp_scan_sexp_syms(tail(x), ulbl, xav_fp_op_syn_targets(str(hd), m))
        else:
            return xav_fp_scan_sexp_syms(tail(x), ulbl, xav_fp_scan_sexp_syms(hd, ulbl, m))
    elif symbolp(x):
        s = str(x)
        ul = ulbl.get(s)
        if stringp(ul):
            return map_put(m, ul, True)
        else:
            return m
    else:
        return m

# Collect exact allowed machine callees `Targets(A(f))` for a user AIR-L function.
# local
def xav_fp_air_fn_targets(air_fn: Any, user_lbl_m: dict[Any, Any]) -> dict[Any, Any]:
    base = [
        "rt_sb_stack_err",
        "rt_sandbox_fuel_err",
        "rt_err_type",
        "rt_err_pair",
        "rt_err_not_num",
        "rt_err_not_f64",
        "rt_err_arity",
        "rt_err_i64raw_ovf",
        "rt_gc_oom",
        "rt_err_i64_val",
        "rt_b_error",
        "rt_prim_oob",
        "rt_prim_oob_val",
        "rt_err_user",
        "rt_sb_cap_err",
        "rt_err_expects",
        "rt_tail_guard",
        "rt_tail_guard_chk",
        "rt_rem_slot"
    ]
    m0 = xav_fp_put_list(base, {})
    return xav_fp_scan_sexp_syms(air_fn, user_lbl_m, m0)

# Collect explicit non-inlined AIR-L direct call targets of `air-fn` (excluding self-tail and inlined predicates) for T2.
# local
def xav_fp_air_explicit_targets(x, self_lbl: str, ulbl: dict[Any, Any], iset: dict[Any, Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (not pairp(x)):
        return m
    else:
        hd = head(x)
        if ((al_eq(hd, sym("call")) or
                al_eq(hd, sym("call.u")) or
                al_eq(hd, sym("call.rt")) or
                al_eq(hd, sym("tailcall")) or
                al_eq(hd, sym("tailcall.rt"))) and
            pairp(tail(x)) and
            pairp(head(tail(x)))):
            ref = head(tail(x))
            raw = (str(head(tail(ref))) if (pairp(ref) and pairp(tail(ref))) else "")
            lbl = al_map_get_or(ulbl, raw, raw)
            inl_p = (
                al_equal(lbl, "rt_w1d_in_nursery") or
                (al_equal(lbl, "rt_w1d_vec_writable") or al_equal(lbl, "rt_w1d_hash_seed"))
            )
            self_tail_p = ((al_eq(hd, sym("tailcall")) or al_eq(hd, sym("tailcall.rt"))) and al_equal(lbl, self_lbl))
            return xav_fp_air_explicit_targets(tail(x), self_lbl, ulbl, iset, (
                map_put(m, lbl, True)
                if ((not al_truthy(inl_p)) and (not al_truthy(self_tail_p)) and (lbl in iset))
                else m
            ))
        else:
            return xav_fp_air_explicit_targets(tail(x), self_lbl, ulbl, iset, xav_fp_air_explicit_targets(hd, self_lbl, ulbl, iset, m))

# Build set map `callee -> t` from decoded `(kind callee pc)` edge list.
# local
def xav_fp_callee_set(edges: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (edges is None):
        return m
    else:
        return xav_fp_callee_set(tail(edges), map_put(m, nth(1, head(edges)), True))

# Check T1 (`Targets(M(f)) subset of Targets(A(f))`) for one user item.
# local
def xav_fp_check_t1_edges(nm: str, edges: list[Any], allowed: dict[Any, Any]) -> str:
    if (edges is None):
        return ""
    else:
        callee = nth(1, head(edges))
        if (callee in allowed):
            return xav_fp_check_t1_edges(nm, tail(edges), allowed)
        else:
            return (nm + ": T1 failure: undocumented machine callee " + callee + " not in Targets(A(f))")

# Check T2 (`ExplicitTargets(A(f)) subset of Targets(M(f))`) for one user item.
# local
def xav_fp_check_t2_targets(nm: str, ks: list[Any], m_set: dict[Any, Any]) -> str:
    if (ks is None):
        return ""
    elif (head(ks) in m_set):
        return xav_fp_check_t2_targets(nm, tail(ks), m_set)
    else:
        return (nm + ": T2 failure: AIR-L callee " + head(ks) + " vanished from machine edges M(f)")

# True when any `(addr ...)` or `(imm-addr ...)` edge in `edges` targets a member of `P'`.
# local
def xav_fp_has_addr_to_pp(edges: list[Any], pp: dict[Any, Any]) -> bool:
    if (edges is None):
        return None
    elif ((al_eq(nth(0, head(edges)), sym("addr")) or al_eq(nth(0, head(edges)), sym("imm-addr"))) and
        (nth(1, head(edges)) in pp)):
        return True
    else:
        return xav_fp_has_addr_to_pp(tail(edges), pp)

# Rule (b): reject any data word in `S` whose target item lies in `P'`.
# local
def xav_fp_check_s_not_pp(scan_s: list[Any], pp: dict[Any, Any]) -> str:
    if (scan_s is None):
        return ""
    else:
        tgt = nth(1, head(scan_s))
        if (tgt in pp):
            return ("rule (b) violation: data word targets item in P': " + tgt)
        else:
            return xav_fp_check_s_not_pp(tail(scan_s), pp)

# Check rules (a), (b), (c), (d) over `P'` using authoritative `fpre-m` (never dump's `ex` boolean).
# local
def xav_fp_check_rules(iv: list[Any], edges_v: list[Any], cedges_v: list[Any], pp: dict[Any, Any], scan_s: list[Any], roots_m: dict[Any, Any], fpre_m: dict[Any, Any], i: int, n: int) -> str:
    if (i >= n):
        return xav_fp_check_s_not_pp(scan_s, pp)
    else:
        it = al_at(iv, i)
        nm = al_at(it, 0)
        kd = al_at(it, 1)
        in_pp = al_bool((nm in pp))
        if (al_truthy(in_pp) and (al_eq(kd, sym("stub")) or al_eq(kd, sym("user")) or (nm in roots_m))):
            return ("rule (a) violation: root/user/stub item in P': " + nm)
        elif (al_truthy(in_pp) and (not (al_eq(kd, sym("rt")) and (nm in fpre_m)))):
            return ("rule (c) violation: item in P' lacks authoritative (fpre avx2-fma): " + nm)
        elif (al_truthy(in_pp) and al_truthy(xav_fp_rtsv_p(nm))):
            return ("rule (d) violation: P' contains RtSv helper: " + nm)
        elif (al_truthy(xav_fp_has_addr_to_pp(al_at(edges_v, i), pp)) or
            al_truthy(xav_fp_has_addr_to_pp(al_at(cedges_v, i), pp))):
            return ("rule (b) violation: addr/imm-addr edge from " + nm + " targets item in P'")
        else:
            return xav_fp_check_rules(iv, edges_v, cedges_v, pp, scan_s, roots_m, fpre_m, al_wrap((i + 1)), n)

# Find a named clause `(key ...)` inside an `(rt-air-v1 ...)` body, or nil.
# local
def xav_fp_clause(xs: list[Any], key: Any) -> Any:
    if (xs is None):
        return None
    elif (pairp(head(xs)) and al_eq(head(head(xs)), key)):
        return tail(head(xs))
    else:
        return xav_fp_clause(tail(xs), key)

# Build `air-fn-name -> air-fn-sexp` map.
# local
def xav_fp_index_air_fns(forms: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (forms is None):
        return m
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("func")) and pairp(tail(f))):
            return xav_fp_index_air_fns(tail(forms), map_put(m, str(head(tail(f))), f))
        else:
            return xav_fp_index_air_fns(tail(forms), m)

# Build `air-name -> label` map from all `user` items in `iv`.
# local
def xav_fp_user_lbl_map(iv: list[Any], i: int, n: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    else:
        it = al_at(iv, i)
        return xav_fp_user_lbl_map(iv, al_wrap((i + 1)), n, (map_put(m, al_at(it, 4), al_at(it, 0)) if al_eq(al_at(it, 1), sym("user")) else m))

# Build item name set map from `iv`.
# local
def xav_fp_item_name_set(iv: list[Any], i: int, n: int, m: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return m
    else:
        return xav_fp_item_name_set(iv, al_wrap((i + 1)), n, map_put(m, al_at(al_at(iv, i), 0), True))

# Record interior entry PCs `(item-name . pc)` into `ent-m`.
# local
def xav_fp_add_entries(xs: list[Any], m: dict[Any, Any]) -> dict[Any, Any]:
    if (xs is None):
        return m
    else:
        e = head(xs)
        nm = head(e)
        pc = tail(e)
        return xav_fp_add_entries(tail(xs), map_put(m, nm, cons(pc, al_map_get_or(m, nm, None))))

# True when any immediate in `imms` lies in executable code `[vbase + 192, vbase + text-end)`.
# local
def xav_fp_imms_have_code_p(imms: list[Any], vbase: int, text_end: int) -> bool:
    if (imms is None):
        return None
    elif ((head(imms) >= al_wrap((vbase + 192))) and (head(imms) < al_wrap((vbase + text_end)))):
        return True
    else:
        return xav_fp_imms_have_code_p(tail(imms), vbase, text_end)

# Merge (union) code-pointer register set `m1` into `m0`, returning `(changed . union-map)`.
# local
def xav_fp_cptr_union(ks: list[Any], m0: dict[Any, Any], changed: bool) -> tuple[bool, dict[Any, Any]]:
    if (ks is None):
        return cons(changed, m0)
    else:
        k = head(ks)
        if (k in m0):
            return xav_fp_cptr_union(tail(ks), m0, changed)
        else:
            return xav_fp_cptr_union(tail(ks), map_put(m0, k, True), True)

# Propagate code-pointer register set `cm` to successor instruction index `dst`.
# local
def xav_fp_cptr_prop(dst: int, cm: dict[Any, Any], csts: list[Any], wl: list[Any]) -> tuple[list[Any], list[Any]]:
    if ((dst < 0) or (dst >= al_len(csts))):
        return cons(csts, wl)
    else:
        cur = al_at(csts, dst)
        if (cur is None):
            return cons(vec_set(csts, dst, cm), cons(dst, wl))
        else:
            u = xav_fp_cptr_union(map_keys(cm), cur, None)
            if al_truthy(head(u)):
                return cons(vec_set(csts, dst, tail(u)), cons(dst, wl))
            else:
                return cons(csts, wl)

# Trusted template-pinned `rt` items that legitimately invoke a vDSO or closure/worker function pointer via `call r/m`.
# local
def xav_fp_rt_icall_ok_p(nm: str) -> bool:
    return (
        al_equal(nm, "rt_b_sys_time_ns") or
        (
            al_equal(nm, "rt_b_sys_wall_seconds") or
            (
                al_equal(nm, "rt_pal_vdso_gettime_raw") or
                (
                    al_equal(nm, "rt_w2p_pmap_chunk_entry") or
                    (
                        al_equal(nm, "rt_w2p_apply1_entry") or
                        (
                            al_equal(nm, "rt_w2p_pfold_chunk_entry") or
                            (
                                al_equal(nm, "rt_w2p_par_let_entry") or
                                (
                                    al_equal(nm, "rt_w2p_actor_entry") or
                                    (
                                        al_equal(nm, "rt_w2p_spawn_entry") or
                                        (
                                            al_equal(nm, "rt_w2p_task_entry") or
                                            (al_equal(nm, "rt_b_funcall") or al_equal(nm, "rt_b_apply"))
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

# Keep only negative memory/stack-slot taint keys (`< 0`) from `cm` across `kill-all`.
# local
def xav_fp_cptr_keep_mem(ks: list[Any], cm: dict[Any, Any], acc: dict[Any, Any]) -> dict[Any, Any]:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xav_fp_cptr_keep_mem(tail(ks), cm, (map_put(acc, k, True) if (k < 0) else acc))

# Step code-pointer register map `cm` across instruction `ins`, returning `(err . next-cm)`.
# Rejects indirect calls (`ff /2`), forbidden indirect jumps (`ff /4`), stack-laundered code pointers, and arithmetic on any code-pointer register.
# local
def xav_fp_cptr_step(nm: str, kd_item: Any, ins: list[Any], cm: dict[Any, Any], vbase: int, text_end: int) -> tuple[str, dict[Any, Any]]:
    pc = al_at(ins, 0)
    kd = al_at(ins, 2)
    rk = al_at(ins, 5)
    ra = al_at(ins, 6)
    imms = al_at(ins, 7)
    rop = al_at(ins, 9)
    tag = (head(rop) if pairp(rop) else None)
    code_lo = al_wrap((vbase + 192))
    code_hi = al_wrap((vbase + text_end))
    if (al_eq(kd, sym("icall")) and
        (not al_eq(kd_item, sym("user"))) and
        (not (al_eq(kd_item, sym("rt")) and al_truthy(xav_fp_rt_icall_ok_p(nm))))):
        return cons((nm + "@" + str(pc) + ": forbidden indirect call (ff /2) in non-trampoline item"), cm)
    elif (al_eq(kd, sym("ijmp")) and (not al_eq(kd_item, sym("user")))):
        return cons((nm + "@" + str(pc) + ": forbidden indirect jump (ff /4) in non-user item"), cm)
    elif (al_eq(kd, sym("ret")) and (-2 in cm)):
        return cons((nm + "@" + str(pc) + ": code-pointer stack store before ret"), cm)
    elif (al_eq(tag, sym("push-r")) and (nth(1, rop) in cm)):
        return cons((nm + "@" + str(pc) + ": code-pointer pushed to stack from r" + str(nth(1, rop))), cm)
    elif (al_eq(tag, sym("push-imm")) and al_truthy(xav_fp_imms_have_code_p(imms, vbase, text_end))):
        return cons((nm + "@" + str(pc) + ": code-pointer immediate pushed to stack"), cm)
    elif (al_eq(tag, sym("lea-rip")) and al_eq(rk, sym("lea")) and (ra >= code_lo) and (ra < code_hi)):
        return cons("", map_put(cm, nth(1, rop), True))
    elif al_eq(tag, sym("lea-rip")):
        return cons("", map_del(cm, nth(1, rop)))
    elif al_eq(tag, sym("lea-reg")):
        if (nth(2, rop) in cm):
            return cons((nm + "@" + str(pc) + ": code-pointer arithmetic via lea on r" + str(nth(2, rop))), cm)
        else:
            return cons("", map_del(cm, nth(1, rop)))
    elif al_eq(tag, sym("mov-rr")):
        dst = nth(1, rop)
        src = nth(2, rop)
        return cons("", (map_put(cm, dst, True) if (src in cm) else map_del(cm, dst)))
    elif al_eq(tag, sym("spill")):
        d = nth(1, rop)
        s = nth(2, rop)
        if (d >= 0):
            return cons("", (map_put(cm, -2, True) if (s in cm) else cm))
        else:
            k = al_wrap((-1000 - d))
            return cons("", (map_put(cm, k, True) if (s in cm) else map_del(cm, k)))
    elif al_eq(tag, sym("stk-store")):
        return cons("", (map_put(cm, -2, True) if (nth(1, rop) in cm) else cm))
    elif al_eq(tag, sym("reload")):
        r = nth(1, rop)
        k = al_wrap((-1000 - nth(2, rop)))
        return cons("", (map_put(cm, r, True) if ((k in cm) or (-2 in cm)) else map_del(cm, r)))
    elif al_eq(tag, sym("pop-r")):
        r = nth(1, rop)
        return cons("", (map_put(cm, r, True) if (-2 in cm) else map_del(cm, r)))
    elif al_eq(tag, sym("kill-r")):
        r = nth(1, rop)
        keep_f = nth(2, rop)
        if ((not al_truthy(keep_f)) and (r in cm)):
            return cons((nm + "@" + str(pc) + ": code-pointer arithmetic on r" + str(r)), cm)
        elif (al_truthy(keep_f) and
            ((-2 in cm) or al_truthy(xav_fp_imms_have_code_p(imms, vbase, text_end)))):
            return cons("", map_put(cm, r, True))
        else:
            return cons("", map_del(cm, r))
    elif (al_eq(tag, sym("xchg")) and (al_len(cm) > 0)):
        return cons((nm + "@" + str(pc) + ": code-pointer laundered via xchg"), cm)
    elif (al_eq(tag, sym("kill-all")) or al_eq(tag, sym("direct-call"))):
        return cons("", xav_fp_cptr_keep_mem(map_keys(cm), cm, {}))
    else:
        return cons("", cm)

# Worklist checking code-pointer arithmetic and indirect transfers over all decoded instructions of one item.
# local
def xav_fp_cptr_wl(wl: list[Any], insts: list[Any], o2i: dict[Any, Any], csts: list[Any], nm: str, kd_item: Any, vbase: int, text_end: int) -> str:
    if (wl is None):
        return ""
    else:
        i = head(wl)
        rem = tail(wl)
        cm = al_at(csts, i)
        ins = al_at(insts, i)
        sr = xav_fp_cptr_step(nm, kd_item, ins, cm, vbase, text_end)
        if (not al_equal(head(sr), "")):
            return head(sr)
        else:
            kd = al_at(ins, 2)
            tgt = al_at(ins, 3)
            cm1 = tail(sr)
            fall = (
                -1
                if (al_eq(kd, sym("jmp")) or
                    al_eq(kd, sym("ret")) or
                    al_eq(kd, sym("trap")) or
                    al_eq(kd, sym("ijmp")))
                else al_wrap((i + 1))
            )
            ti = (al_map_get_or(o2i, tgt, -1) if (al_eq(kd, sym("jmp")) or al_eq(kd, sym("jcc"))) else -1)
            r1 = (xav_fp_cptr_prop(fall, cm1, csts, rem) if (fall >= 0) else cons(csts, rem))
            r2 = (xav_fp_cptr_prop(ti, cm1, head(r1), tail(r1)) if (ti >= 0) else r1)
            return xav_fp_cptr_wl(tail(r2), insts, o2i, head(r2), nm, kd_item, vbase, text_end)

# Verify no code-pointer arithmetic or forbidden indirect transfers occur in non-trampoline item `nm`.
# local
def xav_fp_check_code_ptr_arith(nm: str, kd_item: Any, insts: list[Any], o2i: dict[Any, Any], vbase: int, text_end: int) -> str:
    n = al_len(insts)
    if (al_num_eq(n, 0) or (al_eq(kd_item, sym("stub")) and (not al_equal(nm, "xa_init_program")))):
        return ""
    else:
        csts = ([None] * n)
        r0 = xav_fp_cptr_prop(0, {}, csts, None)
        return xav_fp_cptr_wl(tail(r0), insts, o2i, head(r0), nm, kd_item, vbase, text_end)

# Decode every tiled item, enforce exclusive writes/immediates/edges/code-ptr-arith/T1/T2/T3, and collect per-item decode tables.
# local
def xav_fp_decode_all(iv: list[Any], i: int, n: int, elf: str, vbase: int, text_end: int, dv: int, rw_end: int, det_st: int, det_en: int, sse_st: int, g_fma: int, g_f16: int, g_s41: int, g_512: int, dranges: list[Any], air_m: dict[Any, Any], ulbl: dict[Any, Any], iset: dict[Any, Any], insts_v: list[Any], o2i_v: list[Any], edges_v: list[Any], cedges_v: list[Any], ent_m: dict[Any, Any]) -> list[Any]:
    if (i >= n):
        return ["", insts_v, o2i_v, edges_v, cedges_v, ent_m]
    else:
        it = al_at(iv, i)
        nm = al_at(it, 0)
        kd = al_at(it, 1)
        st = al_at(it, 2)
        en = al_at(it, 3)
        dec_en = (al_wrap((st + 379)) if al_num_eq(st, sse_st) else en)
        dr = xav_fp_decode_item_loop(elf, al_wrap((st - vbase)), al_wrap((dec_en - vbase)), vbase, 0, {}, None)
        if (not al_equal(al_at(dr, 0), "")):
            return [al_at(dr, 0), insts_v, o2i_v, edges_v, cedges_v, ent_m]
        else:
            ins_v = al_at(dr, 1)
            o2i = al_at(dr, 2)
            cr = xav_fp_check_item_insts(ins_v, o2i, 0, al_len(ins_v), it, iv, n, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, None, None, None)
            if (not al_equal(al_at(cr, 0), "")):
                return [al_at(cr, 0), insts_v, o2i_v, edges_v, cedges_v, ent_m]
            else:
                edges = al_at(cr, 1)
                cedges = al_at(cr, 2)
                cpe = xav_fp_check_code_ptr_arith(nm, kd, ins_v, o2i, vbase, text_end)
                t3e = (xav_fp_check_t3(nm, kd, al_at(it, 6), edges) if al_equal(cpe, "") else cpe)
                miss_air = (al_eq(kd, sym("user")) and al_bool((not (al_at(it, 4) in air_m))))
                t1e = (t3e if (not al_equal(t3e, "")) else ((nm + ": user item missing verified AIR-L body: " + str(al_at(it, 4))) if al_truthy(miss_air) else (xav_fp_check_t1_edges(nm, edges, xav_fp_air_fn_targets(air_m.get(al_at(it, 4)), ulbl)) if al_eq(kd, sym("user")) else "")))
                t2e = (
                    xav_fp_check_t2_targets(nm, map_keys(xav_fp_air_explicit_targets(air_m.get(al_at(it, 4)), nm, ulbl, iset, {})), xav_fp_callee_set(edges, {}))
                    if (al_equal(t1e, "") and al_eq(kd, sym("user")))
                    else ""
                )
                if (not al_equal(t1e, "")):
                    return [t1e, insts_v, o2i_v, edges_v, cedges_v, ent_m]
                elif (not al_equal(t2e, "")):
                    return [t2e, insts_v, o2i_v, edges_v, cedges_v, ent_m]
                else:
                    return xav_fp_decode_all(iv, al_wrap((i + 1)), n, elf, vbase, text_end, dv, rw_end, det_st, det_en, sse_st, g_fma, g_f16, g_s41, g_512, dranges, air_m, ulbl, iset, vec_set(insts_v, i, ins_v), vec_set(o2i_v, i, o2i), vec_set(edges_v, i, edges), vec_set(cedges_v, i, cedges), xav_fp_add_entries(al_at(cr, 3), ent_m))

# Add interior data-word targets from `S` as entry nodes (rejecting any interior target in the detector).
# local
def xav_fp_s_entries(scan_s: list[Any], iv: list[Any], niv: int, det_st: int, det_en: int, m: dict[Any, Any]) -> list[Any]:
    if (scan_s is None):
        return ["", m]
    else:
        d = head(scan_s)
        nm = nth(1, d)
        va = nth(2, d)
        it = xav_fp_find_item(iv, 0, niv, va)
        if ((va > det_st) and (va < det_en)):
            return ["data word targets interior offset of detector", m]
        elif ((not (it is None)) and (not al_num_eq(va, al_at(it, 2)))):
            return xav_fp_s_entries(tail(scan_s), iv, niv, det_st, det_en, map_put(m, nm, cons(va, al_map_get_or(m, nm, None))))
        else:
            return xav_fp_s_entries(tail(scan_s), iv, niv, det_st, det_en, m)

# Run per-item guard dataflow and seed `P0` with items holding unguarded FMA (failing immediately on unguarded F16C/SSE4.1 or mid-inst entry).
# local
def xav_fp_run_guards(iv: list[Any], i: int, n: int, insts_v: list[Any], o2i_v: list[Any], ent_m: dict[Any, Any], g_fma: int, g_f16: int, g_s41: int, g_512: int, call_ok_m: dict[Any, Any], states_v: list[Any], p0: dict[Any, Any]) -> list[Any]:
    if (i >= n):
        return ["", states_v, p0]
    else:
        it = al_at(iv, i)
        nm = al_at(it, 0)
        ins_v = al_at(insts_v, i)
        o2i = al_at(o2i_v, i)
        ni = al_len(ins_v)
        sts = ([None] * ni)
        r0 = (xav_fp_prop_edge(0, [0, {}, {}, 0], sts, None) if (ni > 0) else cons(sts, None))
        r1 = xav_fp_seed_entries(nm, al_map_get_or(ent_m, nm, None), o2i, head(r0), tail(r0))
        if (not al_equal(al_at(r1, 0), "")):
            return [al_at(r1, 0), states_v, p0]
        else:
            sts1 = xav_fp_guard_wl(al_at(r1, 2), ins_v, ni, o2i, al_at(r1, 1), g_fma, g_f16, g_s41, g_512, call_ok_m)
            hw_avx2 = (xav_fp_hw_avx2_stub_p(nm) if al_eq(al_at(it, 1), sym("stub")) else None)
            fr = xav_fp_check_item_fpx(ins_v, sts1, 0, ni, nm, None, hw_avx2)
            if (not al_equal(al_at(fr, 0), "")):
                return [al_at(fr, 0), states_v, p0]
            else:
                return xav_fp_run_guards(iv, al_wrap((i + 1)), n, insts_v, o2i_v, ent_m, g_fma, g_f16, g_s41, g_512, call_ok_m, vec_set(states_v, i, sts1), (map_put(p0, nm, True) if (al_truthy(al_at(fr, 1)) and (not al_truthy(hw_avx2))) else p0))

# Collect all root names from `(roots (core ...) (err ...) (static ...))` into a map.
# local
def xav_fp_roots_map(rcl: Any, m: dict[Any, Any]) -> dict[Any, Any]:
    if (not pairp(rcl)):
        return m
    else:
        g = head(rcl)
        return xav_fp_roots_map(tail(rcl), (xav_fp_put_list(tail(g), m) if pairp(g) else m))

# Check that every authoritative root in `xs` is present in `roots-m` and in `iset`.
# local
def xav_fp_check_auth_roots(xs: list[Any], roots_m: dict[Any, Any], iset: dict[Any, Any], kind: str) -> str:
    if (xs is None):
        return ""
    elif (not (head(xs) in roots_m)):
        return ("rt-air-v1 missing authoritative " + kind + " root: " + head(xs))
    elif (not (head(xs) in iset)):
        return ("closure mismatch: authoritative " + kind + " root missing from items: " + head(xs))
    else:
        return xav_fp_check_auth_roots(tail(xs), roots_m, iset, kind)

# Verify all listed roots exist in `iset` and cover authoritative `core-roots` and `err-roots`.
# local
def xav_fp_check_roots_all(roots_m: dict[Any, Any], core_r: list[Any], err_r: list[Any], iset: dict[Any, Any]) -> str:
    e1 = xav_fp_check_auth_roots(core_r, roots_m, iset, "core")
    if (not al_equal(e1, "")):
        return e1
    else:
        e2 = xav_fp_check_auth_roots(err_r, roots_m, iset, "err")
        if (not al_equal(e2, "")):
            return e2
        else:
            return xav_fp_check_roots_loop(map_keys(roots_m), iset)

# Verify every listed root exists in the tiled image.
# local
def xav_fp_check_roots_loop(ks: list[Any], iset: dict[Any, Any]) -> str:
    if (ks is None):
        return ""
    elif (head(ks) in iset):
        return xav_fp_check_roots_loop(tail(ks), iset)
    else:
        return ("closure mismatch: root missing from rt-air-v1 items: " + head(ks))

# Verify a parsed `(xa-air-mir-dump ... (rt-air-v1 ...))` form against linked `elf` bytes using trusted grounding.
# !caps: (!fs !exec)
def xav_fpre_verify_image_form(elf: str, form0, comp: str, td: str) -> str:
    lay = xav_elf_image_layout(elf)
    text_end = al_at(lay, 0)
    data_off = al_at(lay, 1)
    data_filesz = al_at(lay, 2)
    data_memsz = al_at(lay, 3)
    entry = al_at(lay, 4)
    vbase = 4194304
    dv = al_wrap((vbase + data_off))
    rw_end = al_wrap((dv + data_memsz))
    if al_num_eq(text_end, 0):
        return "unsupported linked image layout"
    elif (not (pairp(form0) and
        al_num_eq(xav_list_len(form0), 6) and
        pairp(nth(5, form0)) and
        al_eq(head(nth(5, form0)), sym("rt-air-v1")))):
        return "linked-image verification requires an x86-64 MIR dump with (rt-air-v1 ...)"
    else:
        rtv = tail(nth(5, form0))
        items_cl = xav_fp_clause(rtv, sym("items"))
        dargs_cl = xav_fp_clause(rtv, sym("data-args"))
        iargs_cl = xav_fp_clause(rtv, sym("init-args"))
        dobjs_cl = xav_fp_clause(rtv, sym("data-objs"))
        drefs_cl = xav_fp_clause(rtv, sym("drefs"))
        roots_cl = xav_fp_clause(rtv, sym("roots"))
        pi = xav_fp_parse_items(items_cl, elf, vbase, text_end, al_wrap((vbase + 192)), {}, None)
        if (not al_equal(al_at(pi, 0), "")):
            return al_at(pi, 0)
        else:
            iv = al_at(pi, 1)
            niv = al_len(iv)
            start_it = xav_fp_find_item(iv, 0, niv, entry)
            if ((start_it is None) or
                (not al_eq(al_at(start_it, 1), sym("stub"))) or
                (not al_num_eq(al_at(start_it, 2), entry))):
                return "ELF e_entry does not match _start stub start"
            else:
                sdr = xav_fp_decode_item_loop(elf, al_wrap((al_at(start_it, 2) - vbase)), al_wrap((al_at(start_it, 3) - vbase)), vbase, 0, {}, None)
                if (not al_equal(al_at(sdr, 0), "")):
                    return ("_start decode failed: " + al_at(sdr, 0))
                else:
                    det_it = xav_fp_find_det_from_start(al_at(sdr, 1), 0, al_len(al_at(sdr, 1)), iv, niv, elf, vbase)
                    if (det_it is None):
                        return "missing canonical m4b_detect_cpu_features stub reached from _start"
                    else:
                        dr = xav_fp_check_detector(elf, vbase, data_off, dv, data_filesz, data_memsz, iv, niv, det_it)
                        if (not al_equal(al_at(dr, 0), "")):
                            return al_at(dr, 0)
                        else:
                            return xav_fpre_verify_image_body(elf, form0, comp, td, iv, niv, vbase, text_end, data_off, dv, data_filesz, data_memsz, rw_end, det_it, al_at(dr, 1), al_at(dr, 2), al_at(dr, 3), al_at(dr, 4), dargs_cl, iargs_cl, dobjs_cl, drefs_cl, roots_cl)

# Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
# local
def xav_fp_mir_max_ngc(insts: list[Any], mx: int) -> int:
    if (insts is None):
        return mx
    else:
        ins = head(insts)
        if (pairp(ins) and
            al_num_eq(head(ins), 142) and
            al_num_eq(nth(1, ins), 5) and
            al_num_eq(nth(2, ins), -8) and
            al_truthy(fixnump(nth(3, ins)))):
            return xav_fp_mir_max_ngc(tail(insts), (nth(3, ins) if (nth(3, ins) > mx) else mx))
        else:
            return xav_fp_mir_max_ngc(tail(insts), mx)

# Normalize `-O2` `meta-ngc` on USER-MIR entries when omitted (`0`) in older dumps, preserving optional `(ev 1 ...)` evidence.
# local
def xav_fp_norm_mir_fns(fns: list[Any], o2_p: bool, acc: list[Any]) -> list[Any]:
    if (fns is None):
        return reverse(acc)
    else:
        fe = head(fns)
        flen = xav_list_len(fe)
        ngc0 = nth(1, fe)
        ngc = (
            xav_fp_mir_max_ngc(nth(4, fe), 0)
            if (al_truthy(o2_p) and al_truthy(fixnump(ngc0)) and al_num_eq(ngc0, 0))
            else ngc0
        )
        jts = (nth(5, fe) if (flen >= 6) else None)
        nfe = (
            [nth(0, fe), ngc, nth(2, fe), nth(3, fe), nth(4, fe), jts, nth(6, fe)]
            if (flen >= 7)
            else [nth(0, fe), ngc, nth(2, fe), nth(3, fe), nth(4, fe), jts]
        )
        return xav_fp_norm_mir_fns(tail(fns), o2_p, cons(nfe, acc))

# Verify AIR-H, AIR-L (unprivileged), and post-RA USER-MIR before byte binding.
# local
def xav_fp_verify_user_ir(form0) -> str:
    o2_p = al_equal(nth(1, form0), "air-m4b-o2")
    mir_fns = xav_fp_norm_mir_fns(nth(4, form0), o2_p, None)
    form5 = [head(form0), nth(1, form0), nth(2, form0), nth(3, form0), mir_fns]
    ok, msg, _af, _mf, _mi = xav_verify_air_form_rt(form5, xav_make_rt_tables_image())
    if al_truthy(ok):
        return ""
    else:
        return ("USER AIR/MIR verification failed: " + msg)

# Check all trusted grounding invariants: data-objs, runtime file-backed data bytes, stub prefix pin,
# template-backed `rt` item bytes, and re-encoded `user` item bytes.
# local
def xav_fp_check_grounding_all(elf: str, iv: list[Any], niv: int, vbase: int, text_end: int, data_off: int, dv: int, data_filesz: int, rw_end: int, g_fma: int, g_f16: int, g_sha: int, dobjs_cl, dm: dict[Any, Any], dranges: list[Any], g: list[Any]) -> str:
    fb_end = al_wrap((dv + data_filesz))
    rtdsz = nth(1, g)
    rt_bss_sz = nth(2, g)
    e1 = xav_fp_check_grounded_dobjs(dobjs_cl, dm, dv, fb_end, rw_end, nth(0, g), rtdsz, rt_bss_sz, nth(3, g), g_fma, g_f16, g_sha)
    e2 = (
        xav_fp_check_rt_fb_bytes(elf, data_off, data_filesz, rtdsz, nth(8, g))
        if al_equal(e1, "")
        else e1
    )
    e3 = (
        xav_fp_check_stub_pin(iv, niv, elf, vbase, text_end, nth(9, g), nth(11, g))
        if al_equal(e2, "")
        else e2
    )
    e4 = (
        xav_fp_check_rt_reenc(iv, 0, niv, elf, vbase, xav_fp_rt_reenc_map(nth(10, g), {}), al_wrap((dv + rtdsz)), al_wrap((rw_end - rt_bss_sz)), dranges)
        if al_equal(e3, "")
        else e3
    )
    if al_equal(e4, ""):
        return xav_fp_check_user_reenc(iv, 0, niv, elf, vbase, xav_fp_reenc_map(nth(7, g), {}))
    else:
        return e4

# Second half of `xav-fpre-verify-image-form`: full AIR/MIR verify, trusted grounding, data-objs, rt/stub/user byte pins.
# local
# !caps: (!fs !exec)
def xav_fpre_verify_image_body(elf: str, form0, comp: str, td: str, iv: list[Any], niv: int, vbase: int, text_end: int, data_off: int, dv: int, data_filesz: int, data_memsz: int, rw_end: int, det_it: list[Any], g_fma: int, g_f16: int, g_sha: int, sse_st: int, dargs_cl, iargs_cl, dobjs_cl, drefs_cl, roots_cl) -> str:
    iset = xav_fp_item_name_set(iv, 0, niv, {})
    do = xav_fp_parse_data_objs(dobjs_cl, dv, rw_end, dv, iset, {}, None)
    uf = xav_fp_extract_ufns(nth(4, form0), None)
    ir_err = (xav_fp_verify_user_ir(form0) if (al_equal(al_at(do, 0), "") and al_truthy(head(uf))) else "")
    if (not al_equal(al_at(do, 0), "")):
        return al_at(do, 0)
    elif (not (pairp(dargs_cl) and al_num_eq(xav_list_len(dargs_cl), 2))):
        return "missing or malformed data-args clause"
    elif (not (pairp(iargs_cl) and al_num_eq(xav_list_len(iargs_cl), 7))):
        return "missing or malformed init-args clause"
    elif (not al_truthy(head(uf))):
        return "malformed or raw-byte USER-MIR function entry"
    elif (not al_equal(ir_err, "")):
        return ir_err
    else:
        o2_p = al_equal(nth(1, form0), "air-m4b-o2")
        cli_main_p = al_bool((not al_truthy(xav_fp_has_stub_p(iv, 0, niv, "m4b_run_cli_call"))))
        rt_items = xav_fp_collect_rt_items(iv, 0, niv, None)
        gr = xav_fp_run_grounding(comp, td, nth(0, dargs_cl), nth(1, dargs_cl), dv, vbase, xav_fp_collect_lbl_pairs(iv, 0, niv, dobjs_cl, None), tail(uf), rt_items, o2_p, cli_main_p, iargs_cl)
        if (not al_truthy(head(gr))):
            return tail(gr)
        else:
            g = tail(gr)
            gerr = xav_fp_check_grounding_all(elf, iv, niv, vbase, text_end, data_off, dv, data_filesz, rw_end, g_fma, g_f16, g_sha, dobjs_cl, al_at(do, 1), al_at(do, 2), g)
            if (not al_equal(gerr, "")):
                return gerr
            else:
                s41_o = (al_at(do, 1)).get("rt_has_sse41")
                a512_o = (al_at(do, 1)).get("rt_has_avx512vl_dq")
                return xav_fpre_verify_image_tail(elf, form0, iv, niv, vbase, text_end, data_off, dv, data_filesz, rw_end, det_it, g_fma, g_f16, (head(s41_o) if pairp(s41_o) else 0), (head(a512_o) if pairp(a512_o) else 0), sse_st, al_at(do, 2), drefs_cl, roots_cl, nth(4, g), nth(5, g), xav_fp_put_list(nth(6, g), {}))

# Final stage of linked-image verification: `drefs = S`, full item decode/T1-T3, roots, guard dataflow, and rules (a)-(d).
# local
def xav_fpre_verify_image_tail(elf: str, form0, iv: list[Any], niv: int, vbase: int, text_end: int, data_off: int, dv: int, data_filesz: int, rw_end: int, det_it: list[Any], g_fma: int, g_f16: int, g_s41: int, g_512: int, sse_st: int, dranges: list[Any], drefs_cl, roots_cl, core_r: list[Any], err_r: list[Any], fpre_m: dict[Any, Any]) -> str:
    sr = xav_fp_scan_s_loop(elf, data_off, dv, 0, (data_filesz & -8), iv, niv, vbase, text_end, g_fma, g_f16, g_s41, g_512, None)
    if (not al_equal(al_at(sr, 0), "")):
        return al_at(sr, 0)
    else:
        scan_s = al_at(sr, 1)
        if (not al_equal(drefs_cl, scan_s)):
            return "recorded drefs differ from authoritative image data-word scan S"
        else:
            det_st = al_at(det_it, 2)
            det_en = al_at(det_it, 3)
            se = xav_fp_s_entries(scan_s, iv, niv, det_st, det_en, {})
            if (not al_equal(al_at(se, 0), "")):
                return al_at(se, 0)
            else:
                air_l = nth(3, form0)
                air_m = (xav_fp_index_air_fns(tail(tail(air_l)), {}) if (pairp(air_l) and pairp(tail(air_l))) else {})
                ulbl = xav_fp_user_lbl_map(iv, 0, niv, {})
                iset = xav_fp_item_name_set(iv, 0, niv, {})
                da = xav_fp_decode_all(iv, 0, niv, elf, vbase, text_end, dv, rw_end, det_st, det_en, sse_st, g_fma, g_f16, g_s41, g_512, dranges, air_m, ulbl, iset, ([[]] * niv), ([{}] * niv), ([None] * niv), ([None] * niv), al_at(se, 1))
                if (not al_equal(al_at(da, 0), "")):
                    return al_at(da, 0)
                else:
                    roots_m = xav_fp_roots_map(roots_cl, {})
                    re = (
                        "rt-air-v1 roots list is empty"
                        if al_num_eq(al_len(roots_m), 0)
                        else xav_fp_check_roots_all(roots_m, core_r, err_r, iset)
                    )
                    if (not al_equal(re, "")):
                        return re
                    else:
                        call_ok_m = xav_fp_call_ok_map(iv, 0, niv, {})
                        gr = xav_fp_run_guards(iv, 0, niv, al_at(da, 1), al_at(da, 2), al_at(da, 5), g_fma, g_f16, g_s41, g_512, call_ok_m, ([[]] * niv), {})
                        if (not al_equal(al_at(gr, 0), "")):
                            return al_at(gr, 0)
                        else:
                            pp = xav_fp_close_pprime(iv, al_at(da, 1), al_at(da, 3), al_at(da, 4), al_at(da, 2), al_at(gr, 1), elf, vbase, al_at(gr, 2), 0, niv, None)
                            return xav_fp_check_rules(iv, al_at(da, 3), al_at(da, 4), pp, scan_s, roots_m, fpre_m, 0, niv)

# Verify a linked x86-64 ELF at `elf-path` against its `(rt-air-v1 ...)` dump at `mir-path`; return "" on PASS.
# !caps: (!fs !exec !try)
def xav_fpre_verify_image_files(elf_path: str, mir_path: str, comp: str, td: str) -> str:
    r = xa_try(
        (lambda : (
            lambda forms:
                (
                    xav_fpre_verify_image_form(read_file(elf_path), head(forms), comp, td)
                    if (pairp(forms) and (tail(forms) is None))
                    else "expected exactly one MIR dump form"
                )
        )(parse_lisp(read_file(mir_path))))
    )
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return ("linked-image verification error: " + str(al_at(r, 1)))

# Encode a list of byte integers into a raw byte string for synthetic decoder unit tests.
# local
def xav_fp_u_bytes(bs: list[Any], acc: list[Any]) -> str:
    if (bs is None):
        return bytes_concat(reverse(acc))
    else:
        return xav_fp_u_bytes(tail(bs), cons(bytes_byte(head(bs)), acc))

# Encode 32-bit little-endian relative displacement `tgt - frm-next`.
# local
def xav_fp_u_rel32(frm_next: int, tgt: int) -> str:
    return bytes_u32((al_wrap((tgt - frm_next)) & 4294967295))

# Repeat byte `b` `n` times (used to build a synthetic 1024-byte ELF prefix).
# local
def xav_fp_u_rep(b: int, n: int, acc: list[Any]) -> str:
    if (n <= 0):
        return bytes_concat(acc)
    else:
        return xav_fp_u_rep(b, al_wrap((n - 1)), cons(bytes_byte(b), acc))

# Run decoder, item-instruction check, code-pointer check, and guard dataflow directly on raw bytes `raw`
# (unmasked by rt-template or stub byte pins). Returns `(err . unguarded-fma-p)`.
# local
def xav_fp_u_eval(nm: str, kd: Any, raw: str) -> tuple[str, bool]:
    vbase = 4194304
    text_end = 4096
    dv = 4198400
    rw_end = 4202496
    g_fma = 4198464
    g_f16 = 4198472
    g_s41 = 4198480
    g_512 = 4198488
    det_st = 4194560
    det_en = 4195087
    sse_st = 4195100
    st = 4195328
    en = al_wrap((st + al_len(raw)))
    elf = (xav_fp_u_rep(0, 1024, None) + raw)
    it = [nm, kd, st, en, None, "", None]
    iv = [
        ["m4b_detect_cpu_features", sym("stub"), det_st, det_en, None, "", None],
        it,
        ["xfn_target", sym("user"), 4196352, 4196416, "target", "", None]
    ]
    dranges = [
        cons(g_fma, al_wrap((g_fma + 8))),
        cons(g_f16, al_wrap((g_f16 + 8))),
        cons(g_s41, al_wrap((g_s41 + 8))),
        cons(g_512, al_wrap((g_512 + 8)))
    ]
    dr = xav_fp_decode_item_loop(elf, 1024, al_wrap((1024 + al_len(raw))), vbase, 0, {}, None)
    if (not al_equal(al_at(dr, 0), "")):
        return cons(al_at(dr, 0), None)
    else:
        ins_v = al_at(dr, 1)
        o2i = al_at(dr, 2)
        cr = xav_fp_check_item_insts(ins_v, o2i, 0, al_len(ins_v), it, iv, 3, det_st, det_en, sse_st, vbase, text_end, dv, rw_end, g_fma, g_f16, g_s41, g_512, dranges, None, None, None)
        if (not al_equal(al_at(cr, 0), "")):
            return cons(al_at(cr, 0), None)
        else:
            cpe = xav_fp_check_code_ptr_arith(nm, kd, ins_v, o2i, vbase, text_end)
            if (not al_equal(cpe, "")):
                return cons(cpe, None)
            else:
                call_ok_m = xav_fp_call_ok_map(iv, 0, 3, {})
                gr = xav_fp_run_guards([it], 0, 1, [ins_v], [o2i], {}, g_fma, g_f16, g_s41, g_512, call_ok_m, [[]], {})
                if (not al_equal(al_at(gr, 0), "")):
                    return cons(al_at(gr, 0), None)
                else:
                    return cons("", al_bool((nm in al_at(gr, 2))))

# Assert a direct decoder unit case produces an error containing `want` (or `"GUARDED"`/`"UNGUARDED"` FMA status).
# local
def xav_fp_u_expect(tag: str, nm: str, kd: Any, raw: str, want: str) -> str:
    r = xav_fp_u_eval(nm, kd, raw)
    if al_equal(want, "GUARDED"):
        if (al_equal(head(r), "") and (not al_truthy(tail(r)))):
            return ""
        else:
            return ("fpre unit " + tag + ": expected guarded FMA, got " + str(r))
    elif al_equal(want, "UNGUARDED"):
        if (al_equal(head(r), "") and al_truthy(tail(r))):
            return ""
        else:
            return ("fpre unit " + tag + ": expected unguarded FMA, got " + head(r))
    elif ((not al_equal(head(r), "")) and (string_find(head(r), want, 0) >= 0)):
        return ""
    else:
        return ("fpre unit " + tag + ": expected '" + want + "', got '" + head(r) + "'")

# Build direct-call spill-slot preservation and kill unit cases (unmasked by byte pins).
# local
def xav_fp_u_call_cases(st: int, g_fma: int, tgt: int, fma_ret: str) -> list[Any]:
    ld_r11 = (xav_fp_u_bytes([76, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 7)), g_fma))
    sp_neg = xav_fp_u_bytes([76, 137, 93, 240], None)
    rl_neg = xav_fp_u_bytes([76, 139, 93, 240, 77, 133, 219, 117, 1, 195], None)
    sp_pos = xav_fp_u_bytes([76, 137, 93, 16], None)
    rl_pos = xav_fp_u_bytes([76, 139, 93, 16, 77, 133, 219, 117, 1, 195], None)
    c_dcall = (ld_r11 + sp_neg + bytes_byte(232) + xav_fp_u_rel32(al_wrap((st + 16)), tgt) + rl_neg + fma_ret)
    c_icall = (ld_r11 + sp_neg + xav_fp_u_bytes([255, 208], None) + rl_neg + fma_ret)
    c_rspw = (ld_r11 + sp_neg + xav_fp_u_bytes([72, 131, 196, 16, 232], None) + xav_fp_u_rel32(al_wrap((st + 20)), tgt) + rl_neg + fma_ret)
    c_pop = (ld_r11 + sp_neg + xav_fp_u_bytes([91, 232], None) + xav_fp_u_rel32(al_wrap((st + 17)), tgt) + rl_neg + fma_ret)
    c_pos = (ld_r11 + sp_pos + bytes_byte(232) + xav_fp_u_rel32(al_wrap((st + 16)), tgt) + rl_pos + fma_ret)
    return [
        ["dcall-spill-ok", "xfn_u", sym("user"), c_dcall, "GUARDED"],
        ["icall-kills-spill", "xfn_u", sym("user"), c_icall, "UNGUARDED"],
        ["rspw-kills-spill", "xfn_u", sym("user"), c_rspw, "UNGUARDED"],
        ["pop-kills-spill", "xfn_u", sym("user"), c_pop, "UNGUARDED"],
        ["pos-slot-kills-spill", "xfn_u", sym("user"), c_pos, "UNGUARDED"]
    ]

# Run all direct decoder, code-pointer, and guard-dataflow unit tests; return "" on PASS.
def xav_fpre_decoder_unit_tests() -> str:
    st = 4195328
    g_fma = 4198464
    g_f16 = 4198472
    g_s41 = 4198480
    g_512 = 4198488
    det_st = 4194560
    tgt = 4196352
    fma_ret = xav_fp_u_bytes([196, 226, 241, 184, 194, 195], None)
    s41_ret = xav_fp_u_bytes([102, 15, 58, 11, 192, 9, 195], None)
    vpmullq_ret = xav_fp_u_bytes([98, 242, 245, 40, 64, 194, 195], None)
    vprolq_ret = xav_fp_u_bytes([98, 241, 253, 40, 114, 201, 7, 195], None)
    tail_r11 = (xav_fp_u_bytes([77, 133, 219, 117, 1, 195], None) + fma_ret)
    tail_rbx = (xav_fp_u_bytes([72, 133, 219, 117, 1, 195], None) + fma_ret)
    c_ptra = (xav_fp_u_bytes([72, 141, 5], None) + xav_fp_u_rel32(al_wrap((st + 7)), tgt) + xav_fp_u_bytes([72, 131, 192, 40, 255, 224], None))
    c_deta = (xav_fp_u_bytes([72, 141, 5], None) + xav_fp_u_rel32(al_wrap((st + 7)), det_st) + xav_fp_u_bytes([72, 131, 192, 64, 255, 208, 195], None))
    c_stk = (xav_fp_u_bytes([72, 141, 5], None) + xav_fp_u_rel32(al_wrap((st + 7)), tgt) + xav_fp_u_bytes([72, 137, 68, 36, 248, 72, 139, 76, 36, 248, 72, 131, 193, 40, 81, 195], None))
    c_pret = (xav_fp_u_bytes([72, 141, 5], None) + xav_fp_u_rel32(al_wrap((st + 7)), tgt) + xav_fp_u_bytes([80, 89, 72, 131, 193, 40, 81, 195], None))
    c_dret = (xav_fp_u_bytes([72, 141, 5], None) + xav_fp_u_rel32(al_wrap((st + 7)), det_st) + xav_fp_u_bytes([80, 89, 72, 131, 193, 64, 81, 195], None))
    c_iret = (bytes_byte(104) + bytes_u32(tgt) + bytes_byte(195))
    c_fsl = (xav_fp_u_bytes([100, 76, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 8)), g_fma) + tail_r11)
    c_gsl = (xav_fp_u_bytes([101, 76, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 8)), g_fma) + tail_r11)
    c_fsc = (xav_fp_u_bytes([100, 72, 131, 61], None) + xav_fp_u_rel32(al_wrap((st + 9)), g_fma) + xav_fp_u_bytes([0, 117, 1, 195], None) + fma_ret)
    c_hb1 = (xav_fp_u_bytes([72, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 7)), g_fma) + xav_fp_u_bytes([183, 1], None) + tail_rbx)
    c_hb2 = (xav_fp_u_bytes([72, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 7)), g_fma) + xav_fp_u_bytes([128, 199, 1], None) + tail_rbx)
    c_s41_ok = (xav_fp_u_bytes([76, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 7)), g_s41) + xav_fp_u_bytes([77, 133, 219, 117, 1, 195], None) + s41_ret)
    c_s41_bad = (xav_fp_u_bytes([76, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 7)), g_f16) + xav_fp_u_bytes([77, 133, 219, 117, 1, 195], None) + s41_ret)
    c_512_ok = (xav_fp_u_bytes([76, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 7)), g_512) + xav_fp_u_bytes([77, 133, 219, 117, 1, 195, 98, 242, 245, 40, 64, 194], None) + vprolq_ret)
    c_512_bad = (xav_fp_u_bytes([76, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 7)), g_fma) + xav_fp_u_bytes([77, 133, 219, 117, 1, 195], None) + vpmullq_ret)
    cases = [
        ["ptrarith", "xa_init_program", sym("stub"), c_ptra, "code-pointer arithmetic"],
        ["detarith", "xa_init_program", sym("stub"), c_deta, "code-pointer arithmetic"],
        ["stk", "xa_init_program", sym("stub"), c_stk, "code-pointer"],
        ["pushret", "xa_init_program", sym("stub"), c_pret, "code-pointer pushed to stack"],
        ["detret", "xa_init_program", sym("stub"), c_dret, "code-pointer pushed to stack"],
        ["immret", "xa_init_program", sym("stub"), c_iret, "code-pointer immediate pushed to stack"],
        ["fsload", "xa_init_program", sym("stub"), c_fsl, "forbidden RIP-relative access to guard flag"],
        ["gsload", "xa_init_program", sym("stub"), c_gsl, "forbidden RIP-relative access to guard flag"],
        ["fscmp", "xa_init_program", sym("stub"), c_fsc, "forbidden RIP-relative access to guard flag"],
        ["fma-stub", "xa_init_program", sym("stub"), fma_ret, "contains forbidden FMA/F16C instruction"],
        ["sse41-stub", "xa_init_program", sym("stub"), s41_ret, "contains forbidden FMA/F16C instruction"],
        ["sse41-roundsd-unguarded", "xfn_u", sym("user"), s41_ret, "unguarded SSE4.1 roundsd instruction"],
        [
            "sse41-roundsd-wrong-flag",
            "xfn_u",
            sym("user"),
            c_s41_bad,
            "unguarded SSE4.1 roundsd instruction"
        ],
        ["sse41-roundsd-guarded", "xfn_u", sym("user"), c_s41_ok, "GUARDED"],
        [
            "avx512-stub",
            "xa_init_program",
            sym("stub"),
            vpmullq_ret,
            "contains forbidden FMA/F16C instruction"
        ],
        [
            "avx512-vpmullq-unguarded",
            "xfn_u",
            sym("user"),
            vpmullq_ret,
            "unguarded AVX-512 EVEX instruction"
        ],
        ["avx512-vprolq-unguarded", "xfn_u", sym("user"), vprolq_ret, "unguarded AVX-512 EVEX instruction"],
        ["avx512-vpmullq-wrong-flag", "xfn_u", sym("user"), c_512_bad, "unguarded AVX-512 EVEX instruction"],
        ["avx512-vpmullq-vprolq-guarded", "xfn_u", sym("user"), c_512_ok, "GUARDED"],
        [
            "avx2-vpaddq-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes([197, 245, 212, 194, 195], None),
            "UNGUARDED"
        ],
        [
            "avx2-vpxor-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes([196, 225, 117, 239, 194, 195], None),
            "UNGUARDED"
        ],
        [
            "avx2-vmovdqu-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes([196, 225, 126, 111, 193, 195], None),
            "UNGUARDED"
        ],
        [
            "avx2-vpsubq-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes([196, 225, 117, 251, 194, 195], None),
            "UNGUARDED"
        ],
        [
            "avx-vmovq-unguarded",
            "xfn_u",
            sym("user"),
            xav_fp_u_bytes([196, 225, 249, 110, 192, 195], None),
            "UNGUARDED"
        ],
        [
            "avx2-vpaddq-guarded",
            "xfn_u",
            sym("user"),
            (xav_fp_u_bytes([76, 139, 29], None) + xav_fp_u_rel32(al_wrap((st + 7)), g_fma) + xav_fp_u_bytes([77, 133, 219, 117, 1, 195, 197, 245, 212, 194, 195], None)),
            "GUARDED"
        ],
        ["highbyte", "rt_unit", sym("rt"), c_hb1, "UNGUARDED"],
        ["highbyte2", "rt_unit", sym("rt"), c_hb2, "UNGUARDED"]
    ]
    e1 = xav_fp_u_run_cases(cases)
    if al_equal(e1, ""):
        return xav_fp_u_run_cases(xav_fp_u_call_cases(st, g_fma, tgt, fma_ret))
    else:
        return e1

# Run a list of `(tag nm kd raw want)` direct decoder unit cases; return "" on all-pass or first failure message.
# local
def xav_fp_u_run_cases(cs: list[Any]) -> str:
    if (cs is None):
        return ""
    else:
        c = head(cs)
        e = xav_fp_u_expect(nth(0, c), nth(1, c), nth(2, c), nth(3, c), nth(4, c))
        if al_equal(e, ""):
            return xav_fp_u_run_cases(tail(cs))
        else:
            return e

