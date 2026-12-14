# [Alien pure view (python) | 220 fns, 0 structs | 0 effectful]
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

# Rejects special forms and declarations from being used as thread-last (`->>`) pipeline steps.
def xal_thread_bad_head_p(hn):
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "__xa_vec_lit") or
            (
                al_equal(hn, "if") or
                (
                    al_equal(hn, "cond") or
                    (
                        al_equal(hn, "case") or
                        (
                            al_equal(hn, "match") or
                            (
                                al_equal(hn, "recv-match") or
                                (
                                    al_equal(hn, "if-some") or
                                    (
                                        al_equal(hn, "when-some") or
                                        (
                                            al_equal(hn, "if-match") or
                                            (
                                                al_equal(hn, "when-match") or
                                                (
                                                    al_equal(hn, "pack-dyn") or
                                                    (
                                                        al_equal(hn, "let") or
                                                        (
                                                            al_equal(hn, "let*") or
                                                            (
                                                                al_equal(hn, "par-let") or
                                                                (
                                                                    al_equal(hn, "mv-let") or
                                                                    (
                                                                        al_equal(hn, "bind") or
                                                                        (
                                                                            al_equal(hn, "lambda") or
                                                                            (
                                                                                al_equal(hn, "progn") or
                                                                                (
                                                                                    al_equal(hn, "and") or
                                                                                    (
                                                                                        al_equal(hn, "or") or
                                                                                        (
                                                                                            al_equal(hn, "def") or
                                                                                            (
                                                                                                al_equal(hn, "defun") or
                                                                                                (
                                                                                                    al_equal(hn, "def-") or
                                                                                                    (
                                                                                                        al_equal(hn, "defun-local") or
                                                                                                        (
                                                                                                            al_equal(hn, "struct") or
                                                                                                            (
                                                                                                                al_equal(hn, "defstruct") or
                                                                                                                (
                                                                                                                    al_equal(hn, "newtype") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "data") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "module") or
                                                                                                                            (
                                                                                                                                al_equal(hn, "import") or
                                                                                                                                (
                                                                                                                                    al_equal(hn, "export") or
                                                                                                                                    (
                                                                                                                                        al_equal(hn, "setq") or
                                                                                                                                        (
                                                                                                                                            al_equal(hn, "defvar") or
                                                                                                                                            (
                                                                                                                                                al_equal(hn, "while") or
                                                                                                                                                (
                                                                                                                                                    al_equal(hn, "with-arena") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(hn, "catch-return") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(hn, "return-val") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(hn, "values") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(hn, "future") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(hn, "map") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(hn, "->>") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(hn, "quasiquote") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(hn, "unquote") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(hn, "unquote-splicing") or
                                                                                                                                                                                        (al_equal(hn, "defmacro") or (al_equal(hn, "nil") or al_equal(hn, "t")))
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

# Fast scan checking whether any form in the program mentions the `->>` threading macro.
def xal_has_thread_loop(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if al_eq(e, sym("->>")):
            return True
        elif pairp(e):
            return xal_has_thread_loop(cons(head(e), cons(tail(e), rem)))
        else:
            return xal_has_thread_loop(rem)

# Collects every symbol appearing in the program so fresh `->>` temp bindings (`__th_N`) cannot capture user vars.
def xal_thread_used_loop(stk, used):
    if (stk is None):
        return used
    else:
        e = head(stk)
        rem = tail(stk)
        if symbolp(e):
            return xal_thread_used_loop(rem, map_put(used, string_downcase(str(e)), True))
        elif pairp(e):
            return xal_thread_used_loop(cons(head(e), cons(tail(e), rem)), used)
        else:
            return xal_thread_used_loop(rem, used)

# Allocates the next hygienic `__th_N` temporary symbol not present in the program's used-symbol set.
def xal_thread_fresh(n, used):
    nm = ("__th_" + str(n))
    if (nm in used):
        return xal_thread_fresh(al_wrap((n + 1)), used)
    else:
        return (string_to_symbol(nm), al_wrap((n + 1)), map_put(used, nm, True))

# Appends the threaded temporary symbol as the last argument of one `->>` step (bare fn or call list).
def xal_thread_apply_step(st, tsym):
    if symbolp(st):
        if ((st is None) or al_eq(st, True) or al_truthy(xal_thread_bad_head_p(string_downcase(str(st))))):
            return cons(None, ("Invalid ->> step: " + format_sexp(st)))
        else:
            return cons(True, [st, tsym])
    elif (pairp(st) and al_truthy(xal_proper_list_p(st))):
        shd = head(st)
        if (pairp(shd) or
            (symbolp(shd) and
                (not (shd is None)) and
                (not al_eq(shd, True)) and
                (not al_truthy(xal_thread_bad_head_p(string_downcase(str(shd))))))):
            return cons(True, append(st, [tsym]))
        else:
            return cons(None, ("Invalid ->> step: " + format_sexp(st)))
    else:
        return cons(None, ("Invalid ->> step: " + format_sexp(st)))

# Lowers a multi-step `->>` pipeline into a hygienic `let*` chain matching the compiler's `->>` expansion.
def xal_thread_build_letstar(steps, prev_sym, n, used, acc):
    ar = xal_thread_apply_step(head(steps), prev_sym)
    if (head(ar) is None):
        return (None, tail(ar), n, used)
    elif (tail(steps) is None):
        return (True, [sym("let*"), reverse(acc), tail(ar)], n, used)
    else:
        nsym, n1, u1 = xal_thread_fresh(n, used)
        return xal_thread_build_letstar(tail(steps), nsym, n1, u1, cons([nsym, tail(ar)], acc))

# Expands `->>` forms across a list of argument or body expressions while threading the hygiene counter.
def xal_thread_expand_list(xs, n, used, acc):
    if (xs is None):
        return (True, reverse(acc), n, used)
    else:
        ok, v, n1, u1 = xal_thread_expand_expr(head(xs), n, used)
        if (ok is None):
            return (None, v, n1, u1)
        else:
            return xal_thread_expand_list(tail(xs), n1, u1, cons(v, acc))

# Expands `->>` forms inside `let`/`let*`/`par-let` initializer expressions.
def xal_thread_expand_bnds(bnds, n, used, acc):
    if (bnds is None):
        return (True, reverse(acc), n, used)
    else:
        b = head(bnds)
        if (pairp(b) and al_truthy(xal_proper_list_p(b)) and al_num_eq(xal_proper_list_len(b), 2)):
            ok, rv, n1, u1 = xal_thread_expand_expr(head(tail(b)), n, used)
            if (ok is None):
                return (None, rv, n1, u1)
            else:
                return xal_thread_expand_bnds(tail(bnds), n1, u1, cons([head(b), rv], acc))
        else:
            return xal_thread_expand_bnds(tail(bnds), n, used, cons(b, acc))

# Expands `->>` forms across all test and body expressions of `cond` clauses.
def xal_thread_expand_cond(cls, n, used, acc):
    if (cls is None):
        return (True, reverse(acc), n, used)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xal_proper_list_p(cl))):
            ok, cl2, n1, u1 = xal_thread_expand_list(cl, n, used, None)
            if (ok is None):
                return (None, cl2, n1, u1)
            else:
                return xal_thread_expand_cond(tail(cls), n1, u1, cons(cl2, acc))
        else:
            return xal_thread_expand_cond(tail(cls), n, used, cons(cl, acc))

# Expands `->>` forms inside `case` clause bodies without altering datum key lists.
def xal_thread_expand_case(cls, n, used, acc):
    if (cls is None):
        return (True, reverse(acc), n, used)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xal_proper_list_p(cl))):
            ok, b2, n1, u1 = xal_thread_expand_list(tail(cl), n, used, None)
            if (ok is None):
                return (None, b2, n1, u1)
            else:
                return xal_thread_expand_case(tail(cls), n1, u1, cons(cons(head(cl), b2), acc))
        else:
            return xal_thread_expand_case(tail(cls), n, used, cons(cl, acc))

# Expands `->>` forms inside `match` `:when` guards and arm bodies while leaving patterns intact.
def xal_thread_expand_match(cls, n, used, acc):
    if (cls is None):
        return (True, reverse(acc), n, used)
    else:
        cl = head(cls)
        if (pairp(cl) and al_truthy(xal_proper_list_p(cl)) and pairp(tail(cl))):
            pat = head(cl)
            rest = tail(cl)
            if (symbolp(head(rest)) and
                al_equal(string_downcase(str(head(rest))), ":when") and
                pairp(tail(rest)) and
                pairp(tail(tail(rest)))):
                ok, g2, n1, u1 = xal_thread_expand_expr(head(tail(rest)), n, used)
                if (ok is None):
                    return (None, g2, n1, u1)
                else:
                    ok2, b2, n2, u2 = xal_thread_expand_list(tail(tail(rest)), n1, u1, None)
                    if (ok2 is None):
                        return (None, b2, n2, u2)
                    else:
                        return xal_thread_expand_match(tail(cls), n2, u2, cons(cons(pat, cons(head(rest), cons(g2, b2))), acc))
            else:
                ok, b2, n1, u1 = xal_thread_expand_list(rest, n, used, None)
                if (ok is None):
                    return (None, b2, n1, u1)
                else:
                    return xal_thread_expand_match(tail(cls), n1, u1, cons(cons(pat, b2), acc))
        else:
            return xal_thread_expand_match(tail(cls), n, used, cons(cl, acc))

# Recursively expands every `->>` expression into hygienic `let*` chains while skipping quoted datums.
def xal_thread_expand_expr(expr, n, used):
    if (not pairp(expr)):
        return (True, expr, n, used)
    elif (not al_truthy(xal_proper_list_p(expr))):
        if (symbolp(head(expr)) and al_equal(string_downcase(str(head(expr))), "->>")):
            return (None, "Malformed ->>: improper argument list", n, used)
        else:
            return (True, expr, n, used)
    else:
        hd = head(expr)
        args = tail(expr)
        if (not symbolp(hd)):
            return xal_thread_expand_list(expr, n, used, None)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return (True, expr, n, used)
            elif al_equal(hn, "->>"):
                if (args is None):
                    return (None, "Syntax error: ->> requires at least 1 argument", n, used)
                elif (tail(args) is None):
                    return xal_thread_expand_expr(head(args), n, used)
                else:
                    tsym, n1, u1 = xal_thread_fresh(n, used)
                    ok, built, n2, u2 = xal_thread_build_letstar(tail(args), tsym, n1, u1, [[tsym, head(args)]])
                    if (ok is None):
                        return (None, built, n2, u2)
                    else:
                        return xal_thread_expand_expr(built, n2, u2)
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and
                pairp(args) and
                al_truthy(xal_proper_list_p(head(args)))):
                ok, b2, n1, u1 = xal_thread_expand_bnds(head(args), n, used, None)
                if (ok is None):
                    return (None, b2, n1, u1)
                else:
                    ok2, bd2, n2, u2 = xal_thread_expand_list(tail(args), n1, u1, None)
                    if (ok2 is None):
                        return (None, bd2, n2, u2)
                    else:
                        return (True, cons(hd, cons(b2, bd2)), n2, u2)
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and pairp(args) and pairp(tail(args))):
                ok, p2, n1, u1 = xal_thread_expand_expr(head(tail(args)), n, used)
                if (ok is None):
                    return (None, p2, n1, u1)
                else:
                    ok2, bd2, n2, u2 = xal_thread_expand_list(tail(tail(args)), n1, u1, None)
                    if (ok2 is None):
                        return (None, bd2, n2, u2)
                    else:
                        return (True, cons(hd, cons(head(args), cons(p2, bd2))), n2, u2)
            elif (al_equal(hn, "lambda") and pairp(args)):
                rest = tail(args)
                if (pairp(rest) and
                    al_truthy(xal_arrow_sym_p(head(rest))) and
                    pairp(tail(rest)) and
                    pairp(tail(tail(rest)))):
                    ok, bd2, n1, u1 = xal_thread_expand_list(tail(tail(rest)), n, used, None)
                    if (ok is None):
                        return (None, bd2, n1, u1)
                    else:
                        return (True, cons(hd, cons(head(args), cons(head(rest), cons(head(tail(rest)), bd2)))), n1, u1)
                else:
                    ok, bd2, n1, u1 = xal_thread_expand_list(rest, n, used, None)
                    if (ok is None):
                        return (None, bd2, n1, u1)
                    else:
                        return (True, cons(hd, cons(head(args), bd2)), n1, u1)
            elif al_equal(hn, "cond"):
                ok, c2, n1, u1 = xal_thread_expand_cond(args, n, used, None)
                if (ok is None):
                    return (None, c2, n1, u1)
                else:
                    return (True, cons(hd, c2), n1, u1)
            elif (al_equal(hn, "case") and pairp(args)):
                ok, k2, n1, u1 = xal_thread_expand_expr(head(args), n, used)
                if (ok is None):
                    return (None, k2, n1, u1)
                else:
                    ok2, c2, n2, u2 = xal_thread_expand_case(tail(args), n1, u1, None)
                    if (ok2 is None):
                        return (None, c2, n2, u2)
                    else:
                        return (True, cons(hd, cons(k2, c2)), n2, u2)
            elif (al_equal(hn, "match") and pairp(args)):
                ok, s2, n1, u1 = xal_thread_expand_expr(head(args), n, used)
                if (ok is None):
                    return (None, s2, n1, u1)
                else:
                    ok2, c2, n2, u2 = xal_thread_expand_match(tail(args), n1, u1, None)
                    if (ok2 is None):
                        return (None, c2, n2, u2)
                    else:
                        return (True, cons(hd, cons(s2, c2)), n2, u2)
            else:
                ok, a2, n1, u1 = xal_thread_expand_list(args, n, used, None)
                if (ok is None):
                    return (None, a2, n1, u1)
                else:
                    return (True, cons(hd, a2), n1, u1)

# Expands `->>` forms appearing inside parameter refinement predicates `(x ty pred)`.
def xal_thread_expand_params(ps, n, used, acc):
    if (ps is None):
        return (True, reverse(acc), n, used)
    else:
        p = head(ps)
        if (pairp(p) and al_truthy(xal_proper_list_p(p)) and al_num_eq(xal_proper_list_len(p), 3)):
            ok, pr2, n1, u1 = xal_thread_expand_expr(nth(2, p), n, used)
            if (ok is None):
                return (None, pr2, n1, u1)
            else:
                return xal_thread_expand_params(tail(ps), n1, u1, cons([head(p), head(tail(p)), pr2], acc))
        else:
            return xal_thread_expand_params(tail(ps), n, used, cons(p, acc))

# Expands `->>` forms across a function's return refinement, contracts, and body after its parameter list.
def xal_thread_expand_rest(rest, n, used):
    if (pairp(rest) and
        symbolp(head(rest)) and
        al_equal(string_downcase(str(head(rest))), "->") and
        pairp(tail(rest)) and
        pairp(tail(tail(rest)))):
        rt = head(tail(rest))
        after = tail(tail(rest))
        ok, rt2, n1, u1 = (
    (
        lambda okp, pr2, np, up:
            ((None, pr2, np, up) if (okp is None) else (True, [head(rt), pr2], np, up))
    )(*(xal_thread_expand_expr(head(tail(rt)), n, used)))
    if (pairp(rt) and
        al_truthy(xal_proper_list_p(rt)) and
        al_num_eq(xal_proper_list_len(rt), 2) and
        pairp(head(tail(rt))))
    else (True, rt, n, used)
)
        if (ok is None):
            return (None, rt2, n1, u1)
        elif (pairp(after) and al_truthy(xal_cap_form_p(head(after))) and pairp(tail(after))):
            ok2, b2, n2, u2 = xal_thread_expand_list(tail(after), n1, u1, None)
            if (ok2 is None):
                return (None, b2, n2, u2)
            else:
                return (True, cons(head(rest), cons(rt2, cons(head(after), b2))), n2, u2)
        else:
            ok2, b2, n2, u2 = xal_thread_expand_list(after, n1, u1, None)
            if (ok2 is None):
                return (None, b2, n2, u2)
            else:
                return (True, cons(head(rest), cons(rt2, b2)), n2, u2)
    elif (pairp(rest) and al_truthy(xal_cap_form_p(head(rest))) and pairp(tail(rest))):
        ok, b2, n1, u1 = xal_thread_expand_list(tail(rest), n, used, None)
        if (ok is None):
            return (None, b2, n1, u1)
        else:
            return (True, cons(head(rest), b2), n1, u1)
    else:
        return xal_thread_expand_list(rest, n, used, None)

# Expands `->>` across all top-level functions, laws, and expressions while leaving type declarations untouched.
def xal_thread_expand_top_loop(forms, n, used, acc):
    if (forms is None):
        return cons(True, reverse(acc))
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xal_proper_list_p(f)) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "struct") or
                al_equal(hn, "defstruct") or
                al_equal(hn, "data") or
                al_equal(hn, "type") or
                al_equal(hn, "export") or
                al_equal(hn, "extern-c") or
                al_equal(hn, "export-c")):
                return xal_thread_expand_top_loop(tail(forms), n, used, cons(f, acc))
            elif ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                al_truthy(xal_proper_list_p(nth(2, f)))):
                ok, ps2, n1, u1 = xal_thread_expand_params(nth(2, f), n, used, None)
                if (ok is None):
                    return cons(None, ps2)
                else:
                    ok2, r2, n2, u2 = xal_thread_expand_rest(tail(tail(tail(f))), n1, u1)
                    if (ok2 is None):
                        return cons(None, r2)
                    else:
                        return xal_thread_expand_top_loop(tail(forms), n2, u2, cons(cons(head(f), cons(head(tail(f)), cons(ps2, r2))), acc))
            elif ((al_equal(hn, "law") or al_equal(hn, "bidi-law") or al_equal(hn, "verify-theorem")) and
                (xal_proper_list_len(f) >= 5) and
                symbolp(head(tail(f))) and
                al_truthy(xal_proper_list_p(nth(2, f)))):
                ok1, l2, n1, u1 = xal_thread_expand_expr(nth(3, f), n, used)
                if (ok1 is None):
                    return cons(None, l2)
                else:
                    ok2, r2, n2, u2 = xal_thread_expand_expr(nth(4, f), n1, u1)
                    if (ok2 is None):
                        return cons(None, r2)
                    else:
                        return xal_thread_expand_top_loop(tail(forms), n2, u2, cons(
                            cons(
                                head(f),
                                cons(head(tail(f)), cons(nth(2, f), cons(l2, cons(r2, tail(tail(tail(tail(tail(f)))))))))
                            ),
                            acc
                        ))
            else:
                ok, f2, n1, u1 = xal_thread_expand_expr(f, n, used)
                if (ok is None):
                    return cons(None, f2)
                else:
                    return xal_thread_expand_top_loop(tail(forms), n1, u1, cons(f2, acc))
        elif (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "->>")):
            return cons(None, "Malformed ->>: improper argument list")
        else:
            return xal_thread_expand_top_loop(tail(forms), n, used, cons(f, acc))

# Top-level `->>` expansion pass running after module flattening so extractor and compiler desugar identically.
def xal_expand_thread_forms(forms):
    if (not al_truthy(xal_has_thread_loop([forms]))):
        return cons(True, forms)
    else:
        used = xal_thread_used_loop([forms], {})
        return xal_thread_expand_top_loop(forms, 1, used, None)

# Returns a 4-value failure tuple `(nil msg 0 0)` for `xal-translate-program`.
def xal_fail_mv4(msg):
    return (None, msg, 0, 0)

# Tests whether a pattern contains an `or` sub-pattern outside quoted data.
def xal_pat_has_or_p(pat):
    if (not pairp(pat)):
        return None
    elif (not al_truthy(xal_proper_list_p(pat))):
        return None
    elif (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("__xa_vec_lit"))):
        return None
    elif al_eq(head(pat), sym("or")):
        return True
    else:
        return xal_pats_have_or_p(tail(pat))

# Tests whether any pattern in a list contains an `or` sub-pattern.
def xal_pats_have_or_p(pats):
    if (not pairp(pats)):
        return None
    elif al_truthy(xal_pat_has_or_p(head(pats))):
        return True
    else:
        return xal_pats_have_or_p(tail(pats))

# Counts the or-free disjuncts of a pattern, saturating at 129 so huge products are never built.
def xal_pat_disj_count(pat):
    if ((not pairp(pat)) or
        (not al_truthy(xal_proper_list_p(pat))) or
        al_eq(head(pat), sym("quote")) or
        al_eq(head(pat), sym("__xa_vec_lit"))):
        return 1
    elif al_eq(head(pat), sym("or")):
        return xal_pat_disj_count_sum(tail(pat), 0)
    else:
        return xal_pat_disj_count_prod(tail(pat), 1)

# Saturating sum of the disjunct counts of `or` alternatives.
def xal_pat_disj_count_sum(alts, acc):
    if (acc > 128):
        return 129
    elif (alts is None):
        return acc
    else:
        return xal_pat_disj_count_sum(tail(alts), al_wrap((acc + xal_pat_disj_count(head(alts)))))

# Saturating product of the disjunct counts of compound-pattern arguments (0 when an argument is an empty `or`).
def xal_pat_disj_count_prod(args, acc):
    if al_num_eq(acc, 0):
        return 0
    elif (acc > 128):
        return 129
    elif (args is None):
        return acc
    else:
        return xal_pat_disj_count_prod(tail(args), al_wrap((acc * xal_pat_disj_count(head(args)))))

# Lists a pattern's or-free disjuncts, leftmost `or` varying slowest (the compiler's distribution order).
def xal_pat_disjuncts(pat):
    if ((not pairp(pat)) or
        (not al_truthy(xal_proper_list_p(pat))) or
        al_eq(head(pat), sym("quote")) or
        al_eq(head(pat), sym("__xa_vec_lit"))):
        return [pat]
    elif al_eq(head(pat), sym("or")):
        return xal_pat_disjuncts_alts(tail(pat), None)
    else:
        return xal_cons_each(head(pat), xal_pat_combos(tail(pat)))

# Concatenates the disjuncts of each `or` alternative in order.
def xal_pat_disjuncts_alts(alts, racc):
    if (alts is None):
        return reverse(racc)
    else:
        return xal_pat_disjuncts_alts(tail(alts), xal_rev_append(xal_pat_disjuncts(head(alts)), racc))

# Cartesian product of the arguments' disjunct lists, leftmost argument varying slowest.
def xal_pat_combos(args):
    if (args is None):
        return [None]
    else:
        rest = xal_pat_combos(tail(args))
        return xal_pat_combos_each(xal_pat_disjuncts(head(args)), rest, None)

# Prefixes every combination in `rest` with each disjunct of the current argument, in order.
def xal_pat_combos_each(ds, rest, racc):
    if (ds is None):
        return reverse(racc)
    else:
        return xal_pat_combos_each(tail(ds), rest, xal_rev_append(xal_cons_each(head(ds), rest), racc))

# Conses `x` onto every list in `xss`.
def xal_cons_each(x, xss):
    if (xss is None):
        return None
    else:
        return cons(cons(x, head(xss)), xal_cons_each(x, tail(xss)))

# Normalizes one match clause pattern: bare `else` -> `_`; nested `or`s distributed (empty `or`s are left for the
# validator to reject; more than 128 disjuncts fails closed like the compiler).
def xal_mnorm_pat(pat):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return cons(True, sym("_"))
    elif (not al_truthy(xal_pat_has_or_p(pat))):
        return cons(True, pat)
    else:
        n = xal_pat_disj_count(pat)
        if al_num_eq(n, 0):
            return cons(True, pat)
        elif (n > 128):
            return cons(None, "Match error: or-pattern expansion exceeds 128 branches")
        else:
            ds = xal_pat_disjuncts(pat)
            return cons(True, (head(ds) if (tail(ds) is None) else cons(sym("or"), ds)))

# Normalizes the pattern of every clause in a `match`/`recv-match` clause list (non-pattern entries kept).
def xal_mnorm_clauses(cls, racc):
    if (cls is None):
        return cons(True, reverse(racc))
    elif (not pairp(cls)):
        return cons(True, xal_rev_append(racc, cls))
    elif (not pairp(head(cls))):
        return xal_mnorm_clauses(tail(cls), cons(head(cls), racc))
    elif (pairp(head(head(cls))) and
        symbolp(head(head(head(cls)))) and
        al_equal(string_downcase(str(head(head(head(cls))))), ":after")):
        return xal_mnorm_clauses(tail(cls), cons(head(cls), racc))
    else:
        return xal_let_ok(
            np(xal_mnorm_pat(head(head(cls))))(),
            xal_mnorm_clauses(tail(cls), cons(cons(np, tail(head(cls))), racc))
        )

# Normalizes the clause patterns of one `match`/`recv-match` form.
def xal_mnorm_match_form(e):
    if al_eq(head(e), sym("recv-match")):
        return xal_let_ok((ncls(xal_mnorm_clauses(tail(e), None)))(), cons(True, cons(head(e), ncls)))
    elif pairp(tail(e)):
        return xal_let_ok(
            (ncls(xal_mnorm_clauses(tail(tail(e)), None)))(),
            cons(True, cons(head(e), cons(head(tail(e)), ncls)))
        )
    else:
        return cons(True, e)

# Explicit-stack rewriter applying `xal-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
# quoted data and `case` clause key datum lists are left untouched. Returns `(t . expr)` or `(nil . err)`.
def xal_mnorm_eval(e, kstk):
    if ((not pairp(e)) or
        (not al_truthy(xal_proper_list_p(e))) or
        al_eq(head(e), sym("quote")) or
        al_eq(head(e), sym("__xa_vec_lit")) or
        al_eq(head(e), sym("quasiquote"))):
        return xal_mnorm_cont(cons(True, e), kstk)
    elif (al_eq(head(e), sym("case")) and pairp(tail(e))):
        return xal_mnorm_eval(head(tail(e)), cons([[head(e)], tail(tail(e)), True], kstk))
    else:
        r = (
            xal_mnorm_match_form(e)
            if (al_eq(head(e), sym("match")) or al_eq(head(e), sym("recv-match")))
            else cons(True, e)
        )
        if (head(r) is None):
            return r
        else:
            return xal_mnorm_eval(head(tail(r)), cons([None, tail(tail(r)), None], kstk))

# Continuation step of `xal-mnorm-eval` rebuilding normalized lists bottom-up while keeping `case` key datums verbatim.
def xal_mnorm_cont(res, kstk):
    if (head(res) is None):
        return res
    elif (kstk is None):
        return res
    else:
        fr = head(kstk)
        done = cons(tail(res), al_at(fr, 0))
        todo = al_at(fr, 1)
        is_case = al_at(fr, 2)
        if (todo is None):
            return xal_mnorm_cont(cons(True, reverse(done)), tail(kstk))
        elif al_truthy(is_case):
            cl = head(todo)
            rem = tail(todo)
            if (pairp(cl) and al_truthy(xal_proper_list_p(cl)) and pairp(tail(cl))):
                return xal_mnorm_eval(head(tail(cl)), cons([[head(cl)], tail(tail(cl)), None], cons([done, rem, True], tail(kstk))))
            else:
                return xal_mnorm_cont(cons(True, cl), cons([done, rem, True], tail(kstk)))
        else:
            return xal_mnorm_eval(head(todo), cons([done, tail(todo), None], tail(kstk)))

# Packs a 4-slot failure vector `(vec nil msg 0 0)` for arena-wrapped translation steps.
def xal_fail_vec4(msg):
    return [None, msg, 0, 0]

# Push all defun bodies and `requires`/`ensures`/`decreases` clauses onto one flat worklist for shared static soundness gates.
def xal_collect_stk_from_defuns(defuns, acc):
    if (defuns is None):
        return acc
    else:
        drec = head(defuns)
        return xal_collect_stk_from_defuns(tail(defuns), xal_rev_append(
            al_at(drec, 6),
            xal_rev_append(al_at(drec, 7), xal_rev_append(al_at(drec, 8), xal_rev_append(al_at(drec, 2), acc)))
        ))

# Push both sides of every parsed law onto the shared static-validation expression worklist.
def xal_collect_stk_from_laws(laws, acc):
    if (laws is None):
        return acc
    else:
        f = head(laws)
        return xal_collect_stk_from_laws(tail(laws), cons(nth(3, f), cons(nth(4, f), acc)))

# Runs all static soundness and hygiene gates (duplicates, collisions, matches, div0, typed-vecs, type topo-sort).
def xal_translate_validate(tdecls, defuns, laws, top_other, tenv):
    stk0 = xal_rev_append(top_other, None)
    stk1 = xal_collect_stk_from_laws(laws, stk0)
    stk2 = xal_collect_stk_from_defuns(defuns, stk1)
    return xal_let_ok(
        (_dup(xal_check_dup_tdecls_loop(tdecls, {}, {})))(
            _col(xal_check_lean_collisions(tdecls, defuns, laws, tenv)),
            _mat(xal_check_match_dups_loop(stk2, tenv)),
            _dz(xal_check_div0_loop(stk2)),
            _iv(xal_check_i64vec_parsed(defuns, laws, top_other, tenv)),
            _in(xal_check_intnum_parsed(defuns, laws, top_other, tenv))
        ),
        xal_topo_sort_tdecls(tdecls)
    )

# PROOF-2: a function with `requires` carries a proof obligation at every call site, which only the
# typed extraction generates (_h_req).  An untyped function (extracted to the AVal model) that calls
# or references such a function would silently skip the obligation, so fail closed (same rule as
# alien-verify: "cannot call typed/contracted function ... from untyped function").
# Lists functions whose preconditions or proof-carrying signatures require a checked caller.
def xal_collect_req_names(defuns, tenv, acc):
    if (defuns is None):
        return acc
    elif ((not (al_at(head(defuns), 6) is None)) or
        al_truthy(xal_t14_signature_proof_p(head(defuns), tenv))):
        return xal_collect_req_names(tail(defuns), tenv, map_put(acc, al_at(head(defuns), 0), True))
    else:
        return xal_collect_req_names(tail(defuns), tenv, acc)

# Scans an untyped function body for any call or reference to a precondition-bearing function.
def xal_find_req_mention(stk, reqs):
    if (stk is None):
        return None
    else:
        e = head(stk)
        if (e is None):
            return xal_find_req_mention(tail(stk), reqs)
        elif symbolp(e):
            if (e in reqs):
                return e
            else:
                return xal_find_req_mention(tail(stk), reqs)
        elif pairp(e):
            return xal_find_req_mention(cons(head(e), cons(tail(e), tail(stk))), reqs)
        elif vecp(e):
            return xal_find_req_mention(tail(stk), reqs)
        else:
            return xal_find_req_mention(tail(stk), reqs)

# Enforces PROOF-2 by rejecting untyped functions that call or mention functions with unchecked `requires` contracts.
def xal_check_untyped_req_calls(defuns, tsigs, reqs):
    if (defuns is None):
        return cons(True, None)
    elif (al_at(head(defuns), 0) in tsigs):
        return xal_check_untyped_req_calls(tail(defuns), tsigs, reqs)
    else:
        hit = xal_find_req_mention(al_at(head(defuns), 2), reqs)
        if (hit is None):
            return xal_check_untyped_req_calls(tail(defuns), tsigs, reqs)
        else:
            return cons(
                None,
                ("Lean verify error: untyped function '" + str(al_at(head(defuns), 0)) + "' calls or references '" + str(hit) + "' which has requires or a proof-carrying signature; add type annotations to the caller so the precondition is checked")
            )

# Reject precondition-bearing references in laws: their AVal backend has no call-site proof arguments.
# local
def xal_check_law_req_calls(laws: list[Any], reqs: dict[str, bool]) -> tuple[bool, Any]:
    if (laws is None):
        return cons(True, None)
    else:
        law = head(laws)
        hit = xal_find_req_mention([nth(3, law), nth(4, law)], reqs)
        if (hit is None):
            return xal_check_law_req_calls(tail(laws), reqs)
        else:
            return cons(
                None,
                ("Lean verify error: law '" + str(nth(1, law)) + "' calls or references '" + str(hit) + "' which has requires; use a typed ensures instead")
            )

# Returns the theorem name declared on the line starting at i (`theorem n` or `@[attr] theorem n`), or nil.
# local
def xal_line_theorem_name(s: str, i: int, eol: int) -> Any:
    at_p = string_eq_at(s, i, "@[")
    k = (al_wrap((i + 8)) if al_truthy(string_eq_at(s, i, "theorem ")) else ((
        lambda j:
            (al_wrap((j + 10)) if ((j >= 0) and (j < eol)) else -1)
    )(string_find(s, "] theorem ", i)) if al_truthy(at_p) else -1))
    if (k < 0):
        return None
    else:
        e = string_find(s, " ", k)
        if ((e < 0) or (e > eol) or al_num_eq(e, k)):
            return None
        else:
            return al_sub(s, k, e)

# Renders one `#print axioms` line per name, in reverse list order onto acc.
# local
def xal_axiom_audit_lines(names: list[str], acc: list[str]) -> list[str]:
    if (names is None):
        return acc
    else:
        return xal_axiom_audit_lines(tail(names), cons(("#print axioms " + head(names) + "\n"), acc))

# Collects, in reverse order, the public theorem names declared at line starts of s from byte i on.
# local
def xal_collect_theorem_names(s: str, i: int, acc: list[str]) -> list[str]:
    if (i >= al_len(s)):
        return acc
    else:
        nl = bytes_find_byte(s, i, 10)
        eol = (al_len(s) if (nl < 0) else nl)
        nm = xal_line_theorem_name(s, i, eol)
        acc2 = (acc if (nm is None) else cons(nm, acc))
        if (nl < 0):
            return acc2
        else:
            return xal_collect_theorem_names(s, al_wrap((nl + 1)), acc2)

# Renders a `#print axioms` line for each inlined prelude theorem when the body already audits its own theorems,
# so a file that carries any audit command audits every public theorem it declares (full-coverage proof gate).
# local
def xal_prelude_axiom_audits(s_pre: str, body: str, use_pre) -> str:
    if (al_truthy(use_pre) or (not al_truthy(xal_str_contains_p(body, "\n#print axioms ")))):
        return ""
    else:
        rnames = xal_collect_theorem_names(s_pre, 0, None)
        if (rnames is None):
            return ""
        else:
            return ("-- Axiom audits of the inlined prelude theorems\n" + string_join(xal_axiom_audit_lines(rnames, None), "") + "\n")

# Runs call-graph/SCC/fuel analysis and emits the Lean 4 namespace with either inline prelude or AlienPrelude .olean import;
# `rec-preds` is the Lean text of the Wave-T15 record shape predicates, emitted after the type declarations.
def xal_translate_emit_opts(mod_name, defuns, tdecls_ord, laws, def_map, tenv, use_pre, rec_preds):
    cg = xal_build_callgraph_loop(defuns, def_map, {})
    cyc = xal_find_cycles(defuns, cg)
    nf, mut = xal_fuel_closures(cg, cyc)
    nonf, mutf, wrapf = xal_split_defuns_loop(defuns, nf, mut, None, None, None)
    nonf_ord = xal_topo_sort(nonf, cg)
    wrapf_ord = xal_topo_sort(wrapf, cg)
    cg_noself = xal_build_noself_cg_loop(mutf, cg, {})
    mutf_ord = xal_topo_sort(mutf, cg_noself)
    s_pre = (xal_emit_prelude_open(mod_name) if al_eq(use_pre, sym("open")) else (xal_emit_prelude_import(mod_name) if al_truthy(use_pre) else xal_emit_prelude(mod_name)))
    s_types = xal_emit_type_decls_loop(tdecls_ord, xal_tenv_smap(tenv), xal_tenv_dmap(tenv), None)
    nonf_res = xal_emit_nonfuel_defuns_loop(nonf_ord, nf, {}, tenv, cg, None)
    if (al_at(nonf_res, 0) is None):
        return [None, al_at(nonf_res, 1), 0, 0]
    else:
        s_nonf = al_at(nonf_res, 1)
        tsigs1 = al_at(nonf_res, 2)
        s_mut = ("" if (mutf is None) else (xal_emit_mutual_defun(head(mutf), nf, tenv) if (tail(mutf) is None) else ("mutual\n" + xal_emit_defuns_loop(mutf, 2, nf, tenv, None) + "end\n\n")))
        s_wrap = xal_emit_defuns_loop(wrapf_ord, 3, nf, tenv, None)
        mut_t_res = xal_emit_rec_typed_loop(mutf_ord, cyc, cg, nf, tsigs1, tenv, None)
        if (al_at(mut_t_res, 0) is None):
            return [None, al_at(mut_t_res, 1), 0, 0]
        else:
            wrap_t_res = xal_emit_rec_typed_loop(wrapf_ord, cyc, cg, nf, al_at(mut_t_res, 2), tenv, None)
            if (al_at(wrap_t_res, 0) is None):
                return [None, al_at(wrap_t_res, 1), 0, 0]
            else:
                reqs = xal_collect_req_names(defuns, tenv, {})
                rq = xal_let_ok(
                    (_c(xal_t14_check_untyped_ctors(defuns, al_at(wrap_t_res, 2), tenv)))(),
                    (
                        cons(True, None)
                        if al_num_eq(al_len(reqs), 0)
                        else xal_let_ok(
                            (_r(xal_check_law_req_calls(laws, reqs)))(),
                            xal_check_untyped_req_calls(defuns, al_at(wrap_t_res, 2), reqs)
                        )
                    )
                )
                if (head(rq) is None):
                    return [None, tail(rq), 0, 0]
                else:
                    s_rec_t = (al_at(mut_t_res, 1) + al_at(wrap_t_res, 1))
                    s_laws = xal_emit_laws_loop(laws, nf, def_map, cg, tenv, None)
                    body = bytes_concat([s_types, rec_preds, s_nonf, s_mut, s_wrap, s_rec_t, s_laws])
                    out = bytes_concat([s_pre, body, xal_prelude_axiom_audits(s_pre, body, use_pre), "end ", mod_name, "\n"])
                    dcnt = xal_proper_list_len(defuns)
                    lcnt = xal_count_lines(out)
                    return [True, out, dcnt, lcnt]

# Runs call-graph/SCC/fuel analysis and emits the standalone Lean 4 namespace with inline prelude.
def xal_translate_emit(mod_name, defuns, tdecls_ord, laws, def_map, tenv):
    return xal_translate_emit_opts(mod_name, defuns, tdecls_ord, laws, def_map, tenv, None, "")

# Test for a possible normalizer target before rebuilding ordinary programs. Dotted and quoted data can
# trigger the slow path, but no match/recv-match head that the rewriter could visit is missed.
# local
def xal_mnorm_needed_p(e: Any, pending: list[Any]) -> bool:
    if pairp(e):
        hd = head(e)
        return (
            True
            if al_eq(hd, sym("match"))
            else (
                True
                if al_eq(hd, sym("recv-match"))
                else (
                    xal_mnorm_needed_p(hd, cons(tail(e), pending))
                    if pairp(hd)
                    else xal_mnorm_needed_p(tail(e), pending)
                )
            )
        )
    elif (pending is None):
        return None
    else:
        return xal_mnorm_needed_p(head(pending), tail(pending))

# Name of a top-level definition form (generic `(name a !e)` headers included), or nil for any other form.
# local
def xal_roots_def_name(f):
    if (pairp(f) and
        pairp(tail(f)) and
        (al_eq(head(f), sym("def")) or
            al_eq(head(f), sym("def-")) or
            al_eq(head(f), sym("defun")) or
            al_eq(head(f), sym("defun-local")))):
        h = head(tail(f))
        if symbolp(h):
            return h
        elif (pairp(h) and symbolp(head(h))):
            return head(h)
        else:
            return None
    else:
        return None

# Indexes the definitions of a flattened program by name.
# local
def xal_roots_def_map(forms, acc):
    if (forms is None):
        return acc
    else:
        nm = xal_roots_def_name(head(forms))
        return xal_roots_def_map(tail(forms), (acc if (nm is None) else map_put(acc, nm, head(forms))))

# Definition names matching one requested root: the exact name, or a module-qualified `m/name` for `name`.
# local
def xal_roots_matches(root, keys, acc):
    if (keys is None):
        return acc
    else:
        k = str(head(keys))
        hit = (
            al_equal(k, root) or
            (
                al_bool((al_len(k) > al_len(root))) and
                al_equal(al_sub(k, al_wrap((al_len(k) - al_wrap((al_len(root) + 1)))), al_len(k)), ("/" + root))
            )
        )
        return xal_roots_matches(root, tail(keys), (cons(head(keys), acc) if al_truthy(hit) else acc))

# Resolves every root to exactly one definition, failing closed on a missing or ambiguous name.
# local
def xal_roots_resolve_all(roots, keys, acc):
    if (roots is None):
        return cons(True, reverse(acc))
    else:
        ms = xal_roots_matches(head(roots), keys, None)
        if (ms is None):
            return cons(None, ("--roots: no definition named " + head(roots)))
        elif (not (tail(ms) is None)):
            return cons(None, ("--roots: ambiguous definition name " + head(roots)))
        else:
            return xal_roots_resolve_all(tail(roots), keys, cons(head(ms), acc))

# Marks every definition reachable from the worklist: any symbol occurring in a kept body that names a definition
# is kept (a conservative over-approximation of the call graph, so no callee is ever dropped).
# local
def xal_roots_close(stk, defs, keep):
    if (stk is None):
        return keep
    else:
        x = head(stk)
        rest = tail(stk)
        if pairp(x):
            return xal_roots_close(cons(head(x), cons(tail(x), rest)), defs, keep)
        elif vecp(x):
            return xal_roots_close(xal_rev_append(reverse(xal_vec_to_list(x)), rest), defs, keep)
        elif (symbolp(x) and (not (x is None)) and (x in defs) and (not (x in keep))):
            return xal_roots_close(cons(defs.get(x), rest), defs, map_put(keep, x, True))
        else:
            return xal_roots_close(rest, defs, keep)

# Keeps every non-definition form and exactly the definitions reachable from the roots, in source order.
# local
def xal_roots_filter(forms, keep, acc):
    if (forms is None):
        return reverse(acc)
    else:
        nm = xal_roots_def_name(head(forms))
        return xal_roots_filter(tail(forms), keep, (cons(head(forms), acc) if ((nm is None) or (nm in keep)) else acc))

# `--roots` slicing: prunes a flattened program to the call-graph closure of the named roots, failing closed on an
# unknown root and re-running the non-UTF-8 literal check over what is kept (only pruned code may hold such bytes).
def xal_roots_prune(forms, roots):
    defs = xal_roots_def_map(forms, {})
    return xal_let_ok(
        (resolved(xal_roots_resolve_all(roots, map_keys(defs), None)))(),
        (
            lambda keep:
                (
                    lambda kept:
                        (cons(None, xal_non_utf8_msg()) if al_truthy(xal_has_non_utf8_p([kept])) else cons(True, kept))
                )(xal_roots_filter(forms, keep, None))
        )(xal_roots_close(xal_list_map((lambda k: defs.get(k)), resolved), defs, xal_roots_mark(resolved, {})))
    )

# Seeds the reachability set with the resolved roots themselves.
# local
def xal_roots_mark(names, acc):
    if (names is None):
        return acc
    else:
        return xal_roots_mark(tail(names), map_put(acc, head(names), True))

# End-to-end AST-to-Lean 4 pipeline with optional precompiled AlienPrelude import (for --self-test).
def xal_translate_program_opts(forms0, mod_name, use_pre):
    return xal_translate_program_roots(forms0, mod_name, use_pre, None)

# Pipeline core: `roots` (a list of definition names, or nil for the whole program) slices the flattened program
# before the purity audit, so only the named definitions and their callees must have a Lean model.
def xal_translate_program_roots(forms0, mod_name, use_pre, roots):
    return xal_let_ok_or(
        xal_fail_mv4,
        (_internal((cons(None, "Type error: reserved ADT field marker") if al_truthy(xal_has_sym_loop([forms0], sym("__xat_match_field"))) else (cons(None, "Reserved extractor name is not allowed in source: __xal_t18_") if (not (xal_t15_find_sym([forms0], "__xal_t18_") is None)) else cons(True, None)))))(
            t21af(xal_t21a_desugar(forms0)),
            rf0(xal_t21_refine_desugar(t21af)),
            t18f(xal_t18a_desugar(xal_mv_box_forms(rf0))),
            nforms((xal_mnorm_eval(t18f, None) if al_truthy(xal_mnorm_needed_p(t18f, None)) else cons(True, t18f))),
            _pc(xal_t9c_precheck_raw(nforms)),
            mforms(xal_expand_modules(nforms)),
            t21f(xal_t21_dyn_desugar(mforms, nforms, roots)),
            t18bf(xal_t18b_desugar(t21f, roots)),
            t15(xal_t15_desugar(t18bf)),
            tforms(xal_t9c_desugar(al_at(t15, 0))),
            forms1(xal_expand_thread_forms(tforms)),
            forms((cons(True, forms1) if (roots is None) else xal_roots_prune(forms1, roots))),
            pinfo(xal_verify_purity_and_parse(forms))
        ),
        (
            lambda parsed:
                (
                    lambda defuns, tdecls0, laws, def_map, tenv00, top_other:
                        (
                            lambda tdecls, tenv0:
                                (
                                    lambda tenv:
                                        (
                                            lambda vres:
                                                (
                                                    (None, tail(vres), 0, 0)
                                                    if (head(vres) is None)
                                                    else (
                                                        lambda t14:
                                                            (
                                                                (None, tail(t14), 0, 0)
                                                                if (head(t14) is None)
                                                                else (
                                                                    lambda r:
                                                                        (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
                                                                )(xal_translate_emit_opts(mod_name, defuns, tail(vres), laws, def_map, tenv, use_pre, al_at(t15, 1)))
                                                            )
                                                    )(xal_t14_check_unextracted(parsed, top_other, defuns, tenv, xal_t12_ctor_ref_names(forms)))
                                                )
                                        )(xal_translate_validate(tdecls, defuns, laws, top_other, tenv))
                                )(xal_tenv_with_rmap(tenv0, al_at(t15, 2)))
                        )(*(xal_t21a_resolve_tenv(tdecls0, tenv00)))
                )(*(xal_collect_parsed_loop(parsed, None, None, None, None, {}, {}, {}, {}, {})))
        )(tail(pinfo))
    )

# End-to-end AST-to-Lean 4 pipeline: module expansion, `->>` desugaring, purity/soundness audits, and standalone emission.
def xal_translate_program(forms0, mod_name):
    return xal_translate_program_opts(forms0, mod_name, None)

# Lowercased head symbol of a list form; the empty string marks anything that is not a symbol-headed list.
# local
def xal_t9c_head(f: Any) -> str:
    if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
        return string_downcase(str(head(f)))
    else:
        return ""

# Push vector elements onto a worklist so the reserved-namespace scan inspects vector literals too.
# local
def xal_t9c_push_vec(v: Any, i: int, stk: list[Any]) -> list[Any]:
    if (i < 0):
        return stk
    else:
        return xal_t9c_push_vec(v, al_wrap((i - 1)), cons(al_at(v, i), stk))

# First symbol anywhere in the worklist that invades the generated `__xat_` namespace, or nil when user code
# leaves the reserved namespace alone.
# local
def xal_t9c_reserved_hit(stk: list[Any]) -> str | None:
    if (stk is None):
        return None
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        al_truthy(xal_str_contains_p(string_downcase(str(head(stk))), "__xat_"))):
        return str(head(stk))
    elif pairp(head(stk)):
        return xal_t9c_reserved_hit(cons(caar(stk), cons(cdar(stk), tail(stk))))
    elif vecp(head(stk)):
        return xal_t9c_reserved_hit(xal_t9c_push_vec(head(stk), al_wrap((al_len(head(stk)) - 1)), tail(stk)))
    else:
        return xal_t9c_reserved_hit(tail(stk))

# Reports whether any `!`-sigil symbol occurs in a form, the gate that keeps trait methods and impl members pure.
# local
def xal_t9c_has_bang(stk: list[Any]) -> bool:
    if (stk is None):
        return None
    elif al_truthy(xal_sym_bang_p(head(stk))):
        return True
    elif pairp(head(stk)):
        return xal_t9c_has_bang(cons(caar(stk), cons(cdar(stk), tail(stk))))
    else:
        return xal_t9c_has_bang(tail(stk))

# A 2+-element list anywhere in a def header tail is the `(tyvar Trait ...)` marker of a constrained generic.
# local
def xal_t9c_has_constraint_p(xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and
        al_truthy(xal_proper_list_p(head(xs))) and
        (xal_proper_list_len(head(xs)) >= 2)):
        return True
    else:
        return xal_t9c_has_constraint_p(tail(xs))

# Classifies a form as one of the three T9C constructs, returning nil for every ordinary top-level form.
# local
def xal_t9c_kind(f: Any) -> Any:
    hn = xal_t9c_head(f)
    if al_equal(hn, "trait"):
        return sym("trait")
    elif al_equal(hn, "impl"):
        return sym("impl")
    elif ((al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun") or
            al_equal(hn, "defun-local")) and
        pairp(tail(f)) and
        pairp(head(tail(f))) and
        al_truthy(xal_proper_list_p(head(tail(f)))) and
        al_truthy(xal_t9c_has_constraint_p(tail(head(tail(f)))))):
        return sym("generic")
    else:
        return None

# Lets programs without any trait construct skip the whole pass unchanged.
# local
def xal_t9c_any_p(forms: Any) -> bool:
    if (not pairp(forms)):
        return None
    elif (not (xal_t9c_kind(head(forms)) is None)):
        return True
    else:
        return xal_t9c_any_p(tail(forms))

# Residual guard against an UNFLATTENED module form reaching the trait pass. Module-scoped `(trait ...)` and
# `(impl ...)` are fully modelled: the module flattener runs first and hands this pass the qualified `m/Name`
# declarations, so this check can only fire on a module body the flattener did not rewrite.
# local
def xal_t9c_check_modules(forms: Any, inmod: bool) -> XalRespair:
    if (not pairp(forms)):
        return cons(True, None)
    else:
        f = head(forms)
        k = xal_t9c_kind(f)
        if (al_truthy(inmod) and (not (k is None))):
            return cons(
                None,
                ("Trait error: " + str(k) + " declarations inside a module are not yet modelled by Lean 4 extraction")
            )
        elif (al_equal(xal_t9c_head(f), "module") and al_truthy(xal_proper_list_p(f)) and pairp(tail(f))):
            return xal_let_ok(
                (_r(xal_t9c_check_modules(tail(tail(f)), True)))(),
                xal_t9c_check_modules(tail(forms), inmod)
            )
        else:
            return xal_t9c_check_modules(tail(forms), inmod)

# Splits a list after `n` elements so a def's signature prefix can be kept verbatim.
# local
def xal_t9c_split_at(xs: Any, n: int, acc: list[Any]) -> tuple[Any, Any]:
    if ((n <= 0) or (not pairp(xs))):
        return cons(reverse(acc), xs)
    else:
        return xal_t9c_split_at(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Recognizes a def's effect annotation, either one `!tag` symbol or a parenthesized list of them.
# local
def xal_t9c_eff_spec_p(x: Any) -> bool:
    return al_or(
        xal_sym_bang_p(x),
        lambda: (
            (xal_list_all_p((lambda y: xal_sym_bang_p(y)), x) if al_truthy(xal_proper_list_p(x)) else None)
            if pairp(x)
            else None
        )
    )

# Structural type comparison with ASCII case folding: an impl signature must equal the trait signature with
# the trait type variable substituted.
# local
def xal_t9c_type_eq_p(a: Any, b: Any) -> bool:
    if (symbolp(a) and symbolp(b)):
        return al_equal(string_downcase(str(a)), string_downcase(str(b)))
    elif (pairp(a) and pairp(b)):
        return (
            xal_t9c_type_eq_p(tail(a), tail(b))
            if al_truthy(xal_t9c_type_eq_p(head(a), head(b)))
            else None
        )
    else:
        return al_equal(a, b)

# Compares two typed parameter lists position by position, ignoring the parameter names.
# local
def xal_t9c_param_types_eq_p(a: Any, b: Any) -> bool:
    if ((not pairp(a)) and (not pairp(b))):
        return True
    elif ((not pairp(a)) or (not pairp(b))):
        return None
    elif (not al_truthy(xal_t9c_type_eq_p(nth(1, head(a)), nth(1, head(b))))):
        return None
    else:
        return xal_t9c_param_types_eq_p(tail(a), tail(b))

# Parallel symbol substitution over a form tree, used for type instantiation and positional contract renaming;
# quoted data is never rewritten.
# local
def xal_t9c_subst(e: Any, sub: dict[str, Any]) -> Any:
    if (symbolp(e) and (not (e is None))):
        low = string_downcase(str(e))
        if (low in sub):
            return sub.get(low)
        else:
            return e
    elif (not pairp(e)):
        return e
    elif (al_eq(head(e), sym("quote")) or al_eq(head(e), sym("quasiquote"))):
        return e
    else:
        return xal_t9c_subst_list(e, sub, None)

# Spine-iterative helper of the substituting tree walk, preserving any dotted tail.
# local
def xal_t9c_subst_list(xs: Any, sub: dict[str, Any], acc: list[Any]) -> Any:
    if (xs is None):
        return reverse(acc)
    elif (not pairp(xs)):
        return xal_rev_append(acc, xs)
    else:
        return xal_t9c_subst_list(tail(xs), sub, cons(xal_t9c_subst(head(xs), sub), acc))

# Parses a typed parameter list into `(name type)` pairs, rejecting bare or malformed trait parameters.
# local
def xal_t9c_parse_params(ps: Any, what: str, seen: dict[str, bool], acc: list[Any]) -> XalRespair:
    if (ps is None):
        return cons(True, reverse(acc))
    elif (not pairp(ps)):
        return cons(None, ("Trait error: malformed parameter list in " + what))
    else:
        p = head(ps)
        if (not (pairp(p) and
            al_truthy(xal_proper_list_p(p)) and
            al_num_eq(xal_proper_list_len(p), 2) and
            symbolp(head(p)) and
            (not (head(p) is None)))):
            return cons(None, ("Trait error: every parameter of " + what + " must be a typed (name type) pair"))
        else:
            low = string_downcase(str(head(p)))
            if (low in seen):
                return cons(None, ("Trait error: duplicate parameter " + low + " in " + what))
            elif al_equal(low, "result"):
                return cons(
                    None,
                    ("Trait error: " + what + " may not name a parameter result (result names the return value in contracts)")
                )
            else:
                return xal_t9c_parse_params(tail(ps), what, map_put(seen, low, True), cons(p, acc))

# A trait method spec is bodyless: everything after the return type must be a `requires` or `ensures` contract.
# local
def xal_t9c_only_contracts(xs: Any, what: str) -> XalRespair:
    if (xs is None):
        return cons(True, True)
    elif (not pairp(xs)):
        return cons(None, ("Trait error: malformed contract list in " + what))
    elif al_truthy((lambda hn: (al_equal(hn, "requires") or al_equal(hn, "ensures")))(xal_t9c_head(head(xs)))):
        return xal_t9c_only_contracts(tail(xs), what)
    else:
        return cons(None, ("Trait error: " + what + " must be bodyless with only requires/ensures contracts"))

# Splits a def tail into its leading contracts and the remaining body forms.
# local
def xal_t9c_split_contracts(xs: Any, acc: list[Any]) -> tuple[Any, Any]:
    if (pairp(xs) and
        al_truthy((lambda hn: (al_equal(hn, "requires") or al_equal(hn, "ensures")))(xal_t9c_head(head(xs))))):
        return xal_t9c_split_contracts(tail(xs), cons(head(xs), acc))
    else:
        return cons(reverse(acc), xs)

# A punctuation-only head is an operator spelling, never a legal trait method or constrained generic name,
# so the reserved-name test requires at least one ASCII letter.
# local
def xal_t9c_has_letter_p(s: str, i: int) -> bool:
    if (i >= al_len(s)):
        return None
    elif ((al_at(s, i) >= 97) and (al_at(s, i) <= 122)):
        return True
    elif ((al_at(s, i) >= 65) and (al_at(s, i) <= 90)):
        return True
    else:
        return xal_t9c_has_letter_p(s, al_wrap((i + 1)))

# A trait method or constrained generic name becomes a call head during resolution, so a name that shadows a
# builtin, special form, declaration keyword, contract clause or type name would redirect unrelated calls
# into an impl and model a program the compiler never produces; such names are refused.
# Rejects a name that would capture an unrelated call: a builtin, special form, declaration keyword, type
# name, punctuation-only or `__` name.  A module-qualified `m/cmp` produced by the flattener is exempt from
# the builtin and type-name checks (qualification already prevents capture) but keeps the `__` and
# has-a-letter rules.
# local
def xal_t9c_reserved_name_p(nm: Any) -> bool:
    if (not (symbolp(nm) and (not (nm is None)) and (not al_eq(nm, True)))):
        return True
    else:
        low = string_downcase(str(nm))
        if al_truthy(xal_t9c_qual_name_p(low)):
            return xal_t9c_reserved_base_p(xal_t9c_base_name(low))
        else:
            return al_or(xal_t9c_reserved_base_p(low), lambda: al_bool((xal_last_slash_loop(low, 0, -1) >= 0)))

# The reserved-name test on one unqualified name, applied to the BASE component of a flattened `m/cmp`
# exactly as the compiler's own trait-method check does, so a module trait may not name a method `len`.
# local
def xal_t9c_reserved_base_p(low: str) -> bool:
    nm = string_to_symbol(low)
    return al_or(
        xal_impure_op_p(nm),
        lambda: al_or(
            xal_pure_builtin_p(nm),
            lambda: al_or(
                xal_thread_bad_head_p(low),
                lambda: al_or(
                    xal_known_type_sym_p(nm),
                    lambda: al_or(
                        xal_reserved_type_name_p(nm),
                        lambda: al_or(
                            xal_rest_sym_p(nm),
                            lambda: (
                                True
                                if al_equal(low, "type")
                                else (
                                    True
                                    if al_equal(low, "trait")
                                    else (
                                        True
                                        if al_equal(low, "impl")
                                        else (
                                            True
                                            if al_equal(low, "result")
                                            else (
                                                True
                                                if al_equal(low, "->")
                                                else (
                                                    True
                                                    if al_equal(low, "_")
                                                    else (
                                                        True
                                                        if al_equal(low, "law")
                                                        else (
                                                            True
                                                            if al_equal(low, "bidi-law")
                                                            else (
                                                                True
                                                                if al_equal(low, "verify-theorem")
                                                                else (
                                                                    True
                                                                    if al_equal(low, "requires")
                                                                    else (
                                                                        True
                                                                        if al_equal(low, "ensures")
                                                                        else (
                                                                            True
                                                                            if al_equal(low, "decreases")
                                                                            else (
                                                                                True
                                                                                if al_equal(low, "extern-c")
                                                                                else (
                                                                                    True
                                                                                    if al_equal(low, "export-c")
                                                                                    else (
                                                                                        True
                                                                                        if al_equal(low, "recv-match")
                                                                                        else (
                                                                                            True
                                                                                            if al_equal(low, "when")
                                                                                            else (
                                                                                                True
                                                                                                if al_equal(low, "unless")
                                                                                                else (
                                                                                                    True
                                                                                                    if al_equal(low, "assert")
                                                                                                    else (
                                                                                                        True
                                                                                                        if al_equal(low, "unquote")
                                                                                                        else (
                                                                                                            True
                                                                                                            if al_equal(low, "unquote-splicing")
                                                                                                            else (
                                                                                                                True
                                                                                                                if al_equal(low, "quasiquote")
                                                                                                                else al_or(
                                                                                                                    xal_str_starts_with_p(low, "__"),
                                                                                                                    lambda: al_bool((not al_truthy(xal_t9c_has_letter_p(low, 0))))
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

# Registers one struct field's generated accessor and `-with-` updater names.
# local
def xal_t9c_put_field(sn: Any, fn: Any, acc: dict[str, bool]) -> dict[str, bool]:
    return map_put(map_put(acc, string_downcase(str(xal_struct_op_sym_get(sn, fn))), True), string_downcase(str(xal_struct_op_sym_set(sn, fn))), True)

# Registers every symbol of an `export` list so a module export cannot be captured after an unqualified import.
# local
def xal_t9c_put_syms(xs: Any, acc: dict[str, bool]) -> dict[str, bool]:
    if (not pairp(xs)):
        return acc
    elif (symbolp(head(xs)) and (not (head(xs) is None)) and (not al_eq(head(xs), True))):
        return xal_t9c_put_syms(tail(xs), map_put(acc, string_downcase(str(head(xs))), True))
    else:
        return xal_t9c_put_syms(tail(xs), acc)

# Collects a struct's field operator names in both the flat and parenthesized field-list spellings; a field
# entry this pass cannot read fails the program closed rather than leaving a capturable free name.
# local
def xal_t9c_struct_ops(sn: Any, flds: Any, acc: dict[str, bool]) -> XalRespair:
    if (flds is None):
        return cons(True, acc)
    elif (not pairp(flds)):
        return cons(None, "Trait error: unreadable struct field list; a trait method could capture its operators")
    else:
        fd = head(flds)
        if (symbolp(fd) and (not (fd is None)) and (not al_eq(fd, True))):
            return xal_t9c_struct_ops(sn, tail(flds), xal_t9c_put_field(sn, fd, acc))
        elif (pairp(fd) and symbolp(head(fd)) and (not (head(fd) is None))):
            return xal_t9c_struct_ops(sn, tail(flds), xal_t9c_put_field(sn, head(fd), acc))
        elif (pairp(fd) and pairp(head(fd))):
            return xal_let_ok((inner(xal_t9c_struct_ops(sn, fd, acc)))(), xal_t9c_struct_ops(sn, tail(flds), inner))
        else:
            return cons(None, "Trait error: unreadable struct field; a trait method could capture its operators")

# Collects a `data` declaration's variant constructor names, bare nullary variants included, with each variant's
# generated `<variant>-p` predicate (as the native verifier's `xan-t9c-sop-var` does); an unreadable variant fails the
# program closed.
# local
def xal_t9c_data_ops(vs: Any, acc: dict[str, bool]) -> XalRespair:
    if (vs is None):
        return cons(True, acc)
    elif (not pairp(vs)):
        return cons(
            None,
            "Trait error: unreadable data variant list; a trait method could capture its constructors"
        )
    else:
        v = head(vs)
        if (symbolp(v) and (not (v is None)) and (not al_eq(v, True))):
            vlow = string_downcase(str(v))
            return xal_t9c_data_ops(tail(vs), map_put(map_put(acc, vlow, True), (vlow + "-p"), True))
        elif (pairp(v) and symbolp(head(v)) and (not (head(v) is None))):
            vlow = string_downcase(str(head(v)))
            return xal_let_ok(
                (a(xal_t9c_var_field_ops(vlow, tail(v), map_put(map_put(acc, vlow, True), (vlow + "-p"), True))))(),
                xal_t9c_data_ops(tail(vs), a)
            )
        else:
            return cons(None, "Trait error: unreadable data variant; a trait method could capture its constructors")

# Registers the accessor names one data variant's fields generate, so no trait method can capture one.
# local
def xal_t9c_var_field_ops(vlow: str, fs: Any, acc: dict[str, bool]) -> XalRespair:
    if (fs is None):
        return cons(True, acc)
    elif (not pairp(fs)):
        return cons(
            None,
            "Trait error: unreadable data variant field list; a trait method could capture its accessors"
        )
    elif (pairp(head(fs)) and pairp(head(head(fs)))):
        return xal_let_ok(
            (inner(xal_t9c_var_field_ops(vlow, head(fs), acc)))(),
            xal_t9c_var_field_ops(vlow, tail(fs), inner)
        )
    elif (pairp(head(fs)) and symbolp(head(head(fs))) and (not (head(head(fs)) is None))):
        return xal_t9c_var_field_ops(vlow, tail(fs), map_put(acc, (vlow + "-" + string_downcase(str(head(head(fs))))), True))
    elif (symbolp(head(fs)) and (not (head(fs) is None)) and (not al_eq(head(fs), True))):
        return xal_t9c_var_field_ops(vlow, tail(fs), map_put(acc, (vlow + "-" + string_downcase(str(head(fs)))), True))
    else:
        return cons(None, "Trait error: unreadable data variant field; a trait method could capture its accessors")

# Collects every call head a program's declarations introduce, generated struct and data operators, FFI
# bindings, export lists and module bodies included (an unqualified import lands those at top level), so no
# trait method or constrained generic can capture one of them.
# local
def xal_t9c_decl_names(forms: Any, acc: dict[str, bool]) -> XalRespair:
    if (not pairp(forms)):
        return cons(True, acc)
    else:
        f = head(forms)
        hn = xal_t9c_head(f)
        hdr = (head(tail(f)) if (pairp(f) and pairp(tail(f))) else None)
        nm = (hdr if (symbolp(hdr) and (not (hdr is None)) and (not al_eq(hdr, True))) else (head(hdr) if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))) else None))
        acc1 = (acc if (nm is None) else map_put(acc, string_downcase(str(nm)), True))
        if (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
            if (nm is None):
                return cons(None, "Trait error: unreadable struct declaration; a trait method could capture its operators")
            else:
                return xal_let_ok(
                    (a(xal_t9c_struct_ops(nm, tail(tail(f)), map_put(map_put(acc1, string_downcase(str(xal_struct_op_sym_make(nm))), True), string_downcase(str(xal_struct_op_sym_pred(nm))), True))))(),
                    xal_t9c_decl_names(tail(forms), a)
                )
        elif al_equal(hn, "data"):
            if (nm is None):
                return cons(
                    None,
                    "Trait error: unreadable data declaration; a trait method could capture its constructors"
                )
            else:
                return xal_let_ok(
                    (a(xal_t9c_data_ops(tail(tail(f)), map_put(acc1, string_downcase(str(xal_struct_op_sym_pred(nm))), True))))(),
                    xal_t9c_decl_names(tail(forms), a)
                )
        elif al_equal(hn, "module"):
            return xal_let_ok((a(xal_t9c_decl_names(tail(tail(f)), acc1)))(), xal_t9c_decl_names(tail(forms), a))
        elif al_equal(hn, "export"):
            return xal_t9c_decl_names(tail(forms), xal_t9c_put_syms(tail(f), acc))
        elif (al_equal(hn, "type") or
            al_equal(hn, "extern-c") or
            al_equal(hn, "export-c") or
            al_equal(hn, "defvar")):
            return xal_t9c_decl_names(tail(forms), acc1)
        elif ((al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")) and
            (xal_t9c_kind(f) is None)):
            return xal_t9c_decl_names(tail(forms), acc1)
        else:
            return xal_t9c_decl_names(tail(forms), acc)

# True when at least one typed parameter of a trait method carries the trait's type variable.
# local
def xal_t9c_params_have_tv_p(ps: Any, tvlow: str) -> bool:
    if (not pairp(ps)):
        return None
    elif al_truthy((
        lambda ty:
            (symbolp(ty) and (al_bool((not (ty is None))) and al_equal(string_downcase(str(ty)), tvlow)))
    )(nth(1, head(ps)))):
        return True
    else:
        return xal_t9c_params_have_tv_p(tail(ps), tvlow)

# True when a lowercased name is a module-qualified `mod/base` produced by the flattener: exactly one `/`,
# with a non-empty module prefix and a non-empty base component.
# local
def xal_t9c_qual_name_p(low: str) -> bool:
    sl = xal_last_slash_loop(low, 0, -1)
    return (
        al_bool((sl > 0)) and
        (
            al_bool((al_wrap((sl + 1)) < al_len(low))) and
            al_bool(al_num_eq(sl, xal_t9c_first_slash(low, 0)))
        )
    )

# Index of the first `/` byte of a name, or -1 when it has none.
# local
def xal_t9c_first_slash(s: str, i: int) -> int:
    if (i >= al_len(s)):
        return -1
    elif al_num_eq(al_at(s, i), 47):
        return i
    else:
        return xal_t9c_first_slash(s, al_wrap((i + 1)))

# The unqualified base component of a flattened `mod/name`, the spelling the compiler's naming contract
# uses for the METHOD component of an `__xat_impl_...` helper.
# local
def xal_t9c_base_name(low: str) -> str:
    sl = xal_last_slash_loop(low, 0, -1)
    if (sl < 0):
        return low
    else:
        return al_sub(low, al_wrap((sl + 1)), al_len(low))

# Tests whether a symbol carries a `/`, the marker of a module-qualified name.
# local
def xal_t9c_slash_sym_p(s: Any) -> bool:
    return (
        symbolp(s) and
        (
            al_bool((not (s is None))) and
            (
                al_bool((not al_eq(s, True))) and
                al_bool((xal_last_slash_loop(string_downcase(str(s)), 0, -1) >= 0))
            )
        )
    )

# Rejects a hand-written `/` in a trait or trait-method declaration name before module flattening: only the
# flattener may introduce the qualified `m/ord` spelling, so `(trait (Ord/x a) ...)` stays rejected.
# local
def xal_t9c_precheck_trait_body(xs: Any) -> XalRespair:
    if (not pairp(xs)):
        return cons(True, None)
    elif al_truthy(xal_mod_super_kw_p(head(xs))):
        if pairp(tail(xs)):
            return xal_t9c_precheck_trait_body(tail(tail(xs)))
        else:
            return cons(True, None)
    elif (pairp(head(xs)) and
        al_truthy(xal_proper_list_p(head(xs))) and
        pairp(tail(head(xs))) and
        symbolp(head(head(xs))) and
        (not (head(head(xs)) is None))):
        m = head(xs)
        h = string_downcase(str(head(m)))
        nm = ((head(head(tail(m))) if pairp(head(tail(m))) else head(tail(m))) if (al_equal(h, "def") or al_equal(h, "defun")) else (head(tail(m)) if al_equal(h, ":type") else head(m)))
        if al_truthy(xal_t9c_slash_sym_p(nm)):
            return cons(None, ("Trait error: invalid trait method name " + str(nm)))
        else:
            return xal_t9c_precheck_trait_body(tail(xs))
    else:
        return xal_t9c_precheck_trait_body(tail(xs))

# Pre-flattening scan of one form (recursing into module bodies) for hand-written qualified trait names.
# local
def xal_t9c_precheck_form(f: Any) -> XalRespair:
    hn = xal_t9c_head(f)
    if al_equal(hn, "module"):
        if al_truthy(xal_proper_list_p(f)):
            return xal_t9c_precheck_list(tail(tail(f)))
        else:
            return cons(True, None)
    elif al_equal(hn, "trait"):
        hdr = (head(tail(f)) if (al_truthy(xal_proper_list_p(f)) and pairp(tail(f))) else None)
        if al_truthy(xal_t9c_slash_sym_p((head(hdr) if pairp(hdr) else hdr))):
            return cons(None, ("Trait error: invalid trait name " + str((head(hdr) if pairp(hdr) else hdr))))
        elif al_truthy(xal_proper_list_p(f)):
            return xal_t9c_precheck_trait_body(tail(tail(f)))
        else:
            return cons(True, None)
    else:
        return cons(True, None)

# Threads the pre-flattening trait-name scan across a list of forms.
# local
def xal_t9c_precheck_list(forms: Any) -> XalRespair:
    if (not pairp(forms)):
        return cons(True, None)
    else:
        return xal_let_ok(r(xal_t9c_precheck_form(head(forms)))(), xal_t9c_precheck_list(tail(forms)))

# Wave-T11 entry point: refuses hand-written module-qualified trait and trait-method declaration names
# before `xal-expand-modules` introduces the flattener's own `m/ord` and `m/cmp` spellings.
def xal_t9c_precheck_raw(forms: Any) -> XalRespair:
    return xal_t9c_precheck_list(forms)

# Validates one bodyless trait method spec and records its name, parameters, return type, contracts and an
# empty default body.
# local
def xal_t9c_parse_method(m: Any, tname: str, tvlow: str, decls: dict[str, bool]) -> XalRespair:
    if (not (pairp(m) and al_truthy(xal_proper_list_p(m)) and (xal_proper_list_len(m) >= 4))):
        return cons(None, ("Trait error: malformed method spec in trait " + str(tname)))
    elif (not (symbolp(head(m)) and (not (head(m) is None)) and (not al_eq(head(m), True)))):
        return cons(None, ("Trait error: a method name in trait " + str(tname) + " must be a symbol"))
    elif al_truthy(xal_t9c_reserved_name_p(head(m))):
        return cons(
            None,
            ("Trait error: reserved name: method " + str(head(m)) + " of trait " + str(tname) + " shadows a builtin, special form, declaration keyword or type name")
        )
    elif (string_downcase(str(head(m))) in decls):
        return cons(
            None,
            ("Trait error: reserved name: method " + str(head(m)) + " of trait " + str(tname) + " collides with a declaration or generated operator of this program")
        )
    elif (not al_eq(nth(2, m), sym("->"))):
        return cons(
            None,
            ("Trait error: method " + str(head(m)) + " of trait " + str(tname) + " needs an explicit -> return type")
        )
    elif al_truthy(xal_t9c_has_bang(m)):
        return cons(
            None,
            ("Trait error: method " + str(head(m)) + " of trait " + str(tname) + " may not carry an effect tag")
        )
    else:
        what = ("method " + str(head(m)) + " of trait " + str(tname))
        cs = tail(tail(tail(tail(m))))
        return xal_let_ok(
            (ps(xal_t9c_parse_params(head(tail(m)), what, {}, None)))(_c(xal_t9c_only_contracts(cs, what))),
            (
                cons(None, ("Trait error: " + what + " has no receiver parameter of type " + tvlow))
                if (not al_truthy(xal_t9c_params_have_tv_p(ps, tvlow)))
                else cons(True, [head(m), ps, nth(3, m), cs, None])
            )
        )

# Validates a trait DEFAULT method `(def m ((x a) ...) -> R contracts... body...)`: an impl that omits the
# method inherits this body, instantiated and verified at the impl's concrete type.
# local
def xal_t9c_parse_default_method(d: Any, tname: str, tvlow: str, decls: dict[str, bool]) -> XalRespair:
    if (not (pairp(d) and al_truthy(xal_proper_list_p(d)) and (xal_proper_list_len(d) >= 5))):
        return cons(None, ("Trait error: malformed default method in trait " + str(tname)))
    elif (not (symbolp(head(tail(d))) and (not (head(tail(d)) is None)) and (not al_eq(head(tail(d)), True)))):
        return cons(
            None,
            ("Trait error: a default method of trait " + str(tname) + " needs a plain symbol name (no type parameters)")
        )
    elif al_truthy(xal_t9c_has_bang(d)):
        return cons(
            None,
            ("Trait error: default method " + str(head(tail(d))) + " of trait " + str(tname) + " may not carry an effect tag")
        )
    else:
        nm = head(tail(d))
        rest = tail(tail(tail(tail(tail(d)))))
        sp = xal_t9c_split_contracts(rest, None)
        cs = head(sp)
        body = tail(sp)
        hdr = cons(nm, cons(nth(2, d), cons(sym("->"), cons(nth(4, d), cs))))
        if (not al_eq(nth(3, d), sym("->"))):
            return cons(
                None,
                ("Trait error: default method " + str(nm) + " of trait " + str(tname) + " needs an explicit -> return type")
            )
        elif (body is None):
            return cons(None, ("Trait error: default method " + str(nm) + " of trait " + str(tname) + " has no body"))
        else:
            return xal_let_ok(
                (mr(xal_t9c_parse_method(hdr, tname, tvlow, decls)))(),
                cons(True, [al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), al_at(mr, 3), body])
            )

# Collects a trait's method specs and default methods, enforcing name uniqueness inside the trait and across
# every declared trait.
# local
def xal_t9c_parse_methods(ms: Any, tname: str, tvlow: str, owners: dict[str, str], decls: dict[str, bool], acc: list[Any]) -> XalRespair:
    if (ms is None):
        return cons(True, cons(reverse(acc), owners))
    elif (not pairp(ms)):
        return cons(None, ("Trait error: malformed method list in trait " + str(tname)))
    else:
        return xal_let_ok(
            (mr(
                (
                    xal_t9c_parse_default_method(head(ms), tname, tvlow, decls)
                    if al_truthy(xal_t9c_dflt_method_p(head(ms)))
                    else xal_t9c_parse_method(head(ms), tname, tvlow, decls)
                )
            ))(),
            (
                lambda low:
                    (
                        cons(None, ("Trait error: duplicate trait method name " + low))
                        if (low in owners)
                        else xal_t9c_parse_methods(tail(ms), tname, tvlow, map_put(owners, low, string_downcase(str(tname))), decls, cons(mr, acc))
                    )
            )(string_downcase(str(al_at(mr, 0))))
        )

# Recognizes a trait body element written as a full `(def ...)`, which declares a DEFAULT method.
# local
def xal_t9c_dflt_method_p(m: Any) -> bool:
    h = xal_t9c_head(m)
    return (al_equal(h, "def") or al_equal(h, "defun"))

# Splits an optional leading `:super <supertraits>` option off a trait body, returning the lowercased
# supertrait names and the remaining method list.
# local
def xal_t9c_split_super(xs: Any, tname: str, tvlow: str) -> XalRespair:
    if (not (pairp(xs) and al_truthy(xal_mod_super_kw_p(head(xs))))):
        return cons(True, cons(None, xs))
    elif (not pairp(tail(xs))):
        return cons(None, ("Trait error: :super of trait " + str(tname) + " needs a supertrait list"))
    else:
        return xal_let_ok(
            (_a(xal_t9c_super_args_ok_p(head(tail(xs)), tname, tvlow)))(ss(xal_t9c_super_names(head(tail(xs)), tname, None))),
            cons(True, cons(ss, tail(tail(xs))))
        )

# A supertrait must be applied to the trait's OWN type variable: `:super (Eq a)` on `(trait (Ord a) ...)`,
# never `(Eq i64)` or `(Eq b)`, which would name an unrelated instance.
# local
def xal_t9c_super_args_ok_p(ss: Any, tname: str, tvlow: str) -> XalRespair:
    if (not pairp(ss)):
        return cons(True, None)
    elif (symbolp(head(ss)) and (not (head(ss) is None)) and (not al_eq(head(ss), True))):
        if (al_num_eq(xal_proper_list_len(ss), 2) and
            symbolp(nth(1, ss)) and
            al_equal(string_downcase(str(nth(1, ss))), tvlow)):
            return cons(True, None)
        else:
            return cons(
                None,
                ("Trait error: supertrait " + format_sexp(ss) + " of trait " + str(tname) + " must be applied to the trait type parameter " + tvlow)
            )
    else:
        return xal_t9c_super_args_list_ok_p(ss, tname, tvlow)

# Checks every element of a `:super ((Eq a) (Show a))` list.
# local
def xal_t9c_super_args_list_ok_p(ss: Any, tname: str, tvlow: str) -> XalRespair:
    if (not pairp(ss)):
        return cons(True, None)
    else:
        return xal_let_ok(
            (_r(xal_t9c_super_args_ok_p(head(ss), tname, tvlow)))(),
            xal_t9c_super_args_list_ok_p(tail(ss), tname, tvlow)
        )

# Reads one `:super` argument, accepting a single `(Eq a)` application or a list of them, and returning the
# lowercased supertrait names.
# local
def xal_t9c_super_names(ss: Any, tname: str, acc: list[str]) -> XalRespair:
    if (pairp(ss) and
        al_truthy(xal_proper_list_p(ss)) and
        symbolp(head(ss)) and
        (not (head(ss) is None)) and
        (not al_eq(head(ss), True))):
        return cons(True, [string_downcase(str(head(ss)))])
    elif (ss is None):
        return cons(None, ("Trait error: empty :super list on trait " + str(tname)))
    elif pairp(ss):
        return xal_t9c_super_names_loop(ss, tname, None)
    elif (symbolp(ss) and (not (ss is None))):
        return cons(True, [string_downcase(str(ss))])
    else:
        return cons(None, ("Trait error: malformed :super list on trait " + str(tname)))

# Reads every element of a `:super ((Eq a) (Show a))` list.
# local
def xal_t9c_super_names_loop(ss: Any, tname: str, acc: list[str]) -> XalRespair:
    if (ss is None):
        return cons(True, reverse(acc))
    elif (not pairp(ss)):
        return cons(None, ("Trait error: malformed :super list on trait " + str(tname)))
    else:
        s = head(ss)
        if (pairp(s) and al_truthy(xal_proper_list_p(s)) and symbolp(head(s)) and (not (head(s) is None))):
            return xal_t9c_super_names_loop(tail(ss), tname, cons(string_downcase(str(head(s))), acc))
        elif (symbolp(s) and (not (s is None)) and (not al_eq(s, True))):
            return xal_t9c_super_names_loop(tail(ss), tname, cons(string_downcase(str(s)), acc))
        else:
            return cons(None, ("Trait error: malformed supertrait in :super of trait " + str(tname)))

# Validates a `(trait (Name tyvar) [:super ...] spec ...)` declaration and returns its record with the updated owner map.
# local
def xal_t9c_parse_trait(f: Any, owners: dict[str, str], decls: dict[str, bool]) -> XalRespair:
    hdr = (head(tail(f)) if (al_truthy(xal_proper_list_p(f)) and pairp(tail(f))) else None)
    if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 3))):
        return cons(None, "Trait error: a trait needs a (TraitName tyvar) header and at least one method spec")
    elif (not (pairp(hdr) and
        al_truthy(xal_proper_list_p(hdr)) and
        al_num_eq(xal_proper_list_len(hdr), 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        (not al_eq(head(hdr), True)))):
        return cons(None, "Trait error: malformed trait header, expected (TraitName tyvar)")
    elif (al_truthy(xal_decl_reserved_type_name_p(head(hdr))) or
        (al_truthy(xal_known_type_sym_p(head(hdr))) and (not al_truthy(xal_num_type_p(head(hdr))))) or
        al_truthy((
            lambda low:
                (
                    al_bool((xal_last_slash_loop(low, 0, -1) >= 0)) and
                    al_bool((not al_truthy(xal_t9c_qual_name_p(low))))
                )
        )(string_downcase(str(head(hdr)))))):
        return cons(None, ("Trait error: invalid trait name " + str(head(hdr))))
    elif (not al_truthy(xal_tparam_sym_valid_p(head(tail(hdr))))):
        return cons(None, ("Trait error: invalid trait type parameter " + str(head(tail(hdr)))))
    else:
        return xal_let_ok(
            (sr(xal_t9c_split_super(tail(tail(f)), head(hdr), string_downcase(str(head(tail(hdr)))))))(),
            (
                cons(None, ("Trait error: trait " + str(head(hdr)) + " declares no method"))
                if (tail(sr) is None)
                else xal_let_ok(
                    (mr(xal_t9c_parse_methods(tail(sr), head(hdr), string_downcase(str(head(tail(hdr)))), owners, decls, None)))(),
                    cons(True, cons([head(hdr), head(tail(hdr)), head(mr), head(sr)], tail(mr)))
                )
            )
        )

# First T9C pass: builds the trait table and the global method-to-trait owner map.
# local
def xal_t9c_collect_traits(forms: Any, traits: dict[str, Any], owners: dict[str, str], decls: dict[str, bool]) -> XalRespair:
    if (not pairp(forms)):
        return cons(True, cons(traits, owners))
    elif al_eq(xal_t9c_kind(head(forms)), sym("trait")):
        return xal_let_ok(
            (tr(xal_t9c_parse_trait(head(forms), owners, decls)))(),
            (
                lambda low:
                    (
                        cons(None, ("Trait error: duplicate trait declaration " + low))
                        if (low in traits)
                        else xal_t9c_collect_traits(tail(forms), map_put(traits, low, head(tr)), tail(tr), decls)
                    )
            )(string_downcase(str(al_at(head(tr), 0))))
        )
    else:
        return xal_t9c_collect_traits(tail(forms), traits, owners, decls)

# Finds a trait method record by its lowercased name.
# local
def xal_t9c_find_method(ms: list[Any], low: str) -> Any:
    if (ms is None):
        return None
    elif al_equal(string_downcase(str(al_at(head(ms), 0))), low):
        return head(ms)
    else:
        return xal_t9c_find_method(tail(ms), low)

# Reports the first trait method an impl failed to define, so a partial impl can never reach the kernel.
# local
def xal_t9c_missing_method(ms: list[Any], got: dict[str, bool]) -> str | None:
    if (ms is None):
        return None
    elif (string_downcase(str(al_at(head(ms), 0))) in got):
        return xal_t9c_missing_method(tail(ms), got)
    else:
        return string_downcase(str(al_at(head(ms), 0)))

# Splits an impl member def into its name, parameters, return type, own contracts and body forms.
# local
def xal_t9c_parse_member(d: Any, what: str) -> XalRespair:
    if (not al_equal(xal_t9c_head(d), "def")):
        return cons(None, ("Trait error: every member of " + what + " must be a `def` form"))
    elif (not (al_truthy(xal_proper_list_p(d)) and (xal_proper_list_len(d) >= 5))):
        return cons(None, ("Trait error: malformed member def in " + what))
    elif (not (symbolp(head(tail(d))) and (not (head(tail(d)) is None)) and (not al_eq(head(tail(d)), True)))):
        return cons(None, ("Trait error: a member of " + what + " must have a plain method name"))
    elif (not al_eq(nth(3, d), sym("->"))):
        return cons(
            None,
            ("Trait error: member " + str(head(tail(d))) + " of " + what + " needs an explicit -> return type")
        )
    elif al_truthy(xal_t9c_has_bang(d)):
        return cons(
            None,
            ("Trait error: member " + str(head(tail(d))) + " of " + what + " may not carry an effect tag")
        )
    else:
        rest = tail(tail(tail(tail(tail(d)))))
        sp = xal_t9c_split_contracts(rest, None)
        if (not pairp(tail(sp))):
            return cons(None, ("Trait error: member " + str(head(tail(d))) + " of " + what + " has no body"))
        else:
            return xal_let_ok(
                (ps(xal_t9c_parse_params(nth(2, d), ("member " + str(head(tail(d))) + " of " + what), {}, None)))(),
                cons(True, [head(tail(d)), ps, nth(4, d), head(sp), tail(sp)])
            )

# Builds the positional rename carrying a trait method's parameter names onto one impl's parameter names,
# keeping parameter renaming separate from type-variable substitution so value binders never become type names.
# local
def xal_t9c_contract_sub(tps: Any, ips: Any, sub: dict[str, Any]) -> dict[str, Any]:
    if ((not pairp(tps)) or (not pairp(ips))):
        return sub
    else:
        return xal_t9c_contract_sub(tail(tps), tail(ips), map_put(sub, string_downcase(str(head(head(tps)))), head(head(ips))))

# Collects the lowercase target names of a parameter rename map so inner binders colliding with them can be
# alpha-renamed away instead of capturing free occurrences of the renamed trait parameters.
# local
def xal_t9c_contract_targets(ips: Any, acc: dict[str, bool]) -> dict[str, bool]:
    if (not pairp(ips)):
        return acc
    else:
        return xal_t9c_contract_targets(tail(ips), map_put(acc, string_downcase(str(head(head(ips)))), True))

# Alpha-renames one local binder `(name [ty])` or `name` if it collides with `targets`, otherwise drops it from
# `psub` when it shadows a renamed trait parameter, and substitutes any type annotation with `tsub` only.
# local
def xal_t9c_sc_binder(bv: Any, psub: dict[str, Any], tsub: dict[str, Any], targets: dict[str, bool], seq: int) -> list[Any]:
    typed = (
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
    )
    nm = (head(bv) if al_truthy(typed) else (bv if (symbolp(bv) and (not (bv is None))) else None))
    if (nm is None):
        return [bv, psub, targets, seq]
    else:
        low = string_downcase(str(nm))
        nt = (xal_t9c_subst(nth(1, bv), tsub) if al_truthy(typed) else None)
        if (low in targets):
            fresh = string_to_symbol(("__xat_cv_" + str(seq)))
            nbv = ([fresh, nt] if al_truthy(typed) else fresh)
            return [
                nbv,
                map_put(psub, low, fresh),
                map_put(targets, string_downcase(str(fresh)), True),
                al_wrap((seq + 1))
            ]
        else:
            nbv = ([nm, nt] if al_truthy(typed) else nm)
            return [nbv, (map_del(psub, low) if (low in psub) else psub), targets, seq]

# Alpha-renames a list of parameter/bind binders for capture-avoiding contract substitution.
# local
def xal_t9c_sc_binders(ps: Any, psub: dict[str, Any], tsub: dict[str, Any], targets: dict[str, bool], seq: int, acc: list[Any]) -> list[Any]:
    if (not pairp(ps)):
        return [xal_rev_append(acc, ps), psub, targets, seq]
    else:
        r = xal_t9c_sc_binder(head(ps), psub, tsub, targets, seq)
        return xal_t9c_sc_binders(tail(ps), al_at(r, 1), tsub, al_at(r, 2), al_at(r, 3), cons(al_at(r, 0), acc))

# Alpha-renames variables bound inside a `match` pattern while leaving constructor heads and literals untouched.
# local
def xal_t9c_sc_pat(pat: Any, psub: dict[str, Any], targets: dict[str, bool], seq: int) -> list[Any]:
    if (symbolp(pat) and
        (not (pat is None)) and
        (not al_eq(pat, True)) and
        (not al_equal(str(pat), "_"))):
        low = string_downcase(str(pat))
        if (low in targets):
            fresh = string_to_symbol(("__xat_cv_" + str(seq)))
            return [
                fresh,
                map_put(psub, low, fresh),
                map_put(targets, string_downcase(str(fresh)), True),
                al_wrap((seq + 1))
            ]
        else:
            return [pat, (map_del(psub, low) if (low in psub) else psub), targets, seq]
    elif (pairp(pat) and al_truthy(xal_proper_list_p(pat))):
        if (symbolp(head(pat)) and
            (not (head(pat) is None)) and
            (al_eq(head(pat), sym("quote")) or al_eq(head(pat), sym("quasiquote")))):
            return [pat, psub, targets, seq]
        else:
            r = xal_t9c_sc_pat_list(tail(pat), psub, targets, seq, None)
            return [cons(head(pat), al_at(r, 0)), al_at(r, 1), al_at(r, 2), al_at(r, 3)]
    else:
        return [pat, psub, targets, seq]

# Alpha-renames each subpattern of a constructor pattern in order.
# local
def xal_t9c_sc_pat_list(ps: Any, psub: dict[str, Any], targets: dict[str, bool], seq: int, acc: list[Any]) -> list[Any]:
    if (not pairp(ps)):
        return [xal_rev_append(acc, ps), psub, targets, seq]
    else:
        r = xal_t9c_sc_pat(head(ps), psub, targets, seq)
        return xal_t9c_sc_pat_list(tail(ps), al_at(r, 1), al_at(r, 2), al_at(r, 3), cons(al_at(r, 0), acc))

# Capture-avoidingly substitutes a list of contract expressions, threading the fresh-binder counter.
# local
def xal_t9c_sc_list(xs: Any, psub: dict[str, Any], tsub: dict[str, Any], targets: dict[str, bool], seq: int, acc: list[Any]) -> tuple[Any, int]:
    if (xs is None):
        return cons(reverse(acc), seq)
    elif (not pairp(xs)):
        return cons(xal_rev_append(acc, xs), seq)
    else:
        r = xal_t9c_subst_contract(head(xs), psub, tsub, targets, seq)
        return xal_t9c_sc_list(tail(xs), psub, tsub, targets, tail(r), cons(head(r), acc))

# Capture-avoidingly substitutes `let`/`let*`/`par-let` bindings in a trait contract.
# local
def xal_t9c_sc_binds(bs: Any, ipsub: dict[str, Any], cpsub: dict[str, Any], tsub: dict[str, Any], targets: dict[str, bool], seq: bool, cnt: int, acc: list[Any]) -> list[Any]:
    if (not pairp(bs)):
        return [xal_rev_append(acc, bs), cpsub, targets, cnt]
    elif (not (pairp(head(bs)) and
        al_truthy(xal_proper_list_p(head(bs))) and
        al_num_eq(xal_proper_list_len(head(bs)), 2))):
        return xal_t9c_sc_binds(tail(bs), ipsub, cpsub, tsub, targets, seq, cnt, cons(head(bs), acc))
    else:
        b = head(bs)
        ir = xal_t9c_subst_contract(nth(1, b), ipsub, tsub, targets, cnt)
        br = xal_t9c_sc_binder(head(b), cpsub, tsub, targets, tail(ir))
        return xal_t9c_sc_binds(tail(bs), (al_at(br, 1) if al_truthy(seq) else ipsub), al_at(br, 1), tsub, al_at(br, 2), seq, al_at(br, 3), cons([al_at(br, 0), head(ir)], acc))

# Capture-avoidingly substitutes `match` clauses in a trait contract.
# local
def xal_t9c_sc_match_cls(cls: Any, psub: dict[str, Any], tsub: dict[str, Any], targets: dict[str, bool], seq: int, acc: list[Any]) -> tuple[Any, int]:
    if (cls is None):
        return cons(reverse(acc), seq)
    elif (not pairp(cls)):
        return cons(xal_rev_append(acc, cls), seq)
    else:
        sp = xal_split_match_clause(head(cls))
        if (al_at(sp, 0) is None):
            return xal_t9c_sc_match_cls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc))
        else:
            pr = xal_t9c_sc_pat(al_at(sp, 1), psub, targets, seq)
            gr = (
                xal_t9c_subst_contract(al_at(sp, 3), al_at(pr, 1), tsub, al_at(pr, 2), al_at(pr, 3))
                if al_truthy(al_at(sp, 2))
                else cons(None, al_at(pr, 3))
            )
            br = xal_t9c_sc_list(al_at(sp, 4), al_at(pr, 1), tsub, al_at(pr, 2), tail(gr), None)
            cl2 = (
                cons(al_at(pr, 0), cons(head(tail(head(cls))), cons(head(gr), head(br))))
                if al_truthy(al_at(sp, 2))
                else cons(al_at(pr, 0), head(br))
            )
            return xal_t9c_sc_match_cls(tail(cls), psub, tsub, targets, tail(br), cons(cl2, acc))

# Capture-avoidingly substitutes `case` clause bodies in a trait contract without touching literal datum keys.
# local
def xal_t9c_sc_case_cls(cls: Any, psub: dict[str, Any], tsub: dict[str, Any], targets: dict[str, bool], seq: int, acc: list[Any]) -> tuple[Any, int]:
    if (cls is None):
        return cons(reverse(acc), seq)
    elif (not pairp(cls)):
        return cons(xal_rev_append(acc, cls), seq)
    elif (not (pairp(head(cls)) and al_truthy(xal_proper_list_p(head(cls))))):
        return xal_t9c_sc_case_cls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc))
    else:
        br = xal_t9c_sc_list(tail(head(cls)), psub, tsub, targets, seq, None)
        return xal_t9c_sc_case_cls(tail(cls), psub, tsub, targets, tail(br), cons(cons(head(head(cls)), head(br)), acc))

# Capture-avoidingly substitutes `cond` clauses in a trait contract.
# local
def xal_t9c_sc_cond_cls(cls: Any, psub: dict[str, Any], tsub: dict[str, Any], targets: dict[str, bool], seq: int, acc: list[Any]) -> tuple[Any, int]:
    if (cls is None):
        return cons(reverse(acc), seq)
    elif (not pairp(cls)):
        return cons(xal_rev_append(acc, cls), seq)
    elif (not (pairp(head(cls)) and al_truthy(xal_proper_list_p(head(cls))))):
        return xal_t9c_sc_cond_cls(tail(cls), psub, tsub, targets, seq, cons(head(cls), acc))
    else:
        br = xal_t9c_sc_list(head(cls), psub, tsub, targets, seq, None)
        return xal_t9c_sc_cond_cls(tail(cls), psub, tsub, targets, tail(br), cons(head(br), acc))

# Capture-avoiding, scope-aware substitution for trait contracts: renames free trait parameters via `psub`
# (alpha-renaming any colliding local binder), substitutes type annotations via `tsub` only, and preserves quotes.
# local
def xal_t9c_subst_contract(e: Any, psub: dict[str, Any], tsub: dict[str, Any], targets: dict[str, bool], seq: int) -> tuple[Any, int]:
    if (symbolp(e) and (not (e is None))):
        low = string_downcase(str(e))
        return cons((psub.get(low) if (low in psub) else e), seq)
    elif (not pairp(e)):
        return cons(e, seq)
    elif (not al_truthy(xal_proper_list_p(e))):
        return cons(e, seq)
    elif (al_eq(head(e), sym("quote")) or
        al_eq(head(e), sym("quasiquote")) or
        al_eq(head(e), sym("__xa_vec_lit"))):
        return cons(e, seq)
    else:
        hn = xal_t9c_head(e)
        if ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(tail(e))):
            br = xal_t9c_sc_binds(head(tail(e)), psub, psub, tsub, targets, al_equal(hn, "let*"), seq, None)
            bod = xal_t9c_sc_list(tail(tail(e)), al_at(br, 1), tsub, al_at(br, 2), al_at(br, 3), None)
            return cons(cons(head(e), cons(al_at(br, 0), head(bod))), tail(bod))
        elif (al_equal(hn, "lambda") and pairp(tail(e))):
            pr = xal_t9c_sc_binders(head(tail(e)), psub, tsub, targets, seq, None)
            rest = tail(tail(e))
            hasr = (pairp(rest) and (al_eq(head(rest), sym("->")) and pairp(tail(rest))))
            pre = ([sym("->"), xal_t9c_subst(nth(1, rest), tsub)] if al_truthy(hasr) else None)
            bod = xal_t9c_sc_list((tail(tail(rest)) if al_truthy(hasr) else rest), al_at(pr, 1), tsub, al_at(pr, 2), al_at(pr, 3), None)
            return cons(cons(head(e), cons(al_at(pr, 0), xal_append_fast(pre, head(bod)))), tail(bod))
        elif ((al_equal(hn, "bind") or al_equal(hn, "mv-let")) and pairp(tail(e)) and pairp(tail(tail(e)))):
            prod = xal_t9c_subst_contract(nth(2, e), psub, tsub, targets, seq)
            pr = xal_t9c_sc_binders(head(tail(e)), psub, tsub, targets, tail(prod), None)
            bod = xal_t9c_sc_list(tail(tail(tail(e))), al_at(pr, 1), tsub, al_at(pr, 2), al_at(pr, 3), None)
            return cons(cons(head(e), cons(al_at(pr, 0), cons(head(prod), head(bod)))), tail(bod))
        elif (al_equal(hn, "match") and pairp(tail(e))):
            sr = xal_t9c_subst_contract(head(tail(e)), psub, tsub, targets, seq)
            cr = xal_t9c_sc_match_cls(tail(tail(e)), psub, tsub, targets, tail(sr), None)
            return cons(cons(head(e), cons(head(sr), head(cr))), tail(cr))
        elif (al_equal(hn, "case") and pairp(tail(e))):
            sr = xal_t9c_subst_contract(head(tail(e)), psub, tsub, targets, seq)
            cr = xal_t9c_sc_case_cls(tail(tail(e)), psub, tsub, targets, tail(sr), None)
            return cons(cons(head(e), cons(head(sr), head(cr))), tail(cr))
        elif al_equal(hn, "cond"):
            cr = xal_t9c_sc_cond_cls(tail(e), psub, tsub, targets, seq, None)
            return cons(cons(head(e), head(cr)), tail(cr))
        elif symbolp(head(e)):
            ar = xal_t9c_sc_list(tail(e), psub, tsub, targets, seq, None)
            return cons(cons(head(e), head(ar)), tail(ar))
        else:
            return xal_t9c_sc_list(e, psub, tsub, targets, seq, None)

# Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
# local
def xal_t9c_hex(v: int) -> str:
    return al_sub("0123456789abcdef", v, al_wrap((v + 1)))

# Z-encodes one lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
# local
def xal_t9c_zenc_loop(s: str, i: int, n: int, seg: int, acc) -> str:
    if (i >= n):
        if ((acc is None) and al_num_eq(seg, 0)):
            return s
        else:
            return bytes_concat(reverse((cons(al_sub(s, seg, n), acc) if (seg < n) else acc)))
    else:
        c = al_at(s, i)
        if ((not al_num_eq(c, 122)) and (((c >= 97) and (c <= 122)) or ((c >= 48) and (c <= 57)))):
            return xal_t9c_zenc_loop(s, al_wrap((i + 1)), n, seg, acc)
        else:
            acc1 = (cons(al_sub(s, seg, i), acc) if (i > seg) else acc)
            esc = ("zz" if al_num_eq(c, 122) else ("z" + xal_t9c_hex((c >> 4)) + xal_t9c_hex((c & 15))))
            return xal_t9c_zenc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))

# Z-encoded component of a generated name.
# local
def xal_t9c_zenc(s: str) -> str:
    return xal_t9c_zenc_loop(s, 0, al_len(s), 0, None)

# The compiler's impl helper name `__xat_impl_<trait>_<type>_<method>`, so an extracted theorem names the very
# function the compiled binary calls.  The trait component carries the qualified `m/ord`, while the method
# component uses the unqualified BASE name `cmp`, matching `xa-tr-base-name`.
# local
def xal_t9c_impl_name(tlow: str, ty: str, mlow: str) -> str:
    return string_to_symbol(("__xat_impl_" + xal_t9c_zenc(tlow) + "_" + xal_t9c_zenc(ty) + "_" + xal_t9c_zenc(xal_t9c_base_name(mlow))))

# Checks one impl member against its trait method and lowers it to a concrete `__xat_impl_...` defun whose
# trait contracts, renamed positionally without variable capture, precede the impl's own contracts and body.
# local
def xal_t9c_lower_member(mem: Any, trec: list[Any], tlow: str, ctys: str, hty: Any, what: str) -> XalRespair:
    return xal_let_ok(
        (mr(xal_t9c_parse_member(mem, what)))(),
        (
            lambda mlow:
                (
                    lambda tm:
                        (cons(None, ("Trait error: " + what + " defines unknown method " + mlow)) if (tm is None) else (cons(None, ("Trait error: " + what + " method " + mlow + " has the wrong parameter count")) if (not al_num_eq(xal_proper_list_len(al_at(mr, 1)), xal_proper_list_len(al_at(tm, 1)))) else (
                            lambda tsub:
                                (
                                    lambda wantp:
                                        (
                                            lambda wantr:
                                                (cons(
                                                    None,
                                                    ("Trait error: " + what + " method " + mlow + " has a parameter type that differs from the trait signature")
                                                ) if (not al_truthy(xal_t9c_param_types_eq_p(wantp, al_at(mr, 1)))) else (cons(
                                                    None,
                                                    ("Trait error: " + what + " method " + mlow + " has a return type that differs from the trait signature")
                                                ) if (not al_truthy(xal_t9c_type_eq_p(wantr, al_at(mr, 2)))) else (
                                                    lambda psub:
                                                        (
                                                            lambda targets:
                                                                (
                                                                    lambda tcs:
                                                                        (
                                                                            lambda nm:
                                                                                cons(
                                                                                    True,
                                                                                    cons(
                                                                                        mlow,
                                                                                        cons(
                                                                                            sym("def"),
                                                                                            cons(
                                                                                                nm,
                                                                                                cons(
                                                                                                    al_at(mr, 1),
                                                                                                    cons(
                                                                                                        sym("->"),
                                                                                                        cons(al_at(mr, 2), xal_append_fast(tcs, xal_append_fast(al_at(mr, 3), al_at(mr, 4))))
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                        )(xal_t9c_impl_name(tlow, ctys, mlow))
                                                                )(head(xal_t9c_sc_list(al_at(tm, 3), psub, tsub, targets, 0, None)))
                                                        )(xal_t9c_contract_targets(al_at(mr, 1), {}))
                                                )(xal_t9c_contract_sub(al_at(tm, 1), al_at(mr, 1), {}))))
                                        )(xal_t9c_subst(al_at(tm, 2), tsub))
                                )(xal_t9c_subst(al_at(tm, 1), tsub))
                        )(map_put({}, string_downcase(str(al_at(trec, 1))), hty))))
                )(xal_t9c_find_method(al_at(trec, 2), mlow))
        )(string_downcase(str(al_at(mr, 0))))
    )

# Lowers every member of one impl block in source order, rejecting duplicate members.
# local
def xal_t9c_lower_members(ms: Any, trec: list[Any], tlow: str, ctys: str, hty: Any, what: str, got: dict[str, bool], acc: list[Any]) -> XalRespair:
    if (ms is None):
        return cons(True, cons(reverse(acc), got))
    elif (not pairp(ms)):
        return cons(None, ("Trait error: malformed member list in " + what))
    else:
        return xal_let_ok(
            (lr(xal_t9c_lower_member(head(ms), trec, tlow, ctys, hty, what)))(),
            (
                cons(None, ("Trait error: duplicate member " + head(lr) + " in " + what))
                if (head(lr) in got)
                else xal_t9c_lower_members(tail(ms), trec, tlow, ctys, hty, what, map_put(got, head(lr), True), cons(tail(lr), acc))
            )
        )

# The lowercased supertrait names of a parsed trait record (empty for a trait with no `:super`).
# local
def xal_t9c_trait_supers(trec: list[Any]) -> list[str]:
    if (al_len(trec) >= 4):
        return al_at(trec, 3)
    else:
        return None

# The default body of a trait method record, or nil for a bodyless spec.
# local
def xal_t9c_method_body(m: list[Any]) -> Any:
    if (al_len(m) >= 5):
        return al_at(m, 4)
    else:
        return None

# Worklist closure over the supertrait relation: every name must be a declared trait, and the bounded fuel
# makes the walk total even on a malformed table.
# local
def xal_t9c_closure_loop(work: list[str], traits: dict[str, Any], fuel: int, seen: dict[str, bool], acc: list[str]) -> XalRespair:
    if (work is None):
        return cons(True, reverse(acc))
    elif (fuel <= 0):
        return cons(None, "Trait error: supertrait chain is too deep")
    elif (not (head(work) in traits)):
        return cons(None, ("Trait error: undeclared supertrait " + head(work)))
    elif (head(work) in seen):
        return xal_t9c_closure_loop(tail(work), traits, al_wrap((fuel - 1)), seen, acc)
    else:
        return xal_t9c_closure_loop(xal_append_fast(xal_t9c_trait_supers(traits.get(head(work))), tail(work)), traits, al_wrap((fuel - 1)), map_put(seen, head(work), True), cons(head(work), acc))

# Transitive supertrait closure of one trait's direct supertraits.
# local
def xal_t9c_supers_of(tlow: str, traits: dict[str, Any]) -> XalRespair:
    return xal_t9c_closure_loop(xal_t9c_trait_supers(traits.get(tlow)), traits, 512, {}, None)

# Rejects an undeclared supertrait and any supertrait cycle (a trait that is its own supertrait).
# local
def xal_t9c_check_supers(keys: list[str], traits: dict[str, Any]) -> XalRespair:
    if (keys is None):
        return cons(True, None)
    else:
        return xal_let_ok(
            (cl(xal_t9c_supers_of(head(keys), traits)))(),
            (
                cons(None, ("Trait error: supertrait cycle involving trait " + head(keys)))
                if al_truthy(xal_t9c_str_mem_p(head(keys), cl))
                else xal_t9c_check_supers(tail(keys), traits)
            )
        )

# Collects every `(impl (Trait Ty) ...)` pair of the program, so an impl's supertrait obligations can be
# checked against impls declared later in the file.
# local
def xal_t9c_impl_pairs(forms: Any, mts: dict[str, bool], acc: list[Any]) -> list[Any]:
    if (not pairp(forms)):
        return reverse(acc)
    else:
        f = head(forms)
        if ((not al_eq(xal_t9c_kind(f), sym("impl"))) or al_truthy(xal_t9c_param_impl_p(f))):
            return xal_t9c_impl_pairs(tail(forms), mts, acc)
        else:
            hdr = (head(tail(f)) if (al_truthy(xal_proper_list_p(f)) and pairp(tail(f))) else None)
            return xal_t9c_impl_pairs(tail(forms), mts, (acc if (not (pairp(hdr) and
                al_truthy(xal_proper_list_p(hdr)) and
                al_num_eq(xal_proper_list_len(hdr), 2) and
                symbolp(head(hdr)) and
                (not (head(hdr) is None)))) else (cons(cons(string_downcase(str(head(hdr))), string_downcase(str(nth(1, hdr)))), acc) if (symbolp(nth(1, hdr)) and (not (nth(1, hdr) is None))) else (cons(
                cons(string_downcase(str(head(hdr))), xal_t9c_ty_key(xal_t9c_ty_of(nth(1, hdr), {}, mts))),
                acc
            ) if pairp(nth(1, hdr)) else acc))))

# Tests membership of a `(trait . type)` impl pair in the program's collected impl list.
# local
def xal_t9c_pair_mem_p(tlow: str, ty: str, ps: list[Any]) -> bool:
    if (ps is None):
        return None
    elif (al_equal(head(head(ps)), tlow) and al_equal(tail(head(ps)), ty)):
        return True
    else:
        return xal_t9c_pair_mem_p(tlow, ty, tail(ps))

# Every supertrait of an implemented trait must itself be implemented for the same concrete type.
# local
def xal_t9c_check_super_impls_1(sups: list[str], ty: str, tlow: str, ps: list[Any]) -> XalRespair:
    if (sups is None):
        return cons(True, None)
    elif al_truthy(xal_t9c_pair_mem_p(head(sups), ty, ps)):
        return xal_t9c_check_super_impls_1(tail(sups), ty, tlow, ps)
    else:
        return cons(
            None,
            ("Trait error: impl of trait " + tlow + " for " + ty + " needs an impl of its supertrait " + head(sups) + " for " + ty)
        )

# Checks the supertrait obligation of every impl in the program.
# local
def xal_t9c_check_super_impls(ps: list[Any], all: list[Any], traits: dict[str, Any]) -> XalRespair:
    if (ps is None):
        return cons(True, None)
    else:
        tlow = head(head(ps))
        if (not (tlow in traits)):
            return xal_t9c_check_super_impls(tail(ps), all, traits)
        else:
            return xal_let_ok(
                (sups(xal_t9c_supers_of(tlow, traits)))(_r(xal_t9c_check_super_impls_1(sups, tail(head(ps)), tlow, all))),
                xal_t9c_check_super_impls(tail(ps), all, traits)
            )

# Instantiates every trait default method an impl omitted, at the impl's concrete type, and lowers it like an
# ordinary member so the trait's contracts are verified at that type; a bodyless method stays mandatory.
# local
def xal_t9c_add_defaults(ms: list[Any], trec: list[Any], tlow: str, ctys: str, hty: Any, what: str, got: dict[str, bool], acc: list[Any]) -> XalRespair:
    if (ms is None):
        return cons(True, reverse(acc))
    elif (string_downcase(str(al_at(head(ms), 0))) in got):
        return xal_t9c_add_defaults(tail(ms), trec, tlow, ctys, hty, what, got, acc)
    elif (xal_t9c_method_body(head(ms)) is None):
        return cons(
            None,
            ("Trait error: " + what + " is missing method " + string_downcase(str(al_at(head(ms), 0))))
        )
    else:
        m = head(ms)
        tvlow = string_downcase(str(al_at(trec, 1)))
        tsub = map_put({}, tvlow, hty)
        tvset = map_put({}, tvlow, True)
        nps = xal_t9c_subst_binders(al_at(m, 1), tsub, None)
        nret = xal_t9c_subst(al_at(m, 2), tsub)
        return xal_let_ok(
            (nbody(xal_t9c_inst_list(xal_t9c_method_body(m), tsub, tvset, None)))(),
            (
                lambda synth:
                    xal_let_ok(
                        (lr(xal_t9c_lower_member(synth, trec, tlow, ctys, hty, what)))(),
                        xal_t9c_add_defaults(tail(ms), trec, tlow, ctys, hty, what, got, cons(tail(lr), acc))
                    )
            )(cons(sym("def"), cons(al_at(m, 0), cons(nps, cons(sym("->"), cons(nret, nbody))))))
        )

# Validates an `(impl (Trait Ty) def ...)` block and returns its key together with the generated defuns.
# `Ty` is a type NAME or, for a monomorphized parameterized impl, a concrete container type expression
# whose canonical key (`(list i64)`) becomes the type component of the lowered helper names.
# local
def xal_t9c_lower_impl(f: Any, traits: dict[str, Any], impls: dict[str, bool], mts: dict[str, bool], gen: bool) -> XalRespair:
    hdr = (head(tail(f)) if (al_truthy(xal_proper_list_p(f)) and pairp(tail(f))) else None)
    if (not (al_truthy(xal_proper_list_p(f)) and (xal_proper_list_len(f) >= 2))):
        return cons(None, "Trait error: malformed impl block")
    elif (not (pairp(hdr) and
        al_truthy(xal_proper_list_p(hdr)) and
        al_num_eq(xal_proper_list_len(hdr), 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        ((symbolp(nth(1, hdr)) and (not (nth(1, hdr) is None))) or
            (pairp(nth(1, hdr)) and al_truthy(xal_proper_list_p(nth(1, hdr))))))):
        return cons(None, "Trait error: malformed impl header, expected (TraitName ConcreteType)")
    else:
        tlow = string_downcase(str(head(hdr)))
        hty = nth(1, hdr)
        cty = xal_t9c_ty_of(hty, {}, mts)
        ctys = (string_downcase(str(hty)) if symbolp(hty) else (format_sexp(hty) if (cty is None) else xal_t9c_ty_key(cty)))
        what = ("impl (" + tlow + " " + ctys + ")")
        key = (tlow + "/" + ctys)
        if (not (tlow in traits)):
            return cons(None, ("Trait error: impl of undeclared trait " + tlow))
        elif (not (al_truthy(xal_t9c_concrete_ty_p(cty, mts)) or
            (al_truthy(gen) and al_truthy(xal_t9c_container_ty_p(cty, mts))))):
            return cons(
                None,
                ("Trait error: unmodeled trait type " + ctys + "; only i64, bool, str and declared pure struct or data types whose fields are" + " themselves modelled may carry an impl, and a container type only through a" + " parameterized impl")
            )
        elif (key in impls):
            return cons(None, ("Trait error: duplicate impl of trait " + tlow + " for " + ctys))
        else:
            trec = traits.get(tlow)
            return xal_let_ok(
                (lr(xal_t9c_lower_members(tail(tail(f)), trec, tlow, ctys, hty, what, {}, None)))(),
                xal_let_ok(
                    (dr(xal_t9c_add_defaults(al_at(trec, 2), trec, tlow, ctys, hty, what, tail(lr), None)))(),
                    cons(True, cons(key, xal_append_fast(head(lr), dr)))
                )
            )

# Validates one type variable's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
# local
def xal_t9c_parse_bounds(ts: Any, fname: str, tv: Any, traits: dict[str, Any], seen: dict[str, bool], acc: list[str]) -> XalRespair:
    if (not pairp(ts)):
        return cons(True, reverse(acc))
    else:
        tn = head(ts)
        tlow = (string_downcase(str(tn)) if (symbolp(tn) and (not (tn is None))) else "")
        if (not (tlow in traits)):
            return cons(
                None,
                ("Trait error: generic " + str(fname) + " constrains " + str(tv) + " by undeclared trait " + str(tn))
            )
        elif (tlow in seen):
            return cons(
                None,
                ("Trait error: duplicate trait constraint " + tlow + " on " + str(tv) + " in generic " + str(fname))
            )
        else:
            return xal_t9c_parse_bounds(tail(ts), fname, tv, traits, map_put(seen, tlow, True), cons(tlow, acc))

# Closes a type variable's declared trait bounds under the supertrait relation: a bound `Ord` whose
# `:super` names `Eq` grants `Eq` on that variable inside the constrained generic.
# local
def xal_t9c_close_bounds(bs: list[str], traits: dict[str, Any]) -> XalRespair:
    if (bs is None):
        return cons(True, bs)
    else:
        return xal_t9c_closure_loop(bs, traits, 512, {}, None)

# Parses a constrained generic header, partitioning `(tyvar Trait ...)` constraints from preserved `!e` binders
# and rejecting a bare value type parameter or a constraint naming an undeclared or duplicate trait.
# local
def xal_t9c_parse_hdr(xs: Any, fname: str, traits: dict[str, Any], seen: dict[str, bool], cacc: list[Any], eacc: list[Any]) -> XalRespair:
    if (xs is None):
        return cons(True, cons(reverse(cacc), reverse(eacc)))
    elif (not pairp(xs)):
        return cons(None, ("Trait error: malformed header of generic " + str(fname)))
    elif al_truthy(xal_sym_bang_p(head(xs))):
        if (not al_truthy(xal_eff_var_sym_p(head(xs)))):
            return cons(None, ("Trait error: invalid effect binder " + str(head(xs)) + " in generic " + str(fname)))
        else:
            return xal_t9c_parse_hdr(tail(xs), fname, traits, seen, cacc, cons(head(xs), eacc))
    elif (not (pairp(head(xs)) and
        al_truthy(xal_proper_list_p(head(xs))) and
        (xal_proper_list_len(head(xs)) >= 2))):
        return cons(
            None,
            ("Trait error: every type parameter of constrained generic " + str(fname) + " must be a (tyvar Trait ...) constraint")
        )
    else:
        tv = head(head(xs))
        if (not al_truthy(xal_tparam_sym_valid_p(tv))):
            return cons(
                None,
                ("Trait error: invalid constrained type parameter " + str(tv) + " in generic " + str(fname))
            )
        elif (string_downcase(str(tv)) in seen):
            return cons(None, ("Trait error: duplicate type parameter " + str(tv) + " in generic " + str(fname)))
        else:
            return xal_let_ok(
                (bnds0(xal_t9c_parse_bounds(tail(head(xs)), fname, tv, traits, {}, None)))(bnds(xal_t9c_close_bounds(bnds0, traits))),
                xal_t9c_parse_hdr(tail(xs), fname, traits, map_put(seen, string_downcase(str(tv)), True), cons(cons(tv, bnds), cacc), eacc)
            )

# True for a type expression built only from proper lists: a dotted one is refused rather than carried into
# substitution, where it would crash the pass instead of failing closed.
# local
def xal_t9c_ty_proper_p(ty: Any) -> bool:
    if (not pairp(ty)):
        return True
    elif (not al_truthy(xal_proper_list_p(ty))):
        return None
    else:
        return xal_t9c_ty_proper_list_p(ty)

# Component check of `xal-t9c-ty-proper-p`.
# local
def xal_t9c_ty_proper_list_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (not al_truthy(xal_t9c_ty_proper_p(head(xs)))):
        return None
    else:
        return xal_t9c_ty_proper_list_p(tail(xs))

# Refuses a constrained generic whose parameter list carries a type expression this pass cannot substitute.
# local
def xal_t9c_params_proper_p(ps: Any, fname: str) -> XalRespair:
    if (not pairp(ps)):
        return cons(True, True)
    elif (pairp(head(ps)) and
        al_truthy(xal_proper_list_p(head(ps))) and
        (xal_proper_list_len(head(ps)) >= 2) and
        (not al_truthy(xal_t9c_ty_proper_p(nth(1, head(ps)))))):
        return cons(None, ("Trait error: malformed parameter type in constrained generic " + str(fname)))
    else:
        return xal_t9c_params_proper_p(tail(ps), fname)

# Parses a constrained generic def into `(vec keyword name constraints effects params signature tail)`.
# local
def xal_t9c_parse_generic(f: Any, traits: dict[str, Any], decls: dict[str, bool]) -> XalRespair:
    hdr = (head(tail(f)) if (al_truthy(xal_proper_list_p(f)) and pairp(tail(f))) else None)
    if (not (al_truthy(xal_proper_list_p(f)) and
        (xal_proper_list_len(f) >= 4) and
        pairp(hdr) and
        al_truthy(xal_proper_list_p(hdr)) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)) and
        (not al_eq(head(hdr), True)))):
        return cons(None, "Trait error: malformed constrained generic def")
    else:
        fname = head(hdr)
        if (al_truthy(xal_t9c_reserved_name_p(fname)) or (string_downcase(str(fname)) in decls)):
            return cons(
                None,
                ("Trait error: reserved name: constrained generic " + str(fname) + " shadows a builtin, special form, declaration keyword, type name" + " or another declaration of this program")
            )
        else:
            return xal_let_ok(
                (_pp(xal_t9c_params_proper_p(nth(2, f), fname)))(hr(xal_t9c_parse_hdr(tail(hdr), fname, traits, {}, None, None))),
                (
                    lambda rest:
                        (
                            lambda n1:
                                (
                                    lambda sp1:
                                        (
                                            lambda n2:
                                                (
                                                    lambda sp2:
                                                        cons(
                                                            True,
                                                            [head(f), fname, head(hr), tail(hr), nth(2, f), xal_append_fast(head(sp1), head(sp2)), tail(sp2)]
                                                        )
                                                )(xal_t9c_split_at(tail(sp1), n2, None))
                                        )((1 if (pairp(tail(sp1)) and al_truthy(xal_t9c_eff_spec_p(head(tail(sp1))))) else 0))
                                )(xal_t9c_split_at(rest, n1, None))
                        )((2 if (pairp(rest) and al_eq(head(rest), sym("->")) and pairp(tail(rest))) else 0))
                )(tail(tail(tail(f))))
            )

# Maps each constrained type variable to its concrete instantiation for one product combination.
# local
def xal_t9c_build_sub(cs: list[Any], tys: list[str], sub: dict[str, Any]) -> dict[str, Any]:
    if ((cs is None) or (tys is None)):
        return sub
    else:
        return xal_t9c_build_sub(tail(cs), tail(tys), map_put(sub, string_downcase(str(head(head(cs)))), string_to_symbol(head(tys))))

# Set of a generic's constrained type variables mapped to their lists of required trait names.
# local
def xal_t9c_tvset(cs: list[Any], acc: dict[str, Any]) -> dict[str, Any]:
    if (cs is None):
        return acc
    else:
        return xal_t9c_tvset(tail(cs), map_put(acc, string_downcase(str(head(head(cs)))), tail(head(cs))))

# Collects z-encoded instance type suffixes in O(N) time.
# local
def xal_t9c_inst_parts(tys: list[str], acc) -> list[str]:
    if (tys is None):
        return reverse(acc)
    else:
        return xal_t9c_inst_parts(tail(tys), cons(xal_t9c_zenc(head(tys)), cons("_", acc)))

# Builds the locked instance name `<fname>__xat_<ty1>[_<ty2>...]`.
# local
def xal_t9c_inst_name(fname: str, tys: list[str], acc: str) -> str:
    return bytes_concat(cons(str(fname), cons("__xat", cons(acc, xal_t9c_inst_parts(tys, None)))))

# Rewrites a binder's declared type while leaving the bound name alone (supporting inline-refined params too).
# local
def xal_t9c_subst_binder(bv: Any, sub: dict[str, Any]) -> Any:
    if (pairp(bv) and al_truthy(xal_proper_list_p(bv)) and al_num_eq(xal_proper_list_len(bv), 2)):
        return [head(bv), xal_t9c_subst(nth(1, bv), sub)]
    elif (pairp(bv) and al_truthy(xal_proper_list_p(bv)) and al_num_eq(xal_proper_list_len(bv), 3)):
        return [head(bv), xal_t9c_subst(nth(1, bv), sub), nth(2, bv)]
    else:
        return bv

# Substitutes the declared type of every typed entry in a parameter or binder list.
# local
def xal_t9c_subst_binders(ps: Any, sub: dict[str, Any], acc: list[Any]) -> Any:
    if (not pairp(ps)):
        return xal_rev_append(acc, ps)
    else:
        return xal_t9c_subst_binders(tail(ps), sub, cons(xal_t9c_subst_binder(head(ps), sub), acc))

# Instantiates a generic body: type variables are replaced inside type annotations only, and one found in a
# value position fails closed instead of silently becoming a concrete type name.
# local
def xal_t9c_inst_expr(e: Any, sub: dict[str, Any], tvset: dict[str, Any]) -> XalRespair:
    if (symbolp(e) and (not (e is None)) and (string_downcase(str(e)) in tvset)):
        return cons(
            None,
            ("Trait error: type variable " + string_downcase(str(e)) + " used in a value position of a constrained generic")
        )
    elif (not pairp(e)):
        return cons(True, e)
    elif (al_eq(head(e), sym("quote")) or al_eq(head(e), sym("quasiquote"))):
        return cons(True, e)
    else:
        hn = xal_t9c_head(e)
        if (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            return xal_t9c_inst_let(e, sub, tvset)
        elif al_equal(hn, "lambda"):
            return xal_t9c_inst_lambda(e, sub, tvset)
        elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
            return xal_t9c_inst_bind(e, sub, tvset)
        else:
            return xal_t9c_inst_list(e, sub, tvset, None)

# Instantiates each element of a form list, preserving any dotted tail.
# local
def xal_t9c_inst_list(xs: Any, sub: dict[str, Any], tvset: dict[str, Any], acc: list[Any]) -> XalRespair:
    if (xs is None):
        return cons(True, reverse(acc))
    elif (not pairp(xs)):
        return cons(True, xal_rev_append(acc, xs))
    else:
        return xal_let_ok(
            (r(xal_t9c_inst_expr(head(xs), sub, tvset)))(),
            xal_t9c_inst_list(tail(xs), sub, tvset, cons(r, acc))
        )

# Instantiates a `let`-family form: binder annotations are substituted, initializers and body are walked.
# local
def xal_t9c_inst_let(e: Any, sub: dict[str, Any], tvset: dict[str, Any]) -> XalRespair:
    if (not pairp(tail(e))):
        return xal_t9c_inst_list(e, sub, tvset, None)
    else:
        return xal_let_ok(
            (bs(xal_t9c_inst_binds(head(tail(e)), sub, tvset, None)))(body(xal_t9c_inst_list(tail(tail(e)), sub, tvset, None))),
            cons(True, cons(head(e), cons(bs, body)))
        )

# Substitutes each typed binder's annotation and instantiates its initializer.
# local
def xal_t9c_inst_binds(bs: Any, sub: dict[str, Any], tvset: dict[str, Any], acc: list[Any]) -> XalRespair:
    if (not pairp(bs)):
        return cons(True, xal_rev_append(acc, bs))
    elif (not (pairp(head(bs)) and
        al_truthy(xal_proper_list_p(head(bs))) and
        al_num_eq(xal_proper_list_len(head(bs)), 2))):
        return xal_let_ok(
            (r(xal_t9c_inst_expr(head(bs), sub, tvset)))(),
            xal_t9c_inst_binds(tail(bs), sub, tvset, cons(r, acc))
        )
    else:
        return xal_let_ok(
            (ir(xal_t9c_inst_expr(nth(1, head(bs)), sub, tvset)))(),
            xal_t9c_inst_binds(tail(bs), sub, tvset, cons([xal_t9c_subst_binder(head(head(bs)), sub), ir], acc))
        )

# Instantiates a lambda: parameter and return annotations are substituted, the body is walked.
# local
def xal_t9c_inst_lambda(e: Any, sub: dict[str, Any], tvset: dict[str, Any]) -> XalRespair:
    if (not pairp(tail(e))):
        return cons(True, e)
    else:
        ps = xal_t9c_subst_binders(head(tail(e)), sub, None)
        rest = tail(tail(e))
        hasr = (pairp(rest) and (al_eq(head(rest), sym("->")) and pairp(tail(rest))))
        pre = ([sym("->"), xal_t9c_subst(nth(1, rest), sub)] if al_truthy(hasr) else None)
        body = (tail(tail(rest)) if al_truthy(hasr) else rest)
        return xal_let_ok(
            (br(xal_t9c_inst_list(body, sub, tvset, None)))(),
            cons(True, cons(head(e), cons(ps, xal_append_fast(pre, br))))
        )

# Instantiates `bind` / `mv-let`: binder annotations are substituted, producer and body are walked.
# local
def xal_t9c_inst_bind(e: Any, sub: dict[str, Any], tvset: dict[str, Any]) -> XalRespair:
    if (not (pairp(tail(e)) and pairp(tail(tail(e))))):
        return xal_t9c_inst_list(e, sub, tvset, None)
    else:
        return xal_let_ok(
            (pr(xal_t9c_inst_expr(nth(2, e), sub, tvset)))(br(xal_t9c_inst_list(tail(tail(tail(e))), sub, tvset, None))),
            cons(True, cons(head(e), cons(xal_t9c_subst_binders(head(tail(e)), sub, None), cons(pr, br))))
        )

# Builds one monomorphic instance of a constrained generic for a concrete type assignment.
# local
def xal_t9c_make_instance(g: list[Any], tys: list[str]) -> XalRespair:
    sub = xal_t9c_build_sub(al_at(g, 2), tys, {})
    tvset = xal_t9c_tvset(al_at(g, 2), {})
    nm = string_to_symbol(xal_t9c_inst_name(al_at(g, 1), tys, ""))
    hdr = (nm if (al_at(g, 3) is None) else cons(nm, al_at(g, 3)))
    ps = xal_t9c_subst_binders(al_at(g, 4), sub, None)
    pre = xal_t9c_subst(al_at(g, 5), sub)
    return xal_let_ok(
        (tail(xal_t9c_inst_list(al_at(g, 6), sub, tvset, None)))(),
        cons(True, cons(al_at(g, 0), cons(hdr, cons(ps, xal_append_fast(pre, tail)))))
    )

# True when `ty` implements every trait in `tr-list`.
# local
def xal_t9c_has_all_impls_p(tr_list: list[str], ty: str, impls: dict[str, bool]) -> bool:
    if (tr_list is None):
        return True
    elif (not ((head(tr_list) + "/" + ty) in impls)):
        return None
    else:
        return xal_t9c_has_all_impls_p(tail(tr_list), ty, impls)

# Concrete types implementing every trait in `tr-list`, in the locked i64, bool, str order.
# local
def xal_t9c_impl_types(tr_list: list[str], impls: dict[str, bool], cands: list[str], acc: list[str]) -> list[str]:
    if (cands is None):
        return reverse(acc)
    elif al_truthy(xal_t9c_has_all_impls_p(tr_list, head(cands), impls)):
        return xal_t9c_impl_types(tr_list, impls, tail(cands), cons(head(cands), acc))
    else:
        return xal_t9c_impl_types(tr_list, impls, tail(cands), acc)

# Per-constraint candidate type lists in header order; a constraint set with no common impl fails closed.
# local
def xal_t9c_cand_lists(cs: list[Any], impls: dict[str, bool], cands: list[str], acc: list[Any]) -> XalRespair:
    if (cs is None):
        return cons(True, reverse(acc))
    else:
        tr_list = tail(head(cs))
        tys = xal_t9c_impl_types(tr_list, impls, cands, None)
        if (tys is None):
            return cons(None, ("Trait error: missing impl: trait " + head(tr_list) + " has no matching impl"))
        else:
            return xal_t9c_cand_lists(tail(cs), impls, cands, cons(tys, acc))

# Prefixes one concrete type onto every tail combination of the cartesian product.
# local
def xal_t9c_prod_cons(h: str, tails: list[Any], acc: list[Any]) -> list[Any]:
    if (tails is None):
        return reverse(acc)
    else:
        return xal_t9c_prod_cons(h, tail(tails), cons(cons(h, head(tails)), acc))

# Joins each head type's expansions so the first type variable varies slowest.
# local
def xal_t9c_prod_join(heads: list[str], tails: list[Any], acc: list[Any]) -> list[Any]:
    if (heads is None):
        return acc
    else:
        return xal_t9c_prod_join(tail(heads), tails, xal_append_fast(acc, xal_t9c_prod_cons(head(heads), tails, None)))

# Cartesian product of the per-constraint type lists, in header order.
# local
def xal_t9c_prod(lists: list[Any]) -> list[Any]:
    if (lists is None):
        return [None]
    else:
        return xal_t9c_prod_join(head(lists), xal_t9c_prod(tail(lists)), None)

# Builds every instance of one combination list, keeping product order.
# local
def xal_t9c_make_instances(g: list[Any], combos: list[Any], acc: list[Any]) -> XalRespair:
    if (combos is None):
        return cons(True, reverse(acc))
    else:
        return xal_let_ok(
            (inst(xal_t9c_make_instance(g, head(combos))))(),
            xal_t9c_make_instances(g, tail(combos), cons(inst, acc))
        )

# Expands one constrained generic into its instances while enforcing the 64-instance per-program cap.
# local
def xal_t9c_expand_generic(g: list[Any], impls: dict[str, bool], cands: list[str], budget: int) -> XalRespair:
    return xal_let_ok(
        (lists(xal_t9c_cand_lists(al_at(g, 2), impls, cands, None)))(),
        (
            cons(None, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap")
            if (xal_t9c_prod_count(lists, 1, budget) > budget)
            else (
                lambda combos:
                    (
                        lambda n:
                            (
                                cons(None, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap")
                                if (n > budget)
                                else xal_let_ok(
                                    (insts(xal_t9c_make_instances(g, combos, None)))(),
                                    cons(True, cons(insts, al_wrap((budget - n))))
                                )
                            )
                    )(xal_proper_list_len(combos))
            )(xal_t9c_prod(lists))
        )
    )

# Size of the cartesian product, saturating at `cap` so a huge count is reported without being built.
# local
def xal_t9c_prod_count(lists: list[Any], acc: int, cap: int) -> int:
    if (lists is None):
        return acc
    elif (acc > cap):
        return acc
    else:
        return xal_t9c_prod_count(tail(lists), al_wrap((acc * xal_proper_list_len(head(lists)))), cap)

# Membership check for a trait name inside one type variable's list of required trait bounds.
# local
def xal_t9c_str_mem_p(s: str, xs: Any) -> bool:
    if (not pairp(xs)):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xal_t9c_str_mem_p(s, tail(xs))

# True when every trait in `req` appears in `have`.
# local
def xal_t9c_bounds_subset_p(req: list[str], have: Any) -> bool:
    if (req is None):
        return True
    elif (not al_truthy(xal_t9c_str_mem_p(head(req), have))):
        return None
    else:
        return xal_t9c_bounds_subset_p(tail(req), have)

# The scalars this extractor models exactly, the base case of every modelled type.
# local
def xal_t9c_scalar_ty_p(s: Any) -> bool:
    return (
        stringp(s) and
        (al_equal(s, "i64") or (al_equal(s, "int") or (al_equal(s, "bool") or al_equal(s, "str"))))
    )

# Canonical name of a declared type, type variable or scalar, or nil when the extractor does not model it.
# local
def xal_t9c_named_ty(ty: Any, tvmap: dict[str, Any], mts: dict[str, bool]) -> str | None:
    if (not (symbolp(ty) and (not (ty is None)) and (not al_eq(ty, True)))):
        return None
    else:
        s = string_downcase(str(ty))
        if al_truthy(xal_t9c_scalar_ty_p(s)):
            return s
        elif (s in tvmap):
            return s
        elif (s in mts):
            return s
        else:
            return None

# Static type of a declared annotation for T9C dispatch: a scalar, a declared pure struct or data type, a
# header type variable while checking a generic pre-substitution, one of the container shapes an element is
# read back out of (`("list" T)`, `("vec" T)`, `("pair" A B)`), an optional `("?" T)` or map `("map" K V)` that
# constrained-generic solving matches structurally, or nil (unknown), which fails closed.
# local
def xal_t9c_ty_of(ty: Any, tvmap: dict[str, Any], mts: dict[str, bool]) -> Any:
    if symbolp(ty):
        return xal_t9c_named_ty(ty, tvmap, mts)
    elif (not (pairp(ty) and
        al_truthy(xal_proper_list_p(ty)) and
        symbolp(head(ty)) and
        (not (head(ty) is None)))):
        return None
    else:
        h = string_downcase(str(head(ty)))
        n = xal_proper_list_len(ty)
        if (al_num_eq(n, 2) and al_equal(h, "list")):
            e = xal_t9c_ty_of(nth(1, ty), tvmap, mts)
            if (e is None):
                return None
            else:
                return ["list", e]
        elif (al_num_eq(n, 2) and al_equal(h, "pvec")):
            e = xal_t9c_ty_of(nth(1, ty), tvmap, mts)
            if (e is None):
                return None
            else:
                return ["pvec", e]
        elif (al_num_eq(n, 2) and al_equal(h, "vec")):
            e = xal_t9c_ty_of(nth(1, ty), tvmap, mts)
            if (e is None):
                return None
            else:
                return ["vec", e]
        elif (al_num_eq(n, 3) and al_equal(h, "vec") and numberp(nth(2, ty))):
            e = xal_t9c_ty_of(nth(1, ty), tvmap, mts)
            if (e is None):
                return None
            else:
                return ["vec", e]
        elif (al_num_eq(n, 3) and al_equal(h, "pair")):
            a = xal_t9c_ty_of(nth(1, ty), tvmap, mts)
            b = xal_t9c_ty_of(nth(2, ty), tvmap, mts)
            if ((a is None) or (b is None)):
                return None
            else:
                return ["pair", a, b]
        elif (al_num_eq(n, 2) and al_equal(h, "?")):
            e = xal_t9c_ty_of(nth(1, ty), tvmap, mts)
            if (e is None):
                return None
            else:
                return ["?", e]
        elif (al_num_eq(n, 3) and al_equal(h, "map")):
            k = xal_t9c_ty_of(nth(1, ty), tvmap, mts)
            v = xal_t9c_ty_of(nth(2, ty), tvmap, mts)
            if ((k is None) or (v is None)):
                return None
            else:
                return ["map", k, v]
        elif (al_num_eq(n, 2) and pairp(head(tail(ty)))):
            return xal_t9c_named_ty(head(ty), tvmap, mts)
        else:
            return None

# Head of a container type value produced by `xal-t9c-ty-of`, or the empty string for a named type.
# local
def xal_t9c_cty_head(ty: Any) -> str:
    if (pairp(ty) and al_truthy(xal_proper_list_p(ty)) and stringp(head(ty))):
        return head(ty)
    else:
        return ""

# Type `car` reads: the element of a list, or the left component of a pair.
# local
def xal_t9c_car_ty(ty: Any) -> Any:
    h = xal_t9c_cty_head(ty)
    if (al_equal(h, "list") or al_equal(h, "pvec")):
        return nth(1, ty)
    elif al_equal(h, "pair"):
        return nth(1, ty)
    else:
        return None

# Type `cdr` returns: a list spine keeps its own type, a pair yields its right component.
# local
def xal_t9c_cdr_ty(ty: Any) -> Any:
    h = xal_t9c_cty_head(ty)
    if al_equal(h, "list"):
        return ty
    elif al_equal(h, "pair"):
        return nth(2, ty)
    else:
        return None

# Element type `at` and `vec-ref` read out of a vector.
# local
def xal_t9c_vec_elem_ty(ty: Any) -> Any:
    h = xal_t9c_cty_head(ty)
    if (al_equal(h, "vec") or al_equal(h, "pvec")):
        return nth(1, ty)
    else:
        return None

# True for a concrete type a trait may be implemented at: a modelled scalar or a declared pure struct or
# data type, never a container and never a type variable.
# local
def xal_t9c_concrete_ty_p(s: Any, mts: dict[str, bool]) -> bool:
    return (al_or(xal_t9c_scalar_ty_p(s), lambda: al_bool((s in mts))) if stringp(s) else None)

# Field types one struct declaration declares, with a readability flag: an unreadable field spec leaves the
# whole declaration unmodelled rather than modelled with a guessed field.
# local
def xal_t9c_mts_sfields(fs: Any, acc: list[Any]) -> tuple[bool, Any]:
    if (fs is None):
        return cons(True, reverse(acc))
    elif (pairp(fs) and pairp(head(fs)) and pairp(head(head(fs)))):
        inner = xal_t9c_mts_sfields(head(fs), None)
        if (head(inner) is None):
            return cons(None, None)
        else:
            rest = xal_t9c_mts_sfields(tail(fs), None)
            if (head(rest) is None):
                return cons(None, None)
            else:
                return cons(True, xal_append_fast(reverse(acc), xal_append_fast(tail(inner), tail(rest))))
    elif (not (pairp(fs) and
        pairp(head(fs)) and
        al_truthy(xal_proper_list_p(head(fs))) and
        (xal_proper_list_len(head(fs)) >= 2) and
        symbolp(head(head(fs))) and
        (not (head(head(fs)) is None)))):
        return cons(None, None)
    else:
        return xal_t9c_mts_sfields(tail(fs), cons(xal_t21a_strip_ntbase(nth(1, head(fs))), acc))

# Flattens a grouped field list into the flat `(name type ...)` specs the operation tables index.
# local
def xal_t9c_flat_fields(fs: Any, acc: list[Any]) -> list[Any]:
    if (not pairp(fs)):
        return reverse(acc)
    elif (pairp(head(fs)) and pairp(head(head(fs)))):
        return xal_t9c_flat_fields(tail(fs), xal_rev_append(xal_t9c_flat_fields(head(fs), None), acc))
    else:
        return xal_t9c_flat_fields(tail(fs), cons(xal_t21a_flat_field(head(fs)), acc))

# Field types of every variant of one data declaration, with the same readability flag.
# local
def xal_t9c_mts_dfields(vars: Any, acc: list[Any]) -> tuple[bool, Any]:
    if (vars is None):
        return cons(True, acc)
    elif (symbolp(head(vars)) and (not (head(vars) is None)) and (not al_eq(head(vars), True))):
        return xal_t9c_mts_dfields(tail(vars), acc)
    elif (pairp(head(vars)) and
        al_truthy(xal_proper_list_p(head(vars))) and
        symbolp(head(head(vars))) and
        (not (head(head(vars)) is None))):
        r = xal_t9c_mts_sfields(tail(head(vars)), None)
        if (head(r) is None):
            return cons(None, None)
        else:
            return xal_t9c_mts_dfields(tail(vars), xal_append_fast(acc, tail(r)))
    else:
        return cons(None, None)

# Candidate declared types with their field types, in declaration order. A parameterized header or an
# unreadable field shape is left out, so such a type is never modelled and every impl on it fails closed.
# local
def xal_t9c_mts_cands(forms: Any, acc: dict[str, Any], order: list[str]) -> tuple[Any, Any]:
    if (not pairp(forms)):
        return cons(acc, reverse(order))
    else:
        f = head(forms)
        hn = xal_t9c_head(f)
        nm = (
            head(tail(f))
            if (pairp(f) and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None)) and
                (not al_eq(head(tail(f)), True)))
            else None
        )
        r = (cons(None, None) if (nm is None) else (xal_t9c_mts_sfields(tail(tail(f)), None) if (al_equal(hn, "struct") or al_equal(hn, "defstruct")) else (xal_t9c_mts_dfields(tail(tail(f)), None) if al_equal(hn, "data") else cons(None, None))))
        if (head(r) is None):
            return xal_t9c_mts_cands(tail(forms), acc, order)
        else:
            return xal_t9c_mts_cands(tail(forms), map_put(acc, string_downcase(str(nm)), tail(r)), cons(string_downcase(str(nm)), order))

# True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
# local
def xal_t9c_mts_fields_ok_p(tys: Any, cur: dict[str, bool]) -> bool:
    if (tys is None):
        return True
    elif (not (symbolp(head(tys)) and
        (not (head(tys) is None)) and
        (not al_eq(head(tys), True)) and
        al_truthy((
            lambda s:
                al_or(xal_t9c_scalar_ty_p(s), lambda: al_bool((s in cur)))
        )(string_downcase(str(head(tys))))))):
        return None
    else:
        return xal_t9c_mts_fields_ok_p(tail(tys), cur)

# One removal round over the surviving set, dropping every type that declares an unmodelled field type.
# local
def xal_t9c_mts_round(keys: list[str], cands: dict[str, Any], cur: dict[str, bool], acc: dict[str, bool]) -> dict[str, bool]:
    if (keys is None):
        return acc
    else:
        return xal_t9c_mts_round(tail(keys), cands, cur, (
            map_put(acc, head(keys), True)
            if al_truthy(xal_t9c_mts_fields_ok_p(al_map_get_or(cands, head(keys), None), cur))
            else acc
        ))

# Greatest fixpoint of the removal round: one unmodelled field (a float, a container, an unknown name)
# removes its owner and every type that reaches it, while recursive declarations of modelled fields survive.
# local
def xal_t9c_mts_fix(cands: dict[str, Any], cur: dict[str, bool], fuel: int) -> dict[str, bool]:
    nxt = xal_t9c_mts_round(map_keys(cur), cands, cur, {})
    if (al_num_eq(al_len(nxt), al_len(cur)) or (fuel <= 0)):
        return nxt
    else:
        return xal_t9c_mts_fix(cands, nxt, al_wrap((fuel - 1)))

# Seeds the fixpoint with every candidate name.
# local
def xal_t9c_mts_seed(keys: list[str], acc: dict[str, bool]) -> dict[str, bool]:
    if (keys is None):
        return acc
    else:
        return xal_t9c_mts_seed(tail(keys), map_put(acc, head(keys), True))

# Keeps the declaration order of the modelled types, so monomorphization order stays deterministic.
# local
def xal_t9c_mts_keep(order: list[str], mts: dict[str, bool], acc: list[str]) -> list[str]:
    if (order is None):
        return reverse(acc)
    elif (head(order) in mts):
        return xal_t9c_mts_keep(tail(order), mts, cons(head(order), acc))
    else:
        return xal_t9c_mts_keep(tail(order), mts, acc)

# Declared struct and data types this extractor models exactly, as a set and in declaration order.
# local
def xal_t9c_mts(forms: Any) -> tuple[Any, Any]:
    cr = xal_t9c_mts_cands(forms, {}, None)
    mts = xal_t9c_mts_fix(head(cr), xal_t9c_mts_seed(tail(cr), {}), xal_proper_list_len(tail(cr)))
    return cons(mts, xal_t9c_mts_keep(tail(cr), mts, None))

# Result types of the accessors and functional updaters one struct declaration generates.
# local
def xal_t9c_sop_fields(nstr: str, nm: Any, fs: Any, tvmap: dict[str, Any], mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (fs is None):
        return acc
    else:
        fnm = string_downcase(str(head(head(fs))))
        fty = xal_t9c_ty_of(nth(1, head(fs)), tvmap, mts)
        return xal_t9c_sop_fields(nstr, nm, tail(fs), tvmap, mts, map_put((acc if (fty is None) else map_put(acc, (nstr + "-" + fnm), fty)), (nstr + "-with-" + fnm), nstr))

# Result types of the operations one data variant generates: its constructor, predicate and accessors.
# local
def xal_t9c_sop_var(nstr: str, v: Any, tvmap: dict[str, Any], mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (symbolp(v) and (not (v is None)) and (not al_eq(v, True))):
        return map_put(map_put(acc, string_downcase(str(v)), nstr), (string_downcase(str(v)) + "-p"), "bool")
    else:
        vstr = string_downcase(str(head(v)))
        return xal_t9c_sop_vfields(vstr, xal_t9c_flat_fields(tail(v), None), tvmap, mts, map_put(map_put(acc, vstr, nstr), (vstr + "-p"), "bool"))

# Accessor result types of one data variant's fields.
# local
def xal_t9c_sop_vfields(vstr: str, fs: Any, tvmap: dict[str, Any], mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (fs is None):
        return acc
    else:
        fnm = string_downcase(str(head(head(fs))))
        fty = xal_t9c_ty_of(nth(1, head(fs)), tvmap, mts)
        return xal_t9c_sop_vfields(vstr, tail(fs), tvmap, mts, (acc if (fty is None) else map_put(acc, (vstr + "-" + fnm), fty)))

# Result types of every operation the readable struct and data declarations generate, so a trait call on a
# field read or on a freshly constructed record resolves at the type the compiler gives it.
# local
def xal_t9c_sops(forms: Any, mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        hn = xal_t9c_head(f)
        nm = (
            head(tail(f))
            if (pairp(f) and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None)) and
                (not al_eq(head(tail(f)), True)))
            else None
        )
        nstr = ("" if (nm is None) else string_downcase(str(nm)))
        if (nm is None):
            return xal_t9c_sops(tail(forms), mts, acc)
        elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
            r = xal_t9c_mts_sfields(tail(tail(f)), None)
            if (head(r) is None):
                return xal_t9c_sops(tail(forms), mts, acc)
            else:
                return xal_t9c_sops(tail(forms), mts, xal_t9c_sop_fields(nstr, nm, xal_t9c_flat_fields(tail(tail(f)), None), {}, mts, map_put(map_put(acc, string_downcase(str(xal_struct_op_sym_make(nm))), nstr), (nstr + "-p"), "bool")))
        elif al_equal(hn, "data"):
            r = xal_t9c_mts_dfields(tail(tail(f)), None)
            if (head(r) is None):
                return xal_t9c_sops(tail(forms), mts, acc)
            else:
                return xal_t9c_sops(tail(forms), mts, xal_t9c_sop_vars(nstr, tail(tail(f)), mts, map_put(acc, (nstr + "-p"), "bool")))
        else:
            return xal_t9c_sops(tail(forms), mts, acc)

# Walks every variant of one data declaration.
# local
def xal_t9c_sop_vars(nstr: str, vars: Any, mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (vars is None):
        return acc
    else:
        return xal_t9c_sop_vars(nstr, tail(vars), mts, xal_t9c_sop_var(nstr, head(vars), {}, mts, acc))

# Declared parameters of every plain (non-parameterized) def and of the constructors, accessors and updaters the
# readable struct and data declarations generate, one `(type . annotation)` pair per parameter (an untyped one is
# `(nil . nil)`), so a generic body cannot pass a value of a caller type variable where one declares a concrete type.
# local
def xal_t9c_psigs(forms: Any, mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        hn = xal_t9c_head(f)
        nm = (
            head(tail(f))
            if (pairp(f) and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None)) and
                (not al_eq(head(tail(f)), True)))
            else None
        )
        nstr = ("" if (nm is None) else string_downcase(str(nm)))
        if (nm is None):
            return xal_t9c_psigs(tail(forms), mts, acc)
        elif ((al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")) and
            pairp(tail(tail(f)))):
            return xal_t9c_psigs(tail(forms), mts, map_put(acc, nstr, xal_t9c_psig_params(nth(2, f), mts, None)))
        elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
            fs = xal_t9c_flat_fields(tail(tail(f)), None)
            self = cons(nstr, nm)
            return xal_t9c_psigs(tail(forms), mts, xal_t9c_psig_sfields(nstr, self, fs, mts, map_put(map_put(acc, ("make-" + nstr), xal_t9c_psig_params(fs, mts, None)), string_downcase(str(xal_struct_op_sym_make(nm))), xal_t9c_psig_params(fs, mts, None))))
        elif al_equal(hn, "data"):
            return xal_t9c_psigs(tail(forms), mts, xal_t9c_psig_vars(cons(nstr, nm), tail(tail(f)), mts, acc))
        else:
            return xal_t9c_psigs(tail(forms), mts, acc)

# `(type . annotation)` pairs of one parameter or field list, in order.
# local
def xal_t9c_psig_params(ps: Any, mts: dict[str, bool], acc: list[Any]) -> list[Any]:
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xal_t9c_psig_params(tail(ps), mts, cons(
            (
                cons(xal_t9c_ty_of(nth(1, p), {}, mts), nth(1, p))
                if (pairp(p) and pairp(tail(p)) and symbolp(head(p)))
                else cons(None, None)
            ),
            acc
        ))

# Accessor and updater parameters of one struct's fields: `<s>-<f>` takes the struct, `<s>-with-<f>` the struct and
# the field's type.
# local
def xal_t9c_psig_sfields(nstr: str, self: Any, fs: Any, mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(fs)):
        return acc
    else:
        fd = head(fs)
        ok = (pairp(fd) and (pairp(tail(fd)) and (symbolp(head(fd)) and al_bool((not (head(fd) is None))))))
        fnm = (string_downcase(str(head(fd))) if al_truthy(ok) else "")
        return xal_t9c_psig_sfields(nstr, self, tail(fs), mts, (
            acc
            if (not al_truthy(ok))
            else map_put(map_put(acc, (nstr + "-" + fnm), [self]), (nstr + "-with-" + fnm), [self, cons(xal_t9c_ty_of(nth(1, fd), {}, mts), nth(1, fd))])
        ))

# Constructor and accessor parameters of every variant of one data declaration: a variant constructor takes its
# fields and a field accessor `<v>-<f>` the data type.
# local
def xal_t9c_psig_vars(self: Any, vars: Any, mts: dict[str, bool], acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(vars)):
        return acc
    else:
        v = head(vars)
        return xal_t9c_psig_vars(self, tail(vars), mts, (
            (
                lambda vstr:
                    (
                        lambda fs:
                            xal_t9c_psig_vfields(vstr, self, fs, map_put(acc, vstr, xal_t9c_psig_params(fs, mts, None)))
                    )(xal_t9c_flat_fields(tail(v), None))
            )(string_downcase(str(head(v))))
            if (pairp(v) and symbolp(head(v)) and (not (head(v) is None)))
            else acc
        ))

# Field accessor parameters `<v>-<f>` of one data variant.
# local
def xal_t9c_psig_vfields(vstr: str, self: Any, fs: Any, acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(fs)):
        return acc
    else:
        return xal_t9c_psig_vfields(vstr, self, tail(fs), (
            map_put(acc, (vstr + "-" + string_downcase(str(head(head(fs))))), [self])
            if (pairp(head(fs)) and symbolp(head(head(fs))) and (not (head(head(fs)) is None)))
            else acc
        ))

# Carries the declaration-generated operation types into the return-type table, never over a type a
# definition of the same name already supplied.
# local
def xal_t9c_defret_sops(keys: list[str], sops: dict[str, Any], acc: dict[str, Any]) -> dict[str, Any]:
    if (keys is None):
        return acc
    else:
        return xal_t9c_defret_sops(tail(keys), sops, (
            map_put(acc, head(keys), sops.get(head(keys)))
            if (al_map_get_or(acc, head(keys), None) is None)
            else acc
        ))

# Collects all binder names from a parameter or `bind` list so shadowing checks can reject colliding locals.
# local
def xal_t9c_binder_names(ps: Any, acc: list[Any]) -> list[Any]:
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xal_t9c_binder_names(tail(ps), (cons(head(p), acc) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else (cons(p, acc) if (symbolp(p) and (not (p is None))) else acc)))

# Collects every symbol in a pattern tree so `match` arms cannot shadow trait methods or constrained generics.
# local
def xal_t9c_pat_names(stk: list[Any], acc: list[Any]) -> list[Any]:
    if (stk is None):
        return acc
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        return xal_t9c_pat_names(tail(stk), cons(head(stk), acc))
    elif pairp(head(stk)):
        return xal_t9c_pat_names(cons(caar(stk), cons(cdar(stk), tail(stk))), acc)
    else:
        return xal_t9c_pat_names(tail(stk), acc)

# Refuses any local binder that shadows a trait method or constrained generic name, preventing silent mis-dispatch
# into an impl when runtime calls would resolve to the local binding instead.
# local
def xal_t9c_check_shadow(names: list[Any], ctx: list[Any]) -> XalRespair:
    if (names is None):
        return cons(True, True)
    else:
        nm = head(names)
        if (not (symbolp(nm) and (not (nm is None)))):
            return xal_t9c_check_shadow(tail(names), ctx)
        else:
            low = string_downcase(str(nm))
            if (low in al_at(ctx, 0)):
                return cons(None, ("Trait error: binder " + low + " may not shadow trait method " + low))
            elif (low in al_at(ctx, 3)):
                return cons(None, ("Trait error: binder " + low + " may not shadow constrained generic " + low))
            else:
                return xal_t9c_check_shadow(tail(names), ctx)

# Clears every symbol a pattern or binder list can bind: this pass types only a def's own parameters and
# `let` binders, so a shadowed name must lose its declared type rather than keep a stale one.
# local
def xal_t9c_clear_pat(stk: list[Any], env: dict[str, Any]) -> dict[str, Any]:
    if (stk is None):
        return env
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        return xal_t9c_clear_pat(tail(stk), map_put(env, string_downcase(str(head(stk))), None))
    elif pairp(head(stk)):
        return xal_t9c_clear_pat(cons(caar(stk), cons(cdar(stk), tail(stk))), env)
    else:
        return xal_t9c_clear_pat(tail(stk), env)

# Seeds a def body's static type environment from its typed or refined parameters; untyped ones stay unknown.
# local
def xal_t9c_param_env(ps: Any, tvmap: dict[str, Any], mts: dict[str, bool], env: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        if (pairp(p) and
            al_truthy(xal_proper_list_p(p)) and
            al_truthy((lambda n: (al_bool(al_num_eq(n, 2)) or al_bool(al_num_eq(n, 3))))(xal_proper_list_len(p))) and
            symbolp(head(p)) and
            (not (head(p) is None))):
            return xal_t9c_param_env(tail(ps), tvmap, mts, map_put(env, string_downcase(str(head(p))), xal_t9c_ty_of(nth(1, p), tvmap, mts)))
        elif (symbolp(p) and (not (p is None))):
            return xal_t9c_param_env(tail(ps), tvmap, mts, map_put(env, string_downcase(str(p)), None))
        else:
            return xal_t9c_param_env(tail(ps), tvmap, mts, env)

# Rewrites a call's arguments, returning the rewritten list together with their inferred static types.
# local
def xal_t9c_rw_args(xs: Any, env: dict[str, Any], ctx: list[Any], aacc: list[Any], tacc: list[Any]) -> XalRespair:
    if (not pairp(xs)):
        return cons(True, [reverse(aacc), reverse(tacc)])
    else:
        return xal_let_ok(
            (r(xal_t9c_rw(head(xs), env, ctx)))(),
            xal_t9c_rw_args(tail(xs), env, ctx, cons(al_at(r, 0), aacc), cons(al_at(r, 1), tacc))
        )

# Rewrites every expression of a form list under one environment, preserving order and any dotted tail.
# local
def xal_t9c_rw_list(xs: Any, env: dict[str, Any], ctx: list[Any], acc: list[Any]) -> XalRespair:
    if (xs is None):
        return cons(True, reverse(acc))
    elif (not pairp(xs)):
        return cons(True, xal_rev_append(acc, xs))
    else:
        return xal_let_ok(
            (r(xal_t9c_rw(head(xs), env, ctx)))(),
            xal_t9c_rw_list(tail(xs), env, ctx, cons(al_at(r, 0), acc))
        )

# True when every inferred argument type in `tys` is `"i64"`.
# local
def xal_t9c_all_i64_tys_p(tys: list[Any]) -> bool:
    if (tys is None):
        return True
    elif (not al_equal(head(tys), "i64")):
        return None
    else:
        return xal_t9c_all_i64_tys_p(tail(tys))

# Infers the static result type of a plain call to a total builtin or declared def, returning nil when unknown.
# `string-length` and `char-code` stay unknown: the compiler's resolver does not type them as receivers either. Inside
# a generic body (`'check` mode), operand-typed builtins (`fx*`, `<`/`>`/`<=`/`>=`, `cat`/`string-append`) and plain
# defs or struct/data ops with non-`any` parameters stay unknown if any required operand has unknown type, since that
# operand may hide a caller type variable (for example `(car (list x))`) that the compiler rejects there.
# local
def xal_t9c_plain_ret_ty(hn: str, atys: list[Any], ctx: list[Any]) -> Any:
    dr = al_map_get_or(al_at(ctx, 4), hn, None)
    chk = al_eq(al_at(ctx, 6), sym("check"))
    if (not (dr is None)):
        if (al_truthy(chk) and
            (hn in al_at(ctx, 8)) and
            (not al_truthy(xal_t9c_psig_all_known_p((al_at(ctx, 8)).get(hn), atys)))):
            return None
        else:
            return dr
    elif (al_equal(hn, "car") and al_num_eq(xal_proper_list_len(atys), 1)):
        return xal_t9c_car_ty(head(atys))
    elif (al_equal(hn, "cdr") and al_num_eq(xal_proper_list_len(atys), 1)):
        return xal_t9c_cdr_ty(head(atys))
    elif ((al_equal(hn, "at") or al_equal(hn, "vec-ref")) and al_num_eq(xal_proper_list_len(atys), 2)):
        return xal_t9c_vec_elem_ty(head(atys))
    elif (al_equal(hn, "fx+") or
        al_equal(hn, "fx-") or
        al_equal(hn, "fx*") or
        al_equal(hn, "fxand") or
        al_equal(hn, "fxor") or
        al_equal(hn, "fxxor") or
        al_equal(hn, "fxshl") or
        al_equal(hn, "fxshr") or
        al_equal(hn, "fxmulhi")):
        if (al_truthy(chk) and (not al_truthy(xal_t9c_all_known_p(atys)))):
            return None
        else:
            return "i64"
    elif al_equal(hn, "len"):
        return "i64"
    elif ((al_equal(hn, "+") or al_equal(hn, "-") or al_equal(hn, "*")) and
        pairp(atys) and
        al_truthy(xal_t9c_all_i64_tys_p(atys))):
        return "i64"
    elif (al_equal(hn, "not") or
        al_equal(hn, "null") or
        al_equal(hn, "=") or
        al_equal(hn, "equal") or
        al_equal(hn, "eq")):
        return "bool"
    elif (al_equal(hn, "<") or
        al_equal(hn, ">") or
        al_equal(hn, "<=") or
        al_equal(hn, ">=") or
        al_equal(hn, "fx=") or
        al_equal(hn, "fx<") or
        al_equal(hn, "fx>") or
        al_equal(hn, "fx<=") or
        al_equal(hn, "fx>=")):
        if (al_truthy(chk) and (not al_truthy(xal_t9c_all_known_p(atys)))):
            return None
        else:
            return "bool"
    elif al_equal(hn, "str"):
        return "str"
    elif (al_equal(hn, "cat") or al_equal(hn, "string-append")):
        if (al_truthy(chk) and (not al_truthy(xal_t9c_all_known_p(atys)))):
            return None
        else:
            return "str"
    elif (al_equal(hn, "if") and al_num_eq(xal_proper_list_len(atys), 3)):
        return xal_t9c_join_ty(nth(1, atys), nth(2, atys))
    elif (al_equal(hn, "progn") and pairp(atys)):
        return nth(al_wrap((xal_proper_list_len(atys) - 1)), atys)
    elif al_equal(hn, "list"):
        return xal_t9c_lit_ty("list-lit", atys)
    elif al_equal(hn, "vec"):
        return xal_t9c_lit_ty("vec-lit", atys)
    elif (al_equal(hn, "cons") and al_num_eq(xal_proper_list_len(atys), 2)):
        return xal_t9c_cons_lit_ty(head(atys), nth(1, atys))
    elif (al_equal(hn, "reverse") and al_num_eq(xal_proper_list_len(atys), 1)):
        return xal_t9c_as_lit_ty("list", head(atys))
    elif (al_equal(hn, "append") and pairp(atys)):
        return xal_t9c_append_lit_ty(atys, ["list-lit"])
    else:
        return None

# True when no inferred type in `tys` is unknown.
# local
def xal_t9c_all_known_p(tys: list[Any]) -> bool:
    if (tys is None):
        return True
    elif (head(tys) is None):
        return None
    else:
        return xal_t9c_all_known_p(tail(tys))

# Type of an `if` whose branches have types `t1` and `t2`: their common type, or the literal form of a list or
# vector both branches are (a declared `(list T)` joins a `(list ...)` literal of T, or nil, as `("list-lit" T)`).
# local
def xal_t9c_join_ty(t1: Any, t2: Any) -> Any:
    if ((not (t1 is None)) and al_equal(t1, t2)):
        return t1
    elif ((t1 is None) or (t2 is None)):
        return None
    else:
        l1 = xal_t9c_as_lit_ty("list", t1)
        l2 = xal_t9c_as_lit_ty("list", t2)
        v1 = xal_t9c_as_lit_ty("vec", t1)
        v2 = xal_t9c_as_lit_ty("vec", t2)
        if ((not (l1 is None)) and (not (l2 is None))):
            return xal_t9c_meet_lit_ty(l1, l2)
        elif ((not (v1 is None)) and (not (v2 is None))):
            return xal_t9c_meet_lit_ty(v1, v2)
        else:
            return None

# Literal form `("list-lit" ...)` (or `("vec-lit" ...)` for `kind` "vec") of a declared or literal container type of
# that kind, else nil.
# local
def xal_t9c_as_lit_ty(kind: str, ty: Any) -> Any:
    h = xal_t9c_cty_head(ty)
    lit = (kind + "-lit")
    if al_equal(h, lit):
        return ty
    elif (al_equal(h, kind) and al_num_eq(xal_proper_list_len(ty), 2)):
        return [lit, nth(1, ty)]
    else:
        return None

# Common literal type of two literal container types of one kind: an empty literal takes the other's element type,
# equal element types are kept, and different ones are unknown.
# local
def xal_t9c_meet_lit_ty(a: Any, b: Any) -> Any:
    if (tail(a) is None):
        return b
    elif (tail(b) is None):
        return a
    elif al_equal(nth(1, a), nth(1, b)):
        return a
    else:
        return None

# Type of `(append l ...)`: the literal list type every argument shares, or nil when one is not a list of the
# common element type.
# local
def xal_t9c_append_lit_ty(tys: list[Any], acc: Any) -> Any:
    if (tys is None):
        return acc
    else:
        l = xal_t9c_as_lit_ty("list", head(tys))
        if (l is None):
            return None
        else:
            m = xal_t9c_meet_lit_ty(acc, l)
            if (m is None):
                return None
            else:
                return xal_t9c_append_lit_ty(tail(tys), m)

# Literal container type `(head T)` when every element type is the one named type T, `(head)` when there are no
# elements, else nil (unknown).
# local
def xal_t9c_lit_ty(head_2: str, atys: list[Any]) -> Any:
    if (atys is None):
        return [head_2]
    elif (stringp(head(atys)) and al_truthy(xal_t9c_all_ty_p(tail(atys), head(atys)))):
        return [head_2, head(atys)]
    else:
        return None

# True when every type in `tys` is the named type `ty`.
# local
def xal_t9c_all_ty_p(tys: list[Any], ty: str) -> bool:
    if (tys is None):
        return True
    elif (not al_equal(head(tys), ty)):
        return None
    else:
        return xal_t9c_all_ty_p(tail(tys), ty)

# Type of `(cons e l)`: a literal list of e's named type when l is a list (literal or declared) of that type or the
# empty literal, a literal pair `("pair-lit" E L)` when l has a known non-list type, else nil (unknown).
# local
def xal_t9c_cons_lit_ty(ety: Any, lty: Any) -> Any:
    h = xal_t9c_cty_head(lty)
    if ((ety is None) or (lty is None)):
        return None
    elif (al_equal(h, "list") or al_equal(h, "list-lit")):
        if (not stringp(ety)):
            return None
        elif (al_equal(h, "list-lit") and (tail(lty) is None)):
            return ["list-lit", ety]
        elif al_equal(nth(1, lty), ety):
            return ["list-lit", ety]
        else:
            return None
    else:
        return ["pair-lit", ety, lty]

# Collects def parameters whose static type is a runtime-guarded non-callable scalar (`i64` or `str`; never `bool`,
# container elements, or local bindings), used solely to restrict `xal-t9c-fold-functionp-p` to sound cases.
# local
def xal_t9c_guarded_params(ps: Any, tvmap: dict[str, Any], mts: dict[str, bool], acc: dict[str, bool]) -> dict[str, bool]:
    if (not pairp(ps)):
        return acc
    else:
        p = head(ps)
        if (pairp(p) and
            al_truthy(xal_proper_list_p(p)) and
            al_truthy((lambda n: (al_bool(al_num_eq(n, 2)) or al_bool(al_num_eq(n, 3))))(xal_proper_list_len(p))) and
            symbolp(head(p)) and
            (not (head(p) is None))):
            ty = xal_t9c_ty_of(nth(1, p), tvmap, mts)
            return xal_t9c_guarded_params(tail(ps), tvmap, mts, (
                map_put(acc, string_downcase(str(head(p))), True)
                if (al_equal(ty, "i64") or al_equal(ty, "str"))
                else acc
            ))
        else:
            return xal_t9c_guarded_params(tail(ps), tvmap, mts, acc)

# True when any top-level, module, or progn declaration introduces a macro or name matching `target`.
# local
def xal_t9c_macro_or_progn_defines_p(forms: Any, target: str) -> bool:
    if (not pairp(forms)):
        return None
    else:
        f = head(forms)
        hn = xal_t9c_head(f)
        hdr = (head(tail(f)) if (pairp(f) and pairp(tail(f))) else None)
        nm = (hdr if (symbolp(hdr) and (not (hdr is None)) and (not al_eq(hdr, True))) else (head(hdr) if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))) else None))
        if (al_equal(hn, "defmacro") and (not (nm is None)) and al_equal(string_downcase(str(nm)), target)):
            return True
        elif al_equal(hn, "module"):
            return al_or(
                xal_t9c_macro_or_progn_defines_p(tail(tail(f)), target),
                lambda: xal_t9c_macro_or_progn_defines_p(tail(forms), target)
            )
        elif al_equal(hn, "progn"):
            pr = xal_t9c_decl_names(tail(f), {})
            return (
                True
                if (head(pr) is None)
                else (
                    True
                    if (target in tail(pr))
                    else al_or(
                        xal_t9c_macro_or_progn_defines_p(tail(f), target),
                        lambda: xal_t9c_macro_or_progn_defines_p(tail(forms), target)
                    )
                )
            )
        else:
            return xal_t9c_macro_or_progn_defines_p(tail(forms), target)

# Replaces slot 10 (the runtime-guarded scalar parameter set) in T9C rewrite context `ctx`.
# local
def xal_t9c_with_guarded(ctx: list[Any], gp: dict[str, bool]) -> list[Any]:
    return [
        al_at(ctx, 0),
        al_at(ctx, 1),
        al_at(ctx, 2),
        al_at(ctx, 3),
        al_at(ctx, 4),
        al_at(ctx, 5),
        al_at(ctx, 6),
        al_at(ctx, 7),
        al_at(ctx, 8),
        al_at(ctx, 9),
        gp,
        al_at(ctx, 11)
    ]

# Deletes every symbol name in `names` from guarded-parameter map `gp`.
# local
def xal_t9c_del_guarded(names: list[Any], gp: dict[str, bool]) -> dict[str, bool]:
    if ((names is None) or al_num_eq(al_len(gp), 0)):
        return gp
    else:
        nm = head(names)
        return xal_t9c_del_guarded(tail(names), (map_del(gp, string_downcase(str(nm))) if (symbolp(nm) and (not (nm is None))) else gp))

# Drops shadowed binder names from slot 10 of `ctx`, returning `ctx` unchanged in O(1) when no guarded params remain.
# local
def xal_t9c_drop_guarded(names: list[Any], ctx: list[Any]) -> list[Any]:
    gp = al_at(ctx, 10)
    if ((names is None) or al_num_eq(al_len(gp), 0)):
        return ctx
    else:
        return xal_t9c_with_guarded(ctx, xal_t9c_del_guarded(names, gp))

# Folds functionp only when unshadowed globally and locally on a runtime-guarded scalar def parameter (`i64` or `str`).
# local
def xal_t9c_fold_functionp_p(hn: str, args: Any, arg_types: list[Any], env: dict[str, Any], ctx: list[Any]) -> bool:
    return (
        (
            (
                al_equal(hn, "functionp") and
                (
                    al_bool((not (hn in env))) and
                    (
                        al_bool((not (hn in al_at(ctx, 8)))) and
                        (
                            pairp(args) and
                            (
                                al_bool((tail(args) is None)) and
                                (
                                    symbolp(head(args)) and
                                    (
                                        al_bool((not (head(args) is None))) and
                                        al_bool((string_downcase(str(head(args))) in al_at(ctx, 10)))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(al_at(ctx, 11))
            else None
        )
        if al_eq(al_at(ctx, 6), sym("rw"))
        else None
    )

# Rewrites an ordinary call or special form, inferring concrete scalar types from known defs, `if`, and total builtins.
# Inside a generic body (`'check` mode) a named call's arguments are first checked by `xal-t9c-check-plain-args`.
# local
def xal_t9c_rw_plain(e: Any, hn: str, env: dict[str, Any], ctx: list[Any]) -> XalRespair:
    return xal_let_ok(
        (hr((cons(True, [head(e), None]) if symbolp(head(e)) else xal_t9c_rw(head(e), env, ctx))))(
            ar(xal_t9c_rw_args(tail(e), env, ctx, None, None)),
            _ck(
                (
                    xal_t9c_check_plain_args(hn, al_at(ar, 1), ctx)
                    if (al_eq(al_at(ctx, 6), sym("check")) and symbolp(head(e)) and (not (hn in env)))
                    else cons(True, True)
                )
            )
        ),
        (
            cons(True, [None, "bool"])
            if al_truthy(xal_t9c_fold_functionp_p(hn, al_at(ar, 0), al_at(ar, 1), env, ctx))
            else cons(True, [cons(al_at(hr, 0), al_at(ar, 0)), xal_t9c_plain_ret_ty(hn, al_at(ar, 1), ctx)])
        )
    )

