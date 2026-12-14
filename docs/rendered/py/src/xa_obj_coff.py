# [Alien pure view (python) | 149 fns, 0 structs | 2 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Return byte length of a raw section payload (list of byte ints or binary string).
def xa_obj_coff_payload_len(payload):
    if stringp(payload):
        return al_len(payload)
    else:
        return xa_list_len(payload)

# Record a little-endian 32-bit inline relocation patch into byte patch-map m at offset off.
def xa_obj_coff_patch_u32(m, off, val):
    u = ((val + 4294967296) if (val < 0) else val)
    m0 = map_put(m, off, (u & 255))
    m1 = map_put(m0, al_wrap((off + 1)), ((u >> 8) & 255))
    m2 = map_put(m1, al_wrap((off + 2)), ((u >> 16) & 255))
    return map_put(m2, al_wrap((off + 3)), ((u >> 24) & 255))

# Record a little-endian 64-bit inline relocation patch into byte patch-map m at offset off.
def xa_obj_coff_patch_u64(m, off, val):
    u = ((val + 18446744073709551616) if (val < 0) else val)
    lo = (u % 4294967296)
    hi = (al_div((u - lo), 4294967296) % 4294967296)
    m1 = xa_obj_coff_patch_u32(m, off, lo)
    return xa_obj_coff_patch_u32(m1, al_wrap((off + 4)), hi)

# Stream list-of-ints payload onto reversed byte accumulator, applying inline patches from patch-m.
def xa_obj_coff_push_list_patched(xs, i, patch_m, acc):
    if (xs is None):
        return acc
    else:
        b = (patch_m.get(i) if (i in patch_m) else (head(xs) & 255))
        return xa_obj_coff_push_list_patched(tail(xs), al_wrap((i + 1)), patch_m, cons(b, acc))

# Stream binary string payload onto reversed byte accumulator, applying inline patches from patch-m.
def xa_obj_coff_push_str_patched(s, i, n, patch_m, acc):
    if (i >= n):
        return acc
    else:
        b = (patch_m.get(i) if (i in patch_m) else al_at(s, i))
        return xa_obj_coff_push_str_patched(s, al_wrap((i + 1)), n, patch_m, cons(b, acc))

# Stream section payload (list or string) onto reversed byte accumulator with inline reloc patches applied.
def xa_obj_coff_push_payload_patched(payload, patch_m, acc):
    if stringp(payload):
        return xa_obj_coff_push_str_patched(payload, 0, al_len(payload), patch_m, acc)
    else:
        return xa_obj_coff_push_list_patched(payload, 0, patch_m, acc)

# Push an 8-byte NUL-padded ASCII section or short symbol name onto reversed byte accumulator.
def xa_obj_coff_push_name8(s, acc):
    n = al_len(s)
    k = (8 if (n > 8) else n)
    a1 = xa_obj_elf_push_str_loop(s, 0, k, acc)
    return xa_obj_elf_push_zeros(al_wrap((8 - k)), a1)

# Intern symbol name into COFF string table if len > 8, returning (inline-p off str-rev str-off).
def xa_obj_coff_intern_str(name, str_rev, str_off):
    if (al_len(name) <= 8):
        return [True, 0, str_rev, str_off]
    else:
        n = al_len(name)
        s1 = cons(0, xa_obj_elf_push_str_loop(name, 0, n, str_rev))
        return [None, str_off, s1, al_wrap((str_off + al_wrap((n + 1))))]

# Push one 18-byte COFF symbol table entry onto reversed byte accumulator.
def xa_obj_coff_push_sym(name, val, sec_num, sym_type, sclass, naux, str_rev, str_off, acc):
    _nchk = (
        True
        if al_truthy(xa_obj_sym_name_valid_p(name))
        else raise_err("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes")
    )
    ir = xa_obj_coff_intern_str(name, str_rev, str_off)
    inline_p = nth(0, ir)
    soff = nth(1, ir)
    nstr_rev = nth(2, ir)
    nstr_off = nth(3, ir)
    a1 = (
        xa_obj_coff_push_name8(name, acc)
        if al_truthy(inline_p)
        else xa_obj_elf_push_u32(soff, xa_obj_elf_push_u32(0, acc))
    )
    a2 = xa_obj_elf_push_u32(val, a1)
    a3 = xa_obj_elf_push_u16((sec_num & 65535), a2)
    a4 = xa_obj_elf_push_u16(sym_type, a3)
    a5 = cons((naux & 255), cons((sclass & 255), a4))
    return [a5, nstr_rev, nstr_off]

# Push one 18-byte COFF Auxiliary Section Definition record (IMAGE_AUX_SYMBOL_SECTION).
def xa_obj_coff_push_aux_sec(sec_len, nrelocs, sec_num, acc):
    nr16 = (65535 if (nrelocs >= 65535) else nrelocs)
    __th_1 = acc
    __th_2 = xa_obj_elf_push_u32(sec_len, __th_1)
    __th_3 = xa_obj_elf_push_u16(nr16, __th_2)
    __th_4 = xa_obj_elf_push_u16(0, __th_3)
    __th_5 = xa_obj_elf_push_u32(0, __th_4)
    __th_6 = xa_obj_elf_push_u16(sec_num, __th_5)
    return xa_obj_elf_push_zeros(4, __th_6)

# Push one 10-byte COFF relocation entry (VirtualAddress:u32, SymbolTableIndex:u32, Type:u16).
def xa_obj_coff_push_reloc(vaddr, sym_idx, rtype, acc):
    return xa_obj_elf_push_u16(rtype, xa_obj_elf_push_u32(sym_idx, xa_obj_elf_push_u32(vaddr, acc)))

# Push a 20-byte COFF File Header (IMAGE_FILE_MACHINE_AMD64 = 0x8664, TimeDateStamp = 0).
def xa_obj_coff_push_fhdr(nsec, sym_off, nsyms, acc):
    __th_1 = acc
    __th_2 = xa_obj_elf_push_u16(34404, __th_1)
    __th_3 = xa_obj_elf_push_u16(nsec, __th_2)
    __th_4 = xa_obj_elf_push_u32(0, __th_3)
    __th_5 = xa_obj_elf_push_u32(sym_off, __th_4)
    __th_6 = xa_obj_elf_push_u32(nsyms, __th_5)
    __th_7 = xa_obj_elf_push_u16(0, __th_6)
    return xa_obj_elf_push_u16(0, __th_7)

# Push a 40-byte COFF Section Header, setting IMAGE_SCN_LNK_NRELOC_OVFL when nrelocs >= 65535.
def xa_obj_coff_push_shdr(name, raw_sz, raw_ptr, rel_ptr, nrelocs, chars, acc):
    ovfl_p = al_bool((nrelocs >= 65535))
    nr16 = (65535 if al_truthy(ovfl_p) else nrelocs)
    ch = ((chars + 16777216) if al_truthy(ovfl_p) else chars)
    __th_1 = acc
    __th_2 = xa_obj_coff_push_name8(name, __th_1)
    __th_3 = xa_obj_elf_push_u32(0, __th_2)
    __th_4 = xa_obj_elf_push_u32(0, __th_3)
    __th_5 = xa_obj_elf_push_u32(raw_sz, __th_4)
    __th_6 = xa_obj_elf_push_u32(raw_ptr, __th_5)
    __th_7 = xa_obj_elf_push_u32(rel_ptr, __th_6)
    __th_8 = xa_obj_elf_push_u32(0, __th_7)
    __th_9 = xa_obj_elf_push_u16(nr16, __th_8)
    __th_10 = xa_obj_elf_push_u16(0, __th_9)
    return xa_obj_elf_push_u32(ch, __th_10)

# Return true if ops-asc has any push-nonvol or alloc after a set-fpreg (making FrameRegister unsafe).
def xa_obj_coff_has_post_fp_rsp_p(ops, seen_fp):
    if (ops is None):
        return None
    else:
        kind = nth(0, head(ops))
        if al_eq(kind, sym("set-fpreg")):
            return xa_obj_coff_has_post_fp_rsp_p(tail(ops), True)
        elif (al_truthy(seen_fp) and (al_eq(kind, sym("push-nonvol")) or al_eq(kind, sym("alloc")))):
            return True
        else:
            return xa_obj_coff_has_post_fp_rsp_p(tail(ops), seen_fp)

# Extract (frame-reg . frame-off) from ops-asc if set-fpreg is unambiguous, else (0 . 0).
def xa_obj_coff_pick_fpreg_loop(ops):
    if (ops is None):
        return cons(0, 0)
    else:
        op = head(ops)
        if al_eq(nth(0, op), sym("set-fpreg")):
            return cons(nth(2, op), nth(3, op))
        else:
            return xa_obj_coff_pick_fpreg_loop(tail(ops))

# Determine (frame-reg . frame-off) for a function's UNWIND_INFO header.
def xa_obj_coff_pick_fpreg(ops_asc):
    if al_truthy(xa_obj_coff_has_post_fp_rsp_p(ops_asc, None)):
        return cons(0, 0)
    else:
        return xa_obj_coff_pick_fpreg_loop(ops_asc)

# Encode one prologue op into reversed 16-bit UNWIND_CODE slot list (in execution-order slots, to be reversed).
def xa_obj_coff_encode_uop(op, use_fp_p, slots_rev):
    kind = nth(0, op)
    off = (nth(1, op) & 255)
    if al_eq(kind, sym("push-nonvol")):
        reg = (nth(2, op) & 15)
        return cons((off | al_wrap(((0 | al_wrap((reg << 4))) << 8))), slots_rev)
    elif al_eq(kind, sym("set-fpreg")):
        if al_truthy(use_fp_p):
            return cons((off | al_wrap((3 << 8))), slots_rev)
        else:
            return slots_rev
    elif al_eq(kind, sym("alloc")):
        sz = nth(2, op)
        if (not (numberp(sz) and (not f64p(sz)) and (sz > 0) and (sz <= 4294967288) and al_num_eq((sz & 7), 0))):
            raise RuntimeError(("xa-obj-coff-emit: invalid Win64 unwind alloc size: " + str(sz)))
        elif ((sz >= 8) and (sz <= 128)):
            info = al_wrap(((sz >> 3) - 1))
            return cons((off | al_wrap(((2 | al_wrap((info << 4))) << 8))), slots_rev)
        elif (sz <= 524280):
            s0 = (off | al_wrap((1 << 8)))
            s1 = (sz >> 3)
            return cons(s1, cons(s0, slots_rev))
        else:
            s0 = (off | al_wrap(((1 | al_wrap((1 << 4))) << 8)))
            s1 = (sz & 65535)
            s2 = ((sz >> 16) & 65535)
            return cons(s2, cons(s1, cons(s0, slots_rev)))
    elif al_eq(kind, sym("save-xmm128")):
        xmm = (nth(2, op) & 15)
        disp = nth(3, op)
        if (not (numberp(disp) and
            (not f64p(disp)) and
            (disp >= 0) and
            (disp <= 4294967280) and
            al_num_eq((disp & 15), 0))):
            raise RuntimeError(("xa-obj-coff-emit: invalid Win64 unwind save-xmm128 offset: " + str(disp)))
        else:
            scaled = (disp >> 4)
            if (scaled <= 65535):
                s0 = (off | al_wrap(((8 | al_wrap((xmm << 4))) << 8)))
                return cons(scaled, cons(s0, slots_rev))
            else:
                s0 = (off | al_wrap(((9 | al_wrap((xmm << 4))) << 8)))
                s1 = (disp & 65535)
                s2 = ((disp >> 16) & 65535)
                return cons(s2, cons(s1, cons(s0, slots_rev)))
    else:
        return slots_rev

# Encode descending-offset prologue ops into forward list of 16-bit UNWIND_CODE slots.
def xa_obj_coff_encode_uops_loop(ops_desc, use_fp_p, slots_rev):
    if (ops_desc is None):
        return reverse(slots_rev)
    else:
        return xa_obj_coff_encode_uops_loop(tail(ops_desc), use_fp_p, xa_obj_coff_encode_uop(head(ops_desc), use_fp_p, slots_rev))

# Push a list of 16-bit UNWIND_CODE slots onto reversed byte accumulator.
def xa_obj_coff_push_u16_list(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_obj_coff_push_u16_list(tail(xs), xa_obj_elf_push_u16(head(xs), acc))

# True when every prologue op of `ops` sits at an offset inside the prolog `[0, pro-sz]` (an UNWIND_CODE offset byte).
def xa_obj_coff_uop_offs_ok_p(ops, pro_sz):
    if (ops is None):
        return True
    elif al_truthy((lambda o: (numberp(o) and (al_bool((o >= 0)) and al_bool((o <= pro_sz)))))(nth(1, head(ops)))):
        return xa_obj_coff_uop_offs_ok_p(tail(ops), pro_sz)
    else:
        return None

# Fail closed unless the Win64 unwind entries describe ascending, disjoint, non-empty `.text` ranges whose prolog
# (size, op offsets and UNWIND_CODE count) fits the one-byte UNWIND_INFO fields; returns t. A corrupt entry would
# otherwise make the OS unwinder misread every frame of that function.
def xa_obj_coff_check_unwind(entries, prev_end, text_sz):
    if (entries is None):
        return True
    else:
        e = head(entries)
        st = nth(1, e)
        en = nth(2, e)
        pro = nth(3, e)
        ops = nth(4, e)
        nm = str(nth(0, e))
        if (not (numberp(st) and numberp(en) and (st >= prev_end) and (st < en) and (en <= text_sz))):
            raise RuntimeError(("xa-obj-coff-emit: Win64 unwind range out of order or out of .text bounds: " + nm))
        elif (not (numberp(pro) and
            (pro >= 0) and
            (pro <= 255) and
            (pro <= al_wrap((en - st))) and
            al_truthy(xa_obj_coff_uop_offs_ok_p(ops, pro)))):
            raise RuntimeError(("xa-obj-coff-emit: Win64 unwind prolog exceeds UNWIND_INFO limits: " + nm))
        elif (xa_list_len(xa_obj_coff_encode_uops_loop(reverse(ops), True, None)) > 255):
            raise RuntimeError(("xa-obj-coff-emit: Win64 unwind code count exceeds 255: " + nm))
        else:
            return xa_obj_coff_check_unwind(tail(entries), en, text_sz)

# Build .xdata bytes, .pdata bytes, and .pdata relocations from Win64 unwind entries.
# Section symbol indices: .text = 0, .xdata = 8.
def xa_obj_coff_build_unwind_loop(entries, xrev, xoff, prev, poff, prel_rev):
    if (entries is None):
        return [reverse(xrev), xoff, reverse(prev), poff, reverse(prel_rev)]
    else:
        ent = head(entries)
        fn_start = nth(1, ent)
        fn_end = nth(2, ent)
        pro_sz = nth(3, ent)
        ops_asc = nth(4, ent)
        fp_pr = xa_obj_coff_pick_fpreg(ops_asc)
        freg = head(fp_pr)
        foff = tail(fp_pr)
        use_fp_p = al_bool((not al_num_eq(freg, 0)))
        slots = xa_obj_coff_encode_uops_loop(reverse(ops_asc), use_fp_p, None)
        ncodes = xa_list_len(slots)
        odd_p = al_bool(al_num_eq((ncodes & 1), 1))
        uinfo_sz = al_wrap((4 + al_wrap(((al_wrap((ncodes + 1)) if al_truthy(odd_p) else ncodes) * 2))))
        x1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                xa_obj_coff_push_u16_list(slots, __th_5)
                                        )(cons(((freg & 15) | al_wrap(((foff & 15) << 4))), __th_4))
                                )(cons((ncodes & 255), __th_3))
                        )(cons((pro_sz & 255), __th_2))
                )(cons(1, __th_1))
        )(xrev)
        x2 = (xa_obj_elf_push_u16(0, x1) if al_truthy(odd_p) else x1)
        p1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_obj_elf_push_u32(xoff, __th_3))(xa_obj_elf_push_u32(fn_end, __th_2))
                )(xa_obj_elf_push_u32(fn_start, __th_1))
        )(prev)
        __th_1 = prel_rev
        __th_2 = cons([poff, 0, 3], __th_1)
        __th_3 = cons([al_wrap((poff + 4)), 0, 3], __th_2)
        __th_4 = cons([al_wrap((poff + 8)), 8, 3], __th_3)
        return xa_obj_coff_build_unwind_loop(tail(entries), x2, al_wrap((xoff + uinfo_sz)), p1, al_wrap((poff + 12)), __th_4)

# Map logical section symbol (text/data/bss) to COFF section number (1=.text, 3=.data, 4=.bss).
def xa_obj_coff_sec_num(sec):
    if (al_eq(sec, sym("text")) or al_equal(sec, "text")):
        return 1
    elif (al_eq(sec, sym("data")) or al_equal(sec, "data")):
        return 3
    elif (al_eq(sec, sym("bss")) or al_equal(sec, "bss")):
        return 4
    else:
        raise RuntimeError(("xa-obj-coff-emit: unknown section kind: " + str(sec)))

# Map logical section symbol (text/data/bss) to its COFF section symbol table index (0, 4, 6).
def xa_obj_coff_sec_sym_idx(sec):
    if (al_eq(sec, sym("text")) or al_equal(sec, "text")):
        return 0
    elif (al_eq(sec, sym("data")) or al_equal(sec, "data")):
        return 4
    elif (al_eq(sec, sym("bss")) or al_equal(sec, "bss")):
        return 6
    else:
        raise RuntimeError(("xa-obj-coff-emit: unknown section kind: " + str(sec)))

# Return the byte length of logical section `sec` (text/data/bss), failing closed on unknown section kinds.
# local
def xa_obj_coff_sec_sz(sec, text_sz, data_sz, bss_sz):
    if (al_eq(sec, sym("text")) or al_equal(sec, "text")):
        return text_sz
    elif (al_eq(sec, sym("data")) or al_equal(sec, "data")):
        return data_sz
    elif (al_eq(sec, sym("bss")) or al_equal(sec, "bss")):
        return bss_sz
    else:
        raise RuntimeError(("xa-obj-coff-emit: unknown section kind: " + str(sec)))

# Validate defined symbol names, section kinds, offset/size bounds, and (when `dup-p`) duplicate global names.
# local
def xa_obj_coff_check_syms(syms, text_sz, data_sz, bss_sz, dup_p, seen):
    if (syms is None):
        return seen
    else:
        s = head(syms)
        nm = xa_obj_sym_name(s)
        lim = xa_obj_coff_sec_sz(xa_obj_sym_sec(s), text_sz, data_sz, bss_sz)
        off = xa_obj_sym_off(s)
        sz = xa_obj_sym_size(s)
        if (xa_obj_sym_name_valid_p(nm) is None):
            raise RuntimeError("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes")
        elif (al_truthy(dup_p) and (nm in seen)):
            raise RuntimeError(("xa-obj-coff-emit: duplicate global symbol: " + nm))
        elif ((not numberp(off)) or
            f64p(off) or
            (off < 0) or
            (off > lim) or
            (not numberp(sz)) or
            f64p(sz) or
            (sz < 0) or
            ((off + sz) > lim)):
            raise RuntimeError(("xa-obj-coff-emit: symbol out of section bounds: " + nm))
        else:
            return xa_obj_coff_check_syms(tail(syms), text_sz, data_sz, bss_sz, dup_p, (map_put(seen, nm, True) if al_truthy(dup_p) else seen))

# Build a map of symbol-name -> t from global symbol definition records.
def xa_obj_coff_global_set(gdefs, m):
    if (gdefs is None):
        return m
    else:
        return xa_obj_coff_global_set(tail(gdefs), map_put(m, xa_obj_sym_name(head(gdefs)), True))

# Index local symbol definitions (name -> (sec-sym-idx . offset)) for resolving internal relocations.
def xa_obj_coff_index_locals(locals, m):
    if (locals is None):
        return m
    else:
        s = head(locals)
        nm = xa_obj_sym_name(s)
        sidx = xa_obj_coff_sec_sym_idx(xa_obj_sym_sec(s))
        off = xa_obj_sym_off(s)
        return xa_obj_coff_index_locals(tail(locals), map_put(m, nm, cons(sidx, off)))

# Filter local non-dot symbols that are not already in gset.
def xa_obj_coff_filter_locals(locals, gset, acc):
    if (locals is None):
        return reverse(acc)
    else:
        s = head(locals)
        nm = xa_obj_sym_name(s)
        if (al_truthy(xa_obj_dot_lbl_p(nm)) or (nm in gset)):
            return xa_obj_coff_filter_locals(tail(locals), gset, acc)
        else:
            return xa_obj_coff_filter_locals(tail(locals), gset, cons(s, acc))

# Emit symbol table entries for a list of defined symbols (locals or globals).
def xa_obj_coff_emit_def_syms(syms, sclass, idx, str_rev, str_off, acc):
    if (syms is None):
        return [idx, str_rev, str_off, acc]
    else:
        s = head(syms)
        nm = xa_obj_sym_name(s)
        secn = xa_obj_coff_sec_num(xa_obj_sym_sec(s))
        off = xa_obj_sym_off(s)
        kind = xa_obj_sym_kind(s)
        sty = (32 if (al_eq(kind, sym("func")) or al_equal(kind, "func")) else 0)
        r = xa_obj_coff_push_sym(nm, off, secn, sty, sclass, 0, str_rev, str_off, acc)
        return xa_obj_coff_emit_def_syms(tail(syms), sclass, al_wrap((idx + 1)), nth(1, r), nth(2, r), nth(0, r))

# Emit symbol table entries for external undefined symbols and populate ext-idx-m (name -> sym-idx).
def xa_obj_coff_emit_ext_syms(exts, idx, ext_m, str_rev, str_off, acc):
    if (exts is None):
        return [idx, ext_m, str_rev, str_off, acc]
    else:
        nm = head(exts)
        if (nm in ext_m):
            return xa_obj_coff_emit_ext_syms(tail(exts), idx, ext_m, str_rev, str_off, acc)
        else:
            r = xa_obj_coff_push_sym(nm, 0, 0, 0, 2, 0, str_rev, str_off, acc)
            return xa_obj_coff_emit_ext_syms(tail(exts), al_wrap((idx + 1)), map_put(ext_m, nm, idx), nth(1, r), nth(2, r), nth(0, r))

# Validate that an inline COFF REL32 addend fits in signed 32-bit range [-2^31, 2^31-1], failing closed on overflow.
# local
def xa_obj_coff_chk_rel32(val, sname):
    if (numberp(val) and (not f64p(val)) and (val >= -2147483648) and (val <= 2147483647)):
        return val
    else:
        raise RuntimeError(("xa-obj-coff-emit: 32-bit relocation addend out of range for " + (str(sname) + (": " + str(val)))))

# Resolve .text relocations into (relocs . patch-map) for inline COFF REL32* patching.
def xa_obj_coff_proc_trelocs(trelocs, text_sz, local_m, ext_m, patch_m, acc):
    if (trelocs is None):
        return cons(reverse(acc), patch_m)
    else:
        r = head(trelocs)
        off = xa_obj_tr_off(r)
        skind = xa_obj_tr_skind(r)
        sname = xa_obj_tr_sname(r)
        addend = xa_obj_tr_addend(r)
        nextoff = xa_obj_tr_nextoff(r)
        delta = (al_wrap((nextoff - off)) if (nextoff > off) else 4)
        trailing = al_wrap((delta - 4))
        if ((off < 0) or ((off + 4) > text_sz)):
            raise RuntimeError(("xa-obj-coff-emit: .text reloc offset out of bounds: " + str(off)))
        elif ((trailing < 0) or (trailing > 5)):
            raise RuntimeError(("xa-obj-coff-emit: unsupported COFF REL32 trailing byte count: " + str(trailing)))
        else:
            rtype = al_wrap((4 + trailing))
            if (al_eq(skind, sym("ext")) or al_equal(skind, "ext")):
                sidx = ext_m.get(sname)
                if (sidx is None):
                    raise RuntimeError(("xa-obj-coff-emit: undefined external symbol: " + sname))
                else:
                    a32 = xa_obj_coff_chk_rel32(addend, sname)
                    pm1 = (xa_obj_coff_patch_u32(patch_m, off, a32) if (not al_num_eq(a32, 0)) else patch_m)
                    return xa_obj_coff_proc_trelocs(tail(trelocs), text_sz, local_m, ext_m, pm1, cons([off, sidx, rtype], acc))
            else:
                hit = local_m.get(sname)
                if (hit is None):
                    raise RuntimeError(("xa-obj-coff-emit: undefined local symbol: " + sname))
                else:
                    sidx = head(hit)
                    want = xa_obj_coff_sec_sym_idx(skind)
                    if (not al_num_eq(sidx, want)):
                        raise RuntimeError(("xa-obj-coff-emit: section mismatch for local symbol: " + sname))
                    else:
                        inl = xa_obj_coff_chk_rel32((tail(hit) + addend), sname)
                        pm1 = xa_obj_coff_patch_u32(patch_m, off, inl)
                        return xa_obj_coff_proc_trelocs(tail(trelocs), text_sz, local_m, ext_m, pm1, cons([off, sidx, rtype], acc))

# Resolve .data 64-bit relocations into (relocs . patch-map) for inline COFF ADDR64 patching.
def xa_obj_coff_proc_drelocs(drelocs, data_sz, local_m, ext_m, patch_m, acc):
    if (drelocs is None):
        return cons(reverse(acc), patch_m)
    else:
        r = head(drelocs)
        off = xa_obj_dr_off(r)
        skind = xa_obj_dr_skind(r)
        sname = xa_obj_dr_sname(r)
        addend = xa_obj_dr_addend(r)
        if ((off < 0) or ((off + 8) > data_sz)):
            raise RuntimeError(("xa-obj-coff-emit: .data reloc offset out of bounds: " + str(off)))
        elif (al_eq(skind, sym("ext")) or al_equal(skind, "ext")):
            sidx = ext_m.get(sname)
            if (sidx is None):
                raise RuntimeError(("xa-obj-coff-emit: undefined external .data symbol: " + sname))
            else:
                pm1 = xa_obj_coff_patch_u64(patch_m, off, addend)
                return xa_obj_coff_proc_drelocs(tail(drelocs), data_sz, local_m, ext_m, pm1, cons([off, sidx, 1], acc))
        else:
            hit = local_m.get(sname)
            if (hit is None):
                raise RuntimeError(("xa-obj-coff-emit: undefined local .data symbol: " + sname))
            else:
                sidx = head(hit)
                want = xa_obj_coff_sec_sym_idx(skind)
                if (not al_num_eq(sidx, want)):
                    raise RuntimeError(("xa-obj-coff-emit: section mismatch for local .data symbol: " + sname))
                else:
                    inl = (tail(hit) + addend)
                    pm1 = xa_obj_coff_patch_u64(patch_m, off, inl)
                    return xa_obj_coff_proc_drelocs(tail(drelocs), data_sz, local_m, ext_m, pm1, cons([off, sidx, 1], acc))

# Emit a COFF relocation table (prepending NRELOC_OVFL sentinel when count >= 65535).
def xa_obj_coff_push_relocs_loop(rels, acc):
    if (rels is None):
        return acc
    else:
        r = head(rels)
        return xa_obj_coff_push_relocs_loop(tail(rels), xa_obj_coff_push_reloc(nth(0, r), nth(1, r), nth(2, r), acc))

# Emit a full COFF section relocation table with NRELOC_OVFL support.
def xa_obj_coff_push_reloc_tbl(rels, nrels, acc):
    a1 = (xa_obj_coff_push_reloc(al_wrap((nrels + 1)), 0, 0, acc) if (nrels >= 65535) else acc)
    return xa_obj_coff_push_relocs_loop(rels, a1)

# Return total byte size of a COFF relocation table (including optional NRELOC_OVFL sentinel).
def xa_obj_coff_reloc_tbl_sz(nrels):
    if al_num_eq(nrels, 0):
        return 0
    else:
        return al_wrap(((al_wrap((nrels + 1)) if (nrels >= 65535) else nrels) * 10))

# Emit a complete PE/COFF AMD64 .obj byte list from an already-pruned x86-64 ObjBundle and optional DWARF 4 section
# list `dsecs`. Keeps `.text`, `.rdata`, `.data`, `.bss`, `.xdata`, and `.pdata` section bytes identical whether
# `dsecs` is nil or not.
# local
def xa_obj_coff_emit_with_dsecs(bundle, dsecs):
    text_payload = xa_obj_b_text(bundle)
    text_sz = xa_obj_coff_payload_len(text_payload)
    data_payload = xa_obj_b_data(bundle)
    data_sz = xa_obj_coff_payload_len(data_payload)
    bss_sz = xa_obj_b_bss(bundle)
    _schk = (
        raise_err("xa-obj-coff-emit: section size out of 32-bit COFF range")
        if ((not numberp(bss_sz)) or
            (bss_sz < 0) or
            (text_sz > 2147483647) or
            (data_sz > 2147483647) or
            (bss_sz > 2147483647))
        else True
    )
    trelocs_in = xa_obj_b_trelocs(bundle)
    drelocs_in = xa_obj_b_drelocs(bundle)
    locals_in = xa_obj_b_locals(bundle)
    globals_in = xa_obj_b_globals(bundle)
    exts_in = xa_obj_b_exts(bundle)
    unw_in = (nth(15, bundle) if (xa_list_len(bundle) > 15) else None)
    _ = xa_obj_coff_check_unwind(unw_in, 0, text_sz)
    unw_res = xa_obj_coff_build_unwind_loop(unw_in, None, 0, None, 0, None)
    xdata_bytes = nth(0, unw_res)
    xdata_sz = nth(1, unw_res)
    pdata_bytes = nth(2, unw_res)
    pdata_sz = nth(3, unw_res)
    prelocs = nth(4, unw_res)
    np_rels = xa_list_len(prelocs)
    ndw = xa_list_len(dsecs)
    nsec = al_wrap((6 + ndw))
    _lchk = xa_obj_coff_check_syms(locals_in, text_sz, data_sz, bss_sz, None, {})
    gset = xa_obj_coff_check_syms(globals_in, text_sz, data_sz, bss_sz, True, {})
    local_m = xa_obj_coff_index_locals(locals_in, {})
    flocals = xa_obj_coff_filter_locals(locals_in, gset, None)
    nt_rels = xa_list_len(trelocs_in)
    nd_rels = xa_list_len(drelocs_in)
    sr0 = xa_obj_coff_push_sym(".text", 0, 1, 0, 3, 1, None, 4, None)
    sa0 = xa_obj_coff_push_aux_sec(text_sz, nt_rels, 1, nth(0, sr0))
    sr1 = xa_obj_coff_push_sym(".rdata", 0, 2, 0, 3, 1, nth(1, sr0), nth(2, sr0), sa0)
    sa1 = xa_obj_coff_push_aux_sec(0, 0, 2, nth(0, sr1))
    sr2 = xa_obj_coff_push_sym(".data", 0, 3, 0, 3, 1, nth(1, sr1), nth(2, sr1), sa1)
    sa2 = xa_obj_coff_push_aux_sec(data_sz, nd_rels, 3, nth(0, sr2))
    sr3 = xa_obj_coff_push_sym(".bss", 0, 4, 0, 3, 1, nth(1, sr2), nth(2, sr2), sa2)
    sa3 = xa_obj_coff_push_aux_sec(bss_sz, 0, 4, nth(0, sr3))
    sr4 = xa_obj_coff_push_sym(".xdata", 0, 5, 0, 3, 1, nth(1, sr3), nth(2, sr3), sa3)
    sa4 = xa_obj_coff_push_aux_sec(xdata_sz, 0, 5, nth(0, sr4))
    sr5 = xa_obj_coff_push_sym(".pdata", 0, 6, 0, 3, 1, nth(1, sr4), nth(2, sr4), sa4)
    sa5 = xa_obj_coff_push_aux_sec(pdata_sz, np_rels, 6, nth(0, sr5))
    sdw = xa_obj_coff_push_dw_syms(dsecs, 7, nth(1, sr5), nth(2, sr5), sa5, None)
    dw_shnames = nth(3, sdw)
    srf = xa_obj_coff_push_sym("@feat.00", 0, -1, 0, 3, 0, nth(0, sdw), nth(1, sdw), nth(2, sdw))
    sl = xa_obj_coff_emit_def_syms(flocals, 3, al_wrap((13 + al_wrap((2 * ndw)))), nth(1, srf), nth(2, srf), nth(0, srf))
    sg = xa_obj_coff_emit_def_syms(globals_in, 2, nth(0, sl), nth(1, sl), nth(2, sl), nth(3, sl))
    se = xa_obj_coff_emit_ext_syms(exts_in, nth(0, sg), {}, nth(1, sg), nth(2, sg), nth(3, sg))
    nsyms = nth(0, se)
    ext_m = nth(1, se)
    str_rev = nth(2, se)
    str_sz = nth(3, se)
    sym_bytes = reverse(nth(4, se))
    tr_pair = xa_obj_coff_proc_trelocs(trelocs_in, text_sz, local_m, ext_m, {}, None)
    trelocs = head(tr_pair)
    tpatch_m = tail(tr_pair)
    dr_pair = xa_obj_coff_proc_drelocs(drelocs_in, data_sz, local_m, ext_m, {}, None)
    drelocs = head(dr_pair)
    dpatch_m = tail(dr_pair)
    hdr_end = al_wrap((20 + al_wrap((nsec * 40))))
    text_ptr = (hdr_end if (text_sz > 0) else 0)
    after_text = al_wrap((hdr_end + text_sz))
    trel_ptr = (after_text if (nt_rels > 0) else 0)
    after_trel = al_wrap((after_text + xa_obj_coff_reloc_tbl_sz(nt_rels)))
    data_off = xa_obj_elf_align(after_trel, 4)
    pad_data = al_wrap((data_off - after_trel))
    data_ptr = (data_off if (data_sz > 0) else 0)
    after_data = al_wrap((data_off + data_sz))
    drel_ptr = (after_data if (nd_rels > 0) else 0)
    after_drel = al_wrap((after_data + xa_obj_coff_reloc_tbl_sz(nd_rels)))
    xdata_off = xa_obj_elf_align(after_drel, 4)
    pad_xdata = al_wrap((xdata_off - after_drel))
    xdata_ptr = (xdata_off if (xdata_sz > 0) else 0)
    after_xdata = al_wrap((xdata_off + xdata_sz))
    pdata_off = xa_obj_elf_align(after_xdata, 4)
    pad_pdata = al_wrap((pdata_off - after_xdata))
    pdata_ptr = (pdata_off if (pdata_sz > 0) else 0)
    after_pdata = al_wrap((pdata_off + pdata_sz))
    prel_ptr = (after_pdata if (np_rels > 0) else 0)
    after_prel = al_wrap((after_pdata + xa_obj_coff_reloc_tbl_sz(np_rels)))
    dw_lay_res = xa_obj_coff_layout_dw(dsecs, after_prel, None)
    sym_ptr = head(dw_lay_res)
    _ochk = (
        raise_err("xa-obj-coff-emit: COFF symbol/string table offset exceeds 32-bit limit")
        if ((sym_ptr > 4294967295) or (str_sz > 4294967295) or (nsyms > 4294967295))
        else True
    )
    dw_lays = tail(dw_lay_res)
    out_rev = (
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
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    xa_obj_elf_push_bytes_list(reverse(str_rev), __th_22)
                                                                                                                                                                            )(xa_obj_elf_push_u32(str_sz, __th_21))
                                                                                                                                                                    )(xa_obj_elf_push_bytes_list(sym_bytes, __th_20))
                                                                                                                                                            )(xa_obj_coff_push_dw_bodies(dsecs, dw_lays, __th_19))
                                                                                                                                                    )(xa_obj_coff_push_reloc_tbl(prelocs, np_rels, __th_18))
                                                                                                                                            )(xa_obj_elf_push_bytes_list(pdata_bytes, __th_17))
                                                                                                                                    )(xa_obj_elf_push_zeros(pad_pdata, __th_16))
                                                                                                                            )(xa_obj_elf_push_bytes_list(xdata_bytes, __th_15))
                                                                                                                    )(xa_obj_elf_push_zeros(pad_xdata, __th_14))
                                                                                                            )(xa_obj_coff_push_reloc_tbl(drelocs, nd_rels, __th_13))
                                                                                                    )(xa_obj_coff_push_payload_patched(data_payload, dpatch_m, __th_12))
                                                                                            )(xa_obj_elf_push_zeros(pad_data, __th_11))
                                                                                    )(xa_obj_coff_push_reloc_tbl(trelocs, nt_rels, __th_10))
                                                                            )(xa_obj_coff_push_payload_patched(text_payload, tpatch_m, __th_9))
                                                                    )(xa_obj_coff_push_dw_shdrs(dw_shnames, dw_lays, __th_8))
                                                            )(xa_obj_coff_push_shdr(".pdata", pdata_sz, pdata_ptr, prel_ptr, np_rels, 1076887616, __th_7))
                                                    )(xa_obj_coff_push_shdr(".xdata", xdata_sz, xdata_ptr, 0, 0, 1076887616, __th_6))
                                            )(xa_obj_coff_push_shdr(".bss", bss_sz, 0, 0, 0, 3226468480, __th_5))
                                    )(xa_obj_coff_push_shdr(".data", data_sz, data_ptr, drel_ptr, nd_rels, 3226468416, __th_4))
                            )(xa_obj_coff_push_shdr(".rdata", 0, 0, 0, 0, 1077936192, __th_3))
                    )(xa_obj_coff_push_shdr(".text", text_sz, text_ptr, trel_ptr, nt_rels, 1615855648, __th_2))
            )(xa_obj_coff_push_fhdr(nsec, sym_ptr, nsyms, __th_1))
    )(None)
    return reverse(out_rev)

# Emit a complete PE/COFF AMD64 .obj byte list from an x86-64 ObjBundle (with optional 16th unwind field).
def xa_obj_coff_emit(bundle0):
    b = xa_obj_prune_bss_bundle(bundle0)
    return xa_obj_coff_emit_with_dsecs(b, xa_obj_leaf_coff_dsecs(b, None))

# Win64-safe `xa_qs_chk` / `xa_qs_slow` / `xa_qs_fix` routines (forward IR): pure user-space x86-64 with
# `lock cmpxchg` + `pause` spinwait, zero `gs:` TLS accesses, zero Linux syscalls, preserving RFLAGS and every
# register. Both `xa_qs_chk` and `xa_qs_slow` open with `push rbp; mov rbp, rsp` (which leaves RFLAGS untouched)
# so the SEH unwind collector emits exact `SET_FPREG` + `PUSH_NONVOL` records; `xa_qs_fix` is a frameless leaf.
def xa_obj_coff_qs_routines_ir():
    pushfq = bytes_byte(156)
    popfq = bytes_byte(157)
    a0 = xa_asm(
        None,
        label("xa_qs_chk"),
        push(5),
        mov_rr(5, 4),
        ascii(pushfq),
        push(0),
        mov_rrip(0, "xa_qs_state"),
        test_rr(0, 0),
        jcc("e", ".Lxa_qs_call_slow"),
        label(".Lxa_qs_ret"),
        pop(0),
        ascii(popfq),
        pop(5),
        ret(),
        label(".Lxa_qs_call_slow"),
        call("xa_qs_slow"),
        jmp(".Lxa_qs_ret"),
        label("xa_qs_slow"),
        push(5),
        mov_rr(5, 4),
        push(3),
        push(6),
        push(7),
        push(1),
        push(2),
        push(8),
        push(9),
        push(10),
        push(11),
        lea_rip(3, "xa_qs_state"),
        label(".Lxa_qs_retry"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_out"),
        mov_ri(0, 0),
        mov_ri(1, 1),
        lock_cmpxchg_mr(3, 8, 1),
        jcc("ne", ".Lxa_qs_spin"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_unlock"),
        call("xa_qs_fix"),
        mov_ri(0, 1),
        mov_mr(3, 0, 0),
        label(".Lxa_qs_unlock"),
        mov_ri(0, 0),
        mov_mr(3, 8, 0),
        jmp(".Lxa_qs_out"),
        label(".Lxa_qs_spin"),
        pause(),
        jmp(".Lxa_qs_retry"),
        label(".Lxa_qs_out"),
        pop(11),
        pop(10),
        pop(9),
        pop(8),
        pop(2),
        pop(1),
        pop(7),
        pop(6),
        pop(3),
        pop(5),
        ret()
    )
    return xa_qs_fix_ir(a0)

# Emit Win64 `xa_init_program` plus lazy 8B/cell global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`)
# and `xa_qs_chk`/`xa_qs_slow`/`xa_qs_fix`, returning `(modf init-ir qs-data)` (zero overhead when no static quotes).
def xa_obj_coff_init_program_ir_qs(cmod, top_fn, tc_r15_p):
    qmod0 = cons(None, cons(None, tail(tail(cmod))))
    sq = (
        None
        if al_truthy(xa_cmod_sandbox_p(qmod0))
        else xa_qs_static_quos(reverse(xa_cmod_xcmquos(qmod0)), None)
    )
    if (sq is None):
        ipr = xa_obj_x64_init_program_ir_opts(cmod, top_fn, tc_r15_p)
        return [head(ipr), tail(ipr), None]
    else:
        st0 = [qmod0, {}, None, 0, {}, None, 0, {}, {}, None, 0]
        ir = xa_qs_images_loop(sq, None, st0)
        st1 = al_at(ir, 1)
        qmod1 = al_at(st1, 0)
        ncells = al_at(st1, 10)
        eager = xa_qs_eager_quos(reverse(xa_cmod_xcmquos(qmod1)), xa_qs_qid_set(sq, {}), None)
        ipr = xa_obj_x64_init_program_ir_for(qmod1, eager, top_fn, tc_r15_p)
        packed = bytes_concat(reverse(al_at(st1, 9)))
        qsd = xa_qs_data(al_at(ir, 0), al_at(st1, 5), reverse(al_at(st1, 2)), packed, ncells, qmod1)
        return [head(ipr), xa_append_fast(tail(ipr), xa_obj_coff_qs_routines_ir()), qsd]

# Convert a section payload (binary string or list of byte ints) to a binary string.
# local
def xa_obj_coff_as_str(payload):
    if stringp(payload):
        return payload
    else:
        return xa_dwc_bytes(reverse(payload))

# Map logical DWARF relocation target symbol to its COFF section symbol table index (sections 7..14 = syms 12..26).
# local
def xa_obj_coff_dw_target_sym(k):
    if al_eq(k, sym("text")):
        return 0
    elif al_eq(k, sym("abbrev")):
        return 12
    elif al_eq(k, sym("info")):
        return 14
    elif al_eq(k, sym("line")):
        return 16
    elif al_eq(k, sym("ranges")):
        return 18
    elif al_eq(k, sym("frame")):
        return 22
    elif al_eq(k, sym("loc")):
        return 24
    elif al_eq(k, sym("str")):
        return 26
    else:
        raise RuntimeError(("xa-obj-coff-emit-dbg: unknown DWARF reloc target: " + str(k)))

# Convert DWARF relocs `(off ty tgt addend)` into `(coff-rels . patch-map)` using ADDR64 (1) and SECREL (11),
# failing closed if a relocation type is unknown or its patched bytes fall outside `[0, sec-sz]`.
# local
def xa_obj_coff_proc_dw_rels(rels, sec_sz, patch_m, acc):
    if (rels is None):
        return cons(reverse(acc), patch_m)
    else:
        r = head(rels)
        off = nth(0, r)
        ty = nth(1, r)
        sidx = xa_obj_coff_dw_target_sym(nth(2, r))
        add = nth(3, r)
        w = (8 if al_num_eq(ty, 1) else (4 if al_num_eq(ty, 10) else raise_err(("xa-obj-coff-emit-dbg: unsupported DWARF reloc type: " + str(ty)))))
        _bchk = (
            True
            if (numberp(off) and (off >= 0) and (off <= al_wrap((sec_sz - w))))
            else raise_err(("xa-obj-coff-emit-dbg: DWARF reloc offset out of bounds: " + str(off)))
        )
        rtype = (1 if al_num_eq(ty, 1) else 11)
        pm1 = (
            xa_obj_coff_patch_u64(patch_m, off, add)
            if al_num_eq(ty, 1)
            else xa_obj_coff_patch_u32(patch_m, off, add)
        )
        return xa_obj_coff_proc_dw_rels(tail(rels), sec_sz, pm1, cons([off, sidx, rtype], acc))

# Public entry point for validating and lowering DWARF relocations `(off ty tgt addend)` against section size `sec-sz`.
def xa_obj_coff_dw_rels_check(rels, sec_sz):
    return xa_obj_coff_proc_dw_rels(rels, sec_sz, {}, None)

# Build all 8 DWARF 4 section records for Win64 COFF from assembled `.text`/`.data`, ObjBundle symbols, `-g` spec
# and optional `extra` (`#(xdbg-tbl dctx funs ftypes)` for locals, statement lines, inlined frames and structs).
# Returns a list of 8 records `(name payload patch-map relocs align-chars)` for `.debug_abbrev`..`.debug_str`.
# local
# !caps: (!fs-ro !try)
def xa_obj_coff_build_dwarf(text_s, data_s, locals, globals, dbg, extra):
    bs = xa_dwo_m_bundle_syms(append(locals, globals), data_s, {}, {}, None)
    lmap = al_at(bs, 0)
    usrcs = nth(1, dbg)
    rsrcs = nth(2, dbg)
    sc = xa_dw_scan_sources(usrcs)
    ctx = [
        lmap,
        al_at(bs, 1),
        xa_dw_lam_owners(al_at(bs, 2), {}),
        al_at(sc, 0),
        al_at(sc, 1),
        xa_dw_scan_rt_sources(rsrcs, 1, {}, None),
        al_wrap((al_len(rsrcs) + 1))
    ]
    fs = xa_dw_fill_lines(
        xa_dw_fn_records(xa_dwc_isort(map_keys(lmap)), al_len(text_s), ctx, None),
        al_at(sc, 2)
    )
    ufs = xa_dw_filter_user(fs, True, None)
    rfs = xa_dw_filter_user(fs, None, None)
    disp = xa_dw_display(dbg)
    ex = xa_dwo_build_extra(ufs, text_s, sc, extra, None, None, xa_dw_scan_structs(usrcs))
    uss = head(ex)
    uext = tail(ex)
    loc_s = (al_at(uext, 4) if vecp(uext) else "")
    l1 = xa_dwo_line(ufs, al_at(disp, 1), uss, 0)
    l1b = xa_dwo_bytes(l1)
    l2 = xa_dwo_line(rfs, append(al_at(disp, 3), ["<alien-runtime>"]), None, al_len(l1b))
    line_s = (l1b + xa_dwo_bytes(l2))
    rg1 = xa_dw_ranges(xa_dwo_rel_runs(ufs), None)
    rg_s = (rg1 + xa_dw_ranges(xa_dwo_rel_runs(rfs), None))
    i1 = xa_dwo_cu_info(
        ufs,
        ("<unknown>" if (al_at(disp, 1) is None) else head(al_at(disp, 1))),
        al_at(disp, 0),
        0,
        0,
        0,
        uext,
        xa_dw_strtab_new()
    )
    i1b = al_at(i1, 0)
    i2 = xa_dwo_cu_info(
        rfs,
        "<alien-runtime>",
        al_at(disp, 2),
        al_len(rg1),
        al_len(l1b),
        al_len(i1b),
        None,
        al_at(i1, 1)
    )
    info_s = (i1b + al_at(i2, 0))
    str_s = xa_dw_strtab_bytes(al_at(i2, 1))
    a1 = xa_dwo_aranges(xa_dw_runs(ufs, 0, None, None), 0, 0)
    a1b = xa_dwo_bytes(a1)
    a2 = xa_dwo_aranges(xa_dw_runs(rfs, 0, None, None), al_len(i1b), al_len(a1b))
    ar_s = (a1b + xa_dwo_bytes(a2))
    fr = xa_dwc_debug_frame(text_s, 0, xa_dw_cfi_funcs(fs, 0, None), None)
    fr_s = al_at(fr, 0)
    ir = xa_obj_coff_proc_dw_rels(append(al_at(i1, 2), al_at(i2, 2)), al_len(info_s), {}, None)
    lr = xa_obj_coff_proc_dw_rels(append(tail(l1), tail(l2)), al_len(line_s), {}, None)
    ar = xa_obj_coff_proc_dw_rels(append(tail(a1), tail(a2)), al_len(ar_s), {}, None)
    frr = xa_obj_coff_proc_dw_rels(xa_dwo_frame_rel(al_at(fr, 3), None), al_len(fr_s), {}, None)
    c1 = 1108344896
    c8 = 1111490624
    return [
        [".debug_abbrev", xa_dw_abbrev(), {}, None, c1],
        [".debug_info", info_s, tail(ir), head(ir), c1],
        [".debug_line", line_s, tail(lr), head(lr), c1],
        [".debug_ranges", rg_s, {}, None, c1],
        [".debug_aranges", ar_s, tail(ar), head(ar), c1],
        [".debug_frame", fr_s, tail(frr), head(frr), c8],
        [".debug_loc", loc_s, {}, None, c1],
        [".debug_str", str_s, {}, None, c1]
    ]

# Emit COFF section + aux symbol entries for DWARF sections `dsecs` from section number `secn`, returning
# `(str-rev str-off acc shdr-names)` with inline names for <= 8 bytes or `"/<str-table-offset>"` for > 8 bytes.
# local
def xa_obj_coff_push_dw_syms(dsecs, secn, str_rev, str_off, acc, names_rev):
    if (dsecs is None):
        return [str_rev, str_off, acc, reverse(names_rev)]
    else:
        ds = head(dsecs)
        nm = nth(0, ds)
        sz = al_len(nth(1, ds))
        nr = xa_list_len(nth(3, ds))
        shname = (nm if (al_len(nm) <= 8) else ("/" + str(str_off)))
        _nchk = (
            True
            if (al_len(shname) <= 8)
            else raise_err(("xa-obj-coff-emit-dbg: COFF /offset section name exceeds 8 bytes: " + shname))
        )
        sr = xa_obj_coff_push_sym(nm, 0, secn, 0, 3, 1, str_rev, str_off, acc)
        sa = xa_obj_coff_push_aux_sec(sz, nr, secn, nth(0, sr))
        return xa_obj_coff_push_dw_syms(tail(dsecs), al_wrap((secn + 1)), nth(1, sr), nth(2, sr), sa, cons(shname, names_rev))

# Compute `(file-off raw-ptr rel-ptr nrels pad)` layout tuples for DWARF sections `dsecs` starting at `pos`.
# local
def xa_obj_coff_layout_dw(dsecs, pos, acc):
    if (dsecs is None):
        return cons(pos, reverse(acc))
    else:
        ds = head(dsecs)
        sz = al_len(nth(1, ds))
        nr = xa_list_len(nth(3, ds))
        al = (8 if al_num_eq(nth(4, ds), 1111490624) else 4)
        off = xa_obj_elf_align(pos, al)
        pad = al_wrap((off - pos))
        rptr = (off if (sz > 0) else 0)
        after_d = al_wrap((off + sz))
        rel_ptr = (after_d if (nr > 0) else 0)
        rel_sz = xa_obj_coff_reloc_tbl_sz(nr)
        return xa_obj_coff_layout_dw(tail(dsecs), al_wrap((after_d + rel_sz)), cons([sz, rptr, rel_ptr, nr, pad, nth(4, ds)], acc))

# Push 40-byte COFF section headers for DWARF sections using their `/offset` string-table names.
# local
def xa_obj_coff_push_dw_shdrs(names, lays, acc):
    if (names is None):
        return acc
    else:
        l = head(lays)
        return xa_obj_coff_push_dw_shdrs(tail(names), tail(lays), xa_obj_coff_push_shdr(head(names), nth(0, l), nth(1, l), nth(2, l), nth(3, l), nth(5, l), acc))

# Push raw payloads (with inline reloc patches) and relocation tables for DWARF sections `dsecs`.
# local
def xa_obj_coff_push_dw_bodies(dsecs, lays, acc):
    if (dsecs is None):
        return acc
    else:
        ds = head(dsecs)
        l = head(lays)
        __th_1 = acc
        __th_2 = xa_obj_elf_push_zeros(nth(4, l), __th_1)
        __th_3 = xa_obj_coff_push_payload_patched(nth(1, ds), nth(2, ds), __th_2)
        __th_4 = xa_obj_coff_push_reloc_tbl(nth(3, ds), nth(3, l), __th_3)
        return xa_obj_coff_push_dw_bodies(tail(dsecs), tail(lays), __th_4)

# Emit a PE/COFF AMD64 .obj byte list with DWARF 4 debug sections (`.debug_abbrev`..`.debug_str`) and 0-byte
# `.text`/`.data`/`.bss`/`.xdata`/`.pdata` section drift vs `xa-obj-coff-emit`.
# !caps: (!fs-ro !try)
def xa_obj_coff_emit_dbg(bundle0, dbg, extra):
    bundle = xa_obj_prune_bss_bundle(bundle0)
    dsecs = xa_obj_coff_build_dwarf(xa_obj_coff_as_str(xa_obj_b_text(bundle)), xa_obj_coff_as_str(xa_obj_b_data(bundle)), xa_obj_b_locals(bundle), xa_obj_b_globals(bundle), dbg, extra)
    return xa_obj_coff_emit_with_dsecs(bundle, xa_obj_leaf_coff_dsecs(bundle, dsecs))

# True when any FFI parameter descriptor in `params` has C type `"f64"`.
def xa_be_leaf_has_f64_p(params):
    if (params is None):
        return None
    elif al_equal(xa_be_x64_param_fty(head(params)), "f64"):
        return True
    else:
        return xa_be_leaf_has_f64_p(tail(params))

# Count GPR (integer/pointer/bool) and FPR (`f64`) parameters in `params`, returning `(ngpr . nfpr)`.
def xa_be_leaf_count_regs(params, ng, nf):
    if (params is None):
        return cons(ng, nf)
    elif al_equal(xa_be_x64_param_fty(head(params)), "f64"):
        return xa_be_leaf_count_regs(tail(params), ng, al_wrap((nf + 1)))
    else:
        return xa_be_leaf_count_regs(tail(params), al_wrap((ng + 1)), nf)

# True when AIR operand `o` is `(var name)`.
def xa_be_leaf_op_var_p(o):
    return (pairp(o) and (al_eq(head(o), sym("var")) and (pairp(tail(o)) and stringp(nth(1, o)))))

# True when AIR operand `o` is `(imm-i v)`.
def xa_be_leaf_op_immi_p(o, v):
    return (pairp(o) and (al_eq(head(o), sym("imm-i")) and al_equal(nth(1, o), v)))

# True when AIR operand `o` is `(imm-type ty)`.
def xa_be_leaf_op_ty_p(o, ty):
    return (pairp(o) and (al_eq(head(o), sym("imm-type")) and al_equal(str(nth(1, o)), ty)))

# SysV x86-64 volatile-only RA target for compiling register-only leaf clones (zero callee-saved registers).
def xa_be_x64_leaf_ra_tgt_sysv():
    return xa_air_ra_mk_target(
        "x86-64",
        None,
        None,
        ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"],
        [
            "xmm0",
            "xmm1",
            "xmm2",
            "xmm3",
            "xmm4",
            "xmm5",
            "xmm6",
            "xmm7",
            "xmm8",
            "xmm9",
            "xmm10",
            "xmm11",
            "xmm12",
            "xmm13",
            "xmm14"
        ],
        None,
        ["rbx", "rbp", "rsp", "r12", "r13", "r14", "r15"],
        ["r11", "xmm15"],
        8,
        ["rdi", "rsi", "rdx", "rcx", "r8", "r9"],
        ["rax", "rdx", "rcx", "r8"]
    )

# Win64 x86-64 volatile-only RA target for compiling register-only leaf clones (zero rdi/rsi/rbx/rbp/r12..r15/xmm6..15).
def xa_be_x64_leaf_ra_tgt_win64():
    return xa_air_ra_mk_target(
        "x86-64",
        None,
        None,
        ["rax", "rcx", "rdx", "r8", "r9", "r10"],
        ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
        None,
        ["rbx", "rbp", "rsp", "rsi", "rdi", "r12", "r13", "r14", "r15"],
        ["r11"],
        8,
        ["rcx", "rdx", "r8", "r9"],
        ["rax", "rdx", "rcx", "r8"]
    )

# Check an x86-64 export-c signature against target ABI limits: Win64 <= 4 positional args, SysV <= 6 GPR + <= 8 XMM.
def xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, win64_p, gi, fi):
    if (params is None):
        return xa_be_x64_leaf_in_p(ret_ty, ["i64", "int", "bool", "void", "f64"])
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            if al_truthy((al_bool((al_wrap((gi + fi)) < 4)) if al_truthy(win64_p) else al_bool((fi < 8)))):
                return xa_be_x64_leaf_sig_ok_td_p(tail(params), ret_ty, win64_p, gi, al_wrap((fi + 1)))
            else:
                return None
        elif (al_truthy(xa_be_x64_leaf_int_fty_p(fty)) or al_equal(fty, "bool")):
            if al_truthy((al_bool((al_wrap((gi + fi)) < 4)) if al_truthy(win64_p) else al_bool((gi < 6)))):
                return xa_be_x64_leaf_sig_ok_td_p(tail(params), ret_ty, win64_p, al_wrap((gi + 1)), fi)
            else:
                return None
        else:
            return None

# Return the argument GPRs holding tagged fixnums after leaf-entry packing and tagging (skipping `f64` params).
def xa_be_x64_leaf_fix_regs_td(params, regs, gi, acc):
    if (params is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            return xa_be_x64_leaf_fix_regs_td(tail(params), regs, gi, acc)
        elif al_truthy(xa_be_x64_leaf_int_fty_p(fty)):
            return xa_be_x64_leaf_fix_regs_td(tail(params), regs, al_wrap((gi + 1)), cons(nth(gi, regs), acc))
        else:
            return xa_be_x64_leaf_fix_regs_td(tail(params), regs, al_wrap((gi + 1)), acc)

# Count `i64`/`int` parameters in `params` for 61-bit range-check bias amortization.
def xa_be_x64_leaf_cnt_i64(params, n):
    if (params is None):
        return n
    else:
        fty = xa_be_x64_param_fty(head(params))
        return xa_be_x64_leaf_cnt_i64(tail(params), (al_wrap((n + 1)) if (al_equal(fty, "i64") or al_equal(fty, "int")) else n))

# Range-check integer/pointer arguments into `r11` without modifying any C argument GPR or XMM register.
# On Win64, slot `pos` is in `(rcx rdx r8 r9)`; on SysV, integer slot `gi` is in `(rdi rsi rdx rcx r8 r9)`.
def xa_be_x64_leaf_chk_loop_td(params, pos, gi, win64_p, use_bias, acc):
    if (params is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            return xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), gi, win64_p, use_bias, acc)
        else:
            reg = (nth(pos, [1, 2, 8, 9]) if al_truthy(win64_p) else nth(gi, [7, 6, 2, 1, 8, 9]))
            if (al_truthy(use_bias) and (al_equal(fty, "i64") or al_equal(fty, "int"))):
                __th_1 = acc
                __th_2 = cons([148, 0, reg, 10, 0, 0], __th_1)
                __th_3 = cons([35, 0, 61], __th_2)
                __th_4 = cons([25, 11, 0], __th_3)
                return xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), win64_p, use_bias, __th_4)
            elif (al_equal(fty, "i64") or al_equal(fty, "int")):
                __th_1 = acc
                __th_2 = cons([1, 0, reg], __th_1)
                __th_3 = cons([34, 0, 3], __th_2)
                __th_4 = cons([36, 0, 3], __th_3)
                __th_5 = cons([27, 0, reg], __th_4)
                __th_6 = cons([25, 11, 0], __th_5)
                return xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), win64_p, use_bias, __th_6)
            elif (al_equal(fty, "u64") or al_equal(fty, "c-ptr") or al_equal(fty, "leaf-ptr56")):
                __th_1 = acc
                __th_2 = cons([1, 0, reg], __th_1)
                __th_3 = cons([35, 0, (56 if al_equal(fty, "leaf-ptr56") else 60)], __th_2)
                __th_4 = cons([25, 11, 0], __th_3)
                return xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), win64_p, use_bias, __th_4)
            else:
                return xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), win64_p, use_bias, acc)

# Count total non-f64 (GPR) parameters in `params`.
# local
def xa_be_x64_leaf_cnt_gpr(params, n):
    if (params is None):
        return n
    else:
        return xa_be_x64_leaf_cnt_gpr(tail(params), (n if al_equal(xa_be_x64_param_fty(head(params)), "f64") else al_wrap((n + 1))))

# Fast SysV path for 2..5 GPR params with >=2 `i64`/`int` args: accumulate `(arg + 2^60)` via OR into `rax`
# (using unused volatile `r9`) and perform ONE `shr rax, 61; or r11, rax` instead of N serial shifts.
# local
def xa_be_x64_leaf_chk_i64_or_loop(params, gi, seen_i64, acc):
    if (params is None):
        if al_truthy(seen_i64):
            return cons([25, 11, 0], cons([35, 0, 61], acc))
        else:
            return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            return xa_be_x64_leaf_chk_i64_or_loop(tail(params), gi, seen_i64, acc)
        else:
            reg = nth(gi, [7, 6, 2, 1, 8, 9])
            if (al_equal(fty, "i64") or al_equal(fty, "int")):
                a1 = (
                    cons([25, 0, 9], cons([148, 9, reg, 10, 0, 0], acc))
                    if al_truthy(seen_i64)
                    else cons([148, 0, reg, 10, 0, 0], acc)
                )
                return xa_be_x64_leaf_chk_i64_or_loop(tail(params), al_wrap((gi + 1)), True, a1)
            elif (al_equal(fty, "u64") or al_equal(fty, "c-ptr") or al_equal(fty, "leaf-ptr56")):
                a1 = cons(
                    [25, 11, 9],
                    cons([35, 9, (56 if al_equal(fty, "leaf-ptr56") else 60)], cons([1, 9, reg], acc))
                )
                return xa_be_x64_leaf_chk_i64_or_loop(tail(params), al_wrap((gi + 1)), seen_i64, a1)
            else:
                return xa_be_x64_leaf_chk_i64_or_loop(tail(params), al_wrap((gi + 1)), seen_i64, acc)

# Emit non-negative fast-filter `((a0 | a1 | ...) >>> 60)` OR'd into `r11` (leaves `rax` = top nibble, `r11` = guard | top nibble).
# local
def xa_be_x64_leaf_chk_nn_loop(params, gi, seen, acc):
    if (params is None):
        if al_truthy(seen):
            return cons([25, 11, 0], cons([35, 0, 60], acc))
        else:
            return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            return xa_be_x64_leaf_chk_nn_loop(tail(params), gi, seen, acc)
        else:
            reg = nth(gi, [7, 6, 2, 1, 8, 9])
            a1 = (cons([25, 0, reg], acc) if al_truthy(seen) else cons([1, 0, reg], acc))
            return xa_be_x64_leaf_chk_nn_loop(tail(params), al_wrap((gi + 1)), True, a1)

# Emit fast non-negative 60-bit filter `(a0 | a1 | ...) >>> 60` into `rax` and OR into `r11` onto `acc`.
def xa_be_x64_leaf_chk_nn_args(params, acc):
    return xa_be_x64_leaf_chk_nn_loop(params, 0, None, acc)

# Emit `(a0 | a1 | ...) >>> 60` into `rax` (sets ZF iff all integer params are in `[0, 2^60-1]`).
def xa_be_x64_leaf_nn_test_rax(params, gi, seen, acc):
    if (params is None):
        if al_truthy(seen):
            return cons([35, 0, 60], acc)
        else:
            return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            return xa_be_x64_leaf_nn_test_rax(tail(params), gi, seen, acc)
        else:
            reg = nth(gi, [7, 6, 2, 1, 8, 9])
            a1 = (cons([25, 0, reg], acc) if al_truthy(seen) else cons([1, 0, reg], acc))
            return xa_be_x64_leaf_nn_test_rax(tail(params), al_wrap((gi + 1)), True, a1)

# Emit target-aware 61-bit range checks for all integer/pointer params onto reversed accumulator `acc`.
def xa_be_x64_leaf_chk_args_td(params, win64_p, acc):
    ni64 = xa_be_x64_leaf_cnt_i64(params, 0)
    use_bias = al_bool((ni64 >= 2))
    a0 = (cons([4, 10, 1152921504606846976], acc) if al_truthy(use_bias) else acc)
    if (al_truthy(use_bias) and (not al_truthy(win64_p)) and (xa_be_x64_leaf_cnt_gpr(params, 0) <= 5)):
        return xa_be_x64_leaf_chk_i64_or_loop(params, 0, None, a0)
    else:
        return xa_be_x64_leaf_chk_loop_td(params, 0, 0, win64_p, use_bias, a0)

# Pack Win64 positional arguments (`pos -> gi` for GPRs, `pos -> fi` for XMMs; always `gi <= pos` and `fi <= pos` so
# ascending order is cycle-free) and tag integer/bool scalars in place for both SysV and Win64 leaf entries.
def xa_be_x64_leaf_tag_args_td(params, pos, gi, fi, win64_p, acc):
    if (params is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            a1 = (cons([94, fi, pos], acc) if (al_truthy(win64_p) and (not al_num_eq(fi, pos))) else acc)
            return xa_be_x64_leaf_tag_args_td(tail(params), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), win64_p, a1)
        else:
            src = (nth(pos, [1, 2, 8, 9]) if al_truthy(win64_p) else nth(gi, [7, 6, 2, 1, 8, 9]))
            reg = (nth(gi, [1, 2, 8, 9]) if al_truthy(win64_p) else src)
            a0 = (cons([1, reg, src], acc) if (not al_num_eq(reg, src)) else acc)
            a1 = (cons([34, reg, 3], a0) if (al_equal(fty, "i64") or
                al_equal(fty, "int") or
                al_equal(fty, "u64") or
                al_equal(fty, "c-ptr") or
                al_equal(fty, "leaf-ptr56")) else (a0 if al_equal(fty, "leaf-raw64") else ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (lambda __th_4: cons([141, reg], __th_4))(cons([140, "ne", reg], __th_3))
                            )(cons([28, reg, reg], __th_2))
                    )(cons([141, reg], __th_1))
            )(a0) if al_equal(fty, "leaf-rawbool") else (cons([34, reg, 3], cons([145, 32, reg, reg], a0)) if al_equal(fty, "i32") else (cons([34, reg, 3], cons([56, reg, reg], a0)) if al_equal(fty, "u32") else ((
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (lambda __th_6: cons([1, reg, 11], __th_6))(cons([76, "ne", 11, 10], __th_5))
                                            )(cons([16, 10, "rt_val_t"], __th_4))
                                    )(cons([4, 11, 7], __th_3))
                            )(cons([28, reg, reg], __th_2))
                    )(cons([141, reg], __th_1))
            )(a0) if al_equal(fty, "bool") else raise_err(("xa-be-x64-leaf-tag-args-td: unsupported type: " + fty))))))))
            return xa_be_x64_leaf_tag_args_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), fi, win64_p, a1)

# Emit a target-aware x86-64 `--lib` leaf-entry trampoline (Linux SysV, Android `tc-r15`, or Win64 COFF) in the
# three-symbol layout: frameless `c-sym`, then `xa_lf_fast_<c-sym>` and `xa_lf_slow_<c-sym>` (local non-dot labels;
# on Win64 `xa-obj-x64-collect-unwind` gives the framed slow path exact `.pdata`/`.xdata`).
# The SysV v2 slow arm (`gs:` or `tc-r15`) already clears ffi-last-err with balanced rt_lib_err_active accounting.
# Representation tags (nil for the int-only paths) pick each argument's entry check and packing.
def xa_be_x64_leaf_emit_tramp_td(c_sym, alien_fn, params, ret_ty, on_err, clone, td):
    return xa_be_x64_leaf_emit_tramp_tags(c_sym, alien_fn, params, ret_ty, on_err, clone, td, None)

# Tag-aware x86-64 `--lib` leaf-entry trampoline (see `xa-be-x64-leaf-emit-tramp-td`).
def xa_be_x64_leaf_emit_tramp_tags(c_sym, alien_fn, params, ret_ty, on_err, clone, td, tags):
    eps = xa_be_leaf_entry_params(params, tags)
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    tc_r15_p = (xa_tgt_tc_r15_p(td) if (not (td is None)) else None)
    l_slow = xa_be_leaf_slow_lbl(c_sym)
    slow0 = (
        xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err)
        if al_truthy(win64_p)
        else xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, alien_fn, params, ret_ty, tc_r15_p, on_err)
    )
    g0 = (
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
                                                    (lambda __th_7: cons([25, 11, 10], __th_7))(cons([31, 10, 255], __th_6))
                                            )(cons([16, 10, "rt_lib_init_errbuf"], __th_5))
                                    )(cons([25, 11, 10], __th_4))
                            )(cons([16, 10, "rt_lib_err_active"], __th_3))
                    )(cons([33, 11, 1], __th_2))
            )(cons([16, 11, "rt_lib_init_state"], __th_1))
    )([[0, c_sym]])
    g1 = cons([5, "ne", l_slow], xa_be_x64_leaf_chk_args_td(eps, win64_p, g0))
    g2 = xa_be_x64_leaf_tag_args_td(eps, 0, 0, 0, win64_p, g1)
    if al_equal(head(slow0), [0, c_sym]):
        return xa_rev_prepend(
            g2,
            cons([0, xa_be_leaf_fast_lbl(c_sym)], xa_append_fast(clone, cons([0, l_slow], tail(slow0))))
        )
    else:
        raise RuntimeError(("xa-be-x64-leaf-emit-tramp-td: general trampoline must start at its C symbol: " + c_sym))

# Build the verified register-only leaf body clone of export d (target label flbl) from idx for td as
# `(clone . tags)` (tags nil for the int-only paths, the representation tags of a unified AIR-L clone otherwise), or
# nil. Unified clones holding a `(trap "leaf_bail")` decline here: lowering it needs the explicit internal clone
# context of the framed Tier-2 codegen (Section 3.5), never the `no-tc` attribute alone.
def xa_be_x64_leaf_clone_try_tags(d, flbl, idx, td):
    params = xa_ffi_exp_params(d)
    ret_ty = str(xa_ffi_exp_ret(d))
    c_sym = xa_ffi_exp_c_sym(d)
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    hit = idx.get(flbl)
    has_f64 = (True if al_equal(ret_ty, "f64") else xa_be_leaf_has_f64_p(params))
    name_ok = (
        (
            al_equal(string_downcase(str(xa_air_fn_name(head(hit)))), string_downcase(str(xa_ffi_exp_alien_fn(d))))
            if al_truthy(xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, win64_p, 0, 0))
            else None
        )
        if pairp(hit)
        else None
    )
    if (not al_truthy(name_ok)):
        return None
    elif al_truthy(has_f64):
        u = xa_be_leaf_unbox_air_tags(head(hit), params, ret_ty)
        cl = (
            None
            if ((u is None) or al_truthy(xa_be_leaf_fn_has_bail_p(head(u))))
            else xa_be_x64_leaf_compile_clone_tags(head(u), flbl, c_sym, params, tail(u), win64_p, td)
        )
        if (cl is None):
            return None
        else:
            return cons(cl, tail(u))
    elif (al_truthy(win64_p) and al_truthy(xa_be_x64_leaf_air_ok_p(head(hit), params, ret_ty))):
        cl = xa_be_x64_leaf_compile_clone(head(hit), flbl, c_sym, params, ret_ty, win64_p, td)
        if (cl is None):
            return None
        else:
            return cons(cl, None)
    elif ((not al_truthy(win64_p)) and al_truthy(xa_be_x64_leaf_air_ok_p(head(hit), params, ret_ty))):
        cl = xa_be_x64_leaf_clone_ir_opts(
            tail(hit),
            flbl,
            (".Lleaf_" + c_sym),
            (".Llf_" + (c_sym + "_")),
            xa_be_x64_leaf_fix_regs(params, 0, None),
            ret_ty,
            None
        )
        if (cl is None):
            return None
        else:
            return cons(cl, None)
    else:
        return None

# Legacy clone entry (shared freestanding trampolines pack arguments without representation tags): a unified clone
# is returned only when every tag packs identically there.
def xa_be_x64_leaf_clone_try(d, flbl, idx, td):
    r = xa_be_x64_leaf_clone_try_tags(d, flbl, idx, td)
    if (pairp(r) and al_truthy(xa_be_leaf_legacy_tags_p(tail(r)))):
        return head(r)
    else:
        return None

# Build the leaf-entry trampoline of export d (target label flbl) from idx for target td, or nil when proofs decline.
# Every eligible `--lib` export (int-only, f64, mixed, c-ptr, u64, bool) goes through the unified AIR-L pipeline and
# the three-symbol layout; there is no separate int-only path.
def xa_be_x64_leaf_tramp_try(d, flbl, idx, td):
    u = xa_be_x64_leaf_u_try(d, flbl, idx, td)
    if (u is None):
        return None
    else:
        return xa_be_x64_leaf_emit_tramp3(
            xa_ffi_exp_c_sym(d),
            flbl,
            xa_ffi_exp_params(d),
            str(xa_ffi_exp_ret(d)),
            xa_ffi_exp_on_error(d),
            u,
            td,
            u[4]
        )

# Compile a unified AIR-L clone with MIR `ret-conv = nil` (the converted value is already in rax/xmm0) and the
# tagged-argument registers taken from the representation tags.
def xa_be_x64_leaf_compile_clone_tags(lfn, flbl, c_sym, params, tags, win64_p, td):
    ra_tgt = (xa_be_x64_leaf_ra_tgt_win64() if al_truthy(win64_p) else xa_be_x64_leaf_ra_tgt_sysv())
    fm = map_put({}, xa_air_fn_name(lfn), [flbl, ""])
    cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
        lfn,
        fm,
        {},
        xa_cmod_new(),
        None,
        True,
        ra_tgt,
        {},
        td,
        None,
        None
    )
    if (al_truthy(xa_air_err_p(cr)) or (not (xa_cmod_xcmdata(nth(1, tail(cr))) is None))):
        return None
    else:
        return xa_be_x64_leaf_clone_ir_opts(
            nth(0, tail(cr)),
            flbl,
            (".Lleaf_" + c_sym),
            (".Llf_" + (c_sym + "_")),
            xa_be_x64_leaf_fix_regs_tags(xa_be_leaf_entry_params(params, tags), ([1, 2, 8, 9] if al_truthy(win64_p) else [7, 6, 2, 1, 8, 9]), 0, None),
            xa_be_leaf_clone_ret_ty(lfn),
            win64_p
        )

# Argument GPRs holding tagged fixnums after tag-aware entry packing (skipping `f64` params).
def xa_be_x64_leaf_fix_regs_tags(eps, regs, gi, acc):
    if (eps is None):
        return acc
    else:
        fty = xa_be_x64_param_fty(head(eps))
        if al_equal(fty, "f64"):
            return xa_be_x64_leaf_fix_regs_tags(tail(eps), regs, gi, acc)
        elif al_truthy(xa_be_leaf_tagged_fty_p(fty)):
            return xa_be_x64_leaf_fix_regs_tags(tail(eps), regs, al_wrap((gi + 1)), cons(nth(gi, regs), acc))
        else:
            return xa_be_x64_leaf_fix_regs_tags(tail(eps), regs, al_wrap((gi + 1)), acc)

# True when x86-64 MIR instruction `ins` unconditionally defines GPR `r` without reading `r` first.
def xa_be_x64_leaf_pure_def_p(ins, r):
    op = head(ins)
    if al_equal(op, 145):
        return (al_equal(nth(2, ins), r) and al_bool((not al_equal(nth(3, ins), r))))
    elif (not al_equal(nth(1, ins), r)):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(op, [4, 16, 80])):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(op, [1, 2, 14, 38, 56, 77, 135, 143, 245])):
        return al_bool((not al_equal(nth(2, ins), r)))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [40, 42, 44, 120, 148, 187, 246, 247])):
        return (al_bool((not al_equal(nth(2, ins), r))) and al_bool((not al_equal(nth(3, ins), r))))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [27, 163])):
        return al_equal(nth(2, ins), r)
    else:
        return None

# Tail-recursive worklist walk proving GPR `r` is never read before being defined on any path in `wl`.
def xa_be_x64_leaf_r11_dead_wl(wl, r, tails, seen):
    if (wl is None):
        return True
    else:
        xs = head(wl)
        rest = tail(wl)
        if (xs is None):
            return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
        elif (not pairp(head(xs))):
            return None
        elif al_equal(head(head(xs)), 21):
            if al_truthy(xa_be_x64_leaf_in_p(r, [0, 1, 2, 8])):
                return None
            else:
                return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
        elif al_equal(head(head(xs)), 0):
            l = nth(1, head(xs))
            if (l in seen):
                return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
            else:
                return xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), rest), r, tails, map_put(seen, l, True))
        elif al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [7, 8])):
            tgt = nth(1, head(xs))
            if (tgt in seen):
                return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
            elif (tgt in tails):
                return xa_be_x64_leaf_r11_dead_wl(cons(tails.get(tgt), rest), r, tails, map_put(seen, tgt, True))
            else:
                return None
        elif al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [5, 6])):
            tgt = nth(2, head(xs))
            if (tgt in seen):
                return xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), rest), r, tails, seen)
            elif (tgt in tails):
                return xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), cons(tails.get(tgt), rest)), r, tails, map_put(seen, tgt, True))
            else:
                return None
        elif al_truthy(xa_be_x64_leaf_pure_def_p(head(xs), r)):
            return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
        elif al_truthy(xa_be_x64_leaf_reads_reg_p(head(xs), r)):
            return None
        else:
            return xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), rest), r, tails, seen)

# Prove GPR `r` (specifically `r11` after a dropped entry stack guard) is never read before being defined on any path.
def xa_be_x64_leaf_r11_dead_p(xs, r, tails, seen):
    return xa_be_x64_leaf_r11_dead_wl([xs], r, tails, seen)

# Compile an unboxed, untagged, or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
# When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `test r, 7`).
def xa_be_x64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, ret_ty, win64_p, td, untag_p):
    ra_tgt = (xa_be_x64_leaf_ra_tgt_win64() if al_truthy(win64_p) else xa_be_x64_leaf_ra_tgt_sysv())
    fm = map_put({}, xa_air_fn_name(lfn), [flbl, ""])
    cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
        lfn,
        fm,
        {},
        xa_cmod_new(),
        None,
        True,
        ra_tgt,
        {},
        td,
        None,
        None
    )
    if al_truthy(xa_air_err_p(cr)):
        return None
    else:
        pl = tail(cr)
        ir = nth(0, pl)
        cm_out = nth(1, pl)
        if (not (xa_cmod_xcmdata(cm_out) is None)):
            return None
        else:
            return xa_be_x64_leaf_clone_ir_opts(
                ir,
                flbl,
                (".Lleaf_" + c_sym),
                (".Llf_" + (c_sym + "_")),
                (
                    None
                    if al_truthy(untag_p)
                    else xa_be_x64_leaf_fix_regs_td(params, ([1, 2, 8, 9] if al_truthy(win64_p) else [7, 6, 2, 1, 8, 9]), 0, None)
                ),
                ret_ty,
                win64_p
            )

# Compile an unboxed or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
def xa_be_x64_leaf_compile_clone(lfn, flbl, c_sym, params, ret_ty, win64_p, td):
    return xa_be_x64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, ret_ty, win64_p, td, None)

# AAPCS64 volatile-only RA target for compiling register-only `f64` leaf clones (zero x18..x30 or d8..d15).
def xa_be_a64_leaf_ra_tgt():
    return xa_air_ra_mk_target(
        "aarch64",
        None,
        None,
        [
            "x0",
            "x1",
            "x2",
            "x3",
            "x4",
            "x5",
            "x6",
            "x7",
            "x8",
            "x9",
            "x10",
            "x11",
            "x12",
            "x13",
            "x14",
            "x15"
        ],
        [
            "d0",
            "d1",
            "d2",
            "d3",
            "d4",
            "d5",
            "d6",
            "d7",
            "d16",
            "d17",
            "d18",
            "d19",
            "d20",
            "d21",
            "d22",
            "d23",
            "d24",
            "d25",
            "d26",
            "d27",
            "d28",
            "d29"
        ],
        None,
        [
            "x18",
            "x19",
            "x20",
            "x21",
            "x22",
            "x23",
            "x24",
            "x25",
            "x26",
            "x27",
            "x28",
            "x29",
            "x30",
            "sp",
            "d8",
            "d9",
            "d10",
            "d11",
            "d12",
            "d13",
            "d14",
            "d15"
        ],
        ["x16", "x17"],
        16,
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
    )

# Compile an unboxed or untagged AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
# When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `tst xN, #7`).
def xa_be_a64_leaf_compile_clone_opts(lfn, flbl, c_sym, ps, rt, untag_p):
    fm = map_put({}, xa_air_fn_name(lfn), [flbl, ""])
    cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        lfn,
        fm,
        {},
        xa_cmod_new(),
        None,
        True,
        xa_be_a64_leaf_ra_tgt(),
        {},
        None
    )
    if al_truthy(xa_air_err_p(cr)):
        return None
    else:
        pl = tail(cr)
        ir = nth(0, pl)
        cm_out = nth(1, pl)
        rc = xa_be_leaf_count_regs(ps, 0, 0)
        if (not (xa_cmod_xcmdata(cm_out) is None)):
            return None
        else:
            return xa_be_a64_leaf_clone_fp(
                ir,
                flbl,
                c_sym,
                (None if al_truthy(untag_p) else xa_be_a64_leaf_fix_regs(ps, 0, None)),
                head(rc),
                tail(rc),
                rt
            )

# Compile an unboxed AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
def xa_be_a64_leaf_compile_clone(lfn, flbl, c_sym, ps, rt):
    return xa_be_a64_leaf_compile_clone_opts(lfn, flbl, c_sym, ps, rt, None)

# Compile a unified AArch64 AIR-L clone with `ret-conv = nil` and tag-derived tagged-argument registers.
def xa_be_a64_leaf_compile_clone_tags(lfn, flbl, c_sym, ps, tags):
    fm = map_put({}, xa_air_fn_name(lfn), [flbl, ""])
    cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        lfn,
        fm,
        {},
        xa_cmod_new(),
        None,
        True,
        xa_be_a64_leaf_ra_tgt(),
        {},
        None
    )
    rc = xa_be_leaf_count_regs(ps, 0, 0)
    if (al_truthy(xa_air_err_p(cr)) or (not (xa_cmod_xcmdata(nth(1, tail(cr))) is None))):
        return None
    else:
        return xa_be_a64_leaf_clone_fp(
            nth(0, tail(cr)),
            flbl,
            c_sym,
            xa_be_a64_leaf_fix_regs(xa_be_leaf_entry_params(ps, tags), 0, None),
            head(rc),
            tail(rc),
            xa_be_leaf_clone_ret_ty(lfn)
        )

# True when every FFI parameter in `params` is a 61-bit range-checked `i64`/`int`.
# local
def xa_be_leaf_ut_params_i64_p(params):
    if (params is None):
        return True
    elif al_truthy((lambda fty: (al_equal(fty, "i64") or al_equal(fty, "int")))(xa_be_x64_param_fty(head(params)))):
        return xa_be_leaf_ut_params_i64_p(tail(params))
    else:
        return None

# Divide tagged multiple-of-8 integer constant `k` by 8 if `k` is a multiple of 8 and `k/8` fits in signed 60 bits.
# local
def xa_be_leaf_ut_div8(k):
    if (numberp(k) and (not f64p(k)) and al_num_eq((k % 8), 0)):
        q = al_div(k, 8)
        if ((q >= -1152921504606846976) and (q <= 1152921504606846975)):
            return q
        else:
            return None
    else:
        return None

# Peel linear single-pred entry fixnum guards from `bid`; returns `(list body-bid rev-alias-pairs)`.
def xa_be_leaf_ut_peel(bid, blks, blkidx, ic, seen, left, aliases):
    if ((left <= 0) or (bid in seen)):
        return [bid, aliases]
    else:
        g = xa_air_opt_l_sl_fix_guard(al_vec_ref(blks, bid), blks, blkidx)
        if (g is None):
            return [bid, aliases]
        else:
            nid = nth(1, g)
            bi = nth(2, g)
            if (al_num_eq(nid, 0) or (not al_num_eq(ic.get(nid), 1))):
                return [bid, aliases]
            else:
                dn = xa_air_v_dst_name(head(xa_air_inst_dsts(bi)))
                return xa_be_leaf_ut_peel(nid, blks, blkidx, ic, map_put(seen, bid, True), al_wrap((left - 1)), cons(cons(dn, nth(0, g)), aliases))

# Collect target block IDs from terminator `tm` onto `wl`.
# local
def xa_be_leaf_ut_term_succs(tm, blkidx, wl):
    if (tm is None):
        return wl
    else:
        return xa_be_leaf_ut_ops_succs(xa_air_term_args(tm), blkidx, wl)

# local
def xa_be_leaf_ut_ops_succs(ops, blkidx, wl):
    if (ops is None):
        return wl
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("blk-ref")):
            id = blkidx.get(nth(1, o))
            return xa_be_leaf_ut_ops_succs(tail(ops), blkidx, (wl if (id is None) else cons(id, wl)))
        elif (al_eq(tg, sym("sw-arm")) and pairp(nth(2, o)) and al_eq(head(nth(2, o)), sym("blk-ref"))):
            id = blkidx.get(nth(1, nth(2, o)))
            return xa_be_leaf_ut_ops_succs(tail(ops), blkidx, (wl if (id is None) else cons(id, wl)))
        else:
            return xa_be_leaf_ut_ops_succs(tail(ops), blkidx, wl)

# BFS/DFS reachability from `body-bid`, returning `(cons reach-map order-fwd)`.
def xa_be_leaf_ut_reach(wl, blks, blkidx, seen, ord):
    if (wl is None):
        return cons(seen, reverse(ord))
    else:
        b = head(wl)
        rest = tail(wl)
        if (b in seen):
            return xa_be_leaf_ut_reach(rest, blks, blkidx, seen, ord)
        else:
            tm = xa_air_blk_term(al_vec_ref(blks, b))
            return xa_be_leaf_ut_reach(xa_be_leaf_ut_term_succs(tm, blkidx, rest), blks, blkidx, map_put(seen, b, True), cons(b, ord))

# True when no terminator operand in `ops` targets block name `bnm`.
# local
def xa_be_leaf_ut_ops_no_tgt_p(ops, bnm):
    if (ops is None):
        return True
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if (al_eq(tg, sym("blk-ref")) and al_equal(nth(1, o), bnm)):
            return None
        elif (al_eq(tg, sym("sw-arm")) and
            pairp(nth(2, o)) and
            al_eq(head(nth(2, o)), sym("blk-ref")) and
            al_equal(nth(1, nth(2, o)), bnm)):
            return None
        else:
            return xa_be_leaf_ut_ops_no_tgt_p(tail(ops), bnm)

# Verify reachable blocks have no non-entry block params, no `trap`/`switch` terminators, and no back-edges to `body-bid`.
def xa_be_leaf_ut_cfg_ok_p(ord, body_bid, blks):
    if (ord is None):
        return True
    else:
        b = head(ord)
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        body_nm = xa_air_blk_name(al_vec_ref(blks, body_bid))
        if (((not al_num_eq(b, 0)) and (not (xa_air_blk_params(blk) is None))) or
            al_equal(top, "trap") or
            al_equal(top, "switch") or
            ((not (tm is None)) and
                (not al_truthy(xa_be_leaf_ut_ops_no_tgt_p(xa_air_term_args(tm), body_nm))))):
            return None
        else:
            return xa_be_leaf_ut_cfg_ok_p(tail(ord), body_bid, blks)

# Build per-var total use count map `uc` and single-dst def map `fdef` across reachable blocks `ord`.
# local
def xa_be_leaf_ut_add_uc(ops, uc):
    if (ops is None):
        return uc
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("var")):
            vn = xa_air_v_op_arg1(o)
            c = uc.get(vn)
            return xa_be_leaf_ut_add_uc(tail(ops), map_put(uc, vn, (1 if (c is None) else al_wrap((c + 1)))))
        elif al_eq(tg, sym("blk-ref")):
            return xa_be_leaf_ut_add_uc(xa_append_fast(nth(2, o), tail(ops)), uc)
        else:
            return xa_be_leaf_ut_add_uc(tail(ops), uc)

# local
def xa_be_leaf_ut_scan_insts(insts, i, n, fdef, uc):
    if (i >= n):
        return cons(fdef, uc)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        f1 = (
            map_put(fdef, xa_air_v_dst_name(head(ds)), ins)
            if (pairp(ds) and (tail(ds) is None))
            else fdef
        )
        return xa_be_leaf_ut_scan_insts(insts, al_wrap((i + 1)), n, f1, xa_be_leaf_ut_add_uc(xa_air_inst_args(ins), uc))

# local
def xa_be_leaf_ut_scan_ord(ord, blks, fdef, uc):
    if (ord is None):
        return cons(fdef, uc)
    else:
        blk = al_vec_ref(blks, head(ord))
        insts = xa_air_blk_insts(blk)
        r = xa_be_leaf_ut_scan_insts(insts, 0, al_len(insts), fdef, uc)
        tm = xa_air_blk_term(blk)
        uc1 = (tail(r) if (tm is None) else xa_be_leaf_ut_add_uc(xa_air_term_args(tm), tail(r)))
        return xa_be_leaf_ut_scan_ord(tail(ord), blks, head(r), uc1)

# Resolve SSA alias through `l.val.bits`, `l.fix.word`, `h.refine`, `l.copy`, and peeled entry aliases.
# local
def xa_be_leaf_ut_root(vn, fdef, p_al, left):
    if (left <= 0):
        return vn
    else:
        pa = p_al.get(vn)
        if (not (pa is None)):
            return pa
        else:
            di = fdef.get(vn)
            if (di is None):
                return vn
            else:
                op = str(xa_air_inst_op(di))
                as_ = xa_air_inst_args(di)
                if ((al_equal(op, "l.val.bits") or
                        al_equal(op, "l.fix.word") or
                        al_equal(op, "h.refine") or
                        al_equal(op, "l.copy")) and
                    pairp(as_) and
                    al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
                    return xa_be_leaf_ut_root(xa_air_v_op_arg1(head(as_)), fdef, p_al, al_wrap((left - 1)))
                else:
                    return vn

# Extract upper/lower bound on unscaled `x` when condition `cn` has truth value `want-t`:
# returns `(list root-x kind bound-val)` where `kind` is `'lo` (`x >= bound`) or `'hi` (`x <= bound`), or nil.
# local
def xa_be_leaf_ut_cmp_bound(cn, want_t, fdef, p_al):
    ci = fdef.get(cn)
    if (ci is None):
        return None
    else:
        op = str(xa_air_inst_op(ci))
        as_ = xa_air_inst_args(ci)
        if (not (al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")))):
            return None
        else:
            q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(nth(1, as_)))
            rx = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(0, as_)), fdef, p_al, 12)
            if ((q is None) or (q < -1000000000) or (q > 1000000000)):
                return None
            elif ((al_truthy(want_t) and al_equal(op, "l.lt")) or
                ((not al_truthy(want_t)) and al_equal(op, "l.ge"))):
                return [rx, sym("hi"), (q - 1)]
            elif ((al_truthy(want_t) and al_equal(op, "l.le")) or
                ((not al_truthy(want_t)) and al_equal(op, "l.gt"))):
                return [rx, sym("hi"), q]
            elif ((al_truthy(want_t) and al_equal(op, "l.gt")) or
                ((not al_truthy(want_t)) and al_equal(op, "l.le"))):
                return [rx, sym("lo"), (q + 1)]
            elif ((al_truthy(want_t) and al_equal(op, "l.ge")) or
                ((not al_truthy(want_t)) and al_equal(op, "l.lt"))):
                return [rx, sym("lo"), q]
            else:
                return None

# Evaluate interval `[lo, hi]` for single-block pure linear DAG rooted at `root-v` with `rx in [xlo, xhi]`.
# Verifies every node has zero uses outside the DAG + `root-v` and stays in `[-10^15, 10^15]`. Returns node-map or nil.
# local
def xa_be_leaf_ut_dag_collect(wl, rx, bdef, fdef, p_al, seen, ord):
    if (wl is None):
        return cons(seen, ord)
    else:
        v = head(wl)
        rest = tail(wl)
        if (al_equal(xa_be_leaf_ut_root(v, fdef, p_al, 12), rx) or (v in seen)):
            return xa_be_leaf_ut_dag_collect(rest, rx, bdef, fdef, p_al, seen, ord)
        else:
            di = bdef.get(v)
            if (di is None):
                return None
            else:
                op = str(xa_air_inst_op(di))
                as_ = xa_air_inst_args(di)
                if ((al_equal(op, "l.val.bits") or
                        al_equal(op, "l.fix.word") or
                        al_equal(op, "h.refine") or
                        al_equal(op, "l.copy")) and
                    pairp(as_) and
                    al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
                    return xa_be_leaf_ut_dag_collect(cons(xa_air_v_op_arg1(head(as_)), rest), rx, bdef, fdef, p_al, map_put(seen, v, True), cons(v, ord))
                elif ((al_equal(op, "l.add") or al_equal(op, "l.sub") or al_equal(op, "l.mul")) and
                    al_num_eq(xa_list_len(as_), 2)):
                    w1 = (
                        cons(xa_air_v_op_arg1(nth(0, as_)), rest)
                        if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))
                        else rest
                    )
                    w2 = (
                        cons(xa_air_v_op_arg1(nth(1, as_)), w1)
                        if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                        else w1
                    )
                    return xa_be_leaf_ut_dag_collect(w2, rx, bdef, fdef, p_al, map_put(seen, v, True), cons(v, ord))
                elif ((al_equal(op, "l.shl") or al_equal(op, "l.sar") or al_equal(op, "l.and")) and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
                    return xa_be_leaf_ut_dag_collect(cons(xa_air_v_op_arg1(nth(0, as_)), rest), rx, bdef, fdef, p_al, map_put(seen, v, True), cons(v, ord))
                else:
                    return None

# Count internal uses of nodes in `seen` across `ord` (plus 1 for `root-v`) and verify exact match with global `uc`.
# local
def xa_be_leaf_ut_dag_iuc(ord, bdef, seen, iuc):
    if (ord is None):
        return iuc
    else:
        di = bdef.get(head(ord))
        return xa_be_leaf_ut_dag_iuc(tail(ord), bdef, seen, xa_be_leaf_ut_add_uc(xa_air_inst_args(di), iuc))

# local
def xa_be_leaf_ut_dag_closed_p(ord, uc, iuc):
    if (ord is None):
        return True
    else:
        v = head(ord)
        if al_equal(uc.get(v), iuc.get(v)):
            return xa_be_leaf_ut_dag_closed_p(tail(ord), uc, iuc)
        else:
            return None

# Evaluate exact intervals `[lo, hi]` across `insts[i..n-1]` for DAG nodes in `seen` (order matches SSA def order!).
# local
def xa_be_leaf_ut_iv_op(o, rx, xlo, xhi, ivm, fdef, p_al):
    tg = xa_air_v_op_tag(o)
    if al_eq(tg, sym("imm-i")):
        q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o))
        if (q is None):
            return None
        else:
            return cons(q, q)
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(o)
        if al_equal(xa_be_leaf_ut_root(vn, fdef, p_al, 12), rx):
            return cons(xlo, xhi)
        else:
            return ivm.get(vn)
    else:
        return None

# Absolute value of integer `x` for Stage-0 interval product bounds.
# local
def xa_be_leaf_ut_abs(x):
    if (x < 0):
        return (0 - x)
    else:
        return x

# True when operand `o` is a raw `l.sar` result (not a scaled multiple-of-8 tagged word).
# local
def xa_be_leaf_ut_is_sar_op_p(o, fdef):
    return (
        (
            lambda di:
                (al_bool((not (di is None))) and al_equal(str(xa_air_inst_op(di)), "l.sar"))
        )(fdef.get(xa_air_v_op_arg1(o)))
        if al_eq(xa_air_v_op_tag(o), sym("var"))
        else None
    )

# Return the unscaled source operand of `(l.sar src (i 3))` when `o` is that `var`, else nil.
# local
def xa_be_leaf_ut_sar3_src(o, fdef):
    if (not al_eq(xa_air_v_op_tag(o), sym("var"))):
        return None
    else:
        di = fdef.get(xa_air_v_op_arg1(o))
        if ((not (di is None)) and
            al_equal(str(xa_air_inst_op(di)), "l.sar") and
            al_num_eq(xa_list_len(xa_air_inst_args(di)), 2) and
            al_equal(nth(1, xa_air_inst_args(di)), [sym("imm-i"), 3])):
            return nth(0, xa_air_inst_args(di))
        else:
            return None

# Evaluate exact unscaled product interval `[lo, hi]` for tagged `(l.mul (l.sar s0 3) s1)` or commuted form, or nil.
# local
def xa_be_leaf_ut_mul_iv(a0, a1, rx, xlo, xhi, ivm, fdef, p_al):
    u0 = xa_be_leaf_ut_sar3_src(a0, fdef)
    u1 = (xa_be_leaf_ut_sar3_src(a1, fdef) if (u0 is None) else None)
    p0 = (cons(u0, a1) if ((not (u0 is None)) and (not al_truthy(xa_be_leaf_ut_is_sar_op_p(a1, fdef)))) else (cons(u1, a0) if ((not (u1 is None)) and (not al_truthy(xa_be_leaf_ut_is_sar_op_p(a0, fdef)))) else None))
    if (p0 is None):
        return None
    else:
        iv1 = xa_be_leaf_ut_iv_op(head(p0), rx, xlo, xhi, ivm, fdef, p_al)
        iv2 = xa_be_leaf_ut_iv_op(tail(p0), rx, xlo, xhi, ivm, fdef, p_al)
        if ((iv1 is None) or (iv2 is None)):
            return None
        else:
            a = head(iv1)
            b = tail(iv1)
            c = head(iv2)
            d = tail(iv2)
            m1 = (lambda aa, ab: (aa if (aa > ab) else ab))(xa_be_leaf_ut_abs(a), xa_be_leaf_ut_abs(b))
            m2 = (lambda ac, ad: (ac if (ac > ad) else ad))(xa_be_leaf_ut_abs(c), xa_be_leaf_ut_abs(d))
            if (not ((m1 <= 1000000000) and
                (m2 <= 1000000000) and
                (al_num_eq(m1, 0) or (m2 <= al_div(1000000000000000, m1))))):
                return None
            else:
                p1 = (a * c)
                p2 = (a * d)
                p3 = (b * c)
                p4 = (b * d)
                mn1 = (p1 if (p1 < p2) else p2)
                mn2 = (p3 if (p3 < p4) else p4)
                mx1 = (p1 if (p1 > p2) else p2)
                mx2 = (p3 if (p3 > p4) else p4)
                return cons((mn1 if (mn1 < mn2) else mn2), (mx1 if (mx1 > mx2) else mx2))

# local
def xa_be_leaf_ut_iv_ok(lo, hi):
    return (al_bool((lo >= -1000000000000000)) and al_bool((hi <= 1000000000000000)))

# local
def xa_be_leaf_ut_dag_eval(insts, i, n, seen, rx, xlo, xhi, fdef, p_al, ivm):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((dn is None) or (not (dn in seen))):
            return xa_be_leaf_ut_dag_eval(insts, al_wrap((i + 1)), n, seen, rx, xlo, xhi, fdef, p_al, ivm)
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            iv = (xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al) if (al_equal(op, "l.val.bits") or
                al_equal(op, "l.fix.word") or
                al_equal(op, "h.refine") or
                al_equal(op, "l.copy")) else ((
                lambda a, b:
                    (None if ((a is None) or (b is None)) else cons((head(a) + head(b)), (tail(a) + tail(b))))
            )(xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al), xa_be_leaf_ut_iv_op(nth(1, as_), rx, xlo, xhi, ivm, fdef, p_al)) if al_equal(op, "l.add") else ((
                lambda a, b:
                    (None if ((a is None) or (b is None)) else cons((head(a) - tail(b)), (tail(a) - head(b))))
            )(xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al), xa_be_leaf_ut_iv_op(nth(1, as_), rx, xlo, xhi, ivm, fdef, p_al)) if al_equal(op, "l.sub") else (xa_be_leaf_ut_mul_iv(nth(0, as_), nth(1, as_), rx, xlo, xhi, ivm, fdef, p_al) if al_equal(op, "l.mul") else ((
                lambda a, sh:
                    (
                        None
                        if ((a is None) or (sh < 1) or (sh > 16))
                        else (
                            lambda lim:
                                (
                                    cons(al_wrap((head(a) << (sh & 63))), al_wrap((tail(a) << (sh & 63))))
                                    if ((head(a) >= (0 - lim)) and (tail(a) <= lim))
                                    else None
                                )
                        )((1000000000000000 >> (sh & 63)))
                    )
            )(xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al), xa_air_v_op_arg1(nth(1, as_))) if al_equal(op, "l.shl") else ((
                lambda a, sh:
                    (
                        None
                        if ((a is None) or (sh < 1) or (sh > 16))
                        else (lambda d: cons((al_div(head(a), d) - 1), (al_div(tail(a), d) + 1)))(al_wrap((1 << (sh & 63))))
                    )
            )(xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al), xa_air_v_op_arg1(nth(1, as_))) if al_equal(op, "l.sar") else ((
                lambda sv:
                    (
                        lambda si:
                            (ivm.get(sv) if ((not (si is None)) and al_equal(str(xa_air_inst_op(si)), "l.sar")) else None)
                    )(fdef.get(sv))
            )(xa_air_v_op_arg1(nth(0, as_))) if (al_equal(op, "l.and") and al_equal(nth(1, as_), [sym("imm-i"), -8])) else None)))))))
            if ((not (iv is None)) and al_truthy(xa_be_leaf_ut_iv_ok(head(iv), tail(iv)))):
                return xa_be_leaf_ut_dag_eval(insts, al_wrap((i + 1)), n, seen, rx, xlo, xhi, fdef, p_al, map_put(ivm, dn, iv))
            else:
                return None

# local
def xa_be_leaf_ut_mark_set(ks, m):
    if (ks is None):
        return m
    else:
        return xa_be_leaf_ut_mark_set(tail(ks), map_put(m, head(ks), True))

# Rule 6a: scan `l.select` pairs in block `insts[i..n-1]` for window-clamped linear DAGs.
# local
def xa_be_leaf_ut_try_clamp_arm(c2, wt2, s1_var, insts, n, bdef, fdef, p_al, uc, aok):
    s1 = bdef.get(s1_var)
    s1_op = ("" if (s1 is None) else str(xa_air_inst_op(s1)))
    s1_as = (None if (s1 is None) else xa_air_inst_args(s1))
    if (not (al_equal(s1_op, "l.select") and
        al_num_eq(xa_list_len(s1_as), 3) and
        al_equal(uc.get(s1_var), 1) and
        al_eq(xa_air_v_op_tag(nth(0, s1_as)), sym("var")))):
        return aok
    else:
        b2 = xa_be_leaf_ut_cmp_bound(c2, wt2, fdef, p_al)
        if (b2 is None):
            return aok
        else:
            c1 = xa_air_v_op_arg1(nth(0, s1_as))
            aok1 = xa_be_leaf_ut_try_clamp_ev(b2, c1, None, nth(2, s1_as), insts, n, bdef, fdef, p_al, uc, aok)
            return xa_be_leaf_ut_try_clamp_ev(b2, c1, True, nth(1, s1_as), insts, n, bdef, fdef, p_al, uc, aok1)

# local
def xa_be_leaf_ut_try_clamp_ev(b2, c1, wt1, ev_op, insts, n, bdef, fdef, p_al, uc, aok):
    if (not al_eq(xa_air_v_op_tag(ev_op), sym("var"))):
        return aok
    else:
        b1 = xa_be_leaf_ut_cmp_bound(c1, wt1, fdef, p_al)
        if ((b1 is None) or (not al_equal(nth(0, b1), nth(0, b2))) or al_eq(nth(1, b1), nth(1, b2))):
            return aok
        else:
            rx = nth(0, b1)
            lo = (nth(2, b1) if al_eq(nth(1, b1), sym("lo")) else nth(2, b2))
            hi = (nth(2, b1) if al_eq(nth(1, b1), sym("hi")) else nth(2, b2))
            ev = xa_air_v_op_arg1(ev_op)
            if (lo > hi):
                return aok
            else:
                dc = xa_be_leaf_ut_dag_collect([ev], rx, bdef, fdef, p_al, {}, None)
                if ((dc is None) or al_num_eq(al_len(head(dc)), 0)):
                    return aok
                else:
                    seen = head(dc)
                    ord = tail(dc)
                    iuc = xa_be_leaf_ut_dag_iuc(ord, bdef, seen, map_put({}, ev, 1))
                    if (al_truthy(xa_be_leaf_ut_dag_closed_p(ord, uc, iuc)) and
                        al_truthy(xa_be_leaf_ut_dag_eval(insts, 0, n, seen, rx, lo, hi, fdef, p_al, {}))):
                        return xa_be_leaf_ut_mark_set(ord, aok)
                    else:
                        return aok

# Try pairing a single `l.select` arm (`c1`, `wt1`, `ev-op`) with every dominating `br` bound in `dbs`.
# local
def xa_be_leaf_ut_try_dom_clamps(dbs, c1, wt1, ev_op, insts, n, bdef, fdef, p_al, uc, aok):
    if (dbs is None):
        return aok
    else:
        return xa_be_leaf_ut_try_dom_clamps(tail(dbs), c1, wt1, ev_op, insts, n, bdef, fdef, p_al, uc, xa_be_leaf_ut_try_clamp_ev(head(dbs), c1, wt1, ev_op, insts, n, bdef, fdef, p_al, uc, aok))

# local
def xa_be_leaf_ut_scan_clamps(insts, i, n, bdef, fdef, p_al, uc, dbs, aok):
    if (i >= n):
        return aok
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
            c2 = xa_air_v_op_arg1(nth(0, as_))
            a1 = (
                xa_be_leaf_ut_try_clamp_arm(c2, None, xa_air_v_op_arg1(nth(2, as_)), insts, n, bdef, fdef, p_al, uc, aok)
                if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var"))
                else aok
            )
            a2 = (
                xa_be_leaf_ut_try_clamp_arm(c2, True, xa_air_v_op_arg1(nth(1, as_)), insts, n, bdef, fdef, p_al, uc, a1)
                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                else a1
            )
            a3 = (
                a2
                if (dbs is None)
                else xa_be_leaf_ut_try_dom_clamps(dbs, c2, None, nth(2, as_), insts, n, bdef, fdef, p_al, uc, a2)
            )
            a4 = (
                a3
                if (dbs is None)
                else xa_be_leaf_ut_try_dom_clamps(dbs, c2, True, nth(1, as_), insts, n, bdef, fdef, p_al, uc, a3)
            )
            return xa_be_leaf_ut_scan_clamps(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, dbs, a4)
        else:
            return xa_be_leaf_ut_scan_clamps(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, dbs, aok)

# Rule 6b: collect `b1` conditions AND-ed exclusively into conjunction root `root-v` (requiring `uc == 1` on every
# interior `l.and`, `l.zext`, and `b1` comparison below `root-v` so no branch/select can observe them outside the guards).
# local
def xa_be_leaf_ut_and_cs(wl, root_v, bdef, uc, cs):
    if (wl is None):
        return cs
    else:
        v = head(wl)
        rest = tail(wl)
        di = bdef.get(v)
        ok_u = (al_equal(v, root_v) or al_equal(uc.get(v), 1))
        if ((di is None) or (not al_truthy(ok_u))):
            return xa_be_leaf_ut_and_cs(rest, root_v, bdef, uc, cs)
        else:
            op = str(xa_air_inst_op(di))
            as_ = xa_air_inst_args(di)
            if (al_equal(op, "l.and") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                return xa_be_leaf_ut_and_cs(cons(xa_air_v_op_arg1(nth(0, as_)), cons(xa_air_v_op_arg1(nth(1, as_)), rest)), root_v, bdef, uc, cs)
            elif (al_equal(op, "l.zext") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                cn = xa_air_v_op_arg1(nth(1, as_))
                return xa_be_leaf_ut_and_cs(rest, root_v, bdef, uc, (map_put(cs, cn, True) if al_equal(uc.get(cn), 1) else cs))
            else:
                return xa_be_leaf_ut_and_cs(rest, root_v, bdef, uc, cs)

# Collect root vars in an `l.or` tree `wl` known `>= 0` (when `(l.ge root 0)` holds).
# local
def xa_be_leaf_ut_or_roots(wl, bdef, fdef, p_al, acc):
    if (wl is None):
        return acc
    else:
        v = head(wl)
        rest = tail(wl)
        di = bdef.get(v)
        if ((not (di is None)) and
            al_equal(str(xa_air_inst_op(di)), "l.or") and
            al_num_eq(xa_list_len(xa_air_inst_args(di)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(di))), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(di))), sym("var"))):
            return xa_be_leaf_ut_or_roots(cons(
                xa_air_v_op_arg1(nth(0, xa_air_inst_args(di))),
                cons(xa_air_v_op_arg1(nth(1, xa_air_inst_args(di))), rest)
            ), bdef, fdef, p_al, acc)
        else:
            return xa_be_leaf_ut_or_roots(rest, bdef, fdef, p_al, map_put(acc, xa_be_leaf_ut_root(v, fdef, p_al, 12), True))

# Build non-negative root-var set and `b <= a` pair-key set `"b|a"` from AND-ed conditions `cs`.
# local
def xa_be_leaf_ut_cs_facts(ks, bdef, fdef, p_al, nn, le_m):
    if (ks is None):
        return cons(nn, le_m)
    else:
        ci = bdef.get(head(ks))
        if (ci is None):
            return xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, nn, le_m)
        else:
            op = str(xa_air_inst_op(ci))
            as_ = xa_air_inst_args(ci)
            if (al_equal(op, "l.ge") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(nth(1, as_), [sym("imm-i"), 0])):
                return xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, xa_be_leaf_ut_or_roots([xa_air_v_op_arg1(nth(0, as_))], bdef, fdef, p_al, nn), le_m)
            elif (al_equal(op, "l.le") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(0, as_)), fdef, p_al, 12)
                ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(1, as_)), fdef, p_al, 12)
                return xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, nn, map_put(le_m, (rb + ("|" + ra)), True))
            elif (al_equal(op, "l.ge") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(0, as_)), fdef, p_al, 12)
                rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(1, as_)), fdef, p_al, 12)
                return xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, nn, map_put(le_m, (rb + ("|" + ra)), True))
            else:
                return xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, nn, le_m)

# Walk single-use alias chain `l.fix.word`/`l.val.bits` to check if `sub-var` is ONLY used by one cmp in `cs`.
# local
def xa_be_leaf_ut_sub_only_in_cs_p(sub_v, insts, i, n, uc, cs):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (dn is None)) and
            al_equal(uc.get(sub_v), 1) and
            (al_equal(op, "l.fix.word") or
                al_equal(op, "l.val.bits") or
                al_equal(op, "h.refine") or
                al_equal(op, "l.copy")) and
            pairp(as_) and
            al_equal(head(as_), [sym("var"), sub_v])):
            return xa_be_leaf_ut_sub_only_in_cs_p(dn, insts, al_wrap((i + 1)), n, uc, cs)
        elif ((not (dn is None)) and
            al_equal(uc.get(sub_v), 1) and
            (dn in cs) and
            (al_equal(op, "l.le") or
                al_equal(op, "l.lt") or
                al_equal(op, "l.ge") or
                al_equal(op, "l.gt") or
                al_equal(op, "l.eq") or
                al_equal(op, "l.ne")) and
            al_num_eq(xa_list_len(as_), 2) and
            (al_equal(nth(0, as_), [sym("var"), sub_v]) or al_equal(nth(1, as_), [sym("var"), sub_v]))):
            return True
        else:
            return xa_be_leaf_ut_sub_only_in_cs_p(sub_v, insts, al_wrap((i + 1)), n, uc, cs)

# local
def xa_be_leaf_ut_scan_conj_subs(insts, i, n, bdef, fdef, p_al, uc, cs, nn, le_m, aok):
    if (i >= n):
        return aok
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (dn is None)) and
            al_equal(op, "l.sub") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(0, as_)), fdef, p_al, 12)
            rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(1, as_)), fdef, p_al, 12)
            if ((ra in nn) and
                (rb in nn) and
                ((rb + ("|" + ra)) in le_m) and
                al_truthy(xa_be_leaf_ut_sub_only_in_cs_p(dn, insts, al_wrap((i + 1)), n, uc, cs))):
                return xa_be_leaf_ut_scan_conj_subs(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, cs, nn, le_m, map_put(aok, dn, True))
            else:
                return xa_be_leaf_ut_scan_conj_subs(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, cs, nn, le_m, aok)
        else:
            return xa_be_leaf_ut_scan_conj_subs(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, cs, nn, le_m, aok)

# Propagate dominating single-pred `br` comparison bounds along `ord` into `db` (`bid -> list of (rx kind bound)`).
# local
def xa_be_leaf_ut_prop_edge(tid, bnd, cur, ic, db):
    if ((tid is None) or (not al_num_eq(ic.get(tid), 1)) or (tid in db)):
        return db
    else:
        return map_put(db, tid, (cur if (bnd is None) else cons(bnd, cur)))

# local
def xa_be_leaf_ut_dom_bnds(ord, blks, bi, ic, fdef, p_al, db):
    if (ord is None):
        return db
    else:
        b = head(ord)
        blk = al_vec_ref(blks, b)
        cur = db.get(b)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ta = (None if (tm is None) else xa_air_term_args(tm))
        if (al_equal(top, "br") and
            al_num_eq(xa_list_len(ta), 3) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref"))):
            cn = xa_air_v_op_arg1(nth(0, ta))
            bt = xa_be_leaf_ut_cmp_bound(cn, True, fdef, p_al)
            bf = xa_be_leaf_ut_cmp_bound(cn, None, fdef, p_al)
            __th_1 = db
            __th_2 = xa_be_leaf_ut_prop_edge(bi.get(nth(1, nth(1, ta))), bt, cur, ic, __th_1)
            __th_3 = xa_be_leaf_ut_prop_edge(bi.get(nth(1, nth(2, ta))), bf, cur, ic, __th_2)
            return xa_be_leaf_ut_dom_bnds(tail(ord), blks, bi, ic, fdef, p_al, __th_3)
        elif (al_equal(top, "jump") and
            al_num_eq(xa_list_len(ta), 1) and
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("blk-ref"))):
            return xa_be_leaf_ut_dom_bnds(tail(ord), blks, bi, ic, fdef, p_al, xa_be_leaf_ut_prop_edge(bi.get(nth(1, nth(0, ta))), None, cur, ic, db))
        else:
            return xa_be_leaf_ut_dom_bnds(tail(ord), blks, bi, ic, fdef, p_al, db)

# Collect Rule 6a + Rule 6b arith-ok vars across block `insts`.
# local
def xa_be_leaf_ut_blk_aok(insts, n, fdef, p_al, uc, dbs, aok):
    bdef = head(xa_be_leaf_ut_scan_insts(insts, 0, n, {}, {}))
    aok1 = xa_be_leaf_ut_scan_clamps(insts, 0, n, bdef, fdef, p_al, uc, dbs, aok)
    return xa_be_leaf_ut_scan_conj_roots(insts, 0, n, bdef, fdef, p_al, uc, aok1)

# local
def xa_be_leaf_ut_scan_conj_roots(insts, i, n, bdef, fdef, p_al, uc, aok):
    if (i >= n):
        return aok
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (dn is None)) and al_equal(op, "l.and") and al_num_eq(xa_list_len(as_), 2)):
            cs = xa_be_leaf_ut_and_cs([dn], dn, bdef, uc, {})
            facts = (xa_be_leaf_ut_cs_facts(map_keys(cs), bdef, fdef, p_al, {}, {}) if (al_len(cs) >= 3) else None)
            aok1 = (
                aok
                if (facts is None)
                else xa_be_leaf_ut_scan_conj_subs(insts, 0, n, bdef, fdef, p_al, uc, cs, head(facts), tail(facts), aok)
            )
            return xa_be_leaf_ut_scan_conj_roots(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, aok1)
        else:
            return xa_be_leaf_ut_scan_conj_roots(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, aok)

# local
def xa_be_leaf_ut_ord_aok(ord, blks, fdef, p_al, uc, db, aok):
    if (ord is None):
        return aok
    else:
        b = head(ord)
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_be_leaf_ut_ord_aok(tail(ord), blks, fdef, p_al, uc, db, xa_be_leaf_ut_blk_aok(insts, al_len(insts), fdef, p_al, uc, db.get(b), aok))

# Rewrite a scaled operand (`var` in `sc-m` as `'scaled`, or multiple-of-8 `imm-i`); returns new operand or nil.
# local
def xa_be_leaf_ut_sc_op(o, sc_m):
    tg = xa_air_v_op_tag(o)
    if (al_eq(tg, sym("var")) and al_eq(sc_m.get(xa_air_v_op_arg1(o)), sym("scaled"))):
        return o
    elif al_eq(tg, sym("imm-i")):
        q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o))
        if (q is None):
            return None
        else:
            return [sym("imm-i"), q]
    else:
        return None

# local
def xa_be_leaf_ut_raw_op_p(o, sc_m):
    tg = xa_air_v_op_tag(o)
    return (
        al_eq(tg, sym("imm-i")) or
        (al_eq(tg, sym("var")) and al_eq(sc_m.get(xa_air_v_op_arg1(o)), sym("raw")))
    )

# Safe non-negative upper bound of a scaled operand from `ub-m`, or nil.
# local
def xa_be_leaf_ut_op_ub(o, ub_m):
    tg = xa_air_v_op_tag(o)
    if al_eq(tg, sym("imm-i")):
        q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o))
        if ((not (q is None)) and (q >= 0) and (q <= 1000000000000000)):
            return q
        else:
            return None
    elif al_eq(tg, sym("var")):
        return ub_m.get(xa_air_v_op_arg1(o))
    else:
        return None

# local
def xa_be_leaf_ut_ub_cap(v):
    if ((not (v is None)) and (v >= 0) and (v <= 1000000000000000)):
        return v
    else:
        return None

# Rewrite one instruction for untagged `i64` execution; returns `(list new-inst sc-m b01-m sar-m ub-m)` or nil.
# local
def xa_be_leaf_ut_rw_inst(ins, sc_m, b01_m, sar_m, ub_m, aok):
    ds = xa_air_inst_dsts(ins)
    if (not (pairp(ds) and (tail(ds) is None))):
        return None
    else:
        d0 = head(ds)
        dn = xa_air_v_dst_name(d0)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        src = xa_air_inst_src(ins)
        d_i64 = [[dn, "i64"]]
        if (al_equal(op, "l.val.bits") or
            al_equal(op, "l.fix.word") or
            al_equal(op, "h.refine") or
            al_equal(op, "l.copy")):
            if (pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
                sv = xa_air_v_op_arg1(head(as_))
                sk = sc_m.get(sv)
                su = ub_m.get(sv)
                if (al_eq(sk, sym("scaled")) or al_eq(sk, sym("raw"))):
                    return [
                        xa_air_mk_inst(d_i64, "l.or", [head(as_), [sym("imm-i"), 0]], None, src, None),
                        map_put(sc_m, dn, sk),
                        b01_m,
                        sar_m,
                        (ub_m if (su is None) else map_put(ub_m, dn, su))
                    ]
                else:
                    return None
            else:
                return None
        elif al_equal(op, "h.const"):
            if (pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
                al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(head(as_))))):
                cv = xa_air_v_op_arg1(head(as_))
                ub1 = (map_put(ub_m, dn, cv) if ((cv >= 0) and (cv <= 1000000000000000)) else ub_m)
                return [
                    xa_air_mk_inst(d_i64, "l.or", [head(as_), [sym("imm-i"), 0]], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    ub1
                ]
            else:
                return None
        elif (al_equal(op, "l.zext") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(sc_m.get(xa_air_v_op_arg1(nth(1, as_))), sym("b1"))):
            return [ins, map_put(sc_m, dn, sym("raw")), map_put(b01_m, dn, True), sar_m, ub_m]
        elif (al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(nth(1, as_), [sym("imm-i"), 3]) and
            (xa_air_v_op_arg1(nth(0, as_)) in b01_m)):
            return [
                xa_air_mk_inst(d_i64, "l.or", [nth(0, as_), [sym("imm-i"), 0]], None, src, None),
                map_put(sc_m, dn, sym("scaled")),
                b01_m,
                sar_m,
                map_put(ub_m, dn, 1)
            ]
        elif (al_equal(op, "l.and") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            (not (sar_m.get(xa_air_v_op_arg1(nth(0, as_))) is None)) and
            (not (xa_be_leaf_ut_div8(xa_air_v_op_arg1(nth(1, as_))) is None))):
            sv = xa_air_v_op_arg1(nth(0, as_))
            sr = sar_m.get(sv)
            q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(nth(1, as_)))
            u0 = xa_be_leaf_ut_op_ub(head(sr), ub_m)
            nu = ((u0 if ((not (u0 is None)) and (u0 < q)) else q) if ((q >= 0) and (q <= 1000000000000000)) else u0)
            ub1 = (ub_m if (nu is None) else map_put(ub_m, dn, nu))
            ni = (
                xa_air_mk_inst(d_i64, "l.or", [[sym("var"), sv], [sym("imm-i"), 0]], None, src, None)
                if al_num_eq(q, -1)
                else xa_air_mk_inst(d_i64, "l.and", [[sym("var"), sv], [sym("imm-i"), q]], None, src, None)
            )
            return [ni, map_put(sc_m, dn, sym("scaled")), b01_m, sar_m, ub1]
        elif ((al_equal(op, "l.and") or al_equal(op, "l.or") or al_equal(op, "l.xor")) and
            al_num_eq(xa_list_len(as_), 2)):
            s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m)
            s1 = xa_be_leaf_ut_sc_op(nth(1, as_), sc_m)
            if ((not (s0 is None)) and (not (s1 is None))):
                u0 = xa_be_leaf_ut_op_ub(nth(0, as_), ub_m)
                u1 = xa_be_leaf_ut_op_ub(nth(1, as_), ub_m)
                nu = (((u0 if (u0 < u1) else u1) if ((not (u0 is None)) and (not (u1 is None))) else (u0 if (not (u0 is None)) else (u1 if (not (u1 is None)) else None))) if al_equal(op, "l.and") else (xa_be_leaf_ut_ub_cap((u0 + u1)) if ((not (u0 is None)) and (not (u1 is None))) else None))
                ub1 = (ub_m if (nu is None) else map_put(ub_m, dn, nu))
                return [
                    xa_air_mk_inst(d_i64, op, [s0, s1], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    ub1
                ]
            elif (al_truthy(xa_be_leaf_ut_raw_op_p(nth(0, as_), sc_m)) and
                al_truthy(xa_be_leaf_ut_raw_op_p(nth(1, as_), sc_m))):
                b01 = (
                    al_equal(op, "l.and") and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                            (
                                al_bool((xa_air_v_op_arg1(nth(0, as_)) in b01_m)) and
                                al_bool((xa_air_v_op_arg1(nth(1, as_)) in b01_m))
                            )
                        )
                    )
                )
                return [
                    ins,
                    map_put(sc_m, dn, sym("raw")),
                    (map_put(b01_m, dn, True) if al_truthy(b01) else b01_m),
                    sar_m,
                    ub_m
                ]
            else:
                return None
        elif ((al_equal(op, "l.eq") or
                al_equal(op, "l.ne") or
                al_equal(op, "l.lt") or
                al_equal(op, "l.le") or
                al_equal(op, "l.gt") or
                al_equal(op, "l.ge")) and
            al_num_eq(xa_list_len(as_), 2)):
            s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m)
            s1 = xa_be_leaf_ut_sc_op(nth(1, as_), sc_m)
            if ((not (s0 is None)) and (not (s1 is None))):
                return [
                    xa_air_mk_inst(ds, op, [s0, s1], None, src, None),
                    map_put(sc_m, dn, sym("b1")),
                    b01_m,
                    sar_m,
                    ub_m
                ]
            elif (al_truthy(xa_be_leaf_ut_raw_op_p(nth(0, as_), sc_m)) and
                al_truthy(xa_be_leaf_ut_raw_op_p(nth(1, as_), sc_m))):
                return [ins, map_put(sc_m, dn, sym("b1")), b01_m, sar_m, ub_m]
            else:
                return None
        elif (al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(sc_m.get(xa_air_v_op_arg1(nth(0, as_))), sym("b1"))):
            s1 = xa_be_leaf_ut_sc_op(nth(1, as_), sc_m)
            s2 = xa_be_leaf_ut_sc_op(nth(2, as_), sc_m)
            if ((not (s1 is None)) and (not (s2 is None))):
                u1 = xa_be_leaf_ut_op_ub(nth(1, as_), ub_m)
                u2 = xa_be_leaf_ut_op_ub(nth(2, as_), ub_m)
                ub1 = (
                    map_put(ub_m, dn, (u1 if (u1 > u2) else u2))
                    if ((not (u1 is None)) and (not (u2 is None)))
                    else ub_m
                )
                return [
                    xa_air_mk_inst(d_i64, "l.select", [nth(0, as_), s1, s2], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    ub1
                ]
            elif (al_truthy(xa_be_leaf_ut_raw_op_p(nth(1, as_), sc_m)) and
                al_truthy(xa_be_leaf_ut_raw_op_p(nth(2, as_), sc_m))):
                return [ins, map_put(sc_m, dn, sym("raw")), b01_m, sar_m, ub_m]
            else:
                return None
        elif ((dn in aok) and
            (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            al_num_eq(xa_list_len(as_), 2)):
            s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m)
            s1 = xa_be_leaf_ut_sc_op(nth(1, as_), sc_m)
            if ((not (s0 is None)) and (not (s1 is None))):
                return [
                    xa_air_mk_inst(d_i64, op, [s0, s1], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    ub_m
                ]
            else:
                return None
        elif ((dn in aok) and al_equal(op, "l.mul") and al_num_eq(xa_list_len(as_), 2)):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            sr0 = (sar_m.get(xa_air_v_op_arg1(a0)) if al_eq(xa_air_v_op_tag(a0), sym("var")) else None)
            sr1 = (sar_m.get(xa_air_v_op_arg1(a1)) if al_eq(xa_air_v_op_tag(a1), sym("var")) else None)
            if ((not (sr0 is None)) and al_num_eq(tail(sr0), 3)):
                s1 = xa_be_leaf_ut_sc_op(a1, sc_m)
                if (s1 is None):
                    return None
                else:
                    return [
                        xa_air_mk_inst(d_i64, "l.mul", [head(sr0), s1], None, src, None),
                        map_put(sc_m, dn, sym("scaled")),
                        b01_m,
                        sar_m,
                        ub_m
                    ]
            elif ((not (sr1 is None)) and al_num_eq(tail(sr1), 3)):
                s0 = xa_be_leaf_ut_sc_op(a0, sc_m)
                if (s0 is None):
                    return None
                else:
                    return [
                        xa_air_mk_inst(d_i64, "l.mul", [s0, head(sr1)], None, src, None),
                        map_put(sc_m, dn, sym("scaled")),
                        b01_m,
                        sar_m,
                        ub_m
                    ]
            else:
                return None
        elif (al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
            s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m)
            sh = xa_air_v_op_arg1(nth(1, as_))
            u0 = xa_be_leaf_ut_op_ub(nth(0, as_), ub_m)
            ub_ok = (
                al_bool((not (u0 is None))) and
                (
                    al_bool((sh >= 1)) and
                    (al_bool((sh <= 30)) and al_bool((u0 <= (1000000000000000 >> (sh & 63)))))
                )
            )
            if ((not (s0 is None)) and ((dn in aok) or al_truthy(ub_ok))):
                return [
                    xa_air_mk_inst(d_i64, "l.shl", [s0, nth(1, as_)], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    (map_put(ub_m, dn, al_wrap((u0 << (sh & 63)))) if al_truthy(ub_ok) else ub_m)
                ]
            else:
                return None
        elif (al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
            s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m)
            sh = xa_air_v_op_arg1(nth(1, as_))
            if ((not (s0 is None)) and (sh >= 1) and (sh <= 60)):
                return [
                    xa_air_mk_inst(d_i64, "l.sar", [s0, nth(1, as_)], None, src, None),
                    map_put(sc_m, dn, sym("sar-tmp")),
                    b01_m,
                    map_put(sar_m, dn, cons(s0, sh)),
                    ub_m
                ]
            else:
                return None
        else:
            return None

# local
def xa_be_leaf_ut_rw_insts(insts, i, n, sc_m, b01_m, sar_m, ub_m, aok, acc):
    if (i >= n):
        return [reverse(acc), sc_m, b01_m, sar_m, ub_m]
    else:
        r = xa_be_leaf_ut_rw_inst(al_vec_ref(insts, i), sc_m, b01_m, sar_m, ub_m, aok)
        if (r is None):
            return None
        else:
            return xa_be_leaf_ut_rw_insts(insts, al_wrap((i + 1)), n, nth(1, r), nth(2, r), nth(3, r), nth(4, r), aok, cons(nth(0, r), acc))

# Emit initial `l.or x 0` alias instructions for peeled guard `l.val.bits` vars onto `acc`.
# local
def xa_be_leaf_ut_alias_insts(aliases, sc_m, acc):
    if (aliases is None):
        return cons(reverse(acc), sc_m)
    else:
        a = head(aliases)
        dn = head(a)
        pn = tail(a)
        ins = xa_air_mk_inst([[dn, "i64"]], "l.or", [[sym("var"), pn], [sym("imm-i"), 0]], None, None, None)
        return xa_be_leaf_ut_alias_insts(tail(aliases), map_put(sc_m, dn, sym("scaled")), cons(ins, acc))

# Retype entry parameters `val -> i64` and seed `sc-m` with `'scaled`.
# local
def xa_be_leaf_ut_retype_params(fps, sc_m, acc):
    if (fps is None):
        return cons(reverse(acc), sc_m)
    else:
        pn = xa_air_v_param_name(head(fps))
        return xa_be_leaf_ut_retype_params(tail(fps), map_put(sc_m, pn, sym("scaled")), cons([pn, "i64", None], acc))

# local
def xa_be_leaf_ut_rw_blks(ord, idx, blks, body_bid, nfps, al_insts, sc_m, b01_m, sar_m, ub_m, aok, acc):
    if (ord is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = head(ord)
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_be_leaf_ut_rw_insts(insts, 0, al_len(insts), sc_m, b01_m, sar_m, ub_m, aok, None)
        if (r is None):
            return None
        else:
            tm = xa_air_blk_term(blk)
            top = str(xa_air_term_op(tm))
            ta = xa_air_term_args(tm)
            ret_ok = (
                (
                    al_bool(al_num_eq(xa_list_len(ta), 1)) and
                    (
                        al_eq(xa_air_v_op_tag(head(ta)), sym("var")) and
                        al_eq((nth(1, r)).get(xa_air_v_op_arg1(head(ta))), sym("scaled"))
                    )
                )
                if al_equal(top, "ret")
                else True
            )
            if (not al_truthy(ret_ok)):
                return None
            else:
                is_e = al_bool(al_num_eq(b, body_bid))
                ni = (
                    xa_air_list_to_vec(xa_append_fast(al_insts, nth(0, r)))
                    if al_truthy(is_e)
                    else xa_air_list_to_vec(nth(0, r))
                )
                nb = xa_air_mk_blk(
                    idx,
                    xa_air_blk_name(blk),
                    (nfps if al_truthy(is_e) else None),
                    ni,
                    tm,
                    xa_air_blk_attrs(blk)
                )
                return xa_be_leaf_ut_rw_blks(tail(ord), al_wrap((idx + 1)), blks, body_bid, nfps, None, nth(1, r), nth(2, r), nth(3, r), nth(4, r), aok, cons(nb, acc))

# local
def xa_be_leaf_ut_al_map(aliases, m):
    if (aliases is None):
        return m
    else:
        return xa_be_leaf_ut_al_map(tail(aliases), map_put(m, head(head(aliases)), tail(head(aliases))))

# Sound untagged `i64 -> i64` AIR-L specialization for pure-scalar `i64`/`int` leaf exports.
# Eliminates entry fixnum guards, `shl 3`, `sar 3`, and `and -8` when bit-exactness is proven for all 61-bit inputs.
def xa_be_leaf_untag_air(fn, params, ret_ty):
    if (not ((al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")) and
        al_truthy(xa_be_leaf_ut_params_i64_p(params)) and
        al_truthy(xa_be_x64_leaf_air_ok_p(fn, params, ret_ty)))):
        return None
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        bi = xa_air_fn_blkidx(fn)
        ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, {})
        pl = xa_be_leaf_ut_peel(0, blks, bi, ic, {}, 8, None)
        body_bid = nth(0, pl)
        aliases = reverse(nth(1, pl))
        rc = xa_be_leaf_ut_reach([body_bid], blks, bi, {}, None)
        ord = tail(rc)
        if (not al_truthy(xa_be_leaf_ut_cfg_ok_p(ord, body_bid, blks))):
            return None
        else:
            p_al = xa_be_leaf_ut_al_map(aliases, {})
            sc = xa_be_leaf_ut_scan_ord(ord, blks, {}, {})
            db = xa_be_leaf_ut_dom_bnds(ord, blks, bi, ic, head(sc), p_al, {})
            aok = xa_be_leaf_ut_ord_aok(ord, blks, head(sc), p_al, tail(sc), db, {})
            pr = xa_be_leaf_ut_retype_params(xa_air_fn_params(fn), {}, None)
            ar = xa_be_leaf_ut_alias_insts(aliases, tail(pr), None)
            nblks = xa_be_leaf_ut_rw_blks(ord, 0, blks, body_bid, head(pr), head(ar), tail(ar), {}, {}, {}, aok, None)
            if (nblks is None):
                return None
            else:
                fn0 = xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    head(pr),
                    ["i64"],
                    0,
                    0,
                    nblks,
                    None,
                    None,
                    None,
                    ["noguard", "loop-opt"]
                )
                fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)))
                fn2 = xa_be_leaf_untag_min_clamp_air(fn1)
                chk = xa_air_verify_mod_opts(xa_air_mk_mod("untag_chk", None, [fn2], ["privileged"]), True)
                if al_truthy(head(chk)):
                    return fn2
                else:
                    return None

# Build parameter-name set `pm` (`name -> t`) for an untagged `i64` leaf.
# local
def xa_be_leaf_nnz_pmap(fps, m):
    if (fps is None):
        return m
    else:
        return xa_be_leaf_nnz_pmap(tail(fps), map_put(m, xa_air_v_param_name(head(fps)), True))

# True when every parameter name in `fps` appears in non-negative root set `nn`.
# local
def xa_be_leaf_nnz_all_ps_p(fps, nn):
    if (fps is None):
        return True
    elif (xa_air_v_param_name(head(fps)) in nn):
        return xa_be_leaf_nnz_all_ps_p(tail(fps), nn)
    else:
        return None

# True when every root name in `rks` belongs to entry parameter map `pm` (rejects non-param `select`/`fxxor`/imm leaves).
# local
def xa_be_leaf_nnz_roots_in_pm_p(rks, pm):
    if (rks is None):
        return True
    elif (head(rks) in pm):
        return xa_be_leaf_nnz_roots_in_pm_p(tail(rks), pm)
    else:
        return None

# Find a conjunction `b1` var `cn` in `ks` of shape `(l.ge or_tree (i 0))` whose `l.or` leaves are EXACTLY the entry params `fps`.
# local
def xa_be_leaf_nnz_find_ge0(ks, fps, pm, bdef):
    if (ks is None):
        return None
    else:
        cn = head(ks)
        ci = bdef.get(cn)
        if ((not (ci is None)) and
            al_equal(str(xa_air_inst_op(ci)), "l.ge") and
            al_num_eq(xa_list_len(xa_air_inst_args(ci)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ci))), sym("var")) and
            al_equal(nth(1, xa_air_inst_args(ci)), [sym("imm-i"), 0]) and
            al_truthy((
                lambda nn:
                    (
                        xa_be_leaf_nnz_roots_in_pm_p(map_keys(nn), pm)
                        if al_truthy(xa_be_leaf_nnz_all_ps_p(fps, nn))
                        else None
                    )
            )(xa_be_leaf_ut_or_roots([xa_air_v_op_arg1(nth(0, xa_air_inst_args(ci)))], bdef, bdef, {}, {})))):
            return cn
        else:
            return xa_be_leaf_nnz_find_ge0(tail(ks), fps, pm, bdef)

# Index param-vs-param `b <= a` comparisons in `ks` as `"b|a" -> cn`.
# local
def xa_be_leaf_nnz_le_map(ks, pm, bdef, m):
    if (ks is None):
        return m
    else:
        cn = head(ks)
        ci = bdef.get(cn)
        if (ci is None):
            return xa_be_leaf_nnz_le_map(tail(ks), pm, bdef, m)
        else:
            op = str(xa_air_inst_op(ci))
            as_ = xa_air_inst_args(ci)
            if (al_equal(op, "l.le") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (xa_air_v_op_arg1(nth(0, as_)) in pm) and
                (xa_air_v_op_arg1(nth(1, as_)) in pm)):
                return xa_be_leaf_nnz_le_map(tail(ks), pm, bdef, map_put(m, (xa_air_v_op_arg1(nth(0, as_)) + ("|" + xa_air_v_op_arg1(nth(1, as_)))), cn))
            elif (al_equal(op, "l.ge") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (xa_air_v_op_arg1(nth(0, as_)) in pm) and
                (xa_air_v_op_arg1(nth(1, as_)) in pm)):
                return xa_be_leaf_nnz_le_map(tail(ks), pm, bdef, map_put(m, (xa_air_v_op_arg1(nth(1, as_)) + ("|" + xa_air_v_op_arg1(nth(0, as_)))), cn))
            else:
                return xa_be_leaf_nnz_le_map(tail(ks), pm, bdef, m)

# Match `(b <= a) && (c <= a - b)` where `a, b, c` are entry params in `[0, 2^60-1]` and `a - b` is single-use.
# Returns `(list le-cn sub-vn sub-cn a b c)` or nil.
# local
def xa_be_leaf_nnz_find_sub_le(ks, pm, lem, bdef, uc):
    if (ks is None):
        return None
    else:
        cn = head(ks)
        ci = bdef.get(cn)
        if (ci is None):
            return xa_be_leaf_nnz_find_sub_le(tail(ks), pm, lem, bdef, uc)
        else:
            op = str(xa_air_inst_op(ci))
            as_ = xa_air_inst_args(ci)
            pr = (cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))) if (al_equal(op, "l.le") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (xa_air_v_op_arg1(nth(0, as_)) in pm)) else (cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(0, as_))) if (al_equal(op, "l.ge") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (xa_air_v_op_arg1(nth(1, as_)) in pm)) else None))
            si = (bdef.get(tail(pr)) if ((not (pr is None)) and al_equal(uc.get(tail(pr)), 1)) else None)
            if ((not (si is None)) and
                al_equal(str(xa_air_inst_op(si)), "l.sub") and
                al_num_eq(xa_list_len(xa_air_inst_args(si)), 2) and
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(si))), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("var"))):
                a = xa_air_v_op_arg1(nth(0, xa_air_inst_args(si)))
                b = xa_air_v_op_arg1(nth(1, xa_air_inst_args(si)))
                le_cn = (lem.get((b + ("|" + a))) if ((a in pm) and (b in pm)) else None)
                if (not (le_cn is None)):
                    return [le_cn, tail(pr), cn, a, b, head(pr)]
                else:
                    return xa_be_leaf_nnz_find_sub_le(tail(ks), pm, lem, bdef, uc)
            else:
                return xa_be_leaf_nnz_find_sub_le(tail(ks), pm, lem, bdef, uc)

# Rewrite single-block untagged conjunction under proven `0 <= param < 2^60`, dropping constant-true terms.
# local
def xa_be_leaf_nnz_rw_insts(insts, i, n, trues, sub_m, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        src = xa_air_inst_src(ins)
        if ((not (dn is None)) and (dn in trues)):
            return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, acc)
        elif ((not (dn is None)) and (not (sub_m is None)) and al_equal(dn, nth(1, sub_m))):
            return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    [[sym("var"), nth(4, sub_m)], [sym("var"), nth(5, sub_m)]],
                    None,
                    src,
                    None
                ),
                acc
            ))
        elif ((not (dn is None)) and (not (sub_m is None)) and al_equal(dn, nth(2, sub_m))):
            return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(
                xa_air_mk_inst(
                    ds,
                    "l.le",
                    [[sym("var"), nth(1, sub_m)], [sym("var"), nth(3, sub_m)]],
                    None,
                    src,
                    None
                ),
                acc
            ))
        elif ((not (dn is None)) and
            al_equal(op, "l.zext") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in trues)):
            return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, map_put(trues, dn, True), sub_m, acc)
        elif ((not (dn is None)) and
            al_equal(op, "l.and") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            t0 = al_bool((xa_air_v_op_arg1(nth(0, as_)) in trues))
            t1 = al_bool((xa_air_v_op_arg1(nth(1, as_)) in trues))
            if (al_truthy(t0) and al_truthy(t1)):
                return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, map_put(trues, dn, True), sub_m, cons(xa_air_mk_inst(ds, "l.or", [[sym("imm-i"), 1], [sym("imm-i"), 0]], None, src, None), acc))
            elif al_truthy(t0):
                return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(xa_air_mk_inst(ds, "l.or", [nth(1, as_), [sym("imm-i"), 0]], None, src, None), acc))
            elif al_truthy(t1):
                return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(xa_air_mk_inst(ds, "l.or", [nth(0, as_), [sym("imm-i"), 0]], None, src, None), acc))
            else:
                return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(ins, acc))
        else:
            return xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(ins, acc))

# Match clamp `(l.select c_hi (i 0) (l.select c_lo (i C) expr))` (or 1-sided) and return `(list sel-lo-vn C expr-vn y-vn M)` or nil
# when `y <= M => expr >= C` holds without 64-bit signed overflow for all 61-bit fixnums `y in [-2^60, 2^60-1]`.
# local
def xa_be_leaf_mc_match_clamp(vn, bdef):
    si = bdef.get(vn)
    if (not ((not (si is None)) and
        al_equal(str(xa_air_inst_op(si)), "l.select") and
        al_num_eq(xa_list_len(xa_air_inst_args(si)), 3))):
        return None
    else:
        as_ = xa_air_inst_args(si)
        a1 = nth(1, as_)
        a2 = nth(2, as_)
        lo_vn = (xa_air_v_op_arg1(a2) if (al_equal(a1, [sym("imm-i"), 0]) and al_eq(xa_air_v_op_tag(a2), sym("var"))) else (xa_air_v_op_arg1(a1) if (al_equal(a2, [sym("imm-i"), 0]) and al_eq(xa_air_v_op_tag(a1), sym("var"))) else None))
        li = (None if (lo_vn is None) else bdef.get(lo_vn))
        if (not ((not (li is None)) and
            al_equal(str(xa_air_inst_op(li)), "l.select") and
            al_num_eq(xa_list_len(xa_air_inst_args(li)), 3))):
            return None
        else:
            la = xa_air_inst_args(li)
            cv = (
                bdef.get(xa_air_v_op_arg1(nth(0, la)))
                if al_eq(xa_air_v_op_tag(nth(0, la)), sym("var"))
                else None
            )
            cop = ("" if (cv is None) else str(xa_air_inst_op(cv)))
            cas = (None if (cv is None) else xa_air_inst_args(cv))
            ym = (cons(xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas))) if (al_equal(cop, "l.le") and
                al_num_eq(xa_list_len(cas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) else (cons(xa_air_v_op_arg1(nth(0, cas)), (xa_air_v_op_arg1(nth(1, cas)) - 1)) if (al_equal(cop, "l.lt") and
                al_num_eq(xa_list_len(cas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) else None))
            if ((not (ym is None)) and
                al_eq(xa_air_v_op_tag(nth(1, la)), sym("imm-i")) and
                al_eq(xa_air_v_op_tag(nth(2, la)), sym("var"))):
                return [lo_vn, xa_air_v_op_arg1(nth(1, la)), xa_air_v_op_arg1(nth(2, la)), head(ym), tail(ym)]
            else:
                return None

# True when `ev` is `(l.sar (l.sub (i K) y) (i S))` with `S in 0..60`, `|K| <= 1e12`, and `(K - M) >> S >= C` (monotone decreasing in `y`).
# local
def xa_be_leaf_mc_sar_ge_p(ev, y, m, c, bdef):
    ei = bdef.get(ev)
    if (not ((not (ei is None)) and
        al_equal(str(xa_air_inst_op(ei)), "l.sar") and
        al_num_eq(xa_list_len(xa_air_inst_args(ei)), 2) and
        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ei))), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ei))), sym("imm-i")))):
        return None
    else:
        s = xa_air_v_op_arg1(nth(1, xa_air_inst_args(ei)))
        di = bdef.get(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ei))))
        if ((s >= 0) and
            (s <= 30) and
            (not (di is None)) and
            al_equal(str(xa_air_inst_op(di)), "l.sub") and
            al_num_eq(xa_list_len(xa_air_inst_args(di)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(di))), sym("imm-i")) and
            al_equal(nth(1, xa_air_inst_args(di)), [sym("var"), y])):
            k = xa_air_v_op_arg1(nth(0, xa_air_inst_args(di)))
            return (
                al_bool((k >= -1000000000000)) and
                (
                    al_bool((k <= 1000000000000)) and
                    (
                        al_bool((m >= -1000000000000)) and
                        (
                            al_bool((m <= 1000000000000)) and
                            (al_bool(((k - m) >= 0)) and al_bool((((k - m) >> (s & 63)) >= c)))
                        )
                    )
                )
            )
        else:
            return None

# Proven upper bound `hi` for a clamped variable `vn` of shape `(select (x >= H) 0 (select (x <= L) C expr))`, or nil.
# local
def xa_be_leaf_mc_clamp_hi(vn, bdef):
    si = bdef.get(vn)
    mc = xa_be_leaf_mc_match_clamp(vn, bdef)
    if ((si is None) or
        (mc is None) or
        (not al_equal(nth(1, xa_air_inst_args(si)), [sym("imm-i"), 0]))):
        return None
    else:
        sa = xa_air_inst_args(si)
        cv = (
            bdef.get(xa_air_v_op_arg1(nth(0, sa)))
            if al_eq(xa_air_v_op_tag(nth(0, sa)), sym("var"))
            else None
        )
        cop = ("" if (cv is None) else str(xa_air_inst_op(cv)))
        cas = (None if (cv is None) else xa_air_inst_args(cv))
        c = nth(1, mc)
        ev = nth(2, mc)
        x = nth(3, mc)
        l = nth(4, mc)
        h = (xa_air_v_op_arg1(nth(1, cas)) if (al_equal(cop, "l.ge") and
            al_num_eq(xa_list_len(cas), 2) and
            al_equal(nth(0, cas), [sym("var"), x]) and
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) else ((xa_air_v_op_arg1(nth(1, cas)) + 1) if (al_equal(cop, "l.gt") and
            al_num_eq(xa_list_len(cas), 2) and
            al_equal(nth(0, cas), [sym("var"), x]) and
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) else None))
        if ((h is None) or (c < 0) or (l >= h) or ((h - l) < 1) or ((h - l) > 1000000)):
            return None
        else:
            ei = bdef.get(ev)
            eop = ("" if (ei is None) else str(xa_air_inst_op(ei)))
            eas = (None if (ei is None) else xa_air_inst_args(ei))
            e_hi = ((
                lambda v0:
                    (
                        lambda v1:
                            (
                                lambda s0:
                                    (
                                        lambda s1:
                                            (
                                                lambda pr:
                                                    (
                                                        lambda di:
                                                            (
                                                                ((h - (l + 1)) * (al_wrap((1 << (tail(pr) & 63))) + 1))
                                                                if ((not (pr is None)) and
                                                                    (tail(pr) >= 1) and
                                                                    (tail(pr) <= 20) and
                                                                    (not (di is None)) and
                                                                    al_equal(str(xa_air_inst_op(di)), "l.sub") and
                                                                    al_equal(nth(0, xa_air_inst_args(di)), [sym("imm-i"), h]) and
                                                                    al_equal(nth(1, xa_air_inst_args(di)), [sym("var"), x]))
                                                                else None
                                                            )
                                                    )((None if (pr is None) else bdef.get(head(pr))))
                                            )((cons(v1, xa_air_v_op_arg1(nth(1, xa_air_inst_args(s0)))) if ((not (s0 is None)) and
                                                    al_equal(str(xa_air_inst_op(s0)), "l.shl") and
                                                    al_equal(nth(0, xa_air_inst_args(s0)), [sym("var"), v1]) and
                                                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(s0))), sym("imm-i"))) else (cons(v0, xa_air_v_op_arg1(nth(1, xa_air_inst_args(s1)))) if ((not (s1 is None)) and
                                                    al_equal(str(xa_air_inst_op(s1)), "l.shl") and
                                                    al_equal(nth(0, xa_air_inst_args(s1)), [sym("var"), v0]) and
                                                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(s1))), sym("imm-i"))) else None)))
                                    )(bdef.get(v1))
                            )(bdef.get(v0))
                    )(xa_air_v_op_arg1(nth(1, eas)))
            )(xa_air_v_op_arg1(nth(0, eas))) if (al_equal(eop, "l.add") and
                al_num_eq(xa_list_len(eas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, eas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, eas)), sym("var"))) else ((
                lambda di:
                    (
                        lambda k:
                            (
                                ((h - (l + 1)) * k)
                                if ((k >= 0) and
                                    (k <= 1000000) and
                                    (not (di is None)) and
                                    al_equal(str(xa_air_inst_op(di)), "l.sub") and
                                    al_equal(nth(0, xa_air_inst_args(di)), [sym("imm-i"), h]) and
                                    al_equal(nth(1, xa_air_inst_args(di)), [sym("var"), x]))
                                else None
                            )
                    )(xa_air_v_op_arg1(nth(1, eas)))
            )(bdef.get(xa_air_v_op_arg1(nth(0, eas)))) if (al_equal(eop, "l.mul") and
                al_num_eq(xa_list_len(eas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, eas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, eas)), sym("imm-i"))) else ((
                lambda di:
                    (
                        lambda s:
                            (
                                lambda k:
                                    (((h - (l + 1)) >> (s & 63)) if al_num_eq(k, h) else None)
                            )(xa_air_v_op_arg1(nth(0, xa_air_inst_args(di))))
                    )(xa_air_v_op_arg1(nth(1, eas)))
            )(bdef.get(xa_air_v_op_arg1(nth(0, eas)))) if al_truthy(xa_be_leaf_mc_sar_ge_p(ev, x, l, 0, bdef)) else None)))
            if ((not (e_hi is None)) and (e_hi <= c)):
                return c
            else:
                return None

# Rewrite a single-block untagged leaf returning `min(A, B)` to drop a redundant upper clamp `B_lo = (select (y <= M) C expr)`
# when `A <= C` is proven and `y <= M => expr >= C` without overflow across all 61-bit fixnums.
# local
def xa_be_leaf_mc_rw_insts(insts, i, n, drop_vn, repl_vn, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if al_equal(dn, drop_vn):
            return xa_be_leaf_mc_rw_insts(insts, al_wrap((i + 1)), n, drop_vn, repl_vn, cons(
                xa_air_mk_inst(
                    ds,
                    "l.or",
                    [[sym("var"), repl_vn], [sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ))
        else:
            return xa_be_leaf_mc_rw_insts(insts, al_wrap((i + 1)), n, drop_vn, repl_vn, cons(ins, acc))

# local
def xa_be_leaf_untag_min_clamp_air(fn):
    blks = xa_air_fn_blocks(fn)
    if (not al_num_eq(al_len(blks), 1)):
        return fn
    else:
        blk = blks[0]
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ta = (None if (tm is None) else xa_air_term_args(tm))
        if (not (al_equal(top, "ret") and
            al_num_eq(xa_list_len(ta), 1) and
            al_eq(xa_air_v_op_tag(head(ta)), sym("var")))):
            return fn
        else:
            rv = xa_air_v_op_arg1(head(ta))
            insts = xa_air_blk_insts(blk)
            n = al_len(insts)
            sc = xa_be_leaf_ut_scan_insts(insts, 0, n, {}, {})
            bdef = head(sc)
            uc = xa_be_leaf_ut_add_uc(ta, tail(sc))
            ri = bdef.get(rv)
            if (not ((not (ri is None)) and
                al_equal(str(xa_air_inst_op(ri)), "l.select") and
                al_num_eq(xa_list_len(xa_air_inst_args(ri)), 3) and
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ri))), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ri))), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(ri))), sym("var")))):
                return fn
            else:
                ra = xa_air_inst_args(ri)
                cvn = xa_air_v_op_arg1(nth(0, ra))
                a = xa_air_v_op_arg1(nth(1, ra))
                b = xa_air_v_op_arg1(nth(2, ra))
                ci = bdef.get(cvn)
                cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
                cas = (None if (ci is None) else xa_air_inst_args(ci))
                min_p = (
                    al_bool((not al_equal(a, b))) and
                    (
                        al_equal(uc.get(cvn), 1) and
                        (
                            (
                                (al_equal(cop, "l.lt") or al_equal(cop, "l.le")) and
                                (al_equal(nth(0, cas), [sym("var"), a]) and al_equal(nth(1, cas), [sym("var"), b]))
                            ) or
                            (
                                (al_equal(cop, "l.gt") or al_equal(cop, "l.ge")) and
                                (al_equal(nth(0, cas), [sym("var"), b]) and al_equal(nth(1, cas), [sym("var"), a]))
                            )
                        )
                    )
                )
                ha = (xa_be_leaf_mc_clamp_hi(a, bdef) if (al_truthy(min_p) and al_equal(uc.get(b), 2)) else None)
                mb = (xa_be_leaf_mc_match_clamp(b, bdef) if (not (ha is None)) else None)
                hit_b = (
                    cons(nth(0, mb), nth(2, mb))
                    if ((not (mb is None)) and
                        al_equal(uc.get(nth(0, mb)), 1) and
                        (ha <= nth(1, mb)) and
                        al_truthy(xa_be_leaf_mc_sar_ge_p(nth(2, mb), nth(3, mb), nth(4, mb), nth(1, mb), bdef)))
                    else None
                )
                hb = (
                    xa_be_leaf_mc_clamp_hi(b, bdef)
                    if (al_truthy(min_p) and (hit_b is None) and al_equal(uc.get(a), 2))
                    else None
                )
                ma = (xa_be_leaf_mc_match_clamp(a, bdef) if (not (hb is None)) else None)
                hit = (hit_b if (not (hit_b is None)) else (cons(nth(0, ma), nth(2, ma)) if ((not (ma is None)) and
                    al_equal(uc.get(nth(0, ma)), 1) and
                    (hb <= nth(1, ma)) and
                    al_truthy(xa_be_leaf_mc_sar_ge_p(nth(2, ma), nth(3, ma), nth(4, ma), nth(1, ma), bdef))) else None))
                if (hit is None):
                    return fn
                else:
                    ni = xa_air_list_to_vec(xa_be_leaf_mc_rw_insts(insts, 0, n, head(hit), tail(hit), None))
                    nblk = xa_air_mk_blk(0, xa_air_blk_name(blk), xa_air_blk_params(blk), ni, tm, xa_air_blk_attrs(blk))
                    nblks = xa_air_list_to_vec([nblk])
                    fn0 = xa_air_mk_fn(
                        xa_air_fn_name(fn),
                        xa_air_fn_params(fn),
                        xa_air_fn_rets(fn),
                        0,
                        0,
                        nblks,
                        None,
                        None,
                        None,
                        xa_air_fn_attrs(fn)
                    )
                    fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)))
                    chk = xa_air_verify_mod_opts(xa_air_mk_mod("untag_mc_chk", None, [fn1], ["privileged"]), True)
                    if al_truthy(head(chk)):
                        return fn1
                    else:
                        return fn

# Specialize a single-block untagged `i64 -> i64` leaf whose return is an AND-conjunction requiring every param `>= 0`
# (so any negative arg returns `0` in the caller's entry guard, and inside the hot body every param lies in `[0, 2^60-1]`).
# Also rewrites `(b <= a) && (c <= a - b)` -> `(b + c <= a)` (zero overflow since `b + c <= 2^61 - 2 < 2^63`). Returns new fn or nil.
def xa_be_leaf_untag_nnz_air(fn):
    blks = xa_air_fn_blocks(fn)
    fps = xa_air_fn_params(fn)
    if ((not al_num_eq(al_len(blks), 1)) or (fps is None)):
        return None
    else:
        blk = blks[0]
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ta = (None if (tm is None) else xa_air_term_args(tm))
        if (not (al_equal(top, "ret") and
            al_num_eq(xa_list_len(ta), 1) and
            al_eq(xa_air_v_op_tag(head(ta)), sym("var")))):
            return None
        else:
            rv = xa_air_v_op_arg1(head(ta))
            insts = xa_air_blk_insts(blk)
            n = al_len(insts)
            sc = xa_be_leaf_ut_scan_insts(insts, 0, n, {}, {})
            bdef = head(sc)
            uc = xa_be_leaf_ut_add_uc(ta, tail(sc))
            cs = xa_be_leaf_ut_and_cs([rv], rv, bdef, uc, {})
            ks = map_keys(cs)
            pm = xa_be_leaf_nnz_pmap(fps, {})
            nn_c = (xa_be_leaf_nnz_find_ge0(ks, fps, pm, bdef) if (al_len(cs) >= 2) else None)
            if (nn_c is None):
                return None
            else:
                lem = xa_be_leaf_nnz_le_map(ks, pm, bdef, {})
                sub_m = xa_be_leaf_nnz_find_sub_le(ks, pm, lem, bdef, uc)
                trues0 = map_put({}, nn_c, True)
                trues = (trues0 if (sub_m is None) else map_put(trues0, nth(0, sub_m), True))
                ni = xa_air_list_to_vec(xa_be_leaf_nnz_rw_insts(insts, 0, n, trues, sub_m, None))
                nblk = xa_air_mk_blk(0, xa_air_blk_name(blk), xa_air_blk_params(blk), ni, tm, xa_air_blk_attrs(blk))
                nblks = xa_air_list_to_vec([nblk])
                fn0 = xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    fps,
                    xa_air_fn_rets(fn),
                    0,
                    0,
                    nblks,
                    None,
                    None,
                    None,
                    xa_air_fn_attrs(fn)
                )
                fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)))
                chk = xa_air_verify_mod_opts(xa_air_mk_mod("untag_nnz_chk", None, [fn1], ["privileged"]), True)
                if al_truthy(head(chk)):
                    return fn1
                else:
                    return None

# Try compiling an untagged x86-64 leaf clone; returns `(cons mir nn-zero-p)` (preferring `nn-zero` when proven
# and `params <= 5`, matching the freestanding `nn-fast-p` entry filter) or nil.
def xa_be_x64_leaf_untag_clone_try_ex(d, flbl, idx, td):
    params = xa_ffi_exp_params(d)
    ret_ty = str(xa_ffi_exp_ret(d))
    c_sym = xa_ffi_exp_c_sym(d)
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    hit = idx.get(flbl)
    if (pairp(hit) and
        (not al_truthy(win64_p)) and
        al_truthy(xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, None, 0, 0)) and
        al_equal(string_downcase(str(xa_air_fn_name(head(hit)))), string_downcase(str(xa_ffi_exp_alien_fn(d))))):
        lfn = xa_be_leaf_untag_air(head(hit), params, ret_ty)
        if (lfn is None):
            return None
        else:
            nnz = (xa_be_leaf_untag_nnz_air(lfn) if (xa_list_len(params) <= 5) else None)
            cl_nnz = (
                None
                if (nnz is None)
                else xa_be_x64_leaf_compile_clone_opts(nnz, flbl, c_sym, params, "void", None, td, True)
            )
            if (not (cl_nnz is None)):
                return cons(cl_nnz, True)
            else:
                cl = xa_be_x64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, "void", None, td, True)
                if (cl is None):
                    return None
                else:
                    return cons(cl, None)
    else:
        return None

# Try compiling an untagged AArch64 leaf clone (no `lsl #3` on args, no `asr #3` on return); returns MIR or nil.
def xa_be_a64_leaf_untag_clone_try(d, flbl, idx):
    params = xa_ffi_exp_params(d)
    ret_ty = str(xa_ffi_exp_ret(d))
    c_sym = xa_ffi_exp_c_sym(d)
    hit = (None if (idx is None) else idx.get(flbl))
    if (pairp(hit) and
        al_truthy(xa_be_a64_leaf_sig_ok_p(params, ret_ty, 0)) and
        al_equal(string_downcase(str(xa_air_fn_name(head(hit)))), string_downcase(str(xa_ffi_exp_alien_fn(d))))):
        lfn = xa_be_leaf_untag_air(head(hit), params, ret_ty)
        if (lfn is None):
            return None
        else:
            return xa_be_a64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, "void", True)
    else:
        return None

