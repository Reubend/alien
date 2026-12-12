# [Alien pure view (python) | 156 fns, 0 structs | 2 effectful]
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
        return 1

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
    gset = xa_obj_coff_global_set(globals_in, {})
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
    return xa_obj_coff_emit_with_dsecs(xa_obj_prune_bss_bundle(bundle0), None)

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
    return xa_obj_coff_emit_with_dsecs(bundle, dsecs)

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

# Chase `f64-subst` replacement chains with a bounded step count.
def xa_be_leaf_ub_resolve(nm, subst, fuel):
    if ((fuel <= 0) or (not (nm in subst))):
        return nm
    else:
        return xa_be_leaf_ub_resolve(subst.get(nm), subst, al_wrap((fuel - 1)))

# Pure scalar AIR-L opcode allowlist for unboxed `f64` and integer/bool leaf clones.
def xa_be_leaf_ub_op_ok_p(op):
    return al_or(
        xa_be_x64_leaf_air_op_ok_p(op),
        lambda: xa_be_x64_leaf_in_p(
            op,
            [
                "l.fadd",
                "l.fsub",
                "l.fmul",
                "l.fdiv",
                "l.fsqrt",
                "l.fmin",
                "l.fmax",
                "l.fcmp",
                "l.cvt.f64.i64",
                "l.bitcast"
            ]
        )
    )

# Check all blocks for unique block names and unique SSA definitions, building `name -> blk-index` or `'fail`.
def xa_be_leaf_ub_chk_ssa(blks, b, nb, entry, defs, bidx):
    if (b >= nb):
        return cons(defs, bidx)
    else:
        blk = xa_air_v_blk_at(blks, b)
        bnm = xa_air_blk_name(blk)
        dup = (al_bool((b > 0)) and (al_bool((bnm in bidx)) or al_equal(bnm, entry)))
        bps = (None if al_num_eq(b, 0) else xa_air_blk_params(blk))
        d1 = (sym("fail") if al_truthy(dup) else xa_be_x64_leaf_add_defs(bps, defs))
        insts = xa_air_blk_insts(blk)
        d2 = (
            sym("fail")
            if al_eq(d1, sym("fail"))
            else xa_be_leaf_ub_chk_insts(insts, 0, xa_air_v_ninsts(insts), d1)
        )
        if al_eq(d2, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_ub_chk_ssa(blks, al_wrap((b + 1)), nb, entry, d2, map_put(bidx, bnm, b))

# Add all instruction destination SSA names of `insts[i..n)` into `defs`, failing on duplicates.
def xa_be_leaf_ub_chk_insts(insts, i, n, defs):
    if (i >= n):
        return defs
    else:
        d1 = xa_be_x64_leaf_add_defs(xa_air_inst_dsts(xa_air_v_inst_at(insts, i)), defs)
        if al_eq(d1, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_ub_chk_insts(insts, al_wrap((i + 1)), n, d1)

# Seed initial `(f64-val fix-val f64-params)` maps from AIR params `fps` and FFI params `params`.
def xa_be_leaf_ub_seed(fps, params, fv, fxv, fp):
    if ((fps is None) or (params is None)):
        return [fv, fxv, fp]
    else:
        pn = xa_air_v_param_name(head(fps))
        fty = xa_be_x64_param_fty(head(params))
        if al_equal(fty, "f64"):
            return xa_be_leaf_ub_seed(tail(fps), tail(params), map_put(fv, pn, pn), fxv, map_put(fp, pn, True))
        elif al_truthy(xa_be_x64_leaf_int_fty_p(fty)):
            return xa_be_leaf_ub_seed(tail(fps), tail(params), fv, map_put(fxv, pn, True), fp)
        else:
            return xa_be_leaf_ub_seed(tail(fps), tail(params), fv, fxv, fp)

# Match a binary op comparing `(var x)` with `(imm-i c)` in either operand order, returning `(x . c)` or nil.
def xa_be_leaf_ub_var_imm(a0, a1):
    if (al_truthy(xa_be_leaf_op_var_p(a0)) and
        pairp(a1) and
        al_eq(head(a1), sym("imm-i")) and
        numberp(nth(1, a1))):
        return cons(nth(1, a0), nth(1, a1))
    elif (al_truthy(xa_be_leaf_op_var_p(a1)) and
        pairp(a0) and
        al_eq(head(a0), sym("imm-i")) and
        numberp(nth(1, a0))):
        return cons(nth(1, a1), nth(1, a0))
    else:
        return None

# Analyze one AIR-L instruction `ins` in block `bid`, updating unboxing state vector `st` (11 slots) or `'fail`.
# Slots: 0=f64-val 1=fix-val 2=k-tag 3=k-hdr 4=k-const 5=k-b1 6=f64-subst 7=drop-defs 8=opt-drop 9=allocs 10=sel-f64.
def xa_be_leaf_ub_scan_inst(ins, bid, st):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    dsts = xa_air_inst_dsts(ins)
    d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
    a0 = (head(args) if pairp(args) else None)
    a1 = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
    fv = al_at(st, 0)
    fxv = al_at(st, 1)
    kt = al_at(st, 2)
    kh = al_at(st, 3)
    kc = al_at(st, 4)
    kb = al_at(st, 5)
    fs = al_at(st, 6)
    dd = al_at(st, 7)
    od = al_at(st, 8)
    al = al_at(st, 9)
    sf = al_at(st, 10)
    if (al_equal(op, "h.refine") and al_truthy(d0) and al_truthy(xa_be_leaf_op_var_p(a0))):
        v = nth(1, a0)
        if (v in fv):
            return [map_put(fv, d0, fv.get(v)), fxv, kt, kh, kc, kb, fs, map_put(dd, d0, True), od, al, sf]
        elif (v in fxv):
            return [fv, map_put(fxv, d0, True), kt, kh, kc, kb, fs, dd, od, al, sf]
        else:
            return st
    elif (al_equal(op, "l.val.bits") and al_truthy(d0) and al_truthy(xa_be_leaf_op_var_p(a0))):
        v = nth(1, a0)
        if (v in fv):
            return [fv, fxv, map_put(kt, d0, 5), kh, kc, kb, fs, map_put(dd, d0, True), od, al, sf]
        elif (v in fxv):
            return [fv, fxv, map_put(kt, d0, 0), kh, kc, kb, fs, dd, od, al, sf]
        else:
            return st
    elif (al_equal(op, "l.or") and
        al_truthy(d0) and
        al_truthy(xa_be_leaf_op_var_p(a0)) and
        al_truthy(xa_be_leaf_op_var_p(a1))):
        if (al_equal(kt.get(nth(1, a0)), 0) and al_equal(kt.get(nth(1, a1)), 0)):
            return [fv, fxv, map_put(kt, d0, 0), kh, kc, kb, fs, dd, od, al, sf]
        else:
            return st
    elif al_equal(op, "l.load"):
        a2 = (nth(2, args) if (xa_list_len(args) >= 3) else None)
        if (al_truthy(d0) and
            al_truthy(xa_be_leaf_op_ty_p(a0, "i64")) and
            al_truthy(xa_be_leaf_op_var_p(a1)) and
            (nth(1, a1) in fv) and
            al_truthy(xa_be_leaf_op_immi_p(a2, -5))):
            return [fv, fxv, kt, map_put(kh, d0, True), kc, kb, fs, map_put(dd, d0, True), od, al, sf]
        elif (al_truthy(d0) and
            al_truthy(xa_be_leaf_op_ty_p(a0, "f64")) and
            al_truthy(xa_be_leaf_op_var_p(a1)) and
            (nth(1, a1) in fv) and
            al_truthy(xa_be_leaf_op_immi_p(a2, 3))):
            return [
                fv,
                fxv,
                kt,
                kh,
                kc,
                kb,
                map_put(fs, d0, xa_be_leaf_ub_resolve(fv.get(nth(1, a1)), fs, 32)),
                map_put(dd, d0, True),
                od,
                al,
                sf
            ]
        else:
            return sym("fail")
    elif (al_equal(op, "l.and") and al_truthy(d0)):
        vi = xa_be_leaf_ub_var_imm(a0, a1)
        if (vi is None):
            return st
        elif (al_equal(tail(vi), 7) and al_equal(kt.get(head(vi)), 5)):
            return [fv, fxv, kt, kh, map_put(kc, d0, 5), kb, fs, map_put(dd, d0, True), od, al, sf]
        elif (al_equal(tail(vi), 7) and al_equal(kt.get(head(vi)), 0)):
            return [fv, fxv, kt, kh, map_put(kc, d0, 0), kb, fs, dd, map_put(od, d0, True), al, sf]
        elif (al_equal(tail(vi), 248) and (head(vi) in kh)):
            return [fv, fxv, kt, kh, map_put(kc, d0, 216), kb, fs, map_put(dd, d0, True), od, al, sf]
        else:
            return st
    elif ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and al_truthy(d0)):
        vi = xa_be_leaf_ub_var_imm(a0, a1)
        if (al_truthy(vi) and (head(vi) in kc)):
            eqp = al_equal(kc.get(head(vi)), tail(vi))
            bv = (eqp if al_equal(op, "l.eq") else al_bool((not al_truthy(eqp))))
            kb1 = map_put(kb, d0, (sym("true") if al_truthy(bv) else sym("false")))
            if (head(vi) in dd):
                return [fv, fxv, kt, kh, kc, kb1, fs, map_put(dd, d0, True), od, al, sf]
            else:
                return [fv, fxv, kt, kh, kc, kb1, fs, dd, map_put(od, d0, True), al, sf]
        else:
            return st
    elif (al_equal(op, "l.alloc") and
        al_truthy(d0) and
        al_truthy(xa_be_leaf_op_immi_p(a0, 16)) and
        al_truthy(xa_be_leaf_op_immi_p(a1, 4312))):
        return [
            fv,
            fxv,
            kt,
            kh,
            kc,
            kb,
            fs,
            map_put(dd, d0, True),
            od,
            map_put(al, d0, [sym("alloc"), bid, None]),
            sf
        ]
    elif al_equal(op, "l.store"):
        a2 = (nth(2, args) if (xa_list_len(args) >= 4) else None)
        a3 = (nth(3, args) if (xa_list_len(args) >= 4) else None)
        p = (nth(1, a1) if al_truthy(xa_be_leaf_op_var_p(a1)) else None)
        ae = (al.get(p) if (al_truthy(p) and (p in al)) else None)
        if ((dsts is None) and
            al_truthy(xa_be_leaf_op_ty_p(a0, "f64")) and
            al_truthy(ae) and
            al_eq(nth(0, ae), sym("alloc")) and
            al_equal(nth(1, ae), bid) and
            al_truthy(xa_be_leaf_op_immi_p(a2, 8)) and
            al_truthy(xa_be_leaf_op_var_p(a3))):
            return [
                fv,
                fxv,
                kt,
                kh,
                kc,
                kb,
                fs,
                dd,
                od,
                map_put(al, p, [sym("stored"), bid, xa_be_leaf_ub_resolve(nth(1, a3), fs, 32)]),
                sf
            ]
        else:
            return sym("fail")
    elif al_equal(op, "l.tag"):
        p = (nth(1, a0) if al_truthy(xa_be_leaf_op_var_p(a0)) else None)
        ae = (al.get(p) if (al_truthy(p) and (p in al)) else None)
        if (al_truthy(d0) and
            al_truthy(ae) and
            al_eq(nth(0, ae), sym("stored")) and
            al_equal(nth(1, ae), bid) and
            al_truthy(xa_be_leaf_op_immi_p(a1, 5))):
            return [
                map_put(fv, d0, nth(2, ae)),
                fxv,
                kt,
                kh,
                kc,
                kb,
                fs,
                map_put(dd, d0, True),
                od,
                map_put(al, p, [sym("tagged"), bid, nth(2, ae)]),
                sf
            ]
        else:
            return sym("fail")
    elif al_equal(op, "call.rt"):
        if (al_truthy(d0) and
            al_num_eq(xa_list_len(args), 2) and
            pairp(a0) and
            al_eq(head(a0), sym("imm-sym")) and
            al_equal(str(nth(1, a0)), "rt_f64_box") and
            al_truthy(xa_be_leaf_op_var_p(a1))):
            return [
                map_put(fv, d0, xa_be_leaf_ub_resolve(nth(1, a1), fs, 32)),
                fxv,
                kt,
                kh,
                kc,
                kb,
                fs,
                map_put(dd, d0, True),
                od,
                al,
                sf
            ]
        else:
            return sym("fail")
    elif (al_equal(op, "l.select") and
        al_truthy(d0) and
        al_num_eq(xa_list_len(args), 3) and
        al_truthy(xa_be_leaf_op_var_p(a1)) and
        al_truthy(xa_be_leaf_op_var_p(nth(2, args))) and
        (nth(1, a1) in fv) and
        (nth(1, nth(2, args)) in fv)):
        fa = xa_be_leaf_ub_resolve(fv.get(nth(1, a1)), fs, 32)
        fb = xa_be_leaf_ub_resolve(fv.get(nth(1, nth(2, args))), fs, 32)
        return [map_put(fv, d0, d0), fxv, kt, kh, kc, kb, fs, dd, od, al, map_put(sf, d0, [a0, fa, fb])]
    elif al_truthy(xa_be_leaf_ub_op_ok_p(op)):
        return st
    else:
        return sym("fail")

# Scan all instructions `insts[i..n)` of block `bid`, threading unboxing state `st`.
def xa_be_leaf_ub_scan_insts(insts, i, n, bid, st):
    if (al_eq(st, sym("fail")) or (i >= n)):
        return st
    else:
        return xa_be_leaf_ub_scan_insts(insts, al_wrap((i + 1)), n, bid, xa_be_leaf_ub_scan_inst(xa_air_v_inst_at(insts, i), bid, st))

# BFS over reachable blocks starting from worklist `wl`, folding proven-constant `br` terminators to `jump`.
# Returns `(vis folded st)` or `'fail` when a reachable block traps, jumps to entry, or fails instruction checks.
def xa_be_leaf_ub_scan_blks(blks, bidx, entry, wl, vis, folded, st):
    if (wl is None):
        return [vis, folded, st]
    else:
        bi = head(wl)
        if (bi in vis):
            return xa_be_leaf_ub_scan_blks(blks, bidx, entry, tail(wl), vis, folded, st)
        else:
            blk = xa_air_v_blk_at(blks, bi)
            insts = xa_air_blk_insts(blk)
            st1 = xa_be_leaf_ub_scan_insts(insts, 0, xa_air_v_ninsts(insts), bi, st)
            if al_eq(st1, sym("fail")):
                return sym("fail")
            else:
                tm = xa_air_blk_term(blk)
                top = str(xa_air_term_op(tm))
                targs = xa_air_term_args(tm)
                vis1 = map_put(vis, bi, True)
                if (al_equal(top, "ret") and al_num_eq(xa_list_len(targs), 1)):
                    return xa_be_leaf_ub_scan_blks(blks, bidx, entry, tail(wl), vis1, folded, st1)
                elif (al_equal(top, "jump") and
                    al_num_eq(xa_list_len(targs), 1) and
                    al_truthy(xa_be_x64_leaf_bref_p(head(targs))) and
                    (not al_equal(nth(1, head(targs)), entry)) and
                    (nth(1, head(targs)) in bidx)):
                    return xa_be_leaf_ub_scan_blks(blks, bidx, entry, cons(bidx.get(nth(1, head(targs))), tail(wl)), vis1, folded, st1)
                elif (al_equal(top, "br") and
                    al_num_eq(xa_list_len(targs), 3) and
                    al_truthy(xa_be_leaf_op_var_p(head(targs))) and
                    al_truthy(xa_be_x64_leaf_bref_p(nth(1, targs))) and
                    al_truthy(xa_be_x64_leaf_bref_p(nth(2, targs)))):
                    cv = (al_at(st1, 5)).get(nth(1, head(targs)))
                    rt = nth(1, targs)
                    rf = nth(2, targs)
                    if al_eq(cv, sym("true")):
                        if (al_equal(nth(1, rt), entry) or (not (nth(1, rt) in bidx))):
                            return sym("fail")
                        else:
                            return xa_be_leaf_ub_scan_blks(blks, bidx, entry, cons(bidx.get(nth(1, rt)), tail(wl)), vis1, map_put(folded, bi, xa_air_mk_term("jump", [rt], xa_air_term_src(tm), xa_air_term_attrs(tm))), st1)
                    elif al_eq(cv, sym("false")):
                        if (al_equal(nth(1, rf), entry) or (not (nth(1, rf) in bidx))):
                            return sym("fail")
                        else:
                            return xa_be_leaf_ub_scan_blks(blks, bidx, entry, cons(bidx.get(nth(1, rf)), tail(wl)), vis1, map_put(folded, bi, xa_air_mk_term("jump", [rf], xa_air_term_src(tm), xa_air_term_attrs(tm))), st1)
                    elif (al_equal(nth(1, rt), entry) or
                        al_equal(nth(1, rf), entry) or
                        (not (nth(1, rt) in bidx)) or
                        (not (nth(1, rf) in bidx))):
                        return sym("fail")
                    else:
                        return xa_be_leaf_ub_scan_blks(blks, bidx, entry, cons(bidx.get(nth(1, rt)), cons(bidx.get(nth(1, rf)), tail(wl))), vis1, folded, st1)
                else:
                    return sym("fail")

# Verify that every recognized `l.alloc` candidate in `al` reached its `'tagged` state.
def xa_be_leaf_ub_allocs_ok_p(ks, al):
    if (ks is None):
        return True
    elif al_eq(nth(0, al.get(head(ks))), sym("tagged")):
        return xa_be_leaf_ub_allocs_ok_p(tail(ks), al)
    else:
        return None

# Collect non-entry reachable block parameters and incoming edges `(target . args)` from folded terminators.
def xa_be_leaf_ub_edges(blks, b, nb, vis, folded, edges, bpm, pns):
    if (b >= nb):
        return [edges, bpm, pns]
    elif (not (b in vis)):
        return xa_be_leaf_ub_edges(blks, al_wrap((b + 1)), nb, vis, folded, edges, bpm, pns)
    else:
        blk = xa_air_v_blk_at(blks, b)
        bps = (None if al_num_eq(b, 0) else xa_air_blk_params(blk))
        bnames = xa_be_x64_leaf_names(bps, None)
        bpm1 = (bpm if al_num_eq(b, 0) else map_put(bpm, xa_air_blk_name(blk), bnames))
        pns1 = xa_rev_prepend(bnames, pns)
        tm = (folded.get(b) if (b in folded) else xa_air_blk_term(blk))
        top = str(xa_air_term_op(tm))
        ta = xa_air_term_args(tm)
        e1 = (cons(cons(nth(1, head(ta)), nth(2, head(ta))), edges) if al_equal(top, "jump") else (cons(
            cons(nth(1, nth(1, ta)), nth(2, nth(1, ta))),
            cons(cons(nth(1, nth(2, ta)), nth(2, nth(2, ta))), edges)
        ) if al_equal(top, "br") else edges))
        return xa_be_leaf_ub_edges(blks, al_wrap((b + 1)), nb, vis, folded, e1, bpm1, pns1)

# Promote non-entry reachable `val` block parameters whose every incoming edge passes an `f64-val`, returning
# `(f64-val-updated . f64-bparams-map)` or `'fail` on edge mismatch.
def xa_be_leaf_ub_bparams(blks, nb, vis, folded, fv0):
    er = xa_be_leaf_ub_edges(blks, 0, nb, vis, folded, None, {}, None)
    srcs = xa_be_x64_leaf_edge_srcs(nth(0, er), nth(1, er), {})
    if al_eq(srcs, sym("fail")):
        return sym("fail")
    else:
        rules = xa_be_x64_leaf_bparam_rules(nth(2, er), srcs, None)
        seed = xa_be_x64_leaf_fm_init(rules, fv0)
        fm = xa_be_x64_leaf_fm_fix(rules, seed, al_wrap((xa_list_len(rules) + 1)))
        if al_eq(fm, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_ub_bparam_collect(nth(2, er), fm, fv0, {})

# Add surviving promoted `f64` block parameters from `pns` into `(fv . fbp)`.
def xa_be_leaf_ub_bparam_collect(pns, fm, fv, fbp):
    if (pns is None):
        return cons(fv, fbp)
    else:
        p = head(pns)
        if ((not (fm.get(p) is None)) and (not (p in fv))):
            return xa_be_leaf_ub_bparam_collect(tail(pns), fm, map_put(fv, p, p), map_put(fbp, p, True))
        else:
            return xa_be_leaf_ub_bparam_collect(tail(pns), fm, fv, fbp)

# Rewrite a single AIR operand, substituting `(var v)` through `fs` (and `fv` when `unbox-p` is true).
def xa_be_leaf_ub_rw_op(o, fv, fs, unbox_p):
    if al_truthy(xa_be_leaf_op_var_p(o)):
        v = nth(1, o)
        v1 = (fv.get(v) if (al_truthy(unbox_p) and (v in fv)) else v)
        return [sym("var"), xa_be_leaf_ub_resolve(v1, fs, 32)]
    else:
        return o

# Rewrite an instruction's operand list through `fs`.
def xa_be_leaf_ub_rw_ops(os, fv, fs, acc):
    if (os is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_rw_ops(tail(os), fv, fs, cons(xa_be_leaf_ub_rw_op(head(os), fv, fs, None), acc))

# Rewrite edge argument operands against target block parameter names `pns`, unboxing promoted `f64` params.
def xa_be_leaf_ub_rw_eargs(pns, args, fv, fs, fbp, acc):
    if ((pns is None) or (args is None)):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_rw_eargs(tail(pns), tail(args), fv, fs, fbp, cons(xa_be_leaf_ub_rw_op(head(args), fv, fs, al_bool((head(pns) in fbp))), acc))

# Rewrite a block reference `(blk-ref name args)`.
def xa_be_leaf_ub_rw_bref(br, bpm, fv, fs, fbp):
    bn = nth(1, br)
    return [sym("blk-ref"), bn, xa_be_leaf_ub_rw_eargs(bpm.get(bn), nth(2, br), fv, fs, fbp, None)]

# Rewrite one block's terminator, unboxing `ret` operands when `ret-f64-p` is set.
def xa_be_leaf_ub_rw_term(tm, bpm, fv, fs, fbp, ret_f64_p):
    top = str(xa_air_term_op(tm))
    ta = xa_air_term_args(tm)
    if al_equal(top, "ret"):
        return xa_air_mk_term(
            "ret",
            [xa_be_leaf_ub_rw_op(head(ta), fv, fs, ret_f64_p)],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    elif al_equal(top, "jump"):
        return xa_air_mk_term(
            "jump",
            [xa_be_leaf_ub_rw_bref(head(ta), bpm, fv, fs, fbp)],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    elif al_equal(top, "br"):
        return xa_air_mk_term(
            "br",
            [
                xa_be_leaf_ub_rw_op(head(ta), fv, fs, None),
                xa_be_leaf_ub_rw_bref(nth(1, ta), bpm, fv, fs, fbp),
                xa_be_leaf_ub_rw_bref(nth(2, ta), bpm, fv, fs, fbp)
            ],
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    else:
        return tm

# Rewrite parameter list `ps`, changing parameter types to `"f64"` for every name in `fmap`.
def xa_be_leaf_ub_rw_params(ps, fmap, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        return xa_be_leaf_ub_rw_params(tail(ps), fmap, cons(([pn, "f64", None] if (pn in fmap) else [pn, xa_air_v_param_type(p), None]), acc))

# Rewrite block instructions `insts[i..n)`, dropping unboxed/boxed/guard defs and rewriting `select-f64`.
def xa_be_leaf_ub_rw_insts(insts, i, n, dd, sf, fv, fs, al, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        args = xa_air_inst_args(ins)
        if (al_truthy(d0) and (d0 in dd)):
            return xa_be_leaf_ub_rw_insts(insts, al_wrap((i + 1)), n, dd, sf, fv, fs, al, acc)
        elif (al_equal(op, "l.store") and
            (xa_list_len(args) >= 4) and
            al_truthy(xa_be_leaf_op_var_p(nth(1, args))) and
            (nth(1, nth(1, args)) in al)):
            return xa_be_leaf_ub_rw_insts(insts, al_wrap((i + 1)), n, dd, sf, fv, fs, al, acc)
        elif (al_truthy(d0) and (d0 in sf)):
            se = sf.get(d0)
            return xa_be_leaf_ub_rw_insts(insts, al_wrap((i + 1)), n, dd, sf, fv, fs, al, cons(
                xa_air_mk_inst(
                    [[d0, "f64"]],
                    "l.select",
                    [
                        xa_be_leaf_ub_rw_op(nth(0, se), fv, fs, None),
                        [sym("var"), xa_be_leaf_ub_resolve(nth(1, se), fs, 32)],
                        [sym("var"), xa_be_leaf_ub_resolve(nth(2, se), fs, 32)]
                    ],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ))
        else:
            return xa_be_leaf_ub_rw_insts(insts, al_wrap((i + 1)), n, dd, sf, fv, fs, al, cons(
                xa_air_mk_inst(
                    dsts,
                    op,
                    xa_be_leaf_ub_rw_ops(args, fv, fs, None),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ))

# Rewrite all reachable blocks `b..nb-1` into a list of clean AIR-L blocks.
def xa_be_leaf_ub_rw_blks(blks, b, nb, vis, folded, bpm, fp, fbp, fv, fs, dd, sf, al, ret_f64_p, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    elif (not (b in vis)):
        return xa_be_leaf_ub_rw_blks(blks, al_wrap((b + 1)), nb, vis, folded, bpm, fp, fbp, fv, fs, dd, sf, al, ret_f64_p, acc)
    else:
        blk = xa_air_v_blk_at(blks, b)
        tm0 = (folded.get(b) if (b in folded) else xa_air_blk_term(blk))
        bps = xa_be_leaf_ub_rw_params(xa_air_blk_params(blk), (fp if al_num_eq(b, 0) else fbp), None)
        insts = xa_be_leaf_ub_rw_insts(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)), dd, sf, fv, fs, al, None)
        tm = xa_be_leaf_ub_rw_term(tm0, bpm, fv, fs, fbp, ret_f64_p)
        return xa_be_leaf_ub_rw_blks(blks, al_wrap((b + 1)), nb, vis, folded, bpm, fp, fbp, fv, fs, dd, sf, al, ret_f64_p, cons(xa_air_mk_blk(-1, xa_air_blk_name(blk), bps, insts, tm, None), acc))

# Check that two AIR parameter lists match in length, SSA names, and declared types.
def xa_be_leaf_ub_params_match_p(ps1, ps2):
    if ((ps1 is None) and (ps2 is None)):
        return True
    elif ((ps1 is None) or (ps2 is None)):
        return None
    elif (al_equal(xa_air_v_param_name(head(ps1)), xa_air_v_param_name(head(ps2))) and
        al_equal(str(xa_air_v_param_type(head(ps1))), str(xa_air_v_param_type(head(ps2))))):
        return xa_be_leaf_ub_params_match_p(tail(ps1), tail(ps2))
    else:
        return None

# Check that rewritten entry AIR params `fps` match FFI `params` (`"f64"` iff FFI `"f64"`, else `"val"`).
def xa_be_leaf_ub_params_ffi_ok_p(fps, params):
    if ((fps is None) and (params is None)):
        return True
    elif ((fps is None) or (params is None)):
        return None
    elif al_truthy((
        lambda want:
            al_equal(str(xa_air_v_param_type(head(fps))), want)
    )(("f64" if al_equal(xa_be_x64_param_fty(head(params)), "f64") else "val"))):
        return xa_be_leaf_ub_params_ffi_ok_p(tail(fps), tail(params))
    else:
        return None

# Add block parameter or instruction destination SSA names to `vt` (`name -> 'f64 | 'non-f64`), rejecting dupes/`f32`.
def xa_be_leaf_ub_add_vtype(ps, vt):
    if (ps is None):
        return vt
    else:
        nm = xa_air_v_dst_name(head(ps))
        ty = str(xa_air_v_dst_type(head(ps)))
        if ((nm is None) or (nm in vt) or al_equal(ty, "f32")):
            return sym("fail")
        else:
            return xa_be_leaf_ub_add_vtype(tail(ps), map_put(vt, nm, (sym("f64") if al_equal(ty, "f64") else sym("non-f64"))))

# Collect `'f64 | 'non-f64` kinds for block parameter list `ps` in order.
def xa_be_leaf_ub_param_kinds(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_param_kinds(tail(ps), cons((sym("f64") if al_equal(str(xa_air_v_param_type(head(ps))), "f64") else sym("non-f64")), acc))

# Collect exact AIR type strings for block parameter list `ps` in order.
def xa_be_leaf_ub_param_tys(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_param_tys(tail(ps), cons(str(xa_air_v_param_type(head(ps))), acc))

# Record all single-dst instruction outputs of `insts[i..n)` into `vt`, failing on multi-dst/0-dst/duplicates.
def xa_be_leaf_ub_vt_insts(insts, i, n, vt):
    if (i >= n):
        return vt
    else:
        dsts = xa_air_inst_dsts(xa_air_v_inst_at(insts, i))
        vt1 = (xa_be_leaf_ub_add_vtype(dsts, vt) if (pairp(dsts) and (tail(dsts) is None)) else sym("fail"))
        if al_eq(vt1, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_ub_vt_insts(insts, al_wrap((i + 1)), n, vt1)

# Build `(vtype bpt bpty)` from every block param and instruction dst of rewritten `lfn`, or `'fail`.
def xa_be_leaf_ub_build_vt(blks, b, nb, entry, vt, bpt, bpty):
    if (b >= nb):
        return [vt, bpt, bpty]
    else:
        blk = xa_air_v_blk_at(blks, b)
        bnm = xa_air_blk_name(blk)
        bps = xa_air_blk_params(blk)
        dup = (al_bool((b > 0)) and (al_bool((bnm in bpt)) or al_equal(bnm, entry)))
        vt1 = (sym("fail") if al_truthy(dup) else xa_be_leaf_ub_add_vtype(bps, vt))
        insts = xa_air_blk_insts(blk)
        vt2 = (
            sym("fail")
            if al_eq(vt1, sym("fail"))
            else xa_be_leaf_ub_vt_insts(insts, 0, xa_air_v_ninsts(insts), vt1)
        )
        if al_eq(vt2, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_ub_build_vt(blks, al_wrap((b + 1)), nb, entry, vt2, (bpt if al_num_eq(b, 0) else map_put(bpt, bnm, xa_be_leaf_ub_param_kinds(bps, None))), (bpty if al_num_eq(b, 0) else map_put(bpty, bnm, xa_be_leaf_ub_param_tys(bps, None))))

# Classify AIR operand `o` via `vt` as `'f64`, `'non-f64`, `'meta`, or `'bad` (undefined var or disallowed literal).
def xa_be_leaf_ub_op_kind(o, vt):
    if (not pairp(o)):
        return sym("bad")
    else:
        tag = head(o)
        if al_eq(tag, sym("var")):
            if (pairp(tail(o)) and stringp(nth(1, o)) and (nth(1, o) in vt)):
                return vt.get(nth(1, o))
            else:
                return sym("bad")
        elif al_eq(tag, sym("imm-f")):
            return sym("f64")
        elif (al_eq(tag, sym("imm-i")) or al_eq(tag, sym("imm-nil")) or al_eq(tag, sym("imm-t"))):
            return sym("non-f64")
        elif (al_eq(tag, sym("imm-type")) or al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-fact"))):
            return sym("meta")
        else:
            return sym("bad")

# Return the exact AIR type string of operand `o` from `valtbl`, or `""` when unknown.
def xa_be_leaf_ub_op_ty_str(o, valtbl):
    ty = xa_air_v_op_type(o, valtbl)
    if (ty is None):
        return ""
    else:
        return str(ty)

# Verify that every operand in `os` is `'non-f64` with a raw integer (or optionally `ptr`) AIR type.
def xa_be_leaf_ub_all_raw_int_p(os, vt, valtbl, allow_ptr_p):
    if (os is None):
        return True
    elif (al_eq(xa_be_leaf_ub_op_kind(head(os), vt), sym("non-f64")) and
        al_truthy((
            lambda ty:
                al_or(
                    xa_air_v_raw_int_type_p(ty),
                    lambda: (al_equal(ty, "ptr") if al_truthy(allow_ptr_p) else None)
                )
        )(xa_be_leaf_ub_op_ty_str(head(os), valtbl)))):
        return xa_be_leaf_ub_all_raw_int_p(tail(os), vt, valtbl, allow_ptr_p)
    else:
        return None

# Verify exact arity and `'f64`/exact-type parity of edge arguments `args` against target param kinds `ks` and `tys`.
def xa_be_leaf_ub_eargs_ok_p(args, ks, tys, vt, valtbl):
    if ((args is None) and (ks is None) and (tys is None)):
        return True
    elif ((args is None) or (ks is None) or (tys is None)):
        return None
    elif (al_eq(xa_be_leaf_ub_op_kind(head(args), vt), head(ks)) and
        al_equal(xa_be_leaf_ub_op_ty_str(head(args), valtbl), head(tys))):
        return xa_be_leaf_ub_eargs_ok_p(tail(args), tail(ks), tail(tys), vt, valtbl)
    else:
        return None

# Verify one block-ref terminator edge `(blk-ref tgt args)` against target block parameter signatures.
def xa_be_leaf_ub_edge_ok_p(br, entry, bpt, bpty, vt, valtbl):
    return (
        (
            lambda tgt:
                (
                    (
                        xa_be_leaf_ub_eargs_ok_p(nth(2, br), bpt.get(tgt), bpty.get(tgt), vt, valtbl)
                        if (tgt in bpt)
                        else None
                    )
                    if (not al_equal(tgt, entry))
                    else None
                )
        )(nth(1, br))
        if al_truthy(xa_be_x64_leaf_bref_p(br))
        else None
    )

# Strictly type-check one rewritten leaf instruction (destination + every operand) against `vt` and `valtbl`.
def xa_be_leaf_ub_v_inst_p(ins, vt, valtbl):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    nargs = xa_list_len(args)
    dsts = xa_air_inst_dsts(ins)
    dty = (str(xa_air_v_dst_type(head(dsts))) if (pairp(dsts) and (tail(dsts) is None)) else "")
    a0 = (head(args) if pairp(args) else None)
    a1 = (nth(1, args) if (nargs >= 2) else None)
    return (
        (
            ((
                al_equal(dty, "val") and
                (
                    al_bool(al_num_eq(nargs, 1)) and
                    (
                        pairp(a0) and
                        (
                            al_eq(head(a0), sym("imm-i")) or
                            (al_eq(head(a0), sym("imm-nil")) or al_eq(head(a0), sym("imm-t")))
                        )
                    )
                )
            ) if al_equal(op, "h.const") else ((
                al_equal(dty, "val") and
                (
                    al_bool(al_num_eq(nargs, 2)) and
                    (
                        al_eq(xa_be_leaf_ub_op_kind(a0, vt), sym("non-f64")) and
                        (
                            al_equal(xa_be_leaf_ub_op_ty_str(a0, valtbl), "val") and
                            (pairp(a1) and al_eq(head(a1), sym("imm-fact")))
                        )
                    )
                )
            ) if al_equal(op, "h.refine") else ((
                al_equal(dty, "i64") and
                (
                    al_bool(al_num_eq(nargs, 1)) and
                    (
                        al_eq(xa_be_leaf_ub_op_kind(a0, vt), sym("non-f64")) and
                        al_equal(xa_be_leaf_ub_op_ty_str(a0, valtbl), "val")
                    )
                )
            ) if al_equal(op, "l.val.bits") else ((
                al_equal(dty, "val") and
                (
                    al_bool(al_num_eq(nargs, 1)) and
                    (
                        al_eq(xa_be_leaf_ub_op_kind(a0, vt), sym("non-f64")) and
                        al_equal(xa_be_leaf_ub_op_ty_str(a0, valtbl), "i64")
                    )
                )
            ) if al_equal(op, "l.fix.word") else ((
                (
                    (
                        (
                            (
                                lambda a2, wk:
                                    (
                                        al_eq(xa_be_leaf_ub_op_kind(a1, vt), wk) and
                                        (
                                            al_eq(xa_be_leaf_ub_op_kind(a2, vt), wk) and
                                            (
                                                al_equal(xa_be_leaf_ub_op_ty_str(a1, valtbl), dty) and
                                                al_equal(xa_be_leaf_ub_op_ty_str(a2, valtbl), dty)
                                            )
                                        )
                                    )
                            )(nth(2, args), (sym("f64") if al_equal(dty, "f64") else sym("non-f64")))
                            if al_equal(xa_be_leaf_ub_op_ty_str(a0, valtbl), "b1")
                            else None
                        )
                        if al_eq(xa_be_leaf_ub_op_kind(a0, vt), sym("non-f64"))
                        else None
                    )
                    if (not al_equal(dty, "f32"))
                    else None
                )
                if al_num_eq(nargs, 3)
                else None
            ) if al_equal(op, "l.select") else ((
                al_equal(dty, "f64") and
                (
                    al_bool(al_num_eq(nargs, 2)) and
                    (
                        al_eq(xa_be_leaf_ub_op_kind(a0, vt), sym("f64")) and
                        (
                            al_eq(xa_be_leaf_ub_op_kind(a1, vt), sym("f64")) and
                            (
                                al_equal(xa_be_leaf_ub_op_ty_str(a0, valtbl), "f64") and
                                al_equal(xa_be_leaf_ub_op_ty_str(a1, valtbl), "f64")
                            )
                        )
                    )
                )
            ) if al_truthy(xa_be_x64_leaf_in_p(op, ["l.fadd", "l.fsub", "l.fmul", "l.fdiv", "l.fmin", "l.fmax"])) else ((
                al_equal(dty, "f64") and
                (
                    al_bool(al_num_eq(nargs, 1)) and
                    (
                        al_eq(xa_be_leaf_ub_op_kind(a0, vt), sym("f64")) and
                        al_equal(xa_be_leaf_ub_op_ty_str(a0, valtbl), "f64")
                    )
                )
            ) if al_equal(op, "l.fsqrt") else ((
                lambda rem:
                    (
                        al_equal(dty, "b1") and
                        (
                            al_bool(al_num_eq(xa_list_len(rem), 2)) and
                            (
                                al_eq(xa_be_leaf_ub_op_kind(nth(0, rem), vt), sym("f64")) and
                                (
                                    al_eq(xa_be_leaf_ub_op_kind(nth(1, rem), vt), sym("f64")) and
                                    (
                                        al_equal(xa_be_leaf_ub_op_ty_str(nth(0, rem), valtbl), "f64") and
                                        al_equal(xa_be_leaf_ub_op_ty_str(nth(1, rem), valtbl), "f64")
                                    )
                                )
                            )
                        )
                    )
            )((tail(args) if (pairp(args) and al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))) else args)) if al_equal(op, "l.fcmp") else ((
                al_equal(dty, "f64") and
                (
                    al_bool(al_num_eq(nargs, 1)) and
                    (
                        al_eq(xa_be_leaf_ub_op_kind(a0, vt), sym("non-f64")) and
                        al_equal(xa_be_leaf_ub_op_ty_str(a0, valtbl), "i64")
                    )
                )
            ) if al_equal(op, "l.cvt.f64.i64") else ((
                (
                    (
                        (
                            lambda k1, t1:
                                (
                                    (al_eq(k1, sym("f64")) or al_eq(k1, sym("non-f64"))) and
                                    (al_equal(t1, "f64") or al_equal(t1, "i64"))
                                )
                        )(xa_be_leaf_ub_op_kind(a1, vt), xa_be_leaf_ub_op_ty_str(a1, valtbl))
                        if al_truthy(xa_be_leaf_op_ty_p(a0, dty))
                        else None
                    )
                    if al_num_eq(nargs, 2)
                    else None
                )
                if (al_equal(dty, "f64") or al_equal(dty, "i64"))
                else None
            ) if al_equal(op, "l.bitcast") else ((
                lambda has_ty:
                    (
                        lambda src:
                            (
                                lambda st:
                                    (
                                        (
                                            (
                                                al_or(xa_air_v_raw_int_type_p(st), lambda: (al_equal(op, "l.zext") and al_equal(st, "b1")))
                                                if al_eq(xa_be_leaf_ub_op_kind(src, vt), sym("non-f64"))
                                                else None
                                            )
                                            if al_truthy((
                                                (xa_be_leaf_op_ty_p(a0, dty) if al_num_eq(nargs, 2) else None)
                                                if al_truthy(has_ty)
                                                else al_bool(al_num_eq(nargs, 1))
                                            ))
                                            else None
                                        )
                                        if al_truthy(xa_air_v_raw_int_type_p(dty))
                                        else None
                                    )
                            )(xa_be_leaf_ub_op_ty_str(src, valtbl))
                    )((a1 if al_truthy(has_ty) else a0))
            )((pairp(args) and al_eq(xa_air_v_op_tag(a0), sym("imm-type")))) if al_truthy(xa_be_x64_leaf_in_p(op, ["l.zext", "l.sext", "l.trunc"])) else ((
                (xa_be_leaf_ub_all_raw_int_p(args, vt, valtbl, True) if al_num_eq(nargs, 2) else None)
                if al_equal(dty, "b1")
                else None
            ) if al_truthy(xa_be_x64_leaf_in_p(
                op,
                ["l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"]
            )) else (
                (xa_be_leaf_ub_all_raw_int_p(args, vt, valtbl, None) if (nargs >= 1) else None)
                if al_truthy(xa_air_v_raw_int_type_p(dty))
                else None
            )))))))))))))
            if (al_len(dty) > 0)
            else None
        )
        if al_truthy(xa_be_leaf_ub_op_ok_p(op))
        else None
    )

# Verify all instructions `i..n-1` of one rewritten leaf block, also collecting fixnum rules onto `rules`.
def xa_be_leaf_ub_v_insts(insts, i, n, vt, valtbl, rules):
    if (i >= n):
        return rules
    else:
        ins = xa_air_v_inst_at(insts, i)
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        if (not al_truthy(xa_be_leaf_ub_v_inst_p(ins, vt, valtbl))):
            return sym("fail")
        else:
            return xa_be_leaf_ub_v_insts(insts, al_wrap((i + 1)), n, vt, valtbl, xa_be_x64_leaf_inst_rule(str(xa_air_inst_op(ins)), xa_air_inst_args(ins), d0, rules))

# Independently verify every block, instruction, terminator, and edge of rewritten `lfn` against `vt`/`bpt`/`bpty`.
def xa_be_leaf_ub_verify_blks(blks, b, nb, entry, vt, bpt, bpty, valtbl, ret_air_ty, rules, edges, rets, bpm, pns):
    if (b >= nb):
        return [rules, edges, rets, bpm, pns]
    else:
        blk = xa_air_v_blk_at(blks, b)
        bps = (None if al_num_eq(b, 0) else xa_air_blk_params(blk))
        bnames = xa_be_x64_leaf_names(bps, None)
        bpm1 = (bpm if al_num_eq(b, 0) else map_put(bpm, xa_air_blk_name(blk), bnames))
        pns1 = xa_rev_prepend(bnames, pns)
        insts = xa_air_blk_insts(blk)
        r1 = xa_be_leaf_ub_v_insts(insts, 0, xa_air_v_ninsts(insts), vt, valtbl, rules)
        tm = xa_air_blk_term(blk)
        top = str(xa_air_term_op(tm))
        ta = xa_air_term_args(tm)
        ret_k = (sym("f64") if al_equal(ret_air_ty, "f64") else sym("non-f64"))
        if al_eq(r1, sym("fail")):
            return sym("fail")
        elif (al_equal(top, "ret") and
            al_num_eq(xa_list_len(ta), 1) and
            (al_truthy(xa_be_leaf_op_var_p(head(ta))) or
                (al_equal(ret_air_ty, "f64") and pairp(head(ta)) and al_eq(head(head(ta)), sym("imm-f")))) and
            al_eq(xa_be_leaf_ub_op_kind(head(ta), vt), ret_k) and
            al_equal(xa_be_leaf_ub_op_ty_str(head(ta), valtbl), ret_air_ty)):
            return xa_be_leaf_ub_verify_blks(blks, al_wrap((b + 1)), nb, entry, vt, bpt, bpty, valtbl, ret_air_ty, r1, edges, cons(head(ta), rets), bpm1, pns1)
        elif (al_equal(top, "jump") and
            al_num_eq(xa_list_len(ta), 1) and
            al_truthy(xa_be_leaf_ub_edge_ok_p(head(ta), entry, bpt, bpty, vt, valtbl))):
            return xa_be_leaf_ub_verify_blks(blks, al_wrap((b + 1)), nb, entry, vt, bpt, bpty, valtbl, ret_air_ty, r1, cons(cons(nth(1, head(ta)), nth(2, head(ta))), edges), rets, bpm1, pns1)
        elif (al_equal(top, "br") and
            al_num_eq(xa_list_len(ta), 3) and
            al_eq(xa_be_leaf_ub_op_kind(head(ta), vt), sym("non-f64")) and
            al_equal(xa_be_leaf_ub_op_ty_str(head(ta), valtbl), "b1") and
            al_truthy(xa_be_leaf_ub_edge_ok_p(nth(1, ta), entry, bpt, bpty, vt, valtbl)) and
            al_truthy(xa_be_leaf_ub_edge_ok_p(nth(2, ta), entry, bpt, bpty, vt, valtbl))):
            return xa_be_leaf_ub_verify_blks(blks, al_wrap((b + 1)), nb, entry, vt, bpt, bpty, valtbl, ret_air_ty, r1, cons(
                cons(nth(1, nth(1, ta)), nth(2, nth(1, ta))),
                cons(cons(nth(1, nth(2, ta)), nth(2, nth(2, ta))), edges)
            ), rets, bpm1, pns1)
        else:
            return sym("fail")

# Independently verify rewritten leaf AIR-L function `lfn` against FFI `params` and `ret-ty` (fail-closed on any type mismatch).
def xa_be_leaf_ub_verify_fn(lfn, params, ret_ty, ret_air_ty):
    blks = xa_air_fn_blocks(lfn)
    nb = xa_air_v_nblks(blks)
    valtbl = xa_air_fn_valtbl(lfn)
    fps = xa_air_fn_params(lfn)
    b0 = (xa_air_v_blk_at(blks, 0) if (nb > 0) else None)
    vtr = (
        sym("fail")
        if ((b0 is None) or
            (not al_truthy(xa_be_leaf_ub_params_match_p(fps, xa_air_blk_params(b0)))) or
            (not al_truthy(xa_be_leaf_ub_params_ffi_ok_p(fps, params))))
        else xa_be_leaf_ub_build_vt(blks, 0, nb, xa_air_blk_name(b0), {}, {}, {})
    )
    vr = (
        sym("fail")
        if al_eq(vtr, sym("fail"))
        else xa_be_leaf_ub_verify_blks(blks, 0, nb, xa_air_blk_name(b0), nth(0, vtr), nth(1, vtr), nth(2, vtr), valtbl, ret_air_ty, xa_be_x64_leaf_param_rules(fps, params, None), None, None, {}, None)
    )
    if (al_eq(vr, sym("fail")) or (nth(2, vr) is None)):
        return None
    else:
        srcs = xa_be_x64_leaf_edge_srcs(nth(1, vr), nth(3, vr), {})
        if al_eq(srcs, sym("fail")):
            return None
        elif (al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")):
            rules = xa_be_x64_leaf_bparam_rules(nth(4, vr), srcs, nth(0, vr))
            fm = xa_be_x64_leaf_fm_fix(rules, xa_be_x64_leaf_fm_init(rules, {}), al_wrap((xa_list_len(rules) + 1)))
            return (xa_be_x64_leaf_all_fix_p(nth(2, vr), fm) if (not al_eq(fm, sym("fail"))) else None)
        else:
            return True

# Check whether `ret` values across reachable blocks `vis` are all unboxed `f64` (for `void` returning `f64`).
def xa_be_leaf_ub_rets_f64_p(blks, b, nb, vis, fv):
    if (b >= nb):
        return True
    elif (not (b in vis)):
        return xa_be_leaf_ub_rets_f64_p(blks, al_wrap((b + 1)), nb, vis, fv)
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, b))
        if al_equal(str(xa_air_term_op(tm)), "ret"):
            a0 = head(xa_air_term_args(tm))
            return (
                (xa_be_leaf_ub_rets_f64_p(blks, al_wrap((b + 1)), nb, vis, fv) if (nth(1, a0) in fv) else None)
                if al_truthy(xa_be_leaf_op_var_p(a0))
                else None
            )
        else:
            return xa_be_leaf_ub_rets_f64_p(blks, al_wrap((b + 1)), nb, vis, fv)

# Unbox an `export-c` AIR-L function `fn` with scalar `f64`/int/bool FFI signature `(params, ret-ty)` into a pure
# register-only AIR-L leaf function (unboxed `f64` params/returns, dead entry guards folded, `f64` boxes eliminated),
# returning the rebuilt verified AIR-L function or `nil` when any proof obligation fails.
def xa_be_leaf_unbox_air(fn, params, ret_ty):
    fps = xa_air_fn_params(fn)
    rets = xa_air_fn_rets(fn)
    blks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blks)
    b0 = (xa_air_v_blk_at(blks, 0) if (nb > 0) else None)
    defs0 = xa_be_x64_leaf_add_defs(fps, {})
    ssa = (
        sym("fail")
        if ((b0 is None) or
            al_eq(defs0, sym("fail")) or
            (not al_truthy(xa_be_x64_leaf_all_val_p(fps))) or
            (not (pairp(rets) and (tail(rets) is None) and al_truthy(xa_air_v_type_is_p(head(rets), "val")))) or
            (not al_num_eq(xa_list_len(fps), xa_list_len(params))) or
            (not al_equal(xa_be_x64_leaf_names(xa_air_blk_params(b0), None), xa_be_x64_leaf_names(fps, None))))
        else xa_be_leaf_ub_chk_ssa(blks, 0, nb, xa_air_blk_name(b0), defs0, {})
    )
    if al_eq(ssa, sym("fail")):
        return None
    else:
        sd = xa_be_leaf_ub_seed(fps, params, {}, {}, {})
        st0 = [nth(0, sd), nth(1, sd), {}, {}, {}, {}, {}, {}, {}, {}, {}]
        sc = xa_be_leaf_ub_scan_blks(blks, tail(ssa), xa_air_blk_name(b0), [0], {}, {}, st0)
        if al_eq(sc, sym("fail")):
            return None
        else:
            vis = nth(0, sc)
            folded = nth(1, sc)
            st1 = nth(2, sc)
            al = al_at(st1, 9)
            bp = (
                xa_be_leaf_ub_bparams(blks, nb, vis, folded, al_at(st1, 0))
                if al_truthy(xa_be_leaf_ub_allocs_ok_p(map_keys(al), al))
                else sym("fail")
            )
            if al_eq(bp, sym("fail")):
                return None
            else:
                fv = head(bp)
                fbp = tail(bp)
                er = xa_be_leaf_ub_edges(blks, 0, nb, vis, folded, None, {}, None)
                ret_f64_p = (
                    True
                    if al_equal(ret_ty, "f64")
                    else (xa_be_leaf_ub_rets_f64_p(blks, 0, nb, vis, fv) if al_equal(ret_ty, "void") else None)
                )
                ret_air_ty = ("f64" if al_truthy(ret_f64_p) else "val")
                nfps = xa_be_leaf_ub_rw_params(fps, nth(2, sd), None)
                nblks = xa_be_leaf_ub_rw_blks(blks, 0, nb, vis, folded, nth(1, er), nth(2, sd), fbp, fv, al_at(st1, 6), al_at(st1, 7), al_at(st1, 10), al, ret_f64_p, None)
                fn0 = xa_air_mk_fn(xa_air_fn_name(fn), nfps, [ret_air_ty], 0, 0, nblks, None, None, None, ["noguard"])
                lfn = xa_air_opt_rebuild_fn(fn0, nblks)
                if al_truthy(xa_be_leaf_ub_verify_fn(lfn, params, ret_ty, ret_air_ty)):
                    return lfn
                else:
                    return None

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
            elif (al_equal(fty, "u64") or al_equal(fty, "c-ptr")):
                __th_1 = acc
                __th_2 = cons([1, 0, reg], __th_1)
                __th_3 = cons([35, 0, 60], __th_2)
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
            elif (al_equal(fty, "u64") or al_equal(fty, "c-ptr")):
                a1 = cons([25, 11, 9], cons([35, 9, 60], cons([1, 9, reg], acc)))
                return xa_be_x64_leaf_chk_i64_or_loop(tail(params), al_wrap((gi + 1)), seen_i64, a1)
            else:
                return xa_be_x64_leaf_chk_i64_or_loop(tail(params), al_wrap((gi + 1)), seen_i64, acc)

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
            a1 = (cons([34, reg, 3], a0) if (al_equal(fty, "i64") or al_equal(fty, "int") or al_equal(fty, "u64") or al_equal(fty, "c-ptr")) else (cons([34, reg, 3], cons([145, 32, reg, reg], a0)) if al_equal(fty, "i32") else (cons([34, reg, 3], cons([56, reg, reg], a0)) if al_equal(fty, "u32") else ((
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
            )(a0) if al_equal(fty, "bool") else raise_err(("xa-be-x64-leaf-tag-args-td: unsupported type: " + fty))))))
            return xa_be_x64_leaf_tag_args_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), fi, win64_p, a1)

# Emit a target-aware x86-64 `--lib` leaf-entry trampoline (Linux SysV, Android `tc-r15`, or Win64 COFF).
# On Win64, the slow trampoline begins at non-dot local label `xa_lf_slow_<c-sym>` so `xa-obj-x64-collect-unwind`
# emits exact `.pdata`/`.xdata` SEH unwind info for the framed slow path while `c-sym` remains a frameless leaf.
# The SysV v2 slow arm (`gs:` or `tc-r15`) already clears ffi-last-err with balanced rt_lib_err_active accounting.
def xa_be_x64_leaf_emit_tramp_td(c_sym, alien_fn, params, ret_ty, on_err, clone, td):
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    tc_r15_p = (xa_tgt_tc_r15_p(td) if (not (td is None)) else None)
    l_slow = (("xa_lf_slow_" if al_truthy(win64_p) else ".Ltramp_slow_") + c_sym)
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
    g1 = cons([5, "ne", l_slow], xa_be_x64_leaf_chk_args_td(params, win64_p, g0))
    g2 = xa_be_x64_leaf_tag_args_td(params, 0, 0, 0, win64_p, g1)
    if al_equal(head(slow0), [0, c_sym]):
        return xa_rev_prepend(g2, xa_append_fast(clone, cons([0, l_slow], tail(slow0))))
    else:
        raise RuntimeError(("xa-be-x64-leaf-emit-tramp-td: general trampoline must start at its C symbol: " + c_sym))

# True when x86-64 MIR instruction `ins` unconditionally defines GPR `r` without reading `r` first.
def xa_be_x64_leaf_pure_def_p(ins, r):
    op = head(ins)
    if al_equal(op, 145):
        return (al_equal(nth(2, ins), r) and al_bool((not al_equal(nth(3, ins), r))))
    elif (not al_equal(nth(1, ins), r)):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(op, [4, 16, 80])):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(op, [1, 14, 56, 77])):
        return al_bool((not al_equal(nth(2, ins), r)))
    elif al_equal(op, 148):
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
            return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
        elif al_equal(head(head(xs)), 0):
            l = nth(1, head(xs))
            if (l in seen):
                return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
            else:
                return xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), rest), r, tails, map_put(seen, l, True))
        elif al_equal(head(head(xs)), 7):
            tgt = nth(1, head(xs))
            if (tgt in seen):
                return xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
            elif (tgt in tails):
                return xa_be_x64_leaf_r11_dead_wl(cons(tails.get(tgt), rest), r, tails, map_put(seen, tgt, True))
            else:
                return None
        elif al_equal(head(head(xs)), 5):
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
                elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(xa_list_len(as_), 2)):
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
            )(xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al), xa_be_leaf_ut_iv_op(nth(1, as_), rx, xlo, xhi, ivm, fdef, p_al)) if al_equal(op, "l.sub") else ((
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
            )(xa_air_v_op_arg1(nth(0, as_))) if (al_equal(op, "l.and") and al_equal(nth(1, as_), [sym("imm-i"), -8])) else None))))))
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

# local
def xa_be_leaf_ut_scan_clamps(insts, i, n, bdef, fdef, p_al, uc, aok):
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
            return xa_be_leaf_ut_scan_clamps(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, a2)
        else:
            return xa_be_leaf_ut_scan_clamps(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, aok)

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

# Collect Rule 6a + Rule 6b arith-ok vars across block `insts`.
# local
def xa_be_leaf_ut_blk_aok(insts, n, fdef, p_al, uc, aok):
    bdef = head(xa_be_leaf_ut_scan_insts(insts, 0, n, {}, {}))
    aok1 = xa_be_leaf_ut_scan_clamps(insts, 0, n, bdef, fdef, p_al, uc, aok)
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
def xa_be_leaf_ut_ord_aok(ord, blks, fdef, p_al, uc, aok):
    if (ord is None):
        return aok
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, head(ord)))
        return xa_be_leaf_ut_ord_aok(tail(ord), blks, fdef, p_al, uc, xa_be_leaf_ut_blk_aok(insts, al_len(insts), fdef, p_al, uc, aok))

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
            aok = xa_be_leaf_ut_ord_aok(ord, blks, head(sc), p_al, tail(sc), {})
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
                chk = xa_air_verify_mod_opts(xa_air_mk_mod("untag_chk", None, [fn1], ["privileged"]), True)
                if al_truthy(head(chk)):
                    return fn1
                else:
                    return None

# Try compiling an untagged x86-64 leaf clone (no `shl 3` on args, no `sar 3` on return); returns MIR or nil.
def xa_be_x64_leaf_untag_clone_try(d, flbl, idx, td):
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
            return xa_be_x64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, "void", None, td, True)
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

