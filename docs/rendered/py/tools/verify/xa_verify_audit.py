# [Alien pure view (python) | 193 fns, 0 structs | 0 effectful]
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

# Reject invalid uniqueness prefixes like !i64 (only vec/map/typed-vecs allowed)
def xan_valid_bang_type_p(sym_2):
    s = string_downcase(str(sym_2))
    if ((al_len(s) > 0) and al_num_eq(al_at(s, 0), 33)):
        return (xan_bang_base_p(al_sub(s, 1, al_len(s))) if (al_len(s) > 1) else None)
    else:
        return True

# Return true if a resolved type expression carries a top-level '!' uniqueness sigil.
def xan_type_is_unique_p(ty):
    return al_or(
        (xan_sym_bang_p(ty) if symbolp(ty) else None),
        lambda: ((xan_sym_bang_p(head(ty)) if symbolp(head(ty)) else None) if pairp(ty) else None)
    )

# Construct (? inner) while collapsing nested (? (? T)) into (? T).
def xan_collapse_opt_type(inner):
    if (pairp(inner) and
        al_truthy(xan_proper_list_p(inner)) and
        al_num_eq(xan_proper_list_len(inner), 2) and
        symbolp(head(inner)) and
        al_equal(string_downcase(str(head(inner))), "?")):
        return inner
    else:
        return [sym("?"), inner]

# Canonicalize built-in primitive type synonym symbols (fixnum -> i64, integer -> int, number -> num, string -> str,
# etc.) for structural deduplication. Wave-T11 keeps `int` apart from `i64`: `int` is the exact unbounded integer.
def xan_canon_prim_sym(s):
    low = string_downcase(str(s))
    if al_equal(low, "fixnum"):
        return sym("i64")
    elif al_equal(low, "integer"):
        return sym("int")
    elif al_equal(low, "number"):
        return sym("num")
    elif al_equal(low, "float"):
        return sym("f64")
    elif al_equal(low, "boolean"):
        return sym("bool")
    elif al_equal(low, "string"):
        return sym("str")
    elif al_equal(low, "symbol"):
        return sym("sym")
    elif al_equal(low, "vector"):
        return sym("vec")
    elif al_equal(low, "function"):
        return sym("fn")
    elif al_equal(low, "val"):
        return sym("any")
    else:
        return s

# Recursively canonicalize primitive type synonyms across a list of type expressions.
def xan_canon_prim_type_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xan_canon_prim_type_list(tail(xs), cons(xan_canon_prim_type_expr(head(xs)), acc))

# Recursively canonicalize built-in primitive type synonyms inside a type expression for union member deduplication.
def xan_canon_prim_type_expr(ty):
    if ((ty is None) or al_eq(ty, True)):
        return ty
    elif symbolp(ty):
        return xan_canon_prim_sym(ty)
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        hs = string_downcase(str(hd))
        n = xan_proper_list_len(ty)
        if al_eq(hd, sym("quote")):
            return ty
        elif (al_eq(hd, sym("__xan_nom")) or al_equal(hs, "struct")):
            return ty
        elif (al_equal(hs, "fn") and
            (al_num_eq(n, 3) or al_num_eq(n, 4)) and
            al_truthy(xan_proper_list_p(head(tail(ty))))):
            ps = xan_canon_prim_type_list(head(tail(ty)), None)
            rt = xan_canon_prim_type_expr(nth(2, ty))
            if al_num_eq(n, 4):
                return [sym("fn"), ps, rt, nth(3, ty)]
            else:
                return [sym("fn"), ps, rt]
        else:
            return cons(xan_canon_prim_sym(hd), xan_canon_prim_type_list(tail(ty), None))
    else:
        return ty

# Return true if a type expression equals an element already present in a list.
def xan_type_member_p(ty, xs):
    if (xs is None):
        return None
    elif al_equal(ty, head(xs)):
        return True
    else:
        return xan_type_member_p(ty, tail(xs))

# Flatten nested (or ...), extract nil and (? T) nullability, reject !unique members, and deduplicate union members.
def xan_flatten_or_types(xs, has_nil, acc):
    if (xs is None):
        return cons(True, cons(has_nil, reverse(acc)))
    else:
        m = head(xs)
        if (m is None):
            return xan_flatten_or_types(tail(xs), True, acc)
        elif al_truthy(xan_type_is_unique_p(m)):
            return cons(None, ("Unique '!' type is not allowed inside (or ...) union: " + str(m)))
        elif (pairp(m) and
            al_truthy(xan_proper_list_p(m)) and
            symbolp(head(m)) and
            al_equal(string_downcase(str(head(m))), "or")):
            return xan_flatten_or_types(append(tail(m), tail(xs)), has_nil, acc)
        elif (pairp(m) and
            al_truthy(xan_proper_list_p(m)) and
            al_num_eq(xan_proper_list_len(m), 2) and
            symbolp(head(m)) and
            al_equal(string_downcase(str(head(m))), "?")):
            return xan_flatten_or_types(cons(head(tail(m)), tail(xs)), True, acc)
        else:
            cm = xan_canon_prim_type_expr(m)
            if al_truthy(xan_type_member_p(cm, acc)):
                return xan_flatten_or_types(tail(xs), has_nil, acc)
            else:
                return xan_flatten_or_types(tail(xs), has_nil, cons(cm, acc))

# Normalize a union's member type list: flatten nested (or ...), dedupe members, collapse (or T nil) -> (? T) and (or T T) -> T.
def xan_normalize_or_type(args):
    return xan_let_ok(
        (fr(xan_flatten_or_types(args, None, None)))(),
        (
            lambda has_nil, ms:
                (cons(None, "Union type (or ...) must contain at least one non-nil type") if (ms is None) else ((cons(True, xan_collapse_opt_type(head(ms))) if al_truthy(has_nil) else cons(True, head(ms))) if (tail(ms) is None) else (
                    lambda u:
                        (cons(True, xan_collapse_opt_type(u)) if al_truthy(has_nil) else cons(True, u))
                )(cons(sym("or"), ms))))
        )(head(fr), tail(fr))
    )

# Validate (or ...) syntactic arguments: each is either nil or a non-unique type expression, with at least one non-nil member.
def xan_or_type_args_p(xs, tmap, tparams, ep_set, allow_nom, seen_nonnull):
    if (xs is None):
        return seen_nonnull
    elif pairp(xs):
        a = head(xs)
        if (a is None):
            return xan_or_type_args_p(tail(xs), tmap, tparams, ep_set, allow_nom, seen_nonnull)
        elif al_truthy(xan_type_expr_p_in(a, tmap, tparams, ep_set, True, allow_nom, None)):
            return xan_or_type_args_p(tail(xs), tmap, tparams, ep_set, allow_nom, True)
        else:
            return None
    else:
        return None

# Return true if any element in a list of type expressions mentions future or (future T) directly or via struct/data fields.
def xan_type_list_mentions_future_p(xs, smap, dmap, visited):
    if (xs is None):
        return None
    elif al_truthy(xan_type_mentions_future_p(head(xs), smap, dmap, visited)):
        return True
    else:
        return xan_type_list_mentions_future_p(tail(xs), smap, dmap, visited)

# Return true if any (field-name . field-type) spec mentions future or (future T) directly or transitively.
def xan_fields_mention_future_p(fspecs, smap, dmap, visited):
    if (fspecs is None):
        return None
    elif al_truthy(xan_type_mentions_future_p(tail(head(fspecs)), smap, dmap, visited)):
        return True
    else:
        return xan_fields_mention_future_p(tail(fspecs), smap, dmap, visited)

# Return true if any ADT variant field spec mentions future or (future T) directly or transitively.
def xan_variants_mention_future_p(vs, smap, dmap, visited):
    if (vs is None):
        return None
    elif al_truthy(xan_fields_mention_future_p(tail(head(vs)), smap, dmap, visited)):
        return True
    else:
        return xan_variants_mention_future_p(tail(vs), smap, dmap, visited)

# Return true if a resolved type expression mentions future or (future T) directly or through referenced struct/data fields.
def xan_type_mentions_future_p(ty, smap, dmap, visited):
    if symbolp(ty):
        if al_equal(string_downcase(str(ty)), "future"):
            return True
        elif ((not (smap is None)) and (ty in smap) and (not (ty in visited))):
            return xan_fields_mention_future_p(al_at(smap.get(ty), 1), smap, dmap, map_put(visited, ty, True))
        elif ((not (dmap is None)) and (ty in dmap) and (not (ty in visited))):
            return xan_variants_mention_future_p(al_at(dmap.get(ty), 1), smap, dmap, map_put(visited, ty, True))
        else:
            return None
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        s = string_downcase(str(hd))
        if al_equal(s, "future"):
            return True
        elif (al_eq(hd, sym("__xan_ref")) and (xan_proper_list_len(ty) >= 4)):
            return xan_type_mentions_future_p(head(tail(ty)), smap, dmap, visited)
        elif ((al_eq(hd, sym("__xan_nom")) or al_equal(s, "struct")) and
            al_num_eq(xan_proper_list_len(ty), 2) and
            symbolp(head(tail(ty)))):
            return xan_type_mentions_future_p(head(tail(ty)), smap, dmap, visited)
        elif (al_equal(s, "fn") and
            (al_num_eq(xan_proper_list_len(ty), 3) or al_num_eq(xan_proper_list_len(ty), 4)) and
            al_truthy(xan_proper_list_p(head(tail(ty))))):
            return al_or(
                xan_type_list_mentions_future_p(head(tail(ty)), smap, dmap, visited),
                lambda: xan_type_mentions_future_p(nth(2, ty), smap, dmap, visited)
            )
        elif ((not (smap is None)) and (hd in smap)):
            return al_or(
                xan_type_list_mentions_future_p(tail(ty), smap, dmap, visited),
                lambda: (
                    xan_fields_mention_future_p(al_at(smap.get(hd), 1), smap, dmap, map_put(visited, hd, True))
                    if (not (hd in visited))
                    else None
                )
            )
        elif ((not (dmap is None)) and (hd in dmap)):
            return al_or(
                xan_type_list_mentions_future_p(tail(ty), smap, dmap, visited),
                lambda: (
                    xan_variants_mention_future_p(al_at(dmap.get(hd), 1), smap, dmap, map_put(visited, hd, True))
                    if (not (hd in visited))
                    else None
                )
            )
        else:
            return xan_type_list_mentions_future_p(tail(ty), smap, dmap, visited)
    else:
        return None

# Validate that every type argument in a parameterized type list is a well-formed type expression.
def xan_type_expr_list_p(xs, tmap, tparams, ep_set, intarg, allow_nom, allow_val):
    if (xs is None):
        return True
    elif pairp(xs):
        return (
            xan_type_expr_list_p(tail(xs), tmap, tparams, ep_set, intarg, allow_nom, allow_val)
            if al_truthy(xan_type_expr_p_in(head(xs), tmap, tparams, ep_set, intarg, allow_nom, allow_val))
            else None
        )
    else:
        return None

# Check syntactic well-formedness and arity of a type expression, enforcing top-level-only '!', effect scope, and return-only (values ...).
def xan_type_expr_p_in(expr, tmap, tparams, ep_set, intarg, allow_nom, allow_val):
    if symbolp(expr):
        if ((expr is None) or al_eq(expr, True)):
            return None
        elif al_truthy(xan_sym_bang_p(expr)):
            return (xan_valid_bang_type_p(expr) if (intarg is None) else None)
        else:
            return (
                True
                if ((not (tparams is None)) and (expr in tparams))
                else al_or(
                    xan_known_prim_type_p(expr),
                    lambda: (
                        al_bool((not (tmap is None))) and
                        (al_bool((expr in tmap)) and al_bool(al_num_eq(xan_tmap_arity(tmap, expr), 0)))
                    )
                )
            )
    elif (pairp(expr) and
        al_truthy(xan_proper_list_p(expr)) and
        symbolp(head(expr)) and
        (not (head(expr) is None)) and
        (not al_eq(head(expr), True))):
        hd = head(expr)
        args = tail(expr)
        s = string_downcase(str(hd))
        bs = xan_unbang_type_str(hd)
        n = xan_proper_list_len(args)
        if (al_eq(hd, sym("quote")) and al_num_eq(n, 1)):
            return (xan_t12_symlit_p(expr) if (intarg is None) else None)
        elif al_eq(hd, sym("__xan_ref")):
            return (
                (
                    xan_type_expr_p_in(head(args), tmap, tparams, ep_set, intarg, allow_nom, None)
                    if (n >= 3)
                    else None
                )
                if al_truthy(allow_nom)
                else None
            )
        elif (al_truthy(allow_nom) and al_eq(hd, sym("__xan_nom"))):
            return (
                (
                    (
                        al_bool((not (tmap is None))) and
                        (al_bool((head(args) in tmap)) and al_bool(al_num_eq(xan_tmap_arity(tmap, head(args)), 0)))
                    )
                    if al_truthy(xan_name_sym_p(head(args)))
                    else None
                )
                if al_num_eq(n, 1)
                else None
            )
        elif al_truthy(xan_sym_bang_p(hd)):
            if (not (intarg is None)):
                return None
            elif al_equal(s, "!vec"):
                return (
                    xan_type_expr_p_in(head(args), tmap, tparams, ep_set, True, allow_nom, None)
                    if al_truthy((
                        True
                        if al_num_eq(n, 1)
                        else (xan_t12_tylen_slot_p(head(tail(args)), tparams) if al_num_eq(n, 2) else None)
                    ))
                    else None
                )
            elif al_equal(s, "!map"):
                return (
                    xan_type_expr_list_p(args, tmap, tparams, ep_set, True, allow_nom, None)
                    if al_num_eq(n, 2)
                    else None
                )
            elif al_truthy(xan_packed_vec_base_p(bs)):
                return (xan_t12_tylen_slot_p(head(args), tparams) if al_num_eq(n, 1) else None)
            else:
                return None
        elif al_truthy(xan_packed_vec_base_p(s)):
            return (xan_t12_tylen_slot_p(head(args), tparams) if al_num_eq(n, 1) else None)
        elif al_equal(s, "vec"):
            return (
                xan_type_expr_p_in(head(args), tmap, tparams, ep_set, True, allow_nom, None)
                if al_truthy((
                    True
                    if al_num_eq(n, 1)
                    else (xan_t12_tylen_slot_p(head(tail(args)), tparams) if al_num_eq(n, 2) else None)
                ))
                else None
            )
        elif (al_equal(s, "list") or
            al_equal(s, "pvec") or
            al_equal(s, "?") or
            al_equal(s, "future") or
            al_equal(s, "pid")):
            return (
                xan_type_expr_p_in(head(args), tmap, tparams, ep_set, True, allow_nom, None)
                if al_num_eq(n, 1)
                else None
            )
        elif al_equal(s, "or"):
            return (
                (
                    xan_or_type_args_p(xan_t12_drop_quoted(args, None), tmap, tparams, ep_set, allow_nom, xan_t12_any_quoted_p(args))
                    if al_truthy(xan_t12_or_symlits_ok_p(args, al_bool((intarg is None))))
                    else None
                )
                if (n >= 2)
                else None
            )
        elif (al_equal(s, "map") or al_equal(s, "pair")):
            return (
                xan_type_expr_list_p(args, tmap, tparams, ep_set, True, allow_nom, None)
                if al_num_eq(n, 2)
                else None
            )
        elif al_equal(s, "tuple"):
            return (xan_type_expr_list_p(args, tmap, tparams, ep_set, True, allow_nom, None) if (n >= 1) else None)
        elif al_equal(s, "values"):
            return (
                (xan_type_expr_list_p(args, tmap, tparams, ep_set, True, allow_nom, None) if (n >= 1) else None)
                if al_truthy(allow_val)
                else None
            )
        elif al_equal(s, "struct"):
            return (
                (
                    (
                        al_bool((not al_truthy(xan_sym_bang_p(head(args))))) and
                        (
                            al_bool((not (tmap is None))) and
                            (al_bool((head(args) in tmap)) and al_bool(al_num_eq(xan_tmap_arity(tmap, head(args)), 0)))
                        )
                    )
                    if al_truthy(xan_name_sym_p(head(args)))
                    else None
                )
                if al_num_eq(n, 1)
                else None
            )
        elif al_equal(s, "fn"):
            return (
                (
                    (
                        (
                            (True if al_num_eq(n, 2) else xan_valid_fn_eff_p(nth(2, args), ep_set))
                            if al_truthy(xan_type_expr_p_in(head(tail(args)), tmap, tparams, ep_set, True, allow_nom, True))
                            else None
                        )
                        if al_truthy(xan_type_expr_list_p(head(args), tmap, tparams, ep_set, True, allow_nom, None))
                        else None
                    )
                    if al_truthy(xan_proper_list_p(head(args)))
                    else None
                )
                if (al_num_eq(n, 2) or al_num_eq(n, 3))
                else None
            )
        elif ((not (tmap is None)) and (hd in tmap) and (xan_tmap_arity(tmap, hd) > 0)):
            return (
                xan_type_args_p(args, xan_tmap_epflags(tmap, hd), tmap, tparams, ep_set, allow_nom, (xan_tmap_data_p(tmap, hd) if (intarg is None) else None))
                if al_num_eq(n, xan_tmap_arity(tmap, hd))
                else None
            )
        else:
            return None
    else:
        return None

# Validate the arguments of a declared parameterized type, checking effect binder positions as effects
# (an in-scope !e, a concrete capability, a capability list, or nil for pure), admitting closed singleton symbol
# unions directly as top-level `data` type arguments when `allow-data-arg` is true, and all others as nested types.
def xan_type_args_p(args, flags, tmap, tparams, ep_set, allow_nom, allow_data_arg):
    if (args is None):
        return True
    elif (not pairp(args)):
        return None
    elif (pairp(flags) and al_truthy(head(flags))):
        return (
            xan_type_args_p(tail(args), tail(flags), tmap, tparams, ep_set, allow_nom, allow_data_arg)
            if al_truthy(xan_valid_fn_eff_p(head(args), ep_set))
            else None
        )
    else:
        return (
            xan_type_args_p(tail(args), (tail(flags) if pairp(flags) else None), tmap, tparams, ep_set, allow_nom, allow_data_arg)
            if al_truthy(al_or(
                (xan_t12_closed_symset_type_p(head(args)) if al_truthy(allow_data_arg) else None),
                lambda: xan_type_expr_p_in(head(args), tmap, tparams, ep_set, True, allow_nom, None)
            ))
            else None
        )

# Check whether a raw top-level syntactic type expression is well-formed (forbidding internal __xan_nom wrappers).
def xan_type_expr_p(expr, tmap, tparams, ep_set, allow_val):
    return xan_type_expr_p_in(expr, tmap, tparams, ep_set, None, None, allow_val)

# Check whether an alias-expanded type expression is well-formed, permitting internal __xan_nom nominal wrappers.
def xan_type_expr_expanded_p(expr, tmap, tparams, ep_set, allow_val):
    return xan_type_expr_p_in(expr, tmap, tparams, ep_set, None, True, allow_val)

# Canonicalize type expression into internal kind representation:
# 'int | 'float | 'bool | 'null | 'str | 'sym | 'slice | 'pid | (cons 'pid msg-k) | 'i64vec | 'i32vec | 'u8vec | 'f32vec | 'f64vec
# | 'vec | (cons 'vec ek) | 'pvec | (cons 'pvec ek) | 'map | (cons 'map (cons kk vk))
# | 'pair | (cons 'pair (cons ak bk)) | 'fn | (cons 'fn (cons aks rk))
# | (cons 'fn-eff (cons eff-list (cons aks rk))) | (cons 'opt inner) | (cons 'union member-ks)
# | (cons 'tuple elem-ks) | (cons 'values slot-ks)
# | 'list | (cons 'list elem-k) | (cons 'struct (cons sname args))
# | (cons 'data (cons dname args)) | (cons 'tparam sym) | 'any
# Canonicalize a list of type argument expressions into internal semantic kinds with intarg context.
def xan_type_kind_list_in(xs, smap, dmap, tp_bind, intarg, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        k = xan_type_kind_in(head(xs), smap, dmap, tp_bind, intarg)
        if (k is None):
            return cons(None, None)
        else:
            return xan_type_kind_list_in(tail(xs), smap, dmap, tp_bind, intarg, cons(k, acc))

# Flatten and deduplicate union member kinds, pulling nullability into has-nil so (? T) and (or T nil) share one canonical form.
def xan_flatten_union_kinds(ks, has_nil, acc):
    if (ks is None):
        return cons(has_nil, reverse(acc))
    else:
        k = head(ks)
        if al_eq(k, sym("null")):
            return xan_flatten_union_kinds(tail(ks), True, acc)
        elif (pairp(k) and al_eq(head(k), sym("opt"))):
            return xan_flatten_union_kinds(cons(tail(k), tail(ks)), True, acc)
        elif (pairp(k) and al_eq(head(k), sym("union"))):
            return xan_flatten_union_kinds(append(tail(k), tail(ks)), has_nil, acc)
        elif al_truthy(xan_type_member_p(k, acc)):
            return xan_flatten_union_kinds(tail(ks), has_nil, acc)
        else:
            return xan_flatten_union_kinds(tail(ks), has_nil, cons(k, acc))

# Build a canonical union, optional, or collapsed singleton semantic kind from a non-empty list of member kinds.
def xan_make_union_kind(ks):
    fr = xan_flatten_union_kinds(ks, None, None)
    has_nil = head(fr)
    ms = xan_t12_merge_symsets(tail(fr))
    if (ms is None):
        if al_truthy(has_nil):
            return sym("null")
        else:
            return None
    elif (tail(ms) is None):
        if al_truthy(has_nil):
            return cons(sym("opt"), head(ms))
        else:
            return head(ms)
    else:
        u = cons(sym("union"), ms)
        if al_truthy(has_nil):
            return cons(sym("opt"), u)
        else:
            return u

# Canonicalize raw (or ...) member expressions (permitting nil members) into internal kinds for union formation.
def xan_or_member_kinds_in(xs, smap, dmap, tp_bind, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        x = head(xs)
        if (x is None):
            return xan_or_member_kinds_in(tail(xs), smap, dmap, tp_bind, cons(sym("null"), acc))
        elif al_truthy(xan_t12_symlit_p(x)):
            return xan_or_member_kinds_in(tail(xs), smap, dmap, tp_bind, cons(cons(sym("symset"), [xan_t12_symlit_name(x)]), acc))
        else:
            k = xan_type_kind_in(x, smap, dmap, tp_bind, True)
            if (k is None):
                return cons(None, None)
            else:
                return xan_or_member_kinds_in(tail(xs), smap, dmap, tp_bind, cons(k, acc))

# Canonicalize a bare type NAME: a bound type parameter, a '!'-unique container, a builtin scalar or container,
# or a 0-arity declared struct or data type. A user declaration of `num`/`number` shadows the numeric builtin.
# local
def xan_type_kind_name(expr, smap, dmap):
    s = string_downcase(str(expr))
    if ((al_equal(s, "num") or al_equal(s, "number")) and
        (not (smap is None)) and
        (expr in smap) and
        al_num_eq(xan_proper_list_len(al_at(smap.get(expr), 0)), 0)):
        return cons(sym("struct"), cons(expr, None))
    elif ((al_equal(s, "num") or al_equal(s, "number")) and
        (not (dmap is None)) and
        (expr in dmap) and
        al_num_eq(xan_proper_list_len(al_at(dmap.get(expr), 0)), 0)):
        return cons(sym("data"), cons(expr, None))
    elif (al_equal(s, "i64") or al_equal(s, "fixnum")):
        return sym("int")
    elif (al_equal(s, "int") or al_equal(s, "integer")):
        return sym("exint")
    elif (al_equal(s, "num") or al_equal(s, "number")):
        return sym("num")
    elif (al_equal(s, "f64") or al_equal(s, "float")):
        return sym("float")
    elif (al_equal(s, "bool") or al_equal(s, "boolean")):
        return sym("bool")
    elif (al_equal(s, "str") or al_equal(s, "string")):
        return sym("str")
    elif (al_equal(s, "sym") or al_equal(s, "symbol")):
        return sym("sym")
    elif al_equal(s, "slice"):
        return sym("slice")
    elif al_equal(s, "strbuf"):
        return sym("strbuf")
    elif al_equal(s, "ext-bytes"):
        return sym("ext-bytes")
    elif al_equal(s, "mut-bytes"):
        return sym("mut-bytes")
    elif al_equal(s, "pid"):
        return sym("pid")
    elif al_equal(s, "i64-vec"):
        return sym("i64vec")
    elif al_equal(s, "i32-vec"):
        return sym("i32vec")
    elif al_equal(s, "u8-vec"):
        return sym("u8vec")
    elif al_equal(s, "f32-vec"):
        return sym("f32vec")
    elif al_equal(s, "f64-vec"):
        return sym("f64vec")
    elif (al_equal(s, "vec") or al_equal(s, "vector")):
        return sym("vec")
    elif al_equal(s, "pvec"):
        return sym("pvec")
    elif al_equal(s, "map"):
        return sym("map")
    elif al_equal(s, "list"):
        return sym("list")
    elif al_equal(s, "pair"):
        return sym("pair")
    elif (al_equal(s, "fn") or al_equal(s, "function")):
        return sym("fn")
    elif (al_equal(s, "any") or al_equal(s, "val")):
        return sym("any")
    elif al_equal(s, "future"):
        return None
    elif ((not (smap is None)) and
        (expr in smap) and
        al_num_eq(xan_proper_list_len(al_at(smap.get(expr), 0)), 0)):
        return cons(sym("struct"), cons(expr, None))
    elif ((not (dmap is None)) and
        (expr in dmap) and
        al_num_eq(xan_proper_list_len(al_at(dmap.get(expr), 0)), 0)):
        return cons(sym("data"), cons(expr, None))
    else:
        return None

# Canonicalize a symbolic type expression, resolving a bound type parameter and the top-level-only '!' sigil
# before falling back to the ordinary type-name table. A refined or closed-symbol-union type parameter strips to
# its runtime base at top-level field position and fails closed inside unchecked nested containers (`intarg` true).
# local
def xan_type_kind_sym(expr, smap, dmap, tp_bind, intarg):
    if ((not (tp_bind is None)) and (expr in tp_bind)):
        k = tp_bind.get(expr)
        if al_truthy(xan_t12_ref_k_p(k)):
            if al_truthy(intarg):
                return None
            else:
                return xan_t12_ref_k_base(k)
        elif (al_truthy(intarg) and al_truthy(xan_t12_symset_k_p(k))):
            return None
        else:
            return k
    elif al_truthy(xan_sym_bang_p(expr)):
        if (al_truthy(intarg) or (not al_truthy(xan_valid_bang_type_p(expr)))):
            return None
        else:
            s = xan_unbang_type_str(expr)
            if al_equal(s, "vec"):
                return sym("vec")
            elif al_equal(s, "map"):
                return sym("map")
            elif al_equal(s, "strbuf"):
                return sym("strbuf")
            else:
                return xan_packed_vec_kind(s)
    else:
        return xan_type_kind_name(expr, smap, dmap)

# Canonicalize a validated type expression into internal kind representation while enforcing top-level-only '!'.
def xan_type_kind_in(expr, smap, dmap, tp_bind, intarg):
    if (expr is None):
        return None
    elif symbolp(expr):
        return xan_type_kind_sym(expr, smap, dmap, tp_bind, intarg)
    elif (pairp(expr) and al_truthy(xan_proper_list_p(expr)) and symbolp(head(expr))):
        hd = head(expr)
        args = tail(expr)
        s = string_downcase(str(hd))
        n = xan_proper_list_len(args)
        if (al_eq(hd, sym("quote")) and
            al_num_eq(n, 1) and
            (intarg is None) and
            al_truthy(xan_t12_symlit_p(expr))):
            return cons(sym("symset"), [xan_t12_symlit_name(expr)])
        elif (al_eq(hd, sym("__xan_ref")) and (n >= 3)):
            if al_truthy(intarg):
                return None
            else:
                return xan_type_kind_in(head(args), smap, dmap, tp_bind, intarg)
        elif (al_eq(hd, sym("__xan_nom")) and al_num_eq(n, 1) and symbolp(head(args))):
            nm = head(args)
            if ((not (smap is None)) and
                (nm in smap) and
                al_num_eq(xan_proper_list_len(al_at(smap.get(nm), 0)), 0)):
                return cons(sym("struct"), cons(nm, None))
            elif ((not (dmap is None)) and
                (nm in dmap) and
                al_num_eq(xan_proper_list_len(al_at(dmap.get(nm), 0)), 0)):
                return cons(sym("data"), cons(nm, None))
            else:
                return None
        elif al_truthy(xan_sym_bang_p(hd)):
            if (not (intarg is None)):
                return None
            elif (al_equal(s, "!vec") and
                (al_num_eq(n, 1) or (al_num_eq(n, 2) and al_truthy(xan_t12_tylen_slot_k_p(head(tail(args))))))):
                ek = xan_t18_type_kind_container_elem(head(args), smap, dmap, tp_bind, intarg)
                if (ek is None):
                    return None
                else:
                    return cons(sym("vec"), ek)
            elif (al_equal(s, "!map") and al_num_eq(n, 2)):
                kk = xan_type_kind_in(nth(0, args), smap, dmap, tp_bind, True)
                vk = xan_t18_type_kind_container_elem(nth(1, args), smap, dmap, tp_bind, intarg)
                if ((kk is None) or (vk is None)):
                    return None
                else:
                    return cons(sym("map"), cons(kk, vk))
            elif (al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(hd))) and
                al_num_eq(n, 1) and
                al_truthy(xan_t12_tylen_slot_k_p(head(args)))):
                return xan_packed_vec_kind(xan_unbang_type_str(hd))
            else:
                return None
        elif (al_truthy(xan_packed_vec_base_p(s)) and
            al_num_eq(n, 1) and
            al_truthy(xan_t12_tylen_slot_k_p(head(args)))):
            return xan_packed_vec_kind(s)
        elif (al_equal(s, "?") and al_num_eq(n, 1)):
            ik = xan_type_kind_in(head(args), smap, dmap, tp_bind, True)
            if (ik is None):
                return None
            elif (pairp(ik) and al_eq(head(ik), sym("opt"))):
                return ik
            else:
                return cons(sym("opt"), ik)
        elif (al_equal(s, "or") and (n >= 2)):
            kr = xan_or_member_kinds_in(args, smap, dmap, tp_bind, None)
            if (head(kr) is None):
                return None
            else:
                uk = xan_make_union_kind(tail(kr))
                if al_eq(uk, sym("null")):
                    return None
                else:
                    return uk
        elif (al_equal(s, "pid") and al_num_eq(n, 1)):
            mk = xan_type_kind_in(head(args), smap, dmap, tp_bind, True)
            if (mk is None):
                return None
            else:
                return cons(sym("pid"), mk)
        elif (al_equal(s, "tuple") and (n >= 1)):
            kr = xan_type_kind_list_in(args, smap, dmap, tp_bind, True, None)
            if (head(kr) is None):
                return None
            else:
                return cons(sym("tuple"), tail(kr))
        elif (al_equal(s, "values") and (n >= 1)):
            kr = xan_type_kind_list_in(args, smap, dmap, tp_bind, True, None)
            if (head(kr) is None):
                return None
            else:
                return cons(sym("values"), tail(kr))
        elif al_equal(s, "future"):
            return None
        elif (al_equal(s, "list") and al_num_eq(n, 1)):
            ek = xan_t18_type_kind_container_elem(head(args), smap, dmap, tp_bind, intarg)
            if (ek is None):
                return None
            else:
                return cons(sym("list"), ek)
        elif (al_equal(s, "vec") and
            (al_num_eq(n, 1) or (al_num_eq(n, 2) and al_truthy(xan_t12_tylen_slot_k_p(head(tail(args))))))):
            ek = xan_t18_type_kind_container_elem(head(args), smap, dmap, tp_bind, intarg)
            if (ek is None):
                return None
            else:
                return cons(sym("vec"), ek)
        elif (al_equal(s, "pvec") and al_num_eq(n, 1)):
            ek = xan_t18_type_kind_container_elem(head(args), smap, dmap, tp_bind, intarg)
            if (ek is None):
                return None
            else:
                return cons(sym("pvec"), ek)
        elif (al_equal(s, "map") and al_num_eq(n, 2)):
            kk = xan_type_kind_in(nth(0, args), smap, dmap, tp_bind, True)
            vk = xan_t18_type_kind_container_elem(nth(1, args), smap, dmap, tp_bind, intarg)
            if ((kk is None) or (vk is None)):
                return None
            else:
                return cons(sym("map"), cons(kk, vk))
        elif (al_equal(s, "pair") and al_num_eq(n, 2)):
            ak = xan_type_kind_in(nth(0, args), smap, dmap, tp_bind, True)
            bk = xan_type_kind_in(nth(1, args), smap, dmap, tp_bind, True)
            if ((ak is None) or (bk is None)):
                return None
            else:
                return cons(sym("pair"), cons(ak, bk))
        elif (al_equal(s, "fn") and
            (al_num_eq(n, 2) or al_num_eq(n, 3)) and
            al_truthy(xan_proper_list_p(head(args)))):
            akr = xan_type_kind_list_in(head(args), smap, dmap, tp_bind, True, None)
            rk = xan_type_kind_in(head(tail(args)), smap, dmap, tp_bind, True)
            er = (xan_norm_fn_eff_bound(nth(2, args), tp_bind) if al_num_eq(n, 3) else cons(True, None))
            if ((head(akr) is None) or (rk is None) or (head(er) is None)):
                return None
            else:
                enorm = tail(er)
                if (enorm is None):
                    return cons(sym("fn"), cons(tail(akr), rk))
                else:
                    return cons(sym("fn-eff"), cons(enorm, cons(tail(akr), rk)))
        elif (al_equal(s, "struct") and
            al_num_eq(n, 1) and
            symbolp(head(args)) and
            (not (smap is None)) and
            (head(args) in smap) and
            al_num_eq(xan_proper_list_len(al_at(smap.get(head(args)), 0)), 0)):
            return cons(sym("struct"), cons(head(args), None))
        elif ((not (smap is None)) and
            (hd in smap) and
            (n > 0) and
            al_num_eq(n, xan_proper_list_len(al_at(smap.get(hd), 0)))):
            kr = xan_type_kind_args_in(args, xan_tparam_epflags(al_at(smap.get(hd), 0)), smap, dmap, tp_bind, None, None)
            if (head(kr) is None):
                return None
            else:
                return cons(sym("struct"), cons(hd, tail(kr)))
        elif ((not (dmap is None)) and
            (hd in dmap) and
            (n > 0) and
            al_num_eq(n, xan_proper_list_len(al_at(dmap.get(hd), 0)))):
            kr = xan_type_kind_args_in(args, xan_tparam_epflags(al_at(dmap.get(hd), 0)), smap, dmap, tp_bind, al_bool((intarg is None)), None)
            if (head(kr) is None):
                return None
            else:
                return cons(sym("data"), cons(hd, tail(kr)))
        else:
            return None
    else:
        return None

# Canonicalize a declared type's arguments, turning effect binder positions into opaque `(eff . names)` kinds,
# preserving refined and closed-symbol-union arguments on top-level `data` types (`allow-data-arg`), and keeping
# ordinary value arguments as plain kinds.
def xan_type_kind_args_in(args, flags, smap, dmap, tp_bind, allow_data_arg, acc):
    if (args is None):
        return cons(True, reverse(acc))
    elif (pairp(flags) and al_truthy(head(flags))):
        er = xan_norm_fn_eff_bound(head(args), tp_bind)
        if (head(er) is None):
            return cons(None, None)
        else:
            return xan_type_kind_args_in(tail(args), tail(flags), smap, dmap, tp_bind, allow_data_arg, cons(cons(sym("eff"), tail(er)), acc))
    else:
        a = head(args)
        k = (tp_bind.get(a) if (al_truthy(allow_data_arg) and symbolp(a) and (not (tp_bind is None)) and (a in tp_bind)) else ((
            lambda bk, ref:
                (None if (bk is None) else xan_t12_ref_k_make(bk, al_at(ref, 0), al_at(ref, 1)))
        )(xan_type_kind_in(head(tail(a)), smap, dmap, tp_bind, None), xan_t12_fty_ref(a)) if (al_truthy(allow_data_arg) and (not (xan_t12_fty_ref(a) is None))) else (xan_t12_symset_kind(xan_t12_closed_symset_names(a)) if (al_truthy(allow_data_arg) and al_truthy(xan_t12_closed_symset_type_p(a))) else xan_type_kind_in(a, smap, dmap, tp_bind, True))))
        if (k is None):
            return cons(None, None)
        else:
            return xan_type_kind_args_in(tail(args), (tail(flags) if pairp(flags) else None), smap, dmap, tp_bind, allow_data_arg, cons(k, acc))

# Map a packed vector base name to its internal semantic kind.
def xan_packed_vec_kind(s):
    if al_equal(s, "i64-vec"):
        return sym("i64vec")
    elif al_equal(s, "i32-vec"):
        return sym("i32vec")
    elif al_equal(s, "u8-vec"):
        return sym("u8vec")
    elif al_equal(s, "f32-vec"):
        return sym("f32vec")
    elif al_equal(s, "f64-vec"):
        return sym("f64vec")
    else:
        return None

# Normalize one effect token under the active type-parameter bindings: a bound effect parameter contributes the
# effects it was instantiated with, an unbound one keeps its own name, and a non-effect binding fails closed.
def xan_norm_fn_eff_tok(c, tp_bind, acc):
    if ((not (tp_bind is None)) and (c in tp_bind)):
        k = tp_bind.get(c)
        if (pairp(k) and al_eq(head(k), sym("eff"))):
            return cons(True, xan_norm_fn_eff_list(tail(k), acc))
        else:
            return cons(None, None)
    else:
        return cons(True, xan_insert_str_sorted(string_downcase(str(c)), acc))

# Fold a validated effect-token list into a canonical effect-name list, resolving bound effect parameters.
def xan_norm_fn_eff_bound_list(xs, tp_bind, acc):
    if (xs is None):
        return cons(True, acc)
    else:
        r = xan_norm_fn_eff_tok(head(xs), tp_bind, acc)
        if (head(r) is None):
            return cons(None, None)
        else:
            return xan_norm_fn_eff_bound_list(tail(xs), tp_bind, tail(r))

# Canonicalize a (fn ...) effect annotation while substituting instantiated effect parameters, returning
# (ok . effect-names) so an effect parameter bound to a non-effect kind leaves the whole type unmodelled.
def xan_norm_fn_eff_bound(eff, tp_bind):
    if (eff is None):
        return cons(True, None)
    elif symbolp(eff):
        if al_equal(string_downcase(str(eff)), "!pure"):
            return cons(True, None)
        else:
            return xan_norm_fn_eff_tok(eff, tp_bind, None)
    elif pairp(eff):
        return xan_norm_fn_eff_bound_list(eff, tp_bind, None)
    else:
        return cons(True, None)

# Canonicalize a validated top-level syntactic type expression into the verifier's internal kind representation.
def xan_type_kind(expr, smap, dmap, tp_bind):
    return xan_type_kind_in(expr, smap, dmap, tp_bind, None)

# Return true if a semantic kind represents any tagged vector type ('vec or (vec . elem)), excluding pvec.
def xan_vec_kind_p(k):
    return (al_eq(k, sym("vec")) or (pairp(k) and al_eq(head(k), sym("vec"))))

# Return true if a semantic kind represents any list type ('list, 'empty-list, or (list . elem)).
def xan_list_kind_p(k):
    return (
        al_eq(k, sym("list")) or
        (al_eq(k, sym("empty-list")) or (pairp(k) and al_eq(head(k), sym("list"))))
    )

# Return true if a semantic kind represents a nullable (? T) type.
def xan_opt_kind_p(k):
    return (pairp(k) and al_eq(head(k), sym("opt")))

# Return true if a semantic kind represents a bare or parameterized pid type ('pid or (pid . M)).
def xan_pid_kind_p(k):
    return (al_eq(k, sym("pid")) or (pairp(k) and al_eq(head(k), sym("pid"))))

# Return true if a semantic kind represents a normalized union (union k1 k2 ...) type.
def xan_union_kind_p(k):
    return (pairp(k) and al_eq(head(k), sym("union")))

# Return true if any member kind in a list is 'bool or recursively contains a top-level 'bool alternative.
def xan_kind_list_has_bool_p(ks):
    if (ks is None):
        return None
    elif al_truthy(xan_bool_or_opt_bool_p(head(ks))):
        return True
    else:
        return xan_kind_list_has_bool_p(tail(ks))

# True for an exact-integer semantic kind. Wave-T11 splits the two integer kinds: `int` is the fix61-bounded
# `i64` boundary kind and `exint` is the source type `int`, an exact unbounded mathematical integer. They
# reason identically; they differ only at a runtime boundary, where only `int` assumes or discharges fix61.
def xan_int_k_p(k):
    return (al_eq(k, sym("int")) or al_eq(k, sym("exint")))

# True for the numeric union kind of the source type `num`, which widens from `i64`, `int` and `f64`. No
# arithmetic is modelled over it: a `num` operand may be a float, so every numeric op on one fails closed.
def xan_num_k_p(k):
    return al_eq(k, sym("num"))

# Return true if any member kind in a list is 'int or contains 'int as a union/nullable alternative.
def xan_kind_list_has_int_p(ks):
    if (ks is None):
        return None
    elif (al_eq(head(ks), sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(head(ks)))):
        return True
    else:
        return xan_kind_list_has_int_p(tail(ks))

# Return true if a nullable (? ...) or union (union ...) kind admits 'int values requiring fix61 bounds at boundaries.
def xan_kind_opt_or_union_has_int_p(k):
    if al_truthy(xan_opt_kind_p(k)):
        return (True if al_eq(tail(k), sym("int")) else xan_kind_opt_or_union_has_int_p(tail(k)))
    elif al_truthy(xan_union_kind_p(k)):
        return xan_kind_list_has_int_p(tail(k))
    else:
        return None

# Return true if a semantic kind represents a fixed-arity (tuple T1 ... TN) type.
def xan_tuple_kind_p(k):
    return (pairp(k) and al_eq(head(k), sym("tuple")))

# Return true if a semantic kind represents a multi-value (values T1 ... TN) return type.
def xan_values_kind_p(k):
    return (pairp(k) and al_eq(head(k), sym("values")))

# Return true if any semantic kind in a list is 'any or nests 'any inside a compound type.
def xan_kind_has_any_list_p(ks):
    if (ks is None):
        return None
    elif al_truthy(xan_kind_has_any_p(head(ks))):
        return True
    else:
        return xan_kind_has_any_list_p(tail(ks))

# Return true if a semantic kind is 'any or nests 'any inside a container, pair, fn, opt, union, pid, tuple, values, struct, or data kind.
def xan_kind_has_any_p(k):
    if al_eq(k, sym("any")):
        return True
    elif (not pairp(k)):
        return None
    else:
        tag = head(k)
        if (al_eq(tag, sym("list")) or
            al_eq(tag, sym("vec")) or
            al_eq(tag, sym("pvec")) or
            al_eq(tag, sym("opt")) or
            al_eq(tag, sym("pid"))):
            return xan_kind_has_any_p(tail(k))
        elif (al_eq(tag, sym("tuple")) or al_eq(tag, sym("values")) or al_eq(tag, sym("union"))):
            return xan_kind_has_any_list_p(tail(k))
        elif (al_eq(tag, sym("map")) or al_eq(tag, sym("pair"))):
            return al_or(xan_kind_has_any_p(head(tail(k))), lambda: xan_kind_has_any_p(tail(tail(k))))
        elif al_eq(tag, sym("fn")):
            return al_or(xan_kind_has_any_list_p(head(tail(k))), lambda: xan_kind_has_any_p(tail(tail(k))))
        elif al_eq(tag, sym("fn-eff")):
            return al_or(
                xan_kind_has_any_list_p(head(tail(tail(k)))),
                lambda: xan_kind_has_any_p(tail(tail(tail(k))))
            )
        elif al_eq(tag, sym("ref")):
            return xan_kind_has_any_p(head(tail(k)))
        elif (al_eq(tag, sym("struct")) or al_eq(tag, sym("data"))):
            return xan_kind_has_any_list_p(tail(tail(k)))
        else:
            return None

# Pointwise strict semantic kind compatibility over two equal-length lists of kinds.
def xan_kind_list_compat_p(as_, es):
    if ((as_ is None) and (es is None)):
        return True
    elif ((as_ is None) or (es is None)):
        return None
    elif al_truthy(xan_kind_compat_p(head(as_), head(es))):
        return xan_kind_list_compat_p(tail(as_), tail(es))
    else:
        return None

# Return true if every member kind in actual-members is compatible with expected.
def xan_kind_all_compat_p(actual_members, expected):
    if (actual_members is None):
        return True
    elif al_truthy(xan_kind_compat_p(head(actual_members), expected)):
        return xan_kind_all_compat_p(tail(actual_members), expected)
    else:
        return None

# Return true if actual is compatible with at least one member kind in expected-members.
def xan_kind_any_compat_p(actual, expected_members):
    if (expected_members is None):
        return None
    elif al_truthy(xan_kind_compat_p(actual, head(expected_members))):
        return True
    else:
        return xan_kind_any_compat_p(actual, tail(expected_members))

# Check strict semantic kind compatibility (rejecting any/nested-any, supporting null, (? T), (or ...), (pid M), (tuple ...), (values ...), and pure->eff fn).
def xan_kind_compat_p(actual, expected):
    if (al_truthy(xan_kind_has_any_p(expected)) or al_truthy(xan_kind_has_any_p(actual))):
        return None
    elif al_equal(actual, expected):
        return True
    elif (al_eq(actual, sym("int")) and al_eq(expected, sym("exint"))):
        return True
    elif (al_eq(expected, sym("num")) and
        (al_truthy(xan_int_k_p(actual)) or al_eq(actual, sym("float")))):
        return True
    elif (al_truthy(xan_t12_symset_k_p(actual)) and al_eq(expected, sym("sym"))):
        return True
    elif (al_truthy(xan_t12_symset_k_p(actual)) and al_truthy(xan_t12_symset_k_p(expected))):
        return xan_t12_names_subset_p(tail(actual), tail(expected))
    elif al_truthy(xan_union_kind_p(actual)):
        return xan_kind_all_compat_p(tail(actual), expected)
    elif (al_truthy(xan_opt_kind_p(actual)) and al_truthy(xan_union_kind_p(expected))):
        return (
            xan_kind_compat_p(sym("null"), expected)
            if al_truthy(xan_kind_compat_p(tail(actual), expected))
            else None
        )
    elif al_truthy(xan_union_kind_p(expected)):
        return xan_kind_any_compat_p(actual, tail(expected))
    elif (pairp(actual) and
        al_eq(head(actual), sym("pid")) and
        pairp(expected) and
        al_eq(head(expected), sym("pid"))):
        return (
            xan_kind_compat_p(tail(expected), tail(actual))
            if al_truthy(xan_kind_compat_p(tail(actual), tail(expected)))
            else None
        )
    elif (al_eq(actual, sym("empty-list")) and al_truthy(xan_list_kind_p(expected))):
        return True
    elif (al_eq(actual, sym("null")) and
        (al_eq(expected, sym("bool")) or
            al_truthy(xan_list_kind_p(expected)) or
            al_truthy(xan_opt_kind_p(expected)))):
        return True
    elif (al_truthy(xan_opt_kind_p(expected)) and al_truthy(xan_opt_kind_p(actual))):
        return xan_kind_compat_p(tail(actual), tail(expected))
    elif (al_truthy(xan_opt_kind_p(expected)) and (not al_truthy(xan_opt_kind_p(actual)))):
        return xan_kind_compat_p(actual, tail(expected))
    elif (al_truthy(xan_tuple_kind_p(actual)) and al_truthy(xan_tuple_kind_p(expected))):
        return xan_kind_list_compat_p(tail(actual), tail(expected))
    elif (al_truthy(xan_values_kind_p(actual)) and al_truthy(xan_values_kind_p(expected))):
        return xan_kind_list_compat_p(tail(actual), tail(expected))
    elif (al_truthy(xan_values_kind_p(actual)) and al_num_eq(xan_proper_list_len(tail(actual)), 1)):
        return xan_kind_compat_p(head(tail(actual)), expected)
    elif (al_truthy(xan_values_kind_p(expected)) and al_num_eq(xan_proper_list_len(tail(expected)), 1)):
        return xan_kind_compat_p(actual, head(tail(expected)))
    elif (pairp(actual) and
        al_eq(head(actual), sym("fn")) and
        pairp(expected) and
        al_eq(head(expected), sym("fn-eff"))):
        return al_equal(tail(actual), tail(tail(expected)))
    elif al_truthy(xan_t18_container_widen_compat_p(actual, expected)):
        return True
    else:
        return None

# True for an unvalidated (utd . K) kind.
def xan_utd_p(k):
    return (pairp(k) and al_eq(head(k), sym("utd")))

# Strip a top-level unvalidated wrapper, leaving validated kinds unchanged.
def xan_strip_utd(k):
    if al_truthy(xan_utd_p(k)):
        return tail(k)
    else:
        return k

# Kind of a value read from an unchecked position; opaque type parameters and 'any are left unchanged.
def xan_utd_kind(k):
    if ((k is None) or al_eq(k, sym("any")) or al_truthy(xan_utd_p(k))):
        return k
    elif (pairp(k) and al_eq(head(k), sym("tparam"))):
        return k
    else:
        return cons(sym("utd"), k)

# True for an unvalidated int, which may hold a BigInt, a float, nil or any other value at runtime.
def xan_utd_int_p(k):
    return (xan_int_k_p(tail(k)) if al_truthy(xan_utd_p(k)) else None)

# True for a canonical bool, literal nil, or unvalidated bool, usable only in truthiness positions.
def xan_boolish_kind_p(k):
    return (
        True
        if al_eq(k, sym("bool"))
        else (
            True
            if al_eq(k, sym("null"))
            else (al_eq(tail(k), sym("bool")) if al_truthy(xan_utd_p(k)) else None)
        )
    )

# True for bool, (? bool), or any union/nullable containing bool, none of which are canonicalized at runtime boundaries (V-04).
def xan_bool_or_opt_bool_p(k):
    if al_eq(k, sym("bool")):
        return True
    elif al_truthy(xan_opt_kind_p(k)):
        return xan_bool_or_opt_bool_p(tail(k))
    elif al_truthy(xan_union_kind_p(k)):
        return xan_kind_list_has_bool_p(tail(k))
    else:
        return None

# Unwrap a 1-arg (values T) kind to T while leaving multi-value (values T1 T2 ...) and non-values kinds intact.
def xan_unwrap_single_val(k):
    if (al_truthy(xan_values_kind_p(k)) and al_num_eq(xan_proper_list_len(tail(k)), 1)):
        return head(tail(k))
    else:
        return k

# True for a multi-value (values T1 T2 ...) kind with 2 or more slots.
def xan_multi_values_kind_p(k):
    return (al_bool((xan_proper_list_len(tail(k)) >= 2)) if al_truthy(xan_values_kind_p(k)) else None)

# Pointwise runtime-guarded kind compatibility across equal-length lists of slot kinds.
def xan_kind_guard_list_compat_p(as_, es, allow_bool):
    if ((as_ is None) and (es is None)):
        return True
    elif ((as_ is None) or (es is None)):
        return None
    elif al_truthy(xan_kind_guard_compat_p(head(as_), head(es), allow_bool)):
        return xan_kind_guard_list_compat_p(tail(as_), tail(es), allow_bool)
    else:
        return None

# Kind compatibility at a runtime-checked boundary (call arg, ctor/updater field, result): the guard re-validates
# the top-level shape, so (utd . K) passes where K is expected; unvalidated bool/(? bool) pass only with allow-bool,
# and unvalidated tuples or non-bool values into (? T) fail closed to prevent V-01/V-02/V-05 laundering.
def xan_kind_guard_compat_p(actual, expected, allow_bool):
    if al_truthy(xan_kind_compat_p(actual, expected)):
        return True
    elif (al_truthy(xan_values_kind_p(actual)) and al_truthy(xan_values_kind_p(expected))):
        return xan_kind_guard_list_compat_p(tail(actual), tail(expected), allow_bool)
    elif (al_truthy(xan_values_kind_p(actual)) and al_num_eq(xan_proper_list_len(tail(actual)), 1)):
        return xan_kind_guard_compat_p(head(tail(actual)), expected, allow_bool)
    elif (al_truthy(xan_values_kind_p(expected)) and al_num_eq(xan_proper_list_len(tail(expected)), 1)):
        return xan_kind_guard_compat_p(actual, head(tail(expected)), allow_bool)
    elif (al_truthy(xan_utd_p(actual)) and (not al_truthy(xan_utd_p(expected)))):
        inner = tail(actual)
        if al_truthy(xan_t18_ref_container_kind_p(expected)):
            return None
        elif al_truthy(xan_tuple_kind_p(inner)):
            return None
        elif al_truthy(xan_opt_kind_p(expected)):
            return (
                (
                    (
                        xan_kind_compat_p(inner, expected)
                        if al_truthy((True if al_eq(inner, sym("bool")) else xan_bool_or_opt_bool_p(inner)))
                        else None
                    )
                    if al_truthy(xan_bool_or_opt_bool_p(expected))
                    else None
                )
                if al_truthy(allow_bool)
                else None
            )
        elif al_truthy(xan_union_kind_p(expected)):
            return (
                (
                    (
                        xan_kind_compat_p(inner, expected)
                        if al_truthy((True if al_eq(inner, sym("bool")) else xan_bool_or_opt_bool_p(inner)))
                        else None
                    )
                    if al_truthy(xan_bool_or_opt_bool_p(expected))
                    else None
                )
                if al_truthy(allow_bool)
                else None
            )
        else:
            return (
                xan_kind_compat_p(inner, expected)
                if al_truthy((allow_bool if al_truthy(allow_bool) else al_bool((not al_eq(inner, sym("bool"))))))
                else None
            )
    else:
        return None

# Reject a reserved or already-declared struct/data/type name (case-insensitively), then validate its type parameters.
# local
def xan_check_type_decl(tn, tps, tlow, tmap, seen_low, ctx):
    if (al_truthy(xan_sym_bang_p(tn)) or
        al_truthy(xan_has_slash_p(str(tn))) or
        al_truthy(xan_reserved_op_p(tn)) or
        al_truthy(xan_decl_reserved_type_name_p(tlow))):
        return cons(None, ("Cannot redefine reserved type/op '" + str(tn) + "'"))
    elif ((tn in tmap) or (tlow in seen_low)):
        return cons(None, ("Duplicate type declaration '" + str(tn) + "'"))
    else:
        return xan_validate_tparams(tps, ctx)

# First pass: collect type arities (tmap: sym -> arity) and raw type aliases (amap: sym -> (vec tparams target)),
# rejecting case-insensitive duplicate type names across struct, data, and type declarations.
def xan_collect_type_arities(forms, tmap, amap, anames, seen_low):
    if (forms is None):
        return cons(True, [tmap, amap, reverse(anames)])
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xan_proper_list_p(f)) and symbolp(head(f))):
            hd = head(f)
            if (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct")) or al_eq(hd, sym("data"))):
                if (xan_proper_list_len(f) < 2):
                    return cons(None, ("Malformed " + str(hd) + " declaration"))
                else:
                    hdr = xan_parse_type_header(head(tail(f)))
                    if (hdr is None):
                        return xan_err_cat("Malformed header in ", str(hd))
                    else:
                        tn = head(hdr)
                        tps = tail(hdr)
                        tlow = string_downcase(str(tn))
                        return xan_let_ok(
                            (_tc(xan_check_type_decl(tn, tps, tlow, tmap, seen_low, (str(hd) + " " + str(tn)))))(),
                            xan_collect_type_arities(tail(forms), map_put(tmap, tn, (xan_tmap_entry_data(tps) if al_eq(hd, sym("data")) else xan_tmap_entry(tps))), amap, anames, map_put(seen_low, tlow, True))
                        )
            elif al_eq(hd, sym("type")):
                if (not al_num_eq(xan_proper_list_len(f), 3)):
                    return cons(None, "Malformed type alias declaration")
                else:
                    hdr = xan_parse_type_header(head(tail(f)))
                    if (hdr is None):
                        return cons(None, "Malformed header in type alias")
                    else:
                        tn = head(hdr)
                        tps = tail(hdr)
                        tlow = string_downcase(str(tn))
                        return xan_let_ok(
                            (_tc(xan_check_type_decl(tn, tps, tlow, tmap, seen_low, ("type " + str(tn)))))(),
                            xan_collect_type_arities(tail(forms), map_put(tmap, tn, xan_tmap_entry(tps)), map_put(amap, tn, [tps, nth(2, f)]), cons(tn, anames), map_put(seen_low, tlow, True))
                        )
            else:
                return xan_collect_type_arities(tail(forms), tmap, amap, anames, seen_low)
        else:
            return xan_collect_type_arities(tail(forms), tmap, amap, anames, seen_low)

# Tail-recursively count AST nodes in a type expression up to a cap to prevent exponential alias blowup.
def xan_type_node_count_loop(stk, cnt, cap):
    if (cnt > cap):
        return cnt
    elif (stk is None):
        return cnt
    else:
        e = head(stk)
        rem = tail(stk)
        if pairp(e):
            return xan_type_node_count_loop(cons(head(e), cons(tail(e), rem)), al_wrap((cnt + 1)), cap)
        else:
            return xan_type_node_count_loop(rem, al_wrap((cnt + 1)), cap)

# Return true if a type expression stays within the 2048-node expansion size bound.
def xan_type_size_ok_p(ty):
    return al_bool((xan_type_node_count_loop([ty], 0, 2048) <= 2048))

# Substitute formal type parameters across a list of type expressions.
def xan_subst_type_list(xs, subst, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xan_subst_type_list(tail(xs), subst, cons(xan_subst_type(head(xs), subst), acc))

# Substitute effect parameters inside a (fn ... eff) annotation, splicing a capability list and dropping a pure
# argument (`()` or `!pure`), so instantiating an effect-parameterized alias rewrites !e to its actual effects.
def xan_subst_eff_list(xs, subst, acc):
    if (xs is None):
        return reverse(acc)
    else:
        e = head(xs)
        r = (al_map_get_or(subst, e, e) if symbolp(e) else e)
        if ((r is None) or (symbolp(r) and al_equal(string_downcase(str(r)), "!pure"))):
            return xan_subst_eff_list(tail(xs), subst, acc)
        elif (pairp(r) and al_truthy(xan_proper_list_p(r))):
            return xan_subst_eff_list(tail(xs), subst, xan_rev_append(r, acc))
        else:
            return xan_subst_eff_list(tail(xs), subst, cons(r, acc))

# Substitute effect parameters in a function type's effect annotation (a bare token or a capability list).
def xan_subst_eff(eff, subst):
    if (eff is None):
        return None
    elif symbolp(eff):
        return al_map_get_or(subst, eff, eff)
    elif (pairp(eff) and al_truthy(xan_proper_list_p(eff))):
        return xan_subst_eff_list(eff, subst, None)
    else:
        return eff

# Capture-avoiding substitution of type parameter bindings into a normalized alias target expression.
def xan_subst_type(ty, subst):
    if symbolp(ty):
        return al_map_get_or(subst, ty, ty)
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        hs = string_downcase(str(hd))
        n = xan_proper_list_len(ty)
        if al_eq(hd, sym("quote")):
            return ty
        elif (al_eq(hd, sym("__xan_nom")) or al_equal(hs, "struct")):
            return ty
        elif (al_truthy(xan_sym_bang_p(hd)) and
            (not al_equal(hs, "!vec")) and
            (not al_equal(hs, "!map")) and
            (not al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(hd))))):
            return xan_subst_eff(ty, subst)
        elif (al_equal(hs, "?") and al_num_eq(n, 2)):
            return xan_collapse_opt_type(xan_subst_type(head(tail(ty)), subst))
        elif (al_equal(hs, "or") and (n >= 3)):
            sargs = xan_subst_type_list(tail(ty), subst, None)
            nr = xan_normalize_or_type(sargs)
            if al_truthy(head(nr)):
                return tail(nr)
            else:
                return cons(sym("or"), sargs)
        elif (al_equal(hs, "fn") and
            (al_num_eq(n, 3) or al_num_eq(n, 4)) and
            al_truthy(xan_proper_list_p(head(tail(ty))))):
            ps = xan_subst_type_list(head(tail(ty)), subst, None)
            rt = xan_subst_type(nth(2, ty), subst)
            if al_num_eq(n, 4):
                return [sym("fn"), ps, rt, xan_subst_eff(nth(3, ty), subst)]
            else:
                return [sym("fn"), ps, rt]
        else:
            return cons(hd, xan_subst_type_list(tail(ty), subst, None))
    else:
        return ty

# Normalize a list of type argument expressions against the alias DAG during cycle detection.
def xan_norm_type_expr_list(xs, tmap, amap, tp_set, visiting, norm_map, acc):
    if (xs is None):
        return cons(True, cons(reverse(acc), norm_map))
    else:
        return xan_let_ok(
            (r(xan_norm_type_expr(head(xs), tmap, amap, tp_set, visiting, norm_map)))(),
            xan_norm_type_expr_list(tail(xs), tmap, amap, tp_set, visiting, tail(r), cons(head(r), acc))
        )

# Expand a nullary use of a normalized alias record (vec tparams target), rejecting a missing type argument list.
# local
def xan_alias_nullary(an, narec):
    atps = al_at(narec, 0)
    if (not (atps is None)):
        return cons(
            None,
            ("Type alias '" + str(an) + "' expects " + str(xan_proper_list_len(atps)) + " type argument(s)")
        )
    else:
        return cons(True, al_at(narec, 1))

# Instantiate a normalized parameterized alias record with expanded arguments, enforcing arity and the size cap.
# local
def xan_alias_instantiate(an, narec, exp_args):
    atps = al_at(narec, 0)
    if (not al_num_eq(xan_proper_list_len(exp_args), xan_proper_list_len(atps))):
        return cons(None, ("Type alias '" + str(an) + "' arity mismatch"))
    else:
        inst = xan_subst_type(al_at(narec, 1), xan_bind_tparams(atps, exp_args, {}))
        if (not al_truthy(xan_type_size_ok_p(inst))):
            return cons(None, ("Type alias expansion size limit exceeded for '" + str(an) + "'"))
        else:
            return cons(True, inst)

# Unwrap a (__xan_nom T) nominal marker to T so (struct T) names the struct itself; other types pass through.
# local
def xan_strip_nom(ty):
    if (pairp(ty) and al_num_eq(xan_proper_list_len(ty), 2) and al_eq(head(ty), sym("__xan_nom"))):
        return head(tail(ty))
    else:
        return ty

# Expand all type alias references within a type expression while detecting alias cycles via DFS,
# wrapping 0-arity nominal struct/data references in (__xan_nom S) so outer type parameters never capture them.
def xan_norm_type_expr(ty, tmap, amap, tp_set, visiting, norm_map):
    if symbolp(ty):
        if ((not (tp_set is None)) and (ty in tp_set)):
            return cons(True, cons(ty, norm_map))
        elif (ty in amap):
            return xan_let_ok(
                (nm1(xan_norm_one_alias(ty, tmap, amap, visiting, norm_map)))(anorm(xan_alias_nullary(ty, nm1.get(ty)))),
                cons(True, cons(anorm, nm1))
            )
        elif ((not (tmap is None)) and (ty in tmap) and al_num_eq(xan_tmap_arity(tmap, ty), 0)):
            return cons(True, cons([sym("__xan_nom"), ty], norm_map))
        else:
            return cons(True, cons(ty, norm_map))
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        hs = string_downcase(str(hd))
        args = tail(ty)
        n = xan_proper_list_len(ty)
        if al_eq(hd, sym("quote")):
            return cons(True, cons(ty, norm_map))
        elif (al_equal(hs, "?") and al_num_eq(n, 2)):
            return xan_let_ok(
                (ir(xan_norm_type_expr(head(args), tmap, amap, tp_set, visiting, norm_map)))(),
                cons(True, cons(xan_collapse_opt_type(head(ir)), tail(ir)))
            )
        elif (al_equal(hs, "or") and (n >= 3)):
            return xan_let_ok(
                (ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, norm_map, None)))(nr(xan_normalize_or_type(head(ar)))),
                cons(True, cons(nr, tail(ar)))
            )
        elif (al_equal(hs, "fn") and
            (al_num_eq(n, 3) or al_num_eq(n, 4)) and
            al_truthy(xan_proper_list_p(head(args)))):
            return xan_let_ok(
                (pr(xan_norm_type_expr_list(head(args), tmap, amap, tp_set, visiting, norm_map, None)))(rr(xan_norm_type_expr(head(tail(args)), tmap, amap, tp_set, visiting, tail(pr)))),
                cons(
                    True,
                    cons(
                        (
                            [sym("fn"), head(pr), head(rr), nth(3, ty)]
                            if al_num_eq(n, 4)
                            else [sym("fn"), head(pr), head(rr)]
                        ),
                        tail(rr)
                    )
                )
            )
        elif (al_equal(hs, "struct") and al_num_eq(n, 2) and symbolp(head(args))):
            return xan_let_ok(
                (sr(xan_norm_type_expr(head(args), tmap, amap, None, visiting, norm_map)))(),
                cons(True, cons([sym("struct"), xan_strip_nom(head(sr))], tail(sr)))
            )
        elif (hd in amap):
            return xan_let_ok(
                (nm1(xan_norm_one_alias(hd, tmap, amap, visiting, norm_map)))(
                    ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, nm1, None)),
                    inst(xan_alias_instantiate(hd, tail(ar).get(hd), head(ar)))
                ),
                cons(True, cons(inst, tail(ar)))
            )
        else:
            return xan_let_ok(
                (ar(xan_norm_type_expr_list(args, tmap, amap, tp_set, visiting, norm_map, None)))(),
                cons(True, cons(cons(hd, head(ar)), tail(ar)))
            )
    else:
        return cons(True, cons(ty, norm_map))

# Normalize one type alias via memoized DFS, rejecting direct, mutual, parameterized, and nested cycles.
def xan_norm_one_alias(an, tmap, amap, visiting, norm_map):
    if (an in visiting):
        return cons(None, ("Cyclic type alias involving '" + str(an) + "'"))
    elif (an in norm_map):
        return cons(True, norm_map)
    else:
        arec = amap.get(an)
        tps = al_at(arec, 0)
        target = al_at(arec, 1)
        tp_set = xan_mod_bind_syms(tps, {})
        return xan_let_ok(
            (er(xan_norm_type_expr(target, tmap, amap, tp_set, map_put(visiting, an, True), norm_map)))(),
            (
                lambda ntgt, nm1:
                    (cons(None, ("Type alias expansion size limit exceeded for '" + str(an) + "'")) if (not al_truthy(xan_type_size_ok_p(ntgt))) else (cons(None, ("Invalid expanded target type in type alias '" + str(an) + "': " + str(ntgt))) if (not al_truthy(xan_type_expr_expanded_p(ntgt, tmap, tp_set, tp_set, True))) else cons(True, map_put(nm1, an, [tps, ntgt]))))
            )(head(er), tail(er))
        )

# Verify syntactic well-formedness and arity of every declared type alias target before DAG normalization.
def xan_check_alias_targets(anames, tmap, amap):
    if (anames is None):
        return cons(True, None)
    else:
        an = head(anames)
        arec = amap.get(an)
        tps = al_at(arec, 0)
        target = al_at(arec, 1)
        tp_set = xan_mod_bind_syms(tps, {})
        if (not al_truthy(xan_type_expr_p(target, tmap, tp_set, tp_set, True))):
            return cons(None, ("Invalid target type in type alias '" + str(an) + "': " + str(target)))
        else:
            return xan_check_alias_targets(tail(anames), tmap, amap)

# Normalize all declared type aliases into an alias-free DAG map, rejecting any cycle.
def xan_norm_all_aliases(anames, tmap, amap, norm_map):
    if (anames is None):
        return cons(True, norm_map)
    else:
        return xan_let_ok(
            (nm1(xan_norm_one_alias(head(anames), tmap, amap, {}, norm_map)))(),
            xan_norm_all_aliases(tail(anames), tmap, amap, nm1)
        )

# Validate all type alias targets, reject all cycles, and return the normalized alias-expansion map.
def xan_validate_and_norm_aliases(anames, tmap, amap):
    if (anames is None):
        return cons(True, {})
    else:
        return xan_let_ok(
            (_chk(xan_check_alias_targets(anames, tmap, amap)))(),
            xan_norm_all_aliases(anames, tmap, amap, {})
        )

# Expand normalized type aliases across a list of type expressions.
def xan_expand_type_list(xs, norm_amap, tp_set, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (r(xan_expand_type(head(xs), norm_amap, tp_set)))(),
            xan_expand_type_list(tail(xs), norm_amap, tp_set, cons(r, acc))
        )

# Expand all normalized type aliases in a type expression with capture-avoiding substitution and size cap.
def xan_expand_type(ty, norm_amap, tp_set):
    if symbolp(ty):
        if ((not (tp_set is None)) and (ty in tp_set)):
            return cons(True, ty)
        elif (ty in norm_amap):
            return xan_alias_nullary(ty, norm_amap.get(ty))
        else:
            return cons(True, ty)
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        hs = string_downcase(str(hd))
        args = tail(ty)
        n = xan_proper_list_len(ty)
        if al_eq(hd, sym("__xan_nom")):
            return cons(True, ty)
        elif al_eq(hd, sym("quote")):
            return cons(True, ty)
        elif (al_equal(hs, "?") and al_num_eq(n, 2)):
            return xan_let_ok(
                (ir(xan_expand_type(head(args), norm_amap, tp_set)))(),
                cons(True, xan_collapse_opt_type(ir))
            )
        elif (al_equal(hs, "or") and (n >= 3)):
            return xan_let_ok(
                (eargs(xan_expand_type_list(args, norm_amap, tp_set, None)))(nr(xan_normalize_or_type(eargs))),
                cons(True, nr)
            )
        elif (al_equal(hs, "fn") and
            (al_num_eq(n, 3) or al_num_eq(n, 4)) and
            al_truthy(xan_proper_list_p(head(args)))):
            return xan_let_ok(
                (pr(xan_expand_type_list(head(args), norm_amap, tp_set, None)))(rr(xan_expand_type(head(tail(args)), norm_amap, tp_set))),
                cons(True, ([sym("fn"), pr, rr, nth(3, ty)] if al_num_eq(n, 4) else [sym("fn"), pr, rr]))
            )
        elif (al_equal(hs, "struct") and al_num_eq(n, 2) and symbolp(head(args))):
            return xan_let_ok(
                (sr(xan_expand_type(head(args), norm_amap, None)))(),
                cons(True, [sym("struct"), xan_strip_nom(sr)])
            )
        elif (hd in norm_amap):
            return xan_let_ok(
                (exp_args(xan_expand_type_list(args, norm_amap, tp_set, None)))(),
                xan_alias_instantiate(hd, norm_amap.get(hd), exp_args)
            )
        else:
            return xan_let_ok(
                (exp_args(xan_expand_type_list(args, norm_amap, tp_set, None)))(),
                cons(True, cons(hd, exp_args))
            )
    else:
        return cons(True, ty)

# Return true if a type expression is a length-indexed vector form such as (i64-vec N), (!u8-vec N) or (vec T N).
# The index is today's literal or, since Wave-T12, a length VARIABLE bound by the enclosing generic header.
def xan_tylen_indexed_p(ty, tp_set):
    return (
        (
            (
                (
                    lambda bs, n:
                        al_or(
                            (
                                (xan_t12_tylen_slot_p(nth(2, ty), tp_set) if al_num_eq(n, 2) else None)
                                if al_equal(bs, "vec")
                                else None
                            ),
                            lambda: (
                                (xan_t12_tylen_slot_p(head(tail(ty)), tp_set) if al_num_eq(n, 1) else None)
                                if al_truthy(xan_packed_vec_base_p(bs))
                                else None
                            )
                        )
                )(xan_unbang_type_str(head(ty)), xan_proper_list_len(tail(ty)))
                if symbolp(head(ty))
                else None
            )
            if al_truthy(xan_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Walk every cons cell of a type expression looking for a length index the verifier would not discharge.
def xan_tylen_free_loop(stk, tp_set):
    if (stk is None):
        return True
    else:
        e = head(stk)
        rem = tail(stk)
        if (not pairp(e)):
            return xan_tylen_free_loop(rem, tp_set)
        elif (al_eq(head(e), sym("__xan_ref")) and pairp(tail(e))):
            return xan_tylen_free_loop(cons(head(tail(e)), rem), tp_set)
        elif al_truthy(xan_tylen_indexed_p(e, tp_set)):
            return None
        else:
            return xan_tylen_free_loop(cons(head(e), cons(tail(e), rem)), tp_set)

# Recognize a length index whose base carries no modelled length builtin, which today is exactly the float-lane
# packed vectors (`(f64-vec N)`, `(f32-vec N)`, and their `!`-unique spellings). The verifier models no float lanes,
# so such an index can never become a checked obligation and must fail closed instead of passing vacuously.
# A SYMBOLIC index on a float lane is a well-formed annotation that simply contributes nothing (Wave-T12 #5),
# so only a LITERAL index on an unmodelled lane keeps today's hard rejection and its exact message.
def xan_tylen_unmodelled_p(ty, tp_set):
    return (
        (
            al_bool((xan_tylen_len_op(xan_unbang_type_str(head(ty))) is None))
            if al_truthy(xan_t12_tylen_literal_index_p(ty))
            else None
        )
        if al_truthy(xan_tylen_indexed_p(ty, tp_set))
        else None
    )

# Walk every cons cell of a type expression looking for a length index on unmodelled float lanes, so the rejection
# names its real cause instead of the generic unchecked-index message.
def xan_tylen_unmodelled_loop(stk, tp_set):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (not pairp(e)):
            return xan_tylen_unmodelled_loop(rem, tp_set)
        elif (al_eq(head(e), sym("__xan_ref")) and pairp(tail(e))):
            return xan_tylen_unmodelled_loop(cons(head(tail(e)), rem), tp_set)
        elif al_truthy(xan_tylen_unmodelled_p(e, tp_set)):
            return True
        else:
            return xan_tylen_unmodelled_loop(cons(head(e), cons(tail(e), rem)), tp_set)

# True when a type expression nowhere carries a length index the verifier cannot model.
def xan_tylen_modelled_ok_p(ty, tp_set):
    return al_bool((xan_tylen_unmodelled_loop([ty], tp_set) is None))

# Enforce that a length index appears only where the verifier turns it into a checked obligation: the top level of
# a parameter type (implicit requires) or of a def return type (implicit ensures), and only on a base whose length
# the verifier models. Everywhere else it fails closed, so no field, variant, binder, nested annotation or
# unmodelled float lane can assert a length nothing proves. In an effectful signature the index is inert:
# effectful bodies raise no VCs and pure code cannot call them, so nothing assumes it.
def xan_tylen_pos_ok_p(ty, allow_top, tp_set):
    if (al_truthy(allow_top) and
        al_truthy(xan_tylen_indexed_p(ty, tp_set)) and
        (not al_truthy(xan_tylen_unmodelled_p(ty, tp_set)))):
        return xan_tylen_free_loop([tail(ty)], tp_set)
    else:
        return xan_tylen_free_loop([ty], tp_set)

# Admit an expanded type only if every length index is on a modelled base and sits where the caller discharges it.
# local
def xan_check_tylen_exp(exp, ctx, allow_len, tp_set):
    if (not al_truthy(xan_tylen_modelled_ok_p(exp, tp_set))):
        return cons(None, ("Unmodelled float-lane length index in " + ctx + ": " + str(exp)))
    elif (not al_truthy(xan_tylen_pos_ok_p(exp, allow_len, tp_set))):
        return cons(None, ("Unchecked vector length index in " + ctx + ": " + str(exp)))
    else:
        return cons(True, exp)

# Validate a raw value-position type expression (forbidding top-level (values ...)), expand aliases, and re-validate,
# admitting a top-level length index only where the caller discharges it.
def xan_resolve_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, allow_len):
    if (not al_truthy(xan_type_expr_p(ty, tmap, tp_set, ep_set, None))):
        diag = xan_t21c_diagnose_bad_vec_len(ty, tp_set)
        return cons(None, (diag if (not (diag is None)) else ("Invalid type in " + ctx + ": " + str(ty))))
    else:
        return xan_let_ok(
            (_rf(xan_t12_check_refine_pos_in(ty, tmap, norm_amap, tp_set, ctx, allow_len)))(exp(xan_t12_expand_type(ty, tmap, norm_amap, tp_set, allow_len))),
            (
                cons(None, ("Invalid expanded type in " + ctx + ": " + str(exp)))
                if (not al_truthy(xan_type_expr_expanded_p(exp, tmap, tp_set, ep_set, None)))
                else xan_check_tylen_exp(exp, ctx, allow_len, tp_set)
            )
        )

# Validate a value-position type expression, rejecting every length index because nothing discharges it here.
def xan_resolve_type_expr(ty, tmap, norm_amap, tp_set, ep_set, ctx):
    return xan_resolve_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, None)

# Validate a function parameter type, where a top-level length index becomes an implicit requires.
def xan_resolve_param_type_expr(ty, tmap, norm_amap, tp_set, ep_set, ctx):
    return xan_resolve_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, True)

# Validate a raw return-position type expression (permitting top-level (values ...)), expand aliases, and re-validate,
# admitting a top-level length index only where the caller discharges it.
def xan_resolve_ret_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, allow_len):
    if (not al_truthy(xan_type_expr_p(ty, tmap, tp_set, ep_set, True))):
        diag = xan_t21c_diagnose_bad_vec_len(ty, tp_set)
        return cons(None, (diag if (not (diag is None)) else ("Invalid return type in " + ctx + ": " + str(ty))))
    else:
        return xan_let_ok(
            (_rf(xan_t12_check_refine_pos_in(ty, tmap, norm_amap, tp_set, ctx, allow_len)))(exp(xan_t12_expand_type(ty, tmap, norm_amap, tp_set, allow_len))),
            (
                cons(None, ("Invalid expanded return type in " + ctx + ": " + str(exp)))
                if (not al_truthy(xan_type_expr_expanded_p(exp, tmap, tp_set, ep_set, True)))
                else xan_check_tylen_exp(exp, ctx, allow_len, tp_set)
            )
        )

# Validate a return-position type expression, rejecting every length index because nothing discharges it here.
def xan_resolve_ret_type_expr(ty, tmap, norm_amap, tp_set, ep_set, ctx):
    return xan_resolve_ret_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, None)

# Validate a def/defun return type, where a top-level length index becomes an implicit ensures on result.
def xan_resolve_def_ret_type_expr(ty, tmap, norm_amap, tp_set, ep_set, ctx):
    return xan_resolve_ret_type_expr_in(ty, tmap, norm_amap, tp_set, ep_set, ctx, True)

# Verify that a list of binder/parameter/type-param symbols contains only valid, non-duplicate identifiers.
def xan_check_unique_syms(syms, seen, ctx):
    if (syms is None):
        return cons(True, None)
    else:
        s = head(syms)
        if ((not symbolp(s)) or (s is None) or al_eq(s, True)):
            return cons(None, ("Invalid binder in " + ctx + ": " + str(s)))
        elif (s in seen):
            return cons(None, ("Duplicate binder '" + str(s) + "' in " + ctx))
        else:
            return xan_check_unique_syms(tail(syms), map_put(seen, s, True), ctx)

# Parse and validate (name type) field specifications for a struct or ADT variant, expanding type aliases.
def xan_parse_field_specs(fs, tmap, norm_amap, tp_set, ctx, seen, acc):
    if (fs is None):
        return cons(True, reverse(acc))
    else:
        f = head(fs)
        if (not (pairp(f) and al_num_eq(xan_proper_list_len(f), 2) and al_truthy(xan_name_sym_p(head(f))))):
            return xan_err_cat("Malformed field spec in ", ctx)
        else:
            fnm = head(f)
            fty = head(tail(f))
            if (fnm in seen):
                return cons(None, ("Duplicate field '" + str(fnm) + "' in " + ctx))
            else:
                return xan_let_ok(
                    (ef(xan_t12_resolve_field_type(fty, tmap, norm_amap, tp_set, ctx)))(),
                    xan_parse_field_specs(tail(fs), tmap, norm_amap, tp_set, ctx, map_put(seen, fnm, True), cons(cons(fnm, ef), acc))
                )

# Parse ADT variant declarations, checking uniqueness, builtin shadowing, and alias-expanded field types.
def xan_parse_data_variants(dname, vs, tmap, norm_amap, tp_set, vmap, acc):
    if (vs is None):
        return cons(True, cons(reverse(acc), vmap))
    else:
        v = head(vs)
        if al_truthy(xan_name_sym_p(v)):
            if al_truthy(xan_reserved_op_p(v)):
                return cons(None, ("Data variant cannot shadow builtin '" + str(v) + "'"))
            elif (v in vmap):
                return cons(None, ("Duplicate data variant '" + str(v) + "'"))
            else:
                vrec = [dname, v, None]
                return xan_parse_data_variants(dname, tail(vs), tmap, norm_amap, tp_set, map_put(vmap, v, vrec), cons(cons(v, None), acc))
        elif (pairp(v) and
            al_truthy(xan_proper_list_p(v)) and
            symbolp(head(v)) and
            (not (head(v) is None)) and
            (not al_eq(head(v), True))):
            vn = head(v)
            if al_truthy(xan_reserved_op_p(vn)):
                return cons(None, ("Data variant cannot shadow builtin '" + str(vn) + "'"))
            elif (vn in vmap):
                return cons(None, ("Duplicate data variant '" + str(vn) + "'"))
            else:
                return xan_let_ok(
                    (fr(xan_parse_field_specs(tail(v), tmap, norm_amap, tp_set, ("variant " + str(vn)), {}, None)))(),
                    (
                        lambda vrec:
                            xan_parse_data_variants(dname, tail(vs), tmap, norm_amap, tp_set, map_put(vmap, vn, vrec), cons(cons(vn, fr), acc))
                    )([dname, vn, fr])
                )
        else:
            return xan_err_cat("Malformed variant in data ", str(dname))

# Detect cyclic struct definitions (struct A -> struct B -> struct A), respecting bound type parameters and __xan_nom refs.
def xan_type_struct_refs(ty, smap, tp_set, acc):
    if symbolp(ty):
        if (((tp_set is None) or (not (ty in tp_set))) and (ty in smap)):
            return cons(ty, acc)
        else:
            return acc
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty))):
        hd = head(ty)
        if al_eq(hd, sym("__xan_ref")):
            return xan_type_struct_refs(xan_t12_fty_base(ty), smap, tp_set, acc)
        elif (symbolp(hd) and (al_eq(hd, sym("__xan_nom")) or al_equal(string_downcase(str(hd)), "struct"))):
            return xan_type_struct_refs_list(tail(ty), smap, None, acc)
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "fn") and
            (al_num_eq(xan_proper_list_len(ty), 3) or al_num_eq(xan_proper_list_len(ty), 4)) and
            al_truthy(xan_proper_list_p(head(tail(ty))))):
            return xan_type_struct_refs(nth(2, ty), smap, tp_set, xan_type_struct_refs_list(head(tail(ty)), smap, tp_set, acc))
        else:
            acc1 = (cons(hd, acc) if (symbolp(hd) and (hd in smap)) else acc)
            return xan_type_struct_refs_list(tail(ty), smap, tp_set, acc1)
    else:
        return acc

# Collect struct names referenced across a list of type expressions for cycle detection.
def xan_type_struct_refs_list(xs, smap, tp_set, acc):
    if (xs is None):
        return acc
    else:
        return xan_type_struct_refs_list(tail(xs), smap, tp_set, xan_type_struct_refs(head(xs), smap, tp_set, acc))

# Collect all struct names referenced in a struct's field types.
def xan_struct_fields_refs(fields, smap, tp_set, acc):
    if (fields is None):
        return acc
    else:
        return xan_struct_fields_refs(tail(fields), smap, tp_set, xan_type_struct_refs(tail(head(fields)), smap, tp_set, acc))

# DFS cycle detector rejecting mutually recursive or self-referential struct definitions.
def xan_check_struct_cycle_dfs(sn, smap, visiting, visited):
    if (sn in visiting):
        return cons(None, ("Cyclic struct definition involving '" + str(sn) + "'"))
    elif (sn in visited):
        return cons(True, visited)
    else:
        srec = smap.get(sn)
        tp_set = xan_mod_bind_syms(al_at(srec, 0), {})
        refs = xan_struct_fields_refs(al_at(srec, 1), smap, tp_set, None)
        return xan_check_struct_cycle_refs(refs, smap, map_put(visiting, sn, True), visited, sn)

# Traverse outgoing struct-type reference edges during struct cycle DFS.
def xan_check_struct_cycle_refs(refs, smap, visiting, visited, cur):
    if (refs is None):
        return cons(True, map_put(visited, cur, True))
    else:
        return xan_let_ok(
            (r(xan_check_struct_cycle_dfs(head(refs), smap, visiting, visited)))(),
            xan_check_struct_cycle_refs(tail(refs), smap, visiting, r, cur)
        )

# Verify that no struct definition in the program participates in a value-type cycle.
def xan_check_all_struct_cycles(snames, smap, visited):
    if (snames is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (r(xan_check_struct_cycle_dfs(head(snames), smap, {}, visited)))(),
            xan_check_all_struct_cycles(tail(snames), smap, r)
        )

# Parse a single trailing &rest parameter (bare xs, typed (xs (list T)), or refined (xs (list T) pred)) for def/defun.
def xan_parse_rest_param(tail_2, tmap, norm_amap, tp_set, ep_set, ctx, seen, names, types, has_t, reqs):
    if ((tail_2 is None) or (not pairp(tail_2)) or (not (tail(tail_2) is None))):
        return cons(None, ("Malformed &rest parameter in " + ctx + ": expected exactly one trailing parameter"))
    else:
        p = head(tail_2)
        if symbolp(p):
            if ((p is None) or al_eq(p, True) or al_truthy(xan_rest_kw_p(p))):
                return xan_err_cat("Invalid &rest parameter name in ", ctx)
            elif (p in seen):
                return cons(None, ("Duplicate parameter '" + str(p) + "' in " + ctx))
            else:
                return cons(True, [reverse(cons(p, names)), reverse(cons(None, types)), has_t, reverse(reqs), True])
        elif (pairp(p) and
            (al_num_eq(xan_proper_list_len(p), 2) or al_num_eq(xan_proper_list_len(p), 3)) and
            al_truthy(xan_name_sym_p(head(p))) and
            (not al_truthy(xan_rest_kw_p(head(p))))):
            pn = head(p)
            pt = head(tail(p))
            if (pn in seen):
                return cons(None, ("Duplicate parameter '" + str(pn) + "' in " + ctx))
            else:
                return xan_let_ok(
                    (ept(xan_resolve_type_expr(pt, tmap, norm_amap, tp_set, ep_set, ctx)))(),
                    (
                        cons(
                            None,
                            ("Invalid &rest parameter type for '" + str(pn) + "' in " + ctx + ": expected list or (list T), got " + str(ept))
                        )
                        if (not al_truthy(xan_rest_type_valid_p(ept)))
                        else (
                            lambda nreqs:
                                cons(True, [reverse(cons(pn, names)), reverse(cons(ept, types)), True, reverse(nreqs), True])
                        )((cons(nth(2, p), reqs) if al_num_eq(xan_proper_list_len(p), 3) else reqs))
                    )
                )
        else:
            return xan_err_cat("Malformed &rest parameter spec in ", ctx)

# Parse parameters (with optional inline type, inline refinement, and trailing &rest), expanding type aliases.
# Returns (cons t (vec pnames ptypes has-typed inline-reqs has-rest))
def xan_parse_params(ps, tmap, norm_amap, tp_set, ep_set, ctx, seen, names, types, has_t, reqs):
    if (ps is None):
        return cons(True, [reverse(names), reverse(types), has_t, reverse(reqs), None])
    elif (not pairp(ps)):
        return xan_err_cat("Malformed parameter list in ", ctx)
    else:
        p = head(ps)
        if al_truthy(xan_rest_kw_p(p)):
            return xan_parse_rest_param(tail(ps), tmap, norm_amap, tp_set, ep_set, ctx, seen, names, types, has_t, reqs)
        elif symbolp(p):
            if ((p is None) or al_eq(p, True)):
                return xan_err_cat("Invalid parameter name in ", ctx)
            elif (p in seen):
                return cons(None, ("Duplicate parameter '" + str(p) + "' in " + ctx))
            else:
                return xan_parse_params(tail(ps), tmap, norm_amap, tp_set, ep_set, ctx, map_put(seen, p, True), cons(p, names), cons(None, types), has_t, reqs)
        elif (pairp(p) and
            (al_num_eq(xan_proper_list_len(p), 2) or al_num_eq(xan_proper_list_len(p), 3)) and
            al_truthy(xan_name_sym_p(head(p))) and
            (not al_truthy(xan_rest_kw_p(head(p))))):
            pn = head(p)
            pt = head(tail(p))
            if (pn in seen):
                return cons(None, ("Duplicate parameter '" + str(pn) + "' in " + ctx))
            else:
                return xan_let_ok(
                    (ept(xan_resolve_param_type_expr(pt, tmap, norm_amap, tp_set, ep_set, ctx)))(),
                    (
                        lambda nreqs:
                            xan_parse_params(tail(ps), tmap, norm_amap, tp_set, ep_set, ctx, map_put(seen, pn, True), cons(pn, names), cons(ept, types), True, nreqs)
                    )((cons(nth(2, p), reqs) if al_num_eq(xan_proper_list_len(p), 3) else reqs))
                )
        else:
            return xan_err_cat("Malformed parameter spec in ", ctx)

# Resolve annotations now, retaining them on binders for the symbolic RHS check.
def xan_norm_let_binds(binds, tmap, norm_amap, tp_set, ep_set, ctx, acc):
    if (binds is None):
        return cons(True, reverse(acc))
    elif (not pairp(binds)):
        return xan_err_cat("Malformed let bindings in ", ctx)
    else:
        b = head(binds)
        lp = (xan_let_lhs_parts(head(b)) if (pairp(b) and al_num_eq(xan_proper_list_len(b), 2)) else None)
        if (lp is None):
            return xan_err_cat("Malformed let binding in ", ctx)
        else:
            return xan_let_ok(
                (nlhs(
                    (
                        cons(True, head(lp))
                        if symbolp(head(b))
                        else xan_let_ok(
                            (ty(xan_resolve_type_expr(tail(lp), tmap, norm_amap, tp_set, ep_set, ctx)))(),
                            cons(True, [head(lp), ty])
                        )
                    )
                ))(nrhs(xan_norm_let_expr(head(tail(b)), tmap, norm_amap, tp_set, ep_set, ctx))),
                xan_norm_let_binds(tail(binds), tmap, norm_amap, tp_set, ep_set, ctx, cons([nlhs, nrhs], acc))
            )

# Resolve annotations on typed let/let*/par-let bindings across a list of expressions.
def xan_norm_let_list(xs, tmap, norm_amap, tp_set, ep_set, ctx, acc):
    if (xs is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (r(xan_norm_let_expr(head(xs), tmap, norm_amap, tp_set, ep_set, ctx)))(),
            xan_norm_let_list(tail(xs), tmap, norm_amap, tp_set, ep_set, ctx, cons(r, acc))
        )

# Resolve annotations on typed let bindings inside cond clauses.
def xan_norm_let_cond(cls, tmap, norm_amap, tp_set, ep_set, ctx, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xan_proper_list_p(cl))):
            return xan_let_ok(
                (r(xan_norm_let_list(cl, tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                xan_norm_let_cond(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(r, acc))
            )
        else:
            return xan_norm_let_cond(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(cl, acc))

# Resolve annotations on typed let bindings inside case clause bodies while preserving literal keys.
def xan_norm_let_case(cls, tmap, norm_amap, tp_set, ep_set, ctx, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xan_proper_list_p(cl)) and pairp(tail(cl))):
            return xan_let_ok(
                (r(xan_norm_let_list(tail(cl), tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                xan_norm_let_case(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(cons(head(cl), r), acc))
            )
        else:
            return xan_norm_let_case(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(cl, acc))

# Resolve annotations on typed let bindings inside match :when guards and clause bodies while preserving patterns.
def xan_norm_let_match(cls, tmap, norm_amap, tp_set, ep_set, ctx, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        cl = head(cls)
        sr = xan_split_match_clause(cl)
        if (al_at(sr, 0) is None):
            return xan_norm_let_match(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(cl, acc))
        else:
            return xan_let_ok(
                (ng(
                    (
                        xan_norm_let_expr(al_at(sr, 3), tmap, norm_amap, tp_set, ep_set, ctx)
                        if al_truthy(al_at(sr, 2))
                        else cons(True, None)
                    )
                ))(nb(xan_norm_let_list(al_at(sr, 4), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                (
                    lambda ncl:
                        xan_norm_let_match(tail(cls), tmap, norm_amap, tp_set, ep_set, ctx, cons(ncl, acc))
                )((
                        cons(al_at(sr, 1), cons(sym(":when"), cons(ng, nb)))
                        if al_truthy(al_at(sr, 2))
                        else cons(al_at(sr, 1), nb)
                    ))
            )

# Recursively resolve typed let/let*/par-let binding annotations in an expression, skipping quotes/patterns.
def xan_norm_let_expr(expr, tmap, norm_amap, tp_set, ep_set, ctx):
    if (not (pairp(expr) and al_truthy(xan_proper_list_p(expr)))):
        return cons(True, expr)
    else:
        hd = head(expr)
        args = tail(expr)
        if (not symbolp(hd)):
            return xan_norm_let_list(expr, tmap, norm_amap, tp_set, ep_set, ctx, None)
        elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return cons(True, expr)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and pairp(args)):
            return xan_let_ok(
                (nb(xan_norm_let_binds(head(args), tmap, norm_amap, tp_set, ep_set, ctx, None)))(nbody(xan_norm_let_list(tail(args), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                cons(True, cons(hd, cons(nb, nbody)))
            )
        elif ((al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))) and pairp(args) and pairp(tail(args))):
            return xan_let_ok(
                (np(xan_norm_let_expr(head(tail(args)), tmap, norm_amap, tp_set, ep_set, ctx)))(nbody(xan_norm_let_list(tail(tail(args)), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                cons(True, cons(hd, cons(head(args), cons(np, nbody))))
            )
        elif (al_eq(hd, sym("cond")) and pairp(args)):
            return xan_let_ok(
                (nc(xan_norm_let_cond(args, tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                cons(True, cons(hd, nc))
            )
        elif (al_eq(hd, sym("case")) and pairp(args)):
            return xan_let_ok(
                (ns(xan_norm_let_expr(head(args), tmap, norm_amap, tp_set, ep_set, ctx)))(nc(xan_norm_let_case(tail(args), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                cons(True, cons(hd, cons(ns, nc)))
            )
        elif (al_eq(hd, sym("match")) and pairp(args)):
            return xan_let_ok(
                (ns(xan_norm_let_expr(head(args), tmap, norm_amap, tp_set, ep_set, ctx)))(nc(xan_norm_let_match(tail(args), tmap, norm_amap, tp_set, ep_set, ctx, None))),
                cons(True, cons(hd, cons(ns, nc)))
            )
        elif (al_eq(hd, sym("lambda")) and pairp(args)):
            if (pairp(tail(args)) and al_truthy(xan_arrow_sym_p(head(tail(args)))) and pairp(tail(tail(args)))):
                return xan_let_ok(
                    (nbody(xan_norm_let_list(tail(tail(tail(args))), tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                    cons(True, cons(hd, cons(head(args), cons(head(tail(args)), cons(nth(2, args), nbody)))))
                )
            else:
                return xan_let_ok(
                    (nbody(xan_norm_let_list(tail(args), tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                    cons(True, cons(hd, cons(head(args), nbody)))
                )
        else:
            return xan_let_ok(
                (na(xan_norm_let_list(args, tmap, norm_amap, tp_set, ep_set, ctx, None)))(),
                cons(True, cons(hd, na))
            )

# Parse contract clauses (requires / ensures / decreases) before function body
def xan_parse_clauses(rest, reqs, ens, decs):
    if (rest is None):
        return [reverse(reqs), reverse(ens), reverse(decs), None]
    else:
        f = head(rest)
        if (pairp(f) and al_truthy(xan_proper_list_p(f)) and symbolp(head(f))):
            if al_eq(head(f), sym("requires")):
                return xan_parse_clauses(tail(rest), xan_rev_append(tail(f), reqs), ens, decs)
            elif al_eq(head(f), sym("ensures")):
                return xan_parse_clauses(tail(rest), reqs, xan_rev_append(tail(f), ens), decs)
            elif al_eq(head(f), sym("decreases")):
                return xan_parse_clauses(tail(rest), reqs, ens, xan_rev_append(tail(f), decs))
            else:
                return [reverse(reqs), reverse(ens), reverse(decs), rest]
        else:
            return [reverse(reqs), reverse(ens), reverse(decs), rest]

# Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` symbol occur
# anywhere in a form, call heads included (quote and __xa_vec_lit subforms skipped)?
def xan_cc_ret_mentions_result_loop(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            if al_equal(string_downcase(str(e)), "result"):
                return True
            else:
                return xan_cc_ret_mentions_result_loop(rem)
        elif pairp(e):
            hd = head(e)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
                return xan_cc_ret_mentions_result_loop(rem)
            else:
                return xan_cc_ret_mentions_result_loop(cons(head(e), cons(tail(e), rem)))
        else:
            return xan_cc_ret_mentions_result_loop(rem)

# Mirror of the compiler's xa-ret-pred-head-p (second return-spec item starts with a refinement predicate).
def xan_cc_ret_pred_head_p(p0):
    return (
        (
            (
                lambda s:
                    (
                        al_equal(s, "=") or
                        (
                            al_equal(s, "<") or
                            (
                                al_equal(s, ">") or
                                (
                                    al_equal(s, "<=") or
                                    (
                                        al_equal(s, ">=") or
                                        (
                                            al_equal(s, "fx=") or
                                            (
                                                al_equal(s, "fx<") or
                                                (
                                                    al_equal(s, "fx>") or
                                                    (
                                                        al_equal(s, "fx<=") or
                                                        (
                                                            al_equal(s, "fx>=") or
                                                            (
                                                                al_equal(s, "f64=") or
                                                                (
                                                                    al_equal(s, "f64<") or
                                                                    (
                                                                        al_equal(s, "f64>") or
                                                                        (
                                                                            al_equal(s, "and") or
                                                                            (
                                                                                al_equal(s, "or") or
                                                                                (
                                                                                    al_equal(s, "not") or
                                                                                    (
                                                                                        al_equal(s, "eq") or
                                                                                        (
                                                                                            al_equal(s, "equal") or
                                                                                            (
                                                                                                al_equal(s, "null") or
                                                                                                (
                                                                                                    al_equal(s, "pairp") or
                                                                                                    (
                                                                                                        al_equal(s, "vecp") or
                                                                                                        (
                                                                                                            al_equal(s, "pvecp") or
                                                                                                            (
                                                                                                                al_equal(s, "mapp") or
                                                                                                                (al_equal(s, "numberp") or (al_equal(s, "stringp") or al_equal(s, "symbolp")))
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
            )(string_downcase(str(head(p0))))
            if symbolp(head(p0))
            else None
        )
        if pairp(p0)
        else None
    )

# Decide exactly like the compiler's return splitter whether `(T0 P0)` is a refinement (type T0 plus runtime
# ensures P0), so no contract the compiler emits is dropped (e.g. `(list (fail result))`, V-03).
def xan_cc_ret_split_p(rawret, tmap, tp_set, ep_set):
    if (not (pairp(rawret) and al_num_eq(xan_proper_list_len(rawret), 2) and pairp(head(tail(rawret))))):
        return None
    else:
        t0 = head(rawret)
        p0 = head(tail(rawret))
        ment = (xan_cc_ret_mentions_result_loop([p0]) if (not (sym("result") in tp_set)) else None)
        if (not symbolp(t0)):
            return True
        else:
            ts = string_downcase(str(t0))
            if (al_equal(ts, "values") or
                al_equal(ts, "fn") or
                al_equal(ts, "struct") or
                al_equal(ts, "?") or
                al_equal(ts, "or") or
                al_equal(ts, "tuple")):
                return None
            elif ((not (tmap is None)) and (t0 in tmap)):
                if (xan_tmap_arity(tmap, t0) > 0):
                    return ment
                else:
                    return True
            elif (al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "future") or
                al_equal(ts, "pid")):
                if ((not al_truthy(ment)) and
                    symbolp(head(p0)) and
                    al_equal(string_downcase(str(head(p0))), "or") and
                    al_truthy(xan_type_expr_p(p0, tmap, tp_set, ep_set, None))):
                    return None
                else:
                    return (ment if al_truthy(ment) else xan_cc_ret_pred_head_p(p0))
            elif al_truthy(xan_packed_vec_base_p(xan_unbang_type_str(t0))):
                return (ment if al_truthy(ment) else xan_cc_ret_pred_head_p(p0))
            else:
                return True

# Build the implicit length invariant contributed by a length-indexed vector type, or nil when the type carries
# no length or its element lanes are unmodelled floats (f32-vec/f64-vec stay fail-closed).
def xan_tylen_fact(ty, subj):
    if (not (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty)))):
        return None
    else:
        hd = head(ty)
        bs = xan_unbang_type_str(hd)
        n = xan_proper_list_len(tail(ty))
        if (al_equal(bs, "vec") and al_num_eq(n, 2) and al_truthy(xan_tylen_lit_p(nth(2, ty)))):
            return [sym("="), [sym("vec-len"), subj], nth(2, ty)]
        elif (al_truthy(xan_packed_vec_base_p(bs)) and
            al_num_eq(n, 1) and
            al_truthy(xan_tylen_lit_p(head(tail(ty))))):
            op = xan_tylen_len_op(bs)
            if (op is None):
                return None
            else:
                return [sym("="), [op, subj], head(tail(ty))]
        else:
            return None

# Collect, in parameter order, the implicit length invariants a function's length-indexed parameter types assume.
def xan_tylen_param_facts(names, types, acc):
    if ((names is None) or (types is None)):
        return reverse(acc)
    else:
        f = xan_tylen_fact(head(types), head(names))
        return xan_tylen_param_facts(tail(names), tail(types), (acc if (f is None) else cons(f, acc)))

# Build the proof obligation a length-indexed return type adds, so the length is checked rather than assumed.
def xan_tylen_ret_ens(ty):
    f = xan_tylen_fact(ty, sym("result"))
    if (f is None):
        return None
    else:
        return [f]

# Parse a plain or polymorphic def/defun/def-/defun-local form ->
# (cons t (vec nm pnames ptypes ret-ty cap-mode cap-spec reqs ens decs body fn-tparams fn-eparams has-rest))
def xan_parse_defun(f, tmap, norm_amap):
    if (xan_proper_list_len(f) < 4):
        return cons(None, "Malformed def/defun form")
    else:
        hdr = xan_parse_def_header(head(tail(f)))
        ps = nth(2, f)
        if (hdr is None):
            return cons(None, "Invalid function header")
        elif al_truthy(xan_reserved_op_p(head(hdr))):
            return cons(None, ("Cannot redefine builtin/special op '" + str(head(hdr)) + "'"))
        elif (not al_truthy(xan_proper_list_p(ps))):
            return xan_err_cat("Malformed parameter list in ", str(head(hdr)))
        else:
            nm = head(hdr)
            raw_ps = tail(hdr)
            return xan_let_ok(
                (sp(xan_split_def_params(raw_ps, ("function " + str(nm)))))(),
                (
                    lambda tps:
                        (
                            lambda eps:
                                (
                                    lambda tp_set:
                                        (
                                            lambda ep_set:
                                                xan_let_ok(
                                                    (pv(xan_parse_params(ps, tmap, norm_amap, tp_set, ep_set, str(nm), {}, None, None, None, None)))(),
                                                    (
                                                        lambda pnames:
                                                            (
                                                                lambda ptypes:
                                                                    (
                                                                        lambda ireqs:
                                                                            (
                                                                                lambda has_rest:
                                                                                    (
                                                                                        lambda rest0:
                                                                                            (
                                                                                                lambda has_ret:
                                                                                                    (
                                                                                                        lambda ret_spec:
                                                                                                            (
                                                                                                                lambda ret_is_ref:
                                                                                                                    (
                                                                                                                        lambda raw_ret_ty:
                                                                                                                            (
                                                                                                                                lambda iens:
                                                                                                                                    xan_let_ok(
                                                                                                                                        (_amb(
                                                                                                                                            (
                                                                                                                                                cons(
                                                                                                                                                    None,
                                                                                                                                                    ("Ambiguous return spec in " + str(nm) + ": the compiler treats it as a refinement because it mentions `result`" + " (rename the `result`/`Result` type or alias)")
                                                                                                                                                )
                                                                                                                                                if (al_truthy(ret_is_ref) and al_truthy(xan_type_expr_p(ret_spec, tmap, tp_set, ep_set, True)))
                                                                                                                                                else cons(True, None)
                                                                                                                                            )
                                                                                                                                        ))(
                                                                                                                                            ret_ty(
                                                                                                                                                (
                                                                                                                                                    xan_resolve_def_ret_type_expr(raw_ret_ty, tmap, norm_amap, tp_set, ep_set, ("return type of " + str(nm)))
                                                                                                                                                    if al_truthy(has_ret)
                                                                                                                                                    else cons(True, None)
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        ),
                                                                                                                                        (
                                                                                                                                            lambda rest1:
                                                                                                                                                (
                                                                                                                                                    lambda has_cap:
                                                                                                                                                        (
                                                                                                                                                            lambda cinfo:
                                                                                                                                                                (
                                                                                                                                                                    cons(None, al_at(cinfo, 1))
                                                                                                                                                                    if (not (al_at(cinfo, 1) is None))
                                                                                                                                                                    else xan_let_ok(
                                                                                                                                                                        (vlr(xan_t12_vlen_sig_facts(pnames, ptypes, ret_ty, tps, str(nm))))(
                                                                                                                                                                            rfp(xan_t12_refine_param_facts_in(ps, norm_amap, tp_set, str(nm), None)),
                                                                                                                                                                            rfr(xan_t12_refine_ret_ens_in(raw_ret_ty, norm_amap, tp_set, str(nm)))
                                                                                                                                                                        ),
                                                                                                                                                                        (
                                                                                                                                                                            lambda rest2:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda pure_p:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda lreqs:
                                                                                                                                                                                                (
                                                                                                                                                                                                    lambda lens:
                                                                                                                                                                                                        (
                                                                                                                                                                                                            lambda clv:
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    lambda reqs:
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            lambda ens:
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    lambda decs:
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            lambda body:
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    cons(None, ("Empty function body in " + str(nm)))
                                                                                                                                                                                                                                                    if (body is None)
                                                                                                                                                                                                                                                    else xan_let_ok(
                                                                                                                                                                                                                                                        (reqs1(xan_norm_let_list(reqs, tmap, norm_amap, tp_set, ep_set, str(nm), None)))(
                                                                                                                                                                                                                                                            ens1(xan_norm_let_list(ens, tmap, norm_amap, tp_set, ep_set, str(nm), None)),
                                                                                                                                                                                                                                                            decs1(xan_norm_let_list(decs, tmap, norm_amap, tp_set, ep_set, str(nm), None)),
                                                                                                                                                                                                                                                            body1(xan_norm_let_list(body, tmap, norm_amap, tp_set, ep_set, str(nm), None))
                                                                                                                                                                                                                                                        ),
                                                                                                                                                                                                                                                        cons(
                                                                                                                                                                                                                                                            True,
                                                                                                                                                                                                                                                            [
                                                                                                                                                                                                                                                                nm,
                                                                                                                                                                                                                                                                pnames,
                                                                                                                                                                                                                                                                ptypes,
                                                                                                                                                                                                                                                                ret_ty,
                                                                                                                                                                                                                                                                al_at(cinfo, 0),
                                                                                                                                                                                                                                                                al_at(cinfo, 2),
                                                                                                                                                                                                                                                                reqs1,
                                                                                                                                                                                                                                                                ens1,
                                                                                                                                                                                                                                                                decs1,
                                                                                                                                                                                                                                                                body1,
                                                                                                                                                                                                                                                                tps,
                                                                                                                                                                                                                                                                eps,
                                                                                                                                                                                                                                                                has_rest
                                                                                                                                                                                                                                                            ]
                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                        )(al_at(clv, 3))
                                                                                                                                                                                                                                )(al_at(clv, 2))
                                                                                                                                                                                                                        )(al_at(clv, 1))
                                                                                                                                                                                                                )(al_at(clv, 0))
                                                                                                                                                                                                        )(xan_parse_clauses(rest2, reverse(xan_append_fast(lreqs, ireqs)), reverse(xan_append_fast(iens, lens)), None))
                                                                                                                                                                                                )(xan_append_fast(
                                                                                                                                                                                                        (xan_append_fast(xan_t12_implicit_ret_ens(ret_ty), tail(vlr)) if al_truthy(pure_p) else None),
                                                                                                                                                                                                        rfr
                                                                                                                                                                                                    ))
                                                                                                                                                                                        )((
                                                                                                                                                                                                xan_append_fast(xan_t12_implicit_param_facts(pnames, ptypes), xan_append_fast(head(vlr), rfp))
                                                                                                                                                                                                if al_truthy(pure_p)
                                                                                                                                                                                                else None
                                                                                                                                                                                            ))
                                                                                                                                                                                )(al_eq(al_at(cinfo, 0), sym("pure")))
                                                                                                                                                                        )((tail(rest1) if al_truthy(has_cap) else rest1))
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                        )((xan_parse_fn_cap_spec(head(rest1), ep_set) if al_truthy(has_cap) else [sym("pure"), None, ""]))
                                                                                                                                                )((
                                                                                                                                                        (pairp(tail(rest1)) if al_truthy(xan_cap_form_p(head(rest1))) else None)
                                                                                                                                                        if pairp(rest1)
                                                                                                                                                        else None
                                                                                                                                                    ))
                                                                                                                                        )((tail(tail(rest0)) if al_truthy(has_ret) else rest0))
                                                                                                                                    )
                                                                                                                            )(([head(tail(ret_spec))] if al_truthy(ret_is_ref) else None))
                                                                                                                    )(((head(ret_spec) if al_truthy(ret_is_ref) else ret_spec) if al_truthy(has_ret) else None))
                                                                                                            )((xan_cc_ret_split_p(ret_spec, tmap, tp_set, ep_set) if al_truthy(has_ret) else None))
                                                                                                    )((head(tail(rest0)) if al_truthy(has_ret) else None))
                                                                                            )((
                                                                                                    (pairp(tail(rest0)) if al_truthy(xan_arrow_sym_p(head(rest0))) else None)
                                                                                                    if pairp(rest0)
                                                                                                    else None
                                                                                                ))
                                                                                    )(tail(tail(tail(f))))
                                                                            )(al_at(pv, 4))
                                                                    )(al_at(pv, 3))
                                                            )(al_at(pv, 1))
                                                    )(al_at(pv, 0))
                                                )
                                        )(xan_mod_bind_syms(eps, {}))
                                )(xan_mod_bind_syms(tps, {}))
                        )(tail(sp))
                )(head(sp))
            )

# Collect all declarations: structs, datas, defuns, laws
# Returns (cons t (vec smap snames dmap vmap defuns dmap-fns laws effects allowed))
# Generate module-flattened constructor aliases (mod__make-S) when a struct name contains '__'.
def xan_struct_make_syms_loop(nstr, i, n, acc):
    if (al_wrap((i + 1)) >= n):
        return acc
    elif (al_num_eq(al_at(nstr, i), 95) and al_num_eq(al_at(nstr, al_wrap((i + 1))), 95)):
        cand = string_to_symbol((al_sub(nstr, 0, i) + "__make-" + al_sub(nstr, al_wrap((i + 2)), n)))
        return xan_struct_make_syms_loop(nstr, al_wrap((i + 1)), n, cons(cand, acc))
    else:
        return xan_struct_make_syms_loop(nstr, al_wrap((i + 1)), n, acc)

# Return all valid make-S constructor symbol spellings for a struct (plain and module-flattened).
def xan_struct_make_syms(sn):
    nstr = string_downcase(str(sn))
    mk1 = string_to_symbol(("make-" + nstr))
    return cons(mk1, xan_struct_make_syms_loop(nstr, 0, al_len(nstr), None))

# Collect generated accessor (S-f) and functional updater (S-with-f) symbols for a struct's fields.
def xan_struct_field_op_syms(nstr, fields, acc):
    if (fields is None):
        return reverse(acc)
    else:
        fn = string_downcase(str(head(head(fields))))
        return xan_struct_field_op_syms(nstr, tail(fields), cons(string_to_symbol((nstr + "-with-" + fn)), cons(string_to_symbol((nstr + "-" + fn)), acc)))

# Collect all auto-generated predicate, constructor, accessor, and updater symbols for a struct.
def xan_struct_op_syms(sn, fields):
    nstr = string_downcase(str(sn))
    mks = xan_struct_make_syms(sn)
    pr = string_to_symbol((nstr + "-p"))
    return xan_append_fast(cons(pr, mks), xan_struct_field_op_syms(nstr, fields, None))

# Collect generated field accessor (V-f) symbols for one ADT variant.
def xan_data_var_field_op_syms(vstr, fspecs, acc):
    if (fspecs is None):
        return reverse(acc)
    else:
        fn = string_downcase(str(head(head(fspecs))))
        return xan_data_var_field_op_syms(vstr, tail(fspecs), cons(string_to_symbol((vstr + "-" + fn)), acc))

# Collect constructor, predicate, and field-accessor symbols for all variants of an ADT.
def xan_data_var_op_syms(vars, acc):
    if (vars is None):
        return acc
    else:
        v = head(vars)
        vn = head(v)
        vstr = string_downcase(str(vn))
        fops = xan_data_var_field_op_syms(vstr, tail(v), None)
        return xan_data_var_op_syms(tail(vars), xan_append_fast(acc, cons(vn, cons(string_to_symbol((vstr + "-p")), fops))))

# Collect all auto-generated predicate, constructor, and accessor symbols for a data declaration.
def xan_data_op_syms(dname, vars):
    return cons(string_to_symbol((string_downcase(str(dname)) + "-p")), xan_data_var_op_syms(vars, None))

# Reserve generated struct/ADT operator symbols, failing closed on builtin or user-definition collisions.
def xan_claim_op_syms(ops, used, allowed, ctx):
    if (ops is None):
        return cons(True, cons(used, allowed))
    else:
        op = head(ops)
        if al_truthy(xan_reserved_op_p(op)):
            return cons(
                None,
                ("Name collision in " + ctx + ": generated op '" + str(op) + "' collides with reserved/builtin op")
            )
        elif (op in used):
            return cons(
                None,
                ("Name collision in " + ctx + ": generated op '" + str(op) + "' collides with existing definition")
            )
        else:
            return xan_claim_op_syms(tail(ops), map_put(used, op, True), map_put(allowed, op, True), ctx)

# Collect and validate all top-level struct, data, type, defun, and law declarations and check struct acyclicity.
def xan_collect_decls(forms, tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, laws, effects, allowed, used):
    if (forms is None):
        return xan_let_ok(
            (cr(xan_check_all_struct_cycles(reverse(snames), smap, {})))(),
            cons(
                True,
                [smap, reverse(snames), dmap, vmap, reverse(defuns), fnmap, reverse(laws), effects, allowed]
            )
        )
    else:
        f = head(forms)
        if ((not pairp(f)) or (not al_truthy(xan_proper_list_p(f))) or (not symbolp(head(f)))):
            return cons(None, "Unsupported non-list top-level form in verified program")
        else:
            hd = head(f)
            if (al_eq(hd, sym("struct")) or al_eq(hd, sym("defstruct"))):
                hdr = xan_parse_type_header(head(tail(f)))
                sn = head(hdr)
                tps = tail(hdr)
                tchk = xan_validate_tparams(tps, ("struct " + str(sn)))
                if ((sn in smap) or (sn in dmap)):
                    return cons(None, ("Duplicate type definition '" + str(sn) + "'"))
                elif (head(tchk) is None):
                    return tchk
                else:
                    tp_set = xan_mod_bind_syms(tps, {})
                    return xan_let_ok(
                        (fr(xan_parse_field_specs(tail(tail(f)), tmap, norm_amap, tp_set, ("struct " + str(sn)), {}, None)))(cl(xan_claim_op_syms(xan_struct_op_syms(sn, fr), used, allowed, ("struct " + str(sn))))),
                        (
                            lambda srec:
                                xan_collect_decls(tail(forms), tmap, norm_amap, map_put(smap, sn, srec), cons(sn, snames), dmap, vmap, defuns, fnmap, laws, effects, tail(cl), head(cl))
                        )([tps, fr])
                    )
            elif al_eq(hd, sym("data")):
                hdr = xan_parse_type_header(head(tail(f)))
                dn = head(hdr)
                tps = tail(hdr)
                tchk = xan_validate_tparams(tps, ("data " + str(dn)))
                if ((dn in smap) or (dn in dmap)):
                    return cons(None, ("Duplicate type definition '" + str(dn) + "'"))
                elif (head(tchk) is None):
                    return tchk
                else:
                    tp_set = xan_mod_bind_syms(tps, {})
                    return xan_let_ok(
                        (vr(xan_parse_data_variants(dn, tail(tail(f)), tmap, norm_amap, tp_set, vmap, None)))(),
                        (
                            lambda vlist:
                                (
                                    lambda vmap1:
                                        (
                                            lambda drec:
                                                (
                                                    cons(None, ("Data type '" + str(dn) + "' must have at least one variant"))
                                                    if (vlist is None)
                                                    else xan_let_ok(
                                                        (cl(xan_claim_op_syms(xan_data_op_syms(dn, vlist), used, allowed, ("data " + str(dn)))))(),
                                                        xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, map_put(dmap, dn, drec), vmap1, defuns, fnmap, laws, effects, tail(cl), head(cl))
                                                    )
                                                )
                                        )([tps, vlist])
                                )(tail(vr))
                        )(head(vr))
                    )
            elif al_eq(hd, sym("type")):
                return xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, laws, effects, allowed, used)
            elif al_truthy(xan_def_head_p(hd)):
                return xan_let_ok(
                    (d(xan_parse_defun(f, tmap, norm_amap)))(),
                    (
                        lambda nm:
                            (
                                lambda cap_mode:
                                    (cons(
                                        None,
                                        ("Name collision: function '" + str(nm) + "' collides with existing function or struct/data op")
                                    ) if ((nm in fnmap) or (nm in used)) else (cons(
                                        None,
                                        ("Verification error in " + str(nm) + ": effectful function cannot have requires/ensures/decreases contracts")
                                    ) if (al_eq(cap_mode, sym("effect")) and
                                        ((not (al_at(d, 6) is None)) or (not (al_at(d, 7) is None)) or (not (al_at(d, 8) is None)))) else (
                                        lambda eff1, all1:
                                            xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, cons(d, defuns), map_put(fnmap, nm, d), laws, eff1, all1, map_put(used, nm, True))
                                    )((map_put(effects, nm, al_at(d, 5)) if al_eq(cap_mode, sym("effect")) else effects), (map_put(allowed, nm, True) if al_eq(cap_mode, sym("pure")) else allowed))))
                            )(al_at(d, 4))
                    )(al_at(d, 0))
                )
            elif (al_eq(hd, sym("law")) or al_eq(hd, sym("bidi-law")) or al_eq(hd, sym("verify-theorem"))):
                if (not al_truthy(xan_law_form_valid_p(f))):
                    return cons(None, "Malformed law/verify-theorem form")
                else:
                    lctx = ("law " + str(head(tail(f))))
                    return xan_let_ok(
                        (vchk(xan_check_unique_syms(nth(2, f), {}, lctx)))(
                            nlhs(xan_norm_let_expr(nth(3, f), tmap, norm_amap, {}, {}, lctx)),
                            nrhs(xan_norm_let_expr(nth(4, f), tmap, norm_amap, {}, {}, lctx))
                        ),
                        (
                            lambda nf:
                                xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, cons(nf, laws), effects, allowed, used)
                        )([head(f), head(tail(f)), nth(2, f), nlhs, nrhs])
                    )
            elif (al_eq(hd, sym("export")) or al_eq(hd, sym("export-c"))):
                return xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, laws, effects, allowed, used)
            elif al_eq(hd, sym("extern-c")):
                eff1 = (
                    map_put(effects, head(tail(f)), "!ffi")
                    if (pairp(tail(f)) and symbolp(head(tail(f))))
                    else effects
                )
                return xan_collect_decls(tail(forms), tmap, norm_amap, smap, snames, dmap, vmap, defuns, fnmap, laws, eff1, allowed, used)
            else:
                return cons(None, ("Unsupported top-level form (" + str(hd) + ") in verified program"))

# Static Purity + Lexical Shadowing + Duplicate Binder + Match Exhaustiveness Auditor
# Validate match pattern structure, arities, and (or ...) branch consistency while detecting duplicate binders.
def xan_pat_collect_vars(pat, vmap, smap, seen, ctx):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return cons(True, seen)
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or ((pat in vmap) and (al_at(vmap.get(pat), 2) is None))):
            return cons(True, seen)
        elif (pat in seen):
            return cons(None, ("Match error: duplicate pattern variable '" + str(pat) + "' in " + ctx))
        else:
            return cons(True, map_put(seen, pat, True))
    elif (pairp(pat) and al_truthy(xan_proper_list_p(pat)) and symbolp(head(pat))):
        hd = head(pat)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return cons(True, seen)
        elif al_truthy(xan_t18a_pat_head_p(hd)):
            return xan_pat_collect_vars_list(tail(pat), vmap, smap, seen, ctx)
        elif al_eq(hd, sym("or")):
            if (tail(pat) is None):
                return xan_err_cat("Match error: empty (or) pattern in ", ctx)
            else:
                return xan_pat_check_or_alts(tail(pat), vmap, smap, seen, ctx, None)
        elif al_eq(hd, sym("cons")):
            if (not al_num_eq(xan_proper_list_len(tail(pat)), 2)):
                return xan_err_cat("Match error: cons pattern expects 2 args in ", ctx)
            else:
                return xan_pat_collect_vars_list(tail(pat), vmap, smap, seen, ctx)
        elif (hd in vmap):
            nf = xan_proper_list_len(al_at(vmap.get(hd), 2))
            if (not al_num_eq(xan_proper_list_len(tail(pat)), nf)):
                return cons(None, ("Match error: variant '" + str(hd) + "' expects " + str(nf) + " fields in " + ctx))
            else:
                return xan_pat_collect_vars_list(tail(pat), vmap, smap, seen, ctx)
        elif (hd in smap):
            nf = xan_proper_list_len(al_at(smap.get(hd), 1))
            if (not al_num_eq(xan_proper_list_len(tail(pat)), nf)):
                return cons(None, ("Match error: struct '" + str(hd) + "' expects " + str(nf) + " fields in " + ctx))
            else:
                return xan_pat_collect_vars_list(tail(pat), vmap, smap, seen, ctx)
        else:
            return cons(None, ("Match error: unknown pattern constructor '" + str(hd) + "' in " + ctx))
    else:
        return xan_err_cat("Match error: invalid pattern in ", ctx)

# Validate a sequence of nested match sub-patterns while accumulating bound variables.
def xan_pat_collect_vars_list(ps, vmap, smap, seen, ctx):
    if (ps is None):
        return cons(True, seen)
    else:
        return xan_let_ok(
            (r(xan_pat_collect_vars(head(ps), vmap, smap, seen, ctx)))(),
            xan_pat_collect_vars_list(tail(ps), vmap, smap, r, ctx)
        )

# Check that every key in a list is present in a comparison map.
def xan_map_same_keys_loop[K, V](ks: list[K], m2: dict[K, V]) -> bool:
    return xan_list_all_p((lambda x: al_bool((x in m2))), ks)

# Extract the list of variables bound by a match pattern (excluding wildcards, literals, and nullary ADTs).
def xan_pat_var_list(pat, vmap, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        if (al_eq(pat, sym("_")) or ((pat in vmap) and (al_at(vmap.get(pat), 2) is None))):
            return acc
        else:
            return cons(pat, acc)
    elif (pairp(pat) and al_truthy(xan_proper_list_p(pat)) and symbolp(head(pat))):
        if (al_eq(head(pat), sym("quote")) or
            al_eq(head(pat), sym("__xa_vec_lit")) or
            al_eq(head(pat), sym("__xan_float"))):
            return acc
        elif al_eq(head(pat), sym("or")):
            if pairp(tail(pat)):
                return xan_pat_var_list(head(tail(pat)), vmap, acc)
            else:
                return acc
        else:
            return xan_pat_var_list_loop(tail(pat), vmap, acc)
    else:
        return acc

# Collect pattern-bound variables across a list of sub-patterns.
def xan_pat_var_list_loop(ps, vmap, acc):
    if (ps is None):
        return acc
    else:
        return xan_pat_var_list_loop(tail(ps), vmap, xan_pat_var_list(head(ps), vmap, acc))

# Verify that every branch of an (or ...) pattern binds the exact same set of pattern variables.
def xan_pat_check_or_alts(alts, vmap, smap, outer_seen, ctx, ref_info):
    if (alts is None):
        return cons(True, (outer_seen if (ref_info is None) else tail(ref_info)))
    else:
        return xan_let_ok(
            (r(xan_pat_collect_vars(head(alts), vmap, smap, outer_seen, ctx)))(),
            (
                lambda alt_vars, alt_map:
                    (
                        xan_pat_check_or_alts(tail(alts), vmap, smap, outer_seen, ctx, cons(alt_vars, alt_map))
                        if (ref_info is None)
                        else (
                            lambda ref_vars, ref_map:
                                (
                                    xan_pat_check_or_alts(tail(alts), vmap, smap, outer_seen, ctx, ref_info)
                                    if (al_truthy(xan_map_same_keys_loop(ref_vars, alt_map)) and
                                        al_truthy(xan_map_same_keys_loop(alt_vars, ref_map)))
                                    else cons(None, ("Match error: (or ...) alternatives bind different variables in " + ctx))
                                )
                        )(head(ref_info), tail(ref_info))
                    )
            )(xan_pat_var_list(head(alts), vmap, None), r)
        )

# Return true if a match pattern always succeeds (wildcard or a variable that is not a nullary ADT constructor).
def xan_pat_irrefutable_p(pat, vmap):
    if al_eq(pat, sym("_")):
        return True
    elif al_eq(pat, sym("__xt18a_end")):
        return None
    elif al_truthy(xan_name_sym_p(pat)):
        return al_bool((not ((pat in vmap) and (al_at(vmap.get(pat), 2) is None))))
    else:
        return None

# Return the owning ADT name if a pattern matches a declared ADT constructor, else nil.
def xan_pat_adt_type(pat, vmap):
    if (symbolp(pat) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
        return al_at(vmap.get(pat), 0)
    elif (pairp(pat) and
        al_truthy(xan_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (head(pat) in vmap)):
        return al_at(vmap.get(head(pat)), 0)
    else:
        return None

# Return the constructor name if a pattern unconditionally covers that variant (nullary or all-irrefutable subpats).
def xan_pat_top_ctor_covered(pat, vmap):
    if (symbolp(pat) and (pat in vmap) and (al_at(vmap.get(pat), 2) is None)):
        return pat
    elif (pairp(pat) and
        al_truthy(xan_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (head(pat) in vmap)):
        if al_truthy(xan_all_irref_pats_p(tail(pat), vmap)):
            return head(pat)
        else:
            return None
    else:
        return None

# Check that every sub-pattern in a constructor pattern is irrefutable.
def xan_all_irref_pats_p(ps, vmap):
    if (ps is None):
        return True
    else:
        return (
            xan_all_irref_pats_p(tail(ps), vmap)
            if al_truthy(xan_pat_irrefutable_p(head(ps), vmap))
            else None
        )

# Distribute nested `(or ...)` patterns inside constructor arguments into a list of flat patterns (bounded by cap).
def xan_dist_pat_or(pat, cap):
    if (cap <= 0):
        return [pat]
    elif (pairp(pat) and al_truthy(xan_proper_list_p(pat)) and al_eq(head(pat), sym("or"))):
        return xan_dist_pat_or_alts(tail(pat), cap, None)
    elif (pairp(pat) and
        al_truthy(xan_proper_list_p(pat)) and
        symbolp(head(pat)) and
        (not al_eq(head(pat), sym("quote")))):
        arg_lists = xan_dist_pat_args(tail(pat), cap)
        return xan_wrap_ctor_arg_lists(head(pat), arg_lists, None)
    else:
        return [pat]

# Flatten alternatives of an `(or ...)` pattern for nested exhaustiveness distribution.
def xan_dist_pat_or_alts(alts, cap, acc):
    if ((alts is None) or (cap <= 0)):
        return reverse(acc)
    else:
        xs = xan_dist_pat_or(head(alts), cap)
        n = xan_proper_list_len(xs)
        return xan_dist_pat_or_alts(tail(alts), al_wrap((cap - n)), xan_rev_append(xs, acc))

# Cartesian-expand constructor argument lists that may contain nested `(or ...)` patterns, bounded by cap.
def xan_dist_pat_args(args, cap):
    if (args is None):
        return [None]
    else:
        heads = xan_dist_pat_or(head(args), cap)
        tails = xan_dist_pat_args(tail(args), cap)
        return xan_cart_cons_pats(heads, tails, cap, None)

# Prepend each head pattern onto every tail pattern list up to cap total combinations.
def xan_cart_cons_pats(heads, tails, cap, acc):
    if ((heads is None) or (cap <= 0)):
        return reverse(acc)
    else:
        row = xan_cons_each_tail(head(heads), tails, cap, None)
        n = xan_proper_list_len(row)
        return xan_cart_cons_pats(tail(heads), tails, al_wrap((cap - n)), xan_rev_append(row, acc))

# Prepend one head pattern onto each tail list up to cap entries.
def xan_cons_each_tail(h, tails, cap, acc):
    if ((tails is None) or (cap <= 0)):
        return reverse(acc)
    else:
        return xan_cons_each_tail(h, tail(tails), al_wrap((cap - 1)), cons(cons(h, head(tails)), acc))

# Wrap each expanded constructor argument list back with its constructor head symbol.
def xan_wrap_ctor_arg_lists(hd, arg_lists, acc):
    if (arg_lists is None):
        return reverse(acc)
    else:
        return xan_wrap_ctor_arg_lists(hd, tail(arg_lists), cons(cons(hd, head(arg_lists)), acc))

# Push each distributed pattern as a coverage item into acc.
def xan_push_or_items(pats, hasg, from_or, acc):
    if (pats is None):
        return acc
    else:
        return xan_push_or_items(tail(pats), hasg, from_or, cons([head(pats), hasg, from_or], acc))

# Flatten top-level and nested (or ...) match patterns into individual (pat has-guard from-or) coverage items.
def xan_expand_or_items(pat, hasg, from_or, acc):
    if (pairp(pat) and al_truthy(xan_proper_list_p(pat)) and al_eq(head(pat), sym("or"))):
        return xan_expand_or_alts(tail(pat), hasg, acc)
    else:
        dpats = xan_dist_pat_or(pat, 64)
        return xan_push_or_items(dpats, hasg, (from_or if al_truthy(from_or) else al_bool((not (tail(dpats) is None)))), acc)

# Flatten each alternative of an (or ...) pattern into the coverage item list.
def xan_expand_or_alts(alts, hasg, acc):
    if (alts is None):
        return acc
    else:
        return xan_expand_or_alts(tail(alts), hasg, xan_expand_or_items(head(alts), hasg, True, acc))

# Expand all clauses of a match expression into a flat list of coverage items for exhaustiveness checking.
def xan_expand_match_clauses(cls, acc):
    if (cls is None):
        return cons(True, reverse(acc))
    else:
        sr = xan_split_match_clause(head(cls))
        if (al_at(sr, 0) is None):
            return cons(None, "Match error: malformed match clause")
        else:
            return xan_expand_match_clauses(tail(cls), xan_expand_or_items(al_at(sr, 1), xan_t18a_real_guard_p(al_at(sr, 2), al_at(sr, 3)), None, acc))

# Return true if every variant of an ADT is present in the covered-variant map.
def xan_all_variants_cov_p(vlist, cov_map):
    if (vlist is None):
        return True
    elif (head(head(vlist)) in cov_map):
        return xan_all_variants_cov_p(tail(vlist), cov_map)
    else:
        return None

# Return true if any pattern item in a match expression references an ADT constructor.
def xan_items_has_adt_p(items, vmap):
    if (items is None):
        return None
    elif (not (xan_pat_adt_type(al_at(head(items), 0), vmap) is None)):
        return True
    else:
        return xan_items_has_adt_p(tail(items), vmap)

# Classify a literal match pattern as 'bool_true (t/'t), 'bool_false (nil/'nil), or nil.
def xan_pat_bool_lit(pat):
    if al_eq(pat, True):
        return sym("bool_true")
    elif (pat is None):
        return sym("bool_false")
    elif (pairp(pat) and al_num_eq(xan_proper_list_len(pat), 2) and al_eq(head(pat), sym("quote"))):
        if al_eq(head(tail(pat)), True):
            return sym("bool_true")
        elif (head(tail(pat)) is None):
            return sym("bool_false")
        else:
            return None
    else:
        return None

# Recursive nested-ADT exhaustiveness checker over unguarded pattern matrix
# Filter expanded match coverage items down to unguarded patterns for nested-ADT exhaustiveness analysis.
def xan_unguarded_pats(items, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        if al_truthy(al_at(it, 1)):
            return xan_unguarded_pats(tail(items), acc)
        else:
            return xan_unguarded_pats(tail(items), cons(al_at(it, 0), acc))

# Recursively verify whether a column of unguarded patterns exhausts an ADT (up to nesting depth 12).
def xan_pat_list_exhaustive_p(pats, dmap, vmap, depth):
    if ((depth > 12) or (pats is None)):
        return None
    elif al_truthy(xan_any_irref_in_pats_p(pats, vmap, al_bool(al_num_eq(depth, 0)))):
        return True
    else:
        dname = xan_first_adt_in_pats(pats, vmap)
        if ((dname is None) or (not (dname in dmap))):
            return None
        else:
            return xan_all_variants_nested_cov_p(al_at(dmap.get(dname), 1), pats, dmap, vmap, depth)

# Return true if any pattern in a column is irrefutable (or top-level t wildcard).
def xan_any_irref_in_pats_p(pats, vmap, allow_t_wild):
    if (pats is None):
        return None
    else:
        p = head(pats)
        if (al_truthy(xan_pat_irrefutable_p(p, vmap)) or (al_truthy(allow_t_wild) and al_eq(p, True))):
            return True
        else:
            return xan_any_irref_in_pats_p(tail(pats), vmap, allow_t_wild)

# Find the first ADT type referenced in a pattern column to split nested exhaustiveness by constructor.
def xan_first_adt_in_pats(pats, vmap):
    if (pats is None):
        return None
    else:
        a = xan_pat_adt_type(head(pats), vmap)
        if (not (a is None)):
            return a
        else:
            return xan_first_adt_in_pats(tail(pats), vmap)

# Specialize a pattern column to the sub-pattern rows matching one ADT variant constructor.
def xan_collect_ctor_subpats(vn, nf, pats, acc):
    if (pats is None):
        return reverse(acc)
    else:
        p = head(pats)
        if (al_num_eq(nf, 0) and al_eq(p, vn)):
            return xan_collect_ctor_subpats(vn, nf, tail(pats), cons(None, acc))
        elif (pairp(p) and al_eq(head(p), vn) and al_num_eq(xan_proper_list_len(tail(p)), nf)):
            return xan_collect_ctor_subpats(vn, nf, tail(pats), cons(tail(p), acc))
        else:
            return xan_collect_ctor_subpats(vn, nf, tail(pats), acc)

# Specialize a multi-column pattern matrix on column-0 ADT constructor `vn` (arity `nf`).
def xan_spec_rows_ctor(vn, nf, rows, vmap, acc):
    if (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        p0 = head(row)
        rest = tail(row)
        if (al_num_eq(nf, 0) and al_eq(p0, vn)):
            return xan_spec_rows_ctor(vn, nf, tail(rows), vmap, cons(rest, acc))
        elif (pairp(p0) and al_eq(head(p0), vn) and al_num_eq(xan_proper_list_len(tail(p0)), nf)):
            return xan_spec_rows_ctor(vn, nf, tail(rows), vmap, cons(xan_append_fast(tail(p0), rest), acc))
        elif al_truthy(xan_pat_irrefutable_p(p0, vmap)):
            return xan_spec_rows_ctor(vn, nf, tail(rows), vmap, cons(xan_append_fast(xan_repeat_kind(nf, sym("_"), None), rest), acc))
        else:
            return xan_spec_rows_ctor(vn, nf, tail(rows), vmap, acc)

# Keep only matrix rows whose column-0 pattern is irrefutable, dropping column 0.
def xan_filter_irref_col0(rows, vmap, acc):
    if (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        if al_truthy(xan_pat_irrefutable_p(head(row), vmap)):
            return xan_filter_irref_col0(tail(rows), vmap, cons(tail(row), acc))
        else:
            return xan_filter_irref_col0(tail(rows), vmap, acc)

# Verify that every variant of an ADT has an exhaustive specialized sub-pattern matrix.
def xan_all_variants_rows_cov_p(vlist, rows, dmap, vmap, depth):
    if (vlist is None):
        return True
    else:
        v = head(vlist)
        vn = head(v)
        nf = xan_proper_list_len(tail(v))
        srows = xan_spec_rows_ctor(vn, nf, rows, vmap, None)
        if al_truthy(xan_subpat_rows_exhaustive_p(srows, dmap, vmap, al_wrap((depth + 1)))):
            return xan_all_variants_rows_cov_p(tail(vlist), rows, dmap, vmap, depth)
        else:
            return None

# Check whether specialized sub-pattern rows for one ADT constructor are exhaustive (supports multi-column nested ADTs).
def xan_subpat_rows_exhaustive_p(rows, dmap, vmap, depth):
    if ((depth > 12) or (rows is None)):
        return None
    elif (head(rows) is None):
        return True
    elif (tail(head(rows)) is None):
        return xan_pat_list_exhaustive_p(xan_map_car(rows, None), dmap, vmap, al_wrap((depth + 1)))
    elif al_truthy(xan_any_all_irref_row_p(rows, vmap)):
        return True
    else:
        col0 = xan_map_car(rows, None)
        dname = xan_first_adt_in_pats(col0, vmap)
        if ((not (dname is None)) and (dname in dmap)):
            return xan_all_variants_rows_cov_p(al_at(dmap.get(dname), 1), rows, dmap, vmap, depth)
        else:
            return xan_subpat_rows_exhaustive_p(xan_filter_irref_col0(rows, vmap, None), dmap, vmap, al_wrap((depth + 1)))

# Extract the first element from each sub-pattern row for single-field nested ADT recursion.
def xan_map_car(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xan_map_car(tail(xs), cons(head(head(xs)), acc))

# Check whether at least one multi-field constructor row has exclusively irrefutable field patterns.
def xan_any_all_irref_row_p(rows, vmap):
    if (rows is None):
        return None
    elif al_truthy(xan_all_irref_pats_p(head(rows), vmap)):
        return True
    else:
        return xan_any_all_irref_row_p(tail(rows), vmap)

# Verify that every variant of an ADT has exhaustive specialized sub-pattern rows.
def xan_all_variants_nested_cov_p(vlist, pats, dmap, vmap, depth):
    if (vlist is None):
        return True
    else:
        v = head(vlist)
        vn = head(v)
        nf = xan_proper_list_len(tail(v))
        rows = xan_collect_ctor_subpats(vn, nf, pats, None)
        if al_truthy(xan_subpat_rows_exhaustive_p(rows, dmap, vmap, depth)):
            return xan_all_variants_nested_cov_p(tail(vlist), pats, dmap, vmap, depth)
        else:
            return None

# Entrypoint for static match exhaustiveness auditing over ADT, Bool, and guarded match arms.
def xan_check_match_exhaust(items, has_adt, cov_wild, ung_bt, ung_bf, saw_guard, prev_cov, adt_ty, mixed_adt, ung_adts, only_bool, dmap, vmap, ctx):
    return xan_check_match_exhaust_loop(items, items, has_adt, cov_wild, ung_bt, ung_bf, saw_guard, prev_cov, adt_ty, mixed_adt, ung_adts, only_bool, dmap, vmap, ctx)

# Walk expanded match items enforcing guard fallbacks, forbidding t in (or ...), and checking ADT/Bool coverage.
def xan_check_match_exhaust_loop(all_items, items, has_adt, cov_wild, ung_bt, ung_bf, saw_guard, prev_cov, adt_ty, mixed_adt, ung_adts, only_bool, dmap, vmap, ctx):
    if (items is None):
        adt_cov = (
            (
                (
                    al_or(
                        xan_all_variants_cov_p(al_at(dmap.get(adt_ty), 1), ung_adts),
                        lambda: xan_pat_list_exhaustive_p(xan_unguarded_pats(all_items, None), dmap, vmap, 0)
                    )
                    if (adt_ty in dmap)
                    else None
                )
                if (not al_truthy(mixed_adt))
                else None
            )
            if (not (adt_ty is None))
            else None
        )
        bool_cov = ((ung_bf if al_truthy(ung_bt) else None) if al_truthy(only_bool) else None)
        if (al_truthy(saw_guard) and
            (not al_truthy(cov_wild)) and
            (not al_truthy(adt_cov)) and
            (not al_truthy(bool_cov))):
            return cons(
                None,
                ("Match error in " + ctx + ": non-exhaustive match (guarded arm requires unguarded fallback)")
            )
        elif (al_truthy(has_adt) and (not al_truthy(cov_wild)) and (not al_truthy(adt_cov))):
            return cons(None, ("Match error in " + ctx + ": non-exhaustive ADT match"))
        elif (al_truthy(only_bool) and
            (al_truthy(ung_bt) or al_truthy(ung_bf)) and
            (not al_truthy(cov_wild)) and
            (not al_truthy(bool_cov))):
            return cons(None, ("Match error in " + ctx + ": non-exhaustive Bool match"))
        else:
            return cons(True, None)
    else:
        it = head(items)
        pat = al_at(it, 0)
        hasg = al_at(it, 1)
        from_or = al_at(it, 2)
        is_or_te = (al_eq(pat, True) if al_truthy(from_or) else None)
        if (al_truthy(has_adt) and al_truthy(is_or_te)):
            return cons(None, ("Match error in " + ctx + ": t inside (or ...) is not an ADT wildcard"))
        else:
            is_last = al_bool((tail(items) is None))
            irref = (None if al_truthy(is_or_te) else xan_pat_irrefutable_p(pat, vmap))
            atp = xan_pat_adt_type(pat, vmap)
            nadt = (atp if (adt_ty is None) else adt_ty)
            nmixed = (
                mixed_adt
                if al_truthy(mixed_adt)
                else (
                    al_bool((not (adt_ty is None))) and
                    (al_bool((not (atp is None))) and al_bool((not al_eq(adt_ty, atp))))
                )
            )
            adt_done = (
                (
                    (xan_all_variants_cov_p(al_at(dmap.get(nadt), 1), ung_adts) if (nadt in dmap) else None)
                    if (not al_truthy(nmixed))
                    else None
                )
                if (not (nadt is None))
                else None
            )
            now_prev = (
                prev_cov
                if al_truthy(prev_cov)
                else (
                    cov_wild
                    if al_truthy(cov_wild)
                    else (
                        adt_done
                        if al_truthy(adt_done)
                        else ((ung_bf if al_truthy(ung_bt) else None) if al_truthy(only_bool) else None)
                    )
                )
            )
            if al_truthy(hasg):
                if (al_truthy(is_last) and (not al_truthy(now_prev))):
                    return cons(
                        None,
                        ("Match error in " + ctx + ": non-exhaustive match (guarded arm requires unguarded fallback)")
                    )
                else:
                    nb = (
                        (irref if al_truthy(irref) else al_bool((not (xan_pat_bool_lit(pat) is None))))
                        if al_truthy(only_bool)
                        else None
                    )
                    return xan_check_match_exhaust_loop(all_items, tail(items), has_adt, cov_wild, ung_bt, ung_bf, True, now_prev, nadt, nmixed, ung_adts, nb, dmap, vmap, ctx)
            else:
                is_wc = (
                    irref
                    if al_truthy(irref)
                    else ((al_bool((not al_truthy(from_or))) and al_eq(pat, True)) if al_truthy(has_adt) else None)
                )
                bl = xan_pat_bool_lit(pat)
                nbt = (ung_bt if al_truthy(ung_bt) else al_eq(bl, sym("bool_true")))
                nbf = (ung_bf if al_truthy(ung_bf) else al_eq(bl, sym("bool_false")))
                cv = xan_pat_top_ctor_covered(pat, vmap)
                nuadts = (ung_adts if (cv is None) else map_put(ung_adts, cv, True))
                nb = ((is_wc if al_truthy(is_wc) else al_bool((not (bl is None)))) if al_truthy(only_bool) else None)
                return xan_check_match_exhaust_loop(all_items, tail(items), has_adt, (cov_wild if al_truthy(cov_wild) else is_wc), nbt, nbf, saw_guard, now_prev, nadt, nmixed, nuadts, nb, dmap, vmap, ctx)

# Pure expression auditor: purity, value leaks, binder uniqueness, typed bind/lambda validation, builtin shadow, match exhaustiveness
# Validate typed binder/lambda parameter specs against tmap/norm-amap/tp-set/ep-set, rejecting unique '!' types (even via aliases).
def xan_audit_typed_specs(pspecs, tctx, role, ctx):
    if (pspecs is None):
        return cons(True, None)
    else:
        sp = head(pspecs)
        if (not al_truthy(al_at(sp, 1))):
            return xan_audit_typed_specs(tail(pspecs), tctx, role, ctx)
        else:
            return xan_let_ok(
                (exp(xan_resolve_type_expr(al_at(sp, 2), al_at(tctx, 0), al_at(tctx, 1), al_at(tctx, 2), al_at(tctx, 3), (role + " '" + str(al_at(sp, 0)) + "' in " + ctx))))(),
                (
                    cons(
                        None,
                        ("Unique '!' type is forbidden in " + role + " '" + str(al_at(sp, 0)) + "' in " + ctx + ": " + str(exp))
                    )
                    if al_truthy(xan_type_is_unique_p(exp))
                    else xan_audit_typed_specs(tail(pspecs), tctx, role, ctx)
                )
            )

# Validate a typed &rest lambda parameter spec against tctx, enforcing list / (list T) shape and non-unique elements.
def xan_audit_rest_spec(has_rest, rsp, tctx, ctx):
    if ((not al_truthy(has_rest)) or (rsp is None) or (not al_truthy(al_at(rsp, 1)))):
        return cons(True, None)
    else:
        return xan_let_ok(
            (exp(xan_resolve_type_expr(al_at(rsp, 2), al_at(tctx, 0), al_at(tctx, 1), al_at(tctx, 2), al_at(tctx, 3), ("&rest lambda parameter '" + str(al_at(rsp, 0)) + "' in " + ctx))))(),
            (cons(
                None,
                ("Unique '!' type is forbidden in &rest lambda parameter '" + str(al_at(rsp, 0)) + "' in " + ctx + ": " + str(exp))
            ) if al_truthy(xan_type_is_unique_p(exp)) else (cons(
                None,
                ("Invalid &rest lambda parameter type for '" + str(al_at(rsp, 0)) + "' in " + ctx + ": expected list or (list T), got " + str(exp))
            ) if (not al_truthy(xan_rest_type_valid_p(exp))) else cons(True, None)))
        )

# Split a lambda and audit its parameter, &rest, and return annotations (no unique '!' return), yielding the split vec.
# local
def xan_audit_lambda_sig(expr, tctx, ctx):
    return xan_let_ok(
        (lv(xan_split_lambda(expr, ctx)))(
            _pt(xan_audit_typed_specs(al_at(lv, 1), tctx, "lambda parameter", ctx)),
            _rst(xan_audit_rest_spec(al_at(lv, 6), al_at(lv, 7), tctx, ctx)),
            _rt(
                (
                    xan_let_ok(
                        (rexp(xan_resolve_ret_type_expr(al_at(lv, 4), al_at(tctx, 0), al_at(tctx, 1), al_at(tctx, 2), al_at(tctx, 3), ("lambda return type in " + ctx))))(),
                        (
                            cons(None, ("Unique '!' type is forbidden in lambda return type in " + ctx + ": " + str(rexp)))
                            if al_truthy(xan_type_is_unique_p(rexp))
                            else cons(True, rexp)
                        )
                    )
                    if al_truthy(al_at(lv, 3))
                    else cons(True, None)
                )
            )
        ),
        cons(True, lv)
    )

# Validate embedded typed bind/mv-let, let annotations, and lambda annotations inside let/let*/par-let bindings of effectful bodies.
def xan_audit_eff_let_binds(binds, bnd, seq_p, tctx, ctx):
    if (not pairp(binds)):
        return cons(True, bnd)
    else:
        b = head(binds)
        lp = (xan_let_lhs_parts(head(b)) if (pairp(b) and al_num_eq(xan_proper_list_len(b), 2)) else None)
        if (not (lp is None)):
            nm = head(lp)
            return xan_let_ok(
                (_t(
                    (
                        cons(True, None)
                        if (tail(lp) is None)
                        else xan_resolve_type_expr(tail(lp), al_at(tctx, 0), al_at(tctx, 1), al_at(tctx, 2), al_at(tctx, 3), ("let binder '" + str(nm) + "' in " + ctx))
                    )
                ))(_r(xan_audit_eff_expr(head(tail(b)), bnd, tctx, ctx))),
                (
                    lambda nbnd:
                        (
                            xan_audit_eff_let_binds(tail(binds), nbnd, True, tctx, ctx)
                            if al_truthy(seq_p)
                            else xan_let_ok(
                                (rr(xan_audit_eff_let_binds(tail(binds), bnd, None, tctx, ctx)))(),
                                cons(True, map_put(rr, nm, True))
                            )
                        )
                )(map_put(bnd, nm, True))
            )
        else:
            return xan_audit_eff_let_binds(tail(binds), bnd, seq_p, tctx, ctx)

# Validate embedded typed bind/mv-let and lambda annotations across match clauses of effectful bodies.
def xan_audit_eff_match(cls, bnd, tctx, ctx):
    if (not pairp(cls)):
        return cons(True, None)
    else:
        sr = xan_split_match_clause(head(cls))
        if (al_at(sr, 0) is None):
            return xan_audit_eff_match(tail(cls), bnd, tctx, ctx)
        else:
            abnd = xan_thread_pat_bind(al_at(sr, 1), bnd)
            return xan_let_ok(
                (_gr(
                    (
                        xan_audit_eff_expr(al_at(sr, 3), abnd, tctx, ctx)
                        if al_truthy(al_at(sr, 2))
                        else cons(True, None)
                    )
                ))(_br(xan_audit_eff_expr_list(al_at(sr, 4), abnd, tctx, ctx))),
                xan_audit_eff_match(tail(cls), bnd, tctx, ctx)
            )

# Validate embedded typed bind/mv-let and lambda annotations across case branch bodies of effectful functions.
def xan_audit_eff_case(cls, bnd, tctx, ctx):
    if (not pairp(cls)):
        return cons(True, None)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xan_proper_list_p(cl)) and pairp(tail(cl))):
            return xan_let_ok(
                (_r(xan_audit_eff_expr_list(tail(cl), bnd, tctx, ctx)))(),
                xan_audit_eff_case(tail(cls), bnd, tctx, ctx)
            )
        else:
            return xan_audit_eff_case(tail(cls), bnd, tctx, ctx)

# Validate embedded typed bind/mv-let and lambda annotations across cond clauses of effectful functions.
def xan_audit_eff_cond(cls, bnd, tctx, ctx):
    if (not pairp(cls)):
        return cons(True, None)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xan_proper_list_p(cl))):
            return xan_let_ok(
                (_r(xan_audit_eff_expr_list(cl, bnd, tctx, ctx)))(),
                xan_audit_eff_cond(tail(cls), bnd, tctx, ctx)
            )
        else:
            return xan_audit_eff_cond(tail(cls), bnd, tctx, ctx)

# Validate type annotations inside bind/mv-let and lambda forms within effectful function bodies without restricting effects.
def xan_audit_eff_expr_list(xs, bnd, tctx, ctx):
    if (xs is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (_r(xan_audit_eff_expr(head(xs), bnd, tctx, ctx)))(),
            xan_audit_eff_expr_list(tail(xs), bnd, tctx, ctx)
        )

# Walk an effectful expression solely to validate embedded typed bind/mv-let and lambda annotations.
def xan_audit_eff_expr(expr, bnd, tctx, ctx):
    if ((not pairp(expr)) or (not al_truthy(xan_proper_list_p(expr)))):
        return cons(True, None)
    else:
        hd = head(expr)
        if (not symbolp(hd)):
            return xan_audit_eff_expr_list(expr, bnd, tctx, ctx)
        elif (al_eq(hd, sym("quote")) or
            al_eq(hd, sym("__xa_vec_lit")) or
            al_eq(hd, sym("__xan_float")) or
            (hd in bnd)):
            if (hd in bnd):
                return xan_audit_eff_expr_list(tail(expr), bnd, tctx, ctx)
            else:
                return cons(True, None)
        elif ((al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))) and
            (xan_proper_list_len(expr) >= 3)):
            return xan_let_ok(
                (nbnd(xan_audit_eff_let_binds(head(tail(expr)), bnd, al_eq(hd, sym("let*")), tctx, ctx)))(),
                xan_audit_eff_expr_list(tail(tail(expr)), nbnd, tctx, ctx)
            )
        elif al_eq(hd, sym("cond")):
            return xan_audit_eff_cond(tail(expr), bnd, tctx, ctx)
        elif (al_eq(hd, sym("case")) and (xan_proper_list_len(expr) >= 2)):
            return xan_let_ok(
                (_dk(xan_case_validate_clauses(tail(tail(expr)), None, None)))(_sr(xan_audit_eff_expr(head(tail(expr)), bnd, tctx, ctx))),
                xan_audit_eff_case(tail(tail(expr)), bnd, tctx, ctx)
            )
        elif (al_eq(hd, sym("match")) and (xan_proper_list_len(expr) >= 2)):
            return xan_let_ok(
                (_sr(xan_audit_eff_expr(head(tail(expr)), bnd, tctx, ctx)))(),
                xan_audit_eff_match(tail(tail(expr)), bnd, tctx, ctx)
            )
        elif (al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))):
            if (xan_proper_list_len(expr) < 4):
                return cons(None, ("Malformed " + str(hd) + " in " + ctx))
            else:
                return xan_let_ok(
                    (bv(xan_parse_bind_specs(head(tail(expr)), (str(hd) + " in " + ctx))))(
                        _bt(xan_audit_typed_specs(al_at(bv, 1), tctx, (str(hd) + " binder"), ctx)),
                        _pr(xan_audit_eff_expr(nth(2, expr), bnd, tctx, ctx))
                    ),
                    xan_audit_eff_expr_list(tail(tail(tail(expr))), xan_mod_bind_syms(al_at(bv, 0), bnd), tctx, ctx)
                )
        elif al_eq(hd, sym("lambda")):
            return xan_let_ok(
                (lv(xan_audit_lambda_sig(expr, tctx, ctx)))(),
                xan_audit_eff_expr_list(al_at(lv, 5), xan_mod_bind_syms(al_at(lv, 0), bnd), tctx, ctx)
            )
        else:
            return xan_audit_eff_expr_list(tail(expr), bnd, tctx, ctx)

# Audit let/par-let/let* bindings for purity, well-formedness, and duplicate parallel binders.
def xan_audit_let_binds(binds, bnd, seq_p, seen, ctx, allowed, effects, dmap, smap, vmap, tctx):
    if (binds is None):
        return cons(True, bnd)
    elif (not pairp(binds)):
        return xan_err_cat("Malformed let bindings in ", ctx)
    else:
        b = head(binds)
        lp = (xan_let_lhs_parts(head(b)) if (pairp(b) and al_num_eq(xan_proper_list_len(b), 2)) else None)
        if (lp is None):
            return xan_err_cat("Malformed let binding in ", ctx)
        else:
            nm = head(lp)
            if ((not al_truthy(seq_p)) and (nm in seen)):
                return cons(None, ("Duplicate binder '" + str(nm) + "' in parallel let/par-let in " + ctx))
            else:
                return xan_let_ok(
                    (vr(xan_audit_expr(head(tail(b)), (bnd if al_truthy(seq_p) else bnd), ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                    (
                        lambda nbnd:
                            (
                                xan_audit_let_binds(tail(binds), nbnd, True, seen, ctx, allowed, effects, dmap, smap, vmap, tctx)
                                if al_truthy(seq_p)
                                else xan_let_ok(
                                    (rr(xan_audit_let_binds(tail(binds), bnd, None, map_put(seen, nm, True), ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                                    cons(True, map_put(rr, nm, True))
                                )
                            )
                    )(map_put(bnd, nm, True))
                )

# Run the static purity, hygiene, and exhaustiveness audit over every expression in a list.
def xan_audit_expr_list(xs, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx):
    if (xs is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (r(xan_audit_expr(head(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
            xan_audit_expr_list(tail(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        )

# Audit cond clauses, rejecting unbound 'else (Alien cond uses t) and auditing tests/bodies.
def xan_audit_cond_clauses(cls, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx):
    if (cls is None):
        return cons(True, None)
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)) and (xan_proper_list_len(cl) >= 2))):
            return xan_err_cat("Malformed cond clause in ", ctx)
        elif (al_eq(head(cl), sym("else")) and (not (sym("else") in bnd))):
            return cons(None, ("Invalid cond clause in " + ctx + ": cond uses t, not unbound else"))
        else:
            return xan_let_ok(
                (r(xan_audit_expr_list(cl, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                xan_audit_cond_clauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
            )

# Audit case branch bodies for purity and hygiene.
def xan_audit_case_clauses(cls, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx):
    if (cls is None):
        return cons(True, None)
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)) and (xan_proper_list_len(cl) >= 2))):
            return xan_err_cat("Malformed case clause in ", ctx)
        else:
            return xan_let_ok(
                (r(xan_audit_expr_list(tail(cl), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                xan_audit_case_clauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
            )

# Audit match clause patterns, :when guards, and bodies with pattern variables in scope.
def xan_audit_match_clauses(cls, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx):
    if (cls is None):
        return cons(True, None)
    else:
        sr = xan_split_match_clause(head(cls))
        if (al_at(sr, 0) is None):
            return xan_err_cat("Match error: malformed match clause in ", ctx)
        else:
            return xan_let_ok(
                (pr(xan_pat_collect_vars(al_at(sr, 1), vmap, smap, {}, ctx)))(),
                (
                    lambda pvars:
                        (
                            lambda abnd:
                                xan_let_ok(
                                    (gr(
                                        (
                                            xan_audit_expr(al_at(sr, 3), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                                            if al_truthy(al_at(sr, 2))
                                            else cons(True, None)
                                        )
                                    ))(br(xan_audit_expr_list(al_at(sr, 4), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
                                    xan_audit_match_clauses(tail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                                )
                        )(xan_mod_bind_syms(pvars, bnd))
                )(xan_pat_var_list(al_at(sr, 1), vmap, None))
            )

# Static purity and hygiene auditor rejecting impure ops, effectful/special value leaks, local-var calls, and non-exhaustive matches.
def xan_audit_expr(expr, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx):
    if vecp(expr):
        return cons(True, None)
    elif (not pairp(expr)):
        if (al_truthy(xan_name_sym_p(expr)) and (not (expr in bnd))):
            if (al_truthy(xan_impure_op_p(expr)) or (expr in effects)):
                return cons(
                    None,
                    ("Purity violation in " + ctx + ": effectful op/function cannot be used as value: " + str(expr))
                )
            elif al_truthy(xan_special_head_p(expr)):
                return cons(
                    None,
                    ("Purity violation in " + ctx + ": special form cannot be used as bare value: " + str(expr))
                )
            elif ((expr in vmap) or (expr in allowed)):
                return cons(True, None)
            else:
                return cons(True, None)
        else:
            return cons(True, None)
    elif (not al_truthy(xan_proper_list_p(expr))):
        return xan_err_cat("Improper call form in ", ctx)
    else:
        hd = head(expr)
        if (not symbolp(hd)):
            return cons(None, ("Purity violation in " + ctx + ": non-symbol call head"))
        elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return cons(True, None)
        elif al_truthy(xan_t18a_expr_head_p(hd)):
            return xan_audit_expr_list(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        elif al_truthy(xan_impure_op_p(hd)):
            return cons(None, ("Purity violation in " + ctx + ": forbidden impure form (" + str(hd) + " ...)"))
        elif (hd in bnd):
            return cons(
                None,
                ("Hygiene violation in " + ctx + ": cannot call local variable '" + str(hd) + "' in call-head position")
            )
        elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))):
            if (xan_proper_list_len(expr) < 3):
                return cons(None, ("Malformed " + str(hd) + " in " + ctx))
            else:
                return xan_let_ok(
                    (br(xan_audit_let_binds(head(tail(expr)), bnd, al_eq(hd, sym("let*")), {}, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
                    xan_audit_expr_list(tail(tail(expr)), br, ctx, allowed, effects, dmap, smap, vmap, tctx)
                )
        elif (al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))):
            if (xan_proper_list_len(expr) < 4):
                return cons(None, ("Malformed " + str(hd) + " in " + ctx))
            else:
                return xan_let_ok(
                    (bv(xan_parse_bind_specs(head(tail(expr)), (str(hd) + " in " + ctx))))(_bt(xan_audit_typed_specs(al_at(bv, 1), tctx, (str(hd) + " binder"), ctx))),
                    (
                        lambda prod:
                            xan_let_ok(
                                (pr(
                                    (
                                        (
                                            cons(None, ("Malformed (values) in " + ctx + ": requires at least 1 argument"))
                                            if (tail(prod) is None)
                                            else xan_audit_expr_list(tail(prod), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                                        )
                                        if (pairp(prod) and al_eq(head(prod), sym("values")) and al_truthy(xan_proper_list_p(prod)))
                                        else xan_audit_expr(prod, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                                    )
                                ))(),
                                (
                                    lambda nbnd:
                                        xan_audit_expr_list(tail(tail(tail(expr))), nbnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                                )(xan_mod_bind_syms(al_at(bv, 0), bnd))
                            )
                    )(nth(2, expr))
                )
        elif al_eq(hd, sym("lambda")):
            return xan_let_ok(
                (lv(xan_audit_lambda_sig(expr, tctx, ctx)))(),
                (
                    cons(
                        None,
                        ("Verification error in " + ctx + ": variadic &rest lambda is not modeled in pure verification (fails closed)")
                    )
                    if al_truthy(al_at(lv, 6))
                    else (
                        lambda nbnd:
                            xan_audit_expr_list(al_at(lv, 5), nbnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                    )(xan_mod_bind_syms(al_at(lv, 0), bnd))
                )
            )
        elif al_eq(hd, sym("values")):
            if (xan_proper_list_len(tail(expr)) < 1):
                return cons(None, ("Malformed (values) in " + ctx + ": requires at least 1 argument"))
            else:
                return xan_audit_expr_list(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        elif al_eq(hd, sym("cond")):
            return xan_audit_cond_clauses(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        elif al_eq(hd, sym("case")):
            if (xan_proper_list_len(expr) < 2):
                return xan_err_cat("Malformed case in ", ctx)
            else:
                return xan_let_ok(
                    (dk(xan_case_validate_clauses(tail(tail(expr)), None, None)))(sr(xan_audit_expr(head(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
                    xan_audit_case_clauses(tail(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                )
        elif al_eq(hd, sym("match")):
            if (xan_proper_list_len(expr) < 2):
                return xan_err_cat("Malformed match in ", ctx)
            else:
                return xan_let_ok(
                    (sr(xan_audit_expr(head(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(items(xan_expand_match_clauses(tail(tail(expr)), None))),
                    (
                        lambda has_adt:
                            xan_let_ok(
                                (exr(
                                    (
                                        cons(True, None)
                                        if al_truthy(xan_t18a_typed_cls_p(tail(tail(expr))))
                                        else xan_check_match_exhaust(items, has_adt, None, None, None, None, None, None, None, {}, True, dmap, vmap, ctx)
                                    )
                                ))(),
                                xan_audit_match_clauses(tail(tail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
                            )
                    )(xan_items_has_adt_p(items, vmap))
                )
        elif (hd in effects):
            return cons(None, ("Purity violation in " + ctx + ": pure code cannot call effectful function " + str(hd)))
        elif (al_eq(hd, sym("ffi-callback")) and (not (hd in bnd))):
            return cons(
                None,
                ("Purity violation in " + ctx + ": ffi-callback is an opaque !ffi effect (static C callback address) and is not modeled in pure verification; annotate the function !ffi")
            )
        elif (al_eq(hd, sym("__xan_nt_bool_id")) or
            al_truthy(xan_pure_special_p(hd)) or
            al_truthy(xan_pure_builtin_p(hd)) or
            (hd in allowed)):
            return xan_audit_expr_list(tail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
        else:
            return cons(
                None,
                ("Purity/verification error in " + ctx + ": disallowed or unknown op (" + str(hd) + " ...)")
            )

# Call Graph & Recursion / Mutual-Cycle Analysis
# Collect user-defined function calls within an expression for call-graph and recursion analysis.
def xan_collect_calls_expr(expr, fnmap, bnd, acc):
    if (not pairp(expr)):
        return acc
    elif (not al_truthy(xan_proper_list_p(expr))):
        return acc
    else:
        hd = head(expr)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit")) or al_eq(hd, sym("__xan_float"))):
            return acc
        elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))):
            bs = head(tail(expr))
            a1 = xan_collect_calls_binds(bs, fnmap, bnd, al_eq(hd, sym("let*")), acc)
            nb = xan_bind_let_names(bs, bnd)
            return xan_collect_calls_list(tail(tail(expr)), fnmap, nb, a1)
        elif (al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))):
            a1 = xan_collect_calls_expr(nth(2, expr), fnmap, bnd, acc)
            nb = xan_mod_bind_syms(xan_extract_binder_names(head(tail(expr)), None), bnd)
            return xan_collect_calls_list(tail(tail(tail(expr))), fnmap, nb, a1)
        elif al_eq(hd, sym("lambda")):
            nb = xan_mod_bind_syms(xan_extract_binder_names(head(tail(expr)), None), bnd)
            lrest = tail(tail(expr))
            lbody = (
                tail(tail(lrest))
                if (pairp(lrest) and al_truthy(xan_arrow_sym_p(head(lrest))) and pairp(tail(lrest)))
                else lrest
            )
            return xan_collect_calls_list(lbody, fnmap, nb, acc)
        elif al_eq(hd, sym("cond")):
            return xan_collect_calls_cond(tail(expr), fnmap, bnd, acc)
        elif al_eq(hd, sym("case")):
            return xan_collect_calls_case(tail(tail(expr)), fnmap, bnd, xan_collect_calls_expr(head(tail(expr)), fnmap, bnd, acc))
        elif al_eq(hd, sym("match")):
            return xan_collect_calls_match(tail(tail(expr)), fnmap, bnd, xan_collect_calls_expr(head(tail(expr)), fnmap, bnd, acc))
        else:
            a1 = (cons(hd, acc) if (symbolp(hd) and (not (hd in bnd)) and (hd in fnmap)) else acc)
            return xan_collect_calls_list(tail(expr), fnmap, bnd, a1)

# Add all variable names from a let binding list into the lexical shadow map during call collection.
def xan_bind_let_names(bs, bnd):
    if (bs is None):
        return bnd
    else:
        return xan_bind_let_names(tail(bs), map_put(bnd, head(xan_let_lhs_parts(head(head(bs)))), True))

# Collect user function calls inside let/let*/par-let binding RHS expressions.
def xan_collect_calls_binds(bs, fnmap, bnd, seq_p, acc):
    if (bs is None):
        return acc
    else:
        b = head(bs)
        a1 = xan_collect_calls_expr(head(tail(b)), fnmap, bnd, acc)
        nb = (map_put(bnd, head(xan_let_lhs_parts(head(b))), True) if al_truthy(seq_p) else bnd)
        return xan_collect_calls_binds(tail(bs), fnmap, nb, seq_p, a1)

# Collect user function calls across a list of expressions.
def xan_collect_calls_list(xs, fnmap, bnd, acc):
    if (xs is None):
        return acc
    else:
        return xan_collect_calls_list(tail(xs), fnmap, bnd, xan_collect_calls_expr(head(xs), fnmap, bnd, acc))

# Collect user function calls across all cond clause tests and bodies.
def xan_collect_calls_cond(cls, fnmap, bnd, acc):
    if (cls is None):
        return acc
    else:
        return xan_collect_calls_cond(tail(cls), fnmap, bnd, xan_collect_calls_list(head(cls), fnmap, bnd, acc))

# Collect user function calls across all case branch bodies.
def xan_collect_calls_case(cls, fnmap, bnd, acc):
    if (cls is None):
        return acc
    else:
        return xan_collect_calls_case(tail(cls), fnmap, bnd, xan_collect_calls_list(tail(head(cls)), fnmap, bnd, acc))

# Collect user function calls across match :when guards and bodies.
def xan_collect_calls_match(cls, fnmap, bnd, acc):
    if (cls is None):
        return acc
    else:
        sr = xan_split_match_clause(head(cls))
        __th_1 = (xan_collect_calls_expr(al_at(sr, 3), fnmap, bnd, acc) if al_truthy(al_at(sr, 2)) else acc)
        __th_2 = xan_collect_calls_list(al_at(sr, 4), fnmap, bnd, __th_1)
        return xan_collect_calls_match(tail(cls), fnmap, bnd, __th_2)

# Deduplicate a list of callee symbols while preserving order.
def xan_dedup_syms(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    elif (head(xs) in seen):
        return xan_dedup_syms(tail(xs), seen, acc)
    else:
        return xan_dedup_syms(tail(xs), map_put(seen, head(xs), True), cons(head(xs), acc))

# The purity audit already rejected calls from pure functions into effectful
# functions. Verification also skips effectful bodies, so their edges cannot
# affect pure recursion or contract checks.
def xan_build_cg(defuns, fnmap, cg):
    if (defuns is None):
        return cg
    else:
        d = head(defuns)
        if al_eq(al_at(d, 4), sym("effect")):
            return xan_build_cg(tail(defuns), fnmap, cg)
        else:
            nm = al_at(d, 0)
            bnd = xan_mod_bind_syms(al_at(d, 1), {})
            reqs = al_at(d, 6)
            ens = al_at(d, 7)
            decs = al_at(d, 8)
            c0 = xan_collect_calls_list(al_at(d, 9), fnmap, bnd, None)
            c1 = (c0 if (reqs is None) else xan_collect_calls_list(reqs, fnmap, bnd, c0))
            c2 = (
                c1
                if (ens is None)
                else xan_collect_calls_list(ens, fnmap, map_put(bnd, sym("result"), True), c1)
            )
            c3 = (c2 if (decs is None) else xan_collect_calls_list(decs, fnmap, bnd, c2))
            cs = (c3 if (tail(c3) is None) else xan_dedup_syms(c3, {}, None))
            return xan_build_cg(tail(defuns), fnmap, (cg if (cs is None) else map_put(cg, nm, cs)))

# Gabow's path-based SCC pass uses an explicit DFS stack with pending
# edge lists and function-name finish markers. The active path holds vertices
# awaiting a component and candidates holds possible component roots.
def xan_cg_trim_roots(candidates, preorder):
    if (cdar(candidates) > preorder):
        return xan_cg_trim_roots(tail(candidates), preorder)
    else:
        return candidates

# Pop an entire multi-node SCC off Gabow's active stack and classify every member as 'mutual.
def xan_cg_close(active, root, seen):
    fn = caar(active)
    rest = tail(active)
    new_seen = map_put(seen, fn, sym("mutual"))
    if al_eq(fn, root):
        return cons(rest, new_seen)
    else:
        return xan_cg_close(rest, root, new_seen)

# Skip Gabow DFS when a function's outgoing edges all point to leaf functions with no outgoing edges.
def xan_cg_nonterminal_edge_p(edges, cg):
    return (
        (True if (head(edges) in cg) else xan_cg_nonterminal_edge_p(tail(edges), cg))
        if (not (edges is None))
        else None
    )

# A positive preorder is live only within this scan. Finished vertices
# remain memoized as 'acyclic, 'self, or 'mutual for subsequent roots.
def xan_cg_scan(stack, cg, seen, active, candidates, preorder):
    if (stack is None):
        return seen
    elif (head(stack) is None):
        return xan_cg_scan(tail(stack), cg, seen, active, candidates, preorder)
    elif symbolp(head(stack)):
        fn = head(stack)
        if (not al_eq(fn, caar(candidates))):
            return xan_cg_scan(tail(stack), cg, seen, active, candidates, preorder)
        elif al_eq(fn, caar(active)):
            return xan_cg_scan(tail(stack), cg, map_put(seen, fn, (sym("self") if al_truthy(member(fn, cg.get(fn))) else sym("acyclic"))), tail(active), tail(candidates), preorder)
        else:
            closed = xan_cg_close(active, fn, seen)
            return xan_cg_scan(tail(stack), cg, tail(closed), head(closed), tail(candidates), preorder)
    else:
        edges = head(stack)
        fn = head(edges)
        rest = cons(tail(edges), tail(stack))
        index = seen.get(fn)
        if numberp(index):
            return xan_cg_scan(rest, cg, seen, active, xan_cg_trim_roots(candidates, index), preorder)
        elif (index is None):
            outgoing = cg.get(fn)
            if (outgoing is None):
                return xan_cg_scan(rest, cg, seen, active, candidates, preorder)
            else:
                entry = cons(fn, preorder)
                return xan_cg_scan(cons(outgoing, cons(fn, rest)), cg, map_put(seen, fn, preorder), cons(entry, active), cons(entry, candidates), al_wrap((preorder + 1)))
        else:
            return xan_cg_scan(rest, cg, seen, active, candidates, preorder)

# Launch Gabow's path-based SCC scan from one unvisited call-graph root function.
def xan_cg_scan_root(fn, outgoing, cg, seen):
    if (not al_truthy(xan_cg_nonterminal_edge_p(outgoing, cg))):
        return seen
    else:
        entry = cons(fn, 1)
        return xan_cg_scan([outgoing, fn], cg, map_put(seen, fn, 1), [entry], [entry], 2)

# Valid typed signatures always have a return annotation. Untyped functions
# are classified on demand when verification reaches them in source order.
def xan_cg_scan_typed(defuns, cg, seen):
    if (defuns is None):
        return seen
    else:
        d = head(defuns)
        fn = al_at(d, 0)
        next = (
            seen
            if (al_eq(al_at(d, 4), sym("effect")) or (al_at(d, 3) is None) or (fn in seen))
            else xan_cg_scan_root(fn, cg.get(fn), cg, seen)
        )
        return xan_cg_scan_typed(tail(defuns), cg, next)

