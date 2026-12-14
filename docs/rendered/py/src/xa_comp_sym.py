# [Alien pure view (python) | 74 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")

# Tests whether a normalized type code is the canonical singleton symbol descriptor `"sym:<name>"`, the one
# representation both the mono pass and the generic unifier carry for a quoted symbol literal type.
def xa_sym_lit_p(tp):
    return (stringp(tp) and (al_bool((al_len(tp) > 4)) and al_equal(al_sub(tp, 0, 4), "sym:")))

# Exact symbol name a singleton descriptor carries (the `(symbol->string s)` bytes of the literal).
def xa_sym_lit_name(tp):
    return al_sub(tp, 4, al_len(tp))

# Builds the canonical singleton descriptor for the symbol named `nm`.
def xa_sym_mk(nm):
    return ("sym:" + nm)

# Surface spelling of a singleton symbol type for diagnostics (`"sym:get"` reads back as `'get`).
def xa_sym_disp(tp):
    return ("'" + xa_sym_lit_name(tp))

# One-way widening of the feature: every singleton symbol type flows into plain `sym` (so no existing `sym`
# code breaks), and `sym` never flows back into a singleton without a flow-sensitive narrowing.
def xa_sym_widen_ok_p(t1, t2):
    return (al_equal(t2, "sym") if al_truthy(xa_sym_lit_p(t1)) else None)

# Tests whether a generic-pass target type accepts every plain `sym`: `sym` itself, a nullable `(? T)` whose
# inner type does, or a closed union listing `sym` (`(or sym str)`), so a singleton union widens into each.
def xa_sym_target_accepts_sym_p(db):
    if al_equal(db, "sym"):
        return True
    elif (pairp(db) and al_equal(head(db), "?") and pairp(tail(db))):
        return xa_sym_target_accepts_sym_p(nth(1, db))
    elif (pairp(db) and al_equal(head(db), "or") and pairp(tail(db)) and pairp(nth(1, db))):
        return xa_sym_str_member_p("sym", nth(1, db))
    else:
        return None

# One-way widening of a closed singleton symbol union (`(or 'ok 'err)`) to a `sym`-accepting target (`sym`,
# `(? sym)`, `(or sym str)`) inside immutable and covariant containers (`pair`, `tuple`, `list`, `vec`, `pvec`,
# `future`, `map`); a nullable `(? (or 'ok 'err))` widens only into a nullable target, so it never reaches a
# non-nullable `sym`. Strict invariant positions (`pid`, user invariant/contravariant generics) use
# `xa-gtyp-inv-eq-loop` and never widen through this helper.
def xa_sym_union_widen_ok_p(da, db):
    if (pairp(da) and al_equal(head(da), "?") and pairp(tail(da))):
        if (pairp(db) and al_equal(head(db), "?") and pairp(tail(db))):
            return xa_sym_union_widen_ok_p(nth(1, da), nth(1, db))
        else:
            return None
    elif (xa_sym_members_gen(da) is None):
        return None
    else:
        return xa_sym_target_accepts_sym_p(db)

# Container element, key and value types, and every type a fresh unification variable absorbs, infer the
# widened `sym`: a literal's exact symbol type survives only where an annotation asks for it, so
# `(list 'a 'b)` stays a `(list sym)` and `(map 'a 1 'b 2)` a `(map sym i64)` exactly as before Wave-T12.
def xa_sym_widen_elem(tp):
    if al_truthy(xa_sym_lit_p(tp)):
        return "sym"
    else:
        return tp

# Node budget of the deep widening walk, bounding the work one container element type can cost; a term past
# the budget is handed back unchanged from that node down, which only ever keeps the shallow widening.
def xa_sym_wd_lim():
    return 512

# Container constructors whose ARGUMENT positions a literal's inferred element type may widen through: the
# builtin covariant product and collection shapes only. `fn`, `pid`, `or`, a rigid `("tp" ...)` parameter, a
# `("uv" ...)` variable, a length-indexed `("vn" ...)` term and every user nominal stay opaque, because
# widening a contravariant or invariant position would let a value reach a callee that never agreed to take
# it (a `(fn ('get) i64)` element of a list must not become a `(fn (sym) i64)`).
def xa_sym_wd_ctor_p(c):
    return xa_str_in(c, "pair", "tuple", "list", "vec", "pvec", "map", "future")

# Tests whether a type term is a parameterized builtin container node (`("g"|"m" ctor (args ...) ...)`) the
# widening may descend into. Only the argument list is rewritten; the tag, the constructor name and any
# trailing per-slot literal metadata are copied verbatim, so no name slot can be mistaken for a type.
def xa_sym_wd_cont_node_p(tp):
    return (
        (
            (
                (
                    (
                        (
                            (pairp(nth(2, tp)) if al_truthy(xa_sym_wd_ctor_p(nth(1, tp))) else None)
                            if stringp(nth(1, tp))
                            else None
                        )
                        if al_truthy(xa_proper_list_p(tp))
                        else None
                    )
                    if pairp(tail(tail(tp)))
                    else None
                )
                if pairp(tail(tp))
                else None
            )
            if (al_equal(head(tp), "g") or al_equal(head(tp), "m"))
            else None
        )
        if pairp(tp)
        else None
    )

# Tests whether a type term is a nullable `("?" T ...)` node, whose inner type is a covariant position.
def xa_sym_wd_opt_node_p(tp):
    return (
        ((xa_proper_list_p(tp) if pairp(tail(tp)) else None) if al_equal(head(tp), "?") else None)
        if pairp(tp)
        else None
    )

# Tests whether a type term is a multi-value `("values" (T ...) ...)` node, whose slots are covariant.
def xa_sym_wd_values_node_p(tp):
    return (
        (
            ((pairp(nth(1, tp)) if al_truthy(xa_proper_list_p(tp)) else None) if pairp(tail(tp)) else None)
            if al_equal(head(tp), "values")
            else None
        )
        if pairp(tp)
        else None
    )

# Explicit-stack pre-scan over exactly the nodes the rewriter descends into, so a term that would not change
# is returned as is instead of being rebuilt.
def xa_sym_wd_has_p(stk, n):
    if (stk is None):
        return None
    elif (n > xa_sym_wd_lim()):
        return None
    else:
        t0 = head(stk)
        rem = tail(stk)
        if al_truthy(xa_sym_lit_p(t0)):
            return True
        elif al_truthy(xa_sym_wd_cont_node_p(t0)):
            return xa_sym_wd_has_p(xa_rev_prepend(nth(2, t0), rem), (n + 1))
        elif al_truthy(xa_sym_wd_opt_node_p(t0)):
            return xa_sym_wd_has_p(cons(nth(1, t0), rem), (n + 1))
        elif al_truthy(xa_sym_wd_values_node_p(t0)):
            return xa_sym_wd_has_p(xa_rev_prepend(nth(1, t0), rem), (n + 1))
        else:
            return xa_sym_wd_has_p(rem, (n + 1))

# Grammar-aware explicit-stack rewriter replacing every singleton symbol descriptor in a covariant container
# argument with plain `sym`. Frame kind 0 rebuilds a container's argument list, 1 a `("?" ...)` node and 2 a
# `("values" ...)` node; every other term, including a closed symbol union, is handed back untouched.
def xa_sym_wd_ev(tp, kstk, n):
    if (n > xa_sym_wd_lim()):
        return xa_sym_wd_cont(tp, kstk, n)
    elif al_truthy(xa_sym_lit_p(tp)):
        return xa_sym_wd_cont("sym", kstk, (n + 1))
    elif al_truthy(xa_sym_wd_cont_node_p(tp)):
        as_ = nth(2, tp)
        return xa_sym_wd_ev(head(as_), cons([0, head(tp), nth(1, tp), None, tail(as_), tail(tail(tail(tp)))], kstk), (n + 1))
    elif al_truthy(xa_sym_wd_opt_node_p(tp)):
        return xa_sym_wd_ev(nth(1, tp), cons([1, tail(tail(tp))], kstk), (n + 1))
    elif al_truthy(xa_sym_wd_values_node_p(tp)):
        ts = nth(1, tp)
        return xa_sym_wd_ev(head(ts), cons([2, None, tail(ts), tail(tail(tp))], kstk), (n + 1))
    else:
        return xa_sym_wd_cont(tp, kstk, (n + 1))

# Continuation step of the deep widening rewriter, filling one slot of the node on top of the frame stack and
# rebuilding that node once its last slot is done.
def xa_sym_wd_cont(val, kstk, n):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(3, fr))
            todo = nth(4, fr)
            if pairp(todo):
                return xa_sym_wd_ev(head(todo), cons([0, nth(1, fr), nth(2, fr), ndone, tail(todo), nth(5, fr)], rem), n)
            else:
                return xa_sym_wd_cont(cons(nth(1, fr), cons(nth(2, fr), cons(reverse(ndone), nth(5, fr)))), rem, n)
        elif al_equal(kind, 1):
            return xa_sym_wd_cont(cons("?", cons(val, nth(1, fr))), rem, n)
        else:
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if pairp(todo):
                return xa_sym_wd_ev(head(todo), cons([2, ndone, tail(todo), nth(3, fr)], rem), n)
            else:
                return xa_sym_wd_cont(cons("values", cons(reverse(ndone), nth(3, fr))), rem, n)

# Deep form of `xa-sym-widen-elem` for container element, key and value types: a literal pair, tuple or
# nested covariant container of quoted symbols infers the same widened `sym` slots it did before Wave-T12, so
# `(list (cons 'x 'fix) (cons 'y 'total))` stays one `(list (pair sym sym))` instead of splitting into a
# heterogeneous list. A closed symbol union is an annotation's type, never a literal's, so it is left exact,
# and so is every contravariant, invariant or opaque position (`xa-sym-wd-ctor-p`).
def xa_sym_widen_deep(tp):
    if al_truthy(xa_sym_lit_p(tp)):
        return "sym"
    elif (pairp(tp) is None):
        return tp
    elif (xa_sym_wd_has_p([tp], 0) is None):
        return tp
    else:
        return xa_sym_wd_ev(tp, None, 0)

# Coarse mono-pass symbol compatibility: plain `sym` and a singleton interoperate in BOTH directions, because
# the legacy pass has no flow-sensitive narrowing; `xa-gtyp-check-mod-lim` applies the one-way rule precisely.
def xa_sym_mono_compat_p(t1, t2):
    return al_or(
        (al_equal(t2, "sym") if al_truthy(xa_sym_lit_p(t1)) else None),
        lambda: (xa_sym_lit_p(t2) if al_equal(t1, "sym") else None)
    )

# Runtime kind a singleton descriptor behaves as, so predicate narrowing and union partitioning keep
# treating `'get` as a `sym` (`nil` for every other type code).
def xa_sym_kind(m):
    if al_truthy(xa_sym_lit_p(m)):
        return "sym"
    else:
        return None

# Tests whether a string already occurs in a plain list of strings.
def xa_sym_str_member_p(s, xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), s):
        return True
    else:
        return xa_sym_str_member_p(s, tail(xs))

# Tests whether every member of a union member list is a singleton symbol type, which is what makes the
# union closed enough for exhaustive `case` checking.
def xa_sym_all_lit_p(ms):
    if (ms is None):
        return None
    elif (xa_sym_lit_p(head(ms)) is None):
        return None
    elif (tail(ms) is None):
        return True
    else:
        return xa_sym_all_lit_p(tail(ms))

# Tests whether a union member list holds the singleton named `nm`.
def xa_sym_name_member_p(nm, ms):
    if (ms is None):
        return None
    elif (al_truthy(xa_sym_lit_p(head(ms))) and al_equal(xa_sym_lit_name(head(ms)), nm)):
        return True
    else:
        return xa_sym_name_member_p(nm, tail(ms))

# Member list with the singleton named `nm` removed, used by false-branch `(eq x 'nm)` narrowing.
def xa_sym_drop_name(ms, nm, acc):
    if (ms is None):
        return reverse(acc)
    elif (al_truthy(xa_sym_lit_p(head(ms))) and al_equal(xa_sym_lit_name(head(ms)), nm)):
        return xa_sym_drop_name(tail(ms), nm, acc)
    else:
        return xa_sym_drop_name(tail(ms), nm, cons(head(ms), acc))

# Closed singleton symbol members of a GENERIC-pass type (`"sym:x"` or `("or" (...))`), else `nil`.
def xa_sym_members_gen(tp):
    if al_truthy(xa_sym_lit_p(tp)):
        return [tp]
    elif (pairp(tp) and al_equal(head(tp), "or") and al_truthy(xa_sym_all_lit_p(nth(1, tp)))):
        return nth(1, tp)
    else:
        return None

# Closed singleton symbol members of a MONO-pass type (`"sym:x"`, `(or m ...)`, or narrowed `(or-inf m ...)`), else `nil`.
def xa_sym_members_mono(tp):
    if al_truthy(xa_sym_lit_p(tp)):
        return [tp]
    elif (pairp(tp) and
        (al_eq(head(tp), sym("or")) or al_eq(head(tp), sym("or-inf"))) and
        al_truthy(xa_sym_all_lit_p(tail(tp)))):
        return tail(tp)
    else:
        return None

# Tests whether a generic closed-union descriptor carries the `'inf` provenance marker added by branch joins
# and flow-sensitive narrowing, distinguishing inferred unions from declared annotations.
def xa_sym_or_inf_p(tp):
    return (pairp(tp) and (al_equal(head(tp), "or") and al_bool((not (xa_nth_safe(2, tp) is None)))))

# Maximum number of members a joined closed symbol union keeps before widening to plain `sym`, bounding the
# descriptors a long chain of symbol-returning branches can build.
def xa_sym_join_lim():
    return 24

# Folds one member list into a reversed deduplicated accumulator.
def xa_sym_union_add(ms, acc):
    if (ms is None):
        return acc
    elif al_truthy(xa_sym_str_member_p(head(ms), acc)):
        return xa_sym_union_add(tail(ms), acc)
    else:
        return xa_sym_union_add(tail(ms), cons(head(ms), acc))

# Deduplicated union of two singleton member lists in first-seen order.
def xa_sym_union2(a, b):
    return reverse(xa_sym_union_add(b, xa_sym_union_add(a, None)))

# Tests whether a generic-pass type is plain `sym` or a closed singleton symbol type or union, the family a
# symbol branch join stays inside.
def xa_sym_symish_p(tp):
    return (al_equal(tp, "sym") or al_bool((not (xa_sym_members_gen(tp) is None))))

# Branch join of two generic-pass singleton symbol types or closed symbol unions: `(if c 'get 'post)` joins
# to `("or" ("sym:get" "sym:post") 'inf)`, mixing with non-singleton `sym` (or overflowing the union budget)
# widens cleanly to `sym`, and joining two identical DECLARED closed unions preserves declared provenance.
def xa_sym_join_gen(d1, d2):
    if (al_equal(d1, "sym") and al_truthy(xa_sym_symish_p(d2))):
        return "sym"
    elif (al_equal(d2, "sym") and al_truthy(xa_sym_symish_p(d1))):
        return "sym"
    elif (al_truthy(xa_gtyp_or_p(d1)) and
        al_truthy(xa_gtyp_or_p(d2)) and
        (xa_sym_or_inf_p(d1) is None) and
        (xa_sym_or_inf_p(d2) is None) and
        al_truthy(xa_sym_all_lit_p(nth(1, d1))) and
        al_truthy(xa_sym_all_lit_p(nth(1, d2))) and
        al_truthy(xa_gtyp_or_set_eq_p(nth(1, d1), nth(1, d2)))):
        return d1
    else:
        a = xa_sym_members_gen(d1)
        b = xa_sym_members_gen(d2)
        if ((a is None) or (b is None)):
            return None
        else:
            ms = xa_sym_union2(a, b)
            if (xa_list_len(ms) > xa_sym_join_lim()):
                return "sym"
            elif (tail(ms) is None):
                return head(ms)
            else:
                return ["or", ms, sym("inf")]

# Branch-join result for the generic join's union arm: the exact closed symbol union when both sides are
# symbol types, else the ordinary `(or d1 d2)` descriptor (preserving `subst` for budget diagnostics).
def xa_sym_join_or(d1, d2, subst):
    sj = xa_sym_join_gen(d1, d2)
    if (sj is None):
        return xa_gtyp_mk_or_in([d1, d2], subst)
    else:
        return sj

# Recognizes `(quote <x>)` written in a type position; the reader parses `'ok` into exactly this shape.
def xa_sym_type_quote_p(typ):
    return (
        pairp(typ) and
        (
            symbolp(head(typ)) and
            (
                al_equal(string_downcase(str(head(typ))), "quote") and
                (pairp(tail(typ)) and al_bool((tail(tail(typ)) is None)))
            )
        )
    )

# Exact symbol name of a quoted type literal, rejecting every non-symbol quote (`'123`, `'"s"`, `'(a b)`,
# `'nil`, `'t`) and the EMPTY pipe-quoted symbol `'||` with a `Type error`, because only a non-empty symbol
# names a singleton symbol type (`alien-verify` and `alien-lean` reject `'||` the same way).
def xa_sym_type_quote_name(typ):
    qv = nth(1, typ)
    if (qv is None):
        raise RuntimeError("Type error: invalid quoted type 'nil, expected a symbol literal")
    elif al_eq(qv, True):
        raise RuntimeError("Type error: invalid quoted type 't, expected a symbol literal")
    elif (symbolp(qv) and (al_len(str(qv)) > 0)):
        return str(qv)
    else:
        raise RuntimeError(("Type error: invalid quoted type '" + (format_sexp(qv) + ", expected a symbol literal")))

# Normalizes a quoted symbol type annotation to its canonical `"sym:<name>"` runtime descriptor.
def xa_sym_type_quote_norm(typ):
    return xa_sym_mk(xa_sym_type_quote_name(typ))

# Singleton symbol names of a union's member list, in source order; every other member is skipped, so a
# repeat is caught whether or not the union is closed, exactly as `alien-lean` catches it.
def xa_sym_union_lit_names(ms, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    else:
        return xa_sym_union_lit_names(tail(ms), (
            cons(xa_sym_type_quote_name(head(ms)), acc)
            if al_truthy(xa_sym_type_quote_p(head(ms)))
            else acc
        ))

# First name of `names` that already appeared, or nil when they are pairwise distinct.
def xa_sym_first_dup(names, seen):
    if (names is None):
        return None
    elif (not (xa_sb_has_p(head(names), seen) is None)):
        return head(names)
    else:
        return xa_sym_first_dup(tail(names), xa_avl_put(head(names), True, seen))

# Rejects a union that repeats a singleton symbol member. The reader folds symbol case, so `'ok` and `'OK`
# are one and the same member and `(or 'ok 'OK)` is the same mistake as `(or 'ok 'ok)`: the second arm is
# unreachable, and `case` exhaustiveness over the union would otherwise count one member twice. The
# wording matches `alien-verify` and `alien-lean`, so all three tools reject the same source.
def xa_sym_chk_union_dups(ms):
    dup = xa_sym_first_dup(xa_sym_union_lit_names(ms, None), None)
    if (dup is None):
        return True
    else:
        raise RuntimeError(("Type error: duplicate member '" + (dup + (" in singleton symbol union " + format_sexp(cons(sym("or"), ms))))))

# Runtime guard predicate of a singleton descriptor: the value must be a symbol AND `eq` to that exact
# symbol, so a wrong symbol and every non-symbol both trap with `Runtime type error`.
def xa_sym_guard_ast(vsym, nm):
    return [
        sym("and"),
        [sym("__xa_b_symbolp"), vsym],
        [sym("__xa_b_eq"), vsym, [sym("quote"), string_to_symbol(nm)]]
    ]

# Guard predicate for a normalized type code when (and only when) it is a singleton symbol descriptor.
def xa_sym_guard_for(vsym, pt):
    if al_truthy(xa_sym_lit_p(pt)):
        return xa_sym_guard_ast(vsym, xa_sym_lit_name(pt))
    else:
        return None

# Symbol name of a `(quote <sym>)` VALUE expression, or `nil` for every other expression, so an equality
# test against a quoted symbol literal can narrow the other operand.
def xa_sym_quote_expr_name(e):
    if (xa_sym_type_quote_p(e) is None):
        return None
    else:
        qv = nth(1, e)
        if (symbolp(qv) and (not (qv is None)) and (not al_eq(qv, True))):
            return str(qv)
        else:
            return None

# Positive `(eq x 'name)` narrowing of a plain `sym` (or still-unknown) local to the singleton it must hold,
# matching the mono pass (`xa-typ-pred-refine-one`), which narrows an `any` local the same way.
def xa_sym_narrow_wide(cur, nm, truth):
    if (al_truthy(truth) and ((cur is None) or al_equal(cur, "sym") or al_equal(cur, "__err__"))):
        return cons(True, xa_sym_mk(nm))
    else:
        return None

# Narrowing of a non-nullable type through `(eq x 'nm)`: the true branch keeps the single member and the
# false branch drops it (`"__err__"` when nothing survives, which marks the branch unreachable). A multi-member
# narrowed remainder carries the `'inf` provenance marker so a catch-all `case` in that branch stays open.
def xa_sym_narrow_in(cur, nm, truth):
    ms = xa_sym_members_gen(cur)
    if (ms is None):
        return xa_sym_narrow_wide(cur, nm, truth)
    elif al_truthy(truth):
        if al_truthy(xa_sym_name_member_p(nm, ms)):
            return cons(True, xa_sym_mk(nm))
        else:
            return cons(True, "__err__")
    else:
        rest = xa_sym_drop_name(ms, nm, None)
        if al_equal(xa_list_len(rest), xa_list_len(ms)):
            return None
        elif (rest is None):
            return cons(True, "__err__")
        elif (tail(rest) is None):
            return cons(True, head(rest))
        else:
            return cons(True, ["or", rest, sym("inf")])

# Flow-sensitive narrowing of a local's generic type through a symbol equality test, carrying a nullable
# `(? T)` wrapper into the false branch (the test says nothing about `nil` there).
def xa_sym_narrow_eq(cur, nm, truth):
    isopt = (pairp(cur) and al_equal(head(cur), "?"))
    inner = (nth(1, cur) if al_truthy(isopt) else cur)
    r = xa_sym_narrow_in(inner, nm, truth)
    if (r is None):
        return None
    elif (al_truthy(isopt) and (truth is None)):
        return cons(True, xa_gtyp_mk_opt(tail(r)))
    else:
        return r

# Splits an unshadowed 2-argument `eq`/`equal` test into `(local-name . symbol-name)` when exactly one side
# is a quoted symbol literal and the other an unmutated local variable, else `nil`.
def xa_sym_eq_test_pair(args, mset):
    a = head(args)
    b = nth(1, args)
    an = xa_sym_quote_expr_name(a)
    bn = xa_sym_quote_expr_name(b)
    v = (a if ((an is None) and (not (bn is None))) else (b if ((bn is None) and (not (an is None))) else None))
    nm = (bn if (an is None) else an)
    if ((nm is None) or
        (v is None) or
        (symbolp(v) is None) or
        (not (xa_sb_has_p(str(v), mset) is None))):
        return None
    else:
        return cons(str(v), nm)

# Mono-pass fact an unshadowed 2-argument `eq`/`equal` test against a quoted symbol literal proves about an
# unmutated local: `(local . "sym:<name>")` on its TRUE branch and `(local . (sym-not . <name>))` on its FALSE
# branch, or `nil` when the test proves nothing.
def xa_sym_mono_eq_fact(hn, args, env, funs, mset, truth):
    if (xa_str_in(xa_bi_name(hn), "eq", "equal") is None):
        return None
    elif ((xa_bi_alias_p(hn) is None) and
        (al_truthy(xa_sb_has_p(hn, env)) or al_truthy(xa_sb_has_p(hn, funs)))):
        return None
    elif ((pairp(args) and (pairp(tail(args)) and al_bool((tail(tail(args)) is None)))) is None):
        return None
    else:
        pr = xa_sym_eq_test_pair(args, mset)
        if ((pr is None) or (xa_sb_has_p(head(pr), env) is None)):
            return None
        else:
            return cons(head(pr), (xa_sym_mk(tail(pr)) if al_truthy(truth) else cons(sym("sym-not"), tail(pr))))

# Narrowing of a mono-pass local descriptor through a positive singleton equality (`"sym:<name>"`) or negative
# subtraction (`(sym-not . <name>)`), preserving an outer `(opt ...)` wrapper on the false branch.
def xa_sym_mono_refine(tp, tgt):
    isopt = (pairp(tp) and al_eq(head(tp), sym("opt")))
    isopt_s = (xa_typ_is_opt_p(tp) if stringp(tp) else None)
    inner = (tail(tp) if al_truthy(isopt) else (xa_typ_opt_inner(tp) if al_truthy(isopt_s) else tp))
    ms = xa_sym_members_mono(inner)
    if (pairp(tgt) and al_eq(head(tgt), sym("sym-not"))):
        if (ms is None):
            return tp
        else:
            rest = xa_sym_drop_name(ms, tail(tgt), None)
            if al_equal(xa_list_len(rest), xa_list_len(ms)):
                return tp
            elif (rest is None):
                if (al_truthy(isopt) or al_truthy(isopt_s)):
                    return "nil"
                else:
                    return sym("dead")
            elif (tail(rest) is None):
                if (al_truthy(isopt) or al_truthy(isopt_s)):
                    return ("opt:" + head(rest))
                else:
                    return head(rest)
            else:
                u = cons(sym("or-inf"), rest)
                if (al_truthy(isopt) or al_truthy(isopt_s)):
                    return cons(sym("opt"), u)
                else:
                    return u
    else:
        nm = xa_sym_lit_name(tgt)
        if (not (ms is None)):
            if al_truthy(xa_sym_name_member_p(nm, ms)):
                return tgt
            else:
                return sym("dead")
        elif ((inner is None) or al_equal(inner, 0) or al_equal(inner, "sym") or al_equal(inner, "__err__")):
            return tgt
        else:
            return tp

# Refines the flow environment of one branch of an `(eq x 'name)` / `(equal x 'name)` test, leaving it
# untouched when the test names no unmutated local or the local's type learns nothing.
def xa_sym_narrow_eq_env(args, env, state, dyn, truth):
    pr = xa_sym_eq_test_pair(args, state[4])
    if (pr is None):
        return env
    else:
        hit = xa_avl_get(head(pr), head(env))
        if (hit is None):
            return env
        else:
            r = xa_sym_narrow_eq(xa_gtyp_deref(tail(hit), head(dyn)), tail(pr), truth)
            if (r is None):
                return env
            else:
                return xa_gtyp_env_put(head(pr), tail(r), env)

# Surface spelling of a closed singleton symbol scrutinee type for the Wave-T12 `case` diagnostics.
def xa_sym_desc_disp(ms):
    if (pairp(ms) and (tail(ms) is None)):
        return xa_sym_disp(head(ms))
    else:
        return ("(or" + (xa_sym_disp_join(ms, "") + ")"))

# Appends space-separated surface spellings of every singleton member onto `acc`.
def xa_sym_disp_join(ms, acc):
    if (ms is None):
        return acc
    else:
        return xa_sym_disp_join(tail(ms), (acc + (" " + xa_sym_disp(head(ms)))))

# Keys a `case` clause head names: a bare atom head is one key, a list head is its key list.
def xa_sym_case_keys(hd):
    if pairp(hd):
        return hd
    else:
        return [hd]

# Displays one `case` key for the unreachable-arm diagnostic (`'geet` for a symbol, the raw datum else).
def xa_sym_key_disp(k):
    if symbolp(k):
        return ("'" + str(k))
    else:
        return format_sexp(k)

# Tests whether a `case` clause is the `else`/`t` catch-all arm.
def xa_sym_case_def_p(cl):
    return ((xa_case_is_def_head_p(head(cl)) if pairp(tail(cl)) else None) if pairp(cl) else None)

# A `case` key is an UNEVALUATED datum, so a quoted symbol key `'get` compares against the two-element list
# `(quote get)` and can never match a symbol scrutinee; it is rejected with the spelling the author meant.
def xa_sym_quoted_key_err(k):
    qn = xa_sym_quote_expr_name(k)
    raise RuntimeError(("Type error: quoted case key '" + (qn + (" cannot match symbol scrutinee; write bare key (" + (qn + ")")))))

# Validates one clause's keys against the scrutinee's closed members, raising `quoted case key`,
# `duplicate case arm` and `unreachable case arm` with the exact Wave-T12 wording, and returns the
# extended covered-name list.
def xa_sym_case_keys_scan(ks, ms, covered):
    if (pairp(ks) is None):
        return covered
    else:
        k = head(ks)
        nm = (str(k) if (symbolp(k) and (not (k is None)) and (not al_eq(k, True))) else None)
        if ((nm is None) and (not (xa_sym_quote_expr_name(k) is None))):
            return xa_sym_quoted_key_err(k)
        elif ((nm is None) or (xa_sym_name_member_p(nm, ms) is None)):
            raise RuntimeError(("Type error: unreachable case arm " + (xa_sym_key_disp(k) + (" not in " + xa_sym_desc_disp(ms)))))
        elif al_truthy(xa_sym_str_member_p(nm, covered)):
            raise RuntimeError(("Type error: duplicate case arm '" + nm))
        else:
            return xa_sym_case_keys_scan(tail(ks), ms, cons(nm, covered))

# Collects one clause's keys WITHOUT raising, used by the inference probe that only needs coverage.
def xa_sym_case_keys_safe(ks, ms, covered):
    if (pairp(ks) is None):
        return covered
    else:
        k = head(ks)
        nm = (str(k) if (symbolp(k) and (not (k is None)) and (not al_eq(k, True))) else None)
        return xa_sym_case_keys_safe(tail(ks), ms, (
            cons(nm, covered)
            if ((not (nm is None)) and al_truthy(xa_sym_name_member_p(nm, ms)))
            else covered
        ))

# Open-dispatch key scan of a `case` that HAS a catch-all over an inferred closed type: a key outside the
# type is dead but legal (a macro-generated dispatch table, or a scrutinee narrowed by `(eq x 'get)`), so only
# an always-wrong quoted key (`'get`, and the never-symbol `'nil`, `'t`, `'3`) and a repeated symbol key are
# rejected. Returns the extended seen-name list.
def xa_sym_case_keys_open(ks, ms, covered):
    if (pairp(ks) is None):
        return covered
    else:
        k = head(ks)
        nm = (str(k) if (symbolp(k) and (not (k is None)) and (not al_eq(k, True))) else None)
        if ((nm is None) and (not (xa_sym_quote_expr_name(k) is None))):
            return xa_sym_quoted_key_err(k)
        elif ((nm is None) and al_truthy(xa_sym_type_quote_p(k))):
            raise RuntimeError(("Type error: unreachable case arm " + (xa_sym_key_disp(k) + (" not in " + xa_sym_desc_disp(ms)))))
        elif (nm is None):
            return xa_sym_case_keys_open(tail(ks), ms, covered)
        elif al_truthy(xa_sym_str_member_p(nm, covered)):
            raise RuntimeError(("Type error: duplicate case arm '" + nm))
        else:
            return xa_sym_case_keys_open(tail(ks), ms, cons(nm, covered))

# Scans every clause of a `case` over a closed singleton symbol scrutinee, returning
# `(covered-names . has-catch-all)`. `mode` 0 raises every diagnostic, 1 is the non-raising inference probe
# and 2 the open-dispatch scan (`xa-sym-case-keys-open`, whose seen names are not a coverage set).
def xa_sym_case_scan(cls, ms, covered, hasdef, mode):
    if (cls is None):
        return cons(covered, hasdef)
    elif (pairp(head(cls)) is None):
        return cons(covered, hasdef)
    elif al_truthy(xa_sym_case_def_p(head(cls))):
        return xa_sym_case_scan(tail(cls), ms, covered, True, mode)
    elif (pairp(tail(head(cls))) is None):
        return cons(covered, hasdef)
    else:
        ks = xa_sym_case_keys(head(head(cls)))
        return xa_sym_case_scan(tail(cls), ms, (xa_sym_case_keys_safe(ks, ms, covered) if al_equal(mode, 1) else (xa_sym_case_keys_open(ks, ms, covered) if al_equal(mode, 2) else xa_sym_case_keys_scan(ks, ms, covered))), hasdef, mode)

# Tests whether a `case` reaches a `t`/`else` catch-all arm, stopping at the first malformed clause exactly as
# `xa-sym-case-scan` (and `xa-gtyp-case-has-def-p`) do.
def xa_sym_case_any_def_p(cls):
    if (pairp(cls) is None):
        return None
    elif (pairp(head(cls)) is None):
        return None
    elif al_truthy(xa_sym_case_def_p(head(cls))):
        return True
    elif (pairp(tail(head(cls))) is None):
        return None
    else:
        return xa_sym_case_any_def_p(tail(cls))

# First member of the scrutinee's closed union no arm covers, or `nil` when every member is matched.
def xa_sym_case_missing(ms, covered):
    if (ms is None):
        return None
    elif al_truthy(xa_sym_str_member_p(xa_sym_lit_name(head(ms)), covered)):
        return xa_sym_case_missing(tail(ms), covered)
    else:
        return head(ms)

# A literal `(quote ...)` scrutinee keeps the legacy `case` behaviour: its singleton type IS the literal, so
# every other arm would read as unreachable, which is noise rather than a bug in the program.
def xa_sym_case_scrut_ok_p(scrut):
    return al_bool((xa_sym_type_quote_p(scrut) is None))

# Full Wave-T12 `case` check: raises `duplicate case arm`, `unreachable case arm` and `non-exhaustive case`,
# and returns `t` when the form leaves no implicit `nil` fallthrough (statically total, or a catch-all). A
# `case` with a catch-all is an open dispatch: unless `strictdef` says the closed type was declared, its keys
# get only the open scan, so an inferred type never turns a legal legacy arm into a compile error.
def xa_sym_case_verify(ms, cls, strictdef):
    isopen = (xa_sym_case_any_def_p(cls) if (strictdef is None) else None)
    sc = xa_sym_case_scan(cls, ms, None, None, (2 if al_truthy(isopen) else 0))
    miss = (None if al_truthy(isopen) else xa_sym_case_missing(ms, head(sc)))
    if (miss is None):
        return True
    elif (not (tail(sc) is None)):
        return True
    else:
        raise RuntimeError(("Type error: non-exhaustive case on " + (xa_sym_desc_disp(ms) + (": missing " + xa_sym_disp(miss)))))

# Non-raising exhaustiveness probe so type INFERENCE keeps the exact join of a statically total `case`
# (returning `t`) without turning a speculative inference round into a compile error.
def xa_sym_case_exh_p(ms, cls):
    sc = xa_sym_case_scan(cls, ms, None, None, 1)
    return (al_bool((not (tail(sc) is None))) or al_bool((xa_sym_case_missing(ms, head(sc)) is None)))

# Generic-pass entry: verifies a `case` whose scrutinee has a closed singleton symbol type and reports
# whether the form is total; every other scrutinee keeps the caller's `hasdef`. Declared closed unions of
# two or more members (`("or" ms)` without `'inf`) keep the unreachable-arm typo check even under a catch-all,
# while inferred branch joins and narrowed unions (`("or" ms 'inf)`) and lone singletons keep the open scan.
def xa_sym_case_chk_gen(scrut, vt, cls, hasdef):
    if (xa_sym_case_scrut_ok_p(scrut) is None):
        return hasdef
    else:
        ms = xa_sym_members_gen(vt)
        if (ms is None):
            return hasdef
        else:
            return al_or(
                xa_sym_case_verify(ms, cls, (pairp(tail(ms)) and al_bool((xa_sym_or_inf_p(vt) is None)))),
                lambda: hasdef
            )

# Generic-pass inference entry: the non-raising exhaustiveness probe behind the exact `case` join.
def xa_sym_case_exh_gen(scrut, vt, cls, hasdef):
    if ((not (hasdef is None)) or (xa_sym_case_scrut_ok_p(scrut) is None)):
        return hasdef
    else:
        ms = xa_sym_members_gen(vt)
        if (ms is None):
            return hasdef
        else:
            return xa_sym_case_exh_p(ms, cls)

# Expression-position entry of the generic pass. A `case` in value position is reached through
# `xa-gtyp-eval`, which must raise the same missing / unreachable / quoted-key diagnostics the statement
# position raises; only a SPECULATIVE inference round (`isinf`, the return-type fixpoint and the bottom
# probe, which re-run a body and throw the result away) keeps the non-raising probe, so a round that is
# discarded can never fail a build.
def xa_sym_case_chk_eval(scrut, vt, cls, hasdef, isinf):
    if (isinf is None):
        return xa_sym_case_chk_gen(scrut, vt, cls, hasdef)
    else:
        return xa_sym_case_exh_gen(scrut, vt, cls, hasdef)

# Mono-pass entry: raises the Wave-T12 `case` diagnostics (the legacy pass runs first, so it owns the
# message) and reports that a statically total `case` leaves no implicit `nil` fallthrough to check. Declared
# multi-member unions `(or ...)` keep the unreachable-arm check under a catch-all, while false-branch narrowed
# `(or-inf ...)` unions and lone singletons get the open scan.
def xa_sym_case_exh_mono(scrut, cls, env, state):
    if (xa_sym_case_scrut_ok_p(scrut) is None):
        return None
    else:
        vt = xa_typ_infer_val(scrut, env, state)
        ms = xa_sym_members_mono(vt)
        isinf = (pairp(vt) and al_eq(head(vt), sym("or-inf")))
        if (ms is None):
            return None
        else:
            return xa_sym_case_verify(ms, cls, (pairp(tail(ms)) and al_bool((isinf is None))))

# Coarse mono-pass compatibility between a length-indexed vector descriptor and another type code: a
# length-indexed vector interoperates with its own unindexed kind (and `vec` with tuples/structs), while
# precise length agreement is enforced by the generic checker.
def xa_typ_vecn_compat_p(t1, t2):
    k1 = xa_typ_vecn_kind(t1)
    k2 = xa_typ_vecn_kind(t2)
    if ((not (k1 is None)) and (not (k2 is None))):
        return al_equal(k1, k2)
    elif (not (k1 is None)):
        return (
            True
            if al_equal(t2, k1)
            else (al_or(xa_typ_is_tup_p(t2), lambda: xa_typ_is_struct_p(t2)) if al_equal(k1, "vec") else None)
        )
    else:
        return (
            True
            if al_equal(t1, k2)
            else (al_or(xa_typ_is_tup_p(t1), lambda: xa_typ_is_struct_p(t1)) if al_equal(k2, "vec") else None)
        )

# Tests whether `nil` inhabits some member of a mono union descriptor (`nil`, `bool`, `list`, or a
# nullable `opt:` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
def xa_typ_nil_ok_some_p(ms):
    if (ms is None):
        return None
    elif (al_equal(head(ms), "nil") or
        al_equal(head(ms), "bool") or
        al_equal(head(ms), "list") or
        al_truthy(xa_typ_is_opt_p(head(ms))) or
        (pairp(head(ms)) and al_eq(head(head(ms)), sym("opt")))):
        return True
    else:
        return xa_typ_nil_ok_some_p(tail(ms))

# Tests whether actual type `ta` is mono-compatible with some member of an expected union descriptor,
# keeping the widening direction (`i64` flows into `(or int str)`, `int` does not flow into `(or i64 str)`).
def xa_typ_compat_into_some_p(ms, ta):
    if (ms is None):
        return None
    elif al_truthy(xa_typ_compat_p(ta, head(ms))):
        return True
    else:
        return xa_typ_compat_into_some_p(tail(ms), ta)

# Tests whether any member of a union descriptor is mono-compatible with `tk`.
def xa_typ_compat_some_p(ms, tk):
    if (ms is None):
        return None
    elif al_truthy(xa_typ_compat_p(head(ms), tk)):
        return True
    else:
        return xa_typ_compat_some_p(tail(ms), tk)

# Exact-integer and numeric widening lattice shared by unification, container element positions and branch
# joins: `i64 <: int <: num` and `f64 <: num` hold one way only, while signed 62..64-bit integer literals
# (`"i64b"`) widen to `i64`, `int`, and `num` without matching non-numeric types or nominal newtypes.
def xa_gtyp_num_widen_ok_p(t1, t2):
    if al_equal(t2, "num"):
        return xa_str_in(t1, "i64", "i64b", "int", "f64", "num")
    elif al_equal(t2, "int"):
        return xa_str_in(t1, "i64", "i64b", "int")
    elif al_equal(t2, "i64"):
        return al_equal(t1, "i64b")
    else:
        return None

# Tests whether a normalized base name is one of the numeric scalars (including signed 64-bit literals `"i64b"`).
def xa_gtyp_num_base_p(s):
    return xa_str_in(s, "i64", "i64b", "int", "f64", "num")

# Least upper bound of two numeric scalar bases, or `nil` when the pair has no exact-integer/num join (keeping
# the legacy `i64` vs `f64` join, while joining `"i64"` and `"i64b"` to `"i64"`).
def xa_gtyp_num_join_base(s1, s2):
    if ((xa_gtyp_num_base_p(s2) if al_truthy(xa_gtyp_num_base_p(s1)) else None) is None):
        return None
    elif (al_truthy(xa_str_in(s1, "i64", "i64b")) and al_truthy(xa_str_in(s2, "i64", "i64b"))):
        return "i64"
    elif ((xa_str_in(s1, "int", "num") is None) and (xa_str_in(s2, "int", "num") is None)):
        return None
    elif (al_truthy(xa_str_in(s1, "i64", "i64b", "int")) and
        al_truthy(xa_str_in(s2, "i64", "i64b", "int"))):
        return "int"
    else:
        return "num"

