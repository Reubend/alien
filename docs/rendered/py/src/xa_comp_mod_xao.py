# [Alien pure view (python) | 173 fns, 0 structs | 19 effectful]
# effects: sys-exec=1
from __future__ import annotations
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

# Encode a 5-byte relative `jmp`/`call` in an XAO `.text` stream, emitting a 32-bit relocation when `lbl` is external.
def xa_xao_text_rel5(opc, lbl, pos, rem, tbl, chs, defs, rels):
    if (not al_truthy(xa_sb_has_p(lbl, tbl))):
        return xa_xao_text_loop(rem, (pos + 5), tbl, cons(xa_pk1_u32(opc, 0), chs), defs, cons(cons((pos + 1), lbl), rels))
    else:
        return xa_xao_text_loop(rem, (pos + 5), tbl, xa_enc_rel5_raw(opc, lbl, pos, tbl, chs), defs, rels)

# Encode a 6-byte conditional `jcc` in an XAO `.text` stream, deferring unresolved external labels to relocations.
def xa_xao_text_jcc(cc, lbl, pos, rem, tbl, chs, defs, rels):
    if (not al_truthy(xa_sb_has_p(lbl, tbl))):
        return xa_xao_text_jcc_ext(cc, lbl, pos, rem, tbl, chs, defs, rels)
    else:
        return xa_xao_text_loop(rem, (pos + 6), tbl, xa_enc_jcc_raw(cc, lbl, pos, tbl, chs), defs, rels)

# Emit a placeholder 6-byte `jcc rel32` instruction with an external `TEXT_REL32` relocation entry.
def xa_xao_text_jcc_ext(cc, lbl, pos, rem, tbl, chs, defs, rels):
    ccnum = xa_cc_code(cc)
    opc2 = (128 + ccnum)
    pk = xa_pk2_u32(15, opc2, 0)
    return xa_xao_text_loop(rem, (pos + 6), tbl, cons(pk, chs), defs, cons(cons((pos + 2), lbl), rels))

# Encode a 7-byte RIP-relative `lea`/`mov` in an XAO `.text` stream, emitting a relocation when `lbl` is external.
def xa_xao_text_ripop(opc, r, lbl, pos, rem, tbl, chs, defs, rels):
    if (not al_truthy(xa_sb_has_p(lbl, tbl))):
        return xa_xao_text_ripop_ext(opc, r, lbl, pos, rem, tbl, chs, defs, rels)
    else:
        return xa_xao_text_loop(rem, (pos + 7), tbl, xa_enc_ripop_raw(opc, r, lbl, pos, tbl, chs), defs, rels)

# Emit a placeholder 7-byte RIP-relative instruction with an external `TEXT_REL32` relocation entry.
def xa_xao_text_ripop_ext(opc, r, lbl, pos, rem, tbl, chs, defs, rels):
    rex = xa_rex(1, xa_reg_hi(r), 0, 0)
    mrm = xa_modrm(0, xa_reg_lo(r), 5)
    pk = xa_pk3_u32(rex, opc, mrm, 0)
    return xa_xao_text_loop(rem, (pos + 7), tbl, cons(pk, chs), defs, cons(cons((pos + 3), lbl), rels))

# Encode an 8/9-byte RIP-relative `movdqu` (op 180) in XAO `.text`, emitting a relocation when `lbl` is external.
def xa_xao_text_movdqu_xrip(xmm, lbl, pos, rem, tbl, chs, defs, rels):
    sz = (9 if al_num_eq(xa_reg_hi(xa_chk_reg16(xmm, "movdqu-xrip")), 1) else 8)
    if (not al_truthy(xa_sb_has_p(lbl, tbl))):
        return xa_xao_text_loop(rem, (pos + sz), tbl, xa_enc_movdqu_xrip_ext(xmm, chs), defs, cons(cons((pos + (sz - 4)), lbl), rels))
    else:
        return xa_xao_text_loop(rem, (pos + sz), tbl, xa_enc_movdqu_xrip_raw(xmm, lbl, pos, tbl, chs), defs, rels)

# Assemble relaxed code IR into an XAO `.text` chunk list, recording local symbol definitions and external 32-bit relocations.
def xa_xao_text_loop(insts, pos, tbl, chs, defs, rels):
    if (insts is None):
        return [pos, reverse(chs), reverse(defs), reverse(rels)]
    else:
        ins = head(insts)
        rem = tail(insts)
        op = head(ins)
        if al_equal(op, 0):
            return xa_xao_text_lbl(nth(1, ins), pos, rem, tbl, chs, defs, rels)
        elif al_equal(op, 7):
            return xa_xao_text_rel5(233, nth(1, ins), pos, rem, tbl, chs, defs, rels)
        elif al_equal(op, 9):
            return xa_xao_text_rel5(232, nth(1, ins), pos, rem, tbl, chs, defs, rels)
        elif al_equal(op, 5):
            return xa_xao_text_jcc(nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
        elif al_equal(op, 15):
            return xa_xao_text_ripop(141, nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
        elif al_equal(op, 16):
            return xa_xao_text_ripop(139, nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
        elif al_equal(op, 17):
            return xa_xao_text_ripop(137, nth(2, ins), nth(1, ins), pos, rem, tbl, chs, defs, rels)
        elif al_equal(op, 180):
            return xa_xao_text_movdqu_xrip(nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
        else:
            sz = xa_inst_size(ins, pos)
            nchs = xa_enc_inst_raw(ins, pos, tbl, chs)
            return xa_xao_text_loop(rem, (pos + sz), tbl, nchs, defs, rels)

# Record a string-named label's `.text` byte offset into the XAO symbol-definition list.
def xa_xao_text_lbl(lbl, pos, rem, tbl, chs, defs, rels):
    if stringp(lbl):
        return xa_xao_text_loop(rem, pos, tbl, chs, cons(cons(lbl, pos), defs), rels)
    else:
        return xa_xao_text_loop(rem, pos, tbl, chs, defs, rels)

# Relax code IR at offset 0 and encode it into XAO `.text` chunks, definitions, and relocations.
def xa_xao_enc_text_chs(codeinsts):
    rel = xa_relax_code_chunk(codeinsts, 0, 0, None)
    tbl = nth(1, rel)
    rcode = nth(2, rel)
    return xa_xao_text_loop(rcode, 0, tbl, None, None, None)

# Encode XAO `.text` IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
def xa_xao_enc_text(codeinsts):
    r = xa_xao_enc_text_chs(codeinsts)
    return [nth(0, r), xa_chunks_to_hex_loop(nth(1, r), None), nth(2, r), nth(3, r)]

# Encode XAO `.text` IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
def xa_xao_enc_text_bin(codeinsts):
    r = xa_xao_enc_text_chs(codeinsts)
    return [nth(0, r), xa_chunks_to_bytes(nth(1, r)), nth(2, r), nth(3, r)]

# Assemble normalized data IR into XAO section chunks, recording label definitions and 64-bit pointer relocations.
def xa_xao_data_loop(insts, pos, chs, defs, rels):
    if (insts is None):
        return [pos, reverse(chs), reverse(defs), reverse(rels)]
    else:
        ins = head(insts)
        rem = tail(insts)
        op = head(ins)
        if al_equal(op, 0):
            return xa_xao_data_lbl(nth(1, ins), pos, rem, chs, defs, rels)
        elif al_equal(op, 47):
            return xa_xao_data_loop(rem, (pos + 8), cons(-8, chs), defs, cons(cons(pos, nth(1, ins)), rels))
        else:
            sz = xa_inst_size(ins, pos)
            nchs = xa_enc_inst_raw(ins, pos, None, chs)
            return xa_xao_data_loop(rem, (pos + sz), nchs, defs, rels)

# Record a string-named label's data-section byte offset into the XAO symbol-definition list.
def xa_xao_data_lbl(lbl, pos, rem, chs, defs, rels):
    if stringp(lbl):
        return xa_xao_data_loop(rem, pos, chs, cons(cons(lbl, pos), defs), rels)
    else:
        return xa_xao_data_loop(rem, pos, chs, defs, rels)

# Normalize data IR and encode it into XAO data chunks, definitions, and 64-bit relocations.
def xa_xao_enc_data_chs(datainsts):
    dnorm = xa_norm_insts(datainsts)
    return xa_xao_data_loop(dnorm, 0, None, None, None)

# Encode XAO data IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
def xa_xao_enc_data(datainsts):
    r = xa_xao_enc_data_chs(datainsts)
    return [nth(0, r), xa_chunks_to_hex_loop(nth(1, r), None), nth(2, r), nth(3, r)]

# Encode XAO data IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
def xa_xao_enc_data_bin(datainsts):
    r = xa_xao_enc_data_chs(datainsts)
    return [nth(0, r), xa_chunks_to_bytes(nth(1, r)), nth(2, r), nth(3, r)]

# XAO1 names are whitespace-delimited tokens: escape backslash, space, tab, LF, CR as \\ \s \t \n \r and the empty name as \e
# (tools/xa_xao_linker.aln xal-unesc-slice reverses it). Names without those characters are emitted unchanged.
def xa_xao_esc_rep(c):
    if al_equal(c, 92):
        return "\\\\"
    elif al_equal(c, 32):
        return "\\s"
    elif al_equal(c, 9):
        return "\\t"
    elif al_equal(c, 10):
        return "\\n"
    elif al_equal(c, 13):
        return "\\r"
    else:
        return None

# Iteratively escape whitespace/backslash characters in an XAO1 symbol token.
def xa_xao_esc_loop(s, i, n, start, acc):
    if (i >= n):
        return xa_join_rev(cons(al_sub(s, start, n), acc))
    else:
        r = xa_xao_esc_rep(al_at(s, i))
        if (r is None):
            return xa_xao_esc_loop(s, (i + 1), n, start, acc)
        else:
            return xa_xao_esc_loop(s, (i + 1), n, (i + 1), cons(r, cons(al_sub(s, start, i), acc)))

# Escape a symbol name for whitespace-delimited `XAO1` records (encoding empty strings as `\e`).
def xa_xao_esc(s):
    if al_equal(al_len(s), 0):
        return "\\e"
    else:
        return xa_xao_esc_loop(s, 0, al_len(s), 0, None)

# Format `(sym . offset)` section definitions as `TEXT_DEF`/`GDATA_DEF`/`MDATA_DEF`/`CDATA_DEF` XAO1 lines.
def xa_xao_fmt_defs(tag, defs, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        ln = xa_cat5(tag, " ", xa_xao_esc(head(d)), " ", (str(tail(d)) + "\n"))
        return xa_xao_fmt_defs(tag, tail(defs), cons(ln, acc))

# Format `(offset . sym)` relocations as `TEXT_REL32` or `CDATA_REL64` XAO1 lines.
def xa_xao_fmt_rels(tag, rels, acc):
    if (rels is None):
        return acc
    else:
        r = head(rels)
        ln = xa_cat5(tag, " ", str(head(r)), " ", (xa_xao_esc(tail(r)) + "\n"))
        return xa_xao_fmt_rels(tag, tail(rels), cons(ln, acc))

# Format module exports as `EXPORT <name> <clbl> <elbl> <arity>` XAO1 lines.
def xa_xao_fmt_exports(names, mod, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        arity = nth(1, frec)
        clbl = xa_clo_lbl_of(fid, fname, mod)
        elbl = xa_obj_sym("xen_", fid, mod)
        p1 = xa_cat4("EXPORT ", xa_xao_esc(fname), " ", xa_xao_esc(clbl))
        p2 = xa_cat5(" ", xa_xao_esc(elbl), " ", str(arity), "\n")
        return xa_xao_fmt_exports(tail(names), mod, cons((p1 + p2), acc))

# Extract the byte offset of the synthetic `xbt_end` boundary label from `tdefs` and strip it from exported defs.
def xa_xao_extract_user_text_end(defs, lbl, acc):
    if (defs is None):
        return cons(None, reverse(acc))
    else:
        d = head(defs)
        if al_equal(head(d), lbl):
            return cons(tail(d), xa_rev_prepend(acc, tail(defs)))
        else:
            return xa_xao_extract_user_text_end(tail(defs), lbl, cons(d, acc))

# Format `BTBL <clbl> <elbl>` XAO1 lines for every module function (public and private `def-`).
def xa_xao_fmt_btbl_funs(names, mod, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        clbl = xa_clo_lbl_of(fid, fname, mod)
        elbl = xa_obj_sym("xen_", fid, mod)
        ln = xa_cat5("BTBL ", xa_xao_esc(clbl), " ", xa_xao_esc(elbl), "\n")
        return xa_xao_fmt_btbl_funs(tail(names), mod, cons(ln, acc))

# Format `BTBL <clbl> <elbl>` XAO1 lines for lifted-lambda closure labels owned by module functions.
def xa_xao_fmt_btbl_lams(items, mod, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        if (pairp(it) and al_equal(head(it), 0) and pairp(tail(it)) and stringp(nth(1, it))):
            clbl = nth(1, it)
            fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod))
            if (fid is None):
                return xa_xao_fmt_btbl_lams(tail(items), mod, acc)
            else:
                elbl = xa_obj_sym("xen_", fid, mod)
                ln = xa_cat5("BTBL ", xa_xao_esc(clbl), " ", xa_xao_esc(elbl), "\n")
                return xa_xao_fmt_btbl_lams(tail(items), mod, cons(ln, acc))
        else:
            return xa_xao_fmt_btbl_lams(tail(items), mod, acc)

# Conditionally format a `USER_TEXT_END <off>` XAO1 directive when a non-user tail boundary is recorded.
def xa_xao_fmt_user_text_end(ute, acc):
    if (ute is None):
        return acc
    else:
        return cons(xa_cat3("USER_TEXT_END ", str(ute), "\n"), acc)

# Pack a function's per-parameter uniqueness flags into a 60-bit fixnum bitmask for cross-module XAO metadata. Only
# `!` slots (base strings) count: a `(bor . base)` borrow slot is published by `xa-bor-mask` instead.
def xa_xao_pu_mask(pu, idx, acc):
    if (pu is None):
        return acc
    else:
        nacc = ((acc | al_wrap((1 << (idx & 63)))) if ((idx < 60) and stringp(head(pu))) else acc)
        return xa_xao_pu_mask(tail(pu), (idx + 1), nacc)

# Emit `UNIQ_EXPORT` XAO1 lines advertising exported functions that require unique (`!`) parameters.
def xa_xao_fmt_uniq_exports(names, utbl, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        uhit = (
            None
            if (utbl is None)
            else (
                lambda h1:
                    (xa_sb_get(string_downcase(fname), utbl) if (h1 is None) else h1)
            )(xa_sb_get(fname, utbl))
        )
        if ((uhit is None) or (tail(uhit) is None)):
            return xa_xao_fmt_uniq_exports(tail(names), utbl, acc)
        else:
            umask = xa_xao_pu_mask(head(tail(uhit)), 0, 0)
            if (umask > 0):
                ln = xa_cat5("UNIQ_EXPORT ", xa_xao_esc(string_downcase(fname)), " ", str(umask), "\n")
                return xa_xao_fmt_uniq_exports(tail(names), utbl, cons(ln, acc))
            else:
                return xa_xao_fmt_uniq_exports(tail(names), utbl, acc)

# Insertion-sort helper placing a `(key . val)` pair in lexicographical key order.
def xa_xao_ins_pair_loop[V](p: tuple[str, V], xs: XaCompStrAlist[V], revpfx: XaCompStrAlist[V]) -> XaCompStrAlist[V]:
    if ((xs is None) or (xa_str_cmp(p[0], head(head(xs))) <= 0)):
        return xa_rev_prepend(revpfx, cons(p, xs))
    else:
        return xa_xao_ins_pair_loop(p, tail(xs), cons(head(xs), revpfx))

# Sort `(key . val)` pairs deterministically by key name so XAO metadata output is reproducible.
def xa_xao_sort_pairs[V](xs: XaCompStrAlist[V], acc: XaCompStrAlist[V]) -> XaCompStrAlist[V]:
    if (xs is None):
        return acc
    else:
        return xa_xao_sort_pairs(tail(xs), xa_xao_ins_pair_loop(head(xs), acc, None))

# Collect `?xu <name>` cross-module checked uniqueness masks stored in the module's globals map.
def xa_xao_collect_checked_uniq(ks, globs, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if ((al_len(k) >= 6) and al_equal(al_sub(k, 0, 5), " ?xu ")):
            vhit = xa_sb_get(k, globs)
            umask = (0 if (vhit is None) else tail(vhit))
            if (numberp(umask) and (umask > 0)):
                return xa_xao_collect_checked_uniq(tail(ks), globs, cons(cons(al_sub(k, 5, al_len(k)), umask), acc))
            else:
                return xa_xao_collect_checked_uniq(tail(ks), globs, acc)
        else:
            return xa_xao_collect_checked_uniq(tail(ks), globs, acc)

# Format sorted `(name . umask)` entries as `UNIQ_CHECKED` XAO1 lines.
def xa_xao_emit_uniq_checked(pairs, acc):
    if (pairs is None):
        return acc
    else:
        p = head(pairs)
        ln = xa_cat5("UNIQ_CHECKED ", xa_xao_esc(head(p)), " ", str(tail(p)), "\n")
        return xa_xao_emit_uniq_checked(tail(pairs), cons(ln, acc))

# Emit all `UNIQ_CHECKED` XAO1 lines recording caller-verified unique-parameter masks for externs.
def xa_xao_fmt_uniq_checked(mod, acc):
    globs = xa_cmod_xcmglobs(mod)
    if (globs is None):
        return acc
    else:
        pairs = xa_xao_collect_checked_uniq(map_keys(globs), globs, None)
        if (pairs is None):
            return acc
        else:
            return xa_xao_emit_uniq_checked(xa_xao_sort_pairs(pairs, None), acc)

# Emit `CAP_EXPORT` XAO1 lines recording each exported function's required capability bitmask.
def xa_xao_fmt_cap_exports(names, mod, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        low = string_downcase(fname)
        globs = xa_cmod_xcmglobs(mod)
        xhit = (None if (globs is None) else xa_sb_get((" ?xf " + low), globs))
        xmask = (0 if (xhit is None) else tail(xhit))
        fchit = xa_sb_get(fname, xa_cmod_fncaps(mod))
        dcaps = (None if ((fchit is None) or (tail(fchit) is None)) else head(tail(fchit)))
        cmask = (xmask | xa_caps_to_mask(dcaps))
        if (cmask > 0):
            ln = xa_cat5("CAP_EXPORT ", xa_xao_esc(low), " ", str(cmask), "\n")
            return xa_xao_fmt_cap_exports(tail(names), mod, cons(ln, acc))
        else:
            return xa_xao_fmt_cap_exports(tail(names), mod, acc)

# Collect `?xc <name>` and `?xcok <name>` (setting bit 65536 for compiler-verified effect-poly/typed closure args) into a map.
def xa_xao_collect_checked_caps_map(ks, globs, mp):
    if (ks is None):
        return mp
    else:
        k = head(ks)
        if ((al_len(k) >= 6) and al_equal(al_sub(k, 0, 5), " ?xc ")):
            vhit = xa_sb_get(k, globs)
            cmask = (0 if (vhit is None) else tail(vhit))
            if (numberp(cmask) and (cmask > 0)):
                nm = al_sub(k, 5, al_len(k))
                prev = mp.get(nm)
                nv = (cmask if (prev is None) else (prev | cmask))
                return xa_xao_collect_checked_caps_map(tail(ks), globs, map_put(mp, nm, nv))
            else:
                return xa_xao_collect_checked_caps_map(tail(ks), globs, mp)
        elif ((al_len(k) >= 8) and al_equal(al_sub(k, 0, 7), " ?xcok ")):
            vhit = xa_sb_get(k, globs)
            cmask = (0 if (vhit is None) else tail(vhit))
            if (numberp(cmask) and (cmask > 0)):
                nm = al_sub(k, 7, al_len(k))
                prev = mp.get(nm)
                nv = (65536 | (cmask if (prev is None) else (prev | cmask)))
                return xa_xao_collect_checked_caps_map(tail(ks), globs, map_put(mp, nm, nv))
            else:
                return xa_xao_collect_checked_caps_map(tail(ks), globs, mp)
        else:
            return xa_xao_collect_checked_caps_map(tail(ks), globs, mp)

# Convert a checked-cap map back into `(name . mask)` pairs for `XAO1` serialization.
def xa_xao_map_to_pairs(ks, mp, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xa_xao_map_to_pairs(tail(ks), mp, cons(cons(k, mp.get(k)), acc))

# Collect `?xc <name>` and `?xcok <name>` cross-module capability masks into `(name . mask)` pairs.
def xa_xao_collect_checked_caps(ks, globs, acc):
    mp = xa_xao_collect_checked_caps_map(ks, globs, {})
    return xa_xao_map_to_pairs(map_keys(mp), mp, acc)

# Format sorted `(name . cmask)` entries as `CAP_CHECKED` XAO1 lines.
def xa_xao_emit_cap_checked(pairs, acc):
    if (pairs is None):
        return acc
    else:
        p = head(pairs)
        ln = xa_cat5("CAP_CHECKED ", xa_xao_esc(head(p)), " ", str(tail(p)), "\n")
        return xa_xao_emit_cap_checked(tail(pairs), cons(ln, acc))

# Emit all `CAP_CHECKED` XAO1 lines recording capability requirements assumed for external callees.
def xa_xao_fmt_cap_checked(mod, acc):
    globs = xa_cmod_xcmglobs(mod)
    if (globs is None):
        return acc
    else:
        pairs = xa_xao_collect_checked_caps(map_keys(globs), globs, None)
        if (pairs is None):
            return acc
        else:
            return xa_xao_emit_cap_checked(xa_xao_sort_pairs(pairs, None), acc)

# Conditionally emit a boolean XAO1 header flag line (`EFF_ESCAPE` / `PURE_IND_CALL`) when marked in globals.
def xa_xao_fmt_glob_flag(mod, key, line, acc):
    globs = xa_cmod_xcmglobs(mod)
    hit = (None if (globs is None) else xa_sb_get(key, globs))
    if ((not (hit is None)) and al_equal(tail(hit), 1)):
        return cons(line, acc)
    else:
        return acc

# Serialize x86-64 compiled text, data, relocations, exports, backtrace table, uniqueness, and capability metadata into `XAO1`.
def xa_xao_format(objid, initsym, tres, gres, mres, cres, expnames, mod, user_text_end):
    a0 = cons(xa_cat3("XAO1 ", objid, "\n"), None)
    a1 = cons(xa_cat3("INIT ", initsym, "\n"), a0)
    a2 = cons(xa_cat3("TEXT_LEN ", str(head(tres)), "\n"), a1)
    a3 = cons(xa_cat3("TEXT_HEX ", nth(1, tres), "\n"), a2)
    a4 = xa_xao_fmt_defs("TEXT_DEF", nth(2, tres), a3)
    a5 = xa_xao_fmt_rels("TEXT_REL32", nth(3, tres), a4)
    a6 = cons(xa_cat3("GDATA_LEN ", str(head(gres)), "\n"), a5)
    a7 = cons(xa_cat3("GDATA_HEX ", nth(1, gres), "\n"), a6)
    a8 = xa_xao_fmt_defs("GDATA_DEF", nth(2, gres), a7)
    a8b = cons(xa_cat3("MDATA_LEN ", str(head(mres)), "\n"), a8)
    a8c = cons(xa_cat3("MDATA_HEX ", nth(1, mres), "\n"), a8b)
    a8d = xa_xao_fmt_defs("MDATA_DEF", nth(2, mres), a8c)
    a9 = cons(xa_cat3("CDATA_LEN ", str(head(cres)), "\n"), a8d)
    a10 = cons(xa_cat3("CDATA_HEX ", nth(1, cres), "\n"), a9)
    a11 = xa_xao_fmt_defs("CDATA_DEF", nth(2, cres), a10)
    a12 = xa_xao_fmt_rels("CDATA_REL64", nth(3, cres), a11)
    a13 = xa_xao_fmt_exports(expnames, mod, a12)
    a13b = xa_xao_fmt_btbl_funs(xa_cmod_xcmfunord(mod), mod, a13)
    a13c = xa_xao_fmt_btbl_lams(xa_cmod_xcmdata(mod), mod, a13b)
    a13d = xa_xao_fmt_user_text_end(user_text_end, a13c)
    pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), None)
    __th_1 = a13d
    __th_2 = xa_xao_fmt_uniq_exports(pubs, xa_cmod_utbl(mod), __th_1)
    __th_3 = xa_xao_fmt_uniq_checked(mod, __th_2)
    __th_4 = xa_bor_fmt_xao(pubs, mod, __th_3)
    __th_5 = xa_trmp_fmt_cap_gid(pubs, mod, objid, __th_4)
    __th_6 = xa_xao_fmt_cap_checked(mod, __th_5)
    __th_7 = xa_xao_fmt_glob_flag(mod, " ?xe ", "EFF_ESCAPE 1\n", __th_6)
    __th_8 = xa_xao_fmt_glob_flag(mod, " ?xi ", "PURE_IND_CALL 1\n", __th_7)
    __th_9 = cons("END\n", __th_8)
    return xa_join_rev(__th_9)

# Embedded-stdlib functions that compiler-generated code calls although the unit's source need not name them, so
# `alien-link`'s reference scan cannot list them as externs, as `(name . arity)` for a unit whose function table is
# `funs`: the variadic `apply` proper-list guard, and, when the unit defines the refined-container `pvec` loop, the
# private `pvec` readers that loop calls (`xa-ref-ctr-helper`).
def xa_xao_gen_std_refs(funs):
    plp = [cons("xa-std-proper-list-p", 1)]
    if (xa_sb_get("__xa_ref_all_pvec_l", funs) is None):
        return plp
    else:
        return cons(cons("xa-pvec-len", 1), cons(cons("xa-pvec-ref", 2), plp))

# Seeds each generated stdlib callee of `refs` (`xa-xao-gen-std-refs`) that the module neither defines nor already
# imports as an extern.
def xa_xao_seed_gen_refs(refs, mod):
    if (refs is None):
        return mod
    elif (not (xa_sb_get(head(head(refs)), xa_cmod_xcmfuns(mod)) is None)):
        return xa_xao_seed_gen_refs(tail(refs), mod)
    else:
        return xa_xao_seed_gen_refs(tail(refs), xa_xao_seed_externs([head(refs)], mod))

# `extalist` with each generated stdlib callee of `refs` that `local-set` does not define added in front.
def xa_xao_gen_ref_externs(refs, local_set, extalist):
    if (refs is None):
        return extalist
    elif (not (xa_sb_get(head(head(refs)), local_set) is None)):
        return xa_xao_gen_ref_externs(tail(refs), local_set, extalist)
    else:
        return xa_xao_gen_ref_externs(tail(refs), local_set, cons(head(refs), extalist))

# Pre-populate the module's function and metadata tables with external sibling-module symbols, arities, uniqueness, and cap masks.
# An extern value is `ar`, `(ar . umask)`, `(ar umask . cmask)` or (Wave-T18) `(ar umask cmask . bmask)`, whose borrow
# mask is recorded under ` ?xb <name>` (cmask may then be 0).
def xa_xao_seed_externs(extlist, mod):
    if (extlist is None):
        return mod
    else:
        ent = head(extlist)
        sym_2 = head(ent)
        raw = tail(ent)
        ar = (head(raw) if pairp(raw) else raw)
        rest = (tail(raw) if pairp(raw) else 0)
        umask = (head(rest) if pairp(rest) else rest)
        crest = (tail(rest) if pairp(rest) else 0)
        cmask0 = (head(crest) if pairp(crest) else crest)
        cmask = (cmask0 if numberp(cmask0) else 0)
        bmask0 = (tail(crest) if pairp(crest) else 0)
        bmask = (bmask0 if numberp(bmask0) else 0)
        nm = xa_xao_ext_name(sym_2)
        if al_equal(ar, -2):
            raise RuntimeError(("Pure error: extern mutable globals are not supported: " + nm))
        else:
            rec = [0, ar, None, None]
            nfuns = xa_sb_put(nm, rec, xa_cmod_xcmfuns(mod))
            nglobs0 = (
                xa_sb_put((" ?xu " + nm), umask, xa_cmod_xcmglobs(mod))
                if ((ar > 0) and numberp(umask) and (umask > 0))
                else xa_cmod_xcmglobs(mod)
            )
            nglobs1 = xa_sb_put((" ?xc " + nm), cmask, nglobs0)
            nglobs = (xa_sb_put((" ?xb " + nm), bmask, nglobs1) if ((ar > 0) and (bmask > 0)) else nglobs1)
            mod2 = xa_cmod_upd(mod, _funs, nfuns, _globs, nglobs)
            return xa_xao_seed_externs(tail(extlist), mod2)

# Normalize an external symbol or string name to lowercase for XAO extern table lookup.
def xa_xao_ext_name(sym_2):
    if symbolp(sym_2):
        return string_downcase(str(sym_2))
    else:
        return string_downcase(sym_2)

# Emit `n` zero bytes using 8-byte, 4-byte, and 1-byte chunks for binary `XAO7` payloads.
def xa_zero_bytes_loop(n, acc):
    if (n <= 0):
        return acc
    elif (n >= 8):
        return xa_zero_bytes_loop(al_wrap((n - 8)), cons(bytes_u64(0), acc))
    elif (n >= 4):
        return xa_zero_bytes_loop(al_wrap((n - 4)), cons(bytes_u32(0), acc))
    else:
        return xa_zero_bytes_loop(al_wrap((n - 1)), cons(bytes_byte(0), acc))

# Unpack a little-endian packed machine-code integer word (`cnt` bytes) into raw byte chunks.
def xa_pk_bytes_loop(val, cnt, acc):
    if (cnt <= 0):
        return acc
    elif (cnt >= 4):
        return xa_pk_bytes_loop((val >> 32), al_wrap((cnt - 4)), cons(bytes_u32((val & 4294967295)), acc))
    else:
        return xa_pk_bytes_loop((val >> 8), al_wrap((cnt - 1)), cons(bytes_byte((val & 255)), acc))

# Unpack an XAO/template `#(pvec rvec)` chunk into raw byte chunks in reverse order.
# local
def xa_pvec_chunk_bytes_loop(pvec, plen, rvec, rlen, pi, ri, acc):
    if (pi >= plen):
        return acc
    else:
        has_rel = (al_bool((ri < rlen)) and al_bool(al_num_eq(pi, al_vec_ref(rvec, ri))))
        v = (al_vec_ref(rvec, al_wrap((ri + 1))) if al_truthy(has_rel) else al_vec_ref(pvec, pi))
        nri = (al_wrap((ri + 2)) if al_truthy(has_rel) else ri)
        acc1 = (xa_zero_bytes_loop((0 - v), acc) if (v < 0) else xa_pk_bytes_loop(v, (v >> 56), acc))
        return xa_pvec_chunk_bytes_loop(pvec, plen, rvec, rlen, al_wrap((pi + 1)), nri, acc1)

# Convert mixed string, XAO patch vector, negative zero-run, and packed-word assembler chunks into a flat raw byte string.
def xa_chunks_to_bytes_loop(xs, acc):
    if (xs is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        ch = head(xs)
        if stringp(ch):
            return xa_chunks_to_bytes_loop(tail(xs), cons(ch, acc))
        elif vecp(ch):
            pvec = al_at(ch, 0)
            rvec = al_at(ch, 1)
            return xa_chunks_to_bytes_loop(tail(xs), xa_pvec_chunk_bytes_loop(pvec, al_len(pvec), rvec, al_len(rvec), 0, 0, acc))
        elif (ch < 0):
            return xa_chunks_to_bytes_loop(tail(xs), xa_zero_bytes_loop((0 - ch), acc))
        else:
            cnt = (ch >> 56)
            if al_num_eq(cnt, 4):
                return xa_chunks_to_bytes_loop(tail(xs), cons(bytes_u32((ch & 4294967295)), acc))
            else:
                return xa_chunks_to_bytes_loop(tail(xs), xa_pk_bytes_loop(ch, cnt, acc))

# Entry point materializing an assembler chunk list into a contiguous raw binary string.
def xa_chunks_to_bytes(xs):
    return xa_chunks_to_bytes_loop(xs, None)

# Lexicographically compare two strings byte-by-byte up to `lim`.
def xa_xao6_str_cmp_loop(a, b, i, lim):
    if (i >= lim):
        return 0
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if al_num_eq(ca, cb):
            return xa_xao6_str_cmp_loop(a, b, al_wrap((i + 1)), lim)
        elif (ca < cb):
            return -1
        else:
            return 1

# Strict lexicographical `<` predicate on strings for deterministic `XAO7` table sorting.
def xa_xao6_str_lt_(a, b):
    la = al_len(a)
    lb = al_len(b)
    lim = (la if (la < lb) else lb)
    c = xa_xao6_str_cmp_loop(a, b, 0, lim)
    if al_num_eq(c, 0):
        return al_bool((la < lb))
    else:
        return al_bool((c < 0))

# Merge two sorted lists of strings in ascending lexicographical order.
def xa_xao6_merge_str(a: XaCompStrList, b: XaCompStrList, acc: XaCompStrList) -> XaCompStrList:
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif al_truthy(xa_xao6_str_lt_(head(b), head(a))):
        return xa_xao6_merge_str(a, tail(b), cons(head(b), acc))
    else:
        return xa_xao6_merge_str(tail(a), b, cons(head(a), acc))

# Perform one bottom-up natural merge-sort pass over sorted string runs.
def xa_xao6_merge_str_pass(runs: list[XaCompStrList], acc: list[XaCompStrList]) -> list[XaCompStrList]:
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_xao6_merge_str_pass(tail(tail(runs)), cons(xa_xao6_merge_str(head(runs), head(tail(runs)), None), acc))

# Partition a string list into ascending runs for bottom-up natural merge sort.
def xa_xao6_runs_str(xs: XaCompStrList, cur_rev: XaCompStrList, runs: list[XaCompStrList]) -> list[XaCompStrList]:
    if (xs is None):
        return reverse((runs if (cur_rev is None) else cons(reverse(cur_rev), runs)))
    else:
        x = head(xs)
        if ((cur_rev is None) or (not al_truthy(xa_xao6_str_lt_(x, head(cur_rev))))):
            return xa_xao6_runs_str(tail(xs), cons(x, cur_rev), runs)
        else:
            return xa_xao6_runs_str(tail(xs), [x], cons(reverse(cur_rev), runs))

# Repeatedly merge string runs until a single sorted list remains.
def xa_xao6_msort_str_runs(runs: list[XaCompStrList]) -> XaCompStrList:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_xao6_msort_str_runs(xa_xao6_merge_str_pass(runs, None))

# Deterministically sort a list of strings via natural merge sort for `XAO7` binary maps.
def xa_xao6_sort_str_list(xs: XaCompStrList) -> XaCompStrList:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xa_xao6_msort_str_runs(xa_xao6_runs_str(xs, None, None))

# Merge two lists of `(fixnum-key . val)` pairs sorted ascending by `car`.
def xa_xao6_merge_fx[V](a: XaCompFxAlist[V], b: XaCompFxAlist[V], acc: XaCompFxAlist[V]) -> XaCompFxAlist[V]:
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif (head(head(b)) < head(head(a))):
        return xa_xao6_merge_fx(a, tail(b), cons(head(b), acc))
    else:
        return xa_xao6_merge_fx(tail(a), b, cons(head(a), acc))

# Perform one pairwise merge pass over sorted fixnum-keyed runs.
def xa_xao6_merge_fx_pass[V](runs: list[XaCompFxAlist[V]], acc: list[XaCompFxAlist[V]]) -> list[Any]:
    if (runs is None):
        result = reverse(acc)
    elif (tail(runs) is None):
        result = reverse(cons(head(runs), acc))
    else:
        result = xa_xao6_merge_fx_pass(tail(tail(runs)), cons(xa_xao6_merge_fx(head(runs), head(tail(runs)), None), acc))
    assert al_truthy(xa_comp_fx_alist(v)), "ensures"
    return result

# Split a fixnum-keyed pair list into ascending runs for natural merge sort.
def xa_xao6_runs_fx[V](xs: XaCompFxAlist[V], cur_rev: XaCompFxAlist[V], runs: list[XaCompFxAlist[V]]) -> list[Any]:
    if (xs is None):
        result = reverse((runs if (cur_rev is None) else cons(reverse(cur_rev), runs)))
    else:
        x = head(xs)
        if ((cur_rev is None) or (head(x) >= head(head(cur_rev)))):
            result = xa_xao6_runs_fx(tail(xs), cons(x, cur_rev), runs)
        else:
            result = xa_xao6_runs_fx(tail(xs), [x], cons(reverse(cur_rev), runs))
    assert al_truthy(xa_comp_fx_alist(v)), "ensures"
    return result

# Iteratively merge fixnum-keyed runs until one sorted list remains.
def xa_xao6_msort_fx_runs[V](runs: list[XaCompFxAlist[V]]) -> XaCompFxAlist[V]:
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_xao6_msort_fx_runs(xa_xao6_merge_fx_pass(runs, None))

# Sort relocation pairs ascending by byte offset via natural merge sort.
def xa_xao6_sort_by_car_fx[V](xs: XaCompFxAlist[V]) -> XaCompFxAlist[V]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xa_xao6_msort_fx_runs(xa_xao6_runs_fx(xs, None, None))

# Detect whether a `.text` symbol table defines `_start` (identifying the runtime object).
def xa_xao6_has_start_def(defs):
    if (defs is None):
        return None
    elif al_equal(head(head(defs)), "_start"):
        return True
    else:
        return xa_xao6_has_start_def(tail(defs))

# Check whether an object ID has the `o*_` prefix used to distinguish module-private symbols in `XAO7`.
def xa_xao6_obj_has_local_pfx(obj_id):
    n = al_len(obj_id)
    return (
        al_bool((n >= 3)) and
        (
            al_bool((not al_equal(obj_id, "_runtime"))) and
            (
                al_bool(al_num_eq(al_at(obj_id, 0), 111)) and
                al_bool(al_num_eq(al_at(obj_id, al_wrap((n - 1))), 95))
            )
        )
    )

# Check whether a symbol is internal to the current object (prefixed by `obj-id` or a text `xbody:` label).
def xa_xao6_is_private_sym(sym_2, obj_id, has_pfx, is_text):
    return al_or(
        (string_eq_at(sym_2, 0, obj_id) if al_truthy(has_pfx) else None),
        lambda: (string_eq_at(sym_2, 0, "xbody:") if al_truthy(is_text) else None)
    )

# Split section definitions into binary public entries and an internal local-offset map (`bit31 | sec<<29 | off`) for `XAO7`.
def xa_xao6_split_defs_loop(defs, obj_id, has_pfx, sec, sec_len, loc_map, gacc):
    if (defs is None):
        return cons(("" if (gacc is None) else bytes_concat(reverse(gacc))), loc_map)
    else:
        d = head(defs)
        sym_2 = head(d)
        off = tail(d)
        if ((off < 0) or
            (off > sec_len) or
            (off >= 536870912) or
            ((al_num_eq(sec, 1) or al_num_eq(sec, 2)) and al_num_eq(sec_len, 0))):
            raise RuntimeError(("Object " + (obj_id + (": def " + (sym_2 + (" offset " + (str(off) + " out of range")))))))
        elif al_truthy(xa_xao6_is_private_sym(sym_2, obj_id, has_pfx, al_bool(al_num_eq(sec, 0)))):
            code = (2147483648 | (al_wrap((sec << 29)) | off))
            return xa_xao6_split_defs_loop(tail(defs), obj_id, has_pfx, sec, sec_len, map_put(loc_map, sym_2, code), gacc)
        else:
            return xa_xao6_split_defs_loop(tail(defs), obj_id, has_pfx, sec, sec_len, loc_map, cons(sym_2, cons(bytes_u32(al_len(sym_2)), cons(bytes_u32(off), gacc))))

# Split `.cdata` definitions into private locals, separate `xclo:` closure exports, and ordinary global data defs.
def xa_xao6_split_cdata_defs_loop(defs, obj_id, has_pfx, clen, loc_map, xclo_map, gacc, xacc):
    if (defs is None):
        return [
            ("" if (gacc is None) else bytes_concat(reverse(gacc))),
            ("" if (xacc is None) else bytes_concat(reverse(xacc))),
            loc_map,
            xclo_map
        ]
    else:
        d = head(defs)
        sym_2 = head(d)
        off = tail(d)
        if ((off < 0) or (off > clen) or (off >= 536870912) or al_num_eq(clen, 0)):
            raise RuntimeError(("Object " + (obj_id + (": CDATA_DEF " + (sym_2 + (" offset " + (str(off) + " out of range")))))))
        elif al_truthy(xa_xao6_is_private_sym(sym_2, obj_id, has_pfx, None)):
            code = (2147483648 | (1610612736 | off))
            return xa_xao6_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, map_put(loc_map, sym_2, code), xclo_map, gacc, xacc)
        elif ((al_len(sym_2) >= 5) and al_truthy(string_eq_at(sym_2, 0, "xclo:"))):
            return xa_xao6_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, loc_map, map_put(xclo_map, sym_2, off), gacc, cons(sym_2, cons(bytes_u32(al_len(sym_2)), cons(bytes_u32(off), xacc))))
        else:
            return xa_xao6_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, loc_map, xclo_map, cons(sym_2, cons(bytes_u32(al_len(sym_2)), cons(bytes_u32(off), gacc))), xacc)

# Map AArch64 relocation tag strings (`CALL26`/`JUMP26`/`ADR21`/`ABS64`) to their 2-bit `XAO7` kind codes (0..3).
def xa_xao6_a64_rel_kind(tag):
    if al_equal(tag, "TEXT_REL_A64_CALL26"):
        return 0
    elif al_equal(tag, "TEXT_REL_A64_JUMP26"):
        return 1
    elif al_equal(tag, "TEXT_REL_A64_ADR21"):
        return 2
    elif al_equal(tag, "TEXT_REL_A64_ABS64"):
        return 3
    else:
        raise RuntimeError(("Unknown AArch64 reloc tag: " + tag))

# Pack AArch64 relocation kind and 29-bit byte offset into a single 32-bit word `(kind<<29 | off)` for `XAO7`.
def xa_xao6_pack_a64_trels(rels, acc):
    if (rels is None):
        return reverse(acc)
    else:
        r = head(rels)
        kind = xa_xao6_a64_rel_kind(nth(0, r))
        off = nth(1, r)
        sym_2 = nth(2, r)
        if ((off >= 0) and (off < 536870912) and (al_num_eq(kind, 3) or al_num_eq((off & 3), 0))):
            return xa_xao6_pack_a64_trels(tail(rels), cons(cons((al_wrap((kind << 29)) | off), sym_2), acc))
        else:
            raise RuntimeError(("Malformed AArch64 XAO7 text reloc offset: " + str(off)))

# Resolve relocations against local definitions or intern external symbol names into a compact index table for `XAO7`.
def xa_xao6_intern_rels_loop(rels, loc_map, smap, srev, cnt, out):
    if (rels is None):
        return [reverse(out), smap, srev, cnt]
    else:
        r = head(rels)
        off = head(r)
        sym_2 = tail(r)
        lv = loc_map.get(sym_2)
        if al_truthy(lv):
            return xa_xao6_intern_rels_loop(tail(rels), loc_map, smap, srev, cnt, cons(cons(off, lv), out))
        else:
            sv = smap.get(sym_2)
            if al_truthy(sv):
                return xa_xao6_intern_rels_loop(tail(rels), loc_map, smap, srev, cnt, cons(cons(off, sv), out))
            else:
                return xa_xao6_intern_rels_loop(tail(rels), loc_map, map_put(smap, sym_2, cnt), cons(sym_2, srev), al_wrap((cnt + 1)), cons(cons(off, cnt), out))

# Serialize `(offset . sym-or-local-code)` relocation pairs as packed little-endian `(u32, u32)` records.
def xa_xao6_pack_rel_pairs_loop(rps, acc):
    if (rps is None):
        return bytes_concat(reverse(acc))
    else:
        p = head(rps)
        return xa_xao6_pack_rel_pairs_loop(tail(rps), cons(bytes_u32(tail(p)), cons(bytes_u32(head(p)), acc)))

# Sort x86-64 relocations by offset and serialize them into `XAO7` binary format.
def xa_xao6_pack_rel_pairs(rps):
    if (rps is None):
        return ""
    else:
        return xa_xao6_pack_rel_pairs_loop(xa_xao6_sort_by_car_fx(rps), None)

# Extract the 29-bit byte offset from packed AArch64 relocation words as a sort key.
def xa_xao6_tag_off29(rps, acc):
    if (rps is None):
        return reverse(acc)
    else:
        p = head(rps)
        return xa_xao6_tag_off29(tail(rps), cons(cons((head(p) & 536870911), p), acc))

# Strip the temporary 29-bit sort-key wrapper after sorting AArch64 relocations.
def xa_xao6_untag_rel_pairs(tagged, acc):
    if (tagged is None):
        return reverse(acc)
    else:
        return xa_xao6_untag_rel_pairs(tail(tagged), cons(tail(head(tagged)), acc))

# Sort AArch64 relocations by their 29-bit byte offset and pack them into `XAO7` binary format.
def xa_xao6_pack_rel_pairs_a64(rps):
    if (rps is None):
        return ""
    else:
        return xa_xao6_pack_rel_pairs_loop(xa_xao6_untag_rel_pairs(xa_xao6_sort_by_car_fx(xa_xao6_tag_off29(rps, None)), None), None)

# Serialize the deduplicated external relocation symbol table as length-prefixed binary strings.
def xa_xao6_pack_syms_loop(syms, acc):
    if (syms is None):
        return bytes_concat(reverse(acc))
    else:
        s = head(syms)
        return xa_xao6_pack_syms_loop(tail(syms), cons(s, cons(bytes_u32(al_len(s)), acc)))

# Serialize exported function records into `XAO7` binary format, replacing local closure/name refs with direct offsets when possible.
def xa_xao6_pack_exports_loop(names, mod, loc_map, xclo_map, acc):
    if (names is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        fn = head(names)
        frec = tail(xa_sb_get(fn, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        ar = nth(1, frec)
        clo = xa_clo_lbl_of(fid, fn, mod)
        cstr = xa_obj_sym("xen_", fid, mod)
        a0 = cons(fn, cons(bytes_u32(al_len(fn)), acc))
        xoff = xclo_map.get(clo)
        a1 = (
            cons(bytes_u32(xoff), a0)
            if al_truthy(xoff)
            else cons(clo, cons(bytes_u32(al_len(clo)), cons(bytes_u32(4294967295), a0)))
        )
        lv = loc_map.get(cstr)
        if (al_truthy(lv) and al_num_eq(((lv >> 29) & 3), 3)):
            coff = (lv & 536870911)
            return xa_xao6_pack_exports_loop(tail(names), mod, loc_map, xclo_map, cons(bytes_u32(ar), cons(bytes_u32(coff), a1)))
        else:
            return xa_xao6_pack_exports_loop(tail(names), mod, loc_map, xclo_map, cons(bytes_u32(ar), cons(cstr, cons(bytes_u32(al_len(cstr)), cons(bytes_u32(4294967295), a1)))))

# Serialize sorted `(string-key -> u64-mask)` map entries into length-prefixed binary records.
def xa_xao6_pack_u64_map_loop(keys: XaCompStrList, mp: XaCompU64Map, acc: XaCompStrList) -> str:
    if (keys is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        k = head(keys)
        return xa_xao6_pack_u64_map_loop(tail(keys), mp, cons(bytes_u64(mp.get(k)), cons(k, cons(bytes_u32(al_len(k)), acc))))

# Sort and serialize a string-to-u64 metadata map for `XAO7` uniqueness/capability sections.
def xa_xao6_pack_u64_map(mp: XaCompU64Map) -> str:
    keys = map_keys(mp)
    if (keys is None):
        return ""
    else:
        return xa_xao6_pack_u64_map_loop(xa_xao6_sort_str_list(keys), mp, None)

# Collect exported functions' unique-parameter bitmasks into a map for `XAO7`.
def xa_xao6_collect_uexp(names, utbl, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        uhit = (
            None
            if (utbl is None)
            else (
                lambda h1:
                    (xa_sb_get(string_downcase(fname), utbl) if (h1 is None) else h1)
            )(xa_sb_get(fname, utbl))
        )
        if ((uhit is None) or (tail(uhit) is None)):
            return xa_xao6_collect_uexp(tail(names), utbl, acc)
        else:
            umask = xa_xao_pu_mask(head(tail(uhit)), 0, 0)
            return xa_xao6_collect_uexp(tail(names), utbl, (map_put(acc, string_downcase(fname), umask) if (umask > 0) else acc))

# Convert `(name . mask)` pairs into a lowercased map for `XAO7` serialization.
def xa_xao6_pairs_to_map[V](pairs: XaCompStrAlist[V], mp: dict[str, V]) -> dict[str, V]:
    if (pairs is None):
        return mp
    else:
        p = head(pairs)
        return xa_xao6_pairs_to_map(tail(pairs), map_put(mp, string_downcase(head(p)), tail(p)))

# Collect caller-checked extern uniqueness bitmasks into a map for `XAO7`.
def xa_xao6_collect_uchk(mod):
    globs = xa_cmod_xcmglobs(mod)
    if (globs is None):
        return {}
    else:
        return xa_xao6_pairs_to_map(xa_xao_collect_checked_uniq(map_keys(globs), globs, None), {})

# Collect exported functions' required capability bitmasks into a map for `XAO7`.
def xa_xao6_collect_cexp(names, mod, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        low = string_downcase(fname)
        globs = xa_cmod_xcmglobs(mod)
        xhit = (None if (globs is None) else xa_sb_get((" ?xf " + low), globs))
        xmask = (0 if (xhit is None) else tail(xhit))
        fchit = xa_sb_get(fname, xa_cmod_fncaps(mod))
        dcaps = (None if ((fchit is None) or (tail(fchit) is None)) else head(tail(fchit)))
        cmask = (xmask | xa_caps_to_mask(dcaps))
        return xa_xao6_collect_cexp(tail(names), mod, (map_put(acc, low, cmask) if (cmask > 0) else acc))

# Collect caller-checked extern capability bitmasks into a map for `XAO7`.
def xa_xao6_collect_cchk(mod):
    globs = xa_cmod_xcmglobs(mod)
    if (globs is None):
        return {}
    else:
        return xa_xao6_pairs_to_map(xa_xao_collect_checked_caps(map_keys(globs), globs, None), {})

# Query whether an integer flag key (`?xe` or `?xi`) is set to 1 in the module's globals map.
def xa_xao6_glob_flag_p(mod, key):
    globs = xa_cmod_xcmglobs(mod)
    hit = (None if (globs is None) else xa_sb_get(key, globs))
    return (al_bool((not (hit is None))) and al_equal(tail(hit), 1))

# Build a lookup map from every `.cdata` label to its local byte offset for compact `XAO7` `btbl` packing.
def xa_xao7_build_cdata_map(defs, mp):
    if (defs is None):
        return mp
    else:
        d = head(defs)
        return xa_xao7_build_cdata_map(tail(defs), map_put(mp, head(d), tail(d)))

# Pack one `BTBL` symbol field as a direct `.cdata` offset when local (rejecting out-of-bounds local defs), else as an external symbol name.
def xa_xao7_pack_btbl_field(sym_2, cmap, clen, need, acc):
    off = cmap.get(sym_2)
    if (not (off is None)):
        if ((off >= 0) and (al_wrap((off + need)) <= clen)):
            return cons(bytes_u32(off), acc)
        else:
            raise RuntimeError(("Malformed XAO7 BTBL local .cdata offset: " + sym_2))
    else:
        return cons(sym_2, cons(bytes_u32(al_len(sym_2)), cons(bytes_u32(4294967295), acc)))

# Pack `BTBL` `(clo, cstr)` records for all module functions (public and private `def-`) into `XAO7` binary chunks.
def xa_xao7_pack_btbl_funs(names, mod, cmap, clen, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        clbl = xa_clo_lbl_of(fid, fname, mod)
        elbl = xa_obj_sym("xen_", fid, mod)
        __th_1 = acc
        __th_2 = xa_xao7_pack_btbl_field(clbl, cmap, clen, 16, __th_1)
        __th_3 = xa_xao7_pack_btbl_field(elbl, cmap, clen, 1, __th_2)
        return xa_xao7_pack_btbl_funs(tail(names), mod, cmap, clen, __th_3)

# Pack `BTBL` `(clo, cstr)` records for lifted-lambda closure labels owned by module functions into `XAO7` binary chunks.
def xa_xao7_pack_btbl_lams(items, mod, cmap, clen, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        if (pairp(it) and al_equal(head(it), 0) and pairp(tail(it)) and stringp(nth(1, it))):
            clbl = nth(1, it)
            fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod))
            if (fid is None):
                return xa_xao7_pack_btbl_lams(tail(items), mod, cmap, clen, acc)
            else:
                elbl = xa_obj_sym("xen_", fid, mod)
                __th_1 = acc
                __th_2 = xa_xao7_pack_btbl_field(clbl, cmap, clen, 16, __th_1)
                __th_3 = xa_xao7_pack_btbl_field(elbl, cmap, clen, 1, __th_2)
                return xa_xao7_pack_btbl_lams(tail(items), mod, cmap, clen, __th_3)
        else:
            return xa_xao7_pack_btbl_lams(tail(items), mod, cmap, clen, acc)

# Assemble the complete binary `XAO7` object container (header, flags, section bytes, defs, relocs, exports, btbl, and uniq/cap maps).
def xa_xao7_format(objid, initsym, is_rt, tres, gres, mres, cres, expnames, mod, is_a64, user_text_end):
    tb = nth(1, tres)
    tdefs = nth(2, tres)
    trels0 = nth(3, tres)
    gb = nth(1, gres)
    gdefs = nth(2, gres)
    mb = nth(1, mres)
    mdefs = nth(2, mres)
    cb = nth(1, cres)
    cdefs = nth(2, cres)
    crels = nth(3, cres)
    rt = (
        is_rt
        if al_truthy(is_rt)
        else (
            True
            if al_equal(objid, "_runtime")
            else (
                True
                if al_equal(objid, "rt")
                else (True if al_equal(objid, "runtime") else xa_xao6_has_start_def(tdefs))
            )
        )
    )
    has_pfx = (xa_xao6_obj_has_local_pfx(objid) if (not al_truthy(rt)) else None)
    td_pr = xa_xao6_split_defs_loop(tdefs, objid, has_pfx, 0, al_len(tb), {}, None)
    gd_pr = xa_xao6_split_defs_loop(gdefs, objid, has_pfx, 1, al_len(gb), tail(td_pr), None)
    md_pr = xa_xao6_split_defs_loop(mdefs, objid, has_pfx, 2, al_len(mb), tail(gd_pr), None)
    cd_res = xa_xao6_split_cdata_defs_loop(cdefs, objid, has_pfx, al_len(cb), tail(md_pr), {}, None, None)
    lm4 = nth(2, cd_res)
    xclo_map = nth(3, cd_res)
    trels = (xa_xao6_pack_a64_trels(trels0, None) if al_truthy(is_a64) else trels0)
    ir1 = xa_xao6_intern_rels_loop(trels, lm4, {}, None, 0, None)
    ir2 = xa_xao6_intern_rels_loop(crels, lm4, nth(1, ir1), nth(2, ir1), nth(3, ir1), None)
    tr_bin = (
        xa_xao6_pack_rel_pairs_a64(nth(0, ir1))
        if al_truthy(is_a64)
        else xa_xao6_pack_rel_pairs(nth(0, ir1))
    )
    cr_bin = xa_xao6_pack_rel_pairs(nth(0, ir2))
    srev2 = nth(2, ir2)
    rs_bin = ("" if (srev2 is None) else xa_xao6_pack_syms_loop(reverse(srev2), None))
    ex_bin = ("" if (expnames is None) else xa_xao6_pack_exports_loop(expnames, mod, lm4, xclo_map, None))
    cmap = xa_xao7_build_cdata_map(cdefs, {})
    bt_acc0 = xa_xao7_pack_btbl_funs(xa_cmod_xcmfunord(mod), mod, cmap, al_len(cb), None)
    bt_acc1 = xa_xao7_pack_btbl_lams(xa_cmod_xcmdata(mod), mod, cmap, al_len(cb), bt_acc0)
    bt_bin = ("" if (bt_acc1 is None) else bytes_concat(reverse(bt_acc1)))
    ute_u32 = (4294967295 if (user_text_end is None) else user_text_end)
    td_bin = head(td_pr)
    gd_bin = head(gd_pr)
    md_bin = head(md_pr)
    cd_bin = nth(0, cd_res)
    xc_bin = nth(1, cd_res)
    pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), None)
    ue_bin = xa_xao6_pack_u64_map(xa_xao6_collect_uexp(pubs, xa_cmod_utbl(mod), {}))
    uc_bin = xa_xao6_pack_u64_map(xa_xao6_collect_uchk(mod))
    ce_bin = xa_xao6_pack_u64_map(xa_trmp_cexp_gid(pubs, mod, objid))
    cc_bin = xa_xao6_pack_u64_map(xa_xao6_collect_cchk(mod))
    be_bin = xa_xao6_pack_u64_map(xa_xao6_pairs_to_map(xa_bor_collect_bexp(pubs, xa_cmod_utbl(mod), None), {}))
    bc_bin = xa_xao6_pack_u64_map(xa_xao6_pairs_to_map(xa_bor_mod_bchk(mod), {}))
    is8 = (al_bool((al_len(be_bin) > 0)) or al_bool((al_len(bc_bin) > 0)))
    eff_esc = xa_xao6_glob_flag_p(mod, " ?xe ")
    pure_ind = xa_xao6_glob_flag_p(mod, " ?xi ")
    init_s = (initsym if al_truthy(initsym) else "")
    flags = ((1 if al_truthy(rt) else 0) | ((2 if al_truthy(initsym) else 0) | ((4 if al_truthy(eff_esc) else 0) | ((8 if al_truthy(pure_ind) else 0) | (16 if al_truthy(is_a64) else 0)))))
    return bytes_concat(
        [
            ("XAO8" if al_truthy(is8) else "XAO7"),
            bytes_u32(flags),
            bytes_u32(al_len(objid)),
            bytes_u32(al_len(init_s)),
            bytes_u32(al_len(tb)),
            bytes_u32(al_len(gb)),
            bytes_u32(al_len(mb)),
            bytes_u32(al_len(cb)),
            bytes_u32(al_len(td_bin)),
            bytes_u32(al_len(gd_bin)),
            bytes_u32(al_len(md_bin)),
            bytes_u32(al_len(cd_bin)),
            bytes_u32(al_len(tr_bin)),
            bytes_u32(al_len(cr_bin)),
            bytes_u32(al_len(rs_bin)),
            bytes_u32(al_len(ex_bin)),
            bytes_u32(al_len(xc_bin)),
            bytes_u32(al_len(ue_bin)),
            bytes_u32(al_len(uc_bin)),
            bytes_u32(al_len(ce_bin)),
            bytes_u32(al_len(cc_bin)),
            bytes_u32(al_len(bt_bin)),
            (bytes_concat([bytes_u32(al_len(be_bin)), bytes_u32(al_len(bc_bin))]) if al_truthy(is8) else ""),
            bytes_u32(ute_u32),
            objid,
            init_s,
            tb,
            gb,
            mb,
            cb,
            td_bin,
            gd_bin,
            md_bin,
            cd_bin,
            tr_bin,
            cr_bin,
            rs_bin,
            ex_bin,
            xc_bin,
            ue_bin,
            uc_bin,
            ce_bin,
            cc_bin,
            bt_bin,
            be_bin,
            bc_bin
        ]
    )

# Extracts variable symbols from a `mv-let`/`bind` binder list (supporting bare `x` and typed `(x T)` binders).
def xa_xao_mv_bnd_names(bnds, acc):
    if (bnds is None):
        return reverse(acc)
    else:
        b = head(bnds)
        if (symbolp(b) and (not (b is None))):
            return xa_xao_mv_bnd_names(tail(bnds), cons(b, acc))
        elif (pairp(b) and symbolp(head(b)) and (not (head(b) is None))):
            return xa_xao_mv_bnd_names(tail(bnds), cons(head(b), acc))
        else:
            return xa_xao_mv_bnd_names(tail(bnds), acc)

# Builds `(list __xa_ep0 ... __xa_ep{n-1})` parameter symbols for XAO effect-poly eta-wrapping.
def xa_xao_mk_eta_params(idx, n, acc):
    if (idx >= n):
        return reverse(acc)
    else:
        return xa_xao_mk_eta_params((idx + 1), n, cons(string_to_symbol(("__xa_ep" + str(idx))), acc))

# Returns a parallel boolean mask marking parameter slots typed as effectful or effect-polymorphic `(fn ... !cap/!e)`, or `nil` if none.
def xa_xao_effpoly_param_mask(rawps, anyp, acc):
    if (rawps is None):
        if al_truthy(anyp):
            return reverse(acc)
        else:
            return None
    else:
        ef = xa_fncap_rawt_fn_eff(head(rawps))
        isep = (
            al_bool((not (ef is None))) and
            (al_bool((nth(1, ef) > 0)) or al_bool((not (nth(2, ef) is None))))
        )
        return xa_xao_effpoly_param_mask(tail(rawps), (anyp if al_truthy(anyp) else isep), cons(isep, acc))

# Looks up a function's capability mask from XAO module `globs` (` ?xf ` local or ` ?xc ` extern).
def xa_xao_fn_cap_mask(nm, globs):
    low = string_downcase(nm)
    lh = xa_sb_get((" ?xf " + low), globs)
    if (not (lh is None)):
        return tail(lh)
    else:
        xh = xa_fncap_ext_lookup(nm, globs)
        if (xh is None):
            return 0
        else:
            return tail(xh)

# Returns the arity (`>= 0`) of an unshadowed effectful user/external function symbol, or `-1` if not eligible.
def xa_xao_eff_fn_arity(arg, shad, funs, globs):
    if ((symbolp(arg) is None) or (arg is None) or al_eq(arg, True)):
        return -1
    else:
        nm = str(arg)
        low = string_downcase(nm)
        if (al_truthy(xa_sb_has_p(nm, shad)) or al_truthy(xa_sb_has_p(low, shad))):
            return -1
        else:
            frec = (lambda h: (xa_sb_get_val(low, funs) if (h is None) else h))(xa_sb_get_val(nm, funs))
            if ((frec is None) or (numberp(nth(1, frec)) is None) or (nth(1, frec) < 0)):
                return -1
            elif (xa_xao_fn_cap_mask(nm, globs) > 0):
                return nth(1, frec)
            else:
                return -1

# Builds a local eta-lambda `(lambda (__xa_ep0 ...) (fn __xa_ep0 ...))` for an eligible effectful function symbol, else returns `arg`.
def xa_xao_eta_wrap_fn(arg, shad, funs, globs):
    ar = xa_xao_eff_fn_arity(arg, shad, funs, globs)
    if (ar >= 0):
        ps = xa_xao_mk_eta_params(0, ar, None)
        return [sym("lambda"), ps, cons(arg, ps)]
    else:
        return arg

# Wraps any direct effectful function symbol in an effect-typed or effect-polymorphic argument slot with a local eta-lambda so XAO emits `xfn:` instead of `xclo:`.
def xa_xao_eta_wrap_call_args(args, epmask, shad, funs, globs, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        isep = (head(epmask) if pairp(epmask) else None)
        na = (xa_xao_eta_wrap_fn(a, shad, funs, globs) if al_truthy(isep) else a)
        return xa_xao_eta_wrap_call_args(tail(args), (tail(epmask) if pairp(epmask) else None), shad, funs, globs, cons(na, acc))

# Wraps only the leading `npos` positional arguments of an `apply` call (leaving the trailing list argument untouched).
def xa_xao_eta_wrap_apply_args(args, npos, epmask, shad, funs, globs, acc):
    if ((args is None) or (npos <= 0)):
        return xa_rev_prepend(acc, args)
    else:
        a = head(args)
        isep = (head(epmask) if pairp(epmask) else None)
        na = (xa_xao_eta_wrap_fn(a, shad, funs, globs) if al_truthy(isep) else a)
        return xa_xao_eta_wrap_apply_args(tail(args), (npos - 1), (tail(epmask) if pairp(epmask) else None), shad, funs, globs, cons(na, acc))

# Looks up the effect-parameter boolean mask for an unshadowed callee `cname` when `nargs` matches (or is <= arity for `apply`).
def xa_xao_callee_eff_mask(cname, nargs, is_apply, shad, stypes):
    low = string_downcase(cname)
    if (al_truthy(xa_sb_has_p(cname, shad)) or al_truthy(xa_sb_has_p(low, shad)) or (stypes is None)):
        return None
    else:
        gh = xa_sb_get_val((" ?gfn:" + low), stypes)
        if ((not (gh is None)) and
            al_truthy((
                al_bool((nargs <= xa_list_len(head(gh))))
                if al_truthy(is_apply)
                else al_equal(nargs, xa_list_len(head(gh)))
            ))):
            return xa_xao_effpoly_param_mask(head(gh), None, None)
        else:
            return None

# Explicit-stack AST rewriter eta-wrapping direct effectful function args passed to effect-polymorphic callees in XAO units.
def xa_xao_eta_eval(expr, shad, funs, globs, stypes, kstk):
    if (pairp(expr) is None):
        return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_xao_eta_eval(hd, shad, funs, globs, stypes, cons([0, shad, None, args, None], kstk))
        else:
            hn = str(hd)
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
            elif (al_equal(hn, "let") or al_equal(hn, "par-let")):
                if ((pairp(args) is None) or (pairp(tail(args)) is None) or (xa_proper_list_p(head(args)) is None)):
                    return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                else:
                    bnds = head(args)
                    bnames = xa_o2_let_bnd_names(bnds, None)
                    nshad = xa_sym_set_add_list(bnames, shad)
                    if (bnds is None):
                        return xa_xao_eta_eval(head(tail(args)), nshad, funs, globs, stypes, cons([2, hd, None, nshad, None, tail(tail(args))], kstk))
                    else:
                        b0 = head(bnds)
                        if (pairp(b0) and pairp(tail(b0))):
                            return xa_xao_eta_eval(nth(1, b0), shad, funs, globs, stypes, cons([1, hd, None, head(b0), tail(bnds), shad, nshad, tail(args), None], kstk))
                        else:
                            return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
            elif al_equal(hn, "let*"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None) or (xa_proper_list_p(head(args)) is None)):
                    return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                else:
                    bnds = head(args)
                    if (bnds is None):
                        return xa_xao_eta_eval(head(tail(args)), shad, funs, globs, stypes, cons([2, hd, None, shad, None, tail(tail(args))], kstk))
                    else:
                        b0 = head(bnds)
                        if (pairp(b0) and pairp(tail(b0))):
                            return xa_xao_eta_eval(nth(1, b0), shad, funs, globs, stypes, cons([1, hd, None, head(b0), tail(bnds), shad, shad, tail(args), True], kstk))
                        else:
                            return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
            elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                    return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                else:
                    bvars = head(args)
                    bnames = (xa_xao_mv_bnd_names(bvars, None) if al_truthy(xa_proper_list_p(bvars)) else None)
                    nshad = xa_sym_set_add_list(bnames, shad)
                    return xa_xao_eta_eval(nth(1, args), shad, funs, globs, stypes, cons([3, hd, bvars, nshad, tail(tail(args))], kstk))
            elif al_equal(hn, "lambda"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                else:
                    lh = xa_parse_lambda_hdr(args)
                    nshad = xa_sym_set_add_list(nth(1, lh), shad)
                    body = nth(4, lh)
                    pfx = ([hd, head(args), sym("->"), nth(3, lh)] if al_truthy(nth(2, lh)) else [hd, head(args)])
                    if (body is None):
                        return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                    else:
                        return xa_xao_eta_eval(head(body), nshad, funs, globs, stypes, cons([4, pfx, nshad, None, tail(body)], kstk))
            elif al_equal(hn, "cond"):
                if (args is None):
                    return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                else:
                    return xa_xao_eta_cond_start(args, shad, None, funs, globs, stypes, kstk)
            elif al_equal(hn, "case"):
                if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                    return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                else:
                    return xa_xao_eta_eval(head(args), shad, funs, globs, stypes, cons([6, hd, shad, tail(args)], kstk))
            else:
                lowhn = string_downcase(hn)
                args1 = ((
                    lambda callee:
                        (
                            lambda cargs:
                                (
                                    lambda epmask:
                                        (
                                            lambda wcallee:
                                                (
                                                    lambda wcargs:
                                                        cons(wcallee, wcargs)
                                                )((
                                                        cargs
                                                        if (epmask is None)
                                                        else xa_xao_eta_wrap_call_args(cargs, epmask, shad, funs, globs, None)
                                                    ))
                                        )(xa_xao_eta_wrap_fn(callee, shad, funs, globs))
                                )(xa_xao_callee_eff_mask(str(callee), xa_list_len(cargs), None, shad, stypes))
                        )(tail(args))
                )(head(args)) if ((al_equal(lowhn, "funcall") or al_equal(lowhn, "__xa_b_funcall")) and
                    (xa_sb_has_p(hn, shad) is None) and
                    (xa_sb_has_p(lowhn, shad) is None) and
                    pairp(args) and
                    symbolp(head(args)) and
                    (not (head(args) is None))) else ((
                    lambda callee:
                        (
                            lambda cargs:
                                (
                                    lambda npos:
                                        (
                                            lambda epmask:
                                                (
                                                    lambda wcallee:
                                                        (
                                                            lambda wcargs:
                                                                cons(wcallee, wcargs)
                                                        )((
                                                                cargs
                                                                if (epmask is None)
                                                                else xa_xao_eta_wrap_apply_args(cargs, npos, epmask, shad, funs, globs, None)
                                                            ))
                                                )(xa_xao_eta_wrap_fn(callee, shad, funs, globs))
                                        )((xa_xao_callee_eff_mask(str(callee), npos, True, shad, stypes) if (npos > 0) else None))
                                )((xa_list_len(cargs) - 1))
                        )(tail(args))
                )(head(args)) if ((al_equal(lowhn, "apply") or al_equal(lowhn, "__xa_b_apply")) and
                    (xa_sb_has_p(hn, shad) is None) and
                    (xa_sb_has_p(lowhn, shad) is None) and
                    pairp(args) and
                    pairp(tail(args)) and
                    symbolp(head(args)) and
                    (not (head(args) is None))) else (
                    lambda epmask:
                        (args if (epmask is None) else xa_xao_eta_wrap_call_args(args, epmask, shad, funs, globs, None))
                )(xa_xao_callee_eff_mask(hn, xa_list_len(args), None, shad, stypes))))
                if (args1 is None):
                    return xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                else:
                    return xa_xao_eta_eval(head(args1), shad, funs, globs, stypes, cons([0, shad, [hd], tail(args1), True], kstk))

# Starts rewriting the next `cond` clause in `xa-xao-eta-eval`.
def xa_xao_eta_cond_start(cls, shad, done, funs, globs, stypes, kstk):
    if (cls is None):
        return xa_xao_eta_cont(cons(sym("cond"), reverse(done)), funs, globs, stypes, kstk)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xa_proper_list_p(cl))):
            return xa_xao_eta_eval(head(cl), shad, funs, globs, stypes, cons([5, shad, done, tail(cls), None, tail(cl)], kstk))
        else:
            return xa_xao_eta_cond_start(tail(cls), shad, cons(cl, done), funs, globs, stypes, kstk)

# Starts rewriting the next `case` clause body while leaving its datum keys untouched.
def xa_xao_eta_case_start(hd, scrut, cls, shad, done, funs, globs, stypes, kstk):
    if (cls is None):
        return xa_xao_eta_cont(cons(hd, cons(scrut, reverse(done))), funs, globs, stypes, kstk)
    else:
        cl = head(cls)
        if (pairp(cl) and pairp(tail(cl))):
            return xa_xao_eta_eval(nth(1, cl), shad, funs, globs, stypes, cons([7, hd, scrut, shad, done, tail(cls), head(cl), None, tail(tail(cl))], kstk))
        else:
            return xa_xao_eta_case_start(hd, scrut, tail(cls), shad, cons(cl, done), funs, globs, stypes, kstk)

# Continuation step for `xa-xao-eta-eval` rebuilding transformed expressions bottom-up.
def xa_xao_eta_cont(val, funs, globs, stypes, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        k = head(fr)
        if al_equal(k, 0):
            shad = nth(1, fr)
            ndone = cons(val, nth(2, fr))
            todo = nth(3, fr)
            if (todo is None):
                return xa_xao_eta_cont(reverse(ndone), funs, globs, stypes, rem)
            else:
                return xa_xao_eta_eval(head(todo), shad, funs, globs, stypes, cons([0, shad, ndone, tail(todo), nth(4, fr)], rem))
        elif al_equal(k, 1):
            hd = nth(1, fr)
            bdone = cons([nth(3, fr), val], nth(2, fr))
            btodo = nth(4, fr)
            isstar = nth(8, fr)
            evalshad = (
                xa_sym_set_add_list(xa_o2_let_bnd_names([[nth(3, fr), None]], None), nth(5, fr))
                if al_truthy(isstar)
                else nth(5, fr)
            )
            nshad = (evalshad if al_truthy(isstar) else nth(6, fr))
            body = nth(7, fr)
            if (btodo is None):
                return xa_xao_eta_eval(head(body), nshad, funs, globs, stypes, cons([2, hd, reverse(bdone), nshad, None, tail(body)], rem))
            else:
                b0 = head(btodo)
                if (pairp(b0) and pairp(tail(b0))):
                    return xa_xao_eta_eval(nth(1, b0), evalshad, funs, globs, stypes, cons([1, hd, bdone, head(b0), tail(btodo), evalshad, nshad, body, isstar], rem))
                else:
                    return xa_xao_eta_cont(cons(hd, cons(reverse(bdone), body)), funs, globs, stypes, rem)
        elif al_equal(k, 2):
            ndone = cons(val, nth(4, fr))
            todo = nth(5, fr)
            if (todo is None):
                return xa_xao_eta_cont(cons(nth(1, fr), cons(nth(2, fr), reverse(ndone))), funs, globs, stypes, rem)
            else:
                return xa_xao_eta_eval(head(todo), nth(3, fr), funs, globs, stypes, cons([2, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(todo)], rem))
        elif al_equal(k, 3):
            body = nth(4, fr)
            return xa_xao_eta_eval(head(body), nth(3, fr), funs, globs, stypes, cons([4, [nth(1, fr), nth(2, fr), val], nth(3, fr), None, tail(body)], rem))
        elif al_equal(k, 4):
            ndone = cons(val, nth(3, fr))
            todo = nth(4, fr)
            if (todo is None):
                return xa_xao_eta_cont(xa_append_fast(nth(1, fr), reverse(ndone)), funs, globs, stypes, rem)
            else:
                return xa_xao_eta_eval(head(todo), nth(2, fr), funs, globs, stypes, cons([4, nth(1, fr), nth(2, fr), ndone, tail(todo)], rem))
        elif al_equal(k, 5):
            ndone = cons(val, nth(4, fr))
            todo = nth(5, fr)
            if (todo is None):
                return xa_xao_eta_cond_start(nth(3, fr), nth(1, fr), cons(reverse(ndone), nth(2, fr)), funs, globs, stypes, rem)
            else:
                return xa_xao_eta_eval(head(todo), nth(1, fr), funs, globs, stypes, cons([5, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(todo)], rem))
        elif al_equal(k, 6):
            return xa_xao_eta_case_start(nth(1, fr), val, nth(3, fr), nth(2, fr), None, funs, globs, stypes, rem)
        else:
            ndone = cons(val, nth(7, fr))
            todo = nth(8, fr)
            if (todo is None):
                return xa_xao_eta_case_start(nth(1, fr), nth(2, fr), nth(5, fr), nth(3, fr), cons(cons(nth(6, fr), reverse(ndone)), nth(4, fr)), funs, globs, stypes, rem)
            else:
                return xa_xao_eta_eval(head(todo), nth(3, fr), funs, globs, stypes, cons(
                    [7, nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), nth(6, fr), ndone, tail(todo)],
                    rem
                ))

# Rewrites a list of expressions under lexical shadow set `shad` via `xa-xao-eta-eval`.
def xa_xao_eta_expr_list(exprs, shad, funs, globs, stypes, acc):
    if (exprs is None):
        return reverse(acc)
    else:
        return xa_xao_eta_expr_list(tail(exprs), shad, funs, globs, stypes, cons(xa_xao_eta_eval(head(exprs), shad, funs, globs, stypes, None), acc))

# Applies `xa-xao-eta-expr-list` across every local function body in `names`.
def xa_xao_eta_funs_loop(names, funs, globs, stypes, nfuns):
    if (names is None):
        return nfuns
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        if ((frec is None) or (nth(3, frec) is None)):
            return xa_xao_eta_funs_loop(tail(names), funs, globs, stypes, nfuns)
        else:
            shad = xa_sym_set_add_list(nth(2, frec), None)
            nbody = xa_xao_eta_expr_list(nth(3, frec), shad, funs, globs, stypes, None)
            nrec = [nth(0, frec), nth(1, frec), nth(2, frec), nbody]
            return xa_xao_eta_funs_loop(tail(names), funs, globs, stypes, xa_sb_put(fn, nrec, nfuns))

# Eta-wraps direct effectful function arguments passed to effect-polymorphic callees in an XAO module so cross-unit linking emits `xfn:` instead of `xclo:`.
def xa_xao_eta_wrap_effpoly_mod(mod):
    tt = xa_cmod_typtbl(mod)
    stypes = (None if (tt is None) else head(tail(tt)))
    if (stypes is None):
        return mod
    else:
        funs = xa_cmod_xcmfuns(mod)
        globs = xa_cmod_xcmglobs(mod)
        nfuns = xa_xao_eta_funs_loop(xa_cmod_xcmfunord(mod), funs, globs, stypes, funs)
        ntops = xa_xao_eta_expr_list(xa_cmod_xcmtops(mod), None, funs, globs, stypes, None)
        return xa_cmod_upd(mod, _funs, nfuns, _tops, ntops)

# Find a user definition owned by the embedded parser/stdlib, not merely a name sharing its prefix.
def xa_xao_std_conflict(std, defs):
    if (std is None):
        return None
    else:
        f = head(std)
        if (pairp(f) and pairp(tail(f)) and symbolp(nth(1, f))):
            nm = string_downcase(str(nth(1, f)))
            if (al_truthy(xa_prep_std_name_p(nm)) and al_truthy(xa_sb_has_p(nm, defs))):
                return nm
            else:
                return xa_xao_std_conflict(tail(std), defs)
        else:
            return xa_xao_std_conflict(tail(std), defs)

# Reject private embedded helpers in user units (after struct/data expansion). A unit that carries the complete
# self-hosted stdlib may supply its xa-std-* names; other compiler modules can still use unrelated xa-std-* names.
def xa_xao_chk_reserved_defs(forms):
    if (xa_xao_has_xa_def_p(forms) is None):
        return True
    else:
        defs = xa_prep_user_std_defs(forms, None)
        std = xa_std_embedded_forms()
        pdef = xa_prep_first_private_def(forms, xa_prep_std_private_names(std, None))
        conflict = (None if (defs is None) else xa_xao_std_conflict(std, defs))
        if al_truthy(pdef):
            raise RuntimeError(("Reserved internal name: " + pdef))
        elif (al_truthy(conflict) and al_truthy(xa_prep_std_missing(std, defs))):
            raise RuntimeError(("Reserved internal name: " + conflict))
        else:
            return True

# Cheap pre-filter for `xa-xao-chk-reserved-defs`: does any top-level definition name start with `xa-`?
def xa_xao_has_xa_def_p(forms):
    if (forms is None):
        return None
    else:
        f = head(forms)
        nm = (
            xa_def_hdr_name(nth(1, f))
            if (pairp(f) and
                symbolp(head(f)) and
                pairp(tail(f)) and
                al_truthy(xa_prep_def_head_p(string_downcase(str(head(f))))))
            else None
        )
        ns = ("" if (nm is None) else string_downcase(str(nm)))
        if ((al_len(ns) >= 3) and al_equal(al_sub(ns, 0, 3), "xa-")):
            return True
        else:
            return xa_xao_has_xa_def_p(tail(forms))

# Validate that every entry of an XAO externs alist is a well-formed `(name . arity|mask-spec)` pair.
def xa_xao_chk_extalist(xs):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        raise RuntimeError("Malformed XAO externs list")
    else:
        e = head(xs)
        if (not pairp(e)):
            raise RuntimeError("Malformed XAO externs entry")
        else:
            k = head(e)
            v = tail(e)
            kok = ((symbolp(k) and al_bool((not (k is None)))) or stringp(k))
            vok = (True if numberp(v) else ((
                lambda r:
                    (
                        numberp(r) or
                        (
                            (pairp(r) and (numberp(head(r)) and numberp(tail(r)))) or
                            (
                                pairp(r) and
                                (numberp(head(r)) and (pairp(tail(r)) and (numberp(head(tail(r))) and numberp(tail(tail(r))))))
                            )
                        )
                    )
            )(tail(v)) if (pairp(v) and numberp(head(v))) else None))
            if (al_truthy(kok) and al_truthy(vok)):
                return xa_xao_chk_extalist(tail(xs))
            else:
                raise RuntimeError("Malformed XAO externs entry")

# Validate a linker `(__xa_data_base "name" base)` pin: a nonempty type name and a fixnum base on the ADT tag grid
# (1000 + 64 * h, 0 <= h < 100000) that `xa-data-alloc-base-loop` could have produced.
def xa_xao_dbase_pin_ok_p(m):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    al_bool((nth(2, m) >= 1000)) and
                                    (al_bool((nth(2, m) < 6401000)) and al_equal(((nth(2, m) - 1000) % 64), 0))
                                )
                                if al_truthy(xa_fixnum_fits(nth(2, m)))
                                else None
                            )
                            if numberp(nth(2, m))
                            else None
                        )
                        if (al_len(nth(1, m)) > 0)
                        else None
                    )
                    if stringp(nth(1, m))
                    else None
                )
                if (tail(tail(tail(m))) is None)
                else None
            )
            if pairp(tail(tail(m)))
            else None
        )
        if pairp(tail(m))
        else None
    )

# Recognizes parameterized `vec` heads (bare, unique `!`, borrowed `&`) whose 3-element form carries a length slot.
def xa_xao_t21_vec_head_p(hs):
    return (al_equal(hs, "vec") or (al_equal(hs, "!vec") or al_equal(hs, "&vec")))

# Recognizes the five packed length-indexed vector heads in bare, unique `!`, and borrowed `&` spellings.
def xa_xao_t21_lenvec_head_p(hs):
    return (
        al_equal(hs, "f64-vec") or
        (
            al_equal(hs, "i64-vec") or
            (
                al_equal(hs, "f32-vec") or
                (
                    al_equal(hs, "i32-vec") or
                    (
                        al_equal(hs, "u8-vec") or
                        (
                            al_equal(hs, "!f64-vec") or
                            (
                                al_equal(hs, "!i64-vec") or
                                (
                                    al_equal(hs, "!f32-vec") or
                                    (
                                        al_equal(hs, "!i32-vec") or
                                        (
                                            al_equal(hs, "!u8-vec") or
                                            (
                                                al_equal(hs, "&f64-vec") or
                                                (
                                                    al_equal(hs, "&i64-vec") or
                                                    (al_equal(hs, "&f32-vec") or (al_equal(hs, "&i32-vec") or al_equal(hs, "&u8-vec")))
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

# Recognizes structural record type heads (bare, unique `!`, borrowed `&`).
def xa_xao_t21_rec_head_p(hs):
    return (al_equal(hs, "record") or (al_equal(hs, "!record") or al_equal(hs, "&record")))

# Returns the compound length AST of a direct length-indexed vector type, or nil when atomic or not a vector type.
def xa_xao_t21_direct_vlin_len(ty):
    if (pairp(ty) and
        al_truthy(xa_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None))):
        hs = string_downcase(str(head(ty)))
        if (al_truthy(xa_xao_t21_vec_head_p(hs)) and al_equal(xa_list_len(ty), 3) and pairp(nth(2, ty))):
            return nth(2, ty)
        elif (al_truthy(xa_xao_t21_lenvec_head_p(hs)) and al_equal(xa_list_len(ty), 2) and pairp(nth(1, ty))):
            return nth(1, ty)
        else:
            return None
    else:
        return None

# Pushes record field types onto `stk`, rejecting any direct compound vector length in a record field with C9.
def xa_xao_t21_rec_fields_push(items, stk):
    if (pairp(items) is None):
        return stk
    elif (symbolp(head(items)) and
        (not (head(items) is None)) and
        al_equal(string_downcase(str(head(items))), "&open")):
        return stk
    else:
        it = head(items)
        fty = (None if ((pairp(it) and pairp(tail(it))) is None) else (nth(2, it) if pairp(tail(tail(it))) else nth(1, it)))
        bad = xa_xao_t21_direct_vlin_len(fty)
        if (not (bad is None)):
            raise RuntimeError(("Type error: record field length " + (xa_std_format_sexp(bad) + " must be a length variable or a literal")))
        else:
            return xa_xao_t21_rec_fields_push(tail(items), (stk if (fty is None) else cons(fty, stk)))

# Pushes associated-type RHS types of a `(dyn (Trait ...))` spec onto `stk`.
def xa_xao_t21_dyn_push(items, stk):
    if (pairp(items) is None):
        return stk
    elif (pairp(head(items)) and
        al_truthy(xa_proper_list_p(head(items))) and
        al_equal(xa_list_len(head(items)), 3) and
        symbolp(head(head(items))) and
        al_equal(str(head(head(items))), "=")):
        return xa_xao_t21_dyn_push(tail(items), cons(nth(2, head(items)), stk))
    else:
        return xa_xao_t21_dyn_push(tail(items), stk)

# Validates and reports whether a descriptor string carries an internal `#L:` compound linear length suffix.
def xa_xao_t21_desc_str_p(s):
    idx = string_find(s, "#L:", 0)
    if (idx < 0):
        return None
    else:
        slot = xa_vlin_desc_parse(al_sub(s, idx, al_len(s)))
        if (slot is None):
            raise RuntimeError("Malformed XAO interface meta item")
        else:
            return True

# Walks a type worklist, re-validating every compound length via `xa-vlin-parse` and returning true if any Wave-T21 length occurs.
def xa_xao_t21_types_chk(stk, found):
    if (stk is None):
        return found
    else:
        x = head(stk)
        rem = tail(stk)
        if stringp(x):
            return xa_xao_t21_types_chk(rem, (found if al_truthy(found) else xa_xao_t21_desc_str_p(x)))
        elif ((xa_proper_list_p(x) if pairp(x) else None) is None):
            return xa_xao_t21_types_chk(rem, found)
        elif ((symbolp(head(x)) and al_bool((not (head(x) is None)))) is None):
            return xa_xao_t21_types_chk(xa_append_fast(x, rem), found)
        else:
            hs = string_downcase(str(head(x)))
            if al_equal(hs, "quote"):
                return xa_xao_t21_types_chk(rem, found)
            elif (al_truthy(xa_xao_t21_vec_head_p(hs)) and al_equal(xa_list_len(x), 3)):
                if pairp(nth(2, x)):
                    _v = xa_vlin_parse(nth(2, x))
                    return xa_xao_t21_types_chk(cons(nth(1, x), rem), True)
                else:
                    return xa_xao_t21_types_chk(cons(nth(1, x), rem), found)
            elif (al_truthy(xa_xao_t21_lenvec_head_p(hs)) and al_equal(xa_list_len(x), 2)):
                if pairp(nth(1, x)):
                    _v = xa_vlin_parse(nth(1, x))
                    return xa_xao_t21_types_chk(rem, True)
                else:
                    return xa_xao_t21_types_chk(rem, found)
            elif al_truthy(xa_xao_t21_rec_head_p(hs)):
                return xa_xao_t21_types_chk(xa_xao_t21_rec_fields_push(tail(x), rem), found)
            elif (al_equal(hs, "fn") and pairp(tail(x)) and pairp(tail(tail(x)))):
                rem1 = cons(nth(2, x), rem)
                return xa_xao_t21_types_chk((xa_append_fast(nth(1, x), rem1) if al_truthy(xa_proper_list_p(nth(1, x))) else rem1), found)
            elif (al_equal(hs, "dyn") and pairp(tail(x)) and pairp(nth(1, x))):
                return xa_xao_t21_types_chk(xa_xao_t21_dyn_push(tail(nth(1, x)), rem), found)
            else:
                return xa_xao_t21_types_chk(xa_append_fast(tail(x), rem), found)

# Collects `:where` constraint type arguments from a generic `def` header tail onto `acc`.
def xa_xao_t21_where_types(xs, acc):
    if (pairp(xs) is None):
        return acc
    elif (symbolp(head(xs)) and
        (not (head(xs) is None)) and
        al_equal(string_downcase(str(head(xs))), ":where")):
        return xa_append_fast(tail(xs), acc)
    else:
        return xa_xao_t21_where_types(tail(xs), acc)

# Collects parameter types, return type, and `:where` constraint types of one `def`/`defun` form onto `acc`.
def xa_xao_t21_def_types(f, acc):
    if ((pairp(f) and (pairp(tail(f)) and pairp(tail(tail(f))))) is None):
        return acc
    else:
        hdr = nth(1, f)
        a1 = (xa_xao_t21_where_types(tail(hdr), acc) if pairp(hdr) else acc)
        a2 = xa_xif_param_raw_types(nth(2, f), a1)
        sig = xa_split_defun_sig(tail(tail(tail(f))))
        if (al_truthy(head(sig)) and (not stringp(nth(1, sig)))):
            return cons(nth(1, sig), a2)
        else:
            return a2

# Collects parameter and return types from every method tuple of a `__xa_trait_meta` or `__xa_trait_meta2` record.
def xa_xao_t21_tmethods_types(ms, acc):
    if (pairp(ms) is None):
        return acc
    else:
        m = head(ms)
        return xa_xao_t21_tmethods_types(tail(ms), (
            xa_xif_param_raw_types(nth(1, m), cons(nth(2, m), acc))
            if (pairp(m) and pairp(tail(m)) and pairp(tail(tail(m))))
            else acc
        ))

# Collects associated-type RHS types from `__xa_impl_meta2` bindings onto `acc`.
def xa_xao_t21_binds_types(bs, acc):
    if (pairp(bs) is None):
        return acc
    else:
        return xa_xao_t21_binds_types(tail(bs), (cons(nth(1, head(bs)), acc) if (pairp(head(bs)) and pairp(tail(head(bs)))) else acc))

# Collects descriptor codes from `__xa_data_meta` variant records and raw field types from `rawvars`.
def xa_xao_t21_data_types(vmeta, rawvars, acc):
    if pairp(vmeta):
        v = head(vmeta)
        return xa_xao_t21_data_types(tail(vmeta), rawvars, (
            xa_append_fast(nth(3, v), acc)
            if (pairp(v) and (xa_list_len(v) >= 4) and pairp(nth(3, v)))
            else acc
        ))
    elif pairp(rawvars):
        v = head(rawvars)
        return xa_xao_t21_data_types(None, tail(rawvars), (xa_append_fast(tail(v), acc) if (pairp(v) and pairp(tail(v))) else acc))
    else:
        return acc

# Collects signature types from a list of `def`/`defun` forms and a template `links` stub table onto `acc`.
def xa_xao_t21_defs_links_types(defs, links, acc):
    if pairp(defs):
        return xa_xao_t21_defs_links_types(tail(defs), links, xa_xao_t21_def_types(head(defs), acc))
    elif pairp(links):
        e = head(links)
        return xa_xao_t21_defs_links_types(None, tail(links), (
            xa_xao_t21_def_types(nth(5, e), acc)
            if (pairp(e) and (xa_list_len(e) >= 6) and pairp(nth(5, e)))
            else acc
        ))
    else:
        return acc

# Extracts the type-position worklist of one XIF1 metadata record `m` (a `__xa_newtype_meta` contributes its base type) for Pillar C validation and `t21` marker checks.
def xa_xao_t21_meta_types(m):
    mh = string_downcase(str(head(m)))
    ml = xa_list_len(m)
    if al_equal(mh, "__xa_type_meta"):
        a0 = ([nth(4, m)] if (ml >= 5) else None)
        if (al_equal(ml, 6) and
            pairp(nth(5, m)) and
            symbolp(head(nth(5, m))) and
            al_equal(string_downcase(str(head(nth(5, m)))), "ctr") and
            pairp(tail(nth(5, m)))):
            return cons(nth(1, nth(5, m)), a0)
        else:
            return a0
    elif al_equal(mh, "__xa_struct_meta"):
        a0 = (nth(3, m) if ((ml >= 4) and pairp(nth(3, m))) else None)
        if ((ml >= 6) and pairp(nth(5, m))):
            return xa_append_fast(nth(5, m), a0)
        else:
            return a0
    elif al_equal(mh, "__xa_data_meta"):
        return xa_xao_t21_data_types((nth(3, m) if (ml >= 4) else None), (nth(6, m) if (ml >= 7) else None), None)
    elif (al_equal(mh, "__xa_trait_meta") or al_equal(mh, "__xa_trait_meta2")):
        if (ml >= 5):
            return xa_xao_t21_tmethods_types(nth(4, m), None)
        else:
            return None
    elif al_equal(mh, "__xa_impl_meta2"):
        if (ml >= 6):
            return xa_xao_t21_binds_types(nth(5, m), None)
        else:
            return None
    elif al_equal(mh, "__xa_tgen_meta"):
        return xa_xao_t21_defs_links_types(([nth(3, m)] if (ml >= 4) else None), (nth(4, m) if (ml >= 5) else None), None)
    elif al_equal(mh, "__xa_pimpl_meta"):
        return xa_xao_t21_defs_links_types((nth(6, m) if (ml >= 7) else None), (nth(7, m) if (ml >= 8) else None), None)
    elif al_equal(mh, "__xa_tdef_meta"):
        return xa_xao_t21_defs_links_types(([nth(4, m)] if (ml >= 5) else None), (nth(5, m) if (ml >= 6) else None), None)
    elif al_equal(mh, "__xa_newtype_meta"):
        if (ml >= 5):
            return [nth(4, m)]
        else:
            return None
    else:
        return None

# Validates any Pillar C compound lengths in metadata form `m` and returns true when `m` requires the `t21` marker.
def xa_xao_t21_meta_needs_p(m):
    return xa_xao_t21_types_chk(xa_xao_t21_meta_types(m), None)

# Validates any Pillar C compound lengths in signature stub `st` and returns true when `st` requires the `t21` marker.
def xa_xao_t21_stub_needs_p(st):
    return xa_xao_t21_types_chk(xa_xao_t21_def_types(st, None), None)

# Validates a `(xif-unit <index> <t21-p>)` producer boundary item.
def xa_xao_t21_unit_ok_p(it):
    return (
        pairp(tail(it)) and
        (
            pairp(tail(tail(it))) and
            (
                al_bool((tail(tail(tail(it))) is None)) and
                (
                    numberp(nth(1, it)) and
                    (
                        al_bool((f64p(nth(1, it)) is None)) and
                        (al_bool((nth(1, it) >= 0)) and (al_eq(nth(2, it), True) or al_bool((nth(2, it) is None))))
                    )
                )
            )
        )
    )

# Enforces that a Wave-T21 record belongs to a `(xif-unit <id> t)` producer group.
def xa_xao_t21_chk_marker(need, in_grp, grp_id, grp_t21):
    if (al_truthy(need) and ((in_grp is None) or (grp_t21 is None))):
        raise RuntimeError(("cross-unit interface of " + ((grp_id if al_truthy(in_grp) else "unknown") + " uses Wave-T21 records without the t21 marker")))
    else:
        return True

# Validates one `(xif-meta m)` payload and rejects forged `t21` markers inside a `nil`-boundary group.
def xa_xao_chk_meta_item_p(it, in_grp, grp_t21):
    return (
        (
            (
                lambda m:
                    (
                        (
                            (
                                lambda mh:
                                    (
                                        (
                                            True
                                            if al_equal(mh, "__xa_struct_meta")
                                            else (
                                                True
                                                if al_equal(mh, "__xa_data_meta")
                                                else al_or(
                                                    (xa_xao_dbase_pin_ok_p(m) if al_equal(mh, "__xa_data_base") else None),
                                                    lambda: al_or(
                                                        (xa_ta_valid_meta_p(m) if al_equal(mh, "__xa_type_meta") else None),
                                                        lambda: al_or(
                                                            (xa_mod_valid_meta_p(m) if al_equal(mh, "__xa_mod_meta") else None),
                                                            lambda: al_or(
                                                                (xa_tr_valid_meta_p(m) if al_truthy(xa_trmp_trait_meta_head_p(mh)) else None),
                                                                lambda: al_or(
                                                                    (xa_tgx_valid_meta_p(m) if al_equal(mh, "__xa_tgen_meta") else None),
                                                                    lambda: al_or(
                                                                        (xa_tgx_valid_none_p(m) if al_equal(mh, "__xa_tgen_none") else None),
                                                                        lambda: al_or(
                                                                            (xa_trxu_valid_meta_p(m) if al_truthy(xa_trxu_meta_p(m)) else None),
                                                                            lambda: al_or(
                                                                                (xa_nte_valid_meta_p(m) if al_equal(mh, "__xa_newtype_meta") else None),
                                                                                lambda: (
                                                                                    al_equal(mh, "__xa_xif_feat") and
                                                                                    (al_equal(tail(m), ["t15"]) or (al_equal(tail(m), ["t18"]) or al_equal(tail(m), ["t21"])))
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
                                        if (not (al_truthy(in_grp) and
                                            (grp_t21 is None) and
                                            al_equal(mh, "__xa_xif_feat") and
                                            al_equal(tail(m), ["t21"])))
                                        else None
                                    )
                            )(string_downcase(str(head(m))))
                            if symbolp(head(m))
                            else None
                        )
                        if pairp(m)
                        else None
                    )
            )(nth(1, it))
            if (tail(tail(it)) is None)
            else None
        )
        if pairp(tail(it))
        else None
    )

# Group-by-group validator for `xa-xao-chk-ifitems`: checks item shapes, grammar, and per-producer `t21` provenance.
def xa_xao_chk_ifitems_grp(xs, in_grp, grp_id, grp_t21, seen_pre):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        raise RuntimeError("Malformed XAO interface items")
    else:
        it = head(xs)
        if al_truthy(xa_xif_item_kind_p(it, "xif-unit")):
            if (xa_xao_t21_unit_ok_p(it) is None):
                raise RuntimeError("Malformed XAO interface unit item")
            elif al_truthy(seen_pre):
                raise RuntimeError("Malformed XAO interface items: item before first xif-unit boundary")
            else:
                return xa_xao_chk_ifitems_grp(tail(xs), True, str(nth(1, it)), al_bool((not (nth(2, it) is None))), None)
        elif al_truthy(xa_xif_item_kind_p(it, "xif-meta")):
            if al_truthy(xa_xao_chk_meta_item_p(it, in_grp, grp_t21)):
                neutral = xa_xif_dbase_pin_item_p(it)
                _t21 = (
                    True
                    if al_truthy(neutral)
                    else xa_xao_t21_chk_marker(xa_xao_t21_meta_needs_p(nth(1, it)), in_grp, grp_id, grp_t21)
                )
                return xa_xao_chk_ifitems_grp(tail(xs), in_grp, grp_id, grp_t21, (seen_pre if (al_truthy(in_grp) or al_truthy(neutral)) else True))
            else:
                raise RuntimeError("Malformed XAO interface meta item")
        elif al_truthy(xa_xif_item_kind_p(it, "xif-sig")):
            if (pairp(tail(it)) and
                pairp(tail(tail(it))) and
                pairp(tail(tail(tail(it)))) and
                (tail(tail(tail(tail(it)))) is None) and
                stringp(nth(1, it)) and
                numberp(nth(2, it)) and
                al_truthy((
                    lambda st:
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                lambda hdn:
                                                    (symbolp(hdn) and al_equal(string_downcase(str(hdn)), string_downcase(nth(1, it))))
                                            )(xa_def_hdr_name(nth(1, st)))
                                            if pairp(tail(tail(st)))
                                            else None
                                        )
                                        if pairp(tail(st))
                                        else None
                                    )
                                    if al_truthy((lambda sh: (al_equal(sh, "def") or al_equal(sh, "defun")))(string_downcase(str(head(st)))))
                                    else None
                                )
                                if symbolp(head(st))
                                else None
                            )
                            if pairp(st)
                            else None
                        )
                )(nth(3, it)))):
                _t21 = xa_xao_t21_chk_marker(xa_xao_t21_stub_needs_p(nth(3, it)), in_grp, grp_id, grp_t21)
                return xa_xao_chk_ifitems_grp(tail(xs), in_grp, grp_id, grp_t21, (seen_pre if al_truthy(in_grp) else True))
            else:
                raise RuntimeError("Malformed XAO interface sig item")
        elif al_truthy(xa_xif_item_kind_p(it, "xif-ustd")):
            if (pairp(tail(it)) and
                (tail(tail(it)) is None) and
                stringp(nth(1, it)) and
                (al_len(nth(1, it)) > 0)):
                return xa_xao_chk_ifitems_grp(tail(xs), in_grp, grp_id, grp_t21, seen_pre)
            else:
                raise RuntimeError("Malformed XAO interface ustd item")
        else:
            raise RuntimeError("Unknown XAO interface item")

# Validate that every XAO interface item is a well-formed `(xif-unit ...)`, `(xif-meta ...)`, `(xif-sig ...)`, or `(xif-ustd ...)` tuple.
def xa_xao_chk_ifitems(xs):
    return xa_xao_chk_ifitems_grp(xs, None, None, None, None)

# Drops `(xif-unit ...)` boundary items after group validation so downstream consumers see one flat item list.
def xa_xao_drop_unit_items(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_truthy(xa_xif_item_kind_p(head(xs), "xif-unit")):
        return xa_xao_drop_unit_items(tail(xs), acc)
    else:
        return xa_xao_drop_unit_items(tail(xs), cons(head(xs), acc))

# Validate and unpack `(externs-alist [interface-items])`, failing closed on trailing forms or malformed items.
def xa_xao_unpack_extforms(extforms):
    if (extforms is None):
        return cons(None, None)
    elif (not pairp(extforms)):
        raise RuntimeError("Malformed XAO extforms")
    elif (tail(extforms) is None):
        _ok = xa_xao_chk_extalist(head(extforms))
        return cons(head(extforms), None)
    elif (pairp(tail(extforms)) and (tail(tail(extforms)) is None)):
        _ok1 = xa_xao_chk_extalist(head(extforms))
        raw_items = head(tail(extforms))
        _ok2 = xa_xao_chk_ifitems(raw_items)
        items = xa_xao_abi_entry_stale_rebuild(xa_nte_items(raw_items))
        _t18 = xa_tref_chk_items_t18(items, None, None)
        return cons(head(extforms), items)
    else:
        raise RuntimeError("Malformed XAO extforms: unexpected trailing forms")

# Format AArch64 `(tag offset sym)` relocations as `XAO1` text lines.
def xa_xao_fmt_rels_a64(rels, acc):
    if (rels is None):
        return acc
    else:
        r = head(rels)
        ln = xa_cat5(nth(0, r), " ", str(nth(1, r)), " ", (xa_xao_esc(nth(2, r)) + "\n"))
        return xa_xao_fmt_rels_a64(tail(rels), cons(ln, acc))

# Serialize an AArch64 compiled object (with `ARCH aarch64` header) into `XAO1` text format.
def xa_xao_format_a64(objid, initsym, tres, gres, mres, cres, expnames, mod, user_text_end):
    a0 = cons(xa_cat3("XAO1 ", objid, "\n"), None)
    a0a = cons("ARCH aarch64\n", a0)
    a1 = cons(xa_cat3("INIT ", initsym, "\n"), a0a)
    a2 = cons(xa_cat3("TEXT_LEN ", str(head(tres)), "\n"), a1)
    a3 = cons(xa_cat3("TEXT_HEX ", nth(1, tres), "\n"), a2)
    a4 = xa_xao_fmt_defs("TEXT_DEF", nth(2, tres), a3)
    a5 = xa_xao_fmt_rels_a64(nth(3, tres), a4)
    a6 = cons(xa_cat3("GDATA_LEN ", str(head(gres)), "\n"), a5)
    a7 = cons(xa_cat3("GDATA_HEX ", nth(1, gres), "\n"), a6)
    a8 = xa_xao_fmt_defs("GDATA_DEF", nth(2, gres), a7)
    a8b = cons(xa_cat3("MDATA_LEN ", str(head(mres)), "\n"), a8)
    a8c = cons(xa_cat3("MDATA_HEX ", nth(1, mres), "\n"), a8b)
    a8d = xa_xao_fmt_defs("MDATA_DEF", nth(2, mres), a8c)
    a9 = cons(xa_cat3("CDATA_LEN ", str(head(cres)), "\n"), a8d)
    a10 = cons(xa_cat3("CDATA_HEX ", nth(1, cres), "\n"), a9)
    a11 = xa_xao_fmt_defs("CDATA_DEF", nth(2, cres), a10)
    a12 = xa_xao_fmt_rels("CDATA_REL64", nth(3, cres), a11)
    a13 = xa_xao_fmt_exports(expnames, mod, a12)
    a13b = xa_xao_fmt_btbl_funs(xa_cmod_xcmfunord(mod), mod, a13)
    a13c = xa_xao_fmt_btbl_lams(xa_cmod_xcmdata(mod), mod, a13b)
    a13d = xa_xao_fmt_user_text_end(user_text_end, a13c)
    pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), None)
    __th_1 = a13d
    __th_2 = xa_xao_fmt_uniq_exports(pubs, xa_cmod_utbl(mod), __th_1)
    __th_3 = xa_xao_fmt_uniq_checked(mod, __th_2)
    __th_4 = xa_bor_fmt_xao(pubs, mod, __th_3)
    __th_5 = xa_trmp_fmt_cap_gid(pubs, mod, objid, __th_4)
    __th_6 = xa_xao_fmt_cap_checked(mod, __th_5)
    __th_7 = xa_xao_fmt_glob_flag(mod, " ?xe ", "EFF_ESCAPE 1\n", __th_6)
    __th_8 = xa_xao_fmt_glob_flag(mod, " ?xi ", "PURE_IND_CALL 1\n", __th_7)
    __th_9 = cons("END\n", __th_8)
    return xa_join_rev(__th_9)

# Extract the declared return counts (including single-value `-> T`) from sibling `xif-sig` interface stubs (expanding
# `alias-metas` first) so AIR lowering knows extern arities; a stub without `->` records nothing (its count stays unknown).
def xa_xao_a64_mv_ret_map(items, alias_metas, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        if al_truthy(xa_xif_item_kind_p(it, "xif-sig")):
            nm = string_downcase(nth(1, it))
            stub0 = nth(3, it)
            stub = (
                stub0
                if (alias_metas is None)
                else (lambda ex: (head(ex) if pairp(ex) else stub0))(xa_expand_type_aliases_if([stub0], alias_metas))
            )
            sig = xa_split_defun_sig(tail(tail(tail(stub))))
            rawret = (nth(1, sig) if al_truthy(head(sig)) else None)
            rc = (xa_air_l_ret_count_from_type(rawret) if al_truthy(head(sig)) else 1)
            sname = (string_downcase(str(nth(1, stub))) if (pairp(tail(stub)) and symbolp(nth(1, stub))) else nm)
            acc1 = (xa_sb_put(nm, rc, acc) if al_truthy(head(sig)) else acc)
            acc2 = (xa_sb_put(sname, rc, acc1) if (al_truthy(head(sig)) and (not al_equal(sname, nm))) else acc1)
            return xa_xao_a64_mv_ret_map(tail(items), alias_metas, acc2)
        else:
            return xa_xao_a64_mv_ret_map(tail(items), alias_metas, acc)

# Build the extern `(arity retcnt capmask)` signature table consumed by AIR lowering. An extern without a declared
# return count (an untyped sibling whose inferred `values` arity is not exported) is dynamic (-1): its callers receive
# through the MV marker exactly as for `funcall`, so a cross-unit `bind` sees every value a whole-program build does.
def xa_xao_a64_ext_sigs_loop(extlist, local_set, mv_ret_map, acc):
    if (extlist is None):
        return acc
    else:
        ent = head(extlist)
        sym_2 = head(ent)
        raw = tail(ent)
        ar = (head(raw) if pairp(raw) else raw)
        rest = (tail(raw) if pairp(raw) else 0)
        crest = (tail(rest) if pairp(rest) else 0)
        cmask0 = (head(crest) if pairp(crest) else crest)
        cmask = (cmask0 if numberp(cmask0) else 0)
        nm = xa_xao_ext_name(sym_2)
        if (not (xa_sb_get(nm, local_set) is None)):
            return xa_xao_a64_ext_sigs_loop(tail(extlist), local_set, mv_ret_map, acc)
        else:
            mvh = xa_sb_get(nm, mv_ret_map)
            rc = (-1 if (mvh is None) else tail(mvh))
            return xa_xao_a64_ext_sigs_loop(tail(extlist), local_set, mv_ret_map, xa_sb_put(nm, [ar, rc, cmask], acc))

# Map external sibling function names to their cross-object `xfn:<name>` and `xclo:<name>` labels.
def xa_xao_a64_ext_lbls_loop(extlist, local_set, acc):
    if (extlist is None):
        return acc
    else:
        ent = head(extlist)
        sym_2 = head(ent)
        raw = tail(ent)
        ar = (head(raw) if pairp(raw) else raw)
        nm = xa_xao_ext_name(sym_2)
        if (not (xa_sb_get(nm, local_set) is None)):
            return xa_xao_a64_ext_lbls_loop(tail(extlist), local_set, acc)
        else:
            return xa_xao_a64_ext_lbls_loop(tail(extlist), local_set, xa_sb_put(nm, [("xfn:" + nm), ("xclo:" + nm), ar], acc))

# Overlay local module function labels on top of the extern label map so local definitions shadow externs.
def xa_xao_a64_overlay_map[Tk, Tv](keys: list[Tk], src: dict[Tk, Tv], dst: dict[Tk, Tv]) -> dict[Tk, Tv]:
    if (keys is None):
        return dst
    else:
        k = head(keys)
        h = xa_sb_get(k, src)
        return xa_xao_a64_overlay_map(tail(keys), src, (dst if (h is None) else xa_sb_put(k, tail(h), dst)))

# Emit AArch64 branch trampolines for the five runtime-to-stdlib hooks when building the stdlib object.
def xa_xao_opt_hooks_a64(local_set, force_2):
    if (not (al_truthy(force_2) or (not (xa_sb_get("xa-std-parse-lisp", local_set) is None)))):
        return None
    else:
        return [
            [sym("lbl"), "xfn___xa_parse_lisp"],
            [sym("b"), "xfn:xa-std-parse-lisp"],
            [sym("lbl"), "xfn___xa_format_sexp"],
            [sym("b"), "xfn:xa-std-format-sexp"],
            [sym("lbl"), "xfn___xa_format_program"],
            [sym("b"), "xfn:xa-std-format-program"],
            [sym("lbl"), "xfn___xa_sort_keys"],
            [sym("b"), "xfn:xa-std-sort-keys"],
            [sym("lbl"), "xfn___xa_f64_parse"],
            [sym("b"), "xfn:xa-std-f64-parse"]
        ]

# Compile AArch64 XAO functions sequentially for verified builds or below 32 functions, else via 8-way `pmap-vec`.
# local
def xa_air_xao_a64_compile_par(funcs, mod_data, fn_lbl_map, data_map, cmod, check_p):
    if (al_truthy(check_p) or (xa_list_len(funcs) < 32)):
        return xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, None, check_p, None)
    else:
        cmodp = (cmod if (mod_data is None) else xa_air_preintern_data_loop(mod_data, cmod))
        return xa_be_a64_compile_mod_par(funcs, fn_lbl_map, data_map, cmodp, None, check_p)

# Compile one AArch64 incremental module through AIR lowering and AArch64 codegen into `XAO1` or `XAO7`.
# !caps: (!jit !io !try)
def xa_compile_xao_a64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, xao7_p, xme_p):
    ifm = xa_xif_pick_item_metas(ifitems, None)
    unit = xa_nt_unit(forms0, xme_p)
    mforms = xa_expand_program_if(head(unit), ifm)
    privmap = xa_mod_unit_privmap(head(unit), ifm, tail(unit))
    _pchk = xa_check_pure_syntax(mforms)
    no_tc = xa_cli_no_typecheck_p()
    strict_tc = (None if al_equal(objid, "std_") else xa_cli_strict_types_p())
    o2 = xa_cli_o2_p()
    mod0a = xa_cmod_new()
    cflags = (
        xa_cflags_with_tc(None, no_tc, strict_tc)
        if (al_truthy(no_tc) or al_truthy(strict_tc))
        else None
    )
    mod0b = (
        xa_cmod_upd(mod0a, _o2, [o2, None, None, cflags])
        if (al_truthy(o2) or al_truthy(no_tc) or al_truthy(strict_tc))
        else mod0a
    )
    mod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_xao_cmod_fp_contract(xa_cmod_upd(mod0b, _objpfx, objid)),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    )
    mod0e = xa_xao_seed_externs(extalist, mod0)
    mod1a = xa_xif_scan_unit(mforms, objid, xa_tgx_ext_items(ifitems), ifm, privmap, mod0e)
    _ffi = xa_ffi_validate_mod(mod1a)
    gen_refs = xa_xao_gen_std_refs(xa_cmod_xcmfuns(mod1a))
    mod1 = xa_rstl_lower_cmod(xa_xao_seed_gen_refs(gen_refs, mod1a))
    mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, None))
    mod1s0 = xa_shake_mod(xa_trm_keep_impls(mod1u), None)
    mod1s = (
        mod1s0
        if al_eq(xa_cmod_xcmfunord(mod1s0), xa_cmod_xcmfunord(mod1u))
        else xa_check_fn_caps_mod(mod1s0, None)
    )
    mod1f = xa_infer_fixparams(mod1s)
    mres0 = (
        xa_o2_mres_build(xa_cmod_xcmfunord(mod1f), xa_cmod_xcmfuns(mod1f), None)
        if al_truthy(o2)
        else None
    )
    mod1ty0 = (
        xa_air_prep_cmod_canon_tail(mod1f, mres0, True)
        if al_truthy(o2)
        else xa_infer_types_mod(mod1f)
    )
    mod1ty = xa_xao_eta_wrap_effpoly_mod(mod1ty0)
    local_set = xa_build_name_set(xa_cmod_xcmfunord(mod1ty), None)
    extalist1 = xa_xao_gen_ref_externs(gen_refs, local_set, extalist)
    alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm))
    mv_ret_map = xa_xao_a64_mv_ret_map(xa_tgx_ext_items(ifitems), alias_metas, {})
    ext_sigs = xa_xao_a64_ext_sigs_loop(extalist1, local_set, mv_ret_map, {})
    fn_lbl_map_ext = xa_xao_a64_ext_lbls_loop(extalist1, local_set, {})
    top_fn = xa_air_pick_top_fn_pfx(xa_cmod_xcmfuns(mod1ty), fn_lbl_map_ext, ("xa_top_" + objid), 0)
    lr = xa_air_l_lower_mod_cmod_opts(mod1ty, top_fn, [("xao_" + objid), True, ext_sigs])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    mod_data = xa_air_mod_data(hmod)
    fn_lbl_map_loc = xa_air_build_fn_lbl_map(mod1ty, top_fn)
    fn_lbl_map0 = xa_xao_a64_overlay_map(map_keys(fn_lbl_map_loc), fn_lbl_map_loc, fn_lbl_map_ext)
    data_map = xa_be_a64_build_data_map_loop(mod_data, {})
    lmod = xa_air_opt_compile_hmod(None, hmod)
    verify_ir = xa_cli_verify_ir_p()
    _verify = (
        xa_air_m4b_require_verified(xa_air_verify_mod_ext_opts(lmod, None, ext_sigs))
        if al_truthy(verify_ir)
        else True
    )
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(lfuncs, fn_lbl_map0, objid, 0)
    lam_dacc = xa_air_emit_lam_clos_loop(
        lfuncs,
        fn_lbl_map,
        top_fn,
        xa_cmod_xcmfuns(mod1ty),
        xa_cmod_xcmdata(mod1ty)
    )
    cmod0b = xa_be_a64_cmod_set_data(mod1ty, lam_dacc)
    f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None)
    u_res = xa_air_xao_a64_compile_par(head(f_sp), mod_data, fn_lbl_map, data_map, cmod0b, verify_ir)
    u_pl = (raise_err(tail(u_res)) if al_truthy(xa_air_err_p(u_res)) else tail(u_res))
    u_irs = nth(0, u_pl)
    cmod0c1 = xa_be_a64_cmod_reset_code(nth(1, u_pl))
    t_res = (
        xa_air_ok([None, cmod0c1])
        if (tail(f_sp) is None)
        else xa_air_xao_a64_compile_par(tail(f_sp), mod_data, fn_lbl_map, data_map, cmod0c1, verify_ir)
    )
    t_pl = (raise_err(tail(t_res)) if al_truthy(xa_air_err_p(t_res)) else tail(t_res))
    t_irs = nth(0, t_pl)
    cmod0c = xa_be_a64_cmod_reset_code(nth(1, t_pl))
    hook_ir = xa_xao_opt_hooks_a64(local_set, forcehooks)
    initlbl = ("xa_init_" + objid)
    ipr = xa_be_a64_init_program_ir_as(initlbl, True, cmod0c, top_fn, fn_lbl_map)
    mod5 = head(ipr)
    init_ir = tail(ipr)
    bt_end_lbl = (objid + "xbt_end")
    code_forms = reverse(
        xa_rev_prepend(
            init_ir,
            xa_rev_prepend(
                hook_ir,
                xa_be_a64_flatten_irs(t_irs, cons([sym("lbl"), bt_end_lbl], xa_be_a64_flatten_irs(u_irs, None)))
            )
        )
    )
    tres0 = (
        xa_be_a64_enc_text_xao_bin(code_forms)
        if al_truthy(xao7_p)
        else xa_be_a64_enc_text_xao(code_forms)
    )
    ute_pr = xa_xao_extract_user_text_end(nth(2, tres0), bt_end_lbl, None)
    user_text_end = head(ute_pr)
    tres = [nth(0, tres0), nth(1, tres0), tail(ute_pr), nth(3, tres0)]
    g2 = xa_emit_data_bigslots(reverse(xa_cmod_xcmbigord(mod5)), mod5, None)
    g3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod5)), mod5, g2)
    g4 = xa_emit_data_symslots(reverse(xa_cmod_xcmsymord(mod5)), mod5, g3)
    ga = xa_be_a64_x86data_to_a64_loop(reverse(g4), None)
    gres = (xa_be_a64_enc_data_xao_bin(ga) if al_truthy(xao7_p) else xa_be_a64_enc_data_xao(ga))
    m1 = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod5)), mod5, None)
    ma = xa_be_a64_x86data_to_a64_loop(reverse(m1), None)
    mres = (xa_be_a64_enc_data_xao_bin(ma) if al_truthy(xao7_p) else xa_be_a64_enc_data_xao(ma))
    c1 = xa_emit_data_symstrs(reverse(xa_cmod_xcmsymord(mod5)), mod5, None)
    c2 = xa_emit_data_bigstrs(reverse(xa_cmod_xcmbigord(mod5)), mod5, c1)
    c3 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod5)), mod5, c2)
    c4 = xa_rev_prepend(reverse(xa_cmod_xcmdata(mod5)), c3)
    c5 = xa_emit_data_fnclos(xa_cmod_xcmfunord(mod5), mod5, c4)
    ca = xa_be_a64_x86data_to_a64_loop(reverse(c5), None)
    cres = (xa_be_a64_enc_data_xao_bin(ca) if al_truthy(xao7_p) else xa_be_a64_enc_data_xao(ca))
    expnames = xa_export_names_for(mod5)
    return xa_xao_abi_desc_emit(mod5, lmod, xao7_p, (
        xa_xao7_format(objid, initlbl, None, tres, gres, mres, cres, expnames, mod5, True, user_text_end)
        if al_truthy(xao7_p)
        else xa_xao_format_a64(objid, initlbl, tres, gres, mres, cres, expnames, mod5, user_text_end)
    ))

# Compile one AArch64 module into `XAO1` text format.
# !caps: (!jit !io !try)
def xa_compile_xao_a64_core(forms0, objid, extalist, forcehooks, ifitems):
    return xa_compile_xao_a64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, None, None)

# Compile one AArch64 module into `XAO7` binary format.
# !caps: (!jit !io !try)
def xa_compile_xao7_a64_core(forms0, objid, extalist, forcehooks, ifitems):
    return xa_compile_xao_a64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, True, None)

# Compile the AIR-based AArch64 runtime (with trampolines and JIT symtab) into `_runtime` `XAO1` or `XAO7`.
# !caps: (!io !try)
def xa_compile_rt_xao_a64_fmt(xao7_p):
    rt_pr = xa_air_rt_full_mod_and_lbl_map("aarch64")
    rt_mod = head(rt_pr)
    rt_fn_lbl_map = tail(rt_pr)
    cmod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(xa_cmod_upd(xa_cmod_new(), _objpfx, "_rt_"), xa_be_a64_cli_lse_p()),
        xa_be_a64_cli_dotprod_p()
    )
    rt_res = xa_be_a64_compile_mod_par_opts(rt_mod, rt_fn_lbl_map, cmod0, None, True, None, None)
    rt_pl = (raise_err(tail(rt_res)) if al_truthy(xa_air_err_p(rt_res)) else tail(rt_res))
    rt_irs = nth(0, rt_pl)
    cmod1 = xa_be_a64_cmod_reset_code(nth(1, rt_pl))
    rt_code = reverse(xa_be_a64_flatten_irs(rt_irs, xa_rev_prepend(xa_be_a64_trampoline_ir(), None)))
    bclo_refs = map_keys(xa_air_rt_bclo_table())
    extra_c = xa_be_a64_x86data_to_a64_loop(
        reverse(
            xa_rev_prepend(
                reverse(xa_cmod_xcmdata(cmod1)),
                xa_emit_data_strs(reverse(xa_cmod_xcmstrord(cmod1)), cmod1, None)
            )
        ),
        None
    )
    rt_data0 = xa_append_fast(xa_be_a64_rt_data_for_opts(bclo_refs, None), extra_c)
    def_lbls = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_a64_collect_lbls_into(rt_data0, __th_2)
            )(xa_be_a64_collect_lbls_into(rt_code, __th_1))
    )(xa_sb_put("xa_bss_base", True, {}))
    jit_syms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_fn_lbl_map), def_lbls, None)
    rt_data = xa_append_fast(xa_be_a64_rt_data_for_opts(bclo_refs, jit_syms), extra_c)
    tres = (xa_be_a64_enc_text_xao_bin(rt_code) if al_truthy(xao7_p) else xa_be_a64_enc_text_xao(rt_code))
    gres = [0, "", None, None]
    mres = [0, "", None, None]
    cres = (xa_be_a64_enc_data_xao_bin(rt_data) if al_truthy(xao7_p) else xa_be_a64_enc_data_xao(rt_data))
    if al_truthy(xao7_p):
        return xa_xao7_format("_runtime", None, True, tres, gres, mres, cres, None, xa_cmod_new(), True, 0)
    else:
        return xa_xao_format_a64("_runtime", "NONE", tres, gres, mres, cres, None, xa_cmod_new(), 0)

# Compile the AArch64 runtime into `XAO1` text format.
# !caps: (!io !try)
def xa_compile_rt_xao_a64():
    return xa_compile_rt_xao_a64_fmt(None)

# Compile the AArch64 runtime into `XAO7` binary format.
# !caps: (!io !try)
def xa_compile_rt_xao7_a64():
    return xa_compile_rt_xao_a64_fmt(True)

# Compile the embedded standard library for AArch64 into a `std_` `XAO1` object.
# !caps: (!jit !io !try)
def xa_compile_stdlib_xao_a64():
    return xa_compile_xao_a64_core(xa_std_embedded_forms(), "std_", None, True, None)

# Compile the embedded standard library for AArch64 into a `std_` `XAO7` object.
# !caps: (!jit !io !try)
def xa_compile_stdlib_xao7_a64():
    return xa_compile_xao7_a64_core(xa_std_embedded_forms(), "std_", None, True, None)

# Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO1` object.
# !caps: (!jit !io !try)
def xa_compile_xao_a64(forms, objid, extforms):
    u = xa_xao_unpack_extforms(extforms)
    return xa_compile_xao_a64_core(forms, objid, head(u), None, tail(u))

# Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO7` object.
# !caps: (!jit !io !try)
def xa_compile_xao7_a64(forms, objid, extforms):
    u = xa_xao_unpack_extforms(extforms)
    return xa_compile_xao7_a64_core(forms, objid, head(u), None, tail(u))

# `--fp-contract=fast|off` value after the compiler's `--` delimiter, "fast" or "off", or nil when absent (also in
# Stage-0, where sys-argv is unavailable).
# !caps: (!io !try)
def xa_cli_fp_contract():
    r = xa_try((lambda : sys_argv()))
    if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1))):
        return xa_cli_fp_contract_loop(xa_obj_cli_after_dd(tail(al_at(r, 1))), None)
    else:
        return None

# Last `--fp-contract=` value among the delimited driver flags `av`, or `v`.
def xa_cli_fp_contract_loop(av, v):
    if (av is None):
        return v
    elif al_equal(head(av), "--fp-contract=fast"):
        return xa_cli_fp_contract_loop(tail(av), "fast")
    elif al_equal(head(av), "--fp-contract=off"):
        return xa_cli_fp_contract_loop(tail(av), "off")
    else:
        return xa_cli_fp_contract_loop(tail(av), v)

# Cache-key and cmod record component of the float-contraction mode: "" for the default (off), so every existing key
# and object stays byte-identical, else `fp-contract=fast` (alien-link adds the same text as its `+fp-contract=fast`
# build-mode suffix, which keys the XAO cache).
def xa_xao_fp_contract_key(mode):
    if al_equal(mode, "fast"):
        return "fp-contract=fast"
    else:
        return ""

# Apply explicit float-contraction mode (`"fast"` or `"off"`, nil falls back to `xa-cli-fp-contract`) to `cmod`.
# !caps: (!io !try)
def xa_xao_cmod_fp_contract_mode(cmod, mode):
    eff = (mode if stringp(mode) else xa_cli_fp_contract())
    k = xa_xao_fp_contract_key(eff)
    if al_equal(k, ""):
        return cmod
    else:
        return xa_cmod_set_cflags(cmod, xa_xao_cflags_put11(xa_cmod_cflags(cmod), 0, k, None))

# XAO unit module `cmod` carrying the `--fp-contract` key as slot 11 of its compiler flags (read back by
# xa-cmod-fp-contract-key); the default (off) returns `cmod` itself, so every object stays byte-identical.
# !caps: (!io !try)
def xa_xao_cmod_fp_contract(cmod):
    return xa_xao_cmod_fp_contract_mode(cmod, None)

# Compiler flags `cf` padded with nil to 11 slots, then `k` as slot 11 (any later slots are dropped).
def xa_xao_cflags_put11(cf, i, k, acc):
    if al_num_eq(i, 11):
        return reverse(cons(k, acc))
    else:
        return xa_xao_cflags_put11((tail(cf) if pairp(cf) else None), al_wrap((i + 1)), k, cons((head(cf) if pairp(cf) else None), acc))

# Float-contraction key a module was compiled under: `fp-contract=fast`, or "" for the default (off).
def xa_cmod_fp_contract_key(cmod):
    k = xa_nth_safe(11, xa_cmod_cflags(cmod))
    if stringp(k):
        return k
    else:
        return ""

# Formatted XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) extended with the `(abi-desc ...)` records of the
# finalized guard-eliding workers of `lmod`, through B's xa-air-dual-abi-desc; returns `obj` itself while none exist.
def xa_xao_abi_desc_emit(cmod, lmod, xao7_p, obj):
    return xa_air_dual_abi_desc(cmod, lmod, xao7_p, obj)

# Interface items an XAO unit compiles against, after C's stale-record check (src/xa_comp_mod_iface.aln) drops every
# XIF1 `abi-entry` record that went stale, so the importer is rebuilt once with the record disabled; the stub keeps all.
def xa_xao_abi_entry_stale_rebuild(items):
    return xa_xif_abi_entry_stale_items(items)

# Verify that `s` is a valid 64-character lowercase hexadecimal digest.
def xa_mc_hex64_loop(s, i):
    if (i >= 64):
        return True
    else:
        c = al_at(s, i)
        if (((c >= 48) and (c <= 57)) or ((c >= 97) and (c <= 102))):
            return xa_mc_hex64_loop(s, al_wrap((i + 1)))
        else:
            return None

# Return true when `s` is a 64-char lowercase hex string (verified compiler fingerprint).
def xa_mc_valid_fp_p(s):
    return ((xa_mc_hex64_loop(s, 0) if al_num_eq(al_len(s), 64) else None) if stringp(s) else None)

# Verify that `mc-dir` is a private, searchable mode-0700 non-symlink directory.
# !caps: (!fs-ro !try)
def xa_mc_dir_safe_p(mc_dir):
    r = xa_try(
        (lambda : (
            lambda st:
                (
                    (
                        (al_bool(al_num_eq((nth(2, st) & 4095), 448)) and pairp(sys_lstat((mc_dir + "/."))))
                        if al_truthy(nth(3, st))
                        else None
                    )
                    if pairp(st)
                    else None
                )
        )(sys_lstat(mc_dir)))
    )
    return (al_eq(al_at(r, 0), sym("ok")) and al_bool((not (al_at(r, 1) is None))))

# Read a random kernel UUID for unpredictable private temp filenames, or nil if unavailable.
# !caps: (!fs-ro !try)
def xa_mc_rand_uuid():
    r = xa_try((lambda : read_file("/proc/sys/kernel/random/uuid")))
    if (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1)) and (al_len(al_at(r, 1)) >= 36)):
        return al_sub((al_at(r, 1)), 0, 36)
    else:
        return None

# Read and verify a private 0600 `ALNMC2` cache entry bound to `key`; returns `(hit . forms)` or nil.
# !caps: (!fs-ro !try)
def xa_modcache_read(path, key):
    sr = xa_try((lambda : sys_lstat(path)))
    if (not (al_eq(al_at(sr, 0), sym("ok")) and
        pairp(al_at(sr, 1)) and
        al_num_eq(nth(2, al_at(sr, 1)), 33152) and
        (head(al_at(sr, 1)) <= 33554432))):
        return None
    else:
        r = xa_try((lambda : read_file(path)))
        if (not (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1)))):
            return None
        else:
            raw = al_at(r, 1)
            n = al_len(raw)
            if ((n < 74) or
                (not al_equal(al_sub(raw, 0, 7), "ALNMC2\n")) or
                (not al_num_eq(al_at(raw, 71), 10))):
                return None
            else:
                csum = al_sub(raw, 7, 71)
                payload = al_sub(raw, 72, n)
                want = xa_xif_sha256_hex(("ALNMC2-SUM\n" + (key + ("\n" + payload))))
                if (not al_equal(want, csum)):
                    return None
                else:
                    pr = xa_std_parse_lisp_try(payload)
                    if (al_eq(al_at(pr, 0), sym("ok")) and pairp(al_at(pr, 1)) and (tail(al_at(pr, 1)) is None)):
                        return cons(sym("hit"), head(al_at(pr, 1)))
                    else:
                        return None

# Atomically write a key-bound mode-0600 `ALNMC2` cache entry via random UUID temp inside private `mc-dir`.
# !caps: (!fs !exec !try)
def xa_modcache_write(mc_dir, path, key, payload):
    id = xa_mc_rand_uuid()
    if (id is None):
        return None
    else:
        csum = xa_xif_sha256_hex(("ALNMC2-SUM\n" + (key + ("\n" + payload))))
        body = ("ALNMC2\n" + (csum + ("\n" + payload)))
        tmp = (mc_dir + ("/.tmp." + (id + ".mc2")))
        wr = xa_try(
            (lambda : (
                lambda r:
                    al_bool(al_num_eq(head(r), 0))
            )(sys_exec(
                    ["/bin/sh", "-c", "umask 077; cat > \"$1\" && mv -f -- \"$1\" \"$2\"", "_", tmp, path],
                    body
                )))
        )
        if (al_eq(al_at(wr, 0), sym("ok")) and al_truthy(al_at(wr, 1))):
            return True
        else:
            xa_try((lambda : sys_unlink(tmp)))
            return None

# Scan a vector's elements onto the explicit non-finite `f64` check worklist.
# local
def xa_mc_push_vec(v, i, n, stk):
    if (i >= n):
        return stk
    else:
        return xa_mc_push_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), stk))

# Return true if `stk` contains any non-finite `f64` (`+Inf`, `-Inf`, `NaN`) that `xa-std-format-sexp` cannot round-trip.
# local
def xa_mc_nonfinite_f64_p(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if f64p(x):
            if al_num_eq((x - x), f64(0)):
                return xa_mc_nonfinite_f64_p(rem)
            else:
                return True
        elif pairp(x):
            return xa_mc_nonfinite_f64_p(cons(head(x), cons(tail(x), rem)))
        elif vecp(x):
            return xa_mc_nonfinite_f64_p(xa_mc_push_vec(x, 0, al_len(x), rem))
        else:
            return xa_mc_nonfinite_f64_p(rem)

# Read parsed forms for one file `fpath`, using the SHA-256 content-addressed cache under `mc-dir`.
# !caps: (!fs !exec !try)
def xa_modcache_read_forms_file(mc_dir, comp_fp, fpath):
    raw = read_file(fpath)
    src_h = xa_xif_sha256_hex(raw)
    key = xa_xif_sha256_hex(("ALNMC2-FORMS\n" + (comp_fp + ("\n" + (str(al_len(raw)) + ("\n" + src_h))))))
    cpath = (mc_dir + ("/pf_" + (key + ".mc2")))
    hit = xa_modcache_read(cpath, key)
    if (pairp(hit) and al_eq(head(hit), sym("hit"))):
        return tail(hit)
    else:
        forms = xa_std_parse_lisp(raw)
        if (xa_mc_nonfinite_f64_p([forms]) is None):
            xa_modcache_write(mc_dir, cpath, key, xa_std_format_sexp(forms))
        return forms

# Read and concatenate parsed forms across `paths`, using the content-addressed `mc-dir` cache per file.
# !caps: (!fs !exec !try)
def xa_modcache_read_forms_loop(mc_dir, comp_fp, paths, acc):
    if (paths is None):
        return acc
    else:
        fs = xa_modcache_read_forms_file(mc_dir, comp_fp, head(paths))
        return xa_modcache_read_forms_loop(mc_dir, comp_fp, tail(paths), xa_append_fast(acc, fs))

