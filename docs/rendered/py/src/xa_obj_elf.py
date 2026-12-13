# [Alien pure view (python) | 164 fns, 0 structs | 1 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Construct a unified relocatable object bundle consumed by ELF64 and Mach-O emitters.
def xa_obj_mk_bundle(arch, os, obj_fmt, lib_p, lib_pfx, minos, sdk, text_bytes, data_bytes, bss_size, text_relocs, data_relocs, local_defs, global_defs, ext_syms):
    return [
        arch,
        os,
        obj_fmt,
        lib_p,
        lib_pfx,
        minos,
        sdk,
        text_bytes,
        data_bytes,
        bss_size,
        text_relocs,
        data_relocs,
        local_defs,
        global_defs,
        ext_syms
    ]

# Accessors for ObjBundle fields (arch..ext-syms).
def xa_obj_b_arch(b):
    return nth(0, b)

# Return the OS name string ("linux", "darwin", "ios", "ios-sim") of an ObjBundle.
def xa_obj_b_os(b):
    return nth(1, b)

# Return the object format string ("elf64" or "macho64") of an ObjBundle.
def xa_obj_b_fmt(b):
    return nth(2, b)

# Return non-nil when the ObjBundle targets library mode (--lib).
def xa_obj_b_lib_p(b):
    return nth(3, b)

# Return the --lib-prefix string for lifecycle symbol exports.
def xa_obj_b_lib_pfx(b):
    return nth(4, b)

# Return the packed Apple minos version (major<<16 | minor<<8 | patch) or 0.
def xa_obj_b_minos(b):
    return nth(5, b)

# Return the packed Apple sdk version (major<<16 | minor<<8 | patch) or 0.
def xa_obj_b_sdk(b):
    return nth(6, b)

# Return the raw .text byte list/vector of an ObjBundle.
def xa_obj_b_text(b):
    return nth(7, b)

# Return the raw .data byte list/vector of an ObjBundle.
def xa_obj_b_data(b):
    return nth(8, b)

# Return the .bss byte size of an ObjBundle.
def xa_obj_b_bss(b):
    return nth(9, b)

# Return the list of text-section relocation descriptors.
def xa_obj_b_trelocs(b):
    return nth(10, b)

# Return the list of data-section 64-bit pointer relocation descriptors.
def xa_obj_b_drelocs(b):
    return nth(11, b)

# Return the list of local symbol definitions (required for every internal reloc target).
def xa_obj_b_locals(b):
    return nth(12, b)

# Return the list of global exported symbol definitions (unprefixed logical C names).
def xa_obj_b_globals(b):
    return nth(13, b)

# Return the deduplicated list of external undefined C symbol names (unprefixed).
def xa_obj_b_exts(b):
    return nth(14, b)

# Construct one .text relocation record: (off kind sym-kind sym-name addend next-off).
def xa_obj_mk_treloc(off, kind, sym_kind, sym_name, addend, next_off):
    return [off, kind, sym_kind, sym_name, addend, next_off]

# Return the byte offset inside .text of a text relocation record.
def xa_obj_tr_off(r):
    return head(r)

# Return the relocation kind symbol (x64-plt32, x64-pc32, a64-call26, a64-adrp, etc.).
def xa_obj_tr_kind(r):
    return head(tail(r))

# Return the target section/binding symbol (ext, text, data, bss).
def xa_obj_tr_skind(r):
    return head(tail(tail(r)))

# Return the logical target symbol name string.
def xa_obj_tr_sname(r):
    return head(tail(tail(tail(r))))

# Return the signed byte addend of a text relocation record.
def xa_obj_tr_addend(r):
    return head(tail(tail(tail(tail(r)))))

# Return the byte offset of the instruction immediately following this relocation.
def xa_obj_tr_nextoff(r):
    return head(tail(tail(tail(tail(tail(r))))))

# Construct one .data 64-bit pointer relocation record: (off sym-kind sym-name addend).
def xa_obj_mk_dreloc(off, sym_kind, sym_name, addend):
    return [off, sym_kind, sym_name, addend]

# Return the byte offset inside .data of a data relocation record.
def xa_obj_dr_off(r):
    return head(r)

# Return the target section/binding symbol (ext, text, data, bss).
def xa_obj_dr_skind(r):
    return head(tail(r))

# Return the logical target symbol name string.
def xa_obj_dr_sname(r):
    return head(tail(tail(r)))

# Return the signed byte addend of a data relocation record.
def xa_obj_dr_addend(r):
    return head(tail(tail(tail(r))))

# Construct one symbol definition record: (name sec off size kind).
def xa_obj_mk_sym(name, sec, off, size, kind):
    return [name, sec, off, size, kind]

# Return the symbol name string of a symbol definition record.
def xa_obj_sym_name(s):
    return head(s)

# Return the section symbol (text, data, bss) of a symbol definition record.
def xa_obj_sym_sec(s):
    return head(tail(s))

# Return the section-relative byte offset of a symbol definition record.
def xa_obj_sym_off(s):
    return head(tail(tail(s)))

# Return the byte size of a symbol definition record.
def xa_obj_sym_size(s):
    return head(tail(tail(tail(s))))

# Return the symbol kind (func or obj) of a symbol definition record.
def xa_obj_sym_kind(s):
    return head(tail(tail(tail(tail(s)))))

# Return the optional human-readable display name of a symbol definition record, falling back to its internal name.
def xa_obj_sym_display_name(s):
    t5 = tail(tail(tail(tail(tail(s)))))
    if pairp(t5):
        return head(t5)
    else:
        return head(s)

# Map a relocation target label to its object-file symbol name: numeric AIR block labels (catch-return handlers,
# jump-table arms) become local `.Lxa_blk_<n>` symbols, string labels keep their name.
def xa_obj_lbl_name(lbl):
    if stringp(lbl):
        return lbl
    else:
        return (".Lxa_blk_" + str(lbl))

# Return the section offset recorded for lbl in a label map whose values are offsets or (offset . extra) pairs.
def xa_obj_lbl_off(m, lbl):
    info = m.get(lbl)
    if pairp(info):
        return head(info)
    else:
        return info

# Add one local def for numeric block label nm (text if text-m holds it, else data) unless seen already.
def xa_obj_num_lbl_def(nm, text_m, data_m, seen, defs):
    if (nm in seen):
        return defs
    elif (nm in text_m):
        return cons(
            xa_obj_mk_sym(xa_obj_lbl_name(nm), sym("text"), xa_obj_lbl_off(text_m, nm), 0, sym("func")),
            defs
        )
    elif (nm in data_m):
        return cons(
            xa_obj_mk_sym(xa_obj_lbl_name(nm), sym("data"), xa_obj_lbl_off(data_m, nm), 0, sym("obj")),
            defs
        )
    else:
        raise RuntimeError(("xa-obj: relocation against undefined block label " + str(nm)))

# Rename numeric block-label targets of text relocations to `.Lxa_blk_<n>`, collecting one local def per label.
# Returns (renamed-relocs new-defs seen).
def xa_obj_map_num_trelocs(rels, text_m, data_m, seen, defs, acc):
    if (rels is None):
        return [reverse(acc), defs, seen]
    else:
        r = head(rels)
        nm = xa_obj_tr_sname(r)
        if stringp(nm):
            return xa_obj_map_num_trelocs(tail(rels), text_m, data_m, seen, defs, cons(r, acc))
        else:
            return xa_obj_map_num_trelocs(tail(rels), text_m, data_m, map_put(seen, nm, True), xa_obj_num_lbl_def(nm, text_m, data_m, seen, defs), cons(
                xa_obj_mk_treloc(xa_obj_tr_off(r), xa_obj_tr_kind(r), xa_obj_tr_skind(r), xa_obj_lbl_name(nm), xa_obj_tr_addend(r), xa_obj_tr_nextoff(r)),
                acc
            ))

# Data-relocation twin of xa-obj-map-num-trelocs. Returns (renamed-relocs new-defs seen).
def xa_obj_map_num_drelocs(rels, text_m, data_m, seen, defs, acc):
    if (rels is None):
        return [reverse(acc), defs, seen]
    else:
        r = head(rels)
        nm = xa_obj_dr_sname(r)
        if stringp(nm):
            return xa_obj_map_num_drelocs(tail(rels), text_m, data_m, seen, defs, cons(r, acc))
        else:
            return xa_obj_map_num_drelocs(tail(rels), text_m, data_m, map_put(seen, nm, True), xa_obj_num_lbl_def(nm, text_m, data_m, seen, defs), cons(
                xa_obj_mk_dreloc(xa_obj_dr_off(r), xa_obj_dr_skind(r), xa_obj_lbl_name(nm), xa_obj_dr_addend(r)),
                acc
            ))

# Emit little-endian unsigned 16-bit integer bytes onto reversed byte accumulator.
def xa_obj_elf_push_u16(v, acc):
    return cons(((v >> 8) & 255), cons((v & 255), acc))

# Emit little-endian unsigned 32-bit integer bytes onto reversed byte accumulator.
def xa_obj_elf_push_u32(v, acc):
    __th_1 = acc
    __th_2 = cons((v & 255), __th_1)
    __th_3 = cons(((v >> 8) & 255), __th_2)
    __th_4 = cons(((v >> 16) & 255), __th_3)
    return cons(((v >> 24) & 255), __th_4)

# Emit little-endian 64-bit integer (signed or unsigned, including negative addends) onto reversed byte accumulator.
def xa_obj_elf_push_u64(v, acc):
    if ((v >= 0) and (v <= 1152921504606846975)):
        lo = (v & 4294967295)
        hi = (v >> 32)
        return xa_obj_elf_push_u32(hi, xa_obj_elf_push_u32(lo, acc))
    else:
        u = ((v + 18446744073709551616) if (v < 0) else v)
        lo = (u % 4294967296)
        hi = (al_div((u - lo), 4294967296) % 4294967296)
        return xa_obj_elf_push_u32(hi, xa_obj_elf_push_u32(lo, acc))

# Emit n zero bytes onto reversed byte accumulator.
def xa_obj_elf_push_zeros(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_obj_elf_push_zeros(al_wrap((n - 1)), cons(0, acc))

# Push ASCII/raw bytes of string s onto reversed byte accumulator, optionally followed by a NUL terminator.
def xa_obj_elf_push_str_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_obj_elf_push_str_loop(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))

# Push string bytes with a trailing NUL byte onto reversed byte accumulator.
def xa_obj_elf_push_cstr(s, acc):
    return cons(0, xa_obj_elf_push_str_loop(s, 0, al_len(s), acc))

# Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
def xa_obj_elf_close_blk(blk, done):
    if (blk is None):
        return done
    else:
        return cons(bytes_concat(reverse(blk)), done)

# Join a reversed list of finished chunk strings into one flat string ("" when empty).
def xa_obj_elf_join_done(done):
    if (done is None):
        return ""
    else:
        return bytes_concat(reverse(done))

# Encode a 64-bit signed or unsigned integer as an 8-byte little-endian string.
def xa_obj_elf_u64_str(v):
    if ((v >= -1152921504606846976) and (v <= 1152921504606846975)):
        return bytes_u64(v)
    else:
        r = (v % 18446744073709551616)
        return bytes_u64(((r + 18446744073709551616) if (r < 0) else r))

# Stream a byte-integer list into a flat string in bounded 4 KiB blocks (avoids per-byte cons OOM on large objects).
def xa_obj_elf_blist_str_loop(bs, blk, nblk, done):
    if (bs is None):
        return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    elif (nblk >= 1024):
        return xa_obj_elf_blist_str_loop(bs, None, 0, xa_obj_elf_close_blk(blk, done))
    elif ((not (tail(bs) is None)) and
        (not (tail(tail(bs)) is None)) and
        (not (tail(tail(tail(bs))) is None))):
        w = ((head(bs) & 255) | (al_wrap(((head(tail(bs)) & 255) << 8)) | (al_wrap(((head(tail(tail(bs))) & 255) << 16)) | al_wrap(((head(tail(tail(tail(bs)))) & 255) << 24)))))
        return xa_obj_elf_blist_str_loop(tail(tail(tail(tail(bs)))), cons(bytes_u32(w), blk), al_wrap((nblk + 1)), done)
    else:
        return xa_obj_elf_blist_str_loop(tail(bs), cons(bytes_byte((head(bs) & 255)), blk), al_wrap((nblk + 1)), done)

# Stream a byte-integer vector directly into a flat string in bounded 4 KiB blocks without building a byte list.
def xa_obj_elf_vec_str_loop(v, i, n, blk, nblk, done):
    if (i >= n):
        return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    elif (nblk >= 1024):
        return xa_obj_elf_vec_str_loop(v, i, n, None, 0, xa_obj_elf_close_blk(blk, done))
    elif (al_wrap((i + 4)) <= n):
        w = ((al_vec_ref(v, i) & 255) | (al_wrap(((al_vec_ref(v, al_wrap((i + 1))) & 255) << 8)) | (al_wrap(((al_vec_ref(v, al_wrap((i + 2))) & 255) << 16)) | al_wrap(((al_vec_ref(v, al_wrap((i + 3))) & 255) << 24)))))
        return xa_obj_elf_vec_str_loop(v, al_wrap((i + 4)), n, cons(bytes_u32(w), blk), al_wrap((nblk + 1)), done)
    else:
        return xa_obj_elf_vec_str_loop(v, al_wrap((i + 1)), n, cons(bytes_byte((al_vec_ref(v, i) & 255)), blk), al_wrap((nblk + 1)), done)

# Normalize a section payload (nil, binary string, byte list, or byte vec) into one flat byte string.
def xa_obj_elf_payload_str(p):
    if (p is None):
        return ""
    elif stringp(p):
        return p
    elif pairp(p):
        return xa_obj_elf_blist_str_loop(p, None, 0, None)
    elif vecp(p):
        return xa_obj_elf_vec_str_loop(p, 0, al_len(p), None, 0, None)
    else:
        raise RuntimeError("xa-obj-elf-emit: section payload must be byte list, string, or vec")

# Repeat a 16-byte zero block `k` times onto reversed chunk list `acc` and join with a trailing `rem`-byte slice.
# local
def xa_obj_elf_zeros_rep(z16, k, rem, acc):
    if (k <= 0):
        return bytes_concat((cons(al_sub(z16, 0, rem), acc) if (rem > 0) else acc))
    else:
        return xa_obj_elf_zeros_rep(z16, al_wrap((k - 1)), rem, cons(z16, acc))

# Return a flat string of n zero bytes (used for small ELF section alignment pads).
def xa_obj_elf_zeros_str(n):
    if (n <= 0):
        return ""
    else:
        z16 = bytes_concat([bytes_u64(0), bytes_u64(0)])
        if (n <= 16):
            return al_sub(z16, 0, n)
        else:
            return xa_obj_elf_zeros_rep(z16, (n >> 4), (n & 15), None)

# Push a byte list in forward order onto reversed byte accumulator (retained for COFF/small-buffer callers).
def xa_obj_elf_push_bytes_list(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_obj_elf_push_bytes_list(tail(xs), cons((head(xs) & 255), acc))

# Normalize raw section payload (list of byte ints, binary string, or vec) into a reversed byte accumulator.
def xa_obj_elf_push_vec_loop(v, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_obj_elf_push_vec_loop(v, al_wrap((i + 1)), n, cons((al_vec_ref(v, i) & 255), acc))

# Return the byte length of a section payload (list, string, or vec).
def xa_obj_elf_payload_len(p):
    if (p is None):
        return 0
    elif pairp(p):
        return xa_list_len(p)
    elif stringp(p):
        return al_len(p)
    elif vecp(p):
        return al_len(p)
    else:
        raise RuntimeError("xa-obj-elf-emit: section payload must be byte list, string, or vec")

# Append a section payload (list, string, or vec) onto reversed byte accumulator.
def xa_obj_elf_push_payload(p, acc):
    if (p is None):
        return acc
    elif pairp(p):
        return xa_obj_elf_push_bytes_list(p, acc)
    elif stringp(p):
        return xa_obj_elf_push_str_loop(p, 0, al_len(p), acc)
    elif vecp(p):
        return xa_obj_elf_push_vec_loop(p, 0, al_len(p), acc)
    else:
        raise RuntimeError("xa-obj-elf-emit: unsupported section payload")

# Round n up to a multiple of align (power of two).
def xa_obj_elf_align(n, align):
    mask = al_wrap((align - 1))
    return (al_wrap((n + mask)) & al_wrap((0 - align)))

# Map logical section symbol (text, data, bss) to its ELF64 section header index (1, 2, 3).
def xa_obj_elf_sec_shndx(sec):
    if (al_eq(sec, sym("text")) or al_equal(sec, "text")):
        return 1
    elif (al_eq(sec, sym("data")) or al_equal(sec, "data")):
        return 2
    elif (al_eq(sec, sym("bss")) or al_equal(sec, "bss")):
        return 3
    else:
        raise RuntimeError(("xa-obj-elf-emit: invalid section " + str(sec)))

# Return byte size of section sec from (text-sz data-sz bss-sz).
def xa_obj_elf_sec_size(sec, text_sz, data_sz, bss_sz):
    if (al_eq(sec, sym("text")) or al_equal(sec, "text")):
        return text_sz
    elif (al_eq(sec, sym("data")) or al_equal(sec, "data")):
        return data_sz
    elif (al_eq(sec, sym("bss")) or al_equal(sec, "bss")):
        return bss_sz
    else:
        raise RuntimeError(("xa-obj-elf-emit: invalid section " + str(sec)))

# Map symbol kind (func, obj, notype) to ELF64 STT_* constant.
def xa_obj_elf_sym_type(kind):
    if (al_eq(kind, sym("func")) or al_equal(kind, "func")):
        return 2
    elif (al_eq(kind, sym("obj")) or al_equal(kind, "obj")):
        return 1
    else:
        return 0

# Merge two ascending string lists using xa-str-cmp, dropping duplicates.
# local
def xa_obj_elf_merge_strs(a, b, acc):
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    else:
        c = xa_str_cmp(head(a), head(b))
        if (c < 0):
            return xa_obj_elf_merge_strs(tail(a), b, cons(head(a), acc))
        elif (c > 0):
            return xa_obj_elf_merge_strs(a, tail(b), cons(head(b), acc))
        else:
            return xa_obj_elf_merge_strs(tail(a), tail(b), cons(head(a), acc))

# One pairwise merge pass over a list of ascending string runs.
# local
def xa_obj_elf_merge_str_runs(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_obj_elf_merge_str_runs(tail(tail(runs)), cons(xa_obj_elf_merge_strs(head(runs), head(tail(runs)), None), acc))

# Bottom-up O(N log N) merge sort of a string run list down to one ascending duplicate-free run.
# local
def xa_obj_elf_sort_str_runs(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_obj_elf_sort_str_runs(xa_obj_elf_merge_str_runs(runs, None))

# Insert string into sorted unique list using xa-str-cmp.
def xa_obj_elf_insert_sorted(s, xs, acc):
    if (xs is None):
        return xa_rev_prepend(acc, [s])
    elif al_equal(s, head(xs)):
        return xa_rev_prepend(acc, xs)
    elif (xa_str_cmp(s, head(xs)) < 0):
        return xa_rev_prepend(acc, cons(s, xs))
    else:
        return xa_obj_elf_insert_sorted(s, tail(xs), cons(head(xs), acc))

# Deduplicate and sort external symbol name strings deterministically in O(N log N) time.
def xa_obj_elf_sort_unique_strs(xs, acc):
    s = xa_obj_elf_sort_str_runs(xa_obj_elf_singletons(xs, None))
    if (acc is None):
        return s
    else:
        return xa_obj_elf_merge_strs(s, acc, None)

# Build a lookup map of local-defs (name -> sym-rec) and validate section bounds.
def xa_obj_elf_index_locals(defs, text_sz, data_sz, bss_sz, m):
    if (defs is None):
        return m
    else:
        d = head(defs)
        nm = xa_obj_sym_name(d)
        sec = xa_obj_sym_sec(d)
        off = xa_obj_sym_off(d)
        sz = xa_obj_sym_size(d)
        lim = xa_obj_elf_sec_size(sec, text_sz, data_sz, bss_sz)
        if ((off < 0) or (off > lim) or (sz < 0) or ((off + sz) > lim)):
            raise RuntimeError(("xa-obj-elf-emit: local symbol out of section bounds: " + nm))
        else:
            return xa_obj_elf_index_locals(tail(defs), text_sz, data_sz, bss_sz, map_put(m, nm, d))

# Validate global-defs for duplicates and section bounds, returning a set map of global names.
def xa_obj_elf_check_globals(defs, text_sz, data_sz, bss_sz, seen):
    if (defs is None):
        return seen
    else:
        d = head(defs)
        nm = xa_obj_sym_name(d)
        sec = xa_obj_sym_sec(d)
        off = xa_obj_sym_off(d)
        sz = xa_obj_sym_size(d)
        lim = xa_obj_elf_sec_size(sec, text_sz, data_sz, bss_sz)
        if (nm in seen):
            raise RuntimeError(("xa-obj-elf-emit: duplicate global symbol: " + nm))
        elif ((off < 0) or (off > lim) or (sz < 0) or ((off + sz) > lim)):
            raise RuntimeError(("xa-obj-elf-emit: global symbol out of section bounds: " + nm))
        else:
            return xa_obj_elf_check_globals(tail(defs), text_sz, data_sz, bss_sz, map_put(seen, nm, True))

# Scan bytes [i..n) of string `s` to verify no embedded NUL byte appears in an object symbol name.
# local
def xa_obj_sym_no_nul_loop(s, i, n):
    if (i >= n):
        return True
    elif al_num_eq(al_at(s, i), 0):
        return None
    else:
        return xa_obj_sym_no_nul_loop(s, al_wrap((i + 1)), n)

# Return true when `nm` is a non-empty string free of embedded NUL bytes (valid for ELF/COFF/Mach-O string tables).
def xa_obj_sym_name_valid_p(nm):
    return (
        (xa_obj_sym_no_nul_loop(nm, 0, al_len(nm)) if (al_len(nm) > 0) else None)
        if stringp(nm)
        else None
    )

# Verify no external symbol collides with a defined global symbol or carries an invalid name.
def xa_obj_elf_check_exts(exts, gseen):
    if (exts is None):
        return True
    elif (xa_obj_sym_name_valid_p(head(exts)) is None):
        raise RuntimeError("xa-obj-elf-emit: external symbol name must be non-empty and contain no NUL bytes")
    elif (head(exts) in gseen):
        raise RuntimeError(("xa-obj-elf-emit: external symbol collides with global definition: " + head(exts)))
    else:
        return xa_obj_elf_check_exts(tail(exts), gseen)

# Intern a symbol name into the .strtab builder state (off-map . (next-off . rev-bytes)).
def xa_obj_elf_strtab_add(s, st):
    om = head(st)
    hit = om.get(s)
    if (not (hit is None)):
        return cons(hit, st)
    else:
        rest = tail(st)
        off = head(rest)
        rbytes = tail(rest)
        nbytes = xa_obj_elf_push_cstr(s, rbytes)
        noff = al_wrap((off + al_wrap((al_len(s) + 1))))
        return cons(off, cons(map_put(om, s, off), cons(noff, nbytes)))

# Intern a symbol name into the chunked .strtab state (off-map next-off blk nblk done).
def xa_obj_elf_strtab_add_blk(s, st):
    om = nth(0, st)
    hit = om.get(s)
    if (not (hit is None)):
        return cons(hit, st)
    else:
        off = nth(1, st)
        blk0 = nth(2, st)
        n0 = nth(3, st)
        done0 = nth(4, st)
        flush = al_bool((n0 >= 1024))
        blk = (None if al_truthy(flush) else blk0)
        n = (0 if al_truthy(flush) else n0)
        done = (xa_obj_elf_close_blk(blk0, done0) if al_truthy(flush) else done0)
        blk1 = cons(bytes_byte(0), cons(s, blk))
        noff = al_wrap((off + al_wrap((al_len(s) + 1))))
        return cons(off, [map_put(om, s, off), noff, blk1, al_wrap((n + 2)), done])

# Finalize a chunked .strtab builder state into one flat byte string.
def xa_obj_elf_strtab_finish(st):
    return xa_obj_elf_join_done(xa_obj_elf_close_blk(nth(2, st), nth(4, st)))

# Finalize a bounded-block chunk writer state (blk nblk done) into one flat byte string.
def xa_obj_elf_blk_finish(st):
    return xa_obj_elf_join_done(xa_obj_elf_close_blk(nth(0, st), nth(2, st)))

# Encode one 24-byte Elf64_Sym entry onto reversed byte accumulator.
def xa_obj_elf_push_sym(st_name, st_info, st_other, st_shndx, st_value, st_size, acc):
    __th_1 = acc
    __th_2 = xa_obj_elf_push_u32(st_name, __th_1)
    __th_3 = cons((st_info & 255), __th_2)
    __th_4 = cons((st_other & 255), __th_3)
    __th_5 = xa_obj_elf_push_u16(st_shndx, __th_4)
    __th_6 = xa_obj_elf_push_u64(st_value, __th_5)
    return xa_obj_elf_push_u64(st_size, __th_6)

# Append one 24-byte Elf64_Sym entry onto a bounded-block chunk writer state (blk nblk done).
def xa_obj_elf_symblk_push(st_name, st_info, st_other, st_shndx, st_value, st_size, sym_st):
    blk0 = nth(0, sym_st)
    n0 = nth(1, sym_st)
    done0 = nth(2, sym_st)
    flush = al_bool((n0 >= 512))
    blk = (None if al_truthy(flush) else blk0)
    n = (0 if al_truthy(flush) else n0)
    done = (xa_obj_elf_close_blk(blk0, done0) if al_truthy(flush) else done0)
    w1 = ((st_info & 255) | (al_wrap(((st_other & 255) << 8)) | al_wrap(((st_shndx & 65535) << 16))))
    blk1 = cons(
        xa_obj_elf_u64_str(st_size),
        cons(
            xa_obj_elf_u64_str(st_value),
            cons(bytes_u32(w1), cons(bytes_u32((st_name & 4294967295)), blk))
        )
    )
    return [blk1, al_wrap((n + 1)), done]

# Append local or global defined symbols to chunked .symtab and .strtab, returning (sym-st . str-st).
def xa_obj_elf_emit_def_syms_blk(defs, bind, sym_st, str_st):
    if (defs is None):
        return cons(sym_st, str_st)
    else:
        d = head(defs)
        nm = (xa_obj_sym_display_name(d) if al_num_eq(bind, 0) else xa_obj_sym_name(d))
        shndx = xa_obj_elf_sec_shndx(xa_obj_sym_sec(d))
        off = xa_obj_sym_off(d)
        sz = xa_obj_sym_size(d)
        stt = xa_obj_elf_sym_type(xa_obj_sym_kind(d))
        info = (al_wrap((bind << 4)) | stt)
        sr = xa_obj_elf_strtab_add_blk(nm, str_st)
        nsym = xa_obj_elf_symblk_push(head(sr), info, 0, shndx, off, sz, sym_st)
        return xa_obj_elf_emit_def_syms_blk(tail(defs), bind, nsym, tail(sr))

# Append undefined external symbols to chunked .symtab and .strtab, recording name -> symtab index.
def xa_obj_elf_emit_ext_syms_blk(exts, idx, ext_idx_m, sym_st, str_st):
    if (exts is None):
        return [ext_idx_m, sym_st, str_st]
    else:
        nm = head(exts)
        sr = xa_obj_elf_strtab_add_blk(nm, str_st)
        nsym = xa_obj_elf_symblk_push(head(sr), 16, 0, 0, 0, 0, sym_st)
        return xa_obj_elf_emit_ext_syms_blk(tail(exts), al_wrap((idx + 1)), map_put(ext_idx_m, nm, idx), nsym, tail(sr))

# Append local or global defined symbols to .symtab and .strtab, returning (rev-sym-bytes . strtab-st).
def xa_obj_elf_emit_def_syms(defs, bind, sym_acc, str_st):
    if (defs is None):
        return cons(sym_acc, str_st)
    else:
        d = head(defs)
        nm = (xa_obj_sym_display_name(d) if al_num_eq(bind, 0) else xa_obj_sym_name(d))
        shndx = xa_obj_elf_sec_shndx(xa_obj_sym_sec(d))
        off = xa_obj_sym_off(d)
        sz = xa_obj_sym_size(d)
        stt = xa_obj_elf_sym_type(xa_obj_sym_kind(d))
        info = (al_wrap((bind << 4)) | stt)
        sr = xa_obj_elf_strtab_add(nm, str_st)
        nsym = xa_obj_elf_push_sym(head(sr), info, 0, shndx, off, sz, sym_acc)
        return xa_obj_elf_emit_def_syms(tail(defs), bind, nsym, tail(sr))

# Append undefined external symbols to .symtab and .strtab, recording name -> symtab index.
def xa_obj_elf_emit_ext_syms(exts, idx, ext_idx_m, sym_acc, str_st):
    if (exts is None):
        return [ext_idx_m, sym_acc, str_st]
    else:
        nm = head(exts)
        sr = xa_obj_elf_strtab_add(nm, str_st)
        nsym = xa_obj_elf_push_sym(head(sr), 16, 0, 0, 0, 0, sym_acc)
        return xa_obj_elf_emit_ext_syms(tail(exts), al_wrap((idx + 1)), map_put(ext_idx_m, nm, idx), nsym, tail(sr))

# Encode one 24-byte Elf64_Rela entry onto reversed byte accumulator.
def xa_obj_elf_push_rela(r_off, sym_idx, r_type, r_addend, acc):
    r_info = ((sym_idx * 4294967296) + r_type)
    __th_1 = acc
    __th_2 = xa_obj_elf_push_u64(r_off, __th_1)
    __th_3 = xa_obj_elf_push_u64(r_info, __th_2)
    return xa_obj_elf_push_u64(r_addend, __th_3)

# Append one 24-byte Elf64_Rela entry onto a bounded-block chunk writer state (blk nblk done).
def xa_obj_elf_relablk_push(r_off, sym_idx, r_type, r_addend, rela_st):
    blk0 = nth(0, rela_st)
    n0 = nth(1, rela_st)
    done0 = nth(2, rela_st)
    flush = al_bool((n0 >= 512))
    blk = (None if al_truthy(flush) else blk0)
    n = (0 if al_truthy(flush) else n0)
    done = (xa_obj_elf_close_blk(blk0, done0) if al_truthy(flush) else done0)
    blk1 = cons(
        xa_obj_elf_u64_str(r_addend),
        cons(
            bytes_u32((sym_idx & 4294967295)),
            cons(bytes_u32((r_type & 4294967295)), cons(xa_obj_elf_u64_str(r_off), blk))
        )
    )
    return [blk1, al_wrap((n + 1)), done]

# Fail-closed check that addend fits within small PIC signed 32-bit range (±2 GiB).
def xa_obj_elf_chk_pic_addend(a, ctx):
    if ((a < -2147483648) or (a > 2147483647)):
        raise RuntimeError(("xa-obj-elf-emit: small-PIC addend overflow in " + (ctx + (": " + str(a)))))
    else:
        return a

# Resolve an internal relocation target symbol against local-defs, verifying existence and section match.
def xa_obj_elf_resolve_local(skind, sname, local_m):
    ldef = local_m.get(sname)
    if (ldef is None):
        raise RuntimeError(("xa-obj-elf-emit: unresolved internal reloc symbol: " + sname))
    else:
        lsec = xa_obj_sym_sec(ldef)
        if (not al_num_eq(xa_obj_elf_sec_shndx(lsec), xa_obj_elf_sec_shndx(skind))):
            raise RuntimeError(("xa-obj-elf-emit: section mismatch for symbol " + (sname + (": expected " + (str(skind) + (", got " + str(lsec)))))))
        else:
            return cons(xa_obj_elf_sec_shndx(skind), xa_obj_sym_off(ldef))

# Resolve an external relocation symbol against the undefined symbol index map.
def xa_obj_elf_resolve_ext(sname, ext_idx_m):
    idx = ext_idx_m.get(sname)
    if (idx is None):
        raise RuntimeError(("xa-obj-elf-emit: unresolved external symbol: " + sname))
    else:
        return idx

# Validate and resolve one x86-64 .text relocation record into (off sym-idx r-type r-addend).
def xa_obj_elf_decode_x64_treloc(r, text_sz, local_m, ext_idx_m):
    off = xa_obj_tr_off(r)
    kind = xa_obj_tr_kind(r)
    skind = xa_obj_tr_skind(r)
    sname = xa_obj_tr_sname(r)
    addend = xa_obj_tr_addend(r)
    nextoff = xa_obj_tr_nextoff(r)
    delta = (al_wrap((nextoff - off)) if (nextoff > off) else 4)
    if ((off < 0) or ((off + 4) > text_sz)):
        raise RuntimeError(("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: " + str(off)))
    elif (al_eq(kind, sym("x64-plt32")) or al_equal(kind, "x64-plt32")):
        if (al_eq(skind, sym("ext")) or al_equal(skind, "ext")):
            sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m)
            ra = al_wrap((addend - delta))
            xa_obj_elf_chk_pic_addend(ra, sname)
            return [off, sidx, 4, ra]
        else:
            lr = xa_obj_elf_resolve_local(skind, sname, local_m)
            ra = al_wrap(((tail(lr) + addend) - delta))
            xa_obj_elf_chk_pic_addend(ra, sname)
            return [off, head(lr), 4, ra]
    elif (al_eq(kind, sym("x64-pc32")) or al_equal(kind, "x64-pc32")):
        if (al_eq(skind, sym("ext")) or al_equal(skind, "ext")):
            sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m)
            ra = al_wrap((addend - delta))
            xa_obj_elf_chk_pic_addend(ra, sname)
            return [off, sidx, 2, ra]
        else:
            lr = xa_obj_elf_resolve_local(skind, sname, local_m)
            ra = al_wrap(((tail(lr) + addend) - delta))
            xa_obj_elf_chk_pic_addend(ra, sname)
            return [off, head(lr), 2, ra]
    else:
        raise RuntimeError(("xa-obj-elf-emit: unsupported x86-64 text reloc kind: " + str(kind)))

# Encode one x86-64 .text relocation record onto reversed .rela.text byte accumulator.
def xa_obj_elf_emit_x64_treloc(r, text_sz, local_m, ext_idx_m, acc):
    d = xa_obj_elf_decode_x64_treloc(r, text_sz, local_m, ext_idx_m)
    return xa_obj_elf_push_rela(nth(0, d), nth(1, d), nth(2, d), nth(3, d), acc)

# Validate and resolve one AArch64 .text relocation record into (off sym-idx r-type r-addend).
def xa_obj_elf_decode_a64_treloc(r, text_sz, local_m, ext_idx_m):
    off = xa_obj_tr_off(r)
    kind = xa_obj_tr_kind(r)
    skind = xa_obj_tr_skind(r)
    sname = xa_obj_tr_sname(r)
    addend = xa_obj_tr_addend(r)
    if ((off < 0) or ((off + 4) > text_sz) or (not al_num_eq((off & 3), 0))):
        raise RuntimeError(("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: " + str(off)))
    elif (al_eq(kind, sym("a64-call26")) or
        al_equal(kind, "a64-call26") or
        al_eq(kind, sym("a64-jump26")) or
        al_equal(kind, "a64-jump26")):
        rtype = (283 if (al_eq(kind, sym("a64-call26")) or al_equal(kind, "a64-call26")) else 282)
        if (al_eq(skind, sym("ext")) or al_equal(skind, "ext")):
            sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m)
            xa_obj_elf_chk_pic_addend(addend, sname)
            return [off, sidx, rtype, addend]
        else:
            lr = xa_obj_elf_resolve_local(skind, sname, local_m)
            ra = (tail(lr) + addend)
            xa_obj_elf_chk_pic_addend(ra, sname)
            return [off, head(lr), rtype, ra]
    elif (al_eq(kind, sym("a64-adrp")) or
        al_equal(kind, "a64-adrp") or
        al_eq(kind, sym("a64-add-lo12")) or
        al_equal(kind, "a64-add-lo12") or
        al_eq(kind, sym("a64-ldst64-lo12")) or
        al_equal(kind, "a64-ldst64-lo12") or
        al_eq(kind, sym("a64-ldst32-lo12")) or
        al_equal(kind, "a64-ldst32-lo12") or
        al_eq(kind, sym("a64-ldst16-lo12")) or
        al_equal(kind, "a64-ldst16-lo12") or
        al_eq(kind, sym("a64-ldst8-lo12")) or
        al_equal(kind, "a64-ldst8-lo12")):
        lr = xa_obj_elf_resolve_local(skind, sname, local_m)
        sidx = head(lr)
        ra = (tail(lr) + addend)
        rtype = (275 if (al_eq(kind, sym("a64-adrp")) or al_equal(kind, "a64-adrp")) else (277 if (al_eq(kind, sym("a64-add-lo12")) or al_equal(kind, "a64-add-lo12")) else ((
            raise_err(("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: " + sname))
            if (not al_num_eq((ra & 7), 0))
            else 286
        ) if (al_eq(kind, sym("a64-ldst64-lo12")) or al_equal(kind, "a64-ldst64-lo12")) else ((
            raise_err(("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: " + sname))
            if (not al_num_eq((ra & 3), 0))
            else 285
        ) if (al_eq(kind, sym("a64-ldst32-lo12")) or al_equal(kind, "a64-ldst32-lo12")) else ((
            raise_err(("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: " + sname))
            if (not al_num_eq((ra & 1), 0))
            else 284
        ) if (al_eq(kind, sym("a64-ldst16-lo12")) or al_equal(kind, "a64-ldst16-lo12")) else 278)))))
        xa_obj_elf_chk_pic_addend(ra, sname)
        return [off, sidx, rtype, ra]
    else:
        raise RuntimeError(("xa-obj-elf-emit: unsupported AArch64 text reloc kind: " + str(kind)))

# Encode one AArch64 .text relocation record onto reversed .rela.text byte accumulator.
def xa_obj_elf_emit_a64_treloc(r, text_sz, local_m, ext_idx_m, acc):
    d = xa_obj_elf_decode_a64_treloc(r, text_sz, local_m, ext_idx_m)
    return xa_obj_elf_push_rela(nth(0, d), nth(1, d), nth(2, d), nth(3, d), acc)

# Encode all .text relocations into reversed .rela.text byte list.
def xa_obj_elf_emit_trelocs(trelocs, is_x64, text_sz, local_m, ext_idx_m, acc):
    if (trelocs is None):
        return acc
    else:
        nacc = (
            xa_obj_elf_emit_x64_treloc(head(trelocs), text_sz, local_m, ext_idx_m, acc)
            if al_truthy(is_x64)
            else xa_obj_elf_emit_a64_treloc(head(trelocs), text_sz, local_m, ext_idx_m, acc)
        )
        return xa_obj_elf_emit_trelocs(tail(trelocs), is_x64, text_sz, local_m, ext_idx_m, nacc)

# Stream all .text relocations into a flat .rela.text byte string in bounded 512-entry blocks.
def xa_obj_elf_emit_trelocs_str(trelocs, is_x64, text_sz, local_m, ext_idx_m, rela_st):
    if (trelocs is None):
        return xa_obj_elf_blk_finish(rela_st)
    else:
        d = (
            xa_obj_elf_decode_x64_treloc(head(trelocs), text_sz, local_m, ext_idx_m)
            if al_truthy(is_x64)
            else xa_obj_elf_decode_a64_treloc(head(trelocs), text_sz, local_m, ext_idx_m)
        )
        nst = xa_obj_elf_relablk_push(nth(0, d), nth(1, d), nth(2, d), nth(3, d), rela_st)
        return xa_obj_elf_emit_trelocs_str(tail(trelocs), is_x64, text_sz, local_m, ext_idx_m, nst)

# Encode all .data 64-bit pointer relocations into reversed .rela.data byte list.
def xa_obj_elf_emit_drelocs(drelocs, rtype, data_sz, local_m, ext_idx_m, acc):
    if (drelocs is None):
        return acc
    else:
        r = head(drelocs)
        off = xa_obj_dr_off(r)
        skind = xa_obj_dr_skind(r)
        sname = xa_obj_dr_sname(r)
        addend = xa_obj_dr_addend(r)
        if ((off < 0) or ((off + 8) > data_sz)):
            raise RuntimeError(("xa-obj-elf-emit: data reloc offset out of bounds: " + str(off)))
        else:
            nacc = (
                xa_obj_elf_push_rela(off, xa_obj_elf_resolve_ext(sname, ext_idx_m), rtype, addend, acc)
                if (al_eq(skind, sym("ext")) or al_equal(skind, "ext"))
                else (
                    lambda lr:
                        xa_obj_elf_push_rela(off, head(lr), rtype, (tail(lr) + addend), acc)
                )(xa_obj_elf_resolve_local(skind, sname, local_m))
            )
            return xa_obj_elf_emit_drelocs(tail(drelocs), rtype, data_sz, local_m, ext_idx_m, nacc)

# Stream all .data 64-bit pointer relocations into a flat .rela.data byte string in bounded 512-entry blocks.
def xa_obj_elf_emit_drelocs_str(drelocs, rtype, data_sz, local_m, ext_idx_m, rela_st):
    if (drelocs is None):
        return xa_obj_elf_blk_finish(rela_st)
    else:
        r = head(drelocs)
        off = xa_obj_dr_off(r)
        skind = xa_obj_dr_skind(r)
        sname = xa_obj_dr_sname(r)
        addend = xa_obj_dr_addend(r)
        if ((off < 0) or ((off + 8) > data_sz)):
            raise RuntimeError(("xa-obj-elf-emit: data reloc offset out of bounds: " + str(off)))
        else:
            nst = (
                xa_obj_elf_relablk_push(off, xa_obj_elf_resolve_ext(sname, ext_idx_m), rtype, addend, rela_st)
                if (al_eq(skind, sym("ext")) or al_equal(skind, "ext"))
                else (
                    lambda lr:
                        xa_obj_elf_relablk_push(off, head(lr), rtype, (tail(lr) + addend), rela_st)
                )(xa_obj_elf_resolve_local(skind, sname, local_m))
            )
            return xa_obj_elf_emit_drelocs_str(tail(drelocs), rtype, data_sz, local_m, ext_idx_m, nst)

# Encode the 64-byte Elf64_Ehdr for ET_REL onto reversed byte accumulator.
def xa_obj_elf_push_ehdr(e_machine, shoff, shnum, shstrndx, acc):
    __th_1 = acc
    __th_2 = cons(127, __th_1)
    __th_3 = cons(69, __th_2)
    __th_4 = cons(76, __th_3)
    __th_5 = cons(70, __th_4)
    __th_6 = cons(2, __th_5)
    __th_7 = cons(1, __th_6)
    __th_8 = cons(1, __th_7)
    __th_9 = cons(0, __th_8)
    __th_10 = xa_obj_elf_push_zeros(8, __th_9)
    __th_11 = xa_obj_elf_push_u16(1, __th_10)
    __th_12 = xa_obj_elf_push_u16(e_machine, __th_11)
    __th_13 = xa_obj_elf_push_u32(1, __th_12)
    __th_14 = xa_obj_elf_push_u64(0, __th_13)
    __th_15 = xa_obj_elf_push_u64(0, __th_14)
    __th_16 = xa_obj_elf_push_u64(shoff, __th_15)
    __th_17 = xa_obj_elf_push_u32(0, __th_16)
    __th_18 = xa_obj_elf_push_u16(64, __th_17)
    __th_19 = xa_obj_elf_push_u16(0, __th_18)
    __th_20 = xa_obj_elf_push_u16(0, __th_19)
    __th_21 = xa_obj_elf_push_u16(64, __th_20)
    __th_22 = xa_obj_elf_push_u16(shnum, __th_21)
    return xa_obj_elf_push_u16(shstrndx, __th_22)

# Encode one 64-byte Elf64_Shdr entry onto reversed byte accumulator.
def xa_obj_elf_push_shdr(sh_name, sh_type, sh_flags, sh_addr, sh_off, sh_size, sh_link, sh_info, sh_align, sh_entsz, acc):
    __th_1 = acc
    __th_2 = xa_obj_elf_push_u32(sh_name, __th_1)
    __th_3 = xa_obj_elf_push_u32(sh_type, __th_2)
    __th_4 = xa_obj_elf_push_u64(sh_flags, __th_3)
    __th_5 = xa_obj_elf_push_u64(sh_addr, __th_4)
    __th_6 = xa_obj_elf_push_u64(sh_off, __th_5)
    __th_7 = xa_obj_elf_push_u64(sh_size, __th_6)
    __th_8 = xa_obj_elf_push_u32(sh_link, __th_7)
    __th_9 = xa_obj_elf_push_u32(sh_info, __th_8)
    __th_10 = xa_obj_elf_push_u64(sh_align, __th_9)
    return xa_obj_elf_push_u64(sh_entsz, __th_10)

# Return true if symbol name nm is a private assembler label (.L*) that should be omitted from .symtab
# (keeping .Lxa_blk_* catch-return block symbols visible).
def xa_obj_elf_private_lbl_p(nm):
    return (
        al_bool((al_len(nm) >= 2)) and
        (
            al_bool(al_num_eq(al_at(nm, 0), 46)) and
            (
                al_bool(al_num_eq(al_at(nm, 1), 76)) and
                al_bool((not ((al_len(nm) >= 9) and al_equal(al_sub(nm, 0, 9), ".Lxa_blk_"))))
            )
        )
    )

# Filter out local-defs whose internal names are already exported in global-defs, plus private .L* labels,
# so .symtab has no duplicate LOCAL+GLOBAL entries or trampoline label bloat.
def xa_obj_elf_filter_locals(defs, gseen, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        nm = xa_obj_sym_name(d)
        return xa_obj_elf_filter_locals(tail(defs), gseen, (acc if ((nm in gseen) or al_truthy(xa_obj_elf_private_lbl_p(nm))) else cons(d, acc)))

# True for a `func` symbol in .text that names a code entry (not a `.L*` block or private label).
def xa_obj_elf_entry_func_p(d):
    nm = xa_obj_sym_name(d)
    return (
        al_bool(al_num_eq(xa_obj_elf_sym_type(xa_obj_sym_kind(d)), 2)) and
        (
            al_bool(al_num_eq(xa_obj_elf_sec_shndx(xa_obj_sym_sec(d)), 1)) and
            (stringp(nm) and al_bool((not ((al_len(nm) >= 1) and al_num_eq(al_at(nm, 0), 46)))))
        )
    )

# Offsets of the code-entry `func` symbols of `defs`, prepended to `acc`.
def xa_obj_elf_func_offs(defs, acc):
    if (defs is None):
        return acc
    elif al_truthy(xa_obj_elf_entry_func_p(head(defs))):
        return xa_obj_elf_func_offs(tail(defs), cons(xa_obj_sym_off(head(defs)), acc))
    else:
        return xa_obj_elf_func_offs(tail(defs), acc)

# Merge two ascending integer lists, dropping duplicates.
def xa_obj_elf_merge_ints(a, b, acc):
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif (head(a) < head(b)):
        return xa_obj_elf_merge_ints(tail(a), b, cons(head(a), acc))
    elif (head(a) > head(b)):
        return xa_obj_elf_merge_ints(a, tail(b), cons(head(b), acc))
    else:
        return xa_obj_elf_merge_ints(tail(a), tail(b), cons(head(a), acc))

# One pairwise merge pass over a list of ascending runs.
def xa_obj_elf_merge_runs(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_obj_elf_merge_runs(tail(tail(runs)), cons(xa_obj_elf_merge_ints(head(runs), head(tail(runs)), None), acc))

# Bottom-up merge sort of a run list down to one ascending run.
def xa_obj_elf_sort_runs(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_obj_elf_sort_runs(xa_obj_elf_merge_runs(runs, None))

# Ascending, duplicate-free copy of the integer list `xs` (singleton runs merged bottom-up).
def xa_obj_elf_sort_ints(xs):
    return xa_obj_elf_sort_runs(xa_obj_elf_singletons(xs, None))

# The singleton runs `((x) ...)` of list `xs`.
def xa_obj_elf_singletons(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_obj_elf_singletons(tail(xs), cons([head(xs)], acc))

# Map each offset of ascending list `starts` to the next one, the last to `end`.
def xa_obj_elf_next_map(starts, end, m):
    if (starts is None):
        return m
    elif (tail(starts) is None):
        return map_put(m, head(starts), end)
    else:
        return xa_obj_elf_next_map(tail(starts), end, map_put(m, head(starts), head(tail(starts))))

# `defs` with every zero-size code-entry `func` symbol sized up to the next code entry (or the end of .text), the
# extent its DWARF `DW_AT_high_pc` covers; when `explicit-m` names a symbol, its exact non-padded size wins.
def xa_obj_elf_size_funcs_ex(defs, nxt, explicit_m, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        nm = xa_obj_sym_name(d)
        ex = (explicit_m.get(nm) if ((not (explicit_m is None)) and (nm in explicit_m)) else None)
        nx = (
            nxt.get(xa_obj_sym_off(d))
            if ((ex is None) and al_equal(xa_obj_sym_size(d), 0) and al_truthy(xa_obj_elf_entry_func_p(d)))
            else None
        )
        nsz = (ex if numberp(ex) else ((nx - xa_obj_sym_off(d)) if (numberp(nx) and (nx > xa_obj_sym_off(d))) else None))
        return xa_obj_elf_size_funcs_ex(tail(defs), nxt, explicit_m, cons(
            (
                xa_append_fast([nth(0, d), nth(1, d), nth(2, d), nsz, nth(4, d)], tail(tail(tail(tail(tail(d))))))
                if numberp(nsz)
                else d
            ),
            acc
        ))

# Backwards-compatible wrapper sizing zero-size code-entry `func` symbols without an explicit size override map.
def xa_obj_elf_size_funcs(defs, nxt, acc):
    return xa_obj_elf_size_funcs_ex(defs, nxt, None, acc)

# True when a symbol/reloc section tag denotes `.bss`.
# local
def xa_obj_bss_sec_p(sec):
    return (al_eq(sec, sym("bss")) or al_equal(sec, "bss"))

# True when `nm` is one of the standalone 16-byte-aligned runtime or static-quote `.bss` buffers moved by `xa-rt-bss-split`.
# local
def xa_obj_rt_bss_prunable_p(nm):
    return (
        stringp(nm) and
        (
            al_equal(nm, "rt_actor_buckets") or
            (
                al_equal(nm, "rt_pool_l0_inline_job") or
                (
                    al_equal(nm, "rt_pool_l1_inline_job") or
                    (
                        al_equal(nm, "rt_peer_buckets") or
                        (
                            al_equal(nm, "rt_conn_pend") or
                            (
                                al_equal(nm, "rt_hs_slots") or
                                (
                                    al_equal(nm, "rt_unix_fd_tab") or
                                    (
                                        al_equal(nm, "rt_shm_tab") or
                                        (
                                            al_equal(nm, "rt_proc_tab") or
                                            (
                                                al_equal(nm, "rt_mmap_tab") or
                                                (
                                                    al_equal(nm, "rt_uring_tab") or
                                                    (
                                                        al_equal(nm, "rt_pal_futex_table") or
                                                        (
                                                            al_equal(nm, "rt_lib_init_errbuf") or
                                                            (al_equal(nm, "rt_lib_pool_thr") or al_equal(nm, "xa_qs_cells"))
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

# Mark every target symbol referenced by `.text` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target.
# local
def xa_obj_bss_treloc_refs(trelocs, m):
    if (trelocs is None):
        return m
    else:
        nm = xa_obj_tr_sname(head(trelocs))
        return xa_obj_bss_treloc_refs(tail(trelocs), (map_put(m, nm, True) if stringp(nm) else m))

# Mark every target symbol referenced by `.data` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target.
# local
def xa_obj_bss_dreloc_refs(drelocs, m):
    if (drelocs is None):
        return m
    else:
        nm = xa_obj_dr_sname(head(drelocs))
        return xa_obj_bss_dreloc_refs(tail(drelocs), (map_put(m, nm, True) if stringp(nm) else m))

# True when any global symbol definition resides in `.bss`.
# local
def xa_obj_has_bss_global_p(gdefs):
    if (gdefs is None):
        return None
    elif al_truthy(xa_obj_bss_sec_p(xa_obj_sym_sec(head(gdefs)))):
        return True
    else:
        return xa_obj_has_bss_global_p(tail(gdefs))

# Drop the first `n` elements of list `xs`.
# local
def xa_obj_bss_drop(xs, n):
    if ((n <= 0) or (xs is None)):
        return xs
    else:
        return xa_obj_bss_drop(tail(xs), al_wrap((n - 1)))

# Partition local-defs into `(non-bss base-sym bss-syms)`, or `nil` if any non-base `.bss` symbol is not prunable.
# local
def xa_obj_split_bss_locals(locals, non_bss, base_sym, bss_syms):
    if (locals is None):
        return [reverse(non_bss), base_sym, bss_syms]
    else:
        s = head(locals)
        if (not al_truthy(xa_obj_bss_sec_p(xa_obj_sym_sec(s)))):
            return xa_obj_split_bss_locals(tail(locals), cons(s, non_bss), base_sym, bss_syms)
        else:
            nm = xa_obj_sym_name(s)
            if (al_equal(nm, "xa_bss_base") and
                al_num_eq(xa_obj_sym_off(s), 0) and
                al_num_eq(xa_obj_sym_size(s), 0)):
                return xa_obj_split_bss_locals(tail(locals), non_bss, s, bss_syms)
            elif al_truthy(xa_obj_rt_bss_prunable_p(nm)):
                return xa_obj_split_bss_locals(tail(locals), non_bss, base_sym, cons(s, bss_syms))
            else:
                return None

# Tail-recursively insert `.bss` symbol `sym` into offset-ascending list `sorted`.
# local
def xa_obj_bss_insert(sym_2, sorted, rev_pfx):
    if ((sorted is None) or (xa_obj_sym_off(sym_2) <= xa_obj_sym_off(head(sorted)))):
        return xa_rev_prepend(rev_pfx, cons(sym_2, sorted))
    else:
        return xa_obj_bss_insert(sym_2, tail(sorted), cons(head(sorted), rev_pfx))

# Sort prunable `.bss` symbols in ascending section-offset order.
# local
def xa_obj_bss_sort(syms, acc):
    if (syms is None):
        return acc
    else:
        return xa_obj_bss_sort(tail(syms), xa_obj_bss_insert(head(syms), acc, None))

# Compact contiguous 16-byte-aligned runtime `.bss` symbols, dropping unreferenced tables; returns `(new-bss-sz . kept)` or `nil`.
# local
def xa_obj_compact_bss_syms(sorted, bss_sz, ref_m, prev_end, new_off, acc):
    if (sorted is None):
        if al_num_eq(prev_end, bss_sz):
            return cons(new_off, reverse(acc))
        else:
            return None
    else:
        s = head(sorted)
        off = xa_obj_sym_off(s)
        next_off = (xa_obj_sym_off(head(tail(sorted))) if pairp(tail(sorted)) else bss_sz)
        span = al_wrap((next_off - off))
        orig_sz = xa_obj_sym_size(s)
        if ((not al_num_eq(off, prev_end)) or
            (span <= 0) or
            (not al_num_eq((span & 15), 0)) or
            (orig_sz < 0) or
            (orig_sz > span)):
            return None
        elif (xa_obj_sym_name(s) in ref_m):
            s1 = xa_append_fast([nth(0, s), nth(1, s), new_off, orig_sz, nth(4, s)], xa_obj_bss_drop(s, 5))
            return xa_obj_compact_bss_syms(tail(sorted), bss_sz, ref_m, next_off, al_wrap((new_off + span)), cons(s1, acc))
        else:
            return xa_obj_compact_bss_syms(tail(sorted), bss_sz, ref_m, next_off, new_off, acc)

# Prune unreferenced standalone runtime `.bss` buffers from a `--lib` ObjBundle before ELF64, Mach-O, or PE/COFF
# emission (other objects keep the full runtime `.bss`). Fails closed (returning `bundle` unchanged) if `xa_bss_base`
# is referenced, any global lies in `.bss`, or any non-runtime `.bss` layout is present.
def xa_obj_prune_bss_bundle(bundle):
    bss_sz = xa_obj_b_bss(bundle)
    trelocs = xa_obj_b_trelocs(bundle)
    drelocs = xa_obj_b_drelocs(bundle)
    local_defs = xa_obj_b_locals(bundle)
    global_defs = xa_obj_b_globals(bundle)
    if ((not al_truthy(xa_obj_b_lib_p(bundle))) or
        (not numberp(bss_sz)) or
        (bss_sz <= 0) or
        al_truthy(xa_obj_has_bss_global_p(global_defs))):
        return bundle
    else:
        ref_m = xa_obj_bss_dreloc_refs(drelocs, xa_obj_bss_treloc_refs(trelocs, {}))
        if ("xa_bss_base" in ref_m):
            return bundle
        else:
            sp = xa_obj_split_bss_locals(local_defs, None, None, None)
            if ((sp is None) or (nth(2, sp) is None)):
                return bundle
            else:
                res = xa_obj_compact_bss_syms(xa_obj_bss_sort(nth(2, sp), None), bss_sz, ref_m, 0, 0, None)
                if ((res is None) or al_num_eq(head(res), bss_sz)):
                    return bundle
                else:
                    base_sym = nth(1, sp)
                    bss_defs = (tail(res) if (base_sym is None) else cons(base_sym, tail(res)))
                    new_locals = xa_append_fast(nth(0, sp), bss_defs)
                    tail_2 = xa_obj_bss_drop(bundle, 15)
                    return xa_append_fast(
                        xa_obj_mk_bundle(xa_obj_b_arch(bundle), xa_obj_b_os(bundle), xa_obj_b_fmt(bundle), xa_obj_b_lib_p(bundle), xa_obj_b_lib_pfx(bundle), xa_obj_b_minos(bundle), xa_obj_b_sdk(bundle), xa_obj_b_text(bundle), xa_obj_b_data(bundle), head(res), trelocs, drelocs, new_locals, global_defs, xa_obj_b_exts(bundle)),
                        tail_2
                    )

# Build `.shstrtab` bytes and section-name offset table for executable section `text-sec-name` (default `".text"`).
# local
def xa_obj_elf_build_shstr(text_sec_name, leaf_p):
    rt_name = (".rela" + text_sec_name)
    o_text = 1
    o_data = al_wrap((o_text + al_wrap((al_len(text_sec_name) + 1))))
    o_bss = al_wrap((o_data + 6))
    o_rt = al_wrap((o_bss + 5))
    o_rd = al_wrap((o_rt + al_wrap((al_len(rt_name) + 1))))
    o_sym = al_wrap((o_rd + 11))
    o_str = al_wrap((o_sym + 8))
    o_shstr = al_wrap((o_str + 8))
    o_gnu = al_wrap((o_shstr + 10))
    shstr_rev = (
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
                                                                            xa_obj_elf_push_cstr(".note.GNU-stack", __th_9)
                                                                    )(xa_obj_elf_push_cstr(".shstrtab", __th_8))
                                                            )(xa_obj_elf_push_cstr(".strtab", __th_7))
                                                    )(xa_obj_elf_push_cstr(".symtab", __th_6))
                                            )(xa_obj_elf_push_cstr(".rela.data", __th_5))
                                    )(xa_obj_elf_push_cstr(rt_name, __th_4))
                            )(xa_obj_elf_push_cstr(".bss", __th_3))
                    )(xa_obj_elf_push_cstr(".data", __th_2))
            )(xa_obj_elf_push_cstr(text_sec_name, __th_1))
    )([0])
    o_leaf = al_wrap((o_gnu + 16))
    shstr_str = xa_obj_elf_blist_str_loop(reverse((xa_obj_elf_push_cstr(".note.alien.leaf", shstr_rev) if al_truthy(leaf_p) else shstr_rev)), None, 0, None)
    return [shstr_str, o_text, o_data, o_bss, o_rt, o_rd, o_sym, o_str, o_shstr, o_gnu, o_leaf]

# Extract optional tail metadata slot `(text-sec-name text-align explicit-sizes-map)` from `bundle`, defaulting to `(".text" 32 nil)`.
# local
def xa_obj_elf_tail_meta(bundle):
    tail_2 = xa_obj_bss_drop(bundle, 15)
    m = (head(tail_2) if (pairp(tail_2) and pairp(head(tail_2))) else None)
    sec = (nth(0, m) if (pairp(m) and stringp(nth(0, m)) and (al_len(nth(0, m)) > 0)) else ".text")
    al = (nth(1, m) if (pairp(m) and pairp(tail(m)) and numberp(nth(1, m)) and (nth(1, m) > 0)) else 32)
    szm = (nth(2, m) if (pairp(m) and pairp(tail(m)) and pairp(tail(tail(m)))) else None)
    return [sec, al, szm]

# Map ELF64 section index (1, 2, 3) back to its logical section name for mismatch diagnostics.
# local
def xa_obj_elf_shndx_name(shndx):
    if al_num_eq(shndx, 1):
        return "text"
    elif al_num_eq(shndx, 2):
        return "data"
    else:
        return "bss"

# Single-pass local symbol indexer: validates bounds, stores `name -> (shndx . off)` in `m`, and collects code-entry func offsets.
# local
def xa_obj_elf_index_locals_fast(defs, text_sz, data_sz, bss_sz, m, foffs):
    if (defs is None):
        return cons(m, foffs)
    else:
        d = head(defs)
        nm = head(d)
        r1 = tail(d)
        sec = head(r1)
        r2 = tail(r1)
        off = head(r2)
        r3 = tail(r2)
        sz = head(r3)
        kind = head(tail(r3))
        shndx = xa_obj_elf_sec_shndx(sec)
        lim = (text_sz if al_num_eq(shndx, 1) else (data_sz if al_num_eq(shndx, 2) else bss_sz))
        if (xa_obj_sym_name_valid_p(nm) is None):
            raise RuntimeError("xa-obj-elf-emit: local symbol name must be non-empty and contain no NUL bytes")
        elif ((off < 0) or (off > lim) or (sz < 0) or ((off + sz) > lim)):
            raise RuntimeError(("xa-obj-elf-emit: local symbol out of section bounds: " + nm))
        else:
            foffs1 = (
                cons(off, foffs)
                if (al_num_eq(shndx, 1) and
                    al_num_eq(xa_obj_elf_sym_type(kind), 2) and
                    (not ((al_len(nm) >= 1) and al_num_eq(al_at(nm, 0), 46))))
                else foffs
            )
            return xa_obj_elf_index_locals_fast(tail(defs), text_sz, data_sz, bss_sz, map_put(m, nm, cons(shndx, off)), foffs1)

# Single-pass global symbol validator: checks duplicates/bounds and collects code-entry func offsets into `foffs`.
# local
def xa_obj_elf_check_globals_fast(defs, text_sz, data_sz, bss_sz, seen, foffs):
    if (defs is None):
        return cons(seen, foffs)
    else:
        d = head(defs)
        nm = head(d)
        r1 = tail(d)
        sec = head(r1)
        r2 = tail(r1)
        off = head(r2)
        r3 = tail(r2)
        sz = head(r3)
        kind = head(tail(r3))
        shndx = xa_obj_elf_sec_shndx(sec)
        lim = (text_sz if al_num_eq(shndx, 1) else (data_sz if al_num_eq(shndx, 2) else bss_sz))
        if (xa_obj_sym_name_valid_p(nm) is None):
            raise RuntimeError("xa-obj-elf-emit: global symbol name must be non-empty and contain no NUL bytes")
        elif (nm in seen):
            raise RuntimeError(("xa-obj-elf-emit: duplicate global symbol: " + nm))
        elif ((off < 0) or (off > lim) or (sz < 0) or ((off + sz) > lim)):
            raise RuntimeError(("xa-obj-elf-emit: global symbol out of section bounds: " + nm))
        else:
            foffs1 = (
                cons(off, foffs)
                if (al_num_eq(shndx, 1) and
                    al_num_eq(xa_obj_elf_sym_type(kind), 2) and
                    (not ((al_len(nm) >= 1) and al_num_eq(al_at(nm, 0), 46))))
                else foffs
            )
            return xa_obj_elf_check_globals_fast(tail(defs), text_sz, data_sz, bss_sz, map_put(seen, nm, True), foffs1)

# Fused single-pass defined-symbol emitter: optionally filters locals, sizes zero-size entry funcs (honoring explicit-sz-m),
# interns names into `.strtab`, and packs 24-byte `Elf64_Sym` chunks without intermediate list or state-tuple allocations.
# local
def xa_obj_elf_emit_syms_fast(defs, bind, gseen, nxt, explicit_sz_m, filter_p, om, str_off, sblk, sn, sdone, yblk, yn, ydone, cnt, nul):
    if (defs is None):
        return [cnt, om, str_off, sblk, sn, sdone, yblk, yn, ydone]
    else:
        d = head(defs)
        nm = head(d)
        if (al_truthy(filter_p) and ((nm in gseen) or al_truthy(xa_obj_elf_private_lbl_p(nm)))):
            return xa_obj_elf_emit_syms_fast(tail(defs), bind, gseen, nxt, explicit_sz_m, filter_p, om, str_off, sblk, sn, sdone, yblk, yn, ydone, cnt, nul)
        else:
            r1 = tail(d)
            shndx = xa_obj_elf_sec_shndx(head(r1))
            r2 = tail(r1)
            off = head(r2)
            r3 = tail(r2)
            sz0 = head(r3)
            r4 = tail(r3)
            stt = xa_obj_elf_sym_type(head(r4))
            dnm = (head(tail(r4)) if (al_num_eq(bind, 0) and pairp(tail(r4))) else nm)
            ex = (explicit_sz_m.get(nm) if ((not (explicit_sz_m is None)) and (nm in explicit_sz_m)) else None)
            nx = (
                nxt.get(off)
                if ((ex is None) and
                    al_equal(sz0, 0) and
                    al_num_eq(stt, 2) and
                    al_num_eq(shndx, 1) and
                    stringp(nm) and
                    (not ((al_len(nm) >= 1) and al_num_eq(al_at(nm, 0), 46))))
                else None
            )
            sz = (ex if numberp(ex) else ((nx - off) if (numberp(nx) and (nx > off)) else sz0))
            hit = om.get(dnm)
            st_name = (str_off if (hit is None) else hit)
            om1 = (map_put(om, dnm, str_off) if (hit is None) else om)
            str_off1 = (al_wrap((str_off + al_wrap((al_len(dnm) + 1)))) if (hit is None) else str_off)
            sflush = (al_bool((hit is None)) and al_bool((sn >= 1024)))
            sdone1 = (xa_obj_elf_close_blk(sblk, sdone) if al_truthy(sflush) else sdone)
            sblk0 = (None if al_truthy(sflush) else sblk)
            sblk1 = (cons(nul, cons(dnm, sblk0)) if (hit is None) else sblk)
            sn1 = (al_wrap(((0 if al_truthy(sflush) else sn) + 2)) if (hit is None) else sn)
            yflush = al_bool((yn >= 512))
            ydone1 = (xa_obj_elf_close_blk(yblk, ydone) if al_truthy(yflush) else ydone)
            yblk0 = (None if al_truthy(yflush) else yblk)
            w1 = ((al_wrap((bind << 4)) | stt) | al_wrap((shndx << 16)))
            yblk1 = cons(bytes_u64(sz), cons(bytes_u64(off), cons(bytes_u32(w1), cons(bytes_u32(st_name), yblk0))))
            return xa_obj_elf_emit_syms_fast(tail(defs), bind, gseen, nxt, explicit_sz_m, filter_p, om1, str_off1, sblk1, sn1, sdone1, yblk1, al_wrap(((0 if al_truthy(yflush) else yn) + 1)), ydone1, al_wrap((cnt + 1)), nul)

# Fused single-pass external undefined symbol emitter: indexes `ext-idx-m`, interns names, and packs `Elf64_Sym` chunks.
# local
def xa_obj_elf_emit_exts_fast(exts, idx, ext_idx_m, om, str_off, sblk, sn, sdone, yblk, yn, ydone, nul):
    if (exts is None):
        return [
            ext_idx_m,
            xa_obj_elf_join_done(xa_obj_elf_close_blk(yblk, ydone)),
            xa_obj_elf_join_done(xa_obj_elf_close_blk(sblk, sdone)),
            str_off
        ]
    else:
        nm = head(exts)
        hit = om.get(nm)
        st_name = (str_off if (hit is None) else hit)
        om1 = (map_put(om, nm, str_off) if (hit is None) else om)
        str_off1 = (al_wrap((str_off + al_wrap((al_len(nm) + 1)))) if (hit is None) else str_off)
        sflush = (al_bool((hit is None)) and al_bool((sn >= 1024)))
        sdone1 = (xa_obj_elf_close_blk(sblk, sdone) if al_truthy(sflush) else sdone)
        sblk0 = (None if al_truthy(sflush) else sblk)
        sblk1 = (cons(nul, cons(nm, sblk0)) if (hit is None) else sblk)
        sn1 = (al_wrap(((0 if al_truthy(sflush) else sn) + 2)) if (hit is None) else sn)
        yflush = al_bool((yn >= 512))
        ydone1 = (xa_obj_elf_close_blk(yblk, ydone) if al_truthy(yflush) else ydone)
        yblk0 = (None if al_truthy(yflush) else yblk)
        z8 = bytes_u64(0)
        yblk1 = cons(z8, cons(z8, cons(bytes_u32(16), cons(bytes_u32(st_name), yblk0))))
        return xa_obj_elf_emit_exts_fast(tail(exts), al_wrap((idx + 1)), map_put(ext_idx_m, nm, idx), om1, str_off1, sblk1, sn1, sdone1, yblk1, al_wrap(((0 if al_truthy(yflush) else yn) + 1)), ydone1, nul)

# Resolve an internal relocation against the compact `name -> (shndx . off)` map with exact section validation.
# local
def xa_obj_elf_resolve_local_fast(skind, sname, local_m):
    lr = local_m.get(sname)
    if (lr is None):
        raise RuntimeError(("xa-obj-elf-emit: unresolved internal reloc symbol: " + sname))
    else:
        want = xa_obj_elf_sec_shndx(skind)
        if (not al_num_eq(head(lr), want)):
            raise RuntimeError(("xa-obj-elf-emit: section mismatch for symbol " + (sname + (": expected " + (str(skind) + (", got " + xa_obj_elf_shndx_name(head(lr))))))))
        else:
            return lr

# Fused zero-tuple x86-64 `.rela.text` emitter writing directly to bounded 512-entry blocks.
# local
def xa_obj_elf_emit_x64_trelocs_fast(trelocs, text_sz, local_m, ext_idx_m, blk, nblk, done):
    if (trelocs is None):
        return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    else:
        r = head(trelocs)
        off = head(r)
        r1 = tail(r)
        kind = head(r1)
        r2 = tail(r1)
        skind = head(r2)
        r3 = tail(r2)
        sname = head(r3)
        r4 = tail(r3)
        addend = head(r4)
        nextoff = head(tail(r4))
        delta = (al_wrap((nextoff - off)) if (nextoff > off) else 4)
        if ((off < 0) or ((off + 4) > text_sz)):
            raise RuntimeError(("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: " + str(off)))
        else:
            rtype = (4 if (al_eq(kind, sym("x64-plt32")) or al_equal(kind, "x64-plt32")) else (2 if (al_eq(kind, sym("x64-pc32")) or al_equal(kind, "x64-pc32")) else raise_err(("xa-obj-elf-emit: unsupported x86-64 text reloc kind: " + str(kind)))))
            is_ext = (al_eq(skind, sym("ext")) or al_equal(skind, "ext"))
            lr = (None if al_truthy(is_ext) else xa_obj_elf_resolve_local_fast(skind, sname, local_m))
            sidx = (xa_obj_elf_resolve_ext(sname, ext_idx_m) if al_truthy(is_ext) else head(lr))
            ra = ((addend - delta) if al_truthy(is_ext) else ((tail(lr) + addend) - delta))
            _chk = xa_obj_elf_chk_pic_addend(ra, sname)
            flush = al_bool((nblk >= 512))
            done1 = (xa_obj_elf_close_blk(blk, done) if al_truthy(flush) else done)
            blk0 = (None if al_truthy(flush) else blk)
            blk1 = cons(bytes_u64(ra), cons(bytes_u32(sidx), cons(bytes_u32(rtype), cons(bytes_u64(off), blk0))))
            return xa_obj_elf_emit_x64_trelocs_fast(tail(trelocs), text_sz, local_m, ext_idx_m, blk1, al_wrap(((0 if al_truthy(flush) else nblk) + 1)), done1)

# Map an AArch64 relocation kind to `(rtype . allow-ext-p)`, failing closed on unsupported kinds.
# local
def xa_obj_elf_a64_kind_info(kind):
    if (al_eq(kind, sym("a64-call26")) or al_equal(kind, "a64-call26")):
        return cons(283, True)
    elif (al_eq(kind, sym("a64-jump26")) or al_equal(kind, "a64-jump26")):
        return cons(282, True)
    elif (al_eq(kind, sym("a64-adrp")) or al_equal(kind, "a64-adrp")):
        return cons(275, None)
    elif (al_eq(kind, sym("a64-add-lo12")) or al_equal(kind, "a64-add-lo12")):
        return cons(277, None)
    elif (al_eq(kind, sym("a64-ldst64-lo12")) or al_equal(kind, "a64-ldst64-lo12")):
        return cons(286, None)
    elif (al_eq(kind, sym("a64-ldst32-lo12")) or al_equal(kind, "a64-ldst32-lo12")):
        return cons(285, None)
    elif (al_eq(kind, sym("a64-ldst16-lo12")) or al_equal(kind, "a64-ldst16-lo12")):
        return cons(284, None)
    elif (al_eq(kind, sym("a64-ldst8-lo12")) or al_equal(kind, "a64-ldst8-lo12")):
        return cons(278, None)
    else:
        raise RuntimeError(("xa-obj-elf-emit: unsupported AArch64 text reloc kind: " + str(kind)))

# Fused zero-tuple AArch64 `.rela.text` emitter writing directly to bounded 512-entry blocks.
# local
def xa_obj_elf_emit_a64_trelocs_fast(trelocs, text_sz, local_m, ext_idx_m, blk, nblk, done):
    if (trelocs is None):
        return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    else:
        r = head(trelocs)
        off = head(r)
        r1 = tail(r)
        kind = head(r1)
        r2 = tail(r1)
        skind = head(r2)
        r3 = tail(r2)
        sname = head(r3)
        addend = head(tail(r3))
        if ((off < 0) or ((off + 4) > text_sz) or (not al_num_eq((off & 3), 0))):
            raise RuntimeError(("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: " + str(off)))
        else:
            ki = xa_obj_elf_a64_kind_info(kind)
            rtype = head(ki)
            is_ext = ((al_eq(skind, sym("ext")) or al_equal(skind, "ext")) if al_truthy(tail(ki)) else None)
            lr = (None if al_truthy(is_ext) else xa_obj_elf_resolve_local_fast(skind, sname, local_m))
            sidx = (xa_obj_elf_resolve_ext(sname, ext_idx_m) if al_truthy(is_ext) else head(lr))
            ra = (addend if al_truthy(is_ext) else (tail(lr) + addend))
            _align = (raise_err(("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: " + sname)) if (al_num_eq(rtype, 286) and (not al_num_eq((ra & 7), 0))) else (raise_err(("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: " + sname)) if (al_num_eq(rtype, 285) and (not al_num_eq((ra & 3), 0))) else (raise_err(("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: " + sname)) if (al_num_eq(rtype, 284) and (not al_num_eq((ra & 1), 0))) else None)))
            _chk = xa_obj_elf_chk_pic_addend(ra, sname)
            flush = al_bool((nblk >= 512))
            done1 = (xa_obj_elf_close_blk(blk, done) if al_truthy(flush) else done)
            blk0 = (None if al_truthy(flush) else blk)
            blk1 = cons(bytes_u64(ra), cons(bytes_u32(sidx), cons(bytes_u32(rtype), cons(bytes_u64(off), blk0))))
            return xa_obj_elf_emit_a64_trelocs_fast(tail(trelocs), text_sz, local_m, ext_idx_m, blk1, al_wrap(((0 if al_truthy(flush) else nblk) + 1)), done1)

# Fused zero-tuple `.rela.data` emitter writing directly to bounded 512-entry blocks.
# local
def xa_obj_elf_emit_drelocs_fast(drelocs, rtype_s, data_sz, local_m, ext_idx_m, blk, nblk, done):
    if (drelocs is None):
        return xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    else:
        r = head(drelocs)
        off = head(r)
        r1 = tail(r)
        skind = head(r1)
        r2 = tail(r1)
        sname = head(r2)
        addend = head(tail(r2))
        if ((off < 0) or ((off + 8) > data_sz)):
            raise RuntimeError(("xa-obj-elf-emit: data reloc offset out of bounds: " + str(off)))
        else:
            is_ext = (al_eq(skind, sym("ext")) or al_equal(skind, "ext"))
            lr = (None if al_truthy(is_ext) else xa_obj_elf_resolve_local_fast(skind, sname, local_m))
            sidx = (xa_obj_elf_resolve_ext(sname, ext_idx_m) if al_truthy(is_ext) else head(lr))
            ra = (addend if al_truthy(is_ext) else (tail(lr) + addend))
            flush = al_bool((nblk >= 512))
            done1 = (xa_obj_elf_close_blk(blk, done) if al_truthy(flush) else done)
            blk0 = (None if al_truthy(flush) else blk)
            blk1 = cons(xa_obj_elf_u64_str(ra), cons(bytes_u32(sidx), cons(rtype_s, cons(bytes_u64(off), blk0))))
            return xa_obj_elf_emit_drelocs_fast(tail(drelocs), rtype_s, data_sz, local_m, ext_idx_m, blk1, al_wrap(((0 if al_truthy(flush) else nblk) + 1)), done1)

# Emit a standard ELF64 relocatable object (ET_REL) as one flat byte string from an ObjBundle (x86-64 or AArch64).
# Sections, relocations, symbols, and strings stream into bounded string blocks to avoid per-byte cons OOM on large objects.
def xa_obj_elf_emit(bundle0):
    bundle = xa_obj_prune_bss_bundle(bundle0)
    tmeta = xa_obj_elf_tail_meta(bundle)
    text_sec_name = nth(0, tmeta)
    text_align = nth(1, tmeta)
    explicit_sz_m = nth(2, tmeta)
    arch = xa_obj_b_arch(bundle)
    text_p = xa_obj_b_text(bundle)
    data_p = xa_obj_b_data(bundle)
    bss_sz = xa_obj_b_bss(bundle)
    trelocs = xa_obj_b_trelocs(bundle)
    drelocs = xa_obj_b_drelocs(bundle)
    local_defs = xa_obj_b_locals(bundle)
    global_defs = xa_obj_b_globals(bundle)
    raw_exts = xa_obj_b_exts(bundle)
    is_x64 = al_equal(arch, "x86-64")
    is_a64 = al_equal(arch, "aarch64")
    e_machine = (62 if al_truthy(is_x64) else (183 if al_truthy(is_a64) else raise_err(("xa-obj-elf-emit: unsupported arch " + str(arch)))))
    text_str = xa_obj_elf_payload_str(text_p)
    data_str = xa_obj_elf_payload_str(data_p)
    text_sz = al_len(text_str)
    data_sz = al_len(data_str)
    _ = (
        raise_err("xa-obj-elf-emit: section size exceeds small-PIC 2 GiB limit")
        if ((bss_sz < 0) or (text_sz > 2147483647) or (data_sz > 2147483647) or (bss_sz > 2147483647))
        else True
    )
    ext_syms = xa_obj_elf_sort_unique_strs(raw_exts, None)
    gpair = xa_obj_elf_check_globals_fast(global_defs, text_sz, data_sz, bss_sz, {}, None)
    gseen = head(gpair)
    lpair = xa_obj_elf_index_locals_fast(local_defs, text_sz, data_sz, bss_sz, {}, tail(gpair))
    local_m = head(lpair)
    __2 = xa_obj_elf_check_exts(ext_syms, gseen)
    nxt = xa_obj_elf_next_map(xa_obj_elf_sort_ints(tail(lpair)), text_sz, {})
    nul = bytes_byte(0)
    z8 = bytes_u64(0)
    z4 = bytes_u32(0)
    sym0_blk = [
        z8,
        z8,
        bytes_u32(196611),
        z4,
        z8,
        z8,
        bytes_u32(131075),
        z4,
        z8,
        z8,
        bytes_u32(65539),
        z4,
        z8,
        z8,
        z4,
        z4
    ]
    loc_r = xa_obj_elf_emit_syms_fast(local_defs, 0, gseen, nxt, explicit_sz_m, True, {}, 1, [nul], 1, None, sym0_blk, 4, None, 0, nul)
    first_global = al_wrap((4 + head(loc_r)))
    glob_r = xa_obj_elf_emit_syms_fast(global_defs, 1, gseen, nxt, explicit_sz_m, None, nth(1, loc_r), nth(2, loc_r), nth(3, loc_r), nth(4, loc_r), nth(5, loc_r), nth(6, loc_r), nth(7, loc_r), nth(8, loc_r), 0, nul)
    ext_start = al_wrap((first_global + head(glob_r)))
    ext_r = xa_obj_elf_emit_exts_fast(ext_syms, ext_start, {}, nth(1, glob_r), nth(2, glob_r), nth(3, glob_r), nth(4, glob_r), nth(5, glob_r), nth(6, glob_r), nth(7, glob_r), nth(8, glob_r), nul)
    ext_idx_m = head(ext_r)
    sym_str = head(tail(ext_r))
    str_str = head(tail(tail(ext_r)))
    str_sz = head(tail(tail(tail(ext_r))))
    sym_sz = al_len(sym_str)
    rt_str = (
        xa_obj_elf_emit_x64_trelocs_fast(trelocs, text_sz, local_m, ext_idx_m, None, 0, None)
        if al_truthy(is_x64)
        else xa_obj_elf_emit_a64_trelocs_fast(trelocs, text_sz, local_m, ext_idx_m, None, 0, None)
    )
    rd_str = xa_obj_elf_emit_drelocs_fast(drelocs, bytes_u32((1 if al_truthy(is_x64) else 257)), data_sz, local_m, ext_idx_m, None, 0, None)
    rt_sz = al_len(rt_str)
    rd_sz = al_len(rd_str)
    leaf_note = (lambda m: (None if (m is None) else xa_obj_leaf_elf_note(m)))(xa_obj_b_leaf_meta(bundle))
    shs = xa_obj_elf_build_shstr(text_sec_name, al_bool((not (leaf_note is None))))
    shstr_str = nth(0, shs)
    shstr_sz = al_len(shstr_str)
    _uchk = (
        raise_err("xa-obj-elf-emit: symbol/string table exceeds 32-bit ELF limit")
        if ((first_global > 4294967295) or (ext_start > 4294967295) or (str_sz > 4294967295))
        else True
    )
    _achk = (
        True
        if (numberp(text_align) and
            (text_align > 0) and
            al_num_eq((text_align & al_wrap((text_align - 1))), 0))
        else raise_err(("xa-obj-elf-emit: text section alignment must be a positive power of two: " + str(text_align)))
    )
    text_off = xa_obj_elf_align(64, text_align)
    pad_ehdr = al_wrap((text_off - 64))
    data_off = xa_obj_elf_align(al_wrap((text_off + text_sz)), 16)
    pad_text = al_wrap((data_off - al_wrap((text_off + text_sz))))
    after_data = al_wrap((data_off + data_sz))
    bss_off = xa_obj_elf_align(after_data, 16)
    rt_off = xa_obj_elf_align(after_data, 8)
    pad_rt = al_wrap((rt_off - after_data))
    rd_off = al_wrap((rt_off + rt_sz))
    sym_off = al_wrap((rd_off + rd_sz))
    str_off = al_wrap((sym_off + sym_sz))
    shstr_off = al_wrap((str_off + str_sz))
    gnustack_off = al_wrap((shstr_off + shstr_sz))
    leaf_off = xa_obj_elf_align(gnustack_off, 4)
    leaf_end = (gnustack_off if (leaf_note is None) else al_wrap((leaf_off + al_len(leaf_note))))
    shdr_off = xa_obj_elf_align(leaf_end, 8)
    pad_shdr = al_wrap((shdr_off - leaf_end))
    ehdr_str = xa_obj_elf_blist_str_loop(reverse(xa_obj_elf_push_ehdr(e_machine, shdr_off, (10 if (leaf_note is None) else 11), 8, None)), None, 0, None)
    shdr_rev = (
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
                                                                                            xa_be_leaf_elf_note_shdr(leaf_note, nth(10, shs), leaf_off, __th_11)
                                                                                    )(xa_obj_elf_push_shdr(nth(9, shs), 1, 0, 0, gnustack_off, 0, 0, 0, 1, 0, __th_10))
                                                                            )(xa_obj_elf_push_shdr(nth(8, shs), 3, 0, 0, shstr_off, shstr_sz, 0, 0, 1, 0, __th_9))
                                                                    )(xa_obj_elf_push_shdr(nth(7, shs), 3, 0, 0, str_off, str_sz, 0, 0, 1, 0, __th_8))
                                                            )(xa_obj_elf_push_shdr(nth(6, shs), 2, 0, 0, sym_off, sym_sz, 7, first_global, 8, 24, __th_7))
                                                    )(xa_obj_elf_push_shdr(nth(5, shs), 4, 64, 0, rd_off, rd_sz, 6, 2, 8, 24, __th_6))
                                            )(xa_obj_elf_push_shdr(nth(4, shs), 4, 64, 0, rt_off, rt_sz, 6, 1, 8, 24, __th_5))
                                    )(xa_obj_elf_push_shdr(nth(3, shs), 8, 3, 0, bss_off, bss_sz, 0, 0, 16, 0, __th_4))
                            )(xa_obj_elf_push_shdr(nth(2, shs), 1, 3, 0, data_off, data_sz, 0, 0, 16, 0, __th_3))
                    )(xa_obj_elf_push_shdr(nth(1, shs), 1, 6, 0, text_off, text_sz, 0, 0, text_align, 0, __th_2))
            )(xa_obj_elf_push_shdr(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, __th_1))
    )(None)
    shdr_str = xa_obj_elf_blist_str_loop(reverse(shdr_rev), None, 0, None)
    return bytes_concat(
        [
            ehdr_str,
            xa_obj_elf_zeros_str(pad_ehdr),
            text_str,
            xa_obj_elf_zeros_str(pad_text),
            data_str,
            xa_obj_elf_zeros_str(pad_rt),
            rt_str,
            rd_str,
            sym_str,
            str_str,
            shstr_str,
            ("" if (leaf_note is None) else xa_obj_elf_zeros_str(al_wrap((leaf_off - gnustack_off)))),
            ("" if (leaf_note is None) else leaf_note),
            xa_obj_elf_zeros_str(pad_shdr),
            shdr_str
        ]
    )

# Convert a list of byte integers (0..255) into a list of 1-byte strings for bytes-concat.
def xa_obj_bytes_to_strs(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_obj_bytes_to_strs(tail(xs), cons(bytes_byte(head(xs)), acc))

# Write a raw object binary string (or byte list, streamed in bounded 4 KiB blocks) directly to disk at path.
# !caps: !fs-rw
def xa_obj_write_file(path, byte_list):
    bin = (byte_list if stringp(byte_list) else xa_obj_elf_blist_str_loop(byte_list, None, 0, None))
    return write_file(path, bin)

# Report whether GPR `r` is a SysV callee-saved register allowed in a framed prologue save list (excluding rbp/rsp).
# local
def xa_ffi_cstr_csave_reg_p(r):
    return (xa_be_x64_leaf_in_p(r, [3, 12, 13, 14, 15]) if numberp(r) else None)

# Report whether GPR `r` is volatile or saved by the function's own prologue.
# local
def xa_ffi_cstr_reg_ok_p(r, allowed):
    return (
        al_or(xa_be_x64_leaf_reg_ok_p(r), lambda: xa_be_x64_leaf_in_p(r, allowed))
        if numberp(r)
        else None
    )

# Parse optional counted/NHR frame prologue right after entry label & stripped stack guard.
# Returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
# local
def xa_ffi_cstr_parse_pro_push(xs, slot_off, saved, pro):
    if (pairp(xs) and
        pairp(head(xs)) and
        al_equal(head(head(xs)), 18) and
        al_truthy(xa_ffi_cstr_csave_reg_p(nth(1, head(xs))))):
        return xa_ffi_cstr_parse_pro_push(tail(xs), al_wrap((slot_off - 8)), cons(cons(nth(1, head(xs)), slot_off), saved), cons(head(xs), pro))
    elif (pairp(xs) and pairp(head(xs)) and al_equal(head(head(xs)), 20) and numberp(nth(1, head(xs)))):
        return xa_ffi_cstr_parse_pro_push(tail(xs), al_wrap((slot_off - 8)), saved, cons(head(xs), pro))
    else:
        return [xs, saved, pro]

# Parse optional `sub rsp, imm` and raw callee-saved saves `mov [rbp + neg], reg` at end of prologue.
# local
def xa_ffi_cstr_parse_pro_raw(xs, saved, pro):
    if (pairp(xs) and
        pairp(head(xs)) and
        al_equal(head(head(xs)), 3) and
        al_equal(nth(1, head(xs)), 5) and
        numberp(nth(2, head(xs))) and
        (nth(2, head(xs)) < 0) and
        al_truthy(xa_ffi_cstr_csave_reg_p(nth(3, head(xs))))):
        return xa_ffi_cstr_parse_pro_raw(tail(xs), cons(cons(nth(3, head(xs)), nth(2, head(xs))), saved), cons(head(xs), pro))
    elif (pairp(xs) and
        pairp(head(xs)) and
        al_equal(head(head(xs)), 142) and
        al_equal(nth(1, head(xs)), 5) and
        numberp(nth(2, head(xs))) and
        (nth(2, head(xs)) < 0)):
        return xa_ffi_cstr_parse_pro_raw(tail(xs), saved, cons(head(xs), pro))
    else:
        return [xs, saved, pro]

# Parse optional standard Alien frame prologue from `xs`; returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
# local
def xa_ffi_cstr_parse_prologue(xs):
    if (not (pairp(xs) and al_equal(head(xs), [18, 5]))):
        return [None, None, None, xs]
    elif (not (pairp(tail(xs)) and
        al_equal(nth(1, xs), [1, 5, 4]) and
        pairp(tail(tail(xs))) and
        pairp(nth(2, xs)) and
        al_equal(head(nth(2, xs)), 20))):
        return sym("fail")
    else:
        p0 = [nth(2, xs), nth(1, xs), nth(0, xs)]
        p1 = xa_ffi_cstr_parse_pro_push(tail(tail(tail(xs))), -16, None, p0)
        r1 = nth(0, p1)
        has_sub = (
            pairp(r1) and
            (
                pairp(head(r1)) and
                (
                    al_equal(head(head(r1)), 12) and
                    (
                        al_equal(nth(1, head(r1)), 4) and
                        (
                            numberp(nth(2, head(r1))) and
                            (al_bool((nth(2, head(r1)) > 0)) and al_bool((nth(2, head(r1)) <= 2048)))
                        )
                    )
                )
            )
        )
        r2 = (tail(r1) if al_truthy(has_sub) else r1)
        pro2 = (cons(head(r1), nth(2, p1)) if al_truthy(has_sub) else nth(2, p1))
        p2 = xa_ffi_cstr_parse_pro_raw(r2, nth(1, p1), pro2)
        return [True, reverse(nth(1, p2)), reverse(nth(2, p2)), nth(0, p2)]

# Extract just the register numbers from `saved-pairs` `((reg . off) ...)`.
# local
def xa_ffi_cstr_saved_regs(pairs, acc):
    if (pairs is None):
        return acc
    else:
        return xa_ffi_cstr_saved_regs(tail(pairs), cons(head(head(pairs)), acc))

# Check whether a non-entry MIR block unconditionally executes a cold bailout `call`/`jmp` before any other exit.
# local
def xa_ffi_cstr_mir_bail_blk_p(xs):
    if (xs is None):
        return None
    elif al_truthy(xa_be_x64_leaf_stack_chk_p(xs)):
        return xa_ffi_cstr_mir_bail_blk_p(tail(tail(tail(xs))))
    elif (not pairp(head(xs))):
        return None
    else:
        op = head(head(xs))
        if (al_equal(op, 9) or al_equal(op, 7)):
            return xa_ffi_cstr_rt_bail_p(nth(1, head(xs)))
        elif (al_equal(op, 5) or al_equal(op, 6) or al_equal(op, 8) or al_equal(op, 21)):
            return None
        else:
            return xa_ffi_cstr_mir_bail_blk_p(tail(xs))

# Map MIR call/tail-jump target `tgt` to either a whitelisted `rt_lib_cstr_*` helper or a cloned user label in `cl-map`.
# local
def xa_ffi_cstr_map_callee(tgt, cl_map):
    rt = xa_ffi_cstr_rt_map(tgt)
    if (not (rt is None)):
        return rt
    else:
        return cl_map.get(tgt)

# Report whether flags in `live` are dead starting at `xs` (supporting frame/string loads and calls).
# local
def xa_ffi_cstr_flags_dead_p(xs, live, tails, seen):
    if (live is None):
        return True
    elif ((xs is None) or (not pairp(head(xs)))):
        return None
    elif (al_equal(head(head(xs)), 21) or al_equal(head(head(xs)), 9)):
        return True
    elif al_equal(head(head(xs)), 0):
        if (nth(1, head(xs)) in seen):
            return None
        else:
            return xa_ffi_cstr_flags_dead_p(tail(xs), live, tails, map_put(seen, nth(1, head(xs)), True))
    elif al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [7, 8])):
        tg = nth(1, head(xs))
        if (tg in seen):
            return None
        elif (tg in tails):
            return xa_ffi_cstr_flags_dead_p(tails.get(tg), live, tails, map_put(seen, tg, True))
        else:
            return True
    elif al_truthy(xa_be_x64_leaf_flags_use_p(head(xs))):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [2, 3, 15, 18, 19, 20, 38, 40, 142])):
        return xa_ffi_cstr_flags_dead_p(tail(xs), live, tails, seen)
    elif al_truthy(xa_be_x64_leaf_in_p(
        head(head(xs)),
        [
            1,
            4,
            10,
            11,
            12,
            13,
            14,
            16,
            22,
            23,
            24,
            25,
            26,
            27,
            28,
            31,
            32,
            33,
            34,
            35,
            36,
            37,
            51,
            191,
            56,
            57,
            58,
            61,
            62,
            67,
            69,
            77,
            78,
            79,
            80,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            92,
            94,
            152,
            168,
            184,
            185,
            189,
            195,
            137,
            183,
            138,
            207,
            139,
            141,
            145,
            148,
            163,
            262
        ]
    )):
        return xa_ffi_cstr_flags_dead_p(tail(xs), xa_be_x64_leaf_minus(live, xa_be_x64_leaf_flags_def(head(xs)), None), tails, seen)
    else:
        return None

# Report whether MIR instruction `ins` may read GPR `r` (supporting memory loads/stores, calls, and frame ops).
# local
def xa_ffi_cstr_reads_reg_p(ins, r):
    op = head(ins)
    if al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            0,
            4,
            5,
            6,
            7,
            8,
            15,
            16,
            19,
            20,
            21,
            51,
            80,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            94,
            152,
            168,
            184,
            185,
            191,
            195,
            262
        ]
    )):
        return None
    elif al_equal(op, 9):
        return xa_be_x64_leaf_reg_ok_p(r)
    elif (al_equal(op, 2) or al_equal(op, 38)):
        return al_equal(nth(2, ins), r)
    elif al_equal(op, 3):
        return (al_equal(nth(1, ins), r) or al_equal(nth(3, ins), r))
    elif (al_equal(op, 142) or al_equal(op, 18)):
        return al_equal(nth(1, ins), r)
    elif al_equal(op, 40):
        return (al_equal(nth(2, ins), r) or al_equal(nth(3, ins), r))
    else:
        return xa_be_x64_leaf_reads_reg_p(ins, r)

# Report whether MIR instruction `ins` may write GPR `r`.
# local
def xa_ffi_cstr_writes_reg_p(ins, r):
    op = head(ins)
    if al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            0,
            3,
            5,
            6,
            7,
            8,
            10,
            13,
            18,
            20,
            21,
            22,
            28,
            51,
            79,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            92,
            94,
            142,
            152,
            168,
            184,
            185,
            191,
            195,
            262
        ]
    )):
        return None
    elif al_equal(op, 9):
        return xa_be_x64_leaf_reg_ok_p(r)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [76, 140, 145])):
        return al_equal(nth(2, ins), r)
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            1,
            2,
            4,
            11,
            12,
            14,
            15,
            16,
            19,
            23,
            24,
            25,
            26,
            27,
            29,
            30,
            31,
            32,
            33,
            34,
            35,
            36,
            37,
            38,
            40,
            56,
            57,
            58,
            61,
            62,
            67,
            69,
            77,
            78,
            80,
            137,
            138,
            139,
            141,
            148,
            163,
            183,
            189,
            207
        ]
    )):
        return al_equal(nth(1, ins), r)
    else:
        return True

# Report whether MIR instruction `ins` unconditionally overwrites GPR `r` without reading `r`.
# local
def xa_ffi_cstr_defs_reg_p(ins, r):
    op = head(ins)
    if al_equal(op, 9):
        return (
            (
                al_bool((not al_equal(r, 7))) and
                (
                    al_bool((not al_equal(r, 6))) and
                    (
                        al_bool((not al_equal(r, 2))) and
                        (
                            al_bool((not al_equal(r, 1))) and
                            (al_bool((not al_equal(r, 8))) and al_bool((not al_equal(r, 9))))
                        )
                    )
                )
            )
            if al_truthy(xa_be_x64_leaf_reg_ok_p(r))
            else None
        )
    elif (al_equal(op, 15) or al_equal(op, 70)):
        return al_equal(nth(1, ins), r)
    elif (al_equal(op, 2) or al_equal(op, 38)):
        return (al_equal(nth(1, ins), r) and al_bool((not al_equal(nth(2, ins), r))))
    elif al_equal(op, 40):
        return (
            al_equal(nth(1, ins), r) and
            (al_bool((not al_equal(nth(2, ins), r))) and al_bool((not al_equal(nth(3, ins), r))))
        )
    else:
        return xa_be_x64_leaf_pure_def_p(ins, r)

# Worklist check proving GPR `r` is dead on every path in `wl` (fails closed at end-of-stream).
# local
def xa_ffi_cstr_reg_dead_wl(wl, r, tails, seen):
    if (wl is None):
        return True
    else:
        xs = head(wl)
        rest = tail(wl)
        if ((xs is None) or (not pairp(head(xs)))):
            return None
        elif ((al_equal(r, 0) or al_equal(r, 10) or al_equal(r, 11)) and
            al_truthy(xa_ffi_cstr_mir_bail_blk_p(xs))):
            return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
        elif al_equal(head(head(xs)), 21):
            if al_equal(r, 0):
                return None
            else:
                return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
        elif al_equal(head(head(xs)), 9):
            if (al_equal(r, 10) or al_equal(r, 11) or al_equal(r, 0)):
                return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            else:
                return None
        elif al_equal(head(head(xs)), 0):
            l = nth(1, head(xs))
            if (l in seen):
                return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            else:
                return xa_ffi_cstr_reg_dead_wl(cons(tail(xs), rest), r, tails, map_put(seen, l, True))
        elif al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [7, 8])):
            tg = nth(1, head(xs))
            if (tg in seen):
                return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            elif (tg in tails):
                return xa_ffi_cstr_reg_dead_wl(cons(tails.get(tg), rest), r, tails, map_put(seen, tg, True))
            elif (al_equal(r, 0) or al_equal(r, 10) or al_equal(r, 11)):
                return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            else:
                return None
        elif al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [5, 6])):
            tg = nth(2, head(xs))
            wl1 = cons(tail(xs), rest)
            if (tg in seen):
                return xa_ffi_cstr_reg_dead_wl(wl1, r, tails, seen)
            elif (tg in tails):
                return xa_ffi_cstr_reg_dead_wl(cons(tails.get(tg), wl1), r, tails, map_put(seen, tg, True))
            else:
                return None
        elif al_truthy(xa_ffi_cstr_reads_reg_p(head(xs), r)):
            return None
        elif al_truthy(xa_ffi_cstr_defs_reg_p(head(xs), r)):
            return xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
        else:
            return xa_ffi_cstr_reg_dead_wl(cons(tail(xs), rest), r, tails, seen)

# Prune redundant tag-2 checks (`lea tmp, [reg - 2]; test tmp, 7; jne trap`) at entry for proven `c-str` arg regs.
# local
def xa_ffi_cstr_strip_tag2(xs, cregs, tails, acc):
    if ((cregs is None) or (xs is None) or (not pairp(head(xs)))):
        return xa_rev_prepend(acc, xs)
    elif (pairp(tail(xs)) and
        pairp(tail(tail(xs))) and
        pairp(nth(1, xs)) and
        pairp(nth(2, xs)) and
        al_equal(head(head(xs)), 14) and
        al_truthy(xa_be_x64_leaf_in_p(nth(2, head(xs)), cregs)) and
        al_equal(nth(3, head(xs)), -2) and
        al_equal(head(nth(1, xs)), 13) and
        al_equal(nth(1, nth(1, xs)), nth(1, head(xs))) and
        al_equal(nth(2, nth(1, xs)), 7) and
        al_truthy(xa_be_x64_leaf_in_p(head(nth(2, xs)), [5, 6])) and
        al_equal(nth(1, nth(2, xs)), "ne")):
        tmp = nth(1, head(xs))
        rest = tail(tail(tail(xs)))
        if ((not al_truthy(xa_be_x64_leaf_in_p(tmp, cregs))) and
            al_truthy(xa_ffi_cstr_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, {})) and
            al_truthy(xa_ffi_cstr_reg_dead_wl([rest], tmp, tails, {}))):
            return xa_ffi_cstr_strip_tag2(rest, cregs, tails, acc)
        else:
            return xa_rev_prepend(acc, xs)
    elif al_equal(head(head(xs)), 1):
        dst = nth(1, head(xs))
        src = nth(2, head(xs))
        cr1 = xa_be_x64_leaf_drop_reg(dst, cregs, None)
        cr2 = (cons(dst, cr1) if al_truthy(xa_be_x64_leaf_in_p(src, cregs)) else cr1)
        return xa_ffi_cstr_strip_tag2(tail(xs), cr2, tails, cons(head(xs), acc))
    else:
        return xa_rev_prepend(acc, xs)

# Check whether a single reachable non-bailout block permits dropping an empty `rbp` frame (no rbp spills, tail calls only).
# local
def xa_ffi_cstr_ef_insts_ok_p(xs, cl_map):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        rest = tail(xs)
        op = (head(ins) if pairp(ins) else None)
        if (al_equal(op, 9) and
            (not (xa_ffi_cstr_map_callee(nth(1, ins), cl_map) is None)) and
            pairp(rest) and
            al_equal(head(rest), [1, 4, 5]) and
            pairp(tail(rest)) and
            al_equal(nth(1, rest), [19, 5]) and
            pairp(tail(tail(rest))) and
            al_equal(nth(2, rest), [21])):
            return True
        elif al_equal(op, 9):
            return None
        elif (al_equal(ins, [1, 4, 5]) and pairp(rest) and al_equal(head(rest), [19, 5])):
            return True
        elif ((al_equal(op, 2) and al_equal(nth(2, ins), 5)) or
            ((al_equal(op, 3) or al_equal(op, 142)) and al_equal(nth(1, ins), 5))):
            return None
        else:
            return xa_ffi_cstr_ef_insts_ok_p(rest, cl_map)

# Check whether all reachable non-bailout blocks of a zero-callee-save framed function allow empty-frame elimination.
# local
def xa_ffi_cstr_empty_frame_ok_p(blks, seen, bail_bm, cl_map):
    if (blks is None):
        return True
    elif ((seen.get(head(head(blks))) is None) or al_truthy(bail_bm.get(head(head(blks))))):
        return xa_ffi_cstr_empty_frame_ok_p(tail(blks), seen, bail_bm, cl_map)
    elif al_truthy(xa_ffi_cstr_ef_insts_ok_p(tail(head(blks)), cl_map)):
        return xa_ffi_cstr_empty_frame_ok_p(tail(blks), seen, bail_bm, cl_map)
    else:
        return None

# Split entry instructions into `(pre . post)` where `pre` ends at the last straight-line `(2 dst r 6)` before any branch/38/40/write-r.
# local
def xa_ffi_cstr_hoist_split(xs, r, cur, last_pre, last_post):
    if (xs is None):
        return cons(last_pre, last_post)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if ((not numberp(op)) or
            al_truthy(xa_be_x64_leaf_in_p(op, [5, 6, 7, 8, 9, 21, 38, 40])) or
            al_truthy(xa_ffi_cstr_writes_reg_p(ins, r))):
            return cons(last_pre, last_post)
        elif (al_equal(op, 2) and al_equal(nth(2, ins), r) and al_equal(nth(3, ins), 6)):
            cur1 = cons(ins, cur)
            return xa_ffi_cstr_hoist_split(tail(xs), r, cur1, reverse(cur1), tail(xs))
        else:
            return xa_ffi_cstr_hoist_split(tail(xs), r, cons(ins, cur), last_pre, last_post)

# Check whether instructions `xs` use `r` strictly as `base` of `38`/`40` (`disp >= 14`, never written, no calls/ext-tails).
# Returns `(cons ok-p saw-byte-ld-p)`.
# local
def xa_ffi_cstr_hoist_tail_ok(xs, r, lm, saw):
    if (xs is None):
        return cons(True, saw)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 9):
            return cons(None, None)
        elif ((al_equal(op, 7) or al_equal(op, 8)) and (not (nth(1, ins) in lm))):
            return cons(None, None)
        elif al_truthy(xa_ffi_cstr_writes_reg_p(ins, r)):
            return cons(None, None)
        elif (al_equal(op, 38) and al_equal(nth(2, ins), r)):
            if (numberp(nth(3, ins)) and (nth(3, ins) >= 14)):
                return xa_ffi_cstr_hoist_tail_ok(tail(xs), r, lm, True)
            else:
                return cons(None, None)
        elif (al_equal(op, 40) and al_equal(nth(2, ins), r)):
            disp = (nth(4, ins) if pairp(tail(tail(tail(tail(ins))))) else 0)
            if ((not al_equal(nth(3, ins), r)) and numberp(disp) and (disp >= 14)):
                return xa_ffi_cstr_hoist_tail_ok(tail(xs), r, lm, True)
            else:
                return cons(None, None)
        elif al_truthy(xa_ffi_cstr_reads_reg_p(ins, r)):
            return cons(None, None)
        else:
            return xa_ffi_cstr_hoist_tail_ok(tail(xs), r, lm, saw)

# Verify `r` satisfies loop-invariant `c_ptr` hoisting across `post` and every other reachable non-bailout block.
# local
def xa_ffi_cstr_hoist_blks_ok(blks, seen, bail_bm, entry, r, lm, saw):
    if (blks is None):
        return saw
    elif al_truthy((
        lambda lbl:
            (True if al_equal(lbl, entry) else (True if (seen.get(lbl) is None) else bail_bm.get(lbl)))
    )(head(head(blks)))):
        return xa_ffi_cstr_hoist_blks_ok(tail(blks), seen, bail_bm, entry, r, lm, saw)
    else:
        hr = xa_ffi_cstr_hoist_tail_ok(tail(head(blks)), r, lm, saw)
        if (not al_truthy(head(hr))):
            return None
        else:
            return xa_ffi_cstr_hoist_blks_ok(tail(blks), seen, bail_bm, entry, r, lm, tail(hr))

# Find the first arg GPR in `regs` eligible for `mov r, [r + 14]` entry hoisting; returns `(r pre post)` or nil.
# local
def xa_ffi_cstr_find_hoist(regs, entry_xs, blks, seen, bail_bm, entry, lm):
    if (regs is None):
        return None
    else:
        r = head(regs)
        sp = xa_ffi_cstr_hoist_split(entry_xs, r, None, None, entry_xs)
        pr = xa_ffi_cstr_hoist_tail_ok(tail(sp), r, lm, None)
        if (al_truthy(head(pr)) and
            al_truthy(xa_ffi_cstr_hoist_blks_ok(blks, seen, bail_bm, entry, r, lm, tail(pr)))):
            return [r, head(sp), tail(sp)]
        else:
            return xa_ffi_cstr_find_hoist(tail(regs), entry_xs, blks, seen, bail_bm, entry, lm)

# Check one register-only scalar ALU/compare/shift/cmov/setcc instruction against `allowed` GPRs.
# local
def xa_ffi_cstr_alu_ok_p(ins, allowed):
    op = (head(ins) if pairp(ins) else None)
    if (not numberp(op)):
        return None
    elif (al_num_eq(op, 51) or al_num_eq(op, 191)):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [1, 14, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163]
    )):
        return (
            xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed)
            if al_truthy(xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed))
            else None
        )
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 67, 137, 183, 138, 207, 141]
    )):
        return xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed)
    elif al_num_eq(op, 148):
        return (
            (
                xa_ffi_cstr_reg_ok_p(nth(3, ins), allowed)
                if al_truthy(xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed))
                else None
            )
            if al_truthy(xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed))
            else None
        )
    elif al_num_eq(op, 76):
        return (
            xa_ffi_cstr_reg_ok_p(nth(3, ins), allowed)
            if al_truthy(xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed))
            else None
        )
    elif al_num_eq(op, 140):
        return xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed)
    elif al_num_eq(op, 145):
        return (
            (
                xa_ffi_cstr_reg_ok_p(nth(3, ins), allowed)
                if al_truthy(xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed))
                else None
            )
            if al_truthy(xa_be_x64_leaf_in_p(nth(1, ins), [8, 16, 32]))
            else None
        )
    elif al_num_eq(op, 16):
        return (
            al_equal(nth(2, ins), "rt_val_t")
            if al_truthy(xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed))
            else None
        )
    elif al_num_eq(op, 15):
        return (
            (
                al_or(
                    (string_eq_at(nth(2, ins), 0, "xstr_") if (al_len(nth(2, ins)) >= 5) else None),
                    lambda: (string_eq_at(nth(2, ins), 0, "xbx_db_") if (al_len(nth(2, ins)) >= 7) else None)
                )
                if stringp(nth(2, ins))
                else None
            )
            if al_truthy(xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed))
            else None
        )
    else:
        return None

# Scan one non-bailout MIR block for reachable successor labels; external tail-jumps and cold bail tails are allowed.
# local
def xa_ffi_cstr_mir_succs(xs, lm, cl_map, acc):
    if (xs is None):
        return cons(acc, True)
    elif al_truthy(xa_ffi_cstr_mir_bail_blk_p(xs)):
        return cons(acc, None)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 21):
            return cons(acc, None)
        elif (al_equal(op, 7) or al_equal(op, 8)):
            tg = nth(1, ins)
            if (tg in lm):
                return cons(cons(tg, acc), None)
            elif (not (xa_ffi_cstr_map_callee(tg, cl_map) is None)):
                return cons(acc, None)
            else:
                return sym("fail")
        elif (al_equal(op, 5) or al_equal(op, 6)):
            if (nth(2, ins) in lm):
                return xa_ffi_cstr_mir_succs(tail(xs), lm, cl_map, cons(nth(2, ins), acc))
            else:
                return sym("fail")
        else:
            return xa_ffi_cstr_mir_succs(tail(xs), lm, cl_map, acc)

# Reachability walk over MIR blocks, treating bailout blocks as terminal leaves.
# local
def xa_ffi_cstr_mir_reach(wl, bm, nxt, lm, cl_map, bail_bm, seen):
    if (wl is None):
        return seen
    elif al_truthy(seen.get(head(wl))):
        return xa_ffi_cstr_mir_reach(tail(wl), bm, nxt, lm, cl_map, bail_bm, seen)
    elif al_truthy(bail_bm.get(head(wl))):
        return xa_ffi_cstr_mir_reach(tail(wl), bm, nxt, lm, cl_map, bail_bm, map_put(seen, head(wl), True))
    else:
        sr = xa_ffi_cstr_mir_succs(bm.get(head(wl)), lm, cl_map, None)
        if al_eq(sr, sym("fail")):
            return sym("fail")
        elif (al_truthy(tail(sr)) and (not (head(wl) in nxt))):
            return sym("fail")
        else:
            return xa_ffi_cstr_mir_reach(xa_rev_prepend(head(sr), (cons(nxt.get(head(wl)), tail(wl)) if al_truthy(tail(sr)) else tail(wl))), bm, nxt, lm, cl_map, bail_bm, map_put(seen, head(wl), True))

# Mark every non-entry MIR block that unconditionally calls/jumps to a bailout routine.
# local
def xa_ffi_cstr_mark_bail_blks(blks, entry, bm):
    if (blks is None):
        return bm
    else:
        b = head(blks)
        lbl = head(b)
        return xa_ffi_cstr_mark_bail_blks(tail(blks), entry, (
            map_put(bm, lbl, True)
            if ((not al_equal(lbl, entry)) and al_truthy(xa_ffi_cstr_mir_bail_blk_p(tail(b))))
            else bm
        ))

# Emit rewritten byte load (`movzx-rm8` when `idx` is nil, `movzx-rx8` when `idx` is a GPR) onto reversed `acc`.
# local
def xa_ffi_cstr_emit_byte_ld(dst, base, idx, disp, only_bor, hreg, pfx, cnt, rest, tails, acc):
    nd = al_wrap((disp - 14))
    if (numberp(hreg) and al_equal(base, hreg)):
        ld = ([38, dst, base, nd] if (idx is None) else ([40, dst, base, idx] if al_num_eq(nd, 0) else [40, dst, base, idx, nd]))
        return cons(cnt, cons(ld, acc))
    else:
        ld = ([38, dst, 11, nd] if (idx is None) else ([40, dst, 11, idx] if al_num_eq(nd, 0) else [40, dst, 11, idx, nd]))
        r11_ok = (True if al_equal(dst, 11) else xa_ffi_cstr_reg_dead_wl([rest], 11, tails, {}))
        if (not al_truthy(r11_ok)):
            return sym("fail")
        elif al_truthy(only_bor):
            return cons(al_wrap((cnt + 1)), cons(ld, cons([2, 11, base, 14], acc)))
        elif (not al_truthy(xa_ffi_cstr_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, {}))):
            return sym("fail")
        else:
            l_dn = (pfx + ("bd_" + str(cnt)))
            return cons(
                al_wrap((cnt + 1)),
                xa_rev_prepend(
                    [
                        [2, 11, base, -2],
                        [28, 11, 11],
                        [2, 11, base, 14],
                        [5, "s", l_dn],
                        [14, 11, base, 14],
                        [0, l_dn],
                        ld
                    ],
                    acc
                )
            )

# Emit one reachable non-bailout MIR block's verified/rewritten instructions onto reversed `acc`.
# `cfg` is `(lm cl-map allowed framed-p drop-frame only-bor hreg l-bail pfx tails nxt)`. Returns `(acc cnt ub)` or `'fail`.
# local
def xa_ffi_cstr_emit_insts(xs, fall, cfg, cnt, ub, dead, acc):
    if (xs is None):
        return [acc, cnt, ub]
    else:
        lm = nth(0, cfg)
        cl_map = nth(1, cfg)
        allowed = nth(2, cfg)
        framed_p = nth(3, cfg)
        drop_fr = nth(4, cfg)
        only_bor = nth(5, cfg)
        hreg = nth(6, cfg)
        l_bail = nth(7, cfg)
        pfx = nth(8, cfg)
        tails = nth(9, cfg)
        ins = head(xs)
        rest = tail(xs)
        op = (head(ins) if pairp(ins) else None)
        if al_truthy(dead):
            return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, True, (cons(ins, acc) if (al_equal(ins, [51]) or al_equal(ins, [191])) else acc))
        elif al_truthy(xa_ffi_cstr_mir_bail_blk_p(xs)):
            return [cons([7, l_bail], acc), cnt, True]
        elif (al_truthy(drop_fr) and
            al_equal(op, 9) and
            pairp(rest) and
            al_equal(head(rest), [1, 4, 5]) and
            pairp(tail(rest)) and
            al_equal(nth(1, rest), [19, 5]) and
            pairp(tail(tail(rest))) and
            al_equal(nth(2, rest), [21])):
            mp = xa_ffi_cstr_map_callee(nth(1, ins), cl_map)
            if (mp is None):
                return sym("fail")
            else:
                return xa_ffi_cstr_emit_insts(tail(tail(tail(rest))), fall, cfg, cnt, ub, True, cons([7, mp], acc))
        elif (al_truthy(framed_p) and
            al_equal(ins, [1, 4, 5]) and
            pairp(rest) and
            al_equal(head(rest), [19, 5]) and
            pairp(tail(rest))):
            ex = nth(1, rest)
            eop = (head(ex) if pairp(ex) else None)
            acc1 = (acc if al_truthy(drop_fr) else cons([19, 5], cons([1, 4, 5], acc)))
            if al_equal(eop, 21):
                return xa_ffi_cstr_emit_insts(tail(tail(rest)), fall, cfg, cnt, ub, True, cons(ex, acc1))
            elif al_equal(eop, 7):
                mp = xa_ffi_cstr_map_callee(nth(1, ex), cl_map)
                if (mp is None):
                    return sym("fail")
                else:
                    return xa_ffi_cstr_emit_insts(tail(tail(rest)), fall, cfg, cnt, ub, True, cons([7, mp], acc1))
            else:
                return sym("fail")
        elif ((not al_truthy(framed_p)) and al_equal(op, 21)):
            return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, True, cons(ins, acc))
        elif (al_equal(op, 7) or al_equal(op, 8)):
            tg = nth(1, ins)
            if (tg in lm):
                return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, True, cons([7, lm.get(tg)], acc))
            elif ((not al_truthy(framed_p)) and (not (xa_ffi_cstr_map_callee(tg, cl_map) is None))):
                return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, True, cons([7, xa_ffi_cstr_map_callee(tg, cl_map)], acc))
            else:
                return sym("fail")
        elif (al_equal(op, 5) or al_equal(op, 6)):
            if (stringp(nth(1, ins)) and (nth(2, ins) in lm)):
                return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons([5, nth(1, ins), lm.get(nth(2, ins))], acc))
            else:
                return sym("fail")
        elif (al_truthy(framed_p) and (not al_truthy(drop_fr)) and al_equal(op, 9)):
            mp = xa_ffi_cstr_map_callee(nth(1, ins), cl_map)
            if (mp is None):
                return sym("fail")
            else:
                return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, True, None, cons([5, "e", l_bail], cons([10, 0, 15], cons([9, mp], acc))))
        elif al_equal(op, 2):
            d = nth(1, ins)
            b = nth(2, ins)
            disp = nth(3, ins)
            if (al_truthy(xa_ffi_cstr_reg_ok_p(d, allowed)) and
                numberp(disp) and
                ((al_truthy(framed_p) and (not al_truthy(drop_fr)) and al_equal(b, 5) and (disp < 0)) or
                    (al_truthy(xa_ffi_cstr_reg_ok_p(b, allowed)) and
                        (al_equal(disp, 6) or (al_equal(d, b) and al_equal(b, hreg) and al_equal(disp, 14)))))):
                return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(ins, acc))
            else:
                return sym("fail")
        elif al_equal(op, 3):
            if (al_truthy(framed_p) and
                (not al_truthy(drop_fr)) and
                al_equal(nth(1, ins), 5) and
                numberp(nth(2, ins)) and
                (nth(2, ins) < 0) and
                al_truthy(xa_ffi_cstr_reg_ok_p(nth(3, ins), allowed))):
                return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(ins, acc))
            else:
                return sym("fail")
        elif al_equal(op, 142):
            if (al_truthy(framed_p) and
                (not al_truthy(drop_fr)) and
                al_equal(nth(1, ins), 5) and
                numberp(nth(2, ins)) and
                (nth(2, ins) < 0) and
                numberp(nth(3, ins))):
                return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(ins, acc))
            else:
                return sym("fail")
        elif al_equal(op, 38):
            d = nth(1, ins)
            b = nth(2, ins)
            disp = nth(3, ins)
            if (al_truthy(xa_ffi_cstr_reg_ok_p(d, allowed)) and
                al_truthy(xa_ffi_cstr_reg_ok_p(b, allowed)) and
                (not al_equal(b, 11)) and
                numberp(disp) and
                (disp >= 14)):
                br = xa_ffi_cstr_emit_byte_ld(d, b, None, disp, only_bor, hreg, pfx, cnt, xa_append_fast(rest, fall), tails, acc)
                if al_eq(br, sym("fail")):
                    return sym("fail")
                else:
                    return xa_ffi_cstr_emit_insts(rest, fall, cfg, head(br), ub, None, tail(br))
            else:
                return sym("fail")
        elif al_equal(op, 40):
            d = nth(1, ins)
            b = nth(2, ins)
            ix = nth(3, ins)
            disp = (nth(4, ins) if pairp(tail(tail(tail(tail(ins))))) else 0)
            if (al_truthy(xa_ffi_cstr_reg_ok_p(d, allowed)) and
                al_truthy(xa_ffi_cstr_reg_ok_p(b, allowed)) and
                al_truthy(xa_ffi_cstr_reg_ok_p(ix, allowed)) and
                (not al_equal(b, 11)) and
                (not al_equal(ix, 11)) and
                numberp(disp) and
                (disp >= 14)):
                br = xa_ffi_cstr_emit_byte_ld(d, b, ix, disp, only_bor, hreg, pfx, cnt, xa_append_fast(rest, fall), tails, acc)
                if al_eq(br, sym("fail")):
                    return sym("fail")
                else:
                    return xa_ffi_cstr_emit_insts(rest, fall, cfg, head(br), ub, None, tail(br))
            else:
                return sym("fail")
        elif al_truthy(xa_ffi_cstr_alu_ok_p(ins, allowed)):
            return xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(ins, acc))
        else:
            return sym("fail")

# Emit all reachable blocks of one cloned MIR function onto reversed `acc`, replacing bailout blocks with `jmp l-bail`.
# local
def xa_ffi_cstr_emit_blks(blks, seen, bail_bm, cfg, pro_ir, entry, cnt, ub, acc):
    if (blks is None):
        return [acc, ub]
    elif (seen.get(head(head(blks))) is None):
        return xa_ffi_cstr_emit_blks(tail(blks), seen, bail_bm, cfg, pro_ir, entry, cnt, ub, acc)
    else:
        b = head(blks)
        lbl = head(b)
        lm = nth(0, cfg)
        l_bail = nth(7, cfg)
        tails = nth(9, cfg)
        nxt = nth(10, cfg)
        fall = (cons([0, nxt.get(lbl)], tails.get(nxt.get(lbl))) if (lbl in nxt) else None)
        acc0 = cons([0, lm.get(lbl)], acc)
        acc1 = (xa_rev_prepend(pro_ir, acc0) if al_equal(lbl, entry) else acc0)
        if al_truthy(bail_bm.get(lbl)):
            return xa_ffi_cstr_emit_blks(tail(blks), seen, bail_bm, cfg, pro_ir, entry, cnt, True, cons([7, l_bail], acc1))
        else:
            r = xa_ffi_cstr_emit_insts(tail(b), fall, cfg, cnt, ub, None, acc1)
            if al_eq(r, sym("fail")):
                return sym("fail")
            else:
                return xa_ffi_cstr_emit_blks(tail(blks), seen, bail_bm, cfg, pro_ir, entry, nth(1, r), nth(2, r), nth(0, r))

# Append callee-saved restores `(mov r, [rbp + off])` onto reversed `acc`.
# local
def xa_ffi_cstr_restore_csaves(pairs, acc):
    if (pairs is None):
        return acc
    else:
        return xa_ffi_cstr_restore_csaves(tail(pairs), cons([2, head(head(pairs)), 5, tail(head(pairs))], acc))

# Verify and clone one x86-64 MIR function for the zero-copy `c-str` leaf closure; returns IR list or nil.
def xa_ffi_cstr_clone_one(hlbl, u_ir, cl_map, only_bor, cregs, l_cl, pfx):
    ir = xa_norm_insts(u_ir)
    body0 = (
        xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(tail(ir), None), None)
        if (pairp(ir) and al_equal(head(ir), [0, hlbl]))
        else sym("fail")
    )
    lm = (
        sym("fail")
        if al_eq(body0, sym("fail"))
        else xa_be_x64_leaf_label_map(body0, hlbl, pfx, {}, {})
    )
    sd = (xa_be_x64_leaf_stack_chk_p(body0) if (not al_eq(lm, sym("fail"))) else None)
    body1 = (sym("fail") if al_eq(lm, sym("fail")) else (tail(tail(tail(body0))) if al_truthy(sd) else body0))
    tails0 = (None if al_eq(body1, sym("fail")) else xa_be_x64_leaf_label_tails(body1, {}))
    sg_ok = (
        True
        if (not al_truthy(sd))
        else (
            xa_ffi_cstr_reg_dead_wl([body1], 11, tails0, {})
            if al_truthy(xa_ffi_cstr_flags_dead_p(body1, xa_be_x64_leaf_all_flags(), tails0, {}))
            else None
        )
    )
    pro = (
        sym("fail")
        if (al_eq(body1, sym("fail")) or
            (not al_truthy(sg_ok)) or
            al_truthy(xa_be_x64_leaf_refs_p(body1, hlbl)))
        else xa_ffi_cstr_parse_prologue(body1)
    )
    if al_eq(pro, sym("fail")):
        return None
    else:
        framed_p = nth(0, pro)
        saved = nth(1, pro)
        pro_ir0 = nth(2, pro)
        rest0 = nth(3, pro)
        tails1 = xa_be_x64_leaf_label_tails(rest0, {})
        rest = (rest0 if (cregs is None) else xa_ffi_cstr_strip_tag2(rest0, cregs, tails1, None))
        allowed = xa_ffi_cstr_saved_regs(saved, None)
        blks0 = xa_be_x64_leaf_split(rest, hlbl, None, None)
        bm0 = xa_be_x64_leaf_blk_map(blks0, {})
        nxt0 = xa_be_x64_leaf_next_map(blks0, {})
        bail_bm = xa_ffi_cstr_mark_bail_blks(blks0, hlbl, {})
        seen = xa_ffi_cstr_mir_reach([hlbl], bm0, nxt0, lm, cl_map, bail_bm, {})
        drop_fr = (
            (
                (
                    xa_ffi_cstr_empty_frame_ok_p(blks0, seen, bail_bm, cl_map)
                    if (not al_eq(seen, sym("fail")))
                    else None
                )
                if (saved is None)
                else None
            )
            if al_truthy(framed_p)
            else None
        )
        pro_ir = (None if al_truthy(drop_fr) else pro_ir0)
        hoist = (
            xa_ffi_cstr_find_hoist([7, 6, 2, 1, 8, 9], tail(head(blks0)), blks0, seen, bail_bm, hlbl, lm)
            if (al_truthy(only_bor) and (not al_eq(seen, sym("fail"))))
            else None
        )
        hreg = (None if (hoist is None) else nth(0, hoist))
        blks = (
            blks0
            if (hoist is None)
            else cons(
                cons(hlbl, xa_append_fast(nth(1, hoist), cons([2, hreg, hreg, 14], nth(2, hoist)))),
                tail(blks0)
            )
        )
        l_bail = (pfx + "bail")
        tails = xa_be_x64_leaf_label_tails(rest, {})
        cfg = [
            map_put(lm, hlbl, l_cl),
            cl_map,
            allowed,
            framed_p,
            drop_fr,
            only_bor,
            hreg,
            l_bail,
            pfx,
            tails,
            nxt0
        ]
        er = (
            sym("fail")
            if al_eq(seen, sym("fail"))
            else xa_ffi_cstr_emit_blks(blks, seen, bail_bm, cfg, pro_ir, hlbl, 0, None, None)
        )
        if al_eq(er, sym("fail")):
            return None
        else:
            racc0 = nth(0, er)
            ub = nth(1, er)
            racc = (
                racc0
                if (not al_truthy(ub))
                else (
                    lambda b0:
                        (
                            cons([21], cons([19, 5], cons([1, 4, 5], xa_ffi_cstr_restore_csaves(saved, b0))))
                            if (al_truthy(framed_p) and (not al_truthy(drop_fr)))
                            else cons([21], b0)
                        )
                )(cons([4, 0, 15], cons([0, l_bail], racc0)))
            )
            if al_truthy(xa_be_x64_leaf_ends_p(racc)):
                return reverse(racc)
            else:
                return None

