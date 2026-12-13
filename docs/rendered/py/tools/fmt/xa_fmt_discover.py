# [Alien pure view (python) | 120 fns, 0 structs | 2 effectful]
from __future__ import annotations
from typing import Annotated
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
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Lexicographically compare two strings byte-by-byte for deterministic candidate tie-breaking.
def xaf_disc_str_cmp_loop(a: str, b: str, i: int, na: int, nb: int) -> int:
    if ((i >= na) and (i >= nb)):
        return 0
    elif (i >= na):
        return -1
    elif (i >= nb):
        return 1
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if (ca < cb):
            return -1
        elif (ca > cb):
            return 1
        else:
            return xaf_disc_str_cmp_loop(a, b, al_wrap((i + 1)), na, nb)

# Compare two canonical template strings to guarantee deterministic MDL ranking order.
def xaf_disc_str_cmp(a: str, b: str) -> int:
    return xaf_disc_str_cmp_loop(a, b, 0, al_len(a), al_len(b))

# Check that a CLI argument consists solely of ASCII decimal digits.
def xaf_disc_all_digits_p(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xaf_disc_all_digits_p(s, al_wrap((i + 1)), n)
        else:
            return None

# Parse a bounded non-negative CLI integer (<= 9 digits, rejecting BigInt overflow).
def xaf_disc_parse_nonneg_int(s):
    n = al_len(s)
    if ((n > 0) and (n <= 9) and al_truthy(xaf_disc_all_digits_p(s, 0, n))):
        return (True, al_int(s))
    else:
        return (None, 0)

# Verify that a `--discover-prefix` string contains only printable non-delimiter, non-slash ASCII bytes.
def xaf_disc_valid_prefix_chars_p(s, i, n):
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if ((c > 32) and (c < 127) and (not al_truthy(xaf_delim_p(c))) and (not al_num_eq(c, 47))):
            return xaf_disc_valid_prefix_chars_p(s, al_wrap((i + 1)), n)
        else:
            return None

# Validate `--discover-prefix` so generated macro names are legal, non-reserved, non-gensym identifiers.
def xaf_disc_valid_prefix_p(pfx):
    n = al_len(pfx)
    if (al_num_eq(n, 0) or (not al_truthy(xaf_disc_valid_prefix_chars_p(pfx, 0, n)))):
        return None
    else:
        sample = (pfx + "1")
        low = string_downcase(sample)
        return (
            (
                (
                    al_bool((not al_truthy(xaf_t2_reserved_name_p(low)))) and
                    al_bool((not al_truthy(xaf_is_gs_sym_p(low))))
                )
                if al_truthy(xaf_valid_macro_binder_p(low))
                else None
            )
            if (not al_truthy(xaf_atom_is_num_p(sample)))
            else None
        )

# Explicit-stack node counter that stops early once a subtree exceeds the size cap.
def xaf_disc_node_count_loop(stk, acc, cap):
    if (stk is None):
        return acc
    elif (acc > cap):
        return acc
    else:
        nd = head(stk)
        rem = tail(stk)
        k = al_at(nd, 0)
        acc1 = al_wrap((acc + 1))
        if al_eq(k, sym("atom")):
            return xaf_disc_node_count_loop(rem, acc1, cap)
        elif al_eq(k, sym("quote")):
            return xaf_disc_node_count_loop(cons(xaf_item_node(al_at(nd, 2)), rem), acc1, cap)
        elif (al_eq(k, sym("list")) or al_eq(k, sym("vec"))):
            return xaf_disc_node_count_loop(xaf_push_item_nodes(al_at(nd, 1), rem), acc1, cap)
        elif al_eq(k, sym("dot")):
            return xaf_disc_node_count_loop(cons(xaf_item_node(al_at(nd, 2)), xaf_push_item_nodes(al_at(nd, 1), rem)), acc1, cap)
        else:
            return xaf_disc_node_count_loop(rem, acc1, cap)

# Measure AST node count up to a cap to filter out tiny or oversized discovery sites quickly.
def xaf_disc_node_count_capped(nd, cap):
    return xaf_disc_node_count_loop([nd], 0, cap)

# Strip source spans and trivia from a list of CST items.
def xaf_disc_strip_spans_items(items, acc):
    if (items is None):
        return reverse(acc)
    else:
        nd2 = xaf_disc_strip_spans(xaf_item_node(head(items)))
        return xaf_disc_strip_spans_items(tail(items), cons(xaf_mk_item(None, nd2, ""), acc))

# Remove original source spans and comments from a CST node to produce a clean synthetic template.
def xaf_disc_strip_spans(nd):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        return [sym("atom"), al_at(nd, 1), al_at(nd, 2), -1, -1, -1, al_at(nd, 6)]
    elif al_eq(k, sym("quote")):
        return [
            sym("quote"),
            al_at(nd, 1),
            xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(al_at(nd, 2))), ""),
            -1,
            -1,
            -1
        ]
    elif al_eq(k, sym("list")):
        return xaf_mk_list_node(xaf_disc_strip_spans_items(al_at(nd, 1), None), None)
    elif al_eq(k, sym("vec")):
        return [sym("vec"), xaf_disc_strip_spans_items(al_at(nd, 1), None), None, -1, -1, -1]
    elif al_eq(k, sym("dot")):
        return [
            sym("dot"),
            xaf_disc_strip_spans_items(al_at(nd, 1), None),
            xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(al_at(nd, 2))), ""),
            None,
            -1,
            -1,
            -1
        ]
    else:
        return nd

# Render list items into a canonical single-spaced string for template deduplication.
def xaf_disc_canon_items(items, acc):
    if (items is None):
        return bytes_concat(reverse(acc))
    else:
        s = xaf_disc_canon_str(xaf_item_node(head(items)))
        acc2 = ([s] if (acc is None) else cons(s, cons(" ", acc)))
        return xaf_disc_canon_items(tail(items), acc2)

# Serialize a normalized AST/template into a canonical string key for dedup and tie-breaking.
def xaf_disc_canon_str(nd):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        return al_at(nd, 1)
    elif al_eq(k, sym("quote")):
        return (al_at(nd, 1) + xaf_disc_canon_str(xaf_item_node(al_at(nd, 2))))
    elif al_eq(k, sym("list")):
        return ("(" + xaf_disc_canon_items(al_at(nd, 1), None) + ")")
    elif al_eq(k, sym("vec")):
        return ("#(" + xaf_disc_canon_items(al_at(nd, 1), None) + ")")
    elif al_eq(k, sym("dot")):
        return ("(" + xaf_disc_canon_items(al_at(nd, 1), None) + " . " + xaf_disc_canon_str(xaf_item_node(al_at(nd, 2))) + ")")
    else:
        return ""

# Remove a shadowed symbol from an alpha-renaming map if present.
def xaf_disc_del_if_has(m, k):
    if ((not (k is None)) and (k in m)):
        return map_del(m, k)
    else:
        return m

# Check whether a local binder node can be safely alpha-renamed to a fresh `vN#` auto-gensym.
def xaf_disc_fresh_binder_p(nd, used):
    return (
        (
            (
                al_bool((not al_truthy(xaf_is_core_sym_p(al_at(nd, 2))))) and
                (al_bool((not al_truthy(xaf_is_gs_node_p(nd)))) and al_bool((not (al_at(nd, 2) in used))))
            )
            if al_truthy(xaf_valid_macro_binder_p(al_at(nd, 2)))
            else None
        )
        if al_truthy(xaf_is_sym_node(nd))
        else None
    )

# Alpha-normalize `lambda`/`bind` parameter lists (renaming binders when scoped discovery is active).
def xaf_disc_alpha_params(pitems, rmap, used, gcnt, acc):
    if (pitems is None):
        return (xaf_mk_list_node(reverse(acc), None), rmap, used, gcnt)
    else:
        pn = xaf_item_node(head(pitems))
        nm = xaf_param_lhs_sym(pn)
        if ((sym("scoped-binders") in rmap) and al_truthy(xaf_disc_fresh_binder_p(pn, used))):
            gs = ("v" + str(gcnt) + "#")
            return xaf_disc_alpha_params(tail(pitems), map_put(rmap, nm, gs), map_put(used, nm, True), al_wrap((gcnt + 1)), cons(xaf_mk_sym_item(gs), acc))
        else:
            return xaf_disc_alpha_params(tail(pitems), xaf_disc_del_if_has(rmap, nm), used, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(pn), ""), acc))

# Drop pattern-bound symbols across a list of sub-patterns from the alpha-renaming map.
def xaf_disc_del_pat_vars_items(items, rmap):
    if (items is None):
        return rmap
    else:
        return xaf_disc_del_pat_vars_items(tail(items), xaf_disc_del_pat_vars(xaf_item_node(head(items)), rmap))

# Remove `match` pattern binders from the alpha-renaming map so inner references stay unrenamed.
def xaf_disc_del_pat_vars(pat_nd, rmap):
    k = al_at(pat_nd, 0)
    if al_eq(k, sym("atom")):
        if al_truthy(xaf_is_sym_node(pat_nd)):
            low = al_at(pat_nd, 2)
            if (al_equal(low, "_") or
                al_equal(low, "nil") or
                ((al_len(low) > 0) and al_num_eq(al_at(low, 0), 58))):
                return rmap
            else:
                return xaf_disc_del_if_has(rmap, low)
        else:
            return rmap
    elif al_eq(k, sym("quote")):
        return rmap
    elif al_eq(k, sym("vec")):
        return xaf_disc_del_pat_vars_items(al_at(pat_nd, 1), rmap)
    elif al_eq(k, sym("dot")):
        return xaf_disc_del_pat_vars(xaf_item_node(al_at(pat_nd, 2)), xaf_disc_del_pat_vars_items(al_at(pat_nd, 1), rmap))
    elif al_eq(k, sym("list")):
        items = al_at(pat_nd, 1)
        if (items is None):
            return rmap
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if al_equal(hn, "quote"):
                return rmap
            elif (al_equal(hn, ":") and pairp(tail(items))):
                return xaf_disc_del_pat_vars(xaf_item_node(head(tail(items))), rmap)
            elif al_equal(hn, "record"):
                return xaf_t18_del_rec_pat_vars(tail(items), rmap)
            else:
                return xaf_disc_del_pat_vars_items(tail(items), rmap)
    else:
        return rmap

# Alpha-rename fresh `let`/`let*` binders to canonical `v0#`, `v1#`, ... auto-gensyms.
def xaf_disc_alpha_let_bnds(bitems, outer_rmap, cur_rmap, used_orig, gcnt, seq_p, acc):
    if (bitems is None):
        return (reverse(acc), cur_rmap, used_orig, gcnt)
    else:
        bi = head(bitems)
        bnd = xaf_item_node(bi)
        if (al_eq(al_at(bnd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd, 1)), 2)):
            lhs = xaf_item_node(head(al_at(bnd, 1)))
            rhs = xaf_item_node(head(tail(al_at(bnd, 1))))
            eval_rmap = (cur_rmap if al_truthy(seq_p) else outer_rmap)
            rhs2, u1, g1 = xaf_disc_alpha_node(rhs, eval_rmap, used_orig, gcnt)
            if al_truthy(xaf_disc_fresh_binder_p(lhs, u1)):
                sym_2 = al_at(lhs, 2)
                gs = ("v" + str(g1) + "#")
                lhs2 = [sym("atom"), gs, gs, -1, -1, -1, True]
                nbnd = xaf_mk_list_node([xaf_mk_item(None, lhs2, ""), xaf_mk_item(None, rhs2, "")], None)
                return xaf_disc_alpha_let_bnds(tail(bitems), outer_rmap, map_put(cur_rmap, sym_2, gs), map_put(u1, sym_2, True), al_wrap((g1 + 1)), seq_p, cons(xaf_mk_item(None, nbnd, ""), acc))
            else:
                nm = xaf_bnd_lhs_sym(bnd)
                lhs2 = xaf_disc_strip_spans(lhs)
                nbnd = xaf_mk_list_node([xaf_mk_item(None, lhs2, ""), xaf_mk_item(None, rhs2, "")], None)
                return xaf_disc_alpha_let_bnds(tail(bitems), outer_rmap, xaf_disc_del_if_has(cur_rmap, nm), u1, g1, seq_p, cons(xaf_mk_item(None, nbnd, ""), acc))
        else:
            return xaf_disc_alpha_let_bnds(tail(bitems), outer_rmap, cur_rmap, used_orig, gcnt, seq_p, cons(xaf_mk_item(None, xaf_disc_strip_spans(bnd), ""), acc))

# Alpha-normalize every item in a list, threading the fresh-gensym counter.
def xaf_disc_alpha_items(items, rmap, used_orig, gcnt, acc):
    if (items is None):
        return (reverse(acc), used_orig, gcnt)
    else:
        nd2, u1, g1 = xaf_disc_alpha_node(xaf_item_node(head(items)), rmap, used_orig, gcnt)
        return xaf_disc_alpha_items(tail(items), rmap, u1, g1, cons(xaf_mk_item(None, nd2, ""), acc))

# Alpha-normalize `case` clause bodies while preserving literal datum keys verbatim.
def xaf_disc_alpha_case_cls(cls, rmap, used_orig, gcnt, acc):
    if (cls is None):
        return (reverse(acc), used_orig, gcnt)
    else:
        cnd = xaf_item_node(head(cls))
        if (al_eq(al_at(cnd, 0), sym("list")) and pairp(al_at(cnd, 1))):
            k2 = xaf_disc_strip_spans(xaf_item_node(head(al_at(cnd, 1))))
            b2, u1, g1 = xaf_disc_alpha_items(tail(al_at(cnd, 1)), rmap, used_orig, gcnt, None)
            nc = xaf_mk_list_node(cons(xaf_mk_item(None, k2, ""), b2), None)
            return xaf_disc_alpha_case_cls(tail(cls), rmap, u1, g1, cons(xaf_mk_item(None, nc, ""), acc))
        else:
            return xaf_disc_alpha_case_cls(tail(cls), rmap, used_orig, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(cnd), ""), acc))

# Alpha-normalize `match`/`recv-match` clause guards and bodies while respecting pattern shadowing.
def xaf_disc_alpha_match_cls(cls, rmap, used_orig, gcnt, acc):
    if (cls is None):
        return (reverse(acc), used_orig, gcnt)
    else:
        cnd = xaf_item_node(head(cls))
        if (al_eq(al_at(cnd, 0), sym("list")) and pairp(al_at(cnd, 1)) and pairp(tail(al_at(cnd, 1)))):
            pat = xaf_item_node(head(al_at(cnd, 1)))
            rmap2 = xaf_disc_del_pat_vars(pat, rmap)
            rest = tail(al_at(cnd, 1))
            pat2, u0, gc0 = xaf_t18_disc_alpha_pat(pat, rmap, used_orig, gcnt)
            if (al_equal(xaf_sym_low(xaf_item_node(head(rest))), ":when") and
                pairp(tail(rest)) and
                pairp(tail(tail(rest)))):
                g2, u1, gc1 = xaf_disc_alpha_node(xaf_item_node(head(tail(rest))), rmap2, u0, gc0)
                bd2, u2, gc2 = xaf_disc_alpha_items(tail(tail(rest)), rmap2, u1, gc1, None)
                nc = xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, pat2, ""),
                        cons(xaf_mk_sym_item(":when"), cons(xaf_mk_item(None, g2, ""), bd2))
                    ),
                    None
                )
                return xaf_disc_alpha_match_cls(tail(cls), rmap, u2, gc2, cons(xaf_mk_item(None, nc, ""), acc))
            else:
                bd2, u1, gc1 = xaf_disc_alpha_items(rest, rmap2, u0, gc0, None)
                nc = xaf_mk_list_node(cons(xaf_mk_item(None, pat2, ""), bd2), None)
                return xaf_disc_alpha_match_cls(tail(cls), rmap, u1, gc1, cons(xaf_mk_item(None, nc, ""), acc))
        else:
            return xaf_disc_alpha_match_cls(tail(cls), rmap, used_orig, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(cnd), ""), acc))

# Normalize local binders to canonical `vN#` names so structurally identical expressions cluster together.
def xaf_disc_alpha_node(nd, rmap, used_orig, gcnt):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        if (al_truthy(xaf_is_sym_node(nd)) and (al_at(nd, 2) in rmap)):
            gs = rmap.get(al_at(nd, 2))
            return ([sym("atom"), gs, gs, -1, -1, -1, True], used_orig, gcnt)
        else:
            return ([sym("atom"), al_at(nd, 1), al_at(nd, 2), -1, -1, -1, al_at(nd, 6)], used_orig, gcnt)
    elif al_eq(k, sym("quote")):
        return (xaf_disc_strip_spans(nd), used_orig, gcnt)
    elif al_eq(k, sym("list")):
        items = al_at(nd, 1)
        if (items is None):
            return (xaf_mk_list_node(None, None), used_orig, gcnt)
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if al_equal(hn, "quote"):
                return (xaf_disc_strip_spans(nd), used_orig, gcnt)
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                (xaf_list_len(items) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                b2, r2, u1, g1 = xaf_disc_alpha_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), rmap, rmap, used_orig, gcnt, al_equal(hn, "let*"), None)
                bd2, u2, g2 = xaf_disc_alpha_items(tail(tail(items)), r2, u1, g1, None)
                return (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, xaf_mk_list_node(b2, None), ""), bd2)
                    ),
                    None
                ), u2, g2)
            elif (al_equal(hn, "lambda") and
                (xaf_list_len(items) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                ps2, rmap2, u1, g1 = xaf_disc_alpha_params(al_at(xaf_item_node(head(tail(items))), 1), rmap, used_orig, gcnt, None)
                lhdr, lbody = xaf_skip_lambda_header(tail(tail(items)))
                lhdr2 = xaf_disc_strip_spans_items(lhdr, None)
                bd2, u2, g2 = xaf_disc_alpha_items(lbody, rmap2, u1, g1, None)
                return (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, ps2, ""), xaf_append(lhdr2, bd2))
                    ),
                    None
                ), u2, g2)
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
                (xaf_list_len(items) >= 4) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                p2, u1, g1 = xaf_disc_alpha_node(xaf_item_node(nth(2, items)), rmap, used_orig, gcnt)
                vs2, rmap2, u2, g2 = xaf_disc_alpha_params(al_at(xaf_item_node(head(tail(items))), 1), rmap, u1, g1, None)
                bd2, u3, g3 = xaf_disc_alpha_items(tail(tail(tail(items))), rmap2, u2, g2, None)
                return (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, vs2, ""), cons(xaf_mk_item(None, p2, ""), bd2))
                    ),
                    None
                ), u3, g3)
            elif (al_equal(hn, "case") and (xaf_list_len(items) >= 2)):
                k2, u1, g1 = xaf_disc_alpha_node(xaf_item_node(head(tail(items))), rmap, used_orig, gcnt)
                c2, u2, g2 = xaf_disc_alpha_case_cls(tail(tail(items)), rmap, u1, g1, None)
                return (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, k2, ""), c2)
                    ),
                    None
                ), u2, g2)
            elif (al_equal(hn, "match") and (xaf_list_len(items) >= 2)):
                s2, u1, g1 = xaf_disc_alpha_node(xaf_item_node(head(tail(items))), rmap, used_orig, gcnt)
                c2, u2, g2 = xaf_disc_alpha_match_cls(tail(tail(items)), rmap, u1, g1, None)
                return (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, s2, ""), c2)
                    ),
                    None
                ), u2, g2)
            elif al_equal(hn, "recv-match"):
                c2, u1, g1 = xaf_disc_alpha_match_cls(tail(items), rmap, used_orig, gcnt, None)
                return (xaf_mk_list_node(
                    cons(xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""), c2),
                    None
                ), u1, g1)
            elif (al_equal(hn, "if-some") or
                al_equal(hn, "when-some") or
                al_equal(hn, "if-match") or
                al_equal(hn, "when-match")):
                return xaf_t18_disc_alpha_form(hn, items, rmap, used_orig, gcnt)
            else:
                xs2, u1, g1 = xaf_disc_alpha_items(items, rmap, used_orig, gcnt, None)
                return (xaf_mk_list_node(xs2, None), u1, g1)
    else:
        return (xaf_disc_strip_spans(nd), used_orig, gcnt)

# Entry point for alpha-normalizing a candidate site (optionally renaming lambda/bind parameters in scoped mode).
def xaf_disc_alpha_norm(nd, scoped_p):
    nd2, u, g = xaf_disc_alpha_node(nd, (map_put({}, sym("scoped-binders"), True) if al_truthy(scoped_p) else {}), {}, 0)
    return nd2

# Push reversed items as `'enter` frames onto the discovery DFS stack in source order.
def xaf_disc_push_rev_frames(ritems, bound, fctx, stk):
    if (ritems is None):
        return stk
    else:
        return xaf_disc_push_rev_frames(tail(ritems), bound, fctx, cons([sym("enter"), xaf_item_node(head(ritems)), bound, fctx], stk))

# Schedule a list of expression items for left-to-right preorder DFS site extraction.
def xaf_disc_push_items(items, bound, fctx, stk):
    return xaf_disc_push_rev_frames(reverse(items), bound, fctx, stk)

# Collect `(rhs . eval-bound)` pairs and the body scope for `let`/`let*`/`par-let` during site extraction.
def xaf_disc_prep_let_bnds(bitems, eval_bound, cur_bound, seq_p, acc):
    if (bitems is None):
        return (reverse(acc), cur_bound)
    else:
        bnd = xaf_item_node(head(bitems))
        if (al_eq(al_at(bnd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd, 1)), 2)):
            lhs_it = head(al_at(bnd, 1))
            rhs_nd = xaf_item_node(head(tail(al_at(bnd, 1))))
            nm = xaf_bnd_lhs_sym(bnd)
            tag = (sym("uniq") if al_truthy(xaf_lhs_is_uniq_p(xaf_item_node(lhs_it), cur_bound)) else True)
            eb = (cur_bound if al_truthy(seq_p) else eval_bound)
            nb = (cur_bound if (nm is None) else map_put(cur_bound, nm, tag))
            return xaf_disc_prep_let_bnds(tail(bitems), eval_bound, nb, seq_p, cons(cons(rhs_nd, eb), acc))
        else:
            return xaf_disc_prep_let_bnds(tail(bitems), eval_bound, cur_bound, seq_p, acc)

# Push reversed `(node . bound)` pairs onto the discovery DFS stack.
def xaf_disc_push_pairs_rev(rpairs, fctx, stk):
    if (rpairs is None):
        return stk
    else:
        p = head(rpairs)
        return xaf_disc_push_pairs_rev(tail(rpairs), fctx, cons([sym("enter"), head(p), tail(p), fctx], stk))

# Schedule `case` clause body expressions onto the discovery DFS stack.
def xaf_disc_push_case_cls(rcls, bound, fctx, stk):
    if (rcls is None):
        return stk
    else:
        cnd = xaf_item_node(head(rcls))
        if (al_eq(al_at(cnd, 0), sym("list")) and pairp(al_at(cnd, 1))):
            return xaf_disc_push_case_cls(tail(rcls), bound, fctx, xaf_disc_push_items(tail(al_at(cnd, 1)), bound, fctx, stk))
        else:
            return xaf_disc_push_case_cls(tail(rcls), bound, fctx, stk)

# Schedule `match`/`recv-match` clause guards and bodies with pattern variables bound.
def xaf_disc_push_match_cls(rcls, bound, fctx, stk):
    if (rcls is None):
        return stk
    else:
        cnd = xaf_item_node(head(rcls))
        if (al_eq(al_at(cnd, 0), sym("list")) and pairp(al_at(cnd, 1)) and pairp(tail(al_at(cnd, 1)))):
            pat_nd = xaf_item_node(head(al_at(cnd, 1)))
            b1 = xaf_bind_pat_specials(pat_nd, bound)
            b2 = xaf_bind_pat_vars(pat_nd, b1)
            dflts = reverse(xaf_t18_pat_dflt_items(pat_nd, None))
            rest = tail(al_at(cnd, 1))
            if (al_equal(xaf_sym_low(xaf_item_node(head(rest))), ":when") and
                pairp(tail(rest)) and
                pairp(tail(tail(rest)))):
                __th_1 = stk
                __th_2 = xaf_disc_push_items(tail(tail(rest)), b2, fctx, __th_1)
                __th_3 = cons([sym("enter"), xaf_item_node(head(tail(rest))), b2, fctx], __th_2)
                __th_4 = xaf_disc_push_items(dflts, bound, fctx, __th_3)
                return xaf_disc_push_match_cls(tail(rcls), bound, fctx, __th_4)
            else:
                return xaf_disc_push_match_cls(tail(rcls), bound, fctx, xaf_disc_push_items(dflts, bound, fctx, xaf_disc_push_items(rest, b2, fctx, stk)))
        else:
            return xaf_disc_push_match_cls(tail(rcls), bound, fctx, stk)

# Schedule all test and body expressions of `cond` clauses onto the discovery DFS stack.
def xaf_disc_push_cond_cls(rcls, bound, fctx, stk):
    if (rcls is None):
        return stk
    else:
        cnd = xaf_item_node(head(rcls))
        if al_eq(al_at(cnd, 0), sym("list")):
            return xaf_disc_push_cond_cls(tail(rcls), bound, fctx, xaf_disc_push_items(al_at(cnd, 1), bound, fctx, stk))
        else:
            return xaf_disc_push_cond_cls(tail(rcls), bound, fctx, stk)

# ->> steps: the expander never macro-expands a symbol step head, so never record
# the step node itself as a fold site; only its argument subtrees.
def xaf_disc_push_thread_steps(rsteps, bound, fctx, stk):
    if (rsteps is None):
        return stk
    else:
        snd = xaf_item_node(head(rsteps))
        if (al_eq(al_at(snd, 0), sym("list")) and
            pairp(al_at(snd, 1)) and
            al_truthy(xaf_is_sym_node(xaf_item_node(head(al_at(snd, 1)))))):
            return xaf_disc_push_thread_steps(tail(rsteps), bound, fctx, xaf_disc_push_items(tail(al_at(snd, 1)), bound, fctx, stk))
        elif al_eq(al_at(snd, 0), sym("list")):
            return xaf_disc_push_thread_steps(tail(rsteps), bound, fctx, cons([sym("enter"), snd, bound, fctx], stk))
        else:
            return xaf_disc_push_thread_steps(tail(rsteps), bound, fctx, stk)

# Skip non-expression forms, quotes, contracts, defs, trait/impl declarations, and user/Tier-1 macros during discovery site extraction.
def xaf_disc_skip_form_p(hn, bound):
    return (
        True
        if al_equal(hn, "quote")
        else (
            True
            if al_equal(hn, "quasiquote")
            else (
                True
                if al_equal(hn, "unquote")
                else (
                    True
                    if al_equal(hn, "unquote-splicing")
                    else (
                        True
                        if al_equal(hn, "defmacro")
                        else (
                            True
                            if al_equal(hn, "__xa_vec_lit")
                            else (
                                True
                                if al_equal(hn, "struct")
                                else (
                                    True
                                    if al_equal(hn, "defstruct")
                                    else (
                                        True
                                        if al_equal(hn, "data")
                                        else (
                                            True
                                            if al_equal(hn, "export")
                                            else (
                                                True
                                                if al_equal(hn, "import")
                                                else (
                                                    True
                                                    if al_equal(hn, "extern-c")
                                                    else (
                                                        True
                                                        if al_equal(hn, "export-c")
                                                        else (
                                                            True
                                                            if al_equal(hn, "law")
                                                            else (
                                                                True
                                                                if al_equal(hn, "bidi-law")
                                                                else (
                                                                    True
                                                                    if al_equal(hn, "verify-theorem")
                                                                    else (
                                                                        True
                                                                        if al_equal(hn, "requires")
                                                                        else (
                                                                            True
                                                                            if al_equal(hn, "ensures")
                                                                            else (
                                                                                True
                                                                                if al_equal(hn, "decreases")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(hn, "invariant")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(hn, "def")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(hn, "defun")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(hn, "def-")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(hn, "defun-local")
                                                                                                    else al_or(
                                                                                                        (al_bool((bound.get(hn) is None)) if al_truthy(xaf_trait_impl_head_p(hn)) else None),
                                                                                                        lambda: al_or(xaf_is_user_mac_p(hn, bound), lambda: xaf_is_t1_active_head_p(hn, bound))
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

# Explicit-stack DFS over expressions inside a file.
# Records raw sites #(file-idx in-id nd bound fctx fn-has-cmts file-has-int) in sites-rev and out-id in out-map[in-id].
def xaf_disc_walk_loop(stk, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map):
    if (stk is None):
        return (seq, sites_rev, out_map)
    else:
        fr = head(stk)
        rem = tail(stk)
        tag = al_at(fr, 0)
        if al_eq(tag, sym("exit")):
            return xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, map_put(out_map, al_at(fr, 1), seq))
        else:
            nd = al_at(fr, 1)
            bound = al_at(fr, 2)
            fctx = al_at(fr, 3)
            k = al_at(nd, 0)
            if (not al_eq(k, sym("list"))):
                return xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map)
            else:
                items = al_at(nd, 1)
                if (items is None):
                    return xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map)
                else:
                    hd = xaf_item_node(head(items))
                    hn = xaf_sym_low(hd)
                    if al_truthy(xaf_disc_skip_form_p(hn, bound)):
                        return xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map)
                    else:
                        in_id = al_wrap((seq + 1))
                        rec_ok = (al_bool((not (hn is None))) and al_bool((not al_truthy(xaf_t2_bad_tmpl_head_p(hd)))))
                        sites2 = (
                            cons([file_idx, in_id, nd, bound, fctx, fn_has_cmts, file_has_int], sites_rev)
                            if al_truthy(rec_ok)
                            else sites_rev
                        )
                        rem1 = cons([sym("exit"), in_id], rem)
                        stk2 = ((
                            lambda rhs_pairs, nb:
                                (
                                    lambda s1:
                                        xaf_disc_push_pairs_rev(reverse(rhs_pairs), fctx, s1)
                                )(xaf_disc_push_items(tail(tail(items)), nb, fctx, rem1))
                        )(*(xaf_disc_prep_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), bound, bound, al_equal(hn, "let*"), None))) if ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                            (xaf_list_len(items) >= 3) and
                            al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) else ((
                            lambda b2:
                                (
                                    lambda s1:
                                        cons([sym("enter"), xaf_item_node(nth(2, items)), bound, fctx], s1)
                                )(xaf_disc_push_items(tail(tail(tail(items))), b2, fctx, rem1))
                        )(xaf_bind_params_map(al_at(xaf_item_node(head(tail(items))), 1), bound)) if ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
                            (xaf_list_len(items) >= 4) and
                            al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) else ((
                            lambda b2:
                                (
                                    lambda _lhdr, lbody:
                                        xaf_disc_push_items(lbody, b2, fctx, rem1)
                                )(*(xaf_skip_lambda_header(tail(tail(items)))))
                        )(xaf_bind_param_spec(xaf_item_node(head(tail(items))), bound)) if (al_equal(hn, "lambda") and
                            (xaf_list_len(items) >= 3) and
                            al_truthy(xaf_param_spec_node_p(xaf_item_node(head(tail(items)))))) else ((
                            lambda s1:
                                cons([sym("enter"), xaf_item_node(head(tail(items))), bound, fctx], s1)
                        )(xaf_disc_push_case_cls(reverse(tail(tail(items))), bound, fctx, rem1)) if (al_equal(hn, "case") and (xaf_list_len(items) >= 2)) else ((
                            lambda s1:
                                cons([sym("enter"), xaf_item_node(head(tail(items))), bound, fctx], s1)
                        )(xaf_disc_push_match_cls(reverse(tail(tail(items))), bound, fctx, rem1)) if (al_equal(hn, "match") and (xaf_list_len(items) >= 2)) else (xaf_disc_push_match_cls(reverse(tail(items)), bound, fctx, rem1) if al_equal(hn, "recv-match") else (xaf_t18_disc_push_form(hn, items, bound, fctx, rem1) if (al_equal(hn, "if-some") or
                            al_equal(hn, "when-some") or
                            al_equal(hn, "if-match") or
                            al_equal(hn, "when-match")) else (xaf_disc_push_cond_cls(reverse(tail(items)), bound, fctx, rem1) if al_equal(hn, "cond") else ((
                            lambda s1:
                                cons([sym("enter"), xaf_item_node(head(tail(items))), bound, fctx], s1)
                        )(xaf_disc_push_thread_steps(reverse(tail(tail(items))), bound, fctx, rem1)) if (al_equal(hn, "->>") and pairp(tail(items))) else xaf_disc_push_items((items if (hn is None) else tail(items)), bound, fctx, rem1))))))))))
                        return xaf_disc_walk_loop(stk2, file_idx, fn_has_cmts, file_has_int, in_id, sites2, out_map)

# Attach each site's DFS exit timestamp (`out-id`) for O(1) non-overlapping match skipping.
def xaf_disc_finalize_sites(raw_sites, out_map, acc):
    if (raw_sites is None):
        return acc
    else:
        s = head(raw_sites)
        in_id = al_at(s, 1)
        out_id = out_map.get(in_id)
        return xaf_disc_finalize_sites(tail(raw_sites), out_map, cons(
            [
                al_at(s, 0),
                in_id,
                (in_id if (out_id is None) else out_id),
                al_at(s, 2),
                al_at(s, 3),
                al_at(s, 4),
                al_at(s, 5),
                al_at(s, 6),
                0
            ],
            acc
        ))

# Collect every symbol occurring anywhere in a file so generated macro names never collide.
def xaf_disc_collect_syms_loop(stk, used):
    if (stk is None):
        return used
    else:
        nd = head(stk)
        rem = tail(stk)
        k = al_at(nd, 0)
        if al_eq(k, sym("atom")):
            if al_truthy(xaf_is_sym_node(nd)):
                return xaf_disc_collect_syms_loop(rem, map_put(used, al_at(nd, 2), True))
            else:
                return xaf_disc_collect_syms_loop(rem, used)
        elif al_eq(k, sym("quote")):
            return xaf_disc_collect_syms_loop(cons(xaf_item_node(al_at(nd, 2)), rem), used)
        elif (al_eq(k, sym("list")) or al_eq(k, sym("vec"))):
            return xaf_disc_collect_syms_loop(xaf_push_item_nodes(al_at(nd, 1), rem), used)
        elif al_eq(k, sym("dot")):
            return xaf_disc_collect_syms_loop(xaf_push_item_nodes(al_at(nd, 1), cons(xaf_item_node(al_at(nd, 2)), rem)), used)
        else:
            return xaf_disc_collect_syms_loop(rem, used)

# Walk top-level definitions in a file, updating import fold contexts and extracting expression sites from function bodies.
def xaf_disc_collect_top_forms(items, bound, fctx, mmods, mexports, aconf, file_idx, seq, sites_rev, out_map):
    if (items is None):
        return (seq, sites_rev, out_map)
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if al_equal(hn, "import"):
                fctx2 = xaf_apply_import_to_fctx(nd, fctx, mmods, mexports, aconf)
                b2 = map_put(bound, "__xaf_fold_ctx__", fctx2)
                return xaf_disc_collect_top_forms(tail(items), b2, fctx2, mmods, mexports, aconf, file_idx, seq, sites_rev, out_map)
            elif (al_truthy(xaf_defun_head_p(hn)) and
                (xaf_list_len(xs) >= 4) and
                al_truthy(xaf_param_spec_node_p(xaf_item_node(nth(2, xs))))):
                hdr_nd = xaf_item_node(head(tail(xs)))
                p_nd = xaf_item_node(nth(2, xs))
                b1 = (
                    map_put(bound, "__xaf_fn_tparams__", xaf_type_hdr_tparams(hdr_nd))
                    if al_eq(al_at(hdr_nd, 0), sym("list"))
                    else bound
                )
                b2 = xaf_bind_param_spec(p_nd, b1)
                fn_has_cmts = xaf_cst_has_cmts_p(nd)
                fn_has_int = xaf_has_internal_sym_loop([nd])
                hdr, rest1 = xaf_skip_defun_header(tail(tail(tail(xs))))
                ctrs, body = xaf_skip_defun_contracts(rest1, None)
                stk0 = xaf_disc_push_items(body, b2, fctx, None)
                seq2, sites2, om2 = xaf_disc_walk_loop(stk0, file_idx, fn_has_cmts, fn_has_int, seq, sites_rev, out_map)
                return xaf_disc_collect_top_forms(tail(items), bound, fctx, mmods, mexports, aconf, file_idx, seq2, sites2, om2)
            else:
                return xaf_disc_collect_top_forms(tail(items), bound, fctx, mmods, mexports, aconf, file_idx, seq, sites_rev, out_map)
        else:
            return xaf_disc_collect_top_forms(tail(items), bound, fctx, mmods, mexports, aconf, file_idx, seq, sites_rev, out_map)

# Parse all input files, extract expression sites with lexical contexts, and collect all used symbol names.
def xaf_disc_parse_all_files(src_pairs, file_idx, acc_sites, used):
    if (src_pairs is None):
        return (True, reverse(acc_sites), used)
    else:
        pair = head(src_pairs)
        path = head(pair)
        src = tail(pair)
        ok, items, trail = xaf_parse_cst(src)
        if (ok is None):
            return (None, ("alien-fmt parse error in " + path + ": " + items), used)
        else:
            has_uq = xaf_items_have_uq_or_imp_loop(items, None)
            init_b = (map_put({}, "__xaf_uq_file__", True) if al_truthy(has_uq) else {})
            b0, mmods, mexports = xaf_collect_macros_with_mods(items, init_b)
            fctx0 = xaf_build_fold_ctx_init(items, None, None)
            aconf = xaf_collect_alias_conflicts(items, mmods, {})
            b1 = map_put(map_put(map_put(map_put(b0, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", al_at(fctx0, 2)), "__xaf_fold_ctx__", fctx0)
            u1 = xaf_put_str_list(
                map_keys(al_at(fctx0, 2)),
                xaf_put_str_list(map_keys(al_at(fctx0, 3)), xaf_put_str_list(map_keys(mmods), used))
            )
            u2 = xaf_disc_collect_syms_loop(xaf_push_item_nodes(items, None), u1)
            seq, sites_rev, out_map = xaf_disc_collect_top_forms(items, b1, fctx0, mmods, mexports, aconf, file_idx, 0, None, {})
            fsites = xaf_disc_finalize_sites(sites_rev, out_map, None)
            acc2 = xaf_rev_append(fsites, acc_sites)
            return xaf_disc_parse_all_files(tail(src_pairs), al_wrap((file_idx + 1)), acc2, u2)

# Produce the skeleton token for an atom (preserving gensyms, booleans, keywords, and optionally short literals).
def xaf_disc_skel_atom(nd, exact_lit_p):
    raw = al_at(nd, 1)
    low = al_at(nd, 2)
    if al_truthy(xaf_is_gs_node_p(nd)):
        return low
    elif (al_equal(low, "nil") or al_equal(low, "t")):
        return low
    elif ((al_len(raw) > 0) and al_num_eq(al_at(raw, 0), 58)):
        return low
    elif ((al_len(raw) > 0) and al_num_eq(al_at(raw, 0), 34)):
        if (al_truthy(exact_lit_p) and (al_len(raw) <= 18)):
            return raw
        else:
            return "$S"
    elif al_truthy(xaf_atom_is_num_p(raw)):
        if al_truthy(exact_lit_p):
            return raw
        else:
            return "$N"
    else:
        return "_"

# Build the skeleton string for a `let`/`let*` binding header.
def xaf_disc_skel_let_bnds(bitems, d, exact_lit_p, mask_rhs_p, acc):
    if (bitems is None):
        return bytes_concat(reverse(acc))
    else:
        bnd = xaf_item_node(head(bitems))
        s = (
            (
                lambda lhs:
                    (
                        lambda rhs:
                            (
                                lambda ls:
                                    (
                                        lambda rs:
                                            ("(" + ls + " " + rs + ")")
                                    )(("_" if al_truthy(mask_rhs_p) else xaf_disc_skel(rhs, al_wrap((d - 1)), exact_lit_p)))
                            )((al_at(lhs, 2) if al_truthy(xaf_is_gs_node_p(lhs)) else "_"))
                    )(xaf_item_node(head(tail(al_at(bnd, 1)))))
            )(xaf_item_node(head(al_at(bnd, 1))))
            if (al_eq(al_at(bnd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd, 1)), 2))
            else "_"
        )
        acc2 = ([s] if (acc is None) else cons(s, cons(" ", acc)))
        return xaf_disc_skel_let_bnds(tail(bitems), d, exact_lit_p, mask_rhs_p, acc2)

# Build the skeleton string for `cond` clauses at a bounded depth.
def xaf_disc_skel_cond_cls(cls, d, exact_lit_p, acc):
    if (cls is None):
        return bytes_concat(reverse(acc))
    else:
        cnd = xaf_item_node(head(cls))
        s = (
            ("(" + xaf_disc_skel_items(al_at(cnd, 1), al_wrap((d - 1)), exact_lit_p, None) + ")")
            if al_eq(al_at(cnd, 0), sym("list"))
            else "_"
        )
        acc2 = ([s] if (acc is None) else cons(s, cons(" ", acc)))
        return xaf_disc_skel_cond_cls(tail(cls), d, exact_lit_p, acc2)

# Build the space-separated skeleton string for a sequence of CST items.
def xaf_disc_skel_items(items, d, exact_lit_p, acc):
    if (items is None):
        return bytes_concat(reverse(acc))
    else:
        s = xaf_disc_skel(xaf_item_node(head(items)), d, exact_lit_p)
        acc2 = ([s] if (acc is None) else cons(s, cons(" ", acc)))
        return xaf_disc_skel_items(tail(items), d, exact_lit_p, acc2)

# Compute a depth-bounded structural skeleton key to bucket potentially anti-unifiable sites.
def xaf_disc_skel(nd, d, exact_lit_p):
    k = al_at(nd, 0)
    if (d <= 0):
        if al_eq(k, sym("atom")):
            low = al_at(nd, 2)
            if (al_truthy(xaf_is_gs_node_p(nd)) or al_equal(low, "nil") or al_equal(low, "t")):
                return low
            else:
                return "_"
        elif (al_eq(k, sym("quote")) and al_equal(al_at(nd, 1), "'")):
            return "'_"
        else:
            return "_"
    elif al_eq(k, sym("atom")):
        return xaf_disc_skel_atom(nd, exact_lit_p)
    elif al_eq(k, sym("quote")):
        if al_equal(al_at(nd, 1), "'"):
            in_ = xaf_item_node(al_at(nd, 2))
            if (al_eq(al_at(in_, 0), sym("atom")) and (al_truthy(exact_lit_p) or (d >= 2))):
                return ("'" + al_at(in_, 1))
            else:
                return "'_"
        else:
            return "_"
    elif al_eq(k, sym("list")):
        items = al_at(nd, 1)
        if (items is None):
            return "()"
        else:
            hd = xaf_item_node(head(items))
            hn = xaf_sym_low(hd)
            if al_equal(hn, "quote"):
                if (al_num_eq(xaf_list_len(items), 2) and
                    al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("atom"))):
                    return ("'" + al_at(xaf_item_node(head(tail(items))), 1))
                else:
                    return "'_"
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                (xaf_list_len(items) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), d, exact_lit_p, None, None)
                bds = xaf_disc_skel_items(tail(tail(items)), al_wrap((d - 1)), exact_lit_p, None)
                return ("(" + hn + " (" + bs + ") " + bds + ")")
            elif (al_equal(hn, "cond") and pairp(tail(items))):
                return ("(cond " + xaf_disc_skel_cond_cls(tail(items), d, exact_lit_p, None) + ")")
            else:
                hs = (xaf_disc_skel(hd, al_wrap((d - 1)), exact_lit_p) if (hn is None) else al_at(hd, 1))
                as_ = (
                    ""
                    if (tail(items) is None)
                    else (" " + xaf_disc_skel_items(tail(items), al_wrap((d - 1)), exact_lit_p, None))
                )
                return ("(" + hs + as_ + ")")
    else:
        return "_"

# Coarse skeleton focusing on let-body or first-child/if-guard shape.
def xaf_disc_skel_coarse(nd):
    items = al_at(nd, 1)
    hd = xaf_item_node(head(items))
    hn = xaf_sym_low(hd)
    n = xaf_list_len(items)
    if ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
        (n >= 3) and
        al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
        bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), 1, None, True, None)
        bds = xaf_disc_skel_items(tail(tail(items)), 2, None, None)
        return ("1:(" + hn + " (" + bs + ") " + bds + ")")
    elif (al_equal(hn, "if") and al_num_eq(n, 4)):
        ts = xaf_disc_skel(xaf_item_node(head(tail(items))), 1, None)
        s1 = xaf_disc_skel(xaf_item_node(nth(2, items)), 0, None)
        s2 = xaf_disc_skel(xaf_item_node(nth(3, items)), 0, None)
        return ("1:(if " + ts + " " + s1 + " " + s2 + ")")
    elif (n >= 2):
        a0 = xaf_disc_skel(xaf_item_node(head(tail(items))), 1, None)
        return ("1:(" + al_at(hd, 1) + "/" + str(n) + " " + a0 + ")")
    else:
        return None

# Compute an extra shallow skeleton key capturing `let`/`let*` shape and `if`-with-nil/t idioms.
def xaf_disc_skel_extra(nd):
    items = al_at(nd, 1)
    hd = xaf_item_node(head(items))
    hn = xaf_sym_low(hd)
    n = xaf_list_len(items)
    if ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
        (n >= 3) and
        al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
        bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), 1, None, True, None)
        bds = xaf_disc_skel_items(tail(tail(items)), 1, None, None)
        return ("4:(" + hn + " (" + bs + ") " + bds + ")")
    elif (al_equal(hn, "if") and al_num_eq(n, 4)):
        s1 = xaf_disc_skel(xaf_item_node(nth(2, items)), 0, None)
        s2 = xaf_disc_skel(xaf_item_node(nth(3, items)), 0, None)
        if (al_equal(s1, "nil") or al_equal(s2, "nil") or al_equal(s1, "t") or al_equal(s2, "t")):
            return ("4:(if _ " + s1 + " " + s2 + ")")
        else:
            return None
    else:
        return None

# Repeated-arg equality-class key for lists with 2..6 args (catches (* e e) etc.).
# Find the earliest index of a structurally equal argument to assign repetition equivalence classes.
def xaf_disc_find_eq_arg(nd, seen, idx):
    if (seen is None):
        return -1
    elif al_truthy(xaf_node_struct_eq(nd, head(seen))):
        return idx
    else:
        return xaf_disc_find_eq_arg(nd, tail(seen), al_wrap((idx + 1)))

# Encode repeated-argument positions (e.g., `0,0`) for calls with 2-6 arguments, or nil if none repeat.
def xaf_disc_rep_classes(args, seen, next_c, has_dup, acc):
    if (args is None):
        if al_truthy(has_dup):
            return bytes_concat(reverse(acc))
        else:
            return None
    else:
        nd = xaf_item_node(head(args))
        found = xaf_disc_find_eq_arg(nd, seen, 0)
        sep = ("" if (acc is None) else ",")
        if (found >= 0):
            return xaf_disc_rep_classes(tail(args), seen, next_c, True, cons((sep + str(found)), acc))
        else:
            return xaf_disc_rep_classes(tail(args), xaf_append(seen, [nd]), al_wrap((next_c + 1)), has_dup, cons((sep + str(next_c)), acc))

# Build a repeated-argument bucket key (catching patterns like `(* e e)` across distinct subtrees).
def xaf_disc_skel_rep(nd):
    items = al_at(nd, 1)
    n = xaf_list_len(items)
    if ((n >= 3) and (n <= 7)):
        cls = xaf_disc_rep_classes(tail(items), None, 0, None, None)
        if (cls is None):
            return None
        else:
            return ("R:" + al_at(xaf_item_node(head(items)), 1) + "/" + str(n) + ":" + cls)
    else:
        return None

# Insert an expression instance into a skeleton bucket while preserving first-seen key order.
def xaf_disc_add_bucket(bmap, bkeys, key, inst):
    if (key is None):
        return (bmap, bkeys)
    elif (key in bmap):
        return (map_put(bmap, key, cons(inst, bmap.get(key))), bkeys)
    else:
        return (map_put(bmap, key, [inst]), cons(key, bkeys))

# Build a `head#arity` index key to narrow whole-program match counting to compatible sites.
def xaf_disc_head_arity_key(nd):
    items = al_at(nd, 1)
    hn = xaf_sym_low(xaf_item_node(head(items)))
    return (hn + "#" + str(xaf_list_len(items)))

# Reverse each accumulated candidate-site list into source order and prepend its count for O(1) bucket pruning during discovery.
def xaf_disc_finalize_site_idx(ks, site_idx):
    if (ks is None):
        return site_idx
    else:
        k = head(ks)
        rs = site_idx.get(k)
        fs = reverse(rs)
        return xaf_disc_finalize_site_idx(tail(ks), map_put(site_idx, k, cons(xaf_list_len(fs), fs)))

# Secondary exact index key for sites whose child-1 is a non-empty list with symbol head or an atom.
def xaf_disc_site_subkey(hak, nd):
    its = al_at(nd, 1)
    if (not pairp(tail(its))):
        return None
    else:
        c1 = xaf_item_node(head(tail(its)))
        k = al_at(c1, 0)
        if al_eq(k, sym("atom")):
            return (hak + ":A:" + al_at(c1, 2))
        elif (al_eq(k, sym("list")) and pairp(al_at(c1, 1))):
            hd = xaf_item_node(head(al_at(c1, 1)))
            if al_truthy(xaf_is_sym_node(hd)):
                return (hak + ":L:" + str(xaf_list_len(al_at(c1, 1))) + ":" + al_at(hd, 2))
            else:
                return None
        else:
            return None

# Index extracted sites by `head#arity` and assign medium-sized sites to multi-depth skeleton buckets.
def xaf_disc_index_sites(sites, scoped_p, site_idx, bmap, bkeys):
    if (sites is None):
        return (xaf_disc_finalize_site_idx(map_keys(site_idx), site_idx), bmap, reverse(bkeys))
    else:
        s = head(sites)
        nd = al_at(s, 3)
        bound = al_at(s, 4)
        fctx = al_at(s, 5)
        sz = xaf_disc_node_count_capped(nd, 81)
        s2 = (
            [al_at(s, 0), al_at(s, 1), al_at(s, 2), nd, bound, fctx, al_at(s, 6), al_at(s, 7), sz]
            if (sz <= 80)
            else s
        )
        hak = xaf_disc_head_arity_key(nd)
        site_idx1 = map_put(site_idx, hak, cons(s2, al_map_get_or(site_idx, hak, None)))
        subk = xaf_disc_site_subkey(hak, nd)
        site_idx2 = (
            site_idx1
            if (subk is None)
            else map_put(site_idx1, subk, cons(s2, al_map_get_or(site_idx1, subk, None)))
        )
        if ((sz < 5) or (sz > 80)):
            return xaf_disc_index_sites(tail(sites), scoped_p, site_idx2, bmap, bkeys)
        else:
            anorm = xaf_disc_alpha_norm(nd, scoped_p)
            inst = [anorm, bound, fctx]
            k1 = xaf_disc_skel_coarse(anorm)
            k2 = ("2:" + xaf_disc_skel(anorm, 2, None))
            k3 = ("3:" + xaf_disc_skel(anorm, 3, True))
            k4 = xaf_disc_skel_extra(anorm)
            kr = xaf_disc_skel_rep(anorm)
            bm1, bk1 = xaf_disc_add_bucket(bmap, bkeys, k1, inst)
            bm2, bk2 = xaf_disc_add_bucket(bm1, bk1, k2, inst)
            bm3, bk3 = xaf_disc_add_bucket(bm2, bk2, k3, inst)
            bm4, bk4 = xaf_disc_add_bucket(bm3, bk3, k4, inst)
            bm5, bk5 = xaf_disc_add_bucket(bm4, bk4, kr, inst)
            return xaf_disc_index_sites(tail(sites), scoped_p, site_idx2, bm5, bk5)

# Compare two item lists for exact raw-text and structure equality during LGG computation.
def xaf_disc_exact_eq_list(xs, ys):
    if ((xs is None) and (ys is None)):
        return True
    elif ((xs is None) or (ys is None)):
        return None
    elif al_truthy(xaf_disc_exact_eq(xaf_item_node(head(xs)), xaf_item_node(head(ys)))):
        return xaf_disc_exact_eq_list(tail(xs), tail(ys))
    else:
        return None

# Compare two CST nodes for exact raw-text and tag equality (stricter than case-insensitive structural equality).
def xaf_disc_exact_eq(a, b):
    ka = al_at(a, 0)
    kb = al_at(b, 0)
    if (not al_eq(ka, kb)):
        return None
    elif al_eq(ka, sym("atom")):
        return (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) and al_equal(al_at(a, 1), al_at(b, 1)))
    elif al_eq(ka, sym("quote")):
        return (
            xaf_disc_exact_eq(xaf_item_node(al_at(a, 2)), xaf_item_node(al_at(b, 2)))
            if al_equal(al_at(a, 1), al_at(b, 1))
            else None
        )
    elif (al_eq(ka, sym("list")) or al_eq(ka, sym("vec"))):
        return xaf_disc_exact_eq_list(al_at(a, 1), al_at(b, 1))
    elif al_eq(ka, sym("dot")):
        return (
            xaf_disc_exact_eq(xaf_item_node(al_at(a, 2)), xaf_item_node(al_at(b, 2)))
            if al_truthy(xaf_disc_exact_eq_list(al_at(a, 1), al_at(b, 1)))
            else None
        )
    else:
        return None

# Check whether a generalized LGG node is a placeholder `hole`.
def xaf_disc_is_hole_p(nd):
    return al_eq(al_at(nd, 0), sym("hole"))

# Identify AST nodes (vectors, dotted pairs, quotes/unquotes) that cannot appear literally inside a template.
def xaf_disc_non_tmpl_node_p(nd):
    k = al_at(nd, 0)
    return (
        True
        if al_eq(k, sym("vec"))
        else (
            True
            if al_eq(k, sym("dot"))
            else al_or(
                xaf_is_any_qq_p(nd),
                lambda: al_or(
                    xaf_is_unq_splice_p(nd),
                    lambda: (
                        al_bool((not (xaf_unq_inner(nd) is None))) or
                        (
                            al_eq(k, sym("quote")) and
                            al_bool((not (al_equal(al_at(nd, 1), "'") and al_truthy(xaf_t2_quote_literal_ok_p(nd)))))
                        )
                    )
                )
            )
        )
    )

# Sanitize a list of CST items by replacing non-template nodes with holes.
def xaf_disc_sanitize_items(items, hcnt, acc):
    if (items is None):
        return (reverse(acc), hcnt)
    else:
        nd2, hc2 = xaf_disc_sanitize_init(xaf_item_node(head(items)), hcnt)
        return xaf_disc_sanitize_items(tail(items), hc2, cons(xaf_mk_item(None, nd2, ""), acc))

# Sanitize `let`/`let*` bindings before starting LGG folding, failing on non-template LHS nodes.
def xaf_disc_sanitize_let_bnds(bitems, hcnt, acc):
    if (bitems is None):
        return (True, reverse(acc), hcnt)
    else:
        bnd = xaf_item_node(head(bitems))
        if (al_eq(al_at(bnd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd, 1)), 2)):
            lhs = xaf_item_node(head(al_at(bnd, 1)))
            rhs = xaf_item_node(head(tail(al_at(bnd, 1))))
            if al_truthy(xaf_disc_non_tmpl_node_p(lhs)):
                return (None, None, hcnt)
            else:
                rhs2, hc2 = xaf_disc_sanitize_init(rhs, hcnt)
                nb = xaf_mk_list_node(
                    [xaf_mk_item(None, xaf_disc_strip_spans(lhs), ""), xaf_mk_item(None, rhs2, "")],
                    None
                )
                return xaf_disc_sanitize_let_bnds(tail(bitems), hc2, cons(xaf_mk_item(None, nb, ""), acc))
        else:
            return (None, None, hcnt)

# Convert a bucket's first instance into an initial LGG template with non-template subtrees replaced by holes.
def xaf_disc_sanitize_init(nd, hcnt):
    if al_truthy(xaf_disc_non_tmpl_node_p(nd)):
        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
    elif al_eq(al_at(nd, 0), sym("atom")):
        return ([sym("atom"), al_at(nd, 1), al_at(nd, 2), -1, -1, -1, al_at(nd, 6)], hcnt)
    elif al_eq(al_at(nd, 0), sym("quote")):
        return (xaf_disc_strip_spans(nd), hcnt)
    elif al_eq(al_at(nd, 0), sym("list")):
        items = al_at(nd, 1)
        if (items is None):
            return (xaf_mk_list_node(None, None), hcnt)
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if al_equal(hn, "quote"):
                if (al_num_eq(xaf_list_len(items), 2) and
                    al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(head(tail(items)))))):
                    return (xaf_disc_strip_spans(nd), hcnt)
                else:
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                (xaf_list_len(items) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                okb, b2, hc1 = xaf_disc_sanitize_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), hcnt, None)
                if (okb is None):
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                else:
                    bd2, hc2 = xaf_disc_sanitize_items(tail(tail(items)), hc1, None)
                    return (xaf_mk_list_node(
                        cons(
                            xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                            cons(xaf_mk_item(None, xaf_mk_list_node(b2, None), ""), bd2)
                        ),
                        None
                    ), hc2)
            else:
                xs2, hc1 = xaf_disc_sanitize_items(items, hcnt, None)
                return (xaf_mk_list_node(xs2, None), hc1)
    else:
        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))

# Compute pairwise LGG across two equal-length item lists, aborting if holes exceed 16.
def xaf_disc_lgg_items(aitems, bitems, hcnt, acc):
    if (hcnt > 16):
        return (None, None, hcnt)
    elif ((aitems is None) and (bitems is None)):
        return (True, reverse(acc), hcnt)
    elif ((aitems is None) or (bitems is None)):
        return (None, None, hcnt)
    else:
        n2, hc2 = xaf_disc_lgg_pair(xaf_item_node(head(aitems)), xaf_item_node(head(bitems)), hcnt)
        if (hc2 > 16):
            return (None, None, hc2)
        else:
            return xaf_disc_lgg_items(tail(aitems), tail(bitems), hc2, cons(xaf_mk_item(None, n2, ""), acc))

# Compute pairwise LGG across `let`/`let*` bindings, requiring identical binder symbols on the LHS.
def xaf_disc_lgg_let_bnds(aitems, bitems, hcnt, acc):
    if (hcnt > 16):
        return (None, None, hcnt)
    elif ((aitems is None) and (bitems is None)):
        return (True, reverse(acc), hcnt)
    elif ((aitems is None) or (bitems is None)):
        return (None, None, hcnt)
    else:
        ab = xaf_item_node(head(aitems))
        bb = xaf_item_node(head(bitems))
        if ((not al_eq(al_at(ab, 0), sym("list"))) or
            (not al_eq(al_at(bb, 0), sym("list"))) or
            (not al_num_eq(xaf_list_len(al_at(ab, 1)), 2)) or
            (not al_num_eq(xaf_list_len(al_at(bb, 1)), 2))):
            return (None, None, hcnt)
        else:
            alhs = xaf_item_node(head(al_at(ab, 1)))
            arhs = xaf_item_node(head(tail(al_at(ab, 1))))
            blhs = xaf_item_node(head(al_at(bb, 1)))
            brhs = xaf_item_node(head(tail(al_at(bb, 1))))
            if (not (al_eq(al_at(alhs, 0), sym("atom")) and
                al_eq(al_at(blhs, 0), sym("atom")) and
                al_eq(xaf_is_sym_node(alhs), xaf_is_sym_node(blhs)) and
                al_equal(al_at(alhs, 1), al_at(blhs, 1)))):
                return (None, None, hcnt)
            else:
                rhs2, hc2 = xaf_disc_lgg_pair(arhs, brhs, hcnt)
                if (hc2 > 16):
                    return (None, None, hc2)
                else:
                    nb = xaf_mk_list_node(
                        [
                            xaf_mk_item(None, [sym("atom"), al_at(alhs, 1), al_at(alhs, 2), -1, -1, -1, al_at(alhs, 6)], ""),
                            xaf_mk_item(None, rhs2, "")
                        ],
                        None
                    )
                    return xaf_disc_lgg_let_bnds(tail(aitems), tail(bitems), hc2, cons(xaf_mk_item(None, nb, ""), acc))

# Compute pairwise LGG across `cond` clauses of matching length.
def xaf_disc_lgg_cond_cls(acls, bcls, hcnt, acc):
    if (hcnt > 16):
        return (None, None, hcnt)
    elif ((acls is None) and (bcls is None)):
        return (True, reverse(acc), hcnt)
    elif ((acls is None) or (bcls is None)):
        return (None, None, hcnt)
    else:
        ac = xaf_item_node(head(acls))
        bc = xaf_item_node(head(bcls))
        if ((not al_eq(al_at(ac, 0), sym("list"))) or
            (not al_eq(al_at(bc, 0), sym("list"))) or
            (not al_num_eq(xaf_list_len(al_at(ac, 1)), xaf_list_len(al_at(bc, 1))))):
            return (None, None, hcnt)
        else:
            okc, xs2, hc2 = xaf_disc_lgg_items(al_at(ac, 1), al_at(bc, 1), hcnt, None)
            if (okc is None):
                return (None, None, hc2)
            else:
                return xaf_disc_lgg_cond_cls(tail(acls), tail(bcls), hc2, cons(xaf_mk_item(None, xaf_mk_list_node(xs2, None), ""), acc))

# Compute pairwise LGG across `case` clauses, requiring identical datum keys.
def xaf_disc_lgg_case_cls(acls, bcls, hcnt, acc):
    if (hcnt > 16):
        return (None, None, hcnt)
    elif ((acls is None) and (bcls is None)):
        return (True, reverse(acc), hcnt)
    elif ((acls is None) or (bcls is None)):
        return (None, None, hcnt)
    else:
        ac = xaf_item_node(head(acls))
        bc = xaf_item_node(head(bcls))
        if ((not al_eq(al_at(ac, 0), sym("list"))) or
            (not al_eq(al_at(bc, 0), sym("list"))) or
            (not al_num_eq(xaf_list_len(al_at(ac, 1)), xaf_list_len(al_at(bc, 1)))) or
            (al_at(ac, 1) is None) or
            (not al_truthy(xaf_disc_exact_eq(xaf_item_node(head(al_at(ac, 1))), xaf_item_node(head(al_at(bc, 1))))))):
            return (None, None, hcnt)
        else:
            okb, b2, hc2 = xaf_disc_lgg_items(tail(al_at(ac, 1)), tail(al_at(bc, 1)), hcnt, None)
            if (okb is None):
                return (None, None, hc2)
            else:
                nc = xaf_mk_list_node(cons(head(al_at(ac, 1)), b2), None)
                return xaf_disc_lgg_case_cls(tail(acls), tail(bcls), hc2, cons(xaf_mk_item(None, nc, ""), acc))

# Compute Plotkin's least general generalization (anti-unification) of two AST nodes with a 16-hole cap.
def xaf_disc_lgg_pair(a, b, hcnt):
    if al_truthy(xaf_disc_is_hole_p(a)):
        return (a, hcnt)
    elif (al_truthy(xaf_disc_non_tmpl_node_p(a)) or al_truthy(xaf_disc_non_tmpl_node_p(b))):
        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
    elif (not al_eq(al_at(a, 0), al_at(b, 0))):
        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
    elif al_eq(al_at(a, 0), sym("atom")):
        if (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) and al_equal(al_at(a, 1), al_at(b, 1))):
            return ([sym("atom"), al_at(a, 1), al_at(a, 2), -1, -1, -1, al_at(a, 6)], hcnt)
        else:
            return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
    elif al_eq(al_at(a, 0), sym("quote")):
        if (al_equal(al_at(a, 1), "'") and
            al_equal(al_at(b, 1), "'") and
            al_truthy(xaf_t2_quote_literal_ok_p(a)) and
            al_truthy(xaf_disc_exact_eq(a, b))):
            return (xaf_disc_strip_spans(a), hcnt)
        else:
            return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
    elif al_eq(al_at(a, 0), sym("list")):
        aitems = al_at(a, 1)
        bitems = al_at(b, 1)
        if ((aitems is None) and (bitems is None)):
            return (xaf_mk_list_node(None, None), hcnt)
        elif ((aitems is None) or
            (bitems is None) or
            (not al_num_eq(xaf_list_len(aitems), xaf_list_len(bitems)))):
            return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
        else:
            ahd = xaf_item_node(head(aitems))
            bhd = xaf_item_node(head(bitems))
            ahn = xaf_sym_low(ahd)
            bhn = xaf_sym_low(bhd)
            if ((ahn is None) or (bhn is None) or (not al_equal(al_at(ahd, 1), al_at(bhd, 1)))):
                return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
            elif al_equal(ahn, "quote"):
                if (al_num_eq(xaf_list_len(aitems), 2) and
                    al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(head(tail(aitems))))) and
                    al_truthy(xaf_disc_exact_eq(a, b))):
                    return (xaf_disc_strip_spans(a), hcnt)
                else:
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
            elif ((al_equal(ahn, "let") or al_equal(ahn, "let*") or al_equal(ahn, "par-let")) and
                (xaf_list_len(aitems) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(aitems))), 0), sym("list")) and
                al_eq(al_at(xaf_item_node(head(tail(bitems))), 0), sym("list"))):
                okb, b2, hc1 = xaf_disc_lgg_let_bnds(al_at(xaf_item_node(head(tail(aitems))), 1), al_at(xaf_item_node(head(tail(bitems))), 1), hcnt, None)
                if (okb is None):
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                else:
                    okbd, bd2, hc2 = xaf_disc_lgg_items(tail(tail(aitems)), tail(tail(bitems)), hc1, None)
                    if (okbd is None):
                        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                    else:
                        return (xaf_mk_list_node(
                            cons(
                                xaf_mk_item(None, [sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, True], ""),
                                cons(xaf_mk_item(None, xaf_mk_list_node(b2, None), ""), bd2)
                            ),
                            None
                        ), hc2)
            elif (al_equal(ahn, "cond") and pairp(tail(aitems))):
                okc, c2, hc1 = xaf_disc_lgg_cond_cls(tail(aitems), tail(bitems), hcnt, None)
                if (okc is None):
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                else:
                    return (xaf_mk_list_node(
                        cons(xaf_mk_item(None, [sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, True], ""), c2),
                        None
                    ), hc1)
            elif (al_equal(ahn, "lambda") and
                (xaf_list_len(aitems) >= 3) and
                al_truthy(xaf_disc_exact_eq(xaf_item_node(head(tail(aitems))), xaf_item_node(head(tail(bitems)))))):
                lhdr_a, lbody_a = xaf_skip_lambda_header(tail(tail(aitems)))
                lhdr_b, lbody_b = xaf_skip_lambda_header(tail(tail(bitems)))
                if (not al_truthy(xaf_disc_exact_eq_list(lhdr_a, lhdr_b))):
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                else:
                    okbd, bd2, hc1 = xaf_disc_lgg_items(lbody_a, lbody_b, hcnt, None)
                    if (okbd is None):
                        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                    else:
                        return (xaf_mk_list_node(
                            cons(
                                xaf_mk_item(None, [sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, True], ""),
                                cons(head(tail(aitems)), xaf_append(lhdr_a, bd2))
                            ),
                            None
                        ), hc1)
            elif ((al_equal(ahn, "mv-let") or al_equal(ahn, "bind")) and
                (xaf_list_len(aitems) >= 4) and
                al_truthy(xaf_disc_exact_eq(xaf_item_node(head(tail(aitems))), xaf_item_node(head(tail(bitems)))))):
                p2, hc1 = xaf_disc_lgg_pair(xaf_item_node(nth(2, aitems)), xaf_item_node(nth(2, bitems)), hcnt)
                if (hc1 > 16):
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                else:
                    okbd, bd2, hc2 = xaf_disc_lgg_items(tail(tail(tail(aitems))), tail(tail(tail(bitems))), hc1, None)
                    if (okbd is None):
                        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                    else:
                        return (xaf_mk_list_node(
                            cons(
                                xaf_mk_item(None, [sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, True], ""),
                                cons(head(tail(aitems)), cons(xaf_mk_item(None, p2, ""), bd2))
                            ),
                            None
                        ), hc2)
            elif ((al_equal(ahn, "case") or al_equal(ahn, "match")) and (xaf_list_len(aitems) >= 2)):
                k2, hc1 = xaf_disc_lgg_pair(xaf_item_node(head(tail(aitems))), xaf_item_node(head(tail(bitems))), hcnt)
                if (hc1 > 16):
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                else:
                    okc, c2, hc2 = xaf_disc_lgg_case_cls(tail(tail(aitems)), tail(tail(bitems)), hc1, None)
                    if (okc is None):
                        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                    else:
                        return (xaf_mk_list_node(
                            cons(
                                xaf_mk_item(None, [sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, True], ""),
                                cons(xaf_mk_item(None, k2, ""), c2)
                            ),
                            None
                        ), hc2)
            elif (al_equal(ahn, "lambda") or
                al_equal(ahn, "mv-let") or
                al_equal(ahn, "bind") or
                al_equal(ahn, "case") or
                al_equal(ahn, "match") or
                al_equal(ahn, "recv-match")):
                return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
            else:
                oka, as2, hc1 = xaf_disc_lgg_items(tail(aitems), tail(bitems), hcnt, None)
                if (oka is None):
                    return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
                else:
                    return (xaf_mk_list_node(
                        cons(xaf_mk_item(None, [sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, True], ""), as2),
                        None
                    ), hc1)
    else:
        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))

# Re-index holes in deterministic left-to-right DFS order so hole IDs are contiguous 0..H-1.
def xaf_disc_reindex_holes_items(items, hcnt, acc):
    if (items is None):
        return (reverse(acc), hcnt)
    else:
        nd2, hc2 = xaf_disc_reindex_holes(xaf_item_node(head(items)), hcnt)
        return xaf_disc_reindex_holes_items(tail(items), hc2, cons(xaf_mk_item(None, nd2, ""), acc))

# Relabel LGG holes sequentially (0..H-1) in deterministic left-to-right DFS order.
def xaf_disc_reindex_holes(nd, hcnt):
    if al_truthy(xaf_disc_is_hole_p(nd)):
        return ([sym("hole"), hcnt], al_wrap((hcnt + 1)))
    elif al_eq(al_at(nd, 0), sym("list")):
        xs2, hc2 = xaf_disc_reindex_holes_items(al_at(nd, 1), hcnt, None)
        return (xaf_mk_list_node(xs2, None), hc2)
    else:
        return (nd, hcnt)

# Fold pairwise LGG over all instances in a bucket and reindex the resulting holes.
def xaf_disc_lgg_fold(cur, rest, hcnt):
    if (al_truthy(xaf_disc_is_hole_p(cur)) or (hcnt > 16)):
        return (None, None, 0)
    elif (rest is None):
        cur2, hc2 = xaf_disc_reindex_holes(cur, 0)
        if ((hc2 >= 1) and (hc2 <= 16) and al_eq(al_at(cur2, 0), sym("list")) and pairp(al_at(cur2, 1))):
            return (True, cur2, hc2)
        else:
            return (None, None, 0)
    else:
        nxt, hc2 = xaf_disc_lgg_pair(cur, al_at(head(rest), 0), hcnt)
        return xaf_disc_lgg_fold(nxt, tail(rest), hc2)

# Generalize a bucket of alpha-normalized instances into a single hole-bearing template.
def xaf_disc_lgg_bucket(insts):
    t0, hc0 = xaf_disc_sanitize_init(al_at(head(insts), 0), 0)
    return xaf_disc_lgg_fold(t0, tail(insts), hc0)

# Track enclosing binding dependencies and exact lexical scope for purity checks.
# Extract hole values and track enclosing gensym/lexical scopes across `let`/`let*` bindings.
def xaf_disc_extract_let_bnds(titems, nitems, gs_map, outer_b, cur_b, seq_p, new_gs, hmap):
    if ((titems is None) and (nitems is None)):
        return (True, hmap, (gs_map if al_truthy(seq_p) else new_gs), cur_b)
    elif ((titems is None) or (nitems is None)):
        return (None, None, None, None)
    else:
        tb = xaf_item_node(head(titems))
        nb = xaf_item_node(head(nitems))
        if ((not al_eq(al_at(tb, 0), sym("list"))) or
            (not al_eq(al_at(nb, 0), sym("list"))) or
            (not al_num_eq(xaf_list_len(al_at(tb, 1)), 2)) or
            (not al_num_eq(xaf_list_len(al_at(nb, 1)), 2))):
            return (None, None, None, None)
        else:
            tlhs = xaf_item_node(head(al_at(tb, 1)))
            trhs = xaf_item_node(head(tail(al_at(tb, 1))))
            nrhs = xaf_item_node(head(tail(al_at(nb, 1))))
            eval_b = (cur_b if al_truthy(seq_p) else outer_b)
            bnm = xaf_bnd_lhs_sym(nb)
            cur_b2 = (cur_b if (bnm is None) else map_put(cur_b, bnm, True))
            ok1, hm1 = xaf_disc_extract_holes(trhs, nrhs, gs_map, eval_b, hmap)
            if (ok1 is None):
                return (None, None, None, None)
            elif al_truthy(xaf_is_gs_node_p(tlhs)):
                gs = al_at(tlhs, 2)
                return xaf_disc_extract_let_bnds(tail(titems), tail(nitems), (map_put(gs_map, gs, True) if al_truthy(seq_p) else gs_map), outer_b, cur_b2, seq_p, map_put(new_gs, gs, True), hm1)
            else:
                return xaf_disc_extract_let_bnds(tail(titems), tail(nitems), gs_map, outer_b, cur_b2, seq_p, new_gs, hm1)

# Recursively extract concrete hole expressions across parallel template and instance item lists.
def xaf_disc_extract_items(titems, nitems, gs_map, cur_b, hmap):
    if ((titems is None) and (nitems is None)):
        return (True, hmap)
    elif ((titems is None) or (nitems is None)):
        return (None, None)
    else:
        ok1, hm1 = xaf_disc_extract_holes(xaf_item_node(head(titems)), xaf_item_node(head(nitems)), gs_map, cur_b, hmap)
        if (ok1 is None):
            return (None, None)
        else:
            return xaf_disc_extract_items(tail(titems), tail(nitems), gs_map, cur_b, hm1)

# Record auto-gensym parameter names from a template `lambda`/`bind` header into the active gensym map.
def xaf_disc_param_gensyms(items, gs_map):
    if (items is None):
        return gs_map
    else:
        param = xaf_item_node(head(items))
        return xaf_disc_param_gensyms(tail(items), (map_put(gs_map, al_at(param, 2), True) if al_truthy(xaf_is_gs_node_p(param)) else gs_map))

# Record any enclosing template gensym symbols referenced inside a hole's concrete expression.
def xaf_disc_note_captures(names, nd, captures):
    if (names is None):
        return captures
    else:
        name = head(names)
        return xaf_disc_note_captures(tail(names), nd, (
            captures
            if ((name in captures) or (not al_truthy(xaf_mentions_sym(nd, name))))
            else map_put(captures, name, True)
        ))

# Extract concrete hole expressions across `match` clauses while extending lexical scope with pattern variables.
def xaf_disc_extract_match_cls(tcls, ncls, gs_map, cur_b, hmap):
    if ((tcls is None) and (ncls is None)):
        return (True, hmap)
    elif ((tcls is None) or (ncls is None)):
        return (None, None)
    else:
        tc = xaf_item_node(head(tcls))
        nc = xaf_item_node(head(ncls))
        if ((not al_eq(al_at(tc, 0), sym("list"))) or
            (not al_eq(al_at(nc, 0), sym("list"))) or
            (al_at(tc, 1) is None) or
            (al_at(nc, 1) is None) or
            (not al_num_eq(xaf_list_len(al_at(tc, 1)), xaf_list_len(al_at(nc, 1))))):
            return (None, None)
        else:
            tpat = xaf_item_node(head(al_at(tc, 1)))
            npat = xaf_item_node(head(al_at(nc, 1)))
            b2 = xaf_bind_pat_vars(npat, cur_b)
            ok0, hm0 = xaf_t18_disc_extract_pat(tpat, npat, gs_map, cur_b, hmap)
            if (ok0 is None):
                return (None, None)
            else:
                ok1, hm1 = xaf_disc_extract_items(tail(al_at(tc, 1)), tail(al_at(nc, 1)), gs_map, b2, hm0)
                if (ok1 is None):
                    return (None, None)
                else:
                    return xaf_disc_extract_match_cls(tail(tcls), tail(ncls), gs_map, cur_b, hm1)

# Map each template hole ID to its concrete subtree and lexical bound map, recording any captured template gensyms.
def xaf_disc_extract_holes(tnd, nd, gs_map, cur_b, hmap):
    if al_truthy(xaf_disc_is_hole_p(tnd)):
        next = map_put(hmap, al_at(tnd, 1), cons(nd, cur_b))
        captures = hmap.get(sym("captures"))
        return (True, (
            map_put(next, sym("captures"), xaf_disc_note_captures(map_keys(gs_map), nd, captures))
            if al_truthy(xaf_mentions_any(nd, gs_map))
            else next
        ))
    elif (al_eq(al_at(tnd, 0), sym("list")) and al_eq(al_at(nd, 0), sym("list"))):
        tits = al_at(tnd, 1)
        nits = al_at(nd, 1)
        if ((tits is None) or (not al_num_eq(xaf_list_len(tits), xaf_list_len(nits)))):
            if ((tits is None) and (nits is None)):
                return (True, hmap)
            else:
                return (None, None)
        else:
            thn = xaf_sym_low(xaf_item_node(head(tits)))
            if al_equal(thn, "quote"):
                return (True, hmap)
            elif ((al_equal(thn, "let") or al_equal(thn, "let*") or al_equal(thn, "par-let")) and
                (xaf_list_len(tits) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) and
                al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list"))):
                okb, hm1, gs2, b2 = xaf_disc_extract_let_bnds(al_at(xaf_item_node(head(tail(tits))), 1), al_at(xaf_item_node(head(tail(nits))), 1), gs_map, cur_b, cur_b, al_equal(thn, "let*"), gs_map, hmap)
                if (okb is None):
                    return (None, None)
                else:
                    return xaf_disc_extract_items(tail(tail(tits)), tail(tail(nits)), gs2, b2, hm1)
            elif (al_equal(thn, "lambda") and
                (xaf_list_len(tits) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list"))):
                b2 = xaf_bind_params_map(al_at(xaf_item_node(head(tail(nits))), 1), cur_b)
                gs2 = xaf_disc_param_gensyms(al_at(xaf_item_node(head(tail(tits))), 1), gs_map)
                _lhdr_t, lbody_t = xaf_skip_lambda_header(tail(tail(tits)))
                _lhdr_n, lbody_n = xaf_skip_lambda_header(tail(tail(nits)))
                return xaf_disc_extract_items(lbody_t, lbody_n, gs2, b2, hmap)
            elif ((al_equal(thn, "mv-let") or al_equal(thn, "bind")) and
                (xaf_list_len(tits) >= 4) and
                al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list"))):
                okp, hm1 = xaf_disc_extract_holes(xaf_item_node(nth(2, tits)), xaf_item_node(nth(2, nits)), gs_map, cur_b, hmap)
                if (okp is None):
                    return (None, None)
                else:
                    b2 = xaf_bind_params_map(al_at(xaf_item_node(head(tail(nits))), 1), cur_b)
                    gs2 = xaf_disc_param_gensyms(al_at(xaf_item_node(head(tail(tits))), 1), gs_map)
                    return xaf_disc_extract_items(tail(tail(tail(tits))), tail(tail(tail(nits))), gs2, b2, hm1)
            elif (al_equal(thn, "match") and (xaf_list_len(tits) >= 2)):
                ok1, hm1 = xaf_disc_extract_holes(xaf_item_node(head(tail(tits))), xaf_item_node(head(tail(nits))), gs_map, cur_b, hmap)
                if (ok1 is None):
                    return (None, None)
                else:
                    return xaf_disc_extract_match_cls(tail(tail(tits)), tail(tail(nits)), gs_map, cur_b, hm1)
            elif (al_equal(thn, "if-some") or
                al_equal(thn, "when-some") or
                al_equal(thn, "if-match") or
                al_equal(thn, "when-match")):
                return xaf_t18_disc_extract_form(thn, tits, nits, gs_map, cur_b, hmap)
            else:
                return xaf_disc_extract_items(tits, nits, gs_map, cur_b, hmap)
    else:
        return (True, hmap)

# Purity-safe repeated-param collapsing across all instances in the bucket.
# Intersect hole purity flags across instances so only holes pure at every site can be merged.
def xaf_disc_update_purity(i, hcnt, hmap, fctx, pmap):
    if (i >= hcnt):
        return pmap
    else:
        prev = pmap.get(i)
        ent = hmap.get(i)
        keep = (xaf_expr_pure_p(head(ent), tail(ent), fctx) if al_truthy(prev) else None)
        return xaf_disc_update_purity(al_wrap((i + 1)), hcnt, hmap, fctx, map_put(pmap, i, keep))

# Initialize all hole purity flags to `t` before intersecting across bucket instances.
# !unique: pmap: (!map i64 bool), -> (!map i64 bool)
def xaf_disc_init_pure_map(i: int, hcnt: int, pmap: dict[int, bool]) -> dict[int, bool]:
    if (i >= hcnt):
        return pmap
    else:
        return xaf_disc_init_pure_map(al_wrap((i + 1)), hcnt, map_put(pmap, i, True))

# Seed candidate mergeable hole pairs `(i . j)` from the first instance where both holes are pure and identical.
def xaf_disc_init_pairs_inner(i, j, hcnt, hmap, pmap, acc):
    if (j >= hcnt):
        return acc
    else:
        ok = (
            (xaf_disc_exact_eq(head(hmap.get(i)), head(hmap.get(j))) if al_truthy(pmap.get(j)) else None)
            if al_truthy(pmap.get(i))
            else None
        )
        return xaf_disc_init_pairs_inner(i, al_wrap((j + 1)), hcnt, hmap, pmap, (cons(cons(i, j), acc) if al_truthy(ok) else acc))

# Collect all initial pure identical hole pairs `(i . j)` across `0 <= i < j < hcnt`.
def xaf_disc_init_pairs_outer(i, hcnt, hmap, pmap, acc):
    if (i >= hcnt):
        return reverse(acc)
    else:
        return xaf_disc_init_pairs_outer(al_wrap((i + 1)), hcnt, hmap, pmap, xaf_disc_init_pairs_inner(i, al_wrap((i + 1)), hcnt, hmap, pmap, acc))

# Retain only hole pairs that remain pure and structurally identical in the current instance.
def xaf_disc_filter_pairs(pairs, hmap, pmap, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        pr = head(pairs)
        h1 = head(pr)
        h2 = tail(pr)
        keep = (
            (xaf_disc_exact_eq(head(hmap.get(h1)), head(hmap.get(h2))) if al_truthy(pmap.get(h2)) else None)
            if al_truthy(pmap.get(h1))
            else None
        )
        return xaf_disc_filter_pairs(tail(pairs), hmap, pmap, (cons(pr, acc) if al_truthy(keep) else acc))

# Extract holes across every bucket instance to compute mergeable pure pairs and captured binders.
def xaf_disc_check_bucket_loop(tnd, insts, hcnt, first_p, pmap, pairs, captures, scoped_p):
    if (insts is None):
        return (True, pairs, captures)
    else:
        inst = head(insts)
        nd = al_at(inst, 0)
        bound = al_at(inst, 1)
        fctx = al_at(inst, 2)
        ok, hmap = xaf_disc_extract_holes(tnd, nd, {}, bound, map_put({}, sym("captures"), captures))
        if ((ok is None) or
            ((not al_truthy(scoped_p)) and (not (map_keys(hmap.get(sym("captures"))) is None)))):
            return (None, None, None)
        else:
            pmap2 = xaf_disc_update_purity(0, hcnt, hmap, fctx, pmap)
            pairs2 = (
                xaf_disc_init_pairs_outer(0, hcnt, hmap, pmap2, None)
                if al_truthy(first_p)
                else xaf_disc_filter_pairs(pairs, hmap, pmap2, None)
            )
            return xaf_disc_check_bucket_loop(tnd, tail(insts), hcnt, None, pmap2, pairs2, hmap.get(sym("captures")), scoped_p)

# Find the earliest canonical hole ID that a repeated pure hole merges into, or -1 if distinct.
def xaf_disc_find_merge_parent(h, pairs):
    if (pairs is None):
        return -1
    elif al_num_eq(tail(head(pairs)), h):
        return head(head(pairs))
    else:
        return xaf_disc_find_merge_parent(h, tail(pairs))

# Assign parameter names `p0..p5` to unique/merged holes, rejecting templates outside 1..6 parameters.
def xaf_disc_assign_params_loop(h, hcnt, pairs, h_to_p, pcnt, params_rev):
    if (h >= hcnt):
        if ((pcnt >= 1) and (pcnt <= 6)):
            return (True, h_to_p, reverse(params_rev))
        else:
            return (None, None, None)
    else:
        par = xaf_disc_find_merge_parent(h, pairs)
        if (par >= 0):
            return xaf_disc_assign_params_loop(al_wrap((h + 1)), hcnt, pairs, map_put(h_to_p, h, h_to_p.get(par)), pcnt, params_rev)
        elif (pcnt >= 6):
            return (None, None, None)
        else:
            pname = ("p" + str(pcnt))
            return xaf_disc_assign_params_loop(al_wrap((h + 1)), hcnt, pairs, map_put(h_to_p, h, pname), al_wrap((pcnt + 1)), cons(pname, params_rev))

# Expose a binder as a syntax argument only when a hole uses it. The macro
# reuses the caller's binder and splices its dependent fragment verbatim.
def xaf_disc_binder_params(names, idx, lifted, params):
    if (names is None):
        return (lifted, params)
    else:
        pname = ("b" + str(idx))
        return xaf_disc_binder_params(tail(names), al_wrap((idx + 1)), map_put(lifted, head(names), pname), cons(pname, params))

# Build a synthetic `,param` unquote node for inserting a macro parameter into a quasiquote template.
def xaf_disc_unquote_param(name):
    return [sym("quote"), ",", xaf_mk_sym_item(name), -1, -1, -1]

# Replace holes and lifted binders with unquoted parameters across a list of template items.
def xaf_disc_fill_holes_items(items, h_to_p, lifted, acc):
    if (items is None):
        return reverse(acc)
    else:
        nd2 = xaf_disc_fill_holes(xaf_item_node(head(items)), h_to_p, lifted)
        return xaf_disc_fill_holes_items(tail(items), h_to_p, lifted, cons(xaf_mk_item(None, nd2, ""), acc))

# Substitute LGG holes and captured scoped binders with `,pN` / `,bN` unquotes to form a macro template.
def xaf_disc_fill_holes(nd, h_to_p, lifted):
    if al_truthy(xaf_disc_is_hole_p(nd)):
        return xaf_disc_unquote_param(h_to_p.get(al_at(nd, 1)))
    elif (al_truthy(xaf_is_gs_node_p(nd)) and (al_at(nd, 2) in lifted)):
        return xaf_disc_unquote_param(lifted.get(al_at(nd, 2)))
    elif (al_eq(al_at(nd, 0), sym("list")) and (not al_equal(xaf_list_head_low(nd), "quote"))):
        return xaf_mk_list_node(xaf_disc_fill_holes_items(al_at(nd, 1), h_to_p, lifted, None), None)
    else:
        return nd

# Canonical renumbering of surviving auto-gensyms to v0#, v1#, ...
# Renumber surviving auto-gensym binders inside `let`/`let*` headers to canonical `v0#`, `v1#`, ... order.
def xaf_disc_renum_let_bnds(bitems, outer_ren, cur_ren, gcnt, seq_p, acc):
    if (bitems is None):
        return (reverse(acc), cur_ren, gcnt)
    else:
        bnd = xaf_item_node(head(bitems))
        if (al_eq(al_at(bnd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd, 1)), 2)):
            lhs = xaf_item_node(head(al_at(bnd, 1)))
            rhs = xaf_item_node(head(tail(al_at(bnd, 1))))
            eval_ren = (cur_ren if al_truthy(seq_p) else outer_ren)
            rhs2, g1 = xaf_disc_renum_gs(rhs, eval_ren, gcnt)
            if al_truthy(xaf_is_gs_node_p(lhs)):
                old = al_at(lhs, 2)
                ngs = ("v" + str(g1) + "#")
                lhs2 = [sym("atom"), ngs, ngs, -1, -1, -1, True]
                nb = xaf_mk_list_node([xaf_mk_item(None, lhs2, ""), xaf_mk_item(None, rhs2, "")], None)
                return xaf_disc_renum_let_bnds(tail(bitems), outer_ren, map_put(cur_ren, old, ngs), al_wrap((g1 + 1)), seq_p, cons(xaf_mk_item(None, nb, ""), acc))
            else:
                nb = xaf_mk_list_node([xaf_mk_item(None, lhs, ""), xaf_mk_item(None, rhs2, "")], None)
                return xaf_disc_renum_let_bnds(tail(bitems), outer_ren, cur_ren, g1, seq_p, cons(xaf_mk_item(None, nb, ""), acc))
        else:
            return xaf_disc_renum_let_bnds(tail(bitems), outer_ren, cur_ren, gcnt, seq_p, cons(head(bitems), acc))

# Apply canonical auto-gensym renumbering across a list of template items.
def xaf_disc_renum_items(items, ren, gcnt, acc):
    if (items is None):
        return (reverse(acc), gcnt)
    else:
        nd2, g1 = xaf_disc_renum_gs(xaf_item_node(head(items)), ren, gcnt)
        return xaf_disc_renum_items(tail(items), ren, g1, cons(xaf_mk_item(None, nd2, ""), acc))

# Renumber surviving auto-gensym parameters in `lambda`/`bind` headers to canonical `vN#` names.
def xaf_disc_renum_params(items, ren, gcnt, acc):
    if (items is None):
        return (xaf_mk_list_node(reverse(acc), None), ren, gcnt)
    else:
        param = xaf_item_node(head(items))
        if al_truthy(xaf_is_gs_node_p(param)):
            gs = ("v" + str(gcnt) + "#")
            return xaf_disc_renum_params(tail(items), map_put(ren, al_at(param, 2), gs), al_wrap((gcnt + 1)), cons(xaf_mk_sym_item(gs), acc))
        else:
            return xaf_disc_renum_params(tail(items), ren, gcnt, cons(head(items), acc))

# Walk a template to canonically renumber remaining auto-gensyms in deterministic DFS order.
def xaf_disc_renum_gs(nd, ren, gcnt):
    if (not (xaf_unq_inner(nd) is None)):
        return (nd, gcnt)
    elif al_eq(al_at(nd, 0), sym("atom")):
        if (al_truthy(xaf_is_gs_node_p(nd)) and (al_at(nd, 2) in ren)):
            ngs = ren.get(al_at(nd, 2))
            return ([sym("atom"), ngs, ngs, -1, -1, -1, True], gcnt)
        else:
            return (nd, gcnt)
    elif al_eq(al_at(nd, 0), sym("quote")):
        return (nd, gcnt)
    elif al_eq(al_at(nd, 0), sym("list")):
        items = al_at(nd, 1)
        if (items is None):
            return (nd, gcnt)
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if al_equal(hn, "quote"):
                return (nd, gcnt)
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                (xaf_list_len(items) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                b2, ren2, g1 = xaf_disc_renum_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), ren, ren, gcnt, al_equal(hn, "let*"), None)
                bd2, g2 = xaf_disc_renum_items(tail(tail(items)), ren2, g1, None)
                return (xaf_mk_list_node(
                    cons(head(items), cons(xaf_mk_item(None, xaf_mk_list_node(b2, None), ""), bd2)),
                    None
                ), g2)
            elif (al_equal(hn, "lambda") and
                (xaf_list_len(items) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                params, ren2, g1 = xaf_disc_renum_params(al_at(xaf_item_node(head(tail(items))), 1), ren, gcnt, None)
                lhdr, lbody = xaf_skip_lambda_header(tail(tail(items)))
                body, g2 = xaf_disc_renum_items(lbody, ren2, g1, None)
                return (xaf_mk_list_node(
                    cons(head(items), cons(xaf_mk_item(None, params, ""), xaf_append(lhdr, body))),
                    None
                ), g2)
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
                (xaf_list_len(items) >= 4) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                producer, g1 = xaf_disc_renum_gs(xaf_item_node(nth(2, items)), ren, gcnt)
                params, ren2, g2 = xaf_disc_renum_params(al_at(xaf_item_node(head(tail(items))), 1), ren, g1, None)
                body, g3 = xaf_disc_renum_items(tail(tail(tail(items))), ren2, g2, None)
                return (xaf_mk_list_node(
                    cons(head(items), cons(xaf_mk_item(None, params, ""), cons(xaf_mk_item(None, producer, ""), body))),
                    None
                ), g3)
            else:
                xs2, g1 = xaf_disc_renum_items(items, ren, gcnt, None)
                return (xaf_mk_list_node(xs2, None), g1)
    else:
        return (nd, gcnt)

# Build a lookup map of a candidate template's declared parameter names.
def xaf_disc_make_pset(params, acc):
    if (params is None):
        return acc
    else:
        return xaf_disc_make_pset(tail(params), map_put(acc, head(params), True))

# Certify a discovered `(params, tmpl)` pair using the same Tier 2 validator used by `--fold-macros`.
def xaf_disc_validate_cand(params, tmpl):
    k = xaf_list_len(params)
    if ((k < 1) or
        (k > 6) or
        (not al_eq(al_at(tmpl, 0), sym("list"))) or
        (al_at(tmpl, 1) is None) or
        al_truthy(xaf_t2_bad_tmpl_head_p(xaf_item_node(head(al_at(tmpl, 1)))))):
        return None
    else:
        pset = xaf_disc_make_pset(params, {})
        fctx0 = [{}, None, {}, {}, None, {}, {}, None, {}]
        okt, used = xaf_t2_validate_tmpl(tmpl, pset, None, {}, fctx0)
        return (xaf_t2_all_params_used_p(params, used) if al_truthy(okt) else None)

# Collect free literal symbols in a candidate template (for non-anaphoric check)
# Collect free literal symbols from `let`/`let*` binding RHSs while adding LHS binders to template-local scope.
def xaf_disc_tmpl_free_let_bnds(bitems, outer_l, cur_l, seq_p, acc):
    if (bitems is None):
        return (cur_l, acc)
    else:
        bnd = xaf_item_node(head(bitems))
        if (al_eq(al_at(bnd, 0), sym("list")) and al_num_eq(xaf_list_len(al_at(bnd, 1)), 2)):
            lhs = xaf_item_node(head(al_at(bnd, 1)))
            rhs = xaf_item_node(head(tail(al_at(bnd, 1))))
            acc1 = xaf_disc_tmpl_free_syms(rhs, (cur_l if al_truthy(seq_p) else outer_l), acc)
            bnm = xaf_bnd_lhs_sym(bnd)
            cur_l2 = (cur_l if (bnm is None) else map_put(cur_l, bnm, True))
            return xaf_disc_tmpl_free_let_bnds(tail(bitems), outer_l, cur_l2, seq_p, acc1)
        else:
            return xaf_disc_tmpl_free_let_bnds(tail(bitems), outer_l, cur_l, seq_p, acc)

# Accumulate free literal symbols across a list of template items.
def xaf_disc_tmpl_free_items(items, tloc, acc):
    if (items is None):
        return acc
    else:
        return xaf_disc_tmpl_free_items(tail(items), tloc, xaf_disc_tmpl_free_syms(xaf_item_node(head(items)), tloc, acc))

# Collect all free literal symbols in a candidate template to filter out anaphoric captures.
def xaf_disc_tmpl_free_syms(nd, tloc, acc):
    if (not (xaf_unq_inner(nd) is None)):
        return acc
    elif al_eq(al_at(nd, 0), sym("quote")):
        return acc
    elif al_eq(al_at(nd, 0), sym("atom")):
        if (al_truthy(xaf_is_sym_node(nd)) and (not al_truthy(xaf_is_gs_node_p(nd)))):
            low = al_at(nd, 2)
            if (al_equal(low, "nil") or
                al_equal(low, "t") or
                al_num_eq(al_at(low, 0), 58) or
                al_num_eq(al_at(low, 0), 33) or
                (low in tloc)):
                return acc
            else:
                return cons(low, acc)
        else:
            return acc
    elif al_eq(al_at(nd, 0), sym("list")):
        items = al_at(nd, 1)
        if (items is None):
            return acc
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if al_equal(hn, "quote"):
                return acc
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                (xaf_list_len(items) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                tloc2, acc1 = xaf_disc_tmpl_free_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), tloc, tloc, al_equal(hn, "let*"), acc)
                return xaf_disc_tmpl_free_items(tail(tail(items)), tloc2, acc1)
            elif (al_equal(hn, "lambda") and
                (xaf_list_len(items) >= 3) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                _lhdr, lbody = xaf_skip_lambda_header(tail(tail(items)))
                return xaf_disc_tmpl_free_items(lbody, xaf_bind_params_map(al_at(xaf_item_node(head(tail(items))), 1), tloc), acc)
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
                (xaf_list_len(items) >= 4) and
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                acc1 = xaf_disc_tmpl_free_syms(xaf_item_node(nth(2, items)), tloc, acc)
                return xaf_disc_tmpl_free_items(tail(tail(tail(items))), xaf_bind_params_map(al_at(xaf_item_node(head(tail(items))), 1), tloc), acc1)
            else:
                return xaf_disc_tmpl_free_items(items, tloc, acc)
    else:
        return acc

# Test whether any free literal symbol in a template is shadowed by a site's lexical bindings.
def xaf_disc_captures_bound_p(fsyms, bound):
    if (fsyms is None):
        return None
    elif (head(fsyms) in bound):
        return True
    else:
        return xaf_disc_captures_bound_p(tail(fsyms), bound)

# Exact O(1) structural pre-filter on child 1 & child 2 of a template list.
# Returns nil (wildcard) or #(list len head-low) / #(list-len len) / #(atom low).
def xaf_disc_child_flt(tc):
    if (not (xaf_unq_inner(tc) is None)):
        return None
    elif al_eq(al_at(tc, 0), sym("atom")):
        if al_truthy(xaf_is_gs_node_p(tc)):
            return None
        else:
            return [sym("atom"), al_at(tc, 2)]
    elif al_eq(al_at(tc, 0), sym("list")):
        its = al_at(tc, 1)
        if (its is None):
            return [sym("list-len"), 0]
        else:
            hd = xaf_item_node(head(its))
            if ((xaf_unq_inner(hd) is None) and
                al_truthy(xaf_is_sym_node(hd)) and
                (not al_truthy(xaf_is_gs_node_p(hd)))):
                return [sym("list"), xaf_list_len(its), al_at(hd, 2)]
            else:
                return [sym("list-len"), xaf_list_len(its)]
    else:
        return None

# Evaluate a precomputed O(1) structural child filter (`'atom`, `'list`, or `'list-len`) against a candidate CST child node.
def xaf_disc_child_match_p(flt, nc):
    if (flt is None):
        return True
    else:
        fk = al_at(flt, 0)
        if al_eq(fk, sym("atom")):
            return (al_eq(al_at(nc, 0), sym("atom")) and al_equal(al_at(nc, 2), al_at(flt, 1)))
        elif al_eq(fk, sym("list")):
            return (
                (
                    lambda its:
                        (
                            (
                                lambda hd:
                                    (
                                        (al_equal(al_at(hd, 2), al_at(flt, 2)) and al_bool(al_num_eq(xaf_list_len(its), al_at(flt, 1))))
                                        if al_truthy(xaf_is_sym_node(hd))
                                        else None
                                    )
                            )(xaf_item_node(head(its)))
                            if pairp(its)
                            else None
                        )
                )(al_at(nc, 1))
                if al_eq(al_at(nc, 0), sym("list"))
                else None
            )
        else:
            return (
                al_eq(al_at(nc, 0), sym("list")) and
                al_bool(al_num_eq(xaf_list_len(al_at(nc, 1)), al_at(flt, 1)))
            )

# Apply child-1 and child-2 structural pre-filters to reject non-matching macro sites before running the full Tier 2 matcher.
def xaf_disc_node_flt_ok(f1, f2, nd):
    its = al_at(nd, 1)
    return (
        (True if (f2 is None) else xaf_disc_child_match_p(f2, xaf_item_node(nth(2, its))))
        if al_truthy((True if (f1 is None) else xaf_disc_child_match_p(f1, xaf_item_node(head(tail(its))))))
        else None
    )

# Count non-overlapping Tier 2 foldable matches and exact AST node savings across candidate sites.
def xaf_disc_count_matches_loop(spec, fsyms, f1, f2, sites, rem_cnt, min_need, cur_file, skip_until, cnt, savings):
    if (sites is None):
        return (cnt, savings)
    elif (al_wrap((cnt + rem_cnt)) < min_need):
        return (0, 0)
    else:
        s = head(sites)
        fidx = al_at(s, 0)
        in_id = al_at(s, 1)
        out_id = al_at(s, 2)
        nd = al_at(s, 3)
        bound = al_at(s, 4)
        fctx = al_at(s, 5)
        sk = (skip_until if al_num_eq(fidx, cur_file) else -1)
        if ((in_id <= sk) or
            (not al_truthy(xaf_disc_node_flt_ok(f1, f2, nd))) or
            al_truthy(xaf_disc_captures_bound_p(fsyms, bound))):
            return xaf_disc_count_matches_loop(spec, fsyms, f1, f2, tail(sites), al_wrap((rem_cnt - 1)), min_need, fidx, sk, cnt, savings)
        else:
            ok, call_nd, ncnt = xaf_try_one_t2_core(spec, nd, bound, fctx, True, al_at(s, 7), al_at(s, 6), al_at(s, 8))
            if al_truthy(ok):
                old_sz = (al_at(s, 8) if (al_at(s, 8) > 0) else xaf_ast_node_count(nd))
                return xaf_disc_count_matches_loop(spec, fsyms, f1, f2, tail(sites), al_wrap((rem_cnt - 1)), min_need, fidx, out_id, al_wrap((cnt + 1)), al_wrap((savings + al_wrap((old_sz - ncnt)))))
            else:
                return xaf_disc_count_matches_loop(spec, fsyms, f1, f2, tail(sites), al_wrap((rem_cnt - 1)), min_need, fidx, sk, cnt, savings)

# Build the secondary site-index key (`:A:<atom>` or `:L:<len>:<head>`) from a template's child-1 filter to narrow candidate site lookups.
def xaf_disc_tmpl_subkey(hak, f1):
    if (f1 is None):
        return None
    elif al_eq(al_at(f1, 0), sym("atom")):
        return (hak + ":A:" + al_at(f1, 1))
    elif al_eq(al_at(f1, 0), sym("list")):
        return (hak + ":L:" + str(al_at(f1, 1)) + ":" + al_at(f1, 2))
    else:
        return None

# Measure true non-overlapping match count and AST savings for a candidate template using the Tier 2 matcher.
def xaf_disc_count_matches(params, tmpl, site_idx, min_need):
    hak = xaf_disc_head_arity_key(tmpl)
    tits = al_at(tmpl, 1)
    f1 = (xaf_disc_child_flt(xaf_item_node(head(tail(tits)))) if pairp(tail(tits)) else None)
    subk = xaf_disc_tmpl_subkey(hak, f1)
    ent = site_idx.get((hak if (subk is None) else subk))
    if ((ent is None) or (head(ent) < min_need) or al_truthy(xaf_has_internal_sym_loop([tmpl]))):
        return (0, 0)
    else:
        tot = head(ent)
        sites = tail(ent)
        f1_chk = (f1 if (subk is None) else None)
        f2 = (
            xaf_disc_child_flt(xaf_item_node(nth(2, tits)))
            if (pairp(tail(tits)) and pairp(tail(tail(tits))))
            else None
        )
        fsyms = xaf_disc_tmpl_free_syms(tmpl, {}, None)
        spec = ["__xaf_disc_cand__", "__xaf_disc_cand__", params, tmpl]
        return xaf_disc_count_matches_loop(spec, fsyms, f1_chk, f2, sites, tot, min_need, -1, -1, 0, 0)

# Validate, deduplicate, and score a candidate template by MDL net node gain (`savings - def_overhead`).
def xaf_disc_score_template(params, tmpl, site_idx, min_gain, scoped_p, seen, cands):
    if (not al_truthy(xaf_disc_validate_cand(params, tmpl))):
        return (seen, cands)
    else:
        canon = xaf_disc_canon_str(tmpl)
        if (canon in seen):
            return (seen, cands)
        else:
            seen2 = map_put(seen, canon, True)
            arity = xaf_list_len(params)
            tmpl_sz = xaf_ast_node_count(tmpl)
            unit_savings = al_wrap((tmpl_sz - al_wrap((1 + arity))))
            def_ov = al_wrap(((5 if al_truthy(scoped_p) else 4) + al_wrap((arity + tmpl_sz))))
            if ((not al_truthy(scoped_p)) and (unit_savings <= 0)):
                return (seen2, cands)
            else:
                need_gain = al_wrap((min_gain + def_ov))
                min_need = (
                    3
                    if (al_truthy(scoped_p) or (need_gain <= 0))
                    else (
                        lambda ceil_m:
                            (ceil_m if (ceil_m > 3) else 3)
                    )(al_wrap((al_wrap((need_gain + al_wrap((unit_savings - 1)))) // unit_savings)))
                )
                matches, savings = xaf_disc_count_matches(params, tmpl, site_idx, min_need)
                gain = al_wrap(((savings if al_truthy(scoped_p) else al_wrap((matches * unit_savings))) - def_ov))
                if ((matches >= 3) and (gain >= min_gain)):
                    return (seen2, cons([gain, matches, arity, tmpl_sz, canon, params, tmpl], cands))
                else:
                    return (seen2, cands)

# Generalize a family of instances via LGG, collapse pure repeated holes, renumber gensyms, and score the candidate.
def xaf_disc_eval_family(insts, site_idx, min_gain, scoped_p, seen, cands):
    okl, tnd, hcnt = xaf_disc_lgg_bucket(insts)
    if (okl is None):
        return (seen, cands)
    else:
        okp, pairs, captures = xaf_disc_check_bucket_loop(tnd, insts, hcnt, True, xaf_disc_init_pure_map(0, hcnt, {}), None, {}, scoped_p)
        if (okp is None):
            return (seen, cands)
        else:
            oka, h_to_p, params = xaf_disc_assign_params_loop(0, hcnt, pairs, {}, 0, None)
            if (oka is None):
                return (seen, cands)
            else:
                lifted, binders = xaf_disc_binder_params(map_keys(captures), 0, {}, None)
                tmpl0 = xaf_disc_fill_holes(tnd, h_to_p, lifted)
                all_params = xaf_rev_append(binders, params)
                tmpl, gfin = xaf_disc_renum_gs(tmpl0, {}, 0)
                return xaf_disc_score_template(all_params, tmpl, site_idx, min_gain, scoped_p, seen, cands)

# Use at most five evenly spaced seeds, including the endpoints. Each pair
# proposes a template whose support is checked against all eligible sites.
def xaf_disc_sample_seeds(insts, last, pos, picked, acc):
    if al_num_eq(picked, 5):
        return reverse(acc)
    elif al_num_eq(pos, al_wrap((al_wrap((last * picked)) // 4))):
        return xaf_disc_sample_seeds(tail(insts), last, al_wrap((pos + 1)), al_wrap((picked + 1)), cons(head(insts), acc))
    else:
        return xaf_disc_sample_seeds(tail(insts), last, al_wrap((pos + 1)), picked, acc)

# Propose pairwise higher-order templates between one seed and remaining seeds to overcome noisy buckets.
def xaf_disc_eval_seed_pairs(seed, rest, site_idx, min_gain, seen, cands):
    if (rest is None):
        return (seen, cands)
    else:
        seen2, cands2 = xaf_disc_eval_family([seed, head(rest)], site_idx, min_gain, True, seen, cands)
        return xaf_disc_eval_seed_pairs(seed, tail(rest), site_idx, min_gain, seen2, cands2)

# Evaluate all unordered pairs of sampled bucket seeds in higher-order discovery mode.
def xaf_disc_eval_seeds(seeds, site_idx, min_gain, seen, cands):
    if (tail(seeds) is None):
        return (seen, cands)
    else:
        seen2, cands2 = xaf_disc_eval_seed_pairs(head(seeds), tail(seeds), site_idx, min_gain, seen, cands)
        return xaf_disc_eval_seeds(tail(seeds), site_idx, min_gain, seen2, cands2)

# Run template generalization and scoring over every skeleton bucket with at least 3 instances.
def xaf_disc_eval_buckets(bkeys, bmap, site_idx, min_gain, scoped_p, seen, cands):
    if (bkeys is None):
        return cands
    else:
        rinsts = bmap.get(head(bkeys))
        if ((rinsts is None) or (tail(rinsts) is None) or (tail(tail(rinsts)) is None)):
            return xaf_disc_eval_buckets(tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen, cands)
        else:
            insts = reverse(rinsts)
            seen2, cands2 = xaf_disc_eval_family(insts, site_idx, min_gain, scoped_p, seen, cands)
            if (al_truthy(scoped_p) and pairp(tail(tail(tail(insts))))):
                size = xaf_list_len(insts)
                seeds = (insts if (size <= 5) else xaf_disc_sample_seeds(insts, al_wrap((size - 1)), 0, 0, None))
                seen3, cands3 = xaf_disc_eval_seeds(seeds, site_idx, min_gain, seen2, cands2)
                return xaf_disc_eval_buckets(tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen3, cands3)
            else:
                return xaf_disc_eval_buckets(tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen2, cands2)

# Total order comparator ranking candidates by MDL gain DESC, match count DESC, then canonical string ASC.
def xaf_disc_cand_better_p(a: list[Any], b: list[Any]) -> bool:
    ga = al_at(a, 0)
    gb = al_at(b, 0)
    if (ga > gb):
        return True
    elif (ga < gb):
        return None
    else:
        ma = al_at(a, 1)
        mb = al_at(b, 1)
        if (ma > mb):
            return True
        elif (ma < mb):
            return None
        else:
            return al_bool((xaf_disc_str_cmp(al_at(a, 4), al_at(b, 4)) < 0))

# Split a list into two alternating halves for deterministic merge sort.
def xaf_disc_split_loop[A](xs: list[A], left: list[A], right: list[A], toggle: bool):
    if (xs is None):
        return (left, right)
    elif al_truthy(toggle):
        return xaf_disc_split_loop(tail(xs), cons(head(xs), left), right, None)
    else:
        return xaf_disc_split_loop(tail(xs), left, cons(head(xs), right), True)

# Merge two sorted lists under a checked binary comparator.
def xaf_disc_merge_loop[A](xs: list[A], ys: list[A], cmp: XafCmp[A], acc: list[A]) -> list[A]:
    if (xs is None):
        return xaf_rev_append(acc, ys)
    elif (ys is None):
        return xaf_rev_append(acc, xs)
    elif al_truthy(cmp(head(xs), head(ys))):
        return xaf_disc_merge_loop(tail(xs), ys, cmp, cons(head(xs), acc))
    else:
        return xaf_disc_merge_loop(xs, tail(ys), cmp, cons(head(ys), acc))

# Generic deterministic merge sort parameterized by a checked binary comparator.
def xaf_disc_merge_sort[A](xs: list[A], cmp: XafCmp[A]) -> list[A]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        l, r = xaf_disc_split_loop(xs, None, None, True)
        return xaf_disc_merge_loop(xaf_disc_merge_sort(l, cmp), xaf_disc_merge_sort(r, cmp), cmp, None)

# Deterministically merge-sort discovered macro candidates.
def xaf_disc_sort_cands(xs: list[list[Any]]) -> list[list[Any]]:
    return xaf_disc_merge_sort(xs, xaf_disc_cand_better_p)

# Take the top-N highest-ranked items from a list.
def xaf_disc_take_loop[A](xs: list[A], n: int, acc: list[A]) -> list[A]:
    if ((xs is None) or (n <= 0)):
        return reverse(acc)
    else:
        return xaf_disc_take_loop(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Format a macro parameter list as space-separated names.
def xaf_disc_join_params(params: XafStrlist, acc: XafStrlist) -> str:
    if (params is None):
        return bytes_concat(reverse(acc))
    else:
        acc2 = ([head(params)] if (acc is None) else cons(head(params), cons(" ", acc)))
        return xaf_disc_join_params(tail(params), acc2)

# Allocate the next `<prefix><idx>` macro name unused anywhere in the input files.
def xaf_disc_next_free_name(prefix: str, idx: int, used: XafStrset):
    cand = (prefix + str(idx))
    low = string_downcase(cand)
    if (low in used):
        return xaf_disc_next_free_name(prefix, al_wrap((idx + 1)), used)
    else:
        return (cand, al_wrap((idx + 1)), map_put(used, low, True))

# Pretty-print ranked macro candidates as ready-to-paste `(defmacro ...)` blocks with MDL stats.
def xaf_disc_format_cands(cands, prefix, rank, name_idx, used, acc):
    if (cands is None):
        return bytes_concat(reverse(acc))
    else:
        c = head(cands)
        gain = al_at(c, 0)
        matches = al_at(c, 1)
        arity = al_at(c, 2)
        tmpl_sz = al_at(c, 3)
        params = al_at(c, 5)
        tmpl = al_at(c, 6)
        mname, next_idx, used2 = xaf_disc_next_free_name(prefix, name_idx, used)
        pstr = xaf_disc_join_params(params, None)
        qq_nd = [sym("quote"), "`", xaf_mk_item(None, tmpl, ""), -1, -1, -1]
        body_s = xaf_emit_node("", qq_nd, 2)
        block = ("\n\n;; [" + str(rank) + "] gain=" + str(gain) + " matches=" + str(matches) + " arity=" + str(arity) + " tmpl_nodes=" + str(tmpl_sz) + "\n(defmacro " + mname + " (" + pstr + ")\n  " + body_s + ")")
        return xaf_disc_format_cands(tail(cands), prefix, al_wrap((rank + 1)), next_idx, used2, cons(block, acc))

# End-to-end macro discovery pipeline over `(path . src)` pairs returning formatted `defmacro` suggestions.
def xaf_discover_sources(src_pairs: list[tuple[str, str]], dcfg: list[Any]):
    prefix = al_vec_get_or(dcfg, 1, "auto-mac-")
    min_gain = al_vec_get_or(dcfg, 2, 25)
    max_cnt = al_vec_get_or(dcfg, 3, 15)
    scoped_p = al_vec_get_or(dcfg, 4, None)
    if (not al_truthy(xaf_disc_valid_prefix_p(prefix))):
        return (None, ("alien-fmt: invalid --discover-prefix: " + prefix), None)
    else:
        ok, sites, used = xaf_disc_parse_all_files(src_pairs, 0, None, {})
        if (ok is None):
            return (None, sites, None)
        else:
            site_idx, bmap, bkeys = xaf_disc_index_sites(sites, scoped_p, {}, {}, None)
            raw_cands = xaf_disc_eval_buckets(bkeys, bmap, site_idx, min_gain, scoped_p, {}, None)
            sorted = xaf_disc_sort_cands(raw_cands)
            top = xaf_disc_take_loop(sorted, max_cnt, None)
            mode = ("--discover-higher-order" if al_truthy(scoped_p) else "--discover-macros")
            hdr = (";; alien-fmt " + mode + ": " + str(xaf_list_len(top)) + " candidate(s) (files=" + str(xaf_list_len(src_pairs)) + " min_gain=" + str(min_gain) + " max=" + str(max_cnt) + ")")
            out = (hdr + xaf_disc_format_cands(top, prefix, 1, 1, used, None))
            return (True, out, top)

# Read all input file paths into `(path . content)` pairs for multi-file macro discovery, failing cleanly on I/O errors.
# !caps: (!fs-ro !try)
def xaf_disc_read_files(files: XafStrlist, acc: list[tuple[str, str]]):
    if (files is None):
        return (True, reverse(acc))
    else:
        path = head(files)
        rok, src = xaf_read_source_safe(path)
        if (rok is None):
            return (None, src)
        else:
            return xaf_disc_read_files(tail(files), cons(cons(path, src), acc))

# CLI runner for `--discover-macros` / `--discover-higher-order` that reads files and prints candidates.
# !caps: (!io !fs-ro !try)
def xaf_discover_files(files: XafStrlist, dcfg: list[Any]) -> int:
    rok, src_pairs = xaf_disc_read_files(files, None)
    if (rok is None):
        print_err(("alien-fmt: " + src_pairs))
        return 1
    else:
        ok, out, top = xaf_discover_sources(src_pairs, dcfg)
        if (ok is None):
            print_err(out)
            return 1
        else:
            print(out)
            return 0

