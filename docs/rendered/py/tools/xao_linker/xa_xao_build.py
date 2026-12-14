# [Alien pure view (python) | 144 fns, 0 structs | 49 effectful]
# effects: sys-exec=7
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

# Fold an ASCII uppercase byte to lowercase during fast defmacro prescanning.
def xal_mac_tolower(c: int) -> int:
    if ((c >= 65) and (c <= 90)):
        return al_wrap((c + 32))
    else:
        return c

# Check whether a byte terminates a Lisp symbol token during defmacro prescanning.
def xal_mac_delim_p(c: int) -> bool:
    return (
        al_bool((c <= 32)) or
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

# Skip from ';' to the end of the line during defmacro prescanning using vectorized byte search.
def xal_mac_skip_cmt(s: str, i: int, n: int) -> int:
    nl = bytes_find_byte(s, i, 10)
    if (nl < 0):
        return n
    else:
        return nl

# Skip a double-quoted string literal (respecting backslash escapes) during defmacro prescanning.
def xal_mac_skip_str(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    else:
        c = al_at(s, i)
        if al_num_eq(c, 34):
            return al_wrap((i + 1))
        elif (al_num_eq(c, 92) and (al_wrap((i + 1)) < n)):
            return xal_mac_skip_str(s, al_wrap((i + 2)), n)
        else:
            return xal_mac_skip_str(s, al_wrap((i + 1)), n)

# Test whether index i begins a delimiter-terminated case-insensitive 'defmacro' keyword.
def xal_mac_match_at_p(s: str, i: int, n: int) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (True if al_num_eq(al_wrap((i + 8)), n) else xal_mac_delim_p(al_at(s, al_wrap((i + 8)))))
                                        if al_num_eq(xal_mac_tolower(al_at(s, al_wrap((i + 7)))), 111)
                                        else None
                                    )
                                    if al_num_eq(xal_mac_tolower(al_at(s, al_wrap((i + 6)))), 114)
                                    else None
                                )
                                if al_num_eq(xal_mac_tolower(al_at(s, al_wrap((i + 5)))), 99)
                                else None
                            )
                            if al_num_eq(xal_mac_tolower(al_at(s, al_wrap((i + 4)))), 97)
                            else None
                        )
                        if al_num_eq(xal_mac_tolower(al_at(s, al_wrap((i + 3)))), 109)
                        else None
                    )
                    if al_num_eq(xal_mac_tolower(al_at(s, al_wrap((i + 2)))), 102)
                    else None
                )
                if al_num_eq(xal_mac_tolower(al_at(s, al_wrap((i + 1)))), 101)
                else None
            )
            if al_num_eq(xal_mac_tolower(al_at(s, i)), 100)
            else None
        )
        if (al_wrap((i + 8)) <= n)
        else None
    )

# Decode a backslash escape inside a '|...|' escaped symbol during defmacro prescanning.
def xal_mac_bar_unesc(c: int) -> int:
    if al_num_eq(c, 110):
        return 10
    elif al_num_eq(c, 116):
        return 9
    elif al_num_eq(c, 114):
        return 13
    elif al_num_eq(c, 34):
        return 34
    elif al_num_eq(c, 92):
        return 92
    else:
        return c

# Return the expected lowercase ASCII byte at offset pos of 'defmacro'.
def xal_mac_defmacro_byte(pos: int) -> int:
    if al_num_eq(pos, 0):
        return 100
    elif al_num_eq(pos, 1):
        return 101
    elif al_num_eq(pos, 2):
        return 102
    elif al_num_eq(pos, 3):
        return 109
    elif al_num_eq(pos, 4):
        return 97
    elif al_num_eq(pos, 5):
        return 99
    elif al_num_eq(pos, 6):
        return 114
    elif al_num_eq(pos, 7):
        return 111
    else:
        return -1

# Scan a '|...|' escaped symbol token to test whether its unescaped spelling is 'defmacro'.
def xal_mac_scan_bar(s: str, idx: int, n: int, pos: int, ok: bool) -> tuple[bool, int]:
    if (idx >= n):
        return cons(None, n)
    else:
        c = al_at(s, idx)
        if al_num_eq(c, 124):
            return cons((al_bool(al_num_eq(pos, 8)) if al_truthy(ok) else None), al_wrap((idx + 1)))
        elif al_num_eq(c, 92):
            if (al_wrap((idx + 1)) >= n):
                return cons(None, n)
            else:
                uc = xal_mac_bar_unesc(al_at(s, al_wrap((idx + 1))))
                nok = (
                    (al_bool((pos < 8)) and al_bool(al_num_eq(xal_mac_tolower(uc), xal_mac_defmacro_byte(pos))))
                    if al_truthy(ok)
                    else None
                )
                return xal_mac_scan_bar(s, al_wrap((idx + 2)), n, al_wrap((pos + 1)), nok)
        else:
            nok = (
                (al_bool((pos < 8)) and al_bool(al_num_eq(xal_mac_tolower(c), xal_mac_defmacro_byte(pos))))
                if al_truthy(ok)
                else None
            )
            return xal_mac_scan_bar(s, al_wrap((idx + 1)), n, al_wrap((pos + 1)), nok)

# Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro.
def xal_may_have_defmacro_loop(s: str, i: int, n: int, prev_delim: bool) -> bool:
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if al_num_eq(c, 59):
            return xal_may_have_defmacro_loop(s, xal_mac_skip_cmt(s, al_wrap((i + 1)), n), n, True)
        elif al_num_eq(c, 34):
            return xal_may_have_defmacro_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, True)
        elif (al_truthy(prev_delim) and al_num_eq(c, 124)):
            res = xal_mac_scan_bar(s, al_wrap((i + 1)), n, 0, True)
            if al_truthy(head(res)):
                return True
            else:
                return xal_may_have_defmacro_loop(s, tail(res), n, True)
        elif al_truthy(xal_mac_delim_p(c)):
            return xal_may_have_defmacro_loop(s, al_wrap((i + 1)), n, True)
        elif (al_truthy(prev_delim) and al_truthy(xal_mac_match_at_p(s, i, n))):
            return True
        else:
            return xal_may_have_defmacro_loop(s, al_wrap((i + 1)), n, None)

# Rule out ordinary macro-free units with native byte search before the exact lexical scan.
# A vertical bar keeps the slow path: escapes can spell defmacro without that byte substring.
# local
def xal_may_have_defmacro_p(s: str | None) -> bool:
    return (
        (
            (lambda n: xal_may_have_defmacro_loop(s, xal_skip_shebang(s, n), n, True))(al_len(s))
            if ((bytes_find_byte(s, 0, 124) >= 0) or (string_find(string_downcase(s), "defmacro", 0) >= 0))
            else None
        )
        if al_truthy(s)
        else None
    )

# Check all TOCTOU-verified manifest sources (reusing in-memory src-map when present) to see if any unit contains a defmacro.
# !caps: (!fs-ro !try)
def xal_any_has_defmacro_loop_with(fstats, src_map):
    if (fstats is None):
        return (None, None)
    else:
        fs = head(fstats)
        idx = al_at(fs, 0)
        p = al_at(fs, 1)
        h16 = al_at(fs, 4)
        cached = (src_map.get(idx) if al_truthy(src_map) else None)
        src = (cached if al_truthy(cached) else xal_read_matching_source(p, h16))
        if (src is None):
            return (None, ("Source changed during XAO build: " + p))
        elif al_truthy(xal_may_have_defmacro_p(src)):
            return (True, None)
        else:
            return xal_any_has_defmacro_loop_with(tail(fstats), src_map)

# Read every manifest unit source (reusing in-memory src-map when present, verified against scan-time SHA-256), returning digests and sources in order.
# !caps: (!fs-ro !try)
def xal_package_unit_srcs_loop_with(fstats: XalVeclist, src_map, shas_rev: XalStrlist, srcs_rev: XalStrlist):
    if (fstats is None):
        return (reverse(shas_rev), reverse(srcs_rev), None)
    else:
        fs = head(fstats)
        idx = al_at(fs, 0)
        p = al_at(fs, 1)
        h16 = al_at(fs, 4)
        cached = (src_map.get(idx) if al_truthy(src_map) else None)
        src = (cached if al_truthy(cached) else xal_read_matching_source(p, h16))
        if (src is None):
            return (None, None, ("Source changed during XAO build: " + p))
        else:
            return xal_package_unit_srcs_loop_with(tail(fstats), src_map, cons(h16, shas_rev), cons(src, srcs_rev))

# Read every manifest unit source (verified against its scan-time SHA-256), returning the digests and sources in order.
# !caps: (!fs-ro !try)
def xal_package_unit_srcs_loop(fstats: XalVeclist, shas_rev: XalStrlist, srcs_rev: XalStrlist):
    return xal_package_unit_srcs_loop_with(fstats, None, shas_rev, srcs_rev)

# Extract all lowercase macro names defined inside parsed XAO macro prelude items, returning nil on non-standard items.
def xal_prelude_macro_names_loop(items, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        if (pairp(it) and symbolp(head(it))):
            tag = string_downcase(str(head(it)))
            if (al_equal(tag, "xao-pre-item") and
                pairp(tail(it)) and
                pairp(tail(tail(it))) and
                (tail(tail(tail(it))) is None)):
                form = nth(2, it)
                if (pairp(form) and
                    symbolp(head(form)) and
                    al_equal(string_downcase(str(head(form))), "defmacro") and
                    pairp(tail(form)) and
                    symbolp(nth(1, form))):
                    return xal_prelude_macro_names_loop(tail(items), map_put(acc, string_downcase(str(nth(1, form))), True))
                else:
                    return xal_prelude_macro_names_loop(tail(items), acc)
            elif (al_equal(tag, "xao-pre-alias") or
                (al_equal(tag, "xao-pre-types") and pairp(tail(it)) and (tail(tail(it)) is None)) or
                (al_equal(tag, "xao-pre-mods") and pairp(tail(it)) and (tail(tail(it)) is None))):
                return xal_prelude_macro_names_loop(tail(items), acc)
            else:
                return None
        else:
            return None

# Parse cached macro prelude text into a lowercase macro-name set, or return nil to force conservative full expansion.
# !caps: !try
def xal_prelude_macro_names(pre_txt):
    pr = xal_dup_parse(pre_txt)
    if al_truthy(head(pr)):
        return xal_prelude_macro_names_loop(tail(pr), {})
    else:
        return None

# Conservatively scan a unit's source for defmacro/module/import/__xam_*/escapes/control bytes or any macro name in pmset.
def xal_unit_needs_mexp_loop(s, i, n, pmset):
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 10) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xal_unit_needs_mexp_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, pmset)
        elif (c < 32):
            return True
        elif al_num_eq(c, 59):
            return xal_unit_needs_mexp_loop(s, xal_mac_skip_cmt(s, al_wrap((i + 1)), n), n, pmset)
        elif al_num_eq(c, 34):
            return xal_unit_needs_mexp_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, pmset)
        elif (al_num_eq(c, 124) or al_num_eq(c, 92)):
            return True
        elif al_truthy(xal_prescan_delim_p(c)):
            return xal_unit_needs_mexp_loop(s, al_wrap((i + 1)), n, pmset)
        else:
            e = xal_prescan_atom_end(s, i, n)
            if ((e < n) and
                (al_num_eq(al_at(s, e), 124) or
                    al_num_eq(al_at(s, e), 92) or
                    ((al_at(s, e) < 32) and
                        (not (al_num_eq(al_at(s, e), 9) or al_num_eq(al_at(s, e), 10) or al_num_eq(al_at(s, e), 13)))))):
                return True
            else:
                tok = string_downcase(al_sub(s, i, e))
                tl = al_len(tok)
                if (al_equal(tok, "defmacro") or al_equal(tok, "module") or al_equal(tok, "import")):
                    return True
                elif ((tl >= 6) and al_truthy(string_eq_at(tok, 0, "__xam_"))):
                    return True
                elif (tok in pmset):
                    return True
                else:
                    return xal_unit_needs_mexp_loop(s, e, n, pmset)

# Return true if a unit may require xa-xao-expand-unit against prelude macro set pmset (nil pmset forces conservative true).
def xal_unit_needs_mexp_p(src, pmset):
    if ((pmset is None) or (src is None)):
        return True
    else:
        n = al_len(src)
        return xal_unit_needs_mexp_loop(src, xal_skip_shebang(src, n), n, pmset)

# Compute the content-addressed cache path ('xme_<sha256>.xme') for one macro-expanded unit using narrow keys.
def xal_xme_path_narrow(cache_dir: str, comp_key: str, idx: int, src_sha: str, types_sha: str, mac_sha: str, mods_sha: str) -> str:
    return xal_path_join(
        cache_dir,
        ("xme_" + xal_sha256_multi_hex([comp_key, "xme6", str(idx), src_sha, types_sha, mac_sha, mods_sha]) + ".xme")
    )

# Index `(mname exps typs nullaries macs)` entries of `(xao-pre-mods (...))` into `lowercase-mname -> formatted-entry`.
def xal_index_pre_mod_entries(ents, acc):
    if (not pairp(ents)):
        return acc
    else:
        e = head(ents)
        return xal_index_pre_mod_entries(tail(ents), (
            map_put(acc, string_downcase(head(e)), format_sexp(e))
            if (pairp(e) and stringp(head(e)))
            else acc
        ))

# Partition parsed macro prelude forms into `(types-sha mod-map all-mods-sha mac-items-sha)` for narrow `.xme` keys.
def xal_split_prelude_parts(items, types_sha, mod_map, all_mods_sha, mac_acc):
    if (not pairp(items)):
        return [types_sha, mod_map, all_mods_sha, xal_sha256_multi_hex(reverse(mac_acc))]
    else:
        it = head(items)
        if (pairp(it) and symbolp(head(it))):
            tag = string_downcase(str(head(it)))
            if (al_equal(tag, "xao-pre-types") and pairp(tail(it)) and (tail(tail(it)) is None)):
                return xal_split_prelude_parts(tail(items), xal_sha256_hex(format_sexp(it)), mod_map, all_mods_sha, mac_acc)
            elif (al_equal(tag, "xao-pre-mods") and pairp(tail(it)) and (tail(tail(it)) is None)):
                return xal_split_prelude_parts(tail(items), types_sha, xal_index_pre_mod_entries(head(tail(it)), mod_map), xal_sha256_hex(format_sexp(it)), mac_acc)
            else:
                return xal_split_prelude_parts(tail(items), types_sha, mod_map, all_mods_sha, cons(format_sexp(it), mac_acc))
        else:
            return xal_split_prelude_parts(tail(items), types_sha, mod_map, all_mods_sha, cons(format_sexp(it), mac_acc))

# Parse `pre-txt` into its narrow-key prelude components; falls back cleanly to hashing full `pre-txt` if unparsable.
# !caps: !try
def xal_split_prelude(pre_txt: str, pre_sha: str) -> list[Any]:
    pr = xal_dup_parse(pre_txt)
    if al_truthy(head(pr)):
        return xal_split_prelude_parts(tail(pr), "", {}, "", None)
    else:
        return [pre_sha, {}, pre_sha, pre_sha]

# Scan a unit's source for `(module ...)`, `(import M ...)`, and `M/...` references to modules in `mod-map`.
# Returns `(values has-mod-imp ref-set conservative-p)`.
def xal_unit_mod_refs_loop(s: str, i: int, n: int, mod_map: dict[str, str], after_lp: bool, want_imp: bool, has_mi: bool, refs: XalStrset):
    if (i >= n):
        return (has_mi, refs, None)
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 10) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xal_unit_mod_refs_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, mod_map, after_lp, want_imp, has_mi, refs)
        elif (c < 32):
            return (True, refs, True)
        elif al_num_eq(c, 59):
            return xal_unit_mod_refs_loop(s, xal_mac_skip_cmt(s, al_wrap((i + 1)), n), n, mod_map, after_lp, want_imp, has_mi, refs)
        elif al_num_eq(c, 34):
            return xal_unit_mod_refs_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, mod_map, None, None, has_mi, refs)
        elif (al_num_eq(c, 124) or al_num_eq(c, 92)):
            return (True, refs, True)
        elif al_num_eq(c, 40):
            return xal_unit_mod_refs_loop(s, al_wrap((i + 1)), n, mod_map, True, None, has_mi, refs)
        elif al_truthy(xal_prescan_delim_p(c)):
            return xal_unit_mod_refs_loop(s, al_wrap((i + 1)), n, mod_map, None, None, has_mi, refs)
        else:
            e = xal_prescan_atom_end(s, i, n)
            if ((e < n) and
                (al_num_eq(al_at(s, e), 124) or
                    al_num_eq(al_at(s, e), 92) or
                    ((al_at(s, e) < 32) and
                        (not (al_num_eq(al_at(s, e), 9) or al_num_eq(al_at(s, e), 10) or al_num_eq(al_at(s, e), 13)))))):
                return (True, refs, True)
            else:
                tok = string_downcase(al_sub(s, i, e))
                sl = string_find(tok, "/", 0)
                pfx = (al_sub(tok, 0, sl) if (sl > 0) else "")
                refs1 = (map_put(refs, tok, True) if al_truthy(want_imp) else refs)
                refs2 = (map_put(refs1, pfx, True) if ((sl > 0) and (pfx in mod_map)) else refs1)
                is_imp = (al_equal(tok, "import") if al_truthy(after_lp) else None)
                is_mod = (al_equal(tok, "module") if al_truthy(after_lp) else None)
                return xal_unit_mod_refs_loop(s, e, n, mod_map, None, is_imp, (has_mi if al_truthy(has_mi) else (is_imp if al_truthy(is_imp) else is_mod)), refs2)

# Compute narrow `(values unit-types-sha unit-mods-sha)` for one unit against `pre-parts`.
def xal_unit_narrow_pre_shas(src: str, pre_parts: list[Any]):
    types_sha = al_at(pre_parts, 0)
    mod_map = al_at(pre_parts, 1)
    all_mods_sha = al_at(pre_parts, 2)
    n = al_len(src)
    has_mi, refs, cons_p = xal_unit_mod_refs_loop(src, xal_skip_shebang(src, n), n, mod_map, None, None, None, {})
    if (not al_truthy(has_mi)):
        return ("", "")
    elif al_truthy(cons_p):
        return (types_sha, all_mods_sha)
    else:
        ks = xal_sort_str_list(map_keys(refs))
        ms = xal_ref_mod_entries_loop(ks, mod_map, None)
        return (types_sha, ("" if (ms is None) else xal_sha256_multi_hex(ms)))

# Collect deterministic `"mname:entry"` strings for sorted referenced module names `ks`.
def xal_ref_mod_entries_loop(ks: XalStrlist, mod_map: dict[str, str], acc: XalStrlist) -> XalStrlist:
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xal_ref_mod_entries_loop(tail(ks), mod_map, cons((k + ":" + al_map_get_or(mod_map, k, "")), acc))

# Return the index of the first `/` byte in `s[i..n)`, or -1 if absent.
# local
def xal_first_slash(s: str, i: int, n: int) -> int:
    if (i >= n):
        return -1
    elif al_num_eq(al_at(s, i), 47):
        return i
    else:
        return xal_first_slash(s, al_wrap((i + 1)), n)

# Insert lowercased macro name `nm` plus its suffixes after the first and last `/` (if qualified) into `acc`.
# local
def xal_pre_add_mac_name(nm: str, acc: XalStrset) -> XalStrset:
    low = string_downcase(nm)
    n = al_len(low)
    a1 = map_put(acc, low, True)
    sf = xal_first_slash(low, 0, n)
    a2 = (
        map_put(a1, al_sub(low, al_wrap((sf + 1)), n), True)
        if ((sf > 0) and (al_wrap((sf + 1)) < n))
        else a1
    )
    sl = xal_xif_last_slash(low, 0, n, -1)
    if ((sl > 0) and (al_wrap((sl + 1)) < n) and (not al_num_eq(sl, sf))):
        return map_put(a2, al_sub(low, al_wrap((sl + 1)), n), True)
    else:
        return a2

# Insert all exported macro names of one module `mnm` into `acc` (both `mnm/mac` and bare `mac`).
# local
def xal_pre_add_mod_macs(mnm: str, macs, acc: XalStrset) -> XalStrset:
    if (not pairp(macs)):
        return acc
    else:
        m = head(macs)
        return xal_pre_add_mod_macs(mnm, tail(macs), (xal_pre_add_mac_name((mnm + "/" + m), acc) if stringp(m) else acc))

# Collect all exported macro names from `(xao-pre-mods (...))` entries into `acc`.
# local
def xal_pre_collect_mods_macs(ms, acc: XalStrset) -> XalStrset:
    if (not pairp(ms)):
        return acc
    else:
        e = head(ms)
        mnm = (string_downcase(head(e)) if (pairp(e) and stringp(head(e))) else "")
        macs = (nth(4, e) if (pairp(e) and (xal_list_len(e) >= 5)) else None)
        return xal_pre_collect_mods_macs(tail(ms), (xal_pre_add_mod_macs(mnm, macs, acc) if ((al_len(mnm) > 0) and pairp(macs)) else acc))

# Scan parsed prelude forms to build a header-only prelude `(xao-pre-types + xao-pre-mods)` and the complete set of
# prelude macro names (qualified and bare); fails closed returning nil on `xao-pre-alias`, non-`__xam_` helper defs,
# or any unrecognized prelude form.
# local
def xal_pre_hdr_scan(items, hdr_rev, mnames: XalStrset, has_items: bool):
    if (items is None):
        if (al_truthy(has_items) and (not (hdr_rev is None))):
            return [xal_format_sexp_lines(reverse(hdr_rev), None), mnames]
        else:
            return None
    else:
        it = head(items)
        if (pairp(it) and symbolp(head(it))):
            tag = string_downcase(str(head(it)))
            if (al_equal(tag, "xao-pre-types") and pairp(tail(it)) and (tail(tail(it)) is None)):
                return xal_pre_hdr_scan(tail(items), cons(it, hdr_rev), mnames, has_items)
            elif (al_equal(tag, "xao-pre-mods") and pairp(tail(it)) and (tail(tail(it)) is None)):
                return xal_pre_hdr_scan(tail(items), cons(it, hdr_rev), xal_pre_collect_mods_macs(head(tail(it)), mnames), has_items)
            elif (al_equal(tag, "xao-pre-item") and
                pairp(tail(it)) and
                pairp(tail(tail(it))) and
                (tail(tail(tail(it))) is None)):
                fm = nth(2, it)
                if (pairp(fm) and symbolp(head(fm)) and pairp(tail(fm)) and symbolp(nth(1, fm))):
                    ft = string_downcase(str(head(fm)))
                    fn = string_downcase(str(nth(1, fm)))
                    if al_equal(ft, "defmacro"):
                        return xal_pre_hdr_scan(tail(items), hdr_rev, xal_pre_add_mac_name(fn, mnames), True)
                    elif ((al_equal(ft, "def") or al_equal(ft, "def-") or al_equal(ft, "defun")) and
                        (al_len(fn) >= 6) and
                        al_truthy(string_eq_at(fn, 0, "__xam_"))):
                        return xal_pre_hdr_scan(tail(items), hdr_rev, mnames, True)
                    else:
                        return None
                else:
                    return None
            else:
                return None
        else:
            return None

# Build `#(hdr-pre-txt mnames)` for macro-free unit fast-path expansion, or nil to stay on the full prelude.
# local
# !caps: !try
def xal_pre_hdr_info(pre_txt: str):
    pr = xal_dup_parse(pre_txt)
    if al_truthy(head(pr)):
        return xal_pre_hdr_scan(tail(pr), None, {}, None)
    else:
        return None

# Return true when `tok` (or its suffix after its first or last `/`) matches a prelude macro name in `mnames`.
# local
def xal_tok_hits_mac_p(tok: str, tl: int, mnames: XalStrset) -> bool:
    if (tok in mnames):
        return True
    else:
        sf = xal_first_slash(tok, 0, tl)
        if (sf <= 0):
            return None
        else:
            return (
                True
                if ((al_wrap((sf + 1)) < tl) and (al_sub(tok, al_wrap((sf + 1)), tl) in mnames))
                else (
                    lambda sl:
                        (
                            al_bool((sl > sf)) and
                            (al_bool((al_wrap((sl + 1)) < tl)) and al_bool((al_sub(tok, al_wrap((sl + 1)), tl) in mnames)))
                        )
                )(xal_xif_last_slash(tok, 0, tl, -1))
            )

# Fail-closed lexical scan testing whether a unit may invoke any prelude macro in `mnames` in head position `(<mac> ...)`
# (or in any position if the unit uses `(->> ...)` or `(progn ...)`), or contains `defmacro`, `macroexpand`,
# `load`/`include`/`require`, `__xam_*`, `|...|`, `#|`, `\`, or control bytes. Non-head tokens like return-type `->`
# never trigger false positives unless `(->> ...)` or `(progn ...)` also appears.
# local
def xal_unit_uses_pre_macros_loop(s: str, i: int, n: int, mnames: XalStrset, after_lp: bool, has_thr: bool, any_hit: bool) -> bool:
    if (i >= n):
        return (any_hit if al_truthy(has_thr) else None)
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 10) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xal_unit_uses_pre_macros_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, mnames, after_lp, has_thr, any_hit)
        elif (c < 32):
            return True
        elif al_num_eq(c, 59):
            return xal_unit_uses_pre_macros_loop(s, xal_mac_skip_cmt(s, al_wrap((i + 1)), n), n, mnames, after_lp, has_thr, any_hit)
        elif al_num_eq(c, 34):
            return xal_unit_uses_pre_macros_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, mnames, None, has_thr, any_hit)
        elif (al_num_eq(c, 35) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 124)):
            return True
        elif (al_num_eq(c, 124) or al_num_eq(c, 92)):
            return True
        elif (al_num_eq(c, 44) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 64)):
            return xal_unit_uses_pre_macros_loop(s, al_wrap((i + 2)), n, mnames, None, has_thr, any_hit)
        elif al_num_eq(c, 40):
            return xal_unit_uses_pre_macros_loop(s, al_wrap((i + 1)), n, mnames, True, has_thr, any_hit)
        elif al_truthy(xal_prescan_delim_p(c)):
            return xal_unit_uses_pre_macros_loop(s, al_wrap((i + 1)), n, mnames, None, has_thr, any_hit)
        else:
            e = xal_prescan_atom_end(s, i, n)
            if ((e < n) and
                (al_num_eq(al_at(s, e), 124) or
                    al_num_eq(al_at(s, e), 92) or
                    ((al_at(s, e) < 32) and
                        (not (al_num_eq(al_at(s, e), 9) or al_num_eq(al_at(s, e), 10) or al_num_eq(al_at(s, e), 13)))))):
                return True
            else:
                tok = string_downcase(al_sub(s, i, e))
                tl = al_len(tok)
                mhit = xal_tok_hits_mac_p(tok, tl, mnames)
                if (al_equal(tok, "defmacro") or al_equal(tok, "macroexpand")):
                    return True
                elif (al_truthy(after_lp) and
                    (al_equal(tok, "load") or al_equal(tok, "include") or al_equal(tok, "require"))):
                    return True
                elif ((tl >= 6) and al_truthy(string_eq_at(tok, 0, "__xam_"))):
                    return True
                elif (al_truthy(mhit) and (al_truthy(after_lp) or al_truthy(has_thr))):
                    return True
                elif (al_truthy(after_lp) and (al_equal(tok, "->>") or al_equal(tok, "progn"))):
                    if al_truthy(any_hit):
                        return True
                    else:
                        return xal_unit_uses_pre_macros_loop(s, e, n, mnames, None, True, None)
                else:
                    return xal_unit_uses_pre_macros_loop(s, e, n, mnames, None, has_thr, (any_hit if al_truthy(any_hit) else mhit))

# Return true if `src` may reference any macro in `mnames` (nil `mnames` forces conservative true).
# local
def xal_unit_uses_pre_macros_p(src: Any, mnames) -> bool:
    if ((mnames is None) or (src is None)):
        return True
    else:
        n = al_len(src)
        return xal_unit_uses_pre_macros_loop(src, xal_skip_shebang(src, n), n, mnames, None, None, None)

# Probe HMAC-authenticated .xme expanded units (keyed narrowly on imported module sigs + macro items, using the
# header-only prelude `hdr-ctx` for provably macro-free units to avoid JIT-compiling unused prelude macros) and enqueue parallel 'mexp' jobs for misses.
# !caps: (!fs-ro !try)
def xal_xme_collect_loop_ex(fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, pmset, pre_path: str, pre_sha: str, pre_parts: list[Any], hdr_ctx, comp_key: str, cache_dir: str, compiler_bin: str, secret: str, queued: XalStrset, jobs_rev: XalVeclist, entries_rev: list[Any], need_hdr: bool):
    if (fstats is None):
        return (reverse(jobs_rev), reverse(entries_rev), need_hdr)
    else:
        fs = head(fstats)
        idx = al_at(fs, 0)
        p = al_at(fs, 1)
        sz = al_at(fs, 2)
        h16 = al_at(fs, 4)
        src_sha = head(src_shas)
        src = head(srcs)
        if (not al_truthy(xal_unit_needs_mexp_p(src, pmset))):
            return xal_xme_collect_loop_ex(tail(fstats), tail(src_shas), tail(srcs), pmset, pre_path, pre_sha, pre_parts, hdr_ctx, comp_key, cache_dir, compiler_bin, secret, queued, jobs_rev, cons(cons(None, fs), entries_rev), need_hdr)
        else:
            u_types_sha, u_mods_sha = xal_unit_narrow_pre_shas(src, pre_parts)
            use_hdr = (
                al_bool((not (hdr_ctx is None))) and
                al_bool((not al_truthy(xal_unit_uses_pre_macros_p(src, al_at(hdr_ctx, 2)))))
            )
            eff_mac_sha = ("nomac" if al_truthy(use_hdr) else al_at(pre_parts, 3))
            eff_pre_path = (al_at(hdr_ctx, 0) if al_truthy(use_hdr) else pre_path)
            eff_pre_sha = (al_at(hdr_ctx, 1) if al_truthy(use_hdr) else pre_sha)
            xp = xal_xme_path_narrow(cache_dir, comp_key, idx, src_sha, u_types_sha, eff_mac_sha, u_mods_sha)
            need = (al_bool((not (xp in queued))) and al_bool((not al_truthy(xal_authentic_p(secret, xp)))))
            queued2 = (map_put(queued, xp, True) if al_truthy(need) else queued)
            jobs2 = (
                cons(
                    [
                        sym("mexp"),
                        compiler_bin,
                        p,
                        eff_pre_path,
                        [cache_dir, idx, h16, src_sha, eff_pre_sha, comp_key],
                        xp,
                        sz,
                        secret
                    ],
                    jobs_rev
                )
                if al_truthy(need)
                else jobs_rev
            )
            return xal_xme_collect_loop_ex(tail(fstats), tail(src_shas), tail(srcs), pmset, pre_path, pre_sha, pre_parts, hdr_ctx, comp_key, cache_dir, compiler_bin, secret, queued2, jobs2, cons(cons(True, xp), entries_rev), (need_hdr if al_truthy(need_hdr) else (use_hdr if al_truthy(need) else None)))

# Probe HMAC-authenticated .xme expanded units (compatibility wrapper without header-only prelude fast path).
# !caps: (!fs-ro !try)
def xal_xme_collect_loop(fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, pmset, pre_path: str, pre_sha: str, pre_parts: list[Any], comp_key: str, cache_dir: str, compiler_bin: str, secret: str, queued: XalStrset, jobs_rev: XalVeclist, entries_rev: list[Any]):
    jobs, entries, _nh = xal_xme_collect_loop_ex(fstats, src_shas, srcs, pmset, pre_path, pre_sha, pre_parts, None, comp_key, cache_dir, compiler_bin, secret, queued, jobs_rev, entries_rev, None)
    return (jobs, entries)

# Authenticate and hash cached .xme expanded units while collecting per-unit wave-defined macro and unqualified
# import owners from each authenticated `.xme` header and passing skipped no-op unit fstats through directly.
# !caps: (!fs-ro !try)
def xal_xme_load_fstats(entries: list[Any], secret: str, idx: int, paths_rev: XalStrlist, fstats_rev: XalVeclist, mowners: dict[str, int], iowners: dict[str, int]):
    if (entries is None):
        return (reverse(paths_rev), reverse(fstats_rev), mowners, iowners, None)
    else:
        ent = head(entries)
        if (head(ent) is None):
            fs = tail(ent)
            return xal_xme_load_fstats(tail(entries), secret, al_wrap((idx + 1)), cons(al_at(fs, 1), paths_rev), cons(fs, fstats_rev), mowners, iowners)
        else:
            xp = tail(ent)
            txt = xal_read_authentic(secret, xp)
            if (txt is None):
                return (None, None, {}, {}, ("Cannot read cached macro expansion: " + xp))
            else:
                meta = xal_parse_xme_meta(txt)
                if (meta is None):
                    return (None, None, {}, {}, ("Malformed cached macro expansion metadata: " + xp))
                else:
                    return xal_xme_load_fstats(tail(entries), secret, al_wrap((idx + 1)), cons(xp, paths_rev), cons([idx, xp, al_len(txt), 0, xal_hash16(txt)], fstats_rev), xal_put_owner(head(meta), idx, mowners), xal_put_owner(tail(meta), idx, iowners))

# Compute the per-unit prelude slice cache path (`xpu_<sha256>.xpu`), mixing unit index only when `defmacro` may appear.
def xal_upre_path(cache_dir: str, comp_key: str, idx: int, src_sha: str, may_mac: bool) -> str:
    parts = ([comp_key, "xpu4", str(idx), src_sha] if al_truthy(may_mac) else [comp_key, "xpu4", src_sha])
    return xal_path_join(cache_dir, ("xpu_" + xal_sha256_multi_hex(parts) + ".xpu"))

# Validate and parse one cached `(xao-unit-pre types mods has-exp self-items need-full pub-defs ext-refs)` record.
# !caps: !try
def xal_parse_upre(txt: str):
    r = try_parse_lisp(txt)
    if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1)) and (tail(al_at(r, 1)) is None)):
        f = head(al_at(r, 1))
        if (pairp(f) and
            al_truthy(xal_xif_proper_list_p(f)) and
            al_num_eq(xal_list_len(f), 8) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "xao-unit-pre")):
            return f
        else:
            return None
    else:
        return None

# Clean up temporary files created by a failed or aborted `'upre` job.
# !caps: !fs
def xal_cleanup_upre_tmps(job: list[Any], ts: str):
    meta = al_at(job, 4)
    cdir = al_at(meta, 0)
    idx = al_at(meta, 1)
    suffix = ("p" + str(idx) + "_" + ts + ".aln")
    sys_unlink(xal_path_join(cdir, (".tmp_upresrc_" + suffix)))
    sys_unlink(xal_path_join(cdir, (".tmp_upreout_" + suffix)))
    return xal_cleanup_atomic_tmps(al_at(job, 5), ("upre" + str(idx)), ts)

# Execute a `'upre` job: verify source, run `xa-xao-unit-prelude-slice`, validate, and HMAC-cache `.xpu`.
# !caps: (!io !fs !exec)
def xal_exec_upre_job_nt(job: list[Any], ts: str):
    comp = al_at(job, 1)
    src_path = al_at(job, 2)
    meta = al_at(job, 4)
    out = al_at(job, 5)
    secret = al_at(job, 7)
    cdir = al_at(meta, 0)
    idx = al_at(meta, 1)
    src_h16 = al_at(meta, 2)
    src_sha = al_at(meta, 3)
    source = xal_read_matching_source_notry(src_path, src_h16)
    suffix = ("p" + str(idx) + "_" + ts + ".aln")
    src_tmp = xal_path_join(cdir, (".tmp_upresrc_" + suffix))
    out_tmp = xal_path_join(cdir, (".tmp_upreout_" + suffix))
    if ((source is None) or (not al_equal(xal_sha256_hex(source), src_sha))):
        return ("Source changed during XAO build: " + src_path)
    else:
        bytes_write_file(source, src_tmp, 420)
        res = sys_exec(
            [
                comp,
                "--call",
                "xa-xao-unit-prelude-slice",
                "--aln-file-arg",
                src_tmp,
                "--arg",
                str(idx),
                "--format-program",
                "--out",
                out_tmp
            ],
            ""
        )
        rc = head(res)
        sys_unlink(src_tmp)
        if (not al_num_eq(rc, 0)):
            sys_unlink(out_tmp)
            if al_truthy(xal_xao6_missing_err_p(head(tail(res)), nth(2, res))):
                return "__xal_upre_unsupported__"
            else:
                return bytes_concat(
                    [
                        "Compiler failed for ",
                        src_path,
                        " (prelude slice, rc=",
                        str(rc),
                        "):\nstdout: ",
                        xal_tail_str(head(tail(res)), 800),
                        "\nstderr: ",
                        xal_tail_str(nth(2, res), 800)
                    ]
                )
        else:
            st = sys_stat(out_tmp)
            if ((st is None) or (head(st) <= 0)):
                sys_unlink(out_tmp)
                return ("Compiler produced empty prelude slice for " + src_path)
            else:
                txt = read_file(out_tmp)
                sys_unlink(out_tmp)
                if (xal_parse_upre(txt) is None):
                    return ("Compiler produced malformed prelude slice for " + src_path)
                elif al_truthy(xal_atomic_write_auth_ts(secret, txt, out, 420, ("upre" + str(idx)), ts)):
                    return None
                else:
                    return ("Failed writing prelude slice for " + src_path)

# Probe cached per-unit `.xpu` slices and queue parallel `'upre` jobs for misses.
# !caps: (!fs-ro !try)
def xal_upre_collect_loop(fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, comp_key: str, cache_dir: str, compiler_bin: str, secret: str, queued: XalStrset, jobs_rev: XalVeclist, entries_rev: list[Any]):
    if (fstats is None):
        return (reverse(jobs_rev), reverse(entries_rev))
    else:
        fs = head(fstats)
        idx = al_at(fs, 0)
        p = al_at(fs, 1)
        sz = al_at(fs, 2)
        h16 = al_at(fs, 4)
        src_sha = head(src_shas)
        src = head(srcs)
        xp = xal_upre_path(cache_dir, comp_key, idx, src_sha, xal_may_have_defmacro_p(src))
        hit = xal_read_authentic(secret, xp)
        if al_truthy(hit):
            return xal_upre_collect_loop(tail(fstats), tail(src_shas), tail(srcs), comp_key, cache_dir, compiler_bin, secret, queued, jobs_rev, cons(cons(sym("hit"), hit), entries_rev))
        else:
            need = al_bool((not (xp in queued)))
            queued2 = (map_put(queued, xp, True) if al_truthy(need) else queued)
            jobs2 = (
                cons([sym("upre"), compiler_bin, p, None, [cache_dir, idx, h16, src_sha], xp, sz, secret], jobs_rev)
                if al_truthy(need)
                else jobs_rev
            )
            return xal_upre_collect_loop(tail(fstats), tail(src_shas), tail(srcs), comp_key, cache_dir, compiler_bin, secret, queued2, jobs2, cons(cons(sym("miss"), xp), entries_rev))

# Merge `(name arity)` type pairs into `tmap` (last definition wins, matching `xa-xao-prescan-types`).
def xal_upre_merge_types(ts, tmap):
    if (not pairp(ts)):
        return tmap
    else:
        e = head(ts)
        nm = (string_downcase(head(e)) if (pairp(e) and stringp(head(e))) else "")
        return xal_upre_merge_types(tail(ts), (tmap if al_num_eq(al_len(nm), 0) else map_put(tmap, nm, e)))

# Convert a merged type-entry map into a deterministically sorted list of `(name arity)` pairs.
def xal_upre_types_list(ks: XalStrlist, tmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xal_upre_types_list(tail(ks), tmap, cons(tmap.get(head(ks)), acc))

# Insert a list of lowercase symbol names into a set map.
def xal_upre_put_strs(xs, acc):
    if (not pairp(xs)):
        return acc
    else:
        return xal_upre_put_strs(tail(xs), (map_put(acc, string_downcase(head(xs)), True) if stringp(head(xs)) else acc))

# Insert qualified `mname/exp` names for each module's export list into `pub-set`.
def xal_upre_put_mod_pubs(ms, pub_set):
    if (not pairp(ms)):
        return pub_set
    else:
        e = head(ms)
        mnm = (string_downcase(head(e)) if (pairp(e) and stringp(head(e))) else "")
        exps = (head(tail(e)) if (pairp(e) and pairp(tail(e))) else None)
        return xal_upre_put_mod_pubs(tail(ms), (pub_set if al_num_eq(al_len(mnm), 0) else xal_upre_put_mod_exps(mnm, exps, pub_set)))

# Insert `mnm/exp` and `@t:mnm/exp` entries for one module's export list into `pub-set`.
def xal_upre_put_mod_exps(mnm: str, exps, pub_set):
    if (not pairp(exps)):
        return pub_set
    else:
        return xal_upre_put_mod_exps(mnm, tail(exps), (
            (
                lambda q:
                    map_put(map_put(pub_set, q, True), ("@t:" + q), True)
            )((mnm + "/" + string_downcase(head(exps))))
            if stringp(head(exps))
            else pub_set
        ))

# Return true if any external macro reference in `refs` matches a public definition in `pub-set`.
def xal_upre_refs_hit_pub_p(refs: XalStrlist, pub_set) -> bool:
    if (refs is None):
        return None
    elif (head(refs) in pub_set):
        return True
    else:
        return xal_upre_refs_hit_pub_p(tail(refs), pub_set)

# Merge `(mname exps typs nullaries macs)` entries from one unit slice, rejecting duplicate module names.
def xal_upre_merge_mods(ms, seen, acc_rev):
    if (not pairp(ms)):
        return (seen, acc_rev, None)
    else:
        e = head(ms)
        nm = (string_downcase(head(e)) if (pairp(e) and stringp(head(e))) else "")
        if al_num_eq(al_len(nm), 0):
            return xal_upre_merge_mods(tail(ms), seen, acc_rev)
        elif (nm in seen):
            return (seen, acc_rev, ("Module error: duplicate module " + nm))
        else:
            return xal_upre_merge_mods(tail(ms), map_put(seen, nm, True), cons(e, acc_rev))

# Merge self-contained `xao-pre-item`/`xao-pre-alias` items, flagging duplicate exported macro names as `dup-p`.
def xal_upre_merge_items(items, mseen, acc_rev, dup_p):
    if (not pairp(items)):
        return (mseen, acc_rev, dup_p)
    else:
        it = head(items)
        is_mac = (
            (
                (
                    (
                        (
                            (
                                lambda fm:
                                    (
                                        pairp(fm) and
                                        (
                                            symbolp(head(fm)) and
                                            (
                                                al_equal(string_downcase(str(head(fm))), "defmacro") and
                                                (pairp(tail(fm)) and symbolp(nth(1, fm)))
                                            )
                                        )
                                    )
                            )(nth(2, it))
                            if pairp(tail(tail(it)))
                            else None
                        )
                        if pairp(tail(it))
                        else None
                    )
                    if al_equal(string_downcase(str(head(it))), "xao-pre-item")
                    else None
                )
                if symbolp(head(it))
                else None
            )
            if pairp(it)
            else None
        )
        mnm = (string_downcase(str(nth(1, nth(2, it)))) if al_truthy(is_mac) else "")
        if (al_truthy(is_mac) and (mnm in mseen)):
            return xal_upre_merge_items(tail(items), mseen, cons(it, acc_rev), True)
        else:
            return xal_upre_merge_items(tail(items), (map_put(mseen, mnm, True) if al_truthy(is_mac) else mseen), cons(it, acc_rev), dup_p)

# Format a list of S-expressions separated by newlines.
def xal_format_sexp_lines(xs, acc) -> str:
    if (xs is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_format_sexp_lines(tail(xs), cons("\n", cons(format_sexp(head(xs)), acc)))

# Load and merge all cached `.xpu` slices; returns `(values status pre-txt err upres-info)` where `upres-info` is
# `#(upres-list types-list mods-list)` when `status` is `'full`, else nil.
# local
# !caps: (!fs-ro !try)
def xal_upre_load_merge_ex(entries, secret, tmap, mseen, mods_rev, macseen, items_rev, pub_set, ext_set, has_exp, need_full, upres_rev):
    if (entries is None):
        types_list = (
            None
            if al_num_eq(al_len(tmap), 0)
            else xal_upre_types_list(xal_sort_str_list(map_keys(tmap)), tmap, None)
        )
        mods_list = reverse(mods_rev)
        hit_pub = xal_upre_refs_hit_pub_p(map_keys(ext_set), pub_set)
        if (al_truthy(need_full) or al_truthy(hit_pub)):
            return (sym("full"), "", None, [reverse(upres_rev), types_list, mods_list])
        elif (not al_truthy(has_exp)):
            i1 = (None if (mods_list is None) else [[sym("xao-pre-mods"), mods_list]])
            i2 = (i1 if (types_list is None) else cons([sym("xao-pre-types"), types_list], i1))
            if (i2 is None):
                return (sym("empty"), "", None, None)
            else:
                return (sym("priv-only"), xal_format_sexp_lines(i2, None), None, None)
        else:
            i0 = reverse(items_rev)
            i1 = (i0 if (mods_list is None) else cons([sym("xao-pre-mods"), mods_list], i0))
            i2 = (i1 if (types_list is None) else cons([sym("xao-pre-types"), types_list], i1))
            return (sym("ok"), xal_format_sexp_lines(i2, None), None, None)
    else:
        ent = head(entries)
        txt = (tail(ent) if al_eq(head(ent), sym("hit")) else xal_read_authentic(secret, tail(ent)))
        if (txt is None):
            return (sym("full"), "", ("Cannot read cached prelude slice: " + ("<hit>" if al_eq(head(ent), sym("hit")) else tail(ent))), None)
        else:
            f = xal_parse_upre(txt)
            if (f is None):
                return (sym("full"), "", "Malformed cached prelude slice", None)
            else:
                tmap2 = xal_upre_merge_types(nth(1, f), tmap)
                mseen2, mods2, merr = xal_upre_merge_mods(nth(2, f), mseen, mods_rev)
                if al_truthy(merr):
                    return (sym("full"), "", merr, None)
                else:
                    macseen2, items2, dup_p = xal_upre_merge_items(nth(4, f), macseen, items_rev, None)
                    pub2 = xal_upre_put_mod_pubs(nth(2, f), xal_upre_put_strs(nth(6, f), pub_set))
                    ext2 = xal_upre_put_strs(nth(7, f), ext_set)
                    return xal_upre_load_merge_ex(tail(entries), secret, tmap2, mseen2, mods2, macseen2, items2, pub2, ext2, (has_exp if al_truthy(has_exp) else al_bool((not (nth(3, f) is None)))), (need_full if al_truthy(need_full) else (True if (not (nth(5, f) is None)) else dup_p)), cons(f, upres_rev))

# Insert a lowercased token (plus `@t:` and slash-split components for `mod/sym`) into `tok-set`.
# local
def xal_pre_add_tok(tok: str, tok_set: XalStrset) -> XalStrset:
    low = string_downcase(tok)
    s1 = map_put(map_put(tok_set, low, True), ("@t:" + low), True)
    sl = string_find(low, "/", 0)
    if ((sl > 0) and (al_wrap((sl + 1)) < al_len(low))):
        mod = al_sub(low, 0, sl)
        mem = al_sub(low, al_wrap((sl + 1)), al_len(low))
        return map_put(map_put(map_put(s1, mod, True), mem, True), ("@t:" + mem), True)
    else:
        return s1

# Linearly scan all symbol tokens in Alien source `s` (skipping comments and string literals) into `tok-set`.
# local
def xal_pre_scan_toks(s: str, i: int, n: int, tok_set: XalStrset) -> XalStrset:
    if (i >= n):
        return tok_set
    else:
        c = al_at(s, i)
        if al_truthy(xal_is_lisp_ws(c)):
            return xal_pre_scan_toks(s, bytes_skip_ws(s, i), n, tok_set)
        elif al_num_eq(c, 59):
            nl = bytes_find_byte(s, al_wrap((i + 1)), 10)
            if (nl < 0):
                return tok_set
            else:
                return xal_pre_scan_toks(s, al_wrap((nl + 1)), n, tok_set)
        elif al_num_eq(c, 34):
            return xal_pre_scan_toks(s, xal_skip_lisp_str(s, al_wrap((i + 1)), n), n, tok_set)
        elif al_num_eq(c, 124):
            e = xal_skip_bar_sym(s, al_wrap((i + 1)), n)
            raw = al_sub(s, i, e)
            nm = xal_bar_name(raw)
            return xal_pre_scan_toks(s, e, n, (xal_pre_add_tok(nm, tok_set) if (al_len(nm) > 0) else tok_set))
        elif (al_num_eq(c, 44) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 64)):
            return xal_pre_scan_toks(s, al_wrap((i + 2)), n, tok_set)
        elif al_truthy(xal_is_lisp_delim(c)):
            return xal_pre_scan_toks(s, al_wrap((i + 1)), n, tok_set)
        else:
            e, has_up = xal_scan_lisp_atom(s, i, n, None)
            tok = al_sub(s, i, e)
            return xal_pre_scan_toks(s, e, n, (
                xal_pre_add_tok((string_downcase(tok) if al_truthy(has_up) else tok), tok_set)
                if (al_len(tok) > 0)
                else tok_set
            ))

# Return true if any symbol in AST worklist `stk` equals `target` (case-insensitively).
# local
def xal_pre_ast_has_sym_p(stk: list[Any], target: str) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (symbolp(x) and (not (x is None)) and al_equal(string_downcase(str(x)), target)):
            return True
        elif pairp(x):
            return xal_pre_ast_has_sym_p(cons(head(x), cons(tail(x), rem)), target)
        elif vecp(x):
            return xal_pre_ast_has_sym_p(xal_pre_push_vec(x, 0, al_len(x), rem), target)
        else:
            return xal_pre_ast_has_sym_p(rem, target)

# Push vector elements onto an iterative AST worklist.
# local
def xal_pre_push_vec(v: list[Any], i: int, n: int, stk: list[Any]) -> list[Any]:
    if (i >= n):
        return stk
    else:
        return xal_pre_push_vec(v, al_wrap((i + 1)), n, cons(al_at(v, i), stk))

# Collect exported names of a `(module ...)` body from its `(export ...)` clauses (`'*` sentinel if wildcard).
# local
def xal_pre_mod_exp_set(body, acc):
    if (not pairp(body)):
        return acc
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "export")):
            syms = tail(f)
            if (pairp(syms) and symbolp(head(syms)) and al_equal(str(head(syms)), "*")):
                return sym("star")
            else:
                return xal_pre_mod_exp_set(tail(body), xal_pre_put_syms(syms, acc))
        else:
            return xal_pre_mod_exp_set(tail(body), acc)

# Insert lowercased symbols from `syms` into `acc`.
# local
def xal_pre_put_syms(syms, acc):
    if (not pairp(syms)):
        return acc
    else:
        s = head(syms)
        return xal_pre_put_syms(tail(syms), (map_put(acc, string_downcase(str(s)), True) if (symbolp(s) and (not (s is None))) else acc))

# Push elements of proper or dotted list `xs` onto AST worklist `stk` without treating list tails as call heads.
# local
def xal_pre_push_list(xs, stk: list[Any]) -> list[Any]:
    if (xs is None):
        return stk
    elif pairp(xs):
        return xal_pre_push_list(tail(xs), cons(head(xs), stk))
    else:
        return cons(xs, stk)

# True when lowercased call head `hn` can dynamically synthesize symbols from strings at macro-expand time.
# local
def xal_pre_dyn_sym_fn_p(hn: str) -> bool:
    return (
        al_equal(hn, "sym") or
        (
            al_equal(hn, "string-to-symbol") or
            (al_equal(hn, "parse-lisp") or al_equal(hn, "try-parse-lisp"))
        )
    )

# Return true if AST worklist `stk` calls `sym`/`string-to-symbol`/`parse-lisp`/`try-parse-lisp`
# (or passes any of them to `apply`/`funcall`), ignoring `sym` in type positions like `((name sym))` or `(list sym)`.
# local
def xal_pre_ast_calls_sym_p(stk: list[Any]) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if pairp(x):
            hd = head(x)
            if (symbolp(hd) and (not (hd is None))):
                hn = string_downcase(str(hd))
                if al_truthy(xal_pre_dyn_sym_fn_p(hn)):
                    return True
                elif (al_equal(hn, "funcall") or al_equal(hn, "apply")):
                    if (pairp(tail(x)) and
                        symbolp(head(tail(x))) and
                        (not (head(tail(x)) is None)) and
                        al_truthy(xal_pre_dyn_sym_fn_p(string_downcase(str(head(tail(x))))))):
                        return True
                    else:
                        return xal_pre_ast_calls_sym_p(xal_pre_push_list(tail(x), rem))
                else:
                    return xal_pre_ast_calls_sym_p(xal_pre_push_list(tail(x), rem))
            else:
                return xal_pre_ast_calls_sym_p(cons(hd, xal_pre_push_list(tail(x), rem)))
        elif vecp(x):
            return xal_pre_ast_calls_sym_p(xal_pre_push_vec(x, 0, al_len(x), rem))
        else:
            return xal_pre_ast_calls_sym_p(rem)

# Verify a macro-bearing unit has no macro-generating `defmacro` and track `(has-priv . has-sym)` across top-level & `(module ...)` forms.
# local
def xal_pre_forms_safe_p(forms, exp_set, in_mod: bool, has_priv: bool, has_sym: bool) -> tuple[bool, tuple[bool, bool]]:
    if (not pairp(forms)):
        return cons(al_bool((not (al_truthy(has_priv) and al_truthy(has_sym)))), cons(has_priv, has_sym))
    else:
        f = head(forms)
        if (not (pairp(f) and symbolp(head(f)))):
            return xal_pre_forms_safe_p(tail(forms), exp_set, in_mod, has_priv, (has_sym if al_truthy(has_sym) else xal_pre_ast_calls_sym_p([f])))
        else:
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "module") and pairp(tail(f))):
                es = xal_pre_mod_exp_set(tail(tail(f)), {})
                sub = xal_pre_forms_safe_p(tail(tail(f)), es, True, None, None)
                hp2 = (has_priv if al_truthy(has_priv) else head(tail(sub)))
                hs2 = (has_sym if al_truthy(has_sym) else tail(tail(sub)))
                if ((not al_truthy(head(sub))) or (al_truthy(hp2) and al_truthy(hs2))):
                    return cons(None, cons(True, True))
                else:
                    return xal_pre_forms_safe_p(tail(forms), exp_set, in_mod, hp2, hs2)
            elif al_equal(hn, "defmacro"):
                body = (tail(tail(tail(f))) if (pairp(tail(f)) and pairp(tail(tail(f)))) else None)
                mn = (
                    string_downcase(str(head(tail(f))))
                    if (pairp(tail(f)) and symbolp(head(tail(f))) and (not (head(tail(f)) is None)))
                    else ""
                )
                is_priv = (
                    (al_bool((not al_eq(exp_set, sym("star")))) and al_bool((not (mn in exp_set))))
                    if al_truthy(in_mod)
                    else None
                )
                hp2 = (has_priv if al_truthy(has_priv) else is_priv)
                hs2 = (has_sym if al_truthy(has_sym) else xal_pre_ast_calls_sym_p([body]))
                if (al_truthy(xal_pre_ast_has_sym_p([body], "defmacro")) or (al_truthy(hp2) and al_truthy(hs2))):
                    return cons(None, cons(True, True))
                else:
                    return xal_pre_forms_safe_p(tail(forms), exp_set, in_mod, hp2, hs2)
            else:
                hs2 = (has_sym if al_truthy(has_sym) else xal_pre_ast_calls_sym_p([f]))
                if (al_truthy(has_priv) and al_truthy(hs2)):
                    return cons(None, cons(True, True))
                else:
                    return xal_pre_forms_safe_p(tail(forms), exp_set, in_mod, has_priv, hs2)

# Classify unit source `src` for filtered prelude extraction: returns `(cons safe-p (cons has-priv has-sym))`.
# local
def xal_unit_pre_safety(src: str) -> tuple[bool, tuple[bool, bool]]:
    if al_truthy(xal_may_have_defmacro_p(src)):
        pr = try_parse_lisp(src)
        if al_eq(al_at(pr, 0), sym("ok")):
            return xal_pre_forms_safe_p(al_at(pr, 1), sym("star"), None, None, None)
        else:
            return cons(None, cons(True, True))
    else:
        low = string_downcase(src)
        if ((string_find(low, "sym", 0) < 0) and (string_find(low, "parse-lisp", 0) < 0)):
            return cons(True, cons(None, None))
        else:
            pr = try_parse_lisp(src)
            if al_eq(al_at(pr, 0), sym("ok")):
                return cons(True, cons(None, xal_pre_ast_calls_sym_p(al_at(pr, 1))))
            else:
                return cons(None, cons(True, True))

# True when any `(name arity)` pair in `types` matches `tok-set`.
# local
def xal_pre_types_hit_p(ts, tok_set: XalStrset) -> bool:
    if (not pairp(ts)):
        return None
    elif (pairp(head(ts)) and
        stringp(head(head(ts))) and
        al_truthy((
            lambda nm:
                (al_bool((nm in tok_set)) or al_bool((("@t:" + nm) in tok_set)))
        )(string_downcase(head(head(ts)))))):
        return True
    else:
        return xal_pre_types_hit_p(tail(ts), tok_set)

# True when any module name or exported member in `mods` matches `tok-set`.
# local
def xal_pre_mods_hit_p(ms, tok_set: XalStrset) -> bool:
    if (not pairp(ms)):
        return None
    else:
        e = head(ms)
        mnm = (string_downcase(head(e)) if (pairp(e) and stringp(head(e))) else "")
        exps = (head(tail(e)) if (pairp(e) and pairp(tail(e))) else None)
        if (((al_len(mnm) > 0) and (mnm in tok_set)) or
            al_truthy(xal_pre_mod_exps_hit_p(mnm, exps, tok_set))):
            return True
        else:
            return xal_pre_mods_hit_p(tail(ms), tok_set)

# True when any exported symbol name in `exps` (bare or `mnm/exp`) hits `tok-set`.
# local
def xal_pre_mod_exps_hit_p(mnm: str, exps, tok_set: XalStrset) -> bool:
    if (not pairp(exps)):
        return None
    elif (stringp(head(exps)) and
        al_truthy((
            lambda nm:
                (
                    al_bool((nm in tok_set)) or
                    (al_bool(((mnm + "/" + nm) in tok_set)) or al_bool((("@t:" + mnm + "/" + nm) in tok_set)))
                )
        )(string_downcase(head(exps))))):
        return True
    else:
        return xal_pre_mod_exps_hit_p(mnm, tail(exps), tok_set)

# True when any public definition name in `pdefs` hits `tok-set`.
# local
def xal_pre_pdefs_hit_p(pdefs, tok_set: XalStrset) -> bool:
    if (not pairp(pdefs)):
        return None
    elif (stringp(head(pdefs)) and (string_downcase(head(pdefs)) in tok_set)):
        return True
    else:
        return xal_pre_pdefs_hit_p(tail(pdefs), tok_set)

# True when cached `.xpu` record `u` exposes any type, module, or public definition referenced in `tok-set`.
# local
def xal_upre_hits_toks_p(u, tok_set: XalStrset) -> bool:
    return al_or(
        xal_pre_types_hit_p(nth(1, u), tok_set),
        lambda: al_or(xal_pre_mods_hit_p(nth(2, u), tok_set), lambda: xal_pre_pdefs_hit_p(nth(6, u), tok_set))
    )

# Build index map `idx -> (cons src upre)` and seed initial macro-active unit indices from verified `.xpu` slices.
# local
def xal_pre_seed_active(srcs: XalStrlist, upres: list[Any], idx: int, umap: dict[int, Any], rset: dict[int, bool], wl: XalIntlist) -> list[Any]:
    if ((srcs is None) or (upres is None)):
        return [umap, rset, wl, idx]
    else:
        s = head(srcs)
        u = head(upres)
        act = (
            al_bool((not (nth(3, u) is None))) or
            (pairp(nth(4, u)) or (al_bool((not (nth(5, u) is None))) or pairp(nth(7, u))))
        )
        umap1 = map_put(umap, idx, cons(s, u))
        rset1 = (map_put(rset, idx, True) if al_truthy(act) else rset)
        wl1 = (cons(idx, wl) if al_truthy(act) else wl)
        return xal_pre_seed_active(tail(srcs), tail(upres), al_wrap((idx + 1)), umap1, rset1, wl1)

# Add exact compiler-computed `ext-refs` from a `need-full = nil` `.xpu` slice into `tok-set`.
# local
def xal_pre_add_ext_refs(refs, tok_set: XalStrset) -> XalStrset:
    if (not pairp(refs)):
        return tok_set
    else:
        return xal_pre_add_ext_refs(tail(refs), (xal_pre_add_tok(head(refs), tok_set) if stringp(head(refs)) else tok_set))

# Add every symbol occurring anywhere in AST worklist `stk` (including inside quotes, matching `xa-xao-reach-all-ext` line 996) into `tok-set`.
# local
def xal_pre_add_ast_syms(stk: list[Any], tok_set: XalStrset) -> XalStrset:
    if (stk is None):
        return tok_set
    else:
        x = head(stk)
        rem = tail(stk)
        if (symbolp(x) and (not (x is None))):
            return xal_pre_add_ast_syms(rem, xal_pre_add_tok(str(x), tok_set))
        elif pairp(x):
            return xal_pre_add_ast_syms(cons(head(x), cons(tail(x), rem)), tok_set)
        elif vecp(x):
            return xal_pre_add_ast_syms(xal_pre_push_vec(x, 0, al_len(x), rem), tok_set)
        else:
            return xal_pre_add_ast_syms(rem, tok_set)

# Collect imported module names and all symbols inside every `(defmacro ...)` body (for cross-unit macro chains) into `tok-set`.
# local
def xal_pre_add_form_imps_macs(forms, tok_set: XalStrset) -> XalStrset:
    if (not pairp(forms)):
        return tok_set
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "import") and symbolp(head(tail(f))) and (not (head(tail(f)) is None))):
                return xal_pre_add_form_imps_macs(tail(forms), map_put(tok_set, string_downcase(str(head(tail(f)))), True))
            elif al_equal(hn, "module"):
                return xal_pre_add_form_imps_macs(tail(forms), xal_pre_add_form_imps_macs(tail(tail(f)), tok_set))
            elif (al_equal(hn, "defmacro") and pairp(tail(tail(f)))):
                return xal_pre_add_form_imps_macs(tail(forms), xal_pre_add_ast_syms([tail(tail(tail(f)))], tok_set))
            else:
                return xal_pre_add_form_imps_macs(tail(forms), tok_set)
        else:
            return xal_pre_add_form_imps_macs(tail(forms), tok_set)

# Collect `(import <mod> ...)` names and `defmacro` body symbols of `s` into `tok-set`.
# local
def xal_pre_add_src_imps(s: str, tok_set: XalStrset) -> XalStrset:
    pr = try_parse_lisp(s)
    if al_eq(al_at(pr, 0), sym("ok")):
        return xal_pre_add_form_imps_macs(al_at(pr, 1), tok_set)
    else:
        return tok_set

# Scan tokens of every unit index in `wl` into `tok-set` and check cross-unit filtered-prelude safety `(has-priv, has-sym)`.
# Units with a complete `.xpu` slice (`need-full = nil`) contribute their exact compiler-computed `ext-refs`
# plus their imported module names instead of blindly scanning quoted datums (e.g. HTML5 tag lists containing `'main`).
# local
def xal_pre_scan_wl(wl: XalIntlist, umap: dict[int, Any], tok_set: XalStrset, seed_p: bool, has_priv: bool, has_sym: bool) -> list[Any]:
    if (wl is None):
        return [True, tok_set, has_priv, has_sym]
    else:
        ent = umap.get(head(wl))
        s = head(ent)
        u = tail(ent)
        sf = xal_unit_pre_safety(s)
        hp2 = (has_priv if al_truthy(has_priv) else head(tail(sf)))
        hs2 = (has_sym if al_truthy(has_sym) else tail(tail(sf)))
        if ((not al_truthy(head(sf))) or (al_truthy(hp2) and al_truthy(hs2))):
            return [None, tok_set, True, True]
        else:
            ts1 = (
                xal_pre_add_src_imps(s, xal_pre_add_ext_refs(nth(7, u), tok_set))
                if (al_truthy(seed_p) and (nth(5, u) is None))
                else xal_pre_scan_toks(s, xal_skip_shebang(s, al_len(s)), al_len(s), tok_set)
            )
            return xal_pre_scan_wl(tail(wl), umap, ts1, seed_p, hp2, hs2)

# Pull any non-`rset` unit `i..n-1` whose `.xpu` intersects `tok-set` into `rset` and `new-wl`.
# local
def xal_pre_pull_deps(i: int, n: int, umap: dict[int, Any], tok_set: XalStrset, rset: dict[int, bool], new_wl: XalIntlist) -> tuple[dict[int, bool], XalIntlist]:
    if (i >= n):
        return cons(rset, new_wl)
    elif (i in rset):
        return xal_pre_pull_deps(al_wrap((i + 1)), n, umap, tok_set, rset, new_wl)
    else:
        u = tail(umap.get(i))
        if al_truthy(xal_upre_hits_toks_p(u, tok_set)):
            return xal_pre_pull_deps(al_wrap((i + 1)), n, umap, tok_set, map_put(rset, i, True), cons(i, new_wl))
        else:
            return xal_pre_pull_deps(al_wrap((i + 1)), n, umap, tok_set, rset, new_wl)

# Compute the exact fixed-point syntactic token closure `rset`, or nil when all units are relevant or a macro-generator/dynamic-sym is present.
# local
def xal_pre_closure_loop(wl: XalIntlist, n: int, umap: dict[int, Any], tok_set: XalStrset, rset: dict[int, bool], seed_p: bool, has_priv: bool, has_sym: bool) -> Any:
    if (wl is None):
        if (al_len(rset) < n):
            return rset
        else:
            return None
    else:
        sc = xal_pre_scan_wl(wl, umap, tok_set, seed_p, has_priv, has_sym)
        if (not al_truthy(al_at(sc, 0))):
            return None
        else:
            pr = xal_pre_pull_deps(0, n, umap, al_at(sc, 1), rset, None)
            return xal_pre_closure_loop(tail(pr), n, umap, al_at(sc, 1), head(pr), None, al_at(sc, 2), al_at(sc, 3))

# Skip one balanced S-expression starting at `(` at index `i`, returning index after matching `)` or -1.
# local
def xal_pre_skip_balanced(s: str, i: int, n: int, depth: int) -> int:
    if (i >= n):
        return -1
    else:
        c = al_at(s, i)
        if al_truthy(xal_is_lisp_ws(c)):
            return xal_pre_skip_balanced(s, bytes_skip_ws(s, i), n, depth)
        elif al_num_eq(c, 59):
            nl = bytes_find_byte(s, al_wrap((i + 1)), 10)
            if (nl < 0):
                return -1
            else:
                return xal_pre_skip_balanced(s, al_wrap((nl + 1)), n, depth)
        elif al_num_eq(c, 34):
            return xal_pre_skip_balanced(s, xal_skip_lisp_str(s, al_wrap((i + 1)), n), n, depth)
        elif al_num_eq(c, 124):
            return xal_pre_skip_balanced(s, xal_skip_bar_sym(s, al_wrap((i + 1)), n), n, depth)
        elif al_num_eq(c, 40):
            return xal_pre_skip_balanced(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
        elif al_num_eq(c, 41):
            if (depth <= 1):
                return al_wrap((i + 1))
            else:
                return xal_pre_skip_balanced(s, al_wrap((i + 1)), n, al_wrap((depth - 1)))
        elif (al_num_eq(c, 44) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 64)):
            return xal_pre_skip_balanced(s, al_wrap((i + 2)), n, depth)
        elif al_truthy(xal_is_lisp_delim(c)):
            return xal_pre_skip_balanced(s, al_wrap((i + 1)), n, depth)
        else:
            e, _up = xal_scan_lisp_atom(s, i, n, None)
            return xal_pre_skip_balanced(s, (e if (e > i) else al_wrap((i + 1))), n, depth)

# Strip leading `(xao-pre-types ...)` and `(xao-pre-mods ...)` forms from `raw-pre`, returning remaining `items0` text or nil on parse issue.
# local
def xal_pre_strip_hdrs(s: str, i: int, n: int) -> Any:
    p = bytes_skip_ws(s, i)
    if (p >= n):
        return ""
    elif (((al_wrap((p + 15)) <= n) and al_truthy(string_eq_at(s, p, "(xao-pre-types "))) or
        ((al_wrap((p + 14)) <= n) and al_truthy(string_eq_at(s, p, "(xao-pre-mods ")))):
        end = xal_pre_skip_balanced(s, al_wrap((p + 1)), n, 1)
        if (end < 0):
            return None
        else:
            return xal_pre_strip_hdrs(s, end, n)
    else:
        return al_sub(s, p, n)

# Build filtered source list (`src_k` when `k` is in `rset`, `""` otherwise) and narrow memo key parts.
# local
def xal_pre_filter_inputs(srcs: XalStrlist, shas: XalStrlist, idx: int, rset: dict[int, bool], fsrcs_rev: XalStrlist, kparts_rev: XalStrlist) -> tuple[XalStrlist, XalStrlist]:
    if (srcs is None):
        return cons(reverse(fsrcs_rev), reverse(kparts_rev))
    elif (idx in rset):
        return xal_pre_filter_inputs(tail(srcs), tail(shas), al_wrap((idx + 1)), rset, cons(head(srcs), fsrcs_rev), cons((str(idx) + ":" + head(shas)), kparts_rev))
    else:
        return xal_pre_filter_inputs(tail(srcs), tail(shas), al_wrap((idx + 1)), rset, cons("", fsrcs_rev), kparts_rev)

# Extract or reuse the filtered macro prelude memo over relevant subset `rset`, then splice full `.xpu` types/mods headers.
# local
# !caps: (!io !fs !exec !actors !try)
def xal_prepare_macro_fstats_filtered(rset: dict[int, bool], all_types: list[Any], all_mods: list[Any], user_paths: XalStrlist, fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, comp_key: str, cache_dir: str, compiler_bin: str, secret: str, nw: int, ts: str):
    fi = xal_pre_filter_inputs(srcs, src_shas, 0, rset, None, None)
    fsrcs = head(fi)
    memo_path = xal_path_join(
        cache_dir,
        ("xmq_" + xal_sha256_multi_hex(cons(comp_key, cons("xmpq2", cons(str(xal_list_len(srcs)), tail(fi))))) + ".xmq")
    )
    memo = xal_read_authentic(secret, memo_path)
    raw_pre, perr = (
    (memo, None)
    if (not (memo is None))
    else (
        lambda pt, err:
            (
                (None, err)
                if al_truthy(err)
                else (
                    lambda mw:
                        ((
                            None
                            if (al_eq(al_at(mw, 0), sym("ok")) and al_truthy(al_at(mw, 1)))
                            else xal_cleanup_atomic_tmps(memo_path, "xmq", ts)
                        ), (pt, None))[-1]
                )(xa_try((lambda : xal_atomic_write_auth_ts(secret, pt, memo_path, 420, "xmq", ts))))
            )
    )(*(xal_extract_macro_prelude(fsrcs, compiler_bin, cache_dir, ts)))
)
    if al_truthy(perr):
        return (None, None, "", {}, {}, perr)
    elif al_num_eq(al_len(raw_pre), 0):
        return xal_macro_fstats_from_prelude("", user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
    else:
        items_txt = xal_pre_strip_hdrs(raw_pre, 0, al_len(raw_pre))
        if (items_txt is None):
            return xal_prepare_macro_fstats_full(user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
        elif al_num_eq(al_len(items_txt), 0):
            return xal_macro_fstats_from_prelude("", user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
        else:
            t_hdr = ("" if (all_types is None) else (format_sexp([sym("xao-pre-types"), all_types]) + "\n"))
            m_hdr = ("" if (all_mods is None) else (format_sexp([sym("xao-pre-mods"), all_mods]) + "\n"))
            pre_txt = bytes_concat([t_hdr, m_hdr, items_txt])
            return xal_macro_fstats_from_prelude(pre_txt, user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)

# When any manifest file has a defmacro, build or assemble the prelude from cached per-unit slices (falling back to
# filtered or whole-manifest extraction only when exported macros reference manifest-defined helpers/overrides or macro generators)
# and expand affected units in parallel (.xme).
# !caps: (!io !fs !exec !actors !try)
def xal_prepare_macro_fstats_with(user_paths, fstats, src_map, comp_key, cache_dir, compiler_bin, secret, nw):
    has_mac, herr = xal_any_has_defmacro_loop_with(fstats, src_map)
    if al_truthy(herr):
        return (None, None, None, "", {}, {}, herr)
    elif (has_mac is None):
        return (user_paths, fstats, src_map, "", {}, {}, None)
    else:
        src_shas, srcs, cerr = xal_package_unit_srcs_loop_with(fstats, src_map, None, None)
        if al_truthy(cerr):
            return (None, None, None, "", {}, {}, cerr)
        else:
            ts = str(sys_time_ns())
            ujobs, uentries = xal_upre_collect_loop(fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, {}, None, None)
            uerr = xal_run_compile_jobs(ujobs, nw)
            if (al_truthy(uerr) and al_equal(uerr, "__xal_upre_unsupported__")):
                eff_p, eff_f, pre_txt, xme_m, xme_i, err = xal_prepare_macro_fstats_full(user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
                return (eff_p, eff_f, (src_map if al_num_eq(al_len(pre_txt), 0) else None), pre_txt, xme_m, xme_i, err)
            elif al_truthy(uerr):
                return (None, None, None, "", {}, {}, uerr)
            else:
                ust, pre_txt, merr, uinfo = xal_upre_load_merge_ex(uentries, secret, {}, {}, None, {}, None, {}, {}, None, None, None)
                if al_truthy(merr):
                    return (None, None, None, "", {}, {}, merr)
                elif al_eq(ust, sym("empty")):
                    return (user_paths, fstats, src_map, "", {}, {}, None)
                elif (al_eq(ust, sym("ok")) or al_eq(ust, sym("priv-only"))):
                    eff_p, eff_f, pt, xme_m, xme_i, err = xal_macro_fstats_from_prelude(pre_txt, user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
                    return (eff_p, eff_f, None, pt, xme_m, xme_i, err)
                else:
                    seed = (xal_pre_seed_active(srcs, al_at(uinfo, 0), 0, {}, {}, None) if al_truthy(uinfo) else None)
                    rset = (
                        xal_pre_closure_loop(al_at(seed, 2), al_at(seed, 3), al_at(seed, 0), {}, al_at(seed, 1), True, None, None)
                        if al_truthy(seed)
                        else None
                    )
                    eff_p, eff_f, pt, xme_m, xme_i, err = (
    xal_prepare_macro_fstats_filtered(rset, al_at(uinfo, 1), al_at(uinfo, 2), user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
    if al_truthy(rset)
    else xal_prepare_macro_fstats_full(user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
)
                    return (eff_p, eff_f, (src_map if al_num_eq(al_len(pt), 0) else None), pt, xme_m, xme_i, err)

# Path of the authenticated memo of the macro prelude extracted from one exact ordered list of unit sources: the
# extraction is a pure function of the compiler and those sources, so a plan miss over unchanged sources (warm objects)
# skips re-parsing every unit in a compiler process.
def xal_prelude_memo_path(cache_dir: str, comp_key: str, src_shas: XalStrlist) -> str:
    return xal_path_join(
        cache_dir,
        ("xmq_" + xal_sha256_multi_hex(cons(comp_key, cons("xmpq1", src_shas))) + ".xmq")
    )

# Package the unit sources (one quoted string per unit, in manifest order) as the macro-prelude extractor's input.
def xal_package_all_src(srcs: XalStrlist, acc: XalStrlist) -> str:
    if (srcs is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_package_all_src(tail(srcs), cons("\n", cons(format_sexp(head(srcs)), acc)))

# Run the compiler's whole-manifest macro-prelude extraction over the packaged unit sources, returning
# (values prelude-text nil) or (values nil error).
# !caps: (!fs !exec !try)
def xal_extract_macro_prelude(srcs: XalStrlist, compiler_bin: str, cache_dir: str, ts: str):
    all_tmp = xal_path_join(cache_dir, (".tmp_mall_" + ts + ".aln"))
    pre_tmp = xal_path_join(cache_dir, (".tmp_mpre_out_" + ts + ".aln"))
    wr = xa_try((lambda : bytes_write_file(xal_package_all_src(srcs, None), all_tmp, 420)))
    if (not al_eq(al_at(wr, 0), sym("ok"))):
        sys_unlink(all_tmp)
        return (None, ("Failed writing macro prelude input: " + al_at(wr, 1)))
    else:
        res = sys_exec(
            [
                compiler_bin,
                "--call",
                "xa-xao-macro-prelude-srcs",
                "--aln-file-arg",
                all_tmp,
                "--format-program",
                "--out",
                pre_tmp
            ],
            ""
        )
        rc = head(res)
        sys_unlink(all_tmp)
        if (not al_num_eq(rc, 0)):
            sys_unlink(pre_tmp)
            return (None, bytes_concat(
                [
                    "Compiler failed extracting manifest macro prelude (rc=",
                    str(rc),
                    "):\nstdout: ",
                    xal_tail_str(head(tail(res)), 800),
                    "\nstderr: ",
                    xal_tail_str(nth(2, res), 800)
                ]
            ))
        else:
            st = sys_stat(pre_tmp)
            if ((st is None) or (head(st) < 0)):
                sys_unlink(pre_tmp)
                return (None, "Compiler produced no macro prelude output")
            else:
                rd = ([sym("ok"), ""] if al_num_eq(head(st), 0) else xa_try((lambda : read_file(pre_tmp))))
                sys_unlink(pre_tmp)
                if (not al_eq(al_at(rd, 0), sym("ok"))):
                    return (None, ("Failed reading macro prelude output: " + al_at(rd, 1)))
                elif (not al_eq(al_at(try_parse_lisp(al_at(rd, 1)), 0), sym("ok"))):
                    return (None, "Compiler produced malformed manifest macro prelude")
                else:
                    return (al_at(rd, 1), None)

# Cache the extracted prelude (.xmp) and expand only the units that use its macros (.xme), in parallel, using narrow per-unit keys.
# !caps: (!io !fs !exec !actors !try)
def xal_macro_fstats_from_prelude(pre_txt: str, user_paths: XalStrlist, fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, comp_key: str, cache_dir: str, compiler_bin: str, secret: str, nw: int, ts: str):
    if al_num_eq(al_len(pre_txt), 0):
        return (user_paths, fstats, "", {}, {}, None)
    else:
        pre_sha = xal_sha256_multi_hex([comp_key, "xmac2", pre_txt])
        pre_path = xal_path_join(cache_dir, ("xmp_" + pre_sha + ".xmp"))
        existing_pre = xal_read_authentic(secret, pre_path)
        pre_res = (
            [sym("ok"), True]
            if ((not (existing_pre is None)) and al_equal(existing_pre, pre_txt))
            else xa_try((lambda : xal_atomic_write_auth_ts(secret, pre_txt, pre_path, 420, "xmp", ts)))
        )
        if (not al_eq(al_at(pre_res, 0), sym("ok"))):
            xal_cleanup_atomic_tmps(pre_path, "xmp", ts)
            return (None, None, "", {}, {}, ("Failed writing macro prelude cache: " + pre_path + " (" + al_at(pre_res, 1) + ")"))
        elif (not al_truthy(al_at(pre_res, 1))):
            return (None, None, "", {}, {}, ("Failed writing macro prelude cache: " + pre_path))
        else:
            pmset = xal_prelude_macro_names(pre_txt)
            pre_parts = xal_split_prelude(pre_txt, pre_sha)
            hinfo = xal_pre_hdr_info(pre_txt)
            hdr_ctx = (
                None
                if (hinfo is None)
                else (
                    lambda htxt:
                        (
                            lambda hsha:
                                (
                                    lambda hpath:
                                        [hpath, hsha, al_at(hinfo, 1), htxt]
                                )(xal_path_join(cache_dir, ("xmp_" + hsha + ".xmp")))
                        )(xal_sha256_multi_hex([comp_key, "xmac2", htxt]))
                )(al_at(hinfo, 0))
            )
            jobs, entries, need_hdr = xal_xme_collect_loop_ex(fstats, src_shas, srcs, pmset, pre_path, pre_sha, pre_parts, hdr_ctx, comp_key, cache_dir, compiler_bin, secret, {}, None, None, None)
            hres = (
                (
                    lambda hpath:
                        (
                            lambda htxt:
                                (
                                    lambda ex_h:
                                        (
                                            [sym("ok"), True]
                                            if ((not (ex_h is None)) and al_equal(ex_h, htxt))
                                            else xa_try((lambda : xal_atomic_write_auth_ts(secret, htxt, hpath, 420, "xmh", ts)))
                                        )
                                )(xal_read_authentic(secret, hpath))
                        )(al_at(hdr_ctx, 3))
                )(al_at(hdr_ctx, 0))
                if (al_truthy(need_hdr) and (not (hdr_ctx is None)))
                else [sym("ok"), True]
            )
            if ((not al_eq(al_at(hres, 0), sym("ok"))) or (not al_truthy(al_at(hres, 1)))):
                if al_truthy(hdr_ctx):
                    xal_cleanup_atomic_tmps(al_at(hdr_ctx, 0), "xmh", ts)
                return (None, None, "", {}, {}, "Failed writing header-only macro prelude cache")
            else:
                jerr = xal_run_compile_jobs(jobs, nw)
                if al_truthy(jerr):
                    return (None, None, "", {}, {}, jerr)
                else:
                    eff_paths, eff_fstats, xme_m, xme_i, lerr = xal_xme_load_fstats(entries, secret, 0, None, None, {}, {})
                    if al_truthy(lerr):
                        return (None, None, "", {}, {}, lerr)
                    else:
                        return (eff_paths, eff_fstats, pre_txt, xme_m, xme_i, None)

# Fallback whole-manifest prelude extraction (used only when a unit has cross-unit macro helpers/generators).
# !caps: (!io !fs !exec !actors !try)
def xal_prepare_macro_fstats_full(user_paths: XalStrlist, fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, comp_key: str, cache_dir: str, compiler_bin: str, secret: str, nw: int, ts: str):
    memo_path = xal_prelude_memo_path(cache_dir, comp_key, src_shas)
    memo = xal_read_authentic(secret, memo_path)
    if (not (memo is None)):
        return xal_macro_fstats_from_prelude(memo, user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
    else:
        pre_txt, perr = xal_extract_macro_prelude(srcs, compiler_bin, cache_dir, ts)
        if al_truthy(perr):
            return (None, None, "", {}, {}, perr)
        else:
            mw = xa_try((lambda : xal_atomic_write_auth_ts(secret, pre_txt, memo_path, 420, "xmq", ts)))
            if (al_eq(al_at(mw, 0), sym("ok")) and al_truthy(al_at(mw, 1))):
                None
            else:
                xal_cleanup_atomic_tmps(memo_path, "xmq", ts)
            return xal_macro_fstats_from_prelude(pre_txt, user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)

# When any manifest file has a defmacro, extract (or reuse per-unit slices) shared macro prelude (.xmp) and expand only
# affected units in parallel (.xme).
# !caps: (!io !fs !exec !actors !try)
def xal_prepare_macro_fstats(user_paths: XalStrlist, fstats: XalVeclist, comp_key: str, cache_dir: str, compiler_bin: str, secret: str, nw: int):
    eff_p, eff_f, _sm, pre_txt, xme_m, xme_i, err = xal_prepare_macro_fstats_with(user_paths, fstats, None, comp_key, cache_dir, compiler_bin, secret, nw)
    return (eff_p, eff_f, pre_txt, xme_m, xme_i, err)

# Compute each unit's obj-id, externs + XIF1 slice, and content cache key, keeping authenticated hit .xao2 bytes in raws-map and queuing parallel 'user' compile jobs for misses.
# !caps: (!fs-ro !try)
def xal_plan_user_objs(orig_paths, paths, hashes, sizes, sums, idx, compiler_bin, compiler_key, cache_dir, secret, gmap, umap, cmap, mod_sig_map, global_decls_h16, ictx, tgt_tag, used_ids, x2paths_rev, jobs_rev, uhits, umisses, raws_map):
    if (paths is None):
        return [reverse(x2paths_rev), reverse(jobs_rev), uhits, umisses, raws_map]
    else:
        orig_path = head(orig_paths)
        src_path = head(paths)
        src_h16 = head(hashes)
        src_sz = head(sizes)
        sum_2 = head(sums)
        base_id = ("o" + xal_hash8(orig_path) + "_")
        obj_id = ((base_id + str(idx) + "_") if (base_id in used_ids) else base_id)
        nused = map_put(used_ids, obj_id, True)
        cbin = al_at(sum_2, 5)
        pbin = al_at(sum_2, 10)
        ibin = al_at(sum_2, 6)
        xms = xal_xif_mods_for(idx, cbin, pbin, ibin, ictx)
        xcbin = (cbin if al_num_eq(al_len(al_at(xms, 2)), 0) else (cbin + al_at(xms, 2)))
        exts_raw = (
            xal_collect_externs_bin(xcbin, 0, al_len(xcbin), gmap, umap, cmap, None)
            if al_num_eq(al_len(ibin), 0)
            else (
                lambda self_sigs:
                    (
                        lambda em0:
                            (
                                lambda em1:
                                    xal_map_to_alist(map_keys(em1), em1, None)
                            )(xal_collect_import_externs(ibin, 0, al_len(ibin), mod_sig_map, self_sigs, em0))
                    )(xal_collect_externs_map(xcbin, 0, al_len(xcbin), gmap, umap, cmap, {}))
            )(xal_collect_tbin_set(al_at(sum_2, 4), 0, al_len(al_at(sum_2, 4)), {}))
        )
        selfrec = (al_at(ictx, 0)).get(idx)
        exts = xal_sort_by_car_str(
            xal_xif_drop_self(
                xal_tgen_add_externs(exts_raw, al_at(xms, 3)),
                xal_xif_self_names(al_at(selfrec, 2), {}),
                None
            )
        )
        ext_bytes = (xal_format_externs(exts) + xal_xif_items_with_pins(xal_xif_text_of(xms, xcbin, ictx), xal_xif_pin_for(ictx, idx)))
        key_parts = (
            [compiler_key, "xif5", obj_id, src_h16, ext_bytes]
            if al_num_eq(al_len(global_decls_h16), 0)
            else [compiler_key, "xif5", obj_id, src_h16, ext_bytes, global_decls_h16]
        )
        key16 = xal_hash16_multi(key_parts)
        raw_stem = xal_strip_ext(xal_path_basename(orig_path))
        stem = xal_safe_stem(raw_stem, ("eng" + str(idx)))
        x2path = xal_path_join(cache_dir, (stem + "_" + key16 + ".xao2"))
        raw_hit = xal_read_authentic(secret, x2path)
        if al_truthy(raw_hit):
            return xal_plan_user_objs(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), tail(sums), al_wrap((idx + 1)), compiler_bin, compiler_key, cache_dir, secret, gmap, umap, cmap, mod_sig_map, global_decls_h16, ictx, tgt_tag, nused, cons(x2path, x2paths_rev), jobs_rev, al_wrap((uhits + 1)), umisses, map_put(raws_map, x2path, raw_hit))
        else:
            tc_mode = (tail(tgt_tag) if pairp(tgt_tag) else "")
            real_tgt = (head(tgt_tag) if pairp(tgt_tag) else tgt_tag)
            job = [
                sym("user"),
                compiler_bin,
                src_path,
                obj_id,
                [stem, ext_bytes, cache_dir, idx, src_h16, orig_path, real_tgt, tc_mode],
                x2path,
                src_sz,
                secret
            ]
            return xal_plan_user_objs(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), tail(sums), al_wrap((idx + 1)), compiler_bin, compiler_key, cache_dir, secret, gmap, umap, cmap, mod_sig_map, global_decls_h16, ictx, tgt_tag, nused, cons(x2path, x2paths_rev), cons(job, jobs_rev), uhits, al_wrap((umisses + 1)), raws_map)

# Plan all manifest user .xao2 objects using merged signatures, module index, global decl hash, and XIF1 context, returning hit raw bytes in raws-map.
# !caps: (!fs-ro !try)
def xal_plan_all_objs(orig_paths, paths, hashes, sizes, sums, cfg, raws_map):
    gmap = al_at(cfg, 3)
    umap = al_at(cfg, 4)
    cmap = al_at(cfg, 5)
    tgt_tag = al_vec_get_or(cfg, 8, None)
    mod_sig_map = xal_build_mod_sig_map(sums, gmap, umap, cmap)
    gdecls = xal_collect_global_decls_h16(sums, None, None)
    r = xal_plan_user_objs(orig_paths, paths, hashes, sizes, sums, 0, al_at(cfg, 0), al_at(cfg, 1), al_at(cfg, 2), al_at(cfg, 6), gmap, umap, cmap, mod_sig_map, gdecls, al_at(cfg, 7), tgt_tag, {}, None, None, 0, 0, raws_map)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

# Convert nanoseconds to rounded tenths of a millisecond for build timing summaries.
def xal_ns_to_ms10(ns: int) -> int:
    return al_wrap((al_wrap((ns + 50000)) // 100000))

# Format tenths of a millisecond as '<whole>.<frac>'.
def xal_fmt_ms10(ms10: int) -> str:
    return (str(al_wrap((ms10 // 10))) + "." + str((ms10 % 10)))

# Clean up an unused preflight staging directory when a build aborts before ELF publication.
# !caps: !exec
def xal_cleanup_stage_info(stage_info):
    if (al_truthy(stage_info) and al_eq(al_at(stage_info, 0), sym("stage"))):
        return xal_rm_empty_stage(al_at(stage_info, 1))
    else:
        return None

# Abort a build: drop the preflight staging dir (if any) and return `(values nil err)`.
# local
# !caps: !exec
def xal_fail_staged(stage_info, err):
    xal_cleanup_stage_info(stage_info)
    return (None, err)

# Shared load+link tail for both plan-hit fast path and full incremental build path
# !caps: (!io !fs !exec !actors !try)
def xal_finish_build_staged(all_x2s, verified_raws, raws_map, meta, t_tot0, scan_ns, comp_ns, stage_info):
    out_elf = al_at(meta, 0)
    manifest_path = al_at(meta, 1)
    compiler_bin = al_at(meta, 2)
    cache_dir = al_at(meta, 3)
    n_user = al_at(meta, 4)
    include_stdlib = al_at(meta, 5)
    hits = al_at(meta, 6)
    misses_tot = al_at(meta, 7)
    uhits = al_at(meta, 8)
    umisses = al_at(meta, 9)
    rt_hit = al_at(meta, 10)
    std_hit = al_at(meta, 11)
    nw = al_at(meta, 12)
    bss_size = al_at(meta, 13)
    t_load0 = sys_time_ns()
    eff_stage = (
        [sym("priv"), al_at(stage_info, 1), str(sys_time_ns())]
        if (al_truthy(stage_info) and al_eq(al_at(stage_info, 0), sym("priv")))
        else stage_info
    )
    loaded, lerr = xal_load_xao2_seq_map(al_at(meta, 14), all_x2s, verified_raws, raws_map, None)
    if al_truthy(lerr):
        return xal_fail_staged(stage_info, lerr)
    else:
        rt_obj = map_put(head(loaded), 2, True)
        all_objs = cons(rt_obj, tail(loaded))
        load_ns = al_wrap((sys_time_ns() - t_load0))
        t_link0 = sys_time_ns()
        lstats, lkerr = xal_link_xao_objects_staged(all_objs, out_elf, bss_size, nw, eff_stage)
        if al_truthy(lkerr):
            return xal_fail_staged(stage_info, lkerr)
        else:
            link_ns = al_wrap((sys_time_ns() - t_link0))
            tot_ns = al_wrap((sys_time_ns() - t_tot0))
            return ([
                out_elf,
                manifest_path,
                compiler_bin,
                cache_dir,
                xal_list_len(all_objs),
                n_user,
                include_stdlib,
                hits,
                misses_tot,
                uhits,
                umisses,
                rt_hit,
                std_hit,
                xal_ns_to_ms10(scan_ns),
                xal_ns_to_ms10(comp_ns),
                xal_ns_to_ms10(load_ns),
                xal_ns_to_ms10(link_ns),
                xal_ns_to_ms10(tot_ns),
                al_at(lstats, 1),
                al_at(lstats, 2),
                al_at(lstats, 3),
                al_at(lstats, 5),
                al_at(lstats, 6),
                al_at(lstats, 7),
                al_at(lstats, 8)
            ], None)

# Main incremental build entry: returns (values stats-vec err-or-nil)
# Reap temp files orphaned by a killed link: ONLY regular, user-owned, non-symlink files named
# `.tmp_*` directly inside the validated cache dir and older than ALIEN_XAO_TMP_AGE_MIN minutes
# (default 60; a non-numeric value falls back to 60). Live links keep their temps younger than that.
def xal_reap_stale_tmps_script() -> str:
    return ("age=${ALIEN_XAO_TMP_AGE_MIN:-60}; case \"$age\" in ''|*[!0-9]*) age=60;; esac; " + "if xp_bsd; then (cd -P -- \"$directory\" && /usr/bin/find . ! -name . -prune -type f -user \"$me\" " + "-name '.tmp_*' -mmin \"+$age\" -exec /bin/rm -f -- {} +) 2>/dev/null || true; else " + "/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" " + "-name '.tmp_*' -mmin \"+$age\" -delete 2>/dev/null || true; fi; ")

# Remove cache files of the pre-SHA-256 formats (exact names this tool used to generate, never produced by
# the current formats): `_sigs_v1..v5.bin`, `_plan_v1.bin`, `<stem>_<16 hex>.xao2` (current objects carry a 64-hex
# key, so the last `_` is followed by 64 hex digits and cannot match), `xif_<16 hex>.xif`, `xme_<16 hex>.xme`.
# Every file this tool ever wrote carries an HMAC sidecar `<file>.mac`, so a name match alone is not enough: an
# old-format file is removed ONLY together with its regular, user-owned, non-symlink sidecar (look-alike user files
# without a sidecar stay), and an old-format sidecar whose data file is gone is removed as an orphan.
# Regular, user-owned, non-symlink files directly inside the validated cache dir only.
def xal_reap_old_format_script() -> str:
    return ("(if xp_bsd; then cd -P -- \"$directory\" || exit 1; set -- -E . ! -name . -prune -type f -user \"$me\"; else " + "set -- \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" -regextype posix-extended; fi; " + "/usr/bin/find \"$@\" -regex '.*/(_sigs_v[1-5][.]bin|_plan_v1[.]bin|[^/]+_[0-9a-f]{16}[.]xao2|xif_[0-9a-f]{16}[.]xif|xme_[0-9a-f]{16}[.]xme)([.]mac)?' " + "-exec /bin/sh -c 'for f; do case \"$f\" in " + "*.mac) d=${f%.mac}; if [ ! -e \"$d\" ] && [ ! -L \"$d\" ]; then /bin/rm -f -- \"$f\"; fi;; " + "*) m=\"$f.mac\"; if [ -f \"$m\" ] && [ ! -L \"$m\" ] && [ -O \"$m\" ]; then /bin/rm -f -- \"$f\" \"$m\"; fi;; " + "esac; done' _ {} +) 2>/dev/null || true; ")

# Return true if string `s` contains `rem` consecutive lowercase hex bytes starting at `i`.
def xal_hex_run_p(s, i, rem):
    if (rem <= 0):
        return True
    else:
        b = al_at(s, i)
        if (((b >= 48) and (b <= 57)) or ((b >= 97) and (b <= 102))):
            return xal_hex_run_p(s, al_wrap((i + 1)), al_wrap((rem - 1)))
        else:
            return None

# Return true if `s` has `_<16 lowercase hex>` immediately before `end` (matching legacy 16-hex cache keys, not 64-hex SHA-256 keys).
def xal_legacy_hex16_before_p(s, end):
    return (
        (
            xal_hex_run_p(s, al_wrap((end - 16)), 16)
            if al_num_eq(al_at(s, al_wrap((end - 17))), 95)
            else None
        )
        if (end >= 18)
        else None
    )

# Test whether a filename matches a pre-SHA-256 legacy cache file (_sigs_v1..5, _plan_v1, or _<16 hex>.{xao2,xif,xme}[.mac]).
def xal_may_be_legacy_entry_p(name):
    n = al_len(name)
    if ((n >= 12) and
        al_truthy(string_eq_at(name, 0, "_sigs_v")) and
        (al_at(name, 7) >= 49) and
        (al_at(name, 7) <= 53)):
        return True
    elif ((n >= 12) and al_truthy(string_eq_at(name, 0, "_plan_v1.bin"))):
        return True
    elif ((n >= 23) and al_truthy(string_eq_at(name, al_wrap((n - 5)), ".xao2"))):
        return xal_legacy_hex16_before_p(name, al_wrap((n - 5)))
    elif ((n >= 27) and al_truthy(string_eq_at(name, al_wrap((n - 9)), ".xao2.mac"))):
        return xal_legacy_hex16_before_p(name, al_wrap((n - 9)))
    elif ((n >= 22) and al_truthy(string_eq_at(name, al_wrap((n - 4)), ".xif"))):
        return xal_legacy_hex16_before_p(name, al_wrap((n - 4)))
    elif ((n >= 26) and al_truthy(string_eq_at(name, al_wrap((n - 8)), ".xif.mac"))):
        return xal_legacy_hex16_before_p(name, al_wrap((n - 8)))
    elif ((n >= 22) and al_truthy(string_eq_at(name, al_wrap((n - 4)), ".xme"))):
        return xal_legacy_hex16_before_p(name, al_wrap((n - 4)))
    elif ((n >= 26) and al_truthy(string_eq_at(name, al_wrap((n - 8)), ".xme.mac"))):
        return xal_legacy_hex16_before_p(name, al_wrap((n - 8)))
    else:
        return None

# Scan sys-readdir entries of a cache directory to decide whether stale-.tmp_ or legacy-format reaping is needed.
def xal_scan_reap_needs_loop(ents, need_tmp, need_old):
    if ((ents is None) or (al_truthy(need_tmp) and al_truthy(need_old))):
        return (need_tmp, need_old)
    else:
        nm = head(ents)
        nt = (
            need_tmp
            if al_truthy(need_tmp)
            else (string_eq_at(nm, 0, ".tmp_") if (al_len(nm) >= 5) else None)
        )
        no = (need_old if al_truthy(need_old) else xal_may_be_legacy_entry_p(nm))
        return xal_scan_reap_needs_loop(tail(ents), nt, no)

# Inspect a directory natively with sys-readdir to skip unnecessary reap find subprocesses on clean caches.
# !caps: (!fs-ro !try)
def xal_cache_reap_needs(dir):
    rd = xa_try((lambda : sys_readdir(dir)))
    if al_eq(al_at(rd, 0), sym("ok")):
        return xal_scan_reap_needs_loop(al_at(rd, 1), None, None)
    else:
        return (True, True)

# POSIX shell snippet verifying every direct child of $directory is a regular, user-owned, non-group/world-writable, nlink==1 file
# using one batched stat call (<=200 entries) with automatic /usr/bin/find fallback for large directories or concurrent races.
def xal_check_cache_entries_script():
    return ("_ce_find() { if xp_bsd; then for _ce in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do " + "[ -e \"$_ce\" ] || [ -L \"$_ce\" ] || continue; _cs=$(st '%u %a %h %F' \"$_ce\") || return 1; _ce_check || return 1; done; return 0; fi; " + "bad=$(/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 \\( ! -type f -o ! -uid \"$me\" -o -perm /022 -o -links +1 \\) -print -quit); [ -z \"$bad\" ]; }; " + "_ce_check() ( _nl=$(printf '\\n_'); _nl=${_nl%_}; " + "set -f; IFS=$_nl; for _ln in $_cs; do " + "_eu=${_ln%% *}; _r=${_ln#* }; _ea=${_r%% *}; _r=${_r#* }; _eh=${_r%% *}; _ef=${_r#* }; " + "[ \"$_eu\" = \"$me\" ] && [ $((0$_ea & 022)) -eq 0 ] && [ \"$_eh\" = 1 ] && " + "{ [ \"$_ef\" = 'regular file' ] || [ \"$_ef\" = 'regular empty file' ]; } || exit 1; " + "done; ); " + "set --; _cnt=0; _over=0; for _e in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do " + "[ -e \"$_e\" ] || [ -L \"$_e\" ] || continue; _cnt=$((_cnt+1)); if [ \"$_cnt\" -gt 200 ]; then _over=1; break; fi; " + "set -- \"$@\" \"$_e\"; done; if [ \"$_over\" -eq 1 ]; then _ce_find; elif [ $# -gt 0 ]; then " + "if _cs=$(st '%u %a %h %F' \"$@\" 2>/dev/null); then _ce_check; else _ce_find; fi; fi; ")

# Tail-recursively scan a string for disallowed ASCII control bytes (NUL..US or DEL).
def xal_has_bad_ctrl_loop(s, i, n):
    if (i >= n):
        return None
    elif ((al_at(s, i) < 32) or al_num_eq(al_at(s, i), 127)):
        return True
    else:
        return xal_has_bad_ctrl_loop(s, al_wrap((i + 1)), n)

# Return true if a path contains unsafe ASCII control bytes.
def xal_has_bad_ctrl_p(s):
    if (s is None):
        return None
    else:
        return xal_has_bad_ctrl_loop(s, 0, al_len(s))

# Check whether a path is non-empty and begins with '/'.
def xal_abs_path_p(p):
    return (
        al_bool((not (p is None))) and
        (al_bool((al_len(p) > 0)) and al_bool(al_num_eq(al_at(p, 0), 47)))
    )

# Check whether a path segment list contains "." or ".." dot segments.
def xal_has_dot_seg_p(segs):
    if (segs is None):
        return None
    elif (al_equal(head(segs), ".") or al_equal(head(segs), "..")):
        return True
    else:
        return xal_has_dot_seg_p(tail(segs))

# Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK); an entry that cannot be probed
# (EACCES, ENOTDIR, ELOOP) counts as one, so prefix walks over user-supplied cache paths fail closed.
# !caps: (!fs-ro !try)
def xal_lstat_symlink_p(p):
    st = xal_lstat_or_err(p)
    return (
        al_eq(st, sym("err")) or
        (al_bool((not (st is None))) and al_bool(al_num_eq((nth(2, st) & 61440), 40960)))
    )

# Check via sys-stat whether a path exists and resolves to a directory.
# !caps: (!fs-ro !try)
def xal_dir_p(p):
    st = xal_stat_quiet(p)
    return (al_bool((not (st is None))) and al_bool((not (nth(3, st) is None))))

# Compare needle bytes against haystack starting at byte offset pos.
def xal_match_at_loop(hay, pos, needle, j, nlen):
    if (j >= nlen):
        return True
    elif al_num_eq(al_at(hay, al_wrap((pos + j))), al_at(needle, j)):
        return xal_match_at_loop(hay, pos, needle, al_wrap((j + 1)), nlen)
    else:
        return None

# Scan NUL-delimited KEY=VAL entries in /proc/self/environ for an exact variable name match.
def xal_proc_env_find_loop(buf, pos, n, name, nlen):
    if (pos >= n):
        return None
    else:
        nul = bytes_find_byte(buf, pos, 0)
        end = (n if (nul < 0) else nul)
        elen = al_wrap((end - pos))
        if ((elen > nlen) and
            al_num_eq(al_at(buf, al_wrap((pos + nlen))), 61) and
            al_truthy(xal_match_at_loop(buf, pos, name, 0, nlen))):
            return cons(True, al_sub(buf, al_wrap((pos + al_wrap((nlen + 1)))), end))
        else:
            return xal_proc_env_find_loop(buf, al_wrap((end + 1)), n, name, nlen)

# Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
# !caps: (!fs-ro !exec !try)
def xal_getenv(name):
    pr = xa_try((lambda : read_file("/proc/self/environ")))
    if al_eq(al_at(pr, 0), sym("ok")):
        buf = al_at(pr, 1)
        hit = xal_proc_env_find_loop(buf, 0, al_len(buf), name, al_len(name))
        if (hit is None):
            return None
        else:
            return tail(hit)
    else:
        sh_cmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\""
        ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", name], "")
        if al_num_eq(nth(0, ex), 0):
            return nth(1, ex)
        else:
            return None

# Read physical current working directory via sys-getcwd under xa-try, returning nil on failure.
# !caps: (!fs-ro !try)
def xal_current_dir():
    r = xa_try((lambda : sys_getcwd()))
    if (al_eq(al_at(r, 0), sym("ok")) and al_truthy(xal_abs_path_p(al_at(r, 1)))):
        return al_at(r, 1)
    else:
        return None

# Iteratively resolve path segments via sys-lstat and sys-readlink up to 40 symlink hops (matching readlink -f);
# a component that cannot be probed resolves to nil like a missing one.
# !caps: (!fs-ro !try)
def xal_realpath_f_loop(cur, segs, hops, want_dir):
    if (hops > 40):
        return None
    elif (segs is None):
        if (al_truthy(want_dir) and
            al_truthy((lambda st: (al_bool((st is None)) or al_bool((nth(3, st) is None))))(xal_lstat_quiet(cur)))):
            return None
        else:
            return cur
    else:
        seg = head(segs)
        rem = tail(segs)
        if (al_equal(seg, "") or al_equal(seg, ".")):
            return xal_realpath_f_loop(cur, rem, hops, want_dir)
        elif al_equal(seg, ".."):
            cst = xal_lstat_quiet(cur)
            if ((cst is None) or (nth(3, cst) is None)):
                return None
            else:
                return xal_realpath_f_loop(xal_abs_parent(cur), rem, hops, want_dir)
        else:
            next = (("/" + seg) if al_equal(cur, "/") else (cur + "/" + seg))
            st = xal_lstat_quiet(next)
            if ((not (st is None)) and al_num_eq((nth(2, st) & 61440), 40960)):
                tgt = xal_readlink_quiet(next)
                if ((tgt is None) or al_num_eq(al_len(tgt), 0) or al_truthy(xal_has_bad_ctrl_p(tgt))):
                    return None
                else:
                    ttrail = (al_bool((al_len(tgt) > 1)) and al_bool(al_num_eq(al_at(tgt, al_wrap((al_len(tgt) - 1))), 47)))
                    nwant = ((want_dir if al_truthy(want_dir) else ttrail) if (rem is None) else want_dir)
                    tsegs = xal_split_segs(tgt)
                    base = ("/" if al_truthy(xal_abs_path_p(tgt)) else cur)
                    return xal_realpath_f_loop(base, append(tsegs, rem), al_wrap((hops + 1)), nwant)
            elif (rem is None):
                if (al_truthy(want_dir) and ((st is None) or (nth(3, st) is None))):
                    return None
                else:
                    return next
            elif ((not (st is None)) and (not (nth(3, st) is None))):
                return xal_realpath_f_loop(next, rem, hops, want_dir)
            else:
                return None

# Resolve canonical absolute path via native syscalls without forking, or return nil on failure.
# !caps: (!fs-ro !try)
def xal_realpath_f(path):
    if ((path is None) or al_num_eq(al_len(path), 0) or al_truthy(xal_has_bad_ctrl_p(path))):
        return None
    else:
        want_dir = (
            al_bool((al_len(path) > 1)) and
            al_bool(al_num_eq(al_at(path, al_wrap((al_len(path) - 1))), 47))
        )
        abs_p = (
            path
            if al_truthy(xal_abs_path_p(path))
            else (lambda cwd: (None if (cwd is None) else xal_path_join(cwd, path)))(xal_current_dir())
        )
        if (abs_p is None):
            return None
        else:
            return xal_realpath_f_loop("/", xal_split_segs(abs_p), 0, want_dir)

# Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else physical CWD) or nil.
# !caps: (!fs-ro !exec !try)
def xal_logical_cwd():
    phys = xal_current_dir()
    if (phys is None):
        return None
    else:
        pwd_raw = xal_getenv("PWD")
        if ((not (pwd_raw is None)) and
            al_truthy(xal_abs_path_p(pwd_raw)) and
            (not al_truthy(xal_has_bad_ctrl_p(pwd_raw)))):
            pwd_clean = xal_strip_trail_slashes(pwd_raw)
            if ((not al_truthy(xal_has_dot_seg_p(xal_split_segs(pwd_clean)))) and
                al_truthy(xal_dir_p(pwd_clean)) and
                al_equal(xal_realpath_f(pwd_clean), phys)):
                return pwd_clean
            else:
                return phys
        else:
            return phys

# Only the protected Apple /tmp and /var aliases can be crossed by a writable cache path.
# local
# !caps: !exec
def xal_os_link_p(path: str) -> bool:
    return (
        (al_equal(path, "/tmp") or al_equal(path, "/var")) and
        al_bool(al_num_eq(head(sys_exec(["/bin/sh", "-c", (xal_bsd_host_script() + "os_lnk \"$1\""), "_", path], "")), 0))
    )

# Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
# !caps: (!fs-ro !exec !try)
def xal_walk_abs_symlink_stack(segs, stk):
    if (segs is None):
        return None
    else:
        seg = head(segs)
        rem = tail(segs)
        if (al_equal(seg, "") or al_equal(seg, ".")):
            return xal_walk_abs_symlink_stack(rem, stk)
        elif al_equal(seg, ".."):
            return xal_walk_abs_symlink_stack(rem, (None if (stk is None) else tail(stk)))
        else:
            next = (("/" + seg) if (stk is None) else (head(stk) + "/" + seg))
            if (not al_truthy(xal_lstat_symlink_p(next))):
                return xal_walk_abs_symlink_stack(rem, cons(next, stk))
            elif al_truthy(xal_os_link_p(next)):
                return xal_walk_abs_symlink_stack(rem, [("/private" + next), "/private"])
            else:
                return next

# Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot bypass symlink checks.
# !caps: (!fs-ro !exec !try)
def xal_check_abs_symlink_hit(abs_path):
    return xal_walk_abs_symlink_stack(xal_split_segs(abs_path), None)

# Walk every prefix of a writable cache path (expanding logical $PWD for relative paths) and return the first symlink found.
# !caps: (!fs-ro !exec !try)
def xal_path_symlink_hit(path):
    if ((path is None) or al_num_eq(al_len(path), 0)):
        return None
    elif al_truthy(xal_has_bad_ctrl_p(path)):
        return path
    else:
        p = xal_strip_trail_slashes(path)
        if al_truthy(xal_abs_path_p(p)):
            return xal_check_abs_symlink_hit(p)
        else:
            lcwd = xal_logical_cwd()
            if (lcwd is None):
                return path
            else:
                return xal_check_abs_symlink_hit(xal_path_join(lcwd, p))

# Verify symlink-free prefixes, ancestor ownership/permissions, and 0700 private cache directory integrity, then reap stale temps and legacy cache files.
# !caps: (!fs-ro !exec !try)
def xal_prepare_cache_dir(path):
    if ((path is None) or
        al_num_eq(al_len(path), 0) or
        al_truthy(xal_has_bad_ctrl_p(path)) or
        (not (xal_path_symlink_hit(path) is None))):
        return None
    else:
        cpath = xal_strip_trail_slashes(path)
        lst = xal_lstat_or_err(cpath)
        if (al_eq(lst, sym("err")) or (al_truthy(lst) and al_num_eq((nth(2, lst) & 61440), 40960))):
            return None
        else:
            need_tmp, need_old = (xal_cache_reap_needs(cpath) if (al_truthy(lst) and al_truthy(nth(3, lst))) else (None, None))
            check = ("set -eu; umask 077; LC_ALL=C; export LC_ALL; " + xal_bsd_host_script() + xal_bsd_stat_script() + xal_bsd_realpath_script() + xal_chk_pfx_script() + "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$(_rp_m \"$1\"); chk_pfx \"$directory\"; " + xal_sh_me_script() + xal_check_ancestors_script() + "[ -d \"$directory\" ] || _mkdir \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; " + "_ds=$(st '%u %a' \"$directory\"); set -- $_ds; [ \"$1\" = \"$me\" ]; { [ \"$2\" = 700 ] || [ \"$2\" = 2700 ]; }; " + xal_check_cache_entries_script() + (xal_reap_stale_tmps_script() if al_truthy(need_tmp) else "") + (xal_reap_old_format_script() if al_truthy(need_old) else "") + "printf %s \"$directory\"")
            res = sys_exec(["/bin/sh", "-c", check, "_", cpath], "")
            if al_num_eq(head(res), 0):
                return head(tail(res))
            else:
                return None

# Strip trailing '/' bytes from a non-root path.
def xal_strip_trail_slashes_loop(p, hi):
    if ((hi > 1) and al_num_eq(al_at(p, al_wrap((hi - 1))), 47)):
        return xal_strip_trail_slashes_loop(p, al_wrap((hi - 1)))
    else:
        return al_sub(p, 0, hi)

# Return path with redundant trailing '/' characters removed while preserving "/".
def xal_strip_trail_slashes(p):
    n = al_len(p)
    if (n <= 1):
        return p
    else:
        return xal_strip_trail_slashes_loop(p, n)

# Tail-recursively split a POSIX path string on '/' into non-empty segments.
def xal_split_segs_loop(s, i, n, start, acc):
    if (i >= n):
        return reverse((cons(al_sub(s, start, i), acc) if (i > start) else acc))
    elif al_num_eq(al_at(s, i), 47):
        acc2 = (cons(al_sub(s, start, i), acc) if (i > start) else acc)
        return xal_split_segs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), acc2)
    else:
        return xal_split_segs_loop(s, al_wrap((i + 1)), n, start, acc)

# Split a POSIX path on '/' into non-empty components.
def xal_split_segs(s):
    return xal_split_segs_loop(s, 0, al_len(s), 0, None)

# Pop the last segment of an absolute canonical path, clamping at "/".
def xal_abs_parent(cur):
    n = al_len(cur)
    if (n <= 1):
        return "/"
    else:
        idx = xal_rfind_byte(cur, 47, al_wrap((n - 1)))
        if (idx <= 0):
            return "/"
        else:
            return al_sub(cur, 0, idx)

# Walk canonical path segments via sys-lstat and sys-readlink (up to 40 symlink hops), matching realpath -m; a
# component that cannot be probed (EACCES, ENOTDIR, ELOOP) yields nil, so callers take the /bin/sh fallback.
# !caps: (!fs-ro !try)
def xal_realpath_m_loop(cur, segs, hops):
    if (hops > 40):
        return None
    elif (segs is None):
        return cur
    else:
        seg = head(segs)
        rem = tail(segs)
        if (al_equal(seg, "") or al_equal(seg, ".")):
            return xal_realpath_m_loop(cur, rem, hops)
        elif al_equal(seg, ".."):
            return xal_realpath_m_loop(xal_abs_parent(cur), rem, hops)
        else:
            next_p = (("/" + seg) if al_equal(cur, "/") else (cur + "/" + seg))
            st = xal_lstat_or_err(next_p)
            if al_eq(st, sym("err")):
                return None
            elif ((not (st is None)) and al_num_eq((nth(2, st) & 61440), 40960)):
                target = xal_readlink_quiet(next_p)
                if ((target is None) or
                    al_num_eq(al_len(target), 0) or
                    al_truthy(xal_has_nul_p(target, 0, al_len(target)))):
                    return None
                else:
                    base = ("/" if al_num_eq(al_at(target, 0), 47) else cur)
                    return xal_realpath_m_loop(base, append(xal_split_segs(target), rem), al_wrap((hops + 1)))
            else:
                return xal_realpath_m_loop(next_p, rem, hops)

# Canonicalize path using native syscalls without forking (matching realpath -m), returning nil on symlink loop, NUL,
# an unreadable working directory, or a component that cannot be probed.
# !caps: (!fs-ro !try)
def xal_realpath_missing(path):
    if ((path is None) or
        al_num_eq(al_len(path), 0) or
        al_truthy(xal_has_nul_p(path, 0, al_len(path)))):
        return None
    else:
        abs_p = (
            path
            if al_num_eq(al_at(path, 0), 47)
            else (
                lambda cwd:
                    (None if ((cwd is None) or al_num_eq(al_len(cwd), 0)) else (("/" + path) if al_equal(cwd, "/") else (cwd + "/" + path)))
            )(xal_current_dir())
        )
        if (abs_p is None):
            return None
        else:
            return xal_realpath_m_loop("/", xal_split_segs(abs_p), 0)

# Natively compute (values out_r out_p out_d) matching xal-sh-resolve-out-script without forking.
# !caps: (!fs-ro !try)
def xal_resolve_out_native(out):
    if ((out is None) or al_num_eq(al_len(out), 0)):
        return (None, None, None)
    else:
        out_r = xal_realpath_missing(out)
        if (out_r is None):
            return (None, None, None)
        else:
            tpath = xal_strip_trail_slashes(out)
            tn = al_len(tpath)
            sl = xal_rfind_byte(tpath, 47, al_wrap((tn - 1)))
            if al_equal(tpath, "/"):
                return (out_r, "/", "/")
            elif (sl >= 0):
                d = ("/" if al_num_eq(sl, 0) else al_sub(tpath, 0, sl))
                b = al_sub(tpath, al_wrap((sl + 1)), tn)
                out_p = xal_realpath_missing(d)
                if (out_p is None):
                    return (None, None, None)
                else:
                    out_d = (out_p if (al_num_eq(al_len(b), 0) or al_equal(b, ".")) else (xal_realpath_missing((out_p + "/..")) if al_equal(b, "..") else (("/" + b) if al_equal(out_p, "/") else (out_p + "/" + b))))
                    if (out_d is None):
                        return (None, None, None)
                    else:
                        return (out_r, out_p, out_d)
            elif (al_equal(tpath, ".") or al_equal(tpath, "..")):
                out_p = xal_realpath_missing(".")
                if (out_p is None):
                    return (None, None, None)
                else:
                    return (out_r, out_p, out_r)
            else:
                out_p = xal_realpath_missing(".")
                if (out_p is None):
                    return (None, None, None)
                else:
                    return (out_r, out_p, (("/" + tpath) if al_equal(out_p, "/") else (out_p + "/" + tpath)))

# Check whether canonical path a equals or lies inside canonical directory b.
def xal_in_dir_p(a, b):
    la = al_len(a)
    lb = al_len(b)
    if al_equal(a, b):
        return True
    elif al_equal(b, "/"):
        return True
    elif ((la > lb) and al_truthy(string_eq_at(a, 0, b)) and al_num_eq(al_at(a, lb), 47)):
        return True
    else:
        return None

# Return true only if both stat records exist and match on size, mtime, mode, and is-dir (necessary condition for hardlink -ef).
def xal_stat_may_be_ef_p(st1, st2):
    return (
        al_bool((not (st1 is None))) and
        (
            al_bool((not (st2 is None))) and
            (
                al_bool(al_num_eq(head(st1), head(st2))) and
                (
                    al_bool(al_num_eq(head(tail(st1)), head(tail(st2)))) and
                    (al_bool(al_num_eq(nth(2, st1), nth(2, st2))) and al_equal(nth(3, st1), nth(3, st2)))
                )
            )
        )
    )

# Read /proc/self/environ under xa-try, returning the raw NUL-delimited buffer or nil.
# !caps: (!fs-ro !try)
def xal_read_proc_env():
    r = xa_try((lambda : read_file("/proc/self/environ")))
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return None

# Scan a NUL-delimited /proc/self/environ buffer for 'KEY=' and return its value or nil.
def xal_env_get_loop(buf, pos, n, pfx, plen):
    if (pos >= n):
        return None
    else:
        nul = bytes_find_byte(buf, pos, 0)
        end = (n if (nul < 0) else nul)
        nxt = (n if (nul < 0) else al_wrap((nul + 1)))
        if ((al_wrap((end - pos)) >= plen) and al_truthy(string_eq_at(buf, pos, pfx))):
            return al_sub(buf, al_wrap((pos + plen)), end)
        else:
            return xal_env_get_loop(buf, nxt, n, pfx, plen)

# Look up an environment variable name in a /proc/self/environ buffer, returning nil if absent.
def xal_env_get(env_buf, name):
    if (env_buf is None):
        return None
    else:
        pfx = (name + "=")
        return xal_env_get_loop(env_buf, 0, al_len(env_buf), pfx, al_len(pfx))

# Derive (values key-file-path explicit-p) from /proc/self/environ matching xal-cache-secret-script.
def xal_default_key_from_env(env_buf):
    akf = xal_env_get(env_buf, "ALIEN_XAO_KEY_FILE")
    if (al_truthy(akf) and (al_len(akf) > 0)):
        return (akf, True)
    else:
        xdg = xal_env_get(env_buf, "XDG_CONFIG_HOME")
        if (al_truthy(xdg) and (al_len(xdg) > 0)):
            return ((xdg + "/alien/xao-cache.key"), None)
        else:
            hm = xal_env_get(env_buf, "HOME")
            if (al_truthy(hm) and (al_len(hm) > 0)):
                return ((hm + "/.config/alien/xao-cache.key"), None)
            else:
                return (None, None)

# Strip trailing LF bytes from a key file read natively so it matches POSIX $(cat -- "$kf").
def xal_trim_trail_lf(s, hi):
    if ((hi > 0) and al_num_eq(al_at(s, al_wrap((hi - 1))), 10)):
        return xal_trim_trail_lf(s, al_wrap((hi - 1)))
    else:
        return al_sub(s, 0, hi)

# Return the POSIX shell snippet canonicalizing --out-elf into target realpath (out_r), parent realpath (out_p), and symlink-preserving path (out_d).
def xal_sh_resolve_out_script() -> str:
    return (xal_bsd_host_script() + xal_bsd_realpath_script() + "[ -n \"$out\" ] || exit 2; " + "out_r=$(_rp_m \"$out\") || exit 2; t=$out; while [ \"${t%/}\" != \"$t\" ] && [ \"$t\" != \"/\" ]; do t=${t%/}; done; " + "case \"$t\" in /) out_p=/; out_d=/ ;; */*) d=${t%/*}; d=${d:-/}; b=${t##*/}; out_p=$(_rp_m \"$d\") || exit 2; " + "case \"$b\" in ''|.) out_d=$out_p ;; ..) out_d=$(_rp_m \"$out_p/..\") || exit 2 ;; *) out_d=${out_p%/}/$b ;; esac ;; " + ".|..) out_p=$(_rp_m .) || exit 2; out_d=$out_r ;; *) out_p=$(_rp_m .) || exit 2; out_d=${out_p%/}/$t ;; esac; ")

# Turn a tagged cache-alias probe result (key:/plan:/cache:/stage:) into a clear error message.
def xal_format_cache_alias(raw: str) -> str:
    if ((al_len(raw) >= 4) and al_equal(al_sub(raw, 0, 4), "key:")):
        return ("XAO output aliases the XAO cache key file: " + al_sub(raw, 4, al_len(raw)))
    elif ((al_len(raw) >= 5) and al_equal(al_sub(raw, 0, 5), "plan:")):
        return ("XAO output aliases the XAO cache plan file: " + al_sub(raw, 5, al_len(raw)))
    elif ((al_len(raw) >= 6) and al_equal(al_sub(raw, 0, 6), "cache:")):
        return ("XAO output aliases the XAO cache directory or a file inside it: " + al_sub(raw, 6, al_len(raw)))
    elif ((al_len(raw) >= 6) and al_equal(al_sub(raw, 0, 6), "stage:")):
        return ("XAO output aliases the XAO private staging directory: " + al_sub(raw, 6, al_len(raw)))
    else:
        return ("XAO output aliases an XAO cache path: " + raw)

# Shell fallback for xal-output-cache-alias used only on symlink loops, missing /proc/self/environ, or hardlink stat collisions.
# !caps: !exec
def xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir):
    check = ("out=$1; cdir=$2; kf=$3; pf=$4; sdir=$5; " + xal_sh_resolve_out_script() + "in_dir() { [ \"$1\" = \"$2\" ] && return 0; case \"$2\" in /) return 0;; *) case \"$1\" in \"$2\"/*) return 0;; esac;; esac; return 1; }; " + "same_p() { [ \"$out\" -ef \"$1\" ] && return 0; r=$(_rp_m \"$1\") || exit 2; [ \"$out_r\" = \"$r\" ] || [ \"$out_d\" = \"$r\" ]; }; " + "if [ -z \"$kf\" ]; then " + "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; " + "elif [ -n \"${XDG_CONFIG_HOME:-}\" ]; then kf=$XDG_CONFIG_HOME/alien/xao-cache.key; " + "elif [ -n \"${HOME:-}\" ]; then kf=$HOME/.config/alien/xao-cache.key; fi; fi; " + "if [ -n \"$kf\" ] && same_p \"$kf\"; then printf 'key:%s' \"$kf\" || exit 2; exit 0; fi; " + "if [ -n \"$pf\" ] && same_p \"$pf\"; then printf 'plan:%s' \"$pf\" || exit 2; exit 0; fi; " + "if [ -n \"$cdir\" ]; then cr=$(_rp_m \"$cdir\") || exit 2; " + "if [ \"$out\" -ef \"$cdir\" ] || in_dir \"$out_r\" \"$cr\" || in_dir \"$out_d\" \"$cr\" || in_dir \"$out_p\" \"$cr\"; then printf 'cache:%s' \"$cr\" || exit 2; exit 0; fi; fi; " + "if [ -n \"$sdir\" ]; then sr=$(_rp_m \"$sdir\") || exit 2; " + "if [ \"$out\" -ef \"$sdir\" ] || in_dir \"$out_r\" \"$sr\" || in_dir \"$out_d\" \"$sr\" || in_dir \"$out_p\" \"$sr\"; then printf 'stage:%s' \"$sr\" || exit 2; exit 0; fi; fi; " + "exit 1")
    res = sys_exec(
        [
            "/bin/sh",
            "-c",
            check,
            "_",
            output,
            ("" if (cache_dir is None) else cache_dir),
            ("" if (key_path is None) else key_path),
            ("" if (plan_path is None) else plan_path),
            ("" if (staging_dir is None) else staging_dir)
        ],
        ""
    )
    if al_num_eq(head(res), 0):
        return (xal_format_cache_alias(head(tail(res))), None)
    elif al_num_eq(head(res), 1):
        return (None, None)
    else:
        return (None, "Cannot check XAO output against XAO cache paths")

# Check whether a single target path aliases output natively (returns 'yes, 'no, or 'fallback for hardlink/symlink-loop).
# !caps: (!fs-ro !try)
def xal_native_same_p(out_r, out_d, out_st, target):
    tr = xal_realpath_missing(target)
    if (tr is None):
        return sym("fallback")
    elif (al_equal(out_r, tr) or al_equal(out_d, tr)):
        return sym("yes")
    elif (al_truthy(out_st) and al_truthy(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(target)))):
        return sym("fallback")
    else:
        return sym("no")

# Check whether a directory target aliases or encloses output natively (returns (values 'yes|'no|'fallback canon-dir)).
# !caps: (!fs-ro !try)
def xal_native_in_dir_p(out_r, out_p, out_d, out_st, dir):
    dr = xal_realpath_missing(dir)
    if (dr is None):
        return (sym("fallback"), None)
    elif (al_truthy(xal_in_dir_p(out_r, dr)) or
        al_truthy(xal_in_dir_p(out_d, dr)) or
        al_truthy(xal_in_dir_p(out_p, dr))):
        return (sym("yes"), dr)
    elif (al_truthy(out_st) and al_truthy(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(dir)))):
        return (sym("fallback"), dr)
    else:
        return (sym("no"), dr)

# Refuse --out-elf aliasing the cache key file, plan file, cache dir (or any path inside it),
# or the private staging dir: natively with zero forks, falling back to /bin/sh only on symlink loops or hardlink stat collisions.
# !caps: (!fs-ro !exec !try)
def xal_output_cache_alias(output, cache_dir, key_path, plan_path, staging_dir):
    out_r, out_p, out_d = xal_resolve_out_native(output)
    if (out_r is None):
        return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
    else:
        env_buf = (xal_read_proc_env() if ((key_path is None) or al_num_eq(al_len(key_path), 0)) else None)
        kf = (key_path if (al_truthy(key_path) and (al_len(key_path) > 0)) else (None if (env_buf is None) else (lambda dkf, _exp: (dkf if al_truthy(dkf) else ""))(*(xal_default_key_from_env(env_buf)))))
        if (kf is None):
            return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
        else:
            out_st = xal_stat_quiet(output)
            kres = (xal_native_same_p(out_r, out_d, out_st, kf) if (al_len(kf) > 0) else sym("no"))
            if al_eq(kres, sym("yes")):
                return (xal_format_cache_alias(("key:" + kf)), None)
            elif al_eq(kres, sym("fallback")):
                return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
            else:
                pres = (
                    xal_native_same_p(out_r, out_d, out_st, plan_path)
                    if (al_truthy(plan_path) and (al_len(plan_path) > 0))
                    else sym("no")
                )
                if al_eq(pres, sym("yes")):
                    return (xal_format_cache_alias(("plan:" + plan_path)), None)
                elif al_eq(pres, sym("fallback")):
                    return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
                else:
                    cres, cr = (
    xal_native_in_dir_p(out_r, out_p, out_d, out_st, cache_dir)
    if (al_truthy(cache_dir) and (al_len(cache_dir) > 0))
    else (sym("no"), None)
)
                    if al_eq(cres, sym("yes")):
                        return (xal_format_cache_alias(("cache:" + cr)), None)
                    elif al_eq(cres, sym("fallback")):
                        return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
                    else:
                        sres, sr = (
    xal_native_in_dir_p(out_r, out_p, out_d, out_st, staging_dir)
    if (al_truthy(staging_dir) and (al_len(staging_dir) > 0))
    else (sym("no"), None)
)
                        if al_eq(sres, sym("yes")):
                            return (xal_format_cache_alias(("stage:" + sr)), None)
                        elif al_eq(sres, sym("fallback")):
                            return xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
                        else:
                            return (None, None)

# Check in bounded argv batches (falling back to size 1 on E2BIG) whether --out-elf aliases any build input file.
# !caps: !exec
def xal_output_input_alias_loop(output: str, inputs: XalStrlist, batch_size: int):
    if (inputs is None):
        return (None, None)
    else:
        batch, remaining = xal_split_prefix(inputs, batch_size, None)
        check = ("out=$1; shift; " + xal_sh_resolve_out_script() + (
            ("check_batch() { resolved=$(_rp_m \"$@\" && printf .) || return; " + "nl='\n'; alias=; for input do case $resolved in *\"$nl\"*) ;; *) return;; esac; " + "in_r=${resolved%%\"$nl\"*}; resolved=${resolved#*\"$nl\"}; " + "if [ -z \"$alias\" ] && { [ \"$out\" -ef \"$input\" ] || [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; }; then alias=$input; fi; " + "done; [ \"$resolved\" = . ] || return; [ -n \"$alias\" ] || exit 1; printf %s \"$alias\" || exit 2; exit 0; }; " + "check_batch \"$@\"; ")
            if pairp(tail(batch))
            else ""
        ) + "for input do if [ \"$out\" -ef \"$input\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; " + "in_r=$(_rp_m \"$input\") || exit 2; if [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; done; exit 1")
        res = sys_exec(cons("/bin/sh", cons("-c", cons(check, cons("_", cons(output, batch))))), "")
        if al_num_eq(head(res), 0):
            return (head(tail(res)), None)
        elif al_num_eq(head(res), 1):
            return xal_output_input_alias_loop(output, remaining, batch_size)
        elif pairp(tail(batch)):
            return xal_output_input_alias_loop(output, inputs, 1)
        else:
            return (None, "Cannot check XAO output against build inputs")

# Scan input paths natively against resolved output path, collecting only hardlink stat-collision candidates for shell -ef verification.
# !caps: (!fs-ro !try)
def xal_output_input_alias_native_loop(inputs, out_r, out_d, out_st, need_ef):
    if (inputs is None):
        return (None, reverse(need_ef), None)
    else:
        inp = head(inputs)
        in_r = xal_realpath_missing(inp)
        if (in_r is None):
            return (None, inputs, True)
        elif (al_equal(out_r, in_r) or al_equal(out_d, in_r)):
            return (inp, None, None)
        elif (al_truthy(out_st) and al_truthy(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(inp)))):
            return xal_output_input_alias_native_loop(tail(inputs), out_r, out_d, out_st, cons(inp, need_ef))
        else:
            return xal_output_input_alias_native_loop(tail(inputs), out_r, out_d, out_st, need_ef)

# Verify --out-elf does not alias the compiler binary, manifest, or any manifest source file (zero forks unless hardlink stat match or symlink loop).
# !caps: (!fs-ro !exec !try)
def xal_output_input_alias(output, inputs):
    out_r, _out_p, out_d = xal_resolve_out_native(output)
    if (out_r is None):
        return xal_output_input_alias_loop(output, inputs, 16)
    else:
        hit, need_ef, full_fb = xal_output_input_alias_native_loop(inputs, out_r, out_d, xal_stat_quiet(output), None)
        if al_truthy(hit):
            return (hit, None)
        elif al_truthy(full_fb):
            return xal_output_input_alias_loop(output, inputs, 16)
        elif (need_ef is None):
            return (None, None)
        else:
            return xal_output_input_alias_loop(output, inputs, 16)

# Normalize target triples (x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios,
# aarch64-apple-ios-sim, x86_64-pc-windows-msvc) or return nil on invalid targets.
def xal_norm_target(tgt: str):
    if (al_equal(tgt, "x86_64-linux") or al_equal(tgt, "x86-64-linux")):
        return "x86_64-linux"
    elif (al_equal(tgt, "aarch64-linux") or
        al_equal(tgt, "arm64-linux") or
        al_equal(tgt, "aarch64") or
        al_equal(tgt, "arm64")):
        return "aarch64-linux"
    elif (al_equal(tgt, "aarch64-apple-darwin") or
        al_equal(tgt, "arm64-darwin") or
        al_equal(tgt, "macos-arm64") or
        al_equal(tgt, "arm64-apple-darwin")):
        return "aarch64-apple-darwin"
    elif (al_equal(tgt, "aarch64-apple-ios") or
        al_equal(tgt, "arm64-ios") or
        al_equal(tgt, "arm64-apple-ios")):
        return "aarch64-apple-ios"
    elif (al_equal(tgt, "aarch64-apple-ios-sim") or
        al_equal(tgt, "arm64-ios-sim") or
        al_equal(tgt, "arm64-apple-ios-sim")):
        return "aarch64-apple-ios-sim"
    elif (al_equal(tgt, "x86_64-pc-windows-msvc") or
        al_equal(tgt, "x86-64-pc-windows-msvc") or
        al_equal(tgt, "x86-64-windows") or
        al_equal(tgt, "x86_64-windows") or
        al_equal(tgt, "win64")):
        return "x86_64-pc-windows-msvc"
    else:
        return None

