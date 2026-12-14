# [Alien pure view (python) | 126 fns, 0 structs | 8 effectful]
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when string `s` is in list `xs`.
def xal_xif_rec_seen_p(s: str, xs) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), s):
        return True
    else:
        return xal_xif_rec_seen_p(s, tail(xs))

# Validates the items of one record form: fields, then an optional `&open [row]` tail, with no duplicate key.
def xal_xif_rec_items_ok_p(items, seen) -> bool:
    if (items is None):
        return True
    elif (not pairp(items)):
        return None
    elif (symbolp(head(items)) and
        (not (head(items) is None)) and
        al_equal(string_downcase(str(head(items))), "&open")):
        return (
            al_bool((tail(items) is None)) or
            (
                pairp(tail(items)) and
                (
                    al_bool((tail(tail(items)) is None)) and
                    (
                        symbolp(head(tail(items))) and
                        (
                            al_bool((not (head(tail(items)) is None))) and
                            (
                                al_bool((not al_eq(head(tail(items)), True))) and
                                (
                                    al_bool((not al_num_eq(al_at(str(head(tail(items))), 0), 33))) and
                                    al_bool((not al_truthy(xal_xif_rec_kw_p(head(tail(items))))))
                                )
                            )
                        )
                    )
                )
            )
        )
    else:
        it = head(items)
        return (
            (
                (
                    (
                        (
                            xal_xif_rec_items_ok_p(tail(items), cons(str(head(it)), seen))
                            if (not al_truthy(xal_xif_rec_seen_p(str(head(it)), seen)))
                            else None
                        )
                        if (al_num_eq(xal_list_len(it), 2) or
                            (al_num_eq(xal_list_len(it), 3) and
                                symbolp(nth(1, it)) and
                                (not (nth(1, it) is None)) and
                                al_equal(string_downcase(str(nth(1, it))), ":opt")))
                        else None
                    )
                    if al_truthy(xal_xif_rec_kw_p(head(it)))
                    else None
                )
                if al_truthy(xal_xif_proper_list_p(it))
                else None
            )
            if pairp(it)
            else None
        )

# Pushes the field types of a (validated) record form's items onto the walk stack, so nested records are checked.
def xal_xif_rec_push_types(items, rem):
    if (not pairp(items)):
        return rem
    elif (pairp(head(items)) and pairp(tail(head(items)))):
        return xal_xif_rec_push_types(tail(items), cons((nth(2, head(items)) if pairp(tail(tail(head(items)))) else nth(1, head(items))), rem))
    else:
        return xal_xif_rec_push_types(tail(items), rem)

# Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name with proper parameter list.
def xal_xif_valid_stub_p(name: str, stub: str) -> bool:
    return xal_xif_valid_stub_ar_p(name, -1, stub)

# S line body "name arity stub": returns (vec name arity stub-text) or nil
def xal_xif_parse_sig(body: str):
    n = al_len(body)
    s1 = string_find(body, " ", 0)
    if (s1 <= 0):
        return None
    else:
        s2 = string_find(body, " ", al_wrap((s1 + 1)))
        if (s2 <= al_wrap((s1 + 1))):
            return None
        elif (not al_truthy(xal_is_int_slice(body, al_wrap((s1 + 1)), s2))):
            return None
        else:
            nm = xal_unesc_slice(body, 0, s1)
            stub = xal_xif_unesc_line(body, al_wrap((s2 + 1)), n)
            if ((nm is None) or (stub is None)):
                return None
            else:
                ar, ok = xal_parse_int_slice(body, al_wrap((s1 + 1)), s2)
                if (al_truthy(ok) and (ar >= 0) and al_truthy(xal_xif_valid_stub_ar_p(nm, ar, stub))):
                    return [nm, ar, stub]
                else:
                    return None

# Parses interface text -> (values (vec trigs metas sigs) err). metas: sexp texts, sigs: (vec name ar stub) in order.
def xal_xif_parse_loop(text: str, pos: int, n: int, seen_t: bool, trigs: XalStrlist, metas: XalStrlist, sigs: XalVeclist):
    if (pos >= n):
        if (not al_truthy(xal_t18_iface_meta_ok_p(metas))):
            return (None, "Malformed interface metadata line")
        elif (not al_truthy(xal_t21_iface_ok_p(metas, sigs))):
            return (None, "cross-unit interface of unit uses Wave-T21 records without the t21 marker")
        else:
            return ([trigs, reverse(metas), reverse(sigs)], None)
    else:
        e = xal_xif_line_end(text, pos, n)
        nxt = al_wrap((e + 1))
        if al_num_eq(e, pos):
            return xal_xif_parse_loop(text, nxt, n, seen_t, trigs, metas, sigs)
        else:
            c = al_at(text, pos)
            if ((al_wrap((e - pos)) > 1) and al_num_eq(al_at(text, al_wrap((pos + 1))), 32)):
                if al_num_eq(c, 84):
                    if al_truthy(seen_t):
                        return (None, "Duplicate interface trigger line")
                    else:
                        ts, terr = xal_xif_split_sp(text, al_wrap((pos + 2)), e, al_wrap((pos + 2)), None)
                        if al_truthy(terr):
                            return (None, terr)
                        else:
                            return xal_xif_parse_loop(text, nxt, n, True, ts, metas, sigs)
                elif al_num_eq(c, 77):
                    m = xal_xif_unesc_line(text, al_wrap((pos + 2)), e)
                    if (al_truthy(m) and al_truthy(xal_xif_valid_meta_p(m))):
                        return xal_xif_parse_loop(text, nxt, n, seen_t, trigs, cons(m, metas), sigs)
                    else:
                        return (None, "Malformed interface metadata line")
                elif al_num_eq(c, 83):
                    sg = xal_xif_parse_sig(al_sub(text, al_wrap((pos + 2)), e))
                    if al_truthy(sg):
                        return xal_xif_parse_loop(text, nxt, n, seen_t, trigs, metas, cons(sg, sigs))
                    else:
                        return (None, "Malformed interface signature line")
                else:
                    return (None, "Unknown interface line")
            elif (al_num_eq(c, 84) and al_num_eq(al_wrap((e - pos)), 1)):
                if al_truthy(seen_t):
                    return (None, "Duplicate interface trigger line")
                else:
                    return xal_xif_parse_loop(text, nxt, n, True, None, metas, sigs)
            else:
                return (None, "Unknown interface line")

# Validate the 'XIF1\n' header and parse a cached module interface into triggers, metas, and typed signatures; the
# W13-C shard (xa-xao-abi-entry-check) vets the interface's `abi-entry` records first.
def xal_xif_parse(text: str):
    if (not al_truthy(string_eq_at(text, 0, "XIF1\n"))):
        return (None, "Invalid interface header")
    elif (not al_truthy(xa_xao_abi_entry_check(text))):
        return (None, "Invalid interface abi-entry record")
    else:
        return xal_xif_parse_loop(text, 5, al_len(text), None, None, None, None)

# Compute the content-addressed cache filename ('xif_<hash>.xif') for a unit's interface file.
def xal_xif_path(cache_dir: str, comp_key: str, h16: str) -> str:
    return xal_path_join(cache_dir, ("xif_" + xal_hash16_multi([comp_key, "xif5", h16]) + ".xif"))

# Check whether a byte is a true parse-lisp delimiter (whitespace 9/10/13/32 or syntax delimiters).
def xal_prescan_delim_p(c: int) -> bool:
    return (
        al_bool(al_num_eq(c, 32)) or
        (
            al_bool(al_num_eq(c, 10)) or
            (
                al_bool(al_num_eq(c, 9)) or
                (
                    al_bool(al_num_eq(c, 13)) or
                    (
                        al_bool(al_num_eq(c, 40)) or
                        (
                            al_bool(al_num_eq(c, 41)) or
                            (
                                al_bool(al_num_eq(c, 59)) or
                                (
                                    al_bool(al_num_eq(c, 34)) or
                                    (al_bool(al_num_eq(c, 39)) or (al_bool(al_num_eq(c, 44)) or al_bool(al_num_eq(c, 96))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Scan end index of an unescaped Lisp atom token starting at i, stopping on true parse-lisp delimiters, escapes, or non-WS control bytes.
def xal_prescan_atom_end(s: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    else:
        c = al_at(s, i)
        if (al_truthy(xal_prescan_delim_p(c)) or (c < 32) or al_num_eq(c, 124) or al_num_eq(c, 92)):
            return i
        else:
            return xal_prescan_atom_end(s, al_wrap((i + 1)), n)

# Test whether a top-level form head keyword requires XIF1 interface extraction.
def xal_iface_head_kw_p(tok: str) -> bool:
    return (
        al_equal(tok, "defmacro") or
        (
            al_equal(tok, "module") or
            (
                al_equal(tok, "struct") or
                (
                    al_equal(tok, "defstruct") or
                    (
                        al_equal(tok, "newtype") or
                        (
                            al_equal(tok, "data") or
                            (
                                al_equal(tok, "trait") or
                                (
                                    al_equal(tok, "impl") or
                                    (al_equal(tok, "type") or (al_equal(tok, "extern-c") or al_equal(tok, "export-c")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Conservatively scan source text to test whether xa-xao-iface could emit any non-empty triggers, metas, or sigs.
def xal_unit_may_have_iface_loop(s: str, i: int, n: int, depth: int, hst: int) -> bool:
    if (i >= n):
        return al_bool((not al_num_eq(depth, 0)))
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 10) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xal_unit_may_have_iface_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, depth, hst)
        elif (c < 32):
            return True
        elif al_num_eq(c, 59):
            nl = bytes_find_byte(s, al_wrap((i + 1)), 10)
            return xal_unit_may_have_iface_loop(s, (n if (nl < 0) else al_wrap((nl + 1))), n, depth, hst)
        elif al_num_eq(c, 34):
            if ((hst >= 1) and (hst <= 4)):
                return True
            else:
                return xal_unit_may_have_iface_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, depth, (0 if (al_num_eq(hst, 5) or al_num_eq(hst, 6)) else hst))
        elif al_num_eq(c, 124):
            if ((hst >= 1) and (hst <= 6)):
                return True
            else:
                res = xal_mac_scan_bar(s, al_wrap((i + 1)), n, 0, True)
                if al_truthy(head(res)):
                    return True
                else:
                    return xal_unit_may_have_iface_loop(s, tail(res), n, depth, 0)
        elif al_num_eq(c, 92):
            if ((hst >= 1) and (hst <= 6)):
                return True
            else:
                return xal_unit_may_have_iface_loop(s, bytes_scan_atom(s, al_wrap((i + 1))), n, depth, 0)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96) or al_num_eq(c, 44)):
            if ((hst >= 1) and (hst <= 4)):
                return True
            else:
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, depth, 0)
        elif (al_num_eq(c, 35) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 40)):
            if ((hst >= 1) and (hst <= 4)):
                return True
            else:
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, depth, 0)
        elif al_num_eq(c, 40):
            if al_num_eq(depth, 0):
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, 1, 1)
            elif al_num_eq(hst, 1):
                return True
            elif al_num_eq(hst, 2):
                return True
            elif al_num_eq(hst, 3):
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 4)
            elif al_num_eq(hst, 4):
                return True
            elif al_num_eq(hst, 5):
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 6)
            else:
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 0)
        elif al_num_eq(c, 41):
            if (depth <= 0):
                return True
            elif (al_num_eq(depth, 2) and al_num_eq(hst, 4)):
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, 1, 5)
            elif al_num_eq(depth, 1):
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, 0, 0)
            else:
                return xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), 0)
        else:
            e = bytes_scan_atom(s, al_wrap((i + 1)))
            if ((al_num_eq(c, 100) or al_num_eq(c, 68)) and al_truthy(xal_mac_match_at_p(s, i, n))):
                return True
            elif (al_num_eq(al_wrap((e - i)), 6) and
                (al_num_eq(c, 118) or al_num_eq(c, 86)) and
                al_equal(string_downcase(al_sub(s, i, e)), "values")):
                return True
            elif al_num_eq(hst, 1):
                tok = string_downcase(al_sub(s, i, e))
                if al_truthy(xal_iface_head_kw_p(tok)):
                    return True
                elif (al_equal(tok, "def") or al_equal(tok, "defun")):
                    return xal_unit_may_have_iface_loop(s, e, n, depth, 2)
                else:
                    return xal_unit_may_have_iface_loop(s, e, n, depth, 0)
            elif al_num_eq(hst, 2):
                return xal_unit_may_have_iface_loop(s, e, n, depth, 3)
            elif al_num_eq(hst, 3):
                if al_equal(string_downcase(al_sub(s, i, e)), "nil"):
                    return xal_unit_may_have_iface_loop(s, e, n, depth, 5)
                else:
                    return True
            elif al_num_eq(hst, 4):
                if al_num_eq(c, 33):
                    return True
                else:
                    return xal_unit_may_have_iface_loop(s, e, n, depth, 4)
            elif al_num_eq(hst, 5):
                if ((al_num_eq(al_wrap((e - i)), 2) and
                        al_num_eq(c, 45) and
                        al_num_eq(al_at(s, al_wrap((i + 1))), 62)) or
                    (al_num_eq(c, 33) and (al_wrap((e - i)) >= 2))):
                    return True
                else:
                    return xal_unit_may_have_iface_loop(s, e, n, depth, 0)
            elif al_num_eq(hst, 6):
                if (al_num_eq(c, 33) and (al_wrap((e - i)) >= 2)):
                    return True
                else:
                    return xal_unit_may_have_iface_loop(s, e, n, depth, 0)
            else:
                return xal_unit_may_have_iface_loop(s, e, n, depth, 0)

# Conservative fast check deciding whether a unit's source may have a non-empty XIF1 interface.
def xal_unit_may_have_iface_p(src) -> bool:
    if (src is None):
        return True
    else:
        n = al_len(src)
        return xal_unit_may_have_iface_loop(src, xal_skip_shebang(src, n), n, 0, 0)

# Append a length-prefixed token onto the XIF header fingerprint accumulator.
def xal_xif_push_tok(acc, tok):
    return cons(tok, cons(bytes_u32(al_len(tok)), acc))

# Advance the interface header state at a list opener.
# local
def xal_iface_hdr_open(s: str, i: int, n: int, depth: int, bdepth: int, mode: int, may_if: bool, acc: list[str]):
    if al_num_eq(depth, bdepth):
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 1, may_if, acc)
    elif (al_num_eq(mode, 1) or al_num_eq(mode, 3) or al_num_eq(mode, 12) or al_num_eq(mode, 13)):
        return (None, True)
    elif al_num_eq(mode, 4):
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 12, True, xal_xif_push_tok(acc, "("))
    elif al_num_eq(mode, 2):
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 2, may_if, xal_xif_push_tok(acc, "("))
    elif al_num_eq(mode, 5):
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 6, may_if, xal_xif_push_tok(acc, "("))
    elif al_num_eq(mode, 6):
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 6, True, xal_xif_push_tok(acc, "("))
    elif (al_num_eq(mode, 7) or al_num_eq(mode, 10)):
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 11, may_if, acc)
    elif (al_num_eq(mode, 8) or al_num_eq(mode, 9)):
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 9, True, xal_xif_push_tok(acc, "("))
    else:
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 0, may_if, acc)

# Close a list and finalize completed module, type or capability header tokens.
# local
def xal_iface_hdr_close(s: str, i: int, n: int, depth: int, bdepth: int, mode: int, may_if: bool, acc: list[str]):
    if (depth <= 0):
        return (None, True)
    elif (al_num_eq(depth, 1) and al_num_eq(bdepth, 1)):
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, 0, 0, 0, may_if, xal_xif_push_tok(acc, ")mod"))
    elif (al_num_eq(mode, 1) or
        al_num_eq(mode, 3) or
        al_num_eq(mode, 4) or
        al_num_eq(mode, 5) or
        al_num_eq(mode, 8)):
        return (None, True)
    elif al_num_eq(mode, 12):
        nd = al_wrap((depth - 1))
        if al_num_eq(nd, al_wrap((bdepth + 1))):
            return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 5, True, xal_xif_push_tok(acc, ")"))
        else:
            return (None, True)
    elif al_num_eq(mode, 13):
        nd = al_wrap((depth - 1))
        if al_num_eq(nd, al_wrap((bdepth + 1))):
            return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 0, True, xal_xif_push_tok(acc, ")!cap"))
        else:
            return (None, True)
    elif al_num_eq(mode, 2):
        nd = al_wrap((depth - 1))
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, (0 if al_num_eq(nd, bdepth) else 2), may_if, xal_xif_push_tok(acc, ")"))
    elif al_num_eq(mode, 6):
        nd = al_wrap((depth - 1))
        if al_num_eq(nd, al_wrap((bdepth + 1))):
            return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 7, may_if, xal_xif_push_tok(acc, ")"))
        else:
            return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 6, may_if, xal_xif_push_tok(acc, ")"))
    elif al_num_eq(mode, 9):
        nd = al_wrap((depth - 1))
        if al_num_eq(nd, al_wrap((bdepth + 1))):
            return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 10, may_if, xal_xif_push_tok(acc, ")"))
        else:
            return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 9, may_if, xal_xif_push_tok(acc, ")"))
    else:
        return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), bdepth, 0, may_if, acc)

# Record interface-relevant atoms, or give up the fast key when a token needs the full reader.
# local
def xal_iface_hdr_atom(s: str, i: int, n: int, depth: int, bdepth: int, mode: int, may_if: bool, acc: list[str], c: int):
    e = xal_prescan_atom_end(s, i, n)
    if ((e < n) and
        (al_num_eq(al_at(s, e), 124) or
            al_num_eq(al_at(s, e), 92) or
            ((al_at(s, e) < 32) and
                (not (al_num_eq(al_at(s, e), 9) or al_num_eq(al_at(s, e), 10) or al_num_eq(al_at(s, e), 13)))))):
        return (None, True)
    elif ((al_num_eq(c, 100) or al_num_eq(c, 68)) and al_truthy(xal_mac_match_at_p(s, i, n))):
        return (None, True)
    elif (al_num_eq(al_wrap((e - i)), 6) and
        (al_num_eq(c, 118) or al_num_eq(c, 86)) and
        al_equal(string_downcase(al_sub(s, i, e)), "values")):
        return (None, True)
    elif al_num_eq(depth, bdepth):
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
    elif al_num_eq(mode, 1):
        tok = string_downcase(al_sub(s, i, e))
        if al_equal(tok, "defmacro"):
            return (None, True)
        elif (al_equal(tok, "struct") or
            al_equal(tok, "defstruct") or
            al_equal(tok, "newtype") or
            al_equal(tok, "data") or
            al_equal(tok, "type") or
            al_equal(tok, "export") or
            al_equal(tok, "import") or
            al_equal(tok, "extern-c") or
            al_equal(tok, "export-c") or
            al_equal(tok, "trait") or
            al_equal(tok, "impl")):
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 2, True, xal_xif_push_tok(xal_xif_push_tok(acc, "("), tok))
        elif al_equal(tok, "module"):
            if (bdepth > 0):
                return (None, True)
            else:
                return xal_iface_hdr_loop(s, e, n, depth, bdepth, 3, True, xal_xif_push_tok(xal_xif_push_tok(acc, "("), tok))
        elif (al_equal(tok, "def") or al_equal(tok, "defun")):
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 4, may_if, xal_xif_push_tok(xal_xif_push_tok(acc, "("), "def"))
        else:
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
    elif al_num_eq(mode, 2):
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 2, may_if, xal_xif_push_tok(acc, string_downcase(al_sub(s, i, e))))
    elif al_num_eq(mode, 3):
        return xal_iface_hdr_loop(s, e, n, depth, 1, 0, True, xal_xif_push_tok(acc, string_downcase(al_sub(s, i, e))))
    elif al_num_eq(mode, 4):
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 5, may_if, xal_xif_push_tok(acc, string_downcase(al_sub(s, i, e))))
    elif al_num_eq(mode, 5):
        tok = string_downcase(al_sub(s, i, e))
        if al_equal(tok, "nil"):
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 7, may_if, xal_xif_push_tok(acc, "nil"))
        else:
            return (None, True)
    elif al_num_eq(mode, 6):
        ptok = string_downcase(al_sub(s, i, e))
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 6, (may_if if al_truthy(may_if) else (al_bool(al_num_eq(c, 33)) or al_equal(ptok, "&rest"))), xal_xif_push_tok(acc, ptok))
    elif al_num_eq(mode, 7):
        if (al_num_eq(al_wrap((e - i)), 2) and
            al_num_eq(c, 45) and
            al_num_eq(al_at(s, al_wrap((i + 1))), 62)):
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 8, True, xal_xif_push_tok(acc, "->"))
        elif (al_num_eq(c, 33) and (al_wrap((e - i)) >= 2)):
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, True, xal_xif_push_tok(acc, ("!cap:" + string_downcase(al_sub(s, i, e)))))
        else:
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
    elif al_num_eq(mode, 8):
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 10, True, xal_xif_push_tok(acc, string_downcase(al_sub(s, i, e))))
    elif al_num_eq(mode, 9):
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 9, True, xal_xif_push_tok(acc, string_downcase(al_sub(s, i, e))))
    elif al_num_eq(mode, 10):
        if (al_num_eq(c, 33) and (al_wrap((e - i)) >= 2)):
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, True, xal_xif_push_tok(acc, ("!cap:" + string_downcase(al_sub(s, i, e)))))
        else:
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
    elif al_num_eq(mode, 11):
        if (al_num_eq(c, 33) and (al_wrap((e - i)) >= 2)):
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 13, True, xal_xif_push_tok(xal_xif_push_tok(acc, "(!cap"), string_downcase(al_sub(s, i, e))))
        else:
            return xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
    elif al_num_eq(mode, 12):
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 12, True, xal_xif_push_tok(acc, string_downcase(al_sub(s, i, e))))
    elif al_num_eq(mode, 13):
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 13, True, xal_xif_push_tok(acc, string_downcase(al_sub(s, i, e))))
    else:
        return xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)

# Single-pass conservative scanner hashing only XIF-relevant forms (struct/defstruct/data/type/module/export/import + def/defun headers & caps),
# skipping function bodies and comments while failing closed to full-h16 on defmacro, |...|, escapes, control bytes, or unusual syntax.
# A bare `&rest` parameter marker counts as interface, even with no typed parameter and no return type: the
# marker is what tells a dependent unit to pack its call sites, so a unit that gains or loses one must
# produce a different header key instead of being written off as interface-free.
# Modes: 0=skip body, 1=form head at bdepth+1, 2=record full decl form, 3=module name, 4=def header start, 5=def params start,
# 6=def params body, 7=after def params (expect -> or !cap or skip), 8=return-type start, 9=return-type list body,
# 10=after return-type (expect !cap or skip), 11=tentative cap list start, 12=generic def header body, 13=cap list body.
def xal_iface_hdr_loop(s, i, n, depth, bdepth, mode, may_if, acc):
    if (i >= n):
        if (al_num_eq(depth, 0) and al_num_eq(bdepth, 0)):
            return ((xal_hash16(bytes_concat(reverse(acc))) if al_truthy(may_if) else ""), may_if)
        else:
            return (None, True)
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 10) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xal_iface_hdr_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, depth, bdepth, mode, may_if, acc)
        elif (c < 32):
            return (None, True)
        elif al_num_eq(c, 59):
            nl = bytes_find_byte(s, al_wrap((i + 1)), 10)
            return xal_iface_hdr_loop(s, (n if (nl < 0) else al_wrap((nl + 1))), n, depth, bdepth, mode, may_if, acc)
        elif (al_num_eq(c, 124) or al_num_eq(c, 92)):
            return (None, True)
        elif al_num_eq(c, 34):
            ni = xal_mac_skip_str(s, al_wrap((i + 1)), n)
            if al_num_eq(depth, bdepth):
                return (None, True)
            elif (al_num_eq(mode, 1) or
                al_num_eq(mode, 3) or
                al_num_eq(mode, 4) or
                al_num_eq(mode, 5) or
                al_num_eq(mode, 12) or
                al_num_eq(mode, 13)):
                return (None, True)
            elif (al_num_eq(mode, 2) or al_num_eq(mode, 6) or al_num_eq(mode, 9)):
                return xal_iface_hdr_loop(s, ni, n, depth, bdepth, mode, may_if, xal_xif_push_tok(acc, al_sub(s, i, ni)))
            elif al_num_eq(mode, 8):
                return xal_iface_hdr_loop(s, ni, n, depth, bdepth, 10, True, xal_xif_push_tok(acc, al_sub(s, i, ni)))
            else:
                return xal_iface_hdr_loop(s, ni, n, depth, bdepth, 0, may_if, acc)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96) or al_num_eq(c, 44)):
            if al_num_eq(depth, bdepth):
                return (None, True)
            elif (al_num_eq(mode, 1) or
                al_num_eq(mode, 3) or
                al_num_eq(mode, 4) or
                al_num_eq(mode, 5) or
                al_num_eq(mode, 8) or
                al_num_eq(mode, 12) or
                al_num_eq(mode, 13)):
                return (None, True)
            elif (al_num_eq(mode, 2) or al_num_eq(mode, 6) or al_num_eq(mode, 9)):
                ni = (
                    al_wrap((i + 2))
                    if (al_num_eq(c, 44) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 64))
                    else al_wrap((i + 1))
                )
                return xal_iface_hdr_loop(s, ni, n, depth, bdepth, mode, may_if, xal_xif_push_tok(acc, al_sub(s, i, ni)))
            else:
                return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, depth, bdepth, 0, may_if, acc)
        elif (al_num_eq(c, 35) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 40)):
            if (al_num_eq(depth, bdepth) or
                al_num_eq(mode, 1) or
                al_num_eq(mode, 2) or
                al_num_eq(mode, 3) or
                al_num_eq(mode, 4) or
                al_num_eq(mode, 5) or
                al_num_eq(mode, 6) or
                al_num_eq(mode, 8) or
                al_num_eq(mode, 9) or
                al_num_eq(mode, 12) or
                al_num_eq(mode, 13)):
                return (None, True)
            else:
                return xal_iface_hdr_loop(s, al_wrap((i + 1)), n, depth, bdepth, 0, may_if, acc)
        elif al_num_eq(c, 40):
            return xal_iface_hdr_open(s, i, n, depth, bdepth, mode, may_if, acc)
        elif al_num_eq(c, 41):
            return xal_iface_hdr_close(s, i, n, depth, bdepth, mode, may_if, acc)
        else:
            return xal_iface_hdr_atom(s, i, n, depth, bdepth, mode, may_if, acc, c)

# Compute a conservative XIF1 header cache key (falling back to full-h16 on defmacro/escapes) plus may-have-iface flag.
def xal_iface_header_key(src, full_h16):
    if (src is None):
        return (full_h16, True)
    else:
        n = al_len(src)
        hdr_h16, may_if = xal_iface_hdr_loop(src, xal_skip_shebang(src, n), n, 0, 0, 0, None, None)
        if (not al_truthy(may_if)):
            return ("", None)
        elif (hdr_h16 is None):
            return (full_h16, True)
        else:
            return (hdr_h16, True)

# Probe HMAC-authenticated .xif interface files (using header-key to skip body-only edits and keeping hit bytes) and enqueue 'iface' jobs for misses.
# !caps: (!fs-ro !try)
def xal_xif_collect_loop_with(orig_paths, paths, hashes, sizes, idx, comp_key, cache_dir, compiler_bin, secret, src_map, jobs_rev, out_rev):
    if (paths is None):
        return (reverse(jobs_rev), reverse(out_rev))
    else:
        p = head(paths)
        h16 = head(hashes)
        cached_src = (src_map.get(idx) if al_truthy(src_map) else None)
        src = (cached_src if al_truthy(cached_src) else xal_read_matching_source(p, h16))
        xif_key, may_if = xal_iface_header_key(src, h16)
        if ((not (src is None)) and (not al_truthy(may_if))):
            return xal_xif_collect_loop_with(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1)), comp_key, cache_dir, compiler_bin, secret, src_map, jobs_rev, cons(None, out_rev))
        else:
            xp = xal_xif_path(cache_dir, comp_key, xif_key)
            txt = xal_read_authentic(secret, xp)
            if al_truthy(txt):
                return xal_xif_collect_loop_with(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1)), comp_key, cache_dir, compiler_bin, secret, src_map, jobs_rev, cons(cons(sym("hit"), txt), out_rev))
            else:
                job = [
                    sym("iface"),
                    compiler_bin,
                    p,
                    None,
                    [cache_dir, idx, h16, head(orig_paths)],
                    xp,
                    head(sizes),
                    secret
                ]
                return xal_xif_collect_loop_with(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1)), comp_key, cache_dir, compiler_bin, secret, src_map, cons(job, jobs_rev), cons(cons(sym("miss"), xp), out_rev))

# Authenticate and parse every unit's .xif interface file (reusing already-authenticated hit bytes) into an index->interface map.
# !caps: (!fs-ro !try)
def xal_xif_load_all(xps, secret, idx, acc):
    if (xps is None):
        return (acc, None)
    else:
        xp = head(xps)
        if (xp is None):
            return xal_xif_load_all(tail(xps), secret, al_wrap((idx + 1)), map_put(acc, idx, [None, None, None]))
        elif (pairp(xp) and al_eq(head(xp), sym("hit"))):
            rec, perr = xal_xif_parse(tail(xp))
            if al_truthy(perr):
                return (None, (perr + ": cached interface"))
            else:
                return xal_xif_load_all(tail(xps), secret, al_wrap((idx + 1)), map_put(acc, idx, rec))
        else:
            path = (tail(xp) if pairp(xp) else xp)
            txt = xal_read_authentic(secret, path)
            if (txt is None):
                return (None, ("Cannot read module interface: " + path))
            else:
                rec, perr = xal_xif_parse(txt)
                if al_truthy(perr):
                    return (None, (perr + ": " + path))
                else:
                    return xal_xif_load_all(tail(xps), secret, al_wrap((idx + 1)), map_put(acc, idx, rec))

# Test whether `s` occurs in a list of strings (used to skip a generic struct/data's own type parameters).
def xal_xif_str_in_list(s: str, xs) -> bool:
    if (not pairp(xs)):
        return None
    elif (stringp(head(xs)) and al_equal(s, head(xs))):
        return True
    else:
        return xal_xif_str_in_list(s, tail(xs))

# Test whether trigger owner list `idxs` includes any sibling unit index other than `self`.
def xal_xif_has_sib_idx(idxs: XalIntlist, self: int) -> bool:
    if (idxs is None):
        return None
    elif (not al_num_eq(head(idxs), self)):
        return True
    else:
        return xal_xif_has_sib_idx(tail(idxs), self)

# Test whether any non-type-parameter symbol in `syms` triggers a sibling unit's metas in `tmap`.
def xal_xif_syms_hit_sib(syms: XalStrlist, tparams, self: int, tmap: dict[str, XalIntlist]) -> bool:
    if (syms is None):
        return None
    else:
        tok = head(syms)
        if ((not al_truthy(xal_xif_str_in_list(tok, tparams))) and
            al_truthy(xal_xif_has_sib_idx(xal_xif_trig_idxs(tok, tmap), self))):
            return True
        else:
            return xal_xif_syms_hit_sib(tail(syms), tparams, self, tmap)

# Find the byte index of the last `/` in `s` (or -1 when absent) to derive generated constructor names.
def xal_xif_last_slash(s: str, i: int, n: int, last: int) -> int:
    if (i >= n):
        return last
    else:
        return xal_xif_last_slash(s, al_wrap((i + 1)), n, (i if al_num_eq(al_at(s, i), 47) else last))

# Derive the generated constructor name (`make-<s>` or `<mod>/make-<s>`) for struct name `nstr`.
def xal_xif_struct_ctor_name(nstr: str) -> str:
    sl = xal_xif_last_slash(nstr, 0, al_len(nstr), -1)
    if (sl < 0):
        return ("make-" + nstr)
    else:
        return (al_sub(nstr, 0, al_wrap((sl + 1))) + "make-" + al_sub(nstr, al_wrap((sl + 1)), al_len(nstr)))

# Find the 2-arity constructor stub text for `ctor` in a unit's parsed XIF1 `S` records, or nil.
def xal_xif_find_ctor2_stub(sigs: XalVeclist, ctor: str):
    if (sigs is None):
        return None
    else:
        sg = head(sigs)
        if (al_equal(al_at(sg, 0), ctor) and al_num_eq(al_at(sg, 1), 2)):
            return al_at(sg, 2)
        else:
            return xal_xif_find_ctor2_stub(tail(sigs), ctor)

# Detect a 1-field struct `(struct S (x T))` that phase 1 misparsed as 2 untyped fields because `T` is a sibling type:
# its generated 2-arg constructor stub `(def make-s (x t) ...)` carries the candidate type name `t` as its 2nd param.
def xal_xif_one_field_hit_sib(nstr: str, sigs: XalVeclist, tparams, self: int, tmap: dict[str, XalIntlist]) -> bool:
    stub = xal_xif_find_ctor2_stub(sigs, xal_xif_struct_ctor_name(nstr))
    if (stub is None):
        return None
    else:
        r = try_parse_lisp(stub)
        if (not al_eq(al_at(r, 0), sym("ok"))):
            return None
        else:
            fs = al_at(r, 1)
            f = (head(fs) if pairp(fs) else None)
            ps = (nth(2, f) if (pairp(f) and pairp(tail(f)) and pairp(tail(tail(f)))) else None)
            p2 = (head(tail(ps)) if (pairp(ps) and pairp(tail(ps))) else None)
            if (symbolp(p2) and (not (p2 is None))):
                tok = string_downcase(str(p2))
                return (
                    xal_xif_has_sib_idx(xal_xif_trig_idxs(tok, tmap), self)
                    if (not al_truthy(xal_xif_str_in_list(tok, tparams)))
                    else None
                )
            else:
                return None

# Test whether one `__xa_struct_meta` or `__xa_data_meta` string references any sibling meta trigger in `tmap`.
def xal_xif_sd_meta_needs_p(m: str, sigs: XalVeclist, self: int, tmap: dict[str, XalIntlist]) -> bool:
    if al_truthy(string_eq_at(m, 0, "(__xa_struct_meta")):
        r = try_parse_lisp(m)
        if (not al_eq(al_at(r, 0), sym("ok"))):
            return True
        else:
            fs = al_at(r, 1)
            f = (head(fs) if pairp(fs) else None)
            nstr = (nth(1, f) if (pairp(f) and pairp(tail(f)) and stringp(nth(1, f))) else "")
            nf = (nth(2, f) if (pairp(f) and pairp(tail(tail(f))) and numberp(nth(2, f))) else 0)
            ftypes = (nth(3, f) if (pairp(f) and pairp(tail(tail(tail(f))))) else None)
            rawftypes = (nth(5, f) if (pairp(f) and pairp(tail(tail(tail(tail(tail(f))))))) else None)
            tparams = (nth(6, f) if (pairp(f) and pairp(tail(tail(tail(tail(tail(tail(f)))))))) else None)
            if al_truthy(xal_xif_syms_hit_sib(xal_xif_syms_loop([rawftypes], None), tparams, self, tmap)):
                return True
            else:
                return (
                    (
                        (
                            xal_xif_one_field_hit_sib(nstr, sigs, tparams, self, tmap)
                            if al_equal(rawftypes, [0, 0])
                            else None
                        )
                        if al_equal(ftypes, [0, 0])
                        else None
                    )
                    if al_num_eq(nf, 2)
                    else None
                )
    elif al_truthy(string_eq_at(m, 0, "(__xa_data_meta")):
        r = try_parse_lisp(m)
        if (not al_eq(al_at(r, 0), sym("ok"))):
            return True
        else:
            fs = al_at(r, 1)
            f = (head(fs) if pairp(fs) else None)
            tparams = (nth(5, f) if (pairp(f) and pairp(tail(tail(tail(tail(tail(f))))))) else None)
            rawvars = (nth(6, f) if (pairp(f) and pairp(tail(tail(tail(tail(tail(tail(f)))))))) else None)
            return xal_xif_syms_hit_sib(xal_xif_syms_loop([rawvars], None), tparams, self, tmap)
    else:
        return None

# Scan a unit's phase-1 metas to decide whether any own struct/data meta depends on a sibling meta trigger.
def xal_xif_sd_needs_refine_loop(metas: XalStrlist, sigs: XalVeclist, self: int, tmap: dict[str, XalIntlist]) -> bool:
    if (metas is None):
        return None
    elif al_truthy(xal_xif_sd_meta_needs_p(head(metas), sigs, self, tmap)):
        return True
    else:
        return xal_xif_sd_needs_refine_loop(tail(metas), sigs, self, tmap)

# Gate interface phase 2: true only when unit `self` defines a struct/data whose field types mention a sibling trigger.
def xal_xif_sd_needs_refine_p(self: int, rec: list[Any], ictx: list[Any]) -> bool:
    return xal_xif_sd_needs_refine_loop(al_at(rec, 1), al_at(rec, 2), self, al_at(ictx, 1))

# Polynomial ADT name hash mod 100000 seeded with 7, mirroring the compiler's xa-data-str-hash over the name bytes.
def xal_dbase_hash(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        return xal_dbase_hash(s, al_wrap((i + 1)), n, (al_wrap((al_wrap((acc * 31)) + al_at(s, i))) % 100000))

# First free 64-tag slot base at or after hash slot `h` (wrapping), mirroring xa-data-alloc-base-loop; -1 if exhausted.
def xal_dbase_alloc(h: int, cnt: int, taken: XalIdxset) -> int:
    if (cnt >= 100000):
        return -1
    else:
        base = al_wrap((1000 + al_wrap((h * 64))))
        if (base in taken):
            return xal_dbase_alloc((al_wrap((h + 1)) % 100000), al_wrap((cnt + 1)), taken)
        else:
            return base

# (name . base) of an XIF1 `__xa_data_meta` or private `__xa_data_base` metadata text, or nil for any other meta.
def xal_dbase_meta_nb(m: str):
    if (not (al_truthy(string_eq_at(m, 0, "(__xa_data_meta")) or
        al_truthy(string_eq_at(m, 0, "(__xa_data_base")))):
        return None
    else:
        r = try_parse_lisp(m)
        if (not al_eq(al_at(r, 0), sym("ok"))):
            return None
        else:
            fs = al_at(r, 1)
            f = (head(fs) if pairp(fs) else None)
            if (pairp(f) and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                stringp(nth(1, f)) and
                numberp(nth(2, f))):
                return cons(nth(1, f), nth(2, f))
            else:
                return None

# Allocate one unit's data metas (declaration order) against the bases already taken; returns
# (vec taken pin-items-rev mismatch) where mismatch is true when any allocated base differs from the interface's.
def xal_dbase_unit(metas: XalStrlist, taken: XalIdxset, items: XalStrlist, mismatch: bool) -> list[Any]:
    if (metas is None):
        return [taken, items, mismatch]
    else:
        nb = xal_dbase_meta_nb(head(metas))
        if (nb is None):
            return xal_dbase_unit(tail(metas), taken, items, mismatch)
        else:
            nm = string_downcase(head(nb))
            cb = xal_dbase_alloc(xal_dbase_hash(nm, 0, al_len(nm), 7), 0, taken)
            return xal_dbase_unit(tail(metas), map_put(taken, cb, True), cons(("(xif-meta (__xa_data_base " + format_sexp(nm) + " " + str(cb) + "))"), items), (mismatch if al_truthy(mismatch) else al_bool((not al_equal(cb, tail(nb))))))

# Replay the whole-program tag-base allocation over units 0..n-1 in manifest order; a unit whose isolated interface
# bases differ gets pins for ALL its data types.
def xal_dbase_pins_loop(i: int, n: int, imap: XalIdxvecmap, taken: XalIdxset, pins: XalIdxstrmap) -> XalIdxstrmap:
    if (i >= n):
        return pins
    else:
        rec = imap.get(i)
        r = xal_dbase_unit((None if (rec is None) else al_at(rec, 1)), taken, None, None)
        return xal_dbase_pins_loop(al_wrap((i + 1)), n, imap, al_at(r, 0), (map_put(pins, i, string_join(reverse(al_at(r, 1)), " ")) if al_truthy(al_at(r, 2)) else pins))

# Unit index -> space-joined `(xif-meta (__xa_data_base ...))` pin items for every unit whose phase-1 interface bases
# are not the whole-program ones (empty map in the common no-collision case).
def xal_dbase_pins(imap: XalIdxvecmap, n: int) -> XalIdxstrmap:
    return xal_dbase_pins_loop(0, n, imap, {}, {})

# Splice pin items into a "(item ...)\n" interface item list (creating the list when it is empty).
def xal_xif_items_with_pins(txt: str, pin: str) -> str:
    if al_num_eq(al_len(pin), 0):
        return txt
    elif al_num_eq(al_len(txt), 0):
        return ("(" + pin + ")\n")
    else:
        return (al_sub(txt, 0, al_wrap((al_len(txt) - 2))) + " " + pin + ")\n")

# Interface context extended with the unit index -> pin items map (slot 5) for object compiles.
def xal_xif_with_pins(ictx: list[Any], pins: XalIdxstrmap) -> list[Any]:
    return [
        al_at(ictx, 0),
        al_at(ictx, 1),
        al_at(ictx, 2),
        al_at(ictx, 3),
        al_at(ictx, 4),
        pins,
        al_vec_get_or(ictx, 6, None)
    ]

# Pin items of unit `idx` from an interface context ("" when the context carries none).
def xal_xif_pin_for(ictx: list[Any], idx: int) -> str:
    pm = al_vec_get_or(ictx, 5, None)
    if (pm is None):
        return ""
    else:
        return al_map_get_or(pm, idx, "")

# Plan one interface re-derivation round. Mode 'pin re-derives every pinned unit from its pins alone (its isolated
# phase-1 interface with whole-program ADT tag bases, never sibling metas); mode 'rest re-derives every unit whose
# struct/data metas reference a sibling trigger or that imports sibling modules and publishes an interface, skipping
# units whose effective item string is unchanged from `prev-items`. Returns (values jobs plan next-prev-items).
# !caps: (!fs-ro !try)
def xal_xif_refine_plan(idx, mode, pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, jobs, plan):
    if (paths is None):
        return (reverse(jobs), reverse(plan), prev_items)
    else:
        rec = imap.get(idx)
        sum_2 = head(sums)
        pin = al_map_get_or(pins, idx, "")
        has_iface = (
            (al_bool((not (al_at(rec, 1) is None))) or al_bool((not (al_at(rec, 2) is None))))
            if al_truthy(rec)
            else None
        )
        needs_sib = (
            (
                al_or(
                    xal_xif_sd_needs_refine_p(idx, rec, ictx),
                    lambda: al_or(
                        xal_t21a_needs_refine_p(idx, rec, ictx),
                        lambda: al_or(
                            (al_bool((al_len(al_at(sum_2, 6)) > 0)) if al_truthy(has_iface) else None),
                            lambda: xal_xif_tgen_retry_p(al_at(rec, 1))
                        )
                    )
                )
                if al_truthy(rec)
                else None
            )
            if (not al_eq(mode, sym("pin")))
            else None
        )
        sib = (
            xal_xif_meta_text_refine(idx, al_at(sum_2, 5), al_at(sum_2, 10), al_at(sum_2, 6), ictx)
            if al_truthy(needs_sib)
            else ""
        )
        items = (xal_xif_items_with_pins("", pin) if al_eq(mode, sym("pin")) else ("" if al_num_eq(al_len(sib), 0) else xal_xif_items_with_pins(sib, pin)))
        unchanged = (
            al_bool((not al_eq(mode, sym("pin")))) and
            (al_bool((al_len(items) > 0)) and al_equal(al_map_get_or(prev_items, idx, ""), items))
        )
        if (al_num_eq(al_len(items), 0) or al_truthy(unchanged)):
            return xal_xif_refine_plan(al_wrap((idx + 1)), mode, pins, imap, ictx, tail(sums), tail(orig_paths), tail(paths), tail(hashes), tail(sizes), comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, jobs, plan)
        else:
            p = head(paths)
            h16 = head(hashes)
            cached_src = (src_map.get(idx) if al_truthy(src_map) else None)
            src = (cached_src if al_truthy(cached_src) else xal_read_matching_source(p, h16))
            nprev = (prev_items if al_eq(mode, sym("pin")) else map_put(prev_items, idx, items))
            hkey, _may = xal_iface_header_key(src, h16)
            xp = xal_xif_path(cache_dir, comp_key, xal_hash16_multi(["xifr3", hkey, items]))
            txt = xal_read_authentic(secret, xp)
            if al_truthy(txt):
                return xal_xif_refine_plan(al_wrap((idx + 1)), mode, pins, imap, ictx, tail(sums), tail(orig_paths), tail(paths), tail(hashes), tail(sizes), comp_key, cache_dir, compiler_bin, secret, src_map, nprev, jobs, cons(cons(idx, cons(sym("hit"), txt)), plan))
            else:
                return xal_xif_refine_plan(al_wrap((idx + 1)), mode, pins, imap, ictx, tail(sums), tail(orig_paths), tail(paths), tail(hashes), tail(sizes), comp_key, cache_dir, compiler_bin, secret, src_map, nprev, cons(
                    [
                        sym("iface"),
                        compiler_bin,
                        p,
                        items,
                        [cache_dir, idx, h16, head(orig_paths)],
                        xp,
                        head(sizes),
                        secret
                    ],
                    jobs
                ), cons(cons(idx, cons(sym("miss"), xp)), plan))

# Whether a unit's interface carries the Wave-T14 `(__xa_tgen_retry)` marker: its templates could not expand without
# sibling metas, so its interface is re-derived with them like any other sibling-dependent unit.
def xal_xif_tgen_retry_p(metas: XalStrlist) -> bool:
    if (metas is None):
        return None
    elif al_truthy(string_eq_at(head(metas), 0, "(__xa_tgen_retry")):
        return True
    else:
        return xal_xif_tgen_retry_p(tail(metas))

# Parse every planned refined interface (authenticating misses just written) into the index->interface map,
# tracking whether any unit's parsed interface changed.
# !caps: (!fs-ro !try)
def xal_xif_refine_load(plan, imap, secret, changed):
    if (plan is None):
        return (imap, None, changed)
    else:
        idx = head(head(plan))
        ent = tail(head(plan))
        txt = (tail(ent) if al_eq(head(ent), sym("hit")) else xal_read_authentic(secret, tail(ent)))
        if (txt is None):
            return (None, ("Cannot read refined module interface: " + tail(ent)), None)
        else:
            rec, perr = xal_xif_parse(txt)
            if al_truthy(perr):
                return (None, (perr + ": refined interface"), None)
            else:
                old = imap.get(idx)
                return xal_xif_refine_load(tail(plan), map_put(imap, idx, rec), secret, (changed if al_truthy(changed) else al_bool((not al_equal(old, rec)))))

# Run one planned interface re-derivation round (`mode` 'pin or 'rest) and load its interfaces into `imap`.
# !caps: (!io !fs !exec !actors !try)
def xal_xif_refine_round(mode, pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, nw):
    jobs, plan, nprev = xal_xif_refine_plan(0, mode, pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, None, None)
    if (plan is None):
        return (imap, None, None, nprev)
    else:
        jerr = xal_run_compile_jobs(jobs, nw)
        if al_truthy(jerr):
            return (None, jerr, None, nprev)
        else:
            imap2, lerr, changed = xal_xif_refine_load(plan, imap, secret, None)
            return (imap2, lerr, changed, nprev)

# Fixed-point sibling-interface refinement loop converging multi-hop cross-unit imports and alias chains; fails closed if max-rounds is reached while still changing.
# !caps: (!io !fs !exec !actors !try)
def xal_xif_refine_fp(round, max_rounds, pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, nw):
    if (round >= max_rounds):
        return (None, ("Link error: XIF1 interface refinement did not converge within " + str(max_rounds) + " rounds"))
    else:
        imap1, err, changed, nprev = xal_xif_refine_round(sym("rest"), pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, nw)
        if al_truthy(err):
            return (None, err)
        elif (not al_truthy(changed)):
            return (imap1, None)
        else:
            return xal_xif_refine_fp(al_wrap((round + 1)), max_rounds, pins, imap1, xal_xif_context(imap1, xal_list_len(paths), {}), sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, nprev, nw)

# Interface phase 2 (N-01/N-02): a unit's isolated interface parses its struct/data fields and sibling imports without
# sibling `type` aliases, struct names, or module interfaces, while its compile sees them; re-derive such interfaces to
# a fixed point with exactly the sibling metas the unit's compile receives so dependents get the same raw-f64/raw-i64
# layout, single-field arity, and qualified imported types. When some unit's isolated ADT tag bases are not the
# whole-program ones, a pins-only round first gives every unit its whole-program bases, so refinement never collides.
# !caps: (!io !fs !exec !actors !try)
def xal_xif_refine(imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, nw):
    n = xal_list_len(paths)
    max_rounds = (12 if (n < 8) else al_wrap((n + 4)))
    pins = xal_dbase_pins(imap, n)
    if al_num_eq(al_len(pins), 0):
        return xal_xif_refine_fp(0, max_rounds, pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, {}, nw)
    else:
        imap1, perr, _ch, _np = xal_xif_refine_round(sym("pin"), pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, {}, nw)
        if al_truthy(perr):
            return (None, perr)
        else:
            return xal_xif_refine_fp(0, max_rounds, pins, imap1, xal_xif_context(imap1, n, {}), sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, {}, nw)

# A struct/data type name may be defined by exactly one module: two modules
# defining the same name with different layouts would silently share the type
# tag and confuse every cross-module accessor. Modules that only USE a type
# carry no meta for it, so they are unaffected.
# Unescape the first double-quoted string literal in an XIF1 'M' metadata S-expression.
def xal_xif_meta_name_loop(m: str, i: int, n: int, start: int, acc: XalStrlist):
    if (i >= n):
        return None
    elif al_num_eq(al_at(m, i), 34):
        return bytes_concat(reverse(cons(al_sub(m, start, i), acc)))
    elif al_num_eq(al_at(m, i), 92):
        if (al_wrap((i + 1)) >= n):
            return None
        else:
            c = al_at(m, al_wrap((i + 1)))
            rep = ("\n" if al_num_eq(c, 110) else ("\t" if al_num_eq(c, 116) else ("\r" if al_num_eq(c, 114) else ("\"" if al_num_eq(c, 34) else ("\\" if al_num_eq(c, 92) else al_sub(m, al_wrap((i + 1)), al_wrap((i + 2))))))))
            return xal_xif_meta_name_loop(m, al_wrap((i + 2)), n, al_wrap((i + 2)), cons(rep, cons(al_sub(m, start, i), acc)))
    else:
        return xal_xif_meta_name_loop(m, al_wrap((i + 1)), n, start, acc)

# Extract the double-quoted struct/data type name from an XIF1 'M' metadata S-expression.
def xal_xif_meta_name(m: str):
    q1 = string_find(m, "\"", 0)
    if (q1 >= 0):
        return xal_xif_meta_name_loop(m, al_wrap((q1 + 1)), al_len(m), al_wrap((q1 + 1)), None)
    else:
        return None

# Duplicate-detection kind and display name of one XIF1 'M' metadata record: a module, a struct/data/trait type
# name, or a (trait, type) impl pair, which two units must never both provide.
def xal_xif_meta_dup_key(m: str):
    if al_truthy(xal_t15_member_p(xal_t15_meta_head(m), ["__xa_impl_meta2", "__xa_xif_feat"])):
        return None
    elif al_equal(xal_t15_meta_head(m), "__xa_newtype_meta"):
        return xal_t21a_dup_key(m)
    elif al_truthy(xal_xu_head_p(xal_t15_meta_head(m))):
        return xal_xu_dup_key(m)
    else:
        return xal_xif_meta_dup_key_1(m)

# Duplicate key of a Wave-T11 record (`xal-xif-meta-dup-key`; a meta2 impl is covered by the overlap pass).
def xal_xif_meta_dup_key_1(m: str):
    if al_equal(xal_t15_meta_head(m), "__xa_impl_meta"):
        r = try_parse_lisp(m)
        if (not al_eq(al_at(r, 0), sym("ok"))):
            return None
        else:
            fs = al_at(r, 1)
            if (not pairp(fs)):
                return None
            else:
                f = head(fs)
                if (pairp(f) and (xal_list_len(f) >= 3) and stringp(nth(1, f)) and stringp(nth(2, f))):
                    return cons("impl", (nth(1, f) + " for " + nth(2, f)))
                else:
                    return None
    else:
        nm = xal_xif_meta_name(m)
        if (nm is None):
            return None
        elif (al_truthy(string_eq_at(m, 0, "(__xa_tgen_meta")) or
            al_truthy(string_eq_at(m, 0, "(__xa_tgen_none"))):
            return cons("tgen", nm)
        else:
            return cons(("mod" if al_truthy(string_eq_at(m, 0, "(__xa_mod_meta")) else "typ"), nm)

# Message prefix naming what a cross-unit metadata collision duplicates.
def xal_xif_dup_kind_msg(kind: str) -> str:
    if al_equal(kind, "mod"):
        return "Link error: duplicate module "
    elif al_equal(kind, "impl"):
        return "Link error: duplicate impl of trait "
    elif al_equal(kind, "tgen"):
        return "Link error: duplicate constrained generic template "
    elif al_equal(kind, "pimpl"):
        return "Link error: duplicate parameterized impl template transport of trait "
    elif al_equal(kind, "tdef"):
        return "Link error: duplicate default method template of trait "
    else:
        return "Link error: duplicate struct/data type "

# Check one unit's module, struct/data/trait type, and impl metadata entries against previously seen owners to
# reject cross-file module, type, or (trait, type) impl collisions.
def xal_xif_dup_metas(ms: XalStrlist, idx: int, paths: XalStrlist, seen: dict[str, Any]) -> tuple[Any, dict[str, Any]]:
    if (ms is None):
        return cons(None, seen)
    else:
        m = head(ms)
        kn = xal_xif_meta_dup_key(m)
        if (kn is None):
            return xal_xif_dup_metas(tail(ms), idx, paths, seen)
        else:
            r = xal_t21a_dup_step(m, kn, idx, paths, seen)
            if al_truthy(head(r)):
                return r
            else:
                return xal_xif_dup_metas(tail(ms), idx, paths, tail(r))

# `((method . trait) ...)` of every method the `__xa_trait_meta` records of one unit declare.
def xal_xif_trait_methods_of(ms: XalStrlist, acc: list[Any]) -> list[Any]:
    if (ms is None):
        return acc
    else:
        m = head(ms)
        h = xal_t15_meta_head(m)
        r = (
            try_parse_lisp(m)
            if al_truthy(xal_t15_member_p(h, ["__xa_trait_meta", "__xa_trait_meta2"]))
            else None
        )
        f = (
            head(al_at(r, 1))
            if ((not (r is None)) and al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1)))
            else None
        )
        return xal_xif_trait_methods_of(tail(ms), (xal_t15_trait2_members(f, acc) if al_equal(h, "__xa_trait_meta2") else (xal_t15_assoc_names(nth(4, f), nth(1, f), acc) if (pairp(f) and al_num_eq(xal_list_len(f), 5) and stringp(nth(1, f))) else acc)))

# Names of a unit's packed public top-level definitions (an XSG8 summary's u32-length-prefixed name and u32 arity
# pairs), untyped functions included.
def xal_top_ord_names(tbin: str, pos: int, n: int, acc: XalStrlist) -> XalStrlist:
    if (pos >= n):
        return acc
    else:
        nm, p1 = xal_read_str_at(tbin, pos)
        return xal_top_ord_names(tbin, al_wrap((p1 + 4)), n, cons(nm, acc))

# Records unit `idx` as an owner of every name in `names`.
def xal_xif_add_owners(names: XalStrlist, idx: int, owners: dict[str, XalIntlist]) -> dict[str, XalIntlist]:
    if (names is None):
        return owners
    else:
        return xal_xif_add_owners(tail(names), idx, map_put(owners, head(names), cons(idx, al_map_get_or(owners, head(names), None))))

# Names of the XIF1 `S` signatures of one unit: its typed functions and the generated struct / ADT helpers
# (`make-foo`, `foo-p`, `foo-x`, `foo-with-x`, constructors and accessors).
def xal_xif_sig_names(sigs: XalVeclist, acc: XalStrlist) -> XalStrlist:
    if (sigs is None):
        return acc
    else:
        return xal_xif_sig_names(tail(sigs), cons(al_at(head(sigs), 0), acc))

# Owner map of every name some unit defines for its siblings: XIF1 `S` signatures and, from the XSG8 summaries,
# every public top-level definition.
def xal_xif_owner_map(i: int, n: int, imap: XalIdxvecmap, sums: XalVeclist, owners: dict[str, XalIntlist]):
    if (i >= n):
        return owners
    else:
        o1 = xal_xif_add_owners(xal_xif_sig_names(al_at(imap.get(i), 2), None), i, owners)
        tbin = (al_at(head(sums), 4) if pairp(sums) else "")
        o2 = (
            o1
            if al_num_eq(al_len(tbin), 0)
            else xal_xif_add_owners(xal_top_ord_names(tbin, 0, al_len(tbin), None), i, o1)
        )
        return xal_xif_owner_map(al_wrap((i + 1)), n, imap, (tail(sums) if pairp(sums) else None), o2)

# First owner of `nm` other than unit `self`, or -1.
def xal_xif_other_owner(ixs: XalIntlist, self: int) -> int:
    if (ixs is None):
        return -1
    elif (not al_num_eq(head(ixs), self)):
        return head(ixs)
    else:
        return xal_xif_other_owner(tail(ixs), self)

# Checks the trait methods of unit `i` against every definition of the other units, every user macro (macros
# expand across all units through the shared macro prelude and per-unit wave expansion), every unqualified
# top-level import (`iowners`, which binds a module member in unqualified call position and captures the method),
# and every binding a module body takes and calls (`sowners`, `xal-scope-owner-map`).
def xal_xif_trait_collide_unit(ms: list[Any], i: int, owners: dict[str, XalIntlist], mowners: dict[str, int], iowners: dict[str, int], sowners: dict[str, Any], paths: XalStrlist):
    if (ms is None):
        return None
    else:
        m = head(head(ms))
        k = al_map_get_or(mowners, m, -1)
        q = al_map_get_or(iowners, m, -1)
        s = al_map_get_or(sowners, m, None)
        j = xal_xif_other_owner(al_map_get_or(owners, m, None), i)
        if (k >= 0):
            return ("Link error: trait method " + m + " of trait " + tail(head(ms)) + " (in " + nth(i, paths) + ") collides with the definition of macro " + m + " in " + nth(k, paths))
        elif (q >= 0):
            return ("Link error: trait method " + m + " of trait " + tail(head(ms)) + " (in " + nth(i, paths) + ") collides with imported name " + m + " in " + nth(q, paths))
        elif pairp(s):
            return ("Link error: trait method " + m + " of trait " + tail(head(ms)) + " (in " + nth(i, paths) + ") collides with " + tail(s) + " in " + nth(head(s), paths))
        elif (j >= 0):
            return ("Link error: trait method " + m + " of trait " + tail(head(ms)) + " (in " + nth(i, paths) + ") collides with the definition of " + m + " in " + nth(j, paths))
        else:
            return xal_xif_trait_collide_unit(tail(ms), i, owners, mowners, iowners, sowners, paths)

# Trait methods resolve by head name in every unit that sees the trait, so a method named like a function another
# unit defines (a struct or ADT helper, a typed or untyped public function), like a user macro of any wave in any
# unit (`mowners`), like an unqualified top-level import (`iowners`) or like a module-scope binding a module body
# calls (`sowners`) would capture calls. Rejects every such pair across the whole manifest, independent of which
# interfaces each unit pulls.
def xal_xif_trait_collide_check_with(imap: XalIdxvecmap, sums: XalVeclist, n: int, paths: XalStrlist, mowners: dict[str, int], iowners: dict[str, int], sowners: dict[str, Any]):
    owners = xal_xif_owner_map(0, n, imap, sums, {})
    return xal_xif_trait_collide_loop(0, n, imap, owners, mowners, iowners, sowners, paths)

# Wrapper for `xal-xif-trait-collide-check-with` with no unqualified import or module-scope owners.
def xal_xif_trait_collide_check(imap: XalIdxvecmap, sums: XalVeclist, n: int, paths: XalStrlist, mowners: dict[str, int]):
    return xal_xif_trait_collide_check_with(imap, sums, n, paths, mowners, {}, {})

# Walks every unit's trait records for `xal-xif-trait-collide-check-with`.
def xal_xif_trait_collide_loop(i: int, n: int, imap: XalIdxvecmap, owners: dict[str, XalIntlist], mowners: dict[str, int], iowners: dict[str, int], sowners: dict[str, Any], paths: XalStrlist):
    if (i >= n):
        return None
    else:
        e = xal_xif_trait_collide_unit(xal_xif_trait_methods_of(al_at(imap.get(i), 1), None), i, owners, mowners, iowners, sowners, paths)
        if al_truthy(e):
            return e
        else:
            return xal_xif_trait_collide_loop(al_wrap((i + 1)), n, imap, owners, mowners, iowners, sowners, paths)

# Tests whether any unit's interface declares a trait.
def xal_xif_any_trait_p(i: int, n: int, imap: XalIdxvecmap) -> bool:
    if (i >= n):
        return None
    elif (not (xal_xif_trait_methods_of(al_at(imap.get(i), 1), None) is None)):
        return True
    else:
        return xal_xif_any_trait_p(al_wrap((i + 1)), n, imap)

# Lowercase names of the top-level `defmacro` forms of parsed source forms.
def xal_macro_names_loop(forms: list[Any], acc: XalStrlist) -> XalStrlist:
    if (not pairp(forms)):
        return acc
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        (not (head(head(forms)) is None)) and
        al_equal(string_downcase(str(head(head(forms)))), "defmacro") and
        pairp(tail(head(forms))) and
        symbolp(head(tail(head(forms)))) and
        (not (head(tail(head(forms))) is None))):
        return xal_macro_names_loop(tail(forms), cons(string_downcase(str(head(tail(head(forms))))), acc))
    else:
        return xal_macro_names_loop(tail(forms), acc)

# Top-level `defmacro` names of one unit source (nil when it mentions none or does not parse: its compile reports
# that), after any `#!` line; uses `xal-may-have-defmacro-p` so uppercase and `|...|`-escaped spellings are caught.
def xal_src_macro_names(src: str) -> XalStrlist:
    if (not al_truthy(xal_may_have_defmacro_p(src))):
        return None
    else:
        n = al_len(src)
        r = try_parse_lisp(al_sub(src, xal_skip_shebang(src, n), n))
        if al_eq(al_at(r, 0), sym("ok")):
            return xal_macro_names_loop(al_at(r, 1), None)
        else:
            return None

# Merges all `(name -> unit-idx)` entries from `src` into `dst`.
def xal_merge_owner_map(src: dict[str, int], dst: dict[str, int]) -> dict[str, int]:
    if al_num_eq(al_len(src), 0):
        return dst
    else:
        return xal_merge_owner_keys(map_keys(src), src, dst)

# Parses the authenticated leading `;; xao-xme-meta: ((macs...) (imps...))` line of an `.xme` file, returning
# `(macs . imps)` or `nil` when missing or malformed.
def xal_parse_xme_meta(txt: str):
    if (not al_truthy(string_eq_at(txt, 0, ";; xao-xme-meta: "))):
        return None
    else:
        nl = bytes_find_byte(txt, 17, 10)
        if (nl < 0):
            return None
        else:
            r = try_parse_lisp(al_sub(txt, 17, nl))
            if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1)) and (tail(al_at(r, 1)) is None)):
                hdr = head(al_at(r, 1))
                if (pairp(hdr) and
                    pairp(tail(hdr)) and
                    (tail(tail(hdr)) is None) and
                    al_truthy(xal_xif_str_list_p(head(hdr))) and
                    al_truthy(xal_xif_str_list_p(head(tail(hdr))))):
                    return cons(head(hdr), head(tail(hdr)))
                else:
                    return None
            else:
                return None

# Records each `(xao-pre-item <uid> (defmacro <name> ...))` of a parsed macro prelude into `acc`.
def xal_prelude_macro_owners_loop(items: list[Any], n_units: int, acc: dict[str, int]) -> dict[str, int]:
    if (not pairp(items)):
        return acc
    else:
        it = head(items)
        if (pairp(it) and
            symbolp(head(it)) and
            (not (head(it) is None)) and
            al_equal(string_downcase(str(head(it))), "xao-pre-item") and
            pairp(tail(it)) and
            numberp(head(tail(it))) and
            (head(tail(it)) >= 0) and
            (head(tail(it)) < n_units) and
            pairp(tail(tail(it))) and
            (tail(tail(tail(it))) is None)):
            form = nth(2, it)
            if (pairp(form) and
                symbolp(head(form)) and
                (not (head(form) is None)) and
                al_equal(string_downcase(str(head(form))), "defmacro") and
                pairp(tail(form)) and
                symbolp(nth(1, form)) and
                (not (nth(1, form) is None))):
                return xal_prelude_macro_owners_loop(tail(items), n_units, map_put(acc, string_downcase(str(nth(1, form))), head(tail(it))))
            else:
                return xal_prelude_macro_owners_loop(tail(items), n_units, acc)
        else:
            return xal_prelude_macro_owners_loop(tail(items), n_units, acc)

# Adds every macro from the extracted manifest prelude `pre-txt` (wave-generated macros included) to `acc`.
def xal_prelude_macro_owners(pre_txt: str, n_units: int, acc: dict[str, int]) -> dict[str, int]:
    if al_num_eq(al_len(pre_txt), 0):
        return acc
    else:
        r = try_parse_lisp(pre_txt)
        if al_eq(al_at(r, 0), sym("ok")):
            return xal_prelude_macro_owners_loop(al_at(r, 1), n_units, acc)
        else:
            return acc

# Macro owner map of the unit sources: each top-level `defmacro` name to the index of a unit defining it. Read only
# when some unit declares a trait.
# !caps: (!fs-ro !try)
def xal_macro_owner_map(paths: XalStrlist, i: int, acc: dict[str, int]):
    if (paths is None):
        return acc
    else:
        src = xal_read_input(head(paths))
        return xal_macro_owner_map(tail(paths), al_wrap((i + 1)), (xal_put_owner(xal_src_macro_names(src), i, acc) if stringp(src) else acc))

# Records every `(__xa_mod_meta mname exps ...)` export list from one unit's XIF1 metas into `acc`.
def xal_xif_mod_exps_of(ms: XalStrlist, acc: dict[str, XalStrlist]) -> dict[str, XalStrlist]:
    if (ms is None):
        return acc
    else:
        m = head(ms)
        r = (try_parse_lisp(m) if al_truthy(string_eq_at(m, 0, "(__xa_mod_meta")) else None)
        f = (
            head(al_at(r, 1))
            if ((not (r is None)) and al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1)))
            else None
        )
        return xal_xif_mod_exps_of(tail(ms), (
            map_put(acc, string_downcase(nth(1, f)), nth(2, f))
            if (pairp(f) and
                al_num_eq(xal_list_len(f), 6) and
                stringp(nth(1, f)) and
                al_truthy(xal_xif_str_list_p(nth(2, f))))
            else acc
        ))

# Collects `module-name -> exported-names` from all units' XIF1 metas in `imap`.
def xal_imap_mod_exports(i: int, n: int, imap: XalIdxvecmap, acc: dict[str, XalStrlist]) -> dict[str, XalStrlist]:
    if (i >= n):
        return acc
    else:
        return xal_imap_mod_exports(al_wrap((i + 1)), n, imap, xal_xif_mod_exps_of(al_at(imap.get(i), 1), acc))

# Records every `(mname exps ...)` entry of `(xao-pre-mods (...))` into `acc`.
def xal_pre_mod_entries(ents: list[Any], acc: dict[str, XalStrlist]) -> dict[str, XalStrlist]:
    if (not pairp(ents)):
        return acc
    else:
        e = head(ents)
        return xal_pre_mod_entries(tail(ents), (
            map_put(acc, string_downcase(nth(0, e)), nth(1, e))
            if (pairp(e) and
                al_num_eq(xal_list_len(e), 5) and
                stringp(nth(0, e)) and
                al_truthy(xal_xif_str_list_p(nth(1, e))))
            else acc
        ))

# Adds module export lists carried in `(xao-pre-mods ...)` of a parsed macro prelude into `acc`.
def xal_prelude_mod_exports_loop(items: list[Any], acc: dict[str, XalStrlist]) -> dict[str, XalStrlist]:
    if (not pairp(items)):
        return acc
    else:
        it = head(items)
        if (pairp(it) and
            symbolp(head(it)) and
            (not (head(it) is None)) and
            al_equal(string_downcase(str(head(it))), "xao-pre-mods") and
            pairp(tail(it)) and
            (tail(tail(it)) is None) and
            pairp(head(tail(it)))):
            return xal_prelude_mod_exports_loop(tail(items), xal_pre_mod_entries(head(tail(it)), acc))
        else:
            return xal_prelude_mod_exports_loop(tail(items), acc)

# Collects module export lists from `pre-txt` (covering macro-only modules omitted from `.xme` XIFs).
def xal_prelude_mod_exports(pre_txt: str, acc: dict[str, XalStrlist]) -> dict[str, XalStrlist]:
    if al_num_eq(al_len(pre_txt), 0):
        return acc
    else:
        r = try_parse_lisp(pre_txt)
        if al_eq(al_at(r, 0), sym("ok")):
            return xal_prelude_mod_exports_loop(al_at(r, 1), acc)
        else:
            return acc

# Lowercases symbol elements of an `(import m :only (...))` list onto `acc`.
def xal_sym_names_lower(xs: list[Any], acc: XalStrlist) -> XalStrlist:
    if (not pairp(xs)):
        return acc
    elif (symbolp(head(xs)) and (not (head(xs) is None))):
        return xal_sym_names_lower(tail(xs), cons(string_downcase(str(head(xs))), acc))
    else:
        return xal_sym_names_lower(tail(xs), acc)

# Prepends all elements of `xs` onto `acc`.
def xal_str_prepend(xs: XalStrlist, acc: XalStrlist) -> XalStrlist:
    if (xs is None):
        return acc
    else:
        return xal_str_prepend(tail(xs), cons(head(xs), acc))

# Scans `(import <mod> ...)` options, returning `(has-as has-only . only-syms)`.
def xal_import_opts(opts: list[Any], has_as: bool, has_only: bool, only_syms: list[Any]):
    if (not pairp(opts)):
        return cons(has_as, cons(has_only, only_syms))
    elif (symbolp(head(opts)) and (not (head(opts) is None)) and pairp(tail(opts))):
        k = string_downcase(str(head(opts)))
        if al_equal(k, ":as"):
            return xal_import_opts(tail(tail(opts)), True, has_only, only_syms)
        elif al_equal(k, ":only"):
            return xal_import_opts(tail(tail(opts)), has_as, True, head(tail(opts)))
        else:
            return xal_import_opts(tail(opts), has_as, has_only, only_syms)
    else:
        return xal_import_opts(tail(opts), has_as, has_only, only_syms)

# `(name . "imported <mod>/<name>")` of each name the unqualified `(import ...)` clauses of a module body bind.
def xal_mod_import_names(body: list[Any], mod_exps: dict[str, XalStrlist], acc: list[Any]) -> list[Any]:
    if (not pairp(body)):
        return acc
    else:
        f = head(body)
        return xal_mod_import_names(tail(body), mod_exps, (
            (
                lambda tname:
                    (
                        lambda op:
                            (
                                lambda names:
                                    xal_imported_descs(names, tname, acc)
                            )((None if al_truthy(head(op)) else (xal_sym_names_lower(tail(tail(op)), None) if al_truthy(head(tail(op))) else al_map_get_or(mod_exps, tname, None))))
                    )(xal_import_opts(tail(tail(f)), None, None, None))
            )(string_downcase(str(head(tail(f)))))
            if (al_equal(xal_form_head(f), "import") and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None)))
            else acc
        ))

# Pairs each name of `names` with its `imported <mod>/<name>` description.
def xal_imported_descs(names: XalStrlist, tname: str, acc: list[Any]) -> list[Any]:
    if (names is None):
        return acc
    else:
        return xal_imported_descs(tail(names), tname, cons(cons(head(names), ("imported " + tname + "/" + head(names))), acc))

# Enforce that every module and struct/data/type name across the manifest is defined by at most one unit.
def xal_xif_dup_check(i: int, n: int, imap: XalIdxvecmap, paths: XalStrlist, seen: dict[str, Any]):
    if (i >= n):
        return xal_xu_coherence(n, imap, paths)
    else:
        r = xal_xif_dup_metas(al_at(imap.get(i), 1), i, paths, seen)
        if al_truthy(head(r)):
            return head(r)
        else:
            return xal_xif_dup_check(al_wrap((i + 1)), n, imap, paths, tail(r))

# Index XIF1 trigger tokens to the list of unit indices that provide matching struct/data metadata.
def xal_xif_index_trigs(trigs: XalStrlist, idx: int, tmap: dict[str, XalIntlist]) -> dict[str, XalIntlist]:
    if (trigs is None):
        return tmap
    else:
        return xal_xif_index_trigs(tail(trigs), idx, map_put(tmap, head(trigs), cons(idx, al_map_get_or(tmap, head(trigs), None))))

# Index XIF1 typed/unique function signatures by full name and by module prefix (supporting hierarchical modules a/b/fn).
def xal_xif_index_sigs(sigs: XalVeclist, idx: int, smap: XalVecmap, msmap: dict[str, XalStrlist]) -> list[Any]:
    if (sigs is None):
        return [smap, msmap]
    else:
        sg = head(sigs)
        nm = al_at(sg, 0)
        sl = xal_xif_last_slash(nm, 0, al_len(nm), -1)
        nms = (
            map_put(msmap, al_sub(nm, 0, sl), cons(nm, al_map_get_or(msmap, al_sub(nm, 0, sl), None)))
            if (sl > 0)
            else msmap
        )
        return xal_xif_index_sigs(tail(sigs), idx, map_put(smap, nm, [idx, al_at(sg, 1), al_at(sg, 2)]), nms)

# Build the cross-module trigger, signature, and module-prefix maps across all loaded XIF1 interfaces.
def xal_xif_index_loop(i: int, n: int, imap: XalIdxvecmap, tmap: dict[str, XalIntlist], smap: XalVecmap, msmap: dict[str, XalStrlist]) -> list[Any]:
    if (i >= n):
        return [tmap, smap, msmap]
    else:
        rec = imap.get(i)
        tm2 = xal_xif_index_trigs(al_at(rec, 0), i, tmap)
        sm = xal_xif_index_sigs(al_at(rec, 2), i, smap, msmap)
        return xal_xif_index_loop(al_wrap((i + 1)), n, imap, tm2, al_at(sm, 0), al_at(sm, 1))

# Interface context vec: 0:imap 1:trig-map 2:sig-map 3:module-prefix sig-name map 4:stdlib-override set 5:pins 6:t21-info
def xal_xif_context(imap: XalIdxvecmap, n: int, ovr: XalStrset) -> list[Any]:
    ix = xal_xif_index_loop(0, n, imap, {}, {}, {})
    return [imap, al_at(ix, 0), al_at(ix, 1), al_at(ix, 2), ovr, None, xal_t21a_build_info(imap)]

# Lowercased user top-level definition names that shadow a stdlib export (`std` = gmap0 keys), so callers in
# other units stop treating them as the read-only builtin borrows (`xif-ustd` items, U4).
def xal_stdlib_overrides(sums: XalVeclist, std: XalIntmap, acc: XalStrset) -> XalStrset:
    if (sums is None):
        return acc
    else:
        tbin = al_at(head(sums), 4)
        return xal_stdlib_overrides(tail(sums), std, xal_stdlib_overrides_bin(tbin, 0, al_len(tbin), std, acc))

# Add every name of one packed `top-ord` table (u32-length name + u32 arity) that is also a stdlib export.
def xal_stdlib_overrides_bin(tbin: str, pos: int, n: int, std: XalIntmap, acc: XalStrset) -> XalStrset:
    if (pos >= n):
        return acc
    else:
        nm, p1 = xal_read_str_at(tbin, pos)
        low = string_downcase(nm)
        return xal_stdlib_overrides_bin(tbin, al_wrap((p1 + 4)), n, std, (map_put(acc, low, True) if (low in std) else acc))

# Arity map of generated/typed names so unqualified siblings resolve as externs
def xal_xif_seed_gmap(names: XalStrlist, smap: XalVecmap, gmap: XalIntmap) -> XalIntmap:
    if (names is None):
        return gmap
    else:
        nm = head(names)
        return xal_xif_seed_gmap(tail(names), smap, (gmap if (nm in gmap) else map_put(gmap, nm, al_at(smap.get(nm), 1))))

# Collect the set of signature names defined by the current unit so it never imports its own XIF stubs.
def xal_xif_self_names(sigs: XalVeclist, acc: XalStrset) -> XalStrset:
    if (sigs is None):
        return acc
    else:
        return xal_xif_self_names(tail(sigs), map_put(acc, al_at(head(sigs), 0), True))

# Record all sibling unit indices (excluding self) triggered by a referenced symbol.
def xal_xif_add_idxs(idxs: XalIntlist, self: int, mods: XalIdxset) -> XalIdxset:
    if (idxs is None):
        return mods
    else:
        return xal_xif_add_idxs(tail(idxs), self, (mods if al_num_eq(head(idxs), self) else map_put(mods, head(idxs), True)))

# Record a referenced sibling XIF1 signature name when owned by a different unit, validating its producer's t21 marker.
def xal_xif_add_sig(nm: str, self: int, ictx: list[Any], sigs: XalStrset) -> XalStrset:
    rec = (al_at(ictx, 2)).get(nm)
    if (al_truthy(rec) and (not al_num_eq(al_at(rec, 0), self))):
        xal_t21a_chk_producer(al_at(rec, 0), ictx)
        return map_put(sigs, nm, True)
    else:
        return sigs

# Record all sibling XIF1 signature names exported by an imported module.
def xal_xif_add_sig_names(names: XalStrlist, self: int, ictx: list[Any], sigs: XalStrset) -> XalStrset:
    if (names is None):
        return sigs
    else:
        return xal_xif_add_sig_names(tail(names), self, ictx, xal_xif_add_sig(head(names), self, ictx, sigs))

# Look up unit indices triggered by `tok` (also matching the base type name when `tok` carries a `!` or `&` prefix).
def xal_xif_trig_idxs(tok: str, tmap: dict[str, XalIntlist]) -> XalIntlist:
    hit = al_map_get_or(tmap, tok, None)
    if ((hit is None) and
        (al_len(tok) > 1) and
        (al_num_eq(al_at(tok, 0), 33) or al_num_eq(al_at(tok, 0), 38))):
        return al_map_get_or(tmap, al_sub(tok, 1, al_len(tok)), None)
    else:
        return hit

# Scan a unit's external candidate tokens to find which sibling XIF1 metas and typed signatures it depends on.
def xal_xif_scan_cands(cbin: str, pos: int, n: int, self: int, ictx: list[Any], mods: XalIdxset, sigs: XalStrset) -> list[Any]:
    if (pos >= n):
        return [mods, sigs]
    else:
        tok, np = xal_read_str_at(cbin, pos)
        return xal_xif_scan_cands(cbin, np, n, self, ictx, xal_xif_add_idxs(xal_xif_trig_idxs(tok, al_at(ictx, 1)), self, mods), xal_xif_add_sig(tok, self, ictx, sigs))

# Scan locally-defined symbol tokens against the XIF1 trigger map only so sibling type/struct/data metas stay visible.
def xal_xif_scan_meta_trigs(pbin: str, pos: int, n: int, self: int, tmap: dict[str, XalIntlist], mods: XalIdxset) -> XalIdxset:
    if (pos >= n):
        return mods
    else:
        tok, np = xal_read_str_at(pbin, pos)
        return xal_xif_scan_meta_trigs(pbin, np, n, self, tmap, xal_xif_add_idxs(xal_xif_trig_idxs(tok, tmap), self, mods))

# Scan a unit's imported module names to include their 'mod:<m>' metadata triggers and exported XIF1 signatures.
def xal_xif_scan_imports(ibin: str, pos: int, n: int, self: int, ictx: list[Any], mods: XalIdxset, sigs: XalStrset) -> list[Any]:
    if (pos >= n):
        return [mods, sigs]
    else:
        m, np = xal_read_str_at(ibin, pos)
        return xal_xif_scan_imports(ibin, np, n, self, ictx, xal_xif_add_idxs(al_map_get_or(al_at(ictx, 1), ("mod:" + m), None), self, mods), xal_xif_add_sig_names(al_map_get_or(al_at(ictx, 3), m, None), self, ictx, sigs))

# Format all referenced sibling units' metadata S-expressions into (xif-meta ...) entries, validating each producer.
def xal_xif_meta_items(idxs: XalIntlist, ictx: list[Any], acc: XalStrlist) -> XalStrlist:
    if (idxs is None):
        return acc
    else:
        xal_t21a_chk_producer(head(idxs), ictx)
        return xal_xif_meta_items(tail(idxs), ictx, xal_xif_meta_items_one(al_at((al_at(ictx, 0)).get(head(idxs)), 1), acc))

# Wrap each public raw metadata S-expression from one sibling unit in an '(xif-meta ...)' form, skipping linker-only private __xa_data_base
# reservations and the Wave-T14 __xa_tgen_retry marker.
def xal_xif_meta_items_one(metas: XalStrlist, acc: XalStrlist) -> XalStrlist:
    if (metas is None):
        return acc
    elif (al_truthy(string_eq_at(head(metas), 0, "(__xa_data_base")) or
        al_truthy(string_eq_at(head(metas), 0, "(__xa_tgen_retry"))):
        return xal_xif_meta_items_one(tail(metas), acc)
    else:
        return xal_xif_meta_items_one(tail(metas), cons(("(xif-meta " + head(metas) + ")\n"), acc))

# Format sorted referenced sibling signatures into '(xif-sig "<name>" <arity> <stub>)' entries with escaped string literals.
def xal_xif_sig_items(names: XalStrlist, smap: XalVecmap, acc: XalStrlist) -> XalStrlist:
    if (names is None):
        return acc
    else:
        r = smap.get(head(names))
        return xal_xif_sig_items(tail(names), smap, cons(
            bytes_concat(["(xif-sig ", format_sexp(head(names)), " ", str(al_at(r, 1)), " ", al_at(r, 2), ")\n"]),
            acc
        ))

# Pair each fixnum unit index with a dummy value so xal-sort-by-car-fx can sort indices.
def xal_xif_pairs(xs: XalIntlist, acc: list[XalIntpair]) -> list[XalIntpair]:
    if (xs is None):
        return acc
    else:
        return xal_xif_pairs(tail(xs), cons(cons(head(xs), 0), acc))

# Extract the sorted fixnum unit indices back out of dummy-paired tuples.
def xal_xif_cars[A, B](xs: list[tuple[A, B]], acc: list[A]) -> list[A]:
    if (xs is None):
        return reverse(acc)
    else:
        return xal_xif_cars(tail(xs), cons(head(head(xs)), acc))

# Sort a list of unit indices ascending for deterministic XIF1 metadata ordering and cache keys.
def xal_xif_sort_fx(xs: XalIntlist) -> XalIntlist:
    return xal_xif_cars(xal_sort_by_car_fx(xal_xif_pairs(xs, None)), None)

# Explicit-stack walk collecting the lowercased names of every non-nil symbol in a parsed S-expression.
def xal_xif_syms_loop(stk, acc: XalStrlist) -> XalStrlist:
    if (stk is None):
        return acc
    else:
        x = head(stk)
        if pairp(x):
            return xal_xif_syms_loop(cons(head(x), cons(tail(x), tail(stk))), acc)
        elif (symbolp(x) and (not (x is None))):
            return xal_xif_syms_loop(tail(stk), cons(string_downcase(str(x)), acc))
        else:
            return xal_xif_syms_loop(tail(stk), acc)

# The same walk, also taking string atoms as names. A Wave-T9C trait or impl record spells its trait, its
# target type and its methods as strings, and they are exactly the triggers of every unit that declares or
# implements that trait, so pulling one of those records must pull all of them: a unit that sees only some
# of the program's impls would dispatch differently depending on manifest order.
def xal_xif_syms_str_loop(stk, acc: XalStrlist) -> XalStrlist:
    if (stk is None):
        return acc
    else:
        x = head(stk)
        if pairp(x):
            return xal_xif_syms_str_loop(cons(head(x), cons(tail(x), tail(stk))), acc)
        elif (symbolp(x) and (not (x is None))):
            return xal_xif_syms_str_loop(tail(stk), cons(string_downcase(str(x)), acc))
        elif (stringp(x) and (al_len(x) > 0)):
            return xal_xif_syms_str_loop(tail(stk), cons(string_downcase(x), acc))
        else:
            return xal_xif_syms_str_loop(tail(stk), acc)

# Trigger tokens of one pulled metadata or stub text: symbols everywhere, and the string-spelled names of a
# Wave-T9C trait or impl record as well.
def xal_xif_meta_trig_syms(txt: str) -> XalStrlist:
    r = try_parse_lisp(txt)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return None
    elif (al_truthy(string_eq_at(txt, 0, "(__xa_trait_meta")) or
        al_truthy(string_eq_at(txt, 0, "(__xa_impl_meta"))):
        return xal_xif_syms_str_loop([al_at(r, 1)], None)
    else:
        return xal_xif_syms_loop([al_at(r, 1)], None)

# Seed the transitive meta closure with the stub text of every pulled sibling signature and the metas of
# every sibling unit a direct trigger already pulled.
def xal_xif_closure_seed(snames: XalStrlist, smap: XalVecmap, idxs: XalIntlist, imap: XalIdxvecmap, acc: XalStrlist) -> XalStrlist:
    if (not (snames is None)):
        return xal_xif_closure_seed(tail(snames), smap, idxs, imap, cons(al_at(smap.get(head(snames)), 2), acc))
    elif (not (idxs is None)):
        return xal_xif_closure_seed(None, smap, tail(idxs), imap, append(al_at(imap.get(head(idxs)), 1), acc))
    else:
        return acc

# Pull each not-yet-pulled sibling unit (never self) providing a trigger, queueing its metas; returns (mods . texts).
def xal_xif_closure_idxs(idxs: XalIntlist, self: int, imap: XalIdxvecmap, mods: XalIdxset, texts: XalStrlist):
    if (idxs is None):
        return cons(mods, texts)
    elif (al_num_eq(head(idxs), self) or (head(idxs) in mods)):
        return xal_xif_closure_idxs(tail(idxs), self, imap, mods, texts)
    else:
        return xal_xif_closure_idxs(tail(idxs), self, imap, map_put(mods, head(idxs), True), append(al_at(imap.get(head(idxs)), 1), texts))

# Resolve every symbol token against the trigger map, pulling the units that define them; returns (mods . texts).
def xal_xif_closure_add(toks: XalStrlist, self: int, ictx: list[Any], mods: XalIdxset, texts: XalStrlist):
    if (toks is None):
        return cons(mods, texts)
    else:
        r = xal_xif_closure_idxs(xal_xif_trig_idxs(head(toks), al_at(ictx, 1)), self, al_at(ictx, 0), mods, texts)
        return xal_xif_closure_add(tail(toks), self, ictx, head(r), tail(r))

# Worklist closure: a type alias, struct, or data name mentioned by a pulled stub or meta pulls its defining
# unit's metas too, so a `!T` alias defined in a third unit still expands in the caller's stubs (U7).
def xal_xif_meta_closure(texts: XalStrlist, self: int, ictx: list[Any], mods: XalIdxset) -> XalIdxset:
    if (texts is None):
        return mods
    else:
        r = xal_xif_closure_add(xal_xif_meta_trig_syms(head(texts)), self, ictx, mods, tail(texts))
        return xal_xif_meta_closure(tail(r), self, ictx, head(r))

# Collect the caller's external references that some user unit defines over a stdlib export (U4).
def xal_xif_ustd_scan(cbin: str, pos: int, n: int, ovr: XalStrset, acc: XalStrset) -> XalStrset:
    if (pos >= n):
        return acc
    else:
        tok, np = xal_read_str_at(cbin, pos)
        return xal_xif_ustd_scan(cbin, np, n, ovr, (map_put(acc, tok, True) if (string_downcase(tok) in ovr) else acc))

# Format `(xif-ustd "<name>")` items: the named stdlib function is a sibling unit's user definition.
def xal_xif_ustd_items(names: XalStrlist, acc: XalStrlist) -> XalStrlist:
    if (names is None):
        return acc
    else:
        return xal_xif_ustd_items(tail(names), cons(bytes_concat(["(xif-ustd ", format_sexp(head(names)), ")\n"]), acc))

# Metadata texts of a set of pulled sibling units, in index order.
def xal_xif_mods_metas(idxs: XalIntlist, imap: XalIdxvecmap, acc: XalStrlist) -> XalStrlist:
    if (idxs is None):
        return acc
    else:
        return xal_xif_mods_metas(tail(idxs), imap, append(al_at(imap.get(head(idxs)), 1), acc))

# Add the mangled impl-helper names of one `__xa_impl_meta` text that some sibling unit actually defines.
def xal_xif_impl_names_of(m: str, smap: XalVecmap, acc: XalStrset) -> XalStrset:
    r = try_parse_lisp(m)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return acc
    else:
        fs = al_at(r, 1)
        f = (head(fs) if pairp(fs) else None)
        if (pairp(f) and (xal_list_len(f) >= 4)):
            return xal_xif_impl_names_loop(nth(3, f), smap, acc)
        else:
            return acc

# Collect each `("<method>" "<mangled>")` pair's mangled name that the manifest's signature map knows.
def xal_xif_impl_names_loop(ps: Any, smap: XalVecmap, acc: XalStrset) -> XalStrset:
    if (not pairp(ps)):
        return acc
    else:
        p = head(ps)
        nm = (nth(1, p) if (pairp(p) and pairp(tail(p)) and stringp(nth(1, p))) else None)
        return xal_xif_impl_names_loop(tail(ps), smap, (map_put(acc, nm, True) if (al_truthy(nm) and (nm in smap)) else acc))

# Fold every `__xa_impl_meta` of the pulled sibling units into the set of mangled impl-helper names.
def xal_xif_impl_names(metas: XalStrlist, smap: XalVecmap, acc: XalStrset) -> XalStrset:
    if (metas is None):
        return acc
    else:
        return xal_xif_impl_names(tail(metas), smap, (
            xal_xif_impl_names_of(head(metas), smap, acc)
            if al_truthy(string_eq_at(head(metas), 0, "(__xa_impl_meta"))
            else acc
        ))

# Encode a sorted name list the way a unit's candidate-reference binary does (u32 length, then bytes).
def xal_xif_names_bin(names: XalStrlist, acc: XalStrlist) -> str:
    if (names is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_xif_names_bin(tail(names), cons((bytes_u32(al_len(head(names))) + head(names)), acc))

# Sibling units whose metas module `self` pulls (direct triggers from external and locally-pruned tokens, imports, and
# the transitive meta closure), the sorted sibling signature names it references, the mangled Wave-T9C impl-helper
# names those units publish plus every name a pulled Wave-T14 template mentions or a pulled refinement mark calls
# (Wave-T18D), and the externs its link lists declare: `(vec mods snames extra-ref-bin link-map)`. A unit that calls a trait method never spells an impl
# helper, because Pass B rewrites the call to one only after the linker has fixed the unit's externs and stubs, so
# those names are added here or the direct dispatch would reach an undeclared symbol.
def xal_xif_mods_for(self: int, cbin: str, pbin: str, ibin: str, ictx: list[Any]) -> list[Any]:
    r1 = xal_xif_scan_cands(cbin, 0, al_len(cbin), self, ictx, {}, {})
    m1 = (
        al_at(r1, 0)
        if al_num_eq(al_len(pbin), 0)
        else xal_xif_scan_meta_trigs(pbin, 0, al_len(pbin), self, al_at(ictx, 1), al_at(r1, 0))
    )
    r2 = (
        [m1, al_at(r1, 1)]
        if al_num_eq(al_len(ibin), 0)
        else xal_xif_scan_imports(ibin, 0, al_len(ibin), self, ictx, m1, al_at(r1, 1))
    )
    snames = xal_sort_str_list(map_keys(al_at(r2, 1)))
    seed = xal_xif_closure_seed(snames, al_at(ictx, 2), map_keys(al_at(r2, 0)), al_at(ictx, 0), None)
    tg = xal_tgen_extend(
        self,
        ictx,
        xal_xif_meta_closure(seed, self, ictx, al_at(r2, 0)),
        al_at(r2, 1),
        {},
        0,
        xal_tgen_bin_names(pbin, 0, al_len(pbin), {})
    )
    mods = al_at(tg, 0)
    mk = xal_xif_mark_sig_names(xal_xif_mods_metas(xal_xif_sort_fx(map_keys(mods)), al_at(ictx, 0), None), al_at(ictx, 2), {})
    snames2 = xal_sort_str_list(map_keys(xal_xif_union_keys(map_keys(mk), al_at(tg, 1))))
    impls = xal_sort_str_list(map_keys(xal_xif_impl_names(xal_xif_mods_metas(xal_xif_sort_fx(map_keys(mods)), al_at(ictx, 0), None), al_at(ictx, 2), {})))
    xnames = xal_sort_str_list(map_keys(xal_xif_union_keys(impls, xal_xif_union_keys(map_keys(mk), al_at(tg, 2)))))
    return [
        mods,
        (snames2 if (impls is None) else xal_sort_str_list(append(impls, snames2))),
        ("" if (xnames is None) else xal_xif_names_bin(xnames, None)),
        xal_tgen_link_map(al_at(tg, 3), {})
    ]

# Adds to `acc` every sibling signature name (a key of `smap`) that the slot-5 refinement predicate of a pulled
# `__xa_type_meta` calls, so a unit importing a refined alias whose predicate calls a helper of the declaring
# unit also receives that helper's stub.
def xal_xif_mark_sig_names(metas: XalStrlist, smap: XalVecmap, acc: XalStrset) -> XalStrset:
    if (metas is None):
        return acc
    else:
        return xal_xif_mark_sig_names(tail(metas), smap, (
            (
                lambda r:
                    (
                        xal_xif_mark_syms([nth(5, head(al_at(r, 1)))], smap, acc, 0)
                        if (al_eq(al_at(r, 0), sym("ok")) and
                            pairp(al_at(r, 1)) and
                            pairp(head(al_at(r, 1))) and
                            al_num_eq(xal_list_len(head(al_at(r, 1))), 6) and
                            pairp(nth(5, head(al_at(r, 1)))))
                        else acc
                    )
            )(try_parse_lisp(head(metas)))
            if al_truthy(string_eq_at(head(metas), 0, "(__xa_type_meta"))
            else acc
        ))

# Worklist worker of `xal-xif-mark-sig-names` over one mark's nodes (bounded by the mark node budget).
# local
def xal_xif_mark_syms(stk: list[Any], smap: XalVecmap, acc: XalStrset, n: int) -> XalStrset:
    if ((stk is None) or (n > 4096)):
        return acc
    elif pairp(head(stk)):
        return xal_xif_mark_syms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), smap, acc, al_wrap((n + 1)))
    elif (symbolp(head(stk)) and (not (head(stk) is None)) and (str(head(stk)) in smap)):
        return xal_xif_mark_syms(tail(stk), smap, map_put(acc, str(head(stk)), True), al_wrap((n + 1)))
    else:
        return xal_xif_mark_syms(tail(stk), smap, acc, al_wrap((n + 1)))

# A name set holding a list's names and a set's keys.
def xal_xif_union_keys(xs: XalStrlist, set_2: XalStrset) -> XalStrset:
    if (xs is None):
        return set_2
    else:
        return xal_xif_union_keys(tail(xs), map_put(set_2, head(xs), True))

# Only the `(xif-meta ...)` items module `self`'s compile receives grouped by producer (or "" when none), the input of interface phase 2.
def xal_xif_meta_text_for(self: int, cbin: str, pbin: str, ibin: str, ictx: list[Any]) -> str:
    return xal_t21a_meta_text_for(al_at(xal_xif_mods_for(self, cbin, pbin, ibin, ictx), 0), ictx)

# Phase-2 sibling items for module `self`. While some unit's isolated interface still names a sibling newtype without
# the t21 marker only its own phase-2 re-derivation adds (`xal-t21a-any-pending-p`), those producers' groups are
# marked as this build's own (`xal-t21a-relax-pending`), so mutually dependent units refine in the same round; the
# strict producer check still runs on the final interfaces every object compile reads (fail closed).
def xal_xif_meta_text_refine(self: int, cbin: str, pbin: str, ibin: str, ictx: list[Any]) -> str:
    return xal_xif_meta_text_for(self, cbin, pbin, ibin, (xal_t21a_relax_pending(ictx) if al_truthy(xal_t21a_any_pending_p(ictx)) else ictx))

# Interface item text for module `self` (or "" when it references no sibling interface names)
def xal_xif_text_for(self: int, cbin: str, pbin: str, ibin: str, ictx: list[Any]) -> str:
    return xal_xif_text_of(xal_xif_mods_for(self, cbin, pbin, ibin, ictx), cbin, ictx)

# Interface item text grouped by producer with `(xif-unit ...)` boundaries, from an already computed `xal-xif-mods-for` result.
def xal_xif_text_of(ms: list[Any], cbin: str, ictx: list[Any]) -> str:
    mods = al_at(ms, 0)
    snames = al_at(ms, 1)
    ustd = xal_xif_ustd_scan(cbin, 0, al_len(cbin), al_at(ictx, 4), {})
    if (al_num_eq(xal_list_len(map_keys(mods)), 0) and
        (snames is None) and
        al_num_eq(xal_list_len(map_keys(ustd)), 0)):
        return ""
    else:
        return xal_t21a_text_of(mods, snames, ustd, ictx)

# Drop extern entries shadowed by a unit's own XIF1-declared generated or typed definitions.
def xal_xif_drop_self[V](exts: list[tuple[str, V]], self_names: XalStrset, acc: list[tuple[str, V]]) -> list[tuple[str, V]]:
    if (exts is None):
        return reverse(acc)
    else:
        return xal_xif_drop_self(tail(exts), self_names, (acc if (head(head(exts)) in self_names) else cons(head(exts), acc)))

# Combine per-unit structural declaration hashes into one manifest-wide hash for cache coherence.
def xal_collect_global_decls_h16(sums: XalVeclist, has_any: bool, acc: XalStrlist) -> str:
    if (sums is None):
        if al_truthy(has_any):
            return xal_hash16_multi(reverse(acc))
        else:
            return ""
    else:
        dbin = al_at(head(sums), 7)
        return xal_collect_global_decls_h16(tail(sums), (has_any if al_truthy(has_any) else al_bool((al_len(dbin) > 0))), cons(dbin, acc))

