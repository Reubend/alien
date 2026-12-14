# [Alien pure view (python) | 38 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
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

# Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
def xae_list_tail(x, n: int) -> Any:
    if (not pairp(x)):
        return None
    elif (n <= 0):
        return x
    else:
        return xae_list_tail(tail(x), al_wrap((n - 1)))

# Element `n` of `x`, or nil when `x` is shorter or improper.
def xae_list_nth(x, n: int) -> Any:
    tl = xae_list_tail(x, n)
    if pairp(tl):
        return head(tl)
    else:
        return None

# Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
def xae_bind_names(bs, bnd: XaeStrSet) -> XaeStrSet:
    if (not pairp(bs)):
        return bnd
    else:
        return xae_bind_names(tail(bs), xae_bind_one(xae_bind_name(head(bs)), bnd))

# The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
def xae_bind_name(b) -> Any:
    if (not pairp(b)):
        return None
    else:
        h = head(b)
        if (symbolp(h) and (not (h is None))):
            return h
        elif (pairp(h) and symbolp(head(h)) and (not (head(h) is None))):
            return head(h)
        else:
            return None

# Adds one binder name to `bnd`.
def xae_bind_one(nm, bnd: XaeStrSet) -> XaeStrSet:
    if (nm is None):
        return bnd
    else:
        return map_put(bnd, string_downcase(str(nm)), True)

# Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
def xae_uses_push(xs, bnd: XaeStrSet, stk: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return stk
    else:
        return xae_uses_push(tail(xs), bnd, cons(cons(head(xs), bnd), stk))

# Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
# `case` (its keys are data, and bind nothing).
def xae_uses_clauses(cs, bnd: XaeStrSet, patp: bool, stk: list[Any]) -> list[Any]:
    if (not pairp(cs)):
        return stk
    else:
        return xae_uses_clauses(tail(cs), bnd, patp, (
            lambda c:
                (
                    stk
                    if (not pairp(c))
                    else xae_uses_push(xae_list_tail(c, 1), (xae_sym_set_loop(xae_pat_vars(head(c)), bnd) if al_truthy(patp) else bnd), stk)
                )
        )(head(cs)))

# The variable positions of a match pattern: every element but a constructor head, which names a data variant.
def xae_pat_vars(p) -> Any:
    if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))):
        return xae_list_tail(p, 1)
    else:
        return [p]

# Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
# (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
# the unquoted parts of a quasiquote template do.
def xae_uses_loop(stk: list[Any], acc: XaeStrSet) -> XaeStrSet:
    if (stk is None):
        return acc
    else:
        it = head(stk)
        x = head(it)
        bnd = tail(it)
        rem = tail(stk)
        hn = (xae_top_head(x) if pairp(x) else "")
        if (not pairp(x)):
            return xae_uses_loop(rem, acc)
        elif (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xae_uses_loop(rem, acc)
        elif al_equal(hn, "quasiquote"):
            return xae_uses_loop(xae_uses_unquotes([cons(xae_list_nth(x, 1), 0)], bnd, rem), acc)
        elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            return xae_uses_loop(xae_uses_let(x, hn, bnd, rem), acc)
        elif (al_equal(hn, "lambda") or al_equal(hn, "bind") or al_equal(hn, "mv-let")):
            return xae_uses_loop(xae_uses_push(xae_list_tail(x, (2 if al_equal(hn, "lambda") else 3)), xae_sym_set_loop([xae_list_nth(x, 1)], bnd), (rem if al_equal(hn, "lambda") else xae_uses_push([xae_list_nth(x, 2)], bnd, rem))), acc)
        elif (al_equal(hn, "match") or al_equal(hn, "recv-match")):
            return xae_uses_loop(xae_uses_clauses(xae_list_tail(x, 2), bnd, True, xae_uses_push([xae_list_nth(x, 1)], bnd, rem)), acc)
        elif al_equal(hn, "case"):
            return xae_uses_loop(xae_uses_clauses(xae_list_tail(x, 2), bnd, None, xae_uses_push([xae_list_nth(x, 1)], bnd, rem)), acc)
        elif al_equal(hn, "cond"):
            return xae_uses_loop(xae_uses_cond_clauses(xae_list_tail(x, 1), bnd, rem), acc)
        elif (al_equal(hn, "->>") or al_equal(hn, "->")):
            return xae_uses_loop(xae_uses_steps(xae_list_tail(x, 1), bnd, rem), acc)
        else:
            h = head(x)
            nm = (string_downcase(str(h)) if (symbolp(h) and (not (h is None))) else None)
            acc2 = (acc if ((nm is None) or (nm in bnd)) else map_put(acc, nm, True))
            return xae_uses_loop(xae_uses_push((x if pairp(h) else xae_list_tail(x, 1)), bnd, rem), acc2)

# Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
# it and a `let` or `par-let` initializer only the outer ones.
def xae_uses_let(x, hn: str, bnd: XaeStrSet, rem: list[Any]) -> list[Any]:
    bs = xae_list_nth(x, 1)
    nb = xae_bind_names(bs, bnd)
    return xae_uses_let_inits(bs, al_equal(hn, "let*"), bnd, xae_uses_push(xae_list_tail(x, 2), nb, rem))

# Pushes each initializer of a binding list under the binders in scope for it.
def xae_uses_let_inits(bs, seq: bool, bnd: XaeStrSet, stk: list[Any]) -> list[Any]:
    if (not pairp(bs)):
        return stk
    else:
        return xae_uses_let_inits(tail(bs), seq, (xae_bind_one(xae_bind_name(head(bs)), bnd) if al_truthy(seq) else bnd), xae_uses_push(xae_list_tail(head(bs), 1), bnd, stk))

# Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
def xae_uses_qq_elems(xs, depth: int, stk: list[Any]) -> list[Any]:
    if (xs is None):
        return stk
    elif pairp(xs):
        return xae_uses_qq_elems(tail(xs), depth, cons(cons(head(xs), depth), stk))
    else:
        return cons(cons(xs, depth), stk)

# Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
def xae_uses_unquotes(stk: list[Any], bnd: XaeStrSet, acc: list[Any]) -> list[Any]:
    if (stk is None):
        return acc
    else:
        it = head(stk)
        x = head(it)
        depth = tail(it)
        rem = tail(stk)
        if vecp(x):
            return xae_uses_unquotes(xae_mfl_push_vec(x, al_wrap((al_len(x) - 1)), depth, rem), bnd, acc)
        elif (not pairp(x)):
            return xae_uses_unquotes(rem, bnd, acc)
        else:
            hn = xae_top_head(x)
            args = tail(x)
            unary = (pairp(args) and al_bool((tail(args) is None)))
            if al_equal(hn, "__xa_vec_lit"):
                return xae_uses_unquotes(xae_uses_qq_elems(args, depth, rem), bnd, acc)
            elif (al_truthy(unary) and al_equal(hn, "quasiquote")):
                return xae_uses_unquotes(cons(cons(head(args), al_wrap((depth + 1))), rem), bnd, acc)
            elif (al_truthy(unary) and (al_equal(hn, "unquote") or al_equal(hn, "unquote-splicing"))):
                if al_num_eq(depth, 0):
                    return xae_uses_unquotes(rem, bnd, cons(cons(head(args), bnd), acc))
                else:
                    return xae_uses_unquotes(cons(cons(head(args), al_wrap((depth - 1))), rem), bnd, acc)
            else:
                return xae_uses_unquotes(cons(cons(head(x), depth), cons(cons(args, depth), rem)), bnd, acc)

# Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
def xae_uses_steps(xs, bnd: XaeStrSet, stk: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return stk
    else:
        return xae_uses_steps(tail(xs), bnd, (
            cons(cons([head(xs)], bnd), stk)
            if (symbolp(head(xs)) and (not (head(xs) is None)))
            else cons(cons(head(xs), bnd), stk)
        ))

# Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
def xae_uses_cond_clauses(cs, bnd: XaeStrSet, stk: list[Any]) -> list[Any]:
    if (not pairp(cs)):
        return stk
    else:
        return xae_uses_cond_clauses(tail(cs), bnd, (xae_uses_push(head(cs), bnd, stk) if pairp(head(cs)) else stk))

# Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
# not calls, so the scanner starts after them.
def xae_def_body(rest) -> Any:
    if (not pairp(rest)):
        return None
    elif (symbolp(head(rest)) and al_equal(str(head(rest)), "->")):
        return xae_def_body(xae_list_tail(rest, 2))
    elif al_truthy(xae_eff_form_p(head(rest))):
        return xae_def_body(tail(rest))
    else:
        return rest

# Whether a form is an effect tag (`!io`) or a list of them.
def xae_eff_form_p(x) -> bool:
    if (symbolp(x) and (not (x is None))):
        return xae_bang_name_p(str(x))
    elif (pairp(x) and symbolp(head(x)) and (not (head(x) is None))):
        return xae_bang_name_p(str(head(x)))
    else:
        return None

# Whether a symbol name starts with `!`.
def xae_bang_name_p(s: str) -> bool:
    return (al_bool((al_len(s) > 1)) and al_equal(al_sub(s, 0, 1), "!"))

# Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
def xae_param_names(ps, bnd: XaeStrSet) -> XaeStrSet:
    if (not pairp(ps)):
        return bnd
    else:
        return xae_param_names(tail(ps), (
            lambda p:
                (map_put(bnd, string_downcase(str(p)), True) if (symbolp(p) and (not (p is None))) else (map_put(bnd, string_downcase(str(head(p))), True) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else bnd))
        )(head(ps)))

# Call heads of one module-body form (the compiler's `xa-mod-form-uses`): a definition's body under its parameter
# names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
def xae_form_uses(f, acc: XaeStrSet) -> XaeStrSet:
    hn = xae_top_head(f)
    if (al_equal(hn, "import") or al_equal(hn, "export") or al_equal(hn, "type")):
        return acc
    elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
        return xae_uses_loop(xae_uses_specs(xae_list_tail(f, 2), {}, None), acc)
    elif al_equal(hn, "data"):
        return xae_uses_loop(xae_uses_variant_specs(xae_list_tail(f, 2), None), acc)
    elif al_equal(hn, "trait"):
        return xae_trait_uses(xae_list_tail(f, 2), acc)
    elif (al_equal(hn, "defmacro") and pairp(tail(f))):
        return xae_sym_set_loop([xae_list_tail(f, 2)], acc)
    elif ((al_equal(hn, "def") or
            al_equal(hn, "def-") or
            al_equal(hn, "defun") or
            al_equal(hn, "defun-local")) and
        pairp(tail(f))):
        bnd = xae_param_names(xae_list_nth(f, 2), {})
        return xae_uses_loop(xae_uses_push(xae_def_body(xae_list_tail(f, 3)), bnd, xae_uses_specs(xae_list_nth(f, 2), bnd, None)), acc)
    elif (al_equal(hn, "impl") and pairp(tail(f))):
        return xae_mod_impl_uses(xae_list_tail(f, 2), acc)
    else:
        return xae_uses_loop([cons(f, {})], acc)

# Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
def xae_uses_specs(ps, bnd: XaeStrSet, stk: list[Any]) -> list[Any]:
    if (not pairp(ps)):
        return stk
    else:
        return xae_uses_specs(tail(ps), bnd, (xae_uses_push(xae_list_tail(head(ps), 2), bnd, stk) if pairp(head(ps)) else stk))

# Pushes the refinement predicates of every variant's fields in a `data` declaration.
def xae_uses_variant_specs(vs, stk: list[Any]) -> list[Any]:
    if (not pairp(vs)):
        return stk
    else:
        return xae_uses_variant_specs(tail(vs), (xae_uses_specs(xae_list_tail(head(vs), 1), {}, stk) if pairp(head(vs)) else stk))

# Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
def xae_trait_uses(ms, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(ms)):
        return acc
    else:
        return xae_trait_uses(tail(ms), (
            xae_form_uses(head(ms), acc)
            if (pairp(head(ms)) and
                symbolp(head(head(ms))) and
                al_truthy((
                    lambda h:
                        (
                            al_equal(h, "def") or
                            (al_equal(h, "def-") or (al_equal(h, "defun") or al_equal(h, "defun-local")))
                        )
                )(string_downcase(str(head(head(ms)))))))
            else acc
        ))

# Call heads of an impl block's method definitions.
def xae_mod_impl_uses(ms, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(ms)):
        return acc
    else:
        return xae_mod_impl_uses(tail(ms), (xae_form_uses(head(ms), acc) if pairp(head(ms)) else acc))

# Call heads of a whole module body.
def xae_mod_body_uses(body, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(body)):
        return acc
    else:
        return xae_mod_body_uses(tail(body), xae_form_uses(head(body), acc))

# Lowercase method names of the `(trait ...)` forms in a module body, as a set.
def xae_mod_own_trait_methods(body, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(body)):
        return acc
    else:
        return xae_mod_own_trait_methods(tail(body), (
            xae_mod_spec_head_set(xae_list_tail(head(body), 2), None, acc)
            if al_equal(xae_top_head(head(body)), "trait")
            else acc
        ))

# Method names a trait body declares: a signature names itself by its head, a default method by the name after
# `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
def xae_mod_spec_head_set(ms, skip: bool, acc: XaeStrSet) -> XaeStrSet:
    if (not pairp(ms)):
        return acc
    else:
        x = head(ms)
        kw = ((xae_kw_name_p(str(x)) if (not (x is None)) else None) if symbolp(x) else None)
        nm = (None if (al_truthy(skip) or al_truthy(kw)) else xae_trait_elem_name(x))
        return xae_mod_spec_head_set(tail(ms), kw, (acc if (nm is None) else map_put(acc, string_downcase(str(nm)), True)))

# Method name of one trait body element, or nil when it declares none.
def xae_trait_elem_name(x) -> Any:
    if (not pairp(x)):
        return None
    elif (not symbolp(head(x))):
        return None
    elif al_truthy((
        lambda h:
            (
                al_equal(h, "def") or
                (al_equal(h, "def-") or (al_equal(h, "defun") or al_equal(h, "defun-local")))
            )
    )(string_downcase(str(head(x))))):
        hdr = xae_list_nth(x, 1)
        if pairp(hdr):
            return head(hdr)
        else:
            return hdr
    elif (string_find(str(head(x)), "/", 0) >= 0):
        return None
    else:
        return head(x)

# Whether a symbol name is a keyword (`:super`).
def xae_kw_name_p(s: str) -> bool:
    return (al_bool((al_len(s) > 1)) and al_equal(al_sub(s, 0, 1), ":"))

# Adds each name of `ks` the body calls to `acc` as `name -> "<what> in module <mname>"`, skipping its own trait
# methods (`own`); `pfx` is nil for the body's own definitions and macros or the module an import binds `ks` from.
def xae_mod_scope_binds(ks: XaeStrList, own: XaeStrSet, uses: XaeStrSet, pfx, mname: str, acc: XaeStrMap) -> XaeStrMap:
    if (ks is None):
        return acc
    else:
        return xae_mod_scope_binds(tail(ks), own, uses, pfx, mname, (
            acc
            if ((head(ks) in own) or (not (head(ks) in uses)))
            else map_put(acc, head(ks), ((("the definition of " + head(ks)) if (pfx is None) else ("imported " + pfx + "/" + head(ks))) + " in module " + mname))
        ))

# Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
# export when there is neither `:as` nor `:only`) to `acc` through `xae-mod-scope-binds`.
def xae_mod_import_binds(body, modmap: dict[str, list[Any]], uses: XaeStrSet, mname: str, acc: XaeStrMap) -> XaeStrMap:
    if (not pairp(body)):
        return acc
    else:
        f = head(body)
        tname = (
            string_downcase(str(head(tail(f))))
            if (al_equal(xae_top_head(f), "import") and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None)))
            else None
        )
        mrec = (None if (tname is None) else modmap.get(tname))
        opts = (
            None
            if (mrec is None)
            else xae_mod_parse_imp_opts(tail(tail(f)), tname, al_at(mrec, 0), None, {}, None)
        )
        ks = (
            None
            if ((opts is None) or (not (al_at(opts, 0) is None)))
            else map_keys((al_at(opts, 1) if al_truthy(al_at(opts, 2)) else al_at(mrec, 0)))
        )
        return xae_mod_import_binds(tail(body), modmap, uses, mname, xae_mod_scope_binds(ks, {}, uses, tname, mname, acc))

# Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
# `name -> "<what> in module <m>"` for the trait-method capture checks.
def xae_mod_scope_binds_all(forms, modmap: dict[str, list[Any]], acc: XaeStrMap) -> XaeStrMap:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        mname = (
            string_downcase(str(head(tail(f))))
            if (al_equal(xae_top_head(f), "module") and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None)))
            else None
        )
        mrec = (None if (mname is None) else modmap.get(mname))
        body = (None if (mrec is None) else tail(tail(f)))
        uses = ({} if (mrec is None) else xae_mod_body_uses(body, {}))
        return xae_mod_scope_binds_all(tail(forms), modmap, (
            acc
            if (mrec is None)
            else xae_mod_import_binds(body, modmap, uses, mname, xae_mod_scope_binds(map_keys(al_at(mrec, 1)), xae_mod_own_trait_methods(body, {}), uses, None, mname, acc))
        ))

# First `(method . trait)` of the top-level traits of `forms` whose method name is a key of `binds`, or nil.
def xae_mod_trait_bind_hit(forms, binds: XaeStrMap) -> Any:
    if (not pairp(forms)):
        return None
    else:
        f = xae_unwrap_mod_top(head(forms))
        hit = (
            xae_trait_macro_hit_ms(tail(tail(f)), string_downcase(str(head(head(tail(f))))), binds)
            if (al_equal(xae_top_head(f), "trait") and
                pairp(tail(f)) and
                pairp(head(tail(f))) and
                symbolp(head(head(tail(f)))))
            else None
        )
        if (hit is None):
            return xae_mod_trait_bind_hit(tail(forms), binds)
        else:
            return hit

# Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
# binding of `binds` takes and calls.
def xae_mod_chk_scope_binds(forms, binds: XaeStrMap) -> bool:
    if al_num_eq(al_len(binds), 0):
        return True
    else:
        hit = xae_mod_trait_bind_hit(forms, binds)
        if (hit is None):
            return True
        else:
            return xae_raise(("Trait error: method " + head(hit) + " of trait " + tail(hit) + " collides with " + binds.get(head(hit))))

# The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil: an impl helper is as private
# as the trait it implements and a `<mod>/<fn>__xat_<suffix>` specialization as `<mod>/<fn>` (`xa-mod-priv-hit`).
def xae_mod_priv_hit(low: str, privmap: XaeStrMap) -> Any:
    pmod = privmap.get(low)
    if (not (pmod is None)):
        return cons(low, pmod)
    else:
        tr = xae_xat_helper_trait(low)
        cut = (xae_xat_rfind(low, "__xat_") if (tr is None) else -1)
        if (not (tr is None)):
            if (string_find(tr, "/", 0) >= 0):
                return xae_mod_priv_hit(tr, privmap)
            else:
                return None
        elif ((cut > 0) and (string_find(low, "/", 0) >= 0)):
            return xae_mod_priv_hit(al_sub(low, 0, cut), privmap)
        else:
            return None

# Pre-macro privacy audit checking that no form (including defmacro bodies) references another module's private symbols.
def xae_mod_chk_all_privs_pre(forms, privmap):
    if (al_num_eq(al_len(privmap), 0) or (forms is None)):
        return True
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "__xa_mod_top") and
                pairp(tail(f)) and
                pairp(tail(tail(f))) and
                (tail(tail(tail(f))) is None)):
                xae_mod_chk_priv_stk([nth(2, f)], privmap, head(tail(f)))
                return xae_mod_chk_all_privs_pre(tail(forms), privmap)
            elif ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local") or
                    al_equal(hn, "defmacro")) and
                pairp(tail(f)) and
                (not (xae_def_hdr_name(head(tail(f))) is None))):
                chk = (cons(tail(head(tail(f))), tail(tail(f))) if pairp(head(tail(f))) else tail(tail(f)))
                xae_mod_chk_priv_stk([chk], privmap, xae_mod_priv_of_fn(str(xae_def_hdr_name(head(tail(f))))))
                return xae_mod_chk_all_privs_pre(tail(forms), privmap)
            elif ((al_equal(hn, "struct") or
                    al_equal(hn, "defstruct") or
                    al_equal(hn, "data") or
                    al_equal(hn, "type")) and
                pairp(tail(f)) and
                (not (xae_def_hdr_name(head(tail(f))) is None))):
                xae_mod_chk_priv_stk(
                    [tail(tail(f))],
                    privmap,
                    xae_mod_priv_of_fn(str(xae_def_hdr_name(head(tail(f)))))
                )
                return xae_mod_chk_all_privs_pre(tail(forms), privmap)
            elif al_equal(hn, "export"):
                xae_mod_chk_export_priv(tail(f), privmap)
                return xae_mod_chk_all_privs_pre(tail(forms), privmap)
            else:
                xae_mod_chk_priv_stk([f], privmap, None)
                return xae_mod_chk_all_privs_pre(tail(forms), privmap)
        else:
            xae_mod_chk_priv_stk([f], privmap, None)
            return xae_mod_chk_all_privs_pre(tail(forms), privmap)

# Rejects a top-level `trait` (a macro-generated one included) whose name an unqualified top-level import binds,
# exactly as module flattening rejects a written one (the compiler's `xa-umac-chk-trait-names`).
def xae_trait_chk_unqual_names(forms, unqual) -> bool:
    if ((not pairp(forms)) or al_num_eq(al_len(unqual), 0)):
        return True
    else:
        f = xae_unwrap_mod_top(head(forms))
        tn = (
            string_downcase(str(head(head(tail(f)))))
            if (al_equal(xae_top_head(f), "trait") and
                pairp(tail(f)) and
                pairp(head(tail(f))) and
                symbolp(head(head(tail(f)))) and
                (not (head(head(tail(f))) is None)))
            else None
        )
        hit = (None if (tn is None) else unqual.get(tn))
        if (hit is None):
            return xae_trait_chk_unqual_names(tail(forms), unqual)
        else:
            return xae_raise(("Module error: top-level definition of " + tn + " conflicts with imported " + tail(hit)))

# Extracts the owning module prefix from a qualified function name, or nil for top-level definitions.
def xae_mod_priv_of_fn(fnm: str):
    low = string_downcase(fnm)
    sl = xae_mod_last_slash(low, 0, -1)
    if (sl < 0):
        return None
    else:
        return al_sub(low, 0, sl)

