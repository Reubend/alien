# [Alien pure view (python) | 173 fns, 0 structs | 21 effectful]
# effects: spawn=2, pmap=2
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Check whether a byte is Lisp whitespace recognized by the signature scanner (matches parse-lisp).
def xal_is_lisp_ws(c: int) -> bool:
    return (
        al_bool(al_num_eq(c, 32)) or
        (al_bool(al_num_eq(c, 10)) or (al_bool(al_num_eq(c, 9)) or al_bool(al_num_eq(c, 13))))
    )

# Check whether a byte delimits a Lisp atom token in the signature scanner.
def xal_is_lisp_delim(c: int) -> bool:
    return al_or(
        xal_is_lisp_ws(c),
        lambda: (
            al_bool(al_num_eq(c, 40)) or
            (
                al_bool(al_num_eq(c, 41)) or
                (
                    al_bool(al_num_eq(c, 34)) or
                    (
                        al_bool(al_num_eq(c, 39)) or
                        (al_bool(al_num_eq(c, 59)) or (al_bool(al_num_eq(c, 44)) or al_bool(al_num_eq(c, 96))))
                    )
                )
            )
        )
    )

# Skip a double-quoted Lisp string literal while respecting backslash escapes.
def xal_skip_lisp_str(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    else:
        c = al_at(s, i)
        if al_num_eq(c, 34):
            return al_wrap((i + 1))
        elif al_num_eq(c, 92):
            return xal_skip_lisp_str(s, al_wrap((i + 2)), n)
        else:
            return xal_skip_lisp_str(s, al_wrap((i + 1)), n)

# |...| symbol token (only at a token start, like the compiler's reader): runs to the matching unescaped `|`
# (backslash escapes the next byte); an unterminated one runs to the end of the text.
def xal_skip_bar_sym(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    else:
        c = al_at(s, i)
        if al_num_eq(c, 124):
            return al_wrap((i + 1))
        elif al_num_eq(c, 92):
            return xal_skip_bar_sym(s, al_wrap((i + 2)), n)
        else:
            return xal_skip_bar_sym(s, al_wrap((i + 1)), n)

# Symbol name of a |...| token, decoded by the compiler's own reader (case folding and escapes included).
# An unreadable token (unterminated) keeps its raw text.
def xal_bar_name(raw: str) -> str:
    r = try_parse_lisp(raw)
    if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1)) and symbolp(head(al_at(r, 1)))):
        return str(head(al_at(r, 1)))
    else:
        return raw

# Scan to the end of a Lisp atom and track whether any uppercase ASCII letter requires downcasing.
def xal_scan_lisp_atom(s: str, i: int, n: int, has_up: bool):
    if (i >= n):
        return (i, has_up)
    else:
        c = al_at(s, i)
        if al_truthy(xal_is_lisp_delim(c)):
            return (i, has_up)
        else:
            return xal_scan_lisp_atom(s, al_wrap((i + 1)), n, (has_up if al_truthy(has_up) else (al_bool((c >= 65)) and al_bool((c <= 90)))))

# Map a capability name string (io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, dyn, ffi) to its bitmask.
def xal_cap_name_mask(c: str) -> int:
    if al_equal(c, "io"):
        return 1
    elif al_equal(c, "fs-ro"):
        return 2
    elif al_equal(c, "fs-rw"):
        return 4
    elif al_equal(c, "fs"):
        return 6
    elif al_equal(c, "net"):
        return 8
    elif al_equal(c, "exec"):
        return 16
    elif al_equal(c, "actors"):
        return 32
    elif al_equal(c, "jit"):
        return 64
    elif al_equal(c, "try"):
        return 128
    elif al_equal(c, "dyn"):
        return 256
    elif al_equal(c, "ffi"):
        return 512
    else:
        return 0

# Convert a '!cap' token into its capability bitmask, or 0 if not a capability annotation.
def xal_cap_tok_mask(tok: str) -> int:
    n = al_len(tok)
    if ((n >= 2) and al_num_eq(al_at(tok, 0), 33)):
        return xal_cap_name_mask(al_sub(tok, 1, n))
    else:
        return 0

# Store a positive uniqueness/capability bitmask for name, deleting any stale zero entry.
def xal_put_nonzero_mask(mp: XalIntmap, nm: str, mask: int) -> XalIntmap:
    if (mask > 0):
        return map_put(mp, nm, mask)
    elif (nm in mp):
        return map_del(mp, nm)
    else:
        return mp

# Record a top-level public or private defun signature and its uniqueness/capability masks.
def xal_rec_defun(meta: list[Any], umask: int, cmask: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], mst: list[Any]):
    kind = al_at(meta, 0)
    name = al_at(meta, 1)
    pc = al_at(meta, 2)
    if al_num_eq(kind, 1):
        uq1 = xal_put_nonzero_mask(al_at(mst, 9), name, umask)
        cp1 = xal_put_nonzero_mask(al_at(mst, 11), name, cmask)
        return (map_put(defuns, name, pc), ldefuns, cons(cons(name, pc), top_ord), map_put(map_put(mst, 9, uq1), 11, cp1))
    else:
        return (defuns, map_put(ldefuns, name, pc), top_ord, mst)

# Qualify module-local definitions as '<mod>/<name>' and promote exported defs to public signatures.
def xal_finalize_mod_defs_loop(cur_mod: str, mexp: XalStrset, mdefs: XalVeclist, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], uniqs: XalIntmap, caps: XalIntmap):
    if (mdefs is None):
        return (defuns, ldefuns, top_ord, uniqs, caps)
    else:
        ent = head(mdefs)
        kind = al_at(ent, 0)
        raw = al_at(ent, 1)
        ar = al_at(ent, 2)
        umask = al_at(ent, 3)
        cmask = al_at(ent, 4)
        mangled = (cur_mod + "/" + raw)
        is_exp = (al_bool((raw in mexp)) or (al_bool(("*" in mexp)) or al_bool((":all" in mexp))))
        if (al_num_eq(kind, 1) and al_truthy(is_exp)):
            return xal_finalize_mod_defs_loop(cur_mod, mexp, tail(mdefs), map_put(defuns, mangled, ar), ldefuns, cons(cons(mangled, ar), top_ord), xal_put_nonzero_mask(uniqs, mangled, umask), xal_put_nonzero_mask(caps, mangled, cmask))
        else:
            return xal_finalize_mod_defs_loop(cur_mod, mexp, tail(mdefs), defuns, map_put(ldefuns, mangled, ar), top_ord, uniqs, caps)

# Build a set of raw unqualified function names defined inside the current (module ...) block.
def xal_mdefs_raw_map(mdefs: XalVeclist, acc: XalUniqstrset) -> XalUniqstrset:
    if (mdefs is None):
        return acc
    else:
        return xal_mdefs_raw_map(tail(mdefs), map_put(acc, al_at(head(mdefs), 1), True))

# Propagate unresolved module-body symbol references to top-level refs after excluding module-local defs.
def xal_flush_mod_refs_loop(ks: XalStrlist, mraw: XalStrset, tr: XalStrset) -> XalStrset:
    if (ks is None):
        return tr
    else:
        k = head(ks)
        return xal_flush_mod_refs_loop(tail(ks), mraw, (tr if (k in mraw) else map_put(tr, k, True)))

# Flush deferred symbol references recorded inside a closed (module ...) block into unit-level references.
def xal_flush_mod_refs(mst: list[Any]) -> XalStrset:
    mrefs = al_at(mst, 13)
    if al_num_eq(al_len(mrefs), 0):
        return al_at(mst, 12)
    else:
        return xal_flush_mod_refs_loop(map_keys(mrefs), xal_mdefs_raw_map(al_at(mst, 2), {}), al_at(mst, 12))

# Record a parsed defun signature either at file scope or inside the active (module ...) accumulator.
def xal_rec_form_def(kind: int, name: str, pc: int, umask: int, cmask: int, mst: list[Any], defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair]):
    cur_mod = al_at(mst, 0)
    bmask = al_at(mst, 14)
    mst0 = map_put(map_put(map_put(map_put(mst, 7, 0), 8, 0), 10, 0), 14, 0)
    if al_num_eq(al_len(cur_mod), 0):
        return xal_rec_defun([kind, name, pc], umask, cmask, defuns, ldefuns, top_ord, (
            map_put(mst0, 15, xal_put_nonzero_mask(al_at(mst0, 15), name, bmask))
            if al_num_eq(kind, 1)
            else mst0
        ))
    else:
        nm2 = map_put(map_put(mst0, 2, cons([kind, name, pc, umask, cmask, bmask], al_at(mst0, 2))), 3, map_put(al_at(mst0, 3), name, True))
        return (defuns, ldefuns, top_ord, nm2)

# Append a length-prefixed token to the structural declaration fingerprint stream for cache invalidation.
def xal_push_decl_tok(mst: list[Any], tok: str) -> list[Any]:
    acc = al_at(mst, 6)
    return map_put(mst, 6, cons(tok, cons(bytes_u32(al_len(tok)), acc)))

# Append sorted '<pfx><name>:<mask>' tokens into the declaration hash stream so mask changes invalidate caches.
def xal_push_mask_decls_loop(pfx: str, keys: XalStrlist, mp: XalIntmap, acc: XalStrlist) -> XalStrlist:
    if (keys is None):
        return acc
    else:
        k = head(keys)
        tok = (pfx + k + ":" + str(al_map_get_or(mp, k, 0)))
        return xal_push_mask_decls_loop(pfx, tail(keys), mp, cons(tok, cons(bytes_u32(al_len(tok)), acc)))

# Mark the start of a structural top-level declaration (macro/struct/data/import/export) in the fingerprint stream.
def xal_decl_start(mst: list[Any], kind: str) -> list[Any]:
    cur_mod = al_at(mst, 0)
    return xal_push_decl_tok(xal_push_decl_tok(mst, ("@" + cur_mod)), ("(" + kind))

# Append sorted uniqueness and capability mask tokens to the declaration stream and return its SHA-256 hash.
def xal_finish_scan_decls(u2: XalIntmap, c2: XalIntmap, mst: list[Any]) -> str:
    ukeys = map_keys(u2)
    drev1 = (
        al_at(mst, 6)
        if (ukeys is None)
        else xal_push_mask_decls_loop("!u:", xal_sort_str_list(ukeys), u2, al_at(mst, 6))
    )
    ckeys = map_keys(c2)
    drev2 = (
        drev1
        if (ckeys is None)
        else xal_push_mask_decls_loop("!c:", xal_sort_str_list(ckeys), c2, drev1)
    )
    b2 = al_at(mst, 15)
    bkeys = map_keys(b2)
    drev3 = (
        drev2
        if (bkeys is None)
        else xal_push_mask_decls_loop("!b:", xal_sort_str_list(bkeys), b2, drev2)
    )
    if (drev3 is None):
        return ""
    else:
        return xal_hash16(bytes_concat(reverse(drev3)))

# Check whether the signature scanner state is currently inspecting a defun's return-type or capability header.
def xal_scan_in_hdr_p(hst: int) -> bool:
    return (
        al_bool(al_num_eq(hst, 9)) or
        (
            al_bool(al_num_eq(hst, 10)) or
            (
                al_bool(al_num_eq(hst, 12)) or
                (al_bool(al_num_eq(hst, 13)) or (al_bool(al_num_eq(hst, 14)) or al_bool(al_num_eq(hst, 17))))
            )
        )
    )

# Skip a string while preserving declaration tokens and closing any pending signature.
# local
def xal_scan_string(s: str, i: int, n: int, depth: int, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], refs: XalUniqstrset, mst: list[Any], bdepth: int) -> list[Any]:
    ni = xal_skip_lisp_str(s, al_wrap((i + 1)), n)
    if al_num_eq(depth, bdepth):
        return xal_scan_loop(s, ni, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
    elif al_num_eq(hst, 10):
        return xal_scan_loop(s, ni, n, depth, None, 12, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst)
    elif al_truthy(xal_scan_in_hdr_p(hst)):
        d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), (al_at(mst, 10) if (al_num_eq(hst, 14) or al_num_eq(hst, 17)) else 0), mst, defuns, ldefuns, top_ord)
        return xal_scan_loop(s, ni, n, depth, None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    else:
        nmst0 = (xal_push_decl_tok(mst, al_sub(s, i, ni)) if (al_num_eq(hst, 8) or al_num_eq(hst, 7)) else mst)
        nmst = (
            (
                lambda ptok:
                    (
                        lambda k:
                            (
                                lambda is_bang:
                                    (
                                        lambda um0:
                                            (
                                                lambda um1:
                                                    map_put(map_put(nmst0, 7, um1), 8, al_wrap((ptok + 1)))
                                            )((
                                                    (um0 | al_wrap((1 << (k & 63))))
                                                    if (al_truthy(is_bang) and al_num_eq((um0 & al_wrap((1 << (k & 63)))), 0))
                                                    else um0
                                                ))
                                    )(al_at(nmst0, 7))
                            )((
                                    al_bool(al_num_eq(ptok, 1)) and
                                    (
                                        al_bool((al_wrap((ni - i)) >= 4)) and
                                        (
                                            al_bool(al_num_eq(al_at(s, al_wrap((i + 1))), 33)) and
                                            (al_bool((k >= 0)) and al_bool((k < 60)))
                                        )
                                    )
                                ))
                    )(al_wrap((pc - 1)))
            )(al_at(nmst0, 8))
            if (al_num_eq(hst, 4) and al_num_eq(depth, al_wrap((bdepth + 3))))
            else nmst0
        )
        nhst = (
            hst
            if (al_num_eq(hst, 4) or al_num_eq(hst, 7) or al_num_eq(hst, 8) or al_num_eq(hst, 11))
            else 0
        )
        return xal_scan_loop(s, ni, n, depth, None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, nmst)

# Advance over quote prefixes and record the implicit proper-list reference for splicing.
# local
def xal_scan_quote(s: str, i: int, n: int, depth: int, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], refs: XalUniqstrset, mst: list[Any], bdepth: int, c: int, in_mod: bool) -> list[Any]:
    is_spl = (
        al_bool(al_num_eq(c, 44)) and
        (al_bool((al_wrap((i + 1)) < n)) and al_bool(al_num_eq(al_at(s, al_wrap((i + 1))), 64)))
    )
    ni = (al_wrap((i + 2)) if al_truthy(is_spl) else al_wrap((i + 1)))
    nrefs: XalUniqstrset = (map_put(refs, "xa-std-proper-list-p", True) if al_truthy(is_spl) else refs)
    mst_s = (
        (
            map_put(mst, 13, map_put(al_at(mst, 13), "xa-std-proper-list-p", True))
            if al_truthy(in_mod)
            else map_put(mst, 12, map_put(al_at(mst, 12), "xa-std-proper-list-p", True))
        )
        if al_truthy(is_spl)
        else mst
    )
    if al_num_eq(depth, bdepth):
        return xal_scan_loop(s, ni, n, depth, (al_bool(al_num_eq(c, 39)) or al_bool(al_num_eq(c, 96))), 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_s)
    elif al_truthy(xal_scan_in_hdr_p(hst)):
        d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst_s, 7), (al_at(mst_s, 10) if (al_num_eq(hst, 14) or al_num_eq(hst, 17)) else 0), mst_s, defuns, ldefuns, top_ord)
        return xal_scan_loop(s, ni, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
    else:
        nmst0 = (
            xal_push_decl_tok(mst_s, al_sub(s, i, ni))
            if (al_num_eq(hst, 8) or al_num_eq(hst, 7))
            else mst_s
        )
        nmst = (
            map_put(nmst0, 8, al_wrap((al_at(nmst0, 8) + 1)))
            if (al_num_eq(hst, 4) and al_num_eq(depth, al_wrap((bdepth + 3))))
            else nmst0
        )
        nhst = (
            hst
            if (al_num_eq(hst, 4) or al_num_eq(hst, 7) or al_num_eq(hst, 8) or al_num_eq(hst, 11))
            else 0
        )
        return xal_scan_loop(s, ni, n, depth, None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, nmst)

# Advance past a vector opener without treating it as an executable form head.
# local
def xal_scan_vector(s: str, i: int, n: int, depth: int, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], refs: XalUniqstrset, mst: list[Any], bdepth: int) -> list[Any]:
    if al_num_eq(depth, bdepth):
        return xal_scan_loop(s, al_wrap((i + 2)), n, al_wrap((depth + 1)), None, 0, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
    elif al_truthy(xal_scan_in_hdr_p(hst)):
        d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), (al_at(mst, 10) if al_num_eq(hst, 17) else 0), mst, defuns, ldefuns, top_ord)
        return xal_scan_loop(s, al_wrap((i + 2)), n, al_wrap((depth + 1)), None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    else:
        nmst0 = (xal_push_decl_tok(mst, "#(") if (al_num_eq(hst, 7) or al_num_eq(hst, 8)) else mst)
        nmst = (
            map_put(nmst0, 8, al_wrap((al_at(nmst0, 8) + 1)))
            if (al_num_eq(hst, 4) and al_num_eq(depth, al_wrap((bdepth + 3))))
            else nmst0
        )
        nhst = (
            hst
            if (al_num_eq(hst, 4) or al_num_eq(hst, 7) or al_num_eq(hst, 8) or al_num_eq(hst, 11))
            else 0
        )
        return xal_scan_loop(s, al_wrap((i + 2)), n, al_wrap((depth + 1)), None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, nmst)

# Enter a list and advance the form-head, parameter or capability scan state.
# local
def xal_scan_open(s: str, i: int, n: int, depth: int, tq: bool, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], refs: XalUniqstrset, mst: list[Any], bdepth: int) -> list[Any]:
    if al_num_eq(depth, bdepth):
        if al_truthy(tq):
            return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 0, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
        else:
            return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 1, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
    elif (al_num_eq(depth, al_wrap((bdepth + 1))) and al_num_eq(hst, 2)):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 15, hkind, "", 0, defuns, ldefuns, top_ord, refs, map_put(map_put(map_put(mst, 7, 0), 8, 0), 10, 0))
    elif (al_num_eq(depth, al_wrap((bdepth + 2))) and al_num_eq(hst, 16)):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 18, hkind, hname, 0, defuns, ldefuns, top_ord, refs, mst)
    elif (al_num_eq(depth, al_wrap((bdepth + 1))) and al_num_eq(hst, 3)):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 4, hkind, hname, 0, defuns, ldefuns, top_ord, refs, map_put(map_put(map_put(mst, 7, 0), 8, 0), 10, 0))
    elif (al_num_eq(depth, al_wrap((bdepth + 2))) and al_num_eq(hst, 4)):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 4, hkind, hname, al_wrap((pc + 1)), defuns, ldefuns, top_ord, refs, map_put(mst, 8, 0))
    elif (al_num_eq(depth, al_wrap((bdepth + 1))) and (al_num_eq(hst, 9) or al_num_eq(hst, 12))):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 13, hkind, hname, pc, defuns, ldefuns, top_ord, refs, map_put(mst, 10, 0))
    elif (al_num_eq(depth, al_wrap((bdepth + 1))) and al_num_eq(hst, 10)):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 11, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst)
    elif (al_num_eq(hst, 13) or al_num_eq(hst, 14) or al_num_eq(hst, 17)):
        d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), (al_at(mst, 10) if al_num_eq(hst, 17) else 0), mst, defuns, ldefuns, top_ord)
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    else:
        nmst0 = (xal_push_decl_tok(mst, "(") if (al_num_eq(hst, 7) or al_num_eq(hst, 8)) else mst)
        nmst = (
            map_put(nmst0, 8, al_wrap((al_at(nmst0, 8) + 1)))
            if (al_num_eq(hst, 4) and al_num_eq(depth, al_wrap((bdepth + 3))))
            else nmst0
        )
        nhst = (
            hst
            if (al_num_eq(hst, 4) or al_num_eq(hst, 7) or al_num_eq(hst, 8) or al_num_eq(hst, 11))
            else 0
        )
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, nmst)

# Close a list, recording the completed header or flushing a completed module.
# local
def xal_scan_close(s: str, i: int, n: int, depth: int, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], refs: XalUniqstrset, mst: list[Any], bdepth: int, in_mod: bool, cur_mod: str) -> list[Any]:
    if al_num_eq(depth, 0):
        return xal_scan_loop(s, al_wrap((i + 1)), n, 0, None, 0, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
    elif (al_num_eq(depth, 1) and al_truthy(in_mod)):
        d2, ld2, to2, u2, c2 = xal_finalize_mod_defs_loop(cur_mod, al_at(mst, 1), reverse(al_at(mst, 2)), defuns, ldefuns, top_ord, al_at(mst, 9), al_at(mst, 11))
        tr2 = xal_flush_mod_refs(mst)
        __th_1 = xal_t18c_mod_bor(cur_mod, al_at(mst, 1), al_at(mst, 2), al_at(mst, 15))
        __th_2 = map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(mst, 0, ""), 1, {}), 2, None), 7, 0), 8, 0), 9, u2), 10, 0), 11, c2), 12, tr2), 13, {}), 15, __th_1)
        return xal_scan_loop(s, al_wrap((i + 1)), n, 0, None, 0, 0, "", 0, d2, ld2, to2, refs, __th_2)
    elif (al_num_eq(depth, al_wrap((bdepth + 2))) and al_num_eq(hst, 16)):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 3, hkind, hname, 0, defuns, ldefuns, top_ord, refs, map_put(map_put(map_put(mst, 7, 0), 8, 0), 10, 0))
    elif (al_num_eq(depth, al_wrap((bdepth + 3))) and al_num_eq(hst, 18)):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 16, hkind, hname, 0, defuns, ldefuns, top_ord, refs, mst)
    elif (al_num_eq(depth, al_wrap((bdepth + 2))) and al_num_eq(hst, 4)):
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 9, hkind, hname, pc, defuns, ldefuns, top_ord, refs, map_put(mst, 10, 0))
    elif (al_num_eq(depth, al_wrap((bdepth + 1))) and
        (al_num_eq(hst, 9) or al_num_eq(hst, 10) or al_num_eq(hst, 12) or al_num_eq(hst, 17))):
        d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), 0, mst, defuns, ldefuns, top_ord)
        return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    elif (al_num_eq(depth, al_wrap((bdepth + 2))) and (al_num_eq(hst, 13) or al_num_eq(hst, 14))):
        cm = (al_at(mst, 10) if al_num_eq(hst, 14) else 0)
        if (cm > 0):
            return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 17, hkind, hname, pc, defuns, ldefuns, top_ord, refs, map_put(mst, 10, cm))
        else:
            d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), 0, mst, defuns, ldefuns, top_ord)
            return xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    else:
        nd = al_wrap((depth - 1))
        in_decl = (al_bool(al_num_eq(hst, 6)) or (al_bool(al_num_eq(hst, 7)) or al_bool(al_num_eq(hst, 8))))
        nmst = (xal_push_decl_tok(mst, ")") if al_truthy(in_decl) else mst)
        nhst = (4 if (al_num_eq(hst, 4) and (nd >= al_wrap((bdepth + 2)))) else ((11 if (nd >= al_wrap((bdepth + 2))) else 12) if al_num_eq(hst, 11) else (7 if (al_num_eq(hst, 7) and (nd >= al_wrap((bdepth + 1)))) else (8 if (al_num_eq(hst, 8) and (nd >= al_wrap((bdepth + 1)))) else 0))))
        return xal_scan_loop(s, al_wrap((i + 1)), n, nd, None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, nmst)

# Consume an atom in a return, capability or generic header, or resume scanning the body.
# local
def xal_scan_atom_tail(s: str, e: int, n: int, depth: int, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], nrefs: XalUniqstrset, mst_tr: list[Any], is_sym: bool, tok: str) -> list[Any]:
    if al_num_eq(hst, 9):
        if (al_truthy(is_sym) and al_equal(tok, "->")):
            return xal_scan_loop(s, e, n, depth, None, 10, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr)
        else:
            cm = (xal_cap_tok_mask(tok) if al_truthy(is_sym) else 0)
            if (cm > 0):
                return xal_scan_loop(s, e, n, depth, None, 17, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(mst_tr, 10, cm))
            else:
                d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst_tr, 7), 0, mst_tr, defuns, ldefuns, top_ord)
                return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
    elif al_num_eq(hst, 10):
        return xal_scan_loop(s, e, n, depth, None, 12, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr)
    elif al_num_eq(hst, 11):
        return xal_scan_loop(s, e, n, depth, None, 11, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr)
    elif al_num_eq(hst, 12):
        cm = (xal_cap_tok_mask(tok) if al_truthy(is_sym) else 0)
        if (cm > 0):
            return xal_scan_loop(s, e, n, depth, None, 17, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(mst_tr, 10, cm))
        else:
            d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst_tr, 7), 0, mst_tr, defuns, ldefuns, top_ord)
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
    elif al_num_eq(hst, 13):
        cm = (
            xal_cap_tok_mask(tok)
            if (al_truthy(is_sym) and (al_len(tok) >= 2) and al_num_eq(al_at(tok, 0), 33))
            else -1
        )
        if (cm >= 0):
            return xal_scan_loop(s, e, n, depth, None, 14, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(mst_tr, 10, cm))
        else:
            d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst_tr, 7), 0, mst_tr, defuns, ldefuns, top_ord)
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
    elif al_num_eq(hst, 14):
        cm = ((al_at(mst_tr, 10) | xal_cap_tok_mask(tok)) if al_truthy(is_sym) else al_at(mst_tr, 10))
        return xal_scan_loop(s, e, n, depth, None, 14, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(mst_tr, 10, cm))
    elif al_num_eq(hst, 15):
        if (not al_truthy(is_sym)):
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        else:
            return xal_scan_loop(s, e, n, depth, None, 16, hkind, tok, 0, defuns, ldefuns, top_ord, nrefs, map_put(map_put(map_put(mst_tr, 7, 0), 8, 0), 10, 0))
    elif al_num_eq(hst, 16):
        if al_truthy(is_sym):
            return xal_scan_loop(s, e, n, depth, None, 16, hkind, hname, 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        else:
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    elif al_num_eq(hst, 18):
        if al_truthy(is_sym):
            return xal_scan_loop(s, e, n, depth, None, 18, hkind, hname, 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        else:
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    elif al_num_eq(hst, 17):
        d2, ld2, to2, nmst = xal_rec_form_def(hkind, hname, pc, al_at(mst_tr, 7), al_at(mst_tr, 10), mst_tr, defuns, ldefuns, top_ord)
        return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
    else:
        return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)

# Process form heads, parameters and module declarations after collecting atom references.
# local
def xal_scan_atom_head(s: str, e: int, n: int, depth: int, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], nrefs: XalUniqstrset, mst_tr: list[Any], is_sym: bool, tok: str, bdepth: int, in_mod: bool, is_int: bool, c: int) -> list[Any]:
    if al_num_eq(depth, bdepth):
        return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    elif al_num_eq(hst, 1):
        if (al_equal(tok, "defun") or al_equal(tok, "def")):
            return xal_scan_loop(s, e, n, depth, None, 2, 1, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        elif (al_equal(tok, "defun-local") or al_equal(tok, "def-")):
            return xal_scan_loop(s, e, n, depth, None, 2, 2, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        elif ((not al_truthy(in_mod)) and al_equal(tok, "module")):
            return xal_scan_loop(s, e, n, depth, None, 5, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        elif al_equal(tok, "import"):
            return xal_scan_loop(s, e, n, depth, None, 6, 0, "", 0, defuns, ldefuns, top_ord, nrefs, xal_decl_start(mst_tr, "import"))
        elif (al_truthy(in_mod) and al_equal(tok, "export")):
            return xal_scan_loop(s, e, n, depth, None, 7, 0, "", 0, defuns, ldefuns, top_ord, nrefs, xal_decl_start(mst_tr, "export"))
        elif (al_equal(tok, "struct") or
            al_equal(tok, "defstruct") or
            al_equal(tok, "newtype") or
            al_equal(tok, "data") or
            al_equal(tok, "type") or
            al_equal(tok, "trait") or
            al_equal(tok, "impl") or
            al_equal(tok, "defmacro") or
            al_equal(tok, "extern-c") or
            al_equal(tok, "export-c")):
            return xal_scan_loop(s, e, n, depth, None, 8, 0, "", 0, defuns, ldefuns, top_ord, nrefs, xal_decl_start(mst_tr, tok))
        else:
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    elif al_num_eq(hst, 2):
        if al_truthy(is_int):
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        else:
            return xal_scan_loop(s, e, n, depth, None, 3, hkind, tok, 0, defuns, ldefuns, top_ord, nrefs, map_put(map_put(map_put(map_put(mst_tr, 7, 0), 8, 0), 10, 0), 14, 0))
    elif al_num_eq(hst, 3):
        if ((not al_num_eq(c, 124)) and al_equal(tok, "nil")):
            return xal_scan_loop(s, e, n, depth, None, 9, hkind, hname, 0, defuns, ldefuns, top_ord, nrefs, map_put(map_put(map_put(mst_tr, 7, 0), 8, 0), 10, 0))
        else:
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    elif al_num_eq(hst, 4):
        if al_num_eq(depth, al_wrap((bdepth + 2))):
            npc = (al_wrap((pc + 1)) if (al_truthy(is_sym) and (not al_equal(tok, "&rest"))) else pc)
            return xal_scan_loop(s, e, n, depth, None, 4, hkind, hname, npc, defuns, ldefuns, top_ord, nrefs, mst_tr)
        else:
            nmst = ((
                lambda ptok:
                    (
                        lambda k:
                            (
                                lambda is_bang:
                                    (
                                        lambda um0:
                                            (
                                                lambda um1:
                                                    map_put(map_put(mst_tr, 7, um1), 8, al_wrap((ptok + 1)))
                                            )((
                                                    (um0 | al_wrap((1 << (k & 63))))
                                                    if (al_truthy(is_bang) and al_num_eq((um0 & al_wrap((1 << (k & 63)))), 0))
                                                    else um0
                                                ))
                                    )(al_at(mst_tr, 7))
                            )((
                                    (
                                        (
                                            al_bool((al_len(tok) >= 2)) and
                                            (al_bool(al_num_eq(al_at(tok, 0), 33)) and (al_bool((k >= 0)) and al_bool((k < 60))))
                                        )
                                        if al_truthy(is_sym)
                                        else None
                                    )
                                    if al_num_eq(ptok, 1)
                                    else None
                                ))
                    )(al_wrap((pc - 1)))
            )(al_at(mst_tr, 8)) if al_num_eq(depth, al_wrap((bdepth + 3))) else ((
                lambda k:
                    (
                        lambda um0:
                            (
                                lambda um1:
                                    map_put(mst_tr, 7, um1)
                            )((
                                    (um0 | al_wrap((1 << (k & 63))))
                                    if ((k >= 0) and (k < 60) and al_num_eq((um0 & al_wrap((1 << (k & 63)))), 0))
                                    else um0
                                ))
                    )(al_at(mst_tr, 7))
            )(al_wrap((pc - 1))) if (al_num_eq(depth, al_wrap((bdepth + 4))) and
                al_truthy(is_sym) and
                (al_equal(tok, "!unique") or
                    al_equal(tok, "!vec") or
                    al_equal(tok, "!map") or
                    al_equal(tok, "!record") or
                    al_equal(tok, "!i64-vec") or
                    al_equal(tok, "!f64-vec") or
                    al_equal(tok, "!f32-vec") or
                    al_equal(tok, "!i32-vec") or
                    al_equal(tok, "!u8-vec")) and
                al_num_eq(al_at(mst_tr, 8), 2)) else mst_tr))
            return xal_scan_loop(s, e, n, depth, None, 4, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(nmst, 14, xal_t18c_scan_bor_bit(mst_tr, al_wrap((depth - bdepth)), pc, is_sym, tok)))
    elif al_num_eq(hst, 5):
        if (al_truthy(is_sym) and (not al_equal(tok, "nil")) and (not al_equal(tok, "t"))):
            nmst = map_put(map_put(map_put(map_put(map_put(mst_tr, 0, tok), 1, {}), 2, None), 5, map_put(al_at(mst_tr, 5), tok, True)), 13, {})
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, nmst)
        else:
            return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    elif al_num_eq(hst, 6):
        nmst0 = xal_push_decl_tok(mst_tr, tok)
        nmst = (
            map_put(nmst0, 4, map_put(al_at(nmst0, 4), tok, True))
            if (al_truthy(is_sym) and (not al_equal(tok, "nil")) and (not al_equal(tok, "t")))
            else nmst0
        )
        return xal_scan_loop(s, e, n, depth, None, 8, 0, "", 0, defuns, ldefuns, top_ord, nrefs, nmst)
    elif al_num_eq(hst, 7):
        nmst0 = xal_push_decl_tok(mst_tr, tok)
        nmst = (
            map_put(nmst0, 1, map_put(al_at(nmst0, 1), tok, True))
            if (al_truthy(is_sym) and
                al_num_eq(depth, al_wrap((bdepth + 1))) and
                (not al_equal(tok, "nil")) and
                (not al_equal(tok, "t")))
            else nmst0
        )
        return xal_scan_loop(s, e, n, depth, None, 7, 0, "", 0, defuns, ldefuns, top_ord, nrefs, nmst)
    elif al_num_eq(hst, 8):
        return xal_scan_loop(s, e, n, depth, None, 8, 0, "", 0, defuns, ldefuns, top_ord, nrefs, xal_push_decl_tok(mst_tr, tok))
    else:
        return xal_scan_atom_tail(s, e, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr, is_sym, tok)

# Classify an atom and collect its global and module-scoped references before dispatching its header state.
# local
def xal_scan_atom(s: str, i: int, n: int, depth: int, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], refs: XalUniqstrset, mst: list[Any], bdepth: int, in_mod: bool, c: int) -> list[Any]:
    e, has_up = (
    (xal_skip_bar_sym(s, al_wrap((i + 1)), n), None)
    if al_num_eq(c, 124)
    else xal_scan_lisp_atom(s, al_wrap((i + 1)), n, (al_bool((c >= 65)) and al_bool((c <= 90))))
)
    is_dot = (al_bool(al_num_eq(al_wrap((e - i)), 1)) and al_bool(al_num_eq(c, 46)))
    is_int = (
        (xal_is_int_slice(s, i, e) if (al_num_eq(c, 45) or ((c >= 48) and (c <= 57))) else None)
        if (not al_truthy(is_dot))
        else None
    )
    is_sym = (al_bool((not al_truthy(is_dot))) and al_bool((not al_truthy(is_int))))
    raw_tok = (
        (xal_bar_name(al_sub(s, i, e)) if al_num_eq(c, 124) else al_sub(s, i, e))
        if (al_truthy(is_sym) or (not al_num_eq(hst, 0)))
        else ""
    )
    tok = (string_downcase(raw_tok) if al_truthy(has_up) else raw_tok)
    is_uspl = (al_equal(tok, "unquote-splicing") if al_truthy(is_sym) else None)
    nrefs0: XalUniqstrset = (map_put(refs, tok, True) if al_truthy(is_sym) else refs)
    nrefs: XalUniqstrset = (map_put(nrefs0, "xa-std-proper-list-p", True) if al_truthy(is_uspl) else nrefs0)
    mst_tr0 = (
        (
            map_put(mst, 13, map_put(al_at(mst, 13), tok, True))
            if al_truthy(in_mod)
            else map_put(mst, 12, map_put(al_at(mst, 12), tok, True))
        )
        if al_truthy(is_sym)
        else mst
    )
    mst_tr = (
        (
            map_put(mst_tr0, 13, map_put(al_at(mst_tr0, 13), "xa-std-proper-list-p", True))
            if al_truthy(in_mod)
            else map_put(mst_tr0, 12, map_put(al_at(mst_tr0, 12), "xa-std-proper-list-p", True))
        )
        if al_truthy(is_uspl)
        else mst_tr0
    )
    if al_num_eq(hst, 0):
        return xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    else:
        return xal_scan_atom_head(s, e, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr, is_sym, tok, bdepth, in_mod, is_int, c)

# Single-pass tail-recursive Lisp scanner collecting defun arities, module exports, imports, refs, decl hashes, and !unique/cap masks.
def xal_scan_loop(s: str, i: int, n: int, depth: int, tq: bool, hst: int, hkind: int, hname: str, pc: int, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: list[XalStrintpair], refs: XalUniqstrset, mst: list[Any]) -> list[Any]:
    cur_mod = al_at(mst, 0)
    in_mod = al_bool((not al_num_eq(al_len(cur_mod), 0)))
    bdepth = (1 if al_truthy(in_mod) else 0)
    if (i >= n):
        if al_truthy(in_mod):
            d2, ld2, to2, u2, c2 = xal_finalize_mod_defs_loop(cur_mod, al_at(mst, 1), reverse(al_at(mst, 2)), defuns, ldefuns, top_ord, al_at(mst, 9), al_at(mst, 11))
            mstb = map_put(mst, 15, xal_t18c_mod_bor(cur_mod, al_at(mst, 1), al_at(mst, 2), al_at(mst, 15)))
            dh16 = xal_finish_scan_decls(u2, c2, mstb)
            tr2 = xal_flush_mod_refs(mst)
            return [
                d2,
                ld2,
                reverse(to2),
                refs,
                al_at(mst, 4),
                al_at(mst, 5),
                al_at(mst, 3),
                dh16,
                u2,
                c2,
                tr2,
                al_at(mstb, 15)
            ]
        else:
            u2 = al_at(mst, 9)
            c2 = al_at(mst, 11)
            dh16 = xal_finish_scan_decls(u2, c2, mst)
            return [
                defuns,
                ldefuns,
                reverse(top_ord),
                refs,
                al_at(mst, 4),
                al_at(mst, 5),
                al_at(mst, 3),
                dh16,
                u2,
                c2,
                al_at(mst, 12),
                al_at(mst, 15)
            ]
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 10) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xal_scan_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst)
        elif al_num_eq(c, 59):
            nl = bytes_find_byte(s, al_wrap((i + 1)), 10)
            ni = (n if (nl < 0) else al_wrap((nl + 1)))
            return xal_scan_loop(s, ni, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst)
        elif al_num_eq(c, 34):
            return xal_scan_string(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96) or al_num_eq(c, 44)):
            return xal_scan_quote(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth, c, in_mod)
        elif (al_num_eq(c, 35) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 40)):
            return xal_scan_vector(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth)
        elif al_num_eq(c, 40):
            return xal_scan_open(s, i, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth)
        elif al_num_eq(c, 41):
            return xal_scan_close(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth, in_mod, cur_mod)
        else:
            return xal_scan_atom(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth, in_mod, c)

# Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
def xal_skip_shebang(s: str, n: int) -> int:
    if ((n >= 2) and al_num_eq(al_at(s, 0), 35) and al_num_eq(al_at(s, 1), 33)):
        nl = bytes_find_byte(s, 2, 10)
        if (nl < 0):
            return n
        else:
            return al_wrap((nl + 1))
    else:
        return 0

# Run the single-pass signature scanner over a source string to produce module/signature metadata.
def xal_scan_sigs(src: str) -> list[Any]:
    n = al_len(src)
    return xal_scan_loop(src, xal_skip_shebang(src, n), n, 0, None, 0, 0, "", 0, {}, {}, None, {}, ["", {}, None, {}, {}, {}, None, 0, 0, {}, 0, {}, {}, {}, 0, {}])

# Pack ordered (name . arity) public definitions into binary [u32 slen, name, u32 arity] records.
def xal_pack_top_ord_loop(xs: list[XalStrintpair], acc: XalStrlist) -> str:
    if (xs is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        p = head(xs)
        nm = head(p)
        ar = tail(p)
        return xal_pack_top_ord_loop(tail(xs), cons(bytes_u32(ar), cons(nm, cons(bytes_u32(al_len(nm)), acc))))

# Pack candidate external symbol references (excluding locally defined functions) for dependency resolution.
def xal_pack_ext_cands_loop(keys: XalStrlist, defuns: XalIntmap, ldefuns: XalIntmap, mod_raw: XalStrset, top_refs: XalStrset, acc: XalStrlist) -> str:
    if (keys is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        k = head(keys)
        if ((k in defuns) or (k in ldefuns) or ((k in mod_raw) and (not (k in top_refs)))):
            return xal_pack_ext_cands_loop(tail(keys), defuns, ldefuns, mod_raw, top_refs, acc)
        else:
            return xal_pack_ext_cands_loop(tail(keys), defuns, ldefuns, mod_raw, top_refs, cons(k, cons(bytes_u32(al_len(k)), acc)))

# Pack referenced symbols pruned by local defuns/module-locals so XIF meta lookup still sees sibling type names.
def xal_pack_pruned_refs_loop(keys: XalStrlist, defuns: XalIntmap, ldefuns: XalIntmap, mod_raw: XalStrset, top_refs: XalStrset, acc: XalStrlist) -> str:
    if (keys is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        k = head(keys)
        if ((k in defuns) or (k in ldefuns) or ((k in mod_raw) and (not (k in top_refs)))):
            return xal_pack_pruned_refs_loop(tail(keys), defuns, ldefuns, mod_raw, top_refs, cons(k, cons(bytes_u32(al_len(k)), acc)))
        else:
            return xal_pack_pruned_refs_loop(tail(keys), defuns, ldefuns, mod_raw, top_refs, acc)

# Pack external module import names (excluding inline-defined modules) into binary records.
def xal_pack_imports_loop(keys: XalStrlist, self_mods: XalStrset, acc: XalStrlist) -> str:
    if (keys is None):
        if (acc is None):
            return ""
        else:
            return bytes_concat(reverse(acc))
    else:
        k = head(keys)
        if (k in self_mods):
            return xal_pack_imports_loop(tail(keys), self_mods, acc)
        else:
            return xal_pack_imports_loop(tail(keys), self_mods, cons(k, cons(bytes_u32(al_len(k)), acc)))

# Compact cached signature summary vec (12 slots: top-ord, ext-cands, imports, decls-h16, uniq-bin, cap-bin, pruned-refs, bor-bin):
# 0:size 1:mtime 2:sig-entry-hash 3:has-std-parse 4:top-ord-bin 5:ext-cands-bin 6:imports-bin 7:decls-h16 8:uniq-bin 9:cap-bin 10:pruned-refs-bin
# 11:bor-bin (Wave-T18 exported `&` borrow masks)
# Scanner-semantics version mixed into XSG8 entry hashes and XPL2 plan keys; bump whenever xal-scan-sigs changes.
def xal_sig_scanner_ver() -> str:
    return "xsg8-scan-v10"

# Mix the active signature scanner version with a source file's SHA-256 so scanner upgrades invalidate stale _sigs_v8.bin entries.
def xal_sig_entry_hash(src_hash16: str) -> str:
    return xal_hash16_multi([xal_sig_scanner_ver(), src_hash16])

# Scan a source file inside a temporary arena and pack its 12-slot XSG8 cached signature summary vector.
def xal_scan_summary(src: str, sz: Any, mt: Any, hash16: str) -> list[Any]:
    # with-arena
    sig = xal_scan_sigs(src)
    defuns = al_at(sig, 0)
    ldefuns = al_at(sig, 1)
    top_ord = al_at(sig, 2)
    refs = al_at(sig, 3)
    imports = al_at(sig, 4)
    self_mods = al_at(sig, 5)
    mod_raw = al_at(sig, 6)
    dbin = al_at(sig, 7)
    ubin = xal_pack_u64_map(al_at(sig, 8))
    cbin_caps = xal_pack_u64_map(al_at(sig, 9))
    has_std = (al_bool(("xa-std-parse-lisp" in defuns)) or al_bool(("xa-std-parse-lisp" in ldefuns)))
    tbin = xal_pack_top_ord_loop(top_ord, None)
    ref_keys = xal_sort_str_list(map_keys(refs))
    cbin = xal_pack_ext_cands_loop(ref_keys, defuns, ldefuns, mod_raw, al_at(sig, 10), None)
    pbin = xal_pack_pruned_refs_loop(ref_keys, defuns, ldefuns, mod_raw, al_at(sig, 10), None)
    ibin = xal_pack_imports_loop(xal_sort_str_list(map_keys(imports)), self_mods, None)
    return [
        sz,
        mt,
        xal_sig_entry_hash(hash16),
        has_std,
        tbin,
        cbin,
        ibin,
        dbin,
        ubin,
        cbin_caps,
        pbin,
        xal_pack_u64_map(al_at(sig, 11))
    ]

# Binary Sig Cache (_sigs_v8.bin, magic "XSG8": zero-decode-loop O(1) entry slicing!)
# Serialize sorted signature cache map entries into the XSG8 binary blob.
def xal_enc_sig_entries(keys: XalStrlist, cmap: XalVecmap, acc: XalStrlist) -> str:
    if (keys is None):
        return bytes_concat(reverse(acc))
    else:
        p = head(keys)
        ent = cmap.get(p)
        sz = al_at(ent, 0)
        mt = al_at(ent, 1)
        h16 = al_at(ent, 2)
        hstd = (1 if al_truthy(al_at(ent, 3)) else 0)
        tbin = al_at(ent, 4)
        cbin = al_at(ent, 5)
        ibin = al_at(ent, 6)
        dbin = al_at(ent, 7)
        ubin = al_at(ent, 8)
        cpbin = al_at(ent, 9)
        pbin = al_at(ent, 10)
        bbin = xal_t18c_sum_bor(ent)
        a1 = cons(p, cons(bytes_u32(al_len(p)), acc))
        __th_1 = cons(bytes_u32(hstd), cons(h16, cons(bytes_u64(mt), cons(bytes_u64(sz), a1))))
        __th_2 = cons(bytes_u32(al_len(tbin)), __th_1)
        __th_3 = cons(tbin, __th_2)
        __th_4 = cons(bytes_u32(al_len(cbin)), __th_3)
        __th_5 = cons(cbin, __th_4)
        __th_6 = cons(bytes_u32(al_len(ibin)), __th_5)
        __th_7 = cons(ibin, __th_6)
        __th_8 = cons(bytes_u32(al_len(dbin)), __th_7)
        __th_9 = cons(dbin, __th_8)
        __th_10 = cons(bytes_u32(al_len(ubin)), __th_9)
        __th_11 = cons(ubin, __th_10)
        __th_12 = cons(bytes_u32(al_len(cpbin)), __th_11)
        __th_13 = cons(cpbin, __th_12)
        __th_14 = cons(bytes_u32(al_len(pbin)), __th_13)
        __th_15 = cons(pbin, __th_14)
        __th_16 = cons(bytes_u32(al_len(bbin)), __th_15)
        __th_17 = cons(bbin, __th_16)
        return xal_enc_sig_entries(tail(keys), cmap, __th_17)

# Atomically write and HMAC-sign the _sigs_v8.bin (XSG8) signature cache file.
# !caps: (!io !fs)
def xal_save_sig_cache(key: str, cache_path: str, cmap: XalVecmap) -> bool:
    keys = xal_sort_str_list(map_keys(cmap))
    hdr = [bytes_u32(xal_list_len(keys)), "XSG8"]
    blob = xal_enc_sig_entries(keys, cmap, hdr)
    return xal_atomic_write_auth(key, blob, cache_path, 420, "sigs")

# Decode XSG8 binary signature cache entries into a path->summary-vector map with strict bounds checking.
def xal_dec_sig_entries(buf: str, pos: int, n: int, rem: int, cmap: XalUniqvecmap) -> XalUniqvecmap:
    if (rem <= 0):
        if al_num_eq(pos, n):
            return cmap
        else:
            raise RuntimeError("Trailing bytes in XSG8 sig cache")
    elif (pos >= n):
        raise RuntimeError("Truncated XSG8 sig cache")
    else:
        p, p1 = xal_read_str_at(buf, pos)
        sz = xal_read_u64_at(buf, p1)
        mt = xal_read_u64_at(buf, al_wrap((p1 + 8)))
        h16 = xal_read_slice_at(buf, al_wrap((p1 + 16)), 64, "XSG8 hash16")
        hstd = al_bool((not al_num_eq(xal_read_u32_at(buf, al_wrap((p1 + 80))), 0)))
        tl = xal_read_u32_at(buf, al_wrap((p1 + 84)))
        t0 = al_wrap((p1 + 88))
        tbin = xal_read_slice_at(buf, t0, tl, "XSG8 top-ord")
        t1 = al_wrap((t0 + tl))
        cl = xal_read_u32_at(buf, t1)
        c0 = al_wrap((t1 + 4))
        cbin = xal_read_slice_at(buf, c0, cl, "XSG8 ext-cands")
        c1 = al_wrap((c0 + cl))
        il = xal_read_u32_at(buf, c1)
        i0 = al_wrap((c1 + 4))
        ibin = xal_read_slice_at(buf, i0, il, "XSG8 imports")
        i1 = al_wrap((i0 + il))
        dl = xal_read_u32_at(buf, i1)
        d0 = al_wrap((i1 + 4))
        dbin = xal_read_slice_at(buf, d0, dl, "XSG8 decls")
        d1 = al_wrap((d0 + dl))
        ul = xal_read_u32_at(buf, d1)
        u0 = al_wrap((d1 + 4))
        ubin = xal_read_slice_at(buf, u0, ul, "XSG8 uniqs")
        u1 = al_wrap((u0 + ul))
        cpl = xal_read_u32_at(buf, u1)
        cp0 = al_wrap((u1 + 4))
        cpbin = xal_read_slice_at(buf, cp0, cpl, "XSG8 caps")
        cp1 = al_wrap((cp0 + cpl))
        pl = xal_read_u32_at(buf, cp1)
        p0 = al_wrap((cp1 + 4))
        pbin = xal_read_slice_at(buf, p0, pl, "XSG8 pruned-refs")
        p2 = al_wrap((p0 + pl))
        bl = xal_read_u32_at(buf, p2)
        b0 = al_wrap((p2 + 4))
        bbin = xal_read_slice_at(buf, b0, bl, "XSG8 borrows")
        b1 = al_wrap((b0 + bl))
        return xal_dec_sig_entries(buf, b1, n, al_wrap((rem - 1)), map_put(cmap, p, [sz, mt, h16, hstd, tbin, cbin, ibin, dbin, ubin, cpbin, pbin, bbin]))

# Authenticate via HMAC-SHA256 and decode the XSG8 signature cache, returning an empty map on miss.
# !caps: (!fs-ro !try)
def xal_load_sig_cache(key: str, cache_path: str) -> XalVecmap:
    buf = xal_read_authentic(key, cache_path)
    if (buf is None):
        return {}
    elif (al_len(buf) < 8):
        raise RuntimeError("Truncated XSG8 sig cache header")
    elif (not al_truthy(string_eq_at(buf, 0, "XSG8"))):
        raise RuntimeError("Invalid XSG8 sig cache header")
    else:
        cnt = xal_read_u32_at(buf, 4)
        if ((cnt < 0) or (cnt > 1000000)):
            raise RuntimeError("Invalid XSG8 sig cache entry count")
        else:
            r = xa_try((lambda : xal_dec_sig_entries(buf, 8, al_len(buf), cnt, {})))
            if al_eq(al_at(r, 0), sym("ok")):
                return al_at(r, 1)
            else:
                return {}

# Format externs alist
# Format extern signature alist entries (arity plus optional uniqueness and capability masks) as safely quoted S-expression strings.
def xal_fmt_extern_items(xs: list[XalStranypair], acc: XalStrlist) -> XalStrlist:
    if (xs is None):
        return reverse(acc)
    else:
        e = head(xs)
        nm = format_sexp(head(e))
        v = tail(e)
        item = (
            (
                lambda ar, rest:
                    (bytes_concat(
                        [
                            "(",
                            nm,
                            " ",
                            str(ar),
                            " ",
                            str(head(rest)),
                            " ",
                            str(head(tail(rest))),
                            " . ",
                            str(tail(tail(rest))),
                            ")"
                        ]
                    ) if (pairp(rest) and pairp(tail(rest))) else (bytes_concat(["(", nm, " ", str(ar), " ", str(head(rest)), " . ", str(tail(rest)), ")"]) if pairp(rest) else bytes_concat(["(", nm, " ", str(ar), " . ", str(rest), ")"])))
            )(head(v), tail(v))
            if pairp(v)
            else bytes_concat(["(", nm, " . ", str(v), ")"])
        )
        return xal_fmt_extern_items(tail(xs), cons(item, acc))

# Render the externs signature list written to temporary compiler externs files.
def xal_format_externs(externs: list[XalStranypair]) -> str:
    if (externs is None):
        return "()\n"
    else:
        return bytes_concat(["(", string_join(xal_fmt_extern_items(externs, None), " "), ")\n"])

# Parse non-comment manifest lines, resolving each entry relative to CWD or the manifest directory.
# !caps: (!fs-ro !try)
def xal_read_manifest_loop(text: str, pos: int, n: int, man_dir: str, acc: XalStrlist):
    if (pos >= n):
        return (reverse(acc), None)
    else:
        nl = bytes_find_byte(text, pos, 10)
        raw_end = (n if (nl < 0) else nl)
        nxt = (n if (nl < 0) else al_wrap((nl + 1)))
        l0 = xal_skip_ws_l(text, pos, raw_end)
        l1 = xal_trim_ws_r(text, l0, raw_end)
        if ((l0 >= l1) or al_num_eq(al_at(text, l0), 35)):
            return xal_read_manifest_loop(text, nxt, n, man_dir, acc)
        else:
            line = al_sub(text, l0, l1)
            if al_truthy(xal_reg_stat_p(xal_stat_quiet(line))):
                return xal_read_manifest_loop(text, nxt, n, man_dir, cons(line, acc))
            else:
                rel = xal_path_join(man_dir, line)
                if al_truthy(xal_reg_stat_p(xal_stat_quiet(rel))):
                    return xal_read_manifest_loop(text, nxt, n, man_dir, cons(rel, acc))
                else:
                    return (None, ("Manifest entry not found or not a regular file: " + line))

# Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
# `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
# their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
# The linker gives each file its own scope for `def-`/`defun-local` helpers (a private helper may shadow a public name of
# another file inside its own unit), so only two PUBLIC definitions of one name in different files are an error here
# (the whole-program CLI path rejects private collisions too, since it has one flat scope).
# Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil otherwise.
def xal_dup_def_name(f):
    if (pairp(f) and
        pairp(tail(f)) and
        symbolp(head(f)) and
        (al_equal(str(head(f)), "def") or
            al_equal(str(head(f)), "defun") or
            al_equal(str(head(f)), "def-") or
            al_equal(str(head(f)), "defun-local"))):
        hdr = nth(1, f)
        nm = (hdr if symbolp(hdr) else (head(hdr) if (pairp(hdr) and symbolp(head(hdr))) else None))
        if al_truthy(nm):
            return cons(str(nm), (al_equal(str(head(f)), "def") or al_equal(str(head(f)), "defun")))
        else:
            return None
    else:
        return None

# Parse and check a list of manifest source files for cross-file duplicate definitions.
# !caps: (!fs-ro !try)
def xal_dup_scan_files(paths: XalStrlist, seen: dict[str, tuple[str, Any]], strict: bool):
    if (paths is None):
        return None
    else:
        src = xal_read_input(head(paths))
        if (src is None):
            return ("Cannot read source during duplicate check: " + head(paths))
        else:
            pr = xal_dup_parse(src)
            r = (
                xal_dup_merge_one(xal_dup_extract_defs(tail(pr), None), head(paths), seen, strict)
                if al_truthy(head(pr))
                else seen
            )
            if stringp(r):
                return r
            else:
                return xal_dup_scan_files(tail(paths), r, strict)

# Parse Alien source via pure try-parse-lisp for duplicate-definition checking, returning (nil . nil) on parse error.
def xal_dup_parse(src: str) -> tuple[bool, list[Any]]:
    r = try_parse_lisp(src)
    if al_eq(al_at(r, 0), sym("ok")):
        return cons(True, al_at(r, 1))
    else:
        return cons(None, None)

# Extract `(name . is-pub)` top-level definition entries from parsed forms in source order.
def xal_dup_extract_defs(forms, acc):
    if (forms is None):
        return reverse(acc)
    else:
        d = xal_dup_def_name(head(forms))
        return xal_dup_extract_defs(tail(forms), (cons(d, acc) if al_truthy(d) else acc))

# Skip a double-quoted string returning the index after its closing quote, or -1 if unterminated.
def xal_dup_skip_str(s, i, n):
    if (i >= n):
        return -1
    else:
        c = al_at(s, i)
        if al_num_eq(c, 34):
            return al_wrap((i + 1))
        elif al_num_eq(c, 92):
            if (al_wrap((i + 1)) >= n):
                return -1
            else:
                return xal_dup_skip_str(s, al_wrap((i + 2)), n)
        else:
            return xal_dup_skip_str(s, al_wrap((i + 1)), n)

# Skip a '|...|' escaped symbol returning the index after its closing bar, or -1 if unterminated.
def xal_dup_skip_bar(s, i, n):
    if (i >= n):
        return -1
    else:
        c = al_at(s, i)
        if al_num_eq(c, 124):
            return al_wrap((i + 1))
        elif al_num_eq(c, 92):
            if (al_wrap((i + 1)) >= n):
                return -1
            else:
                return xal_dup_skip_bar(s, al_wrap((i + 2)), n)
        else:
            return xal_dup_skip_bar(s, al_wrap((i + 1)), n)

# Fast zero-AST depth-0 scanner extracting top-level `(def|defun|def-|defun-local name ...)` entries,
# returning `(t . defs)` or `(nil . nil)` when rare escapes, `#(`, dotted pairs, dangling quotes, or syntax require full `parse-lisp` fallback.
def xal_dup_fast_loop(s, i, n, depth, st, is_pub, qp, acc):
    if (i >= n):
        if (al_num_eq(depth, 0) and (not al_truthy(qp))):
            return cons(True, reverse(acc))
        else:
            return cons(None, None)
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 10) or al_num_eq(c, 9) or al_num_eq(c, 13)):
            return xal_dup_fast_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, depth, st, is_pub, qp, acc)
        elif (c < 32):
            return cons(None, None)
        elif al_num_eq(c, 59):
            nl = bytes_find_byte(s, al_wrap((i + 1)), 10)
            return xal_dup_fast_loop(s, (n if (nl < 0) else al_wrap((nl + 1))), n, depth, st, is_pub, qp, acc)
        elif al_num_eq(c, 34):
            ni = xal_dup_skip_str(s, al_wrap((i + 1)), n)
            if (ni < 0):
                return cons(None, None)
            else:
                return xal_dup_fast_loop(s, ni, n, depth, (0 if (al_num_eq(st, 1) or al_num_eq(st, 2)) else st), (None if (al_num_eq(st, 1) or al_num_eq(st, 2)) else is_pub), None, acc)
        elif al_num_eq(c, 124):
            if (al_num_eq(st, 1) or al_num_eq(st, 2)):
                return cons(None, None)
            else:
                ni = xal_dup_skip_bar(s, al_wrap((i + 1)), n)
                if (ni < 0):
                    return cons(None, None)
                else:
                    return xal_dup_fast_loop(s, ni, n, depth, st, is_pub, None, acc)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96)):
            if (al_num_eq(st, 1) or al_num_eq(st, 2) or al_num_eq(depth, 0)):
                return cons(None, None)
            else:
                return xal_dup_fast_loop(s, al_wrap((i + 1)), n, depth, st, is_pub, True, acc)
        elif al_num_eq(c, 44):
            if (al_num_eq(st, 1) or al_num_eq(st, 2) or al_num_eq(depth, 0)):
                return cons(None, None)
            else:
                ni = (
                    al_wrap((i + 2))
                    if ((al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 64))
                    else al_wrap((i + 1))
                )
                return xal_dup_fast_loop(s, ni, n, depth, st, is_pub, True, acc)
        elif (al_num_eq(c, 35) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 40)):
            return cons(None, None)
        elif al_num_eq(c, 40):
            if al_num_eq(depth, 0):
                return xal_dup_fast_loop(s, al_wrap((i + 1)), n, 1, 1, None, None, acc)
            elif al_num_eq(st, 2):
                return cons(None, None)
            else:
                return xal_dup_fast_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 0, None, None, acc)
        elif al_num_eq(c, 41):
            if ((depth <= 0) or al_truthy(qp)):
                return cons(None, None)
            else:
                return xal_dup_fast_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), 0, None, None, acc)
        else:
            e = bytes_scan_atom(s, al_wrap((i + 1)))
            if (al_num_eq(al_wrap((e - i)), 1) and al_num_eq(c, 46)):
                return cons(None, None)
            elif al_num_eq(st, 1):
                tok = string_downcase(al_sub(s, i, e))
                if (al_equal(tok, "def") or al_equal(tok, "defun")):
                    return xal_dup_fast_loop(s, e, n, depth, 2, True, None, acc)
                elif (al_equal(tok, "def-") or al_equal(tok, "defun-local")):
                    return xal_dup_fast_loop(s, e, n, depth, 2, None, None, acc)
                else:
                    return xal_dup_fast_loop(s, e, n, depth, 0, None, None, acc)
            elif al_num_eq(st, 2):
                nm = string_downcase(al_sub(s, i, e))
                if (al_num_eq(al_len(nm), 0) or
                    al_num_eq(c, 35) or
                    al_equal(nm, ".") or
                    al_equal(nm, "nil") or
                    ((c >= 48) and (c <= 57)) or
                    ((al_num_eq(c, 45) or al_num_eq(c, 43)) and
                        (al_len(nm) > 1) and
                        (al_num_eq(al_at(s, al_wrap((i + 1))), 46) or
                            ((al_at(s, al_wrap((i + 1))) >= 48) and (al_at(s, al_wrap((i + 1))) <= 57))))):
                    return cons(None, None)
                else:
                    return xal_dup_fast_loop(s, e, n, depth, 0, None, None, cons(cons(nm, is_pub), acc))
            else:
                return xal_dup_fast_loop(s, e, n, depth, 0, None, None, acc)

# Extract top-level def entries using the zero-AST fast scanner, falling back to full `parse-lisp` on rare syntax.
# !caps: !try
def xal_dup_defs_for_src(src):
    n = al_len(src)
    start = xal_skip_shebang(src, n)
    fr = xal_dup_fast_loop(src, start, n, 0, 0, None, None, None)
    if al_truthy(head(fr)):
        return tail(fr)
    else:
        pr = xal_dup_parse(src)
        if al_truthy(head(pr)):
            return xal_dup_extract_defs(tail(pr), None)
        else:
            return None

# Actor worker scanning manifest source files in parallel to extract top-level definition lists (catching I/O errors cleanly).
# !caps: (!fs-ro !actors !try)
def xal_dup_worker_loop(parent):
    cont = (
        lambda __xar_m:
            (
                None
                if (__xar_m is None)
                else (lambda job: (
                    lambda src:
                        ((
                            send(parent, [sym("err"), self(), head(job), ("Cannot read " + tail(job))])
                            if (src is None)
                            else send(parent, [sym("ok"), self(), head(job), xal_dup_defs_for_src(src)])
                        ), True)[-1]
                )(xal_read_input(tail(job))))(__xar_m)
            )
    )(recv())
    if al_truthy(cont):
        return xal_dup_worker_loop(parent)
    else:
        return None

# Spawn n actor workers for parallel duplicate-definition parsing.
# !caps: (!fs-ro !actors !try)
def xal_spawn_dup_workers(parent, n, acc):
    if (n <= 0):
        return acc
    else:
        return xal_spawn_dup_workers(parent, al_wrap((n - 1)), cons(spawn(xal_dup_worker_loop, [parent]), acc))

# Coordinator loop feeding indexed file paths to duplicate-scan workers, draining cleanly on worker errors.
# !caps: !actors
def xal_dup_pool_loop(rem_jobs, pending, res_map, first_err):
    if (pending <= 0):
        return (res_map, first_err)
    else:
        msg = (
            lambda __xar_m:
                (
                    (lambda wpid, idx, defs: [sym("ok"), wpid, idx, defs])(__xar_m[1], __xar_m[2], __xar_m[3])
                    if (isinstance(__xar_m, list) and len(__xar_m) == 4 and al_equal(__xar_m[0], sym("ok")) and True and True and True)
                    else (
                        (lambda wpid, idx, err: [sym("err"), wpid, idx, err])(__xar_m[1], __xar_m[2], __xar_m[3])
                        if (isinstance(__xar_m, list) and len(__xar_m) == 4 and al_equal(__xar_m[0], sym("err")) and True and True and True)
                        else None
                    )
                )
        )(recv())
        tag = al_at(msg, 0)
        wpid = al_at(msg, 1)
        idx = al_at(msg, 2)
        val = al_at(msg, 3)
        nerr = (
            (val if stringp(val) else format_sexp(val))
            if ((first_err is None) and al_eq(tag, sym("err")))
            else first_err
        )
        nmap = (map_put(res_map, idx, val) if al_eq(tag, sym("ok")) else res_map)
        if ((rem_jobs is None) or (not (nerr is None))):
            send(wpid, None)
            return xal_dup_pool_loop(None, al_wrap((pending - 1)), nmap, nerr)
        else:
            send(wpid, head(rem_jobs))
            return xal_dup_pool_loop(tail(rem_jobs), pending, nmap, nerr)

# Merge one file's extracted `(name . is-pub)` list into `seen`, returning an error string on collision. A source
# definition taking the `__xat_` namespace the trait lowering owns is refused outright: it would stand in for an
# impl helper or specialization another unit links against.
def xal_dup_merge_one(defs, path, seen, strict):
    if (defs is None):
        return seen
    else:
        d = head(defs)
        nm = head(d)
        prev = seen.get(nm)
        pub_path = (tail(prev) if al_truthy(prev) else None)
        if (string_find(string_downcase(nm), "__xat_", 0) >= 0):
            return ("Link error: forbidden internal compiler name " + string_downcase(nm) + " in " + path + ": the __xat_ prefix is reserved for trait lowering")
        elif (al_truthy(strict) and al_truthy(prev) and (not al_equal(head(prev), path))):
            return ("Duplicate definition of " + nm + " (in " + head(prev) + " and " + path + ")")
        elif (al_truthy(tail(d)) and al_truthy(pub_path) and (not al_equal(pub_path, path))):
            return ("Duplicate definition of " + nm + " (in " + pub_path + " and " + path + ")")
        else:
            return xal_dup_merge_one(tail(defs), path, map_put(seen, nm, cons(
                (head(prev) if al_truthy(prev) else path),
                ((pub_path if al_truthy(pub_path) else path) if al_truthy(tail(d)) else pub_path)
            )), strict)

# Merge per-file extracted definition lists in deterministic manifest order to detect cross-file duplicates.
def xal_dup_merge_all(paths, idx, res_map, seen, strict):
    if (paths is None):
        return None
    else:
        r = xal_dup_merge_one(res_map.get(idx), head(paths), seen, strict)
        if stringp(r):
            return r
        else:
            return xal_dup_merge_all(tail(paths), al_wrap((idx + 1)), res_map, r, strict)

# Check manifest source files for cross-file duplicate public definitions, reusing preloaded src-map and avoiding actor overhead on small manifests.
# !caps: (!fs-ro !try)
def xal_dup_scan_srcs_seq(paths, idx, src_map, seen, strict):
    if (paths is None):
        return None
    else:
        p = head(paths)
        cached = (src_map.get(idx) if al_truthy(src_map) else None)
        src = (cached if al_truthy(cached) else xal_read_input(p))
        if (src is None):
            return ("Cannot read source during duplicate check: " + p)
        else:
            r = xal_dup_merge_one(xal_dup_defs_for_src(src), p, seen, strict)
            if stringp(r):
                return r
            else:
                return xal_dup_scan_srcs_seq(tail(paths), al_wrap((idx + 1)), src_map, r, strict)

# Check manifest source files for cross-file duplicate public definitions, fast-pathing in-memory src-map sequentially.
# !caps: (!fs-ro !actors !try)
def xal_manifest_dup_err_with_srcs(paths, workers, src_map):
    if ((not (src_map is None)) or (workers <= 1) or (paths is None) or (tail(paths) is None)):
        return xal_dup_scan_srcs_seq(paths, 0, src_map, {}, None)
    else:
        return xal_manifest_dup_err_par(paths, workers)

# Check manifest source files for cross-file duplicate public definitions in parallel when workers > 1.
# !caps: (!fs-ro !actors !try)
def xal_manifest_dup_err_par(paths, workers):
    if ((workers <= 1) or (paths is None) or (tail(paths) is None)):
        return xal_dup_scan_files(paths, {}, None)
    else:
        jobs = xal_mk_idx_path_jobs(paths, 0, None)
        nw = xal_min2(workers, xal_list_len(jobs))
        pids = xal_spawn_dup_workers(self(), nw, None)
        rem, pend = xal_dispatch_init(pids, jobs, 0)
        res_map, werr = xal_dup_pool_loop(rem, pend, {}, None)
        if (not (werr is None)):
            return ("Cannot read source during duplicate check: " + werr)
        else:
            return xal_dup_merge_all(paths, 0, res_map, {}, None)

# Read and resolve all source file paths from a regular Alien manifest file.
# !caps: (!fs-ro !try)
def xal_read_manifest(manifest_path: str):
    text = xal_read_regular(manifest_path)
    if (text is None):
        return (None, ("Manifest file not found or unreadable: " + manifest_path))
    else:
        return xal_read_manifest_loop(text, 0, al_len(text), xal_path_dirname(manifest_path), None)

# Construct the 64-byte ELF64 ET_EXEC header for x86-64 (EM_X86_64) or AArch64 (EM_AARCH64).
def xal_pack_ehdr_arch(entry_va: int, is_a64: bool) -> str:
    return bytes_concat(
        [
            bytes_byte(127),
            "ELF",
            bytes_byte(2),
            bytes_byte(1),
            bytes_byte(1),
            bytes_byte(0),
            bytes_u64(0),
            bytes_u32((11993090 if al_truthy(is_a64) else 4063234)),
            bytes_u32(1),
            bytes_u64(entry_va),
            bytes_u64(64),
            bytes_u64(0),
            bytes_u32(0),
            bytes_u32(3670080),
            bytes_u32(2),
            bytes_u32(0)
        ]
    )

# Construct a 56-byte PT_LOAD ELF64 program header with explicit alignment (4 KiB x86-64, 64 KiB AArch64).
def xal_pack_phdr_align(flags: int, off: int, vaddr: int, filesz: int, memsz: int, palign: int) -> str:
    return bytes_concat(
        [
            bytes_u32(1),
            bytes_u32(flags),
            bytes_u64(off),
            bytes_u64(vaddr),
            bytes_u64(vaddr),
            bytes_u64(filesz),
            bytes_u64(memsz),
            bytes_u64(palign)
        ]
    )

# Register packed definitions into the symbol map, preserving wire order and offset diagnostics; a COMDAT template
# instance keeps its first definition (`xal-check-dup-syms` already verified every duplicate agrees).
def xal_reg_defs_loop(defs_bin: str, pos: int, n: int, base_va: int, sec_len: int, obj_id: str, kind: str, sym_va: XalIntmap) -> list[Any]:
    if (pos >= n):
        return [sym_va, None]
    elif (al_wrap((pos + 8)) > n):
        raise RuntimeError("Truncated or malformed binary u32")
    else:
        def_off = bytes_u32_at(defs_bin, pos)
        slen = bytes_u32_at(defs_bin, al_wrap((pos + 4)))
        s0 = al_wrap((pos + 8))
        s1 = al_wrap((s0 + slen))
        if ((s1 > n) or (slen > 268435456)):
            raise RuntimeError("Truncated or malformed binary def sym")
        else:
            sym_2 = al_sub(defs_bin, s0, s1)
            if (def_off > sec_len):
                return [
                    None,
                    bytes_concat(["Object ", obj_id, ": ", kind, " ", sym_2, " offset ", str(def_off), " out of range"])
                ]
            else:
                return xal_reg_defs_loop(defs_bin, s1, n, base_va, sec_len, obj_id, kind, (
                    sym_va
                    if (al_truthy(xal_comdat_sym_p(sym_2)) and (sym_2 in sym_va))
                    else map_put(sym_va, sym_2, al_wrap((base_va + def_off)))
                ))

# Register a section's packed global definitions into the global symbol-to-VA map.
def xal_reg_defs(defs_bin: str, base_va: int, sec_len: int, meta: list[Any], sym_va: XalIntmap):
    r = xal_reg_defs_loop(defs_bin, 0, al_len(defs_bin), base_va, sec_len, al_at(meta, 0), al_at(meta, 1), sym_va)
    return (al_at(r, 0), al_at(r, 1))

# Index objects as (idx . obj)
def xal_idx_list[A](xs: list[A], idx: int, acc: list[tuple[int, A]]) -> list[tuple[int, A]]:
    if (xs is None):
        return reverse(acc)
    else:
        return xal_idx_list(tail(xs), al_wrap((idx + 1)), cons(cons(idx, head(xs)), acc))

# Detect and validate homogeneous target architecture across input objects
def xal_detect_arch_loop(objs: XalVeclist, seen_x64: bool, seen_a64: bool):
    if (objs is None):
        if (al_truthy(seen_x64) and al_truthy(seen_a64)):
            return (None, "Cannot link mixed x86-64 and aarch64 objects")
        else:
            return (seen_a64, None)
    else:
        obj = head(objs)
        a64 = al_vec_get_or(obj, 22, None)
        nx64 = (seen_x64 if al_truthy(seen_x64) else al_bool((not al_truthy(a64))))
        na64 = (seen_a64 if al_truthy(seen_a64) else a64)
        if (al_truthy(nx64) and al_truthy(na64)):
            return (None, "Cannot link mixed x86-64 and aarch64 objects")
        else:
            return xal_detect_arch_loop(tail(objs), nx64, na64)

# Verify all input XaoObjects share one target architecture (x86-64 or aarch64), rejecting mixed links.
def xal_detect_arch(objs: XalVeclist):
    return xal_detect_arch_loop(objs, None, None)

# Collect matching `xa_top_<suffix>` symbols present in `sym-va` for each `xa_init_<suffix>` entry in object order.
def xal_collect_top_syms(init_syms, sym_va, acc):
    if (init_syms is None):
        return reverse(acc)
    else:
        isym = head(init_syms)
        n = al_len(isym)
        if ((n >= 8) and al_truthy(string_eq_at(isym, 0, "xa_init_"))):
            tsym = ("xa_top_" + al_sub(isym, 8, n))
            return xal_collect_top_syms(tail(init_syms), sym_va, (cons(tsym, acc) if al_truthy(sym_va.get(tsym)) else acc))
        else:
            return xal_collect_top_syms(tail(init_syms), sym_va, acc)

# Pass 1a: Lay out .text & register global text_defs, recording per-idx text-off
def xal_p1_text(iobjs: list[XalIdxobjpair], cur_off: int, sym_va: XalIntmap, toffs_map: XalIdxintmap, init_syms_rev: XalStrlist, rt_rev: list[XalIdxobjpair], nonrt_rev: list[XalIdxobjpair], is_a64: bool, ven_counts) -> list[Any]:
    if (iobjs is None):
        pad = xal_align_pad(cur_off, (32 if al_truthy(is_a64) else 64))
        init_off = al_wrap((cur_off + pad))
        base_init_syms = reverse(init_syms_rev)
        top_syms = xal_collect_top_syms(base_init_syms, sym_va, None)
        init_syms = (base_init_syms if (top_syms is None) else (append(base_init_syms, cons("rt_freeze_const_globals", top_syms)) if al_truthy(sym_va.get("rt_freeze_const_globals")) else append(base_init_syms, top_syms)))
        n_init = xal_list_len(init_syms)
        sym_va2 = map_put(sym_va, "xa_init_program", al_wrap((4194304 + init_off)))
        init_end = (
            al_wrap((init_off + al_wrap((28 + al_wrap((n_init * 4))))))
            if al_truthy(is_a64)
            else al_wrap((init_off + al_wrap((10 + al_wrap((n_init * 5))))))
        )
        n_init_ven = (al_map_get_or(ven_counts, -1, 0) if (al_truthy(is_a64) and al_truthy(ven_counts)) else 0)
        codeend = al_wrap((init_end + al_wrap((n_init_ven * 16))))
        if (al_truthy(is_a64) and (al_wrap((codeend - init_off)) > 134217724)):
            return [
                None,
                None,
                0,
                0,
                None,
                None,
                None,
                "xa_init_program: AArch64 .text + veneers exceeds 134217724 bytes",
                0
            ]
        else:
            return [
                toffs_map,
                init_syms,
                init_off,
                init_end,
                sym_va2,
                reverse(rt_rev),
                reverse(nonrt_rev),
                None,
                codeend
            ]
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        obj_id = al_at(obj, 0)
        init_sym = al_at(obj, 1)
        is_rt = al_at(obj, 2)
        tlen = al_len(al_at(obj, 3))
        tdefs = al_at(obj, 7)
        n_ven = (al_map_get_or(ven_counts, idx, 0) if (al_truthy(is_a64) and al_truthy(ven_counts)) else 0)
        vbytes = al_wrap((n_ven * 16))
        if (al_truthy(is_a64) and (not al_num_eq((tlen & 3), 0))):
            return [
                None,
                None,
                0,
                0,
                None,
                None,
                None,
                ("Object " + obj_id + ": malformed AArch64 .text length (not a multiple of 4)"),
                0
            ]
        elif (al_truthy(is_a64) and (al_wrap((tlen + vbytes)) > 134217724)):
            return [
                None,
                None,
                0,
                0,
                None,
                None,
                None,
                ("Object " + obj_id + ": AArch64 .text + veneers exceeds 134217724 bytes"),
                0
            ]
        else:
            pad = xal_align_pad(cur_off, (32 if al_truthy(is_a64) else 64))
            obj_off = al_wrap((cur_off + pad))
            sym_va2, err = xal_reg_defs(tdefs, al_wrap((4194304 + obj_off)), tlen, [obj_id, "TEXT_DEF"], sym_va)
            if al_truthy(err):
                return [None, None, 0, 0, None, None, None, err, 0]
            else:
                n_inits = (
                    cons(init_sym, init_syms_rev)
                    if (al_truthy(init_sym) and
                        (not al_equal(init_sym, "")) and
                        (not al_equal(init_sym, "NONE")) and
                        (not al_equal(init_sym, "_start")))
                    else init_syms_rev
                )
                n_rt = (cons(pair, rt_rev) if al_truthy(is_rt) else rt_rev)
                n_nrt = (nonrt_rev if al_truthy(is_rt) else cons(pair, nonrt_rev))
                return xal_p1_text(tail(iobjs), al_wrap((obj_off + al_wrap((tlen + vbytes)))), sym_va2, map_put(toffs_map, idx, obj_off), n_inits, n_rt, n_nrt, is_a64, ven_counts)

# Start Pass 1a .text layout after the 176-byte ELF64 header and two program headers (first object aligns up to 192 = 0x4000c0).
def xal_p1_text_start(iobjs: list[XalIdxobjpair], is_a64: bool, ven_counts) -> list[Any]:
    return xal_p1_text(iobjs, 176, {}, {}, None, None, None, is_a64, ven_counts)

# AArch64 per-object x16 veneer island planner (deduplicated by target VA per object)
# Reserve a 16-byte deduplicated x16 branch veneer slot when an AArch64 branch target exceeds threshold distance.
def xal_a64_add_veneer(tva: int, vmap: XalIdxintmap, vlist_rev: XalIntlist, next_voff: int):
    if al_truthy(vmap.get(tva)):
        return (vmap, vlist_rev, next_voff)
    else:
        vva = al_wrap((4194304 + next_voff))
        return (map_put(vmap, tva, vva), cons(tva, vlist_rev), al_wrap((next_voff + 16)))

# Test the inclusive veneer threshold in either direction without taking an absolute value.
def xal_a64_outside_thresh(delta: int, thresh: int) -> bool:
    return (al_bool((delta >= thresh)) or al_bool((delta <= al_wrap((0 - thresh)))))

# Pack the current text addresses for an object's external symbols. Zero means unresolved at layout time.
def xal_a64_text_vas_loop(bin: str, pos: int, n: int, sym_va: XalIntmap, chunks: XalStrlist) -> str:
    if (pos >= n):
        return bytes_concat(reverse(chunks))
    else:
        sym_2, next = xal_read_str_at(bin, pos)
        va = sym_va.get(sym_2)
        return xal_a64_text_vas_loop(bin, next, n, sym_va, cons(bytes_u64((va if al_truthy(va) else 0)), chunks))

# Plan out-of-range CALL26/JUMP26 veneer slots using one packed text-address lookup per branch.
def xal_a64_scan_obj_rels(tr: str, pos: int, rlen: int, text_va: int, text_vas: str, thresh: int, vmap: XalIdxintmap, vlist_rev: XalIntlist, next_voff: int):
    if (pos >= rlen):
        return (vmap, vlist_rev, next_voff)
    else:
        raw_off = bytes_u32_at(tr, pos)
        if (raw_off < 1073741824):
            tc = bytes_u32_at(tr, al_wrap((pos + 4)))
            tva = (0 if (tc >= 2684354560) else (al_wrap((text_va + (tc & 536870911))) if (tc >= 2147483648) else (bytes_u64_at(text_vas, al_wrap((tc << 3))) if (tc < (al_len(text_vas) >> 3)) else raise_err("Relocation symbol index out of bounds"))))
            pc = al_wrap((text_va + (raw_off & 536870911)))
            if ((not al_num_eq(tva, 0)) and al_truthy(xal_a64_outside_thresh(al_wrap((tva - pc)), thresh))):
                vm2, vl2, nv2 = xal_a64_add_veneer(tva, vmap, vlist_rev, next_voff)
                return xal_a64_scan_obj_rels(tr, al_wrap((pos + 8)), rlen, text_va, text_vas, thresh, vm2, vl2, nv2)
            else:
                return xal_a64_scan_obj_rels(tr, al_wrap((pos + 8)), rlen, text_va, text_vas, thresh, vmap, vlist_rev, next_voff)
        else:
            return xal_a64_scan_obj_rels(tr, al_wrap((pos + 8)), rlen, text_va, text_vas, thresh, vmap, vlist_rev, next_voff)

# Compute per-object AArch64 veneer tables and slot counts across all linked objects.
def xal_a64_scan_objs(iobjs: list[XalIdxobjpair], toffs_map: XalIdxintmap, sym_va: XalIntmap, thresh: int, obj_vmaps: dict[int, XalIdxintmap], obj_vlists: dict[int, XalIntlist], ven_counts: XalIdxintmap):
    if (iobjs is None):
        return (obj_vmaps, obj_vlists, ven_counts)
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        tr = al_at(obj, 11)
        rlen = al_len(tr)
        if al_num_eq(rlen, 0):
            return xal_a64_scan_objs(tail(iobjs), toffs_map, sym_va, thresh, obj_vmaps, obj_vlists, ven_counts)
        else:
            rs = al_at(obj, 13)
            text_vas = xal_a64_text_vas_loop(rs, 0, al_len(rs), sym_va, None)
            obj_off = toffs_map.get(idx)
            ven_start = al_wrap((obj_off + al_len(al_at(obj, 3))))
            vm2, vl_rev, _nv2 = xal_a64_scan_obj_rels(tr, 0, rlen, al_wrap((4194304 + obj_off)), text_vas, thresh, {}, None, ven_start)
            if (vl_rev is None):
                return xal_a64_scan_objs(tail(iobjs), toffs_map, sym_va, thresh, obj_vmaps, obj_vlists, ven_counts)
            else:
                vl = reverse(vl_rev)
                return xal_a64_scan_objs(tail(iobjs), toffs_map, sym_va, thresh, map_put(obj_vmaps, idx, vm2), map_put(obj_vlists, idx, vl), map_put(ven_counts, idx, xal_list_len(vl)))

# Scan synthesized xa_init_program AArch64 BL calls and reserve veneer slots for out-of-range init targets.
def xal_a64_scan_inits(init_syms: XalStrlist, cur_off: int, sym_va: XalIntmap, thresh: int, vmap: XalIdxintmap, vlist_rev: XalIntlist, next_voff: int):
    if (init_syms is None):
        return (vmap, vlist_rev, next_voff)
    else:
        tva = sym_va.get(head(init_syms))
        pc = al_wrap((4194304 + cur_off))
        if (al_truthy(tva) and al_truthy(xal_a64_outside_thresh(al_wrap((tva - pc)), thresh))):
            vm2, vl2, nv2 = xal_a64_add_veneer(tva, vmap, vlist_rev, next_voff)
            return xal_a64_scan_inits(tail(init_syms), al_wrap((cur_off + 4)), sym_va, thresh, vm2, vl2, nv2)
        else:
            return xal_a64_scan_inits(tail(init_syms), al_wrap((cur_off + 4)), sym_va, thresh, vmap, vlist_rev, next_voff)

# Plan all per-object and xa_init_program AArch64 veneers for the current .text layout iteration.
def xal_collect_a64_veneers(iobjs: list[XalIdxobjpair], toffs_map: XalIdxintmap, sym_va: XalIntmap, init_off: int, init_syms: XalStrlist, init_end: int, thresh: int) -> list[Any]:
    obj_vmaps, obj_vlists, vc1 = xal_a64_scan_objs(iobjs, toffs_map, sym_va, thresh, {}, {}, {})
    init_vmap, init_vl_rev, codeend = xal_a64_scan_inits(init_syms, al_wrap((init_off + 16)), sym_va, thresh, {}, None, init_end)
    init_vl = reverse(init_vl_rev)
    vc2 = (vc1 if (init_vl is None) else map_put(vc1, -1, xal_list_len(init_vl)))
    return [obj_vmaps, obj_vlists, init_vmap, init_vl, codeend, vc2]

# Check whether two fixnum-keyed maps hold equal values for every listed key.
def xal_map_fx_keys_eq(ks: XalIntlist, m1: XalIdxintmap, m2: XalIdxintmap) -> bool:
    if (ks is None):
        return True
    else:
        k = head(ks)
        if al_equal(m1.get(k), m2.get(k)):
            return xal_map_fx_keys_eq(tail(ks), m1, m2)
        else:
            return None

# Test structural equality of two per-object veneer-count maps for fixed-point convergence.
def xal_map_fx_eq(m1: XalIdxintmap, m2: XalIdxintmap) -> bool:
    return (xal_map_fx_keys_eq(map_keys(m1), m1, m2) if al_num_eq(al_len(m1), al_len(m2)) else None)

# Iterate AArch64 .text layout and veneer planning (up to 64 rounds) until veneer counts reach a fixed point.
def xal_p1_layout_a64_loop(iobjs: list[XalIdxobjpair], thresh: int, ven_counts: XalIdxintmap, iter: int) -> list[Any]:
    if (iter >= 64):
        return [
            None,
            None,
            0,
            0,
            None,
            None,
            None,
            None,
            None,
            None,
            None,
            0,
            "AArch64 veneer layout failed to converge"
        ]
    else:
        r = xal_p1_text_start(iobjs, True, ven_counts)
        err1 = al_at(r, 7)
        if al_truthy(err1):
            return [None, None, 0, 0, None, None, None, None, None, None, None, 0, err1]
        else:
            toffs_map = al_at(r, 0)
            init_syms = al_at(r, 1)
            init_off = al_at(r, 2)
            init_end = al_at(r, 3)
            sym_va1 = al_at(r, 4)
            rt_iobjs = al_at(r, 5)
            nonrt_iobjs = al_at(r, 6)
            codeend0 = al_at(r, 8)
            vres = xal_collect_a64_veneers(iobjs, toffs_map, sym_va1, init_off, init_syms, init_end, thresh)
            new_vc = al_at(vres, 5)
            if al_truthy(xal_map_fx_eq(ven_counts, new_vc)):
                return [
                    toffs_map,
                    init_syms,
                    init_off,
                    init_end,
                    sym_va1,
                    rt_iobjs,
                    nonrt_iobjs,
                    al_at(vres, 0),
                    al_at(vres, 1),
                    al_at(vres, 2),
                    al_at(vres, 3),
                    codeend0,
                    None
                ]
            else:
                return xal_p1_layout_a64_loop(iobjs, thresh, new_vc, al_wrap((iter + 1)))

# Execute Pass 1a .text layout, running iterative veneer convergence on AArch64 or a single pass on x86-64.
def xal_p1_layout_text(iobjs: list[XalIdxobjpair], is_a64: bool, veneer_thresh: int) -> list[Any]:
    if al_truthy(is_a64):
        return xal_p1_layout_a64_loop(iobjs, veneer_thresh, {}, 0)
    else:
        r = xal_p1_text_start(iobjs, None, None)
        return [
            al_at(r, 0),
            al_at(r, 1),
            al_at(r, 2),
            al_at(r, 3),
            al_at(r, 4),
            al_at(r, 5),
            al_at(r, 6),
            None,
            None,
            None,
            None,
            al_at(r, 8),
            al_at(r, 7)
        ]

# Pass 1b: Lay out cdata sections (registers ONLY non-xclo cdata defs; xclo defs resolve lazily!)
def xal_p1_cdata_loop(iobjs: list[XalIdxobjpair], cur_dlen: int, datavaddr: int, sym_va: XalIntmap, cva_map: XalIdxintmap) -> list[Any]:
    if (iobjs is None):
        return [cur_dlen, sym_va, cva_map, None]
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        obj_id = al_at(obj, 0)
        clen = al_len(al_at(obj, 6))
        cdefs = al_at(obj, 10)
        crels = al_at(obj, 12)
        xdefs = al_at(obj, 15)
        if (al_num_eq(clen, 0) and
            al_num_eq(al_len(cdefs), 0) and
            al_num_eq(al_len(xdefs), 0) and
            al_num_eq(al_len(crels), 0)):
            return xal_p1_cdata_loop(tail(iobjs), cur_dlen, datavaddr, sym_va, map_put(cva_map, idx, 0))
        else:
            base = al_wrap((cur_dlen + xal_align_pad(cur_dlen, 8)))
            cva = al_wrap((datavaddr + base))
            sym_va2, err = xal_reg_defs(cdefs, cva, clen, [obj_id, "CDATA_DEF"], sym_va)
            if al_truthy(err):
                return [0, None, None, err]
            else:
                return xal_p1_cdata_loop(tail(iobjs), al_wrap((base + clen)), datavaddr, sym_va2, map_put(cva_map, idx, cva))

# Lay out a group of objects' .cdata sections (8-byte aligned) and register non-xclo global symbols.
def xal_p1_cdata(iobjs: list[XalIdxobjpair], cur_dlen: int, datavaddr: int, sym_va: XalIntmap, cva_map: XalIdxintmap):
    r = xal_p1_cdata_loop(iobjs, cur_dlen, datavaddr, sym_va, cva_map)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Pass 1c: Lay out GDATA or MDATA sections, recording base VA per idx
def xal_p1_gmdata_loop(iobjs: list[XalIdxobjpair], byte_slot: int, def_slot: int, kind: str, cur_dlen: int, datavaddr: int, sym_va: XalIntmap, va_map: XalIdxintmap) -> list[Any]:
    if (iobjs is None):
        return [cur_dlen, sym_va, va_map, None]
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        obj_id = al_at(obj, 0)
        slen = al_len(al_at(obj, byte_slot))
        defs = al_at(obj, def_slot)
        if (al_num_eq(slen, 0) and al_num_eq(al_len(defs), 0)):
            return xal_p1_gmdata_loop(tail(iobjs), byte_slot, def_slot, kind, cur_dlen, datavaddr, sym_va, map_put(va_map, idx, 0))
        else:
            base = al_wrap((cur_dlen + xal_align_pad(cur_dlen, 8)))
            bva = al_wrap((datavaddr + base))
            sym_va2, err = xal_reg_defs(defs, bva, slen, [obj_id, kind], sym_va)
            if al_truthy(err):
                return [0, None, None, err]
            else:
                return xal_p1_gmdata_loop(tail(iobjs), byte_slot, def_slot, kind, al_wrap((base + slen)), datavaddr, sym_va2, map_put(va_map, idx, bva))

# Lay out contiguous .gdata or .mdata sections across all objects and register their global symbol VAs.
def xal_p1_gmdata_start(iobjs: list[XalIdxobjpair], spec: list[Any], cur_dlen: int, datavaddr: int, sym_va: XalIntmap):
    r = xal_p1_gmdata_loop(iobjs, al_at(spec, 0), al_at(spec, 1), al_at(spec, 2), cur_dlen, datavaddr, sym_va, {})
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Pass 1d: Single-pass direct exports collector (ZERO exp-map HAMT & ZERO sym-va lookups on local exports!)
# Decode a packed closure/cstring field into a resolved .cdata VA (requiring at least need bytes) or an external
# symbol string; an out-of-range local offset raises "<table> cdata offset out of range".
# local
def xal_read_va_or_sym(bin: str, pos: int, cdata_va: int, cdata_len: int, need: int, table: str):
    off = xal_read_u32_at(bin, pos)
    if al_num_eq(off, 4294967295):
        return xal_read_str_at(bin, al_wrap((pos + 4)))
    elif ((off < 0) or (al_wrap((off + need)) > cdata_len)):
        raise RuntimeError((table + " cdata offset out of range"))
    else:
        return (al_wrap((cdata_va + off)), al_wrap((pos + 4)))

# Decode an EXPORT closure/cstring field into a resolved .cdata VA or an external symbol string.
def xal_read_exp_va_or_sym(bin: str, pos: int, cdata_va: int, cdata_len: int, need: int):
    return xal_read_va_or_sym(bin, pos, cdata_va, cdata_len, need, "export")

# Scan one object's packed EXPORT table, emitting fast-path 24-byte entries unless duplicates or external refs appear.
def xal_collect_exps_obj(bin: str, pos: int, n: int, cinfo: XalIntpair, seen: XalStrset, dups: XalVecmap, has_ext: bool, n_exps: int, chunks: XalStrlist) -> list[Any]:
    if (pos >= n):
        return [seen, dups, has_ext, n_exps, chunks]
    else:
        cdata_va = head(cinfo)
        cdata_len = tail(cinfo)
        return xal_binds(
            (fn(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, 8))
            ),
            (
                lambda ar:
                    (
                        lambda np:
                            (
                                lambda ext_now:
                                    (
                                        xal_collect_exps_obj(bin, np, n, cinfo, seen, map_put(dups, fn, [clo_v, cstr_v, ar]), ext_now, n_exps, None)
                                        if al_truthy(seen.get(fn))
                                        else (
                                            lambda nseen:
                                                (
                                                    lambda nch:
                                                        xal_collect_exps_obj(bin, np, n, cinfo, nseen, dups, ext_now, al_wrap((n_exps + 1)), nch)
                                                )((
                                                        None
                                                        if (al_truthy(ext_now) or (al_len(dups) > 0))
                                                        else cons(bytes_u64(ar), cons(bytes_u64(clo_v), cons(bytes_u64(cstr_v), chunks)))
                                                    ))
                                        )(map_put(seen, fn, True))
                                    )
                            )((has_ext if al_truthy(has_ext) else (stringp(clo_v) or stringp(cstr_v))))
                    )(al_wrap((p3 + 4)))
            )(xal_u32_to_i32(xal_read_u32_at(bin, p3)))
        )

# Pair an object's resolved .cdata base VA with its .cdata length for packed-table field decoding.
# local
def xal_obj_cinfo(cva_map: XalIdxintmap, idx: int, obj: list[Any]) -> XalIntpair:
    return cons(cva_map.get(idx), al_len(al_at(obj, 6)))

# Return an object's packed BTBL section (slot 23), or "" for objects decoded from formats without one.
# local
def xal_obj_btbl(obj: list[Any]) -> str:
    if (al_len(obj) > 23):
        return al_at(obj, 23)
    else:
        return ""

# Build the 24-byte public xa_exports_table terminator (carrying BTBL magic 1112817986 when BTBL follows).
def xal_exports_term_bytes(has_btbl: bool) -> str:
    if al_truthy(has_btbl):
        return bytes_concat([bytes_u64(0), bytes_u64(1112817986), bytes_u64(0)])
    else:
        return xal_zeros(24)

# Collect all objects' exports in a single pass, producing finished xa_exports_table bytes on the fast path.
def xal_collect_exps_all(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, has_btbl: bool, seen: XalStrset, dups: XalVecmap, has_ext: bool, n_exps: int, chunks: XalStrlist) -> list[Any]:
    if (iobjs is None):
        fast_bytes = (
            None
            if (al_truthy(has_ext) or (al_len(dups) > 0))
            else bytes_concat(reverse(cons(xal_exports_term_bytes(has_btbl), chunks)))
        )
        return [n_exps, dups, has_ext, fast_bytes]
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        ebin = al_at(obj, 14)
        elen = al_len(ebin)
        if al_num_eq(elen, 0):
            return xal_collect_exps_all(tail(iobjs), cva_map, has_btbl, seen, dups, has_ext, n_exps, chunks)
        else:
            r = xal_collect_exps_obj(ebin, 0, elen, xal_obj_cinfo(cva_map, idx, obj), seen, dups, has_ext, n_exps, chunks)
            return xal_collect_exps_all(tail(iobjs), cva_map, has_btbl, al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

# Run the fast single-pass export collector and report duplicate/external flags for slow-path fallback.
def xal_collect_exps_fast(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, has_btbl: bool):
    r = xal_collect_exps_all(iobjs, cva_map, has_btbl, {}, {}, None, 0, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Decode a BTBL closure/cstring field into a resolved .cdata VA or an external symbol string.
def xal_read_btbl_va_or_sym(bin: str, pos: int, cdata_va: int, cdata_len: int, need: int):
    return xal_read_va_or_sym(bin, pos, cdata_va, cdata_len, need, "btbl")

# Resolve a decoded field: local VAs pass through, external names map through sym-va (nil when unresolved).
# local
def xal_field_va(v, sym_va: XalIntmap):
    if stringp(v):
        return sym_va.get(v)
    else:
        return v

# Record v as a missing symbol (once, in first-seen order) when its resolved va is nil.
# local
def xal_note_missing(v, va, mm: XalStrset, mr: XalStrlist):
    if (al_truthy(va) or al_truthy(mm.get(v))):
        return (mm, mr)
    else:
        return (map_put(mm, v, True), cons(v, mr))

# Record the two fields of one table row as missing symbols, in the given order, when they did not resolve.
# local
def xal_note_missing2(v1, va1, v2, va2, mm: XalStrset, mr: XalStrlist):
    mm1, mr1 = xal_note_missing(v1, va1, mm, mr)
    return xal_note_missing(v2, va2, mm1, mr1)

# Slow-path row emitter: append the resolved (tag clo cstr) u64 row, or record the unresolved fields as missing.
# Returns (values mm mr chunks); once any symbol is missing, rows are no longer accumulated.
# local
def xal_slow_row(tag: int, cv, sv, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist):
    clo_va = xal_field_va(cv, sym_va)
    cstr_va = xal_field_va(sv, sym_va)
    if (al_truthy(clo_va) and al_truthy(cstr_va)):
        return (mm, mr, (
            chunks
            if al_truthy(mr)
            else cons(bytes_u64(tag), cons(bytes_u64(clo_va), cons(bytes_u64(cstr_va), chunks)))
        ))
    else:
        mm2, mr2 = xal_note_missing2(sv, cstr_va, cv, clo_va, mm, mr)
        return (mm2, mr2, chunks)

# Compute the non-user code barrier VA for one object (covering runtime, init/top/hooks, and veneers), or nil if none.
def xal_obj_barrier_va(obj: list[Any], idx: int, toffs_map: XalIdxintmap, is_a64: bool, obj_vlists):
    tlen = al_len(al_at(obj, 3))
    vlist = (obj_vlists.get(idx) if (al_truthy(is_a64) and al_truthy(obj_vlists)) else None)
    vbytes = (0 if (vlist is None) else al_wrap((xal_list_len(vlist) * 16)))
    tot_tlen = al_wrap((tlen + vbytes))
    ute = (al_at(obj, 24) if (al_len(obj) > 24) else None)
    eff_ute = (ute if (not (ute is None)) else (0 if al_truthy(al_at(obj, 2)) else (tlen if (vbytes > 0) else None)))
    if ((not (eff_ute is None)) and (eff_ute < tot_tlen)):
        return al_wrap((4194304 + al_wrap((toffs_map.get(idx) + eff_ute))))
    else:
        return None

# Emit fixed-width local BTBL rows directly and fall back to the symbolic decoder for external fields.
def xal_collect_btbl_bin(bin: str, pos: int, n: int, cinfo: XalIntpair, has_ext: bool, n_bt: int, chunks: XalStrlist, zero: str) -> list[Any]:
    if (pos >= n):
        return [has_ext, n_bt, chunks]
    elif (al_wrap((pos + 8)) > n):
        raise RuntimeError("Truncated or malformed binary u32")
    else:
        clo = bytes_u32_at(bin, pos)
        name = bytes_u32_at(bin, al_wrap((pos + 4)))
        cva = head(cinfo)
        clen = tail(cinfo)
        if ((not al_num_eq(clo, 4294967295)) and (not al_num_eq(name, 4294967295))):
            if ((al_wrap((clo + 16)) > clen) or (name >= clen)):
                raise RuntimeError("btbl cdata offset out of range")
            else:
                nch = (
                    None
                    if al_truthy(has_ext)
                    else cons(zero, cons(bytes_u64(al_wrap((cva + clo))), cons(bytes_u64(al_wrap((cva + name))), chunks)))
                )
                return xal_collect_btbl_bin(bin, al_wrap((pos + 8)), n, cinfo, has_ext, al_wrap((n_bt + 1)), nch, zero)
        else:
            _clo, p1 = xal_read_btbl_va_or_sym(bin, pos, cva, clen, 16)
            _name, p2 = xal_read_btbl_va_or_sym(bin, p1, cva, clen, 1)
            return xal_collect_btbl_bin(bin, p2, n, cinfo, True, al_wrap((n_bt + 1)), None, zero)

# Scan a legacy non-runtime object's EXPORT table as fallback BTBL entries when the object carries no BTBL section.
def xal_collect_btbl_exp_fallback(bin: str, pos: int, n: int, cinfo: XalIntpair, has_ext: bool, n_bt: int, chunks: XalStrlist) -> list[Any]:
    if (pos >= n):
        return [has_ext, n_bt, chunks]
    else:
        cdata_va = head(cinfo)
        cdata_len = tail(cinfo)
        return xal_binds(
            (_fn(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_btbl_va_or_sym(bin, p2, cdata_va, cdata_len, 1))
            ),
            (
                lambda _chk:
                    (
                        lambda ext_now:
                            (
                                lambda nch:
                                    xal_collect_btbl_exp_fallback(bin, al_wrap((p3 + 4)), n, cinfo, ext_now, al_wrap((n_bt + 1)), nch)
                            )((
                                    None
                                    if al_truthy(ext_now)
                                    else cons(bytes_u64(0), cons(bytes_u64(clo_v), cons(bytes_u64(cstr_v), chunks)))
                                ))
                    )((has_ext if al_truthy(has_ext) else (stringp(clo_v) or stringp(cstr_v))))
            )(xal_check_range(bin, p3, 4, "btbl fallback arity"))
        )

# Collect all objects' BTBL entries and non-user code barriers in a single pass, building finished BTBL bytes on the fast path.
def xal_collect_btbl_all(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, toffs_map: XalIdxintmap, is_a64: bool, obj_vlists, has_ext: bool, n_bt: int, chunks: XalStrlist) -> list[Any]:
    if (iobjs is None):
        fast_bytes = ("" if al_num_eq(n_bt, 0) else (None if al_truthy(has_ext) else bytes_concat(reverse(cons(xal_zeros(24), chunks)))))
        return [n_bt, has_ext, fast_bytes]
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        cinfo = xal_obj_cinfo(cva_map, idx, obj)
        btbin = xal_obj_btbl(obj)
        btlen = al_len(btbin)
        ebin = al_at(obj, 14)
        elen = al_len(ebin)
        r = (xal_collect_btbl_bin(btbin, 0, btlen, cinfo, has_ext, n_bt, chunks, bytes_u64(0)) if (btlen > 0) else (xal_collect_btbl_exp_fallback(ebin, 0, elen, cinfo, has_ext, n_bt, chunks) if ((not al_truthy(al_at(obj, 2))) and (elen > 0)) else [has_ext, n_bt, chunks]))
        ext1 = al_at(r, 0)
        n1 = al_at(r, 1)
        ch1 = al_at(r, 2)
        bar_va = xal_obj_barrier_va(obj, idx, toffs_map, is_a64, obj_vlists)
        n2 = (al_wrap((n1 + 1)) if al_truthy(bar_va) else n1)
        ch2 = (
            ch1
            if ((bar_va is None) or al_truthy(ext1))
            else cons(bytes_u64(bar_va), cons(bytes_u64(0), cons(bytes_u64(1), ch1)))
        )
        return xal_collect_btbl_all(tail(iobjs), cva_map, toffs_map, is_a64, obj_vlists, ext1, n2, ch2)

# Run the fast single-pass BTBL collector across all objects, returning entry count, external-ref flag, and optional finished bytes.
def xal_collect_btbl_fast(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, toffs_map: XalIdxintmap, is_a64: bool, obj_vlists):
    r = xal_collect_btbl_all(iobjs, cva_map, toffs_map, is_a64, obj_vlists, None, 0, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2))

# Pass 2a: Resolve external rel-syms-bin -> flat u64 VA string, with lazy xclo:* fallback!
# Resolve one object's interned external symbols into a packed u64 VA table, recording any missing symbols.
def xal_resolve_obj_syms_loop(bin: str, pos: int, n: int, sym_va: XalIntmap, miss_map: XalStrset, miss_rev: XalStrlist, vas_rev: XalStrlist, had_miss: bool) -> list[Any]:
    if (pos >= n):
        return [("" if (vas_rev is None) else bytes_concat(reverse(vas_rev))), miss_map, miss_rev, had_miss]
    else:
        sym_2, npos = xal_read_str_at(bin, pos)
        va = sym_va.get(sym_2)
        if al_truthy(va):
            return xal_resolve_obj_syms_loop(bin, npos, n, sym_va, miss_map, miss_rev, cons(bytes_u64(va), vas_rev), had_miss)
        elif al_truthy(miss_map.get(sym_2)):
            return xal_resolve_obj_syms_loop(bin, npos, n, sym_va, miss_map, miss_rev, cons(bytes_u64(0), vas_rev), True)
        else:
            return xal_resolve_obj_syms_loop(bin, npos, n, sym_va, map_put(miss_map, sym_2, True), cons(sym_2, miss_rev), cons(bytes_u64(0), vas_rev), True)

# Resolve an object's rel-syms binary against global sym-va and accumulate unresolved symbol names.
def xal_resolve_obj(rbin: str, sym_va: XalIntmap, miss_map: XalStrset, miss_rev: XalStrlist):
    r = xal_resolve_obj_syms_loop(rbin, 0, al_len(rbin), sym_va, miss_map, miss_rev, None, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Resolve external symbol VA tables for all objects, tracking which objects had unresolved symbols.
def xal_resolve_all_objs_loop(iobjs: list[XalIdxobjpair], sym_va: XalIntmap, miss_map: XalStrset, miss_rev: XalStrlist, vas_map: XalIdxstrmap, miss_iobjs: list[XalIdxobjpair]) -> list[Any]:
    if (iobjs is None):
        return [vas_map, miss_map, miss_rev, reverse(miss_iobjs)]
    else:
        pair = head(iobjs)
        idx = head(pair)
        rbin = al_at(tail(pair), 13)
        if al_num_eq(al_len(rbin), 0):
            return xal_resolve_all_objs_loop(tail(iobjs), sym_va, miss_map, miss_rev, map_put(vas_map, idx, ""), miss_iobjs)
        else:
            vbin, mm2, mr2, hmiss = xal_resolve_obj(rbin, sym_va, miss_map, miss_rev)
            return xal_resolve_all_objs_loop(tail(iobjs), sym_va, mm2, mr2, map_put(vas_map, idx, vbin), (cons(pair, miss_iobjs) if al_truthy(hmiss) else miss_iobjs))

# Run Pass 2a symbol resolution across all objects to produce per-object VA tables and missing-symbol lists.
def xal_resolve_all_objs(iobjs: list[XalIdxobjpair], sym_va: XalIntmap):
    r = xal_resolve_all_objs_loop(iobjs, sym_va, {}, None, {}, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Check whether any unresolved symbol starts with 'xclo:', triggering lazy closure symbol registration.
def xal_has_xclo_sym(syms: XalStrlist) -> bool:
    if (syms is None):
        return None
    else:
        s = head(syms)
        if ((al_len(s) >= 5) and al_truthy(string_eq_at(s, 0, "xclo:"))):
            return True
        else:
            return xal_has_xclo_sym(tail(syms))

# Scan xclo-defs-bin in forward object order (last-defun-wins, except first-wins for a COMDAT template instance),
# inserting ONLY syms needed in need-map!
def xal_scan_xclo_defs_loop(xbin: str, pos: int, n: int, cva: int, cdata_len: int, need_map: XalStrset, sym_va: XalIntmap) -> XalIntmap:
    if (pos >= n):
        return sym_va
    else:
        off = xal_read_u32_at(xbin, pos)
        slen = xal_read_u32_at(xbin, al_wrap((pos + 4)))
        s0 = al_wrap((pos + 8))
        sym_2 = xal_read_slice_at(xbin, s0, slen, "xclo def sym")
        s1 = al_wrap((s0 + slen))
        if ((off < 0) or (al_wrap((off + 16)) > cdata_len)):
            raise RuntimeError("xclo def offset out of range")
        elif (al_truthy(need_map.get(sym_2)) and
            (not (al_truthy(xal_comdat_sym_p(sym_2)) and (sym_2 in sym_va)))):
            return xal_scan_xclo_defs_loop(xbin, s1, n, cva, cdata_len, need_map, map_put(sym_va, sym_2, al_wrap((cva + off))))
        else:
            return xal_scan_xclo_defs_loop(xbin, s1, n, cva, cdata_len, need_map, sym_va)

# Lazily register only the deferred xclo:* closure VAs actually referenced by relocations or exports.
def xal_resolve_lazy_xclo(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, need_map: XalStrset, sym_va: XalIntmap) -> XalIntmap:
    if (iobjs is None):
        return sym_va
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        xbin = al_at(obj, 15)
        xlen = al_len(xbin)
        if al_num_eq(xlen, 0):
            return xal_resolve_lazy_xclo(tail(iobjs), cva_map, need_map, sym_va)
        else:
            return xal_resolve_lazy_xclo(tail(iobjs), cva_map, need_map, xal_scan_xclo_defs_loop(xbin, 0, xlen, cva_map.get(idx), al_len(al_at(obj, 6)), need_map, sym_va))

# Re-resolve only objects that previously missed symbols after lazy xclo:* registration populates sym-va.
def xal_reresolve_missed_objs(miss_iobjs: list[XalIdxobjpair], sym_va: XalIntmap, vas_map: XalIdxstrmap, mm: XalStrset, mr: XalStrlist):
    if (miss_iobjs is None):
        return (vas_map, mm, mr)
    else:
        pair = head(miss_iobjs)
        idx = head(pair)
        rbin = al_at(tail(pair), 13)
        vbin, mm2, mr2, _hm = xal_resolve_obj(rbin, sym_va, mm, mr)
        return xal_reresolve_missed_objs(tail(miss_iobjs), sym_va, map_put(vas_map, idx, vbin), mm2, mr2)

# Verify every symbol in a list (such as init_syms) is defined in sym-va, recording any missing entries.
def xal_check_sym_list(syms: XalStrlist, sym_va: XalIntmap, miss_map: XalStrset, miss_rev: XalStrlist):
    if (syms is None):
        return (miss_map, miss_rev)
    else:
        s = head(syms)
        if (al_truthy(sym_va.get(s)) or al_truthy(miss_map.get(s))):
            return xal_check_sym_list(tail(syms), sym_va, miss_map, miss_rev)
        else:
            return xal_check_sym_list(tail(syms), sym_va, map_put(miss_map, s, True), cons(s, miss_rev))

# Collect any external string symbols referenced by exports (only called when has-ext=t)
def xal_collect_ext_exp_obj(bin: str, pos: int, n: int, cinfo: XalIntpair, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist) -> list[Any]:
    if (pos >= n):
        return [mm, mr]
    else:
        cdata_va = head(cinfo)
        cdata_len = tail(cinfo)
        return xal_binds(
            (_fn(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, 8))
            ),
            (
                lambda _chk:
                    (
                        lambda mm2, mr2:
                            xal_collect_ext_exp_obj(bin, al_wrap((p3 + 4)), n, cinfo, sym_va, mm2, mr2)
                    )(*(xal_note_missing2(clo_v, xal_field_va(clo_v, sym_va), cstr_v, xal_field_va(cstr_v, sym_va), mm, mr)))
            )(xal_check_range(bin, p3, 4, "export arity"))
        )

# Collect unresolved external closure/cstring symbols referenced by EXPORT tables across all objects.
def xal_collect_ext_exp_all(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist):
    if (iobjs is None):
        return (mm, mr)
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        ebin = al_at(obj, 14)
        elen = al_len(ebin)
        if al_num_eq(elen, 0):
            return xal_collect_ext_exp_all(tail(iobjs), cva_map, sym_va, mm, mr)
        else:
            r = xal_collect_ext_exp_obj(ebin, 0, elen, xal_obj_cinfo(cva_map, idx, obj), sym_va, mm, mr)
            return xal_collect_ext_exp_all(tail(iobjs), cva_map, sym_va, al_at(r, 0), al_at(r, 1))

# Slow-path export table builder (only used when duplicate exports OR external export syms exist!)
# Preserves EXACT first-seen insertion order with last-defun-wins via tiny dups & dup-done maps!
def xal_build_exps_slow_obj(bin: str, pos: int, n: int, cinfo: XalIntpair, dups: XalVecmap, dup_done: XalStrset, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> list[Any]:
    if (pos >= n):
        return [dup_done, mm, mr, chunks]
    else:
        cdata_va = head(cinfo)
        cdata_len = tail(cinfo)
        return xal_binds(
            (fn(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, 8))
            ),
            (
                lambda ar:
                    (
                        lambda np:
                            (
                                lambda drec:
                                    (
                                        xal_build_exps_slow_obj(bin, np, n, cinfo, dups, dup_done, sym_va, mm, mr, chunks)
                                        if (al_truthy(drec) and al_truthy(dup_done.get(fn)))
                                        else (
                                            lambda ndone, row:
                                                (
                                                    lambda mm2, mr2, ch2:
                                                        xal_build_exps_slow_obj(bin, np, n, cinfo, dups, ndone, sym_va, mm2, mr2, ch2)
                                                )(*(xal_slow_row(al_at(row, 2), al_at(row, 0), al_at(row, 1), sym_va, mm, mr, chunks)))
                                        )((map_put(dup_done, fn, True) if al_truthy(drec) else dup_done), (drec if al_truthy(drec) else [clo_v, cstr_v, ar]))
                                    )
                            )(dups.get(fn))
                    )(al_wrap((p3 + 4)))
            )(xal_u32_to_i32(xal_read_u32_at(bin, p3)))
        )

# Build the null-terminated xa_exports_table on the slow path when duplicate exports or external refs exist.
def xal_build_exps_slow_all(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, has_btbl: bool, dups: XalVecmap, dup_done: XalStrset, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> list[Any]:
    if (iobjs is None):
        return [
            ("" if al_truthy(mr) else bytes_concat(reverse(cons(xal_exports_term_bytes(has_btbl), chunks)))),
            mm,
            mr
        ]
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        ebin = al_at(obj, 14)
        elen = al_len(ebin)
        if al_num_eq(elen, 0):
            return xal_build_exps_slow_all(tail(iobjs), cva_map, has_btbl, dups, dup_done, sym_va, mm, mr, chunks)
        else:
            r = xal_build_exps_slow_obj(ebin, 0, elen, xal_obj_cinfo(cva_map, idx, obj), dups, dup_done, sym_va, mm, mr, chunks)
            return xal_build_exps_slow_all(tail(iobjs), cva_map, has_btbl, dups, al_at(r, 0), sym_va, al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Entrypoint for slow-path xa_exports_table construction preserving first-seen order with last-definition-wins.
def xal_build_exps_slow(iobjs: list[XalIdxobjpair], cfg: list[Any], sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist):
    r = xal_build_exps_slow_all(iobjs, al_at(cfg, 0), al_at(cfg, 2), al_at(cfg, 1), {}, sym_va, mm, mr, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2))

# Collect unresolved external closure/cstring symbols from one object's packed BTBL section.
def xal_collect_ext_btbl_bin(bin: str, pos: int, n: int, cinfo: XalIntpair, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist) -> list[Any]:
    if (pos >= n):
        return [mm, mr]
    else:
        cdata_va = head(cinfo)
        cdata_len = tail(cinfo)
        return xal_binds(
            (clo_v(p1)(xal_read_btbl_va_or_sym(bin, pos, cdata_va, cdata_len, 16)))(
                cstr_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, 1)),
                mm2(mr2)(xal_note_missing2(clo_v, xal_field_va(clo_v, sym_va), cstr_v, xal_field_va(cstr_v, sym_va), mm, mr))
            ),
            xal_collect_ext_btbl_bin(bin, p2, n, cinfo, sym_va, mm2, mr2)
        )

# Collect unresolved external closure/cstring symbols referenced by BTBL entries across all objects.
def xal_collect_ext_btbl_all(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist):
    if (iobjs is None):
        return (mm, mr)
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        cinfo = xal_obj_cinfo(cva_map, idx, obj)
        btbin = xal_obj_btbl(obj)
        btlen = al_len(btbin)
        ebin = al_at(obj, 14)
        elen = al_len(ebin)
        if (btlen > 0):
            r = xal_collect_ext_btbl_bin(btbin, 0, btlen, cinfo, sym_va, mm, mr)
            return xal_collect_ext_btbl_all(tail(iobjs), cva_map, sym_va, al_at(r, 0), al_at(r, 1))
        elif ((not al_truthy(al_at(obj, 2))) and (elen > 0)):
            r = xal_collect_ext_exp_obj(ebin, 0, elen, cinfo, sym_va, mm, mr)
            return xal_collect_ext_btbl_all(tail(iobjs), cva_map, sym_va, al_at(r, 0), al_at(r, 1))
        else:
            return xal_collect_ext_btbl_all(tail(iobjs), cva_map, sym_va, mm, mr)

# Resolve and emit one object's packed BTBL records on the slow path (when external symbol refs exist).
def xal_build_btbl_slow_bin(bin: str, pos: int, n: int, cinfo: XalIntpair, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> list[Any]:
    if (pos >= n):
        return [mm, mr, chunks]
    else:
        cdata_va = head(cinfo)
        cdata_len = tail(cinfo)
        return xal_binds(
            (clo_v(p1)(xal_read_btbl_va_or_sym(bin, pos, cdata_va, cdata_len, 16)))(
                cstr_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, 1)),
                (mm2(mr2, ch2))(xal_slow_row(0, clo_v, cstr_v, sym_va, mm, mr, chunks))
            ),
            xal_build_btbl_slow_bin(bin, p2, n, cinfo, sym_va, mm2, mr2, ch2)
        )

# Resolve and emit a legacy non-runtime object's EXPORT records as BTBL entries on the slow path.
def xal_build_btbl_slow_exp(bin: str, pos: int, n: int, cinfo: XalIntpair, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> list[Any]:
    if (pos >= n):
        return [mm, mr, chunks]
    else:
        cdata_va = head(cinfo)
        cdata_len = tail(cinfo)
        return xal_binds(
            (_fn(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_btbl_va_or_sym(bin, p2, cdata_va, cdata_len, 1))
            ),
            (
                lambda _chk:
                    (
                        lambda mm2, mr2, ch2:
                            xal_build_btbl_slow_exp(bin, al_wrap((p3 + 4)), n, cinfo, sym_va, mm2, mr2, ch2)
                    )(*(xal_slow_row(0, clo_v, cstr_v, sym_va, mm, mr, chunks)))
            )(xal_check_range(bin, p3, 4, "btbl slow fallback arity"))
        )

# Build the null-terminated BTBL section across all objects on the slow path when external BTBL symbol refs exist.
def xal_build_btbl_slow_all(iobjs: list[XalIdxobjpair], cva_map: XalIdxintmap, toffs_map: XalIdxintmap, is_a64: bool, obj_vlists, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> list[Any]:
    if (iobjs is None):
        return [("" if al_truthy(mr) else bytes_concat(reverse(cons(xal_zeros(24), chunks)))), mm, mr]
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        cinfo = xal_obj_cinfo(cva_map, idx, obj)
        btbin = xal_obj_btbl(obj)
        btlen = al_len(btbin)
        ebin = al_at(obj, 14)
        elen = al_len(ebin)
        r = (xal_build_btbl_slow_bin(btbin, 0, btlen, cinfo, sym_va, mm, mr, chunks) if (btlen > 0) else (xal_build_btbl_slow_exp(ebin, 0, elen, cinfo, sym_va, mm, mr, chunks) if ((not al_truthy(al_at(obj, 2))) and (elen > 0)) else [mm, mr, chunks]))
        mm1 = al_at(r, 0)
        mr1 = al_at(r, 1)
        ch1 = al_at(r, 2)
        bar_va = xal_obj_barrier_va(obj, idx, toffs_map, is_a64, obj_vlists)
        ch2 = (
            ch1
            if ((bar_va is None) or al_truthy(mr1))
            else cons(bytes_u64(bar_va), cons(bytes_u64(0), cons(bytes_u64(1), ch1)))
        )
        return xal_build_btbl_slow_all(tail(iobjs), cva_map, toffs_map, is_a64, obj_vlists, sym_va, mm1, mr1, ch2)

# Entrypoint for slow-path BTBL construction resolving external symbol references and appending per-object barriers.
def xal_build_btbl_slow(iobjs: list[XalIdxobjpair], cfg: list[Any], sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist):
    r = xal_build_btbl_slow_all(iobjs, al_at(cfg, 0), al_at(cfg, 1), al_at(cfg, 2), al_at(cfg, 3), sym_va, mm, mr, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2))

# Take at most the first k elements from a list (used to bound missing-symbol diagnostics).
def xal_take_n[A](xs: list[A], k: int, acc: list[A]) -> list[A]:
    if ((xs is None) or (k <= 0)):
        return reverse(acc)
    else:
        return xal_take_n(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))

# Format up to 20 unresolved symbol names (plus remaining count) into a link error message.
def xal_format_missing(miss_list: XalStrlist) -> str:
    tot = xal_list_len(miss_list)
    prev = string_join(xal_take_n(miss_list, 20, None), ", ")
    more = ((" (+" + str(al_wrap((tot - 20))) + " more)") if (tot > 20) else "")
    return bytes_concat(["Unresolved symbols (", str(tot), "): ", prev, more])

# Pass 2b: Per-object and split-slice relocation patching (local bit31 or packed external VA index)
# Resolve a local relocation from its section VA, or index the packed external VA table directly.
def xal_resolve_target(tc: int, base_vas: list[int], vas_bin: str):
    if (tc >= 2147483648):
        bva = al_at(base_vas, ((tc >> 29) & 3))
        if al_num_eq(bva, 0):
            return None
        else:
            return al_wrap((bva + (tc & 536870911)))
    elif (tc < (al_len(vas_bin) >> 3)):
        return bytes_u64_at(vas_bin, al_wrap((tc << 3)))
    else:
        raise RuntimeError("Relocation symbol index out of bounds")

# Apply sorted x86-64 PC-relative relocations. The bias translates object offsets into a job's text slice.
def xal_patch_text_loop(tbytes: str, tlim: int, pc_base: int, rel_bin: str, pos: int, rend: int, base_vas: list[int], vas_bin: str, bias: int, prev: int, chunks: XalStrlist, obj_id: str) -> list[Any]:
    if (pos >= rend):
        c2 = (cons(al_sub(tbytes, prev, tlim), chunks) if (prev < tlim) else chunks)
        return [bytes_concat(reverse(c2)), None]
    else:
        rel_off = al_wrap((bytes_u32_at(rel_bin, pos) - bias))
        end = al_wrap((rel_off + 4))
        if (end > tlim):
            return [None, ("Object " + obj_id + ": TEXT_REL32 offset out of range")]
        elif (rel_off < prev):
            return [None, ("Object " + obj_id + ": overlapping or unsorted TEXT_REL32")]
        else:
            tc = bytes_u32_at(rel_bin, al_wrap((pos + 4)))
            tva = xal_resolve_target(tc, base_vas, vas_bin)
            if (tva is None):
                return [None, ("Object " + obj_id + ": local relocation targets unallocated section")]
            else:
                rel = al_wrap((tva - al_wrap((pc_base + rel_off))))
                if ((rel < -2147483648) or (rel > 2147483647)):
                    return [None, ("Object " + obj_id + ": TEXT_REL32 overflow")]
                else:
                    c1 = (cons(al_sub(tbytes, prev, rel_off), chunks) if (rel_off > prev) else chunks)
                    c2 = cons(bytes_u32(rel), c1)
                    return xal_patch_text_loop(tbytes, tlim, pc_base, rel_bin, al_wrap((pos + 8)), rend, base_vas, vas_bin, bias, end, c2, obj_id)

# Apply sorted AArch64 relocations (CALL26/JUMP26 with veneers, ADRP+ADD ADR21, and ABS64) to a .text slice.
def xal_patch_text_a64_loop(tbytes: str, tlim: int, text_va: int, rel_bin: str, pos: int, rend: int, base_vas: list[int], vas_bin: str, veneer_map, thresh: int, bias: int, prev: int, chunks: XalStrlist, obj_id: str) -> list[Any]:
    if (pos >= rend):
        c2 = (cons(al_sub(tbytes, prev, tlim), chunks) if (prev < tlim) else chunks)
        return [bytes_concat(reverse(c2)), None]
    else:
        raw_off = bytes_u32_at(rel_bin, pos)
        kind = (raw_off >> 29)
        rel_off = al_wrap(((raw_off & 536870911) - bias))
        end = al_wrap((rel_off + (8 if (kind >= 2) else 4)))
        if (kind > 3):
            return [None, ("Object " + obj_id + ": unknown AArch64 relocation kind")]
        elif ((kind < 3) and (not al_num_eq(((raw_off & 536870911) & 3), 0))):
            return [None, ("Object " + obj_id + ": unaligned AArch64 text relocation")]
        elif (end > tlim):
            return [None, ("Object " + obj_id + ": AArch64 text relocation offset out of range")]
        elif (rel_off < prev):
            return [None, ("Object " + obj_id + ": overlapping or unsorted AArch64 text relocation")]
        else:
            tc = bytes_u32_at(rel_bin, al_wrap((pos + 4)))
            tva = xal_resolve_target(tc, base_vas, vas_bin)
            if (tva is None):
                return [None, ("Object " + obj_id + ": local relocation targets unallocated section")]
            else:
                pc = al_wrap((text_va + rel_off))
                c1 = (cons(al_sub(tbytes, prev, rel_off), chunks) if (rel_off > prev) else chunks)
                if (kind < 2):
                    raw_d = al_wrap((tva - pc))
                    use_v = xal_a64_outside_thresh(raw_d, thresh)
                    eff_tva = ((veneer_map.get(tva) if al_truthy(veneer_map) else None) if al_truthy(use_v) else tva)
                    if (eff_tva is None):
                        return [None, ("Object " + obj_id + ": missing AArch64 veneer for target")]
                    else:
                        delta = (al_wrap((eff_tva - pc)) if al_truthy(use_v) else raw_d)
                        if ((not al_num_eq((delta & 3), 0)) or (delta < -134217728) or (delta > 134217724)):
                            return [None, ("Object " + obj_id + ": AArch64 CALL26/JUMP26 overflow")]
                        else:
                            base_op = (2483027968 if al_num_eq(kind, 0) else 335544320)
                            word = (base_op | ((delta >> 2) & 67108863))
                            c2 = cons(bytes_u32(word), c1)
                            return xal_patch_text_a64_loop(tbytes, tlim, text_va, rel_bin, al_wrap((pos + 8)), rend, base_vas, vas_bin, veneer_map, thresh, bias, end, c2, obj_id)
                elif al_num_eq(kind, 2):
                    w0 = bytes_u32_at(tbytes, rel_off)
                    w1 = bytes_u32_at(tbytes, al_wrap((rel_off + 4)))
                    rd = (w0 & 31)
                    if (not (al_num_eq((w0 & 2667577344), 2415919104) and
                        al_num_eq((w1 & 4290772992), 2432696320) and
                        al_num_eq((w1 & 31), rd) and
                        al_num_eq(((w1 >> 5) & 31), rd) and
                        (not al_num_eq(rd, 31)))):
                        return [None, ("Object " + obj_id + ": invalid AArch64 ADR21 template or rd=31")]
                    else:
                        pdelta = al_wrap(((tva >> 12) - (pc >> 12)))
                        if ((pdelta < -1048576) or (pdelta > 1048575)):
                            return [None, ("Object " + obj_id + ": AArch64 ADR21 overflow")]
                        else:
                            immlo = (pdelta & 3)
                            immhi = ((pdelta >> 2) & 524287)
                            adrp_w = (2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | rd)))
                            lo12 = (tva & 4095)
                            add_w = (2432696320 | (al_wrap((lo12 << 10)) | (al_wrap((rd << 5)) | rd)))
                            c2 = cons((bytes_u32(adrp_w) + bytes_u32(add_w)), c1)
                            return xal_patch_text_a64_loop(tbytes, tlim, text_va, rel_bin, al_wrap((pos + 8)), rend, base_vas, vas_bin, veneer_map, thresh, bias, end, c2, obj_id)
                else:
                    c2 = cons(bytes_u64(tva), c1)
                    return xal_patch_text_a64_loop(tbytes, tlim, text_va, rel_bin, al_wrap((pos + 8)), rend, base_vas, vas_bin, veneer_map, thresh, bias, end, c2, obj_id)

# Apply sorted 64-bit absolute relocations (CDATA_REL64) to a .cdata buffer.
def xal_patch_cdata_loop(cbytes: str, clen: int, rel_bin: str, pos: int, rlen: int, base_vas: list[int], vas_bin: str, prev: int, chunks: XalStrlist, obj_id: str) -> list[Any]:
    if (pos >= rlen):
        c2 = (cons(al_sub(cbytes, prev, clen), chunks) if (prev < clen) else chunks)
        return [bytes_concat(reverse(c2)), None]
    else:
        rel_off = bytes_u32_at(rel_bin, pos)
        tc = bytes_u32_at(rel_bin, al_wrap((pos + 4)))
        if ((rel_off < 0) or (al_wrap((rel_off + 8)) > clen)):
            return [None, ("Object " + obj_id + ": CDATA_REL64 offset out of range")]
        elif (rel_off < prev):
            return [None, ("Object " + obj_id + ": overlapping or unsorted CDATA_REL64")]
        else:
            tva = xal_resolve_target(tc, base_vas, vas_bin)
            if (tva is None):
                return [None, ("Object " + obj_id + ": local relocation targets unallocated section")]
            else:
                c1 = (cons(al_sub(cbytes, prev, rel_off), chunks) if (rel_off > prev) else chunks)
                c2 = cons(bytes_u64(tva), c1)
                return xal_patch_cdata_loop(cbytes, clen, rel_bin, al_wrap((pos + 8)), rlen, base_vas, vas_bin, al_wrap((rel_off + 8)), c2, obj_id)

# Patch a job's private .text slice using object-relative relocation offsets and the original section bases.
def xal_patch_job_text(tb: str, tr: str, rstart: int, rend: int, bias: int, bvas: list[int], vas_bin: str, a64_cfg, oid: str) -> list[Any]:
    if al_num_eq(rstart, rend):
        return [tb, None]
    else:
        text_va = al_wrap((al_at(bvas, 0) + bias))
        tlim = al_len(tb)
        if al_truthy(a64_cfg):
            return xal_patch_text_a64_loop(tb, tlim, text_va, tr, rstart, rend, bvas, vas_bin, al_at(a64_cfg, 0), al_at(a64_cfg, 1), bias, 0, None, oid)
        else:
            return xal_patch_text_loop(tb, tlim, al_wrap((text_va + 4)), tr, rstart, rend, bvas, vas_bin, bias, 0, None, oid)

# Patch job vec (11 slots):
# kind=0 (whole obj): #(0 idx tb tr cb cr bvas vbin oid work-size a64-cfg)
# kind=1 (text slice): #(1 key tb tr (vec text-bias r0 r1) nil bvas vbin oid work-size a64-cfg)
# kind=2 (cdata only): #(2 key nil nil cb cr bvas vbin oid work-size a64-cfg)
# Execute one relocation-patching job (whole object, split .text slice, or .cdata-only) inside a temporary arena.
def xal_exec_patch_job(job: list[Any]) -> list[Any]:
    # with-arena
    kind = al_at(job, 0)
    key = al_at(job, 1)
    bvas = al_at(job, 6)
    vas_bin = al_at(job, 7)
    _vas_check = (None if al_num_eq((al_len(vas_bin) & 7), 0) else raise_err("Truncated u64 table"))
    oid = al_at(job, 8)
    a64_cfg = al_vec_get_or(job, 10, None)
    if al_num_eq(kind, 0):
        tb = al_at(job, 2)
        tr = al_at(job, 3)
        cb = al_at(job, 4)
        cr = al_at(job, 5)
        pt_res = xal_patch_job_text(tb, tr, 0, al_len(tr), 0, bvas, vas_bin, a64_cfg, oid)
        if al_truthy(al_at(pt_res, 1)):
            return [sym("err"), key, al_at(pt_res, 1)]
        else:
            pc_res = (
                [cb, None]
                if al_num_eq(al_len(cr), 0)
                else xal_patch_cdata_loop(cb, al_len(cb), cr, 0, al_len(cr), bvas, vas_bin, 0, None, oid)
            )
            if al_truthy(al_at(pc_res, 1)):
                return [sym("err"), key, al_at(pc_res, 1)]
            else:
                return [sym("ok"), key, cons(al_at(pt_res, 0), al_at(pc_res, 0))]
    elif al_num_eq(kind, 1):
        tb = al_at(job, 2)
        tr = al_at(job, 3)
        rng = al_at(job, 4)
        pt_res = xal_patch_job_text(tb, tr, al_at(rng, 1), al_at(rng, 2), al_at(rng, 0), bvas, vas_bin, a64_cfg, oid)
        if al_truthy(al_at(pt_res, 1)):
            return [sym("err"), key, al_at(pt_res, 1)]
        else:
            return [sym("ok"), key, al_at(pt_res, 0)]
    else:
        cb = al_at(job, 4)
        cr = al_at(job, 5)
        pc_res = xal_patch_cdata_loop(cb, al_len(cb), cr, 0, al_len(cr), bvas, vas_bin, 0, None, oid)
        if al_truthy(al_at(pc_res, 1)):
            return [sym("err"), key, al_at(pc_res, 1)]
        else:
            return [sym("ok"), key, al_at(pc_res, 0)]

# Actor worker loop receiving relocation patch jobs and returning tagged patched byte chunks until nil shutdown.
# !caps: !actors
def xal_patch_worker_loop(parent: Pid):
    cont = (
        lambda __xar_m:
            (
                None
                if (__xar_m is None)
                else (lambda job: (send(parent, cons(self(), xal_exec_patch_job(job))), True)[-1])(__xar_m)
            )
    )(recv())
    if al_truthy(cont):
        return xal_patch_worker_loop(parent)
    else:
        return None

# Coordinator loop collecting parallel relocation patch results and draining workers cleanly on completion or error.
# !caps: !actors
def xal_patch_pool_loop(rem_jobs: XalVeclist, pending: int, pmap: dict[int, Any], first_err):
    if (pending <= 0):
        return (pmap, first_err)
    else:
        wrap = recv()
        wpid = head(wrap)
        res = tail(wrap)
        tag = al_at(res, 0)
        key = al_at(res, 1)
        npmap = (map_put(pmap, key, al_at(res, 2)) if al_eq(tag, sym("ok")) else pmap)
        nerr = (al_at(res, 2) if (al_eq(tag, sym("err")) and (first_err is None)) else first_err)
        if ((rem_jobs is None) or al_truthy(nerr)):
            send(wpid, None)
            return xal_patch_pool_loop(rem_jobs, al_wrap((pending - 1)), npmap, nerr)
        else:
            send(wpid, head(rem_jobs))
            return xal_patch_pool_loop(tail(rem_jobs), pending, npmap, nerr)

# Run relocation patch jobs sequentially when workers <= 1 or only one job exists.
def xal_patch_seq_loop(jobs: XalVeclist, pmap: dict[int, Any]):
    if (jobs is None):
        return (pmap, None)
    else:
        res = xal_exec_patch_job(head(jobs))
        if al_eq(al_at(res, 0), sym("err")):
            return (None, al_at(res, 2))
        else:
            return xal_patch_seq_loop(tail(jobs), map_put(pmap, al_at(res, 1), al_at(res, 2)))

# Spawn n actor workers for parallel relocation patching.
# !caps: !actors
def xal_spawn_patch_workers(parent: Pid, n: int, acc: list[Pid]) -> list[Pid]:
    if (n <= 0):
        return acc
    else:
        return xal_spawn_patch_workers(parent, al_wrap((n - 1)), cons(spawn(xal_patch_worker_loop, [parent]), acc))

# Sum relocation work bytes across patch jobs to avoid actor-spawn overhead on small links.
def xal_sum_patch_work(jobs: XalVeclist, acc: int) -> int:
    if (jobs is None):
        return acc
    else:
        return xal_sum_patch_work(tail(jobs), al_wrap((acc + al_at(head(jobs), 9))))

# Execute relocation patch jobs sequentially for small links (<256 KiB reloc work) or across a work-stealing LPT actor pool.
# !caps: !actors
def xal_run_patch_jobs(jobs: XalVeclist, workers: int):
    if (jobs is None):
        return ({}, None)
    elif ((workers <= 1) or (tail(jobs) is None) or (xal_sum_patch_work(jobs, 0) < 262144)):
        return xal_patch_seq_loop(jobs, {})
    else:
        sorted = xal_sort_vdesc(jobs, 9)
        nw = xal_min2(workers, xal_list_len(sorted))
        pids = xal_spawn_patch_workers(self(), nw, None)
        rem, pend = xal_dispatch_init(pids, sorted, 0)
        return xal_patch_pool_loop(rem, pend, {}, None)

# Split huge .text (>= 32KB rel32 = 4096 relocs) into 4 parallel slices across workers!
def xal_build_patch_jobs(iobjs: list[XalIdxobjpair], toffs_map: XalIdxintmap, gva_map: XalIdxintmap, mva_map: XalIdxintmap, cva_map: XalIdxintmap, vas_map: XalIdxstrmap, workers: int, a64_cfg, acc: XalVeclist) -> XalVeclist:
    if (iobjs is None):
        return reverse(acc)
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        tr = al_at(obj, 11)
        cr = al_at(obj, 12)
        trlen = al_len(tr)
        crlen = al_len(cr)
        work = al_wrap((trlen + crlen))
        if al_num_eq(work, 0):
            return xal_build_patch_jobs(tail(iobjs), toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, acc)
        else:
            bvas = [al_wrap((4194304 + toffs_map.get(idx))), gva_map.get(idx), mva_map.get(idx), cva_map.get(idx)]
            tb = al_at(obj, 3)
            cb = al_at(obj, 6)
            vbin = vas_map.get(idx)
            oid = al_at(obj, 0)
            basek = al_wrap((idx << 3))
            job_a64 = ([(al_at(a64_cfg, 0)).get(idx), al_at(a64_cfg, 1)] if al_truthy(a64_cfg) else None)
            if ((workers > 1) and (trlen >= 32768)):
                tlen = al_len(tb)
                q1 = ((trlen >> 2) & -8)
                q2 = ((trlen >> 1) & -8)
                q3 = (al_wrap((q2 + q1)) & -8)
                r1 = xal_read_u32_at(tr, q1)
                r2 = xal_read_u32_at(tr, q2)
                r3 = xal_read_u32_at(tr, q3)
                o1 = ((r1 & 536870911) if al_truthy(a64_cfg) else r1)
                o2 = ((r2 & 536870911) if al_truthy(a64_cfg) else r2)
                o3 = ((r3 & 536870911) if al_truthy(a64_cfg) else r3)
                if ((o1 <= o2) and (o2 <= o3) and (o3 <= tlen)):
                    j0 = [
                        1,
                        al_wrap((basek + 1)),
                        al_sub(tb, 0, o1),
                        al_sub(tr, 0, q1),
                        [0, 0, q1],
                        None,
                        bvas,
                        vbin,
                        oid,
                        q1,
                        job_a64
                    ]
                    j1 = [
                        1,
                        al_wrap((basek + 2)),
                        al_sub(tb, o1, o2),
                        al_sub(tr, q1, q2),
                        [o1, 0, al_wrap((q2 - q1))],
                        None,
                        bvas,
                        vbin,
                        oid,
                        al_wrap((q2 - q1)),
                        job_a64
                    ]
                    j2 = [
                        1,
                        al_wrap((basek + 3)),
                        al_sub(tb, o2, o3),
                        al_sub(tr, q2, q3),
                        [o2, 0, al_wrap((q3 - q2))],
                        None,
                        bvas,
                        vbin,
                        oid,
                        al_wrap((q3 - q2)),
                        job_a64
                    ]
                    j3 = [
                        1,
                        al_wrap((basek + 4)),
                        al_sub(tb, o3, tlen),
                        al_sub(tr, q3, trlen),
                        [o3, 0, al_wrap((trlen - q3))],
                        None,
                        bvas,
                        vbin,
                        oid,
                        al_wrap((trlen - q3)),
                        job_a64
                    ]
                    a1 = cons(j3, cons(j2, cons(j1, cons(j0, acc))))
                    a2 = (
                        cons([2, al_wrap((basek + 5)), None, None, cb, cr, bvas, vbin, oid, crlen, job_a64], a1)
                        if (crlen > 0)
                        else a1
                    )
                    return xal_build_patch_jobs(tail(iobjs), toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, a2)
                else:
                    job = [0, basek, tb, tr, cb, cr, bvas, vbin, oid, work, job_a64]
                    return xal_build_patch_jobs(tail(iobjs), toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, cons(job, acc))
            else:
                job = [0, basek, tb, tr, cb, cr, bvas, vbin, oid, work, job_a64]
                return xal_build_patch_jobs(tail(iobjs), toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, cons(job, acc))

# Final chunk assembly helpers (only ~250 whole-section chunks!)
# Assemble aligned patched .text buffers (reassembling 4-way split slices) and AArch64 veneer islands in order.
def xal_emit_texts_patched(iobjs: list[XalIdxobjpair], toffs_map: XalIdxintmap, cur_off: int, pmap: dict[int, Any], is_a64: bool, obj_vlists, chunks: XalStrlist):
    if (iobjs is None):
        return (cur_off, chunks)
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        obj_off = toffs_map.get(idx)
        pad = al_wrap((obj_off - cur_off))
        c0 = (
            cons((xal_a64_nops(pad) if al_truthy(is_a64) else xal_nops(pad)), chunks)
            if (pad > 0)
            else chunks
        )
        basek = al_wrap((idx << 3))
        s0 = pmap.get(al_wrap((basek + 1)))
        tlen = al_len(al_at(obj, 3))
        c1 = (
            (
                lambda s1, s2, s3:
                    cons(s3, cons(s2, cons(s1, cons(s0, c0))))
            )(pmap.get(al_wrap((basek + 2))), pmap.get(al_wrap((basek + 3))), pmap.get(al_wrap((basek + 4))))
            if al_truthy(s0)
            else (
                lambda pr:
                    (
                        lambda tb:
                            (cons(tb, c0) if (tlen > 0) else c0)
                    )((head(pr) if al_truthy(pr) else al_at(obj, 3)))
            )(pmap.get(basek))
        )
        end_off = al_wrap((obj_off + tlen))
        vlist = ((obj_vlists.get(idx) if al_truthy(obj_vlists) else None) if al_truthy(is_a64) else None)
        if al_truthy(vlist):
            toff_v, c2 = xal_emit_a64_veneers(vlist, end_off, c1)
            return xal_emit_texts_patched(tail(iobjs), toffs_map, toff_v, pmap, is_a64, obj_vlists, c2)
        else:
            return xal_emit_texts_patched(tail(iobjs), toffs_map, end_off, pmap, is_a64, obj_vlists, c1)

# Emit x86-64 relative CALL instructions for each unit init routine followed by leave/ret in xa_init_program.
def xal_emit_init_calls(init_syms: XalStrlist, cur_off: int, sym_va: XalIntmap, chunks: XalStrlist):
    if (init_syms is None):
        return (al_wrap((cur_off + 2)), cons(xal_bytes_of([201, 195]), chunks), None)
    else:
        isym = head(init_syms)
        tva = sym_va.get(isym)
        rel = al_wrap((tva - al_wrap((4194304 + al_wrap((cur_off + 5))))))
        if ((rel < -2147483648) or (rel > 2147483647)):
            return (0, None, ("xa_init_program TEXT_REL32 overflow for " + isym))
        else:
            return xal_emit_init_calls(tail(init_syms), al_wrap((cur_off + 5)), sym_va, cons(bytes_u32(rel), cons(bytes_byte(232), chunks)))

# Emit AArch64 BL calls (via veneers when out of range) for each unit init routine plus epilogue in xa_init_program.
def xal_emit_init_calls_a64(init_syms: XalStrlist, cur_off: int, sym_va: XalIntmap, veneer_map, veneer_thresh: int, chunks: XalStrlist):
    if (init_syms is None):
        c1 = cons(bytes_u32(3596551104), cons(bytes_u32(2831252477), cons(bytes_u32(2432697279), chunks)))
        return (al_wrap((cur_off + 12)), c1, None)
    else:
        isym = head(init_syms)
        tva = sym_va.get(isym)
        pc = al_wrap((4194304 + cur_off))
        raw_d = al_wrap((tva - pc))
        abs_d = (al_wrap((0 - raw_d)) if (raw_d < 0) else raw_d)
        use_v = al_bool((abs_d >= veneer_thresh))
        eff_tva = ((veneer_map.get(tva) if al_truthy(veneer_map) else None) if al_truthy(use_v) else tva)
        if (eff_tva is None):
            return (0, None, ("xa_init_program AArch64 veneer missing for " + isym))
        else:
            delta = al_wrap((eff_tva - pc))
            if ((not al_num_eq((delta & 3), 0)) or (delta < -134217728) or (delta > 134217724)):
                return (0, None, ("xa_init_program AArch64 CALL26 overflow for " + isym))
            else:
                word = (2483027968 | ((delta >> 2) & 67108863))
                return xal_emit_init_calls_a64(tail(init_syms), al_wrap((cur_off + 4)), sym_va, veneer_map, veneer_thresh, cons(bytes_u32(word), chunks))

# Emit 16-byte AArch64 x16 absolute-branch veneer trampolines (movz/movk/movk/br x16) for each target VA.
def xal_emit_a64_veneers(tvas: XalIntlist, cur_off: int, chunks: XalStrlist):
    if (tvas is None):
        return (cur_off, chunks)
    else:
        tva = head(tvas)
        w0 = (3531603984 | al_wrap(((tva & 65535) << 5)))
        w1 = (4070572048 | al_wrap((((tva >> 16) & 65535) << 5)))
        w2 = (4072669200 | al_wrap((((tva >> 32) & 65535) << 5)))
        w3 = 3592356352
        c1 = cons(bytes_u32(w3), cons(bytes_u32(w2), cons(bytes_u32(w1), cons(bytes_u32(w0), chunks))))
        return xal_emit_a64_veneers(tail(tvas), al_wrap((cur_off + 16)), c1)

# Assemble 8-byte-aligned patched .cdata sections into the ELF data segment chunk list.
def xal_emit_cdatas_patched(iobjs: list[XalIdxobjpair], cur_dlen: int, pmap: dict[int, Any], chunks: XalStrlist):
    if (iobjs is None):
        return (cur_dlen, chunks)
    else:
        pair = head(iobjs)
        idx = head(pair)
        obj = tail(pair)
        basek = al_wrap((idx << 3))
        c_only = pmap.get(al_wrap((basek + 5)))
        pr = (None if al_truthy(c_only) else pmap.get(basek))
        cb = (c_only if al_truthy(c_only) else (tail(pr) if al_truthy(pr) else al_at(obj, 6)))
        clen = al_len(cb)
        cdefs = al_at(obj, 10)
        crels = al_at(obj, 12)
        xdefs = al_at(obj, 15)
        if (al_num_eq(clen, 0) and
            al_num_eq(al_len(cdefs), 0) and
            al_num_eq(al_len(xdefs), 0) and
            al_num_eq(al_len(crels), 0)):
            return xal_emit_cdatas_patched(tail(iobjs), cur_dlen, pmap, chunks)
        else:
            pad = xal_align_pad(cur_dlen, 8)
            c0 = (cons(xal_zeros(pad), chunks) if (pad > 0) else chunks)
            c1 = (cons(cb, c0) if (clen > 0) else c0)
            return xal_emit_cdatas_patched(tail(iobjs), al_wrap((cur_dlen + al_wrap((pad + clen)))), pmap, c1)

# Assemble 8-byte-aligned .gdata or .mdata sections into the ELF data segment chunk list.
def xal_emit_gmdatas(iobjs: list[XalIdxobjpair], byte_slot: int, def_slot: int, cur_dlen: int, chunks: XalStrlist):
    if (iobjs is None):
        return (cur_dlen, chunks)
    else:
        obj = tail(head(iobjs))
        b = al_at(obj, byte_slot)
        blen = al_len(b)
        defs = al_at(obj, def_slot)
        if (al_num_eq(blen, 0) and al_num_eq(al_len(defs), 0)):
            return xal_emit_gmdatas(tail(iobjs), byte_slot, def_slot, cur_dlen, chunks)
        else:
            pad = xal_align_pad(cur_dlen, 8)
            c0 = (cons(xal_zeros(pad), chunks) if (pad > 0) else chunks)
            c1 = (cons(b, c0) if (blen > 0) else c0)
            return xal_emit_gmdatas(tail(iobjs), byte_slot, def_slot, al_wrap((cur_dlen + al_wrap((pad + blen)))), c1)

# Sum total packed 8-byte relocation entries across all objects for link statistics.
def xal_count_rels_loop(objs: XalVeclist, slot: int, acc: int) -> int:
    if (objs is None):
        return acc
    else:
        return xal_count_rels_loop(tail(objs), slot, al_wrap((acc + (al_len(al_at(head(objs), slot)) >> 3))))

# Unpack one object's UNIQ_EXPORT or CAP_EXPORT binary table into a global fn -> (owner-idx . mask) map.
def xal_collect_all_uexp_bin(bin: str, pos: int, n: int, oi: int, mp: XalUniqownermaskmap) -> XalUniqownermaskmap:
    if (pos >= n):
        return mp
    else:
        nm, p1 = xal_read_str_at(bin, pos)
        um = xal_read_u64_at(bin, p1)
        return xal_collect_all_uexp_bin(bin, al_wrap((p1 + 8)), n, oi, map_put(mp, nm, cons(oi, um)))

# Collect all exported !unique parameter bitmasks across all linked objects.
def xal_collect_all_uexp(iobjs: list[XalIdxobjpair], mp: XalUniqownermaskmap) -> XalUniqownermaskmap:
    if (iobjs is None):
        return mp
    else:
        pair = head(iobjs)
        oi = head(pair)
        ue = al_at(tail(pair), 16)
        ulen = al_len(ue)
        return xal_collect_all_uexp(tail(iobjs), (mp if al_num_eq(ulen, 0) else xal_collect_all_uexp_bin(ue, 0, ulen, oi, mp)))

# Return the base name without a trailing '$u' unchecked-entry suffix, or nil if absent.
def xal_opt_strip_u(s: str):
    n = al_len(s)
    if ((n >= 3) and al_truthy(string_eq_at(s, al_wrap((n - 2)), "$u"))):
        return al_sub(s, 0, al_wrap((n - 2)))
    else:
        return None

# Classify a relocation symbol as #(kind raw stripped-or-nil); closures never strip '$u' so '*$u' names cannot evade checks.
def xal_parse_rel_sym(sym_2: str):
    n = al_len(sym_2)
    if ((n >= 5) and al_truthy(string_eq_at(sym_2, 0, "xfn:"))):
        raw = string_downcase(al_sub(sym_2, 4, n))
        return [sym("fn"), raw, xal_opt_strip_u(raw)]
    elif ((n >= 7) and al_truthy(string_eq_at(sym_2, 0, "xa_fn_"))):
        raw = string_downcase(al_sub(sym_2, 6, n))
        return [sym("fn"), raw, xal_opt_strip_u(raw)]
    elif ((n >= 6) and al_truthy(string_eq_at(sym_2, 0, "xclo:"))):
        return [sym("clo"), string_downcase(al_sub(sym_2, 5, n)), None]
    elif ((n >= 8) and al_truthy(string_eq_at(sym_2, 0, "xa_clo_"))):
        return [sym("clo"), string_downcase(al_sub(sym_2, 7, n)), None]
    else:
        return None

# Verify one candidate function name against global UNIQ_EXPORT masks and the caller's UNIQ_CHECKED set.
def xal_check_one_uniq(kind: str, fn: str, oi: int, obj_uchk: XalIntmap, all_uexp: XalOwnermaskmap, own_uexp: XalIntmap):
    exp = all_uexp.get(fn)
    if (exp is None):
        return None
    elif ((string_find(fn, "__xat_", 0) >= 0) and (fn in own_uexp) and (not al_eq(kind, sym("clo")))):
        return None
    elif al_eq(kind, sym("clo")):
        return ("Link error: !unique function " + fn + " cannot escape as closure across .xao2")
    elif (not al_num_eq(head(exp), oi)):
        want = tail(exp)
        got = obj_uchk.get(fn)
        if (al_truthy(got) and al_num_eq(got, want)):
            return None
        else:
            return ("Link error: cross-unit !unique contract mismatch for " + fn)
    else:
        return None

# Enforce that no !unique function escapes as a cross-unit closure and that every cross-unit caller matches UNIQ_EXPORT.
def xal_check_obj_uniq_rels(rbin: str, pos: int, n: int, oi: int, obj_uchk: XalIntmap, all_uexp: XalOwnermaskmap, own_uexp: XalIntmap):
    if (pos >= n):
        return None
    else:
        sym_2, npos = xal_read_str_at(rbin, pos)
        parsed = xal_parse_rel_sym(sym_2)
        if (parsed is None):
            return xal_check_obj_uniq_rels(rbin, npos, n, oi, obj_uchk, all_uexp, own_uexp)
        else:
            kind = al_at(parsed, 0)
            raw = al_at(parsed, 1)
            alt = al_at(parsed, 2)
            e1 = xal_check_one_uniq(kind, raw, oi, obj_uchk, all_uexp, own_uexp)
            if al_truthy(e1):
                return e1
            else:
                e2 = (xal_check_one_uniq(kind, alt, oi, obj_uchk, all_uexp, own_uexp) if al_truthy(alt) else None)
                if al_truthy(e2):
                    return e2
                else:
                    return xal_check_obj_uniq_rels(rbin, npos, n, oi, obj_uchk, all_uexp, own_uexp)

# Full XIF1 `abi-entry` link check (worker alias owners and the shape of every relocation against one), owned by the
# W13-C shard xa-xao-abi-entry-verify-links; returns the first diagnostic or nil.
def xal_verify_abi_rels(iobjs: list[XalIdxobjpair], is_a64: bool):
    return xa_xao_abi_entry_verify_links(iobjs, is_a64)

# Verify !unique contract consistency for every object's external relocations.
def xal_verify_uniq_links_loop(iobjs: list[XalIdxobjpair], all_uexp: XalOwnermaskmap):
    if (iobjs is None):
        return None
    else:
        pair = head(iobjs)
        oi = head(pair)
        obj = tail(pair)
        rbin = al_at(obj, 13)
        rlen = al_len(rbin)
        if al_num_eq(rlen, 0):
            return xal_verify_uniq_links_loop(tail(iobjs), all_uexp)
        else:
            obj_uchk = xal_unpack_u64_map(al_at(obj, 17))
            err = xal_check_obj_uniq_rels(rbin, 0, rlen, oi, obj_uchk, all_uexp, xal_unpack_u64_map(al_at(obj, 16)))
            if al_truthy(err):
                return err
            else:
                return xal_verify_uniq_links_loop(tail(iobjs), all_uexp)

# Run cross-unit !unique contract and non-escaping closure verification across all linked XaoObjects.
def xal_verify_uniq_links(iobjs: list[XalIdxobjpair]):
    # with-arena
    all_uexp = xal_collect_all_uexp(iobjs, {})
    if al_num_eq(al_len(all_uexp), 0):
        return None
    else:
        return xal_verify_uniq_links_loop(iobjs, all_uexp)

# Aggregate all CAP_EXPORT masks plus global EFF_ESCAPE and PURE_IND_CALL flags across all linked objects.
def xal_collect_cap_info(iobjs: list[XalIdxobjpair], all_cexp: XalUniqownermaskmap, any_ee: bool, any_pic: bool) -> list[Any]:
    if (iobjs is None):
        return [all_cexp, any_ee, any_pic]
    else:
        pair = head(iobjs)
        oi = head(pair)
        obj = tail(pair)
        ce = al_at(obj, 18)
        clen = al_len(ce)
        nce: XalUniqownermaskmap = (all_cexp if al_num_eq(clen, 0) else xal_collect_all_uexp_bin(ce, 0, clen, oi, all_cexp))
        nee = (any_ee if al_truthy(any_ee) else al_at(obj, 20))
        npic = (any_pic if al_truthy(any_pic) else al_at(obj, 21))
        return xal_collect_cap_info(tail(iobjs), nce, nee, npic)

# Verify one external call or closure reference against the global CAP_EXPORT masks. A cross-unit reference must
# carry the target's exact mask in CAP_CHECKED (the unit was compiled against it, so the effect was charged), and a
# CAP_CHECKED word built from undefined bits fails closed before any ownership test. Whether a closure escapes is
# the compiler's per-unit decision, exported as EFF_ESCAPE for the global EFF_ESCAPE/PURE_IND_CALL rule: a closure
# passed to a typed-effect `(fn ... eff)` parameter or used as a `spawn` target is charged to its caller like a
# direct call (the callee flags any escape of it), so it needs neither EFF_ESCAPE nor !dyn, exactly as in a
# whole-program build. An effectful closure taken without a CAP_CHECKED entry or EFF_ESCAPE flag is an unaccounted
# escape and fails closed.
def xal_check_one_cap(kind: str, fn: str, oi: int, obj_ee: bool, obj_cchk: XalIntmap, all_cexp: XalOwnermaskmap, own_cexp: XalIntmap):
    exp = all_cexp.get(fn)
    raw = obj_cchk.get(fn)
    if ((not (raw is None)) and (not al_truthy(xal_cchk_mask_valid_p(raw)))):
        return ("Link error: invalid CAP_CHECKED mask for " + fn)
    elif ((exp is None) or al_num_eq(head(exp), oi)):
        return None
    elif ((string_find(fn, "__xat_", 0) >= 0) and (fn in own_cexp)):
        return None
    else:
        cmask = tail(exp)
        got = (None if (raw is None) else (raw & 65535))
        if al_equal(got, cmask):
            return None
        elif (al_eq(kind, sym("clo")) and (got is None) and (not al_truthy(obj_ee)) and (cmask > 0)):
            return ("Link error: effectful function " + fn + " cannot escape as closure across .xao2 without !dyn")
        else:
            return ("Link error: cross-unit capability mismatch for " + fn)

# Verify cross-unit capability masks and reject effectful closure escapes without !dyn.
def xal_check_obj_cap_rels(rbin: str, pos: int, n: int, oi: int, obj_ee: bool, obj_cchk: XalIntmap, all_cexp: XalOwnermaskmap, own_cexp: XalIntmap):
    if (pos >= n):
        return None
    else:
        sym_2, npos = xal_read_str_at(rbin, pos)
        parsed = xal_parse_rel_sym(sym_2)
        if (parsed is None):
            return xal_check_obj_cap_rels(rbin, npos, n, oi, obj_ee, obj_cchk, all_cexp, own_cexp)
        else:
            kind = al_at(parsed, 0)
            raw = al_at(parsed, 1)
            alt = al_at(parsed, 2)
            e1 = xal_check_one_cap(kind, raw, oi, obj_ee, obj_cchk, all_cexp, own_cexp)
            if al_truthy(e1):
                return e1
            else:
                e2 = (
                    xal_check_one_cap(kind, alt, oi, obj_ee, obj_cchk, all_cexp, own_cexp)
                    if al_truthy(alt)
                    else None
                )
                if al_truthy(e2):
                    return e2
                else:
                    return xal_check_obj_cap_rels(rbin, npos, n, oi, obj_ee, obj_cchk, all_cexp, own_cexp)

# Verify capability contract consistency for every object's external relocations.
def xal_verify_cap_links_loop(iobjs: list[XalIdxobjpair], all_cexp: XalOwnermaskmap):
    if (iobjs is None):
        return None
    else:
        pair = head(iobjs)
        oi = head(pair)
        obj = tail(pair)
        rbin = al_at(obj, 13)
        rlen = al_len(rbin)
        if al_num_eq(rlen, 0):
            return xal_verify_cap_links_loop(tail(iobjs), all_cexp)
        else:
            obj_ee = al_at(obj, 20)
            obj_cchk = xal_unpack_u64_map(al_at(obj, 19))
            err = xal_check_obj_cap_rels(rbin, 0, rlen, oi, obj_ee, obj_cchk, all_cexp, xal_unpack_u64_map(al_at(obj, 18)))
            if al_truthy(err):
                return err
            else:
                return xal_verify_cap_links_loop(tail(iobjs), all_cexp)

# Enforce cross-unit static capability safety, rejecting pure dynamic closure calls combined with escaping effectful closures.
def xal_verify_cap_links(iobjs: list[XalIdxobjpair]):
    # with-arena
    info = xal_collect_cap_info(iobjs, {}, None, None)
    all_cexp = al_at(info, 0)
    any_ee = al_at(info, 1)
    any_pic = al_at(info, 2)
    if (al_truthy(any_ee) and al_truthy(any_pic)):
        return "Link error: cannot link pure dynamic closure call with escaping effectful closure"
    elif al_num_eq(al_len(all_cexp), 0):
        return None
    else:
        return xal_verify_cap_links_loop(iobjs, all_cexp)

# Main Linker Entry: returns (values stats-vec err-or-nil)
# stats-vec: #(out-elf elf-bytes code-bytes data-bytes bss-bytes symbols exports rel32 rel64)
# Link XaoObjects into an ELF64 executable using explicit veneer threshold and optional preflight output staging info.
# !caps: (!fs !exec !actors !try)
def xal_link_xao_objects_with_thresh_staged(objs: XalVeclist, out_elf: str, bss_size: int, workers: int, veneer_thresh: int, stage_info):
    if (objs is None):
        return (None, "Cannot link empty object list")
    elif ((bss_size < 0) or (bss_size > 268435456)):
        return (None, "Invalid bss-size (must be 0..268435456)")
    elif ((workers < 0) or (workers > 64)):
        return (None, "Invalid workers (must be 0..64)")
    else:
        return xal_let_chain(
            None,
            (bind_ok(is_a64(arch_err), xal_detect_arch(objs)))(
                iobjs(xal_idx_list(objs, 0, None)),
                fail_if(
                    al_or(
                        xal_check_dup_syms(iobjs),
                        lambda: al_or(
                            xal_verify_uniq_links(iobjs),
                            lambda: al_or(
                                xal_verify_abi_rels(iobjs, is_a64),
                                lambda: al_or(xal_verify_borrow_links(iobjs), lambda: xal_verify_cap_links(iobjs))
                            )
                        )
                    )
                ),
                tlay(xal_p1_layout_text(iobjs, is_a64, veneer_thresh)),
                fail_if(al_at(tlay, 12)),
                toffs_map(al_at(tlay, 0)),
                init_syms(al_at(tlay, 1)),
                init_off(al_at(tlay, 2)),
                sym_va1(al_at(tlay, 4)),
                rt_iobjs(al_at(tlay, 5)),
                nonrt_iobjs(al_at(tlay, 6)),
                obj_vmaps(al_at(tlay, 7)),
                obj_vlists(al_at(tlay, 8)),
                init_vmap(al_at(tlay, 9)),
                init_vlist(al_at(tlay, 10)),
                codeend(al_at(tlay, 11)),
                dataoff(((al_wrap((codeend + 65535)) & -65536) if al_truthy(is_a64) else xal_page_align_4096(codeend))),
                datavaddr(al_wrap((4194304 + dataoff))),
                a64_cfg(([obj_vmaps, veneer_thresh] if al_truthy(is_a64) else None)),
                bind_ok(d1(sym_va2, cva_map1, err2), xal_p1_cdata(rt_iobjs, 0, datavaddr, sym_va1, {})),
                d1a(al_wrap((d1 + xal_align_pad(d1, 8)))),
                const_start_va(al_wrap((datavaddr + d1a))),
                sv2b(map_put(map_put(sym_va2, "xa_user_globals_start", const_start_va), "xa_const_globals_start", const_start_va)),
                bind_ok(
                    d2(sym_va3, gva_map, err3),
                    xal_p1_gmdata_start(iobjs, [4, 8, "GDATA_DEF"], d1a, datavaddr, sv2b)
                ),
                d2a(al_wrap((d2 + xal_align_pad(d2, 8)))),
                const_end_va(al_wrap((datavaddr + d2a))),
                sv3b(map_put(map_put(sym_va3, "xa_const_globals_end", const_end_va), "xa_mut_globals_start", const_end_va)),
                bind_ok(
                    d3(sym_va4, mva_map, err4),
                    xal_p1_gmdata_start(iobjs, [5, 9, "MDATA_DEF"], d2a, datavaddr, sv3b)
                ),
                d3a(al_wrap((d3 + xal_align_pad(d3, 8)))),
                mut_end_va(al_wrap((datavaddr + d3a))),
                sv4b(map_put(map_put(sym_va4, "xa_mut_globals_end", mut_end_va), "xa_user_globals_end", mut_end_va)),
                bind_ok(d4(sym_va5, cva_map, err5), xal_p1_cdata(nonrt_iobjs, d3a, datavaddr, sv4b, cva_map1)),
                (
                    lambda n_btbl, has_bt_ext, fast_bt_bytes:
                        None
                )(*(xal_collect_btbl_fast(iobjs, cva_map, toffs_map, is_a64, obj_vlists))),
                has_btbl(al_bool((n_btbl > 0))),
                (
                    lambda n_exps, dups, has_ext, fast_exp_bytes:
                        None
                )(*(xal_collect_exps_fast(iobjs, cva_map, has_btbl))),
                d4a(al_wrap((d4 + xal_align_pad(d4, 8)))),
                sv5b(map_put(sym_va5, "xa_exports_table", al_wrap((datavaddr + d4a)))),
                exp_tbl_bytes(al_wrap((al_wrap((al_wrap((n_exps + 1)) * 24)) + (al_wrap((al_wrap((n_btbl + 1)) * 24)) if al_truthy(has_btbl) else 0)))),
                d5(al_wrap((d4a + exp_tbl_bytes))),
                d5a(al_wrap((d5 + xal_align_pad(d5, 8)))),
                need_prof(al_bool((not al_truthy(sv5b.get("xa_prof_table"))))),
                sv5c((map_put(sv5b, "xa_prof_table", al_wrap((datavaddr + d5a))) if al_truthy(need_prof) else sv5b)),
                datasz((al_wrap((d5a + 8)) if al_truthy(need_prof) else d5a)),
                bsspad(xal_align_pad(datasz, 8)),
                sym_va0(map_put(sv5c, "xa_bss_base", al_wrap((datavaddr + al_wrap((datasz + bsspad)))))),
                dmemsz(al_wrap((datasz + al_wrap((bsspad + bss_size))))),
                start_va(sym_va0.get("_start")),
                fail_when(al_bool((start_va is None)), "Missing entry symbol '_start'"),
                (lambda vas_map0, mm1, mr1, miss_iobjs: None)(*(xal_resolve_all_objs(iobjs, sym_va0))),
                (
                    lambda mm1e0, mr1e0:
                        None
                )(*((
                        xal_collect_ext_exp_all(iobjs, cva_map, sym_va0, mm1, mr1)
                        if al_truthy(has_ext)
                        else (mm1, mr1)
                    ))),
                (
                    lambda mm1e, mr1e:
                        None
                )(*((
                        xal_collect_ext_btbl_all(iobjs, cva_map, sym_va0, mm1e0, mr1e0)
                        if al_truthy(has_bt_ext)
                        else (mm1e0, mr1e0)
                    ))),
                need_lazy((xal_has_xclo_sym(mr1e) if (not (mr1e is None)) else None)),
                sym_va((xal_resolve_lazy_xclo(iobjs, cva_map, mm1e, sym_va0) if al_truthy(need_lazy) else sym_va0)),
                (
                    lambda vas_map, mm2, mr2:
                        None
                )(*((
                        xal_reresolve_missed_objs(miss_iobjs, sym_va, vas_map0, {}, None)
                        if al_truthy(need_lazy)
                        else (vas_map0, mm1, mr1)
                    ))),
                (lambda mm3, mr3: None)(*(xal_check_sym_list(init_syms, sym_va, mm2, mr2))),
                (
                    lambda pub_exp_bytes, mm4a, mr4a:
                        None
                )(*((
                        (fast_exp_bytes, mm3, mr3)
                        if al_truthy(fast_exp_bytes)
                        else xal_build_exps_slow(iobjs, [cva_map, dups, has_btbl], sym_va, mm3, mr3)
                    ))),
                (
                    lambda bt_bytes, _mm4, mr4:
                        None
                )(*((("", mm4a, mr4a) if (not al_truthy(has_btbl)) else ((fast_bt_bytes, mm4a, mr4a) if al_truthy(fast_bt_bytes) else xal_build_btbl_slow(iobjs, [cva_map, toffs_map, is_a64, obj_vlists], sym_va, mm4a, mr4a))))),
                fail_when(mr4, xal_format_missing(reverse(mr4))),
                elf_tables(cons(pub_exp_bytes, bt_bytes)),
                pjobs(xal_build_patch_jobs(iobjs, toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, None)),
                bind_ok(pmap(perr), xal_run_patch_jobs(pjobs, workers))
            ),
            xal_link_emit_elf64([
                start_va,
                codeend,
                dataoff,
                datavaddr,
                datasz,
                dmemsz,
                iobjs,
                toffs_map,
                pmap,
                init_off,
                init_syms,
                sym_va,
                rt_iobjs,
                nonrt_iobjs,
                elf_tables,
                n_exps,
                need_prof,
                objs,
                bss_size,
                out_elf,
                is_a64,
                obj_vlists,
                init_vmap,
                init_vlist,
                veneer_thresh,
                stage_info
            ])
        )

# Link XaoObjects into an ELF64 executable (verify arch/!unique/caps, Pass 1 layout, lazy xclo, Pass 2 parallel patch, emit).
# !caps: (!fs !exec !actors !try)
def xal_link_xao_objects_with_thresh(objs, out_elf, bss_size, workers, veneer_thresh):
    return xal_link_xao_objects_with_thresh_staged(objs, out_elf, bss_size, workers, veneer_thresh, None)

# Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold and optional preflight staging.
# !caps: (!fs !exec !actors !try)
def xal_link_xao_objects_staged(objs, out_elf, bss_size, workers, stage_info):
    return xal_link_xao_objects_with_thresh_staged(objs, out_elf, bss_size, workers, 134217728, stage_info)

# Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold.
# !caps: (!fs !exec !actors !try)
def xal_link_xao_objects(objs: XalVeclist, out_elf: str, bss_size: int, workers: int):
    return xal_link_xao_objects_with_thresh_staged(objs, out_elf, bss_size, workers, 134217728, None)

# Concatenate ELF64 headers, patched .text, synthesized xa_init_program, .data segments, and atomically publish the binary.
# !caps: (!fs !exec !try)
def xal_link_emit_elf64(st: list[Any]):
    return xal_let_chain(
        None,
        (start_va(al_at(st, 0)))(
            codeend(al_at(st, 1)),
            dataoff(al_at(st, 2)),
            datavaddr(al_at(st, 3)),
            datasz(al_at(st, 4)),
            dmemsz(al_at(st, 5)),
            iobjs(al_at(st, 6)),
            toffs_map(al_at(st, 7)),
            pmap(al_at(st, 8)),
            init_off(al_at(st, 9)),
            init_syms(al_at(st, 10)),
            sym_va(al_at(st, 11)),
            rt_iobjs(al_at(st, 12)),
            nonrt_iobjs(al_at(st, 13)),
            tables(al_at(st, 14)),
            n_exps(al_at(st, 15)),
            need_prof(al_at(st, 16)),
            objs(al_at(st, 17)),
            bss_size(al_at(st, 18)),
            out_elf(al_at(st, 19)),
            is_a64(al_at(st, 20)),
            obj_vlists(al_at(st, 21)),
            init_vmap(al_at(st, 22)),
            init_vlist(al_at(st, 23)),
            veneer_thresh(al_at(st, 24)),
            stage_info((al_at(st, 25) if (al_len(st) > 25) else None)),
            palign((65536 if al_truthy(is_a64) else 4096)),
            ehdr(xal_pack_ehdr_arch(start_va, is_a64)),
            pht(xal_pack_phdr_align(5, 0, 4194304, codeend, codeend, palign)),
            phd(xal_pack_phdr_align(6, dataoff, datavaddr, datasz, dmemsz, palign)),
            ch0([phd, pht, ehdr]),
            (
                lambda toff1, ch1:
                    None
            )(*(xal_emit_texts_patched(iobjs, toffs_map, 176, pmap, is_a64, obj_vlists, ch0))),
            ipad(al_wrap((init_off - toff1))),
            ch2(
                (
                    cons((xal_a64_nops(ipad) if al_truthy(is_a64) else xal_nops(ipad)), ch1)
                    if (ipad > 0)
                    else ch1
                )
            ),
            ch3(
                (
                    cons(
                        bytes_u32(2835382271),
                        cons(bytes_u32(3506455551), cons(bytes_u32(2432697341), cons(bytes_u32(2847898621), ch2)))
                    )
                    if al_truthy(is_a64)
                    else cons(xal_bytes_of([85, 72, 137, 229, 106, 0, 106, 0]), ch2)
                )
            ),
            bind_ok(
                toff2a(ch4a, err_i),
                (
                    xal_emit_init_calls_a64(init_syms, al_wrap((init_off + 16)), sym_va, init_vmap, veneer_thresh, ch3)
                    if al_truthy(is_a64)
                    else xal_emit_init_calls(init_syms, al_wrap((init_off + 8)), sym_va, ch3)
                )
            ),
            (
                lambda toff2, ch4:
                    None
            )(*((
                    xal_emit_a64_veneers(init_vlist, toff2a, ch4a)
                    if (al_truthy(is_a64) and al_truthy(init_vlist))
                    else (toff2a, ch4a)
                ))),
            ppad(al_wrap((dataoff - toff2))),
            ch5((cons(xal_zeros(ppad), ch4) if (ppad > 0) else ch4)),
            (lambda dl1, ch6: None)(*(xal_emit_cdatas_patched(rt_iobjs, 0, pmap, ch5))),
            gp0(xal_align_pad(dl1, 8)),
            ch6a((cons(xal_zeros(gp0), ch6) if (gp0 > 0) else ch6)),
            (lambda dl2, ch7: None)(*(xal_emit_gmdatas(iobjs, 4, 8, al_wrap((dl1 + gp0)), ch6a))),
            mp0(xal_align_pad(dl2, 8)),
            ch7a((cons(xal_zeros(mp0), ch7) if (mp0 > 0) else ch7)),
            (lambda dl3, ch8: None)(*(xal_emit_gmdatas(iobjs, 5, 9, al_wrap((dl2 + mp0)), ch7a))),
            np0(xal_align_pad(dl3, 8)),
            ch8a((cons(xal_zeros(np0), ch8) if (np0 > 0) else ch8)),
            (
                lambda dl4, ch9:
                    None
            )(*(xal_emit_cdatas_patched(nonrt_iobjs, al_wrap((dl3 + np0)), pmap, ch8a))),
            ep0(xal_align_pad(dl4, 8)),
            ch9a((cons(xal_zeros(ep0), ch9) if (ep0 > 0) else ch9)),
            ch10(cons(tail(tables), cons(head(tables), ch9a))),
            dl5(al_wrap((dl4 + al_wrap((ep0 + al_wrap((al_len(head(tables)) + al_len(tail(tables))))))))),
            pp1(xal_align_pad(dl5, 8)),
            ch10a((cons(xal_zeros(pp1), ch10) if (pp1 > 0) else ch10)),
            ch11((cons(bytes_u64(0), ch10a) if al_truthy(need_prof) else ch10a)),
            elf_bytes(bytes_concat(reverse(ch11))),
            n_rel32(al_wrap((xal_count_rels_loop(objs, 11, 0) + xal_list_len(init_syms)))),
            n_rel64(al_wrap((xal_count_rels_loop(objs, 12, 0) + al_wrap((n_exps * 2)))))
        ),
        ((None, "Internal ELF64 size mismatch") if (not al_num_eq(al_len(elf_bytes), al_wrap((dataoff + datasz)))) else (([
            out_elf,
            al_len(elf_bytes),
            al_wrap((codeend - 176)),
            datasz,
            bss_size,
            al_len(sym_va),
            n_exps,
            n_rel32,
            n_rel64
        ], None) if al_truthy(xal_publish_elf_with_stage(elf_bytes, out_elf, stage_info)) else (None, ("Failed to write ELF64 atomically to " + out_elf))))
    )

# Read a little-endian unsigned 16-bit integer from `bs` at byte offset `off`.
# local
def xal_elf_u16le(bs: str, off: int) -> int:
    return (al_at(bs, off) | al_wrap((al_at(bs, al_wrap((off + 1))) << 8)))

# Read a little-endian unsigned 64-bit integer from `bs` at byte offset `off`, returning -1 when >= 2^60
# so hostile high-bit ELF64 offsets/sizes fail closed instead of wrapping in 61-bit fixnum arithmetic.
# local
def xal_elf_u64le(bs: str, off: int) -> int:
    hi = xal_u32_le(bs, al_wrap((off + 4)))
    if (hi >= 268435456):
        return -1
    else:
        return (xal_u32_le(bs, off) | al_wrap((hi << 32)))

# True when the NUL-terminated `.shstrtab` entry at `pos` (bounded by `lim`) equals `".bss"`.
# local
def xal_elf_shstr_eq_bss_p(bs: str, pos: int, lim: int) -> bool:
    return (
        al_bool((pos >= 0)) and
        (
            al_bool((al_wrap((pos + 5)) <= lim)) and
            (
                al_bool(al_num_eq(al_at(bs, pos), 46)) and
                (
                    al_bool(al_num_eq(al_at(bs, al_wrap((pos + 1))), 98)) and
                    (
                        al_bool(al_num_eq(al_at(bs, al_wrap((pos + 2))), 115)) and
                        (
                            al_bool(al_num_eq(al_at(bs, al_wrap((pos + 3))), 115)) and
                            al_bool(al_num_eq(al_at(bs, al_wrap((pos + 4))), 0))
                        )
                    )
                )
            )
        )
    )

# Scan section headers `i..shnum-1` for the `SHT_NOBITS` (8) `".bss"` section, returning its byte offset or -1.
# local
def xal_elf_find_bss_shdr_loop(bs: str, shoff: int, i: int, shnum: int, str_off: int, str_end: int) -> int:
    if (i >= shnum):
        return -1
    else:
        hdr = al_wrap((shoff + al_wrap((i * 64))))
        sh_name = xal_u32_le(bs, hdr)
        sh_type = xal_u32_le(bs, al_wrap((hdr + 4)))
        if (al_num_eq(sh_type, 8) and
            al_truthy(xal_elf_shstr_eq_bss_p(bs, al_wrap((str_off + sh_name)), str_end))):
            return hdr
        else:
            return xal_elf_find_bss_shdr_loop(bs, shoff, al_wrap((i + 1)), shnum, str_off, str_end)

# Locate the `.bss` `Elf64_Shdr` byte offset via `e_shoff` and `e_shstrndx`, returning -1 if absent or invalid.
# local
def xal_elf_find_bss_shdr(bs: str) -> int:
    n = al_len(bs)
    if (n < 176):
        return -1
    else:
        shoff = xal_elf_u64le(bs, 40)
        shent = xal_elf_u16le(bs, 58)
        shnum = xal_elf_u16le(bs, 60)
        shstr = xal_elf_u16le(bs, 62)
        tbl_sz = al_wrap((shnum * 64))
        if ((not al_num_eq(shent, 64)) or
            (shnum <= 0) or
            (shstr >= shnum) or
            (shoff < 176) or
            (shoff > al_wrap((n - tbl_sz)))):
            return -1
        else:
            shstr_hdr = al_wrap((shoff + al_wrap((shstr * 64))))
            str_type = xal_u32_le(bs, al_wrap((shstr_hdr + 4)))
            str_off = xal_elf_u64le(bs, al_wrap((shstr_hdr + 24)))
            str_sz = xal_elf_u64le(bs, al_wrap((shstr_hdr + 32)))
            if ((not al_num_eq(str_type, 3)) or
                (str_off < 0) or
                (str_sz < 0) or
                (str_off > n) or
                (str_sz > al_wrap((n - str_off)))):
                return -1
            else:
                return xal_elf_find_bss_shdr_loop(bs, shoff, 0, shnum, str_off, al_wrap((str_off + str_sz)))

# True when `bs` begins with a valid little-endian ELF64 header and RW `PT_LOAD` at offset 120.
# local
def xal_elf64_rw_hdr_ok_p(bs: str) -> bool:
    return (
        al_bool((al_len(bs) >= 176)) and
        (
            al_bool(al_num_eq(al_at(bs, 0), 127)) and
            (
                al_bool(al_num_eq(al_at(bs, 1), 69)) and
                (
                    al_bool(al_num_eq(al_at(bs, 2), 76)) and
                    (
                        al_bool(al_num_eq(al_at(bs, 3), 70)) and
                        (
                            al_bool(al_num_eq(al_at(bs, 4), 2)) and
                            (
                                al_bool(al_num_eq(al_at(bs, 5), 1)) and
                                (al_bool(al_num_eq(xal_u32_le(bs, 120), 1)) and al_bool(al_num_eq(xal_u32_le(bs, 124), 6)))
                            )
                        )
                    )
                )
            )
        )
    )

# Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` by `bss-size - 180224` on `-g` ELF64.
def xal_dbg_patch_elf_bss_size(bs: str, bss_size: int) -> str | None:
    if al_num_eq(bss_size, 180224):
        return bs
    elif ((bss_size < 180224) or (not al_truthy(xal_elf64_rw_hdr_ok_p(bs)))):
        return None
    else:
        bss_hdr = xal_elf_find_bss_shdr(bs)
        if ((bss_hdr < 176) or (al_wrap((bss_hdr + 64)) > al_len(bs))):
            return None
        else:
            max60 = 1152921504606846975
            p_vaddr = xal_elf_u64le(bs, 136)
            p_memsz = xal_elf_u64le(bs, 160)
            sh_addr = xal_elf_u64le(bs, al_wrap((bss_hdr + 16)))
            sh_sz_off = al_wrap((bss_hdr + 32))
            sh_sz = xal_elf_u64le(bs, sh_sz_off)
            delta = al_wrap((bss_size - 180224))
            if (not ((p_vaddr >= 0) and
                (p_memsz >= 0) and
                (sh_addr >= p_vaddr) and
                (sh_sz >= 0) and
                (sh_sz <= al_wrap((max60 - sh_addr))) and
                (p_memsz <= al_wrap((max60 - p_vaddr))) and
                al_num_eq(al_wrap((sh_addr + sh_sz)), al_wrap((p_vaddr + p_memsz))) and
                (delta <= al_wrap((max60 - al_wrap((p_vaddr + p_memsz))))))):
                return None
            else:
                new_memsz = al_wrap((p_memsz + delta))
                new_sh_sz = al_wrap((sh_sz + delta))
                return bytes_concat(
                    [
                        al_sub(bs, 0, 160),
                        bytes_u64(new_memsz),
                        al_sub(bs, 168, sh_sz_off),
                        bytes_u64(new_sh_sz),
                        al_sub(bs, al_wrap((sh_sz_off + 8)), al_len(bs))
                    ]
                )

