# [Alien pure view (python) | 191 fns, 0 structs | 4 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Initial virtual heap bump pointer (0x10000000) above the raw data segment.
def xaire_hp_init() -> int:
    return 268435456

# Initializes the simulated Thread Context map with nursery bounds, caps-mask, and virtual stack pointer.
def xaire_tc_init() -> XaaeMemMap:
    tc = {}
    tc_2 = map_put(tc, 0, 0)
    tc_3 = map_put(tc_2, 16, 268435456)
    tc_4 = map_put(tc_3, 24, 268500992)
    tc_5 = map_put(tc_4, 32, 65536)
    tc_6 = map_put(tc_5, 200, 0)
    tc_7 = map_put(tc_6, 208, 0)
    tc_8 = map_put(tc_7, 216, 0)
    tc_9 = map_put(tc_8, 496, 1023)
    tc_10 = map_put(tc_9, 65496, 0)
    tc_11 = map_put(tc_10, -1, 268500992)
    tc_12 = map_put(tc_11, -2, 536870912)
    return tc_12

# Encodes a runtime value into its 64-bit tagged Alien machine word representation (nil=7, t=19, fixnum<<3, href|tag).
def xaire_val_to_word64(v):
    if al_truthy(xaire_tag_head_p(v, sym("xaire-href"))):
        return xaire_uwrap((nth(1, v) + nth(2, v)), 64)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-ptr"))):
        return nth(1, v)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-i64"))):
        return xaire_uwrap(nth(1, v), 64)
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-f64"))):
        return xaire_f64_to_bits(nth(1, v))
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-b1"))):
        if al_truthy(nth(1, v)):
            return 1
        else:
            return 0
    elif (v is None):
        return 7
    elif al_eq(v, True):
        return 19
    elif al_truthy(xaire_fixnum_p(v)):
        return xaire_uwrap((v * 8), 64)
    elif f64p(v):
        return xaire_f64_to_bits(v)
    else:
        return 0

# Decodes a 64-bit tagged Alien machine word back into nil, t, a signed fixnum, or a tagged heap href.
def xaire_word64_to_val(u64):
    tg = (u64 % 8)
    if al_num_eq(u64, 7):
        return None
    elif al_num_eq(u64, 19):
        return True
    elif al_num_eq(tg, 0):
        return al_div(xaire_i64_wrap(u64), 8)
    else:
        return xaire_mk_href((u64 - tg), tg)

# Decode as a signed word, then arithmetically shift past the three tag bits.
# This also discards nonzero tag bits on inputs that were not already aligned.
def xaire_fix_word_to_val(w):
    n = xaire_i64_wrap(w)
    if al_truthy(xaire_fixnum_p(n)):
        return (n >> 3)
    else:
        return al_div(n, 8)

# Extracts a 64-bit unsigned integer from a virtual-memory word cell (wraw, wval, or bare int).
def xaire_word_as_u64(w):
    if (w is None):
        return 0
    elif al_truthy(xaire_tag_head_p(w, sym("wraw"))):
        return nth(1, w)
    elif al_truthy(xaire_tag_head_p(w, sym("wval"))):
        return xaire_val_to_word64(nth(1, w))
    elif numberp(w):
        return xaire_uwrap(w, 64)
    else:
        return 0

# Extracts a boxed runtime value from a virtual-memory word cell, preserving host objects stored as wval.
def xaire_word_as_val(w):
    if (w is None):
        return None
    elif al_truthy(xaire_tag_head_p(w, sym("wval"))):
        return nth(1, w)
    elif al_truthy(xaire_tag_head_p(w, sym("wraw"))):
        return xaire_word64_to_val(nth(1, w))
    elif numberp(w):
        return xaire_word64_to_val(xaire_uwrap(w, 64))
    else:
        return w

# Reads a single byte from an arbitrary byte address inside the 8-byte-aligned word memory map.
def xaire_read_byte(mem: XaaeMemMap, addr: Any) -> int:
    off = (addr % 8)
    waddr = (addr - off)
    u = xaire_word_as_u64(mem.get(waddr))
    return (al_div(u, xaire_pow2((off * 8))) % 256)

# Updates a single byte inside an 8-byte word cell, converting the touched word into raw wraw bits.
def xaire_write_byte(mem: XaaeMemMap, addr: Any, b: Any) -> XaaeMemMap:
    off = (addr % 8)
    waddr = (addr - off)
    u = xaire_word_as_u64(mem.get(waddr))
    sh = xaire_pow2((off * 8))
    oldb = (al_div(u, sh) % 256)
    nu = ((u - (oldb * sh)) + ((b % 256) * sh))
    return map_put(mem, waddr, [sym("wraw"), nu])

# Tail-recursively reads n little-endian bytes from virtual memory into an unsigned integer.
def xaire_read_bytes_le_loop(mem: XaaeMemMap, addr: Any, i: int, n: int, acc: Any):
    if (i >= n):
        return acc
    else:
        b = xaire_read_byte(mem, (addr + i))
        return xaire_read_bytes_le_loop(mem, addr, al_wrap((i + 1)), n, (acc + (b * xaire_pow2((i * 8)))))

# Tail-recursively writes the low n little-endian bytes of an unsigned integer into virtual memory.
def xaire_write_bytes_le_loop(mem: XaaeMemMap, addr: Any, u: Any, i: int, n: int) -> XaaeMemMap:
    if (i >= n):
        return mem
    else:
        return xaire_write_bytes_le_loop(xaire_write_byte(mem, (addr + i), (u % 256)), addr, al_div(u, 256), al_wrap((i + 1)), n)

# Loads a typed AIR value (val, ptr, f64, f32, b1, i64..i8) from virtual memory, preserving wval on aligned val loads.
def xaire_mem_load(mem: XaaeMemMap, addr: Any, ty: Any):
    if (al_equal(ty, "val") and al_num_eq((addr % 8), 0)):
        return xaire_word_as_val(mem.get(addr))
    elif al_equal(ty, "val"):
        return xaire_word64_to_val(xaire_read_bytes_le_loop(mem, addr, 0, 8, 0))
    elif al_equal(ty, "ptr"):
        u = (
            xaire_word_as_u64(mem.get(addr))
            if al_num_eq((addr % 8), 0)
            else xaire_read_bytes_le_loop(mem, addr, 0, 8, 0)
        )
        return xaire_mk_ptr(u)
    elif al_equal(ty, "f64"):
        u = (
            xaire_word_as_u64(mem.get(addr))
            if al_num_eq((addr % 8), 0)
            else xaire_read_bytes_le_loop(mem, addr, 0, 8, 0)
        )
        return xaire_mk_f64(xaire_bits_to_f64(u))
    elif al_equal(ty, "f32"):
        u = xaire_read_bytes_le_loop(mem, addr, 0, 4, 0)
        return xaire_mk_f64(xaire_bits32_to_f64(u))
    elif al_equal(ty, "b1"):
        b = xaire_read_byte(mem, addr)
        return xaire_mk_b1(al_bool((not al_num_eq(b, 0))))
    elif al_equal(ty, "i64"):
        u = (
            xaire_word_as_u64(mem.get(addr))
            if al_num_eq((addr % 8), 0)
            else xaire_read_bytes_le_loop(mem, addr, 0, 8, 0)
        )
        return xaire_mk_i64(u)
    elif (al_equal(ty, "i32") or al_equal(ty, "i16") or al_equal(ty, "i8")):
        w = xaire_type_bits(ty)
        nb = al_div(w, 8)
        u = xaire_read_bytes_le_loop(mem, addr, 0, nb, 0)
        return xaire_mk_int_typed(u, ty)
    else:
        return xaire_mk_i64(xaire_read_bytes_le_loop(mem, addr, 0, 8, 0))

# Stores a typed AIR value into virtual memory, using wval for aligned val stores and little-endian bytes otherwise.
def xaire_mem_store(mem: XaaeMemMap, addr: Any, ty: Any, v: Any) -> XaaeMemMap:
    if (al_equal(ty, "val") and al_num_eq((addr % 8), 0)):
        return map_put(mem, addr, [sym("wval"), v])
    elif al_equal(ty, "val"):
        return xaire_write_bytes_le_loop(mem, addr, xaire_val_to_word64(v), 0, 8)
    elif al_equal(ty, "ptr"):
        u = xaire_uwrap(xaire_unwrap_int(v), 64)
        if al_num_eq((addr % 8), 0):
            return map_put(mem, addr, [sym("wraw"), u])
        else:
            return xaire_write_bytes_le_loop(mem, addr, u, 0, 8)
    elif al_equal(ty, "f64"):
        u = xaire_f64_to_bits(xaire_unwrap_f64(v))
        if al_num_eq((addr % 8), 0):
            return map_put(mem, addr, [sym("wraw"), u])
        else:
            return xaire_write_bytes_le_loop(mem, addr, u, 0, 8)
    elif al_equal(ty, "f32"):
        u = xaire_f64_to_bits32(xaire_unwrap_f64(v))
        return xaire_write_bytes_le_loop(mem, addr, u, 0, 4)
    elif al_equal(ty, "b1"):
        return xaire_write_byte(mem, addr, (1 if al_truthy(xaire_b1_true_p(v)) else 0))
    elif al_equal(ty, "i64"):
        u = xaire_uwrap(xaire_unwrap_int(v), 64)
        if al_num_eq((addr % 8), 0):
            return map_put(mem, addr, [sym("wraw"), u])
        else:
            return xaire_write_bytes_le_loop(mem, addr, u, 0, 8)
    elif (al_equal(ty, "i32") or al_equal(ty, "i16") or al_equal(ty, "i8")):
        w = xaire_type_bits(ty)
        nb = al_div(w, 8)
        u = xaire_uwrap(xaire_unwrap_int(v), w)
        return xaire_write_bytes_le_loop(mem, addr, u, 0, nb)
    else:
        return xaire_write_bytes_le_loop(mem, addr, xaire_uwrap(xaire_unwrap_int(v), 64), 0, 8)

# Validates that the stored value matches the float or integer/pointer memory type before calling xaire-mem-store.
def xaire_mem_store_safe(mem: XaaeMemMap, addr: Any, ty: Any, v: Any, op: str):
    if (al_equal(ty, "f64") or al_equal(ty, "f32")):
        fv = xaire_unwrap_f64(v)
        if f64p(fv):
            return (True, xaire_mem_store(mem, addr, ty, v))
        else:
            return (None, [sym("trap"), "type", (op + ": expected f64 for " + (ty + " store"))])
    elif (al_equal(ty, "ptr") or
        al_equal(ty, "i64") or
        al_equal(ty, "i32") or
        al_equal(ty, "i16") or
        al_equal(ty, "i8")):
        iv = xaire_unwrap_int(v)
        if numberp(iv):
            return (True, xaire_mem_store(mem, addr, ty, v))
        else:
            return (None, [sym("trap"), "type", (op + ": expected int/ptr for " + (ty + " store"))])
    else:
        return (True, xaire_mem_store(mem, addr, ty, v))

# Checks whether the 8-byte word containing an address belongs to a dead arena generation, trapping on UAF.
def xaire_check_addr_live(addr: Any, dead_gens: XaaeGenSet, alloc_gens: XaaeIntMap):
    aligned = (addr - (addr % 8))
    agen = alloc_gens.get(aligned)
    if (numberp(agen) and (agen in dead_gens)):
        return (None, [sym("trap"), "arena-use-after-free", ("access to dead arena address 0x" + xaire_to_hex(addr))])
    else:
        return (True, addr)

# Extracts an effective base address from a ptr, tag-folded href (base + tag), or int and verifies arena liveness.
def xaire_base_addr(base: Any, dead_gens: XaaeGenSet, alloc_gens: XaaeIntMap):
    ok, dv = xaire_deref(base, dead_gens)
    if (ok is None):
        return (None, dv)
    else:
        addr = (nth(1, dv) if al_truthy(xaire_tag_head_p(dv, sym("xaire-ptr"))) else ((nth(1, dv) + nth(2, dv)) if al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) else (dv if numberp(dv) else None)))
        if (addr is None):
            return (None, [sym("trap"), "type", ("expected ptr/val address, got " + xaire_format_val(base))])
        else:
            return xaire_check_addr_live(addr, dead_gens, alloc_gens)

# Forward word-granularity copy loop preserving wval boxed entries when src, dst, and length are 8-byte aligned.
def xaire_memcpy_words_loop(mem: XaaeMemMap, dst: Any, src: Any, i: Any, n: Any) -> XaaeMemMap:
    if (i >= n):
        return mem
    else:
        w = mem.get((src + i))
        nm = (map_del(mem, (dst + i)) if (w is None) else map_put(mem, (dst + i), w))
        return xaire_memcpy_words_loop(nm, dst, src, (i + 8), n)

# Zero-initializes 8-byte words across an allocated stack buffer for l.alloca.
def xaire_zero_mem_loop(mem: XaaeMemMap, base: Any, off: int, limit: int) -> XaaeMemMap:
    if (off >= limit):
        return mem
    else:
        return xaire_zero_mem_loop(map_put(mem, (base + off), [sym("wraw"), 0]), base, (off + 8), limit)

# Backward word-granularity copy loop preserving wval entries for overlapping aligned regions.
def xaire_memcpy_words_rev_loop(mem: XaaeMemMap, dst: Any, src: Any, i: Any) -> XaaeMemMap:
    if (i < 0):
        return mem
    else:
        w = mem.get((src + i))
        nm = (map_del(mem, (dst + i)) if (w is None) else map_put(mem, (dst + i), w))
        return xaire_memcpy_words_rev_loop(nm, dst, src, (i - 8))

# Forward byte-by-byte memory copy loop for unaligned transfers.
def xaire_memcpy_loop(mem: XaaeMemMap, dst: Any, src: Any, i: Any, n: Any) -> XaaeMemMap:
    if (i >= n):
        return mem
    else:
        b = xaire_read_byte(mem, (src + i))
        return xaire_memcpy_loop(xaire_write_byte(mem, (dst + i), b), dst, src, (i + 1), n)

# Backward byte-by-byte memory copy loop handling overlapping unaligned transfers safely.
def xaire_memcpy_rev_loop(mem: XaaeMemMap, dst: Any, src: Any, i: Any) -> XaaeMemMap:
    if (i < 0):
        return mem
    else:
        b = xaire_read_byte(mem, (src + i))
        return xaire_memcpy_rev_loop(xaire_write_byte(mem, (dst + i), b), dst, src, (i - 1))

# Copies n bytes in virtual memory, preserving wval objects on aligned copies and handling overlap safely.
def xaire_memcpy(mem: XaaeMemMap, dst: Any, src: Any, n: Any) -> XaaeMemMap:
    if (n <= 0):
        return mem
    elif (al_num_eq((dst % 8), 0) and al_num_eq((src % 8), 0) and al_num_eq((n % 8), 0)):
        if ((dst > src) and (dst < (src + n))):
            return xaire_memcpy_words_rev_loop(mem, dst, src, (n - 8))
        else:
            return xaire_memcpy_words_loop(mem, dst, src, 0, n)
    elif ((dst > src) and (dst < (src + n))):
        return xaire_memcpy_rev_loop(mem, dst, src, (n - 1))
    else:
        return xaire_memcpy_loop(mem, dst, src, 0, n)

# Tail-recursive byte fill loop implementing AIR-L l.memset.
def xaire_memset_loop(mem: XaaeMemMap, dst: Any, bytev: Any, i: Any, n: Any) -> XaaeMemMap:
    if (i >= n):
        return mem
    else:
        return xaire_memset_loop(xaire_write_byte(mem, (dst + i), bytev), dst, bytev, (i + 1), n)

# Wraps a successful parser result as (t . value).
def xaire_ok(v: Any) -> XaaeParseRes:
    return cons(True, v)

# Wraps a parser failure diagnostic as (nil . message).
def xaire_err(msg: str) -> XaaeParseRes:
    return cons(None, msg)

# Tests whether a parser result pair represents an error.
def xaire_err_p(r: XaaeParseRes) -> bool:
    return al_bool((head(r) is None))

# Tail-recursively maps an effect-polymorphic fallible parser function over a list, short-circuiting on the first error.
# !caps: !e
def xaire_parse_map_loop[A](parse_fn: Callable[[A], XaaeParseRes], xs: list[A], acc: XaaeAnyList) -> XaaeParseRes:
    if (xs is None):
        return xaire_ok(reverse(acc))
    else:
        r = parse_fn(head(xs))
        if al_truthy(xaire_err_p(r)):
            return r
        else:
            return xaire_parse_map_loop(parse_fn, tail(xs), cons(tail(r), acc))

# Parses S-expressions non-trappingly via `try-parse-lisp` (skipping an optional `#!` shebang),
# returning `(t . forms)` on success or `(nil . msg)` on syntax error.
def xaire_safe_parse_lisp(src: str) -> XaaeParseRes:
    r = try_parse_lisp(src)
    if al_eq(r[0], sym("ok")):
        return xaire_ok(r[1])
    else:
        return xaire_err(r[1])

# Recognizes valid AIR scalar type names (val, i64/i32/i16/i8, f64/f32, ptr, b1).
def xaire_scalar_type_p(ty: Any) -> bool:
    return (
        al_equal(ty, "val") or
        (
            al_equal(ty, "i64") or
            (
                al_equal(ty, "i32") or
                (
                    al_equal(ty, "i16") or
                    (
                        al_equal(ty, "i8") or
                        (al_equal(ty, "f64") or (al_equal(ty, "f32") or (al_equal(ty, "ptr") or al_equal(ty, "b1"))))
                    )
                )
            )
        )
    )

# Recognizes valid SIMD vector lane element types (i64..i8, f64, f32).
def xaire_vec_elem_p(ty: Any) -> bool:
    return (
        al_equal(ty, "i64") or
        (
            al_equal(ty, "i32") or
            (al_equal(ty, "i16") or (al_equal(ty, "i8") or (al_equal(ty, "f64") or al_equal(ty, "f32"))))
        )
    )

# Parses an AIR scalar type name or SIMD vector type form `(v|vec ELEM LANES)`.
def xaire_parse_type(form: Any) -> XaaeParseRes:
    if symbolp(form):
        s = symbol_to_string(form)
        if al_truthy(xaire_scalar_type_p(s)):
            return xaire_ok(s)
        else:
            return xaire_err(("invalid type " + s))
    elif stringp(form):
        if al_truthy(xaire_scalar_type_p(form)):
            return xaire_ok(form)
        else:
            return xaire_err(("invalid type " + form))
    elif (pairp(form) and al_truthy(xaire_proper_list_p(form)) and al_num_eq(xaire_list_len(form), 3)):
        hd = xaire_ident_str(head(form))
        el = xaire_ident_str(nth(1, form))
        lanes = nth(2, form)
        if ((al_equal(hd, "v") or al_equal(hd, "vec")) and
            stringp(el) and
            al_truthy(xaire_vec_elem_p(el)) and
            numberp(lanes) and
            (lanes >= 1) and
            (lanes <= 65536)):
            return xaire_ok([sym("vec"), el, lanes])
        else:
            return xaire_err("invalid vector type")
    else:
        return xaire_err("invalid type form")

# Recognizes valid bare symbolic AIR §4.2 fact names (fix, nonzero, immutable, unique, young, noescape).
def xaire_fact_valid_str_p(s: Any) -> bool:
    return (
        al_equal(s, "fix") or
        (
            al_equal(s, "nonzero") or
            (
                al_equal(s, "immutable") or
                (al_equal(s, "unique") or (al_equal(s, "young") or al_equal(s, "noescape")))
            )
        )
    )

# Parses a single AIR fact annotation: bare fact name or structured `(kind K)`, `(tag N)`, `(range LO HI)`, `(len-of V)`,
# and the W13-C claims `(len-lin K (C P) ...)` and `(shape NAME)`; the internal `(cert ...)` wrapper is rejected.
def xaire_parse_fact(form: Any) -> XaaeParseRes:
    if symbolp(form):
        s = symbol_to_string(form)
        if al_truthy(xaire_fact_valid_str_p(s)):
            return xaire_ok(s)
        else:
            return xaire_err(("invalid fact " + s))
    elif stringp(form):
        if al_truthy(xaire_fact_valid_str_p(form)):
            return xaire_ok(form)
        else:
            return xaire_err(("invalid fact " + form))
    elif (pairp(form) and al_truthy(xaire_proper_list_p(form))):
        hd = xaire_ident_str(head(form))
        n = xaire_list_len(form)
        if (al_equal(hd, "kind") and al_num_eq(n, 2)):
            k = xaire_ident_str(nth(1, form))
            if (stringp(k) and (al_equal(k, "list") or (not (xaire_kind_info(k) is None)))):
                return xaire_ok(["kind", k])
            else:
                return xaire_err("invalid kind in fact")
        elif (al_equal(hd, "tag") and al_num_eq(n, 2)):
            tg = nth(1, form)
            if (numberp(tg) and (tg >= 0) and (tg <= 7)):
                return xaire_ok(["tag", tg])
            else:
                return xaire_err("invalid tag in fact")
        elif (al_equal(hd, "range") and al_num_eq(n, 3)):
            lo = nth(1, form)
            hi = nth(2, form)
            if (numberp(lo) and numberp(hi) and (lo <= hi)):
                return xaire_ok(["range", lo, hi])
            else:
                return xaire_err("invalid range in fact")
        elif (al_equal(hd, "len-of") and al_num_eq(n, 2)):
            vn = xaire_val_ident_str(nth(1, form))
            if stringp(vn):
                return xaire_ok(["len-of", vn])
            else:
                return xaire_err("invalid len-of in fact")
        elif (al_equal(hd, "len-is") and al_num_eq(n, 2)):
            k = nth(1, form)
            if (numberp(k) and (not f64p(k)) and (k >= 0) and (k <= 1048576)):
                return xaire_ok(["len-is", k])
            else:
                return xaire_err("invalid len-is in fact")
        elif (al_equal(hd, "len-class") and al_num_eq(n, 2)):
            c = xaire_ident_str(nth(1, form))
            if (stringp(c) and (al_len(c) > 0)):
                return xaire_ok(["len-class", c])
            else:
                return xaire_err("invalid len-class in fact")
        elif (al_equal(hd, "len-lin") and (n >= 2)):
            return xaire_parse_len_lin(form)
        elif (al_equal(hd, "shape") and al_num_eq(n, 2)):
            nm = xaire_ident_str(nth(1, form))
            if (stringp(nm) and (al_len(nm) > 0)):
                return xaire_ok(["shape", nm])
            else:
                return xaire_err("invalid shape in fact")
        elif al_equal(hd, "cert"):
            return xaire_err("air-parse: reserved (cert ...) fact")
        else:
            return xaire_err("invalid fact form")
    else:
        return xaire_err("invalid fact form")

# Parses a W13-C `(len-lin K (C P) ...)` claim (Section 7.2 schema: integer `|K| < 2^40`, `K >= 0` without peers, at
# most 4 peer terms with `1 <= C <= 2^16` naming SSA values) into `("len-lin" K (C "P") ...)`; the claim is inert
# and only checked dynamically under `--check-facts`.
def xaire_parse_len_lin(form: Any) -> XaaeParseRes:
    k = nth(1, form)
    ts = xaire_parse_len_lin_terms(tail(tail(form)), None)
    if (numberp(k) and
        (not f64p(k)) and
        (k < 1099511627776) and
        (k > -1099511627776) and
        (not al_eq(ts, sym("bad"))) and
        (pairp(ts) or (k >= 0)) and
        (xaire_list_len(ts) <= 4)):
        return xaire_ok(cons("len-lin", cons(k, ts)))
    else:
        return xaire_err("invalid len-lin in fact")

# `(C "P")` peer terms of a parsed `len-lin` form, or 'bad.
def xaire_parse_len_lin_terms(xs: Any, acc: Any) -> Any:
    if (xs is None):
        return reverse(acc)
    elif (pairp(head(xs)) and
        al_truthy(xaire_proper_list_p(head(xs))) and
        al_num_eq(xaire_list_len(head(xs)), 2) and
        numberp(nth(0, head(xs))) and
        (not f64p(nth(0, head(xs)))) and
        (nth(0, head(xs)) >= 1) and
        (nth(0, head(xs)) <= 65536) and
        stringp(xaire_val_ident_str(nth(1, head(xs))))):
        return xaire_parse_len_lin_terms(tail(xs), cons([nth(0, head(xs)), xaire_val_ident_str(nth(1, head(xs)))], acc))
    else:
        return sym("bad")

# Tail-recursively parses a list of AIR fact annotations, short-circuiting on the first error.
def xaire_parse_facts_loop(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    return xaire_parse_map_loop(xaire_parse_fact, xs, acc)

# Parses a function or block parameter as bare `name` (default val) or `(name type [facts...])`.
def xaire_parse_param(form: Any) -> XaaeParseRes:
    if symbolp(form):
        nm = xaire_val_ident_str(form)
        if (nm is None):
            return xaire_err("invalid param name")
        else:
            return xaire_ok([nm, "val", None])
    elif (pairp(form) and al_truthy(xaire_proper_list_p(form)) and (xaire_list_len(form) >= 2)):
        nm = xaire_val_ident_str(head(form))
        if (nm is None):
            return xaire_err("invalid param name")
        else:
            tr = xaire_parse_type(nth(1, form))
            if al_truthy(xaire_err_p(tr)):
                return tr
            else:
                rest = tail(tail(form))
                if (rest is None):
                    return xaire_ok([nm, tail(tr), None])
                elif (tail(rest) is None):
                    f1 = head(rest)
                    if (f1 is None):
                        return xaire_ok([nm, tail(tr), None])
                    else:
                        sfr = xaire_parse_fact(f1)
                        if (not al_truthy(xaire_err_p(sfr))):
                            return xaire_ok([nm, tail(tr), [tail(sfr)]])
                        elif (pairp(f1) and al_truthy(xaire_proper_list_p(f1))):
                            lfr = xaire_parse_facts_loop(f1, None)
                            if al_truthy(xaire_err_p(lfr)):
                                return lfr
                            else:
                                return xaire_ok([nm, tail(tr), tail(lfr)])
                        else:
                            return sfr
                else:
                    fr = xaire_parse_facts_loop(rest, None)
                    if al_truthy(xaire_err_p(fr)):
                        return fr
                    else:
                        return xaire_ok([nm, tail(tr), tail(fr)])
    else:
        return xaire_err("malformed parameter")

# Parses a parameter list into `(name type facts)` triples.
def xaire_parse_params_loop(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    return xaire_parse_map_loop(xaire_parse_param, xs, acc)

# Parses the return type list following `->` in a function signature.
def xaire_parse_rets_loop(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    return xaire_parse_map_loop(xaire_parse_type, xs, acc)

# Checks whether a string uses the `#x...` / `#X...` 64-bit IEEE-754 hex float literal prefix.
def xaire_hex_imm_p(s: str) -> bool:
    n = al_len(s)
    if ((n < 3) or (n > 18)):
        return None
    else:
        return (
            al_bool(al_num_eq(al_at(s, 0), 35)) and
            (al_bool(al_num_eq(al_at(s, 1), 120)) or al_bool(al_num_eq(al_at(s, 1), 88)))
        )

# Advances an index past contiguous ASCII decimal digits for float literal validation.
def xaire_scan_digits(s: str, i: int, n: int) -> int:
    if ((i >= n) or (al_at(s, i) < 48) or (al_at(s, i) > 57)):
        return i
    else:
        return xaire_scan_digits(s, al_wrap((i + 1)), n)

# Validates decimal/scientific float literal syntax so invalid text traps cleanly before calling host `f64`.
def xaire_fl_lit_valid_p(s: str) -> bool:
    n = al_len(s)
    c0 = (al_at(s, 0) if (n > 0) else 0)
    i1 = (1 if (al_num_eq(c0, 45) or al_num_eq(c0, 43)) else 0)
    e1 = xaire_scan_digits(s, i1, n)
    if al_num_eq(e1, i1):
        return None
    else:
        dot = (al_bool((e1 < n)) and al_bool(al_num_eq(al_at(s, e1), 46)))
        e2 = (xaire_scan_digits(s, al_wrap((e1 + 1)), n) if al_truthy(dot) else e1)
        if (al_truthy(dot) and al_num_eq(e2, al_wrap((e1 + 1)))):
            return None
        else:
            e3 = (
                (
                    lambda j:
                        (lambda k: (-1 if al_num_eq(k, j) else k))(xaire_scan_digits(s, j, n))
                )((
                        al_wrap((e2 + 2))
                        if ((al_wrap((e2 + 1)) < n) and
                            (al_num_eq(al_at(s, al_wrap((e2 + 1))), 45) or al_num_eq(al_at(s, al_wrap((e2 + 1))), 43)))
                        else al_wrap((e2 + 1))
                    ))
                if ((e2 < n) and (al_num_eq(al_at(s, e2), 101) or al_num_eq(al_at(s, e2), 69)))
                else e2
            )
            return al_bool(al_num_eq(e3, n))

# Parses a float token string supporting `#x` IEEE-754 bit patterns, +/-inf, nan, and validated decimal literals.
def xaire_parse_f64_str(s: str):
    low = string_downcase(s)
    if al_truthy(xaire_hex_imm_p(s)):
        u = xaire_parse_hex(al_sub(s, 2, al_len(s)))
        if (u is None):
            return None
        else:
            return xaire_bits_to_f64(u)
    elif (al_equal(low, "inf") or al_equal(low, "+inf")):
        return xaire_f64_inf()
    elif al_equal(low, "-inf"):
        return xaire_f64_ninf()
    elif al_equal(low, "nan"):
        return xaire_f64_nan()
    elif al_truthy(xaire_fl_lit_valid_p(s)):
        return f64(s)
    else:
        return None

# Parses the argument of an `(f ...)` immediate float operand into an `imm-f` AST node.
def xaire_parse_f_operand(v: Any) -> XaaeParseRes:
    if f64p(v):
        return xaire_ok([sym("imm-f"), v])
    elif numberp(v):
        return xaire_ok([sym("imm-f"), f64(v)])
    elif (symbolp(v) or stringp(v)):
        s = (symbol_to_string(v) if symbolp(v) else v)
        fv = xaire_parse_f64_str(s)
        if f64p(fv):
            return xaire_ok([sym("imm-f"), fv])
        else:
            return xaire_err(("invalid float literal " + s))
    else:
        return xaire_err("invalid (f ...) operand")

# Parses a non-block AIR operand: variable, literal, or tagged form (quote, i, f, sym, str, data, type, kind, fact, vec).
def xaire_parse_simple_op(form: Any) -> XaaeParseRes:
    if (form is None):
        return xaire_ok([sym("imm-nil")])
    elif al_equal(form, True):
        return xaire_ok([sym("imm-t")])
    elif symbolp(form):
        s = symbol_to_string(form)
        if (al_len(s) > 0):
            return xaire_ok([sym("var"), s])
        else:
            return xaire_err("empty var name")
    elif numberp(form):
        return xaire_ok([sym("imm-i"), form])
    elif f64p(form):
        return xaire_ok([sym("imm-f"), form])
    elif stringp(form):
        return xaire_ok([sym("imm-str"), form])
    elif (pairp(form) and al_truthy(xaire_proper_list_p(form))):
        hd = xaire_ident_str(head(form))
        n = xaire_list_len(form)
        if (al_equal(hd, "quote") and al_num_eq(n, 2)):
            return xaire_ok([sym("imm-quote"), nth(1, form)])
        elif (al_equal(hd, "i") and al_num_eq(n, 2) and numberp(nth(1, form))):
            return xaire_ok([sym("imm-i"), nth(1, form)])
        elif (al_equal(hd, "f") and al_num_eq(n, 2)):
            return xaire_parse_f_operand(nth(1, form))
        elif (al_equal(hd, "sym") and al_num_eq(n, 2)):
            v = nth(1, form)
            if symbolp(v):
                return xaire_ok([sym("imm-sym"), symbol_to_string(v)])
            elif stringp(v):
                return xaire_ok([sym("imm-sym"), string_downcase(v)])
            else:
                return xaire_err("invalid (sym ...)")
        elif (al_equal(hd, "str") and al_num_eq(n, 2) and stringp(nth(1, form))):
            return xaire_ok([sym("imm-str"), nth(1, form)])
        elif (al_equal(hd, "data") and al_num_eq(n, 2)):
            lbl = xaire_ident_str(nth(1, form))
            if (lbl is None):
                return xaire_err("invalid (data ...)")
            else:
                return xaire_ok([sym("imm-data"), lbl])
        elif (al_equal(hd, "type") and al_num_eq(n, 2)):
            tr = xaire_parse_type(nth(1, form))
            if al_truthy(xaire_err_p(tr)):
                return tr
            else:
                return xaire_ok([sym("imm-type"), tail(tr)])
        elif (al_equal(hd, "kind") and al_num_eq(n, 2)):
            k = xaire_ident_str(nth(1, form))
            if al_truthy(xaire_guard_kind_p(k)):
                return xaire_ok([sym("imm-kind"), k])
            else:
                return xaire_err("unknown kind")
        elif (al_equal(hd, "fact") and al_num_eq(n, 2)):
            fr = xaire_parse_fact(nth(1, form))
            if al_truthy(xaire_err_p(fr)):
                return fr
            else:
                return xaire_ok([sym("imm-fact"), tail(fr)])
        elif (al_equal(hd, "v") or al_equal(hd, "vec")):
            tr = xaire_parse_type(form)
            if al_truthy(xaire_err_p(tr)):
                return tr
            else:
                return xaire_ok([sym("imm-type"), tail(tr)])
        else:
            return xaire_err("malformed operand form")
    else:
        return xaire_err("malformed operand")

# Parses the edge-argument operand list of a block target reference.
def xaire_parse_blk_ref_args(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    return xaire_parse_map_loop(xaire_parse_simple_op, xs, acc)

# Parses a block target reference `bname` or `(bname arg...)` into a `blk-ref` AST node.
def xaire_parse_blk_ref(form: Any) -> XaaeParseRes:
    if (symbolp(form) or stringp(form)):
        bn = xaire_ident_str(form)
        if (bn is None):
            return xaire_err("empty block ref")
        else:
            return xaire_ok([sym("blk-ref"), bn, None])
    elif (pairp(form) and al_truthy(xaire_proper_list_p(form))):
        bn = xaire_ident_str(head(form))
        if (bn is None):
            return xaire_err("empty block ref")
        else:
            ar = xaire_parse_blk_ref_args(tail(form), None)
            if al_truthy(xaire_err_p(ar)):
                return ar
            else:
                return xaire_ok([sym("blk-ref"), bn, tail(ar)])
    else:
        return xaire_err("malformed block ref")

# Parse `(blk name ...)` specially; avoid walking other operand lists twice.
def xaire_parse_operand(form: Any) -> XaaeParseRes:
    if (pairp(form) and
        pairp(tail(form)) and
        al_equal(xaire_ident_str(head(form)), "blk") and
        al_truthy(xaire_proper_list_p(tail(form)))):
        return xaire_parse_blk_ref(tail(form))
    else:
        return xaire_parse_simple_op(form)

# Tail-recursively parses a sequence of general AIR operands.
def xaire_parse_op_list(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    return xaire_parse_map_loop(xaire_parse_operand, xs, acc)

# Identifies memory, atomic, and SIMD load/store ops that accept an optional leading type operand.
def xaire_op_takes_type0_p(op: str) -> bool:
    return (
        al_equal(op, "l.load") or
        (
            al_equal(op, "l.load.imm") or
            (
                al_equal(op, "l.load.vol") or
                (
                    al_equal(op, "l.store.vol") or
                    (
                        al_equal(op, "l.store") or
                        (
                            al_equal(op, "l.loadx") or
                            (
                                al_equal(op, "l.storex") or
                                (
                                    al_equal(op, "l.load.acq") or
                                    (
                                        al_equal(op, "l.load.sc") or
                                        (
                                            al_equal(op, "l.store.rel") or
                                            (
                                                al_equal(op, "l.store.sc") or
                                                (
                                                    al_equal(op, "l.cas") or
                                                    (
                                                        al_equal(op, "l.xchg") or
                                                        (al_equal(op, "l.xadd") or (al_equal(op, "v.load") or al_equal(op, "v.store")))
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

# Identifies call, closure, CPU, syscall, symbol-address, and trap ops whose first operand is a bare symbol name.
def xaire_op_takes_sym0_p(op: str) -> bool:
    return (
        al_equal(op, "call") or
        (
            al_equal(op, "call.u") or
            (
                al_equal(op, "call.rt") or
                (
                    al_equal(op, "call.ext") or
                    (
                        al_equal(op, "call.ext.raw") or
                        (
                            al_equal(op, "tailcall") or
                            (
                                al_equal(op, "tailcall.u") or
                                (
                                    al_equal(op, "tailcall.rt") or
                                    (
                                        al_equal(op, "h.clo.new") or
                                        (
                                            al_equal(op, "l.cpu.has") or
                                            (al_equal(op, "l.sys") or (al_equal(op, "l.sym.addr") or al_equal(op, "trap")))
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

# Tests whether a raw S-expression form is an explicit `(type ...)` wrapper or valid bare AIR type.
def xaire_type_form_p(x: Any) -> bool:
    return al_or(
        (
            (al_equal(xaire_ident_str(head(x)), "type") if al_truthy(xaire_proper_list_p(x)) else None)
            if pairp(x)
            else None
        ),
        lambda: al_bool((not al_truthy(xaire_err_p(xaire_parse_type(x)))))
    )

# Parses a leading type operand (explicit `(type T)` or bare `T`) into an `imm-type` node.
def xaire_parse_type_arg0(a0: Any) -> XaaeParseRes:
    if (pairp(a0) and
        al_truthy(xaire_proper_list_p(a0)) and
        al_equal(xaire_ident_str(head(a0)), "type")):
        return xaire_parse_simple_op(a0)
    else:
        tr = xaire_parse_type(a0)
        if al_truthy(xaire_err_p(tr)):
            return tr
        else:
            return xaire_ok([sym("imm-type"), tail(tr)])

# Parses a leading bare symbol or string name as an `imm-sym` node, falling back to general operand parsing.
def xaire_parse_sym_arg0(a0: Any) -> XaaeParseRes:
    if (symbolp(a0) and (not al_equal(a0, True))):
        s = symbol_to_string(a0)
        if (al_len(s) > 0):
            return xaire_ok([sym("imm-sym"), s])
        else:
            return xaire_err("empty sym arg0")
    elif stringp(a0):
        if (al_len(a0) > 0):
            return xaire_ok([sym("imm-sym"), a0])
        else:
            return xaire_err("empty str arg0")
    else:
        return xaire_parse_operand(a0)

# Parses the kind operand of `h.is` / `h.check` (bare kind or `(kind K)`), including `fix`, `nil`, `number`, and `list`.
def xaire_parse_kind_arg0(a0: Any) -> XaaeParseRes:
    if (pairp(a0) and
        al_truthy(xaire_proper_list_p(a0)) and
        al_equal(xaire_ident_str(head(a0)), "kind")):
        return xaire_parse_simple_op(a0)
    else:
        k = xaire_ident_str(a0)
        if al_truthy(xaire_guard_kind_p(k)):
            return xaire_ok([sym("imm-kind"), k])
        else:
            return xaire_err("unknown kind")

# Parses the fact operand of `h.refine` (bare fact or `(fact F)`) into an `imm-fact` node.
def xaire_parse_fact_arg(a1: Any) -> XaaeParseRes:
    if (pairp(a1) and
        al_truthy(xaire_proper_list_p(a1)) and
        al_equal(xaire_ident_str(head(a1)), "fact")):
        return xaire_parse_simple_op(a1)
    else:
        fr = xaire_parse_fact(a1)
        if al_truthy(xaire_err_p(fr)):
            return fr
        else:
            return xaire_ok([sym("imm-fact"), tail(fr)])

# Parses a `switch` / `h.case` dispatch key (nil, t, int, symbol, string, or tagged `(i|sym|str ...)`).
def xaire_parse_sw_key(k: Any) -> XaaeParseRes:
    if (k is None):
        return xaire_ok([sym("k-nil")])
    elif al_eq(k, True):
        return xaire_ok([sym("k-t")])
    elif numberp(k):
        return xaire_ok([sym("k-int"), k])
    elif symbolp(k):
        return xaire_ok([sym("k-sym"), symbol_to_string(k)])
    elif stringp(k):
        return xaire_ok([sym("k-str"), k])
    elif (pairp(k) and al_truthy(xaire_proper_list_p(k)) and al_num_eq(xaire_list_len(k), 2)):
        hd = xaire_ident_str(head(k))
        if (al_equal(hd, "i") and numberp(nth(1, k))):
            return xaire_ok([sym("k-int"), nth(1, k)])
        elif al_equal(hd, "sym"):
            s = xaire_ident_str(nth(1, k))
            if stringp(s):
                return xaire_ok([sym("k-sym"), s])
            else:
                return xaire_err("invalid switch key")
        elif (al_equal(hd, "str") and stringp(nth(1, k))):
            return xaire_ok([sym("k-str"), nth(1, k)])
        else:
            return xaire_err("invalid switch key")
    else:
        return xaire_err("invalid switch key")

# Distinguishes a single tagged switch key `(i|sym|str V)` from a grouped list of multiple keys sharing one arm.
def xaire_sw_key_tag_list_p(k: Any) -> bool:
    return (
        (
            (
                (
                    lambda hd:
                        (al_equal(hd, "i") or (al_equal(hd, "sym") or al_equal(hd, "str")))
                )(xaire_ident_str(head(k)))
                if al_num_eq(xaire_list_len(k), 2)
                else None
            )
            if al_truthy(xaire_proper_list_p(k))
            else None
        )
        if pairp(k)
        else None
    )

# Expands a multi-key arm `((k1 k2 ...) target)` into individual `sw-arm` nodes targeting the same block.
def xaire_parse_sw_key_group(ks: XaaeAnyList, bref: Any, acc: XaaeAnyList) -> XaaeParseRes:
    if (ks is None):
        return xaire_ok(reverse(acc))
    else:
        kr = xaire_parse_sw_key(head(ks))
        if al_truthy(xaire_err_p(kr)):
            return kr
        else:
            return xaire_parse_sw_key_group(tail(ks), bref, cons([sym("sw-arm"), tail(kr), bref], acc))

# Parses a single `(key-or-keys target)` arm of a `switch` or `h.case` dispatch.
def xaire_parse_sw_arm(arm: Any) -> XaaeParseRes:
    if (not (pairp(arm) and al_truthy(xaire_proper_list_p(arm)) and al_num_eq(xaire_list_len(arm), 2))):
        return xaire_err("malformed switch arm")
    else:
        kform = head(arm)
        br = xaire_parse_blk_ref(nth(1, arm))
        if al_truthy(xaire_err_p(br)):
            return br
        elif (pairp(kform) and
            al_truthy(xaire_proper_list_p(kform)) and
            (not al_truthy(xaire_sw_key_tag_list_p(kform)))):
            return xaire_parse_sw_key_group(kform, tail(br), None)
        else:
            kr = xaire_parse_sw_key(kform)
            if al_truthy(xaire_err_p(kr)):
                return kr
            else:
                return xaire_ok([[sym("sw-arm"), tail(kr), tail(br)]])

# Parses switch arms in order and accumulates their flattened keys in reverse for a single final reversal.
def xaire_parse_sw_arms(xs: XaaeAnyList, rev_arms: XaaeAnyList) -> XaaeParseRes:
    if (xs is None):
        return xaire_ok(reverse(rev_arms))
    else:
        ar = xaire_parse_sw_arm(head(xs))
        if al_truthy(xaire_err_p(ar)):
            return ar
        else:
            return xaire_parse_sw_arms(tail(xs), xaire_rev_append(tail(ar), rev_arms))

# Checks whether every element of a list has the 2-element shape of a switch arm.
def xaire_all_sw_arms_p(xs: XaaeAnyList) -> bool:
    return xaire_list_every(
        (lambda x: (
            (al_bool(al_num_eq(xaire_list_len(x), 2)) if al_truthy(xaire_proper_list_p(x)) else None)
            if pairp(x)
            else None
        )),
        xs
    )

# Detects grouped `((k1 b1) (k2 b2) ...)` switch-arm syntax without misclassifying a tagged `(i|sym|str ...)` operand.
def xaire_grouped_sw_arms_p(r1: Any) -> bool:
    if (r1 is None):
        return True
    elif (pairp(r1) and al_truthy(xaire_proper_list_p(r1)) and al_truthy(xaire_all_sw_arms_p(r1))):
        a0 = head(r1)
        hd = xaire_ident_str(head(a0))
        return (
            (
                al_bool((not al_equal(hd, "i"))) and
                (al_bool((not al_equal(hd, "sym"))) and al_bool((not al_equal(hd, "str"))))
            ) or
            pairp(nth(1, a0))
        )
    else:
        return None

# Recognizes a `(default target)` clause in `switch` and `h.case`.
def xaire_default_clause_p(x: Any) -> bool:
    return (
        (
            (al_bool(al_num_eq(xaire_list_len(x), 2)) and al_equal(xaire_ident_str(head(x)), "default"))
            if al_truthy(xaire_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Recognizes head tags of structured operands (i, f, sym, str, data, type, kind, fact, blk) to disambiguate flat `h.case` arms.
def xaire_op_tag_hd_p(hd: Any) -> bool:
    return (
        al_equal(hd, "i") or
        (
            al_equal(hd, "f") or
            (
                al_equal(hd, "sym") or
                (
                    al_equal(hd, "str") or
                    (
                        al_equal(hd, "data") or
                        (
                            al_equal(hd, "type") or
                            (al_equal(hd, "kind") or (al_equal(hd, "fact") or al_equal(hd, "blk")))
                        )
                    )
                )
            )
        )
    )

# Parses ungrouped `h.case` tail entries supporting `(default ...)`, `(key target)` arms, and bare trailing default targets.
def xaire_parse_hcase_flat(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    if (xs is None):
        return xaire_ok(acc)
    else:
        x = head(xs)
        rem = tail(xs)
        if (pairp(x) and al_truthy(xaire_proper_list_p(x)) and al_num_eq(xaire_list_len(x), 2)):
            hd = xaire_ident_str(head(x))
            x1 = nth(1, x)
            if al_equal(hd, "default"):
                dr = xaire_parse_blk_ref(x1)
                if al_truthy(xaire_err_p(dr)):
                    return dr
                else:
                    return xaire_parse_hcase_flat(rem, xaire_append(acc, [tail(dr)]))
            elif (al_truthy(xaire_op_tag_hd_p(hd)) and (not pairp(x1))):
                or1 = xaire_parse_operand(x)
                if al_truthy(xaire_err_p(or1)):
                    return or1
                else:
                    return xaire_parse_hcase_flat(rem, xaire_append(acc, [tail(or1)]))
            else:
                ar = xaire_parse_sw_arm(x)
                if al_truthy(xaire_err_p(ar)):
                    return ar
                else:
                    return xaire_parse_hcase_flat(rem, xaire_append(acc, tail(ar)))
        elif ((rem is None) and (symbolp(x) or stringp(x))):
            dr = xaire_parse_blk_ref(x)
            if al_truthy(xaire_err_p(dr)):
                return dr
            else:
                return xaire_parse_hcase_flat(rem, xaire_append(acc, [tail(dr)]))
        else:
            or1 = xaire_parse_operand(x)
            if al_truthy(xaire_err_p(or1)):
                return or1
            else:
                return xaire_parse_hcase_flat(rem, xaire_append(acc, [tail(or1)]))

# Parses the arm list and optional `(default ...)` clause of an `h.case` instruction or terminator.
def xaire_parse_hcase_tail(rest: XaaeAnyList) -> XaaeParseRes:
    if (rest is None):
        return xaire_ok(None)
    else:
        r1 = head(rest)
        tail_2 = tail(rest)
        if (al_truthy(xaire_grouped_sw_arms_p(r1)) and
            ((tail_2 is None) or al_truthy(xaire_default_clause_p(head(tail_2))))):
            ar = xaire_parse_sw_arms(r1, None)
            if al_truthy(xaire_err_p(ar)):
                return ar
            elif (tail_2 is None):
                return xaire_ok(tail(ar))
            else:
                dr = xaire_parse_blk_ref(nth(1, head(tail_2)))
                rr = xaire_parse_op_list(tail(tail_2), None)
                if al_truthy(xaire_err_p(dr)):
                    return dr
                elif al_truthy(xaire_err_p(rr)):
                    return rr
                else:
                    return xaire_ok(xaire_append(tail(ar), cons(tail(dr), tail(rr))))
        else:
            return xaire_parse_hcase_flat(rest, None)

# Parses a leading type operand followed by ordinary operands for typed AIR-L instructions.
def xaire_parse_typed0_rest(a0: Any, rest: XaaeAnyList) -> XaaeParseRes:
    r0 = xaire_parse_type_arg0(a0)
    if al_truthy(xaire_err_p(r0)):
        return r0
    else:
        rr = xaire_parse_op_list(rest, None)
        if al_truthy(xaire_err_p(rr)):
            return rr
        else:
            return xaire_ok(cons(tail(r0), tail(rr)))

# Parses a leading symbol operand followed by ordinary operands for named-target instructions.
def xaire_parse_sym0_rest(a0: Any, rest: XaaeAnyList) -> XaaeParseRes:
    r0 = xaire_parse_sym_arg0(a0)
    if al_truthy(xaire_err_p(r0)):
        return r0
    else:
        rr = xaire_parse_op_list(rest, None)
        if al_truthy(xaire_err_p(rr)):
            return rr
        else:
            return xaire_ok(cons(tail(r0), tail(rr)))

# Dispatches op-specific argument parsing rules (types, symbols, kinds, facts, TC slots, predicates, and `h.case`).
def xaire_parse_op_args(op: str, raw_args: XaaeAnyList) -> XaaeParseRes:
    if (raw_args is None):
        return xaire_ok(None)
    else:
        a0 = head(raw_args)
        rest = tail(raw_args)
        n = xaire_list_len(raw_args)
        if al_truthy(xaire_op_takes_type0_p(op)):
            if al_truthy(xaire_type_form_p(a0)):
                return xaire_parse_typed0_rest(a0, rest)
            else:
                return xaire_parse_op_list(raw_args, None)
        elif (al_equal(op, "l.tc.load") or al_equal(op, "l.tc.store")):
            if (((al_equal(op, "l.tc.load") and (n >= 2)) or (al_equal(op, "l.tc.store") and (n >= 3))) and
                al_truthy(xaire_type_form_p(a0))):
                r0 = xaire_parse_type_arg0(a0)
                r1 = xaire_parse_sym_arg0(head(rest))
                rr = xaire_parse_op_list(tail(rest), None)
                if al_truthy(xaire_err_p(r0)):
                    return r0
                elif al_truthy(xaire_err_p(r1)):
                    return r1
                elif al_truthy(xaire_err_p(rr)):
                    return rr
                else:
                    return xaire_ok(cons(tail(r0), cons(tail(r1), tail(rr))))
            else:
                return xaire_parse_sym0_rest(a0, rest)
        elif (al_equal(op, "l.store.wb") and al_num_eq(n, 4) and al_truthy(xaire_type_form_p(a0))):
            return xaire_parse_typed0_rest(a0, rest)
        elif ((al_equal(op, "l.zext") or
                al_equal(op, "l.sext") or
                al_equal(op, "l.trunc") or
                al_equal(op, "l.bitcast") or
                al_equal(op, "v.broadcast") or
                al_equal(op, "v.movemask") or
                al_equal(op, "v.widen")) and
            al_num_eq(n, 2) and
            al_truthy(xaire_type_form_p(a0))):
            return xaire_parse_typed0_rest(a0, rest)
        elif (al_equal(op, "v.extract") and al_num_eq(n, 3) and al_truthy(xaire_type_form_p(a0))):
            return xaire_parse_typed0_rest(a0, rest)
        elif al_truthy(xaire_op_takes_sym0_p(op)):
            return xaire_parse_sym0_rest(a0, rest)
        elif (al_equal(op, "h.is") or al_equal(op, "h.check")):
            r0 = xaire_parse_kind_arg0(a0)
            rr = xaire_parse_op_list(rest, None)
            if al_truthy(xaire_err_p(r0)):
                return r0
            elif al_truthy(xaire_err_p(rr)):
                return rr
            else:
                return xaire_ok(cons(tail(r0), tail(rr)))
        elif (al_equal(op, "h.refine") and al_num_eq(n, 2)):
            r0 = xaire_parse_operand(a0)
            r1 = xaire_parse_fact_arg(nth(1, raw_args))
            if al_truthy(xaire_err_p(r0)):
                return r0
            elif al_truthy(xaire_err_p(r1)):
                return r1
            else:
                return xaire_ok([tail(r0), tail(r1)])
        elif (al_equal(op, "h.catch.enter") and al_num_eq(n, 1)):
            br1 = (
                xaire_parse_blk_ref(tail(a0))
                if (pairp(a0) and
                    al_truthy(xaire_proper_list_p(a0)) and
                    al_equal(xaire_ident_str(head(a0)), "blk"))
                else xaire_parse_blk_ref(a0)
            )
            if al_truthy(xaire_err_p(br1)):
                return br1
            else:
                return xaire_ok([tail(br1)])
        elif (al_equal(op, "l.fcmp") and
            al_num_eq(n, 3) and
            (symbolp(a0) or
                stringp(a0) or
                (pairp(a0) and
                    al_truthy(xaire_proper_list_p(a0)) and
                    al_equal(xaire_ident_str(head(a0)), "sym")))):
            return xaire_parse_sym0_rest(a0, rest)
        elif (al_equal(op, "v.reduce") and
            (al_num_eq(n, 2) or al_num_eq(n, 3)) and
            (symbolp(a0) or
                stringp(a0) or
                (pairp(a0) and
                    al_truthy(xaire_proper_list_p(a0)) and
                    al_equal(xaire_ident_str(head(a0)), "sym")))):
            return xaire_parse_sym0_rest(a0, rest)
        elif (al_equal(op, "l.fence") and al_num_eq(n, 1) and symbolp(a0)):
            return xaire_ok([[sym("imm-sym"), symbol_to_string(a0)]])
        elif (al_equal(op, "h.struct.new") or (al_equal(op, "h.struct.get") and al_num_eq(n, 3))):
            k0 = xaire_ident_str(a0)
            if (stringp(k0) and (not (xaire_kind_info(k0) is None))):
                rr = xaire_parse_op_list(rest, None)
                if al_truthy(xaire_err_p(rr)):
                    return rr
                else:
                    return xaire_ok(cons([sym("imm-kind"), k0], tail(rr)))
            else:
                return xaire_parse_op_list(raw_args, None)
        elif al_equal(op, "h.case"):
            r0 = xaire_parse_operand(a0)
            rr = xaire_parse_hcase_tail(rest)
            if al_truthy(xaire_err_p(r0)):
                return r0
            elif al_truthy(xaire_err_p(rr)):
                return rr
            else:
                return xaire_ok(cons(tail(r0), tail(rr)))
        else:
            return xaire_parse_op_list(raw_args, None)

# Identifies trailing instruction metadata clauses: `facts`, `src`, `ord`, `reuse`, `cap`, `eff`, `attr`.
def xaire_clause_head_p(x: Any) -> bool:
    if (pairp(x) and al_truthy(xaire_proper_list_p(x))):
        hd = xaire_ident_str(head(x))
        return (
            al_equal(hd, "facts") or
            (
                al_equal(hd, "src") or
                (
                    al_equal(hd, "ord") or
                    (
                        al_equal(hd, "reuse") or
                        (al_equal(hd, "cap") or (al_equal(hd, "eff") or al_equal(hd, "attr")))
                    )
                )
            )
        )
    else:
        return None

# Peels recognized trailing metadata clauses off a reversed argument list, preserving operand order.
def xaire_split_tail_clauses(rev_xs: XaaeAnyList, clauses: XaaeAnyList) -> tuple[XaaeAnyList, XaaeAnyList]:
    if (pairp(rev_xs) and al_truthy(xaire_clause_head_p(head(rev_xs)))):
        return xaire_split_tail_clauses(tail(rev_xs), cons(head(rev_xs), clauses))
    else:
        return cons(reverse(rev_xs), clauses)

# Parses trailing metadata clauses into `(facts src attrs)` for instructions and terminators.
def xaire_parse_clauses(xs: XaaeAnyList, facts: XaaeAnyList, src: Any, attrs: XaaeAnyList) -> XaaeParseRes:
    if (xs is None):
        return xaire_ok([facts, src, reverse(attrs)])
    else:
        cl = head(xs)
        if (not (pairp(cl) and al_truthy(xaire_proper_list_p(cl)))):
            return xaire_err("malformed trailing clause")
        else:
            hd = xaire_ident_str(head(cl))
            if al_equal(hd, "facts"):
                fr = xaire_parse_facts_loop(tail(cl), None)
                if al_truthy(xaire_err_p(fr)):
                    return fr
                else:
                    return xaire_parse_clauses(tail(xs), xaire_append(facts, tail(fr)), src, attrs)
            elif al_equal(hd, "src"):
                return xaire_parse_clauses(tail(xs), facts, nth(1, cl), attrs)
            elif al_equal(hd, "ord"):
                return xaire_parse_clauses(tail(xs), facts, src, cons(["ord", xaire_ident_str(nth(1, cl))], attrs))
            elif al_equal(hd, "reuse"):
                rv = (nth(1, cl) if al_num_eq(xaire_list_len(cl), 2) else True)
                return xaire_parse_clauses(tail(xs), facts, src, cons(["reuse", al_bool((not (rv is None)))], attrs))
            elif al_equal(hd, "attr"):
                return xaire_parse_clauses(tail(xs), facts, src, cons([xaire_ident_str(nth(1, cl)), nth(2, cl)], attrs))
            else:
                return xaire_parse_clauses(tail(xs), facts, src, attrs)

# Parses one SSA destination binding as `name` (default val) or `(name type)`.
def xaire_parse_dst_spec(spec: Any) -> XaaeParseRes:
    if (symbolp(spec) or stringp(spec)):
        nm = xaire_val_ident_str(spec)
        if (nm is None):
            return xaire_err("invalid dst name")
        else:
            return xaire_ok([nm, "val"])
    elif (pairp(spec) and al_truthy(xaire_proper_list_p(spec)) and al_num_eq(xaire_list_len(spec), 2)):
        nm = xaire_val_ident_str(head(spec))
        tr = xaire_parse_type(nth(1, spec))
        if (nm is None):
            return xaire_err("invalid dst name")
        elif al_truthy(xaire_err_p(tr)):
            return tr
        else:
            return xaire_ok([nm, tail(tr)])
    else:
        return xaire_err("malformed dst spec")

# Parses a list of SSA destination specifications for multi-result instructions.
def xaire_parse_dsts_loop(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    return xaire_parse_map_loop(xaire_parse_dst_spec, xs, acc)

# Disambiguates a single typed destination `(x i64)` from a 2-destination list `(x y)` where `y` is not a type.
def xaire_single_typed_dst_p(dst_form: Any) -> bool:
    return (
        (
            (
                al_bool(al_num_eq(xaire_list_len(dst_form), 2)) and
                (
                    al_bool((not (xaire_val_ident_str(head(dst_form)) is None))) and
                    al_bool((not al_truthy(xaire_err_p(xaire_parse_type(nth(1, dst_form))))))
                )
            )
            if al_truthy(xaire_proper_list_p(dst_form))
            else None
        )
        if pairp(dst_form)
        else None
    )

# Parses the LHS destination specification of `(= dsts (op ...))` (empty, single bare/typed, or multi-result list).
def xaire_parse_dsts(dst_form: Any) -> XaaeParseRes:
    if (dst_form is None):
        return xaire_ok(None)
    elif symbolp(dst_form):
        nm = xaire_val_ident_str(dst_form)
        if (nm is None):
            return xaire_err("invalid dst")
        else:
            return xaire_ok([[nm, "val"]])
    elif al_truthy(xaire_single_typed_dst_p(dst_form)):
        tr = xaire_parse_type(nth(1, dst_form))
        return xaire_ok([[xaire_val_ident_str(head(dst_form)), tail(tr)]])
    elif (pairp(dst_form) and al_truthy(xaire_proper_list_p(dst_form))):
        return xaire_parse_dsts_loop(dst_form, None)
    else:
        return xaire_err("malformed dst list")

# Cache the opcode for case dispatch while retaining the spelling for traps and sub-operations.
# local
def xaire_inst_tag(head_2, op: str | None):
    if symbolp(head_2):
        return head_2
    elif (op is None):
        return None
    else:
        tag = string_to_symbol(op)
        if al_equal(str(tag), op):
            return tag
        else:
            return None

# Parses a non-terminator AIR instruction (`(= dsts (op ...))` or void `(op ...)`) with trailing clauses.
def xaire_parse_inst(form: Any) -> XaaeParseRes:
    if (not (pairp(form) and al_truthy(xaire_proper_list_p(form)))):
        return xaire_err("malformed instruction")
    else:
        hd = xaire_ident_str(head(form))
        if al_equal(hd, "="):
            if (xaire_list_len(form) < 3):
                return xaire_err("(= dst (op ...)) requires dst and op")
            else:
                dr = xaire_parse_dsts(nth(1, form))
                opform = nth(2, form)
                clauses = tail(tail(tail(form)))
                if al_truthy(xaire_err_p(dr)):
                    return dr
                elif (not (pairp(opform) and al_truthy(xaire_proper_list_p(opform)))):
                    return xaire_err("expected (op ...) in =")
                else:
                    op = xaire_ident_str(head(opform))
                    ar = (xaire_err("empty op") if (op is None) else xaire_parse_op_args(op, tail(opform)))
                    cr = xaire_parse_clauses(clauses, None, None, None)
                    if al_truthy(xaire_err_p(ar)):
                        return ar
                    elif al_truthy(xaire_err_p(cr)):
                        return cr
                    else:
                        ci = tail(cr)
                        return xaire_ok([xaire_inst_tag(head(opform), op), tail(dr), op, tail(ar), nth(0, ci), nth(1, ci), nth(2, ci)])
        else:
            split = xaire_split_tail_clauses(reverse(tail(form)), None)
            raw_args = head(split)
            clauses = tail(split)
            ar = (xaire_err("empty op") if (hd is None) else xaire_parse_op_args(hd, raw_args))
            cr = xaire_parse_clauses(clauses, None, None, None)
            if al_truthy(xaire_err_p(ar)):
                return ar
            elif al_truthy(xaire_err_p(cr)):
                return cr
            else:
                ci = tail(cr)
                return xaire_ok([xaire_inst_tag(head(form), hd), None, hd, tail(ar), nth(0, ci), nth(1, ci), nth(2, ci)])

# Splits flat ungrouped `switch` arms from the mandatory `(default target)` clause.
def xaire_split_switch_flat(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    if (xs is None):
        return xaire_err("switch missing (default ...)")
    elif al_truthy(xaire_default_clause_p(head(xs))):
        return xaire_ok([reverse(acc), head(xs), tail(xs)])
    else:
        return xaire_split_switch_flat(tail(xs), cons(head(xs), acc))

# Parses a block terminator (`br`, `jump`, `switch`, `ret`, `tailcall*`, `h.catch-ret`, `trap`, `h.case`, `unreachable`).
def xaire_parse_term(form: Any) -> XaaeParseRes:
    if (not (pairp(form) and al_truthy(xaire_proper_list_p(form)))):
        return xaire_err("malformed terminator")
    else:
        op = xaire_ident_str(head(form))
        if (op is None):
            return xaire_err("empty terminator op")
        elif al_equal(op, "br"):
            raw = tail(form)
            if (xaire_list_len(raw) < 3):
                return xaire_err("br requires cond and 2 targets")
            else:
                cnd = xaire_parse_operand(nth(0, raw))
                b1 = xaire_parse_blk_ref(nth(1, raw))
                b2 = xaire_parse_blk_ref(nth(2, raw))
                cr = xaire_parse_clauses(tail(tail(tail(raw))), None, None, None)
                if al_truthy(xaire_err_p(cnd)):
                    return cnd
                elif al_truthy(xaire_err_p(b1)):
                    return b1
                elif al_truthy(xaire_err_p(b2)):
                    return b2
                elif al_truthy(xaire_err_p(cr)):
                    return cr
                else:
                    return xaire_ok([xaire_inst_tag(head(form), op), op, [tail(cnd), tail(b1), tail(b2)]])
        elif al_equal(op, "jump"):
            raw = tail(form)
            if (raw is None):
                return xaire_err("jump requires target")
            else:
                split = xaire_split_tail_clauses(reverse(tail(raw)), None)
                ra = cons(head(raw), head(split))
                cr = xaire_parse_clauses(tail(split), None, None, None)
                br1 = (
                    xaire_parse_blk_ref(head(ra))
                    if (al_num_eq(xaire_list_len(ra), 1) and pairp(head(ra)))
                    else (
                        lambda bn, ar:
                            (xaire_err("invalid jump target") if (bn is None) else (ar if al_truthy(xaire_err_p(ar)) else xaire_ok([sym("blk-ref"), bn, tail(ar)])))
                    )(xaire_ident_str(head(ra)), xaire_parse_blk_ref_args(tail(ra), None))
                )
                if al_truthy(xaire_err_p(br1)):
                    return br1
                elif al_truthy(xaire_err_p(cr)):
                    return cr
                else:
                    return xaire_ok([xaire_inst_tag(head(form), op), op, [tail(br1)], nth(2, tail(cr))])
        elif al_equal(op, "switch"):
            raw = tail(form)
            if (xaire_list_len(raw) < 2):
                return xaire_err("switch requires value, arms, default")
            else:
                vr = xaire_parse_operand(head(raw))
                rest = tail(raw)
                if al_truthy(xaire_err_p(vr)):
                    return vr
                else:
                    r1 = head(rest)
                    if (al_truthy(xaire_grouped_sw_arms_p(r1)) and
                        (xaire_list_len(rest) >= 2) and
                        al_truthy(xaire_default_clause_p(nth(1, rest)))):
                        ar = xaire_parse_sw_arms(r1, None)
                        dr = xaire_parse_blk_ref(nth(1, nth(1, rest)))
                        if al_truthy(xaire_err_p(ar)):
                            return ar
                        elif al_truthy(xaire_err_p(dr)):
                            return dr
                        else:
                            return xaire_ok([xaire_inst_tag(head(form), op), op, cons(tail(vr), xaire_append(tail(ar), [tail(dr)]))])
                    else:
                        sr = xaire_split_switch_flat(rest, None)
                        if al_truthy(xaire_err_p(sr)):
                            return sr
                        else:
                            si = tail(sr)
                            ar = xaire_parse_sw_arms(nth(0, si), None)
                            dr = xaire_parse_blk_ref(nth(1, nth(1, si)))
                            if al_truthy(xaire_err_p(ar)):
                                return ar
                            elif al_truthy(xaire_err_p(dr)):
                                return dr
                            else:
                                return xaire_ok([xaire_inst_tag(head(form), op), op, cons(tail(vr), xaire_append(tail(ar), [tail(dr)]))])
        else:
            split = xaire_split_tail_clauses(reverse(tail(form)), None)
            ar = xaire_parse_op_args(op, head(split))
            cr = xaire_parse_clauses(tail(split), None, None, None)
            if al_truthy(xaire_err_p(ar)):
                return ar
            elif al_truthy(xaire_err_p(cr)):
                return cr
            else:
                return xaire_ok([xaire_inst_tag(head(form), op), op, tail(ar), nth(2, tail(cr))])

# Parses a block's instruction sequence and final terminator, rejecting empty blocks without a terminator.
def xaire_parse_blk_body(xs: XaaeAnyList, acc: XaaeAnyList) -> XaaeParseRes:
    if (xs is None):
        return xaire_err("block missing terminator")
    elif (tail(xs) is None):
        tr = xaire_parse_term(head(xs))
        if al_truthy(xaire_err_p(tr)):
            return tr
        else:
            return xaire_ok(cons(reverse(acc), tail(tr)))
    else:
        ir = xaire_parse_inst(head(xs))
        if al_truthy(xaire_err_p(ir)):
            return ir
        else:
            return xaire_parse_blk_body(tail(xs), cons(tail(ir), acc))

# Parses `(block name (params...) [(attrs ...)] insts... term)` into a `blk` record with a vector of instructions.
def xaire_parse_block(form: Any) -> XaaeParseRes:
    if (not (pairp(form) and al_truthy(xaire_proper_list_p(form)) and (xaire_list_len(form) >= 4))):
        return xaire_err("malformed block")
    else:
        hd = xaire_ident_str(head(form))
        bname = xaire_ident_str(nth(1, form))
        pforms = nth(2, form)
        rest = tail(tail(tail(form)))
        if (not al_equal(hd, "block")):
            return xaire_err("expected (block ...)")
        elif (bname is None):
            return xaire_err("invalid block name")
        elif (not al_truthy(xaire_proper_list_p(pforms))):
            return xaire_err("block params must be list")
        else:
            pr = xaire_parse_params_loop(pforms, None)
            if al_truthy(xaire_err_p(pr)):
                return pr
            else:
                has_attrs = (
                    (
                        (
                            al_equal(xaire_ident_str(head(head(rest))), "attrs")
                            if al_truthy(xaire_proper_list_p(head(rest)))
                            else None
                        )
                        if pairp(head(rest))
                        else None
                    )
                    if pairp(rest)
                    else None
                )
                body = (tail(rest) if al_truthy(has_attrs) else rest)
                br1 = xaire_parse_blk_body(body, None)
                if al_truthy(xaire_err_p(br1)):
                    return br1
                else:
                    return xaire_ok([sym("blk"), bname, tail(pr), xaire_list_to_vec(head(tail(br1))), tail(tail(br1))])

# Records declared parameter types into a function's `valtypes` map for width-sensitive AIR-L ops.
def xaire_reg_params_types(params: XaaeAnyList, valtypes: XaaeStrMap) -> XaaeStrMap:
    if (params is None):
        return valtypes
    else:
        p = head(params)
        return xaire_reg_params_types(tail(params), map_put(valtypes, nth(0, p), nth(1, p)))

# Records declared SSA destination types into a function's `valtypes` map.
def xaire_reg_dsts_types(dsts: XaaeAnyList, op: str, args: XaaeAnyList, valtypes: XaaeStrMap) -> XaaeStrMap:
    if (dsts is None):
        return valtypes
    else:
        d = head(dsts)
        dname = nth(0, d)
        __th_1 = d
        __th_2 = nth(1, __th_1)
        __th_3 = map_put(valtypes, dname, __th_2)
        return xaire_reg_dsts_types(tail(dsts), op, args, __th_3)

# Walks a block's instruction vector to register all SSA destination types in `valtypes`.
def xaire_reg_insts_types(insts: XaaeAnyVec, i: int, n: int, valtypes: XaaeStrMap) -> XaaeStrMap:
    if (i >= n):
        return valtypes
    else:
        ins = al_vec_ref(insts, i)
        return xaire_reg_insts_types(insts, al_wrap((i + 1)), n, xaire_reg_dsts_types(nth(1, ins), nth(2, ins), nth(3, ins), valtypes))

# Parses all basic blocks of a function into a block list, tracking the entry block name and accumulated `valtypes`.
def xaire_parse_blocks_loop(bforms: XaaeAnyList, blks_rev: XaaeAnyList, first_blk: Any, valtypes: XaaeStrMap) -> XaaeParseRes:
    if (bforms is None):
        return xaire_ok([reverse(blks_rev), first_blk, valtypes])
    else:
        br1 = xaire_parse_block(head(bforms))
        if al_truthy(xaire_err_p(br1)):
            return br1
        else:
            blk = tail(br1)
            bn = nth(1, blk)
            fb = (bn if (first_blk is None) else first_blk)
            vt1 = xaire_reg_params_types(nth(2, blk), valtypes)
            insts = nth(3, blk)
            vt2 = xaire_reg_insts_types(insts, 0, al_len(insts), vt1)
            return xaire_parse_blocks_loop(tail(bforms), cons(blk, blks_rev), fb, vt2)

# Parses `(func name (params...) [-> (rets...)] [(attrs ...)] blocks...)` into a compiled `fn` vector.
def xaire_parse_func(form: Any) -> XaaeParseRes:
    if (not (pairp(form) and al_truthy(xaire_proper_list_p(form)) and (xaire_list_len(form) >= 4))):
        return xaire_err("malformed func")
    else:
        hd = xaire_ident_str(head(form))
        fname = xaire_ident_str(nth(1, form))
        pforms = nth(2, form)
        after_p = tail(tail(tail(form)))
        if (not al_equal(hd, "func")):
            return xaire_err("expected (func ...)")
        elif (fname is None):
            return xaire_err("invalid func name")
        elif (not al_truthy(xaire_proper_list_p(pforms))):
            return xaire_err("func params must be list")
        else:
            pr = xaire_parse_params_loop(pforms, None)
            if al_truthy(xaire_err_p(pr)):
                return pr
            else:
                has_arrow = (pairp(after_p) and al_equal(xaire_ident_str(head(after_p)), "->"))
                rr = (
                    (
                        xaire_parse_rets_loop(nth(1, after_p), None)
                        if (pairp(tail(after_p)) and al_truthy(xaire_proper_list_p(nth(1, after_p))))
                        else xaire_err("-> must be followed by return types")
                    )
                    if al_truthy(has_arrow)
                    else xaire_ok(None)
                )
                body0 = (tail(tail(after_p)) if al_truthy(has_arrow) else after_p)
                if al_truthy(xaire_err_p(rr)):
                    return rr
                else:
                    has_attrs = (
                        (
                            (
                                al_equal(xaire_ident_str(head(head(body0))), "attrs")
                                if al_truthy(xaire_proper_list_p(head(body0)))
                                else None
                            )
                            if pairp(head(body0))
                            else None
                        )
                        if pairp(body0)
                        else None
                    )
                    bforms = (tail(body0) if al_truthy(has_attrs) else body0)
                    if (bforms is None):
                        return xaire_err("func requires at least one block")
                    else:
                        br1 = xaire_parse_blocks_loop(bforms, None, None, xaire_reg_params_types(tail(pr), {}))
                        if al_truthy(xaire_err_p(br1)):
                            return br1
                        else:
                            bi = tail(br1)
                            return xaire_ok([
                                sym("fn"),
                                fname,
                                tail(pr),
                                tail(rr),
                                None,
                                nth(1, bi),
                                nth(2, bi),
                                (tail(head(body0)) if al_truthy(has_attrs) else None),
                                None,
                                -1,
                                nth(0, bi),
                                None,
                                None
                            ])

# Checks that a data payload element is an integer byte in 0..255.
def xaire_byte_int_p(x: Any) -> bool:
    return (numberp(x) and (al_bool((not f64p(x))) and (al_bool((x >= 0)) and al_bool((x <= 255)))))

# Validates that a list contains only integer byte values 0..255.
def xaire_byte_list_ok_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif pairp(xs):
        if al_truthy(xaire_byte_int_p(head(xs))):
            return xaire_byte_list_ok_p(tail(xs))
        else:
            return None
    else:
        return None

# Validates and extracts byte elements 0..255 from a vector data payload.
def xaire_byte_vec_to_list(v: XaaeAnyVec, i: int, n: int, acc: XaaeIntList):
    if (i >= n):
        return (True, reverse(acc))
    else:
        b = al_vec_ref(v, i)
        if al_truthy(xaire_byte_int_p(b)):
            return xaire_byte_vec_to_list(v, al_wrap((i + 1)), n, cons(b, acc))
        else:
            return (None, "invalid byte in vector")

# Accepts either a list or vector of bytes 0..255 for `bytes` and `raw` data declarations.
def xaire_extract_byte_list(payload: Any):
    if al_truthy(xaire_byte_list_ok_p(payload)):
        return (True, payload)
    elif vecp(payload):
        return xaire_byte_vec_to_list(payload, 0, al_len(payload), None)
    else:
        return (None, "expected list or vector of bytes 0..255")

# Converts a list of byte integers into a host byte-string.
def xaire_byte_list_to_str_loop(bs: XaaeIntList, acc: XaaeStrList) -> str:
    if (bs is None):
        return bytes_concat(reverse(acc))
    else:
        return xaire_byte_list_to_str_loop(tail(bs), cons(bytes_byte(head(bs)), acc))

# Encodes a host string as a NUL-terminated list of byte integers for `raw` data materialization.
def xaire_str_to_cbytes_loop(s: str, i: int, n: int, acc: XaaeIntList) -> XaaeIntList:
    if (i >= n):
        return reverse(cons(0, acc))
    else:
        return xaire_str_to_cbytes_loop(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))

# Resolves a `(data label kind payload)` declaration into its runtime value or deferred `xaire-raw-bytes` buffer.
def xaire_resolve_data_val(kind: str, payload: Any):
    if al_equal(kind, "string"):
        return (True, (payload if stringp(payload) else str(payload)))
    elif al_equal(kind, "bytes"):
        if stringp(payload):
            return (True, payload)
        else:
            ok, bs = xaire_extract_byte_list(payload)
            if (ok is None):
                return (None, ("invalid bytes payload: " + bs))
            else:
                return (True, xaire_byte_list_to_str_loop(bs, None))
    elif al_equal(kind, "raw"):
        if (numberp(payload) and (not f64p(payload))):
            return (True, xaire_mk_i64(payload))
        elif stringp(payload):
            return (True, [sym("xaire-raw-bytes"), xaire_str_to_cbytes_loop(payload, 0, al_len(payload), None)])
        else:
            ok, bs = xaire_extract_byte_list(payload)
            if (ok is None):
                return (None, ("invalid raw payload: " + bs))
            else:
                return (True, [sym("xaire-raw-bytes"), bs])
    elif al_equal(kind, "symbol"):
        return (True, (payload if symbolp(payload) else string_to_symbol(str(payload))))
    elif al_equal(kind, "bigint"):
        if (numberp(payload) and (not f64p(payload))):
            return (True, payload)
        elif stringp(payload):
            iv = xaire_parse_int_str(payload)
            if numberp(iv):
                return (True, iv)
            else:
                return (None, ("invalid bigint payload: " + payload))
        else:
            return (None, "invalid bigint payload")
    elif al_equal(kind, "f64"):
        if f64p(payload):
            return (True, payload)
        elif numberp(payload):
            return (True, f64(payload))
        elif (stringp(payload) or symbolp(payload)):
            s = (symbol_to_string(payload) if symbolp(payload) else payload)
            fv = xaire_parse_f64_str(s)
            if f64p(fv):
                return (True, fv)
            else:
                return (None, ("invalid f64 payload: " + s))
        else:
            return (None, "invalid f64 payload")
    elif al_equal(kind, "vec"):
        return (True, (payload if vecp(payload) else ([] if (payload is None) else (xaire_list_to_vec(payload) if al_truthy(xaire_proper_list_p(payload)) else [payload]))))
    elif al_equal(kind, "pair"):
        return (True, payload)
    else:
        return (True, payload)

# Parses top-level `(air-module ...)` items (`attrs`, `data`, `func`) into data/function maps and declaration order.
def xaire_parse_mod_items(items: XaaeAnyList, data_map: XaaeStrMap, fn_map: XaaeStrMap, fn_order: XaaeStrList) -> XaaeParseRes:
    if (items is None):
        return xaire_ok([data_map, fn_map, reverse(fn_order)])
    else:
        it = head(items)
        if (not (pairp(it) and al_truthy(xaire_proper_list_p(it)))):
            return xaire_err("malformed module item")
        else:
            hd = xaire_ident_str(head(it))
            if al_equal(hd, "attrs"):
                return xaire_parse_mod_items(tail(items), data_map, fn_map, fn_order)
            elif al_equal(hd, "data"):
                if (not al_num_eq(xaire_list_len(it), 4)):
                    return xaire_err("(data LABEL KIND PAYLOAD) expects 3 args")
                else:
                    lbl = xaire_ident_str(nth(1, it))
                    kind = xaire_ident_str(nth(2, it))
                    pl = nth(3, it)
                    if ((lbl is None) or (kind is None)):
                        return xaire_err("invalid data label/kind")
                    else:
                        ok, dv = xaire_resolve_data_val(kind, pl)
                        if (ok is None):
                            return xaire_err(dv)
                        else:
                            return xaire_parse_mod_items(tail(items), map_put(data_map, lbl, dv), fn_map, fn_order)
            elif al_equal(hd, "func"):
                fr = xaire_parse_func(it)
                if al_truthy(xaire_err_p(fr)):
                    return fr
                else:
                    fn = tail(fr)
                    return xaire_parse_mod_items(tail(items), data_map, map_put(fn_map, al_at(fn, 1), fn), cons(al_at(fn, 1), fn_order))
            else:
                return xaire_err(("unknown module item " + (hd if stringp(hd) else "")))

# Parses a full AIR-H/AIR-L module string into a `mod` record, reporting syntax or schema errors without crashing.
def xaire_parse_module(src: Any) -> XaaeParseRes:
    if (not stringp(src)):
        return xaire_err("expected string AIR source")
    else:
        pr = xaire_safe_parse_lisp(src)
        if al_truthy(xaire_err_p(pr)):
            return pr
        else:
            forms = tail(pr)
            if (forms is None):
                return xaire_err("empty AIR source")
            elif pairp(tail(forms)):
                return xaire_err("expected single (air-module ...) form")
            else:
                m = head(forms)
                if (not (pairp(m) and
                    al_truthy(xaire_proper_list_p(m)) and
                    (xaire_list_len(m) >= 2) and
                    al_equal(xaire_ident_str(head(m)), "air-module"))):
                    return xaire_err("expected (air-module NAME ...)")
                else:
                    ir = xaire_parse_mod_items(tail(tail(m)), {}, {}, None)
                    if al_truthy(xaire_err_p(ir)):
                        return ir
                    else:
                        info = tail(ir)
                        return xaire_ok([sym("mod"), xaire_ident_str(nth(1, m)), nth(0, info), nth(1, info), nth(2, info)])

# Engine state is private to the interpreter; AIR values never observe this representation.
type XaaeState = list[Any]

# Reads slot 0 of engine state: the currently executing function record.
# macro
def xaire_st_fn(st):
    return [sym("vec-ref"), st, 0]

# Reads slot 1 of engine state: the currently executing basic block record.
# macro
def xaire_st_blk(st):
    return [sym("vec-ref"), st, 1]

# Reads slot 2 of engine state: the instruction index within the current block.
# macro
def xaire_st_pc(st):
    return [sym("vec-ref"), st, 2]

# Reads slot 3 of engine state: the SSA variable environment map (plus symbol-keyed MV result-count tables).
# macro
def xaire_st_env(st):
    return [sym("vec-ref"), st, 3]

# Reads slot 4 of engine state: the explicit call-return frame stack.
# local
def xaire_st_cstk(st: XaaeState) -> XaaeAnyList:
    return st[4]

# Reads slot 5 of engine state: the dynamic `h.catch.enter` handler stack.
# local
def xaire_st_kstk(st: XaaeState) -> XaaeAnyList:
    return st[5]

# Reads slot 6 of engine state: the active arena stack of `(gen-id . owner-fid)` pairs.
# macro
def xaire_st_astk(st):
    return [sym("vec-ref"), st, 6]

# Reads slot 7 of engine state: the next monotonic arena generation counter.
# macro
def xaire_st_ngen(st):
    return [sym("vec-ref"), st, 7]

# Reads slot 8 of engine state: the map of exited/dead arena generations for UAF detection.
# macro
def xaire_st_dgen(st):
    return [sym("vec-ref"), st, 8]

# Reads slot 9 of engine state: the map from 8-byte aligned heap addresses to owning arena generations.
# local
def xaire_st_agen(st: XaaeState) -> XaaeIntMap:
    return st[9]

# Reads slot 10 of engine state: the virtual memory map of 8-byte aligned addresses to words.
# macro
def xaire_st_mem(st):
    return [sym("vec-ref"), st, 10]

# Reads slot 11 of engine state: the virtual heap bump pointer.
# local
def xaire_st_hp(st: XaaeState):
    return st[11]

# Reads slot 12 of engine state: the simulated Thread Context slot map.
# macro
def xaire_st_tc(st):
    return [sym("vec-ref"), st, 12]

# Reads slot 13 of engine state: remaining execution fuel before trapping with `fuel`.
# macro
def xaire_st_fuel(st):
    return [sym("vec-ref"), st, 13]

# Reads slot 14 of engine state: the monotonic cycle counter returned by `l.cycles`.
# local
def xaire_st_cyc(st: XaaeState):
    return st[14]

# Reads slot 15 of engine state: the module `(data ...)` label-to-value map.
# macro
def xaire_st_data(st):
    return [sym("vec-ref"), st, 15]

# Reads slot 16 of engine state: the module function-name-to-record map.
# macro
def xaire_st_fmap(st):
    return [sym("vec-ref"), st, 16]

# Reads slot 17 of engine state: the `--check-facts` dynamic verification toggle.
# macro
def xaire_st_chkf(st):
    return [sym("vec-ref"), st, 17]

# Reads slot 18 of engine state: the next monotonic call frame id counter.
# local
def xaire_st_nfid(st: XaaeState) -> int:
    return st[18]

# Reads slot 19 of engine state: the current call frame id used to scope catch/arena frames and O(1) TCO.
# local
def xaire_st_cfid(st: XaaeState) -> int:
    return st[19]

# Reads slot 20 of engine state: the map from heap allocation base addresses to byte sizes for evacuation.
# local
def xaire_st_asize(st: XaaeState) -> XaaeIntMap:
    return st[20]

# Reads slot 21 of engine state: the active closure value exposed by `l.clo.self`.
# local
def xaire_st_cur_clo(st: XaaeState):
    return st[21]

# Advances engine state to the next block/PC/environment while decrementing fuel and incrementing cycles by 1.
# local
def xaire_st_with_pc(st: XaaeState, fn: list[Any], blk: list[Any], pc: int, env: XaaeEnvMap) -> XaaeState:
    return [
        fn,
        blk,
        pc,
        env,
        st[4],
        st[5],
        st[6],
        st[7],
        st[8],
        st[9],
        st[10],
        st[11],
        st[12],
        (st[13] - 1),
        (st[14] + 1),
        st[15],
        st[16],
        st[17],
        st[18],
        st[19],
        st[20],
        st[21]
    ]

# Updates engine state after a memory, heap, or TC mutation while charging the operation's fuel cost.
# local
def xaire_st_with_mem(st: XaaeState, pc: int, env: XaaeEnvMap, agen: XaaeIntMap, mem: XaaeMemMap, hp: Any, tc: XaaeMemMap, fuel_cost: Any, asize: XaaeIntMap) -> XaaeState:
    return [
        st[0],
        st[1],
        pc,
        env,
        st[4],
        st[5],
        st[6],
        st[7],
        st[8],
        agen,
        mem,
        hp,
        tc,
        (st[13] - fuel_cost),
        (st[14] + fuel_cost),
        st[15],
        st[16],
        st[17],
        st[18],
        st[19],
        asize,
        st[21]
    ]

# Unwraps an integer/pointer operand or returns a `type` trap naming the instruction.
def xaire_req_int(v: Any, op: str):
    n = xaire_unwrap_int(v)
    if numberp(n):
        return (True, n)
    else:
        return (None, [sym("trap"), "type", (op + ": expected integer/ptr, got " + xaire_format_val(v))])

# Unwraps an f64 operand or returns a `type` trap naming the instruction.
def xaire_req_f64(v: Any, op: str):
    x = xaire_unwrap_f64(v)
    if f64p(x):
        return (True, x)
    else:
        return (None, [sym("trap"), "type", (op + ": expected f64, got " + xaire_format_val(v))])

# Evaluates a parsed AIR operand via dense O(1) register-file indexing, preserving bound nil and operand traps.
# local
def xaire_eval_op(op: XaaeAnyList, env: XaaeEnvMap, mod_data: XaaeStrMap, valtypes: XaaeStrMap):
    __xar_case_k = head(op)
    if al_equal(__xar_case_k, sym("var")):
        r1 = tail(op)
        nm = head(r1)
        v = (
            (
                lambda r2:
                    (
                        lambda sl:
                            (al_at(env, sl) if (sl >= 2) else xaire_missing_operand)
                    )((head(r2) if pairp(r2) else al_map_get_or(al_at(env, 1), nm, -1)))
            )(tail(r1))
            if vecp(env)
            else al_map_get_or(env, nm, xaire_missing_operand)
        )
        if al_eq(v, xaire_missing_operand):
            return (None, [sym("trap"), "user", ("undefined SSA variable: " + nm)])
        else:
            return (True, v)
    elif al_equal(__xar_case_k, sym("imm-i")):
        return (True, xaire_mk_i64(head(tail(op))))
    elif al_equal(__xar_case_k, sym("imm-f")):
        return (True, xaire_mk_f64(head(tail(op))))
    elif al_equal(__xar_case_k, sym("imm-nil")):
        return (True, None)
    elif al_equal(__xar_case_k, sym("imm-t")):
        return (True, True)
    elif al_equal(__xar_case_k, sym("imm-sym")):
        return (True, string_to_symbol(head(tail(op))))
    elif al_equal(__xar_case_k, sym("imm-str")) or al_equal(__xar_case_k, sym("imm-quote")):
        return (True, head(tail(op)))
    elif al_equal(__xar_case_k, sym("imm-data")):
        lbl = head(tail(op))
        v = al_map_get_or(mod_data, lbl, xaire_missing_operand)
        if al_eq(v, xaire_missing_operand):
            return (None, [sym("trap"), "user", ("unknown data label: " + lbl)])
        else:
            return (True, v)
    else:
        return (None, [sym("trap"), "user", ("cannot evaluate operand " + format_sexp(op))])

# Collects long operand lists without growing the host stack, trapping at the first undefined operand.
# local
def xaire_eval_ops_loop(ops: XaaeAnyList, env: XaaeEnvMap, mod_data: XaaeStrMap, valtypes: XaaeStrMap, acc: XaaeAnyList):
    if (ops is None):
        return (True, reverse(acc))
    else:
        ok, v = xaire_eval_op(head(ops), env, mod_data, valtypes)
        if (ok is None):
            return (None, v)
        else:
            return xaire_eval_ops_loop(tail(ops), env, mod_data, valtypes, cons(v, acc))

# Build the common zero-, one- and two-operand lists directly, preserving left-to-right traps.
# local
def xaire_eval_ops(ops: XaaeAnyList, env: XaaeEnvMap, mod_data: XaaeStrMap, valtypes: XaaeStrMap):
    if (ops is None):
        return (True, None)
    else:
        ok, a = xaire_eval_op(head(ops), env, mod_data, valtypes)
        if (ok is None):
            return (None, a)
        else:
            rest = tail(ops)
            if (rest is None):
                return (True, [a])
            else:
                ok2, b = xaire_eval_op(head(rest), env, mod_data, valtypes)
                if (ok2 is None):
                    return (None, b)
                else:
                    tail_2 = tail(rest)
                    if (tail_2 is None):
                        return (True, [a, b])
                    else:
                        return xaire_eval_ops_loop(tail_2, env, mod_data, valtypes, [b, a])

# Determines an operand's static AIR type from `valtypes` (or immediate tag) for width-sensitive ops like `l.sext`/`l.store`.
def xaire_op_val_type(op: XaaeAnyList, valtypes: XaaeStrMap):
    tag = head(op)
    if al_eq(tag, sym("var")):
        return al_map_get_or(valtypes, nth(1, op), "val")
    elif al_eq(tag, sym("imm-i")):
        return "i64"
    elif al_eq(tag, sym("imm-f")):
        return "f64"
    else:
        return "val"

# Writes parameter bindings in place into a thawed register-file `!vec` with arity checking.
# local
# !unique: regs: (!vec any)
def xaire_bind_params_mut(params: XaaeAnyList, vals: XaaeAnyList, regs: list[Any], ctx: str):
    if ((params is None) and (vals is None)):
        return (True, regs)
    elif ((params is None) or (vals is None)):
        return (None, [sym("trap"), "arity", (ctx + ": parameter arity mismatch")])
    else:
        p = head(params)
        sl = nth(3, p)
        return xaire_bind_params_mut(tail(params), tail(vals), (map_put(regs, sl, head(vals)) if (sl >= 2) else regs), ctx)

# Writes parameter bindings into a string-keyed environment map in O(arity) with zero vector copies.
# local
def xaire_bind_params_map(params: XaaeAnyList, vals: XaaeAnyList, env: dict[Any, Any], ctx: str):
    if ((params is None) and (vals is None)):
        return (True, env)
    elif ((params is None) or (vals is None)):
        return (None, [sym("trap"), "arity", (ctx + ": parameter arity mismatch")])
    else:
        return xaire_bind_params_map(tail(params), tail(vals), map_put(env, head(head(params)), head(vals)), ctx)

# Binds all parameter names to argument values in parallel before fact checks so cross-param `(len-of ...)` sees new bindings.
# local
def xaire_bind_params_env(params: XaaeAnyList, vals: XaaeAnyList, env: XaaeEnvMap, ctx: str):
    if ((params is None) and (vals is None)):
        return (True, env)
    elif ((params is None) or (vals is None)):
        return (None, [sym("trap"), "arity", (ctx + ": parameter arity mismatch")])
    elif vecp(env):
        return xaire_bind_params_mut(params, vals, xaire_thaw_regs(env), ctx)
    else:
        return xaire_bind_params_map(params, vals, env, ctx)

# Runs `--check-facts` assertions on every parameter after the full parameter environment has been bound.
def xaire_check_params_facts(params: XaaeAnyList, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: str):
    if (params is None):
        return (True, None)
    else:
        p = head(params)
        nm = nth(0, p)
        facts = nth(2, p)
        if (facts is None):
            return xaire_check_params_facts(tail(params), env, dead_gens, mem, ctx)
        else:
            pv = (al_at(env, nth(3, p)) if vecp(env) else al_map_get_or(env, nm, xaire_missing_operand))
            ok, err = xaire_check_facts_list(pv, facts, env, dead_gens, mem, (ctx + " param " + nm))
            if (ok is None):
                return (None, err)
            else:
                return xaire_check_params_facts(tail(params), env, dead_gens, mem, ctx)

# Binds function or block parameters with arity checking and optional `--check-facts` verification.
def xaire_bind_params_loop(params: XaaeAnyList, vals: XaaeAnyList, env: XaaeEnvMap, chk_facts: bool, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: str):
    ok, nenv = xaire_bind_params_env(params, vals, env, ctx)
    if (ok is None):
        return (None, nenv)
    elif (chk_facts is None):
        return (True, nenv)
    else:
        ok2, err = xaire_check_params_facts(params, nenv, dead_gens, mem, ctx)
        if (ok2 is None):
            return (None, err)
        else:
            return (True, nenv)

# Writes multi-destination bindings into a thawed register-file `!vec` in place.
# local
# !unique: regs: (!vec any)
def xaire_bind_dsts_mut(dsts: XaaeAnyList, vals: XaaeAnyList, regs: list[Any], ctx: str):
    if (dsts is None):
        return (True, regs)
    elif (vals is None):
        return (None, [sym("trap"), "arity", (ctx + ": missing return value")])
    else:
        sl = nth(2, head(dsts))
        return xaire_bind_dsts_mut(tail(dsts), tail(vals), (map_put(regs, sl, head(vals)) if (sl >= 2) else regs), ctx)

# Writes multi-destination bindings into a string-keyed environment map in O(k).
# local
def xaire_bind_dsts_map(dsts: XaaeAnyList, vals: XaaeAnyList, env: dict[Any, Any], ctx: str):
    if (dsts is None):
        return (True, env)
    elif (vals is None):
        return (None, [sym("trap"), "arity", (ctx + ": missing return value")])
    else:
        return xaire_bind_dsts_map(tail(dsts), tail(vals), map_put(env, head(head(dsts)), head(vals)), ctx)

# Binds instruction SSA destinations to result values and checks trailing `(facts ...)` on dst0 only.
# local
def xaire_bind_dsts_loop(dsts: XaaeAnyList, vals: XaaeAnyList, env: XaaeEnvMap, facts: XaaeAnyList, chk_facts: bool, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: str):
    if (dsts is None):
        return (True, env)
    elif (vals is None):
        return (None, [sym("trap"), "arity", (ctx + ": missing return value")])
    elif (tail(dsts) is None):
        d = head(dsts)
        nm = head(d)
        v = head(vals)
        env1 = (
            (lambda sl: (vec_set(env, sl, v) if (sl >= 2) else env))(nth(2, d))
            if vecp(env)
            else map_put(env, nm, v)
        )
        if (al_truthy(chk_facts) and (not (facts is None))):
            ok, err = xaire_check_facts_list(v, facts, env1, dead_gens, mem, (ctx + " dst " + nm))
            if (ok is None):
                return (None, err)
            else:
                return (True, env1)
        else:
            return (True, env1)
    else:
        d0 = head(dsts)
        nm0 = head(d0)
        v0 = head(vals)
        ok1, env1 = (
    xaire_bind_dsts_mut(dsts, vals, xaire_thaw_regs(env), ctx)
    if vecp(env)
    else xaire_bind_dsts_map(dsts, vals, env, ctx)
)
        if (ok1 is None):
            return (None, env1)
        elif (al_truthy(chk_facts) and (not (facts is None))):
            ok2, err = xaire_check_facts_list(v0, facts, env1, dead_gens, mem, (ctx + " dst " + nm0))
            if (ok2 is None):
                return (None, err)
            else:
                return (True, env1)
        else:
            return (True, env1)

# Evaluates edge arguments, binds target block parameters (with parallel swap semantics), and transfers control.
def xaire_jump_to_blk(st: XaaeState, fn: list[Any], bname: str, edge_arg_ops: XaaeAnyList):
    blk_map = al_at(fn, 4)
    tblk = blk_map.get(bname)
    if (tblk is None):
        return (None, [sym("trap"), "user", ("unknown block: " + bname)])
    else:
        env = xaire_st_env(st)
        vt = al_at(fn, 6)
        mdata = xaire_st_data(st)
        ok, eargs = xaire_eval_ops(edge_arg_ops, env, mdata, vt)
        if (ok is None):
            return (None, eargs)
        else:
            ok2, nenv = xaire_bind_params_loop(al_at(tblk, 2), eargs, env, xaire_st_chkf(st), xaire_st_dgen(st), xaire_st_mem(st), (al_at(fn, 1) + ":" + bname))
            if (ok2 is None):
                return (None, nenv)
            else:
                return (True, xaire_st_with_pc(st, fn, tblk, 0, nenv))

# Pops any stale `h.catch.enter` entries owned by frames deeper than the returning frame id.
def xaire_drop_catches_for_frame(kstk: XaaeAnyList, rfid: int) -> XaaeAnyList:
    if (kstk is None):
        return None
    elif (nth(0, head(kstk)) > rfid):
        return xaire_drop_catches_for_frame(tail(kstk), rfid)
    else:
        return kstk

# Unwinds the arena stack down to a saved catch depth, marking all unwound arena generations dead.
def xaire_unwind_arenas_to(astk: XaaeArenaStack, target_depth: int, dgen: XaaeGenSet) -> tuple[XaaeArenaStack, XaaeGenSet]:
    if (xaire_list_len(astk) <= target_depth):
        return cons(astk, dgen)
    else:
        return xaire_unwind_arenas_to(tail(astk), target_depth, map_put(dgen, head(head(astk)), True))

# Tail-recursive 56-bit polynomial hash loop used to synthesize non-aliasing pseudo-addresses.
def xaire_str_hash56_loop(s: str, i: int, n: int, h: int) -> int:
    if (i >= n):
        return (1 + (h % 72057594037927935))
    else:
        return xaire_str_hash56_loop(s, al_wrap((i + 1)), n, (((h * 131) + (al_at(s, i) + 1)) % 72057594037927936))

# Computes a deterministic nonzero 56-bit hash for `l.val.bits` and `l.sym.addr` synthetic pointers.
def xaire_str_hash56(s: str) -> int:
    return xaire_str_hash56_loop(s, 0, al_len(s), 2166136261)

# Share boxed f64 arithmetic between AIR-H instructions and AIR-L runtime fallbacks.
def xaire_boxed_f64_binop(op: str, a: float, b: float, astk: XaaeArenaStack):
    return xaire_wrap_arena(
        ((a + b) if (al_equal(op, "h.add") or al_equal(op, "rt_add2") or al_equal(op, "rt_b_add")) else ((a - b) if (al_equal(op, "h.sub") or al_equal(op, "rt_sub2") or al_equal(op, "rt_b_sub")) else ((a * b) if (al_equal(op, "h.mul") or al_equal(op, "rt_mul2") or al_equal(op, "rt_b_mul")) else al_div(float(a), float(b))))),
        astk
    )

# Share the IEEE ordered comparisons admitted by the dynamic numeric operations.
def xaire_boxed_f64_cmp(op: str, a: float, b: float) -> bool:
    if (al_equal(op, "h.lt") or al_equal(op, "rt_b_lt")):
        return al_bool((a < b))
    elif (al_equal(op, "h.gt") or al_equal(op, "rt_b_gt")):
        return al_bool((a > b))
    else:
        return al_bool(al_num_eq(a, b))

# Map a later direct-fold step's slow path (`rt_add2_fold`, `rt_sub2_fold`, `rt_mul2_fold`) to its binary routine:
# both trap on a mixed f64/non-f64 pair (only the native diagnostic text differs), so they share one implementation.
def xaire_rt_fold_base(rname: str) -> str:
    if al_equal(rname, "rt_add2_fold"):
        return "rt_add2"
    elif al_equal(rname, "rt_sub2_fold"):
        return "rt_sub2"
    elif al_equal(rname, "rt_mul2_fold"):
        return "rt_mul2"
    else:
        return rname

# Implements runtime numeric binary routines (`rt_add2`, `rt_b_add`, etc.) with BigInt arena wrapping and div0 traps.
def xaire_rt_num_binop(rname: str, vals: XaaeAnyList, dgen: XaaeGenSet, astk: XaaeArenaStack, mem: XaaeMemMap):
    if (not al_num_eq(xaire_list_len(vals), 2)):
        return (None, [sym("trap"), "arity", (rname + " expects 2 args")])
    else:
        ok1, a = xaire_deref_mem(nth(0, vals), dgen, mem)
        if (ok1 is None):
            return (None, a)
        else:
            ok2, b = xaire_deref_mem(nth(1, vals), dgen, mem)
            if (ok2 is None):
                return (None, b)
            elif (numberp(a) and numberp(b)):
                if ((al_equal(rname, "rt_div2") or al_equal(rname, "rt_mod2")) and al_num_eq(b, 0)):
                    return (None, [sym("trap"), "div0", (rname + ": division by zero")])
                else:
                    r = ((a + b) if (al_equal(rname, "rt_add2") or al_equal(rname, "rt_b_add")) else ((a - b) if (al_equal(rname, "rt_sub2") or al_equal(rname, "rt_b_sub")) else ((a * b) if (al_equal(rname, "rt_mul2") or al_equal(rname, "rt_b_mul")) else (al_div(a, b) if al_equal(rname, "rt_div2") else (a % b)))))
                    return (True, [(r if al_truthy(xaire_fixnum_p(r)) else xaire_wrap_arena(r, astk))])
            elif (f64p(a) and f64p(b) and (not al_equal(rname, "rt_mod2"))):
                return (True, [xaire_boxed_f64_binop(rname, a, b, astk)])
            else:
                return (None, [sym("trap"), "type", (rname + " expects matching numbers")])

# Implements runtime numeric comparisons (`rt_b_lt`..`rt_b_num_eq`) over matching integers or f64s.
def xaire_rt_num_cmp(rname: str, vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap):
    if (not al_num_eq(xaire_list_len(vals), 2)):
        return (None, [sym("trap"), "arity", (rname + " expects 2 args")])
    else:
        ok1, a = xaire_deref_mem(nth(0, vals), dgen, mem)
        if (ok1 is None):
            return (None, a)
        else:
            ok2, b = xaire_deref_mem(nth(1, vals), dgen, mem)
            if (ok2 is None):
                return (None, b)
            elif (numberp(a) and numberp(b)):
                res = (al_bool((a < b)) if al_equal(rname, "rt_b_lt") else (al_bool((a <= b)) if al_equal(rname, "rt_b_le") else (al_bool((a > b)) if al_equal(rname, "rt_b_gt") else (al_bool((a >= b)) if al_equal(rname, "rt_b_ge") else al_bool(al_num_eq(a, b))))))
                return (True, [(True if al_truthy(res) else None)])
            elif (f64p(a) and f64p(b) and (not (al_equal(rname, "rt_b_le") or al_equal(rname, "rt_b_ge")))):
                return (True, [(True if al_truthy(xaire_boxed_f64_cmp(rname, a, b)) else None)])
            else:
                return (None, [sym("trap"), "type", (rname + " expects matching numbers")])

# Dereferences and bounds-checks `(str/slice, i, j)` arguments for `rt_slice_chk` and `rt_str_range_*` routines.
def xaire_check_str_range(s_op: Any, i_op: Any, j_op: Any, dgen: XaaeGenSet, opname: str):
    ok1, ds = xaire_deref(s_op, dgen)
    if (ok1 is None):
        return (None, ds)
    elif (not (stringp(ds) or al_truthy(slicep(ds)))):
        return (None, [sym("trap"), "type", (opname + ": expected string or slice")])
    else:
        s0 = (slice_to_string(ds) if al_truthy(slicep(ds)) else ds)
        slen = al_len(s0)
        ok2, di = xaire_deref(i_op, dgen)
        if (ok2 is None):
            return (None, di)
        else:
            ok3, dj = xaire_deref(j_op, dgen)
            if (ok3 is None):
                return (None, dj)
            elif ((not al_truthy(xaire_fixnum_p(di))) or
                (not al_truthy(xaire_fixnum_p(dj))) or
                (di < 0) or
                (di > dj) or
                (dj > slen)):
                return (None, [sym("trap"), "bounds", (opname + ": range out of bounds")])
            else:
                return (True, [s0, di, dj])

# Extracts total allocation byte size from the upper bits of an AIR-L heap object's header word.
def xaire_href_totb(addr: Any, mem: XaaeMemMap):
    w = mem.get(addr)
    if al_truthy(xaire_tag_head_p(w, sym("wraw"))):
        return al_div(nth(1, w), 256)
    elif numberp(w):
        return al_div(w, 256)
    else:
        return 0

# Reads all boxed `val` elements of a tag-5 heap vector href (header kind 104) into a host list.
def xaire_href_vec_to_list(mem: XaaeMemMap, addr: Any, i: int, n: int, acc: XaaeAnyList) -> XaaeAnyList:
    if (i >= n):
        return reverse(acc)
    else:
        return xaire_href_vec_to_list(mem, addr, al_wrap((i + 1)), n, cons(xaire_mem_load(mem, (addr + 16 + (i * 8)), "val"), acc))

# Unboxes an f64 from a host float, integer, tag-5 kind-216 heap f64 href, or tag-6 heap BigInt href.
def xaire_rt_unbox_f64(v: Any, dgen: XaaeGenSet, mem: XaaeMemMap):
    okd, dv = xaire_deref(v, dgen)
    if (okd is None):
        return (None, dv)
    elif f64p(dv):
        return (True, dv)
    elif numberp(dv):
        return (True, f64(dv))
    elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and al_num_eq(nth(2, dv), 5)):
        hk = xaire_href_hdr_kind(nth(1, dv), mem)
        if (numberp(hk) and al_num_eq(hk, 216)):
            return (True, xaire_unwrap_f64(xaire_mem_load(mem, (nth(1, dv) + 8), "f64")))
        else:
            return (None, [sym("trap"), "type", "expected f64 or number"])
    elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and al_num_eq(nth(2, dv), 6)):
        iv = xaire_href_bigint_val(nth(1, dv), mem)
        if numberp(iv):
            sign = xaire_unwrap_int(xaire_mem_load(mem, (nth(1, dv) + 8), "i64"))
            return (True, (xaire_f64_neg_zero() if (al_num_eq(iv, 0) and numberp(sign) and (sign < 0)) else f64(iv)))
        else:
            return (None, [sym("trap"), "type", "expected f64 or number"])
    else:
        return (None, [sym("trap"), "type", "expected f64 or number"])

# Dereferences an index argument and requires a 61-bit fixnum (or raw i64), rejecting BigInts and non-integers.
def xaire_req_fixnum(v: Any, dgen: XaaeGenSet, opname: str):
    ok, dv = xaire_deref(v, dgen)
    if (ok is None):
        return (None, dv)
    elif al_truthy(xaire_tag_head_p(dv, sym("xaire-i64"))):
        return (True, nth(1, dv))
    elif al_truthy(xaire_fixnum_p(dv)):
        return (True, dv)
    else:
        return (None, [sym("trap"), "type", (opname + ": index must be fixnum")])

# Evaluate string-find with the same index boundaries as the native runtime.
def xaire_rt_string_find(vals: XaaeAnyList, dgen: XaaeGenSet):
    if (not al_num_eq(xaire_list_len(vals), 3)):
        return (None, [sym("trap"), "arity", "rt_b_string_find expects 3 args"])
    else:
        okh, hay = xaire_deref(nth(0, vals), dgen)
        if (okh is None):
            return (None, hay)
        else:
            okn, needle = xaire_deref(nth(1, vals), dgen)
            if (okn is None):
                return (None, needle)
            elif (not (stringp(hay) and stringp(needle))):
                return (None, [sym("trap"), "type", "rt_b_string_find expects strings"])
            else:
                oki, start = xaire_req_fixnum(nth(2, vals), dgen, "rt_b_string_find")
                if (oki is None):
                    return (None, start)
                elif (start > al_len(hay)):
                    return (True, [-1])
                else:
                    from_ = (0 if (start < 0) else start)
                    return (True, [string_find(hay, needle, from_)])

# Wraps a negative string index by adding length and clamps the result into [0, slen] for `rt_b_substring`.
def xaire_clamp_str_idx(idx: int, slen: int) -> int:
    i1 = ((idx + slen) if (idx < 0) else idx)
    if (i1 < 0):
        return 0
    elif (i1 > slen):
        return slen
    else:
        return i1

# Cycle-guarded helper indexing a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
# local
def xaire_rt_nth_vis(i: int, xs: Any, dgen: XaaeGenSet, mem: XaaeMemMap, vis: XaaeGenSet):
    ok0, dv0 = xaire_deref(xs, dgen)
    if (ok0 is None):
        return (None, dv0)
    elif (al_truthy(xaire_tag_head_p(dv0, sym("xaire-href"))) and
        al_num_eq(nth(2, dv0), 1) and
        (not (mem is None))):
        addr = nth(1, dv0)
        if al_num_eq(i, 0):
            return (True, [xaire_mem_load(mem, (addr + 8), "val")])
        elif (addr in vis):
            return (None, [sym("trap"), "fuel", "cyclic heap list in nth"])
        else:
            return xaire_rt_nth_vis((i - 1), xaire_mem_load(mem, (addr + 16), "val"), dgen, mem, map_put(vis, addr, True))
    elif (pairp(dv0) and (not al_truthy(xaire_raw_p(dv0))) and (not al_truthy(xaire_special_val_p(dv0)))):
        if al_num_eq(i, 0):
            return (True, [head(dv0)])
        else:
            return xaire_rt_nth_vis((i - 1), tail(dv0), dgen, mem, vis)
    else:
        return (True, [None])

# Tail-recursively indexes a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
def xaire_rt_nth_loop(i: int, xs: Any, dgen: XaaeGenSet, mem: XaaeMemMap):
    return xaire_rt_nth_vis(i, xs, dgen, mem, {})

# Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
# local
def xaire_rt_reverse_vis(xs: Any, acc: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, vis: XaaeGenSet):
    ok0, dv0 = xaire_deref(xs, dgen)
    if (ok0 is None):
        return (None, dv0)
    elif (al_truthy(xaire_tag_head_p(dv0, sym("xaire-href"))) and
        al_num_eq(nth(2, dv0), 1) and
        (not (mem is None))):
        addr = nth(1, dv0)
        if (addr in vis):
            return (None, [sym("trap"), "fuel", "cyclic heap list in reverse"])
        else:
            return xaire_rt_reverse_vis(xaire_mem_load(mem, (addr + 16), "val"), cons(xaire_mem_load(mem, (addr + 8), "val"), acc), dgen, mem, map_put(vis, addr, True))
    elif (pairp(dv0) and (not al_truthy(xaire_raw_p(dv0))) and (not al_truthy(xaire_special_val_p(dv0)))):
        return xaire_rt_reverse_vis(tail(dv0), cons(head(dv0), acc), dgen, mem, vis)
    else:
        return (True, acc)

# Tail-recursively reverses a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
def xaire_rt_reverse_loop(xs: Any, acc: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap):
    return xaire_rt_reverse_vis(xs, acc, dgen, mem, {})

# Converts an f64 to a signed 64-bit integer with exact IEEE-754 range checks matching `rt_b_f64_to_int`.
def xaire_rt_f64_to_int(fv: float, astk: XaaeArenaStack):
    bits = xaire_f64_to_bits(fv)
    abs_bits = (bits % xaire_i64_half())
    if (abs_bits >= 4890909195324358656):
        if al_num_eq(bits, 14114281232179134464):
            return (True, [xaire_wrap_arena(xaire_i64_min(), astk)])
        else:
            return (None, [sym("trap"), "overflow", "f64->int: value is NaN, infinite, or outside the 64-bit integer range"])
    else:
        iv = f64_to_int(fv)
        return (True, [(iv if al_truthy(xaire_fixnum_p(iv)) else xaire_wrap_arena(iv, astk))])

# Resolve packed-vector, slice and builder entries to the trusted host builtins and their arities.
def xaire_packed_rt_spec(rname: str):
    match rname:
        case "rt_b_i64_vec_from_list":
            return cons(1, i64_vec_from_list)
        case "rt_b_i64_vec_make":
            return cons(2, i64_vec_make)
        case "rt_b_i64_vecp":
            return cons(1, i64_vecp)
        case "rt_b_i64_vec_len":
            return cons(1, i64_vec_len)
        case "rt_b_i64_vec_ref":
            return cons(2, i64_vec_ref)
        case "rt_b_i64_vec_set" | "rt_fbip_i64_vec_set":
            return cons(3, i64_vec_set)
        case "rt_b_i64_vec_sum":
            return cons(1, i64_vec_sum)
        case "rt_b_f64_vec_from_list":
            return cons(1, f64_vec_from_list)
        case "rt_b_f64_vecp":
            return cons(1, f64_vecp)
        case "rt_b_f64_vec_len":
            return cons(1, f64_vec_len)
        case "rt_b_f64_vec_ref":
            return cons(2, f64_vec_ref)
        case "rt_b_f64_vec_set" | "rt_fbip_f64_vec_set":
            return cons(3, f64_vec_set)
        case "rt_b_f64_vec_sum":
            return cons(1, f64_vec_sum)
        case "rt_b_f64_vec_dot":
            return cons(2, f64_vec_dot)
        case "rt_b_f64_vec_add":
            return cons(2, f64_vec_add)
        case "rt_b_f64_vec_mul":
            return cons(2, f64_vec_mul)
        case "rt_b_f64_vec_scale":
            return cons(2, f64_vec_scale)
        case "rt_b_f64_vec_axpy" | "rt_fbip_f64_vec_axpy":
            return cons(3, f64_vec_axpy)
        case "rt_b_f32_vec_from_list":
            return cons(1, f32_vec_from_list)
        case "rt_b_f32_vec_make":
            return cons(2, f32_vec_make)
        case "rt_b_f64_vec_make":
            return cons(2, f64_vec_make)
        case "rt_b_f32_vecp":
            return cons(1, f32_vecp)
        case "rt_b_f32_vec_len":
            return cons(1, f32_vec_len)
        case "rt_b_f32_vec_ref":
            return cons(2, f32_vec_ref)
        case "rt_b_f32_vec_set" | "rt_fbip_f32_vec_set":
            return cons(3, f32_vec_set)
        case "rt_b_f32_vec_sum":
            return cons(1, f32_vec_sum)
        case "rt_b_f32_vec_dot":
            return cons(2, f32_vec_dot)
        case "rt_b_f32_vec_add":
            return cons(2, f32_vec_add)
        case "rt_b_f32_vec_scale":
            return cons(2, f32_vec_scale)
        case "rt_b_i32_vec_from_list":
            return cons(1, i32_vec_from_list)
        case "rt_b_i32_vec_make":
            return cons(2, i32_vec_make)
        case "rt_b_i32_vecp":
            return cons(1, i32_vecp)
        case "rt_b_i32_vec_len":
            return cons(1, i32_vec_len)
        case "rt_b_i32_vec_ref":
            return cons(2, i32_vec_ref)
        case "rt_b_i32_vec_set" | "rt_fbip_i32_vec_set":
            return cons(3, i32_vec_set)
        case "rt_b_i32_vec_sum":
            return cons(1, i32_vec_sum)
        case "rt_b_i32_vec_dot":
            return cons(2, i32_vec_dot)
        case "rt_b_i32_vec_add":
            return cons(2, i32_vec_add)
        case "rt_b_u8_vec_from_list":
            return cons(1, u8_vec_from_list)
        case "rt_b_u8_vec_make":
            return cons(2, u8_vec_make)
        case "rt_b_u8_vecp":
            return cons(1, u8_vecp)
        case "rt_b_u8_vec_len":
            return cons(1, u8_vec_len)
        case "rt_b_u8_vec_ref":
            return cons(2, u8_vec_ref)
        case "rt_b_u8_vec_set" | "rt_fbip_u8_vec_set":
            return cons(3, u8_vec_set)
        case "rt_b_u8_vec_u16_at":
            return cons(2, u8_vec_u16_at)
        case "rt_b_u8_vec_u32_at":
            return cons(2, u8_vec_u32_at)
        case "rt_b_u8_vec_u56_at":
            return cons(2, u8_vec_u56_at)
        case "rt_b_u8_vec_set_u16" | "rt_fbip_u8_vec_set_u16":
            return cons(3, u8_vec_set_u16)
        case "rt_b_u8_vec_set_u32" | "rt_fbip_u8_vec_set_u32":
            return cons(3, u8_vec_set_u32)
        case "rt_b_u8_vec_set_u56" | "rt_fbip_u8_vec_set_u56":
            return cons(3, u8_vec_set_u56)
        case "rt_b_u8_vec_copy" | "rt_fbip_u8_vec_copy":
            return cons(5, u8_vec_copy)
        case "rt_b_u8_vec_fill" | "rt_fbip_u8_vec_fill":
            return cons(4, u8_vec_fill)
        case "rt_b_u8_vec_eq_range":
            return cons(5, u8_vec_eq_range)
        case "rt_b_u8_vec_sum":
            return cons(1, u8_vec_sum)
        case "rt_b_u8_vec_find":
            return cons(3, u8_vec_find)
        case "rt_b_slice":
            return cons(3, slice)
        case "rt_b_slicep":
            return cons(1, slicep)
        case "rt_b_slice_len":
            return cons(1, slice_len)
        case "rt_b_slice_ref":
            return cons(2, slice_ref)
        case "rt_b_slice_to_string":
            return cons(1, slice_to_string)
        case "rt_b_slice_to_symbol":
            return cons(1, slice_to_symbol)
        case "rt_b_slice_eq":
            return cons(2, slice_eq)
        case "rt_b_strbuf_new":
            return cons(1, strbuf_new)
        case "rt_b_strbuf_len":
            return cons(1, strbuf_len)
        case "rt_b_strbuf_to_str" | "rt_fbip_strbuf_to_str":
            return cons(1, strbuf_to_str)
        case "rt_b_strbuf_push_byte" | "rt_fbip_strbuf_push_byte":
            return cons(2, strbuf_push_byte_bang)
        case "rt_b_strbuf_push_str" | "rt_fbip_strbuf_push_str":
            return cons(2, strbuf_push_str_bang)
        case "rt_b_strbuf_push_slice" | "rt_fbip_strbuf_push_slice":
            return cons(4, strbuf_push_slice_bang)
        case "rt_b_strbuf_push_backref" | "rt_fbip_strbuf_push_backref":
            return cons(3, strbuf_push_backref_bang)
        case "rt_b_strbuf_push_i64" | "rt_fbip_strbuf_push_i64":
            return cons(2, strbuf_push_i64_bang)
        case "rt_b_strbuf_push_u16" | "rt_fbip_strbuf_push_u16":
            return cons(2, strbuf_push_u16_bang)
        case "rt_b_strbuf_push_u32" | "rt_fbip_strbuf_push_u32":
            return cons(2, strbuf_push_u32_bang)
        case "rt_b_strbuf_push_u56" | "rt_fbip_strbuf_push_u56":
            return cons(2, strbuf_push_u56_bang)
        case "rt_b_strbuf_push_u64" | "rt_fbip_strbuf_push_u64":
            return cons(2, strbuf_push_u64_bang)
        case "rt_b_strbuf_push_f64" | "rt_fbip_strbuf_push_f64":
            return cons(2, strbuf_push_f64_bang)
        case "rt_b_strbuf_push_f32" | "rt_fbip_strbuf_push_f32":
            return cons(2, strbuf_push_f32_bang)
        case "rt_b_strbuf_clear" | "rt_fbip_strbuf_clear":
            return cons(1, strbuf_clear_bang)
        case "rt_b_f64_to_bits":
            return cons(1, f64_to_bits)
        case "rt_b_bits_to_f64":
            return cons(1, bits_to_f64)
        case "rt_b_i64_popcnt":
            return cons(1, i64_popcnt)
        case "rt_b_i64_ctz":
            return cons(1, i64_ctz)
        case "rt_b_i64_clz":
            return cons(1, i64_clz)
        case "rt_b_crc32_ieee_str":
            return cons(4, crc32_ieee_str)
        case "rt_b_crc32_ieee_u8_vec":
            return cons(4, crc32_ieee_u8_vec)
        case "rt_b_adler32_update":
            return cons(4, adler32_update)
        case "rt_b_adler32_combine":
            return cons(3, adler32_combine)
        case _:
            return xaire_packed_rt_spec_ext(rname)

# Resolve u64 word-arithmetic, u8-vec blit/copy-str, and sha256-slice runtime entries to host builtins.
# local
def xaire_packed_rt_spec_ext(rname: str):
    match rname:
        case "rt_b_u8_vec_copy_str" | "rt_fbip_u8_vec_copy_str":
            return cons(3, u8_vec_copy_str)
        case "rt_b_u8_vec_copy_str_2d" | "rt_fbip_u8_vec_copy_str_2d":
            return cons(5, u8_vec_copy_str_2d)
        case "rt_b_u8_vec_blit_2d" | "rt_fbip_u8_vec_blit_2d":
            return cons(8, u8_vec_blit_2d)
        case "rt_b_bytes_sha256_slice":
            return cons(4, bytes_sha256_slice)
        case "rt_b_u64":
            return cons(1, u64)
        case "rt_b_u64_to_i64":
            return cons(1, u64_to_i64)
        case "rt_b_u64_not":
            return cons(1, u64_not)
        case "rt_b_u64_bswap":
            return cons(1, u64_bswap)
        case "rt_b_u64_add":
            return cons(2, u64_plus_)
        case "rt_b_u64_sub":
            return cons(2, u64_)
        case "rt_b_u64_mul":
            return cons(2, u64_star_)
        case "rt_b_u64_mulhi":
            return cons(2, u64_mulhi)
        case "rt_b_u64_div":
            return cons(2, u64_div)
        case "rt_b_u64_rem":
            return cons(2, u64_rem)
        case "rt_b_u64_add_carry":
            return cons(2, u64_add_carry)
        case "rt_b_u64_sub_borrow":
            return cons(2, u64_sub_borrow)
        case "rt_b_u64_and":
            return cons(2, u64_and)
        case "rt_b_u64_or":
            return cons(2, u64_or)
        case "rt_b_u64_xor":
            return cons(2, u64_xor)
        case "rt_b_u64_shl":
            return cons(2, u64_shl)
        case "rt_b_u64_shr":
            return cons(2, u64_shr)
        case "rt_b_u64_sar":
            return cons(2, u64_sar)
        case "rt_b_u64_rotl":
            return cons(2, u64_rotl)
        case "rt_b_u64_rotr":
            return cons(2, u64_rotr)
        case "rt_b_u64_eq":
            return cons(2, u64_eq_)
        case "rt_b_u64_lt":
            return cons(2, u64_lt_)
        case "rt_b_u64_le":
            return cons(2, u64_lt__eq_)
        case "rt_b_u64_gt":
            return cons(2, u64_gt_)
        case "rt_b_u64_ge":
            return cons(2, u64_gt__eq_)
        case _:
            return None

# Check arena liveness before reifying a tag-1 heap cell or boxed lane from AIR-L memory.
def xaire_packed_deref(x: Any, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap):
    ok, dv = xaire_deref_live_href(x, dgen, agen)
    if (ok is None):
        return (None, dv)
    else:
        return xaire_deref_mem(dv, dgen, mem)

# Dismantle the VM list spine first (including AIR-L heap pairs); never send VM wrappers to the host builtin.
def xaire_packed_list(xs: Any, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, acc: XaaeAnyList):
    ok, dv = xaire_packed_deref(xs, dgen, agen, mem)
    if (ok is None):
        return (None, dv)
    elif (dv is None):
        return (True, reverse(acc))
    elif (pairp(dv) and (not al_truthy(xaire_raw_p(dv))) and (not al_truthy(xaire_special_val_p(dv)))):
        return xaire_packed_list(tail(dv), dgen, agen, mem, cons(head(dv), acc))
    else:
        return (None, [sym("trap"), "pair", "Expected pair"])

# Dereference argument values, reifying boxed f64 and preserving any VM arena-lifetime trap.
def xaire_packed_args(xs: XaaeAnyList, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, acc: XaaeAnyList):
    if (xs is None):
        return (True, reverse(acc))
    else:
        ok, dv = xaire_packed_deref(head(xs), dgen, agen, mem)
        if (ok is None):
            return (None, dv)
        else:
            return xaire_packed_args(tail(xs), dgen, agen, mem, cons(dv, acc))

# Recover the native error type name for a virtual value passed to the host as a wrapper.
# local
def xaire_virtual_type_name(v: Any, mem: XaaeMemMap) -> str | None:
    if al_truthy(xaire_tag_head_p(v, sym("xaire-clo"))):
        return "function"
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-struct"))):
        if al_equal(nth(1, v), "vec"):
            return "vec"
        else:
            return "struct"
    elif (al_truthy(xaire_tag_head_p(v, sym("xaire-fut"))) or
        al_truthy(xaire_tag_head_p(v, sym("xaire-hamt-fallback")))):
        return "object"
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-href"))):
        __xar_case_k = nth(2, v)
        if al_equal(__xar_case_k, 1):
            return "pair"
        elif al_equal(__xar_case_k, 2):
            return "string"
        elif al_equal(__xar_case_k, 3):
            return "symbol"
        elif al_equal(__xar_case_k, 4):
            return "function"
        elif al_equal(__xar_case_k, 6):
            return "integer"
        elif al_equal(__xar_case_k, 5):
            __xar_case_k_2 = xaire_href_hdr_kind(nth(1, v), mem)
            if al_equal(__xar_case_k_2, 56):
                return "f64-vec"
            elif al_equal(__xar_case_k_2, 72):
                return "pid"
            elif al_equal(__xar_case_k_2, 88):
                return "f32-vec"
            elif al_equal(__xar_case_k_2, 104):
                return "vec"
            elif al_equal(__xar_case_k_2, 120) or al_equal(__xar_case_k_2, 152):
                return "struct"
            elif al_equal(__xar_case_k_2, 136):
                return "i64-vec"
            elif al_equal(__xar_case_k_2, 168):
                return "map"
            elif al_equal(__xar_case_k_2, 184):
                return "i32-vec"
            elif al_equal(__xar_case_k_2, 200):
                return "slice"
            elif al_equal(__xar_case_k_2, 216):
                return "f64"
            elif al_equal(__xar_case_k_2, 248):
                return "u8-vec"
            else:
                return "object"
        else:
            return "object"
    elif al_truthy(else_):
        return None
    else:
        return None

# Run a checked host builtin and translate its native error into a catchable interpreter trap.
# !caps: !try
def xaire_packed_apply(rname: str, f, args: XaaeAnyList, astk: XaaeArenaStack, mem: XaaeMemMap):
    r = xa_try((lambda : f(*args)))
    if al_eq(r[0], sym("ok")):
        v = r[1]
        return (True, [
            (
                v
                if ((v is None) or symbolp(v) or al_truthy(xaire_fixnum_p(v)))
                else xaire_wrap_arena(v, astk)
            )
        ])
    else:
        raw = r[1]
        n = (al_len(raw) if stringp(raw) else 0)
        msg = (
            al_sub(raw, 0, al_wrap((n - 1)))
            if ((n > 0) and al_num_eq(al_at(raw, al_wrap((n - 1))), 10))
            else raw
        )
        kind = ("bounds" if (al_equal(msg, "Index out of bounds") or
            (stringp(msg) and
                (al_len(msg) >= 24) and
                al_equal(al_sub(msg, 0, 24), "Vector size out of range"))) else ("pair" if al_equal(msg, "Expected pair") else ("div0" if al_equal(msg, "Division by zero") else "type")))
        bits_op = (al_equal(rname, "rt_b_f64_to_bits") or al_equal(rname, "rt_b_bits_to_f64"))
        strbuf_op = (
            bits_op
            if al_truthy(bits_op)
            else al_or(string_eq_at(rname, 0, "rt_b_strbuf_"), lambda: string_eq_at(rname, 0, "rt_fbip_strbuf_"))
        )
        prefix = (None if (not (al_truthy(strbuf_op) and stringp(msg))) else ("strbuf: expected builder, got " if al_truthy(string_eq_at(msg, 0, "strbuf: expected builder, got ")) else ("expected an f64 value, got " if (al_truthy(string_eq_at(msg, 0, "expected an f64 value, got ")) and
            (al_truthy(bits_op) or pairp(tail(args)))) else (None if al_truthy(else_) else None))))
        virtual_type = (None if (prefix is None) else (xaire_virtual_type_name(head(args), mem) if (al_truthy(bits_op) or al_truthy(string_eq_at(prefix, 0, "strbuf"))) else (xaire_virtual_type_name(head(tail(args)), mem) if al_truthy(else_) else None)))
        return (None, [
            sym("trap"),
            kind,
            ((prefix + virtual_type + "\n") if al_truthy(virtual_type) else (raw if al_truthy(strbuf_op) else (msg if al_truthy(else_) else None)))
        ])

# Dispatch constructor and accessor calls through the same fallback for AIR-H, AIR-L and builtin closures.
# !caps: !try
def xaire_call_packed_rt(rname: str, spec, vals: XaaeAnyList, st: XaaeState):
    argc = head(spec)
    f = tail(spec)
    dgen = xaire_st_dgen(st)
    agen = xaire_st_agen(st)
    mem = xaire_st_mem(st)
    astk = xaire_st_astk(st)
    if (not al_num_eq(xaire_list_len(vals), argc)):
        return (None, [sym("trap"), "arity", (rname + " expects " + str(argc) + " args")])
    elif ((al_len(rname) >= 10) and
        al_equal(al_sub(rname, al_wrap((al_len(rname) - 10)), al_len(rname)), "_from_list")):
        ok, xs = xaire_packed_list(head(vals), dgen, agen, mem, None)
        if (ok is None):
            return (None, xs)
        else:
            ok2, elems = xaire_packed_args(xs, dgen, agen, mem, None)
            if (ok2 is None):
                return (None, elems)
            else:
                return xaire_packed_apply(rname, f, [elems], astk, mem)
    else:
        ok, args = xaire_packed_args(vals, dgen, agen, mem, None)
        if (ok is None):
            return (None, args)
        else:
            return xaire_packed_apply(rname, f, args, astk, mem)

# Recognize the same byte primitives from a direct runtime call or a first-class builtin closure.
def xaire_byte_op(key: str):
    match key:
        case "bytes-byte" | "rt_b_bytes_byte":
            return ["rt_b_bytes_byte", 1, sym("byte")]
        case "bytes-u32" | "rt_b_bytes_u32":
            return ["rt_b_bytes_u32", 1, sym("u32")]
        case "bytes-u64" | "rt_b_bytes_u64":
            return ["rt_b_bytes_u64", 1, sym("u64")]
        case "bytes-concat" | "rt_b_bytes_concat":
            return ["rt_b_bytes_concat", 1, sym("concat")]
        case "bytes-u32-at" | "rt_b_bytes_u32_at":
            return ["rt_b_bytes_u32_at", 2, sym("u32-at"), 4]
        case "bytes-u16-at" | "rt_b_bytes_u16_at":
            return ["rt_b_bytes_u16_at", 2, sym("u16-at"), 2]
        case "bytes-u56-at" | "rt_b_bytes_u56_at":
            return ["rt_b_bytes_u56_at", 2, sym("u56-at"), 7]
        case "bytes-u16be-at" | "rt_b_bytes_u16be_at":
            return ["rt_b_bytes_u16be_at", 2, sym("u16be-at"), 2]
        case "bytes-u32be-at" | "rt_b_bytes_u32be_at":
            return ["rt_b_bytes_u32be_at", 2, sym("u32be-at"), 4]
        case "bytes-f64-at" | "rt_b_bytes_f64_at":
            return ["rt_b_bytes_f64_at", 2, sym("f64-at"), 8]
        case "bytes-f32-at" | "rt_b_bytes_f32_at":
            return ["rt_b_bytes_f32_at", 2, sym("f32-at"), 4]
        case "bytes-f64be-at" | "rt_b_bytes_f64be_at":
            return ["rt_b_bytes_f64be_at", 2, sym("f64be-at"), 8]
        case "bytes-u64-at" | "rt_b_bytes_u64_at":
            return ["rt_b_bytes_u64_at", 2, sym("u64-at"), 8]
        case "bytes-i64-at" | "rt_b_bytes_i64_at":
            return ["rt_b_bytes_i64_at", 2, sym("i64-at"), 8]
        case "bytes-patch-u32" | "rt_b_bytes_patch_u32":
            return ["rt_b_bytes_patch_u32", 3, sym("patch"), 4]
        case "bytes-skip-ws" | "rt_b_bytes_skip_ws":
            return ["rt_b_bytes_skip_ws", 2, sym("ws")]
        case "bytes-scan-atom" | "rt_b_bytes_scan_atom":
            return ["rt_b_bytes_scan_atom", 2, sym("atom")]
        case "bytes-find-byte" | "rt_b_bytes_find_byte":
            return ["rt_b_bytes_find_byte", 3, sym("find")]
        case "bytes-find-non-ascii" | "rt_b_bytes_find_non_ascii":
            return ["rt_b_bytes_find_non_ascii", 2, sym("non-ascii")]
        case "bytes-find-html-special" | "rt_b_bytes_find_html_special":
            return ["rt_b_bytes_find_html_special", 2, sym("html")]
        case "bytes-find-byte-in" | "rt_b_bytes_find_byte_in":
            return ["rt_b_bytes_find_byte_in", 4, sym("find-in")]
        case "bytes-find-json-special" | "rt_b_bytes_find_json_special":
            return ["rt_b_bytes_find_json_special", 3, sym("special")]
        case "bytes-skip-json-ws" | "rt_b_bytes_skip_json_ws":
            return ["rt_b_bytes_skip_json_ws", 3, sym("json-ws")]
        case "bytes-write-file" | "rt_b_bytes_write_file":
            return ["rt_b_bytes_write_file", 3, sym("write")]
        case "bytes-xxh32" | "rt_b_bytes_xxh32":
            return ["rt_b_bytes_xxh32", 4, sym("xxh32")]
        case "bytes-xxh64" | "rt_b_bytes_xxh64":
            return ["rt_b_bytes_xxh64", 4, sym("xxh64")]
        case "bytes-xxh64-low" | "rt_b_bytes_xxh64_low":
            return ["rt_b_bytes_xxh64_low", 4, sym("xxh64-low")]
        case _:
            return None

# Interpret the range hashes like the native rt_w1d_xxh_entry: a string ("Expected string"), then three exact
# integers ("Expected integer"), then 0 <= start <= end <= (len s); the host builtin hashes the range and a BigInt
# XXH64 is arena-wrapped like every interpreted allocation.
def xaire_byte_xxh(op: str, args: XaaeAnyList, dgen: XaaeGenSet, astk: XaaeArenaStack, mem: XaaeMemMap):
    ok_s, s = xaire_deref_mem(nth(0, args), dgen, mem)
    ok_a, a = xaire_deref_mem(nth(1, args), dgen, mem)
    ok_b, b = xaire_deref_mem(nth(2, args), dgen, mem)
    ok_k, k = xaire_deref_mem(nth(3, args), dgen, mem)
    if (ok_s is None):
        return (None, s)
    elif (ok_a is None):
        return (None, a)
    elif (ok_b is None):
        return (None, b)
    elif (ok_k is None):
        return (None, k)
    elif (not stringp(s)):
        return (None, [sym("trap"), "type", "Expected string"])
    elif (not (al_truthy(integerp(a)) and al_truthy(integerp(b)) and al_truthy(integerp(k)))):
        return (None, [sym("trap"), "type", "Expected integer"])
    elif ((not al_truthy(fixnump(a))) or
        (not al_truthy(fixnump(b))) or
        (a < 0) or
        (b < a) or
        (b > al_len(s))):
        return (None, [sym("trap"), "bounds", "Index out of bounds"])
    else:
        h = (lambda __xar_k: (bytes_xxh32(s, a, b, k) if al_equal(__xar_k, sym("xxh32")) else (bytes_xxh64(s, a, b, k) if al_equal(__xar_k, sym("xxh64")) else bytes_xxh64_low(s, a, b, k))))(op)
        return (True, [(h if al_truthy(fixnump(h)) else xaire_wrap_arena(h, astk))])

# Resolve the interpreted cons spine and each arena-wrapped string before concatenating.
def xaire_byte_concat(xs: Any, dgen: XaaeGenSet, mem: XaaeMemMap, acc: XaaeStrList):
    ok, rest = xaire_deref_mem(xs, dgen, mem)
    if (ok is None):
        return (None, rest)
    elif (rest is None):
        return (True, bytes_concat(reverse(acc)))
    elif ((not pairp(rest)) or al_truthy(xaire_raw_p(rest)) or al_truthy(xaire_special_val_p(rest))):
        return (None, [sym("trap"), "type", "Expected pair"])
    else:
        ok_item, item = xaire_deref_mem(head(rest), dgen, mem)
        if (ok_item is None):
            return (None, item)
        elif (not stringp(item)):
            return (None, [sym("trap"), "type", "Expected string"])
        else:
            return xaire_byte_concat(tail(rest), dgen, mem, cons(item, acc))

# Distinguish reader/patch range checks from scanner offsets (which clamp in the native primitive).
def xaire_byte_indexed(op: str, width: Any, text: str, args: XaaeAnyList, dgen: XaaeGenSet, astk: XaaeArenaStack, mem: XaaeMemMap):
    ok, i = xaire_deref_mem(head(args), dgen, mem)
    if (ok is None):
        return (None, i)
    elif ((not al_truthy(xaire_fixnum_p(i))) or
        (al_truthy(width) and ((i < 0) or ((i + width) > al_len(text))))):
        return (None, [sym("trap"), "bounds", "Index out of bounds"])
    elif al_eq(op, sym("ws")):
        return (True, [bytes_skip_ws(text, i)])
    elif al_eq(op, sym("atom")):
        return (True, [bytes_scan_atom(text, i)])
    elif al_eq(op, sym("html")):
        return (True, [bytes_find_html_special(text, i)])
    elif al_eq(op, sym("non-ascii")):
        if ((i < 0) or (i > al_len(text))):
            return (None, [sym("trap"), "bounds", "Index out of bounds"])
        else:
            return (True, [bytes_find_non_ascii(text, i)])
    elif al_eq(op, sym("patch")):
        ok_value, n = xaire_deref_mem(head(tail(args)), dgen, mem)
        if (ok_value is None):
            return (None, n)
        elif (not numberp(n)):
            return (None, [sym("trap"), "type", "Expected integer"])
        else:
            return (True, [xaire_wrap_arena(bytes_patch_u32(text, i, (n % 4294967296)), astk)])
    elif (al_eq(op, sym("find-in")) or al_eq(op, sym("special")) or al_eq(op, sym("json-ws"))):
        ok_end, end = xaire_deref_mem(head(tail(args)), dgen, mem)
        if (ok_end is None):
            return (None, end)
        elif (not al_truthy(xaire_fixnum_p(end))):
            return (None, [sym("trap"), "bounds", "Index out of bounds"])
        elif al_eq(op, sym("special")):
            return (True, [bytes_find_json_special(text, i, end)])
        elif al_eq(op, sym("json-ws")):
            return (True, [bytes_skip_json_ws(text, i, end)])
        else:
            ok_byte, n = xaire_deref_mem(nth(2, args), dgen, mem)
            if (ok_byte is None):
                return (None, n)
            elif (not al_truthy(xaire_fixnum_p(n))):
                return (None, [sym("trap"), "bounds", "Index out of bounds"])
            else:
                return (True, [bytes_find_byte_in(text, i, end, n)])
    elif al_eq(op, sym("find")):
        ok_byte, n = xaire_deref_mem(head(tail(args)), dgen, mem)
        if (ok_byte is None):
            return (None, n)
        elif (not al_truthy(xaire_fixnum_p(n))):
            return (None, [sym("trap"), "bounds", "Index out of bounds"])
        else:
            return (True, [bytes_find_byte(text, i, n)])
    else:
        n = (lambda __xar_k: (bytes_u32_at(text, i) if al_equal(__xar_k, sym("u32-at")) else (bytes_u64_at(text, i) if al_equal(__xar_k, sym("u64-at")) else (bytes_u16_at(text, i) if al_equal(__xar_k, sym("u16-at")) else (bytes_u56_at(text, i) if al_equal(__xar_k, sym("u56-at")) else (bytes_u16be_at(text, i) if al_equal(__xar_k, sym("u16be-at")) else (bytes_u32be_at(text, i) if al_equal(__xar_k, sym("u32be-at")) else (bytes_f64_at(text, i) if al_equal(__xar_k, sym("f64-at")) else (bytes_f32_at(text, i) if al_equal(__xar_k, sym("f32-at")) else (bytes_f64be_at(text, i) if al_equal(__xar_k, sym("f64be-at")) else bytes_i64_at(text, i)))))))))))(op)
        return (True, [(n if al_truthy(xaire_fixnum_p(n)) else xaire_wrap_arena(n, astk))])

# Interpret pure binary primitives without bypassing the interpreter's ban on host filesystem writes.
def xaire_call_byte_op(spec: XaaeAnyList, args: XaaeAnyList, st: XaaeState):
    rname = head(spec)
    arity = nth(1, spec)
    op = nth(2, spec)
    dgen = xaire_st_dgen(st)
    mem = xaire_st_mem(st)
    astk = xaire_st_astk(st)
    if (not al_num_eq(xaire_list_len(args), arity)):
        return (None, [sym("trap"), "arity", (rname + " expects " + str(arity) + " args")])
    elif al_eq(op, sym("write")):
        return (None, [sym("trap"), "cap", "bytes-write-file not permitted in interpreter"])
    elif al_eq(op, sym("concat")):
        ok, text = xaire_byte_concat(head(args), dgen, mem, None)
        if (ok is None):
            return (None, text)
        else:
            return (True, [xaire_wrap_arena(text, astk)])
    elif (al_eq(op, sym("xxh32")) or al_eq(op, sym("xxh64")) or al_eq(op, sym("xxh64-low"))):
        return xaire_byte_xxh(op, args, dgen, astk, mem)
    elif al_eq(op, sym("find-in")):
        ok_byte, n = xaire_deref_mem(nth(3, args), dgen, mem)
        if (ok_byte is None):
            return (None, n)
        elif (not al_truthy(xaire_fixnum_p(n))):
            return (None, [sym("trap"), "bounds", "Index out of bounds"])
        else:
            ok, v = xaire_deref_mem(head(args), dgen, mem)
            if (ok is None):
                return (None, v)
            elif (not stringp(v)):
                return (None, [sym("trap"), "type", "Expected string"])
            else:
                return xaire_byte_indexed(op, nth(3, spec), v, tail(args), dgen, astk, mem)
    else:
        ok, v = xaire_deref_mem(head(args), dgen, mem)
        if (ok is None):
            return (None, v)
        elif al_num_eq(arity, 1):
            if (not numberp(v)):
                return (None, [sym("trap"), "type", "Expected integer"])
            else:
                text = (lambda __xar_k: (bytes_byte((v % 256)) if al_equal(__xar_k, sym("byte")) else (bytes_u32((v % 4294967296)) if al_equal(__xar_k, sym("u32")) else bytes_u64((v % 18446744073709551616)))))(op)
                return (True, [(text if al_eq(op, sym("byte")) else xaire_wrap_arena(text, astk))])
        elif (not stringp(v)):
            return (None, [sym("trap"), "type", "Expected string"])
        else:
            return xaire_byte_indexed(op, nth(3, spec), v, tail(args), dgen, astk, mem)

# Reads a runtime operand without following references past the lifetime of their arena.
def xaire_deref_live_href(v: Any, dgen: XaaeGenSet, agen: XaaeIntMap):
    ok, dv = xaire_deref(v, dgen)
    if (al_truthy(ok) and al_truthy(xaire_tag_head_p(dv, sym("xaire-href")))):
        okl, res = xaire_check_addr_live(nth(1, dv), dgen, agen)
        if al_truthy(okl):
            return (True, dv)
        else:
            return (None, res)
    else:
        return (ok, dv)

# Recognizes a user pair after shallow dereferencing (including AIR-L heap cons cells).
def xaire_rt_pair_p(v: Any) -> bool:
    return (
        pairp(v) and
        (al_bool((not al_truthy(xaire_raw_p(v)))) and al_bool((not al_truthy(xaire_special_val_p(v)))))
    )

# Checks for a byte match using boxed source arguments and the public runtime errors.
def xaire_rt_string_eq_at(vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap):
    if (not al_num_eq(xaire_list_len(vals), 3)):
        return (None, [sym("trap"), "arity", "rt_b_string_eq_at expects 3 args"])
    else:
        ok1, s = xaire_deref_mem(nth(0, vals), dgen, mem)
        if (ok1 is None):
            return (None, s)
        else:
            ok2, i = xaire_deref_mem(nth(1, vals), dgen, mem)
            if (ok2 is None):
                return (None, i)
            else:
                ok3, pat = xaire_deref_mem(nth(2, vals), dgen, mem)
                if (ok3 is None):
                    return (None, pat)
                elif ((not stringp(s)) or (not stringp(pat))):
                    return (None, [sym("trap"), "type", "Expected string\n"])
                elif (not numberp(i)):
                    return (None, [sym("trap"), "type", "Expected integer\n"])
                else:
                    return (True, [((string_eq_at(s, i, pat) if (i >= 0) else None) if al_truthy(xaire_fixnum_p(i)) else None)])

# Validates each cons cell and string independently, retaining the original first element for singleton joins.
def xaire_rt_join_loop(xs, sep: str, dgen: XaaeGenSet, mem: XaaeMemMap, astk: XaaeArenaStack, first, rev: XaaeStrList):
    ok, v = xaire_deref_mem(xs, dgen, mem)
    if (ok is None):
        return (None, v)
    elif (v is None):
        return (True, [("" if (rev is None) else (first if (tail(rev) is None) else xaire_wrap_arena(string_join(reverse(rev), sep), astk)))])
    elif (not al_truthy(xaire_rt_pair_p(v))):
        return (None, [sym("trap"), "type", "Expected pair\n"])
    else:
        oks, s = xaire_deref(head(v), dgen)
        if (oks is None):
            return (None, s)
        elif (not stringp(s)):
            return (None, [sym("trap"), "type", "Expected string\n"])
        else:
            return xaire_rt_join_loop(tail(v), sep, dgen, mem, astk, (head(v) if (rev is None) else first), cons(s, rev))

# Validates separator and list elements for `rt_b_string_join` (both direct calls and closures).
def xaire_rt_string_join(vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, astk: XaaeArenaStack):
    if (not al_num_eq(xaire_list_len(vals), 2)):
        return (None, [sym("trap"), "arity", "rt_b_string_join expects 2 args"])
    else:
        ok, sep = xaire_deref(nth(1, vals), dgen)
        if (ok is None):
            return (None, sep)
        elif (not stringp(sep)):
            return (None, [sym("trap"), "type", "Expected string\n"])
        else:
            return xaire_rt_join_loop(head(vals), sep, dgen, mem, astk, None, None)

# Dispatches boxed sequence operations (`len`, `at`, `elt`), delegating packed vectors and slices to `xaire-call-packed-rt`.
# !caps: !try
def xaire_rt_sequence(rname: str, vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, st: XaaeState):
    len_p = al_equal(rname, "rt_b_len")
    elt_p = al_equal(rname, "rt_b_elt")
    n = (1 if al_truthy(len_p) else 2)
    if (not al_num_eq(xaire_list_len(vals), n)):
        return (None, [sym("trap"), "arity", (rname + " expects " + str(n) + " args")])
    else:
        ok, v = xaire_deref_live_href(head(vals), dgen, xaire_st_agen(st))
        if (ok is None):
            return (None, v)
        else:
            href = xaire_tag_head_p(v, sym("xaire-href"))
            addr = (nth(1, v) if al_truthy(href) else 0)
            hk = (
                xaire_href_hdr_kind(addr, mem)
                if (al_truthy(href) and al_num_eq(nth(2, v), 5) and (not (mem is None)))
                else None
            )
            hkm = (hk if numberp(hk) else -1)
            vec_like = (
                True
                if vecp(v)
                else al_or(
                    xaire_tag_head_p(v, sym("xaire-struct")),
                    lambda: (al_bool(al_num_eq(hkm, 104)) or (al_bool(al_num_eq(hkm, 120)) or al_bool(al_num_eq(hkm, 152))))
                )
            )
            list_like = (
                True
                if (v is None)
                else al_or(
                    xaire_rt_pair_p(v),
                    lambda: (al_bool(al_num_eq(nth(2, v), 1)) if al_truthy(href) else None)
                )
            )
            if al_truthy(len_p):
                if stringp(v):
                    return (True, [al_len(v)])
                elif al_truthy(slicep(v)):
                    return (True, [al_len(v)])
                elif mapp(v):
                    return (True, [xaire_map_count(v)])
                elif al_num_eq(hkm, 168):
                    return xaire_call_rt("rt_b_map_len", vals, st)
                elif (al_num_eq(hkm, 56) or
                    al_num_eq(hkm, 88) or
                    al_num_eq(hkm, 136) or
                    al_num_eq(hkm, 184) or
                    al_num_eq(hkm, 248)):
                    return (True, [xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))])
                elif al_num_eq(hkm, 200):
                    return (True, [xaire_unwrap_int(xaire_mem_load(mem, (addr + 24), "i64"))])
                elif isinstance(v, list):
                    return (True, [al_len(v)])
                elif isinstance(v, list):
                    return (True, [al_len(v)])
                elif isinstance(v, list):
                    return (True, [al_len(v)])
                elif isinstance(v, list):
                    return (True, [al_len(v)])
                elif isinstance(v, list):
                    return (True, [al_len(v)])
                elif al_truthy(vec_like):
                    return xaire_call_rt("rt_b_vec_len", vals, st)
                elif al_truthy(list_like):
                    return xaire_rt_list_length(v, dgen, mem, 0)
                else:
                    return (None, [
                        sym("trap"),
                        "type",
                        ("len expects str, vec, map, slice, or list, got " + xaire_rt_type_name(v, mem) + "\n")
                    ])
            elif stringp(v):
                return xaire_call_rt(("rt_b_string_ref" if al_truthy(elt_p) else "rt_b_char_code_at"), vals, st)
            elif al_truthy(vec_like):
                return xaire_call_rt("rt_b_vec_ref", vals, st)
            elif ((not al_truthy(elt_p)) and al_truthy(slicep(v))):
                return xaire_call_rt("rt_b_slice_ref", vals, st)
            elif ((not al_truthy(elt_p)) and isinstance(v, list)):
                return xaire_call_rt("rt_b_i64_vec_ref", vals, st)
            elif ((not al_truthy(elt_p)) and isinstance(v, list)):
                return xaire_call_rt("rt_b_f64_vec_ref", vals, st)
            elif ((not al_truthy(elt_p)) and isinstance(v, list)):
                return xaire_call_rt("rt_b_f32_vec_ref", vals, st)
            elif ((not al_truthy(elt_p)) and isinstance(v, list)):
                return xaire_call_rt("rt_b_i32_vec_ref", vals, st)
            elif ((not al_truthy(elt_p)) and isinstance(v, list)):
                return xaire_call_rt("rt_b_u8_vec_ref", vals, st)
            elif (al_truthy(list_like) or al_truthy(elt_p)):
                return xaire_call_rt("rt_b_nth", [nth(1, vals), v], st)
            else:
                return (None, [
                    sym("trap"),
                    "type",
                    ("at expects str, list, vec, typed vec, or slice, got " + xaire_rt_type_name(v, mem) + "\n")
                ])

# Names boxed values (including AIR-L heap f64, BigInt, and map hrefs) in polymorphic collection diagnostics.
def xaire_rt_type_name(v: Any, mem: XaaeMemMap) -> str:
    if numberp(v):
        return "integer"
    elif f64p(v):
        return "f64"
    elif symbolp(v):
        return "symbol"
    elif mapp(v):
        return "map"
    elif al_truthy(strbufp(v)):
        return "strbuf"
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-clo"))):
        return "function"
    elif al_truthy(xaire_tag_head_p(v, sym("xaire-href"))):
        tg = nth(2, v)
        if al_num_eq(tg, 6):
            return "integer"
        elif al_num_eq(tg, 4):
            return "function"
        elif (al_num_eq(tg, 5) and (not (mem is None))):
            hk = xaire_href_hdr_kind(nth(1, v), mem)
            if al_equal(hk, 216):
                return "f64"
            elif al_equal(hk, 168):
                return "map"
            elif al_equal(hk, 208):
                return "strbuf"
            else:
                return "object"
        else:
            return "object"
    else:
        return "object"

# Reads either field without losing access to virtual heap-backed pairs.
def xaire_rt_pair_field(v, car_p: bool, dgen: XaaeGenSet, mem: XaaeMemMap):
    ok, p = xaire_deref_mem(v, dgen, mem)
    if (ok is None):
        return (None, p)
    elif (p is None):
        return (True, None)
    elif (not al_truthy(xaire_rt_pair_p(p))):
        return (None, [sym("trap"), "type", "Expected pair\n"])
    else:
        return (True, (head(p) if al_truthy(car_p) else tail(p)))

# Implements pair accessors for both runtime calls and first-class closures.
def xaire_rt_accessor(rname: str, vals: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap):
    if (not al_num_eq(xaire_list_len(vals), 1)):
        return (None, [sym("trap"), "arity", (rname + " expects 1 arg")])
    else:
        ok, v = xaire_rt_pair_field(head(vals), (al_equal(rname, "rt_b_car") or (al_equal(rname, "rt_b_caar") or al_equal(rname, "rt_b_cdar"))), dgen, mem)
        if (ok is None):
            return (None, v)
        elif (al_equal(rname, "rt_b_car") or al_equal(rname, "rt_b_cdr")):
            return (True, [v])
        else:
            ok2, w = xaire_rt_pair_field(v, (al_equal(rname, "rt_b_caar") or al_equal(rname, "rt_b_cadr")), dgen, mem)
            if al_truthy(ok2):
                return (True, [w])
            else:
                return (None, w)

# Finds a member tail or association entry without copying it, preserving object identity.
def xaire_rt_list_search(needle, xs, assoc_p: bool, dgen: XaaeGenSet, mem: XaaeMemMap):
    ok, v = xaire_deref_mem(xs, dgen, mem)
    if (ok is None):
        return (None, v)
    elif (not al_truthy(xaire_rt_pair_p(v))):
        return (True, [None])
    else:
        oke, entry = (xaire_deref_mem(head(v), dgen, mem) if al_truthy(assoc_p) else (True, None))
        if (oke is None):
            return (None, entry)
        elif (al_truthy(assoc_p) and (not al_truthy(xaire_rt_pair_p(entry)))):
            return xaire_rt_list_search(needle, tail(v), assoc_p, dgen, mem)
        else:
            okm, hit = xaire_deep_equal_wl([cons(needle, (head(entry) if al_truthy(assoc_p) else head(v)))], dgen, mem)
            if (okm is None):
                return (None, hit)
            elif al_truthy(hit):
                return (True, [(head(v) if al_truthy(assoc_p) else xs)])
            else:
                return xaire_rt_list_search(needle, tail(v), assoc_p, dgen, mem)

# Moves a reversed prefix onto an arbitrary (possibly dotted) list tail.
def xaire_rt_append_prefix(rev: XaaeAnyList, tail_2):
    if (rev is None):
        return tail_2
    else:
        return xaire_rt_append_prefix(tail(rev), cons(head(rev), tail_2))

# Copies the cons prefixes of each argument except the final tail, which may be any value.
def xaire_rt_append_loop(cur, rest: XaaeAnyList, rev: XaaeAnyList, dgen: XaaeGenSet, mem: XaaeMemMap, astk: XaaeArenaStack):
    if (rest is None):
        return (True, [(cur if (rev is None) else xaire_wrap_arena(xaire_rt_append_prefix(rev, cur), astk))])
    else:
        ok, v = xaire_deref_mem(cur, dgen, mem)
        if (ok is None):
            return (None, v)
        elif al_truthy(xaire_rt_pair_p(v)):
            return xaire_rt_append_loop(tail(v), rest, cons(head(v), rev), dgen, mem, astk)
        else:
            return xaire_rt_append_loop(head(rest), tail(rest), rev, dgen, mem, astk)

# Applies the pure collection calls whose result can be represented as a host map or list.
def xaire_rt_map_op(rname: str, vals: XaaeAnyList, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, astk: XaaeArenaStack):
    keys_p = al_equal(rname, "rt_b_map_keys")
    pairs_p = al_equal(rname, "rt_b_map_from_pairs")
    merge_p = al_equal(rname, "rt_b_map_merge")
    n = (1 if (al_truthy(keys_p) or al_truthy(pairs_p)) else 2)
    if (not al_num_eq(xaire_list_len(vals), n)):
        return (None, [sym("trap"), "arity", (rname + " expects " + str(n) + " args")])
    elif al_truthy(pairs_p):
        return xaire_rt_map_pairs(head(vals), {}, dgen, agen, mem, astk)
    else:
        ok, m = xaire_deref_mem(head(vals), dgen, mem)
        if (ok is None):
            return (None, m)
        elif (not mapp(m)):
            return (None, [sym("trap"), "type", "Expected map\n"])
        elif al_truthy(keys_p):
            return (True, [xaire_wrap_arena(xaire_map_orig_keys(m), astk)])
        else:
            ok2, k = xaire_deref_mem(nth(1, vals), dgen, mem)
            if (ok2 is None):
                return (None, k)
            elif al_truthy(merge_p):
                if (not mapp(k)):
                    return (None, [sym("trap"), "type", "Expected map\n"])
                else:
                    return (True, [xaire_wrap_arena(xaire_map_merge(m, k), astk)])
            else:
                ok3, err = xaire_check_no_dead_wl([nth(1, vals)], dgen, agen)
                if al_truthy(ok3):
                    return (True, [xaire_wrap_arena(map_del(m, xaire_map_key(k, mem)), astk)])
                else:
                    return (None, err)

# Builds the map in source order so the last occurrence of each key wins.
def xaire_rt_map_pairs(xs, m: XaaeAnyMap, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, astk: XaaeArenaStack):
    ok, v = xaire_deref_mem(xs, dgen, mem)
    if (ok is None):
        return (None, v)
    elif (not al_truthy(xaire_rt_pair_p(v))):
        return (True, [xaire_wrap_arena(m, astk)])
    else:
        oke, entry = xaire_deref_mem(head(v), dgen, mem)
        if (oke is None):
            return (None, entry)
        elif (not al_truthy(xaire_rt_pair_p(entry))):
            return (None, [sym("trap"), "type", "Expected pair\n"])
        else:
            okc, err = xaire_check_no_dead_wl([head(entry)], dgen, agen)
            if (okc is None):
                return (None, err)
            else:
                okk, key = xaire_deref_mem(head(entry), dgen, mem)
                if al_truthy(okk):
                    return xaire_rt_map_pairs(tail(v), xaire_map_put_key(m, key, tail(entry), mem), dgen, agen, mem, astk)
                else:
                    return (None, key)

# Host closure sentinel substituted for VM closures during format-sexp/format-program so nested functions print as #<fn>.
def xaire_fmt_fn_sentinel(x):
    return x

# Unforgeable private closure tag marking pre-formatted opaque AIR-L heap values (e.g. kind-168 maps of any length).
def xaire_fmt_raw_tag(x):
    return cons(x, None)

# Formats non-structural tag-5 AIR-L heap objects (#<map:N>, packed vecs, pid, future, or #<obj>) in O(1).
def xaire_href_opaque_sexp(addr: Any, hk: int, mem: XaaeMemMap) -> str:
    if al_num_eq(hk, 168):
        mlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
        if (numberp(mlen) and (mlen >= 0)):
            return ("#<map:" + (number_to_string(mlen) + ">"))
        else:
            return "#<obj>"
    elif (al_num_eq(hk, 136) or
        al_num_eq(hk, 56) or
        al_num_eq(hk, 88) or
        al_num_eq(hk, 184) or
        al_num_eq(hk, 248)):
        vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
        pfx = ("#<i64-vec:" if al_num_eq(hk, 136) else ("#<f64-vec:" if al_num_eq(hk, 56) else ("#<f32-vec:" if al_num_eq(hk, 88) else ("#<i32-vec:" if al_num_eq(hk, 184) else "#<u8-vec:"))))
        if (numberp(vlen) and (vlen >= 0)):
            return (pfx + (number_to_string(vlen) + ">"))
        else:
            return "#<obj>"
    elif al_num_eq(hk, 176):
        return "#<future>"
    elif al_num_eq(hk, 72):
        pv = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
        if numberp(pv):
            u = xaire_uwrap(pv, 64)
            hi = al_div(u, 4294967296)
            lo = (u % 4294967296)
            return ("#<pid:" + (number_to_string(hi) + ("." + (number_to_string(lo) + ">"))))
        else:
            return "#<obj>"
    else:
        return "#<obj>"

# Walks a cons spine (host pairs or tag-1 heap hrefs) while checking arena liveness at each link.
# Returns (values ok elems-in-order dotted-tail), with dotted-tail nil for proper lists.
def xaire_reify_collect_spine(cur: Any, mem: XaaeMemMap, dgen: XaaeGenSet, agen: XaaeIntMap, rev_acc: XaaeAnyList):
    ok, dv = xaire_deref_live_href(cur, dgen, agen)
    if (ok is None):
        return (None, dv, None)
    elif (dv is None):
        return (True, reverse(rev_acc), None)
    elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and
        al_num_eq(nth(2, dv), 1) and
        (not (mem is None))):
        addr = nth(1, dv)
        return xaire_reify_collect_spine(xaire_mem_load(mem, (addr + 16), "val"), mem, dgen, agen, cons(xaire_mem_load(mem, (addr + 8), "val"), rev_acc))
    elif al_truthy(xaire_rt_pair_p(dv)):
        return xaire_reify_collect_spine(tail(dv), mem, dgen, agen, cons(head(dv), rev_acc))
    else:
        return (True, reverse(rev_acc), dv)

# Explicit-stack iterative state machine reifying VM wrappers, closures, and AIR-L heap values at arbitrary depth.
# Returns (values ok reified-val has-raw-p) without host-stack recursion.
def xaire_reify_sexp_loop(mode: str, v: Any, stk: XaaeAnyList, has_raw: bool, mem: XaaeMemMap, dgen: XaaeGenSet, agen: XaaeIntMap):
    if al_eq(mode, sym("enter")):
        ok, dv = xaire_deref_live_href(v, dgen, agen)
        if (ok is None):
            return (None, dv, None)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-clo"))):
            okc, err = xaire_check_no_dead_wl(nth(2, dv), dgen, agen)
            if (okc is None):
                return (None, err, None)
            else:
                return xaire_reify_sexp_loop(sym("ret"), xaire_fmt_fn_sentinel, stk, has_raw, mem, dgen, agen)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-fut"))):
            okc, err = xaire_check_no_dead_wl([nth(1, dv)], dgen, agen)
            if (okc is None):
                return (None, err, None)
            else:
                return xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<future>"), stk, True, mem, dgen, agen)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))):
            sk = nth(1, dv)
            if (al_equal(sk, "vec") or al_equal(sk, "raw-f64-struct") or al_equal(sk, "raw-i64-struct")):
                items = nth(2, dv)
                if (items is None):
                    return xaire_reify_sexp_loop(sym("ret"), [], stk, has_raw, mem, dgen, agen)
                else:
                    return xaire_reify_sexp_loop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), None], stk), has_raw, mem, dgen, agen)
            else:
                return xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, True, mem, dgen, agen)
        elif al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))):
            addr = nth(1, dv)
            htag = nth(2, dv)
            if (al_num_eq(htag, 1) and (not (mem is None))):
                oks, elems, tail_2 = xaire_reify_collect_spine(dv, mem, dgen, agen, None)
                if (oks is None):
                    return (None, elems, None)
                else:
                    return xaire_reify_sexp_loop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), None, al_bool((not (tail_2 is None))), tail_2], stk), has_raw, mem, dgen, agen)
            elif al_num_eq(htag, 4):
                return xaire_reify_sexp_loop(sym("ret"), xaire_fmt_fn_sentinel, stk, has_raw, mem, dgen, agen)
            elif (al_num_eq(htag, 5) and (not (mem is None))):
                hk = xaire_href_hdr_kind(addr, mem)
                if (numberp(hk) and al_num_eq(hk, 104)):
                    vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
                    if (numberp(vlen) and (vlen >= 0)):
                        items = xaire_href_vec_to_list(mem, addr, 0, vlen, None)
                        if (items is None):
                            return xaire_reify_sexp_loop(sym("ret"), [], stk, has_raw, mem, dgen, agen)
                        else:
                            return xaire_reify_sexp_loop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), None], stk), has_raw, mem, dgen, agen)
                    else:
                        return xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, True, mem, dgen, agen)
                elif (numberp(hk) and (al_num_eq(hk, 120) or al_num_eq(hk, 152))):
                    totb = xaire_href_totb(addr, mem)
                    if (totb >= 16):
                        fs = xaire_href_raw_struct_fields(mem, addr, 16, totb, al_bool(al_num_eq(hk, 120)), None)
                        return xaire_reify_sexp_loop(sym("enter"), xaire_mem_load(mem, (addr + 8), "val"), cons([sym("raw-struct"), fs], stk), has_raw, mem, dgen, agen)
                    else:
                        return xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, True, mem, dgen, agen)
                elif (numberp(hk) and al_num_eq(hk, 216)):
                    return xaire_reify_sexp_loop(sym("ret"), xaire_unwrap_f64(xaire_mem_load(mem, (addr + 8), "f64")), stk, has_raw, mem, dgen, agen)
                elif numberp(hk):
                    return xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, xaire_href_opaque_sexp(addr, hk, mem)), stk, True, mem, dgen, agen)
                else:
                    return xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, True, mem, dgen, agen)
            elif (al_num_eq(htag, 6) and (not (mem is None))):
                iv = xaire_href_bigint_val(addr, mem)
                if numberp(iv):
                    return xaire_reify_sexp_loop(sym("ret"), iv, stk, has_raw, mem, dgen, agen)
                else:
                    return xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, True, mem, dgen, agen)
            else:
                return xaire_reify_sexp_loop(sym("ret"), cons(xaire_fmt_raw_tag, "#<obj>"), stk, True, mem, dgen, agen)
        elif al_truthy(xaire_rt_pair_p(dv)):
            oks, elems, tail_2 = xaire_reify_collect_spine(dv, mem, dgen, agen, None)
            if (oks is None):
                return (None, elems, None)
            else:
                return xaire_reify_sexp_loop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), None, al_bool((not (tail_2 is None))), tail_2], stk), has_raw, mem, dgen, agen)
        elif vecp(dv):
            items = xaire_vec_to_list(dv)
            if (items is None):
                return xaire_reify_sexp_loop(sym("ret"), [], stk, has_raw, mem, dgen, agen)
            else:
                return xaire_reify_sexp_loop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), None], stk), has_raw, mem, dgen, agen)
        elif mapp(dv):
            okm, err = xaire_check_no_dead_wl([dv], dgen, agen)
            if (okm is None):
                return (None, err, None)
            else:
                return xaire_reify_sexp_loop(sym("ret"), xaire_map_plain(dv), stk, has_raw, mem, dgen, agen)
        else:
            return xaire_reify_sexp_loop(sym("ret"), dv, stk, has_raw, mem, dgen, agen)
    elif (stk is None):
        return (True, v, has_raw)
    else:
        fr = head(stk)
        rest = tail(stk)
        ftag = head(fr)
        if al_eq(ftag, sym("vec-items")):
            rem = nth(1, fr)
            ndone = cons(v, nth(2, fr))
            if (rem is None):
                return xaire_reify_sexp_loop(sym("ret"), xaire_list_to_vec(reverse(ndone)), rest, has_raw, mem, dgen, agen)
            else:
                return xaire_reify_sexp_loop(sym("enter"), head(rem), cons([sym("vec-items"), tail(rem), ndone], rest), has_raw, mem, dgen, agen)
        elif al_eq(ftag, sym("raw-struct")):
            return xaire_reify_sexp_loop(sym("ret"), xaire_list_to_vec(cons(v, nth(1, fr))), rest, has_raw, mem, dgen, agen)
        elif al_eq(ftag, sym("list-elems")):
            rem = nth(1, fr)
            ndone = cons(v, nth(2, fr))
            has_tail = nth(3, fr)
            raw_tail = nth(4, fr)
            if (not (rem is None)):
                return xaire_reify_sexp_loop(sym("enter"), head(rem), cons([sym("list-elems"), tail(rem), ndone, has_tail, raw_tail], rest), has_raw, mem, dgen, agen)
            elif al_truthy(has_tail):
                return xaire_reify_sexp_loop(sym("enter"), raw_tail, cons([sym("list-tail"), ndone], rest), has_raw, mem, dgen, agen)
            else:
                return xaire_reify_sexp_loop(sym("ret"), reverse(ndone), rest, has_raw, mem, dgen, agen)
        else:
            return xaire_reify_sexp_loop(sym("ret"), xaire_rt_append_prefix(nth(1, fr), v), rest, has_raw, mem, dgen, agen)

# Reifies VM wrappers, nested closures, and AIR-L heap objects iteratively for S-expression and program formatting.
def xaire_reify_sexp_val(v: Any, mem: XaaeMemMap, dgen: XaaeGenSet, agen: XaaeIntMap):
    return xaire_reify_sexp_loop(sym("enter"), v, None, None, mem, dgen, agen)

# Collects elements along a reified cons spine while stopping before any opaque `(xaire-fmt-raw-tag . text)` tail.
def xaire_collect_reified_pair(p: Any, acc: XaaeAnyList) -> tuple[XaaeAnyList, Any]:
    if (pairp(p) and (not al_eq(head(p), xaire_fmt_raw_tag))):
        return xaire_collect_reified_pair(tail(p), cons(head(p), acc))
    else:
        return cons(acc, p)

# Verifies that a reified host value is a nil-terminated proper list without treating raw-tag cells as pairs.
def xaire_reify_proper_list_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and (not al_eq(head(xs), xaire_fmt_raw_tag))):
        return xaire_reify_proper_list_p(tail(xs))
    else:
        return None

# Explicit-stack formatter matching native `format-sexp` at arbitrary nesting depth, including opaque AIR-L heap tags.
def xaire_format_sexp_loop(stk: XaaeFmtStk, out: XaaeStrList) -> str:
    if (stk is None):
        return bytes_concat(reverse(out))
    else:
        top = head(stk)
        rem = tail(stk)
        tag = head(top)
        item = tail(top)
        if al_num_eq(tag, 0):
            return xaire_format_sexp_loop(rem, cons(item, out))
        elif (pairp(item) and al_eq(head(item), xaire_fmt_raw_tag)):
            return xaire_format_sexp_loop(rem, cons(tail(item), out))
        elif pairp(item):
            col = xaire_collect_reified_pair(item, None)
            return xaire_format_sexp_loop(xaire_push_sep_items(
                reverse(head(col)),
                (
                    cons(cons(0, ")"), rem)
                    if (tail(col) is None)
                    else cons(cons(0, " . "), cons(cons(1, tail(col)), cons(cons(0, ")"), rem)))
                )
            ), cons("(", out))
        elif vecp(item):
            es = xaire_vec_to_list(item)
            return xaire_format_sexp_loop(xaire_push_sep_items(es, cons(cons(0, ")"), rem)), cons("#(", out))
        else:
            return xaire_format_sexp_loop(rem, cons(format_sexp(item), out))

# Formats a reified value into its canonical native S-expression string representation.
def xaire_format_sexp_reified(rv: Any) -> str:
    return xaire_format_sexp_loop([cons(1, rv)], None)

# Picks a lowercase alphanumeric prefix absent from `flat` so placeholder symbols cannot collide with program text.
def xaire_fresh_raw_prefix(flat: str, pfx: str) -> str:
    if (string_find(flat, pfx, 0) < 0):
        return pfx
    else:
        return xaire_fresh_raw_prefix(flat, (pfx + "x"))

# Replaces all occurrences of `needle` in `s` with `rep` tail-recursively.
def xaire_str_replace_loop(s: str, needle: str, rep: str, pos: int, acc: XaaeStrList) -> str:
    hit = string_find(s, needle, pos)
    if (hit < 0):
        return bytes_concat(reverse(cons(al_sub(s, pos, al_len(s)), acc)))
    else:
        return xaire_str_replace_loop(s, needle, rep, (hit + al_len(needle)), cons(rep, cons(al_sub(s, pos, hit), acc)))

# Substitutes recorded `(placeholder . raw-text)` pairs back into formatted program output.
def xaire_apply_raw_subs(text: str, subs: XaaePairList[str, str]) -> str:
    if (subs is None):
        return text
    else:
        pr = head(subs)
        return xaire_apply_raw_subs(xaire_str_replace_loop(text, head(pr), tail(pr), 0, None), tail(subs))

# Iteratively replaces `(xaire-fmt-raw-tag . text)` leaves with collision-free lowercase symbols for `format-program`.
def xaire_subst_raw_loop(mode: str, v: Any, stk: XaaeAnyList, pfx: str, idx: int, subs: XaaePairList[str, str]):
    if al_eq(mode, sym("enter")):
        if (pairp(v) and al_eq(head(v), xaire_fmt_raw_tag)):
            tok = (pfx + (number_to_string(idx) + "z"))
            return xaire_subst_raw_loop(sym("ret"), string_to_symbol(tok), stk, pfx, al_wrap((idx + 1)), cons(cons(tok, tail(v)), subs))
        elif pairp(v):
            col = xaire_collect_reified_pair(v, None)
            elems = reverse(head(col))
            tail_2 = tail(col)
            return xaire_subst_raw_loop(sym("enter"), head(elems), cons([sym("list-elems"), tail(elems), None, al_bool((not (tail_2 is None))), tail_2], stk), pfx, idx, subs)
        elif vecp(v):
            items = xaire_vec_to_list(v)
            if (items is None):
                return xaire_subst_raw_loop(sym("ret"), [], stk, pfx, idx, subs)
            else:
                return xaire_subst_raw_loop(sym("enter"), head(items), cons([sym("vec-items"), tail(items), None], stk), pfx, idx, subs)
        else:
            return xaire_subst_raw_loop(sym("ret"), v, stk, pfx, idx, subs)
    elif (stk is None):
        return (v, subs)
    else:
        fr = head(stk)
        rest = tail(stk)
        ftag = head(fr)
        if al_eq(ftag, sym("vec-items")):
            rem = nth(1, fr)
            ndone = cons(v, nth(2, fr))
            if (rem is None):
                return xaire_subst_raw_loop(sym("ret"), xaire_list_to_vec(reverse(ndone)), rest, pfx, idx, subs)
            else:
                return xaire_subst_raw_loop(sym("enter"), head(rem), cons([sym("vec-items"), tail(rem), ndone], rest), pfx, idx, subs)
        elif al_eq(ftag, sym("list-elems")):
            rem = nth(1, fr)
            ndone = cons(v, nth(2, fr))
            has_tail = nth(3, fr)
            raw_tail = nth(4, fr)
            if (not (rem is None)):
                return xaire_subst_raw_loop(sym("enter"), head(rem), cons([sym("list-elems"), tail(rem), ndone, has_tail, raw_tail], rest), pfx, idx, subs)
            elif al_truthy(has_tail):
                return xaire_subst_raw_loop(sym("enter"), raw_tail, cons([sym("list-tail"), ndone], rest), pfx, idx, subs)
            else:
                return xaire_subst_raw_loop(sym("ret"), reverse(ndone), rest, pfx, idx, subs)
        else:
            return xaire_subst_raw_loop(sym("ret"), xaire_rt_append_prefix(nth(1, fr), v), rest, pfx, idx, subs)

# Formats a reified proper list of forms via host `format-program`, preserving any opaque AIR-L heap summaries.
def xaire_format_program_reified(rv: Any, has_raw: bool) -> str:
    if (has_raw is None):
        return format_program(rv)
    else:
        pfx = xaire_fresh_raw_prefix(xaire_format_sexp_reified(rv), "xairerawtok")
        clean, subs = xaire_subst_raw_loop(sym("enter"), rv, None, pfx, 0, None)
        return xaire_apply_raw_subs(format_program(clean), subs)

# Runs public conversion, reader, and digest builtins on dereferenced arguments with source-style traps.
def xaire_rt_text_op(rname: str, vals: XaaeAnyList, dgen: XaaeGenSet, agen: XaaeIntMap, mem: XaaeMemMap, astk: XaaeArenaStack):
    hmac_p = al_equal(rname, "rt_b_hmac_sha256")
    n = (2 if al_truthy(hmac_p) else 1)
    op = head(vals)
    if (not al_num_eq(xaire_list_len(vals), n)):
        return (None, [sym("trap"), "arity", (rname + " expects " + str(n) + " args")])
    else:
        okl, lv = xaire_deref_live_href(op, dgen, agen)
        if (okl is None):
            return (None, lv)
        else:
            ok, v = xaire_deref_mem(lv, dgen, mem)
            if (ok is None):
                return (None, v)
            elif al_equal(rname, "rt_b_number_to_string"):
                if numberp(v):
                    return (True, [xaire_wrap_arena(number_to_string(v), astk)])
                else:
                    return (None, [sym("trap"), "type", "Expected integer\n"])
            elif al_equal(rname, "rt_b_symbol_to_string"):
                if ((v is None) or symbolp(v)):
                    return (True, [("nil" if (v is None) else symbol_to_string(v))])
                else:
                    return (None, [sym("trap"), "type", "Runtime type error\n"])
            elif (al_equal(rname, "rt_b_str") and stringp(v)):
                return (True, [op])
            elif (al_equal(rname, "rt_b_str") and
                (numberp(v) or f64p(v) or al_truthy(slicep(v)) or (v is None) or symbolp(v))):
                return (True, [xaire_wrap_arena(str(v), astk)])
            elif (al_equal(rname, "rt_b_format_sexp") or
                al_equal(rname, "rt_b_str") or
                al_equal(rname, "rt_b_format_program")):
                okc, err = xaire_check_no_dead_wl([op], dgen, agen)
                if (okc is None):
                    return (None, err)
                else:
                    okr, rv, has_raw = xaire_reify_sexp_val(op, mem, dgen, agen)
                    if (okr is None):
                        return (None, rv)
                    elif al_equal(rname, "rt_b_format_program"):
                        if al_truthy(xaire_reify_proper_list_p(rv)):
                            return (True, [xaire_wrap_arena(xaire_format_program_reified(rv, has_raw), astk)])
                        else:
                            return (None, [sym("trap"), "type", "Expected pair\n"])
                    else:
                        return (True, [xaire_wrap_arena(xaire_format_sexp_reified(rv), astk)])
            elif (not stringp(v)):
                return (None, [sym("trap"), "type", "Expected string\n"])
            elif al_equal(rname, "rt_b_parse_lisp"):
                r = xaire_safe_parse_lisp(v)
                if al_truthy(xaire_err_p(r)):
                    return (None, [sym("trap"), "user", tail(r)])
                else:
                    return (True, [xaire_wrap_arena(tail(r), astk)])
            elif al_truthy(hmac_p):
                ok2, s = xaire_deref_mem(nth(1, vals), dgen, mem)
                if (ok2 is None):
                    return (None, s)
                elif (not stringp(s)):
                    return (None, [sym("trap"), "type", "Expected string\n"])
                else:
                    return (True, [xaire_wrap_arena(hmac_sha256(v, s), astk)])
            else:
                return (True, [xaire_wrap_arena(sha256(v), astk)])

# Uses the host fixnum operations after checking source-level arity and operand types.
def xaire_rt_fx(op: str, vals: XaaeAnyList, dgen: XaaeGenSet):
    n = xaire_list_len(vals)
    unary = (al_bool(al_num_eq(n, 1)) and al_equal(op, "fx-"))
    if (not (al_truthy(unary) or al_num_eq(n, 2))):
        return (None, [sym("trap"), "arity", "Arity mismatch\n"])
    else:
        ok, vs = xaire_deref_list(vals, dgen, None)
        if (ok is None):
            return (None, vs)
        else:
            a = (0 if al_truthy(unary) else head(vs))
            b = (head(vs) if al_truthy(unary) else nth(1, vs))
            if (not (al_truthy(xaire_fixnum_p(a)) and al_truthy(xaire_fixnum_p(b)))):
                return (None, [sym("trap"), "type", "Expected integer\n"])
            elif (al_num_eq(b, 0) and (al_equal(op, "fx/") or al_equal(op, "fxmod"))):
                return (None, [sym("trap"), "div0", "Division by zero\n"])
            else:
                return (True, [(al_wrap((a + b)) if al_equal(op, "fx+") else (al_wrap((a - b)) if al_equal(op, "fx-") else (al_wrap((a * b)) if al_equal(op, "fx*") else (al_wrap((a // b)) if al_equal(op, "fx/") else ((a % b) if al_equal(op, "fxmod") else (al_bool((a < b)) if al_equal(op, "fx<") else (al_bool((a > b)) if al_equal(op, "fx>") else (al_bool((a <= b)) if al_equal(op, "fx<=") else (al_bool((a >= b)) if al_equal(op, "fx>=") else (al_bool(al_num_eq(a, b)) if al_equal(op, "fx=") else ((a & b) if al_equal(op, "fxand") else ((a | b) if al_equal(op, "fxor") else ((a ^ b) if al_equal(op, "fxxor") else (al_wrap((a << (b & 63))) if al_equal(op, "fxshl") else (fxmulhi(a, b) if al_equal(op, "fxmulhi") else (a >> (b & 63)))))))))))))))))])

# Maps each fixnum runtime entry point to its source-level builtin name.
def xaire_rt_fx_name(rname: str):
    if al_equal(rname, "rt_b_fx_add"):
        return "fx+"
    elif (al_equal(rname, "rt_b_fx_sub") or al_equal(rname, "rt_b_fx_sub_v")):
        return "fx-"
    elif al_equal(rname, "rt_b_fx_mul"):
        return "fx*"
    elif al_equal(rname, "rt_b_fx_div"):
        return "fx/"
    elif al_equal(rname, "rt_b_fx_mod"):
        return "fxmod"
    elif al_equal(rname, "rt_b_fx_lt"):
        return "fx<"
    elif al_equal(rname, "rt_b_fx_gt"):
        return "fx>"
    elif al_equal(rname, "rt_b_fx_le"):
        return "fx<="
    elif al_equal(rname, "rt_b_fx_ge"):
        return "fx>="
    elif al_equal(rname, "rt_b_fx_eq"):
        return "fx="
    elif al_equal(rname, "rt_b_fxand"):
        return "fxand"
    elif al_equal(rname, "rt_b_fxor"):
        return "fxor"
    elif al_equal(rname, "rt_b_fxxor"):
        return "fxxor"
    elif al_equal(rname, "rt_b_fxshl"):
        return "fxshl"
    elif al_equal(rname, "rt_b_fxshr"):
        return "fxshr"
    elif al_equal(rname, "rt_b_fxmulhi"):
        return "fxmulhi"
    else:
        return None

# Extracts the element count of a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, returning `nil` otherwise.
# local
def xaire_vec_len_val(dv: Any, mem: XaaeMemMap):
    if vecp(dv):
        return al_len(dv)
    elif al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))):
        return xaire_list_len(nth(2, dv))
    elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and al_num_eq(nth(2, dv), 5)):
        addr = nth(1, dv)
        hk = xaire_href_hdr_kind(addr, mem)
        if al_equal(hk, 104):
            return xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
        elif (al_equal(hk, 120) or al_equal(hk, 152)):
            return al_div((xaire_href_totb(addr, mem) - 8), 8)
        else:
            return None
    else:
        return None

# Reads element `idx-v` from a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, boxing raw fields in `astk`.
# local
def xaire_vec_ref_val(dv: Any, idx_v: Any, op: str, mem: XaaeMemMap, astk: XaaeArenaStack):
    if vecp(dv):
        return xaire_ok_star_((idx(xaire_resolve_idx(idx_v, al_len(dv), op)))(), (True, al_vec_ref(dv, idx)))
    elif al_truthy(xaire_tag_head_p(dv, sym("xaire-struct"))):
        fs = nth(2, dv)
        return xaire_ok_star_((idx(xaire_resolve_idx(idx_v, xaire_list_len(fs), op)))(), (True, nth(idx, fs)))
    elif (al_truthy(xaire_tag_head_p(dv, sym("xaire-href"))) and al_num_eq(nth(2, dv), 5)):
        addr = nth(1, dv)
        hk = xaire_href_hdr_kind(addr, mem)
        if al_equal(hk, 104):
            vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"))
            return xaire_ok_star_(
                (idx(xaire_resolve_idx(idx_v, vlen, op)))(),
                (True, xaire_mem_load(mem, (addr + 16 + (idx * 8)), "val"))
            )
        elif (al_equal(hk, 120) or al_equal(hk, 152)):
            nfields = al_div((xaire_href_totb(addr, mem) - 8), 8)
            return xaire_ok_star_(
                (idx(xaire_resolve_idx(idx_v, nfields, op)))(),
                (True, (xaire_mem_load(mem, (addr + 8), "val") if al_num_eq(idx, 0) else (xaire_wrap_arena(xaire_unwrap_f64(xaire_mem_load(mem, (addr + 16 + ((idx - 1) * 8)), "f64")), astk) if al_num_eq(hk, 120) else (
                    lambda iv:
                        (iv if al_truthy(xaire_fixnum_p(iv)) else xaire_wrap_arena(iv, astk))
                )(xaire_unwrap_int(xaire_mem_load(mem, (addr + 16 + ((idx - 1) * 8)), "i64"))))))
            )
        else:
            return xaire_trap("type", (op + " expects vec or struct"))
    else:
        return xaire_trap("type", (op + " expects vec or struct"))

