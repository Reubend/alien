# [Alien pure view (python) | 52 fns, 0 structs | 2 effectful]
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

# Lowercase symbols of a work list of forms (vectors included) added to `acc`.
def xal_sym_set_loop(stk: list[Any], acc: XalStrset) -> XalStrset:
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            return xal_sym_set_loop(rem, (acc if (x is None) else map_put(acc, string_downcase(str(x)), True)))
        elif pairp(x):
            return xal_sym_set_loop(cons(head(x), cons(tail(x), rem)), acc)
        elif vecp(x):
            return xal_sym_set_loop(xal_vec_onto(x, al_wrap((al_len(x) - 1)), rem), acc)
        else:
            return xal_sym_set_loop(rem, acc)

# Elements `0..i` of vector `v` prepended in order onto `rem`.
def xal_vec_onto(v: list[Any], i: int, rem: list[Any]) -> list[Any]:
    if (i < 0):
        return rem
    else:
        return xal_vec_onto(v, al_wrap((i - 1)), cons(al_at(v, i), rem))

# Lowercase head name of a symbol-headed form, or "".
def xal_form_head(f) -> str:
    if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
        return string_downcase(str(head(f)))
    else:
        return ""

# True when `hn` is one of the two names.
def xal_head2_p(hn: str, a: str, b: str) -> bool:
    return (al_equal(hn, a) or al_equal(hn, b))

# Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
def xal_list_tail(x, n: int) -> Any:
    if (not pairp(x)):
        return None
    elif (n <= 0):
        return x
    else:
        return xal_list_tail(tail(x), al_wrap((n - 1)))

# Element `n` of `x`, or nil when `x` is shorter or improper.
def xal_list_nth(x, n: int) -> Any:
    tl = xal_list_tail(x, n)
    if pairp(tl):
        return head(tl)
    else:
        return None

# Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
def xal_bind_names(bs, bnd: XalStrset) -> XalStrset:
    if (not pairp(bs)):
        return bnd
    else:
        return xal_bind_names(tail(bs), xal_bind_one(xal_bind_name(head(bs)), bnd))

# The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
def xal_bind_name(b) -> Any:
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
def xal_bind_one(nm, bnd: XalStrset) -> XalStrset:
    if (nm is None):
        return bnd
    else:
        return map_put(bnd, string_downcase(str(nm)), True)

# Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
def xal_uses_push(xs, bnd: XalStrset, stk: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return stk
    else:
        return xal_uses_push(tail(xs), bnd, cons(cons(head(xs), bnd), stk))

# Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
# `case` (its keys are data, and bind nothing).
def xal_uses_clauses(cs, bnd: XalStrset, patp: bool, stk: list[Any]) -> list[Any]:
    if (not pairp(cs)):
        return stk
    else:
        return xal_uses_clauses(tail(cs), bnd, patp, (
            lambda c:
                (
                    stk
                    if (not pairp(c))
                    else xal_uses_push(xal_list_tail(c, 1), (xal_sym_set_loop(xal_pat_vars(head(c)), bnd) if al_truthy(patp) else bnd), stk)
                )
        )(head(cs)))

# The variable positions of a match pattern: every element but a constructor head, which names a data variant.
def xal_pat_vars(p) -> Any:
    if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))):
        return xal_list_tail(p, 1)
    else:
        return [p]

# Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
# (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
# the unquoted parts of a quasiquote template do.
def xal_uses_loop(stk: list[Any], acc: XalStrset) -> XalStrset:
    if (stk is None):
        return acc
    else:
        it = head(stk)
        x = head(it)
        bnd = tail(it)
        rem = tail(stk)
        hn = (xal_form_head(x) if pairp(x) else "")
        if (not pairp(x)):
            return xal_uses_loop(rem, acc)
        elif al_truthy(xal_head2_p(hn, "quote", "__xa_vec_lit")):
            return xal_uses_loop(rem, acc)
        elif al_equal(hn, "quasiquote"):
            return xal_uses_loop(xal_uses_unquotes([cons(xal_list_nth(x, 1), 0)], bnd, rem), acc)
        elif (al_truthy(xal_head2_p(hn, "let", "let*")) or al_equal(hn, "par-let")):
            return xal_uses_loop(xal_uses_let(x, hn, bnd, rem), acc)
        elif (al_truthy(xal_head2_p(hn, "lambda", "bind")) or al_equal(hn, "mv-let")):
            return xal_uses_loop(xal_uses_push(xal_list_tail(x, (2 if al_equal(hn, "lambda") else 3)), xal_sym_set_loop([xal_list_nth(x, 1)], bnd), (rem if al_equal(hn, "lambda") else xal_uses_push([xal_list_nth(x, 2)], bnd, rem))), acc)
        elif al_truthy(xal_head2_p(hn, "match", "recv-match")):
            return xal_uses_loop(xal_uses_clauses(xal_list_tail(x, 2), bnd, True, xal_uses_push([xal_list_nth(x, 1)], bnd, rem)), acc)
        elif al_equal(hn, "case"):
            return xal_uses_loop(xal_uses_clauses(xal_list_tail(x, 2), bnd, None, xal_uses_push([xal_list_nth(x, 1)], bnd, rem)), acc)
        elif al_equal(hn, "cond"):
            return xal_uses_loop(xal_uses_cond_clauses(xal_list_tail(x, 1), bnd, rem), acc)
        elif al_truthy(xal_head2_p(hn, "->>", "->")):
            return xal_uses_loop(xal_uses_steps(xal_list_tail(x, 1), bnd, rem), acc)
        else:
            h = head(x)
            nm = (string_downcase(str(h)) if (symbolp(h) and (not (h is None))) else None)
            acc2 = (acc if ((nm is None) or (nm in bnd)) else map_put(acc, nm, True))
            return xal_uses_loop(xal_uses_push((x if pairp(h) else xal_list_tail(x, 1)), bnd, rem), acc2)

# Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
# it and a `let` or `par-let` initializer only the outer ones.
def xal_uses_let(x, hn: str, bnd: XalStrset, rem: list[Any]) -> list[Any]:
    bs = xal_list_nth(x, 1)
    nb = xal_bind_names(bs, bnd)
    return xal_uses_let_inits(bs, al_equal(hn, "let*"), bnd, xal_uses_push(xal_list_tail(x, 2), nb, rem))

# Pushes each initializer of a binding list under the binders in scope for it.
def xal_uses_let_inits(bs, seq: bool, bnd: XalStrset, stk: list[Any]) -> list[Any]:
    if (not pairp(bs)):
        return stk
    else:
        return xal_uses_let_inits(tail(bs), seq, (xal_bind_one(xal_bind_name(head(bs)), bnd) if al_truthy(seq) else bnd), xal_uses_push(xal_list_tail(head(bs), 1), bnd, stk))

# Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
def xal_uses_qq_elems(xs, depth: int, stk: list[Any]) -> list[Any]:
    if (xs is None):
        return stk
    elif pairp(xs):
        return xal_uses_qq_elems(tail(xs), depth, cons(cons(head(xs), depth), stk))
    else:
        return cons(cons(xs, depth), stk)

# Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
def xal_uses_unquotes(stk: list[Any], bnd: XalStrset, acc: list[Any]) -> list[Any]:
    if (stk is None):
        return acc
    else:
        it = head(stk)
        x = head(it)
        depth = tail(it)
        rem = tail(stk)
        if vecp(x):
            return xal_uses_unquotes(xal_uses_qq_elems(xal_vec_onto(x, al_wrap((al_len(x) - 1)), None), depth, rem), bnd, acc)
        elif (not pairp(x)):
            return xal_uses_unquotes(rem, bnd, acc)
        else:
            hn = xal_form_head(x)
            args = tail(x)
            unary = (pairp(args) and al_bool((tail(args) is None)))
            if al_equal(hn, "__xa_vec_lit"):
                return xal_uses_unquotes(xal_uses_qq_elems(args, depth, rem), bnd, acc)
            elif (al_truthy(unary) and al_equal(hn, "quasiquote")):
                return xal_uses_unquotes(cons(cons(head(args), al_wrap((depth + 1))), rem), bnd, acc)
            elif (al_truthy(unary) and al_truthy(xal_head2_p(hn, "unquote", "unquote-splicing"))):
                if al_num_eq(depth, 0):
                    return xal_uses_unquotes(rem, bnd, cons(cons(head(args), bnd), acc))
                else:
                    return xal_uses_unquotes(cons(cons(head(args), al_wrap((depth - 1))), rem), bnd, acc)
            else:
                return xal_uses_unquotes(cons(cons(head(x), depth), cons(cons(args, depth), rem)), bnd, acc)

# Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
def xal_uses_steps(xs, bnd: XalStrset, stk: list[Any]) -> list[Any]:
    if (not pairp(xs)):
        return stk
    else:
        return xal_uses_steps(tail(xs), bnd, (
            cons(cons([head(xs)], bnd), stk)
            if (symbolp(head(xs)) and (not (head(xs) is None)))
            else cons(cons(head(xs), bnd), stk)
        ))

# Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
def xal_uses_cond_clauses(cs, bnd: XalStrset, stk: list[Any]) -> list[Any]:
    if (not pairp(cs)):
        return stk
    else:
        return xal_uses_cond_clauses(tail(cs), bnd, (xal_uses_push(head(cs), bnd, stk) if pairp(head(cs)) else stk))

# Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
# not calls, so the scanner starts after them.
def xal_def_body(rest) -> Any:
    if (not pairp(rest)):
        return None
    elif (symbolp(head(rest)) and al_equal(str(head(rest)), "->")):
        return xal_def_body(xal_list_tail(rest, 2))
    elif al_truthy(xal_eff_form_p(head(rest))):
        return xal_def_body(tail(rest))
    else:
        return rest

# Whether a form is an effect tag (`!io`) or a list of them.
def xal_eff_form_p(x) -> bool:
    if (symbolp(x) and (not (x is None))):
        return xal_bang_name_p(str(x))
    elif (pairp(x) and symbolp(head(x)) and (not (head(x) is None))):
        return xal_bang_name_p(str(head(x)))
    else:
        return None

# Whether a symbol name starts with `!`.
def xal_bang_name_p(s: str) -> bool:
    return (al_bool((al_len(s) > 1)) and al_equal(al_sub(s, 0, 1), "!"))

# Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
def xal_param_names(ps, bnd: XalStrset) -> XalStrset:
    if (not pairp(ps)):
        return bnd
    else:
        return xal_param_names(tail(ps), (
            lambda p:
                (map_put(bnd, string_downcase(str(p)), True) if (symbolp(p) and (not (p is None))) else (map_put(bnd, string_downcase(str(head(p))), True) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else bnd))
        )(head(ps)))

# Call heads of one module-body form (see the compiler's `xa-mod-form-uses`): a definition's body under its
# parameter names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
def xal_form_uses(f, acc: XalStrset) -> XalStrset:
    hn = xal_form_head(f)
    if (al_truthy(xal_head2_p(hn, "import", "export")) or al_equal(hn, "type")):
        return acc
    elif al_truthy(xal_head2_p(hn, "struct", "defstruct")):
        return xal_uses_loop(xal_uses_specs(xal_list_tail(f, 2), {}, None), acc)
    elif al_equal(hn, "data"):
        return xal_uses_loop(xal_uses_variant_specs(xal_list_tail(f, 2), None), acc)
    elif al_equal(hn, "trait"):
        return xal_trait_uses(xal_list_tail(f, 2), acc)
    elif (al_equal(hn, "defmacro") and pairp(tail(f))):
        return xal_sym_set_loop([xal_list_tail(f, 2)], acc)
    elif ((al_truthy(xal_head2_p(hn, "def", "def-")) or
            al_truthy(xal_head2_p(hn, "defun", "defun-local"))) and
        pairp(tail(f))):
        bnd = xal_param_names(xal_list_nth(f, 2), {})
        return xal_uses_loop(xal_uses_push(xal_def_body(xal_list_tail(f, 3)), bnd, xal_uses_specs(xal_list_nth(f, 2), bnd, None)), acc)
    elif (al_equal(hn, "impl") and pairp(tail(f))):
        return xal_impl_uses(xal_list_tail(f, 2), acc)
    else:
        return xal_uses_loop([cons(f, {})], acc)

# Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
def xal_uses_specs(ps, bnd: XalStrset, stk: list[Any]) -> list[Any]:
    if (not pairp(ps)):
        return stk
    else:
        return xal_uses_specs(tail(ps), bnd, (xal_uses_push(xal_list_tail(head(ps), 2), bnd, stk) if pairp(head(ps)) else stk))

# Pushes the refinement predicates of every variant's fields in a `data` declaration.
def xal_uses_variant_specs(vs, stk: list[Any]) -> list[Any]:
    if (not pairp(vs)):
        return stk
    else:
        return xal_uses_variant_specs(tail(vs), (xal_uses_specs(xal_list_tail(head(vs), 1), {}, stk) if pairp(head(vs)) else stk))

# Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
def xal_trait_uses(ms, acc: XalStrset) -> XalStrset:
    if (not pairp(ms)):
        return acc
    else:
        return xal_trait_uses(tail(ms), (
            xal_form_uses(head(ms), acc)
            if (pairp(head(ms)) and
                symbolp(head(head(ms))) and
                al_truthy((
                    lambda h:
                        al_or(xal_head2_p(h, "def", "def-"), lambda: xal_head2_p(h, "defun", "defun-local"))
                )(string_downcase(str(head(head(ms)))))))
            else acc
        ))

# Call heads of an impl block's method definitions.
def xal_impl_uses(ms, acc: XalStrset) -> XalStrset:
    if (not pairp(ms)):
        return acc
    else:
        return xal_impl_uses(tail(ms), (xal_form_uses(head(ms), acc) if pairp(head(ms)) else acc))

# Call heads of a whole module body.
def xal_mod_body_uses(body, acc: XalStrset) -> XalStrset:
    if (not pairp(body)):
        return acc
    else:
        return xal_mod_body_uses(tail(body), xal_form_uses(head(body), acc))

# Lowercase method names of the `(trait ...)` forms of a module body.
def xal_mod_own_methods(body, acc: XalStrset) -> XalStrset:
    if (not pairp(body)):
        return acc
    else:
        return xal_mod_own_methods(tail(body), (
            xal_sym_set_loop(xal_spec_heads(xal_list_tail(head(body), 2), None, None), acc)
            if al_equal(xal_form_head(head(body)), "trait")
            else acc
        ))

# Method names a trait body declares: a signature names itself by its head, a default method by the name after
# `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
def xal_spec_heads(ms, skip: bool, acc: list[Any]) -> list[Any]:
    if (not pairp(ms)):
        return acc
    else:
        x = head(ms)
        kw = ((xal_kw_name_p(str(x)) if (not (x is None)) else None) if symbolp(x) else None)
        nm = (None if (al_truthy(skip) or al_truthy(kw)) else xal_trait_elem_name(x))
        return xal_spec_heads(tail(ms), kw, (acc if (nm is None) else cons(nm, acc)))

# Method name of one trait body element, or nil when it declares none.
def xal_trait_elem_name(x) -> Any:
    if (not pairp(x)):
        return None
    elif (not symbolp(head(x))):
        return None
    elif al_truthy((
        lambda h:
            al_or(xal_head2_p(h, "def", "def-"), lambda: xal_head2_p(h, "defun", "defun-local"))
    )(string_downcase(str(head(x))))):
        hdr = xal_list_nth(x, 1)
        if pairp(hdr):
            return head(hdr)
        else:
            return hdr
    elif (string_find(str(head(x)), "/", 0) >= 0):
        return None
    else:
        return head(x)

# Whether a symbol name is a keyword (`:super`).
def xal_kw_name_p(s: str) -> bool:
    return (al_bool((al_len(s) > 1)) and al_equal(al_sub(s, 0, 1), ":"))

# `(name . description)` of each definition, macro, struct, data or type a module body declares, generated struct
# and ADT helpers included (`make-<s>`, `<s>-p`, `<s>-<field>`, `<s>-with-<field>`, variant constructors and their
# accessors), matching the compiler's `xa-mod-scan-body` names.
def xal_mod_local_names(body, acc: list[Any]) -> list[Any]:
    if (not pairp(body)):
        return acc
    else:
        f = head(body)
        hn = xal_form_head(f)
        return xal_mod_local_names(tail(body), (xal_named_def((head(head(tail(f))) if pairp(head(tail(f))) else head(tail(f))), acc) if ((al_truthy(xal_head2_p(hn, "def", "def-")) or
                al_truthy(xal_head2_p(hn, "defun", "defun-local")) or
                al_equal(hn, "defmacro")) and
            pairp(tail(f))) else (xal_struct_names(xal_decl_name(head(tail(f))), xal_list_tail(f, 2), acc) if (al_truthy(xal_head2_p(hn, "struct", "defstruct")) and pairp(tail(f))) else (xal_data_names(xal_decl_name(head(tail(f))), xal_list_tail(f, 2), acc) if (al_equal(hn, "data") and pairp(tail(f))) else (xal_named_def(xal_decl_sym(head(tail(f))), acc) if (al_equal(hn, "type") and pairp(tail(f))) else acc)))))

# Lowercase name of a `struct` / `data` / `type` header, which may carry type parameters.
def xal_decl_name(hdr) -> str:
    s = xal_decl_sym(hdr)
    if symbolp(s):
        return string_downcase(str(s))
    else:
        return ""

# Head symbol of a declaration header, plain or parameterized.
def xal_decl_sym(hdr):
    if (pairp(hdr) and symbolp(head(hdr))):
        return head(hdr)
    else:
        return hdr

# Records one declared name with its description, skipping anything that is not a symbol.
def xal_named_def(s, acc: list[Any]) -> list[Any]:
    if ((not symbolp(s)) or (s is None)):
        return acc
    else:
        nm = string_downcase(str(s))
        return cons(cons(nm, ("the definition of " + nm)), acc)

# Records a struct's own name plus every helper its expansion generates.
def xal_struct_names(nm: str, fields, acc: list[Any]) -> list[Any]:
    if al_num_eq(al_len(nm), 0):
        return acc
    else:
        return xal_field_names(nm, fields, cons(
            cons(nm, ("the definition of " + nm)),
            cons(
                cons(("make-" + nm), ("the definition of make-" + nm)),
                cons(cons((nm + "-p"), ("the definition of " + (nm + "-p"))), acc)
            )
        ))

# Records the accessor and updater of each struct field.
def xal_field_names(nm: str, fields, acc: list[Any]) -> list[Any]:
    if (not pairp(fields)):
        return acc
    else:
        return xal_field_names(nm, tail(fields), (
            lambda fn:
                (
                    acc
                    if al_num_eq(al_len(fn), 0)
                    else cons(
                        cons((nm + ("-" + fn)), ("the definition of " + (nm + ("-" + fn)))),
                        cons(cons((nm + ("-with-" + fn)), ("the definition of " + (nm + ("-with-" + fn)))), acc)
                    )
                )
        )(xal_decl_name(head(fields))))

# Records an ADT's own name, its predicate and every variant constructor, predicate and field accessor.
def xal_data_names(nm: str, vars, acc: list[Any]) -> list[Any]:
    if al_num_eq(al_len(nm), 0):
        return acc
    else:
        return xal_variant_names(vars, cons(
            cons(nm, ("the definition of " + nm)),
            cons(cons((nm + "-p"), ("the definition of " + (nm + "-p"))), acc)
        ))

# Records one ADT variant's constructor, predicate and field accessors.
def xal_variant_names(vars, acc: list[Any]) -> list[Any]:
    if (not pairp(vars)):
        return acc
    else:
        return xal_variant_names(tail(vars), (
            lambda vn:
                (
                    acc
                    if al_num_eq(al_len(vn), 0)
                    else xal_variant_fields(vn, xal_list_tail(head(vars), 1), cons(
                        cons(vn, ("the definition of " + vn)),
                        cons(cons((vn + "-p"), ("the definition of " + (vn + "-p"))), acc)
                    ))
                )
        )((xal_decl_name(head(head(vars))) if pairp(head(vars)) else xal_decl_name(head(vars)))))

# Records the accessor of each ADT variant field; a variant has no `-with-` updater, unlike a struct field.
def xal_variant_fields(nm: str, fields, acc: list[Any]) -> list[Any]:
    if (not pairp(fields)):
        return acc
    else:
        return xal_variant_fields(nm, tail(fields), (
            lambda fn:
                (
                    acc
                    if al_num_eq(al_len(fn), 0)
                    else cons(cons((nm + ("-" + fn)), ("the definition of " + (nm + ("-" + fn)))), acc)
                )
        )(xal_decl_name(head(fields))))

# Owner map of module-scope captures across all unit sources: each name a `(module ...)` body binds unqualified (an
# import, a definition or a macro, not its own trait methods) and also uses, as `name -> (unit . description)`, so a
# top-level trait method of any unit named like it is rejected as the compiler's `xa-mod-chk-scope-traits` rejects it
# within one unit. Read only when some unit declares a trait.
# !caps: !fs-ro
def xal_scope_owner_map(paths: XalStrlist, mod_exps: dict[str, XalStrlist], i: int, acc: dict[str, Any]):
    if (paths is None):
        return acc
    else:
        src = read_file(head(paths))
        n = (al_len(src) if stringp(src) else 0)
        r = (
            try_parse_lisp(al_sub(src, xal_skip_shebang(src, n), n))
            if ((n > 0) and (string_find(string_downcase(src), "module", 0) >= 0))
            else None
        )
        return xal_scope_owner_map(tail(paths), mod_exps, al_wrap((i + 1)), (
            xal_unit_scope_owners(al_at(r, 1), mod_exps, i, acc)
            if ((not (r is None)) and al_eq(al_at(r, 0), sym("ok")))
            else acc
        ))

# Adds the module-scope bindings of each `(module ...)` form of one parsed unit to `acc` (see `xal-scope-owner-map`).
def xal_unit_scope_owners(forms: list[Any], mod_exps: dict[str, XalStrlist], i: int, acc: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        return xal_unit_scope_owners(tail(forms), mod_exps, i, (
            (
                lambda body:
                    xal_put_scope_owners(xal_mod_import_names(body, mod_exps, xal_mod_local_names(body, None)), xal_mod_body_uses(body, {}), xal_mod_own_methods(body, {}), string_downcase(str(head(tail(f)))), i, acc)
            )(tail(tail(f)))
            if (al_equal(xal_form_head(f), "module") and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None)))
            else acc
        ))

# Records `name -> (unit . "<description> in module <m>")` for every binding of `binds` the module body uses and
# that is not one of its own trait methods.
def xal_put_scope_owners(binds: list[Any], uses: XalStrset, own: XalStrset, mname: str, i: int, acc: dict[str, Any]) -> dict[str, Any]:
    if (binds is None):
        return acc
    else:
        return xal_put_scope_owners(tail(binds), uses, own, mname, i, (
            lambda nm:
                (
                    map_put(acc, nm, cons(i, (tail(head(binds)) + " in module " + mname)))
                    if ((nm in uses) and (not (nm in own)))
                    else acc
                )
        )(head(head(binds))))

# Collects unqualified names bound by top-level `(import ...)` forms using `mod-exps`.
def xal_import_names_loop(forms: list[Any], mod_exps: dict[str, XalStrlist], acc: XalStrlist) -> XalStrlist:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (not (head(f) is None)) and
            al_equal(string_downcase(str(head(f))), "import") and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            (not (head(tail(f)) is None))):
            tname = string_downcase(str(head(tail(f))))
            op = xal_import_opts(tail(tail(f)), None, None, None)
            has_as = head(op)
            has_only = head(tail(op))
            only_syms = tail(tail(op))
            if al_truthy(has_as):
                return xal_import_names_loop(tail(forms), mod_exps, acc)
            elif al_truthy(has_only):
                return xal_import_names_loop(tail(forms), mod_exps, xal_sym_names_lower(only_syms, acc))
            else:
                return xal_import_names_loop(tail(forms), mod_exps, xal_str_prepend(al_map_get_or(mod_exps, tname, None), acc))
        else:
            return xal_import_names_loop(tail(forms), mod_exps, acc)

# Unqualified imported names of one unit source (handles uppercase `IMPORT` and `|...|`-escaped spellings).
def xal_src_unqual_import_names(src: str, mod_exps: dict[str, XalStrlist]) -> XalStrlist:
    if (not ((bytes_find_byte(src, 0, 124) >= 0) or (string_find(string_downcase(src), "import", 0) >= 0))):
        return None
    else:
        n = al_len(src)
        r = try_parse_lisp(al_sub(src, xal_skip_shebang(src, n), n))
        if al_eq(al_at(r, 0), sym("ok")):
            return xal_import_names_loop(al_at(r, 1), mod_exps, None)
        else:
            return None

# Owner map of unqualified top-level imported names across all unit sources. Read only when some unit declares a trait.
# !caps: !fs-ro
def xal_import_owner_map(paths: XalStrlist, mod_exps: dict[str, XalStrlist], i: int, acc: dict[str, int]):
    if (paths is None):
        return acc
    else:
        src = read_file(head(paths))
        return xal_import_owner_map(tail(paths), mod_exps, al_wrap((i + 1)), (xal_put_owner(xal_src_unqual_import_names(src, mod_exps), i, acc) if stringp(src) else acc))

# Records unit `i` as the owner of every name in `names`.
def xal_put_owner(names: XalStrlist, i: int, acc: dict[str, int]) -> dict[str, int]:
    if (names is None):
        return acc
    else:
        return xal_put_owner(tail(names), i, map_put(acc, head(names), i))

# Whether a unit's effective source is an authenticated `.xme` macro expansion rather than a user source file: only
# those carry the compiler's module privacy record, and only their compile and interface entry points read one.
def xal_xme_source_p(path: str) -> bool:
    n = al_len(path)
    return (string_eq_at(path, al_wrap((n - 4)), ".xme") if (n > 4) else None)

# The `-xme` entry name for an authenticated macro expansion, or `fn` unchanged for a user source file.
def xal_xme_call_fn(fn: str, path: str) -> str:
    if al_truthy(xal_xme_source_p(path)):
        return (fn + "-xme")
    else:
        return fn

# Copies `(name -> unit-idx)` entries for `ks` from `src` into `dst`.
def xal_merge_owner_keys(ks: XalStrlist, src: dict[str, int], dst: dict[str, int]) -> dict[str, int]:
    if (ks is None):
        return dst
    else:
        return xal_merge_owner_keys(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))

