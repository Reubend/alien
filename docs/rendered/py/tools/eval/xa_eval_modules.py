# [Alien pure view (python) | 214 fns, 0 structs | 0 effectful]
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

# ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
# whose result reaches a macro result) can become part of an expansion ----
# fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
# not positively know to be consumed as data). The only constructs that stop the flow are listed in
# xae-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
# the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
# templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
# set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
# Identifies data-consuming primitives (comparisons, predicates, math, string builders) that halt template flow.
def xae_mfl_consume_p(hn):
    return (
        al_equal(hn, "equal") or
        (
            al_equal(hn, "eq") or
            (
                al_equal(hn, "null") or
                (
                    al_equal(hn, "not") or
                    (
                        al_equal(hn, "pairp") or
                        (
                            al_equal(hn, "symbolp") or
                            (
                                al_equal(hn, "numberp") or
                                (
                                    al_equal(hn, "stringp") or
                                    (
                                        al_equal(hn, "atom") or
                                        (
                                            al_equal(hn, "length") or
                                            (
                                                al_equal(hn, "len") or
                                                (
                                                    al_equal(hn, "has") or
                                                    (
                                                        al_equal(hn, "map-has") or
                                                        (
                                                            al_equal(hn, "str") or
                                                            (
                                                                al_equal(hn, "cat") or
                                                                (
                                                                    al_equal(hn, "format-sexp") or
                                                                    (
                                                                        al_equal(hn, "error") or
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
                                                                                                al_equal(hn, "+") or
                                                                                                (
                                                                                                    al_equal(hn, "-") or
                                                                                                    (
                                                                                                        al_equal(hn, "*") or
                                                                                                        (
                                                                                                            al_equal(hn, "/") or
                                                                                                            (
                                                                                                                al_equal(hn, "mod") or
                                                                                                                (
                                                                                                                    al_equal(hn, "fx=") or
                                                                                                                    (
                                                                                                                        al_equal(hn, "fx<") or
                                                                                                                        (
                                                                                                                            al_equal(hn, "fx>") or
                                                                                                                            (al_equal(hn, "fx<=") or (al_equal(hn, "fx>=") or (al_equal(hn, "fx+") or al_equal(hn, "fx-"))))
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

# results are (parts of) their arguments: the arguments flow when the call's value does
def xae_mfl_derive_p(hn):
    return (
        al_equal(hn, "car") or
        (
            al_equal(hn, "cdr") or
            (
                al_equal(hn, "cadr") or
                (
                    al_equal(hn, "cddr") or
                    (
                        al_equal(hn, "caar") or
                        (
                            al_equal(hn, "nth") or
                            (
                                al_equal(hn, "first") or
                                (
                                    al_equal(hn, "second") or
                                    (al_equal(hn, "third") or (al_equal(hn, "rest") or al_equal(hn, "last")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Recognizes lookup primitives (assoc, member, map-get, get) whose quoted probe keys are data, not templates.
def xae_mfl_lookup_p(hn):
    return (
        al_equal(hn, "assoc") or
        (al_equal(hn, "member") or (al_equal(hn, "map-get") or al_equal(hn, "get")))
    )

# Pointer-identity membership test used to recognize flow-tagged AST template nodes without structural equality.
def xae_mfl_memq[A](x: A, xs: list[A]) -> bool:
    if (xs is None):
        return None
    elif al_eq(x, head(xs)):
        return True
    else:
        return xae_mfl_memq(x, tail(xs))

# Checks whether a symbol's lowercase name is in the set of flowing variable/helper names.
def xae_mfl_name_in_p(v, fv):
    return (
        symbolp(v) and
        (al_bool((not (v is None))) and al_bool((not (fv.get(string_downcase(str(v))) is None))))
    )

# Checks whether any variable in a bind/mv-let target list (bare or typed pair) is in the flowing-names set.
def xae_mfl_names_in_p(vs, fv):
    if (pairp(vs) is None):
        return None
    elif al_truthy(xae_mfl_name_in_p((head(head(vs)) if pairp(head(vs)) else head(vs)), fv)):
        return True
    else:
        return xae_mfl_names_in_p(tail(vs), fv)

# Recognizes (quote ...) AST nodes during macro template flow analysis.
def xae_mfl_quote_form_p(x):
    return (
        pairp(x) and
        (symbolp(head(x)) and (al_equal(string_downcase(str(head(x))), "quote") and pairp(tail(x))))
    )

# Recognizes quoted def/defun/def-/defun-local/defmacro keywords so emitted definition names stay use-site local.
def xae_mfl_definer_quote_p(x):
    return (
        (
            (
                lambda s:
                    (
                        al_equal(s, "def") or
                        (
                            al_equal(s, "defun") or
                            (al_equal(s, "def-") or (al_equal(s, "defun-local") or al_equal(s, "defmacro")))
                        )
                    )
            )(string_downcase(str(nth(1, x))))
            if symbolp(nth(1, x))
            else None
        )
        if al_truthy(xae_mfl_quote_form_p(x))
        else None
    )

# Mutual-recursion helper dispatching sub-expression flow analysis to xae-mfl-expr.
def xae_mfl_sub(e, fl, fv, acc):
    return xae_mfl_expr(e, fl, fv, acc)

# Runs flow analysis across every expression in a list with a uniform flowing flag.
def xae_mfl_list(xs, fl, fv, acc):
    if pairp(xs):
        return xae_mfl_list(tail(xs), fl, fv, xae_mfl_sub(head(xs), fl, fv, acc))
    else:
        return acc

# lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
# a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
# plain probe, so it is not a template and the helpers building it keep their run-time values
# Recognizes non-quote call expressions when detecting computed lookup tables probed by quoted keys.
def xae_mfl_call_form_p(x):
    return (pairp(x) and (symbolp(head(x)) and al_bool((not al_truthy(xae_mfl_quote_form_p(x))))))

# Checks whether any argument to a lookup call is a quoted probe literal.
def xae_mfl_any_quote_p(xs):
    if (not pairp(xs)):
        return None
    elif al_truthy(xae_mfl_quote_form_p(head(xs))):
        return True
    else:
        return xae_mfl_any_quote_p(tail(xs))

# Analyzes lookup arguments so quoted probes and computed tables probed by quoted keys do not flow as templates.
def xae_mfl_lookup_args_in(xs, fl, qp, fv, acc):
    if pairp(xs):
        return xae_mfl_lookup_args_in(tail(xs), fl, qp, fv, xae_mfl_sub(head(xs), (
            (
                al_bool((not al_truthy(xae_mfl_quote_form_p(head(xs))))) and
                al_bool((not (al_truthy(qp) and al_truthy(xae_mfl_call_form_p(head(xs))))))
            )
            if al_truthy(fl)
            else None
        ), fv, acc))
    else:
        return acc

# Entry wrapper analyzing assoc/member/map-get/get arguments for data-vs-template flow.
def xae_mfl_lookup_args(xs, fl, fv, acc):
    return xae_mfl_lookup_args_in(xs, fl, xae_mfl_any_quote_p(xs), fv, acc)

# (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
def xae_mfl_list_args(xs, fv, acc):
    if (pairp(xs) and al_truthy(xae_mfl_definer_quote_p(head(xs))) and pairp(tail(xs))):
        return xae_mfl_list(tail(tail(xs)), True, fv, xae_mfl_sub(nth(1, xs), al_bool((not al_truthy(xae_mfl_quote_form_p(nth(1, xs))))), fv, acc))
    else:
        return xae_mfl_list(xs, True, fv, acc)

# Pushes elements of a quasiquoted vector onto the macro-hygiene flow worklist at the same nesting depth.
def xae_mfl_push_vec(v, i, depth, stk):
    if (i < 0):
        return stk
    else:
        return xae_mfl_push_vec(v, al_wrap((i - 1)), depth, cons(cons(al_at(v, i), depth), stk))

# Iterative quasiquote walker that propagates flow into depth-0 unquote holes except under quoted holes ',x.
def xae_mfl_qq_loop(stk, fl, fv, acc):
    if (stk is None):
        return acc
    else:
        top = head(stk)
        q = head(top)
        depth = tail(top)
        rem = tail(stk)
        if vecp(q):
            return xae_mfl_qq_loop(xae_mfl_push_vec(q, al_wrap((al_len(q) - 1)), depth, rem), fl, fv, acc)
        elif (pairp(q) is None):
            return xae_mfl_qq_loop(rem, fl, fv, acc)
        else:
            hd = head(q)
            tl = tail(q)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "unquote") or
                    al_equal(string_downcase(str(hd)), "unquote-splicing")) and
                pairp(tl) and
                (tail(tl) is None)):
                if al_equal(depth, 0):
                    return xae_mfl_qq_loop(rem, fl, fv, xae_mfl_sub(head(tl), fl, fv, acc))
                else:
                    return xae_mfl_qq_loop(cons(cons(head(tl), (depth - 1)), rem), fl, fv, acc)
            elif (symbolp(hd) and
                al_equal(string_downcase(str(hd)), "quasiquote") and
                pairp(tl) and
                (tail(tl) is None)):
                return xae_mfl_qq_loop(cons(cons(head(tl), (depth + 1)), rem), fl, fv, acc)
            elif (symbolp(hd) and
                al_equal(string_downcase(str(hd)), "quote") and
                al_equal(depth, 0) and
                pairp(tl) and
                (tail(tl) is None) and
                al_truthy(xae_mtp_hole_p(head(tl)))):
                return xae_mfl_qq_loop(rem, fl, fv, xae_mfl_sub(nth(1, head(tl)), None, fv, acc))
            else:
                return xae_mfl_qq_loop(cons(cons(hd, depth), cons(cons(tl, depth), rem)), fl, fv, acc)

# Analyzes cond clauses treating tests as non-flowing conditions and trailing bodies as flowing with the cond.
def xae_mfl_clauses(cls, fl, fv, acc):
    if (pairp(cls) is None):
        return acc
    else:
        cl = head(cls)
        return xae_mfl_clauses(tail(cls), fl, fv, (acc if (pairp(cl) is None) else (xae_mfl_sub(head(cl), fl, fv, acc) if (pairp(tail(cl)) is None) else xae_mfl_list(tail(cl), fl, fv, xae_mfl_sub(head(cl), None, fv, acc)))))

# Analyzes case/match/recv-match arm bodies while ignoring pattern/key heads.
def xae_mfl_body_clauses(cls, fl, fv, acc):
    if (pairp(cls) is None):
        return acc
    else:
        cl = head(cls)
        return xae_mfl_body_clauses(tail(cls), fl, fv, (xae_mfl_list(tail(cl), fl, fv, acc) if pairp(cl) else acc))

# Propagates flow to a let binding's initializer only if the bound variable itself is in the flowing-names set.
def xae_mfl_let_bnds(bnds, fv, acc):
    if (pairp(bnds) is None):
        return acc
    else:
        b = head(bnds)
        return xae_mfl_let_bnds(tail(bnds), fv, (
            xae_mfl_sub(nth(1, b), xae_mfl_name_in_p((head(head(b)) if pairp(head(b)) else head(b)), fv), fv, acc)
            if (pairp(b) and pairp(tail(b)))
            else acc
        ))

# Records flowing call nodes/callee names and routes argument flow according to consume/derive/lookup/list rules.
def xae_mfl_call(e, hd, hn, tl, fl, fv, acc):
    acc1 = (cons(e, cons(hn, acc)) if (al_truthy(fl) and (not (hd is None))) else acc)
    if al_truthy(xae_mfl_consume_p(hn)):
        return xae_mfl_list(tl, None, fv, acc1)
    elif al_truthy(xae_mfl_derive_p(hn)):
        return xae_mfl_list(tl, fl, fv, acc1)
    elif al_truthy(xae_mfl_lookup_p(hn)):
        return xae_mfl_lookup_args(tl, fl, fv, acc1)
    elif (al_equal(hn, "map-get-or") or al_equal(hn, "get-or")):
        if (pairp(tl) and pairp(tail(tl))):
            acc2 = xae_mfl_lookup_args([head(tl), head(tail(tl))], fl, fv, acc1)
            return xae_mfl_list(tail(tail(tl)), fl, fv, acc2)
        else:
            return xae_mfl_list(tl, fl, fv, acc1)
    elif al_equal(hn, "list"):
        return xae_mfl_list_args(tl, fv, acc1)
    else:
        return xae_mfl_list(tl, True, fv, acc1)

# Core flow-analysis visitor collecting quasiquote/quoted-symbol template nodes and flowing variable/helper names.
def xae_mfl_expr(e, fl, fv, acc):
    if symbolp(e):
        if (al_truthy(fl) and (not (e is None))):
            return cons(string_downcase(str(e)), acc)
        else:
            return acc
    elif (pairp(e) is None):
        return acc
    else:
        hd = head(e)
        tl = tail(e)
        if (symbolp(hd) is None):
            return xae_mfl_list(e, True, fv, acc)
        else:
            hn = string_downcase(str(hd))
            if al_equal(hn, "__xa_vec_lit"):
                return acc
            elif al_equal(hn, "quote"):
                if (al_truthy(fl) and pairp(tl) and symbolp(head(tl)) and (not (head(tl) is None))):
                    return cons(e, acc)
                else:
                    return acc
            elif al_equal(hn, "quasiquote"):
                if (pairp(tl) and (tail(tl) is None)):
                    return xae_mfl_qq_loop([cons(head(tl), 0)], fl, fv, (cons(e, acc) if al_truthy(fl) else acc))
                else:
                    return acc
            elif al_equal(hn, "if"):
                if pairp(tl):
                    return xae_mfl_list(tail(tl), fl, fv, xae_mfl_sub(head(tl), None, fv, acc))
                else:
                    return acc
            elif al_equal(hn, "cond"):
                return xae_mfl_clauses(tl, fl, fv, acc)
            elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
                if pairp(tl):
                    return xae_mfl_list(tail(tl), fl, fv, xae_mfl_let_bnds(head(tl), fv, acc))
                else:
                    return acc
            elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
                if (pairp(tl) and pairp(tail(tl))):
                    return xae_mfl_list(tail(tail(tl)), fl, fv, xae_mfl_sub(nth(1, tl), xae_mfl_names_in_p(head(tl), fv), fv, acc))
                else:
                    return acc
            elif al_equal(hn, "lambda"):
                if pairp(tl):
                    after = tail(tl)
                    body = (
                        tail(tail(after))
                        if (pairp(after) and
                            symbolp(head(after)) and
                            al_equal(string_downcase(str(head(after))), "->") and
                            pairp(tail(after)))
                        else after
                    )
                    return xae_mfl_list(body, fl, fv, acc)
                else:
                    return acc
            elif al_equal(hn, "case"):
                if pairp(tl):
                    return xae_mfl_body_clauses(tail(tl), fl, fv, xae_mfl_sub(head(tl), None, fv, acc))
                else:
                    return acc
            elif al_equal(hn, "match"):
                if pairp(tl):
                    return xae_mfl_body_clauses(tail(tl), fl, fv, xae_mfl_sub(head(tl), True, fv, acc))
                else:
                    return acc
            elif al_equal(hn, "recv-match"):
                return xae_mfl_body_clauses(tl, fl, fv, acc)
            elif (al_equal(hn, "and") or
                al_equal(hn, "or") or
                al_equal(hn, "progn") or
                al_equal(hn, "values") or
                al_equal(hn, "catch-return") or
                al_equal(hn, "return-val") or
                al_equal(hn, "with-arena") or
                al_equal(hn, "future") or
                al_equal(hn, "->>")):
                return xae_mfl_list(tl, fl, fv, acc)
            else:
                return xae_mfl_call(e, hd, hn, tl, fl, fv, acc)

# Analyzes a function/macro body so only the final tail expression flows into its return value.
def xae_mfl_body_loop(xs, fv, acc):
    if (pairp(xs) is None):
        return acc
    elif (pairp(tail(xs)) is None):
        return xae_mfl_sub(head(xs), True, fv, acc)
    else:
        return xae_mfl_body_loop(tail(xs), fv, xae_mfl_sub(head(xs), None, fv, acc))

# body forms of a (def name params [-> ret] [!caps] body...) form
def xae_mfl_def_body(f):
    after = tail(tail(tail(f)))
    hasret = (pairp(after) and (symbolp(head(after)) and al_equal(string_downcase(str(head(after))), "->")))
    after1 = (tail(tail(after)) if al_truthy(hasret) else after)
    hascap = (
        (
            al_or(
                xae_sym_bang_p(head(after1)),
                lambda: (xae_sym_bang_p(head(head(after1))) if pairp(head(after1)) else None)
            )
            if pairp(tail(after1))
            else None
        )
        if pairp(after1)
        else None
    )
    if al_truthy(hascap):
        return tail(after1)
    else:
        return after1

# the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
# helper functions only when some flowing position names them (name in fv)
def xae_mfl_specs(forms, acc):
    if (pairp(forms) is None):
        return reverse(acc)
    else:
        f = head(forms)
        return xae_mfl_specs(tail(forms), (
            (
                lambda hn:
                    (cons([True, "", tail(tail(tail(f)))], acc) if (al_equal(hn, "defmacro") and symbolp(nth(1, f))) else (cons([None, string_downcase(str(xae_def_hdr_name(nth(1, f)))), xae_mfl_def_body(f)], acc) if ((al_equal(hn, "def") or
                            al_equal(hn, "defun") or
                            al_equal(hn, "def-") or
                            al_equal(hn, "defun-local")) and
                        (not (xae_def_hdr_name(nth(1, f)) is None))) else acc))
            )(string_downcase(str(head(f))))
            if (pairp(f) and symbolp(head(f)) and pairp(tail(f)) and pairp(tail(tail(f))))
            else acc
        ))

# Checks whether a module defines at least one defmacro so hygiene flow analysis can be skipped otherwise.
def xae_mfl_has_macro_p(specs):
    if (specs is None):
        return None
    elif al_truthy(head(head(specs))):
        return True
    else:
        return xae_mfl_has_macro_p(tail(specs))

# Runs one flow-analysis pass over all module macros and any helper functions currently marked flowing.
def xae_mfl_pass(specs, fv, acc):
    if (specs is None):
        return acc
    else:
        sp = head(specs)
        return xae_mfl_pass(tail(specs), fv, (
            xae_mfl_body_loop(nth(2, sp), fv, acc)
            if (al_truthy(nth(0, sp)) or (not (fv.get(nth(1, sp)) is None)))
            else acc
        ))

# Adds newly discovered flowing variable and helper names into the fixpoint set fv.
def xae_mfl_grow(acc, fv):
    if (acc is None):
        return fv
    elif (stringp(head(acc)) and (fv.get(head(acc)) is None)):
        return xae_mfl_grow(tail(acc), map_put(fv, head(acc), True))
    else:
        return xae_mfl_grow(tail(acc), fv)

# Filters collected flow-analysis entries down to the pair AST nodes representing hygienic templates.
def xae_mfl_nodes(acc, out):
    if (acc is None):
        return out
    elif pairp(head(acc)):
        return xae_mfl_nodes(tail(acc), cons(head(acc), out))
    else:
        return xae_mfl_nodes(tail(acc), out)

# Iterates flow-analysis passes until the flowing-names set reaches a fixpoint, returning (fv . template-nodes).
def xae_mfl_fix(specs, fv):
    acc = xae_mfl_pass(specs, fv, None)
    nf = xae_mfl_grow(acc, fv)
    if al_eq(nf, fv):
        return cons(fv, xae_mfl_nodes(acc, None))
    else:
        return xae_mfl_fix(specs, nf)

# (flowing-names . template-nodes) of a module body (list of forms)
def xae_mfl_module(forms):
    specs = xae_mfl_specs(forms, None)
    if al_truthy(xae_mfl_has_macro_p(specs)):
        return xae_mfl_fix(specs, {})
    else:
        return cons({}, None)

# ---- scope-aware template walker ----
# Recognizes unary (unquote ...) and (unquote-splicing ...) holes inside a quasiquote template.
def xae_mtp_hole_p(x):
    return (
        (
            (
                (
                    (
                        lambda hn:
                            (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))
                    )(string_downcase(str(head(x))))
                    if (tail(tail(x)) is None)
                    else None
                )
                if pairp(tail(x))
                else None
            )
            if symbolp(head(x))
            else None
        )
        if pairp(x)
        else None
    )

# Rewrites the expression inside an unquote/unquote-splicing hole using the macro's own lexical scope.
def xae_mtp_hole(x, mlex, env):
    return [head(x), xae_mod_rw_expr(nth(1, x), mlex, env)]

# template data / unsupported shapes: nothing is renamed, only unquote holes are processed
def xae_mtp_opaque(f, mlex, env):
    return xae_mod_rw_qq(f, 0, mlex, env)

# Qualifies a free template symbol in the defining module, leaving unknown-prefix slash symbols untouched.
def xae_mtp_sym(s, sc, env):
    nm = string_downcase(str(s))
    sl = xae_mod_last_slash(nm, 0, -1)
    if ((sl >= 0) and ((sl <= 0) or ((al_at(env, 5)).get(al_sub(nm, 0, sl)) is None))):
        return s
    else:
        return xae_mod_rw_sym(s, sc, None, env)

# Records a template-introduced binder (skipping &rest and unquote holes) into the template lexical scope.
def xae_mtp_bind(x, sc):
    s = (head(x) if (pairp(x) and (xae_mtp_hole_p(x) is None)) else x)
    if (symbolp(s) and (not (s is None)) and (not al_equal(string_downcase(str(s)), "&rest"))):
        return map_put(sc, string_downcase(str(s)), True)
    else:
        return sc

# Reverses accumulated template elements onto a possibly dotted tail without losing improper-list shape.
def xae_mtp_rev_onto(acc, tail_2):
    if (acc is None):
        return tail_2
    else:
        return xae_mtp_rev_onto(tail(acc), cons(head(acc), tail_2))

# Mutual-recursion helper dispatching template sub-form rewriting to xae-mtp-expr.
def xae_mtp_sub(f, sc, mlex, env):
    return xae_mtp_expr(f, sc, mlex, env)

# Rewrites a sequence of template expressions while preserving dotted tails and tail unquote holes.
def xae_mtp_list_loop(xs, sc, mlex, env, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xae_mtp_rev_onto(acc, xs)
    elif al_truthy(xae_mtp_hole_p(xs)):
        return xae_mtp_rev_onto(acc, xae_mtp_hole(xs, mlex, env))
    else:
        return xae_mtp_list_loop(tail(xs), sc, mlex, env, cons(xae_mtp_sub(head(xs), sc, mlex, env), acc))

# Rewrites a list of template sub-expressions under the current template and macro lexical scopes.
def xae_mtp_list(xs, sc, mlex, env):
    return xae_mtp_list_loop(xs, sc, mlex, env, None)

# names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
# typed pairs (name type [default]) whose name may be an unquote hole, and unquote holes
def xae_mtp_params_ok(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return None
    elif al_truthy(xae_mtp_hole_p(ps)):
        return True
    else:
        p = head(ps)
        if (symbolp(p) or
            al_truthy(xae_mtp_hole_p(p)) or
            (pairp(p) and
                (symbolp(head(p)) or al_truthy(xae_mtp_hole_p(head(p)))) and
                pairp(tail(p)) and
                al_truthy(xae_proper_list_p(p)) and
                (xae_proper_list_len_loop(p, 0) <= 3))):
            return xae_mtp_params_ok(tail(ps))
        else:
            return None

# Maps xae-mtp-rw-type across compound type arguments inside a hygienic macro template.
def xae_mtp_rw_type_list(xs, mlex, env, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xae_mtp_rw_type_list(tail(xs), mlex, env, cons(xae_mtp_rw_type(head(xs), mlex, env), acc))

# Rewrites a type expression inside a macro template, honoring unquote holes, active generic tparams, and fn effect clauses.
def xae_mtp_rw_type(texpr, mlex, env):
    if (texpr is None):
        return None
    elif al_truthy(xae_mtp_hole_p(texpr)):
        return xae_mtp_hole(texpr, mlex, env)
    elif symbolp(texpr):
        return xae_mod_rw_type(texpr, xae_mod_env_tpset(env), env)
    elif al_truthy(xae_t12_quote_type_p(texpr)):
        return xae_mtp_opaque(texpr, mlex, env)
    elif (al_truthy(xae_t12_refine_shape_p(texpr)) and
        al_truthy(xae_t12_mod_refine_base_p(head(texpr), xae_mod_env_tpset(env), env))):
        return cons(xae_mtp_rw_type(head(texpr), mlex, env), xae_mtp_opaque(tail(texpr), mlex, env))
    elif (pairp(texpr) and al_truthy(xae_proper_list_p(texpr))):
        hd = head(texpr)
        args = tail(texpr)
        if (symbolp(hd) and
            (not (hd is None)) and
            al_truthy((lambda hs: (al_equal(hs, "fn") or al_equal(hs, "function")))(string_downcase(str(hd)))) and
            pairp(args) and
            pairp(tail(args)) and
            ((tail(tail(args)) is None) or (tail(tail(tail(args))) is None))):
            ps = head(args)
            rps = (xae_mtp_hole(ps, mlex, env) if al_truthy(xae_mtp_hole_p(ps)) else (xae_mtp_rw_type_list(ps, mlex, env, None) if (pairp(ps) and al_truthy(xae_proper_list_p(ps))) else xae_mtp_rw_type(ps, mlex, env)))
            rret = xae_mtp_rw_type(head(tail(args)), mlex, env)
            if (tail(tail(args)) is None):
                return [hd, rps, rret]
            else:
                return [hd, rps, rret, xae_mtp_opaque(nth(2, args), mlex, env)]
        else:
            return xae_mtp_rw_type_list(texpr, mlex, env, None)
    else:
        return xae_mtp_opaque(texpr, mlex, env)

# Checks that every type parameter entry in a template generic def header is a non-nil symbol or unquote hole.
def xae_mtp_hdr_tps_ok(tps):
    if (tps is None):
        return True
    elif (pairp(tps) is None):
        return None
    elif ((symbolp(head(tps)) and (not (head(tps) is None))) or al_truthy(xae_mtp_hole_p(head(tps)))):
        return xae_mtp_hdr_tps_ok(tail(tps))
    else:
        return None

# Checks whether a template def header is a valid plain name, unquote hole, or generic (name tp1 ...) list.
def xae_mtp_hdr_ok(hdr):
    return (
        True
        if (symbolp(hdr) and (not (hdr is None)))
        else al_or(
            xae_mtp_hole_p(hdr),
            lambda: (
                (
                    (
                        (
                            xae_mtp_hdr_tps_ok(tail(hdr))
                            if al_truthy((True if (symbolp(head(hdr)) and (not (head(hdr) is None))) else xae_mtp_hole_p(head(hdr))))
                            else None
                        )
                        if pairp(tail(hdr))
                        else None
                    )
                    if al_truthy(xae_proper_list_p(hdr))
                    else None
                )
                if pairp(hdr)
                else None
            )
        )
    )

# Collects literal value type-parameter names (skipping ! effect params) from a template generic def header into a tpset map.
def xae_mtp_hdr_tpset(tps, acc: XaeStrSet) -> XaeStrSet:
    if (pairp(tps) is None):
        return acc
    elif (symbolp(head(tps)) and
        (not (head(tps) is None)) and
        (not al_truthy(xae_sym_bang_p(head(tps))))):
        return xae_mtp_hdr_tpset(tail(tps), map_put(acc, string_downcase(str(head(tps))), True))
    else:
        return xae_mtp_hdr_tpset(tail(tps), acc)

# Rewrites unquote holes inside a generic template def header while leaving literal name and tparams intact.
def xae_mtp_rw_hdr_list(xs, mlex, env, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        return xae_mtp_rw_hdr_list(tail(xs), mlex, env, cons((xae_mtp_hole(x, mlex, env) if al_truthy(xae_mtp_hole_p(x)) else x), acc))

# Rewrites a plain or generic template def header, processing only unquote holes.
def xae_mtp_rw_hdr(hdr, mlex, env):
    if al_truthy(xae_mtp_hole_p(hdr)):
        return xae_mtp_hole(hdr, mlex, env)
    elif pairp(hdr):
        return xae_mtp_rw_hdr_list(hdr, mlex, env, None)
    else:
        return hdr

# Rewrites a template def's -> return type or (T pred) refinement hygienically under the def's tpset and scope. A
# refinement spec, behind `(? ...)` / `(values ...)` or heading a two-element `(T pred)`, goes through
# `xae-mtp-rw-rtype` with `result` in scope, as `xae-mod-rw-ret-sig` and the compiler's `xa-mtp-ret` read it: rewritten
# as a plain type, its module helper stayed bare and called a top-level function of the same name at the use site. A
# compound head is tested before an unquoted `pred`, so `-> ((i64 p (pos-p p)) ,pred)` qualifies `m/pos-p` too, and it
# needs a predicate-shaped `pred` (a call form, a hole or `result` that no type parameter or 0-arity type hides, never a
# quoted datum), as `xae-split-ret-refinement-tp` does. Every predicate sees `result` (`rsc`), also from a `lambda`,
# whose scope lacks it: a module's `(def- result ...)` turned a lambda's `(Pos (< result 10))` into the private
# `m/result`. Behind a hole head `(,ty p0)`, a call form `p0` is a predicate only as the compiler's
# `xa-mtp-ret-refined-p` reads one (`xae-mtp-pred-call-p`), whether or not it mentions `result`, else a type argument
# read with `xae-mtp-rw-rtype`: rewritten as code, `(Box i64)` met a parameter `Box`, `(list i64)` a private `i64`, and
# `(Box Result)` or `(i64 result (pos-p result))` crashed. A record is no `(T pred)`. A container return that is no
# `(T pred)`, including one whose element types reach a spec reading `result` (`xae-t12-mod-ctr-spec-p`), goes through
# `xae-mtp-rw-rtype` too: read as a plain type, `-> (vec (i64 p (pos-p p)))` left the module helper bare.
def xae_mtp_rw_ret(rawret, sc, mlex, env):
    if al_truthy(xae_mtp_hole_p(rawret)):
        return xae_mtp_hole(rawret, mlex, env)
    else:
        typs = xae_mod_all_types_map(env)
        aliases = al_at(env, 5)
        modmap = al_at(env, 6)
        tpset = xae_mod_env_tpset(env)
        rsc = map_put(sc, "result", True)
        if (pairp(rawret) and al_num_eq(xae_proper_list_len_loop(rawret, 0), 2)):
            t0 = head(rawret)
            p0 = head(tail(rawret))
            res_tp = al_bool(("result" in tpset))
            res_ty = (
                lambda ar:
                    (al_bool((not (ar is None))) and al_bool(al_num_eq(ar, 0)))
            )(xae_mod_lookup_type_arity("result", typs, aliases, modmap))
            t0_non_atomic = (
                (
                    (
                        lambda ts:
                            (
                                True
                                if al_equal(ts, "values")
                                else (
                                    True
                                    if al_equal(ts, "fn")
                                    else (
                                        True
                                        if al_equal(ts, "function")
                                        else (
                                            True
                                            if al_equal(ts, "struct")
                                            else (True if al_equal(ts, "?") else (True if al_equal(ts, "tuple") else xae_t15_record_head_p(ts)))
                                        )
                                    )
                                )
                            )
                    )(string_downcase(str(t0)))
                    if (not (t0 is None))
                    else None
                )
                if symbolp(t0)
                else None
            )
            has_res = (xae_ret_mentions_result_p(p0) if (not al_truthy(res_tp)) else None)
            if (pairp(t0) and
                (not al_truthy(xae_mtp_hole_p(t0))) and
                ((pairp(p0) and (not al_truthy(xae_t12_quote_type_p(p0)))) or
                    (al_eq(p0, sym("result")) and (not al_truthy(res_tp)) and (not al_truthy(res_ty))))):
                return [xae_mtp_rw_rtype(t0, mlex, env, rsc), xae_mtp_sub(p0, rsc, mlex, env)]
            elif al_truthy(xae_mtp_hole_p(p0)):
                return xae_mtp_rw_type(rawret, mlex, env)
            elif ((not al_truthy(res_tp)) and
                (not al_truthy(res_ty)) and
                (not al_truthy(t0_non_atomic)) and
                al_eq(p0, sym("result"))):
                return [xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
            elif (not pairp(p0)):
                return xae_mtp_rw_type(rawret, mlex, env)
            elif al_truthy(xae_mtp_hole_p(t0)):
                if al_truthy(xae_mtp_pred_call_p(p0, typs, aliases, modmap, tpset)):
                    return [xae_mtp_hole(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
                else:
                    return xae_mtp_rw_rtype(rawret, mlex, env, rsc)
            elif (symbolp(t0) and (not (t0 is None))):
                ts = string_downcase(str(t0))
                if (al_equal(ts, "values") or al_equal(ts, "?") or al_truthy(xae_t15_record_head_p(ts))):
                    return xae_mtp_rw_rtype(rawret, mlex, env, rsc)
                elif (al_equal(ts, "fn") or
                    al_equal(ts, "function") or
                    al_equal(ts, "struct") or
                    al_equal(ts, "tuple")):
                    return xae_mtp_rw_type(rawret, mlex, env)
                elif (al_equal(ts, "list") or
                    al_equal(ts, "vec") or
                    al_equal(ts, "pvec") or
                    al_equal(ts, "!vec") or
                    al_equal(ts, "map") or
                    al_equal(ts, "!map") or
                    al_equal(ts, "pair") or
                    al_equal(ts, "future")):
                    if ((al_truthy(has_res) or al_truthy(xae_ret_pred_head_p(p0))) and
                        (not al_truthy(xae_t12_mod_ctr_spec_p(rawret, tpset, env)))):
                        return [xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
                    else:
                        return xae_mtp_rw_rtype(rawret, mlex, env, rsc)
                else:
                    ar = xae_mod_lookup_type_arity(ts, typs, aliases, modmap)
                    if ((not (ar is None)) and (ar > 0)):
                        if (al_num_eq(ar, 1) and
                            (not al_truthy(has_res)) and
                            al_truthy(xae_mod_type_expr_p(p0, typs, aliases, modmap, tpset))):
                            return xae_mtp_rw_type(rawret, mlex, env)
                        elif al_truthy(has_res):
                            return [xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
                        else:
                            return xae_mtp_rw_type(rawret, mlex, env)
                    elif al_truthy(xae_mod_type_expr_p(rawret, typs, aliases, modmap, tpset)):
                        return xae_mtp_rw_type(rawret, mlex, env)
                    else:
                        return [xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
            else:
                return [xae_mtp_rw_type(t0, mlex, env), xae_mtp_sub(p0, rsc, mlex, env)]
        else:
            return xae_mtp_rw_rtype(rawret, mlex, env, rsc)

# True when the call form `p0` behind a hole return head `(,ty p0)` is a predicate rather than a type argument, as the
# compiler's `xa-mtp-ret-refined-p` reads it: a predicate-head call other than an `(or ...)` union of types
# (`xae-mtp-or-type-p`), or a call whose head names no type (`xa-mtp-type-call-p`): it is a symbol, no builtin or `!`
# type, no `record`, no keyword (a `(:k T)` field item), no `quote` / `opt`, no type parameter and no type the module
# sees.
def xae_mtp_pred_call_p(p0, typs, aliases, modmap, tpset) -> bool:
    h = head(p0)
    s = (string_downcase(str(h)) if (symbolp(h) and (not (h is None))) else "")
    if al_truthy(xae_ret_pred_head_p(p0)):
        return al_bool((not al_truthy(xae_mtp_or_type_p(p0, typs, aliases, modmap))))
    elif al_equal(s, ""):
        return None
    else:
        return al_bool((not (al_truthy(xae_sym_bang_p(h)) or
            al_truthy(xae_known_type_sym_p(h)) or
            al_truthy(xae_t15_record_head_p(s)) or
            al_truthy(xae_t15_kw_sym_p(s)) or
            al_equal(s, "quote") or
            al_equal(s, "opt") or
            al_equal(s, "or") or
            (s in tpset) or
            (not (xae_mod_lookup_type_arity(s, typs, aliases, modmap) is None)))))

# True for an `(or T1 T2 ...)` union of types: every member `nil`, a symbol, a quoted singleton, a nested union or an
# application of a builtin or parameterized module type, never a predicate call. Mirrors `xa-ret-or-type-union-p`.
def xae_mtp_or_type_p(p0, typs, aliases, modmap) -> bool:
    return (
        (
            (
                xae_mtp_or_args_p(tail(p0), typs, aliases, modmap)
                if (xae_proper_list_len_loop(tail(p0), 0) >= 2)
                else None
            )
            if al_truthy(xae_proper_list_p(p0))
            else None
        )
        if al_truthy(xae_or_head_p(p0))
        else None
    )

# Member loop of `xae-mtp-or-type-p`.
def xae_mtp_or_args_p(xs, typs, aliases, modmap) -> bool:
    if (not pairp(xs)):
        return True
    else:
        a = head(xs)
        return (
            xae_mtp_or_args_p(tail(xs), typs, aliases, modmap)
            if al_truthy((
                True
                if (a is None)
                else (
                    True
                    if symbolp(a)
                    else al_or(
                        xae_t12_quote_type_p(a),
                        lambda: al_or(
                            xae_mtp_or_type_p(a, typs, aliases, modmap),
                            lambda: (
                                (
                                    (
                                        (
                                            al_or(
                                                xae_known_type_sym_p(head(a)),
                                                lambda: al_or(
                                                    xae_sym_bang_p(head(a)),
                                                    lambda: (
                                                        lambda ar:
                                                            (al_bool((not (ar is None))) and al_bool((ar > 0)))
                                                    )(xae_mod_lookup_type_arity(string_downcase(str(head(a))), typs, aliases, modmap))
                                                )
                                            )
                                            if (not al_truthy(xae_ret_pred_head_p(a)))
                                            else None
                                        )
                                        if (not (head(a) is None))
                                        else None
                                    )
                                    if symbolp(head(a))
                                    else None
                                )
                                if pairp(a)
                                else None
                            )
                        )
                    )
                )
            ))
            else None
        )

# Collects literal parameter names before rewriting refinements, leaving unquote holes opaque.
def xae_mtp_params_scope(ps, sc):
    if ((pairp(ps) is None) or al_truthy(xae_mtp_hole_p(ps))):
        return sc
    else:
        return xae_mtp_params_scope(tail(ps), xae_mtp_bind(head(ps), sc))

# Rewrites template parameter types, in-scope refinements, and unquote holes, an unquoted typed name `(,p T)`
# included (in the macro's lexical environment, as the compiler's `xa-mtp-params-loop` does).
def xae_mtp_params_loop(ps, sc, mlex, env, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) is None):
        return xae_mtp_rev_onto(acc, ps)
    elif al_truthy(xae_mtp_hole_p(ps)):
        return xae_mtp_rev_onto(acc, xae_mtp_hole(ps, mlex, env))
    else:
        p = head(ps)
        return xae_mtp_params_loop(tail(ps), sc, mlex, env, cons(
            (xae_mtp_hole(p, mlex, env) if al_truthy(xae_mtp_hole_p(p)) else ((
                lambda pn:
                    (
                        [pn, xae_mtp_rw_rtype(nth(1, p), mlex, env, sc), xae_mtp_sub(nth(2, p), sc, mlex, env)]
                        if pairp(tail(tail(p)))
                        else [pn, xae_mtp_rw_rtype(nth(1, p), mlex, env, sc)]
                    )
            )((xae_mtp_hole(head(p), mlex, env) if al_truthy(xae_mtp_hole_p(head(p))) else head(p))) if pairp(p) else p)),
            acc
        ))

# Returns rewritten template parameters and their scope for the surrounding body and contracts.
def xae_mtp_params(ps, sc, mlex, env):
    psc = xae_mtp_params_scope(ps, sc)
    return cons(xae_mtp_params_loop(ps, psc, mlex, env, None), psc)

# Scope-aware template rewriter for (lambda params [-> RetType] body...), falling back to opaque on non-standard shapes.
def xae_mtp_lambda(f, sc, mlex, env):
    if (pairp(tail(f)) and al_truthy(xae_mtp_params_ok(nth(1, f)))):
        pr = xae_mtp_params(nth(1, f), sc, mlex, env)
        after = tail(tail(f))
        hasret = (
            pairp(after) and
            (
                symbolp(head(after)) and
                (
                    al_equal(string_downcase(str(head(after))), "->") and
                    (pairp(tail(after)) and pairp(tail(tail(after))))
                )
            )
        )
        if al_truthy(hasret):
            return cons(
                head(f),
                cons(
                    head(pr),
                    cons(
                        head(after),
                        cons(
                            xae_mtp_rw_ret(head(tail(after)), tail(pr), mlex, env),
                            xae_mtp_list(tail(tail(after)), tail(pr), mlex, env)
                        )
                    )
                )
            )
        else:
            return cons(head(f), cons(head(pr), xae_mtp_list(after, tail(pr), mlex, env)))
    else:
        return xae_mtp_opaque(f, mlex, env)

# Rewrites leading requires/ensures/decreases clauses of a template def body, scoping result only inside ensures.
def xae_mtp_contracts_body(xs, sc, mlex, env, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(xs) is None):
        return xae_mtp_rev_onto(acc, xs)
    elif al_truthy(xae_mtp_hole_p(xs)):
        return xae_mtp_rev_onto(acc, xae_mtp_hole(xs, mlex, env))
    else:
        f = head(xs)
        if al_truthy(xae_mtp_hole_p(f)):
            return xae_mtp_contracts_body(tail(xs), sc, mlex, env, cons(xae_mtp_hole(f, mlex, env), acc))
        elif ((not (tail(xs) is None)) and pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "ensures"):
                return xae_mtp_contracts_body(tail(xs), sc, mlex, env, cons(cons(head(f), xae_mtp_list(tail(f), map_put(sc, "result", True), mlex, env)), acc))
            elif (al_equal(hn, "requires") or al_equal(hn, "decreases")):
                return xae_mtp_contracts_body(tail(xs), sc, mlex, env, cons(cons(head(f), xae_mtp_list(tail(f), sc, mlex, env)), acc))
            else:
                return xae_mtp_list_loop(xs, sc, mlex, env, acc)
        else:
            return xae_mtp_list_loop(xs, sc, mlex, env, acc)

# (def name|(name tp1 ...) params [-> ret] [!caps] body...) emitted by a template: name/tparams belong to use site; params scope contracts/body (`result` only in return refinements and `ensures`).
def xae_mtp_def(f, sc, mlex, env):
    hdr = (nth(1, f) if pairp(tail(f)) else None)
    after = (tail(tail(tail(f))) if (pairp(tail(f)) and pairp(tail(tail(f)))) else None)
    isdm = al_equal(string_downcase(str(head(f))), "defmacro")
    if (pairp(tail(f)) and
        pairp(tail(tail(f))) and
        al_truthy(xae_mtp_hdr_ok(hdr)) and
        (symbolp(hdr) or al_truthy(xae_mtp_hole_p(hdr)) or (not al_truthy(isdm))) and
        al_truthy(xae_mtp_params_ok(nth(2, f)))):
        hasret = (
            al_bool((not al_truthy(isdm))) and
            (pairp(after) and (symbolp(head(after)) and al_equal(string_downcase(str(head(after))), "->")))
        )
        retok = (al_bool((not al_truthy(hasret))) or (pairp(tail(after)) and pairp(tail(tail(after)))))
        if (not al_truthy(retok)):
            return xae_mtp_opaque(f, mlex, env)
        else:
            tpset = (
                xae_mtp_hdr_tpset(tail(hdr), {})
                if (pairp(hdr) and (not al_truthy(xae_mtp_hole_p(hdr))))
                else {}
            )
            env1 = xae_mod_env_with_tpset(env, tpset)
            pr = xae_mtp_params(nth(2, f), sc, mlex, env1)
            bsc = tail(pr)
            nhdr = xae_mtp_rw_hdr(hdr, mlex, env)
            nret = (
                xae_mtp_rw_ret(head(tail(after)), map_put(bsc, "result", True), mlex, env1)
                if al_truthy(hasret)
                else None
            )
            after1 = (tail(tail(after)) if al_truthy(hasret) else after)
            hascap = (
                (
                    (
                        al_or(
                            xae_sym_bang_p(head(after1)),
                            lambda: (xae_sym_bang_p(head(head(after1))) if pairp(head(after1)) else None)
                        )
                        if pairp(tail(after1))
                        else None
                    )
                    if pairp(after1)
                    else None
                )
                if (not al_truthy(isdm))
                else None
            )
            rem = (tail(after1) if al_truthy(hascap) else after1)
            nbody = (
                xae_mtp_list(rem, bsc, mlex, env1)
                if al_truthy(isdm)
                else xae_mtp_contracts_body(rem, bsc, mlex, env1, None)
            )
            wcap = (cons(head(after1), nbody) if al_truthy(hascap) else nbody)
            nrest = (cons(head(after), cons(nret, wcap)) if al_truthy(hasret) else wcap)
            return cons(head(f), cons(nhdr, cons(head(pr), nrest)))
    else:
        return xae_mtp_opaque(f, mlex, env)

# Validates that a template let/let* binding list has standard symbol, hole, or (lhs init) entries.
def xae_mtp_bnds_ok(bnds):
    if (bnds is None):
        return True
    elif (pairp(bnds) is None):
        return None
    else:
        b = head(bnds)
        if ((symbolp(b) and (not (b is None))) or
            al_truthy(xae_mtp_hole_p(b)) or
            (pairp(b) and
                al_truthy(xae_proper_list_p(b)) and
                pairp(tail(b)) and
                (tail(tail(b)) is None) and
                (symbolp(head(b)) or
                    al_truthy(xae_mtp_hole_p(head(b))) or
                    (pairp(head(b)) and
                        (symbolp(head(head(b))) or al_truthy(xae_mtp_hole_p(head(head(b))))) and
                        pairp(tail(head(b))) and
                        (tail(tail(head(b))) is None))))):
            return xae_mtp_bnds_ok(tail(bnds))
        else:
            return None

# rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
# sees the binder itself as well (`xae-mod-rw-bnd-pair`).
def xae_mtp_bnds_loop(bnds, sc, isstar, nsc, mlex, env, acc):
    if (pairp(bnds) is None):
        return cons(reverse(acc), nsc)
    else:
        b = head(bnds)
        if al_truthy(xae_mtp_hole_p(b)):
            return xae_mtp_bnds_loop(tail(bnds), sc, isstar, nsc, mlex, env, cons(xae_mtp_hole(b, mlex, env), acc))
        elif pairp(b):
            lhs = head(b)
            init = xae_mtp_sub(nth(1, b), (nsc if al_truthy(isstar) else sc), mlex, env)
            nlhs = (xae_mtp_hole(lhs, mlex, env) if al_truthy(xae_mtp_hole_p(lhs)) else ([
                (xae_mtp_hole(head(lhs), mlex, env) if al_truthy(xae_mtp_hole_p(head(lhs))) else head(lhs)),
                xae_mtp_rw_rtype(nth(1, lhs), mlex, env, xae_mtp_bind(lhs, (nsc if al_truthy(isstar) else sc)))
            ] if pairp(lhs) else lhs))
            return xae_mtp_bnds_loop(tail(bnds), sc, isstar, xae_mtp_bind(lhs, nsc), mlex, env, cons([nlhs, init], acc))
        else:
            return xae_mtp_bnds_loop(tail(bnds), sc, isstar, xae_mtp_bind(b, nsc), mlex, env, cons(b, acc))

# Scope-aware template rewriter for let/let*/par-let, propagating sequential vs parallel binder scopes.
def xae_mtp_let(f, sc, mlex, env):
    bnds = nth(1, f)
    if (pairp(tail(f)) is None):
        return xae_mtp_opaque(f, mlex, env)
    elif al_truthy(xae_mtp_hole_p(bnds)):
        return cons(head(f), cons(xae_mtp_hole(bnds, mlex, env), xae_mtp_list(tail(tail(f)), sc, mlex, env)))
    elif al_truthy(xae_mtp_bnds_ok(bnds)):
        isstar = al_equal(string_downcase(str(head(f))), "let*")
        br = xae_mtp_bnds_loop(bnds, sc, isstar, sc, mlex, env, None)
        return cons(head(f), cons(head(br), xae_mtp_list(tail(tail(f)), tail(br), mlex, env)))
    else:
        return xae_mtp_opaque(f, mlex, env)

# Scope-aware template rewriter for (bind/mv-let vars producer body...), scoping vars only over body.
def xae_mtp_bind_form(f, sc, mlex, env):
    if (pairp(tail(f)) and pairp(tail(tail(f))) and al_truthy(xae_mtp_params_ok(nth(1, f)))):
        pr = xae_mtp_params(nth(1, f), sc, mlex, env)
        return cons(
            head(f),
            cons(
                head(pr),
                cons(xae_mtp_sub(nth(2, f), sc, mlex, env), xae_mtp_list(tail(tail(tail(f))), tail(pr), mlex, env))
            )
        )
    else:
        return xae_mtp_opaque(f, mlex, env)

# Rewrites template cond clauses while preserving unquote holes and dotted tails.
def xae_mtp_cond_cls(cls, sc, mlex, env, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xae_mtp_rev_onto(acc, cls)
    elif al_truthy(xae_mtp_hole_p(cls)):
        return xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env))
    else:
        cl = head(cls)
        return xae_mtp_cond_cls(tail(cls), sc, mlex, env, cons(
            (
                xae_mtp_hole(cl, mlex, env)
                if al_truthy(xae_mtp_hole_p(cl))
                else xae_mtp_list(cl, sc, mlex, env)
            ),
            acc
        ))

# Rewrites template case clauses keeping datum keys opaque (holes only) and rewriting arm bodies.
def xae_mtp_case_cls(cls, sc, mlex, env, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xae_mtp_rev_onto(acc, cls)
    elif al_truthy(xae_mtp_hole_p(cls)):
        return xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env))
    else:
        cl = head(cls)
        return xae_mtp_case_cls(tail(cls), sc, mlex, env, cons(
            (xae_mtp_hole(cl, mlex, env) if al_truthy(xae_mtp_hole_p(cl)) else (cons(xae_mtp_opaque(head(cl), mlex, env), xae_mtp_list(tail(cl), sc, mlex, env)) if pairp(cl) else cl)),
            acc
        ))

# Iteratively detects whether a match pattern contains any unquote/unquote-splicing hole.
def xae_mtp_pat_has_hole(stk):
    if (stk is None):
        return None
    elif al_truthy(xae_mtp_hole_p(head(stk))):
        return True
    elif pairp(head(stk)):
        return xae_mtp_pat_has_hole(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    else:
        return xae_mtp_pat_has_hole(tail(stk))

# Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
# `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
def xae_mtp_pat_syms(stk, sc):
    if (stk is None):
        return sc
    elif symbolp(head(stk)):
        s = string_downcase(str(head(stk)))
        if ((head(stk) is None) or al_equal(s, "_") or al_equal(s, "t")):
            return xae_mtp_pat_syms(tail(stk), sc)
        else:
            return xae_mtp_pat_syms(tail(stk), map_put(sc, s, True))
    elif pairp(head(stk)):
        p = head(stk)
        rem = tail(stk)
        if (symbolp(head(p)) and (not (head(p) is None))):
            hs = string_downcase(str(head(p)))
            if (al_equal(hs, "quote") or al_equal(hs, "__xa_vec_lit")):
                return xae_mtp_pat_syms(rem, sc)
            elif (al_equal(hs, ":") and pairp(tail(p))):
                return xae_mtp_pat_syms(cons(head(tail(p)), rem), sc)
            elif ((al_len(hs) > 1) and al_num_eq(al_at(hs, 0), 58)):
                if (tail(p) is None):
                    pun = al_sub(hs, 1, al_len(hs))
                    if (al_equal(pun, "_") or al_equal(pun, "t") or al_equal(pun, "nil")):
                        return xae_mtp_pat_syms(rem, sc)
                    else:
                        return xae_mtp_pat_syms(rem, map_put(sc, pun, True))
                elif (pairp(tail(p)) and
                    symbolp(head(tail(p))) and
                    al_equal(string_downcase(str(head(tail(p)))), ":opt") and
                    pairp(tail(tail(p)))):
                    return xae_mtp_pat_syms(cons(head(tail(tail(p))), rem), sc)
                else:
                    return xae_mtp_pat_syms(cons(tail(p), rem), sc)
            else:
                return xae_mtp_pat_syms(cons(tail(p), rem), sc)
        else:
            return xae_mtp_pat_syms(cons(head(p), cons(tail(p), rem)), sc)
    else:
        return xae_mtp_pat_syms(tail(stk), sc)

# Rewrites template match/recv-match clauses (including :after and hole-carrying patterns) with per-arm scopes.
def xae_mtp_match_cls(cls, isrecv, sc, mlex, env, acc):
    if (cls is None):
        return reverse(acc)
    elif (pairp(cls) is None):
        return xae_mtp_rev_onto(acc, cls)
    elif al_truthy(xae_mtp_hole_p(cls)):
        return xae_mtp_rev_onto(acc, xae_mtp_hole(cls, mlex, env))
    else:
        cl = head(cls)
        return xae_mtp_match_cls(tail(cls), isrecv, sc, mlex, env, cons(
            (xae_mtp_hole(cl, mlex, env) if al_truthy(xae_mtp_hole_p(cl)) else (cl if (pairp(cl) is None) else (cons(
                [head(head(cl)), xae_mtp_sub(nth(1, head(cl)), sc, mlex, env)],
                xae_mtp_list(tail(cl), sc, mlex, env)
            ) if (al_truthy(isrecv) and
                pairp(head(cl)) and
                symbolp(head(head(cl))) and
                al_equal(string_downcase(str(head(head(cl)))), ":after") and
                pairp(tail(head(cl)))) else (cons(
                xae_mtp_opaque(head(cl), mlex, env),
                xae_mtp_list(tail(cl), xae_mtp_pat_syms([head(cl)], sc), mlex, env)
            ) if al_truthy(xae_mtp_pat_has_hole([head(cl)])) else (
                lambda pr:
                    cons(head(pr), xae_mtp_list(tail(cl), tail(pr), mlex, env))
            )(xae_mod_pat_eval(head(cl), None, env, sc)))))),
            acc
        ))

# Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable __xa_b_* aliases.
def xae_mtp_call_head(s, sc, env):
    r = xae_mtp_sym(s, sc, env)
    if (symbolp(r) and al_eq(r, s) and (not (s is None))):
        nm = string_downcase(str(s))
        if ((al_bool((nm in sc)) is None) and al_truthy(xae_mtp_shielded_bi_p(nm))):
            return string_to_symbol(("__xa_b_" + nm))
        else:
            return r
    else:
        return r

# Scope-aware template rewriter for (if-some/when-some bnds body...), scoping binders over then/body only.
def xae_mtp_some_form(f, is_if, sc, mlex, env):
    if (pairp(tail(f)) is None):
        return xae_mtp_opaque(f, mlex, env)
    else:
        spec = nth(1, f)
        rest = tail(tail(f))
        if al_truthy(xae_mtp_hole_p(spec)):
            return cons(head(f), cons(xae_mtp_hole(spec, mlex, env), xae_mtp_list(rest, sc, mlex, env)))
        elif (pairp(spec) and
            (symbolp(head(spec)) or al_truthy(xae_mtp_hole_p(head(spec)))) and
            al_truthy(xae_proper_list_p(spec)) and
            al_num_eq(xae_proper_list_len_loop(spec, 0), 2)):
            br = xae_mtp_bnds_loop([spec], sc, True, sc, mlex, env, None)
            nspec = head(head(br))
            bsc = tail(br)
            if (al_truthy(is_if) and pairp(rest)):
                return cons(
                    head(f),
                    cons(nspec, cons(xae_mtp_sub(head(rest), bsc, mlex, env), xae_mtp_list(tail(rest), sc, mlex, env)))
                )
            else:
                return cons(head(f), cons(nspec, xae_mtp_list(rest, bsc, mlex, env)))
        elif (pairp(spec) and al_truthy(xae_mtp_bnds_ok(spec))):
            br = xae_mtp_bnds_loop(spec, sc, True, sc, mlex, env, None)
            bsc = tail(br)
            if (al_truthy(is_if) and pairp(rest)):
                return cons(
                    head(f),
                    cons(
                        head(br),
                        cons(xae_mtp_sub(head(rest), bsc, mlex, env), xae_mtp_list(tail(rest), sc, mlex, env))
                    )
                )
            else:
                return cons(head(f), cons(head(br), xae_mtp_list(rest, bsc, mlex, env)))
        else:
            return xae_mtp_opaque(f, mlex, env)

# Scope-aware template rewriter for (if-match/when-match pat scrut body...), scoping pattern binders over then/body only.
def xae_mtp_ifmatch_form(f, is_if, sc, mlex, env):
    if ((pairp(tail(f)) is None) or (pairp(tail(tail(f))) is None)):
        return xae_mtp_opaque(f, mlex, env)
    else:
        pat = nth(1, f)
        nscrut = xae_mtp_sub(nth(2, f), sc, mlex, env)
        rest = tail(tail(tail(f)))
        pr = (
            cons(xae_mtp_opaque(pat, mlex, env), xae_mtp_pat_syms([pat], sc))
            if al_truthy(xae_mtp_pat_has_hole([pat]))
            else xae_mod_pat_eval(pat, None, env, sc)
        )
        npat = head(pr)
        psc = tail(pr)
        if (al_truthy(is_if) and pairp(rest)):
            return cons(
                head(f),
                cons(
                    npat,
                    cons(nscrut, cons(xae_mtp_sub(head(rest), psc, mlex, env), xae_mtp_list(tail(rest), sc, mlex, env)))
                )
            )
        else:
            return cons(head(f), cons(npat, cons(nscrut, xae_mtp_list(rest, psc, mlex, env))))

# Main scope-aware quasiquote template rewriter qualifying free module symbols without capturing template binders.
def xae_mtp_expr(f, sc, mlex, env):
    if vecp(f):
        return xae_mtp_opaque(f, mlex, env)
    elif (pairp(f) is None):
        if (symbolp(f) and (not (f is None))):
            return xae_mtp_sym(f, sc, env)
        else:
            return f
    elif al_truthy(xae_mtp_hole_p(f)):
        return xae_mtp_hole(f, mlex, env)
    elif (xae_proper_list_p(f) is None):
        return xae_mtp_opaque(f, mlex, env)
    elif (symbolp(head(f)) is None):
        return xae_mtp_list(f, sc, mlex, env)
    else:
        hn = string_downcase(str(head(f)))
        if (al_equal(hn, "quote") or
            al_equal(hn, "__xa_vec_lit") or
            al_equal(hn, "quasiquote") or
            al_equal(hn, "unquote") or
            al_equal(hn, "unquote-splicing") or
            al_equal(hn, "struct") or
            al_equal(hn, "defstruct") or
            al_equal(hn, "data") or
            al_equal(hn, "type") or
            al_equal(hn, "module") or
            al_equal(hn, "import") or
            al_equal(hn, "export")):
            return xae_mtp_opaque(f, mlex, env)
        elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            return xae_mtp_let(f, sc, mlex, env)
        elif al_equal(hn, "lambda"):
            return xae_mtp_lambda(f, sc, mlex, env)
        elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
            return xae_mtp_bind_form(f, sc, mlex, env)
        elif (al_equal(hn, "if-some") or al_equal(hn, "when-some")):
            return xae_mtp_some_form(f, al_equal(hn, "if-some"), sc, mlex, env)
        elif (al_equal(hn, "if-match") or al_equal(hn, "when-match")):
            return xae_mtp_ifmatch_form(f, al_equal(hn, "if-match"), sc, mlex, env)
        elif (al_equal(hn, "def") or
            al_equal(hn, "defun") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun-local") or
            al_equal(hn, "defmacro")):
            return xae_mtp_def(f, sc, mlex, env)
        elif al_equal(hn, "cond"):
            return cons(head(f), xae_mtp_cond_cls(tail(f), sc, mlex, env, None))
        elif al_equal(hn, "case"):
            if pairp(tail(f)):
                return cons(
                    head(f),
                    cons(xae_mtp_sub(nth(1, f), sc, mlex, env), xae_mtp_case_cls(tail(tail(f)), sc, mlex, env, None))
                )
            else:
                return f
        elif al_equal(hn, "match"):
            if pairp(tail(f)):
                return cons(
                    head(f),
                    cons(
                        xae_mtp_sub(nth(1, f), sc, mlex, env),
                        xae_mtp_match_cls(tail(tail(f)), None, sc, mlex, env, None)
                    )
                )
            else:
                return f
        elif al_equal(hn, "recv-match"):
            return cons(head(f), xae_mtp_match_cls(tail(f), True, sc, mlex, env, None))
        elif (al_equal(hn, "if") or
            al_equal(hn, "and") or
            al_equal(hn, "or") or
            al_equal(hn, "progn") or
            al_equal(hn, "__xa_while") or
            al_equal(hn, "catch-return") or
            al_equal(hn, "return-val") or
            al_equal(hn, "values") or
            al_equal(hn, "with-arena") or
            al_equal(hn, "future") or
            al_equal(hn, "->>")):
            return cons(head(f), xae_mtp_list(tail(f), sc, mlex, env))
        else:
            return cons(xae_mtp_call_head(head(f), sc, env), xae_mtp_list(tail(f), sc, mlex, env))

# names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
def xae_mtp_def_names(stk, sc):
    if (stk is None):
        return sc
    elif (pairp(head(stk)) is None):
        return xae_mtp_def_names(tail(stk), sc)
    else:
        x = head(stk)
        hd = head(x)
        hn = (string_downcase(str(hd)) if symbolp(hd) else "")
        dnm = (
            xae_def_hdr_name(nth(1, x))
            if ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local") or
                    al_equal(hn, "defmacro")) and
                pairp(tail(x)))
            else None
        )
        sc2 = (map_put(sc, string_downcase(str(dnm)), True) if (not (dnm is None)) else sc)
        return xae_mtp_def_names(cons(head(x), cons(tail(x), tail(stk))), sc2)

# Entry point for hygienic module template rewriting, pre-seeding scope with use-site def names in the template.
def xae_mod_tpl_root(form, mlex, env):
    return xae_mtp_expr(form, xae_mtp_def_names([form], {}), mlex, env)

# Rewrites expressions inside unquote holes within a quasiquoted vector literal.
def xae_mod_rw_qq_vec(v, i, n, depth, lex, env, acc):
    if (i >= n):
        return vec(*reverse(acc))
    else:
        return xae_mod_rw_qq_vec(v, al_wrap((i + 1)), n, depth, lex, env, cons(xae_mod_rw_qq(al_at(v, i), depth, lex, env), acc))

# Non-template quasiquote rewriter that leaves template data untouched and rewrites only depth-0 unquote holes.
def xae_mod_rw_qq(form, depth, lex, env):
    if vecp(form):
        return xae_mod_rw_qq_vec(form, 0, al_len(form), depth, lex, env, None)
    elif (not pairp(form)):
        return form
    else:
        hd = head(form)
        tl = tail(form)
        if (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "unquote") or
                al_equal(string_downcase(str(hd)), "unquote-splicing")) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_num_eq(depth, 0):
                return [hd, xae_mod_rw_expr(head(tl), lex, env)]
            else:
                return [hd, xae_mod_rw_qq(head(tl), al_wrap((depth - 1)), lex, env)]
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return [hd, xae_mod_rw_qq(head(tl), al_wrap((depth + 1)), lex, env)]
        else:
            return cons(xae_mod_rw_qq(hd, depth, lex, env), xae_mod_rw_qq(tl, depth, lex, env))

# macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
# macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
def xae_mod_rw_csym(s, lex, env, callp):
    r = xae_mod_rw_sym(s, lex, None, env)
    if (al_truthy(callp) and
        (al_len(env) > 10) and
        (not (al_at(env, 7) is None)) and
        (not (al_at(env, 0) is None)) and
        symbolp(s) and
        (not (s is None))):
        nm = string_downcase(str(s))
        if ((not (nm in lex)) and
            (nm in al_at(env, 10)) and
            al_equal(string_downcase(str(r)), (al_at(env, 0) + "/" + nm))):
            return string_to_symbol((al_at(env, 0) + "/__xa_mh_" + nm))
        else:
            return r
    else:
        return r

# A let-shaped datum is rewritten as a binding form only if every entry is (lhs rhs).
def xae_mod_bnds_pair_list_p(xs):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    else:
        b = head(xs)
        return (
            (
                (xae_mod_bnds_pair_list_p(tail(xs)) if (tail(tail(b)) is None) else None)
                if pairp(tail(b))
                else None
            )
            if pairp(b)
            else None
        )

# Clause walkers require a proper list of nonempty proper clauses, not raw macro data.
def xae_mod_all_proper_pairs_p(xs):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and al_truthy(xae_proper_list_p(head(xs)))):
        return xae_mod_all_proper_pairs_p(tail(xs))
    else:
        return None

# Rewrites module expressions without applying special-form walkers to opaque macro arguments.
def xae_mod_rw_expr(expr, lex, env):
    if (not pairp(expr)):
        if symbolp(expr):
            return xae_mod_rw_csym(expr, lex, env, True)
        else:
            return expr
    elif (not al_truthy(xae_proper_list_p(tail(expr)))):
        return expr
    else:
        hd = head(expr)
        args = tail(expr)
        if (not symbolp(hd)):
            return xae_mod_rw_exprs(expr, lex, env)
        else:
            hn = string_downcase(str(hd))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                if (al_equal(hn, "quote") and
                    (al_len(env) > 7) and
                    (not (al_at(env, 7) is None)) and
                    pairp(args) and
                    al_truthy(xae_mfl_memq(expr, al_at(env, 8)))):
                    return [hd, xae_mtp_sym(head(args), {}, env)]
                else:
                    return expr
            elif al_equal(hn, "quasiquote"):
                if (not (pairp(args) and (tail(args) is None))):
                    return xae_raise("Malformed quasiquote: expects 1 argument")
                else:
                    return [
                        hd,
                        (
                            xae_mod_tpl_root(head(args), lex, env)
                            if ((al_len(env) > 7) and
                                (not (al_at(env, 7) is None)) and
                                al_truthy(xae_mfl_memq(expr, al_at(env, 8))))
                            else xae_mod_rw_qq(head(args), 0, lex, env)
                        )
                    ]
            elif al_equal(hn, "module"):
                return xae_raise("Module error: module must be at top level")
            elif al_equal(hn, "import"):
                return xae_raise("Module error: (import ...) is only allowed at top level or inside (module ...)")
            elif ((al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")) and
                pairp(args) and
                al_truthy(xae_mod_bnds_pair_list_p(head(args)))):
                br = xae_mod_rw_let_bnds(head(args), lex, lex, al_equal(hn, "let*"), env, None)
                rbnds = head(br)
                blex = tail(br)
                return cons(hd, cons(rbnds, xae_mod_rw_exprs(tail(args), blex, env)))
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and
                pairp(args) and
                pairp(tail(args)) and
                al_truthy(xae_proper_list_p(head(args)))):
                pr = xae_mod_rw_params(head(args), lex, env)
                nbnds = head(pr)
                nlex = tail(pr)
                return cons(
                    hd,
                    cons(
                        nbnds,
                        cons(xae_mod_rw_expr(head(tail(args)), lex, env), xae_mod_rw_exprs(tail(tail(args)), nlex, env))
                    )
                )
            elif (al_equal(hn, "lambda") and pairp(args) and al_truthy(xae_proper_list_p(head(args)))):
                pr = xae_mod_rw_params(head(args), lex, env)
                nparams = head(pr)
                nlex = tail(pr)
                after = tail(args)
                hasret = (
                    pairp(after) and
                    (
                        symbolp(head(after)) and
                        (al_equal(string_downcase(str(head(after))), "->") and pairp(tail(after)))
                    )
                )
                if al_truthy(hasret):
                    nret = xae_mod_rw_ret_sig(head(tail(after)), nlex, env)
                    return cons(
                        hd,
                        cons(nparams, cons(head(after), cons(nret, xae_mod_rw_exprs(tail(tail(after)), nlex, env))))
                    )
                else:
                    return cons(hd, cons(nparams, xae_mod_rw_exprs(after, nlex, env)))
            elif (al_equal(hn, "case") and pairp(args) and al_truthy(xae_mod_all_proper_pairs_p(tail(args)))):
                return cons(
                    hd,
                    cons(xae_mod_rw_expr(head(args), lex, env), xae_mod_rw_case_cls(tail(args), lex, env, None))
                )
            elif (al_equal(hn, "cond") and al_truthy(xae_mod_all_proper_pairs_p(args))):
                return cons(hd, xae_mod_rw_cond_cls(args, lex, env, None))
            elif (al_equal(hn, "match") and pairp(args) and al_truthy(xae_mod_all_proper_pairs_p(tail(args)))):
                return cons(
                    hd,
                    cons(xae_mod_rw_expr(head(args), lex, env), xae_mod_rw_match_cls(tail(args), None, lex, env, None))
                )
            elif (al_equal(hn, "recv-match") and al_truthy(xae_mod_all_proper_pairs_p(args))):
                return cons(hd, xae_mod_rw_match_cls(args, True, lex, env, None))
            elif ((al_equal(hn, "if-some") or al_equal(hn, "when-some")) and pairp(args) and pairp(tail(args))):
                return xae_t18_mod_rw_some(hd, hn, args, lex, env)
            elif ((al_equal(hn, "if-match") or al_equal(hn, "when-match")) and
                pairp(args) and
                pairp(tail(args)) and
                pairp(tail(tail(args)))):
                return xae_t18_mod_rw_ifmatch(hd, hn, args, lex, env)
            elif al_equal(hn, "pack-dyn"):
                return xae_t18b_mod_rw_pack_dyn(hd, args, lex, env)
            elif (al_equal(hn, "if") or
                al_equal(hn, "and") or
                al_equal(hn, "or") or
                al_equal(hn, "progn") or
                al_equal(hn, "catch-return") or
                al_equal(hn, "return-val") or
                al_equal(hn, "values") or
                al_equal(hn, "with-arena") or
                al_equal(hn, "future") or
                al_equal(hn, "->>") or
                al_equal(hn, "let") or
                al_equal(hn, "let*") or
                al_equal(hn, "par-let") or
                al_equal(hn, "mv-let") or
                al_equal(hn, "bind") or
                al_equal(hn, "lambda") or
                al_equal(hn, "case") or
                al_equal(hn, "cond") or
                al_equal(hn, "match") or
                al_equal(hn, "recv-match") or
                al_equal(hn, "if-some") or
                al_equal(hn, "when-some") or
                al_equal(hn, "if-match") or
                al_equal(hn, "when-match")):
                return cons(hd, xae_mod_rw_exprs(args, lex, env))
            elif (al_equal(hn, "setq") or al_equal(hn, "defvar") or al_equal(hn, "while")):
                return xae_raise(("Pure error: Alien is strictly pure; " + hn + " is not supported"))
            else:
                nhd = xae_mod_rw_csym(hd, lex, env, xae_mfl_memq(expr, al_at(env, 8)))
                return cons(nhd, xae_mod_rw_exprs(args, lex, env))

# Tail-recursively applies xae-mod-rw-expr across a list of expressions.
def xae_mod_rw_exprs_loop(xs, lex, env, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xae_mod_rw_exprs_loop(tail(xs), lex, env, cons(xae_mod_rw_expr(head(xs), lex, env), acc))

# Rewrites a list of module expressions under the current lexical shadowing map.
def xae_mod_rw_exprs(xs, lex, env):
    if (xs is None):
        return None
    else:
        return xae_mod_rw_exprs_loop(xs, lex, env, None)

# Merges local module type arities with exported types brought in via unqualified imports.
def xae_mod_all_types_map(env: list[Any]) -> XaeStrIntMap:
    typmap = al_at(env, 2)
    unqual = al_at(env, 4)
    modmap = al_at(env, 6)
    return xae_mod_collect_typs_unqual(map_keys(unqual), unqual, modmap, typmap)

# Populates a type-arity map with every unqualified-imported symbol that names an exported struct or data type.
def xae_mod_collect_typs_unqual(ks: XaeStrList, unqual: dict[str, XaeStrPair], modmap: dict[str, list[Any]], acc: XaeStrIntMap) -> XaeStrIntMap:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        tmod = head(unqual.get(k))
        if al_truthy(xae_mod_is_exported_type_p(tmod, k, modmap)):
            mrec = modmap.get(tmod)
            ar0 = (0 if (mrec is None) else (al_at(mrec, 2)).get(k))
            ar = (ar0 if numberp(ar0) else 0)
            return xae_mod_collect_typs_unqual(tail(ks), unqual, modmap, map_put(acc, k, ar))
        else:
            return xae_mod_collect_typs_unqual(tail(ks), unqual, modmap, acc)

# Resolves the generic parameter arity of a local or alias/module-qualified type name.
def xae_mod_lookup_type_arity(hs, typs, aliases, modmap):
    sl = xae_mod_last_slash(hs, 0, -1)
    if ((sl > 0) and (al_wrap((sl + 1)) < al_len(hs))):
        pfx = al_sub(hs, 0, sl)
        mem = al_sub(hs, al_wrap((sl + 1)), al_len(hs))
        ah = (None if (aliases is None) else aliases.get(pfx))
        tm = (pfx if (ah is None) else al_at(ah, 0))
        mrec = (None if (modmap is None) else modmap.get(tm))
        if (mrec is None):
            return None
        else:
            return (al_at(mrec, 2)).get(mem)
    else:
        return typs.get(hs)

# Checks that every argument in a module-level compound type expression is a valid type expression.
def xae_mod_type_expr_list_p(xs, typs, aliases, modmap, tpset):
    if (xs is None):
        return True
    elif (pairp(xs) and al_truthy(xae_mod_type_expr_p(head(xs), typs, aliases, modmap, tpset))):
        return xae_mod_type_expr_list_p(tail(xs), typs, aliases, modmap, tpset)
    else:
        return None

# Module-pass predicate distinguishing valid type expressions from return-type refinement pairs (T pred).
def xae_mod_type_expr_p(expr, typs, aliases, modmap, tpset):
    if symbolp(expr):
        ls = (
            al_sub(string_downcase(str(expr)), 1, al_len(str(expr)))
            if al_truthy(xae_t21a_sym_amp_p(expr))
            else xae_unbang_type_str(expr)
        )
        return al_or(
            xae_atomic_type_sym_p(expr),
            lambda: al_or(
                (xae_type_fbip_base_p(ls) if al_truthy(xae_sym_bang_p(expr)) else None),
                lambda: (
                    True
                    if (string_downcase(str(expr)) in tpset)
                    else (
                        lambda ar:
                            (al_bool((not (ar is None))) and al_bool(al_num_eq(ar, 0)))
                    )(xae_mod_lookup_type_arity(ls, typs, aliases, modmap))
                )
            )
        )
    elif al_truthy(xae_t12_quote_type_p(expr)):
        return al_bool((not (xae_t12_singleton_name(expr) is None)))
    elif (al_truthy(xae_t12_refine_shape_p(expr)) and
        al_truthy(xae_t12_mod_refine_base_arity_p(head(expr), typs, aliases, modmap, tpset))):
        return True
    elif (pairp(expr) and
        (xae_proper_list_len_loop(expr, 0) >= 0) and
        symbolp(head(expr)) and
        (not (head(expr) is None)) and
        (not al_eq(head(expr), True))):
        hd = head(expr)
        args = tail(expr)
        raw_s = string_downcase(str(hd))
        is_bang = xae_sym_bang_p(hd)
        s = xae_unbang_type_str(hd)
        n = xae_proper_list_len_loop(args, 0)
        if al_truthy(xae_t15_record_head_p(s)):
            return True
        elif al_equal(s, "dyn"):
            return al_bool(al_num_eq(n, 1))
        elif (al_truthy(is_bang) and al_equal(s, "vec")):
            return (
                xae_mod_type_expr_p(head(args), typs, aliases, modmap, tpset)
                if al_truthy((True if al_num_eq(n, 1) else (xae_vec_len_ok_p(head(tail(args))) if al_num_eq(n, 2) else None)))
                else None
            )
        elif (al_truthy(is_bang) and al_equal(s, "map")):
            return (xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset) if al_num_eq(n, 2) else None)
        elif (al_truthy(is_bang) and al_truthy(xae_typed_vec_head_p(s))):
            return (xae_vec_len_ok_p(head(args)) if al_num_eq(n, 1) else None)
        elif ((al_truthy(is_bang) or al_truthy(xae_t21a_sym_amp_p(hd))) and
            al_truthy((
                lambda ar:
                    (al_bool((not (ar is None))) and (al_bool((ar > 0)) and al_bool(al_num_eq(n, ar))))
            )(xae_mod_lookup_type_arity(al_sub(raw_s, 1, al_len(raw_s)), typs, aliases, modmap)))):
            return xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset)
        elif al_truthy(is_bang):
            return None
        elif al_equal(s, "vec"):
            return (
                xae_mod_type_expr_p(head(args), typs, aliases, modmap, tpset)
                if al_truthy((True if al_num_eq(n, 1) else (xae_vec_len_ok_p(head(tail(args))) if al_num_eq(n, 2) else None)))
                else None
            )
        elif al_truthy(xae_typed_vec_head_p(s)):
            return (xae_vec_len_ok_p(head(args)) if al_num_eq(n, 1) else None)
        elif (al_equal(s, "list") or al_equal(s, "pvec") or al_equal(s, "?") or al_equal(s, "future")):
            return (xae_mod_type_expr_p(head(args), typs, aliases, modmap, tpset) if al_num_eq(n, 1) else None)
        elif (al_equal(s, "map") or al_equal(s, "pair")):
            return (xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset) if al_num_eq(n, 2) else None)
        elif (al_equal(s, "values") or al_equal(s, "tuple")):
            return (xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset) if (n >= 1) else None)
        elif al_equal(s, "struct"):
            return (xae_mod_type_expr_p(head(args), typs, aliases, modmap, tpset) if al_num_eq(n, 1) else None)
        elif (al_equal(s, "fn") or al_equal(s, "function")):
            return (
                (
                    (
                        xae_mod_type_expr_p(head(tail(args)), typs, aliases, modmap, tpset)
                        if al_truthy(xae_mod_type_expr_list_p(head(args), typs, aliases, modmap, tpset))
                        else None
                    )
                    if (xae_proper_list_len_loop(head(args), 0) >= 0)
                    else None
                )
                if al_truthy((True if al_num_eq(n, 2) else (xae_fn_eff_shape_p(nth(2, args)) if al_num_eq(n, 3) else None)))
                else None
            )
        else:
            ar = xae_mod_lookup_type_arity(raw_s, typs, aliases, modmap)
            return (
                (
                    (xae_mod_type_expr_list_p(args, typs, aliases, modmap, tpset) if al_num_eq(n, ar) else None)
                    if (ar > 0)
                    else None
                )
                if (not (ar is None))
                else None
            )
    else:
        return None

# Rewrites a function's -> return type and optional refinement predicate (binding result in scope). A compound head
# (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped `pred` (a call
# form, never a quoted datum, or a `result` that no type parameter or 0-arity type hides) is a refinement whose head
# keeps the parameters and `result` in scope too, as the compiler's `xa-mod-rw-ret-sig` reads it: qualified with an
# empty scope, a parameter `lim` read by `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`.
# A record return keeps that scope for its field specs (`xae-mod-rw-type-lex`), and so does a container return, whose
# element specs read `lim` in `-> (vec (i64 p (funcall lim p)))`; a container whose element types reach a spec
# (`xae-t12-mod-ctr-spec-p`) is that type even when the spec reads `result`: as a predicate, `(i64 p (> p (len result)))`
# had its binder `p` qualified like a module helper.
def xae_mod_rw_ret_sig(rawret, lex, env):
    typs = xae_mod_all_types_map(env)
    aliases = al_at(env, 5)
    modmap = al_at(env, 6)
    tpset = xae_mod_env_tpset(env)
    if (pairp(rawret) and al_num_eq(xae_proper_list_len_loop(rawret, 0), 2)):
        t0 = head(rawret)
        p0 = head(tail(rawret))
        res_tp = al_bool(("result" in tpset))
        res_ty = (
            lambda ar:
                (al_bool((not (ar is None))) and al_bool(al_num_eq(ar, 0)))
        )(xae_mod_lookup_type_arity("result", typs, aliases, modmap))
        t0_non_atomic = (
            (
                (
                    lambda ts:
                        (
                            True
                            if al_equal(ts, "values")
                            else (
                                True
                                if al_equal(ts, "fn")
                                else (
                                    True
                                    if al_equal(ts, "function")
                                    else (
                                        True
                                        if al_equal(ts, "struct")
                                        else (
                                            True
                                            if al_equal(ts, "dyn")
                                            else (True if al_equal(ts, "?") else (True if al_equal(ts, "tuple") else xae_t15_record_head_p(ts)))
                                        )
                                    )
                                )
                            )
                        )
                )(string_downcase(str(t0)))
                if (not (t0 is None))
                else None
            )
            if symbolp(t0)
            else None
        )
        has_res = (xae_ret_mentions_result_p(p0) if (not al_truthy(res_tp)) else None)
        if (pairp(t0) and
            ((pairp(p0) and (not al_truthy(xae_t12_quote_type_p(p0)))) or
                (al_eq(p0, sym("result")) and (not al_truthy(res_tp)) and (not al_truthy(res_ty))))):
            return [
                xae_mod_rw_type_lex(t0, tpset, env, map_put(lex, "result", True)),
                xae_mod_rw_expr(p0, map_put(lex, "result", True), env)
            ]
        elif ((not al_truthy(res_tp)) and
            (not al_truthy(res_ty)) and
            (not al_truthy(t0_non_atomic)) and
            al_eq(p0, sym("result"))):
            return [xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", True), env)]
        elif (not pairp(p0)):
            return xae_mod_rw_type(rawret, tpset, env)
        elif (symbolp(t0) and (not (t0 is None))):
            ts = string_downcase(str(t0))
            if (al_equal(ts, "values") or al_equal(ts, "?") or al_truthy(xae_t15_record_head_p(ts))):
                return xae_mod_rw_type_lex(rawret, tpset, env, map_put(lex, "result", True))
            elif (al_equal(ts, "fn") or
                al_equal(ts, "function") or
                al_equal(ts, "struct") or
                al_equal(ts, "dyn") or
                al_equal(ts, "tuple")):
                return xae_mod_rw_type(rawret, tpset, env)
            elif (al_equal(ts, "list") or
                al_equal(ts, "vec") or
                al_equal(ts, "pvec") or
                al_equal(ts, "!vec") or
                al_equal(ts, "map") or
                al_equal(ts, "!map") or
                al_equal(ts, "pair") or
                al_equal(ts, "future")):
                if ((al_truthy(has_res) or al_truthy(xae_ret_pred_head_p(p0))) and
                    (not al_truthy(xae_t12_mod_ctr_spec_p(rawret, tpset, env)))):
                    return [xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", True), env)]
                else:
                    return xae_mod_rw_type_lex(rawret, tpset, env, map_put(lex, "result", True))
            else:
                ar = xae_mod_lookup_type_arity(ts, typs, aliases, modmap)
                if ((not (ar is None)) and (ar > 0)):
                    if (al_num_eq(ar, 1) and
                        (not al_truthy(has_res)) and
                        al_truthy(xae_mod_type_expr_p(p0, typs, aliases, modmap, tpset))):
                        return xae_mod_rw_type(rawret, tpset, env)
                    elif al_truthy(has_res):
                        return [xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", True), env)]
                    else:
                        return xae_mod_rw_type(rawret, tpset, env)
                elif al_truthy(xae_mod_type_expr_p(rawret, typs, aliases, modmap, tpset)):
                    return xae_mod_rw_type(rawret, tpset, env)
                else:
                    return [xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", True), env)]
        else:
            return [xae_mod_rw_type(t0, tpset, env), xae_mod_rw_expr(p0, map_put(lex, "result", True), env)]
    else:
        return xae_mod_rw_type_lex(rawret, tpset, env, map_put(lex, "result", True))

# Rewrites leading requires/decreases/ensures contract clauses (binding result in ensures) followed by body forms.
def xae_mod_rw_contracts_body(xs, lex, env, acc):
    if (xs is None):
        return reverse(acc)
    else:
        f = head(xs)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "ensures"):
                return xae_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), xae_mod_rw_exprs(tail(f), map_put(lex, "result", True), env)), acc))
            elif (al_equal(hn, "requires") or al_equal(hn, "decreases")):
                return xae_mod_rw_contracts_body(tail(xs), lex, env, cons(cons(head(f), xae_mod_rw_exprs(tail(f), lex, env)), acc))
            else:
                return append(reverse(acc), xae_mod_rw_exprs(xs, lex, env))
        else:
            return append(reverse(acc), xae_mod_rw_exprs(xs, lex, env))

# the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
def xae_mod_env_mt(env):
    return [
        al_at(env, 0),
        al_at(env, 1),
        al_at(env, 2),
        al_at(env, 3),
        al_at(env, 4),
        al_at(env, 5),
        al_at(env, 6),
        True,
        al_at(env, 8),
        al_at(env, 9),
        al_at(env, 10),
        xae_mod_env_tpset(env),
        al_vec_get_or(env, 12, {})
    ]

# names of the module's function definitions that some flowing position names (they get a macro-time copy)
def xae_mfl_copyset(forms, fv, acc):
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        return xae_mfl_copyset(tail(forms), fv, (
            lambda dnm:
                (
                    map_put(acc, string_downcase(str(dnm)), True)
                    if ((not (dnm is None)) and (string_downcase(str(dnm)) in fv))
                    else acc
                )
        )((
                xae_def_hdr_name(head(tail(f)))
                if (pairp(f) and
                    symbolp(head(f)) and
                    pairp(tail(f)) and
                    pairp(tail(tail(f))) and
                    al_truthy((
                        lambda hn:
                            (
                                al_equal(hn, "def") or
                                (al_equal(hn, "defun") or (al_equal(hn, "def-") or al_equal(hn, "defun-local")))
                            )
                    )(string_downcase(str(head(f))))))
                else None
            )))

# Rewrites a def/defun/def-/defun-local definition, qualifying its name, params, return sig, contracts, and body.
def xae_mod_rw_def_form(f, env):
    curmod = al_at(env, 0)
    hdr = head(tail(f))
    hinfo = xae_parse_fn_hdr(hdr)
    fnm = al_at(hinfo, 0)
    tpset = al_at(hinfo, 2)
    nfnm = (fnm if (curmod is None) else string_to_symbol((curmod + "/" + string_downcase(str(fnm)))))
    nhdr = (cons(nfnm, tail(xae_mod_rw_def_hdr_cons(hdr, env))) if pairp(hdr) else nfnm)
    env1 = xae_mod_env_with_tpset(env, tpset)
    pr = xae_mod_rw_params(nth(2, f), {}, env1)
    nparams = head(pr)
    lex0 = tail(pr)
    after = tail(tail(tail(f)))
    hasret = (pairp(after) and (symbolp(head(after)) and al_equal(string_downcase(str(head(after))), "->")))
    nret = (xae_mod_rw_ret_sig(head(tail(after)), lex0, env1) if al_truthy(hasret) else None)
    after1 = (tail(tail(after)) if al_truthy(hasret) else after)
    hascap = (
        (
            al_or(
                xae_sym_bang_p(head(after1)),
                lambda: (xae_sym_bang_p(head(head(after1))) if pairp(head(after1)) else None)
            )
            if pairp(tail(after1))
            else None
        )
        if pairp(after1)
        else None
    )
    rawcap = (head(after1) if al_truthy(hascap) else None)
    rem = (tail(after1) if al_truthy(hascap) else after1)
    nbody = xae_mod_rw_contracts_body(rem, lex0, env1, None)
    withcap = (cons(rawcap, nbody) if al_truthy(hascap) else nbody)
    nrest = (cons(sym("->"), cons(nret, withcap)) if al_truthy(hasret) else withcap)
    return cons(head(f), cons(nhdr, cons(nparams, nrest)))

# Rewrites field type annotations inside a module struct or ADT variant declaration, keeping extra spec elements and an
# improper tail verbatim so the expanded declaration is still rejected exactly as it would be at top level.
def xae_mod_rw_struct_fields(fields, tpset, env, acc):
    if (fields is None):
        return reverse(acc)
    elif (not pairp(fields)):
        return xae_rev_onto(acc, fields)
    else:
        sp = head(fields)
        if (pairp(sp) and pairp(tail(sp))):
            return xae_mod_rw_struct_fields(tail(fields), tpset, env, cons(
                cons(
                    head(sp),
                    cons(
                        xae_mod_rw_type_lex(head(tail(sp)), tpset, env, xae_t12_field_lex(sp)),
                        xae_t12_mod_rw_field_tail(sp, env)
                    )
                ),
                acc
            ))
        else:
            return xae_mod_rw_struct_fields(tail(fields), tpset, env, cons(sp, acc))

# Prepends the reversed accumulator onto tail (restoring source order before an improper tail).
def xae_rev_onto(acc, tail_2):
    if pairp(acc):
        return xae_rev_onto(tail(acc), cons(head(acc), tail_2))
    else:
        return tail_2

# Auto-promotes bare-symbol field specs naming a 0-arity module/imported/outer type, in-scope value generic
# type parameter, or nullary builtin value type to `(<low> <Type>)` before module qualification, preserving
# improper tails verbatim so malformed field lists stay rejected.
def xae_mod_promote_fields(fields, typs, tpset, acc):
    if (fields is None):
        return reverse(acc)
    elif (not pairp(fields)):
        return xae_rev_onto(acc, fields)
    else:
        sp = head(fields)
        bare = (symbolp(sp) and (al_bool((not (sp is None))) and al_bool((not al_eq(sp, True)))))
        if (bare is None):
            return xae_mod_promote_fields(tail(fields), typs, tpset, cons(sp, acc))
        else:
            fnm = string_downcase(str(sp))
            ar = typs.get(fnm)
            prom = (al_bool(al_num_eq(ar, 0)) if numberp(ar) else (True if ((fnm in tpset) and (al_len(fnm) > 0) and (not al_num_eq(al_at(fnm, 0), 33))) else xae_promotable_builtin_p(sp)))
            return xae_mod_promote_fields(tail(fields), typs, tpset, cons(([string_to_symbol(fnm), sp] if al_truthy(prom) else sp), acc))

# Rewrites ADT variant constructors and field types, auto-promoting bare 0-arity type fields before qualifying
# variant names and field types, and keeping malformed variants and improper tails verbatim.
def xae_mod_rw_data_vars(vars, curmod, typs, tpset, env, acc):
    if (vars is None):
        return reverse(acc)
    elif (not pairp(vars)):
        return xae_rev_onto(acc, vars)
    else:
        v = head(vars)
        if symbolp(v):
            vn = string_downcase(str(v))
            nv = (v if (curmod is None) else string_to_symbol((curmod + "/" + vn)))
            return xae_mod_rw_data_vars(tail(vars), curmod, typs, tpset, env, cons(nv, acc))
        elif pairp(v):
            vn = string_downcase(str(head(v)))
            nv = (head(v) if (curmod is None) else string_to_symbol((curmod + "/" + vn)))
            fspecs = xae_mod_promote_fields(tail(v), typs, tpset, None)
            rfs = xae_mod_rw_struct_fields(fspecs, tpset, env, None)
            return xae_mod_rw_data_vars(tail(vars), curmod, typs, tpset, env, cons(cons(nv, rfs), acc))
        else:
            return xae_mod_rw_data_vars(tail(vars), curmod, typs, tpset, env, cons(v, acc))

# Qualifies a bare or generic struct/data header type name with the enclosing module prefix.
def xae_mod_rw_top_hdr(hdr, curmod):
    if (curmod is None):
        return hdr
    elif symbolp(hdr):
        return string_to_symbol((curmod + "/" + string_downcase(str(hdr))))
    else:
        return cons(string_to_symbol((curmod + "/" + string_downcase(str(head(hdr))))), tail(hdr))

# the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
def xae_mod_rw_def_copy(f, env):
    curmod = al_at(env, 0)
    hdr = head(tail(f))
    fnm = xae_def_hdr_name(hdr)
    lowfn = ("" if (fnm is None) else string_downcase(str(fnm)))
    if ((not (curmod is None)) and
        (not (fnm is None)) and
        (al_len(env) > 10) and
        (lowfn in al_at(env, 10))):
        mhsym = string_to_symbol(("__xa_mh_" + lowfn))
        mhhdr = (cons(mhsym, tail(hdr)) if pairp(hdr) else mhsym)
        cf = xae_mod_rw_def_form(cons(head(f), cons(mhhdr, tail(tail(f)))), xae_mod_env_mt(env))
        return cons(sym("defun-local"), tail(cf))
    else:
        return None

# Qualifies a trait binder or a method of the named trait under the declaring module.
# Rejects a source slash rather than letting a binder claim another module's name.
# local
def xae_mod_qualify_trait_binder(s: str, curmod, tdisp) -> str:
    nm = string_downcase(str(s))
    if (string_find(nm, "/", 0) >= 0):
        return xae_raise(
            (
                ("Trait error: invalid trait name " + nm)
                if (tdisp is None)
                else ("Trait error: invalid method name " + nm + " in trait " + tdisp)
            )
        )
    elif (curmod is None):
        return string_to_symbol(nm)
    else:
        return string_to_symbol((curmod + "/" + nm))

# Qualifies the `requires` / `ensures` / `decreases` clauses of a trait method signature (no body follows them,
# so unlike a function's contracts every remaining clause is one).
def xae_mod_rw_trait_ctrs(cs, lex, env, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        c = head(cs)
        if (pairp(c) and symbolp(head(c)) and al_truthy(xae_proper_list_p(c))):
            elex = (map_put(lex, "result", True) if al_equal(string_downcase(str(head(c))), "ensures") else lex)
            return xae_mod_rw_trait_ctrs(tail(cs), lex, env, cons(cons(head(c), xae_mod_rw_exprs(tail(c), elex, env)), acc))
        else:
            return xae_mod_rw_trait_ctrs(tail(cs), lex, env, cons(c, acc))

# Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
# the trait validator to report. The return goes through `xae-mod-rw-ret-sig`, as an impl method's does (`tpset` rides
# on the env): read as a plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became
# `m/pos-p`, and every impl was rejected for returning a different type.
def xae_mod_rw_trait_msig(rest, lex, tpset, env):
    if (not (pairp(rest) and
        symbolp(head(rest)) and
        (not (head(rest) is None)) and
        al_equal(string_downcase(str(head(rest))), "->") and
        pairp(tail(rest)))):
        return rest
    else:
        nret = xae_mod_rw_ret_sig(head(tail(rest)), lex, xae_mod_env_with_tpset(env, tpset))
        tail_2 = tail(tail(rest))
        has = (xae_trait_cap_form_p(head(tail_2)) if pairp(tail_2) else None)
        ctrs = xae_mod_rw_trait_ctrs((tail(tail_2) if al_truthy(has) else tail_2), lex, env, None)
        wcap = (cons(head(tail_2), ctrs) if al_truthy(has) else ctrs)
        return cons(head(rest), cons(nret, wcap))

# Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
# module and every type and contract expression is resolved in the module's scope. A default `(def m ...)` method
# is qualified like an impl method, with the trait's type parameter kept unqualified.
def xae_mod_rw_trait_method(m, curmod, tpset, env, tdisp: str):
    if al_truthy(xae_t15_assoc_form_p(m)):
        return xae_t15_mod_rw_assoc_decl(m, curmod, env, tdisp)
    elif (pairp(m) and al_truthy(xae_impl_def_head_p(head(m)))):
        return xae_mod_rw_impl_method(m, curmod, xae_mod_env_with_tpset(env, tpset), tdisp)
    elif (not (pairp(m) and
        symbolp(head(m)) and
        (not (head(m) is None)) and
        al_truthy(xae_proper_list_p(m)) and
        pairp(tail(m)))):
        return m
    else:
        nm = xae_mod_qualify_trait_binder(head(m), curmod, tdisp)
        env1 = xae_mod_env_with_tpset(env, tpset)
        pr = xae_mod_rw_params(head(tail(m)), {}, env1)
        nsig = xae_mod_rw_trait_msig(tail(tail(m)), tail(pr), tpset, env1)
        return cons(nm, cons(head(pr), nsig))

# Resolves the trait names of a `:super` spec (one `(Eq a)` entry or a list of them) in the module's scope.
def xae_mod_rw_super_spec(spec, env):
    if (pairp(spec) and symbolp(head(spec)) and (not (head(spec) is None))):
        return cons(xae_mod_rw_sym(head(spec), {}, None, env), tail(spec))
    elif (pairp(spec) and al_truthy(xae_proper_list_p(spec))):
        return xae_mod_rw_super_list(spec, env, None)
    else:
        return spec

# Resolves each entry of a supertrait list.
def xae_mod_rw_super_list(es, env, acc):
    if (not pairp(es)):
        return reverse(acc)
    else:
        return xae_mod_rw_super_list(tail(es), env, cons(
            (
                cons(xae_mod_rw_sym(head(head(es)), {}, None, env), tail(head(es)))
                if (pairp(head(es)) and symbolp(head(head(es))) and (not (head(head(es)) is None)))
                else head(es)
            ),
            acc
        ))

# Qualifies every method declaration of one trait.
def xae_mod_rw_trait_methods(ms, curmod, tpset, env, tdisp: str, acc):
    if (not pairp(ms)):
        return reverse(acc)
    else:
        return xae_mod_rw_trait_methods(tail(ms), curmod, tpset, env, tdisp, cons(xae_mod_rw_trait_method(head(ms), curmod, tpset, env, tdisp), acc))

# Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name`
# and each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept
# private and aliased exactly as a struct or a function of the same module is.
def xae_mod_rw_trait_form(f, env):
    curmod = al_at(env, 0)
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    if (not (al_truthy(xae_proper_list_p(f)) and
        pairp(hdr) and
        al_truthy(xae_proper_list_p(hdr)) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)))):
        return xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
    else:
        tdisp = string_downcase(str(head(hdr)))
        nname = xae_mod_qualify_trait_binder(head(hdr), curmod, None)
        tpset = xae_mod_tp_set(tail(hdr), {})
        body = tail(tail(f))
        sup = (
            (pairp(tail(body)) if al_truthy(xae_super_kw_p(head(body))) else None)
            if pairp(body)
            else None
        )
        nsup = ([head(body), xae_mod_rw_super_spec(head(tail(body)), env)] if al_truthy(sup) else None)
        nms = xae_mod_rw_trait_methods((tail(tail(body)) if al_truthy(sup) else body), curmod, tpset, env, tdisp, None)
        return cons(head(f), cons(cons(nname, tail(hdr)), append(nsup, nms)))

# Collects the type-parameter names of a `(Name a)` trait header, so the trait's own type parameter stays
# unqualified in every method signature.
def xae_mod_tp_set(ps, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(ps)):
        return acc
    else:
        return xae_mod_tp_set(tail(ps), (
            map_put(acc, string_downcase(str(head(ps))), True)
            if (symbolp(head(ps)) and (not (head(ps) is None)))
            else acc
        ))

# Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
# module writing the impl, and its signature, contracts and body are resolved in that module's scope.
def xae_mod_rw_impl_method(d, curmod, env, tdisp: str):
    if al_truthy(xae_t15_assoc_form_p(d)):
        return xae_t15_mod_rw_assoc_bind(d, env)
    elif (not (pairp(d) and
        symbolp(head(d)) and
        al_truthy(xae_proper_list_p(d)) and
        al_truthy(xae_impl_def_head_p(head(d))) and
        pairp(tail(d)) and
        symbolp(head(tail(d))) and
        (not (head(tail(d)) is None)) and
        pairp(tail(tail(d))))):
        return d
    else:
        nm = xae_mod_qualify_trait_binder(head(tail(d)), curmod, tdisp)
        pr = xae_mod_rw_params(nth(2, d), {}, env)
        lex = tail(pr)
        after = tail(tail(tail(d)))
        hasret = (
            pairp(after) and
            (
                symbolp(head(after)) and
                (al_bool((not (head(after) is None))) and al_equal(string_downcase(str(head(after))), "->"))
            )
        )
        nret = (xae_mod_rw_ret_sig(head(tail(after)), lex, env) if al_truthy(hasret) else None)
        after1 = (tail(tail(after)) if al_truthy(hasret) else after)
        hascap = (
            (xae_trait_cap_form_p(head(after1)) if pairp(tail(after1)) else None)
            if pairp(after1)
            else None
        )
        rawcap = (head(after1) if al_truthy(hascap) else None)
        rem = (tail(after1) if al_truthy(hascap) else after1)
        nbody = xae_mod_rw_contracts_body(rem, lex, env, None)
        withcap = (cons(rawcap, nbody) if al_truthy(hascap) else nbody)
        nrest = (cons(sym("->"), cons(nret, withcap)) if al_truthy(hasret) else withcap)
        return cons(head(d), cons(nm, cons(head(pr), nrest)))

# Qualifies every method of one impl block.
def xae_mod_rw_impl_methods(ds, curmod, env, tdisp: str, acc):
    if (not pairp(ds)):
        return reverse(acc)
    else:
        return xae_mod_rw_impl_methods(tail(ds), curmod, env, tdisp, cons(xae_mod_rw_impl_method(head(ds), curmod, env, tdisp), acc))

# Qualifies an `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
# declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps
# private), and the target type through the same type scope every signature uses, so one `(trait, type)` pair
# names one impl across the whole program wherever either side was declared.
def xae_mod_rw_impl_form(f, env):
    if al_truthy(xae_impl_par_form_p(tail(f))):
        return xae_mod_rw_impl_par_form(f, env)
    else:
        return xae_mod_rw_impl_plain_form(f, env)

# Type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
def xae_mod_cs_tp_set(cs, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(cs)):
        return acc
    elif (symbolp(head(cs)) and
        (not (head(cs) is None)) and
        al_equal(string_downcase(str(head(cs))), ":where")):
        return acc
    else:
        return xae_mod_cs_tp_set(tail(cs), (map_put(acc, string_downcase(str(head(cs))), True) if (symbolp(head(cs)) and (not (head(cs) is None))) else (map_put(acc, string_downcase(str(head(head(cs)))), True) if (pairp(head(cs)) and symbolp(head(head(cs))) and (not (head(head(cs)) is None))) else acc)))

# Qualifies a parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`: constraint and trait names resolve
# in the module's scope, the target and method signatures keep the impl's type parameters unqualified.
def xae_mod_rw_impl_par_form(f, env):
    curmod = al_at(env, 0)
    cs = head(tail(f))
    h = nth(2, f)
    tdisp = string_downcase(str(head(h)))
    tpset = xae_mod_cs_tp_set(cs, {})
    env1 = xae_mod_env_with_tpset(env, tpset)
    ncs = xae_mod_rw_hdr_tcons(cs, env, None)
    ntr = xae_mod_rw_sym(head(h), {}, None, env)
    ntys = xae_mod_rw_type_list(tail(h), tpset, env1, None)
    nds = xae_mod_rw_impl_methods(tail(tail(tail(f))), curmod, env1, tdisp, None)
    return cons(head(f), cons(ncs, cons(cons(ntr, ntys), nds)))

# Qualifies a plain `(impl (Trait Type ...) defs ...)` (see xae-mod-rw-impl-form).
def xae_mod_rw_impl_plain_form(f, env):
    curmod = al_at(env, 0)
    hdr = (head(tail(f)) if pairp(tail(f)) else None)
    if (not (al_truthy(xae_proper_list_p(f)) and
        pairp(hdr) and
        (xae_proper_list_len_loop(hdr, 0) >= 2) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None)))):
        return xae_raise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)")
    else:
        tdisp = string_downcase(str(head(hdr)))
        ntr = xae_mod_rw_sym(head(hdr), {}, None, env)
        ntys = xae_mod_rw_type_list(tail(hdr), {}, env, None)
        nds = xae_mod_rw_impl_methods(tail(tail(f)), curmod, env, tdisp, None)
        return cons(head(f), cons(cons(ntr, ntys), nds))

# Resolves the trait names of one `(a Ord ...)` constrained type parameter of a def header in the module's
# scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
def xae_mod_rw_hdr_tnames(ts, env, acc):
    if (ts is None):
        return reverse(acc)
    elif (not pairp(ts)):
        return xae_rev_onto(acc, ts)
    else:
        return xae_mod_rw_hdr_tnames(tail(ts), env, cons(
            (
                xae_mod_rw_sym(head(ts), {}, None, env)
                if (symbolp(head(ts)) and (not (head(ts) is None)))
                else head(ts)
            ),
            acc
        ))

# Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
def xae_mod_rw_hdr_tcon(p, env):
    if (pairp(p) and
        al_truthy(xae_proper_list_p(p)) and
        symbolp(head(p)) and
        (not (head(p) is None)) and
        pairp(tail(p))):
        return cons(head(p), xae_mod_rw_hdr_tnames(tail(p), env, None))
    else:
        return p

# Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
def xae_mod_rw_hdr_tcons(ps, env, acc):
    if (ps is None):
        return reverse(acc)
    elif (not pairp(ps)):
        return xae_rev_onto(acc, ps)
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        al_equal(string_downcase(str(head(ps))), ":where")):
        return append(reverse(acc), cons(head(ps), xae_t15_mod_rw_where_list(tail(ps), env, None)))
    else:
        return xae_mod_rw_hdr_tcons(tail(ps), env, cons(xae_mod_rw_hdr_tcon(head(ps), env), acc))

# Resolves the trait constraints of a definition header before it is qualified.
def xae_mod_rw_def_hdr_cons(hdr, env):
    if (pairp(hdr) and
        al_truthy(xae_proper_list_p(hdr)) and
        symbolp(head(hdr)) and
        (not (head(hdr) is None))):
        return cons(head(hdr), xae_mod_rw_hdr_tcons(tail(hdr), env, None))
    else:
        return hdr

# Flattens modules and imports into top-level qualified forms, returning `(rewritten-forms . top-unqual)` so trait
# checks can reject unqualified top-level imports colliding with trait methods (including macro-generated traits).
def xae_mod_rw_top_list_u(outer_types, forms, env, stk, acc):
    if (forms is None):
        if (stk is None):
            return cons(reverse(acc), al_at(env, 4))
        else:
            top = head(stk)
            return xae_mod_rw_top_list_u(outer_types, tail(top), head(top), tail(stk), acc)
    else:
        f = head(forms)
        curmod = al_at(env, 0)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "module"):
                mname = string_downcase(str(head(tail(f))))
                mrec = (al_at(env, 6)).get(mname)
                mfl = xae_mfl_module(tail(tail(f)))
                menv = [
                    mname,
                    al_at(mrec, 1),
                    al_at(mrec, 2),
                    al_at(mrec, 3),
                    {},
                    {},
                    al_at(env, 6),
                    None,
                    tail(mfl),
                    head(mfl),
                    ({} if al_num_eq(al_len(head(mfl)), 0) else xae_mfl_copyset(tail(tail(f)), head(mfl), {})),
                    {},
                    outer_types
                ]
                return xae_mod_rw_top_list_u(outer_types, tail(tail(f)), menv, cons(cons(env, tail(forms)), stk), acc)
            elif al_equal(hn, "import"):
                res = xae_mod_process_import(f, curmod, al_at(env, 1), al_at(env, 4), al_at(env, 5), al_at(env, 6))
                nenv = [
                    curmod,
                    al_at(env, 1),
                    al_at(env, 2),
                    al_at(env, 3),
                    head(res),
                    tail(res),
                    al_at(env, 6),
                    None,
                    al_at(env, 8),
                    al_at(env, 9),
                    al_at(env, 10),
                    al_vec_get_or(env, 11, {}),
                    al_vec_get_or(env, 12, {})
                ]
                return xae_mod_rw_top_list_u(outer_types, tail(forms), nenv, stk, acc)
            elif al_equal(hn, "export"):
                if (curmod is None):
                    return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(f, acc))
                else:
                    return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, acc)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                cp = xae_mod_rw_def_copy(f, env)
                return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, (
                    cons(xae_mod_rw_def_form(f, env), acc)
                    if (cp is None)
                    else cons(cp, cons(xae_mod_rw_def_form(f, env), acc))
                ))
            elif al_equal(hn, "defmacro"):
                if ((not al_truthy(xae_proper_list_p(f))) or
                    (xae_proper_list_len_loop(f, 0) < 4) or
                    (not symbolp(head(tail(f))))):
                    return xae_raise("Malformed defmacro")
                else:
                    fnm = head(tail(f))
                    nfnm = (fnm if (curmod is None) else string_to_symbol((curmod + "/" + string_downcase(str(fnm)))))
                    ps = nth(2, f)
                    mlex = xae_mac_bind_ps(ps, {})
                    menv2 = (
                        env
                        if ((curmod is None) and
                            al_num_eq(al_len(al_at(env, 4)), 0) and
                            al_num_eq(al_len(al_at(env, 5)), 0))
                        else xae_mod_env_mt(env)
                    )
                    nbody = xae_mod_rw_exprs(tail(tail(tail(f))), mlex, menv2)
                    return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(cons(sym("defmacro"), cons(nfnm, cons(ps, nbody))), acc))
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error")
                _pchk = (True if al_truthy(xae_proper_list_p(f)) else xae_raise("Struct error: malformed struct form"))
                tpset = xae_tparam_set(al_at(hinfo, 2), {})
                typs = map_merge(outer_types, xae_mod_all_types_map(env))
                fields0 = xae_mod_raw_struct_fields(tail(tail(f)), tpset, typs)
                fields = xae_mod_promote_fields(fields0, typs, tpset, None)
                qname = (al_at(hinfo, 0) if (curmod is None) else (curmod + "/" + al_at(hinfo, 0)))
                _fchk = xae_validate_fields(fields, "Struct error", qname, {})
                nhdr = xae_mod_rw_top_hdr(head(tail(f)), curmod)
                nfs = xae_mod_rw_struct_fields(fields, tpset, env, None)
                return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(cons(head(f), cons(nhdr, nfs)), acc))
            elif al_equal(hn, "data"):
                hinfo = xae_parse_type_hdr(head(tail(f)), "Data error")
                tpset = xae_tparam_set(al_at(hinfo, 2), {})
                typs = map_merge(outer_types, xae_mod_all_types_map(env))
                nhdr = xae_mod_rw_top_hdr(head(tail(f)), curmod)
                nvs = xae_mod_rw_data_vars(tail(tail(f)), curmod, typs, tpset, env, None)
                return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(cons(sym("data"), cons(nhdr, nvs)), acc))
            elif al_equal(hn, "type"):
                if (not al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
                    return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
                else:
                    hinfo = xae_parse_type_alias_hdr(head(tail(f)))
                    tpset = xae_tparam_set(al_at(hinfo, 2), {})
                    nhdr = xae_mod_rw_top_hdr(head(tail(f)), curmod)
                    nrhs = xae_mod_rw_type(nth(2, f), tpset, env)
                    return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons([sym("type"), nhdr, nrhs], acc))
            elif al_equal(hn, "defvar"):
                return xae_raise("Pure error: Alien is strictly pure; defvar is not supported")
            elif al_equal(hn, "trait"):
                rw = xae_mod_rw_trait_form(f, env)
                outf = (rw if (curmod is None) else [sym("__xa_mod_top"), curmod, rw])
                return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(outf, acc))
            elif al_equal(hn, "impl"):
                rw = xae_mod_rw_impl_form(f, env)
                outf = (rw if (curmod is None) else [sym("__xa_mod_top"), curmod, rw])
                return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(outf, acc))
            else:
                rw = xae_mod_rw_expr(f, {}, env)
                outf = (rw if (curmod is None) else [sym("__xa_mod_top"), curmod, rw])
                return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(outf, acc))
        else:
            rw = xae_mod_rw_expr(f, {}, env)
            outf = (rw if (curmod is None) else [sym("__xa_mod_top"), curmod, rw])
            return xae_mod_rw_top_list_u(outer_types, tail(forms), env, stk, cons(outf, acc))

# Increments an authorization count for one legitimate module-flattened qualified declaration.
def xae_mod_ac_inc(k: str, acc: XaeStrIntMap) -> XaeStrIntMap:
    return map_put(acc, k, al_wrap((al_map_get_or(acc, k, 0) + 1)))

# Consumes one authorization count for a qualified declaration, returning `(ok . updated-counts)`.
def xae_mod_ac_consume(k: str, acc: XaeStrIntMap):
    n = al_map_get_or(acc, k, 0)
    if (n > 0):
        return cons(True, map_put(acc, k, al_wrap((n - 1))))
    else:
        return cons(None, acc)

# Tallies legitimate module-qualified defs, macros, structs, ADTs, type aliases, traits (`trt:<name>`) and impls
# (`imp:<module>`, one per impl block a module writes, which flattening wraps in `__xa_mod_top`) emitted by module
# flattening so post-macro enforcement blocks forged `/` declarations.
def xae_mod_build_authcounts(forms: list[Any], acc: XaeStrIntMap) -> XaeStrIntMap:
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "trait") or al_equal(hn, "impl") or al_equal(hn, "__xa_mod_top")):
                return xae_mod_build_authcounts(tail(forms), xae_mod_ac_decl(xae_unwrap_mod_top(f), acc))
            elif ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                (not al_truthy(xae_mh_copy_form_p(f))) and
                (not (xae_def_hdr_name(head(tail(f))) is None))):
                low = string_downcase(str(xae_def_hdr_name(head(tail(f)))))
                return xae_mod_build_authcounts(tail(forms), (xae_mod_ac_inc(("fn:" + low), acc) if (string_find(low, "/", 0) >= 0) else acc))
            elif (al_equal(hn, "defmacro") and symbolp(head(tail(f))) and (not (head(tail(f)) is None))):
                low = string_downcase(str(head(tail(f))))
                return xae_mod_build_authcounts(tail(forms), (xae_mod_ac_inc(("mac:" + low), acc) if (string_find(low, "/", 0) >= 0) else acc))
            elif ((al_equal(hn, "struct") or
                    al_equal(hn, "defstruct") or
                    al_equal(hn, "data") or
                    al_equal(hn, "type")) and
                (not (xae_def_hdr_name(head(tail(f))) is None))):
                low = string_downcase(str(xae_def_hdr_name(head(tail(f)))))
                return xae_mod_build_authcounts(tail(forms), (xae_mod_ac_inc(("typ:" + low), acc) if (string_find(low, "/", 0) >= 0) else acc))
            else:
                return xae_mod_build_authcounts(tail(forms), acc)
        else:
            return xae_mod_build_authcounts(tail(forms), acc)

# Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
# definition or type name, the variant and field names a declaration derives definitions from
# (`xae-mod-chk-mtop-members`) and an `extern-c` binding. Module flattening wraps a module's own trait and impl
# declarations, so those are authorized by `xae-mod-decl-auth` instead.
def xae_mod_chk_mtop_inner_def(inner) -> bool:
    if (pairp(inner) and symbolp(head(inner)) and pairp(tail(inner))):
        hn = string_downcase(str(head(inner)))
        if (al_equal(hn, "def") or
            al_equal(hn, "defun") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun-local") or
            al_equal(hn, "defmacro") or
            al_equal(hn, "struct") or
            al_equal(hn, "defstruct") or
            al_equal(hn, "data") or
            al_equal(hn, "type")):
            nm0 = xae_def_hdr_name(head(tail(inner)))
            if ((not (nm0 is None)) and (string_find(string_downcase(str(nm0)), "/", 0) >= 0)):
                return xae_raise(("Module error: identifier cannot contain '/': " + str(nm0)))
            else:
                return xae_mod_chk_mtop_members(hn, inner)
        elif al_equal(hn, "extern-c"):
            return xae_mod_chk_names_own(xae_mod_decl_names(hn, inner), None)
        else:
            return True
    else:
        return True

# The `xae-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
# member names that are names under every struct reading (`xae-mod-gen-sure-fields`; xa-mod-chk-mtop-members).
def xae_mod_chk_mtop_members(hn: str, f) -> bool:
    if al_equal(hn, "data"):
        return xae_mod_chk_variant_members(tail(tail(f)), "")
    elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
        return xae_mod_chk_no_slash_names(xae_mod_gen_sure_fields(tail(tail(f))))
    else:
        return True

# The lowercase names declaration `f` (head `hn`) binds globally, in order (xa-mod-decl-names): a trait's name (`""`
# when its header is malformed) and then its members, an impl's methods, or an `extern-c` binding.
def xae_mod_decl_names(hn: str, f) -> list[str]:
    a1 = (head(tail(f)) if pairp(tail(f)) else None)
    if al_equal(hn, "trait"):
        return cons(
            (
                string_downcase(str(head(a1)))
                if (pairp(a1) and symbolp(head(a1)) and (not (head(a1) is None)))
                else ""
            ),
            reverse(xae_mod_trait_members((tail(tail(f)) if pairp(tail(f)) else None), None))
        )
    elif al_equal(hn, "impl"):
        return reverse(xae_mod_impl_members(tail(f), None))
    elif (symbolp(a1) and (not (a1 is None))):
        return [string_downcase(str(a1))]
    else:
        return None

# The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
# method (`xae-impl-def-head-p`, as module flattening reads it) and associated type `(:type Name ...)`; the `:super`
# clause names other traits and is skipped (xa-mod-trait-members).
def xae_mod_trait_members(ms, acc: list[str]) -> list[str]:
    if (not pairp(ms)):
        return acc
    elif (al_truthy(xae_super_kw_p(head(ms))) and pairp(tail(ms))):
        return xae_mod_trait_members(tail(tail(ms)), acc)
    else:
        m = head(ms)
        s = (None if (not pairp(m)) else ((head(tail(m)) if pairp(tail(m)) else None) if (al_truthy(xae_t15_assoc_form_p(m)) or al_truthy(xae_impl_def_head_p(head(m)))) else head(m)))
        return xae_mod_trait_members(tail(ms), (cons(string_downcase(str(s)), acc) if (symbolp(s) and (not (s is None))) else acc))

# The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed); the first one's module
# owns the impl (xa-mod-impl-members).
def xae_mod_impl_members(xs, acc: list[str]) -> list[str]:
    if (not pairp(xs)):
        return acc
    else:
        x = head(xs)
        return xae_mod_impl_members(tail(xs), (
            cons(string_downcase(str(head(tail(x)))), acc)
            if (pairp(x) and
                al_truthy(xae_impl_def_head_p(head(x))) and
                pairp(tail(x)) and
                symbolp(head(tail(x))) and
                (not (head(tail(x)) is None)))
            else acc
        ))

# Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
# `own/<member>`, so nil `own` admits `/`-free names only (xa-mod-chk-names-own).
def xae_mod_chk_names_own(names, own) -> bool:
    if (not pairp(names)):
        return True
    elif ((string_find(head(names), "/", 0) >= 0) and
        ((own is None) or (not al_equal(xae_name_mod(head(names)), own)))):
        return xae_raise(("Module error: identifier cannot contain '/': " + head(names)))
    else:
        return xae_mod_chk_names_own(tail(names), own)

# Counts one module-flattened trait (`trt:<name>`) or impl (`imp:<module>`) form `f` into `acc`.
def xae_mod_ac_decl(f, acc: XaeStrIntMap) -> XaeStrIntMap:
    hn = xae_mod_gen_head(f)
    names = (xae_mod_decl_names(hn, f) if (al_equal(hn, "trait") or al_equal(hn, "impl")) else None)
    own = (xae_name_mod(head(names)) if pairp(names) else None)
    if (own is None):
        return acc
    elif al_equal(hn, "trait"):
        return xae_mod_ac_inc(("trt:" + head(names)), acc)
    else:
        return xae_mod_ac_inc(("imp:" + own), acc)

# Authorizes trait, impl or `extern-c` form `f` (head `hn`) that module `wown` wraps (nil at top level), returning
# `(ok . counts)`: its names must be members of its owner (the trait's module, or the module of the impl's first
# method), and a module-owned one must sit in that module's own wrapper and consume the count flattening gave it; an
# `extern-c` binding is never module-qualified (xa-mod-enforce-loop).
def xae_mod_decl_auth(hn: str, f, wown, hasauth: bool, ac: XaeStrIntMap):
    names = xae_mod_decl_names(hn, f)
    own = (None if ((not pairp(names)) or al_equal(hn, "extern-c")) else xae_name_mod(head(names)))
    _m = xae_mod_chk_names_own(names, own)
    cr = (cons(True, ac) if (own is None) else (cons(None, ac) if (not al_equal(own, wown)) else (cons(True, ac) if (not al_truthy(hasauth)) else xae_mod_ac_consume((("trt:" + head(names)) if al_equal(hn, "trait") else ("imp:" + own)), ac))))
    if al_truthy(head(cr)):
        return cr
    else:
        return xae_raise(("Module error: identifier cannot contain '/': " + head(names)))

# Records all non-exported module definitions as qualified private keys mapped to their owning module.
def xae_mod_add_privs_for(mname: str, ks: XaeStrList, expmap: XaeStrSet, acc: XaeStrMap) -> XaeStrMap:
    if (ks is None):
        return acc
    else:
        d = head(ks)
        if (d in expmap):
            return xae_mod_add_privs_for(mname, tail(ks), expmap, acc)
        else:
            return xae_mod_add_privs_for(mname, tail(ks), expmap, map_put(acc, (mname + "/" + d), mname))

# Builds the global map of private qualified module symbols used to enforce encapsulation after macro expansion.
def xae_mod_build_privmap_loop(mns: XaeStrList, modmap: dict[str, list[Any]], acc: XaeStrMap) -> XaeStrMap:
    if (mns is None):
        return acc
    else:
        mn = head(mns)
        mrec = modmap.get(mn)
        expmap = al_at(mrec, 0)
        defmap = al_at(mrec, 1)
        return xae_mod_build_privmap_loop(tail(mns), modmap, xae_mod_add_privs_for(mn, map_keys(defmap), expmap, acc))

# Iteratively scans an AST tree and raises a Module error if any private symbol is referenced outside its owning module.
# Impl helpers and specializations are checked as the names they are as private as (`xae-mod-priv-hit`).
def xae_mod_chk_priv_stk(stk: list[Any], privmap: XaeStrMap, ownmod) -> bool:
    if (al_num_eq(al_len(privmap), 0) or (stk is None)):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            hit = xae_mod_priv_hit(string_downcase(str(x)), privmap)
            if ((not (hit is None)) and ((ownmod is None) or (not al_equal(tail(hit), ownmod)))):
                low = head(hit)
                sl = xae_mod_last_slash(low, 0, -1)
                mem = (low if (sl < 0) else al_sub(low, al_wrap((sl + 1)), al_len(low)))
                return xae_raise(("Module error: symbol " + mem + " is not exported by module " + tail(hit)))
            else:
                return xae_mod_chk_priv_stk(rem, privmap, ownmod)
        elif pairp(x):
            return xae_mod_chk_priv_stk(cons(head(x), cons(tail(x), rem)), privmap, ownmod)
        elif vecp(x):
            return xae_mod_chk_priv_stk(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), privmap, ownmod)
        else:
            return xae_mod_chk_priv_stk(rem, privmap, ownmod)

# Generated-name collision guard (twin of the compiler's xa-mod-chk-gen-collisions). Macro output in a `__xa_mod_top`
# wrapper defines global names, so a same-named definition with a different form from another scope (a module, or
# top-level code) would silently rebind the first scope's calls; such a pair is rejected. Tracked: every `/`-free
# `def`/`def-`/`defun`/`defun-local` name and every helper a `/`-free `struct`/`defstruct`/`data` declaration
# generates. One scope may repeat a name (last wins) until a second scope binds it; from then on every definition of
# it, from any scope, must be equivalent. Every declaration's member names are checked for a forged `/` too
# (`xae-mod-chk-decl-members`).
def xae_mod_chk_gen_collisions(forms: list[Any], seen: dict[str, Any]) -> bool:
    units = xae_mod_gen_units(xae_mod_gen_own_all(None, forms, None), None)
    return xae_mod_gen_scan(units, units, seen, None, xae_mod_gen_decls(forms, {}))

# Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
def xae_mod_gen_own_all(own, xs: Any, rest: list[Any]) -> list[Any]:
    return append(xae_mod_gen_own_rev(own, xs, None), rest)

# `(own . x)` for each form x of `xs`, preserving order.
def xae_mod_gen_own_rev(own, xs: Any, acc: list[Any]) -> list[Any]:
    if pairp(xs):
        return xae_mod_gen_own_rev(own, tail(xs), cons(cons(own, head(xs)), acc))
    else:
        return reverse(acc)

# Lowercase head of a top-level form with at least one argument, or "".
def xae_mod_gen_head(f) -> str:
    if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and pairp(tail(f))):
        return string_downcase(str(head(f)))
    else:
        return ""

# Whether `hn` is a definition head (`def`, `def-`, `defun`, `defun-local`).
def xae_mod_gen_def_head_p(hn: str) -> bool:
    return (
        al_equal(hn, "def") or
        (al_equal(hn, "def-") or (al_equal(hn, "defun") or al_equal(hn, "defun-local")))
    )

# Whether `hn` is a struct/data declaration head (`struct`, `defstruct`, `data`).
def xae_mod_gen_decl_head_p(hn: str) -> bool:
    return (al_equal(hn, "struct") or (al_equal(hn, "defstruct") or al_equal(hn, "data")))

# The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
# a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
def xae_mod_gen_units(stk: list[Any], acc: list[Any]) -> list[Any]:
    if (stk is None):
        return reverse(acc)
    else:
        u = head(stk)
        f = tail(u)
        hn = xae_mod_gen_head(f)
        if (al_equal(hn, "__xa_mod_top") and pairp(tail(tail(f)))):
            return xae_mod_gen_units(cons(cons(head(tail(f)), nth(2, f)), tail(stk)), acc)
        elif (al_equal(hn, "progn") and al_truthy(xae_proper_list_p(f))):
            return xae_mod_gen_units(xae_mod_gen_own_all(head(u), tail(f), tail(stk)), acc)
        else:
            return xae_mod_gen_units(tail(stk), cons(u, acc))

# Lowercase header name of a definition or type declaration `f`, or "" when it has none.
def xae_mod_gen_hdr_str(f) -> str:
    nm0 = xae_def_hdr_name(head(tail(f)))
    if (nm0 is None):
        return ""
    else:
        return string_downcase(str(nm0))

# Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xae-mod-gen-note`, `decls` the declared
# types of `xae-mod-gen-decls`.
def xae_mod_gen_scan(rest: list[Any], units: list[Any], seen: dict[str, Any], pins, decls) -> bool:
    if (rest is None):
        return True
    else:
        own = head(head(rest))
        f = tail(head(rest))
        hn = xae_mod_gen_head(f)
        r = ((
            lambda nm:
                (
                    cons(seen, pins)
                    if (al_equal(nm, "") or (string_find(nm, "/", 0) >= 0))
                    else xae_mod_gen_note(nm, own, cons((sym("def") if (al_equal(hn, "def") or al_equal(hn, "defun")) else sym("def-")), tail(f)), units, seen, pins, decls)
                )
        )(xae_mod_gen_hdr_str(f)) if al_truthy(xae_mod_gen_def_head_p(hn)) else ((
            lambda _m:
                xae_mod_gen_note_all(xae_mod_gen_decl_names(hn, f, decls), own, [sym("__xa_gen_decl"), cons((sym("data") if al_equal(hn, "data") else sym("struct")), tail(f))], units, seen, pins, decls)
        )(xae_mod_chk_decl_members(hn, f, decls)) if al_truthy(xae_mod_gen_decl_head_p(hn)) else cons(seen, pins)))
        return xae_mod_gen_scan(tail(rest), units, head(r), tail(r), decls)

# `xae-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
def xae_mod_gen_note_all(names, own, form, units: list[Any], seen: dict[str, Any], pins, decls):
    if (names is None):
        return cons(seen, pins)
    else:
        r = xae_mod_gen_note(head(names), own, form, units, seen, pins, decls)
        return xae_mod_gen_note_all(tail(names), own, form, units, head(r), tail(r), decls)

# Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
# `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
# redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
# definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
# until a comparison first needs `(list (xae-mod-gen-pins units (map) decls))` (xa-mod-gen-note).
def xae_mod_gen_note(nm: str, own, form, units: list[Any], seen: dict[str, Any], pins, decls):
    if (not (nm in seen)):
        return cons(map_put(seen, nm, [own, None, None, form]), pins)
    elif ((nth(1, seen.get(nm)) is None) and al_equal(own, nth(0, seen.get(nm)))):
        return cons(map_put(seen, nm, [own, None, None, form]), pins)
    else:
        e = seen.get(nm)
        pins1 = (
            pins
            if ((not (pins is None)) or al_equal(nth(3, e), form))
            else [xae_mod_gen_pins(units, {}, decls)]
        )
        if al_truthy(xae_mod_gen_same_p(nth(3, e), form, head(pins1))):
            return cons(
                (seen if al_truthy(nth(1, e)) else map_put(seen, nm, [nth(0, e), True, own, nth(3, e)])),
                pins1
            )
        else:
            return xae_raise(("Module error: generated definition `" + nm + "` in " + xae_mod_gen_scope(own) + " conflicts with the one in " + xae_mod_gen_scope((nth(2, e) if (al_truthy(nth(1, e)) and al_equal(own, nth(0, e))) else nth(0, e))) + " (macro-generated definition names are global; give each expansion a distinct name)"))

# Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
def xae_mod_gen_scope(own) -> str:
    if (own is None):
        return "top-level code"
    else:
        return ("module " + str(own))

# The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
# qualified or unnamed one; `decls` as in `xae-mod-gen-sfields` (xa-mod-gen-decl-names).
def xae_mod_gen_decl_names(hn: str, f, decls) -> list[str]:
    nm = xae_mod_gen_hdr_str(f)
    if (al_equal(nm, "") or (string_find(nm, "/", 0) >= 0)):
        return None
    elif al_equal(hn, "data"):
        return xae_mod_gen_variant_names(tail(tail(f)), [(nm + "-p")])
    else:
        return xae_mres_field_names(nm, xae_mod_gen_sfields(head(tail(f)), tail(tail(f)), decls), [("make-" + nm), (nm + "-p")])

# Field specs of struct specs `r2` (header `hdr`), read as `xae-defstruct-raw-fields` does: a lone list spec `(a X)`
# is the typed field `a` when X is surely a type (`xae-mod-gen-sure-type-p`, with the declared types `decls`);
# otherwise it may be the old-syntax field list `a X ...`, decided later against the type table, whose names include
# the typed reading's, so its elements are returned (xa-mod-gen-sfields, which also takes an inline refinement).
def xae_mod_gen_sfields(hdr, r2, decls):
    f0 = (head(r2) if (pairp(r2) and (tail(r2) is None)) else None)
    if (not pairp(f0)):
        return r2
    elif (symbolp(head(f0)) and
        pairp(tail(f0)) and
        (tail(tail(f0)) is None) and
        al_truthy(xae_mod_gen_sure_type_p(head(tail(f0)), hdr, decls))):
        return r2
    else:
        return f0

# Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
# `(C ...)`, a `/`-qualified name, a `!` name (a unique container), a builtin type both readers take bare
# (`xae-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters
# (xa-mod-gen-sure-type-p).
def xae_mod_gen_sure_type_p(x, hdr, decls) -> bool:
    if al_truthy(xae_t21a_ntbase_p(x)):
        return True
    elif pairp(x):
        return ((xae_proper_list_p(x) if (not (head(x) is None)) else None) if symbolp(head(x)) else None)
    elif (symbolp(x) and (not (x is None))):
        s = string_downcase(str(x))
        return (
            True
            if (string_find(s, "/", 0) >= 0)
            else (
                True
                if ((al_len(s) > 1) and al_num_eq(al_at(s, 0), 33))
                else al_or(
                    xae_mod_gen_builtin_type_p(x, s),
                    lambda: (True if (s in decls) else (xae_mod_gen_sym_in_p(s, tail(hdr)) if pairp(hdr) else None))
                )
            )
        )
    else:
        return None

# Builtin type names (`s`, lowercase of symbol `x`) both struct readers take as a bare field type: the known type names
# but the keywords and non-type spellings the compiler's reader refuses (xa-mod-gen-builtin-type-p).
def xae_mod_gen_builtin_type_p(x, s: str) -> bool:
    return (
        al_bool((not (al_equal(s, "values") or
            al_equal(s, "struct") or
            al_equal(s, "data") or
            al_equal(s, "type") or
            al_equal(s, "module") or
            al_equal(s, "import") or
            al_equal(s, "t") or
            al_equal(s, "nil") or
            al_equal(s, "_") or
            al_equal(s, "?") or
            al_equal(s, "tuple"))))
        if al_truthy(xae_known_type_sym_p(x))
        else None
    )

# The lowercase names (a set) of the struct, defstruct, data and type declarations written directly at top level or as
# the form of a `(__xa_mod_top mod form)` wrapper, all registered by the prescan before any struct is read; the
# compiler's reader leaves a `progn` body's declarations unknown, so neither tool counts them (xa-mod-gen-decls).
def xae_mod_gen_decls(forms: list[Any], acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(forms)):
        return acc
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (al_equal(xae_mod_gen_head(f0), "__xa_mod_top") and
                pairp(tail(tail(f0))) and
                (tail(tail(tail(f0))) is None))
            else f0
        )
        hn = xae_mod_gen_head(f)
        hdr = (None if al_equal(hn, "") else head(tail(f)))
        ok = (al_bool(al_num_eq(xae_proper_list_len_loop(f, 0), 3)) if al_equal(hn, "type") else ((symbolp(hdr) or (pairp(hdr) and al_bool((xae_proper_list_len_loop(tail(hdr), 0) > 0)))) if al_truthy(xae_mod_gen_decl_head_p(hn)) else None))
        nm = (xae_mod_gen_hdr_str(f) if al_truthy(ok) else "")
        return xae_mod_gen_decls(tail(forms), (acc if al_equal(nm, "") else map_put(acc, nm, True)))

# Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`): every struct field (read
# with `decls`) and variant field must be `/`-free under any type name, and every variant too under an unqualified type;
# a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/` (xa-mod-chk-decl-members).
def xae_mod_chk_decl_members(hn: str, f, decls) -> bool:
    nm = xae_mod_gen_hdr_str(f)
    sl = xae_mod_last_slash(nm, 0, -1)
    if al_equal(hn, "data"):
        return xae_mod_chk_variant_members(tail(tail(f)), ("" if (sl < 0) else al_sub(nm, 0, al_wrap((sl + 1)))))
    else:
        return xae_mod_chk_no_slash_names(xae_mod_gen_sfields(head(tail(f)), tail(tail(f)), decls))

# Checks data variants `vars` for `xae-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
# of its qualified type (empty for an unqualified type), and a variant field never.
def xae_mod_chk_variant_members(vars, pfx: str) -> bool:
    if (not pairp(vars)):
        return True
    else:
        v = head(vars)
        vs = (head(v) if pairp(v) else v)
        vn = (string_downcase(str(vs)) if (symbolp(vs) and (not (vs is None))) else "")
        own_p = (
            al_bool((al_len(pfx) > 0)) and
            (al_bool((al_len(vn) >= al_len(pfx))) and al_equal(al_sub(vn, 0, al_len(pfx)), pfx))
        )
        _vn = (
            xae_raise(("Module error: identifier cannot contain '/': " + str(vs)))
            if (string_find(vn, "/", (al_len(pfx) if al_truthy(own_p) else 0)) >= 0)
            else True
        )
        _vf = (xae_mod_chk_no_slash_names(tail(v)) if pairp(v) else True)
        return xae_mod_chk_variant_members(tail(vars), pfx)

# Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
def xae_mod_chk_no_slash_names(specs) -> bool:
    if (not pairp(specs)):
        return True
    else:
        fs = xae_mres_field_sym(head(specs))
        _ok = (
            xae_raise(("Module error: identifier cannot contain '/': " + str(fs)))
            if (symbolp(fs) and (not (fs is None)) and (string_find(str(fs), "/", 0) >= 0))
            else True
        )
        return xae_mod_chk_no_slash_names(tail(specs))

# The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)`
# gives only `a` (X is a field only when it is no type, so then it carries no `/`); every other spec list is all
# fields (xa-mod-gen-sure-fields).
def xae_mod_gen_sure_fields(r2):
    f0 = (head(r2) if (pairp(r2) and (tail(r2) is None)) else None)
    if (not pairp(f0)):
        return r2
    elif (symbolp(head(f0)) and pairp(tail(f0)) and (tail(tail(f0)) is None)):
        return [head(f0)]
    else:
        return f0

# Whether some symbol of list `xs` has the lowercase name `s`.
def xae_mod_gen_sym_in_p(s: str, xs) -> bool:
    if (not pairp(xs)):
        return None
    elif (symbolp(head(xs)) and (not (head(xs) is None)) and al_equal(string_downcase(str(head(xs))), s)):
        return True
    else:
        return xae_mod_gen_sym_in_p(s, tail(xs))

# The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
def xae_mod_gen_variant_names(vars, acc: list[str]) -> list[str]:
    if (not pairp(vars)):
        return acc
    else:
        v = head(vars)
        vs = (head(v) if pairp(v) else v)
        vn = (string_downcase(str(vs)) if (symbolp(vs) and (not (vs is None))) else "")
        return xae_mod_gen_variant_names(tail(vars), (acc if (al_equal(vn, "") or (string_find(vn, "/", 0) >= 0)) else (xae_mres_vfield_names(vn, tail(v), cons(vn, cons((vn + "-p"), acc))) if pairp(v) else cons(vn, cons((vn + "-p"), acc)))))

# True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
# their local names; a gensym in `pins` (it names a global or is used as data) must match exactly (xa-mod-gen-same-p).
def xae_mod_gen_same_p(a, b, pins) -> bool:
    return (
        al_equal(a, b) or
        al_equal(xae_mod_gen_canon([a], None, {}, 0, pins), xae_mod_gen_canon([b], None, {}, 0, pins))
    )

# Gensym id span of a lowercase symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits), or
# nil when the name carries no gensym (the compiler's xa-mpm-mg-span).
def xae_mod_gen_mg_span(s: str):
    i = string_find(s, "__mg_", 0)
    if (i < 0):
        return None
    else:
        j = xae_mod_gen_digits_end(s, al_wrap((i + 5)), al_len(s))
        if ((j > al_wrap((i + 5))) and (j < al_len(s)) and al_num_eq(al_at(s, j), 95)):
            return cons(i, j)
        else:
            return None

# Index of the first non-digit byte of `s` at or after `i`.
def xae_mod_gen_digits_end(s: str, i: int, n: int) -> int:
    if ((i < n) and (al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xae_mod_gen_digits_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Flattens a work list of forms into canonical tokens (reversed), renumbering gensym ids by first occurrence (tag "g")
# except in the names of `pins`, which stay plain symbols (tag "s", exact case) like every other symbol.
def xae_mod_gen_canon(stk: list[Any], acc: list[Any], idmap, nid: int, pins) -> list[Any]:
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xae_mod_gen_canon(rem, cons(cons("n", None), acc), idmap, nid, pins)
        elif symbolp(x):
            s = str(x)
            ls = string_downcase(s)
            sp = (None if ((not (pins is None)) and (ls in pins)) else xae_mod_gen_mg_span(ls))
            if (sp is None):
                return xae_mod_gen_canon(rem, cons(cons("s", s), acc), idmap, nid, pins)
            else:
                id = al_sub(s, al_wrap((head(sp) + 5)), tail(sp))
                k = (idmap.get(id) if (id in idmap) else nid)
                return xae_mod_gen_canon(rem, cons(cons("g", (al_sub(s, 0, head(sp)) + "__mg_c" + str(k) + al_sub(s, tail(sp), al_len(s)))), acc), (idmap if (id in idmap) else map_put(idmap, id, k)), (nid if (id in idmap) else al_wrap((nid + 1))), pins)
        elif pairp(x):
            return xae_mod_gen_canon(cons(head(x), cons(tail(x), rem)), cons(cons("p", None), acc), idmap, nid, pins)
        elif vecp(x):
            return xae_mod_gen_canon(xae_push_vec_work(x, al_wrap((al_len(x) - 1)), rem), cons(cons("v", al_len(x)), acc), idmap, nid, pins)
        else:
            return xae_mod_gen_canon(rem, cons(cons("a", x), acc), idmap, nid, pins)

# The gensym-bearing (`__mg_`) names (lowercase set) that `xae-mod-gen-same-p` must compare exactly, over the top-level
# `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
# and every gensym used as data (`xae-mod-gen-pin-walk`); in any other top-level form, every gensym (xa-mod-gen-pins).
def xae_mod_gen_pins(units: list[Any], acc, decls):
    if (units is None):
        return acc
    else:
        f = tail(head(units))
        hn = xae_mod_gen_head(f)
        return xae_mod_gen_pins(tail(units), (xae_mod_gen_pin_walk([cons(f, None)], xae_mod_gen_pin_strs([xae_mod_gen_hdr_str(f)], acc)) if al_truthy(xae_mod_gen_def_head_p(hn)) else (xae_mod_gen_pin_walk([cons(f, None)], xae_mod_gen_pin_strs(cons(xae_mod_gen_hdr_str(f), xae_mod_gen_decl_names(hn, f, decls)), acc)) if al_truthy(xae_mod_gen_decl_head_p(hn)) else xae_mod_gen_pin_walk([cons(f, True)], acc))), decls)

# Adds each gensym-bearing name of `strs` to the set `acc`.
def xae_mod_gen_pin_strs(strs, acc):
    if (strs is None):
        return acc
    elif (string_find(head(strs), "__mg_", 0) >= 0):
        return xae_mod_gen_pin_strs(tail(strs), map_put(acc, head(strs), True))
    else:
        return xae_mod_gen_pin_strs(tail(strs), acc)

# Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
# that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
# form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a `quasiquote`
# template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code (xa-mod-gen-pin-walk).
def xae_mod_gen_pin_walk(stk: list[Any], acc):
    if (stk is None):
        return acc
    else:
        x = head(head(stk))
        d = tail(head(stk))
        rem = tail(stk)
        hn = (
            string_downcase(str(head(x)))
            if (pairp(x) and symbolp(head(x)) and (not (head(x) is None)))
            else ""
        )
        if (symbolp(x) and (not (x is None))):
            return xae_mod_gen_pin_walk(rem, (xae_mod_gen_pin_strs([string_downcase(str(x))], acc) if al_truthy(d) else acc))
        elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xae_mod_gen_pin_walk(cons(cons(tail(x), True), rem), acc)
        elif al_equal(hn, "quasiquote"):
            return xae_mod_gen_pin_walk(cons(cons(tail(x), (1 if (d is None) else (True if al_eq(d, True) else al_wrap((d + 1))))), rem), acc)
        elif ((al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing")) and numberp(d)):
            return xae_mod_gen_pin_walk(cons(cons(tail(x), (al_wrap((d - 1)) if (d > 1) else None)), rem), acc)
        elif (al_equal(hn, "case") and pairp(tail(x))):
            return xae_mod_gen_pin_walk(cons(cons(head(tail(x)), d), xae_mod_gen_pin_clauses(tail(tail(x)), d, rem)), acc)
        elif (al_equal(hn, "record") or al_equal(hn, "!record")):
            return xae_mod_gen_pin_walk(xae_mod_gen_pin_rec(tail(x), d, rem), acc)
        elif pairp(x):
            return xae_mod_gen_pin_walk(cons(cons(head(x), d), cons(cons(tail(x), d), rem)), acc)
        elif vecp(x):
            return xae_mod_gen_pin_walk(xae_mod_gen_pin_vec(x, 0, al_len(x), rem), acc)
        else:
            return xae_mod_gen_pin_walk(rem, acc)

# Pushes the items `its` of a record type onto `rem` for `xae-mod-gen-pin-walk`: each field's key as data, the rest of
# the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d` (xa-mod-gen-pin-rec).
def xae_mod_gen_pin_rec(its, d, rem: list[Any]) -> list[Any]:
    if (not pairp(its)):
        return cons(cons(its, d), rem)
    elif pairp(head(its)):
        return xae_mod_gen_pin_rec(tail(its), d, cons(cons(head(head(its)), True), cons(cons(tail(head(its)), d), rem)))
    else:
        return xae_mod_gen_pin_rec(tail(its), d, cons(cons(head(its), d), rem))

# Pushes the elements of vector `v` from index `i` onto `rem` as data items.
def xae_mod_gen_pin_vec(v, i: int, n: int, rem: list[Any]) -> list[Any]:
    if (i >= n):
        return rem
    else:
        return xae_mod_gen_pin_vec(v, al_wrap((i + 1)), n, cons(cons(al_at(v, i), True), rem))

# Pushes the `case` clauses `cls` onto `rem` for `xae-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
def xae_mod_gen_pin_clauses(cls, d, rem: list[Any]) -> list[Any]:
    if (not pairp(cls)):
        return cons(cons(cls, d), rem)
    elif pairp(head(cls)):
        return xae_mod_gen_pin_clauses(tail(cls), d, cons(cons(head(head(cls)), True), cons(cons(tail(head(cls)), d), rem)))
    else:
        return xae_mod_gen_pin_clauses(tail(cls), d, cons(cons(head(cls), d), rem))

# Enforces module privacy and authorized qualified declarations across top-level forms, unwrapping `__xa_mod_top` markers
# and splicing every proper `progn` body (wrapped bodies stay with their module), whose declarations the evaluator runs
# as top-level ones.
def xae_mod_enforce_privs_loop(forms: list[Any], privmap: XaeStrMap, hasauth: bool, authcounts: XaeStrIntMap, acc: list[Any]) -> list[Any]:
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "progn") and al_truthy(xae_proper_list_p(f))):
                return xae_mod_enforce_privs_loop(append(tail(f), tail(forms)), privmap, hasauth, authcounts, acc)
            elif (al_equal(hn, "__xa_mod_top") and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                (tail(tail(tail(f))) is None) and
                al_equal(xae_mod_gen_head(nth(2, f)), "progn") and
                al_truthy(xae_proper_list_p(nth(2, f)))):
                return xae_mod_enforce_privs_loop(append(reverse(xae_mac_wrap_mtop_onto(head(tail(f)), tail(nth(2, f)), None)), tail(forms)), privmap, hasauth, authcounts, acc)
            elif (al_equal(hn, "__xa_mod_top") and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                (tail(tail(tail(f))) is None)):
                own = head(tail(f))
                inn = nth(2, f)
                ihn = xae_mod_gen_head(inn)
                _ns = xae_mod_chk_mtop_inner_def(inn)
                cr = (
                    xae_mod_decl_auth(ihn, inn, own, hasauth, authcounts)
                    if (al_equal(ihn, "trait") or al_equal(ihn, "impl"))
                    else cons(True, authcounts)
                )
                _ok = xae_mod_chk_priv_stk([inn], privmap, own)
                return xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(inn, acc))
            elif (al_equal(hn, "trait") or al_equal(hn, "impl") or al_equal(hn, "extern-c")):
                cr = xae_mod_decl_auth(hn, f, None, hasauth, authcounts)
                _ok = xae_mod_chk_priv_stk([f], privmap, None)
                return xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc))
            elif ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                pairp(tail(f)) and
                (not (xae_def_hdr_name(head(tail(f))) is None))):
                fn0 = xae_def_hdr_name(head(tail(f)))
                lowfn = string_downcase(str(fn0))
                hassl = al_bool((string_find(lowfn, "/", 0) >= 0))
                cr = (
                    xae_mod_ac_consume(("fn:" + lowfn), authcounts)
                    if (al_truthy(hassl) and al_truthy(hasauth))
                    else cons(True, authcounts)
                )
                _auth = (
                    True
                    if al_truthy(head(cr))
                    else xae_raise(("Module error: identifier cannot contain '/': " + str(fn0)))
                )
                own = (xae_mod_priv_of_fn(lowfn) if al_truthy(hassl) else None)
                chk = (cons(tail(head(tail(f))), tail(tail(f))) if pairp(head(tail(f))) else tail(tail(f)))
                _ok = xae_mod_chk_priv_stk([chk], privmap, own)
                return xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc))
            elif (al_equal(hn, "defmacro") and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None))):
                fn0 = head(tail(f))
                lowfn = string_downcase(str(fn0))
                hassl = al_bool((string_find(lowfn, "/", 0) >= 0))
                cr = (
                    xae_mod_ac_consume(("mac:" + lowfn), authcounts)
                    if (al_truthy(hassl) and al_truthy(hasauth))
                    else cons(True, authcounts)
                )
                _auth = (
                    True
                    if al_truthy(head(cr))
                    else xae_raise(("Module error: identifier cannot contain '/': " + str(fn0)))
                )
                own = (xae_mod_priv_of_fn(lowfn) if al_truthy(hassl) else None)
                _ok = xae_mod_chk_priv_stk([tail(tail(f))], privmap, own)
                return xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc))
            elif ((al_equal(hn, "struct") or
                    al_equal(hn, "defstruct") or
                    al_equal(hn, "data") or
                    al_equal(hn, "type")) and
                pairp(tail(f)) and
                (not (xae_def_hdr_name(head(tail(f))) is None))):
                tn0 = xae_def_hdr_name(head(tail(f)))
                lowt = string_downcase(str(tn0))
                hassl = al_bool((string_find(lowt, "/", 0) >= 0))
                cr = (
                    xae_mod_ac_consume(("typ:" + lowt), authcounts)
                    if (al_truthy(hassl) and al_truthy(hasauth))
                    else cons(True, authcounts)
                )
                _auth = (
                    True
                    if al_truthy(head(cr))
                    else xae_raise(("Module error: identifier cannot contain '/': " + lowt))
                )
                own = (xae_mod_priv_of_fn(lowt) if al_truthy(hassl) else None)
                _ok = xae_mod_chk_priv_stk([tail(tail(f))], privmap, own)
                return xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, tail(cr), cons(f, acc))
            elif al_equal(hn, "export"):
                _ok = xae_mod_chk_export_priv(tail(f), privmap)
                return xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, authcounts, cons(f, acc))
            else:
                _ok = xae_mod_chk_priv_stk([f], privmap, None)
                return xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, authcounts, cons(f, acc))
        else:
            _ok = xae_mod_chk_priv_stk([f], privmap, None)
            return xae_mod_enforce_privs_loop(tail(forms), privmap, hasauth, authcounts, cons(f, acc))

# True for an XAO prelude-mangled name `__xam_p<digit>...` (xa-mod-xam-mangled-p).
def xae_mres_xam_mangled_p(nm):
    return (
        (
            (lambda c: (al_bool((c >= 48)) and al_bool((c <= 57))))(al_at(nm, 7))
            if al_equal(al_sub(nm, 0, 7), "__xam_p")
            else None
        )
        if (al_len(nm) >= 8)
        else None
    )

# `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
# part or an XAO prelude mangling.
def xae_mres_split(nm):
    sl = xae_mod_last_slash(nm, 0, -1)
    if ((sl < 1) or al_num_eq(al_wrap((sl + 1)), al_len(nm)) or al_truthy(xae_mres_xam_mangled_p(nm))):
        return None
    else:
        return cons(al_sub(nm, 0, sl), al_sub(nm, al_wrap((sl + 1)), al_len(nm)))

# Member part of a lowercase, possibly `<mod>/`-qualified, name.
def xae_mres_member(nm):
    sl = xae_mod_last_slash(nm, 0, -1)
    if (sl < 0):
        return nm
    else:
        return al_sub(nm, al_wrap((sl + 1)), al_len(nm))

# Name symbol of a struct or variant field spec (a bare symbol or `(name type ...)`).
def xae_mres_field_sym(spec):
    if pairp(spec):
        return head(spec)
    else:
        return spec

# The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
def xae_mres_field_names(s, fields, acc):
    if (not pairp(fields)):
        return acc
    else:
        fs = xae_mres_field_sym(head(fields))
        return xae_mres_field_names(s, tail(fields), (
            (lambda fnm: cons((s + "-" + fnm), cons((s + "-with-" + fnm), acc)))(string_downcase(str(fs)))
            if (symbolp(fs) and (not (fs is None)))
            else acc
        ))

# The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
def xae_mres_vfield_names(v, fields, acc):
    if (not pairp(fields)):
        return acc
    else:
        fs = xae_mres_field_sym(head(fields))
        return xae_mres_vfield_names(v, tail(fields), (
            cons((v + "-" + string_downcase(str(fs))), acc)
            if (symbolp(fs) and (not (fs is None)))
            else acc
        ))

# The constructor, predicate and accessor names of data variants, onto `acc`.
def xae_mres_variant_names(vars, acc):
    if (not pairp(vars)):
        return acc
    else:
        v = head(vars)
        vs = (head(v) if pairp(v) else v)
        vn = (xae_mres_member(string_downcase(str(vs))) if (symbolp(vs) and (not (vs is None))) else None)
        return xae_mres_variant_names(tail(vars), (acc if (vn is None) else (xae_mres_vfield_names(vn, tail(v), cons(vn, cons((vn + "-p"), acc))) if pairp(v) else cons(vn, cons((vn + "-p"), acc)))))

# The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition,
# or the helpers a struct/defstruct or data declaration generates.
def xae_mres_form_names(hn, f, nm):
    if (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
        return xae_mres_field_names(nm, tail(tail(f)), [("make-" + nm), (nm + "-p")])
    elif al_equal(hn, "data"):
        return xae_mres_variant_names(tail(tail(f)), [(nm + "-p")])
    else:
        return [nm]

# Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
def xae_mres_put_all(names, acc):
    if (names is None):
        return acc
    elif ((al_len(head(names)) >= 8) and al_equal(al_sub(head(names), 0, 8), "__xa_mh_")):
        return xae_mres_put_all(tail(names), acc)
    else:
        return xae_mres_put_all(tail(names), map_put(acc, head(names), True))

# Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
# definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
# belongs to no module (xa-mres-index).
def xae_mres_index(stk, mods):
    if (stk is None):
        return mods
    else:
        f = head(stk)
        rem = tail(stk)
        hn = (
            string_downcase(str(head(f)))
            if (pairp(f) and symbolp(head(f)) and (not (head(f) is None)) and pairp(tail(f)))
            else ""
        )
        decl = (
            al_equal(hn, "def") or
            (
                al_equal(hn, "defun") or
                (
                    al_equal(hn, "def-") or
                    (
                        al_equal(hn, "defun-local") or
                        (al_equal(hn, "struct") or (al_equal(hn, "defstruct") or al_equal(hn, "data")))
                    )
                )
            )
        )
        hd = (xae_def_hdr_name(head(tail(f))) if al_truthy(decl) else None)
        sp = (xae_mres_split(string_downcase(str(hd))) if (symbolp(hd) and (not (hd is None))) else None)
        if (al_equal(hn, "progn") and al_truthy(xae_proper_list_p(f))):
            return xae_mres_index(xae_mac_push_any(tail(f), rem), mods)
        elif (sp is None):
            return xae_mres_index(rem, mods)
        else:
            m = head(sp)
            return xae_mres_index(rem, map_put(mods, m, xae_mres_put_all(xae_mres_form_names(hn, f, tail(sp)), al_map_get_or(mods, m, {}))))

# The candidate map of the program `forms` one macro wave expands: each module with at least one function name -> that
# name set (xae-mres-index).
def xae_mres_cands(forms):
    return xae_mres_index(forms, {})

# Module context of a definition the top-level expander walks: `own` inside a module's top-level form, else the module
# prefix of the definition's name; nil for a macro-time helper copy or an expander-internal name (__xam_def_ctx).
def xae_mres_def_mod(own, hdr):
    if (not (own is None)):
        return own
    else:
        s = (head(hdr) if pairp(hdr) else hdr)
        if ((s is None) or (not symbolp(s))):
            return None
        else:
            nm = string_downcase(str(s))
            n = al_len(nm)
            i = xae_mod_last_slash(nm, 0, -1)
            mb = (al_sub(nm, al_wrap((i + 1)), n) if (i > 0) else "")
            if ((i <= 0) or
                (al_wrap((i + 1)) >= n) or
                ((n >= 6) and al_equal(al_sub(nm, 0, 6), "__xam_")) or
                ((al_len(mb) >= 8) and al_equal(al_sub(mb, 0, 8), "__xa_mh_"))):
                return None
            else:
                return al_sub(nm, 0, i)

# Lexical seed of a top-level form expanded in module `m`: a map whose key 0 carries `(m . candidates)` when `m` has
# resolvable names in `cmap` (the shadowing checks only read string keys), else an empty map.
def xae_mres_ctx(m, cmap):
    if (stringp(m) and (m in cmap)):
        return map_put({}, 0, cons(m, cmap.get(m)))
    else:
        return {}

# Output `ex` of the macro `mrec` expanded in lexical scope `lex`, resolved when the macro belongs to the module the
# expansion site is in (__xam_mres_out).
def xae_mres_out(ex, mrec, lex):
    ctx = al_map_get_or(lex, 0, None)
    if (pairp(ctx) and al_equal(head(ctx), al_vec_get_or(mrec, 6, None))):
        return xae_mres_run([[0, ex, lex]], None, head(ctx), tail(ctx))
    else:
        return ex

# A free name naming a candidate of module `m` that scope `sc` does not bind becomes `m/<name>`.
def xae_mres_sym(s, sc, m, cands):
    if (s is None):
        return s
    else:
        nm = string_downcase(str(s))
        if ((not (nm in sc)) and (nm in cands)):
            return string_to_symbol((m + "/" + nm))
        else:
            return s

# Heads of quoted data, declarations and metadata records, kept as written with all their subforms.
def xae_mres_opq_p(hn):
    return (
        al_equal(hn, "quote") or
        (
            al_equal(hn, "__xa_vec_lit") or
            (
                al_equal(hn, "unquote") or
                (
                    al_equal(hn, "unquote-splicing") or
                    (
                        al_equal(hn, "struct") or
                        (
                            al_equal(hn, "defstruct") or
                            (
                                al_equal(hn, "data") or
                                (
                                    al_equal(hn, "type") or
                                    (
                                        al_equal(hn, "trait") or
                                        (
                                            al_equal(hn, "impl") or
                                            (
                                                al_equal(hn, "defmacro") or
                                                (
                                                    al_equal(hn, "module") or
                                                    (
                                                        al_equal(hn, "import") or
                                                        (
                                                            al_equal(hn, "export") or
                                                            (
                                                                al_equal(hn, "export-c") or
                                                                (
                                                                    al_equal(hn, "extern-c") or
                                                                    (
                                                                        al_equal(hn, "law") or
                                                                        (
                                                                            al_equal(hn, "bidi-law") or
                                                                            (
                                                                                al_equal(hn, "verify-theorem") or
                                                                                (
                                                                                    al_bool((al_len(hn) > 5)) and
                                                                                    (al_equal(al_sub(hn, 0, 5), "__xa_") and al_bool((string_find(hn, "meta", 0) >= 0)))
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

# Special forms whose head stays as written (a module function may share the name) while every argument resolves.
def xae_mres_spf_p(hn):
    return (
        al_equal(hn, "if") or
        (
            al_equal(hn, "and") or
            (
                al_equal(hn, "or") or
                (
                    al_equal(hn, "progn") or
                    (
                        al_equal(hn, "values") or
                        (
                            al_equal(hn, "with-arena") or
                            (
                                al_equal(hn, "catch-return") or
                                (
                                    al_equal(hn, "return-val") or
                                    (
                                        al_equal(hn, "future") or
                                        (al_equal(hn, "->>") or (al_equal(hn, "__xa_while") or al_equal(hn, "__xa_setq")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Contract clause heads recognized at the start of a definition body.
def xae_mres_ctr_p(hn):
    return (al_equal(hn, "requires") or (al_equal(hn, "ensures") or al_equal(hn, "decreases")))

# Capability annotation: a `!name` symbol or a list headed by one (__xam_cap_p).
def xae_mres_cap_p(x):
    s = (head(x) if pairp(x) else x)
    return (
        symbolp(s) and
        (
            al_bool((not (s is None))) and
            (al_bool((al_len(str(s)) > 1)) and al_bool(al_num_eq(al_at(str(s), 0), 33)))
        )
    )

# Proper-list length, or -1 for an improper list.
def xae_mres_len(x):
    return xae_proper_list_len_loop(x, 0)

# Reverse the work items of `racc` onto `tl`.
def xae_mres_revon(racc, tl):
    if (racc is None):
        return tl
    else:
        return xae_mres_revon(tail(racc), cons(head(racc), tl))

# Push a resolve item for each of the reversed expressions `rxs` onto the work list.
def xae_mres_xr(rxs, sc, wk):
    if (rxs is None):
        return wk
    else:
        return xae_mres_xr(tail(rxs), sc, cons([0, head(rxs), sc], wk))

# Work items resolving each expression of the proper list `xs` in order, on top of `wk`.
def xae_mres_xs(xs, sc, wk):
    return xae_mres_xr(reverse(xs), sc, wk)

# Pop `n` values into a list ending in `acc`, keeping their push order; returns the new value stack (list . rest).
def xae_mres_pop(n, vs, acc):
    if (n <= 0):
        return cons(acc, vs)
    else:
        return xae_mres_pop(al_wrap((n - 1)), tail(vs), cons(head(vs), acc))

# Work items building a parameter list (reversed in `rps`) whose refinement predicates `(x T pred ...)` resolve in the
# parameter scope `psc`; every other parameter stays as written.
def xae_mres_pr(rps, psc, wk):
    if (rps is None):
        return wk
    else:
        p = head(rps)
        return xae_mres_pr(tail(rps), psc, (
            cons(
                [1, head(p)],
                cons(
                    [1, head(tail(p))],
                    cons([0, nth(2, p), psc], cons([1, tail(tail(tail(p)))], cons([4], cons([4], cons([4], wk)))))
                )
            )
            if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p))))
            else cons([1, p], wk)
        ))

# Work items building one parameter list value (an improper list stays as written).
def xae_mres_ps(ps, psc, wk):
    if (xae_mres_len(ps) < 0):
        return cons([1, ps], wk)
    else:
        return xae_mres_pr(reverse(ps), psc, cons([2, xae_mres_len(ps), None], wk))

# Work items for a return type: a refinement `(T pred)` resolves `pred` with `result` in scope.
def xae_mres_rt(rt, psc, wk):
    if al_truthy(xae_mac_ret_refinement_p(rt)):
        return cons([1, head(rt)], cons([0, head(tail(rt)), map_put(psc, "result", True)], cons([2, 2, None], wk)))
    else:
        return cons([1, rt], wk)

# Work items for a definition body: leading `requires`/`ensures`/`decreases` clauses followed by more forms keep their
# head (`result` in scope for `ensures` only), then every remaining form resolves in the parameter scope.
def xae_mres_cb(xs, psc, racc, wk):
    if (pairp(xs) and
        pairp(tail(xs)) and
        pairp(head(xs)) and
        symbolp(caar(xs)) and
        (xae_mres_len(head(xs)) >= 1) and
        al_truthy(xae_mres_ctr_p(string_downcase(str(caar(xs)))))):
        return xae_mres_cb(tail(xs), psc, cons(
            [
                6,
                head(xs),
                (map_put(psc, "result", True) if al_equal(string_downcase(str(caar(xs))), "ensures") else psc)
            ],
            racc
        ), wk)
    else:
        return xae_mres_revon(racc, xae_mres_xs(xs, psc, wk))

# Work items for a def-family form: its name, a `-> T` return type and capability annotations stay; parameter
# refinements, a return refinement, contract clauses and the body resolve with the parameters in scope.
def xae_mres_def(x, sc, wk):
    if (xae_mres_len(x) < 3):
        return cons([1, x], wk)
    else:
        ps = nth(2, x)
        psc = xae_mac_bind_ps(ps, sc)
        rest = tail(tail(tail(x)))
        hasr = (
            pairp(rest) and
            (
                symbolp(head(rest)) and
                (al_equal(str(head(rest)), "->") and (pairp(tail(rest)) and pairp(tail(tail(rest)))))
            )
        )
        aft = (tail(tail(rest)) if al_truthy(hasr) else rest)
        hasc = ((pairp(tail(aft)) if al_truthy(xae_mres_cap_p(head(aft))) else None) if pairp(aft) else None)
        tl = xae_mres_cb((tail(aft) if al_truthy(hasc) else aft), psc, None, cons([2, xae_mres_len(x), None], wk))
        tl2 = (cons([1, head(aft)], tl) if al_truthy(hasc) else tl)
        tl3 = (cons([1, head(rest)], xae_mres_rt(head(tail(rest)), psc, tl2)) if al_truthy(hasr) else tl2)
        return cons([1, head(x)], cons([1, head(tail(x))], xae_mres_ps(ps, psc, tl3)))

# Work items for `(lambda params [-> T] body...)`: the parameters scope the refinements and the body.
def xae_mres_lam(x, sc, wk):
    if (xae_mres_len(x) < 2):
        return cons([1, x], wk)
    else:
        ps = head(tail(x))
        psc = xae_mac_bind_ps(ps, sc)
        aft = tail(tail(x))
        hasr = (pairp(aft) and (symbolp(head(aft)) and (al_equal(str(head(aft)), "->") and pairp(tail(aft)))))
        tl = xae_mres_xs((tail(tail(aft)) if al_truthy(hasr) else aft), psc, cons([2, xae_mres_len(x), None], wk))
        tl2 = (cons([1, head(aft)], cons([1, head(tail(aft))], tl)) if al_truthy(hasr) else tl)
        return cons([1, head(x)], xae_mres_ps(ps, psc, tl2))

# Let-binding loop: a `(name init)` binding resolves `init` in the outer scope `osc` (the growing scope `nsc` for
# `let*`) and binds `name`; any other shape stays and binds its name. Then the body resolves in the scope of every binder.
def xae_mres_bn(bs, osc, isstar, nsc, racc, nb, x, wk):
    if (bs is None):
        return xae_mres_revon(racc, cons([2, nb, None], xae_mres_xs(tail(tail(x)), nsc, cons([2, xae_mres_len(x), None], wk))))
    else:
        b = head(bs)
        if (pairp(b) and al_num_eq(xae_mres_len(b), 2)):
            return xae_mres_bn(tail(bs), osc, isstar, xae_mac_bind_one(head(b), nsc), cons(
                [2, 2, None],
                cons([0, head(tail(b)), (nsc if al_truthy(isstar) else osc)], cons([1, head(b)], racc))
            ), al_wrap((nb + 1)), x, wk)
        else:
            return xae_mres_bn(tail(bs), osc, isstar, xae_mac_bind_one(b, nsc), cons([1, b], racc), al_wrap((nb + 1)), x, wk)

# Work items for `let`/`let*`/`par-let` (a malformed form stays as written).
def xae_mres_let(x, isstar, sc, wk):
    if ((xae_mres_len(x) < 2) or (xae_mres_len(head(tail(x))) < 0)):
        return cons([1, x], wk)
    else:
        return xae_mres_bn(head(tail(x)), sc, isstar, sc, [[1, head(x)]], 0, x, wk)

# True for a `recv-match` timeout pattern `(:after ms ...)`.
def xae_mres_aft_p(pat):
    return (
        pairp(pat) and
        (
            symbolp(head(pat)) and
            (
                al_bool((not (head(pat) is None))) and
                (al_equal(string_downcase(str(head(pat))), ":after") and pairp(tail(pat)))
            )
        )
    )

# Work items for one clause (mode 0 `cond`: every element; 1 `case`: keys stay; 2 `match` and 3 `recv-match`: the
# pattern stays and its names scope the arm, a `(:after ms)` timeout resolves in the outer scope).
def xae_mres_cl(cl, sc, mode, wk):
    if (xae_mres_len(cl) < 1):
        return cons([1, cl], wk)
    elif al_num_eq(mode, 0):
        return cons([5, cl, sc], wk)
    elif al_num_eq(mode, 1):
        return cons([1, head(cl)], xae_mres_xs(tail(cl), sc, cons([2, xae_mres_len(cl), None], wk)))
    elif (al_num_eq(mode, 3) and al_truthy(xae_mres_aft_p(head(cl)))):
        return cons(
            [1, caar(cl)],
            cons(
                [0, head(tail(head(cl))), sc],
                cons(
                    [1, tail(tail(head(cl)))],
                    cons([4], cons([4], xae_mres_xs(tail(cl), sc, cons([2, xae_mres_len(cl), None], wk))))
                )
            )
        )
    else:
        return cons(
            [1, head(cl)],
            xae_mres_xs(tail(cl), xae_mac_clause_pat_lex(head(cl), sc), cons([2, xae_mres_len(cl), None], wk))
        )

# Work items for the clauses (reversed in `rcls`), one value each, on top of `wk`.
def xae_mres_clr(rcls, sc, mode, wk):
    if (rcls is None):
        return wk
    else:
        return xae_mres_clr(tail(rcls), sc, mode, xae_mres_cl(head(rcls), sc, mode, wk))

# Work items resolving a proper list headed by the symbol named `hn`.
def xae_mres_form(x, hn, sc, wk):
    if al_truthy(xae_mres_opq_p(hn)):
        return cons([1, x], wk)
    elif al_equal(hn, "quasiquote"):
        if al_num_eq(xae_mres_len(x), 2):
            return cons([1, head(x)], cons([3, head(tail(x)), 0, sc], cons([2, 2, None], wk)))
        else:
            return cons([1, x], wk)
    elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
        return xae_mres_let(x, al_equal(hn, "let*"), sc, wk)
    elif al_equal(hn, "lambda"):
        return xae_mres_lam(x, sc, wk)
    elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
        if (xae_mres_len(x) >= 3):
            return cons(
                [1, head(x)],
                cons(
                    [1, head(tail(x))],
                    cons(
                        [0, nth(2, x), sc],
                        xae_mres_xs(tail(tail(tail(x))), xae_mac_bind_ps(head(tail(x)), sc), cons([2, xae_mres_len(x), None], wk))
                    )
                )
            )
        else:
            return cons([1, x], wk)
    elif (al_equal(hn, "def") or
        al_equal(hn, "defun") or
        al_equal(hn, "def-") or
        al_equal(hn, "defun-local")):
        return xae_mres_def(x, sc, wk)
    elif al_equal(hn, "cond"):
        return cons([1, head(x)], xae_mres_clr(reverse(tail(x)), sc, 0, cons([2, xae_mres_len(x), None], wk)))
    elif (al_equal(hn, "case") or al_equal(hn, "match")):
        if (xae_mres_len(x) >= 2):
            return cons(
                [1, head(x)],
                cons(
                    [0, head(tail(x)), sc],
                    xae_mres_clr(reverse(tail(tail(x))), sc, (1 if al_equal(hn, "case") else 2), cons([2, xae_mres_len(x), None], wk))
                )
            )
        else:
            return cons([1, x], wk)
    elif al_equal(hn, "recv-match"):
        return cons([1, head(x)], xae_mres_clr(reverse(tail(x)), sc, 3, cons([2, xae_mres_len(x), None], wk)))
    elif al_truthy(xae_mres_spf_p(hn)):
        return cons([6, x, sc], wk)
    else:
        return cons([5, x, sc], wk)

# Work items resolving one expression `x` in scope `sc`.
def xae_mres_ex(x, sc, m, cands, wk):
    if symbolp(x):
        return cons([1, xae_mres_sym(x, sc, m, cands)], wk)
    elif ((not pairp(x)) or (xae_mres_len(x) < 0)):
        return cons([1, x], wk)
    elif ((head(x) is None) or (not symbolp(head(x)))):
        return cons([5, x, sc], wk)
    else:
        return xae_mres_form(x, string_downcase(str(head(x))), sc, wk)

# Work items walking quasiquote template `q` at nesting depth `d`: only the expressions of depth-0 unquote holes resolve.
def xae_mres_qq(q, d, sc, wk):
    if (not pairp(q)):
        return cons([1, q], wk)
    else:
        hd = head(q)
        hn = (string_downcase(str(hd)) if (symbolp(hd) and (not (hd is None))) else "")
        one = (pairp(tail(q)) and al_bool((tail(tail(q)) is None)))
        if (al_truthy(one) and (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))):
            return cons(
                [1, hd],
                cons(
                    ([0, head(tail(q)), sc] if al_num_eq(d, 0) else [3, head(tail(q)), al_wrap((d - 1)), sc]),
                    cons([2, 2, None], wk)
                )
            )
        elif (al_truthy(one) and al_equal(hn, "quasiquote")):
            return cons([1, hd], cons([3, head(tail(q)), al_wrap((d + 1)), sc], cons([2, 2, None], wk)))
        else:
            return cons([3, hd, d, sc], cons([3, tail(q), d, sc], cons([4], wk)))

# Work-stack resolver (no native recursion over the output): item kinds 0 resolve an expression, 1 push a value,
# 2 build a list from the top n values, 3 walk a quasiquote template, 4 cons the top two values, 5 resolve every
# element of a list, 6 keep a list's head and resolve the rest. Returns the last value left.
def xae_mres_run(wk, vs, m, cands):
    if (wk is None):
        return head(vs)
    else:
        it = head(wk)
        rem = tail(wk)
        k = head(it)
        if al_num_eq(k, 0):
            return xae_mres_run(xae_mres_ex(head(tail(it)), nth(2, it), m, cands, rem), vs, m, cands)
        elif al_num_eq(k, 1):
            return xae_mres_run(rem, cons(head(tail(it)), vs), m, cands)
        elif al_num_eq(k, 2):
            return xae_mres_run(rem, xae_mres_pop(head(tail(it)), vs, nth(2, it)), m, cands)
        elif al_num_eq(k, 3):
            return xae_mres_run(xae_mres_qq(head(tail(it)), nth(2, it), nth(3, it), rem), vs, m, cands)
        elif al_num_eq(k, 4):
            return xae_mres_run(rem, cons(cons(head(tail(vs)), head(vs)), tail(tail(vs))), m, cands)
        elif al_num_eq(k, 5):
            return xae_mres_run(xae_mres_xs(head(tail(it)), nth(2, it), cons([2, xae_mres_len(head(tail(it))), None], rem)), vs, m, cands)
        else:
            return xae_mres_run(cons(
                [1, head(head(tail(it)))],
                xae_mres_xs(tail(head(tail(it))), nth(2, it), cons([2, xae_mres_len(head(tail(it))), None], rem))
            ), vs, m, cands)

# Collects lowercase symbol names from a top-level import's :only list without raising on malformed input.
def xae_mod_imp_only_set(syms, acc):
    if (syms is None):
        return cons(True, acc)
    elif (pairp(syms) and symbolp(head(syms)) and (not (head(syms) is None))):
        return xae_mod_imp_only_set(tail(syms), map_put(acc, string_downcase(str(head(syms))), True))
    else:
        return None

# Parses top-level import options to detect unqualified imports (:as absent) and any :only filter without raising.
def xae_mod_imp_unqual_opts(opts, hasonly, onlyset):
    if (opts is None):
        return [True, hasonly, onlyset]
    elif (not symbolp(head(opts))):
        return None
    else:
        ks = string_downcase(str(head(opts)))
        if al_equal(ks, ":as"):
            return None
        elif al_equal(ks, ":only"):
            if (al_truthy(hasonly) or
                (not pairp(tail(opts))) or
                (not al_truthy(xae_proper_list_p(head(tail(opts)))))):
                return None
            else:
                os = xae_mod_imp_only_set(head(tail(opts)), {})
                if (os is None):
                    return None
                else:
                    return xae_mod_imp_unqual_opts(tail(tail(opts)), True, tail(os))
        else:
            return None

# Adds unqualified-imported exported type arities from one module into the top-level type map for struct parsing.
def xae_mod_imp_add_types(ks, expmap, typmap, hasonly, onlyset, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if ((k in expmap) and ((hasonly is None) or (k in onlyset))):
            ar0 = typmap.get(k)
            ar = (ar0 if numberp(ar0) else 0)
            return xae_mod_imp_add_types(tail(ks), expmap, typmap, hasonly, onlyset, map_put(acc, k, ar))
        else:
            return xae_mod_imp_add_types(tail(ks), expmap, typmap, hasonly, onlyset, acc)

# Extends top-level type arities with exported types brought into scope by an unqualified top-level (import ...).
def xae_mod_imp_types_step(impform, modmap, typs):
    if ((not al_truthy(xae_proper_list_p(impform))) or
        (not pairp(tail(impform))) or
        (not symbolp(head(tail(impform))))):
        return typs
    else:
        mrec = modmap.get(string_downcase(str(head(tail(impform)))))
        if (mrec is None):
            return typs
        else:
            opts = xae_mod_imp_unqual_opts(tail(tail(impform)), None, {})
            if (opts is None):
                return typs
            else:
                typmap = al_at(mrec, 2)
                return xae_mod_imp_add_types(map_keys(typmap), al_at(mrec, 0), typmap, al_at(opts, 1), al_at(opts, 2), typs)

# Adds the names a top-level struct/data/type/trait declaration defines (type or trait name, constructor, predicate,
# accessors, updaters) to the top-level definition set, tracking unqualified imported types in source order so
# single-field structs referencing imported types parse accurately before collision checks.
def xae_mod_top_decl_defs(forms, modmap, toptypes, defs):
    if (forms is None):
        return defs
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "import"):
                return xae_mod_top_decl_defs(tail(forms), modmap, xae_mod_imp_types_step(f, modmap, toptypes), defs)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                hinfo = xae_parse_type_hdr(head(tail(f)), "Struct error")
                sname = al_at(hinfo, 0)
                d0 = map_put(map_put(map_put(defs, sname, True), ("make-" + sname), True), (sname + "-p"), True)
                d1 = (
                    (
                        lambda fields:
                            (xae_mod_add_struct_defs(sname, fields, d0) if al_truthy(xae_proper_list_p(fields)) else d0)
                    )(xae_mod_raw_struct_fields(tail(tail(f)), xae_tparam_set(al_at(hinfo, 2), {}), toptypes))
                    if al_truthy(xae_proper_list_p(f))
                    else d0
                )
                return xae_mod_top_decl_defs(tail(forms), modmap, toptypes, d1)
            elif al_equal(hn, "data"):
                tname = al_at(xae_parse_type_hdr(head(tail(f)), "Data error"), 0)
                return xae_mod_top_decl_defs(tail(forms), modmap, toptypes, map_put(map_put(defs, tname, True), (tname + "-p"), True))
            elif al_equal(hn, "type"):
                aname = al_at(xae_parse_type_alias_hdr(head(tail(f))), 0)
                return xae_mod_top_decl_defs(tail(forms), modmap, toptypes, map_put(defs, aname, True))
            elif (al_equal(hn, "trait") and
                pairp(head(tail(f))) and
                symbolp(head(head(tail(f)))) and
                (not (head(head(tail(f))) is None))):
                return xae_mod_top_decl_defs(tail(forms), modmap, toptypes, map_put(defs, string_downcase(str(head(head(tail(f))))), True))
            else:
                return xae_mod_top_decl_defs(tail(forms), modmap, toptypes, defs)
        else:
            return xae_mod_top_decl_defs(tail(forms), modmap, toptypes, defs)

# Runs module collection, rewriting, and privacy/auth map construction, returning
# `#(rewritten-forms privmap top-unqual authcounts modmap)`.
def xae_expand_modules_with_privs_u(forms):
    outer_types = xae_mod_prescan_types(forms, {})
    mod_exptyps = xae_mod_prescan_mod_exptyps(forms, {})
    col = xae_mod_collect_loop(outer_types, mod_exptyps, forms, {}, {}, {}, {})
    modmap = al_at(col, 0)
    privmap = xae_mod_build_privmap_loop(map_keys(modmap), modmap, {})
    topdefs = xae_mod_top_decl_defs(forms, modmap, al_at(col, 2), al_at(col, 1))
    topmfl = (cons({}, None) if al_num_eq(al_len(modmap), 0) else xae_mfl_module(forms))
    env0 = [
        None,
        topdefs,
        al_at(col, 2),
        al_at(col, 3),
        {},
        {},
        modmap,
        None,
        tail(topmfl),
        head(topmfl),
        {},
        {},
        outer_types
    ]
    rwp = xae_mod_rw_top_list_u(outer_types, forms, env0, None, None)
    authcounts = ({} if al_num_eq(al_len(modmap), 0) else xae_mod_build_authcounts(head(rwp), {}))
    return [head(rwp), privmap, tail(rwp), authcounts, modmap]

# Pass 1 of type prescanning: indexes struct, data, and type alias arities/bodies while rejecting alias name collisions.
def xae_prescan_collect_loop(forms, smap, sd_seen, al_seen, al_names):
    if (forms is None):
        return cons(smap, reverse(al_names))
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "progn") and al_truthy(xae_proper_list_p(f))):
                return xae_prescan_collect_loop(append(tail(f), tail(forms)), smap, sd_seen, al_seen, al_names)
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct") or al_equal(hn, "data")):
                hdr = head(tail(f))
                if (symbolp(hdr) and (not (hdr is None))):
                    nm = string_downcase(str(hdr))
                    if (nm in al_seen):
                        return xae_raise(("Type error: duplicate type definition " + nm))
                    else:
                        return xae_prescan_collect_loop(tail(forms), xae_t21a_prescan_carrier(f, nm, None, map_put(smap, string_to_symbol(("__typ_decl:" + nm)), 0)), map_put(sd_seen, nm, True), al_seen, al_names)
                elif (pairp(hdr) and
                    symbolp(head(hdr)) and
                    (not (head(hdr) is None)) and
                    (xae_proper_list_len_loop(tail(hdr), 0) > 0)):
                    nm = string_downcase(str(head(hdr)))
                    ar = xae_proper_list_len_loop(tail(hdr), 0)
                    tps = xae_collect_sym_strs(tail(hdr), None)
                    if (nm in al_seen):
                        return xae_raise(("Type error: duplicate type definition " + nm))
                    else:
                        return xae_prescan_collect_loop(tail(forms), xae_t21a_prescan_carrier(
                            f,
                            nm,
                            reverse(tps),
                            xae_smap_add_all_tparams(
                                map_put(map_put(smap, string_to_symbol(("__typ_decl:" + nm)), ar), string_to_symbol(("__typ_params:" + nm)), reverse(tps)),
                                tps
                            )
                        ), map_put(sd_seen, nm, True), al_seen, al_names)
                else:
                    return xae_prescan_collect_loop(tail(forms), smap, sd_seen, al_seen, al_names)
            elif al_equal(hn, "type"):
                if (not al_num_eq(xae_proper_list_len_loop(f, 0), 3)):
                    return xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
                else:
                    hinfo = xae_parse_type_alias_hdr(head(tail(f)))
                    nm = al_at(hinfo, 0)
                    ar = al_at(hinfo, 1)
                    tps = al_at(hinfo, 2)
                    rhs = nth(2, f)
                    if (nm in al_seen):
                        return xae_raise(("Type error: duplicate type alias " + nm))
                    elif (nm in sd_seen):
                        return xae_raise(("Type error: duplicate type definition " + nm))
                    else:
                        sm1 = map_put(map_put(map_put(map_put(smap, sym("__xae_has_alias"), True), string_to_symbol(("__typ_decl:" + nm)), ar), string_to_symbol(("__typ_params:" + nm)), tps), string_to_symbol(("__typ_alias:" + nm)), [tps, rhs])
                        return xae_prescan_collect_loop(tail(forms), sm1, sd_seen, map_put(al_seen, nm, True), cons(nm, al_names))
            else:
                return xae_prescan_collect_loop(tail(forms), smap, sd_seen, al_seen, al_names)
        else:
            return xae_prescan_collect_loop(tail(forms), smap, sd_seen, al_seen, al_names)

# Pass 2 of type prescanning: validates every collected type alias RHS for boundness, arities, and expanded validity.
def xae_prescan_validate_aliases(al_names, smap):
    if (al_names is None):
        return True
    else:
        arec = xae_lookup_alias(head(al_names), smap)
        if (not (arec is None)):
            xae_validate_and_expand_ret_type(
                al_at(arec, 1),
                smap,
                xae_tparam_set(al_at(arec, 0), {}),
                xae_tparam_set(al_at(arec, 0), {})
            )
        else:
            True
        return xae_prescan_validate_aliases(tail(al_names), smap)

# Lenient type prescan for intermediate macro-expansion waves where macro-emitted types may not yet be expanded.
def xae_prescan_type_decls_soft(forms, smap):
    res = catch_return(lambda: cons(xae_ok_sentinel, head(xae_prescan_collect_loop(forms, smap, {}, {}, None))))
    if (pairp(res) and al_eq(head(res), xae_ok_sentinel)):
        return tail(res)
    else:
        return smap

# Pre-populates struct, data, and type alias declarations into smap and verifies alias acyclicity and well-formedness.
def xae_prescan_type_decls_loop(forms, smap):
    res = xae_prescan_collect_loop(forms, smap, {}, {}, None)
    sm1 = head(res)
    al_names = tail(res)
    if (not (al_names is None)):
        xae_alias_check_all(al_names, {}, sm1)
        xae_prescan_validate_aliases(al_names, sm1)
    else:
        True
    return xae_t21a_finalize_prescan(reverse(al_map_get_or(sm1, sym("__nt_names"), None)), sm1)

