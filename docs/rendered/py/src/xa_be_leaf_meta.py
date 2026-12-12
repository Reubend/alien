# [Alien pure view (python) | 46 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Bytes of the x86-64 `xa-push-nops-raw` fill of length n as a string (packed entries: count in bits 56..63, bytes
# little-endian below).
def xa_be_leaf_gm_nops(n):
    return xa_dwc_bytes(xa_be_leaf_gm_unpack(reverse(xa_push_nops_raw(n, None)), None))

# Reversed byte list of packed fill entries pks pushed onto acc.
def xa_be_leaf_gm_unpack(pks, acc):
    if (pks is None):
        return acc
    else:
        return xa_be_leaf_gm_unpack(tail(pks), xa_be_leaf_gm_unpack1((head(pks) & 72057594037927935), (head(pks) >> 56), acc))

# Push the low cnt bytes of v (little-endian) onto reversed acc.
def xa_be_leaf_gm_unpack1(v, cnt, acc):
    if (cnt <= 0):
        return acc
    else:
        return xa_be_leaf_gm_unpack1((v >> 8), al_wrap((cnt - 1)), cons((v & 255), acc))

# Round p up to a multiple of a.
def xa_be_leaf_gm_up(p, a):
    return al_wrap((al_div(al_wrap((p + al_wrap((a - 1)))), a) * a))

# True when bytes [p, b) of text are all zero.
def xa_be_leaf_gm_zeros_p(text, p, b):
    if (p >= b):
        return True
    elif al_num_eq(al_at(text, p), 0):
        return xa_be_leaf_gm_zeros_p(text, al_wrap((p + 1)), b)
    else:
        return None

# True when bytes [p, b) of text are exactly an x86-64 alignment fill for position p: `align16` / `align32` NOPs, or
# `align8` zero bytes. A zero-length gap is fill.
def xa_be_leaf_gm_x64_fill_p(text, p, b):
    return (
        True
        if al_num_eq(p, b)
        else (
            True
            if ((al_num_eq(xa_be_leaf_gm_up(p, 16), b) or al_num_eq(xa_be_leaf_gm_up(p, 32), b)) and
                al_equal(al_sub(text, p, b), xa_be_leaf_gm_nops(al_wrap((b - p)))))
            else (xa_be_leaf_gm_zeros_p(text, p, b) if al_num_eq(xa_be_leaf_gm_up(p, 8), b) else None)
        )
    )

# Little-endian u32 of text at p.
def xa_be_leaf_gm_w(text, p):
    return xa_be_leaf_md_rd(text, p, 4)

# True when words [p, b) are all `nop` (0xd503201f).
def xa_be_leaf_gm_nopw_p(text, p, b):
    if (p >= b):
        return True
    elif al_num_eq(xa_be_leaf_gm_w(text, p), 3573751839):
        return xa_be_leaf_gm_nopw_p(text, al_wrap((p + 4)), b)
    else:
        return None

# True when words [p, b) are exactly an AArch64 alignment fill for position p: `align32` `nop` words, or
# `align8` / `align16` zero words. A zero-length gap is fill.
def xa_be_leaf_gm_a64_fill_p(text, p, b):
    return (
        True
        if al_num_eq(p, b)
        else al_or(
            (xa_be_leaf_gm_nopw_p(text, p, b) if al_num_eq(xa_be_leaf_gm_up(p, 32), b) else None),
            lambda: (
                xa_be_leaf_gm_zeros_p(text, p, b)
                if (al_num_eq(xa_be_leaf_gm_up(p, 8), b) or al_num_eq(xa_be_leaf_gm_up(p, 16), b))
                else None
            )
        )
    )

# Instruction boundaries of text from start up to b (ascending, start first), or nil unless the decode lands
# exactly on b. x86-64 uses the table-driven length decoder; AArch64 is one 4-byte word per instruction.
def xa_be_leaf_gm_bounds(text, isa, p, b, acc):
    if al_num_eq(p, b):
        return reverse(cons(p, acc))
    elif (p > b):
        return None
    elif al_equal(isa, "x86-64"):
        n = xa_dwc_pk_len(xa_dwc_decode(text, p, b))
        if (n <= 0):
            return None
        else:
            return xa_be_leaf_gm_bounds(text, isa, al_wrap((p + n)), b, cons(p, acc))
    else:
        return xa_be_leaf_gm_bounds(text, isa, al_wrap((p + 4)), b, cons(p, acc))

# End of the body starting at start whose owner range stops at b: the first instruction boundary whose tail to b is
# exactly alignment fill, or -1 when no boundary qualifies or the decode does not land on b.
def xa_be_leaf_gm_end(text, isa, start, b):
    if ((start < 0) or (start > b) or (b > al_len(text))):
        return -1
    else:
        return xa_be_leaf_gm_first_fill(text, isa, xa_be_leaf_gm_bounds(text, isa, start, b, None), b)

def xa_be_leaf_gm_first_fill(text, isa, bs, b):
    if (bs is None):
        return -1
    elif al_truthy((
        xa_be_leaf_gm_x64_fill_p(text, head(bs), b)
        if al_equal(isa, "x86-64")
        else xa_be_leaf_gm_a64_fill_p(text, head(bs), b)
    )):
        return head(bs)
    else:
        return xa_be_leaf_gm_first_fill(text, isa, tail(bs), b)

# Offset of the global text symbol named nm, or -1.
def xa_be_leaf_gm_goff(globals, nm):
    return xa_be_leaf_md_off(globals, nm)

# Tier of export c-sym from the final code: 0 when no `xa_lf_fast_<c-sym>` body exists, 2 when its body binds the
# bailout label, else 1.
def xa_be_leaf_gm_tier(bodies, c_sym, isa):
    b = xa_be_leaf_gm_body(bodies, c_sym)
    if (b is None):
        return 0
    elif al_truthy(xa_be_leaf_md_has_lbl_p(tail(b), isa, xa_be_leaf_bail_lbl(c_sym))):
        return 2
    else:
        return 1

# The `(c-sym . insts)` entry of bodies for c-sym, or nil.
def xa_be_leaf_gm_body(bodies, c_sym):
    if (bodies is None):
        return None
    elif al_equal(head(head(bodies)), c_sym):
        return head(bodies)
    else:
        return xa_be_leaf_gm_body(tail(bodies), c_sym)

# One record `#(name tier c-off c-len fast-off fast-len slow-off slow-len)` for export c-sym, or nil when an extent
# cannot be derived exactly (the gate then reports the missing record).
def xa_be_leaf_gm_record(c_sym, tier, defs, globals, text, isa):
    tsz = al_len(text)
    c_off = xa_be_leaf_gm_goff(globals, c_sym)
    f_off = (xa_be_leaf_md_off(defs, xa_be_leaf_fast_lbl(c_sym)) if (tier > 0) else 0)
    s_off = (xa_be_leaf_md_off(defs, xa_be_leaf_slow_lbl(c_sym)) if (tier > 0) else 0)
    if (c_off < 0):
        return None
    elif al_num_eq(tier, 0):
        ce = xa_be_leaf_gm_end(text, isa, c_off, xa_be_leaf_md_next(defs, c_off, tsz))
        if (ce <= c_off):
            return None
        else:
            return [c_sym, 0, c_off, al_wrap((ce - c_off)), 0, 0, 0, 0]
    elif ((f_off <= c_off) or (s_off <= f_off)):
        return None
    else:
        ce = xa_be_leaf_gm_end(text, isa, c_off, f_off)
        fe = xa_be_leaf_gm_end(text, isa, f_off, s_off)
        se = xa_be_leaf_gm_end(text, isa, s_off, xa_be_leaf_md_next(defs, s_off, tsz))
        if ((ce <= c_off) or
            (fe <= f_off) or
            (se <= s_off) or
            (not al_num_eq(xa_be_leaf_md_next(defs, c_off, tsz), f_off)) or
            (not al_num_eq(xa_be_leaf_md_next(defs, f_off, tsz), s_off))):
            return None
        else:
            return [
                c_sym,
                tier,
                c_off,
                al_wrap((ce - c_off)),
                f_off,
                al_wrap((fe - f_off)),
                s_off,
                al_wrap((se - s_off))
            ]

# Records of every export of exps (nil records dropped), sorted by c_off.
def xa_be_leaf_gm_records(exps, bodies, defs, globals, text, isa, acc):
    if (exps is None):
        return xa_be_leaf_gm_sort(acc)
    else:
        c = head(exps)
        r = xa_be_leaf_gm_record(c, xa_be_leaf_gm_tier(bodies, c, isa), defs, globals, text, isa)
        return xa_be_leaf_gm_records(tail(exps), bodies, defs, globals, text, isa, (acc if (r is None) else cons(r, acc)))

# Insertion sort of records by c_off.
def xa_be_leaf_gm_sort(rs):
    return xa_be_leaf_gm_sort_loop(rs, None)

def xa_be_leaf_gm_sort_loop(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_gm_sort_loop(tail(rs), xa_be_leaf_gm_ins(head(rs), acc, None))

def xa_be_leaf_gm_ins(r, xs, pre):
    if (xs is None):
        return xa_rev_prepend(pre, [r])
    elif (r[2] <= head(xs)[2]):
        return xa_rev_prepend(pre, cons(r, xs))
    else:
        return xa_be_leaf_gm_ins(r, tail(xs), cons(head(xs), pre))

# Export C symbols of a lifecycle-carrying global list gdefs (the `--lib` lifecycle names of lib-pfx removed).
def xa_be_leaf_gm_exports(gdefs, lib_p, lib_pfx):
    if (not al_truthy(lib_p)):
        return None
    else:
        return xa_be_leaf_gm_minus(gdefs, xa_ffi_lifecycle_names(lib_pfx), None)

def xa_be_leaf_gm_minus(xs, drop, acc):
    if (xs is None):
        return reverse(acc)
    elif al_truthy(xa_be_leaf_gm_in_p(head(xs), drop)):
        return xa_be_leaf_gm_minus(tail(xs), drop, acc)
    else:
        return xa_be_leaf_gm_minus(tail(xs), drop, cons(head(xs), acc))

# True when string x equals some element of xs.
def xa_be_leaf_gm_in_p(x, xs):
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_be_leaf_gm_in_p(x, tail(xs))

# Encode records as the section payload: header, 40-byte records, string table (exact size, no padding).
def xa_be_leaf_gm_encode(recs):
    __th_1 = xa_be_leaf_md_u(xa_list_len(recs), 4, xa_be_leaf_md_u(1, 4, xa_be_leaf_md_str("ALNLEAF1", 0, None)))
    __th_2 = xa_be_leaf_gm_enc_recs(recs, 0, __th_1)
    __th_3 = xa_be_leaf_gm_enc_strs(recs, __th_2)
    return xa_dwc_bytes(__th_3)

def xa_be_leaf_gm_enc_recs(rs, noff, acc):
    if (rs is None):
        return acc
    else:
        r = head(rs)
        return xa_be_leaf_gm_enc_recs(tail(rs), al_wrap((noff + al_wrap((al_len(r[0]) + 1)))), (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (lambda __th_10: xa_be_leaf_md_u(r[7], 4, __th_10))(xa_be_leaf_md_u(r[6], 4, __th_9))
                                                                        )(xa_be_leaf_md_u(r[5], 4, __th_8))
                                                                )(xa_be_leaf_md_u(r[4], 4, __th_7))
                                                        )(xa_be_leaf_md_u(r[3], 4, __th_6))
                                                )(xa_be_leaf_md_u(r[2], 4, __th_5))
                                        )(xa_be_leaf_md_u(0, 4, __th_4))
                                )(xa_be_leaf_md_u(1, 4, __th_3))
                        )(xa_be_leaf_md_u(r[1], 4, __th_2))
                )(xa_be_leaf_md_u(noff, 4, __th_1))
        )(acc))

def xa_be_leaf_gm_enc_strs(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_gm_enc_strs(tail(rs), cons(0, xa_be_leaf_md_str(head(rs)[0], 0, acc)))

# NUL-terminated string of s at p (stopping at lim), or nil when unterminated.
def xa_be_leaf_gm_cstr(s, p, lim):
    e = xa_be_leaf_gm_nul(s, p, lim)
    if (e < 0):
        return None
    else:
        return al_sub(s, p, e)

def xa_be_leaf_gm_nul(s, p, lim):
    if (p >= lim):
        return -1
    elif al_num_eq(al_at(s, p), 0):
        return p
    else:
        return xa_be_leaf_gm_nul(s, al_wrap((p + 1)), lim)

# Decode a section payload into records `#(name tier sec c-off c-len fast-off fast-len slow-off slow-len)`, or nil
# when the shape is malformed: magic, version 1, exact size `16 + 40n + strtab` (the string table ends with NUL),
# in-range unique names, sorted disjoint in-record ranges, the tier and zero-field rules, text_sec_idx 1, reserved 0.
def xa_be_leaf_gm_decode(s):
    if ((not stringp(s)) or
        (al_len(s) < 16) or
        (not al_equal(al_sub(s, 0, 8), "ALNLEAF1")) or
        (not al_num_eq(xa_be_leaf_md_rd(s, 8, 4), 1))):
        return None
    else:
        n = xa_be_leaf_md_rd(s, 12, 4)
        sb = al_wrap((16 + al_wrap((40 * n))))
        sz = al_len(s)
        if ((sb > sz) or
            ((n > 0) and (al_num_eq(sb, sz) or (not al_num_eq(al_at(s, al_wrap((sz - 1))), 0)))) or
            (al_num_eq(n, 0) and (not al_num_eq(sb, sz)))):
            return None
        else:
            rs = xa_be_leaf_gm_dec_recs(s, 16, n, sb, sz, None)
            if ((not al_eq(rs, sym("bad"))) and al_truthy(xa_be_leaf_gm_shape_ok_p(rs, -1, None))):
                return rs
            else:
                return None

def xa_be_leaf_gm_dec_recs(s, p, k, sb, sz, acc):
    if (k <= 0):
        return reverse(acc)
    else:
        no = xa_be_leaf_gm_f(s, p, 0)
        nm = (xa_be_leaf_gm_cstr(s, al_wrap((sb + no)), sz) if (al_wrap((sb + no)) < sz) else None)
        if ((nm is None) or
            al_num_eq(al_len(nm), 0) or
            (not al_num_eq(xa_be_leaf_gm_f(s, p, 2), 1)) or
            (not al_num_eq(xa_be_leaf_gm_f(s, p, 3), 0))):
            return sym("bad")
        else:
            return xa_be_leaf_gm_dec_recs(s, al_wrap((p + 40)), al_wrap((k - 1)), sb, sz, cons(
                [
                    nm,
                    xa_be_leaf_gm_f(s, p, 1),
                    1,
                    xa_be_leaf_gm_f(s, p, 4),
                    xa_be_leaf_gm_f(s, p, 5),
                    xa_be_leaf_gm_f(s, p, 6),
                    xa_be_leaf_gm_f(s, p, 7),
                    xa_be_leaf_gm_f(s, p, 8),
                    xa_be_leaf_gm_f(s, p, 9)
                ],
                acc
            ))

# Field i (u32) of the 40-byte record at p.
def xa_be_leaf_gm_f(s, p, i):
    return xa_be_leaf_md_rd(s, al_wrap((p + al_wrap((4 * i)))), 4)

# True when decoded records rs obey the tier / zero-field rules, are sorted with disjoint in-record ranges, and have
# unique names (prev-end the end of the previous record's last range, names the names seen).
def xa_be_leaf_gm_shape_ok_p(rs, prev_end, names):
    if (rs is None):
        return True
    else:
        r = head(rs)
        tier = r[1]
        c0 = r[3]
        cl = r[4]
        f0 = r[5]
        fl = r[6]
        s0 = r[7]
        sl = r[8]
        ok = ((
            al_bool((cl > 0)) and
            (
                al_bool(al_num_eq(f0, 0)) and
                (al_bool(al_num_eq(fl, 0)) and (al_bool(al_num_eq(s0, 0)) and al_bool(al_num_eq(sl, 0))))
            )
        ) if al_num_eq(tier, 0) else ((
            al_bool((cl > 0)) and
            (
                al_bool((fl > 0)) and
                (
                    al_bool((sl > 0)) and
                    (al_bool((al_wrap((c0 + cl)) <= f0)) and al_bool((al_wrap((f0 + fl)) <= s0)))
                )
            )
        ) if (al_num_eq(tier, 1) or al_num_eq(tier, 2)) else None))
        end = (al_wrap((c0 + cl)) if al_num_eq(tier, 0) else al_wrap((s0 + sl)))
        return (
            (
                (
                    xa_be_leaf_gm_shape_ok_p(tail(rs), end, cons(r[0], names))
                    if (not al_truthy(xa_be_leaf_gm_in_p(r[0], names)))
                    else None
                )
                if (c0 >= prev_end)
                else None
            )
            if al_truthy(ok)
            else None
        )

# Gate payload of a final bundle: one record per export of exps, or nil when exps is empty (non-`--lib` objects and
# libraries without `export-c` stay byte-identical).
def xa_be_leaf_gm_payload(bundle, code, isa, exps):
    if (exps is None):
        return None
    else:
        locals = xa_obj_b_locals(bundle)
        globals = xa_obj_b_globals(bundle)
        text = xa_obj_elf_payload_str(xa_obj_b_text(bundle))
        bodies = xa_be_leaf_md_bodies(code, isa, None)
        return xa_be_leaf_gm_encode(xa_be_leaf_gm_records(exps, bodies, xa_append_fast(locals, globals), globals, text, isa, None))

# The per-PC unwind descriptor bytes of a bundle (field 17, consumed only by the `-g` post-passes), or nil.
def xa_obj_b_leaf_unw(b):
    if (xa_list_len(b) > 17):
        m = nth(17, b)
        if (stringp(m) and (al_len(m) > 0)):
            return m
        else:
            return None
    else:
        return None

# Bundle b padded with nils to at least 18 fields, with field 16 set to gate and field 17 to unw.
def xa_be_leaf_gm_set(b, gate, unw):
    n = xa_list_len(b)
    return xa_be_leaf_md_set_nth(
        xa_be_leaf_md_set_nth(
            (xa_append_fast(b, xa_be_leaf_gm_nils(al_wrap((18 - n)), None)) if (n < 18) else b),
            16,
            gate,
            0,
            None
        ),
        17,
        unw,
        0,
        None
    )

def xa_be_leaf_gm_nils(k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_be_leaf_gm_nils(al_wrap((k - 1)), cons(None, acc))

# Target descriptor td with the twin mode of opts (`"leaf-twin"`: 'elf or 'manifest) recorded in slot 9 (slot 8,
# the `-g` description, padded with nil when absent); td unchanged without the flag. Apple targets only.
def xa_obj_leaf_twin_td(td, opts):
    m = opts.get("leaf-twin")
    k = ([sym("short-catch")] if al_truthy(opts.get("leaf-test-short-catch")) else None)
    if ((m is None) and (k is None)):
        return td
    elif ((not (m is None)) and (not al_truthy(xa_tgt_apple_p(td)))):
        raise RuntimeError("--leaf-twin-elf / --leaf-twin-manifest require an Apple Mach-O target")
    elif (xa_list_len(td) >= 9):
        return xa_append_fast(td, cons(m, k))
    else:
        return xa_append_fast(td, cons(None, cons(m, k)))

# True when descriptor td carries the harness-only Test #12 knob (slot 10, set only by `xa-be-leaf-st-obj-cli-short-catch`,
# never by a CLI flag) that leaves the AArch64 `--lib` general trampoline's catch-depth check as the short
# `(bcond "cs" "rt_err_catch_depth")` for the re-emitted two-export Apple negative control (Sections 3.6, 5.2).
def xa_obj_leaf_short_catch_p(td):
    return (pairp(td) and (al_bool((xa_list_len(td) > 10)) and al_eq(nth(10, td), sym("short-catch"))))

# Twin mode of a target descriptor ('elf, 'manifest, or nil).
def xa_obj_leaf_twin_mode(td):
    if (pairp(td) and (xa_list_len(td) > 9)):
        return nth(9, td)
    else:
        return None

# The Apple object bytes of pruned bundle pb: the Mach-O object, or in twin mode the ELF twin or the manifest text.
def xa_obj_leaf_apple_emit(pb, td):
    m = xa_obj_leaf_twin_mode(td)
    if al_eq(m, sym("elf")):
        return xa_obj_elf_emit(pb)
    elif al_eq(m, sym("manifest")):
        return xa_obj_leaf_manifest(pb)
    else:
        return xa_obj_macho_emit(pb)

# True when b is a twin output (ELF bytes or manifest text), which the Mach-O `-g` post-pass leaves unchanged.
def xa_obj_leaf_twin_bytes_p(b):
    return (
        stringp(b) and
        (
            al_bool((al_len(b) >= 4)) and
            (
                al_equal(al_sub(b, 0, 4), xa_dwc_bytes([70, 76, 69, 127])) or
                al_equal(al_sub(b, 0, 4), "(ali")
            )
        )
    )

# Manifest text of bundle b: `(alien-leaf-manifest 1 (locals ...) (globals ...) (exts ...) (trelocs ...))`, each
# symbol `("name" sec off kind)` and each relocation `(off kind skind "name" addend)`.
def xa_obj_leaf_manifest(b):
    return bytes_concat(
        [
            "(alien-leaf-manifest 1\n (locals",
            xa_obj_leaf_mf_syms(xa_obj_b_locals(b), None),
            ")\n (globals",
            xa_obj_leaf_mf_syms(xa_obj_b_globals(b), None),
            ")\n (exts",
            xa_obj_leaf_mf_strs(xa_obj_b_exts(b), None),
            ")\n (trelocs",
            xa_obj_leaf_mf_rels(xa_obj_b_trelocs(b), None),
            "))\n"
        ]
    )

def xa_obj_leaf_mf_q(s):
    return ("\"" + str(s) + "\"")

def xa_obj_leaf_mf_syms(ss, acc):
    if (ss is None):
        return bytes_concat(reverse(acc))
    else:
        s = head(ss)
        return xa_obj_leaf_mf_syms(tail(ss), cons(
            ("\n  (" + xa_obj_leaf_mf_q(xa_obj_sym_name(s)) + " " + str(xa_obj_sym_sec(s)) + " " + str(xa_obj_sym_off(s)) + " " + (lambda k: ("none" if (k is None) else str(k)))(xa_obj_sym_kind(s)) + ")"),
            acc
        ))

def xa_obj_leaf_mf_strs(ss, acc):
    if (ss is None):
        return bytes_concat(reverse(acc))
    else:
        return xa_obj_leaf_mf_strs(tail(ss), cons((" " + xa_obj_leaf_mf_q(head(ss))), acc))

def xa_obj_leaf_mf_rels(rs, acc):
    if (rs is None):
        return bytes_concat(reverse(acc))
    else:
        r = head(rs)
        return xa_obj_leaf_mf_rels(tail(rs), cons(
            ("\n  (" + str(xa_obj_tr_off(r)) + " " + str(xa_obj_tr_kind(r)) + " " + str(xa_obj_tr_skind(r)) + " " + xa_obj_leaf_mf_q(xa_obj_lbl_name(xa_obj_tr_sname(r))) + " " + str(xa_obj_tr_addend(r)) + ")"),
            acc
        ))

