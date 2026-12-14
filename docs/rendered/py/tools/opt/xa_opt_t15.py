# [Alien pure view (python) | 82 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Wave-T15 reserves every declared name that starts with a space: Alien `|...|` symbols can begin with one, and the
# checker's record encoding uses space-led names, so no user declaration may ever spell one.
def xao_t15_space_name_p(s: str) -> bool:
    return (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 32)))

# Keyword symbols (`:where`, `:type`, `:opt`, `:host`) are never type parameters, trait names or type names.
def xao_t15_kw_sym_p(x) -> bool:
    return (
        (lambda s: (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 58))))(str(x))
        if al_truthy(xao_non_nil_sym_p(x))
        else None
    )

# Case-folded name test used for the reserved Wave-T15 heads and keywords.
# local
def xao_t15_sym_is_p(x, name: str) -> bool:
    return (al_equal(string_downcase(str(x)), name) if al_truthy(xao_non_nil_sym_p(x)) else None)

# Recognize the `record` / `!record` type heads of a structural record type.
def xao_t15_rec_head_p(x) -> bool:
    return al_or(xao_t15_sym_is_p(x, "record"), lambda: xao_t15_sym_is_p(x, "!record"))

# Shared Wave-T15 parameterized-impl rule (design 2.2): `(impl X Y ...)` is parameterized iff Y is a proper list whose
# head is a symbol that is neither a def-family head nor a keyword, so `(impl (Seq str) (:type Elem i64) ...)` and
# `(impl (T i64) (def- ...))` stay concrete while `(impl (a) (Seq (list a)) ...)` is parameterized.
def xao_t15_pimpl_shape_p(f) -> bool:
    return (
        (
            (
                (
                    lambda y:
                        (
                            (
                                (
                                    (
                                        al_bool((not al_truthy(xao_defun_head_p(head(y))))) and
                                        al_bool((not al_truthy(xao_t15_kw_sym_p(head(y)))))
                                    )
                                    if al_truthy(xao_non_nil_sym_p(head(y)))
                                    else None
                                )
                                if al_truthy(xao_proper_list_p(y))
                                else None
                            )
                            if pairp(y)
                            else None
                        )
                )(nth(2, f))
                if (xao_proper_list_len(f) >= 3)
                else None
            )
            if al_truthy(xao_proper_list_p(f))
            else None
        )
        if pairp(f)
        else None
    )

# A trait, impl-variable or type-parameter symbol: a trait name that is also not a keyword.
def xao_t15_tvar_p(x) -> bool:
    return (al_bool((not al_truthy(xao_t15_kw_sym_p(x)))) if al_truthy(xao_trait_name_p(x)) else None)

# Validate a list of distinct type variables, at least `min` long.
# local
def xao_t15_tvars_ok_p(xs, seen: XaoStrSet, n: int, min_2: int) -> bool:
    if (xs is None):
        return al_bool((n >= min_2))
    elif (not pairp(xs)):
        return None
    elif (not al_truthy(xao_t15_tvar_p(head(xs)))):
        return None
    else:
        low = string_downcase(str(head(xs)))
        if (low in seen):
            return None
        else:
            return xao_t15_tvars_ok_p(tail(xs), map_put(seen, low, True), al_wrap((n + 1)), min_2)

# An impl target position: a non-keyword, non-space-led type name or a symbol-headed type application.
# local
def xao_t15_impl_target_ok_p(ty) -> bool:
    if al_truthy(xao_non_nil_sym_p(ty)):
        return (
            al_bool((not al_truthy(xao_t15_kw_sym_p(ty)))) and
            al_bool((not al_truthy(xao_t15_space_name_p(str(ty)))))
        )
    else:
        return (
            (
                al_bool((not al_truthy(xao_t15_rec_head_p(head(ty)))))
                if al_truthy(xao_t15_impl_target_ok_p(head(ty)))
                else None
            )
            if al_truthy(xao_impl_type_expr_ok_p(ty))
            else None
        )

# Validate every impl target position of an N-ary `(Trait T1 ... Tn)` head.
# local
def xao_t15_impl_targets_ok_p(ts, n: int) -> bool:
    if (ts is None):
        return al_bool((n >= 1))
    elif (not pairp(ts)):
        return None
    elif al_truthy(xao_t18b_eff_arg_p(head(ts))):
        return (xao_t18b_eff_tail_p(ts) if (n >= 1) else None)
    elif al_truthy(xao_t15_impl_target_ok_p(head(ts))):
        return xao_t15_impl_targets_ok_p(tail(ts), al_wrap((n + 1)))
    else:
        return None

# An N-ary impl head `(Trait T1 ... Tn)` with N >= 1 well-formed target positions.
def xao_t15_impl_head_ok_p(h) -> bool:
    return (
        (
            (xao_t15_impl_targets_ok_p(tail(h), 0) if al_truthy(xao_t15_tvar_p(head(h))) else None)
            if al_truthy(xao_proper_list_p(h))
            else None
        )
        if pairp(h)
        else None
    )

# Validate a parameterized impl's variable declarations: bare `a` or `(a Trait ...)`, pairwise distinct, at least one.
# local
def xao_t15_pimpl_decls_ok_p(ds, seen: XaoStrSet, n: int) -> bool:
    if (ds is None):
        return al_bool((n > 0))
    elif (not pairp(ds)):
        return None
    else:
        d = head(ds)
        v = (head(d) if pairp(d) else d)
        if ((not al_truthy(xao_t15_tvar_p(v))) or
            (pairp(d) and (not al_truthy(xao_fn_hdr_constraint_p(d)))) or
            (string_downcase(str(v)) in seen)):
            return None
        else:
            return xao_t15_pimpl_decls_ok_p(tail(ds), map_put(seen, string_downcase(str(v)), True), al_wrap((n + 1)))

# Wave-T15 parameterized impl `(impl (tpdecl ...) (Trait P1 ... Pn) member ...)`.
def xao_t15_pimpl_form_p(f) -> bool:
    return (
        (
            (
                (
                    xao_t15_impl_head_ok_p(nth(2, f))
                    if al_truthy(al_or(
                        xao_t15_pimpl_decls_ok_p(head(tail(f)), {}, 0),
                        lambda: xao_fn_hdr_valid_p(cons(sym("impl"), head(tail(f))))
                    ))
                    else None
                )
                if al_truthy(xao_t15_pimpl_shape_p(f))
                else None
            )
            if al_eq(head(f), sym("impl"))
            else None
        )
        if pairp(f)
        else None
    )

# Wave-T15 concrete impl `(impl (Trait T1 ... Tn) member ...)`, N >= 1, never the parameterized shape.
def xao_t15_cimpl_form_p(f) -> bool:
    return (
        (
            (
                (
                    (xao_t15_impl_head_ok_p(head(tail(f))) if (not al_truthy(xao_t15_pimpl_shape_p(f))) else None)
                    if (xao_proper_list_len(f) >= 2)
                    else None
                )
                if al_truthy(xao_proper_list_p(f))
                else None
            )
            if al_eq(head(f), sym("impl"))
            else None
        )
        if pairp(f)
        else None
    )

# One `(:type Name Bound ...)` associated type declaration of a trait body, with a non-reserved member name.
def xao_t15_assoc_decl_p(m) -> bool:
    return (
        (
            (
                (
                    (
                        xao_t15_tvars_ok_p(tail(tail(m)), {}, 0, 0)
                        if al_truthy(xao_t15_tvar_p(head(tail(m))))
                        else None
                    )
                    if pairp(tail(m))
                    else None
                )
                if al_truthy(xao_t15_sym_is_p(head(m), ":type"))
                else None
            )
            if al_truthy(xao_proper_list_p(m))
            else None
        )
        if pairp(m)
        else None
    )

# Every keyword-headed trait body entry must be a well-formed associated type declaration; `:super` options and
# method specs are left to the existing member walkers.
# local
def xao_t15_trait_body_ok_p(ms) -> bool:
    if (ms is None):
        return True
    elif (not pairp(ms)):
        return None
    elif al_truthy(xao_trait_super_kw_p(head(ms))):
        return xao_t15_trait_body_ok_p((tail(tail(ms)) if pairp(tail(ms)) else None))
    elif (pairp(head(ms)) and al_truthy(xao_t15_kw_sym_p(head(head(ms))))):
        return (xao_t15_trait_body_ok_p(tail(ms)) if al_truthy(xao_t15_assoc_decl_p(head(ms))) else None)
    else:
        return xao_t15_trait_body_ok_p(tail(ms))

# Wave-T15 trait declaration `(trait (Name tp1 ... tpN) entry ...)`, N >= 1 distinct type parameters.
def xao_t15_trait_form_p(f) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    xao_t15_trait_body_ok_p(tail(tail(f)))
                                    if al_truthy(xao_t18b_trait_params_ok_p(tail(head(tail(f))), {}, None))
                                    else None
                                )
                                if al_truthy(xao_t15_tvar_p(head(head(tail(f)))))
                                else None
                            )
                            if al_truthy(xao_proper_list_p(head(tail(f))))
                            else None
                        )
                        if pairp(head(tail(f)))
                        else None
                    )
                    if (xao_proper_list_len(f) >= 2)
                    else None
                )
                if al_truthy(xao_proper_list_p(f))
                else None
            )
            if al_eq(head(f), sym("trait"))
            else None
        )
        if pairp(f)
        else None
    )

# Header entries before `:where` (the type, constrained and effect parameters).
def xao_t15_hdr_pre(xs: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return None
    elif al_truthy(xao_t15_sym_is_p(head(xs), ":where")):
        return None
    else:
        return cons(head(xs), xao_t15_hdr_pre(tail(xs)))

# Header entries after `:where`, or nil when the header has no `:where` tail.
def xao_t15_hdr_where(xs: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return None
    elif al_truthy(xao_t15_sym_is_p(head(xs), ":where")):
        if pairp(tail(xs)):
            return tail(xs)
        else:
            return [sym(":where")]
    else:
        return xao_t15_hdr_where(tail(xs))

# True when a header tail contains a `:where` marker.
def xao_t15_hdr_has_where_p(xs: list[Any]) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xao_t15_sym_is_p(head(xs), ":where")):
        return True
    else:
        return xao_t15_hdr_has_where_p(tail(xs))

# A type argument of a `:where` constraint: a non-keyword, non-space-led symbol or a symbol-headed type form.
# local
def xao_t15_ctype_ok_p(ty) -> bool:
    if al_truthy(xao_non_nil_sym_p(ty)):
        return (
            al_bool((not al_truthy(xao_t15_kw_sym_p(ty)))) and
            al_bool((not al_truthy(xao_t15_space_name_p(str(ty)))))
        )
    elif (pairp(ty) and al_truthy(xao_proper_list_p(ty)) and al_truthy(xao_non_nil_sym_p(head(ty)))):
        return al_bool((not al_truthy(xao_t15_kw_sym_p(head(ty)))))
    else:
        return None

# Validate every argument of a constraint.
# local
def xao_t15_ctypes_ok_p(ts, n: int) -> bool:
    if (ts is None):
        return al_bool((n >= 1))
    elif (not pairp(ts)):
        return None
    elif al_truthy(xao_t15_ctype_ok_p(head(ts))):
        return xao_t15_ctypes_ok_p(tail(ts), al_wrap((n + 1)))
    else:
        return None

# Trait or associated type name of a constraint head: a plain name or a module-qualified `M/Name` (design 2.8).
# local
def xao_t15_chead_p(x) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_bool((al_len(s) > 0)) and
                        (
                            al_bool((not al_num_eq(al_at(s, 0), 32))) and
                            (al_bool((not al_num_eq(al_at(s, 0), 58))) and al_bool((not al_num_eq(al_at(s, 0), 33))))
                        )
                    )
            )(str(x))
            if (not al_eq(x, True))
            else None
        )
        if al_truthy(xao_non_nil_sym_p(x))
        else None
    )

# One `:where` constraint: `(Trait T1 ... Tn)` or an equality `(= (Assoc T ...) T)`.
def xao_t15_constraint_ok_p(c) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    xao_t15_ctype_ok_p(nth(2, c))
                                    if al_truthy(xao_t15_ctypes_ok_p(tail(head(tail(c))), 0))
                                    else None
                                )
                                if al_truthy(xao_t15_chead_p(head(head(tail(c)))))
                                else None
                            )
                            if al_truthy(xao_proper_list_p(head(tail(c))))
                            else None
                        )
                        if pairp(head(tail(c)))
                        else None
                    )
                    if al_truthy(xao_list_len_eq(c, 3))
                    else None
                )
                if al_truthy(xao_t15_sym_is_p(head(c), "="))
                else (
                    xao_t18b_trait_args_ok_p(tail(c), xao_t15_ctype_ok_p, None)
                    if al_truthy(xao_t15_chead_p(head(c)))
                    else None
                )
            )
            if al_truthy(xao_proper_list_p(c))
            else None
        )
        if pairp(c)
        else None
    )

# Validate a non-empty `:where` tail (an empty one, or any non-constraint entry, is rejected).
# local
def xao_t15_constraints_ok_p(cs, n: int) -> bool:
    if (cs is None):
        return al_bool((n > 0))
    elif (not pairp(cs)):
        return None
    elif al_truthy(xao_t15_constraint_ok_p(head(cs))):
        return xao_t15_constraints_ok_p(tail(cs), al_wrap((n + 1)))
    else:
        return None

# Validate the `:where` part of a header tail: absent, or present with at least one constraint and at least one
# header type parameter before it.
def xao_t15_hdr_where_ok_p(xs: list[Any]) -> bool:
    if (not al_truthy(xao_t15_hdr_has_where_p(xs))):
        return True
    else:
        return (xao_t15_constraints_ok_p(xao_t15_hdr_where(xs), 0) if pairp(xao_t15_hdr_pre(xs)) else None)

# Most record types one annotation may nest before it is rejected (design 4.1).
def xao_t15_max_rec_depth():
    return 16

# Record nesting depth of a type form, counted through every subform and capped one past the limit.
def xao_t15_rec_depth(ty, d: int) -> int:
    if (d > xao_t15_max_rec_depth()):
        return d
    elif (not pairp(ty)):
        return d
    else:
        d1 = (al_wrap((d + 1)) if al_truthy(xao_t15_rec_head_p(head(ty))) else d)
        return xao_t15_rec_depth_list(tail(ty), d1, d1)

# Maximum nesting depth over a list of subforms.
# local
def xao_t15_rec_depth_list(xs, d: int, best: int) -> int:
    if (not pairp(xs)):
        return best
    else:
        dx = xao_t15_rec_depth(head(xs), d)
        return xao_t15_rec_depth_list(tail(xs), d, (dx if (dx > best) else best))

# A record key: a keyword symbol with at least one byte after the colon.
def xao_t15_rec_key_p(k) -> bool:
    return (
        (al_bool((al_len(str(k)) > 1)) and al_bool((not al_truthy(xao_t15_sym_is_p(k, ":opt")))))
        if al_truthy(xao_t15_kw_sym_p(k))
        else None
    )

# Split and validate the entries of `(record field ... [&open [r]])` into the list of field types, or `'bad`.
# Keys are distinct after case folding, `&open` comes last with at most one row variable, which must be a header
# type parameter in `tpset`.
def xao_t15_rec_field_types(fs: list[Any], seen: XaoStrSet, tpset, acc: list[Any]):
    if (fs is None):
        return reverse(acc)
    elif (not pairp(fs)):
        return sym("bad")
    elif al_truthy(xao_t15_sym_is_p(head(fs), "&open")):
        if (tail(fs) is None):
            return reverse(acc)
        elif (pairp(tail(fs)) and
            (tail(tail(fs)) is None) and
            al_truthy(xao_t15_tvar_p(head(tail(fs)))) and
            (not (tpset is None)) and
            (string_downcase(str(head(tail(fs)))) in tpset)):
            return reverse(acc)
        else:
            return sym("bad")
    else:
        f = head(fs)
        ok_shape = (
            (
                (
                    al_or(
                        (
                            al_bool((not al_truthy(xao_t15_kw_sym_p(head(tail(f))))))
                            if al_truthy(xao_list_len_eq(f, 2))
                            else None
                        ),
                        lambda: (
                            (
                                al_bool((not al_truthy(xao_t15_kw_sym_p(nth(2, f)))))
                                if al_truthy(xao_t15_sym_is_p(head(tail(f)), ":opt"))
                                else None
                            )
                            if al_truthy(xao_list_len_eq(f, 3))
                            else None
                        )
                    )
                    if al_truthy(xao_t15_rec_key_p(head(f)))
                    else None
                )
                if al_truthy(xao_proper_list_p(f))
                else None
            )
            if pairp(f)
            else None
        )
        low = (string_downcase(str(head(f))) if al_truthy(ok_shape) else "")
        if ((not al_truthy(ok_shape)) or (low in seen)):
            return sym("bad")
        else:
            return xao_t15_rec_field_types(tail(fs), map_put(seen, low, True), tpset, cons((head(tail(f)) if al_truthy(xao_list_len_eq(f, 2)) else nth(2, f)), acc))

# Validate a record application for xao-type-expr-app-step: returns the field types to push (possibly nil) or
# `'bad`. `!record` is a top-level-only uniqueness form, exactly like `!map`.
def xao_t15_rec_app_fields(expr, intarg, tpset):
    if (al_truthy(xao_t15_sym_is_p(head(expr), "!record")) and (not (intarg is None))):
        return sym("bad")
    elif (xao_t15_rec_depth(expr, 0) > xao_t15_max_rec_depth()):
        return sym("bad")
    else:
        return xao_t15_rec_field_types(tail(expr), {}, tpset, None)

# Most type nodes one taint scan visits before it gives up and taints (fail closed).
# local
def xao_t15_taint_budget():
    return 4096

# The alias-map key under which a declared associated type name is registered for taint purposes. Space-led keys
# can never collide with a declared type (those names are rejected).
def xao_t15_assoc_key(s: str) -> str:
    return (" assoc:" + s)

# Last `/`-separated segment of a lowercased name, so `m/elem` and an import alias `q/elem` resolve like `elem`.
# local
def xao_t15_name_tail(s: str, i: int, start: int) -> str:
    if (i >= al_len(s)):
        return al_sub(s, start, al_len(s))
    elif al_num_eq(al_at(s, i), 47):
        return xao_t15_name_tail(s, al_wrap((i + 1)), al_wrap((i + 1)))
    else:
        return xao_t15_name_tail(s, al_wrap((i + 1)), start)

# True when a type head or bare type name is a declared associated type, so the type is a projection.
def xao_t15_assoc_name_p(x, aliases) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_bool((xao_t15_assoc_key(s) in aliases)) or
                        al_bool((xao_t15_assoc_key(xao_t15_name_tail(s, 0, 0)) in aliases))
                    )
            )(string_downcase(str(x)))
            if (not (aliases is None))
            else None
        )
        if al_truthy(xao_non_nil_sym_p(x))
        else None
    )

# Explicit-stack scan over `(type . alias-scope)` pairs. Mode `'taint`: does a type mention `int`/`num` or an
# associated type (anywhere, so `(? (Elem c))` and `(list Elem)` count)? Mode `'rec`: does it reach a structural
# record? Mode `'assoc`: does it mention an associated type anywhere? Aliases are followed in their defining module's scope and struct/data definitions through their field
# specs (so a generic `(Box num)` whose field is `(record (:v a))` is seen). Exhausting the budget answers t, so a
# pathological annotation can only block rewrites.
# local
def xao_t15_scan(stk: list[Any], mode: str, visiting: XaoStrSet, budget: int) -> bool:
    if (stk is None):
        return None
    elif (budget <= 0):
        return True
    else:
        e = head(head(stk))
        al = tail(head(stk))
        rem = tail(stk)
        if pairp(e):
            if (al_eq(mode, sym("rec")) and al_truthy(xao_t15_rec_head_p(head(e)))):
                return True
            elif (al_truthy(member(mode, [sym("taint"), sym("assoc")])) and
                al_truthy(xao_t15_assoc_name_p(head(e), al))):
                return True
            else:
                return xao_t15_scan(cons(cons(head(e), al), cons(cons(tail(e), al), rem)), mode, visiting, al_wrap((budget - 1)))
        elif al_truthy(xao_non_nil_sym_p(e)):
            s = string_downcase(str(e))
            if (al_eq(mode, sym("taint")) and
                (al_equal(s, "int") or al_equal(s, "integer") or al_equal(s, "num") or al_equal(s, "number"))):
                return True
            elif (al_truthy(member(mode, [sym("taint"), sym("assoc")])) and
                al_truthy(xao_t15_assoc_name_p(e, al))):
                return True
            elif ((not (al is None)) and (s in al) and (not (s in visiting))):
                entry = al.get(s)
                eal = (
                    al_at(entry, 3)
                    if ((al_len(entry) > 3) and
                        vecp(entry) and
                        (not symbolp(al_at(entry, 3))) and
                        (not (al_at(entry, 3) is None)))
                    else al
                )
                return xao_t15_scan(cons(cons(al_at(entry, 2), eal), rem), mode, map_put(visiting, s, True), al_wrap((budget - 1)))
            else:
                return xao_t15_scan(rem, mode, visiting, al_wrap((budget - 1)))
        else:
            return xao_t15_scan(rem, mode, visiting, al_wrap((budget - 1)))

# Taint scan of a list of types under one alias map (see xao-t15-scan).
# local
def xao_t15_taint_scan(tys: list[Any], aliases, visiting: XaoStrSet, budget: int) -> bool:
    return xao_t15_scan(xao_t15_scoped(tys, aliases, None), sym("taint"), visiting, budget)

# Record-reachability scan of a list of types under one alias map (see xao-t15-scan).
# local
def xao_t15_has_rec_scan(tys: list[Any], aliases, visiting: XaoStrSet, budget: int) -> bool:
    return xao_t15_scan(xao_t15_scoped(tys, aliases, None), sym("rec"), visiting, budget)

# Pair every type with an alias scope.
# local
def xao_t15_scoped(tys, al, acc):
    if (not pairp(tys)):
        return reverse(acc)
    else:
        return xao_t15_scoped(tail(tys), al, cons(cons(head(tys), al), acc))

# Collect the bound types of a generic alias substitution, so a record body reached through `(Box int)` also sees
# the `int` bound to its parameter.
# local
def xao_t15_subst_vals(subst) -> list[Any]:
    if ((subst is None) or (not mapp(subst))):
        return None
    else:
        return xao_t15_subst_vals_loop(map_keys(subst), subst, None)

# Loop of xao-t15-subst-vals.
# local
def xao_t15_subst_vals_loop(ks, subst, acc):
    if (ks is None):
        return acc
    else:
        return xao_t15_subst_vals_loop(tail(ks), subst, cons(subst.get(head(ks)), acc))

# Wave-T15 kind of a declared annotation: `'num` when it is an associated type projection (or a bare associated type
# name) or when it reaches a record whose fields may hold an `int`/`num`, else nil. Field reads (`get` of a record)
# carry no type of their own in the optimizer, so the whole binder fails closed instead.
def xao_t15_decl_kind(ty, subst, aliases):
    if al_truthy(xao_t15_assoc_name_p((head(ty) if pairp(ty) else ty), aliases)):
        return sym("num")
    elif al_truthy(xao_t15_scan([cons(ty, aliases)], sym("assoc"), {}, xao_t15_taint_budget())):
        return sym("num")
    elif (not al_truthy(xao_t15_has_rec_scan([ty], aliases, {}, xao_t15_taint_budget()))):
        return None
    elif al_truthy(xao_t15_taint_scan(cons(ty, xao_t15_subst_vals(subst)), aliases, {}, xao_t15_taint_budget())):
        return sym("num")
    else:
        return None

# Register the associated type names of one trait body (bare and module-qualified) in an alias map.
# local
def xao_t15_reg_assoc_members(ms, mpfx: str, aliases):
    if (not pairp(ms)):
        return aliases
    elif al_truthy(xao_t15_assoc_decl_p(head(ms))):
        s = string_downcase(str(head(tail(head(ms)))))
        a1 = map_put(aliases, xao_t15_assoc_key(s), [sym("alias"), None, sym("num")])
        a2 = (
            a1
            if al_equal(mpfx, "")
            else map_put(a1, xao_t15_assoc_key((mpfx + "/" + s)), [sym("alias"), None, sym("num")])
        )
        return xao_t15_reg_assoc_members(tail(ms), mpfx, a2)
    else:
        return xao_t15_reg_assoc_members(tail(ms), mpfx, aliases)

# Register every associated type declared by any trait of a program, module bodies included, so a projection
# anywhere (bare, qualified or imported) is recognized and tainted.
def xao_t15_reg_assoc(forms, mpfx: str, aliases):
    if (not pairp(forms)):
        return aliases
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("trait")) and al_truthy(xao_proper_list_p(f))):
            return xao_t15_reg_assoc(tail(forms), mpfx, xao_t15_reg_assoc_members(tail(tail(f)), mpfx, aliases))
        elif (pairp(f) and
            al_eq(head(f), sym("module")) and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            al_truthy(xao_proper_list_p(f))):
            return xao_t15_reg_assoc(tail(forms), mpfx, xao_t15_reg_assoc(tail(tail(f)), string_downcase(str(head(tail(f)))), aliases))
        else:
            return xao_t15_reg_assoc(tail(forms), mpfx, aliases)

# A declaration head whose name is space-led (struct, data, type, defstruct).
# local
def xao_t15_space_decl_p(f) -> bool:
    return (
        (
            (
                (
                    lambda h:
                        (xao_t15_space_name_p(str(h)) if al_truthy(xao_non_nil_sym_p(h)) else None)
                )((head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f))))
                if pairp(tail(f))
                else None
            )
            if al_truthy(member(head(f), [sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")]))
            else None
        )
        if pairp(f)
        else None
    )

# True when a program holds a trait or impl the optimizer cannot read (its method names would then fail to shadow
# same-named builtins) or a reserved space-led declaration: the guarded entry keeps such a program verbatim.
def xao_t15_unsafe_forms_p(forms) -> bool:
    if (not pairp(forms)):
        return None
    else:
        f = head(forms)
        if (not pairp(f)):
            return xao_t15_unsafe_forms_p(tail(forms))
        elif (al_eq(head(f), sym("trait")) and (not al_truthy(xao_opt_trait_form_p(f)))):
            return True
        elif (al_eq(head(f), sym("impl")) and
            (not al_truthy(xao_opt_impl_form_p(f))) and
            (not al_truthy(xao_opt_param_impl_form_p(f)))):
            return True
        elif al_truthy(xao_t15_space_decl_p(f)):
            return True
        elif (al_eq(head(f), sym("module")) and
            pairp(tail(f)) and
            al_truthy(xao_proper_list_p(f)) and
            al_truthy(xao_t15_unsafe_forms_p(tail(tail(f))))):
            return True
        else:
            return xao_t15_unsafe_forms_p(tail(forms))

# Builtin names the law relies on; any lexical or top-level shadowing of one disables the law at that point.
def xao_t15_litget_names():
    return [sym("get"), sym("map-get"), sym("map"), sym("make-map"), sym("map-put"), sym("put"), sym("quote")]

# True when any law builtin is shadowed in `shadow`.
# local
def xao_t15_litget_shadowed_p(shadow) -> bool:
    return xao_t15_any_shadowed_p(xao_t15_litget_names(), shadow)

# Loop of xao-t15-litget-shadowed-p.
# local
def xao_t15_any_shadowed_p(ns, shadow) -> bool:
    if (ns is None):
        return None
    elif (head(ns) in shadow):
        return True
    else:
        return xao_t15_any_shadowed_p(tail(ns), shadow)

# A literal key: `(quote s)` of a non-nil, non-t symbol; its runtime identity is the case-folded name.
def xao_t15_lit_key_p(k) -> bool:
    return (
        (
            (
                (
                    al_bool((not al_eq(head(tail(k)), True)))
                    if al_truthy(xao_non_nil_sym_p(head(tail(k))))
                    else None
                )
                if al_truthy(xao_list_len_eq(k, 2))
                else None
            )
            if al_eq(head(k), sym("quote"))
            else None
        )
        if pairp(k)
        else None
    )

# Runtime identity of a literal key: the reader interns symbols case-folded, so `':A` and `':a` are one key.
def xao_t15_lit_key_name(k) -> str:
    return string_downcase(str(head(tail(k))))

# Tail-recursively flatten nested `put`/`map-put` chains onto a literal map base in O(N) time.
# local
def xao_t15_litmap_entries_loop(m, tail_2):
    if (not (pairp(m) and al_truthy(xao_proper_list_p(m)))):
        return sym("bad")
    elif (al_truthy(member(head(m), [sym("make-map"), sym("map")])) and (tail(m) is None)):
        return tail_2
    elif al_eq(head(m), sym("map")):
        ps = xao_t15_litmap_pairs(tail(m), None)
        if al_eq(ps, sym("bad")):
            return sym("bad")
        else:
            return xao_append_fast(ps, tail_2)
    elif (al_truthy(member(head(m), [sym("map-put"), sym("put")])) and
        al_truthy(xao_list_len_eq(m, 4)) and
        al_truthy(xao_t15_lit_key_p(nth(2, m)))):
        return xao_t15_litmap_entries_loop(head(tail(m)), cons(cons(nth(2, m), nth(3, m)), tail_2))
    else:
        return sym("bad")

# Flatten a literal map construction into an ordered `((key . value) ...)` list, or `'bad`: `(map 'k v ...)` with
# an even argument count, `(make-map)`, `(map)`, and `map-put` / `put` chains over one of those.
def xao_t15_litmap_entries(m):
    return xao_t15_litmap_entries_loop(m, None)

# Pair up the arguments of a `map` literal, every key a literal key.
# local
def xao_t15_litmap_pairs(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) and pairp(tail(xs)) and al_truthy(xao_t15_lit_key_p(head(xs)))):
        return xao_t15_litmap_pairs(tail(tail(xs)), cons(cons(head(xs), head(tail(xs))), acc))
    else:
        return sym("bad")

# True when no two entries share a runtime key.
# local
def xao_t15_keys_distinct_p(es, seen: XaoStrSet) -> bool:
    if (es is None):
        return True
    elif (xao_t15_lit_key_name(head(head(es))) in seen):
        return None
    else:
        return xao_t15_keys_distinct_p(tail(es), map_put(seen, xao_t15_lit_key_name(head(head(es))), True))

# True when every value other than the selected key's is pure and total, so dropping it is unobservable.
# local
def xao_t15_others_droppable_p(es, kn: str, shadow, int_vars, impure_fns) -> bool:
    if (es is None):
        return True
    elif al_equal(xao_t15_lit_key_name(head(head(es))), kn):
        return xao_t15_others_droppable_p(tail(es), kn, shadow, int_vars, impure_fns)
    elif (al_truthy(xao_pure_expr_sh_p(tail(head(es)), shadow, impure_fns)) and
        al_truthy(xao_total_expr_p(tail(head(es)), shadow, int_vars))):
        return xao_t15_others_droppable_p(tail(es), kn, shadow, int_vars, impure_fns)
    else:
        return None

# Value stored under a runtime key name, or `'absent`.
# local
def xao_t15_entry_for(es, kn: str):
    if (es is None):
        return sym("absent")
    elif al_equal(xao_t15_lit_key_name(head(head(es))), kn):
        return tail(head(es))
    else:
        return xao_t15_entry_for(tail(es), kn)

# Rewrite one candidate redex `(get M 'k)` / `(map-get M 'k)`: the selected value when every law condition holds,
# else `'none`. Absent keys are never folded.
def xao_t15_litget_step(e, shadow, int_vars, impure_fns):
    if (not (pairp(e) and
        al_truthy(member(head(e), [sym("get"), sym("map-get")])) and
        al_truthy(xao_list_len_eq(e, 3)) and
        al_truthy(xao_t15_lit_key_p(nth(2, e))) and
        (not al_truthy(xao_t15_litget_shadowed_p(shadow))))):
        return sym("none")
    else:
        es = xao_t15_litmap_entries(head(tail(e)))
        kn = xao_t15_lit_key_name(nth(2, e))
        if al_eq(es, sym("bad")):
            return sym("none")
        elif (not al_truthy(xao_t15_keys_distinct_p(es, {}))):
            return sym("none")
        elif al_eq(xao_t15_entry_for(es, kn), sym("absent")):
            return sym("none")
        elif (not al_truthy(xao_t15_others_droppable_p(es, kn, shadow, int_vars, impure_fns))):
            return sym("none")
        else:
            return xao_t15_entry_for(es, kn)

# Binder symbols of a `let`/`let*`/`par-let` binding list.
# local
def xao_t15_let_binders(bs, shadow):
    if (not pairp(bs)):
        return shadow
    else:
        s = xao_bind_var_sym(head(bs))
        return xao_t15_let_binders(tail(bs), (map_put(shadow, s, True) if al_truthy(xao_non_nil_sym_p(s)) else shadow))

# Every symbol bound by a `match` pattern (including record puns and default binders), entered as `'type`:
# it shadows a builtin of that name without trusting it as a value.
# local
def xao_t15_pat_syms(p, shadow):
    return xao_t15_add_type_syms(xao_collect_match_pat_vars(p, None), shadow)

# Marks a list of bound symbols as `'type` in `shadow` for the literal-get pass.
# local
def xao_t15_add_type_syms(vs, shadow):
    if (vs is None):
        return shadow
    else:
        return xao_t15_add_type_syms(tail(vs), map_put(shadow, head(vs), sym("type")))

# Marks bound pattern symbols across all clauses of a `match` as `'type` in `shadow`.
# local
def xao_t15_cls_pat_syms(cls, shadow):
    if (not pairp(cls)):
        return shadow
    else:
        cl = head(cls)
        return xao_t15_cls_pat_syms(tail(cls), (xao_t15_pat_syms(head(cl), shadow) if pairp(cl) else shadow))

# Names a binding form introduces for its body (let binders, lambda / bind / mv-let parameters, match pattern
# symbols), or nil for any other form.
def xao_t15_binder_names(e):
    if (not (pairp(e) and pairp(tail(e)))):
        return None
    elif al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")])):
        return xao_t15_let_names(head(tail(e)), None)
    elif al_truthy(member(head(e), [sym("lambda"), sym("bind"), sym("mv-let")])):
        return xao_t15_param_names(head(tail(e)), None)
    elif al_eq(head(e), sym("match")):
        return map_keys(xao_t15_cls_pat_syms(tail(tail(e)), {}))
    else:
        return None

# Binder names of a let binding list.
# local
def xao_t15_let_names(bs, acc):
    if (not pairp(bs)):
        return acc
    else:
        s = xao_bind_var_sym(head(bs))
        return xao_t15_let_names(tail(bs), (cons(s, acc) if al_truthy(xao_non_nil_sym_p(s)) else acc))

# Parameter names of a lambda / bind parameter list (type annotations are not names).
# local
def xao_t15_param_names(ps, acc):
    if (not pairp(ps)):
        return acc
    else:
        s = xao_param_sym(head(ps))
        return xao_t15_param_names(tail(ps), (cons(s, acc) if al_truthy(xao_non_nil_sym_p(s)) else acc))

# Integer facts in force inside a binding form's body: a rebound name loses its outer i64 fact.
def xao_t15_form_iv(e, int_vars):
    return xao_intvars_del_syms(xao_t15_binder_names(e), int_vars)

# Rewrite the forms of a list iteratively (O(1) stack across wide calls) under one shadow map and depth cap.
# local
def xao_t15_lg_list_loop(xs, orig, shadow, int_vars, impure_fns, depth: int, acc, cnt: int):
    if (not pairp(xs)):
        return cons((orig if al_num_eq(cnt, 0) else reverse(acc)), cnt)
    else:
        a = xao_t15_lg_expr_d(head(xs), shadow, int_vars, impure_fns, depth)
        return xao_t15_lg_list_loop(tail(xs), orig, shadow, int_vars, impure_fns, depth, cons(head(a), acc), al_wrap((cnt + tail(a))))

# Rewrite the forms of a list under one shadow map, returning `(new-list . count)`.
# local
def xao_t15_lg_list(xs, shadow, int_vars, impure_fns, depth: int):
    return xao_t15_lg_list_loop(xs, xs, shadow, int_vars, impure_fns, depth, None, 0)

# Rewrite the bodies of `match` clauses iteratively (O(1) stack across wide match forms), each under its pattern's binders.
# local
def xao_t15_lg_clauses_loop(cls, orig, shadow, int_vars, impure_fns, depth: int, acc, cnt: int):
    if (not pairp(cls)):
        return cons((orig if al_num_eq(cnt, 0) else reverse(acc)), cnt)
    else:
        cl = head(cls)
        a = (
            (
                lambda r:
                    cons((cl if al_num_eq(tail(r), 0) else cons(head(cl), head(r))), tail(r))
            )(xao_t15_lg_list(tail(cl), xao_t15_pat_syms(head(cl), shadow), xao_intvars_del_syms(map_keys(xao_t15_pat_syms(head(cl), {})), int_vars), impure_fns, depth))
            if (pairp(cl) and al_truthy(xao_proper_list_p(cl)))
            else cons(cl, 0)
        )
        return xao_t15_lg_clauses_loop(tail(cls), orig, shadow, int_vars, impure_fns, depth, cons(head(a), acc), al_wrap((cnt + tail(a))))

# Rewrite the bodies of `match` clauses, each under its pattern's binders.
# local
def xao_t15_lg_clauses(cls, shadow, int_vars, impure_fns, depth: int):
    return xao_t15_lg_clauses_loop(cls, cls, shadow, int_vars, impure_fns, depth, None, 0)

# Rewrite a binding form whose binders (in `binder-part`) shadow names for the remaining subforms.
# local
def xao_t15_lg_binding(e, nskip: int, sh2, shadow, int_vars, impure_fns, depth: int):
    head_2 = xao_t15_take(e, nskip)
    tailf = xao_t15_drop(e, nskip)
    r = xao_t15_lg_list(tailf, sh2, int_vars, impure_fns, depth)
    if al_num_eq(tail(r), 0):
        return cons(e, 0)
    else:
        return cons(xao_append_fast(head_2, head(r)), tail(r))

# First `n` elements of a list.
# local
def xao_t15_take(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return None
    else:
        return cons(head(xs), xao_t15_take(tail(xs), al_wrap((n - 1))))

# The list after its first `n` elements.
# local
def xao_t15_drop(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return xs
    else:
        return xao_t15_drop(tail(xs), al_wrap((n - 1)))

# Depth-bounded literal-get rewriter (capped at depth 512 so hostile deep ASTs stay untouched without stack overflow).
def xao_t15_lg_expr_d(e, shadow, int_vars, impure_fns, depth: int):
    if (depth >= 512):
        return cons(e, 0)
    elif (not (pairp(e) and al_truthy(xao_proper_list_p(e)))):
        return cons(e, 0)
    elif (not symbolp(head(e))):
        return xao_t15_lg_list(e, shadow, int_vars, impure_fns, al_wrap((depth + 1)))
    elif al_eq(head(e), sym("pack-dyn")):
        return xao_t18b_litget_pack_d(e, shadow, int_vars, impure_fns, al_wrap((depth + 1)))
    elif al_truthy(xao_t15_lg_opaque_head_p(head(e))):
        return cons(e, 0)
    elif al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")])):
        if pairp(tail(e)):
            return xao_t15_lg_binding(e, 2, xao_t15_let_binders(head(tail(e)), shadow), shadow, xao_t15_form_iv(e, int_vars), impure_fns, al_wrap((depth + 1)))
        else:
            return cons(e, 0)
    elif al_eq(head(e), sym("lambda")):
        if (pairp(tail(e)) and al_truthy(xao_proper_list_p(head(tail(e))))):
            return xao_t15_lg_binding(e, 2, xao_shadow_add_params(head(tail(e)), shadow), shadow, xao_t15_form_iv(e, int_vars), impure_fns, al_wrap((depth + 1)))
        else:
            return cons(e, 0)
    elif al_truthy(member(head(e), [sym("bind"), sym("mv-let")])):
        if (pairp(tail(e)) and pairp(tail(tail(e))) and al_truthy(xao_proper_list_p(head(tail(e))))):
            return xao_t15_lg_binding(e, 3, xao_shadow_add_params(head(tail(e)), shadow), shadow, xao_t15_form_iv(e, int_vars), impure_fns, al_wrap((depth + 1)))
        else:
            return cons(e, 0)
    elif al_eq(head(e), sym("match")):
        if pairp(tail(e)):
            s = xao_t15_lg_expr_d(head(tail(e)), shadow, int_vars, impure_fns, al_wrap((depth + 1)))
            c = xao_t15_lg_clauses(tail(tail(e)), shadow, int_vars, impure_fns, al_wrap((depth + 1)))
            if (al_num_eq(tail(s), 0) and al_num_eq(tail(c), 0)):
                return cons(e, 0)
            else:
                return cons(cons(sym("match"), cons(head(s), head(c))), al_wrap((tail(s) + tail(c))))
        else:
            return cons(e, 0)
    elif (head(e) in shadow):
        r = xao_t15_lg_list(tail(e), shadow, int_vars, impure_fns, al_wrap((depth + 1)))
        if al_num_eq(tail(r), 0):
            return cons(e, 0)
        else:
            return cons(cons(head(e), head(r)), tail(r))
    else:
        v = xao_t15_litget_step(e, shadow, int_vars, impure_fns)
        if al_eq(v, sym("none")):
            r = xao_t15_lg_list(tail(e), shadow, int_vars, impure_fns, al_wrap((depth + 1)))
            if al_num_eq(tail(r), 0):
                return cons(e, 0)
            else:
                return cons(cons(head(e), head(r)), tail(r))
        else:
            r = xao_t15_lg_expr_d(v, shadow, int_vars, impure_fns, al_wrap((depth + 1)))
            return cons(head(r), al_wrap((tail(r) + 1)))

# Rewrite literal-get redexes bottom-up inside one expression, tracking the binders of `let`, `let*`, `par-let`,
# `lambda`, `bind`, `mv-let` and `match`; quoted data and the forms the optimizer never enters are left alone.
# Returns `(new-expr . count)`.
def xao_t15_lg_expr(e, shadow, int_vars, impure_fns):
    return xao_t15_lg_expr_d(e, shadow, int_vars, impure_fns, 0)

# Shadow map in force for the subforms of `e`: the outer map extended by every binder `e` introduces when it is a
# binding form. The verifier uses it for all subforms; the rewriter never rewrites the subforms outside a binder's
# scope (initializers, producers), so a verified rewrite always lies inside the scope this map describes.
def xao_t15_form_shadow(e, shadow):
    if (not (pairp(e) and pairp(tail(e)))):
        return shadow
    elif al_truthy(member(head(e), [sym("let"), sym("let*"), sym("par-let")])):
        return xao_t15_let_binders(head(tail(e)), shadow)
    elif al_truthy(member(head(e), [sym("lambda"), sym("bind"), sym("mv-let")])):
        if al_truthy(xao_proper_list_p(head(tail(e)))):
            return xao_shadow_add_params(head(tail(e)), shadow)
        else:
            return shadow
    elif al_eq(head(e), sym("match")):
        return xao_t15_cls_pat_syms(tail(tail(e)), shadow)
    else:
        return shadow

# Heads whose subforms the literal-get rewriter never enters.
def xao_t15_lg_opaque_head_p(h) -> bool:
    return (
        symbolp(h) and
        al_bool((not (member(
            h,
            [
                sym("quote"),
                sym("quasiquote"),
                sym("unquote"),
                sym("unquote-splicing"),
                sym("->>"),
                sym("module"),
                sym("import"),
                sym("defvar"),
                sym("defmacro"),
                sym("recv-match"),
                sym("if-some"),
                sym("when-some"),
                sym("if-match"),
                sym("when-match")
            ]
        ) is None)))
    )

# Apply the literal-get law to a def body (a list of forms), returning `(new-body . count)`. The law is disabled
# outright when any law builtin is shadowed at the def's scope (a parameter or a top-level definition).
def xao_t15_litget_body(body, shadow, int_vars, impure_fns):
    if al_truthy(xao_t15_litget_shadowed_p(shadow)):
        return cons(body, 0)
    else:
        return xao_t15_lg_list(body, shadow, int_vars, impure_fns, 0)

# Sentinel entry in the builtin-law name map that enables the literal-get law. Its space-led name can never be a
# law name (custom law names that start with a space are rejected), and it is added only outside both certifying
# paths (`--emit-lean-proof` and `--equiv-orig`).
def xao_t15_litget_flag():
    return sym(" litget")

# True when the literal-get law may run for a def: never under the Lean-certificate mode and only when enabled.
def xao_t15_litget_on_p(require_lean_cert: bool, bmap) -> bool:
    return (
        al_bool((not al_truthy(require_lean_cert))) and
        (al_bool((not (bmap is None))) and al_bool((xao_t15_litget_flag() in bmap)))
    )

# One `(:type Name T)` associated type binding of an impl body.
def xao_t15_assoc_binding_p(m) -> bool:
    return (
        (
            (
                (xao_t15_tvar_p(head(tail(m))) if al_truthy(xao_t15_sym_is_p(head(m), ":type")) else None)
                if al_truthy(xao_list_len_eq(m, 3))
                else None
            )
            if al_truthy(xao_proper_list_p(m))
            else None
        )
        if pairp(m)
        else None
    )

# Impl members without their associated type bindings, which are declarations rather than calls (so the macro
# guard must not read them as top-level macro invocations).
def xao_t15_drop_assoc_bindings(ms):
    if (not pairp(ms)):
        return None
    elif al_truthy(xao_t15_assoc_binding_p(head(ms))):
        return xao_t15_drop_assoc_bindings(tail(ms))
    else:
        return cons(head(ms), xao_t15_drop_assoc_bindings(tail(ms)))

