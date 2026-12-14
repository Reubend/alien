# [Alien pure view (python) | 223 fns, 0 structs | 20 effectful]
# effects: xa-jit-call=2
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

# Check whether an S-expression form is a `(defmacro ...)` definition.
def xa_umac_form_is_defmacro_p(f):
    return (pairp(f) and (symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "defmacro")))

# Iteratively scan top-level forms and nested `(module ...)` blocks to detect any `defmacro` definition.
def xa_umac_has_defmacro_loop(stk):
    if (pairp(stk) is None):
        return None
    else:
        f = head(stk)
        rem = tail(stk)
        if al_truthy(xa_umac_form_is_defmacro_p(f)):
            return True
        elif (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            pairp(tail(tail(f)))):
            return xa_umac_has_defmacro_loop(xa_mod_push_any(tail(tail(f)), rem))
        else:
            return xa_umac_has_defmacro_loop(rem)

# Zero-alloc single-pass macro-free pre-scan combining `defmacro` detection, `(progn ...)` declaration rejection, and
# forbidden `__xam_*` definition checks while preserving exact error precedence (returns `t` if any `defmacro` exists).
# local
def xa_umac_scan_mf_loop(stk, pg_err, xam_err):
    if (pairp(stk) is None):
        if (not (pg_err is None)):
            raise RuntimeError(pg_err)
        elif (not (xam_err is None)):
            raise RuntimeError(xam_err)
        else:
            return None
    else:
        it = head(stk)
        in_pg = head(it)
        f = tail(it)
        rem = tail(stk)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "defmacro"):
                if al_truthy(in_pg):
                    if pairp(tail(f)):
                        pe = (
                            ("defmacro must be a top-level form, not inside (progn ...): " + format_sexp(nth(1, f)))
                            if (pg_err is None)
                            else pg_err
                        )
                        return xa_umac_scan_mf_loop(rem, pe, xam_err)
                    else:
                        return xa_umac_scan_mf_loop(rem, pg_err, xam_err)
                else:
                    return True
            elif (al_truthy(in_pg) and pairp(tail(f)) and (al_equal(hn, "trait") or al_equal(hn, "impl"))):
                pe = (
                    ("Trait error: " + (hn + " must be a top-level form, not inside (progn ...)"))
                    if (pg_err is None)
                    else pg_err
                )
                return xa_umac_scan_mf_loop(rem, pe, xam_err)
            elif (pairp(tail(f)) and
                (al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local"))):
                fn = xa_def_hdr_name(nth(1, f))
                xe = (
                    ("Forbidden internal macro symbol in user code: " + str(fn))
                    if ((xam_err is None) and (not (fn is None)) and al_truthy(xa_umac_xam_pfx_p(str(fn))))
                    else xam_err
                )
                return xa_umac_scan_mf_loop(rem, pg_err, xe)
            elif (al_equal(hn, "module") and pairp(tail(f)) and pairp(tail(tail(f)))):
                return xa_umac_scan_mf_loop(xa_umac_tag_forms(tail(tail(f)), in_pg, rem), pg_err, xam_err)
            elif (al_equal(hn, "progn") and pairp(tail(f))):
                return xa_umac_scan_mf_loop(xa_umac_tag_forms(tail(f), True, rem), pg_err, xam_err)
            else:
                return xa_umac_scan_mf_loop(rem, pg_err, xam_err)
        else:
            return xa_umac_scan_mf_loop(rem, pg_err, xam_err)

# Top-level zero-alloc spine walk avoiding `(nil . f)` tag consing on plain macro-free programs.
# local
def xa_umac_scan_mf_top(forms, pg_err, xam_err):
    if (pairp(forms) is None):
        if (not (pg_err is None)):
            raise RuntimeError(pg_err)
        elif (not (xam_err is None)):
            raise RuntimeError(xam_err)
        else:
            return None
    else:
        f = head(forms)
        rem = tail(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "defmacro"):
                return True
            elif (pairp(tail(f)) and
                (al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local"))):
                fn = xa_def_hdr_name(nth(1, f))
                xe = (
                    ("Forbidden internal macro symbol in user code: " + str(fn))
                    if ((xam_err is None) and (not (fn is None)) and al_truthy(xa_umac_xam_pfx_p(str(fn))))
                    else xam_err
                )
                return xa_umac_scan_mf_top(rem, pg_err, xe)
            elif (al_equal(hn, "module") and pairp(tail(f)) and pairp(tail(tail(f)))):
                return xa_umac_scan_mf_loop(xa_umac_tag_forms(tail(tail(f)), None, xa_umac_tag_forms(rem, None, None)), pg_err, xam_err)
            elif (al_equal(hn, "progn") and pairp(tail(f))):
                return xa_umac_scan_mf_loop(xa_umac_tag_forms(tail(f), True, xa_umac_tag_forms(rem, None, None)), pg_err, xam_err)
            else:
                return xa_umac_scan_mf_top(rem, pg_err, xam_err)
        else:
            return xa_umac_scan_mf_top(rem, pg_err, xam_err)

# Fast check determining whether a program contains any user `defmacro` requiring native sandbox expansion.
def xa_umac_has_defmacro_p(forms):
    return xa_umac_has_defmacro_loop(forms)

# Push all elements of a vector literal onto a symbol-scanning worklist.
def xa_umac_push_vec(v, i, n, stk):
    if (i >= n):
        return stk
    else:
        return xa_umac_push_vec(v, (i + 1), n, cons(al_at(v, i), stk))

# Check whether a symbol name begins with the expander's reserved `__xam_` prefix.
def xa_umac_xam_pfx_p(s):
    return (
        al_bool((al_len(s) >= 6)) and
        (
            al_bool(al_num_eq(al_at(s, 0), 95)) and
            (al_bool(al_num_eq(al_at(s, 1), 95)) and al_equal(al_sub(string_downcase(s), 0, 6), "__xam_"))
        )
    )

# Verify the digit-and-underscore suffix of a compiler-generated `__xam_p<digits>_<name>` hygienic macro parameter.
def xa_umac_xam_pre_digits_p(low, i, n):
    if (i >= n):
        return None
    else:
        c = al_at(low, i)
        if al_equal(c, 95):
            return (al_bool((i > 7)) and al_bool(((i + 1) < n)))
        elif ((c >= 48) and (c <= 57)):
            return xa_umac_xam_pre_digits_p(low, (i + 1), n)
        else:
            return None

# Recognize a valid compiler-synthesized `__xam_p<N>_<name>` pre-pass hygienic symbol.
def xa_umac_xam_pre_p(s):
    low = string_downcase(s)
    n = al_len(low)
    return (
        (xa_umac_xam_pre_digits_p(low, 7, n) if al_equal(al_sub(low, 0, 7), "__xam_p") else None)
        if (n >= 10)
        else None
    )

# Check whether a symbol violates the reserved `__xam_` namespace (optionally allowing `__xam_p*` placeholders).
def xa_umac_xam_bad_p(s, allow_pre):
    return (
        (al_bool((allow_pre is None)) or al_bool((xa_umac_xam_pre_p(s) is None)))
        if al_truthy(xa_umac_xam_pfx_p(s))
        else None
    )

# Walk user code (lists and vectors) rejecting any forbidden `__xam_*` symbol.
def xa_umac_chk_no_xam_in(stk, allow_pre):
    if (stk is None):
        return True
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            if al_truthy(xa_umac_xam_bad_p(str(e), allow_pre)):
                raise RuntimeError(("Forbidden internal macro symbol in user code: " + str(e)))
            else:
                return xa_umac_chk_no_xam_in(rem, allow_pre)
        elif pairp(e):
            return xa_umac_chk_no_xam_in(cons(head(e), cons(tail(e), rem)), allow_pre)
        elif vecp(e):
            return xa_umac_chk_no_xam_in(xa_umac_push_vec(e, 0, al_len(e), rem), allow_pre)
        else:
            return xa_umac_chk_no_xam_in(rem, allow_pre)

# Walk user code rejecting any `__xam_p*` placeholder symbol before hygienic rewriting.
def xa_umac_chk_no_xam_pre_only(stk):
    if (stk is None):
        return True
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            if al_truthy(xa_umac_xam_pre_p(str(e))):
                raise RuntimeError(("Forbidden internal macro symbol in user code: " + str(e)))
            else:
                return xa_umac_chk_no_xam_pre_only(rem)
        elif pairp(e):
            return xa_umac_chk_no_xam_pre_only(cons(head(e), cons(tail(e), rem)))
        elif vecp(e):
            return xa_umac_chk_no_xam_pre_only(xa_umac_push_vec(e, 0, al_len(e), rem))
        else:
            return xa_umac_chk_no_xam_pre_only(rem)

# Recognize a capability annotation symbol starting with `!` (such as `!fs` or `!net`).
def xa_umac_cap_atom_p(x):
    return (symbolp(x) and (al_bool((al_len(str(x)) > 1)) and al_equal(al_at(str(x), 0), 33)))

# Recognize a single `!cap` symbol or parenthesized `(!cap ...)` capability list on a function header.
def xa_umac_cap_spec_p(x):
    return al_or(xa_umac_cap_atom_p(x), lambda: (xa_umac_cap_atom_p(head(x)) if pairp(x) else None))

# Predicate identifying core special forms, keywords, and internal prefixes that a user `defmacro` is forbidden to redefine.
def xa_umac_reserved_p(hn):
    return (
        al_equal(hn, "nil") or
        (
            al_equal(hn, "t") or
            (
                al_equal(hn, "quote") or
                (
                    al_equal(hn, "quasiquote") or
                    (
                        al_equal(hn, "dyn") or
                        (
                            al_equal(hn, "pack-dyn") or
                            (
                                al_equal(hn, "unquote") or
                                (
                                    al_equal(hn, "unquote-splicing") or
                                    (
                                        al_equal(hn, "if") or
                                        (
                                            al_equal(hn, "cond") or
                                            (
                                                al_equal(hn, "case") or
                                                (
                                                    al_equal(hn, "match") or
                                                    (
                                                        al_equal(hn, "recv-match") or
                                                        (
                                                            al_equal(hn, "let") or
                                                            (
                                                                al_equal(hn, "let*") or
                                                                (
                                                                    al_equal(hn, "par-let") or
                                                                    (
                                                                        al_equal(hn, "mv-let") or
                                                                        (
                                                                            al_equal(hn, "bind") or
                                                                            (
                                                                                al_equal(hn, "lambda") or
                                                                                (
                                                                                    al_equal(hn, "progn") or
                                                                                    (
                                                                                        al_equal(hn, "and") or
                                                                                        (
                                                                                            al_equal(hn, "or") or
                                                                                            (
                                                                                                al_equal(hn, "def") or
                                                                                                (
                                                                                                    al_equal(hn, "defun") or
                                                                                                    (
                                                                                                        al_equal(hn, "def-") or
                                                                                                        (
                                                                                                            al_equal(hn, "defun-local") or
                                                                                                            (
                                                                                                                al_equal(hn, "defmacro") or
                                                                                                                (
                                                                                                                    al_equal(hn, "struct") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "defstruct") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "data") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "type") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "trait") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "impl") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "module") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "import") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "export") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "law") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "bidi-law") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "verify-theorem") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "requires") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "ensures") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "decreases") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(hn, "setq") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(hn, "defvar") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(hn, "while") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(hn, "with-arena") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(hn, "catch-return") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(hn, "return-val") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(hn, "values") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(hn, "future") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(hn, "map") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(hn, "->>") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(hn, "if-some") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(hn, "when-some") or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_equal(hn, "if-match") or
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_equal(hn, "when-match") or
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_equal(hn, "newtype") or
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (al_bool((al_len(hn) >= 5)) and al_equal(al_sub(hn, 0, 5), "__xa_")) or
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (al_bool((al_len(hn) >= 6)) and al_equal(al_sub(hn, 0, 6), "__xam_")) or
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (al_bool((al_len(hn) >= 7)) and al_equal(al_sub(hn, 0, 7), "xa-std-")) or
                                                                                                                                                                                                                                                    (al_bool((al_len(hn) >= 8)) and al_equal(al_sub(hn, 0, 8), "xa-pvec-"))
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
                )
            )
        )
    )

# Parse and validate a `defmacro` parameter list (fixed params plus optional dotted or `&rest` tail), rejecting duplicates/reserved names.
def xa_umac_parse_params_loop(ps, seen, fixed, mname):
    if (ps is None):
        return cons(reverse(fixed), None)
    elif symbolp(ps):
        pn = string_downcase(str(ps))
        if (al_equal(pn, "nil") or
            al_equal(pn, "t") or
            al_equal(pn, "&rest") or
            al_truthy(xa_umac_xam_pfx_p(pn)) or
            al_truthy(xa_chk_bad_bind_p(pn, None))):
            raise RuntimeError(("Invalid defmacro rest parameter in " + mname))
        elif (not (xa_avl_get(pn, seen) is None)):
            raise RuntimeError(("Duplicate defmacro parameter " + (pn + (" in " + mname))))
        else:
            return cons(reverse(fixed), ps)
    elif pairp(ps):
        p = head(ps)
        tl = tail(ps)
        if ((symbolp(p) is None) or (p is None) or al_eq(p, True)):
            raise RuntimeError(("Invalid defmacro parameter in " + mname))
        else:
            pn = string_downcase(str(p))
            if al_equal(pn, "&rest"):
                if ((pairp(tl) is None) or
                    (not (tail(tl) is None)) or
                    (symbolp(head(tl)) is None) or
                    (head(tl) is None) or
                    al_eq(head(tl), True)):
                    raise RuntimeError(("Malformed &rest parameter in defmacro " + mname))
                else:
                    rn = string_downcase(str(head(tl)))
                    if (al_equal(rn, "&rest") or
                        al_truthy(xa_umac_xam_pfx_p(rn)) or
                        al_truthy(xa_chk_bad_bind_p(rn, None))):
                        raise RuntimeError(("Invalid &rest parameter name in defmacro " + mname))
                    elif (not (xa_avl_get(rn, seen) is None)):
                        raise RuntimeError(("Duplicate defmacro parameter " + (rn + (" in " + mname))))
                    else:
                        return cons(reverse(fixed), head(tl))
            elif (al_truthy(xa_umac_xam_pfx_p(pn)) or al_truthy(xa_chk_bad_bind_p(pn, None))):
                raise RuntimeError(("Invalid defmacro parameter " + (pn + (" in " + mname))))
            elif (not (xa_avl_get(pn, seen) is None)):
                raise RuntimeError(("Duplicate defmacro parameter " + (pn + (" in " + mname))))
            else:
                return xa_umac_parse_params_loop(tl, xa_avl_put(pn, True, seen), cons(p, fixed), mname)
    else:
        raise RuntimeError(("Malformed parameter list in defmacro " + mname))

# Detect an auto-gensym symbol ending with `#` (e.g., `tmp#`) inside a macro quasiquote and return its stem.
def xa_umac_gs_prefix(s):
    if (symbolp(s) is None):
        return None
    else:
        st = str(s)
        n = al_len(st)
        if ((n >= 2) and al_equal(al_at(st, (n - 1)), 35)):
            return al_sub(st, 0, (n - 1))
        else:
            return None

# Element-by-element auto-gensym/unquote rewriter for `__xa_vec_lit` inside quasiquote templates.
def xa_umac_rw_gs_vec(xs, depth, kstk):
    if (pairp(xs) is None):
        return xa_umac_rw_gs_cont(xs, kstk)
    else:
        return xa_umac_rw_gs_eval(head(xs), True, depth, cons([4, tail(xs), depth], kstk))

# CPS-style rewriter lowering `foo#` auto-gensyms in quasiquotes to `,(__xam_mg __xam_mid 'foo')` and wrapping splices in `__xam_spl`.
def xa_umac_rw_gs_eval(expr, qqmode, depth, kstk):
    if (pairp(expr) is None):
        if (al_truthy(qqmode) and al_equal(depth, 0)):
            pfx = xa_umac_gs_prefix(expr)
            if (pfx is None):
                return xa_umac_rw_gs_cont(expr, kstk)
            else:
                return xa_umac_rw_gs_cont([sym("unquote"), [sym("__xam_mg"), sym("__xam_mid"), pfx]], kstk)
        else:
            return xa_umac_rw_gs_cont(expr, kstk)
    elif al_truthy(qqmode):
        hd = head(expr)
        tl = tail(expr)
        if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
            return xa_umac_rw_gs_vec(tl, depth, cons([1, hd], kstk))
        elif (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "unquote") or
                al_equal(string_downcase(str(hd)), "unquote-splicing")) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_equal(depth, 0):
                return xa_umac_rw_gs_eval(head(tl), None, 0, cons([(3 if al_equal(string_downcase(str(hd)), "unquote-splicing") else 2), hd], kstk))
            else:
                return xa_umac_rw_gs_eval(head(tl), True, (depth - 1), cons([2, hd], kstk))
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return xa_umac_rw_gs_eval(head(tl), True, (depth + 1), cons([2, hd], kstk))
        else:
            return xa_umac_rw_gs_eval(hd, True, depth, cons([0, tl, True, depth], kstk))
    else:
        hd = head(expr)
        tl = tail(expr)
        if (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "quote") or
                al_equal(string_downcase(str(hd)), "__xa_vec_lit"))):
            return xa_umac_rw_gs_cont(expr, kstk)
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return xa_umac_rw_gs_eval(head(tl), True, 0, cons([2, hd], kstk))
        else:
            return xa_umac_rw_gs_eval(hd, None, 0, cons([0, tl, None, 0], kstk))

# Continuation dispatcher for the CPS auto-gensym/unquote-splicing macro body rewriter.
def xa_umac_rw_gs_cont(val, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            return xa_umac_rw_gs_eval(nth(1, fr), nth(2, fr), nth(3, fr), cons([1, val], rem))
        elif al_equal(kind, 1):
            return xa_umac_rw_gs_cont(cons(nth(1, fr), val), rem)
        elif al_equal(kind, 3):
            return xa_umac_rw_gs_cont([nth(1, fr), [sym("__xam_spl"), val]], rem)
        elif al_equal(kind, 4):
            return xa_umac_rw_gs_vec(nth(1, fr), nth(2, fr), cons([1, val], rem))
        else:
            return xa_umac_rw_gs_cont([nth(1, fr), val], rem)

# Parse the numeric expansion id out of a `__mg_<id>_<pfx>` gensym symbol name (returning `-1` on mismatch).
def xa_umac_parse_mg_id_loop(s, i, n, acc):
    if (i >= n):
        return -1
    else:
        c = al_at(s, i)
        if al_equal(c, 95):
            if (i > 5):
                return acc
            else:
                return -1
        elif ((c >= 48) and (c <= 57)):
            return xa_umac_parse_mg_id_loop(s, (i + 1), n, ((acc * 10) + (c - 48)))
        else:
            return -1

# Check one symbol atom for a `__mg_<id>_*` id, updating `best` (generic `>` handles bignum ids safely).
# local
def xa_umac_max_mg_sym(x, best):
    raw = str(x)
    n = al_len(raw)
    if ((n > 6) and al_num_eq(al_at(raw, 0), 95) and al_num_eq(al_at(raw, 1), 95)):
        s = string_downcase(raw)
        if al_truthy(string_eq_at(s, 0, "__mg_")):
            v = xa_umac_parse_mg_id_loop(s, 5, n, 0)
            if (v > best):
                return v
            else:
                return best
        else:
            return best
    else:
        return best

# Zero-alloc cdr-spine walker finding the highest `__mg_<id>_*` gensym id without consing two stack frames per pair.
# local
def xa_umac_max_mg_spine(x, rem, best):
    if pairp(x):
        a = head(x)
        if pairp(a):
            return xa_umac_max_mg_spine(a, cons(tail(x), rem), best)
        elif symbolp(a):
            return xa_umac_max_mg_spine(tail(x), rem, xa_umac_max_mg_sym(a, best))
        elif vecp(a):
            return xa_umac_max_mg_spine(tail(x), xa_umac_push_vec(a, 0, al_len(a), rem), best)
        else:
            return xa_umac_max_mg_spine(tail(x), rem, best)
    elif symbolp(x):
        return xa_umac_max_mg_loop(rem, xa_umac_max_mg_sym(x, best))
    elif vecp(x):
        return xa_umac_max_mg_loop(xa_umac_push_vec(x, 0, al_len(x), rem), best)
    else:
        return xa_umac_max_mg_loop(rem, best)

# Find the highest numeric `__mg_<id>_*` gensym id already present in user source so fresh gensyms never collide.
def xa_umac_max_mg_loop(stk, best):
    if (stk is None):
        return best
    else:
        return xa_umac_max_mg_spine(head(stk), tail(stk), best)

# Collect unique `__mg_<id>_*` symbol names across an AST so cross-wave/batch hygiene checks detect derived collisions.
def xa_umac_mg_uniq_loop(stk, seen, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            raw = str(x)
            n = al_len(raw)
            if ((n > 6) and al_num_eq(al_at(raw, 0), 95) and al_num_eq(al_at(raw, 1), 95)):
                s = string_downcase(raw)
                v = (xa_umac_parse_mg_id_loop(s, 5, n, 0) if al_equal(al_sub(s, 0, 5), "__mg_") else -1)
                if ((v >= 0) and (xa_sb_has_p(s, seen) is None)):
                    return xa_umac_mg_uniq_loop(rem, xa_avl_put(s, True, seen), cons(s, acc))
                else:
                    return xa_umac_mg_uniq_loop(rem, seen, acc)
            else:
                return xa_umac_mg_uniq_loop(rem, seen, acc)
        elif pairp(x):
            return xa_umac_mg_uniq_loop(cons(head(x), cons(tail(x), rem)), seen, acc)
        elif vecp(x):
            return xa_umac_mg_uniq_loop(xa_umac_push_vec(x, 0, al_len(x), rem), seen, acc)
        else:
            return xa_umac_mg_uniq_loop(rem, seen, acc)

# Insert a list of string keys into an AVL set for deduplicating gensym seed lists across batches.
def xa_umac_list_to_avl(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_umac_list_to_avl(tail(xs), xa_avl_put(head(xs), True, acc))

# Collect all literal `__mg_<id>_*` symbol names embedded inside a `defmacro` body so hygiene checks allow them.
def xa_umac_mg_ids_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            raw = str(x)
            n = al_len(raw)
            if ((n > 6) and al_num_eq(al_at(raw, 0), 95) and al_num_eq(al_at(raw, 1), 95)):
                s = string_downcase(raw)
                v = (xa_umac_parse_mg_id_loop(s, 5, n, 0) if al_equal(al_sub(s, 0, 5), "__mg_") else -1)
                return xa_umac_mg_ids_loop(rem, (cons(s, acc) if (v >= 0) else acc))
            else:
                return xa_umac_mg_ids_loop(rem, acc)
        elif pairp(x):
            return xa_umac_mg_ids_loop(cons(head(x), cons(tail(x), rem)), acc)
        elif vecp(x):
            return xa_umac_mg_ids_loop(xa_umac_push_vec(x, 0, al_len(x), rem), acc)
        else:
            return xa_umac_mg_ids_loop(rem, acc)

# Index generated `<struct>-<field>` and `<struct>-with-<field>` helper names back to their defining `struct` form (a
# dotted field list stops the walk; `xa-mac-validate-fields` reports it after expansion).
def xa_umac_add_struct_ops(sname, fields, f, hmap):
    if (not pairp(fields)):
        return hmap
    else:
        fl = head(fields)
        fn = string_downcase(str((head(fl) if pairp(fl) else fl)))
        __th_1 = hmap
        __th_2 = xa_avl_put((sname + ("-" + fn)), f, __th_1)
        __th_3 = xa_avl_put((sname + ("-with-" + fn)), f, __th_2)
        return xa_umac_add_struct_ops(sname, tail(fields), f, __th_3)

# Index generated ADT constructor variant names back to their defining `data` form.
def xa_umac_add_data_ops(vars, f, hmap):
    if (vars is None):
        return hmap
    else:
        v = head(vars)
        vn = string_downcase(str((head(v) if pairp(v) else v)))
        h1 = xa_avl_put(vn, f, hmap)
        return xa_umac_add_data_ops(tail(vars), f, h1)

# Record a struct/data generated op name in `harity` as `-1` (idempotent on existing `-1`, nil on helper collision).
# local
def xa_umac_fev_put_op(harity, nm):
    if (harity is None):
        return None
    elif (nm in harity):
        if al_equal(harity.get(nm), -1):
            return harity
        else:
            return None
    else:
        return map_put(harity, nm, -1)

# Collect lowercase symbol names of proper list `xs`, returning `(t . names)` or `nil` on non-symbol or dotted input.
# local
def xa_umac_fev_sym_list(xs, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    elif (pairp(xs) and symbolp(head(xs)) and (not (head(xs) is None))):
        return xa_umac_fev_sym_list(tail(xs), cons(string_downcase(str(head(xs))), acc))
    else:
        return None

# Record generated `<pfx>-<field>` (and `<pfx>-with-<field>` when `with-p`) op names from field list `fs` as `-1`.
# local
def xa_umac_fev_add_fops(pfx, fs, with_p, harity):
    if ((harity is None) or (fs is None)):
        return harity
    elif (not pairp(fs)):
        return None
    else:
        fl = head(fs)
        fsym = (head(fl) if pairp(fl) else fl)
        if ((not symbolp(fsym)) or (fsym is None)):
            return None
        else:
            fn = string_downcase(str(fsym))
            h1 = xa_umac_fev_put_op(harity, (pfx + ("-" + fn)))
            return xa_umac_fev_add_fops(pfx, tail(fs), with_p, (xa_umac_fev_put_op(h1, (pfx + ("-with-" + fn))) if al_truthy(with_p) else h1))

# Record generated `<variant>`, `<variant>-p`, and `<variant>-<field>` op names for ADT variants `vs` as `-1`.
# local
def xa_umac_fev_add_dvars(vs, harity):
    if ((harity is None) or (vs is None)):
        return harity
    elif (not pairp(vs)):
        return None
    else:
        v = head(vs)
        vsym = (head(v) if pairp(v) else v)
        if ((not symbolp(vsym)) or (vsym is None)):
            return None
        else:
            vn = string_downcase(str(vsym))
            h1 = xa_umac_fev_put_op(xa_umac_fev_put_op(harity, vn), (vn + "-p"))
            return xa_umac_fev_add_dvars(tail(vs), (xa_umac_fev_add_fops(vn, tail(v), None, h1) if pairp(v) else h1))

# Record generated op names of a `struct`/`defstruct`/`data`/`type` helper declaration into `harity` as `-1`,
# ensuring direct host macro evaluation fails closed to the sandbox whenever a macro calls or shadows them.
def xa_umac_fev_add_tdecl(hhd, hf, harity):
    if al_equal(hhd, "type"):
        return harity
    elif (not (pairp(tail(hf)) and al_truthy(xa_proper_list_p(hf)))):
        return None
    else:
        hdr = nth(1, hf)
        tsym = (head(hdr) if pairp(hdr) else hdr)
        if ((not symbolp(tsym)) or (tsym is None)):
            return None
        else:
            tn = string_downcase(str(tsym))
            if al_equal(hhd, "data"):
                if pairp(tail(tail(hf))):
                    return xa_umac_fev_add_dvars(tail(tail(hf)), xa_umac_fev_put_op(harity, (tn + "-p")))
                else:
                    return None
            else:
                tps = (xa_umac_fev_sym_list(tail(hdr), None) if pairp(hdr) else cons(True, None))
                if (tps is None):
                    return None
                else:
                    fs = xa_mac_struct_fields_in_with(hf, None, xa_str_list_to_avl(tail(tps), None))
                    mp = xa_split_mod_prefix(tn)
                    mknm = (head(mp) + ("make-" + tail(mp)))
                    h1 = xa_umac_fev_put_op(xa_umac_fev_put_op(harity, mknm), (tn + "-p"))
                    return xa_umac_fev_add_fops(tn, fs, True, h1)

# Index pure top-level `def`/`struct`/`data` definitions into value and type maps so macro waves pull only needed helpers.
def xa_umac_index_helpers_in(forms, vmap, tmap, allow_pre):
    if (forms is None):
        return cons(vmap, tmap)
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xa_proper_list_p(f)) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                (xa_list_len(f) >= 4) and
                (not (xa_def_hdr_name(nth(1, f)) is None))):
                sig = xa_split_defun_sig(tail(tail(tail(f))))
                nm = string_downcase(str(xa_def_hdr_name(nth(1, f))))
                if (al_truthy(nth(2, sig)) or al_truthy(xa_umac_xam_bad_p(nm, allow_pre))):
                    return xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
                else:
                    return xa_umac_index_helpers_in(tail(forms), xa_avl_put(nm, f, vmap), tmap, allow_pre)
            elif (al_equal(hn, "type") and
                al_equal(xa_list_len(f), 3) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Type error")
                tn = nth(0, hinfo)
                if al_truthy(xa_umac_xam_bad_p(tn, allow_pre)):
                    return xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
                else:
                    return xa_umac_index_helpers_in(tail(forms), vmap, xa_avl_put(tn, f, tmap), allow_pre)
            elif ((al_equal(hn, "struct") or al_equal(hn, "defstruct")) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                sn = nth(0, hinfo)
                if al_truthy(xa_umac_xam_bad_p(sn, allow_pre)):
                    return xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
                else:
                    tpset = xa_str_list_to_avl(nth(2, hinfo), None)
                    fields = xa_mac_struct_fields_in_with(f, None, tpset)
                    mp = xa_split_mod_prefix(sn)
                    mknm = (head(mp) + ("make-" + tail(mp)))
                    v1 = xa_avl_put(mknm, f, xa_avl_put((sn + "-p"), f, vmap))
                    v2 = xa_umac_add_struct_ops(sn, fields, f, v1)
                    t1 = xa_avl_put(sn, f, tmap)
                    return xa_umac_index_helpers_in(tail(forms), v2, t1, allow_pre)
            elif (al_equal(hn, "data") and
                (xa_list_len(f) >= 3) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                tn = nth(0, hinfo)
                if al_truthy(xa_umac_xam_bad_p(tn, allow_pre)):
                    return xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
                else:
                    v1 = xa_avl_put((tn + "-p"), f, vmap)
                    v2 = xa_umac_add_data_ops(tail(tail(f)), f, v1)
                    t1 = xa_avl_put(tn, f, tmap)
                    return xa_umac_index_helpers_in(tail(forms), v2, t1, allow_pre)
            else:
                return xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)
        else:
            return xa_umac_index_helpers_in(tail(forms), vmap, tmap, allow_pre)

# Add one parameter or binding symbol (ignoring `&rest`) into a lexical-shadowing AVL set for macro dependency analysis.
def xa_umac_bind_one_avl(p, lex):
    s = (head(p) if pairp(p) else p)
    if (symbolp(s) and (not (s is None))):
        sn = string_downcase(str(s))
        if al_equal(sn, "&rest"):
            return lex
        else:
            return xa_avl_put(sn, True, lex)
    else:
        return lex

# Add all parameters from a proper or dotted parameter list into a lexical-shadowing AVL set.
def xa_umac_bind_ps_avl(ps, lex):
    if (ps is None):
        return lex
    elif pairp(ps):
        return xa_umac_bind_ps_avl(tail(ps), xa_umac_bind_one_avl(head(ps), lex))
    else:
        return xa_umac_bind_one_avl(ps, lex)

# Extract pattern-bound variable names (excluding `_`/`nil`/`t`, handling `record` puns/defaults and `(: p T)`)
# from `match`/`recv-match`/`if-match`/`when-match` patterns into a shadowing AVL set.
def xa_umac_pat_lex_avl(stk, lex):
    return xa_mod_pat_bind_loop(stk, lex)

# Shadowing set of one clause pattern: a bare top-level `else` catch-all binds nothing (matching
# `xa-mac-norm-top-else`); any other pattern contributes every variable it binds, nested `else` included.
def xa_umac_clause_pat_lex_avl(pat, lex):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return lex
    else:
        return xa_umac_pat_lex_avl([pat], lex)

# Push a proper or dotted list of expressions paired with a lexical-shadowing set onto the symbol-scanner worklist.
def xa_umac_push_lex_list(xs, lex, stk):
    if (xs is None):
        return stk
    elif pairp(xs):
        return xa_umac_push_lex_list(tail(xs), lex, cons(cons(head(xs), lex), stk))
    else:
        return cons(cons(xs, lex), stk)

# Walk a `quasiquote` template tracking nesting depth and queue only evaluated `unquote`/`unquote-splicing` expressions.
def xa_umac_push_qq_unq(stk, lex, out):
    if (stk is None):
        return out
    else:
        it = head(stk)
        rem = tail(stk)
        e = head(it)
        d = tail(it)
        if (pairp(e) is None):
            return xa_umac_push_qq_unq(rem, lex, out)
        else:
            hd = head(e)
            tl = tail(e)
            if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
                return xa_umac_push_qq_unq(xa_chk_push_qq_list(tl, d, rem), lex, out)
            elif (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "unquote") or
                    al_equal(string_downcase(str(hd)), "unquote-splicing")) and
                pairp(tl) and
                (tail(tl) is None)):
                if al_equal(d, 0):
                    return xa_umac_push_qq_unq(rem, lex, cons(cons(head(tl), lex), out))
                else:
                    return xa_umac_push_qq_unq(cons(cons(head(tl), (d - 1)), rem), lex, out)
            elif (symbolp(hd) and
                al_equal(string_downcase(str(hd)), "quasiquote") and
                pairp(tl) and
                (tail(tl) is None)):
                return xa_umac_push_qq_unq(cons(cons(head(tl), (d + 1)), rem), lex, out)
            else:
                return xa_umac_push_qq_unq(cons(cons(hd, d), cons(cons(tl, d), rem)), lex, out)

# Queue `let`/`let*`/`par-let` binding RHSs with appropriate shadowing and return the extended body lexical set.
def xa_umac_scan_let_bnds(bnds, lex, blex, is_st, stk):
    if (pairp(bnds) is None):
        return cons(stk, blex)
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)):
            s1 = cons(cons(nth(1, b), (blex if al_truthy(is_st) else lex)), stk)
            nb = xa_umac_bind_one_avl(head(b), blex)
            return xa_umac_scan_let_bnds(tail(bnds), lex, nb, is_st, s1)
        else:
            nb = (xa_umac_bind_one_avl(head(b), blex) if pairp(b) else xa_umac_bind_one_avl(b, blex))
            return xa_umac_scan_let_bnds(tail(bnds), lex, nb, is_st, stk)

# Queue all `case` clause bodies (skipping datum heads) for macro-helper reachability scanning.
def xa_umac_scan_case_cls(cls, lex, stk):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            return xa_umac_scan_case_cls(tail(cls), lex, xa_umac_push_lex_list(tail(cl), lex, stk))
        else:
            return xa_umac_scan_case_cls(tail(cls), lex, stk)

# Queue non-builtin constructor heads appearing inside `match` patterns so their defining `data`/`struct` forms are pulled in.
def xa_umac_push_pat_ctors(pstk, lex, stk):
    if (pstk is None):
        return stk
    else:
        p = head(pstk)
        rem = tail(pstk)
        if (pairp(p) is None):
            return xa_umac_push_pat_ctors(rem, lex, stk)
        else:
            hd = head(p)
            if (symbolp(hd) is None):
                return xa_umac_push_pat_ctors(rem, lex, stk)
            else:
                hn = string_downcase(str(hd))
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_umac_push_pat_ctors(rem, lex, stk)
                elif (al_equal(hn, "or") or
                    al_equal(hn, "cons") or
                    al_equal(hn, "list") or
                    al_equal(hn, "vec") or
                    al_equal(hn, "and") or
                    al_equal(hn, "as")):
                    return xa_umac_push_pat_ctors(xa_mod_push_any(tail(p), rem), lex, stk)
                else:
                    return xa_umac_push_pat_ctors(xa_mod_push_any(tail(p), rem), lex, cons(cons(hd, lex), stk))

# Queue `match`/`recv-match` clause patterns, `:after` timeouts, and bodies with pattern-bound variables shadowed.
def xa_umac_scan_match_cls(cls, isrecv, lex, stk):
    if (pairp(cls) is None):
        return stk
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_umac_scan_match_cls(tail(cls), isrecv, lex, stk)
        else:
            pat = head(cl)
            crem = tail(cl)
            if (al_truthy(isrecv) and
                pairp(pat) and
                symbolp(head(pat)) and
                al_equal(string_downcase(str(head(pat))), ":after") and
                pairp(tail(pat))):
                return xa_umac_scan_match_cls(tail(cls), isrecv, lex, cons(cons(nth(1, pat), lex), xa_umac_push_lex_list(crem, lex, stk)))
            else:
                nlex = xa_umac_clause_pat_lex_avl(pat, lex)
                __th_1 = xa_umac_push_lex_list(xa_mpat_dflt_exprs(pat), lex, xa_umac_push_lex_list(crem, nlex, stk))
                __th_2 = xa_umac_push_pat_ctors([pat], lex, __th_1)
                return xa_umac_scan_match_cls(tail(cls), isrecv, lex, __th_2)

# Queue `if-some`/`when-some` sequential initializers, then/body forms under new binders, and optional else under `lex`.
# local
def xa_umac_scan_some(hn, args, lex, rem):
    spec = head(args)
    bs = ([spec] if (pairp(spec) and symbolp(head(spec))) else spec)
    pr = xa_umac_scan_let_bnds(bs, lex, lex, True, rem)
    rest = tail(args)
    if al_equal(hn, "if-some"):
        s1 = (cons(cons(nth(1, rest), lex), head(pr)) if (pairp(rest) and pairp(tail(rest))) else head(pr))
        if pairp(rest):
            return cons(cons(head(rest), tail(pr)), s1)
        else:
            return s1
    else:
        return xa_umac_push_lex_list(rest, tail(pr), head(pr))

# Queue `if-match`/`when-match` scrutinee, record defaults, pattern ctors, then/body under pattern binders, and optional else.
# local
def xa_umac_scan_ifmatch(hn, args, lex, rem):
    pat = head(args)
    scr = nth(1, args)
    rest = tail(tail(args))
    nlex = xa_mod_pat_bind_loop([pat], lex)
    s0 = (
        (
            lambda s1:
                (cons(cons(head(rest), nlex), s1) if pairp(rest) else s1)
        )((cons(cons(nth(1, rest), lex), rem) if (pairp(rest) and pairp(tail(rest))) else rem))
        if al_equal(hn, "if-match")
        else xa_umac_push_lex_list(rest, nlex, rem)
    )
    return cons(
        cons(scr, lex),
        xa_umac_push_pat_ctors([pat], lex, xa_umac_push_lex_list(xa_mpat_dflt_exprs(pat), lex, s0))
    )

# Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`) for helper reachability.
def xa_umac_scan_eval_syms(stk, out):
    if (stk is None):
        return out
    else:
        it = head(stk)
        rem = tail(stk)
        e = head(it)
        lex = tail(it)
        if symbolp(e):
            sn = string_downcase(str(e))
            if (not (xa_avl_get(sn, lex) is None)):
                return xa_umac_scan_eval_syms(rem, out)
            else:
                return xa_umac_scan_eval_syms(rem, cons(sn, out))
        elif (pairp(e) is None):
            return xa_umac_scan_eval_syms(rem, out)
        elif (symbolp(head(e)) is None):
            return xa_umac_scan_eval_syms(xa_umac_push_lex_list(e, lex, rem), out)
        else:
            hd = head(e)
            args = tail(e)
            hn = string_downcase(str(head(e)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_umac_scan_eval_syms(rem, out)
            elif (al_equal(hn, "quasiquote") and pairp(args) and (tail(args) is None)):
                return xa_umac_scan_eval_syms(xa_umac_push_qq_unq([cons(head(args), 0)], lex, rem), out)
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(args)):
                pr = xa_umac_scan_let_bnds(head(args), lex, lex, al_equal(hn, "let*"), rem)
                return xa_umac_scan_eval_syms(xa_umac_push_lex_list(tail(args), tail(pr), head(pr)), out)
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and pairp(args) and pairp(tail(args))):
                nlex = xa_umac_bind_ps_avl(head(args), lex)
                return xa_umac_scan_eval_syms(cons(cons(nth(1, args), lex), xa_umac_push_lex_list(tail(tail(args)), nlex, rem)), out)
            elif (al_equal(hn, "lambda") and pairp(args)):
                nlex = xa_umac_bind_ps_avl(head(args), lex)
                return xa_umac_scan_eval_syms(xa_umac_push_lex_list(tail(args), nlex, rem), out)
            elif (al_equal(hn, "case") and pairp(args)):
                return xa_umac_scan_eval_syms(cons(cons(head(args), lex), xa_umac_scan_case_cls(tail(args), lex, rem)), out)
            elif (al_equal(hn, "match") and pairp(args)):
                return xa_umac_scan_eval_syms(cons(cons(head(args), lex), xa_umac_scan_match_cls(tail(args), None, lex, rem)), out)
            elif al_equal(hn, "recv-match"):
                return xa_umac_scan_eval_syms(xa_umac_scan_match_cls(args, True, lex, rem), out)
            elif (al_truthy(xa_str_in(hn, "if-some", "when-some")) and pairp(args)):
                return xa_umac_scan_eval_syms(xa_umac_scan_some(hn, args, lex, rem), out)
            elif (al_truthy(xa_str_in(hn, "if-match", "when-match")) and pairp(args) and pairp(tail(args))):
                return xa_umac_scan_eval_syms(xa_umac_scan_ifmatch(hn, args, lex, rem), out)
            else:
                return xa_umac_scan_eval_syms(cons(cons(hd, lex), xa_umac_push_lex_list(args, lex, rem)), out)

# Collect all symbols appearing anywhere (including inside quotes/types/vectors) in an AST subtree.
def xa_umac_all_syms_loop(stk, out):
    if (stk is None):
        return out
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            return xa_umac_all_syms_loop(rem, cons(string_downcase(str(e)), out))
        elif pairp(e):
            return xa_umac_all_syms_loop(cons(head(e), cons(tail(e), rem)), out)
        elif vecp(e):
            return xa_umac_all_syms_loop(xa_umac_push_vec(e, 0, al_len(e), rem), out)
        else:
            return xa_umac_all_syms_loop(rem, out)

# Tag symbol names with `t` (type-namespace lookup) for the macro helper reachability worklist.
def xa_umac_tag_type_syms(syms, acc):
    if (syms is None):
        return acc
    else:
        return xa_umac_tag_type_syms(tail(syms), cons(cons(True, head(syms)), acc))

# Tag symbol names with `nil` (value-namespace lookup) for the macro helper reachability worklist.
def xa_umac_tag_val_syms(syms, acc):
    if (syms is None):
        return acc
    else:
        return xa_umac_tag_val_syms(tail(syms), cons(cons(None, head(syms)), acc))

# Collect type-namespace symbols referenced in a `struct` definition's field annotations.
def xa_umac_struct_field_type_syms(fields, acc):
    if (pairp(fields) is None):
        return acc
    else:
        fl = head(fields)
        if (pairp(fl) and pairp(tail(fl))):
            return xa_umac_struct_field_type_syms(tail(fields), xa_umac_tag_type_syms(xa_umac_all_syms_loop([nth(1, fl)], None), acc))
        else:
            return xa_umac_struct_field_type_syms(tail(fields), acc)

# Collect type-namespace symbols referenced in a `data` ADT's variant field annotations.
def xa_umac_data_var_type_syms(vars, acc):
    if (pairp(vars) is None):
        return acc
    else:
        v = head(vars)
        if (pairp(v) and pairp(tail(v))):
            return xa_umac_data_var_type_syms(tail(vars), xa_umac_struct_field_type_syms(tail(v), acc))
        else:
            return xa_umac_data_var_type_syms(tail(vars), acc)

# Collect type-namespace symbols referenced in a function's parameter type annotations.
def xa_umac_param_type_syms(ps, acc):
    if (pairp(ps) is None):
        return acc
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p))):
            return xa_umac_param_type_syms(tail(ps), xa_umac_tag_type_syms(xa_umac_all_syms_loop([nth(1, p)], None), acc))
        else:
            return xa_umac_param_type_syms(tail(ps), acc)

# Queue parameter refinement-predicate expressions so helpers they invoke are pulled into the macro sandbox.
def xa_umac_param_ref_evals(ps, lex, stk):
    if (pairp(ps) is None):
        return stk
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))):
            return xa_umac_param_ref_evals(tail(ps), lex, cons(cons(nth(2, p), lex), stk))
        else:
            return xa_umac_param_ref_evals(tail(ps), lex, stk)

# Check whether a return type annotation carries a refinement predicate.
def xa_umac_ret_ref_p(rt):
    return al_bool((not (tail(xa_split_ret_refinement_in(rt, None, None)) is None)))

# Collect type-namespace symbols referenced inside a return-type annotation.
def xa_umac_ret_type_syms(rt, acc):
    return xa_umac_tag_type_syms(xa_umac_all_syms_loop([rt], None), acc)

# Queue a return-type refinement predicate (with `result` shadowed) for macro helper reachability.
def xa_umac_ret_ref_evals(rt, lex, stk):
    if al_truthy(xa_umac_ret_ref_p(rt)):
        return cons(cons(nth(1, rt), xa_avl_put("result", True, lex)), stk)
    else:
        return stk

# Filter symbols down to ADT constructors so `data` definitions referenced in macro/helper bodies are pulled in.
def xa_umac_filter_data_syms(syms, vmap, acc):
    if (syms is None):
        return acc
    else:
        nm = head(syms)
        hit = xa_avl_get(nm, vmap)
        if ((not (hit is None)) and
            pairp(tail(hit)) and
            symbolp(head(tail(hit))) and
            al_equal(string_downcase(str(head(tail(hit)))), "data")):
            return xa_umac_filter_data_syms(tail(syms), vmap, cons(cons(None, nm), acc))
        else:
            return xa_umac_filter_data_syms(tail(syms), vmap, acc)

# Gather type-annotation, refinement-predicate, and ADT-constructor dependencies of a reachable macro helper form.
def xa_umac_helper_extra_syms(hf, vmap):
    hhd = string_downcase(str(head(hf)))
    if (al_equal(hhd, "struct") or al_equal(hhd, "defstruct")):
        return xa_umac_struct_field_type_syms(tail(tail(hf)), None)
    elif al_equal(hhd, "data"):
        return xa_umac_data_var_type_syms(tail(tail(hf)), None)
    elif al_equal(hhd, "type"):
        return xa_umac_tag_type_syms(xa_umac_all_syms_loop([nth(2, hf)], None), None)
    elif (al_equal(hhd, "def") or
        al_equal(hhd, "defun") or
        al_equal(hhd, "def-") or
        al_equal(hhd, "defun-local")):
        sig = xa_split_defun_sig(tail(tail(tail(hf))))
        hlex = xa_umac_bind_ps_avl(nth(2, hf), None)
        ts1 = xa_umac_param_type_syms(nth(2, hf), None)
        ts2 = (xa_umac_ret_type_syms(nth(1, sig), ts1) if al_truthy(head(sig)) else ts1)
        rstk0 = xa_umac_param_ref_evals(nth(2, hf), hlex, None)
        rstk = (xa_umac_ret_ref_evals(nth(1, sig), hlex, rstk0) if al_truthy(head(sig)) else rstk0)
        rsyms = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(rstk, None), ts2)
        hbody = nth(4, sig)
        return xa_umac_filter_data_syms(xa_umac_all_syms_loop([hbody], None), vmap, rsyms)
    else:
        return None

# Transitive reachability closure finding all pure `def`/`struct`/`data` helpers needed by a macro (failing if it depends on an unexpanded macro).
def xa_umac_reach_loop(todo, vmap, tmap, all_mset, vseen, tseen, forms_acc):
    if (todo is None):
        return cons(True, forms_acc)
    else:
        it = head(todo)
        is_treq = head(it)
        nm = tail(it)
        rem = tail(todo)
        if al_truthy(is_treq):
            if (not (xa_avl_get(nm, tseen) is None)):
                return xa_umac_reach_loop(rem, vmap, tmap, all_mset, vseen, tseen, forms_acc)
            else:
                hit = xa_avl_get(nm, tmap)
                if (hit is None):
                    return xa_umac_reach_loop(rem, vmap, tmap, all_mset, vseen, xa_avl_put(nm, True, tseen), forms_acc)
                else:
                    hf = tail(hit)
                    hnm0 = string_downcase(str((head(nth(1, hf)) if pairp(nth(1, hf)) else nth(1, hf))))
                    already = al_bool((not (xa_avl_get(hnm0, tseen) is None)))
                    tseen1 = xa_avl_put(nm, True, xa_avl_put(hnm0, True, tseen))
                    facc1 = (forms_acc if al_truthy(already) else cons(hf, forms_acc))
                    hsyms = (None if al_truthy(already) else xa_umac_helper_extra_syms(hf, vmap))
                    return xa_umac_reach_loop(xa_rev_prepend(hsyms, rem), vmap, tmap, all_mset, vseen, tseen1, facc1)
        elif (not (xa_avl_get(nm, all_mset) is None)):
            return cons(None, None)
        elif (not (xa_avl_get(nm, vseen) is None)):
            return xa_umac_reach_loop(rem, vmap, tmap, all_mset, vseen, tseen, forms_acc)
        else:
            hit = xa_avl_get(nm, vmap)
            if (hit is None):
                return xa_umac_reach_loop(rem, vmap, tmap, all_mset, xa_avl_put(nm, True, vseen), tseen, forms_acc)
            else:
                hf = tail(hit)
                hhd = string_downcase(str(head(hf)))
                is_type = (
                    al_equal(hhd, "struct") or
                    (al_equal(hhd, "defstruct") or (al_equal(hhd, "data") or al_equal(hhd, "type")))
                )
                hnm0 = string_downcase(str((head(nth(1, hf)) if pairp(nth(1, hf)) else nth(1, hf))))
                vseen1 = (
                    xa_avl_put(nm, True, vseen)
                    if al_truthy(is_type)
                    else xa_avl_put(nm, True, xa_avl_put(hnm0, True, vseen))
                )
                tseen1 = (xa_avl_put(hnm0, True, tseen) if al_truthy(is_type) else tseen)
                already = (
                    al_bool((not (xa_avl_get(hnm0, tseen) is None)))
                    if al_truthy(is_type)
                    else al_bool((not (xa_avl_get(hnm0, vseen) is None)))
                )
                facc1 = (forms_acc if al_truthy(already) else cons(hf, forms_acc))
                is_def = (
                    al_equal(hhd, "def") or
                    (al_equal(hhd, "defun") or (al_equal(hhd, "def-") or al_equal(hhd, "defun-local")))
                )
                hbody = (
                    nth(4, xa_split_defun_sig(tail(tail(tail(hf)))))
                    if (al_truthy(is_def) and (already is None))
                    else None
                )
                hlex = (xa_umac_bind_ps_avl(nth(2, hf), None) if (al_truthy(is_def) and (already is None)) else None)
                hsyms0 = (
                    None
                    if al_truthy(already)
                    else xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, None), None), None)
                )
                hsyms1 = (
                    xa_umac_filter_type_syms(xa_umac_all_syms_loop([hbody], None), tmap, hsyms0)
                    if (al_truthy(is_def) and (already is None))
                    else hsyms0
                )
                hsyms = (None if al_truthy(already) else xa_rev_prepend(xa_umac_helper_extra_syms(hf, vmap), hsyms1))
                return xa_umac_reach_loop(xa_rev_prepend(hsyms, rem), vmap, tmap, all_mset, vseen1, tseen1, facc1)

# Deduplicate reachable helper forms across multiple ready macros in the same expansion wave.
def xa_umac_merge_helpers(hfs, hseen, acc):
    if (hfs is None):
        return cons(hseen, acc)
    else:
        hf = head(hfs)
        hhd = string_downcase(str(head(hf)))
        is_type = (
            al_equal(hhd, "struct") or
            (al_equal(hhd, "defstruct") or (al_equal(hhd, "data") or al_equal(hhd, "type")))
        )
        hnm0 = string_downcase(str((head(nth(1, hf)) if pairp(nth(1, hf)) else nth(1, hf))))
        vs = head(hseen)
        ts = tail(hseen)
        if al_truthy(is_type):
            if (not (xa_avl_get(hnm0, ts) is None)):
                return xa_umac_merge_helpers(tail(hfs), hseen, acc)
            else:
                return xa_umac_merge_helpers(tail(hfs), cons(vs, xa_avl_put(hnm0, True, ts)), cons(hf, acc))
        elif (not (xa_avl_get(hnm0, vs) is None)):
            return xa_umac_merge_helpers(tail(hfs), hseen, acc)
        else:
            return xa_umac_merge_helpers(tail(hfs), cons(xa_avl_put(hnm0, True, vs), ts), cons(hf, acc))

# Validate and collect all top-level `defmacro` definitions, rejecting reserved names, duplicates, capability annotations, and bad params.
def xa_umac_collect_macros(forms, mset, macs):
    if (forms is None):
        return cons(mset, reverse(macs))
    else:
        f = head(forms)
        if al_truthy(xa_umac_form_is_defmacro_p(f)):
            if ((xa_proper_list_p(f) is None) or (xa_list_len(f) < 4) or (symbolp(nth(1, f)) is None)):
                raise RuntimeError("Malformed defmacro: expected (defmacro name (params...) body...)")
            else:
                mnm = string_downcase(str(nth(1, f)))
                body = tail(tail(tail(f)))
                if al_truthy(xa_umac_reserved_p(mnm)):
                    raise RuntimeError(("Cannot define defmacro with reserved name: " + mnm))
                elif (not (xa_avl_get(mnm, mset) is None)):
                    raise RuntimeError(("Duplicate defmacro: " + mnm))
                elif (pairp(tail(body)) and al_truthy(xa_umac_cap_spec_p(head(body)))):
                    raise RuntimeError(("defmacro must be pure; capability annotations are not allowed on " + mnm))
                else:
                    _pchk = xa_umac_parse_params_loop(nth(2, f), None, None, mnm)
                    return xa_umac_collect_macros(tail(forms), xa_avl_put(mnm, True, mset), cons(f, macs))
        else:
            return xa_umac_collect_macros(tail(forms), mset, macs)

# Filter symbol names against `tmap` so type aliases and structs referenced in `defmacro`/helper `let` bindings are pulled into the sandbox.
def xa_umac_filter_type_syms(syms, tmap, acc):
    if (syms is None):
        return acc
    else:
        nm = head(syms)
        if (not (xa_avl_get(nm, tmap) is None)):
            return xa_umac_filter_type_syms(tail(syms), tmap, cons(cons(True, nm), acc))
        else:
            return xa_umac_filter_type_syms(tail(syms), tmap, acc)

# Partition active macros into those ready to compile now (no dependencies on unexpanded macros) and those deferred to later waves.
def xa_umac_split_ready(macs, all_mset, vmap, tmap, ready, defer, hseen, hacc):
    if (macs is None):
        return [reverse(ready), reverse(defer), reverse(hacc)]
    else:
        mf = head(macs)
        body = tail(tail(tail(mf)))
        mlex = xa_umac_bind_ps_avl(nth(2, mf), None)
        all_s = xa_umac_all_syms_loop([body], None)
        bsyms0 = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(body, mlex, None), None), None)
        bsyms1 = xa_umac_filter_data_syms(all_s, vmap, bsyms0)
        bsyms = xa_umac_filter_type_syms(all_s, tmap, bsyms1)
        rr = xa_umac_reach_loop(bsyms, vmap, tmap, all_mset, None, None, None)
        if (head(rr) is None):
            return xa_umac_split_ready(tail(macs), all_mset, vmap, tmap, ready, cons(mf, defer), hseen, hacc)
        else:
            mg = xa_umac_merge_helpers(tail(rr), hseen, hacc)
            return xa_umac_split_ready(tail(macs), all_mset, vmap, tmap, cons(mf, ready), defer, head(mg), tail(mg))

# Generate `let` bindings extracting fixed and `&rest` macro arguments from `__xam_args` inside a compiled macro function.
def xa_umac_build_bnds(fixed, rest_sym, idx, acc):
    if (fixed is None):
        return reverse(
            (
                acc
                if (rest_sym is None)
                else cons([rest_sym, [sym("__xam_drop"), idx, sym("__xam_args")]], acc)
            )
        )
    else:
        return xa_umac_build_bnds(tail(fixed), rest_sym, (idx + 1), cons([head(fixed), [sym("nth"), idx, sym("__xam_args")]], acc))

# Lower one `defmacro` form into a sandbox-runnable `(def __xam_m<idx> (__xam_args __xam_mid) ...)` with arity check and gensym rewrite.
def xa_umac_compile_one(idx, mf):
    mname = string_downcase(str(nth(1, mf)))
    ps = xa_umac_parse_params_loop(nth(2, mf), None, None, mname)
    fixed = head(ps)
    rest_sym = tail(ps)
    nfix = xa_list_len(fixed)
    raw_body = tail(tail(tail(mf)))
    body0 = (head(raw_body) if (tail(raw_body) is None) else cons(sym("progn"), raw_body))
    body1 = xa_umac_rw_gs_eval(body0, None, 0, None)
    bnds = xa_umac_build_bnds(fixed, rest_sym, 0, None)
    inner = (body1 if (bnds is None) else [sym("let"), bnds, body1])
    chk = (
        [
            sym("if"),
            [sym("not"), [sym("fx="), [sym("__xam_len"), sym("__xam_args"), 0], nfix]],
            [sym("error"), ("Macro " + (mname + (" expects " + (str(nfix) + " arg(s)"))))],
            inner
        ]
        if (rest_sym is None)
        else [
            sym("if"),
            [sym("fx<"), [sym("__xam_len"), sym("__xam_args"), 0], nfix],
            [sym("error"), ("Macro " + (mname + (" expects at least " + (str(nfix) + " arg(s)"))))],
            inner
        ]
    )
    fn_sym = string_to_symbol(("__xam_m" + str(idx)))
    return [sym("def"), fn_sym, [sym("__xam_args"), sym("__xam_mid")], chk]

# The `(<sym> . <mod>)` pairs of every private module symbol of `privmap`, in key order.
def xa_umac_priv_pairs(ks, privmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        vh = xa_avl_get(head(ks), privmap)
        return xa_umac_priv_pairs(tail(ks), privmap, (cons(cons(head(ks), tail(vh)), acc) if ((not (vh is None)) and stringp(tail(vh))) else acc))

# True when a table key or value fits one `"\n<key>\t<value>"` line (it holds neither a newline nor a tab).
def xa_umac_line_ok_p(s):
    return (al_bool((string_find(s, "\n", 0) < 0)) and al_bool((string_find(s, "\t", 0) < 0)))

# Pack lookup pairs into `(lines . fallback)`: one `"\n<key>\t<value>\n..."` string (O(1) sandbox AST size) of the pairs a
# line can hold and, in order, the exact quoted pairs of the rest (a `|...|` name with a newline or tab), so the maps
# `__xam_tables` builds are exact for every name and a name can never forge another entry.
def xa_umac_pack_tab(pairs, lines, fb):
    if (pairs is None):
        return cons(("" if (lines is None) else xa_join_rev(cons("\n", lines))), reverse(fb))
    elif (al_truthy(xa_umac_line_ok_p(head(head(pairs)))) and
        al_truthy(xa_umac_line_ok_p(tail(head(pairs))))):
        return xa_umac_pack_tab(tail(pairs), cons(tail(head(pairs)), cons("\t", cons(head(head(pairs)), cons("\n", lines)))), fb)
    else:
        return xa_umac_pack_tab(tail(pairs), lines, cons(head(pairs), fb))

# Collect lowercase names of `defmacro` forms appearing before `__xa_xao_unit_sep__` in an XAO prelude-prefixed wave.
def xa_xao_before_sep_macs(forms, acc):
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and al_equal(head(f), sym("__xa_xao_unit_sep__"))):
            return acc
        elif (al_truthy(xa_umac_form_is_defmacro_p(f)) and pairp(tail(f)) and symbolp(nth(1, f))):
            return xa_xao_before_sep_macs(tail(forms), xa_avl_put(string_downcase(str(nth(1, f))), True, acc))
        else:
            return xa_xao_before_sep_macs(tail(forms), acc)

# Replace the `authcounts` slot of the first `__xa_mod_priv_meta` record in `forms` after ready macros consume their slots.
def xa_mod_update_privmeta(forms, authcounts, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "__xa_mod_priv_meta") and
            pairp(tail(f)) and
            pairp(tail(tail(f)))):
            return xa_append_fast(reverse(cons([sym("__xa_mod_priv_meta"), nth(1, f), authcounts], acc)), tail(forms))
        else:
            return xa_mod_update_privmeta(tail(forms), authcounts, cons(f, acc))

# The walker's lookup dispatchers over the packed tables `ptab` (private symbol -> module) and `mtab` (module macro ->
# module) of xa-umac-pack-tab and the resolution entries `ral` (xa-umac-mres-table): the table data, `__xam_tables`
# (three maps each batch builds once into slot 0 of its gensym-owner map via `__xam_gm0`; the third maps each module
# to its name -> symbol map, which `__xam_mm` pairs with the module) and the O(1) exact, allocation-free
# `__xam_priv_mod`, `__xam_mac_mod` and `__xam_mres_sym` (first occurrence of a key wins).
def xa_umac_tbl_fns(ptab, mtab, ral):
    return [
        [sym("def"), sym("__xam_gm0"), [sym("gm")], [sym("map-put"), sym("gm"), 0, [sym("__xam_tables")]]],
        [
            sym("def"),
            sym("__xam_mm"),
            [sym("m"), sym("gm")],
            [
                sym("cons"),
                sym("m"),
                [sym("__xam_map_lk"), [sym("nth"), 2, [sym("map-get"), sym("gm"), 0]], sym("m")]
            ]
        ],
        [sym("def"), sym("__xam_ptbl"), None, head(ptab)],
        [sym("def"), sym("__xam_pfb"), None, [sym("quote"), tail(ptab)]],
        [sym("def"), sym("__xam_mtbl"), None, head(mtab)],
        [sym("def"), sym("__xam_mfb"), None, [sym("quote"), tail(mtab)]],
        [sym("def"), sym("__xam_ral"), None, [sym("quote"), ral]],
        [
            sym("def"),
            sym("__xam_tables"),
            None,
            [
                sym("list"),
                [
                    sym("__xam_al_map"),
                    [sym("__xam_pfb")],
                    [sym("__xam_tbl_map"), [sym("__xam_ptbl")], 0, [sym("make-map")]]
                ],
                [
                    sym("__xam_al_map"),
                    [sym("__xam_mfb")],
                    [sym("__xam_tbl_map"), [sym("__xam_mtbl")], 0, [sym("make-map")]]
                ],
                [sym("__xam_rmap"), [sym("__xam_ral")], [sym("make-map")]]
            ]
        ],
        [
            sym("def"),
            sym("__xam_priv_mod"),
            [sym("s"), sym("gm")],
            (
                None
                if (al_equal(al_len(head(ptab)), 0) and (tail(ptab) is None))
                else [sym("__xam_map_lk"), [sym("nth"), 0, [sym("map-get"), sym("gm"), 0]], sym("s")]
            )
        ],
        [
            sym("def"),
            sym("__xam_mac_mod"),
            [sym("h"), sym("gm")],
            (
                None
                if (al_equal(al_len(head(mtab)), 0) and (tail(mtab) is None))
                else [sym("__xam_map_lk"), [sym("nth"), 1, [sym("map-get"), sym("gm"), 0]], sym("h")]
            )
        ],
        [
            sym("def"),
            sym("__xam_mres_sym"),
            [sym("mm"), sym("s")],
            (
                None
                if (ral is None)
                else [
                    sym("if"),
                    [sym("null"), [sym("cdr"), sym("mm")]],
                    None,
                    [sym("__xam_map_lk"), [sym("cdr"), sym("mm")], sym("s")]
                ]
            )
        ]
    ]

# Compile a wave of ready macros plus the generated `__xam_is`, `__xam_call`, `__xam_defids`, `__xam_priv_mod`,
# `__xam_mac_mod` and `__xam_mres_sym` (over the resolution entries `ral`, see xa-umac-mres-table) dispatchers,
# consuming `mac:` authcounts and returning `(compiled-fns . updated-authcounts)`. `mmod-acc` collects the reversed
# `(<macro> . <module>)` pairs of module macros.
def xa_umac_compile_ready(ready, idx, fns_acc, disp_acc, is_acc, ids_acc, privmap, hasauth, authcounts, pre_mset, mmod_acc, ral):
    if (ready is None):
        is_fn = [sym("def"), sym("__xam_is"), [sym("h")], cons(sym("or"), reverse(is_acc))]
        disp_fn = [
            sym("def"),
            sym("__xam_call"),
            [sym("h"), sym("a"), sym("m")],
            cons(
                sym("cond"),
                reverse(cons([True, [sym("error"), [sym("cat"), "Unknown macro: ", sym("h")]]], disp_acc))
            )
        ]
        ids_fn = [
            sym("def"),
            sym("__xam_defids"),
            [sym("h")],
            cons(sym("cond"), reverse(cons([True, None], ids_acc)))
        ]
        pks = (None if (privmap is None) else xa_avl_keys_stk([privmap], None))
        ptab = xa_umac_pack_tab((None if (pks is None) else xa_umac_priv_pairs(pks, privmap, None)), None, None)
        mtab = xa_umac_pack_tab(reverse(mmod_acc), None, None)
        tbl_fns = xa_umac_tbl_fns(ptab, mtab, ral)
        return cons(
            xa_append_fast(reverse(fns_acc), cons(is_fn, cons(disp_fn, cons(ids_fn, tbl_fns)))),
            authcounts
        )
    else:
        mf = head(ready)
        mname = string_downcase(str(nth(1, mf)))
        fn_sym = string_to_symbol(("__xam_m" + str(idx)))
        fdef = xa_umac_compile_one(idx, mf)
        dcl = [[sym("equal"), sym("h"), mname], [fn_sym, sym("a"), sym("m")]]
        icl = [sym("equal"), sym("h"), mname]
        mids = xa_umac_mg_ids_loop([tail(tail(tail(mf)))], None)
        idcl = [[sym("equal"), sym("h"), mname], [sym("quote"), mids]]
        is_pre = (al_bool((not (pre_mset is None))) and al_bool((not (xa_avl_get(mname, pre_mset) is None))))
        is_xamp = xa_mod_xam_mangled_p(mname)
        ownm0 = (None if (al_truthy(is_pre) or al_truthy(is_xamp)) else xa_mod_priv_of_fn(mname))
        mkey = (("mac:" + mname) if ((not (ownm0 is None)) and al_truthy(hasauth)) else None)
        mhit = (None if (mkey is None) else xa_avl_get(mkey, authcounts))
        _redef = (
            raise_err(("Module error: identifier cannot contain '/': " + str(nth(1, mf))))
            if ((not (mhit is None)) and (tail(mhit) <= 0))
            else True
        )
        ownm = (ownm0 if ((not (mhit is None)) and (tail(mhit) > 0)) else None)
        ac2 = (authcounts if (ownm is None) else xa_avl_put(mkey, (tail(mhit) - 1), authcounts))
        nmmod = (mmod_acc if (ownm is None) else cons(cons(mname, ownm), mmod_acc))
        return xa_umac_compile_ready(tail(ready), (idx + 1), cons(fdef, fns_acc), cons(dcl, disp_acc), cons(icl, is_acc), cons(idcl, ids_acc), privmap, hasauth, ac2, pre_mset, nmmod, ral)

# `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
# part or an XAO prelude mangling (`__xam_p<n>_...`).
def xa_mres_split(nm):
    sl = xa_mod_last_slash(nm, 0, -1)
    if ((sl < 1) or al_equal((sl + 1), al_len(nm)) or al_truthy(xa_mod_xam_mangled_p(nm))):
        return None
    else:
        return cons(al_sub(nm, 0, sl), al_sub(nm, (sl + 1), al_len(nm)))

# Member part of a lowercase, possibly `<mod>/`-qualified, name.
def xa_mres_member(nm):
    sl = xa_mod_last_slash(nm, 0, -1)
    if (sl < 0):
        return nm
    else:
        return al_sub(nm, (sl + 1), al_len(nm))

# The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
def xa_mres_field_names(s, fields, acc):
    if (not pairp(fields)):
        return acc
    else:
        fs = xa_mac_field_name(head(fields))
        return xa_mres_field_names(s, tail(fields), (
            (
                lambda fnm:
                    cons((s + ("-" + fnm)), cons((s + ("-with-" + fnm)), acc))
            )(string_downcase(str(fs)))
            if (symbolp(fs) and (not (fs is None)))
            else acc
        ))

# The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
def xa_mres_vfield_names(v, fields, acc):
    if (not pairp(fields)):
        return acc
    else:
        fs = xa_mac_field_name(head(fields))
        return xa_mres_vfield_names(v, tail(fields), (
            cons((v + ("-" + string_downcase(str(fs)))), acc)
            if (symbolp(fs) and (not (fs is None)))
            else acc
        ))

# The constructor, predicate and accessor names of data variants, onto `acc`.
def xa_mres_variant_names(vars, acc):
    if (not pairp(vars)):
        return acc
    else:
        v = head(vars)
        vs = (head(v) if pairp(v) else v)
        vn = (xa_mres_member(string_downcase(str(vs))) if (symbolp(vs) and (not (vs is None))) else None)
        return xa_mres_variant_names(tail(vars), (acc if (vn is None) else (xa_mres_vfield_names(vn, tail(v), cons(vn, cons((vn + "-p"), acc))) if pairp(v) else cons(vn, cons((vn + "-p"), acc)))))

# The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition, or
# the helpers a struct/defstruct or data declaration generates.
def xa_mres_form_names(hn, f, nm):
    if (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
        return xa_mres_field_names(nm, tail(tail(f)), [("make-" + nm), (nm + "-p")])
    elif al_equal(hn, "data"):
        return xa_mres_variant_names(tail(tail(f)), [(nm + "-p")])
    else:
        return [nm]

# Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
def xa_mres_put_all(names, acc):
    if (names is None):
        return acc
    elif ((al_len(head(names)) >= 8) and al_equal(al_sub(head(names), 0, 8), "__xa_mh_")):
        return xa_mres_put_all(tail(names), acc)
    else:
        return xa_mres_put_all(tail(names), xa_avl_put(head(names), True, acc))

# Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
# definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
# belongs to no module, so one module's generated definitions never shadow another module's functions.
def xa_mres_index(stk, mods):
    if (stk is None):
        return mods
    else:
        f = head(stk)
        rem = tail(stk)
        hn = (
            string_downcase(str(head(f)))
            if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and pairp(tail(f)))
            else ""
        )
        decl = (
            al_equal(hn, "def") or
            (
                al_equal(hn, "defun") or
                (
                    al_equal(hn, "def-") or
                    (
                        al_equal(hn, "defun-local") or
                        (al_equal(hn, "struct") or (al_equal(hn, "defstruct") or al_equal(hn, "data")))
                    )
                )
            )
        )
        hd = (xa_def_hdr_name(nth(1, f)) if al_truthy(decl) else None)
        sp = (xa_mres_split(string_downcase(str(hd))) if (symbolp(hd) and (not (hd is None))) else None)
        if (al_equal(hn, "progn") and al_truthy(xa_proper_list_p(f))):
            return xa_mres_index(xa_mod_push_any(tail(f), rem), mods)
        elif (sp is None):
            return xa_mres_index(rem, mods)
        else:
            hit = xa_avl_get(head(sp), mods)
            return xa_mres_index(rem, xa_avl_put(
                head(sp),
                xa_mres_put_all(xa_mres_form_names(hn, f, tail(sp)), (None if (hit is None) else tail(hit))),
                mods
            ))

# The set of modules owning a macro of `ready` (by its `<mod>/` name prefix; prelude and XAO-mangled macros have none).
def xa_mres_owners(ready, pre_mset, acc):
    if (ready is None):
        return acc
    else:
        mname = string_downcase(str(nth(1, head(ready))))
        own = (
            None
            if (((not (pre_mset is None)) and (not (xa_avl_get(mname, pre_mset) is None))) or
                al_truthy(xa_mod_xam_mangled_p(mname)))
            else xa_mod_priv_of_fn(mname)
        )
        return xa_mres_owners(tail(ready), pre_mset, (
            acc
            if ((own is None) or al_equal(al_len(own), 0) or al_truthy(xa_sb_has_p(own, acc)))
            else xa_avl_put(own, True, acc)
        ))

# Prepend the `("<name>" . <mod>/<name>)` entry of each name of `ks` of module `m` onto the entry list `acc`.
def xa_mres_pack_names(m, ks, acc):
    if (ks is None):
        return acc
    else:
        return xa_mres_pack_names(m, tail(ks), cons(cons(head(ks), string_to_symbol((m + ("/" + head(ks))))), acc))

# The `(<mod> . entries)` lists of the function names of each module of `ms` (xa-umac-mres-table).
def xa_mres_pack(ms, mods, acc):
    if (ms is None):
        return acc
    else:
        hit = xa_avl_get(head(ms), mods)
        return xa_mres_pack(tail(ms), mods, (
            acc
            if (hit is None)
            else cons(cons(head(ms), xa_mres_pack_names(head(ms), xa_avl_keys_stk([tail(hit)], None), None)), acc)
        ))

# The resolution entries `__xam_mres_sym` reads: for each module owning a ready macro, `(<mod> . entries)` with a
# `("<name>" . <mod>/<name>)` pair per function name (xa-mres-index; the qualified symbol is built here, so no symbol
# constructor runs in the sandbox), or nil when there is none.
def xa_umac_mres_table(forms, ready, pre_mset):
    owners = xa_mres_owners(ready, pre_mset, None)
    if (owners is None):
        return None
    else:
        return xa_mres_pack(xa_avl_keys_stk([owners], None), xa_mres_index(forms, None), None)

# Return the embedded Stage-0 source string of the sandboxed CPS macro-expansion walker (`__xam_ev`, `__xam_co`, hygiene
# checks) and of the expansion-site resolver of module macro output (`__xam_mres_out`, the work-stack `__xam_mr`, which
# runs only when the allocation-free `__xam_mrq` scan finds a name of the module in the output). The symbol walks
# follow list spines in place and stack only nested lists, so they allocate one cell per nested list at most.
def xa_umac_walker_src():
    return xa_join_rev(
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
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda __th_23:
                                                                                                                                                                                                (
                                                                                                                                                                                                    lambda __th_24:
                                                                                                                                                                                                        (
                                                                                                                                                                                                            lambda __th_25:
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    lambda __th_26:
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            lambda __th_27:
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    lambda __th_28:
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            lambda __th_29:
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    lambda __th_30:
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            lambda __th_31:
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    lambda __th_32:
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            lambda __th_33:
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    lambda __th_34:
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            lambda __th_35:
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    lambda __th_36:
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            lambda __th_37:
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    lambda __th_38:
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            lambda __th_39:
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    lambda __th_40:
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            lambda __th_41:
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    lambda __th_42:
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            lambda __th_43:
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    lambda __th_44:
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            lambda __th_45:
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_46:
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_47:
                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_48:
                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_49:
                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_50:
                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_51:
                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_52:
                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_53:
                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_54:
                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_55:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_56:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_57:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_58:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_59:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_60:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_61:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_62:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_63:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_64:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_65:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_66:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_67:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_68:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_69:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_70:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_71:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_72:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_73:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_74:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_75:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_76:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_77:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_78:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_79:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_80:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_81:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_82:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_83:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_84:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_85:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_86:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_87:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_88:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            lambda __th_89:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    lambda __th_90:
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            "(def __xam_expand_batch_flat (pairs start-id start-tot seed-mgs) (let ((r (__xam_expand_batch pairs start-id start-tot seed-mgs))) (list (__xam_flat_l (list (car r)) nil) (nth 1 r) (nth 2 r))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            __th_90
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_flat_l (stk out) (if (null stk) out (let ((x (car stk)) (rem (cdr stk))) (cond ((pairp x) (__xam_flat_l (cons (cdr x) (cons (car x) rem)) (cons 0 out))) ((vecp x) (__xam_flat_l (__xam_push_vec x 0 (len x) rem) (cons (fx+ (len x) 1) out))) (t (__xam_flat_l rem (cons (list x) out)))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_89
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_expand_batch (pairs start-id start-tot seed-mgs) (__xam_expand_batch_l pairs start-id (cons start-tot (__xam_gm0 (__xam_ids_put seed-mgs (__xam_mg_collect (list pairs) (make-map))))) nil))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_88
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_expand_batch_l (pairs mid tot acc) (if (null pairs) (list (reverse acc) mid (car tot)) (let* ((p (car pairs)) (r (__xam_top_loop (list (cdr p)) mid tot nil))) (__xam_expand_batch_l (cdr pairs) (nth 1 r) (nth 2 r) (cons (cons (car p) (car r)) acc)))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_87
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons("(def __xam_mr (x sc m) (__xam_mr_run (list (list 0 x sc)) nil m))\n", __th_86))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_run (wk vs m) (if (null wk) (car vs) (let* ((it (car wk)) (rem (cdr wk)) (k (car it))) (cond ((fx= k 0) (__xam_mr_run (__xam_mr_ex (nth 1 it) (nth 2 it) m rem) vs m)) ((fx= k 1) (__xam_mr_run rem (cons (nth 1 it) vs) m)) ((fx= k 2) (__xam_mr_run rem (__xam_mr_pop (nth 1 it) vs (nth 2 it)) m)) ((fx= k 3) (__xam_mr_run (__xam_mr_qq (nth 1 it) (nth 2 it) (nth 3 it) rem) vs m)) ((fx= k 4) (__xam_mr_run rem (cons (cons (car (cdr vs)) (car vs)) (cdr (cdr vs))) m)) ((fx= k 5) (__xam_mr_run (__xam_mr_xs (nth 1 it) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem)) vs m)) (t (__xam_mr_run (cons (list 1 (car (nth 1 it))) (__xam_mr_xs (cdr (nth 1 it)) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem))) vs m))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_85
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_qq (q d sc wk) (if (null (pairp q)) (cons (list 1 q) wk) (let* ((hd (car q)) (hn (if (and (symbolp hd) (not (null hd))) (string-downcase (str hd)) \"\")) (one (and (pairp (cdr q)) (null (cdr (cdr q)))))) (cond ((and one (or (equal hn \"unquote\") (equal hn \"unquote-splicing\"))) (cons (list 1 hd) (cons (if (fx= d 0) (list 0 (nth 1 q) sc) (list 3 (nth 1 q) (fx- d 1) sc)) (cons (list 2 2 nil) wk)))) ((and one (equal hn \"quasiquote\")) (cons (list 1 hd) (cons (list 3 (nth 1 q) (fx+ d 1) sc) (cons (list 2 2 nil) wk)))) (t (cons (list 3 hd d sc) (cons (list 3 (cdr q) d sc) (cons (list 4) wk))))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_84
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_ex (x sc m wk) (cond ((symbolp x) (cons (list 1 (__xam_mr_sym x sc m)) wk)) ((or (null (pairp x)) (fx< (__xam_len x 0) 0)) (cons (list 1 x) wk)) ((or (null (car x)) (null (symbolp (car x)))) (cons (list 5 x sc) wk)) (t (__xam_mr_form x (string-downcase (str (car x))) sc wk))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_83
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_form (x hn sc wk) (cond ((__xam_mr_opq hn) (cons (list 1 x) wk)) ((equal hn \"quasiquote\") (if (fx= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 3 (nth 1 x) 0 sc) (cons (list 2 2 nil) wk))) (cons (list 1 x) wk))) ((or (equal hn \"let\") (equal hn \"let*\") (equal hn \"par-let\")) (__xam_mr_let x (equal hn \"let*\") sc wk)) ((equal hn \"lambda\") (__xam_mr_lam x sc wk)) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (fx>= (__xam_len x 0) 3) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (cons (list 0 (nth 2 x) sc) (__xam_mr_xs (cdr (cdr (cdr x))) (__xam_bind_ps (nth 1 x) sc) (cons (list 2 (__xam_len x 0) nil) wk))))) (cons (list 1 x) wk))) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (__xam_mr_some x (equal hn \"if-some\") sc wk)) ((or (equal hn \"if-match\") (equal hn \"when-match\")) (__xam_mr_ifm x (equal hn \"if-match\") sc wk)) ((or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (__xam_mr_def x sc wk)) ((equal hn \"cond\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 0 (cons (list 2 (__xam_len x 0) nil) wk)))) ((or (equal hn \"case\") (equal hn \"match\")) (if (fx>= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 0 (nth 1 x) sc) (__xam_mr_clr (reverse (cdr (cdr x))) sc (if (equal hn \"case\") 1 2) (cons (list 2 (__xam_len x 0) nil) wk)))) (cons (list 1 x) wk))) ((equal hn \"recv-match\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 3 (cons (list 2 (__xam_len x 0) nil) wk)))) ((__xam_mr_spf hn) (cons (list 6 x sc) wk)) (t (cons (list 5 x sc) wk))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_82
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_ifm (x isif sc wk) (let ((lx (__xam_len x 0))) (if (fx< lx 4) (cons (list 1 x) wk) (let* ((pat (nth 1 x)) (psc (__xam_pat_lex pat sc)) (rest (cdr (cdr (cdr x))))) (cons (list 1 (car x)) (cons (list 1 pat) (cons (list 0 (nth 2 x) sc) (if (and isif (pairp rest)) (cons (list 0 (car rest) psc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest psc (cons (list 2 lx nil) wk))))))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_81
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_some (x isif sc wk) (let ((lx (__xam_len x 0))) (if (or (fx< lx 3) (null (pairp (nth 1 x)))) (cons (list 1 x) wk) (let ((sp (nth 1 x)) (rest (cdr (cdr x)))) (cond ((and (symbolp (car sp)) (fx= (__xam_len sp 0) 2)) (let ((bsc (__xam_bind_one (car sp) sc))) (cons (list 1 (car x)) (cons (list 1 (car sp)) (cons (list 0 (nth 1 sp) sc) (cons (list 2 2 nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) bsc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest bsc (cons (list 2 lx nil) wk))))))))) ((fx>= (__xam_len sp 0) 0) (__xam_mr_sbn sp sc sc (list (list 1 (car x))) 0 rest isif lx wk)) (t (cons (list 1 x) wk)))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_80
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_sbn (bs osc nsc racc nb rest isif lenx wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) nsc) (__xam_mr_xs (cdr rest) osc (cons (list 2 lenx nil) wk))) (__xam_mr_xs rest nsc (cons (list 2 lenx nil) wk))))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) nsc) (cons (list 1 (car b)) racc))) (fx+ nb 1) rest isif lenx wk) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) rest isif lenx wk)))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_79
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_clr (rcls sc mode wk) (if (null rcls) wk (__xam_mr_clr (cdr rcls) sc mode (__xam_mr_cl (car rcls) sc mode wk))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_78
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_cl (cl sc mode wk) (cond ((fx< (__xam_len cl 0) 1) (cons (list 1 cl) wk)) ((fx= mode 0) (cons (list 5 cl sc) wk)) ((fx= mode 1) (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))) ((and (fx= mode 3) (__xam_mr_aft_p (car cl))) (cons (list 1 (car (car cl))) (cons (list 0 (nth 1 (car cl)) sc) (cons (list 1 (cdr (cdr (car cl)))) (cons (list 4) (cons (list 4) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))))))) (t (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) (__xam_pat_lex (car cl) sc) (cons (list 2 (__xam_len cl 0) nil) wk))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_77
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_aft_p (pat) (and (pairp pat) (symbolp (car pat)) (not (null (car pat))) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_76
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_let (x isstar sc wk) (if (or (fx< (__xam_len x 0) 2) (fx< (__xam_len (nth 1 x) 0) 0)) (cons (list 1 x) wk) (__xam_mr_bn (nth 1 x) sc isstar sc (list (list 1 (car x))) 0 x wk)))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_75
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_bn (bs osc isstar nsc racc nb x wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (__xam_mr_xs (cdr (cdr x)) nsc (cons (list 2 (__xam_len x 0) nil) wk)))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) (if isstar nsc osc)) (cons (list 1 (car b)) racc))) (fx+ nb 1) x wk) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) x wk)))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_74
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_lam (x sc wk) (if (fx< (__xam_len x 0) 2) (cons (list 1 x) wk) (let* ((ps (nth 1 x)) (psc (__xam_bind_ps ps sc)) (aft (cdr (cdr x))) (hasr (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft)))) (tl (__xam_mr_xs (if hasr (cdr (cdr aft)) aft) psc (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasr (cons (list 1 (car aft)) (cons (list 1 (nth 1 aft)) tl)) tl))) (cons (list 1 (car x)) (__xam_mr_ps ps psc tl2)))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_73
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_def (x sc wk) (if (fx< (__xam_len x 0) 3) (cons (list 1 x) wk) (let* ((ps (nth 2 x)) (psc (__xam_bind_ps ps sc)) (rest (cdr (cdr (cdr x)))) (hasr (and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest))))) (aft (if hasr (cdr (cdr rest)) rest)) (hasc (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft)))) (tl (__xam_mr_cb (if hasc (cdr aft) aft) psc nil (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasc (cons (list 1 (car aft)) tl) tl)) (tl3 (if hasr (cons (list 1 (car rest)) (__xam_mr_rt (nth 1 rest) psc tl2)) tl2))) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (__xam_mr_ps ps psc tl3))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_72
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_cb (xs psc racc wk) (if (and (pairp xs) (pairp (cdr xs)) (pairp (car xs)) (symbolp (car (car xs))) (fx>= (__xam_len (car xs) 0) 1) (__xam_mr_ctr (string-downcase (str (car (car xs)))))) (__xam_mr_cb (cdr xs) psc (cons (list 6 (car xs) (if (equal (string-downcase (str (car (car xs)))) \"ensures\") (map-put psc \"result\" t) psc)) racc) wk) (__xam_mr_revon racc (__xam_mr_xs xs psc wk))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_71
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_rt (rt psc wk) (if (__xam_ret_ref_p rt) (cons (list 1 (car rt)) (cons (list 0 (nth 1 rt) (map-put psc \"result\" t)) (cons (list 2 2 nil) wk))) (cons (list 1 rt) wk)))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_70
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_ps (ps psc wk) (if (fx< (__xam_len ps 0) 0) (cons (list 1 ps) wk) (__xam_mr_pr (reverse ps) psc (cons (list 2 (__xam_len ps 0) nil) wk))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_69
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_pr (rps psc wk) (if (null rps) wk (let ((p (car rps))) (__xam_mr_pr (cdr rps) psc (if (and (pairp p) (pairp (cdr p)) (pairp (cdr (cdr p)))) (cons (list 1 (car p)) (cons (list 1 (nth 1 p)) (cons (list 0 (nth 2 p) psc) (cons (list 1 (cdr (cdr (cdr p)))) (cons (list 4) (cons (list 4) (cons (list 4) wk))))))) (cons (list 1 p) wk))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_68
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_pop (n vs acc) (if (fx<= n 0) (cons acc vs) (__xam_mr_pop (fx- n 1) (cdr vs) (cons (car vs) acc))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_67
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons("(def __xam_mr_xs (xs sc wk) (__xam_mr_xr (reverse xs) sc wk))\n", __th_66))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_xr (rxs sc wk) (if (null rxs) wk (__xam_mr_xr (cdr rxs) sc (cons (list 0 (car rxs) sc) wk))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_65
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_revon (racc tl) (if (null racc) tl (__xam_mr_revon (cdr racc) (cons (car racc) tl))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_64
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_ctr (hn) (or (equal hn \"requires\") (equal hn \"ensures\") (equal hn \"decreases\")))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_63
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_spf (hn) (or (equal hn \"if\") (equal hn \"and\") (equal hn \"or\") (equal hn \"progn\") (equal hn \"values\") (equal hn \"with-arena\") (equal hn \"catch-return\") (equal hn \"return-val\") (equal hn \"future\") (equal hn \"->>\") (equal hn \"__xa_while\") (equal hn \"__xa_setq\")))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_62
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mr_opq (hn) (or (equal hn \"quote\") (equal hn \"__xa_vec_lit\") (equal hn \"unquote\") (equal hn \"unquote-splicing\") (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"impl\") (equal hn \"defmacro\") (equal hn \"module\") (equal hn \"import\") (equal hn \"export\") (equal hn \"export-c\") (equal hn \"extern-c\") (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\") (and (fx= (string-find hn \"__xa_\" 0) 0) (fx>= (string-find hn \"meta\" 0) 0))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_61
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mr_sym (s sc m) (if (null s) s (let ((nm (string-downcase (str s)))) (if (map-has sc nm) s (let ((q (__xam_mres_sym m nm))) (if (null q) s q))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_60
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_mres_out (ex hn lex gm) (let ((m (if (map-has lex 0) (map-get lex 0) nil))) (if (and (not (null m)) (equal m (__xam_mac_mod hn gm))) (let ((mm (__xam_mm m gm))) (if (__xam_mrq ex nil mm) (__xam_mr ex lex mm) ex)) ex)))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_59
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_mrq (x stk mm) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_mrq a (cons (cdr x) stk) mm)) ((and (symbolp a) (not (null a)) (not (null (__xam_mres_sym mm (string-downcase (str a)))))) t) (t (__xam_mrq (cdr x) stk mm))))) ((and (symbolp x) (not (null x)) (not (null (__xam_mres_sym mm (string-downcase (str x)))))) t) ((null stk) nil) (t (__xam_mrq (car stk) (cdr stk) mm))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_58
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons("(def __xam_ctx (m) (if (null m) (make-map) (map-put (make-map) 0 m)))\n", __th_57))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_def_ctx (own hdr) (if (not (null own)) own (let ((s (if (pairp hdr) (car hdr) hdr))) (if (or (null s) (null (symbolp s))) nil (let* ((nm (string-downcase (str s))) (i (__xam_lsl nm 0 -1))) (if (or (fx<= i 0) (fx= (string-find (cat nm \"/\") \"/\" (fx+ i 1)) (fx+ i 1)) (fx= (string-find nm \"__xam_\" 0) 0) (fx= (string-find nm \"__xa_mh_\" (fx+ i 1)) (fx+ i 1))) nil (sub nm 0 i)))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_56
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_lsl (s i acc) (let ((j (string-find s \"/\" i))) (if (fx< j 0) acc (__xam_lsl s (fx+ j 1) j))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_55
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons("(def __xam_top_loop (todo mid tot acc) (__xam_tl todo mid tot acc nil))\n", __th_54))
                                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_tl (todo mid tot acc own) (if (null todo) (list (reverse acc) mid tot) (let ((f (car todo)) (rem (cdr todo))) (if (and (pairp f) (symbolp (car f))) (let ((hn (string-downcase (str (car f))))) (cond ((equal hn \"module\") (error \"Macro expansion cannot emit (module ...) declarations\")) ((equal hn \"import\") (error \"Macro expansion cannot emit (import ...) declarations\")) ((equal hn \"defmacro\") (if (and (pairp (cdr f)) (symbolp (nth 1 f)) (__xam_is (string-downcase (str (nth 1 f))))) (__xam_tl rem mid tot acc own) (if (and (__xam_has_mac f) (fx>= (__xam_len f 0) 4)) (let* ((lex (__xam_bind_ps (nth 2 f) (make-map))) (r (__xam_ev_list (cdr (cdr (cdr f))) lex mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (cons (nth 2 f) (car r)))) acc) own)) (__xam_tl rem mid tot (cons f acc) own)))) ((__xam_is hn) (let* ((r (__xam_exp_top_mac f 0 mid tot (__xam_ctx own))) (ef (car r)) (m1 (nth 1 r)) (t1 (nth 2 r))) (if (and (pairp ef) (symbolp (car ef)) (equal (string-downcase (str (car ef))) \"progn\") (fx>= (__xam_len ef 0) 1)) (__xam_tl (append (cdr ef) rem) m1 t1 acc own) (__xam_tl (cons ef rem) m1 t1 acc own)))) ((and (equal hn \"progn\") (fx>= (__xam_len f 0) 1)) (__xam_tl (append (cdr f) rem) mid tot acc own)) ((or (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"export\") (equal hn \"extern-c\") (equal hn \"export-c\") (equal hn \"__xa_struct_meta\") (equal hn \"__xa_data_meta\") (equal hn \"__xa_mod_priv_meta\")) (__xam_tl rem mid tot (cons f acc) own)) ((null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own)) ((and (equal hn \"impl\") (fx>= (__xam_len f 0) 2)) (let* ((r (__xam_tl (cdr (cdr f)) mid tot nil own))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (car r))) acc) own))) ((and (or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (fx>= (__xam_len f 0) 4)) (let* ((ps (nth 2 f)) (lex (__xam_bind_ps ps (__xam_ctx (__xam_def_ctx own (nth 1 f))))) (pr (__xam_exp_ps ps lex mid tot nil)) (rr (__xam_exp_rest (cdr (cdr (cdr f))) lex (nth 1 pr) (nth 2 pr)))) (__xam_tl rem (nth 1 rr) (nth 2 rr) (cons (cons (car f) (cons (nth 1 f) (cons (car pr) (car rr)))) acc) own))) ((and (or (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\")) (fx= (__xam_len f 0) 5)) (let* ((lex (__xam_bind_ps (nth 2 f) (__xam_ctx own))) (r1 (__xam_ev (nth 3 f) lex 0 mid tot nil)) (r2 (__xam_ev (nth 4 f) lex 0 (nth 1 r1) (nth 2 r1) nil))) (__xam_tl rem (nth 1 r2) (nth 2 r2) (cons (list (car f) (nth 1 f) (nth 2 f) (car r1) (car r2)) acc) own))) ((and (equal hn \"__xa_mod_top\") (fx= (__xam_len f 0) 3)) (let* ((own2 (nth 1 f)) (inn (nth 2 f)) (r (__xam_tl (list inn) mid tot nil own2))) (__xam_tl rem (nth 1 r) (nth 2 r) (__xam_wrap_mtop_onto own2 (car r) acc) own))) (t (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own))))) (if (null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own) (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own)))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_53
                                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_exp_rest (rest lex mid tot) (cond ((and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest)))) (let* ((rt (nth 1 rest)) (aft (cdr (cdr rest))) (rt2 (if (__xam_ret_ref_p rt) (let ((r0 (__xam_ev (nth 1 rt) (map-put lex \"result\" t) 0 mid tot nil))) (list (list (car rt) (car r0)) (nth 1 r0) (nth 2 r0))) (list rt mid tot))) (rtv (car rt2)) (m1 (nth 1 rt2)) (t1 (nth 2 rt2))) (if (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft))) (let ((r1 (__xam_ev_list (cdr aft) lex m1 t1 nil))) (list (cons (car rest) (cons rtv (cons (car aft) (car r1)))) (nth 1 r1) (nth 2 r1))) (let ((r1 (__xam_ev_list aft lex m1 t1 nil))) (list (cons (car rest) (cons rtv (car r1))) (nth 1 r1) (nth 2 r1)))))) ((and (pairp rest) (__xam_cap_p (car rest)) (pairp (cdr rest))) (let ((r1 (__xam_ev_list (cdr rest) lex mid tot nil))) (list (cons (car rest) (car r1)) (nth 1 r1) (nth 2 r1)))) (t (__xam_ev_list rest lex mid tot nil))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                                __th_52
                                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_ret_ref_p (rt) (if (and (pairp rt) (fx= (__xam_len rt 0) 2) (pairp (nth 1 rt))) (let ((t0 (car rt)) (p0 (nth 1 rt))) (if (and (symbolp t0) (not (null t0))) (let ((ts (string-downcase (str t0)))) (cond ((or (equal ts \"values\") (equal ts \"fn\") (equal ts \"function\") (equal ts \"struct\") (equal ts \"?\") (equal ts \"tuple\") (equal ts \"record\") (equal ts \"!record\")) nil) ((or (equal ts \"list\") (equal ts \"vec\") (equal ts \"pvec\") (equal ts \"!vec\") (equal ts \"map\") (equal ts \"!map\") (equal ts \"pair\") (equal ts \"future\")) (or (__xam_has_res_l (list p0)) (__xam_pred_head_p p0))) (t t))) t)) nil))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                        __th_51
                                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_pred_head_p (p0) (and (pairp p0) (symbolp (car p0)) (let ((s (string-downcase (str (car p0))))) (or (equal s \"=\") (equal s \"<\") (equal s \">\") (equal s \"<=\") (equal s \">=\") (equal s \"fx=\") (equal s \"fx<\") (equal s \"fx>\") (equal s \"fx<=\") (equal s \"fx>=\") (equal s \"f64=\") (equal s \"f64<\") (equal s \"f64>\") (equal s \"f64<=\") (equal s \"f64>=\") (equal s \"and\") (equal s \"or\") (equal s \"not\") (equal s \"eq\") (equal s \"equal\") (equal s \"null\") (equal s \"pairp\") (equal s \"vecp\") (equal s \"pvecp\") (equal s \"mapp\") (equal s \"numberp\") (equal s \"stringp\") (equal s \"symbolp\") (equal s \"futurep\")))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                                __th_50
                                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_has_res_l (stk) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) \"result\") t (__xam_has_res_l rem))) ((pairp x) (let ((hd (car x))) (if (and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_has_res_l rem) (__xam_has_res_l (cons (car x) (cons (cdr x) rem)))))) (t (__xam_has_res_l rem))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                        __th_49
                                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_exp_ps (ps lex mid tot acc) (if (null ps) (list (reverse acc) mid tot) (let ((p (car ps))) (if (and (pairp p) (fx= (__xam_len p 0) 3)) (let ((r (__xam_ev (nth 2 p) lex 0 mid tot nil))) (__xam_exp_ps (cdr ps) lex (nth 1 r) (nth 2 r) (cons (list (car p) (nth 1 p) (car r)) acc))) (__xam_exp_ps (cdr ps) lex mid tot (cons p acc))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                                __th_48
                                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_wrap_mtop_onto (own xs acc) (if (null xs) acc (__xam_wrap_mtop_onto own (cdr xs) (cons (list '__xa_mod_top own (car xs)) acc))))\n",
                                                                                                                                                                                                                                                                                                                                                                                                        __th_47
                                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_exp_top_mac (f step mid tot lex) (if (and (pairp f) (symbolp (car f)) (__xam_is (string-downcase (str (car f))))) (cond ((fx< (__xam_len f 0) 0) (error (cat \"Malformed macro call: improper argument list in \" (str (car f))))) ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" (str (car f))))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let* ((hn (string-downcase (str (car f)))) (cr (__xam_chk_out (__xam_call hn (cdr f) mid) (cdr f) mid hn (cdr tot)))) (__xam_exp_top_mac (__xam_mres_out (car cr) hn lex (cdr cr)) (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) lex)))) (list f mid tot)))\n",
                                                                                                                                                                                                                                                                                                                                                                                                __th_46
                                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_co (val mid tot kstk) (if (null kstk) (list val mid tot) (let* ((fr (car kstk)) (rem (cdr kstk)) (k (car fr))) (cond ((fx= k 0) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev (car td) (nth 3 fr) 0 mid tot (cons (list 0 nd (cdr td) (nth 3 fr)) rem))))) ((fx= k 1) (__xam_co (append (nth 1 fr) val) mid tot rem)) ((fx= k 2) (__xam_ev_let_step (nth 1 fr) (cons (list (nth 5 fr) val) (nth 2 fr)) (nth 3 fr) (nth 4 fr) (nth 6 fr) (nth 7 fr) (nth 8 fr) mid tot rem)) ((fx= k 3) (__xam_ev_list (nth 3 fr) (nth 4 fr) mid tot (cons (list 1 (list (nth 1 fr) (nth 2 fr) val)) rem))) ((fx= k 4) (__xam_ev_case (nth 2 fr) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 5) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl (nth 3 fr) mid tot (cons (list 5 nd (cdr td) (nth 3 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 6) (let ((nd (cons (cons (nth 3 fr) val) (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) (nth 4 fr) mid tot (cons (list 6 nd (cdr td) (car cl) (nth 4 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 7) (__xam_ev_match (nth 2 fr) nil (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 8) (__xam_ev_list (nth 5 fr) (nth 8 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (nth 3 fr) (list (nth 4 fr) val) (nth 6 fr) (nth 7 fr)) rem))) ((fx= k 9) (let* ((cl (cons (nth 3 fr) (append (nth 4 fr) val))) (nd (cons cl (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 5 fr) (nth 6 fr) mid tot rem)))) ((fx= k 10) (__xam_ev_list (nth 4 fr) (nth 6 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (list (nth 3 fr) val) nil (nth 5 fr) (nth 6 fr)) rem))) ((fx= k 11) (let ((td (nth 2 fr))) (if (null td) (__xam_co (list (nth 1 fr) val) mid tot rem) (__xam_ev_tstep (car td) nil (cdr td) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))))) ((fx= k 12) (let* ((st (if (nth 4 fr) (cons (nth 3 fr) val) val)) (nd (cons st (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_tstep (car td) nd (cdr td) (nth 5 fr) mid tot rem)))) ((fx= k 13) (__xam_qq_ev (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) ((fx= k 14) (__xam_co (cons (nth 1 fr) val) mid tot rem)) ((fx= k 15) (__xam_co (list (nth 1 fr) val) mid tot rem)) ((fx= k 17) (__xam_qq_vec (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) (t (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 3 fr) (nth 4 fr) mid tot rem))))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                        __th_45
                                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                                "(def __xam_ev (expr lex step mid tot kstk) (cond ((null (pairp expr)) (__xam_co expr mid tot kstk)) ((and (fx= step 0) (null (__xam_has_mac expr))) (__xam_co expr mid tot kstk)) ((fx< (__xam_len expr 0) 0) (if (and (symbolp (car expr)) (__xam_is (string-downcase (str (car expr)))) (null (map-has lex (string-downcase (str (car expr)))))) (error (cat \"Malformed macro call: improper argument list in \" (str (car expr)))) (__xam_co expr mid tot kstk))) (t (let ((hd (car expr)) (args (cdr expr))) (if (null (symbolp hd)) (__xam_ev_list expr lex mid tot kstk) (let ((hn (string-downcase (str hd)))) (cond ((or (equal hn \"quote\") (equal hn \"__xa_vec_lit\")) (__xam_co expr mid tot kstk)) ((and (equal hn \"quasiquote\") (pairp args) (null (cdr args))) (__xam_qq_ev (car args) 0 lex mid tot (cons (list 15 hd) kstk))) ((and (__xam_is hn) (null (map-has lex hn))) (cond ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" hn))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let ((cr (__xam_chk_out (__xam_call hn args mid) args mid hn (cdr tot)))) (__xam_ev (__xam_mres_out (car cr) hn lex (cdr cr)) lex (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) kstk))))) ((or (equal hn \"let\") (equal hn \"par-let\")) (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex nil mid tot kstk) (__xam_co expr mid tot kstk))) ((equal hn \"let*\") (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex t mid tot kstk) (__xam_co expr mid tot kstk))) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (and (pairp args) (pairp (cdr args))) (__xam_ev (nth 1 args) lex 0 mid tot (cons (list 3 hd (car args) (cdr (cdr args)) (__xam_bind_ps (car args) lex)) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"lambda\") (if (pairp args) (let ((aft (cdr args)) (blex (__xam_bind_ps (car args) lex))) (if (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft))) (__xam_ev_list (cdr (cdr aft)) blex mid tot (cons (list 1 (list hd (car args) (car aft) (nth 1 aft))) kstk)) (__xam_ev_list aft blex mid tot (cons (list 1 (list hd (car args))) kstk)))) (__xam_co expr mid tot kstk))) ((equal hn \"cond\") (__xam_ev_cond args lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"case\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 4 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"match\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 7 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"recv-match\") (__xam_ev_match args t lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"->>\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 11 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((and (pairp args) (or (equal hn \"if-some\") (equal hn \"when-some\") (equal hn \"if-match\") (equal hn \"when-match\"))) (let ((r (__xam_ev_bf hn hd args lex mid tot))) (__xam_co (car r) (nth 1 r) (nth 2 r) kstk))) (t (__xam_ev_list args lex mid tot (cons (list 1 (list hd)) kstk))))))))))\n",
                                                                                                                                                                                                                                                                                                                                                                                __th_44
                                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                                        "(def __xam_ev_tstep (st done rest lex mid tot kstk) (if (and (pairp st) (fx>= (__xam_len st 0) 1)) (if (symbolp (car st)) (__xam_ev_list (cdr st) lex mid tot (cons (list 12 done rest (car st) t lex) kstk)) (__xam_ev_list st lex mid tot (cons (list 12 done rest nil nil lex) kstk))) (__xam_co st mid tot (cons (list 12 done rest nil nil lex) kstk))))\n",
                                                                                                                                                                                                                                                                                                                                                                        __th_43
                                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                                "(def __xam_ev_match (cls isrecv lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (__xam_ev_match_cl (car cls) nil (cdr cls) isrecv lex mid tot kstk)))\n",
                                                                                                                                                                                                                                                                                                                                                                __th_42
                                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                                        "(def __xam_ev_match_cl (cl done rest isrecv lex mid tot kstk) (if (or (null (pairp cl)) (fx< (__xam_len cl 0) 2)) (__xam_co cl mid tot (cons (list 16 done rest isrecv lex) kstk)) (let ((pat (car cl)) (crem (cdr cl))) (cond ((and isrecv (pairp pat) (symbolp (car pat)) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))) (__xam_ev (nth 1 pat) lex 0 mid tot (cons (list 10 done rest (car pat) crem isrecv lex) kstk))) (t (let* ((pdr (__xam_pd pat lex mid tot)) (pat (car pdr)) (mid (nth 1 pdr)) (tot (nth 2 pdr)) (nlex (__xam_pat_lex pat lex))) (if (and (symbolp (car crem)) (equal (string-downcase (str (car crem))) \":when\") (pairp (cdr crem)) (pairp (cdr (cdr crem)))) (__xam_ev (nth 1 crem) nlex 0 mid tot (cons (list 8 done rest pat (car crem) (cdr (cdr crem)) isrecv lex nlex) kstk)) (__xam_ev_list crem nlex mid tot (cons (list 9 done rest pat nil isrecv lex) kstk)))))))))\n",
                                                                                                                                                                                                                                                                                                                                                        __th_41
                                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                                "(def __xam_ev_case (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) lex mid tot (cons (list 6 nil (cdr cls) (car cl) lex) kstk)) (__xam_co cls mid tot kstk)))))\n",
                                                                                                                                                                                                                                                                                                                                                __th_40
                                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                                        "(def __xam_ev_cond (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl lex mid tot (cons (list 5 nil (cdr cls) lex) kstk)) (__xam_co cls mid tot kstk)))))\n",
                                                                                                                                                                                                                                                                                                                                        __th_39
                                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                                "(def __xam_ev_let (hd bnds body lex is-star mid tot kstk) (if (or (null bnds) (null (pairp bnds))) (__xam_ev_list body lex mid tot (cons (list 1 (list hd bnds)) kstk)) (__xam_ev_let_step hd nil bnds body lex is-star lex mid tot kstk)))\n",
                                                                                                                                                                                                                                                                                                                                __th_38
                                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                                        "(def __xam_ev_let_step (hd nd td body blex is-st olex mid tot kstk) (if (null td) (__xam_ev_list body blex mid tot (cons (list 1 (list hd (reverse nd))) kstk)) (let ((b0 (car td)) (nlex (if is-st blex olex))) (cond ((and (pairp b0) (fx= (__xam_len b0 0) 2)) (__xam_ev (nth 1 b0) nlex 0 mid tot (cons (list 2 hd nd (cdr td) body (car b0) (__xam_bind_one (car b0) blex) is-st olex) kstk))) ((and (pairp b0) (fx= (__xam_len b0 0) 1)) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one (car b0) blex) is-st olex mid tot kstk)) ((symbolp b0) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one b0 blex) is-st olex mid tot kstk)) (t (__xam_ev_list body blex mid tot (cons (list 1 (list hd (append (reverse nd) td))) kstk)))))))\n",
                                                                                                                                                                                                                                                                                                                        __th_37
                                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                                "(def __xam_ev_list (xs lex mid tot kstk) (if (null xs) (__xam_co nil mid tot kstk) (__xam_ev (car xs) lex 0 mid tot (cons (list 0 nil (cdr xs) lex) kstk))))\n",
                                                                                                                                                                                                                                                                                                                __th_36
                                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                                        "(def __xam_qq_ev (form depth lex mid tot kstk) (if (null (pairp form)) (__xam_co form mid tot kstk) (let ((hd (car form)) (tl (cdr form))) (cond ((and (symbolp hd) (equal (string-downcase (str hd)) \"__xa_vec_lit\")) (__xam_qq_vec tl depth lex mid tot (cons (list 14 hd) kstk))) ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"unquote\") (equal (string-downcase (str hd)) \"unquote-splicing\")) (pairp tl) (null (cdr tl))) (if (fx= depth 0) (__xam_ev (car tl) lex 0 mid tot (cons (list 15 hd) kstk)) (__xam_qq_ev (car tl) (fx- depth 1) lex mid tot (cons (list 15 hd) kstk)))) ((and (symbolp hd) (equal (string-downcase (str hd)) \"quasiquote\") (pairp tl) (null (cdr tl))) (__xam_qq_ev (car tl) (fx+ depth 1) lex mid tot (cons (list 15 hd) kstk))) (t (__xam_qq_ev hd depth lex mid tot (cons (list 13 tl depth lex) kstk)))))))\n",
                                                                                                                                                                                                                                                                                                        __th_35
                                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                                "(def __xam_qq_vec (xs depth lex mid tot kstk) (if (null (pairp xs)) (__xam_co xs mid tot kstk) (__xam_qq_ev (car xs) depth lex mid tot (cons (list 17 (cdr xs) depth lex) kstk))))\n",
                                                                                                                                                                                                                                                                                                __th_34
                                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                                        "(def __xam_cap_p (x) (or (and (symbolp x) (fx> (len (str x)) 1) (fx= (at (str x) 0) 33)) (and (pairp x) (symbolp (car x)) (fx> (len (str (car x))) 1) (fx= (at (str (car x)) 0) 33))))\n",
                                                                                                                                                                                                                                                                                        __th_33
                                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                                "(def __xam_pd_it (its lex mid tot acc) (if (null (pairp its)) (list (append (reverse acc) its) mid tot) (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((fx= n 4) (let ((r (__xam_ev (nth 3 it) lex 0 mid tot nil))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (nth 2 it) (car r)) acc)))) ((fx= n 3) (let ((r (__xam_pd (nth 2 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (car r)) acc)))) ((fx= n 2) (let ((r (__xam_pd (nth 1 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (car r)) acc)))) (t (__xam_pd_it (cdr its) lex mid tot (cons it acc)))))))\n",
                                                                                                                                                                                                                                                                                __th_32
                                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                                        "(def __xam_pd_l (xs lex mid tot acc) (if (null (pairp xs)) (list (append (reverse acc) xs) mid tot) (let ((r (__xam_pd (car xs) lex mid tot))) (__xam_pd_l (cdr xs) lex (nth 1 r) (nth 2 r) (cons (car r) acc)))))\n",
                                                                                                                                                                                                                                                                        __th_31
                                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                                "(def __xam_pd (p lex mid tot) (cond ((null (pairp p)) (list p mid tot)) ((null (symbolp (car p))) (__xam_pd_l p lex mid tot nil)) ((or (equal (string-downcase (str (car p))) \"quote\") (equal (str (car p)) \"__xa_vec_lit\")) (list p mid tot)) ((equal (string-downcase (str (car p))) \"record\") (__xam_pd_it (cdr p) lex mid tot (list (car p)))) ((and (equal (str (car p)) \":\") (fx= (__xam_len p 0) 3)) (let ((r (__xam_pd (nth 1 p) lex mid tot))) (list (list (car p) (car r) (nth 2 p)) (nth 1 r) (nth 2 r)))) (t (__xam_pd_l p lex mid tot nil))))\n",
                                                                                                                                                                                                                                                                __th_30
                                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                                        "(def __xam_pat_lex (pat lex) (if (and (symbolp pat) (equal (string-downcase (str pat)) \"else\")) lex (__xam_pat_lex_l (list pat) lex)))\n",
                                                                                                                                                                                                                                                        __th_29
                                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                                "(def __xam_ev_bf (hn hd args lex mid tot) (cond ((null (pairp (car args))) (list (cons hd args) mid tot)) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (let* ((spec (car args)) (single (symbolp (car spec))) (r (__xam_ev_bs (if single (list spec) spec) lex mid tot nil)) (nspec (if single (car (car r)) (car r))) (nlex (nth 1 r)) (rest (cdr args))) (if (equal hn \"if-some\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 2 r) (nth 3 r) nil) (list nil (nth 2 r) (nth 3 r)))) (er (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons nspec (if (pairp rest) (cons (car tr) (car er)) rest))) (nth 1 er) (nth 2 er))) (let ((br (__xam_ev_list rest nlex (nth 2 r) (nth 3 r) nil))) (list (cons hd (cons nspec (car br))) (nth 1 br) (nth 2 br)))))) ((null (pairp (cdr args))) (list (cons hd args) mid tot)) (t (let* ((pdr (__xam_pd (car args) lex mid tot)) (pat (car pdr)) (nlex (__xam_pat_lex pat lex)) (er (__xam_ev (nth 1 args) lex 0 (nth 1 pdr) (nth 2 pdr) nil)) (rest (cdr (cdr args)))) (if (equal hn \"if-match\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 1 er) (nth 2 er) nil) (list nil (nth 1 er) (nth 2 er)))) (el (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons pat (cons (car er) (if (pairp rest) (cons (car tr) (car el)) rest)))) (nth 1 el) (nth 2 el))) (let ((br (__xam_ev_list rest nlex (nth 1 er) (nth 2 er) nil))) (list (cons hd (cons pat (cons (car er) (car br)))) (nth 1 br) (nth 2 br))))))))\n",
                                                                                                                                                                                                                                                __th_28
                                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                                        "(def __xam_ev_bs (bs lex mid tot acc) (if (null (pairp bs)) (list (reverse acc) lex mid tot) (let ((b (car bs))) (if (and (pairp b) (pairp (cdr b))) (let* ((r (__xam_ev (nth 1 b) lex 0 mid tot nil)) (x (if (pairp (car b)) (car (car b)) (car b))) (nlex (if (and (symbolp x) (not (null x))) (map-put lex (string-downcase (str x)) t) lex))) (__xam_ev_bs (cdr bs) nlex (nth 1 r) (nth 2 r) (cons (list (car b) (car r)) acc))) (__xam_ev_bs (cdr bs) lex mid tot (cons b acc))))))\n",
                                                                                                                                                                                                                                        __th_27
                                                                                                                                                                                                                                    ))
                                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                                "(def __xam_pat_rec (its rem) (if (null (pairp its)) rem (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((and (fx= n 1) (symbolp (car it))) (__xam_pat_rec (cdr its) (cons (string-to-symbol (string-downcase (let ((ks (str (car it)))) (if (and (> (len ks) 0) (fx= (at ks 0) 58)) (sub ks 1 (len ks)) ks)))) rem))) ((fx= n 2) (__xam_pat_rec (cdr its) (cons (nth 1 it) rem))) ((or (fx= n 3) (fx= n 4)) (__xam_pat_rec (cdr its) (cons (nth 2 it) rem))) (t (__xam_pat_rec (cdr its) rem))))))\n",
                                                                                                                                                                                                                                __th_26
                                                                                                                                                                                                                            ))
                                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                                        "(def __xam_pat_lex_l (stk lex) (if (null stk) lex (let ((p (car stk)) (rem (cdr stk))) (cond ((or (null p) (eq p t) (numberp p) (stringp p)) (__xam_pat_lex_l rem lex)) ((symbolp p) (let ((s (string-downcase (str p)))) (if (equal s \"_\") (__xam_pat_lex_l rem lex) (__xam_pat_lex_l rem (map-put lex s t))))) ((pairp p) (let ((hd (car p))) (cond ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_pat_lex_l rem lex)) ((and (symbolp hd) (equal (string-downcase (str hd)) \"record\")) (__xam_pat_lex_l (__xam_pat_rec (cdr p) rem) lex)) ((and (symbolp hd) (equal (str hd) \":\") (fx= (__xam_len p 0) 3)) (__xam_pat_lex_l (cons (nth 1 p) rem) lex)) (t (__xam_pat_lex_l (__xam_push_all (cdr p) rem) lex))))) (t (__xam_pat_lex_l rem lex))))))\n",
                                                                                                                                                                                                                        __th_25
                                                                                                                                                                                                                    ))
                                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                                "(def __xam_push_all (xs stk) (cond ((null xs) stk) ((pairp xs) (__xam_push_all (cdr xs) (cons (car xs) stk))) (t (cons xs stk))))\n",
                                                                                                                                                                                                                __th_24
                                                                                                                                                                                                            ))
                                                                                                                                                                                                )(cons(
                                                                                                                                                                                                        "(def __xam_bind_ps (ps lex) (if (null ps) lex (if (pairp ps) (__xam_bind_ps (cdr ps) (__xam_bind_one (car ps) lex)) (__xam_bind_one ps lex))))\n",
                                                                                                                                                                                                        __th_23
                                                                                                                                                                                                    ))
                                                                                                                                                                                        )(cons(
                                                                                                                                                                                                "(def __xam_bind_one (p lex) (let ((s (if (pairp p) (car p) p))) (if (and (symbolp s) (not (null s))) (let ((sn (string-downcase (str s)))) (if (equal sn \"&rest\") lex (map-put lex sn t))) lex)))\n",
                                                                                                                                                                                                __th_22
                                                                                                                                                                                            ))
                                                                                                                                                                                )(cons("(def __xam_has_mac (x) (__xam_has_loop x nil))\n", __th_21))
                                                                                                                                                                        )(cons(
                                                                                                                                                                                "(def __xam_has_loop (x rem) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_has_loop a (cons (cdr x) rem))) ((and (symbolp a) (__xam_is (string-downcase (str a)))) t) (t (__xam_has_loop (cdr x) rem))))) ((and (symbolp x) (__xam_is (string-downcase (str x)))) t) ((null rem) nil) (t (__xam_has_loop (car rem) (cdr rem)))))\n",
                                                                                                                                                                                __th_20
                                                                                                                                                                            ))
                                                                                                                                                                )(cons(
                                                                                                                                                                        "(def __xam_chk_out (ex args mid hn gm) (cons ex (__xam_chk_out_l (list ex) args mid 0 hn gm)))\n",
                                                                                                                                                                        __th_19
                                                                                                                                                                    ))
                                                                                                                                                        )(cons(
                                                                                                                                                                "(def __xam_chk_out_l (stk args mid am hn gm) (if (null stk) gm (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (let ((s (string-downcase (str x)))) (cond ((and (fx>= (len s) 5) (or (string-eq-at s 0 \"__xa_\") (and (fx>= (len s) 6) (string-eq-at s 0 \"__xam_\")))) (error (cat \"Macro output cannot emit internal symbol \" (str x)))) ((let ((pm (__xam_priv_mod s gm))) (and (not (null pm)) (not (equal pm (__xam_mac_mod hn gm))) (null (__xam_sym_in_l (list args) s)))) (let ((pm (__xam_priv_mod s gm))) (error (cat \"Module error: symbol \" (cat (sub s (fx+ (len pm) 1) (len s)) (cat \" is not exported by module \" pm)))))) ((and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\")) (let ((id (__xam_mgid_l s 5 (len s) 0))) (cond ((< id 0) (__xam_chk_out_l rem args mid am hn gm)) ((= id mid) (__xam_chk_out_l rem args mid am hn (map-put gm s mid))) (t (let ((am2 (if (numberp am) (__xam_ids_put (__xam_defids hn) (__xam_mg_collect (list args) (make-map))) am))) (cond ((map-has am2 s) (__xam_chk_out_l rem args mid am2 hn gm)) ((and (__xam_derived s am2 7 (len s)) (let ((ow (map-get gm s))) (or (null ow) (equal ow mid)))) (__xam_chk_out_l rem args mid am2 hn (map-put gm s mid))) (t (error (cat \"Macro output cannot emit reserved gensym symbol \" (str x)))))))))) (t (__xam_chk_out_l rem args mid am hn gm))))) ((pairp x) (if (and (symbolp (car x)) (let ((sh (string-downcase (str (car x))))) (or (equal sh \"__xa_vec_lit\") (__xam_ok_bi sh)))) (__xam_chk_out_l (cons (cdr x) rem) args mid am hn gm) (__xam_chk_out_l (cons (car x) (cons (cdr x) rem)) args mid am hn gm))) ((vecp x) (__xam_chk_out_l (__xam_push_vec x 0 (len x) rem) args mid am hn gm)) ((or (null x) (numberp x) (f64p x) (stringp x)) (__xam_chk_out_l rem args mid am hn gm)) (t (error (cat \"Macro output cannot contain a value with no source syntax: \" (format-sexp x))))))))\n",
                                                                                                                                                                __th_18
                                                                                                                                                            ))
                                                                                                                                                )(cons(
                                                                                                                                                        "(def __xam_sym_in_l (stk target) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) target) t (__xam_sym_in_l rem target))) ((pairp x) (__xam_sym_in_l (cons (car x) (cons (cdr x) rem)) target)) ((vecp x) (__xam_sym_in_l (__xam_push_vec x 0 (len x) rem) target)) (t (__xam_sym_in_l rem target))))))\n",
                                                                                                                                                        __th_17
                                                                                                                                                    ))
                                                                                                                                        )(cons(
                                                                                                                                                "(def __xam_rmap (rl mp) (if (null rl) mp (__xam_rmap (cdr rl) (if (map-has mp (car (car rl))) mp (map-put mp (car (car rl)) (__xam_al_map (cdr (car rl)) (make-map)))))))\n",
                                                                                                                                                __th_16
                                                                                                                                            ))
                                                                                                                                )(cons("(def __xam_map_lk (mp k) (if (map-has mp k) (map-get mp k) nil))\n", __th_15))
                                                                                                                        )(cons(
                                                                                                                                "(def __xam_al_map (al mp) (if (null al) mp (__xam_al_map (cdr al) (if (map-has mp (car (car al))) mp (map-put mp (car (car al)) (cdr (car al)))))))\n",
                                                                                                                                __th_14
                                                                                                                            ))
                                                                                                                )(cons(
                                                                                                                        "(def __xam_tbl_map (tbl i mp) (let ((e (string-find tbl \"\\n\" (fx+ i 1)))) (if (fx< e 0) mp (let ((tb (string-find tbl \"\\t\" (fx+ i 1)))) (if (or (fx< tb 0) (fx> tb e)) (__xam_tbl_map tbl e mp) (let ((k (sub tbl (fx+ i 1) tb))) (__xam_tbl_map tbl e (if (map-has mp k) mp (map-put mp k (sub tbl (fx+ tb 1) e))))))))))\n",
                                                                                                                        __th_13
                                                                                                                    ))
                                                                                                        )(cons(
                                                                                                                "(def __xam_ok_bi (sh) (and (fx> (len sh) 7) (string-eq-at sh 0 \"__xa_b_\") (let ((bn (sub sh 7 (len sh)))) (and (fx< (string-find bn \"|\" 0) 0) (fx>= (string-find \"|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|\" (cat \"|\" (cat bn \"|\")) 0) 0)))))\n",
                                                                                                                __th_12
                                                                                                            ))
                                                                                                )(cons(
                                                                                                        "(def __xam_derived (s am i n) (cond ((fx>= i n) nil) ((let ((c (at s i))) (not (or (and (fx>= c 48) (fx<= c 57)) (and (fx>= c 97) (fx<= c 122)) (and (fx>= c 65) (fx<= c 90))))) (if (map-has am (sub s 0 i)) t (__xam_derived s am (fx+ i 1) n))) (t (__xam_derived s am (fx+ i 1) n))))\n",
                                                                                                        __th_11
                                                                                                    ))
                                                                                        )(cons(
                                                                                                "(def __xam_ids_put (ids am) (if (null ids) am (__xam_ids_put (cdr ids) (map-put am (car ids) t))))\n",
                                                                                                __th_10
                                                                                            ))
                                                                                )(cons(
                                                                                        "(def __xam_mg_collect (stk am) (if (null stk) am (__xam_mgc (car stk) (cdr stk) am)))\n",
                                                                                        __th_9
                                                                                    ))
                                                                        )(cons(
                                                                                "(def __xam_mgc (x rem am) (cond ((pairp x) (let ((a (car x))) (if (or (pairp a) (vecp a)) (__xam_mgc a (cons (cdr x) rem) am) (__xam_mgc (cdr x) rem (__xam_mg_add a am))))) ((vecp x) (let ((r2 (__xam_push_vec x 0 (len x) rem))) (if (null r2) am (__xam_mgc (car r2) (cdr r2) am)))) ((null rem) (__xam_mg_add x am)) (t (__xam_mgc (car rem) (cdr rem) (__xam_mg_add x am)))))\n",
                                                                                __th_8
                                                                            ))
                                                                )(cons(
                                                                        "(def __xam_mg_add (x am) (if (symbolp x) (let ((s (string-downcase (str x)))) (if (and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\") (>= (__xam_mgid_l s 5 (len s) 0) 0)) (map-put am s t) am)) am))\n",
                                                                        __th_7
                                                                    ))
                                                        )(cons(
                                                                "(def __xam_mgid_l (s i n acc) (if (fx>= i n) -1 (let ((c (at s i))) (cond ((fx= c 95) (if (fx> i 5) acc -1)) ((and (fx>= c 48) (fx<= c 57)) (__xam_mgid_l s (fx+ i 1) n (+ (* acc 10) (fx- c 48)))) (t -1)))))\n",
                                                                __th_6
                                                            ))
                                                )(cons(
                                                        "(def __xam_push_vec (v i n stk) (if (fx>= i n) stk (__xam_push_vec v (fx+ i 1) n (cons (at v i) stk))))\n",
                                                        __th_5
                                                    ))
                                        )(cons(
                                                "(def __xam_drop (n xs) (if (or (fx<= n 0) (null xs)) xs (__xam_drop (fx- n 1) (cdr xs))))\n",
                                                __th_4
                                            ))
                                )(cons(
                                        "(def __xam_spl (x) (if (fx< (__xam_len x 0) 0) (error (cat \"unquote-splicing: expected proper list, got \" (format-sexp x))) x))\n",
                                        __th_3
                                    ))
                        )(cons(
                                "(def __xam_len (xs acc) (if (null xs) acc (if (pairp xs) (__xam_len (cdr xs) (fx+ acc 1)) -1)))\n",
                                __th_2
                            ))
                )(cons("(def __xam_mg (mid pfx) (sym (cat \"__mg_\" (str mid) \"_\" pfx)))\n", __th_1))
        )(None)
    )

# True when the bytes of `s` from `i` to `n` are all ASCII digits.
def xa_umac_digits_p(s, i, n):
    if (i >= n):
        return True
    elif ((al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xa_umac_digits_p(s, al_wrap((i + 1)), n)
    else:
        return None

# True for `__xam_m<digits>`, the name of a compiled user macro (xa-umac-compile-one).
def xa_umac_mac_fn_name_p(nm):
    return (
        (xa_umac_digits_p(nm, 7, al_len(nm)) if al_equal(al_sub(nm, 0, 7), "__xam_m") else None)
        if (al_len(nm) > 7)
        else None
    )

# True when `x` is a proper list headed by the symbol named `name` (lowercase).
def xa_umac_shd_head_p(x, name):
    return (
        (
            (
                (al_equal(string_downcase(str(head(x))), name) if al_truthy(xa_proper_list_p(x)) else None)
                if (not (head(x) is None))
                else None
            )
            if symbolp(head(x))
            else None
        )
        if pairp(x)
        else None
    )

# True when `ps` is a proper list of symbols (a parameter list).
def xa_umac_shd_syms_p(ps):
    if (ps is None):
        return True
    elif (pairp(ps) and symbolp(head(ps))):
        return xa_umac_shd_syms_p(tail(ps))
    else:
        return None

# Add the lowercase names of the symbols of the list `ps` to the set `bnd`.
def xa_umac_shd_bind(ps, bnd):
    if (pairp(ps) is None):
        return bnd
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        return xa_umac_shd_bind(tail(ps), xa_avl_put(string_downcase(str(head(ps))), True, bnd))
    else:
        return xa_umac_shd_bind(tail(ps), bnd)

# Add the lowercase binder names of the `(name init)` bindings `bs` to the set `bnd`.
def xa_umac_shd_bind_bs(bs, bnd):
    if (bs is None):
        return bnd
    else:
        return xa_umac_shd_bind_bs(tail(bs), xa_umac_shd_bind([head(head(bs))], bnd))

# True when `bs` is a proper list of `(name init)` bindings.
def xa_umac_shd_bnds_ok_p(bs):
    if (bs is None):
        return True
    elif (pairp(bs) and
        pairp(head(bs)) and
        al_truthy(xa_proper_list_p(head(bs))) and
        al_num_eq(xa_list_len(head(bs)), 2) and
        symbolp(head(head(bs))) and
        (not (head(head(bs)) is None))):
        return xa_umac_shd_bnds_ok_p(tail(bs))
    else:
        return None

# True when every clause of `cls` is a proper list of at least one form.
def xa_umac_shd_cls_ok_p(cls):
    if (cls is None):
        return True
    elif (pairp(cls) and pairp(head(cls)) and al_truthy(xa_proper_list_p(head(cls)))):
        return xa_umac_shd_cls_ok_p(tail(cls))
    else:
        return None

# Reverse the list `racc` onto `tl`.
def xa_umac_shd_revon(racc, tl):
    if (racc is None):
        return tl
    else:
        return xa_umac_shd_revon(tail(racc), cons(head(racc), tl))

# The `(0 x bnd)` work items of the expressions `xs`, in order, before `tail` (see xa-umac-shd-run).
def xa_umac_shd_seq(xs, bnd, tail_2):
    if (xs is None):
        return tail_2
    else:
        return xa_umac_shd_revon(xa_umac_shd_seq_rev(xs, bnd, None), tail_2)

# The `(0 x bnd)` work items of `xs` in reverse order.
def xa_umac_shd_seq_rev(xs, bnd, acc):
    if (xs is None):
        return acc
    else:
        return xa_umac_shd_seq_rev(tail(xs), bnd, cons([0, head(xs), bnd], acc))

# Work items rebuilding the `(name init)` bindings `bs` before `tail`: each initializer sees `bnd` plus, when `star`
# (`let*`), the earlier binders.
def xa_umac_shd_bwk(bs, star, bnd, racc, tail_2):
    if (bs is None):
        return xa_umac_shd_revon(racc, tail_2)
    else:
        b = head(bs)
        return xa_umac_shd_bwk(tail(bs), star, (xa_umac_shd_bind([head(b)], bnd) if al_truthy(star) else bnd), cons([2, 2], cons([0, nth(1, b), bnd], cons([1, head(b)], racc))), tail_2)

# Work items rebuilding the clauses `cls` (all proper lists) before `tail`; with `keyed` (`case`) a clause's first
# element is data.
def xa_umac_shd_cls(rcls, keyed, bnd, tail_2):
    if (rcls is None):
        return tail_2
    else:
        cl = head(rcls)
        return xa_umac_shd_cls(tail(rcls), keyed, bnd, (
            cons([1, head(cl)], xa_umac_shd_seq(tail(cl), bnd, cons([2, xa_list_len(cl)], tail_2)))
            if al_truthy(keyed)
            else xa_umac_shd_seq(cl, bnd, cons([2, xa_list_len(cl)], tail_2))
        ))

# Queue the rewrite of expression `x` (local names `bnd` bound) onto `wk`. Calls of builtins, `__xam_` functions and
# `__xa_b_` aliases and the forms `if`/`and`/`or`/`when`/`unless`/`progn`, `let`/`let*`/`par-let` with `(name init)`
# bindings, `lambda` with a plain parameter list, `cond` and `case` are rewritten; a shadowed builtin head that no
# local binds becomes its alias. Every other form is kept as written.
def xa_umac_shd_ex(x, bnd, snames, wk):
    if ((pairp(x) is None) or
        (symbolp(head(x)) is None) or
        (head(x) is None) or
        (xa_proper_list_p(x) is None)):
        return cons([1, x], wk)
    else:
        hn = string_downcase(str(head(x)))
        n = xa_list_len(x)
        if (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            if ((n >= 2) and al_truthy(xa_umac_shd_bnds_ok_p(nth(1, x)))):
                return cons(
                    [1, head(x)],
                    xa_umac_shd_bwk(nth(1, x), al_equal(hn, "let*"), bnd, None, cons(
                        [2, xa_list_len(nth(1, x))],
                        xa_umac_shd_seq(tail(tail(x)), xa_umac_shd_bind_bs(nth(1, x), bnd), cons([2, n], wk))
                    ))
                )
            else:
                return cons([1, x], wk)
        elif al_equal(hn, "lambda"):
            if ((n >= 2) and
                al_truthy(xa_umac_shd_syms_p(nth(1, x))) and
                (not ((n >= 3) and symbolp(nth(2, x)) and al_equal(str(nth(2, x)), "->")))):
                return cons(
                    [1, head(x)],
                    cons(
                        [1, nth(1, x)],
                        xa_umac_shd_seq(tail(tail(x)), xa_umac_shd_bind(nth(1, x), bnd), cons([2, n], wk))
                    )
                )
            else:
                return cons([1, x], wk)
        elif al_equal(hn, "cond"):
            if al_truthy(xa_umac_shd_cls_ok_p(tail(x))):
                return cons([1, head(x)], xa_umac_shd_cls(reverse(tail(x)), None, bnd, cons([2, n], wk)))
            else:
                return cons([1, x], wk)
        elif al_equal(hn, "case"):
            if ((n >= 2) and al_truthy(xa_umac_shd_cls_ok_p(tail(tail(x))))):
                return cons(
                    [1, head(x)],
                    cons([0, nth(1, x), bnd], xa_umac_shd_cls(reverse(tail(tail(x))), True, bnd, cons([2, n], wk)))
                )
            else:
                return cons([1, x], wk)
        elif (al_equal(hn, "if") or
            al_equal(hn, "and") or
            al_equal(hn, "or") or
            al_equal(hn, "when") or
            al_equal(hn, "unless") or
            al_equal(hn, "progn") or
            al_truthy(xa_umac_xam_pfx_p(hn)) or
            al_truthy(xa_bi_alias_p(hn)) or
            (not (xa_builtin_info(hn) is None))):
            return cons(
                [
                    1,
                    (
                        string_to_symbol(("__xa_b_" + hn))
                        if (al_truthy(xa_str_in_list_p(hn, snames)) and (xa_avl_get(hn, bnd) is None))
                        else head(x)
                    )
                ],
                xa_umac_shd_seq(tail(x), bnd, cons([2, n], wk))
            )
        else:
            return cons([1, x], wk)

# Explicit-stack engine of xa-umac-shield-forms: work item `(0 x bnd)` rewrites expression `x`, `(1 v)` pushes `v` and
# `(2 n)` pops the last `n` values into one list; returns the final value.
def xa_umac_shd_run(wk, vs, snames):
    if (wk is None):
        return head(vs)
    else:
        it = head(wk)
        k = head(it)
        if al_num_eq(k, 0):
            return xa_umac_shd_run(xa_umac_shd_ex(nth(1, it), nth(2, it), snames, tail(wk)), vs, snames)
        elif al_num_eq(k, 1):
            return xa_umac_shd_run(tail(wk), cons(nth(1, it), vs), snames)
        else:
            pk = xa_umac_unflat_pop(nth(1, it), vs, None)
            return xa_umac_shd_run(tail(wk), cons(head(pk), tail(pk)), snames)

# The shielded expressions `xs` (local names `bnd` bound).
def xa_umac_shd_exprs(xs, bnd, snames):
    return xa_umac_shd_run(xa_umac_shd_seq(xs, bnd, [[2, xa_list_len(xs)]]), None, snames)

# True when `bs` are the argument bindings of xa-umac-build-bnds: `(name (nth K __xam_args))` or
# `(name (__xam_drop K __xam_args))`.
def xa_umac_shd_argbs_p(bs):
    if (bs is None):
        return True
    elif (pairp(bs) and
        pairp(head(bs)) and
        al_truthy(xa_proper_list_p(head(bs))) and
        al_num_eq(xa_list_len(head(bs)), 2) and
        al_truthy((
            lambda e:
                (
                    (
                        al_bool(al_num_eq(xa_list_len(e), 3)) and
                        (
                            numberp(nth(1, e)) and
                            (symbolp(nth(2, e)) and al_equal(string_downcase(str(nth(2, e))), "__xam_args"))
                        )
                    )
                    if al_truthy(al_or(xa_umac_shd_head_p(e, "nth"), lambda: xa_umac_shd_head_p(e, "__xam_drop")))
                    else None
                )
        )(nth(1, head(bs))))):
        return xa_umac_shd_argbs_p(tail(bs))
    else:
        return None

# Shield the argument bindings `bs` (see xa-umac-shd-argbs-p).
def xa_umac_shd_argbs(bs, bnd, snames, acc):
    if (bs is None):
        return reverse(acc)
    else:
        return xa_umac_shd_argbs(tail(bs), bnd, snames, cons([head(head(bs)), head(xa_umac_shd_exprs(tail(head(bs)), bnd, snames))], acc))

# A compiled macro `(defun __xam_m<N> (__xam_args __xam_mid) (if CHECK ERROR INNER))` (xa-umac-compile-one): shield the
# argument CHECK, the ERROR call and, when INNER is the argument `let` of xa-umac-build-bnds, its initializers; the macro
# body (INNER or the body of that `let`) stays as written. Any other shape is returned as is.
def xa_umac_shd_macfn(f, bnd, snames):
    e = nth(3, f)
    if ((not al_num_eq(xa_list_len(f), 4)) or
        (xa_umac_shd_head_p(e, "if") is None) or
        (not al_num_eq(xa_list_len(e), 4))):
        return f
    else:
        in_ = nth(3, e)
        in2 = (
            [head(in_), xa_umac_shd_argbs(nth(1, in_), bnd, snames, None), nth(2, in_)]
            if (al_truthy(xa_umac_shd_head_p(in_, "let")) and
                al_num_eq(xa_list_len(in_), 3) and
                pairp(nth(1, in_)) and
                al_truthy(xa_umac_shd_argbs_p(nth(1, in_))))
            else in_
        )
        ce = xa_umac_shd_exprs([nth(1, e), nth(2, e)], bnd, snames)
        return [head(f), nth(1, f), nth(2, f), [head(e), head(ce), nth(1, ce), in2]]

# Shield one top-level form: a generated `__xam_` definition gets aliased builtin call heads (a compiled macro only
# outside its body); every other form is returned as is.
def xa_umac_shd_top(f, snames):
    hn = (
        string_downcase(str(head(f)))
        if (pairp(f) and
            symbolp(head(f)) and
            (not (head(f) is None)) and
            pairp(tail(f)) and
            pairp(tail(tail(f))) and
            al_truthy(xa_proper_list_p(f)))
        else ""
    )
    nm = (
        string_downcase(str(nth(1, f)))
        if ((al_equal(hn, "defun") or al_equal(hn, "def")) and
            symbolp(nth(1, f)) and
            (not (nth(1, f) is None)))
        else ""
    )
    ps = (None if al_equal(nm, "") else nth(2, f))
    if ((xa_umac_xam_pfx_p(nm) is None) or
        al_truthy(xa_mod_xam_mangled_p(nm)) or
        (xa_umac_shd_syms_p(ps) is None)):
        return f
    elif al_truthy(xa_umac_mac_fn_name_p(nm)):
        return xa_umac_shd_macfn(f, xa_umac_shd_bind(ps, None), snames)
    else:
        return cons(
            head(f),
            cons(
                nth(1, f),
                cons(ps, xa_umac_shd_exprs(tail(tail(tail(f))), xa_umac_shd_bind(ps, None), snames))
            )
        )

# Respell the call heads of the builtins `snames` the unit shadows in the generated `__xam_` definitions of the defmacro
# expander's expanded scratch `forms` to their `__xa_b_` aliases (see the section comment).
def xa_umac_shield_forms(forms, snames):
    return xa_umac_shd_top_loop(forms, snames, None)

# Shield each top-level form of `forms` (xa-umac-shd-top).
def xa_umac_shd_top_loop(forms, snames, acc):
    if (forms is None):
        return reverse(acc)
    else:
        return xa_umac_shd_top_loop(tail(forms), snames, cons(xa_umac_shd_top(head(forms), snames), acc))

# Build an AVL set of lowercase macro names ready to expand in the current wave.
def xa_umac_ready_set(ready, acc):
    if (ready is None):
        return acc
    else:
        mn = string_downcase(str(nth(1, head(ready))))
        return xa_umac_ready_set(tail(ready), xa_avl_put(mn, True, acc))

# Set ASCII first-byte bit `c` in 61-bit-fixnum-safe triple mask `#(m0 m1 m2 hi-p)`.
# local
def xa_umac_mask_add_byte(c, m0, m1, m2, hi):
    if (c < 60):
        return [(m0 | al_wrap((1 << (c & 63)))), m1, m2, hi]
    elif (c < 120):
        return [m0, (m1 | al_wrap((1 << (al_wrap((c - 60)) & 63)))), m2, hi]
    elif (c < 128):
        return [m0, m1, (m2 | al_wrap((1 << (al_wrap((c - 120)) & 63)))), hi]
    else:
        return [m0, m1, m2, True]

# Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
# local
def xa_umac_build_rmeta(ready, rset, m0, m1, m2, hi):
    return xa_umac_build_rmeta_ex(ready, rset, m0, m1, m2, hi, 0, 0, 0, 0, None)

# Test whether symbol `s` could match `rmeta`, rejecting non-matching length, first byte, or last byte without hashing `rset`.
# local
def xa_umac_sym_in_rmeta_p(s, rmeta):
    raw = str(s)
    n = al_len(raw)
    if al_num_eq(n, 0):
        return xa_sb_has_p("", al_at(rmeta, 0))
    elif al_num_eq((al_at(rmeta, 5) & al_wrap((1 << ((n if (n < 60) else 60) & 63)))), 0):
        return None
    else:
        c = al_at(raw, 0)
        cand1 = (al_bool((not al_num_eq((al_at(rmeta, 1) & al_wrap((1 << (c & 63)))), 0))) if (c < 60) else (al_bool((not al_num_eq((al_at(rmeta, 2) & al_wrap((1 << (al_wrap((c - 60)) & 63)))), 0))) if (c < 120) else (al_bool((not al_num_eq((al_at(rmeta, 3) & al_wrap((1 << (al_wrap((c - 120)) & 63)))), 0))) if (c < 128) else al_at(rmeta, 4))))
        if (not al_truthy(cand1)):
            return None
        else:
            lc = al_at(raw, al_wrap((n - 1)))
            cand2 = (al_bool((not al_num_eq((al_at(rmeta, 6) & al_wrap((1 << (lc & 63)))), 0))) if (lc < 60) else (al_bool((not al_num_eq((al_at(rmeta, 7) & al_wrap((1 << (al_wrap((lc - 60)) & 63)))), 0))) if (lc < 120) else (al_bool((not al_num_eq((al_at(rmeta, 8) & al_wrap((1 << (al_wrap((lc - 120)) & 63)))), 0))) if (lc < 128) else al_at(rmeta, 9))))
            if al_truthy(cand2):
                rset = al_at(rmeta, 0)
                return al_or(
                    xa_sb_has_p(raw, rset),
                    lambda: (xa_sb_has_p(string_downcase(raw), rset) if al_truthy(xa_str_has_upper_p(raw, 0, n)) else None)
                )
            else:
                return None

# Fast first-byte-filtered cdr-spine scan checking whether `x` mentions any macro in `rmeta`.
# local
def xa_umac_mentions_fast_spine(x, rem, rmeta):
    if pairp(x):
        hd = head(x)
        tl = tail(x)
        if pairp(hd):
            return xa_umac_mentions_fast_spine(hd, (rem if (tl is None) else cons(tl, rem)), rmeta)
        elif (symbolp(hd) and al_truthy(xa_umac_sym_in_rmeta_p(hd, rmeta))):
            return True
        else:
            return xa_umac_mentions_fast_spine(tl, rem, rmeta)
    elif (symbolp(x) and al_truthy(xa_umac_sym_in_rmeta_p(x, rmeta))):
        return True
    elif (rem is None):
        return None
    else:
        return xa_umac_mentions_fast_spine(head(rem), tail(rem), rmeta)

# Scan one cdr spine for macro name mentions, queuing only nested pairs.
def xa_umac_mentions_spine(x, rem, rset):
    if pairp(x):
        hd = head(x)
        if pairp(hd):
            return xa_umac_mentions_spine(hd, cons(tail(x), rem), rset)
        elif (symbolp(hd) and al_truthy(xa_sb_has_p(string_downcase(str(hd)), rset))):
            return True
        else:
            return xa_umac_mentions_spine(tail(x), rem, rset)
    elif (symbolp(x) and al_truthy(xa_sb_has_p(string_downcase(str(x)), rset))):
        return True
    else:
        return xa_umac_mentions_any(rem, rset)

# Fast pre-filter checking whether a top-level form mentions any macro name in `rset` before shipping it to the sandbox.
def xa_umac_mentions_any(stk, rset):
    if (stk is None):
        return None
    else:
        return xa_umac_mentions_spine(head(stk), tail(stk), rset)

# First-byte-filtered partition loop avoiding `string-downcase` on 95%+ of AST symbols.
# local
def xa_umac_partition_fast(forms, rmeta, idx, skel, work):
    if (forms is None):
        return cons(reverse(skel), reverse(work))
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (al_eq(head(f), sym("defmacro")) or al_equal(string_downcase(str(head(f))), "defmacro")) and
            pairp(tail(f)) and
            symbolp(nth(1, f)) and
            al_truthy(xa_umac_sym_in_rmeta_p(nth(1, f), rmeta))):
            return xa_umac_partition_fast(tail(forms), rmeta, idx, skel, work)
        elif al_truthy(xa_umac_mentions_fast_spine(f, None, rmeta)):
            return xa_umac_partition_fast(tail(forms), rmeta, al_wrap((idx + 1)), cons(cons(sym("slot"), idx), skel), cons(cons(idx, f), work))
        else:
            return xa_umac_partition_fast(tail(forms), rmeta, idx, cons(cons(sym("keep"), f), skel), work)

# Partition program forms into untouched `(keep . form)` entries, dropped ready `defmacro`s, and `(idx . form)` sandbox work items.
def xa_umac_partition(forms, rset, idx, skel, work):
    if (forms is None):
        return cons(reverse(skel), reverse(work))
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "defmacro") and
            pairp(tail(f)) and
            symbolp(nth(1, f)) and
            (not (xa_avl_get(string_downcase(str(nth(1, f))), rset) is None))):
            return xa_umac_partition(tail(forms), rset, idx, skel, work)
        elif al_truthy(xa_umac_mentions_any([f], rset)):
            return xa_umac_partition(tail(forms), rset, (idx + 1), cons(cons(sym("slot"), idx), skel), cons(cons(idx, f), work))
        else:
            return xa_umac_partition(tail(forms), rset, idx, cons(cons(sym("keep"), f), skel), work)

# Take up to `n` work items from the front of the macro-expansion queue for one sandbox batch.
def xa_umac_take_n(xs, n, acc):
    if ((xs is None) or (n <= 0)):
        return cons(reverse(acc), xs)
    else:
        return xa_umac_take_n(tail(xs), (n - 1), cons(head(xs), acc))

# Record expanded `(idx . forms)` results returned by one sandbox batch into the splice lookup AVL map.
def xa_umac_put_batch(pairs, amap):
    if (pairs is None):
        return amap
    else:
        p = head(pairs)
        return xa_umac_put_batch(tail(pairs), xa_avl_put(str(head(p)), tail(p), amap))

# Reconstruct the full program form list by splicing expanded sandbox results back into the skeleton order.
def xa_umac_splice_skel(skel, amap, acc):
    if (skel is None):
        return reverse(acc)
    else:
        it = head(skel)
        if al_eq(head(it), sym("keep")):
            return xa_umac_splice_skel(tail(skel), amap, cons(tail(it), acc))
        else:
            hit = xa_avl_get(str(tail(it)), amap)
            return xa_umac_splice_skel(tail(skel), amap, xa_rev_prepend((None if (hit is None) else tail(hit)), acc))

# Detect sandbox OOM errors so `xa-umac-exec-batches` can halve the batch size and retry.
def xa_umac_is_oom_err_p(msg):
    return (stringp(msg) and al_equal(msg, "Sandbox memory limit exceeded"))

# Compile-time CPU budget for macro expansion. Every sandbox batch (at most 512 top-level forms) gets
# xa-umac-batch-fuel (5e7, the runaway-expansion guard) plus xa-umac-site-fuel (1e6) per macro CALL (macro name in
# head position outside quoted data) in the batch, at most xa-umac-pair-fuel (3e4) per code pair of the batch (so the
# bonus is also bounded by the source size); each batch also credits that same allowance to the per-compilation pool, which starts at
# xa-umac-total-fuel (2e8) and is capped at xa-umac-fuel-cap (1e9). So the total scales with the number of macro
# call sites. Compiling src/xa_compiler_all.aln needs 2.4e6 steps in total (5.5e5 in the largest batch).
def xa_umac_batch_fuel():
    return 50000000

# Return the initial per-compilation macro-expansion CPU step pool (2e8 steps).
def xa_umac_total_fuel():
    return 200000000

# Return the per-macro-call-site fuel allowance (1e6 steps) added to each batch and the total pool.
def xa_umac_site_fuel():
    return 1000000

# Return the hard upper cap (1e9 steps) on the per-compilation macro-expansion fuel pool.
def xa_umac_fuel_cap():
    return 1000000000

# Return the per-code-pair fuel cap (3e4 steps) bounding the macro-site bonus by batch source size.
def xa_umac_pair_fuel():
    return 30000

# Detect sandbox fuel exhaustion errors to report a clear macro step-budget message when the total pool runs dry.
def xa_umac_fuel_err_p(msg):
    return (stringp(msg) and al_equal(msg, "Sandbox fuel limit exceeded"))

# Strip lexical environments from `(expr . lex)` quasiquote-unquote pairs for macro call-site counting.
def xa_umac_unq_forms(ents, acc):
    if (ents is None):
        return acc
    else:
        return xa_umac_unq_forms(tail(ents), cons(head(head(ents)), acc))

# (calls . pairs) of a batch: macro-name occurrences in CALL position outside quote/quasiquote data (the unquote
# operands of a quasiquote are code), and the number of code pairs (the source size the per-call bonus is bounded by)
def xa_umac_count_sites(stk, rset, n, p):
    if (stk is None):
        return cons(n, p)
    else:
        x = head(stk)
        rem = tail(stk)
        if (pairp(x) is None):
            return xa_umac_count_sites(rem, rset, n, p)
        else:
            hd = head(x)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or
                    al_equal(string_downcase(str(hd)), "__xa_vec_lit"))):
                return xa_umac_count_sites(rem, rset, n, (p + 1))
            elif (symbolp(hd) and
                al_equal(string_downcase(str(hd)), "quasiquote") and
                pairp(tail(x)) and
                (tail(tail(x)) is None)):
                return xa_umac_count_sites(xa_umac_unq_forms(xa_umac_push_qq_unq([cons(nth(1, x), 0)], None, None), rem), rset, n, (p + 1))
            else:
                return xa_umac_count_sites(xa_mod_push_any(x, rem), rset, ((n + 1) if (symbolp(hd) and (not (xa_avl_get(string_downcase(str(hd)), rset) is None))) else n), (p + 1))

# Compute a batch's dynamic fuel bonus as `min(calls * site_fuel, pairs * pair_fuel)`.
def xa_umac_allow(stk, rset):
    cp = xa_umac_count_sites(stk, rset, 0, 0)
    a = (xa_umac_site_fuel() * head(cp))
    b = (xa_umac_pair_fuel() * tail(cp))
    if (a < b):
        return a
    else:
        return b

# Cold-bootstrap host probe: the Stage-0 VM's `xa-jit-sandbox-stats` is plain `xa-jit-sandbox` (2-slot `#(tag val)`),
# while every native result carries stats, even the `#(err msg 0 0 ns)` a NUL in the name returns before any compile.
# !caps: !jit
def xa_umac_stage0_host_p():
    return al_bool(al_num_eq(al_len(xa_jit_sandbox_stats(None, ("__xam_probe" + bytes_byte(0)), None, "none", 1, 1)), 2))

# Caps of the expander's scratch sandbox: the non-forgeable `xa-macro-scratch-caps` marker on native hosts, else "none"
# on the Stage-0 VM, whose interpreted sandbox takes only caps strings and never type-checks (the marker is moot).
# !caps: !jit
def xa_umac_scratch_caps():
    if al_truthy(xa_umac_stage0_host_p()):
        return "none"
    else:
        return xa_macro_scratch_caps()

# One expansion attempt of walker entry `fn` within `min(avail, blim)` steps (a step-budget error when none are left).
# !caps: !jit
def xa_umac_run_batch(bundle, fn, args, avail, blim):
    cap = (avail if (avail < blim) else blim)
    if (cap <= 0):
        return [sym("err"), "Macro expansion step budget exceeded", 0, 0]
    else:
        return xa_jit_sandbox_stats(bundle, fn, args, xa_umac_scratch_caps(), 67108864, cap)

# Steps a sandbox result reports in its stats slot 2 (0 for the Stage-0 VM's plain `#(tag val)` results).
def xa_umac_res_used(res):
    if (vecp(res) and (al_len(res) > 2) and numberp(al_at(res, 2))):
        return al_at(res, 2)
    else:
        return 0

# The sandbox result copy refuses values nested deeper than 256 levels; the batch is then rerun flat.
def xa_umac_depth_err_p(msg):
    return (
        stringp(msg) and
        (
            al_equal(msg, "Maximum recursion depth exceeded") or
            al_equal(msg, "Maximum recursion depth exceeded\n")
        )
    )

# Pop `n` decoder stack values: `(values-in-push-order . rest-of-stack)`.
def xa_umac_unflat_pop(n, vs, acc):
    if (n <= 0):
        return cons(acc, vs)
    else:
        return xa_umac_unflat_pop((n - 1), tail(vs), cons(head(vs), acc))

# Decode the postfix tokens of `__xam_flat_l` (`(x)` pushes atom x, 0 conses the top two values, n >= 1 packs the
# top n - 1 into a vector) on an explicit stack, so any nesting depth rebuilds without native recursion.
def xa_umac_unflat_loop(toks, vs):
    if (toks is None):
        return head(vs)
    elif pairp(head(toks)):
        return xa_umac_unflat_loop(tail(toks), cons(head(head(toks)), vs))
    elif al_equal(head(toks), 0):
        return xa_umac_unflat_loop(tail(toks), cons(cons(head(tail(vs)), head(vs)), tail(tail(vs))))
    else:
        pk = xa_umac_unflat_pop((head(toks) - 1), vs, None)
        return xa_umac_unflat_loop(tail(toks), cons(vec(*head(pk)), tail(pk)))

# Run macro-expansion batches inside capability-free (`xa-umac-scratch-caps`) `xa-jit-sandbox-stats`, halving batch
# size on OOM, rerunning too deeply nested results flat (`__xam_expand_batch_flat`), and accounting fuel.
# !caps: !jit
def xa_umac_exec_batches(bundle, work, cur_id, cur_tot, amap, first_p, bsize, left, rset, seed_mgs):
    if ((work is None) and (first_p is None)):
        return cons(True, [amap, cur_id, cur_tot, left])
    else:
        tk = xa_umac_take_n(work, bsize, None)
        chunk = head(tk)
        rem = tail(tk)
        allow = xa_umac_allow([chunk], rset)
        avail = (lambda a: (a if (a < xa_umac_fuel_cap()) else xa_umac_fuel_cap()))((left + allow))
        blim = (xa_umac_batch_fuel() + allow)
        args = [chunk, cur_id, cur_tot, seed_mgs]
        res0 = xa_umac_run_batch(bundle, "__xam_expand_batch", args, avail, blim)
        used0 = xa_umac_res_used(res0)
        flat_p = (xa_umac_depth_err_p(al_at(res0, 1)) if (not al_equal(al_at(res0, 0), sym("ok"))) else None)
        avail1 = ((avail - used0) if al_truthy(flat_p) else avail)
        res1 = (
            xa_umac_run_batch(bundle, "__xam_expand_batch_flat", args, avail1, blim)
            if al_truthy(flat_p)
            else res0
        )
        res = (
            [sym("ok"), cons(xa_umac_unflat_loop(head(al_at(res1, 1)), None), tail(al_at(res1, 1)))]
            if (al_truthy(flat_p) and al_equal(al_at(res1, 0), sym("ok")))
            else res1
        )
        used = ((used0 + xa_umac_res_used(res1)) if al_truthy(flat_p) else used0)
        left2 = (avail - used)
        if (not al_equal(al_at(res, 0), sym("ok"))):
            emsg0 = (al_at(res, 1) if stringp(al_at(res, 1)) else format_sexp(al_at(res, 1)))
            emsg = (
                "Macro expansion step budget exceeded"
                if (al_truthy(xa_umac_fuel_err_p(emsg0)) and (avail1 < blim))
                else emsg0
            )
            clen = xa_list_len(chunk)
            if ((clen > 1) and al_truthy(xa_umac_is_oom_err_p(emsg))):
                return xa_umac_exec_batches(bundle, work, cur_id, cur_tot, amap, first_p, al_div(clen, 2), left2, rset, seed_mgs)
            else:
                return cons(None, emsg)
        else:
            out = al_at(res, 1)
            pairs = nth(0, out)
            nid = nth(1, out)
            ntot = nth(2, out)
            amap2 = xa_umac_put_batch(pairs, amap)
            seed2 = (
                seed_mgs
                if (rem is None)
                else xa_umac_mg_uniq_loop([pairs], xa_umac_list_to_avl(seed_mgs, None), seed_mgs)
            )
            return xa_umac_exec_batches(bundle, rem, nid, ntot, amap2, None, bsize, left2, rset, seed2)

# Tail-recursive worklist loop checking top-level, `module`, and `progn` forms for forbidden `__xam_*` definitions.
def xa_umac_chk_no_xam_defs_loop(stk):
    if (pairp(stk) is None):
        return True
    else:
        f = head(stk)
        rem = tail(stk)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "def") or
                al_equal(hn, "defun") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun-local")):
                fn = xa_def_hdr_name(nth(1, f))
                if ((not (fn is None)) and al_truthy(xa_umac_xam_pfx_p(str(fn)))):
                    raise RuntimeError(("Forbidden internal macro symbol in user code: " + str(fn)))
                else:
                    return xa_umac_chk_no_xam_defs_loop(rem)
            elif (al_equal(hn, "module") and pairp(tail(tail(f)))):
                return xa_umac_chk_no_xam_defs_loop(xa_mod_push_any(tail(tail(f)), rem))
            elif al_equal(hn, "progn"):
                return xa_umac_chk_no_xam_defs_loop(xa_mod_push_any(tail(f), rem))
            elif (al_equal(hn, "__xa_mod_top") and pairp(tail(tail(f)))):
                return xa_umac_chk_no_xam_defs_loop(cons(nth(2, f), rem))
            else:
                return xa_umac_chk_no_xam_defs_loop(rem)
        else:
            return xa_umac_chk_no_xam_defs_loop(rem)

# A user program may not define names in the expander's reserved __xam_ namespace (they would shadow the sandbox
# walker's helpers) nor hide a `defmacro` in a (progn ...); matches alien-eval's checks and messages.
def xa_umac_chk_no_xam_defs(forms):
    _pg = xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(forms, None, None))
    return xa_umac_chk_no_xam_defs_loop(forms)

# Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xa-umac-chk-progn-defmacro-loop`.
def xa_umac_tag_forms(xs, in_pg, stk):
    if pairp(xs):
        return xa_umac_tag_forms(tail(xs), in_pg, cons(cons(in_pg, head(xs)), stk))
    elif (xs is None):
        return stk
    else:
        return cons(cons(in_pg, xs), stk)

# `defmacro`, `trait`, and `impl` are collected only at top level (or, for `defmacro`, directly in a module body), so
# one inside a user-written `(progn ...)` would silently be dropped or diverge from `alien-eval`: reject it up front
# (macro-emitted progns are spliced and collected later).
def xa_umac_chk_progn_defmacro_loop(stk):
    if (pairp(stk) is None):
        return True
    else:
        it = head(stk)
        f = tail(it)
        rem = tail(stk)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_truthy(head(it)) and al_equal(hn, "defmacro")):
                raise RuntimeError(("defmacro must be a top-level form, not inside (progn ...): " + format_sexp(nth(1, f))))
            elif (al_truthy(head(it)) and (al_equal(hn, "trait") or al_equal(hn, "impl"))):
                raise RuntimeError(("Trait error: " + (hn + " must be a top-level form, not inside (progn ...)")))
            elif (al_equal(hn, "module") and pairp(tail(tail(f)))):
                return xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(tail(tail(f)), head(it), rem))
            elif al_equal(hn, "progn"):
                return xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(tail(f), True, rem))
            else:
                return xa_umac_chk_progn_defmacro_loop(rem)
        else:
            return xa_umac_chk_progn_defmacro_loop(rem)

# Pre-validate user forms before macro expansion, reusing fused prescan flags `pf` (`>= 0`) to skip absent passes.
# local
def xa_umac_prep_opts_pf(forms0, allow_stash, ifm, pf: int):
    forms = (forms0 if ((pf >= 0) and al_num_eq((pf & 1), 0)) else xa_norm_vec_lits(forms0))
    _chk = (
        True
        if ((pf >= 0) and al_num_eq((pf & 2), 0))
        else xa_check_no_internal_syms_only_opts(forms, allow_stash)
    )
    _chkx = xa_umac_chk_no_xam_defs(forms)
    _nchk = (True if ((pf >= 0) and al_num_eq((pf & 4), 0)) else xa_mod_chk_nested_modimp(forms))
    hasm = (None if ((pf >= 0) and al_num_eq((pf & 8), 0)) else xa_mod_has_forms_p(forms))
    mres = (xa_expand_modules_if_ext(forms, ifm) if al_truthy(hasm) else cons(forms, None))
    mforms = head(mres)
    imp_unqual = tail(mres)
    _pchk = (xa_mod_enforce_privs(mforms) if al_truthy(hasm) else None)
    _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, None))
    _tmc = xa_tr_chk_macro_collide(mforms, ifm)
    max_mg = (
        -1
        if ((not al_truthy(hasm)) and (pf >= 0) and al_num_eq((pf & 32), 0))
        else xa_umac_max_mg_loop([mforms], -1)
    )
    start_id = (1 if (max_mg < 0) else (max_mg + 1))
    scope = (xa_mod_scope_bind_map(forms, ifm) if al_truthy(hasm) else None)
    return [hasm, mforms, start_id, imp_unqual, scope, al_bool((max_mg < 0))]

# Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules,
# check fn/macro clashes and trait-method/macro clashes), optionally allowing host stash ops in trusted evaluator
# builds; returns `(hasm mforms start-id imp-unqual)`.
def xa_umac_prep_opts(forms0, allow_stash, ifm):
    return xa_umac_prep_opts_pf(forms0, allow_stash, ifm, -1)

# Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules, check fn/macro clashes).
def xa_umac_prep(forms0):
    return xa_umac_prep_opts(forms0, None, None)

# Collect all top-level `defmacro` names into an AVL set for function/macro name-clash checking.
def xa_umac_top_macro_names(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (al_truthy(xa_umac_form_is_defmacro_p(f)) and pairp(tail(f)) and symbolp(nth(1, f))):
            return xa_umac_top_macro_names(tail(forms), xa_avl_put(string_downcase(str(nth(1, f))), True, acc))
        else:
            return xa_umac_top_macro_names(tail(forms), acc)

# Reject programs that define the same name as both a function and a macro.
def xa_umac_chk_fn_macro_clash(forms, mset):
    if (forms is None):
        return True
    else:
        f = head(forms)
        fn = (xa_def_hdr_name(nth(1, f)) if (pairp(f) and symbolp(head(f)) and pairp(tail(f))) else None)
        if (not (fn is None)):
            hn = string_downcase(str(head(f)))
            nm = string_downcase(str(fn))
            if ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                (not (xa_avl_get(nm, mset) is None))):
                raise RuntimeError(("Name defined as both a function and a macro: " + nm))
            else:
                return xa_umac_chk_fn_macro_clash(tail(forms), mset)
        else:
            return xa_umac_chk_fn_macro_clash(tail(forms), mset)

# Prune compile-time-only private macro helpers (`def-` / `defun-local`) that were
# pulled into a macro expansion wave and are unreferenced by surviving runtime code.
def xa_umac_priv_def_name(f):
    if (pairp(f) and
        symbolp(head(f)) and
        pairp(tail(f)) and
        pairp(tail(tail(f))) and
        pairp(tail(tail(tail(f))))):
        hd = string_downcase(str(head(f)))
        fn = xa_def_hdr_name(nth(1, f))
        if ((not (fn is None)) and (al_equal(hd, "def-") or al_equal(hd, "defun-local"))):
            return string_downcase(str(fn))
        else:
            return None
    else:
        return None

# Extract the lowercase defined name from any top-level `def`/`defun`/`def-`/`defun-local` form.
def xa_umac_any_def_name(f):
    if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
        hd = string_downcase(str(head(f)))
        fn = xa_def_hdr_name(nth(1, f))
        if ((not (fn is None)) and
            (al_equal(hd, "def") or
                al_equal(hd, "defun") or
                al_equal(hd, "def-") or
                al_equal(hd, "defun-local"))):
            return string_downcase(str(fn))
        else:
            return None
    else:
        return None

# a macro-time helper copy `<mod>/__xa_mh_<name>` stands for the module helper `<mod>/<name>`: when the macro program only reaches
# the copy, the original may be dead at run time too, so it is a pruning candidate (liveness is still decided by the run-time code)
def xa_umac_mh_orig_name(nm):
    i = string_find(nm, "/__xa_mh_", 0)
    if (i < 0):
        return None
    else:
        return (al_sub(nm, 0, (i + 1)) + al_sub(nm, (i + 9), al_len(nm)))

# Record private macro helpers (and their un-mangled `<mod>/<name>` originals) as dead-helper pruning candidates.
def xa_umac_record_priv_helpers(helpers, hset):
    if (helpers is None):
        return hset
    else:
        nm = xa_umac_priv_def_name(head(helpers))
        if (nm is None):
            return xa_umac_record_priv_helpers(tail(helpers), hset)
        else:
            orig = xa_umac_mh_orig_name(nm)
            return xa_umac_record_priv_helpers(tail(helpers), xa_avl_put(nm, True, (hset if (orig is None) else xa_avl_put(orig, True, hset))))

# Check whether any parameter in a definition carries a refinement predicate.
def xa_umac_params_have_ref_p(ps):
    if (pairp(ps) is None):
        return None
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))):
            return True
        else:
            return xa_umac_params_have_ref_p(tail(ps))

# Check whether a function carries refinement types or `requires`/`ensures`/`decreases` contracts (disqualifying silent pruning).
def xa_umac_def_has_spec_p(f):
    if ((pairp(f) is None) or
        (pairp(tail(f)) is None) or
        (pairp(tail(tail(f))) is None) or
        (pairp(tail(tail(tail(f)))) is None)):
        return None
    else:
        sig = xa_split_defun_sig(tail(tail(tail(f))))
        cs = xa_split_defun_contracts(nth(4, sig), None, None, None)
        return al_or(
            xa_umac_params_have_ref_p(nth(2, f)),
            lambda: al_or(
                (xa_umac_ret_ref_p(nth(1, sig)) if al_truthy(head(sig)) else None),
                lambda: (
                    al_bool((not (nth(0, cs) is None))) or
                    (al_bool((not (nth(1, cs) is None))) or al_bool((not (nth(2, cs) is None))))
                )
            )
        )

# Index uniquely defined, spec-free private macro helpers as pruning candidates while marking duplicates unprunable.
def xa_umac_index_prune_cands(forms, hset, cmap, dups):
    if (forms is None):
        return cons(cmap, dups)
    else:
        f = head(forms)
        anm = xa_umac_any_def_name(f)
        if ((anm is None) or (xa_avl_get(anm, hset) is None)):
            return xa_umac_index_prune_cands(tail(forms), hset, cmap, dups)
        else:
            pnm = xa_umac_priv_def_name(f)
            if ((pnm is None) or
                al_truthy(xa_umac_def_has_spec_p(f)) or
                (not (xa_avl_get(anm, cmap) is None)) or
                (not (xa_avl_get(anm, dups) is None))):
                return xa_umac_index_prune_cands(tail(forms), hset, cmap, xa_avl_put(anm, True, dups))
            else:
                return xa_umac_index_prune_cands(tail(forms), hset, xa_avl_put(pnm, f, cmap), dups)

# Check whether a top-level form is a non-duplicate prunable private macro helper.
def xa_umac_is_prunable_cand_p(f, cmap, dups):
    nm = xa_umac_priv_def_name(f)
    return (
        al_bool((not (nm is None))) and
        (al_bool((not (xa_avl_get(nm, cmap) is None))) and al_bool((xa_avl_get(nm, dups) is None)))
    )

# Seed liveness pruning with candidate symbols referenced anywhere outside prunable private macro helpers.
def xa_umac_collect_noncand_syms(forms, cmap, dups, acc):
    if (forms is None):
        return acc
    else:
        return xa_umac_syms_in_next(forms, cmap, dups, xa_umac_cmap_syms(map_keys(cmap), {}), acc)

# Compute the transitive set of private macro helpers still referenced by surviving runtime code.
def xa_umac_live_priv_loop(todo, cmap, dups, live):
    if (todo is None):
        return live
    else:
        nm = head(todo)
        rem = tail(todo)
        hit = xa_avl_get(nm, cmap)
        if ((not (hit is None)) and (xa_avl_get(nm, dups) is None) and (xa_avl_get(nm, live) is None)):
            f = tail(hit)
            return xa_umac_live_priv_loop(xa_umac_all_syms_loop([tail(tail(f))], rem), cmap, dups, xa_avl_put(nm, True, live))
        else:
            return xa_umac_live_priv_loop(rem, cmap, dups, live)

# Drop unreferenced compile-time-only private macro helpers from the post-expansion form list.
def xa_umac_filter_live_privs(forms, cmap, dups, live, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (al_truthy(xa_umac_is_prunable_cand_p(f, cmap, dups)) and
            (xa_avl_get(xa_umac_priv_def_name(f), live) is None)):
            return xa_umac_filter_live_privs(tail(forms), cmap, dups, live, acc)
        else:
            return xa_umac_filter_live_privs(tail(forms), cmap, dups, live, cons(f, acc))

# Prune compile-time-only private macro helpers that have no surviving runtime references after all macro waves complete.
def xa_umac_prune_dead_helpers(forms, hset):
    if (hset is None):
        return forms
    else:
        idx = xa_umac_index_prune_cands(forms, hset, None, None)
        cmap = head(idx)
        dups = tail(idx)
        if (cmap is None):
            return forms
        else:
            seeds = xa_umac_collect_noncand_syms(forms, cmap, dups, None)
            live = xa_umac_live_priv_loop(seeds, cmap, dups, None)
            return xa_umac_filter_live_privs(forms, cmap, dups, live, None)

# Collect metadata `(mmod-al defids-map updated-authcounts)` for ready macros without building sandbox AST functions.
# local
def xa_umac_ready_meta(ready, hasauth, authcounts, pre_mset, mmod_acc, defids_map):
    if (ready is None):
        return [reverse(mmod_acc), defids_map, authcounts]
    else:
        mf = head(ready)
        mname = string_downcase(str(nth(1, mf)))
        mids = xa_umac_mg_ids_loop([tail(tail(tail(mf)))], None)
        is_pre = (al_bool((not (pre_mset is None))) and al_bool((not (xa_avl_get(mname, pre_mset) is None))))
        is_xamp = xa_mod_xam_mangled_p(mname)
        ownm0 = (None if (al_truthy(is_pre) or al_truthy(is_xamp)) else xa_mod_priv_of_fn(mname))
        mkey = (("mac:" + mname) if ((not (ownm0 is None)) and al_truthy(hasauth)) else None)
        mhit = (None if (mkey is None) else xa_avl_get(mkey, authcounts))
        _redef = (
            raise_err(("Module error: identifier cannot contain '/': " + str(nth(1, mf))))
            if ((not (mhit is None)) and (tail(mhit) <= 0))
            else True
        )
        ownm = (ownm0 if ((not (mhit is None)) and (tail(mhit) > 0)) else None)
        ac2 = (authcounts if (ownm is None) else xa_avl_put(mkey, (tail(mhit) - 1), authcounts))
        nmmod = (mmod_acc if (ownm is None) else cons(cons(mname, ownm), mmod_acc))
        return xa_umac_ready_meta(tail(ready), hasauth, ac2, pre_mset, nmmod, map_put(defids_map, mname, mids))

# Convert an alist of `(k . v)` pairs into a map (first occurrence wins).
# local
def xa_umac_fw_al_map(al, mp):
    if (al is None):
        return mp
    else:
        return xa_umac_fw_al_map(tail(al), (mp if (head(head(al)) in mp) else map_put(mp, head(head(al)), tail(head(al)))))

# Build `mod -> (bare-name -> qualified-sym)` resolution map from `ral`.
# local
def xa_umac_fw_rmap(rl, mp):
    if (rl is None):
        return mp
    else:
        return xa_umac_fw_rmap(tail(rl), (
            mp
            if (head(head(rl)) in mp)
            else map_put(mp, head(head(rl)), xa_umac_fw_al_map(tail(head(rl)), {}))
        ))

# Build `priv-sym -> owning-mod` map from AVL `privmap`.
# local
def xa_umac_fw_priv_map(privmap):
    if (privmap is None):
        return {}
    else:
        return xa_umac_fw_al_map(xa_umac_priv_pairs(xa_avl_keys_stk([privmap], None), privmap, None), {})

# Expand one macro call `(hn . args)` via the direct host evaluator under strict input node/depth caps, per-call and
# cumulative allocation byte caps, and bounded hygiene + module resolution; advances `st` (`#(mid tot gm fuel mem)`).
# local
def xa_umac_fw_invoke(hn, args, lex, ctx, st):
    mid = al_at(st, 0)
    tot = al_at(st, 1)
    gm = al_at(st, 2)
    fuel = al_at(st, 3)
    wmem = al_at(st, 4)
    if ((tot >= 200000) or
        (wmem <= 0) or
        (not al_truthy(xa_umac_fw_arg_ok_p([cons(args, 0)], 16384, 256)))):
        return None
    else:
        cmem = (wmem if (wmem < 16777216) else 16777216)
        ev = xa_fev_call_macro(hn, args, mid, al_at(ctx, 0), fuel, cmem)
        if (ev is None):
            return None
        else:
            ex = nth(1, ev)
            rem_fuel = nth(2, ev)
            rem_wmem = al_wrap((wmem - al_wrap((cmem - nth(3, ev)))))
            bud0 = (rem_fuel if (rem_fuel < 65536) else 65536)
            cr = xa_umac_fchk_out_l([cons(ex, 0)], args, mid, 0, hn, ctx, gm, bud0)
            if (cr is None):
                return None
            else:
                mr = xa_umac_fmr_out(ex, hn, lex, ctx)
                f2 = al_wrap((rem_fuel - al_wrap((bud0 - tail(cr)))))
                if ((mr is None) or (f2 <= 0) or (rem_wmem <= 0)):
                    return None
                else:
                    return cons(tail(mr), [(mid + 1), al_wrap((tot + 1)), head(cr), f2, rem_wmem])

# CPS expression-level macro walker helpers mirroring `__xam_qq_ev`, `__xam_ev_let`, `__xam_ev_cond`, `__xam_ev_case`,
# `__xam_ev_match`, and `__xam_ev_tstep`; returns `(cons val st)` or `nil` on fallback.
# local
def xa_umac_fw_qq_ev(form, depth, lex, ctx, st, kstk):
    if (pairp(form) is None):
        return xa_umac_fw_co(form, ctx, st, kstk)
    else:
        hd = head(form)
        tl = tail(form)
        if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
            if (pairp(tl) is None):
                return xa_umac_fw_co(form, ctx, st, kstk)
            else:
                return xa_umac_fw_qq_ev(head(tl), depth, lex, ctx, st, cons([17, tail(tl), depth, lex], cons([14, hd], kstk)))
        elif (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "unquote") or
                al_equal(string_downcase(str(hd)), "unquote-splicing")) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_num_eq(depth, 0):
                return xa_umac_fw_ev(head(tl), lex, 0, ctx, st, cons([15, hd], kstk))
            else:
                return xa_umac_fw_qq_ev(head(tl), al_wrap((depth - 1)), lex, ctx, st, cons([15, hd], kstk))
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return xa_umac_fw_qq_ev(head(tl), al_wrap((depth + 1)), lex, ctx, st, cons([15, hd], kstk))
        else:
            return xa_umac_fw_qq_ev(hd, depth, lex, ctx, st, cons([13, tl, depth, lex], kstk))

# Queue expression list `xs` onto compiled host walker continuation `kstk`.
# local
def xa_umac_fw_ev_list(xs, lex, ctx, st, kstk):
    if (xs is None):
        return xa_umac_fw_co(None, ctx, st, kstk)
    else:
        return xa_umac_fw_ev(head(xs), lex, 0, ctx, st, cons([0, None, tail(xs), lex], kstk))

# Step through `let`/`let*`/`par-let` binding initializers in the compiled host walker.
# local
def xa_umac_fw_let_step(hd, nd, td, body, blex, is_st, olex, ctx, st, kstk):
    if (td is None):
        return xa_umac_fw_ev_list(body, blex, ctx, st, cons([1, [hd, reverse(nd)]], kstk))
    else:
        b0 = head(td)
        nlex = (blex if al_truthy(is_st) else olex)
        if (pairp(b0) and al_num_eq(xa_umac_fw_len(b0, 0), 2)):
            return xa_umac_fw_ev(nth(1, b0), nlex, 0, ctx, st, cons([2, hd, nd, tail(td), body, head(b0), xa_umac_fw_bind_one(head(b0), blex), is_st, olex], kstk))
        elif (pairp(b0) and al_num_eq(xa_umac_fw_len(b0, 0), 1)):
            return xa_umac_fw_let_step(hd, cons(b0, nd), tail(td), body, xa_umac_fw_bind_one(head(b0), blex), is_st, olex, ctx, st, kstk)
        elif symbolp(b0):
            return xa_umac_fw_let_step(hd, cons(b0, nd), tail(td), body, xa_umac_fw_bind_one(b0, blex), is_st, olex, ctx, st, kstk)
        else:
            return xa_umac_fw_ev_list(body, blex, ctx, st, cons([1, [hd, xa_append_fast(reverse(nd), td)]], kstk))

# Expand one `match`/`recv-match` clause in the compiled host walker; returns `nil` on `record` pattern (fallback).
# local
def xa_umac_fw_match_cl(cl, done, rest, isrecv, lex, ctx, st, kstk):
    if ((pairp(cl) is None) or (xa_umac_fw_len(cl, 0) < 2)):
        return xa_umac_fw_co(cl, ctx, st, cons([16, done, rest, isrecv, lex], kstk))
    else:
        pat = head(cl)
        crem = tail(cl)
        if (al_truthy(isrecv) and
            pairp(pat) and
            symbolp(head(pat)) and
            al_equal(string_downcase(str(head(pat))), ":after") and
            pairp(tail(pat))):
            return xa_umac_fw_ev(nth(1, pat), lex, 0, ctx, st, cons([10, done, rest, head(pat), crem, isrecv, lex], kstk))
        else:
            nlex = xa_umac_fw_pat_lex(pat, lex)
            if (nlex is None):
                return None
            elif (symbolp(head(crem)) and
                al_equal(string_downcase(str(head(crem))), ":when") and
                pairp(tail(crem)) and
                pairp(tail(tail(crem)))):
                return xa_umac_fw_ev(nth(1, crem), nlex, 0, ctx, st, cons([8, done, rest, pat, head(crem), tail(tail(crem)), isrecv, lex, nlex], kstk))
            else:
                return xa_umac_fw_ev_list(crem, nlex, ctx, st, cons([9, done, rest, pat, None, isrecv, lex], kstk))

# Expand one `->>` step in the compiled host walker.
# local
def xa_umac_fw_tstep(tstep, done, rest, lex, ctx, st, kstk):
    if (pairp(tstep) and (xa_umac_fw_len(tstep, 0) >= 1)):
        if symbolp(head(tstep)):
            return xa_umac_fw_ev_list(tail(tstep), lex, ctx, st, cons([12, done, rest, head(tstep), True, lex], kstk))
        else:
            return xa_umac_fw_ev_list(tstep, lex, ctx, st, cons([12, done, rest, None, None, lex], kstk))
    else:
        return xa_umac_fw_co(tstep, ctx, st, cons([12, done, rest, None, None, lex], kstk))

# Compiled host mirror of `__xam_ev`: expands expressions under lexical scope `lex` and returns `(cons val st)` or `nil`.
# local
def xa_umac_fw_ev(expr, lex, step, ctx, st, kstk):
    if (pairp(expr) is None):
        return xa_umac_fw_co(expr, ctx, st, kstk)
    elif (al_num_eq(step, 0) and (xa_umac_mentions_fast_spine(expr, None, al_at(ctx, 6)) is None)):
        return xa_umac_fw_co(expr, ctx, st, kstk)
    elif (xa_umac_fw_len(expr, 0) < 0):
        if (symbolp(head(expr)) and
            al_truthy(xa_sb_has_p(string_downcase(str(head(expr))), al_at(ctx, 1))) and
            (not (string_downcase(str(head(expr))) in lex))):
            return None
        else:
            return xa_umac_fw_co(expr, ctx, st, kstk)
    else:
        hd = head(expr)
        args = tail(expr)
        if (symbolp(hd) is None):
            return xa_umac_fw_ev_list(expr, lex, ctx, st, kstk)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_umac_fw_co(expr, ctx, st, kstk)
            elif (al_equal(hn, "quasiquote") and pairp(args) and (tail(args) is None)):
                return xa_umac_fw_qq_ev(head(args), 0, lex, ctx, st, cons([15, hd], kstk))
            elif (al_truthy(xa_sb_has_p(hn, al_at(ctx, 1))) and (not (hn in lex))):
                if (step >= 256):
                    return None
                else:
                    r = xa_umac_fw_invoke(hn, args, lex, ctx, st)
                    if (r is None):
                        return None
                    else:
                        return xa_umac_fw_ev(head(r), lex, al_wrap((step + 1)), ctx, tail(r), kstk)
            elif (al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")):
                if pairp(args):
                    if ((head(args) is None) or (pairp(head(args)) is None)):
                        return xa_umac_fw_ev_list(tail(args), lex, ctx, st, cons([1, [hd, head(args)]], kstk))
                    else:
                        return xa_umac_fw_let_step(hd, None, head(args), tail(args), lex, al_equal(hn, "let*"), lex, ctx, st, kstk)
                else:
                    return xa_umac_fw_co(expr, ctx, st, kstk)
            elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
                if (pairp(args) and pairp(tail(args))):
                    return xa_umac_fw_ev(nth(1, args), lex, 0, ctx, st, cons([3, hd, head(args), tail(tail(args)), xa_umac_fw_bind_ps(head(args), lex)], kstk))
                else:
                    return xa_umac_fw_co(expr, ctx, st, kstk)
            elif al_equal(hn, "lambda"):
                if pairp(args):
                    aft = tail(args)
                    blex = xa_umac_fw_bind_ps(head(args), lex)
                    if (pairp(aft) and symbolp(head(aft)) and al_equal(str(head(aft)), "->") and pairp(tail(aft))):
                        return xa_umac_fw_ev_list(tail(tail(aft)), blex, ctx, st, cons([1, [hd, head(args), head(aft), nth(1, aft)]], kstk))
                    else:
                        return xa_umac_fw_ev_list(aft, blex, ctx, st, cons([1, [hd, head(args)]], kstk))
                else:
                    return xa_umac_fw_co(expr, ctx, st, kstk)
            elif al_equal(hn, "cond"):
                if (args is None):
                    return xa_umac_fw_co([hd], ctx, st, kstk)
                else:
                    cl = head(args)
                    if (pairp(cl) and (xa_umac_fw_len(cl, 0) >= 1)):
                        return xa_umac_fw_ev_list(cl, lex, ctx, st, cons([5, None, tail(args), lex], cons([1, [hd]], kstk)))
                    else:
                        return xa_umac_fw_co(expr, ctx, st, kstk)
            elif al_equal(hn, "case"):
                if pairp(args):
                    return xa_umac_fw_ev(head(args), lex, 0, ctx, st, cons([4, hd, tail(args), lex], kstk))
                else:
                    return xa_umac_fw_co(expr, ctx, st, kstk)
            elif al_equal(hn, "match"):
                if pairp(args):
                    return xa_umac_fw_ev(head(args), lex, 0, ctx, st, cons([7, hd, tail(args), lex], kstk))
                else:
                    return xa_umac_fw_co(expr, ctx, st, kstk)
            elif al_equal(hn, "recv-match"):
                if (args is None):
                    return xa_umac_fw_co([hd], ctx, st, kstk)
                else:
                    return xa_umac_fw_match_cl(head(args), None, tail(args), True, lex, ctx, st, cons([1, [hd]], kstk))
            elif al_equal(hn, "->>"):
                if pairp(args):
                    return xa_umac_fw_ev(head(args), lex, 0, ctx, st, cons([11, hd, tail(args), lex], kstk))
                else:
                    return xa_umac_fw_co(expr, ctx, st, kstk)
            elif (pairp(args) and al_truthy(xa_str_in(hn, "if-some", "when-some", "if-match", "when-match"))):
                return None
            else:
                return xa_umac_fw_ev_list(args, lex, ctx, st, cons([1, [hd]], kstk))

# Continuation dispatcher mirroring `__xam_co`; returns `(cons val st)` or `nil` on fallback.
# local
def xa_umac_fw_co(val, ctx, st, kstk):
    if (kstk is None):
        return cons(val, st)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        k = head(fr)
        if al_num_eq(k, 0):
            nd = cons(val, nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_umac_fw_co(reverse(nd), ctx, st, rem)
            else:
                return xa_umac_fw_ev(head(td), nth(3, fr), 0, ctx, st, cons([0, nd, tail(td), nth(3, fr)], rem))
        elif al_num_eq(k, 1):
            return xa_umac_fw_co(xa_append_fast(nth(1, fr), val), ctx, st, rem)
        elif al_num_eq(k, 2):
            return xa_umac_fw_let_step(nth(1, fr), cons([nth(5, fr), val], nth(2, fr)), nth(3, fr), nth(4, fr), nth(6, fr), nth(7, fr), nth(8, fr), ctx, st, rem)
        elif al_num_eq(k, 3):
            return xa_umac_fw_ev_list(nth(3, fr), nth(4, fr), ctx, st, cons([1, [nth(1, fr), nth(2, fr), val]], rem))
        elif al_num_eq(k, 4):
            cls = nth(2, fr)
            if (cls is None):
                return xa_umac_fw_co([nth(1, fr), val], ctx, st, rem)
            else:
                cl = head(cls)
                if (pairp(cl) and (xa_umac_fw_len(cl, 0) >= 1)):
                    return xa_umac_fw_ev_list(tail(cl), nth(3, fr), ctx, st, cons([6, None, tail(cls), head(cl), nth(3, fr)], cons([1, [nth(1, fr), val]], rem)))
                else:
                    return xa_umac_fw_co(xa_append_fast([nth(1, fr), val], cls), ctx, st, rem)
        elif al_num_eq(k, 5):
            nd = cons(val, nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_umac_fw_co(reverse(nd), ctx, st, rem)
            else:
                cl = head(td)
                if (pairp(cl) and (xa_umac_fw_len(cl, 0) >= 1)):
                    return xa_umac_fw_ev_list(cl, nth(3, fr), ctx, st, cons([5, nd, tail(td), nth(3, fr)], rem))
                else:
                    return xa_umac_fw_co(xa_append_fast(reverse(nd), td), ctx, st, rem)
        elif al_num_eq(k, 6):
            nd = cons(cons(nth(3, fr), val), nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_umac_fw_co(reverse(nd), ctx, st, rem)
            else:
                cl = head(td)
                if (pairp(cl) and (xa_umac_fw_len(cl, 0) >= 1)):
                    return xa_umac_fw_ev_list(tail(cl), nth(4, fr), ctx, st, cons([6, nd, tail(td), head(cl), nth(4, fr)], rem))
                else:
                    return xa_umac_fw_co(xa_append_fast(reverse(nd), td), ctx, st, rem)
        elif al_num_eq(k, 7):
            cls = nth(2, fr)
            if (cls is None):
                return xa_umac_fw_co([nth(1, fr), val], ctx, st, rem)
            else:
                return xa_umac_fw_match_cl(head(cls), None, tail(cls), None, nth(3, fr), ctx, st, cons([1, [nth(1, fr), val]], rem))
        elif al_num_eq(k, 8):
            return xa_umac_fw_ev_list(nth(5, fr), nth(8, fr), ctx, st, cons([9, nth(1, fr), nth(2, fr), nth(3, fr), [nth(4, fr), val], nth(6, fr), nth(7, fr)], rem))
        elif al_num_eq(k, 9):
            cl = cons(nth(3, fr), xa_append_fast(nth(4, fr), val))
            nd = cons(cl, nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_umac_fw_co(reverse(nd), ctx, st, rem)
            else:
                return xa_umac_fw_match_cl(head(td), nd, tail(td), nth(5, fr), nth(6, fr), ctx, st, rem)
        elif al_num_eq(k, 10):
            return xa_umac_fw_ev_list(nth(4, fr), nth(6, fr), ctx, st, cons([9, nth(1, fr), nth(2, fr), [nth(3, fr), val], None, nth(5, fr), nth(6, fr)], rem))
        elif al_num_eq(k, 11):
            td = nth(2, fr)
            if (td is None):
                return xa_umac_fw_co([nth(1, fr), val], ctx, st, rem)
            else:
                return xa_umac_fw_tstep(head(td), None, tail(td), nth(3, fr), ctx, st, cons([1, [nth(1, fr), val]], rem))
        elif al_num_eq(k, 12):
            st0 = (cons(nth(3, fr), val) if al_truthy(nth(4, fr)) else val)
            nd = cons(st0, nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_umac_fw_co(reverse(nd), ctx, st, rem)
            else:
                return xa_umac_fw_tstep(head(td), nd, tail(td), nth(5, fr), ctx, st, rem)
        elif al_num_eq(k, 13):
            return xa_umac_fw_qq_ev(nth(1, fr), nth(2, fr), nth(3, fr), ctx, st, cons([14, val], rem))
        elif al_num_eq(k, 14):
            return xa_umac_fw_co(cons(nth(1, fr), val), ctx, st, rem)
        elif al_num_eq(k, 15):
            return xa_umac_fw_co([nth(1, fr), val], ctx, st, rem)
        elif al_num_eq(k, 17):
            xs = nth(1, fr)
            if (pairp(xs) is None):
                return xa_umac_fw_co(cons(val, xs), ctx, st, rem)
            else:
                return xa_umac_fw_qq_ev(head(xs), nth(2, fr), nth(3, fr), ctx, st, cons([17, tail(xs), nth(2, fr), nth(3, fr)], cons([14, val], rem)))
        else:
            nd = cons(val, nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_umac_fw_co(reverse(nd), ctx, st, rem)
            else:
                return xa_umac_fw_match_cl(head(td), nd, tail(td), nth(3, fr), nth(4, fr), ctx, st, rem)

# Extract module context from a top-level `def` header (mirror of `__xam_def_ctx`).
# local
def xa_umac_fw_def_ctx(own, hdr):
    if (not (own is None)):
        return own
    else:
        s = (head(hdr) if pairp(hdr) else hdr)
        if ((s is None) or (symbolp(s) is None)):
            return None
        else:
            nm = string_downcase(str(s))
            i = xa_mod_last_slash(nm, 0, -1)
            if ((i <= 0) or
                al_num_eq(string_find((nm + "/"), "/", al_wrap((i + 1))), al_wrap((i + 1))) or
                al_num_eq(string_find(nm, "__xam_", 0), 0) or
                al_num_eq(string_find(nm, "__xa_mh_", al_wrap((i + 1))), al_wrap((i + 1)))):
                return None
            else:
                return al_sub(nm, 0, i)

# Build initial lexical map carrying optional module owner under integer key `0`.
# local
def xa_umac_fw_ctx(m):
    if (m is None):
        return {}
    else:
        return map_put({}, 0, m)

# Expand parameter refinement predicates in `ps` under `lex`; returns `(cons ps2 st2)` or `nil`.
# local
def xa_umac_fw_exp_ps(ps, lex, ctx, st, acc):
    if (ps is None):
        return cons(reverse(acc), st)
    else:
        p = head(ps)
        if (pairp(p) and al_num_eq(xa_umac_fw_len(p, 0), 3)):
            r = xa_umac_fw_ev(nth(2, p), lex, 0, ctx, st, None)
            if (r is None):
                return None
            else:
                return xa_umac_fw_exp_ps(tail(ps), lex, ctx, tail(r), cons([head(p), nth(1, p), head(r)], acc))
        else:
            return xa_umac_fw_exp_ps(tail(ps), lex, ctx, st, cons(p, acc))

# Exact mirror of `__xam_has_res_l`: true when `result` appears unquoted inside return refinement candidate `stk`.
# local
def xa_umac_fw_has_res_l(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            if al_equal(string_downcase(str(x)), "result"):
                return True
            else:
                return xa_umac_fw_has_res_l(rem)
        elif pairp(x):
            hd = head(x)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or
                    al_equal(string_downcase(str(hd)), "__xa_vec_lit"))):
                return xa_umac_fw_has_res_l(rem)
            else:
                return xa_umac_fw_has_res_l(cons(head(x), cons(tail(x), rem)))
        else:
            return xa_umac_fw_has_res_l(rem)

# Exact mirror of `__xam_ret_ref_p`: true when a 2-element return type `(T pred)` carries an expandable refinement.
# local
def xa_umac_fw_ret_ref_p(rt):
    if (pairp(rt) and al_num_eq(xa_umac_fw_len(rt, 0), 2) and pairp(nth(1, rt))):
        t0 = head(rt)
        p0 = nth(1, rt)
        if (symbolp(t0) and (not (t0 is None))):
            ts = string_downcase(str(t0))
            if al_truthy(xa_str_in(ts, "values", "fn", "function", "struct", "?", "tuple", "record", "!record")):
                return None
            elif al_truthy(xa_str_in(ts, "list", "vec", "pvec", "!vec", "map", "!map", "pair", "future")):
                return al_or(
                    xa_umac_fw_has_res_l([p0]),
                    lambda: (
                        (
                            xa_str_in(
                                string_downcase(str(head(p0))),
                                "=",
                                "<",
                                ">",
                                "<=",
                                ">=",
                                "fx=",
                                "fx<",
                                "fx>",
                                "fx<=",
                                "fx>=",
                                "f64=",
                                "f64<",
                                "f64>",
                                "f64<=",
                                "f64>=",
                                "and",
                                "or",
                                "not",
                                "eq",
                                "equal",
                                "null",
                                "pairp",
                                "vecp",
                                "pvecp",
                                "mapp",
                                "numberp",
                                "stringp",
                                "symbolp",
                                "futurep"
                            )
                            if symbolp(head(p0))
                            else None
                        )
                        if pairp(p0)
                        else None
                    )
                )
            else:
                return True
        else:
            return True
    else:
        return None

# Expand return refinement + capability + body tail of a `def` form (mirror of `__xam_exp_rest`); returns `(cons rest2 st2)` or `nil`.
# local
def xa_umac_fw_exp_rest(rest, lex, ctx, st):
    if (pairp(rest) and
        symbolp(head(rest)) and
        al_equal(str(head(rest)), "->") and
        pairp(tail(rest)) and
        pairp(tail(tail(rest)))):
        rt = nth(1, rest)
        aft = tail(tail(rest))
        rt2 = (
            (
                lambda r0:
                    (None if (r0 is None) else cons([head(rt), head(r0)], tail(r0)))
            )(xa_umac_fw_ev(nth(1, rt), map_put(lex, "result", True), 0, ctx, st, None))
            if al_truthy(xa_umac_fw_ret_ref_p(rt))
            else cons(rt, st)
        )
        if (rt2 is None):
            return None
        elif (pairp(aft) and al_truthy(xa_umac_cap_spec_p(head(aft))) and pairp(tail(aft))):
            r1 = xa_umac_fw_ev_list(tail(aft), lex, ctx, tail(rt2), None)
            if (r1 is None):
                return None
            else:
                return cons(cons(head(rest), cons(head(rt2), cons(head(aft), head(r1)))), tail(r1))
        else:
            r1 = xa_umac_fw_ev_list(aft, lex, ctx, tail(rt2), None)
            if (r1 is None):
                return None
            else:
                return cons(cons(head(rest), cons(head(rt2), head(r1))), tail(r1))
    elif (pairp(rest) and al_truthy(xa_umac_cap_spec_p(head(rest))) and pairp(tail(rest))):
        r1 = xa_umac_fw_ev_list(tail(rest), lex, ctx, st, None)
        if (r1 is None):
            return None
        else:
            return cons(cons(head(rest), head(r1)), tail(r1))
    else:
        return xa_umac_fw_ev_list(rest, lex, ctx, st, None)

# Expand a top-level macro call chain (mirror of `__xam_exp_top_mac`); returns `(cons ef st2)` or `nil`.
# local
def xa_umac_fw_top_mac(f, step, lex, ctx, st):
    if (pairp(f) and
        symbolp(head(f)) and
        al_truthy(xa_sb_has_p(string_downcase(str(head(f))), al_at(ctx, 1)))):
        if ((xa_umac_fw_len(f, 0) < 0) or (step >= 256)):
            return None
        else:
            r = xa_umac_fw_invoke(string_downcase(str(head(f))), tail(f), lex, ctx, st)
            if (r is None):
                return None
            else:
                return xa_umac_fw_top_mac(head(r), al_wrap((step + 1)), lex, ctx, tail(r))
    else:
        return cons(f, st)

# Wrap expanded forms `xs` in `(__xa_mod_top own form)` onto `acc`.
# local
def xa_umac_fw_wrap_mtop(own, xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_umac_fw_wrap_mtop(own, tail(xs), cons([sym("__xa_mod_top"), own, head(xs)], acc))

# Tail-recursive top-level walker mirroring `__xam_tl` with explicit `tk` stack for `impl` and `__xa_mod_top`;
# returns `(cons forms st)` or `nil` on fallback.
# local
def xa_umac_fw_tl(todo, acc, own, ctx, st, tk):
    if (todo is None):
        done = reverse(acc)
        if (tk is None):
            return cons(done, st)
        else:
            fr = head(tk)
            rtk = tail(tk)
            if al_num_eq(head(fr), 0):
                return xa_umac_fw_tl(nth(1, fr), cons(cons(nth(2, fr), cons(nth(3, fr), done)), nth(4, fr)), nth(5, fr), ctx, st, rtk)
            else:
                return xa_umac_fw_tl(nth(1, fr), xa_umac_fw_wrap_mtop(nth(2, fr), done, nth(3, fr)), nth(4, fr), ctx, st, rtk)
    else:
        f = head(todo)
        rem = tail(todo)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "module") or
                al_equal(hn, "import") or
                al_equal(hn, "defmacro") or
                al_equal(hn, "law") or
                al_equal(hn, "bidi-law") or
                al_equal(hn, "verify-theorem")):
                return None
            elif al_truthy(xa_sb_has_p(hn, al_at(ctx, 1))):
                r = xa_umac_fw_top_mac(f, 0, xa_umac_fw_ctx(own), ctx, st)
                if (r is None):
                    return None
                else:
                    ef = head(r)
                    st1 = tail(r)
                    if (pairp(ef) and
                        symbolp(head(ef)) and
                        al_equal(string_downcase(str(head(ef))), "progn") and
                        (xa_umac_fw_len(ef, 0) >= 1)):
                        return xa_umac_fw_tl(xa_append_fast(tail(ef), rem), acc, own, ctx, st1, tk)
                    else:
                        return xa_umac_fw_tl(cons(ef, rem), acc, own, ctx, st1, tk)
            elif (al_equal(hn, "progn") and (xa_umac_fw_len(f, 0) >= 1)):
                return xa_umac_fw_tl(xa_append_fast(tail(f), rem), acc, own, ctx, st, tk)
            elif al_truthy(xa_str_in(
                hn,
                "struct",
                "defstruct",
                "data",
                "type",
                "trait",
                "export",
                "extern-c",
                "export-c",
                "__xa_struct_meta",
                "__xa_data_meta",
                "__xa_mod_priv_meta"
            )):
                return xa_umac_fw_tl(rem, cons(f, acc), own, ctx, st, tk)
            elif (xa_umac_mentions_fast_spine(f, None, al_at(ctx, 6)) is None):
                return xa_umac_fw_tl(rem, cons(f, acc), own, ctx, st, tk)
            elif (al_equal(hn, "impl") and (xa_umac_fw_len(f, 0) >= 2)):
                return xa_umac_fw_tl(tail(tail(f)), None, own, ctx, st, cons([0, rem, head(f), nth(1, f), acc, own], tk))
            elif ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                (xa_umac_fw_len(f, 0) >= 4)):
                ps = nth(2, f)
                lex = xa_umac_fw_bind_ps(ps, xa_umac_fw_ctx(xa_umac_fw_def_ctx(own, nth(1, f))))
                pr = xa_umac_fw_exp_ps(ps, lex, ctx, st, None)
                if (pr is None):
                    return None
                else:
                    rr = xa_umac_fw_exp_rest(tail(tail(tail(f))), lex, ctx, tail(pr))
                    if (rr is None):
                        return None
                    else:
                        return xa_umac_fw_tl(rem, cons(cons(head(f), cons(nth(1, f), cons(head(pr), head(rr)))), acc), own, ctx, tail(rr), tk)
            elif (al_equal(hn, "__xa_mod_top") and al_num_eq(xa_umac_fw_len(f, 0), 3)):
                return xa_umac_fw_tl([nth(2, f)], None, nth(1, f), ctx, st, cons([1, rem, nth(1, f), acc, own], tk))
            else:
                r = xa_umac_fw_ev(f, xa_umac_fw_ctx(own), 0, ctx, st, None)
                if (r is None):
                    return None
                else:
                    return xa_umac_fw_tl(rem, cons(head(r), acc), own, ctx, tail(r), tk)
        elif (xa_umac_mentions_fast_spine(f, None, al_at(ctx, 6)) is None):
            return xa_umac_fw_tl(rem, cons(f, acc), own, ctx, st, tk)
        else:
            r = xa_umac_fw_ev(f, xa_umac_fw_ctx(own), 0, ctx, st, None)
            if (r is None):
                return None
            else:
                return xa_umac_fw_tl(rem, cons(head(r), acc), own, ctx, tail(r), tk)

# Expand every `(idx . form)` item of `work` directly in host code; returns `(list amap mid tot gm rem-fuel)` or `nil`.
# local
def xa_umac_fw_work_loop(work, amap, ctx, st):
    if (work is None):
        return [amap, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3)]
    else:
        p = head(work)
        r = xa_umac_fw_tl([tail(p)], None, None, ctx, st, None)
        if (r is None):
            return None
        else:
            return xa_umac_fw_work_loop(tail(work), xa_avl_put(str(head(p)), head(r), amap), ctx, tail(r))

# Attempt direct pure host macro expansion for one wave under global fuel budget `left`; returns
# `(list amap nid ntot gm rem-left)` on success, or `nil` to fall back seamlessly to the sandbox JIT.
# local
def xa_umac_fast_exec_wave(ready, helpers, work, forms, start_id, privmap, mmod_al, ral, rset, rmeta, defids_map, prev_gm, left):
    if (left <= 0):
        return None
    else:
        fenv = xa_fev_build_env(ready, helpers, forms)
        if (fenv is None):
            return None
        else:
            wcap = (left if (left < 20000000) else 20000000)
            ctx = [
                fenv,
                rset,
                xa_umac_fw_priv_map(privmap),
                xa_umac_fw_al_map(mmod_al, {}),
                defids_map,
                xa_umac_fw_rmap(ral, {}),
                rmeta
            ]
            gm0 = (
                prev_gm
                if (not (prev_gm is None))
                else xa_umac_fw_ids_put(xa_umac_mg_uniq_loop([forms], None, None), xa_umac_fw_mgc(work, None, {}))
            )
            st0 = [start_id, 0, gm0, wcap, 33554432]
            res = xa_umac_fw_work_loop(work, None, ctx, st0)
            if (res is None):
                return None
            else:
                used = (wcap - nth(4, res))
                rem_left = ((left - used) if (left > used) else 0)
                return [nth(0, res), nth(1, res), nth(2, res), nth(3, res), rem_left]

# Materialize the sandbox bundle `(helpers + compiled macros + walker)` lazily only when the direct host fast path
# cannot handle a wave (e.g., complex helpers, shadowed builtins, errors, or fuel/depth fallbacks).
# local
def xa_umac_build_bundle(ready, helpers, privmap, hasauth, authcounts, pre_mset, ral):
    cr_macs = xa_umac_compile_ready(ready, 0, None, None, None, None, privmap, hasauth, authcounts, pre_mset, None, ral)
    mac_fns = head(cr_macs)
    walker = xa_std_parse_lisp(xa_umac_walker_src())
    return xa_append_fast(helpers, xa_append_fast(mac_fns, walker))

# Plan one macro-expansion wave lazily (without compiling macro ASTs or parsing `xa-umac-walker-src` unless fallback
# runs); returns `(t . (ready helpers skel work rset privmap hasauth authcounts pre-mset mmod-al ral defids-map forms2 rmeta))`
# or `(nil . err-msg)`.
# local
def xa_umac_plan_pass_lazy(forms, allow_pre, ifm):
    _tmc = (True if al_truthy(allow_pre) else xa_tr_chk_macro_collide(forms, ifm))
    col = xa_umac_collect_macros(forms, None, None)
    all_mset = head(col)
    macs = tail(col)
    hm = xa_umac_index_helpers_in(forms, None, None, allow_pre)
    sp = xa_umac_split_ready(macs, all_mset, head(hm), tail(hm), None, None, cons(None, None), None)
    ready = nth(0, sp)
    helpers = nth(2, sp)
    if (ready is None):
        return cons(
            None,
            "Macro dependency cycle: no defmacro can compile without expanding another active defmacro"
        )
    else:
        _xchk1 = xa_umac_chk_no_xam_in(ready, allow_pre)
        _xchk2 = xa_umac_chk_no_xam_in(helpers, allow_pre)
        pm_info = xa_mod_find_privmeta(forms, None, None, None, None)
        privmap = nth(1, pm_info)
        hasauth = nth(2, pm_info)
        authcounts = (nth(3, pm_info) if al_truthy(hasauth) else None)
        pre_mset = (xa_xao_before_sep_macs(forms, None) if al_truthy(allow_pre) else None)
        ral = xa_umac_mres_table(forms, ready, pre_mset)
        rmeta0 = xa_umac_ready_meta(ready, hasauth, authcounts, pre_mset, None, {})
        mmod_al = nth(0, rmeta0)
        defids_map = nth(1, rmeta0)
        ac2 = nth(2, rmeta0)
        forms2 = (xa_mod_update_privmeta(forms, ac2, None) if al_truthy(hasauth) else forms)
        rset = xa_umac_ready_set(ready, None)
        rmeta = xa_umac_build_rmeta(ready, rset, 0, 0, 0, None)
        part = xa_umac_partition_fast(forms2, rmeta, 0, None, None)
        return cons(
            True,
            [
                ready,
                helpers,
                head(part),
                tail(part),
                rset,
                privmap,
                hasauth,
                authcounts,
                pre_mset,
                mmod_al,
                ral,
                defids_map,
                forms2,
                rmeta
            ]
        )

# Plan one macro-expansion wave: reject any trait-method/macro collision (catching wave-generated macros), split ready
# macros, compile dispatchers+walker bundle, and partition forms into work batches.
def xa_umac_plan_pass_if(forms, allow_pre, ifm):
    pl = xa_umac_plan_pass_lazy(forms, allow_pre, ifm)
    if (head(pl) is None):
        return pl
    else:
        pi = tail(pl)
        bundle = xa_umac_build_bundle(nth(0, pi), nth(1, pi), nth(5, pi), nth(6, pi), nth(7, pi), nth(8, pi), nth(10, pi))
        return cons(True, [bundle, nth(2, pi), nth(3, pi), nth(4, pi), nth(1, pi)])

# Plan a standard macro-expansion wave with `__xam_p*` placeholder names disallowed.
def xa_umac_plan_pass(forms):
    return xa_umac_plan_pass_if(forms, None, None)

# Internal wave loop threading optional cached gensym-owner map `prev-gm` across consecutive fast-path waves.
# local
# !caps: !jit
def xa_umac_run_pass_core_gm(forms, start_id, pass_num, allow_pre, hset, left, ifm, seen_unit, imp_unqual, prev_gm):
    uforms = (xa_xao_after_sep(forms) if al_truthy(allow_pre) else forms)
    seen_unit2 = xa_tr_macro_names(uforms, seen_unit)
    _tmc = xa_tr_chk_macro_set(uforms, ifm, seen_unit2)
    _tic = xa_tr_chk_unqual_imports(uforms, ifm, imp_unqual)
    _tnc = xa_umac_chk_trait_names(uforms, imp_unqual)
    if (xa_umac_has_defmacro_p(forms) is None):
        return cons(True, [forms, hset, seen_unit2])
    elif (pass_num >= 16):
        return cons(None, "Macro expansion meta-pass limit exceeded (max 16)")
    else:
        _pchk = (xa_mod_chk_privs_pre(uforms) if al_equal(pass_num, 0) else True)
        plan = xa_umac_plan_pass_lazy(forms, allow_pre, ifm)
        if (head(plan) is None):
            return plan
        else:
            pi = tail(plan)
            ready = nth(0, pi)
            helpers = nth(1, pi)
            skel = nth(2, pi)
            work = nth(3, pi)
            rset = nth(4, pi)
            hset2 = xa_umac_record_priv_helpers(helpers, hset)
            fast = xa_umac_fast_exec_wave(ready, helpers, work, nth(12, pi), start_id, nth(5, pi), nth(9, pi), nth(10, pi), rset, nth(13, pi), nth(11, pi), prev_gm, left)
            if (not (fast is None)):
                nforms = xa_umac_splice_skel(skel, nth(0, fast), None)
                return xa_umac_run_pass_core_gm(nforms, nth(1, fast), (pass_num + 1), allow_pre, hset2, nth(4, fast), ifm, seen_unit2, imp_unqual, nth(3, fast))
            else:
                bundle = xa_umac_build_bundle(ready, helpers, nth(5, pi), nth(6, pi), nth(7, pi), nth(8, pi), nth(10, pi))
                smgs = xa_umac_mg_uniq_loop([forms], None, None)
                bres = xa_umac_exec_batches(bundle, work, start_id, 0, None, True, 512, left, rset, smgs)
                if (head(bres) is None):
                    return bres
                else:
                    bo = tail(bres)
                    nforms = xa_umac_splice_skel(skel, nth(0, bo), None)
                    return xa_umac_run_pass_core_gm(nforms, nth(1, bo), (pass_num + 1), allow_pre, hset2, nth(3, bo), ifm, seen_unit2, imp_unqual, None)

# Execute iterative macro-expansion waves (up to 16 passes), preferring the direct pure host fast path when eligible
# and falling back seamlessly to sandbox batches, tracking every macro name defined in the unit across all waves.
# Returns `(t final-forms hset seen-unit)` or `(nil . err-msg)`.
# !caps: !jit
def xa_umac_run_pass_core(forms, start_id, pass_num, allow_pre, hset, left, ifm, seen_unit, imp_unqual):
    return xa_umac_run_pass_core_gm(forms, start_id, pass_num, allow_pre, hset, left, ifm, seen_unit, imp_unqual, None)

# Execute iterative macro-expansion waves (up to 16 passes) in sandbox batches, checking trait/macro collisions
# against both `forms` and sibling metadata `ifm` on every wave and accumulating private macro helper candidates.
# !caps: !jit
def xa_umac_run_pass_if(forms, start_id, pass_num, allow_pre, hset, left, ifm):
    res = xa_umac_run_pass_core(forms, start_id, pass_num, allow_pre, hset, left, ifm, None, None)
    if (head(res) is None):
        return res
    else:
        return cons(True, cons(nth(0, tail(res)), nth(1, tail(res))))

# Execute iterative macro-expansion waves with no sibling interface metadata.
# !caps: !jit
def xa_umac_run_pass_h(forms, start_id, pass_num, allow_pre, hset, left):
    return xa_umac_run_pass_if(forms, start_id, pass_num, allow_pre, hset, left, None)

# Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
# imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds. When
# `mpm-allowed` is non-nil (Tier-1 private-module expansion), any Wave >= 1 macro input introducing a new
# unqualified non-gensym symbol absent from the original source fails closed so dynamic multi-wave synthesis cannot
# bypass caller ambient-shadow checks.
# !caps: (!try !jit)
def xa_umac_run_pass_try_mpm(forms, start_id, pass_num, hset, left, seen_all, imp_unqual, mpm_allowed):
    htry = xa_try(
        (lambda : (
            lambda seen2:
                (
                    lambda _tmc:
                        (
                            lambda _tic:
                                (
                                    lambda _tnc:
                                        (
                                            lambda hasm:
                                                (
                                                    lambda _symc:
                                                        cons(hasm, seen2)
                                                )((
                                                        xa_mpm_chk_wave_syms_loop([forms], mpm_allowed)
                                                        if (al_truthy(hasm) and (pass_num > 0) and (not (mpm_allowed is None)))
                                                        else True
                                                    ))
                                        )(xa_umac_has_defmacro_p(forms))
                                )(xa_umac_chk_trait_names(forms, imp_unqual))
                        )(xa_tr_chk_unqual_imports(forms, None, imp_unqual))
                )(xa_tr_chk_macro_set(forms, None, seen2))
        )(xa_tr_macro_names(forms, seen_all)))
    )
    if (not al_equal(al_at(htry, 0), sym("ok"))):
        return cons(None, (al_at(htry, 1) if stringp(al_at(htry, 1)) else format_sexp(al_at(htry, 1))))
    elif (head(al_at(htry, 1)) is None):
        return cons(True, cons(forms, hset))
    elif (pass_num >= 16):
        return cons(None, "Macro expansion meta-pass limit exceeded (max 16)")
    else:
        seen2 = tail(al_at(htry, 1))
        ptry = xa_try(
            (lambda : (
                lambda _pchk:
                    xa_umac_plan_pass_lazy(forms, None, None)
            )((xa_mod_chk_privs_pre(forms) if al_equal(pass_num, 0) else True)))
        )
        if (not al_equal(al_at(ptry, 0), sym("ok"))):
            return cons(None, (al_at(ptry, 1) if stringp(al_at(ptry, 1)) else format_sexp(al_at(ptry, 1))))
        else:
            plan = al_at(ptry, 1)
            if (head(plan) is None):
                return plan
            else:
                pi = tail(plan)
                ready = nth(0, pi)
                helpers = nth(1, pi)
                skel = nth(2, pi)
                work = nth(3, pi)
                rset = nth(4, pi)
                hset2 = xa_umac_record_priv_helpers(helpers, hset)
                ftry = xa_try((lambda : xa_umac_fast_exec_wave(ready, helpers, work, nth(12, pi), start_id, nth(5, pi), nth(9, pi), nth(10, pi), rset, nth(13, pi), nth(11, pi), None, left)))
                fast = (al_at(ftry, 1) if al_equal(al_at(ftry, 0), sym("ok")) else None)
                if (not (fast is None)):
                    stry = xa_try((lambda : xa_umac_splice_skel(skel, nth(0, fast), None)))
                    if (not al_equal(al_at(stry, 0), sym("ok"))):
                        return cons(None, (al_at(stry, 1) if stringp(al_at(stry, 1)) else format_sexp(al_at(stry, 1))))
                    else:
                        return xa_umac_run_pass_try_mpm(al_at(stry, 1), nth(1, fast), (pass_num + 1), hset2, nth(4, fast), seen2, imp_unqual, mpm_allowed)
                else:
                    btry = xa_try((lambda : xa_umac_build_bundle(ready, helpers, nth(5, pi), nth(6, pi), nth(7, pi), nth(8, pi), nth(10, pi))))
                    if (not al_equal(al_at(btry, 0), sym("ok"))):
                        return cons(None, (al_at(btry, 1) if stringp(al_at(btry, 1)) else format_sexp(al_at(btry, 1))))
                    else:
                        smgs = xa_umac_mg_uniq_loop([forms], None, None)
                        bres = xa_umac_exec_batches(al_at(btry, 1), work, start_id, 0, None, True, 512, left, rset, smgs)
                        if (head(bres) is None):
                            return bres
                        else:
                            bo = tail(bres)
                            stry = xa_try((lambda : xa_umac_splice_skel(skel, nth(0, bo), None)))
                            if (not al_equal(al_at(stry, 0), sym("ok"))):
                                return cons(None, (al_at(stry, 1) if stringp(al_at(stry, 1)) else format_sexp(al_at(stry, 1))))
                            else:
                                return xa_umac_run_pass_try_mpm(al_at(stry, 1), nth(1, bo), (pass_num + 1), hset2, nth(3, bo), seen2, imp_unqual, mpm_allowed)

# Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
# imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds.
# !caps: (!try !jit)
def xa_umac_run_pass_try_core(forms, start_id, pass_num, hset, left, seen_all, imp_unqual):
    return xa_umac_run_pass_try_mpm(forms, start_id, pass_num, hset, left, seen_all, imp_unqual, None)

# macro-time helper copies (`<mod>/__xa_mh_<name>`, see xa-mod-rw-def-copy) only serve the macro program: drop them
# from the expanded program so the run-time code is exactly the module's own definitions
def xa_mh_copy_form_p(f):
    fn = (xa_def_hdr_name(nth(1, f)) if (pairp(f) and symbolp(head(f)) and pairp(tail(f))) else None)
    return (
        (
            al_bool((string_find(string_downcase(str(fn)), "/__xa_mh_", 0) >= 0))
            if al_truthy((
                lambda hn:
                    (
                        al_equal(hn, "def") or
                        (al_equal(hn, "defun") or (al_equal(hn, "def-") or al_equal(hn, "defun-local")))
                    )
            )(string_downcase(str(head(f)))))
            else None
        )
        if (not (fn is None))
        else None
    )

# Filter out `<mod>/__xa_mh_*` macro-time helper copies from an expanded form list.
def xa_mh_strip_loop(forms, acc):
    if (forms is None):
        return reverse(acc)
    elif al_truthy(xa_mh_copy_form_p(head(forms))):
        return xa_mh_strip_loop(tail(forms), acc)
    else:
        return xa_mh_strip_loop(tail(forms), cons(head(forms), acc))

# Entry point removing module-internal macro-time helper copies after macro expansion finishes.
def xa_mh_strip(forms):
    return xa_mh_strip_loop(forms, None)

# Privacy map of the `__xa_mod_priv_meta` record that module flattening put in macro-expanded `forms` (nil without
# modules): enforcement strips the record before struct/data/trait expansion runs, so callers keep the map.
def xa_umac_out_privmap(hasm, forms):
    if al_truthy(hasm):
        return nth(1, xa_mod_find_privmeta(forms, None, None, None, None))
    else:
        return None

# Give the helpers struct/data/trait expansion generated after a user-macro expansion stripped `__xa_mod_priv_meta`
# (`make-*`, predicates, accessors, updaters, impl helpers, specializations of a private generic) the module privacy
# the final enforcement of a macro-free build gives them, so `--no-macro-cache` matches a warm Tier-1 build byte for
# byte.
def xa_mod_localize_gen_privs(forms, pm):
    return xa_mod_localize_priv_defs(forms, pm, None)

# Body of `xa-expand-user-macros-safe-opts` with fused prescan flags `pf` (`>= 0`) after `defmacro` detection.
# local
# !caps: !jit
def xa_expand_user_macros_safe_body_pf(forms0, allow_stash, ifm, pf: int):
    pr = xa_umac_prep_opts_pf(forms0, allow_stash, ifm, pf)
    hasm = nth(0, pr)
    mforms = nth(1, pr)
    start_id = nth(2, pr)
    imp_unqual = nth(3, pr)
    scope = nth(4, pr)
    zero_mg = nth(5, pr)
    res = xa_umac_run_pass_core_gm(mforms, start_id, 0, None, None, xa_umac_total_fuel(), ifm, None, imp_unqual, ({} if al_truthy(zero_mg) else None))
    if (head(res) is None):
        return res
    else:
        out0 = nth(0, tail(res))
        hset = nth(1, tail(res))
        out1 = (xa_mod_enforce_privs(xa_mh_strip(out0)) if al_truthy(hasm) else out0)
        _chk = xa_check_no_internal_ops_opts(out1, allow_stash)
        _msc = xa_umac_chk_scope_traits(out1, scope)
        out = xa_umac_prune_dead_helpers(out1, hset)
        return cons(True, cons(out, xa_umac_out_privmap(hasm, out0)))

# Body of `xa-expand-user-macros-safe-opts` after `xa-umac-scan-mf-top` already confirmed a `defmacro` is present.
# local
# !caps: !jit
def xa_expand_user_macros_safe_body(forms0, allow_stash, ifm):
    return xa_expand_user_macros_safe_body_pf(forms0, allow_stash, ifm, -1)

# Expand all user `defmacro` definitions safely in `--caps none` sandboxes, enforce module privacy, and prune
# dead private helpers (optionally allowing host stash ops in trusted evaluator builds); returns
# `(t forms . privmap)` (see `xa-umac-out-privmap`) or `(nil . err-msg)`.
# !caps: !jit
def xa_expand_user_macros_safe_opts(forms0, allow_stash, ifm):
    if (xa_umac_scan_mf_top(forms0, None, None) is None):
        return cons(True, cons(forms0, None))
    else:
        return xa_expand_user_macros_safe_body(forms0, allow_stash, ifm)

# Daemon-safe (`xa-try`) newtype desugar around `xa-expand-user-macros-try-core`, returning its `(t forms . privmap)`
# or `(nil . err-msg)`, with macro-generated newtype declarations desugared too.
# !caps: (!try !jit)
def xa_expand_user_macros_try(forms0):
    dtry = xa_try((lambda : xa_nt_desugar_forms(forms0)))
    if (not al_equal(al_at(dtry, 0), sym("ok"))):
        return cons(None, (al_at(dtry, 1) if stringp(al_at(dtry, 1)) else format_sexp(al_at(dtry, 1))))
    else:
        r = xa_expand_user_macros_try_core(al_at(dtry, 1))
        if (head(r) is None):
            return r
        else:
            etry = xa_try((lambda : xa_nt_desugar_forms(head(tail(r)))))
            if al_equal(al_at(etry, 0), sym("ok")):
                return cons(True, cons(al_at(etry, 1), tail(tail(r))))
            else:
                return cons(None, (al_at(etry, 1) if stringp(al_at(etry, 1)) else format_sexp(al_at(etry, 1))))

# Daemon-safe (`xa-try`) entrypoint expanding user macros and returning `(t forms . privmap)` or `(nil . err-msg)`.
# !caps: (!try !jit)
def xa_expand_user_macros_try_core(forms0):
    htry = xa_try((lambda : xa_umac_has_defmacro_p(forms0)))
    if (not al_equal(al_at(htry, 0), sym("ok"))):
        return cons(None, (al_at(htry, 1) if stringp(al_at(htry, 1)) else format_sexp(al_at(htry, 1))))
    elif (al_at(htry, 1) is None):
        xtry = xa_try((lambda : xa_umac_chk_no_xam_defs(forms0)))
        if al_equal(al_at(xtry, 0), sym("ok")):
            return cons(True, cons(forms0, None))
        else:
            return cons(None, (al_at(xtry, 1) if stringp(al_at(xtry, 1)) else format_sexp(al_at(xtry, 1))))
    else:
        ptry = xa_try((lambda : xa_umac_prep(forms0)))
        if (not al_equal(al_at(ptry, 0), sym("ok"))):
            return cons(None, (al_at(ptry, 1) if stringp(al_at(ptry, 1)) else format_sexp(al_at(ptry, 1))))
        else:
            pr = al_at(ptry, 1)
            hasm = nth(0, pr)
            mforms = nth(1, pr)
            start_id = nth(2, pr)
            imp_unqual = nth(3, pr)
            scope = nth(4, pr)
            res = xa_umac_run_pass_try_core(mforms, start_id, 0, None, xa_umac_total_fuel(), None, imp_unqual)
            if (head(res) is None):
                return res
            else:
                etry = xa_try(
                    (lambda : (
                        lambda out0:
                            (
                                lambda hset:
                                    (
                                        lambda out1:
                                            (
                                                lambda _chk:
                                                    (
                                                        lambda _msc:
                                                            cons(xa_umac_prune_dead_helpers(out1, hset), xa_umac_out_privmap(hasm, out0))
                                                    )(xa_umac_chk_scope_traits(out1, scope))
                                            )(xa_check_no_internal_ops(out1))
                                    )((xa_mod_enforce_privs(xa_mh_strip(out0)) if al_truthy(hasm) else out0))
                            )(tail(tail(res)))
                    )(head(tail(res))))
                )
                if al_equal(al_at(etry, 0), sym("ok")):
                    return cons(True, al_at(etry, 1))
                else:
                    return cons(None, (al_at(etry, 1) if stringp(al_at(etry, 1)) else format_sexp(al_at(etry, 1))))

# Top-level user macro expander raising a compile error on expansion failure (optionally allowing host stash ops).
# !caps: !jit
def xa_expand_user_macros_opts(forms0, allow_stash):
    return xa_expand_user_macros_if(forms0, allow_stash, None)

# Expand user macros (field type names of sibling XIF metadata `ifm` recognized), raising a compile error on failure;
# returns `(forms . privmap)` for `xa-mod-localize-gen-privs`.
# !caps: !jit
def xa_expand_user_macros_pm(forms0, allow_stash, ifm):
    pf0 = xa_umac_prescan_top(forms0, None, 0)
    nt_clean = al_bool(al_num_eq((pf0 & 20), 0))
    forms1 = (forms0 if al_truthy(nt_clean) else xa_nt_desugar_forms(forms0))
    pf = (pf0 if al_eq(forms1, forms0) else -1)
    spm = None
    if (xa_umac_scan_mf_top(forms1, None, None) is None):
        return cons(forms1, spm)
    else:
        r = xa_expand_user_macros_safe_body_pf(forms1, allow_stash, ifm, pf)
        if al_truthy(head(r)):
            return cons(xa_umac_nt_desugar_fast(head(tail(r))), (spm if (tail(tail(r)) is None) else tail(tail(r))))
        else:
            raise RuntimeError(("Macro expansion error: " + tail(r)))

# Expand user macros after recognizing field type names supplied by sibling XIF metadata.
# !caps: !jit
def xa_expand_user_macros_if(forms0, allow_stash, ifm):
    return head(xa_expand_user_macros_pm(forms0, allow_stash, ifm))

# Top-level user macro expander raising a compile error on expansion failure (fast no-op when no `defmacro` exists).
# !caps: !jit
def xa_expand_user_macros(forms0):
    return xa_expand_user_macros_opts(forms0, None)

# Unified program frontend expansion: runs user macro expansion if `defmacro` is present, else normalizes vec literals and expands modules.
# !caps: !jit
def xa_expand_program(forms0):
    return xa_expand_program_if(forms0, None)

# Check whether a formatted `f64` string already contains `.`, `e`, or `E` so integer-valued floats get a `.0` suffix.
def xa_fmt_f64_has_dot_exp_p(s, i, n):
    if (i >= n):
        return None
    else:
        cc = al_at(s, i)
        if (al_equal(cc, 46) or al_equal(cc, 101) or al_equal(cc, 69)):
            return True
        else:
            return xa_fmt_f64_has_dot_exp_p(s, (i + 1), n)

# Format an `f64` value as valid readable Alien source (`1e999`, `-1e999`, or decimal with `.0`), failing closed on
# `NaN` because Alien's reader has no `NaN` literal (emitting `(f64 "nan")` corrupts quoted data and invites capture).
def xa_fmt_src_f64(x):
    if (not al_num_eq(x, x)):
        raise RuntimeError("Cannot serialize f64 NaN as Alien source (no NaN reader literal)")
    else:
        s = f64_to_str(x)
        if al_equal(s, "inf"):
            return "1e999"
        elif al_equal(s, "-inf"):
            return "-1e999"
        elif al_truthy(xa_fmt_f64_has_dot_exp_p(s, 0, al_len(s))):
            return s
        else:
            return (s + ".0")

# Recognize a proper `(__xa_vec_lit ...)` list form so the source printer renders it back as `#(...)`.
def xa_fmt_src_is_veclit_p(v):
    if (pairp(v) is None):
        return None
    else:
        hd = head(v)
        return (
            (xa_std_proper_list_p(tail(v)) if al_equal(str(hd), "__xa_vec_lit") else None)
            if symbolp(hd)
            else None
        )

# Recognize a proper 2-element `(unquote x)`, `(unquote-splicing x)`, or `(quasiquote x)` form for quasiquote depth tracking.
def xa_fmt_src_is_qq_form_p(v):
    if (pairp(v) and symbolp(head(v)) and pairp(tail(v)) and (tail(tail(v)) is None)):
        hn = string_downcase(str(head(v)))
        return (al_equal(hn, "unquote") or (al_equal(hn, "unquote-splicing") or al_equal(hn, "quasiquote")))
    else:
        return None

# Return the element printer mode for vectors (`mode` inside `case` keys or quasiquote templates, else `4`).
def xa_fmt_src_vec_mode(mode):
    if (al_equal(mode, 6) or (mode >= 10)):
        return mode
    else:
        return 4

# Push reversed list elements onto the worklist using `(m0 m1 m2)` for indices `0`, `1`, and `>= 2`.
def xa_fmt_src_push_rev_modes(relems, idx, m0, m1, m2, stk):
    if (relems is None):
        return stk
    else:
        itm = head(relems)
        nxt = tail(relems)
        em = (m0 if al_equal(idx, 0) else (m1 if al_equal(idx, 1) else m2))
        s1 = cons(cons(1, cons(em, itm)), stk)
        if (nxt is None):
            return s1
        else:
            s2 = cons(cons(0, " "), s1)
            return xa_fmt_src_push_rev_modes(nxt, (idx - 1), m0, m1, m2, s2)

# Push reversed list elements separated by spaces onto the iterative S-expression source-printer worklist.
def xa_fmt_src_push_rev_elems(relems, mode, stk):
    if (relems is None):
        return stk
    else:
        itm = head(relems)
        nxt = tail(relems)
        s1 = cons(cons(1, cons(mode, itm)), stk)
        if (nxt is None):
            return s1
        else:
            s2 = cons(cons(0, " "), s1)
            return xa_fmt_src_push_rev_elems(nxt, mode, s2)

# Push vector elements separated by spaces onto the iterative source-printer worklist using `vmode`.
def xa_fmt_src_push_vec_elems(v, i, vmode, stk):
    if (i < 0):
        return stk
    else:
        s1 = cons(cons(1, cons(vmode, al_vec_ref(v, i))), stk)
        s2 = (cons(cons(0, " "), s1) if (i > 0) else s1)
        return xa_fmt_src_push_vec_elems(v, (i - 1), vmode, s2)

# Push an improper dotted-pair tail (` . <tail>`) onto the iterative source-printer worklist.
def xa_fmt_src_pair_tail(tail_2, mode, stk):
    if (tail_2 is None):
        return stk
    else:
        s1 = cons(cons(1, cons(mode, tail_2)), stk)
        return cons(cons(0, " . "), s1)

# Collect a list spine in reverse order with element count and terminating tail, stopping before embedded
# `__xa_vec_lit` forms (and before dotted `unquote`/`unquote-splicing`/`quasiquote` tails inside quasiquote).
def xa_fmt_src_collect_list(cur, mode, acc, cnt):
    if (pairp(cur) is None):
        return [acc, cur, cnt]
    elif al_truthy(xa_fmt_src_is_veclit_p(cur)):
        return [acc, cur, cnt]
    elif ((mode >= 10) and (cnt > 0) and al_truthy(xa_fmt_src_is_qq_form_p(cur))):
        return [acc, cur, cnt]
    else:
        return xa_fmt_src_collect_list(tail(cur), mode, cons(head(cur), acc), (cnt + 1))

# Compute `(m0 m1 m2)` child modes for a list pair, mirroring `xa-nvl-modes` / `xa-nvl-visit-qq-pair` so
# code-position `(quote <f64>)` unquotes only in true code mode (never inside quotes, quasiquotes, or `case` keys).
def xa_fmt_src_list_modes(mode, item):
    hd = head(item)
    tl = tail(item)
    hn = (string_downcase(str(hd)) if symbolp(hd) else "")
    if (mode >= 10):
        if ((al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")) and
            pairp(tl) and
            (tail(tl) is None)):
            nk = (1 if al_equal(mode, 10) else (mode - 1))
            return [1, nk, nk]
        elif (al_equal(hn, "quasiquote") and pairp(tl) and (tail(tl) is None)):
            return [1, (mode + 1), (mode + 1)]
        else:
            return [mode, mode, mode]
    elif al_equal(mode, 4):
        return [4, 4, 4]
    elif al_equal(mode, 6):
        return [6, 6, 6]
    elif al_equal(mode, 5):
        return [6, 1, 1]
    elif al_equal(hn, "quote"):
        return [1, 4, 4]
    elif al_equal(hn, "quasiquote"):
        return [1, 10, 10]
    elif al_equal(hn, "case"):
        return [1, 1, 5]
    else:
        return [1, 1, 1]

# Render a pair form as `#(...)`, `'datum` (unquoting f64 only in true code mode), or a proper/dotted list.
def xa_fmt_src_pair(item, mode, stk, out, lp, rp):
    if al_truthy(xa_fmt_src_is_veclit_p(item)):
        elems = tail(item)
        if (elems is None):
            return xa_fmt_src_loop(stk, cons("#()", out), lp, rp)
        else:
            s1 = cons(cons(0, rp), stk)
            s2 = xa_fmt_src_push_rev_elems(reverse(elems), xa_fmt_src_vec_mode(mode), s1)
            return xa_fmt_src_loop(s2, cons(("#" + lp), out), lp, rp)
    elif al_truthy(xa_std_is_quote_form(item)):
        qval = nth(1, item)
        if (al_equal(mode, 1) and f64p(qval)):
            return xa_fmt_src_loop(stk, cons(xa_fmt_src_f64(qval), out), lp, rp)
        else:
            return xa_fmt_src_loop(cons(cons(1, cons(4, qval)), stk), cons("'", out), lp, rp)
    else:
        col = xa_fmt_src_collect_list(item, mode, None, 0)
        relems = nth(0, col)
        tail_2 = nth(1, col)
        cnt = nth(2, col)
        ms = xa_fmt_src_list_modes(mode, item)
        m0 = nth(0, ms)
        m1 = nth(1, ms)
        m2 = nth(2, ms)
        s1 = cons(cons(0, rp), stk)
        s2 = xa_fmt_src_pair_tail(tail_2, m2, s1)
        s3 = xa_fmt_src_push_rev_modes(relems, (cnt - 1), m0, m1, m2, s2)
        return xa_fmt_src_loop(s3, cons(lp, out), lp, rp)

# Iterative stack-based S-expression printer turning expanded AST values back into valid Alien source text.
def xa_fmt_src_loop(stk, out, lp, rp):
    if (stk is None):
        return xa_std_join_rev(out)
    else:
        top = head(stk)
        rem = tail(stk)
        tag = head(top)
        if al_equal(tag, 0):
            return xa_fmt_src_loop(rem, cons(tail(top), out), lp, rp)
        else:
            payload = tail(top)
            mode = head(payload)
            item = tail(payload)
            if (item is None):
                return xa_fmt_src_loop(rem, cons("nil", out), lp, rp)
            elif symbolp(item):
                return xa_fmt_src_loop(rem, cons(xa_std_sym_repr(str(item)), out), lp, rp)
            elif f64p(item):
                return xa_fmt_src_loop(rem, cons(xa_fmt_src_f64(item), out), lp, rp)
            elif numberp(item):
                return xa_fmt_src_loop(rem, cons(str(item), out), lp, rp)
            elif stringp(item):
                return xa_fmt_src_loop(rem, cons(xa_std_escape_str(item), out), lp, rp)
            elif vecp(item):
                n = al_len(item)
                if al_equal(n, 0):
                    return xa_fmt_src_loop(rem, cons("#()", out), lp, rp)
                else:
                    s1 = cons(cons(0, rp), rem)
                    s2 = xa_fmt_src_push_vec_elems(item, (n - 1), xa_fmt_src_vec_mode(mode), s1)
                    return xa_fmt_src_loop(s2, cons(("#" + lp), out), lp, rp)
            elif pairp(item):
                return xa_fmt_src_pair(item, mode, rem, out, lp, rp)
            else:
                return xa_fmt_src_loop(rem, cons(format_sexp(item), out), lp, rp)

# Format a sequence of top-level expanded forms separated by blank lines into a source program string.
def xa_fmt_src_prog_loop(forms, acc, lp, rp):
    if (forms is None):
        return xa_std_join_rev(cons("\n", acc))
    else:
        job = cons(1, cons(1, head(forms)))
        fstr = xa_fmt_src_loop([job], None, lp, rp)
        nxt = tail(forms)
        if (nxt is None):
            return xa_fmt_src_prog_loop(nxt, cons(fstr, acc), lp, rp)
        else:
            return xa_fmt_src_prog_loop(nxt, cons("\n\n", cons(fstr, acc)), lp, rp)

# Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
# local
def xa_umac_build_rmeta_ex(ready, rset, m0, m1, m2, hi, lmask, lm0, lm1, lm2, lhi):
    if (ready is None):
        return [rset, m0, m1, m2, hi, lmask, lm0, lm1, lm2, lhi]
    else:
        mn = string_downcase(str(nth(1, head(ready))))
        n = al_len(mn)
        c = (al_at(mn, 0) if (n > 0) else 0)
        lc = (al_at(mn, al_wrap((n - 1))) if (n > 0) else 0)
        nlm = (lmask | al_wrap((1 << ((n if (n < 60) else 60) & 63))))
        v1 = xa_umac_mask_add_byte(c, m0, m1, m2, hi)
        v2 = (
            xa_umac_mask_add_byte(al_wrap((c - 32)), al_at(v1, 0), al_at(v1, 1), al_at(v1, 2), al_at(v1, 3))
            if ((c >= 97) and (c <= 122))
            else v1
        )
        lv1 = xa_umac_mask_add_byte(lc, lm0, lm1, lm2, lhi)
        lv2 = (
            xa_umac_mask_add_byte(al_wrap((lc - 32)), al_at(lv1, 0), al_at(lv1, 1), al_at(lv1, 2), al_at(lv1, 3))
            if ((lc >= 97) and (lc <= 122))
            else lv1
        )
        return xa_umac_build_rmeta_ex(tail(ready), rset, al_at(v2, 0), al_at(v2, 1), al_at(v2, 2), al_at(v2, 3), nlm, al_at(lv2, 0), al_at(lv2, 1), al_at(lv2, 2), al_at(lv2, 3))

