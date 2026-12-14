# [Alien pure view (python) | 246 fns, 0 structs | 0 effectful]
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

# Lowercased print name of a symbol, the spelling every declaration table in the compiler is keyed by.
def xa_ref_low(x):
    return string_downcase(str(x))

# `xa-ref-low` for a candidate binder of any shape: a non-symbol can never match a declaration name.
def xa_ref_low2(x):
    if symbolp(x):
        return xa_ref_low(x)
    else:
        return ""

# True when `s` starts with `pfx`, used for the generated `<struct>-with-<field>` updater exemption.
def xa_ref_prefix_p(s, pfx):
    return (string_eq_at(s, 0, pfx) if (al_len(s) >= al_len(pfx)) else None)

# True when `x` can bind a refinement predicate: a plain non-reserved symbol, never a keyword, number,
# effect token, qualified name or list.
def xa_ref_binder_sym_p(x):
    return (
        (
            (
                (
                    lambda s:
                        (
                            al_bool((al_len(s) > 0)) and
                            (
                                al_bool((not al_equal(al_at(s, 0), 33))) and
                                (
                                    al_bool((not al_equal(s, "_"))) and
                                    (al_bool((not al_equal(s, "nil"))) and al_bool((string_find(s, "/", 0) < 0)))
                                )
                            )
                        )
                )(xa_ref_low(x))
                if (not al_eq(x, True))
                else None
            )
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# Binds a refinement predicate's binder to the value it constrains with a `let` instead of renaming the binder
# inside the predicate. That is capture-avoiding in both directions: a binding inside the predicate that
# shadows the binder keeps its own meaning, and a predicate that mentions the target name reads the target it
# always meant, so no rename can turn a predicate into a tautology.
def xa_ref_bind_pred(pred, bsym, to):
    if (pred is None):
        return None
    else:
        return [sym("let"), [[bsym, to]], pred]

# Conjoins an alias predicate with an inline one, dropping either side when it is absent.
def xa_ref_conj(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    else:
        return [sym("and"), a, b]

# True when `hd` heads a type expression rather than a predicate call, so `(map k (vec k))` is never read as a
# refinement of `map` and `(> p 0)` always is.
def xa_ref_type_head_p(hd, tnames):
    return (
        (
            lambda s:
                al_or(
                    xa_builtin_type_name_p(s),
                    lambda: al_or(xa_numeric_type_name_p(s), lambda: al_bool((not (xa_sb_has_p(s, tnames) is None))))
                )
        )(xa_ref_low(hd))
        if symbolp(hd)
        else None
    )

# True when every element of `ps` is a call-shaped predicate form, the locked refinement grammar for the
# predicates of a refinement spec (several predicates mean their conjunction).
def xa_ref_preds_shape_p(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return None
    elif (pairp(head(ps)) and al_truthy(xa_asm_proper_list_p(head(ps))) and symbolp(head(head(ps)))):
        return xa_ref_preds_shape_p(tail(ps))
    else:
        return None

# Names a type head that takes type arguments or structure, so it can never be the base of a refinement spec;
# `(map k (vec k))` and `(fn (a) bool)` stay type applications; Wave-T18 borrow heads (`&vec`, `&strbuf` ...) too.
def xa_ref_param_head_p(s):
    return al_or(
        xa_bor_head_p(s),
        lambda: xa_str_in(
            s,
            "fn",
            "function",
            "values",
            "struct",
            "data",
            "type",
            "module",
            "import",
            "?",
            "tuple",
            "or",
            "opt",
            "map",
            "vec",
            "vector",
            "pvec",
            "list",
            "pair",
            "future",
            "pid",
            "t",
            "nil",
            "_",
            "any",
            "record",
            "!record"
        )
    )

# True when `hd` can be the base of a refinement spec: a symbol naming an atomic type, a 0-arity declared type
# or another refinement alias, per the locked Wave-T12 refinement grammar (never a compound type expression).
def xa_ref_base_ok_p(hd, tnames):
    return (
        (
            (
                lambda s:
                    (
                        (
                            (
                                (lambda ar: (al_bool((ar is None)) or al_equal(ar, 0)))(xa_sb_get_val(s, tnames))
                                if (xa_ref_param_head_p(s) is None)
                                else None
                            )
                            if (not al_equal(al_at(s, 0), 33))
                            else None
                        )
                        if (al_len(s) > 0)
                        else None
                    )
            )(xa_ref_low(hd))
            if (not (hd is None))
            else None
        )
        if symbolp(hd)
        else None
    )

# True when the base of a refinement spec provably takes no type arguments: an atomic builtin or numeric
# type, or a type this unit declares with arity 0. Such a base can never head a type application, so a
# binder that merely shares a declared type's name (`(type Port (i64 p ...))`, whose own folded name is the
# binder, or a binder named after a sibling struct) is still a binder, not a type argument.
def xa_ref_base_atomic_p(hd, tnames):
    return (
        (
            lambda s:
                al_or(
                    xa_builtin_type_name_p(s),
                    lambda: al_or(xa_numeric_type_name_p(s), lambda: al_equal(xa_sb_get_val(s, tnames), 0))
                )
        )(xa_ref_low(hd))
        if symbolp(hd)
        else None
    )

# Classifies a type expression: 2 for a well-formed refinement spec `(Base binder pred ...)`, 1 for an attempt
# whose binder is unusable (rejected by the caller), 0 for a plain or parameterized type. A generic type parameter
# of the scope (`tpset`) is no refinement base, exactly as in alien-eval: it names neither an atomic type nor an alias.
def xa_ref_spec_kind(texpr, tnames, tpset):
    if ((pairp(texpr) is None) or (xa_asm_proper_list_p(texpr) is None) or (xa_list_len(texpr) < 3)):
        return 0
    else:
        b = nth(1, texpr)
        ps = tail(tail(texpr))
        atomic = xa_ref_base_atomic_p(head(texpr), tnames)
        if (xa_ref_base_ok_p(head(texpr), tnames) is None):
            return 0
        elif (not (xa_sb_has_p(xa_ref_low2(head(texpr)), tpset) is None)):
            return 0
        elif (xa_ref_preds_shape_p(ps) is None):
            return 0
        elif (not (xa_sb_has_p(xa_ref_low2(b), tpset) is None)):
            return 0
        elif ((atomic is None) and (not (xa_sb_has_p(xa_ref_low2(b), tnames) is None))):
            return 0
        elif ((atomic is None) and symbolp(b) and al_truthy(xa_ref_type_head_p(b, tnames))):
            return 0
        elif (xa_ref_binder_sym_p(b) is None):
            return 1
        else:
            return 2

# Rejects a refinement spec whose binder is not a plain variable symbol, keeping a malformed alias or field
# from silently compiling as an unconstrained type.
def xa_ref_chk_spec(kind, texpr, ctx):
    if al_equal(kind, 1):
        raise RuntimeError(("Type error: refinement binder must be a variable symbol in " + (ctx + (": " + format_sexp(texpr)))))
    else:
        return True

# Collects every declared struct, ADT and type-alias name of the unit with its arity, the vocabulary that keeps
# a refinement spec apart from a parameterized type application.
def xa_ref_collect_tnames(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            pairp(tail(f)) and
            al_truthy(xa_str_in(xa_ref_low(head(f)), "type", "struct", "defstruct", "data"))):
            h = xa_parse_type_hdr(nth(1, f), "Type error")
            return xa_ref_collect_tnames(tail(forms), xa_avl_put(nth(0, h), nth(1, h), acc))
        else:
            return xa_ref_collect_tnames(tail(forms), acc)

# Type parameters of a `(type (Name a) ...)` header as a lookup set, so a generic alias body never reads its own
# parameter as a refinement binder.
def xa_ref_hdr_tpset(hdr):
    return xa_str_list_to_avl(nth(2, xa_parse_type_hdr(hdr, "Type error")), None)

# Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
# the check never turns a pathological but legal predicate into a compile error.
def xa_ref_fv_lim():
    return 2048

# Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
# their expression positions are scanned (a `case` key and a `match` pattern are data, never references).
def xa_ref_fv_binder_head_p(s):
    return xa_str_in(
        s,
        "let",
        "let*",
        "lambda",
        "par-let",
        "bind",
        "mv-let",
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "case",
        "match",
        "recv-match",
        "cond"
    )

# Heads whose sub-expression the free-variable scan skips: `quote` and a vector literal, whose data are not
# expressions at all (a `quasiquote` template is data too, but its holes are code: `xa-ref-qq-code`). Every other form,
# a binding form the scan does not model included, has all of its arguments scanned as expressions, so an unmodelled
# binder fails closed as a free name instead of hiding a real free variable (a skipped `case` or `match` arm let
# `(case p ((0) t) (t (= p y)))` read the use site's `y`).
def xa_ref_fv_opaque_head_p(s):
    return xa_str_in(s, "quote", "__xa_vec_lit")

# True for a well-formed `(quasiquote T)` form, the one shape the expander lowers as a template.
def xa_ref_qq_form_p(x):
    return (
        pairp(x) and
        (
            al_equal(xa_ref_low2(head(x)), "quasiquote") and
            (pairp(tail(x)) and al_bool((tail(tail(x)) is None)))
        )
    )

# True for a well-formed `,` or `,@` hole, `(unquote E)` or `(unquote-splicing E)`, of a quasiquote template.
def xa_ref_qq_hole_p(x):
    return (
        (
            (pairp(tail(x)) and al_bool((tail(tail(x)) is None)))
            if al_truthy(xa_str_in(xa_ref_low2(head(x)), "unquote", "unquote-splicing"))
            else None
        )
        if pairp(x)
        else None
    )

# The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, found with the nesting depth the
# expander tracks (`xa-chk-push-qq-unq-raw`), or nil for a malformed form. Every other part of `T` is data, never a
# reference, a call or a `lambda`: scanning `` `(a b) `` as code read the literal `b` as a free variable.
def xa_ref_qq_code(x):
    if al_truthy(xa_ref_qq_form_p(x)):
        return xa_chk_push_qq_unq_raw([cons(nth(1, x), 0)], None)
    else:
        return None

# Names that are values in their own right rather than references: `t`, `nil`, a keyword, an effect token.
def xa_ref_fv_literal_sym_p(x):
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
                                (al_bool((al_len(s) > 0)) and (al_equal(al_at(s, 0), 58) or al_equal(al_at(s, 0), 33)))
                            )
                        )
                    )
            )(xa_ref_low(x))
        )
    )

# Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
def xa_ref_fv_bnd_name(b):
    if symbolp(b):
        return b
    elif (pairp(b) is None):
        return None
    elif symbolp(head(b)):
        return head(b)
    elif (pairp(head(b)) and symbolp(head(head(b)))):
        return head(head(b))
    else:
        return None

# Adds every name a binding or parameter list introduces to the scope set.
def xa_ref_fv_add_names(bs, sc):
    if (pairp(bs) is None):
        return sc
    else:
        nm = xa_ref_fv_bnd_name(head(bs))
        return xa_ref_fv_add_names(tail(bs), (xa_avl_put(xa_ref_low(nm), True, sc) if symbolp(nm) else sc))

# Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
def xa_ref_fv_push_inits(bs, sc, stk):
    if (pairp(bs) is None):
        return stk
    else:
        b = head(bs)
        return xa_ref_fv_push_inits(tail(bs), sc, (cons(cons(nth(1, b), sc), stk) if (pairp(b) and pairp(tail(b))) else stk))

# Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names
# earlier bindings introduce and no later one. Extending the scope with all of them upfront would let a
# later binding back-shadow a free name in an earlier initializer, so `(let* ((a y) (y 1)) (= p a))` read
# the use site's `y` while the scan called it bound.
def xa_ref_fv_push_inits_seq(bs, sc, stk):
    if (pairp(bs) is None):
        return stk
    else:
        b = head(bs)
        nm = xa_ref_fv_bnd_name(b)
        nstk = (cons(cons(nth(1, b), sc), stk) if (pairp(b) and pairp(tail(b))) else stk)
        return xa_ref_fv_push_inits_seq(tail(bs), (xa_avl_put(xa_ref_low(nm), True, sc) if symbolp(nm) else sc), nstk)

# Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
# tokens are types rather than expressions.
def xa_ref_fv_lam_body(e):
    rest = tail(tail(e))
    if (pairp(rest) and symbolp(head(rest)) and al_equal(xa_ref_low(head(rest)), "->")):
        return tail(tail(rest))
    else:
        return rest

# Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
# inside the predicate and a call head (a function name) may appear. A refined alias is expanded at every
# use site, so a free name would silently capture whatever the use site happens to bind under that name
# (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns
# the set `hs` extended with every free call head; a nil `ctx` only collects heads and rejects nothing, and a `t`
# `ctx` collects every free value name too (`xa-ref-free-refs`). `tn` is the unit's declared type names plus its
# ADT variants under `__data_var:`.
def xa_ref_fv_scan(stk, bsym, ctx, hs, tn, n):
    if (stk is None):
        return hs
    elif (n > xa_ref_fv_lim()):
        return hs
    else:
        it = head(stk)
        e = head(it)
        sc = tail(it)
        rem = tail(stk)
        if al_truthy(xa_ref_fv_literal_sym_p(e)):
            return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        elif (symbolp(e) and
            ((ctx is None) or
                al_equal(xa_ref_low(e), xa_ref_low(bsym)) or
                (not (xa_sb_has_p(xa_ref_low(e), sc) is None)))):
            return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        elif (symbolp(e) and al_eq(ctx, True)):
            return xa_ref_fv_scan(rem, bsym, ctx, xa_avl_put(xa_ref_low(e), True, hs), tn, (n + 1))
        elif symbolp(e):
            raise RuntimeError(("Type error: refinement predicate in " + (ctx + (" references free variable " + (str(e) + ("; only the binder " + (str(bsym) + " and function names may appear")))))))
        elif (pairp(e) is None):
            return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        elif (xa_asm_proper_list_p(e) is None):
            return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        elif (symbolp(head(e)) is None):
            return xa_ref_fv_scan(xa_nt_gref_push_pol(e, sc, rem), bsym, ctx, hs, tn, (n + 1))
        elif al_truthy(xa_ref_fv_opaque_head_p(xa_ref_low(head(e)))):
            return xa_ref_fv_scan(rem, bsym, ctx, hs, tn, (n + 1))
        elif al_equal(xa_ref_low(head(e)), "quasiquote"):
            return xa_ref_fv_scan(xa_nt_gref_push_pol(xa_ref_qq_code(e), sc, rem), bsym, ctx, hs, tn, (n + 1))
        elif al_truthy(xa_ref_fv_binder_head_p(xa_ref_low(head(e)))):
            return xa_ref_fv_scan(xa_ref_fv_push_binder(e, sc, tn, rem), bsym, ctx, hs, tn, (n + 1))
        else:
            return xa_ref_fv_scan(xa_nt_gref_push_pol(tail(e), sc, rem), bsym, ctx, xa_ref_fv_add_head(head(e), bsym, sc, hs), tn, (n + 1))

# Records call head `h` in the head set unless it names the binder, a name bound inside the predicate or a core
# special form, which no local binding can shadow (`(let ((or f)) (or a b))` still means the special form).
def xa_ref_fv_add_head(h, bsym, sc, hs):
    s = xa_ref_low(h)
    if (al_equal(s, xa_ref_low(bsym)) or
        (not (xa_sb_has_p(s, sc) is None)) or
        al_truthy(xa_chk_shape_special_p(s))):
        return hs
    else:
        return xa_avl_put(s, True, hs)

# Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
# inline refinement spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: the
# lambda pass checks each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use
# site's `y` (`xa-ref-fv-push-bnd-specs`).
def xa_ref_fv_push_binder(e, sc, tn, rem):
    hs = xa_ref_low(head(e))
    bs = xa_nth_safe(1, e)
    nsc = xa_ref_fv_add_names(bs, sc)
    if al_equal(hs, "lambda"):
        return xa_ref_fv_push_lam_refs(e, nsc, tn, xa_nt_gref_push_pol(xa_ref_fv_lam_body(e), nsc, rem))
    elif (al_equal(hs, "let") or al_equal(hs, "par-let")):
        return xa_ref_fv_push_bnd_specs(bs, sc, None, tn, xa_ref_fv_push_inits(bs, sc, xa_nt_gref_push_pol(tail(tail(e)), nsc, rem)))
    elif al_equal(hs, "let*"):
        return xa_ref_fv_push_bnd_specs(bs, sc, True, tn, xa_ref_fv_push_inits_seq(bs, sc, xa_nt_gref_push_pol(tail(tail(e)), nsc, rem)))
    elif (al_equal(hs, "if-some") or al_equal(hs, "when-some")):
        sbs = ([bs] if (pairp(bs) and symbolp(head(bs))) else bs)
        snsc = xa_ref_fv_add_names(sbs, sc)
        rest = tail(tail(e))
        then_es = (([head(rest)] if pairp(rest) else None) if al_equal(hs, "if-some") else rest)
        else_es = (tail(rest) if (al_equal(hs, "if-some") and pairp(rest)) else None)
        return xa_ref_fv_push_bnd_specs(sbs, sc, True, tn, xa_ref_fv_push_inits_seq(sbs, sc, xa_nt_gref_push_pol(then_es, snsc, xa_nt_gref_push_pol(else_es, sc, rem))))
    elif (al_equal(hs, "if-match") or al_equal(hs, "when-match")):
        pat = xa_nth_safe(1, e)
        scrut = xa_nth_safe(2, e)
        rest = xa_ref_tail(3, e)
        psc = xa_ref_clause_binds(pat, tn, sc)
        then_es = (([head(rest)] if pairp(rest) else None) if al_equal(hs, "if-match") else rest)
        else_es = (tail(rest) if (al_equal(hs, "if-match") and pairp(rest)) else None)
        return xa_ref_fv_push_pat_code(pat, sc, tn, cons(cons(scrut, sc), xa_nt_gref_push_pol(then_es, psc, xa_nt_gref_push_pol(else_es, sc, rem))))
    elif (al_equal(hs, "bind") or al_equal(hs, "mv-let")):
        return xa_ref_fv_push_var_specs(bs, nsc, tn, cons(cons(xa_nth_safe(2, e), sc), xa_nt_gref_push_pol(tail(tail(tail(e))), nsc, rem)))
    elif al_equal(hs, "cond"):
        return xa_ref_fv_push_clauses(tail(e), sc, 0, tn, rem)
    elif al_equal(hs, "case"):
        return cons(cons(bs, sc), xa_ref_fv_push_clauses(tail(tail(e)), sc, 1, tn, rem))
    elif al_equal(hs, "recv-match"):
        return xa_ref_fv_push_clauses(tail(e), sc, 2, tn, rem)
    else:
        return cons(cons(bs, sc), xa_ref_fv_push_clauses(tail(tail(e)), sc, 2, tn, rem))

# Pushes the inline refinements of a `lambda` nested in an alias predicate: the `(x T pred)` slot of a parameter and
# every predicate of an inline spec `(Base b pred ...)` on a parameter or on the `->` return, and the predicate of a
# two-element `(Alias pred)` return (`xa-ref-fv-push-lam-ret`). The lambda pass lowers each into an always-on check run
# inside the lambda, so each is scanned like its body, a spec binder in scope on top of the lambda's own parameters (a
# free `y` in `(lambda ((a i64 (= a y))) ...)` read the use site's `y`).
def xa_ref_fv_push_lam_refs(e, nsc, tn, stk):
    sig = xa_split_defun_sig(tail(tail(e)))
    return xa_ref_fv_push_param_refs(xa_nth_safe(1, e), nsc, tn, (xa_ref_fv_push_lam_ret(nth(1, sig), nsc, tn, stk) if al_truthy(nth(0, sig)) else stk))

# Pushes the code of a nested `lambda`'s `->` return: the predicate of a two-element `(T pred)` return over a 0-arity
# declared type or a compound type (a refined container or an inline spec), which the always-on return guard checks
# with `result` bound (`xa-ref-lam-ret-pred`), under `sc` plus `result`, with the head's own spec; any other return goes
# through `xa-ref-fv-push-spec`. Read only as a spec, `-> (Port (= result y))` inside a record alias's field spec left
# `y` unscanned, so every `--check-contracts` tier read the caller's `y`.
def xa_ref_fv_push_lam_ret(rawret, sc, tn, stk):
    if (pairp(rawret) and
        al_truthy(xa_asm_proper_list_p(rawret)) and
        al_equal(xa_list_len(rawret), 2) and
        (pairp(head(rawret)) or
            (symbolp(head(rawret)) and
                (not (head(rawret) is None)) and
                al_equal(xa_sb_get_val(xa_ref_low(head(rawret)), tn), 0))) and
        al_truthy(xa_ref_ret_pred_form_p(nth(1, rawret), tn, None))):
        return xa_ref_fv_push_spec(head(rawret), sc, tn, cons(cons(nth(1, rawret), xa_avl_put("result", True, sc)), stk))
    else:
        return xa_ref_fv_push_spec(rawret, sc, tn, stk)

# Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
# desugaring reads it (`xa-ref-type-pred`), under the scope extended with its binder, and those of every field spec
# of an inline record (`xa-ref-rec-leaves`) or element and key spec of a container (`xa-ref-ctr-elems`), which the
# record or element check runs under the same scope; any other annotation pushes nothing. Stopping at `(? ...)` hid a
# lambda parameter `(a (? (i64 q (= q y))))` from the scan, and stopping at a record hid
# `(let (((r (record (:k (i64 q (= q y))))) p)) t)`.
def xa_ref_fv_push_spec(texpr, sc, tn, stk):
    u = head(xa_ref_unwrap_opt(texpr, 0))
    if al_equal(xa_ref_spec_kind(u, tn, None), 2):
        return xa_nt_gref_push_pol(tail(tail(u)), xa_avl_put(xa_ref_low(nth(1, u)), True, sc), stk)
    elif al_truthy(xa_rec_type_p(u)):
        return xa_ref_fv_push_leaves(xa_ref_rec_leaves([u], None), sc, tn, stk)
    elif (not (xa_ref_ctr_elems(u, tn) is None)):
        return xa_ref_fv_push_leaves(xa_ref_ctr_elems(u, tn), sc, tn, stk)
    else:
        return stk

# The key and element types of a container annotation `xa-ref-ctr-parts` splits, a nil key type left out, or nil for
# any other type: the types whose specs an element check runs.
def xa_ref_ctr_elems(u, tn):
    parts = xa_ref_ctr_parts(u, tn)
    if (parts is None):
        return None
    elif (nth(1, parts) is None):
        return [nth(2, parts)]
    else:
        return [nth(1, parts), nth(2, parts)]

# `xa-ref-fv-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
def xa_ref_fv_push_leaves(ts, sc, tn, stk):
    if (ts is None):
        return stk
    else:
        return xa_ref_fv_push_leaves(tail(ts), sc, tn, xa_ref_fv_push_spec(head(ts), sc, tn, stk))

# Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
# `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead. The record
# desugaring checks each of them under the scope of the record's own check (`xa-rec-refine-fields`); an `&open` row
# holds no type, and a record alias is named, not walked, as `xa-ref-alias-part` reads an alias name.
def xa_ref_rec_leaves(stk, acc):
    if (stk is None):
        return acc
    else:
        u = head(xa_ref_unwrap_opt(head(stk), 0))
        if al_truthy(xa_rec_type_p(u)):
            return xa_ref_rec_leaves(xa_rec_ref_scan_items(tail(u), tail(stk)), acc)
        else:
            return xa_ref_rec_leaves(tail(stk), cons(u, acc))

# Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
# `let*` (`seq` t) binding list under the scope its check sees (`xa-ref-rw-let-bnds`, `xa-ref-fold-letstar`): the outer
# scope and the binder itself, plus every earlier binder of a `let*`.
def xa_ref_fv_push_bnd_specs(bs, sc, seq, tn, stk):
    if (pairp(bs) is None):
        return stk
    else:
        bsc = xa_ref_fv_add_names([head(bs)], sc)
        return xa_ref_fv_push_bnd_specs(tail(bs), (bsc if al_truthy(seq) else sc), seq, tn, (
            xa_ref_fv_push_spec(nth(1, head(head(bs))), bsc, tn, stk)
            if al_truthy(xa_ref_typed_bnd_p(head(bs)))
            else stk
        ))

# Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
# every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
def xa_ref_fv_push_var_specs(vs, sc, tn, stk):
    if (pairp(vs) is None):
        return stk
    elif al_truthy(xa_ref_typed_var_p(head(vs))):
        return xa_ref_fv_push_var_specs(tail(vs), sc, tn, xa_ref_fv_push_spec(nth(1, head(vs)), sc, tn, stk))
    else:
        return xa_ref_fv_push_var_specs(tail(vs), sc, tn, stk)

# Pushes the inline refinements of every `lambda` parameter: the third slot of `(x T pred)` and the predicates of an
# inline spec in the type slot.
def xa_ref_fv_push_param_refs(ps, sc, tn, stk):
    if (pairp(ps) is None):
        return stk
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        p = head(ps)
        s1 = xa_ref_fv_push_spec(nth(1, p), sc, tn, stk)
        return xa_ref_fv_push_param_refs(tail(ps), sc, tn, (cons(cons(nth(2, p), sc), s1) if pairp(tail(tail(p))) else s1))
    else:
        return xa_ref_fv_push_param_refs(tail(ps), sc, tn, stk)

# Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer scope `sc`.
def xa_ref_fv_push_pat_slots(slots, sc, tn, stk):
    if (slots is None):
        return stk
    else:
        s = head(slots)
        return xa_ref_fv_push_pat_slots(tail(slots), sc, tn, (cons(cons(nth(1, s), sc), stk) if al_equal(head(s), "D") else (xa_ref_fv_push_spec(nth(1, s), sc, tn, stk) if al_equal(head(s), "T") else stk)))

# Pushes record default expressions and inline type-pattern specs of `pat` under outer scope `sc`.
def xa_ref_fv_push_pat_code(pat, sc, tn, stk):
    if (xa_mpat_pslots_p(pat) is None):
        return stk
    else:
        return xa_ref_fv_push_pat_slots(xa_mpat_pslots(pat), sc, tn, stk)

# Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping
# `&open`, keyword keys, `:opt` markers, and default expressions.
def xa_ref_fv_push_rec_items(its, stk):
    if (pairp(its) is None):
        return stk
    else:
        it = head(its)
        if ((pairp(it) is None) or (xa_asm_proper_list_p(it) is None)):
            return xa_ref_fv_push_rec_items(tail(its), stk)
        else:
            n = xa_list_len(it)
            if (al_equal(n, 1) and al_truthy(xa_rec_kw_name(head(it)))):
                kw = xa_rec_kw_name(head(it))
                return xa_ref_fv_push_rec_items(tail(its), cons(string_to_symbol(al_sub(kw, 1, al_len(kw))), stk))
            elif al_equal(n, 2):
                return xa_ref_fv_push_rec_items(tail(its), cons(nth(1, it), stk))
            elif (al_equal(n, 3) or al_equal(n, 4)):
                return xa_ref_fv_push_rec_items(tail(its), cons(nth(2, it), stk))
            else:
                return xa_ref_fv_push_rec_items(tail(its), stk)

# Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
# `match` / `recv-match` (2: pattern default/spec code under `sc`, plus guard and body under the scope extended with
# the variables the clause pattern binds; an `(:after ms)` clause binds nothing) clauses.
def xa_ref_fv_push_clauses(cls, sc, mode, tn, stk):
    if (pairp(cls) is None):
        return stk
    elif (pairp(head(cls)) is None):
        return xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, cons(cons(head(cls), sc), stk))
    elif al_equal(mode, 0):
        return xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, xa_nt_gref_push_pol(
            (tail(head(cls)) if al_truthy(xa_case_is_def_head_p(head(head(cls)))) else head(cls)),
            sc,
            stk
        ))
    elif al_equal(mode, 1):
        return xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, xa_nt_gref_push_pol(tail(head(cls)), sc, stk))
    elif al_truthy(xa_ref_recv_after_p(head(head(cls)))):
        return xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, xa_nt_gref_push_pol(tail(head(head(cls))), sc, xa_nt_gref_push_pol(tail(head(cls)), sc, stk)))
    else:
        return xa_ref_fv_push_clauses(tail(cls), sc, mode, tn, xa_ref_fv_push_pat_code(head(head(cls)), sc, tn, xa_nt_gref_push_pol(tail(head(cls)), xa_ref_clause_binds(head(head(cls)), tn, sc), stk)))

# True for the `(:after ms)` head of a `recv-match` timeout clause, which matches no message and binds nothing.
def xa_ref_recv_after_p(c0):
    return (pairp(c0) and (symbolp(head(c0)) and al_equal(xa_ref_low2(head(c0)), ":after")))

# Scope a `match` / `recv-match` clause guard and body see: `sc` plus the variables the clause pattern binds, and
# nothing more for the bare catch-all `else` (`xa-mac-norm-top-else`).
def xa_ref_clause_binds(pat, tn, sc):
    if (symbolp(pat) and al_equal(xa_ref_low2(pat), "else")):
        return sc
    else:
        return xa_ref_fv_pat_names([pat], tn, sc)

# Adds the variables a `match` pattern binds to the scope set, modelling `xa-mac-pat-flat-vars-loop`: a quoted or
# vector-literal datum binds nothing, `record` binds only its field sub-patterns and puns (never keys or defaults),
# `(: pat T)` binds only `pat` (never `T`), other list patterns bind in their arguments, and a bare symbol binds
# unless it is `_`, `t`, `nil`, a keyword, a qualified name or an ADT variant.
def xa_ref_fv_pat_names(stk, tn, sc):
    if (stk is None):
        return sc
    elif pairp(head(stk)):
        p = head(stk)
        hn = (xa_ref_low(head(p)) if symbolp(head(p)) else "")
        if (al_equal(hn, "") or al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit"))):
            return xa_ref_fv_pat_names(tail(stk), tn, sc)
        elif al_equal(hn, "record"):
            return xa_ref_fv_pat_names(xa_ref_fv_push_rec_items(tail(p), tail(stk)), tn, sc)
        elif (al_equal(hn, ":") and al_truthy(xa_asm_proper_list_p(p)) and al_equal(xa_list_len(p), 3)):
            return xa_ref_fv_pat_names(cons(nth(1, p), tail(stk)), tn, sc)
        else:
            return xa_ref_fv_pat_names(xa_tgx_push_elems(tail(p), tail(stk)), tn, sc)
    elif al_truthy(xa_ref_pat_var_p(head(stk), tn)):
        return xa_ref_fv_pat_names(tail(stk), tn, xa_avl_put(xa_ref_low(head(stk)), True, sc))
    else:
        return xa_ref_fv_pat_names(tail(stk), tn, sc)

# True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, not a keyword, no qualified constructor
# name, and no variant of the unit's `data` declarations (`tn` carries those under `__data_var:`, as the macro table does).
def xa_ref_pat_var_p(x, tn):
    return (
        (
            (
                (
                    lambda s:
                        (
                            al_bool((not al_truthy(xa_str_in(s, "_", "t", "nil")))) and
                            (
                                (al_bool(al_num_eq(al_len(s), 0)) or al_bool((not al_equal(al_at(s, 0), 58)))) and
                                (
                                    al_bool((string_find(s, "/", 0) < 0)) and
                                    al_bool((xa_sb_has_p(("__data_var:" + s), tn) is None))
                                )
                            )
                        )
                )(xa_ref_low(x))
                if (not al_eq(x, True))
                else None
            )
            if (not (x is None))
            else None
        )
        if symbolp(x)
        else None
    )

# Runs the free-variable check over every predicate of one refined alias.
def xa_ref_fv_chk_preds(ps, bsym, ctx, tn):
    if (pairp(ps) is None):
        return True
    else:
        _r = xa_ref_fv_scan([cons(head(ps), None)], bsym, ctx, None, tn, 0)
        return xa_ref_fv_chk_preds(tail(ps), bsym, ctx, tn)

# Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
# (`xa-ref-rec-leaves`), each spec's predicates against its own binder, under the alias's type parameters `tps`.
def xa_ref_fv_chk_rec(ts, ctx, tn, tps):
    if (ts is None):
        return True
    elif al_equal(xa_ref_spec_kind(head(ts), tn, tps), 2):
        _r = xa_ref_fv_chk_preds(tail(tail(head(ts))), nth(1, head(ts)), ctx, tn)
        return xa_ref_fv_chk_rec(tail(ts), ctx, tn, tps)
    else:
        return xa_ref_fv_chk_rec(tail(ts), ctx, tn, tps)

# Adds the name of every ADT variant the unit's `data` declarations introduce under `__data_var:<name>`, the key
# the macro table uses, so the free-variable scan tells a nullary constructor pattern from a pattern variable.
def xa_ref_collect_vars(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        return xa_ref_collect_vars(tail(forms), (
            xa_ref_put_vars(tail(tail(f)), acc)
            if (pairp(f) and symbolp(head(f)) and al_equal(xa_ref_low2(head(f)), "data") and pairp(tail(f)))
            else acc
        ))

# Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
def xa_ref_put_vars(vs, acc):
    if (pairp(vs) is None):
        return acc
    elif (symbolp(head(vs)) and (not (head(vs) is None))):
        return xa_ref_put_vars(tail(vs), xa_avl_put(("__data_var:" + xa_ref_low(head(vs))), True, acc))
    elif (pairp(head(vs)) and symbolp(head(head(vs))) and (not (head(head(vs)) is None))):
        return xa_ref_put_vars(tail(vs), xa_avl_put(("__data_var:" + xa_ref_low(head(head(vs)))), True, acc))
    else:
        return xa_ref_put_vars(tail(vs), acc)

# Collects the unit's refined `(type Name (Base b pred ...))` aliases into `(table plain-table order)`:
# each refined alias records `(binder preds base)` and each plain `(type A B)` records its target, so a plain
# alias of a refined one inherits the refinement. A generic `(type (W a) ...)` alias is left out: its applications
# `(W i64)` never carry a refinement (alien-eval agrees), and its own target `(type (W E) E)` names its parameter,
# so recording it read `-> (W i64)` as a two-element `(Alias pred)` return and `(W E)` as the alias `E`. A record
# alias `(type E (record ...))`, generic or not, is expanded at every use site too, so its field specs take the same
# free-variable check (`xa-ref-fv-chk-rec`): `(:k (i64 q (= q y)))` read the caller's `y`.
def xa_ref_collect_refs(forms, tnames, tab, plains, order):
    if (forms is None):
        return [tab, plains, reverse(order)]
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(xa_ref_low(head(f)), "type") and
            al_truthy(xa_asm_proper_list_p(f)) and
            al_equal(xa_list_len(f), 3)):
            hdr = nth(1, f)
            nm = nth(0, xa_parse_type_hdr(hdr, "Type error"))
            tgt = nth(2, f)
            tps = xa_ref_hdr_tpset(hdr)
            kind = xa_ref_spec_kind(tgt, tnames, tps)
            _chk = xa_ref_chk_spec(kind, tgt, ("type " + nm))
            _rfv = (
                True
                if (xa_rec_type_p(tgt) is None)
                else xa_ref_fv_chk_rec(xa_ref_rec_leaves([tgt], None), ("type " + nm), tnames, tps)
            )
            if (not (tps is None)):
                return xa_ref_collect_refs(tail(forms), tnames, tab, plains, order)
            elif al_equal(kind, 2):
                if (not (xa_sb_has_p(nm, tab) is None)):
                    raise RuntimeError(("Type error: duplicate type alias " + nm))
                else:
                    _fv = xa_ref_fv_chk_preds(tail(tail(tgt)), nth(1, tgt), ("type " + nm), tnames)
                    return xa_ref_collect_refs(tail(forms), tnames, xa_avl_put(nm, [nth(1, tgt), tail(tail(tgt)), head(tgt)], tab), plains, cons(nm, order))
            elif (symbolp(tgt) and (not (tgt is None))):
                return xa_ref_collect_refs(tail(forms), tnames, tab, xa_avl_put(nm, tgt, plains), cons(nm, order))
            else:
                return xa_ref_collect_refs(tail(forms), tnames, tab, plains, order)
        else:
            return xa_ref_collect_refs(tail(forms), tnames, tab, plains, order)

# Walks an alias chain from `nm`, collecting each level as `(binder . predicates)` from the innermost base
# outward; a plain alias is followed through, a chain ending at a foreign refined alias (the `" ?foreign"` table of
# `tab`) takes its serialized levels first, and a repeated name is a cycle and fails closed.
def xa_ref_chain_loop(nm, tab, plains, seen, acc):
    if (not (xa_sb_has_p(nm, seen) is None)):
        raise RuntimeError(("Type error: cyclic refined type alias " + nm))
    else:
        ent = xa_sb_get_val(nm, tab)
        pl = xa_sb_get_val(nm, plains)
        if (not (ent is None)):
            return xa_ref_chain_loop(xa_ref_low(nth(2, ent)), tab, plains, xa_avl_put(nm, True, seen), cons(cons(nth(0, ent), nth(1, ent)), acc))
        elif (not (pl is None)):
            return xa_ref_chain_loop(xa_ref_low(pl), tab, plains, xa_avl_put(nm, True, seen), acc)
        else:
            return xa_append_fast(xa_sb_get_val(nm, xa_sb_get_val(" ?foreign", tab)), acc)

# Resolves one alias to its base-first list of `(binder . predicates)` levels, so a chained alias such as
# `(type PrivPort (Port p (<= p 1023)))` carries `Port`'s range ahead of its own bound.
def xa_ref_resolve_one(nm, tab, plains):
    return xa_ref_chain_loop(nm, tab, plains, None, None)

# Builds the resolved refinement table keyed by alias name; a plain alias of a refined one resolves to the
# same levels, so `(type MyPort Port)` keeps `Port`'s predicate.
def xa_ref_resolve_all(names, tab, plains, acc):
    if (names is None):
        return acc
    else:
        return xa_ref_resolve_all(tail(names), tab, plains, xa_avl_put(head(names), xa_ref_resolve_one(head(names), tab, plains), acc))

# Conjoins the predicates of one chain level under a `let` binding its own binder to `to`.
def xa_ref_level_pred(lv, to):
    return xa_ref_bind_pred(xa_vecn_conj_list(tail(lv)), head(lv), to)

# Folds every chain level of a resolved alias into one predicate over `to`.
def xa_ref_levels_pred(lvs, to, acc):
    if (lvs is None):
        return acc
    else:
        return xa_ref_levels_pred(tail(lvs), to, xa_ref_conj(acc, xa_ref_level_pred(head(lvs), to)))

# Predicate of refined alias `nm` over the value `to`, or nil when `nm` carries no refinement.
def xa_ref_alias_pred(nm, to, rtab):
    lvs = xa_sb_get_val(nm, rtab)
    if (lvs is None):
        return None
    else:
        return xa_ref_levels_pred(lvs, to, None)

# `xa-ref-alias-pred` for a type name read where the generic type parameters `tpset` are in scope: a parameter that
# shares a refined alias's spelling (`(def (id E) ((x E)) -> E x)` beside `(type E (i64 p (even-p p)))`) names the
# parameter, never the alias, so it contributes no predicate.
def xa_ref_alias_pred_tp(nm, to, rtab, tpset):
    if (not (xa_sb_has_p(nm, tpset) is None)):
        return None
    else:
        return xa_ref_alias_pred(nm, to, rtab)

# Free call heads of an expanded predicate: the function names its calls reach from the declaration site.
def xa_ref_hy_heads(pred, tn):
    return xa_ref_fv_scan([cons(pred, None)], None, None, None, tn, 0)

# Free names of an expression: every function it calls and every value name it reads without binding it itself, a
# function passed by value (`(funcall even-p y)`, `(apply1 even-p y)`) included. A binding at the site the expression
# runs in captures any of them, not only a call head.
def xa_ref_free_refs(e, tn):
    return xa_ref_fv_scan([cons(e, None)], None, True, None, tn, 0)

# Alias-contributed predicate of a binder or return type over `to`: exactly the part `xa-ref-type-pred`,
# `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` expand from a refined alias declared elsewhere, namely a refined alias
# name, the refined alias base of an inline spec, the inner type of a nullable `(? T)`, that of every field type of an
# inline record (`xa-ref-alias-parts`), that of every element and key type of a container annotation, every element
# check of a container alias (`xa-ref-ctr-alias-part`), or (`ret`) the type heading a two-element `(T pred)` return
# with a predicate-shaped `pred` (`xa-ref-ret-pred-form-p`). A type parameter of `tpset` and any other compound type
# expand nothing; an inline predicate is written at its own use site and may mean that site's locals on purpose.
# Skipping records let `(r (record (:port Even)))` beside a parameter `even-p` waive `Even` on an odd port, and skipping
# containers let `(v (vec Even))` waive it on every element.
def xa_ref_alias_part(rawt, to, rtab, tn, tpset, ret):
    uw = xa_ref_unwrap_opt(rawt, 0)
    rt = xa_ref_recal_tgt(rawt, xa_ref_ratab(rtab, tn), tpset)
    if (tail(uw) > 0):
        return xa_ref_alias_part(head(uw), to, rtab, tn, tpset, None)
    elif ((not (rt is None)) and (xa_rec_type_p(rawt) is None)):
        return xa_ref_alias_parts_decl(xa_ref_rec_leaves([rt], None), to, rtab, tn, None, 0)
    elif (symbolp(rawt) and (not (rawt is None))):
        return al_or(
            xa_ref_alias_pred_tp(xa_ref_low(rawt), to, rtab, tpset),
            lambda: xa_ref_ctr_alias_part(rawt, to, rtab, tn, tpset)
        )
    elif (pairp(rawt) is None):
        return None
    elif al_truthy(xa_rec_type_p(rawt)):
        return xa_ref_alias_parts(xa_ref_rec_leaves([rawt], None), to, rtab, tn, tpset, None)
    elif (not (xa_ref_ctr_elems(rawt, tn) is None)):
        return xa_ref_alias_parts(xa_ref_ctr_elems(rawt, tn), xa_ref_el_var(), rtab, tn, tpset, None)
    elif (symbolp(head(rawt)) and
        (not (head(rawt) is None)) and
        al_equal(xa_ref_spec_kind(rawt, tn, tpset), 2)):
        return xa_ref_alias_pred_tp(xa_ref_low(head(rawt)), to, rtab, tpset)
    elif (al_truthy(ret) and
        al_truthy(xa_asm_proper_list_p(rawt)) and
        al_equal(xa_list_len(rawt), 2) and
        al_truthy(xa_ref_ret_pred_form_p(nth(1, rawt), tn, tpset))):
        return xa_ref_alias_part(head(rawt), to, rtab, tn, tpset, None)
    else:
        return None

# Alias-contributed predicates of a record alias's field types, read in its declaration's scope: an inline spec the
# declaration wrote contributes its own predicates too (the alias's use site did not write them), through nested
# records and container key and element types (bounded worklist).
def xa_ref_alias_parts_decl(ts, to, rtab, tn, acc, n):
    if ((ts is None) or (n > 512)):
        return acc
    else:
        u = head(xa_ref_unwrap_opt(head(ts), 0))
        els = (xa_ref_ctr_elems(u, tn) if pairp(u) else None)
        if (not (els is None)):
            return xa_ref_alias_parts_decl(xa_append_fast(els, tail(ts)), to, rtab, tn, acc, (n + 1))
        elif al_truthy(xa_rec_type_p(u)):
            return xa_ref_alias_parts_decl(xa_append_fast(xa_ref_rec_leaves([u], None), tail(ts)), to, rtab, tn, acc, (n + 1))
        else:
            own = (cons(sym("and"), tail(tail(u))) if al_equal(xa_ref_spec_kind(u, tn, None), 2) else None)
            return xa_ref_alias_parts_decl(tail(ts), to, rtab, tn, xa_ref_conj(xa_ref_conj(acc, own), xa_ref_alias_part(u, to, rtab, tn, None, None)), (n + 1))

# Record a record alias `rawt` (plain `Cfg` or applied `(Cfg i64)`) names in `ratab` (`xa-rec-refine-target`), or nil
# when its head is a generic type parameter of `tpset`, which shadows an alias of the same spelling.
def xa_ref_recal_tgt(rawt, ratab, tpset):
    h = (rawt if (symbolp(rawt) and (not (rawt is None))) else (head(rawt) if (pairp(rawt) and
        symbolp(head(rawt)) and
        (not (head(rawt) is None)) and
        (xa_rec_type_p(rawt) is None)) else None))
    if ((not (h is None)) and (not (xa_sb_has_p(xa_ref_low(h), tpset) is None))):
        return None
    else:
        return xa_rec_refine_target(rawt, ratab)

# The record alias table the desugaring passes along in the refined-alias table or the type-name set.
def xa_ref_ratab(rtab, tn):
    a = xa_sb_get_val(" ?recalias", rtab)
    if (a is None):
        return xa_sb_get_val(" ?recalias", tn)
    else:
        return a

# Alias-contributed predicate of a container alias name, every element and key check of its declared target, inline
# element specs included: the declaration is expanded at the use site (`xa-ref-ctr-alias-pred`). nil for a type
# parameter of `tpset` or any other name.
def xa_ref_ctr_alias_part(rawt, to, rtab, tn, tpset):
    if (not (xa_sb_has_p(xa_ref_low(rawt), tpset) is None)):
        return None
    else:
        return tail(xa_ref_ctr_alias_pred(rawt, to, rtab, tn, tpset, ("type " + xa_ref_low(rawt))))

# Conjoined `xa-ref-alias-part` of the field types of an inline record (`xa-ref-rec-leaves`) or of a container's key and
# element types (a nil key type contributes nothing).
def xa_ref_alias_parts(ts, to, rtab, tn, tpset, acc):
    if (ts is None):
        return acc
    else:
        return xa_ref_alias_parts(tail(ts), to, rtab, tn, tpset, xa_ref_conj(acc, xa_ref_alias_part(head(ts), to, rtab, tn, tpset, None)))

# Rejects an expansion site where a local binding shares the name of a function the alias predicate calls: the
# synthesized contract or always-on `lambda` guard would call that local instead (a `len` parameter or enclosing
# `let` turned `(> (len s) 0)` into a call of an integer, and a local `even-p` lambda waived the check outright).
def xa_ref_hy_chk(pred, locals, ctx, tn):
    if ((pred is None) or (locals is None)):
        return True
    else:
        hit = xa_vecn_roles_clash(xa_avl_keys_stk([xa_ref_hy_heads(pred, tn)], None), locals)
        if (hit is None):
            return True
        else:
            raise RuntimeError(("Type error: refinement predicate expanded in " + (ctx + (" calls " + (hit + ", which a local binding of the same name shadows there; rename that local")))))

# Hygiene of every refined-alias binder of a parameter or field list against the local set.
def xa_ref_hy_chk_binders(ps, locals, rtab, tn, tpset, ctx):
    if (pairp(ps) is None):
        return True
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        symbolp(head(head(ps))) and
        (not (head(head(ps)) is None))):
        return (
            xa_ref_hy_chk_binders(tail(ps), locals, rtab, tn, tpset, ctx)
            if al_truthy(xa_ref_hy_chk(xa_ref_alias_part(nth(1, head(ps)), head(head(ps)), rtab, tn, tpset, None), locals, ctx, tn))
            else None
        )
    else:
        return xa_ref_hy_chk_binders(tail(ps), locals, rtab, tn, tpset, ctx)

# Hygiene of a definition's refinements: parameter predicates against the parameter names its synthesized
# `requires` sees, the return predicate against those plus `result`, which its `ensures` binds (a helper named
# `result` was captured by the return value, waiving the check or trapping "Not callable" on valid data).
def xa_ref_hy_chk_def(ps, sig, rtab, tn, tpset, ctx):
    locals = xa_ref_fv_add_names(ps, None)
    return (
        (
            True
            if (nth(0, sig) is None)
            else xa_ref_hy_chk_ret(nth(1, sig), xa_avl_put("result", True, locals), rtab, tn, tpset, ctx)
        )
        if al_truthy(xa_ref_hy_chk_binders(ps, locals, rtab, tn, tpset, ctx))
        else None
    )

# Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
# multi-value `(values T0 T1 ...)` return (`xa-ref-rw-values-slots` checks slot `k` over `result` / `__xa_cr<k>`).
def xa_ref_hy_chk_ret(rawret, locals, rtab, tn, tpset, ctx):
    if al_truthy(xa_ref_values_ret_p(rawret)):
        return xa_ref_hy_chk_binders(xa_ref_slot_specs(tail(rawret), 0, None), locals, rtab, tn, tpset, ctx)
    else:
        return xa_ref_hy_chk(xa_ref_alias_part(rawret, sym("result"), rtab, tn, tpset, True), locals, ctx, tn)

# The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
def xa_ref_slot_specs(slots, idx, acc):
    if (pairp(slots) is None):
        return reverse(acc)
    else:
        return xa_ref_slot_specs(tail(slots), (idx + 1), cons(
            [(sym("result") if al_equal(idx, 0) else string_to_symbol(("__xa_cr" + str(idx)))), head(slots)],
            acc
        ))

# Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every
# field name, and the generated accessor's `ensures` binds `result`.
def xa_ref_hy_chk_fields(fs, rtab, tn, tpset, ctx):
    return xa_ref_hy_chk_binders(fs, xa_avl_put("result", True, xa_ref_fv_add_names(fs, None)), rtab, tn, tpset, ctx)

# Hygiene of every refined `lambda` of one top-level form, each checked against the binders that actually enclose
# it plus its own parameters: the locals its always-on guards run under. The form is in declaration position.
def xa_ref_hy_chk_form(f, rtab, tn):
    return xa_ref_hy_walk(xa_ref_hy_push_decl(f, cons(None, None), tn, None), rtab, tn)

# Explicit-stack walk of the code of a top-level form over `(node . (locals . tps))` items: `locals` are the value
# binders in scope at the node and `tps` the generic type parameters, so every `lambda` reached is checked under its
# own sets. Every node is an expression: only `xa-ref-hy-push-decl` reads a declaration head. Quoted data and vector
# literals are skipped and a `quasiquote` template contributes only its holes' code (`xa-ref-qq-code`): a `lambda`
# written as data in `` `(lambda ((x Even)) ...) `` was checked as code and falsely rejected beside a local `even-p`. A
# flat set of every binder anywhere in the form rejected a lambda for a `len` bound only in a sibling `let` or another
# `impl` method.
def xa_ref_hy_walk(stk, rtab, tn):
    if (stk is None):
        return True
    elif (pairp(head(head(stk))) is None):
        return xa_ref_hy_walk(tail(stk), rtab, tn)
    else:
        x = head(head(stk))
        hs = xa_ref_low2(head(x))
        env = tail(head(stk))
        if al_truthy(xa_str_in(hs, "quote", "__xa_vec_lit")):
            return xa_ref_hy_walk(tail(stk), rtab, tn)
        elif al_equal(hs, "quasiquote"):
            return xa_ref_hy_walk(xa_air_l_cw_tself_seq_all(xa_ref_qq_code(x), env, tail(stk)), rtab, tn)
        else:
            _l = xa_ref_hy_chk_node(x, hs, env, rtab, tn)
            return xa_ref_hy_walk(xa_ref_hy_push(x, hs, env, tn, tail(stk)), rtab, tn)

# The hygiene checks one walked node owes under its scope `env`: a refined `lambda`'s guards under its binders, and the
# contract assertion of each refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder under the binders in
# scope where `xa-ref-lam-fix` places it. A function parameter named `even-p` was called by an `Even` binder's check.
# Under generic type parameters each such binder's and `lambda`'s types take `xa-ref-tp-chk-node` first.
def xa_ref_hy_chk_node(x, hs, env, rtab, tn):
    _tp = (True if (tail(env) is None) else xa_ref_tp_chk_node(x, hs, tail(env), rtab, tn))
    if (al_equal(hs, "lambda") and al_truthy(xa_ref_lam_form_p(x))):
        return xa_ref_hy_chk_lam(x, xa_ref_fv_add_names(xa_nth_safe(1, x), head(env)), rtab, tn, tail(env))
    elif al_truthy(xa_str_in(hs, "let", "par-let")):
        return xa_ref_hy_chk_let_bnds(xa_nth_safe(1, x), hs, head(env), rtab, tn, tail(env))
    elif al_equal(hs, "let*"):
        return xa_ref_hy_chk_seq_bnds(xa_nth_safe(1, x), head(env), rtab, tn, tail(env))
    elif al_truthy(xa_str_in(hs, "if-some", "when-some")):
        bs = xa_nth_safe(1, x)
        if (pairp(bs) and pairp(head(bs))):
            return xa_ref_hy_chk_seq_bnds(bs, head(env), rtab, tn, tail(env))
        else:
            return True
    elif al_truthy(xa_str_in(hs, "bind", "mv-let")):
        return xa_ref_hy_chk_vars(xa_nth_safe(1, x), hs, xa_ref_fv_add_names(xa_nth_safe(1, x), head(env)), rtab, tn, tail(env))
    else:
        return True

# Rejects a typed binder or `lambda` signature whose refinement spec binds a name of the generic type parameters `tps`,
# with the arity diagnostic of the type application the compiler reads it as (`xa-ref-spec-kind`): a `lambda`'s
# parameter and return types (the head of a two-element `(T pred)` return) and each typed `let` / `let*` / `par-let`
# / `if-some` / `when-some` binder and `bind` / `mv-let` variable. alien-eval's declaration walk makes the same check
# (`xae-t12-sc-chk-node`), and inside a generic record alias's field spec nothing else did until a use expanded it.
def xa_ref_tp_chk_node(x, hs, tps, rtab, tn):
    if (al_equal(hs, "lambda") and al_truthy(xa_ref_lam_form_p(x))):
        sig = xa_split_defun_sig(tail(tail(x)))
        return (
            (
                True
                if (nth(0, sig) is None)
                else xa_ref_tp_chk_type(xa_ref_tp_ret_head(nth(1, sig), tn, tps), tps, rtab, tn)
            )
            if al_truthy(xa_ref_tp_chk_specs(xa_nth_safe(1, x), tps, rtab, tn))
            else None
        )
    elif al_truthy(xa_str_in(hs, "let", "let*", "par-let")):
        return xa_ref_tp_chk_bnds(xa_nth_safe(1, x), tps, rtab, tn)
    elif al_truthy(xa_str_in(hs, "if-some", "when-some")):
        bs = xa_nth_safe(1, x)
        if (pairp(bs) and pairp(head(bs))):
            return xa_ref_tp_chk_bnds(bs, tps, rtab, tn)
        else:
            return True
    elif al_truthy(xa_str_in(hs, "bind", "mv-let")):
        return xa_ref_tp_chk_specs(xa_nth_safe(1, x), tps, rtab, tn)
    else:
        return True

# The type a `lambda` return refines: the head of a two-element `(T pred)` return with a predicate-shaped `pred`, else
# the return itself.
def xa_ref_tp_ret_head(rawret, tn, tps):
    if (pairp(rawret) and
        al_truthy(xa_asm_proper_list_p(rawret)) and
        al_equal(xa_list_len(rawret), 2) and
        al_truthy(xa_ref_ret_pred_form_p(nth(1, rawret), tn, tps))):
        return head(rawret)
    else:
        return rawret

# `xa-ref-tp-chk-type` over the type of every `(name T ...)` entry of a parameter or variable list.
def xa_ref_tp_chk_specs(ps, tps, rtab, tn):
    if (pairp(ps) is None):
        return True
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        return (
            xa_ref_tp_chk_specs(tail(ps), tps, rtab, tn)
            if al_truthy(xa_ref_tp_chk_type(nth(1, head(ps)), tps, rtab, tn))
            else None
        )
    else:
        return xa_ref_tp_chk_specs(tail(ps), tps, rtab, tn)

# `xa-ref-tp-chk-type` over the type of every typed binding `((name T) init)` of a `let` binding list.
def xa_ref_tp_chk_bnds(bs, tps, rtab, tn):
    if (pairp(bs) is None):
        return True
    elif al_truthy(xa_ref_typed_bnd_p(head(bs))):
        return (
            xa_ref_tp_chk_bnds(tail(bs), tps, rtab, tn)
            if al_truthy(xa_ref_tp_chk_type(nth(1, head(head(bs))), tps, rtab, tn))
            else None
        )
    else:
        return xa_ref_tp_chk_bnds(tail(bs), tps, rtab, tn)

# Rejects a type annotation, read through `(? ...)` and the field types of an inline record, that spells a refinement
# spec `(Base b pred ...)` over a non-parameter base whose binder `b` is in `tps`: "Type error: Type [alias] <base>
# expects 0 type arguments, got <n>", as the type checks reject it in a generic definition.
def xa_ref_tp_chk_type(texpr, tps, rtab, tn):
    u = head(xa_ref_unwrap_opt(texpr, 0))
    if al_truthy(xa_rec_type_p(u)):
        return xa_ref_tp_chk_leaves(xa_ref_rec_leaves([u], None), tps, rtab, tn)
    elif (not (xa_ref_ctr_elems(u, tn) is None)):
        return xa_ref_tp_chk_leaves(xa_ref_ctr_elems(u, tn), tps, rtab, tn)
    elif (pairp(u) and
        al_truthy(xa_asm_proper_list_p(u)) and
        (xa_list_len(u) >= 3) and
        al_truthy(xa_ref_base_ok_p(head(u), tn)) and
        al_truthy(xa_ref_base_atomic_p(head(u), tn)) and
        (xa_sb_has_p(xa_ref_low2(head(u)), tps) is None) and
        al_truthy(xa_ref_preds_shape_p(tail(tail(u)))) and
        symbolp(nth(1, u)) and
        (not (nth(1, u) is None)) and
        (not (xa_sb_has_p(xa_ref_low(nth(1, u)), tps) is None))):
        b = xa_ref_low(head(u))
        raise RuntimeError(("Type error: Type " + ((
    "alias "
    if (al_truthy(xa_sb_has_p(b, rtab)) or
        al_truthy(xa_sb_has_p(b, xa_sb_get_val(" ?recalias", rtab))))
    else ""
) + (b + (" expects 0 type arguments, got " + str((xa_list_len(u) - 1)))))))
    else:
        return True

# `xa-ref-tp-chk-type` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
def xa_ref_tp_chk_leaves(ts, tps, rtab, tn):
    if (ts is None):
        return True
    else:
        return (
            xa_ref_tp_chk_leaves(tail(ts), tps, rtab, tn)
            if al_truthy(xa_ref_tp_chk_type(head(ts), tps, rtab, tn))
            else None
        )

# True for a typed binding `((name T) init)`, the shape whose refinement `xa-ref-rw-let-bnds` checks.
def xa_ref_typed_bnd_p(b):
    return (
        (
            (xa_ref_typed_var_p(head(b)) if al_equal(xa_list_len(b), 2) else None)
            if al_truthy(xa_asm_proper_list_p(b))
            else None
        )
        if pairp(b)
        else None
    )

# True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
def xa_ref_typed_var_p(v):
    return (
        (
            (al_equal(xa_list_len(v), 2) and (symbolp(head(v)) and al_bool((not (head(v) is None)))))
            if al_truthy(xa_asm_proper_list_p(v))
            else None
        )
        if pairp(v)
        else None
    )

# Hygiene of one typed binder `(name T)` of form `hs`: its alias-contributed predicate against `locals`.
def xa_ref_hy_chk_bnd(v, hs, locals, rtab, tn, tps):
    return xa_ref_hy_chk(xa_ref_alias_part(nth(1, v), head(v), rtab, tn, tps, None), locals, (hs + (" binder " + str(head(v)))), tn)

# Hygiene of a parallel `let` / `par-let`: each refined binding is checked inside its own initializer
# (`xa-ref-rw-let-bnds`), where the outer scope `locals` and the binder itself are bound and no sibling is.
def xa_ref_hy_chk_let_bnds(bs, hs, locals, rtab, tn, tps):
    if (pairp(bs) is None):
        return True
    elif al_truthy(xa_ref_typed_bnd_p(head(bs))):
        return (
            xa_ref_hy_chk_let_bnds(tail(bs), hs, locals, rtab, tn, tps)
            if al_truthy(xa_ref_hy_chk_bnd(head(head(bs)), hs, xa_avl_put(xa_ref_low(head(head(head(bs)))), True, locals), rtab, tn, tps))
            else None
        )
    else:
        return xa_ref_hy_chk_let_bnds(tail(bs), hs, locals, rtab, tn, tps)

# Hygiene of a `let*`: each refined binding is checked right after it binds (`xa-ref-fold-letstar`), under the outer
# scope, every earlier binder and itself.
def xa_ref_hy_chk_seq_bnds(bs, locals, rtab, tn, tps):
    if (pairp(bs) is None):
        return True
    else:
        nl = xa_ref_fv_add_names([head(bs)], locals)
        return (
            xa_ref_hy_chk_seq_bnds(tail(bs), nl, rtab, tn, tps)
            if al_truthy((
                True
                if (xa_ref_typed_bnd_p(head(bs)) is None)
                else xa_ref_hy_chk_bnd(head(head(bs)), "let*", nl, rtab, tn, tps)
            ))
            else None
        )

# Hygiene of a `bind` / `mv-let` variable list: every refined variable is checked at the head of the body
# (`xa-ref-rw-bind-vars`), where all of the variables are bound.
def xa_ref_hy_chk_vars(vs, hs, locals, rtab, tn, tps):
    if (pairp(vs) is None):
        return True
    elif al_truthy(xa_ref_typed_var_p(head(vs))):
        return (
            xa_ref_hy_chk_vars(tail(vs), hs, locals, rtab, tn, tps)
            if al_truthy(xa_ref_hy_chk_bnd(head(vs), hs, locals, rtab, tn, tps))
            else None
        )
    else:
        return xa_ref_hy_chk_vars(tail(vs), hs, locals, rtab, tn, tps)

# Checks one `lambda`'s refined-alias parameters and return against the binder set its guards run under.
def xa_ref_hy_chk_lam(x, locs, rtab, tn, tps):
    sig = xa_split_defun_sig(tail(tail(x)))
    return (
        (
            True
            if (nth(0, sig) is None)
            else xa_ref_hy_chk(xa_ref_alias_part(nth(1, sig), sym("__xa_lrr"), rtab, tn, tps, True), locs, "lambda", tn)
        )
        if al_truthy(xa_ref_hy_chk_binders(xa_nth_safe(1, x), locs, rtab, tn, tps, "lambda"))
        else None
    )

# Type-parameter names a definition, `trait`, parameterized `impl`, or generic `struct` / `defstruct` / `data` form
# opens for everything inside it, added to the enclosing set `tps`: `(def (id E) ...)`, `(trait (C a) ...)`, `(impl ((a
# Ord)) (Ord (list a)) ...)` and `(struct (Box E) ...)` bind their parameters as types, so a refined alias sharing
# one's spelling is not what that name means there (a field invariant's `(lambda ((y E)) -> E y)` got the alias guard
# `(even-p y)`, a type error under `--check-contracts`, and a hygiene rejection beside a field named `even-p`). Only a
# form in declaration position is such a declaration (`xa-ref-lam-decl`, `xa-ref-hy-push-decl`): `(data (+ 0 Even)
# ...)` in an expression calls a local `data`, and reading `(+ 0 Even)` as its header made `Even` a type parameter of
# the call's arguments, erasing every `Even` guard there.
def xa_ref_scope_tps(x, tps):
    hs = xa_ref_low2(head(x))
    if ((al_truthy(xa_ref_def_head_p(hs)) or
            al_truthy(xa_str_in(hs, "trait", "struct", "defstruct", "data"))) and
        pairp(tail(x)) and
        pairp(nth(1, x))):
        return xa_ref_tp_names(tail(nth(1, x)), tps)
    elif (al_equal(hs, "impl") and al_truthy(xa_tr_pimpl_form_p(x))):
        return xa_ref_tp_names(nth(1, x), tps)
    else:
        return tps

# Adds the lowercased name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`.
def xa_ref_tp_names(ps, tps):
    if (pairp(ps) is None):
        return tps
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        return xa_ref_tp_names(tail(ps), xa_avl_put(xa_ref_low(head(ps)), True, tps))
    elif (pairp(head(ps)) and symbolp(head(head(ps))) and (not (head(head(ps)) is None))):
        return xa_ref_tp_names(tail(ps), xa_avl_put(xa_ref_low(head(head(ps))), True, tps))
    else:
        return xa_ref_tp_names(tail(ps), tps)

# The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
def xa_ref_hy_env_add(bs, env):
    return cons(xa_ref_fv_add_names(bs, head(env)), tail(env))

# The walker scope `env` with the one lowercase name `s` added to its value binders.
def xa_ref_hy_env_put(s, env):
    return cons(xa_avl_put(s, True, head(env)), tail(env))

# Pushes the sub-forms of one expression node with the scope each sees: `let` / `par-let` initializers outside and the
# body inside the binders, `let*` initializers under the binders before them, each typed binder's inline spec under the
# binders its check sees (`xa-ref-hy-push-bnd-specs`), `lambda` parts under the binders its lowering wraps them in
# (`xa-ref-hy-push-lam`), `bind` and `mv-let` bodies and variable specs under their variables, `match` / `recv-match`
# guards and bodies under their pattern variables, `case` bodies (never its datum keys) and every other sub-form under
# the node's own scope. A definition, `trait`, `struct` or `data` head here is a call of a local of that name, whose
# arguments are code: reading it as a declaration dropped `(data (funcall (lambda ((a Even)) -> i64 a) y))`'s argument.
def xa_ref_hy_push(x, hs, env, tn, stk):
    if al_truthy(xa_str_in(hs, "let", "par-let")):
        return xa_ref_hy_push_bnd_specs(xa_nth_safe(1, x), env, None, tn, xa_ref_hy_push_inits(xa_nth_safe(1, x), env, xa_air_l_cw_tself_seq_all(xa_ref_tail(2, x), xa_ref_hy_env_add(xa_nth_safe(1, x), env), stk)))
    elif al_equal(hs, "let*"):
        return xa_ref_hy_push_bnd_specs(xa_nth_safe(1, x), env, True, tn, xa_ref_hy_push_seq(xa_nth_safe(1, x), env, xa_ref_tail(2, x), stk))
    elif al_truthy(xa_str_in(hs, "if-some", "when-some")):
        bs0 = xa_nth_safe(1, x)
        sbs = ([bs0] if (pairp(bs0) and symbolp(head(bs0))) else bs0)
        rest = xa_ref_tail(2, x)
        then_es = (([head(rest)] if pairp(rest) else None) if al_equal(hs, "if-some") else rest)
        else_es = (tail(rest) if (al_equal(hs, "if-some") and pairp(rest)) else None)
        return xa_ref_hy_push_bnd_specs(sbs, env, True, tn, xa_ref_hy_push_seq(sbs, env, then_es, xa_air_l_cw_tself_seq_all(else_es, env, stk)))
    elif al_equal(hs, "lambda"):
        return xa_ref_hy_push_lam(x, env, tn, stk)
    elif al_truthy(xa_str_in(hs, "bind", "mv-let")):
        benv = xa_ref_hy_env_add(xa_nth_safe(1, x), env)
        return xa_ref_hy_push_var_specs(xa_nth_safe(1, x), benv, tn, cons(cons(xa_nth_safe(2, x), env), xa_air_l_cw_tself_seq_all(xa_ref_tail(3, x), benv, stk)))
    elif al_truthy(xa_str_in(hs, "if-match", "when-match")):
        pat = xa_nth_safe(1, x)
        scrut = xa_nth_safe(2, x)
        rest = xa_ref_tail(3, x)
        penv = cons(xa_ref_clause_binds(pat, tn, head(env)), tail(env))
        then_es = (([head(rest)] if pairp(rest) else None) if al_equal(hs, "if-match") else rest)
        else_es = (tail(rest) if (al_equal(hs, "if-match") and pairp(rest)) else None)
        return xa_ref_hy_push_pat_code(pat, env, tn, cons(
            cons(scrut, env),
            xa_air_l_cw_tself_seq_all(then_es, penv, xa_air_l_cw_tself_seq_all(else_es, env, stk))
        ))
    elif al_equal(hs, "match"):
        return cons(cons(xa_nth_safe(1, x), env), xa_ref_hy_push_cls(xa_ref_tail(2, x), env, tn, stk))
    elif al_equal(hs, "recv-match"):
        return xa_ref_hy_push_cls(tail(x), env, tn, stk)
    elif al_equal(hs, "case"):
        return cons(cons(xa_nth_safe(1, x), env), xa_ref_hy_push_inits(xa_ref_tail(2, x), env, stk))
    else:
        return xa_air_l_cw_tself_seq_all(x, env, stk)

# Pushes the code of one form in declaration position, a top-level form or a member of a top-level `impl` / `trait`
# body, under the scopes its lowering gives it: a definition's parts (`xa-ref-hy-push-def`), a `trait`'s members under
# the scopes their carried contracts see (`xa-ref-hy-push-trait`), an `impl`'s members as declarations in turn, a
# macro's body under its parameters and `struct` / `data` field specs under every field name and `result`, each under
# the type parameters its header opens (`xa-ref-scope-tps`). Any other form is an expression node.
def xa_ref_hy_push_decl(f, env, tn, stk):
    hs = (xa_ref_low2(head(f)) if pairp(f) else "")
    if (al_or(
        xa_ref_def_head_p(hs),
        lambda: xa_str_in(hs, "trait", "impl", "defmacro", "struct", "defstruct", "data")
    ) is None):
        return cons(cons(f, env), stk)
    else:
        denv = cons(head(env), xa_ref_scope_tps(f, tail(env)))
        if al_truthy(xa_ref_def_head_p(hs)):
            return xa_ref_hy_push_def(f, denv, tn, stk)
        elif al_equal(hs, "trait"):
            return xa_ref_hy_push_trait(xa_ref_tail(2, f), denv, tn, stk)
        elif al_equal(hs, "impl"):
            return xa_ref_hy_push_decls(tail(f), denv, tn, stk)
        elif al_equal(hs, "defmacro"):
            return xa_air_l_cw_tself_seq_all(tail(f), xa_ref_hy_env_add(xa_nth_safe(2, f), denv), stk)
        elif al_equal(hs, "data"):
            return xa_ref_hy_push_vars(xa_ref_tail(2, f), denv, tn, stk)
        else:
            return xa_ref_hy_push_fields(xa_ref_tail(2, f), denv, tn, stk)

# `xa-ref-hy-push-decl` over every element of an `impl` body after its head; an atom tail holds no form.
def xa_ref_hy_push_decls(ms, env, tn, stk):
    if pairp(ms):
        return xa_ref_hy_push_decls(tail(ms), env, tn, xa_ref_hy_push_decl(head(ms), env, tn, stk))
    else:
        return stk

# Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
# `let*` (`seq` t) binding list under the scope its contract assertion sees (`xa-ref-rw-let-bnds`,
# `xa-ref-fold-letstar`): the outer scope and the binder itself, plus every earlier binder of a `let*`. Left out, a
# nested `(let (((w Even) q)) w)` in such a spec escaped the hygiene check, and its `even-p` call reached a local
# `even-p`.
def xa_ref_hy_push_bnd_specs(bs, env, seq, tn, stk):
    if (pairp(bs) is None):
        return stk
    else:
        benv = xa_ref_hy_env_add([head(bs)], env)
        return xa_ref_hy_push_bnd_specs(tail(bs), (benv if al_truthy(seq) else env), seq, tn, (
            xa_ref_hy_push_spec(nth(1, head(head(bs))), benv, tn, stk)
            if al_truthy(xa_ref_typed_bnd_p(head(bs)))
            else stk
        ))

# Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
# every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
def xa_ref_hy_push_var_specs(vs, env, tn, stk):
    if (pairp(vs) is None):
        return stk
    elif al_truthy(xa_ref_typed_var_p(head(vs))):
        return xa_ref_hy_push_var_specs(tail(vs), env, tn, xa_ref_hy_push_spec(nth(1, head(vs)), env, tn, stk))
    else:
        return xa_ref_hy_push_var_specs(tail(vs), env, tn, stk)

# Pushes a `lambda`'s code under the scopes its lowering gives it: inline parameter refinements and the body under its
# parameters, its return refinement under the parameters plus what the always-on return guard binds. Pushing the
# whole lambda under its parameters alone let a spec binder `len` or a `result` the guard binds capture a nested
# refined lambda's alias call in every build.
def xa_ref_hy_push_lam(x, env, tn, stk):
    penv = xa_ref_hy_env_add(xa_nth_safe(1, x), env)
    sig = xa_split_defun_sig(xa_ref_tail(2, x))
    s1 = xa_ref_hy_push_specs(xa_nth_safe(1, x), penv, tn, stk)
    s2 = (
        xa_ref_hy_push_ret(nth(1, sig), xa_ref_hy_env_put("__xa_lrr", penv), tn, True, s1)
        if al_truthy(nth(0, sig))
        else s1
    )
    return xa_air_l_cw_tself_seq_all(nth(4, sig), penv, s2)

# Pushes a definition's code under the scopes its contract lowering gives it: inline parameter refinements, `requires`
# and `decreases` clauses and the body under the parameters, its `->` return refinement and every leading `ensures`
# clause under the parameters plus `result`, the return value both are checked against.
def xa_ref_hy_push_def(x, env, tn, stk):
    penv = xa_ref_hy_env_add(xa_nth_safe(2, x), env)
    sig = xa_split_defun_sig(xa_ref_tail(3, x))
    s1 = xa_ref_hy_push_specs(xa_nth_safe(2, x), penv, tn, stk)
    s2 = (xa_ref_hy_push_ret(nth(1, sig), penv, tn, None, s1) if al_truthy(nth(0, sig)) else s1)
    return xa_ref_hy_push_body(nth(4, sig), penv, s2)

# Pushes a definition body: each leading contract clause (never the last form, as `xa-split-defun-contracts` peels
# them) under `env`, an `ensures` one under `env` plus `result`, then the remaining forms under `env`.
def xa_ref_hy_push_body(body, env, stk):
    if (pairp(body) and
        pairp(tail(body)) and
        pairp(head(body)) and
        symbolp(head(head(body))) and
        al_truthy(xa_str_in(xa_ref_low2(head(head(body))), "requires", "ensures", "decreases"))):
        return xa_ref_hy_push_body(tail(body), env, xa_air_l_cw_tself_seq_all(
            tail(head(body)),
            (
                xa_ref_hy_env_put("result", env)
                if al_equal(xa_ref_low2(head(head(body))), "ensures")
                else env
            ),
            stk
        ))
    else:
        return xa_air_l_cw_tself_seq_all(body, env, stk)

# True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
# a parameter list and the return arrow, the shape `xa-tr-parse-method` accepts.
def xa_ref_req_method_p(m):
    return (
        pairp(m) and
        (
            symbolp(head(m)) and
            (
                al_bool((not (head(m) is None))) and
                (
                    al_bool((xa_ref_def_head_p(xa_ref_low(head(m))) is None)) and
                    (
                        pairp(tail(m)) and
                        (
                            (al_bool((nth(1, m) is None)) or pairp(nth(1, m))) and
                            (
                                pairp(tail(tail(m))) and
                                (al_equal(xa_ref_low2(nth(2, m)), "->") and pairp(tail(tail(tail(m)))))
                            )
                        )
                    )
                )
            )
        )
    )

# Parts of a required trait method `(m ps -> R [!cap] contract ...)` as `(R has-cap cap contracts)`, split as
# `xa-tr-parse-method` splits them: a bodyless method may end right after its return type or capability clause, which
# `xa-split-defun-sig` would take for a missing return type or a body.
def xa_ref_sig_parts(m):
    tl = xa_ref_tail(4, m)
    if (pairp(tl) and al_truthy(xa_tr_cap_spec_p(head(tl)))):
        return [nth(3, m), True, head(tl), tail(tl)]
    else:
        return [nth(3, m), None, None, tl]

# Pushes the members of a `trait` body after its header and any `:super <spec>` clause: a default `(def m ...)` as a
# declaration of its own (`xa-ref-hy-push-decl`), a required method's code under the scopes its carried contracts see
# (`xa-ref-hy-push-sig`). Walking a required method as plain code left its parameters and `result` out of scope, so a
# `(requires ...)` whose refined lambda's guard calls `len` passed a trait parameter `len` by, which the impl's carried
# copy then called.
def xa_ref_hy_push_trait(ms, env, tn, stk):
    if (pairp(ms) is None):
        return stk
    elif al_equal(xa_ref_low2(head(ms)), ":super"):
        return xa_ref_hy_push_trait(xa_ref_tail(2, ms), env, tn, stk)
    elif al_truthy(xa_ref_req_method_p(head(ms))):
        return xa_ref_hy_push_trait(tail(ms), env, tn, xa_ref_hy_push_sig(head(ms), env, tn, stk))
    else:
        return xa_ref_hy_push_trait(tail(ms), env, tn, xa_ref_hy_push_decl(head(ms), env, tn, stk))

# Pushes a required trait method's code under the scopes of the impls it is carried onto: inline parameter refinements,
# `requires` and `decreases` clauses under its parameters, its `->` return refinement and every `ensures` clause under
# the parameters plus `result`. A required method has no body: every form after its return type and capability clause
# is a contract clause.
def xa_ref_hy_push_sig(m, env, tn, stk):
    penv = xa_ref_hy_env_add(nth(1, m), env)
    sp = xa_ref_sig_parts(m)
    s1 = xa_ref_hy_push_specs(nth(1, m), penv, tn, stk)
    return xa_ref_hy_push_ctrs(nth(3, sp), penv, xa_ref_hy_push_ret(nth(0, sp), penv, tn, None, s1))

# Pushes the contract clauses of a required trait method: an `ensures` clause's predicates under `env` plus `result`, a
# `requires` or `decreases` clause's under `env`, and any other form as one node under `env`.
def xa_ref_hy_push_ctrs(cs, env, stk):
    if (pairp(cs) is None):
        return stk
    elif (pairp(head(cs)) and al_equal(xa_ref_low2(head(head(cs))), "ensures")):
        return xa_ref_hy_push_ctrs(tail(cs), env, xa_air_l_cw_tself_seq_all(tail(head(cs)), xa_ref_hy_env_put("result", env), stk))
    elif (pairp(head(cs)) and al_truthy(xa_str_in(xa_ref_low2(head(head(cs))), "requires", "decreases"))):
        return xa_ref_hy_push_ctrs(tail(cs), env, xa_air_l_cw_tself_seq_all(tail(head(cs)), env, stk))
    else:
        return xa_ref_hy_push_ctrs(tail(cs), env, cons(cons(head(cs), env), stk))

# Pushes the code of a `->` return annotation: each slot spec of a definition's multi-value `(values T0 T1 ...)` return
# and an inline spec's predicates read through any nullable `(? ...)` wrapper, an inline record's, record alias's,
# container's or container alias's element specs (`xa-ref-hy-push-spec`), under `env` plus `result`, which the
# synthesized `ensures` binds (`lam` nil), or under `env` alone for a lambda, whose guard binds `__xa_lrr`; and both
# halves of a two-element `(T pred)` return: `pred` under `env` plus `result` and the spec of `T`, which
# `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin. A lambda's `-> (? (i64 q pred))` return was read as a `(T pred)`
# return, walking its spec as code without its binder, and a one-field `(record (:k T))` was too; a `(map K V)`,
# `(? (vec E))` or `(vec E N)` return, a `values` slot and the `T` of `-> ((i64 q ...) (> result 0))` were never walked,
# so a refined `let` nested there called a parameter `even-p` in every build.
def xa_ref_hy_push_ret(rawret, env, tn, lam, stk):
    uw = xa_ref_unwrap_opt(rawret, 0)
    renv = (env if al_truthy(lam) else xa_ref_hy_env_put("result", env))
    if ((lam is None) and al_truthy(xa_ref_values_ret_p(rawret))):
        return xa_ref_hy_push_leaves(tail(rawret), renv, tn, stk)
    elif (al_equal(xa_ref_spec_kind(head(uw), tn, tail(env)), 2) or
        al_truthy(xa_rec_type_p(head(uw))) or
        (not (xa_ref_recal_name(head(uw), env, tn) is None)) or
        (not (xa_ref_ctral_name(head(uw), env, tn) is None)) or
        (not (xa_ref_ctr_elems(head(uw), tn) is None))):
        return xa_ref_hy_push_spec(head(uw), renv, tn, stk)
    elif (al_equal(tail(uw), 0) and
        pairp(rawret) and
        al_truthy(xa_asm_proper_list_p(rawret)) and
        al_equal(xa_list_len(rawret), 2)):
        return cons(
            cons(nth(1, rawret), xa_ref_hy_env_put("result", env)),
            xa_ref_hy_push_spec(head(rawret), renv, tn, stk)
        )
    else:
        return stk

# Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper
# as the desugaring reads it, under `env` plus its binder `b`, the `let` the desugaring wraps them in, and those of
# every field spec of an inline record under `env` (`xa-ref-rec-leaves`), where its record check runs, of the record
# a record alias names or the container a container alias names (`xa-ref-hy-push-recal`), or of every element and key
# spec of a container (`xa-ref-ctr-elems`); any other type annotation holds no code and pushes nothing. Stopping at
# `(? ...)` left a lambda parameter `(a (? (i64 q pred)))`'s predicate, and every refined lambda inside it, out of the
# check; stopping at a record left a nested `(let (((a Even) p)) ...)` in a typed `let` binder's `(record (:port (i64 p
# ...)))` free to call a local `even-p`, and stopping at a container alias did the same for its element specs.
def xa_ref_hy_push_spec(texpr, env, tn, stk):
    u = head(xa_ref_unwrap_opt(texpr, 0))
    if al_equal(xa_ref_spec_kind(u, tn, tail(env)), 2):
        return xa_air_l_cw_tself_seq_all(tail(tail(u)), xa_ref_hy_env_put(xa_ref_low(nth(1, u)), env), stk)
    elif al_truthy(xa_rec_type_p(u)):
        return xa_ref_hy_push_leaves(xa_ref_rec_leaves([u], None), env, tn, stk)
    elif ((not (xa_ref_recal_name(u, env, tn) is None)) or (not (xa_ref_ctral_name(u, env, tn) is None))):
        return xa_ref_hy_push_recal([u], None, env, tn, stk, 0)
    elif (not (xa_ref_ctr_elems(u, tn) is None)):
        return xa_ref_hy_push_leaves(xa_ref_ctr_elems(u, tn), env, tn, stk)
    else:
        return stk

# Lowercased name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)`, in the record alias table the
# desugaring passes along in `tn` (`xa-rec-refine-target`), or nil; a type parameter of the scope names no alias.
def xa_ref_recal_name(u, env, tn):
    ratab = xa_sb_get_val(" ?recalias", tn)
    h = (u if (symbolp(u) and (not (u is None))) else (head(u) if (pairp(u) and
        al_truthy(xa_asm_proper_list_p(u)) and
        symbolp(head(u)) and
        (not (head(u) is None)) and
        (xa_rec_type_p(u) is None)) else None))
    if ((h is None) or
        (ratab is None) or
        (not (xa_sb_has_p(xa_ref_low(h), tail(env)) is None)) or
        (xa_rec_refine_target(u, ratab) is None)):
        return None
    else:
        return xa_ref_low(h)

# Lowercased name of the container alias `u` names (`(type Vs (vec ...))`, chained or nullable, a key of the container
# alias table the desugaring passes along in `tn`), or nil; a type parameter of the scope names no alias.
def xa_ref_ctral_name(u, env, tn):
    ctab = xa_sb_get_val(" ?ctralias", tn)
    if ((ctab is None) or
        (symbolp(u) is None) or
        (u is None) or
        (not (xa_sb_has_p(xa_ref_low(u), tail(env)) is None)) or
        (xa_sb_get_val(xa_ref_low(u), ctab) is None)):
        return None
    else:
        return xa_ref_low(u)

# Pushes the spec code of the record a record alias names or the container a container alias names, as
# `xa-ref-hy-push-spec` pushes an inline record's or container's: a binder typed with the alias has those specs checked
# at its own site, so each refined `let`, `bind` or `lambda` in them takes the hygiene and type-parameter checks there
# (`(let (((a Even) p)) ...)` in an alias's field spec called a parameter `even-p` of the definition whose binder the
# alias typed, in alien-eval). Nested inline records and container key and element types are read in turn
# (`xa-ref-type-kids`), so a spec inside `(:v (vec (i64 p ...)))` is walked too, and a record or container alias found
# there is expanded, each once (`seen`, at most 512 steps).
def xa_ref_hy_push_recal(todo, seen, env, tn, stk, n):
    if ((todo is None) or (n > 512)):
        return stk
    else:
        u = head(xa_ref_unwrap_opt(head(todo), 0))
        nm = xa_ref_recal_name(u, env, tn)
        cn = (xa_ref_ctral_name(u, env, tn) if (nm is None) else None)
        al = (cn if (nm is None) else nm)
        if ((not (nm is None)) and (xa_sb_has_p(nm, seen) is None)):
            return xa_ref_hy_push_recal(xa_append_fast(
                xa_ref_rec_leaves([xa_rec_refine_target(u, xa_sb_get_val(" ?recalias", tn))], None),
                tail(todo)
            ), xa_avl_put(nm, True, seen), env, tn, stk, (n + 1))
        elif ((not (cn is None)) and (xa_sb_has_p(cn, seen) is None)):
            return xa_ref_hy_push_recal(cons(xa_sb_get_val(cn, xa_sb_get_val(" ?ctralias", tn)), tail(todo)), xa_avl_put(cn, True, seen), env, tn, stk, (n + 1))
        elif (not (al is None)):
            return xa_ref_hy_push_recal(tail(todo), seen, env, tn, stk, (n + 1))
        elif al_equal(xa_ref_spec_kind(u, tn, tail(env)), 2):
            return xa_ref_hy_push_recal(tail(todo), seen, env, tn, xa_air_l_cw_tself_seq_all(tail(tail(u)), xa_ref_hy_env_put(xa_ref_low(nth(1, u)), env), stk), (n + 1))
        else:
            return xa_ref_hy_push_recal(xa_append_fast(xa_ref_type_kids(u, tn), tail(todo)), seen, env, tn, stk, (n + 1))

# `xa-ref-hy-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
def xa_ref_hy_push_leaves(ts, env, tn, stk):
    if (ts is None):
        return stk
    else:
        return xa_ref_hy_push_leaves(tail(ts), env, tn, xa_ref_hy_push_spec(head(ts), env, tn, stk))

# Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec
# predicates (`xa-ref-hy-push-spec`) and each `(x T pred)` predicate slot.
def xa_ref_hy_push_specs(ps, env, tn, stk):
    if (pairp(ps) is None):
        return stk
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        return xa_ref_hy_push_specs(tail(ps), env, tn, xa_air_l_cw_tself_seq_all(
            tail(tail(head(ps))),
            env,
            xa_ref_hy_push_spec(nth(1, head(ps)), env, tn, stk)
        ))
    else:
        return xa_ref_hy_push_specs(tail(ps), env, tn, stk)

# Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field
# name (the constructor's parameters) and `result` (the accessor's `ensures`), on top of `env`.
def xa_ref_hy_push_fields(fs, env, tn, stk):
    return xa_ref_hy_push_specs(fs, xa_ref_hy_env_put("result", xa_ref_hy_env_add(fs, env)), tn, stk)

# Pushes the field specs of every `data` variant, each variant under its own field names (`xa-ref-hy-push-fields`).
def xa_ref_hy_push_vars(vs, env, tn, stk):
    if (pairp(vs) is None):
        return stk
    elif pairp(head(vs)):
        return xa_ref_hy_push_vars(tail(vs), env, tn, xa_ref_hy_push_fields(tail(head(vs)), env, tn, stk))
    else:
        return xa_ref_hy_push_vars(tail(vs), env, tn, stk)

# The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
def xa_ref_tail(k, x):
    if al_equal(k, 0):
        return x
    elif pairp(x):
        return xa_ref_tail((k - 1), tail(x))
    else:
        return None

# Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
def xa_ref_hy_push_inits(bs, env, stk):
    if (pairp(bs) is None):
        return stk
    elif pairp(head(bs)):
        return xa_ref_hy_push_inits(tail(bs), env, xa_air_l_cw_tself_seq_all(tail(head(bs)), env, stk))
    else:
        return xa_ref_hy_push_inits(tail(bs), env, stk)

# Pushes each `let*` initializer under the binders before it, then the body under all of them.
def xa_ref_hy_push_seq(bs, env, body, stk):
    if (pairp(bs) is None):
        return xa_air_l_cw_tself_seq_all(body, env, stk)
    else:
        return xa_ref_hy_push_seq(tail(bs), xa_ref_hy_env_add([head(bs)], env), body, (xa_air_l_cw_tself_seq_all(tail(head(bs)), env, stk) if pairp(head(bs)) else stk))

# Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer hygiene scope `env`.
def xa_ref_hy_push_pat_slots(slots, env, tn, stk):
    if (slots is None):
        return stk
    else:
        s = head(slots)
        return xa_ref_hy_push_pat_slots(tail(slots), env, tn, (cons(cons(nth(1, s), env), stk) if al_equal(head(s), "D") else (xa_ref_hy_push_spec(nth(1, s), env, tn, stk) if al_equal(head(s), "T") else stk)))

# Pushes record default expressions and inline type-pattern specs of `pat` under outer hygiene scope `env`.
def xa_ref_hy_push_pat_code(pat, env, tn, stk):
    if (xa_mpat_pslots_p(pat) is None):
        return stk
    else:
        return xa_ref_hy_push_pat_slots(xa_mpat_pslots(pat), env, tn, stk)

# Pushes `match` / `recv-match` clauses: pattern default/spec code under `env`, guard and body under the variables
# the pattern binds, and an `(:after ms)` timeout clause under the outer scope.
def xa_ref_hy_push_cls(cls, env, tn, stk):
    if (pairp(cls) is None):
        return stk
    elif (pairp(head(cls)) is None):
        return xa_ref_hy_push_cls(tail(cls), env, tn, stk)
    elif al_truthy(xa_ref_recv_after_p(head(head(cls)))):
        return xa_ref_hy_push_cls(tail(cls), env, tn, xa_air_l_cw_tself_seq_all(head(cls), env, stk))
    else:
        return xa_ref_hy_push_cls(tail(cls), env, tn, xa_ref_hy_push_pat_code(head(head(cls)), env, tn, xa_air_l_cw_tself_seq_all(
            tail(head(cls)),
            cons(xa_ref_clause_binds(head(head(cls)), tn, head(env)), tail(env)),
            stk
        )))

# Peels outer nullable `(? ...)` wrappers off `rawt`, returning `(inner . depth)` tail-recursively.
def xa_ref_unwrap_opt(rawt, depth):
    if (pairp(rawt) and
        al_truthy(xa_asm_proper_list_p(rawt)) and
        al_equal(xa_list_len(rawt), 2) and
        symbolp(head(rawt)) and
        al_equal(xa_ref_low(head(rawt)), "?")):
        return xa_ref_unwrap_opt(nth(1, rawt), (depth + 1))
    else:
        return cons(rawt, depth)

# Re-applies `depth` nullable `(? ...)` type wrappers around `base` tail-recursively.
def xa_ref_rewrap_opt(base, depth):
    if (depth <= 0):
        return base
    else:
        return xa_ref_rewrap_opt([sym("?"), base], (depth - 1))

# Splits a non-nullable type annotation into `(base-type . predicate-for-target)`, handling a refined alias
# name, an inline refinement spec, an inline spec stacked on a refined alias, and a container annotation or
# container alias whose element types are refined (`xa-ref-ctr-type-pred`, `xa-ref-ctr-alias-pred`); nil when
# unrefined. A name in the scope's generic type parameters `tpset` is that parameter, never a refined or container
# alias of the same spelling.
def xa_ref_type_pred_base(rawt, to, rtab, tnames, tpset, ctx):
    if (not (xa_ref_recal_tgt(rawt, xa_sb_get_val(" ?recalias", rtab), tpset) is None)):
        return xa_rec_refine_pred(rawt, to, rtab, tnames, tpset, ctx, xa_sb_get_val(" ?recalias", rtab))
    elif (symbolp(rawt) and (not (rawt is None))):
        p = xa_ref_alias_pred_tp(xa_ref_low(rawt), to, rtab, tpset)
        if (not (p is None)):
            return cons(rawt, p)
        elif (not (xa_sb_has_p(xa_ref_low(rawt), tpset) is None)):
            return None
        else:
            return xa_ref_ctr_alias_pred(rawt, to, rtab, tnames, tpset, ctx)
    elif (not (xa_ref_ctr_parts(rawt, tnames) is None)):
        return xa_ref_ctr_type_pred(rawt, to, rtab, tnames, tpset, ctx)
    else:
        kind = xa_ref_spec_kind(rawt, tnames, tpset)
        _chk = xa_ref_chk_spec(kind, rawt, ctx)
        if (not al_equal(kind, 2)):
            return None
        else:
            base = head(rawt)
            inner = xa_ref_bind_pred(xa_vecn_conj_list(tail(tail(rawt))), nth(1, rawt), to)
            outer = (xa_ref_alias_pred_tp(xa_ref_low(base), to, rtab, tpset) if symbolp(base) else None)
            return cons(base, xa_ref_conj(outer, inner))

# Splits a type annotation into `(base-type . predicate-for-target)`, including nullable `(? T)` wrappers
# whose predicate is guarded by `(if (null to) t <pred>)`; nil when unrefined.
def xa_ref_type_pred(rawt, to, rtab, tnames, tpset, ctx):
    uw = xa_ref_unwrap_opt(rawt, 0)
    r = xa_ref_type_pred_base(head(uw), to, rtab, tnames, tpset, ctx)
    if (r is None):
        return None
    elif (tail(uw) > 0):
        return cons(xa_ref_rewrap_opt(head(r), tail(uw)), [sym("if"), [sym("null"), to], True, tail(r)])
    else:
        return r

# Rewrites one `(x T)` / `(x T pred)` binder spec so a refined type contributes its predicate to the inline
# refinement slot; every other shape is kept verbatim for the existing parameter validation.
def xa_ref_rw_binder(p, rtab, tnames, tpset, ctx):
    if ((pairp(p) is None) or
        (xa_asm_proper_list_p(p) is None) or
        (symbolp(head(p)) is None) or
        (pairp(tail(p)) is None) or
        (xa_list_len(p) > 3) or
        al_truthy(xa_nt_ntu_p(nth(1, p))) or
        al_truthy(xa_nt_ntb_p(nth(1, p)))):
        return p
    else:
        nm = head(p)
        old = (nth(2, p) if pairp(tail(tail(p))) else None)
        ntb = xa_nt_marker_p(nth(1, p))
        r = xa_ref_type_pred((nth(1, nth(1, p)) if al_truthy(ntb) else nth(1, p)), nm, rtab, tnames, tpset, ctx)
        if (r is None):
            return p
        elif al_truthy(ntb):
            return [nm, [sym("__xa_ntbase"), head(r)], xa_ref_conj(tail(r), old)]
        else:
            return [nm, head(r), xa_ref_conj(tail(r), old)]

# Rewrites every parameter or field spec of a list, keeping an improper tail or `&rest` marker verbatim.
def xa_ref_rw_binders(ps, rtab, tnames, tpset, ctx, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) is None):
        return xa_rev_prepend(acc, ps)
    else:
        return xa_ref_rw_binders(tail(ps), rtab, tnames, tpset, ctx, cons(xa_ref_rw_binder(head(ps), rtab, tnames, tpset, ctx), acc))

# Rewrites a `->` return annotation so a refined return type (including nullable `(? Port)` and a container alias)
# becomes the `(T pred)` refinement the contract lowering already turns into an `ensures` over `result`; a generic
# type parameter of `tpset` stays as written. A two-element `(T p0)` over a refined `T` conjoins `T`'s predicate only
# when `p0` can be a predicate (`xa-ref-ret-pred-form-p`).
def xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx):
    if (al_truthy(xa_nt_ntu_p(rawret)) or al_truthy(xa_nt_ntb_p(rawret))):
        return rawret
    elif (symbolp(rawret) and (not (rawret is None))):
        p = al_or(
            xa_ref_alias_pred_tp(xa_ref_low(rawret), sym("result"), rtab, tpset),
            lambda: al_or(
                tail(xa_rec_refine_pred(
                    rawret,
                    sym("result"),
                    rtab,
                    tnames,
                    tpset,
                    ctx,
                    xa_sb_get_val(" ?recalias", rtab)
                )),
                lambda: (
                    None
                    if (not (xa_sb_has_p(xa_ref_low(rawret), tpset) is None))
                    else tail(xa_ref_ctr_alias_pred(rawret, sym("result"), rtab, tnames, tpset, ctx))
                )
            )
        )
        if (p is None):
            return rawret
        else:
            return [rawret, p]
    elif (pairp(rawret) and
        al_truthy(xa_asm_proper_list_p(rawret)) and
        al_equal(xa_list_len(rawret), 2) and
        al_truthy(xa_ref_ret_pred_form_p(nth(1, rawret), tnames, tpset))):
        r = xa_ref_type_pred(head(rawret), sym("result"), rtab, tnames, tpset, ctx)
        if (r is None):
            return xa_ref_rw_ret_spec(rawret, rtab, tnames, tpset, ctx)
        else:
            return [head(r), xa_ref_conj(tail(r), nth(1, rawret))]
    else:
        return xa_ref_rw_ret_spec(rawret, rtab, tnames, tpset, ctx)

# True when the second element `p0` of a two-element `(T p0)` return can be its predicate: a call form, or the bare
# symbol `result` unless a 0-arity type or a type parameter of that name hides it, exactly what alien-eval's
# `xae-split-ret-refinement-tp` accepts (a parameterized `(Result a e)`, as `lib/result.aln` declares, stands as no
# type argument, so it hides nothing). Any other atom, and a quoted datum `'foo` (a singleton type, never a
# predicate), leaves `(Port i64)`, `(Port "hello")`, `(Port x)` or `(Port 'foo)` the type application it spells,
# which the type checks reject; conjoined, `(and pred i64)` passed as a predicate, so the ill-formed type compiled
# and ran at every tier while alien-eval, alien-verify and alien-lean refused it.
def xa_ref_ret_pred_form_p(p0, tnames, tpset):
    return (
        (pairp(p0) and al_bool((xa_sym_type_quote_p(p0) is None))) or
        (
            symbolp(p0) and
            (
                al_bool((not (p0 is None))) and
                (
                    al_equal(xa_ref_low(p0), "result") and
                    (
                        al_bool((xa_sb_has_p("result", tpset) is None)) and
                        al_bool((not al_equal(xa_sb_get_val("result", tnames), 0)))
                    )
                )
            )
        )
    )

# Return-position half of `xa-ref-type-pred`: rewrites an inline refinement spec in a `->` annotation.
def xa_ref_rw_ret_spec(rawret, rtab, tnames, tpset, ctx):
    r = xa_ref_type_pred(rawret, sym("result"), rtab, tnames, tpset, ctx)
    if (r is None):
        return rawret
    else:
        return [head(r), tail(r)]

# Rewrites each slot of a `-> (values T0 T1 ...)` return type into `(base-values . ensures-forms)`, binding
# slot `idx` to `result` / `__xa_cr<idx>` to match `xa-contract-result-names`.
def xa_ref_rw_values_slots(slots, idx, rtab, tnames, tpset, ctx, bacc, eacc):
    if (pairp(slots) is None):
        return cons(cons(sym("values"), reverse(bacc)), reverse(eacc))
    else:
        rsym = (sym("result") if al_equal(idx, 0) else string_to_symbol(("__xa_cr" + str(idx))))
        r = xa_ref_type_pred(head(slots), rsym, rtab, tnames, tpset, ctx)
        if (r is None):
            return xa_ref_rw_values_slots(tail(slots), (idx + 1), rtab, tnames, tpset, ctx, cons(head(slots), bacc), eacc)
        else:
            return xa_ref_rw_values_slots(tail(slots), (idx + 1), rtab, tnames, tpset, ctx, cons(head(r), bacc), cons([sym("ensures"), tail(r)], eacc))

# True when `rawret` is a multi-value `(values T0 ...)` return annotation.
def xa_ref_values_ret_p(rawret):
    return (
        (
            (
                al_bool((xa_list_len(rawret) >= 2)) and
                (symbolp(head(rawret)) and al_equal(xa_ref_low(head(rawret)), "values"))
            )
            if al_truthy(xa_asm_proper_list_p(rawret))
            else None
        )
        if pairp(rawret)
        else None
    )

# Rewrites one `def` / `def-` / `defun` / `defun-local`: parameter refinements and the return refinement
# (including `(? Port)` and multi-value `(values Port ...)` slots), leaving capabilities intact, and wraps the body's
# writes into refined containers with their element checks (`xa-ref-wr-body`). Its generic type parameters are never
# aliases.
def xa_ref_rw_def(f, rtab, tnames):
    hdr = nth(1, f)
    tps = (nth(2, xa_parse_fn_hdr(hdr, "Function error")) if pairp(hdr) else None)
    tpset = xa_str_list_to_avl(tps, None)
    ctx = (xa_ref_low(head(f)) + (" " + str(xa_def_hdr_name(hdr))))
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    _hy = xa_ref_hy_chk_def(nth(2, f), sig, rtab, tnames, tpset, ctx)
    nps = xa_ref_rw_binders(nth(2, f), rtab, tnames, tpset, ctx, None)
    hasret = nth(0, sig)
    rawret = (nth(1, sig) if al_truthy(hasret) else None)
    isvals = (xa_ref_values_ret_p(rawret) if al_truthy(hasret) else None)
    vr = (
        xa_ref_rw_values_slots(tail(rawret), 0, rtab, tnames, tpset, ctx, None, None)
        if al_truthy(isvals)
        else None
    )
    nret = (head(vr) if al_truthy(isvals) else (xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx) if al_truthy(hasret) else None))
    wbody = xa_ref_wr_body(nth(4, sig), nth(2, f), rtab, tnames, tpset, ctx)
    body = (xa_append_fast(tail(vr), wbody) if (al_truthy(isvals) and (not (tail(vr) is None))) else wbody)
    withcap = (cons(nth(3, sig), body) if al_truthy(nth(2, sig)) else body)
    nrest = (cons(sym("->"), cons(nret, withcap)) if al_truthy(hasret) else withcap)
    return cons(head(f), cons(hdr, cons(nps, nrest)))

# Auto-promotes bare-symbol field specs naming a 0-arity declared type, in-scope value type parameter, or
# nullary builtin value type before refinement hygiene and binder rewriting, preserving improper tails verbatim.
def xa_ref_promote_fields(fs, tnames, tpset, acc):
    if (fs is None):
        return reverse(acc)
    elif (not pairp(fs)):
        return xa_rev_prepend(acc, fs)
    else:
        sp = head(fs)
        bare = (symbolp(sp) and (al_bool((not (sp is None))) and al_bool((not al_eq(sp, True)))))
        if (bare is None):
            return xa_ref_promote_fields(tail(fs), tnames, tpset, cons(sp, acc))
        else:
            fnm = xa_ref_low(sp)
            ar = xa_sb_get_val(fnm, tnames)
            prom = (al_equal(ar, 0) if numberp(ar) else (True if ((not (xa_sb_has_p(fnm, tpset) is None)) and
                (al_len(fnm) > 0) and
                (not al_equal(al_at(fnm, 0), 33))) else xa_mac_promotable_builtin_p(fnm)))
            return xa_ref_promote_fields(tail(fs), tnames, tpset, cons(([string_to_symbol(fnm), sp] if al_truthy(prom) else sp), acc))

# Rewrites a `struct` / `defstruct` declaration's field specs, giving every refined field the third-element
# predicate the generated constructor, updater and accessor read. The old grouped field list
# `(defstruct Rec ((len i64) (name Str)))` is spliced into one spec per field first, as module expansion does, so
# its refined fields are neither skipped nor left unchecked for hygiene.
def xa_ref_rw_struct(f, rtab, tnames):
    hdr = nth(1, f)
    tpset = xa_ref_hdr_tpset(hdr)
    ctx = ("struct " + nth(0, xa_parse_type_hdr(hdr, "Struct error")))
    fs0 = (nth(2, f) if al_truthy(xa_ref_struct_grouped_p(f, tnames, tpset)) else tail(tail(f)))
    fs = xa_ref_promote_fields(fs0, tnames, tpset, None)
    _hy = xa_ref_hy_chk_fields(fs, rtab, tnames, tpset, ctx)
    return cons(head(f), cons(hdr, xa_ref_rw_binders(fs, rtab, tnames, tpset, ctx, None)))

# True for the grouped field-list syntax, decided exactly as `xa-mac-struct-fields-in-with` unwraps it, with the
# unit's declared type names standing in for the struct table: one field element that is not itself a field spec.
def xa_ref_struct_grouped_p(f, tnames, tpset):
    r2 = tail(tail(f))
    return (
        (
            (
                (
                    lambda f0:
                        al_bool(((
                            (
                                (
                                    xa_ref_field_texpr_p(nth(1, f0), tnames, tpset)
                                    if al_truthy(xa_ref_field_tail_ok_p(tail(tail(f0))))
                                    else None
                                )
                                if pairp(tail(f0))
                                else None
                            )
                            if symbolp(head(f0))
                            else None
                        ) is None))
                )(head(r2))
                if pairp(head(r2))
                else None
            )
            if (tail(r2) is None)
            else None
        )
        if pairp(r2)
        else None
    )

# `xa-mac-field-texpr-p-in` over the unit's declared type names: a type expression, a symbol-headed list, a
# qualified name or a declared type name.
def xa_ref_field_texpr_p(texpr, tnames, tpset):
    if al_truthy(xa_is_type_expr_loop([cons(texpr, None)], None, None, tpset, None, True)):
        return True
    elif (pairp(texpr) and al_truthy(xa_asm_proper_list_p(texpr)) and symbolp(head(texpr))):
        return True
    elif symbolp(texpr):
        nm = xa_ref_low(texpr)
        return (al_bool((string_find(nm, "/", 0) >= 0)) or al_bool((not (xa_sb_has_p(nm, tnames) is None))))
    else:
        return None

# Rewrites one ADT variant's field specs; a bare variant symbol and an improper variant tail pass through.
def xa_ref_rw_variant(v, rtab, tnames, tpset, ctx):
    if (pairp(v) is None):
        return v
    else:
        fs = xa_ref_promote_fields(tail(v), tnames, tpset, None)
        _hy = xa_ref_hy_chk_fields(fs, rtab, tnames, tpset, ctx)
        return cons(head(v), xa_ref_rw_binders(fs, rtab, tnames, tpset, ctx, None))

# Rewrites every variant of a `data` declaration.
def xa_ref_rw_vars(vs, rtab, tnames, tpset, ctx, acc):
    if (vs is None):
        return reverse(acc)
    elif (pairp(vs) is None):
        return xa_rev_prepend(acc, vs)
    else:
        return xa_ref_rw_vars(tail(vs), rtab, tnames, tpset, ctx, cons(xa_ref_rw_variant(head(vs), rtab, tnames, tpset, ctx), acc))

# Rewrites a `data` declaration's variant field specs so ADT constructors inherit their field invariants.
def xa_ref_rw_data(f, rtab, tnames):
    hdr = nth(1, f)
    tpset = xa_ref_hdr_tpset(hdr)
    ctx = ("data " + nth(0, xa_parse_type_hdr(hdr, "Data error")))
    return cons(head(f), cons(hdr, xa_ref_rw_vars(tail(tail(f)), rtab, tnames, tpset, ctx, None)))

# Replaces a refined `(type Name (Base b pred ...))` declaration with the plain `(type Name Base)` alias the
# existing expander validates and expands; the predicate lives on in the refinement table. A record-valued alias
# keeps its record with inline field refinements stripped (`xa-rec-strip-ref`); the record alias table holds them.
def xa_ref_rw_type_form(f, tnames):
    if ((xa_asm_proper_list_p(f) is None) or (not al_equal(xa_list_len(f), 3))):
        return f
    else:
        hdr = nth(1, f)
        tgt = nth(2, f)
        tpset = xa_ref_hdr_tpset(hdr)
        kind = xa_ref_spec_kind(tgt, tnames, tpset)
        if al_equal(kind, 2):
            return [head(f), hdr, head(tgt)]
        elif (al_truthy(xa_rec_type_p(tgt)) or (not (xa_ref_ctr_parts(tgt, tnames) is None))):
            return [head(f), hdr, xa_rec_strip_ref(tgt, tnames, tpset)]
        else:
            return f

# Builds the always-on parameter check a refined `lambda` binder lowers to. A lambda already validates its
# declared parameter types at run time, so its refinement is checked the same way rather than being skipped.
def xa_ref_lam_guard(nm, pred):
    return [
        sym("if"),
        pred,
        None,
        [sym("__xa_b_error"), ("Type error: lambda parameter " + (str(nm) + " failed refinement check"))]
    ]

# Collects the guard statements of a refined lambda parameter list and the de-refined parameter list itself,
# returning `(params . guards)`. `tps` are the generic type parameters enclosing the lambda. The reserved element
# binder of a generated element-check lambda is kept as is: its predicate is the lambda's whole body already.
def xa_ref_lam_params(ps, rtab, tnames, tps, pacc, gacc):
    if (ps is None):
        return cons(reverse(pacc), reverse(gacc))
    elif (pairp(ps) is None):
        return cons(xa_rev_prepend(pacc, ps), reverse(gacc))
    elif (pairp(head(ps)) and al_eq(head(head(ps)), xa_ref_el_var())):
        return xa_ref_lam_params(tail(ps), rtab, tnames, tps, cons(head(ps), pacc), gacc)
    else:
        p = head(ps)
        np = xa_ref_rw_binder(p, rtab, tnames, tps, "lambda")
        if ((pairp(np) is None) or (pairp(tail(np)) is None) or (pairp(tail(tail(np))) is None)):
            return xa_ref_lam_params(tail(ps), rtab, tnames, tps, cons(p, pacc), gacc)
        else:
            return xa_ref_lam_params(tail(ps), rtab, tnames, tps, cons([head(np), nth(1, np)], pacc), cons(xa_ref_lam_guard(head(np), nth(2, np)), gacc))

# True for a plausible `lambda` parameter list: every entry is a bare symbol or a `(name T [pred])` spec. It
# keeps a `case` clause keyed on the bare symbol `lambda` from being rewritten as a lambda form.
def xa_ref_lam_plist_p(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        return None
    elif (symbolp(head(ps)) and (not (head(ps) is None))):
        return xa_ref_lam_plist_p(tail(ps))
    elif (pairp(head(ps)) and
        al_truthy(xa_asm_proper_list_p(head(ps))) and
        symbolp(head(head(ps))) and
        (not (head(head(ps)) is None)) and
        pairp(tail(head(ps))) and
        (xa_list_len(head(ps)) <= 3)):
        return xa_ref_lam_plist_p(tail(ps))
    else:
        return None

# True when `x` is a `lambda` form whose parameter list may carry a refined binder. A null parameter list
# counts: `(lambda () -> Port 0)` carries no refined binder but still declares a refined RETURN, and
# rejecting the form here left that return unenforced.
def xa_ref_lam_form_p(x):
    return (
        (
            (
                (
                    (True if (nth(1, x) is None) else (xa_ref_lam_plist_p(nth(1, x)) if pairp(nth(1, x)) else None))
                    if pairp(tail(x))
                    else None
                )
                if al_equal(xa_ref_low(head(x)), "lambda")
                else None
            )
            if symbolp(head(x))
            else None
        )
        if pairp(x)
        else None
    )

# Wraps a refined `lambda` return in its always-on check, mirroring how a lambda already validates its
# declared return type at run time.
def xa_ref_lam_ret_guard(body, pred):
    return [
        sym("let"),
        [[sym("__xa_lrr"), xa_mac_mk_progn(body)]],
        [
            sym("if"),
            pred,
            sym("__xa_lrr"),
            [sym("__xa_b_error"), "Type error: lambda return failed refinement check"]
        ]
    ]

# Base type and predicate of a `lambda` return annotation. Besides the inline spec `xa-ref-type-pred`
# reads, it accepts the two-element `(T pred)` form a `def` return already accepts (`T` a refined alias, a
# container alias or a refined container), so `-> (Port (>= result 80))` enforces the alias range and the inline
# bound together instead of dropping both. The inline predicate names its value `result`, exactly as on a `def`, and
# must be predicate-shaped (`xa-ref-ret-pred-form-p`): `-> (Port "hello")` stays the ill-formed type it spells.
def xa_ref_lam_ret_pred(rawret, rtab, tnames, tps):
    r = xa_ref_type_pred(rawret, sym("__xa_lrr"), rtab, tnames, tps, "lambda")
    if (not (r is None)):
        return r
    elif ((
        (
            (
                (xa_ref_ret_pred_form_p(nth(1, rawret), tnames, tps) if (not (head(rawret) is None)) else None)
                if al_equal(xa_list_len(rawret), 2)
                else None
            )
            if al_truthy(xa_asm_proper_list_p(rawret))
            else None
        )
        if pairp(rawret)
        else None
    ) is None):
        return None
    else:
        r2 = xa_ref_type_pred(head(rawret), sym("__xa_lrr"), rtab, tnames, tps, "lambda")
        if (r2 is None):
            return None
        else:
            return cons(
                head(r2),
                xa_ref_conj(tail(r2), xa_ref_bind_pred(nth(1, rawret), sym("result"), sym("__xa_lrr")))
            )

# Rewrites one `lambda`: strips refinements off its parameters and its return type and attaches their run-time
# checks, leaving the capability annotation in place.
def xa_ref_rw_lam(x, rtab, tnames, tps):
    r = xa_ref_lam_params(nth(1, x), rtab, tnames, tps, None, None)
    gs = tail(r)
    sig = xa_split_defun_sig(tail(tail(x)))
    rr = (xa_ref_lam_ret_pred(nth(1, sig), rtab, tnames, tps) if al_truthy(nth(0, sig)) else None)
    if ((gs is None) and (rr is None)):
        return x
    else:
        body0 = (nth(4, sig) if (rr is None) else [xa_ref_lam_ret_guard(nth(4, sig), tail(rr))])
        body = xa_append_fast(gs, body0)
        withcap = (cons(nth(3, sig), body) if al_truthy(nth(2, sig)) else body)
        rett = (nth(1, sig) if (rr is None) else head(rr))
        tail_2 = (cons(sym("->"), cons(rett, withcap)) if al_truthy(nth(0, sig)) else withcap)
        return cons(head(x), cons(head(r), tail_2))

# Builds one contract-assertion marker for a refined `let`/`let*`/`bind` binder, lowered to an `if`/`__xa_contract_fail`
# check under `--check-contracts` and erased to `nil` otherwise.
def xa_ref_mk_assert(pred, who, nm):
    return [
        sym("__xa_contract_assert"),
        pred,
        ("Contract violation: " + (who + (" binder " + (str(nm) + " failed refinement check"))))
    ]

# Rewrites one parallel `let`/`par-let` binding list, checking each refined binding inside its own initializer
# expression `(let (((nm Base) init)) (__xa_contract_assert ...) nm)` so parallel sibling bindings cannot
# capture top-level function calls in the refinement predicate. Returns `(rewritten-bnds . changed-p)`.
def xa_ref_rw_let_bnds(bnds, who, rtab, tnames, tps, bacc, chg):
    if (pairp(bnds) is None):
        return cons(reverse(bacc), chg)
    else:
        b = head(bnds)
        if (pairp(b) and
            al_truthy(xa_asm_proper_list_p(b)) and
            al_equal(xa_list_len(b), 2) and
            pairp(head(b)) and
            al_truthy(xa_asm_proper_list_p(head(b))) and
            al_equal(xa_list_len(head(b)), 2) and
            symbolp(head(head(b))) and
            (not (head(head(b)) is None))):
            nm = head(head(b))
            r = xa_ref_type_pred(nth(1, head(b)), nm, rtab, tnames, tps, who)
            if (r is None):
                return xa_ref_rw_let_bnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg)
            else:
                wrapped = [sym("let"), [[[nm, head(r)], nth(1, b)]], xa_ref_mk_assert(tail(r), who, nm), nm]
                return xa_ref_rw_let_bnds(tail(bnds), who, rtab, tnames, tps, cons([[nm, head(r)], wrapped], bacc), True)
        else:
            return xa_ref_rw_let_bnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg)

# Wraps sequential `let*` bindings from right to left so each refined binder's assertion runs immediately after
# its own binding, before any subsequent initializer can read it.
def xa_ref_fold_letstar(rbnds, body, rtab, tnames, tps):
    if (rbnds is None):
        return body
    else:
        b = head(rbnds)
        g = (
            (
                lambda nm:
                    (
                        lambda r:
                            (
                                None
                                if (r is None)
                                else cons([[nm, head(r)], nth(1, b)], xa_ref_mk_assert(tail(r), "let*", nm))
                            )
                    )(xa_ref_type_pred(nth(1, head(b)), nm, rtab, tnames, tps, "let*"))
            )(head(head(b)))
            if (pairp(b) and
                al_truthy(xa_asm_proper_list_p(b)) and
                al_equal(xa_list_len(b), 2) and
                pairp(head(b)) and
                al_truthy(xa_asm_proper_list_p(head(b))) and
                al_equal(xa_list_len(head(b)), 2) and
                symbolp(head(head(b))) and
                (not (head(head(b)) is None)))
            else None
        )
        nb = (b if (g is None) else head(g))
        nbody = (
            [cons(sym("let"), cons([nb], body))]
            if (g is None)
            else [cons(sym("let"), cons([nb], cons(tail(g), body)))]
        )
        return xa_ref_fold_letstar(tail(rbnds), nbody, rtab, tnames, tps)

# Rewrites a `let`, `let*`, or `par-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
def xa_ref_rw_let_form(node, hn, rtab, tnames, tps):
    if ((xa_asm_proper_list_p(node) is None) or
        (xa_list_len(node) < 3) or
        (pairp(nth(1, node)) is None) or
        (xa_asm_proper_list_p(nth(1, node)) is None)):
        return node
    else:
        r = xa_ref_rw_let_bnds(nth(1, node), hn, rtab, tnames, tps, None, None)
        if (tail(r) is None):
            return node
        elif al_equal(hn, "let*"):
            return head(xa_ref_fold_letstar(reverse(nth(1, node)), tail(tail(node)), rtab, tnames, tps))
        else:
            return cons(head(node), cons(head(r), tail(tail(node))))

# Rewrites a `bind`/`mv-let` binder list, returning `(rewritten-vars . guards)`.
def xa_ref_rw_bind_vars(vars, who, rtab, tnames, tps, vacc, gacc):
    if (pairp(vars) is None):
        return cons(reverse(vacc), reverse(gacc))
    else:
        v = head(vars)
        if (pairp(v) and
            al_truthy(xa_asm_proper_list_p(v)) and
            al_equal(xa_list_len(v), 2) and
            symbolp(head(v)) and
            (not (head(v) is None))):
            nm = head(v)
            r = xa_ref_type_pred(nth(1, v), nm, rtab, tnames, tps, who)
            if (r is None):
                return xa_ref_rw_bind_vars(tail(vars), who, rtab, tnames, tps, cons(v, vacc), gacc)
            else:
                return xa_ref_rw_bind_vars(tail(vars), who, rtab, tnames, tps, cons([nm, head(r)], vacc), cons(xa_ref_mk_assert(tail(r), who, nm), gacc))
        else:
            return xa_ref_rw_bind_vars(tail(vars), who, rtab, tnames, tps, cons(v, vacc), gacc)

# Rewrites a `bind` or `mv-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
def xa_ref_rw_bind_form(node, hn, rtab, tnames, tps):
    if ((xa_asm_proper_list_p(node) is None) or
        (xa_list_len(node) < 4) or
        (pairp(nth(1, node)) is None) or
        (xa_asm_proper_list_p(nth(1, node)) is None)):
        return node
    else:
        r = xa_ref_rw_bind_vars(nth(1, node), hn, rtab, tnames, tps, None, None)
        if (tail(r) is None):
            return node
        else:
            return cons(head(node), cons(head(r), cons(nth(2, node), xa_append_fast(tail(r), tail(tail(tail(node)))))))

# Rewrites refined `if-some`/`when-some` bindings, guarding each non-nil value immediately before binding so `nil`
# still short-circuits to `else` and later initializers never see an unvalidated value.
def xa_ref_rw_some_bnds(bnds, who, rtab, tnames, tps, bacc, chg):
    if (pairp(bnds) is None):
        return cons(reverse(bacc), chg)
    else:
        b = head(bnds)
        if (pairp(b) and
            al_truthy(xa_asm_proper_list_p(b)) and
            al_equal(xa_list_len(b), 2) and
            pairp(head(b)) and
            al_truthy(xa_asm_proper_list_p(head(b))) and
            al_equal(xa_list_len(head(b)), 2) and
            symbolp(head(head(b))) and
            (not (head(head(b)) is None))):
            nm = head(head(b))
            r = xa_ref_type_pred(nth(1, head(b)), nm, rtab, tnames, tps, who)
            if (r is None):
                return xa_ref_rw_some_bnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg)
            else:
                wrapped = [
                    sym("let"),
                    [[sym("__xa_sv"), nth(1, b)]],
                    [
                        sym("if"),
                        [sym("__xa_b_null"), sym("__xa_sv")],
                        None,
                        [sym("let"), [[[nm, head(r)], sym("__xa_sv")]], xa_ref_mk_assert(tail(r), who, nm), nm]
                    ]
                ]
                return xa_ref_rw_some_bnds(tail(bnds), who, rtab, tnames, tps, cons([[nm, head(r)], wrapped], bacc), True)
        else:
            return xa_ref_rw_some_bnds(tail(bnds), who, rtab, tnames, tps, cons(b, bacc), chg)

# Rewrites an `if-some` or `when-some` form whose multi-binding list carries refined typed binders, leaving others verbatim.
def xa_ref_rw_some_form(node, hn, rtab, tnames, tps):
    if ((xa_asm_proper_list_p(node) is None) or
        (xa_list_len(node) < 3) or
        (pairp(nth(1, node)) is None) or
        (xa_asm_proper_list_p(nth(1, node)) is None) or
        (pairp(head(nth(1, node))) is None)):
        return node
    else:
        r = xa_ref_rw_some_bnds(nth(1, node), hn, rtab, tnames, tps, None, None)
        if (tail(r) is None):
            return node
        else:
            return cons(head(node), cons(head(r), tail(tail(node))))

# Rewrites a rebuilt node when it is a `lambda` or a refined `let`/`let*`/`par-let`/`if-some`/`when-some`/`bind`/`mv-let`,
# after its own children are done, so guards this pass synthesizes are never walked again. `tps` are the generic type
# parameters in scope, which a binder's type names as the parameter, never as a refined alias.
def xa_ref_lam_fix(node, rtab, tnames, tps):
    if al_truthy(xa_ref_lam_form_p(node)):
        return xa_ref_rw_lam(node, rtab, tnames, tps)
    elif (pairp(node) and symbolp(head(node))):
        hn = xa_ref_low(head(node))
        if al_truthy(xa_str_in(hn, "let", "let*", "par-let")):
            return xa_ref_rw_let_form(node, hn, rtab, tnames, tps)
        elif al_truthy(xa_str_in(hn, "if-some", "when-some")):
            return xa_ref_rw_some_form(node, hn, rtab, tnames, tps)
        elif al_truthy(xa_str_in(hn, "bind", "mv-let")):
            return xa_ref_rw_bind_form(node, hn, rtab, tnames, tps)
        else:
            return node
    else:
        return node

# Explicit-stack post-order walk rewriting every `lambda` and refined `let` / `bind` reachable in an expression tree.
# Quoted data and vector literals are skipped, and a `quasiquote` form is rebuilt by `xa-ref-qq-eval`, which reaches
# code only through its holes: walking a template as code grafted the always-on guard onto a constant
# `` `(lambda ((s Str)) -> i64 7) `` or `#((lambda ...))` and rejected a data literal shaped like a malformed spec. Only
# an element node (`elem`) is ever read as a form, never a list tail: `(f lambda ((x Port)) x)` with a local `lambda`
# had its tail rewritten as a lambda. `tps` are the generic type parameters in scope, opened by the declarations around
# the tree (`xa-ref-lam-decl`), so `(lambda ((y E)) ...)` in `(def (id E) ...)` reads `E` as the parameter: reading it
# as a refined alias `E` guarded a type variable with `even-p` in every build. No node of the tree opens any.
def xa_ref_lam_eval(x, rtab, tnames, tps, elem, kstk):
    if (pairp(x) is None):
        return xa_ref_lam_cont(x, rtab, tnames, kstk)
    elif (al_truthy(elem) and al_equal(xa_ref_low2(head(x)), "quote")):
        return xa_ref_lam_cont(x, rtab, tnames, kstk)
    elif (al_truthy(elem) and al_equal(xa_ref_low2(head(x)), "__xa_vec_lit")):
        return xa_ref_lam_cont(x, rtab, tnames, kstk)
    elif (al_truthy(elem) and al_truthy(xa_ref_qq_form_p(x))):
        return xa_ref_qq_eval(nth(1, x), 0, None, rtab, tnames, tps, cons([4, head(x)], kstk))
    else:
        return xa_ref_lam_eval(head(x), rtab, tnames, tps, True, cons([0, tail(x), tps, elem], kstk))

# Rewrites one form in declaration position, a top-level form or a member of a top-level `impl` / `trait` body: a
# generic definition, `trait`, parameterized `impl` or generic `struct` / `data` opens its type parameters for
# everything inside it (`xa-ref-scope-tps`), and the members of an `impl` / `trait` body are declarations in turn.
def xa_ref_lam_decl(f, rtab, tnames, tps):
    if (pairp(f) is None):
        return f
    else:
        ntps = xa_ref_scope_tps(f, tps)
        if al_truthy(xa_str_in(xa_ref_low2(head(f)), "impl", "trait")):
            return cons(head(f), xa_ref_lam_decls(tail(f), rtab, tnames, ntps, None))
        else:
            return xa_ref_lam_eval(f, rtab, tnames, ntps, True, None)

# `xa-ref-lam-decl` over every member of an `impl` / `trait` body, an improper tail kept verbatim.
def xa_ref_lam_decls(ms, rtab, tnames, tps, acc):
    if pairp(ms):
        return xa_ref_lam_decls(tail(ms), rtab, tnames, tps, cons(xa_ref_lam_decl(head(ms), rtab, tnames, tps), acc))
    else:
        return xa_rev_prepend(acc, ms)

# Template half of `xa-ref-lam-eval`: rebuilds a quasiquote template at nesting depth `qd` (0 directly under the
# outermost backquote) with every `lambda` it holds as data left exactly as written, re-entering code only at a depth-0
# `,` / `,@` hole. The depth follows `xa-qq-eval`: a nested backquote deepens the template and a hole at a positive
# depth only shallows it. `vl` marks the rest of a vector literal's element list, whose elements are each a template
# but whose tail is never itself a hole or a nested form.
def xa_ref_qq_eval(x, qd, vl, rtab, tnames, tps, kstk):
    if (pairp(x) is None):
        return xa_ref_lam_cont(x, rtab, tnames, kstk)
    elif ((vl is None) and al_truthy(xa_ref_qq_hole_p(x))):
        if al_equal(qd, 0):
            return xa_ref_lam_eval(nth(1, x), rtab, tnames, tps, True, cons([4, head(x)], kstk))
        else:
            return xa_ref_qq_eval(nth(1, x), (qd - 1), None, rtab, tnames, tps, cons([4, head(x)], kstk))
    elif ((vl is None) and al_truthy(xa_ref_qq_form_p(x))):
        return xa_ref_qq_eval(nth(1, x), (qd + 1), None, rtab, tnames, tps, cons([4, head(x)], kstk))
    elif ((vl is None) and al_equal(xa_ref_low2(head(x)), "__xa_vec_lit")):
        return xa_ref_qq_eval(tail(x), qd, True, rtab, tnames, tps, cons([3, head(x)], kstk))
    else:
        return xa_ref_qq_eval(head(x), qd, None, rtab, tnames, tps, cons([2, tail(x), qd, vl, tps], kstk))

# Continuation machine of `xa-ref-lam-eval` and `xa-ref-qq-eval` rebuilding each visited cons cell: frame 0 walks a code
# cell's tail and frame 1 joins it and, for an element cell, rewrites a completed lambda or typed `let` / `bind`, each
# carrying the type parameters in scope at its cell and whether it is an element; frame 2 walks a template cell's tail
# and frame 3 joins a template cell untouched; frame 4 rewraps a hole or a nested backquote around its rebuilt operand.
def xa_ref_lam_cont(val, rtab, tnames, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        k = head(fr)
        if al_equal(k, 0):
            return xa_ref_lam_eval(nth(1, fr), rtab, tnames, nth(2, fr), None, cons([1, val, nth(2, fr), nth(3, fr)], rem))
        elif al_equal(k, 1):
            return xa_ref_lam_cont((
                xa_ref_lam_fix(cons(nth(1, fr), val), rtab, tnames, nth(2, fr))
                if al_truthy(nth(3, fr))
                else cons(nth(1, fr), val)
            ), rtab, tnames, rem)
        elif al_equal(k, 2):
            return xa_ref_qq_eval(nth(1, fr), nth(2, fr), nth(3, fr), rtab, tnames, nth(4, fr), cons([3, val], rem))
        elif al_equal(k, 3):
            return xa_ref_lam_cont(cons(nth(1, fr), val), rtab, tnames, rem)
        else:
            return xa_ref_lam_cont([nth(1, fr), val], rtab, tnames, rem)

# Rewrites refined `lambda` binders across every top-level form of the unit, each in declaration position.
def xa_ref_rw_lams(forms, rtab, tnames, acc):
    if (forms is None):
        return reverse(acc)
    else:
        _hy = xa_ref_hy_chk_form(head(forms), rtab, tnames)
        return xa_ref_rw_lams(tail(forms), rtab, tnames, cons(xa_ref_lam_decl(head(forms), rtab, tnames, None), acc))

# True for the definition heads whose signature carries refinable parameters and return types.
def xa_ref_def_head_p(hn):
    return xa_str_in(hn, "def", "def-", "defun", "defun-local")

# True when `ty` could be a refinement spec `(Base b pred ...)` (never false-negative: matches every form for which
# `xa-ref-spec-kind` returns 1 or 2, while rejecting plain compound types like `(map K V)`, `(pair A B)` and `(fn ...)`).
def xa_ref_spec_maybe_p(ty):
    return (
        (
            (
                (
                    (
                        (
                            xa_ref_preds_shape_p(tail(tail(ty)))
                            if al_truthy((
                                lambda s:
                                    (
                                        al_bool((al_len(s) > 0)) and
                                        (al_bool((not al_equal(al_at(s, 0), 33))) and al_bool((xa_ref_param_head_p(s) is None)))
                                    )
                            )(xa_ref_low(head(ty))))
                            else None
                        )
                        if (not (head(ty) is None))
                        else None
                    )
                    if symbolp(head(ty))
                    else None
                )
                if (xa_list_len(ty) >= 3)
                else None
            )
            if al_truthy(xa_asm_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    )

# Explicit-stack check: true when any type on `stk` may hold an inline refinement spec (directly, inside `values`,
# `?`, `or`, a record field or a container element, or as the compound type heading a two-element `(T pred)` return,
# `-> ((i64 q (> q 0)) (> result 0))`). Conservatively returns `t` if the node budget is exceeded.
def xa_ref_ty_refined_loop(stk, n):
    if (stk is None):
        return None
    elif (n > 4096):
        return True
    else:
        ty = head(stk)
        rem = tail(stk)
        if (not (pairp(ty) and al_truthy(xa_asm_proper_list_p(ty)))):
            return xa_ref_ty_refined_loop(rem, (n + 1))
        elif al_truthy(xa_ref_spec_maybe_p(ty)):
            return True
        elif (symbolp(head(ty)) and al_truthy(xa_str_in(xa_ref_low(head(ty)), "values", "or", "?"))):
            return xa_ref_ty_refined_loop(xa_append_fast(tail(ty), rem), (n + 1))
        elif (al_truthy(xa_rec_ref_scan_p(ty)) or al_truthy(xa_ref_ctr_scan_p(ty))):
            return True
        elif pairp(head(ty)):
            return xa_ref_ty_refined_loop(cons(head(ty), rem), (n + 1))
        else:
            return xa_ref_ty_refined_loop(rem, (n + 1))

# True when raw type `ty` may hold an inline refinement spec at any depth.
def xa_ref_ty_refined_p(ty):
    return (xa_ref_ty_refined_loop([ty], 0) if pairp(ty) else None)

# True when any binder spec of `ps` nests an inline refinement spec, the shallow signal that makes a unit
# without refined aliases still need the pass.
def xa_ref_binders_refined_p(ps):
    if (pairp(ps) is None):
        return None
    elif (pairp(head(ps)) and pairp(tail(head(ps))) and al_truthy(xa_ref_ty_refined_p(nth(1, head(ps))))):
        return True
    else:
        return xa_ref_binders_refined_p(tail(ps))

# True when a `lambda` parameter list carries refinement syntax: a nested inline spec on a binder type or an
# inline predicate written directly on the binder (`(x Port (> x 1023))`, `(x i64 strict)`).
def xa_ref_lam_binders_need_p(ps):
    if (pairp(ps) is None):
        return None
    elif (pairp(head(ps)) and
        al_truthy(xa_asm_proper_list_p(head(ps))) and
        al_equal(xa_list_len(head(ps)), 3) and
        symbolp(head(head(ps)))):
        return True
    elif al_truthy(xa_ref_binders_refined_p([head(ps)])):
        return True
    else:
        return xa_ref_lam_binders_need_p(tail(ps))

# Shape view of a `lambda` parameter list for the pre-macro check: an inline predicate written directly on a
# binder (`(x T pred)`) is dropped so the binder is checked like `(x T)`; the refinement pass rewrites the
# predicate into the lambda's always-on entry check later. Every other entry, and an improper tail, is kept.
def xa_ref_lam_strip_preds(ps):
    return xa_ref_lam_strip_loop(ps, None)

# Worker of `xa-ref-lam-strip-preds`.
def xa_ref_lam_strip_loop(ps, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) is None):
        return xa_rev_prepend(acc, ps)
    elif (pairp(head(ps)) and
        al_truthy(xa_asm_proper_list_p(head(ps))) and
        al_equal(xa_list_len(head(ps)), 3) and
        symbolp(head(head(ps)))):
        return xa_ref_lam_strip_loop(tail(ps), cons([head(head(ps)), nth(1, head(ps))], acc))
    else:
        return xa_ref_lam_strip_loop(tail(ps), cons(head(ps), acc))

# True when any variant of a `data` form nests an inline refined field spec.
def xa_ref_vars_refined_p(vs):
    if (pairp(vs) is None):
        return None
    elif (pairp(head(vs)) and al_truthy(xa_ref_binders_refined_p(tail(head(vs))))):
        return True
    else:
        return xa_ref_vars_refined_p(tail(vs))

# True when a definition's `->` return annotation nests an inline refinement spec (also on a record field).
def xa_ref_ret_refined_p(rest):
    sig = xa_split_defun_sig(rest)
    return (xa_ref_ty_refined_p(nth(1, sig)) if al_truthy(nth(0, sig)) else None)

# Shallow scan of the unit's top-level declarations for refinement syntax: a refined alias (or an alias whose
# container elements are refined), struct, ADT, or a refined parameter or return on a definition.
def xa_ref_needs_top_p(forms):
    if (forms is None):
        return None
    else:
        f = head(forms)
        if ((pairp(f) is None) or (symbolp(head(f)) is None) or (pairp(tail(f)) is None)):
            return xa_ref_needs_top_p(tail(forms))
        else:
            hn = xa_ref_low(head(f))
            if (al_equal(hn, "type") and
                al_truthy(xa_asm_proper_list_p(f)) and
                al_equal(xa_list_len(f), 3) and
                al_truthy(xa_ref_ty_refined_p(nth(2, f)))):
                return True
            elif (al_truthy(xa_str_in(hn, "struct", "defstruct")) and
                (al_truthy(xa_ref_binders_refined_p(tail(tail(f)))) or
                    (pairp(tail(tail(f))) and al_truthy(xa_ref_binders_refined_p(nth(2, f)))))):
                return True
            elif (al_equal(hn, "data") and al_truthy(xa_ref_vars_refined_p(tail(tail(f))))):
                return True
            elif (al_truthy(xa_ref_def_head_p(hn)) and al_truthy(xa_ref_def_refined_p(f))):
                return True
            elif (al_truthy(xa_str_in(hn, "impl", "trait")) and al_truthy(xa_ref_members_refined_p(tail(f)))):
                return True
            else:
                return xa_ref_needs_top_p(tail(forms))

# True when a definition form carries an inline refinement on a parameter or on its `->` return.
def xa_ref_def_refined_p(f):
    return (
        (
            al_or(xa_ref_binders_refined_p(nth(2, f)), lambda: xa_ref_ret_refined_p(tail(tail(tail(f)))))
            if pairp(tail(tail(f)))
            else None
        )
        if pairp(tail(f))
        else None
    )

# True when any definition member of a `trait` or `impl` body, or any required trait method, carries an inline
# refinement. Only the desugaring turns it into the contract and base type the trait lowering compares, so an `impl`
# whose unit had no other refinement syntax failed "must return i64" on `-> (i64 r (> r 0))` in every compiled build
# while alien-eval ran it.
def xa_ref_members_refined_p(ms):
    if (pairp(ms) is None):
        return None
    elif (pairp(head(ms)) and
        symbolp(head(head(ms))) and
        al_truthy(xa_ref_def_head_p(xa_ref_low(head(head(ms))))) and
        al_truthy(xa_ref_def_refined_p(head(ms)))):
        return True
    elif (al_truthy(xa_ref_req_method_p(head(ms))) and
        (al_truthy(xa_ref_binders_refined_p(nth(1, head(ms)))) or
            al_truthy(xa_ref_ty_refined_p(nth(3, head(ms)))))):
        return True
    else:
        return xa_ref_members_refined_p(tail(ms))

# True when string `s` contains an ASCII uppercase letter from index `i` onward.
def xa_ref_has_upper_p(s, i, n):
    if (i >= n):
        return None
    elif al_truthy((lambda c: (al_bool((c >= 65)) and al_bool((c <= 90))))(al_at(s, i))):
        return True
    else:
        return xa_ref_has_upper_p(s, al_wrap((i + 1)), n)

# Classifies a form head symbol for `xa-ref-lam-refined-p` without allocating on common lowercase symbols:
# 1 quote/quasiquote, 2 lambda, 3 let/let*/par-let, 4 bind/mv-let, 5 if-some/when-some, 0 other.
def xa_ref_lam_head_kind(c):
    if ((c is None) or (not symbolp(c))):
        return 0
    elif (al_eq(c, sym("quote")) or al_eq(c, sym("quasiquote"))):
        return 1
    elif al_eq(c, sym("lambda")):
        return 2
    elif (al_eq(c, sym("let")) or al_eq(c, sym("let*")) or al_eq(c, sym("par-let"))):
        return 3
    elif (al_eq(c, sym("bind")) or al_eq(c, sym("mv-let"))):
        return 4
    elif (al_eq(c, sym("if-some")) or al_eq(c, sym("when-some"))):
        return 5
    else:
        s = str(c)
        n = al_len(s)
        if ((n >= 3) and (n <= 10) and al_truthy(xa_ref_has_upper_p(s, 0, n))):
            hs = string_downcase(s)
            if al_truthy(xa_str_in(hs, "quote", "quasiquote")):
                return 1
            elif al_equal(hs, "lambda"):
                return 2
            elif al_truthy(xa_str_in(hs, "let", "let*", "par-let")):
                return 3
            elif al_truthy(xa_str_in(hs, "bind", "mv-let")):
                return 4
            elif al_truthy(xa_str_in(hs, "if-some", "when-some")):
                return 5
            else:
                return 0
        else:
            return 0

# Pushes every compound element (and improper pair tail) of list spine `xs` onto `rem`, never treating spine tails
# as form heads.
def xa_ref_lam_push_spine(xs, rem):
    if (xs is None):
        return rem
    elif (not pairp(xs)):
        return rem
    elif pairp(head(xs)):
        return xa_ref_lam_push_spine(tail(xs), cons(head(xs), rem))
    else:
        return xa_ref_lam_push_spine(tail(xs), rem)

# True when some `lambda` or typed `let` / `bind` binder ANYWHERE in the unit carries an inline refinement
# (`xa-ref-node-refined-p`). A unit whose top level declares no refined alias, struct, ADT or definition can still write
# one there, and only this deeper worklist scan sees it; without it the pass never ran and the refinement was silently
# dropped, or rejected as a malformed type. The worklist holds element forms only (`xa-ref-lam-push-spine`): every
# element of a node is pushed on its own, never a list tail, which `(list quasiquote (lambda ...))` made read as a
# quasiquote. Quoted data and vector literals are skipped and a `quasiquote` contributes only its holes' code
# (`xa-ref-qq-code`); heads are classified without allocating (`xa-ref-lam-head-kind`).
def xa_ref_lam_refined_p(stk):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_ref_lam_refined_p(tail(stk))
    else:
        x = head(stk)
        rem = tail(stk)
        hk = xa_ref_lam_head_kind(head(x))
        if (al_num_eq(hk, 1) and al_equal(xa_ref_low(head(x)), "quasiquote")):
            return xa_ref_lam_refined_p(xa_append_fast(xa_ref_qq_code(x), rem))
        elif (al_num_eq(hk, 1) or al_eq(head(x), sym("__xa_vec_lit"))):
            return xa_ref_lam_refined_p(rem)
        elif al_truthy(xa_ref_node_refined_p(x, hk)):
            return True
        else:
            rem1 = xa_ref_lam_push_spine(tail(x), rem)
            return xa_ref_lam_refined_p((cons(head(x), rem1) if pairp(head(x)) else rem1))

# True when one code node, its head classified by `xa-ref-lam-head-kind` as `hk`, carries an inline refinement the
# desugaring reads: a `lambda` parameter or `->` return (over a parameter list `xa-ref-lam-form-p` accepts), or a
# typed binder of a `let` / `let*` / `par-let` binding list or of a `bind` / `mv-let` variable list.
def xa_ref_node_refined_p(x, hk):
    if (pairp(tail(x)) is None):
        return None
    elif al_num_eq(hk, 2):
        return (
            (
                al_or(xa_ref_lam_binders_need_p(nth(1, x)), lambda: xa_ref_ret_refined_p(tail(tail(x))))
                if al_truthy(xa_ref_lam_plist_p(nth(1, x)))
                else None
            )
            if pairp(tail(tail(x)))
            else None
        )
    elif al_num_eq(hk, 3):
        return (xa_ref_bnds_refined_p(nth(1, x)) if pairp(tail(tail(x))) else None)
    elif al_num_eq(hk, 4):
        return (
            (xa_ref_binders_refined_p(nth(1, x)) if pairp(tail(tail(tail(x)))) else None)
            if pairp(tail(tail(x)))
            else None
        )
    elif al_num_eq(hk, 5):
        return (
            (
                (xa_ref_bnds_refined_p(nth(1, x)) if pairp(head(nth(1, x))) else None)
                if pairp(nth(1, x))
                else None
            )
            if pairp(tail(tail(x)))
            else None
        )
    else:
        return None

# True when a `let` binding list holds a typed binding `((name T) init)` whose `T` may spell a refinement.
def xa_ref_bnds_refined_p(bs):
    if (pairp(bs) is None):
        return None
    elif (al_truthy(xa_ref_typed_bnd_p(head(bs))) and
        al_truthy(xa_ref_ty_refined_p(nth(1, head(head(bs)))))):
        return True
    else:
        return xa_ref_bnds_refined_p(tail(bs))

# Decides whether a unit uses any refinement syntax at all, so an ordinary program pays one top-level pass
# and, only when that finds nothing, one read-only tree scan for inline `lambda` refinements.
def xa_ref_needs_p(forms):
    if (xa_ref_needs_top_p(forms) is None):
        return xa_ref_lam_refined_p(forms)
    else:
        return True

# Rewrites all top-level declarations of the unit under the resolved refinement table.
def xa_ref_rw_top(forms, rtab, tnames, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if ((pairp(f) is None) or (symbolp(head(f)) is None) or (pairp(tail(f)) is None)):
            return xa_ref_rw_top(tail(forms), rtab, tnames, cons(f, acc))
        else:
            hn = xa_ref_low(head(f))
            if al_equal(hn, "type"):
                return xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_type_form(f, tnames), acc))
            elif al_truthy(xa_str_in(hn, "struct", "defstruct")):
                return xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_struct(f, rtab, tnames), acc))
            elif al_equal(hn, "data"):
                return xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_data(f, rtab, tnames), acc))
            elif (al_truthy(xa_ref_def_head_p(hn)) and pairp(tail(tail(f)))):
                return xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_def(f, rtab, tnames), acc))
            elif al_equal(hn, "impl"):
                return xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_members(f, rtab, tnames, xa_ref_scope_tps(f, None), None), acc))
            elif al_equal(hn, "trait"):
                return xa_ref_rw_top(tail(forms), rtab, tnames, cons(xa_ref_rw_trait(f, rtab, tnames, xa_ref_scope_tps(f, None)), acc))
            else:
                return xa_ref_rw_top(tail(forms), rtab, tnames, cons(f, acc))

# Scans a worklist of element forms for a symbol naming a refined alias, skipping quoted data, vector literals, the
# template part of a `quasiquote` (only its holes are code, `xa-ref-qq-code`) and the level's own binder, whose name may
# legitimately coincide with a declared alias (`(type P (i64 p (>= p 1)))` folds both to `p`). Each element of a node
# is pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
def xa_ref_names_alias_loop(stk, rtab, skip):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        x = head(stk)
        hs = xa_ref_low2(head(x))
        if al_truthy(xa_str_in(hs, "quote", "__xa_vec_lit")):
            return xa_ref_names_alias_loop(tail(stk), rtab, skip)
        elif al_equal(hs, "quasiquote"):
            return xa_ref_names_alias_loop(xa_append_fast(xa_ref_qq_code(x), tail(stk)), rtab, skip)
        else:
            return xa_ref_names_alias_loop(xa_tgx_push_elems(x, tail(stk)), rtab, skip)
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (al_equal(xa_ref_low(head(stk)), skip) is None) and
        (not (xa_sb_has_p(xa_ref_low(head(stk)), rtab) is None))):
        return xa_ref_low(head(stk))
    else:
        return xa_ref_names_alias_loop(tail(stk), rtab, skip)

# Scans one resolved alias level by level, so each level's predicates are checked with that level's own
# binder exempted; returns the offending alias name or nil.
def xa_ref_self_hit_lvs(lvs, fset):
    if (lvs is None):
        return None
    else:
        hit = xa_ref_names_alias_loop(tail(head(lvs)), fset, xa_ref_low(head(head(lvs))))
        if (hit is None):
            return xa_ref_self_hit_lvs(tail(lvs), fset)
        else:
            return hit

# Rejects a refinement predicate that names a refined alias or a record alias (`fset`, the unit's refined and plain
# aliases plus `xa-ref-rec-alias-set`). Such a predicate is only meaningful as an annotation inside the predicate
# itself (a `lambda` binder, say), and expanding it would re-enter the very alias being expanded, so it fails closed
# instead of growing without bound: `(type Bad (i64 q (let (((r RecA) ...)) t)))` beside a record alias `RecA` naming
# `Bad` overflowed alien-eval's stack under `--check-contracts`. `rtab` holds each alias's resolved levels.
def xa_ref_chk_no_self(names, rtab, fset):
    if (names is None):
        return True
    else:
        nm = head(names)
        lvs = xa_sb_get_val(nm, rtab)
        hit = xa_ref_self_hit_lvs(lvs, fset)
        if (hit is None):
            return xa_ref_chk_no_self(tail(names), rtab, fset)
        else:
            raise RuntimeError(("Type error: refinement predicate of " + (nm + (" may not name the refined type alias " + hit))))

# True for a record alias declaration `(type Name (record ...))`, generic `(type (Name a) ...)` included.
def xa_ref_rec_alias_form_p(f):
    return (
        (
            (
                (
                    (xa_rec_type_p(nth(2, f)) if al_equal(xa_list_len(f), 3) else None)
                    if al_truthy(xa_asm_proper_list_p(f))
                    else None
                )
                if al_equal(xa_ref_low2(head(f)), "type")
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Lowercased name a `type` header declares, plain `Name` or generic `(Name a ...)`, or "" for any other shape.
def xa_ref_type_form_name(hdr):
    if (symbolp(hdr) and (not (hdr is None))):
        return xa_ref_low(hdr)
    elif (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))):
        return xa_ref_low(head(hdr))
    else:
        return ""

# Lowercased names of the record aliases a unit sees, the names whose use expands a record's field contracts: every
# `(type Name (record ...))`, generic or not, the record aliases `extra` imported from other units, and to a fixed
# point every alias whose target is one of them (`(type Cfg2 Cfg)`). nil when there is none.
def xa_ref_rec_alias_set(forms, extra):
    seed = xa_str_list_to_avl(extra, xa_ref_rec_alias_seed(forms, None))
    if (seed is None):
        return None
    else:
        return xa_ref_rec_alias_fix(forms, seed, 0)

# The names of the record alias declarations among `forms` added to `acc`.
def xa_ref_rec_alias_seed(forms, acc):
    if (forms is None):
        return acc
    elif al_truthy(xa_ref_rec_alias_form_p(head(forms))):
        return xa_ref_rec_alias_seed(tail(forms), xa_avl_put(xa_ref_type_form_name(nth(1, head(forms))), True, acc))
    else:
        return xa_ref_rec_alias_seed(tail(forms), acc)

# Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes, one per chain link).
def xa_ref_rec_alias_fix(forms, set_2, n):
    r = xa_ref_rec_alias_step(forms, set_2, 0)
    if (al_equal(tail(r), 0) or (n > 64)):
        return head(r)
    else:
        return xa_ref_rec_alias_fix(forms, head(r), (n + 1))

# One pass of `xa-ref-rec-alias-fix` as `(set . added-count)`.
def xa_ref_rec_alias_step(forms, set_2, added):
    if (forms is None):
        return cons(set_2, added)
    else:
        f = head(forms)
        nm = (
            xa_ref_type_form_name(nth(1, f))
            if (pairp(f) and
                symbolp(head(f)) and
                al_equal(xa_ref_low2(head(f)), "type") and
                al_truthy(xa_asm_proper_list_p(f)) and
                al_equal(xa_list_len(f), 3) and
                symbolp(nth(2, f)) and
                (not (nth(2, f) is None)) and
                (not (xa_sb_has_p(xa_ref_low(nth(2, f)), set_2) is None)))
            else ""
        )
        if (al_equal(nm, "") or (not (xa_sb_has_p(nm, set_2) is None))):
            return xa_ref_rec_alias_step(tail(forms), set_2, added)
        else:
            return xa_ref_rec_alias_step(tail(forms), xa_avl_put(nm, True, set_2), (added + 1))

# Rejects a record alias whose field types reach the alias again (`(type L (record (:v i64) (:next :opt (? L))))`,
# directly or through another record, container or plain alias), in declaration order, with the type-alias expander's
# own message. The expander runs after this pass, so the record contracts expanded such an alias at its first use
# without bound and the compiler died with a stack overflow; alien-eval reports the cycle at the declaration.
def xa_ref_chk_rec_cycles(forms, ratab, ctab, tnames):
    if ((forms is None) or (ratab is None)):
        return True
    elif (al_truthy(xa_ref_rec_alias_form_p(head(forms))) and
        al_truthy(xa_ref_rec_cyc_walk([nth(2, head(forms))], xa_ref_type_form_name(nth(1, head(forms))), None, ratab, ctab, tnames, 0))):
        raise RuntimeError(("Type error: cyclic type alias " + xa_ref_type_form_name(nth(1, head(forms)))))
    else:
        return xa_ref_chk_rec_cycles(tail(forms), ratab, ctab, tnames)

# True when a type position on the worklist reaches the record alias `start`: through `(? ...)`, the field types of a
# record (`xa-ref-rec-leaves`), the key and element types of a container (`xa-ref-ctr-elems`), the target of a record,
# container or parameterized record alias, each alias followed once (`seen`, at most 4096 steps). Predicates are code,
# never followed (`xa-ref-chk-rec-self` bans a record alias there).
def xa_ref_rec_cyc_walk(todo, start, seen, ratab, ctab, tnames, n):
    if ((todo is None) or (n > 4096)):
        return None
    else:
        u = head(xa_ref_unwrap_opt(head(todo), 0))
        h = (xa_ref_low(u) if (symbolp(u) and (not (u is None))) else (xa_ref_low(head(u)) if (pairp(u) and
            al_truthy(xa_asm_proper_list_p(u)) and
            symbolp(head(u)) and
            (not (head(u) is None)) and
            (xa_rec_type_p(u) is None)) else None))
        rest = tail(todo)
        if ((not (h is None)) and
            (al_equal(h, start) or al_truthy(xa_ref_rec_chain_hit_p(h, start, ratab, 0)))):
            return True
        elif al_truthy(xa_rec_type_p(u)):
            return xa_ref_rec_cyc_walk(xa_append_fast(xa_ref_rec_leaves([u], None), rest), start, seen, ratab, ctab, tnames, (n + 1))
        elif (not (xa_ref_ctr_elems(u, tnames) is None)):
            return xa_ref_rec_cyc_walk(xa_append_fast(xa_ref_ctr_elems(u, tnames), rest), start, seen, ratab, ctab, tnames, (n + 1))
        elif ((h is None) or (not (xa_sb_has_p(h, seen) is None))):
            return xa_ref_rec_cyc_walk(rest, start, seen, ratab, ctab, tnames, (n + 1))
        else:
            rt = xa_rec_refine_target(u, ratab)
            ct = (xa_sb_get_val(h, ctab) if symbolp(u) else None)
            nxt = ([rt] if (not (rt is None)) else ([ct] if (not (ct is None)) else None))
            return xa_ref_rec_cyc_walk(xa_append_fast(nxt, rest), start, xa_avl_put(h, True, seen), ratab, ctab, tnames, (n + 1))

# True when the plain alias chain from `nm` (`(type L2 L)`, at most 16 hops) passes through the alias `start`.
def xa_ref_rec_chain_hit_p(nm, start, ratab, n):
    e = xa_sb_get_val(nm, ratab)
    if ((n > 16) or (e is None) or (symbolp(e) is None)):
        return None
    elif al_equal(xa_ref_low(e), start):
        return True
    else:
        return xa_ref_rec_chain_hit_p(xa_ref_low(e), start, ratab, (n + 1))

# Rejects a record alias whose field spec predicates name a record alias (`rset`), itself included: each use expands
# those specs, so `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` re-entered `L` and overflowed
# alien-eval's stack under `--check-contracts`. A refined alias stays nameable there (`(let (((z Even) p)) t)` checks
# `Even`), and a refined alias's predicate may name neither kind (`xa-ref-chk-no-self`), so no cycle runs through one.
# The specs are read through container key and element types and nested records too (`xa-ref-spec-leaves`): `(:v (vec
# (i64 p (let (((r L) ...)) t))))` slipped past, and `rset` carries every container alias that reaches a record alias.
def xa_ref_chk_rec_self(forms, rset, tn):
    if ((forms is None) or (rset is None)):
        return True
    elif al_truthy(xa_ref_rec_alias_form_p(head(forms))):
        f = head(forms)
        hit = xa_ref_rec_self_hit(xa_ref_spec_leaves([nth(2, f)], tn, None), rset, tn, xa_ref_hdr_tpset(nth(1, f)))
        if (hit is None):
            return xa_ref_chk_rec_self(tail(forms), rset, tn)
        else:
            raise RuntimeError(("Type error: refinement predicate of " + (xa_ref_type_form_name(nth(1, f)) + (" may not name the refined type alias " + hit))))
    else:
        return xa_ref_chk_rec_self(tail(forms), rset, tn)

# First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
# binder exempted (`xa-ref-names-alias-loop`), or nil.
def xa_ref_rec_self_hit(ts, rset, tn, tps):
    if (ts is None):
        return None
    elif al_equal(xa_ref_spec_kind(head(ts), tn, tps), 2):
        hit = xa_ref_names_alias_loop(tail(tail(head(ts))), rset, xa_ref_low(nth(1, head(ts))))
        if (hit is None):
            return xa_ref_rec_self_hit(tail(ts), rset, tn, tps)
        else:
            return hit
    else:
        return xa_ref_rec_self_hit(tail(ts), rset, tn, tps)

# Rewrites one `impl` member definition. Parameter refinements are desugared exactly as on a
# top-level definition. A refined RETURN becomes a leading `ensures` instead of the `(T pred)` return slot:
# the slot changes the member's declared return type, which both the trait/impl signature comparison and
# the type-alias expander read verbatim (`-> Port` would turn into the type application `(Port pred)`),
# while an `ensures` leaves the declared type byte-identical and reaches the same contract lowering. So
# `(impl (HasPort Svc) (def get-port ((x Svc)) -> Port ...))` enforces `Port` under `--check-contracts`
# exactly as the same definition does at top level. `ctps` holds the type parameters of the enclosing
# parameterized impl, which a member's `(x a)` names as surely as its own generic header. Writes into refined
# containers in the body get their element checks (`xa-ref-wr-body`).
def xa_ref_rw_member_def(f, rtab, tnames, ctps):
    hdr = nth(1, f)
    tps = (nth(2, xa_parse_fn_hdr(hdr, "Function error")) if pairp(hdr) else None)
    tpset = xa_str_list_to_avl(tps, ctps)
    ctx = (xa_ref_low(head(f)) + (" " + str(xa_def_hdr_name(hdr))))
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    _hy = xa_ref_hy_chk_def(nth(2, f), sig, rtab, tnames, tpset, ctx)
    nps = xa_ref_rw_binders(nth(2, f), rtab, tnames, tpset, ctx, None)
    hasret = nth(0, sig)
    rawret = (nth(1, sig) if al_truthy(hasret) else None)
    isvals = (xa_ref_values_ret_p(rawret) if al_truthy(hasret) else None)
    vr = (
        xa_ref_rw_values_slots(tail(rawret), 0, rtab, tnames, tpset, ctx, None, None)
        if al_truthy(isvals)
        else None
    )
    nr = (
        xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx)
        if (al_truthy(hasret) and (isvals is None))
        else None
    )
    refined = (
        (
            (
                (
                    (al_equal(xa_list_len(nr), 2) if al_truthy(xa_asm_proper_list_p(nr)) else None)
                    if pairp(nr)
                    else None
                )
                if (al_equal(nr, rawret) is None)
                else None
            )
            if (isvals is None)
            else None
        )
        if al_truthy(hasret)
        else None
    )
    wbody = xa_ref_wr_body(nth(4, sig), nth(2, f), rtab, tnames, tpset, ctx)
    body = (xa_append_fast(tail(vr), wbody) if (al_truthy(isvals) and (not (tail(vr) is None))) else (cons([sym("ensures"), nth(1, nr)], wbody) if al_truthy(refined) else wbody))
    withcap = (cons(nth(3, sig), body) if al_truthy(nth(2, sig)) else body)
    nret = (head(vr) if al_truthy(isvals) else (head(nr) if al_truthy(refined) else rawret))
    nrest = (cons(sym("->"), cons(nret, withcap)) if al_truthy(hasret) else withcap)
    return cons(head(f), cons(hdr, cons(nps, nrest)))

# Rewrites the member definitions of an `impl` body, so an `impl` method carries the same synthesized contracts a
# top-level definition does, parameters and return alike.
def xa_ref_rw_members(f, rtab, tnames, ctps, acc):
    if (f is None):
        return reverse(acc)
    else:
        m = head(f)
        return xa_ref_rw_members(tail(f), rtab, tnames, ctps, cons(
            (
                xa_ref_rw_member_def(m, rtab, tnames, ctps)
                if (pairp(m) and
                    symbolp(head(m)) and
                    al_truthy(xa_ref_def_head_p(xa_ref_low(head(m)))) and
                    pairp(tail(m)) and
                    pairp(tail(tail(m))))
                else m
            ),
            acc
        ))

# Rewrites a `trait` for its lowering, which reads two-element `(x T)` parameters only: in a default `(def m ...)` and
# a required `(m ((x T) ...) -> R ...)` method alike, each refined parameter keeps its base type and its refinement
# becomes a `(requires pred)` clause, and a refined return its base type plus an `(ensures pred)` clause, ahead of the
# method's own contracts. The lowering carries those clauses onto every impl of the method, overriding or inheriting,
# and compares each impl signature with the base types: a required method kept its refinements in the signature (an
# impl typed `i64` failed "must have type (i64 p (> p 0))", a refined alias `Even` was silently dropped), and a default
# method's refined parameter became the three-element entry the trait parser rejects.
def xa_ref_rw_trait(f, rtab, tnames, ctps):
    return cons(head(f), cons(nth(1, f), xa_ref_rw_trait_ms(xa_ref_tail(2, f), rtab, tnames, ctps, None)))

# Rewrites each member of a trait body (`xa-ref-rw-trait`); a `:super <spec>` clause and any other entry stay verbatim.
def xa_ref_rw_trait_ms(ms, rtab, tnames, ctps, acc):
    if (pairp(ms) is None):
        return xa_rev_prepend(acc, ms)
    elif (al_equal(xa_ref_low2(head(ms)), ":super") and pairp(tail(ms))):
        return xa_ref_rw_trait_ms(tail(tail(ms)), rtab, tnames, ctps, cons(nth(1, ms), cons(head(ms), acc)))
    elif (pairp(head(ms)) and
        symbolp(head(head(ms))) and
        al_truthy(xa_ref_def_head_p(xa_ref_low(head(head(ms))))) and
        pairp(tail(head(ms))) and
        pairp(tail(tail(head(ms))))):
        return xa_ref_rw_trait_ms(tail(ms), rtab, tnames, ctps, cons(xa_ref_rw_trait_def(head(ms), rtab, tnames, ctps), acc))
    elif al_truthy(xa_ref_req_method_p(head(ms))):
        return xa_ref_rw_trait_ms(tail(ms), rtab, tnames, ctps, cons(xa_ref_rw_trait_sig(head(ms), rtab, tnames, ctps), acc))
    else:
        return xa_ref_rw_trait_ms(tail(ms), rtab, tnames, ctps, cons(head(ms), acc))

# One default `(def m ((x T) ...) -> R [!cap] body ...)` of a trait with its refinements lowered into leading contract
# clauses, which the trait parser reads as the method's own contracts (`xa-ref-rw-trait`).
def xa_ref_rw_trait_def(f, rtab, tnames, ctps):
    hdr = nth(1, f)
    tps = (nth(2, xa_parse_fn_hdr(hdr, "Function error")) if pairp(hdr) else None)
    tpset = xa_str_list_to_avl(tps, ctps)
    ctx = (xa_ref_low(head(f)) + (" " + str(xa_def_hdr_name(hdr))))
    sig = xa_split_defun_sig(xa_ref_tail(3, f))
    _hy = xa_ref_hy_chk_def(nth(2, f), sig, rtab, tnames, tpset, ctx)
    pr = xa_ref_trait_params(nth(2, f), rtab, tnames, tpset, ctx, None, None)
    rr = (xa_ref_trait_ret(nth(1, sig), rtab, tnames, tpset, ctx) if al_truthy(nth(0, sig)) else None)
    body = xa_append_fast(tail(pr), xa_append_fast(tail(rr), nth(4, sig)))
    withcap = (cons(nth(3, sig), body) if al_truthy(nth(2, sig)) else body)
    nrest = (
        cons(sym("->"), cons((nth(1, sig) if (rr is None) else head(rr)), withcap))
        if al_truthy(nth(0, sig))
        else withcap
    )
    return cons(head(f), cons(hdr, cons(head(pr), nrest)))

# One required `(m ((x T) ...) -> R [!cap] contract ...)` method of a trait with its refinements lowered into contract
# clauses ahead of its own (`xa-ref-rw-trait`), after the hygiene check those clauses need: in every impl they are
# carried onto, the trait's parameters are in scope of each `requires` and `result` too of each `ensures`.
def xa_ref_rw_trait_sig(m, rtab, tnames, ctps):
    ctx = ("method " + xa_ref_low(head(m)))
    sp = xa_ref_sig_parts(m)
    _hy = xa_ref_hy_chk_def(nth(1, m), [True, nth(0, sp)], rtab, tnames, ctps, ctx)
    pr = xa_ref_trait_params(nth(1, m), rtab, tnames, ctps, ctx, None, None)
    rr = xa_ref_trait_ret(nth(0, sp), rtab, tnames, ctps, ctx)
    ctrs = xa_append_fast(tail(pr), xa_append_fast(tail(rr), nth(3, sp)))
    tail_2 = (cons(nth(2, sp), ctrs) if al_truthy(nth(1, sp)) else ctrs)
    return cons(
        head(m),
        cons(head(pr), cons(nth(2, m), cons((nth(0, sp) if (rr is None) else head(rr)), tail_2)))
    )

# The parameters of a trait method with every refined two-element `(x T)` entry at its base type, consed onto one
# `(requires pred)` clause per refined entry in order; any other entry stays verbatim for the trait parser.
def xa_ref_trait_params(ps, rtab, tnames, tpset, ctx, pacc, racc):
    if (pairp(ps) is None):
        return cons(xa_rev_prepend(pacc, ps), reverse(racc))
    else:
        p = head(ps)
        r = (
            xa_ref_type_pred(nth(1, p), head(p), rtab, tnames, tpset, ctx)
            if (pairp(p) and
                al_truthy(xa_asm_proper_list_p(p)) and
                symbolp(head(p)) and
                (not (head(p) is None)) and
                pairp(tail(p)) and
                (tail(tail(p)) is None))
            else None
        )
        if (r is None):
            return xa_ref_trait_params(tail(ps), rtab, tnames, tpset, ctx, cons(p, pacc), racc)
        else:
            return xa_ref_trait_params(tail(ps), rtab, tnames, tpset, ctx, cons([head(p), head(r)], pacc), cons([sym("requires"), tail(r)], racc))

# Base type and `(ensures pred)` clauses of a refined trait method return, exactly as `xa-ref-rw-ret` rewrites it (a
# refined alias, an inline spec, a nullable `(? T)`, or a two-element `(Alias pred)` over a refined alias) and as
# `xa-ref-rw-values-slots` rewrites each slot of a multi-value `(values T0 T1 ...)` return, or nil when it carries none:
# a plain two-element `(T pred)` return stays in the signature, where the trait lowering compares it as written.
def xa_ref_trait_ret(rawret, rtab, tnames, tpset, ctx):
    if al_truthy(xa_ref_values_ret_p(rawret)):
        vr = xa_ref_rw_values_slots(tail(rawret), 0, rtab, tnames, tpset, ctx, None, None)
        if (tail(vr) is None):
            return None
        else:
            return vr
    else:
        nr = xa_ref_rw_ret(rawret, rtab, tnames, tpset, ctx)
        if ((al_equal(nr, rawret) is None) and
            pairp(nr) and
            al_truthy(xa_asm_proper_list_p(nr)) and
            al_equal(xa_list_len(nr), 2)):
            return cons(head(nr), [[sym("ensures"), nth(1, nr)]])
        else:
            return None

# Lowercased names of the unit's own REFINED `(type Name (Base b pred ...))` aliases, read from the RAW
# forms. The desugaring rewrites each into a plain `(type Name Base)`, so the interface writer has no other
# way to tell a published refined alias apart from a plain one.
def xa_ref_refined_names(forms):
    return xa_ref_refined_names_loop(forms, xa_ref_collect_tnames(forms, None), None)

# Worker of `xa-ref-refined-names` with the unit's declared type names resolved once.
def xa_ref_refined_names_loop(forms, tnames, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(xa_ref_low(head(f)), "type") and
            al_truthy(xa_asm_proper_list_p(f)) and
            al_equal(xa_list_len(f), 3) and
            al_equal(xa_ref_spec_kind(nth(2, f), tnames, xa_ref_hdr_tpset(nth(1, f))), 2)):
            return xa_ref_refined_names_loop(tail(forms), tnames, cons(string_downcase(nth(0, xa_parse_type_hdr(nth(1, f), "Type error"))), acc))
        else:
            return xa_ref_refined_names_loop(tail(forms), tnames, acc)

# Desugars every refinement type alias, refined parameter, return and struct/ADT field of a unit into the
# inline refinement slots the rest of the pipeline already lowers, before type-alias expansion and therefore
# before contract lowering. Idempotent: a desugared unit declares no refined alias and is returned unchanged.
def xa_ref_desugar(forms):
    return xa_ref_desugar_if(forms, None)

# Lowers every refined `lambda` nested in an alias predicate once, up front, so each expansion carries the checks
# the lambda pass gives any other lambda. The guards a refined `lambda` binder synthesizes are never walked again,
# so such an inner refinement went unchecked at -O1 and reached the -O2 pre-checks as a malformed parameter.
def xa_ref_lower_lams(names, src, tnames, acc):
    if (names is None):
        return acc
    else:
        return xa_ref_lower_lams(tail(names), src, tnames, xa_avl_put(head(names), xa_ref_lower_lvs(xa_sb_get_val(head(names), src), tnames, None), acc))

# `xa-ref-lower-lams` over the `(binder . predicates)` levels of one resolved alias.
def xa_ref_lower_lvs(lvs, tnames, acc):
    if (lvs is None):
        return reverse(acc)
    else:
        return xa_ref_lower_lvs(tail(lvs), tnames, cons(cons(head(head(lvs)), xa_ref_lam_eval(tail(head(lvs)), None, tnames, None, None, None)), acc))

# The record alias table with the field spec predicates of every record lowered up front, as `xa-ref-lower-lams` lowers
# a refined alias's, a generic alias's under its own type parameters. The lambda pass synthesizes a `let`, `bind` or
# `lambda` binder's record check from this table and never walks that check again, so `(let (((z Even) p)) t)` or a
# refined `lambda` in a record alias's field spec waived `Even` on such a binder. The definition contracts read the
# table as written: the lambda pass walks them afterwards. A record alias's predicates name no record alias and no
# container alias that reaches one (`xa-ref-chk-rec-self`), so `rtab1`, the lowered refined aliases with the lowered
# container alias table (`xa-ref-lower-ctab`), is all they need: lowered without the container table, a field spec's
# `(let (((v Evens) ...)) t)` checked no element of `v`.
def xa_ref_lower_ratab(ks, ratab, rtab1, tnames, acc):
    if (ks is None):
        return acc
    else:
        e = xa_sb_get_val(head(ks), ratab)
        return xa_ref_lower_ratab(tail(ks), ratab, rtab1, tnames, xa_avl_put(
            head(ks),
            (xa_ref_lower_rec(e, rtab1, tnames, None) if al_truthy(xa_rec_type_p(e)) else ([
                nth(0, e),
                nth(1, e),
                xa_ref_lower_rec(nth(2, e), rtab1, tnames, xa_str_list_to_avl(nth(1, e), None))
            ] if (al_truthy(xa_rec_palias_p(e)) and al_truthy(xa_rec_type_p(nth(2, e)))) else e)),
            acc
        ))

# A record or container type with every refinement spec among its field and element types, at any depth and under
# `(? ...)`, lowered by the lambda pass under the spec's own scope; every other type is kept as it is (`xa-rec-strip-ref`
# shape).
def xa_ref_lower_rec(typ, rtab, tnames, tps):
    uw = xa_ref_unwrap_opt(typ, 0)
    return xa_ref_rewrap_opt(xa_ref_lower_rec_core(head(uw), rtab, tnames, tps), tail(uw))

# `xa-ref-lower-rec` of a type with its `(? ...)` wrappers already peeled: a record's field types and a container's
# type arguments are lowered in turn, so a spec inside `(:v (vec (i64 p (let (((z Even) p)) t))))` is lowered too
# (left as written, a `let` or `lambda` binder typed with such a record alias waived `Even`).
def xa_ref_lower_rec_core(typ, rtab, tnames, tps):
    if al_truthy(xa_rec_type_p(typ)):
        return cons(head(typ), xa_ref_lower_rec_items(tail(typ), rtab, tnames, tps, None))
    elif (not (xa_ref_ctr_parts(typ, tnames) is None)):
        return cons(head(typ), xa_ref_lower_rec_list(tail(typ), rtab, tnames, tps, None))
    elif al_equal(xa_ref_spec_kind(typ, tnames, tps), 2):
        return cons(head(typ), cons(nth(1, typ), xa_ref_lam_eval(tail(tail(typ)), rtab, tnames, tps, None, None)))
    else:
        return typ

# `xa-ref-lower-rec` over each type argument of a container annotation (a length index is kept as it is).
def xa_ref_lower_rec_list(xs, rtab, tnames, tps, acc):
    if (pairp(xs) is None):
        return xa_rev_prepend(acc, xs)
    else:
        return xa_ref_lower_rec_list(tail(xs), rtab, tnames, tps, cons(xa_ref_lower_rec(head(xs), rtab, tnames, tps), acc))

# Lowers the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
def xa_ref_lower_rec_items(items, rtab, tnames, tps, acc):
    if (pairp(items) is None):
        return xa_rev_prepend(acc, items)
    elif al_truthy(xa_rec_sym_is_p(head(items), "&open")):
        return xa_rev_prepend(acc, items)
    elif (pairp(head(items)) and
        al_truthy(xa_asm_proper_list_p(head(items))) and
        al_equal(xa_list_len(head(items)), 2)):
        return xa_ref_lower_rec_items(tail(items), rtab, tnames, tps, cons([head(head(items)), xa_ref_lower_rec(nth(1, head(items)), rtab, tnames, tps)], acc))
    elif (pairp(head(items)) and
        al_truthy(xa_asm_proper_list_p(head(items))) and
        al_equal(xa_list_len(head(items)), 3)):
        return xa_ref_lower_rec_items(tail(items), rtab, tnames, tps, cons(
            [head(head(items)), nth(1, head(items)), xa_ref_lower_rec(nth(2, head(items)), rtab, tnames, tps)],
            acc
        ))
    else:
        return xa_ref_lower_rec_items(tail(items), rtab, tnames, tps, cons(head(items), acc))

# Audits the field specs of every record alias declaration under the alias's own scope, as alien-eval walks its
# declarations (`xae-t12-sc-push-decl`): each refined `let`, `bind` or `lambda` nested in them takes the hygiene and
# type-parameter checks (`xa-ref-hy-walk`), so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0))) p)) t)))))`
# fails at its declaration, as the same spec in a generic definition does, and not only where `(R (list i64))` expands
# it. `tn` carries no record alias table, so a field naming another record alias is left to that alias's own audit.
def xa_ref_chk_rec_decls(forms, rtab, tn):
    if (forms is None):
        return True
    elif al_truthy(xa_ref_rec_alias_form_p(head(forms))):
        _w = xa_ref_hy_walk(xa_ref_hy_push_spec(nth(2, head(forms)), cons(None, xa_ref_hdr_tpset(nth(1, head(forms)))), tn, None), rtab, tn)
        return xa_ref_chk_rec_decls(tail(forms), rtab, tn)
    else:
        return xa_ref_chk_rec_decls(tail(forms), rtab, tn)

# Rejects an exported refined alias whose predicate reaches a name its module keeps private. The predicate is
# expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
# over a `def-` helper `even-p` compiled yet left `geo/Even` unusable everywhere outside `geo`. An exported record or
# container alias takes the same check over the field and element specs its uses expand (`xa-ref-chk-exported-recs`).
def xa_ref_chk_exported(forms, names, rtab, tn):
    pm = nth(1, xa_mod_find_privmeta(forms, None, None, None, None))
    if (pm is None):
        return True
    else:
        return (
            xa_ref_chk_exported_recs(forms, rtab, tn, pm)
            if al_truthy(xa_ref_chk_exported_loop(names, rtab, pm))
            else None
        )

# Worker of `xa-ref-chk-exported` over the unit's alias names; a top-level or private alias is exempt.
def xa_ref_chk_exported_loop(names, rtab, pm):
    if (names is None):
        return True
    else:
        nm = string_downcase(head(names))
        sl = xa_mod_last_slash(nm, 0, -1)
        hit = (
            None
            if ((sl < 0) or (not (xa_mod_priv_hit(nm, pm) is None)))
            else xa_ref_priv_hit([xa_sb_get_val(head(names), rtab)], pm)
        )
        if (hit is None):
            return xa_ref_chk_exported_loop(tail(names), rtab, pm)
        else:
            return xa_ref_exported_err(nm, hit)

# Raises the diagnostic for exported alias `nm` reaching the private `(name . module)` symbol `hit`.
def xa_ref_exported_err(nm, hit):
    pn = head(hit)
    psl = xa_mod_last_slash(pn, 0, -1)
    mem = (pn if (psl < 0) else al_sub(pn, (psl + 1), al_len(pn)))
    raise RuntimeError(("Module error: exported refined type alias " + (nm + (" calls private symbol " + (mem + (" of module " + (tail(hit) + ("; export " + (mem + " or keep the alias private")))))))))

# Rejects an exported record alias or container alias whose field or element specs reach a name its module keeps private
# (`xa-ref-rec-reach`), as `xa-ref-chk-exported-loop` rejects a refined alias: every use outside the module expands
# them, so `(type Cfg (record (:port (i64 p (pos-p p)))))` over a `def-` helper `pos-p` failed "symbol pos-p is not
# exported" in every single-unit build while `--xao-cache` and alien-eval called the private helper from outside the
# module, and an exported `(type Evens (vec PrivEven))` or `(:v (vec PrivEven))` field went unaudited.
def xa_ref_chk_exported_recs(forms, rtab, tn, pm):
    if (forms is None):
        return True
    elif (al_truthy(xa_ref_rec_alias_form_p(head(forms))) or
        al_truthy(xa_ref_ctr_alias_form_p(head(forms), rtab))):
        f = head(forms)
        nm = xa_ref_type_form_name(nth(1, f))
        hit = (
            None
            if ((xa_mod_last_slash(nm, 0, -1) < 0) or (not (xa_mod_priv_hit(nm, pm) is None)))
            else xa_ref_priv_hit(xa_ref_rec_reach([nth(2, f)], None, rtab, tn, xa_ref_hdr_tpset(nth(1, f)), None, 0), pm)
        )
        if (hit is None):
            return xa_ref_chk_exported_recs(tail(forms), rtab, tn, pm)
        else:
            return xa_ref_exported_err(nm, hit)
    else:
        return xa_ref_chk_exported_recs(tail(forms), rtab, tn, pm)

# True for a `(type Name T)` declaration of a container alias the table of `rtab` keeps (`xa-ref-collect-ctr-aliases`).
def xa_ref_ctr_alias_form_p(f, rtab):
    return (
        (
            (
                (
                    (
                        al_equal(xa_list_len(f), 3) and
                        (
                            symbolp(nth(1, f)) and
                            (
                                al_bool((not (nth(1, f) is None))) and
                                al_bool((not (xa_sb_get_val(xa_ref_low(nth(1, f)), xa_sb_get_val(" ?ctralias", rtab)) is None)))
                            )
                        )
                    )
                    if al_truthy(xa_asm_proper_list_p(f))
                    else None
                )
                if al_equal(xa_ref_low2(head(f)), "type")
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# The code a record or container type's check expands, as a list of predicate trees: the predicates of each refinement
# spec among its field, key and element types plus the levels of its refined alias base, the levels of each refined
# alias field type, and those of every record alias (`xa-rec-refine-target`) and container alias a field or element
# names, each alias expanded once (at most 512 steps); a container's key and element types are read in turn.
def xa_ref_rec_reach(todo, seen, rtab, tn, tps, acc, n):
    if ((todo is None) or (n > 512)):
        return acc
    else:
        u = head(xa_ref_unwrap_opt(head(todo), 0))
        rt = (
            None
            if al_truthy(xa_rec_type_p(u))
            else xa_rec_refine_target(u, xa_sb_get_val(" ?recalias", rtab))
        )
        key = xa_ref_low2((head(u) if pairp(u) else u))
        ct = (
            None
            if ((not (rt is None)) or (symbolp(u) is None) or (not (xa_sb_has_p(key, tps) is None)))
            else xa_sb_get_val(key, xa_sb_get_val(" ?ctralias", rtab))
        )
        if (al_truthy(xa_rec_type_p(u)) or (not (xa_ref_ctr_elems(u, tn) is None))):
            return xa_ref_rec_reach(xa_append_fast(xa_ref_type_kids(u, tn), tail(todo)), seen, rtab, tn, tps, acc, (n + 1))
        elif (((not (rt is None)) or (not (ct is None))) and (not (xa_sb_has_p(key, seen) is None))):
            return xa_ref_rec_reach(tail(todo), seen, rtab, tn, tps, acc, (n + 1))
        elif (not (rt is None)):
            return xa_ref_rec_reach(xa_append_fast(xa_ref_rec_leaves([rt], None), tail(todo)), xa_avl_put(key, True, seen), rtab, tn, tps, acc, (n + 1))
        elif (not (ct is None)):
            return xa_ref_rec_reach(cons(ct, tail(todo)), xa_avl_put(key, True, seen), rtab, tn, tps, acc, (n + 1))
        elif al_equal(xa_ref_spec_kind(u, tn, tps), 2):
            return xa_ref_rec_reach(tail(todo), seen, rtab, tn, tps, cons(tail(tail(u)), cons(xa_sb_get_val(key, rtab), acc)), (n + 1))
        elif (symbolp(u) and (not (u is None))):
            return xa_ref_rec_reach(tail(todo), seen, rtab, tn, tps, cons(xa_sb_get_val(key, rtab), acc), (n + 1))
        else:
            return xa_ref_rec_reach(tail(todo), seen, rtab, tn, tps, acc, (n + 1))

# First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil.
def xa_ref_priv_hit(stk, pm):
    if (stk is None):
        return None
    else:
        x = head(stk)
        if pairp(x):
            return xa_ref_priv_hit(cons(head(x), cons(tail(x), tail(stk))), pm)
        elif (symbolp(x) and (not (x is None)) and (not (xa_mod_priv_hit(xa_ref_low(x), pm) is None))):
            return xa_mod_priv_hit(xa_ref_low(x), pm)
        else:
            return xa_ref_priv_hit(tail(stk), pm)

# `xa-ref-desugar` seeded with the sibling interface metas `ifm`, so an alias refined in another compilation unit
# keeps its predicate here; a unit with foreign refinement marks always runs the pass, which also validates them.
# Top-level forms are rewritten with the plain tables (`xa-ref-rw-top`); the lambda pass then reads the record aliases
# with their field specs lowered and the record alias table in its type names (`xa-ref-build-tabs`), for the use-site
# walk of those field specs (`xa-ref-hy-push-recal`).
def xa_ref_desugar_if(forms, ifm):
    ft = xa_ref_foreign_tabs(ifm, None, None)
    if ((head(ft) is None) and (tail(ft) is None) and (xa_ref_needs_p(forms) is None)):
        return forms
    else:
        bt = xa_ref_build_tabs(forms, ft, xa_ref_foreign_tnames(ifm, None))
        top = xa_ref_rw_top(forms, nth(0, bt), nth(1, bt), None)
        return xa_mpat_ref_mark(
            xa_ref_ctr_add_helpers(xa_ref_rw_lams(top, nth(2, bt), nth(3, bt), None)),
            nth(0, bt)
        )

# True for the field-spec tail shapes `xa-mac-validate-fields` accepts: nothing, or exactly one refinement
# predicate.
def xa_ref_field_tail_ok_p(tl):
    return (al_bool((tl is None)) or (pairp(tl) and (al_bool((tail(tl) is None)) and pairp(head(tl)))))

# Constructor parameter of one field spec, carrying the field invariant as an inline refinement so the
# generated `make-<T>` gets a `requires` for every refined field.
def xa_ref_mk_param(sp):
    if ((pairp(sp) and pairp(tail(sp))) is None):
        return xa_mac_field_name(sp)
    elif (xa_air_v_param_facts(sp) is None):
        return [head(sp), nth(1, sp)]
    else:
        return [head(sp), nth(1, sp), xa_air_v_param_facts(sp)]

# Accessor return annotation of one field spec: a refined field returns `(T pred)`, which the contract lowering
# turns into an `ensures` over `result`.
def xa_ref_acc_ret(sp):
    p = xa_air_v_param_facts(sp)
    if (p is None):
        return nth(1, sp)
    else:
        return [nth(1, sp), xa_ref_bind_pred(p, head(sp), sym("result"))]

# Updater value parameter of one field spec: a refined field gives `<T>-with-<field>` a `requires` on the new
# value under the updater's own binder name.
def xa_ref_upd_param(sp, vsym):
    p = xa_air_v_param_facts(sp)
    if (p is None):
        return [vsym, nth(1, sp)]
    else:
        return [vsym, nth(1, sp), xa_ref_bind_pred(p, head(sp), vsym)]

# Declared type name inside a `"struct:<name>"` tag, the spelling the encapsulation diagnostic names.
def xa_ref_type_nm(v):
    if (stringp(v) and (al_len(v) >= 7) and al_truthy(string_eq_at(v, 0, "struct:"))):
        return al_sub(v, 7, al_len(v))
    else:
        return v

# Rejects `vec-set` / `put` into a declared struct or ADT value, sealing the forgery hole that let a write
# build a value of a declared type that its constructor would never produce. No caller is exempt: the
# generated updater rebuilds the value through its constructor op instead of storing into it.
def xa_ref_vecset_seal(hn, name):
    raise RuntimeError(("Type error: " + (hn + (" cannot mutate or forge struct/ADT value of type " + (name + ("; use constructor or " + (name + "-with-<field>")))))))

# Declared struct or ADT name of one closed-union member, or nil when the member names no declared type.
def xa_ref_union_mem_nm(m, st0):
    nm = (al_sub(m, 7, al_len(m)) if (stringp(m) and al_truthy(xa_ref_prefix_p(m, "struct:"))) else (nth(1, m) if (pairp(m) and al_equal(head(m), "g") and stringp(nth(1, m))) else None))
    if ((nm is None) or (xa_sb_get_val((" ?typmeta:" + nm), st0) is None)):
        return None
    else:
        return nm

# Node budget of the write-seal type walk, so a pathological type code can never make the seal loop.
def xa_ref_seal_lim():
    return 4096

# Direct children of a union-shaped type code: the member list of a closed union `("or" (m ...))`, both
# sides of the two-sided join `("u" t1 t2)` that `pfold` and friends build, and the inner type of a
# nullable `("?" t)`. Nil for every other type code, which the struct and ADT paths own.
def xa_ref_union_parts(t0):
    if (pairp(t0) is None):
        return None
    elif (al_equal(head(t0), "or") and pairp(tail(t0)) and pairp(nth(1, t0))):
        return nth(1, t0)
    elif (al_equal(head(t0), "u") and pairp(tail(t0))):
        return tail(t0)
    elif (al_equal(head(t0), "?") and pairp(tail(t0))):
        return tail(t0)
    else:
        return None

# Seals the first declared struct or ADT reachable through the union wrappers of a written type, opening
# `("or" ...)`, `("u" t1 t2)` and `("?" ...)` as it goes. A worklist rather than recursion, so a union
# nested inside a union (a `pfold` accumulator joined with an optional, say) is opened to the same depth.
def xa_ref_vecset_seal_stk(stk, hn, st0, n):
    if (stk is None):
        return True
    elif (n > xa_ref_seal_lim()):
        return True
    else:
        m = head(stk)
        nm = xa_ref_union_mem_nm(m, st0)
        if (nm is None):
            return xa_ref_vecset_seal_stk(xa_append_fast(xa_ref_union_parts(m), tail(stk)), hn, st0, (n + 1))
        else:
            return xa_ref_vecset_seal(hn, nm)

# Union entry point of the write seal; a non-union type is left to the struct and ADT paths.
def xa_ref_vecset_or_seal(hn, t0, st0):
    return xa_ref_vecset_seal_stk(xa_ref_union_parts(t0), hn, st0, 0)

# Resolves one `!e` token of an alias body against the substitution map, returning the effect argument the
# instantiation bound to it, or the token unchanged when the alias does not parameterize it.
def xa_ta_sub_eff_tok(x, submap):
    if (symbolp(x) is None):
        return x
    else:
        hit = xa_avl_get(string_downcase(str(x)), submap)
        if (hit is None):
            return x
        else:
            return tail(hit)

# Substitutes effect arguments into every item of an `(!c1 !e ...)` effect list, splicing a list-valued
# argument in place and dropping `!pure` (the empty effect), which may not appear inside an effect list.
def xa_ta_sub_eff_list(xs, submap, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        v = xa_ta_sub_eff_tok(head(xs), submap)
        if (v is None):
            return xa_ta_sub_eff_list(tail(xs), submap, acc)
        elif (symbolp(v) and al_equal(string_downcase(str(v)), "!pure")):
            return xa_ta_sub_eff_list(tail(xs), submap, acc)
        elif (pairp(v) and al_truthy(xa_asm_proper_list_p(v))):
            return xa_ta_sub_eff_list(tail(xs), submap, xa_rev_prepend(v, acc))
        else:
            return xa_ta_sub_eff_list(tail(xs), submap, cons(v, acc))

# Substitutes the instantiated effect arguments into the `eff` slot of a `(fn (A ...) R eff)` inside a type
# alias body, so `(type (Handler !e) (fn (i64) i64 !e))` expands to `(fn (i64) i64 !pure)` at `(Handler !pure)`
# and to `(fn (i64) i64 !io)` at `(Handler !io)`. Without it the alias leaves an out-of-scope `!e` behind,
# which both rejects legitimate parameters and silently casts an effectful callback to a pure one.
def xa_ta_sub_eff(eff, submap):
    if (submap is None):
        return eff
    else:
        r = (xa_ta_sub_eff_tok(eff, submap) if symbolp(eff) else ((lambda l: (sym("!pure") if (l is None) else l))(xa_ta_sub_eff_list(eff, submap, None)) if (pairp(eff) and al_truthy(xa_asm_proper_list_p(eff))) else eff))
        if al_truthy(xa_fn_eff_syntax_p(r)):
            return r
        else:
            raise RuntimeError("Type error: a type alias effect parameter needs an effect argument")

# Fast pre-scan checking whether an expression tree contains any `__xa_contract_assert` or `__xa_contract_check`
# marker. The worklist holds element forms only, so a list tail such as the `(quasiquote ...)` of
# `(list quasiquote (let ...))` is never read as a form and skipped with the marker inside it.
def xa_ref_has_assert_p(stk):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_ref_has_assert_p(tail(stk))
    else:
        x = head(stk)
        rem = tail(stk)
        hd = head(x)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("quasiquote"))):
            return xa_ref_has_assert_p(rem)
        elif (al_eq(hd, sym("__xa_contract_assert")) or al_eq(hd, sym("__xa_contract_check"))):
            return True
        elif (symbolp(hd) and (not (hd is None)) and al_num_eq(xa_ref_lam_head_kind(hd), 1)):
            return xa_ref_has_assert_p(rem)
        else:
            rem1 = xa_ref_lam_push_spine(tail(x), rem)
            return xa_ref_has_assert_p((cons(hd, rem1) if pairp(hd) else rem1))

# Explicit-stack post-order walk lowering every `(__xa_contract_assert pred msg)` marker to an active
# `(if pred nil (__xa_contract_fail msg))` check when `check-p` is non-nil, or erasing it to `nil` otherwise, and
# every `__xa_contract_check` write-check marker through `xa-ref-lower-check`. `elem` marks an element form: only one
# is a quoted datum or a marker, never a list tail.
def xa_ref_lower_assert_ev(x, check_p, elem, kstk):
    if (pairp(x) is None):
        return xa_ref_lower_assert_cont(x, check_p, kstk)
    elif (al_truthy(elem) and
        symbolp(head(x)) and
        al_truthy(xa_str_in(xa_ref_low(head(x)), "quote", "quasiquote"))):
        return xa_ref_lower_assert_cont(x, check_p, kstk)
    else:
        return xa_ref_lower_assert_ev(head(x), check_p, True, cons([0, tail(x), elem], kstk))

# Continuation machine of `xa-ref-lower-assert-ev`, rewriting completed `__xa_contract_assert` and
# `__xa_contract_check` element nodes.
def xa_ref_lower_assert_cont(val, check_p, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        if al_equal(head(fr), 0):
            return xa_ref_lower_assert_ev(nth(1, fr), check_p, None, cons([1, val, nth(2, fr)], rem))
        else:
            node = cons(nth(1, fr), val)
            out = ((
                [sym("if"), nth(1, node), None, [sym("__xa_contract_fail"), nth(2, node)]]
                if al_truthy(check_p)
                else None
            ) if (al_truthy(nth(2, fr)) and
                symbolp(head(node)) and
                al_equal(str(head(node)), "__xa_contract_assert") and
                pairp(tail(node)) and
                pairp(tail(tail(node)))) else (xa_ref_lower_check(node, check_p) if (al_truthy(nth(2, fr)) and
                symbolp(head(node)) and
                al_equal(str(head(node)), "__xa_contract_check") and
                al_truthy(xa_asm_proper_list_p(node)) and
                al_equal(xa_list_len(node), 5)) else node))
            return xa_ref_lower_assert_cont(out, check_p, rem)

# Lowers one `(__xa_contract_check expr var pred msg)` write-check marker: under `--check-contracts` the value is
# bound once to `var` and returned only when `pred` holds, otherwise the marker erases to `expr` itself.
def xa_ref_lower_check(node, check_p):
    if al_truthy(check_p):
        return [
            sym("let"),
            [[nth(2, node), nth(1, node)]],
            [sym("if"), nth(3, node), nth(2, node), [sym("__xa_contract_fail"), nth(4, node)]]
        ]
    else:
        return nth(1, node)

# Entry point lowering `__xa_contract_assert` markers inside `x` only when the fast pre-scan finds one.
def xa_ref_lower_asserts(x, check_p):
    if al_truthy(xa_ref_has_assert_p([x])):
        return xa_ref_lower_assert_ev(x, check_p, True, None)
    else:
        return x

# `xa-ref-lower-asserts` over each expression of a contract clause list (`requires`, `ensures`, `decreases` and the
# inline parameter and return refinements folded into them), in order. A refined typed `let` or `bind` inside a
# contract, or inside an alias predicate a contract carries, leaves its marker there: lowering only the body spliced
# the bare marker into every `--check-contracts` build ("Unbound variable: __xa_contract_assert").
def xa_ref_lower_assert_list(xs, check_p, acc):
    if (pairp(xs) is None):
        return xa_rev_prepend(acc, xs)
    else:
        return xa_ref_lower_assert_list(tail(xs), check_p, cons(xa_ref_lower_asserts(head(xs), check_p), acc))

# Parses a decimal non-negative integer string `s` starting at `idx`, returning the integer value.
def xa_parse_uint_str(s, idx, acc):
    if (idx >= al_len(s)):
        return acc
    else:
        c = (char_code(al_sub(s, idx, (idx + 1))) - 48)
        if ((c >= 0) and (c <= 9)):
            return xa_parse_uint_str(s, (idx + 1), ((acc * 10) + c))
        else:
            return acc

