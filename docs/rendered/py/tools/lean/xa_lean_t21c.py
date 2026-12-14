# [Alien pure view (python) | 66 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Surface parse node cap per linear length expression (Wave-T21 Section 4.2).
def xal_t21c_max_nodes() -> int:
    return 32

# Surface parse nesting depth cap per linear length expression.
def xal_t21c_max_depth() -> int:
    return 8

# Distinct length variable cap per linear length expression.
def xal_t21c_max_vars() -> int:
    return 8

# Surface literal and final canonical coefficient bound ([-1048576, 1048576]).
def xal_t21c_max_lit() -> int:
    return 1048576

# Intermediate exact arithmetic work bound ([-2^30, 2^30]).
def xal_t21c_max_work() -> int:
    return 1073741824

# True when a type-position length expression is a compound list rather than an atom.
def xal_t21c_lin_shape_p(x: Any) -> bool:
    return (
        (
            (
                symbolp(head(x)) and
                (al_bool((not (head(x) is None))) and al_bool((not al_eq(head(x), True))))
            )
            if al_truthy(xal_proper_list_p(x))
            else None
        )
        if pairp(x)
        else None
    )

# Build a C10 fail-closed diagnostic for an unmodelled linear-length obligation.
def xal_t21c_c10(ctx: str, reason: str) -> tuple[bool, Any]:
    return cons(None, ("Unmodelled length obligation in " + ctx + ": " + reason))

# Test whether an exact integer lies within [-lim, lim].
# local
def xal_t21c_in_bound_p(v: Any, lim: int) -> bool:
    return (al_bool((v >= (0 - lim))) and al_bool((v <= lim)))

# Compare two symbols by lowercased string name.
# local
def xal_t21c_sym_lt_p(a: str, b: str) -> bool:
    sa = string_downcase(str(a))
    sb = string_downcase(str(b))
    return xal_t12_str_lt_loop(sa, sb, 0, al_len(sa), al_len(sb))

# Merge two sorted (sym . coeff) lists with exact addition, checking intermediate bounds.
# local
def xal_t21c_merge_terms(as_: Any, bs: Any, acc: list[Any]) -> tuple[bool, Any]:
    if ((as_ is None) and (bs is None)):
        return cons(True, reverse(acc))
    elif (as_ is None):
        return cons(True, xal_rev_append(acc, bs))
    elif (bs is None):
        return cons(True, xal_rev_append(acc, as_))
    else:
        a = head(as_)
        b = head(bs)
        va = head(a)
        vb = head(b)
        if al_eq(va, vb):
            c = (tail(a) + tail(b))
            if (not al_truthy(xal_t21c_in_bound_p(c, xal_t21c_max_work()))):
                return cons(None, "budget")
            else:
                return xal_t21c_merge_terms(tail(as_), tail(bs), (acc if al_num_eq(c, 0) else cons(cons(va, c), acc)))
        elif al_truthy(xal_t21c_sym_lt_p(va, vb)):
            return xal_t21c_merge_terms(tail(as_), bs, cons(a, acc))
        else:
            return xal_t21c_merge_terms(as_, tail(bs), cons(b, acc))

# Scale every coefficient in a term list by non-negative integer k.
# local
def xal_t21c_scale_terms(ts: Any, k: Any, acc: list[Any]) -> tuple[bool, Any]:
    if (ts is None):
        return cons(True, reverse(acc))
    elif al_num_eq(k, 0):
        return cons(True, None)
    else:
        c = (tail(head(ts)) * k)
        if (not al_truthy(xal_t21c_in_bound_p(c, xal_t21c_max_work()))):
            return cons(None, "budget")
        else:
            return xal_t21c_scale_terms(tail(ts), k, cons(cons(head(head(ts)), c), acc))

# Negate every coefficient in a term list, checking intermediate bounds.
# local
def xal_t21c_neg_terms(ts: Any, acc: list[Any]) -> tuple[bool, Any]:
    if (ts is None):
        return cons(True, reverse(acc))
    else:
        c = (0 - tail(head(ts)))
        if (not al_truthy(xal_t21c_in_bound_p(c, xal_t21c_max_work()))):
            return cons(None, "budget")
        else:
            return xal_t21c_neg_terms(tail(ts), cons(cons(head(head(ts)), c), acc))

# Add two canonical linear forms (c0 . terms) within intermediate work and variable caps.
# local
def xal_t21c_lin_add(l1: Any, l2: Any) -> tuple[bool, Any]:
    c0 = (head(l1) + head(l2))
    if (not al_truthy(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))):
        return cons(None, "budget")
    else:
        return xal_let_ok(
            (ts(xal_t21c_merge_terms(tail(l1), tail(l2), None)))(),
            (
                cons(None, "budget")
                if (xal_proper_list_len(ts) > xal_t21c_max_vars())
                else cons(True, cons(c0, ts))
            )
        )

# Subtract canonical linear form l2 from l1.
# local
def xal_t21c_lin_sub(l1: Any, l2: Any) -> tuple[bool, Any]:
    c0 = (0 - head(l2))
    if (not al_truthy(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))):
        return cons(None, "budget")
    else:
        return xal_let_ok((nts(xal_t21c_neg_terms(tail(l2), None)))(), xal_t21c_lin_add(l1, cons(c0, nts)))

# Scale canonical linear form l by non-negative integer k.
# local
def xal_t21c_lin_scale(l: Any, k: Any) -> tuple[bool, Any]:
    c0 = (head(l) * k)
    if (not al_truthy(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))):
        return cons(None, "budget")
    else:
        return xal_let_ok((ts(xal_t21c_scale_terms(tail(l), k, None)))(), cons(True, cons(c0, ts)))

# Check that every final canonical coefficient lies within [-1048576, 1048576].
# local
def xal_t21c_canon_bounds_ok_p(ts: Any) -> bool:
    if (ts is None):
        return True
    elif (not al_truthy(xal_t21c_in_bound_p(tail(head(ts)), xal_t21c_max_lit()))):
        return None
    else:
        return xal_t21c_canon_bounds_ok_p(tail(ts))

# Parse + operands and accumulate their canonical sum and AST node count.
# local
def xal_t21c_parse_sum(args: Any, tparams: Any, depth: int, nodes: int, acc: Any, root: Any) -> tuple[bool, Any]:
    if (args is None):
        return cons(True, cons(acc, nodes))
    else:
        return xal_let_ok(
            (r(xal_t21c_parse_rec(head(args), tparams, depth, nodes, root)))(),
            (
                lambda sr:
                    (
                        cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
                        if (head(sr) is None)
                        else xal_t21c_parse_sum(tail(args), tparams, depth, tail(r), tail(sr), root)
                    )
            )(xal_t21c_lin_add(acc, head(r)))
        )

# Parse (* a b): at least one operand must be a non-negative integer literal within budget.
# local
def xal_t21c_parse_mul(a: Any, b: Any, tparams: Any, depth: int, nodes: int, root: Any) -> tuple[bool, Any]:
    a_lit = (numberp(a) and al_bool((not f64p(a))))
    b_lit = (numberp(b) and al_bool((not f64p(b))))
    if ((not al_truthy(a_lit)) and (not al_truthy(b_lit))):
        return cons(
            None,
            ("Type error: nonlinear length " + format_sexp(root) + ": a length may multiply a variable only by a non-negative integer literal")
        )
    elif ((al_truthy(a_lit) and (a < 0)) or (al_truthy(b_lit) and (b < 0))):
        return cons(
            None,
            ("Type error: nonlinear length " + format_sexp(root) + ": a length may multiply a variable only by a non-negative integer literal")
        )
    elif ((al_truthy(a_lit) and (a > xal_t21c_max_lit())) or
        (al_truthy(b_lit) and (b > xal_t21c_max_lit()))):
        return cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
    elif al_truthy(a_lit):
        return xal_let_ok(
            (r(xal_t21c_parse_rec(b, tparams, depth, al_wrap((nodes + 1)), root)))(),
            (
                lambda sr:
                    (
                        cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
                        if (head(sr) is None)
                        else cons(True, cons(tail(sr), tail(r)))
                    )
            )(xal_t21c_lin_scale(head(r), a))
        )
    else:
        return xal_let_ok(
            (r(xal_t21c_parse_rec(a, tparams, depth, al_wrap((nodes + 1)), root)))(),
            (
                lambda sr:
                    (
                        cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
                        if (head(sr) is None)
                        else cons(True, cons(tail(sr), tail(r)))
                    )
            )(xal_t21c_lin_scale(head(r), b))
        )

# Recursively parse and fold one length expression under node and depth caps.
# local
def xal_t21c_parse_rec(e: Any, tparams: Any, depth: int, nodes: int, root: Any) -> tuple[bool, Any]:
    n1 = al_wrap((nodes + 1))
    if ((depth > xal_t21c_max_depth()) or (n1 > xal_t21c_max_nodes())):
        return cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
    elif f64p(e):
        return cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
    elif numberp(e):
        if (e < 0):
            return cons(None, ("Type error: length " + format_sexp(e) + " is negative"))
        elif (e > xal_t21c_max_lit()):
            return cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
        else:
            return cons(True, cons(cons(e, None), n1))
    elif (symbolp(e) and (not (e is None)) and (not al_eq(e, True)) and (not al_eq(e, sym("_")))):
        if (not (member(e, tparams) is None)):
            return cons(True, cons(cons(0, [cons(e, 1)]), n1))
        else:
            return cons(None, ("Type error: undeclared length parameter " + str(e)))
    elif (not al_truthy(xal_t21c_lin_shape_p(e))):
        return cons(None, ("Type error: invalid length expression " + format_sexp(e)))
    else:
        op = head(e)
        args = tail(e)
        argc = xal_proper_list_len(args)
        d1 = al_wrap((depth + 1))
        if al_eq(op, sym("+")):
            if ((argc < 2) or (argc > 8)):
                return cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
            else:
                return xal_t21c_parse_sum(args, tparams, d1, n1, cons(0, None), root)
        elif al_eq(op, sym("-")):
            if (not al_num_eq(argc, 2)):
                return cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
            else:
                return xal_let_ok(
                    (r1(xal_t21c_parse_rec(nth(0, args), tparams, d1, n1, root)))(r2(xal_t21c_parse_rec(nth(1, args), tparams, d1, tail(r1), root))),
                    (
                        lambda sr:
                            (
                                cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
                                if (head(sr) is None)
                                else cons(True, cons(tail(sr), tail(r2)))
                            )
                    )(xal_t21c_lin_sub(head(r1), head(r2)))
                )
        elif al_eq(op, sym("*")):
            if (not al_num_eq(argc, 2)):
                return cons(None, ("Type error: length " + format_sexp(root) + " exceeds the length budget"))
            else:
                return xal_t21c_parse_mul(nth(0, args), nth(1, args), tparams, d1, n1, root)
        else:
            return cons(
                None,
                ("Type error: " + str(op) + " is not a length operator; lengths use +, - and * by an integer literal")
            )

# Parse and canonicalize a surface length expression, enforcing final bounds and non-negative constants.
def xal_t21c_parse_lin(expr: Any, tparams: Any) -> tuple[bool, Any]:
    return xal_let_ok(
        (r(xal_t21c_parse_rec(expr, tparams, 0, 0, expr)))(),
        (
            lambda lin:
                (
                    lambda c0:
                        (
                            lambda ts:
                                (cons(None, ("Type error: length " + format_sexp(expr) + " exceeds the length budget")) if ((not al_truthy(xal_t21c_in_bound_p(c0, xal_t21c_max_lit()))) or
                                    (not al_truthy(xal_t21c_canon_bounds_ok_p(ts))) or
                                    (xal_proper_list_len(ts) > xal_t21c_max_vars())) else (cons(None, ("Type error: length " + format_sexp(expr) + " is negative")) if ((ts is None) and (c0 < 0)) else cons(True, lin)))
                        )(tail(lin))
                )(head(lin))
        )(head(r))
    )

# Collect all 0-arity type-parameter symbols from tmap for type-expression validation.
# local
def xal_t21c_tmap_zero_syms(ks: Any, tmap: Any, acc: list[Any]) -> list[Any]:
    if (not pairp(ks)):
        return acc
    else:
        return xal_t21c_tmap_zero_syms(tail(ks), tmap, (cons(head(ks), acc) if al_truthy(xal_tmap_entry_is_zero_p(tmap.get(head(ks)))) else acc))

# True when x is a valid compound linear length slot under tmap (admitted by xal-t12-vlen-slot-ok-p).
def xal_t21c_lin_slot_ok_p(x: Any, tmap: Any) -> bool:
    if (not al_truthy(xal_t21c_lin_shape_p(x))):
        return None
    else:
        tps = (None if (tmap is None) else xal_t21c_tmap_zero_syms(map_keys(tmap), tmap, None))
        return al_bool((not (head(xal_t21c_parse_lin(x, tps)) is None)))

# True when a type expression contains a compound linear vector length anywhere (used to fail closed on let/mv-let).
def xal_t21c_type_has_lin_p(ty: Any) -> bool:
    if (not pairp(ty)):
        return None
    elif (not al_truthy(xal_proper_list_p(ty))):
        return None
    elif al_truthy((
        lambda p:
            (xal_t21c_lin_shape_p(tail(p)) if (not (p is None)) else None)
    )(xal_t12_vec_type_parts(ty))):
        return True
    else:
        return xal_t21c_list_has_lin_p(tail(ty))

# True when any element of a type-argument list contains a compound linear vector length.
# local
def xal_t21c_list_has_lin_p(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t21c_type_has_lin_p(head(xs))):
        return True
    else:
        return xal_t21c_list_has_lin_p(tail(xs))

# True when a length slot is a literal, symbolic variable, or compound linear expression.
def xal_t21c_len_slot_k_p(x: Any) -> bool:
    return (
        True
        if (not (xal_vec_len_lit_p(x) is None))
        else al_or(xal_t12_len_sym_p(x), lambda: xal_t21c_lin_shape_p(x))
    )

# True when any parameter or return type has a compound length slot.
def xal_t21c_sig_has_compound_p(types: Any, rawret: Any) -> bool:
    if pairp(types):
        p = xal_t12_vec_type_parts(head(types))
        if ((not (p is None)) and al_truthy(xal_t21c_lin_shape_p(tail(p)))):
            return True
        else:
            return xal_t21c_sig_has_compound_p(tail(types), rawret)
    else:
        p = xal_t12_vec_type_parts(rawret)
        return (xal_t21c_lin_shape_p(tail(p)) if (not (p is None)) else None)

# True when canonical form c0 + sum(ci * vi) is syntactically non-negative.
# local
def xal_t21c_nonneg_syn_p(lin: Any) -> bool:
    return (xal_t21c_coeffs_nonneg_p(tail(lin)) if (head(lin) >= 0) else None)

# True when every coefficient in a canonical term list is non-negative.
# local
def xal_t21c_coeffs_nonneg_p(ts: Any) -> bool:
    if (ts is None):
        return True
    elif (tail(head(ts)) < 0):
        return None
    else:
        return xal_t21c_coeffs_nonneg_p(tail(ts))

# Build a positive Alien arithmetic term for (v . c) with c > 0 using anchor-expr.
# local
def xal_t21c_pos_term_expr(c: Any, aexpr: Any) -> Any:
    if al_num_eq(c, 1):
        return aexpr
    else:
        return [sym("*"), c, aexpr]

# Partition canonical terms into positive and negated-negative Alien arithmetic operand lists.
# local
def xal_t21c_split_expr_terms(ts: Any, amap: dict[Any, Any], pos: list[Any], neg: list[Any]) -> tuple[Any, Any]:
    if (ts is None):
        return cons(reverse(pos), reverse(neg))
    else:
        v = head(head(ts))
        c = tail(head(ts))
        ae = al_at(amap.get(v), 2)
        if (c > 0):
            return xal_t21c_split_expr_terms(tail(ts), amap, cons(xal_t21c_pos_term_expr(c, ae), pos), neg)
        else:
            return xal_t21c_split_expr_terms(tail(ts), amap, pos, cons(xal_t21c_pos_term_expr((0 - c), ae), neg))

# Fold a non-empty list of Alien terms into binary + expressions.
# local
def xal_t21c_fold_plus(xs: Any) -> Any:
    if (xs is None):
        return 0
    elif (tail(xs) is None):
        return head(xs)
    else:
        return [sym("+"), head(xs), xal_t21c_fold_plus(tail(xs))]

# Instantiate a canonical linear form over the anchor map as an Alien arithmetic expression.
# local
def xal_t21c_subst_lin(lin: Any, amap: dict[Any, Any]) -> Any:
    c0 = head(lin)
    sp = xal_t21c_split_expr_terms(tail(lin), amap, None, None)
    pos0 = head(sp)
    neg0 = tail(sp)
    pos = (cons(c0, pos0) if (c0 > 0) else pos0)
    neg = (cons((0 - c0), neg0) if (c0 < 0) else neg0)
    if ((pos is None) and (neg is None)):
        return 0
    elif (neg is None):
        return xal_t21c_fold_plus(pos)
    elif (pos is None):
        return [sym("-"), 0, xal_t21c_fold_plus(neg)]
    else:
        return [sym("-"), xal_t21c_fold_plus(pos), xal_t21c_fold_plus(neg)]

# True when any nested (non-top-level) position carries a vector length slot (atomic or compound).
# local
def xal_t21c_nested_len_p(ty: Any, top_p: bool, tparams: Any) -> bool:
    if (not pairp(ty)):
        return None
    elif (not al_truthy(xal_proper_list_p(ty))):
        return None
    else:
        parts = xal_t12_vec_type_parts(ty)
        if ((not (parts is None)) and
            (not al_truthy(top_p)) and
            ((not (xal_vec_len_lit_p(tail(parts)) is None)) or
                al_truthy(xal_t21c_lin_shape_p(tail(parts))) or
                (symbolp(tail(parts)) and (not (member(tail(parts), tparams) is None))))):
            return True
        elif ((not (parts is None)) and al_truthy(top_p)):
            if al_equal(head(parts), "vec"):
                return xal_t21c_nested_len_p(head(tail(ty)), None, tparams)
            else:
                return None
        else:
            return xal_t21c_nested_len_list(tail(ty), tparams)

# Scan a type-argument list for nested vector length indices.
# local
def xal_t21c_nested_len_list(xs: Any, tparams: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xal_t21c_nested_len_p(head(xs), None, tparams)):
        return True
    else:
        return xal_t21c_nested_len_list(tail(xs), tparams)

# Check that no parameter or return type carries a nested length index.
# local
def xal_t21c_check_no_nested(types: Any, rawret: Any, tparams: Any) -> str | None:
    if pairp(types):
        if al_truthy(xal_t21c_nested_len_p(head(types), True, tparams)):
            return "Type error: a length index is only allowed at the top level of a parameter or return type"
        else:
            return xal_t21c_check_no_nested(tail(types), rawret, tparams)
    elif al_truthy(xal_t21c_nested_len_p(rawret, True, tparams)):
        return "Type error: a length index is only allowed at the top level of a parameter or return type"
    else:
        return None

# Parse every parameter's length slot into entries (vec pname fam op lin is-compound).
# local
def xal_t21c_collect_param_lens(names: Any, types: Any, tparams: Any, acc: list[Any]) -> tuple[bool, Any]:
    if ((not pairp(names)) or (not pairp(types))):
        return cons(True, reverse(acc))
    else:
        ty = head(types)
        parts = xal_t12_vec_type_parts(ty)
        if (parts is None):
            return xal_t21c_collect_param_lens(tail(names), tail(types), tparams, acc)
        else:
            return xal_let_ok(
                (lin(xal_t21c_parse_lin(tail(parts), tparams)))(),
                (
                    lambda fam, op:
                        xal_t21c_collect_param_lens(tail(names), tail(types), tparams, cons([head(names), fam, op, lin, xal_t21c_lin_shape_p(tail(parts))], acc))
                )(head(parts), xal_t12_family_lenop(head(parts)))
            )

# Collect distinct length variables from all parsed parameter entries and an optional return lin.
# local
def xal_t21c_collect_all_lvs(pents: Any, ret_lin: Any, acc: list[Any]) -> list[Any]:
    if pairp(pents):
        return xal_t21c_collect_all_lvs(tail(pents), ret_lin, xal_t21c_add_term_vars(tail(al_at(head(pents), 3)), acc))
    elif (not (ret_lin is None)):
        return xal_t21c_add_term_vars(tail(ret_lin), acc)
    else:
        return reverse(acc)

# Push variable names from a canonical term list onto acc without duplicates.
# local
def xal_t21c_add_term_vars(ts: Any, acc: list[Any]) -> list[Any]:
    if (ts is None):
        return acc
    else:
        v = head(head(ts))
        return xal_t21c_add_term_vars(tail(ts), (acc if (not (member(v, acc) is None)) else cons(v, acc)))

# Check whether any collected length variable clashes with an ordinary element/type variable position.
# local
def xal_t21c_check_lv_clashes(lvs: Any, types: Any, rawret: Any) -> str | None:
    if (lvs is None):
        return None
    elif al_truthy(xal_t12_lenvar_elem_clash(types, head(lvs), rawret)):
        return ("Type error: header parameter " + str(head(lvs)) + " is used as both a length variable and an element type variable")
    else:
        return xal_t21c_check_lv_clashes(tail(lvs), types, rawret)

# Count how many parameter length entries mention variable v.
# local
def xal_t21c_count_var_params(pents: Any, v: Any, n: int) -> int:
    if (pents is None):
        return n
    else:
        has_v = al_bool((not (assoc(v, tail(al_at(head(pents), 3))) is None)))
        return xal_t21c_count_var_params(tail(pents), v, (al_wrap((n + 1)) if al_truthy(has_v) else n))

# Find leftmost atomic parameter (c0=0, terms=((v . 1))) for v, preferring modelled families.
# local
def xal_t21c_find_atomic_anchor(pents: Any, v: Any, want_modelled: bool) -> Any:
    if (pents is None):
        return None
    else:
        e = head(pents)
        op = al_at(e, 2)
        lin = al_at(e, 3)
        ts = tail(lin)
        is_atom = (
            al_bool(al_num_eq(head(lin), 0)) and
            (
                pairp(ts) and
                (
                    al_bool((tail(ts) is None)) and
                    (al_eq(head(head(ts)), v) and al_bool(al_num_eq(tail(head(ts)), 1)))
                )
            )
        )
        if (al_truthy(is_atom) and ((not al_truthy(want_modelled)) or (not (op is None)))):
            return e
        else:
            return xal_t21c_find_atomic_anchor(tail(pents), v, want_modelled)

# Find a unique self-anchor parameter for v: terms=((v . k)) with k >= 1 and v in no other param.
# local
def xal_t21c_find_self_anchor(pents: Any, v: Any) -> Any:
    if (not al_num_eq(xal_t21c_count_var_params(pents, v, 0), 1)):
        return None
    else:
        return xal_t21c_find_self_anchor_loop(pents, v)

# Scan parameter entries for the unique single-variable linear entry mentioning v with k > 0.
# local
def xal_t21c_find_self_anchor_loop(pents: Any, v: Any) -> Any:
    if (pents is None):
        return None
    else:
        e = head(pents)
        ts = tail(al_at(e, 3))
        if (pairp(ts) and (tail(ts) is None) and al_eq(head(head(ts)), v) and (tail(head(ts)) > 0)):
            return e
        else:
            return xal_t21c_find_self_anchor_loop(tail(pents), v)

# Resolve the anchor for one length variable v, failing closed with C10 when unmodelled.
# local
def xal_t21c_resolve_one_anchor(v: Any, pents: Any, ctx: str) -> tuple[bool, Any]:
    mod_at = xal_t21c_find_atomic_anchor(pents, v, True)
    if (not (mod_at is None)):
        return cons(True, cons([sym("atomic"), al_at(mod_at, 0), [al_at(mod_at, 2), al_at(mod_at, 0)]], None))
    else:
        flt_at = xal_t21c_find_atomic_anchor(pents, v, None)
        if (not (flt_at is None)):
            return cons(True, cons([sym("float"), al_at(flt_at, 0), None], None))
        else:
            sa = xal_t21c_find_self_anchor(pents, v)
            if (sa is None):
                return xal_t21c_c10(ctx, ("length variable " + str(v) + " has no modelled anchor parameter"))
            else:
                pname = al_at(sa, 0)
                op = al_at(sa, 2)
                lin = al_at(sa, 3)
                c0 = head(lin)
                k = tail(head(tail(lin)))
                if (k > 1):
                    return xal_t21c_c10(ctx, ("self-anchor for " + str(v) + " requires divisibility by " + str(k)))
                elif (op is None):
                    return xal_t21c_c10(ctx, ("self-anchor for " + str(v) + " depends on an unmodelled float lane"))
                else:
                    lt = [op, pname]
                    aexpr = (lt if al_num_eq(c0, 0) else ([sym("-"), lt, c0] if (c0 > 0) else [sym("+"), lt, (0 - c0)]))
                    req = ([[sym(">="), lt, c0]] if (c0 > 0) else None)
                    return cons(True, cons([sym("self"), pname, aexpr], req))

# Resolve anchors for all length variables in a signature.
# local
def xal_t21c_build_anchors(lvs: Any, pents: Any, ctx: str, amap: dict[Any, Any], reqs: list[Any]) -> tuple[bool, Any]:
    if (lvs is None):
        return cons(True, cons(amap, reverse(reqs)))
    else:
        return xal_let_ok(
            (r(xal_t21c_resolve_one_anchor(head(lvs), pents, ctx)))(),
            xal_t21c_build_anchors(tail(lvs), pents, ctx, map_put(amap, head(lvs), head(r)), xal_rev_append(tail(r), reqs))
        )

# Verify no variable in a canonical term list depends on a float-lane anchor.
# local
def xal_t21c_check_no_float_anchor(ts: Any, amap: dict[Any, Any], ctx: str) -> tuple[bool, Any]:
    if (ts is None):
        return cons(True, None)
    else:
        v = head(head(ts))
        a = amap.get(v)
        if ((a is None) or al_eq(al_at(a, 0), sym("float"))):
            return xal_t21c_c10(ctx, ("length variable " + str(v) + " depends on an unmodelled float-lane anchor"))
        else:
            return xal_t21c_check_no_float_anchor(tail(ts), amap, ctx)

# True when parameter entry e is the atomic or self anchor for its sole variable.
# local
def xal_t21c_is_anchor_param_p(e: Any, amap: dict[Any, Any]) -> bool:
    ts = tail(al_at(e, 3))
    v = (head(head(ts)) if (pairp(ts) and (tail(ts) is None)) else None)
    a = (None if (v is None) else amap.get(v))
    return (al_bool((not (a is None))) and al_eq(al_at(a, 1), al_at(e, 0)))

# Emit implicit linear entry preconditions for each parameter length entry.
# local
def xal_t21c_emit_param_facts(pents: Any, amap: dict[Any, Any], ctx: str, acc: list[Any]) -> tuple[bool, Any]:
    if (pents is None):
        return cons(True, reverse(acc))
    else:
        e = head(pents)
        pname = al_at(e, 0)
        fam = al_at(e, 1)
        op = al_at(e, 2)
        lin = al_at(e, 3)
        is_cmp = al_at(e, 4)
        if (op is None):
            if al_truthy(is_cmp):
                return xal_t21c_c10(ctx, ("compound length on unmodelled float lane " + fam))
            else:
                return xal_t21c_emit_param_facts(tail(pents), amap, ctx, acc)
        elif ((tail(lin) is None) and (not al_truthy(is_cmp))):
            return xal_t21c_emit_param_facts(tail(pents), amap, ctx, acc)
        else:
            return xal_let_ok(
                (_f(xal_t21c_check_no_float_anchor(tail(lin), amap, ctx)))(),
                (
                    lambda expr:
                        (
                            lambda acc1:
                                (
                                    lambda acc2:
                                        xal_t21c_emit_param_facts(tail(pents), amap, ctx, acc2)
                                )((
                                        acc1
                                        if (al_truthy(xal_t21c_nonneg_syn_p(lin)) or al_truthy(xal_t21c_is_anchor_param_p(e, amap)))
                                        else cons([sym(">="), expr, 0], acc1)
                                    ))
                        )((
                                acc
                                if al_truthy(xal_t21c_is_anchor_param_p(e, amap))
                                else cons([sym("="), [op, pname], expr], acc)
                            ))
                )(xal_t21c_subst_lin(lin, amap))
            )

# Emit implicit return length obligation and any return-only L >= 0 entry guard.
# local
def xal_t21c_emit_ret_facts(rawret: Any, ret_lin: Any, amap: dict[Any, Any], ctx: str) -> tuple[bool, Any]:
    if (ret_lin is None):
        return cons(True, cons(None, None))
    else:
        parts = xal_t12_vec_type_parts(rawret)
        fam = head(parts)
        op = xal_t12_family_lenop(fam)
        is_cmp = xal_t21c_lin_shape_p(tail(parts))
        if (op is None):
            return xal_t21c_c10(ctx, ("return length on unmodelled float lane " + fam))
        elif ((tail(ret_lin) is None) and (not al_truthy(is_cmp))):
            return cons(True, cons(None, None))
        else:
            return xal_let_ok(
                (_f(xal_t21c_check_no_float_anchor(tail(ret_lin), amap, ctx)))(),
                (
                    lambda expr:
                        (
                            lambda req:
                                (lambda ens: cons(True, cons(req, ens)))([[sym("="), [op, sym("result")], expr]])
                        )((None if al_truthy(xal_t21c_nonneg_syn_p(ret_lin)) else [[sym(">="), expr, 0]]))
                )(xal_t21c_subst_lin(ret_lin, amap))
            )

# Whole-signature Pillar C length-fact builder called from xal-t12-pass when a compound length appears.
def xal_t21c_vlen_sig_facts(names: Any, types: Any, rawret: Any, tparams: Any, ctx: str) -> tuple[bool, Any]:
    nest_msg = xal_t21c_check_no_nested(types, rawret, tparams)
    if (not (nest_msg is None)):
        return cons(None, nest_msg)
    else:
        return xal_let_ok(
            (pents(xal_t21c_collect_param_lens(names, types, tparams, None)))(
                ret_lin(
                    (
                        lambda rp:
                            (cons(True, None) if (rp is None) else xal_t21c_parse_lin(tail(rp), tparams))
                    )(xal_t12_vec_type_parts(rawret))
                )
            ),
            (
                lambda lvs:
                    (
                        lambda clash:
                            (
                                cons(None, clash)
                                if (not (clash is None))
                                else xal_let_ok(
                                    (ar(xal_t21c_build_anchors(lvs, pents, ctx, {}, None)))(
                                        preqs(xal_t21c_emit_param_facts(pents, head(ar), ctx, None)),
                                        rres(xal_t21c_emit_ret_facts(rawret, ret_lin, head(ar), ctx))
                                    ),
                                    cons(True, cons(xal_append_fast(tail(ar), xal_append_fast(preqs, head(rres))), tail(rres)))
                                )
                            )
                    )(xal_t21c_check_lv_clashes(lvs, types, rawret))
            )(xal_t21c_collect_all_lvs(pents, ret_lin, None))
        )

# Emit AVal definitions for vec-append, vec-push, vec-sub, vec-take, vec-drop and vec-tail.
# local
def xal_emit_prelude_t21c_aval() -> str:
    return bytes_concat(
        [
            "@[simp] def aVecAppend : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.vec ys => if xs.length + ys.length ≤ 33554432 then AVal.vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.i64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.i64vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.i32vec xs, AVal.i32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.i32vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.u8vec xs, AVal.u8vec ys => if xs.length + ys.length ≤ 268435456 then AVal.u8vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.f32vec xs, AVal.f32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.f32vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.f64vec xs, AVal.f64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.f64vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecPush : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, x => if xs.length + 1 ≤ 33554432 then AVal.vec (xs ++ [x]) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.int n =>\n",
            "    if -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807 then\n",
            "      if xs.length + 1 ≤ 33554432 then AVal.i64vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | AVal.i32vec xs, AVal.int n =>\n",
            "    if -2147483648 ≤ n ∧ n ≤ 2147483647 then\n",
            "      if xs.length + 1 ≤ 134217724 then AVal.i32vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"i32-range\"\n",
            "  | AVal.u8vec xs, AVal.int n =>\n",
            "    if 0 ≤ n ∧ n ≤ 255 then\n",
            "      if xs.length + 1 ≤ 268435456 then AVal.u8vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"u8-range\"\n",
            "  | AVal.f32vec xs, x =>\n",
            "    if aIsNum x then\n",
            "      if xs.length + 1 ≤ 134217724 then AVal.f32vec (xs ++ [aValToF32Bits x]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | AVal.f64vec xs, x =>\n",
            "    if aIsNum x then\n",
            "      if xs.length + 1 ≤ 33554432 then AVal.f64vec (xs ++ [aValToF64Bits x]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecSub : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.i32vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.u8vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.u8vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.f32vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.f64vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | _, _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecTake (v k : AVal) : AVal := aVecSub v (AVal.int 0) k\n",
            "@[simp] def aVecDrop (v k : AVal) : AVal := aVecSub v k (aLen v)\n",
            "@[simp] def aVecTail (v : AVal) : AVal := aVecSub v (AVal.int 1) (aLen v)\n"
        ]
    )

# Emit proved 0-sorry AVal length lemmas for aVecAppend, aVecPush and aVecSub.
# local
def xal_emit_prelude_t21c_aval_lemmas() -> str:
    return bytes_concat(
        [
            "theorem aVecAppend_vec_len (xs ys : List AVal) (h : xs.length + ys.length ≤ 33554432) :\n",
            "    aLen (aVecAppend (AVal.vec xs) (AVal.vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_i64_len (xs ys : List Int) (h : xs.length + ys.length ≤ 33554432) :\n",
            "    aLen (aVecAppend (AVal.i64vec xs) (AVal.i64vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_i32_len (xs ys : List Int) (h : xs.length + ys.length ≤ 134217724) :\n",
            "    aLen (aVecAppend (AVal.i32vec xs) (AVal.i32vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_u8_len (xs ys : List Int) (h : xs.length + ys.length ≤ 268435456) :\n",
            "    aLen (aVecAppend (AVal.u8vec xs) (AVal.u8vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecPush_vec_len (xs : List AVal) (x : AVal) (h : xs.length + 1 ≤ 33554432) :\n",
            "    aLen (aVecPush (AVal.vec xs) x) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, h, aLen]\n",
            "theorem aVecPush_i64_len (xs : List Int) (n : Int)\n",
            "    (hr : -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807) (h : xs.length + 1 ≤ 33554432) :\n",
            "    aLen (aVecPush (AVal.i64vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecPush_i32_len (xs : List Int) (n : Int)\n",
            "    (hr : -2147483648 ≤ n ∧ n ≤ 2147483647) (h : xs.length + 1 ≤ 134217724) :\n",
            "    aLen (aVecPush (AVal.i32vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecPush_u8_len (xs : List Int) (n : Int)\n",
            "    (hr : 0 ≤ n ∧ n ≤ 255) (h : xs.length + 1 ≤ 268435456) :\n",
            "    aLen (aVecPush (AVal.u8vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecSub_vec_len (xs : List AVal) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    aLen (aVecSub (AVal.vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
            "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n",
            "theorem aVecSub_i64_len (xs : List Int) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    aLen (aVecSub (AVal.i64vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
            "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n"
        ]
    )

# Emit proof-carrying checked typed vector operations and @[simp] .length lemmas discharged by omega.
# local
def xal_emit_prelude_t21c_checked() -> str:
    return bytes_concat(
        [
            "def aVecAppendChecked {α : Type} (cap : Int) (xs ys : List α)\n",
            "    (_h_size : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs ++ ys\n",
            "@[simp] theorem aVecAppendChecked_length {α : Type} (cap : Int) (xs ys : List α)\n",
            "    (h : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap) :\n",
            "    (aVecAppendChecked cap xs ys h).length = xs.length + ys.length := by\n",
            "  simp [aVecAppendChecked]\n",
            "def aVecPushChecked {α : Type} (cap : Int) (xs : List α) (x : α)\n",
            "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs ++ [x]\n",
            "@[simp] theorem aVecPushChecked_length {α : Type} (cap : Int) (xs : List α) (x : α)\n",
            "    (h : Int.ofNat xs.length + 1 ≤ cap) :\n",
            "    (aVecPushChecked cap xs x h).length = xs.length + 1 := by\n",
            "  simp [aVecPushChecked]\n",
            "def aVecPushIntChecked (cap lo hi : Int) (xs : List Int) (x : Int)\n",
            "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega))\n",
            "    (_h_elem : lo ≤ x ∧ x ≤ hi := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List Int :=\n",
            "  xs ++ [x]\n",
            "@[simp] theorem aVecPushIntChecked_length (cap lo hi : Int) (xs : List Int) (x : Int)\n",
            "    (hs : Int.ofNat xs.length + 1 ≤ cap) (he : lo ≤ x ∧ x ≤ hi) :\n",
            "    (aVecPushIntChecked cap lo hi xs x hs he).length = xs.length + 1 := by\n",
            "  simp [aVecPushIntChecked]\n",
            "def aVecSubChecked {α : Type} (xs : List α) (lo hi : Int)\n",
            "    (_h_bounds : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  (xs.drop lo.toNat).take (hi - lo).toNat\n",
            "@[simp] theorem aVecSubChecked_length {α : Type} (xs : List α) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    (aVecSubChecked xs lo hi h).length = (hi - lo).toNat := by\n",
            "  simp only [aVecSubChecked, List.length_take, List.length_drop]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
            "def aVecTakeChecked {α : Type} (xs : List α) (k : Int)\n",
            "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.take k.toNat\n",
            "@[simp] theorem aVecTakeChecked_length {α : Type} (xs : List α) (k : Int)\n",
            "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
            "    (aVecTakeChecked xs k h).length = k.toNat := by\n",
            "  simp only [aVecTakeChecked, List.length_take]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
            "def aVecDropChecked {α : Type} (xs : List α) (k : Int)\n",
            "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.drop k.toNat\n",
            "@[simp] theorem aVecDropChecked_length {α : Type} (xs : List α) (k : Int)\n",
            "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
            "    (aVecDropChecked xs k h).length = xs.length - k.toNat := by\n",
            "  simp only [aVecDropChecked, List.length_drop]\n",
            "def aVecTailChecked {α : Type} (xs : List α)\n",
            "    (_h_nonempty : 1 ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.drop 1\n",
            "@[simp] theorem aVecTailChecked_length {α : Type} (xs : List α)\n",
            "    (h : 1 ≤ Int.ofNat xs.length) :\n",
            "    (aVecTailChecked xs h).length = xs.length - 1 := by\n",
            "  simp only [aVecTailChecked, List.length_drop]\n"
        ]
    )

# Concatenates all Pillar C prelude definitions and proved 0-sorry lemmas.
def xal_emit_prelude_t21c() -> str:
    return bytes_concat([xal_emit_prelude_t21c_aval(), xal_emit_prelude_t21c_aval_lemmas(), xal_emit_prelude_t21c_checked()])

# Export list of all Pillar C prelude declarations re-exported into each self-test namespace.
def xal_emit_prelude_t21c_exports() -> str:
    return bytes_concat(
        [
            " aVecAppend aVecPush aVecSub aVecTake aVecDrop aVecTail ",
            "aVecAppend_vec_len aVecAppend_i64_len aVecAppend_i32_len aVecAppend_u8_len ",
            "aVecPush_vec_len aVecPush_i64_len aVecPush_i32_len aVecPush_u8_len ",
            "aVecSub_vec_len aVecSub_i64_len ",
            "aVecAppendChecked aVecAppendChecked_length aVecPushChecked aVecPushChecked_length ",
            "aVecPushIntChecked aVecPushIntChecked_length aVecSubChecked aVecSubChecked_length ",
            "aVecTakeChecked aVecTakeChecked_length aVecDropChecked aVecDropChecked_length ",
            "aVecTailChecked aVecTailChecked_length"
        ]
    )

# True when a typed function body contains a proof-carrying Pillar C checked vector call.
def xal_t21c_checked_body_p(s: str) -> bool:
    return al_or(
        xal_str_contains_p(s, "aVecAppendChecked"),
        lambda: al_or(
            xal_str_contains_p(s, "aVecPushChecked"),
            lambda: al_or(
                xal_str_contains_p(s, "aVecPushIntChecked"),
                lambda: al_or(
                    xal_str_contains_p(s, "aVecSubChecked"),
                    lambda: al_or(
                        xal_str_contains_p(s, "aVecTakeChecked"),
                        lambda: al_or(
                            xal_str_contains_p(s, "aVecDropChecked"),
                            lambda: xal_str_contains_p(s, "aVecTailChecked")
                        )
                    )
                )
            )
        )
    )

# True when op is one of the six Wave-T21 Pillar C vector builtins.
def xal_t21c_vecx_op_p(op: Any) -> bool:
    return (
        al_eq(op, sym("vec-append")) or
        (
            al_eq(op, sym("vec-push")) or
            (
                al_eq(op, sym("vec-sub")) or
                (al_eq(op, sym("vec-take")) or (al_eq(op, sym("vec-drop")) or al_eq(op, sym("vec-tail"))))
            )
        )
    )

# Maximum runtime vector length cap for a typed vector kind, or 0 for unmodelled/non-vector kinds.
# local
def xal_t21c_kind_cap(k: Any) -> int:
    if (al_eq(k, sym("i64vec")) or al_eq(k, sym("bvec"))):
        return xal_i64vec_max_len()
    elif (al_eq(k, sym("i32vec")) or al_eq(k, sym("f32vec"))):
        return xal_i32vec_max_len()
    elif al_eq(k, sym("u8vec")):
        return xal_u8vec_max_len()
    else:
        return 0

# True when k is one of the five modelled typed-vector kinds (f64vec fails closed with C10).
# local
def xal_t21c_modelled_vec_kind_p(k: Any) -> bool:
    return (
        al_eq(k, sym("i64vec")) or
        (
            al_eq(k, sym("i32vec")) or
            (al_eq(k, sym("u8vec")) or (al_eq(k, sym("f32vec")) or al_eq(k, sym("bvec"))))
        )
    )

# Translate a subexpression in either contract mode (in-c = t) or typed-body mode (in-c = nil).
# local
def xal_t21c_sub(e: Any, vt: Any, tsigs: Any, tenv: Any, exp_k: Any, in_c: bool) -> Any:
    if al_truthy(in_c):
        return xal_contract_term(e, vt, tsigs, tenv, exp_k)
    else:
        return xal_typed_expr(e, vt, tsigs, tenv, None, exp_k)

# Lower (vec-push v x) onto the exact checked helper for each vector family.
# local
def xal_t21c_lower_push(v_expr: Any, x_expr: Any, rv: Any, vt: Any, tsigs: Any, tenv: Any, in_c: bool) -> Any:
    vk = head(rv)
    vs = tail(rv)
    if al_eq(vk, sym("i64vec")):
        rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, sym("int"), in_c)
        if ((rx is None) or (not al_truthy(xaln_tag_p(rx, sym("int"))))):
            return None
        elif al_truthy(xal_fix61_expr_p(x_expr, vt)):
            return cons(sym("i64vec"), ("(aVecPushChecked 33554432 " + vs + " " + tail(rx) + ")"))
        else:
            return cons(
                sym("i64vec"),
                ("(aVecPushIntChecked 33554432 (-9223372036854775808) 9223372036854775807 " + vs + " " + tail(rx) + ")")
            )
    elif al_eq(vk, sym("i32vec")):
        rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, sym("int"), in_c)
        if ((rx is None) or (not al_truthy(xaln_tag_p(rx, sym("int"))))):
            return None
        else:
            return cons(
                sym("i32vec"),
                ("(aVecPushIntChecked 134217724 (-2147483648) 2147483647 " + vs + " " + tail(rx) + ")")
            )
    elif al_eq(vk, sym("u8vec")):
        rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, sym("int"), in_c)
        if ((rx is None) or (not al_truthy(xaln_tag_p(rx, sym("int"))))):
            return None
        else:
            return cons(sym("u8vec"), ("(aVecPushIntChecked 268435456 0 255 " + vs + " " + tail(rx) + ")"))
    elif al_eq(vk, sym("f32vec")):
        fx = (
            xal_contract_as_float(x_expr, vt, tsigs, tenv)
            if al_truthy(in_c)
            else xal_typed_as_float(x_expr, vt, tsigs, tenv)
        )
        if (fx is None):
            return None
        else:
            return cons(sym("f32vec"), ("(aVecPushChecked 134217724 " + vs + " (aF32Cast " + fx + "))"))
    elif al_eq(vk, sym("bvec")):
        rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, None, in_c)
        if (rx is None):
            return None
        else:
            bx = xal_t18_box(head(rx), tail(rx))
            if (bx is None):
                return None
            else:
                return cons(sym("bvec"), ("(aVecPushChecked 33554432 " + vs + " " + bx + ")"))
    else:
        return None

# Lower any of the six Pillar C vector builtins in typed expressions or contract terms.
def xal_t21c_typed_expr(hd: str, args: Any, alen: int, vt: Any, tsigs: Any, tenv: Any, in_c: bool) -> Any:
    if (al_eq(hd, sym("vec-append")) and al_num_eq(alen, 2)):
        ra = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c)
        rb = xal_t21c_sub(nth(1, args), vt, tsigs, tenv, None, in_c)
        if ((not (ra is None)) and
            (not (rb is None)) and
            al_eq(head(ra), head(rb)) and
            al_truthy(xal_t21c_modelled_vec_kind_p(head(ra)))):
            return cons(
                head(ra),
                ("(aVecAppendChecked " + str(xal_t21c_kind_cap(head(ra))) + " " + tail(ra) + " " + tail(rb) + ")")
            )
        else:
            return None
    elif (al_eq(hd, sym("vec-push")) and al_num_eq(alen, 2)):
        rv = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c)
        if (rv is None):
            return None
        else:
            return xal_t21c_lower_push(nth(0, args), nth(1, args), rv, vt, tsigs, tenv, in_c)
    elif (al_eq(hd, sym("vec-sub")) and al_num_eq(alen, 3)):
        rv = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c)
        rlo = xal_t21c_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c)
        rhi = xal_t21c_sub(nth(2, args), vt, tsigs, tenv, sym("int"), in_c)
        if ((not (rv is None)) and
            al_truthy(xal_t21c_modelled_vec_kind_p(head(rv))) and
            (not (rlo is None)) and
            al_truthy(xaln_tag_p(rlo, sym("int"))) and
            (not (rhi is None)) and
            al_truthy(xaln_tag_p(rhi, sym("int")))):
            return cons(head(rv), ("(aVecSubChecked " + tail(rv) + " " + tail(rlo) + " " + tail(rhi) + ")"))
        else:
            return None
    elif ((al_eq(hd, sym("vec-take")) or al_eq(hd, sym("vec-drop"))) and al_num_eq(alen, 2)):
        rv = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c)
        rk = xal_t21c_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c)
        if ((not (rv is None)) and
            al_truthy(xal_t21c_modelled_vec_kind_p(head(rv))) and
            (not (rk is None)) and
            al_truthy(xaln_tag_p(rk, sym("int")))):
            return cons(
                head(rv),
                ("(" + ("aVecTakeChecked" if al_eq(hd, sym("vec-take")) else "aVecDropChecked") + " " + tail(rv) + " " + tail(rk) + ")")
            )
        else:
            return None
    elif (al_eq(hd, sym("vec-tail")) and al_num_eq(alen, 1)):
        rv = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c)
        if ((not (rv is None)) and al_truthy(xal_t21c_modelled_vec_kind_p(head(rv)))):
            return cons(head(rv), ("(aVecTailChecked " + tail(rv) + ")"))
        else:
            return None
    else:
        return None

# Infer the vector kind of a simple expression during the standalone safety audit.
# local
def xal_t21c_audit_vec_kind(e: Any, vt: Any) -> Any:
    if symbolp(e):
        return vt.get(e)
    elif (pairp(e) and al_truthy(xal_proper_list_p(e)) and symbolp(head(e))):
        h = head(e)
        if (al_eq(h, sym("i64-vec-make")) or
            al_eq(h, sym("i64-vec-from-list")) or
            al_eq(h, sym("i64-vec-set"))):
            return sym("i64vec")
        elif (al_eq(h, sym("i32-vec-make")) or
            al_eq(h, sym("i32-vec-from-list")) or
            al_eq(h, sym("i32-vec-set")) or
            al_eq(h, sym("i32-vec-add"))):
            return sym("i32vec")
        elif (al_eq(h, sym("u8-vec-make")) or
            al_eq(h, sym("u8-vec-from-list")) or
            al_eq(h, sym("u8-vec-set")) or
            al_eq(h, sym("u8-vec-set-u16")) or
            al_eq(h, sym("u8-vec-set-u32")) or
            al_eq(h, sym("u8-vec-set-u56")) or
            al_eq(h, sym("u8-vec-copy")) or
            al_eq(h, sym("u8-vec-fill"))):
            return sym("u8vec")
        elif (al_eq(h, sym("f32-vec-make")) or
            al_eq(h, sym("f32-vec-from-list")) or
            al_eq(h, sym("f32-vec-set")) or
            al_eq(h, sym("f32-vec-add")) or
            al_eq(h, sym("f32-vec-scale"))):
            return sym("f32vec")
        elif (al_eq(h, sym("f64-vec-make")) or
            al_eq(h, sym("f64-vec-from-list")) or
            al_eq(h, sym("f64-vec-set"))):
            return sym("f64vec")
        elif (al_truthy(xal_t21c_vecx_op_p(h)) and pairp(tail(e))):
            return xal_t21c_audit_vec_kind(head(tail(e)), vt)
        else:
            return None
    else:
        return None

# Standalone safety audit for Pillar C vector builtins: fail closed C10 on f64-vec and obvious mismatches.
def xal_t21c_audit_vecx_expr(hd: str, args: Any, vt: Any, fn_name: str) -> tuple[bool, Any]:
    k0 = (xal_t21c_audit_vec_kind(nth(0, args), vt) if pairp(args) else None)
    k1 = (xal_t21c_audit_vec_kind(nth(1, args), vt) if (pairp(args) and pairp(tail(args))) else None)
    if (al_eq(k0, sym("f64vec")) or (al_eq(hd, sym("vec-append")) and al_eq(k1, sym("f64vec")))):
        return xal_t21c_c10(fn_name, "f64-vec is an unmodelled float lane")
    elif (al_eq(hd, sym("vec-append")) and
        (not (k0 is None)) and
        (not (k1 is None)) and
        (not al_eq(k0, k1))):
        return cons(
            None,
            ("Lean verify error: vec-append family mismatch in " + fn_name + ": " + str(k0) + " vs " + str(k1))
        )
    elif (al_eq(hd, sym("vec-push")) and
        pairp(tail(args)) and
        (al_eq(k0, sym("i64vec")) or
            al_eq(k0, sym("i32vec")) or
            al_eq(k0, sym("u8vec")) or
            al_eq(k0, sym("f32vec"))) and
        (stringp(nth(1, args)) or (nth(1, args) is None) or al_eq(nth(1, args), True))):
        return cons(None, ("Lean verify error: vec-push element type mismatch in " + fn_name + " for " + str(k0)))
    else:
        return cons(True, None)

# Propagate exact constant length for literal-length return checks (xal-expr-exact-vec-len).
def xal_t21c_exact_vec_len(hd: str, args: Any, vt: Any, tsigs: Any) -> Any:
    alen = xal_proper_list_len(args)
    if (al_eq(hd, sym("vec-append")) and al_num_eq(alen, 2)):
        la = xal_expr_exact_vec_len(nth(0, args), vt, tsigs)
        lb = xal_expr_exact_vec_len(nth(1, args), vt, tsigs)
        if ((not (la is None)) and (not (lb is None))):
            return (la + lb)
        else:
            return None
    elif (al_eq(hd, sym("vec-push")) and al_num_eq(alen, 2)):
        lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs)
        if (not (lv is None)):
            return (lv + 1)
        else:
            return None
    elif (al_eq(hd, sym("vec-sub")) and al_num_eq(alen, 3)):
        lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs)
        lo = xal_expr_ibound(nth(1, args), vt)
        hi = xal_expr_ibound(nth(2, args), vt)
        if ((not (lv is None)) and
            (not (head(lo) is None)) and
            al_equal(head(lo), tail(lo)) and
            (not (head(hi) is None)) and
            al_equal(head(hi), tail(hi)) and
            (head(lo) >= 0) and
            (head(lo) <= head(hi)) and
            (head(hi) <= lv)):
            return (head(hi) - head(lo))
        else:
            return None
    elif (al_eq(hd, sym("vec-take")) and al_num_eq(alen, 2)):
        lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs)
        kb = xal_expr_ibound(nth(1, args), vt)
        if ((not (lv is None)) and
            (not (head(kb) is None)) and
            al_equal(head(kb), tail(kb)) and
            (head(kb) >= 0) and
            (head(kb) <= lv)):
            return head(kb)
        else:
            return None
    elif (al_eq(hd, sym("vec-drop")) and al_num_eq(alen, 2)):
        lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs)
        kb = xal_expr_ibound(nth(1, args), vt)
        if ((not (lv is None)) and
            (not (head(kb) is None)) and
            al_equal(head(kb), tail(kb)) and
            (head(kb) >= 0) and
            (head(kb) <= lv)):
            return (lv - head(kb))
        else:
            return None
    elif (al_eq(hd, sym("vec-tail")) and al_num_eq(alen, 1)):
        lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs)
        if ((not (lv is None)) and (lv >= 1)):
            return (lv - 1)
        else:
            return None
    else:
        return None

# Compute (min-len . exact-len) for Pillar C vector builtins in xal-vec-known-len-range.
def xal_t21c_vec_known_len_range(hd: str, args: Any, vt: Any) -> tuple[Any, Any]:
    alen = xal_proper_list_len(args)
    if (al_eq(hd, sym("vec-append")) and al_num_eq(alen, 2)):
        ra = xal_vec_known_len_range(nth(0, args), vt)
        rb = xal_vec_known_len_range(nth(1, args), vt)
        return cons(
            (head(ra) + head(rb)),
            ((tail(ra) + tail(rb)) if ((not (tail(ra) is None)) and (not (tail(rb) is None))) else None)
        )
    elif (al_eq(hd, sym("vec-push")) and al_num_eq(alen, 2)):
        rv = xal_vec_known_len_range(nth(0, args), vt)
        return cons((head(rv) + 1), ((tail(rv) + 1) if (not (tail(rv) is None)) else None))
    elif (al_eq(hd, sym("vec-tail")) and al_num_eq(alen, 1)):
        rv = xal_vec_known_len_range(nth(0, args), vt)
        return cons(
            ((head(rv) - 1) if (head(rv) >= 1) else 0),
            ((tail(rv) - 1) if ((not (tail(rv) is None)) and (tail(rv) >= 1)) else None)
        )
    else:
        return cons(0, None)

