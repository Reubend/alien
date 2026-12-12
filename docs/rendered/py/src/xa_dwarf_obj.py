# [Alien pure view (python) | 79 fns, 0 structs | 6 effectful]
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

# Unsigned little-endian integer of `n` bytes at `off`.
def xa_dwo_rd(b, off, n):
    return xa_dwo_rd_loop(b, off, al_wrap((n - 1)), 0)

# Accumulate bytes from the most significant one down.
def xa_dwo_rd_loop(b, off, k, acc):
    if (k < 0):
        return acc
    else:
        return xa_dwo_rd_loop(b, off, al_wrap((k - 1)), al_wrap((al_wrap((acc * 256)) + al_at(b, al_wrap((off + k))))))

# NUL-terminated string of `b` at `off`.
def xa_dwo_cstr_at(b, off):
    e = string_find(b, bytes_byte(0), off)
    return al_sub(b, off, (al_len(b) if (e < 0) else e))

# Section header `i` as `#(name type flags addr off size link info align entsize)` (name is the shstrtab offset).
def xa_dwo_shdr(b, shoff, i):
    h = al_wrap((shoff + al_wrap((i * 64))))
    return [
        xa_dwo_rd(b, h, 4),
        xa_dwo_rd(b, al_wrap((h + 4)), 4),
        xa_dwo_rd(b, al_wrap((h + 8)), 8),
        xa_dwo_rd(b, al_wrap((h + 16)), 8),
        xa_dwo_rd(b, al_wrap((h + 24)), 8),
        xa_dwo_rd(b, al_wrap((h + 32)), 8),
        xa_dwo_rd(b, al_wrap((h + 40)), 4),
        xa_dwo_rd(b, al_wrap((h + 44)), 4),
        xa_dwo_rd(b, al_wrap((h + 48)), 8),
        xa_dwo_rd(b, al_wrap((h + 56)), 8)
    ]

# All section headers of the object, in index order.
def xa_dwo_shdrs(b, shoff, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_dwo_shdrs(b, shoff, al_wrap((i + 1)), n, cons(xa_dwo_shdr(b, shoff, i), acc))

# Contents of a section header record ("" for SHT_NOBITS).
def xa_dwo_sec_data(b, h):
    if al_num_eq(al_at(h, 1), 8):
        return ""
    else:
        return al_sub(b, al_at(h, 4), al_wrap((al_at(h, 4) + al_at(h, 5))))

# Names of the sections, resolved through `.shstrtab`.
def xa_dwo_sec_names(b, hs, stroff, acc):
    if (hs is None):
        return reverse(acc)
    else:
        return xa_dwo_sec_names(b, tail(hs), stroff, cons(xa_dwo_cstr_at(b, al_wrap((stroff + al_at(head(hs), 0)))), acc))

# True when the object has exactly the ten-section layout the Alien object writer emits for x86-64 (EM_X86_64) and
# AArch64 (EM_AARCH64), optionally followed by the Wave 4A-1 `.note.alien.leaf` leaf metadata section.
def xa_dwo_layout_ok_p(b, names):
    return (
        (
            (
                (
                    (
                        lambda base:
                            (al_equal(names, base) or al_equal(names, xa_append_fast(base, [".note.alien.leaf"])))
                    )([
                            "",
                            ".text",
                            ".data",
                            ".bss",
                            ".rela.text",
                            ".rela.data",
                            ".symtab",
                            ".strtab",
                            ".shstrtab",
                            ".note.GNU-stack"
                        ])
                    if (al_num_eq(xa_dwo_rd(b, 18, 2), 62) or al_num_eq(xa_dwo_rd(b, 18, 2), 183))
                    else None
                )
                if al_num_eq(xa_dwo_rd(b, 16, 2), 1)
                else None
            )
            if al_truthy(string_eq_at(b, 0, (bytes_byte(127) + "ELF")))
            else None
        )
        if (al_len(b) >= 64)
        else None
    )

# Symbols of `.symtab` as `#(name info other shndx value size)` records, in index order.
def xa_dwo_syms(st, strs, off, acc):
    if (al_wrap((off + 24)) > al_len(st)):
        return reverse(acc)
    else:
        return xa_dwo_syms(st, strs, al_wrap((off + 24)), cons(
            [
                xa_dwo_cstr_at(strs, xa_dwo_rd(st, off, 4)),
                al_at(st, al_wrap((off + 4))),
                al_at(st, al_wrap((off + 5))),
                xa_dwo_rd(st, al_wrap((off + 6)), 2),
                xa_dwo_rd(st, al_wrap((off + 8)), 8),
                xa_dwo_rd(st, al_wrap((off + 16)), 8)
            ],
            acc
        ))

# Address -> labels map of the `.text` function symbols (jump-table landing and dot labels excluded).
def xa_dwo_code_labels(syms, m):
    if (syms is None):
        return m
    else:
        s = head(syms)
        return xa_dwo_code_labels(tail(syms), (
            map_put(m, al_at(s, 4), cons(al_at(s, 0), m.get(al_at(s, 4))))
            if (al_num_eq((al_at(s, 1) & 15), 2) and
                al_num_eq(al_at(s, 3), 1) and
                al_truthy(xa_dw_fn_label_p(al_at(s, 0))))
            else m
        ))

# fid -> source name map from the `xen_<fid>` name strings in `.data`.
def xa_dwo_fid_names(syms, data, m):
    if (syms is None):
        return m
    else:
        s = head(syms)
        fid = (
            xa_dw_digits(al_at(s, 0), 4)
            if (al_num_eq(al_at(s, 3), 2) and al_truthy(xa_dw_prefix_p(al_at(s, 0), "xen_")))
            else None
        )
        return xa_dwo_fid_names(tail(syms), data, (
            map_put(m, fid, xa_dwo_cstr_at(data, al_at(s, 4)))
            if (al_truthy(fid) and (al_at(s, 4) < al_len(data)))
            else m
        ))

# Names of all symbols, for the lambda-owner scan.
def xa_dwo_sym_names(syms, acc):
    if (syms is None):
        return acc
    else:
        return xa_dwo_sym_names(tail(syms), cons(al_at(head(syms), 0), acc))

# Split `xdbg_*` debug labels out of an ObjBundle's `locals` symbol list: returns `(clean-bundle . xdbg-tbl)`
# where `xdbg-tbl` maps each `xdbg_*` label name to its `.text` offset. Non-`-g` bundles have no `xdbg_*` labels.
def xa_dwo_split_xdbg_locals(locals, keep, tbl):
    if (locals is None):
        return cons(reverse(keep), tbl)
    else:
        s = head(locals)
        nm = xa_obj_sym_name(s)
        if (stringp(nm) and al_truthy(xa_dw_prefix_p(nm, "xdbg_"))):
            return xa_dwo_split_xdbg_locals(tail(locals), keep, map_put(tbl, nm, xa_obj_sym_off(s)))
        else:
            return xa_dwo_split_xdbg_locals(tail(locals), cons(s, keep), tbl)

# Return `(clean-bundle . xdbg-tbl)` with all `xdbg_*` symbols moved out of `bundle`'s `locals` list.
def xa_dwo_split_xdbg_bundle(bundle):
    sp = xa_dwo_split_xdbg_locals(xa_obj_b_locals(bundle), None, {})
    if al_num_eq(al_len(tail(sp)), 0):
        return cons(bundle, tail(sp))
    else:
        return cons(xa_dwo_set_nth(bundle, 12, head(sp), 0, None), tail(sp))

# Parameter DIEs with `DW_FORM_strp` and optional `.debug_loc` / `.debug_str` relocations (`elf-rel` true for
# ELF64/COFF, nil for Mach-O 64): returns `#(bytes st1 rels1)`.
def xa_dwo_param_dies(ps, ty_map, pos, elf_rel, st, acc, rel):
    if (ps is None):
        return [xa_dw_join(reverse(acc)), st, rel]
    else:
        p = head(ps)
        sr = xa_dw_strtab_add(head(p), st)
        ty = xa_dw_param_ty(p, ty_map)
        lo = xa_dw_param_loc(p)
        has_loc = al_bool((not (lo is None)))
        die = (
            xa_dw_join([xa_dw_u8(5), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_dw_u32(lo)])
            if al_truthy(has_loc)
            else xa_dw_join([xa_dw_u8(6), xa_dw_u32(head(sr)), xa_dw_u32(ty)])
        )
        rel0 = (cons([al_wrap((pos + 1)), 10, sym("str"), head(sr)], rel) if al_truthy(elf_rel) else rel)
        rel1 = (
            cons([al_wrap((pos + 9)), 10, sym("loc"), lo], rel0)
            if (al_truthy(elf_rel) and al_truthy(has_loc))
            else rel0
        )
        return xa_dwo_param_dies(tail(ps), ty_map, al_wrap((pos + al_len(die))), elf_rel, tail(sr), cons(die, acc), rel1)

# Local variable DIEs with `DW_FORM_strp`, optional `.debug_loc`, `.debug_str`, and `DW_TAG_lexical_block`
# `low_pc` relocations: returns `#(bytes st1 rels1)`.
def xa_dwo_var_dies(vs, ty_map, pos, elf_rel, mrel1, st, acc, rel):
    if (vs is None):
        return [xa_dw_join(reverse(acc)), st, rel]
    else:
        v = head(vs)
        sr = xa_dw_strtab_add(al_at(v, 0), st)
        ty0 = ty_map.get(al_at(v, 3))
        ty = (ty0 if numberp(ty0) else ty_map.get("val"))
        file = (al_at(v, 1) if (al_at(v, 1) > 0) else 1)
        line = (al_at(v, 2) if (al_at(v, 2) > 0) else 1)
        expr = al_at(v, 5)
        vdie = (
            xa_dw_join(
                [
                    xa_dw_u8(9),
                    xa_dw_u32(head(sr)),
                    xa_dw_uleb(file),
                    xa_dw_uleb(line),
                    xa_dw_u32(ty),
                    xa_dw_uleb(al_len(expr)),
                    expr
                ]
            )
            if stringp(expr)
            else xa_dw_join(
                [
                    xa_dw_u8(8),
                    xa_dw_u32(head(sr)),
                    xa_dw_uleb(file),
                    xa_dw_uleb(line),
                    xa_dw_u32(ty),
                    xa_dw_u32(al_at(v, 4))
                ]
            )
        )
        blk_p = (al_at(v, 6) if (al_len(v) > 8) else None)
        vpos = (al_wrap((pos + 13)) if al_truthy(blk_p) else pos)
        die = (
            xa_dw_join(
                [
                    xa_dw_u8(13),
                    xa_dw_u64(al_at(v, 7)),
                    xa_dw_u32(al_wrap((al_at(v, 8) - al_at(v, 7)))),
                    vdie,
                    xa_dw_u8(0)
                ]
            )
            if al_truthy(blk_p)
            else vdie
        )
        rel0 = (
            cons(
                (
                    [al_wrap((pos + 1)), 1, sym("text"), al_at(v, 7)]
                    if (mrel1 is None)
                    else cons(al_wrap((pos + 1)), mrel1)
                ),
                rel
            )
            if al_truthy(blk_p)
            else rel
        )
        rel1 = (cons([al_wrap((vpos + 1)), 10, sym("str"), head(sr)], rel0) if al_truthy(elf_rel) else rel0)
        rel2 = (
            cons([al_wrap((vpos + al_wrap((al_len(vdie) - 4)))), 10, sym("loc"), al_at(v, 4)], rel1)
            if (al_truthy(elf_rel) and (not stringp(expr)))
            else rel1
        )
        return xa_dwo_var_dies(tail(vs), ty_map, al_wrap((pos + al_len(die))), elf_rel, mrel1, tail(sr), cons(die, acc), rel2)

# Mutual helper for nested `DW_TAG_inlined_subroutine` DIEs with relocations (`mrel1` non-nil for Mach-O 64).
def xa_dwo_inl_dies_kids(kids, abs_map, pos, mrel1, rel):
    return xa_dwo_inl_dies(kids, abs_map, pos, mrel1, None, rel)

# `DW_TAG_inlined_subroutine` DIEs with `DW_AT_low_pc` relocations (ELF64 when `mrel1` is nil, Mach-O 64 otherwise).
def xa_dwo_inl_dies(nodes, abs_map, pos, mrel1, acc, rel):
    if (nodes is None):
        return cons(xa_dw_join(reverse(acc)), rel)
    else:
        nd = head(nodes)
        aoff = abs_map.get(al_at(nd, 0))
        kids = al_at(nd, 5)
        cf = (al_at(nd, 1) if (al_at(nd, 1) > 0) else 1)
        cl = (al_at(nd, 2) if (al_at(nd, 2) > 0) else 1)
        lo = al_at(nd, 3)
        hi = al_at(nd, 4)
        if ((not numberp(aoff)) or (lo >= hi)):
            return xa_dwo_inl_dies(tail(nodes), abs_map, pos, mrel1, acc, rel)
        else:
            head_2 = xa_dw_join(
                [
                    xa_dw_u8((11 if (kids is None) else 12)),
                    xa_dw_u32(aoff),
                    xa_dw_u64(lo),
                    xa_dw_u32(al_wrap((hi - lo))),
                    xa_dw_uleb(cf),
                    xa_dw_uleb(cl)
                ]
            )
            lp = al_wrap((pos + 5))
            rel1 = cons(([lp, 1, sym("text"), lo] if (mrel1 is None) else cons(lp, mrel1)), rel)
            kr = (
                cons("", rel1)
                if (kids is None)
                else xa_dwo_inl_dies_kids(kids, abs_map, al_wrap((pos + al_len(head_2))), mrel1, rel1)
            )
            die = (head_2 if (kids is None) else xa_dw_join([head_2, head(kr), xa_dw_u8(0)]))
            return xa_dwo_inl_dies(tail(nodes), abs_map, al_wrap((pos + al_len(die))), mrel1, cons(die, acc), tail(kr))

# Subprogram DIEs of the records from DIE offset `pos` with optional children (`pm`, `vm`, `inlm`), threading
# `.debug_str` builder `st`: returns `#(bytes-list st1 rels1)`.
def xa_dwo_dies(fs, pm, vm, inlm, ty_map, abs_map, pos, mrel1, st, parts, rel):
    if (fs is None):
        return [reverse(parts), st, rel]
    else:
        f = head(fs)
        elf_rel = al_bool((mrel1 is None))
        has_line = al_bool((al_at(f, 5) > 0))
        ps = (pm.get(al_at(f, 0)) if (al_truthy(has_line) and mapp(pm)) else None)
        vs = (vm.get(al_at(f, 0)) if (al_truthy(has_line) and mapp(vm)) else None)
        inls = (inlm.get(al_at(f, 0)) if (al_truthy(has_line) and mapp(inlm)) else None)
        lp = al_wrap((5 + (
            al_wrap((al_len(xa_dw_uleb(al_at(f, 4))) + al_len(xa_dw_uleb(al_at(f, 5)))))
            if al_truthy(has_line)
            else 0
        )))
        r0 = cons(
            (
                [al_wrap((pos + lp)), 1, sym("text"), al_at(f, 0)]
                if al_truthy(elf_rel)
                else cons(al_wrap((pos + lp)), mrel1)
            ),
            rel
        )
        if ((ps is None) and (vs is None) and (inls is None)):
            dr = xa_dw_subprogram_die(f, st)
            die = head(dr)
            r1 = (
                cons([al_wrap((pos + 1)), 10, sym("str"), xa_dwo_rd(die, 1, 4)], r0)
                if al_truthy(elf_rel)
                else r0
            )
            return xa_dwo_dies(tail(fs), pm, vm, inlm, ty_map, abs_map, al_wrap((pos + al_len(die))), mrel1, tail(dr), cons(die, parts), r1)
        else:
            sr = xa_dw_strtab_add(al_at(f, 2), st)
            hdr = xa_dw_join(
                [
                    xa_dw_u8(4),
                    xa_dw_u32(head(sr)),
                    xa_dw_uleb(al_at(f, 4)),
                    xa_dw_uleb(al_at(f, 5)),
                    xa_dw_u64(al_at(f, 0)),
                    xa_dw_u32(al_wrap((al_at(f, 1) - al_at(f, 0)))),
                    xa_dw_u8(1),
                    xa_dw_u8(156)
                ]
            )
            r1 = (cons([al_wrap((pos + 1)), 10, sym("str"), head(sr)], r0) if al_truthy(elf_rel) else r0)
            p1 = al_wrap((pos + al_len(hdr)))
            pr = (
                ["", tail(sr), r1]
                if (ps is None)
                else xa_dwo_param_dies(ps, ty_map, p1, elf_rel, tail(sr), None, r1)
            )
            p2 = al_wrap((p1 + al_len(al_at(pr, 0))))
            vs1 = (None if (vs is None) else xa_dw_filter_var_blocks(vs, xa_dw_inl_ranges(inls, None), None))
            vr = (
                ["", al_at(pr, 1), al_at(pr, 2)]
                if (vs1 is None)
                else xa_dwo_var_dies(vs1, ty_map, p2, elf_rel, mrel1, al_at(pr, 1), None, al_at(pr, 2))
            )
            p3 = al_wrap((p2 + al_len(al_at(vr, 0))))
            ir = (
                cons("", al_at(vr, 2))
                if (inls is None)
                else xa_dwo_inl_dies(inls, abs_map, p3, mrel1, None, al_at(vr, 2))
            )
            die = xa_dw_join([hdr, al_at(pr, 0), al_at(vr, 0), head(ir), xa_dw_u8(0)])
            return xa_dwo_dies(tail(fs), pm, vm, inlm, ty_map, abs_map, al_wrap((pos + al_len(die))), mrel1, al_at(vr, 1), cons(die, parts), tail(ir))

# One compile unit at `.debug_info` offset `base`, threading `.debug_str` builder `st`: returns `#(bytes st1 relocs)`,
# with relocations for the abbreviation offset, CU strings, CU base address, range list, line program, and optional
# params/locals/inlines/structs (`uext`).
def xa_dwo_cu_info(fs, name, comp_dir, ranges_off, line_off, base, uext, st):
    sp0 = xa_dw_strtab_add(xa_dw_producer(), st)
    sp1 = xa_dw_strtab_add(name, tail(sp0))
    sp2 = xa_dw_strtab_add(comp_dir, tail(sp1))
    cu_base = al_wrap((base + 11))
    lowpc = al_wrap((cu_base + 15))
    cu = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u32(head(sp0)),
            xa_dw_u16(xa_dw_lang()),
            xa_dw_u32(head(sp1)),
            xa_dw_u32(head(sp2)),
            xa_dw_u64(0),
            xa_dw_u32(ranges_off),
            xa_dw_u32(line_off)
        ]
    )
    pm = (al_at(uext, 0) if vecp(uext) else None)
    vm = (al_at(uext, 1) if vecp(uext) else None)
    inlm = (al_at(uext, 2) if vecp(uext) else None)
    lmap = (al_at(uext, 3) if vecp(uext) else None)
    structs = (al_at(uext, 6) if (vecp(uext) and (al_len(uext) > 6)) else None)
    off0 = al_wrap((cu_base + al_len(cu)))
    cu_off0 = al_wrap((11 + al_len(cu)))
    need_bt = (
        al_bool((not (structs is None))) or
        ((mapp(pm) and al_bool((al_len(pm) > 0))) or (mapp(vm) and al_bool((al_len(vm) > 0))))
    )
    bt = (
        xa_dw_base_types_st(cu_off0, off0, tail(sp2), True, None)
        if al_truthy(need_bt)
        else ["", {}, tail(sp2), None]
    )
    bt_len = al_len(al_at(bt, 0))
    cu_off1 = al_wrap((cu_off0 + bt_len))
    off1 = al_wrap((off0 + bt_len))
    st_ty = (
        ["", al_at(bt, 1), al_at(bt, 2), al_at(bt, 3)]
        if (structs is None)
        else xa_dw_struct_types_st(
            structs,
            al_at(bt, 1),
            cu_off1,
            off1,
            8,
            al_at(bt, 2),
            True,
            al_at(bt, 3),
            None
        )
    )
    st_len = al_len(al_at(st_ty, 0))
    cu_off2 = al_wrap((cu_off1 + st_len))
    off2 = al_wrap((off1 + st_len))
    callees = (
        xa_dw_all_inl_callees(xa_dwc_isort(map_keys(inlm)), inlm, {}, None)
        if (mapp(inlm) and (al_len(inlm) > 0))
        else None
    )
    ab = (
        ["", {}, al_at(st_ty, 2), al_at(st_ty, 3)]
        if (callees is None)
        else xa_dw_abstract_subs_st(
            callees,
            lmap,
            cu_off2,
            off2,
            al_at(st_ty, 2),
            True,
            al_at(st_ty, 3),
            None,
            {}
        )
    )
    dies = xa_dwo_dies(fs, pm, vm, inlm, al_at(st_ty, 1), al_at(ab, 1), al_wrap((off2 + al_len(al_at(ab, 0)))), None, al_at(ab, 2), None, al_at(ab, 3))
    body = xa_dw_join(
        cons(
            cu,
            cons(al_at(bt, 0), cons(al_at(st_ty, 0), cons(al_at(ab, 0), append(al_at(dies, 0), [xa_dw_u8(0)]))))
        )
    )
    hdr = xa_dw_join([xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(8)])
    head_rels = [
        [al_wrap((base + 6)), 10, sym("abbrev"), 0],
        [al_wrap((cu_base + 1)), 10, sym("str"), head(sp0)],
        [al_wrap((cu_base + 7)), 10, sym("str"), head(sp1)],
        [al_wrap((cu_base + 11)), 10, sym("str"), head(sp2)],
        [lowpc, 1, sym("text"), 0],
        [al_wrap((lowpc + 8)), 10, sym("ranges"), ranges_off],
        [al_wrap((lowpc + 12)), 10, sym("line"), line_off]
    ]
    return [
        xa_dw_join([xa_dw_u32(al_wrap((al_len(hdr) + al_len(body)))), hdr, body]),
        al_at(dies, 1),
        append(head_rels, al_at(dies, 2))
    ]

# One compile unit at `.debug_info` offset `base` with optional parameter map `pm`.
def xa_dwo_cu_info_pm(fs, name, comp_dir, ranges_off, line_off, base, pm):
    r = xa_dwo_cu_info(fs, name, comp_dir, ranges_off, line_off, base, (None if (pm is None) else [pm, None, None, None, "", None, None]), xa_dw_strtab_new())
    return cons(al_at(r, 0), al_at(r, 2))

# Line-program rows with relocations: like `xa-dw-line-rows`, tracking byte position `pos` so every sequence
# start's address operand gets a `.text` relocation, and emitting statement rows `ss` when present.
def xa_dwo_line_rows(fs, ss, st, pos, acc, rel):
    if ((fs is None) and (st is None)):
        return cons(acc, rel)
    elif ((fs is None) or
        al_num_eq(al_at(head(fs), 5), 0) or
        (pairp(st) and (not al_num_eq(nth(3, st), al_at(head(fs), 0))))):
        if (st is None):
            return xa_dwo_line_rows(tail(fs), ss, None, pos, acc, rel)
        else:
            c = xa_dw_line_close(st)
            return xa_dwo_line_rows(fs, ss, None, al_wrap((pos + al_len(c))), cons(c, acc), rel)
    else:
        f = head(fs)
        row = xa_dw_line_row(f, st)
        rel1 = (cons([al_wrap((pos + 3)), 1, sym("text"), al_at(f, 0)], rel) if (st is None) else rel)
        pos1 = al_wrap((pos + al_len(row)))
        st1 = [al_at(f, 0), al_at(f, 4), al_at(f, 5), al_at(f, 1)]
        sr = (
            [None, st1, None]
            if (ss is None)
            else xa_dw_stmt_rows(xa_dw_rows_from(ss, al_wrap((al_at(f, 0) + 1))), al_at(f, 1), st1, None)
        )
        sbytes = ("" if (nth(2, sr) is None) else xa_dw_join(reverse(nth(2, sr))))
        return xa_dwo_line_rows(tail(fs), head(sr), head(tail(sr)), al_wrap((pos1 + al_len(sbytes))), (cons(sbytes, cons(row, acc)) if (al_len(sbytes) > 0) else cons(row, acc)), rel1)

# One line program at `.debug_line` offset `base` (the `xa-dw-line` layout): `(bytes . relocs)`.
def xa_dwo_line(fs, paths, ss, base):
    fixed = xa_dwc_bytes(reverse([1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0]))
    hrest = (fixed + xa_dw_line_files(paths, None))
    rows = xa_dwo_line_rows(fs, ss, None, al_wrap((al_wrap((base + 10)) + al_len(hrest))), None, None)
    prog = xa_dw_join(reverse(head(rows)))
    after_len = xa_dw_join([xa_dw_u16(4), xa_dw_u32(al_len(hrest)), hrest, prog])
    return cons((xa_dw_u32(al_len(after_len)) + after_len), tail(rows))

# One `.debug_aranges` set at offset `base` for the CU at `.debug_info` offset `cu-off`: `(bytes . relocs)`.
def xa_dwo_aranges(runs, cu_off, base):
    return cons(
        xa_dw_aranges(runs, cu_off),
        cons(
            [al_wrap((base + 6)), 10, sym("info"), cu_off],
            xa_dwo_aranges_rel(runs, al_wrap((base + 16)), None)
        )
    )

# `.text` relocations of the aranges tuple addresses from offset `pos`.
def xa_dwo_aranges_rel(runs, pos, acc):
    if (runs is None):
        return acc
    else:
        return xa_dwo_aranges_rel(tail(runs), al_wrap((pos + 16)), cons([pos, 1, sym("text"), head(head(runs))], acc))

# Relocations of `.debug_frame` from the builder's `(field-offset . code-offset)` list: each FDE's CIE pointer
# (into `.debug_frame`) and initial location (into `.text`).
def xa_dwo_frame_rel(locs, acc):
    if (locs is None):
        return acc
    else:
        l = head(locs)
        return xa_dwo_frame_rel(tail(locs), cons([al_wrap((head(l) - 4)), 10, sym("frame"), 0], cons([head(l), 1, sym("text"), tail(l)], acc)))

# The DWARF sections of the program CU (`ufs`, `usrcs`, `comp-dir`) and the runtime CU (`rfs`, `rsrcs`,
# `rt-comp-dir`) with their relocations: `#(info info-rel line line-rel ranges aranges aranges-rel)`.
# Byte-string half of a `(bytes . relocs)` pair, narrowed for XAO1 unit compilation.
def xa_dwo_bytes(p):
    s = head(p)
    if stringp(s):
        return s
    else:
        return ""

def xa_dwo_debug_sections(ufs, uss, uext, usrcs, rfs, rsrcs, comp_dir, rt_comp_dir):
    l1 = xa_dwo_line(ufs, usrcs, uss, 0)
    l1b = xa_dwo_bytes(l1)
    l2 = xa_dwo_line(rfs, rsrcs, None, al_len(l1b))
    u_runs = xa_dwo_rel_runs(ufs)
    r_runs = xa_dwo_rel_runs(rfs)
    rg1 = xa_dw_ranges(u_runs, None)
    i1 = xa_dwo_cu_info(ufs, ("<unknown>" if (usrcs is None) else head(usrcs)), comp_dir, 0, 0, 0, uext, xa_dw_strtab_new())
    i1b = al_at(i1, 0)
    i2 = xa_dwo_cu_info(rfs, "<alien-runtime>", rt_comp_dir, al_len(rg1), al_len(l1b), al_len(i1b), None, al_at(i1, 1))
    irels = append(al_at(i1, 2), al_at(i2, 2))
    a1 = xa_dwo_aranges(xa_dw_runs(ufs, 0, None, None), 0, 0)
    a1b = xa_dwo_bytes(a1)
    a2 = xa_dwo_aranges(xa_dw_runs(rfs, 0, None, None), al_len(i1b), al_len(a1b))
    return [
        xa_dwo_zero((i1b + al_at(i2, 0)), irels),
        irels,
        xa_dwo_zero((l1b + xa_dwo_bytes(l2)), append(tail(l1), tail(l2))),
        append(tail(l1), tail(l2)),
        (rg1 + xa_dw_ranges(r_runs, None)),
        xa_dwo_zero((a1b + xa_dwo_bytes(a2)), append(tail(a1), tail(a2))),
        append(tail(a1), tail(a2)),
        (al_at(uext, 4) if vecp(uext) else ""),
        xa_dw_strtab_bytes(al_at(i2, 1))
    ]

# Bytes of `s` with every relocated field zeroed (8 bytes for R_X86_64_64, 4 for R_X86_64_32): the value lives in
# the RELA addend only, as assemblers write it, so linkers that add the field's contents to the addend agree with
# those that do not.
def xa_dwo_zero(s, rels):
    m = xa_dwo_field_map(rels, {})
    return xa_dwo_zero_loop(s, xa_dwc_isort(map_keys(m)), m, 0, None)

# Offset -> field size map of relocations.
def xa_dwo_field_map(rels, m):
    if (rels is None):
        return m
    else:
        return xa_dwo_field_map(tail(rels), map_put(m, nth(0, head(rels)), (8 if al_num_eq(nth(1, head(rels)), 1) else 4)))

# Copy `s` from `pos`, replacing the field at each ascending offset of `offs` with zeros.
def xa_dwo_zero_loop(s, offs, m, pos, acc):
    if (offs is None):
        return xa_dw_join(reverse(cons(al_sub(s, pos, al_len(s)), acc)))
    else:
        o = head(offs)
        return xa_dwo_zero_loop(s, tail(offs), m, al_wrap((o + m.get(o))), cons(xa_dw_zeros(m.get(o)), cons(al_sub(s, pos, o), acc)))

# Range-list runs of the records: absolute `.text` offsets, which are relative to the CU base (`.text` + 0).
def xa_dwo_rel_runs(fs):
    return xa_dw_runs(fs, 0, None, None)

# New index of the object's symbol `i`.
def xa_dwo_sym_index(i):
    if (i < 1):
        return i
    elif (i < 4):
        return al_wrap((i + 1))
    else:
        return al_wrap((i + 8))

# Symbol index of a relocation target key.
def xa_dwo_target_sym(k):
    if al_eq(k, sym("text")):
        return 2
    elif al_eq(k, sym("abbrev")):
        return 5
    elif al_eq(k, sym("info")):
        return 6
    elif al_eq(k, sym("line")):
        return 7
    elif al_eq(k, sym("ranges")):
        return 8
    elif al_eq(k, sym("frame")):
        return 9
    elif al_eq(k, sym("loc")):
        return 10
    else:
        return 11

# `.rela` bytes of relocations `(offset type target addend)`, type 1 (64-bit absolute), 2 (32-bit PC-relative),
# or 10 (32-bit absolute), written as R_X86_64_64/PC32/32, or R_AARCH64_ABS64/PREL32/ABS32 (257/261/258) when `a64`.
def xa_dwo_rela(rels, acc, a64):
    if (rels is None):
        return xa_dw_join(reverse(acc))
    else:
        r = head(rels)
        rt = nth(1, r)
        ty = ((257 if al_num_eq(rt, 1) else (261 if al_num_eq(rt, 2) else 258)) if al_truthy(a64) else rt)
        return xa_dwo_rela(tail(rels), cons(
            xa_dw_join([xa_dw_u64(nth(0, r)), xa_dw_u32(ty), xa_dw_u32(xa_dwo_target_sym(nth(2, r))), xa_dw_u64(nth(3, r))]),
            acc
        ), a64)

# Existing `.rela` bytes with every symbol index renumbered by `xa-dwo-sym-index`.
def xa_dwo_shift_rela(r, off, acc):
    if (al_wrap((off + 24)) > al_len(r)):
        return xa_dw_join(reverse(acc))
    else:
        sym_2 = xa_dwo_rd(r, al_wrap((off + 12)), 4)
        return xa_dwo_shift_rela(r, al_wrap((off + 24)), cons(
            xa_dw_join(
                [
                    al_sub(r, off, al_wrap((off + 12))),
                    xa_dw_u32(xa_dwo_sym_index(sym_2)),
                    al_sub(r, al_wrap((off + 16)), al_wrap((off + 24)))
                ]
            ),
            acc
        ))

# Source name for a local `xfn_*` function symbol (nil to keep the name): the record at its address when that
# record is user code.
def xa_dwo_new_name(s, recs):
    if (al_num_eq((al_at(s, 1) & 15), 2) and
        al_num_eq((al_at(s, 1) >> 4), 0) and
        al_truthy(xa_dw_prefix_p(al_at(s, 0), "xfn"))):
        f = recs.get(al_at(s, 4))
        if (al_truthy(f) and al_truthy(al_at(f, 3))):
            return al_at(f, 2)
        else:
            return None
    else:
        return None

# New `.symtab` and `.strtab`: the null symbol, an STT_FILE symbol named `file`, the three section symbols, the
# seven debug section symbols (including `.debug_str`), then the object's other symbols (local `xfn_*` functions
# renamed). Names are appended to the original `.strtab`.
def xa_dwo_symtab(st, strs, syms, recs, file):
    sec = (lambda shndx: xa_dw_join([xa_dw_u32(0), xa_dw_u8(3), xa_dw_u8(0), xa_dw_u16(shndx), xa_dw_u64(0), xa_dw_u64(0)]))
    fsym = xa_dw_join([xa_dw_u32(al_len(strs)), xa_dw_u8(4), xa_dw_u8(0), xa_dw_u16(65521), xa_dw_u64(0), xa_dw_u64(0)])
    head_2 = xa_dw_join(
        [
            al_sub(st, 0, 24),
            fsym,
            al_sub(st, 24, 96),
            sec(10),
            sec(11),
            sec(13),
            sec(15),
            sec(18),
            sec(20),
            sec(21)
        ]
    )
    spos = al_wrap((al_wrap((al_len(strs) + al_len(file))) + 1))
    rest = xa_dwo_symtab_rest(st, tail(tail(tail(tail(syms)))), 96, recs, spos, None, None)
    return cons((head_2 + head(rest)), xa_dw_join([strs, xa_dw_cstr(file), tail(rest)]))

# Copy symbol entries from offset `off`, renaming user functions with names appended at `.strtab` offset `spos`.
def xa_dwo_symtab_rest(st, syms, off, recs, spos, parts, names):
    if (syms is None):
        return cons(xa_dw_join(reverse(parts)), xa_dw_join(reverse(names)))
    else:
        nn = xa_dwo_new_name(head(syms), recs)
        ent = al_sub(st, off, al_wrap((off + 24)))
        if (nn is None):
            return xa_dwo_symtab_rest(st, tail(syms), al_wrap((off + 24)), recs, spos, cons(ent, parts), names)
        else:
            return xa_dwo_symtab_rest(st, tail(syms), al_wrap((off + 24)), recs, al_wrap((al_wrap((spos + al_len(nn))) + 1)), cons((xa_dw_u32(spos) + al_sub(ent, 4, 24)), parts), cons(xa_dw_cstr(nn), names))

# Address -> record map of the function records.
def xa_dwo_rec_map(fs, m):
    if (fs is None):
        return m
    else:
        return xa_dwo_rec_map(tail(fs), map_put(m, al_at(head(fs), 0), head(fs)))

# The original section `h` (named `nm`) as a section record carrying data `d` (nil for SHT_NOBITS).
def xa_dwo_keep(h, nm, d):
    return xa_dw_sec(
        nm,
        al_at(h, 1),
        al_at(h, 2),
        al_at(h, 3),
        0,
        al_at(h, 5),
        al_at(h, 6),
        al_at(h, 7),
        al_at(h, 8),
        al_at(h, 9),
        d
    )

# Section records of the rewritten object (`.shstrtab` data filled in by `xa-dwo-assemble`).
def xa_dwo_sections(b, hs, names, dw, frames, frel, eh, ehrel, symtab, a64):
    h = (lambda i: nth(i, hs))
    d = (lambda i: xa_dwo_sec_data(b, nth(i, hs)))
    return xa_be_leaf_drop_nils(
        [
            xa_dw_sec("", 0, 0, 0, 0, 0, 0, 0, 0, 0, None),
            xa_dwo_keep(h(1), ".text", d(1)),
            xa_dwo_keep(h(2), ".data", d(2)),
            xa_dwo_keep(h(3), ".bss", None),
            xa_dwo_keep(h(4), ".rela.text", xa_dwo_shift_rela(d(4), 0, None)),
            xa_dwo_keep(h(5), ".rela.data", xa_dwo_shift_rela(d(5), 0, None)),
            xa_dw_sec(".symtab", 2, 0, 0, 0, 0, 7, al_wrap((al_at(h(6), 7) + 8)), 8, 24, head(symtab)),
            xa_dw_sec(".strtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, tail(symtab)),
            xa_dw_sec(".shstrtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, ""),
            xa_dwo_keep(h(9), ".note.GNU-stack", ""),
            xa_dw_sec(".debug_abbrev", 1, 0, 0, 0, 0, 0, 0, 1, 0, xa_dw_abbrev()),
            xa_dw_sec(".debug_info", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 0)),
            xa_dw_sec(".rela.debug_info", 4, 64, 0, 0, 0, 6, 11, 8, 24, xa_dwo_rela(al_at(dw, 1), None, a64)),
            xa_dw_sec(".debug_line", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 2)),
            xa_dw_sec(".rela.debug_line", 4, 64, 0, 0, 0, 6, 13, 8, 24, xa_dwo_rela(al_at(dw, 3), None, a64)),
            xa_dw_sec(".debug_ranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 4)),
            xa_dw_sec(".debug_aranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 5)),
            xa_dw_sec(".rela.debug_aranges", 4, 64, 0, 0, 0, 6, 16, 8, 24, xa_dwo_rela(al_at(dw, 6), None, a64)),
            xa_dw_sec(".debug_frame", 1, 0, 0, 0, 0, 0, 0, 8, 0, frames),
            xa_dw_sec(".rela.debug_frame", 4, 64, 0, 0, 0, 6, 18, 8, 24, xa_dwo_rela(frel, None, a64)),
            xa_dw_sec(".debug_loc", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 7)),
            xa_dw_sec(".debug_str", 1, 48, 0, 0, 0, 0, 0, 1, 1, al_at(dw, 8)),
            xa_dw_sec(".eh_frame", (1 if al_truthy(a64) else 1879048193), 2, 0, 0, 0, 0, 0, 8, 0, eh),
            xa_dw_sec(".rela.eh_frame", 4, 64, 0, 0, 0, 6, 22, 8, 24, xa_dwo_rela(ehrel, None, a64)),
            (xa_dwo_keep(h(10), ".note.alien.leaf", d(10)) if al_num_eq(xa_list_len(hs), 11) else None)
        ],
        None
    )

# Lay the sections out after the original ELF header `ehdr`, put `.bss` right after `.data`, append the section
# header table and point the header at it.
def xa_dwo_assemble(ehdr, secs0):
    names = xa_dw_shstrtab(secs0, 0, None, None)
    secs1 = xa_dwo_set_nth(secs0, 8, xa_dw_set_data(nth(8, secs0), head(names)), 0, None)
    pl = xa_dw_place(secs1, 64, None, None)
    data = nth(2, tail(pl))
    bss = nth(3, tail(pl))
    secs2 = xa_dwo_set_nth(tail(pl), 3, xa_dw_sec(
        al_at(bss, 0),
        al_at(bss, 1),
        al_at(bss, 2),
        al_at(bss, 3),
        al_wrap((al_at(data, 4) + al_at(data, 5))),
        al_at(bss, 5),
        al_at(bss, 6),
        al_at(bss, 7),
        al_at(bss, 8),
        al_at(bss, 9),
        None
    ), 0, None)
    endpos = al_wrap((64 + al_len(head(pl))))
    pad = xa_dw_pad(endpos, 8)
    shoff = al_wrap((endpos + al_len(pad)))
    return xa_dw_join(
        [
            xa_dw_patch_ehdr_n(ehdr, shoff, al_len(secs2), 8),
            head(pl),
            pad,
            xa_dw_shdrs(secs2, tail(names), None)
        ]
    )

# List `xs` with element `n` replaced by `v`.
def xa_dwo_set_nth(xs, n, v, i, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_dwo_set_nth(tail(xs), n, v, al_wrap((i + 1)), cons((v if al_num_eq(i, n) else head(xs)), acc))

# ELF header bytes with e_shoff, e_shnum and e_shstrndx replaced (e_shentsize kept).
def xa_dw_patch_ehdr_n(h, shoff, shnum, shstrndx):
    return xa_dw_join([al_sub(h, 0, 40), xa_dw_u64(shoff), al_sub(h, 48, 60), xa_dw_u16(shnum), xa_dw_u16(shstrndx)])

# Build `uext` (`#(pm vm inlm lmap loc-bytes loc-rels structs)`) and statement rows `uss` for an object when
# `extra` (`#(tbl dctx funs ftypes)`) is provided; returns `(uss . uext)`.
def xa_dwo_build_extra(ufs, text, sc, extra, a64, rel1, structs):
    if (not vecp(extra)):
        if (structs is None):
            return cons(None, None)
        else:
            return cons(None, [{}, {}, {}, al_at(sc, 0), "", None, structs])
    else:
        tbl = al_at(extra, 0)
        dctx = al_at(extra, 1)
        funs = al_at(extra, 2)
        ftypes = al_at(extra, 3)
        tsz = al_len(text)
        uss = (xa_dws_label_rows(tbl, 0, tsz) if mapp(tbl) else None)
        inl_map = (
            al_at(al_at(dctx, 3), 1)
            if (vecp(dctx) and (al_len(dctx) > 3) and vecp(al_at(dctx, 3)))
            else None
        )
        fn_locs = (al_at(dctx, 4) if (vecp(dctx) and (al_len(dctx) > 4)) else None)
        vstarts = (xa_dws_var_starts(map_keys(tbl), tbl, 0, tsz, {}) if mapp(tbl) else {})
        jts = (xa_dwl_jt_addrs(map_keys(tbl), tbl, 0, tsz, None) if mapp(tbl) else None)
        inlm = (xa_dws_inline_spans(tbl, inl_map, ufs, 0, tsz) if mapp(tbl) else {})
        va = xa_dwl_cu_all(ufs, funs, ftypes, text, 0, fn_locs, vstarts, jts, a64, rel1, {}, {}, 0, None, None)
        return cons(uss, [al_at(va, 0), al_at(va, 1), inlm, al_at(sc, 0), al_at(va, 2), al_at(va, 3), structs])

# Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`,
# with optional in-memory `extra` (`#(tbl dctx funs ftypes)`) for statement lines, params, locals and inlined frames.
# !caps: (!fs-ro !try)
def xa_dwarf_obj_add_ext(b, dbg, extra):
    if ((al_len(b) >= 32) and al_num_eq(xa_dwo_rd(b, 0, 4), 4277009103)):
        return xa_dwarf_obj_macho_add_ext(b, dbg, None, extra)
    else:
        shoff = xa_dwo_rd(b, 40, 8)
        hs = xa_dwo_shdrs(b, shoff, 0, xa_dwo_rd(b, 60, 2), None)
        names = xa_dwo_sec_names(b, hs, al_at(nth(xa_dwo_rd(b, 62, 2), hs), 4), None)
        if (not al_truthy(xa_dwo_layout_ok_p(b, names))):
            raise RuntimeError("-g: debug info supports the x86-64/AArch64 ELF and Apple Mach-O 64 objects of the Alien object writer only")
        else:
            return xa_dwo_add_checked(b, hs, dbg, al_bool(al_num_eq(xa_dwo_rd(b, 18, 2), 183)), extra)

# Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`.
# !caps: (!fs-ro !try)
def xa_dwarf_obj_add(b, dbg):
    return xa_dwarf_obj_add_ext(b, dbg, None)

# `xa-dwarf-obj-add` once the layout is known (`a64` for an AArch64 object): function model, CFI, DWARF, symbol
# table and the rewritten object.
# !caps: (!fs-ro !try)
def xa_dwo_add_checked(b, hs, dbg, a64, extra):
    text = xa_dwo_sec_data(b, nth(1, hs))
    data = xa_dwo_sec_data(b, nth(2, hs))
    st = xa_dwo_sec_data(b, nth(6, hs))
    strs = xa_dwo_sec_data(b, nth(7, hs))
    syms = xa_dwo_syms(st, strs, 0, None)
    lmap = xa_dwo_code_labels(syms, {})
    usrcs = nth(1, dbg)
    rsrcs = nth(2, dbg)
    sc = xa_dw_scan_sources(usrcs)
    ctx = [
        lmap,
        xa_dwo_fid_names(syms, data, {}),
        xa_dw_lam_owners(xa_dwo_sym_names(syms, None), {}),
        al_at(sc, 0),
        al_at(sc, 1),
        xa_dw_scan_rt_sources(rsrcs, 1, {}, a64),
        al_wrap((al_len(rsrcs) + 1))
    ]
    fs = xa_dw_fill_lines(
        xa_dw_fn_records(xa_dwc_isort(map_keys(lmap)), al_len(text), ctx, None),
        al_at(sc, 2)
    )
    recs = xa_be_leaf_extra_recs(extra)
    cf = xa_be_leaf_cfi_funcs(xa_dw_cfi_funcs(fs, 0, None), recs, None)
    fr = xa_dw_debug_frame(text, 0, cf, a64)
    frel = xa_dwo_frame_rel(al_at(fr, 3), None)
    eh = xa_dw_eh_frame(text, cf, a64)
    disp = xa_dw_display(dbg)
    ufs = xa_dw_filter_user(fs, True, None)
    ex = xa_dwo_build_extra(ufs, text, sc, extra, a64, None, xa_dw_scan_structs(usrcs))
    dw = xa_dwo_debug_sections(ufs, head(ex), tail(ex), al_at(disp, 1), xa_dw_filter_user(fs, None, None), append(al_at(disp, 3), ["<alien-runtime>"]), al_at(disp, 0), al_at(disp, 2))
    return xa_dwo_assemble(al_sub(b, 0, 64), xa_dwo_sections(b, hs, None, dw, xa_dwo_zero(al_at(fr, 0), frel), frel, al_at(eh, 0), al_at(eh, 3), xa_dwo_symtab(st, strs, syms, xa_dwo_rec_map(fs, {}), ("<unknown>" if (al_at(disp, 1) is None) else head(al_at(disp, 1)))), a64))

# True when `b` has the exact 4-command ARM64 `MH_OBJECT` layout of `xa-obj-macho-emit`: 3 sections, or 4 when
# the Wave 4A-1 `__ALIEN,__leaf` metadata section follows `__bss` (`xa-dwo-m-leaf-d` gives the command shift).
def xa_dwo_m_layout_ok_p(b):
    d = xa_dwo_m_leaf_d(b)
    return (
        al_bool((al_len(b) >= al_wrap((480 + d)))) and
        (
            al_bool(al_num_eq(xa_dwo_rd(b, 0, 4), 4277009103)) and
            (
                al_bool(al_num_eq(xa_dwo_rd(b, 4, 4), 16777228)) and
                (
                    al_bool(al_num_eq(xa_dwo_rd(b, 12, 4), 1)) and
                    (
                        al_bool(al_num_eq(xa_dwo_rd(b, 16, 4), 4)) and
                        (
                            al_bool(al_num_eq(xa_dwo_rd(b, 20, 4), al_wrap((440 + d)))) and
                            (
                                al_bool(al_num_eq(xa_dwo_rd(b, 32, 4), 25)) and
                                (
                                    al_bool(al_num_eq(xa_dwo_rd(b, 36, 4), al_wrap((312 + d)))) and
                                    (
                                        al_bool(al_num_eq(xa_dwo_rd(b, 96, 4), (3 if al_num_eq(d, 0) else 4))) and
                                        (
                                            al_bool(al_num_eq(xa_dwo_rd(b, al_wrap((344 + d)), 4), 50)) and
                                            (
                                                al_bool(al_num_eq(xa_dwo_rd(b, al_wrap((368 + d)), 4), 2)) and
                                                al_bool(al_num_eq(xa_dwo_rd(b, al_wrap((392 + d)), 4), 11))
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

# Load-command shift of a writer object: 80 when its segment holds the fourth section `__ALIEN,__leaf` (no
# relocations, `S_ATTR_DEBUG`), else 0.
def xa_dwo_m_leaf_d(b):
    if ((al_len(b) >= 560) and
        al_num_eq(xa_dwo_rd(b, 96, 4), 4) and
        al_equal(al_sub(b, 344, 360), xa_dwo_m_name16("__leaf")) and
        al_equal(al_sub(b, 360, 376), xa_dwo_m_name16("__ALIEN")) and
        al_num_eq(xa_dwo_rd(b, 404, 4), 0) and
        al_num_eq(xa_dwo_rd(b, 408, 4), 33554432)):
        return 80
    else:
        return 0

# 16-byte NUL-padded Mach-O section or segment name field of s.
def xa_dwo_m_name16(s):
    return xa_macho_blist_str_loop(reverse(xa_macho_push_fixed_str(s, 16, None)), None, 0, None)

# Parse `n` `nlist_64` records starting at `off` in `b`, resolving names through `strtab`, into a list of
# `#(name n_type n_sect n_desc n_value)` records.
def xa_dwo_m_nlists(b, off, i, n, strtab, acc):
    if (i >= n):
        return reverse(acc)
    else:
        p = al_wrap((off + al_wrap((i * 16))))
        strx = xa_dwo_rd(b, p, 4)
        nm = (xa_dwo_cstr_at(strtab, strx) if (strx < al_len(strtab)) else "")
        return xa_dwo_m_nlists(b, off, al_wrap((i + 1)), n, strtab, cons(
            [
                nm,
                al_at(b, al_wrap((p + 4))),
                al_at(b, al_wrap((p + 5))),
                xa_dwo_rd(b, al_wrap((p + 6)), 2),
                xa_dwo_rd(b, al_wrap((p + 8)), 8)
            ],
            acc
        ))

# Pack `r_word1` of a section-relative `ARM64_RELOC_UNSIGNED` (type 0, length 3 = 8-byte, extern = 0, pcrel = 0)
# targeting 1-based section ordinal `sect-ord` (1 = `__TEXT,__text`), matching `llvm-mc`.
def xa_dwo_m_rel1(sect_ord):
    return ((sect_ord & 16777215) | 100663296)

# Build `lmap` (`offset -> label-list`), `fidn` (`fid -> source-name`) and `all-names` from ObjBundle `locals`/`globals`.
def xa_dwo_m_bundle_syms(defs, data, lmap, fidn, names):
    if (defs is None):
        return [lmap, fidn, names]
    else:
        d = head(defs)
        nm = xa_obj_sym_name(d)
        sec = xa_obj_sym_sec(d)
        off = xa_obj_sym_off(d)
        lmap1 = (
            map_put(lmap, off, cons(nm, lmap.get(off)))
            if (al_eq(sec, sym("text")) and al_truthy(xa_dw_fn_label_p(nm)))
            else lmap
        )
        fid = (
            xa_dw_digits(nm, 4)
            if (al_eq(sec, sym("data")) and al_truthy(xa_dw_prefix_p(nm, "xen_")))
            else None
        )
        fidn1 = (
            map_put(fidn, fid, xa_dwo_cstr_at(data, off))
            if (al_truthy(fid) and (off < al_len(data)))
            else fidn
        )
        return xa_dwo_m_bundle_syms(tail(defs), data, lmap1, fidn1, cons(nm, names))

# Build fallback `lmap` from Mach-O `LC_SYMTAB` `__text` symbols when called without ObjBundle metadata.
def xa_dwo_m_symtab_lmap(syms, m):
    if (syms is None):
        return m
    else:
        s = head(syms)
        nm0 = al_at(s, 0)
        nty = al_at(s, 1)
        nm = (
            al_sub(nm0, 1, al_len(nm0))
            if (al_num_eq((nty & 1), 1) and (al_len(nm0) > 1) and al_num_eq(al_at(nm0, 0), 95))
            else nm0
        )
        return xa_dwo_m_symtab_lmap(tail(syms), (
            map_put(m, al_at(s, 4), cons(nm, m.get(al_at(s, 4))))
            if (al_num_eq(al_at(s, 2), 1) and al_num_eq((nty & 14), 14) and al_truthy(xa_dw_fn_label_p(nm)))
            else m
        ))

# One Mach-O compile unit at `__debug_info` offset `base`, threading `.debug_str` builder `st`: returns
# `#(bytes st1 relocs)`. Cross-section offsets are in-place; CU `DW_AT_low_pc` is unrelocated 0.
def xa_dwo_m_cu_info(fs, name, comp_dir, ranges_off, line_off, base, rel1, uext, st):
    sp0 = xa_dw_strtab_add(xa_dw_producer(), st)
    sp1 = xa_dw_strtab_add(name, tail(sp0))
    sp2 = xa_dw_strtab_add(comp_dir, tail(sp1))
    cu = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u32(head(sp0)),
            xa_dw_u16(xa_dw_lang()),
            xa_dw_u32(head(sp1)),
            xa_dw_u32(head(sp2)),
            xa_dw_u64(0),
            xa_dw_u32(ranges_off),
            xa_dw_u32(line_off)
        ]
    )
    pm = (al_at(uext, 0) if vecp(uext) else None)
    vm = (al_at(uext, 1) if vecp(uext) else None)
    inlm = (al_at(uext, 2) if vecp(uext) else None)
    lmap = (al_at(uext, 3) if vecp(uext) else None)
    structs = (al_at(uext, 6) if (vecp(uext) and (al_len(uext) > 6)) else None)
    cu_off0 = al_wrap((11 + al_len(cu)))
    need_bt = (
        al_bool((not (structs is None))) or
        ((mapp(pm) and al_bool((al_len(pm) > 0))) or (mapp(vm) and al_bool((al_len(vm) > 0))))
    )
    bt = (
        xa_dw_base_types_st(cu_off0, 0, tail(sp2), None, None)
        if al_truthy(need_bt)
        else ["", {}, tail(sp2), None]
    )
    cu_off1 = al_wrap((cu_off0 + al_len(al_at(bt, 0))))
    st_ty = (
        ["", al_at(bt, 1), al_at(bt, 2), None]
        if (structs is None)
        else xa_dw_struct_types_st(structs, al_at(bt, 1), cu_off1, 0, 8, al_at(bt, 2), None, None, None)
    )
    cu_off2 = al_wrap((cu_off1 + al_len(al_at(st_ty, 0))))
    callees = (
        xa_dw_all_inl_callees(xa_dwc_isort(map_keys(inlm)), inlm, {}, None)
        if (mapp(inlm) and (al_len(inlm) > 0))
        else None
    )
    ab = (
        ["", {}, al_at(st_ty, 2), None]
        if (callees is None)
        else xa_dw_abstract_subs_st(callees, lmap, cu_off2, 0, al_at(st_ty, 2), None, None, None, {})
    )
    dies = xa_dwo_dies(fs, pm, vm, inlm, al_at(st_ty, 1), al_at(ab, 1), al_wrap((base + al_wrap((cu_off2 + al_len(al_at(ab, 0)))))), rel1, al_at(ab, 2), None, None)
    body = xa_dw_join(
        cons(
            cu,
            cons(al_at(bt, 0), cons(al_at(st_ty, 0), cons(al_at(ab, 0), append(al_at(dies, 0), [xa_dw_u8(0)]))))
        )
    )
    hdr = xa_dw_join([xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(8)])
    return [
        xa_dw_join([xa_dw_u32(al_wrap((al_len(hdr) + al_len(body)))), hdr, body]),
        al_at(dies, 1),
        al_at(dies, 2)
    ]

# Mach-O line-program rows with section-relative `ARM64_RELOC_UNSIGNED` (`rel1`) and optional statement rows `ss`.
def xa_dwo_m_line_rows(fs, ss, st, pos, rel1, acc, rel):
    if ((fs is None) and (st is None)):
        return cons(acc, rel)
    elif ((fs is None) or
        al_num_eq(al_at(head(fs), 5), 0) or
        (pairp(st) and (not al_num_eq(nth(3, st), al_at(head(fs), 0))))):
        if (st is None):
            return xa_dwo_m_line_rows(tail(fs), ss, None, pos, rel1, acc, rel)
        else:
            c = xa_dw_line_close(st)
            return xa_dwo_m_line_rows(fs, ss, None, al_wrap((pos + al_len(c))), rel1, cons(c, acc), rel)
    else:
        f = head(fs)
        row = xa_dw_line_row(f, st)
        rel2 = (cons(cons(al_wrap((pos + 3)), rel1), rel) if (st is None) else rel)
        pos1 = al_wrap((pos + al_len(row)))
        st1 = [al_at(f, 0), al_at(f, 4), al_at(f, 5), al_at(f, 1)]
        sr = (
            [None, st1, None]
            if (ss is None)
            else xa_dw_stmt_rows(xa_dw_rows_from(ss, al_wrap((al_at(f, 0) + 1))), al_at(f, 1), st1, None)
        )
        sbytes = ("" if (nth(2, sr) is None) else xa_dw_join(reverse(nth(2, sr))))
        return xa_dwo_m_line_rows(tail(fs), head(sr), head(tail(sr)), al_wrap((pos1 + al_len(sbytes))), rel1, (cons(sbytes, cons(row, acc)) if (al_len(sbytes) > 0) else cons(row, acc)), rel2)

# One Mach-O line program at `__debug_line` offset `base`: `(bytes . relocs)`.
def xa_dwo_m_line(fs, paths, ss, base, rel1):
    fixed = xa_dwc_bytes(reverse([1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0]))
    hrest = (fixed + xa_dw_line_files(paths, None))
    rows = xa_dwo_m_line_rows(fs, ss, None, al_wrap((al_wrap((base + 10)) + al_len(hrest))), rel1, None, None)
    prog = xa_dw_join(reverse(head(rows)))
    after_len = xa_dw_join([xa_dw_u16(4), xa_dw_u32(al_len(hrest)), hrest, prog])
    return cons((xa_dw_u32(al_len(after_len)) + after_len), tail(rows))

# One Mach-O `__debug_ranges` list from offset `pos`: `(bytes . relocs)`, with `ARM64_RELOC_UNSIGNED` on every entry.
def xa_dwo_m_ranges(runs, pos, rel1, acc, rel):
    if (runs is None):
        return cons(xa_dw_join(reverse(cons(xa_dw_u64(0), cons(xa_dw_u64(0), acc)))), rel)
    else:
        r = head(runs)
        return xa_dwo_m_ranges(tail(runs), al_wrap((pos + 16)), rel1, cons(xa_dw_u64(tail(r)), cons(xa_dw_u64(head(r)), acc)), cons(cons(al_wrap((pos + 8)), rel1), cons(cons(pos, rel1), rel)))

# One Mach-O `__debug_aranges` set at offset `base` for CU at `cu-off`: `(bytes . relocs)`.
def xa_dwo_m_aranges(runs, cu_off, base, rel1):
    tr = xa_dwo_m_aranges_tuples(runs, al_wrap((base + 16)), rel1, None, None)
    body = xa_dw_join(
        [
            xa_dw_u16(2),
            xa_dw_u32(cu_off),
            xa_dw_u8(8),
            xa_dw_u8(0),
            xa_dw_u32(0),
            head(tr),
            xa_dw_u64(0),
            xa_dw_u64(0)
        ]
    )
    return cons((xa_dw_u32(al_len(body)) + body), tail(tr))

# Mach-O aranges `(addr, len)` tuple bytes and `ARM64_RELOC_UNSIGNED` relocations from offset `pos`.
def xa_dwo_m_aranges_tuples(runs, pos, rel1, acc, rel):
    if (runs is None):
        return cons(xa_dw_join(reverse(acc)), rel)
    else:
        r = head(runs)
        return xa_dwo_m_aranges_tuples(tail(runs), al_wrap((pos + 16)), rel1, cons((xa_dw_u64(head(r)) + xa_dw_u64(al_wrap((tail(r) - head(r))))), acc), cons(cons(pos, rel1), rel))

# Collect Mach-O `ARM64_RELOC_UNSIGNED` relocation pairs for FDE initial locations (addresses already in place).
def xa_dwo_m_frame_rels(locs, rel1, acc):
    if (locs is None):
        return acc
    else:
        return xa_dwo_m_frame_rels(tail(locs), rel1, cons(cons(head(head(locs)), rel1), acc))

# Build all Mach-O `__DWARF` sections and their `ARM64_RELOC_UNSIGNED` relocation lists:
# `#(info info-rel line line-rel ranges ranges-rel aranges aranges-rel loc loc-rel str)`.
def xa_dwo_m_debug_sections(ufs, uss, uext, usrcs, rfs, rsrcs, comp_dir, rt_comp_dir, rel1):
    l1 = xa_dwo_m_line(ufs, usrcs, uss, 0, rel1)
    l1b = xa_dwo_bytes(l1)
    l2 = xa_dwo_m_line(rfs, rsrcs, None, al_len(l1b), rel1)
    u_runs = xa_dw_runs(ufs, 0, None, None)
    r_runs = xa_dw_runs(rfs, 0, None, None)
    rg1 = xa_dwo_m_ranges(u_runs, 0, rel1, None, None)
    rg1b = xa_dwo_bytes(rg1)
    rg2 = xa_dwo_m_ranges(r_runs, al_len(rg1b), rel1, None, None)
    i1 = xa_dwo_m_cu_info(ufs, ("<unknown>" if (usrcs is None) else head(usrcs)), comp_dir, 0, 0, 0, rel1, uext, xa_dw_strtab_new())
    i1b = al_at(i1, 0)
    i2 = xa_dwo_m_cu_info(rfs, "<alien-runtime>", rt_comp_dir, al_len(rg1b), al_len(l1b), al_len(i1b), rel1, None, al_at(i1, 1))
    a1 = xa_dwo_m_aranges(u_runs, 0, 0, rel1)
    a1b = xa_dwo_bytes(a1)
    a2 = xa_dwo_m_aranges(r_runs, al_len(i1b), al_len(a1b), rel1)
    return [
        (i1b + al_at(i2, 0)),
        append(al_at(i1, 2), al_at(i2, 2)),
        (l1b + xa_dwo_bytes(l2)),
        append(tail(l1), tail(l2)),
        (rg1b + xa_dwo_bytes(rg2)),
        append(tail(rg1), tail(rg2)),
        (a1b + xa_dwo_bytes(a2)),
        append(tail(a1), tail(a2)),
        (al_at(uext, 4) if vecp(uext) else ""),
        (al_at(uext, 5) if vecp(uext) else None),
        xa_dw_strtab_bytes(al_at(i2, 1))
    ]

# Collect the set of all existing symbol names in parsed `syms` to prevent rename collisions.
def xa_dwo_m_sym_name_set(syms, m):
    if (syms is None):
        return m
    else:
        return xa_dwo_m_sym_name_set(tail(syms), map_put(m, al_at(head(syms), 0), True))

# Map local symbol index -> `"_<source-name>"` for local `xfn_*` user functions, skipping any candidate name that
# collides with an existing symbol (such as `_main`, `export-c` globals, libc undefs, or an earlier rename).
def xa_dwo_m_rename_map(locals, syms, n_anc, i, recs, used, m):
    if ((locals is None) or (syms is None)):
        return m
    else:
        d = head(locals)
        s = head(syms)
        nm = xa_obj_sym_name(d)
        off = xa_obj_sym_off(d)
        f = (
            recs.get(off)
            if (al_eq(xa_obj_sym_sec(d), sym("text")) and
                al_num_eq(al_at(s, 2), 1) and
                al_num_eq(al_at(s, 4), off) and
                al_truthy(xa_dw_prefix_p(nm, "xfn")))
            else None
        )
        cand = (("_" + al_at(f, 2)) if (al_truthy(f) and al_eq(al_at(f, 3), True)) else None)
        ok = (al_bool((not (cand is None))) and al_bool((not (cand in used))))
        return xa_dwo_m_rename_map(tail(locals), tail(syms), n_anc, al_wrap((i + 1)), recs, (map_put(used, cand, True) if al_truthy(ok) else used), (map_put(m, al_wrap((n_anc + i)), cand) if al_truthy(ok) else m))

# Shift `n_value` of every defined `__DATA,__bss` (`n_sect == 3`, `N_SECT`, non-STAB) symbol by `delta`.
def xa_dwo_m_shift_bss_syms(sym_list, delta, acc):
    if al_num_eq(delta, 0):
        return sym_list
    elif (sym_list is None):
        return reverse(acc)
    else:
        s = head(sym_list)
        nty = nth(1, s)
        nsec = nth(2, s)
        in_bss = (
            al_bool(al_num_eq((nty & 224), 0)) and
            (al_bool(al_num_eq((nty & 14), 14)) and al_bool(al_num_eq(nsec, 3)))
        )
        return xa_dwo_m_shift_bss_syms(tail(sym_list), delta, cons(
            ([nth(0, s), nty, nsec, nth(3, s), al_wrap((nth(4, s) + delta))] if al_truthy(in_bss) else s),
            acc
        ))

# Drop the first `k` elements of list `xs`.
def xa_dwo_m_drop(xs, k):
    if ((k <= 0) or (xs is None)):
        return xs
    else:
        return xa_dwo_m_drop(tail(xs), al_wrap((k - 1)))

# Convert parsed `#(name n_type n_sect n_desc n_value)` records to `(name n_type n_sect n_desc n_value)` for
# `xa-macho-build-strtab`, applying local symbol renames from `rmap` without changing any index.
def xa_dwo_m_syms_to_list(syms, i, rmap, acc):
    if (syms is None):
        return reverse(acc)
    else:
        s = head(syms)
        rn = rmap.get(i)
        nm = (al_at(s, 0) if (rn is None) else rn)
        return xa_dwo_m_syms_to_list(tail(syms), al_wrap((i + 1)), rmap, cons([nm, al_at(s, 1), al_at(s, 2), al_at(s, 3), al_at(s, 4)], acc))

# Sort and serialize a Mach-O relocation list `(r_address . r_word1)` into `(count . flat-bytes)`.
def xa_dwo_m_enc_rel(rels):
    sorted = xa_macho_sort_relocs_desc(rels)
    return cons(xa_list_len(sorted), xa_macho_relocs_str_loop(sorted, None, 0, None))

# Emit the Mach-O 64 header and load commands (`LC_SEGMENT_64` with 11 sections, or 12 with `__ALIEN,__leaf`,
# `LC_BUILD_VERSION`, `LC_SYMTAB`, `LC_DYSYMTAB`, 8-byte pad): `hsz` bytes, 1120 or 1200.
def xa_dwo_m_header(mh_flags, lc_bver, lc_dysym, vmsize, filesize, sects, sym_off, nsyms, str_off, str_sz, hsz):
    a0 = (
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
                                                            (lambda __th_8: xa_macho_push_u32(0, __th_8))(xa_macho_push_u32(mh_flags, __th_7))
                                                    )(xa_macho_push_u32(al_wrap((hsz - 40)), __th_6))
                                            )(xa_macho_push_u32(4, __th_5))
                                    )(xa_macho_push_u32(1, __th_4))
                            )(xa_macho_push_u32(0, __th_3))
                    )(xa_macho_push_u32(16777228, __th_2))
            )(xa_macho_push_u32(4277009103, __th_1))
    )(None)
    a1 = (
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
                                                                                            xa_macho_push_u32(0, __th_11)
                                                                                    )(xa_macho_push_u32(al_div(al_wrap((hsz - 240)), 80), __th_10))
                                                                            )(xa_macho_push_u32(7, __th_9))
                                                                    )(xa_macho_push_u32(7, __th_8))
                                                            )(xa_macho_push_u64(filesize, __th_7))
                                                    )(xa_macho_push_u64(hsz, __th_6))
                                            )(xa_macho_push_u64(vmsize, __th_5))
                                    )(xa_macho_push_u64(0, __th_4))
                            )(xa_macho_push_fixed_str("", 16, __th_3))
                    )(xa_macho_push_u32(al_wrap((hsz - 168)), __th_2))
            )(xa_macho_push_u32(25, __th_1))
    )(a0)
    a2 = xa_dwo_m_push_sects(sects, a1)
    head_2 = xa_macho_blist_str_loop(reverse(a2), None, 0, None)
    symcmd = xa_macho_blist_str_loop(
        reverse(
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (
                                                lambda __th_5:
                                                    (lambda __th_6: xa_macho_push_u32(str_sz, __th_6))(xa_macho_push_u32(str_off, __th_5))
                                            )(xa_macho_push_u32(nsyms, __th_4))
                                    )(xa_macho_push_u32(sym_off, __th_3))
                            )(xa_macho_push_u32(24, __th_2))
                    )(xa_macho_push_u32(2, __th_1))
            )(None)
        ),
        None,
        0,
        None
    )
    return bytes_concat([head_2, lc_bver, symcmd, lc_dysym, xa_dw_zeros(8)])

# Push a list of 11 (or 12) section descriptors `#(sect seg addr sz off align reloff nreloc flags)` onto byte accumulator `acc`.
def xa_dwo_m_push_sects(sects, acc):
    if (sects is None):
        return acc
    else:
        s = head(sects)
        return xa_dwo_m_push_sects(tail(sects), xa_macho_push_sect64(
            al_at(s, 0),
            al_at(s, 1),
            al_at(s, 2),
            al_at(s, 3),
            al_at(s, 4),
            al_at(s, 5),
            al_at(s, 6),
            al_at(s, 7),
            al_at(s, 8),
            acc
        ))

# Assemble the rewritten Mach-O 64 object with untouched `__text`/`__data` bytes, 8 `__DWARF` sections (including
# `__debug_str`), relocations, renamed `LC_SYMTAB` and `strtab`. `orig` carries `#(mh-flags lc-bver lc-dysym text
# data bss-addr bss-sz text-pad data-addr trel-n trel-bytes drel-n drel-bytes leaf)` and `dw` carries the 8 DWARF
# blobs + 6 encoded reloc pairs. A non-nil `leaf` (the `__ALIEN,__leaf` payload) is copied verbatim as the fourth
# section, its bytes after `__debug_str`, with `__bss` (zerofill) still last in the address space.
def xa_dwo_m_assemble(orig, dw, sym_list):
    leaf = al_at(orig, 13)
    hsz = (1120 if (leaf is None) else 1200)
    lsz = (0 if (leaf is None) else al_len(leaf))
    text = al_at(orig, 3)
    data = al_at(orig, 4)
    text_sz = al_len(text)
    data_sz = al_len(data)
    data_addr = al_at(orig, 8)
    text_pad = al_at(orig, 7)
    data_off = al_wrap((hsz + data_addr))
    bss_addr = al_at(orig, 5)
    bss_sz = al_at(orig, 6)
    ab = al_at(dw, 0)
    inf = al_at(dw, 1)
    ln = al_at(dw, 2)
    rg = al_at(dw, 3)
    ar = al_at(dw, 4)
    fr = al_at(dw, 5)
    lc = al_at(dw, 6)
    dstr = al_at(dw, 13)
    after_data = al_wrap((data_off + data_sz))
    d0_off = xa_macho_align_up(after_data, 8)
    d0_pad = al_wrap((d0_off - after_data))
    d0_addr = al_wrap((d0_off - hsz))
    ab_off = d0_off
    ab_addr = d0_addr
    in_off = al_wrap((ab_off + al_len(ab)))
    in_addr = al_wrap((ab_addr + al_len(ab)))
    ln_off = al_wrap((in_off + al_len(inf)))
    ln_addr = al_wrap((in_addr + al_len(inf)))
    rg_off = al_wrap((ln_off + al_len(ln)))
    rg_addr = al_wrap((ln_addr + al_len(ln)))
    ar_off = al_wrap((rg_off + al_len(rg)))
    ar_addr = al_wrap((rg_addr + al_len(rg)))
    ar_end_off = al_wrap((ar_off + al_len(ar)))
    ar_end_addr = al_wrap((ar_addr + al_len(ar)))
    fr_off = xa_macho_align_up(ar_end_off, 8)
    fr_pad = al_wrap((fr_off - ar_end_off))
    fr_addr = xa_macho_align_up(ar_end_addr, 8)
    lc_off = al_wrap((fr_off + al_len(fr)))
    lc_addr = al_wrap((fr_addr + al_len(fr)))
    ds_off = al_wrap((lc_off + al_len(lc)))
    ds_addr = al_wrap((lc_addr + al_len(lc)))
    ds_end0 = al_wrap((ds_off + al_len(dstr)))
    lf_off = xa_macho_align_up(ds_end0, 4)
    lf_pad = (0 if (leaf is None) else al_wrap((lf_off - ds_end0)))
    lf_addr = al_wrap((lf_off - hsz))
    ds_end_off = al_wrap((al_wrap((ds_end0 + lf_pad)) + lsz))
    new_bss_addr = xa_macho_align_up(al_wrap((ds_end_off - hsz)), 16)
    vmsize = al_wrap((new_bss_addr + bss_sz))
    filesize = al_wrap((ds_end_off - hsz))
    rel0 = xa_macho_align_up(ds_end_off, 8)
    rel0_pad = al_wrap((rel0 - ds_end_off))
    tn = al_at(orig, 9)
    tb = al_at(orig, 10)
    dn = al_at(orig, 11)
    db = al_at(orig, 12)
    in_r = al_at(dw, 7)
    ln_r = al_at(dw, 8)
    rg_r = al_at(dw, 9)
    ar_r = al_at(dw, 10)
    fr_r = al_at(dw, 11)
    lc_r = al_at(dw, 12)
    trel_off = (rel0 if (tn > 0) else 0)
    p1 = al_wrap((rel0 + al_len(tb)))
    drel_off = (p1 if (dn > 0) else 0)
    p2 = al_wrap((p1 + al_len(db)))
    irel_off = (p2 if (head(in_r) > 0) else 0)
    p3 = al_wrap((p2 + al_len(tail(in_r))))
    lrel_off = (p3 if (head(ln_r) > 0) else 0)
    p4 = al_wrap((p3 + al_len(tail(ln_r))))
    rgrel_off = (p4 if (head(rg_r) > 0) else 0)
    p5 = al_wrap((p4 + al_len(tail(rg_r))))
    arel_off = (p5 if (head(ar_r) > 0) else 0)
    p6 = al_wrap((p5 + al_len(tail(ar_r))))
    frel_off = (p6 if (head(fr_r) > 0) else 0)
    p7 = al_wrap((p6 + al_len(tail(fr_r))))
    lcrel_off = (p7 if (head(lc_r) > 0) else 0)
    p8 = al_wrap((p7 + al_len(tail(lc_r))))
    sym_off = xa_macho_align_up(p8, 8)
    sym_pad = al_wrap((sym_off - p8))
    sym_list2 = xa_dwo_m_shift_bss_syms(sym_list, al_wrap((new_bss_addr - bss_addr)), None)
    nsyms = xa_list_len(sym_list2)
    str_off = al_wrap((sym_off + al_wrap((nsyms * 16))))
    st_res = xa_macho_build_strtab(sym_list2, 1, [bytes_byte(0)], None)
    sects = [
        ["__text", "__TEXT", 0, text_sz, hsz, 4, trel_off, tn, 2147484672],
        ["__data", "__DATA", data_addr, data_sz, data_off, 4, drel_off, dn, 0],
        ["__bss", "__DATA", new_bss_addr, bss_sz, 0, 4, 0, 0, 1],
        (None if (leaf is None) else ["__leaf", "__ALIEN", lf_addr, lsz, lf_off, 2, 0, 0, 33554432]),
        ["__debug_abbrev", "__DWARF", ab_addr, al_len(ab), ab_off, 0, 0, 0, 33554432],
        ["__debug_info", "__DWARF", in_addr, al_len(inf), in_off, 0, irel_off, head(in_r), 33554432],
        ["__debug_line", "__DWARF", ln_addr, al_len(ln), ln_off, 0, lrel_off, head(ln_r), 33554432],
        ["__debug_ranges", "__DWARF", rg_addr, al_len(rg), rg_off, 0, rgrel_off, head(rg_r), 33554432],
        ["__debug_aranges", "__DWARF", ar_addr, al_len(ar), ar_off, 0, arel_off, head(ar_r), 33554432],
        ["__debug_frame", "__DWARF", fr_addr, al_len(fr), fr_off, 3, frel_off, head(fr_r), 33554432],
        ["__debug_loc", "__DWARF", lc_addr, al_len(lc), lc_off, 0, lcrel_off, head(lc_r), 33554432],
        ["__debug_str", "__DWARF", ds_addr, al_len(dstr), ds_off, 0, 0, 0, 33554432]
    ]
    hdr = xa_dwo_m_header(al_at(orig, 0), al_at(orig, 1), al_at(orig, 2), vmsize, filesize, xa_be_leaf_drop_nils(sects, None), sym_off, nsyms, str_off, nth(0, st_res), hsz)
    return bytes_concat(
        [
            hdr,
            text,
            xa_dw_zeros(text_pad),
            data,
            xa_dw_zeros(d0_pad),
            ab,
            inf,
            ln,
            rg,
            ar,
            xa_dw_zeros(fr_pad),
            fr,
            lc,
            dstr,
            xa_dw_zeros(lf_pad),
            ("" if (leaf is None) else leaf),
            xa_dw_zeros(rel0_pad),
            tb,
            db,
            tail(in_r),
            tail(ln_r),
            tail(rg_r),
            tail(ar_r),
            tail(fr_r),
            tail(lc_r),
            xa_dw_zeros(sym_pad),
            xa_macho_nlists_str_loop(nth(2, st_res), None, 0, None),
            nth(1, st_res)
        ]
    )

# Add Apple `__DWARF` 4 sections, AArch64 CFI (including callee-saved x19..x28) and `ARM64_RELOC_UNSIGNED`
# relocations to the Mach-O 64 `MH_OBJECT` byte string `b`, with optional `sym-info` and in-memory `extra`.
# !caps: (!fs-ro !try)
def xa_dwarf_obj_macho_add_ext(b, dbg, sym_info, extra):
    if al_truthy(xa_obj_leaf_twin_bytes_p(b)):
        return b
    elif (not al_truthy(xa_dwo_m_layout_ok_p(b))):
        raise RuntimeError("-g: debug info supports the ARM64 Mach-O 64 objects of the Alien object writer only")
    else:
        d = xa_dwo_m_leaf_d(b)
        text_sz = xa_dwo_rd(b, 144, 8)
        text_off = xa_dwo_rd(b, 152, 4)
        trel_off = xa_dwo_rd(b, 160, 4)
        n_trel = xa_dwo_rd(b, 164, 4)
        data_addr = xa_dwo_rd(b, 216, 8)
        data_sz = xa_dwo_rd(b, 224, 8)
        data_off = xa_dwo_rd(b, 232, 4)
        drel_off = xa_dwo_rd(b, 240, 4)
        n_drel = xa_dwo_rd(b, 244, 4)
        bss_addr = xa_dwo_rd(b, 296, 8)
        bss_sz = xa_dwo_rd(b, 304, 8)
        sym_off = xa_dwo_rd(b, al_wrap((376 + d)), 4)
        nsyms = xa_dwo_rd(b, al_wrap((380 + d)), 4)
        str_off = xa_dwo_rd(b, al_wrap((384 + d)), 4)
        str_sz = xa_dwo_rd(b, al_wrap((388 + d)), 4)
        n_loc = xa_dwo_rd(b, al_wrap((404 + d)), 4)
        leaf = (
            None
            if al_num_eq(d, 0)
            else al_sub(b, xa_dwo_rd(b, 392, 4), al_wrap((xa_dwo_rd(b, 392, 4) + xa_dwo_rd(b, 384, 8))))
        )
        text = al_sub(b, text_off, al_wrap((text_off + text_sz)))
        data = al_sub(b, data_off, al_wrap((data_off + data_sz)))
        strtab = al_sub(b, str_off, al_wrap((str_off + str_sz)))
        syms = xa_dwo_m_nlists(b, sym_off, 0, nsyms, strtab, None)
        rel1 = xa_dwo_m_rel1(1)
        bs = (
            xa_dwo_m_bundle_syms(append(head(sym_info), tail(sym_info)), data, {}, {}, None)
            if pairp(sym_info)
            else [xa_dwo_m_symtab_lmap(syms, {}), {}, None]
        )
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
            xa_dw_scan_rt_sources(rsrcs, 1, {}, True),
            al_wrap((al_len(rsrcs) + 1))
        ]
        fs = xa_dw_fill_lines(xa_dw_fn_records(xa_dwc_isort(map_keys(lmap)), text_sz, ctx, None), al_at(sc, 2))
        fr0 = xa_dw_debug_frame(
            text,
            0,
            xa_be_leaf_cfi_funcs(xa_dw_cfi_funcs(fs, 0, None), xa_be_leaf_extra_recs(extra), None),
            True
        )
        frels = xa_dwo_m_frame_rels(al_at(fr0, 3), rel1, None)
        disp = xa_dw_display(dbg)
        ufs = xa_dw_filter_user(fs, True, None)
        ex = xa_dwo_build_extra(ufs, text, sc, extra, True, rel1, xa_dw_scan_structs(usrcs))
        dw0 = xa_dwo_m_debug_sections(ufs, head(ex), tail(ex), al_at(disp, 1), xa_dw_filter_user(fs, None, None), append(al_at(disp, 3), ["<alien-runtime>"]), al_at(disp, 0), al_at(disp, 2), rel1)
        n_anc = (al_wrap((n_loc - xa_list_len(head(sym_info)))) if pairp(sym_info) else -1)
        rmap = (
            xa_dwo_m_rename_map(head(sym_info), xa_dwo_m_drop(syms, n_anc), n_anc, 0, xa_dwo_rec_map(fs, {}), xa_dwo_m_sym_name_set(syms, {}), {})
            if (pairp(sym_info) and (n_anc >= 0))
            else {}
        )
        sym_list = xa_dwo_m_syms_to_list(syms, 0, rmap, None)
        orig = [
            xa_dwo_rd(b, 24, 4),
            al_sub(b, al_wrap((344 + d)), al_wrap((368 + d))),
            al_sub(b, al_wrap((392 + d)), al_wrap((472 + d))),
            text,
            data,
            bss_addr,
            bss_sz,
            al_wrap((data_addr - text_sz)),
            data_addr,
            n_trel,
            (al_sub(b, trel_off, al_wrap((trel_off + al_wrap((n_trel * 8))))) if (n_trel > 0) else ""),
            n_drel,
            (al_sub(b, drel_off, al_wrap((drel_off + al_wrap((n_drel * 8))))) if (n_drel > 0) else ""),
            leaf
        ]
        dw = [
            xa_dw_abbrev(),
            al_at(dw0, 0),
            al_at(dw0, 2),
            al_at(dw0, 4),
            al_at(dw0, 6),
            al_at(fr0, 0),
            al_at(dw0, 8),
            xa_dwo_m_enc_rel(al_at(dw0, 1)),
            xa_dwo_m_enc_rel(al_at(dw0, 3)),
            xa_dwo_m_enc_rel(al_at(dw0, 5)),
            xa_dwo_m_enc_rel(al_at(dw0, 7)),
            xa_dwo_m_enc_rel(frels),
            xa_dwo_m_enc_rel(al_at(dw0, 9)),
            al_at(dw0, 10)
        ]
        return xa_dwo_m_assemble(orig, dw, sym_list)

# Build the `-g` source description list from parsed `xa-compile-air-obj-cli` options, or nil when `-g` is off.
def xa_dwarf_obj_cli_dbg(opts):
    if (opts.get("debug-comp-dir") is None):
        return None
    else:
        return [
            opts.get("debug-comp-dir"),
            reverse(opts.get("debug-src")),
            reverse(opts.get("debug-rt")),
            reverse(opts.get("debug-map")),
            opts.get("debug-rt-root")
        ]

# True for an Apple Mach-O 64 target triple supported by `-g`.
def xa_dwo_apple_target_p(tgt):
    return (
        al_equal(tgt, "aarch64-apple-darwin") or
        (al_equal(tgt, "aarch64-apple-ios") or al_equal(tgt, "aarch64-apple-ios-sim"))
    )

# Options of `xa-compile-air-obj-cli` beyond its own table: the `-g` source description (`--debug-comp-dir <dir>`,
# repeated `--debug-src <path>`, `--debug-rt <path>` and `--debug-map OLD=NEW`, and `--debug-rt-root <dir>`), and the
# Apple qualification twin flags `--leaf-twin-elf` / `--leaf-twin-manifest` (`src/xa_be_leaf_meta.aln`); anything
# else is the unknown-option error.
def xa_dwarf_obj_cli_opt(a, rest, opts):
    if al_equal(a, "--leaf-twin-elf"):
        return xa_obj_cli_parse(rest, map_put(opts, "leaf-twin", sym("elf")))
    elif al_equal(a, "--leaf-twin-manifest"):
        return xa_obj_cli_parse(rest, map_put(opts, "leaf-twin", sym("manifest")))
    elif (rest is None):
        raise RuntimeError(("xa-compile-air-obj-cli: unknown option: " + str(a)))
    elif al_equal(a, "--debug-comp-dir"):
        return xa_obj_cli_parse(tail(rest), map_put(opts, "debug-comp-dir", head(rest)))
    elif al_equal(a, "--debug-src"):
        return xa_obj_cli_parse(tail(rest), map_put(opts, "debug-src", cons(head(rest), opts.get("debug-src"))))
    elif al_equal(a, "--debug-rt"):
        return xa_obj_cli_parse(tail(rest), map_put(opts, "debug-rt", cons(head(rest), opts.get("debug-rt"))))
    elif al_equal(a, "--debug-rt-root"):
        return xa_obj_cli_parse(tail(rest), map_put(opts, "debug-rt-root", head(rest)))
    elif al_equal(a, "--debug-map"):
        eqp = string_find(head(rest), "=", 0)
        if (eqp <= 0):
            raise RuntimeError(("xa-compile-air-obj-cli: --debug-map expects OLD=NEW, got: " + head(rest)))
        else:
            return xa_obj_cli_parse(
                tail(rest),
                map_put(opts, "debug-map", cons(
                    cons(al_sub(head(rest), 0, eqp), al_sub(head(rest), al_wrap((eqp + 1)), al_len(head(rest)))),
                    opts.get("debug-map")
                ))
            )
    else:
        raise RuntimeError(("xa-compile-air-obj-cli: unknown option: " + str(a)))

# Rewrite object file `path` in place with DWARF debug info using `xa-dwarf-obj-add` (auto-detecting ELF64 or
# Mach-O 64 by magic bytes). Returns 0.
# !caps: (!fs !try)
def xa_dwarf_obj_add_file(path, dbg):
    write_file(path, xa_dwarf_obj_add(read_file(path), dbg))
    return 0

# After `xa-compile-air-obj-cli` wrote `out-obj`: supported targets (`x86-64-linux`, `aarch64-linux`,
# `x86-64-linux-android`, `aarch64-linux-android`, and Apple Silicon Mach-O 64) already receive full DWARF in
# `xa-obj-finish-*`; unsupported targets fail closed here.
# !caps: (!fs !try)
def xa_dwarf_obj_cli_post(opts, out_obj):
    tgt = opts.get("target")
    if (opts.get("debug-comp-dir") is None):
        return 0
    elif (al_truthy(xa_dwo_apple_target_p(tgt)) or
        al_equal(tgt, "x86-64-linux") or
        al_equal(tgt, "aarch64-linux") or
        al_equal(tgt, "x86-64-linux-android") or
        al_equal(tgt, "aarch64-linux-android")):
        return 0
    else:
        raise RuntimeError(("-g: debug info is not supported for --target " + str(tgt) + " yet"))

