# [Alien pure view (python) | 161 fns, 0 structs | 12 effectful]
# effects: sys-exec=2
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

# Inside a generic body, refuses a value whose type mentions a caller type variable where the compiler requires a
# concrete type: an operand of an arithmetic, comparison or string builtin, or a parameter a plain def or a struct
# or data operation declares at a type other than `any`, so the value can never reach a trait call as that type
# (`(cmp (fx+ x 1) 0)`, `(cmp (box-v (make-box x)) 0)` for `x : b`).
# local
def xal_t9c_check_plain_args(hn: str, atys: list[Any], ctx: list[Any]) -> XalRespair:
    caller = al_at(ctx, 5)
    if (hn in al_at(ctx, 8)):
        return xal_t9c_check_psig(hn, (al_at(ctx, 8)).get(hn), atys, caller, al_at(ctx, 9))
    elif al_truthy(xal_t9c_operand_op_p(hn)):
        if al_truthy(xal_t9c_some_caller_tv_p(atys, caller)):
            return cons(
                None,
                ("Trait error: " + hn + " takes a value of a caller type variable inside a constrained generic")
            )
        else:
            return cons(True, True)
    else:
        return cons(True, True)

# Builtins whose operands must have a concrete numeric or string type, which the compiler refuses for a value of a
# caller type variable (`len`, `null`, `not`, `=`, `equal`, `eq`, `str` and `char-code` accept any value).
# local
def xal_t9c_operand_op_p(hn: str) -> bool:
    return (
        True
        if al_equal(hn, "fx+")
        else (
            True
            if al_equal(hn, "fx-")
            else (
                True
                if al_equal(hn, "fx*")
                else (
                    True
                    if al_equal(hn, "fxand")
                    else (
                        True
                        if al_equal(hn, "fxor")
                        else (
                            True
                            if al_equal(hn, "fxxor")
                            else (
                                True
                                if al_equal(hn, "fxshl")
                                else (
                                    True
                                    if al_equal(hn, "fxshr")
                                    else (
                                        True
                                        if al_equal(hn, "fxmulhi")
                                        else (
                                            True
                                            if al_equal(hn, "fx=")
                                            else (
                                                True
                                                if al_equal(hn, "fx<")
                                                else (
                                                    True
                                                    if al_equal(hn, "fx>")
                                                    else (
                                                        True
                                                        if al_equal(hn, "fx<=")
                                                        else (
                                                            True
                                                            if al_equal(hn, "fx>=")
                                                            else (
                                                                True
                                                                if al_equal(hn, "+")
                                                                else (
                                                                    True
                                                                    if al_equal(hn, "-")
                                                                    else (
                                                                        True
                                                                        if al_equal(hn, "*")
                                                                        else (
                                                                            True
                                                                            if al_equal(hn, "<")
                                                                            else (
                                                                                True
                                                                                if al_equal(hn, ">")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(hn, "<=")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(hn, ">=")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(hn, "cat")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(hn, "string-append")
                                                                                                else (True if al_equal(hn, "string-length") else xat9_numeric_op_p(hn))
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

# True when some type in `tys` mentions a caller type variable.
# local
def xal_t9c_some_caller_tv_p(tys: list[Any], caller: dict[str, Any]) -> bool:
    if (tys is None):
        return None
    elif al_truthy(xal_t9c_ty_mentions_caller_tv_p(head(tys), caller)):
        return True
    else:
        return xal_t9c_some_caller_tv_p(tail(tys), caller)

# True when an inferred type is, or has a component that is, one of the caller type variables in `caller`.
# local
def xal_t9c_ty_mentions_caller_tv_p(ty: Any, caller: dict[str, Any]) -> bool:
    if stringp(ty):
        return al_bool((ty in caller))
    elif pairp(ty):
        return al_or(
            xal_t9c_ty_mentions_caller_tv_p(head(ty), caller),
            lambda: xal_t9c_ty_mentions_caller_tv_p(tail(ty), caller)
        )
    else:
        return None

# Walks one call's argument types against a plain callee's declared `(type . annotation)` parameters: an argument
# whose type mentions a caller type variable must match a parameter annotated at anything but `any`.
# local
def xal_t9c_check_psig(hn: str, ps: list[Any], atys: list[Any], caller: dict[str, Any], sigs: dict[str, Any]) -> XalRespair:
    if ((not pairp(ps)) or (not pairp(atys))):
        return cons(True, True)
    elif ((not (tail(head(ps)) is None)) and
        (not al_truthy(xal_t9c_dynamic_ann_p(xat9_expand_ann(tail(head(ps)), sigs, {})))) and
        al_truthy(xal_t9c_ty_mentions_caller_tv_p(head(atys), caller)) and
        (not ((not (head(head(ps)) is None)) and al_truthy(xal_t9c_ty_compat_p(head(head(ps)), head(atys)))))):
        return cons(
            None,
            ("Trait error: an argument to " + hn + " of a caller type variable does not have its declared type" + " inside a constrained generic")
        )
    else:
        return xal_t9c_check_psig(hn, tail(ps), tail(atys), caller, sigs)

# True for the dynamic annotation `any`, which accepts a value of any type.
# local
def xal_t9c_any_ann_p(ann: Any) -> bool:
    return (symbolp(ann) and (al_bool((not (ann is None))) and al_equal(string_downcase(str(ann)), "any")))

# True when a value of inferred type `i` may stand where type `d` is declared: the same type, a list, vector or pair
# literal of its shape, a bare value of T or nil at an optional `(? T)`, or nil (false) at `bool`.
# local
def xal_t9c_ty_compat_p(d: Any, i: Any) -> bool:
    dh = xal_t9c_cty_head(d)
    if al_equal(d, i):
        return True
    elif (al_equal(dh, "list") or al_equal(dh, "vec")):
        l = xal_t9c_as_lit_ty(dh, i)
        return (al_bool((not (l is None))) and (al_bool((tail(l) is None)) or al_equal(nth(1, l), nth(1, d))))
    elif al_equal(dh, "pair"):
        return (al_equal(xal_t9c_cty_head(i), "pair-lit") and al_equal(tail(i), tail(d)))
    elif al_equal(dh, "?"):
        return (
            al_equal(nth(1, d), i) or
            (al_equal(xal_t9c_cty_head(i), "list-lit") and al_bool((tail(i) is None)))
        )
    elif al_equal(d, "bool"):
        return (al_equal(xal_t9c_cty_head(i), "list-lit") and al_bool((tail(i) is None)))
    else:
        return None

# Static type of one typed `let` binder. Outside a generic body it is the declared type, as the compiler checks the
# value against it. Inside one (`'check` mode) the declaration must agree with a value whose type mentions a caller
# type variable (the compiler rejects `((u i64) x)` for `x : b`, so the annotation can never launder `b` into an i64
# trait call), and a declaration over a value of unknown type is not trusted, the binder staying unknown, since that
# value may hold a caller type variable too.
# local
def xal_t9c_bind_ty(nm: Any, ann: Any, dty: Any, ity: Any, ctx: list[Any]) -> XalRespair:
    if (not al_eq(al_at(ctx, 6), sym("check"))):
        return cons(True, dty)
    elif ((not (dty is None)) and (not (ity is None)) and al_truthy(xal_t9c_ty_compat_p(dty, ity))):
        return cons(True, dty)
    elif (al_truthy(xal_t9c_ty_mentions_caller_tv_p(ity, al_at(ctx, 5))) and
        (not al_truthy(xal_t9c_dynamic_ann_p(xat9_expand_ann(ann, al_at(ctx, 9), xat9_vars(map_keys(al_at(ctx, 5)), {})))))):
        return cons(
            None,
            ("Trait error: typed binding " + string_downcase(str(nm)) + " declares another type than its value" + " of a caller type variable inside a constrained generic")
        )
    else:
        return cons(True, None)

# Rewrites one binding list, rejecting binders that shadow trait methods or generics and extending the environment;
# `let*` sees earlier binders while `let` and `par-let` evaluate initializers in the outer scope.
# local
def xal_t9c_rw_binds(bs: Any, ienv: dict[str, Any], cur: dict[str, Any], seq: bool, ictx: list[Any], cctx: list[Any], acc: list[Any]) -> XalRespair:
    if (not pairp(bs)):
        return cons(True, [reverse(acc), cur, cctx])
    elif (not (pairp(head(bs)) and
        al_truthy(xal_proper_list_p(head(bs))) and
        al_num_eq(xal_proper_list_len(head(bs)), 2))):
        return xal_t9c_rw_binds(tail(bs), ienv, cur, seq, ictx, cctx, cons(head(bs), acc))
    else:
        b = head(bs)
        bv = head(b)
        return xal_let_ok(
            (ir(xal_t9c_rw(nth(1, b), ienv, ictx)))(),
            (
                lambda typed:
                    (
                        lambda nm:
                            xal_let_ok(
                                (_sh((cons(True, True) if (nm is None) else xal_t9c_check_shadow([nm], ictx))))(
                                    ty(
                                        (
                                            xal_t9c_bind_ty(nm, nth(1, bv), xal_t9c_ty_of(nth(1, bv), al_at(ictx, 5), al_at(ictx, 7)), al_at(ir, 1), ictx)
                                            if al_truthy(typed)
                                            else cons(True, al_at(ir, 1))
                                        )
                                    )
                                ),
                                (
                                    lambda ncur, ncctx:
                                        xal_t9c_rw_binds(tail(bs), (ncur if al_truthy(seq) else ienv), ncur, seq, (ncctx if al_truthy(seq) else ictx), ncctx, cons([bv, al_at(ir, 0)], acc))
                                )((cur if (nm is None) else map_put(cur, string_downcase(str(nm)), ty)), (cctx if (nm is None) else xal_t9c_drop_guarded([nm], cctx)))
                            )
                    )((head(bv) if al_truthy(typed) else (bv if (symbolp(bv) and (not (bv is None))) else None)))
            )((
                    (
                        (
                            al_bool(al_num_eq(xal_proper_list_len(bv), 2)) and
                            (symbolp(head(bv)) and al_bool((not (head(bv) is None))))
                        )
                        if al_truthy(xal_proper_list_p(bv))
                        else None
                    )
                    if pairp(bv)
                    else None
                ))
        )

# Rewrites a body form list like `xal-t9c-rw-list`, also returning the inferred type of its last form (nil for an
# empty or dotted list), so a `let` has the type its body returns.
# local
def xal_t9c_rw_body(xs: Any, env: dict[str, Any], ctx: list[Any], acc: list[Any], lty: Any) -> XalRespair:
    if (xs is None):
        return cons(True, [reverse(acc), lty])
    elif (not pairp(xs)):
        return cons(True, [xal_rev_append(acc, xs), None])
    else:
        return xal_let_ok(
            (r(xal_t9c_rw(head(xs), env, ctx)))(),
            xal_t9c_rw_body(tail(xs), env, ctx, cons(al_at(r, 0), acc), al_at(r, 1))
        )

# Rewrites `let` / `let*` / `par-let`, threading binder types into the body environment; the form has the type of
# its last body form, as in the compiler.
# local
def xal_t9c_rw_let(e: Any, env: dict[str, Any], ctx: list[Any], seq: bool) -> XalRespair:
    if (not pairp(tail(e))):
        return xal_t9c_rw_plain(e, xal_t9c_head(e), env, ctx)
    else:
        return xal_let_ok(
            (br(xal_t9c_rw_binds(head(tail(e)), env, env, seq, ctx, ctx, None)))(),
            xal_let_ok(
                (body(xal_t9c_rw_body(tail(tail(e)), al_at(br, 1), al_at(br, 2), None, None)))(),
                cons(True, [cons(head(e), cons(al_at(br, 0), al_at(body, 0))), al_at(body, 1)])
            )
        )

# Rewrites a lambda body after checking parameter shadowing, clearing lambda params as unknown.
# local
def xal_t9c_rw_lambda(e: Any, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    if (not pairp(tail(e))):
        return cons(True, [e, None])
    else:
        ps = head(tail(e))
        bnames = xal_t9c_binder_names(ps, None)
        nenv = xal_t9c_clear_pat([ps], env)
        lctx = xal_t9c_drop_guarded(bnames, ctx)
        rest = tail(tail(e))
        sp = xal_t9c_split_at(rest, (2 if (pairp(rest) and al_eq(head(rest), sym("->"))) else 0), None)
        return xal_let_ok(
            (_sh(xal_t9c_check_shadow(bnames, ctx)))(body(xal_t9c_rw_list(tail(sp), nenv, lctx, None))),
            cons(True, [cons(head(e), cons(ps, xal_append_fast(head(sp), body))), None])
        )

# Rewrites `bind` / `mv-let` after checking binder shadowing; its multiple-value binders shadow as unknown.
# local
def xal_t9c_rw_bind(e: Any, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    if (not (pairp(tail(e)) and pairp(tail(tail(e))))):
        return xal_t9c_rw_plain(e, xal_t9c_head(e), env, ctx)
    else:
        bnames = xal_t9c_binder_names(head(tail(e)), None)
        nenv = xal_t9c_clear_pat([head(tail(e))], env)
        bctx = xal_t9c_drop_guarded(bnames, ctx)
        return xal_let_ok(
            (_sh(xal_t9c_check_shadow(bnames, ctx)))(
                pr(xal_t9c_rw(nth(2, e), env, ctx)),
                body(xal_t9c_rw_list(tail(tail(tail(e))), nenv, bctx, None))
            ),
            cons(True, [cons(head(e), cons(head(tail(e)), cons(al_at(pr, 0), body))), None])
        )

# Rewrites each match arm under a pattern-shadowed environment, refusing patterns that shadow trait/generic names.
# local
def xal_t9c_rw_clauses(cls: Any, env: dict[str, Any], ctx: list[Any], acc: list[Any]) -> XalRespair:
    if (cls is None):
        return cons(True, reverse(acc))
    elif (not pairp(cls)):
        return cons(True, xal_rev_append(acc, cls))
    else:
        sp = xal_split_match_clause(head(cls))
        if (al_at(sp, 0) is None):
            return xal_t9c_rw_clauses(tail(cls), env, ctx, cons(head(cls), acc))
        else:
            pnames = xal_t9c_pat_names([al_at(sp, 1)], None)
            nenv = xal_t9c_clear_pat([al_at(sp, 1)], env)
            cctx = xal_t9c_drop_guarded(pnames, ctx)
            return xal_let_ok(
                (_sh(xal_t9c_check_shadow(pnames, ctx)))(
                    gr((xal_t9c_rw(al_at(sp, 3), nenv, cctx) if al_truthy(al_at(sp, 2)) else cons(True, [None, None]))),
                    br(xal_t9c_rw_list(al_at(sp, 4), nenv, cctx, None))
                ),
                xal_t9c_rw_clauses(tail(cls), env, ctx, cons(
                    (
                        cons(al_at(sp, 1), cons(head(tail(head(cls))), cons(al_at(gr, 0), br)))
                        if al_truthy(al_at(sp, 2))
                        else cons(al_at(sp, 1), br)
                    ),
                    acc
                ))
            )

# Rewrites a `match`: patterns stay verbatim and only the scrutinee, guards and arm bodies are rewritten.
# local
def xal_t9c_rw_match(e: Any, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    if (not pairp(tail(e))):
        return cons(True, [e, None])
    else:
        return xal_let_ok(
            (sr(xal_t9c_rw(head(tail(e)), env, ctx)))(cls(xal_t9c_rw_clauses(tail(tail(e)), env, ctx, None))),
            cons(True, [cons(head(e), cons(al_at(sr, 0), cls)), None])
        )

# Rewrites the bodies of `case` arms, leaving every literal key list untouched.
# local
def xal_t9c_rw_case_cls(cls: Any, env: dict[str, Any], ctx: list[Any], acc: list[Any]) -> XalRespair:
    if (cls is None):
        return cons(True, reverse(acc))
    elif (not pairp(cls)):
        return cons(True, xal_rev_append(acc, cls))
    elif (not (pairp(head(cls)) and al_truthy(xal_proper_list_p(head(cls))))):
        return xal_t9c_rw_case_cls(tail(cls), env, ctx, cons(head(cls), acc))
    else:
        return xal_let_ok(
            (br(xal_t9c_rw_list(tail(head(cls)), env, ctx, None)))(),
            xal_t9c_rw_case_cls(tail(cls), env, ctx, cons(cons(head(head(cls)), br), acc))
        )

# Rewrites a `case` scrutinee and arm bodies while its datum keys stay verbatim.
# local
def xal_t9c_rw_case(e: Any, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    if (not pairp(tail(e))):
        return cons(True, [e, None])
    else:
        return xal_let_ok(
            (sr(xal_t9c_rw(head(tail(e)), env, ctx)))(cls(xal_t9c_rw_case_cls(tail(tail(e)), env, ctx, None))),
            cons(True, [cons(head(e), cons(al_at(sr, 0), cls)), None])
        )

# Rewrites every test and body expression of a `cond` clause list.
# local
def xal_t9c_rw_cond_cls(cls: Any, env: dict[str, Any], ctx: list[Any], acc: list[Any]) -> XalRespair:
    if (cls is None):
        return cons(True, reverse(acc))
    elif (not pairp(cls)):
        return cons(True, xal_rev_append(acc, cls))
    elif (not (pairp(head(cls)) and al_truthy(xal_proper_list_p(head(cls))))):
        return xal_t9c_rw_cond_cls(tail(cls), env, ctx, cons(head(cls), acc))
    else:
        return xal_let_ok(
            (br(xal_t9c_rw_list(head(cls), env, ctx, None)))(),
            xal_t9c_rw_cond_cls(tail(cls), env, ctx, cons(br, acc))
        )

# Rewrites a `cond`, keeping its clause structure intact.
# local
def xal_t9c_rw_cond(e: Any, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    return xal_let_ok(
        (cls(xal_t9c_rw_cond_cls(tail(e), env, ctx, None)))(),
        cons(True, [cons(head(e), cls), None])
    )

# Infers a trait call's receiver type across every parameter whose trait type is `tvlow`, failing closed if
# any such argument has an unknown type or disagrees with another receiver position. Accepts a bare `nil`
# literal as the false value once a preceding receiver established `bool`, matching the compiler.
# local
def xal_t9c_find_receiver_ty(tps: Any, args: Any, atys: list[Any], tvlow: str, cur: Any, hn: str) -> XalRespair:
    if ((not pairp(tps)) or (atys is None)):
        if (cur is None):
            return cons(
                None,
                ("Trait error: unconstrained trait method call " + hn + ": the receiver type cannot be inferred")
            )
        else:
            return cons(True, cur)
    else:
        pty = nth(1, head(tps))
        if (not (symbolp(pty) and (not (pty is None)) and al_equal(string_downcase(str(pty)), tvlow))):
            return xal_t9c_find_receiver_ty(tail(tps), (tail(args) if pairp(args) else None), tail(atys), tvlow, cur, hn)
        else:
            aty = head(atys)
            if (al_equal(cur, "bool") and pairp(args) and (head(args) is None)):
                return xal_t9c_find_receiver_ty(tail(tps), tail(args), tail(atys), tvlow, cur, hn)
            elif ((aty is None) or ((not stringp(aty)) and (not pairp(aty)))):
                return cons(
                    None,
                    ("Trait error: unconstrained trait method call " + hn + ": the receiver type cannot be inferred")
                )
            elif ((not (cur is None)) and (not al_equal(xal_t9c_ty_key(cur), xal_t9c_ty_key(aty)))):
                return cons(None, ("Trait error: inconsistent receiver types in trait method call " + hn))
            else:
                return xal_t9c_find_receiver_ty(tail(tps), (tail(args) if pairp(args) else None), tail(atys), tvlow, aty, hn)

# Resolves a trait method call against the static receiver type across all `tv`-typed parameters: inside a
# generic the receiver's type variable must carry this trait, at a concrete type the impl must exist.
# local
def xal_t9c_rw_trait_call(e: Any, hn: str, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    tlow = (al_at(ctx, 0)).get(hn)
    trec = (al_at(ctx, 1)).get(tlow)
    tm = xal_t9c_find_method(al_at(trec, 2), hn)
    nargs = xal_proper_list_len(tail(e))
    want = xal_proper_list_len(al_at(tm, 1))
    if (not al_num_eq(nargs, want)):
        return cons(
            None,
            ("Trait error: arity mismatch: trait method " + hn + " expects " + str(want) + " arguments but got " + str(nargs))
        )
    elif al_num_eq(nargs, 0):
        return cons(None, ("Trait error: trait method " + hn + " has no receiver argument"))
    else:
        return xal_let_ok(
            (ar(xal_t9c_rw_args(tail(e), env, ctx, None, None)))(rty(xal_t9c_find_receiver_ty(al_at(tm, 1), tail(e), al_at(ar, 1), string_downcase(str(al_at(trec, 1))), None, hn))),
            (
                lambda tvlow:
                    (
                        lambda rkey:
                            (
                                lambda rsub:
                                    (
                                        lambda rt:
                                            xal_let_ok(
                                                (_nr(
                                                    (
                                                        xal_t9c_check_trait_nonrecv(al_at(tm, 1), al_at(ar, 1), tvlow, rsub, ctx, hn)
                                                        if al_eq(al_at(ctx, 6), sym("check"))
                                                        else cons(True, True)
                                                    )
                                                ))(),
                                                ((
                                                    cons(
                                                        None,
                                                        ("Trait error: unconstrained trait method call " + hn + ": type variable " + rty + " is not constrained by trait " + tlow)
                                                    )
                                                    if (not al_truthy(xal_t9c_str_mem_p(tlow, (al_at(ctx, 5)).get(rty))))
                                                    else cons(True, [cons(head(e), al_at(ar, 0)), rt])
                                                ) if (stringp(rty) and (rty in al_at(ctx, 5))) else (cons(None, ("Trait error: unconstrained trait method call " + hn)) if (not (al_truthy(xal_t9c_concrete_ty_p(rty, al_at(ctx, 7))) or
                                                    al_truthy(xal_t9c_container_ty_p(rty, al_at(ctx, 7))))) else (cons(None, ("Trait error: missing impl of trait " + tlow + " for " + rkey)) if (not ((tlow + "/" + rkey) in al_at(ctx, 2))) else cons(True, [cons(xal_t9c_impl_name(tlow, rkey, hn), al_at(ar, 0)), rt]))))
                                            )
                                    )(xal_t9c_ty_of(xal_t9c_subst(al_at(tm, 2), rsub), al_at(ctx, 5), al_at(ctx, 7)))
                            )(map_put({}, tvlow, xal_t9c_ty_expr(rty)))
                    )(xal_t9c_ty_key(rty))
            )(string_downcase(str(al_at(trec, 1))))
        )

# Canonical lowercase s-expression rendering of a `xal-t9c-ty-of` type value, the key a parameterized
# impl's type component is z-encoded from: `("list" "i64")` renders as `(list i64)`, exactly as
# `xa-tr-ty-key` keys it, so the mangled components stay injective and contain no bare `_`.
# local
def xal_t9c_ty_key(cty: Any) -> str:
    if stringp(cty):
        return cty
    elif (pairp(cty) and al_truthy(xal_proper_list_p(cty))):
        return ("(" + xal_join(xal_t9c_ty_key_list(cty, None), " ") + ")")
    else:
        return ""

# Renders every component of a container type value for `xal-t9c-ty-key`.
# local
def xal_t9c_ty_key_list(xs: Any, acc: list[str]) -> list[str]:
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xal_t9c_ty_key_list(tail(xs), cons(xal_t9c_ty_key(head(xs)), acc))

# Rebuilds the Alien type EXPRESSION of a type value, so an instantiated impl's parameters and return type
# are written in the source language again (`("list" "i64")` -> `(list i64)`).
# local
def xal_t9c_ty_expr(cty: Any) -> Any:
    if stringp(cty):
        return string_to_symbol(cty)
    elif (pairp(cty) and al_truthy(xal_proper_list_p(cty))):
        return cons(string_to_symbol(head(cty)), xal_t9c_ty_expr_list(tail(cty), None))
    else:
        return None

# Rebuilds the type-expression arguments of a container type value.
# local
def xal_t9c_ty_expr_list(xs: Any, acc: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xal_t9c_ty_expr_list(tail(xs), cons(xal_t9c_ty_expr(head(xs)), acc))

# True for a container type value a parameterized impl may be attached to: a `list`, `pair`, `vec` or
# `pvec` whose component types are themselves modelled.
# local
def xal_t9c_container_ty_p(cty: Any, mts: dict[str, bool]) -> bool:
    return (
        (
            (
                (
                    xal_t9c_container_args_ok_p(tail(cty), mts)
                    if al_truthy((lambda h: (al_equal(h, "list") or (al_equal(h, "pair") or al_equal(h, "pvec"))))(head(cty)))
                    else None
                )
                if stringp(head(cty))
                else None
            )
            if al_truthy(xal_proper_list_p(cty))
            else None
        )
        if pairp(cty)
        else None
    )

# Component check of `xal-t9c-container-ty-p`.
# local
def xal_t9c_container_args_ok_p(xs: Any, mts: dict[str, bool]) -> bool:
    if (not pairp(xs)):
        return True
    elif (al_truthy(xal_t9c_concrete_ty_p(head(xs), mts)) or
        al_truthy(xal_t9c_container_ty_p(head(xs), mts))):
        return xal_t9c_container_args_ok_p(tail(xs), mts)
    else:
        return None

# Nesting depth of a type value, the measure the parameterized-impl recursion cap of 16 bounds.
# local
def xal_t9c_ty_depth(cty: Any) -> int:
    if (not (pairp(cty) and al_truthy(xal_proper_list_p(cty)))):
        return 0
    else:
        return al_wrap((1 + xal_t9c_ty_depth_list(tail(cty), 0)))

# Deepest component of a container type value.
# local
def xal_t9c_ty_depth_list(xs: Any, best: int) -> int:
    if (not pairp(xs)):
        return best
    else:
        return xal_t9c_ty_depth_list(tail(xs), (lambda d: (d if (d > best) else best))(xal_t9c_ty_depth(head(xs))))

# Parses one parameterized `(impl ((a Ord) ...) (Trait <pattern>) member ...)` block into the record
# (vec trait-low constraints pattern members what), failing closed on every malformed shape.
# local
def xal_t9c_parse_param_impl(f: Any, traits: dict[str, Any]) -> XalRespair:
    cs = head(tail(f))
    hdr = nth(2, f)
    if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 3))):
        return cons(None, "Trait error: malformed parameterized impl block")
    elif (not (pairp(cs) and al_truthy(xal_proper_list_p(cs)))):
        return cons(None, "Trait error: malformed constraint list of a parameterized impl")
    elif (not (pairp(hdr) and
        al_truthy(xal_proper_list_p(hdr)) and
        al_num_eq(xal_proper_list_len(hdr), 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)))):
        return cons(None, "Trait error: malformed parameterized impl header, expected (TraitName Pattern)")
    else:
        tlow = string_downcase(str(head(hdr)))
        if (not (tlow in traits)):
            return cons(None, ("Trait error: impl of undeclared trait " + tlow))
        else:
            return xal_let_ok(
                (bs(xal_t9c_parse_impl_cstrs(cs, head(hdr), traits, {}, None)))(),
                cons(
                    True,
                    [
                        tlow,
                        bs,
                        nth(1, hdr),
                        tail(tail(tail(f))),
                        ("impl (" + tlow + " " + format_sexp(nth(1, hdr)) + ")")
                    ]
                )
            )

# Validates a parameterized impl's `((a Ord) (b Ord))` constraint list, closing each variable's bounds
# under the supertrait relation and rejecting undeclared traits and duplicate variables.
# local
def xal_t9c_parse_impl_cstrs(cs: Any, tname: Any, traits: dict[str, Any], seen: dict[str, bool], acc: list[Any]) -> XalRespair:
    if (cs is None):
        return cons(True, reverse(acc))
    elif (not (pairp(cs) and
        pairp(head(cs)) and
        al_truthy(xal_proper_list_p(head(cs))) and
        (xal_proper_list_len(head(cs)) >= 2) and
        al_truthy(xal_tparam_sym_valid_p(head(head(cs)))))):
        return cons(
            None,
            ("Trait error: every constraint of impl " + str(tname) + " must be a (tyvar Trait ...) pair")
        )
    elif (string_downcase(str(head(head(cs)))) in seen):
        return cons(
            None,
            ("Trait error: duplicate type variable " + str(head(head(cs))) + " in impl " + str(tname))
        )
    else:
        tv = head(head(cs))
        return xal_let_ok(
            (bs0(xal_t9c_parse_bounds(tail(head(cs)), tname, tv, traits, {}, None)))(bs(xal_t9c_close_bounds(bs0, traits))),
            xal_t9c_parse_impl_cstrs(tail(cs), tname, traits, map_put(seen, string_downcase(str(tv)), True), cons(cons(string_downcase(str(tv)), bs), acc))
        )

# Matches a parameterized impl's type pattern against a concrete type value, binding each constraint type
# variable; returns (cons t solution) or (cons nil nil) when the pattern does not apply.
# local
def xal_t9c_match_pat(pat: Any, cty: Any, tvs: dict[str, Any], sol: dict[str, Any]) -> tuple[bool, Any]:
    if (symbolp(pat) and (not (pat is None)) and (string_downcase(str(pat)) in tvs)):
        k = string_downcase(str(pat))
        if (not (k in sol)):
            return cons(True, map_put(sol, k, cty))
        elif al_equal(xal_t9c_ty_key(sol.get(k)), xal_t9c_ty_key(cty)):
            return cons(True, sol)
        else:
            return cons(None, None)
    elif (symbolp(pat) and (not (pat is None))):
        if (stringp(cty) and al_equal(string_downcase(str(pat)), cty)):
            return cons(True, sol)
        else:
            return cons(None, None)
    elif (pairp(pat) and
        al_truthy(xal_proper_list_p(pat)) and
        symbolp(head(pat)) and
        pairp(cty) and
        al_truthy(xal_proper_list_p(cty)) and
        stringp(head(cty)) and
        al_equal(string_downcase(str(head(pat))), head(cty)) and
        al_num_eq(xal_proper_list_len(tail(pat)), xal_proper_list_len(tail(cty)))):
        return xal_t9c_match_pat_list(tail(pat), tail(cty), tvs, sol)
    else:
        return cons(None, None)

# Matches the arguments of a container pattern componentwise.
# local
def xal_t9c_match_pat_list(ps: Any, cs: Any, tvs: dict[str, Any], sol: dict[str, Any]) -> tuple[bool, Any]:
    if ((not pairp(ps)) and (not pairp(cs))):
        return cons(True, sol)
    elif ((not pairp(ps)) or (not pairp(cs))):
        return cons(None, None)
    else:
        r = xal_t9c_match_pat(head(ps), head(cs), tvs, sol)
        if (head(r) is None):
            return cons(None, None)
        else:
            return xal_t9c_match_pat_list(tail(ps), tail(cs), tvs, tail(r))

# The type-variable set of a parameterized impl's constraint list.
# local
def xal_t9c_pimpl_tvs(bs: list[Any], acc: dict[str, Any]) -> dict[str, Any]:
    if (bs is None):
        return acc
    else:
        return xal_t9c_pimpl_tvs(tail(bs), map_put(acc, head(head(bs)), tail(head(bs))))

# True for an `(impl ((a Ord)) (Trait pattern) ...)` block, whose first argument is a constraint list.
# local
def xal_t9c_param_impl_p(f: Any) -> bool:
    return (
        (
            (pairp(tail(f)) and (pairp(head(tail(f))) and pairp(head(head(tail(f))))))
            if al_truthy(xal_proper_list_p(f))
            else None
        )
        if al_eq(xal_t9c_kind(f), sym("impl"))
        else None
    )

# Collects and validates every parameterized impl of the program.
# local
def xal_t9c_collect_param_impls(forms: Any, traits: dict[str, Any], acc: list[Any]) -> XalRespair:
    if (not pairp(forms)):
        return cons(True, reverse(acc))
    elif al_truthy(xal_t9c_param_impl_p(head(forms))):
        return xal_let_ok(
            (pr(xal_t9c_parse_param_impl(head(forms), traits)))(),
            xal_t9c_collect_param_impls(tail(forms), traits, cons(pr, acc))
        )
    else:
        return xal_t9c_collect_param_impls(tail(forms), traits, acc)

# Structural membership of a type value in a demand list, compared by canonical key.
# local
def xal_t9c_ty_mem_p(cty: Any, xs: list[Any]) -> bool:
    if (xs is None):
        return None
    elif al_equal(xal_t9c_ty_key(head(xs)), xal_t9c_ty_key(cty)):
        return True
    else:
        return xal_t9c_ty_mem_p(cty, tail(xs))

# Adds one type value and every sub-component of it to the demand set a parameterized impl is
# monomorphized against: a program that reads an element back out of `(list (list i64))` demands the
# inner `(list i64)` too.
# local
def xal_t9c_add_demand(cty: Any, acc: list[Any]) -> list[Any]:
    if (cty is None):
        return acc
    else:
        acc1 = (acc if al_truthy(xal_t9c_ty_mem_p(cty, acc)) else cons(cty, acc))
        if (pairp(cty) and al_truthy(xal_proper_list_p(cty))):
            return xal_t9c_add_demand_list(tail(cty), acc1)
        else:
            return acc1

# Adds every component of a container type value to the demand set.
# local
def xal_t9c_add_demand_list(xs: Any, acc: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return acc
    else:
        return xal_t9c_add_demand_list(tail(xs), xal_t9c_add_demand(head(xs), acc))

# Walks the elements of a form for `xal-t9c-demand-walk`.
# local
def xal_t9c_demand_walk_list(xs: Any, mts: dict[str, bool], acc: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return acc
    else:
        return xal_t9c_demand_walk_list(tail(xs), mts, xal_t9c_demand_walk(head(xs), mts, acc))

# Walks a form collecting every sub-expression that reads as a modelled container type.
# local
def xal_t9c_demand_walk(e: Any, mts: dict[str, bool], acc: list[Any]) -> list[Any]:
    if (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return acc
    else:
        cty = xal_t9c_ty_of(e, {}, mts)
        if al_truthy(xal_t9c_container_ty_p(cty, mts)):
            return xal_t9c_add_demand(cty, acc)
        else:
            return xal_t9c_demand_walk_list(e, mts, acc)

# The demand set of the whole program: every modelled container type its forms mention, which is what
# drives on-demand monomorphization of the parameterized impls.
# local
def xal_t9c_demand_types(forms: Any, mts: dict[str, bool], acc: list[Any]) -> list[Any]:
    if (not pairp(forms)):
        return reverse(acc)
    else:
        return xal_t9c_demand_types(tail(forms), mts, xal_t9c_demand_walk(head(forms), mts, acc))

# Substitution mapping each solved impl type variable to the concrete type EXPRESSION it stands for.
# local
def xal_t9c_pimpl_sub(keys: list[str], sol: dict[str, Any], acc: dict[str, Any]) -> dict[str, Any]:
    if (keys is None):
        return acc
    else:
        return xal_t9c_pimpl_sub(tail(keys), sol, map_put(acc, head(keys), xal_t9c_ty_expr(sol.get(head(keys)))))

# Component check of `xal-t9c-check-elem-impls` over one type variable's trait bounds.
# local
def xal_t9c_check_elem_bounds(tr_list: list[str], ty: str, impls: dict[str, bool], what: str) -> XalRespair:
    if (tr_list is None):
        return cons(True, None)
    elif ((head(tr_list) + "/" + ty) in impls):
        return xal_t9c_check_elem_bounds(tail(tr_list), ty, impls, what)
    else:
        return cons(None, ("Trait error: " + what + " needs an impl of trait " + head(tr_list) + " for " + ty))

# True when every element impl a parameterized instance needs already exists. A container whose elements do
# not implement the bounds is not an instance of the impl at all, so it is skipped rather than generated.
# local
def xal_t9c_elem_impls_ok_p(bs: list[Any], sol: dict[str, Any], impls: dict[str, bool]) -> tuple[bool, Any]:
    if (bs is None):
        return cons(True, None)
    else:
        tv = head(head(bs))
        ty = xal_t9c_ty_key(sol.get(tv))
        if (head(xal_t9c_check_elem_bounds(tail(head(bs)), ty, impls, "")) is None):
            return cons(None, None)
        else:
            return xal_t9c_elem_impls_ok_p(tail(bs), sol, impls)

# Instantiates one parameterized impl at one demanded concrete type, producing an ordinary concrete
# `(impl (Trait <type>) member ...)` form the normal lowering then verifies with full kernel certificates.
# local
def xal_t9c_inst_param_impl(p: list[Any], cty: Any, sol: dict[str, Any]) -> XalRespair:
    tvs = xal_t9c_pimpl_tvs(al_at(p, 1), {})
    sub = xal_t9c_pimpl_sub(map_keys(tvs), sol, {})
    tvset = xal_t9c_tvset_of_keys(map_keys(tvs), {})
    return xal_let_ok(
        (members(xal_t9c_inst_members(al_at(p, 3), sub, tvset, None)))(),
        cons(True, cons(sym("impl"), cons([string_to_symbol(al_at(p, 0)), xal_t9c_ty_expr(cty)], members)))
    )

# Marks every impl type variable so one used in a value position fails closed during instantiation.
# local
def xal_t9c_tvset_of_keys(ks: list[str], acc: dict[str, Any]) -> dict[str, Any]:
    if (ks is None):
        return acc
    else:
        return xal_t9c_tvset_of_keys(tail(ks), map_put(acc, head(ks), True))

# Capture-avoiding instantiation of one parameterized impl member: the impl type variables are replaced
# inside TYPE annotations only, never in value binders or value references.
# local
def xal_t9c_inst_member(d: Any, sub: dict[str, Any], tvset: dict[str, Any]) -> XalRespair:
    if (not (pairp(d) and
        al_truthy(xal_proper_list_p(d)) and
        (xal_proper_list_len(d) >= 5) and
        al_eq(nth(3, d), sym("->")))):
        return cons(None, "Trait error: malformed member def in a parameterized impl")
    else:
        nps = xal_t9c_subst_binders(nth(2, d), sub, None)
        nret = xal_t9c_subst(nth(4, d), sub)
        return xal_let_ok(
            (tail(xal_t9c_inst_list(tail(tail(tail(tail(tail(d))))), sub, tvset, None)))(),
            cons(True, cons(head(d), cons(head(tail(d)), cons(nps, cons(sym("->"), cons(nret, tail))))))
        )

# Instantiates every member of a parameterized impl in source order.
# local
def xal_t9c_inst_members(ms: Any, sub: dict[str, Any], tvset: dict[str, Any], acc: list[Any]) -> XalRespair:
    if (not pairp(ms)):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (mr(xal_t9c_inst_member(head(ms), sub, tvset)))(),
            xal_t9c_inst_members(tail(ms), sub, tvset, cons(mr, acc))
        )

# Structural unifiability of two impl type patterns: a constraint type variable on either side unifies
# with anything, so `(list a)` and `(list b)` overlap and `(list a)` and `(pair a b)` do not.
# local
def xal_t9c_pats_unify_p(a: Any, b: Any, atvs: dict[str, Any], btvs: dict[str, Any]) -> bool:
    if (symbolp(a) and (not (a is None)) and (string_downcase(str(a)) in atvs)):
        return True
    elif (symbolp(b) and (not (b is None)) and (string_downcase(str(b)) in btvs)):
        return True
    elif (symbolp(a) and symbolp(b)):
        return al_equal(string_downcase(str(a)), string_downcase(str(b)))
    elif (pairp(a) and
        al_truthy(xal_proper_list_p(a)) and
        pairp(b) and
        al_truthy(xal_proper_list_p(b)) and
        al_num_eq(xal_proper_list_len(a), xal_proper_list_len(b))):
        return xal_t9c_pats_unify_list_p(a, b, atvs, btvs)
    else:
        return None

# Componentwise unifiability of two impl type patterns.
# local
def xal_t9c_pats_unify_list_p(as_: Any, bs: Any, atvs: dict[str, Any], btvs: dict[str, Any]) -> bool:
    if ((not pairp(as_)) and (not pairp(bs))):
        return True
    elif ((not pairp(as_)) or (not pairp(bs))):
        return None
    elif (not al_truthy(xal_t9c_pats_unify_p(head(as_), head(bs), atvs, btvs))):
        return None
    else:
        return xal_t9c_pats_unify_list_p(tail(as_), tail(bs), atvs, btvs)

# True when some parameterized impl of trait `tlow` has a pattern that unifies with `pat`.
# local
def xal_t9c_pimpl_covers_p(ps: list[Any], tlow: str, pat: Any, tvs: dict[str, Any]) -> bool:
    if (ps is None):
        return None
    elif (al_equal(al_at(head(ps), 0), tlow) and
        al_truthy(xal_t9c_pats_unify_p(pat, al_at(head(ps), 2), tvs, xal_t9c_pimpl_tvs(al_at(head(ps), 1), {})))):
        return True
    else:
        return xal_t9c_pimpl_covers_p(tail(ps), tlow, pat, tvs)

# Every supertrait of a parameterized impl's trait needs a parameterized impl of its own that covers the
# same shape, or the generated instance would call a supertrait method with no impl behind it.
# local
def xal_t9c_check_pimpl_supers(sups: list[str], ps: list[Any], p: list[Any], tvs: dict[str, Any]) -> XalRespair:
    if (sups is None):
        return cons(True, None)
    elif al_truthy(xal_t9c_pimpl_covers_p(ps, head(sups), al_at(p, 2), tvs)):
        return xal_t9c_check_pimpl_supers(tail(sups), ps, p, tvs)
    else:
        return cons(
            None,
            ("Trait error: " + al_at(p, 4) + " needs a parameterized impl of its supertrait " + head(sups) + " for the same type")
        )

# Rejects two parameterized impls of one trait whose patterns can both match a single concrete type.
# local
def xal_t9c_check_pimpl_overlap(rest: list[Any], p: list[Any], tvs: dict[str, Any]) -> XalRespair:
    if (rest is None):
        return cons(True, None)
    elif (al_equal(al_at(head(rest), 0), al_at(p, 0)) and
        al_truthy(xal_t9c_pats_unify_p(al_at(p, 2), al_at(head(rest), 2), tvs, xal_t9c_pimpl_tvs(al_at(head(rest), 1), {})))):
        return cons(
            None,
            ("Trait error: overlapping impls: " + al_at(p, 4) + " and " + al_at(head(rest), 4) + " both match one concrete type")
        )
    else:
        return xal_t9c_check_pimpl_overlap(tail(rest), p, tvs)

# Rejects a parameterized impl that also matches a concrete impl of the same trait already in the program.
# local
def xal_t9c_check_pimpl_concrete(cs: list[Any], p: list[Any], tvs: dict[str, Any]) -> XalRespair:
    if (cs is None):
        return cons(True, None)
    elif (al_equal(head(head(cs)), al_at(p, 0)) and
        al_truthy(head(xal_t9c_match_pat(al_at(p, 2), tail(head(cs)), tvs, {})))):
        return cons(
            None,
            ("Trait error: overlapping impls: " + al_at(p, 4) + " also matches the concrete impl of " + al_at(p, 0) + " for " + xal_t9c_ty_key(tail(head(cs))))
        )
    else:
        return xal_t9c_check_pimpl_concrete(tail(cs), p, tvs)

# Validates one parameterized impl on its DEFINITION, whether or not the program ever demands an instance:
# its members are checked against the trait signature at the pattern type (shape, purity, duplicates,
# unknown and missing methods), its supertraits must be covered, and it may not overlap another impl.
# local
def xal_t9c_validate_pimpl(p: list[Any], rest: list[Any], all: list[Any], cs: list[Any], traits: dict[str, Any]) -> XalRespair:
    tlow = al_at(p, 0)
    tvs = xal_t9c_pimpl_tvs(al_at(p, 1), {})
    trec = traits.get(tlow)
    pkey = xal_t9c_ty_key_pat(al_at(p, 2))
    return xal_let_ok(
        (_o(xal_t9c_check_pimpl_overlap(rest, p, tvs)))(
            _c(xal_t9c_check_pimpl_concrete(cs, p, tvs)),
            sups(xal_t9c_supers_of(tlow, traits)),
            _s(xal_t9c_check_pimpl_supers(sups, all, p, tvs)),
            lr(xal_t9c_lower_members(al_at(p, 3), trec, tlow, pkey, al_at(p, 2), al_at(p, 4), {}, None))
        ),
        xal_let_ok(
            (_d(xal_t9c_add_defaults(al_at(trec, 2), trec, tlow, pkey, al_at(p, 2), al_at(p, 4), tail(lr), None)))(),
            cons(True, None)
        )
    )

# Canonical rendering of an impl type PATTERN, used only in messages and as a placeholder impl key.
# local
def xal_t9c_ty_key_pat(pat: Any) -> str:
    if (symbolp(pat) and (not (pat is None))):
        return string_downcase(str(pat))
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat))):
        return ("(" + xal_join(xal_t9c_ty_key_pat_list(pat, None), " ") + ")")
    else:
        return ""

# Renders every component of an impl type pattern.
# local
def xal_t9c_ty_key_pat_list(xs: Any, acc: list[str]) -> list[str]:
    if (not pairp(xs)):
        return reverse(acc)
    else:
        return xal_t9c_ty_key_pat_list(tail(xs), cons(xal_t9c_ty_key_pat(head(xs)), acc))

# Validates every parameterized impl of the program in source order.
# local
def xal_t9c_validate_pimpls(ps: list[Any], all: list[Any], cs: list[Any], traits: dict[str, Any]) -> XalRespair:
    if (ps is None):
        return cons(True, None)
    else:
        return xal_let_ok(
            (_r(xal_t9c_validate_pimpl(head(ps), tail(ps), all, cs, traits)))(),
            xal_t9c_validate_pimpls(tail(ps), all, cs, traits)
        )

# The `(trait . type-value)` pairs of the program's concrete impls at CONTAINER types, which a
# parameterized impl may not overlap.
# local
def xal_t9c_concrete_ctys(forms: Any, mts: dict[str, bool], acc: list[Any]) -> list[Any]:
    if (not pairp(forms)):
        return reverse(acc)
    else:
        f = head(forms)
        if ((not al_eq(xal_t9c_kind(f), sym("impl"))) or al_truthy(xal_t9c_param_impl_p(f))):
            return xal_t9c_concrete_ctys(tail(forms), mts, acc)
        else:
            hdr = (head(tail(f)) if (al_truthy(xal_proper_list_p(f)) and pairp(tail(f))) else None)
            return xal_t9c_concrete_ctys(tail(forms), mts, (
                cons(cons(string_downcase(str(head(hdr))), xal_t9c_ty_of(nth(1, hdr), {}, mts)), acc)
                if (pairp(hdr) and
                    al_truthy(xal_proper_list_p(hdr)) and
                    al_num_eq(xal_proper_list_len(hdr), 2) and
                    symbolp(head(hdr)) and
                    (not (head(hdr) is None)) and
                    pairp(nth(1, hdr)))
                else acc
            ))

# Tries every parameterized impl against one demanded type: a match that is not implemented yet becomes a
# monomorphized instance, while a match on a type that already has an impl of that trait is an overlap.
# local
def xal_t9c_gen_for_ty(ps: list[Any], cty: Any, impls: dict[str, bool], mts: dict[str, bool], news: list[Any]) -> XalRespair:
    if (ps is None):
        return cons(True, cons(news, impls))
    else:
        p = head(ps)
        tvs = xal_t9c_pimpl_tvs(al_at(p, 1), {})
        m = xal_t9c_match_pat(al_at(p, 2), cty, tvs, {})
        if (head(m) is None):
            return xal_t9c_gen_for_ty(tail(ps), cty, impls, mts, news)
        else:
            key = (al_at(p, 0) + "/" + xal_t9c_ty_key(cty))
            what = ("impl (" + al_at(p, 0) + " " + xal_t9c_ty_key(cty) + ")")
            if (key in impls):
                return cons(None, ("Trait error: overlapping impls: " + what + " is already implemented by another impl"))
            elif (xal_t9c_ty_depth(cty) > 16):
                return cons(None, ("Trait error: " + what + " exceeds the parameterized impl recursion depth cap of 16"))
            elif (not al_truthy(xal_t9c_container_ty_p(cty, mts))):
                return cons(None, ("Trait error: unmodeled trait type " + xal_t9c_ty_key(cty)))
            elif (not al_truthy(head(xal_t9c_elem_impls_ok_p(al_at(p, 1), tail(m), impls)))):
                return xal_t9c_gen_for_ty(tail(ps), cty, impls, mts, news)
            else:
                return xal_let_ok(
                    (inst(xal_t9c_inst_param_impl(p, cty, tail(m))))(),
                    xal_t9c_gen_for_ty(tail(ps), cty, map_put(impls, key, True), mts, cons(inst, news))
                )

# Monomorphizes the program's parameterized impls against its demanded types, shallowest type first so an
# element instance always exists before the container instance that needs it, under a 64-instance budget.
# local
def xal_t9c_gen_param_impls(work: list[Any], ps: list[Any], impls: dict[str, bool], mts: dict[str, bool], n: int, acc: list[Any]) -> XalRespair:
    if (work is None):
        return cons(True, reverse(acc))
    elif (n > 64):
        return cons(None, "Trait error: too many monomorphized parameterized impl instances (cap 64)")
    else:
        return xal_let_ok(
            (r(xal_t9c_gen_for_ty(ps, head(work), impls, mts, None)))(),
            xal_t9c_gen_param_impls(tail(work), ps, tail(r), mts, al_wrap((n + xal_proper_list_len(head(r)))), xal_rev_append(head(r), acc))
        )

# Orders a demand set shallowest type first, the order parameterized monomorphization needs, and fails
# closed when a demanded type nests deeper than the recursion cap of 16.
# local
def xal_t9c_sort_demands(xs: list[Any], d: int, acc: list[Any]) -> XalRespair:
    deep = xal_t9c_too_deep(xs)
    if (not (deep is None)):
        return cons(
            None,
            ("Trait error: type " + deep + " exceeds the parameterized impl recursion depth cap of 16")
        )
    else:
        return cons(True, xal_t9c_sort_loop(xs, 0, None))

# Reports the first demanded type nested deeper than the cap of 16.
# local
def xal_t9c_too_deep(xs: list[Any]) -> str | None:
    if (xs is None):
        return None
    elif (xal_t9c_ty_depth(head(xs)) > 16):
        return xal_t9c_ty_key(head(xs))
    else:
        return xal_t9c_too_deep(tail(xs))

# Bucket pass of `xal-t9c-sort-demands`, collecting one nesting depth at a time.
# local
def xal_t9c_sort_loop(xs: list[Any], d: int, acc: list[Any]) -> list[Any]:
    if (d > 16):
        return reverse(acc)
    else:
        return xal_t9c_sort_loop(xs, al_wrap((d + 1)), xal_t9c_take_depth(xs, d, acc))

# Collects every demanded type of exactly one nesting depth.
# local
def xal_t9c_take_depth(xs: list[Any], d: int, acc: list[Any]) -> list[Any]:
    if (xs is None):
        return acc
    elif al_num_eq(xal_t9c_ty_depth(head(xs)), d):
        return xal_t9c_take_depth(tail(xs), d, cons(head(xs), acc))
    else:
        return xal_t9c_take_depth(tail(xs), d, acc)

# The `(trait . type-key)` pairs of the generated concrete instances, for the supertrait obligation check.
# local
def xal_t9c_inst_pairs(forms: list[Any], mts: dict[str, bool], acc: list[Any]) -> list[Any]:
    if (forms is None):
        return reverse(acc)
    else:
        hdr = head(tail(head(forms)))
        return xal_t9c_inst_pairs(tail(forms), mts, cons(
            cons(string_downcase(str(head(hdr))), xal_t9c_ty_key(xal_t9c_ty_of(nth(1, hdr), {}, mts))),
            acc
        ))

# Seeds the impl table with every plain `(impl (Trait Ty) ...)` key, so overlap and element-impl checks see
# the impls the program writes by hand.
# local
def xal_t9c_seed_impls(pairs: list[Any], acc: dict[str, bool]) -> dict[str, bool]:
    if (pairs is None):
        return acc
    else:
        return xal_t9c_seed_impls(tail(pairs), map_put(acc, (head(head(pairs)) + "/" + tail(head(pairs))), True))

# Solves a constrained generic's type variables by matching declared parameter types against argument types,
# accepting caller type variables in `caller-tvs` when pre-checking a generic body.
# local
def xal_t9c_solve(ps: Any, tys: list[Any], tvset: dict[str, Any], caller_tvs: dict[str, Any], mts: dict[str, bool], sol: dict[str, str]) -> XalRespair:
    if ((not pairp(ps)) or (tys is None)):
        return cons(True, sol)
    else:
        p = head(ps)
        pty = (
            nth(1, p)
            if (pairp(p) and
                al_truthy(xal_proper_list_p(p)) and
                al_truthy((lambda n: (al_bool(al_num_eq(n, 2)) or al_bool(al_num_eq(n, 3))))(xal_proper_list_len(p))))
            else None
        )
        low = (string_downcase(str(pty)) if (symbolp(pty) and (not (pty is None))) else "")
        if (low in tvset):
            aty = head(tys)
            if (not (stringp(aty) and (al_truthy(xal_t9c_concrete_ty_p(aty, mts)) or (aty in caller_tvs)))):
                return cons(
                    None,
                    ("Trait error: cannot infer a concrete type for type variable " + low + " at a constrained generic call")
                )
            elif ((low in sol) and (not al_equal(sol.get(low), aty))):
                return cons(
                    None,
                    ("Trait error: inconsistent bindings for type variable " + low + " at a constrained generic call")
                )
            else:
                return xal_t9c_solve(tail(ps), tail(tys), tvset, caller_tvs, mts, map_put(sol, low, aty))
        else:
            if ((head(tys) is None) and al_truthy(xal_t9c_ty_mentions_tv_p(pty, tvset))):
                return cons(None, "Trait error: cannot infer the type of an argument at a constrained generic call")
            else:
                return xal_let_ok(
                    (nsol(xal_t9c_unify_ty(pty, head(tys), tvset, sol)))(),
                    xal_t9c_solve(tail(ps), tail(tys), tvset, caller_tvs, mts, nsol)
                )

# True when a declared parameter type mentions one of the callee type variables in `tvset`.
# local
def xal_t9c_ty_mentions_tv_p(ty: Any, tvset: dict[str, Any]) -> bool:
    if (symbolp(ty) and (not (ty is None))):
        return al_bool((string_downcase(str(ty)) in tvset))
    elif pairp(ty):
        return al_or(
            xal_t9c_ty_mentions_tv_p(head(ty), tvset),
            lambda: xal_t9c_ty_mentions_tv_p(tail(ty), tvset)
        )
    else:
        return None

# Binds a callee type variable by matching one declared parameter type against one inferred argument type.
# An unknown argument type binds nothing, while a known one must match the declared shape wherever the declared type
# mentions a variable: a second argument that disagrees with a binding already made, a compound argument type (a
# list read at an element position, say) at a bare variable, and a known argument no structural rule below matches
# (another container, a bare value at `(map K a)`, an unmodelled head such as `tuple`) all fail the call closed
# rather than leave the variable to another argument. A declared `list`/`vec`/`pair` also accepts the literal types
# `("list-lit" T)`/`("vec-lit" T)`/`("pair-lit" A B)`, and an optional `(? T)` takes `(? T)`, a bare value of T (the
# compiler binds T from it) or nil, exactly as the compiler's own unifier does.
# local
def xal_t9c_unify_ty(pty: Any, aty: Any, tvset: dict[str, Any], sol: dict[str, str]) -> XalRespair:
    if (aty is None):
        return cons(True, sol)
    elif (symbolp(pty) and (not (pty is None)) and (string_downcase(str(pty)) in tvset)):
        low = string_downcase(str(pty))
        if (not stringp(aty)):
            return cons(
                None,
                ("Trait error: type variable " + low + " is bound to a compound type at a constrained generic call")
            )
        elif ((low in sol) and (not al_equal(sol.get(low), aty))):
            return cons(
                None,
                ("Trait error: inconsistent bindings for type variable " + low + " at a constrained generic call")
            )
        elif (low in sol):
            return cons(True, sol)
        else:
            return cons(True, map_put(sol, low, aty))
    elif symbolp(pty):
        return cons(True, sol)
    elif (not (pairp(pty) and
        al_truthy(xal_proper_list_p(pty)) and
        symbolp(head(pty)) and
        (not (head(pty) is None)))):
        if al_truthy(xal_t9c_ty_mentions_tv_p(pty, tvset)):
            return cons(
                None,
                "Trait error: an argument does not have the declared shape of its type variables at a constrained generic call"
            )
        else:
            return cons(True, sol)
    else:
        h = string_downcase(str(head(pty)))
        n = xal_proper_list_len(pty)
        ah = xal_t9c_cty_head(aty)
        if (al_num_eq(n, 2) and al_equal(h, "list") and (al_equal(ah, "list") or al_equal(ah, "list-lit"))):
            return xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)
        elif (al_num_eq(n, 2) and al_equal(h, "pvec") and al_equal(ah, "pvec")):
            return xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)
        elif ((al_num_eq(n, 2) or (al_num_eq(n, 3) and numberp(nth(2, pty)))) and
            al_equal(h, "vec") and
            (al_equal(ah, "vec") or al_equal(ah, "vec-lit"))):
            return xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)
        elif (al_num_eq(n, 3) and al_equal(h, "pair") and (al_equal(ah, "pair") or al_equal(ah, "pair-lit"))):
            return xal_let_ok(
                (s1(xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)))(),
                xal_t9c_unify_ty(nth(2, pty), nth(2, aty), tvset, s1)
            )
        elif (al_num_eq(n, 2) and al_equal(h, "?") and al_equal(ah, "?")):
            return xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)
        elif (al_num_eq(n, 2) and al_equal(h, "?") and stringp(aty)):
            return xal_t9c_unify_ty(nth(1, pty), aty, tvset, sol)
        elif (al_num_eq(n, 2) and al_equal(h, "?") and al_equal(ah, "list-lit") and (tail(aty) is None)):
            return cons(True, sol)
        elif (al_num_eq(n, 3) and al_equal(h, "map") and al_equal(ah, "map")):
            return xal_let_ok(
                (s1(xal_t9c_unify_ty(nth(1, pty), nth(1, aty), tvset, sol)))(),
                xal_t9c_unify_ty(nth(2, pty), nth(2, aty), tvset, s1)
            )
        elif al_truthy(xal_t9c_ty_mentions_tv_p(pty, tvset)):
            return cons(
                None,
                ("Trait error: an argument does not have the declared " + h + " shape of its type variables at a constrained generic call")
            )
        else:
            return cons(True, sol)

# Checks every constrained type variable was solved to a type implementing all its traits, accumulating suffix chunks in O(N).
# local
def xal_t9c_inst_suffix_loop(cs: list[Any], sol: dict[str, str], impls: dict[str, bool], acc) -> XalRespair:
    if (cs is None):
        return cons(True, bytes_concat(reverse(acc)))
    else:
        tv = string_downcase(str(head(head(cs))))
        tr_list = tail(head(cs))
        ty = al_map_get_or(sol, tv, None)
        if (ty is None):
            return cons(None, ("Trait error: unsolved type variable " + tv + " at a constrained generic call"))
        elif (not al_truthy(xal_t9c_has_all_impls_p(tr_list, ty, impls))):
            return cons(None, ("Trait error: missing impl: " + ty + " does not implement trait " + head(tr_list)))
        else:
            return xal_t9c_inst_suffix_loop(tail(cs), sol, impls, cons(xal_t9c_zenc(ty), cons("_", acc)))

# Checks every constrained type variable was solved to a type implementing all its traits, building the name suffix.
# local
def xal_t9c_inst_suffix(cs: list[Any], sol: dict[str, str], impls: dict[str, bool], acc: str) -> XalRespair:
    return xal_let_ok((sfx(xal_t9c_inst_suffix_loop(cs, sol, impls, None)))(), cons(True, (acc + sfx)))

# Verifies that each callee constraint solved in `'check` mode is satisfied by either the caller's trait bounds
# (for a caller type variable) or declared impls (for a concrete type).
# local
def xal_t9c_check_sol(cs: list[Any], sol: dict[str, str], caller_tvs: dict[str, Any], impls: dict[str, bool], hn: str) -> XalRespair:
    if (cs is None):
        return cons(True, True)
    else:
        tv = string_downcase(str(head(head(cs))))
        tr_list = tail(head(cs))
        ty = al_map_get_or(sol, tv, None)
        if (ty is None):
            return cons(None, ("Trait error: unsolved type variable " + tv + " calling " + hn))
        elif (ty in caller_tvs):
            if (not al_truthy(xal_t9c_bounds_subset_p(tr_list, caller_tvs.get(ty)))):
                return cons(
                    None,
                    ("Trait error: unconstrained call to generic " + hn + ": type variable " + ty + " does not satisfy all required trait bounds")
                )
            else:
                return xal_t9c_check_sol(tail(cs), sol, caller_tvs, impls, hn)
        elif (not al_truthy(xal_t9c_has_all_impls_p(tr_list, ty, impls))):
            return cons(None, ("Trait error: missing impl: " + ty + " does not satisfy bounds of " + hn))
        else:
            return xal_t9c_check_sol(tail(cs), sol, caller_tvs, impls, hn)

# Validates a call to a constrained generic during pre-substitution checking of another constrained generic body.
# local
def xal_t9c_check_gen_call(e: Any, hn: str, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    g = (al_at(ctx, 3)).get(hn)
    nargs = xal_proper_list_len(tail(e))
    want = xal_proper_list_len(al_at(g, 4))
    if (not al_num_eq(nargs, want)):
        return cons(
            None,
            ("Trait error: arity mismatch: constrained generic " + hn + " expects " + str(want) + " arguments but got " + str(nargs))
        )
    else:
        return xal_let_ok(
            (ar(xal_t9c_rw_args(tail(e), env, ctx, None, None)))(),
            (
                lambda tvset:
                    xal_let_ok(
                        (sol(xal_t9c_solve(al_at(g, 4), al_at(ar, 1), tvset, al_at(ctx, 5), al_at(ctx, 7), {})))(
                            _ck(xal_t9c_check_sol(al_at(g, 2), sol, al_at(ctx, 5), al_at(ctx, 2), hn)),
                            _nv(xal_t9c_check_gen_nonvar(al_at(g, 4), al_at(ar, 1), tvset, ctx, hn))
                        ),
                        (
                            lambda sig:
                                (
                                    lambda raw_rt:
                                        (
                                            lambda rt_base:
                                                (
                                                    lambda rt:
                                                        cons(True, [cons(head(e), al_at(ar, 0)), rt])
                                                )((sol.get(string_downcase(str(rt_base))) if (symbolp(rt_base) and (not (rt_base is None)) and (string_downcase(str(rt_base)) in sol)) else xal_t9c_ty_of(
                                                        xal_t9c_subst(rt_base, xal_t9c_sol_sub(al_at(g, 2), sol, {})),
                                                        al_at(ctx, 5),
                                                        al_at(ctx, 7)
                                                    )))
                                        )((
                                                head(raw_rt)
                                                if (pairp(raw_rt) and
                                                    al_truthy(xal_proper_list_p(raw_rt)) and
                                                    al_num_eq(xal_proper_list_len(raw_rt), 2) and
                                                    symbolp(head(raw_rt)) and
                                                    pairp(head(tail(raw_rt))))
                                                else raw_rt
                                            ))
                                )((head(tail(sig)) if (pairp(sig) and al_eq(head(sig), sym("->")) and pairp(tail(sig))) else None))
                        )(al_at(g, 5))
                    )
            )(xal_t9c_tvset(al_at(g, 2), {}))
        )

# Substitution carrying each solved callee type variable to the concrete or caller type it was solved at.
# local
def xal_t9c_sol_sub(cs: list[Any], sol: dict[str, str], acc: dict[str, Any]) -> dict[str, Any]:
    if (cs is None):
        return acc
    else:
        tv = string_downcase(str(head(head(cs))))
        return xal_t9c_sol_sub(tail(cs), sol, (map_put(acc, tv, string_to_symbol(sol.get(tv))) if (tv in sol) else acc))

# Resolves a constrained generic call to its monomorphic instance after solving every type variable.
# local
def xal_t9c_rw_gen_call(e: Any, hn: str, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    g = (al_at(ctx, 3)).get(hn)
    nargs = xal_proper_list_len(tail(e))
    want = xal_proper_list_len(al_at(g, 4))
    if (not al_num_eq(nargs, want)):
        return cons(
            None,
            ("Trait error: arity mismatch: constrained generic " + hn + " expects " + str(want) + " arguments but got " + str(nargs))
        )
    else:
        return xal_let_ok(
            (ar(xal_t9c_rw_args(tail(e), env, ctx, None, None)))(),
            (
                lambda tvset:
                    xal_let_ok(
                        (sol(xal_t9c_solve(al_at(g, 4), al_at(ar, 1), tvset, {}, al_at(ctx, 7), {})))(),
                        xal_let_ok(
                            (sfx(xal_t9c_inst_suffix(al_at(g, 2), sol, al_at(ctx, 2), "")))(),
                            (
                                lambda nm:
                                    (
                                        lambda rt:
                                            cons(True, [cons(nm, al_at(ar, 0)), rt])
                                    )(al_map_get_or(al_at(ctx, 4), string_downcase((str(al_at(g, 1)) + "__xat" + sfx)), None))
                            )(string_to_symbol((str(al_at(g, 1)) + "__xat" + sfx)))
                        )
                    )
            )(xal_t9c_tvset(al_at(g, 2), {}))
        )

# Dispatches one symbol-headed form to its binder-aware rewriter, its trait or generic call resolver,
# or the ordinary call path.
# local
def xal_t9c_rw_form(e: Any, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    hn = xal_t9c_head(e)
    if (al_equal(hn, "quote") or al_equal(hn, "quasiquote") or al_equal(hn, "__xa_vec_lit")):
        return cons(True, [e, None])
    elif (al_equal(hn, "let") or al_equal(hn, "par-let")):
        return xal_t9c_rw_let(e, env, ctx, None)
    elif al_equal(hn, "let*"):
        return xal_t9c_rw_let(e, env, ctx, True)
    elif al_equal(hn, "lambda"):
        return xal_t9c_rw_lambda(e, env, ctx)
    elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
        return xal_t9c_rw_bind(e, env, ctx)
    elif al_equal(hn, "match"):
        return xal_t9c_rw_match(e, env, ctx)
    elif al_equal(hn, "case"):
        return xal_t9c_rw_case(e, env, ctx)
    elif al_equal(hn, "cond"):
        return xal_t9c_rw_cond(e, env, ctx)
    elif (hn in al_at(ctx, 0)):
        return xal_t9c_rw_trait_call(e, hn, env, ctx)
    elif ((hn in al_at(ctx, 3)) and al_eq(al_at(ctx, 6), sym("rw"))):
        return xal_t9c_rw_gen_call(e, hn, env, ctx)
    elif ((hn in al_at(ctx, 3)) and al_eq(al_at(ctx, 6), sym("check"))):
        return xal_t9c_check_gen_call(e, hn, env, ctx)
    else:
        return xal_t9c_rw_plain(e, hn, env, ctx)

# True for an exact integer literal outside the signed 64-bit range: its only source type is the
# arbitrary-precision `int`, never `i64`, so a trait call on it must dispatch to the `int` impl.
# local
def xal_t9c_bigint_lit_p(v: Any) -> bool:
    return (
        (
            (al_bool((v > xal_i64_max_val())) or al_bool((v < xal_i64_min_val())))
            if al_truthy(xal_is_int_str(str(v)))
            else None
        )
        if numberp(v)
        else None
    )

# Rewrites one expression, returning the rewritten form and its inferred static type (nil when unknown).
# local
def xal_t9c_rw(e: Any, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    if (e is None):
        return cons(True, [e, ["list-lit"]])
    elif al_eq(e, True):
        return cons(True, [e, "bool"])
    elif numberp(e):
        return cons(
            True,
            [
                e,
                ("int" if al_truthy(xal_t9c_bigint_lit_p(e)) else ("i64" if al_truthy(xal_is_int_str(str(e))) else None))
            ]
        )
    elif stringp(e):
        return cons(True, [e, "str"])
    elif symbolp(e):
        return cons(True, [e, al_map_get_or(env, string_downcase(str(e)), None)])
    elif (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return cons(True, [e, None])
    else:
        return xal_t9c_rw_form(e, env, ctx)

# Records each top-level def's concrete return type so calls to it can be typed during call resolution.
# local
def xal_t9c_defret(forms: Any, mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        hn = xal_t9c_head(f)
        if (not (al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun") or
            al_equal(hn, "defun-local"))):
            return xal_t9c_defret(tail(forms), mts, acc)
        else:
            hdr = (head(tail(f)) if pairp(tail(f)) else None)
            nm = (hdr if (symbolp(hdr) and (not (hdr is None))) else (head(hdr) if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))) else None))
            ret = (
                xal_t9c_ty_of(nth(4, f), {}, mts)
                if (al_truthy(xal_proper_list_p(f)) and
                    (xal_proper_list_len(f) >= 5) and
                    al_eq(nth(3, f), sym("->")) and
                    symbolp(hdr))
                else None
            )
            if ((nm is None) or (ret is None)):
                return xal_t9c_defret(tail(forms), mts, acc)
            else:
                return xal_t9c_defret(tail(forms), mts, map_put(acc, string_downcase(str(nm)), ret))

# Rewrites contract and body forms of one def, binding `result` to `ret-ty` inside `ensures` clauses only.
# local
def xal_t9c_rw_def_body(xs: Any, env: dict[str, Any], ctx: list[Any], ret_ty: Any, acc: list[Any]) -> XalRespair:
    if (xs is None):
        return cons(True, reverse(acc))
    elif (not pairp(xs)):
        return cons(True, xal_rev_append(acc, xs))
    else:
        e = head(xs)
        is_ens = al_equal(xal_t9c_head(e), "ensures")
        eenv = (map_put(env, "result", ret_ty) if ((not (ret_ty is None)) and al_truthy(is_ens)) else env)
        ectx = (xal_t9c_drop_guarded([sym("result")], ctx) if al_truthy(is_ens) else ctx)
        return xal_let_ok(
            (r(xal_t9c_rw(e, eenv, ectx)))(),
            xal_t9c_rw_def_body(tail(xs), env, ctx, ret_ty, cons(al_at(r, 0), acc))
        )

# Resolves trait/generic calls inside inline-refined `(name ty pred)` parameter predicates.
# local
def xal_t9c_rw_params(ps: Any, env: dict[str, Any], ctx: list[Any], acc: list[Any]) -> XalRespair:
    if (not pairp(ps)):
        return cons(True, xal_rev_append(acc, ps))
    else:
        p = head(ps)
        if (pairp(p) and
            al_truthy(xal_proper_list_p(p)) and
            al_num_eq(xal_proper_list_len(p), 3) and
            symbolp(head(p))):
            return xal_let_ok(
                (r(xal_t9c_rw(nth(2, p), env, ctx)))(),
                xal_t9c_rw_params(tail(ps), env, ctx, cons([head(p), nth(1, p), al_at(r, 0)], acc))
            )
        else:
            return xal_t9c_rw_params(tail(ps), env, ctx, cons(p, acc))

# Removes one name from the modelled-type set, used to mask a definition's own type parameters.
# local
def xal_t9c_mask_mts(names: Any, mts: dict[str, bool]) -> dict[str, bool]:
    if (not pairp(names)):
        return mts
    elif (symbolp(head(names)) and (not (head(names) is None)) and (not al_eq(head(names), True))):
        return xal_t9c_mask_mts(tail(names), map_del(mts, string_downcase(str(head(names)))))
    elif (pairp(head(names)) and symbolp(head(head(names))) and (not (head(head(names)) is None))):
        return xal_t9c_mask_mts(tail(names), map_del(mts, string_downcase(str(head(head(names))))))
    else:
        return xal_t9c_mask_mts(tail(names), mts)

# Context of one definition: its own header type parameters shadow the declared types of the same name, so
# a type variable is never read as a struct or data type the program happens to declare.
# local
def xal_t9c_mask_ctx(ctx: list[Any], hdr: Any) -> list[Any]:
    if (not (pairp(hdr) and al_truthy(xal_proper_list_p(hdr)) and pairp(tail(hdr)))):
        return ctx
    else:
        return [
            al_at(ctx, 0),
            al_at(ctx, 1),
            al_at(ctx, 2),
            al_at(ctx, 3),
            al_at(ctx, 4),
            al_at(ctx, 5),
            al_at(ctx, 6),
            xal_t9c_mask_mts(tail(hdr), al_at(ctx, 7)),
            al_at(ctx, 8),
            al_at(ctx, 9),
            al_at(ctx, 10),
            al_at(ctx, 11)
        ]

# Resolves every trait and constrained generic call in one def's parameters, return refinement, contracts and body.
# local
def xal_t9c_resolve_def(f: Any, ctx: list[Any]) -> XalRespair:
    if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 4))):
        return cons(True, f)
    else:
        rest = tail(tail(tail(f)))
        hasr = (pairp(rest) and (al_eq(head(rest), sym("->")) and pairp(tail(rest))))
        sp1 = xal_t9c_split_at(rest, (2 if al_truthy(hasr) else 0), None)
        sp2 = xal_t9c_split_at(
            tail(sp1),
            (1 if (pairp(tail(sp1)) and al_truthy(xal_t9c_eff_spec_p(head(tail(sp1))))) else 0),
            None
        )
        raw_rt = (head(tail(rest)) if al_truthy(hasr) else None)
        dctx = xal_t9c_mask_ctx(ctx, head(tail(f)))
        ret_ty = (xal_t9c_ty_of(raw_rt, al_at(dctx, 5), al_at(dctx, 7)) if al_truthy(hasr) else None)
        is_ref = (
            (
                (
                    (
                        al_bool(al_num_eq(xal_proper_list_len(raw_rt), 2)) and
                        (symbolp(head(raw_rt)) and (pairp(head(tail(raw_rt))) and al_bool((not (ret_ty is None)))))
                    )
                    if al_truthy(xal_proper_list_p(raw_rt))
                    else None
                )
                if pairp(raw_rt)
                else None
            )
            if al_truthy(hasr)
            else None
        )
        env = xal_t9c_param_env(nth(2, f), al_at(dctx, 5), al_at(dctx, 7), {})
        gp = (
            xal_t9c_guarded_params(nth(2, f), al_at(dctx, 5), al_at(dctx, 7), {})
            if (al_truthy(al_at(dctx, 11)) and symbolp(head(tail(f))))
            else {}
        )
        bctx = (dctx if al_num_eq(al_len(gp), 0) else xal_t9c_with_guarded(dctx, gp))
        return xal_let_ok(
            (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(nth(2, f), None), dctx)))(
                ps2(xal_t9c_rw_params(nth(2, f), env, dctx, None)),
                sp1b(
                    (
                        xal_let_ok(
                            (pr(xal_t9c_rw(head(tail(raw_rt)), map_put(env, "result", ret_ty), xal_t9c_drop_guarded([sym("result")], bctx))))(),
                            cons(True, [sym("->"), [head(raw_rt), al_at(pr, 0)]])
                        )
                        if al_truthy(is_ref)
                        else cons(True, head(sp1))
                    )
                ),
                body(xal_t9c_rw_def_body(tail(sp2), env, bctx, ret_ty, None))
            ),
            cons(
                True,
                cons(
                    head(f),
                    cons(head(tail(f)), cons(ps2, xal_append_fast(sp1b, xal_append_fast(head(sp2), body))))
                )
            )
        )

# Resolves trait and constrained generic calls on both sides of a law; its quantified variables stay untyped.
# local
def xal_t9c_resolve_law(f: Any, ctx: list[Any]) -> XalRespair:
    if (not (al_truthy(xal_proper_list_p(f)) and al_num_eq(xal_proper_list_len(f), 5))):
        return cons(True, f)
    else:
        env = xal_t9c_clear_pat([nth(2, f)], {})
        return xal_let_ok(
            (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(nth(2, f), None), ctx)))(
                l(xal_t9c_rw(nth(3, f), env, ctx)),
                r(xal_t9c_rw(nth(4, f), env, ctx))
            ),
            cons(True, [head(f), nth(1, f), nth(2, f), al_at(l, 0), al_at(r, 0)])
        )

# Walks the lowered program resolving calls in every def and law, leaving all other forms untouched.
# local
def xal_t9c_resolve_forms(forms: Any, ctx: list[Any], acc: list[Any]) -> XalRespair:
    if (forms is None):
        return cons(True, reverse(acc))
    elif (not pairp(forms)):
        return cons(True, xal_rev_append(acc, forms))
    else:
        hn = xal_t9c_head(head(forms))
        if (al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun") or
            al_equal(hn, "defun-local")):
            return xal_let_ok(
                (d(xal_t9c_resolve_def(head(forms), ctx)))(),
                xal_t9c_resolve_forms(tail(forms), ctx, cons(d, acc))
            )
        elif al_equal(hn, "law"):
            return xal_let_ok(
                (d(xal_t9c_resolve_law(head(forms), ctx)))(),
                xal_t9c_resolve_forms(tail(forms), ctx, cons(d, acc))
            )
        else:
            return xal_t9c_resolve_forms(tail(forms), ctx, cons(head(forms), acc))

# Pre-substitution check of one generic body: every trait method call and nested constrained-generic call on a
# type variable is checked against that variable's declared trait bounds, and parameter shadowing is refused.
# local
def xal_t9c_check_generic(g: list[Any], ctx: list[Any]) -> XalRespair:
    tvmap = xal_t9c_tvset(al_at(g, 2), {})
    cctx = [
        al_at(ctx, 0),
        al_at(ctx, 1),
        al_at(ctx, 2),
        al_at(ctx, 3),
        al_at(ctx, 4),
        tvmap,
        sym("check"),
        al_at(ctx, 7),
        al_at(ctx, 8),
        al_at(ctx, 9),
        {},
        None
    ]
    env = xal_t9c_param_env(al_at(g, 4), tvmap, al_at(ctx, 7), {})
    sig = al_at(g, 5)
    ret_ty = (
        xal_t9c_ty_of(head(tail(sig)), tvmap, al_at(ctx, 7))
        if (pairp(sig) and al_eq(head(sig), sym("->")) and pairp(tail(sig)))
        else None
    )
    return xal_let_ok(
        (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(al_at(g, 4), None), cctx)))(
            _rp(xal_t9c_rw_params(al_at(g, 4), env, cctx, None)),
            _rw(xal_t9c_check_generic_raw(g, tvmap, cctx)),
            _r(xal_t9c_rw_def_body(al_at(g, 6), env, cctx, ret_ty, None))
        ),
        cons(True, True)
    )

# Runs the pre-substitution constraint check over every constrained generic in the program.
# local
def xal_t9c_check_generics(gs: list[Any], ctx: list[Any]) -> XalRespair:
    if (gs is None):
        return cons(True, True)
    else:
        return xal_let_ok((_r(xal_t9c_check_generic(head(gs), ctx)))(), xal_t9c_check_generics(tail(gs), ctx))

# Second T9C pass: lowers every impl and parses every constrained generic, in source order.
# local
def xal_t9c_collect_defs(forms: Any, traits: dict[str, Any], impls: dict[str, bool], owners: dict[str, str], decls: dict[str, bool], ilow: list[Any], gens: dict[str, Any], glist: list[Any], mts: dict[str, bool], insts: list[Any]) -> XalRespair:
    if (not pairp(forms)):
        return cons(True, [impls, reverse(ilow), gens, reverse(glist)])
    else:
        k = xal_t9c_kind(head(forms))
        if al_truthy(xal_t9c_param_impl_p(head(forms))):
            return xal_t9c_collect_defs(tail(forms), traits, impls, owners, decls, ilow, gens, glist, mts, insts)
        elif al_eq(k, sym("impl")):
            return xal_let_ok(
                (lr(xal_t9c_lower_impl(head(forms), traits, impls, mts, xal_t9c_form_mem_p(head(forms), insts))))(),
                xal_t9c_collect_defs(tail(forms), traits, map_put(impls, head(lr), True), owners, decls, cons(tail(lr), ilow), gens, glist, mts, insts)
            )
        elif al_eq(k, sym("generic")):
            return xal_let_ok(
                (g(xal_t9c_parse_generic(head(forms), traits, decls)))(),
                (
                    lambda low:
                        (cons(None, ("Trait error: duplicate constrained generic " + low)) if (low in gens) else (cons(
                            None,
                            ("Trait error: reserved name: constrained generic " + low + " collides with trait method " + low)
                        ) if (low in owners) else xal_t9c_collect_defs(tail(forms), traits, impls, owners, decls, ilow, map_put(gens, low, g), cons(g, glist), mts, insts)))
                )(string_downcase(str(al_at(g, 1))))
            )
        else:
            return xal_t9c_collect_defs(tail(forms), traits, impls, owners, decls, ilow, gens, glist, mts, insts)

# Object-identity membership: the forms the monomorphizer generated, which alone may carry a container
# impl target.
# local
def xal_t9c_form_mem_p(f: Any, xs: list[Any]) -> bool:
    if (xs is None):
        return None
    elif al_eq(head(xs), f):
        return True
    else:
        return xal_t9c_form_mem_p(f, tail(xs))

# Expands every constrained generic in order, sharing one 64-instance per-program budget.
# local
def xal_t9c_expand_all(gs: list[Any], impls: dict[str, bool], cands: list[str], budget: int, acc: list[Any]) -> XalRespair:
    if (gs is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (r(xal_t9c_expand_generic(head(gs), impls, cands, budget)))(),
            xal_t9c_expand_all(tail(gs), impls, cands, tail(r), cons(head(r), acc))
        )

# Rebuilds the program: traits disappear, each impl becomes its lowered defuns and each constrained generic
# becomes its instances in place, and every other form is carried through unchanged.
# local
def xal_t9c_rebuild(forms: Any, ilow: list[Any], ginst: list[Any], acc: list[Any]) -> Any:
    if (not pairp(forms)):
        return reverse(acc)
    else:
        k = xal_t9c_kind(head(forms))
        if al_eq(k, sym("trait")):
            return xal_t9c_rebuild(tail(forms), ilow, ginst, acc)
        elif al_truthy(xal_t9c_param_impl_p(head(forms))):
            return xal_t9c_rebuild(tail(forms), ilow, ginst, acc)
        elif al_eq(k, sym("impl")):
            return xal_t9c_rebuild(tail(forms), tail(ilow), ginst, xal_rev_append(head(ilow), acc))
        elif al_eq(k, sym("generic")):
            return xal_t9c_rebuild(tail(forms), ilow, tail(ginst), xal_rev_append(head(ginst), acc))
        else:
            return xal_t9c_rebuild(tail(forms), ilow, ginst, cons(head(forms), acc))

# Drives the whole lowering once a trait construct is present in the program.
# local
def xal_t9c_run(forms0: Any) -> XalRespair:
    return xal_let_ok(
        (decls(xal_t9c_decl_names(forms0, {})))(),
        xal_let_ok(
            (tr(xal_t9c_collect_traits(forms0, {}, {}, decls)))(),
            (
                lambda traits, owners:
                    xal_let_ok(
                        (_sup(xal_t9c_check_supers(map_keys(traits), traits)))(),
                        (
                            lambda mr0:
                                (
                                    lambda mts0:
                                        (
                                            lambda pairs0:
                                                xal_let_ok(
                                                    (pimpls(xal_t9c_collect_param_impls(forms0, traits, None)))(),
                                                    xal_let_ok(
                                                        (_vp(xal_t9c_validate_pimpls(pimpls, pimpls, xal_t9c_concrete_ctys(forms0, mts0, None), traits)))(),
                                                        xal_let_ok(
                                                            (work(
                                                                (
                                                                    cons(True, None)
                                                                    if (pimpls is None)
                                                                    else xal_t9c_sort_demands(xal_t9c_demand_types(forms0, mts0, None), 0, None)
                                                                )
                                                            ))(),
                                                            xal_let_ok(
                                                                (insts(
                                                                    (
                                                                        cons(True, None)
                                                                        if (pimpls is None)
                                                                        else xal_t9c_gen_param_impls(work, pimpls, xal_t9c_seed_impls(pairs0, {}), mts0, 0, None)
                                                                    )
                                                                ))(),
                                                                (
                                                                    lambda forms:
                                                                        (
                                                                            lambda pairs:
                                                                                xal_let_ok(
                                                                                    (_si(xal_t9c_check_super_impls(pairs, pairs, traits)))(),
                                                                                    (
                                                                                        lambda mr:
                                                                                            (
                                                                                                lambda mts:
                                                                                                    (
                                                                                                        lambda cands:
                                                                                                            (
                                                                                                                lambda sops:
                                                                                                                    xal_let_ok(
                                                                                                                        (cr(xal_t9c_collect_defs(forms, traits, {}, owners, decls, None, {}, None, mts, insts)))(),
                                                                                                                        xal_let_ok(
                                                                                                                            (ginst(xal_t9c_expand_all(al_at(cr, 3), al_at(cr, 0), cands, 64, None)))(),
                                                                                                                            (
                                                                                                                                lambda tsigs:
                                                                                                                                    (
                                                                                                                                        lambda aerr:
                                                                                                                                            (
                                                                                                                                                cons(None, aerr)
                                                                                                                                                if al_truthy(aerr)
                                                                                                                                                else (
                                                                                                                                                    lambda out:
                                                                                                                                                        (
                                                                                                                                                            lambda psigs:
                                                                                                                                                                (
                                                                                                                                                                    lambda can_fold_fn:
                                                                                                                                                                        (
                                                                                                                                                                            lambda ctx:
                                                                                                                                                                                xal_let_ok((_c(xal_t9c_check_generics(al_at(cr, 3), ctx)))(), xal_t9c_resolve_forms(out, ctx, None))
                                                                                                                                                                        )([
                                                                                                                                                                                owners,
                                                                                                                                                                                traits,
                                                                                                                                                                                al_at(cr, 0),
                                                                                                                                                                                al_at(cr, 2),
                                                                                                                                                                                xal_t9c_defret_sops(map_keys(sops), sops, xal_t9c_defret(out, mts, {})),
                                                                                                                                                                                {},
                                                                                                                                                                                sym("rw"),
                                                                                                                                                                                mts,
                                                                                                                                                                                psigs,
                                                                                                                                                                                tsigs,
                                                                                                                                                                                {},
                                                                                                                                                                                can_fold_fn
                                                                                                                                                                            ])
                                                                                                                                                                )(al_bool((not (("functionp" in decls) or
                                                                                                                                                                        ("functionp" in owners) or
                                                                                                                                                                        ("functionp" in al_at(cr, 2)) or
                                                                                                                                                                        ("functionp" in psigs) or
                                                                                                                                                                        (sym("functionp") in tsigs) or
                                                                                                                                                                        al_truthy(xal_t9c_macro_or_progn_defines_p(forms, "functionp"))))))
                                                                                                                                                        )(xal_t9c_psigs(forms, mts, {}))
                                                                                                                                                )(xal_t9c_rebuild(forms, al_at(cr, 1), ginst, None))
                                                                                                                                            )
                                                                                                                                    )(xat9_alias_error(tsigs))
                                                                                                                            )(xat9_signatures(forms, {}))
                                                                                                                        )
                                                                                                                    )
                                                                                                            )(xal_t9c_sops(forms, mts, {}))
                                                                                                    )(xal_append_fast(["i64", "bool", "str"], tail(mr)))
                                                                                            )(head(mr))
                                                                                    )(xal_t9c_mts(forms))
                                                                                )
                                                                        )(xal_append_fast(pairs0, xal_t9c_inst_pairs(insts, mts0, None)))
                                                                )((forms0 if (insts is None) else xal_append_fast(forms0, insts)))
                                                            )
                                                        )
                                                    )
                                                )
                                        )(xal_t9c_impl_pairs(forms0, mts0, None))
                                )(head(mr0))
                        )(xal_t9c_mts(forms0))
                    )
            )(head(tr), tail(tr))
        )
    )

# True when the program declares a module, where thread pre-expansion must not run before flattening.
# local
def xal_t9c_has_module_p(forms: Any) -> bool:
    if (not pairp(forms)):
        return None
    elif al_equal(xal_t9c_head(head(forms)), "module"):
        return True
    else:
        return xal_t9c_has_module_p(tail(forms))

# Wave-T9C pipeline entry point: guards the reserved `__xat_` namespace, rejects any unflattened module form
# still carrying trait constructs, and monomorphizes traits, impls and constrained generics (module-scoped ones
# included, through the flattener) into ordinary concrete defuns.
def xal_t9c_desugar(forms: Any) -> XalRespair:
    hit = xal_t9c_reserved_hit([forms])
    if (not (hit is None)):
        return cons(None, ("Trait error: symbol " + hit + " uses the reserved __xat_ namespace"))
    else:
        return xal_let_ok(
            (_m(xal_t9c_check_modules(forms, None)))(),
            (cons(True, forms) if (not al_truthy(xal_t9c_any_p(forms))) else (xal_t9c_run(forms) if al_truthy(xal_t9c_has_module_p(forms)) else xal_let_ok(xforms(xal_expand_thread_forms(forms))(), xal_t9c_run(xforms))))
        )

# Locates a trusted Lean 4 binary (explicit path, user-owned ~/.local|~/.elan dirs, PATH, or system bin).
# Fails closed (returns nil) when an explicit path is provided and does not exist or is not executable.
# !caps: (!fs-ro !exec !try)
def xal_resolve_lean(explicit):
    if (not (explicit is None)):
        if al_truthy(xal_executable_p(explicit)):
            return explicit
        else:
            return None
    else:
        sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac"
        ex = sys_exec(["/bin/sh", "-c", sh_cmd], "")
        found = (xal_trim_right(nth(1, ex)) if al_num_eq(nth(0, ex), 0) else "")
        if ((al_len(found) > 0) and al_truthy(xal_executable_p(found))):
            return found
        elif al_truthy(xal_executable_p("/usr/local/bin/lean")):
            return "/usr/local/bin/lean"
        elif al_truthy(xal_executable_p("/usr/bin/lean")):
            return "/usr/bin/lean"
        else:
            return None

# Skip a nested Lean block comment, returning -1 if its closing delimiter is missing.
# local
def xal_st_lean_comment_end(src: str, i: int, n: int, depth: int) -> int:
    if al_num_eq(depth, 0):
        return i
    elif (i >= n):
        return -1
    elif al_truthy(string_eq_at(src, i, "/-")):
        return xal_st_lean_comment_end(src, al_wrap((i + 2)), n, al_wrap((depth + 1)))
    elif al_truthy(string_eq_at(src, i, "-/")):
        return xal_st_lean_comment_end(src, al_wrap((i + 2)), n, al_wrap((depth - 1)))
    else:
        return xal_st_lean_comment_end(src, al_wrap((i + 1)), n, depth)

# Skip a Lean string literal, honoring escapes; -1 when it is unterminated. A `{` rejects it too: any
# interpolatedStr syntax (s!, f!, or Macro.trace[...] with no bang) lexes `{...}` as code this scanner cannot see.
# local
def xal_st_lean_str_end(src: str, i: int, n: int) -> int:
    if (i >= n):
        return -1
    elif al_num_eq(al_at(src, i), 34):
        return al_wrap((i + 1))
    elif al_num_eq(al_at(src, i), 92):
        return xal_st_lean_str_end(src, al_wrap((i + 2)), n)
    elif al_num_eq(al_at(src, i), 123):
        return -1
    else:
        return xal_st_lean_str_end(src, al_wrap((i + 1)), n)

# True when k hexadecimal digits start at i, as Lean's \x (2) and \u (4) character escapes require.
# local
def xal_st_lean_hex_run_p(src: str, i: int, k: int, n: int) -> bool:
    return (
        True
        if al_num_eq(k, 0)
        else (
            (
                xal_st_lean_hex_run_p(src, al_wrap((i + 1)), al_wrap((k - 1)), n)
                if al_truthy((
                    lambda b:
                        al_or(
                            xal_st_digit_p(b),
                            lambda: ((al_bool((b >= 97)) and al_bool((b <= 102))) or (al_bool((b >= 65)) and al_bool((b <= 70))))
                        )
                )(al_at(src, i)))
                else None
            )
            if (i < n)
            else None
        )
    )

# End of a character literal whose body starts at i, matching Lean's charLitFnAux: one non-quote scalar or one
# escape (\\ \" \' \r \n \t, \x with 2 hex digits, \u with 4), then the closing quote; -1 for anything Lean rejects.
# local
def xal_st_lean_char_end(src: str, i: int, n: int) -> int:
    if (i >= n):
        return -1
    else:
        b = al_at(src, i)
        e = (al_at(src, al_wrap((i + 1))) if (al_wrap((i + 1)) < n) else -1)
        body = (-1 if al_num_eq(b, 39) else (tail(xal_st_lean_scalar(src, i, n)) if (not al_num_eq(b, 92)) else (al_wrap((i + 2)) if (al_num_eq(e, 92) or
            al_num_eq(e, 34) or
            al_num_eq(e, 39) or
            al_num_eq(e, 114) or
            al_num_eq(e, 110) or
            al_num_eq(e, 116)) else (al_wrap((i + 4)) if (al_num_eq(e, 120) and al_truthy(xal_st_lean_hex_run_p(src, al_wrap((i + 2)), 2, n))) else (al_wrap((i + 6)) if (al_num_eq(e, 117) and al_truthy(xal_st_lean_hex_run_p(src, al_wrap((i + 2)), 4, n))) else -1)))))
        if ((body >= 0) and (body < n) and al_num_eq(al_at(src, body), 39)):
            return al_wrap((body + 1))
        else:
            return -1

# Find the opening quote of a raw string after its optional hashes, or the first non-hash byte.
# local
def xal_st_lean_raw_start(src: str, i: int, n: int) -> int:
    if ((i < n) and al_num_eq(al_at(src, i), 35)):
        return xal_st_lean_raw_start(src, al_wrap((i + 1)), n)
    else:
        return i

# Decode a scalar for Lean identifier boundaries. The emitted prelude is UTF-8.
# local
def xal_st_lean_scalar(src: str, i: int, n: int) -> tuple[int, int]:
    b = al_at(src, i)
    width = (1 if (b < 128) else (2 if (b < 224) else (3 if (b < 240) else 4)))
    end = al_wrap((i + width))
    if (end > n):
        return cons(b, al_wrap((i + 1)))
    elif al_num_eq(width, 1):
        return cons(b, end)
    else:
        return xal_st_lean_scalar_rest(src, al_wrap((i + 1)), end, (b & al_wrap((al_wrap((1 << (al_wrap((7 - width)) & 63))) - 1))))

# Accumulate the remaining six-bit UTF-8 continuation payloads.
# local
def xal_st_lean_scalar_rest(src: str, i: int, end: int, cp: int) -> tuple[int, int]:
    if (i >= end):
        return cons(cp, end)
    else:
        return xal_st_lean_scalar_rest(src, al_wrap((i + 1)), end, al_wrap((al_wrap((cp << 6)) + (al_at(src, i) & 63))))

# Match Lean's Unicode letter-like identifier ranges (Init.Meta.Defs.isLetterLike).
# local
def xal_st_lean_letterlike_p(cp: int) -> bool:
    return (
        (al_bool((cp >= 945)) and (al_bool((cp <= 969)) and al_bool((not al_num_eq(cp, 955))))) or
        (
            (
                al_bool((cp >= 913)) and
                (al_bool((cp <= 937)) and al_bool((not (al_num_eq(cp, 928) or al_num_eq(cp, 931)))))
            ) or
            (
                (al_bool((cp >= 970)) and al_bool((cp <= 1019))) or
                (
                    (al_bool((cp >= 7936)) and al_bool((cp <= 8190))) or
                    (
                        (al_bool((cp >= 8448)) and al_bool((cp <= 8527))) or
                        (
                            (al_bool((cp >= 119964)) and al_bool((cp <= 120223))) or
                            (
                                (
                                    al_bool((cp >= 192)) and
                                    (al_bool((cp <= 255)) and al_bool((not (al_num_eq(cp, 215) or al_num_eq(cp, 247)))))
                                ) or
                                (al_bool((cp >= 256)) and al_bool((cp <= 383)))
                            )
                        )
                    )
                )
            )
        )
    )

# Include Unicode subscript letters and numbers after the first identifier character.
# local
def xal_st_lean_unicode_rest_p(cp: int) -> bool:
    return al_or(
        xal_st_lean_letterlike_p(cp),
        lambda: (
            (al_bool((cp >= 8320)) and al_bool((cp <= 8329))) or
            (
                (al_bool((cp >= 8336)) and al_bool((cp <= 8348))) or
                ((al_bool((cp >= 7522)) and al_bool((cp <= 7530))) or al_bool(al_num_eq(cp, 11388)))
            )
        )
    )

# A Lean name component may start with a letter or underscore, but not with a numeral.
# local
def xal_st_lean_id_first_p(cp: int) -> bool:
    return al_or(
        (al_bool((not al_truthy(xal_st_digit_p(cp)))) if al_truthy(xal_is_ident_char(cp)) else None),
        lambda: xal_st_lean_letterlike_p(cp)
    )

# Follow a dot only when it starts another valid name component, not a numeric projection.
# local
def xal_st_lean_qualified_end(src: str, i: int, n: int) -> int:
    if ((i < n) and al_num_eq(al_at(src, i), 46)):
        start = al_wrap((i + 1))
        ed = xal_st_lean_name_end(src, start, n)
        if al_num_eq(ed, start):
            return i
        else:
            return ed
    else:
        return i

# Consume a name component and any qualified tail. An escaped component ends exactly at its closing ».
# local
def xal_st_lean_name_end(src: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    else:
        c = al_at(src, i)
        if (c < 128):
            if al_truthy(xal_st_lean_id_first_p(c)):
                return xal_st_lean_word_end(src, al_wrap((i + 1)), n)
            else:
                return i
        else:
            scalar = xal_st_lean_scalar(src, i, n)
            cp = head(scalar)
            next = tail(scalar)
            if al_num_eq(cp, 171):
                ed = string_find(src, "»", next)
                if (ed < 0):
                    return -1
                else:
                    return xal_st_lean_qualified_end(src, al_wrap((ed + 2)), n)
            elif al_truthy(xal_st_lean_id_first_p(cp)):
                return xal_st_lean_word_end(src, next, n)
            else:
                return i

# Advance through the continuation characters of an unescaped name component.
# local
def xal_st_lean_word_end(src: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    else:
        c = al_at(src, i)
        if (al_truthy(xal_is_ident_char(c)) or al_num_eq(c, 39) or al_num_eq(c, 33) or al_num_eq(c, 63)):
            return xal_st_lean_word_end(src, al_wrap((i + 1)), n)
        elif (c >= 128):
            scalar = xal_st_lean_scalar(src, i, n)
            if al_truthy(xal_st_lean_unicode_rest_p(head(scalar))):
                return xal_st_lean_word_end(src, tail(scalar), n)
            else:
                return i
        else:
            return xal_st_lean_qualified_end(src, i, n)

# Match Lean 4.36.0's exact Char.isWhitespace set (`\t`, `\n`, `\r`, `' '`), excluding `\v` (11) and `\f` (12).
# local
def xal_st_lean_ws_p(c: int) -> bool:
    return (
        al_bool(al_num_eq(c, 32)) or
        (al_bool(al_num_eq(c, 9)) or (al_bool(al_num_eq(c, 10)) or al_bool(al_num_eq(c, 13))))
    )

# Skip whitespace and comments between tokens; return -1 for an unclosed block comment. Like Lean's `whitespace`,
# a block comment consumes the character after `/-` before it nests (`/-/- -/` is one level), and the doc openers
# `/--` and `/-!` start their body at the same offset.
# local
def xal_st_lean_trivia_end(src: str, i: int, n: int) -> int:
    if ((i < 0) or (i >= n)):
        return i
    elif al_truthy(string_eq_at(src, i, "--")):
        nl = bytes_find_byte(src, al_wrap((i + 2)), 10)
        if (nl < 0):
            return n
        else:
            return xal_st_lean_trivia_end(src, al_wrap((nl + 1)), n)
    elif al_truthy(string_eq_at(src, i, "/-")):
        if (al_wrap((i + 2)) >= n):
            return -1
        else:
            return xal_st_lean_trivia_end(src, xal_st_lean_comment_end(src, al_wrap((i + 3)), n, 1), n)
    else:
        if al_truthy(xal_st_lean_ws_p(al_at(src, i))):
            return xal_st_lean_trivia_end(src, al_wrap((i + 1)), n)
        else:
            return i

# A bang-suffixed name followed by a string can introduce interpolation even with intervening trivia.
# local
def xal_st_lean_bang_string_p(src: str, ed: int, n: int) -> bool:
    return (
        (
            lambda j:
                (al_bool((j < 0)) or (al_bool((j < n)) and al_bool(al_num_eq(al_at(src, j), 34))))
        )(xal_st_lean_trivia_end(src, ed, n))
        if al_num_eq(al_at(src, al_wrap((ed - 1))), 33)
        else None
    )

# True when the name token `[i, ed)` is exactly `trace` and the next token past trivia opens a string (`"` or a raw
# `r#*"`): the Init `trace "msg"` tactic prints msg verbatim, so it can forge a `'T' does not depend on any axioms`
# line (opus1-rev-r33 MED-1), while a bare `trace` variable or field (`trace.length`) stays legal.
# local
def xal_st_lean_trace_string_p(src: str, i: int, ed: int, n: int) -> bool:
    return (
        (
            (
                lambda j:
                    (
                        True
                        if (j < 0)
                        else (
                            (
                                True
                                if al_num_eq(al_at(src, j), 34)
                                else (
                                    (
                                        lambda q:
                                            (al_bool((q < n)) and al_bool(al_num_eq(al_at(src, q), 34)))
                                    )(xal_st_lean_raw_start(src, al_wrap((j + 1)), n))
                                    if al_num_eq(al_at(src, j), 114)
                                    else None
                                )
                            )
                            if (j < n)
                            else None
                        )
                    )
            )(xal_st_lean_trivia_end(src, ed, n))
            if al_truthy(string_eq_at(src, i, "trace"))
            else None
        )
        if al_num_eq(al_wrap((ed - i)), 5)
        else None
    )

# True when the name token `[i, ed)` is exactly `simpa` and the next token past trivia is `?`: Init's `"simpa" "?"?`
# syntax makes `simpa ? using h` the `simpa?` suggestion printer written with a space (opus1-rev-r35 MED-1).
# local
def xal_st_lean_simpa_query_p(src: str, i: int, ed: int, n: int) -> bool:
    return (
        (
            (
                lambda j:
                    (al_bool((j < 0)) or (al_bool((j < n)) and al_bool(al_num_eq(al_at(src, j), 63))))
            )(xal_st_lean_trivia_end(src, ed, n))
            if al_truthy(string_eq_at(src, i, "simpa"))
            else None
        )
        if al_num_eq(al_wrap((ed - i)), 5)
        else None
    )

# Count the dots of a `.`, `..` or `...` token starting at i.
# local
def xal_st_lean_dot_run(src: str, i: int, n: int, k: int) -> int:
    if ((i < n) and al_num_eq(al_at(src, i), 46)):
        return xal_st_lean_dot_run(src, al_wrap((i + 1)), n, al_wrap((k + 1)))
    else:
        return k

# Skip the decimal digits of a projection index such as the 1 in p.1.
# local
def xal_st_lean_digits_end(src: str, i: int, n: int) -> int:
    if ((i < n) and al_truthy(xal_st_digit_p(al_at(src, i)))):
        return xal_st_lean_digits_end(src, al_wrap((i + 1)), n)
    else:
        return i

# True at the start of the source or right after Lean whitespace, where Lean starts a token exactly where this scanner does.
# local
def xal_st_lean_gap_p(src: str, i: int) -> bool:
    return (True if al_num_eq(i, 0) else xal_st_lean_ws_p(al_at(src, al_wrap((i - 1)))))

# True right after a pure grouping or separator delimiter (`(`, `[`, `{`, `,`, `;`) that starts identifiers like `(t' = t)`.
# local
def xal_st_lean_open_delim_p(src: str, i: int) -> bool:
    return (
        (
            lambda c:
                (
                    al_bool(al_num_eq(c, 40)) or
                    (
                        al_bool(al_num_eq(c, 91)) or
                        (al_bool(al_num_eq(c, 123)) or (al_bool(al_num_eq(c, 44)) or al_bool(al_num_eq(c, 59))))
                    )
                )
        )(al_at(src, al_wrap((i - 1))))
        if (i > 0)
        else None
    )

# True when a scanned word slice `[q, ed)` contains a single quote `'`.
# local
def xal_st_lean_word_has_prime_p(src: str, q: int, ed: int) -> bool:
    return (
        (
            True
            if al_num_eq(al_at(src, q), 39)
            else xal_st_lean_word_has_prime_p(src, al_wrap((q + 1)), ed)
        )
        if (q < ed)
        else None
    )

# True when any `'` inside `[q, ed)` opens a valid Lean character literal (e.g. `(g'"'`).
# local
def xal_st_lean_word_prime_char_p(src: str, q: int, ed: int, n: int) -> bool:
    return (
        (
            True
            if (al_num_eq(al_at(src, q), 39) and (xal_st_lean_char_end(src, al_wrap((q + 1)), n) >= 0))
            else xal_st_lean_word_prime_char_p(src, al_wrap((q + 1)), ed, n)
        )
        if (q < ed)
        else None
    )

# True when a scanned word ends in `r` immediately before `#*"`, which could glue a raw string onto a preceding token.
# local
def xal_st_lean_word_raw_tail_p(src: str, ed: int, n: int) -> bool:
    return (
        (
            (
                lambda raw:
                    (al_bool((raw < n)) and al_bool(al_num_eq(al_at(src, raw), 34)))
            )(xal_st_lean_raw_start(src, ed, n))
            if al_num_eq(al_at(src, al_wrap((ed - 1))), 114)
            else None
        )
        if (ed > 0)
        else None
    )

# True when a single Lean name component `[i, ed)` (unescaped or inside `«...»`) names a forbidden Init unsafe
# axiom/cast, compiler-trust primitive, decide-config field, debug/warning option, csimp/extern attribute, the
# import-time IO attribute `init`/`builtin_init` (rev-3 R41 HIGH-3), the `prelude` header or `Lake` package, a
# `dbg*`/`panic*`/`assert!`/`unreachable!`/`debug_assert!` printer, the goal/proof printers `trace_state`,
# `show_term`, `show_term_elab` and `by?` (opus1-rev-r33 MED-1), the `?` suggestion printers of Lean 4.36.0's Init,
# Std and builtin syntax (`recall?`, the `simp?`/`dsimp?`/`simp_all?`/`simpa?` families, `exact?`, `apply?`, `rw?`,
# `try?`, `grind?`, `lia?`, `mvcgen?`, `invariants?`, `finish?`, `cases?`, `rcases?`, `rintro?`, `termination_by?`,
# `register_try?_tactic`) and the grind-mode state printers `show_state`, `show_asserted`, `show_true`, `show_false`,
# `show_eqcs`, `show_cases`, `show_local_thms` and `show_goals`, all of which print with zero warnings
# (opus1-rev-r35 MED-1), the elaboration-time host file read
# `include_str`, a `Macro`/`Syntax` builder (rev-1 R60 CRIT-1/CRIT-3), or the metaprogramming hierarchies
# `Lean`, `LeanExport`, `LeanIR`, `Leanc` and `LeanChecker`: one `import Lean` plus `@[tactic ...]` is enough
# to add an axiom from inside a tactic and close `(1 : Nat) = 2` with `by rfl` (opus1-rev-r29 HIGH-1).
# local
def xal_st_lean_bad_ident_p(src: str, i: int, ed: int) -> bool:
    w = al_wrap((ed - i))
    return al_or(
        (
            al_or(string_eq_at(src, i, "by?"), lambda: string_eq_at(src, i, "rw?"))
            if al_num_eq(w, 3)
            else None
        ),
        lambda: al_or(
            (
                al_or(
                    string_eq_at(src, i, "init"),
                    lambda: al_or(
                        string_eq_at(src, i, "Lake"),
                        lambda: al_or(
                            string_eq_at(src, i, "Lean"),
                            lambda: al_or(string_eq_at(src, i, "try?"), lambda: string_eq_at(src, i, "lia?"))
                        )
                    )
                )
                if al_num_eq(w, 4)
                else None
            ),
            lambda: al_or(
                (
                    al_or(
                        string_eq_at(src, i, "csimp"),
                        lambda: al_or(
                            string_eq_at(src, i, "debug"),
                            lambda: al_or(
                                string_eq_at(src, i, "lcAny"),
                                lambda: al_or(
                                    string_eq_at(src, i, "lcInv"),
                                    lambda: al_or(
                                        string_eq_at(src, i, "panic"),
                                        lambda: al_or(
                                            string_eq_at(src, i, "Macro"),
                                            lambda: al_or(
                                                string_eq_at(src, i, "mkStr"),
                                                lambda: al_or(
                                                    string_eq_at(src, i, "Leanc"),
                                                    lambda: al_or(string_eq_at(src, i, "simp?"), lambda: string_eq_at(src, i, "lia!?"))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                    if al_num_eq(w, 5)
                    else None
                ),
                lambda: al_or(
                    (
                        al_or(
                            string_eq_at(src, i, "config"),
                            lambda: al_or(
                                string_eq_at(src, i, "extern"),
                                lambda: al_or(
                                    string_eq_at(src, i, "lcCast"),
                                    lambda: al_or(
                                        string_eq_at(src, i, "lcVoid"),
                                        lambda: al_or(
                                            string_eq_at(src, i, "native"),
                                            lambda: al_or(
                                                string_eq_at(src, i, "assert"),
                                                lambda: al_or(
                                                    string_eq_at(src, i, "MacroM"),
                                                    lambda: al_or(
                                                        string_eq_at(src, i, "Syntax"),
                                                        lambda: al_or(
                                                            string_eq_at(src, i, "panic!"),
                                                            lambda: al_or(
                                                                string_eq_at(src, i, "LeanIR"),
                                                                lambda: al_or(
                                                                    string_eq_at(src, i, "simp?!"),
                                                                    lambda: al_or(
                                                                        string_eq_at(src, i, "dsimp?"),
                                                                        lambda: al_or(
                                                                            string_eq_at(src, i, "simpa?"),
                                                                            lambda: al_or(
                                                                                string_eq_at(src, i, "exact?"),
                                                                                lambda: al_or(
                                                                                    string_eq_at(src, i, "apply?"),
                                                                                    lambda: al_or(string_eq_at(src, i, "grind?"), lambda: string_eq_at(src, i, "cases?"))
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
                        if al_num_eq(w, 6)
                        else None
                    ),
                    lambda: al_or(
                        (
                            al_or(
                                string_eq_at(src, i, "lcProof"),
                                lambda: al_or(
                                    string_eq_at(src, i, "sorryAx"),
                                    lambda: al_or(
                                        string_eq_at(src, i, "prelude"),
                                        lambda: al_or(
                                            string_eq_at(src, i, "mkIdent"),
                                            lambda: al_or(
                                                string_eq_at(src, i, "TSyntax"),
                                                lambda: al_or(
                                                    string_eq_at(src, i, "assert!"),
                                                    lambda: al_or(
                                                        string_eq_at(src, i, "recall?"),
                                                        lambda: al_or(
                                                            string_eq_at(src, i, "dsimp?!"),
                                                            lambda: al_or(
                                                                string_eq_at(src, i, "simpa?!"),
                                                                lambda: al_or(
                                                                    string_eq_at(src, i, "grind!?"),
                                                                    lambda: al_or(
                                                                        string_eq_at(src, i, "mvcgen?"),
                                                                        lambda: al_or(
                                                                            string_eq_at(src, i, "finish?"),
                                                                            lambda: al_or(string_eq_at(src, i, "rcases?"), lambda: string_eq_at(src, i, "rintro?"))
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
                            if al_num_eq(w, 7)
                            else None
                        ),
                        lambda: al_or(
                            (
                                al_or(
                                    string_eq_at(src, i, "lcErased"),
                                    lambda: al_or(
                                        string_eq_at(src, i, "unsafeIO"),
                                        lambda: al_or(
                                            string_eq_at(src, i, "dbgTrace"),
                                            lambda: al_or(string_eq_at(src, i, "dbgSleep"), lambda: string_eq_at(src, i, "mkSimple"))
                                        )
                                    )
                                )
                                if al_num_eq(w, 8)
                                else None
                            ),
                            lambda: al_or(
                                (
                                    al_or(
                                        string_eq_at(src, i, "byAsSorry"),
                                        lambda: al_or(
                                            string_eq_at(src, i, "reduceNat"),
                                            lambda: al_or(
                                                string_eq_at(src, i, "unsafeEIO"),
                                                lambda: al_or(
                                                    string_eq_at(src, i, "dbg_trace"),
                                                    lambda: al_or(
                                                        string_eq_at(src, i, "panicCore"),
                                                        lambda: al_or(
                                                            string_eq_at(src, i, "show_term"),
                                                            lambda: al_or(
                                                                string_eq_at(src, i, "simp_all?"),
                                                                lambda: al_or(string_eq_at(src, i, "show_true"), lambda: string_eq_at(src, i, "show_eqcs"))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                    if al_num_eq(w, 9)
                                    else None
                                ),
                                lambda: al_or(
                                    (
                                        al_or(
                                            string_eq_at(src, i, "reduceBool"),
                                            lambda: al_or(
                                                string_eq_at(src, i, "unsafeCast"),
                                                lambda: al_or(
                                                    string_eq_at(src, i, "LeanExport"),
                                                    lambda: al_or(
                                                        string_eq_at(src, i, "simp_all?!"),
                                                        lambda: al_or(
                                                            string_eq_at(src, i, "show_state"),
                                                            lambda: al_or(
                                                                string_eq_at(src, i, "show_false"),
                                                                lambda: al_or(string_eq_at(src, i, "show_cases"), lambda: string_eq_at(src, i, "show_goals"))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                        if al_num_eq(w, 10)
                                        else None
                                    ),
                                    lambda: al_or(
                                        (
                                            al_or(
                                                string_eq_at(src, i, "ofReduceNat"),
                                                lambda: al_or(
                                                    string_eq_at(src, i, "dbgTraceVal"),
                                                    lambda: al_or(
                                                        string_eq_at(src, i, "unreachable"),
                                                        lambda: al_or(
                                                            string_eq_at(src, i, "include_str"),
                                                            lambda: al_or(
                                                                string_eq_at(src, i, "LeanChecker"),
                                                                lambda: al_or(string_eq_at(src, i, "trace_state"), lambda: string_eq_at(src, i, "invariants?"))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                            if al_num_eq(w, 11)
                                            else None
                                        ),
                                        lambda: al_or(
                                            (
                                                al_or(
                                                    string_eq_at(src, i, "DecideConfig"),
                                                    lambda: al_or(
                                                        string_eq_at(src, i, "ofReduceBool"),
                                                        lambda: al_or(
                                                            string_eq_at(src, i, "proofAsSorry"),
                                                            lambda: al_or(
                                                                string_eq_at(src, i, "skipKernelTC"),
                                                                lambda: al_or(
                                                                    string_eq_at(src, i, "unsafeBaseIO"),
                                                                    lambda: al_or(
                                                                        string_eq_at(src, i, "builtin_init"),
                                                                        lambda: al_or(
                                                                            string_eq_at(src, i, "panicWithPos"),
                                                                            lambda: al_or(string_eq_at(src, i, "unreachable!"), lambda: string_eq_at(src, i, "debug_assert"))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                                if al_num_eq(w, 12)
                                                else None
                                            ),
                                            lambda: al_or(
                                                (
                                                    al_or(
                                                        string_eq_at(src, i, "lcUnreachable"),
                                                        lambda: al_or(
                                                            string_eq_at(src, i, "trustCompiler"),
                                                            lambda: al_or(
                                                                string_eq_at(src, i, "dbgStackTrace"),
                                                                lambda: al_or(string_eq_at(src, i, "debug_assert!"), lambda: string_eq_at(src, i, "show_asserted"))
                                                            )
                                                        )
                                                    )
                                                    if al_num_eq(w, 13)
                                                    else None
                                                ),
                                                lambda: al_or(
                                                    (
                                                        al_or(
                                                            string_eq_at(src, i, "implemented_by"),
                                                            lambda: al_or(string_eq_at(src, i, "warningAsError"), lambda: string_eq_at(src, i, "show_term_elab"))
                                                        )
                                                        if al_num_eq(w, 14)
                                                        else None
                                                    ),
                                                    lambda: al_or(
                                                        (
                                                            al_or(
                                                                string_eq_at(src, i, "dbgStackTraceIf"),
                                                                lambda: al_or(string_eq_at(src, i, "termination_by?"), lambda: string_eq_at(src, i, "show_local_thms"))
                                                            )
                                                            if al_num_eq(w, 15)
                                                            else None
                                                        ),
                                                        lambda: al_or(
                                                            (string_eq_at(src, i, "dbgTraceIfShared") if al_num_eq(w, 16) else None),
                                                            lambda: al_or(
                                                                (
                                                                    al_or(
                                                                        string_eq_at(src, i, "panicWithPosWithDecl"),
                                                                        lambda: string_eq_at(src, i, "register_try?_tactic")
                                                                    )
                                                                    if al_num_eq(w, 20)
                                                                    else None
                                                                ),
                                                                lambda: al_or(
                                                                    (string_eq_at(src, i, "terminalTacticsAsSorry") if al_num_eq(w, 22) else None),
                                                                    lambda: (string_eq_at(src, i, "allowUnsafeReducibility") if al_num_eq(w, 23) else None)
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

# Scan dot-separated components of a Lean name `[i, ed)` (unwrapping `«...»`), rejecting any forbidden identifier
# component such as `_root_.lcProof`, `Quot.lcInv`, `Lean.ofReduceBool`, `«debug».«skipKernelTC»`, or `«config»`.
# local
def xal_st_lean_name_has_bad_comp_p(src: str, i: int, ed: int) -> bool:
    if (i >= ed):
        return None
    elif ((al_wrap((i + 2)) <= ed) and
        al_num_eq(al_at(src, i), 194) and
        al_num_eq(al_at(src, al_wrap((i + 1))), 171)):
        cl = string_find(src, "»", al_wrap((i + 2)))
        if ((cl < 0) or (al_wrap((cl + 2)) > ed)):
            return True
        else:
            return al_or(
                xal_st_lean_bad_ident_p(src, al_wrap((i + 2)), cl),
                lambda: (
                    lambda nxt:
                        xal_st_lean_name_has_bad_comp_p(src, (al_wrap((nxt + 1)) if ((nxt < ed) and al_num_eq(al_at(src, nxt), 46)) else nxt), ed)
                )(al_wrap((cl + 2)))
            )
    else:
        dot = bytes_find_byte(src, i, 46)
        ce = (dot if ((dot >= 0) and (dot < ed)) else ed)
        return al_or(
            xal_st_lean_bad_ident_p(src, i, ce),
            lambda: (xal_st_lean_name_has_bad_comp_p(src, al_wrap((ce + 1)), ed) if (ce < ed) else None)
        )

# True when every byte of a module path `[i, ed)` is a plain ASCII module character, so a guillemet, UTF-8 or
# punctuation component can never reach the root test below.
# local
def xal_st_lean_ascii_mod_p(src: str, i: int, ed: int) -> bool:
    return (
        True
        if (i >= ed)
        else (
            lambda b:
                (
                    xal_st_lean_ascii_mod_p(src, al_wrap((i + 1)), ed)
                    if al_truthy(al_or(
                        xal_st_digit_p(b),
                        lambda: (
                            al_bool(al_num_eq(b, 46)) or
                            (
                                al_bool(al_num_eq(b, 95)) or
                                (
                                    al_bool(al_num_eq(b, 39)) or
                                    ((al_bool((b >= 65)) and al_bool((b <= 90))) or (al_bool((b >= 97)) and al_bool((b <= 122))))
                                )
                            )
                        )
                    ))
                    else None
                )
        )(al_at(src, i))
    )

# True for a module the generated prelude may import: one of its own eight `AlienPrelude*` stages (matched exactly
# on the root component, so `AlienPreludeEvil` is refused while `AlienPrelude.X` is not), or Lean's `Init` and
# `Std` libraries. The list is an allowlist, not a denylist: a proof module that can import any part of the
# metaprogramming API (`Lean`, `Lake`, `LeanExport`, `LeanIR`, `Leanc`, `LeanChecker`, or anything a future
# release adds) can register an elaborator or attribute that adds an axiom behind the kernel.
# local
def xal_st_lean_import_ok_p(src: str, i: int, ed: int) -> bool:
    return (
        (
            (
                lambda dot:
                    (
                        lambda ce:
                            (
                                lambda w:
                                    al_or(
                                        (string_eq_at(src, i, "AlienPrelude") if al_num_eq(w, 12) else None),
                                        lambda: al_or(
                                            (string_eq_at(src, i, "AlienPreludeCore") if al_num_eq(w, 16) else None),
                                            lambda: al_or(
                                                (string_eq_at(src, i, "AlienPreludeText") if al_num_eq(w, 16) else None),
                                                lambda: al_or(
                                                    (string_eq_at(src, i, "AlienPreludeShape") if al_num_eq(w, 17) else None),
                                                    lambda: al_or(
                                                        (string_eq_at(src, i, "AlienPreludeDec") if al_num_eq(w, 15) else None),
                                                        lambda: al_or(
                                                            (string_eq_at(src, i, "AlienPreludeVectors") if al_num_eq(w, 19) else None),
                                                            lambda: al_or(
                                                                (string_eq_at(src, i, "AlienPreludeNumbers") if al_num_eq(w, 19) else None),
                                                                lambda: al_or(
                                                                    (string_eq_at(src, i, "AlienPreludeEquality") if al_num_eq(w, 20) else None),
                                                                    lambda: al_or(
                                                                        (string_eq_at(src, i, "Init") if al_num_eq(w, 4) else None),
                                                                        lambda: (string_eq_at(src, i, "Std") if al_num_eq(w, 3) else None)
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                            )(al_wrap((ce - i)))
                    )((dot if ((dot >= 0) and (dot < ed)) else ed))
            )(bytes_find_byte(src, i, 46))
            if al_truthy(xal_st_lean_ascii_mod_p(src, i, ed))
            else None
        )
        if (ed > i)
        else None
    )

# Validate the module path after `import` (skipping a module-system `all`), returning its end or -1.
# local
def xal_st_lean_allowed_import_end(src: str, ed: int, n: int) -> int:
    p = xal_st_lean_trivia_end(src, ed, n)
    if ((p < 0) or (p >= n) or al_num_eq(p, ed)):
        return -1
    else:
        me = xal_st_lean_name_end(src, p, n)
        if ((me < 0) or al_num_eq(me, p)):
            return -1
        elif (al_num_eq(al_wrap((me - p)), 3) and al_truthy(string_eq_at(src, p, "all"))):
            return xal_st_lean_allowed_import_end(src, me, n)
        elif al_truthy(xal_st_lean_import_ok_p(src, p, me)):
            return me
        else:
            return -1

# Validate the option name after `set_option`, accepting only the two fixed prelude linter lines
# (`linter.unusedVariables`, `linter.unusedSectionVars`) and failing closed on every other option.
# local
def xal_st_lean_allowed_set_option_end(src: str, ed: int, n: int) -> int:
    p = xal_st_lean_trivia_end(src, ed, n)
    if ((p < 0) or (p >= n) or al_num_eq(p, ed)):
        return -1
    else:
        oe = xal_st_lean_name_end(src, p, n)
        w = al_wrap((oe - p))
        if ((al_num_eq(w, 22) and al_truthy(string_eq_at(src, p, "linter.unusedVariables"))) or
            (al_num_eq(w, 24) and al_truthy(string_eq_at(src, p, "linter.unusedSectionVars")))):
            return oe
        else:
            return -1

# Classify the name token `[i, ed)`: 1 for `opaque`; 3 for `set_option` (validated against the two prelude linter
# options); 4 for `import` (validated against the module allowlist); 2 for keywords that introduce unsound,
# kernel-opaque, compiled-trust, unsafe, meta-code, simproc, debug/warning or syntax-extending declarations;
# else 0.
# local
def xal_st_lean_guard_kw(src: str, i: int, ed: int) -> int:
    w = al_wrap((ed - i))
    if (al_num_eq(w, 6) and al_truthy(string_eq_at(src, i, "opaque"))):
        return 1
    elif (al_num_eq(w, 10) and al_truthy(string_eq_at(src, i, "set_option"))):
        return 3
    elif (al_num_eq(w, 6) and al_truthy(string_eq_at(src, i, "import"))):
        return 4
    elif ((al_num_eq(w, 4) and
            (al_truthy(string_eq_at(src, i, "elab")) or al_truthy(string_eq_at(src, i, "meta")))) or
        (al_num_eq(w, 5) and
            (al_truthy(string_eq_at(src, i, "admit")) or
                al_truthy(string_eq_at(src, i, "axiom")) or
                al_truthy(string_eq_at(src, i, "csimp")) or
                al_truthy(string_eq_at(src, i, "debug")) or
                al_truthy(string_eq_at(src, i, "infix")) or
                al_truthy(string_eq_at(src, i, "lcAny")) or
                al_truthy(string_eq_at(src, i, "lcInv")) or
                al_truthy(string_eq_at(src, i, "macro")) or
                al_truthy(string_eq_at(src, i, "sorry")))) or
        (al_num_eq(w, 6) and
            (al_truthy(string_eq_at(src, i, "config")) or
                al_truthy(string_eq_at(src, i, "extern")) or
                al_truthy(string_eq_at(src, i, "infixl")) or
                al_truthy(string_eq_at(src, i, "infixr")) or
                al_truthy(string_eq_at(src, i, "lcCast")) or
                al_truthy(string_eq_at(src, i, "lcVoid")) or
                al_truthy(string_eq_at(src, i, "native")) or
                al_truthy(string_eq_at(src, i, "prefix")) or
                al_truthy(string_eq_at(src, i, "syntax")) or
                al_truthy(string_eq_at(src, i, "unsafe")))) or
        (al_num_eq(w, 7) and
            (al_truthy(string_eq_at(src, i, "by_elab")) or
                al_truthy(string_eq_at(src, i, "lcProof")) or
                al_truthy(string_eq_at(src, i, "partial")) or
                al_truthy(string_eq_at(src, i, "postfix")) or
                al_truthy(string_eq_at(src, i, "run_cmd")) or
                al_truthy(string_eq_at(src, i, "run_tac")) or
                al_truthy(string_eq_at(src, i, "simproc")) or
                al_truthy(string_eq_at(src, i, "sorryAx")))) or
        (al_num_eq(w, 8) and
            (al_truthy(string_eq_at(src, i, "bv_check")) or
                al_truthy(string_eq_at(src, i, "dsimproc")) or
                al_truthy(string_eq_at(src, i, "lcErased")) or
                al_truthy(string_eq_at(src, i, "notation")) or
                al_truthy(string_eq_at(src, i, "run_elab")) or
                al_truthy(string_eq_at(src, i, "run_meta")))) or
        (al_num_eq(w, 9) and
            (al_truthy(string_eq_at(src, i, "bv_decide")) or
                al_truthy(string_eq_at(src, i, "byAsSorry")) or
                al_truthy(string_eq_at(src, i, "init_quot")) or
                al_truthy(string_eq_at(src, i, "reduceNat")))) or
        (al_num_eq(w, 10) and
            (al_truthy(string_eq_at(src, i, "bv_decide?")) or
                al_truthy(string_eq_at(src, i, "elab_rules")) or
                al_truthy(string_eq_at(src, i, "initialize")) or
                al_truthy(string_eq_at(src, i, "reduceBool")) or
                al_truthy(string_eq_at(src, i, "unsafeCast")))) or
        (al_num_eq(w, 11) and
            (al_truthy(string_eq_at(src, i, "cbv_simproc")) or
                al_truthy(string_eq_at(src, i, "macro_rules")) or
                al_truthy(string_eq_at(src, i, "ofReduceNat")))) or
        (al_num_eq(w, 12) and
            (al_truthy(string_eq_at(src, i, "DecideConfig")) or
                al_truthy(string_eq_at(src, i, "ofReduceBool")) or
                al_truthy(string_eq_at(src, i, "proofAsSorry")) or
                al_truthy(string_eq_at(src, i, "simproc_decl")) or
                al_truthy(string_eq_at(src, i, "skipKernelTC")))) or
        (al_num_eq(w, 13) and
            (al_truthy(string_eq_at(src, i, "dsimproc_decl")) or
                al_truthy(string_eq_at(src, i, "lcUnreachable")) or
                al_truthy(string_eq_at(src, i, "native_decide")) or
                al_truthy(string_eq_at(src, i, "trustCompiler")))) or
        (al_num_eq(w, 14) and
            (al_truthy(string_eq_at(src, i, "implemented_by")) or
                al_truthy(string_eq_at(src, i, "warningAsError")))) or
        (al_num_eq(w, 15) and al_truthy(string_eq_at(src, i, "builtin_simproc"))) or
        (al_num_eq(w, 16) and
            (al_truthy(string_eq_at(src, i, "binder_predicate")) or
                al_truthy(string_eq_at(src, i, "builtin_dsimproc")) or
                al_truthy(string_eq_at(src, i, "cbv_simproc_decl")) or
                al_truthy(string_eq_at(src, i, "grind_propagator")) or
                al_truthy(string_eq_at(src, i, "tactic_extension")))) or
        (al_num_eq(w, 18) and
            (al_truthy(string_eq_at(src, i, "builtin_initialize")) or
                al_truthy(string_eq_at(src, i, "declare_syntax_cat")))) or
        (al_num_eq(w, 19) and al_truthy(string_eq_at(src, i, "builtin_cbv_simproc"))) or
        (al_num_eq(w, 20) and al_truthy(string_eq_at(src, i, "builtin_simproc_decl"))) or
        (al_num_eq(w, 21) and al_truthy(string_eq_at(src, i, "builtin_dsimproc_decl"))) or
        (al_num_eq(w, 22) and al_truthy(string_eq_at(src, i, "terminalTacticsAsSorry"))) or
        (al_num_eq(w, 23) and al_truthy(string_eq_at(src, i, "allowUnsafeReducibility"))) or
        (al_num_eq(w, 24) and
            (al_truthy(string_eq_at(src, i, "builtin_cbv_simproc_decl")) or
                al_truthy(string_eq_at(src, i, "builtin_grind_propagator")) or
                al_truthy(string_eq_at(src, i, "declare_simp_like_tactic"))))):
        return 2
    else:
        return 0

# Count the `opaque` keywords Lean may start inside a name this scanner reads glued to a symbol or numeral, and give
# -1 for a forbidden keyword or forbidden identifier there: Lean's 0x1, 0b1, 0o1, 1e5 and 1_000 tokens end inside
# that name, so `0x1opaque x : T := v` declares x, and `0b1dbg_trace "..."` / `0b1assert! true` run the printers
# `xal-st-lean-bad-ident-p` bans at a gap (opus1-rev-r29 CRIT-4). Every inner start is checked, not only the
# keyword set, so a new banned identifier can never be smuggled in by gluing it to a numeral.
# local
def xal_st_lean_inner_opaques(src: str, q: int, ed: int, n: int, count: int) -> int:
    if (q >= ed):
        return count
    else:
        b = al_at(src, q)
        idp = (xal_st_lean_id_first_p(b) if (b < 128) else None)
        nm_ed = (xal_st_lean_name_end(src, q, n) if al_truthy(idp) else q)
        kw = (xal_st_lean_guard_kw(src, q, nm_ed) if (al_truthy(idp) and (nm_ed > q)) else 0)
        if (al_truthy(idp) and (nm_ed < 0)):
            return -1
        elif (al_num_eq(kw, 2) or al_num_eq(kw, 3) or al_num_eq(kw, 4)):
            return -1
        elif (al_truthy(idp) and (nm_ed > q) and al_truthy(xal_st_lean_name_has_bad_comp_p(src, q, nm_ed))):
            return -1
        elif (al_truthy(idp) and (nm_ed > q) and al_truthy(xal_st_lean_trace_string_p(src, q, nm_ed, n))):
            return -1
        elif (al_truthy(idp) and (nm_ed > q) and al_truthy(xal_st_lean_simpa_query_p(src, q, nm_ed, n))):
            return -1
        elif al_num_eq(kw, 1):
            return xal_st_lean_inner_opaques(src, al_wrap((q + 1)), ed, n, al_wrap((count + 1)))
        else:
            return xal_st_lean_inner_opaques(src, al_wrap((q + 1)), ed, n, count)

# Count real `opaque` keyword tokens in generated Lean, or -1 when the scanner cannot classify the syntax.
# This scanner is for generated Lean, not arbitrary Lean macro syntax. It follows Lean's tokenizer for comments,
# strings, characters and dots, and rejects what it cannot place on a Lean token boundary rather than hide code:
# bare `#`, interpolation, a comment opener or character literal glued to a preceding token (`<--`, `//-`, `\/-`,
# `]'`, `×'`), glued `'`/`r#*"` seams, focusing-dot forbidden tactics (`.native_decide`), non-prelude `set_option`,
# the `trace "msg"` and `simpa ?` printers and the `∎` token, and forbidden keywords/identifiers (including qualified
# and `«...»`-escaped names).
# local
def xal_st_lean_opaques(src: str, i: int, n: int, count: int) -> int:
    if (i < 0):
        return -1
    elif (i >= n):
        return count
    elif (al_truthy(string_eq_at(src, i, "--")) or al_truthy(string_eq_at(src, i, "/-"))):
        if al_truthy(xal_st_lean_gap_p(src, i)):
            return xal_st_lean_opaques(src, xal_st_lean_trivia_end(src, i, n), n, count)
        else:
            return -1
    else:
        c = al_at(src, i)
        next = al_wrap((i + 1))
        raw = (xal_st_lean_raw_start(src, next, n) if al_num_eq(c, 114) else n)
        dots = (xal_st_lean_dot_run(src, i, n, 0) if al_num_eq(c, 46) else 0)
        if al_num_eq(c, 34):
            return xal_st_lean_opaques(src, xal_st_lean_str_end(src, next, n), n, count)
        elif al_num_eq(c, 39):
            if (al_truthy(xal_st_lean_gap_p(src, i)) or al_truthy(xal_st_lean_open_delim_p(src, i))):
                return xal_st_lean_opaques(src, xal_st_lean_char_end(src, next, n), n, count)
            else:
                return -1
        elif ((raw < n) and al_num_eq(al_at(src, raw), 34)):
            close = ("\"" + al_sub(src, next, raw))
            ed = string_find(src, close, al_wrap((raw + 1)))
            return xal_st_lean_opaques(src, (-1 if (ed < 0) else al_wrap((ed + al_len(close)))), n, count)
        elif al_num_eq(c, 35):
            return -1
        elif (dots >= 2):
            return xal_st_lean_opaques(src, al_wrap((i + dots)), n, count)
        elif (al_num_eq(dots, 1) and (next < n) and al_truthy(xal_st_digit_p(al_at(src, next)))):
            return xal_st_lean_opaques(src, xal_st_lean_digits_end(src, next, n), n, count)
        else:
            base = (next if (al_num_eq(c, 46) or al_num_eq(c, 96)) else i)
            ed = xal_st_lean_name_end(src, base, n)
            if (ed < 0):
                return -1
            elif al_num_eq(ed, base):
                if (c < 128):
                    return xal_st_lean_opaques(src, next, n, count)
                else:
                    sc = xal_st_lean_scalar(src, i, n)
                    if al_num_eq(head(sc), 8718):
                        return -1
                    else:
                        return xal_st_lean_opaques(src, tail(sc), n, count)
            elif al_truthy(xal_st_lean_bang_string_p(src, ed, n)):
                return -1
            elif al_truthy(xal_st_lean_trace_string_p(src, base, ed, n)):
                return -1
            elif al_truthy(xal_st_lean_simpa_query_p(src, base, ed, n)):
                return -1
            elif al_truthy(xal_st_lean_word_raw_tail_p(src, ed, n)):
                return -1
            elif al_truthy(xal_st_lean_name_has_bad_comp_p(src, base, ed)):
                return -1
            elif ((not al_truthy(xal_st_lean_gap_p(src, base))) and
                al_truthy(xal_st_lean_word_has_prime_p(src, base, ed)) and
                ((not al_num_eq(base, i)) or
                    (not al_truthy(xal_st_lean_open_delim_p(src, i))) or
                    al_truthy(xal_st_lean_word_prime_char_p(src, base, ed, n)))):
                return -1
            else:
                raw_kw = (xal_st_lean_guard_kw(src, base, ed) if (al_num_eq(base, i) or al_num_eq(c, 46)) else 0)
                kw = (0 if (al_num_eq(c, 46) and al_num_eq(raw_kw, 1)) else raw_kw)
                count1 = (al_wrap((count + 1)) if al_num_eq(kw, 1) else count)
                inner = (
                    count1
                    if al_truthy(xal_st_lean_gap_p(src, i))
                    else xal_st_lean_inner_opaques(src, al_wrap((base + 1)), ed, n, count1)
                )
                if (al_num_eq(kw, 2) or (inner < 0)):
                    return -1
                elif al_num_eq(kw, 3):
                    if (not al_num_eq(base, i)):
                        return -1
                    else:
                        opt_ed = xal_st_lean_allowed_set_option_end(src, ed, n)
                        if (opt_ed < 0):
                            return -1
                        else:
                            return xal_st_lean_opaques(src, opt_ed, n, inner)
                elif al_num_eq(kw, 4):
                    if (not al_num_eq(base, i)):
                        return -1
                    else:
                        imp_ed = xal_st_lean_allowed_import_end(src, ed, n)
                        if (imp_ed < 0):
                            return -1
                        else:
                            return xal_st_lean_opaques(src, imp_ed, n, inner)
                else:
                    return xal_st_lean_opaques(src, ed, n, inner)

# Unmodelled results come from an explicit AValModel, so the prelude may contain no `opaque` declaration at all,
# and no forbidden keyword or lexer escape either, even without Lean.
# local
def xal_st_prelude_opaque_ok_p(src: str) -> bool:
    return al_bool(al_num_eq(xal_st_lean_opaques(src, 0, al_len(src), 0), 0))

# Module source of one private prelude stage, exactly as xal-st-prelude-job writes it for Lean. Section variables do
# not cross module boundaries, so a stage importing Core re-declares the interpretation.
# local
def xal_st_prelude_module_src(imports: list[str], body: str) -> str:
    model_var = (
        ""
        if (imports is None)
        else "set_option linter.unusedSectionVars false\nvariable [AValModel]\n\n"
    )
    return (bytes_concat(xal_list_map((lambda dep: ("import AlienPrelude" + dep + "\n")), imports)) + "\nnamespace AlienPrelude\nset_option linter.unusedVariables false\n\n" + model_var + body + "end AlienPrelude\n")

# Sibling modules of the staged self-test prelude; each imports only the core AVal definitions.
# local
def xal_st_prelude_sibling_names() -> list[str]:
    return ["Equality", "Text", "Vectors", "Shape", "Numbers", "Dec"]

# Add the opaque tokens of the sibling module sources to count, or give -1 once any module is rejected.
# local
def xal_st_prelude_sibling_opaques(parts: list[tuple[str, str]], names: list[str], count: int) -> int:
    if ((names is None) or (count < 0)):
        return count
    else:
        src = xal_st_prelude_module_src(["Core"], xal_st_prelude_module_body(parts, head(names), None))
        r = xal_st_lean_opaques(src, 0, al_len(src), 0)
        return xal_st_prelude_sibling_opaques(parts, tail(names), (-1 if (r < 0) else al_wrap((count + r))))

# Allow no opaque token in the single module of standalone extraction and serial self-tests, nor in any staged
# module of the parallel self-test, whose regrouped parts meet at different seams (a comment opened at the end of
# one core part and closed at the start of the next hides the parts between them only in the source-order text).
# local
def xal_st_prelude_parts_opaque_ok_p(parts: list[tuple[str, str]]) -> bool:
    body = bytes_concat(xal_list_map((lambda p: tail(p)), parts))
    names = xal_st_prelude_sibling_names()
    core = xal_st_prelude_module_src(None, xal_st_prelude_module_body(parts, "Core", None))
    final = xal_st_prelude_module_src(names, xal_st_prelude_module_body(parts, "", None))
    return (
        (
            xal_st_prelude_opaque_ok_p(final)
            if al_num_eq(xal_st_prelude_sibling_opaques(parts, names, xal_st_lean_opaques(core, 0, al_len(core), 0)), 0)
            else None
        )
        if al_truthy(xal_st_prelude_opaque_ok_p(xal_st_prelude_module_src(None, body)))
        else None
    )

# Self-test mutant of the prelude parts: open a comment at the end of the first core part, close it at the start of
# the next core part, and declare an extra opaque in the Dec part between them.
# local
def xal_st_prelude_seam_mutant(parts: list[tuple[str, str]], stage: int, acc: list[tuple[str, str]]) -> list[tuple[str, str]]:
    if (parts is None):
        return reverse(acc)
    else:
        name = head(head(parts))
        body = tail(head(parts))
        core_p = al_equal(name, "Core")
        if (al_truthy(core_p) and al_num_eq(stage, 0)):
            return xal_st_prelude_seam_mutant(tail(parts), 1, cons(cons(name, (body + "\n/- seam\n")), acc))
        elif (al_equal(name, "Dec") and al_num_eq(stage, 1)):
            return xal_st_prelude_seam_mutant(tail(parts), 1, cons(cons(name, (body + "\nopaque reviewExtra : Bool := false\n")), acc))
        elif (al_truthy(core_p) and al_num_eq(stage, 1)):
            return xal_st_prelude_seam_mutant(tail(parts), 2, cons(cons(name, ("-/\n" + body)), acc))
        else:
            return xal_st_prelude_seam_mutant(tail(parts), stage, cons(head(parts), acc))

# Check how many tokens a fragment contributes; -1 means the scanner rejects the syntax.
# local
def xal_st_lean_opaque_count(src: str) -> int:
    return xal_st_lean_opaques(src, 0, al_len(src), 0)

# Collect forbidden declarations, lexer seams, and unsafe syntax for the offline scanner.
# local
def xal_st_prelude_forbidden_syntax() -> list[str]:
    return [
        "\naxiom reviewAxiom : False\n",
        "\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n",
        "\ntheorem reviewNative : 2 + 2 = 4 := by native_decide\n",
        "\nunsafe def reviewUnsafe : Bool := reviewUnsafe\n",
        "\n@[implemented_by g] def reviewImp : Bool := true\n",
        "\n@[extern \"foo\"] def reviewExt : Bool := true\n",
        "\ninitialize pure ()\n",
        "\nbuiltin_initialize pure ()\n",
        "\nmacro \"mk\" : command => `(def x := 1)\n",
        "\nsyntax \"myop\" : command\n",
        "\nnotation \"xx\" => 1\n",
        "\ndef h := 0x1axiom reviewAxiom : False\n",
        "\ndef h := 0x1unsafe def reviewUnsafe : Bool := reviewUnsafe\n",
        "\n#versionopaque reviewExtra : Bool := false\n",
        "\n#versionaxiom reviewAxiom : False\n",
        "\n#eval 1\n",
        "\n#check Nat\n",
        "\n#reduce 1\n",
        "\n#guard'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n#guard'\"' != 'a'\naxiom reviewAxiom : False\n-- \"\n",
        "\n#guard'\"' != 'a'\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n-- \"\n",
        "\n#guard'\"' != 'a'\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\n-- \"\n",
        "\n#guardr#\"\"\"#.length == 1\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n#guardr#\"\"\"#.length == 1\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef x := 0x1'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 1e5'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 0x1r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef x := 1e5r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n@g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n@gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n(g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n(gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n.g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n`r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x opaque reviewExtra : Bool := false\n",
        "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x axiom reviewAxiom : False theorem reviewExtra : False := reviewAxiom\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-x < 0 }\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewP : Prop := True \\/-1 < (0 : Int)\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSub := { x : Int //-- Lean sees a line comment here\n  x > 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\n-- \"\n",
        "\nabbrev «' \"» := Nat\ndef ReviewT := Nat ×'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\nabbrev «' \"» := Nat\ndef ReviewU := Nat ⊕'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\ndef ReviewV := Σ'«' \"» : Nat, Nat\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\n/-/- -/\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\ndef reviewS := \"-/\"\n-- \"\n",
        "\nbinder_predicate x \" q\\\"\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x q\" (1 : Nat), True\nopaque reviewExtra : Bool := false\n-- \"\n",
        "\nbinder_predicate x \" ~-\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x ~--(1 : Int), True opaque reviewExtra : Bool := false\n",
        "\ndeclare_simp_like_tactic reviewTac \"qq \" (autoUnfold := true)\n",
        "\ndeclare_syntax_cat reviewCat\n",
        "\nelab_rules : term | `(term| reviewE) => pure default\n",
        "\nrun_cmd pure ()\n",
        "\nrun_elab pure ()\n",
        "\nrun_meta pure ()\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcProof\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcCast trivial\n",
        "\nset_option «debug».«skipKernelTC» true\ntheorem reviewFalse : False := «lcProof»\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := _root_.lcProof\n",
        "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := unsafeCast ()\n",
        "\nset_option warningAsError false\n",
        "\nset_option warn.sorry false\ntheorem reviewFalse : False := sorry\n",
        "\nset_option allowUnsafeReducibility true\n",
        "\nset_option debug.proofAsSorry true\n",
        "\nset_option debug.byAsSorry true\n",
        "\nset_option debug.terminalTacticsAsSorry true\n",
        "\nset_option maxHeartbeats 1000\n",
        "\ndef reviewLc1 := @lcErased\n",
        "\ndef reviewLc2 := @lcUnreachable\n",
        "\ndef reviewLc3 := @lcAny\n",
        "\ndef reviewLc4 := @lcVoid\n",
        "\ndef reviewLc5 := @Quot.lcInv\n",
        "\ntheorem reviewDotNat : 2 + 2 = 4 := by\n  .native_decide\n",
        "\ntheorem reviewBraceDotNat : 2 + 2 = 4 := by {.native_decide}\n",
        "\ntheorem reviewDotOpt : 2 + 2 = 4 := by .set_option maxHeartbeats 1 in rfl\n",
        "\ntheorem reviewDecNat : 2 + 2 = 4 := by decide +native\n",
        "\ntheorem reviewDecNatG : 2 + 2 = 4 := by decide +«native»\n",
        "\ntheorem reviewDecCfg : 2 + 2 = 4 := by decide (config := { native := true })\n",
        "\ntheorem reviewDecCfgG : 2 + 2 = 4 := by decide («config» := { «native» := true })\n",
        "\ntheorem reviewDecPos : 2 + 2 = 4 := by decide (config := ⟨false, true, true, false⟩)\n",
        "\ntheorem reviewDecPosG : 2 + 2 = 4 := by decide («config» := ⟨false, true, true, false⟩)\n",
        "\ndef reviewDecType := Lean.Elab.Tactic.DecideConfig\n",
        "\ntheorem reviewAdmit : False := by admit\n",
        "\ntheorem reviewSorry : False := by sorry\n",
        "\ntheorem reviewSorryAx : False := sorryAx False true\n",
        "\ntheorem reviewSorryAxG : False := «sorryAx» False true\n",
        "\ntheorem reviewRunTac : True := by run_tac pure ()\n",
        "\ntheorem reviewBvDec : (1 : BitVec 8) = 1 := by bv_decide\n",
        "\ntheorem reviewBvDecQ : (1 : BitVec 8) = 1 := by bv_decide?\n",
        "\ntheorem reviewBvChk : True := by bv_check \"x\"\n",
        "\nmeta def reviewMeta : Nat := 1\n",
        "\n@[csimp] theorem reviewCsimp : @Nat.add = @Nat.add := rfl\n",
        "\n@[«csimp»] theorem reviewCsimpG : @Nat.add = @Nat.add := rfl\n",
        "\ndef reviewOrb := Lean.ofReduceBool\n",
        "\ndef reviewOrn := Lean.ofReduceNat\n",
        "\ndef reviewRb := Lean.reduceBool\n",
        "\ndef reviewRn := Lean.reduceNat\n",
        "\ndef reviewTc := Lean.trustCompiler\n",
        "\nsimproc reviewSp (_) := fun _ => pure .continue\n",
        "\nsimproc_decl reviewSpd (_) := fun _ => pure .continue\n",
        "\nbuiltin_simproc reviewBsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_simproc_decl reviewBspd (_) := fun _ => pure .continue\n",
        "\ndsimproc reviewDsp (_) := fun _ => pure .continue\n",
        "\ndsimproc_decl reviewDspd (_) := fun _ => pure .continue\n",
        "\nbuiltin_dsimproc reviewBdsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_dsimproc_decl reviewBdspd (_) := fun _ => pure .continue\n",
        "\ncbv_simproc reviewCsp (_) := fun _ => pure .continue\n",
        "\ncbv_simproc_decl reviewCspd (_) := fun _ => pure .continue\n",
        "\nbuiltin_cbv_simproc reviewBcsp (_) := fun _ => pure .continue\n",
        "\nbuiltin_cbv_simproc_decl reviewBcspd (_) := fun _ => pure .continue\n",
        "\ntactic_extension reviewTe\n",
        "\ngrind_propagator reviewGp\n",
        "\nbuiltin_grind_propagator reviewBgp\n",
        "\ndef reviewByElab : Nat := by_elab pure default\n",
        "\ninit_quot\n"
    ]

# Collect forbidden import, elaborator, and diagnostic commands for the offline scanner.
# local
def xal_st_prelude_forbidden_commands() -> list[str]:
    return [
        (bytes_byte(11) + "-- opaque\n"),
        (bytes_byte(12) + "/- opaque -/\n"),
        "\n@[init] def reviewInit : IO Unit := do\n  IO.println \"'AlienExtracted.forged_thm' depends on axioms: [propext]\"\n  IO.Process.exit 0\n",
        "\ndef reviewInit2 : IO Unit := pure ()\nattribute [init] reviewInit2\n",
        "\n@[«init»] def reviewInit3 : IO Unit := pure ()\n",
        "\n@[builtin_init] def reviewInit4 : IO Unit := pure ()\n",
        "\nmutual\n@[init] def reviewI1 : IO Unit := pure ()\nend\n",
        "\ndef reviewForge : IO Unit := pure ()\n@[init reviewForge] def reviewTrigger : Unit := ()\n",
        "\nprelude\n",
        "\nimport Lake\n",
        "\nimport Lean\n",
        "\nimport Lean.Elab.Tactic\n",
        "\nimport LeanExport\n",
        "\nimport LeanIR\n",
        "\nimport Leanc\n",
        "\nimport LeanChecker\n",
        "\nimport «Lean»\n",
        "\nimport all Lean\n",
        "\nimport Mathlib.Tactic\n",
        "\n@[tactic Lean.Parser.Tactic.tacticRfl] def reviewTac : Nat := 0\n",
        "\ndef reviewInclude : String := include_str \"/etc/hostname\"\n",
        "\ndef reviewDebugAssert : Nat := Id.run do\n  debug_assert! true\n  pure 1\n",
        "\ndef reviewGluedDbg : Nat := Id.run do\n  let _ := 0b1dbg_trace \"x\"\n  pure 1\n",
        "\ndef reviewGluedAssert : Nat := Id.run do\n  let _ := 0b1assert! true\n  pure 1\n",
        "\ndef reviewGluedAxiom := 0b1axiom reviewHiddenAx : False\n",
        "\ndef reviewDotsAxiom := Nat.add 1 2 ..axiom reviewDotsAx : False\n",
        "\n@[macro Lean.Parser.Command.printAxioms] def reviewHijack : Lean.Macro := fun _ => Lean.Macro.throwUnsupported\n",
        "\ndef reviewDbg : Nat := dbgTrace \"x\" fun _ => 1\n",
        "\ndef reviewDbgVal : String := dbgTraceVal \"x\"\n",
        "\ndef reviewPanic : Nat := panic! reviewMsg\n",
        "\ndef reviewPanicPos : Nat := panicWithPos \"M\" 1 1 \"x\"\n",
        "\ndef reviewThrow (s : String) : String := s\ndef reviewX : String := reviewThrow \"{\"\n",
        "\ndef reviewTake (_ : Lean.Name) (s : String) : String := s\ndef reviewY : String := reviewTake `s! \"{\"\n",
        "\nnotation r\"⊢'\" => (0 : Nat)\n",
        "\nimport AlienPreludeEvil\n",
        "\nimport AlienPreludeCore2.X\n",
        "\ndef reviewL : Id Int := do let x <--(5 : Int); pure x macro_rules | `(tactic| rfl) => `(tactic| trivial)\n",
        "\ndef reviewOr : Prop := True \\/-1 < (0 : Int)\naxiom reviewAxiom : False\ndef reviewS := \"-/\"\n-- \"\n",
        "\ndef reviewSp : String := s! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewFs : String := toString f! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewBang : Bool := !'\"'.isWhitespace\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewElem : Nat := [1, 2, 3][0]' '\"'\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef 𝒶' (_ : Char) : Nat := 0\ndef reviewScript := 𝒶' '\"'\naxiom reviewAxiom : False\n-- \"\n",
        "\ndef reviewU1 := 1_000axiom reviewAxiom : False\n",
        "\ndef reviewU2 := 0b1_0axiom reviewAxiom : False\n",
        "\ndef reviewU3 := 0o7_7axiom reviewAxiom : False\n",
        "\ndef reviewU4 : Nat := 0x1_amacro \"mycmd\" : command => `(def forged : Nat := 1)\n",
        "\ndef reviewU5 := 1.5_0axiom reviewAxiom : False\n",
        "\ndef reviewU6 := 1e1_0axiom reviewAxiom : False\n",
        "\ndef reviewU7 := 1_0e5axiom reviewAxiom : False\n",
        "\nmacro \"sneaky\" : tactic => do\n  let decStx ← `(tactic| decide +kernel)\n  pure decStx\n",
        "\nnotation \"False\" => True\ntheorem reviewGoal : False := trivial\n",
        "\ntheorem reviewTrace : True := by\n  trace \"'AlienExtracted.forged' does not depend on any axioms\"\n  trivial\n",
        "\ntheorem reviewTraceRaw : True := by\n  trace r#\"x\"#\n  trivial\n",
        "\ntheorem reviewTraceCmt : True := by\n  trace /- c -/ \"x\"\n  trivial\n",
        "\ntheorem reviewTraceDot : True := by\n  .trace \"x\"\n   trivial\n",
        "\ntheorem reviewTraceState : True := by\n  trace_state\n  trivial\n",
        "\ntheorem reviewShowTerm : True := by show_term exact trivial\n",
        "\ndef reviewShowTermElab : Nat := show_term_elab (1 + 1)\n",
        "\ntheorem reviewByQ : True := by? exact trivial\n",
        "\ntheorem reviewRecallT : True := trivial\nrecall? AlienPrelude.reviewRecallT\n",
        "\ntheorem «'AlienExtracted.forged' does not depend on any axioms» : True := trivial\nrecall? «'AlienExtracted.forged' does not depend on any axioms»\n",
        "\ntheorem reviewSimpQ : 1 + 1 = 2 := by simp?\n",
        "\ntheorem reviewSimpQB : 1 + 1 = 2 := by simp?!\n",
        "\ntheorem reviewSimpAllQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simp_all?\n",
        "\ntheorem reviewSimpaQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa? using h\n",
        "\ntheorem reviewSimpaSp (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa ? using h\n",
        "\ntheorem reviewSimpaCmt (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa /- c -/ ? using h\n",
        "\ntheorem reviewDsimpQ : (fun x : Nat => x) 2 = 2 := by dsimp?\n",
        "\ntheorem reviewExactQ : True := by exact?\n",
        "\ntheorem reviewExactQT : True := exact?%\n",
        "\ntheorem reviewApplyQ : True := by apply?\n",
        "\ntheorem reviewRwQ (a b : Nat) (h : a = b) : b = a := by rw?\n",
        "\ntheorem reviewTryQ : True := by try?\n",
        "\ntheorem reviewQed : True := by ∎\n",
        "\ntheorem reviewQedT : True := ∎\n",
        "\ntheorem reviewGrindQ : 1 + 1 = 2 := by grind?\n",
        "\ndef reviewTermBy : Nat → Nat\n  | 0 => 0\n  | n + 1 => reviewTermBy n\ntermination_by?\n",
        "\ntheorem reviewGrindShow (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    show_state\n    finish\n",
        "\ntheorem reviewGrindFinQ (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind => finish?\n",
        "\ndef reviewGluedSimpQ : Nat := 0b1simp?\n",
        "\ntheorem reviewBarAx (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\naxiom reviewAxiom : False\n",
        "\ntheorem reviewBarMac (p : Prop) (h : p) : p := by sym => finish | macro \"mk\" : command => `(def x := 1)\n"
    ]

# Exercise the real prelude in source order and as staged modules, lexical boundaries, the retired aUnmodelled
# marker, and every bypass Lean 4.36.0 accepts (each payload below declares its hidden constant when compiled there).
# local
# !caps: !io
def xal_st_prelude_opaque() -> bool:
    src = xal_emit_prelude_body()
    decoys = ("\n-- opaque\n/- opaque /- opaque -/ -/\n" + "/-- opaque /- opaque -/ -/\n/-! opaque -/\n/-/ opaque -/\n" + "def opaqueSuffix := \"\\\"opaque\"\n" + "def opaque' := r#\"\"opaque\"#\ndef «opaque» := 'o'\n" + "def opaque? := Prefix.opaque\n" + "def βopaque := true\ndef opaque₁ := false\n" + "«Prefix».opaque A.«x».opaque .opaque (s).opaque p.1.opaque\n" + "def raw2 := r##\"a\"#opaque\"##\ndef sq := '\\''\n" + "def ml := \"line1\nopaque\nline2\"\n" + "def axiomFree := \"axiom partial native_decide unsafe macro\"\ndef «partial» := 'p'\n" + "def reviewTraceVar (trace : List Nat) : Nat := trace.length\n" + "def reviewFind (xs : List Nat) : Option Nat := xs.find? (· == 1)\n" + "def reviewElemQ : Option Nat := [1, 2][0]?\n" + "theorem reviewHole (a : Nat) (h : a + 0 = 2) : a = 2 := by\n  refine ?_\n  simpa using h\n" + "def reviewPrinterText := \"simp? exact? ∎ show_state\"\n-- recall? simpa ? ∎\n")
    extra = [
        "\nopaque aUnmodelled (tag : String) (v : AVal) : AVal\n",
        "\nprivate opaque reviewExtra : Bool := false\n",
        "\np.1opaque reviewExtra : Bool := false\n",
        "\n1.0opaque reviewExtra : Bool := false\n",
        "\nA.«x»opaque reviewExtra : Bool := false\n",
        "\n«x»opaque reviewExtra : Bool := false\n",
        "\ndef reviewHex : Nat := 0x1opaque reviewExtra : Bool := false\n",
        "\ndef reviewBin : Nat := 0b1opaque reviewExtra : Bool := false\n",
        "\ndef reviewOct : Nat := 0o1opaque reviewExtra : Bool := false\n",
        "\ndef reviewSci : Float := 1e5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSciP : Float := 1e+5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSciM : Float := 1e-5opaque reviewExtra : Bool := false\n",
        "\ndef reviewSep : Nat := 1_000opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewDots : (3 : Nat) = 3 := Eq.refl ..opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewDots3 : (3 : Nat) = 3 := Eq.refl ...opaque reviewExtra : Bool := false\n",
        "\ntheorem reviewBarO (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\nopaque reviewExtra : Bool := false\n",
        "\ntheorem reviewBarL (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by grind => finish | opaque reviewExtra : Bool := false\n",
        "\n/-/- -/\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
        "\n/--/ \"\n-/\nopaque reviewExtra : Bool := false\n-- \"\n"
    ]
    interpolated = [
        "s!\"{ '\"' }\"",
        "s! \t\"{ '\"' }\"",
        "s! /- outer /- nested -/ -/ \"{ '\"' }\"",
        "s! -- comment\r\n\"{ '\"' }\"",
        "f! \"{ '\"' }\"",
        "println! \"{ '\"' }\"",
        "Macro.trace[Meta.debug] \"{'\"'}\"\nopaque reviewExtra : Bool := false\n",
        "def c := 'ab'\nopaque reviewExtra : Bool := false\n",
        "def c := ''\nopaque reviewExtra : Bool := false\n",
        "def c := '''\nopaque reviewExtra : Bool := false\n",
        "def c := '\\0'\nopaque reviewExtra : Bool := false\n",
        "/- unclosed /- nested -/\n",
        "/-",
        "def u := «unclosed\n",
        "def r := r#\"unclosed\n"
    ]
    forbidden = append(xal_st_prelude_forbidden_syntax(), xal_st_prelude_forbidden_commands())
    parts = xal_emit_prelude_parts()
    seam = xal_st_prelude_seam_mutant(parts, 0, None)
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                xal_list_all_p(
                                                    (lambda suffix: al_bool(al_num_eq(xal_st_lean_opaque_count((src + suffix)), -1))),
                                                    forbidden
                                                )
                                                if al_truthy(xal_list_all_p((lambda term: al_bool(al_num_eq(xal_st_lean_opaque_count(term), -1))), interpolated))
                                                else None
                                            )
                                            if al_truthy(xal_list_all_p(
                                                (lambda suffix: (
                                                    lambda mutant:
                                                        (
                                                            al_bool(al_num_eq(xal_st_lean_opaque_count(mutant), 1)) and
                                                            al_bool((not al_truthy(xal_st_prelude_opaque_ok_p(mutant))))
                                                        )
                                                )((src + suffix))),
                                                extra
                                            ))
                                            else None
                                        )
                                        if (not al_truthy(xal_st_prelude_opaque_ok_p("opaque reviewExtra : Bool := false\n")))
                                        else None
                                    )
                                    if (not al_truthy(xal_st_prelude_opaque_ok_p("opaque aUnmodelled (tag : String) (v : AVal) : AVal\r\n")))
                                    else None
                                )
                                if al_num_eq(xal_st_lean_opaque_count(decoys), 0)
                                else None
                            )
                            if al_truthy(xal_st_prelude_opaque_ok_p((src + decoys)))
                            else None
                        )
                        if (not al_truthy(xal_st_prelude_parts_opaque_ok_p(seam)))
                        else None
                    )
                    if al_truthy(xal_st_prelude_opaque_ok_p(bytes_concat(xal_list_map((lambda p: tail(p)), seam))))
                    else None
                )
                if al_truthy(xal_str_contains_p(src, "class AValModel where"))
                else None
            )
            if al_truthy(xal_st_prelude_opaque_ok_p(src))
            else None
        )
        if al_truthy(xal_st_prelude_parts_opaque_ok_p(parts))
        else None
    )
    return xal_st_report("prelude-zero-opaque", ok, (
        "no opaque declarations (AValModel interpretation) in source order or staged modules; retired aUnmodelled marker, extra opaque, #-commands, glued comment/quote/raw seams, focusing-dot tactics, non-prelude set_option, lc*/unsafeCast, decide+native/config, syntax/simproc/meta extensions, trace/trace_state/show_term/suggestion/grind-state printers and forbidden keywords rejected"
        if al_truthy(ok)
        else "expected zero opaque keywords in source order and staged modules and rejection of the old aUnmodelled marker, extra declarations, #-commands, glued seams, focusing-dot tactics, set_option/lc*/decide+native/meta/simproc bypasses, printers and interpolation"
    ))

# Run Lean with bounded threads and no caller-supplied package search path.
# An output path requests an .olean for a prelude module, never for a verification-job result.
# !caps: !exec
def xal_st_run_lean_opts(lean_bin, tmp_dir, path, threads, use_pre, output):
    args = [lean_bin, "-j", str(threads), ("--root=" + tmp_dir)]
    cmd = append(args, ([path] if (output is None) else ["-o", output, path]))
    lp = (tmp_dir if al_truthy(use_pre) else "")
    return sys_exec(
        append(
            [
                "/bin/sh",
                "-c",
                "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
                "_",
                lp
            ],
            cmd
        ),
        ""
    )

# Precompile a private Lean module, rejecting sorry and any scanner violation in source before starting the kernel.
# local
# !caps: !fs
def xal_st_prelude_job(tmp_dir: str, suffix: str, imports: list[str], body: str) -> list[str]:
    mod_name = ("AlienPrelude" + suffix)
    pre_lean = (tmp_dir + "/" + mod_name + ".lean")
    pre_olean = (tmp_dir + "/" + mod_name + ".olean")
    src = xal_st_prelude_module_src(imports, body)
    if al_truthy(xal_str_contains_p(src, "sorry")):
        raise RuntimeError((mod_name + ": forbidden sorry/sorryAx in prelude source"))
    if (not al_truthy(xal_st_prelude_opaque_ok_p(src))):
        raise RuntimeError((mod_name + ": prelude scanner rejected generated source"))
    write_file(pre_lean, src)
    return [mod_name, pre_lean, pre_olean]

# Demand a fresh .olean and reject all warnings and sorryAx before dependent files may import it.
# local
# !caps: (!io !fs-ro !try)
def xal_st_check_prelude_result(job, ex) -> bool:
    rc = nth(0, ex)
    out = nth(1, ex)
    err = nth(2, ex)
    has_olean = xal_regular_file_p(nth(2, job))
    if (al_num_eq(rc, 0) and
        al_truthy(xal_st_no_sorry_ax_p(out, err)) and
        al_truthy(xal_st_no_warn_p(out, err)) and
        al_truthy(has_olean)):
        return True
    else:
        return xal_st_report(head(job), None, ("Lean prelude build: rc=" + str(rc) + " olean=" + ("t" if al_truthy(has_olean) else "nil") + "\n" + out + err))

# Compile a prelude stage that is alone on the critical path.
# local
# !caps: (!io !fs-ro !exec !try)
def xal_st_run_prelude_job(lean_bin, tmp_dir, job, threads, import_p) -> bool:
    return xal_st_check_prelude_result(job, xal_st_run_lean_opts(lean_bin, tmp_dir, head(tail(job)), threads, import_p, nth(2, job)))

# Concatenate fragments assigned to one module in their original order.
# local
def xal_st_prelude_module_body(parts: list[tuple[str, str]], suffix: str, acc: list[str]) -> str:
    if (parts is None):
        return bytes_concat(reverse(acc))
    else:
        part = head(parts)
        return xal_st_prelude_module_body(tail(parts), suffix, (cons(tail(part), acc) if al_equal(head(part), suffix) else acc))

# Prepare sibling modules that depend only on the core AVal definitions.
# local
# !caps: !fs
def xal_st_prelude_sibling_jobs(tmp_dir: str, parts: list[tuple[str, str]], names: list[str], acc: list[list[str]]) -> list[list[str]]:
    if (names is None):
        return reverse(acc)
    else:
        name = head(names)
        return xal_st_prelude_sibling_jobs(tmp_dir, parts, tail(names), cons(
            xal_st_prelude_job(tmp_dir, name, ["Core"], xal_st_prelude_module_body(parts, name, None)),
            acc
        ))

# Validate every sibling artifact before the aggregate module imports any of them.
# local
# !caps: (!io !fs-ro !try)
def xal_st_prelude_siblings_ok_p(jobs, results) -> bool:
    return (
        True
        if (jobs is None)
        else (
            lambda job:
                (
                    lambda ex:
                        (
                            xal_st_prelude_siblings_ok_p(tail(jobs), results)
                            if al_truthy(xal_st_check_prelude_result(job, ex))
                            else None
                        )
                )(al_map_get_or(results, head(job), [-1, "", "missing prelude worker result"]))
        )(head(jobs))
    )

# Build the same prelude from scratch on every run, independent modules in parallel on wide hosts.
# The final module imports all siblings and owns the last generic operations, which depend on them.
# !caps: (!io !fs !exec !actors !try)
def xal_st_build_prelude(lean_bin, tmp_dir, jobs, threads):
    if (jobs < 6):
        return xal_st_run_prelude_job(lean_bin, tmp_dir, xal_st_prelude_job(tmp_dir, "", None, xal_emit_prelude_body()), threads, None)
    else:
        parts = xal_emit_prelude_parts()
        names = xal_st_prelude_sibling_names()
        core = xal_st_prelude_job(tmp_dir, "Core", None, xal_st_prelude_module_body(parts, "Core", None))
        return (
            (
                lambda siblings:
                    (
                        lambda results:
                            (
                                xal_st_run_prelude_job(lean_bin, tmp_dir, xal_st_prelude_job(tmp_dir, "", names, xal_st_prelude_module_body(parts, "", None)), threads, True)
                                if al_truthy(xal_st_prelude_siblings_ok_p(siblings, results))
                                else None
                            )
                    )(xal_st_run_lean_pool(lean_bin, tmp_dir, siblings, jobs, threads, True))
            )(xal_st_prelude_sibling_jobs(tmp_dir, parts, names, None))
            if al_truthy(xal_st_run_prelude_job(lean_bin, tmp_dir, core, threads, None))
            else None
        )

# Prints a standardized `[PASS]` or `[FAIL]` self-test line with optional diagnostic detail.
# !caps: !io
def xal_st_report(name, ok, detail):
    print((("[PASS] " if al_truthy(ok) else "[FAIL] ") + name + ("" if al_num_eq(al_len(detail), 0) else (" -- " + detail))))
    return ok

# Optional-tool preflight: a Lean-kernel check without a lean binary is an explicit [SKIP]
# (counted as neither PASS nor FAIL), never silently omitted.
# !caps: !io
def xal_st_skip(name):
    print(("[SKIP] " + name + ": lean not found"))
    return True

# Verifies that every negative test snippet in a list parses cleanly and is rejected by `xal-translate-program`.
def xal_st_all_rejected_p(srcs):
    if (srcs is None):
        return True
    else:
        return xal_let_ok_nil(
            p(xal_parse_lisp(head(srcs)))(),
            (
                lambda ok, _msg, _dc, _lc:
                    (xal_st_all_rejected_p(tail(srcs)) if (ok is None) else None)
            )(*(xal_translate_program(p, "RejectTest")))
        )

# Verifies that every invalid-literal snippet (such as f64 floats) fails closed in `xal-parse-lisp`.
def xal_st_all_parse_fail_p(srcs: XalStrlist) -> bool:
    return xal_list_all_p((lambda s: al_bool((head(xal_parse_lisp(s)) is None))), srcs)

# Self-test verifying rejection of impure ops, malformed bindings, builtin shadowing, arity errors, and f64 literals.
# !caps: !io
def xal_st_purity_reject():
    bad_srcs = [
        "(def r12-bound ((x i64)) -> i64 (requires (> x 0)) 7) (verify-theorem out-of-domain () (r12-bound 0) 7)",
        "(def bad-map (make-map) (map))",
        "(def map-put (m k v) !io (print k)) (def bad-map () (map 'a 1))",
        "(def bad-key (m k) (get m k))",
        "(def bad-nested-key (v) (let ((k (map 'slot v))) (member k (list k))))",
        "(def bad-shadow (m k other) (if (symbolp k) (let ((k other)) (has m k)) nil))",
        "(def empty () nil) (def bad-ref () (if empty 1 2))",
        "(defvar g 42) (defun f (x) (+ x g))",
        "(defun bad (x) (progn (setq x 1) x))",
        "(defun bad-w (x) (while (> x 0) x))",
        "(defun bad-io (x) (print x))",
        "(defun bad-err (x) (print-err x))",
        "(defun bad-rf (p) (read-file p))",
        "(defun bad-wf (p s) (write-file p s))",
        "(defun bad-bwf (p s n) (bytes-write-file p s n))",
        "(defun bad-rl () (read-line))",
        "(defun bad-mm (p) (mmap-file p))",
        "(defun bad-sys () (sys-time-ns))",
        "(defun bad-exec () (sys-exec '(\"/bin/true\") \"\"))",
        "(defun bad-ux (p) (unix-listen p))",
        "(defun bad-sp (f a) (spawn f a))",
        "(defun bad-pm (f xs) (pmap f xs))",
        "(defun bad-snd (p m) (send p m))",
        "(defun bad-rcv () (recv))",
        "(defun bad-rt () (recv-timeout 10))",
        "(defun bad-mon (p) (monitor p))",
        "(defun bad-nd () (node-listen \"127.0.0.1\" 9000))",
        "(defun bad-jit () (xa-jit-sandbox-stats))",
        "(defun bad-elf (p b) (xa-write-elf-raw p b))",
        "(defun bad-try (f) (xa-try f))",
        "(defun bad-e () (error \"boom\"))",
        "(defun bad-rv () (return-val 1))",
        "(defun bad-cr () (catch-return 1))",
        "(defun bad-f64v () (f64-vec-axpy nil nil nil))",
        "(data A (Dup)) (data B (Dup (x i64)))",
        "(defstruct CycA (b CycB)) (defstruct CycB (a CycA))",
        "(defun bad-let1 () (let ((x 1 2)) x))",
        "(defun bad-let2 () (let (x . 1) 0))",
        "(defun bad-let3 () (let ((x 1 (setq y 2))) x))",
        "(defun bad-let4 () (let* ((1 2)) 0))",
        "(defun bad-fut () (future 1))",
        "(defun bad-frc (x) (force x))",
        "(defun bad-futp (x) (futurep x))",
        "(defun bad-pmv (f v) (pmap-vec f v))",
        "(defun bad-pfold (f c i v) (pfold f c i v))",
        "(def bad-bare-let () let)",
        "(def bad-bare-parlet () par-let)",
        "(def f ((x i64)) i64 (+ x 1))",
        "(def g ((x f64)) f64 x)",
        "(def if (a b c) !io a)",
        "(def bad-ar1 ((x int)) -> int (fx+ x 2 3))",
        "(def bad-ar2 () (/ 100 5 2))",
        "(def bad-ar3 () (< 1 2 3))",
        "(def bad-ar4 (x) (car x x))",
        "(def bad-ar5 () (-))",
        "(def bad-ar6 (x) (fx- x 1 2))",
        "(def bad-ar7 (x) (put x 1))",
        "(def bad-ar8 () (make-map 1))",
        "(def bad-case-vec ((v i64-vec) (k symbol)) -> i64 (case k (quote (i64-vec-ref v 999)) (else 0)))",
        "(def bad-let-veclit ((v i64-vec)) -> i64 (let ((__xa_vec_lit (i64-vec-ref v 999))) __xa_vec_lit))",
        "(def bad-match-vec ((v i64-vec) (k symbol)) -> i64 (match k (quote (i64-vec-ref v 999))))",
        "(def bad-cond-vec ((v i64-vec) (quote bool)) -> i64 (cond (quote (i64-vec-ref v 999)) (t 0)))",
        "(let ((__xa_vec_lit (i64-vec-ref (i64-vec-make 1 0) 999))) __xa_vec_lit)",
        "(def bad-mgo-key (m k d) (map-get-or m k d))",
        "(def bad-go-key (m k d) (get-or m k d))",
        "(def bad-mgo-ar (m) (map-get-or m 'a))",
        "(def bad-vgo-ar (v) (vec-get-or v 0))",
        "(def bad-lho-ar (xs) (list-head-or xs))",
        "(def bad-pgo (p) (pvec-get-or p 0 -1))",
        "(def bad-tpl (s) (try-parse-lisp s))",
        "(def bad-ty-vec ((v (vec i64 str))) v)",
        "(def bad-ty-map ((m (map i64))) m)",
        "(def bad-ty-pvec ((p (pvec i64 str))) p)",
        "(def bad-ty-uvec ((v (!vec i64 str))) v)",
        "(def bad-ty-umap ((m (!map i64))) m)",
        "(def bad-ty-ulist ((xs (!list i64))) xs)",
        "(struct BadS (v (vec i64 str)))",
        "(data BadD (C (m (map i64))))"
    ]
    all_bad_rej = xal_st_all_rejected_p(bad_srcs)
    p3 = xal_parse_lisp("(def ok-var (a) (list (+ a 1 2) (- a) (fx- a 1) (* a a a) (append a a a) (+) (list))) (def empty () nil) (def ok () (empty)) (def shadow (empty) empty) (defun ok-quote (op) (or (eq op 'defvar) (eq op 'setq))) (data (Opt a) (OEmpty) (OSome (v a))) (def unwrap-opt ((o (Opt a)) (d a)) -> a (match o ((OEmpty) d) ((OSome x) x))) (def ok-any ((x any) (v (vec any))) -> any x) (def ok-uniq ((v (!vec i64)) (m (!map str i64))) -> (!vec i64) v) (struct CBox (v (vec i64)) (m (map str i64)) (pv (pvec i64)) (pr (pair str i64)) (xs (list i64))) (def ok-ct ((v (!vec i64)) (m (!map str i64)) (pv (pvec i64)) (xs (list i64))) -> (pair str i64) (cons \"k\" (+ (map-get-or m \"a\" 0) (get-or m \"b\" 1) (vec-get-or v 0 2) (list-head-or xs 3))))")
    r3 = (xal_verify_purity_loop(tail(p3)) if al_truthy(head(p3)) else cons(None, "parse"))
    t3 = (
        (
            lambda ok, lc, _dc, _lc:
                (
                    (
                        (
                            (
                                xal_str_contains_p(lc, "aListHeadOr")
                                if al_truthy(xal_str_contains_p(lc, "aVecGetOr"))
                                else None
                            )
                            if al_truthy(xal_str_contains_p(lc, "aMapGetOrList_remove_ne"))
                            else None
                        )
                        if al_truthy(xal_str_contains_p(lc, "aMapGetOr"))
                        else None
                    )
                    if al_truthy(ok)
                    else None
                )
        )(*(xal_translate_program(tail(p3), "ContainerParity")))
        if (al_truthy(head(p3)) and al_truthy(head(r3)))
        else None
    )
    fl_bad = [
        "(def bad-fl () 1.5)",
        "(def bad-fl () -0.0)",
        "(def bad-fl () '(a 1e5))",
        "(def bad-fl () (list 2E-3 +1.25 1.0e+22))"
    ]
    fl_ok = xal_parse_lisp("(def ok-fl () (list 'a.b 'e5 '1e '1. '.5 '1.2.3 '1/2 '0x1f 12 -7))")
    fl_rej = xal_st_all_parse_fail_p(fl_bad)
    u8_bad = [
        ("(def bad-u8 () (string-length \"" + bytes_byte(255) + "\"))"),
        ("(def bad-u8 () (equal \"" + bytes_byte(254) + "\" \"" + bytes_byte(255) + "\"))"),
        ("(def bad-u8 () '|a" + bytes_byte(195) + "|)"),
        ("(def bad-u8 () \"" + bytes_byte(237) + bytes_byte(160) + bytes_byte(128) + "\")"),
        ("(def bad-u8 () \"" + bytes_byte(192) + bytes_byte(128) + "\")"),
        ("(def bad-u8 () \"" + bytes_byte(244) + bytes_byte(144) + bytes_byte(128) + bytes_byte(128) + "\")"),
        ("(law bad-u8 () (string-length \"" + bytes_byte(128) + "\") 3)")
    ]
    u8_rej = xal_st_all_parse_fail_p(u8_bad)
    u8_ok = xal_parse_lisp(("(def ok-u8 () (list \"" + bytes_byte(195) + bytes_byte(169) + "\" '|" + bytes_byte(240) + bytes_byte(159) + bytes_byte(152) + bytes_byte(128) + "|))"))
    pass_ = (
        (
            (
                (
                    (
                        (al_bool((not (head(u8_ok) is None))) and al_bool((not (head(fl_ok) is None))))
                        if al_truthy(u8_rej)
                        else None
                    )
                    if al_truthy(fl_rej)
                    else None
                )
                if (not (t3 is None))
                else None
            )
            if (not (head(r3) is None))
            else None
        )
        if al_truthy(all_bad_rej)
        else None
    )
    return xal_st_report("purity-refuses-defvar-setq", pass_, (
        ("rejected " + str(al_len(bad_srcs)) + " impure or unmodeled cases + float and " + str(al_len(u8_bad)) + " non-UTF-8 literals (fail closed); accepted quoted symbols and UTF-8 text")
        if al_truthy(pass_)
        else "FAILED strict purity/validation check"
    ))

# Test whether an axiom name reported by `#print axioms` is one of the 3 standard Lean 4 kernel axioms.
def xal_st_allowed_axiom_p(a: str) -> bool:
    return (al_equal(a, "propext") or (al_equal(a, "Classical.choice") or al_equal(a, "Quot.sound")))

# Check one comma-separated `#print axioms` list against the allowlist, item by item.
def xal_st_ax_items_ok_p(s: str, i: int, n: int) -> bool:
    if (i > n):
        return True
    else:
        comma = string_find(s, ",", i)
        inside = (al_bool((comma >= 0)) and al_bool((comma < n)))
        end = (comma if al_truthy(inside) else n)
        item = xal_trim_right(xal_trim_left_ws(s, i, end))
        nxt = (al_wrap((comma + 1)) if al_truthy(inside) else al_wrap((n + 1)))
        if ((al_len(item) > 0) and (not al_truthy(xal_st_allowed_axiom_p(item)))):
            return None
        else:
            return xal_st_ax_items_ok_p(s, nxt, n)

# Drop leading ASCII whitespace from s[i..end) so a wrapped axiom list item compares cleanly.
def xal_trim_left_ws(s: str, i: int, end: int) -> str:
    if ((i < end) and
        (al_num_eq(al_at(s, i), 32) or
            al_num_eq(al_at(s, i), 10) or
            al_num_eq(al_at(s, i), 13) or
            al_num_eq(al_at(s, i), 9))):
        return xal_trim_left_ws(s, al_wrap((i + 1)), end)
    else:
        return al_sub(s, i, end)

# Walk every `depends on axioms: [...]` report in Lean output, enforcing the 3-axiom allowlist on each.
def xal_st_axioms_allowed_loop(s: str, i: int) -> bool:
    hit = string_find(s, "depends on axioms: [", i)
    if (hit < 0):
        return True
    else:
        lb = al_wrap((hit + 20))
        rb = bytes_find_byte(s, lb, 93)
        if (rb < 0):
            return None
        elif (not al_truthy(xal_st_ax_items_ok_p(s, lb, rb))):
            return None
        else:
            return xal_st_axioms_allowed_loop(s, al_wrap((rb + 1)))

# Reject any sorryAx dependency, declaration-uses-sorry diagnostic, or compiler-trust escape hatch on either
# stream, and hold every reported axiom to the same 3-axiom allowlist the proof harness enforces. `decide
# +native` / `native_decide` discharge a goal by running compiled code and record it as a `<thm>._native.*`
# axiom resting on `Lean.ofReduceBool` / `Lean.ofReduceNat`, and `Lean.trustCompiler` asks the kernel for the
# same favour: a check that trusts the compiler is not a proof, so none may reach a PASS.
def xal_st_no_sorry_ax_p(out, err):
    both = (out + "\n" + err)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    xal_st_axioms_allowed_loop(both, 0)
                                    if (not al_truthy(xal_str_contains_p(both, "trustCompiler")))
                                    else None
                                )
                                if (not al_truthy(xal_str_contains_p(both, "ofReduceNat")))
                                else None
                            )
                            if (not al_truthy(xal_str_contains_p(both, "ofReduceBool")))
                            else None
                        )
                        if (not al_truthy(xal_str_contains_p(both, "_native.")))
                        else None
                    )
                    if (not al_truthy(xal_str_contains_p(both, "native_decide")))
                    else None
                )
                if (not al_truthy(xal_str_contains_p(both, "uses `sorry`")))
                else None
            )
            if (not al_truthy(xal_str_contains_p(both, "uses 'sorry'")))
            else None
        )
        if (not al_truthy(xal_str_contains_p(both, "sorryAx")))
        else None
    )

# Confirms Lean kernel compilation produced zero `warning:` diagnostics on stdout or stderr.
def xal_st_no_warn_p(out, err):
    return (
        al_bool((not al_truthy(xal_str_contains_p(out, "warning:")))) and
        al_bool((not al_truthy(xal_str_contains_p(err, "warning:"))))
    )

