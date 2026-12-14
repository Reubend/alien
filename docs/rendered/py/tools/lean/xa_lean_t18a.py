# [Alien pure view (python) | 87 fns, 0 structs | 0 effectful]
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

# A bindable name: a symbol other than nil and t.
# local
def xal_t18a_name_sym_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_bool((not al_eq(x, True)))))

# Lowercased name of a non-nil symbol, or "" for anything else.
# local
def xal_t18a_nm(x) -> str:
    if (symbolp(x) and (not (x is None))):
        return string_downcase(str(x))
    else:
        return ""

# True for one of the four reserved optional-binding form names.
def xal_t18a_bform_p(x) -> bool:
    s = xal_t18a_nm(x)
    return (
        al_equal(s, "if-some") or
        (al_equal(s, "when-some") or (al_equal(s, "if-match") or al_equal(s, "when-match")))
    )

# A bindable variable of a binding form: a name symbol that is not a keyword.
# local
def xal_t18a_var_p(x) -> bool:
    return (al_bool((not al_truthy(xal_t15_kw_p(x)))) if al_truthy(xal_t18a_name_sym_p(x)) else None)

# Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
# local
def xal_t18a_find_res(stk):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_eq(head(head(stk)), sym("quote")):
            return xal_t18a_find_res(tail(stk))
        else:
            return xal_t18a_find_res(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif al_truthy(xal_str_contains_p(xal_t18a_nm(head(stk)), "__xt18a_")):
        return head(stk)
    else:
        return xal_t18a_find_res(tail(stk))

# Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
# local
def xal_t18a_present_p(stk) -> bool:
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_eq(head(head(stk)), sym("quote")):
            return xal_t18a_present_p(tail(stk))
        else:
            return xal_t18a_present_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif al_truthy((
        lambda s:
            (True if al_equal(s, "record") else (True if al_equal(s, ":") else xal_t18a_bform_p(head(stk))))
    )(xal_t18a_nm(head(stk)))):
        return True
    else:
        return xal_t18a_present_p(tail(stk))

# Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
def xal_t18a_desugar(forms):
    rs = xal_t18a_find_res([forms])
    if (not (rs is None)):
        return cons(None, ("Reserved extractor name is not allowed in source: " + str(rs)))
    elif (not al_truthy(xal_t18a_present_p([forms]))):
        return cons(True, xal_t18a_adt_pass(forms, xal_t18a_variants(forms, {})))
    else:
        return xal_let_ok(
            (fs(xal_t18a_dx_list(forms, 0, None)))(),
            xal_t18a_ty_pass(xal_t18a_adt_pass(fs, xal_t18a_variants(fs, {})), xal_t18a_ty_ctx(fs, {}, {}), None, None)
        )

# Rewrite every element of a list at gensym depth `d`.
# local
def xal_t18a_dx_list(xs, d: int, acc):
    if (not pairp(xs)):
        return cons(True, xal_append_fast(reverse(acc), xs))
    else:
        return xal_let_ok((e(xal_t18a_dx(head(xs), d)))(), xal_t18a_dx_list(tail(xs), d, cons(e, acc)))

# Name a definition form binds, or nil.
# local
def xal_t18a_def_name(e):
    if (not pairp(tail(e))):
        return None
    elif pairp(head(tail(e))):
        return head(head(tail(e)))
    else:
        return head(tail(e))

# Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept.
# local
def xal_t18a_dx(e, d: int):
    if (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return cons(True, e)
    elif al_eq(head(e), sym("quote")):
        return cons(True, e)
    elif al_truthy(xal_t18a_bform_p(head(e))):
        return xal_let_ok((lo(xal_t18a_lower_bform(e, d)))(), xal_t18a_dx(lo, al_wrap((d + 1))))
    elif ((al_truthy(xal_t15c_def_head_p(head(e))) or al_eq(head(e), sym("defmacro"))) and
        al_truthy(xal_t18a_bform_p(xal_t18a_def_name(e)))):
        return cons(None, ("Cannot redefine builtin/special op '" + xal_t18a_nm(xal_t18a_def_name(e)) + "'"))
    elif al_eq(head(e), sym("match")):
        return xal_t18a_dx_match(e, d)
    elif (al_eq(head(e), sym("case")) and pairp(tail(e))):
        return xal_let_ok(
            (k(xal_t18a_dx(head(tail(e)), d)))(cls(xal_t18a_dx_case(tail(tail(e)), d, None))),
            cons(True, cons(sym("case"), cons(k, cls)))
        )
    elif al_eq(head(e), sym("->>")):
        bad = xal_t18a_bad_step(tail(e))
        if (bad is None):
            return xal_t18a_dx_list(e, d, None)
        else:
            return cons(None, ("Invalid ->> step: " + format_sexp(bad)))
    else:
        return xal_t18a_dx_list(e, d, None)

# `case` clauses: datums verbatim, bodies rewritten.
# local
def xal_t18a_dx_case(cls, d: int, acc):
    if (not pairp(cls)):
        return cons(True, reverse(acc))
    elif (not (pairp(head(cls)) and al_truthy(xal_proper_list_p(head(cls))))):
        return xal_t18a_dx_case(tail(cls), d, cons(head(cls), acc))
    else:
        return xal_let_ok(
            (b(xal_t18a_dx_list(tail(head(cls)), d, None)))(),
            xal_t18a_dx_case(tail(cls), d, cons(cons(head(head(cls)), b), acc))
        )

# First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
# local
def xal_t18a_bad_step(steps):
    if (not pairp(steps)):
        return None
    elif (al_truthy(xal_t18a_bform_p(head(steps))) or
        (pairp(head(steps)) and al_truthy(xal_t18a_bform_p(head(head(steps)))))):
        return head(steps)
    else:
        return xal_t18a_bad_step(tail(steps))

# Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
# local
def xal_t18a_gs(d: int, i: int):
    return string_to_symbol(("__xt18a_g" + str(d) + "_" + str(i)))

# Validate one binding-list entry `(x e)` or `((x T) e)`.
# local
def xal_t18a_bind_ok_p(b) -> bool:
    return (
        (
            (
                al_or(
                    xal_t18a_var_p(head(b)),
                    lambda: (
                        (
                            (xal_t18a_var_p(head(head(b))) if al_num_eq(xal_proper_list_len(head(b)), 2) else None)
                            if al_truthy(xal_proper_list_p(head(b)))
                            else None
                        )
                        if pairp(head(b))
                        else None
                    )
                )
                if al_num_eq(xal_proper_list_len(b), 2)
                else None
            )
            if al_truthy(xal_proper_list_p(b))
            else None
        )
        if pairp(b)
        else None
    )

# Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error.
# local
def xal_t18a_parse_binds(b, who: str):
    msg = (who + ": expected (var expr) or ((var expr) ...) with valid variable symbols")
    if (not (pairp(b) and al_truthy(xal_proper_list_p(b)))):
        return cons(None, msg)
    elif symbolp(head(b)):
        if al_truthy(xal_t18a_bind_ok_p(b)):
            return cons(True, [b])
        else:
            return cons(None, msg)
    elif al_truthy(xal_list_all_p((lambda x: xal_t18a_bind_ok_p(x)), b)):
        return cons(True, b)
    else:
        return cons(None, msg)

# `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms.
# local
def xal_t18a_nest(gs, dflt, inner):
    if (gs is None):
        return inner
    else:
        return [sym("if"), [sym("null"), head(gs)], dflt, xal_t18a_nest(tail(gs), dflt, inner)]

# `let` binding each user binder (exactly as written, typed or not) to its gensym.
# local
def xal_t18a_user_let(bs, gs, body):
    return [sym("let"), xal_t18a_zip_binds(bs, gs, None), body]

# Pair binders with gensyms: `((lhs1 g1) ...)`.
# local
def xal_t18a_zip_binds(bs, gs, acc):
    if ((bs is None) or (gs is None)):
        return reverse(acc)
    else:
        return xal_t18a_zip_binds(tail(bs), tail(gs), cons([head(head(bs)), head(gs)], acc))

# Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
# gensym is non-nil only when every earlier one was).
# local
def xal_t18a_lower_some(bs, then, els, d: int):
    gs = xal_t18a_gens(xal_proper_list_len(bs), d, 0, None)
    inits = xal_t18a_inits_full(bs, gs, None, None)
    last_g = head(reverse(gs))
    body = xal_t18a_nest(reverse(tail(reverse(gs))), els, xal_t18a_user_let(bs, gs, then))
    return [sym("let*"), inits, [sym("if"), [sym("null"), last_g], els, body]]

# Gensyms g0 .. g(n-1) at depth `d`.
# local
def xal_t18a_gens(n: int, d: int, i: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xal_t18a_gens(n, d, al_wrap((i + 1)), cons(xal_t18a_gs(d, i), acc))

# Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
# local
def xal_t18a_inits_full(bs, gs, pbs, acc):
    if (bs is None):
        return reverse(acc)
    else:
        pgs = xal_t18a_taken(gs, xal_proper_list_len(pbs))
        e = head(tail(head(bs)))
        init = (e if (pbs is None) else xal_t18a_nest(pgs, None, xal_t18a_user_let(reverse(pbs), pgs, e)))
        return xal_t18a_inits_full(tail(bs), gs, cons(head(bs), pbs), cons([nth(xal_proper_list_len(pbs), gs), init], acc))

# First `n` elements of a list.
# local
def xal_t18a_taken(xs, n: int):
    if ((n <= 0) or (not pairp(xs))):
        return None
    else:
        return cons(head(xs), xal_t18a_taken(tail(xs), al_wrap((n - 1))))

# `(progn body ...)` or nil for an empty body.
# local
def xal_t18a_progn(body):
    if (body is None):
        return None
    else:
        return cons(sym("progn"), body)

# Lower one binding form (contract section 5), with the expander's diagnostics.
# local
def xal_t18a_lower_bform(e, d: int):
    s = xal_t18a_nm(head(e))
    n = xal_proper_list_len(e)
    if al_equal(s, "if-some"):
        if (n < 3):
            return cons(None, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        elif (n > 4):
            return cons(None, "if-some: expected at most 1 else expression")
        else:
            return xal_let_ok(
                (bs(xal_t18a_parse_binds(nth(1, e), "if-some")))(),
                cons(True, xal_t18a_lower_some(bs, nth(2, e), (nth(3, e) if al_num_eq(n, 4) else None), d))
            )
    elif al_equal(s, "when-some"):
        if (n < 2):
            return cons(None, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols")
        else:
            return xal_let_ok(
                (bs(xal_t18a_parse_binds(nth(1, e), "when-some")))(),
                cons(True, xal_t18a_lower_some(bs, xal_t18a_progn(tail(tail(e))), None, d))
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
                [sym("match"), nth(2, e), [nth(1, e), xal_t18a_progn(tail(tail(tail(e))))], [sym("_"), None]]
            )

# Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
# local
def xal_t18a_pr(p, ds):
    return [True, p, ds]

# Failure result of the pattern rewrite.
# local
def xal_t18a_pbad(msg: str):
    return [None, msg, None]

# The malformed-field diagnostic.
# local
def xal_t18a_bad_field(it):
    return xal_t18a_pbad(("Match error: malformed record field pattern " + format_sexp(it) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))

# The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
# local
def xal_t18a_tnil_err(it, k: str, nm: str):
    return xal_t18a_pbad(("Match error: record pattern pun " + format_sexp(it) + " cannot bind " + nm + "; write (" + k + " name)"))

# `t` or `nil` (also spelled as symbols), the literals that may never bind.
# local
def xal_t18a_tnil_p(x) -> bool:
    return (
        al_bool((x is None)) or
        (al_eq(x, True) or (al_equal(xal_t18a_nm(x), "t") or al_equal(xal_t18a_nm(x), "nil")))
    )

# Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
# local
def xal_t18a_rec_items(xs, acc):
    if (xs is None):
        return cons(reverse(acc), None)
    elif al_equal(xal_t18a_nm(head(xs)), "&open"):
        if (tail(xs) is None):
            return cons(reverse(acc), True)
        else:
            return None
    else:
        return xal_t18a_rec_items(tail(xs), cons(head(xs), acc))

# Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
# local
def xal_t18a_parse_field(it):
    if (not (pairp(it) and al_truthy(xal_proper_list_p(it)))):
        return xal_t18a_bad_field(it)
    else:
        k = head(it)
        ks = xal_t18a_nm(k)
        n = xal_proper_list_len(it)
        opt2 = (al_bool((n >= 2)) and al_equal(xal_t18a_nm(nth(1, it)), ":opt"))
        if (not al_truthy(xal_t15_kw_p(k))):
            return xal_t18a_pbad(("Match error: record pattern key must be a keyword symbol, got " + format_sexp(k)))
        elif al_num_eq(n, 1):
            nm = al_sub(ks, 1, al_len(ks))
            if (al_equal(nm, "t") or al_equal(nm, "nil")):
                return xal_t18a_tnil_err(it, ks, nm)
            else:
                return [True, [ks, sym("req"), string_to_symbol(nm), None], None]
        elif (al_num_eq(n, 2) and (not al_truthy(opt2))):
            return [True, [ks, sym("req"), nth(1, it), None], None]
        elif (al_num_eq(n, 3) and al_truthy(opt2)):
            return [True, [ks, sym("opt"), nth(2, it), None], None]
        elif (al_num_eq(n, 4) and al_truthy(opt2)):
            x = nth(2, it)
            if al_truthy(xal_t18a_tnil_p(x)):
                return xal_t18a_tnil_err(it, ks, ("nil" if (x is None) else xal_t18a_nm(x)))
            elif symbolp(x):
                return [True, [ks, sym("dflt"), x, nth(3, it)], None]
            else:
                return xal_t18a_pbad(("Match error: record pattern default for " + ks + " needs a binder or _ (a refutable pattern cannot follow a default)"))
        else:
            return xal_t18a_bad_field(it)

# A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
# so the model never compares an unvalidated map value against a literal directly.
# local
def xal_t18a_lit_lower(p):
    if stringp(p):
        return [sym("__xt18a_ty"), [sym("quote"), sym("str")], p]
    elif numberp(p):
        return [
            sym("__xt18a_ty"),
            [
                sym("quote"),
                (sym("i64") if ((p >= -1152921504606846976) and (p <= 1152921504606846975)) else sym("int"))
            ],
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
def xal_t18a_rw_fields(its, inor: bool, seen, ds, acc):
    if (its is None):
        return [True, reverse(acc), ds]
    else:
        fr = xal_t18a_parse_field(head(its))
        if (al_at(fr, 0) is None):
            return fr
        else:
            f = al_at(fr, 1)
            k = nth(0, f)
            mode = nth(1, f)
            if (k in seen):
                return xal_t18a_pbad(("Match error: duplicate record pattern key " + k))
            elif (al_truthy(inor) and al_eq(mode, sym("dflt"))):
                return xal_t18a_pbad("Match error: record pattern defaults are not allowed inside an or pattern")
            elif al_eq(mode, sym("dflt")):
                enc = [
                    sym("__xt18a_f"),
                    [sym("quote"), [string_to_symbol(k), sym("dflt"), xal_proper_list_len(ds)]],
                    nth(2, f)
                ]
                return xal_t18a_rw_fields(tail(its), inor, map_put(seen, k, True), xal_append_fast(ds, [nth(3, f)]), cons(enc, acc))
            else:
                sr = xal_t18a_rw_pat(nth(2, f), inor, ds)
                if (al_at(sr, 0) is None):
                    return sr
                else:
                    return xal_t18a_rw_fields(tail(its), inor, map_put(seen, k, True), al_at(sr, 2), cons(
                        [sym("__xt18a_f"), [sym("quote"), [string_to_symbol(k), mode, 0]], xal_t18a_lit_lower(al_at(sr, 1))],
                        acc
                    ))

# Rewrite a pattern: `(record ...)` and `(: p T)` get their reserved encodings, every other compound pattern
# is rewritten argument by argument (an `or` marks its alternatives), literals and binders are kept.
# local
def xal_t18a_rw_pat(p, inor: bool, ds):
    hn = (xal_t18a_nm(head(p)) if (pairp(p) and al_truthy(xal_proper_list_p(p))) else "")
    if al_equal(hn, ""):
        return xal_t18a_pr(p, ds)
    elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit") or al_equal(hn, "__xan_float")):
        return xal_t18a_pr(p, ds)
    elif al_equal(hn, "record"):
        ir = xal_t18a_rec_items(tail(p), None)
        if (ir is None):
            return xal_t18a_pbad("Match error: &open must end a record pattern")
        else:
            fr = xal_t18a_rw_fields(head(ir), inor, {}, ds, None)
            if (al_at(fr, 0) is None):
                return fr
            else:
                return xal_t18a_pr(cons(
                    sym("__xt18a_rec"),
                    cons([sym("quote"), [(sym("open") if al_truthy(tail(ir)) else sym("closed"))]], al_at(fr, 1))
                ), al_at(fr, 2))
    elif al_equal(hn, ":"):
        if (not al_num_eq(xal_proper_list_len(p), 3)):
            return xal_t18a_pbad(("Match error: type pattern expects (: pattern type), got " + format_sexp(p)))
        else:
            sr = xal_t18a_rw_pat(nth(1, p), inor, ds)
            if (al_at(sr, 0) is None):
                return sr
            else:
                return xal_t18a_pr([sym("__xt18a_ty"), [sym("quote"), nth(2, p)], al_at(sr, 1)], al_at(sr, 2))
    else:
        ar = xal_t18a_rw_pat_list(tail(p), (inor if al_truthy(inor) else al_equal(hn, "or")), ds, None)
        if (al_at(ar, 0) is None):
            return ar
        else:
            return xal_t18a_pr(cons(head(p), al_at(ar, 1)), al_at(ar, 2))

# Rewrite a list of sub-patterns left to right.
# local
def xal_t18a_rw_pat_list(ps, inor: bool, ds, acc):
    if (ps is None):
        return [True, reverse(acc), ds]
    else:
        r = xal_t18a_rw_pat(head(ps), inor, ds)
        if (al_at(r, 0) is None):
            return r
        else:
            return xal_t18a_rw_pat_list(tail(ps), inor, al_at(r, 2), cons(al_at(r, 1), acc))

# Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
# local
def xal_t18a_pat_syms(p, acc):
    if (symbolp(p) and (not (p is None))):
        return cons(p, acc)
    elif (not (pairp(p) and al_truthy(xal_proper_list_p(p)))):
        return acc
    elif al_eq(head(p), sym("quote")):
        return acc
    else:
        return xal_t18a_pat_syms_list(tail(p), acc)

# xal-t18a-pat-syms over a list.
# local
def xal_t18a_pat_syms_list(ps, acc):
    if (ps is None):
        return acc
    else:
        return xal_t18a_pat_syms_list(tail(ps), xal_t18a_pat_syms(head(ps), acc))

# First symbol of an expression (outside quoted data) that is in `names`, or nil.
# local
def xal_t18a_mentions(stk, names):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        if al_eq(head(head(stk)), sym("quote")):
            return xal_t18a_mentions(tail(stk), names)
        else:
            return xal_t18a_mentions(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), names)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (not al_eq(head(stk), sym("_"))) and
        al_truthy(member(head(stk), names))):
        return head(stk)
    else:
        return xal_t18a_mentions(tail(stk), names)

# True for a rewritten record or type pattern head.
def xal_t18a_new_pat_p(p) -> bool:
    return (pairp(p) and (al_eq(head(p), sym("__xt18a_rec")) or al_eq(head(p), sym("__xt18a_ty"))))

# Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
# rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
# local
def xal_t18a_dx_arm(cl, d: int):
    sr = xal_split_match_clause(cl)
    if (al_at(sr, 0) is None):
        return [True, cl, None]
    else:
        pr = xal_t18a_rw_pat(al_at(sr, 1), None, None)
        if (al_at(pr, 0) is None):
            return pr
        else:
            ds = al_at(pr, 2)
            hit = xal_t18a_mentions([ds], xal_t18a_pat_syms(al_at(pr, 1), None))
            if (not (hit is None)):
                return xal_t18a_pbad(("Unmodelled record pattern default: a default names " + str(hit) + ", a binder of its own arm (a default sees only the scope enclosing the match)"))
            else:
                return xal_t18a_arm_out(al_at(pr, 1), ds, sr, d)

# Rewrite the guard, body and defaults of a clause and assemble it.
# local
def xal_t18a_arm_out(pat, ds, sr, d: int):
    gr = (xal_t18a_dx(al_at(sr, 3), d) if al_truthy(al_at(sr, 2)) else cons(True, True))
    br = xal_t18a_dx_list(al_at(sr, 4), d, None)
    dr = xal_t18a_dx_list(ds, d, None)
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
            xal_t18a_new_pat_p(pat)
        ]

# Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
# runtime `Match failure` fallthrough.
# local
def xal_t18a_dx_arms(cls, d: int, typed: bool, acc):
    if (not pairp(cls)):
        return cons(True, reverse((cons([sym("__xt18a_end"), None], acc) if al_truthy(typed) else acc)))
    else:
        r = xal_t18a_dx_arm(head(cls), d)
        if (al_at(r, 0) is None):
            return cons(None, al_at(r, 1))
        else:
            return xal_t18a_dx_arms(tail(cls), d, (typed if al_truthy(typed) else al_at(r, 2)), cons(al_at(r, 1), acc))

# `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
# by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
# local
def xal_t18a_dx_match(e, d: int):
    if (not pairp(tail(e))):
        return cons(True, e)
    else:
        return xal_let_ok(
            (s(xal_t18a_dx(head(tail(e)), d)))(cls(xal_t18a_dx_arms(tail(tail(e)), d, None, None))),
            cons(
                True,
                cons(
                    sym("match"),
                    cons(
                        s,
                        (
                            xal_list_map((lambda cl: xal_t18a_lower_top(cl)), cls)
                            if al_truthy(xal_t18a_typed_cls_p(cls))
                            else cls
                        )
                    )
                )
            )
        )

# Variant name -> data type name over every `data` declaration of the program (module bodies included).
# local
def xal_t18a_variants(forms, acc):
    if (not pairp(forms)):
        return acc
    elif (not (pairp(head(forms)) and pairp(tail(head(forms))))):
        return xal_t18a_variants(tail(forms), acc)
    elif al_equal(xal_t18a_nm(head(head(forms))), "module"):
        return xal_t18a_variants(tail(forms), xal_t18a_variants(tail(tail(head(forms))), acc))
    elif al_equal(xal_t18a_nm(head(head(forms))), "data"):
        dn = (head(head(tail(head(forms)))) if pairp(head(tail(head(forms)))) else head(tail(head(forms))))
        return xal_t18a_variants(tail(forms), xal_t18a_put_variants(tail(tail(head(forms))), dn, acc))
    else:
        return xal_t18a_variants(tail(forms), acc)

# Record the variants of one data declaration.
# local
def xal_t18a_put_variants(vs, dn, acc):
    if (not pairp(vs)):
        return acc
    elif pairp(head(vs)):
        return xal_t18a_put_variants(tail(vs), dn, map_put(acc, head(head(vs)), dn))
    elif symbolp(head(vs)):
        return xal_t18a_put_variants(tail(vs), dn, map_put(acc, head(vs), dn))
    else:
        return xal_t18a_put_variants(tail(vs), dn, acc)

# Data type of a top-level variant arm pattern, or nil.
# local
def xal_t18a_arm_data(pat, vars):
    if (symbolp(pat) and (not (pat is None)) and (pat in vars)):
        return vars.get(pat)
    elif (pairp(pat) and symbolp(head(pat)) and (not (head(pat) is None)) and (head(pat) in vars)):
        return vars.get(head(pat))
    else:
        return None

# Typed by its variant arms (contract section 4): a `nil` arm beside variant arms, or variants of two data types.
# local
def xal_t18a_adt_typed_p(cls, vars) -> bool:
    ds = xal_t18a_filter((lambda x: al_bool((not (x is None)))), xal_t18a_map((lambda cl: (xal_t18a_arm_data(head(cl), vars) if pairp(cl) else None)), cls))
    return (
        al_or(
            xal_t18a_any_p((lambda cl: (pairp(cl) and al_bool((head(cl) is None)))), cls),
            lambda: xal_t18a_any_p((lambda d: al_bool((not al_eq(d, head(ds))))), ds)
        )
        if (not (ds is None))
        else None
    )

# Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
# typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
# local
def xal_t18a_adt_pass(e, vars):
    if (not (pairp(e) and al_truthy(xal_proper_list_p(e)))):
        return e
    elif al_eq(head(e), sym("quote")):
        return e
    elif (al_eq(head(e), sym("match")) and pairp(tail(e))):
        cls = xal_t18a_map((lambda cl: (cons(head(cl), xal_t18a_adt_pass(tail(cl), vars)) if pairp(cl) else cl)), tail(tail(e)))
        typed = al_or(xal_t18a_typed_cls_p(cls), lambda: xal_t18a_adt_typed_p(cls, vars))
        cls2 = (cls if (not al_truthy(typed)) else (cls if al_truthy(xal_t18a_typed_cls_p(cls)) else xal_append_fast(
            xal_t18a_map((lambda cl: xal_t18a_lower_top(cl)), cls),
            [[sym("__xt18a_end"), None]]
        )))
        return cons(
            sym("match"),
            cons(
                xal_t18a_adt_pass(head(tail(e)), vars),
                (xal_t18a_map((lambda cl: xal_t18a_wrap_variant(cl, vars)), cls2) if al_truthy(typed) else cls2)
            )
        )
    else:
        return xal_t18a_map((lambda x: xal_t18a_adt_pass(x, vars)), e)

# A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
# local
def xal_t18a_wrap_variant(cl, vars):
    d = (xal_t18a_arm_data(head(cl), vars) if pairp(cl) else None)
    if (d is None):
        return cl
    else:
        return cons([sym("__xt18a_ty"), [sym("quote"), d], head(cl)], tail(cl))

# Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
# local
def xal_t18a_lower_top(cl):
    if (pairp(cl) and (not al_eq(head(cl), sym("__xt18a_end")))):
        return cons(xal_t18a_lit_lower(head(cl)), tail(cl))
    else:
        return cl

# Type context of the pre-pass: `(vec aliases nominals)` over every declaration in the program (modules included):
# plain aliases map a name to its body, nominals map a struct or data name to its type-parameter count.
# local
def xal_t18a_ty_ctx(forms, aliases, noms):
    if (not pairp(forms)):
        return [aliases, noms]
    elif (not (pairp(head(forms)) and pairp(tail(head(forms))))):
        return xal_t18a_ty_ctx(tail(forms), aliases, noms)
    else:
        f = head(forms)
        hd = xal_t18a_nm(head(f))
        nm = (head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f)))
        np = (xal_proper_list_len(tail(head(tail(f)))) if pairp(head(tail(f))) else 0)
        if al_equal(hd, "module"):
            c = xal_t18a_ty_ctx(tail(tail(f)), aliases, noms)
            return xal_t18a_ty_ctx(tail(forms), al_at(c, 0), al_at(c, 1))
        elif (al_equal(hd, "type") and symbolp(head(tail(f))) and pairp(tail(tail(f)))):
            return xal_t18a_ty_ctx(tail(forms), map_put(aliases, xal_t18a_nm(head(tail(f))), (sym("__xt18a_dup") if (xal_t18a_nm(head(tail(f))) in aliases) else nth(2, f))), noms)
        elif al_truthy(member(hd, ["struct", "defstruct", "data"])):
            return xal_t18a_ty_ctx(tail(forms), aliases, map_put(noms, xal_t18a_nm(nm), np))
        else:
            return xal_t18a_ty_ctx(tail(forms), aliases, noms)

# Builtin type names a type pattern tests directly.
# local
def xal_t18a_builtin_ty_p(s: str) -> bool:
    return al_bool((not (member(
        s,
        [
            "i64",
            "fixnum",
            "int",
            "integer",
            "num",
            "number",
            "f64",
            "float",
            "str",
            "string",
            "sym",
            "symbol",
            "bool",
            "boolean",
            "any",
            "val",
            "list",
            "vec",
            "vector",
            "map",
            "i64-vec",
            "i32-vec",
            "u8-vec",
            "f32-vec",
            "f64-vec"
        ]
    ) is None)))

# Expand and check a type pattern's type: `(cons t type)` over builtins, 0-arity declared nominals, quoted symbols
# and the `?` / `or` / container forms, or the fail-closed diagnostic.
# local
def xal_t18a_ty_exp(ty, ctx, tps, depth: int):
    s = xal_t18a_nm((head(ty) if pairp(ty) else ty))
    if (depth > 16):
        return cons(None, ("Match error: type pattern cannot test " + format_sexp(ty)))
    elif (ty is None):
        return cons(True, None)
    elif symbolp(ty):
        if al_truthy(xal_t18a_builtin_ty_p(s)):
            return cons(True, ty)
        elif al_truthy(member(s, ["fn", "function", "slice", "pid", "future", "strbuf", "pvec"])):
            return cons(None, ("Unmodelled type pattern " + format_sexp(ty)))
        elif al_truthy(member(ty, tps)):
            return cons(None, ("Match error: type pattern cannot test " + format_sexp(ty)))
        elif (s in al_at(ctx, 1)):
            if al_num_eq((al_at(ctx, 1)).get(s), 0):
                return cons(True, ty)
            else:
                return cons(None, ("Unmodelled type pattern " + format_sexp(ty)))
        elif (s in al_at(ctx, 0)):
            return xal_t18a_alias_exp(ty, (al_at(ctx, 0)).get(s), ctx, tps, depth)
        else:
            return cons(None, ("Match error: type pattern cannot test " + format_sexp(ty)))
    elif (not (pairp(ty) and al_truthy(xal_proper_list_p(ty)))):
        return cons(None, ("Match error: type pattern cannot test " + format_sexp(ty)))
    elif (al_equal(s, "quote") and
        al_num_eq(xal_proper_list_len(ty), 2) and
        (al_eq(head(tail(ty)), True) or al_truthy(xal_t18a_name_sym_p(head(tail(ty)))))):
        return cons(True, ty)
    elif (al_equal(s, "?") and al_num_eq(xal_proper_list_len(ty), 2)):
        return xal_let_ok(
            (x(xal_t18a_ty_exp(head(tail(ty)), ctx, tps, al_wrap((depth + 1)))))(),
            cons(True, [sym("?"), x])
        )
    elif (al_equal(s, "or") and (xal_proper_list_len(ty) >= 3)):
        return xal_let_ok(
            (xs(xal_t18a_ty_exp_list(tail(ty), ctx, tps, depth, None)))(),
            cons(True, cons(sym("or"), xs))
        )
    elif al_truthy(member(s, ["list", "vec", "tuple", "map"])):
        return cons(True, (sym("vec") if al_equal(s, "tuple") else string_to_symbol(s)))
    else:
        return cons(None, ("Unmodelled type pattern " + format_sexp(ty)))

# xal-t18a-ty-exp over the members of an `or` type.
# local
def xal_t18a_ty_exp_list(tys, ctx, tps, depth: int, acc):
    if (tys is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (x(xal_t18a_ty_exp(head(tys), ctx, tps, al_wrap((depth + 1)))))(),
            xal_t18a_ty_exp_list(tail(tys), ctx, tps, depth, cons(x, acc))
        )

# Expand an alias body: a record or refined alias fails closed (a pattern tests only the runtime class, and
# alien-lean models record shapes only at typed boundaries), an ambiguous alias cannot be tested.
# local
def xal_t18a_alias_exp(ty, body, ctx, tps, depth: int):
    bh = (xal_t18a_nm(head(body)) if pairp(body) else "")
    if al_eq(body, sym("__xt18a_dup")):
        return cons(None, ("Match error: type pattern cannot test " + format_sexp(ty)))
    elif (al_equal(bh, "record") or al_equal(bh, "!record")):
        return cons(None, ("Unmodelled type pattern " + format_sexp(ty)))
    elif (pairp(body) and
        (xal_proper_list_len(body) >= 3) and
        symbolp(head(tail(body))) and
        (not al_truthy(member(
            bh,
            ["or", "?", "list", "vec", "tuple", "map", "quote", "fn", "pid", "future", "pvec", "pair"]
        )))):
        return cons(None, ("Unmodelled type pattern " + format_sexp(ty)))
    else:
        r = xal_t18a_ty_exp(body, ctx, tps, al_wrap((depth + 1)))
        if al_truthy(head(r)):
            return r
        elif al_truthy(xal_str_contains_p(tail(r), "Unmodelled")):
            return cons(None, ("Unmodelled type pattern " + format_sexp(ty)))
        else:
            return r

# Type parameters a definition header declares (keywords such as `:where` and constraint lists excluded).
# local
def xal_t18a_def_tps(f):
    if (pairp(tail(f)) and pairp(head(tail(f)))):
        return xal_t18a_filter_syms(tail(head(tail(f))), None)
    else:
        return None

# Plain symbols of a header tail, stopping at the first keyword.
# local
def xal_t18a_filter_syms(xs, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif al_truthy(xal_t15_kw_p(head(xs))):
        return reverse(acc)
    elif al_truthy(xal_t18a_name_sym_p(head(xs))):
        return xal_t18a_filter_syms(tail(xs), cons(head(xs), acc))
    else:
        return xal_t18a_filter_syms(tail(xs), acc)

# Prepend reversed list `rxs` onto `tail`, preserving improper dotted tails without tripping list guards.
# local
def xal_t18a_rev_onto(rxs, tail_2):
    if (rxs is None):
        return tail_2
    else:
        return xal_t18a_rev_onto(tail(rxs), cons(head(rxs), tail_2))

# Rewrite every type pattern's type (inside its quote) through xal-t18a-ty-exp, tracking the enclosing type
# parameters; returns `(cons t forms)` or the first diagnostic.
# local
def xal_t18a_ty_pass(e, ctx, tps, acc):
    if (not pairp(e)):
        return cons(True, xal_t18a_rev_onto(acc, e))
    else:
        return xal_let_ok(
            (x(xal_t18a_ty_node(head(e), ctx, tps)))(),
            xal_t18a_ty_pass(tail(e), ctx, tps, cons(x, acc))
        )

# One node of xal-t18a-ty-pass.
# local
def xal_t18a_ty_node(e, ctx, tps):
    if (not pairp(e)):
        return cons(True, e)
    elif al_eq(head(e), sym("quote")):
        return cons(True, e)
    elif (al_eq(head(e), sym("__xt18a_ty")) and al_num_eq(xal_proper_list_len(e), 3)):
        return xal_let_ok(
            (ty(xal_t18a_ty_exp(head(tail(head(tail(e)))), ctx, tps, 0)))(p(xal_t18a_ty_node(nth(2, e), ctx, tps))),
            cons(True, [sym("__xt18a_ty"), [sym("quote"), ty], p])
        )
    elif al_truthy(xal_t15c_def_head_p(head(e))):
        return xal_t18a_ty_pass(e, ctx, xal_append_fast(xal_t18a_def_tps(e), tps), None)
    else:
        return xal_t18a_ty_pass(e, ctx, tps, None)

# True for a pattern encoding this shard emits.
def xal_t18a_pat_p(pat) -> bool:
    return (pairp(pat) and (al_eq(head(pat), sym("__xt18a_rec")) or al_eq(head(pat), sym("__xt18a_ty"))))

# Lean key of a record field key symbol.
# local
def xal_t18a_key(k: Any) -> str:
    return ("(AVal.sym " + xal_lean_str(string_downcase(str(k))) + ")")

# `(aMapGet sv key)`, a field's value (nil when the key is absent).
# local
def xal_t18a_get(sv: str, k) -> str:
    return ("(aMapGet " + sv + " " + xal_t18a_key(k) + ")")

# `(aMapHasB sv key)`, a field's presence.
# local
def xal_t18a_has(sv: str, k) -> str:
    return ("(aMapHasB " + sv + " " + xal_t18a_key(k) + ")")

# The field specs `(k mode idx sub)` of a record pattern encoding.
# local
def xal_t18a_fields(pat):
    return xal_list_map(
        (lambda f: (lambda sp: [nth(0, sp), nth(1, sp), nth(2, sp), nth(2, f)])(head(tail(head(tail(f)))))),
        tail(tail(pat))
    )

# Lean `Option Bool` test of a type pattern's runtime class (contract section 3); `i64` is aIsFix61, never `int`.
def xal_t18a_ty_test(ty, sv: str, vmap, smap):
    s = xal_t18a_nm(ty)
    if (ty is None):
        return ("(some (decide (" + sv + " = AVal.nil)))")
    elif (al_equal(s, "i64") or al_equal(s, "fixnum")):
        return ("(some (aTruth (aIsFix61 " + sv + ")))")
    elif (al_equal(s, "int") or al_equal(s, "integer")):
        return ("(some (aIsInt " + sv + "))")
    elif (al_equal(s, "num") or al_equal(s, "number")):
        return ("(some (aIsNum " + sv + "))")
    elif (al_equal(s, "f64") or al_equal(s, "float")):
        return ("(some (aIsFloat " + sv + "))")
    elif (al_equal(s, "str") or al_equal(s, "string")):
        return ("(some (aIsStr " + sv + "))")
    elif (al_equal(s, "sym") or al_equal(s, "symbol")):
        return ("(some (aIsSym " + sv + "))")
    elif (al_equal(s, "bool") or al_equal(s, "boolean")):
        return ("(some (decide (" + sv + " = aTrue) || decide (" + sv + " = AVal.nil)))")
    elif (al_equal(s, "any") or al_equal(s, "val")):
        return "(some true)"
    elif al_equal(s, "list"):
        return ("(some (aIsList " + sv + "))")
    elif (al_equal(s, "vec") or al_equal(s, "vector")):
        return ("(some (aTruth (aVecP " + sv + ")))")
    elif al_equal(s, "map"):
        return ("(some (aTruth (aMapP " + sv + ")))")
    elif al_truthy(member(s, ["i64-vec", "i32-vec", "u8-vec", "f32-vec", "f64-vec"])):
        return ("(some (aTruth (" + tail(assoc(
            s,
            [
                cons("i64-vec", "aI64VecP"),
                cons("i32-vec", "aI32VecP"),
                cons("u8-vec", "aU8VecP"),
                cons("f32-vec", "aF32VecP"),
                cons("f64-vec", "aF64VecP")
            ]
        )) + " " + sv + ")))")
    elif pairp(ty):
        return xal_t18a_ty_test_form(ty, sv, vmap, smap)
    elif ((not (smap is None)) and (ty in smap)):
        return ("(some (" + xal_struct_guard_pred(ty, smap.get(ty)) + " " + sv + "))")
    elif (not (xal_t18a_variant_tags(ty, vmap) is None)):
        return ("(some (" + xal_join(
            xal_list_map(
                (lambda tg: ("aIsDataTag " + xal_lean_str(tg) + " " + sv)),
                xal_t18a_variant_tags(ty, vmap)
            ),
            " || "
        ) + "))")
    else:
        return "none"

# Compound type tests: a quoted symbol, `(? T)` and `(or T ...)`.
# local
def xal_t18a_ty_test_form(ty, sv: str, vmap, smap):
    s = xal_t18a_nm(head(ty))
    if al_equal(s, "quote"):
        return ("(some (decide (" + sv + " = " + xal_emit_datum(head(tail(ty))) + ")))")
    elif al_equal(s, "?"):
        return ("(aPatOr (some (decide (" + sv + " = AVal.nil))) " + xal_t18a_ty_test(head(tail(ty)), sv, vmap, smap) + ")")
    elif al_equal(s, "or"):
        ts = xal_list_map((lambda x: xal_t18a_ty_test(x, sv, vmap, smap)), tail(ty))
        return xal_fold_left("aPatOr", tail(ts), head(ts))
    else:
        return "none"

# Data tags of every variant of data type `d` (by its declared name), or nil when `d` is not a data type.
# local
def xal_t18a_variant_tags(d, vmap):
    if (vmap is None):
        return None
    else:
        return xal_t18a_vtags_loop(map_keys(vmap), vmap, xal_t18a_nm(d), None)

# Loop of xal-t18a-variant-tags.
# local
def xal_t18a_vtags_loop(ks, vmap, dn: str, acc):
    if (ks is None):
        return reverse(acc)
    else:
        vi = vmap.get(head(ks))
        return xal_t18a_vtags_loop(tail(ks), vmap, dn, (
            cons(xal_data_tag(al_at(vi, 0), al_at(vi, 1)), acc)
            if al_equal(xal_t18a_nm(al_at(vi, 0)), dn)
            else acc
        ))

# Conditions of a record or type pattern, appended to the reversed accumulator like xal-aval-pat-conds.
def xal_t18a_pat_conds(pat, sv: str, vmap, smap, acc):
    if al_eq(head(pat), sym("__xt18a_ty")):
        return xal_aval_pat_conds(
            nth(2, pat),
            sv,
            vmap,
            smap,
            cons(xal_t18a_ty_test(head(tail(head(tail(pat)))), sv, vmap, smap), acc)
        )
    else:
        fs = xal_t18a_fields(pat)
        acc1 = xal_t18a_field_conds(fs, sv, vmap, smap, cons(("(some (aTruth (aMapP " + sv + ")))"), acc))
        if al_eq(head(head(tail(head(tail(pat))))), sym("closed")):
            return cons(("(some (decide (aMapLenN " + sv + " = " + xal_t18a_count(fs, sv) + ")))"), acc1)
        else:
            return acc1

# Field conditions in written order: presence for a required key, the sub-pattern over the value (nil when an
# optional key is absent), nothing for a defaulted field.
# local
def xal_t18a_field_conds(fs, sv: str, vmap, smap, acc):
    if (fs is None):
        return acc
    else:
        f = head(fs)
        k = nth(0, f)
        mode = nth(1, f)
        return xal_t18a_field_conds(tail(fs), sv, vmap, smap, (acc if al_eq(mode, sym("dflt")) else (xal_aval_pat_conds(
            nth(3, f),
            xal_t18a_get(sv, k),
            vmap,
            smap,
            cons(("(some " + xal_t18a_has(sv, k) + ")"), acc)
        ) if al_eq(mode, sym("req")) else xal_aval_pat_conds(nth(3, f), xal_t18a_get(sv, k), vmap, smap, acc))))

# Number of listed keys present, as a Lean Nat expression (a closed pattern requires it to equal the map's length).
# local
def xal_t18a_count(fs, sv: str) -> str:
    if (fs is None):
        return "0"
    else:
        return xal_join(
            xal_list_map((lambda f: ("(if " + xal_t18a_has(sv, head(f)) + " then 1 else 0)")), fs),
            " + "
        )

# Bindings of a record or type pattern: field values (a defaulted binder reads the value when present, else the
# arm's evaluated default `__xal_t18d<i>`).
def xal_t18a_pat_binds(pat, sv: str, vmap, smap, bnds, bvs):
    if al_eq(head(pat), sym("__xt18a_ty")):
        return xal_aval_pat_binds(nth(2, pat), sv, vmap, smap, bnds, bvs)
    else:
        return xal_t18a_field_binds(xal_t18a_fields(pat), sv, vmap, smap, bnds, bvs)

# Loop of xal-t18a-pat-binds over the fields.
# local
def xal_t18a_field_binds(fs, sv: str, vmap, smap, bnds, bvs):
    if (fs is None):
        return cons(bnds, bvs)
    else:
        f = head(fs)
        k = nth(0, f)
        sub = nth(3, f)
        if al_eq(nth(1, f), sym("dflt")):
            return xal_t18a_field_binds(tail(fs), sv, vmap, smap, (
                bnds
                if al_eq(sub, sym("_"))
                else cons(
                    cons(
                        xal_lean_var(sub),
                        ("(if " + xal_t18a_has(sv, k) + " then " + xal_t18a_get(sv, k) + " else __xal_t18d" + str(nth(2, f)) + ")")
                    ),
                    bnds
                )
            ), (bvs if al_eq(sub, sym("_")) else cons(sub, bvs)))
        else:
            r = xal_aval_pat_binds(sub, xal_t18a_get(sv, k), vmap, smap, bnds, bvs)
            return xal_t18a_field_binds(tail(fs), sv, vmap, smap, head(r), tail(r))

# Presence expressions `(idx . has-expr)` of every defaulted field of a pattern, in written depth-first order.
# local
def xal_t18a_dflt_presence(pat, sv: str, vmap, smap, acc):
    if (not (pairp(pat) and al_truthy(xal_proper_list_p(pat)) and symbolp(head(pat)))):
        return acc
    elif al_eq(head(pat), sym("__xt18a_ty")):
        return xal_t18a_dflt_presence(nth(2, pat), sv, vmap, smap, acc)
    elif al_eq(head(pat), sym("__xt18a_rec")):
        return xal_t18a_dflt_fields(xal_t18a_fields(pat), sv, vmap, smap, acc)
    elif al_eq(head(pat), sym("quote")):
        return acc
    elif (al_eq(head(pat), sym("cons")) and al_num_eq(xal_proper_list_len(pat), 3)):
        return xal_t18a_dflt_presence(nth(2, pat), ("(aCdr " + sv + ")"), vmap, smap, xal_t18a_dflt_presence(nth(1, pat), ("(aCar " + sv + ")"), vmap, smap, acc))
    elif al_eq(head(pat), sym("list")):
        return xal_t18a_dflt_presence(xal_desugar_list_pat(tail(pat)), sv, vmap, smap, acc)
    elif al_eq(head(pat), sym("vec")):
        return xal_t18a_dflt_vec(tail(pat), sv, 0, vmap, smap, acc)
    elif (((not (vmap is None)) and (head(pat) in vmap)) or
        ((not (smap is None)) and (head(pat) in smap))):
        return xal_t18a_dflt_vec(tail(pat), sv, 1, vmap, smap, acc)
    else:
        return acc

# xal-t18a-dflt-presence over vector, struct and variant slots.
# local
def xal_t18a_dflt_vec(ps, sv: str, i: int, vmap, smap, acc):
    if (ps is None):
        return acc
    else:
        return xal_t18a_dflt_vec(tail(ps), sv, al_wrap((i + 1)), vmap, smap, xal_t18a_dflt_presence(head(ps), ("(aVecRef " + sv + " (AVal.int " + str(i) + "))"), vmap, smap, acc))

# xal-t18a-dflt-presence over record fields (a nested record's defaults follow its parent field's).
# local
def xal_t18a_dflt_fields(fs, sv: str, vmap, smap, acc):
    if (fs is None):
        return acc
    else:
        f = head(fs)
        return xal_t18a_dflt_fields(tail(fs), sv, vmap, smap, (
            xal_append_fast(acc, [cons(nth(2, f), xal_t18a_has(sv, nth(0, f)))])
            if al_eq(nth(1, f), sym("dflt"))
            else xal_t18a_dflt_presence(nth(3, f), xal_t18a_get(sv, nth(0, f)), vmap, smap, acc)
        ))

# Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
def xal_t18a_dg_p(g) -> bool:
    return (
        pairp(g) and
        (
            al_eq(head(g), sym("__xt18a_dg")) and
            (pairp(tail(g)) and (pairp(head(tail(g))) and al_eq(head(head(tail(g))), sym("__xt18a_ds"))))
        )
    )

# Clauses this shard emits itself: the typed-match fallthrough marker and arms carrying defaults.
def xal_t18a_clause_p(sr) -> bool:
    return (
        True
        if al_eq(al_at(sr, 1), sym("__xt18a_end"))
        else (xal_t18a_dg_p(al_at(sr, 3)) if al_truthy(al_at(sr, 2)) else None)
    )

# A typed match carries the `__xt18a_end` arm.
def xal_t18a_typed_cls_p(cls) -> bool:
    if (not pairp(cls)):
        return None
    elif (pairp(head(cls)) and al_eq(head(head(cls)), sym("__xt18a_end"))):
        return True
    else:
        return xal_t18a_typed_cls_p(tail(cls))

# Prepare a T18a default-carrying match arm as `(cons cond-str-or-nil arm-body)` without recursing on REST.
def xal_t18a_prep_clause(sr, nf, int_vars, tenv, bvars):
    pat = al_at(sr, 1)
    guard = al_at(sr, 3)
    ds = tail(head(tail(guard)))
    g = nth(2, guard)
    body = ([None] if (al_at(sr, 4) is None) else al_at(sr, 4))
    vmap = xal_tenv_vmap(tenv)
    smap = xal_tenv_smap(tenv)
    conds = reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, None))
    bres = xal_aval_pat_binds(pat, "__xal_m", vmap, smap, None, None)
    new_bvs = xal_append_fast(tail(bres), bvars)
    iv2 = xal_remove_syms(tail(bres), int_vars)
    raw = xal_emit_progn(body, nf, iv2, tenv, new_bvs)
    inner = (
        raw
        if al_eq(g, True)
        else ("(if aTruth " + xal_emit_expr(g, nf, iv2, tenv, new_bvs) + " then " + raw + " else __xal_fall ())")
    )
    arm = xal_t18a_wrap_dflts(xal_t18a_dflt_presence(pat, "__xal_m", vmap, smap, None), ds, xal_aval_wrap_binds_rev(head(bres), inner), nf, int_vars, tenv, bvars)
    return cons((None if (conds is None) else xal_aval_join_pat_conds(conds)), arm)

# Emit a shard clause: the fallthrough marker yields `AVal.err "Match failure"`; an arm with defaults tests its
# pattern, then evaluates each absent default in written order in the scope enclosing the match (an `AVal.err`
# default is the arm's result, never a fallthrough), then binds, then runs the real guard and the body.
def xal_t18a_emit_clause(sr, rest, nf, int_vars, tenv, bvars, is_adt):
    if al_eq(al_at(sr, 1), sym("__xt18a_end")):
        return "(AVal.err \"Match failure\")"
    else:
        pr = xal_t18a_prep_clause(sr, nf, int_vars, tenv, bvars)
        cstr = head(pr)
        arm = tail(pr)
        next_str = xal_emit_match_clauses(rest, nf, int_vars, tenv, bvars, is_adt)
        return ("(let __xal_fall := fun (_ : Unit) => " + next_str + "; " + (arm if (cstr is None) else xal_match_pat_test_as(cstr, arm, next_str, "__xal_fall ()")) + ")")

# Wrap an arm in its defaults, first default outermost: `__xal_t18d<i>` is nil when the key is present (the default
# is never evaluated) and the default's value otherwise; an `AVal.err` default is returned as the arm's result.
# local
def xal_t18a_wrap_dflts(pres, ds, inner: str, nf, int_vars, tenv, bvars) -> str:
    if (pres is None):
        return inner
    else:
        p = head(pres)
        v = ("__xal_t18d" + str(head(p)))
        return ("(let " + v + " := (if " + tail(p) + " then AVal.nil else " + xal_emit_expr(nth(head(p), ds), nf, int_vars, tenv, bvars) + "); " + "if aIsErr " + v + " then " + v + " else " + xal_t18a_wrap_dflts(tail(pres), ds, inner, nf, int_vars, tenv, bvars) + ")")

# Expression heads of the synthetic default carrier (the purity audit walks their arguments as expressions).
def xal_t18a_expr_head_p(hd) -> bool:
    return (al_eq(hd, sym("__xt18a_dg")) or al_eq(hd, sym("__xt18a_ds")))

# Keep the elements satisfying `pred`.
# local
def xal_t18a_filter(pred, xs):
    if (xs is None):
        return None
    elif al_truthy(pred(head(xs))):
        return cons(head(xs), xal_t18a_filter(pred, tail(xs)))
    else:
        return xal_t18a_filter(pred, tail(xs))

# True when some element satisfies `pred`.
# local
def xal_t18a_any_p(pred, xs) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(pred(head(xs))):
        return True
    else:
        return xal_t18a_any_p(pred, tail(xs))

# Untyped map (the pre-pass walks arbitrary source data).
# local
def xal_t18a_map(f, xs):
    if (not pairp(xs)):
        return None
    else:
        return cons(f(head(xs)), xal_t18a_map(f, tail(xs)))

