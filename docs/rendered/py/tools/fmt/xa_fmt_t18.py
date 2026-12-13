# [Alien pure view (python) | 36 fns, 0 structs | 4 effectful]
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

# True when CST node `nd` is a `(record ...)` pattern list.
def xaf_t18_rec_pat_p(nd) -> bool:
    return (
        al_eq(al_at(nd, 0), sym("list")) and
        (pairp(al_at(nd, 1)) and al_equal(xaf_sym_low(xaf_item_node(head(al_at(nd, 1)))), "record"))
    )

# True when CST node `nd` is a `(: ...)` type pattern list.
def xaf_t18_ty_pat_p(nd) -> bool:
    return (
        al_eq(al_at(nd, 0), sym("list")) and
        (pairp(al_at(nd, 1)) and al_equal(xaf_sym_low(xaf_item_node(head(al_at(nd, 1)))), ":"))
    )

# True when CST node `nd` is the keyword symbol `:opt`.
# local
def xaf_t18_opt_kw_p(nd) -> bool:
    return al_equal(xaf_sym_low(nd), ":opt")

# Lowercase variable name bound by a record pun key `:host` -> `"host"`, or nil for `:_`/`:t`/`:nil`.
def xaf_t18_pun_low(nd):
    k = xaf_sym_low(nd)
    if (not al_truthy(xaf_t15_kw_sym_p(k))):
        return None
    else:
        b = al_sub(k, 1, al_len(k))
        if (al_equal(b, "_") or al_equal(b, "t") or al_equal(b, "nil")):
            return None
        else:
            return b

# True when `s` is a valid non-nil, non-t, non-keyword binder name.
# local
def xaf_t18_valid_binder_p(s) -> bool:
    return (
        stringp(s) and
        (
            al_bool((al_len(s) > 0)) and
            (
                al_bool((not al_equal(s, "_"))) and
                (
                    al_bool((not al_equal(s, "nil"))) and
                    (al_bool((not al_equal(s, "t"))) and al_bool((not al_truthy(xaf_t15_kw_sym_p(s)))))
                )
            )
        )
    )

# Adds all variables bound by a `(record ...)` pattern's field items into `bound` (puns, subpats, default binders).
def xaf_t18_bind_rec_pat_vars(args, bound):
    if (args is None):
        return bound
    else:
        nd = xaf_item_node(head(args))
        return xaf_t18_bind_rec_pat_vars(tail(args), (
            bound
            if (not al_eq(al_at(nd, 0), sym("list")))
            else (
                lambda xs:
                    (
                        lambda n:
                            ((
                                lambda p:
                                    (bound if (p is None) else map_put(bound, p, True))
                            )(xaf_t18_pun_low(xaf_item_node(head(xs)))) if al_num_eq(n, 1) else (xaf_bind_pat_vars(xaf_item_node(head(tail(xs))), bound) if (al_num_eq(n, 2) and (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) else (xaf_bind_pat_vars(xaf_item_node(nth(2, xs)), bound) if (al_num_eq(n, 3) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))) else ((
                                lambda b:
                                    (map_put(bound, b, True) if al_truthy(xaf_t18_valid_binder_p(b)) else bound)
                            )(xaf_sym_low(xaf_item_node(nth(2, xs)))) if (al_num_eq(n, 4) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))) else bound))))
                    )(xaf_list_len(xs))
            )(al_at(nd, 1))
        ))

# Removes all variables bound by a `(record ...)` pattern's field items from alpha-renaming map `rmap`.
def xaf_t18_del_rec_pat_vars(args, rmap):
    if (args is None):
        return rmap
    else:
        nd = xaf_item_node(head(args))
        return xaf_t18_del_rec_pat_vars(tail(args), (
            rmap
            if (not al_eq(al_at(nd, 0), sym("list")))
            else (
                lambda xs:
                    (
                        lambda n:
                            ((
                                lambda p:
                                    (rmap if (p is None) else xaf_disc_del_if_has(rmap, p))
                            )(xaf_t18_pun_low(xaf_item_node(head(xs)))) if al_num_eq(n, 1) else (xaf_disc_del_pat_vars(xaf_item_node(head(tail(xs))), rmap) if (al_num_eq(n, 2) and (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) else (xaf_disc_del_pat_vars(xaf_item_node(nth(2, xs)), rmap) if (al_num_eq(n, 3) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))) else ((
                                lambda b:
                                    (xaf_disc_del_if_has(rmap, b) if al_truthy(xaf_t18_valid_binder_p(b)) else rmap)
                            )(xaf_sym_low(xaf_item_node(nth(2, xs)))) if (al_num_eq(n, 4) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))) else rmap))))
                    )(xaf_list_len(xs))
            )(al_at(nd, 1))
        ))

# Marks rewrite targets (`t`, `cond`, `and`, `or`, `->>`, `let*`) shadowed by record puns inside `pat-nd`.
def xaf_t18_bind_pat_pun_specials(pat_nd, bound):
    pv = xaf_bind_pat_vars(pat_nd, {})
    return xaf_t18_copy_specials(["t", "cond", "and", "or", "->>", "let*"], pv, bound)

# Helper copying shadowed rewrite-target names from `pv` into `bound`.
# local
def xaf_t18_copy_specials(names: XafStrlist, pv, bound):
    if (names is None):
        return bound
    else:
        return xaf_t18_copy_specials(tail(names), pv, (map_put(bound, head(names), True) if (head(names) in pv) else bound))

# Construct a rebuilt record pattern CST node tagged `'type-rec` (reuses the 88-col inline/per-field emitter).
# local
def xaf_t18_mk_rec_pat_node(items, trail):
    return [sym("list"), items, trail, -1, -1, -1, sym("type-rec")]

# Construct a rebuilt type pattern CST node tagged `'t18-ty-pat` so the emitter keeps `(: p T)` on one line.
# local
def xaf_t18_mk_ty_pat_node(items, trail):
    return [sym("list"), items, trail, -1, -1, -1, sym("t18-ty-pat")]

# Construct a rebuilt binding-form CST node tagged `'t18-bind-form`.
# local
def xaf_t18_mk_bind_form_node(items, trail):
    return [sym("list"), items, trail, -1, -1, -1, sym("t18-bind-form")]

# True when untouched CST list `nd` spans multiple lines and carries no comments or trailing trivia.
# local
def xaf_t18_multiline_no_cmt_p(nd, src) -> bool:
    st = xaf_node_start(nd)
    return (
        (
            (
                lambda nl:
                    (
                        al_bool((nl >= 0)) and
                        (
                            al_bool((nl < xaf_node_end(nd))) and
                            (
                                al_bool((al_at(nd, 2) is None)) and
                                al_bool((not al_truthy(xaf_any_p(al_at(nd, 1), (lambda it: xaf_item_has_cmts_p(it))))))
                            )
                        )
                    )
            )(bytes_find_byte(src, st, 10))
            if (not (src is None))
            else None
        )
        if (st >= 0)
        else None
    )

# Transform one field pattern item inside `(record ...)`: recurse into `(:k p)`/`(:k :opt p)` sub-patterns
# and transform `(:k :opt x dflt)` defaults as expressions in enclosing `bound`.
# local
def xaf_t18_xform_rec_fpat(it, bound, flags):
    nd = xaf_item_node(it)
    if (not al_eq(al_at(nd, 0), sym("list"))):
        return (None, it)
    else:
        xs = al_at(nd, 1)
        n = xaf_list_len(xs)
        if (al_num_eq(n, 2) and (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))):
            chg, p2 = xaf_t18_xform_pat(xaf_item_node(head(tail(xs))), bound, flags)
            if al_truthy(chg):
                return (True, xaf_item_with_node(
                    it,
                    xaf_mk_list_node([head(xs), xaf_item_with_node(head(tail(xs)), p2)], al_at(nd, 2))
                ))
            else:
                return (None, it)
        elif (al_num_eq(n, 3) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))):
            chg, p2 = xaf_t18_xform_pat(xaf_item_node(nth(2, xs)), bound, flags)
            if al_truthy(chg):
                return (True, xaf_item_with_node(
                    it,
                    xaf_mk_list_node([head(xs), head(tail(xs)), xaf_item_with_node(nth(2, xs), p2)], al_at(nd, 2))
                ))
            else:
                return (None, it)
        elif (al_num_eq(n, 4) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))):
            chg, d2 = xaf_xform_node(xaf_item_node(nth(3, xs)), bound, flags)
            if al_truthy(chg):
                return (True, xaf_item_with_node(
                    it,
                    xaf_mk_list_node(
                        [head(xs), head(tail(xs)), nth(2, xs), xaf_item_with_node(nth(3, xs), d2)],
                        al_at(nd, 2)
                    )
                ))
            else:
                return (None, it)
        else:
            return (None, it)

# Transform every field pattern of a `(record ...)` pattern argument list.
# local
def xaf_t18_xform_rec_fpats(args, bound, flags, acc, any_chg):
    if (args is None):
        return (any_chg, reverse(acc))
    else:
        chg, it2 = xaf_t18_xform_rec_fpat(head(args), bound, flags)
        return xaf_t18_xform_rec_fpats(tail(args), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))

# Transform a sub-pattern list (for `cons`, `list`, `vec`, `or`, struct, and variant patterns).
# local
def xaf_t18_xform_pat_items(xs, bound, flags, acc, any_chg):
    if (xs is None):
        return (any_chg, reverse(acc))
    else:
        it = head(xs)
        chg, nd2 = xaf_t18_xform_pat(xaf_item_node(it), bound, flags)
        return xaf_t18_xform_pat_items(tail(xs), bound, flags, cons((xaf_item_with_node(it, nd2) if al_truthy(chg) else it), acc), (any_chg if al_truthy(any_chg) else chg))

# Transform a match pattern CST node: wrap long `(record ...)` patterns, keep `(: p T)` on one line,
# format types inside `(: p T)` via `xaf-xform-type-node`, and format defaults as expressions in enclosing `bound`.
def xaf_t18_xform_pat(pat_nd, bound, flags):
    if (not al_eq(al_at(pat_nd, 0), sym("list"))):
        return (None, pat_nd)
    else:
        items = al_at(pat_nd, 1)
        if (items is None):
            return (None, pat_nd)
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            src = bound.get("__xaf_src__")
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return (None, pat_nd)
            elif al_equal(hn, "record"):
                args = tail(items)
                chg, args2 = xaf_t18_xform_rec_fpats(args, bound, flags, None, None)
                wrap_p = (
                    ((xaf_node_over_col_p(pat_nd, src, 88) if pairp(tail(args)) else None) if pairp(args) else None)
                    if (not al_truthy(chg))
                    else None
                )
                if (al_truthy(chg) or al_truthy(wrap_p)):
                    return (True, xaf_t18_mk_rec_pat_node(cons(head(items), (args2 if al_truthy(chg) else args)), al_at(pat_nd, 2)))
                else:
                    return (None, pat_nd)
            elif (al_equal(hn, ":") and al_num_eq(xaf_list_len(items), 3)):
                chg1, p2 = xaf_t18_xform_pat(xaf_item_node(head(tail(items))), bound, flags)
                chg2, t2 = xaf_xform_type_node(xaf_item_node(nth(2, items)), bound, flags)
                join_p = xaf_t18_multiline_no_cmt_p(pat_nd, src)
                if (al_truthy(chg1) or al_truthy(chg2) or al_truthy(join_p)):
                    return (True, xaf_t18_mk_ty_pat_node([
                        head(items),
                        (xaf_item_with_node(head(tail(items)), p2) if al_truthy(chg1) else head(tail(items))),
                        (xaf_item_with_node(nth(2, items), t2) if al_truthy(chg2) else nth(2, items))
                    ], al_at(pat_nd, 2)))
                else:
                    return (None, pat_nd)
            else:
                chg, subs2 = xaf_t18_xform_pat_items(tail(items), bound, flags, None, None)
                if al_truthy(chg):
                    return (True, xaf_mk_list_node(cons(head(items), subs2), al_at(pat_nd, 2)))
                else:
                    return (None, pat_nd)

# Transform `if-some`/`when-some` bindings sequentially, returning `(values chg new-bnds-nd final-bound)`.
# local
def xaf_t18_xform_some_bnds(bnds_nd, bound, flags):
    if (not (al_eq(al_at(bnds_nd, 0), sym("list")) and pairp(al_at(bnds_nd, 1)))):
        return (None, bnds_nd, bound)
    else:
        xs = al_at(bnds_nd, 1)
        first_nd = xaf_item_node(head(xs))
        if al_truthy(xaf_is_sym_node(first_nd)):
            if al_num_eq(xaf_list_len(xs), 2):
                chg, e2 = xaf_xform_node(xaf_item_node(head(tail(xs))), bound, flags)
                b2 = map_put(bound, al_at(first_nd, 2), True)
                if al_truthy(chg):
                    return (True, xaf_mk_list_node([head(xs), xaf_item_with_node(head(tail(xs)), e2)], al_at(bnds_nd, 2)), b2)
                else:
                    return (None, bnds_nd, b2)
            else:
                return (None, bnds_nd, bound)
        else:
            chg, xs2, b2 = xaf_t18_xform_some_bnds_loop(xs, bound, flags, None, None)
            if al_truthy(chg):
                return (True, xaf_mk_list_node(xs2, al_at(bnds_nd, 2)), b2)
            else:
                return (None, bnds_nd, b2)

# Helper transforming multi-binding `((x e) ((y T) e2) ...)` sequentially.
# local
def xaf_t18_xform_some_bnds_loop(xs, bound, flags, acc, any_chg):
    if (xs is None):
        return (any_chg, reverse(acc), bound)
    else:
        bi = head(xs)
        bnd = xaf_item_node(bi)
        if (al_eq(al_at(bnd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd, 1)), 2)):
            lhs_it = head(al_at(bnd, 1))
            rhs_it = head(tail(al_at(bnd, 1)))
            lhs_nd = xaf_item_node(lhs_it)
            vname = (al_at(lhs_nd, 2) if al_truthy(xaf_is_sym_node(lhs_nd)) else (xaf_sym_low(xaf_item_node(head(al_at(lhs_nd, 1)))) if (al_eq(al_at(lhs_nd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(lhs_nd, 1)), 2)) else None))
            tchg, lhs2 = (
    (
        lambda tc, ty2:
            (
                (True, xaf_mk_list_node(
                    [head(al_at(lhs_nd, 1)), xaf_item_with_node(head(tail(al_at(lhs_nd, 1))), ty2)],
                    al_at(lhs_nd, 2)
                ))
                if al_truthy(tc)
                else (None, lhs_nd)
            )
    )(*(xaf_xform_type_node(xaf_item_node(head(tail(al_at(lhs_nd, 1)))), bound, flags)))
    if (al_eq(al_at(lhs_nd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(lhs_nd, 1)), 2))
    else (None, lhs_nd)
)
            echg, rhs2 = xaf_xform_node(xaf_item_node(rhs_it), bound, flags)
            chg = (tchg if al_truthy(tchg) else echg)
            bi2 = (
                xaf_item_with_node(
                    bi,
                    xaf_mk_list_node(
                        [
                            (xaf_item_with_node(lhs_it, lhs2) if al_truthy(tchg) else lhs_it),
                            (xaf_item_with_node(rhs_it, rhs2) if al_truthy(echg) else rhs_it)
                        ],
                        al_at(bnd, 2)
                    )
                )
                if al_truthy(chg)
                else bi
            )
            b2 = (map_put(bound, vname, True) if al_truthy(xaf_t18_valid_binder_p(vname)) else bound)
            return xaf_t18_xform_some_bnds_loop(tail(xs), b2, flags, cons(bi2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xaf_t18_xform_some_bnds_loop(tail(xs), bound, flags, cons(bi, acc), any_chg)

# Transform `if-some`, `when-some`, `if-match`, or `when-match` with exact binder scoping.
def xaf_t18_xform_form(nd, hn: str, items, bound, flags):
    n = xaf_list_len(items)
    src = bound.get("__xaf_src__")
    if ((al_equal(hn, "if-some") or al_equal(hn, "when-some")) and (n >= 3)):
        is_if = al_equal(hn, "if-some")
        chg1, bnds2, b2 = xaf_t18_xform_some_bnds(xaf_item_node(head(tail(items))), bound, flags)
        if (al_truthy(is_if) and al_num_eq(n, 4)):
            chg2, t2 = xaf_xform_node(xaf_item_node(nth(2, items)), b2, flags)
            chg3, e2 = xaf_xform_node(xaf_item_node(nth(3, items)), bound, flags)
            any = (
                chg1
                if al_truthy(chg1)
                else (chg2 if al_truthy(chg2) else (chg3 if al_truthy(chg3) else xaf_node_over_col_p(nd, src, 80)))
            )
            if al_truthy(any):
                return (True, xaf_t18_mk_bind_form_node([
                    head(items),
                    (xaf_item_with_node(head(tail(items)), bnds2) if al_truthy(chg1) else head(tail(items))),
                    (xaf_item_with_node(nth(2, items), t2) if al_truthy(chg2) else nth(2, items)),
                    (xaf_item_with_node(nth(3, items), e2) if al_truthy(chg3) else nth(3, items))
                ], al_at(nd, 2)))
            else:
                return (None, nd)
        else:
            chg2, bd2 = xaf_xform_items(tail(tail(items)), b2, flags)
            any = (chg1 if al_truthy(chg1) else (chg2 if al_truthy(chg2) else xaf_node_over_col_p(nd, src, 80)))
            if al_truthy(any):
                return (True, xaf_t18_mk_bind_form_node(cons(
                    head(items),
                    cons((xaf_item_with_node(head(tail(items)), bnds2) if al_truthy(chg1) else head(tail(items))), bd2)
                ), al_at(nd, 2)))
            else:
                return (None, nd)
    elif ((al_equal(hn, "if-match") or al_equal(hn, "when-match")) and (n >= 4)):
        is_if = al_equal(hn, "if-match")
        pat_it = head(tail(items))
        pat_nd = xaf_item_node(pat_it)
        b1 = xaf_bind_pat_specials(pat_nd, bound)
        b2 = xaf_bind_pat_vars(pat_nd, b1)
        chg1, p2 = xaf_t18_xform_pat(pat_nd, bound, flags)
        chg2, e2 = xaf_xform_node(xaf_item_node(nth(2, items)), bound, flags)
        if (al_truthy(is_if) and al_num_eq(n, 5)):
            chg3, t2 = xaf_xform_node(xaf_item_node(nth(3, items)), b2, flags)
            chg4, el2 = xaf_xform_node(xaf_item_node(nth(4, items)), bound, flags)
            any = (
                chg1
                if al_truthy(chg1)
                else (
                    chg2
                    if al_truthy(chg2)
                    else (chg3 if al_truthy(chg3) else (chg4 if al_truthy(chg4) else xaf_node_over_col_p(nd, src, 80)))
                )
            )
            if al_truthy(any):
                return (True, xaf_t18_mk_bind_form_node([
                    head(items),
                    (xaf_item_with_node(pat_it, p2) if al_truthy(chg1) else pat_it),
                    (xaf_item_with_node(nth(2, items), e2) if al_truthy(chg2) else nth(2, items)),
                    (xaf_item_with_node(nth(3, items), t2) if al_truthy(chg3) else nth(3, items)),
                    (xaf_item_with_node(nth(4, items), el2) if al_truthy(chg4) else nth(4, items))
                ], al_at(nd, 2)))
            else:
                return (None, nd)
        else:
            chg3, bd2 = xaf_xform_items(tail(tail(tail(items))), b2, flags)
            any = (
                chg1
                if al_truthy(chg1)
                else (chg2 if al_truthy(chg2) else (chg3 if al_truthy(chg3) else xaf_node_over_col_p(nd, src, 80)))
            )
            if al_truthy(any):
                return (True, xaf_t18_mk_bind_form_node(cons(
                    head(items),
                    cons(
                        (xaf_item_with_node(pat_it, p2) if al_truthy(chg1) else pat_it),
                        cons((xaf_item_with_node(nth(2, items), e2) if al_truthy(chg2) else nth(2, items)), bd2)
                    )
                ), al_at(nd, 2)))
            else:
                return (None, nd)
    else:
        return xaf_xform_call_default(nd, items, bound, flags)

# Pretty-print a `(: p T)` type pattern on one line whenever comments permit.
def xaf_t18_emit_ty_pat(src, nd, hd_s, args, trail, col):
    inl = (
        xaf_try_emit_inline_args(src, args, (col + 1 + al_len(hd_s)), -1, None)
        if ((trail is None) and (not al_truthy(xaf_has_nl(hd_s))))
        else None
    )
    if (not (inl is None)):
        return ("(" + hd_s + inl + ")")
    else:
        return xaf_emit_list_default(src, nd, hd_s, args, trail, col)

# Pretty-print `if-some`/`when-some`/`if-match`/`when-match`: inline if <= 80 cols, else header + indented body.
def xaf_t18_emit_bind_form(src, nd, hd_s, hn: str, args, trail, col):
    inl = (
        xaf_try_emit_inline_args(src, args, (col + 1 + al_len(hd_s)), 79, None)
        if ((trail is None) and (not al_truthy(xaf_has_nl(hd_s))))
        else None
    )
    if ((not (inl is None)) and ((col + 2 + al_len(hd_s) + al_len(inl)) <= 80)):
        return ("(" + hd_s + inl + ")")
    elif (al_equal(hn, "if-some") or al_equal(hn, "when-some")):
        a0_it = head(args)
        a0_s = (
            xaf_try_emit_item_single(src, a0_it, (col + 2 + al_len(hd_s)), 75, True)
            if (xaf_item_triv(a0_it) is None)
            else None
        )
        if ((not (a0_s is None)) and ((col + 3 + al_len(hd_s) + al_len(a0_s)) <= 76)):
            rest_s = xaf_emit_lines_loop(src, tail(args), al_wrap((col + 2)), None)
            return xaf_emit_close(("(" + hd_s + " " + a0_s + "\n" + rest_s), trail, al_wrap((col + 2)))
        else:
            return xaf_emit_close(
                ("(" + hd_s + "\n" + xaf_emit_lines_loop(src, args, al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
    else:
        p_it = head(args)
        e_it = head(tail(args))
        p_col = (col + 2 + al_len(hd_s))
        p_s = (
            xaf_try_emit_item_single(src, p_it, p_col, 80, True)
            if (xaf_item_triv(p_it) is None)
            else None
        )
        e_col = (0 if (p_s is None) else (col + 3 + al_len(hd_s) + al_len(p_s)))
        e_s = (
            xaf_try_emit_item_single(src, e_it, e_col, 80, True)
            if ((not (p_s is None)) and
                (xaf_item_triv(e_it) is None) and
                al_num_eq(al_len(xaf_item_eol(p_it)), 0) and
                (not al_truthy(xaf_has_trailing_line_cmt(p_s))))
            else None
        )
        if ((not (e_s is None)) and (al_wrap((e_col + al_len(e_s))) <= 80)):
            rest_s = xaf_emit_lines_loop(src, tail(tail(args)), al_wrap((col + 2)), None)
            return xaf_emit_close(("(" + hd_s + " " + p_s + " " + e_s + "\n" + rest_s), trail, al_wrap((col + 2)))
        elif ((not (p_s is None)) and ((col + 3 + al_len(hd_s) + al_len(p_s)) <= 76)):
            return xaf_emit_close(
                ("(" + hd_s + " " + p_s + "\n" + xaf_emit_lines_loop(src, tail(args), al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        else:
            return xaf_emit_close(
                ("(" + hd_s + "\n" + xaf_emit_lines_loop(src, args, al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )

# Alpha-normalizes record default expressions inside `pat` under enclosing `rmap`, stripping non-default spans.
def xaf_t18_disc_alpha_pat(pat, rmap, used_orig, gcnt):
    if (not al_eq(al_at(pat, 0), sym("list"))):
        return (xaf_disc_strip_spans(pat), used_orig, gcnt)
    else:
        items = al_at(pat, 1)
        if (items is None):
            return (xaf_disc_strip_spans(pat), used_orig, gcnt)
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return (xaf_disc_strip_spans(pat), used_orig, gcnt)
            elif (al_equal(hn, ":") and al_num_eq(xaf_list_len(items), 3)):
                p2, u1, g1 = xaf_t18_disc_alpha_pat(xaf_item_node(head(tail(items))), rmap, used_orig, gcnt)
                return (xaf_mk_list_node(
                    [
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        xaf_mk_item(None, p2, ""),
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(nth(2, items))), "")
                    ],
                    None
                ), u1, g1)
            elif al_equal(hn, "record"):
                fs2, u1, g1 = xaf_t18_disc_alpha_rec_fpats(tail(items), rmap, used_orig, gcnt, None)
                return (xaf_mk_list_node(
                    cons(xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""), fs2),
                    None
                ), u1, g1)
            else:
                ss2, u1, g1 = xaf_t18_disc_alpha_pat_list(tail(items), rmap, used_orig, gcnt, None)
                return (xaf_mk_list_node(
                    cons(xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""), ss2),
                    None
                ), u1, g1)

# Helper alpha-normalizing `(record ...)` field sub-patterns and default expressions.
# local
def xaf_t18_disc_alpha_rec_fpats(args, rmap, used_orig, gcnt, acc):
    if (args is None):
        return (reverse(acc), used_orig, gcnt)
    else:
        nd = xaf_item_node(head(args))
        if (not al_eq(al_at(nd, 0), sym("list"))):
            return xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, used_orig, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(nd), ""), acc))
        else:
            xs = al_at(nd, 1)
            n = xaf_list_len(xs)
            if (al_num_eq(n, 2) and (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))):
                p2, u1, g1 = xaf_t18_disc_alpha_pat(xaf_item_node(head(tail(xs))), rmap, used_orig, gcnt)
                return xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, u1, g1, cons(
                    xaf_mk_item(
                        None,
                        xaf_mk_list_node(
                            [xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(xs))), ""), xaf_mk_item(None, p2, "")],
                            None
                        ),
                        ""
                    ),
                    acc
                ))
            elif (al_num_eq(n, 3) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))):
                p2, u1, g1 = xaf_t18_disc_alpha_pat(xaf_item_node(nth(2, xs)), rmap, used_orig, gcnt)
                return xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, u1, g1, cons(
                    xaf_mk_item(
                        None,
                        xaf_mk_list_node(
                            [
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(xs))), ""),
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(tail(xs)))), ""),
                                xaf_mk_item(None, p2, "")
                            ],
                            None
                        ),
                        ""
                    ),
                    acc
                ))
            elif (al_num_eq(n, 4) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))):
                d2, u1, g1 = xaf_disc_alpha_node(xaf_item_node(nth(3, xs)), rmap, used_orig, gcnt)
                return xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, u1, g1, cons(
                    xaf_mk_item(
                        None,
                        xaf_mk_list_node(
                            [
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(xs))), ""),
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(tail(xs)))), ""),
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(nth(2, xs))), ""),
                                xaf_mk_item(None, d2, "")
                            ],
                            None
                        ),
                        ""
                    ),
                    acc
                ))
            else:
                return xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, used_orig, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(nd), ""), acc))

# Helper mapping `xaf-t18-disc-alpha-pat` over a sub-pattern item list.
# local
def xaf_t18_disc_alpha_pat_list(xs, rmap, used_orig, gcnt, acc):
    if (xs is None):
        return (reverse(acc), used_orig, gcnt)
    else:
        p2, u1, g1 = xaf_t18_disc_alpha_pat(xaf_item_node(head(xs)), rmap, used_orig, gcnt)
        return xaf_t18_disc_alpha_pat_list(tail(xs), rmap, u1, g1, cons(xaf_mk_item(None, p2, ""), acc))

# Collects default-expression CST items inside `pat-nd` for discovery DFS pushing under enclosing `bound`.
def xaf_t18_pat_dflt_items(pat_nd, acc):
    if (not al_eq(al_at(pat_nd, 0), sym("list"))):
        return acc
    else:
        items = al_at(pat_nd, 1)
        if (items is None):
            return acc
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return acc
            elif (al_equal(hn, ":") and al_num_eq(xaf_list_len(items), 3)):
                return xaf_t18_pat_dflt_items(xaf_item_node(head(tail(items))), acc)
            elif al_equal(hn, "record"):
                return xaf_t18_rec_dflt_items(tail(items), acc)
            else:
                return xaf_t18_pat_list_dflt_items(tail(items), acc)

# Helper collecting default-expression items from `(record ...)` fields.
# local
def xaf_t18_rec_dflt_items(args, acc):
    if (args is None):
        return acc
    else:
        nd = xaf_item_node(head(args))
        return xaf_t18_rec_dflt_items(tail(args), (
            acc
            if (not al_eq(al_at(nd, 0), sym("list")))
            else (
                lambda xs:
                    (
                        lambda n:
                            (xaf_t18_pat_dflt_items(xaf_item_node(head(tail(xs))), acc) if (al_num_eq(n, 2) and (not al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) else (xaf_t18_pat_dflt_items(xaf_item_node(nth(2, xs)), acc) if (al_num_eq(n, 3) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))) else (cons(nth(3, xs), acc) if (al_num_eq(n, 4) and al_truthy(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))) else acc)))
                    )(xaf_list_len(xs))
            )(al_at(nd, 1))
        ))

# Helper collecting default-expression items across sub-patterns.
# local
def xaf_t18_pat_list_dflt_items(xs, acc):
    if (xs is None):
        return acc
    else:
        return xaf_t18_pat_list_dflt_items(tail(xs), xaf_t18_pat_dflt_items(xaf_item_node(head(xs)), acc))

# Extracts template holes from record default expressions inside `tpat`/`npat` under enclosing `cur-b`.
def xaf_t18_disc_extract_pat(tpat, npat, gs_map, cur_b, hmap):
    tds = reverse(xaf_t18_pat_dflt_items(tpat, None))
    nds = reverse(xaf_t18_pat_dflt_items(npat, None))
    if (not al_num_eq(xaf_list_len(tds), xaf_list_len(nds))):
        return (None, None)
    else:
        return xaf_disc_extract_items(tds, nds, gs_map, cur_b, hmap)

# Alpha-normalizes `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-alpha-node`.
def xaf_t18_disc_alpha_form(hn: str, items, rmap, used_orig, gcnt):
    n = xaf_list_len(items)
    hd_it = xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), "")
    if ((al_equal(hn, "if-some") or al_equal(hn, "when-some")) and
        (n >= 3) and
        al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
        is_if = al_equal(hn, "if-some")
        bxs = al_at(xaf_item_node(head(tail(items))), 1)
        is_single = (
            (
                al_bool(al_num_eq(xaf_list_len(bxs), 2))
                if al_truthy(xaf_is_sym_node(xaf_item_node(head(bxs))))
                else None
            )
            if pairp(bxs)
            else None
        )
        norm_bxs = ([head(tail(items))] if al_truthy(is_single) else bxs)
        b2, r2, u1, g1 = xaf_disc_alpha_let_bnds(norm_bxs, rmap, rmap, used_orig, gcnt, True, None)
        b_item = (head(b2) if al_truthy(is_single) else xaf_mk_item(None, xaf_mk_list_node(b2, None), ""))
        if (al_truthy(is_if) and al_num_eq(n, 4)):
            t2, u2, g2 = xaf_disc_alpha_node(xaf_item_node(nth(2, items)), r2, u1, g1)
            e2, u3, g3 = xaf_disc_alpha_node(xaf_item_node(nth(3, items)), rmap, u2, g2)
            return (xaf_mk_list_node([hd_it, b_item, xaf_mk_item(None, t2, ""), xaf_mk_item(None, e2, "")], None), u3, g3)
        else:
            bd2, u2, g2 = xaf_disc_alpha_items(tail(tail(items)), r2, u1, g1, None)
            return (xaf_mk_list_node(cons(hd_it, cons(b_item, bd2)), None), u2, g2)
    elif ((al_equal(hn, "if-match") or al_equal(hn, "when-match")) and (n >= 4)):
        is_if = al_equal(hn, "if-match")
        pat = xaf_item_node(head(tail(items)))
        rmap2 = xaf_disc_del_pat_vars(pat, rmap)
        p2, u0, g0 = xaf_t18_disc_alpha_pat(pat, rmap, used_orig, gcnt)
        s2, u1, g1 = xaf_disc_alpha_node(xaf_item_node(nth(2, items)), rmap, u0, g0)
        if (al_truthy(is_if) and al_num_eq(n, 5)):
            t2, u2, g2 = xaf_disc_alpha_node(xaf_item_node(nth(3, items)), rmap2, u1, g1)
            el2, u3, g3 = xaf_disc_alpha_node(xaf_item_node(nth(4, items)), rmap, u2, g2)
            return (xaf_mk_list_node(
                [
                    hd_it,
                    xaf_mk_item(None, p2, ""),
                    xaf_mk_item(None, s2, ""),
                    xaf_mk_item(None, t2, ""),
                    xaf_mk_item(None, el2, "")
                ],
                None
            ), u3, g3)
        else:
            bd2, u2, g2 = xaf_disc_alpha_items(tail(tail(tail(items))), rmap2, u1, g1, None)
            return (xaf_mk_list_node(
                cons(hd_it, cons(xaf_mk_item(None, p2, ""), cons(xaf_mk_item(None, s2, ""), bd2))),
                None
            ), u2, g2)
    else:
        xs2, u1, g1 = xaf_disc_alpha_items(items, rmap, used_orig, gcnt, None)
        return (xaf_mk_list_node(xs2, None), u1, g1)

# Pushes discovery DFS frames for `if-some`/`when-some`/`if-match`/`when-match` with exact binder scoping.
def xaf_t18_disc_push_form(hn: str, items, bound, fctx, rem1):
    n = xaf_list_len(items)
    if ((al_equal(hn, "if-some") or al_equal(hn, "when-some")) and
        (n >= 3) and
        al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
        is_if = al_equal(hn, "if-some")
        bxs = al_at(xaf_item_node(head(tail(items))), 1)
        is_single = (
            (
                al_bool(al_num_eq(xaf_list_len(bxs), 2))
                if al_truthy(xaf_is_sym_node(xaf_item_node(head(bxs))))
                else None
            )
            if pairp(bxs)
            else None
        )
        norm_bxs = ([head(tail(items))] if al_truthy(is_single) else bxs)
        rhs_pairs, nb = xaf_disc_prep_let_bnds(norm_bxs, bound, bound, True, None)
        s0 = (
            cons([sym("enter"), xaf_item_node(nth(3, items)), bound, fctx], rem1)
            if (al_truthy(is_if) and al_num_eq(n, 4))
            else rem1
        )
        s1 = (
            cons([sym("enter"), xaf_item_node(nth(2, items)), nb, fctx], s0)
            if (al_truthy(is_if) and al_num_eq(n, 4))
            else xaf_disc_push_items(tail(tail(items)), nb, fctx, s0)
        )
        return xaf_disc_push_pairs_rev(reverse(rhs_pairs), fctx, s1)
    elif ((al_equal(hn, "if-match") or al_equal(hn, "when-match")) and (n >= 4)):
        is_if = al_equal(hn, "if-match")
        pat_nd = xaf_item_node(head(tail(items)))
        b1 = xaf_bind_pat_specials(pat_nd, bound)
        b2 = xaf_bind_pat_vars(pat_nd, b1)
        dflts = reverse(xaf_t18_pat_dflt_items(pat_nd, None))
        s0 = (
            cons([sym("enter"), xaf_item_node(nth(4, items)), bound, fctx], rem1)
            if (al_truthy(is_if) and al_num_eq(n, 5))
            else rem1
        )
        __th_1 = (
            cons([sym("enter"), xaf_item_node(nth(3, items)), b2, fctx], s0)
            if (al_truthy(is_if) and al_num_eq(n, 5))
            else xaf_disc_push_items(tail(tail(tail(items))), b2, fctx, s0)
        )
        __th_2 = xaf_disc_push_items(dflts, bound, fctx, __th_1)
        return cons([sym("enter"), xaf_item_node(nth(2, items)), bound, fctx], __th_2)
    else:
        return xaf_disc_push_items(tail(items), bound, fctx, rem1)

# Extracts template holes for `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-extract-holes`.
def xaf_t18_disc_extract_form(thn: str, tits, nits, gs_map, cur_b, hmap):
    n = xaf_list_len(tits)
    if ((al_equal(thn, "if-some") or al_equal(thn, "when-some")) and
        (n >= 3) and
        al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) and
        al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list"))):
        is_if = al_equal(thn, "if-some")
        tbxs = al_at(xaf_item_node(head(tail(tits))), 1)
        nbxs = al_at(xaf_item_node(head(tail(nits))), 1)
        is_single = (
            (
                al_bool(al_num_eq(xaf_list_len(nbxs), 2))
                if al_truthy(xaf_is_sym_node(xaf_item_node(head(nbxs))))
                else None
            )
            if pairp(nbxs)
            else None
        )
        tn = ([head(tail(tits))] if al_truthy(is_single) else tbxs)
        nn = ([head(tail(nits))] if al_truthy(is_single) else nbxs)
        okb, hm1, gs2, b2 = xaf_disc_extract_let_bnds(tn, nn, gs_map, cur_b, cur_b, True, gs_map, hmap)
        if (okb is None):
            return (None, None)
        elif (al_truthy(is_if) and al_num_eq(n, 4)):
            okt, hm2 = xaf_disc_extract_holes(xaf_item_node(nth(2, tits)), xaf_item_node(nth(2, nits)), gs2, b2, hm1)
            if (okt is None):
                return (None, None)
            else:
                return xaf_disc_extract_holes(xaf_item_node(nth(3, tits)), xaf_item_node(nth(3, nits)), gs_map, cur_b, hm2)
        else:
            return xaf_disc_extract_items(tail(tail(tits)), tail(tail(nits)), gs2, b2, hm1)
    elif ((al_equal(thn, "if-match") or al_equal(thn, "when-match")) and (n >= 4)):
        is_if = al_equal(thn, "if-match")
        tpat = xaf_item_node(head(tail(tits)))
        npat = xaf_item_node(head(tail(nits)))
        b2 = xaf_bind_pat_vars(npat, cur_b)
        okp, hm0 = xaf_t18_disc_extract_pat(tpat, npat, gs_map, cur_b, hmap)
        if (okp is None):
            return (None, None)
        else:
            oks, hm1 = xaf_disc_extract_holes(xaf_item_node(nth(2, tits)), xaf_item_node(nth(2, nits)), gs_map, cur_b, hm0)
            if (oks is None):
                return (None, None)
            elif (al_truthy(is_if) and al_num_eq(n, 5)):
                okt, hm2 = xaf_disc_extract_holes(xaf_item_node(nth(3, tits)), xaf_item_node(nth(3, nits)), gs_map, b2, hm1)
                if (okt is None):
                    return (None, None)
                else:
                    return xaf_disc_extract_holes(xaf_item_node(nth(4, tits)), xaf_item_node(nth(4, nits)), gs_map, cur_b, hm2)
            else:
                return xaf_disc_extract_items(tail(tail(tail(tits))), tail(tail(tail(nits))), gs_map, b2, hm1)
    else:
        return xaf_disc_extract_items(tits, nits, gs_map, cur_b, hmap)

# Self-test part 1: record patterns (inline when <= 88 cols, wrapped one field per line when long),
# `(: p T)` kept on one line, and idempotence on Contract Section 7 examples.
# local
# !caps: (!io !fs !exec)
def xaf_st_t18_patterns():
    all = [True, True, True, True, None, None]
    return xaf_all_pass(
        xaf_st_unchanged(
            "t18-contract-examples-idempotent",
            ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" + "(def route ((q Req)) -> i64\n" + "  (match q\n" + "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" + "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" + "(def describe (v)\n" + "  (match v\n" + "    (nil 0)\n" + "    ((: n i64) n)\n" + "    ((: s str) (len s))\n" + "    ((record (:path p) &open) (len p))))\n"),
            all
        ),
        xaf_st_case(
            "t18-long-record-pattern-wraps-one-per-line",
            ("(def handle (req)\n" + "  (match req\n" + "    ((record (:method \"POST\") (:path p) (:host) (:timeout :opt tmo 5000) (:retries :opt r 3) &open)\n" + "     (list p host tmo r))))\n"),
            ("(def handle (req)\n" + "  (match req\n" + "    ((record\n" + "       (:method \"POST\")\n" + "       (:path p)\n" + "       (:host)\n" + "       (:timeout :opt tmo 5000)\n" + "       (:retries :opt r 3)\n" + "       &open)\n" + "      (list p host tmo r))))\n"),
            all
        ),
        xaf_st_case(
            "t18-type-pattern-joins-one-line",
            ("(def classify (v)\n" + "  (match v\n" + "    ((:\n" + "       n\n" + "       i64)\n" + "     n)))\n"),
            ("(def classify (v)\n" + "  (match v\n" + "    ((: n i64) n)))\n"),
            all
        ),
        xaf_st_case(
            "t18-record-default-formatted-as-expr",
            ("(def dflt-fmt (v a b c)\n" + "  (match v\n" + "    ((record (:a x) (:b :opt y (and (and a b) c))) (list x y))))\n"),
            ("(def dflt-fmt (v a b c)\n" + "  (match v\n" + "    ((record (:a x) (:b :opt y (and a b c))) (list x y))))\n"),
            all
        ),
        xaf_st_case(
            "t18-long-if-some-and-if-match-wrap",
            ("(def long-forms (v a b)\n" + "  (if-some ((first-val (compute-first a)) (second-val (compute-second first-val b))) (combine first-val second-val) (fallback-value a b))\n" + "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v (+ (len p) tmo) -1))\n"),
            ("(def long-forms (v a b)\n" + "  (if-some\n" + "    ((first-val (compute-first a)) (second-val (compute-second first-val b)))\n" + "    (combine first-val second-val)\n" + "    (fallback-value a b))\n" + "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v\n" + "    (+ (len p) tmo)\n" + "    -1))\n"),
            all
        )
    )

# Boolean self-test assertion printing PASS/FAIL like `xaf-st-case`.
# local
# !caps: !io
def xaf_st_t18_bool(name: str, ok: bool, msg: str) -> bool:
    if al_truthy(ok):
        print(("  [PASS] " + name))
        return True
    else:
        print(("  [FAIL] " + name + ": " + msg))
        return None

# Self-test part 2: if-some, when-some, if-match, when-match formatting, ->> bad heads, and discovery binders.
# local
# !caps: (!io !fs !exec)
def xaf_st_t18_forms_and_discovery():
    all = [True, True, True, True, None, None]
    return xaf_all_pass(
        xaf_st_unchanged(
            "t18-binding-forms-inline-and-multiline",
            ("(def g (v)\n" + "  (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" + "(def h (a b)\n" + "  (if-some ((x a) (y (+ x b))) (list x y) 'none))\n" + "(def w1 (a)\n" + "  (when-some (x a)\n" + "    (print x)\n" + "    (+ x 1)))\n" + "(def w2 (v)\n" + "  (when-match (record (:host) &open) v\n" + "    (print host)\n" + "    (len host)))\n"),
            all
        ),
        xaf_st_t18_bool("t18-thread-bad-heads-include-four-forms", (
            (
                (xaf_thread_bad_head_p("when-match") if al_truthy(xaf_thread_bad_head_p("if-match")) else None)
                if al_truthy(xaf_thread_bad_head_p("when-some"))
                else None
            )
            if al_truthy(xaf_thread_bad_head_p("if-some"))
            else None
        ), "if-some/when-some/if-match/when-match rejected as ->> heads"),
        xaf_st_t18_bool("t18-binder-discovery-puns-types-defaults", (
            lambda _ok1, its1, _tr1:
                (
                    lambda _ok2, its2, _tr2:
                        (
                            lambda pnd:
                                (
                                    lambda b:
                                        (
                                            lambda pnd2:
                                                (
                                                    lambda b2:
                                                        (
                                                            lambda dflts:
                                                                (
                                                                    al_bool(("host" in b)) and
                                                                    (
                                                                        al_bool(("p" in b)) and
                                                                        (
                                                                            al_bool(("tmo" in b)) and
                                                                            (
                                                                                al_bool((not (":host" in b))) and
                                                                                (
                                                                                    al_bool((not ("z" in b))) and
                                                                                    (
                                                                                        al_bool((not ("&open" in b))) and
                                                                                        (
                                                                                            al_bool(("x" in b2)) and
                                                                                            (
                                                                                                al_bool((not ("i64" in b2))) and
                                                                                                (
                                                                                                    al_bool((not ("str" in b2))) and
                                                                                                    (al_bool((not ("or" in b2))) and al_bool(al_num_eq(xaf_list_len(dflts), 1)))
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                        )(xaf_t18_pat_dflt_items(pnd, None))
                                                )(xaf_bind_pat_vars(pnd2, {}))
                                        )(xaf_item_node(head(its2)))
                                )(xaf_bind_pat_vars(pnd, {}))
                        )(xaf_item_node(head(its1)))
                )(*(xaf_parse_cst("(: x (or i64 str))")))
        )(*(xaf_parse_cst("(record (:host) (:port p) (:tmo :opt tmo (+ z 1)) &open)"))), "record puns/binders discovered, types/keys/defaults excluded, default item found"),
        xaf_st_unchanged(
            "t18-pun-shadows-and-or-no-bogus-flatten",
            ("(def f (v)\n" + "  (match v\n" + "    ((record (:and)) (and (and 1 2) 3))))\n"),
            all
        ),
        xaf_st_unchanged(
            "t18-fold-record-pun-shadows-import-blocked",
            ("(module foo (export bar) (def bar () -> i64 999))\n" + "(import foo)\n" + "(defmacro match-bar (x b)\n" + "  `(match ,x\n" + "     ((record (:bar)) ,b)))\n" + "(def main (r)\n" + "  (match r\n" + "    ((record (:bar)) (+ bar 1))))\n"),
            [True, True, True, True, True, None]
        ),
        xaf_st_cmt_ok(
            "t18-if-when-match-pattern-eol-comment-preserved",
            ("(def f1 ((v any)) -> i64\n" + "  (if-match (Some x) ; pattern comment\n" + "    v\n" + "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n" + "    0))\n" + "(def f2 ((v any)) -> i64\n" + "  (when-match (Some x) ; pattern comment\n" + "    v\n" + "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n" + "    99))\n"),
            all
        ),
        xaf_st_t18_bool("t18-disc-alpha-default-uses-outer-binder", (
            lambda _ok, its, _tr:
                (
                    lambda nd:
                        (
                            lambda an:
                                (
                                    lambda out:
                                        (
                                            al_bool((not al_equal(out, ""))) and
                                            (
                                                al_bool((string_find(out, "(:b :opt b (+ v0# 1))", 0) >= 0)) and
                                                al_bool((string_find(out, "(+ a b)", 0) >= 0))
                                            )
                                        )
                                )(xaf_emit_node("", an, 0))
                        )(xaf_disc_alpha_norm(nd, None))
                )(xaf_item_node(head(its)))
        )(*(xaf_parse_cst("(let ((a 1)) (match v ((record (:a) (:b :opt b (+ a 1))) (+ a b))))"))), "default (+ a 1) renames outer a -> v0# while body (+ a b) keeps pun-shadowed a")
    )

# Master Wave-T18 self-test entry point called from `xaf-run-self-test`.
# !caps: (!io !fs !exec)
def xaf_run_wave_t18_self_tests():
    return xaf_all_pass(xaf_st_t18_patterns(), xaf_st_t18_forms_and_discovery())

