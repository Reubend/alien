# [Alien pure view (python) | 38 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Exact head symbol of one metadata text `(<head> ...)`, lowercased, so `__xa_impl_meta` and `__xa_impl_meta2`
# are never confused by a prefix test.
def xal_t15_meta_head(m: str) -> str:
    if ((al_len(m) < 2) or (not al_num_eq(al_at(m, 0), 40))):
        return ""
    else:
        return string_downcase(al_sub(m, 1, xal_t15_head_end(m, 1, al_len(m))))

# Index of the first space, newline or closing parenthesis at or after `i`.
def xal_t15_head_end(m: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    elif al_truthy((
        lambda c:
            (
                al_bool(al_num_eq(c, 32)) or
                (al_bool(al_num_eq(c, 10)) or (al_bool(al_num_eq(c, 9)) or al_bool(al_num_eq(c, 41))))
            )
    )(al_at(m, i))):
        return i
    else:
        return xal_t15_head_end(m, al_wrap((i + 1)), n)

# Tests whether a datum is a non-empty string.
def xal_t15_str_p(x) -> bool:
    return (stringp(x) and al_bool((al_len(x) > 0)))

# Tests whether a datum is a proper list of non-empty strings.
def xal_t15_strs_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif al_truthy(xal_t15_str_p(head(xs))):
        return xal_t15_strs_p(tail(xs))
    else:
        return None

# Tests whether every element of a list is a fixnum index below `n`.
def xal_t15_idxs_p(xs, n: int) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (numberp(head(xs)) and (not f64p(head(xs))) and (head(xs) >= 0) and (head(xs) < n)):
        return xal_t15_idxs_p(tail(xs), n)
    else:
        return None

# Validates the method tuples of a meta2 trait record: name, parameter pairs, return type, effects, contracts.
def xal_t15_methods_p(ms, eparams: XalStrlist) -> bool:
    if (ms is None):
        return True
    elif (not pairp(ms)):
        return None
    else:
        m = head(ms)
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xal_t15_methods_p(tail(ms), eparams)
                                        if al_truthy((True if (nth(4, m) is None) else xal_xif_trait_ctrs_p(nth(4, m))))
                                        else None
                                    )
                                    if al_truthy(xal_t18_method_effs_p(nth(3, m), eparams))
                                    else None
                                )
                                if (not (nth(2, m) is None))
                                else None
                            )
                            if al_truthy(xal_xif_trait_params_p(nth(1, m)))
                            else None
                        )
                        if al_truthy(xal_t15_str_p(nth(0, m)))
                        else None
                    )
                    if al_num_eq(xal_list_len(m), 5)
                    else None
                )
                if al_truthy(xal_xif_proper_list_p(m))
                else None
            )
            if pairp(m)
            else None
        )

# Validates the supertrait slot: `("<super>" idx ...)` entries indexing the trait's own parameters.
def xal_t15_supers_p(ss, n: int) -> bool:
    if (ss is None):
        return True
    elif (not pairp(ss)):
        return None
    else:
        e = head(ss)
        return (
            (
                (
                    (
                        (xal_t15_supers_p(tail(ss), n) if al_truthy(xal_t15_idxs_p(tail(e), n)) else None)
                        if pairp(tail(e))
                        else None
                    )
                    if al_truthy(xal_t15_str_p(head(e)))
                    else None
                )
                if al_truthy(xal_xif_proper_list_p(e))
                else None
            )
            if pairp(e)
            else None
        )

# Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
def xal_t15_assocs_p(as_) -> bool:
    if (as_ is None):
        return True
    elif (not pairp(as_)):
        return None
    else:
        a = head(as_)
        return (
            (
                (
                    (
                        (xal_t15_assocs_p(tail(as_)) if al_truthy(xal_t15_strs_p(nth(1, a))) else None)
                        if al_truthy(xal_t15_str_p(head(a)))
                        else None
                    )
                    if al_num_eq(xal_list_len(a), 2)
                    else None
                )
                if al_truthy(xal_xif_proper_list_p(a))
                else None
            )
            if pairp(a)
            else None
        )

# Validates a parsed `__xa_trait_meta2` record (mirrors `xa-trmp-valid-trait2-p` in the compiler; length 8 or 9).
def xal_t15_trait2_p(f) -> bool:
    n = xal_list_len(f)
    return (
        (
            (
                lambda eps:
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (xal_t15_strs_p(nth(7, f)) if al_truthy(xal_t15_assocs_p(nth(6, f))) else None)
                                                        if (not al_truthy(xal_t15_self_super_p(nth(5, f), nth(1, f))))
                                                        else None
                                                    )
                                                    if al_truthy(xal_t15_supers_p(nth(5, f), al_wrap((xal_list_len(nth(3, f)) + xal_list_len(eps)))))
                                                    else None
                                                )
                                                if al_truthy(xal_t15_methods_p(nth(4, f), eps))
                                                else None
                                            )
                                            if pairp(nth(4, f))
                                            else None
                                        )
                                        if al_truthy(xal_t15_distinct_p(nth(3, f), {}))
                                        else None
                                    )
                                    if al_truthy(xal_t15_strs_p(nth(3, f)))
                                    else None
                                )
                                if pairp(nth(3, f))
                                else None
                            )
                            if al_truthy(xal_t15_str_p(nth(2, f)))
                            else None
                        )
                        if al_truthy(xal_t15_name_p(nth(1, f)))
                        else None
                    )
            )((nth(1, nth(8, f)) if al_num_eq(n, 9) else None))
            if al_truthy((True if al_num_eq(n, 8) else xal_t18_trait_eff_p(nth(8, f))))
            else None
        )
        if (al_num_eq(n, 8) or al_num_eq(n, 9))
        else None
    )

# A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
def xal_t15_name_p(s) -> bool:
    return (
        (al_bool((not al_num_eq(al_at(s, 0), 32))) and al_bool((not al_num_eq(al_at(s, 0), 58))))
        if al_truthy(xal_t15_str_p(s))
        else None
    )

# Tests that no string of a list repeats (case-insensitively).
def xal_t15_distinct_p(xs, seen: XalStrset) -> bool:
    if (xs is None):
        return True
    elif (string_downcase(head(xs)) in seen):
        return None
    else:
        return xal_t15_distinct_p(tail(xs), map_put(seen, string_downcase(head(xs)), True))

# Tests whether a supertrait slot names the trait itself.
def xal_t15_self_super_p(sm, tlow: str) -> bool:
    if (sm is None):
        return None
    elif al_equal(string_downcase(head(head(sm))), string_downcase(tlow)):
        return True
    else:
        return xal_t15_self_super_p(tail(sm), tlow)

# Tests whether every declared impl variable occurs in the published patterns.
def xal_t15_ivars_used_p(ivs: XalStrlist, pats) -> bool:
    if (ivs is None):
        return True
    elif al_truthy(xal_t15_mentions_p([pats], head(ivs))):
        return xal_t15_ivars_used_p(tail(ivs), pats)
    else:
        return None

# Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of patterns.
def xal_t15_mentions_p(stk, nm: str) -> bool:
    if (stk is None):
        return None
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        if al_equal(string_downcase(str(head(stk))), nm):
            return True
        else:
            return xal_t15_mentions_p(tail(stk), nm)
    elif pairp(head(stk)):
        return xal_t15_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm)
    else:
        return xal_t15_mentions_p(tail(stk), nm)

# Lowercase variable names of a validated `(("<var>" "<trait>" ...) ...)` slot.
def xal_t15_ivar_names(es, acc: XalStrlist) -> XalStrlist:
    if (es is None):
        return reverse(acc)
    else:
        return xal_t15_ivar_names(tail(es), cons(string_downcase(head(head(es))), acc))

# Validates the variable slot: each entry a non-empty proper list of non-effect, non-keyword strings.
def xal_t15_ivars_p(es) -> bool:
    if (es is None):
        return True
    elif (not pairp(es)):
        return None
    elif (pairp(head(es)) and al_truthy(xal_t18_ivar_entry_p(head(es)))):
        return xal_t15_ivars_p(tail(es))
    else:
        return None

# Validates the patterns of an impl record: linear (each variable once), every variable declared, anchored (some
# concrete or constructor position whenever the impl declares variables).
def xal_t15_pats_p(ps, ivs: XalStrlist, seen: XalStrset, anchored) -> bool:
    if (ps is None):
        return (anchored if al_truthy(anchored) else al_bool((ivs is None)))
    elif (not pairp(ps)):
        return None
    elif al_truthy(xal_t15_str_p(head(ps))):
        return xal_t15_pats_p(tail(ps), ivs, seen, True)
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        v = string_downcase(str(head(ps)))
        return (
            (xal_t15_pats_p(tail(ps), ivs, map_put(seen, v, True), anchored) if (not (v in seen)) else None)
            if al_truthy(xal_t15_member_p(v, ivs))
            else None
        )
    elif (pairp(head(ps)) and
        al_truthy(xal_xif_proper_list_p(head(ps))) and
        symbolp(head(head(ps))) and
        pairp(tail(head(ps)))):
        r = xal_t15_ctor_vars(tail(head(ps)), ivs, seen)
        return (xal_t15_pats_p(tail(ps), ivs, tail(r), True) if (not (r is None)) else None)
    else:
        return None

# Adds the distinct declared variables of one constructor pattern to `seen`, or nil when one is not a fresh
# declared variable.
def xal_t15_ctor_vars(vs, ivs: XalStrlist, seen: XalStrset):
    if (vs is None):
        return cons(True, seen)
    elif (not (symbolp(head(vs)) and (not (head(vs) is None)))):
        return None
    else:
        v = string_downcase(str(head(vs)))
        if ((v in seen) or (not al_truthy(xal_t15_member_p(v, ivs)))):
            return None
        else:
            return xal_t15_ctor_vars(tail(vs), ivs, map_put(seen, v, True))

# Tests whether a string is in a list.
def xal_t15_member_p(s: str, xs: XalStrlist) -> bool:
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xal_t15_member_p(s, tail(xs))

# Validates the binding slot `(("<assoc>" <type>) ...)`.
def xal_t15_binds_p(bs) -> bool:
    if (bs is None):
        return True
    elif (not pairp(bs)):
        return None
    else:
        b = head(bs)
        return (
            (
                (
                    (
                        (xal_t15_binds_p(tail(bs)) if (not (nth(1, b) is None)) else None)
                        if al_truthy(xal_t15_str_p(head(b)))
                        else None
                    )
                    if al_num_eq(xal_list_len(b), 2)
                    else None
                )
                if al_truthy(xal_xif_proper_list_p(b))
                else None
            )
            if pairp(b)
            else None
        )

# Validates a parsed `__xa_impl_meta2` record (mirrors `xa-trmp-valid-impl2-p` in the compiler; length 6 or 7).
def xal_t15_impl2_p(f) -> bool:
    n = xal_list_len(f)
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda ivs:
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (True if al_num_eq(n, 6) else xal_t18_impl_eff_p(nth(6, f), ivs))
                                                            if al_truthy(xal_t15_binds_p(nth(5, f)))
                                                            else None
                                                        )
                                                        if al_truthy(xal_xif_proper_list_p(nth(5, f)))
                                                        else None
                                                    )
                                                    if al_truthy(xal_xif_impl_methods_p(nth(3, f)))
                                                    else None
                                                )
                                                if al_truthy(xal_xif_proper_list_p(nth(3, f)))
                                                else None
                                            )
                                            if al_truthy(xal_t15_ivars_used_p(ivs, nth(2, f)))
                                            else None
                                        )
                                        if al_truthy(xal_t15_pats_p(nth(2, f), ivs, {}, None))
                                        else None
                                    )
                            )(xal_t15_ivar_names(nth(4, f), None))
                            if al_truthy(xal_t15_ivars_p(nth(4, f)))
                            else None
                        )
                        if al_truthy(xal_xif_proper_list_p(nth(4, f)))
                        else None
                    )
                    if al_truthy(xal_xif_proper_list_p(nth(2, f)))
                    else None
                )
                if pairp(nth(2, f))
                else None
            )
            if al_truthy(xal_t15_name_p(nth(1, f)))
            else None
        )
        if (al_num_eq(n, 6) or al_num_eq(n, 7))
        else None
    )

# `xal-xif-valid-meta-p` arm for Wave-T15/T18/T21 heads: meta2 records, newtype metadata, and the feature marker.
def xal_xif_valid_meta2_p(h: str, m: str, f) -> bool:
    if al_equal(h, "__xa_trait_meta2"):
        return (xal_t15_trait2_p(f) if al_truthy(string_eq_at(m, 0, "(__xa_trait_meta2 ")) else None)
    elif al_equal(h, "__xa_impl_meta2"):
        return (xal_t15_impl2_p(f) if al_truthy(string_eq_at(m, 0, "(__xa_impl_meta2 ")) else None)
    elif al_equal(h, "__xa_newtype_meta"):
        return xal_t21a_meta_p(m, f)
    elif al_equal(h, "__xa_xif_feat"):
        return xal_t18_feat_marker_p(m)
    else:
        return None

# Member names (`(name . trait)`) one meta2 trait record declares: its methods and its associated types, which
# share one program-wide namespace, so a collision across units is caught like a method collision.
def xal_t15_trait2_members(f, acc: list[Any]) -> list[Any]:
    n = (xal_list_len(f) if pairp(f) else 0)
    if ((al_num_eq(n, 8) or al_num_eq(n, 9)) and stringp(nth(1, f))):
        return xal_t15_assoc_names(nth(6, f), nth(1, f), xal_t15_assoc_names(nth(4, f), nth(1, f), acc))
    else:
        return acc

# Pairs each associated type name of a record with its trait.
def xal_t15_assoc_names(as_, tname: str, acc: list[Any]) -> list[Any]:
    if (not pairp(as_)):
        return acc
    else:
        return xal_t15_assoc_names(tail(as_), tname, (
            cons(cons(head(head(as_)), tname), acc)
            if (pairp(head(as_)) and stringp(head(head(as_))))
            else acc
        ))

# One impl target of a unit: `(vec trait patterns display unit-index)`, or nil for a record that names none.
# A Wave-T11 record contributes its single type (concrete) or constructor (a constructor pattern).
def xal_t15_impl_target(m: str, idx: int):
    h = xal_t15_meta_head(m)
    r = (
        try_parse_lisp(m)
        if (al_equal(h, "__xa_impl_meta") or al_equal(h, "__xa_impl_meta2"))
        else None
    )
    f = (
        head(al_at(r, 1))
        if (al_truthy(r) and al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1)))
        else None
    )
    if (not (pairp(f) and (xal_list_len(f) >= 3) and stringp(nth(1, f)))):
        return None
    elif al_equal(h, "__xa_impl_meta2"):
        return [nth(1, f), nth(2, f), xal_t15_pats_show(nth(2, f), None), idx]
    elif (not stringp(nth(2, f))):
        return None
    elif al_num_eq(xal_list_len(f), 5):
        return [nth(1, f), [[string_to_symbol(nth(2, f)), sym("__xal_any")]], ("(" + nth(2, f) + " ...)"), idx]
    else:
        return [nth(1, f), [nth(2, f)], nth(2, f), idx]

# Display of a published pattern tuple in diagnostics, `(i64 str)` / `((pair a b) str)`.
def xal_t15_pats_show(ps, acc: XalStrlist) -> str:
    if (not pairp(ps)):
        return ("(" + string_join(reverse(acc), " ") + ")")
    else:
        return xal_t15_pats_show(tail(ps), cons((head(ps) if stringp(head(ps)) else format_sexp(head(ps))), acc))

# Tests whether two published patterns unify: a variable symbol with anything, two key strings iff equal, two
# constructor patterns iff their heads (and, when known, arities) agree; a key string never unifies with a
# constructor pattern (a concrete impl target is a named type).
def xal_t15_pat_unify_p(p, q) -> bool:
    if (symbolp(p) or symbolp(q)):
        return True
    elif (stringp(p) and stringp(q)):
        return al_equal(p, q)
    elif (pairp(p) and pairp(q)):
        return (
            al_equal(string_downcase(str(head(p))), string_downcase(str(head(q)))) and
            (
                al_eq(xal_t15_nth1(p), sym("__xal_any")) or
                (
                    al_eq(xal_t15_nth1(q), sym("__xal_any")) or
                    al_bool(al_num_eq(xal_list_len(p), xal_list_len(q)))
                )
            )
        )
    else:
        return None

# Second element of a list, or nil.
def xal_t15_nth1(x):
    if (pairp(x) and pairp(tail(x))):
        return head(tail(x))
    else:
        return None

# Tests whether two pattern tuples overlap position-wise.
def xal_t15_overlap_p(ps, qs) -> bool:
    if ((ps is None) and (qs is None)):
        return True
    elif ((not pairp(ps)) or (not pairp(qs))):
        return None
    elif al_truthy(xal_t15_pat_unify_p(head(ps), head(qs))):
        return xal_t15_overlap_p(tail(ps), tail(qs))
    else:
        return None

# Compares one target against every earlier target of the same trait from a different unit.
def xal_t15_overlap_one(tg, prev: list[Any], paths: XalStrlist):
    if (prev is None):
        return None
    elif (al_equal(al_at(tg, 0), al_at(head(prev), 0)) and
        (not al_num_eq(al_at(tg, 3), al_at(head(prev), 3))) and
        al_truthy(xal_t15_overlap_p(al_at(tg, 1), al_at(head(prev), 1)))):
        return ("Link error: overlapping impls of trait " + al_at(tg, 0) + ": " + al_at(head(prev), 2) + " in " + nth(al_at(head(prev), 3), paths) + " and " + al_at(tg, 2) + " in " + nth(al_at(tg, 3), paths))
    else:
        return xal_t15_overlap_one(tg, tail(prev), paths)

# Walks every impl record of one unit against the targets collected so far; returns `(error . targets)`.
def xal_t15_overlap_unit(ms: XalStrlist, idx: int, prev: list[Any], paths: XalStrlist):
    if (ms is None):
        return cons(None, prev)
    else:
        tg = xal_t15_impl_target(head(ms), idx)
        if (tg is None):
            return xal_t15_overlap_unit(tail(ms), idx, prev, paths)
        else:
            e = xal_t15_overlap_one(tg, prev, paths)
            if al_truthy(e):
                return cons(e, prev)
            else:
                return xal_t15_overlap_unit(tail(ms), idx, cons(tg, prev), paths)

# Manifest-wide coherence: applies the overlap test to every pair of impl records of one trait published by
# different units (concrete vs concrete, concrete vs pattern, pattern vs pattern). Returns an error string or nil.
def xal_t15_overlap_check(i: int, n: int, imap: XalIdxvecmap, paths: XalStrlist, prev: list[Any]):
    if (i >= n):
        return None
    else:
        r = xal_t15_overlap_unit(al_at(imap.get(i), 1), i, prev, paths)
        if al_truthy(head(r)):
            return head(r)
        else:
            return xal_t15_overlap_check(al_wrap((i + 1)), n, imap, paths, tail(r))

# Wave-T15 linker checks: well-formed meta2 records and the feature marker accepted, malformed ones (wrong slot
# counts, a non-linear or unanchored pattern, an out-of-range supertrait index, an undeclared variable, a bad
# binding, a capitalized head) rejected; exact head matching; associated types counted as trait members; and the
# manifest-wide overlap pass rejecting concrete vs pattern and pattern vs pattern overlaps across units only.
def xal_run_self_test_t15() -> str | None:
    tr2 = "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) () () ())"
    seq2 = "(__xa_trait_meta2 \"seq\" \"Seq\" (\"c\") ((\"seq-len\" ((\"xs\" c)) i64 nil nil)) () ((\"elem\" (\"show\"))) (\"seq-len\"))"
    im2 = "(__xa_impl_meta2 \"convert\" (\"i64\" \"str\") ((\"convert\" \"__xat_impl_convert_i64__str_convert\")) () ())"
    pm2 = "(__xa_impl_meta2 \"convert\" ((pair a b) \"str\") ((\"convert\" \"__xat_bimpl_convert_pair__str_convert\")) ((\"a\" \"show\") (\"b\")) ())"
    bl2 = "(__xa_impl_meta2 \"convert\" (a \"str\") () ((\"a\")) ())"
    sb2 = "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\" a)))"
    bad = [
        "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) ((\"s\" 2)) () ())",
        "(__xa_trait_meta2 \"convert\" \"Convert\" () ((\"convert\" ((\"x\" a)) b nil nil)) () () ())",
        "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\") ((\"convert\" ((\"x\" a)) b nil)) () () ())",
        "(__xa_impl_meta2 \"convert\" ((pair a a) \"str\") () ((\"a\")) ())",
        "(__xa_impl_meta2 \"convert\" (a b) () ((\"a\") (\"b\")) ())",
        "(__xa_impl_meta2 \"convert\" (z \"str\") () ((\"a\")) ())",
        "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\")))",
        "(__XA_IMPL_META2 \"convert\" (\"i64\" \"str\") () () ())",
        "(__xa_xif_feat \"t16\")"
    ]
    paths = ["a.xao", "b.xao", "c.xao"]
    imap = map_put(map_put(map_put({}, 0, [None, [tr2, pm2]]), 1, [None, [im2]]), 2, [None, [bl2]])
    if (not (al_truthy(xal_xif_valid_meta_p(tr2)) and
        al_truthy(xal_xif_valid_meta_p(seq2)) and
        al_truthy(xal_xif_valid_meta_p(im2)) and
        al_truthy(xal_xif_valid_meta_p(pm2)) and
        al_truthy(xal_xif_valid_meta_p(bl2)) and
        al_truthy(xal_xif_valid_meta_p(sb2)) and
        al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t15\")")))):
        return "Self-test failed: XIF1 rejected a well-formed Wave-T15 meta2 record or the feature marker"
    elif al_truthy(xal_st_any_valid_meta_p(bad)):
        return "Self-test failed: XIF1 accepted a malformed Wave-T15 meta2 record"
    elif (not (al_equal(xal_t15_meta_head(im2), "__xa_impl_meta2") and
        al_equal(xal_t15_meta_head("(__xa_impl_meta \"ord\" \"i64\" ())"), "__xa_impl_meta") and
        (xal_xif_meta_dup_key(im2) is None))):
        return "Self-test failed: Wave-T15 exact head matching"
    elif (not al_equal(xal_xif_trait_methods_of([seq2], None), [cons("elem", "seq"), cons("seq-len", "seq")])):
        return "Self-test failed: associated types are not counted as trait members"
    elif (not al_truthy(xal_st_has_p(
        xal_t15_overlap_check(0, 3, imap, paths, None),
        "overlapping impls of trait convert: (i64 str) in b.xao"
    ))):
        return "Self-test failed: a concrete impl overlapping a parameterized impl of another unit was accepted"
    elif (not al_truthy(xal_st_has_p(xal_t15_overlap_check(0, 3, map_put(imap, 1, [None, None]), paths, None), "in c.xao"))):
        return "Self-test failed: two parameterized impls overlapping across units were accepted"
    elif (not (xal_t15_overlap_check(0, 1, imap, paths, None) is None)):
        return "Self-test failed: impls of one unit were reported by the manifest-wide overlap pass"
    elif (not al_truthy(xal_t15_where_p([[sym("seq"), sym("c")], [sym("="), [sym("elem"), sym("c")], [sym("f64-vec"), 4]]]))):
        return "Self-test failed: XIF1 rejected a length-indexed vector type in a :where constraint"
    elif (al_truthy(xal_t15_where_p([[sym("="), [sym("elem"), sym("c")], [sym("f64-vec"), -1]]])) or
        al_truthy(xal_t15_where_p([[sym("="), [sym("elem"), sym("c")], [sym("f64-vec"), 1.5]]]))):
        return "Self-test failed: XIF1 accepted a negative or floating-point literal in a :where constraint"
    else:
        return None

# A `:where` constraint tail of a published template header (Wave-T15): at least one constraint, each a proper
# list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (mirrors `xa-trmp-tgx-where-p`).
def xal_t15_where_p(cs) -> bool:
    return (xal_t15_cons_p(cs) if pairp(cs) else None)

# Each constraint of a `:where` tail.
def xal_t15_cons_p(cs) -> bool:
    if (cs is None):
        return True
    elif (pairp(cs) and
        pairp(head(cs)) and
        al_truthy(xal_xif_proper_list_p(head(cs))) and
        symbolp(head(head(cs))) and
        (not (head(head(cs)) is None)) and
        pairp(tail(head(cs))) and
        al_truthy(xal_t15_tyx_p([tail(head(cs))]))):
        return xal_t15_cons_p(tail(cs))
    else:
        return None

# Explicit-stack test that a list of type expressions holds only symbols, non-negative integers and proper lists
# (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
def xal_t15_tyx_p(stk) -> bool:
    if (stk is None):
        return True
    elif (head(stk) is None):
        return xal_t15_tyx_p(tail(stk))
    elif symbolp(head(stk)):
        return xal_t15_tyx_p(tail(stk))
    elif (numberp(head(stk)) and (not f64p(head(stk))) and (head(stk) >= 0)):
        return xal_t15_tyx_p(tail(stk))
    elif (pairp(head(stk)) and al_truthy(xal_xif_proper_list_p(head(stk)))):
        return xal_t15_tyx_p(xal_t15_app(head(stk), tail(stk)))
    else:
        return None

# `xs` followed by `ys`.
def xal_t15_app(xs, ys):
    if (xs is None):
        return ys
    else:
        return xal_t15_app_rev(reverse(xs), ys)

# Prepends the reversed list `rx` onto `ys`.
def xal_t15_app_rev(rx, ys):
    if (rx is None):
        return ys
    else:
        return xal_t15_app_rev(tail(rx), cons(head(rx), ys))

