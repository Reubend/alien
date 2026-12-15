# [Alien pure view (python) | 273 fns, 0 structs | 2 effectful]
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

# Recognizes the reader's spelling of a singleton symbol literal type: `'ok` arrives as `(quote ok)`.
def xae_t12_quote_type_p(texpr) -> bool:
    return (
        pairp(texpr) and
        (
            symbolp(head(texpr)) and
            (
                al_bool((not (head(texpr) is None))) and
                (
                    al_equal(string_downcase(str(head(texpr))), "quote") and
                    (pairp(tail(texpr)) and al_bool((tail(tail(texpr)) is None)))
                )
            )
        )
    )

# Lowercase payload name of a singleton type, or nil when the quoted payload cannot inhabit one
# (a list, string, number, or the reserved nil/t/_ spellings).
def xae_t12_singleton_name(texpr):
    p = head(tail(texpr))
    if (symbolp(p) and (not (p is None))):
        low = string_downcase(str(p))
        if (al_equal(low, "nil") or al_equal(low, "t") or al_equal(low, "_")):
            return None
        else:
            return low
    else:
        return None

# Validates a singleton symbol literal type, returning its lowercase name and rejecting every other payload.
def xae_t12_chk_singleton(texpr):
    low = xae_t12_singleton_name(texpr)
    if (low is None):
        return xae_raise(("Type error: invalid singleton symbol literal type " + xae_format_sexp(texpr) + " (only a plain symbol inhabits a singleton)"))
    else:
        return low

# Runtime descriptor of a validated singleton symbol literal type.
def xae_t12_singleton_pt(texpr) -> str:
    return ("sym:" + xae_t12_chk_singleton(texpr))

# Guard for a `sym:<name>` descriptor: only that one symbol inhabits it (symbols are case-insensitive).
def xae_t12_singleton_ok_p(pt: str, v) -> bool:
    return (
        symbolp(v) and
        (al_bool((not (v is None))) and al_equal(string_downcase(str(v)), al_sub(pt, 4, al_len(pt))))
    )

# Recognizes a length-variable vector descriptor `xlen:<head>:<var>`, built for `(f64-vec N)` with a symbolic N.
def xae_t12_lenvar_pt_p(pt) -> bool:
    return (xae_str_pfx_p(pt, "xlen:") if stringp(pt) else None)

# Container head name of a length-variable descriptor (`vec`, `f64-vec`, `u8-vec`, ...).
def xae_t12_lenvar_head(pt: str) -> str:
    return al_sub(pt, 5, string_find(pt, ":", 5))

# Length-variable name carried by a length-variable descriptor.
def xae_t12_lenvar_var(pt: str) -> str:
    return al_sub(pt, al_wrap((string_find(pt, ":", 5) + 1)), al_len(pt))

# Readable spelling of a length-indexed vector type for guard diagnostics.
def xae_t12_lenvar_name(pt: str) -> str:
    return ("(" + xae_t12_lenvar_head(pt) + " " + xae_t12_lenvar_var(pt) + ")")

# Descriptor prefix a resolved concrete length uses, per length-indexed family.
def xae_t12_len_pfx(hd: str) -> str:
    if al_equal(hd, "vec"):
        return "vecn:"
    else:
        return xae_typed_vec_pfx(hd)

# Builds the erased length-variable descriptor for one length-indexed container head.
def xae_t12_lenvar_pt(hd: str, x) -> str:
    return ("xlen:" + hd + ":" + string_downcase(str(x)))

# True for a length index spelled as a header type variable rather than an integer literal: a plain symbol that
# is not a builtin type name, so `(vec i64 str)` keeps reporting its own arity error.
def xae_t12_len_sym_p(x) -> bool:
    return (
        symbolp(x) and
        (
            al_bool((not (x is None))) and
            (
                al_bool((not al_eq(x, True))) and
                (
                    al_bool((not al_truthy(xae_sym_bang_p(x)))) and
                    al_bool((not al_truthy(xae_known_type_sym_p(x))))
                )
            )
        )
    )

# Rejects a symbolic length index that no enclosing generic header declares, so a typo never erases silently.
def xae_t12_chk_lenvar_scope(x, tpset, texpr):
    if (al_truthy(xae_t12_len_sym_p(x)) and
        (not al_truthy(xae_lr_tp_p(tpset, string_downcase(str(x)))))):
        return xae_raise(("Type error: undeclared length variable " + string_downcase(str(x)) + " in " + xae_format_sexp(texpr)))
    else:
        return True

# Element count of any length-indexed container value, or -1 when the value carries no length.
def xae_t12_val_len(v) -> int:
    if isinstance(v, list):
        return al_len(v)
    elif isinstance(v, list):
        return al_len(v)
    elif isinstance(v, list):
        return al_len(v)
    elif isinstance(v, list):
        return al_len(v)
    elif isinstance(v, list):
        return al_len(v)
    elif al_truthy(xae_plain_vec_p(v)):
        return al_len(v)
    else:
        return -1

# True when any parameter descriptor carries a length variable; the only case the entry equality check runs.
def xae_t12_any_lenvar_p(pts) -> bool:
    return (
        al_or(xae_t12_lenvar_pt_p(head(pts)), lambda: xae_t12_any_lenvar_p(tail(pts)))
        if pairp(pts)
        else None
    )

# Length bound to a length variable by the first parameter annotated with it, or -1 when none supplies one.
def xae_t12_lookup_lenvar(var: str, pts, vals) -> int:
    if ((pts is None) or (vals is None)):
        return -1
    elif (al_truthy(xae_t12_lenvar_pt_p(head(pts))) and al_equal(xae_t12_lenvar_var(head(pts)), var)):
        return xae_t12_val_len(head(vals))
    else:
        return xae_t12_lookup_lenvar(var, tail(pts), tail(vals))

# Walks the parameter descriptors once, trapping as soon as two parameters sharing a length variable disagree.
def xae_t12_lenvar_loop(pts, vals, seen, cname: str):
    if ((pts is None) or (vals is None)):
        return True
    elif (not al_truthy(xae_t12_lenvar_pt_p(head(pts)))):
        return xae_t12_lenvar_loop(tail(pts), tail(vals), seen, cname)
    else:
        var = xae_t12_lenvar_var(head(pts))
        l = xae_t12_val_len(head(vals))
        prev = seen.get(var)
        if (l < 0):
            return xae_t12_lenvar_loop(tail(pts), tail(vals), seen, cname)
        elif (prev is None):
            return xae_t12_lenvar_loop(tail(pts), tail(vals), map_put(seen, var, l), cname)
        elif al_equal(prev, l):
            return xae_t12_lenvar_loop(tail(pts), tail(vals), seen, cname)
        else:
            return xae_raise(("Type error: length variable " + var + " in " + cname + ": expected " + str(prev) + ", got " + str(l)))

# Entry guard enforcing that every parameter annotated with one length variable has the same length.
def xae_t12_check_lenvars(pts, vals, cname: str):
    if al_truthy(xae_t12_any_lenvar_p(pts)):
        return xae_t12_lenvar_loop(pts, vals, {}, cname)
    else:
        return True

# Resolves a `-> (f64-vec N)` return descriptor against the call's actual argument lengths so the exit guard
# checks exactly the length the entry guard bound; every other return descriptor passes through untouched.
def xae_t12_rt_lenvar(rt, pts, vals):
    if (not al_truthy(xae_t12_lenvar_pt_p(rt))):
        return rt
    else:
        hd = xae_t12_lenvar_head(rt)
        l = xae_t12_lookup_lenvar(xae_t12_lenvar_var(rt), pts, vals)
        if (l < 0):
            return hd
        else:
            return (xae_t12_len_pfx(hd) + str(l))

# Heads that already spell a parameterized constructor or a quoted singleton, so they never base a refinement.
def xae_t12_refine_bad_head_p(s: str) -> bool:
    return al_or(
        xae_builtin_type_ctor_p(s),
        lambda: al_or(
            xae_typed_vec_head_p(s),
            lambda: (al_equal(s, "quote") or (al_equal(s, "record") or al_equal(s, "!record")))
        )
    )

# True when every element of a proper list is a pair, the shape each refinement predicate must have.
def xae_t12_all_pairs_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (not pairp(head(xs))):
        return None
    else:
        return xae_t12_all_pairs_p(tail(xs))

# True for a usable refinement binder: a non-nil symbol that is not the reserved nil/t/_ spelling.
def xae_t12_binder_p(b) -> bool:
    return (
        (
            (
                lambda s:
                    (
                        al_bool((not al_equal(s, "t"))) and
                        (al_bool((not al_equal(s, "_"))) and al_bool((not al_equal(s, "nil"))))
                    )
            )(string_downcase(str(b)))
            if (not (b is None))
            else None
        )
        if symbolp(b)
        else None
    )

# Shape-only refinement test for the `!`-annotation pre-pass, which has no declaration scope to consult.
def xae_t12_refine_shape_p(texpr) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                xae_t12_all_pairs_p(tail(tail(texpr)))
                                if al_truthy(xae_t12_binder_p(head(tail(texpr))))
                                else None
                            )
                            if (not al_truthy(xae_t12_refine_bad_head_p(string_downcase(str(head(texpr))))))
                            else None
                        )
                        if (not al_truthy(xae_sym_bang_p(head(texpr))))
                        else None
                    )
                    if (not (head(texpr) is None))
                    else None
                )
                if symbolp(head(texpr))
                else None
            )
            if (xae_proper_list_len_loop(texpr, 0) >= 3)
            else None
        )
        if pairp(texpr)
        else None
    )

# True when a refinement head names a non-parameterized type: an atomic builtin, a 0-arity user type, or
# another refinement alias.  This is what tells `(i64 p (>= p 0))` apart from `(Map2 k (list v))`.
def xae_t12_refine_base_p(hd, smap, tpset) -> bool:
    s = string_downcase(str(hd))
    return (
        al_or(
            xae_atomic_type_sym_p(hd),
            lambda: (
                lambda ar:
                    (al_bool((not (ar is None))) and al_bool(al_num_eq(ar, 0)))
            )(xae_lookup_tdecl_arity(s, smap))
        )
        if (not (s in tpset))
        else None
    )

# Recognizes a Wave-T12 refinement type expression `(Base b p1 ...)` in a declaration scope.
def xae_t12_refine_p(texpr, smap, tpset) -> bool:
    return (
        xae_t12_refine_base_p(head(texpr), smap, tpset)
        if al_truthy(xae_t12_refine_shape_p(texpr))
        else None
    )

# True when a refinement as WRITTEN in a scope binds a name of the scope's generic type parameters `tpset`. The guide
# requires a binder that names no type or type parameter, and the compiler's `xa-ref-spec-kind` reads such a spec as
# the type application it spells, so `(i64 a (even-p a))` under `(def (f a) ...)` is no refinement of `i64`. Only the
# written annotation is tested: an alias body expanded into the scope keeps its own binder (`p` of
# `(type Even (i64 p ...))` beside `(def (g p) ...)`).
def xae_t12_binder_tp_p(texpr, smap, tpset) -> bool:
    return (
        al_bool((string_downcase(str(head(tail(texpr)))) in tpset))
        if al_truthy(xae_t12_refine_p(texpr, smap, tpset))
        else None
    )

# Rejects a written annotation whose refinement binder is a type parameter of its scope with the compiler's own
# diagnostic for the type application it spells.
def xae_t12_chk_binder_tp(texpr, smap, tpset):
    if al_truthy(xae_t12_binder_tp_p(texpr, smap, tpset)):
        return xae_t12_raise_tapp(texpr, smap)
    else:
        return True

# Raises the compiler's arity diagnostic for a refinement-shaped `(Base b pred ...)` read as the type application of
# its 0-arity base, which names a type alias (`Type alias pos ...`) or any other type (`Type i64 ...`).
def xae_t12_raise_tapp(texpr, smap):
    b = string_downcase(str(head(texpr)))
    return xae_raise(("Type error: Type " + ("" if (xae_lookup_alias(b, smap) is None) else "alias ") + b + " expects 0 type arguments, got " + str(xae_proper_list_len_loop(tail(texpr), 0))))

# `xae-t12-chk-binder-tp` for an annotation validated under `tpset`, which for a non-generic definition is the implicit
# scope of every generic struct and ADT parameter (`__all_tparams`): such a name is no type parameter of the
# definition, so the compiler reads `(i64 E (> E 0))` there as a refinement. The exact per-declaration scopes are
# checked over the whole program by `xae-t12-sc-walk`.
def xae_t12_chk_binder_tp_own(texpr, smap, tpset):
    if (al_truthy(xae_t12_binder_tp_p(texpr, smap, tpset)) and
        (not (string_downcase(str(head(tail(texpr)))) in al_map_get_or(smap, sym("__all_tparams"), {})))):
        return xae_t12_chk_binder_tp(texpr, smap, tpset)
    else:
        return True

# Substitutes a refinement binder throughout a predicate expression, leaving quoted and vector-literal data untouched.
def xae_t12_subst_sym(e, from_: str, to):
    if (symbolp(e) and (not (e is None)) and al_equal(string_downcase(str(e)), from_)):
        return to
    elif (pairp(e) and
        symbolp(head(e)) and
        (not (head(e) is None)) and
        al_truthy((
            lambda hs:
                (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit"))
        )(string_downcase(str(head(e)))))):
        return e
    elif pairp(e):
        return cons(xae_t12_subst_sym(head(e), from_, to), xae_t12_subst_sym(tail(e), from_, to))
    else:
        return e

# True when a predicate holds a binding, clause, template or definition form outside quoted data: such a form has
# datum, pattern, binder or type positions where a plain rename of the binder rewrites what is not a reference.
def xae_t12_structured_p(stk) -> bool:
    if (not pairp(stk)):
        return None
    else:
        x = head(stk)
        hs = (
            string_downcase(str(head(x)))
            if (pairp(x) and symbolp(head(x)) and (not (head(x) is None)))
            else ""
        )
        if (not pairp(x)):
            return xae_t12_structured_p(tail(stk))
        elif (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
            return xae_t12_structured_p(tail(stk))
        elif (al_equal(hs, "let") or
            al_equal(hs, "let*") or
            al_equal(hs, "par-let") or
            al_equal(hs, "lambda") or
            al_equal(hs, "bind") or
            al_equal(hs, "mv-let") or
            al_equal(hs, "case") or
            al_equal(hs, "cond") or
            al_equal(hs, "match") or
            al_equal(hs, "recv-match") or
            al_equal(hs, "quasiquote") or
            al_equal(hs, "def") or
            al_equal(hs, "def-") or
            al_equal(hs, "defun") or
            al_equal(hs, "defun-local") or
            al_equal(hs, "defmacro")):
            return True
        else:
            return xae_t12_structured_p(xae_t12_push_elems(x, tail(stk)))

# Pushes every element of a (possibly dotted) list onto a worklist, a dotted tail as one more element.
def xae_t12_push_elems(xs, stk):
    if pairp(xs):
        return xae_t12_push_elems(tail(xs), cons(head(xs), stk))
    elif (xs is None):
        return stk
    else:
        return cons(xs, stk)

# True when a symbol named `nm` occurs anywhere in `e` (quoted data included, which only makes the test stricter).
def xae_t12_mentions_p(e, nm: str) -> bool:
    if (symbolp(e) and (not (e is None))):
        return al_equal(string_downcase(str(e)), nm)
    elif pairp(e):
        return al_or(xae_t12_mentions_p(head(e), nm), lambda: xae_t12_mentions_p(tail(e), nm))
    else:
        return None

# Rewrites one predicate onto `to`. Renaming the binder keeps a plain call or operator predicate exactly as written
# (and so its contract message), but two shapes bind the binder with a `let` instead, the capture-avoiding form the
# compiler always emits: a predicate that already mentions `to` would capture the renamed binder (`(let ((x 1)) (= p
# x))` on a parameter `x` became the tautology `(= x x)`), and a structured one would have a `case` key, a `match`
# constructor or a type annotation renamed (`(case p ((p) t) ...)` keyed on `x` inverted the contract).
def xae_t12_rebind_pred(e, from_: str, to):
    if ((symbolp(to) and
            (not (to is None)) and
            (not al_equal(from_, string_downcase(str(to)))) and
            al_truthy(xae_t12_mentions_p(e, string_downcase(str(to))))) or
        al_truthy(xae_t12_structured_p([e]))):
        return [sym("let"), [[string_to_symbol(from_), to]], e]
    else:
        return xae_t12_subst_sym(e, from_, to)

# Rewrites every predicate of a refinement's predicate list onto `to`.
def xae_t12_subst_preds(ps, from_: str, to, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        return xae_t12_subst_preds(tail(ps), from_, to, cons(xae_t12_rebind_pred(head(ps), from_, to), acc))

# Head of a chain level kept inside an expanded refinement: `(__xa_t12_lvl b p ...)` holds an inner alias's
# predicates under that alias's OWN binder `b`, as the compiler's per-level `(binder . predicates)` lists do.
def xae_t12_lvl_p(e) -> bool:
    return (
        pairp(e) and
        (
            symbolp(head(e)) and
            (
                al_bool((not (head(e) is None))) and
                (
                    al_equal(string_downcase(str(head(e))), "__xa_t12_lvl") and
                    (pairp(tail(e)) and (symbolp(head(tail(e))) and al_bool((not (head(tail(e)) is None)))))
                )
            )
        )
    )

# Merges an expanded base into one refinement: a refined base contributes its chain levels first, each under its own
# binder, so a chained alias reads as the conjunction of the whole chain with the outermost clause last. Renaming a
# base's predicates onto this binder put them in its scope: `(type StartsA (NonEmpty len ...))` made `NonEmpty`'s
# `(len s)` call the checked string, trapping "Not callable" on valid data and hiding the call from the R2 check.
def xae_t12_refine_merge(eb, b, preds, smap, tpset):
    if al_truthy(xae_t12_refine_p(eb, smap, tpset)):
        return cons(
            head(eb),
            cons(b, append(xae_t12_base_lvls(tail(tail(eb)), head(tail(eb)), None, None), preds))
        )
    else:
        return cons(eb, cons(b, preds))

# Chain levels of an expanded refined base: its own levels as they are, then its outermost predicates gathered into
# one level under its binder `bb`.
def xae_t12_base_lvls(ps, bb, lacc, pacc):
    if (not pairp(ps)):
        return reverse((lacc if (pacc is None) else cons(cons(sym("__xa_t12_lvl"), cons(bb, reverse(pacc))), lacc)))
    elif al_truthy(xae_t12_lvl_p(head(ps))):
        return xae_t12_base_lvls(tail(ps), bb, cons(head(ps), lacc), pacc)
    else:
        return xae_t12_base_lvls(tail(ps), bb, lacc, cons(head(ps), pacc))

# Validates a refinement in a type position: its base must be a legal non-parameterized type, and at least one
# predicate must be present (the shape test already requires each to be a pair).
def xae_t12_validate_refine(texpr, smap, tpset, effset):
    xae_validate_type_expr(head(texpr), smap, tpset, effset, None, None)
    if pairp(tail(tail(texpr))):
        return True
    else:
        return xae_raise(("Type error: refinement " + xae_format_sexp(texpr) + " needs at least one predicate"))

# Module-pass check that a refinement head names a non-parameterized type, given the module rewriter's own
# arity maps.  It is what keeps `(Pair2 k (list v))` on a two-parameter type from reading as a refinement.
def xae_t12_mod_refine_base_arity_p(hd, typs, aliases, modmap, tpset) -> bool:
    s = string_downcase(str(hd))
    return (
        al_or(
            xae_atomic_type_sym_p(hd),
            lambda: (
                lambda ar:
                    (al_bool((not (ar is None))) and al_bool(al_num_eq(ar, 0)))
            )(xae_mod_lookup_type_arity(s, typs, aliases, modmap))
        )
        if (not (s in tpset))
        else None
    )

# Same check against a module rewrite env, for the type and macro-template rewriters, the top-level types (slot 12)
# included so a top-level refined base or two-parameter type is classified as the compiler does. The caller gates
# this behind the cheap shape test, so the arity maps are only built for refinement-shaped nodes.
def xae_t12_mod_refine_base_p(hd, tpset, env) -> bool:
    return xae_t12_mod_refine_base_arity_p(hd, map_merge(al_vec_get_or(env, 12, {}), xae_mod_all_types_map(env)), al_at(env, 5), al_at(env, 6), tpset)

# Cheap pre-test before any alias expansion: only a refinement expression itself, or a symbol naming a
# non-generic alias, can expand into a refinement.  Every other annotation is left alone so a malformed one
# keeps reporting its own diagnostic, in its own order.
def xae_t12_maybe_refined_p(texpr, smap, tpset) -> bool:
    return al_or(
        xae_t12_refine_p(texpr, smap, tpset),
        lambda: (
            (
                (
                    (
                        (
                            lambda arec:
                                (al_bool((not (arec is None))) and al_bool((al_at(arec, 0) is None)))
                        )(xae_lookup_alias(string_downcase(str(texpr)), smap))
                        if (not (string_downcase(str(texpr)) in tpset))
                        else None
                    )
                    if (not al_truthy(xae_sym_bang_p(texpr)))
                    else None
                )
                if (not (texpr is None))
                else None
            )
            if symbolp(texpr)
            else None
        )
    )

# Expands a surface type and, when it refines a base type, reports (binder-name . predicates); nil otherwise.
def xae_t12_refine_of(texpr, smap, tpset):
    if (not al_truthy(xae_t12_maybe_refined_p(texpr, smap, tpset))):
        return None
    else:
        et = xae_expand_type(texpr, smap, tpset, {}, {})
        if al_truthy(xae_t12_refine_p(et, smap, tpset)):
            return cons(string_downcase(str(head(tail(et)))), tail(tail(et)))
        else:
            return None

# Refinement predicates of a type annotation rewritten onto a concrete name: a parameter, a field, `result`,
# or a nullable `(? T)` wrapper (enforced whenever the value is non-nil).
def xae_t12_preds_for(texpr, smap, tpset, to):
    if (pairp(texpr) and
        symbolp(head(texpr)) and
        (not (head(texpr) is None)) and
        al_equal(string_downcase(str(head(texpr))), "?") and
        pairp(tail(texpr)) and
        (tail(tail(texpr)) is None)):
        inner = xae_t12_preds_for(head(tail(texpr)), smap, tpset, to)
        if (inner is None):
            return None
        else:
            return [[sym("if"), [sym("null"), to], True, xae_t12_conj(inner)]]
    else:
        r = xae_t12_refine_of(texpr, smap, tpset)
        if (r is None):
            rp = xae_t15_rec_refine_preds(texpr, smap, tpset, to)
            if (rp is None):
                return xae_t12e_ctr_preds_for(texpr, smap, tpset, to, {})
            else:
                return rp
        else:
            return xae_t12_lvl_preds(tail(r), head(r), to, None)

# Rewrites a refinement's predicates onto `to`: a chain level's from that level's own binder, the outermost ones
# from `b`, so no level is ever rebound under another level's binder.
def xae_t12_lvl_preds(ps, b: str, to, acc):
    if (not pairp(ps)):
        return reverse(acc)
    elif al_truthy(xae_t12_lvl_p(head(ps))):
        return xae_t12_lvl_preds(tail(ps), b, to, xae_rev_append(
            xae_t12_subst_preds(tail(tail(head(ps))), string_downcase(str(head(tail(head(ps))))), to, None),
            acc
        ))
    else:
        return xae_t12_lvl_preds(tail(ps), b, to, cons(xae_t12_rebind_pred(head(ps), b, to), acc))

# One `(let ((b to)) p ...)` form per chain level of a refinement's predicate list, the outermost level last: the
# capture-free shape the use-site hygiene scan reads, each level under its own binder exactly as the compiler's.
def xae_t12_lvl_lets(ps, b: str, to, acc, outer):
    if (not pairp(ps)):
        return reverse(
            (
                acc
                if (outer is None)
                else cons(cons(sym("let"), cons([[string_to_symbol(b), to]], reverse(outer))), acc)
            )
        )
    elif al_truthy(xae_t12_lvl_p(head(ps))):
        return xae_t12_lvl_lets(tail(ps), b, to, cons(cons(sym("let"), cons([[head(tail(head(ps))), to]], tail(tail(head(ps))))), acc), outer)
    else:
        return xae_t12_lvl_lets(tail(ps), b, to, acc, cons(head(ps), outer))

# Conjoins a refinement's predicates into one expression (implicit conjunction), or nil when there are none.
def xae_t12_conj(ps):
    if (ps is None):
        return None
    elif (tail(ps) is None):
        return head(ps)
    else:
        return cons(sym("and"), ps)

# Collects refinement predicates for every slot of a multi-value `(values T0 T1 ...)` return annotation.
def xae_t12_values_ret_preds(slots, idx: int, smap, tpset, acc):
    if (not pairp(slots)):
        return reverse(acc)
    else:
        rsym = (sym("result") if al_num_eq(idx, 0) else string_to_symbol(("__xa_cr" + str(idx))))
        ps = xae_t12_preds_for(head(slots), smap, tpset, rsym)
        return xae_t12_values_ret_preds(tail(slots), al_wrap((idx + 1)), smap, tpset, xae_rev_append(ps, acc))

# Splits a refinement return annotation (`-> Port`, `-> (? Port)`, `-> (values Port ...)`, or inline) into its
# base type and the conjunction of its predicates over `result` / `__xa_cr<k>`; nil when unrefined.
def xae_t12_ret_refine(rawret, smap, tpset):
    if (pairp(rawret) and
        symbolp(head(rawret)) and
        (not (head(rawret) is None)) and
        al_equal(string_downcase(str(head(rawret))), "values") and
        pairp(tail(rawret))):
        vps = xae_t12_values_ret_preds(tail(rawret), 0, smap, tpset, None)
        if (vps is None):
            return None
        else:
            return cons(rawret, xae_t12_conj(vps))
    else:
        ps = xae_t12_preds_for(rawret, smap, tpset, sym("result"))
        if (ps is None):
            return None
        else:
            return cons(
                (head(rawret) if al_truthy(xae_t12_refine_p(rawret, smap, tpset)) else rawret),
                xae_t12_conj(ps)
            )

# Enforces a typed `let` / `let*` / `bind` binder's refinement predicate under `--check-contracts`.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t12_check_typed_binder(lhs, lenv: XaeLenv, genv, who: str):
    if (al_truthy(xae_genv_ctr(genv)) and
        pairp(lhs) and
        symbolp(head(lhs)) and
        (not (head(lhs) is None)) and
        pairp(tail(lhs)) and
        (tail(tail(lhs)) is None)):
        smap = xae_genv_structs(genv)
        tsent = xae_lenv_find(sym("__xa_tscope"), lenv)
        tpset = ({} if (tsent is None) else head(tail(tsent)))
        ps = xae_t12_preds_for(head(tail(lhs)), smap, tpset, head(lhs))
        if (ps is None):
            return (True, genv)
        else:
            return xae_check_contract_list(ps, lenv, genv, who, who)
    else:
        return (True, genv)

# Enforces every refined typed binder of a `bind` / `mv-let` binder list under `--check-contracts`.
# !caps: (!io !fs !net !exec !actors !jit !try)
def xae_t12_check_bind_list(raw_vars, lenv: XaeLenv, genv, who: str):
    if ((not al_truthy(xae_genv_ctr(genv))) or (not pairp(raw_vars))):
        return (True, genv)
    else:
        _ok, ng = xae_t12_check_typed_binder(head(raw_vars), lenv, genv, who)
        return xae_t12_check_bind_list(tail(raw_vars), lenv, ng, who)

# Binds single or multi-value return slots (`result`, `__xa_cr1`, ...) into `call-lenv` for `ensures` checking.
def xae_t12_bind_ens_results(res, call_lenv: XaeLenv) -> XaeLenv:
    if al_truthy(xae_mvp(res)):
        return xae_t12_bind_ens_slots(tail(res), 0, call_lenv)
    else:
        return cons(cons(sym("result"), xae_single(res)), call_lenv)

# Helper binding positional multi-value slots into `env` for `ensures` evaluation.
def xae_t12_bind_ens_slots(vals, idx: int, env: XaeLenv) -> XaeLenv:
    if (not pairp(vals)):
        return env
    else:
        rsym = (sym("result") if al_num_eq(idx, 0) else string_to_symbol(("__xa_cr" + str(idx))))
        return xae_t12_bind_ens_slots(tail(vals), al_wrap((idx + 1)), cons(cons(rsym, head(vals)), env))

# Conjoins the predicates of a refined type heading a two-element `-> (T pred)` return ahead of its inline predicate,
# given the `(base . pred)` split of that return, and strips the refinement off the base: `-> (Port (< result 100))`
# checks `Port` as well, as the compiler's `xa-ref-rw-ret` does, where only the inline bound was checked and `(f 0)`
# passed `--check-contracts`. The head may be any refined type, an inline spec `(i64 q (> q 0))` or a nullable
# `(? Even)` / `(? (i64 q ...))` included: those were left out, so their predicates were silently dropped.
def xae_t12_ret_alias2(rp, smap, tpset):
    if (tail(rp) is None):
        return rp
    else:
        ps = xae_t12_preds_for(head(rp), smap, tpset, sym("result"))
        if (ps is None):
            return rp
        else:
            return cons(xae_t12_unrefine(head(rp), smap), xae_t12_conj(append(ps, [tail(rp)])))

# A type expression with every refinement replaced by its base type, at any depth: the type a trait or impl
# signature check compares, since the compiler desugars `(x Port)` and `(x (i64 r (> r 0)))` to an `i64` parameter
# plus a contract before it compares an impl against its trait. A `fn` parameter list is a list of types, never
# itself a refinement (`(i64 str (list i64))` only looks like one).
def xae_t12_unrefine(ty, smap):
    if (not pairp(ty)):
        return ty
    elif al_truthy(xae_t12_refine_p(ty, smap, {})):
        return xae_t12_unrefine(head(ty), smap)
    elif (symbolp(head(ty)) and
        (not (head(ty) is None)) and
        pairp(tail(ty)) and
        pairp(head(tail(ty))) and
        al_truthy((lambda h: (al_equal(h, "fn") or al_equal(h, "function")))(string_downcase(str(head(ty)))))):
        return cons(
            head(ty),
            cons(
                xae_t12_unrefine_list(head(tail(ty)), smap, None),
                xae_t12_unrefine_list(tail(tail(ty)), smap, None)
            )
        )
    else:
        return xae_t12_unrefine_list(ty, smap, None)

# Spine walk of `xae-t12-unrefine` over the elements of one type expression (a dotted tail is kept as it is).
def xae_t12_unrefine_list(xs, smap, acc):
    if pairp(xs):
        return xae_t12_unrefine_list(tail(xs), smap, cons(xae_t12_unrefine(head(xs), smap), acc))
    else:
        return xae_rev_onto(acc, xs)

# Constructor `requires` clauses for a declaration's fields: each refined field's predicates rewritten onto that
# field's own constructor parameter, in field order.
def xae_t12_field_reqs(raw_fields, fields, smap, tpset):
    if ((not pairp(raw_fields)) or (not pairp(fields))):
        return None
    else:
        return append(
            (
                xae_t12_preds_for(head(tail(head(raw_fields))), smap, tpset, head(fields))
                if (pairp(head(raw_fields)) and pairp(tail(head(raw_fields))))
                else None
            ),
            xae_t12_field_reqs(tail(raw_fields), tail(fields), smap, tpset)
        )

# Per-field `requires` clauses for the generated functional updaters, rewritten onto the updater's reserved
# `__xa_snv` parameter (the compiler's name): a user-visible `nv` was captured by a field predicate calling `nv`.
def xae_t12_field_upd_reqs(raw_fields, smap, tpset):
    if (not pairp(raw_fields)):
        return None
    else:
        return cons(
            (
                xae_t12_preds_for(head(tail(head(raw_fields))), smap, tpset, sym("__xa_snv"))
                if (pairp(head(raw_fields)) and pairp(tail(head(raw_fields))))
                else None
            ),
            xae_t12_field_upd_reqs(tail(raw_fields), smap, tpset)
        )

# Lexical environment a generated struct or ADT helper closes over: the declaration's type parameters as the
# `__xa_tscope` a generic definition's closure carries, so a field invariant's `(lambda ((y E)) ...)` validates `E` as
# the parameter under `--check-contracts` instead of failing "unknown type e"; nil for a non-generic declaration.
def xae_t12_tscope(tpset):
    if al_num_eq(al_len(tpset), 0):
        return None
    else:
        return [cons(sym("__xa_tscope"), cons(tpset, {}))]

# Base type of a refined annotation: its alias-expanded form with every refinement stripped, a `(struct X)` read as `X`.
def xae_t12_base_type(texpr, smap, tpset):
    return xae_type_unstruct(xae_t12_unrefine(xae_expand_type(texpr, smap, tpset, {}, {}), smap))

# Desugars one trait method signature's refinements into the contract clauses the trait carries onto every impl of the
# method, overriding or inheriting, as the compiler's `xa-ref-rw-trait` does: a refined `(x T)` parameter keeps its base
# type plus a `(requires pred)` clause, a refined return (`-> Even`, `-> (i64 r (> r 0))`, a two-element `-> (Even pred)`)
# its base type plus an `(ensures pred)` clause, ahead of the method's own contracts. Returns `#(params ret contracts)`.
# Comparing the impl with the refined types left the predicates out: `(y (i64 p (> p 0)))` and `-> Even` were accepted
# and silently dropped under `--check-contracts` while every compiled build rejected the impl.
def xae_t12_trait_sig(params, ret, ctrs, smap, tpset):
    ps, reqs = xae_t12_trait_params(params, smap, tpset, None, None)
    rr = xae_t12_trait_ret(ret, smap, tpset)
    return [
        ps,
        (ret if (rr is None) else head(rr)),
        append(reqs, append((None if (rr is None) else [[sym("ensures"), tail(rr)]]), ctrs))
    ]

# Parameters of a trait method with each refined `(x T)` entry at its base type, and a `(requires p)` clause for every
# predicate of each refined entry, in order. Any other entry stays verbatim for the parameter checks.
def xae_t12_trait_params(ps, smap, tpset, pacc, racc):
    if (not pairp(ps)):
        return (reverse(pacc), reverse(racc))
    else:
        p = head(ps)
        preds = (
            xae_t12_preds_for(head(tail(p)), smap, tpset, head(p))
            if (pairp(p) and
                symbolp(head(p)) and
                (not (head(p) is None)) and
                pairp(tail(p)) and
                (tail(tail(p)) is None))
            else None
        )
        if (preds is None):
            return xae_t12_trait_params(tail(ps), smap, tpset, cons(p, pacc), racc)
        else:
            return xae_t12_trait_params(tail(ps), smap, tpset, cons([head(p), xae_t12_base_type(head(tail(p)), smap, tpset)], pacc), xae_t12_reqs_onto(preds, racc))

# Pushes one `(requires p)` clause per predicate onto a reversed clause list.
def xae_t12_reqs_onto(ps, acc):
    if (not pairp(ps)):
        return acc
    else:
        return xae_t12_reqs_onto(tail(ps), cons([sym("requires"), head(ps)], acc))

# Base type and `result` predicate of a refined trait method return, the split the compiler's `xa-ref-trait-ret` makes: a
# refined alias or inline spec, or a two-element `(T pred)` over a refined type `T` (an alias, an inline spec or a
# nullable `(? ...)` of either) whose `pred` is a call form or `result` (`xae-split-ret-refinement-tp`); nil for any
# other return, a plain two-element `(T pred)` and an ill-formed `(Even b)` included, which stay in the signature as
# written.
def xae_t12_trait_ret(ret, smap, tpset):
    rr = xae_t12_ret_refine(ret, smap, tpset)
    if (not (rr is None)):
        return cons(xae_t12_base_type(ret, smap, tpset), tail(rr))
    elif (pairp(ret) and
        al_num_eq(xae_proper_list_len_loop(ret, 0), 2) and
        (not (head(ret) is None)) and
        al_truthy(xae_t12_ret_pred_form_p(head(tail(ret)), smap, tpset))):
        aps = xae_t12_preds_for(head(ret), smap, tpset, sym("result"))
        if (aps is None):
            return None
        else:
            return cons(xae_t12_base_type(head(ret), smap, tpset), xae_t12_conj(append(aps, [head(tail(ret))])))
    else:
        return None

# True when the second element `p0` of a two-element `(T p0)` return can be its predicate, as
# `xae-split-ret-refinement-tp` splits one: a call form, never a quoted datum `'foo` (a singleton type), or the bare
# `result` unless a type parameter or a 0-arity type of that name hides it.
def xae_t12_ret_pred_form_p(p0, smap, tpset) -> bool:
    return (
        True
        if (pairp(p0) and (not al_truthy(xae_t12_quote_type_p(p0))))
        else (
            (
                (
                    lambda ar:
                        (al_bool((ar is None)) or al_bool((not al_num_eq(ar, 0))))
                )(xae_lookup_tdecl_arity("result", smap))
                if (not ("result" in tpset))
                else None
            )
            if al_eq(p0, sym("result"))
            else None
        )
    )

# True when a lowercase name is one of a closed union's singleton members.
def xae_t12_mem_p(s: str, mems) -> bool:
    return ((True if al_equal(head(mems), s) else xae_t12_mem_p(s, tail(mems))) if pairp(mems) else None)

# Seed a string membership map from `keys` for O(N) missing-member scanning.
# local
def xae_t12_key_set(ks, m):
    if (not pairp(ks)):
        return m
    else:
        return xae_t12_key_set(tail(ks), map_put(m, head(ks), True))

# Map-backed O(N) loop collecting uncovered singleton union members in declaration order.
# local
def xae_t12_missing_set(mems, kset, acc):
    if (not pairp(mems)):
        return reverse(acc)
    elif (head(mems) in kset):
        return xae_t12_missing_set(tail(mems), kset, acc)
    else:
        return xae_t12_missing_set(tail(mems), kset, cons(head(mems), acc))

# Members of a closed union that no `case` arm key covers, in declaration order.
def xae_t12_missing(mems, keys, acc):
    return xae_t12_missing_set(mems, xae_t12_key_set(keys, {}), acc)

# Collect `'member` chunks in O(N) time for singleton union formatting.
# local
def xae_t12_mems_chunks(mems, acc):
    if (not pairp(mems)):
        return reverse(acc)
    else:
        return xae_t12_mems_chunks(tail(mems), cons(("'" + head(mems)), acc))

# Renders a singleton member list as the `'get | 'post` spelling used in every T12 case diagnostic.
def xae_t12_mems_name(mems, acc: str) -> str:
    joined = string_join(xae_t12_mems_chunks(mems, None), " | ")
    if al_equal(acc, ""):
        return joined
    elif al_equal(joined, ""):
        return acc
    else:
        return (acc + " | " + joined)

# Collects the singleton member names of a closed union, or nil when any member is not a singleton (a mixed
# union such as `(or 'ok str)` is deliberately not exhaustiveness-checked).
def xae_t12_singleton_members(ms, acc):
    if (not pairp(ms)):
        return reverse(acc)
    elif (not al_truthy(xae_t12_quote_type_p(head(ms)))):
        return None
    else:
        nm = xae_t12_singleton_name(head(ms))
        if (nm is None):
            return None
        else:
            return xae_t12_singleton_members(tail(ms), cons(nm, acc))

# Static type of an already-expanded annotation for the T12 audits in O(N) without re-expanding nested containers.
# local
def xae_t12_static_ty_exp(et, noms):
    if al_truthy(xae_t12_quote_type_p(et)):
        nm = xae_t12_singleton_name(et)
        if (nm is None):
            return None
        else:
            return cons(sym("syms"), [nm])
    elif (pairp(et) and symbolp(head(et)) and (not (head(et) is None))):
        hd = string_downcase(str(head(et)))
        if al_equal(hd, "or"):
            ms = xae_t12_singleton_members(tail(et), None)
            if (ms is None):
                nm = xae_t12_union_nom(tail(et), noms)
                if (nm is None):
                    return None
                else:
                    return cons(sym("nom"), nm)
            else:
                return cons(sym("syms"), ms)
        elif (al_equal(hd, "?") and pairp(tail(et)) and (tail(tail(et)) is None)):
            in_ = xae_t12_static_ty_exp(head(tail(et)), noms)
            if (in_ is None):
                return None
            else:
                return cons(sym("opt"), in_)
        elif ((al_equal(hd, "list") or al_equal(hd, "vec") or al_equal(hd, "pvec")) and pairp(tail(et))):
            el = xae_t12_static_ty_exp(head(tail(et)), noms)
            if (el is None):
                return None
            else:
                return cons(sym("cont"), el)
        elif (al_equal(hd, "pair") and
            pairp(tail(et)) and
            pairp(tail(tail(et))) and
            (tail(tail(tail(et))) is None)):
            a = xae_t12_static_ty_exp(head(tail(et)), noms)
            b = xae_t12_static_ty_exp(nth(2, et), noms)
            if ((a is None) and (b is None)):
                return None
            else:
                return cons(sym("pair"), cons(a, b))
        else:
            return None
    elif (symbolp(et) and (not (et is None)) and (string_downcase(str(et)) in noms)):
        return cons(sym("nom"), string_downcase(str(et)))
    else:
        return None

# Static type of one annotation for the T12 audits, expanding aliases once at entry.
def xae_t12_static_ty(texpr, smap, tpset, noms):
    return xae_t12_static_ty_exp(xae_expand_type(texpr, smap, tpset, {}, {}), noms)

# First declared struct or ADT member of a closed union, so narrowing a union away is not a back door into a
# struct value: the store seal fires on `(or Pt1 Pt2)` exactly as it does on `Pt1`.
def xae_t12_union_nom(ms, noms):
    if (not pairp(ms)):
        return None
    elif (symbolp(head(ms)) and (not (head(ms) is None)) and (string_downcase(str(head(ms))) in noms)):
        return string_downcase(str(head(ms)))
    else:
        return xae_t12_union_nom(tail(ms), noms)

def xae_t12_case_keys(cls, acc, dflt):
    if (not pairp(cls)):
        return (reverse(acc), dflt)
    else:
        cl = head(cls)
        if (not pairp(cl)):
            return xae_t12_case_keys(tail(cls), acc, dflt)
        else:
            chd = head(cl)
            if (symbolp(chd) and
                (not (chd is None)) and
                al_truthy((lambda s: (al_equal(s, "else") or al_equal(s, "t")))(string_downcase(str(chd))))):
                return xae_t12_case_keys(tail(cls), acc, True)
            elif (pairp(chd) and al_truthy(xae_case_proper_p(chd))):
                return xae_t12_case_keys(tail(cls), xae_rev_append(chd, acc), dflt)
            elif (chd is None):
                return xae_t12_case_keys(tail(cls), acc, dflt)
            else:
                return xae_t12_case_keys(tail(cls), cons(chd, acc), dflt)

# Rejects the `(quote s)` key spelling: `case` datums are unevaluated, so it compares against a two-element
# list and can never match the symbol the scrutinee holds.
def xae_t12_reject_quoted_key(k):
    nm = xae_t12_singleton_name(k)
    return xae_raise(("Type error: case key " + xae_format_sexp(k) + " never matches a symbol (case keys are unevaluated datums); write the bare key (" + ("sym" if (nm is None) else nm) + ")"))

# Checks each `case` key of a closed singleton-union scrutinee: non-members are unreachable and repeats are
# duplicates, whether they repeat across arms or inside one arm's key list. `open` (a catch-all over a lone
# singleton, matching the compiler's open dispatch) skips the reachability test but still rejects quoted
# and repeated keys.
def xae_t12_chk_case_keys(keys, mems, seen, open):
    if (not pairp(keys)):
        return True
    else:
        k = head(keys)
        if al_truthy(xae_t12_quote_type_p(k)):
            return xae_t12_reject_quoted_key(k)
        elif (al_truthy(open) and (not (symbolp(k) and (not (k is None))))):
            return xae_t12_chk_case_keys(tail(keys), mems, seen, open)
        elif (not (symbolp(k) and (not (k is None)))):
            return xae_raise(("Type error: unreachable case arm key " + xae_format_sexp(k) + ": not a member of " + xae_t12_mems_name(mems, "")))
        elif (string_downcase(str(k)) in seen):
            return xae_raise(("Type error: duplicate case arm key '" + string_downcase(str(k))))
        elif ((not al_truthy(open)) and (not al_truthy(xae_t12_mem_p(string_downcase(str(k)), mems)))):
            return xae_raise(("Type error: unreachable case arm key '" + string_downcase(str(k)) + ": not a member of " + xae_t12_mems_name(mems, "")))
        else:
            return xae_t12_chk_case_keys(tail(keys), mems, map_put(seen, string_downcase(str(k)), True), open)

# Lowercase names of the collected `case` keys, for the coverage comparison against the union's members.
def xae_t12_key_names(keys, acc):
    if (not pairp(keys)):
        return reverse(acc)
    else:
        return xae_t12_key_names(tail(keys), cons(string_downcase(str(head(keys))), acc))

# Full static audit of one `case` over a closed singleton union: key legality, then coverage when no default arm
# absorbs the remaining members. Declared 2+ member unions (`inf` = nil) keep reachability under a catch-all,
# while narrowed/inferred unions (`inf` = t) and lone singletons get the open scan.
def xae_t12_chk_case_arms(mems, cls, inf: bool):
    keys, dflt = xae_t12_case_keys(cls, None, None)
    xae_t12_chk_case_keys(keys, mems, {}, ((inf if al_truthy(inf) else al_bool((not pairp(tail(mems))))) if al_truthy(dflt) else None))
    if al_truthy(dflt):
        return True
    else:
        miss = xae_t12_missing(mems, xae_t12_key_names(keys, None), None)
        if (miss is None):
            return True
        else:
            return xae_raise(("Type error: non-exhaustive case over " + xae_t12_mems_name(mems, "") + ": missing " + xae_t12_mems_name(miss, "")))

# Looks up the audited static type a name carries in the current scope, or nil for anything untracked.
def xae_t12_env_ty(x, env):
    if (symbolp(x) and (not (x is None))):
        return env.get(string_downcase(str(x)))
    else:
        return None

# Drops one member name from a closed singleton member list.
def xae_t12_drop_mem(nm: str, mems, acc):
    if (not pairp(mems)):
        return reverse(acc)
    elif al_equal(head(mems), nm):
        return xae_t12_drop_mem(nm, tail(mems), acc)
    else:
        return xae_t12_drop_mem(nm, tail(mems), cons(head(mems), acc))

# Extracts `(var-key . sym-name)` from an `(eq x 's)` / `(equal 's x)` test, else nil.
def xae_t12_eq_pair(args):
    if (not (pairp(args) and pairp(tail(args)) and (tail(tail(args)) is None))):
        return None
    else:
        a = head(args)
        b = head(tail(args))
        an = (xae_t12_singleton_name(a) if al_truthy(xae_t12_quote_type_p(a)) else None)
        bn = (xae_t12_singleton_name(b) if al_truthy(xae_t12_quote_type_p(b)) else None)
        if ((an is None) and (not (bn is None)) and symbolp(a) and (not (a is None))):
            return cons(string_downcase(str(a)), bn)
        elif ((bn is None) and (not (an is None)) and symbolp(b) and (not (b is None))):
            return cons(string_downcase(str(b)), an)
        else:
            return None

# Narrows a closed singleton union (or optional wrapper around one) under an equality test and branch polarity.
def xae_t12_narrow_sym_ty(ty, nm: str, pol: bool):
    if (not pairp(ty)):
        return ty
    elif al_eq(head(ty), sym("opt")):
        in_ = xae_t12_narrow_sym_ty(tail(ty), nm, pol)
        if al_truthy(pol):
            return in_
        elif (in_ is None):
            return None
        else:
            return cons(sym("opt"), in_)
    elif (al_eq(head(ty), sym("syms")) or al_eq(head(ty), sym("syms-inf"))):
        ms = tail(ty)
        if al_truthy(pol):
            if al_truthy(xae_t12_mem_p(nm, ms)):
                return cons(sym("syms-inf"), [nm])
            else:
                return ty
        else:
            rest = xae_t12_drop_mem(nm, ms, None)
            if (rest is None):
                return ty
            else:
                return cons(sym("syms-inf"), rest)
    else:
        return ty

# Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
# local
def xae_t12_rev_prefix(cs, acc):
    if (not pairp(cs)):
        return acc
    else:
        return xae_t12_rev_prefix(tail(cs), cons(head(cs), acc))

# Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
# local
def xae_t12_push_pol(rcs, pol: bool, stk):
    if (rcs is None):
        return stk
    else:
        return xae_t12_push_pol(tail(rcs), pol, cons(cons(head(rcs), pol), stk))

# Explicit-stack worker applying flow-sensitive narrowing for `if`/`cond`/`and`/`or`/`not`/`null`/`eq`/`equal`.
# local
def xae_t12_narrow_work(stk, env):
    if ((stk is None) or al_num_eq(al_len(env), 0)):
        return env
    else:
        cond_e = head(head(stk))
        pol = tail(head(stk))
        rest = tail(stk)
        if (symbolp(cond_e) and (not (cond_e is None))):
            k = string_downcase(str(cond_e))
            ty = env.get(k)
            return xae_t12_narrow_work(rest, (
                map_put(env, k, tail(ty))
                if (al_truthy(pol) and pairp(ty) and al_eq(head(ty), sym("opt")))
                else env
            ))
        elif (not (pairp(cond_e) and symbolp(head(cond_e)) and (not (head(cond_e) is None)))):
            return xae_t12_narrow_work(rest, env)
        else:
            hn = string_downcase(str(head(cond_e)))
            args = tail(cond_e)
            if (hn in env):
                return xae_t12_narrow_work(rest, env)
            elif (al_equal(hn, "not") and pairp(args) and (tail(tail(cond_e)) is None)):
                return xae_t12_narrow_work(cons(cons(head(args), al_bool((not al_truthy(pol)))), rest), env)
            elif (al_equal(hn, "and") and al_truthy(pol)):
                return xae_t12_narrow_work(xae_t12_push_pol(xae_t12_rev_prefix(args, None), True, rest), env)
            elif (al_equal(hn, "or") and (not al_truthy(pol))):
                return xae_t12_narrow_work(xae_t12_push_pol(xae_t12_rev_prefix(args, None), None, rest), env)
            elif (al_equal(hn, "null") and
                pairp(args) and
                (tail(args) is None) and
                symbolp(head(args)) and
                (not (head(args) is None))):
                k = string_downcase(str(head(args)))
                ty = env.get(k)
                return xae_t12_narrow_work(rest, (
                    map_put(env, k, tail(ty))
                    if ((not al_truthy(pol)) and pairp(ty) and al_eq(head(ty), sym("opt")))
                    else env
                ))
            elif (al_equal(hn, "eq") or al_equal(hn, "equal")):
                pr = xae_t12_eq_pair(args)
                if (pr is None):
                    return xae_t12_narrow_work(rest, env)
                else:
                    ty = env.get(head(pr))
                    return xae_t12_narrow_work(rest, (env if (ty is None) else map_put(env, head(pr), xae_t12_narrow_sym_ty(ty, tail(pr), pol))))
            else:
                return xae_t12_narrow_work(rest, env)

# Applies flow-sensitive narrowing for unshadowed `if` / `cond` / `and` / `or` / `not` / `null` / `eq` / `equal` to `env`.
def xae_t12_narrow_env(cond_e, pol: bool, env):
    if al_num_eq(al_len(env), 0):
        return env
    else:
        return xae_t12_narrow_work([cons(cond_e, pol)], env)

# Finds the parameter index whose raw type equals generic type parameter `tp`, or -1.
def xae_t12_find_tparam_idx(ptys, tp: str, idx: int) -> int:
    if (not pairp(ptys)):
        return -1
    elif (symbolp(head(ptys)) and
        (not (head(ptys) is None)) and
        al_equal(string_downcase(str(head(ptys))), tp)):
        return idx
    else:
        return xae_t12_find_tparam_idx(tail(ptys), tp, al_wrap((idx + 1)))

# Resolves the audited static type of a scrutinee expression: a local variable, unshadowed container read,
# or unshadowed annotated/generic call.
def xae_t12_expr_ty(e, env, fsigs, smap, noms):
    if (symbolp(e) and (not (e is None))):
        return env.get(string_downcase(str(e)))
    elif (not (pairp(e) and symbolp(head(e)) and (not (head(e) is None)))):
        return None
    else:
        hn = string_downcase(str(head(e)))
        args = tail(e)
        if (hn in env):
            return None
        elif (al_equal(hn, "car") and pairp(args) and (tail(args) is None)):
            ct = xae_t12_expr_ty(head(args), env, fsigs, smap, noms)
            if (pairp(ct) and al_eq(head(ct), sym("cont"))):
                return tail(ct)
            elif (pairp(ct) and al_eq(head(ct), sym("pair"))):
                return head(tail(ct))
            else:
                return None
        elif (al_equal(hn, "cdr") and pairp(args) and (tail(args) is None)):
            ct = xae_t12_expr_ty(head(args), env, fsigs, smap, noms)
            if (pairp(ct) and al_eq(head(ct), sym("pair"))):
                return tail(tail(ct))
            else:
                return None
        elif ((al_equal(hn, "vec-ref") or al_equal(hn, "pvec-ref") or al_equal(hn, "at")) and pairp(args)):
            ct = xae_t12_expr_ty(head(args), env, fsigs, smap, noms)
            if (pairp(ct) and al_eq(head(ct), sym("cont"))):
                return tail(ct)
            else:
                return None
        elif (al_equal(hn, "nth") and pairp(args) and pairp(tail(args))):
            ct = xae_t12_expr_ty(head(tail(args)), env, fsigs, smap, noms)
            if (pairp(ct) and al_eq(head(ct), sym("cont"))):
                return tail(ct)
            else:
                return None
        elif (hn in fsigs):
            sig = fsigs.get(hn)
            tpset = al_at(sig, 0)
            ptys = al_at(sig, 1)
            rty = al_at(sig, 2)
            if (rty is None):
                return None
            elif (symbolp(rty) and (string_downcase(str(rty)) in tpset)):
                ix = xae_t12_find_tparam_idx(ptys, string_downcase(str(rty)), 0)
                if ((ix >= 0) and (ix < xae_proper_list_len_loop(args, 0))):
                    return xae_t12_expr_ty(nth(ix, args), env, fsigs, smap, noms)
                else:
                    return None
            else:
                return xae_t12_static_ty(rty, smap, tpset, noms)
        else:
            return None

# Collects raw parameter/return types of top-level function definitions for call-return auditing.
def xae_t12_collect_fsigs(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
            return xae_t12_collect_fsigs(tail(forms), acc)
        else:
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "progn") or al_equal(hn, "module")) and al_truthy(xae_case_proper_p(f))):
                return xae_t12_collect_fsigs(tail(forms), xae_t12_collect_fsigs(tail(f), acc))
            elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
                return xae_t12_collect_fsigs(tail(forms), xae_t12_collect_fsigs([nth(2, f)], acc))
            elif ((al_equal(hn, "def") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "defun-local")) and
                pairp(tail(f)) and
                pairp(tail(tail(f)))):
                hinfo = xae_parse_fn_hdr(head(tail(f)))
                fnm = string_downcase(str(al_at(hinfo, 0)))
                tpset = al_at(hinfo, 2)
                ptys = xae_t12_raw_param_tys(nth(2, f), None)
                rest = tail(tail(tail(f)))
                rty = (
                    head(tail(rest))
                    if (pairp(rest) and
                        symbolp(head(rest)) and
                        al_equal(string_downcase(str(head(rest))), "->") and
                        pairp(tail(rest)))
                    else None
                )
                return xae_t12_collect_fsigs(tail(forms), map_put(acc, fnm, [tpset, ptys, rty]))
            else:
                return xae_t12_collect_fsigs(tail(forms), acc)

# Extracts raw parameter type expressions (nil for untyped params) in positional order.
def xae_t12_raw_param_tys(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xae_t12_raw_param_tys(tail(ps), cons((head(tail(p)) if (pairp(p) and pairp(tail(p))) else None), acc))

# Walks a list of expressions for the T12 static audits.
def xae_t12_walk_list(xs, env, noms, smap, fsigs):
    if pairp(xs):
        xae_t12_walk(head(xs), env, noms, smap, fsigs)
        return xae_t12_walk_list(tail(xs), env, noms, smap, fsigs)
    else:
        return True

# Records one typed binder's audited static type, forgetting any outer name it shadows.
def xae_t12_bind_one(p, env, noms, smap, tpset):
    if (symbolp(p) and (not (p is None))):
        return map_put(env, string_downcase(str(p)), None)
    elif (pairp(p) and symbolp(head(p)) and (not (head(p) is None)) and pairp(tail(p))):
        return map_put(env, string_downcase(str(head(p))), xae_t12_static_ty(head(tail(p)), smap, tpset, noms))
    else:
        return env

# Extends a scope with every binder of a parameter or binder list, typed entries included.
def xae_t12_bind_params(ps, env, noms, smap, tpset):
    if (not pairp(ps)):
        return env
    else:
        return xae_t12_bind_params(tail(ps), xae_t12_bind_one(head(ps), env, noms, smap, tpset), noms, smap, tpset)

# Audits a `def`/`def-`/`defun`/`defun-local` body under a scope built from its typed parameters.
def xae_t12_walk_def(args, env, noms, smap, fsigs):
    if ((not pairp(args)) or (not pairp(tail(args)))):
        return True
    else:
        hinfo = xae_parse_fn_hdr(head(args))
        tpset = al_at(hinfo, 2)
        return xae_t12_walk_list(tail(tail(args)), xae_t12_bind_params(head(tail(args)), env, noms, smap, tpset), noms, smap, fsigs)

# Audits a `lambda` body under a scope extended with its own binders.
def xae_t12_walk_lambda(args, env, noms, smap, fsigs):
    if (not pairp(args)):
        return True
    else:
        return xae_t12_walk_list(tail(args), xae_t12_bind_params(head(args), env, noms, smap, {}), noms, smap, fsigs)

# Audits `let` / `let*` / `par-let`: sequential scope for `let*`, parallel scope for `let`/`par-let`.
def xae_t12_walk_let(hn, args, env, noms, smap, fsigs):
    if (not pairp(args)):
        return True
    elif al_equal(hn, "let*"):
        return xae_t12_walk_letstar_bnds(head(args), tail(args), env, noms, smap, fsigs)
    else:
        xae_t12_walk_bnd_inits(head(args), env, noms, smap, fsigs)
        return xae_t12_walk_list(tail(args), xae_t12_bind_bnds(head(args), env, noms, smap), noms, smap, fsigs)

# Walks `let*` bindings sequentially so each binding's static type is visible to later initializers.
def xae_t12_walk_letstar_bnds(bnds, body, env, noms, smap, fsigs):
    if (not pairp(bnds)):
        return xae_t12_walk_list(body, env, noms, smap, fsigs)
    else:
        b = head(bnds)
        if pairp(b):
            xae_t12_walk_list(tail(b), env, noms, smap, fsigs)
        else:
            True
        return xae_t12_walk_letstar_bnds(tail(bnds), body, (xae_t12_bind_one(head(b), env, noms, smap, {}) if pairp(b) else env), noms, smap, fsigs)

# Walks the initializer expressions of a binding list.
def xae_t12_walk_bnd_inits(bnds, env, noms, smap, fsigs):
    if (not pairp(bnds)):
        return True
    else:
        if pairp(head(bnds)):
            xae_t12_walk_list(tail(head(bnds)), env, noms, smap, fsigs)
        else:
            True
        return xae_t12_walk_bnd_inits(tail(bnds), env, noms, smap, fsigs)

# Extends a scope with every binding-list left-hand side, typed `(x T)` forms included.
def xae_t12_bind_bnds(bnds, env, noms, smap):
    if (not pairp(bnds)):
        return env
    else:
        return xae_t12_bind_bnds(tail(bnds), (xae_t12_bind_one(head(head(bnds)), env, noms, smap, {}) if pairp(head(bnds)) else env), noms, smap)

# Audits `bind` / `mv-let`: the producer in the outer scope, the body under the extended one.
def xae_t12_walk_bind(args, env, noms, smap, fsigs):
    if ((not pairp(args)) or (not pairp(tail(args)))):
        return True
    else:
        xae_t12_walk(head(tail(args)), env, noms, smap, fsigs)
        return xae_t12_walk_list(tail(tail(args)), xae_t12_bind_params(head(args), env, noms, smap, {}), noms, smap, fsigs)

# Walks only the bodies of clause lists whose binders this audit does not model, with a cleared scope so a
# pattern variable can never be mistaken for an outer binding.
def xae_t12_walk_cl_bodies(cls, env, noms, smap, fsigs, clear: bool):
    if (not pairp(cls)):
        return True
    else:
        if pairp(head(cls)):
            xae_t12_walk_list(tail(head(cls)), ({} if al_truthy(clear) else env), noms, smap, fsigs)
        else:
            True
        return xae_t12_walk_cl_bodies(tail(cls), env, noms, smap, fsigs, clear)

# Audits `if` with flow-sensitive narrowing on both branches without re-traversing nested `and`/`or` tests.
def xae_t12_walk_if(args, env, noms, smap, fsigs):
    if (not pairp(args)):
        return True
    else:
        c = head(args)
        has_t = pairp(tail(args))
        has_f = pairp(tail(tail(args)))
        m_t = (xae_t12_sc_match_p(c, True, env) if al_truthy(has_t) else None)
        m_f = (
            (xae_t12_sc_match_p(c, None, env) if al_truthy(has_f) else None)
            if (not al_truthy(m_t))
            else None
        )
        if al_truthy(m_t):
            et = xae_t12_walk_narrow(c, True, env, noms, smap, fsigs)
            xae_t12_walk(head(tail(args)), et, noms, smap, fsigs)
            if al_truthy(has_f):
                return xae_t12_walk(nth(2, args), xae_t12_narrow_env(c, None, env), noms, smap, fsigs)
            else:
                return True
        elif al_truthy(m_f):
            ef = xae_t12_walk_narrow(c, None, env, noms, smap, fsigs)
            if al_truthy(has_t):
                xae_t12_walk(head(tail(args)), xae_t12_narrow_env(c, True, env), noms, smap, fsigs)
            else:
                True
            return xae_t12_walk(nth(2, args), ef, noms, smap, fsigs)
        else:
            xae_t12_walk(c, env, noms, smap, fsigs)
            if al_truthy(has_t):
                xae_t12_walk(head(tail(args)), xae_t12_narrow_env(c, True, env), noms, smap, fsigs)
            else:
                True
            if al_truthy(has_f):
                return xae_t12_walk(nth(2, args), xae_t12_narrow_env(c, None, env), noms, smap, fsigs)
            else:
                return True

# Audits `cond` clauses sequentially, propagating negated test narrowings in O(N) without re-traversing `and`/`or`.
def xae_t12_walk_cond(cls, env, noms, smap, fsigs):
    if (not pairp(cls)):
        return True
    else:
        cl = head(cls)
        more = pairp(tail(cls))
        if (not pairp(cl)):
            return xae_t12_walk_cond(tail(cls), env, noms, smap, fsigs)
        else:
            test = head(cl)
            has_b = pairp(tail(cl))
            m_t = (xae_t12_sc_match_p(test, True, env) if al_truthy(has_b) else None)
            m_f = (
                (xae_t12_sc_match_p(test, None, env) if al_truthy(more) else None)
                if (not al_truthy(m_t))
                else None
            )
            if al_truthy(m_t):
                et = xae_t12_walk_narrow(test, True, env, noms, smap, fsigs)
                xae_t12_walk_list(tail(cl), et, noms, smap, fsigs)
                if al_truthy(more):
                    return xae_t12_walk_cond(tail(cls), xae_t12_narrow_env(test, None, env), noms, smap, fsigs)
                else:
                    return True
            elif al_truthy(m_f):
                ef = xae_t12_walk_narrow(test, None, env, noms, smap, fsigs)
                if al_truthy(has_b):
                    xae_t12_walk_list(tail(cl), xae_t12_narrow_env(test, True, env), noms, smap, fsigs)
                else:
                    True
                return xae_t12_walk_cond(tail(cls), ef, noms, smap, fsigs)
            else:
                xae_t12_walk(test, env, noms, smap, fsigs)
                if al_truthy(has_b):
                    xae_t12_walk_list(tail(cl), xae_t12_narrow_env(test, True, env), noms, smap, fsigs)
                else:
                    True
                if al_truthy(more):
                    return xae_t12_walk_cond(tail(cls), xae_t12_narrow_env(test, None, env), noms, smap, fsigs)
                else:
                    return True

# Audits one `case`: its scrutinee, the arm keys when the scrutinee has a closed singleton-union type, and
# every arm body.
def xae_t12_walk_case(args, env, noms, smap, fsigs):
    if (not pairp(args)):
        return True
    else:
        ty = xae_t12_expr_ty(head(args), env, fsigs, smap, noms)
        xae_t12_walk(head(args), env, noms, smap, fsigs)
        if (pairp(ty) and al_eq(head(ty), sym("syms"))):
            xae_t12_chk_case_arms(tail(ty), tail(args), None)
        elif (pairp(ty) and al_eq(head(ty), sym("syms-inf"))):
            xae_t12_chk_case_arms(tail(ty), tail(args), True)
        else:
            True
        return xae_t12_walk_cl_bodies(tail(args), env, noms, smap, fsigs, None)

# Statically rejects `(vec-set s i v)` / `(put s i v)` on a value whose static type is a declared struct or
# ADT (a closed union with such a member included): structs are vectors at run time, so the write would reach
# a field slot past its declared type and its invariant.  The seal is unconditional, matching the compiler,
# `alien-verify` and `alien-lean`.
def xae_t12_walk_store(op, args, env, noms, smap, fsigs):
    ty = (xae_t12_env_ty(head(args), env) if pairp(args) else None)
    if (pairp(ty) and al_eq(head(ty), sym("nom"))):
        xae_raise(("Type error: " + (op + (" on a value of struct or ADT type " + (tail(ty) + " is not allowed (it would bypass that type's declared field invariants)")))))
    else:
        True
    return xae_t12_walk_list(args, env, noms, smap, fsigs)

# True when `e` is an unshadowed `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
# local
def xae_t12_sc_match_p(e, pol: bool, env) -> bool:
    return (
        (
            (
                (
                    lambda hn:
                        (al_equal(hn, ("and" if al_truthy(pol) else "or")) and al_bool((not (hn in env))))
                )(string_downcase(str(head(e))))
                if (not (head(e) is None))
                else None
            )
            if symbolp(head(e))
            else None
        )
        if pairp(e)
        else None
    )

# Audits `e` and computes its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
# local
def xae_t12_walk_narrow(e, pol: bool, env, noms, smap, fsigs):
    if al_truthy(xae_t12_sc_match_p(e, pol, env)):
        return xae_t12_walk_sc_env(tail(e), pol, env, noms, smap, fsigs, True)
    else:
        xae_t12_walk(e, env, noms, smap, fsigs)
        return xae_t12_narrow_env(e, pol, env)

# Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
# local
def xae_t12_walk_sc_env(args, pol: bool, env, noms, smap, fsigs, need_env: bool):
    if (not pairp(args)):
        return env
    elif (not pairp(tail(args))):
        if al_truthy(need_env):
            return xae_t12_walk_narrow(head(args), pol, env, noms, smap, fsigs)
        else:
            xae_t12_walk(head(args), env, noms, smap, fsigs)
            return env
    else:
        return xae_t12_walk_sc_env(tail(args), pol, xae_t12_walk_narrow(head(args), pol, env, noms, smap, fsigs), noms, smap, fsigs, need_env)

# Audits short-circuit `and` / `or` operands sequentially, propagating truthy or falsy narrowings forward.
def xae_t12_walk_sc(args, pol: bool, env, noms, smap, fsigs):
    xae_t12_walk_sc_env(args, pol, env, noms, smap, fsigs, None)
    return True

# Walks one expression for the Wave-T12 static audits, threading the scope of names whose static type is a
# closed singleton union or a declared struct/ADT.
def xae_t12_walk(e, env, noms, smap, fsigs):
    if (not pairp(e)):
        return True
    elif (not (symbolp(head(e)) and (not (head(e) is None)))):
        return xae_t12_walk_list(e, env, noms, smap, fsigs)
    else:
        hn = string_downcase(str(head(e)))
        args = tail(e)
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit") or al_equal(hn, "quasiquote")):
            return True
        elif al_equal(hn, "pack-dyn"):
            if (pairp(args) and pairp(tail(args))):
                return xae_t12_walk(head(tail(args)), env, noms, smap, fsigs)
            else:
                return True
        elif (al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun") or
            al_equal(hn, "defun-local")):
            return xae_t12_walk_def(args, env, noms, smap, fsigs)
        elif al_equal(hn, "lambda"):
            return xae_t12_walk_lambda(args, env, noms, smap, fsigs)
        elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            return xae_t12_walk_let(hn, args, env, noms, smap, fsigs)
        elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
            return xae_t12_walk_bind(args, env, noms, smap, fsigs)
        elif al_equal(hn, "if"):
            return xae_t12_walk_if(args, env, noms, smap, fsigs)
        elif al_equal(hn, "cond"):
            return xae_t12_walk_cond(args, env, noms, smap, fsigs)
        elif (al_equal(hn, "and") and (not ("and" in env))):
            return xae_t12_walk_sc(args, True, env, noms, smap, fsigs)
        elif (al_equal(hn, "or") and (not ("or" in env))):
            return xae_t12_walk_sc(args, None, env, noms, smap, fsigs)
        elif al_equal(hn, "case"):
            return xae_t12_walk_case(args, env, noms, smap, fsigs)
        elif al_equal(hn, "vec-set"):
            return xae_t12_walk_store("vec-set", args, env, noms, smap, fsigs)
        elif al_equal(hn, "put"):
            return xae_t12_walk_store("put", args, env, noms, smap, fsigs)
        elif al_equal(hn, "match"):
            if pairp(args):
                xae_t12_walk(head(args), env, noms, smap, fsigs)
            else:
                True
            return xae_t12_walk_cl_bodies(tail(args), env, noms, smap, fsigs, True)
        elif al_equal(hn, "recv-match"):
            return xae_t12_walk_cl_bodies(args, env, noms, smap, fsigs, True)
        elif (al_equal(hn, "struct") or
            al_equal(hn, "defstruct") or
            al_equal(hn, "data") or
            al_equal(hn, "type") or
            al_equal(hn, "trait") or
            al_equal(hn, "export") or
            al_equal(hn, "import") or
            al_equal(hn, "defmacro")):
            return True
        else:
            return xae_t12_walk_list(args, env, noms, smap, fsigs)

# Collects the lowercase names of every declared struct and ADT: the Wave-T12 struct-write seal is
# unconditional, so a `vec-set` into any value whose static type is a declared `struct` or `data` type is
# rejected here exactly as the compiler, `alien-verify` and `alien-lean` reject it, whether or not the
# declaration carries a refinement field invariant.
def xae_t12_collect_noms(forms, acc, smap):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
            return xae_t12_collect_noms(tail(forms), acc, smap)
        else:
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "progn") or al_equal(hn, "module")) and al_truthy(xae_case_proper_p(f))):
                return xae_t12_collect_noms(tail(forms), xae_t12_collect_noms(tail(f), acc, smap), smap)
            elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
                return xae_t12_collect_noms(tail(forms), xae_t12_collect_noms([nth(2, f)], acc, smap), smap)
            elif ((al_equal(hn, "struct") or al_equal(hn, "defstruct") or al_equal(hn, "data")) and
                pairp(tail(f))):
                return xae_t12_collect_noms(tail(forms), xae_t12_add_nom(head(tail(f)), acc), smap)
            else:
                return xae_t12_collect_noms(tail(forms), acc, smap)

# Records one declaration header's lowercase type name, accepting both plain and generic `(Name T ...)` headers.
def xae_t12_add_nom(hdr, acc):
    if (symbolp(hdr) and (not (hdr is None))):
        return map_put(acc, string_downcase(str(hdr)), True)
    elif (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))):
        return map_put(acc, string_downcase(str(head(hdr))), True)
    else:
        return acc

# Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
# the check never turns a pathological but legal predicate into an evaluation error.  Mirrors
# `xa-ref-fv-lim` in `src/xa_comp_refine.aln`.
def xae_t12_fv_lim():
    return 2048

# Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
# their expression positions are scanned (a `case` key and a `match` pattern are data). Mirrors the compiler's
# `xa-ref-fv-binder-head-p` in `src/xa_comp_refine.aln`.
def xae_t12_fv_binder_head_p(s: str) -> bool:
    return (
        al_equal(s, "let") or
        (
            al_equal(s, "let*") or
            (
                al_equal(s, "lambda") or
                (
                    al_equal(s, "par-let") or
                    (
                        al_equal(s, "bind") or
                        (
                            al_equal(s, "mv-let") or
                            (
                                al_equal(s, "if-some") or
                                (
                                    al_equal(s, "when-some") or
                                    (
                                        al_equal(s, "if-match") or
                                        (
                                            al_equal(s, "when-match") or
                                            (
                                                al_equal(s, "case") or
                                                (al_equal(s, "match") or (al_equal(s, "recv-match") or al_equal(s, "cond")))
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

# Heads whose sub-expression the scan skips: `quote` and a vector literal, whose data are not expressions (a `quasiquote`
# template is data too, but its holes are code: `xae-t12-qq-code`). Every other form has all of its arguments scanned,
# so an unmodelled binder fails closed instead of waving the whole predicate through (a `case` or `match` anywhere in
# it used to let `(case p ((0) t) (t (= p y)))` read the use site's `y`).
def xae_t12_fv_opaque_head_p(s: str) -> bool:
    return (al_equal(s, "quote") or al_equal(s, "__xa_vec_lit"))

# True for a well-formed `(quasiquote T)` form. Mirrors the compiler's `xa-ref-qq-form-p`.
def xae_t12_qq_form_p(e) -> bool:
    return (
        pairp(e) and
        (
            symbolp(head(e)) and
            (
                al_bool((not (head(e) is None))) and
                (
                    al_equal(string_downcase(str(head(e))), "quasiquote") and
                    (pairp(tail(e)) and al_bool((tail(tail(e)) is None)))
                )
            )
        )
    )

# The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, or nil for a malformed form. Every
# other part of `T` is data, never a reference, a call or a `lambda`. Mirrors the compiler's `xa-ref-qq-code`.
def xae_t12_qq_code(e):
    if al_truthy(xae_t12_qq_form_p(e)):
        return xae_t12_qq_holes([cons(head(tail(e)), 0)], None)
    else:
        return None

# Collects the operands of the depth-0 holes of the templates on a `(template . depth)` worklist with the nesting depth
# `xae-eval-qq` tracks: a nested backquote deepens a template, a hole at a positive depth only shallows it, and each
# element of a vector literal is a template of its own, whether the reader gave it as a vector (`` `#(a ,y) ``, how
# alien-eval reads `#(...)`) or as an `__xa_vec_lit` list. Mirrors the compiler's `xa-chk-push-qq-unq-raw`: dropping a
# vector's holes let a free `y`, a captured `even-p` and a self-naming alias through every static check.
def xae_t12_qq_holes(stk, acc):
    if (not pairp(stk)):
        return acc
    else:
        e = head(head(stk))
        d = tail(head(stk))
        rem = tail(stk)
        hs = (
            string_downcase(str(head(e)))
            if (pairp(e) and symbolp(head(e)) and (not (head(e) is None)))
            else ""
        )
        one = (pairp(e) and (pairp(tail(e)) and al_bool((tail(tail(e)) is None))))
        if vecp(e):
            return xae_t12_qq_holes(xae_t12_qq_push_vec(e, al_wrap((al_len(e) - 1)), d, rem), acc)
        elif (not pairp(e)):
            return xae_t12_qq_holes(rem, acc)
        elif al_equal(hs, "__xa_vec_lit"):
            return xae_t12_qq_holes(xae_t12_qq_push_elems(tail(e), d, rem), acc)
        elif (al_truthy(one) and (al_equal(hs, "unquote") or al_equal(hs, "unquote-splicing"))):
            if al_num_eq(d, 0):
                return xae_t12_qq_holes(rem, cons(head(tail(e)), acc))
            else:
                return xae_t12_qq_holes(cons(cons(head(tail(e)), al_wrap((d - 1))), rem), acc)
        elif (al_truthy(one) and al_equal(hs, "quasiquote")):
            return xae_t12_qq_holes(cons(cons(head(tail(e)), al_wrap((d + 1))), rem), acc)
        else:
            return xae_t12_qq_holes(cons(cons(head(e), d), cons(cons(tail(e), d), rem)), acc)

# Pushes every element of a vector template, from index `i` down, onto a `(template . depth)` worklist.
def xae_t12_qq_push_vec(v, i: int, d: int, stk):
    if (i < 0):
        return stk
    else:
        return xae_t12_qq_push_vec(v, al_wrap((i - 1)), d, cons(cons(al_at(v, i), d), stk))

# Pushes every element of a vector literal's element list onto a `(template . depth)` worklist, a dotted tail as one
# more element.
def xae_t12_qq_push_elems(xs, d: int, stk):
    if pairp(xs):
        return xae_t12_qq_push_elems(tail(xs), d, cons(cons(head(xs), d), stk))
    elif (xs is None):
        return stk
    else:
        return cons(cons(xs, d), stk)

# Core special forms, which no local binding shadows: `(let ((or f)) (or a b))` still means the special form. Mirrors
# the compiler's `xa-chk-shape-special-p`.
def xae_t12_special_p(s: str) -> bool:
    return (
        al_equal(s, "if") or
        (
            al_equal(s, "let") or
            (
                al_equal(s, "par-let") or
                (
                    al_equal(s, "let*") or
                    (
                        al_equal(s, "quote") or
                        (
                            al_equal(s, "setq") or
                            (
                                al_equal(s, "while") or
                                (
                                    al_equal(s, "lambda") or
                                    (
                                        al_equal(s, "bind") or
                                        (
                                            al_equal(s, "mv-let") or
                                            (
                                                al_equal(s, "case") or
                                                (
                                                    al_equal(s, "cond") or
                                                    (
                                                        al_equal(s, "defvar") or
                                                        (
                                                            al_equal(s, "match") or
                                                            (
                                                                al_equal(s, "recv-match") or
                                                                (
                                                                    al_equal(s, "def") or
                                                                    (
                                                                        al_equal(s, "defun") or
                                                                        (
                                                                            al_equal(s, "def-") or
                                                                            (
                                                                                al_equal(s, "defun-local") or
                                                                                (
                                                                                    al_equal(s, "return-val") or
                                                                                    (
                                                                                        al_equal(s, "progn") or
                                                                                        (
                                                                                            al_equal(s, "and") or
                                                                                            (
                                                                                                al_equal(s, "or") or
                                                                                                (
                                                                                                    al_equal(s, "with-arena") or
                                                                                                    (
                                                                                                        al_equal(s, "catch-return") or
                                                                                                        (
                                                                                                            al_equal(s, "values") or
                                                                                                            (
                                                                                                                al_equal(s, "future") or
                                                                                                                (
                                                                                                                    al_equal(s, "->>") or
                                                                                                                    (al_equal(s, "quasiquote") or (al_equal(s, "unquote") or al_equal(s, "unquote-splicing")))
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

# Names that are values in their own right rather than references: `t`, `nil`, `_`, a keyword, an effect token.
def xae_t12_fv_literal_sym_p(x) -> bool:
    return (
        True
        if (x is None)
        else (
            True
            if al_eq(x, True)
            else (
                lambda s:
                    (
                        al_equal(s, "t") or
                        (
                            al_equal(s, "nil") or
                            (
                                al_equal(s, "_") or
                                (
                                    al_bool((al_len(s) > 0)) and
                                    (al_bool(al_num_eq(al_at(s, 0), 58)) or al_bool(al_num_eq(al_at(s, 0), 33)))
                                )
                            )
                        )
                    )
            )(string_downcase(str(x)))
        )
    )

# Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
def xae_t12_fv_bnd_name(b):
    if symbolp(b):
        return b
    elif (not pairp(b)):
        return None
    elif symbolp(head(b)):
        return head(b)
    elif (pairp(head(b)) and symbolp(head(head(b)))):
        return head(head(b))
    else:
        return None

# Adds every name a binding or parameter list introduces to the scope map.
def xae_t12_fv_add_names(bs, sc):
    if (not pairp(bs)):
        return sc
    else:
        nm = xae_t12_fv_bnd_name(head(bs))
        return xae_t12_fv_add_names(tail(bs), (map_put(sc, string_downcase(str(nm)), True) if (symbolp(nm) and (not (nm is None))) else sc))

# Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
def xae_t12_fv_push_inits(bs, sc, stk):
    if (not pairp(bs)):
        return stk
    else:
        b = head(bs)
        return xae_t12_fv_push_inits(tail(bs), sc, (cons(cons(nth(1, b), sc), stk) if (pairp(b) and pairp(tail(b))) else stk))

# Pushes every form of a body list onto the scan worklist under scope `sc`.
def xae_t12_fv_push_body(es, sc, stk):
    if (not pairp(es)):
        return stk
    else:
        return xae_t12_fv_push_body(tail(es), sc, cons(cons(head(es), sc), stk))

# Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names earlier
# bindings introduce and no later one, so `(let* ((a y) (y 1)) (= p a))` cannot back-shadow the free `y`.
def xae_t12_fv_push_inits_seq(bs, sc, stk):
    if (not pairp(bs)):
        return stk
    else:
        b = head(bs)
        nm = xae_t12_fv_bnd_name(b)
        nstk = (cons(cons(nth(1, b), sc), stk) if (pairp(b) and pairp(tail(b))) else stk)
        return xae_t12_fv_push_inits_seq(tail(bs), (map_put(sc, string_downcase(str(nm)), True) if (symbolp(nm) and (not (nm is None))) else sc), nstk)

# True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, no qualified constructor name and no ADT
# variant (registered, or declared in the program under `__t12var:`). Mirrors the compiler's `xa-ref-pat-var-p`.
def xae_t12_fv_pat_var_p(x, smap) -> bool:
    return (
        (
            (
                (
                    lambda s:
                        (
                            al_bool((not al_equal(s, "_"))) and
                            (
                                al_bool((not al_equal(s, "t"))) and
                                (
                                    al_bool((not al_equal(s, "nil"))) and
                                    (
                                        (al_bool(al_num_eq(al_len(s), 0)) or al_bool((not al_num_eq(al_at(s, 0), 58)))) and
                                        (
                                            al_bool((string_find(s, "/", 0) < 0)) and
                                            (
                                                al_bool((xae_dvar_lookup(x, smap) is None)) and
                                                al_bool((smap.get(string_to_symbol(("__t12var:" + s))) is None))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                )(string_downcase(str(x)))
                if (not al_eq(x, True))
                else None
            )
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# Marks every ADT variant a program's `data` declarations introduce under `__t12var:<name>`, so the static scans
# tell a nullary constructor pattern from a pattern variable before any `data` form is evaluated.
def xae_t12_collect_vars(forms, smap):
    if (not pairp(forms)):
        return smap
    else:
        f = head(forms)
        return xae_t12_collect_vars(tail(forms), (
            (
                lambda hn:
                    (xae_t12_collect_vars(tail(f), smap) if (al_equal(hn, "progn") or al_equal(hn, "module")) else (xae_t12_collect_vars([nth(2, f)], smap) if (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)) else (xae_t12_put_vars(tail(tail(f)), smap) if (al_equal(hn, "data") and pairp(tail(f))) else smap)))
            )(string_downcase(str(head(f))))
            if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and al_truthy(xae_case_proper_p(f)))
            else smap
        ))

# Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
def xae_t12_put_vars(vs, smap):
    if (not pairp(vs)):
        return smap
    elif (symbolp(head(vs)) and (not (head(vs) is None))):
        return xae_t12_put_vars(tail(vs), map_put(smap, string_to_symbol(("__t12var:" + string_downcase(str(head(vs))))), True))
    elif (pairp(head(vs)) and symbolp(head(head(vs))) and (not (head(head(vs)) is None))):
        return xae_t12_put_vars(tail(vs), map_put(smap, string_to_symbol(("__t12var:" + string_downcase(str(head(head(vs)))))), True))
    else:
        return xae_t12_put_vars(tail(vs), smap)

# Adds the variables a `match` pattern binds to the scope map, handling `record` puns/sub-patterns and `(: pat T)`
# type patterns without treating keys, default expressions, or types as binders.
def xae_t12_fv_pat_names(stk, smap, sc):
    if (not pairp(stk)):
        return sc
    elif pairp(head(stk)):
        p = head(stk)
        hs = (string_downcase(str(head(p))) if (symbolp(head(p)) and (not (head(p) is None))) else "")
        if (al_equal(hs, "") or al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
            return xae_t12_fv_pat_names(tail(stk), smap, sc)
        elif al_equal(hs, "record"):
            return xae_t12_fv_pat_names(xae_t12e_pat_rec_items(tail(p), tail(stk)), smap, sc)
        elif (al_equal(hs, ":") and
            al_truthy(xae_case_proper_p(p)) and
            al_num_eq(xae_proper_list_len_loop(p, 0), 3)):
            return xae_t12_fv_pat_names(cons(nth(1, p), tail(stk)), smap, sc)
        else:
            return xae_t12_fv_pat_names(xae_t12_push_elems(tail(p), tail(stk)), smap, sc)
    elif al_truthy(xae_t12_fv_pat_var_p(head(stk), smap)):
        return xae_t12_fv_pat_names(tail(stk), smap, map_put(sc, string_downcase(str(head(stk))), True))
    else:
        return xae_t12_fv_pat_names(tail(stk), smap, sc)

# True for a `cond` / `case` catch-all clause head (`t` or `else`).
def xae_t12_fv_def_head_p(hd) -> bool:
    return (
        (
            (lambda s: (al_equal(s, "t") or al_equal(s, "else")))(string_downcase(str(hd)))
            if (not (hd is None))
            else None
        )
        if symbolp(hd)
        else None
    )

# True for the `(:after ms)` head of a `recv-match` timeout clause, which binds nothing.
def xae_t12_recv_after_p(c0) -> bool:
    return (
        pairp(c0) and
        (
            symbolp(head(c0)) and
            (al_bool((not (head(c0) is None))) and al_equal(string_downcase(str(head(c0))), ":after"))
        )
    )

# Scope a `match` / `recv-match` clause guard and body see: the clause pattern's variables, none for a bare `else`.
def xae_t12_clause_binds(pat, smap, sc):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return sc
    else:
        return xae_t12_fv_pat_names([pat], smap, sc)

# Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
# `match` / `recv-match` (2: guard and body under the clause pattern's variables, an `(:after ms)` clause unscoped).
def xae_t12_fv_push_clauses(cls, sc, mode: int, smap, stk):
    if (not pairp(cls)):
        return stk
    elif (not pairp(head(cls))):
        return xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, cons(cons(head(cls), sc), stk))
    elif al_num_eq(mode, 0):
        return xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, xae_t12_fv_push_body((tail(head(cls)) if al_truthy(xae_t12_fv_def_head_p(head(head(cls)))) else head(cls)), sc, stk))
    elif al_num_eq(mode, 1):
        return xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, xae_t12_fv_push_body(tail(head(cls)), sc, stk))
    elif al_truthy(xae_t12_recv_after_p(head(head(cls)))):
        return xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, xae_t12_fv_push_body(tail(head(head(cls))), sc, xae_t12_fv_push_body(tail(head(cls)), sc, stk)))
    else:
        return xae_t12_fv_push_clauses(tail(cls), sc, mode, smap, xae_t12e_fv_push_pat_code(
            head(head(cls)),
            sc,
            smap,
            xae_t12_fv_push_body(tail(head(cls)), xae_t12_clause_binds(head(head(cls)), smap, sc), stk)
        ))

# Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
# checks read it (`xae-t12-preds-for`), under the scope extended with its binder, and those of every field spec of an
# inline record (`xae-t12-rec-leaves`) or element and key spec of a container (`xae-t12-ctr-elems`) under the same
# scope, where the record or element check runs. Mirrors `xa-ref-fv-push-spec`.
def xae_t12_fv_push_spec(texpr, sc, smap, stk):
    u = xae_t12_unwrap_opt(texpr)
    if al_truthy(xae_t12_refine_p(u, smap, {})):
        return xae_t12_fv_push_body(tail(tail(u)), map_put(sc, string_downcase(str(head(tail(u)))), True), stk)
    elif al_truthy(xae_t15_record_form_p(u)):
        return xae_t12_fv_push_leaves(xae_t12_rec_leaves([u], None), sc, smap, stk)
    elif pairp(xae_t12_ctr_elems(u, smap)):
        return xae_t12_fv_push_leaves(xae_t12_ctr_elems(u, smap), sc, smap, stk)
    else:
        return stk

# The key and element types of a container annotation whose elements a Wave-T18D refinement may check: `(list E)`,
# `(vec E)`, `(vec E N)`, `(pvec E)`, `(map K V)` and the unique `(!vec E)`, `(!vec E N)`, `(!map K V)`, unless the
# unit declares a type of that head; nil for any other type. Mirrors the compiler's `xa-ref-ctr-elems`.
def xae_t12_ctr_elems(u, smap):
    if (not (pairp(u) and al_truthy(xae_case_proper_p(u)) and symbolp(head(u)) and (not (head(u) is None)))):
        return None
    else:
        h = string_downcase(str(head(u)))
        n = xae_proper_list_len_loop(u, 0)
        if (not (xae_lookup_tdecl_arity(h, smap) is None)):
            return None
        elif (al_num_eq(n, 2) and
            (al_equal(h, "list") or
                al_equal(h, "vec") or
                al_equal(h, "vector") or
                al_equal(h, "pvec") or
                al_equal(h, "!vec"))):
            return [head(tail(u))]
        elif (al_num_eq(n, 3) and
            (al_equal(h, "vec") or al_equal(h, "vector") or al_equal(h, "!vec")) and
            al_truthy(xae_t12_len_idx_p(nth(2, u)))):
            return [head(tail(u))]
        elif (al_num_eq(n, 3) and (al_equal(h, "map") or al_equal(h, "!map"))):
            return [head(tail(u)), nth(2, u)]
        else:
            return None

# `xae-t12-ctr-elems` of a non-unique container, whose element and key types the compiler refines (Wave-T18D); a
# unique `(!vec E)` / `(!map K V)` carries no element refinement.
def xae_t12_ctr_ref_elems(u, smap):
    if (pairp(u) and
        symbolp(head(u)) and
        (not (head(u) is None)) and
        al_truthy(string_eq_at(str(head(u)), 0, "!"))):
        return None
    else:
        return xae_t12_ctr_elems(u, smap)

# True for the length index of a length-indexed `(vec E N)`: an integer literal or a symbol (a header length
# variable), as the compiler's `xa-ref-len-idx-p` reads it.
def xae_t12_len_idx_p(x) -> bool:
    return al_or(
        integerp(x),
        lambda: (
            True
            if (symbolp(x) and (not (x is None)))
            else (
                (
                    (
                        symbolp(head(x)) and
                        (
                            al_bool((not (head(x) is None))) and
                            (al_equal(str(head(x)), "+") or (al_equal(str(head(x)), "-") or al_equal(str(head(x)), "*")))
                        )
                    )
                    if al_truthy(xae_case_proper_p(x))
                    else None
                )
                if pairp(x)
                else None
            )
        )
    )

# `xae-t12-fv-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
def xae_t12_fv_push_leaves(ts, sc, smap, stk):
    if (not pairp(ts)):
        return stk
    else:
        return xae_t12_fv_push_leaves(tail(ts), sc, smap, xae_t12_fv_push_spec(head(ts), sc, smap, stk))

# Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
# `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead; an `&open`
# row holds no type. Mirrors the compiler's `xa-ref-rec-leaves`.
def xae_t12_rec_leaves(stk, acc):
    if (not pairp(stk)):
        return acc
    else:
        u = xae_t12_unwrap_opt(head(stk))
        if al_truthy(xae_t15_record_form_p(u)):
            return xae_t12_rec_leaves(xae_t12_rec_types(tail(u), tail(stk)), acc)
        else:
            return xae_t12_rec_leaves(tail(stk), cons(u, acc))

# Pushes the type of every `(:k T)` / `(:k :opt T)` item of a record's items onto `stk`.
def xae_t12_rec_types(items, stk):
    if (not pairp(items)):
        return stk
    elif (pairp(head(items)) and
        al_truthy(xae_case_proper_p(head(items))) and
        (xae_proper_list_len_loop(head(items), 0) >= 2)):
        return xae_t12_rec_types(tail(items), cons(head(reverse(head(items))), stk))
    else:
        return xae_t12_rec_types(tail(items), stk)

# The type inside every nullable `(? ...)` wrapper of a type annotation.
def xae_t12_unwrap_opt(texpr):
    if al_truthy(xae_t12_opt_type_p(texpr)):
        return xae_t12_unwrap_opt(head(tail(texpr)))
    else:
        return texpr

# The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
# field types of an inline record (`xae-t12-rec-leaves`) or the key and element types of a container
# (`xae-t12-ctr-elems`); nil for any other type. Mirrors the compiler's `xa-ref-type-kids`.
def xae_t12_type_kids(u, smap):
    if al_truthy(xae_t15_record_form_p(u)):
        return xae_t12_rec_leaves([u], None)
    else:
        return xae_t12_ctr_elems(u, smap)

# The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
# and element types (`xae-t12-type-kids`): the positions whose refinement specs a record or element check runs.
# Mirrors the compiler's `xa-ref-spec-leaves`.
def xae_t12_spec_leaves(stk, smap, acc):
    if (not pairp(stk)):
        return acc
    else:
        u = xae_t12_unwrap_opt(head(stk))
        ks = xae_t12_type_kids(u, smap)
        if pairp(ks):
            return xae_t12_spec_leaves(append(ks, tail(stk)), smap, acc)
        else:
            return xae_t12_spec_leaves(tail(stk), smap, cons(u, acc))

# True for an alias target the compiler's container alias table holds besides a plain name: a container form
# (`xae-t12-ctr-elems`) or a nullable `(? T)` (`xa-ref-talias-target-p`).
def xae_t12_ctr_form_p(tg, smap) -> bool:
    return (True if pairp(xae_t12_ctr_elems(tg, smap)) else xae_t12_opt_type_p(tg))

# True for a typed `let` binding `((name T) init)`.
def xae_t12_typed_bnd_p(b) -> bool:
    return (
        (
            (xae_t12_typed_var_p(head(b)) if (tail(tail(b)) is None) else None)
            if pairp(tail(b))
            else None
        )
        if pairp(b)
        else None
    )

# Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
# binding list under the scope its check sees (`xae-eval-let-bnds-d`, `xae-eval-letstar-bnds-d`): the outer scope and
# the binder itself, plus every earlier binder of a `let*`. Mirrors `xa-ref-fv-push-bnd-specs`.
def xae_t12_fv_push_bnd_specs(bs, sc, seq: bool, smap, stk):
    if (not pairp(bs)):
        return stk
    else:
        bsc = xae_t12_fv_add_names([head(bs)], sc)
        return xae_t12_fv_push_bnd_specs(tail(bs), (bsc if al_truthy(seq) else sc), seq, smap, (
            xae_t12_fv_push_spec(head(tail(head(head(bs)))), bsc, smap, stk)
            if al_truthy(xae_t12_typed_bnd_p(head(bs)))
            else stk
        ))

# Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
# every variable. Mirrors `xa-ref-fv-push-var-specs`.
def xae_t12_fv_push_var_specs(vs, sc, smap, stk):
    if (not pairp(vs)):
        return stk
    elif al_truthy(xae_t12_typed_var_p(head(vs))):
        return xae_t12_fv_push_var_specs(tail(vs), sc, smap, xae_t12_fv_push_spec(head(tail(head(vs))), sc, smap, stk))
    else:
        return xae_t12_fv_push_var_specs(tail(vs), sc, smap, stk)

# Pushes the inline refinements of a `lambda`'s parameters (the `(x T pred)` slot and an inline spec's predicates)
# and of its `->` return under its parameter scope: an inline spec's predicates, and the predicate of a two-element
# `(Alias pred)` return over a 0-arity declared type under the scope plus `result`, which the compiled always-on guard
# binds. Mirrors the compiler's `xa-ref-fv-push-lam-refs` and `xa-ref-fv-push-lam-ret`.
def xae_t12_fv_push_lam_refs(ps, rest, sc, smap, stk):
    rr = (
        head(tail(rest))
        if (pairp(rest) and
            symbolp(head(rest)) and
            (not (head(rest) is None)) and
            al_equal(string_downcase(str(head(rest))), "->") and
            pairp(tail(rest)))
        else None
    )
    s1 = (stk if (rr is None) else (xae_t12_fv_push_spec(head(rr), sc, smap, cons(cons(head(tail(rr)), map_put(sc, "result", True)), stk)) if (pairp(rr) and
        al_truthy(xae_case_proper_p(rr)) and
        al_num_eq(xae_proper_list_len_loop(rr, 0), 2) and
        (pairp(head(rr)) or
            (symbolp(head(rr)) and
                (not (head(rr) is None)) and
                al_truthy((
                    lambda ar:
                        (al_bool((not (ar is None))) and al_bool(al_num_eq(ar, 0)))
                )(xae_lookup_tdecl_arity(string_downcase(str(head(rr))), smap))))) and
        al_truthy(xae_t12_ret_pred_form_p(head(tail(rr)), smap, {}))) else xae_t12_fv_push_spec(rr, sc, smap, stk)))
    return xae_t12_fv_push_param_refs(ps, sc, smap, s1)

# Pushes the inline refinements of every `lambda` parameter entry.
def xae_t12_fv_push_param_refs(ps, sc, smap, stk):
    if (not pairp(ps)):
        return stk
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        p = head(ps)
        s1 = xae_t12_fv_push_spec(head(tail(p)), sc, smap, stk)
        return xae_t12_fv_push_param_refs(tail(ps), sc, smap, (cons(cons(nth(2, p), sc), s1) if pairp(tail(tail(p))) else s1))
    else:
        return xae_t12_fv_push_param_refs(tail(ps), sc, smap, stk)

# Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
# inline spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: alien-eval checks
# each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use site's `y`.
def xae_t12_fv_push_binder(e, sc, smap, rem):
    hs = string_downcase(str(head(e)))
    bs = (head(tail(e)) if pairp(tail(e)) else None)
    nsc = xae_t12_fv_add_names(bs, sc)
    if al_equal(hs, "lambda"):
        return xae_t12_fv_push_lam_refs(bs, tail(tail(e)), nsc, smap, xae_t12_fv_push_body(xae_t12_fv_lam_body(e), nsc, rem))
    elif (al_equal(hs, "let") or al_equal(hs, "par-let")):
        return xae_t12_fv_push_bnd_specs(bs, sc, None, smap, xae_t12_fv_push_inits(bs, sc, xae_t12_fv_push_body(tail(tail(e)), nsc, rem)))
    elif al_equal(hs, "let*"):
        return xae_t12_fv_push_bnd_specs(bs, sc, True, smap, xae_t12_fv_push_inits_seq(bs, sc, xae_t12_fv_push_body(tail(tail(e)), nsc, rem)))
    elif (al_equal(hs, "if-some") or al_equal(hs, "when-some")):
        sbs = ([bs] if (pairp(bs) and symbolp(head(bs))) else bs)
        snsc = xae_t12_fv_add_names(sbs, sc)
        rest = tail(tail(e))
        then_es = (([head(rest)] if pairp(rest) else None) if al_equal(hs, "if-some") else rest)
        else_es = (tail(rest) if (al_equal(hs, "if-some") and pairp(rest)) else None)
        return xae_t12_fv_push_bnd_specs(sbs, sc, True, smap, xae_t12_fv_push_inits_seq(sbs, sc, xae_t12_fv_push_body(then_es, snsc, xae_t12_fv_push_body(else_es, sc, rem))))
    elif (al_equal(hs, "if-match") or al_equal(hs, "when-match")):
        pat = xae_t12_nth_or(1, e)
        scrut = xae_t12_nth_or(2, e)
        rest = xae_t12_tail(3, e)
        psc = xae_t12_clause_binds(pat, smap, sc)
        then_es = (([head(rest)] if pairp(rest) else None) if al_equal(hs, "if-match") else rest)
        else_es = (tail(rest) if (al_equal(hs, "if-match") and pairp(rest)) else None)
        return xae_t12e_fv_push_pat_code(
            pat,
            sc,
            smap,
            cons(cons(scrut, sc), xae_t12_fv_push_body(then_es, psc, xae_t12_fv_push_body(else_es, sc, rem)))
        )
    elif (al_equal(hs, "bind") or al_equal(hs, "mv-let")):
        return xae_t12_fv_push_var_specs(bs, nsc, smap, cons(
            cons((head(tail(tail(e))) if pairp(tail(tail(e))) else None), sc),
            xae_t12_fv_push_body((tail(tail(tail(e))) if pairp(tail(tail(e))) else None), nsc, rem)
        ))
    elif al_equal(hs, "cond"):
        return xae_t12_fv_push_clauses(tail(e), sc, 0, smap, rem)
    elif al_equal(hs, "case"):
        return cons(cons(bs, sc), xae_t12_fv_push_clauses(tail(tail(e)), sc, 1, smap, rem))
    elif al_equal(hs, "recv-match"):
        return xae_t12_fv_push_clauses(tail(e), sc, 2, smap, rem)
    else:
        return cons(cons(bs, sc), xae_t12_fv_push_clauses(tail(tail(e)), sc, 2, smap, rem))

# Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
# tokens are types rather than expressions.
def xae_t12_fv_lam_body(e):
    rest = tail(tail(e))
    if (pairp(rest) and
        symbolp(head(rest)) and
        (not (head(rest) is None)) and
        al_equal(string_downcase(str(head(rest))), "->")):
        return tail(tail(rest))
    else:
        return rest

# Records call head `h` unless it names the binder, a name bound inside the predicate or a core special form.
def xae_t12_fv_add_head(h, bsym, sc, hs):
    s = string_downcase(str(h))
    if (al_equal(s, string_downcase(str(bsym))) or (s in sc) or al_truthy(xae_t12_special_p(s))):
        return hs
    else:
        return map_put(hs, s, True)

# Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
# inside the predicate and a call head (a function name) may appear.  A refined alias is expanded at every
# use site, so a free name would silently capture whatever the use site happens to bind under that name
# (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns the
# map `hs` extended with every free call head; a nil `ctx` only collects heads, and a `t` `ctx` every free value name
# too (`xae-t12-free-refs`). Mirrors `xa-ref-fv-scan`.
def xae_t12_fv_scan(stk, bsym, ctx, hs, smap, n: int):
    if (not pairp(stk)):
        return hs
    elif (n > xae_t12_fv_lim()):
        return hs
    else:
        it = head(stk)
        e = head(it)
        sc = tail(it)
        rem = tail(stk)
        if al_truthy(xae_t12_fv_literal_sym_p(e)):
            return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        elif (symbolp(e) and
            ((ctx is None) or
                al_equal(string_downcase(str(e)), string_downcase(str(bsym))) or
                (string_downcase(str(e)) in sc))):
            return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        elif (symbolp(e) and al_eq(ctx, True)):
            return xae_t12_fv_scan(rem, bsym, ctx, map_put(hs, string_downcase(str(e)), True), smap, al_wrap((n + 1)))
        elif symbolp(e):
            return xae_raise(("Type error: refinement predicate in " + (ctx + (" references free variable " + (str(e) + ("; only the binder " + (str(bsym) + " and function names may appear")))))))
        elif (not pairp(e)):
            return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        elif (not al_truthy(xae_case_proper_p(e))):
            return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        elif (not symbolp(head(e))):
            return xae_t12_fv_scan(xae_t12_fv_push_body(e, sc, rem), bsym, ctx, hs, smap, al_wrap((n + 1)))
        elif al_truthy(xae_t12_fv_opaque_head_p(string_downcase(str(head(e))))):
            return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_wrap((n + 1)))
        elif al_equal(string_downcase(str(head(e))), "quasiquote"):
            return xae_t12_fv_scan(xae_t12_fv_push_body(xae_t12_qq_code(e), sc, rem), bsym, ctx, hs, smap, al_wrap((n + 1)))
        elif al_truthy(xae_t12_fv_binder_head_p(string_downcase(str(head(e))))):
            return xae_t12_fv_scan(xae_t12_fv_push_binder(e, sc, smap, rem), bsym, ctx, hs, smap, al_wrap((n + 1)))
        else:
            return xae_t12_fv_scan(xae_t12_fv_push_body(tail(e), sc, rem), bsym, ctx, xae_t12_fv_add_head(head(e), bsym, sc, hs), smap, al_wrap((n + 1)))

# Runs the free-variable check over every predicate of one refined alias.
def xae_t12_fv_chk_preds(ps, bsym, ctx: str, smap):
    if (not pairp(ps)):
        return True
    else:
        _r = xae_t12_fv_scan([cons(head(ps), {})], bsym, ctx, {}, smap, 0)
        return xae_t12_fv_chk_preds(tail(ps), bsym, ctx, smap)

# Checks one `(type Name Target)` form in one of two passes, as the compiler orders them (`xa-ref-collect-refs` and
# `xa-ref-fv-chk-type-forms`, then `xa-ref-chk-no-self`, `xa-ref-chk-rec-self` and `xa-ref-chk-ctr-self`): `mode` 0 runs
# the free-variable check, so a refined target may only constrain its own binder, and the specs a record, container or
# nullable target holds (`xae-t12-spec-leaves`: record fields, container elements and keys, at any depth) theirs;
# `mode` 1 refuses a refined target's predicate naming a refined, record, container or plain alias (`bans` slot 0), a
# record target's spec naming a record or plain alias or a container alias reaching a record alias (slot 1), and a
# container alias's element spec naming a container, plain or record alias (slot 2), each its own included, rather than
# re-entering an alias being expanded: `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` overflowed the
# stack under `--check-contracts`. Reading record fields only, `(type BadCtr (vec (i64 p (= p y))))` and a record
# field `(:v (vec (i64 p (= p y))))` read the caller's `y` here while every compiled build rejected them.
def xae_t12_chk_alias_fv(f, smap, bans, mode: int):
    if (not (pairp(f) and
        al_num_eq(xae_proper_list_len_loop(f, 0), 3) and
        (al_truthy(xae_t12_refine_shape_p(nth(2, f))) or
            al_truthy(xae_t15_record_form_p(nth(2, f))) or
            al_truthy(xae_t12_ctr_form_p(nth(2, f), smap))))):
        return True
    else:
        tgt = nth(2, f)
        hdr = nth(1, f)
        nm = (string_downcase(str(hdr)) if (symbolp(hdr) and (not (hdr is None))) else (string_downcase(str(head(hdr))) if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))) else ""))
        tpset = (xae_tparam_set(tail(hdr), {}) if (pairp(hdr) and al_truthy(xae_case_proper_p(hdr))) else {})
        rec = xae_t15_record_form_p(tgt)
        ctr = (xae_t12_ctr_form_p(tgt, smap) if (not al_truthy(rec)) else None)
        hit = (None if al_num_eq(mode, 0) else (xae_t12_rec_self_hit(xae_t12_spec_leaves([tgt], smap, None), al_at(bans, 1), smap, tpset) if al_truthy(rec) else (xae_t12_rec_self_hit(xae_t12_spec_leaves([tgt], smap, None), al_at(bans, 2), smap, tpset) if (al_truthy(ctr) and symbolp(hdr)) else (None if al_truthy(ctr) else (xae_t12_names_alias(tail(tail(tgt)), al_at(bans, 0), string_downcase(str(head(tail(tgt))))) if al_truthy(xae_t12_refine_base_p(head(tgt), smap, tpset)) else None)))))
        if (not (hit is None)):
            return xae_raise(("Type error: refinement predicate of " + (nm + (" may not name the refined type alias " + hit))))
        elif al_num_eq(mode, 1):
            return True
        elif (al_truthy(rec) or al_truthy(ctr)):
            return xae_t12_fv_chk_rec(xae_t12_spec_leaves([tgt], smap, None), ("type " + nm), smap, tpset)
        elif (not al_truthy(xae_t12_refine_base_p(head(tgt), smap, tpset))):
            return True
        else:
            return xae_t12_fv_chk_preds(tail(tail(tgt)), head(tail(tgt)), ("type " + nm), smap)

# First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
# binder exempted, or nil. Mirrors the compiler's `xa-ref-rec-self-hit`.
def xae_t12_rec_self_hit(ts, rset, smap, tpset):
    if ((not pairp(ts)) or al_num_eq(al_len(rset), 0)):
        return None
    elif al_truthy(xae_t12_refine_p(head(ts), smap, tpset)):
        hit = xae_t12_names_alias(tail(tail(head(ts))), rset, string_downcase(str(head(tail(head(ts))))))
        if (hit is None):
            return xae_t12_rec_self_hit(tail(ts), rset, smap, tpset)
        else:
            return hit
    else:
        return xae_t12_rec_self_hit(tail(ts), rset, smap, tpset)

# The lowercase names of a program's record aliases, `(type Name (record ...))` generic or not, and to a fixed point
# those of every alias whose target names one of them (`(type Cfg2 Cfg)`): the names whose use expands a record's field
# contracts. Mirrors the compiler's `xa-ref-rec-alias-set`.
def xae_t12_rec_alias_set(forms):
    tfs = xae_t12_type_forms(forms, None)
    return xae_t12_rec_alias_fix(tfs, xae_t12_rec_alias_seed(tfs, {}), 0)

# Every three-element `(type Hdr Target)` form of a program, inside `progn`, `module` and `__xa_mod_top` wrappers too.
def xae_t12_type_forms(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and al_truthy(xae_case_proper_p(f)))):
            return xae_t12_type_forms(tail(forms), acc)
        else:
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "progn") or al_equal(hn, "module")):
                return xae_t12_type_forms(tail(forms), xae_t12_type_forms(tail(f), acc))
            elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
                return xae_t12_type_forms(tail(forms), xae_t12_type_forms([nth(2, f)], acc))
            elif (al_equal(hn, "type") and al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
                return xae_t12_type_forms(tail(forms), cons(f, acc))
            else:
                return xae_t12_type_forms(tail(forms), acc)

# The names of the record alias declarations among the `type` forms `tfs` added to `acc`.
def xae_t12_rec_alias_seed(tfs, acc):
    if (not pairp(tfs)):
        return acc
    elif al_truthy(xae_t15_record_form_p(nth(2, head(tfs)))):
        return xae_t12_rec_alias_seed(tail(tfs), xae_t12_add_nom(head(tail(head(tfs))), acc))
    else:
        return xae_t12_rec_alias_seed(tail(tfs), acc)

# Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes).
def xae_t12_rec_alias_fix(tfs, set_2, n: int):
    ns = xae_t12_rec_alias_step(tfs, set_2)
    if (al_num_eq(al_len(ns), al_len(set_2)) or (n > 64)):
        return ns
    else:
        return xae_t12_rec_alias_fix(tfs, ns, al_wrap((n + 1)))

# One pass of `xae-t12-rec-alias-fix`.
def xae_t12_rec_alias_step(tfs, set_2):
    if (not pairp(tfs)):
        return set_2
    else:
        tg = nth(2, head(tfs))
        return xae_t12_rec_alias_step(tail(tfs), (
            xae_t12_add_nom(head(tail(head(tfs))), set_2)
            if (symbolp(tg) and (not (tg is None)) and (string_downcase(str(tg)) in set_2))
            else set_2
        ))

# The lowercase names of the non-generic aliases the compiler's container alias table holds (`xa-ref-collect-ctr-aliases`):
# every `(type Name T)` whose target is a container, a nullable `(? T)` or a plain name. A refined alias's predicate may
# name none of them (`xa-ref-chk-no-self`), and a container alias's element spec no container one.
def xae_t12_ctr_alias_set(tfs, smap, acc):
    if (not pairp(tfs)):
        return acc
    else:
        hdr = head(tail(head(tfs)))
        tg = nth(2, head(tfs))
        return xae_t12_ctr_alias_set(tail(tfs), smap, (
            map_put(acc, string_downcase(str(hdr)), True)
            if (symbolp(hdr) and
                (not (hdr is None)) and
                (al_truthy(xae_t12_ctr_form_p(tg, smap)) or
                    (symbolp(tg) and (not (tg is None)) and (not al_eq(tg, True)))))
            else acc
        ))

# `rset` with every plain alias and every container or nullable alias reaching a record alias (`xae-t12-ctr-reaches-p`)
# added: the names a record alias's field spec may not mention, as the compiler's record alias table and
# `xa-ref-ctr-rec-set` give them, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
def xae_t12_ctr_rec_set(tfs, smap, acc):
    if (not pairp(tfs)):
        return acc
    else:
        hdr = head(tail(head(tfs)))
        tg = nth(2, head(tfs))
        take = (
            (
                (
                    True
                    if (symbolp(tg) and (not (tg is None)) and (not al_eq(tg, True)))
                    else (xae_t12_ctr_reaches_p([tg], smap, {}, 0) if al_truthy(xae_t12_ctr_form_p(tg, smap)) else None)
                )
                if (not (hdr is None))
                else None
            )
            if symbolp(hdr)
            else None
        )
        return xae_t12_ctr_rec_set(tail(tfs), smap, (map_put(acc, string_downcase(str(hdr)), True) if al_truthy(take) else acc))

# True when a type on the worklist names a record alias (`xae-t12-recal-name`), directly or through `(? ...)`, container
# key and element types, inline record fields and container aliases (`xae-t12-ctral-rhs`), each alias followed once (at
# most 4096 steps). Mirrors the compiler's `xa-ref-ctr-reaches-p`.
def xae_t12_ctr_reaches_p(stk, smap, seen, n: int) -> bool:
    if ((not pairp(stk)) or (n > 4096)):
        return None
    else:
        u = xae_t12_unwrap_opt(head(stk))
        cn = xae_t12_ctral_name(u, smap, {})
        if (not al_equal(xae_t12_recal_name(u, smap, {}), "")):
            return True
        elif ((not al_equal(cn, "")) and (not (cn in seen))):
            return xae_t12_ctr_reaches_p(cons(xae_t12_ctral_rhs(cn, smap, 0), tail(stk)), smap, map_put(seen, cn, True), al_wrap((n + 1)))
        else:
            return xae_t12_ctr_reaches_p(append(xae_t12_type_kids(u, smap), tail(stk)), smap, seen, al_wrap((n + 1)))

# Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
# (`xae-t12-rec-leaves`), each spec's predicates against its own binder: a record alias is expanded at every use site
# like a refined one, so `(type E (record (:k (i64 q (= q y)))))` read the caller's `y`. Mirrors `xa-ref-fv-chk-rec`.
def xae_t12_fv_chk_rec(ts, ctx: str, smap, tpset):
    if (not pairp(ts)):
        return True
    elif al_truthy(xae_t12_refine_p(head(ts), smap, tpset)):
        xae_t12_fv_chk_preds(tail(tail(head(ts))), head(tail(head(ts))), ctx, smap)
        return xae_t12_fv_chk_rec(tail(ts), ctx, smap, tpset)
    else:
        return xae_t12_fv_chk_rec(tail(ts), ctx, smap, tpset)

# First refined-alias name mentioned anywhere inside a predicate, in a value or a type position alike; such a
# predicate would re-enter the alias being expanded, so it fails closed instead of growing without bound.
# The refinement's own binder is exempt: it is a local binding that may legally share an alias's spelling. Quoted data,
# vector literals and the template part of a `quasiquote` are skipped, as the compiler's `xa-ref-names-alias-loop`
# skips them: `'(Even b)` is data, and reading it as a mention rejected an alias the compiler accepts.
def xae_t12_names_alias(e, rtab, bnd: str):
    return xae_t12_names_alias_loop([e], rtab, bnd)

# Worklist half of `xae-t12-names-alias` over element forms only, as the compiler's scan: every element of a node is
# pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
def xae_t12_names_alias_loop(stk, rtab, bnd: str):
    if (not pairp(stk)):
        return None
    else:
        e = head(stk)
        hs = (
            string_downcase(str(head(e)))
            if (pairp(e) and symbolp(head(e)) and (not (head(e) is None)))
            else ""
        )
        if (symbolp(e) and
            (not (e is None)) and
            (not al_equal(string_downcase(str(e)), bnd)) and
            (string_downcase(str(e)) in rtab)):
            return string_downcase(str(e))
        elif (not pairp(e)):
            return xae_t12_names_alias_loop(tail(stk), rtab, bnd)
        elif (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
            return xae_t12_names_alias_loop(tail(stk), rtab, bnd)
        elif al_equal(hs, "quasiquote"):
            return xae_t12_names_alias_loop(append(xae_t12_qq_code(e), tail(stk)), rtab, bnd)
        else:
            return xae_t12_names_alias_loop(xae_t12_push_elems(e, tail(stk)), rtab, bnd)

# Collects the lowercase name of every refined `(type Name (Base b pred ...))` alias in a program, so the
# self-reference check knows which names re-enter a refinement.
def xae_t12_collect_ref_aliases(forms, smap, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        if (not (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))):
            return xae_t12_collect_ref_aliases(tail(forms), smap, acc)
        else:
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "progn") or al_equal(hn, "module")) and al_truthy(xae_case_proper_p(f))):
                return xae_t12_collect_ref_aliases(tail(forms), smap, xae_t12_collect_ref_aliases(tail(f), smap, acc))
            elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
                return xae_t12_collect_ref_aliases(tail(forms), smap, xae_t12_collect_ref_aliases([nth(2, f)], smap, acc))
            elif (al_equal(hn, "type") and
                al_num_eq(xae_proper_list_len_loop(f, 0), 3) and
                al_truthy(xae_t12_refine_shape_p(nth(2, f)))):
                return xae_t12_collect_ref_aliases(tail(forms), smap, xae_t12_add_nom(nth(1, f), acc))
            else:
                return xae_t12_collect_ref_aliases(tail(forms), smap, acc)

# Walks a whole expanded program applying the alias capture checks of pass `mode` (`xae-t12-chk-alias-fv`, under the
# ban sets `bans`) to every `(type ...)` declaration, inside `progn`, `module` and rewritten `__xa_mod_top` wrappers alike.
def xae_t12_chk_aliases(forms, smap, bans, mode: int):
    if (not pairp(forms)):
        return True
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "progn") or al_equal(hn, "module")) and al_truthy(xae_case_proper_p(f))):
                xae_t12_chk_aliases(tail(f), smap, bans, mode)
            elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
                xae_t12_chk_aliases([nth(2, f)], smap, bans, mode)
            elif al_equal(hn, "type"):
                xae_t12_chk_alias_fv(f, smap, bans, mode)
            else:
                True
        else:
            True
        return xae_t12_chk_aliases(tail(forms), smap, bans, mode)

# Free call heads of a predicate list: the function names its calls reach from the declaration site.
def xae_t12_hy_heads(ps, smap, hs):
    if (not pairp(ps)):
        return hs
    else:
        return xae_t12_hy_heads(tail(ps), smap, xae_t12_fv_scan([cons(head(ps), {})], None, None, hs, smap, 0))

# Free names of a predicate list: every function it calls and every value name it reads without binding it itself, a
# function passed by value (`(funcall even-p y)`) included. Mirrors the compiler's `xa-ref-free-refs`.
def xae_t12_free_refs(ps, smap, hs):
    if (not pairp(ps)):
        return hs
    else:
        return xae_t12_free_refs(tail(ps), smap, xae_t12_fv_scan([cons(head(ps), {})], None, True, hs, smap, 0))

# Alias-contributed predicates of a binder or return annotation over `to`, one `(let ((b to)) p ...)` per chain level
# (`xae-t12-lvl-lets`): those of a refined alias name, of the refined alias base of an inline spec, of the inner type of
# a nullable `(? T)`, of every field type of an inline record (`xae-t12-rec-leaves`), of every element and key type of a
# container annotation (`xae-t12-ctr-elems`), every element predicate of a container alias (`xae-t12-ctr-alias-part`),
# or (`ret`) of the type heading a two-element `(T pred)` return with a predicate-shaped `pred`
# (`xae-t12-ret-pred-form-p`). A type parameter of `tpset` and any other annotation contribute nothing, and an inline
# predicate belongs to its own use site. Scanning each level under its own binder, never the renamed predicates, keeps
# `(p 1)` from reading as a call of `to`. Mirrors `xa-ref-alias-part`.
def xae_t12_alias_part(rawt, smap, tpset, to, ret: bool):
    if al_truthy(xae_t12_opt_type_p(rawt)):
        return xae_t12_alias_part(head(tail(rawt)), smap, tpset, to, None)
    elif al_truthy(xae_t15_record_form_p(rawt)):
        return xae_t12_alias_parts(xae_t12_rec_leaves([rawt], None), smap, tpset, to, None)
    elif pairp(xae_t12_ctr_elems(rawt, smap)):
        return xae_t12_alias_parts(xae_t12_ctr_elems(rawt, smap), smap, tpset, to, None)
    elif (al_truthy(ret) and
        pairp(rawt) and
        al_num_eq(xae_proper_list_len_loop(rawt, 0), 2) and
        al_truthy(xae_t12_ret_pred_form_p(head(tail(rawt)), smap, tpset))):
        return xae_t12_alias_part(head(rawt), smap, tpset, to, None)
    else:
        r = (xae_t12_refine_of(rawt, smap, tpset) if (symbolp(rawt) and (not (rawt is None))) else (xae_t12_refine_of(head(rawt), smap, tpset) if (pairp(rawt) and al_truthy(xae_t12_refine_p(rawt, smap, tpset))) else None))
        if (not (r is None)):
            return xae_t12_lvl_lets(tail(r), head(r), to, None, None)
        elif (not al_equal(xae_t12_recal_name(rawt, smap, tpset), "")):
            return xae_t12_rec_alias_part(rawt, smap, tpset, to)
        elif (symbolp(rawt) and (not (rawt is None))):
            return xae_t12_ctr_alias_part(rawt, smap, tpset, to)
        else:
            return None

# Every field predicate of the record a record alias names (`(type E (record (:port Pos)))` or
# `(type E (record (:port (i64 p (pos-p p)))))`, chained or generic), inline field specs included, plus any
# alias-contributed predicates of a generic record alias's type arguments. Mirrors `xae-t12-ctr-alias-part`.
def xae_t12_rec_alias_part(rawt, smap, tpset, to):
    nm = xae_t12_recal_name(rawt, smap, tpset)
    rhs = (None if al_equal(nm, "") else xae_t12_recal_rhs(nm, smap, 0))
    arec = (None if al_equal(nm, "") else xae_lookup_alias(nm, smap))
    rtps = (
        xae_tparam_set(al_at(arec, 0), tpset)
        if ((not (arec is None)) and pairp(al_at(arec, 0)))
        else tpset
    )
    own = (
        None
        if (rhs is None)
        else xae_t12_ctr_full_parts([rhs], smap, rtps, to, None, map_put({}, nm, True), 0)
    )
    if pairp(rawt):
        return append(own, xae_t12_alias_parts(tail(rawt), smap, tpset, to, None))
    else:
        return own

# Every element and key predicate of the container a container alias name declares (`(type Evens (list Even))`,
# chained or nullable), inline element specs included: the declaration is expanded at the use site. nil for a type
# parameter of `tpset` or any other name. Mirrors the compiler's `xa-ref-ctr-alias-part`.
def xae_t12_ctr_alias_part(rawt, smap, tpset, to):
    nm = string_downcase(str(rawt))
    if (nm in tpset):
        return None
    else:
        rhs = xae_t12_ctr_alias_rhs(nm, smap, 0)
        if (rhs is None):
            return None
        else:
            return xae_t12_ctr_full_parts([rhs], smap, tpset, to, None, map_put({}, nm, True), 0)

# The target the non-generic alias `nm` declares, followed through plain and nullable alias chains (16 hops), when it
# is a container or a nullable container whose elements may be refined; nil otherwise.
def xae_t12_ctr_alias_rhs(nm: str, smap, n: int):
    arec = (None if (n > 16) else xae_lookup_alias(nm, smap))
    if ((arec is None) or (not (al_at(arec, 0) is None))):
        return None
    else:
        u = xae_t12_unwrap_opt(al_at(arec, 1))
        if pairp(xae_t12_ctr_ref_elems(u, smap)):
            return al_at(arec, 1)
        elif (symbolp(u) and (not (u is None))):
            return xae_t12_ctr_alias_rhs(string_downcase(str(u)), smap, al_wrap((n + 1)))
        else:
            return None

# Worker of `xae-t12-ctr-alias-part` over a worklist of types as written: the predicate levels of every refined alias
# and inline refinement spec found through `(? ...)` wrappers, container elements, record fields and container aliases
# (each followed once, `seen`), one `(let ((b to)) p ...)` each, at most 512 steps.
def xae_t12_ctr_full_parts(todo, smap, tpset, to, acc, seen, n: int):
    if ((not pairp(todo)) or (n > 512)):
        return acc
    else:
        u = xae_t12_unwrap_opt(head(todo))
        rest = tail(todo)
        if (symbolp(u) and (not (u is None))):
            nm = string_downcase(str(u))
            r = xae_t12_refine_of(u, smap, tpset)
            rnm = ("" if ((not (r is None)) or (nm in seen)) else xae_t12_recal_name(u, smap, tpset))
            crhs = (
                None
                if ((not (r is None)) or (not al_equal(rnm, "")) or (nm in seen) or (nm in tpset))
                else xae_t12_ctr_alias_rhs(nm, smap, 0)
            )
            if (not (r is None)):
                return xae_t12_ctr_full_parts(rest, smap, tpset, to, append(acc, xae_t12_lvl_lets(tail(r), head(r), to, None, None)), seen, al_wrap((n + 1)))
            elif (not al_equal(rnm, "")):
                arec = xae_lookup_alias(rnm, smap)
                rtps = (
                    xae_tparam_set(al_at(arec, 0), tpset)
                    if ((not (arec is None)) and pairp(al_at(arec, 0)))
                    else tpset
                )
                acc1 = xae_t12_ctr_full_parts([xae_t12_recal_rhs(rnm, smap, 0)], smap, rtps, to, acc, map_put(seen, rnm, True), al_wrap((n + 1)))
                return xae_t12_ctr_full_parts(rest, smap, tpset, to, acc1, map_put(seen, rnm, True), al_wrap((n + 1)))
            elif (not (crhs is None)):
                return xae_t12_ctr_full_parts(cons(crhs, rest), smap, tpset, to, acc, map_put(seen, nm, True), al_wrap((n + 1)))
            else:
                return xae_t12_ctr_full_parts(rest, smap, tpset, to, acc, seen, al_wrap((n + 1)))
        elif (not al_equal(xae_t12_recal_name(u, smap, tpset), "")):
            rnm = xae_t12_recal_name(u, smap, tpset)
            acc1 = (
                acc
                if (rnm in seen)
                else (
                    lambda arec:
                        (
                            lambda rtps:
                                xae_t12_ctr_full_parts([xae_t12_recal_rhs(rnm, smap, 0)], smap, rtps, to, acc, map_put(seen, rnm, True), al_wrap((n + 1)))
                        )((
                                xae_tparam_set(al_at(arec, 0), tpset)
                                if ((not (arec is None)) and pairp(al_at(arec, 0)))
                                else tpset
                            ))
                )(xae_lookup_alias(rnm, smap))
            )
            acc2 = (append(acc1, xae_t12_alias_parts(tail(u), smap, tpset, to, None)) if pairp(u) else acc1)
            return xae_t12_ctr_full_parts(rest, smap, tpset, to, acc2, map_put(seen, rnm, True), al_wrap((n + 1)))
        elif al_truthy(xae_t12_refine_p(u, smap, tpset)):
            return xae_t12_ctr_full_parts(cons(head(u), rest), smap, tpset, to, append(acc, xae_t12_lvl_lets(tail(tail(u)), string_downcase(str(head(tail(u)))), to, None, None)), seen, al_wrap((n + 1)))
        elif pairp(xae_t12_ctr_ref_elems(u, smap)):
            return xae_t12_ctr_full_parts(append(xae_t12_ctr_ref_elems(u, smap), rest), smap, tpset, to, acc, seen, al_wrap((n + 1)))
        elif al_truthy(xae_t15_record_form_p(u)):
            return xae_t12_ctr_full_parts(append(xae_t12_rec_leaves([u], None), rest), smap, tpset, to, acc, seen, al_wrap((n + 1)))
        else:
            return xae_t12_ctr_full_parts(rest, smap, tpset, to, acc, seen, al_wrap((n + 1)))

# `xae-t12-alias-part` of every field type of an inline record (`xae-t12-rec-leaves`), appended in turn.
def xae_t12_alias_parts(ts, smap, tpset, to, acc):
    if (not pairp(ts)):
        return acc
    else:
        return xae_t12_alias_parts(tail(ts), smap, tpset, to, append(acc, xae_t12_alias_part(head(ts), smap, tpset, to, None)))

# True for a nullable `(? T)` type annotation.
def xae_t12_opt_type_p(texpr) -> bool:
    return (
        pairp(texpr) and
        (
            symbolp(head(texpr)) and
            (
                al_bool((not (head(texpr) is None))) and
                (
                    al_equal(string_downcase(str(head(texpr))), "?") and
                    (pairp(tail(texpr)) and al_bool((tail(tail(texpr)) is None)))
                )
            )
        )
    )

# True for a multi-value `(values T0 T1 ...)` return annotation.
def xae_t12_values_type_p(texpr) -> bool:
    return (
        pairp(texpr) and
        (
            symbolp(head(texpr)) and
            (
                al_bool((not (head(texpr) is None))) and
                (al_equal(string_downcase(str(head(texpr))), "values") and pairp(tail(texpr)))
            )
        )
    )

# Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
# multi-value `(values T0 T1 ...)` return, slot `k` checked over `result` / `__xa_cr<k>` (`xae-t12-values-ret-preds`).
def xae_t12_hy_chk_ret(rawret, locals, smap, tpset, ctx: str):
    if al_truthy(xae_t12_values_type_p(rawret)):
        return xae_t12_hy_chk_binders(xae_t12_slot_specs(tail(rawret), 0, None), locals, smap, tpset, ctx)
    else:
        return xae_t12_hy_chk(xae_t12_alias_part(rawret, smap, tpset, sym("result"), True), locals, smap, ctx)

# The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
def xae_t12_slot_specs(slots, idx: int, acc):
    if (not pairp(slots)):
        return reverse(acc)
    else:
        return xae_t12_slot_specs(tail(slots), al_wrap((idx + 1)), cons(
            [(sym("result") if al_num_eq(idx, 0) else string_to_symbol(("__xa_cr" + str(idx)))), head(slots)],
            acc
        ))

# First key of `ks` that the local set binds, or nil.
def xae_t12_hy_first_hit(ks, locals):
    if (not pairp(ks)):
        return None
    elif (head(ks) in locals):
        return head(ks)
    else:
        return xae_t12_hy_first_hit(tail(ks), locals)

# Rejects a contract whose alias predicates call a name a local binding of the expansion site shadows, with the
# compiler's exact diagnostic: the synthesized `requires` / `ensures` would call that local instead.
def xae_t12_hy_chk(ps, locals, smap, ctx: str):
    if ((ps is None) or al_num_eq(al_len(locals), 0)):
        return True
    else:
        hit = xae_t12_hy_first_hit(map_keys(xae_t12_hy_heads(ps, smap, {})), locals)
        if (hit is None):
            return True
        else:
            return xae_raise(("Type error: refinement predicate expanded in " + ctx + " calls " + hit + ", which a local binding of the same name shadows there; rename that local"))

# Hygiene of every refined-alias binder of a parameter or field list against the local set.
def xae_t12_hy_chk_binders(ps, locals, smap, tpset, ctx: str):
    if (not pairp(ps)):
        return True
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        symbolp(head(head(ps))) and
        (not (head(head(ps)) is None))):
        xae_t12_hy_chk(xae_t12_alias_part(head(tail(head(ps))), smap, tpset, head(head(ps)), None), locals, smap, ctx)
        return xae_t12_hy_chk_binders(tail(ps), locals, smap, tpset, ctx)
    else:
        return xae_t12_hy_chk_binders(tail(ps), locals, smap, tpset, ctx)

# Hygiene of one `def` / `defun` / `impl` or trait method: parameter predicates against the parameter names its
# `requires` sees, the return predicate against those plus `result`. `(def f ((x Even) (even-p (fn (i64) bool))) ...)`
# accepted an odd `Even` through the caller's `even-p` under `--check-contracts`. Its generic type parameters, and
# `ctps` of an enclosing trait or parameterized impl, name no alias (`(def (id E) ((x E) (even-p i64)) ...)`).
def xae_t12_hy_chk_def(f, smap, ctps):
    if (not (pairp(tail(f)) and pairp(tail(tail(f))))):
        return True
    else:
        ps = nth(2, f)
        hdr = head(tail(f))
        tpset = (map_merge(ctps, xae_t12_hdr_tps(tail(hdr), {})) if pairp(hdr) else ctps)
        locals = xae_t12_fv_add_names(ps, {})
        ctx = (string_downcase(str(head(f))) + " " + str((head(hdr) if pairp(hdr) else hdr)))
        after = tail(tail(tail(f)))
        xae_t12_hy_chk_binders(ps, locals, smap, tpset, ctx)
        if (pairp(after) and
            symbolp(head(after)) and
            (not (head(after) is None)) and
            al_equal(string_downcase(str(head(after))), "->") and
            pairp(tail(after))):
            return xae_t12_hy_chk_ret(head(tail(after)), map_put(locals, "result", True), smap, tpset, ctx)
        else:
            return True

# Adds the lowercase name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`,
# without raising on a malformed entry (declaration validation reports those). Mirrors `xa-ref-tp-names`.
def xae_t12_hdr_tps(ps, tps):
    if (not pairp(ps)):
        return tps
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        return xae_t12_hdr_tps(tail(ps), map_put(tps, string_downcase(str(head(ps))), True))
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and (not (head(head(ps)) is None))):
        return xae_t12_hdr_tps(tail(ps), map_put(tps, string_downcase(str(head(head(ps)))), True))
    else:
        return xae_t12_hdr_tps(tail(ps), tps)

# Type parameters a `trait` or parameterized `impl` form gives its members: `(trait (C a) ...)` and `(impl ((a Ord))
# (Ord (list a)) ...)` bind `a` in every method signature and body. Mirrors the compiler's `xa-ref-scope-tps`.
def xae_t12_ctr_tps(f, hn: str):
    if (al_equal(hn, "trait") and pairp(tail(f)) and pairp(head(tail(f)))):
        return xae_t12_hdr_tps(tail(head(tail(f))), {})
    elif (al_equal(hn, "impl") and
        pairp(tail(f)) and
        pairp(tail(tail(f))) and
        pairp(head(tail(f))) and
        pairp(nth(2, f)) and
        symbolp(head(nth(2, f))) and
        (not (head(nth(2, f)) is None)) and
        (not al_truthy((lambda h: (al_equal(h, "def") or al_equal(h, "defun")))(string_downcase(str(head(nth(2, f)))))))):
        return xae_t12_hdr_tps(head(tail(f)), {})
    else:
        return {}

# Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every field
# name, and the compiler's generated accessor `ensures` binds `result`.
def xae_t12_hy_chk_fields(fs, smap, tpset, ctx: str):
    return xae_t12_hy_chk_binders(fs, map_put(xae_t12_fv_add_names(fs, {}), "result", True), smap, tpset, ctx)

# Hygiene of one `struct` / `defstruct`, its grouped field-list syntax unwrapped exactly as the evaluator does; its own
# type parameters name no alias.
def xae_t12_hy_chk_struct(f, smap):
    if (not pairp(tail(f))):
        return True
    else:
        hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error")
        tpset = xae_tparam_set(al_at(hinfo, 2), {})
        return xae_t12_hy_chk_fields(xae_defstruct_raw_fields(tail(tail(f)), tpset, smap), smap, tpset, ("struct " + string_downcase(al_at(hinfo, 0))))

# Hygiene of every variant of one `data` declaration under its type parameters `tpset`.
def xae_t12_hy_chk_vars(vs, smap, tpset, ctx: str):
    if (not pairp(vs)):
        return True
    elif pairp(head(vs)):
        xae_t12_hy_chk_fields(xae_rewrite_fields_type_promote(tail(head(vs)), smap, tpset, None), smap, tpset, ctx)
        return xae_t12_hy_chk_vars(tail(vs), smap, tpset, ctx)
    else:
        return xae_t12_hy_chk_vars(tail(vs), smap, tpset, ctx)

# Hygiene of one `data` declaration.
def xae_t12_hy_chk_data(f, smap):
    hinfo = xae_parse_type_hdr(head(tail(f)), "Data error")
    return xae_t12_hy_chk_vars(tail(tail(f)), smap, xae_tparam_set(al_at(hinfo, 2), {}), ("data " + string_downcase(al_at(hinfo, 0))))

# True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
# a parameter list and the return arrow. Mirrors the compiler's `xa-ref-req-method-p`.
def xae_t12_req_method_p(m) -> bool:
    return (
        pairp(m) and
        (
            symbolp(head(m)) and
            (
                al_bool((not (head(m) is None))) and
                (
                    al_bool((not al_truthy(xae_impl_def_head_p(head(m))))) and
                    (
                        pairp(tail(m)) and
                        (
                            (al_bool((head(tail(m)) is None)) or pairp(head(tail(m)))) and
                            (
                                pairp(tail(tail(m))) and
                                (
                                    symbolp(nth(2, m)) and
                                    (
                                        al_bool((not (nth(2, m) is None))) and
                                        (al_equal(str(nth(2, m)), "->") and pairp(tail(tail(tail(m)))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Hygiene of every member of one trait body under its type parameters `ctps`, skipping a `:super <spec>` clause: a
# default method as a definition, and a required method's refined parameters against its parameter names and its
# refined return against those plus `result`, the scopes its carried contracts see in each impl. Mirrors the
# compiler's `xa-ref-rw-trait-sig` check.
def xae_t12_hy_trait(ms, smap, ctps):
    if (not pairp(ms)):
        return True
    elif (symbolp(head(ms)) and
        (not (head(ms) is None)) and
        al_equal(string_downcase(str(head(ms))), ":super")):
        return xae_t12_hy_trait((tail(tail(ms)) if pairp(tail(ms)) else None), smap, ctps)
    elif (pairp(head(ms)) and al_truthy(xae_impl_def_head_p(head(head(ms))))):
        xae_t12_hy_chk_def(head(ms), smap, ctps)
        return xae_t12_hy_trait(tail(ms), smap, ctps)
    elif al_truthy(xae_t12_req_method_p(head(ms))):
        m = head(ms)
        locals = xae_t12_fv_add_names(head(tail(m)), {})
        ctx = ("method " + string_downcase(str(head(m))))
        xae_t12_hy_chk_binders(head(tail(m)), locals, smap, ctps, ctx)
        xae_t12_hy_chk_ret(nth(3, m), map_put(locals, "result", True), smap, ctps, ctx)
        return xae_t12_hy_trait(tail(ms), smap, ctps)
    else:
        return xae_t12_hy_trait(tail(ms), smap, ctps)

# Applies the contract hygiene checks to every definition, `impl` / trait method, `struct` and `data` declaration
# of an expanded program, inside `progn` and `__xa_mod_top` wrappers alike; `ctps` are the type parameters of an
# enclosing trait or parameterized impl.
def xae_t12_hy_program(forms, smap, ctps):
    if (not pairp(forms)):
        return True
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and al_truthy(xae_case_proper_p(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "progn") or al_equal(hn, "module")):
                xae_t12_hy_program(tail(f), smap, ctps)
            elif al_equal(hn, "impl"):
                xae_t12_hy_program(tail(f), smap, map_merge(ctps, xae_t12_ctr_tps(f, hn)))
            elif al_equal(hn, "trait"):
                xae_t12_hy_trait(tail(tail(f)), smap, map_merge(ctps, xae_t12_ctr_tps(f, hn)))
            elif (al_equal(hn, "__xa_mod_top") and (xae_proper_list_len_loop(f, 0) >= 3)):
                xae_t12_hy_program([nth(2, f)], smap, ctps)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                xae_t12_hy_chk_def(f, smap, ctps)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                xae_t12_hy_chk_struct(f, smap)
            elif (al_equal(hn, "data") and pairp(tail(f))):
                xae_t12_hy_chk_data(f, smap)
            else:
                True
        else:
            True
        return xae_t12_hy_program(tail(forms), smap, ctps)

# Rejects a written type annotation the compiler reads as an ill-formed type application of a refinement's 0-arity base
# (`xa-ref-spec-kind`), with its arity diagnostic: a refinement spec `(Base b pred ...)` whose binder `b` is a type
# parameter of its scope `tps`, and a spec written anywhere but where the desugaring reads one, so inside a `fn` /
# `or` / generic-struct argument, a unique container, a `lambda` return's `values` slot or an alias body's `(? T)`,
# where alien-eval accepted it and dropped the predicate. The element and key types of a `list` / `vec` / `pvec` /
# `map` in a refinement position are refinement positions themselves (Wave-T18D container-element refinements).
# `mode` names where the annotation sits (`xae-t12-tp-chk-loop`). A refinement's own predicates are code, not types.
def xae_t12_tp_chk_type(texpr, smap, tps, mode: int):
    return xae_t12_tp_chk_loop([cons(texpr, mode)], smap, tps)

# Worklist half of `xae-t12-tp-chk-type` over `(node . mode)` items. Mode 0 is a nested type position, which holds no
# refinement; 1 is a parameter, field or typed binder, a refinement through any `(? T)`; 2 is a definition's return,
# which adds each `(values ...)` slot and the head of a two-element `(T pred)` return (split as `xae-split-ret-refinement-tp`
# splits it; a two-element type such as `(list T)` stays a type); 3 is a `lambda` return, which adds only that head; 4
# is an alias body, a refinement only as it stands. A `(fn (P ...) R)` parameter list is a list of types, each a nested
# type position, never itself a type node: `(i64 str (list i64))` only looks like a refinement, and reading it as one
# rejected every valid `(fn (i64 str (list i64)) i64)` (`xae-t12-unrefine` reads it the same way). A Wave-T15 record in
# any of the modes 1 to 4 makes each field type a mode-1 position (`xae-t12-rec-push`), as the compiler's record
# desugaring reads it; read as nested type positions, every refined record field failed "Type i64 expects 0 type arguments".
def xae_t12_tp_chk_loop(stk, smap, tps):
    if (not pairp(stk)):
        return True
    else:
        x = head(head(stk))
        m = tail(head(stk))
        rem = tail(stk)
        if (not pairp(x)):
            return xae_t12_tp_chk_loop(rem, smap, tps)
        elif ((m >= 1) and (m <= 3) and al_truthy(xae_t12_opt_type_p(x))):
            return xae_t12_tp_chk_loop(cons(cons(head(tail(x)), 1), rem), smap, tps)
        elif ((m >= 1) and al_truthy(xae_t15_record_form_p(x))):
            return xae_t12_tp_chk_loop(xae_t12_rec_push(tail(x), rem), smap, tps)
        elif (al_num_eq(m, 2) and al_truthy(xae_t12_values_type_p(x))):
            return xae_t12_tp_chk_loop(xae_t12_qq_push_elems(tail(x), 1, rem), smap, tps)
        elif ((al_num_eq(m, 2) or al_num_eq(m, 3)) and
            al_num_eq(xae_proper_list_len_loop(x, 0), 2) and
            al_truthy(xae_case_proper_p(x)) and
            (not (tail(xae_split_ret_refinement_tp(x, smap, tps)) is None))):
            return xae_t12_tp_chk_loop(cons(cons(head(x), 1), rem), smap, tps)
        elif al_truthy(xae_t12_fn_type_p(x)):
            return xae_t12_tp_chk_loop(xae_t12_qq_push_elems(head(tail(x)), 0, xae_t12_qq_push_elems(tail(tail(x)), 0, rem)), smap, tps)
        elif ((m >= 1) and pairp(xae_t12_ctr_ref_elems(x, smap))):
            return xae_t12_tp_chk_loop(xae_t12_tp_push_elems(xae_t12_ctr_ref_elems(x, smap), rem), smap, tps)
        elif (al_num_eq(m, 0) and al_truthy(xae_t12_refine_p(x, smap, tps))):
            return xae_t12_raise_tapp(x, smap)
        elif al_truthy(xae_t12_binder_tp_p(x, smap, tps)):
            return xae_t12_raise_tapp(x, smap)
        elif (al_truthy(xae_t12_refine_p(x, smap, tps)) or
            (symbolp(head(x)) and
                (not (head(x) is None)) and
                al_equal(string_downcase(str(head(x))), "quote"))):
            return xae_t12_tp_chk_loop(rem, smap, tps)
        else:
            return xae_t12_tp_chk_loop(xae_t12_qq_push_elems(x, 0, rem), smap, tps)

# True for a `(fn (P ...) R [eff])` / `(function ...)` type with a parameter list.
def xae_t12_fn_type_p(x) -> bool:
    return (
        (
            (
                (
                    (
                        (lambda h: (al_equal(h, "fn") or al_equal(h, "function")))(string_downcase(str(head(x))))
                        if pairp(head(tail(x)))
                        else None
                    )
                    if pairp(tail(x))
                    else None
                )
                if (not (head(x) is None))
                else None
            )
            if symbolp(head(x))
            else None
        )
        if pairp(x)
        else None
    )

# Pushes the element and key types of a container in a refinement position onto the `(node . mode)` worklist: each a
# refinement position (mode 1), except an inline record, read through any `(? ...)`, whose refined fields the
# compiler's element checks do not read, so it stays a nested type position (mode 0) as it was before Wave-T18D.
def xae_t12_tp_push_elems(es, stk):
    if (not pairp(es)):
        return stk
    elif al_truthy(xae_t15_record_form_p(xae_t12_unwrap_opt(head(es)))):
        return xae_t12_tp_push_elems(tail(es), cons(cons(head(es), 0), stk))
    else:
        return xae_t12_tp_push_elems(tail(es), cons(cons(head(es), 1), stk))

# Pushes the type of every `(:k T)` / `(:k :opt T)` field of a record's items onto the `(node . mode)` worklist as a
# mode-1 position; an `&open` row and any malformed item push nothing (the record validator reports those).
def xae_t12_rec_push(items, stk):
    if (not pairp(items)):
        return stk
    elif (pairp(head(items)) and
        al_truthy(xae_case_proper_p(head(items))) and
        al_num_eq(xae_proper_list_len_loop(head(items), 0), 2)):
        return xae_t12_rec_push(tail(items), cons(cons(head(tail(head(items))), 1), stk))
    elif (pairp(head(items)) and
        al_truthy(xae_case_proper_p(head(items))) and
        al_num_eq(xae_proper_list_len_loop(head(items), 0), 3)):
        return xae_t12_rec_push(tail(items), cons(cons(nth(2, head(items)), 1), stk))
    else:
        return xae_t12_rec_push(tail(items), stk)

# The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
def xae_t12_tail(k: int, x):
    if al_num_eq(k, 0):
        return x
    elif pairp(x):
        return xae_t12_tail(al_wrap((k - 1)), tail(x))
    else:
        return None

# Element `k` of `x`, or nil past its end.
def xae_t12_nth_or(k: int, x):
    tl = xae_t12_tail(k, x)
    if pairp(tl):
        return head(tl)
    else:
        return None

# True for a `def` / `def-` / `defun` / `defun-local` head name.
def xae_t12_def_hs_p(hs: str) -> bool:
    return (
        al_equal(hs, "def") or
        (al_equal(hs, "def-") or (al_equal(hs, "defun") or al_equal(hs, "defun-local")))
    )

# True when a definition or `lambda` tail starts with a `-> RetType` annotation.
def xae_t12_arrow_p(rest) -> bool:
    return (
        pairp(rest) and
        (
            symbolp(head(rest)) and
            (
                al_bool((not (head(rest) is None))) and
                (al_equal(string_downcase(str(head(rest))), "->") and pairp(tail(rest)))
            )
        )
    )

# Type parameters a declaration opens for everything inside it, added to `tps`: a generic definition, `trait`, generic
# `struct` / `defstruct` / `data` or `type` header, and a parameterized `impl`. Only a form in declaration position is
# a declaration (`xae-t12-sc-decl`). Mirrors `xa-ref-scope-tps`.
def xae_t12_sc_tps(x, hs: str, tps):
    if ((al_truthy(xae_t12_def_hs_p(hs)) or
            al_equal(hs, "trait") or
            al_equal(hs, "struct") or
            al_equal(hs, "defstruct") or
            al_equal(hs, "data") or
            al_equal(hs, "type")) and
        pairp(tail(x)) and
        pairp(head(tail(x)))):
        return xae_t12_hdr_tps(tail(head(tail(x))), tps)
    elif al_equal(hs, "impl"):
        return map_merge(tps, xae_t12_ctr_tps(x, hs))
    else:
        return tps

# The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
def xae_t12_sc_env_add(bs, env):
    return cons(xae_t12_fv_add_names(bs, head(env)), tail(env))

# The walker scope `env` with the one lowercase name `s` added to its value binders.
def xae_t12_sc_env_put(s: str, env):
    return cons(map_put(head(env), s, True), tail(env))

# Pushes every element of a (possibly dotted) form list under one scope; an atom tail holds no form.
def xae_t12_sc_push_list(xs, env, stk):
    if pairp(xs):
        return xae_t12_sc_push_list(tail(xs), env, cons(cons(head(xs), env), stk))
    else:
        return stk

# Pushes every element of a (possibly dotted) form list as a form in declaration position, a `#(form env)` item.
def xae_t12_sc_push_decls(xs, env, stk):
    if pairp(xs):
        return xae_t12_sc_push_decls(tail(xs), env, cons([head(xs), env], stk))
    else:
        return stk

# Explicit-stack walk of an expanded program over `(node . (locals . tps))` expression items and `#(form env)` items of
# forms in declaration position (`xae-t12-sc-decl`), `locals` the value binders and `tps` the generic type parameters
# in scope: every written type annotation is checked for a refinement binder naming a type parameter of its scope
# (`xae-t12-tp-chk-type`), and every refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder for the
# use-site hygiene of the check `xae-t12-check-typed-binder` runs, inside inline refinement predicates too, which are
# code. Quoted data and vector literals hold no code, and a `quasiquote` only its holes. Mirrors the compiler's
# `xa-ref-hy-walk`.
def xae_t12_sc_walk(stk, smap):
    if (not pairp(stk)):
        return True
    elif vecp(head(stk)):
        return xae_t12_sc_walk(xae_t12_sc_decl(al_at(head(stk), 0), al_at(head(stk), 1), tail(stk), smap), smap)
    elif (not pairp(head(head(stk)))):
        return xae_t12_sc_walk(tail(stk), smap)
    else:
        x = head(head(stk))
        hs = (string_downcase(str(head(x))) if (symbolp(head(x)) and (not (head(x) is None))) else "")
        env = tail(head(stk))
        if (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
            return xae_t12_sc_walk(tail(stk), smap)
        elif al_equal(hs, "quasiquote"):
            return xae_t12_sc_walk(xae_t12_sc_push_list(xae_t12_qq_code(x), env, tail(stk)), smap)
        else:
            xae_t12_sc_chk_node(x, hs, env, smap)
            return xae_t12_sc_walk(xae_t12_sc_push(x, hs, env, tail(stk), smap), smap)

# True for a head that declares something in declaration position: a definition, `trait`, `impl`, macro, `struct`,
# `data` or `type`.
def xae_t12_decl_hs_p(hs: str) -> bool:
    return al_or(
        xae_t12_def_hs_p(hs),
        lambda: (
            al_equal(hs, "trait") or
            (
                al_equal(hs, "impl") or
                (
                    al_equal(hs, "defmacro") or
                    (
                        al_equal(hs, "struct") or
                        (al_equal(hs, "defstruct") or (al_equal(hs, "data") or al_equal(hs, "type")))
                    )
                )
            )
        )
    )

# Checks and pushes one form in declaration position: a top-level form, an element of a `progn` / `module` or the form
# of a `__xa_mod_top` wrapper there, or a member of an `impl` / `trait` body there. Only there does a definition,
# `struct`, `data`, `type`, `trait` or `impl` head declare anything, opening its header's type parameters
# (`xae-t12-sc-tps`); in an expression it calls a local of that name, whose arguments are code: `(type (+ 0 p) ...)`
# read `p` as a type parameter and falsely rejected a spec binder `p`, and `(type (let (((a Even) y)) a))` dropped the
# `let` from every check. Mirrors the compiler's `xa-ref-hy-push-decl`.
def xae_t12_sc_decl(f, env, stk, smap):
    hs = (
        string_downcase(str(head(f)))
        if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)))
        else ""
    )
    if (al_equal(hs, "progn") or al_equal(hs, "module")):
        return xae_t12_sc_push_decls(tail(f), env, stk)
    elif (al_equal(hs, "__xa_mod_top") and pairp(tail(f)) and pairp(tail(tail(f)))):
        return cons([nth(2, f), env], stk)
    elif (not al_truthy(xae_t12_decl_hs_p(hs))):
        return cons(cons(f, env), stk)
    else:
        denv = cons(head(env), xae_t12_sc_tps(f, hs, tail(env)))
        xae_t12_sc_chk_decl(f, hs, denv, smap)
        return xae_t12_sc_push_decl(f, hs, denv, stk, smap)

# The declaration-scope checks one declaration owes: the types of a definition's parameters and return, of the fields
# of a `struct` or of every `data` variant, of an alias body and of a `trait`'s required-method signatures
# (`xae-t12-tp-chk-type`).
def xae_t12_sc_chk_decl(f, hs: str, env, smap):
    tps = tail(env)
    if al_truthy(xae_t12_def_hs_p(hs)):
        return xae_t12_sc_chk_sig(xae_t12_nth_or(2, f), xae_t12_tail(3, f), smap, tps, 2)
    elif (al_equal(hs, "struct") or al_equal(hs, "defstruct")):
        return xae_t12_sc_chk_fields(xae_defstruct_raw_fields(xae_t12_tail(2, f), tps, smap), smap, tps)
    elif al_equal(hs, "data"):
        return xae_t12_sc_chk_variants(xae_t12_tail(2, f), smap, tps)
    elif (al_equal(hs, "type") and al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
        return xae_t12_tp_chk_type(nth(2, f), smap, tps, 4)
    elif al_equal(hs, "trait"):
        return xae_t12_sc_chk_trait(xae_t12_tail(2, f), smap, tps)
    else:
        return True

# Pushes the code of one declaration under the scopes its checks see: a definition's parts (`xae-t12-sc-push-def`), an
# `impl`'s members as declarations in turn, a `trait`'s members (`xae-t12-sc-push-trait`), a macro body under its
# parameters, the field specs of a `struct` or of every `data` variant under the field names and `result`, the
# predicates of a refined alias `(type Name (Base b pred ...))` under its binder, and those of each field spec of a
# record alias `(type Name (record ...))`, generic or not, under the spec's binder and the alias's type parameters
# (`xae-t12-sc-push-raw-leaves`): every use expands them, so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0)))
# p)) t)))))` ran here while the compiler rejected `(R (list i64))`. A generic refined alias's predicates are read by
# neither tool, and so not walked. Mirrors the compiler's `xa-ref-chk-rec-decls`.
def xae_t12_sc_push_decl(f, hs: str, env, stk, smap):
    if al_truthy(xae_t12_def_hs_p(hs)):
        return xae_t12_sc_push_def(xae_t12_nth_or(2, f), xae_t12_tail(3, f), env, stk, smap)
    elif al_equal(hs, "impl"):
        return xae_t12_sc_push_decls(tail(f), env, stk)
    elif al_equal(hs, "trait"):
        return xae_t12_sc_push_trait(xae_t12_tail(2, f), env, stk, smap)
    elif al_equal(hs, "defmacro"):
        return xae_t12_sc_push_list(tail(f), xae_t12_sc_env_add(xae_t12_nth_or(2, f), env), stk)
    elif (al_equal(hs, "struct") or al_equal(hs, "defstruct")):
        return xae_t12_sc_push_fields(xae_defstruct_raw_fields(xae_t12_tail(2, f), tail(env), smap), env, stk, smap)
    elif al_equal(hs, "data"):
        return xae_t12_sc_push_vars(xae_t12_tail(2, f), env, stk, smap)
    elif (not al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
        return stk
    elif al_truthy(xae_t15_record_form_p(nth(2, f))):
        return xae_t12_sc_push_raw_leaves(xae_t12_rec_leaves([nth(2, f)], None), env, stk, smap)
    elif (symbolp(head(tail(f))) and
        (not (head(tail(f)) is None)) and
        al_truthy(xae_t12_refine_p(nth(2, f), smap, tail(env)))):
        return xae_t12_sc_push_spec(nth(2, f), env, stk, smap)
    else:
        return stk

# Pushes the predicates of each refinement spec among a record's field types `ts` under `env` plus the spec's binder;
# a field naming a record alias is left to that alias's own declaration walk.
def xae_t12_sc_push_raw_leaves(ts, env, stk, smap):
    if (not pairp(ts)):
        return stk
    elif al_truthy(xae_t12_refine_p(head(ts), smap, tail(env))):
        return xae_t12_sc_push_raw_leaves(tail(ts), env, xae_t12_sc_push_list(tail(tail(head(ts))), xae_t12_sc_env_put(string_downcase(str(head(tail(head(ts))))), env), stk), smap)
    else:
        return xae_t12_sc_push_raw_leaves(tail(ts), env, stk, smap)

# Pushes the sub-forms of one expression node with the scope each sees, as the compiler's `xa-ref-hy-push` does: `let`
# initializers outside and bodies inside the binders, `let*` initializers under the binders before them, each typed
# binder's inline spec under the binders its check sees (`xae-t12-sc-push-bnd-specs`), `lambda` parts under its
# parameters (`xae-t12-sc-push-lam`), `bind` / `mv-let` bodies and variable specs under their variables, `match` /
# `recv-match` bodies under their binders, `case` bodies (never their keys), and every other sub-form under the node's
# own scope. A definition, `struct`, `data`, `type` or `trait` head here is a call, whose arguments are code.
def xae_t12_sc_push(x, hs: str, env, stk, smap):
    if (al_equal(hs, "let") or al_equal(hs, "par-let")):
        return xae_t12_sc_push_bnd_specs(xae_t12_nth_or(1, x), env, None, xae_t12_sc_push_inits(xae_t12_nth_or(1, x), env, xae_t12_sc_push_list(xae_t12_tail(2, x), xae_t12_sc_env_add(xae_t12_nth_or(1, x), env), stk)), smap)
    elif al_equal(hs, "let*"):
        return xae_t12_sc_push_bnd_specs(xae_t12_nth_or(1, x), env, True, xae_t12_sc_push_seq(xae_t12_nth_or(1, x), env, xae_t12_tail(2, x), stk), smap)
    elif (al_equal(hs, "if-some") or al_equal(hs, "when-some")):
        bs0 = xae_t12_nth_or(1, x)
        sbs = ([bs0] if (pairp(bs0) and symbolp(head(bs0))) else bs0)
        rest = xae_t12_tail(2, x)
        then_es = (([head(rest)] if pairp(rest) else None) if al_equal(hs, "if-some") else rest)
        else_es = (tail(rest) if (al_equal(hs, "if-some") and pairp(rest)) else None)
        return xae_t12_sc_push_bnd_specs(sbs, env, True, xae_t12_sc_push_seq(sbs, env, then_es, xae_t12_sc_push_list(else_es, env, stk)), smap)
    elif al_equal(hs, "lambda"):
        return xae_t12_sc_push_lam(xae_t12_nth_or(1, x), xae_t12_tail(2, x), env, stk, smap)
    elif (al_equal(hs, "bind") or al_equal(hs, "mv-let")):
        benv = xae_t12_sc_env_add(xae_t12_nth_or(1, x), env)
        return xae_t12_sc_push_var_specs(xae_t12_nth_or(1, x), benv, cons(cons(xae_t12_nth_or(2, x), env), xae_t12_sc_push_list(xae_t12_tail(3, x), benv, stk)), smap)
    elif (al_equal(hs, "if-match") or al_equal(hs, "when-match")):
        pat = xae_t12_nth_or(1, x)
        scrut = xae_t12_nth_or(2, x)
        rest = xae_t12_tail(3, x)
        penv = cons(xae_t12_clause_binds(pat, smap, head(env)), tail(env))
        then_es = (([head(rest)] if pairp(rest) else None) if al_equal(hs, "if-match") else rest)
        else_es = (tail(rest) if (al_equal(hs, "if-match") and pairp(rest)) else None)
        return xae_t12e_sc_push_pat_code(
            pat,
            env,
            smap,
            cons(cons(scrut, env), xae_t12_sc_push_list(then_es, penv, xae_t12_sc_push_list(else_es, env, stk)))
        )
    elif al_equal(hs, "match"):
        return cons(cons(xae_t12_nth_or(1, x), env), xae_t12_sc_push_cls(xae_t12_tail(2, x), env, stk, smap))
    elif al_equal(hs, "recv-match"):
        return xae_t12_sc_push_cls(tail(x), env, stk, smap)
    elif al_equal(hs, "case"):
        return cons(cons(xae_t12_nth_or(1, x), env), xae_t12_sc_push_inits(xae_t12_tail(2, x), env, stk))
    else:
        return xae_t12_sc_push_list(x, env, stk)

# Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
def xae_t12_sc_push_inits(bs, env, stk):
    if (not pairp(bs)):
        return stk
    elif pairp(head(bs)):
        return xae_t12_sc_push_inits(tail(bs), env, xae_t12_sc_push_list(tail(head(bs)), env, stk))
    else:
        return xae_t12_sc_push_inits(tail(bs), env, stk)

# Pushes each `let*` initializer under the binders before it, then the body under all of them.
def xae_t12_sc_push_seq(bs, env, body, stk):
    if (not pairp(bs)):
        return xae_t12_sc_push_list(body, env, stk)
    else:
        return xae_t12_sc_push_seq(tail(bs), xae_t12_sc_env_add([head(bs)], env), body, (xae_t12_sc_push_list(tail(head(bs)), env, stk) if pairp(head(bs)) else stk))

# Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
# binding list under the scope its check sees: the outer scope and the binder itself, plus every earlier binder of a
# `let*`. Left out, a `(let (((w Even) q)) w)` nested in such a spec escaped the hygiene and type-parameter checks.
def xae_t12_sc_push_bnd_specs(bs, env, seq: bool, stk, smap):
    if (not pairp(bs)):
        return stk
    else:
        benv = xae_t12_sc_env_add([head(bs)], env)
        return xae_t12_sc_push_bnd_specs(tail(bs), (benv if al_truthy(seq) else env), seq, (
            xae_t12_sc_push_spec(head(tail(head(head(bs)))), benv, stk, smap)
            if al_truthy(xae_t12_typed_bnd_p(head(bs)))
            else stk
        ), smap)

# Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
# every variable.
def xae_t12_sc_push_var_specs(vs, env, stk, smap):
    if (not pairp(vs)):
        return stk
    elif al_truthy(xae_t12_typed_var_p(head(vs))):
        return xae_t12_sc_push_var_specs(tail(vs), env, xae_t12_sc_push_spec(head(tail(head(vs))), env, stk, smap), smap)
    else:
        return xae_t12_sc_push_var_specs(tail(vs), env, stk, smap)

# Pushes a definition's code under the scopes its contracts see: its parameters' inline refinements and its body
# (each leading `ensures` clause under `result` too) under its parameters, and its `->` return refinement under those
# plus `result` (`xae-t12-sc-push-ret`). `rest` is everything after the parameter list; a capability clause between the
# return and the body is skipped as `xa-split-defun-sig` skips it, or the `ensures` behind `!io` lost `result`.
def xae_t12_sc_push_def(ps, rest, env, stk, smap):
    penv = xae_t12_sc_env_add(ps, env)
    s1 = xae_t12_sc_push_specs(ps, penv, stk, smap)
    s2 = (
        xae_t12_sc_push_ret(head(tail(rest)), penv, None, s1, smap)
        if al_truthy(xae_t12_arrow_p(rest))
        else s1
    )
    return xae_t12_sc_push_body(xae_t12_skip_cap((tail(tail(rest)) if al_truthy(xae_t12_arrow_p(rest)) else rest), True), penv, s2)

# Pushes a `lambda`'s code under the scopes the compiler's lowering gives it (`xa-ref-hy-push-lam`): its parameters'
# inline refinements and its body under its parameters, its return refinement under those plus the guard's `__xa_lrr`.
# A lambda carries no contract clauses, so a leading `(ensures ...)` in its body is a call, under no `result`.
def xae_t12_sc_push_lam(ps, rest, env, stk, smap):
    penv = xae_t12_sc_env_add(ps, env)
    s1 = xae_t12_sc_push_specs(ps, penv, stk, smap)
    s2 = (
        xae_t12_sc_push_ret(head(tail(rest)), xae_t12_sc_env_put("__xa_lrr", penv), True, s1, smap)
        if al_truthy(xae_t12_arrow_p(rest))
        else s1
    )
    return xae_t12_sc_push_list(xae_t12_skip_cap((tail(tail(rest)) if al_truthy(xae_t12_arrow_p(rest)) else rest), True), penv, s2)

# A definition, `lambda` or required-method tail after its `->` return with a leading capability clause (`!io`,
# `(!io !fs)`) dropped. A definition or `lambda` (`more`) has one only when another form follows it, as
# `xa-defun-split-cap` reads it; a required method has no body, so its clause may end the tail (`xa-ref-sig-parts`).
def xae_t12_skip_cap(xs, more: bool):
    if (pairp(xs) and
        al_truthy(xae_trait_cap_form_p(head(xs))) and
        ((not al_truthy(more)) or pairp(tail(xs)))):
        return tail(xs)
    else:
        return xs

# Pushes the code of a `->` return annotation as the compiler reads it after desugaring (`xa-ref-hy-push-ret`): each
# slot spec of a definition's `(values ...)` return, an inline spec read through any `(? ...)` and an inline record's,
# record alias's, container's or container alias's specs (`xae-t12-sc-push-spec`) under `env` plus `result` for a
# definition, whose `ensures` binds it, or `env` alone for a `lambda`; and both halves of a two-element `(T pred)`
# return, `pred` under `env` plus `result` and the spec of `T` under the scope its half of the check sees, which
# `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin (left out, a nested refined `let` there escaped the hygiene and
# type-parameter checks). A one-field `(record (:k T))` is no `(T pred)`, and neither is a `(vec E)`: a `(map K V)`,
# `(? (vec E))` or `(vec E N)` return was never walked, so a refined `let` in its element spec called a parameter
# `even-p` here.
def xae_t12_sc_push_ret(rawret, env, lam: bool, stk, smap):
    u = xae_t12_unwrap_opt(rawret)
    renv = (env if al_truthy(lam) else xae_t12_sc_env_put("result", env))
    if ((not al_truthy(lam)) and al_truthy(xae_t12_values_type_p(rawret))):
        return xae_t12_sc_push_slots(tail(rawret), renv, stk, smap)
    elif (al_truthy(xae_t12_refine_p(u, smap, tail(env))) or
        al_truthy(xae_t15_record_form_p(u)) or
        (not al_equal(xae_t12_recal_name(u, smap, tail(env)), "")) or
        (not al_equal(xae_t12_ctral_name(u, smap, tail(env)), "")) or
        pairp(xae_t12_ctr_elems(u, smap))):
        return xae_t12_sc_push_spec(u, renv, stk, smap)
    elif ((not al_truthy(xae_t12_opt_type_p(rawret))) and
        pairp(rawret) and
        al_num_eq(xae_proper_list_len_loop(rawret, 0), 2)):
        return cons(
            cons(head(tail(rawret)), xae_t12_sc_env_put("result", env)),
            xae_t12_sc_push_spec(head(rawret), renv, stk, smap)
        )
    else:
        return stk

# Pushes the spec predicates of every slot of a `(values T0 T1 ...)` return under `env`.
def xae_t12_sc_push_slots(slots, env, stk, smap):
    if (not pairp(slots)):
        return stk
    else:
        return xae_t12_sc_push_slots(tail(slots), env, xae_t12_sc_push_spec(head(slots), env, stk, smap), smap)

# Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper,
# under `env` plus its binder, and those of every field spec of an inline record (`xae-t12-rec-leaves`), of the record
# a record alias or the container a container alias names (`xae-t12-sc-push-recal`) or of every element and key spec
# of a container (`xae-t12-ctr-elems`) under `env`; any other annotation holds no code. Mirrors
# `xa-ref-hy-push-spec`: stopping at a record let a nested `(let (((a Even) p)) ...)` in a `(record (:port (i64 p ...)))`
# field call a local `even-p`, or name a type parameter, and stopping at a container alias did the same for its
# element specs.
def xae_t12_sc_push_spec(texpr, env, stk, smap):
    u = xae_t12_unwrap_opt(texpr)
    if al_truthy(xae_t12_refine_p(u, smap, tail(env))):
        return xae_t12_sc_push_list(tail(tail(u)), xae_t12_sc_env_put(string_downcase(str(head(tail(u)))), env), stk)
    elif al_truthy(xae_t15_record_form_p(u)):
        return xae_t12_sc_push_leaves(xae_t12_rec_leaves([u], None), env, stk, smap)
    elif ((not al_equal(xae_t12_recal_name(u, smap, tail(env)), "")) or
        (not al_equal(xae_t12_ctral_name(u, smap, tail(env)), ""))):
        return xae_t12_sc_push_recal([u], {}, env, stk, smap, 0)
    elif pairp(xae_t12_ctr_elems(u, smap)):
        return xae_t12_sc_push_leaves(xae_t12_ctr_elems(u, smap), env, stk, smap)
    else:
        return stk

# Pushes the spec code of the record a record alias names or the container a container alias names, as written
# (`xae-t12-recal-rhs`, `xae-t12-ctral-rhs`): a binder typed with the alias has those specs checked at its own site, so a
# refined `let`, `bind` or `lambda` nested in them takes the hygiene and type-parameter checks there; `(let (((a Even)
# p)) ...)` in such a spec called a parameter `even-p` of the definition whose binder the alias typed. Nested inline
# records and container key and element types are read in turn (`xae-t12-type-kids`), so a spec inside `(:v (vec (i64 p
# ...)))` is walked too, and a record or container alias found there is expanded, each once (at most 512 steps).
# Mirrors the compiler's `xa-ref-hy-push-recal`.
def xae_t12_sc_push_recal(todo, seen, env, stk, smap, n: int):
    if ((not pairp(todo)) or (n > 512)):
        return stk
    else:
        u = xae_t12_unwrap_opt(head(todo))
        nm = xae_t12_recal_name(u, smap, tail(env))
        cn = (xae_t12_ctral_name(u, smap, tail(env)) if al_equal(nm, "") else "")
        al = (cn if al_equal(nm, "") else nm)
        if ((not al_equal(nm, "")) and (not (nm in seen))):
            return xae_t12_sc_push_recal(append(xae_t12_rec_leaves([xae_t12_recal_rhs(nm, smap, 0)], None), tail(todo)), map_put(seen, nm, True), env, stk, smap, al_wrap((n + 1)))
        elif ((not al_equal(cn, "")) and (not (cn in seen))):
            return xae_t12_sc_push_recal(cons(xae_t12_ctral_rhs(cn, smap, 0), tail(todo)), map_put(seen, cn, True), env, stk, smap, al_wrap((n + 1)))
        elif (not al_equal(al, "")):
            return xae_t12_sc_push_recal(tail(todo), seen, env, stk, smap, al_wrap((n + 1)))
        elif al_truthy(xae_t12_refine_p(u, smap, tail(env))):
            return xae_t12_sc_push_recal(tail(todo), seen, env, xae_t12_sc_push_list(tail(tail(u)), xae_t12_sc_env_put(string_downcase(str(head(tail(u)))), env), stk), smap, al_wrap((n + 1)))
        else:
            return xae_t12_sc_push_recal(append(xae_t12_type_kids(u, smap), tail(todo)), seen, env, stk, smap, al_wrap((n + 1)))

# `xae-t12-sc-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
def xae_t12_sc_push_leaves(ts, env, stk, smap):
    if (not pairp(ts)):
        return stk
    else:
        return xae_t12_sc_push_leaves(tail(ts), env, xae_t12_sc_push_spec(head(ts), env, stk, smap), smap)

# Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec predicates
# and each `(x T pred)` predicate slot. Mirrors `xa-ref-hy-push-specs`.
def xae_t12_sc_push_specs(ps, env, stk, smap):
    if (not pairp(ps)):
        return stk
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        return xae_t12_sc_push_specs(tail(ps), env, xae_t12_sc_push_list(tail(tail(head(ps))), env, xae_t12_sc_push_spec(head(tail(head(ps))), env, stk, smap)), smap)
    else:
        return xae_t12_sc_push_specs(tail(ps), env, stk, smap)

# Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field name
# and `result`, on top of `env`.
def xae_t12_sc_push_fields(fs, env, stk, smap):
    return xae_t12_sc_push_specs(fs, xae_t12_sc_env_put("result", xae_t12_sc_env_add(fs, env)), stk, smap)

# Pushes the field specs of every `data` variant, each under its own field names (`xae-t12-sc-push-fields`).
def xae_t12_sc_push_vars(vs, env, stk, smap):
    if (not pairp(vs)):
        return stk
    elif pairp(head(vs)):
        return xae_t12_sc_push_vars(tail(vs), env, xae_t12_sc_push_fields(xae_rewrite_fields_type_promote(tail(head(vs)), smap, tail(env), None), env, stk, smap), smap)
    else:
        return xae_t12_sc_push_vars(tail(vs), env, stk, smap)

# Pushes a body: each leading `requires` / `ensures` / `decreases` clause (never the last form) under `env`, an
# `ensures` one under `env` plus `result`, then the remaining forms under `env`.
def xae_t12_sc_push_body(body, env, stk):
    if (pairp(body) and
        pairp(tail(body)) and
        pairp(head(body)) and
        symbolp(head(head(body))) and
        (not (head(head(body)) is None)) and
        al_truthy((
            lambda h:
                (al_equal(h, "requires") or (al_equal(h, "ensures") or al_equal(h, "decreases")))
        )(string_downcase(str(head(head(body))))))):
        return xae_t12_sc_push_body(tail(body), env, xae_t12_sc_push_list(tail(head(body)), (
            cons(map_put(head(env), "result", True), tail(env))
            if al_equal(string_downcase(str(head(head(body)))), "ensures")
            else env
        ), stk))
    else:
        return xae_t12_sc_push_list(body, env, stk)

# Pushes `match` / `recv-match` clauses: a guard and body under the variables the pattern binds, an `(:after ms)`
# timeout clause under the outer scope. The pattern itself is data.
def xae_t12_sc_push_cls(cls, env, stk, smap):
    if (not pairp(cls)):
        return stk
    elif (not pairp(head(cls))):
        return xae_t12_sc_push_cls(tail(cls), env, stk, smap)
    elif al_truthy(xae_t12_recv_after_p(head(head(cls)))):
        return xae_t12_sc_push_cls(tail(cls), env, xae_t12_sc_push_list(head(cls), env, stk), smap)
    else:
        return xae_t12_sc_push_cls(tail(cls), env, xae_t12e_sc_push_pat_code(
            head(head(cls)),
            env,
            smap,
            xae_t12_sc_push_list(tail(head(cls)), cons(xae_t12_clause_binds(head(head(cls)), smap, head(env)), tail(env)), stk)
        ), smap)

# Pushes a trait's members: a default `(def m ...)` as a declaration of its own and a required method's code
# (`xae-t12-sc-push-sig`), skipping a `:super <spec>` clause.
def xae_t12_sc_push_trait(ms, env, stk, smap):
    if (not pairp(ms)):
        return stk
    elif (symbolp(head(ms)) and
        (not (head(ms) is None)) and
        al_equal(string_downcase(str(head(ms))), ":super")):
        return xae_t12_sc_push_trait(xae_t12_tail(2, ms), env, stk, smap)
    elif al_truthy(xae_t12_req_method_p(head(ms))):
        return xae_t12_sc_push_trait(tail(ms), env, xae_t12_sc_push_sig(head(ms), env, stk, smap), smap)
    else:
        return xae_t12_sc_push_trait(tail(ms), env, cons([head(ms), env], stk), smap)

# Pushes a required trait method's code under the scopes of the impls it is carried onto: its parameters' inline
# refinements and its contract clauses under its parameters (`ensures` under `result` too), and its return refinement
# under those plus `result`. Mirrors the compiler's `xa-ref-hy-push-sig`, which skips a capability clause before the
# contracts (`xa-ref-sig-parts`): read as a body form, `!io` ended the clause walk and left `result` out of `ensures`.
def xae_t12_sc_push_sig(m, env, stk, smap):
    penv = xae_t12_sc_env_add(head(tail(m)), env)
    s1 = xae_t12_sc_push_specs(head(tail(m)), penv, stk, smap)
    s2 = xae_t12_sc_push_ret(nth(3, m), penv, None, s1, smap)
    return xae_t12_sc_push_body(append(xae_t12_skip_cap(xae_t12_tail(4, m), None), [True]), penv, s2)

# The declaration-scope checks one walked expression node owes: the parameter and return types of a `lambda` and the
# type and hygiene of every refined typed binder (`xae-t12-tp-chk-type`, `xae-t12-sc-chk-bnd`).
def xae_t12_sc_chk_node(x, hs: str, env, smap):
    tps = tail(env)
    if al_equal(hs, "lambda"):
        ps = xae_t12_nth_or(1, x)
        rest = xae_t12_tail(2, x)
        locals = xae_t12_fv_add_names(ps, head(env))
        xae_t12_sc_chk_sig(ps, rest, smap, tps, 3)
        xae_t12_hy_chk_binders(ps, locals, smap, tps, "lambda")
        if al_truthy(xae_t12_arrow_p(rest)):
            return xae_t12_hy_chk_ret(head(tail(rest)), map_put(locals, "__xa_lrr", True), smap, tps, "lambda")
        else:
            return True
    elif (al_equal(hs, "let") or al_equal(hs, "par-let")):
        return xae_t12_sc_chk_let(xae_t12_nth_or(1, x), hs, head(env), smap, tps)
    elif al_equal(hs, "let*"):
        return xae_t12_sc_chk_seq(xae_t12_nth_or(1, x), head(env), smap, tps)
    elif (al_equal(hs, "if-some") or al_equal(hs, "when-some")):
        bs = xae_t12_nth_or(1, x)
        if (pairp(bs) and pairp(head(bs))):
            return xae_t12_sc_chk_seq(bs, head(env), smap, tps)
        else:
            return True
    elif (al_equal(hs, "bind") or al_equal(hs, "mv-let")):
        return xae_t12_sc_chk_vars(xae_t12_nth_or(1, x), hs, xae_t12_fv_add_names(xae_t12_nth_or(1, x), head(env)), smap, tps)
    else:
        return True

# Checks the parameter types and the `->` return type of one `lambda` (`rmode` 3) or definition (`rmode` 2) signature.
def xae_t12_sc_chk_sig(ps, rest, smap, tps, rmode: int):
    xae_t12_sc_chk_fields(ps, smap, tps)
    if al_truthy(xae_t12_arrow_p(rest)):
        return xae_t12_tp_chk_type(head(tail(rest)), smap, tps, rmode)
    else:
        return True

# Checks the type of every `(name T ...)` parameter or field spec of a list.
def xae_t12_sc_chk_fields(fs, smap, tps):
    if (not pairp(fs)):
        return True
    elif (pairp(head(fs)) and pairp(tail(head(fs)))):
        xae_t12_tp_chk_type(head(tail(head(fs))), smap, tps, 1)
        return xae_t12_sc_chk_fields(tail(fs), smap, tps)
    else:
        return xae_t12_sc_chk_fields(tail(fs), smap, tps)

# Checks the field types of every variant of a `data` declaration.
def xae_t12_sc_chk_variants(vs, smap, tps):
    if (not pairp(vs)):
        return True
    elif pairp(head(vs)):
        xae_t12_sc_chk_fields(xae_rewrite_fields_type_promote(tail(head(vs)), smap, tps, None), smap, tps)
        return xae_t12_sc_chk_variants(tail(vs), smap, tps)
    else:
        return xae_t12_sc_chk_variants(tail(vs), smap, tps)

# Checks the parameter and return types of every required method of a trait body.
def xae_t12_sc_chk_trait(ms, smap, tps):
    if (not pairp(ms)):
        return True
    elif al_truthy(xae_t12_req_method_p(head(ms))):
        xae_t12_sc_chk_fields(head(tail(head(ms))), smap, tps)
        xae_t12_tp_chk_type(nth(3, head(ms)), smap, tps, 2)
        return xae_t12_sc_chk_trait(tail(ms), smap, tps)
    else:
        return xae_t12_sc_chk_trait(tail(ms), smap, tps)

# True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
def xae_t12_typed_var_p(v) -> bool:
    return (
        pairp(v) and
        (
            symbolp(head(v)) and
            (al_bool((not (head(v) is None))) and (pairp(tail(v)) and al_bool((tail(tail(v)) is None))))
        )
    )

# Checks one typed binder `(name T)` of form `hs`: its type's scope, and its alias-contributed predicates against
# `locals`, the binders in scope where its contract check runs.
def xae_t12_sc_chk_bnd(v, hs: str, locals, smap, tps):
    xae_t12_tp_chk_type(head(tail(v)), smap, tps, 1)
    return xae_t12_hy_chk(xae_t12_alias_part(head(tail(v)), smap, tps, head(v), None), locals, smap, (hs + " binder " + string_downcase(str(head(v)))))

# Checks a parallel `let` / `par-let`: each typed binding under the outer scope `locals` and the binder itself, the
# scope its check sees, never a sibling's.
def xae_t12_sc_chk_let(bs, hs: str, locals, smap, tps):
    if (not pairp(bs)):
        return True
    elif (pairp(head(bs)) and al_truthy(xae_t12_typed_var_p(head(head(bs))))):
        xae_t12_sc_chk_bnd(head(head(bs)), hs, map_put(locals, string_downcase(str(head(head(head(bs))))), True), smap, tps)
        return xae_t12_sc_chk_let(tail(bs), hs, locals, smap, tps)
    else:
        return xae_t12_sc_chk_let(tail(bs), hs, locals, smap, tps)

# Checks a `let*`: each typed binding under the outer scope, every earlier binder and itself.
def xae_t12_sc_chk_seq(bs, locals, smap, tps):
    if (not pairp(bs)):
        return True
    else:
        nl = xae_t12_fv_add_names([head(bs)], locals)
        if (pairp(head(bs)) and al_truthy(xae_t12_typed_var_p(head(head(bs))))):
            xae_t12_sc_chk_bnd(head(head(bs)), "let*", nl, smap, tps)
        else:
            True
        return xae_t12_sc_chk_seq(tail(bs), nl, smap, tps)

# Checks a `bind` / `mv-let` variable list: every typed variable under `locals`, which binds all of them.
def xae_t12_sc_chk_vars(vs, hs: str, locals, smap, tps):
    if (not pairp(vs)):
        return True
    elif al_truthy(xae_t12_typed_var_p(head(vs))):
        xae_t12_sc_chk_bnd(head(vs), hs, locals, smap, tps)
        return xae_t12_sc_chk_vars(tail(vs), hs, locals, smap, tps)
    else:
        return xae_t12_sc_chk_vars(tail(vs), hs, locals, smap, tps)

# First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil. A vector, the
# reader's `#(...)` (a quasiquote's vector template holes included), is searched element by element.
def xae_t12_priv_hit(stk, privmap):
    if (not pairp(stk)):
        return None
    else:
        x = head(stk)
        if pairp(x):
            return xae_t12_priv_hit(cons(head(x), cons(tail(x), tail(stk))), privmap)
        elif vecp(x):
            return xae_t12_priv_hit(xae_t12_vec_onto(x, al_wrap((al_len(x) - 1)), tail(stk)), privmap)
        elif (symbolp(x) and
            (not (x is None)) and
            (not (xae_mod_priv_hit(string_downcase(str(x)), privmap) is None))):
            return xae_mod_priv_hit(string_downcase(str(x)), privmap)
        else:
            return xae_t12_priv_hit(tail(stk), privmap)

# Pushes the elements of vector `v`, from index `i` down, onto a worklist.
def xae_t12_vec_onto(v, i: int, stk):
    if (i < 0):
        return stk
    else:
        return xae_t12_vec_onto(v, al_wrap((i - 1)), cons(al_at(v, i), stk))

# Rejects an exported refined alias whose expanded predicate reaches a name its module keeps private: the predicate
# is expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
# over a `def-` helper `even-p` left `geo/Even` unusable everywhere outside `geo`. An exported record alias, generic or
# not, takes the same check over the field specs its uses expand (`xae-t12-rec-reach`): over a private `pos-p`, `(type
# Cfg (record (:port (i64 p (pos-p p)))))` ran here while every single-unit compiled build failed at the use; an exported
# container alias takes it over its element specs, as a record's container fields do. Mirrors the compiler's
# `xa-ref-chk-exported`.
def xae_t12_chk_exported(forms, smap, privmap):
    if (not pairp(forms)):
        return True
    else:
        f = head(forms)
        ty = (
            pairp(f) and
            (
                symbolp(head(f)) and
                (
                    al_bool((not (head(f) is None))) and
                    (
                        al_equal(string_downcase(str(head(f))), "type") and
                        al_bool(al_num_eq(xae_proper_list_len_loop(f, 0), 3))
                    )
                )
            )
        )
        rec = (xae_t15_record_form_p(nth(2, f)) if al_truthy(ty) else None)
        hdr = (head(tail(f)) if al_truthy(ty) else None)
        ctr = (
            (
                al_bool((not al_truthy(rec))) and
                al_bool((not al_equal(xae_t12_ctral_name(hdr, smap, {}), "")))
            )
            if al_truthy(ty)
            else None
        )
        nm = (string_downcase(str(hdr)) if (al_truthy(ty) and symbolp(hdr) and (not (hdr is None))) else (string_downcase(str(head(hdr))) if (al_truthy(rec) and pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))) else ""))
        pub = (al_bool((string_find(nm, "/", 0) >= 0)) and al_bool((xae_mod_priv_hit(nm, privmap) is None)))
        r = (xae_t12_refine_of(hdr, smap, {}) if (al_truthy(pub) and (not al_truthy(rec))) else None)
        hit = (None if (not al_truthy(pub)) else (xae_t12_priv_hit(xae_t12_rec_reach([nth(2, f)], {}, smap, (xae_tparam_set(tail(hdr), {}) if pairp(hdr) else {}), None, 0), privmap) if (al_truthy(rec) or al_truthy(ctr)) else (None if (r is None) else xae_t12_priv_hit([tail(r)], privmap))))
        if (hit is None):
            return xae_t12_chk_exported(tail(forms), smap, privmap)
        else:
            pn = head(hit)
            sl = xae_mod_last_slash(pn, 0, -1)
            mem = (pn if (sl < 0) else al_sub(pn, al_wrap((sl + 1)), al_len(pn)))
            return xae_raise(("Module error: exported refined type alias " + nm + " calls private symbol " + mem + " of module " + tail(hit) + "; export " + mem + " or keep the alias private"))

# The code a record or container type's check expands, as a list of predicate lists: each refinement spec's and refined
# alias field or element type's predicates (`xae-t12-refine-of`, its alias chain included) and those of every record
# alias (`xae-t12-recal-rhs`) and container alias (`xae-t12-ctral-rhs`) a field or element names, each alias expanded
# once (at most 512 steps); a container's key and element types are read in turn. Mirrors the compiler's
# `xa-ref-rec-reach`.
def xae_t12_rec_reach(todo, seen, smap, tpset, acc, n: int):
    if ((not pairp(todo)) or (n > 512)):
        return acc
    else:
        u = xae_t12_unwrap_opt(head(todo))
        nm = xae_t12_recal_name(u, smap, tpset)
        cn = (xae_t12_ctral_name(u, smap, tpset) if al_equal(nm, "") else "")
        al = (cn if al_equal(nm, "") else nm)
        if (al_truthy(xae_t15_record_form_p(u)) or pairp(xae_t12_ctr_elems(u, smap))):
            return xae_t12_rec_reach(append(xae_t12_type_kids(u, smap), tail(todo)), seen, smap, tpset, acc, al_wrap((n + 1)))
        elif ((not al_equal(al, "")) and (al in seen)):
            return xae_t12_rec_reach(tail(todo), seen, smap, tpset, acc, al_wrap((n + 1)))
        elif (not al_equal(nm, "")):
            return xae_t12_rec_reach(append(xae_t12_rec_leaves([xae_t12_recal_rhs(nm, smap, 0)], None), tail(todo)), map_put(seen, nm, True), smap, tpset, acc, al_wrap((n + 1)))
        elif (not al_equal(cn, "")):
            return xae_t12_rec_reach(cons(xae_t12_ctral_rhs(cn, smap, 0), tail(todo)), map_put(seen, cn, True), smap, tpset, acc, al_wrap((n + 1)))
        else:
            r = xae_t12_refine_of(u, smap, tpset)
            return xae_t12_rec_reach(tail(todo), seen, smap, tpset, (acc if (r is None) else cons(tail(r), acc)), al_wrap((n + 1)))

# Lowercase name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)` (`xae-t12-recal-rhs`), or ""; a type
# parameter of `tpset` names no alias. Mirrors the compiler's `xa-ref-recal-name`.
def xae_t12_recal_name(u, smap, tpset) -> str:
    h = (u if (symbolp(u) and (not (u is None))) else (head(u) if (pairp(u) and
        al_truthy(xae_case_proper_p(u)) and
        symbolp(head(u)) and
        (not (head(u) is None)) and
        (not al_truthy(xae_t15_record_form_p(u)))) else None))
    s = ("" if (h is None) else string_downcase(str(h)))
    if (al_equal(s, "") or (s in tpset) or (xae_t12_recal_rhs(s, smap, 0) is None)):
        return ""
    else:
        return s

# The record form alias `nm` declares, followed through plain and (for 0-arity aliases) nullable alias chains (16 hops)
# and as written, or nil.
def xae_t12_recal_rhs(nm: str, smap, n: int):
    arec = (None if (n > 16) else xae_lookup_alias(nm, smap))
    if (arec is None):
        return None
    else:
        rhs = al_at(arec, 1)
        u = (xae_t12_unwrap_opt(rhs) if (al_at(arec, 0) is None) else rhs)
        if al_truthy(xae_t15_record_form_p(u)):
            return u
        elif (symbolp(u) and (not (u is None))):
            return xae_t12_recal_rhs(string_downcase(str(u)), smap, al_wrap((n + 1)))
        else:
            return None

# Lowercase name of the container alias `u` names (`xae-t12-ctral-rhs`), or ""; a type parameter of `tpset` names no
# alias. Mirrors the compiler's `xa-ref-ctral-name`.
def xae_t12_ctral_name(u, smap, tpset) -> str:
    s = (string_downcase(str(u)) if (symbolp(u) and (not (u is None))) else "")
    if (al_equal(s, "") or (s in tpset) or (xae_t12_ctral_rhs(s, smap, 0) is None)):
        return ""
    else:
        return s

# The container or nullable `(? T)` form the non-generic alias `nm` declares (`xae-t12-ctr-form-p`), followed through
# plain and nullable alias chains (16 hops) and as written, or nil: the targets of the compiler's container alias table.
def xae_t12_ctral_rhs(nm: str, smap, n: int):
    arec = (None if (n > 16) else xae_lookup_alias(nm, smap))
    if ((arec is None) or (not (al_at(arec, 0) is None))):
        return None
    else:
        u = xae_t12_unwrap_opt(al_at(arec, 1))
        if al_truthy(xae_t12_ctr_form_p(al_at(arec, 1), smap)):
            return al_at(arec, 1)
        elif (symbolp(u) and (not (u is None))):
            return xae_t12_ctral_rhs(string_downcase(str(u)), smap, al_wrap((n + 1)))
        else:
            return None

# Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
# as an expression with `lex` and the binder in scope, so a predicate calling a module helper names it qualified
# while a parameter or local of the same name stays the local.
def xae_t12_mod_rw_rtype(texpr, tpset, env, lex):
    return cons(
        xae_mod_rw_type(head(texpr), tpset, env),
        cons(
            head(tail(texpr)),
            xae_mod_rw_exprs(
                tail(tail(texpr)),
                map_put(lex, string_downcase(str(head(tail(texpr)))), True),
                env
            )
        )
    )

# `xae-mod-rw-type` for an annotation inside lexical scope `lex` (parameters, enclosing locals). A refinement spec is
# read through the `(? T)` and `(values T ...)` wrappers the checks read it through, through the field types of a
# `(record ...)` (`xae-t15-mod-rw-record`) and through a container's key and element types (`xae-t12-mod-ctr-p`), keeping
# `lex`: `xae-mod-rw-type` rewrote a spec there with an empty scope, so a parameter `lim` read by `(? (i64 p (funcall lim
# p)))` became the module helper `m/lim`, and `(vec (i64 p (pos-p p)))` called a top-level `pos-p` instead of the
# module's own. Mirrors the compiler's `xa-mod-rw-type-lex`.
def xae_mod_rw_type_lex(texpr, tpset, env, lex):
    if al_truthy(xae_t21a_ntbase_p(texpr)):
        return [xae_t21a_ntbase_tag, xae_mod_rw_type_lex(head(tail(texpr)), tpset, env, lex)]
    elif al_truthy(xae_t12_wrap_type_p(texpr)):
        return cons(head(texpr), xae_mod_rw_wrap_types(tail(texpr), tpset, env, lex, None))
    elif al_truthy(xae_t15_record_form_p(texpr)):
        return xae_t15_mod_rw_record(texpr, tpset, env, lex)
    elif al_truthy(xae_t12_mod_ctr_p(texpr, tpset, env)):
        return cons(
            xae_mod_rw_type(head(texpr), tpset, env),
            xae_mod_rw_wrap_types(tail(texpr), tpset, env, lex, None)
        )
    elif (al_truthy(xae_t12_refine_shape_p(texpr)) and
        al_truthy(xae_t12_mod_refine_base_p(head(texpr), tpset, env))):
        return xae_t12_mod_rw_rtype(texpr, tpset, env, lex)
    else:
        return xae_mod_rw_type(texpr, tpset, env)

# True for a container annotation whose key and element types may carry refinement specs: a `list`, `vec`, `vector`,
# `pvec` or `map` form, unique or length-indexed (`xae-t12-ctr-elems`), whose head names neither a type parameter nor a
# type the module rewrite env sees. Mirrors the compiler's `xa-mod-ctr-type-p`.
def xae_t12_mod_ctr_p(texpr, tpset, env) -> bool:
    return (
        (
            (
                (
                    (
                        lambda h, n:
                            (
                                (
                                    al_bool((not (h in tpset))) and
                                    al_bool((xae_mod_lookup_type_arity(
                                        h,
                                        map_merge(al_vec_get_or(env, 12, {}), xae_mod_all_types_map(env)),
                                        al_at(env, 5),
                                        al_at(env, 6)
                                    ) is None))
                                )
                                if al_truthy((
                                    True
                                    if (al_num_eq(n, 2) and
                                        (al_equal(h, "list") or
                                            al_equal(h, "vec") or
                                            al_equal(h, "vector") or
                                            al_equal(h, "pvec") or
                                            al_equal(h, "!vec")))
                                    else al_or(
                                        (
                                            (
                                                xae_t12_len_idx_p(nth(2, texpr))
                                                if (al_equal(h, "vec") or al_equal(h, "vector") or al_equal(h, "!vec"))
                                                else None
                                            )
                                            if al_num_eq(n, 3)
                                            else None
                                        ),
                                        lambda: (al_bool(al_num_eq(n, 3)) and (al_equal(h, "map") or al_equal(h, "!map")))
                                    )
                                ))
                                else None
                            )
                    )(string_downcase(str(head(texpr))), xae_proper_list_len_loop(texpr, 0))
                    if (not (head(texpr) is None))
                    else None
                )
                if symbolp(head(texpr))
                else None
            )
            if al_truthy(xae_case_proper_p(texpr))
            else None
        )
        if pairp(texpr)
        else None
    )

# True for a container annotation the module rewriter reads (`xae-t12-mod-ctr-p`) whose key or element types reach an
# inline refinement spec through `(? T)` wrappers, inline record fields and nested containers: `-> (vec (i64 p (> p (len
# result))))` is that container type, its spec reading `result`, while `-> (vec (non-empty result))` stays a `(T pred)`
# return. Mirrors the compiler's `xa-mod-ctr-spec-p`.
def xae_t12_mod_ctr_spec_p(texpr, tpset, env) -> bool:
    return (
        xae_t12_mod_spec_leaf_p(tail(texpr), tpset, env, 0)
        if al_truthy(xae_t12_mod_ctr_p(texpr, tpset, env))
        else None
    )

# Worklist worker of `xae-t12-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (false past it).
def xae_t12_mod_spec_leaf_p(stk, tpset, env, n: int) -> bool:
    if ((not pairp(stk)) or (n > 4096)):
        return None
    else:
        u = xae_t12_unwrap_opt(head(stk))
        if (al_truthy(xae_t12_refine_shape_p(u)) and
            al_truthy(xae_t12_mod_refine_base_p(head(u), tpset, env))):
            return True
        elif al_truthy(xae_t15_record_form_p(u)):
            return xae_t12_mod_spec_leaf_p(xae_t12_rec_leaves([u], tail(stk)), tpset, env, al_wrap((n + 1)))
        elif al_truthy(xae_t12_mod_ctr_p(u, tpset, env)):
            return xae_t12_mod_spec_leaf_p(append(tail(u), tail(stk)), tpset, env, al_wrap((n + 1)))
        else:
            return xae_t12_mod_spec_leaf_p(tail(stk), tpset, env, al_wrap((n + 1)))

# True for a container annotation (`xae-t12-ctr-elems`) whose key or element types reach an inline refinement spec
# (`xae-t12-spec-leaves`), so the two-element return `-> (vec (i64 p (> p (len result))))` is the container type the
# compiler's desugaring reads, not a `(T pred)` whose predicate `(i64 p ...)` failed `--check-contracts` with
# `Unbound symbol: i64`.
def xae_t12_ctr_spec_p(texpr, smap, tpset) -> bool:
    ks = xae_t12_ctr_elems(texpr, smap)
    return (xae_t12_any_refine_p(xae_t12_spec_leaves(ks, smap, None), smap, tpset) if pairp(ks) else None)

# True when some type of `us` is a refinement spec in scope `smap` / `tpset` (`xae-t12-refine-p`).
def xae_t12_any_refine_p(us, smap, tpset) -> bool:
    if (not pairp(us)):
        return None
    elif al_truthy(xae_t12_refine_p(head(us), smap, tpset)):
        return True
    else:
        return xae_t12_any_refine_p(tail(us), smap, tpset)

# True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, as proper lists.
def xae_t12_wrap_type_p(texpr) -> bool:
    return (
        (
            (
                al_or(xae_t12_opt_type_p(texpr), lambda: xae_t12_values_type_p(texpr))
                if pairp(tail(texpr))
                else None
            )
            if al_truthy(xae_case_proper_p(texpr))
            else None
        )
        if pairp(texpr)
        else None
    )

# `xae-mod-rw-type-lex` over the elements of a type wrapper under the same lexical scope.
def xae_mod_rw_wrap_types(ts, tpset, env, lex, acc):
    if (not pairp(ts)):
        return reverse(acc)
    else:
        return xae_mod_rw_wrap_types(tail(ts), tpset, env, lex, cons(xae_mod_rw_type_lex(head(ts), tpset, env, lex), acc))

# Lexical scope a field type's refinement predicates see: the field's own name, bound by every generated contract.
def xae_t12_field_lex(sp):
    if (symbolp(head(sp)) and (not (head(sp) is None))):
        return map_put({}, string_downcase(str(head(sp))), True)
    else:
        return {}

# Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope; every
# other spec tail stays verbatim for the field validator.
def xae_t12_mod_rw_field_tail(sp, env):
    tl = tail(tail(sp))
    if (pairp(tl) and
        (tail(tl) is None) and
        pairp(head(tl)) and
        symbolp(head(sp)) and
        (not (head(sp) is None))):
        return [xae_mod_rw_expr(head(tl), xae_t12_field_lex(sp), env)]
    else:
        return tl

# `xae-mtp-rw-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder
# and has every predicate rewritten as template code with `sc` and the binder in scope, read through the `(? T)` and
# `(values T ...)` wrappers, the field types of a `(record ...)` (`xae-mtp-rw-rec-items`) and a container's key and
# element types (`xae-t12-mod-ctr-p`) too, unless a hole stands for part of the element list, and through each item
# after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xae-mtp-rw-hole-items`). Mirrors the
# compiler's `xa-mtp-rtype`.
def xae_mtp_rw_rtype(texpr, mlex, env, sc):
    if (pairp(texpr) and
        al_truthy(xae_case_proper_p(texpr)) and
        al_truthy(xae_mtp_hole_p(head(texpr))) and
        al_truthy(xae_t12_mtp_no_hole_tail_p(tail(texpr)))):
        return cons(xae_mtp_hole(head(texpr), mlex, env), xae_mtp_rw_hole_items(tail(texpr), mlex, env, sc, None))
    elif (al_truthy(xae_t12_wrap_type_p(texpr)) and al_truthy(xae_t12_mtp_no_hole_tail_p(tail(texpr)))):
        return cons(head(texpr), xae_mtp_rw_wrap_types(tail(texpr), mlex, env, sc, None))
    elif (al_truthy(xae_t15_record_form_p(texpr)) and
        al_truthy(xae_case_proper_p(texpr)) and
        al_truthy(xae_t12_mtp_no_hole_tail_p(tail(texpr)))):
        return cons(head(texpr), xae_mtp_rw_rec_items(tail(texpr), mlex, env, sc, None))
    elif (al_truthy(xae_t12_mod_ctr_p(texpr, xae_mod_env_tpset(env), env)) and
        al_truthy(xae_t12_mtp_no_hole_tail_p(tail(texpr)))):
        return cons(
            xae_mtp_rw_type(head(texpr), mlex, env),
            xae_mtp_rw_wrap_types(tail(texpr), mlex, env, sc, None)
        )
    elif (al_truthy(xae_t12_refine_shape_p(texpr)) and
        al_truthy(xae_t12_mod_refine_base_p(head(texpr), xae_mod_env_tpset(env), env))):
        return cons(
            xae_mtp_rw_type(head(texpr), mlex, env),
            cons(
                head(tail(texpr)),
                xae_mtp_list(tail(tail(texpr)), xae_mtp_bind(head(tail(texpr)), sc), mlex, env)
            )
        )
    else:
        return xae_mtp_rw_type(texpr, mlex, env)

# Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
# `xae-mtp-rw-rec-items` rewrites one (`,ty` may be `record`), any other item through `xae-mtp-rw-rtype` under template
# scope `sc`. Mirrors the compiler's `xa-mtp-hole-items`.
def xae_mtp_rw_hole_items(items, mlex, env, sc, acc):
    if (not pairp(items)):
        return reverse(acc)
    else:
        a = head(items)
        return xae_mtp_rw_hole_items(tail(items), mlex, env, sc, cons(
            (
                head(xae_mtp_rw_rec_items([a], mlex, env, sc, None))
                if (pairp(a) and
                    al_truthy(xae_case_proper_p(a)) and
                    symbolp(head(a)) and
                    (not (head(a) is None)) and
                    al_truthy(xae_t15_kw_sym_p(str(head(a)))))
                else xae_mtp_rw_rtype(a, mlex, env, sc)
            ),
            acc
        ))

# Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xae-mtp-rw-rtype`
# under template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
# template type. Mirrors the compiler's `xa-mtp-rec-items`.
def xae_mtp_rw_rec_items(items, mlex, env, sc, acc):
    if (not pairp(items)):
        return reverse(acc)
    else:
        a = head(items)
        n = (
            xae_proper_list_len_loop(a, 0)
            if (pairp(a) and (not al_truthy(xae_mtp_hole_p(a))) and al_truthy(xae_case_proper_p(a)))
            else 0
        )
        return xae_mtp_rw_rec_items(tail(items), mlex, env, sc, cons(
            ([xae_mtp_rw_type(head(a), mlex, env), xae_mtp_rw_rtype(head(tail(a)), mlex, env, sc)] if al_num_eq(n, 2) else ([
                xae_mtp_rw_type(head(a), mlex, env),
                xae_mtp_rw_type(head(tail(a)), mlex, env),
                xae_mtp_rw_rtype(nth(2, a), mlex, env, sc)
            ] if al_num_eq(n, 3) else xae_mtp_rw_type(a, mlex, env))),
            acc
        ))

# `xae-mtp-rw-rtype` over the elements of a template type wrapper under the same template scope.
def xae_mtp_rw_wrap_types(ts, mlex, env, sc, acc):
    if (not pairp(ts)):
        return reverse(acc)
    else:
        return xae_mtp_rw_wrap_types(tail(ts), mlex, env, sc, cons(xae_mtp_rw_rtype(head(ts), mlex, env, sc), acc))

# True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape the template
# rewriter reads as one hole.
def xae_t12_mtp_no_hole_tail_p(xs) -> bool:
    if (not pairp(xs)):
        return True
    elif al_truthy(xae_mtp_hole_p(xs)):
        return None
    else:
        return xae_t12_mtp_no_hole_tail_p(tail(xs))

# Runs the Wave-T12 static audits over a whole expanded program, after type declarations are prescanned and
# every annotation has already been validated: the alias capture checks in the compiler's order (every free-variable
# check, then the alias-mention checks), the exported-alias, hygiene and declaration-scope audits, then the walk. The
# singleton-symbol and length-variable flow checks (`xae-t12s-program`, tools/eval/xa_eval_t12s.aln) run last.
def xae_t12_static_program(forms, smap, privmap):
    vmap = xae_t12_collect_vars(forms, smap)
    tfs = xae_t12_type_forms(forms, None)
    rset = xae_t12_rec_alias_set(forms)
    cset = xae_t12_ctr_alias_set(tfs, vmap, {})
    rtab = map_merge(map_merge(xae_t12_collect_ref_aliases(forms, smap, {}), rset), cset)
    bans = [rtab, xae_t12_ctr_rec_set(tfs, vmap, rset), map_merge(cset, rset)]
    xae_t12_chk_aliases(forms, vmap, bans, 0)
    xae_t12_chk_aliases(forms, vmap, bans, 1)
    if al_num_eq(al_len(privmap), 0):
        True
    else:
        xae_t12_chk_exported(forms, smap, privmap)
    xae_t12_hy_program(forms, vmap, {})
    xae_t12_sc_walk(xae_t12_sc_push_decls(forms, cons({}, {}), None), vmap)
    xae_t12_walk_list(forms, {}, xae_t12_collect_noms(forms, {}, smap), smap, xae_t12_collect_fsigs(forms, {}))
    return xae_t12s_program(forms, smap)

