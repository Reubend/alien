# [Alien pure view (python) | 154 fns, 0 structs | 0 effectful]
# effects: pmap=2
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Exact match with lib/macros.aln valid-binder-p on lowercased symbol name.
def xaf_valid_macro_binder_p(low):
    if (low is None):
        return None
    else:
        n = al_len(low)
        if al_num_eq(n, 0):
            return None
        elif al_equal(low, "nil"):
            return None
        elif al_equal(low, "|nil"):
            return None
        elif al_equal(low, "|"):
            return None
        elif al_equal(low, "t"):
            return None
        elif al_num_eq(al_at(low, 0), 58):
            return None
        elif al_num_eq(al_at(low, 0), 33):
            return None
        elif al_equal(low, "&rest"):
            return None
        elif al_equal(low, "quote"):
            return None
        elif al_equal(low, "quasiquote"):
            return None
        elif al_equal(low, "unquote"):
            return None
        elif al_equal(low, "unquote-splicing"):
            return None
        elif ((n >= 5) and al_equal(al_sub(low, 0, 5), "__xa_")):
            return None
        elif ((n >= 6) and al_equal(al_sub(low, 0, 6), "__xam_")):
            return None
        elif ((n >= 7) and al_equal(al_sub(low, 0, 7), "xa-std-")):
            return None
        elif (bytes_find_byte(low, 0, 47) >= 0):
            return None
        else:
            return True

# Check whether a lowercased symbol ends with `#` (auto-gensym suffix syntax).
def xaf_has_trailing_hash_p(low):
    if (low is None):
        return None
    else:
        n = al_len(low)
        return (al_bool((n >= 2)) and al_bool(al_num_eq(al_at(low, al_wrap((n - 1))), 35)))

# Test whether a CST node is a symbol ending with `#`.
def xaf_has_trailing_hash_node_p(nd):
    return (xaf_has_trailing_hash_p(al_at(nd, 2)) if al_truthy(xaf_is_sym_node(nd)) else None)

# Identify valid auto-gensym names (`foo#`, excluding keywords, caps, and qualified paths).
def xaf_is_gs_sym_p(low):
    if (low is None):
        return None
    else:
        n = al_len(low)
        return (
            al_bool((n >= 2)) and
            (
                al_bool(al_num_eq(al_at(low, al_wrap((n - 1))), 35)) and
                (
                    al_bool((not al_num_eq(al_at(low, 0), 58))) and
                    (al_bool((not al_num_eq(al_at(low, 0), 33))) and al_bool((bytes_find_byte(low, 0, 47) < 0)))
                )
            )
        )

# Test whether a CST node is a valid auto-gensym symbol.
def xaf_is_gs_node_p(nd):
    return (xaf_is_gs_sym_p(al_at(nd, 2)) if al_truthy(xaf_is_sym_node(nd)) else None)

# Extract the parameter name from either a plain symbol or a typed `(name Type)` parameter.
def xaf_param_lhs_sym(nd):
    if al_truthy(xaf_is_sym_node(nd)):
        return al_at(nd, 2)
    elif (al_eq(al_at(nd, 0), sym("list")) and
        pairp(al_at(nd, 1)) and
        al_truthy(xaf_is_sym_node(xaf_item_node(head(al_at(nd, 1)))))):
        return al_at(xaf_item_node(head(al_at(nd, 1))), 2)
    else:
        return None

# Unwrap the template body of either `` `form `` or `(quasiquote form)`.
def xaf_qq_inner(nd):
    k = al_at(nd, 0)
    if (al_eq(k, sym("quote")) and al_equal(al_at(nd, 1), "`")):
        return xaf_item_node(al_at(nd, 2))
    elif (al_eq(k, sym("list")) and
        al_num_eq(xaf_list_len(al_at(nd, 1)), 2) and
        al_equal(xaf_list_head_low(nd), "quasiquote")):
        return xaf_item_node(head(tail(al_at(nd, 1))))
    else:
        return None

# Unwrap the expression inside either `,expr` or `(unquote expr)`.
def xaf_unq_inner(nd):
    k = al_at(nd, 0)
    if (al_eq(k, sym("quote")) and al_equal(al_at(nd, 1), ",")):
        return xaf_item_node(al_at(nd, 2))
    elif (al_eq(k, sym("list")) and
        al_num_eq(xaf_list_len(al_at(nd, 1)), 2) and
        al_equal(xaf_list_head_low(nd), "unquote")):
        return xaf_item_node(head(tail(al_at(nd, 1))))
    else:
        return None

# Detect unquote-splicing forms (`,@x` or `(unquote-splicing x)`), which Tier 2 templates forbid.
def xaf_is_unq_splice_p(nd):
    k = al_at(nd, 0)
    return (
        (al_eq(k, sym("quote")) and al_equal(al_at(nd, 1), ",@")) or
        (al_eq(k, sym("list")) and al_equal(xaf_list_head_low(nd), "unquote-splicing"))
    )

# Detect nested quasiquote forms, which Tier 2 template validation rejects.
def xaf_is_any_qq_p(nd):
    k = al_at(nd, 0)
    return (
        (al_eq(k, sym("quote")) and al_equal(al_at(nd, 1), "`")) or
        (al_eq(k, sym("list")) and al_equal(xaf_list_head_low(nd), "quasiquote"))
    )

# Sum AST node counts across a list of CST items for shrinkage gating.
def xaf_ast_node_count_items(items, acc):
    if (items is None):
        return acc
    else:
        return xaf_ast_node_count_items(tail(items), al_wrap((acc + xaf_ast_node_count(xaf_item_node(head(items))))))

# Count total CST nodes in a subtree to ensure macro folds strictly reduce AST size.
def xaf_ast_node_count(nd):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        return 1
    elif al_eq(k, sym("quote")):
        return al_wrap((1 + xaf_ast_node_count(xaf_item_node(al_at(nd, 2)))))
    elif (al_eq(k, sym("list")) or al_eq(k, sym("vec"))):
        return xaf_ast_node_count_items(al_at(nd, 1), 1)
    elif al_eq(k, sym("dot")):
        return al_wrap((xaf_ast_node_count_items(al_at(nd, 1), 1) + xaf_ast_node_count(xaf_item_node(al_at(nd, 2)))))
    else:
        return 1

# Accumulate comment strings from a trivia list in source order.
def xaf_cst_cmts_append_triv(triv, acc):
    if (triv is None):
        return acc
    else:
        t0 = head(triv)
        return xaf_cst_cmts_append_triv(tail(triv), (cons(tail(t0), acc) if al_eq(head(t0), sym("cmt")) else acc))

# Collect all comments attached to a CST item (leading trivia, inner node, and EOL).
def xaf_cst_item_cmts(it, acc):
    a1 = xaf_cst_cmts_append_triv(xaf_item_triv(it), acc)
    a2 = xaf_cst_node_cmts_acc(xaf_item_node(it), a1)
    eol = xaf_item_eol(it)
    if (al_len(eol) > 0):
        return cons(eol, a2)
    else:
        return a2

# Collect all comments across a sequence of CST items in source order.
def xaf_cst_items_cmts(items, acc):
    if (items is None):
        return acc
    else:
        return xaf_cst_items_cmts(tail(items), xaf_cst_item_cmts(head(items), acc))

# Recursively collect every comment inside a CST node to verify lossless preservation.
def xaf_cst_node_cmts_acc(nd, acc):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        return acc
    elif al_eq(k, sym("quote")):
        return xaf_cst_item_cmts(al_at(nd, 2), acc)
    elif (al_eq(k, sym("list")) or al_eq(k, sym("vec"))):
        return xaf_cst_cmts_append_triv(al_at(nd, 2), xaf_cst_items_cmts(al_at(nd, 1), acc))
    elif al_eq(k, sym("dot")):
        return xaf_cst_cmts_append_triv(al_at(nd, 3), xaf_cst_item_cmts(al_at(nd, 2), xaf_cst_items_cmts(al_at(nd, 1), acc)))
    else:
        return acc

# Fast-path check for whether a trivia list holds any `'cmt` entry so macro folding can skip comment-diffing when none exist.
def xaf_triv_has_cmt_p(triv):
    if (triv is None):
        return None
    elif al_eq(head(head(triv)), sym("cmt")):
        return True
    else:
        return xaf_triv_has_cmt_p(tail(triv))

# Check whether a CST item carries leading, end-of-line, or nested comments so lossless folding can short-circuit on comment-free nodes.
def xaf_cst_item_has_cmts_p(it):
    return al_or(
        xaf_triv_has_cmt_p(xaf_item_triv(it)),
        lambda: (True if (al_len(xaf_item_eol(it)) > 0) else xaf_cst_has_cmts_p(xaf_item_node(it)))
    )

# Return true on the first CST item in a list that contains any comment.
def xaf_cst_items_has_cmts_p(items):
    if (items is None):
        return None
    elif al_truthy(xaf_cst_item_has_cmts_p(head(items))):
        return True
    else:
        return xaf_cst_items_has_cmts_p(tail(items))

# Recursively detect whether any comment lives inside a CST node (quotes, lists, vectors, and dotted pairs).
def xaf_cst_has_cmts_p(nd):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        return None
    elif al_eq(k, sym("quote")):
        return xaf_cst_item_has_cmts_p(al_at(nd, 2))
    elif (al_eq(k, sym("list")) or al_eq(k, sym("vec"))):
        return al_or(xaf_triv_has_cmt_p(al_at(nd, 2)), lambda: xaf_cst_items_has_cmts_p(al_at(nd, 1)))
    elif al_eq(k, sym("dot")):
        return al_or(
            xaf_triv_has_cmt_p(al_at(nd, 3)),
            lambda: al_or(xaf_cst_item_has_cmts_p(al_at(nd, 2)), lambda: xaf_cst_items_has_cmts_p(al_at(nd, 1)))
        )
    else:
        return None

# Return the ordered list of all comment strings inside a CST node for equality checking.
def xaf_cst_node_cmts(nd):
    return reverse(xaf_cst_node_cmts_acc(nd, None))

# Check whether a trait method declaration or an impl member definition in this file binds a name.
# This set only ever blocks a fold (a call to such a name resolves to the method, not to a macro);
# it is deliberately separate from `topdefs`, which `xaf-tmpl-sym-mod-unsafe-p` also reads to permit folds.
# local
def xaf_tim_shadowed_p(sym_2, bound):
    if ((sym_2 is None) or (bound is None)):
        return None
    else:
        m = bound.get("__xaf_tim_defs__")
        return (al_bool((not (m is None))) and al_bool((not (m.get(sym_2) is None))))

# Verify a core operator or target macro name is not shadowed by locals, top-level defs, or macros.
def xaf_core_unshadowed_p(sym_2, bound, fctx):
    topdefs = al_at(fctx, 2)
    mcnts = al_at(fctx, 3)
    return (
        al_bool((bound.get(sym_2) is None)) and
        (
            al_bool((topdefs.get(sym_2) is None)) and
            (
                al_bool((mcnts.get(sym_2) is None)) and
                (
                    al_bool((not al_truthy(xaf_tim_shadowed_p(sym_2, bound)))) and
                    al_bool((not al_truthy(xaf_has_mac_p(sym_2, bound))))
                )
            )
        )
    )

# Whitelist side-effect-free pure operations safe to duplicate when collapsing repeated macro parameters.
def xaf_pure_op_p(hn):
    return (
        al_equal(hn, "+") or
        (
            al_equal(hn, "-") or
            (
                al_equal(hn, "*") or
                (
                    al_equal(hn, "fx+") or
                    (
                        al_equal(hn, "fx-") or
                        (
                            al_equal(hn, "fx*") or
                            (
                                al_equal(hn, "f64+") or
                                (
                                    al_equal(hn, "f64-") or
                                    (
                                        al_equal(hn, "f64*") or
                                        (
                                            al_equal(hn, "bitand") or
                                            (
                                                al_equal(hn, "bitor") or
                                                (
                                                    al_equal(hn, "bitxor") or
                                                    (
                                                        al_equal(hn, "shl") or
                                                        (
                                                            al_equal(hn, "shr") or
                                                            (
                                                                al_equal(hn, "fxand") or
                                                                (
                                                                    al_equal(hn, "fxor") or
                                                                    (
                                                                        al_equal(hn, "fxxor") or
                                                                        (
                                                                            al_equal(hn, "fxshl") or
                                                                            (
                                                                                al_equal(hn, "fxshr") or
                                                                                (
                                                                                    al_equal(hn, "=") or
                                                                                    (
                                                                                        al_equal(hn, "<") or
                                                                                        (
                                                                                            al_equal(hn, ">") or
                                                                                            (
                                                                                                al_equal(hn, "<=") or
                                                                                                (
                                                                                                    al_equal(hn, ">=") or
                                                                                                    (
                                                                                                        al_equal(hn, "fx=") or
                                                                                                        (
                                                                                                            al_equal(hn, "fx<") or
                                                                                                            (
                                                                                                                al_equal(hn, "fx>") or
                                                                                                                (
                                                                                                                    al_equal(hn, "fx<=") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "fx>=") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "f64=") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "f64<") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "f64>") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "f64<=") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "f64>=") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "eq") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "equal") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "null") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "not") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "pairp") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "symbolp") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "stringp") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "numberp") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(hn, "vecp") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(hn, "mapp") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(hn, "cons") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(hn, "list") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(hn, "vec") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(hn, "len") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(hn, "cat") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(hn, "str") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(hn, "string-downcase") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(hn, "string-upcase") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(hn, "reverse") or
                                                                                                                                                                                                                        (al_equal(hn, "append") or (al_equal(hn, "and") or (al_equal(hn, "or") or al_equal(hn, "if"))))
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

# Identify built-in core symbols and keywords that remain safe even in scopes with opaque imports.
def xaf_is_core_sym_p(s):
    return (
        True
        if al_equal(s, "t")
        else (
            True
            if al_equal(s, "nil")
            else (
                True
                if al_equal(s, "else")
                else (
                    True
                    if al_equal(s, "otherwise")
                    else (
                        True
                        if al_equal(s, "_")
                        else (
                            True
                            if ((al_len(s) > 0) and al_num_eq(al_at(s, 0), 58))
                            else al_or(
                                xaf_thread_bad_head_p(s),
                                lambda: al_or(
                                    xaf_is_core_fn_p(s),
                                    lambda: al_or(
                                        xaf_pure_op_p(s),
                                        lambda: (
                                            True
                                            if al_equal(s, "f64/")
                                            else (
                                                True
                                                if al_equal(s, "bytes-concat")
                                                else (
                                                    True
                                                    if al_equal(s, "bytes-find-byte")
                                                    else (
                                                        True
                                                        if al_equal(s, "string-find")
                                                        else (
                                                            True
                                                            if al_equal(s, "char-code-at")
                                                            else (
                                                                True
                                                                if al_equal(s, "read-file")
                                                                else (
                                                                    True
                                                                    if al_equal(s, "write-file")
                                                                    else (
                                                                        True
                                                                        if al_equal(s, "map-keys")
                                                                        else (
                                                                            True
                                                                            if al_equal(s, "map-len")
                                                                            else (
                                                                                True
                                                                                if al_equal(s, "map-get")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(s, "map-has")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(s, "map-put")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(s, "map-del")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(s, "make-map")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(s, "vec-len")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(s, "vec-ref")
                                                                                                        else al_or(
                                                                                                            xaf_t21_vec_builtin_p(s),
                                                                                                            lambda: (
                                                                                                                al_equal(s, "pvecp") or
                                                                                                                (
                                                                                                                    al_equal(s, "pvec-empty") or
                                                                                                                    (
                                                                                                                        al_equal(s, "pvec-len") or
                                                                                                                        (
                                                                                                                            al_equal(s, "pvec-ref") or
                                                                                                                            (
                                                                                                                                al_equal(s, "pvec-set") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "pvec-push") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "i64") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "f64") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "num") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "number") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "bool") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "any") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "pvec") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "f64-vec") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(s, "i64-vec") or
                                                                                                                                                                        (al_equal(s, "f32-vec") or (al_equal(s, "i32-vec") or al_equal(s, "u8-vec")))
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

# Reject template symbols that module qualification or opaque imports could rebind at expansion time.
def xaf_tmpl_sym_mod_unsafe_p(sym_2, fctx):
    if ((fctx is None) or (sym_2 is None)):
        return None
    else:
        sl = xaf_find_last_slash(sym_2, al_wrap((al_len(sym_2) - 1)))
        if ((sl > 0) and
            (not al_equal(sym_2, "/")) and
            (not al_equal(sym_2, "fx/")) and
            (not al_equal(sym_2, "f64/"))):
            return al_bool((al_sub(sym_2, 0, sl) in al_at(fctx, 6)))
        else:
            mod_locals = al_at(fctx, 4)
            imp_syms = al_at(fctx, 5)
            has_opaque = al_at(fctx, 7)
            file_topdefs = al_at(fctx, 8)
            return (
                True
                if ((not (mod_locals is None)) and (sym_2 in mod_locals))
                else (
                    True
                    if (sym_2 in imp_syms)
                    else (
                        (al_bool((not al_truthy(xaf_is_core_sym_p(sym_2)))) and al_bool((not (sym_2 in file_topdefs))))
                        if al_truthy(has_opaque)
                        else None
                    )
                )
            )

# Reject literal binders in templates or `when-let` that would shadow module-local or imported symbols.
def xaf_binder_mod_unsafe_p(v, fctx):
    if ((fctx is None) or (v is None)):
        return None
    else:
        mod_locals = al_at(fctx, 4)
        imp_syms = al_at(fctx, 5)
        has_opaque = al_at(fctx, 7)
        return (
            has_opaque
            if al_truthy(has_opaque)
            else (
                (al_bool((not (mod_locals is None))) and al_bool((v in mod_locals))) or
                al_bool((v in imp_syms))
            )
        )

# Verify a `match` pattern binds no symbol (including Wave-T18 record puns and typed patterns)
# that collides with module-local or imported names.
def xaf_pat_binders_mod_ok_p(pat_nd, fctx):
    if (fctx is None):
        return True
    else:
        return xaf_all_p(
            map_keys(xaf_bind_pat_vars(pat_nd, {})),
            (lambda v: (al_equal(v, "t") or al_bool((not al_truthy(xaf_binder_mod_unsafe_p(v, fctx))))))
        )

# Check that every argument item in a call is provably side-effect-free.
def xaf_expr_pure_items_p(items, bound, fctx):
    if (items is None):
        return True
    elif al_truthy(xaf_expr_pure_p(xaf_item_node(head(items)), bound, fctx)):
        return xaf_expr_pure_items_p(tail(items), bound, fctx)
    else:
        return None

# Determine if an expression is provably pure so duplicating it across repeated macro parameters preserves semantics.
def xaf_expr_pure_p(nd, bound, fctx):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        return True
    elif al_eq(k, sym("quote")):
        return al_equal(al_at(nd, 1), "'")
    elif al_eq(k, sym("vec")):
        return True
    elif al_eq(k, sym("list")):
        items = al_at(nd, 1)
        if (items is None):
            return None
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if (hn is None):
                return None
            elif al_equal(hn, "quote"):
                return xaf_core_unshadowed_p("quote", bound, fctx)
            elif (al_truthy(xaf_pure_op_p(hn)) and
                al_truthy(xaf_core_unshadowed_p(hn, bound, fctx)) and
                (not al_truthy(xaf_is_user_mac_p(hn, bound)))):
                return xaf_expr_pure_items_p(tail(items), bound, fctx)
            else:
                return None
    else:
        return None

# Add all pattern-bound variables across a list of sub-patterns to the lexical bound map.
def xaf_bind_pat_vars_items(items, bound):
    if (items is None):
        return bound
    else:
        return xaf_bind_pat_vars_items(tail(items), xaf_bind_pat_vars(xaf_item_node(head(items)), bound))

# Collect variables bound by a `match` pattern into the lexical scope map.
def xaf_bind_pat_vars(pat_nd, bound):
    k = al_at(pat_nd, 0)
    if al_eq(k, sym("atom")):
        if al_truthy(xaf_is_sym_node(pat_nd)):
            low = al_at(pat_nd, 2)
            if (al_equal(low, "_") or
                al_equal(low, "nil") or
                ((al_len(low) > 0) and al_num_eq(al_at(low, 0), 58))):
                return bound
            else:
                return map_put(bound, low, True)
        else:
            return bound
    elif al_eq(k, sym("quote")):
        return bound
    elif al_eq(k, sym("vec")):
        return xaf_bind_pat_vars_items(al_at(pat_nd, 1), bound)
    elif al_eq(k, sym("dot")):
        return xaf_bind_pat_vars(xaf_item_node(al_at(pat_nd, 2)), xaf_bind_pat_vars_items(al_at(pat_nd, 1), bound))
    elif al_eq(k, sym("list")):
        items = al_at(pat_nd, 1)
        if (items is None):
            return bound
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if al_equal(hn, "quote"):
                return bound
            elif (al_equal(hn, ":") and pairp(tail(items))):
                return xaf_bind_pat_vars(xaf_item_node(head(tail(items))), bound)
            elif al_equal(hn, "record"):
                return xaf_t18_bind_rec_pat_vars(tail(items), bound)
            else:
                return xaf_bind_pat_vars_items(tail(items), bound)
    else:
        return bound

# Scope definition & macro harvesting for Tier 1 and Tier 2
# Extract the type or field name from either a plain symbol or parameterized `(Name T...)` header.
def xaf_type_hdr_name(nd):
    if al_truthy(xaf_is_sym_node(nd)):
        return al_at(nd, 2)
    elif (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
        return xaf_sym_low(xaf_item_node(head(al_at(nd, 1))))
    else:
        return None

# Resolve one generic header element to its type variable: bare `a` or constrained `(a Ord Show)`.
# Returns nil for `!`-prefixed effect variables and anything that is not a type variable.
# local
def xaf_tparam_name(pn):
    snd = (pn if al_truthy(xaf_is_sym_node(pn)) else ((lambda h: (h if al_truthy(xaf_is_sym_node(h)) else None))(xaf_item_node(head(al_at(pn, 1)))) if (al_eq(al_at(pn, 0), sym("list")) and pairp(al_at(pn, 1))) else None))
    if (snd is None):
        return None
    else:
        s = al_at(snd, 2)
        if ((al_len(s) > 0) and (not al_num_eq(al_at(s, 0), 33))):
            return s
        else:
            return None

# Collect value type parameter names from a header list, stopping at `:where` and skipping `!`-prefixed effect variables.
def xaf_bind_tparams_map(pitems, bmap):
    if ((pitems is None) or al_equal(xaf_sym_low(xaf_item_node(head(pitems))), ":where")):
        return bmap
    else:
        nm = xaf_tparam_name(xaf_item_node(head(pitems)))
        if (nm is None):
            return xaf_bind_tparams_map(tail(pitems), bmap)
        else:
            return xaf_bind_tparams_map(tail(pitems), map_put(bmap, nm, True))

# Collect generic value type parameter names from a parameterized `def`/`struct`/`data` header (excluding `!e` effect vars).
def xaf_type_hdr_tparams(nd):
    if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1)) and pairp(tail(al_at(nd, 1)))):
        return xaf_bind_tparams_map(tail(al_at(nd, 1)), {})
    else:
        return {}

# Recognize built-in, `!Type`, singleton, compound, or type-parameter annotations in struct field specs.
def xaf_is_builtin_type_node_p(nd, tparams):
    if al_eq(al_at(nd, 0), sym("list")):
        return True
    elif al_truthy(xaf_is_singleton_type_p(nd)):
        return True
    elif al_truthy(xaf_is_sym_node(nd)):
        s = al_at(nd, 2)
        return (
            al_bool((s in tparams)) or
            (
                (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 33))) or
                (
                    al_equal(s, "int") or
                    (
                        al_equal(s, "i64") or
                        (
                            al_equal(s, "f64") or
                            (
                                al_equal(s, "num") or
                                (
                                    al_equal(s, "number") or
                                    (
                                        al_equal(s, "str") or
                                        (
                                            al_equal(s, "string") or
                                            (
                                                al_equal(s, "bool") or
                                                (
                                                    al_equal(s, "any") or
                                                    (
                                                        al_equal(s, "list") or
                                                        (
                                                            al_equal(s, "vec") or
                                                            (
                                                                al_equal(s, "pvec") or
                                                                (
                                                                    al_equal(s, "map") or
                                                                    (
                                                                        al_equal(s, "pair") or
                                                                        (
                                                                            al_equal(s, "tuple") or
                                                                            (
                                                                                al_equal(s, "future") or
                                                                                (
                                                                                    al_equal(s, "f64-vec") or
                                                                                    (
                                                                                        al_equal(s, "i64-vec") or
                                                                                        (
                                                                                            al_equal(s, "f32-vec") or
                                                                                            (
                                                                                                al_equal(s, "i32-vec") or
                                                                                                (
                                                                                                    al_equal(s, "u8-vec") or
                                                                                                    (
                                                                                                        al_equal(s, "bytes") or
                                                                                                        (
                                                                                                            al_equal(s, "chan") or
                                                                                                            (al_equal(s, "pid") or (al_equal(s, "symbol") or (al_equal(s, "sym") or al_equal(s, "fn"))))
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
    else:
        return None

# Register generated `struct-field` accessor and `struct-with-field` updater names in topdefs.
def xaf_add_struct_field(sname, fn, topdefs):
    if (fn is None):
        return topdefs
    else:
        return map_put(map_put(topdefs, (sname + "-" + fn), True), (sname + "-with-" + fn), True)

# Register field accessors/updaters for every field spec in a `struct` definition.
def xaf_add_struct_topdefs(sname, fields, topdefs):
    if (fields is None):
        return topdefs
    else:
        fnd = xaf_item_node(head(fields))
        fn = xaf_type_hdr_name(fnd)
        return xaf_add_struct_topdefs(sname, tail(fields), xaf_add_struct_field(sname, fn, topdefs))

# Register constructor, predicate, and field helpers generated by a `struct`/`defstruct` form.
def xaf_add_struct_form_defs(sn, hdr_nd, r2, topdefs):
    t1 = map_put(map_put(map_put(topdefs, sn, True), ("make-" + sn), True), (sn + "-p"), True)
    if (r2 is None):
        return t1
    elif ((tail(r2) is None) and al_eq(al_at(xaf_item_node(head(r2)), 0), sym("list"))):
        f0its = al_at(xaf_item_node(head(r2)), 1)
        if (f0its is None):
            return t1
        elif al_eq(al_at(xaf_item_node(head(f0its)), 0), sym("list")):
            return xaf_add_struct_topdefs(sn, f0its, t1)
        elif (not al_num_eq(xaf_list_len(f0its), 2)):
            return xaf_add_struct_topdefs(sn, f0its, t1)
        else:
            tparams = xaf_type_hdr_tparams(hdr_nd)
            a0 = xaf_sym_low(xaf_item_node(head(f0its)))
            b_nd = xaf_item_node(head(tail(f0its)))
            t2 = xaf_add_struct_field(sn, a0, t1)
            if al_truthy(xaf_is_builtin_type_node_p(b_nd, tparams)):
                return t2
            else:
                return xaf_add_struct_field(sn, xaf_sym_low(b_nd), t2)
    else:
        return xaf_add_struct_topdefs(sn, r2, t1)

# Register field accessor names generated for an ADT variant's payload fields.
def xaf_add_data_var_fields(vname, fspecs, topdefs):
    if (fspecs is None):
        return topdefs
    else:
        fnd = xaf_item_node(head(fspecs))
        fn = xaf_type_hdr_name(fnd)
        return xaf_add_data_var_fields(vname, tail(fspecs), (topdefs if (fn is None) else map_put(topdefs, (vname + "-" + fn), True)))

# Register constructors, predicates, and field accessors for every variant of a `data` definition.
def xaf_add_data_topdefs(vars, topdefs):
    if (vars is None):
        return topdefs
    else:
        vnd = xaf_item_node(head(vars))
        vn = xaf_type_hdr_name(vnd)
        if (vn is None):
            return xaf_add_data_topdefs(tail(vars), topdefs)
        else:
            t1 = map_put(map_put(topdefs, vn, True), (vn + "-p"), True)
            t2 = (
                xaf_add_data_var_fields(vn, tail(al_at(vnd, 1)), t1)
                if (al_eq(al_at(vnd, 0), sym("list")) and pairp(tail(al_at(vnd, 1))))
                else t1
            )
            return xaf_add_data_topdefs(tail(vars), t2)

# Harvest all top-level/module value definitions and macro occurrence counts for shadowing checks.
def xaf_collect_scope_defs(items, topdefs, mcnts):
    if (items is None):
        return (topdefs, mcnts)
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "defmacro") and pairp(tail(xs))):
                mn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                if (mn is None):
                    return xaf_collect_scope_defs(tail(items), topdefs, mcnts)
                else:
                    return xaf_collect_scope_defs(tail(items), topdefs, map_put(mcnts, mn, al_wrap((al_map_get_or(mcnts, mn, 0) + 1))))
            elif (al_truthy(xaf_defun_head_p(hn)) and pairp(tail(xs))):
                fn = xaf_type_hdr_name(xaf_item_node(head(tail(xs))))
                return xaf_collect_scope_defs(tail(items), (topdefs if (fn is None) else map_put(topdefs, fn, True)), mcnts)
            elif (al_equal(hn, "defvar") and pairp(tail(xs))):
                fn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                return xaf_collect_scope_defs(tail(items), (topdefs if (fn is None) else map_put(topdefs, fn, True)), mcnts)
            elif ((al_equal(hn, "struct") or al_equal(hn, "defstruct")) and pairp(tail(xs))):
                hdr_nd = xaf_item_node(head(tail(xs)))
                sn = xaf_type_hdr_name(hdr_nd)
                t2 = (topdefs if (sn is None) else xaf_add_struct_form_defs(sn, hdr_nd, tail(tail(xs)), topdefs))
                return xaf_collect_scope_defs(tail(items), t2, mcnts)
            elif (al_equal(hn, "newtype") and pairp(tail(xs))):
                sn = xaf_type_hdr_name(xaf_item_node(head(tail(xs))))
                t2 = (topdefs if (sn is None) else xaf_t21a_add_newtype_defs(sn, tail(tail(xs)), topdefs))
                return xaf_collect_scope_defs(tail(items), t2, mcnts)
            elif (al_equal(hn, "data") and pairp(tail(xs))):
                dn = xaf_type_hdr_name(xaf_item_node(head(tail(xs))))
                t1 = (topdefs if (dn is None) else map_put(map_put(topdefs, dn, True), (dn + "-p"), True))
                t2 = xaf_add_data_topdefs(tail(tail(xs)), t1)
                return xaf_collect_scope_defs(tail(items), t2, mcnts)
            elif (al_equal(hn, "type") and pairp(tail(xs))):
                tn = xaf_type_hdr_name(xaf_item_node(head(tail(xs))))
                return xaf_collect_scope_defs(tail(items), (topdefs if (tn is None) else map_put(topdefs, tn, True)), mcnts)
            else:
                return xaf_collect_scope_defs(tail(items), topdefs, mcnts)
        else:
            return xaf_collect_scope_defs(tail(items), topdefs, mcnts)

# Insert a list of string keys into a HAMT map with value `t`.
def xaf_put_str_list(ks: XafStrlist, m: XafStrset) -> XafStrset:
    if (ks is None):
        return m
    else:
        return xaf_put_str_list(tail(ks), map_put(m, head(ks), True))

# Return the canonical list of macro names exported by standard `lib/macros.aln`.
def xaf_macros_exports_list() -> XafStrlist:
    return [
        "when",
        "unless",
        "if-let",
        "when-let",
        "->",
        "doto",
        "let-ok",
        "cond-let",
        "some->",
        "as->",
        "cond->",
        "and-let*",
        "let-result",
        "let-some",
        "do-with"
    ]

# Validate a module alias or `:only` symbol name (non-keyword, non-cap, unqualified).
def xaf_valid_alias_sym_p(low):
    return (
        al_bool((not (low is None))) and
        (
            al_bool((al_len(low) > 0)) and
            (
                al_bool((not al_num_eq(al_at(low, 0), 58))) and
                (al_bool((not al_num_eq(al_at(low, 0), 33))) and al_bool((bytes_find_byte(low, 0, 47) < 0)))
            )
        )
    )

# Parse the symbol list following `:only` in an `(import ...)` form.
def xaf_parse_only_syms(items, acc, ks):
    if (items is None):
        return (True, acc, reverse(ks))
    else:
        s = xaf_sym_low(xaf_item_node(head(items)))
        if ((not (s is None)) and al_truthy(xaf_valid_alias_sym_p(s))):
            return xaf_parse_only_syms(tail(items), map_put(acc, s, True), cons(s, ks))
        else:
            return (None, None, None)

# Parse `:as` and `:only` options on an `(import ...)` form, failing closed on unknown options.
def xaf_parse_macros_imp_opts(opts, alias, onlymap, onlykeys, has_only):
    if (opts is None):
        return (True, alias, onlymap, onlykeys, has_only)
    else:
        kw = xaf_sym_low(xaf_item_node(head(opts)))
        if al_equal(kw, ":as"):
            if ((not (alias is None)) or (tail(opts) is None)):
                return (None, None, None, None, None)
            else:
                al = xaf_sym_low(xaf_item_node(head(tail(opts))))
                if (not al_truthy(xaf_valid_alias_sym_p(al))):
                    return (None, None, None, None, None)
                else:
                    return xaf_parse_macros_imp_opts(tail(tail(opts)), al, onlymap, onlykeys, has_only)
        elif al_equal(kw, ":only"):
            if (al_truthy(has_only) or (tail(opts) is None)):
                return (None, None, None, None, None)
            else:
                ond = xaf_item_node(head(tail(opts)))
                if (not al_eq(al_at(ond, 0), sym("list"))):
                    return (None, None, None, None, None)
                else:
                    ok, om, oks = xaf_parse_only_syms(al_at(ond, 1), {}, None)
                    if (ok is None):
                        return (None, None, None, None, None)
                    else:
                        return xaf_parse_macros_imp_opts(tail(tail(opts)), alias, om, oks, True)
        else:
            return (None, None, None, None, None)

# Extract the `:as` alias symbol from an import option list, if present.
def xaf_find_imp_alias(opts):
    if (opts is None):
        return None
    else:
        kw = xaf_sym_low(xaf_item_node(head(opts)))
        if (al_equal(kw, ":as") and pairp(tail(opts))):
            return xaf_sym_low(xaf_item_node(head(tail(opts))))
        else:
            return xaf_find_imp_alias(tail(opts))

# Detect module alias collisions across imports so Tier 1 folding never emits an ambiguous prefix.
def xaf_collect_alias_conflicts(items, mmods, amap):
    if (items is None):
        return amap
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if (al_equal(hn, "import") and pairp(tail(xs))):
                modn = xaf_sym_low(xaf_item_node(head(tail(xs))))
                if (modn is None):
                    return xaf_collect_alias_conflicts(tail(items), mmods, amap)
                else:
                    al0 = xaf_find_imp_alias(tail(tail(xs)))
                    al = (modn if (al0 is None) else al0)
                    prev = amap.get(al)
                    val = ("__conflict__" if ((al in mmods) and (not al_equal(al, modn))) else ("__conflict__" if ((not (prev is None)) and (not al_equal(prev, modn))) else modn))
                    return xaf_collect_alias_conflicts(tail(items), mmods, map_put(amap, al, val))
            else:
                return xaf_collect_alias_conflicts(tail(items), mmods, amap)
        else:
            return xaf_collect_alias_conflicts(tail(items), mmods, amap)

# Activate a Tier 1 macro (`when`/`unless`/`when-let`/`if-let`) in the fold table unless shadowed or filtered.
def xaf_t1_put_if_allowed(t1_map: XafStrmap, cname: str, pfx: str, onlymap, has_only, imp_syms: XafStrset, alias) -> XafStrmap:
    if ((cname in t1_map) or
        ((alias is None) and (cname in imp_syms)) or
        (al_truthy(has_only) and (onlymap.get(cname) is None))):
        return t1_map
    else:
        return map_put(t1_map, cname, (pfx + cname))

# Update the fold context in source order upon encountering an `(import ...)` form.
def xaf_apply_import_to_fctx(nd, fctx, mmods, mod_exports, aconf):
    if ((fctx is None) or (not al_eq(al_at(nd, 0), sym("list")))):
        return fctx
    else:
        xs = al_at(nd, 1)
        if ((xs is None) or
            (tail(xs) is None) or
            (not al_equal(xaf_sym_low(xaf_item_node(head(xs))), "import"))):
            return fctx
        else:
            t1_map = al_at(fctx, 0)
            t2_list = al_at(fctx, 1)
            topdefs = al_at(fctx, 2)
            mcnts = al_at(fctx, 3)
            mod_locals = al_at(fctx, 4)
            imp_syms = al_at(fctx, 5)
            imp_aliases = al_at(fctx, 6)
            has_opaque = al_at(fctx, 7)
            file_topdefs = al_at(fctx, 8)
            modn = xaf_sym_low(xaf_item_node(head(tail(xs))))
            if (modn is None):
                return [t1_map, t2_list, topdefs, mcnts, mod_locals, imp_syms, imp_aliases, True, file_topdefs]
            else:
                ok, alias, onlymap, onlykeys, has_only = xaf_parse_macros_imp_opts(tail(tail(xs)), None, None, None, None)
                if (ok is None):
                    al0 = xaf_find_imp_alias(tail(tail(xs)))
                    aliases2 = (imp_aliases if (al0 is None) else map_put(imp_aliases, al0, True))
                    return [t1_map, t2_list, topdefs, mcnts, mod_locals, imp_syms, aliases2, True, file_topdefs]
                else:
                    aliases2 = (imp_aliases if (alias is None) else map_put(imp_aliases, alias, True))
                    is_local_mod = al_bool((modn in mod_exports))
                    is_std_macros = (
                        al_equal(modn, "macros") and
                        (al_bool((not ("macros" in mmods))) and al_bool((not al_truthy(is_local_mod))))
                    )
                    t1_new = (
                        (
                            lambda pfx:
                                (
                                    lambda m1:
                                        (
                                            lambda m2:
                                                (
                                                    lambda m3:
                                                        (lambda m4: m4)(xaf_t1_put_if_allowed(m3, "if-let", pfx, onlymap, has_only, imp_syms, alias))
                                                )(xaf_t1_put_if_allowed(m2, "when-let", pfx, onlymap, has_only, imp_syms, alias))
                                        )(xaf_t1_put_if_allowed(m1, "unless", pfx, onlymap, has_only, imp_syms, alias))
                                )(xaf_t1_put_if_allowed(t1_map, "when", pfx, onlymap, has_only, imp_syms, alias))
                        )(("" if (alias is None) else (alias + "/")))
                        if (al_truthy(is_std_macros) and ((alias is None) or al_equal(aconf.get(alias), "macros")))
                        else t1_map
                    )
                    if (not (alias is None)):
                        return [t1_new, t2_list, topdefs, mcnts, mod_locals, imp_syms, aliases2, has_opaque, file_topdefs]
                    elif al_truthy(has_only):
                        return [
                            t1_new,
                            t2_list,
                            topdefs,
                            mcnts,
                            mod_locals,
                            xaf_put_str_list(onlykeys, imp_syms),
                            aliases2,
                            has_opaque,
                            file_topdefs
                        ]
                    elif al_truthy(is_local_mod):
                        return [
                            t1_new,
                            t2_list,
                            topdefs,
                            mcnts,
                            mod_locals,
                            xaf_put_str_list(mod_exports.get(modn), imp_syms),
                            aliases2,
                            has_opaque,
                            file_topdefs
                        ]
                    elif al_truthy(is_std_macros):
                        return [
                            t1_new,
                            t2_list,
                            topdefs,
                            mcnts,
                            mod_locals,
                            xaf_put_str_list(xaf_macros_exports_list(), imp_syms),
                            aliases2,
                            has_opaque,
                            file_topdefs
                        ]
                    else:
                        return [t1_new, t2_list, topdefs, mcnts, mod_locals, imp_syms, aliases2, True, file_topdefs]

# Check whether a head symbol matches any currently active Tier 1 macro name (bare or aliased).
def xaf_t1_uses_name_p(t1_map: XafStrmap, nm: str) -> bool:
    return (
        al_equal(t1_map.get("when"), nm) or
        (
            al_equal(t1_map.get("unless"), nm) or
            (al_equal(t1_map.get("when-let"), nm) or al_equal(t1_map.get("if-let"), nm))
        )
    )

# Test whether a list head is an active Tier 1 macro in the current lexical scope.
def xaf_is_t1_active_head_p(hn, bound):
    fctx = bound.get("__xaf_fold_ctx__")
    if ((fctx is None) or (hn is None)):
        return None
    else:
        return xaf_t1_uses_name_p(al_at(fctx, 0), hn)

# Resolve the emitted name for a Tier 1 macro if imported and unshadowed in the current scope.
def xaf_t1_target(cname, bound, fctx):
    target = (al_at(fctx, 0)).get(cname)
    if (target is None):
        return None
    elif al_truthy(xaf_core_unshadowed_p(target, bound, fctx)):
        return target
    else:
        return None

# Tier 2 harvesting: validate pure quasiquote template macros
# Check string membership in a list (used for gensym scope tracking).
def xaf_list_mem_str(xs: XafStrlist, s: str) -> bool:
    return xaf_any_p(xs, (lambda x: al_equal(x, s)))

# Reject special forms, contracts, and proof directives as Tier 2 foldable macro names.
def xaf_t2_reserved_name_p(nm):
    return al_or(
        xaf_thread_bad_head_p(nm),
        lambda: (
            al_equal(nm, "requires") or
            (
                al_equal(nm, "ensures") or
                (
                    al_equal(nm, "decreases") or
                    (
                        al_equal(nm, "invariant") or
                        (
                            al_equal(nm, "law") or
                            (
                                al_equal(nm, "bidi-law") or
                                (al_equal(nm, "verify-theorem") or (al_equal(nm, "nil") or al_equal(nm, "t")))
                            )
                        )
                    )
                )
            )
        )
    )

# Validate a Tier 2 macro's parameter list (unique plain binders, no `&rest` or `#` suffix).
def xaf_t2_parse_params(pitems, seen, acc):
    if (pitems is None):
        if (acc is None):
            return (None, None, None)
        else:
            return (True, reverse(acc), seen)
    else:
        pnd = xaf_item_node(head(pitems))
        if (not al_truthy(xaf_is_sym_node(pnd))):
            return (None, None, None)
        else:
            low = al_at(pnd, 2)
            if ((not al_truthy(xaf_valid_macro_binder_p(low))) or
                al_truthy(xaf_has_trailing_hash_p(low)) or
                (low in seen)):
                return (None, None, None)
            else:
                return xaf_t2_parse_params(tail(pitems), map_put(seen, low, True), cons(low, acc))

# Check that all items inside a quoted list literal in a template contain no unquotes or `#` symbols.
def xaf_t2_quote_literal_ok_items(items: list[list[Any]]) -> bool:
    return xaf_all_p(items, (lambda it: xaf_t2_quote_literal_ok_p(xaf_item_node(it))))

# Verify a quoted datum inside a Tier 2 template is a pure constant without unquotes or gensym suffixes.
def xaf_t2_quote_literal_ok_p(nd):
    k = al_at(nd, 0)
    if al_eq(k, sym("atom")):
        return al_bool((not al_truthy(xaf_has_trailing_hash_node_p(nd))))
    elif al_eq(k, sym("quote")):
        return (
            xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(nd, 2)))
            if al_equal(al_at(nd, 1), "'")
            else None
        )
    elif al_eq(k, sym("list")):
        return (
            (
                (xaf_t2_quote_literal_ok_items(al_at(nd, 1)) if (xaf_unq_inner(nd) is None) else None)
                if (not al_truthy(xaf_is_any_qq_p(nd)))
                else None
            )
            if (not al_truthy(xaf_is_unq_splice_p(nd)))
            else None
        )
    else:
        return None

# Validate `let`/`let*` bindings in a Tier 2 template, tracking in-scope auto-gensyms and module safety.
def xaf_t2_validate_let_bnds(bitems, pset, gs_scope, seq_p, used, seen_lhs, new_gs, fctx):
    if (bitems is None):
        return (True, used, (gs_scope if al_truthy(seq_p) else xaf_append(new_gs, gs_scope)))
    else:
        bnd = xaf_item_node(head(bitems))
        if ((not al_eq(al_at(bnd, 0), sym("list"))) or (not al_num_eq(xaf_list_len(al_at(bnd, 1)), 2))):
            return (None, None, None)
        else:
            lhs = xaf_item_node(head(al_at(bnd, 1)))
            rhs = xaf_item_node(head(tail(al_at(bnd, 1))))
            ok1, u1 = xaf_t2_validate_tmpl(rhs, pset, gs_scope, used, fctx)
            if (ok1 is None):
                return (None, None, None)
            elif al_truthy(xaf_is_gs_node_p(lhs)):
                gs = al_at(lhs, 2)
                if (al_truthy(xaf_list_mem_str(gs_scope, gs)) or al_truthy(xaf_list_mem_str(seen_lhs, gs))):
                    return (None, None, None)
                else:
                    return xaf_t2_validate_let_bnds(tail(bitems), pset, (cons(gs, gs_scope) if al_truthy(seq_p) else gs_scope), seq_p, u1, cons(gs, seen_lhs), cons(gs, new_gs), fctx)
            else:
                ok2, u2 = xaf_t2_validate_binder_node(lhs, pset, gs_scope, u1, fctx)
                if (ok2 is None):
                    return (None, None, None)
                else:
                    return xaf_t2_validate_let_bnds(tail(bitems), pset, gs_scope, seq_p, u2, seen_lhs, new_gs, fctx)

# Verify that a list of CST items inside a Tier-2 static type position is static and module-safe.
def xaf_t2_static_type_items_ok_p(items, fctx):
    if (items is None):
        return True
    elif al_truthy(xaf_t2_static_type_ok_p(xaf_item_node(head(items)), fctx)):
        return xaf_t2_static_type_items_ok_p(tail(items), fctx)
    else:
        return None

# Verify that a Tier-2 template static type CST node (lambda return type or typed binder annotation)
# is purely static (allowing singleton `'sym` types, rejecting `,`, `,@`, `` ` ``, or `x#`) and module-safe.
def xaf_t2_static_type_ok_p(nd, fctx):
    if (not (xaf_unq_inner(nd) is None)):
        return None
    elif al_truthy(xaf_is_unq_splice_p(nd)):
        return None
    elif al_truthy(xaf_is_any_qq_p(nd)):
        return None
    elif al_truthy(xaf_has_trailing_hash_node_p(nd)):
        return None
    elif al_eq(al_at(nd, 0), sym("quote")):
        return (
            (
                lambda inner:
                    (
                        al_bool((not al_truthy(xaf_has_trailing_hash_node_p(inner))))
                        if al_truthy(xaf_is_sym_node(inner))
                        else None
                    )
            )(xaf_item_node(al_at(nd, 2)))
            if al_equal(al_at(nd, 1), "'")
            else None
        )
    elif al_eq(al_at(nd, 0), sym("atom")):
        if al_truthy(xaf_is_sym_node(nd)):
            return al_bool((not al_truthy(xaf_tmpl_sym_mod_unsafe_p(al_at(nd, 2), fctx))))
        else:
            return True
    elif al_eq(al_at(nd, 0), sym("list")):
        if al_equal(xaf_list_head_low(nd), "quote"):
            xs = al_at(nd, 1)
            return (
                (
                    (
                        lambda inner:
                            (
                                al_bool((not al_truthy(xaf_has_trailing_hash_node_p(inner))))
                                if al_truthy(xaf_is_sym_node(inner))
                                else None
                            )
                    )(xaf_item_node(head(tail(xs))))
                    if (tail(tail(xs)) is None)
                    else None
                )
                if pairp(tail(xs))
                else None
            )
        else:
            return xaf_t2_static_type_items_ok_p(al_at(nd, 1), fctx)
    elif al_eq(al_at(nd, 0), sym("vec")):
        return xaf_t2_static_type_items_ok_p(al_at(nd, 1), fctx)
    elif al_eq(al_at(nd, 0), sym("dot")):
        return (
            xaf_t2_static_type_ok_p(xaf_item_node(al_at(nd, 2)), fctx)
            if al_truthy(xaf_t2_static_type_items_ok_p(al_at(nd, 1), fctx))
            else None
        )
    else:
        return None

# Validate a non-gensym, non-&rest Tier-2 binder (unquoted param, plain sym, or typed `(var Type)` with static type).
# local
def xaf_t2_validate_binder_node(nd, pset, gs_scope, used, fctx):
    if (not (xaf_unq_inner(nd) is None)):
        return xaf_t2_validate_tmpl(nd, pset, gs_scope, used, fctx)
    elif al_truthy(xaf_is_sym_node(nd)):
        bnm = al_at(nd, 2)
        if (al_truthy(xaf_valid_macro_binder_p(bnm)) and
            (not al_truthy(xaf_has_trailing_hash_p(bnm))) and
            (not al_truthy(xaf_binder_mod_unsafe_p(bnm, fctx))) and
            (not al_truthy(xaf_tmpl_sym_mod_unsafe_p(bnm, fctx)))):
            return (True, used)
        else:
            return (None, None)
    elif (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1)) and pairp(tail(al_at(nd, 1)))):
        v0 = xaf_item_node(head(al_at(nd, 1)))
        if (not al_truthy(xaf_is_sym_node(v0))):
            return (None, None)
        else:
            bnm = al_at(v0, 2)
            if (al_truthy(xaf_valid_macro_binder_p(bnm)) and
                (not al_truthy(xaf_has_trailing_hash_p(bnm))) and
                (not al_truthy(xaf_binder_mod_unsafe_p(bnm, fctx))) and
                (not al_truthy(xaf_tmpl_sym_mod_unsafe_p(bnm, fctx))) and
                al_truthy(xaf_t2_static_type_items_ok_p(tail(al_at(nd, 1)), fctx))):
                return (True, used)
            else:
                return (None, None)
    else:
        return (None, None)

# Validate `lambda`/`bind` parameter lists in a Tier 2 template for unique gensyms, static typed binders, and trailing `&rest`.
def xaf_t2_validate_sym_binders(vitems, pset, gs_scope, used, seen_lhs, new_gs, fctx, allow_rest):
    if (vitems is None):
        return (True, used, xaf_append(new_gs, gs_scope))
    else:
        vnd = xaf_item_node(head(vitems))
        if (al_truthy(xaf_is_sym_node(vnd)) and al_equal(al_at(vnd, 2), "&rest")):
            if (al_truthy(allow_rest) and pairp(tail(vitems)) and (tail(tail(vitems)) is None)):
                return xaf_t2_validate_sym_binders(tail(vitems), pset, gs_scope, used, seen_lhs, new_gs, fctx, None)
            else:
                return (None, None, None)
        elif al_truthy(xaf_is_gs_node_p(vnd)):
            gs = al_at(vnd, 2)
            if (al_truthy(xaf_list_mem_str(gs_scope, gs)) or al_truthy(xaf_list_mem_str(seen_lhs, gs))):
                return (None, None, None)
            else:
                return xaf_t2_validate_sym_binders(tail(vitems), pset, gs_scope, used, cons(gs, seen_lhs), cons(gs, new_gs), fctx, allow_rest)
        else:
            ok1, u1 = xaf_t2_validate_binder_node(vnd, pset, gs_scope, used, fctx)
            if (ok1 is None):
                return (None, None, None)
            else:
                return xaf_t2_validate_sym_binders(tail(vitems), pset, gs_scope, u1, seen_lhs, new_gs, fctx, allow_rest)

# Validate `case` clauses in a Tier 2 template, allowing constant tags or unquoted parameter tags.
def xaf_t2_validate_case_cls(cls, pset, gs_scope, used, fctx):
    if (cls is None):
        return (True, used)
    else:
        cnd = xaf_item_node(head(cls))
        if ((not al_eq(al_at(cnd, 0), sym("list"))) or (al_at(cnd, 1) is None)):
            return (None, None)
        else:
            tag = xaf_item_node(head(al_at(cnd, 1)))
            body = tail(al_at(cnd, 1))
            if (not (xaf_unq_inner(tag) is None)):
                okt, ut = xaf_t2_validate_tmpl(tag, pset, gs_scope, used, fctx)
                if (okt is None):
                    return (None, None)
                else:
                    okb, ub = xaf_t2_validate_items(body, pset, gs_scope, ut, fctx)
                    if (okb is None):
                        return (None, None)
                    else:
                        return xaf_t2_validate_case_cls(tail(cls), pset, gs_scope, ub, fctx)
            elif (not al_truthy(xaf_t2_quote_literal_ok_p(tag))):
                return (None, None)
            else:
                okb, ub = xaf_t2_validate_items(body, pset, gs_scope, used, fctx)
                if (okb is None):
                    return (None, None)
                else:
                    return xaf_t2_validate_case_cls(tail(cls), pset, gs_scope, ub, fctx)

# Validate `match`/`recv-match` clauses in a Tier 2 template, checking pattern binder safety.
def xaf_t2_validate_match_cls(cls, pset, gs_scope, used, fctx, is_recv):
    if (cls is None):
        return (True, used)
    else:
        cnd = xaf_item_node(head(cls))
        if ((not al_eq(al_at(cnd, 0), sym("list"))) or
            (al_at(cnd, 1) is None) or
            (tail(al_at(cnd, 1)) is None)):
            return (None, None)
        else:
            pat = xaf_item_node(head(al_at(cnd, 1)))
            rest = tail(al_at(cnd, 1))
            is_after = (
                (
                    al_eq(al_at(pat, 0), sym("list")) and
                    (pairp(al_at(pat, 1)) and al_equal(xaf_sym_low(xaf_item_node(head(al_at(pat, 1)))), ":after"))
                )
                if al_truthy(is_recv)
                else None
            )
            if ((not al_truthy(is_after)) and (not al_truthy(xaf_pat_binders_mod_ok_p(pat, fctx)))):
                return (None, None)
            else:
                okp, up = xaf_t2_validate_tmpl(pat, pset, gs_scope, used, fctx)
                if (okp is None):
                    return (None, None)
                else:
                    okb, ub = xaf_t2_validate_items(rest, pset, gs_scope, up, fctx)
                    if (okb is None):
                        return (None, None)
                    else:
                        return xaf_t2_validate_match_cls(tail(cls), pset, gs_scope, ub, fctx, is_recv)

# Validate every item in a Tier 2 template list and accumulate which macro parameters are referenced.
def xaf_t2_validate_items(items, pset, gs_scope, used, fctx):
    if (items is None):
        return (True, used)
    else:
        ok1, u1 = xaf_t2_validate_tmpl(xaf_item_node(head(items)), pset, gs_scope, used, fctx)
        if (ok1 is None):
            return (None, None)
        else:
            return xaf_t2_validate_items(tail(items), pset, gs_scope, u1, fctx)

# Certify that a quasiquoted `defmacro` body is a pure, hygienic Tier 2 template safe for anti-unification.
def xaf_t2_validate_tmpl(nd, pset, gs_scope, used, fctx):
    if (al_truthy(xaf_is_unq_splice_p(nd)) or al_truthy(xaf_is_any_qq_p(nd))):
        return (None, None)
    elif (not (xaf_unq_inner(nd) is None)):
        u = xaf_unq_inner(nd)
        if (al_truthy(xaf_is_sym_node(u)) and (al_at(u, 2) in pset)):
            return (True, map_put(used, al_at(u, 2), True))
        else:
            return (None, None)
    else:
        k = al_at(nd, 0)
        if al_eq(k, sym("atom")):
            if al_truthy(xaf_is_gs_node_p(nd)):
                if al_truthy(xaf_list_mem_str(gs_scope, al_at(nd, 2))):
                    return (True, used)
                else:
                    return (None, None)
            elif al_truthy(xaf_has_trailing_hash_node_p(nd)):
                return (None, None)
            elif (al_truthy(xaf_is_sym_node(nd)) and al_truthy(xaf_tmpl_sym_mod_unsafe_p(al_at(nd, 2), fctx))):
                return (None, None)
            else:
                return (True, used)
        elif al_eq(k, sym("quote")):
            if (al_equal(al_at(nd, 1), "'") and
                al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(nd, 2))))):
                return (True, used)
            else:
                return (None, None)
        elif al_eq(k, sym("list")):
            items = al_at(nd, 1)
            if (items is None):
                return (True, used)
            else:
                hd = xaf_item_node(head(items))
                hn = xaf_sym_low(hd)
                if al_equal(hn, "quote"):
                    if (al_num_eq(xaf_list_len(items), 2) and
                        al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(head(tail(items)))))):
                        return (True, used)
                    else:
                        return (None, None)
                elif ((al_equal(hn, "let") or
                        al_equal(hn, "let*") or
                        (al_equal(hn, "par-let") and
                            (xaf_list_len(items) >= 3) and
                            al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list")) and
                            al_truthy(xaf_all_bnds_valid_p(al_at(xaf_item_node(head(tail(items))), 1))))) and
                    (xaf_list_len(items) >= 3) and
                    al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                    okb, ub, gs2 = xaf_t2_validate_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), pset, gs_scope, al_equal(hn, "let*"), used, None, None, fctx)
                    if (okb is None):
                        return (None, None)
                    else:
                        return xaf_t2_validate_items(tail(tail(items)), pset, gs2, ub, fctx)
                elif (al_equal(hn, "lambda") and
                    (xaf_list_len(items) >= 3) and
                    al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                    okp, up, gs2 = xaf_t2_validate_sym_binders(al_at(xaf_item_node(head(tail(items))), 1), pset, gs_scope, used, None, None, fctx, True)
                    if (okp is None):
                        return (None, None)
                    else:
                        lhdr, lbody = xaf_skip_lambda_header(tail(tail(items)))
                        if (not al_truthy(xaf_t2_static_type_items_ok_p(lhdr, fctx))):
                            return (None, None)
                        else:
                            return xaf_t2_validate_items(lbody, pset, gs2, up, fctx)
                elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
                    (xaf_list_len(items) >= 4) and
                    al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                    okpr, upr = xaf_t2_validate_tmpl(xaf_item_node(nth(2, items)), pset, gs_scope, used, fctx)
                    if (okpr is None):
                        return (None, None)
                    else:
                        okv, uv, gs2 = xaf_t2_validate_sym_binders(al_at(xaf_item_node(head(tail(items))), 1), pset, gs_scope, upr, None, None, fctx, None)
                        if (okv is None):
                            return (None, None)
                        else:
                            return xaf_t2_validate_items(tail(tail(tail(items))), pset, gs2, uv, fctx)
                elif (al_equal(hn, "case") and (xaf_list_len(items) >= 2)):
                    okk, uk = xaf_t2_validate_tmpl(xaf_item_node(head(tail(items))), pset, gs_scope, used, fctx)
                    if (okk is None):
                        return (None, None)
                    else:
                        return xaf_t2_validate_case_cls(tail(tail(items)), pset, gs_scope, uk, fctx)
                elif (al_equal(hn, "match") and (xaf_list_len(items) >= 2)):
                    oks, us = xaf_t2_validate_tmpl(xaf_item_node(head(tail(items))), pset, gs_scope, used, fctx)
                    if (oks is None):
                        return (None, None)
                    else:
                        return xaf_t2_validate_match_cls(tail(tail(items)), pset, gs_scope, us, fctx, None)
                elif al_equal(hn, "recv-match"):
                    return xaf_t2_validate_match_cls(tail(items), pset, gs_scope, used, fctx, True)
                else:
                    return xaf_t2_validate_items(items, pset, gs_scope, used, fctx)
        else:
            return (None, None)

# Ensure every declared Tier 2 macro parameter appears at least once in its template.
def xaf_t2_all_params_used_p(params, used):
    if (params is None):
        return True
    elif (head(params) in used):
        return xaf_t2_all_params_used_p(tail(params), used)
    else:
        return None

# Recognize a bare type-variable symbol valid in a parameterized `impl` constraint list
# (plain non-builtin, non-keyword, non-`!`, unqualified identifier).
# local
def xaf_impl_tyvar_sym_p(nd: list[Any]) -> bool:
    return (
        (
            lambda s:
                (
                    al_bool((al_len(s) > 0)) and
                    (
                        al_bool((not al_num_eq(al_at(s, 0), 58))) and
                        (
                            al_bool((not al_num_eq(al_at(s, 0), 33))) and
                            (
                                al_bool((bytes_find_byte(s, 0, 47) < 0)) and
                                al_bool((not al_truthy(xaf_is_builtin_type_name_p(s))))
                            )
                        )
                    )
                )
        )(al_at(nd, 2))
        if al_truthy(xaf_is_sym_node(nd))
        else None
    )

# Recognize a trait name symbol inside a `(tyvar Trait ...)` constraint clause.
# local
def xaf_impl_trait_sym_p(nd: list[Any]) -> bool:
    return (
        (
            lambda s:
                (
                    al_bool((al_len(s) > 0)) and
                    (al_bool((not al_num_eq(al_at(s, 0), 58))) and al_bool((not al_num_eq(al_at(s, 0), 33))))
                )
        )(al_at(nd, 2))
        if al_truthy(xaf_is_sym_node(nd))
        else None
    )

# Check whether one element of an `impl` constraint list is `(tyvar Trait ...)`, a bare tyvar, or an `!e` effect var.
# local
def xaf_impl_cons_elem_p(it: list[Any]) -> bool:
    nd = xaf_item_node(it)
    if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
        xs = al_at(nd, 1)
        return (
            xaf_all_p(tail(xs), (lambda t_it: xaf_impl_trait_sym_p(xaf_item_node(t_it))))
            if al_truthy(xaf_impl_tyvar_sym_p(xaf_item_node(head(xs))))
            else None
        )
    elif al_truthy(xaf_impl_tyvar_sym_p(nd)):
        return True
    elif al_truthy(xaf_is_sym_node(nd)):
        s = al_at(nd, 2)
        return (
            al_bool((al_len(s) > 1)) and
            (al_bool(al_num_eq(al_at(s, 0), 33)) and al_bool((not al_truthy(xaf_cap_sym_p(s)))))
        )
    else:
        return None

# Recognize the leading constraint list `((a Ord) ...)` (or single bare tyvar `(a)`) of a parameterized `impl`,
# distinguishing it from concrete `(Trait Type ...)` headers even when the first body form is a macro call.
# local
def xaf_impl_cons_shape_p(nd: list[Any]) -> bool:
    return (
        (
            (
                lambda xs:
                    (
                        lambda x0:
                            (
                                xaf_all_p(xs, (lambda it: xaf_impl_cons_elem_p(it)))
                                if (al_eq(al_at(x0, 0), sym("list")) or (tail(xs) is None))
                                else None
                            )
                    )(xaf_item_node(head(xs)))
            )(al_at(nd, 1))
            if pairp(al_at(nd, 1))
            else None
        )
        if al_eq(al_at(nd, 0), sym("list"))
        else None
    )

# Split the arguments after `trait` or `impl` into `(values hdr-items member-items)`, keeping
# `:super <arg>` on `trait` and a leading `<constraints> <trait-app>` pair on parameterized `impl` as header.
# local
def xaf_split_trait_impl_hdr(hn: str, args: list[list[Any]]):
    if (args is None):
        return (None, None)
    else:
        a0 = head(args)
        rest = tail(args)
        if (al_equal(hn, "trait") and
            pairp(rest) and
            al_equal(xaf_sym_low(xaf_item_node(head(rest))), ":super") and
            pairp(tail(rest))):
            return ([a0, head(rest), head(tail(rest))], tail(tail(rest)))
        elif (al_equal(hn, "impl") and
            pairp(rest) and
            al_truthy(xaf_t15_pimpl_hdr_p(xaf_item_node(a0), xaf_item_node(head(rest))))):
            return ([a0, head(rest)], tail(rest))
        else:
            return ([a0], rest)

# Name bound by one `trait` or `impl` member: the head of a bodyless method declaration, an associated
# type `(:type Name ...)`, or the defined name of a `def`/`def-`/`defun`/`defun-local` member.
# local
def xaf_trait_impl_member_name(nd):
    if (not (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1)))):
        return None
    else:
        xs = al_at(nd, 1)
        hn = xaf_sym_low(xaf_item_node(head(xs)))
        if (hn is None):
            return None
        elif al_equal(hn, ":type"):
            return xaf_t15_assoc_member_name(nd)
        elif al_truthy(xaf_defun_head_p(hn)):
            if pairp(tail(xs)):
                return xaf_type_hdr_name(xaf_item_node(head(tail(xs))))
            else:
                return None
        else:
            return hn

# Collect the member names declared by every `trait` and defined by every `impl` in top-level and direct
# `(module ...)` bodies (capped at one module level) so folding never emits a call those methods would capture.
# local
def xaf_collect_trait_impl_defs_in(items, acc, in_mod: bool):
    if (items is None):
        return acc
    else:
        nd = xaf_item_node(head(items))
        if (not (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1)))):
            return xaf_collect_trait_impl_defs_in(tail(items), acc, in_mod)
        else:
            xs = al_at(nd, 1)
            hn = xaf_sym_low(xaf_item_node(head(xs)))
            if ((not al_truthy(in_mod)) and al_equal(hn, "module") and pairp(tail(xs))):
                return xaf_collect_trait_impl_defs_in(tail(items), xaf_collect_trait_impl_defs_in(tail(tail(xs)), acc, True), None)
            elif (al_truthy(xaf_trait_impl_head_p(hn)) and pairp(tail(xs))):
                _hdr, members = xaf_split_trait_impl_hdr(hn, tail(xs))
                return xaf_collect_trait_impl_defs_in(tail(items), xaf_collect_member_names(members, acc), in_mod)
            else:
                return xaf_collect_trait_impl_defs_in(tail(items), acc, in_mod)

# Entry point collecting trait/impl member names for fold-shadowing checks.
# local
def xaf_collect_trait_impl_defs(items, acc):
    return xaf_collect_trait_impl_defs_in(items, acc, None)

# Fold one trait/impl body into the shadow set, skipping members that declare no name.
# local
def xaf_collect_member_names(members, acc):
    if (members is None):
        return acc
    else:
        nm = xaf_trait_impl_member_name(xaf_item_node(head(members)))
        return xaf_collect_member_names(tail(members), (acc if (nm is None) else map_put(acc, nm, True)))

# Recognize the `trait` and `impl` declaration heads, whose headers and method declarations
# are never expression sites for rewriting, folding, or discovery.
# local
def xaf_trait_impl_head_p(name):
    return (al_equal(name, "trait") or al_equal(name, "impl"))

# Reject top-level definition forms, quotes, and unquoted heads as Tier 2 template roots.
def xaf_t2_bad_tmpl_head_p(hd):
    return (
        True
        if (not (xaf_unq_inner(hd) is None))
        else al_or(
            xaf_is_unq_splice_p(hd),
            lambda: al_or(
                xaf_is_any_qq_p(hd),
                lambda: al_or(
                    xaf_has_trailing_hash_node_p(hd),
                    lambda: (
                        lambda hn:
                            (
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
                                            else (
                                                True
                                                if al_equal(hn, "defmacro")
                                                else (
                                                    True
                                                    if al_equal(hn, "defvar")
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
                                                                    if al_equal(hn, "module")
                                                                    else (
                                                                        True
                                                                        if al_equal(hn, "import")
                                                                        else (
                                                                            True
                                                                            if al_equal(hn, "export")
                                                                            else (
                                                                                True
                                                                                if al_equal(hn, "extern-c")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(hn, "export-c")
                                                                                    else al_or(
                                                                                        xaf_trait_impl_head_p(hn),
                                                                                        lambda: (
                                                                                            al_equal(hn, "pack-dyn") or
                                                                                            (
                                                                                                al_equal(hn, "quote") or
                                                                                                (al_equal(hn, "quasiquote") or (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")))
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
                    )(xaf_sym_low(hd))
                )
            )
        )
    )

# Harvest unique, unshadowed pure quasiquote `defmacro` definitions in a scope as Tier 2 fold specs.
def xaf_collect_t2_macros(items, topdefs, mcnts, fctx0, acc):
    if (items is None):
        return reverse(acc)
    else:
        nd = xaf_item_node(head(items))
        if (al_eq(al_at(nd, 0), sym("list")) and
            al_num_eq(xaf_list_len(al_at(nd, 1)), 4) and
            al_equal(xaf_list_head_low(nd), "defmacro")):
            xs = al_at(nd, 1)
            mnd = xaf_item_node(head(tail(xs)))
            pnd = xaf_item_node(nth(2, xs))
            bnd = xaf_item_node(nth(3, xs))
            mlow = xaf_sym_low(mnd)
            if ((not (mlow is None)) and
                al_truthy(xaf_valid_macro_binder_p(mlow)) and
                (not al_truthy(xaf_t2_reserved_name_p(mlow))) and
                al_num_eq(mcnts.get(mlow), 1) and
                (topdefs.get(mlow) is None) and
                al_eq(al_at(pnd, 0), sym("list"))):
                okp, params, pset = xaf_t2_parse_params(al_at(pnd, 1), {}, None)
                tmpl = (xaf_qq_inner(bnd) if al_truthy(okp) else None)
                if (al_truthy(okp) and
                    (not (tmpl is None)) and
                    al_eq(al_at(tmpl, 0), sym("list")) and
                    pairp(al_at(tmpl, 1)) and
                    (not al_truthy(xaf_t2_bad_tmpl_head_p(xaf_item_node(head(al_at(tmpl, 1))))))):
                    okt, used = xaf_t2_validate_tmpl(tmpl, pset, None, {}, fctx0)
                    if (al_truthy(okt) and al_truthy(xaf_t2_all_params_used_p(params, used))):
                        return xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, cons([al_at(mnd, 1), mlow, params, tmpl, xaf_disc_tmpl_free_syms(tmpl, {}, None)], acc))
                    else:
                        return xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, acc)
                else:
                    return xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, acc)
            else:
                return xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, acc)
        else:
            return xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, acc)

# Initialize a scope's fold context with harvested definitions, module-local tables, and Tier 2 macro specs.
def xaf_build_fold_ctx_init(items, is_mod, file_topdefs):
    topdefs, mcnts = xaf_collect_scope_defs(items, {}, {})
    mod_locals = (xaf_put_str_list(map_keys(mcnts), topdefs) if al_truthy(is_mod) else None)
    ftd = (topdefs if (file_topdefs is None) else file_topdefs)
    fctx0 = [{}, None, topdefs, mcnts, mod_locals, {}, {}, None, ftd]
    t2_list = xaf_collect_t2_macros(items, topdefs, mcnts, fctx0, None)
    return [{}, t2_list, topdefs, mcnts, mod_locals, {}, {}, None, ftd]

# Tier 1 Folding: when, unless, when-let, if-let
# Check whether a `(progn ...)` branch can be spliced into `when`/`unless`/`when-let` without losing comments.
def xaf_progn_unwrap_ok_p(nd, it, nb, fctx):
    return (
        (
            (
                (
                    (
                        al_bool((not al_truthy(xaf_item_has_cmts_p(head(al_at(nd, 1)))))) and
                        (
                            al_bool((xaf_strip_blank_triv(al_at(nd, 2), None) is None)) and
                            al_bool(al_num_eq(al_len(xaf_item_eol(it)), 0))
                        )
                    )
                    if al_truthy(xaf_core_unshadowed_p("progn", nb, fctx))
                    else None
                )
                if pairp(tail(al_at(nd, 1)))
                else None
            )
            if al_equal(xaf_list_head_low(nd), "progn")
            else None
        )
        if al_eq(al_at(nd, 0), sym("list"))
        else None
    )

# Tier 1 fold: rewrite `(if c body nil)` to `when` and `(if c nil body)` to `unless` with shrinkage/comment checks.
def xaf_try_fold_if_t1(nd, bound):
    fctx = bound.get("__xaf_fold_ctx__")
    if ((fctx is None) or
        (not al_eq(al_at(nd, 0), sym("list"))) or
        (not al_num_eq(xaf_list_len(al_at(nd, 1)), 4))):
        return (None, nd)
    else:
        items = al_at(nd, 1)
        hd_it = head(items)
        c_it = head(tail(items))
        thn_it = nth(2, items)
        els_it = nth(3, items)
        thn_nd = xaf_item_node(thn_it)
        els_nd = xaf_item_node(els_it)
        thn_nil = al_equal(xaf_sym_low(thn_nd), "nil")
        els_nil = al_equal(xaf_sym_low(els_nd), "nil")
        if ((not al_equal(xaf_sym_low(xaf_item_node(hd_it)), "if")) or
            al_truthy(xaf_item_has_cmts_p(hd_it)) or
            (not al_truthy(xaf_core_unshadowed_p("if", bound, fctx))) or
            (not al_truthy(xaf_core_unshadowed_p("nil", bound, fctx)))):
            return (None, nd)
        elif (al_truthy(els_nil) and (not al_truthy(thn_nil))):
            tgt = xaf_t1_target("when", bound, fctx)
            if ((tgt is None) or al_truthy(xaf_item_has_cmts_p(els_it))):
                return (None, nd)
            else:
                body_its = (
                    (
                        lambda pargs, plead:
                            (pargs if (plead is None) else cons(xaf_prepend_triv_to_item(plead, head(pargs)), tail(pargs)))
                    )(tail(al_at(thn_nd, 1)), xaf_strip_blank_triv(xaf_item_triv(thn_it), None))
                    if al_truthy(xaf_progn_unwrap_ok_p(thn_nd, thn_it, bound, fctx))
                    else [thn_it]
                )
                res = xaf_mk_list_node(cons(xaf_mk_sym_item(tgt), cons(c_it, body_its)), al_at(nd, 2))
                if ((xaf_ast_node_count(res) < xaf_ast_node_count(nd)) and
                    al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))):
                    return (True, res)
                else:
                    return (None, nd)
        elif (al_truthy(thn_nil) and (not al_truthy(els_nil))):
            tgt = xaf_t1_target("unless", bound, fctx)
            if ((tgt is None) or al_truthy(xaf_item_has_cmts_p(thn_it))):
                return (None, nd)
            else:
                body_its = (
                    (
                        lambda pargs, plead:
                            (pargs if (plead is None) else cons(xaf_prepend_triv_to_item(plead, head(pargs)), tail(pargs)))
                    )(tail(al_at(els_nd, 1)), xaf_strip_blank_triv(xaf_item_triv(els_it), None))
                    if al_truthy(xaf_progn_unwrap_ok_p(els_nd, els_it, bound, fctx))
                    else [els_it]
                )
                res = xaf_mk_list_node(cons(xaf_mk_sym_item(tgt), cons(c_it, body_its)), al_at(nd, 2))
                if ((xaf_ast_node_count(res) < xaf_ast_node_count(nd)) and
                    al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))):
                    return (True, res)
                else:
                    return (None, nd)
        else:
            return (None, nd)

# Tier 1 fold: rewrite `(let ((v expr)) (if v then else))` to `when-let` or `if-let` when hygiene and comments hold.
def xaf_try_fold_let_t1(nd, bound, flags):
    fctx = bound.get("__xaf_fold_ctx__")
    if ((fctx is None) or
        (not al_eq(al_at(nd, 0), sym("list"))) or
        (not al_num_eq(xaf_list_len(al_at(nd, 1)), 3))):
        return (None, nd)
    else:
        items = al_at(nd, 1)
        hd_it = head(items)
        bnds_it = head(tail(items))
        body_it = nth(2, items)
        bnds_nd = xaf_item_node(bnds_it)
        body_nd = xaf_item_node(body_it)
        if ((not al_equal(xaf_sym_low(xaf_item_node(hd_it)), "let")) or
            (not al_eq(al_at(bnds_nd, 0), sym("list"))) or
            (not al_num_eq(xaf_list_len(al_at(bnds_nd, 1)), 1)) or
            (not al_eq(al_at(body_nd, 0), sym("list"))) or
            (not al_num_eq(xaf_list_len(al_at(body_nd, 1)), 4)) or
            (not al_equal(xaf_list_head_low(body_nd), "if")) or
            al_truthy(xaf_item_has_cmts_p(hd_it)) or
            al_truthy(xaf_item_has_cmts_p(bnds_it)) or
            (not (xaf_strip_blank_triv(al_at(bnds_nd, 2), None) is None)) or
            (al_len(xaf_item_eol(body_it)) > 0) or
            (not (xaf_strip_blank_triv(al_at(body_nd, 2), None) is None)) or
            (not al_truthy(xaf_core_unshadowed_p("let", bound, fctx))) or
            (not al_truthy(xaf_core_unshadowed_p("if", bound, fctx))) or
            (not al_truthy(xaf_core_unshadowed_p("nil", bound, fctx)))):
            return (None, nd)
        else:
            bi = head(al_at(bnds_nd, 1))
            bnd_nd = xaf_item_node(bi)
            v = xaf_bnd_plain_sym(bnd_nd)
            if_its = al_at(body_nd, 1)
            if_hd_it = head(if_its)
            cond_it = head(tail(if_its))
            thn_it = nth(2, if_its)
            els_it = nth(3, if_its)
            cond_sym = xaf_sym_low(xaf_item_node(cond_it))
            thn_nd = xaf_item_node(thn_it)
            els_nd = xaf_item_node(els_it)
            thn_nil = al_equal(xaf_sym_low(thn_nd), "nil")
            els_nil = al_equal(xaf_sym_low(els_nd), "nil")
            if ((v is None) or
                (not al_truthy(xaf_valid_macro_binder_p(v))) or
                al_truthy(xaf_binder_mod_unsafe_p(v, fctx)) or
                al_equal(v, "if") or
                al_equal(v, "let") or
                (not al_equal(cond_sym, v)) or
                al_truthy(xaf_item_has_cmts_p(if_hd_it)) or
                al_truthy(xaf_item_has_cmts_p(cond_it))):
                return (None, nd)
            else:
                nb = map_put(bound, v, True)
                lhs_it = head(al_at(bnd_nd, 1))
                rhs_it = head(tail(al_at(bnd_nd, 1)))
                body_lead = xaf_strip_blank_triv(xaf_item_triv(body_it), None)
                if (al_truthy(els_nil) and (not al_truthy(thn_nil))):
                    tgt = xaf_t1_target("when-let", bound, fctx)
                    if ((tgt is None) or al_truthy(xaf_item_has_cmts_p(els_it))):
                        return (None, nd)
                    else:
                        rchg, rhs2 = xaf_xform_node(xaf_item_node(rhs_it), bound, flags)
                        bi2 = (
                            xaf_item_with_node(
                                bi,
                                xaf_mk_list_node([lhs_it, xaf_item_with_node(rhs_it, rhs2)], al_at(bnd_nd, 2))
                            )
                            if al_truthy(rchg)
                            else bi
                        )
                        if al_truthy(xaf_progn_unwrap_ok_p(thn_nd, thn_it, nb, fctx)):
                            pchg, pbody2 = xaf_xform_items(tail(al_at(thn_nd, 1)), nb, flags)
                            lead = xaf_append(body_lead, xaf_strip_blank_triv(xaf_item_triv(thn_it), None))
                            b_its = (pbody2 if (lead is None) else cons(xaf_prepend_triv_to_item(lead, head(pbody2)), tail(pbody2)))
                            res = xaf_mk_list_node(cons(xaf_mk_sym_item(tgt), cons(bi2, b_its)), al_at(nd, 2))
                            post_cnt = al_wrap((9 + al_wrap((xaf_ast_node_count(xaf_item_node(bi2)) + xaf_ast_node_count_items(pbody2, 0)))))
                            if ((xaf_ast_node_count(res) < post_cnt) and
                                al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))):
                                return (True, res)
                            else:
                                return (None, nd)
                        else:
                            tchg, thn2 = xaf_xform_node(thn_nd, nb, flags)
                            thn_it2 = xaf_prepend_triv_to_item(
                                body_lead,
                                (xaf_item_with_node(thn_it, thn2) if al_truthy(tchg) else thn_it)
                            )
                            res = xaf_mk_list_node([xaf_mk_sym_item(tgt), bi2, thn_it2], al_at(nd, 2))
                            post_cnt = al_wrap((7 + al_wrap((xaf_ast_node_count(xaf_item_node(bi2)) + xaf_ast_node_count(thn2)))))
                            if ((not al_equal(xaf_sym_low(thn2), "nil")) and
                                (xaf_ast_node_count(res) < post_cnt) and
                                al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))):
                                return (True, res)
                            else:
                                return (None, nd)
                elif (not al_truthy(els_nil)):
                    tgt = xaf_t1_target("if-let", bound, fctx)
                    if ((tgt is None) or
                        al_truthy(xaf_mentions_sym(els_nd, v)) or
                        al_truthy(xaf_has_user_mac_call_p(els_nd, bound))):
                        return (None, nd)
                    else:
                        rchg, rhs2 = xaf_xform_node(xaf_item_node(rhs_it), bound, flags)
                        tchg, thn2 = xaf_xform_node(thn_nd, nb, flags)
                        echg, els2 = xaf_xform_node(els_nd, nb, flags)
                        if (al_equal(xaf_sym_low(els2), "nil") or al_truthy(xaf_mentions_sym(els2, v))):
                            return (None, nd)
                        else:
                            bi2 = (
                                xaf_item_with_node(
                                    bi,
                                    xaf_mk_list_node([lhs_it, xaf_item_with_node(rhs_it, rhs2)], al_at(bnd_nd, 2))
                                )
                                if al_truthy(rchg)
                                else bi
                            )
                            thn_it2 = xaf_prepend_triv_to_item(
                                body_lead,
                                (xaf_item_with_node(thn_it, thn2) if al_truthy(tchg) else thn_it)
                            )
                            els_it2 = (xaf_item_with_node(els_it, els2) if al_truthy(echg) else els_it)
                            res = xaf_mk_list_node([xaf_mk_sym_item(tgt), bi2, thn_it2, els_it2], al_at(nd, 2))
                            post_cnt = al_wrap((6 + al_wrap((xaf_ast_node_count(xaf_item_node(bi2)) + al_wrap((xaf_ast_node_count(thn2) + xaf_ast_node_count(els2)))))))
                            if ((xaf_ast_node_count(res) < post_cnt) and
                                al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))):
                                return (True, res)
                            else:
                                return (None, nd)
                else:
                    return (None, nd)

# Tier 2 Folding: Pure Template Macro Anti-Unification + Self-Certifying Round-Trip
# menv = #(bound fctx gs-scope tloc)
# mst  = #(pmap gsmap revgs)  (pmap maps param -> (cons nd bound))
# Check whether a template literal symbol is shadowed by an in-scope auto-gensym binding.
def xaf_gs_scope_collides_sym_p(sym_2, gs_scope, gsmap):
    if (gs_scope is None):
        return None
    elif al_equal(gsmap.get(head(gs_scope)), sym_2):
        return True
    else:
        return xaf_gs_scope_collides_sym_p(sym_2, tail(gs_scope), gsmap)

# Check whether a matched macro argument references a local variable bound by an enclosing template gensym.
def xaf_gs_scope_captured_by_arg_p(arg_nd, gs_scope, gsmap):
    if (gs_scope is None):
        return None
    elif al_truthy((
        lambda mapped:
            (xaf_mentions_sym(arg_nd, mapped) if (not (mapped is None)) else None)
    )(gsmap.get(head(gs_scope)))):
        return True
    else:
        return xaf_gs_scope_captured_by_arg_p(arg_nd, tail(gs_scope), gsmap)

# Match a template auto-gensym binder against a source symbol, enforcing a 1-to-1 bijection across bindings.
def xaf_match_gs_binder(gs, cand_nd, gsmap, revgs, new_gs):
    if ((not al_truthy(xaf_is_sym_node(cand_nd))) or al_truthy(xaf_list_mem_str(new_gs, gs))):
        return (None, None, None, None)
    else:
        sym_2 = al_at(cand_nd, 2)
        if (not al_truthy(xaf_valid_macro_binder_p(sym_2))):
            return (None, None, None, None)
        else:
            prev = gsmap.get(gs)
            if (not (prev is None)):
                if al_equal(prev, sym_2):
                    return (True, gsmap, revgs, cons(gs, new_gs))
                else:
                    return (None, None, None, None)
            elif (sym_2 in revgs):
                return (None, None, None, None)
            else:
                return (True, map_put(gsmap, gs, sym_2), map_put(revgs, sym_2, gs), cons(gs, new_gs))

# Match a non-gensym template binder (plain, typed, or unquoted param) against a source binding LHS.
def xaf_match_literal_binder_node(tlhs, nlhs, eval_menv, mst):
    if (not (xaf_unq_inner(tlhs) is None)):
        name = xaf_sym_low(nlhs)
        fctx = al_at(eval_menv, 1)
        if ((al_truthy(xaf_valid_macro_binder_p(name)) and (not al_truthy(xaf_has_trailing_hash_p(name)))) or
            (al_eq(al_at(nlhs, 0), sym("list")) and
                pairp(al_at(nlhs, 1)) and
                pairp(tail(al_at(nlhs, 1))) and
                al_truthy((
                    lambda pnm:
                        (
                            al_bool((not al_truthy(xaf_has_trailing_hash_p(pnm))))
                            if al_truthy(xaf_valid_macro_binder_p(pnm))
                            else None
                        )
                )(xaf_param_lhs_sym(nlhs))) and
                al_truthy(xaf_t2_static_type_items_ok_p(tail(al_at(nlhs, 1)), fctx)) and
                (al_at(fctx, 4) is None) and
                (al_at(fctx, 7) is None) and
                (map_keys(al_at(fctx, 5)) is None) and
                (map_keys(al_at(fctx, 6)) is None))):
            return xaf_match_tmpl(tlhs, nlhs, eval_menv, mst, None)
        else:
            return None
    elif (al_eq(al_at(tlhs, 0), sym("list")) and
        al_eq(al_at(nlhs, 0), sym("list")) and
        pairp(al_at(tlhs, 1)) and
        pairp(al_at(nlhs, 1)) and
        al_num_eq(xaf_list_len(al_at(tlhs, 1)), xaf_list_len(al_at(nlhs, 1)))):
        mst1 = xaf_match_tmpl(xaf_item_node(head(al_at(tlhs, 1))), xaf_item_node(head(al_at(nlhs, 1))), eval_menv, mst, None)
        if ((not (mst1 is None)) and
            al_truthy(xaf_node_struct_eq_list(tail(al_at(tlhs, 1)), tail(al_at(nlhs, 1))))):
            return mst1
        else:
            return None
    else:
        return xaf_match_tmpl(tlhs, nlhs, eval_menv, mst, None)

# Unify `let`/`let*`/`par-let` binding lists between a Tier 2 template and candidate AST while updating scope.
def xaf_match_let_bnds(titems, nitems, outer_menv, cur_menv, mst, seq_p, new_gs, seen_par):
    if ((titems is None) and (nitems is None)):
        ogs = al_at(outer_menv, 2)
        cbound = al_at(cur_menv, 0)
        fctx = al_at(cur_menv, 1)
        cgs = al_at(cur_menv, 2)
        ctloc = al_at(cur_menv, 3)
        fin_gs = (cgs if al_truthy(seq_p) else xaf_append(new_gs, ogs))
        return (mst, [cbound, fctx, fin_gs, ctloc])
    elif ((titems is None) or (nitems is None)):
        return (None, None)
    else:
        tb = xaf_item_node(head(titems))
        nb = xaf_item_node(head(nitems))
        if ((not al_eq(al_at(tb, 0), sym("list"))) or
            (not al_eq(al_at(nb, 0), sym("list"))) or
            (not al_num_eq(xaf_list_len(al_at(tb, 1)), 2)) or
            (not al_num_eq(xaf_list_len(al_at(nb, 1)), 2))):
            return (None, None)
        else:
            tlhs = xaf_item_node(head(al_at(tb, 1)))
            trhs = xaf_item_node(head(tail(al_at(tb, 1))))
            nlhs = xaf_item_node(head(al_at(nb, 1)))
            nrhs = xaf_item_node(head(tail(al_at(nb, 1))))
            bnm = xaf_bnd_lhs_sym(nb)
            fctx = al_at(cur_menv, 1)
            if ((not al_truthy(seq_p)) and (not (bnm is None)) and (bnm in seen_par)):
                return (None, None)
            else:
                seen_par2 = (seen_par if (al_truthy(seq_p) or (bnm is None)) else map_put(seen_par, bnm, True))
                eval_menv = (cur_menv if al_truthy(seq_p) else outer_menv)
                mst1 = xaf_match_tmpl(trhs, nrhs, eval_menv, mst, None)
                if (mst1 is None):
                    return (None, None)
                else:
                    cbound = al_at(cur_menv, 0)
                    cgs = al_at(cur_menv, 2)
                    ctloc = al_at(cur_menv, 3)
                    if al_truthy(xaf_is_gs_node_p(tlhs)):
                        ok2, g2, r2, ng2 = xaf_match_gs_binder(al_at(tlhs, 2), nlhs, al_at(mst1, 1), al_at(mst1, 2), new_gs)
                        if (ok2 is None):
                            return (None, None)
                        else:
                            mst2 = [al_at(mst1, 0), g2, r2]
                            cbound2 = (cbound if (bnm is None) else map_put(cbound, bnm, True))
                            cgs2 = (cons(al_at(tlhs, 2), cgs) if al_truthy(seq_p) else cgs)
                            cur2 = [cbound2, fctx, cgs2, ctloc]
                            return xaf_match_let_bnds(tail(titems), tail(nitems), outer_menv, cur2, mst2, seq_p, ng2, seen_par2)
                    else:
                        tbnm = xaf_bnd_lhs_sym(tb)
                        if (((xaf_unq_inner(tlhs) is None) and
                                (not (tbnm is None)) and
                                al_truthy(xaf_binder_mod_unsafe_p(tbnm, fctx))) or
                            ((not (xaf_unq_inner(tlhs) is None)) and
                                (not (bnm is None)) and
                                al_truthy(xaf_binder_mod_unsafe_p(bnm, fctx)))):
                            return (None, None)
                        else:
                            mst2 = xaf_match_literal_binder_node(tlhs, nlhs, eval_menv, mst1)
                            if (mst2 is None):
                                return (None, None)
                            else:
                                cbound2 = (cbound if (bnm is None) else map_put(cbound, bnm, True))
                                ctloc2 = (
                                    map_put(ctloc, tbnm, True)
                                    if ((xaf_unq_inner(tlhs) is None) and (not (tbnm is None)))
                                    else ctloc
                                )
                                cur2 = [cbound2, fctx, cgs, ctloc2]
                                return xaf_match_let_bnds(tail(titems), tail(nitems), outer_menv, cur2, mst2, seq_p, new_gs, seen_par2)

# Unify `lambda`/`mv-let`/`bind` parameter lists between a Tier 2 template and candidate AST.
def xaf_match_sym_binders(titems, nitems, outer_menv, cur_menv, mst, new_gs, seen_par, allow_rest):
    if ((titems is None) and (nitems is None)):
        cbound = al_at(cur_menv, 0)
        fctx = al_at(cur_menv, 1)
        ctloc = al_at(cur_menv, 3)
        return (mst, [cbound, fctx, xaf_append(new_gs, al_at(outer_menv, 2)), ctloc])
    elif ((titems is None) or (nitems is None)):
        return (None, None)
    else:
        tn = xaf_item_node(head(titems))
        nn = xaf_item_node(head(nitems))
        t_rest = (al_equal(al_at(tn, 2), "&rest") if al_truthy(xaf_is_sym_node(tn)) else None)
        n_rest = (al_equal(al_at(nn, 2), "&rest") if al_truthy(xaf_is_sym_node(nn)) else None)
        if (al_truthy(t_rest) or al_truthy(n_rest)):
            if (al_truthy(allow_rest) and
                al_truthy(t_rest) and
                al_truthy(n_rest) and
                pairp(tail(titems)) and
                (tail(tail(titems)) is None) and
                pairp(tail(nitems)) and
                (tail(tail(nitems)) is None)):
                return xaf_match_sym_binders(tail(titems), tail(nitems), outer_menv, cur_menv, mst, new_gs, seen_par, None)
            else:
                return (None, None)
        else:
            bnm = xaf_param_lhs_sym(nn)
            cbound = al_at(cur_menv, 0)
            fctx = al_at(cur_menv, 1)
            cgs = al_at(cur_menv, 2)
            ctloc = al_at(cur_menv, 3)
            if ((not (bnm is None)) and (bnm in seen_par)):
                return (None, None)
            else:
                seen_par2 = (seen_par if (bnm is None) else map_put(seen_par, bnm, True))
                if al_truthy(xaf_is_gs_node_p(tn)):
                    ok1, g1, r1, ng1 = xaf_match_gs_binder(al_at(tn, 2), nn, al_at(mst, 1), al_at(mst, 2), new_gs)
                    if (ok1 is None):
                        return (None, None)
                    else:
                        mst1 = [al_at(mst, 0), g1, r1]
                        cbound2 = (cbound if (bnm is None) else map_put(cbound, bnm, True))
                        cur2 = [cbound2, fctx, cgs, ctloc]
                        return xaf_match_sym_binders(tail(titems), tail(nitems), outer_menv, cur2, mst1, ng1, seen_par2, allow_rest)
                else:
                    tbnm = xaf_param_lhs_sym(tn)
                    if (((xaf_unq_inner(tn) is None) and
                            (not (tbnm is None)) and
                            al_truthy(xaf_binder_mod_unsafe_p(tbnm, fctx))) or
                        ((not (xaf_unq_inner(tn) is None)) and
                            (not (bnm is None)) and
                            al_truthy(xaf_binder_mod_unsafe_p(bnm, fctx)))):
                        return (None, None)
                    else:
                        mst1 = xaf_match_literal_binder_node(tn, nn, outer_menv, mst)
                        if (mst1 is None):
                            return (None, None)
                        else:
                            cbound2 = (cbound if (bnm is None) else map_put(cbound, bnm, True))
                            ctloc2 = (
                                map_put(ctloc, tbnm, True)
                                if ((xaf_unq_inner(tn) is None) and (not (tbnm is None)))
                                else ctloc
                            )
                            cur2 = [cbound2, fctx, cgs, ctloc2]
                            return xaf_match_sym_binders(tail(titems), tail(nitems), outer_menv, cur2, mst1, new_gs, seen_par2, allow_rest)

# Unify `case` clauses between a Tier 2 template and candidate AST.
def xaf_match_case_cls(tcls, ncls, menv, mst):
    if ((tcls is None) and (ncls is None)):
        return mst
    elif ((tcls is None) or (ncls is None)):
        return None
    else:
        tc = xaf_item_node(head(tcls))
        nc = xaf_item_node(head(ncls))
        if ((not al_eq(al_at(tc, 0), sym("list"))) or
            (not al_eq(al_at(nc, 0), sym("list"))) or
            (al_at(tc, 1) is None) or
            (al_at(nc, 1) is None) or
            (not al_num_eq(xaf_list_len(al_at(tc, 1)), xaf_list_len(al_at(nc, 1))))):
            return None
        else:
            ttag = xaf_item_node(head(al_at(tc, 1)))
            ntag = xaf_item_node(head(al_at(nc, 1)))
            tbody = tail(al_at(tc, 1))
            nbody = tail(al_at(nc, 1))
            mst1 = (xaf_match_tmpl(ttag, ntag, menv, mst, None) if (not (xaf_unq_inner(ttag) is None)) else (mst if (al_truthy(xaf_t2_quote_literal_ok_p(ttag)) and al_truthy(xaf_node_struct_eq(ttag, ntag))) else None))
            if (mst1 is None):
                return None
            else:
                mst2 = xaf_match_tmpl_items(tbody, nbody, menv, mst1)
                if (mst2 is None):
                    return None
                else:
                    return xaf_match_case_cls(tail(tcls), tail(ncls), menv, mst2)

# Unify `match`/`recv-match` clauses between a Tier 2 template and candidate AST, binding pattern vars.
def xaf_match_match_cls(tcls, ncls, menv, mst, is_recv):
    if ((tcls is None) and (ncls is None)):
        return mst
    elif ((tcls is None) or (ncls is None)):
        return None
    else:
        tc = xaf_item_node(head(tcls))
        nc = xaf_item_node(head(ncls))
        if ((not al_eq(al_at(tc, 0), sym("list"))) or
            (not al_eq(al_at(nc, 0), sym("list"))) or
            (al_at(tc, 1) is None) or
            (al_at(nc, 1) is None) or
            (tail(al_at(tc, 1)) is None) or
            (tail(al_at(nc, 1)) is None) or
            (not al_num_eq(xaf_list_len(al_at(tc, 1)), xaf_list_len(al_at(nc, 1))))):
            return None
        else:
            tpat = xaf_item_node(head(al_at(tc, 1)))
            npat = xaf_item_node(head(al_at(nc, 1)))
            trest = tail(al_at(tc, 1))
            nrest = tail(al_at(nc, 1))
            fctx = al_at(menv, 1)
            is_after = (
                (
                    al_eq(al_at(tpat, 0), sym("list")) and
                    (pairp(al_at(tpat, 1)) and al_equal(xaf_sym_low(xaf_item_node(head(al_at(tpat, 1)))), ":after"))
                )
                if al_truthy(is_recv)
                else None
            )
            if ((not al_truthy(is_after)) and
                ((not al_truthy(xaf_pat_binders_mod_ok_p(tpat, fctx))) or
                    (not al_truthy(xaf_pat_binders_mod_ok_p(npat, fctx))))):
                return None
            else:
                mst1 = xaf_match_tmpl(tpat, npat, menv, mst, None)
                if (mst1 is None):
                    return None
                else:
                    bmenv = (
                        menv
                        if al_truthy(is_after)
                        else [
                            xaf_bind_pat_vars(npat, al_at(menv, 0)),
                            fctx,
                            al_at(menv, 2),
                            xaf_bind_pat_vars(tpat, al_at(menv, 3))
                        ]
                    )
                    mst2 = xaf_match_tmpl_items(trest, nrest, bmenv, mst1)
                    if (mst2 is None):
                        return None
                    else:
                        return xaf_match_match_cls(tail(tcls), tail(ncls), menv, mst2, is_recv)

# Sequentially unify corresponding items of a template list and candidate list.
def xaf_match_tmpl_items(titems, nitems, menv, mst):
    if ((titems is None) and (nitems is None)):
        return mst
    elif ((titems is None) or (nitems is None)):
        return None
    else:
        mst1 = xaf_match_tmpl(xaf_item_node(head(titems)), xaf_item_node(head(nitems)), menv, mst, None)
        if (mst1 is None):
            return None
        else:
            return xaf_match_tmpl_items(tail(titems), tail(nitems), menv, mst1)

# Match an atom template node against a candidate atom node, checking gensyms, shadowing, and literals.
# local
def xaf_match_tmpl_atom(tnd, nd, menv, mst, is_head):
    bound = al_at(menv, 0)
    fctx = al_at(menv, 1)
    gs_scope = al_at(menv, 2)
    tloc = al_at(menv, 3)
    gsmap = al_at(mst, 1)
    if al_truthy(xaf_is_gs_node_p(tnd)):
        gs = al_at(tnd, 2)
        if (al_truthy(xaf_list_mem_str(gs_scope, gs)) and
            al_truthy(xaf_is_sym_node(nd)) and
            ((not al_truthy(is_head)) or (not al_truthy(xaf_is_core_sym_p(al_at(nd, 2))))) and
            al_equal(al_at(nd, 2), gsmap.get(gs))):
            return mst
        else:
            return None
    elif al_truthy(xaf_has_trailing_hash_node_p(tnd)):
        return None
    elif al_truthy(xaf_is_sym_node(tnd)):
        sym_2 = al_at(tnd, 2)
        if (al_truthy(xaf_is_sym_node(nd)) and
            al_equal(sym_2, al_at(nd, 2)) and
            (not al_truthy(xaf_gs_scope_collides_sym_p(sym_2, gs_scope, gsmap))) and
            ((not al_truthy(is_head)) or (bound.get(sym_2) is None) or (sym_2 in tloc)) and
            ((sym_2 in tloc) or (not al_truthy(xaf_tmpl_sym_mod_unsafe_p(sym_2, fctx))))):
            return mst
        else:
            return None
    else:
        if ((not al_truthy(xaf_is_sym_node(nd))) and al_equal(al_at(tnd, 2), al_at(nd, 2))):
            return mst
        else:
            return None

# Match a list template node against a candidate list node, extending binder scopes on special forms.
# local
def xaf_match_tmpl_list(tnd, nd, menv, mst):
    bound = al_at(menv, 0)
    fctx = al_at(menv, 1)
    tits = al_at(tnd, 1)
    nits = al_at(nd, 1)
    if ((tits is None) and (nits is None)):
        return mst
    elif ((tits is None) or (nits is None)):
        return None
    else:
        tlen = xaf_list_len(tits)
        if (not al_num_eq(tlen, xaf_list_len(nits))):
            return None
        else:
            thd = xaf_item_node(head(tits))
            nhd = xaf_item_node(head(nits))
            thn = xaf_sym_low(thd)
            if al_equal(thn, "quote"):
                if (al_num_eq(tlen, 2) and
                    al_truthy(xaf_core_unshadowed_p("quote", bound, fctx)) and
                    al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(head(tail(tits))))) and
                    al_truthy(xaf_node_struct_eq(tnd, nd))):
                    return mst
                else:
                    return None
            else:
                mst1 = xaf_match_tmpl(thd, nhd, menv, mst, True)
                if (mst1 is None):
                    return None
                elif ((al_equal(thn, "let") or
                        al_equal(thn, "let*") or
                        (al_equal(thn, "par-let") and
                            (tlen >= 3) and
                            al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) and
                            al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list")) and
                            al_truthy(xaf_all_bnds_valid_p(al_at(xaf_item_node(head(tail(tits))), 1))) and
                            al_truthy(xaf_all_bnds_valid_p(al_at(xaf_item_node(head(tail(nits))), 1))))) and
                    (tlen >= 3) and
                    al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) and
                    al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list")) and
                    al_truthy(xaf_core_unshadowed_p(thn, bound, fctx))):
                    mst2, bmenv = xaf_match_let_bnds(al_at(xaf_item_node(head(tail(tits))), 1), al_at(xaf_item_node(head(tail(nits))), 1), menv, menv, mst1, al_equal(thn, "let*"), None, {})
                    if (mst2 is None):
                        return None
                    else:
                        return xaf_match_tmpl_items(tail(tail(tits)), tail(tail(nits)), bmenv, mst2)
                elif (al_equal(thn, "lambda") and
                    (tlen >= 3) and
                    al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) and
                    al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list")) and
                    al_truthy(xaf_core_unshadowed_p("lambda", bound, fctx))):
                    lhdr_t, lbody_t = xaf_skip_lambda_header(tail(tail(tits)))
                    lhdr_n, lbody_n = xaf_skip_lambda_header(tail(tail(nits)))
                    if (not al_truthy(xaf_node_struct_eq_list(lhdr_t, lhdr_n))):
                        return None
                    else:
                        mst2, bmenv = xaf_match_sym_binders(al_at(xaf_item_node(head(tail(tits))), 1), al_at(xaf_item_node(head(tail(nits))), 1), menv, menv, mst1, None, {}, True)
                        if (mst2 is None):
                            return None
                        else:
                            return xaf_match_tmpl_items(lbody_t, lbody_n, bmenv, mst2)
                elif ((al_equal(thn, "mv-let") or al_equal(thn, "bind")) and
                    (tlen >= 4) and
                    al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) and
                    al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list")) and
                    al_truthy(xaf_core_unshadowed_p(thn, bound, fctx))):
                    mst2 = xaf_match_tmpl(xaf_item_node(nth(2, tits)), xaf_item_node(nth(2, nits)), menv, mst1, None)
                    if (mst2 is None):
                        return None
                    else:
                        mst3, bmenv = xaf_match_sym_binders(al_at(xaf_item_node(head(tail(tits))), 1), al_at(xaf_item_node(head(tail(nits))), 1), menv, menv, mst2, None, {}, None)
                        if (mst3 is None):
                            return None
                        else:
                            return xaf_match_tmpl_items(tail(tail(tail(tits))), tail(tail(tail(nits))), bmenv, mst3)
                elif (al_equal(thn, "case") and
                    (tlen >= 2) and
                    al_truthy(xaf_core_unshadowed_p("case", bound, fctx))):
                    mst2 = xaf_match_tmpl(xaf_item_node(head(tail(tits))), xaf_item_node(head(tail(nits))), menv, mst1, None)
                    if (mst2 is None):
                        return None
                    else:
                        return xaf_match_case_cls(tail(tail(tits)), tail(tail(nits)), menv, mst2)
                elif (al_equal(thn, "match") and
                    (tlen >= 2) and
                    al_truthy(xaf_core_unshadowed_p("match", bound, fctx))):
                    mst2 = xaf_match_tmpl(xaf_item_node(head(tail(tits))), xaf_item_node(head(tail(nits))), menv, mst1, None)
                    if (mst2 is None):
                        return None
                    else:
                        return xaf_match_match_cls(tail(tail(tits)), tail(tail(nits)), menv, mst2, None)
                elif (al_equal(thn, "recv-match") and al_truthy(xaf_core_unshadowed_p("recv-match", bound, fctx))):
                    return xaf_match_match_cls(tail(tits), tail(nits), menv, mst1, True)
                else:
                    return xaf_match_tmpl_items(tail(tits), tail(nits), menv, mst1)

# Anti-unify a Tier 2 macro template against a candidate CST node with capture, purity, and shadowing guards.
def xaf_match_tmpl(tnd, nd, menv, mst, is_head):
    unq = xaf_unq_inner(tnd)
    bound = al_at(menv, 0)
    fctx = al_at(menv, 1)
    gs_scope = al_at(menv, 2)
    if (not (unq is None)):
        p = al_at(unq, 2)
        pmap = al_at(mst, 0)
        gsmap = al_at(mst, 1)
        revgs = al_at(mst, 2)
        if (al_truthy(xaf_gs_scope_captured_by_arg_p(nd, gs_scope, gsmap)) or
            ((not (gs_scope is None)) and al_truthy(xaf_has_user_mac_call_p(nd, bound)))):
            return None
        elif (p in pmap):
            prev = pmap.get(p)
            if (al_truthy(xaf_node_struct_eq(head(prev), nd)) and
                al_truthy(xaf_expr_pure_p(head(prev), tail(prev), fctx)) and
                al_truthy(xaf_expr_pure_p(nd, bound, fctx))):
                return mst
            else:
                return None
        else:
            return [map_put(pmap, p, cons(nd, bound)), gsmap, revgs]
    else:
        tk = al_at(tnd, 0)
        nk = al_at(nd, 0)
        if (not al_eq(tk, nk)):
            return None
        elif al_eq(tk, sym("atom")):
            return xaf_match_tmpl_atom(tnd, nd, menv, mst, is_head)
        elif al_eq(tk, sym("quote")):
            if (al_equal(al_at(tnd, 1), "'") and
                al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(tnd, 2)))) and
                al_truthy(xaf_node_struct_eq(tnd, nd))):
                return mst
            else:
                return None
        elif al_eq(tk, sym("list")):
            return xaf_match_tmpl_list(tnd, nd, menv, mst)
        else:
            return None

# Instantiate every item of a template list for round-trip certification.
def xaf_inst_tmpl_items(titems, pmap, gsmap, acc):
    if (titems is None):
        return reverse(acc)
    else:
        nd2 = xaf_inst_tmpl(xaf_item_node(head(titems)), pmap, gsmap)
        return xaf_inst_tmpl_items(tail(titems), pmap, gsmap, cons(xaf_mk_item(None, nd2, ""), acc))

# Re-expand a matched Tier 2 template with its captured arguments and gensyms to certify structural equality.
def xaf_inst_tmpl(tnd, pmap, gsmap):
    unq = xaf_unq_inner(tnd)
    if (not (unq is None)):
        return head(pmap.get(al_at(unq, 2)))
    else:
        k = al_at(tnd, 0)
        if al_eq(k, sym("atom")):
            if al_truthy(xaf_is_gs_node_p(tnd)):
                mapped = gsmap.get(al_at(tnd, 2))
                return [sym("atom"), mapped, mapped, -1, -1, -1, True]
            else:
                return tnd
        elif al_eq(k, sym("quote")):
            return tnd
        elif al_eq(k, sym("list")):
            if al_equal(xaf_list_head_low(tnd), "quote"):
                return tnd
            else:
                return xaf_mk_list_node(xaf_inst_tmpl_items(al_at(tnd, 1), pmap, gsmap, None), None)
        else:
            return tnd

# Assemble the ordered macro call argument items from a matched parameter map.
def xaf_build_t2_args(params, pmap, acc):
    if (params is None):
        return (True, reverse(acc))
    else:
        p = head(params)
        if (not (p in pmap)):
            return (None, None)
        else:
            return xaf_build_t2_args(tail(params), pmap, cons(xaf_mk_item(None, head(pmap.get(p)), ""), acc))

# Core Tier 2 macro-folding matcher that checks shadowing, opaque imports, hygiene, AST shrinkage, comment preservation, and round-trip structural equality.
def xaf_try_one_t2_core(spec, nd, bound, fctx, skip_tmpl_int, file_has_int, site_has_cmts, known_sz):
    m_raw = al_at(spec, 0)
    m_low = al_at(spec, 1)
    params = al_at(spec, 2)
    tmpl = al_at(spec, 3)
    if ((not (bound.get(m_low) is None)) or
        al_truthy(xaf_tim_shadowed_p(m_low, bound)) or
        al_truthy(al_at(fctx, 7)) or
        al_truthy(xaf_t1_uses_name_p(al_at(fctx, 0), m_low)) or
        (m_low in al_at(fctx, 5))):
        return (None, None, 0)
    else:
        em = {}
        menv0 = [bound, fctx, None, em]
        mst0 = [em, em, em]
        mst = xaf_match_tmpl(tmpl, nd, menv0, mst0, None)
        if ((mst is None) or
            al_truthy(xaf_has_user_mac_call_p(tmpl, bound)) or
            ((not al_truthy(skip_tmpl_int)) and al_truthy(xaf_has_internal_sym_loop([tmpl])))):
            return (None, None, 0)
        else:
            pmap = al_at(mst, 0)
            gsmap = al_at(mst, 1)
            oka, arg_its = xaf_build_t2_args(params, pmap, None)
            if ((oka is None) or
                (al_truthy(file_has_int) and al_truthy(xaf_items_have_internal_sym_p(arg_its)))):
                return (None, None, 0)
            else:
                old_cnt = (known_sz if (known_sz > 0) else xaf_ast_node_count(nd))
                new_cnt = al_wrap((2 + xaf_ast_node_count_items(arg_its, 0)))
                if (not (new_cnt < old_cnt)):
                    return (None, None, 0)
                else:
                    call_nd = xaf_mk_list_node(cons(xaf_mk_sym_item(m_raw), arg_its), al_at(nd, 2))
                    if (al_truthy(site_has_cmts) and
                        al_truthy(xaf_cst_has_cmts_p(nd)) and
                        (not al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(call_nd)))):
                        return (None, None, 0)
                    else:
                        inst = xaf_inst_tmpl(tmpl, pmap, gsmap)
                        if al_truthy(xaf_node_struct_eq(inst, nd)):
                            return (True, call_nd, new_cnt)
                        else:
                            return (None, None, 0)

# Attempt to fold a CST node with one Tier 2 macro spec and verify round-trip equality, shrinkage, and comments.
def xaf_try_one_t2(spec, nd, bound, fctx):
    return xaf_try_one_t2_core(spec, nd, bound, fctx, None, True, True, 0)

# Try all candidate Tier 2 macros against a node and pick the smallest valid fold.
def xaf_try_fold_t2_loop(specs, nd, bound, fctx, discovery_p, best_nd, best_cnt):
    if (specs is None):
        if (best_nd is None):
            return (None, nd)
        else:
            return (True, best_nd)
    else:
        spec = head(specs)
        if (al_truthy(discovery_p) and al_truthy(xaf_disc_captures_bound_p(al_at(spec, 4), bound))):
            return xaf_try_fold_t2_loop(tail(specs), nd, bound, fctx, discovery_p, best_nd, best_cnt)
        else:
            ok, cand, cnt = xaf_try_one_t2(spec, nd, bound, fctx)
            if (al_truthy(ok) and ((best_nd is None) or (cnt < best_cnt))):
                return xaf_try_fold_t2_loop(tail(specs), nd, bound, fctx, discovery_p, cand, cnt)
            else:
                return xaf_try_fold_t2_loop(tail(specs), nd, bound, fctx, discovery_p, best_nd, best_cnt)

# Entry point attempting Tier 2 macro folding on a list node when a fold context is active.
def xaf_try_fold_t2(nd, bound, discovery_p):
    fctx = bound.get("__xaf_fold_ctx__")
    if ((fctx is None) or (not al_eq(al_at(nd, 0), sym("list"))) or (al_at(fctx, 1) is None)):
        return (None, nd)
    else:
        return xaf_try_fold_t2_loop(al_at(fctx, 1), nd, bound, fctx, discovery_p, None, 0)

# Finalize a transformed list node and optionally run Tier 2 macro folding when enabled.
def xaf_finish_list_node(chg, items, trail, orig, bound, flags):
    cur = (xaf_mk_list_node(items, trail) if al_truthy(chg) else orig)
    if (al_truthy(al_at(flags, 4)) and (not al_truthy(al_at(flags, 5)))):
        fchg, fnd = xaf_try_fold_t2(cur, bound, None)
        if al_truthy(fchg):
            return (True, fnd)
        else:
            return (chg, cur)
    else:
        return (chg, cur)

# ->> steps: a symbol-headed step is never macro-expanded by the expander, so only
# transform its arguments, never the step node itself (no fold of the step head).
def xaf_xform_thread_steps(items, bound, flags, acc, any_chg):
    if (items is None):
        return (any_chg, reverse(acc))
    else:
        it = head(items)
        snd = xaf_item_node(it)
        if (al_eq(al_at(snd, 0), sym("list")) and
            pairp(al_at(snd, 1)) and
            al_truthy(xaf_is_sym_node(xaf_item_node(head(al_at(snd, 1)))))):
            chg, args2 = xaf_xform_items(tail(al_at(snd, 1)), bound, flags)
            it2 = (
                xaf_item_with_node(it, xaf_mk_list_node(cons(head(al_at(snd, 1)), args2), al_at(snd, 2)))
                if al_truthy(chg)
                else it
            )
            return xaf_xform_thread_steps(tail(items), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            chg, nd2 = xaf_xform_node(snd, bound, flags)
            it2 = (xaf_item_with_node(it, nd2) if al_truthy(chg) else it)
            return xaf_xform_thread_steps(tail(items), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))

# Transform siblings bottom-up, then reverse the rebuilt list after the first edit.
# local
def xaf_xform_items_changed(items: list[list[Any]], bound: dict[Any, Any], flags: list[Any], acc: list[list[Any]]):
    if (items is None):
        return (True, reverse(acc))
    else:
        it = head(items)
        nd = xaf_item_node(it)
        if al_eq(al_at(nd, 0), sym("list")):
            chg, nd2 = xaf_xform_node(nd, bound, flags)
            return xaf_xform_items_changed(tail(items), bound, flags, cons((xaf_item_with_node(it, nd2) if al_truthy(chg) else it), acc))
        else:
            return xaf_xform_items_changed(tail(items), bound, flags, cons(it, acc))

# Copy only the prefix that precedes an actual rewrite.
# local
def xaf_xform_items_prefix(items: list[list[Any]], n: int, acc: list[list[Any]]) -> list[list[Any]]:
    if al_num_eq(n, 0):
        return acc
    else:
        return xaf_xform_items_prefix(tail(items), al_wrap((n - 1)), cons(head(items), acc))

# Scan unchanged siblings without allocating; only list nodes are transformable.
# local
def xaf_xform_items_loop(items: list[list[Any]], bound: dict[Any, Any], flags: list[Any], orig: list[list[Any]], n: int):
    if (items is None):
        return (None, orig)
    else:
        it = head(items)
        nd = xaf_item_node(it)
        if al_eq(al_at(nd, 0), sym("list")):
            chg, nd2 = (
    xaf_xform_node(nd, bound, flags)
    if al_truthy(al_at(flags, 4))
    else xaf_xform_node_inner(nd, bound, flags)
)
            if al_truthy(chg):
                return xaf_xform_items_changed(tail(items), bound, flags, cons(xaf_item_with_node(it, nd2), xaf_xform_items_prefix(orig, n, None)))
            else:
                return xaf_xform_items_loop(tail(items), bound, flags, orig, al_wrap((n + 1)))
        else:
            return xaf_xform_items_loop(tail(items), bound, flags, orig, al_wrap((n + 1)))

# Transform siblings under one lexical scope, sharing the input list when no node changed.
# local
def xaf_xform_items(items: list[list[Any]], bound: dict[Any, Any], flags: list[Any]):
    return xaf_xform_items_loop(items, bound, flags, items, 0)

# Recognize function definition heads (`def`, `defun`, `def-`, `defun-local`).
def xaf_defun_head_p(name):
    return (
        al_equal(name, "def") or
        (al_equal(name, "defun") or (al_equal(name, "def-") or al_equal(name, "defun-local")))
    )

# Mark single-line predicate list items that exceed the column budget as synthetic so the emitter wraps them.
# local
def xaf_mark_over_col_items(items, src, limit, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        nd = xaf_item_node(it)
        it2 = (
            xaf_item_with_node(it, xaf_mk_list_node(al_at(nd, 1), al_at(nd, 2)))
            if (al_eq(al_at(nd, 0), sym("list")) and
                pairp(al_at(nd, 1)) and
                pairp(tail(al_at(nd, 1))) and
                al_truthy(xaf_node_over_col_p(nd, src, limit)))
            else it
        )
        return xaf_mark_over_col_items(tail(items), src, limit, cons(it2, acc))

# Transform predicate expressions inside a refinement type `(Base b p1 p2 ...)` using ordinary expression rules.
# local
def xaf_xform_refinement_type(nd, items, bound, flags, src):
    base_it = head(items)
    b_it = head(tail(items))
    preds = tail(tail(items))
    bnm = al_at(xaf_item_node(b_it), 2)
    pbound = map_put(bound, bnm, True)
    pflags = [al_at(flags, 0), al_at(flags, 1), al_at(flags, 2), al_at(flags, 3), None, None]
    pchg, preds2 = xaf_xform_items(preds, pbound, pflags)
    over = (xaf_node_over_col_p(nd, src, 88) if (not al_truthy(pchg)) else None)
    if (al_truthy(pchg) or al_truthy(over)):
        preds3 = (xaf_mark_over_col_items(preds2, src, 88, None) if al_truthy(over) else preds2)
        return (True, xaf_mk_list_node(cons(base_it, cons(b_it, preds3)), al_at(nd, 2)))
    else:
        return (None, nd)

# Transform a list of sibling type-expression items, preserving unchanged items verbatim.
# local
def xaf_xform_type_items(items, bound, flags, acc, any_chg):
    if (items is None):
        return (any_chg, reverse(acc))
    else:
        it = head(items)
        nd = xaf_item_node(it)
        if al_eq(al_at(nd, 0), sym("list")):
            chg, nd2 = xaf_xform_type_node(nd, bound, flags)
            it2 = (xaf_item_with_node(it, nd2) if al_truthy(chg) else it)
            return xaf_xform_type_items(tail(items), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xaf_xform_type_items(tail(items), bound, flags, cons(it, acc), any_chg)

# Transform parameter and return types inside a `(fn (A ...) R [eff])` function type.
# local
def xaf_xform_fn_type(nd, items, bound, flags):
    p_it = head(tail(items))
    p_nd = xaf_item_node(p_it)
    rest = tail(tail(items))
    pchg, p_it2 = (
    (
        lambda c, ps2:
            (
                (True, xaf_item_with_node(p_it, xaf_mk_list_node(ps2, al_at(p_nd, 2))))
                if al_truthy(c)
                else (None, p_it)
            )
    )(*(xaf_xform_type_items(al_at(p_nd, 1), bound, flags, None, None)))
    if al_eq(al_at(p_nd, 0), sym("list"))
    else (None, p_it)
)
    rchg, rest2 = (
    (
        lambda c, r2:
            ((True, cons(xaf_item_with_node(head(rest), r2), tail(rest))) if al_truthy(c) else (None, rest))
    )(*(xaf_xform_type_node(xaf_item_node(head(rest)), bound, flags)))
    if pairp(rest)
    else (None, rest)
)
    return xaf_ret_list_if(
        (pchg if al_truthy(pchg) else rchg),
        cons(head(items), cons(p_it2, rest2)),
        al_at(nd, 2),
        nd
    )

# Transform a type expression: format refinement predicates and wrap over-wide singleton unions at 88 cols.
# local
def xaf_xform_type_node(nd, bound, flags):
    if (al_truthy(al_at(flags, 5)) or (not al_eq(al_at(nd, 0), sym("list")))):
        return (None, nd)
    else:
        items = al_at(nd, 1)
        if (items is None):
            return (None, nd)
        else:
            tmap = bound.get("__xaf_types__")
            src = bound.get("__xaf_src__")
            hd_it = head(items)
            hn = xaf_sym_low(xaf_item_node(hd_it))
            if al_truthy(xaf_is_refinement_type_p(nd, tmap)):
                return xaf_xform_refinement_type(nd, items, bound, flags, src)
            elif (al_equal(hn, "or") and pairp(tail(items))):
                chg, args2 = xaf_xform_type_items(tail(items), bound, flags, None, None)
                new_args = (args2 if al_truthy(chg) else tail(items))
                has_sing = xaf_items_have_singleton_type_p(new_args)
                wrap_p = (
                    (
                        (xaf_node_over_col_p(nd, src, 88) if al_truthy(has_sing) else None)
                        if pairp(tail(tail(items)))
                        else None
                    )
                    if (not al_truthy(chg))
                    else None
                )
                if (al_truthy(chg) or al_truthy(wrap_p)):
                    return (True, (
                        xaf_mk_type_or_node(cons(hd_it, new_args), al_at(nd, 2))
                        if al_truthy(has_sing)
                        else xaf_mk_list_node(cons(hd_it, new_args), al_at(nd, 2))
                    ))
                else:
                    return (None, nd)
            elif al_truthy(xaf_t15_record_head_p(hn)):
                return xaf_t15_xform_record_type(nd, items, bound, flags, src)
            elif ((not (hn is None)) and al_truthy(xaf_t21_vecn_head_p(hn))):
                return xaf_t21_xform_vecn_type(nd, items, bound, flags, src)
            elif ((al_equal(hn, "fn") or al_equal(hn, "function")) and pairp(tail(items))):
                return xaf_xform_fn_type(nd, items, bound, flags)
            elif al_equal(hn, "quote"):
                return (None, nd)
            else:
                chg, args2 = xaf_xform_type_items(tail(items), bound, flags, None, None)
                return xaf_ret_list_if(chg, cons(hd_it, args2), al_at(nd, 2), nd)

# Transform the RHS type of a top-level or module `(type Name RHS)` alias declaration.
def xaf_xform_type_decl_node(nd, bound, flags):
    if (al_truthy(al_at(flags, 5)) or
        (not al_eq(al_at(nd, 0), sym("list"))) or
        (not al_num_eq(xaf_list_len(al_at(nd, 1)), 3))):
        return (None, nd)
    else:
        items = al_at(nd, 1)
        hdr_nd = xaf_item_node(head(tail(items)))
        rhs_it = nth(2, items)
        b1 = (
            map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", {})))
            if (al_eq(al_at(hdr_nd, 0), sym("list")) and
                pairp(al_at(hdr_nd, 1)) and
                pairp(tail(al_at(hdr_nd, 1))))
            else bound
        )
        chg, rhs2 = xaf_xform_type_node(xaf_item_node(rhs_it), b1, flags)
        return xaf_ret_list_if(
            chg,
            [head(items), head(tail(items)), xaf_item_with_node(rhs_it, rhs2)],
            al_at(nd, 2),
            nd
        )

# Transform the type annotation inside a single `(var Type)` binder item when present.
# local
def xaf_xform_typed_binder_item(it, bound, flags):
    nd = xaf_item_node(it)
    if (al_eq(al_at(nd, 0), sym("list")) and
        al_truthy((
            lambda xs:
                (
                    (
                        (xaf_is_sym_node(xaf_item_node(head(xs))) if (tail(tail(xs)) is None) else None)
                        if pairp(tail(xs))
                        else None
                    )
                    if pairp(xs)
                    else None
                )
        )(al_at(nd, 1)))):
        xs = al_at(nd, 1)
        ty_it = head(tail(xs))
        chg, ty2 = xaf_xform_type_node(xaf_item_node(ty_it), bound, flags)
        if al_truthy(chg):
            return (True, xaf_item_with_node(it, xaf_mk_list_node([head(xs), xaf_item_with_node(ty_it, ty2)], al_at(nd, 2))))
        else:
            return (None, it)
    else:
        return (None, it)

# Transform type annotations across a list of parameter or `bind` binder items.
# local
def xaf_xform_typed_binders_loop(items, bound, flags, acc, any_chg):
    if (items is None):
        return (any_chg, reverse(acc))
    else:
        chg, it2 = xaf_xform_typed_binder_item(head(items), bound, flags)
        return xaf_xform_typed_binders_loop(tail(items), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))

# Transform type annotations inside a parenthesized parameter or `bind` binder list node.
# local
def xaf_xform_typed_binders_node(nd, bound, flags):
    if (not al_eq(al_at(nd, 0), sym("list"))):
        return (None, nd)
    else:
        chg, xs2 = xaf_xform_typed_binders_loop(al_at(nd, 1), bound, flags, None, None)
        return xaf_ret_list_if(chg, xs2, al_at(nd, 2), nd)

# Detect whether a return-type CST node contains a singleton union or refinement under the active scope `tmap`.
# local
def xaf_type_has_wrap_p(nd, tmap):
    if (not al_eq(al_at(nd, 0), sym("list"))):
        return None
    else:
        items = al_at(nd, 1)
        if (items is None):
            return None
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if (al_equal(hn, "or") and
                pairp(tail(items)) and
                al_truthy(xaf_items_have_singleton_type_p(tail(items)))):
                return True
            elif al_truthy(xaf_is_refinement_type_p(nd, tmap)):
                return True
            elif al_truthy(xaf_t15_record_head_p(hn)):
                return True
            elif ((not (hn is None)) and al_truthy(xaf_t21_vecn_head_p(hn))):
                return (
                    (xaf_type_has_wrap_p(xaf_item_node(head(tail(items))), tmap) if pairp(tail(items)) else None)
                    if al_truthy(xaf_t21_poly_vec_head_p(hn))
                    else None
                )
            else:
                return xaf_any_p(tail(items), (lambda it: xaf_type_has_wrap_p(xaf_item_node(it), tmap)))

# Tag the `->` atom of a rebuilt `def`/`lambda` return header when its return type follows the 88-col budget.
# local
def xaf_tag_t12_ret_hdr(hdr, tmap):
    if (pairp(hdr) and
        pairp(tail(hdr)) and
        al_equal(xaf_sym_low(xaf_item_node(head(hdr))), "->") and
        al_truthy(xaf_type_has_wrap_p(xaf_item_node(head(tail(hdr))), tmap))):
        a_it = head(hdr)
        a_nd = xaf_item_node(a_it)
        tagged = [
            sym("atom"),
            al_at(a_nd, 1),
            al_at(a_nd, 2),
            al_at(a_nd, 3),
            al_at(a_nd, 4),
            al_at(a_nd, 5),
            al_at(a_nd, 6),
            sym("t12-ret")
        ]
        return cons(xaf_item_with_node(a_it, tagged), tail(hdr))
    else:
        return hdr

# Test whether a declaration head (`struct`/`defstruct`/`data`) is shadowed by a local binder or top-level def.
# local
def xaf_decl_shadowed_p(hn: str, bound: dict[Any, Any]) -> bool:
    return (
        True
        if (not (bound.get(hn) is None))
        else (
            lambda ls:
                (al_bool((not (ls is None))) and al_bool((hn in ls)))
        )(bound.get("__xaf_ldef_set__"))
    )

# Transform the return type inside an optional `(-> RetType [!caps])` header list.
# local
def xaf_xform_ret_hdr(hdr, bound, flags):
    if (pairp(hdr) and pairp(tail(hdr)) and al_equal(xaf_sym_low(xaf_item_node(head(hdr))), "->")):
        r_it = head(tail(hdr))
        chg, r2 = xaf_xform_type_node(xaf_item_node(r_it), bound, flags)
        if al_truthy(chg):
            return (True, cons(head(hdr), cons(xaf_item_with_node(r_it, r2), tail(tail(hdr)))))
        else:
            return (None, hdr)
    else:
        return (None, hdr)

# Transform field type annotations inside a `struct` or `data` variant field list.
# local
def xaf_xform_struct_fields(fields, bound, flags, acc, any_chg):
    if (fields is None):
        return (any_chg, reverse(acc))
    else:
        chg, it2 = xaf_xform_typed_binder_item(head(fields), bound, flags)
        return xaf_xform_struct_fields(tail(fields), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))

# Transform field type annotations inside a `struct`/`defstruct` declaration without touching field names.
# local
def xaf_xform_struct_form(nd, items, bound, flags):
    if ((tail(items) is None) or (tail(tail(items)) is None)):
        return (None, nd)
    else:
        hdr_nd = xaf_item_node(head(tail(items)))
        fields = tail(tail(items))
        b1 = (
            map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", {})))
            if (al_eq(al_at(hdr_nd, 0), sym("list")) and
                pairp(al_at(hdr_nd, 1)) and
                pairp(tail(al_at(hdr_nd, 1))))
            else bound
        )
        if ((tail(fields) is None) and
            al_truthy((
                lambda f0:
                    (
                        al_eq(al_at(f0, 0), sym("list")) and
                        (pairp(al_at(f0, 1)) and al_eq(al_at(xaf_item_node(head(al_at(f0, 1))), 0), sym("list")))
                    )
            )(xaf_item_node(head(fields))))):
            f0_it = head(fields)
            f0_nd = xaf_item_node(head(fields))
            chg, fs2 = xaf_xform_struct_fields(al_at(f0_nd, 1), b1, flags, None, None)
            return xaf_ret_list_if(
                chg,
                [head(items), head(tail(items)), xaf_item_with_node(f0_it, xaf_mk_list_node(fs2, al_at(f0_nd, 2)))],
                al_at(nd, 2),
                nd
            )
        else:
            chg, fs2 = xaf_xform_struct_fields(fields, b1, flags, None, None)
            return xaf_ret_list_if(chg, cons(head(items), cons(head(tail(items)), fs2)), al_at(nd, 2), nd)

# Transform payload field types across all variants of a `data` declaration.
# local
def xaf_xform_data_variants(vars, bound, flags, acc, any_chg):
    if (vars is None):
        return (any_chg, reverse(acc))
    else:
        it = head(vars)
        vnd = xaf_item_node(it)
        if (al_eq(al_at(vnd, 0), sym("list")) and pairp(al_at(vnd, 1)) and pairp(tail(al_at(vnd, 1)))):
            xs = al_at(vnd, 1)
            chg, fs2 = xaf_xform_struct_fields(tail(xs), bound, flags, None, None)
            it2 = (
                xaf_item_with_node(it, xaf_mk_list_node(cons(head(xs), fs2), al_at(vnd, 2)))
                if al_truthy(chg)
                else it
            )
            return xaf_xform_data_variants(tail(vars), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xaf_xform_data_variants(tail(vars), bound, flags, cons(it, acc), any_chg)

# Transform variant field type annotations inside a `data` ADT declaration.
# local
def xaf_xform_data_form(nd, items, bound, flags):
    if ((tail(items) is None) or (tail(tail(items)) is None)):
        return (None, nd)
    else:
        hdr_nd = xaf_item_node(head(tail(items)))
        b1 = (
            map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", {})))
            if (al_eq(al_at(hdr_nd, 0), sym("list")) and
                pairp(al_at(hdr_nd, 1)) and
                pairp(tail(al_at(hdr_nd, 1))))
            else bound
        )
        chg, vs2 = xaf_xform_data_variants(tail(tail(items)), b1, flags, None, None)
        return xaf_ret_list_if(chg, cons(head(items), cons(head(tail(items)), vs2)), al_at(nd, 2), nd)

# Transform top-level or direct `(module ...)` declaration items, formatting `(type ...)` RHS refinements and unions.
def xaf_xform_decl_items(items, bound, flags, acc, any_chg):
    if (items is None):
        return (any_chg, reverse(acc))
    else:
        it = head(items)
        nd = xaf_item_node(it)
        if al_truthy(xaf_node_depth_gt_p(nd, 2048)):
            return xaf_xform_decl_items(tail(items), bound, flags, cons(it, acc), any_chg)
        elif al_equal(xaf_list_head_low(nd), "type"):
            chg, nd2 = xaf_xform_type_decl_node(nd, bound, flags)
            it2 = (xaf_item_with_node(it, nd2) if al_truthy(chg) else it)
            return xaf_xform_decl_items(tail(items), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            chg, nd2 = xaf_xform_node(nd, bound, flags)
            it2 = (xaf_item_with_node(it, nd2) if al_truthy(chg) else it)
            return xaf_xform_decl_items(tail(items), bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))

# Transform top-level or module items in source order, updating the fold context at each `import`.
def xaf_xform_scope_items(items, bound, flags, mmods, mexports, aconf, acc, any_chg):
    if (items is None):
        return (any_chg, reverse(acc))
    else:
        it = head(items)
        nd = xaf_item_node(it)
        name = xaf_list_head_low(nd)
        if al_equal(name, "import"):
            fctx2 = xaf_apply_import_to_fctx(nd, bound.get("__xaf_fold_ctx__"), mmods, mexports, aconf)
            b2 = map_put(bound, "__xaf_fold_ctx__", fctx2)
            return xaf_xform_scope_items(tail(items), b2, flags, mmods, mexports, aconf, cons(it, acc), any_chg)
        elif al_truthy(xaf_node_depth_gt_p(nd, 2048)):
            return xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), any_chg)
        elif al_equal(name, "type"):
            if al_truthy(al_at(flags, 5)):
                return xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), any_chg)
            else:
                chg, nd2 = xaf_xform_type_decl_node(nd, bound, flags)
                it2 = (xaf_item_with_node(it, nd2) if al_truthy(chg) else it)
                return xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))
        elif (al_truthy(al_at(flags, 5)) and (not al_truthy(xaf_defun_head_p(name)))):
            return xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), any_chg)
        else:
            chg, nd2 = xaf_xform_node(nd, bound, flags)
            it2 = (xaf_item_with_node(it, nd2) if al_truthy(chg) else it)
            return xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))

# Transform typed LHS annotations and RHS expressions of `let`/`let*`/`par-let` bindings under lexical scope.
def xaf_xform_let_bnds(bitems, eval_bound, cur_bound, seq_p, flags, acc, any_chg):
    if (bitems is None):
        return (any_chg, reverse(acc), cur_bound)
    else:
        bi = head(bitems)
        bnd = xaf_item_node(bi)
        if (al_eq(al_at(bnd, 0), sym("list")) and
            al_truthy((
                lambda bs:
                    (pairp(bs) and (pairp(tail(bs)) and al_bool((tail(tail(bs)) is None))))
            )(al_at(bnd, 1)))):
            bs = al_at(bnd, 1)
            lhs_it = head(bs)
            rhs_it = head(tail(bs))
            lhs_nd = xaf_item_node(lhs_it)
            rhs_nd = xaf_item_node(rhs_it)
            nm = (al_at(lhs_nd, 2) if al_truthy(xaf_is_sym_node(lhs_nd)) else (al_at(xaf_item_node(head(al_at(lhs_nd, 1))), 2) if (al_eq(al_at(lhs_nd, 0), sym("list")) and
                pairp(al_at(lhs_nd, 1)) and
                al_truthy(xaf_is_sym_node(xaf_item_node(head(al_at(lhs_nd, 1)))))) else None))
            tag = (
                sym("uniq")
                if (al_eq(al_at(lhs_nd, 0), sym("list")) and al_truthy(xaf_lhs_is_uniq_p(lhs_nd, cur_bound)))
                else True
            )
            eb = (cur_bound if al_truthy(seq_p) else eval_bound)
            nb = (cur_bound if (nm is None) else map_put(cur_bound, nm, tag))
            lchg, lhs_it2 = xaf_xform_typed_binder_item(lhs_it, eb, flags)
            rchg, rhs2 = (xaf_xform_node(rhs_nd, eb, flags) if al_eq(al_at(rhs_nd, 0), sym("list")) else (None, rhs_nd))
            chg = (lchg if al_truthy(lchg) else rchg)
            bi2 = (
                xaf_item_with_node(
                    bi,
                    xaf_mk_list_node(
                        [lhs_it2, (xaf_item_with_node(rhs_it, rhs2) if al_truthy(rchg) else rhs_it)],
                        al_at(bnd, 2)
                    )
                )
                if al_truthy(chg)
                else bi
            )
            return xaf_xform_let_bnds(tail(bitems), eval_bound, nb, seq_p, flags, cons(bi2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xaf_xform_let_bnds(tail(bitems), eval_bound, cur_bound, seq_p, flags, cons(bi, acc), any_chg)

# Transform clause expressions, skipping the literal key in `case` but visiting the test in `cond`.
# local
def xaf_xform_clauses(keep_key: bool, cls: list[list[Any]], bound: dict[Any, Any], flags: list[Any], acc: list[list[Any]], any_chg: bool):
    if (cls is None):
        return (any_chg, reverse(acc))
    else:
        ci = head(cls)
        cnd = xaf_item_node(ci)
        if (al_eq(al_at(cnd, 0), sym("list")) and ((not al_truthy(keep_key)) or pairp(al_at(cnd, 1)))):
            items = al_at(cnd, 1)
            chg, body = xaf_xform_items((tail(items) if al_truthy(keep_key) else items), bound, flags)
            ci2 = (
                xaf_item_with_node(
                    ci,
                    xaf_mk_list_node((cons(head(items), body) if al_truthy(keep_key) else body), al_at(cnd, 2))
                )
                if al_truthy(chg)
                else ci
            )
            return xaf_xform_clauses(keep_key, tail(cls), bound, flags, cons(ci2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xaf_xform_clauses(keep_key, tail(cls), bound, flags, cons(ci, acc), any_chg)

# Mark rewrite targets found in a pattern as shadowed in its clause.
# local
def xaf_bind_pat_specials_loop(pat_nd, bound: dict[Any, Any], names: XafStrlist) -> dict[Any, Any]:
    if (names is None):
        return bound
    else:
        name = head(names)
        return xaf_bind_pat_specials_loop(pat_nd, (map_put(bound, name, True) if al_truthy(xaf_mentions_sym(pat_nd, name)) else bound), tail(names))

# Keep formatter-introduced special forms from capturing pattern variables (including record puns).
def xaf_bind_pat_specials(pat_nd, bound):
    return xaf_t18_bind_pat_pun_specials(
        pat_nd,
        xaf_bind_pat_specials_loop(pat_nd, bound, ["t", "cond", "and", "or", "->>", "let*"])
    )

# Transform `match`/`recv-match` clause patterns (record/type/defaults), guards, and bodies with pattern variables bound.
def xaf_xform_match_cls(cls, bound, flags, acc, any_chg):
    if (cls is None):
        return (any_chg, reverse(acc))
    else:
        ci = head(cls)
        cnd = xaf_item_node(ci)
        if (al_eq(al_at(cnd, 0), sym("list")) and pairp(al_at(cnd, 1)) and pairp(tail(al_at(cnd, 1)))):
            pat_it = head(al_at(cnd, 1))
            pat_nd = xaf_item_node(pat_it)
            b1 = xaf_bind_pat_specials(pat_nd, bound)
            b2 = (xaf_bind_pat_vars(pat_nd, b1) if al_truthy(al_at(flags, 4)) else b1)
            rest = tail(al_at(cnd, 1))
            pchg, pat_nd2 = xaf_t18_xform_pat(pat_nd, bound, flags)
            pat_it2 = (xaf_item_with_node(pat_it, pat_nd2) if al_truthy(pchg) else pat_it)
            if (al_equal(xaf_sym_low(xaf_item_node(head(rest))), ":when") and
                pairp(tail(rest)) and
                pairp(tail(tail(rest)))):
                chg1, g2 = xaf_xform_node(xaf_item_node(head(tail(rest))), b2, flags)
                chg2, bd2 = xaf_xform_items(tail(tail(rest)), b2, flags)
                chg = (pchg if al_truthy(pchg) else (chg1 if al_truthy(chg1) else chg2))
                ci2 = (
                    xaf_item_with_node(
                        ci,
                        xaf_mk_list_node(
                            cons(pat_it2, cons(head(rest), cons(xaf_item_with_node(head(tail(rest)), g2), bd2))),
                            al_at(cnd, 2)
                        )
                    )
                    if al_truthy(chg)
                    else ci
                )
                return xaf_xform_match_cls(tail(cls), bound, flags, cons(ci2, acc), (any_chg if al_truthy(any_chg) else chg))
            else:
                chg0, bd2 = xaf_xform_items(rest, b2, flags)
                chg = (pchg if al_truthy(pchg) else chg0)
                ci2 = (
                    xaf_item_with_node(ci, xaf_mk_list_node(cons(pat_it2, bd2), al_at(cnd, 2)))
                    if al_truthy(chg)
                    else ci
                )
                return xaf_xform_match_cls(tail(cls), bound, flags, cons(ci2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xaf_xform_match_cls(tail(cls), bound, flags, cons(ci, acc), any_chg)

# Orchestrate Tier 1 let-folding, iterative `let`/`let*` flattening, `->>` threading, and Tier 2 folding on let forms.
def xaf_xform_let_form(nd, hn, bound, flags):
    items = al_at(nd, 1)
    bnds_it = head(tail(items))
    bnds_nd = xaf_item_node(bnds_it)
    body = tail(tail(items))
    is_star = al_equal(hn, "let*")
    if (not al_eq(al_at(bnds_nd, 0), sym("list"))):
        return (None, nd)
    else:
        lt1_chg, lt1_nd = (
    xaf_try_fold_let_t1(nd, bound, flags)
    if (al_truthy(al_at(flags, 4)) and (not al_truthy(al_at(flags, 5))) and al_equal(hn, "let"))
    else (None, nd)
)
        if al_truthy(lt1_chg):
            return (True, lt1_nd)
        else:
            flat_chg, fnd = (
    xaf_flatten_let_loop(nd, None, None, None, bound)
    if (al_truthy(al_at(flags, 0)) and
        (not ("let*" in bound)) and
        (al_equal(hn, "let") or al_equal(hn, "let*")))
    else (None, nd)
)
            fitems = al_at(fnd, 1)
            fhn = xaf_sym_low(xaf_item_node(head(fitems)))
            fbnds_it = head(tail(fitems))
            fbnds_nd = xaf_item_node(fbnds_it)
            fbody = tail(tail(fitems))
            fstar = al_equal(fhn, "let*")
            bchg, b2, nb = xaf_xform_let_bnds(al_at(fbnds_nd, 1), bound, bound, fstar, flags, None, None)
            bdchg, bd2 = xaf_xform_items(fbody, nb, flags)
            any1 = (flat_chg if al_truthy(flat_chg) else (bchg if al_truthy(bchg) else bdchg))
            cur = (
                xaf_mk_list_node(
                    cons(
                        head(fitems),
                        cons(
                            xaf_item_with_node(
                                fbnds_it,
                                (xaf_mk_list_node(b2, al_at(fbnds_nd, 2)) if al_truthy(bchg) else fbnds_nd)
                            ),
                            bd2
                        )
                    ),
                    al_at(fnd, 2)
                )
                if al_truthy(any1)
                else nd
            )
            flat2, fnd2 = (
    xaf_flatten_let_loop(cur, None, None, None, bound)
    if (al_truthy(bdchg) and
        al_truthy(al_at(flags, 0)) and
        (not ("let*" in bound)) and
        (al_equal(fhn, "let") or al_equal(fhn, "let*")))
    else (None, cur)
)
            any2 = (any1 if al_truthy(any1) else flat2)
            c2items = al_at(fnd2, 1)
            c2hn = xaf_sym_low(xaf_item_node(head(c2items)))
            c2bnds = xaf_item_node(head(tail(c2items)))
            c2body = tail(tail(c2items))
            res_chg, res_nd = (
    (
        lambda tchg, tnd:
            ((True, tnd) if al_truthy(tchg) else (any2, fnd2))
    )(*(xaf_try_thread_letstar(head(c2items), head(tail(c2items)), head(c2body), al_at(fnd2, 2), bound)))
    if (al_truthy(al_at(flags, 1)) and
        al_equal(c2hn, "let*") and
        pairp(c2body) and
        (tail(c2body) is None) and
        al_eq(al_at(c2bnds, 0), sym("list")))
    else (any2, fnd2)
)
            if (al_truthy(al_at(flags, 4)) and (not al_truthy(al_at(flags, 5)))):
                m2chg, m2nd = xaf_try_fold_t2(res_nd, bound, None)
                if al_truthy(m2chg):
                    return (True, m2nd)
                else:
                    return (res_chg, res_nd)
            else:
                return (res_chg, res_nd)

# Orchestrate then-guard `and` folding, else-if `cond` flattening, and Tier 1/Tier 2 folding on `if` forms.
def xaf_xform_if_form(nd, bound, flags):
    items = al_at(nd, 1)
    achg, a2 = xaf_xform_items(tail(items), bound, flags)
    cur = (xaf_mk_list_node(cons(head(items), a2), al_at(nd, 2)) if al_truthy(achg) else nd)
    gchg, gnd = (xaf_try_then_guard(cur, bound) if al_truthy(al_at(flags, 3)) else (None, cur))
    cur2 = (gnd if al_truthy(gchg) else cur)
    cchg, cnd = (xaf_try_elseif_to_cond(cur2, bound) if al_truthy(al_at(flags, 2)) else (None, cur2))
    cur3 = (cnd if al_truthy(cchg) else cur2)
    any1 = (achg if al_truthy(achg) else (gchg if al_truthy(gchg) else cchg))
    if ((not al_truthy(al_at(flags, 4))) or al_truthy(al_at(flags, 5))):
        return (any1, cur3)
    else:
        t1chg, t1nd = (xaf_try_fold_if_t1(cur3, bound) if al_equal(xaf_list_head_low(cur3), "if") else (None, cur3))
        if al_truthy(t1chg):
            return (True, t1nd)
        else:
            t2chg, t2nd = xaf_try_fold_t2(cur3, bound, None)
            if al_truthy(t2chg):
                return (True, t2nd)
            else:
                return (any1, cur3)

# Partition optional `-> RetType` and `!cap` annotations from a function definition's body items.
def xaf_skip_defun_header(rest):
    h1 = (
        [head(rest), head(tail(rest))]
        if (pairp(rest) and
            al_equal(xaf_sym_low(xaf_item_node(head(rest))), "->") and
            pairp(tail(rest)) and
            pairp(tail(tail(rest))))
        else None
    )
    r1 = (rest if (h1 is None) else tail(tail(rest)))
    c0 = (xaf_item_node(head(r1)) if (pairp(r1) and pairp(tail(r1))) else None)
    is_cap = (
        al_or(
            (
                (al_bool((al_len(al_at(c0, 2)) > 0)) and al_bool(al_num_eq(al_at(al_at(c0, 2), 0), 33)))
                if al_truthy(xaf_is_sym_node(c0))
                else None
            ),
            lambda: (
                (
                    (
                        lambda s:
                            (
                                al_bool((not (s is None))) and
                                (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 33)))
                            )
                    )(xaf_sym_low(xaf_item_node(head(al_at(c0, 1)))))
                    if pairp(al_at(c0, 1))
                    else None
                )
                if al_eq(al_at(c0, 0), sym("list"))
                else None
            )
        )
        if (not (c0 is None))
        else None
    )
    if al_truthy(is_cap):
        return (xaf_append(h1, [head(r1)]), tail(r1))
    else:
        return (h1, r1)

# Partition an optional `-> RetType` return-type annotation from a `lambda` body list.
def xaf_skip_lambda_header(rest):
    if (pairp(rest) and
        al_equal(xaf_sym_low(xaf_item_node(head(rest))), "->") and
        pairp(tail(rest)) and
        pairp(tail(tail(rest)))):
        return ([head(rest), head(tail(rest))], tail(tail(rest)))
    else:
        return (None, rest)

# Separate leading `requires`/`ensures`/`decreases`/`invariant` contracts so formatting does not rewrite them.
def xaf_skip_defun_contracts(rest, acc):
    if (pairp(rest) and pairp(tail(rest))):
        hn = xaf_list_head_low(xaf_item_node(head(rest)))
        if (al_equal(hn, "requires") or
            al_equal(hn, "ensures") or
            al_equal(hn, "decreases") or
            al_equal(hn, "invariant")):
            return xaf_skip_defun_contracts(tail(rest), cons(head(rest), acc))
        else:
            return (reverse(acc), rest)
    else:
        return (reverse(acc), rest)

# Transform parameter and return type annotations inside a bodyless trait method declaration.
# local
def xaf_xform_trait_method_decl(nd, bound, flags):
    xs = al_at(nd, 1)
    if ((tail(xs) is None) or (not al_eq(al_at(xaf_item_node(head(tail(xs))), 0), sym("list")))):
        return (None, nd)
    else:
        pchg, ps2 = xaf_xform_typed_binders_node(xaf_item_node(head(tail(xs))), bound, flags)
        hchg, rest2 = xaf_xform_ret_hdr(tail(tail(xs)), bound, flags)
        return xaf_ret_list_if(
            (pchg if al_truthy(pchg) else hchg),
            cons(
                head(xs),
                cons((xaf_item_with_node(head(tail(xs)), ps2) if al_truthy(pchg) else head(tail(xs))), rest2)
            ),
            al_at(nd, 2),
            nd
        )

# Transform member definitions (`def`, `def-`, `defun`, `defun-local`) and bodyless `trait` method type
# signatures while leaving `impl` non-def forms untouched.
# local
def xaf_xform_trait_members(items, is_trait, bound, flags, acc, any_chg):
    if (items is None):
        return (any_chg, reverse(acc))
    else:
        it = head(items)
        nd = xaf_item_node(it)
        xs = (al_at(nd, 1) if (al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))) else None)
        defp = (
            (
                (xaf_param_spec_node_p(xaf_item_node(nth(2, xs))) if (xaf_list_len(xs) >= 4) else None)
                if al_truthy(xaf_defun_head_p(xaf_sym_low(xaf_item_node(head(xs)))))
                else None
            )
            if (not (xs is None))
            else None
        )
        if al_truthy(xaf_t15_assoc_entry_p(nd)):
            return xaf_xform_trait_members(tail(items), is_trait, bound, flags, cons(it, acc), any_chg)
        elif al_truthy(defp):
            chg, nd2 = xaf_xform_node(nd, bound, flags)
            it2 = (xaf_item_with_node(it, nd2) if al_truthy(chg) else it)
            return xaf_xform_trait_members(tail(items), is_trait, bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))
        elif (al_truthy(is_trait) and (not (xs is None))):
            chg, nd2 = xaf_xform_trait_method_decl(nd, bound, flags)
            it2 = (xaf_item_with_node(it, nd2) if al_truthy(chg) else it)
            return xaf_xform_trait_members(tail(items), is_trait, bound, flags, cons(it2, acc), (any_chg if al_truthy(any_chg) else chg))
        else:
            return xaf_xform_trait_members(tail(items), is_trait, bound, flags, cons(it, acc), any_chg)

# Declaration-level handler for `(trait (C a) [:super ...] ...)` and `(impl [<constraints>] (C T) ...)`:
# never rewrite or fold the form itself, its header, or a bodyless method declaration; only descend into member bodies.
# local
def xaf_xform_trait_impl_form(nd, hn, items, bound, flags):
    hdr, members = xaf_split_trait_impl_hdr(hn, tail(items))
    h0 = xaf_item_node(head(hdr))
    b0 = (map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(h0, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", {}))) if (al_equal(hn, "trait") and
        al_eq(al_at(h0, 0), sym("list")) and
        pairp(al_at(h0, 1)) and
        pairp(tail(al_at(h0, 1)))) else (map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_at(h0, 1), al_map_get_or(bound, "__xaf_fn_tparams__", {}))) if (al_equal(hn, "impl") and
        pairp(tail(hdr)) and
        al_eq(al_at(h0, 0), sym("list")) and
        pairp(al_at(h0, 1))) else bound))
    chg, ms = xaf_xform_trait_members(members, al_equal(hn, "trait"), b0, (
    xaf_t15_flags_no_fold(flags)
    if al_truthy(xaf_t15_no_fold_trait_impl_p(hn, hdr, members))
    else flags
), None, None)
    return xaf_ret_list_if(
        (chg if al_truthy(chg) else xaf_t18b_trait_hdr_change_p(hdr, bound)),
        cons(head(items), xaf_append(hdr, ms)),
        al_at(nd, 2),
        nd
    )

# Top-level CST node transformer; folds discovered templates in preorder before descending.
def xaf_xform_node(nd, bound, flags):
    if (al_truthy(al_at(flags, 5)) and al_eq(al_at(nd, 0), sym("list")) and pairp(al_at(nd, 1))):
        head_2 = xaf_item_node(head(al_at(nd, 1)))
        name = xaf_sym_low(head_2)
        if ((name is None) or
            al_truthy(xaf_disc_skip_form_p(name, bound)) or
            al_truthy(xaf_t2_bad_tmpl_head_p(head_2))):
            return xaf_xform_node_inner(nd, bound, flags)
        else:
            folded, result = xaf_try_fold_t2(nd, bound, True)
            if al_truthy(folded):
                return (True, result)
            else:
                return xaf_xform_node_inner(nd, bound, flags)
    else:
        return xaf_xform_node_inner(nd, bound, flags)

# Check whether a head symbol belongs to the skip-untouched special/declaration forms (fast first-byte dispatch).
# local
def xaf_skip_head_p(hn: str, c0: int) -> bool:
    __xar_case_k = c0
    if al_equal(__xar_case_k, 113):
        return (al_equal(hn, "quote") or al_equal(hn, "quasiquote"))
    elif al_equal(__xar_case_k, 117):
        return (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))
    elif al_equal(__xar_case_k, 100):
        return al_equal(hn, "defmacro")
    elif al_equal(__xar_case_k, 95):
        return al_equal(hn, "__xa_vec_lit")
    elif al_equal(__xar_case_k, 101):
        return (al_equal(hn, "export") or (al_equal(hn, "extern-c") or al_equal(hn, "export-c")))
    elif al_equal(__xar_case_k, 105):
        return al_equal(hn, "import")
    elif al_equal(__xar_case_k, 108):
        return al_equal(hn, "law")
    elif al_equal(__xar_case_k, 98):
        return al_equal(hn, "bidi-law")
    elif al_equal(__xar_case_k, 118):
        return al_equal(hn, "verify-theorem")
    else:
        return None

# Transform a normal function-call list node, skipping head inspection and `xaf-finish-list-node` in standard mode.
# local
def xaf_xform_call_default(nd, items, bound, flags):
    if ((not al_truthy(al_at(flags, 4))) and
        (not al_eq(al_at(xaf_item_node(head(items)), 0), sym("list")))):
        chg, xs2 = xaf_xform_items(tail(items), bound, flags)
        if al_truthy(chg):
            return (True, xaf_mk_list_node(cons(head(items), xs2), al_at(nd, 2)))
        else:
            return (None, nd)
    else:
        chg, xs2 = xaf_xform_items(items, bound, flags)
        return xaf_finish_list_node(chg, xs2, al_at(nd, 2), nd, bound, flags)

# Recognize a `def` or `lambda` parameter-list node: a parenthesized list, `nil`, or a bare rest symbol.
# local
def xaf_param_spec_node_p(nd):
    return (True if al_eq(al_at(nd, 0), sym("list")) else xaf_is_sym_node(nd))

# Extend `bmap` with all parameter names from a list, empty `nil`, or bare rest-symbol parameter spec.
# local
def xaf_bind_param_spec(nd, bmap):
    if al_eq(al_at(nd, 0), sym("list")):
        return xaf_bind_params_map(al_at(nd, 1), bmap)
    elif al_truthy(xaf_is_sym_node(nd)):
        s = al_at(nd, 2)
        if al_equal(s, "nil"):
            return bmap
        else:
            return map_put(bmap, s, True)
    else:
        return bmap

# Transform a `def`/`def-`/`defun`/`defun-local` parameter types, return type, and body after binding tparams/params.
# local
def xaf_xform_defun_form(nd, items, bound, flags):
    hdr_nd = xaf_item_node(head(tail(items)))
    p_it = nth(2, items)
    p_nd = xaf_item_node(p_it)
    b1 = (
        map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", {})))
        if (al_eq(al_at(hdr_nd, 0), sym("list")) and
            pairp(al_at(hdr_nd, 1)) and
            pairp(tail(al_at(hdr_nd, 1))))
        else bound
    )
    b2 = xaf_bind_param_spec(p_nd, b1)
    wchg, hdr_nd2 = xaf_t15_xform_where_hdr(hdr_nd, bound)
    pchg, p_nd2 = xaf_xform_typed_binders_node(p_nd, b1, flags)
    hdr, rest1 = xaf_skip_defun_header(tail(tail(tail(items))))
    hchg, hdr2 = xaf_xform_ret_hdr(hdr, b1, flags)
    ctrs, body = xaf_skip_defun_contracts(rest1, None)
    bchg, body2 = xaf_xform_items(body, b2, flags)
    return xaf_ret_list_if(
        (
            wchg
            if al_truthy(wchg)
            else (pchg if al_truthy(pchg) else (hchg if al_truthy(hchg) else bchg))
        ),
        cons(
            head(items),
            cons(
                (xaf_item_with_node(head(tail(items)), hdr_nd2) if al_truthy(wchg) else head(tail(items))),
                cons(
                    (xaf_item_with_node(p_it, p_nd2) if al_truthy(pchg) else p_it),
                    xaf_append(xaf_tag_t12_ret_hdr(hdr2, b1.get("__xaf_types__")), xaf_append(ctrs, body2))
                )
            )
        ),
        al_at(nd, 2),
        nd
    )

# Transform a `(module name ...)` body with module-scoped macros, types, and optional fold context.
# local
def xaf_xform_module_form(nd, items, bound, flags):
    modn = xaf_sym_low(xaf_item_node(head(tail(items))))
    mmacs = xaf_collect_mod_macs(tail(tail(items)), None)
    mtypes = bound.get("__xaf_mtypes__")
    mb00 = xaf_add_mac_names(None, mmacs, bound)
    mb0 = (
        map_put(mb00, "__xaf_types__", mtypes.get(modn))
        if ((not (modn is None)) and (not (mtypes is None)) and (modn in mtypes))
        else mb00
    )
    if al_truthy(al_at(flags, 4)):
        mmods = bound.get("__xaf_mmods__")
        mexports = bound.get("__xaf_mexports__")
        ftd = bound.get("__xaf_file_topdefs__")
        mfctx = xaf_build_fold_ctx_init(tail(tail(items)), True, ftd)
        maconf = xaf_collect_alias_conflicts(tail(tail(items)), mmods, {})
        mb = map_put(mb0, "__xaf_fold_ctx__", mfctx)
        chg, b2 = xaf_xform_scope_items(tail(tail(items)), mb, flags, mmods, mexports, maconf, None, None)
        return xaf_ret_list_if(chg, cons(head(items), cons(head(tail(items)), b2)), al_at(nd, 2), nd)
    else:
        chg, b2 = xaf_xform_decl_items(tail(tail(items)), mb0, flags, None, None)
        return xaf_ret_list_if(chg, cons(head(items), cons(head(tail(items)), b2)), al_at(nd, 2), nd)

# Transform a `(mv-let ...)` or `(bind ...)` form, formatting typed binders and extending bound for the body.
# local
def xaf_xform_mvlet_form(nd, items, bound, flags):
    v_it = head(tail(items))
    v_nd = xaf_item_node(v_it)
    b2 = xaf_bind_params_map(al_at(v_nd, 1), bound)
    vchg, v_nd2 = xaf_xform_typed_binders_node(v_nd, bound, flags)
    chg1, p2 = xaf_xform_node(xaf_item_node(nth(2, items)), bound, flags)
    chg2, bd2 = xaf_xform_items(tail(tail(tail(items))), b2, flags)
    return xaf_finish_list_node((vchg if al_truthy(vchg) else (chg1 if al_truthy(chg1) else chg2)), cons(
        head(items),
        cons(
            (xaf_item_with_node(v_it, v_nd2) if al_truthy(vchg) else v_it),
            cons((xaf_item_with_node(nth(2, items), p2) if al_truthy(chg1) else nth(2, items)), bd2)
        )
    ), al_at(nd, 2), nd, bound, flags)

# Dispatch lexical-scope-aware AST transformations across all Alien special forms and function calls.
def xaf_xform_node_inner(nd, bound, flags):
    k = al_at(nd, 0)
    if (not al_eq(k, sym("list"))):
        return (None, nd)
    else:
        items = al_at(nd, 1)
        if (items is None):
            return (None, nd)
        else:
            hn = xaf_sym_low(xaf_item_node(head(items)))
            if ((hn is None) or al_num_eq(al_len(hn), 0)):
                return xaf_xform_call_default(nd, items, bound, flags)
            else:
                c0 = al_at(hn, 0)
                if (al_truthy(xaf_skip_head_p(hn, c0)) or
                    al_truthy(xaf_is_user_mac_p(hn, bound)) or
                    (al_truthy(al_at(flags, 4)) and
                        (al_equal(hn, "requires") or
                            al_equal(hn, "ensures") or
                            al_equal(hn, "decreases") or
                            al_equal(hn, "invariant") or
                            al_truthy(xaf_is_t1_active_head_p(hn, bound))))):
                    return (None, nd)
                else:
                    __xar_case_k = c0
                    if al_equal(__xar_case_k, 100):
                        if (al_truthy(xaf_defun_head_p(hn)) and
                            (xaf_list_len(items) >= 4) and
                            al_truthy(xaf_param_spec_node_p(xaf_item_node(nth(2, items))))):
                            return xaf_xform_defun_form(nd, items, bound, flags)
                        elif al_equal(hn, "defstruct"):
                            if al_truthy(xaf_decl_shadowed_p(hn, bound)):
                                return (None, nd)
                            else:
                                return xaf_xform_struct_form(nd, items, bound, flags)
                        elif al_equal(hn, "data"):
                            if al_truthy(xaf_decl_shadowed_p(hn, bound)):
                                return (None, nd)
                            else:
                                return xaf_xform_data_form(nd, items, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 110):
                        if al_equal(hn, "newtype"):
                            if al_truthy(xaf_decl_shadowed_p(hn, bound)):
                                return (None, nd)
                            else:
                                return xaf_t21a_xform_newtype(nd, items, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 115):
                        if al_equal(hn, "struct"):
                            if al_truthy(xaf_decl_shadowed_p(hn, bound)):
                                return (None, nd)
                            else:
                                return xaf_xform_struct_form(nd, items, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 109):
                        if (al_equal(hn, "module") and (xaf_list_len(items) >= 3)):
                            return xaf_xform_module_form(nd, items, bound, flags)
                        elif (al_equal(hn, "mv-let") and
                            (xaf_list_len(items) >= 4) and
                            al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                            return xaf_xform_mvlet_form(nd, items, bound, flags)
                        elif (al_equal(hn, "match") and (xaf_list_len(items) >= 2)):
                            chg1, s2 = xaf_xform_node(xaf_item_node(head(tail(items))), bound, flags)
                            chg2, c2 = xaf_xform_match_cls(tail(tail(items)), bound, flags, None, None)
                            return xaf_finish_list_node((chg1 if al_truthy(chg1) else chg2), cons(head(items), cons(xaf_item_with_node(head(tail(items)), s2), c2)), al_at(nd, 2), nd, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 108):
                        if ((al_equal(hn, "let") or al_equal(hn, "let*")) and (xaf_list_len(items) >= 3)):
                            return xaf_xform_let_form(nd, hn, bound, flags)
                        elif (al_equal(hn, "lambda") and
                            (xaf_list_len(items) >= 3) and
                            al_truthy(xaf_param_spec_node_p(xaf_item_node(head(tail(items)))))):
                            p_it = head(tail(items))
                            p_nd = xaf_item_node(p_it)
                            b2 = xaf_bind_param_spec(p_nd, bound)
                            pchg, p_nd2 = xaf_xform_typed_binders_node(p_nd, bound, flags)
                            lhdr, lbody = xaf_skip_lambda_header(tail(tail(items)))
                            hchg, lhdr2 = xaf_xform_ret_hdr(lhdr, bound, flags)
                            chg, bd2 = xaf_xform_items(lbody, b2, flags)
                            any = (pchg if al_truthy(pchg) else (hchg if al_truthy(hchg) else chg))
                            return xaf_finish_list_node(any, cons(
                                head(items),
                                cons(
                                    (xaf_item_with_node(p_it, p_nd2) if al_truthy(pchg) else p_it),
                                    xaf_append(
                                        (xaf_tag_t12_ret_hdr(lhdr2, bound.get("__xaf_types__")) if al_truthy(any) else lhdr2),
                                        bd2
                                    )
                                )
                            ), al_at(nd, 2), nd, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 112):
                        if al_equal(hn, "pack-dyn"):
                            return xaf_t18b_xform_pack(nd, items, bound, flags)
                        elif (al_equal(hn, "par-let") and (xaf_list_len(items) >= 3)):
                            return xaf_xform_let_form(nd, hn, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 98):
                        if (al_equal(hn, "bind") and
                            (xaf_list_len(items) >= 4) and
                            al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))):
                            return xaf_xform_mvlet_form(nd, items, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 105):
                        if al_equal(hn, "if"):
                            return xaf_xform_if_form(nd, bound, flags)
                        elif (al_equal(hn, "if-some") or al_equal(hn, "if-match")):
                            return xaf_t18_xform_form(nd, hn, items, bound, flags)
                        elif (al_equal(hn, "impl") and (bound.get(hn) is None) and (xaf_list_len(items) >= 2)):
                            return xaf_xform_trait_impl_form(nd, hn, items, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 119):
                        if (al_equal(hn, "when-some") or al_equal(hn, "when-match")):
                            return xaf_t18_xform_form(nd, hn, items, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 116):
                        if (al_equal(hn, "trait") and (bound.get(hn) is None) and (xaf_list_len(items) >= 2)):
                            return xaf_xform_trait_impl_form(nd, hn, items, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 99):
                        if al_equal(hn, "cond"):
                            chg, cls2 = xaf_xform_clauses(None, tail(items), bound, flags, None, None)
                            return xaf_finish_list_node(chg, cons(head(items), cls2), al_at(nd, 2), nd, bound, flags)
                        elif (al_equal(hn, "case") and (xaf_list_len(items) >= 2)):
                            chg1, k2 = xaf_xform_node(xaf_item_node(head(tail(items))), bound, flags)
                            chg2, c2 = xaf_xform_clauses(True, tail(tail(items)), bound, flags, None, None)
                            return xaf_finish_list_node((chg1 if al_truthy(chg1) else chg2), cons(head(items), cons(xaf_item_with_node(head(tail(items)), k2), c2)), al_at(nd, 2), nd, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 114):
                        if al_equal(hn, "recv-match"):
                            chg, c2 = xaf_xform_match_cls(tail(items), bound, flags, None, None)
                            return xaf_finish_list_node(chg, cons(head(items), c2), al_at(nd, 2), nd, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 45):
                        if (al_equal(hn, "->>") and pairp(tail(items))):
                            chg1, init2 = xaf_xform_node(xaf_item_node(head(tail(items))), bound, flags)
                            chg2, steps2 = xaf_xform_thread_steps(tail(tail(items)), bound, flags, None, None)
                            return xaf_finish_list_node((chg1 if al_truthy(chg1) else chg2), cons(
                                head(items),
                                cons(
                                    (xaf_item_with_node(head(tail(items)), init2) if al_truthy(chg1) else head(tail(items))),
                                    steps2
                                )
                            ), al_at(nd, 2), nd, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    elif al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 111):
                        if (al_truthy(al_at(flags, 3)) and
                            (al_equal(hn, "and") or al_equal(hn, "or")) and
                            (not (hn in bound)) and
                            pairp(tail(items))):
                            achg, a2 = xaf_xform_items(tail(items), bound, flags)
                            fchg, flat_a, ftrail = xaf_flatten_andor_items(a2, hn, None, None, al_at(nd, 2), None)
                            return xaf_finish_list_node((achg if al_truthy(achg) else fchg), cons(head(items), flat_a), ftrail, nd, bound, flags)
                        else:
                            return xaf_xform_call_default(nd, items, bound, flags)
                    else:
                        return xaf_xform_call_default(nd, items, bound, flags)

# Splice nested same-operator `(and ...)` or `(or ...)` children while preserving comments and skipping 0-arg forms.
def xaf_flatten_andor_items(items, op, acc, acc_trail, orig_trail, chg):
    if (items is None):
        return (chg, reverse(acc), xaf_append(acc_trail, orig_trail))
    else:
        it = head(items)
        nd = xaf_item_node(it)
        if (al_equal(xaf_list_head_low(nd), op) and pairp(tail(al_at(nd, 1)))):
            cargs = tail(al_at(nd, 1))
            lead = xaf_append(xaf_strip_blank_triv(xaf_item_triv(it), None), xaf_item_extra_cmts(head(al_at(nd, 1))))
            eol = xaf_item_eol(it)
            cargs2 = (cargs if (lead is None) else cons(xaf_prepend_triv_to_item(lead, head(cargs)), tail(cargs)))
            ctrail0 = xaf_strip_blank_triv(al_at(nd, 2), None)
            ctrail = (xaf_append(ctrail0, [cons(sym("cmt"), eol)]) if (al_len(eol) > 0) else ctrail0)
            rem = tail(items)
            if (pairp(rem) and (not (ctrail is None))):
                return xaf_flatten_andor_items(cons(xaf_prepend_triv_to_item(ctrail, head(rem)), tail(rem)), op, xaf_rev_append(cargs2, acc), acc_trail, orig_trail, True)
            else:
                return xaf_flatten_andor_items(rem, op, xaf_rev_append(cargs2, acc), xaf_append(acc_trail, ctrail), orig_trail, True)
        else:
            return xaf_flatten_andor_items(tail(items), op, cons(it, acc), acc_trail, orig_trail, chg)

