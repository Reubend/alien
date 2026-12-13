# [Alien pure view (python) | 146 fns, 0 structs | 0 effectful]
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

# Lowercased name of a non-nil symbol, or "" for anything else.
# local
def xan_t18a_nm(x) -> str:
    if (symbolp(x) and (not (x is None))):
        return string_downcase(str(x))
    else:
        return ""

# True for one of the four reserved optional-binding form names.
def xan_t18a_bform_p(x) -> bool:
    s = xan_t18a_nm(x)
    return (
        al_equal(s, "if-some") or
        (al_equal(s, "when-some") or (al_equal(s, "if-match") or al_equal(s, "when-match")))
    )

# A bindable variable of a binding form: a name symbol that is not a keyword.
# local
def xan_t18a_var_p(x) -> bool:
    return (al_bool((not al_truthy(xan_t15_kw_p(x)))) if al_truthy(xan_name_sym_p(x)) else None)

# Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
# local
def xan_t18a_find_res(stk):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_eq(head(head(stk)), sym("quote")):
            return xan_t18a_find_res(tail(stk))
        else:
            return xan_t18a_find_res(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif al_truthy(xan_str_contains_p(xan_t18a_nm(head(stk)), "__xt18a_")):
        return head(stk)
    else:
        return xan_t18a_find_res(tail(stk))

# Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
# local
def xan_t18a_present_p(stk) -> bool:
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_eq(head(head(stk)), sym("quote")):
            return xan_t18a_present_p(tail(stk))
        else:
            return xan_t18a_present_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif al_truthy((
        lambda s:
            (True if al_equal(s, "record") else (True if al_equal(s, ":") else xan_t18a_bform_p(head(stk))))
    )(xan_t18a_nm(head(stk)))):
        return True
    else:
        return xan_t18a_present_p(tail(stk))

# Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
def xan_t18a_desugar(forms):
    rs = xan_t18a_find_res([forms])
    if (not (rs is None)):
        return cons(None, ("Reserved verifier name is not allowed in source: " + str(rs)))
    elif (not al_truthy(xan_t18a_present_p([forms]))):
        return cons(True, xan_t18a_adt_pass(forms, xan_t18a_variants(forms, {})))
    else:
        return xan_let_ok(
            (fs(xan_t18a_dx_list(forms, 0, None)))(),
            cons(True, xan_t18a_adt_pass(fs, xan_t18a_variants(fs, {})))
        )

# Rewrite every element of a list at gensym depth `d`.
# local
def xan_t18a_dx_list(xs, d: int, acc):
    if (not pairp(xs)):
        return cons(True, xan_append_fast(reverse(acc), xs))
    else:
        return xan_let_ok((e(xan_t18a_dx(head(xs), d)))(), xan_t18a_dx_list(tail(xs), d, cons(e, acc)))

# Name a definition form binds, or nil.
# local
def xan_t18a_def_name(e):
    if (not pairp(tail(e))):
        return None
    elif pairp(head(tail(e))):
        return head(head(tail(e)))
    else:
        return head(tail(e))

# Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept.
# local
def xan_t18a_dx(e, d: int):
    if (not (pairp(e) and al_truthy(xan_proper_list_p(e)))):
        return cons(True, e)
    elif al_eq(head(e), sym("quote")):
        return cons(True, e)
    elif al_truthy(xan_t18a_bform_p(head(e))):
        return xan_let_ok((lo(xan_t18a_lower_bform(e, d)))(), xan_t18a_dx(lo, al_wrap((d + 1))))
    elif ((al_truthy(xan_def_head_p(head(e))) or al_eq(head(e), sym("defmacro"))) and
        al_truthy(xan_t18a_bform_p(xan_t18a_def_name(e)))):
        return cons(None, ("Cannot redefine builtin/special op '" + xan_t18a_nm(xan_t18a_def_name(e)) + "'"))
    elif al_eq(head(e), sym("match")):
        return xan_t18a_dx_match(e, d)
    elif (al_eq(head(e), sym("case")) and pairp(tail(e))):
        return xan_let_ok(
            (k(xan_t18a_dx(head(tail(e)), d)))(cls(xan_t18a_dx_case(tail(tail(e)), d, None))),
            cons(True, cons(sym("case"), cons(k, cls)))
        )
    elif al_eq(head(e), sym("->>")):
        bad = xan_t18a_bad_step(tail(e))
        if (bad is None):
            return xan_t18a_dx_list(e, d, None)
        else:
            return cons(None, ("Invalid ->> step: " + format_sexp(bad)))
    else:
        return xan_t18a_dx_list(e, d, None)

# `case` clauses: datums verbatim, bodies rewritten.
# local
def xan_t18a_dx_case(cls, d: int, acc):
    if (not pairp(cls)):
        return cons(True, reverse(acc))
    elif (not (pairp(head(cls)) and al_truthy(xan_proper_list_p(head(cls))))):
        return xan_t18a_dx_case(tail(cls), d, cons(head(cls), acc))
    else:
        return xan_let_ok(
            (b(xan_t18a_dx_list(tail(head(cls)), d, None)))(),
            xan_t18a_dx_case(tail(cls), d, cons(cons(head(head(cls)), b), acc))
        )

# First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
# local
def xan_t18a_bad_step(steps):
    if (not pairp(steps)):
        return None
    elif (al_truthy(xan_t18a_bform_p(head(steps))) or
        (pairp(head(steps)) and al_truthy(xan_t18a_bform_p(head(head(steps)))))):
        return head(steps)
    else:
        return xan_t18a_bad_step(tail(steps))

# Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
# local
def xan_t18a_gs(d: int, i: int):
    return string_to_symbol(("__xt18a_g" + str(d) + "_" + str(i)))

# Validate one binding-list entry `(x e)` or `((x T) e)`.
# local
def xan_t18a_bind_ok_p(b) -> bool:
    return (
        (
            (
                al_or(
                    xan_t18a_var_p(head(b)),
                    lambda: (
                        (
                            (xan_t18a_var_p(head(head(b))) if al_num_eq(xan_proper_list_len(head(b)), 2) else None)
                            if al_truthy(xan_proper_list_p(head(b)))
                            else None
                        )
                        if pairp(head(b))
                        else None
                    )
                )
                if al_num_eq(xan_proper_list_len(b), 2)
                else None
            )
            if al_truthy(xan_proper_list_p(b))
            else None
        )
        if pairp(b)
        else None
    )

# Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error.
# local
def xan_t18a_parse_binds(b, who: str):
    msg = (who + ": expected (var expr) or ((var expr) ...) with valid variable symbols")
    if (not (pairp(b) and al_truthy(xan_proper_list_p(b)))):
        return cons(None, msg)
    elif symbolp(head(b)):
        if al_truthy(xan_t18a_bind_ok_p(b)):
            return cons(True, [b])
        else:
            return cons(None, msg)
    elif al_truthy(xan_list_all_p((lambda x: xan_t18a_bind_ok_p(x)), b)):
        return cons(True, b)
    else:
        return cons(None, msg)

# `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms.
# local
def xan_t18a_nest(gs, dflt, inner):
    if (gs is None):
        return inner
    else:
        return [sym("if"), [sym("null"), head(gs)], dflt, xan_t18a_nest(tail(gs), dflt, inner)]

# `let*` binding each user binder (exactly as written, typed or not) to its gensym, matching compiler `xa-mpat-if-some`.
# local
def xan_t18a_user_let(bs, gs, body):
    return [sym("let*"), xan_t18a_zip_binds(bs, gs, None), body]

# Pair binders with gensyms: `((lhs1 g1) ...)`.
# local
def xan_t18a_zip_binds(bs, gs, acc):
    if ((bs is None) or (gs is None)):
        return reverse(acc)
    else:
        return xan_t18a_zip_binds(tail(bs), tail(gs), cons([head(head(bs)), head(gs)], acc))

# Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
# gensym is non-nil only when every earlier one was).
# local
def xan_t18a_lower_some(bs, then, els, d: int):
    gs = xan_t18a_gens(xan_proper_list_len(bs), d, 0, None)
    inits = xan_t18a_inits_full(bs, gs, None, None)
    last_g = head(reverse(gs))
    body = xan_t18a_nest(reverse(tail(reverse(gs))), els, xan_t18a_user_let(bs, gs, then))
    return [sym("let*"), inits, [sym("if"), [sym("null"), last_g], els, body]]

# Gensyms g0 .. g(n-1) at depth `d`.
# local
def xan_t18a_gens(n: int, d: int, i: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xan_t18a_gens(n, d, al_wrap((i + 1)), cons(xan_t18a_gs(d, i), acc))

# Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
# local
def xan_t18a_inits_full(bs, gs, pbs, acc):
    if (bs is None):
        return reverse(acc)
    else:
        pgs = xan_t18a_taken(gs, xan_proper_list_len(pbs))
        e = head(tail(head(bs)))
        init = (e if (pbs is None) else xan_t18a_nest(pgs, None, xan_t18a_user_let(reverse(pbs), pgs, e)))
        return xan_t18a_inits_full(tail(bs), gs, cons(head(bs), pbs), cons([nth(xan_proper_list_len(pbs), gs), init], acc))

# First `n` elements of a list.
# local
def xan_t18a_taken(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return None
    else:
        return cons(head(xs), xan_t18a_taken(tail(xs), al_wrap((n - 1))))

# `(progn body ...)` or nil for an empty body.
# local
def xan_t18a_progn(body):
    if (body is None):
        return None
    else:
        return cons(sym("progn"), body)

# Lower one binding form (contract section 5), with the expander's diagnostics.
# local
def xan_t18a_lower_bform(e, d: int):
    s = xan_t18a_nm(head(e))
    n = xan_proper_list_len(e)
    if al_equal(s, "if-some"):
        if (n < 3):
            return cons(None, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        elif (n > 4):
            return cons(None, "if-some: expected at most 1 else expression")
        else:
            return xan_let_ok(
                (bs(xan_t18a_parse_binds(nth(1, e), "if-some")))(),
                cons(True, xan_t18a_lower_some(bs, nth(2, e), (nth(3, e) if al_num_eq(n, 4) else None), d))
            )
    elif al_equal(s, "when-some"):
        if (n < 2):
            return cons(None, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        else:
            return xan_let_ok(
                (bs(xan_t18a_parse_binds(nth(1, e), "when-some")))(),
                cons(True, xan_t18a_lower_some(bs, xan_t18a_progn(tail(tail(e))), None, d))
            )
    elif al_equal(s, "if-match"):
        if ((n < 4) or (n > 5)):
            return cons(None, "if-match: expected (if-match pattern expr then [else])")
        else:
            return cons(
                True,
                [
                    sym("match"),
                    nth(2, e),
                    [nth(1, e), nth(3, e)],
                    [sym("_"), (nth(4, e) if al_num_eq(n, 5) else None)]
                ]
            )
    else:
        if (n < 3):
            return cons(None, "when-match: expected (when-match pattern expr body ...)")
        else:
            return cons(
                True,
                [sym("match"), nth(2, e), [nth(1, e), xan_t18a_progn(tail(tail(tail(e))))], [sym("_"), None]]
            )

# Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
# local
def xan_t18a_pr(p, ds):
    return [True, p, ds]

# Failure result of the pattern rewrite.
# local
def xan_t18a_pbad(msg: str):
    return [None, msg, None]

# The malformed-field diagnostic.
# local
def xan_t18a_bad_field(it):
    return xan_t18a_pbad(("Match error: malformed record field pattern " + format_sexp(it) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))

# The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
# local
def xan_t18a_tnil_err(it, k: str, nm: str):
    return xan_t18a_pbad(("Match error: record pattern pun " + format_sexp(it) + " cannot bind " + nm + "; write (" + k + " name)"))

# `t` or `nil` (also spelled as symbols), the literals that may never bind.
# local
def xan_t18a_tnil_p(x) -> bool:
    return (
        al_bool((x is None)) or
        (al_eq(x, True) or (al_equal(xan_t18a_nm(x), "t") or al_equal(xan_t18a_nm(x), "nil")))
    )

# Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
# local
def xan_t18a_rec_items(xs, acc):
    if (xs is None):
        return cons(reverse(acc), None)
    elif al_equal(xan_t18a_nm(head(xs)), "&open"):
        if (tail(xs) is None):
            return cons(reverse(acc), True)
        else:
            return None
    else:
        return xan_t18a_rec_items(tail(xs), cons(head(xs), acc))

# Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
# local
def xan_t18a_parse_field(it):
    if (not (pairp(it) and al_truthy(xan_proper_list_p(it)))):
        return xan_t18a_bad_field(it)
    else:
        k = head(it)
        ks = xan_t18a_nm(k)
        n = xan_proper_list_len(it)
        opt2 = (al_bool((n >= 2)) and al_equal(xan_t18a_nm(nth(1, it)), ":opt"))
        if (not al_truthy(xan_t15_kw_p(k))):
            return xan_t18a_pbad(("Match error: record pattern key must be a keyword symbol, got " + format_sexp(k)))
        elif al_num_eq(n, 1):
            nm = al_sub(ks, 1, al_len(ks))
            if (al_equal(nm, "t") or al_equal(nm, "nil")):
                return xan_t18a_tnil_err(it, ks, nm)
            else:
                return [True, [ks, sym("req"), string_to_symbol(nm), None], None]
        elif (al_num_eq(n, 2) and (not al_truthy(opt2))):
            return [True, [ks, sym("req"), nth(1, it), None], None]
        elif (al_num_eq(n, 3) and al_truthy(opt2)):
            return [True, [ks, sym("opt"), nth(2, it), None], None]
        elif (al_num_eq(n, 4) and al_truthy(opt2)):
            x = nth(2, it)
            if al_truthy(xan_t18a_tnil_p(x)):
                return xan_t18a_tnil_err(it, ks, ("nil" if (x is None) else xan_t18a_nm(x)))
            elif symbolp(x):
                return [True, [ks, sym("dflt"), x, nth(3, it)], None]
            else:
                return xan_t18a_pbad(("Match error: record pattern default for " + ks + " needs a binder or _ (a refutable pattern cannot follow a default)"))
        else:
            return xan_t18a_bad_field(it)

# A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
# so the model never compares an unvalidated map value against a literal directly.
# local
def xan_t18a_lit_lower(p):
    if stringp(p):
        return [sym("__xt18a_ty"), [sym("quote"), sym("str")], p]
    elif numberp(p):
        return [
            sym("__xt18a_ty"),
            [sym("quote"), (sym("i64") if ((p >= xan_fx_min()) and (p <= xan_fx_max())) else sym("int"))],
            p
        ]
    elif (p is None):
        return [sym("__xt18a_ty"), [sym("quote"), None], sym("_")]
    elif al_eq(p, True):
        return [sym("__xt18a_ty"), [sym("quote"), [sym("quote"), True]], sym("_")]
    elif (pairp(p) and al_eq(head(p), sym("quote"))):
        return [sym("__xt18a_ty"), [sym("quote"), p], sym("_")]
    else:
        return p

# Rewrite the fields of one record pattern in written order, threading the arm's default list.
# local
def xan_t18a_rw_fields(its, inor: bool, seen, ds, acc):
    if (its is None):
        return [True, reverse(acc), ds]
    else:
        fr = xan_t18a_parse_field(head(its))
        if (al_at(fr, 0) is None):
            return fr
        else:
            f = al_at(fr, 1)
            k = nth(0, f)
            mode = nth(1, f)
            if (k in seen):
                return xan_t18a_pbad(("Match error: duplicate record pattern key " + k))
            elif (al_truthy(inor) and al_eq(mode, sym("dflt"))):
                return xan_t18a_pbad("Match error: record pattern defaults are not allowed inside an or pattern")
            elif al_eq(mode, sym("dflt")):
                enc = [
                    sym("__xt18a_f"),
                    [sym("quote"), [string_to_symbol(k), sym("dflt"), xan_proper_list_len(ds)]],
                    nth(2, f)
                ]
                return xan_t18a_rw_fields(tail(its), inor, map_put(seen, k, True), xan_append_fast(ds, [nth(3, f)]), cons(enc, acc))
            else:
                sr = xan_t18a_rw_pat(nth(2, f), inor, ds)
                if (al_at(sr, 0) is None):
                    return sr
                else:
                    return xan_t18a_rw_fields(tail(its), inor, map_put(seen, k, True), al_at(sr, 2), cons(
                        [sym("__xt18a_f"), [sym("quote"), [string_to_symbol(k), mode, 0]], xan_t18a_lit_lower(al_at(sr, 1))],
                        acc
                    ))

# Rewrite a pattern: `(record ...)` and `(: p T)` get their reserved encodings, every other compound pattern
# is rewritten argument by argument (an `or` marks its alternatives), literals and binders are kept.
# local
def xan_t18a_rw_pat(p, inor: bool, ds):
    hn = (xan_t18a_nm(head(p)) if (pairp(p) and al_truthy(xan_proper_list_p(p))) else "")
    if al_equal(hn, ""):
        return xan_t18a_pr(p, ds)
    elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit") or al_equal(hn, "__xan_float")):
        return xan_t18a_pr(p, ds)
    elif al_equal(hn, "record"):
        ir = xan_t18a_rec_items(tail(p), None)
        if (ir is None):
            return xan_t18a_pbad("Match error: &open must end a record pattern")
        else:
            fr = xan_t18a_rw_fields(head(ir), inor, {}, ds, None)
            if (al_at(fr, 0) is None):
                return fr
            else:
                return xan_t18a_pr(cons(
                    sym("__xt18a_rec"),
                    cons([sym("quote"), [(sym("open") if al_truthy(tail(ir)) else sym("closed"))]], al_at(fr, 1))
                ), al_at(fr, 2))
    elif al_equal(hn, ":"):
        if (not al_num_eq(xan_proper_list_len(p), 3)):
            return xan_t18a_pbad(("Match error: type pattern expects (: pattern type), got " + format_sexp(p)))
        else:
            sr = xan_t18a_rw_pat(nth(1, p), inor, ds)
            if (al_at(sr, 0) is None):
                return sr
            else:
                return xan_t18a_pr([sym("__xt18a_ty"), [sym("quote"), nth(2, p)], al_at(sr, 1)], al_at(sr, 2))
    else:
        ar = xan_t18a_rw_pat_list(tail(p), (inor if al_truthy(inor) else al_equal(hn, "or")), ds, None)
        if (al_at(ar, 0) is None):
            return ar
        else:
            return xan_t18a_pr(cons(head(p), al_at(ar, 1)), al_at(ar, 2))

# Rewrite a list of sub-patterns left to right.
# local
def xan_t18a_rw_pat_list(ps, inor: bool, ds, acc):
    if (ps is None):
        return [True, reverse(acc), ds]
    else:
        r = xan_t18a_rw_pat(head(ps), inor, ds)
        if (al_at(r, 0) is None):
            return r
        else:
            return xan_t18a_rw_pat_list(tail(ps), inor, al_at(r, 2), cons(al_at(r, 1), acc))

# Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
# local
def xan_t18a_pat_syms(p, acc):
    if (symbolp(p) and (not (p is None))):
        return cons(p, acc)
    elif (not (pairp(p) and al_truthy(xan_proper_list_p(p)))):
        return acc
    elif al_eq(head(p), sym("quote")):
        return acc
    else:
        return xan_t18a_pat_syms_list(tail(p), acc)

# xan-t18a-pat-syms over a list.
# local
def xan_t18a_pat_syms_list(ps, acc):
    if (ps is None):
        return acc
    else:
        return xan_t18a_pat_syms_list(tail(ps), xan_t18a_pat_syms(head(ps), acc))

# First symbol of an expression (outside quoted data) that is in `names`, or nil.
# local
def xan_t18a_mentions(stk, names):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_eq(head(head(stk)), sym("quote")):
            return xan_t18a_mentions(tail(stk), names)
        else:
            return xan_t18a_mentions(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), names)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (not al_eq(head(stk), sym("_"))) and
        al_truthy(member(head(stk), names))):
        return head(stk)
    else:
        return xan_t18a_mentions(tail(stk), names)

# True for a rewritten record or type pattern head.
def xan_t18a_new_pat_p(p) -> bool:
    return (pairp(p) and (al_eq(head(p), sym("__xt18a_rec")) or al_eq(head(p), sym("__xt18a_ty"))))

# Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
# rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
# local
def xan_t18a_dx_arm(cl, d: int):
    sr = xan_split_match_clause(cl)
    if (al_at(sr, 0) is None):
        return [True, cl, None]
    else:
        pr = xan_t18a_rw_pat(al_at(sr, 1), None, None)
        if (al_at(pr, 0) is None):
            return pr
        else:
            ds = al_at(pr, 2)
            hit = xan_t18a_mentions([ds], xan_t18a_pat_syms(al_at(pr, 1), None))
            if (not (hit is None)):
                return xan_t18a_pbad(("Unmodelled record pattern default: a default names " + str(hit) + ", a binder of its own arm (a default sees only the scope enclosing the match)"))
            else:
                return xan_t18a_arm_out(al_at(pr, 1), ds, sr, d)

# Rewrite the guard, body and defaults of a clause and assemble it.
# local
def xan_t18a_arm_out(pat, ds, sr, d: int):
    gr = (xan_t18a_dx(al_at(sr, 3), d) if al_truthy(al_at(sr, 2)) else cons(True, True))
    br = xan_t18a_dx_list(al_at(sr, 4), d, None)
    dr = xan_t18a_dx_list(ds, d, None)
    if (head(gr) is None):
        return [None, tail(gr), None]
    elif (head(br) is None):
        return [None, tail(br), None]
    elif (head(dr) is None):
        return [None, tail(dr), None]
    else:
        g = ([sym("__xt18a_dg"), cons(sym("__xt18a_ds"), tail(dr)), tail(gr)] if (not (ds is None)) else (tail(gr) if al_truthy(al_at(sr, 2)) else None))
        return [
            True,
            (cons(pat, tail(br)) if (g is None) else cons(pat, cons(sym(":when"), cons(g, tail(br))))),
            xan_t18a_new_pat_p(pat)
        ]

# Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
# runtime `Match failure` fallthrough.
# local
def xan_t18a_dx_arms(cls, d: int, typed: bool, acc):
    if (not pairp(cls)):
        return cons(True, reverse((cons([sym("__xt18a_end"), None], acc) if al_truthy(typed) else acc)))
    else:
        r = xan_t18a_dx_arm(head(cls), d)
        if (al_at(r, 0) is None):
            return cons(None, al_at(r, 1))
        else:
            return xan_t18a_dx_arms(tail(cls), d, (typed if al_truthy(typed) else al_at(r, 2)), cons(al_at(r, 1), acc))

# `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
# by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
# local
def xan_t18a_dx_match(e, d: int):
    if (not pairp(tail(e))):
        return cons(True, e)
    else:
        return xan_let_ok(
            (s(xan_t18a_dx(head(tail(e)), d)))(cls(xan_t18a_dx_arms(tail(tail(e)), d, None, None))),
            cons(
                True,
                cons(
                    sym("match"),
                    cons(
                        s,
                        (
                            xan_list_map((lambda cl: xan_t18a_lower_top(cl)), cls)
                            if al_truthy(xan_t18a_typed_cls_p(cls))
                            else cls
                        )
                    )
                )
            )
        )

# Variant name -> data type name over every `data` declaration of the program (module bodies included).
# local
def xan_t18a_variants(forms, acc):
    if (not pairp(forms)):
        return acc
    elif (not (pairp(head(forms)) and pairp(tail(head(forms))))):
        return xan_t18a_variants(tail(forms), acc)
    elif al_equal(xan_t18a_nm(head(head(forms))), "module"):
        return xan_t18a_variants(tail(forms), xan_t18a_variants(tail(tail(head(forms))), acc))
    elif al_equal(xan_t18a_nm(head(head(forms))), "data"):
        dn = (head(head(tail(head(forms)))) if pairp(head(tail(head(forms)))) else head(tail(head(forms))))
        return xan_t18a_variants(tail(forms), xan_t18a_put_variants(tail(tail(head(forms))), dn, acc))
    else:
        return xan_t18a_variants(tail(forms), acc)

# Record the variants of one data declaration.
# local
def xan_t18a_put_variants(vs, dn, acc):
    if (not pairp(vs)):
        return acc
    elif pairp(head(vs)):
        return xan_t18a_put_variants(tail(vs), dn, map_put(acc, head(head(vs)), dn))
    elif symbolp(head(vs)):
        return xan_t18a_put_variants(tail(vs), dn, map_put(acc, head(vs), dn))
    else:
        return xan_t18a_put_variants(tail(vs), dn, acc)

# Data type of a top-level variant arm pattern, or nil.
# local
def xan_t18a_arm_data(pat, vars):
    if (symbolp(pat) and (not (pat is None)) and (pat in vars)):
        return vars.get(pat)
    elif (pairp(pat) and symbolp(head(pat)) and (not (head(pat) is None)) and (head(pat) in vars)):
        return vars.get(head(pat))
    else:
        return None

# Typed by its variant arms (contract section 4): a `nil` arm beside variant arms, or variants of two data types.
# local
def xan_t18a_adt_typed_p(cls, vars) -> bool:
    ds = xan_t18a_filter((lambda x: al_bool((not (x is None)))), xan_t18a_map((lambda cl: (xan_t18a_arm_data(head(cl), vars) if pairp(cl) else None)), cls))
    return (
        al_or(
            xan_list_any_p((lambda cl: (pairp(cl) and al_bool((head(cl) is None)))), cls),
            lambda: xan_list_any_p((lambda d: al_bool((not al_eq(d, head(ds))))), ds)
        )
        if (not (ds is None))
        else None
    )

# Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
# typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
# local
def xan_t18a_adt_pass(e, vars):
    if (not (pairp(e) and al_truthy(xan_proper_list_p(e)))):
        return e
    elif al_eq(head(e), sym("quote")):
        return e
    elif (al_eq(head(e), sym("match")) and pairp(tail(e))):
        cls = xan_t18a_map((lambda cl: (cons(head(cl), xan_t18a_adt_pass(tail(cl), vars)) if pairp(cl) else cl)), tail(tail(e)))
        typed = al_or(xan_t18a_typed_cls_p(cls), lambda: xan_t18a_adt_typed_p(cls, vars))
        cls2 = (cls if (not al_truthy(typed)) else (cls if al_truthy(xan_t18a_typed_cls_p(cls)) else xan_append_fast(
            xan_t18a_map((lambda cl: xan_t18a_lower_top(cl)), cls),
            [[sym("__xt18a_end"), None]]
        )))
        return cons(
            sym("match"),
            cons(
                xan_t18a_adt_pass(head(tail(e)), vars),
                (xan_t18a_map((lambda cl: xan_t18a_wrap_variant(cl, vars)), cls2) if al_truthy(typed) else cls2)
            )
        )
    else:
        return xan_t18a_map((lambda x: xan_t18a_adt_pass(x, vars)), e)

# A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
# local
def xan_t18a_wrap_variant(cl, vars):
    d = (xan_t18a_arm_data(head(cl), vars) if pairp(cl) else None)
    if (d is None):
        return cl
    else:
        return cons([sym("__xt18a_ty"), [sym("quote"), d], head(cl)], tail(cl))

# Untyped map (the pre-pass walks arbitrary source data).
# local
def xan_t18a_map(f, xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(f(head(xs)), xan_t18a_map(f, tail(xs)))

# Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
# local
def xan_t18a_lower_top(cl):
    if (pairp(cl) and (not al_eq(head(cl), sym("__xt18a_end")))):
        return cons(xan_t18a_lit_lower(head(cl)), tail(cl))
    else:
        return cl

# Class of a type pattern's type: `fix` (i64 / fixnum), `int`, `num`, `float`, `str`, `sym`, `bool`, `nilc`,
# `any`, `list`, `vec`, `map`, `(pk pred kind)` for packed vectors, `(symlit "s")`, `(nom kind)` for a declared
# 0-arity struct or data type, `(rec kind)` for a structural record, `(opt C)` and `(or C ...)`. Returns
# `(cons t class)`, or the fail-closed `Unmodelled type pattern <T>` / `Match error: type pattern cannot test <T>`.
def xan_t18a_ty_class(ty, genv):
    if (ty is None):
        return cons(True, sym("nilc"))
    elif symbolp(ty):
        return xan_t18a_ty_class_sym(ty, genv)
    elif (not (pairp(ty) and al_truthy(xan_proper_list_p(ty)))):
        return xan_t18a_cannot(ty)
    else:
        return xan_t18a_ty_class_form(ty, genv)

# The fail-closed diagnostic of a type with no model in alien-verify.
# local
def xan_t18a_unmod(ty):
    return cons(None, ("Unmodelled type pattern " + format_sexp(ty)))

# The expander's diagnostic for a type with no runtime test.
# local
def xan_t18a_cannot(ty):
    return cons(None, ("Match error: type pattern cannot test " + format_sexp(ty)))

# Class of a bare type name.
# local
def xan_t18a_ty_class_sym(ty, genv):
    s = xan_t18a_nm(ty)
    tctx = xan_ge_tctx(genv)
    tps = ({} if (tctx is None) else al_at(tctx, 3))
    pk = xan_packed_vec_kind(s)
    if (al_equal(s, "i64") or al_equal(s, "fixnum")):
        return cons(True, sym("fix"))
    elif (al_equal(s, "int") or al_equal(s, "integer")):
        return cons(True, sym("int"))
    elif (al_equal(s, "num") or al_equal(s, "number")):
        return cons(True, sym("num"))
    elif (al_equal(s, "f64") or al_equal(s, "float")):
        return cons(True, sym("float"))
    elif (al_equal(s, "str") or al_equal(s, "string")):
        return cons(True, sym("str"))
    elif (al_equal(s, "sym") or al_equal(s, "symbol")):
        return cons(True, sym("sym"))
    elif (al_equal(s, "bool") or al_equal(s, "boolean")):
        return cons(True, sym("bool"))
    elif (al_equal(s, "any") or al_equal(s, "val")):
        return cons(True, sym("any"))
    elif al_equal(s, "list"):
        return cons(True, sym("list"))
    elif (al_equal(s, "vec") or al_equal(s, "vector")):
        return cons(True, sym("vec"))
    elif al_equal(s, "map"):
        return cons(True, sym("map"))
    elif (not (pk is None)):
        return cons(True, [sym("pk"), string_to_symbol((s + "p")), pk])
    elif al_truthy(member(s, ["fn", "function", "slice", "pid", "future", "strbuf", "ext-bytes", "mut-bytes", "pvec"])):
        return xan_t18a_unmod(ty)
    elif ((not (tps is None)) and (ty in tps)):
        return xan_t18a_cannot(ty)
    else:
        return xan_t18a_ty_class_named(ty, genv)

# Class of a declared name (struct, data, alias): resolve it through the function's type context.
# local
def xan_t18a_ty_class_named(ty, genv):
    if (xan_ge_tctx(genv) is None):
        return xan_t18a_cannot(ty)
    else:
        rr = xan_vc_resolve_local_kind(ty, genv, None, "type pattern")
        if (head(rr) is None):
            return xan_t18a_cannot(ty)
        else:
            ex = head(tail(rr))
            k = tail(tail(rr))
            if (pairp(k) and al_eq(head(k), sym("struct")) and (tail(tail(k)) is None)):
                return cons(
                    True,
                    (
                        [sym("rec"), k]
                        if al_truthy(xan_str_contains_p(xan_t18a_nm(head(tail(k))), xan_t15_rec_pfx()))
                        else [sym("nom"), k]
                    )
                )
            elif (pairp(k) and al_eq(head(k), sym("data")) and (tail(tail(k)) is None)):
                return cons(True, [sym("nom"), k])
            elif (pairp(k) and (al_eq(head(k), sym("struct")) or al_eq(head(k), sym("data")))):
                return xan_t18a_unmod(ty)
            elif al_equal(ex, ty):
                return xan_t18a_cannot(ty)
            else:
                return xan_t18a_alias_class(ty, ex, genv)

# An alias expands to a structural type: classify the expansion, failing closed on a refined alias (a pattern
# tests only the base, so its binder may not carry the refinement).
# local
def xan_t18a_alias_class(ty, ex, genv):
    if (pairp(ex) and al_eq(head(ex), sym("__xan_ref"))):
        return xan_t18a_unmod(ty)
    else:
        r = xan_t18a_ty_class(ex, genv)
        if al_truthy(head(r)):
            return r
        else:
            return cons(None, tail(r))

# Class of a compound type form.
# local
def xan_t18a_ty_class_form(ty, genv):
    s = xan_t18a_nm(head(ty))
    n = xan_proper_list_len(tail(ty))
    if (al_equal(s, "quote") and al_num_eq(n, 1) and al_truthy(xan_name_sym_p(head(tail(ty))))):
        return cons(True, [sym("symlit"), xan_t18a_nm(head(tail(ty)))])
    elif (al_equal(s, "quote") and al_num_eq(n, 1) and al_eq(head(tail(ty)), True)):
        return cons(True, [sym("symlit"), "t"])
    elif (al_equal(s, "?") and al_num_eq(n, 1)):
        return xan_let_ok((c(xan_t18a_ty_class(head(tail(ty)), genv)))(), cons(True, [sym("opt"), c]))
    elif (al_equal(s, "or") and (n >= 2)):
        return xan_let_ok((cs(xan_t18a_ty_class_list(tail(ty), genv, None)))(), cons(True, cons(sym("or"), cs)))
    elif (al_equal(s, "list") and al_num_eq(n, 1)):
        return cons(True, sym("list"))
    elif ((al_equal(s, "vec") and (n >= 1)) or al_equal(s, "tuple")):
        return cons(True, sym("vec"))
    elif (al_equal(s, "map") and al_num_eq(n, 2)):
        return cons(True, sym("map"))
    elif (al_equal(s, "__xan_nom") and al_num_eq(n, 1)):
        return xan_t18a_ty_class_named(head(tail(ty)), genv)
    elif al_truthy(member(s, ["fn", "pid", "future", "pvec", "record", "!record", "pair", "values", "__xan_ref"])):
        return xan_t18a_unmod(ty)
    elif al_truthy(xan_t15_rec_form_p(ty)):
        return xan_t18a_unmod(ty)
    else:
        return xan_t18a_ty_class_named(ty, genv)

# Classes of the members of an `or` type.
# local
def xan_t18a_ty_class_list(tys, genv, acc):
    if (tys is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (c(xan_t18a_ty_class(head(tys), genv)))(),
            xan_t18a_ty_class_list(tail(tys), genv, cons(c, acc))
        )

# Can a value of atomic member kind `m` pass class `c`'s runtime test: `yes` (always), `no` (never) or `maybe`?
def xan_t18a_cm(c, m0):
    m = (xan_t12_ref_k_base(m0) if al_truthy(xan_t12_ref_k_p(m0)) else m0)
    if al_eq(c, sym("any")):
        return sym("yes")
    elif (al_eq(m, sym("any")) or
        (pairp(m) and al_eq(head(m), sym("tparam"))) or
        al_truthy(xan_utd_p(m))):
        return sym("maybe")
    elif pairp(c):
        return xan_t18a_cm_form(c, m)
    else:
        return xan_t18a_cm_leaf(c, m)

# xan-t18a-cm for the scalar and container leaf classes.
# local
def xan_t18a_cm_leaf(c, m):
    lst = (
        True
        if al_eq(m, sym("null"))
        else (
            True
            if al_eq(m, sym("empty-list"))
            else al_or(
                xan_list_kind_p(m),
                lambda: (al_eq(m, sym("pair")) or (pairp(m) and al_eq(head(m), sym("pair"))))
            )
        )
    )
    nilv = (al_eq(m, sym("null")) or al_eq(m, sym("empty-list")))
    __xar_case_k = c
    if al_equal(__xar_case_k, sym("fix")):
        if al_eq(m, sym("int")):
            return sym("yes")
        elif (al_eq(m, sym("exint")) or al_eq(m, sym("num"))):
            return sym("maybe")
        elif al_truthy(else_):
            return sym("no")
        else:
            return None
    elif al_equal(__xar_case_k, sym("int")):
        if al_truthy(xan_int_k_p(m)):
            return sym("yes")
        elif al_eq(m, sym("num")):
            return sym("maybe")
        elif al_truthy(else_):
            return sym("no")
        else:
            return None
    elif al_equal(__xar_case_k, sym("num")):
        if (al_truthy(xan_int_k_p(m)) or al_eq(m, sym("num")) or al_eq(m, sym("float"))):
            return sym("yes")
        elif al_truthy(else_):
            return sym("no")
        else:
            return None
    elif al_equal(__xar_case_k, sym("float")):
        if al_eq(m, sym("float")):
            return sym("yes")
        elif al_eq(m, sym("num")):
            return sym("maybe")
        elif al_truthy(else_):
            return sym("no")
        else:
            return None
    elif al_equal(__xar_case_k, sym("str")):
        if al_eq(m, sym("str")):
            return sym("yes")
        else:
            return sym("no")
    elif al_equal(__xar_case_k, sym("sym")):
        if (al_eq(m, sym("sym")) or al_truthy(xan_t12_symset_k_p(m))):
            return sym("yes")
        elif al_eq(m, sym("bool")):
            return sym("maybe")
        elif al_truthy(else_):
            return sym("no")
        else:
            return None
    elif al_equal(__xar_case_k, sym("bool")):
        if (al_eq(m, sym("bool")) or al_truthy(nilv)):
            return sym("yes")
        elif (al_truthy(lst) or al_eq(m, sym("sym"))):
            return sym("maybe")
        elif al_truthy(xan_t12_symset_k_p(m)):
            if al_truthy(member("t", tail(m))):
                return sym("maybe")
            else:
                return sym("no")
        elif al_truthy(else_):
            return sym("no")
        else:
            return None
    elif al_equal(__xar_case_k, sym("nilc")):
        if al_truthy(nilv):
            return sym("yes")
        elif (al_eq(m, sym("bool")) or al_truthy(lst)):
            return sym("maybe")
        elif al_truthy(else_):
            return sym("no")
        else:
            return None
    elif al_equal(__xar_case_k, sym("list")):
        if al_truthy(lst):
            return sym("yes")
        elif al_eq(m, sym("bool")):
            return sym("maybe")
        elif al_truthy(else_):
            return sym("no")
        else:
            return None
    elif al_equal(__xar_case_k, sym("vec")):
        if ((not al_truthy(xan_t18a_rec_kind_p(m))) and
            (al_truthy(xan_vec_kind_p(m)) or
                al_truthy(xan_tuple_kind_p(m)) or
                al_eq(m, sym("pvec")) or
                (pairp(m) and
                    (al_eq(head(m), sym("pvec")) or al_eq(head(m), sym("struct")) or al_eq(head(m), sym("data")))))):
            return sym("yes")
        else:
            return sym("no")
    elif al_equal(__xar_case_k, sym("map")):
        if (al_eq(m, sym("map")) or
            (pairp(m) and al_eq(head(m), sym("map"))) or
            al_truthy(xan_t18a_rec_kind_p(m))):
            return sym("yes")
        else:
            return sym("no")
    else:
        return sym("maybe")

# True for the struct kind a structural record (Wave-T15 encoding) has.
# local
def xan_t18a_rec_kind_p(m) -> bool:
    return (
        (
            xan_str_contains_p(xan_t18a_nm(head(tail(m))), xan_t15_rec_pfx())
            if al_eq(head(m), sym("struct"))
            else None
        )
        if pairp(m)
        else None
    )

# xan-t18a-cm for compound classes.
# local
def xan_t18a_cm_form(c, m):
    hd = head(c)
    if al_eq(hd, sym("pk")):
        if al_eq(m, nth(2, c)):
            return sym("yes")
        else:
            return sym("no")
    elif al_eq(hd, sym("symlit")):
        if al_truthy(xan_t12_symset_k_p(m)):
            if al_truthy(member(head(tail(c)), tail(m))):
                if (tail(tail(m)) is None):
                    return sym("yes")
                else:
                    return sym("maybe")
            else:
                return sym("no")
        elif al_eq(m, sym("sym")):
            return sym("maybe")
        elif al_eq(m, sym("bool")):
            if al_equal(head(tail(c)), "t"):
                return sym("maybe")
            else:
                return sym("no")
        else:
            return sym("no")
    elif al_eq(hd, sym("nom")):
        if al_equal(m, head(tail(c))):
            return sym("yes")
        elif (pairp(m) and (al_eq(head(m), sym("struct")) or al_eq(head(m), sym("data")))):
            return sym("no")
        elif (al_truthy(xan_vec_kind_p(m)) or
            al_truthy(xan_tuple_kind_p(m)) or
            al_eq(m, sym("pvec")) or
            (pairp(m) and al_eq(head(m), sym("pvec")))):
            return sym("maybe")
        else:
            return sym("no")
    elif al_eq(hd, sym("rec")):
        if al_equal(m, head(tail(c))):
            return sym("yes")
        elif (al_truthy(xan_t18a_rec_kind_p(m)) or
            al_eq(m, sym("map")) or
            (pairp(m) and al_eq(head(m), sym("map")))):
            return sym("maybe")
        else:
            return sym("no")
    elif al_eq(hd, sym("opt")):
        return xan_t18a_cm_or2(xan_t18a_cm(sym("nilc"), m), xan_t18a_cm(head(tail(c)), m))
    else:
        return xan_t18a_cm_or(tail(c), m, sym("no"))

# Join of two verdicts (a value passes `(? C)` when it passes `nilc` or `C`): yes if either is yes, no if both are.
# local
def xan_t18a_cm_or2(a, b):
    if (al_eq(a, sym("yes")) or al_eq(b, sym("yes"))):
        return sym("yes")
    elif (al_eq(a, sym("maybe")) or al_eq(b, sym("maybe"))):
        return sym("maybe")
    else:
        return sym("no")

# Join of the member verdicts of an `or` class: yes if any part says yes, no if all say no.
# local
def xan_t18a_cm_or(cs, m, acc):
    if (cs is None):
        return acc
    else:
        r = xan_t18a_cm(head(cs), m)
        if al_eq(r, sym("yes")):
            return sym("yes")
        elif al_eq(r, sym("maybe")):
            return xan_t18a_cm_or(tail(cs), m, sym("maybe"))
        else:
            return xan_t18a_cm_or(tail(cs), m, acc)

# Natural kind of a value that passed class `c`'s runtime test when its static kind says nothing, or nil.
# local
def xan_t18a_nat_kind(c):
    if pairp(c):
        __xar_case_k = head(c)
        if al_equal(__xar_case_k, sym("pk")):
            return nth(2, c)
        elif al_equal(__xar_case_k, sym("symlit")):
            return cons(sym("symset-inf"), [head(tail(c))])
        elif al_equal(__xar_case_k, sym("opt")):
            k = xan_t18a_nat_kind(head(tail(c)))
            if (k is None):
                return None
            else:
                return xan_make_union_kind([sym("null"), k])
        elif al_equal(__xar_case_k, sym("or")):
            ks = xan_list_map((lambda x: xan_t18a_nat_kind(x)), tail(c))
            if al_truthy(member(None, ks)):
                return None
            else:
                return xan_make_union_kind(ks)
        else:
            return None
    else:
        __xar_case_k = c
        if al_equal(__xar_case_k, sym("fix")):
            return sym("int")
        elif al_equal(__xar_case_k, sym("int")):
            return sym("exint")
        elif al_equal(__xar_case_k, sym("num")):
            return sym("num")
        elif al_equal(__xar_case_k, sym("float")):
            return sym("float")
        elif al_equal(__xar_case_k, sym("str")):
            return sym("str")
        elif al_equal(__xar_case_k, sym("sym")):
            return sym("sym")
        elif al_equal(__xar_case_k, sym("bool")):
            return sym("bool")
        elif al_equal(__xar_case_k, sym("nilc")):
            return sym("null")
        elif al_equal(__xar_case_k, sym("list")):
            return sym("list")
        elif al_equal(__xar_case_k, sym("vec")):
            return sym("vec")
        elif al_equal(__xar_case_k, sym("map")):
            return sym("map")
        else:
            return None

# Atomic member kinds of a scrutinee kind with refinement views stripped to their runtime base.
# local
def xan_t18a_members(k):
    return xan_list_map(
        (lambda m: (xan_t12_ref_k_base(m) if al_truthy(xan_t12_ref_k_p(m)) else m)),
        xan_kind_atomic_members(k)
    )

# Runtime view of a scrutinee kind: an unvalidated value may hold anything (`any`); refinements are stripped.
# local
def xan_t18a_base(sk0):
    if al_truthy(xan_utd_p(sk0)):
        return sym("any")
    else:
        return xan_make_union_kind(xan_t18a_members(sk0))

# Split one state on a 1-argument runtime predicate, pruning dead states: `(cons t (vec true-sts false-sts))`.
# local
def xan_t18a_pred_split(op, sv, k, st):
    sp = xan_vc_split_type_pred_one(op, sv, k, st)
    return xan_let_ok(
        (tp(xan_vc_prune_states(head(sp), None)))(fp(xan_vc_prune_states(tail(sp), None))),
        cons(True, [tp, fp])
    )

# Split one state on `fixnump`: the true side is an exact integer inside [-2^60, 2^60-1] (the range itself is
# attached to the narrowed binder); neither side is pruned by kind, as `fixnump` refines `numberp`.
# local
def xan_t18a_fix_split(sv, st):
    root = xan_vc_narrow_root_vid(sv, al_at(st, 1))
    ar = xan_st_app(st, "pred:fixnump", cons(sym("pred"), sym("fixnump")), [root], sym("bool"))
    t_st = xan_st_assert_val_tag_eq(xan_st_add_tne(tail(ar), head(ar), xan_st_false_id()), root, 1)
    f_st = xan_st_add_teq(tail(ar), head(ar), xan_st_false_id())
    return xan_let_ok(
        (tp(xan_vc_prune_states([t_st], None)))(fp(xan_vc_prune_states([f_st], None))),
        cons(True, [tp, fp])
    )

# Split one state on identity with a symbol literal (`t` is the canonical true term).
# local
def xan_t18a_eq_split(sv, s: str, st):
    lr = (
        cons(xan_st_true_id(), st)
        if al_equal(s, "t")
        else xan_st_lit(st, string_to_symbol(s), sym("sym"))
    )
    s1 = tail(lr)
    return xan_let_ok(
        (tp(xan_vc_prune_states([xan_st_add_teq(s1, sv, head(lr))], None)))(fp(xan_vc_prune_states([xan_st_add_tne(s1, sv, head(lr))], None))),
        cons(True, [tp, fp])
    )

# Split every state of a list by class `c`, accumulating both sides.
# local
def xan_t18a_split_sts(c, ty, sv, k, sts, tacc, facc):
    if (sts is None):
        return cons(True, [tacc, facc])
    else:
        return xan_let_ok(
            (r(xan_t18a_cls_split(c, ty, sv, k, head(sts))))(),
            xan_t18a_split_sts(c, ty, sv, k, tail(sts), xan_append_fast(tacc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )

# Two-step split: `c1` first, then `c2` on the states `c1` rejected (bool, list, num, `(? T)`).
# local
def xan_t18a_split2(c1, c2, ty, sv, k, st):
    return xan_let_ok(
        (r1(xan_t18a_cls_split(c1, ty, sv, k, st)))(r2(xan_t18a_split_sts(c2, ty, sv, k, al_at(r1, 1), None, None))),
        cons(True, [xan_append_fast(al_at(r1, 0), al_at(r2, 0)), al_at(r2, 1)])
    )

# Sequential split over the parts of an `or` class.
# local
def xan_t18a_split_or(cs, ty, sv, k, sts, tacc):
    if (cs is None):
        return cons(True, [tacc, sts])
    else:
        return xan_let_ok(
            (r(xan_t18a_split_sts(head(cs), ty, sv, k, sts, None, None)))(),
            xan_t18a_split_or(tail(cs), ty, sv, k, al_at(r, 1), xan_append_fast(tacc, al_at(r, 0)))
        )

# Runtime split of one state by the exact runtime test of class `c` (contract section 3).
# local
def xan_t18a_cls_split(c, ty, sv, k, st):
    if al_eq(c, sym("any")):
        return cons(True, [[st], None])
    elif al_eq(c, sym("fix")):
        return xan_t18a_fix_split(sv, st)
    elif pairp(c):
        __xar_case_k = head(c)
        if al_equal(__xar_case_k, sym("pk")):
            return xan_t18a_pred_split(nth(1, c), sv, k, st)
        elif al_equal(__xar_case_k, sym("symlit")):
            return xan_t18a_eq_split(sv, head(tail(c)), st)
        elif al_equal(__xar_case_k, sym("opt")):
            return xan_t18a_split2(sym("nilc"), head(tail(c)), ty, sv, k, st)
        elif al_equal(__xar_case_k, sym("or")):
            return xan_t18a_split_or(tail(c), ty, sv, k, [st], None)
        else:
            return cons(None, ("Unmodelled type pattern " + format_sexp(ty) + " against a value of kind " + str(k)))
    else:
        __xar_case_k = c
        if al_equal(__xar_case_k, sym("int")):
            return xan_t18a_pred_split(sym("numberp"), sv, k, st)
        elif al_equal(__xar_case_k, sym("float")):
            return xan_t18a_pred_split(sym("f64p"), sv, k, st)
        elif al_equal(__xar_case_k, sym("str")):
            return xan_t18a_pred_split(sym("stringp"), sv, k, st)
        elif al_equal(__xar_case_k, sym("sym")):
            return xan_t18a_pred_split(sym("symbolp"), sv, k, st)
        elif al_equal(__xar_case_k, sym("nilc")):
            return xan_t18a_pred_split(sym("null"), sv, k, st)
        elif al_equal(__xar_case_k, sym("vec")):
            return xan_t18a_pred_split(sym("vecp"), sv, k, st)
        elif al_equal(__xar_case_k, sym("map")):
            return xan_t18a_pred_split(sym("mapp"), sv, k, st)
        elif al_equal(__xar_case_k, sym("list")):
            return xan_t18a_split2(sym("nilc"), [sym("pk"), sym("pairp"), sym("pair")], ty, sv, k, st)
        elif al_equal(__xar_case_k, sym("bool")):
            return xan_t18a_split2(sym("nilc"), [sym("symlit"), "t"], ty, sv, k, st)
        elif al_equal(__xar_case_k, sym("num")):
            return xan_t18a_split2(sym("int"), sym("float"), ty, sv, k, st)
        else:
            return cons(None, ("Unmodelled type pattern " + format_sexp(ty)))

# Runtime predicates whose kind-level verdicts can decide a union exactly.
# local
def xan_t18a_preds():
    return [
        sym("numberp"),
        sym("stringp"),
        sym("f64p"),
        sym("symbolp"),
        sym("null"),
        sym("pairp"),
        sym("vecp"),
        sym("mapp"),
        sym("pvecp"),
        sym("i64-vecp"),
        sym("i32-vecp"),
        sym("u8-vecp"),
        sym("f32-vecp"),
        sym("f64-vecp"),
        sym("pidp"),
        sym("slicep"),
        sym("strbufp"),
        sym("ext-bytes-p"),
        sym("mut-bytes-p"),
        sym("functionp")
    ]

# Does `(op v)` with polarity `pol` select exactly the `yes` members (no member undecided either way)?
# local
def xan_t18a_exact_p(op, pol: bool, ms, vs) -> bool:
    if (ms is None):
        return True
    elif al_eq(head(vs), sym("maybe")):
        return None
    else:
        p = xan_pred_kind_match(op, head(ms))
        want = (al_eq(head(vs), sym("yes")) if al_truthy(pol) else al_eq(head(vs), sym("no")))
        return (
            (xan_t18a_exact_p(op, pol, tail(ms), tail(vs)) if al_eq(al_eq(p, sym("yes")), want) else None)
            if (not al_eq(p, sym("maybe")))
            else None
        )

# First `(op . pol)` deciding the member verdicts exactly, or nil.
# local
def xan_t18a_find_pred(ops, ms, vs):
    if (ops is None):
        return None
    elif al_truthy(xan_t18a_exact_p(head(ops), True, ms, vs)):
        return cons(head(ops), True)
    elif al_truthy(xan_t18a_exact_p(head(ops), None, ms, vs)):
        return cons(head(ops), None)
    else:
        return xan_t18a_find_pred(tail(ops), ms, vs)

# Members whose verdict is `yes`.
# local
def xan_t18a_yes_members(ms, vs, acc):
    if (ms is None):
        return reverse(acc)
    elif al_eq(head(vs), sym("yes")):
        return xan_t18a_yes_members(tail(ms), tail(vs), cons(head(ms), acc))
    else:
        return xan_t18a_yes_members(tail(ms), tail(vs), acc)

# The binder value of a state that passed a test, at kind `k`: a `union-narrow` view of the scrutinee's root
# term (so later narrowing peels it), carrying the fixnum range when `k` is `int`.
# local
def xan_t18a_narrow(sv, k, st):
    if al_eq(k, sym("null")):
        return [sv, sym("null"), st]
    else:
        root = xan_vc_narrow_root_vid(sv, al_at(st, 1))
        ur = xan_st_app(st, ("union-narrow:" + str(k)), cons(sym("union-narrow"), k), [root], k)
        s2 = (
            xan_st_assume_range(tail(ur), head(ur), xan_fx_min(), xan_fx_max())
            if al_eq(k, sym("int"))
            else tail(ur)
        )
        return [head(ur), k, s2]

# Narrowed binder values for every matched state.
# local
def xan_t18a_narrow_all(sv, k, sts, acc):
    if (sts is None):
        return reverse(acc)
    else:
        return xan_t18a_narrow_all(sv, k, tail(sts), cons(xan_t18a_narrow(sv, k, head(sts)), acc))

# Split one state by type pattern class `c`: `(cons t (vec matched-values fall-states))` where each matched
# value is `(vec vid kind st)`. Static kinds decide what they can; an exact predicate narrows a union; anything
# else runs the class's own runtime test and gives the binder the class's natural kind.
def xan_t18a_ty_split(c, ty, sv, sk0, st):
    base = xan_t18a_base(sk0)
    ms = xan_t18a_members(base)
    vs = xan_list_map((lambda m: xan_t18a_cm(c, m)), ms)
    if al_truthy(xan_list_all_p((lambda v: al_eq(v, sym("yes"))), vs)):
        return cons(True, [[[sv, sk0, st]], None])
    elif al_truthy(xan_list_all_p((lambda v: al_eq(v, sym("no"))), vs)):
        return cons(True, [None, [st]])
    elif al_truthy(xan_list_any_p((lambda m: xan_t18a_rec_kind_p(m)), ms)):
        return cons(
            None,
            ("Unmodelled type pattern " + format_sexp(ty) + " against a value of kind " + str(base) + " (structural record member)")
        )
    else:
        fp = xan_t18a_find_pred(xan_t18a_preds(), ms, vs)
        if (not (fp is None)):
            return xan_t18a_ty_split_pred(head(fp), tail(fp), sv, base, xan_make_union_kind(xan_t18a_yes_members(ms, vs, None)), st)
        elif al_truthy(xan_t18a_nominal_members_p(ms, vs)):
            return xan_t18a_member_split(sv, ms, vs, st)
        else:
            return xan_t18a_ty_split_cls(c, ty, sv, base, st)

# Members that are pairwise-disjoint runtime classes decided by the verdicts: distinct struct / data types and nil.
# local
def xan_t18a_nominal_members_p(ms, vs) -> bool:
    return (
        xan_list_all_p(
            (lambda m: (
                al_eq(m, sym("null")) or
                (
                    pairp(m) and
                    (
                        (al_eq(head(m), sym("struct")) or al_eq(head(m), sym("data"))) and
                        (al_bool((tail(tail(m)) is None)) and al_bool((not al_truthy(xan_t18a_rec_kind_p(m)))))
                    )
                )
            )),
            ms
        )
        if al_truthy(xan_list_all_p((lambda v: al_bool((not al_eq(v, sym("maybe"))))), vs))
        else None
    )

# Case split on which member a value of a union of disjoint nominal types holds: a member-index term keyed by the
# exact member list (a value holds exactly one of them), so a later test of the same scrutinee closes the split.
# local
def xan_t18a_member_split(sv, ms, vs, st):
    root = xan_vc_narrow_root_vid(sv, al_at(st, 1))
    ir = xan_st_app(st, ("t18a-member:" + format_sexp(ms)), sym("t18a-member"), [root], sym("int"))
    return xan_t18a_member_states(sv, head(ir), ms, vs, 0, tail(ir), None, None)

# One state per member: matched members bind the value narrowed to that member, the others fall through.
# local
def xan_t18a_member_states(sv, mid: int, ms, vs, i: int, st, macc, facc):
    if (ms is None):
        return xan_let_ok((fp(xan_vc_prune_states(reverse(facc), None)))(), cons(True, [reverse(macc), fp]))
    else:
        si = xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(mid), xan_lin_const((0 - i))))
        return xan_let_ok(
            (pr(xan_vc_prune_states([si], None)))(),
            (xan_t18a_member_states(sv, mid, tail(ms), tail(vs), al_wrap((i + 1)), st, macc, facc) if (pr is None) else (xan_t18a_member_states(sv, mid, tail(ms), tail(vs), al_wrap((i + 1)), st, cons(xan_t18a_narrow(sv, head(ms), head(pr)), macc), facc) if al_eq(head(vs), sym("yes")) else xan_t18a_member_states(sv, mid, tail(ms), tail(vs), al_wrap((i + 1)), st, macc, cons(head(pr), facc))))
        )

# Exact-predicate split: the matched side narrows to the `yes` members (an unchecked `bool` stays unvalidated);
# the rejected side is case-split on the runtime tags of the `no` members, so later arms can close it.
# local
def xan_t18a_ty_split_pred(op, pol: bool, sv, base, nk, st):
    return xan_let_ok(
        (r(xan_t18a_pred_split(op, sv, base, st)))(),
        (
            lambda ms, fs, k, tags:
                xan_let_ok(
                    (fs2((cons(True, fs) if (tags is None) else xan_t18a_tag_split(sv, fs, tags, None))))(),
                    cons(True, [xan_t18a_narrow_all(sv, k, ms, None), fs2])
                )
        )((al_at(r, 0) if al_truthy(pol) else al_at(r, 1)), (al_at(r, 1) if al_truthy(pol) else al_at(r, 0)), (xan_utd_kind(nk) if al_truthy(xan_bool_or_opt_bool_p(nk)) else nk), xan_t18a_no_tags(xan_t18a_members(base), xan_list_map((lambda m: xan_t18a_cm_or_yes(op, pol, m)), xan_t18a_members(base)), None))
    )

# Membership of `m` on the rejected side of `(op v)` with polarity `pol`: `no` when the predicate selects it.
# local
def xan_t18a_cm_or_yes(op, pol: bool, m):
    p = al_eq(xan_pred_kind_match(op, m), sym("yes"))
    if al_eq(p, pol):
        return sym("yes")
    else:
        return sym("no")

# Distinct runtime tags of the rejected members, or nil when one has none (then no case split is made).
# local
def xan_t18a_no_tags(ms, vs, acc):
    if (ms is None):
        return reverse(acc)
    elif al_eq(head(vs), sym("yes")):
        return xan_t18a_no_tags(tail(ms), tail(vs), acc)
    else:
        tg = xan_kind_disjoint_tag(head(ms))
        if (tg is None):
            return None
        elif al_truthy(member(tg, acc)):
            return xan_t18a_no_tags(tail(ms), tail(vs), acc)
        else:
            return xan_t18a_no_tags(tail(ms), tail(vs), cons(tg, acc))

# One state per possible runtime tag of the value (a validated union holds one of its members' tags).
# local
def xan_t18a_tag_split(sv, sts, tags, acc):
    if (sts is None):
        return xan_vc_prune_states(reverse(acc), None)
    else:
        root = xan_vc_narrow_root_vid(sv, al_at(head(sts), 1))
        return xan_t18a_tag_split(sv, tail(sts), tags, xan_rev_append(xan_list_map((lambda tg: xan_st_assert_val_tag_eq(head(sts), root, tg)), tags), acc))

# Class-test split: the matched side gets the class's natural kind (its runtime test establishes it).
# local
def xan_t18a_ty_split_cls(c, ty, sv, base, st):
    nk = xan_t18a_nat_kind(c)
    if (nk is None):
        return cons(None, ("Unmodelled type pattern " + format_sexp(ty) + " against a value of kind " + str(base)))
    else:
        return xan_let_ok(
            (r(xan_t18a_cls_split(c, ty, sv, base, st)))(),
            cons(
                True,
                [xan_t18a_same_int(sv, base, xan_t18a_narrow_all(sv, nk, al_at(r, 0), None), None), al_at(r, 1)]
            )
        )

# A fixnum view of an exact-integer scrutinee equals it (LIA), as the `fixnump` narrowing of a typed `if` does.
# local
def xan_t18a_same_int(sv, base, brs, acc):
    if (brs is None):
        return reverse(acc)
    elif (al_eq(al_at(head(brs), 1), sym("int")) and al_truthy(xan_int_k_p(base))):
        b = head(brs)
        return xan_t18a_same_int(sv, base, tail(brs), cons(
            [
                al_at(b, 0),
                sym("int"),
                xan_st_add_eq_int(al_at(b, 2), xan_lin_add(xan_lin_var(al_at(b, 0)), xan_lin_var_c(sv, -1)))
            ],
            acc
        ))
    else:
        return xan_t18a_same_int(sv, base, tail(brs), cons(head(brs), acc))

# Value kind of a map kind (`any` for a bare `map`).
# local
def xan_t18a_map_vk(k):
    if (pairp(k) and al_eq(head(k), sym("map")) and pairp(tail(k))):
        return tail(tail(k))
    else:
        return sym("any")

# True for a bare or parameterized map kind.
# local
def xan_t18a_map_k_p(k) -> bool:
    return (al_eq(k, sym("map")) or (pairp(k) and al_eq(head(k), sym("map"))))

# Map views of a scrutinee: `(cons t (vec rows fall-states))`, each row `(vec map-term value-kind st)`. A value
# that may not be a map is split on `mapp` first; a structural record (struct-encoded) fails closed.
# local
def xan_t18a_map_view(sv, sk0, st):
    base = xan_t18a_base(sk0)
    ms = xan_t18a_members(base)
    maps = xan_t18a_filter((lambda m: xan_t18a_map_k_p(m)), ms)
    anyp = xan_list_any_p((lambda m: xan_t18a_opaque_p(m)), ms)
    if al_truthy(xan_t18a_map_k_p(base)):
        return cons(True, [[[sv, xan_t18a_map_vk(base), st]], None])
    elif al_truthy(xan_list_any_p((lambda m: xan_t18a_rec_kind_p(m)), ms)):
        return cons(
            None,
            ("Unmodelled record pattern on a structural record value of kind " + str(base) + " (alien-verify models record patterns over map values)")
        )
    elif ((maps is None) and (not al_truthy(anyp))):
        return cons(True, [None, [st]])
    else:
        mk = (head(maps) if ((not al_truthy(anyp)) and (tail(maps) is None)) else sym("map"))
        return xan_let_ok(
            (r(xan_t18a_pred_split(sym("mapp"), sv, base, st)))(),
            cons(
                True,
                [
                    xan_list_map(
                        (lambda b: [al_at(b, 0), xan_t18a_map_vk(mk), al_at(b, 2)]),
                        xan_t18a_narrow_all(sv, mk, al_at(r, 0), None)
                    ),
                    al_at(r, 1)
                ]
            )
        )

# Keep the elements satisfying `pred`.
# local
def xan_t18a_filter(pred, xs):
    if (xs is None):
        return None
    elif al_truthy(pred(head(xs))):
        return cons(head(xs), xan_t18a_filter(pred, tail(xs)))
    else:
        return xan_t18a_filter(pred, tail(xs))

# A member kind that says nothing about the runtime value (`any`, a type parameter or an unvalidated kind).
# local
def xan_t18a_opaque_p(m) -> bool:
    return (
        True
        if al_eq(m, sym("any"))
        else (True if (pairp(m) and al_eq(head(m), sym("tparam"))) else xan_utd_p(m))
    )

# Match a sub-pattern against one value on one state (field values are never trusted invariant carriers).
# local
def xan_t18a_sub(p, vid, k, env, st, genv):
    return xan_vc_match_arm_sts(p, vid, k, env, [st], genv, None, None, None, None)

# Pending defaults of an arm, in written order, under a reserved environment key.
# local
def xan_t18a_pend_key():
    return sym("__xt18a_pend")

# Rows `(vec env st present-count)` from matched `(env . st)` pairs.
# local
def xan_t18a_rows(ests, cnt: int, acc):
    if (ests is None):
        return acc
    else:
        return xan_t18a_rows(tail(ests), cnt, cons([head(head(ests)), tail(head(ests)), cnt], acc))

# One field on one row: probe presence (`map-has`, the same term user code reads) and the value, then apply the
# field's mode. Returns `(cons t (vec rows fall-states))`.
# local
def xan_t18a_field_row(k, mode, idx: int, sub, mid, vk, row, genv):
    env = al_at(row, 0)
    cnt = al_at(row, 2)
    kr = xan_st_lit(al_at(row, 1), k, sym("sym"))
    hr = xan_st_app(tail(kr), "map-has", sym("map-has"), [mid, head(kr)], sym("bool"))
    vr = xan_st_app(tail(hr), "t18a-map-get", sym("t18a-map-get"), [mid, head(kr)], vk)
    s0 = tail(vr)
    uk = xan_utd_kind(vk)
    return xan_let_ok(
        (ps(xan_vc_prune_states([xan_st_add_tne(s0, head(hr), xan_st_false_id())], None)))(as_(xan_vc_prune_states([xan_st_add_teq(s0, head(hr), xan_st_false_id())], None))),
        (cons(
            True,
            [
                xan_append_fast(
                    xan_list_map(
                        (lambda s: [(env if al_eq(sub, sym("_")) else map_put(env, sub, cons(head(vr), uk))), s, al_wrap((cnt + 1))]),
                        ps
                    ),
                    xan_list_map(
                        (lambda s: [
                            map_put(env, xan_t18a_pend_key(), xan_append_fast(al_map_get_or(env, xan_t18a_pend_key(), None), [cons(sub, idx)])),
                            s,
                            cnt
                        ]),
                        as_
                    )
                ),
                None
            ]
        ) if al_eq(mode, sym("dflt")) else xan_t18a_field_sub(mode, sub, head(vr), uk, env, cnt, ps, as_, genv))
    )

# Required / optional field: the sub-pattern runs on the present value; an absent optional key matches it
# against nil, an absent required key falls through.
# local
def xan_t18a_field_sub(mode, sub, vid, uk, env, cnt: int, ps, as_, genv):
    return xan_let_ok(
        (pr((cons(True, [None, None]) if (ps is None) else xan_t18a_sub(sub, vid, uk, env, head(ps), genv))))(
            ar(
                (
                    cons(True, [None, None])
                    if ((as_ is None) or al_eq(mode, sym("req")))
                    else xan_t18a_sub(sub, xan_st_false_id(), sym("null"), env, head(as_), genv)
                )
            )
        ),
        cons(
            True,
            [
                xan_t18a_rows(al_at(ar, 0), cnt, xan_t18a_rows(al_at(pr, 0), al_wrap((cnt + 1)), None)),
                xan_append_fast(
                    al_at(pr, 1),
                    xan_append_fast(al_at(ar, 1), (as_ if al_eq(mode, sym("req")) else None))
                )
            ]
        )
    )

# Apply one field to every row.
# local
def xan_t18a_field_rows(f, mid, vk, rows, genv, racc, facc):
    if (rows is None):
        return cons(True, [racc, facc])
    else:
        spec = head(tail(head(tail(f))))
        return xan_let_ok(
            (r(xan_t18a_field_row(nth(0, spec), nth(1, spec), nth(2, spec), nth(2, f), mid, vk, head(rows), genv)))(),
            xan_t18a_field_rows(f, mid, vk, tail(rows), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )

# Apply the fields in written order (a nested record's probes run only on rows where its parent field matched).
# local
def xan_t18a_fields(fs, mid, vk, rows, genv, facc):
    if ((fs is None) or (rows is None)):
        return cons(True, [rows, facc])
    else:
        return xan_let_ok(
            (r(xan_t18a_field_rows(head(fs), mid, vk, rows, genv, None, None)))(),
            xan_t18a_fields(tail(fs), mid, vk, al_at(r, 0), genv, xan_append_fast(facc, al_at(r, 1)))
        )

# Number of distinct literal keys a state's hypotheses prove present in map term `mid` (`map-has` terms
# recorded as not false): a sound lower bound on the map's length.
# local
def xan_t18a_known_keys(mid, st):
    return xan_proper_list_len(xan_t18a_known_loop(mid, al_at(st, 1), al_at(st, 5), None))

# Loop of xan-t18a-known-keys over the term-disequality hypotheses.
# local
def xan_t18a_known_loop(mid, terms, tnes, acc):
    if (tnes is None):
        return acc
    else:
        p = head(tnes)
        hid = (head(p) if al_num_eq(tail(p), xan_st_false_id()) else (tail(p) if al_num_eq(head(p), xan_st_false_id()) else -1))
        d = (terms.get(hid) if (hid in terms) else None)
        kid = (
            head(tail(al_at(d, 2)))
            if ((not (d is None)) and
                al_eq(al_at(d, 0), sym("app")) and
                al_eq(al_at(d, 1), sym("map-has")) and
                pairp(al_at(d, 2)) and
                al_num_eq(head(al_at(d, 2)), mid) and
                pairp(tail(al_at(d, 2))) and
                al_truthy(xan_t18a_lit_sym_term_p(head(tail(al_at(d, 2))), terms)))
            else None
        )
        return xan_t18a_known_loop(mid, terms, tail(tnes), (acc if ((kid is None) or al_truthy(member(kid, acc))) else cons(kid, acc)))

# True for a hash-consed symbol literal term (distinct ids are distinct symbols).
# local
def xan_t18a_lit_sym_term_p(tid, terms) -> bool:
    d = (terms.get(tid) if (tid in terms) else None)
    return (
        al_bool((not (d is None))) and
        (
            al_eq(al_at(d, 0), sym("app")) and
            (
                pairp(al_at(d, 1)) and
                (
                    al_eq(head(al_at(d, 1)), sym("lit")) and
                    (
                        symbolp(tail(al_at(d, 1))) and
                        (al_bool((not (tail(al_at(d, 1)) is None))) and al_eq(al_at(d, 3), sym("sym")))
                    )
                )
            )
        )
    )

# Closed record: the map's length equals the number of listed keys present on the row (and is at least the
# number of distinct keys the path already proves present).
# local
def xan_t18a_closed_rows(mid, rows, macc, facc):
    if (rows is None):
        return cons(True, [macc, facc])
    else:
        row = head(rows)
        cnt = al_at(row, 2)
        lr = xan_st_app(al_at(row, 1), "t18a-map-len", sym("t18a-map-len"), [mid], sym("int"))
        lid = head(lr)
        s1 = xan_st_add_le(
            tail(lr),
            xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(xan_t18a_known_keys(mid, tail(lr))))
        )
        return xan_let_ok(
            (mp(
                xan_vc_prune_states(
                    [xan_st_add_eq_int(s1, xan_lin_add(xan_lin_var(lid), xan_lin_const((0 - cnt))))],
                    None
                )
            ))(
                fp(
                    xan_vc_prune_states(
                        [
                            xan_st_add_le(s1, xan_lin_add(xan_lin_var(lid), xan_lin_const((1 - cnt)))),
                            xan_st_add_le(s1, xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const((cnt + 1))))
                        ],
                        None
                    )
                )
            ),
            xan_t18a_closed_rows(mid, tail(rows), xan_append_fast(macc, xan_list_map((lambda s: cons(al_at(row, 0), s)), mp)), xan_append_fast(facc, fp))
        )

# A record pattern on one map view.
# local
def xan_t18a_rec_row(closed, fs, mv, env, genv):
    return xan_let_ok(
        (r(xan_t18a_fields(fs, al_at(mv, 0), al_at(mv, 1), [[env, al_at(mv, 2), 0]], genv, None)))(),
        (
            xan_let_ok(
                (c(xan_t18a_closed_rows(al_at(mv, 0), al_at(r, 0), None, None)))(),
                cons(True, [al_at(c, 0), xan_append_fast(al_at(r, 1), al_at(c, 1))])
            )
            if al_truthy(closed)
            else cons(
                True,
                [xan_list_map((lambda row: cons(al_at(row, 0), al_at(row, 1))), al_at(r, 0)), al_at(r, 1)]
            )
        )
    )

# A record pattern on every map view.
# local
def xan_t18a_rec_views(closed, fs, mvs, env, genv, macc, facc):
    if (mvs is None):
        return cons(True, [macc, facc])
    else:
        return xan_let_ok(
            (r(xan_t18a_rec_row(closed, fs, head(mvs), env, genv)))(),
            xan_t18a_rec_views(closed, fs, tail(mvs), env, genv, xan_append_fast(macc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )

# True for a pattern this shard models (`__xt18a_end` is the typed-match fallthrough marker).
def xan_t18a_pat_p(pat) -> bool:
    return (
        True
        if al_eq(pat, sym("__xt18a_end"))
        else al_or(xan_t18a_new_pat_p(pat), lambda: (pairp(pat) and al_eq(head(pat), sym("__xt18a_srec"))))
    )

# Match a Wave-T18A pattern on one state: `(cons t (vec matched-(env . st) fall-states))` like xan-vc-match-pat.
def xan_t18a_vc_match_pat(pat, sv, sk0, env, st, genv, trust_inv):
    if al_eq(pat, sym("__xt18a_end")):
        return cons(
            None,
            "Match failure: a typed match falls through every arm on a reachable path (runtime error \"Match failure\")"
        )
    elif al_eq(head(pat), sym("__xt18a_ty")):
        ty = head(tail(head(tail(pat))))
        return xan_let_ok(
            (c(xan_t18a_ty_class(ty, genv)))(
                cs(xan_t18a_bool_cases(sv, sk0, st)),
                sp(xan_t18a_ty_split_sts(c, ty, sv, sk0, cs, None, None))
            ),
            xan_t18a_ty_subs(nth(2, pat), al_at(sp, 0), env, genv, trust_inv, None, al_at(sp, 1))
        )
    elif al_eq(head(pat), sym("__xt18a_srec")):
        return xan_t18a_vc_srec(pat, sv, sk0, env, st, genv)
    else:
        return xan_let_ok(
            (mv(xan_t18a_map_view(sv, sk0, st)))(r(xan_t18a_rec_views(al_eq(head(head(tail(head(tail(pat))))), sym("closed")), tail(tail(pat)), al_at(mv, 0), env, genv, None, None))),
            cons(True, [al_at(r, 0), xan_append_fast(al_at(mv, 1), al_at(r, 1))])
        )

# Type pattern split over several states: `(cons t (vec matched-values fall-states))` as `xan-t18a-ty-split`.
# local
def xan_t18a_ty_split_sts(c, ty, sv, sk0, sts, macc, facc):
    if (sts is None):
        return cons(True, [macc, facc])
    else:
        return xan_let_ok(
            (r(xan_t18a_ty_split(c, ty, sv, sk0, head(sts))))(),
            xan_t18a_ty_split_sts(c, ty, sv, sk0, tail(sts), xan_append_fast(macc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )

# Case split of a validated scrutinee with a `bool` member (a validated `bool` is exactly `t` or `nil`): the value is
# `t` (symbol tag), `nil` (null tag) or, when other members remain, neither (tagged by those members when each has a
# disjoint tag), so the `t` and `nil` arms of a typed match each close their half. An unvalidated value is not split.
# local
def xan_t18a_bool_cases(sv, sk0, st):
    ms = (None if al_truthy(xan_utd_p(sk0)) else xan_t18a_members(xan_t18a_base(sk0)))
    if (not al_truthy(member(sym("bool"), ms))):
        return cons(True, [st])
    else:
        root = xan_vc_narrow_root_vid(sv, al_at(st, 1))
        others = xan_t18a_filter((lambda m: al_bool((not al_eq(m, sym("bool"))))), ms)
        tags = xan_t18a_no_tags(others, xan_list_map((lambda m: sym("no")), others), None)
        rest = xan_t18a_bool_ne(sv, root, st)
        rs = (None if (others is None) else ([rest] if (tags is None) else xan_list_map((lambda tg: xan_st_assert_val_tag_eq(rest, root, tg)), tags)))
        return xan_vc_prune_states(
            cons(
                xan_t18a_bool_is(sv, root, xan_st_true_id(), 3, st),
                cons(xan_t18a_bool_is(sv, root, xan_st_false_id(), 14, st), rs)
            ),
            None
        )

# State where the scrutinee (its narrowed view and root term alike, one runtime value) is the boolean term `b`.
# local
def xan_t18a_bool_is(sv, root, b: int, tag: int, st):
    return xan_st_assert_val_tag_eq(xan_st_add_teq(xan_st_add_teq(st, sv, b), root, b), root, tag)

# State where the scrutinee is neither `t` nor `nil`.
# local
def xan_t18a_bool_ne(sv, root, st):
    s1 = xan_st_add_tne(xan_st_add_tne(st, sv, xan_st_true_id()), sv, xan_st_false_id())
    return xan_st_add_tne(xan_st_add_tne(s1, root, xan_st_true_id()), root, xan_st_false_id())

# The inner pattern of a type pattern on every narrowed value.
# A value narrowed to a data type is expanded into its variants first, as the ADT match does for its scrutinee.
# local
def xan_t18a_ty_subs(p, brs, env, genv, trust_inv, macc, facc):
    if (brs is None):
        return cons(True, [macc, facc])
    else:
        b = head(brs)
        k = al_at(b, 1)
        adt = (pairp(k) and al_eq(head(k), sym("data")))
        return xan_let_ok(
            (sts(
                (
                    xan_vc_expand_adt_sts(al_at(b, 0), k, [al_at(b, 2)], genv, None)
                    if al_truthy(adt)
                    else cons(True, [al_at(b, 2)])
                )
            ))(
                r(
                    xan_vc_match_arm_sts(
                        p,
                        al_at(b, 0),
                        k,
                        env,
                        sts,
                        genv,
                        None,
                        (al_bool((not al_truthy(xan_utd_p(k)))) if al_truthy(trust_inv) else None),
                        None,
                        None
                    )
                )
            ),
            xan_t18a_ty_subs(p, tail(brs), env, genv, trust_inv, xan_append_fast(macc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )

# Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
def xan_t18a_dg_p(g) -> bool:
    return (
        pairp(g) and
        (
            al_eq(head(g), sym("__xt18a_dg")) and
            (pairp(tail(g)) and (pairp(head(tail(g))) and al_eq(head(head(tail(g))), sym("__xt18a_ds"))))
        )
    )

# True when a clause guard is a real `:when` guard (not only the carrier of defaults).
def xan_t18a_real_guard_p(hasg, g) -> bool:
    return (
        al_bool((not (al_truthy(xan_t18a_dg_p(g)) and al_eq(nth(2, g), True))))
        if al_truthy(hasg)
        else None
    )

# Guard phase of a match arm: phase 2 first (every pending default of each matched state, in written order,
# evaluated in the scope enclosing the match), then the real `:when` guard. Returns `(cons t (run . guard-false))`.
def xan_t18a_guard_ests(hasg, guard, ests, env, genv):
    if al_truthy(xan_t18a_dg_p(guard)):
        return xan_let_ok(
            (e2(xan_t18a_run_dflts(ests, tail(head(tail(guard))), env, genv, None)))(),
            (
                cons(True, cons(e2, None))
                if al_eq(nth(2, guard), True)
                else xan_vc_eval_guard_ests(nth(2, guard), e2, genv, None, None)
            )
        )
    elif al_truthy(xan_list_any_p((lambda es: al_bool((xan_t18a_pend_key() in head(es)))), ests)):
        return cons(None, "Internal verifier error: record pattern defaults without their carrier guard")
    elif al_truthy(hasg):
        return xan_vc_eval_guard_ests(guard, ests, genv, None, None)
    else:
        return cons(True, cons(ests, None))

# Run the pending defaults of every matched state.
# local
def xan_t18a_run_dflts(ests, ds, env, genv, acc):
    if (ests is None):
        return cons(True, acc)
    else:
        es = head(ests)
        pend = al_map_get_or(head(es), xan_t18a_pend_key(), None)
        return xan_let_ok(
            (r(xan_t18a_run_pend(pend, ds, env, [cons(map_del(head(es), xan_t18a_pend_key()), tail(es))], genv)))(),
            (
                cons(None, "Verification failed: branch limit (128) exceeded")
                if (al_wrap((xan_proper_list_len(acc) + xan_proper_list_len(r))) > 128)
                else xan_t18a_run_dflts(tail(ests), ds, env, genv, xan_append_fast(acc, r))
            )
        )

# Evaluate pending defaults `(binder . index)` in order on every state, binding each result.
# local
def xan_t18a_run_pend(pend, ds, env, ests, genv):
    if (pend is None):
        return cons(True, ests)
    else:
        return xan_let_ok(
            (r(xan_t18a_eval_dflt(head(head(pend)), nth(tail(head(pend)), ds), env, ests, genv, None)))(),
            xan_t18a_run_pend(tail(pend), ds, env, r, genv)
        )

# One default on every state: evaluated with the enclosing environment, bound into the arm's environment.
# local
def xan_t18a_eval_dflt(b, d, env, ests, genv, acc):
    if (ests is None):
        return cons(True, acc)
    else:
        es = head(ests)
        return xan_let_ok(
            (brs(xan_vc_eval(d, env, tail(es), genv, None)))(),
            xan_t18a_eval_dflt(b, d, env, tail(ests), genv, xan_append_fast(
                acc,
                xan_list_map(
                    (lambda br: cons(
                        (head(es) if al_eq(b, sym("_")) else map_put(head(es), b, cons(al_at(br, 0), al_at(br, 1)))),
                        al_at(br, 2)
                    )),
                    brs
                )
            ))
        )

# A typed match carries the `__xt18a_end` arm (its static exhaustiveness belongs to the compiler's checker).
def xan_t18a_typed_cls_p(cls) -> bool:
    return (
        xan_list_any_p((lambda cl: (pairp(cl) and al_eq(head(cl), sym("__xt18a_end")))), cls)
        if pairp(cls)
        else None
    )

# Pattern heads the audit walks as structure: record, field and type encodings.
def xan_t18a_pat_head_p(hd) -> bool:
    return (
        al_eq(hd, sym("__xt18a_rec")) or
        (
            al_eq(hd, sym("__xt18a_f")) or
            (
                al_eq(hd, sym("__xt18a_ty")) or
                (al_eq(hd, sym("__xt18a_srec")) or al_eq(hd, sym("__xt18a_sf")))
            )
        )
    )

# Expression heads of the synthetic default carrier.
def xan_t18a_expr_head_p(hd) -> bool:
    return (al_eq(hd, sym("__xt18a_dg")) or al_eq(hd, sym("__xt18a_ds")))

# True when every arm of a match can run on a structural record scrutinee: record, type, wildcard and
# fallthrough-marker patterns only.
def xan_t18a_t15_arms_p(cls) -> bool:
    return xan_list_all_p(
        (lambda cl: (
            (
                lambda p:
                    (
                        True
                        if al_eq(p, sym("_"))
                        else (True if al_eq(p, sym("__xt18a_end")) else xan_t18a_new_pat_p(p))
                    )
            )(head(cl))
            if pairp(cl)
            else None
        )),
        cls
    )

# Wave-T15 delegation for `(match r ...)` on a record value `r`: record patterns are resolved against the record's
# declared fields (accessors, presence flags, closedness) and the arms are rewritten by the Wave-T15 walker.
def xan_t18a_t15_match(e, sr, wenv, want):
    rc = al_at(wenv, 1)
    cls = xan_list_map(
        (lambda cl: cons(xan_t18a_t15_pat(head(cl), al_at(sr, 2), rc), tail(cl))),
        tail(tail(e))
    )
    r = xan_t15_rw_arms(cls, wenv, want, True, None, None)
    if (al_at(r, 0) is None):
        return r
    else:
        return xan_t15_ok(cons(sym("match"), cons(al_at(sr, 1), al_at(r, 1))), xan_t15_join_kinds(al_at(r, 2)))

# Resolve one pattern against record shape `sname` (other patterns are kept).
# local
def xan_t18a_t15_pat(p, sname: str, rc):
    if (pairp(p) and al_eq(head(p), sym("__xt18a_ty"))):
        return [sym("__xt18a_ty"), head(tail(p)), xan_t18a_t15_pat(nth(2, p), sname, rc)]
    elif (pairp(p) and al_eq(head(p), sym("__xt18a_rec")) and (sname in al_at(rc, 1))):
        ri = (al_at(rc, 1)).get(sname)
        fs = tail(tail(p))
        listed = xan_list_map((lambda f: str(head(head(tail(head(tail(f))))))), fs)
        return cons(
            sym("__xt18a_srec"),
            cons(
                [
                    sym("quote"),
                    [
                        al_eq(head(head(tail(head(tail(p))))), sym("closed")),
                        al_at(ri, 1),
                        xan_t18a_t15_unlisted(ri, al_at(ri, 2), listed, None)
                    ]
                ],
                xan_list_map((lambda f: xan_t18a_t15_field(f, ri, rc)), fs)
            )
        )
    else:
        return p

# Presence of every declared key a pattern does not list: `t` (required, always present), `(slot accessor)` (a
# never-nil optional key) or its flag accessor.
# local
def xan_t18a_t15_unlisted(ri, fs, listed, acc):
    if (fs is None):
        return reverse(acc)
    elif al_truthy(member(al_at(head(fs), 0), listed)):
        return xan_t18a_t15_unlisted(ri, tail(fs), listed, acc)
    else:
        return xan_t18a_t15_unlisted(ri, tail(fs), listed, cons(
            (True if al_truthy(al_at(head(fs), 1)) else ([sym("slot"), xan_t15_rec_op(al_at(ri, 0), xan_t15_kfield(al_at(head(fs), 3)))] if al_truthy(xan_t15_nonnil_ty_p(al_at(head(fs), 2))) else xan_t15_rec_op(al_at(ri, 0), xan_t15_hfield(al_at(head(fs), 3))))),
            acc
        ))

# One field: `(__xt18a_sf (quote (k mode idx value-accessor presence-accessor)) sub)`; an undeclared key has no
# accessors, a required key no presence flag, and an optional key of a never-nil type is present exactly when its
# slot is non-nil (`slot`, the Wave-T15 get-or rule); a record sub-pattern of a record-typed field is resolved too.
# local
def xan_t18a_t15_field(f, ri, rc):
    spec = head(tail(head(tail(f))))
    k = str(head(spec))
    fd = xan_t18a_t15_field_of(al_at(ri, 2), k)
    kacc = (None if (fd is None) else xan_t15_rec_op(al_at(ri, 0), xan_t15_kfield(al_at(fd, 3))))
    hacc = (None if ((fd is None) or al_truthy(al_at(fd, 1))) else (sym("slot") if al_truthy(xan_t15_nonnil_ty_p(al_at(fd, 2))) else xan_t15_rec_op(al_at(ri, 0), xan_t15_hfield(al_at(fd, 3)))))
    fty = (None if (fd is None) else al_at(fd, 2))
    sub = (
        xan_t18a_t15_pat(nth(2, f), str(fty), rc)
        if (symbolp(fty) and (not (fty is None)) and (str(fty) in al_at(rc, 1)))
        else nth(2, f)
    )
    return [sym("__xt18a_sf"), [sym("quote"), [head(spec), nth(1, spec), nth(2, spec), kacc, hacc]], sub]

# Declared field of a record shape by key.
# local
def xan_t18a_t15_field_of(fs, k: str):
    if (fs is None):
        return None
    elif al_equal(al_at(head(fs), 0), k):
        return head(fs)
    else:
        return xan_t18a_t15_field_of(tail(fs), k)

# Evaluate accessor `acc` on the scrutinee through a reserved binder, reusing the struct model's facts.
# local
def xan_t18a_acc_env(sv, sk, env):
    return map_put(env, sym("__xt18a_s"), cons(sv, sk))

# One resolved field on one row `(vec env st)`: returns `(cons t (vec rows fall-states))`.
# local
def xan_t18a_sfield_row(spec, sub, sv, sk, rclosed: bool, row, genv):
    env = al_at(row, 0)
    st = al_at(row, 1)
    mode = nth(1, spec)
    kacc = nth(3, spec)
    hacc = nth(4, spec)
    if ((kacc is None) and (not al_truthy(rclosed))):
        return cons(
            None,
            ("Unmodelled record pattern: key " + str(head(spec)) + " is not declared by an open record type")
        )
    elif (kacc is None):
        return xan_t18a_sfield_absent(spec, sub, env, st, genv)
    elif al_eq(hacc, sym("slot")):
        return xan_t18a_sfield_slot(spec, sub, sv, sk, env, st, genv)
    else:
        return xan_let_ok(
            (pr(
                (
                    cons(True, cons([st], None))
                    if (hacc is None)
                    else xan_vc_eval_cond([hacc, sym("__xt18a_s")], xan_t18a_acc_env(sv, sk, env), st, genv)
                )
            ))(
                vr(xan_t18a_sfield_present(spec, sub, sv, sk, env, head(pr), genv, None, None)),
                ar(xan_t18a_sfield_absent_all(spec, sub, env, tail(pr), genv, None, None))
            ),
            cons(
                True,
                [xan_append_fast(al_at(vr, 0), al_at(ar, 0)), xan_append_fast(al_at(vr, 1), al_at(ar, 1))]
            )
        )

# Never-nil optional field: read the slot once; its nil side is the absent key, its non-nil side the present value.
# local
def xan_t18a_sfield_slot(spec, sub, sv, sk, env, st, genv):
    return xan_let_ok(
        (brs(xan_vc_eval([nth(3, spec), sym("__xt18a_s")], xan_t18a_acc_env(sv, sk, env), st, genv, None)))(vs(xan_t18a_views_all(brs, genv, None))),
        (
            lambda nils, vals:
                xan_let_ok(
                    (pr(xan_t18a_sfield_views(nth(1, spec), sub, env, vals, genv, None, None)))(ar(xan_t18a_sfield_absent_all(spec, sub, env, xan_list_map((lambda v: al_at(v, 2)), nils), genv, None, None))),
                    cons(
                        True,
                        [xan_append_fast(al_at(pr, 0), al_at(ar, 0)), xan_append_fast(al_at(pr, 1), al_at(ar, 1))]
                    )
                )
        )(xan_t18a_filter((lambda v: al_eq(al_at(v, 1), sym("null"))), vs), xan_t18a_filter((lambda v: al_bool((not al_eq(al_at(v, 1), sym("null"))))), vs))
    )

# Non-nil views of every read branch.
# local
def xan_t18a_views_all(brs, genv, acc):
    if (brs is None):
        return cons(True, acc)
    else:
        return xan_let_ok(
            (vs(xan_t18a_nonnull_views(head(brs), genv)))(),
            xan_t18a_views_all(tail(brs), genv, xan_append_fast(acc, vs))
        )

# Present field on every state: read the value and match (or bind) the sub-pattern.
# local
def xan_t18a_sfield_present(spec, sub, sv, sk, env, sts, genv, racc, facc):
    if (sts is None):
        return cons(True, [racc, facc])
    else:
        return xan_let_ok(
            (brs(xan_vc_eval([nth(3, spec), sym("__xt18a_s")], xan_t18a_acc_env(sv, sk, env), head(sts), genv, None)))(r(xan_t18a_sfield_brs(nth(1, spec), sub, env, brs, genv, None, None))),
            xan_t18a_sfield_present(spec, sub, sv, sk, env, tail(sts), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )

# Match or bind the sub-pattern on every read value branch; a nullable slot is split on `null` first so the
# non-nil side carries the narrowed kind (exact: a nil value simply matches the sub-pattern against nil).
# local
def xan_t18a_sfield_brs(mode, sub, env, brs, genv, racc, facc):
    if (brs is None):
        return cons(True, [racc, facc])
    else:
        b = head(brs)
        return xan_let_ok(
            (vs(xan_t18a_nonnull_views(b, genv)))(),
            xan_let_ok(
                (r(xan_t18a_sfield_views(mode, sub, env, vs, genv, None, None)))(),
                xan_t18a_sfield_brs(mode, sub, env, tail(brs), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
            )
        )

# Views `(vec vid kind st)` of a read value: itself, or for a nullable kind its nil and narrowed non-nil sides.
# local
def xan_t18a_nonnull_views(b, genv):
    if (not al_truthy(xan_opt_kind_p(xan_strip_utd(al_at(b, 1))))):
        return cons(True, [b])
    else:
        env = map_put({}, sym("__xt18a_v"), cons(al_at(b, 0), al_at(b, 1)))
        return xan_let_ok(
            (cr(xan_vc_eval_cond([sym("null"), sym("__xt18a_v")], env, al_at(b, 2), genv)))(),
            (
                lambda nn:
                    cons(
                        True,
                        xan_append_fast(
                            xan_list_map((lambda s: [xan_st_false_id(), sym("null"), s]), head(cr)),
                            xan_list_map(
                                (lambda es: (lambda bk: [head(bk), tail(bk), tail(es)])(head(es).get(sym("__xt18a_v")))),
                                nn
                            )
                        )
                    )
            )(xan_vc_narrow_nonnull_ests(
                    [sym("null"), sym("__xt18a_v")],
                    None,
                    xan_vc_tag_env(env, tail(cr), None)
                ))
        )

# Match or bind the sub-pattern on each value view.
# local
def xan_t18a_sfield_views(mode, sub, env, vs, genv, racc, facc):
    if (vs is None):
        return cons(True, [racc, facc])
    elif al_eq(mode, sym("dflt")):
        b = head(vs)
        return xan_t18a_sfield_views(mode, sub, env, tail(vs), genv, cons(
            [(env if al_eq(sub, sym("_")) else map_put(env, sub, cons(al_at(b, 0), al_at(b, 1)))), al_at(b, 2)],
            racc
        ), facc)
    else:
        b = head(vs)
        return xan_let_ok(
            (r(
                xan_vc_match_arm_sts(
                    sub,
                    al_at(b, 0),
                    al_at(b, 1),
                    env,
                    [al_at(b, 2)],
                    genv,
                    None,
                    None,
                    None,
                    None
                )
            ))(),
            xan_t18a_sfield_views(mode, sub, env, tail(vs), genv, xan_append_fast(racc, xan_list_map((lambda es: [head(es), tail(es)]), al_at(r, 0))), xan_append_fast(facc, al_at(r, 1)))
        )

# Absent field on every state.
# local
def xan_t18a_sfield_absent_all(spec, sub, env, sts, genv, racc, facc):
    if (sts is None):
        return cons(True, [racc, facc])
    else:
        return xan_let_ok(
            (r(xan_t18a_sfield_absent(spec, sub, env, head(sts), genv)))(),
            xan_t18a_sfield_absent_all(spec, sub, env, tail(sts), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )

# Absent field on one state: a required key falls through, an optional one matches nil, a default is pending.
# local
def xan_t18a_sfield_absent(spec, sub, env, st, genv):
    mode = nth(1, spec)
    if al_eq(mode, sym("req")):
        return cons(True, [None, [st]])
    elif al_eq(mode, sym("dflt")):
        return cons(
            True,
            [
                [
                    [
                        map_put(env, xan_t18a_pend_key(), xan_append_fast(al_map_get_or(env, xan_t18a_pend_key(), None), [cons(sub, nth(2, spec))])),
                        st
                    ]
                ],
                None
            ]
        )
    else:
        return xan_let_ok(
            (r(xan_vc_match_arm_sts(sub, xan_st_false_id(), sym("null"), env, [st], genv, None, None, None, None)))(),
            cons(True, [xan_list_map((lambda es: [head(es), tail(es)]), al_at(r, 0)), al_at(r, 1)])
        )

# Apply one resolved field to every row.
# local
def xan_t18a_sfield_rows(f, sv, sk, rclosed: bool, rows, genv, racc, facc):
    if (rows is None):
        return cons(True, [racc, facc])
    else:
        return xan_let_ok(
            (r(xan_t18a_sfield_row(head(tail(head(tail(f)))), nth(2, f), sv, sk, rclosed, head(rows), genv)))(),
            xan_t18a_sfield_rows(f, sv, sk, rclosed, tail(rows), genv, xan_append_fast(racc, al_at(r, 0)), xan_append_fast(facc, al_at(r, 1)))
        )

# Closed pattern on a closed record: every declared key the pattern does not list must be absent.
# local
def xan_t18a_unlisted_rows(accs, sv, sk, rows, genv, facc):
    if ((accs is None) or (rows is None)):
        return cons(True, [rows, facc])
    elif al_eq(head(accs), True):
        return cons(True, [None, xan_append_fast(facc, xan_list_map((lambda r: al_at(r, 1)), rows))])
    elif pairp(head(accs)):
        return xan_let_ok(
            (r(xan_t18a_slot_rows(head(tail(head(accs))), sv, sk, rows, genv, None, None)))(),
            xan_t18a_unlisted_rows(tail(accs), sv, sk, al_at(r, 0), genv, xan_append_fast(facc, al_at(r, 1)))
        )
    else:
        return xan_let_ok(
            (r(xan_t18a_flag_rows(head(accs), sv, sk, rows, genv, None, None)))(),
            xan_t18a_unlisted_rows(tail(accs), sv, sk, al_at(r, 0), genv, xan_append_fast(facc, al_at(r, 1)))
        )

# Split rows on a never-nil optional slot: nil (absent) rows continue, non-nil (present) ones fall through.
# local
def xan_t18a_slot_rows(kacc, sv, sk, rows, genv, racc, facc):
    if (rows is None):
        return cons(True, [racc, facc])
    else:
        row = head(rows)
        return xan_let_ok(
            (brs(
                xan_vc_eval(
                    [kacc, sym("__xt18a_s")],
                    xan_t18a_acc_env(sv, sk, al_at(row, 0)),
                    al_at(row, 1),
                    genv,
                    None
                )
            ))(vs(xan_t18a_views_all(brs, genv, None))),
            xan_t18a_slot_rows(kacc, sv, sk, tail(rows), genv, xan_append_fast(
                racc,
                xan_list_map(
                    (lambda v: [al_at(row, 0), al_at(v, 2)]),
                    xan_t18a_filter((lambda v: al_eq(al_at(v, 1), sym("null"))), vs)
                )
            ), xan_append_fast(
                facc,
                xan_list_map(
                    (lambda v: al_at(v, 2)),
                    xan_t18a_filter((lambda v: al_bool((not al_eq(al_at(v, 1), sym("null"))))), vs)
                )
            ))
        )

# Split rows on a presence flag: absent rows continue, present ones fall through.
# local
def xan_t18a_flag_rows(hacc, sv, sk, rows, genv, racc, facc):
    if (rows is None):
        return cons(True, [racc, facc])
    else:
        row = head(rows)
        return xan_let_ok(
            (cr(
                xan_vc_eval_cond(
                    [hacc, sym("__xt18a_s")],
                    xan_t18a_acc_env(sv, sk, al_at(row, 0)),
                    al_at(row, 1),
                    genv
                )
            ))(),
            xan_t18a_flag_rows(hacc, sv, sk, tail(rows), genv, xan_append_fast(racc, xan_list_map((lambda s: [al_at(row, 0), s]), tail(cr))), xan_append_fast(facc, head(cr)))
        )

# A resolved record pattern on a structural record value (validated by its typed boundary).
def xan_t18a_vc_srec(pat, sv, sk0, env, st, genv):
    spec = head(tail(head(tail(pat))))
    pclosed = nth(0, spec)
    rclosed = nth(1, spec)
    if (not al_truthy(xan_t18a_rec_kind_p(sk0))):
        return cons(
            None,
            ("Unmodelled record pattern on a value of kind " + str(sk0) + " (a structural record is expected)")
        )
    elif (al_truthy(pclosed) and (not al_truthy(rclosed))):
        return cons(None, "Unmodelled record pattern: a closed pattern on an open record type")
    else:
        return xan_let_ok(
            (r(xan_t18a_sfields(tail(tail(pat)), sv, sk0, rclosed, [[env, st]], genv, None)))(
                c(
                    (
                        xan_t18a_unlisted_rows(nth(2, spec), sv, sk0, al_at(r, 0), genv, None)
                        if al_truthy(pclosed)
                        else cons(True, [al_at(r, 0), None])
                    )
                )
            ),
            cons(
                True,
                [
                    xan_list_map((lambda row: cons(al_at(row, 0), al_at(row, 1))), al_at(c, 0)),
                    xan_append_fast(al_at(r, 1), al_at(c, 1))
                ]
            )
        )

# Apply the resolved fields in written order.
# local
def xan_t18a_sfields(fs, sv, sk, rclosed: bool, rows, genv, facc):
    if ((fs is None) or (rows is None)):
        return cons(True, [rows, facc])
    else:
        return xan_let_ok(
            (r(xan_t18a_sfield_rows(head(fs), sv, sk, rclosed, rows, genv, None, None)))(),
            xan_t18a_sfields(tail(fs), sv, sk, rclosed, al_at(r, 0), genv, xan_append_fast(facc, al_at(r, 1)))
        )

