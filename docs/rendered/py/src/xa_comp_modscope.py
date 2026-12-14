# [Alien pure view (python) | 158 fns, 0 structs | 17 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Lowercase method names of the `(trait ...)` forms in a module body, as an AVL set.
def xa_mod_own_trait_methods(body, acc):
    if (pairp(body) is None):
        return acc
    else:
        return xa_mod_own_trait_methods(tail(body), (
            xa_mpm_put_syms(xa_mod_spec_heads(xa_list_tail_safe(head(body), 2), None, None), acc)
            if al_equal(xa_mpm_head(head(body)), "trait")
            else acc
        ))

# Method names a trait body declares: a signature names itself by its head, a default method by the name after
# `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
def xa_mod_spec_heads(ms, skip, acc):
    if (pairp(ms) is None):
        return acc
    else:
        x = head(ms)
        kw = ((xa_mod_kw_name_p(str(x)) if (not (x is None)) else None) if symbolp(x) else None)
        nm = (None if (al_truthy(skip) or al_truthy(kw)) else xa_mod_trait_elem_name(x))
        return xa_mod_spec_heads(tail(ms), kw, (acc if (nm is None) else cons(nm, acc)))

# Method name of one trait body element, or nil when it declares none.
def xa_mod_trait_elem_name(x):
    if (pairp(x) is None):
        return None
    elif (symbolp(head(x)) is None):
        return None
    elif al_truthy(xa_str_in(string_downcase(str(head(x))), "def", "def-", "defun", "defun-local")):
        return xa_def_hdr_name(xa_list_nth_safe(x, 1))
    elif (string_find(str(head(x)), "/", 0) >= 0):
        return None
    else:
        return head(x)

# Whether a symbol name is a keyword (`:super`).
def xa_mod_kw_name_p(s):
    return (al_bool((al_len(s) > 1)) and al_equal(al_sub(s, 0, 1), ":"))

# Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
def xa_list_tail_safe(x, n):
    if (pairp(x) is None):
        return None
    elif (n <= 0):
        return x
    else:
        return xa_list_tail_safe(tail(x), (n - 1))

# Element `n` of `x`, or nil when `x` is shorter or improper.
def xa_list_nth_safe(x, n):
    tl = xa_list_tail_safe(x, n)
    if pairp(tl):
        return head(tl)
    else:
        return None

# Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
def xa_mod_uses_bind_names(bs, bnd):
    if (pairp(bs) is None):
        return bnd
    else:
        return xa_mod_uses_bind_names(tail(bs), xa_mod_uses_bind_one(xa_mod_uses_bind_name(head(bs)), bnd))

# The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
def xa_mod_uses_bind_name(b):
    if (pairp(b) is None):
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
def xa_mod_uses_bind_one(nm, bnd):
    if (nm is None):
        return bnd
    else:
        return xa_avl_put(string_downcase(str(nm)), True, bnd)

# Adds every lowercase symbol of a parameter list to `bnd`.
def xa_mod_uses_pat_names(stk, bnd):
    if (stk is None):
        return bnd
    else:
        x = head(stk)
        rem = tail(stk)
        if (symbolp(x) and (not (x is None))):
            return xa_mod_uses_pat_names(rem, xa_avl_put(string_downcase(str(x)), True, bnd))
        elif pairp(x):
            return xa_mod_uses_pat_names(cons(head(x), cons(tail(x), rem)), bnd)
        else:
            return xa_mod_uses_pat_names(rem, bnd)

# Queues sub-patterns and adds record pun binders from record pattern field items `fs` without throwing on malformed input.
def xa_mod_pat_rec_fields(fs, stk, bnd):
    if (pairp(fs) is None):
        return cons(stk, bnd)
    else:
        it = head(fs)
        n = (xa_list_len(it) if (pairp(it) and al_truthy(xa_proper_list_p(it))) else 0)
        if al_equal(n, 1):
            ks = xa_rec_kw_name(head(it))
            if (ks is None):
                return xa_mod_pat_rec_fields(tail(fs), stk, bnd)
            else:
                nm = string_downcase(al_sub(ks, 1, al_len(ks)))
                return xa_mod_pat_rec_fields(tail(fs), stk, (bnd if al_truthy(xa_str_in(nm, "_", "nil", "t")) else xa_avl_put(nm, True, bnd)))
        elif al_equal(n, 2):
            return xa_mod_pat_rec_fields(tail(fs), cons(nth(1, it), stk), bnd)
        elif (al_equal(n, 3) or al_equal(n, 4)):
            return xa_mod_pat_rec_fields(tail(fs), cons(nth(2, it), stk), bnd)
        else:
            return xa_mod_pat_rec_fields(tail(fs), stk, bnd)

# Explicit-stack walk extracting every lowercase binder name of pattern worklist `stk` into AVL set `bnd`
# (handling `record` puns/defaults, `(: p T)` type patterns, and skipping `quote`, `__xa_vec_lit`, and `_`/`nil`/`t`).
def xa_mod_pat_bind_loop(stk, bnd):
    if (stk is None):
        return bnd
    else:
        p = head(stk)
        rem = tail(stk)
        if ((p is None) or al_eq(p, True) or numberp(p) or stringp(p)):
            return xa_mod_pat_bind_loop(rem, bnd)
        elif symbolp(p):
            sn = string_downcase(str(p))
            return xa_mod_pat_bind_loop(rem, (bnd if al_truthy(xa_str_in(sn, "_", "nil", "t")) else xa_avl_put(sn, True, bnd)))
        elif pairp(p):
            hn = (string_downcase(str(head(p))) if (symbolp(head(p)) and (not (head(p) is None))) else "")
            if al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit")):
                return xa_mod_pat_bind_loop(rem, bnd)
            elif al_equal(hn, ":"):
                return xa_mod_pat_bind_loop((cons(nth(1, p), rem) if pairp(tail(p)) else rem), bnd)
            elif al_equal(hn, "record"):
                pr = xa_mod_pat_rec_fields(tail(p), rem, bnd)
                return xa_mod_pat_bind_loop(head(pr), tail(pr))
            else:
                return xa_mod_pat_bind_loop(xa_mod_push_any(tail(p), rem), bnd)
        else:
            return xa_mod_pat_bind_loop(rem, bnd)

# Adds the binder names of one match clause pattern `pat` to `bnd` (bare top-level `else` catch-all binds nothing).
def xa_mod_clause_pat_bind_avl(pat, bnd):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return bnd
    else:
        return xa_mod_pat_bind_loop([pat], bnd)

# Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
def xa_mod_uses_push(xs, bnd, stk):
    if (pairp(xs) is None):
        return stk
    else:
        return xa_mod_uses_push(tail(xs), bnd, cons(cons(head(xs), bnd), stk))

# Pushes each clause body of a `match` / `recv-match` (`patp`: under the pattern's variables, with `(:after ms)`
# timeouts when `isrecv` and record defaults scanned under outer `bnd`) or of a `case` (keys are data).
def xa_mod_uses_clauses(cs, bnd, patp, isrecv, stk):
    if (pairp(cs) is None):
        return stk
    else:
        return xa_mod_uses_clauses(tail(cs), bnd, patp, isrecv, (
            lambda c:
                (stk if (pairp(c) is None) else (xa_mod_uses_push(xa_list_tail_safe(c, 1), bnd, cons(cons(nth(1, head(c)), bnd), stk)) if (al_truthy(isrecv) and
                    pairp(head(c)) and
                    symbolp(head(head(c))) and
                    al_equal(string_downcase(str(head(head(c)))), ":after") and
                    pairp(tail(head(c)))) else xa_mod_uses_push(xa_list_tail_safe(c, 1), (xa_mod_clause_pat_bind_avl(head(c), bnd) if al_truthy(patp) else bnd), (xa_mod_uses_push(xa_mpat_dflt_exprs(head(c)), bnd, stk) if al_truthy(patp) else stk))))
        )(head(cs)))

# Pushes `if-some` / `when-some` sequential initializers, then-branch (under new binders), and optional else (outer `bnd`).
def xa_mod_uses_some(x, hn, bnd, rem):
    spec = xa_list_nth_safe(x, 1)
    bs = ([spec] if (pairp(spec) and symbolp(head(spec))) else spec)
    nb = xa_mod_uses_bind_names(bs, bnd)
    rest = xa_list_tail_safe(x, 2)
    s0 = (
        (
            lambda s1:
                (cons(cons(head(rest), nb), s1) if pairp(rest) else s1)
        )((cons(cons(nth(1, rest), bnd), rem) if (pairp(rest) and pairp(tail(rest))) else rem))
        if al_equal(hn, "if-some")
        else xa_mod_uses_push(rest, nb, rem)
    )
    return xa_mod_uses_let_inits(bs, True, bnd, s0)

# Pushes `if-match` / `when-match` scrutinee, record defaults, then/body (under pattern binders), and optional else (outer `bnd`).
def xa_mod_uses_ifmatch(x, hn, bnd, rem):
    pat = xa_list_nth_safe(x, 1)
    scr = xa_list_nth_safe(x, 2)
    rest = xa_list_tail_safe(x, 3)
    nb = xa_mod_pat_bind_loop([pat], bnd)
    s0 = (
        (
            lambda s1:
                (cons(cons(head(rest), nb), s1) if pairp(rest) else s1)
        )((cons(cons(nth(1, rest), bnd), rem) if (pairp(rest) and pairp(tail(rest))) else rem))
        if al_equal(hn, "if-match")
        else xa_mod_uses_push(rest, nb, rem)
    )
    return cons(cons(scr, bnd), xa_mod_uses_push(xa_mpat_dflt_exprs(pat), bnd, s0))

# Lowercase names called in head position by the work stack's expressions, as an AVL set. Lexically bound names
# (parameters, `let` / `bind` / `lambda` / `match` / `if-some` / `if-match` binders) and quoted data never count:
# only a call of a free name can be captured by a module-scope binding of that name. Threading steps (`->>`, `->`)
# name functions in argument position, and `quasiquote` templates are code wherever they unquote, so both are scanned.
def xa_mod_uses_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        it = head(stk)
        x = head(it)
        bnd = tail(it)
        rem = tail(stk)
        hn = (xa_mpm_head(x) if pairp(x) else "")
        if (pairp(x) is None):
            return xa_mod_uses_loop(rem, acc)
        elif al_truthy(xa_str_in(hn, "quote", "__xa_vec_lit")):
            return xa_mod_uses_loop(rem, acc)
        elif al_equal(hn, "quasiquote"):
            return xa_mod_uses_loop(xa_mod_uses_push(xa_chk_push_qq_unq_raw([cons(xa_list_nth_safe(x, 1), 0)], None), bnd, rem), acc)
        elif al_truthy(xa_str_in(hn, "let", "let*", "par-let")):
            return xa_mod_uses_loop(xa_mod_uses_let(x, hn, bnd, rem), acc)
        elif al_truthy(xa_str_in(hn, "lambda", "bind", "mv-let")):
            return xa_mod_uses_loop(xa_mod_uses_push(xa_list_tail_safe(x, (2 if al_equal(hn, "lambda") else 3)), xa_mod_uses_pat_names([xa_list_nth_safe(x, 1)], bnd), (rem if al_equal(hn, "lambda") else xa_mod_uses_push([xa_list_nth_safe(x, 2)], bnd, rem))), acc)
        elif al_equal(hn, "match"):
            return xa_mod_uses_loop(xa_mod_uses_clauses(xa_list_tail_safe(x, 2), bnd, True, None, xa_mod_uses_push([xa_list_nth_safe(x, 1)], bnd, rem)), acc)
        elif al_equal(hn, "recv-match"):
            return xa_mod_uses_loop(xa_mod_uses_clauses(xa_list_tail_safe(x, 1), bnd, True, True, rem), acc)
        elif al_truthy(xa_str_in(hn, "if-some", "when-some")):
            return xa_mod_uses_loop(xa_mod_uses_some(x, hn, bnd, rem), acc)
        elif al_truthy(xa_str_in(hn, "if-match", "when-match")):
            return xa_mod_uses_loop(xa_mod_uses_ifmatch(x, hn, bnd, rem), acc)
        elif al_equal(hn, "case"):
            return xa_mod_uses_loop(xa_mod_uses_clauses(xa_list_tail_safe(x, 2), bnd, None, None, xa_mod_uses_push([xa_list_nth_safe(x, 1)], bnd, rem)), acc)
        elif al_equal(hn, "cond"):
            return xa_mod_uses_loop(xa_mod_uses_cond_clauses(xa_list_tail_safe(x, 1), bnd, rem), acc)
        elif al_truthy(xa_str_in(hn, "->>", "->")):
            return xa_mod_uses_loop(xa_mod_uses_steps(xa_list_tail_safe(x, 1), bnd, rem), acc)
        else:
            h = head(x)
            nm = (string_downcase(str(h)) if (symbolp(h) and (not (h is None))) else None)
            acc2 = (acc if ((nm is None) or (not (xa_sb_has_p(nm, bnd) is None))) else xa_avl_put(nm, True, acc))
            return xa_mod_uses_loop(xa_mod_uses_push((x if pairp(h) else xa_list_tail_safe(x, 1)), bnd, rem), acc2)

# Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
# it and a `let` or `par-let` initializer only the outer ones.
def xa_mod_uses_let(x, hn, bnd, rem):
    bs = xa_list_nth_safe(x, 1)
    nb = xa_mod_uses_bind_names(bs, bnd)
    return xa_mod_uses_let_inits(bs, al_equal(hn, "let*"), bnd, xa_mod_uses_push(xa_list_tail_safe(x, 2), nb, rem))

# Pushes each initializer of a binding list under the binders in scope for it.
def xa_mod_uses_let_inits(bs, seq, bnd, stk):
    if (pairp(bs) is None):
        return stk
    else:
        return xa_mod_uses_let_inits(tail(bs), seq, (xa_mod_uses_bind_one(xa_mod_uses_bind_name(head(bs)), bnd) if al_truthy(seq) else bnd), xa_mod_uses_push(xa_list_tail_safe(head(bs), 1), bnd, stk))

# Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
def xa_mod_uses_steps(xs, bnd, stk):
    if (pairp(xs) is None):
        return stk
    else:
        return xa_mod_uses_steps(tail(xs), bnd, (
            cons(cons([head(xs)], bnd), stk)
            if (symbolp(head(xs)) and (not (head(xs) is None)))
            else cons(cons(head(xs), bnd), stk)
        ))

# Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
def xa_mod_uses_cond_clauses(cs, bnd, stk):
    if (pairp(cs) is None):
        return stk
    else:
        return xa_mod_uses_cond_clauses(tail(cs), bnd, (xa_mod_uses_push(head(cs), bnd, stk) if pairp(head(cs)) else stk))

# Body forms of a definition: the `-> <type>` return annotation and the effect tags that follow it name types and
# effects, not calls, so the scanner starts after them.
def xa_mod_def_body(rest):
    if (pairp(rest) is None):
        return None
    elif (symbolp(head(rest)) and al_equal(str(head(rest)), "->")):
        return xa_mod_def_body(xa_list_tail_safe(rest, 2))
    elif al_truthy(xa_mod_eff_form_p(head(rest))):
        return xa_mod_def_body(tail(rest))
    else:
        return rest

# Whether a form is an effect tag (`!io`) or a list of them.
def xa_mod_eff_form_p(x):
    if (symbolp(x) and (not (x is None))):
        return xa_mod_bang_name_p(str(x))
    elif (pairp(x) and symbolp(head(x)) and (not (head(x) is None))):
        return xa_mod_bang_name_p(str(head(x)))
    else:
        return None

# Whether a symbol name starts with `!`.
def xa_mod_bang_name_p(s):
    return (al_bool((al_len(s) > 1)) and al_equal(al_sub(s, 0, 1), "!"))

# Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
def xa_mod_uses_param_names(ps, bnd):
    if (pairp(ps) is None):
        return bnd
    else:
        return xa_mod_uses_param_names(tail(ps), (
            lambda p:
                (xa_avl_put(string_downcase(str(p)), True, bnd) if (symbolp(p) and (not (p is None))) else (xa_avl_put(string_downcase(str(head(p))), True, bnd) if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))) else bnd))
        )(head(ps)))

# Call heads of one module-body form: a definition's body under its parameter names, an impl block's methods, or a
# top-level expression. A `defmacro` body is walked raw (every symbol of a template can become a call head), and
# declarations and `import` / `export` clauses name nothing the body calls.
def xa_mod_form_uses(f, acc):
    hn = xa_mpm_head(f)
    if al_truthy(xa_str_in(hn, "import", "export", "type")):
        return acc
    elif al_truthy(xa_str_in(hn, "struct", "defstruct")):
        return xa_mod_uses_loop(xa_mod_uses_specs(xa_list_tail_safe(f, 2), None, None), acc)
    elif al_equal(hn, "data"):
        return xa_mod_uses_loop(xa_mod_uses_variant_specs(xa_list_tail_safe(f, 2), None), acc)
    elif al_equal(hn, "trait"):
        return xa_mod_trait_uses(xa_list_tail_safe(f, 2), acc)
    elif (al_equal(hn, "defmacro") and pairp(tail(f))):
        return xa_mpm_sym_set_loop([xa_list_tail_safe(f, 2)], acc)
    elif (al_truthy(xa_str_in(hn, "def", "def-", "defun", "defun-local")) and pairp(tail(f))):
        bnd = xa_mod_uses_param_names(xa_list_nth_safe(f, 2), None)
        return xa_mod_uses_loop(xa_mod_uses_push(xa_mod_def_body(xa_list_tail_safe(f, 3)), bnd, xa_mod_uses_specs(xa_list_nth_safe(f, 2), bnd, None)), acc)
    elif (al_equal(hn, "impl") and pairp(tail(f))):
        return xa_mod_impl_uses(xa_list_tail_safe(f, 2), acc)
    else:
        return xa_mod_uses_loop([cons(f, None)], acc)

# Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
def xa_mod_uses_specs(ps, bnd, stk):
    if (pairp(ps) is None):
        return stk
    else:
        return xa_mod_uses_specs(tail(ps), bnd, (xa_mod_uses_push(xa_list_tail_safe(head(ps), 2), bnd, stk) if pairp(head(ps)) else stk))

# Pushes the refinement predicates of every variant's fields in a `data` declaration.
def xa_mod_uses_variant_specs(vs, stk):
    if (pairp(vs) is None):
        return stk
    else:
        return xa_mod_uses_variant_specs(tail(vs), (xa_mod_uses_specs(xa_list_tail_safe(head(vs), 1), None, stk) if pairp(head(vs)) else stk))

# Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
def xa_mod_trait_uses(ms, acc):
    if (pairp(ms) is None):
        return acc
    else:
        return xa_mod_trait_uses(tail(ms), (
            xa_mod_form_uses(head(ms), acc)
            if (pairp(head(ms)) and
                symbolp(head(head(ms))) and
                al_truthy(xa_str_in(string_downcase(str(head(head(ms)))), "def", "def-", "defun", "defun-local")))
            else acc
        ))

# Call heads of an impl block's method definitions.
def xa_mod_impl_uses(ms, acc):
    if (pairp(ms) is None):
        return acc
    else:
        return xa_mod_impl_uses(tail(ms), (xa_mod_form_uses(head(ms), acc) if pairp(head(ms)) else acc))

# Call heads of a whole module body.
def xa_mod_body_uses(body, acc):
    if (pairp(body) is None):
        return acc
    else:
        return xa_mod_body_uses(tail(body), xa_mod_form_uses(head(body), acc))

# Adds each name of `ks` the module body calls to `acc` as `name -> "<what> in module <mname>"`, skipping the
# methods of its own traits (`own`), which shadow a top-level trait's method of the same name by design; `pfx` is
# nil for the body's own definitions and macros or the module an unqualified import binds `ks` from.
def xa_mod_scope_binds(ks, own, uses, pfx, mname, acc):
    if (ks is None):
        return acc
    else:
        return xa_mod_scope_binds(tail(ks), own, uses, pfx, mname, (
            acc
            if (al_truthy(xa_sb_has_p(head(ks), own)) or (xa_sb_has_p(head(ks), uses) is None))
            else xa_avl_put(
                head(ks),
                ((
                    ("the definition of " + head(ks))
                    if (pfx is None)
                    else ("imported " + (pfx + ("/" + head(ks))))
                ) + (" in module " + mname)),
                acc
            )
        ))

# Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
# export when there is neither `:as` nor `:only`) to `acc` through `xa-mod-scope-binds`.
def xa_mod_import_binds(body, modmap, uses, mname, acc):
    if (pairp(body) is None):
        return acc
    else:
        f = head(body)
        tname = (
            string_downcase(str(nth(1, f)))
            if (al_equal(xa_mpm_head(f), "import") and pairp(tail(f)) and symbolp(nth(1, f)))
            else None
        )
        mhit = (None if (tname is None) else xa_avl_get(tname, modmap))
        expmap = (None if (mhit is None) else nth(0, tail(mhit)))
        opts = (
            None
            if (mhit is None)
            else xa_mod_parse_imp_opts(tail(tail(f)), tname, expmap, None, None, None)
        )
        ks = (
            None
            if ((opts is None) or (not (nth(0, opts) is None)))
            else xa_avl_keys_stk([(nth(1, opts) if al_truthy(nth(2, opts)) else expmap)], None)
        )
        return xa_mod_import_binds(tail(body), modmap, uses, mname, xa_mod_scope_binds(ks, None, uses, tname, mname, acc))

# Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
# `name -> "<what> in module <m>"` for the trait-method capture checks.
def xa_mod_scope_binds_all(forms, modmap, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = head(forms)
        mname = (
            string_downcase(str(nth(1, f)))
            if (al_equal(xa_mpm_head(f), "module") and pairp(tail(f)) and symbolp(nth(1, f)))
            else None
        )
        mhit = (None if (mname is None) else xa_avl_get(mname, modmap))
        body = (None if (mhit is None) else tail(tail(f)))
        uses = (None if (mhit is None) else xa_mod_body_uses(body, None))
        return xa_mod_scope_binds_all(tail(forms), modmap, (
            acc
            if (uses is None)
            else xa_mod_import_binds(body, modmap, uses, mname, xa_mod_scope_binds(xa_avl_keys_stk([nth(1, tail(mhit))], None), xa_mod_own_trait_methods(body, None), uses, None, mname, acc))
        ))

# Module-scope bindings of a unit's own modules, collected before macro expansion flattens them so every wave's
# macro-generated top-level `(trait ...)` is checked against them too (`xa-umac-chk-scope-traits`).
def xa_mod_scope_bind_map(forms, ifm):
    outer_types = xa_mod_ifm_types(ifm, None)
    seed_mods = xa_mod_ifm_mods(ifm, None)
    global_types = xa_mod_prescan_types(forms, outer_types)
    global_decls = xa_mod_put_tdecls(xa_avl_keys_stk([global_types], None), global_types, None)
    mod_exptyps = xa_mod_prescan_mod_exptyps(
        forms,
        xa_mod_seed_exptyps(xa_avl_keys_stk([seed_mods], None), seed_mods, None)
    )
    col = xa_mod_collect_loop(forms, seed_mods, None, None, None, global_decls, mod_exptyps)
    return xa_mod_scope_binds_all(forms, nth(0, col), None)

# A trait method visible in a module body (a top-level trait's, or one a sibling interface seeds) may not be called
# there under a name an unqualified binding of that body takes (a definition, a macro or an unqualified import),
# exactly as at the top level: the binding would silently capture the call.
def xa_mod_chk_scope_traits(forms, ifm, modmap):
    binds = (None if (modmap is None) else xa_mod_scope_binds_all(forms, modmap, None))
    if (binds is None):
        return True
    else:
        return xa_umac_chk_scope_traits((forms if (ifm is None) else xa_append_fast(forms, ifm)), binds)

# Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
# binding of `binds` takes and calls.
def xa_umac_chk_scope_traits(forms, binds):
    if (binds is None):
        return True
    else:
        hit = xa_tr_macro_hit(xa_mod_trait_forms(forms, None), binds)
        if (hit is None):
            return True
        else:
            raise RuntimeError(("Trait error: method " + (head(hit) + (" of trait " + (tail(hit) + (" collides with " + tail(xa_avl_get(head(hit), binds))))))))

# The top-level `(trait ...)` forms and seeded `__xa_trait_meta` records of `forms`, in order.
def xa_mod_trait_forms(forms, acc):
    if (pairp(forms) is None):
        return reverse(acc)
    else:
        hn = xa_mpm_head(head(forms))
        return xa_mod_trait_forms(tail(forms), (
            cons(head(forms), acc)
            if al_truthy(xa_str_in(hn, "trait", "__xa_trait_meta", "__xa_trait_meta2"))
            else acc
        ))

# Union the unit's written module privacy with its authenticated expansion metadata; written ownership wins.
def xa_mod_unit_privmap(forms, ifm, xme):
    own = (tail(xa_mod_unit_iface(forms, ifm)) if al_truthy(xa_mod_has_forms_p(forms)) else None)
    if (xme is None):
        return own
    else:
        return xa_mod_priv_union(xa_avl_keys_stk([xme], None), xme, own)

# Adds the entries of `src` that `dst` does not already own.
def xa_mod_priv_union(ks, src, dst):
    if (ks is None):
        return dst
    else:
        return xa_mod_priv_union(tail(ks), src, (
            xa_avl_put(head(ks), tail(xa_avl_get(head(ks), src)), dst)
            if (xa_avl_get(head(ks), dst) is None)
            else dst
        ))

# Write privacy, optional vector aliases, and optional module interface metas in the authenticated XME payload.
def xa_mod_privmeta_src_ex(privmap, aliases, mod_metas):
    if ((privmap is None) and (aliases is None) and (mod_metas is None)):
        return None
    else:
        pm = [sym("quote"), xa_mod_priv_alist(xa_avl_keys_stk([privmap], None), privmap, None)]
        if (not (mod_metas is None)):
            return [
                sym("__xa_mod_priv_meta"),
                pm,
                [sym("quote"), aliases],
                [sym("quote"), xa_xao_mod_metas_to_entries(mod_metas, None)]
            ]
        elif (aliases is None):
            return [sym("__xa_mod_priv_meta"), pm]
        else:
            return [sym("__xa_mod_priv_meta"), pm, [sym("quote"), aliases]]

# `((name . owner) ...)` of a privacy map, in canonical key order.
def xa_mod_priv_alist(ks, privmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        return xa_mod_priv_alist(tail(ks), privmap, cons(cons(head(ks), tail(xa_avl_get(head(ks), privmap))), acc))

# Whether `forms` carry a top-level privacy record.
def xa_mod_has_privmeta_p(forms):
    if (pairp(forms) is None):
        return None
    elif al_equal(xa_mpm_head(head(forms)), "__xa_mod_priv_meta"):
        return True
    else:
        return xa_mod_has_privmeta_p(tail(forms))

# Decode authenticated XME records into `(list forms privmap mod-metas)` with shared vector identity restored.
def xa_mod_xao_xme_meta(forms):
    if (xa_mod_has_privmeta_p(forms) is None):
        return [forms, None, None]
    else:
        return xa_mod_xao_privmeta_loop(forms, None, None, None, None)

# Decode the authenticated XME records, returning `(forms . privmap)` with shared vector identity restored.
def xa_mod_xao_privmeta(forms):
    r = xa_mod_xao_xme_meta(forms)
    return cons(nth(0, r), nth(1, r))

# Separate metadata from code before restoring aliases; ordinary compiler entry points reject the record.
def xa_mod_xao_privmeta_loop(forms, pm, aliases, mods, acc):
    if (pairp(forms) is None):
        return [xa_xme_restore_aliases(reverse(acc), aliases), pm, mods]
    else:
        f = head(forms)
        if al_equal(xa_mpm_head(f), "__xa_mod_priv_meta"):
            a = xa_list_nth_safe(f, 2)
            m = xa_list_nth_safe(f, 3)
            nmods = (
                xa_append_fast(mods, xa_xao_read_pre_mods(xa_list_nth_safe(m, 1), None))
                if (pairp(m) and al_eq(head(m), sym("quote")))
                else mods
            )
            return xa_mod_xao_privmeta_loop(tail(forms), xa_mod_priv_from_src(xa_list_nth_safe(f, 1), pm), (xa_list_nth_safe(a, 1) if (pairp(a) and al_eq(head(a), sym("quote"))) else aliases), nmods, acc)
        else:
            return xa_mod_xao_privmeta_loop(tail(forms), pm, aliases, mods, cons(f, acc))

# Rebuilds a privacy map from the `((name . owner) ...)` alist a printed record carries; entries of any other shape
# are ignored, and a hand-written record can only make more names private, never fewer.
def xa_mod_priv_from_src(x, pm):
    return xa_mod_priv_put_alist((xa_list_nth_safe(x, 1) if (al_equal(xa_mpm_head(x), "quote") and pairp(tail(x))) else x), pm)

# Accumulating half of `xa-mod-priv-from-src`.
def xa_mod_priv_put_alist(al, pm):
    if (pairp(al) is None):
        return pm
    else:
        return xa_mod_priv_put_alist(tail(al), (
            lambda e:
                (
                    xa_avl_put(head(e), tail(e), pm)
                    if (pairp(e) and stringp(head(e)) and stringp(tail(e)))
                    else raise_err("Module error: malformed module privacy record")
                )
        )(head(al)))

# Leading `(module ...)` forms of `forms` and the forms after them: `(mods . rest)`.
def xa_mpp_split(forms, acc):
    if (pairp(forms) and al_equal(xa_mpm_head(head(forms)), "module")):
        return xa_mpp_split(tail(forms), cons(head(forms), acc))
    else:
        return cons(reverse(acc), forms)

# True when no form of `forms` is a `(module ...)` declaration.
def xa_mpp_no_mods_p(forms):
    if (pairp(forms) is None):
        return True
    elif al_equal(xa_mpm_head(head(forms)), "module"):
        return None
    else:
        return xa_mpp_no_mods_p(tail(forms))

# Body forms of module `mname` without the definitions the reference expansion pruned (`mname/name` absent from
# `rdefs`, e.g. helpers only its macros called).
def xa_mpp_keep_defs(body, mname, rdefs, acc):
    if (pairp(body) is None):
        return reverse(acc)
    else:
        nm = xa_umac_any_def_name(head(body))
        return xa_mpp_keep_defs(tail(body), mname, rdefs, (
            acc
            if ((not (nm is None)) and (xa_avl_get((mname + ("/" + nm)), rdefs) is None))
            else cons(head(body), acc)
        ))

# Header clauses with the macro names of `mset` dropped from every `(export ...)`: the expansion consumed the macros.
def xa_mpp_hdrs(hdrs, mset, acc):
    if (hdrs is None):
        return reverse(acc)
    else:
        f = head(hdrs)
        return xa_mpp_hdrs(tail(hdrs), mset, cons(
            (
                cons(head(f), xa_mpp_drop_syms(tail(f), mset, None))
                if al_equal(xa_mpm_head(f), "export")
                else f
            ),
            acc
        ))

# Elements of `syms` other than symbols naming a key of `mset`.
def xa_mpp_drop_syms(syms, mset, acc):
    if (pairp(syms) is None):
        return reverse(acc)
    else:
        return xa_mpp_drop_syms(tail(syms), mset, (
            acc
            if (symbolp(head(syms)) and
                (not (head(syms) is None)) and
                (not (xa_avl_get(string_downcase(str(head(syms))), mset) is None)))
            else cons(head(syms), acc)
        ))

# Expands a module body's own macros in isolation, as Tier 1 does (`xa-mpm-body-prep`, the waves, `xa-mpm-body-post`),
# returning `(t . expanded-body)`, or nil when any step rejects the body.
# !caps: (!try !jit)
def xa_mpp_expand_body(body):
    pr = xa_try((lambda : xa_mpm_body_prep(body)))
    if (not al_equal(al_at(pr, 0), sym("ok"))):
        return None
    else:
        res = xa_umac_run_pass_try_mpm(
            body,
            al_at(pr, 1),
            0,
            None,
            xa_umac_total_fuel(),
            None,
            None,
            xa_mpm_sym_set_loop([body], None)
        )
        if (head(res) is None):
            return None
        else:
            po = xa_try((lambda : xa_mpm_body_post(head(tail(res)), tail(tail(res)))))
            if al_equal(al_at(po, 0), sym("ok")):
                return cons(True, al_at(po, 1))
            else:
                return None

# Module form `mf` with its own macros expanded inside its body and the definitions the reference expansion pruned
# dropped (`xa-mpp-keep-defs`), or nil when its body cannot be expanded on its own.
# !caps: (!try !jit)
def xa_mpp_module(mf, rdefs):
    sp = xa_try((lambda : xa_mpm_split_body(tail(tail(mf)), None, None)))
    if (not al_equal(al_at(sp, 0), sym("ok"))):
        return None
    else:
        hdrs = head(al_at(sp, 1))
        body = tail(al_at(sp, 1))
        mset = xa_mpm_macro_names(body, None)
        eb = (cons(True, body) if (mset is None) else xa_mpp_expand_body(body))
        if (eb is None):
            return None
        else:
            return cons(
                sym("module"),
                cons(
                    nth(1, mf),
                    xa_append_fast(
                        xa_mpp_hdrs(hdrs, mset, None),
                        xa_mpp_keep_defs(tail(eb), string_downcase(str(nth(1, mf))), rdefs, None)
                    )
                )
            )

# `xa-mpp-module` of every leading module form, `(t . modules)`, or nil if any of them fails.
# !caps: (!try !jit)
def xa_mpp_modules(mods, rdefs, acc):
    if (mods is None):
        return cons(True, reverse(acc))
    else:
        m2 = xa_mpp_module(head(mods), rdefs)
        if (m2 is None):
            return None
        else:
            return xa_mpp_modules(tail(mods), rdefs, cons(m2, acc))

# `(import <mod> :only ())` for each module of `mods`: canonical qualified access with no unqualified binding.
def xa_mpp_imports(mods, acc):
    if (mods is None):
        return reverse(acc)
    else:
        return xa_mpp_imports(tail(mods), cons([sym("import"), nth(1, head(mods)), sym(":only"), None], acc))

# `xs` without its first `n` elements.
def xa_mpp_drop(xs, n):
    if ((n <= 0) or (pairp(xs) is None)):
        return xs
    else:
        return xa_mpp_drop(tail(xs), (n - 1))

# Module-preserving source of `forms0` equal (up to gensym numbering) to its flattened reference expansion `ref`, or
# nil: the leading modules stay `(module ...)` forms (own macros expanded inside, as in Tier 1), the rest comes from
# `ref`. Flattened text loses the privacy only `__xa_mod_priv_meta` gives struct/data/trait helpers, so a Tier-2
# cached build of it would export what the direct build keeps private; macro-free programs print the same way, so a
# Tier-1 pre-expanded bundle and its uncached original give identical `--expand-macros` text.
# !caps: (!try !jit)
def xa_mpp_source(forms0, ref):
    forms = xa_norm_vec_lits(forms0)
    sp = xa_mpp_split(forms, None)
    mods = head(sp)
    mr = (
        None
        if ((mods is None) or (xa_mpp_no_mods_p(tail(sp)) is None))
        else xa_mpp_modules(mods, xa_mpm_def_names(ref, None), None)
    )
    fr = (None if (mr is None) else xa_try((lambda : xa_mpm_flatten(tail(mr)))))
    if ((fr is None) or (not al_equal(al_at(fr, 0), sym("ok")))):
        return None
    else:
        cand = xa_append_fast(
            tail(mr),
            xa_append_fast(xa_mpp_imports(mods, None), xa_mpp_drop(ref, xa_list_len(al_at(fr, 1))))
        )
        txt = xa_fmt_src_prog_loop(cand, None, xa_std_lparen(), xa_std_rparen())
        chk = xa_try(
            (lambda : (
                lambda back:
                    (None if al_truthy(xa_umac_has_defmacro_p(back)) else xa_expand_program(back))
            )(xa_norm_vec_lits(xa_std_parse_lisp(txt))))
        )
        if (al_equal(al_at(chk, 0), sym("ok")) and
            (not (al_at(chk, 1) is None)) and
            al_truthy(xa_mpm_alpha_eq(xa_norm_vec_lits(ref), xa_norm_vec_lits(al_at(chk, 1))))):
            return txt
        else:
            return None

# The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil. An impl helper
# `__xat_impl_*` is as private as the trait it implements, and a specialization or check copy
# `<mod>/<fn>__xat_<suffix>` as its template `<mod>/<fn>`, so a macro synthesizing such a name reaches nothing
# the module keeps private.
def xa_mod_priv_hit(low, privmap):
    hit = xa_avl_get(low, privmap)
    if (not (hit is None)):
        return cons(low, tail(hit))
    else:
        tr = xa_tr_helper_trait(low)
        cut = (xa_tr_last_xat(low, 0, -1) if (tr is None) else -1)
        if (not (tr is None)):
            if (string_find(tr, "/", 0) < 0):
                return None
            else:
                return xa_mod_priv_hit(tr, privmap)
        elif ((cut > 0) and (string_find(low, "/", 0) >= 0)):
            return xa_mod_priv_hit(al_sub(low, 0, cut), privmap)
        else:
            return None

# Drops the `__xa_trait_meta` / impl records of traits a module keeps private, so a sibling unit never sees (or can
# name) a trait its owner does not export. A private trait named in a public signature stays visible so that
# signature keeps typechecking, matched by its full `<module>/<trait>` name: an unrelated public type of the same
# base name must not republish it.
def xa_xif_pub_trait_metas(metas, privmap, sig_types, acc):
    if (privmap is None):
        return metas
    elif (pairp(metas) is None):
        return reverse(acc)
    else:
        m = head(metas)
        nm = (string_downcase(nth(1, m)) if (pairp(m) and pairp(tail(m)) and stringp(nth(1, m))) else None)
        keep = (
            al_bool((nm is None)) or
            (
                al_bool((xa_mod_priv_hit(nm, privmap) is None)) or
                al_bool((not (xa_sb_has_p(nm, sig_types) is None)))
            )
        )
        return xa_xif_pub_trait_metas(tail(metas), privmap, sig_types, (cons(m, acc) if al_truthy(keep) else acc))

# Print the canonical macro expansion for tooling, preserving module structure when possible.
# !caps: (!try !jit)
def xa_expand_program_source(forms0):
    return xa_expand_program_source_mode(forms0, None)

# Return only the nocache marker when the expansion cannot be safely read back for compilation.
# !caps: (!try !jit)
def xa_expand_program_source_cacheable(forms0):
    return xa_expand_program_source_mode(forms0, True)

# Share the source printer, but let tooling request text even when flattening loses privacy or vector identity.
# !caps: (!try !jit)
def xa_expand_program_source_mode(forms0, cacheable):
    fp = xa_expand_program_pm(forms0, None)
    forms = head(fp)
    if (forms is None):
        return ""
    elif (al_truthy(cacheable) and al_truthy(xa_esq_loop(forms, {}))):
        return ";; xa-nocache: shared vector literal\n"
    else:
        mp = xa_mpp_source(forms0, forms)
        if stringp(mp):
            return mp
        else:
            loses_p = xa_mod_flat_drops_privacy_p(forms, tail(fp))
            if (al_truthy(cacheable) and al_truthy(loses_p)):
                return ";; xa-nocache: flattened module privacy\n"
            else:
                return ((xa_mod_nocache_marker() if al_truthy(loses_p) else "") + xa_fmt_src_prog_loop(forms, None, xa_std_lparen(), xa_std_rparen()))

# Whether flattening `forms` loses privacy the expansion knew: a definition keeps it as `defun-local`, but a
# `struct`, `data`, `trait` or `impl` declaration of a module with private names expands into helpers only the
# privacy map can mark, so text carrying one is not reusable.
def xa_mod_flat_drops_privacy_p(forms, privmap):
    if (privmap is None):
        return None
    else:
        return xa_mod_flat_decl_p(forms, xa_mod_priv_owners(xa_avl_keys_stk([privmap], None), privmap, None))

# The set of modules that own a private name.
def xa_mod_priv_owners(ks, privmap, acc):
    if (ks is None):
        return acc
    else:
        return xa_mod_priv_owners(tail(ks), privmap, xa_avl_put(tail(xa_avl_get(head(ks), privmap)), True, acc))

# Whether any flattened declaration belongs to a module of `owners`.
def xa_mod_flat_decl_p(forms, owners):
    if (pairp(forms) is None):
        return None
    elif al_truthy(xa_mod_decl_owner_p(head(forms), owners)):
        return True
    else:
        return xa_mod_flat_decl_p(tail(forms), owners)

# Whether one form declares a `struct`, `data`, `trait` or `impl` owned by a module of `owners`.
def xa_mod_decl_owner_p(f, owners):
    hn = xa_mpm_head(f)
    hdr = (
        xa_list_nth_safe(f, 1)
        if al_truthy(xa_str_in(hn, "struct", "defstruct", "data", "trait", "impl"))
        else None
    )
    nm0 = (head(hdr) if pairp(hdr) else hdr)
    nm = (string_downcase(str(nm0)) if (symbolp(nm0) and (not (nm0 is None))) else None)
    sl = (-1 if (nm is None) else xa_mod_last_slash(nm, 0, -1))
    return (al_bool((sl > 0)) and al_bool((not (xa_sb_has_p(al_sub(nm, 0, sl), owners) is None))))

# Leading comment line marking printed source whose module privacy the flattening dropped: the CLI never caches it.
def xa_mod_nocache_marker():
    return ";; xa-mod-flat: module privacy is not preserved in this flattened expansion; not cacheable\n"

# Checks a symbol against `privmap` (through `xa-mod-priv-hit`) and raises a privacy error if referenced from
# outside its owning module.
def xa_mod_priv_fail(low, privmap, ownmod):
    hit = xa_mod_priv_hit(low, privmap)
    if ((hit is None) or ((not (ownmod is None)) and al_equal(tail(hit), ownmod))):
        return True
    else:
        nm = head(hit)
        sl = xa_mod_last_slash(nm, 0, -1)
        mem = (nm if (sl < 0) else al_sub(nm, (sl + 1), al_len(nm)))
        raise RuntimeError(("Module error: symbol " + (mem + (" is not exported by module " + tail(hit)))))

# Program frontend expansion returning `(forms . privmap)`: the privacy map of this unit's `(module ...)` forms, or
# the one a cached or cross-unit expansion carried in its `(__xa_mod_priv_meta ...)` record, so the caller can
# localize the struct, data and trait helpers that `xa-prep-forms-opts` generates after this point.
# !caps: !jit
def xa_expand_program_pm(forms0, ifm):
    if al_truthy(xa_umac_has_defmacro_p(forms0)):
        return xa_expand_user_macros_pm(forms0, None, ifm)
    else:
        forms = xa_norm_vec_lits(forms0)
        spm = None
        _chk = xa_check_no_internal_ops(forms)
        _chkx = xa_umac_chk_no_xam_defs(forms)
        _nchk = xa_mod_chk_nested_modimp(forms)
        hasm = xa_mod_has_forms_p(forms)
        if (hasm is None):
            return cons(xa_nt_desugar_forms(forms), spm)
        else:
            ex = xa_expand_modules_if(xa_nt_desugar_forms(forms), ifm)
            pm = nth(1, xa_mod_find_privmeta(ex, None, None, None, None))
            return cons(xa_mod_enforce_privs(ex), (spm if (pm is None) else pm))

# Shares the frontend with standalone builds while keeping XIF type names visible during module flattening.
# !caps: !jit
def xa_expand_program_if(forms0, ifm):
    return head(xa_expand_program_pm(forms0, ifm))

# Rejects a top-level `(trait (Name ...) ...)` that a macro wave produced (or a module macro left in a `__xa_mod_top`
# wrapper) whose name an unqualified top-level import binds, exactly as module flattening rejects a written one.
def xa_umac_chk_trait_names(forms, unqual):
    if ((unqual is None) or (pairp(forms) is None)):
        return True
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (al_equal(xa_mpm_head(f0), "__xa_mod_top") and pairp(tail(f0)) and pairp(tail(tail(f0))))
            else f0
        )
        hdr = (nth(1, f) if (al_equal(xa_mpm_head(f), "trait") and pairp(tail(f))) else None)
        tn = (
            string_downcase(str(head(hdr)))
            if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None)))
            else None
        )
        hit = (None if (tn is None) else xa_avl_get(tn, unqual))
        if (hit is None):
            return xa_umac_chk_trait_names(tail(forms), unqual)
        else:
            raise RuntimeError(("Module error: top-level definition of " + (tn + (" conflicts with imported " + tail(tail(hit))))))

# The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
# here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
# !caps: (!jit !io !try)
def xa_compile_xao_a64_xme(forms, objid, extforms):
    u = xa_xao_unpack_extforms(extforms)
    return xa_compile_xao_a64_core_fmt(forms, objid, head(u), None, tail(u), None, True)

# `XAO7` sibling of `xa-compile-xao-a64-xme`.
# !caps: (!jit !io !try)
def xa_compile_xao7_a64_xme(forms, objid, extforms):
    u = xa_xao_unpack_extforms(extforms)
    return xa_compile_xao_a64_core_fmt(forms, objid, head(u), None, tail(u), True, True)

# The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
# here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
# !caps: (!jit !io !try)
def xa_compile_xao_air_x64_xme(forms, objid, extforms):
    u = xa_xao_unpack_extforms(extforms)
    return xa_compile_xao_air_x64_core_fmt(forms, objid, head(u), None, tail(u), None, True)

# `XAO7` sibling of `xa-compile-xao-air-x64-xme`.
# !caps: (!jit !io !try)
def xa_compile_xao7_air_x64_xme(forms, objid, extforms):
    u = xa_xao_unpack_extforms(extforms)
    return xa_compile_xao_air_x64_core_fmt(forms, objid, head(u), None, tail(u), True, True)

# The `.xme` variant of `xa-xao-iface-with`: reads the privacy record of an authenticated macro expansion.
# !caps: (!jit !try)
def xa_xao_iface_with_xme(forms0, extforms):
    _shape = (
        True
        if ((extforms is None) or (pairp(extforms) and (tail(extforms) is None)))
        else raise_err("Malformed XAO extforms")
    )
    items0 = (head(extforms) if pairp(extforms) else None)
    _ok = xa_xao_chk_ifitems(items0)
    items = xa_nte_items(items0)
    _t18 = xa_tref_chk_items_t18(items, None, None)
    ifm = xa_xif_pick_item_metas(items, None)
    return xa_xao_iface_core(forms0, ifm, xa_xif_pick_dbase_pins(items, None), al_bool((ifm is None)), True)

# The `.xme` variant of `xa-xao-iface`: reads the privacy record of an authenticated macro expansion.
# !caps: (!jit !try)
def xa_xao_iface_xme(forms0):
    return xa_xao_iface_core(forms0, None, None, True, True)

# Expanded source contains every vector in print order, plus a sparse list of `(use prior)` aliases for source
# objects seen twice. Do not intern equal contents: they only select a bounded identity-lookup bucket.
def xa_xme_vec_aliases(forms):
    return xa_xme_alias_scan([forms], {}, 0, None)

# Match the source printer's raw and normalized vector forms, including quoted and nested data.
def xa_xme_vec_p(x):
    return (True if vecp(x) else xa_fmt_src_is_veclit_p(x))

# Return the vector's elements in source order regardless of its representation.
def xa_xme_vec_elems(x):
    if vecp(x):
        return xa_xme_raw_elems(x, al_wrap((al_len(x) - 1)), None)
    else:
        return tail(x)

# Build the sequence of children without recursion on vector depth.
def xa_xme_raw_elems(x, i, acc):
    if (i < 0):
        return acc
    else:
        return xa_xme_raw_elems(x, al_wrap((i - 1)), cons(al_vec_ref(x, i), acc))

# Search only as far as AIR's identity bucket window, keeping the cost bounded even for identical contents.
def xa_xme_alias_find(entries, x, fuel):
    if ((entries is None) or al_num_eq(fuel, 0)):
        return None
    elif al_eq(head(head(entries)), x):
        return tail(head(entries))
    else:
        return xa_xme_alias_find(tail(entries), x, al_wrap((fuel - 1)))

# Walk the syntax in the same preorder as the source printer: vector before its children, then left to right.
def xa_xme_alias_scan(stk, seen, i, aliases):
    if (stk is None):
        return reverse(aliases)
    else:
        x = head(stk)
        rest = tail(stk)
        if al_truthy(xa_xme_vec_p(x)):
            key = xa_esq_key(x)
            ents = seen.get(key)
            hit = xa_xme_alias_find(ents, x, 256)
            kids = xa_append_fast(xa_xme_vec_elems(x), rest)
            if (hit is None):
                return xa_xme_alias_scan(kids, map_put(seen, key, cons(cons(x, i), ents)), al_wrap((i + 1)), aliases)
            else:
                return xa_xme_alias_scan(kids, seen, al_wrap((i + 1)), cons([i, hit], aliases))
        elif pairp(x):
            return xa_xme_alias_scan(cons(head(x), cons(tail(x), rest)), seen, i, aliases)
        else:
            return xa_xme_alias_scan(rest, seen, i, aliases)

# Index the sparse alias records and mark their referenced ordinals as canonical values to retain during re-read.
def xa_xme_alias_index(aliases, idx, prev):
    if (aliases is None):
        return idx
    else:
        a = (head(aliases) if pairp(aliases) else None)
        if (pairp(a) and
            pairp(tail(a)) and
            (tail(tail(a)) is None) and
            numberp(head(a)) and
            (not f64p(head(a))) and
            numberp(nth(1, a)) and
            (not f64p(nth(1, a))) and
            (head(a) > prev) and
            (nth(1, a) >= 0) and
            (nth(1, a) < head(a))):
            prior = nth(1, a)
            return xa_xme_alias_index(tail(aliases), map_put(map_put(idx, prior, prior), head(a), prior), head(a))
        else:
            raise RuntimeError("Malformed XME vector identity metadata")

# Normalize first: normalizing two shared raw vectors separately would rebuild two distinct literal forms again.
def xa_xme_restore_aliases(forms, aliases):
    if (aliases is None):
        return forms
    else:
        return xa_xme_restore_loop([cons(0, xa_norm_vec_lits(forms))], None, 0, xa_xme_alias_index(aliases, {}, -1), {})

# Schedule vector children from right to left so the explicit worklist visits them in source order.
def xa_xme_restore_kids(rev, stk):
    if (rev is None):
        return stk
    else:
        return xa_xme_restore_kids(tail(rev), cons(cons(0, head(rev)), stk))

# Rebuild just the paths to aliases, retaining the first vector object for each referenced ordinal.
def xa_xme_restore_loop(stk, vals, i, pending, saved):
    if (stk is None):
        if al_num_eq(al_len(pending), 0):
            return head(vals)
        else:
            raise RuntimeError("Unresolved XME vector identity metadata")
    else:
        fr = head(stk)
        kind = head(fr)
        x = tail(fr)
        rest = tail(stk)
        if al_eq(kind, 1):
            a = nth(1, vals)
            d = head(vals)
            return xa_xme_restore_loop(rest, cons((x if (al_eq(a, head(x)) and al_eq(d, tail(x))) else cons(a, d)), tail(tail(vals))), i, pending, saved)
        elif al_eq(kind, 2):
            ord = nth(0, x)
            orig = nth(1, x)
            kids = nth(2, x)
            p = xa_nvl_pop_n(xa_list_len(kids), vals, None)
            elems = head(p)
            prior = pending.get(ord)
            if ((not (prior is None)) and (not al_eq(ord, prior))):
                v = saved.get(prior)
                if (v is None):
                    raise RuntimeError("Missing XME vector identity target")
                else:
                    return xa_xme_restore_loop(rest, cons(v, tail(p)), i, map_del(pending, ord), saved)
            else:
                v = (orig if al_truthy(xa_nvl_same_p(elems, kids)) else (vec(*elems) if vecp(orig) else cons(sym("__xa_vec_lit"), elems)))
                if (prior is None):
                    return xa_xme_restore_loop(rest, cons(v, tail(p)), i, pending, saved)
                else:
                    return xa_xme_restore_loop(rest, cons(v, tail(p)), i, map_del(pending, ord), map_put(saved, ord, v))
        elif al_truthy(xa_xme_vec_p(x)):
            kids = xa_xme_vec_elems(x)
            resume = cons(cons(2, [i, x, kids]), rest)
            return xa_xme_restore_loop(xa_xme_restore_kids(reverse(kids), resume), vals, al_wrap((i + 1)), pending, saved)
        elif pairp(x):
            return xa_xme_restore_loop(cons(cons(0, head(x)), cons(cons(0, tail(x)), cons(cons(1, x), rest))), vals, i, pending, saved)
        else:
            return xa_xme_restore_loop(rest, cons(x, vals), i, pending, saved)

# Expand one XAO unit. Attach literal aliases alongside privacy metadata, leaving its source readable by the linker.
# !caps: !jit
def xa_xao_expand_unit_xme(unit_forms, prelude_items, unit_idx_str):
    res = xa_xao_expand_unit_core(unit_forms, prelude_items, unit_idx_str)
    forms = xa_norm_vec_lits(nth(0, res))
    hdr = (";; xao-xme-meta: " + (xa_std_format_sexp([nth(1, res), nth(2, res)]) + "\n"))
    meta = xa_mod_privmeta_src_ex(nth(3, res), xa_xme_vec_aliases(forms), nth(4, res))
    out = (forms if (meta is None) else xa_append_fast(forms, [meta]))
    body = ("" if (out is None) else xa_fmt_src_prog_loop(out, None, xa_std_lparen(), xa_std_rparen()))
    return (hdr + body)

# Find identical vector datum `d` in bucket `ents`, returning `'hit`, `'miss`, or `'full` after `lim` entries.
def xa_esq_find(ents, d, lim):
    if (ents is None):
        return sym("miss")
    elif (lim <= 0):
        return sym("full")
    elif al_eq(head(ents), d):
        return sym("hit")
    else:
        return xa_esq_find(tail(ents), d, al_wrap((lim - 1)))

# Count the pairs on `x`'s spine (improper tails allowed) for large-vector bucket keys.
def xa_esq_plen(x, n):
    if pairp(x):
        return xa_esq_plen(tail(x), al_wrap((n + 1)))
    else:
        return n

# Bucket key for a vector datum: compact printed text when <=128 nodes, else element count or spine length.
def xa_esq_key(d):
    if al_truthy(xa_air_l_small_sexp_p(d, None, 128)):
        return ("C:" + xa_std_format_sexp(d))
    elif vecp(d):
        return ("V:" + number_to_string(al_len(d)))
    else:
        return ("L:" + number_to_string(xa_esq_plen(d, 0)))

# Check whether `d` is a vector datum (raw vector or `(__xa_vec_lit ...)` form).
def xa_esq_vec_p(d):
    return (
        vecp(d) or
        (pairp(d) and (symbolp(head(d)) and al_equal(symbol_to_string(head(d)), "__xa_vec_lit")))
    )

# Record vector datum `d` in `seen`, failing closed (nil) on a duplicate object or a >256-entry equal-content bucket.
def xa_esq_note(d, seen):
    k = xa_esq_key(d)
    ents = seen.get(k)
    if al_eq(xa_esq_find(ents, d, 256), sym("miss")):
        return map_put(seen, k, cons(d, ents))
    else:
        return None

# Walk worklist `stk`; t when one quoted or code-position vector datum object is reached from two sites (or hits cap).
def xa_esq_loop(stk, seen):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rest = tail(stk)
        if vecp(x):
            s1 = xa_esq_note(x, seen)
            if (s1 is None):
                return True
            else:
                return xa_esq_loop(rest, s1)
        elif (not pairp(x)):
            return xa_esq_loop(rest, seen)
        elif (symbolp(head(x)) and al_equal(symbol_to_string(head(x)), "quote") and pairp(tail(x))):
            d = head(tail(x))
            if al_truthy(xa_esq_vec_p(d)):
                s1 = xa_esq_note(d, seen)
                if (s1 is None):
                    return True
                else:
                    return xa_esq_loop(rest, s1)
            else:
                return xa_esq_loop(rest, seen)
        elif al_truthy(xa_esq_vec_p(x)):
            s1 = xa_esq_note(x, seen)
            if (s1 is None):
                return True
            else:
                return xa_esq_loop(rest, s1)
        else:
            return xa_esq_loop(cons(head(x), cons(tail(x), rest)), seen)

# Enforces module privacy on `(__xa_uniq kind expr (quote T))`, checking the type quote only when `chk-types-p` is set.
def xa_mod_chk_priv_uniq(args, rem, privmap, ownmod, chk_types_p):
    _tok = (
        xa_mod_chk_priv_quote([nth(2, args)], privmap, ownmod)
        if (al_truthy(chk_types_p) and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args))))
        else True
    )
    next = (cons(nth(1, args), rem) if (pairp(args) and pairp(tail(args))) else rem)
    return xa_mod_chk_priv_loop_ex(next, privmap, ownmod, chk_types_p)

# True when `insts[i..n-1]` contains only `h.const` instructions.
# local
def xa_obj_fs_only_const_p(insts, i, n):
    if (i >= n):
        return True
    elif al_equal(str(xa_air_inst_op(al_vec_ref(insts, i))), "h.const"):
        return xa_obj_fs_only_const_p(insts, al_wrap((i + 1)), n)
    else:
        return None

# True when `fn` (optional module init top-fn) is trivial: 1 block with only `h.const` and `ret`.
# local
def xa_obj_fs_fn_trivial_p(fn):
    blks = xa_air_fn_blocks(fn)
    if (not al_num_eq(al_len(blks), 1)):
        return None
    else:
        b0 = blks[0]
        tm = xa_air_blk_term(b0)
        insts = xa_air_blk_insts(b0)
        return (
            (
                xa_obj_fs_only_const_p(insts, 0, al_len(insts))
                if al_equal(str(xa_air_term_op(tm)), "ret")
                else None
            )
            if (not (tm is None))
            else None
        )

# Find AIR-L function by name in `fns`, or nil.
# local
def xa_obj_fs_find_fn(fns, nm):
    if (fns is None):
        return None
    elif al_equal(str(xa_air_fn_name(head(fns))), nm):
        return head(fns)
    else:
        return xa_obj_fs_find_fn(tail(fns), nm)

# Fail-closed pre-check for `--freestanding` native `--lib --out-obj`.
# local
def xa_obj_fs_validate(lmod, cmod0, top_fn, exps, exts, cbs):
    tf = (xa_obj_fs_find_fn(xa_air_mod_funcs(lmod), top_fn) if stringp(top_fn) else None)
    if (exps is None):
        raise RuntimeError("--freestanding requires at least one export-c declaration")
    elif pairp(exts):
        raise RuntimeError("--freestanding forbids extern-c host imports")
    elif pairp(cbs):
        raise RuntimeError("--freestanding forbids callback trampolines")
    elif pairp(xa_cmod_xcmglobord(cmod0)):
        raise RuntimeError("--freestanding forbids mutable/global runtime state")
    elif ((not (tf is None)) and (not al_truthy(xa_obj_fs_fn_trivial_p(tf)))):
        raise RuntimeError("--freestanding forbids non-trivial top-level module initialization")
    else:
        return True

# Shared static data IR (`8 B` single atomic guard word + `rt_val_t` + 3 NUL-terminated error strings).
# local
def xa_obj_fs_data_x64():
    return [
        [50],
        [0, "rt_lib_fs_guard"],
        [46, 1],
        [0, "rt_val_t"],
        [46, 11],
        [0, "rt_fs_msg_uninit"],
        [48, "alien: library not initialized"],
        [49, 1],
        [50],
        [0, "rt_fs_msg_ovf"],
        [48, "alien: integer argument out of fixnum range"],
        [49, 1],
        [50],
        [0, "rt_fs_msg_shut"],
        [48, "alien: library already shut down"],
        [49, 1],
        [50]
    ]

# Emit x86-64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
# local
def xa_obj_fs_x64_ret_err(ret_ty, on_err, acc):
    v = (on_err if numberp(on_err) else 0)
    if al_equal(ret_ty, "void"):
        return cons([21], acc)
    elif (al_equal(ret_ty, "f64") or al_equal(ret_ty, "f32")):
        return cons([21], cons([168, 0, 0], acc))
    elif al_num_eq(v, 0):
        return cons([21], cons([27, 0, 0], acc))
    else:
        return cons([21], cons([4, 0, v], acc))

# Emit the 5 x86-64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
# local
def xa_obj_fs_x64_lifecycle(lib_pfx):
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    return [
        [0, (pfx + "alien_abi_version")],
        [4, 0, 1],
        [21],
        [0, (pfx + "alien_lib_thread_detach")],
        [27, 0, 0],
        [21],
        [0, (pfx + "alien_last_error")],
        [16, 11, "rt_lib_fs_guard"],
        [10, 11, 2],
        [5, "e", ".Lfs_le_ovf"],
        [10, 11, 5],
        [5, "e", ".Lfs_le_shut"],
        [10, 11, 4],
        [5, "e", ".Lfs_le_un"],
        [10, 11, 6],
        [5, "e", ".Lfs_le_un"],
        [27, 0, 0],
        [21],
        [0, ".Lfs_le_ovf"],
        [15, 0, "rt_fs_msg_ovf"],
        [21],
        [0, ".Lfs_le_shut"],
        [15, 0, "rt_fs_msg_shut"],
        [21],
        [0, ".Lfs_le_un"],
        [15, 0, "rt_fs_msg_uninit"],
        [21],
        [0, (pfx + "alien_lib_shutdown")],
        [15, 10, "rt_lib_fs_guard"],
        [4, 11, 3],
        [73, 10, 0, 11],
        [27, 0, 0],
        [21],
        [0, (pfx + "alien_lib_init")],
        [15, 10, "rt_lib_fs_guard"],
        [0, ".Lfs_init_lp"],
        [2, 0, 10, 0],
        [10, 0, 1],
        [5, "e", ".Lfs_init_go"],
        [10, 0, 4],
        [5, "e", ".Lfs_init_go"],
        [10, 0, 0],
        [5, "e", ".Lfs_init_ok"],
        [10, 0, 2],
        [5, "e", ".Lfs_init_ok"],
        [4, 11, 5],
        [74, 10, 0, 11],
        [5, "ne", ".Lfs_init_lp"],
        [4, 0, -1],
        [21],
        [0, ".Lfs_init_go"],
        [27, 11, 11],
        [74, 10, 0, 11],
        [5, "ne", ".Lfs_init_lp"],
        [0, ".Lfs_init_ok"],
        [27, 0, 0],
        [21]
    ]

# True when export param list `ps` has at least one 64-bit integer param whose range check sets ZF on `%r11`.
# local
def xa_obj_fs_x64_has_chk64_p(ps):
    if (ps is None):
        return None
    elif al_truthy((
        lambda fty:
            (
                al_equal(fty, "i64") or
                (al_equal(fty, "int") or (al_equal(fty, "u64") or al_equal(fty, "c-ptr")))
            )
    )(xa_be_x64_param_fty(head(ps)))):
        return True
    else:
        return xa_obj_fs_x64_has_chk64_p(tail(ps))

# Scan AIR-L instructions `i..n-1` of a freestanding pure-scalar helper; returns `(cons ok callees)`.
# local
def xa_obj_fs_air_insts_callees(insts, i, n, fn_lbl_map, acc):
    if (i >= n):
        return cons(True, acc)
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call") or al_equal(op, "call.u")):
            cnm = xa_air_v_callee_name(args)
            clbl = (xa_obj_resolve_fn_lbl(cnm, fn_lbl_map) if stringp(cnm) else None)
            if stringp(clbl):
                return xa_obj_fs_air_insts_callees(insts, al_wrap((i + 1)), n, fn_lbl_map, cons(cons(clbl, None), acc))
            else:
                return cons(None, None)
        elif (not al_truthy(xa_be_x64_leaf_air_op_ok_p(op))):
            return cons(None, None)
        elif (al_equal(op, "h.const") and
            al_truthy((
                lambda a0:
                    al_bool((not (pairp(a0) and
                        (al_eq(head(a0), sym("imm-i")) or
                            al_eq(head(a0), sym("imm-nil")) or
                            al_eq(head(a0), sym("imm-t"))))))
            )((head(args) if pairp(args) else None)))):
            return cons(None, None)
        else:
            return xa_obj_fs_air_insts_callees(insts, al_wrap((i + 1)), n, fn_lbl_map, acc)

# Scan AIR-L blocks `b..nb-1` of a freestanding pure-scalar helper; propagates `req-fix` along tailcall edges.
# local
def xa_obj_fs_air_blks_callees(blks, b, nb, fn_lbl_map, vt, req_fix, acc):
    if (b >= nb):
        return cons(True, acc)
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        ir = xa_obj_fs_air_insts_callees(insts, 0, al_len(insts), fn_lbl_map, acc)
        tm = xa_air_blk_term(blk)
        top0 = ("" if (tm is None) else xa_air_term_op(tm))
        top = (top0 if stringp(top0) else str(top0))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        if (head(ir) is None):
            return cons(None, None)
        elif (al_equal(top, "ret") and pairp(targs) and (tail(targs) is None)):
            rv = head(targs)
            rv_ok = (
                True
                if (req_fix is None)
                else al_or(
                    (
                        xa_air_l_fixnum_fits(xa_air_v_op_arg1(rv))
                        if al_eq(xa_air_v_op_tag(rv), sym("imm-i"))
                        else None
                    ),
                    lambda: (
                        xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(rv), vt), "fix")
                        if al_eq(xa_air_v_op_tag(rv), sym("var"))
                        else None
                    )
                )
            )
            if al_truthy(rv_ok):
                return xa_obj_fs_air_blks_callees(blks, al_wrap((b + 1)), nb, fn_lbl_map, vt, req_fix, tail(ir))
            else:
                return cons(None, None)
        elif (al_equal(top, "jump") or al_equal(top, "br")):
            return xa_obj_fs_air_blks_callees(blks, al_wrap((b + 1)), nb, fn_lbl_map, vt, req_fix, tail(ir))
        elif (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")):
            cnm = xa_air_v_callee_name(targs)
            clbl = (xa_obj_resolve_fn_lbl(cnm, fn_lbl_map) if stringp(cnm) else None)
            if stringp(clbl):
                return xa_obj_fs_air_blks_callees(blks, al_wrap((b + 1)), nb, fn_lbl_map, vt, req_fix, cons(cons(clbl, req_fix), tail(ir)))
            else:
                return cons(None, None)
        else:
            return cons(None, None)

# Per-export transitive closure of zero-GC pure-scalar helpers; `todo` holds `(lbl . req-fix)` pairs.
# local
def xa_obj_fs_air_closure(todo, idx, fn_lbl_map, vis):
    if (todo is None):
        return vis
    else:
        item = head(todo)
        lbl = head(item)
        rfx = tail(item)
        prev = vis.get(lbl)
        if (al_eq(prev, sym("fix")) or ((not (prev is None)) and (rfx is None))):
            return xa_obj_fs_air_closure(tail(todo), idx, fn_lbl_map, vis)
        else:
            hit = idx.get(lbl)
            if ((hit is None) or (not al_num_eq(xa_list_len(xa_air_fn_rets(head(hit))), 1))):
                return None
            else:
                fn = head(hit)
                blks = xa_air_fn_blocks(fn)
                r = xa_obj_fs_air_blks_callees(blks, 0, al_len(blks), fn_lbl_map, xa_air_fn_valtbl(fn), rfx, None)
                if (head(r) is None):
                    return None
                else:
                    return xa_obj_fs_air_closure(xa_append_fast(tail(r), tail(todo)), idx, fn_lbl_map, map_put(vis, lbl, (sym("fix") if al_truthy(rfx) else True)))

# local
def xa_obj_fs_merge_keys(ks, dst):
    if (ks is None):
        return dst
    else:
        return xa_obj_fs_merge_keys(tail(ks), map_put(dst, head(ks), True))

# local
def xa_obj_fs_call_sig_ok_p(params, ret_ty):
    return (
        (
            al_bool((not al_truthy(xa_be_leaf_has_f64_p(params)))) and
            (
                al_equal(ret_ty, "i64") or
                (al_equal(ret_ty, "int") or (al_equal(ret_ty, "bool") or al_equal(ret_ty, "void")))
            )
        )
        if al_truthy(xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, None, 0, 0))
        else None
    )

# Positive opcode allowlist for x86-64 freestanding helper MIR (no indexed heap loads/stores `40..45/190`, no XMM `220`, no `%gs:`, no syscall, no indirect call/jmp).
# local
def xa_obj_fs_x64_op_ok_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 145) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 263):
        return True
    elif al_equal(__xar_case_k, sym("otherwise")):
        return None
    else:
        return None

# local
def xa_obj_fs_x64_csave_p(r):
    return (
        numberp(r) and
        (
            al_bool(al_num_eq(r, 3)) or
            (al_bool(al_num_eq(r, 5)) or (al_bool((r >= 12)) and al_bool((r <= 15))))
        )
    )

# local
def xa_obj_fs_x64_local_defs(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_obj_fs_x64_local_defs(tail(xs), (map_put(m, nth(1, ins), True) if (pairp(ins) and al_equal(head(ins), 0)) else m))

# Split control-transfer vs data targets on x86-64 (prevents jumping to `rt_val_t` or loading code labels).
# local
def xa_obj_fs_x64_ctl_target(ins):
    op = (head(ins) if pairp(ins) else -1)
    if (al_num_eq(op, 5) or al_num_eq(op, 6)):
        return nth(2, ins)
    elif (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)):
        return nth(1, ins)
    else:
        return None

# local
def xa_obj_fs_x64_data_target(ins):
    op = (head(ins) if pairp(ins) else -1)
    if (al_num_eq(op, 15) or al_num_eq(op, 16)):
        return nth(2, ins)
    elif al_num_eq(op, 17):
        return nth(1, ins)
    else:
        return None

# local
def xa_obj_fs_x64_dst_reg(ins):
    op = (head(ins) if pairp(ins) else -1)
    if (al_num_eq(op, 1) or
        al_num_eq(op, 2) or
        al_num_eq(op, 4) or
        al_num_eq(op, 11) or
        al_num_eq(op, 12) or
        al_num_eq(op, 14) or
        al_num_eq(op, 15) or
        al_num_eq(op, 16) or
        al_num_eq(op, 23) or
        al_num_eq(op, 24) or
        al_num_eq(op, 25) or
        al_num_eq(op, 26) or
        al_num_eq(op, 27) or
        al_num_eq(op, 29) or
        al_num_eq(op, 30) or
        al_num_eq(op, 31) or
        al_num_eq(op, 32) or
        al_num_eq(op, 33) or
        al_num_eq(op, 34) or
        al_num_eq(op, 35) or
        al_num_eq(op, 36) or
        al_num_eq(op, 37) or
        al_num_eq(op, 38) or
        al_num_eq(op, 56) or
        al_num_eq(op, 57) or
        al_num_eq(op, 58) or
        al_num_eq(op, 61) or
        al_num_eq(op, 62) or
        al_num_eq(op, 63) or
        al_num_eq(op, 64) or
        al_num_eq(op, 67) or
        al_num_eq(op, 69) or
        al_num_eq(op, 77) or
        al_num_eq(op, 78) or
        al_num_eq(op, 137) or
        al_num_eq(op, 138) or
        al_num_eq(op, 139) or
        al_num_eq(op, 141) or
        al_num_eq(op, 143) or
        al_num_eq(op, 148) or
        al_num_eq(op, 163) or
        al_num_eq(op, 183) or
        al_num_eq(op, 189) or
        al_num_eq(op, 207) or
        al_num_eq(op, 261)):
        return nth(1, ins)
    elif (al_num_eq(op, 76) or al_num_eq(op, 140) or al_num_eq(op, 145)):
        return nth(2, ins)
    else:
        return -1

# Parse contiguous x86-64 canonical prologue starting at `(18 5) (1 5 4)` with NO interior labels.
# Records exact `[rbp + off]` save slot per callee-saved register; forbids any `push` after `sub rsp, N`
# and requires every prologue store strictly below saved `rbp` (`off <= -8`) and disjoint from prior slots.
# local
def xa_obj_fs_x64_parse_prol_saves(xs, slot_m, s_offs, push_off, sub_seen):
    if (xs is None):
        return [slot_m, s_offs, None]
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        if ((not al_truthy(sub_seen)) and
            al_num_eq(op, 20) and
            (not al_truthy(xa_obj_fs_off_hits_slot_p(push_off, s_offs)))):
            return xa_obj_fs_x64_parse_prol_saves(tail(xs), slot_m, cons(push_off, s_offs), al_wrap((push_off - 8)), None)
        elif ((not al_truthy(sub_seen)) and
            al_num_eq(op, 18) and
            (not al_truthy(xa_obj_fs_off_hits_slot_p(push_off, s_offs)))):
            return xa_obj_fs_x64_parse_prol_saves(tail(xs), map_put(slot_m, nth(1, ins), push_off), cons(push_off, s_offs), al_wrap((push_off - 8)), None)
        elif (al_num_eq(op, 12) and al_equal(nth(1, ins), 4)):
            return xa_obj_fs_x64_parse_prol_saves(tail(xs), slot_m, s_offs, push_off, True)
        elif (al_num_eq(op, 3) and
            al_equal(nth(1, ins), 5) and
            al_truthy(xa_obj_fs_x64_csave_p(nth(3, ins))) and
            numberp(nth(2, ins)) and
            (nth(2, ins) <= -8) and
            (not al_truthy(xa_obj_fs_off_hits_slot_p(nth(2, ins), s_offs)))):
            return xa_obj_fs_x64_parse_prol_saves(tail(xs), map_put(slot_m, nth(3, ins), nth(2, ins)), cons(nth(2, ins), s_offs), push_off, sub_seen)
        else:
            return [slot_m, s_offs, xs]

# local
def xa_obj_fs_x64_parse_prol(fr):
    if (pairp(fr) and
        pairp(tail(fr)) and
        al_equal(head(fr), [18, 5]) and
        al_equal(nth(1, fr), [1, 5, 4])):
        return xa_obj_fs_x64_parse_prol_saves(tail(tail(fr)), {}, None, -8, None)
    else:
        return None

# Walk backwards from epilogue teardown; first-seen (last-before-ret) load per register is its final architectural value.
# local
def xa_obj_fs_x64_collect_restores(rev_prev, m):
    if (rev_prev is None):
        return m
    else:
        ins = head(rev_prev)
        op = (head(ins) if pairp(ins) else -1)
        if (al_num_eq(op, 2) and
            al_equal(nth(2, ins), 5) and
            al_truthy(xa_obj_fs_x64_csave_p(nth(1, ins)))):
            r = nth(1, ins)
            return xa_obj_fs_x64_collect_restores(tail(rev_prev), (m if (r in m) else map_put(m, r, nth(3, ins))))
        else:
            return m

# local
def xa_obj_fs_slots_match_p(ks, slot_m, rest_m):
    if (ks is None):
        return True
    elif al_equal(rest_m.get(head(ks)), slot_m.get(head(ks))):
        return xa_obj_fs_slots_match_p(tail(ks), slot_m, rest_m)
    else:
        return None

# Check overlap of an 8-byte slot `[off, off+8)` against accumulated saved slot offsets `offs`.
# local
def xa_obj_fs_off_hits_slot_p(off, offs):
    if (offs is None):
        return None
    elif ((off < al_wrap((head(offs) + 8))) and (al_wrap((off + 8)) > head(offs))):
        return True
    else:
        return xa_obj_fs_off_hits_slot_p(off, tail(offs))

# Truncate an audited block's instructions immediately after its first `ret` or unconditional `jmp`/`b`
# so zero dead trailing instructions after a terminator can ever enter `.text` unaudited.
# local
def xa_obj_fs_trim_block(xs, is_a64, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        term_p = (
            (al_eq(op, sym("ret")) or al_eq(op, sym("b")))
            if al_truthy(is_a64)
            else (
                numberp(op) and
                (al_bool(al_num_eq(op, 21)) or (al_bool(al_num_eq(op, 7)) or al_bool(al_num_eq(op, 8))))
            )
        )
        if al_truthy(term_p):
            return reverse(cons(ins, acc))
        else:
            return xa_obj_fs_trim_block(tail(xs), is_a64, cons(ins, acc))

# Re-emit ONLY CFG-audited reachable blocks (trimmed at their audited terminator) in layout order.
# local
def xa_obj_fs_keep_seen_blks(blks, seen, is_a64, acc):
    if (blks is None):
        return xa_obj_flatten_irs_rev(reverse(acc), None)
    else:
        b = head(blks)
        lbl = head(b)
        if (lbl in seen):
            hdr = ([sym("lbl"), lbl] if al_truthy(is_a64) else [0, lbl])
            return xa_obj_fs_keep_seen_blks(tail(blks), seen, is_a64, cons(cons(hdr, xa_obj_fs_trim_block(tail(b), is_a64, None)), acc))
        else:
            return xa_obj_fs_keep_seen_blks(tail(blks), seen, is_a64, acc)

# 2-state CFG frame proof for x86-64 helpers: every reachable block has a unique frame state (`'pre` or `'framed`).
# Pre-frame blocks may not write callee-saved GPRs or call; entering canonical prologue transitions `'pre -> 'framed`;
# framed blocks preserve `rbp` and saved `[rbp+off]` slots immutably, allow `call` only to `need`, and restore exact slots on exit.
# local
def xa_obj_fs_x64_blk_step(xs, st, slot_m, s_offs, code_ok, need, prev, succs):
    if (xs is None):
        return [True, st, slot_m, s_offs, succs]
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        if (al_eq(st, sym("pre")) and al_equal(ins, [18, 5])):
            pr = xa_obj_fs_x64_parse_prol(xs)
            if (pr is None):
                return [None, "non-canonical x86-64 prologue"]
            else:
                return xa_obj_fs_x64_blk_step(nth(2, pr), sym("framed"), nth(0, pr), nth(1, pr), code_ok, need, None, succs)
        else:
            ctl = xa_obj_fs_x64_ctl_target(ins)
            dat = xa_obj_fs_x64_data_target(ins)
            dst = xa_obj_fs_x64_dst_reg(ins)
            is_jcc = (al_bool(al_num_eq(op, 5)) or al_bool(al_num_eq(op, 6)))
            is_jmp = (al_bool(al_num_eq(op, 7)) or al_bool(al_num_eq(op, 8)))
            is_call = al_bool(al_num_eq(op, 9))
            is_tail = ((stringp(ctl) and al_bool((ctl in need))) if al_truthy(is_jmp) else None)
            is_exit = (True if al_num_eq(op, 21) else is_tail)
            is_store = (
                al_bool(al_num_eq(op, 3)) or
                (al_bool(al_num_eq(op, 39)) or (al_bool(al_num_eq(op, 142)) or al_bool(al_num_eq(op, 144))))
            )
            bad_store = (
                (
                    True
                    if (not al_eq(st, sym("framed")))
                    else (
                        True
                        if (not al_equal(nth(1, ins), 5))
                        else (
                            True
                            if (not numberp(nth(2, ins)))
                            else (True if (nth(2, ins) > -8) else xa_obj_fs_off_hits_slot_p(nth(2, ins), s_offs))
                        )
                    )
                )
                if al_truthy(is_store)
                else None
            )
            is_epil_mov_rsp = (
                al_eq(st, sym("framed")) and
                (al_equal(ins, [1, 4, 5]) and (pairp(tail(xs)) and al_equal(head(tail(xs)), [19, 5])))
            )
            is_epil_pop = (
                (
                    (
                        (
                            lambda nx:
                                (
                                    lambda nop:
                                        (
                                            al_bool(al_num_eq(nop, 21)) or
                                            (
                                                (al_bool(al_num_eq(nop, 7)) or al_bool(al_num_eq(nop, 8))) and
                                                (stringp(nth(1, nx)) and al_bool((nth(1, nx) in need)))
                                            )
                                        )
                                )((head(nx) if pairp(nx) else -1))
                        )(head(tail(xs)))
                        if pairp(tail(xs))
                        else None
                    )
                    if al_equal(ins, [19, 5])
                    else None
                )
                if al_eq(st, sym("framed"))
                else None
            )
            epil_ok = (
                True
                if ((not al_eq(st, sym("framed"))) or (not al_truthy(is_exit)))
                else (
                    (
                        (
                            (
                                xa_obj_fs_slots_match_p(map_keys(slot_m), slot_m, xa_obj_fs_x64_collect_restores(tail(tail(prev)), {}))
                                if al_equal(nth(1, prev), [1, 4, 5])
                                else None
                            )
                            if al_equal(head(prev), [19, 5])
                            else None
                        )
                        if pairp(tail(prev))
                        else None
                    )
                    if pairp(prev)
                    else None
                )
            )
            err = (("disallowed opcode " + str(op)) if (not al_truthy(xa_obj_fs_x64_op_ok_p(op))) else ("call target outside audited helpers" if (al_truthy(is_call) and ((not stringp(ctl)) or (not (ctl in need)))) else (("disallowed ctl target " + ctl) if ((not al_truthy(is_call)) and stringp(ctl) and (not (ctl in code_ok))) else (("disallowed data target " + dat) if (stringp(dat) and (not (al_num_eq(op, 16) and al_equal(dat, "rt_val_t")))) else ("stack/call before prologue" if (al_eq(st, sym("pre")) and
                (al_num_eq(op, 18) or al_num_eq(op, 19) or al_num_eq(op, 20) or al_truthy(is_call))) else ("clobbered rsp before prologue" if (al_eq(st, sym("pre")) and al_equal(dst, 4)) else (("pre-frame csave write " + str(dst)) if (al_eq(st, sym("pre")) and al_truthy(xa_obj_fs_x64_csave_p(dst))) else ("unbalanced push/pop" if (al_eq(st, sym("framed")) and
                (al_num_eq(op, 18) or al_num_eq(op, 20) or (al_num_eq(op, 19) and (not al_truthy(is_epil_pop))))) else ("clobbered rbp" if (al_eq(st, sym("framed")) and al_equal(dst, 5)) else ("clobbered rsp" if (al_eq(st, sym("framed")) and al_equal(dst, 4) and (not al_truthy(is_epil_mov_rsp))) else ("store outside framed local spill slots" if al_truthy(bad_store) else (("unsaved csave reg " + str(dst)) if (al_eq(st, sym("framed")) and al_truthy(xa_obj_fs_x64_csave_p(dst)) and (not (dst in slot_m))) else ("missing/mismatched epilogue restore" if (not al_truthy(epil_ok)) else None)))))))))))))
            if (not (err is None)):
                return [None, (err + " in " + str(ins))]
            elif al_truthy(is_exit):
                return [True, st, slot_m, s_offs, succs]
            elif (al_truthy(is_jmp) and (not (ctl is None))):
                return [True, st, slot_m, s_offs, cons([ctl, st, slot_m, s_offs], succs)]
            elif (al_truthy(is_jcc) and (not (ctl is None))):
                return xa_obj_fs_x64_blk_step(tail(xs), st, slot_m, s_offs, code_ok, need, cons(ins, prev), cons([ctl, st, slot_m, s_offs], succs))
            else:
                return xa_obj_fs_x64_blk_step(tail(xs), st, slot_m, s_offs, code_ok, need, cons(ins, prev), succs)

# local
def xa_obj_fs_x64_cfg_audit(wl, bmap, nmap, code_ok, need, seen):
    if (wl is None):
        return cons(True, seen)
    else:
        it = head(wl)
        lbl = nth(0, it)
        st = nth(1, it)
        sm = nth(2, it)
        so = nth(3, it)
        prev = seen.get(lbl)
        if (not (prev is None)):
            if (al_eq(nth(0, prev), st) and al_equal(nth(1, prev), sm) and al_equal(nth(2, prev), so)):
                return xa_obj_fs_x64_cfg_audit(tail(wl), bmap, nmap, code_ok, need, seen)
            else:
                return cons(None, ("frame-state conflict at block " + str(lbl)))
        elif (not (lbl in bmap)):
            return cons(None, ("missing local block " + str(lbl)))
        else:
            ins = bmap.get(lbl)
            r = xa_obj_fs_x64_blk_step(ins, st, sm, so, code_ok, need, None, None)
            if (head(r) is None):
                return cons(None, nth(1, r))
            else:
                ft_p = (
                    lambda rv:
                        (
                            True
                            if (rv is None)
                            else (
                                lambda op:
                                    (
                                        al_bool((not al_num_eq(op, 21))) and
                                        (al_bool((not al_num_eq(op, 7))) and al_bool((not al_num_eq(op, 8))))
                                    )
                            )((head(head(rv)) if pairp(head(rv)) else -1))
                        )
                )(reverse(ins))
                nxt = (nmap.get(lbl) if al_truthy(ft_p) else None)
                wl1 = (tail(wl) if (nxt is None) else cons([nxt, nth(1, r), nth(2, r), nth(3, r)], tail(wl)))
                return xa_obj_fs_x64_cfg_audit(xa_append_fast(nth(4, r), wl1), bmap, nmap, code_ok, need, map_put(seen, lbl, [st, sm, so]))

# local
def xa_obj_fs_x64_strip_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_truthy(xa_be_x64_leaf_stack_chk_p(xs)):
        return xa_obj_fs_x64_strip_loop(tail(tail(tail(xs))), acc)
    elif al_equal(head(xs), [150, 224, 0]):
        return xa_obj_fs_x64_strip_loop(tail(xs), acc)
    else:
        return xa_obj_fs_x64_strip_loop(tail(xs), cons(head(xs), acc))

# local
def xa_obj_fs_x64_strip_fn(ir, need):
    if ((ir is None) or (not pairp(head(ir))) or (not al_equal(head(head(ir)), 0))):
        return cons(None, "missing entry label")
    else:
        hdr = head(ir)
        flbl = nth(1, hdr)
        b0 = xa_be_x64_leaf_strip_dbg(tail(ir), None)
        b1 = xa_obj_fs_x64_strip_loop(b0, None)
        code_ok = xa_obj_fs_x64_local_defs(ir, need)
        blks = xa_be_x64_leaf_split(b1, flbl, None, None)
        bmap = xa_be_x64_leaf_blk_map(blks, {})
        nmap = xa_be_x64_leaf_next_map(blks, {})
        ar = (
            cons(None, "empty body")
            if (b1 is None)
            else xa_obj_fs_x64_cfg_audit([[flbl, sym("pre"), {}, None]], bmap, nmap, code_ok, need, {})
        )
        if al_truthy(head(ar)):
            return cons(True, xa_obj_fs_keep_seen_blks(blks, tail(ar), None, None))
        else:
            return ar

# local
def xa_obj_fs_x64_ext_refs(insts, def_m, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        c = xa_obj_fs_x64_ctl_target(ins)
        d = xa_obj_fs_x64_data_target(ins)
        lbl = (c if stringp(c) else d)
        return xa_obj_fs_x64_ext_refs(tail(insts), def_m, (cons(lbl, acc) if (stringp(lbl) and (def_m.get(lbl) is None)) else acc))

# Drop trailing `(141 0)` (`movzbl %al, %eax`) before `(21)` (`ret`) in a straight-line body when `%rax` is already 0 on entry
# and untouched before `(140 cc 0)` (proven by `nn-fast-p` + `nnz-p` where every edge to `l-tag` has `%rax == 0`).
# local
def xa_obj_fs_x64_drop_rax0_zext(xs, acc):
    if (xs is None):
        return None
    elif (al_num_eq(head(head(xs)), 140) and
        al_num_eq(nth(2, head(xs)), 0) and
        pairp(tail(xs)) and
        al_equal(head(tail(xs)), [141, 0]) and
        pairp(tail(tail(xs))) and
        al_equal(head(tail(tail(xs))), [21]) and
        (tail(tail(tail(xs))) is None)):
        return reverse(cons([21], cons(head(xs), acc)))
    elif al_truthy((
        lambda op:
            (
                al_bool(al_num_eq(op, 0)) or
                (
                    al_bool(al_num_eq(op, 5)) or
                    (
                        al_bool(al_num_eq(op, 6)) or
                        (
                            al_bool(al_num_eq(op, 7)) or
                            (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 9)) or al_bool(al_num_eq(op, 21))))
                        )
                    )
                )
            )
    )(head(head(xs)))):
        return None
    else:
        m = xa_be_x64_ccw_ins_gpr_mask(head(xs))
        if ((m >= 0) and al_num_eq((m & 1), 0)):
            return xa_obj_fs_x64_drop_rax0_zext(tail(xs), cons(head(xs), acc))
        else:
            return None

# Reuse entry-proven `%r11 == 0` in straight-line freestanding leaf body: replace `(163 u u)` + `(76 cc d u)` with `(76 cc d 11)`
# when `r11` is otherwise unused and `u` is only read by `(76 cc d u)`. Returns rewritten body or original `body`.
# local
def xa_obj_fs_x64_r11_ok_p(xs, u):
    if (xs is None):
        return True
    elif al_equal(head(xs), [21]):
        return al_bool((tail(xs) is None))
    elif al_truthy((
        lambda op:
            (
                al_bool(al_num_eq(op, 0)) or
                (
                    al_bool(al_num_eq(op, 5)) or
                    (
                        al_bool(al_num_eq(op, 6)) or
                        (
                            al_bool(al_num_eq(op, 7)) or
                            (al_bool(al_num_eq(op, 8)) or (al_bool(al_num_eq(op, 9)) or al_bool(al_num_eq(op, 21))))
                        )
                    )
                )
            )
    )(head(head(xs)))):
        return None
    elif (al_num_eq(head(head(xs)), 76) and
        al_num_eq(nth(3, head(xs)), u) and
        (not al_num_eq(nth(2, head(xs)), u)) and
        (not al_num_eq(nth(2, head(xs)), 11))):
        return xa_obj_fs_x64_r11_ok_p(tail(xs), u)
    else:
        m = xa_be_x64_ccw_ins_gpr_mask(head(xs))
        if ((m >= 0) and
            al_num_eq((m & al_wrap((1 << 11))), 0) and
            al_num_eq((m & al_wrap((1 << (u & 63)))), 0)):
            return xa_obj_fs_x64_r11_ok_p(tail(xs), u)
        else:
            return None

# local
def xa_obj_fs_x64_r11_rw(xs, u, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        return xa_obj_fs_x64_r11_rw(tail(xs), u, cons(
            (
                [76, nth(1, ins), nth(2, ins), 11]
                if (al_num_eq(head(ins), 76) and al_num_eq(nth(3, ins), u))
                else ins
            ),
            acc
        ))

# local
def xa_obj_fs_x64_reuse_r11_zero(xs, pre):
    if (xs is None):
        return None
    elif (al_num_eq(head(head(xs)), 163) and
        al_num_eq(nth(1, head(xs)), nth(2, head(xs))) and
        (not al_num_eq(nth(1, head(xs)), 0)) and
        (not al_num_eq(nth(1, head(xs)), 11)) and
        al_truthy(xa_obj_fs_x64_r11_ok_p(tail(xs), nth(1, head(xs))))):
        return xa_rev_prepend(pre, xa_obj_fs_x64_r11_rw(tail(xs), nth(1, head(xs)), None))
    elif (al_num_eq(head(head(xs)), 4) and (not al_num_eq(nth(1, head(xs)), 11))):
        return xa_obj_fs_x64_reuse_r11_zero(tail(xs), cons(head(xs), pre))
    else:
        return None

# Emit one x86-64 freestanding export trampoline: single-load fast path + linearizable single-word atomic CAS slow path.
# local
def xa_obj_fs_x64_tramp(d, flbl, idx, fn_lbl_map, td, need):
    c_sym = xa_ffi_exp_c_sym(d)
    params = xa_ffi_exp_params(d)
    ret_ty = str(xa_ffi_exp_ret(d))
    on_err = xa_ffi_exp_on_error(d)
    untag_r = xa_be_x64_leaf_untag_clone_try_ex(d, flbl, idx, td)
    untag0 = (None if (untag_r is None) else head(untag_r))
    nnz_p = (tail(untag_r) if (not (untag_r is None)) else None)
    clone0 = (xa_be_x64_leaf_clone_try(d, flbl, idx, td) if (untag0 is None) else untag0)
    untag_p = al_bool((not (untag0 is None)))
    cl_res = (cons(clone0, need) if (not (clone0 is None)) else (None if (not al_truthy(xa_obj_fs_call_sig_ok_p(params, ret_ty))) else (
        lambda req_fx:
            (
                lambda cl:
                    (
                        None
                        if (cl is None)
                        else cons(
                            xa_append_fast(
                                [[18, 5], [9, flbl], [19, 5]],
                                xa_append_fast(xa_be_x64_leaf_ret_conv(ret_ty), [[21]])
                            ),
                            xa_obj_fs_merge_keys(map_keys(cl), need)
                        )
                    )
            )(xa_obj_fs_air_closure([cons(flbl, req_fx)], idx, fn_lbl_map, {}))
    )((al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")))))
    if (cl_res is None):
        raise RuntimeError(("--freestanding requires zero-GC pure-scalar exports (failed on " + c_sym + ")"))
    else:
        body0 = head(cl_res)
        need1 = tail(cl_res)
        has64 = xa_obj_fs_x64_has_chk64_p(params)
        nn_fast_p = (
            (al_bool((xa_list_len(params) <= 5)) if al_truthy(has64) else None)
            if al_truthy(untag_p)
            else None
        )
        body1 = (
            (
                lambda dz:
                    (body0 if (dz is None) else cons(head(body0), dz))
            )(xa_obj_fs_x64_drop_rax0_zext(tail(body0), None))
            if (al_truthy(nn_fast_p) and al_truthy(nnz_p) and pairp(body0) and al_num_eq(head(head(body0)), 0))
            else body0
        )
        body = (
            (
                lambda rz:
                    (body1 if (rz is None) else cons(head(body1), rz))
            )(xa_obj_fs_x64_reuse_r11_zero(tail(body1), None))
            if (al_truthy(nn_fast_p) and pairp(body1) and al_num_eq(head(head(body1)), 0))
            else body1
        )
        l_slow = (".Lfs_slow_" + c_sym)
        l_ovf = (".Lfs_ovf_" + c_sym)
        l_tag = (".Lfs_tag_" + c_sym)
        l_ok = ((".Lfs_ok_" + c_sym) if al_truthy(nnz_p) else l_tag)
        l_uninit = (".Lfs_uninit_" + c_sym)
        l_sh = (".Lfs_sh_" + c_sym)
        l_retu = (".Lfs_retu_" + c_sym)
        g0a = cons([16, 11, "rt_lib_fs_guard"], cons([0, c_sym], [[51]]))
        g0 = (g0a if al_truthy(has64) else cons([10, 11, 0], g0a))
        g1 = cons(
            [5, "ne", l_slow],
            (
                xa_be_x64_leaf_chk_nn_args(params, g0)
                if al_truthy(nn_fast_p)
                else xa_be_x64_leaf_chk_args_td(params, None, g0)
            )
        )
        g2 = (
            cons([0, l_tag], g1)
            if al_truthy(untag_p)
            else xa_be_x64_leaf_tag_args_td(params, 0, 0, 0, None, cons([0, l_tag], g1))
        )
        s0 = cons([27, 11, 11], [[0, l_slow]])
        s1 = (
            cons([5, "ne", l_ovf], xa_be_x64_leaf_chk_args_td(params, None, s0))
            if al_truthy(has64)
            else s0
        )
        s1b = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (lambda __th_3: cons([5, "e", l_ok], __th_3))(cons([10, 0, 0], __th_2))
                    )(cons([16, 0, "rt_lib_fs_guard"], __th_1))
            )(s1)
            if al_truthy(nn_fast_p)
            else s1
        )
        s1c = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (lambda __th_8: cons([7, l_uninit], __th_8))(cons([5, "e", l_ok], __th_7))
                                                        )(cons([10, 0, 0], __th_6))
                                                )(cons([5, "e", l_ok], __th_5))
                                        )(cons([74, 10, 0, 11], __th_4))
                                )(cons([27, 11, 11], __th_3))
                        )(cons([4, 0, 2], __th_2))
                )(cons([15, 10, "rt_lib_fs_guard"], __th_1))
        )(s1b)
        s1d = (
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            (lambda __th_5: cons([21], __th_5))(cons([27, 0, 0], __th_4))
                                    )(cons([5, "e", l_tag], __th_3))
                            )(xa_be_x64_leaf_nn_test_rax(params, 0, None, __th_2))
                    )(cons([0, l_ok], __th_1))
            )(s1c)
            if al_truthy(nnz_p)
            else s1c
        )
        s2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        (
                                                                                                                            lambda __th_15:
                                                                                                                                (
                                                                                                                                    lambda __th_16:
                                                                                                                                        (
                                                                                                                                            lambda __th_17:
                                                                                                                                                (
                                                                                                                                                    lambda __th_18:
                                                                                                                                                        (
                                                                                                                                                            lambda __th_19:
                                                                                                                                                                (
                                                                                                                                                                    lambda __th_20:
                                                                                                                                                                        (
                                                                                                                                                                            lambda __th_21:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda __th_22:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda __th_23:
                                                                                                                                                                                                (
                                                                                                                                                                                                    lambda __th_24:
                                                                                                                                                                                                        (
                                                                                                                                                                                                            lambda __th_25:
                                                                                                                                                                                                                (lambda __th_26: xa_obj_fs_x64_ret_err(ret_ty, on_err, __th_26))(cons([0, l_retu], __th_25))
                                                                                                                                                                                                        )(cons([5, "ne", l_slow], __th_24))
                                                                                                                                                                                                )(cons([74, 10, 0, 11], __th_23))
                                                                                                                                                                                        )(cons([4, 11, 6], __th_22))
                                                                                                                                                                                )(cons([0, (l_sh + "_w")], __th_21))
                                                                                                                                                                        )(cons([5, "ne", l_retu], __th_20))
                                                                                                                                                                )(cons([10, 0, 5], __th_19))
                                                                                                                                                        )(cons([5, "e", (l_sh + "_w")], __th_18))
                                                                                                                                                )(cons([10, 0, 3], __th_17))
                                                                                                                                        )(cons([0, l_sh], __th_16))
                                                                                                                                )(cons([7, l_retu], __th_15))
                                                                                                                        )(cons([5, "ne", l_slow], __th_14))
                                                                                                                )(cons([74, 10, 0, 11], __th_13))
                                                                                                        )(cons([4, 11, 4], __th_12))
                                                                                                )(cons([5, "ne", l_sh], __th_11))
                                                                                        )(cons([10, 0, 1], __th_10))
                                                                                )(cons([0, l_uninit], __th_9))
                                                                        )(cons([5, "e", l_retu], __th_8))
                                                                )(cons([10, 0, 2], __th_7))
                                                        )(cons([5, "e", l_retu], __th_6))
                                                )(cons([74, 10, 0, 11], __th_5))
                                        )(cons([4, 11, 2], __th_4))
                                )(cons([27, 0, 0], __th_3))
                        )(cons([15, 10, "rt_lib_fs_guard"], __th_2))
                )(cons([0, l_ovf], __th_1))
        )(s1d)
        return cons(xa_rev_prepend(g2, xa_append_fast(body, reverse(s2))), need1)

# local
def xa_obj_fs_x64_emit_helpers(u_irs, need, acc):
    if (u_irs is None):
        return xa_obj_flatten_irs_rev(reverse(acc), None)
    else:
        ir = head(u_irs)
        lbl = (nth(1, head(ir)) if (pairp(ir) and pairp(head(ir)) and al_equal(head(head(ir)), 0)) else None)
        if (stringp(lbl) and (lbl in need)):
            st = xa_obj_fs_x64_strip_fn(ir, need)
            if (head(st) is None):
                raise RuntimeError(("--freestanding rejected non-freestanding x86-64 helper " + (lbl + (": " + tail(st)))))
            else:
                return xa_obj_fs_x64_emit_helpers(tail(u_irs), need, cons(tail(st), acc))
        else:
            return xa_obj_fs_x64_emit_helpers(tail(u_irs), need, acc)

# local
def xa_obj_fs_x64_tramps_loop(exps, fn_lbl_map, idx, td, need, acc):
    if (exps is None):
        return cons(xa_obj_flatten_irs_rev(reverse(acc), None), need)
    else:
        d = head(exps)
        flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map)
        r = xa_obj_fs_x64_tramp(d, flbl, idx, fn_lbl_map, td, need)
        return xa_obj_fs_x64_tramps_loop(tail(exps), fn_lbl_map, idx, td, tail(r), cons(head(r), acc))

# Emit a freestanding zero-GC, zero-libc, `0`-undefined-symbol x86-64-linux ELF64 `.o` object.
# !caps: (!fs-ro !try)
def xa_obj_emit_x64_freestanding(lmod1, cmod0, top_fn, exps, exts, cbs, lib_pfx, tgt_desc, fn_lbl_map, u_irs):
    _v = xa_obj_fs_validate(lmod1, cmod0, top_fn, exps, exts, cbs)
    idx = xa_be_x64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, {})
    life_ir = xa_obj_fs_x64_lifecycle(lib_pfx)
    tr = xa_obj_fs_x64_tramps_loop(exps, fn_lbl_map, idx, tgt_desc, {}, None)
    help_ir = xa_obj_fs_x64_emit_helpers(u_irs, tail(tr), None)
    ncode = xa_norm_insts(xa_append_fast(life_ir, xa_append_fast(head(tr), help_ir)))
    ndata = xa_norm_insts(xa_obj_fs_data_x64())
    def_m = (
        lambda __th_1:
            (lambda __th_2: xa_obj_x64_collect_defs(ndata, __th_2))(xa_obj_x64_collect_defs(ncode, __th_1))
    )({})
    ext_syms = xa_obj_fs_x64_ext_refs(ncode, def_m, None)
    _z = (
        True
        if (ext_syms is None)
        else raise_err(("--freestanding internal error: unresolved external symbols: " + str(ext_syms)))
    )
    gdefs = xa_append_fast(xa_obj_life_names_opt(lib_pfx, None), xa_obj_export_c_syms(exps, None))
    bopts = [
        cons(sym("lib-p"), True),
        cons(sym("lib-pfx"), (lib_pfx if stringp(lib_pfx) else "")),
        cons(sym("rt-bss-labels"), None),
        cons(sym("tc-r15"), None),
        cons(sym("win64"), None),
        cons(sym("target"), tgt_desc)
    ]
    bundle = xa_emit_x64_obj_bundle_opts(ncode, ndata, 0, gdefs, None, bopts)
    return xa_obj_emit_elf_with_dbg(bundle, cmod0, tgt_desc)

# Emit AArch64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
# local
def xa_obj_fs_a64_ret_err(ret_ty, on_err, acc):
    v = (on_err if numberp(on_err) else 0)
    if al_equal(ret_ty, "void"):
        return cons([sym("ret")], acc)
    elif (al_equal(ret_ty, "f64") or al_equal(ret_ty, "f32")):
        return cons([sym("ret")], cons([sym("fmov-dx"), 0, 0], cons([sym("movz"), 0, 0, 0], acc)))
    else:
        return cons([sym("ret")], xa_be_a64_emit_imm64_onto(0, v, acc))

# Emit the 5 AArch64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
# local
def xa_obj_fs_a64_lifecycle(lib_pfx):
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    return [
        [sym("lbl"), (pfx + "alien_abi_version")],
        [sym("movz"), 0, 1, 0],
        [sym("ret")],
        [sym("lbl"), (pfx + "alien_lib_thread_detach")],
        [sym("movz"), 0, 0, 0],
        [sym("ret")],
        [sym("lbl"), (pfx + "alien_last_error")],
        [sym("adr-lbl"), 9, "rt_lib_fs_guard"],
        [sym("ldar-x"), 10, 9],
        [sym("cmp-i"), 10, 2],
        [sym("bcond"), "eq", ".Lfs_a64_le_ovf"],
        [sym("cmp-i"), 10, 5],
        [sym("bcond"), "eq", ".Lfs_a64_le_shut"],
        [sym("cmp-i"), 10, 4],
        [sym("bcond"), "eq", ".Lfs_a64_le_un"],
        [sym("cmp-i"), 10, 6],
        [sym("bcond"), "eq", ".Lfs_a64_le_un"],
        [sym("movz"), 0, 0, 0],
        [sym("ret")],
        [sym("lbl"), ".Lfs_a64_le_ovf"],
        [sym("adr-lbl"), 0, "rt_fs_msg_ovf"],
        [sym("ret")],
        [sym("lbl"), ".Lfs_a64_le_shut"],
        [sym("adr-lbl"), 0, "rt_fs_msg_shut"],
        [sym("ret")],
        [sym("lbl"), ".Lfs_a64_le_un"],
        [sym("adr-lbl"), 0, "rt_fs_msg_uninit"],
        [sym("ret")],
        [sym("lbl"), (pfx + "alien_lib_shutdown")],
        [sym("adr-lbl"), 9, "rt_lib_fs_guard"],
        [sym("movz"), 10, 3, 0],
        [sym("stlr-x"), 10, 9],
        [sym("movz"), 0, 0, 0],
        [sym("ret")],
        [sym("lbl"), (pfx + "alien_lib_init")],
        [sym("adr-lbl"), 9, "rt_lib_fs_guard"],
        [sym("lbl"), ".Lfs_a64_init_lp"],
        [sym("ldaxr-x"), 10, 9],
        [sym("cmp-i"), 10, 1],
        [sym("bcond"), "eq", ".Lfs_a64_init_go"],
        [sym("cmp-i"), 10, 4],
        [sym("bcond"), "eq", ".Lfs_a64_init_go"],
        [sym("cbz"), 10, ".Lfs_a64_init_ok"],
        [sym("cmp-i"), 10, 2],
        [sym("bcond"), "eq", ".Lfs_a64_init_ok"],
        [sym("movz"), 11, 5, 0],
        [sym("stlxr-x"), 12, 11, 9],
        [sym("cbnz"), 12, ".Lfs_a64_init_lp"],
        [sym("movn"), 0, 0, 0],
        [sym("ret")],
        [sym("lbl"), ".Lfs_a64_init_go"],
        [sym("movz"), 11, 0, 0],
        [sym("stlxr-x"), 12, 11, 9],
        [sym("cbnz"), 12, ".Lfs_a64_init_lp"],
        [sym("lbl"), ".Lfs_a64_init_ok"],
        [sym("movz"), 0, 0, 0],
        [sym("ret")]
    ]

# Positive AArch64 helper MIR audit: opcode allowlist + no `x28` + split code/data target + path/slot-sound frame proof.
# local
def xa_obj_fs_a64_inst_ok_p(ins):
    op = (head(ins) if pairp(ins) else None)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")):
        return True
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adrp-ldr-lbl")):
        return al_bool((not al_equal(nth(1, ins), 28)))
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mov-sp")) or al_equal(__xar_case_k, sym("add-sp")) or al_equal(__xar_case_k, sym("sub-sp")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")):
        return (al_bool((not al_equal(nth(1, ins), 28))) and al_bool((not al_equal(nth(2, ins), 28))))
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("ldp-off")):
        return (
            al_bool((not al_equal(nth(1, ins), 28))) and
            (al_bool((not al_equal(nth(2, ins), 28))) and al_bool((not al_equal(nth(3, ins), 28))))
        )
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return (
            al_bool((not al_equal(nth(1, ins), 28))) and
            (
                al_bool((not al_equal(nth(2, ins), 28))) and
                (al_bool((not al_equal(nth(3, ins), 28))) and al_bool((not al_equal(nth(4, ins), 28))))
            )
        )
    elif al_equal(__xar_case_k, sym("otherwise")):
        return None
    else:
        return None

# local
def xa_obj_fs_a64_local_defs(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_obj_fs_a64_local_defs(tail(xs), (map_put(m, nth(1, ins), True) if (pairp(ins) and al_eq(head(ins), sym("lbl"))) else m))

# local
def xa_obj_fs_a64_ctl_target(ins):
    if (not pairp(ins)):
        return None
    else:
        __xar_case_k = head(ins)
        if al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("bl")):
            return nth(1, ins)
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")):
            return nth(2, ins)
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
            return nth(3, ins)
        elif al_equal(__xar_case_k, sym("otherwise")):
            return None
        else:
            return None

# local
def xa_obj_fs_a64_data_target(ins):
    if (not pairp(ins)):
        return None
    else:
        __xar_case_k = head(ins)
        if al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adrp-ldr-lbl")):
            return nth(2, ins)
        elif al_equal(__xar_case_k, sym("otherwise")):
            return None
        else:
            return None

# local
def xa_obj_fs_a64_csave_p(r):
    return (
        numberp(r) and
        (
            (al_bool((r >= 19)) and al_bool((r <= 27))) or
            (al_bool(al_num_eq(r, 29)) or al_bool(al_num_eq(r, 30)))
        )
    )

# local
def xa_obj_fs_a64_wr_reg(ins):
    op = (head(ins) if pairp(ins) else None)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adrp-ldr-lbl")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("mov-sp")) or al_equal(__xar_case_k, sym("add-sp")) or al_equal(__xar_case_k, sym("sub-sp")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldar-x")):
        return nth(1, ins)
    elif al_equal(__xar_case_k, sym("otherwise")):
        return -1
    else:
        return None

# Split AArch64 helper body into layout-ordered blocks `(lbl . insts)`.
# local
def xa_obj_fs_a64_split_blks(xs, cur, insts, acc):
    if (xs is None):
        return reverse(cons(cons(cur, reverse(insts)), acc))
    elif (pairp(head(xs)) and al_eq(head(head(xs)), sym("lbl"))):
        return xa_obj_fs_a64_split_blks(tail(xs), nth(1, head(xs)), None, cons(cons(cur, reverse(insts)), acc))
    else:
        return xa_obj_fs_a64_split_blks(tail(xs), cur, cons(head(xs), insts), acc)

# Parse contiguous AArch64 canonical prologue starting at `(stp-pre 29 30 31 -2) (mov-rr 29 31)` with NO interior labels.
# Requires every prologue store strictly below saved `x29`/`x30` (`off <= -8`, `stp-off <= -16`) and disjoint from prior slots.
# local
def xa_obj_fs_a64_parse_prol_saves(xs, slot_m, s_offs):
    if (xs is None):
        return [slot_m, s_offs, None]
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if ((al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12")) or al_eq(op, sym("sub-ext"))) and
            al_equal(nth(1, ins), 31) and
            al_equal(nth(2, ins), 31)):
            return xa_obj_fs_a64_parse_prol_saves(tail(xs), slot_m, s_offs)
        elif (al_eq(op, sym("stp-off")) and
            al_equal(nth(3, ins), 29) and
            numberp(nth(4, ins)) and
            al_truthy((
                lambda b0:
                    (
                        al_bool((b0 <= -16)) and
                        (
                            al_bool((not al_truthy(xa_obj_fs_off_hits_slot_p(b0, s_offs)))) and
                            al_bool((not al_truthy(xa_obj_fs_off_hits_slot_p(al_wrap((b0 + 8)), s_offs))))
                        )
                    )
            )(al_wrap((nth(4, ins) * 8))))):
            r1 = nth(1, ins)
            r2 = nth(2, ins)
            b0 = al_wrap((nth(4, ins) * 8))
            b1 = al_wrap((b0 + 8))
            m1 = (map_put(slot_m, r1, b0) if ((r1 >= 19) and (r1 <= 27)) else slot_m)
            m2 = (map_put(m1, r2, b1) if ((r2 >= 19) and (r2 <= 27)) else m1)
            return xa_obj_fs_a64_parse_prol_saves(tail(xs), m2, cons(b1, cons(b0, s_offs)))
        elif ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and
            al_equal(nth(2, ins), 29) and
            numberp(nth(3, ins)) and
            (nth(3, ins) <= -8) and
            (not al_truthy(xa_obj_fs_off_hits_slot_p(nth(3, ins), s_offs)))):
            r1 = nth(1, ins)
            off = nth(3, ins)
            return xa_obj_fs_a64_parse_prol_saves(tail(xs), (map_put(slot_m, r1, off) if ((r1 >= 19) and (r1 <= 27)) else slot_m), cons(off, s_offs))
        elif (al_eq(op, sym("movz")) or al_eq(op, sym("movk")) or al_eq(op, sym("nop"))):
            if al_equal(nth(1, ins), 16):
                return xa_obj_fs_a64_parse_prol_saves(tail(xs), slot_m, s_offs)
            else:
                return [slot_m, s_offs, xs]
        else:
            return [slot_m, s_offs, xs]

# local
def xa_obj_fs_a64_parse_prol(fr):
    if (pairp(fr) and
        pairp(tail(fr)) and
        al_equal(head(fr), [sym("stp-pre"), 29, 30, 31, -2]) and
        al_equal(nth(1, fr), [sym("mov-rr"), 29, 31])):
        return xa_obj_fs_a64_parse_prol_saves(tail(tail(fr)), {}, None)
    else:
        return None

# Walk backwards from epilogue teardown; first-seen (last-before-ret) restore per reg is its final architectural value.
# local
def xa_obj_fs_a64_collect_restores(rev_prev, m):
    if (rev_prev is None):
        return m
    else:
        ins = head(rev_prev)
        op = (head(ins) if pairp(ins) else None)
        if (al_eq(op, sym("ldp-off")) and al_equal(nth(3, ins), 29)):
            r1 = nth(1, ins)
            r2 = nth(2, ins)
            b0 = al_wrap((nth(4, ins) * 8))
            m1 = (map_put(m, r1, b0) if ((r1 >= 19) and (r1 <= 27) and (not (r1 in m))) else m)
            m2 = (map_put(m1, r2, al_wrap((b0 + 8))) if ((r2 >= 19) and (r2 <= 27) and (not (r2 in m1))) else m1)
            return xa_obj_fs_a64_collect_restores(tail(rev_prev), m2)
        elif ((al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))) and
            al_equal(nth(2, ins), 29) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 27)):
            r = nth(1, ins)
            return xa_obj_fs_a64_collect_restores(tail(rev_prev), (m if (r in m) else map_put(m, r, nth(3, ins))))
        else:
            return m

# 2-state CFG frame proof for AArch64 helpers (`'pre` vs `'framed`, `bl` restricted to `need`, immutable saved slots, reachable-only emit).
# local
def xa_obj_fs_a64_blk_step(xs, st, slot_m, s_offs, code_ok, need, prev, succs):
    if (xs is None):
        return [True, st, slot_m, s_offs, succs]
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if (al_eq(st, sym("pre")) and al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2])):
            pr = xa_obj_fs_a64_parse_prol(xs)
            if (pr is None):
                return [None, None, None, None, None]
            else:
                return xa_obj_fs_a64_blk_step(nth(2, pr), sym("framed"), nth(0, pr), nth(1, pr), code_ok, need, None, succs)
        else:
            ctl = xa_obj_fs_a64_ctl_target(ins)
            dat = xa_obj_fs_a64_data_target(ins)
            wr1 = (nth(1, ins) if al_eq(op, sym("ldp-off")) else xa_obj_fs_a64_wr_reg(ins))
            wr2 = (nth(2, ins) if al_eq(op, sym("ldp-off")) else -1)
            is_b = al_eq(op, sym("b"))
            is_bl = al_eq(op, sym("bl"))
            is_tail = ((stringp(ctl) and al_bool((ctl in need))) if al_truthy(is_b) else None)
            is_exit = (True if al_eq(op, sym("ret")) else is_tail)
            is_cond = (
                al_eq(op, sym("bcond")) or
                (
                    al_eq(op, sym("bcond-far")) or
                    (
                        al_eq(op, sym("cbz")) or
                        (
                            al_eq(op, sym("cbnz")) or
                            (
                                al_eq(op, sym("cbz-far")) or
                                (
                                    al_eq(op, sym("cbnz-far")) or
                                    (
                                        al_eq(op, sym("tbz")) or
                                        (al_eq(op, sym("tbnz")) or (al_eq(op, sym("tbz-far")) or al_eq(op, sym("tbnz-far"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
            is_stp = al_eq(op, sym("stp-off"))
            is_str = (
                al_eq(op, sym("stur-x")) or
                (
                    al_eq(op, sym("str-x")) or
                    (
                        al_eq(op, sym("stur-w")) or
                        (al_eq(op, sym("str-w")) or (al_eq(op, sym("stur-b")) or al_eq(op, sym("str-b"))))
                    )
                )
            )
            bad_store = al_or(
                (
                    (
                        True
                        if (not al_eq(st, sym("framed")))
                        else (
                            True
                            if (not al_equal(nth(3, ins), 29))
                            else (
                                True
                                if (not numberp(nth(4, ins)))
                                else (
                                    True
                                    if (al_wrap((nth(4, ins) * 8)) > -16)
                                    else al_or(
                                        xa_obj_fs_off_hits_slot_p(al_wrap((nth(4, ins) * 8)), s_offs),
                                        lambda: xa_obj_fs_off_hits_slot_p(al_wrap((al_wrap((nth(4, ins) * 8)) + 8)), s_offs)
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(is_stp)
                    else None
                ),
                lambda: (
                    (
                        True
                        if (not al_eq(st, sym("framed")))
                        else (
                            True
                            if (not al_equal(nth(2, ins), 29))
                            else (
                                True
                                if (not numberp(nth(3, ins)))
                                else (True if (nth(3, ins) > -8) else xa_obj_fs_off_hits_slot_p(nth(3, ins), s_offs))
                            )
                        )
                    )
                    if al_truthy(is_str)
                    else None
                )
            )
            is_epil_mov_sp = (
                al_eq(st, sym("framed")) and
                (
                    al_equal(ins, [sym("mov-rr"), 31, 29]) and
                    (pairp(tail(xs)) and al_equal(head(tail(xs)), [sym("ldp-post"), 29, 30, 31, 2]))
                )
            )
            is_epil_ldp = (
                (
                    (
                        (
                            lambda nx:
                                (
                                    lambda nop:
                                        (
                                            al_eq(nop, sym("ret")) or
                                            (al_eq(nop, sym("b")) and (stringp(nth(1, nx)) and al_bool((nth(1, nx) in need))))
                                        )
                                )((head(nx) if pairp(nx) else None))
                        )(head(tail(xs)))
                        if pairp(tail(xs))
                        else None
                    )
                    if al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2])
                    else None
                )
                if al_eq(st, sym("framed"))
                else None
            )
            epil_ok = (
                True
                if ((not al_eq(st, sym("framed"))) or (not al_truthy(is_exit)))
                else (
                    (
                        (
                            (
                                xa_obj_fs_slots_match_p(map_keys(slot_m), slot_m, xa_obj_fs_a64_collect_restores(tail(tail(prev)), {}))
                                if al_equal(nth(1, prev), [sym("mov-rr"), 31, 29])
                                else None
                            )
                            if al_equal(head(prev), [sym("ldp-post"), 29, 30, 31, 2])
                            else None
                        )
                        if pairp(tail(prev))
                        else None
                    )
                    if pairp(prev)
                    else None
                )
            )
            wr_ok = (
                (
                    al_bool((not al_equal(wr1, 31))) and
                    (
                        al_bool((not al_equal(wr2, 31))) and
                        (
                            al_bool((not al_truthy(xa_obj_fs_a64_csave_p(wr1)))) and
                            al_bool((not al_truthy(xa_obj_fs_a64_csave_p(wr2))))
                        )
                    )
                )
                if al_eq(st, sym("pre"))
                else (
                    (
                        al_bool((not al_equal(wr2, 31))) and
                        (
                            al_bool((not al_equal(wr1, 29))) and
                            (
                                al_bool((not al_equal(wr1, 30))) and
                                (
                                    al_bool((not al_equal(wr2, 29))) and
                                    (
                                        al_bool((not al_equal(wr2, 30))) and
                                        (
                                            (al_bool((not al_truthy(xa_obj_fs_a64_csave_p(wr1)))) or al_bool((wr1 in slot_m))) and
                                            (al_bool((not al_truthy(xa_obj_fs_a64_csave_p(wr2)))) or al_bool((wr2 in slot_m)))
                                        )
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy((True if (not al_equal(wr1, 31)) else is_epil_mov_sp))
                    else None
                )
            )
            ok = (
                (
                    (
                        (
                            (
                                (
                                    ((epil_ok if al_truthy(wr_ok) else None) if (not al_truthy(bad_store)) else None)
                                    if al_truthy((
                                        True
                                        if al_eq(st, sym("pre"))
                                        else (
                                            (True if (not al_eq(op, sym("ldp-post"))) else is_epil_ldp)
                                            if (not al_eq(op, sym("stp-pre")))
                                            else None
                                        )
                                    ))
                                    else None
                                )
                                if (al_eq(st, sym("framed")) or
                                    ((not al_truthy(is_bl)) and
                                        (not al_eq(op, sym("stp-pre"))) and
                                        (not al_eq(op, sym("ldp-post")))))
                                else None
                            )
                            if ((dat is None) or (al_eq(op, sym("adr-ldr-x")) and al_equal(dat, "rt_val_t")))
                            else None
                        )
                        if al_truthy((
                            is_bl
                            if al_truthy(is_bl)
                            else (al_bool((ctl is None)) or (al_bool((not stringp(ctl))) or al_bool((ctl in code_ok))))
                        ))
                        else None
                    )
                    if ((not al_truthy(is_bl)) or (stringp(ctl) and (ctl in need)))
                    else None
                )
                if al_truthy(xa_obj_fs_a64_inst_ok_p(ins))
                else None
            )
            if (not al_truthy(ok)):
                return [None, None, None, None, None]
            elif al_truthy(is_exit):
                return [True, st, slot_m, s_offs, succs]
            elif (al_truthy(is_b) and (not (ctl is None))):
                return [True, st, slot_m, s_offs, cons([ctl, st, slot_m, s_offs], succs)]
            elif (al_truthy(is_cond) and (not (ctl is None))):
                return xa_obj_fs_a64_blk_step(tail(xs), st, slot_m, s_offs, code_ok, need, cons(ins, prev), cons([ctl, st, slot_m, s_offs], succs))
            else:
                return xa_obj_fs_a64_blk_step(tail(xs), st, slot_m, s_offs, code_ok, need, cons(ins, prev), succs)

# local
def xa_obj_fs_a64_cfg_audit(wl, bmap, nmap, code_ok, need, seen):
    if (wl is None):
        return seen
    else:
        it = head(wl)
        lbl = nth(0, it)
        st = nth(1, it)
        sm = nth(2, it)
        so = nth(3, it)
        prev = seen.get(lbl)
        if (not (prev is None)):
            if (al_eq(nth(0, prev), st) and al_equal(nth(1, prev), sm) and al_equal(nth(2, prev), so)):
                return xa_obj_fs_a64_cfg_audit(tail(wl), bmap, nmap, code_ok, need, seen)
            else:
                return None
        elif (not (lbl in bmap)):
            return None
        else:
            ins = bmap.get(lbl)
            r = xa_obj_fs_a64_blk_step(ins, st, sm, so, code_ok, need, None, None)
            if (head(r) is None):
                return None
            else:
                ft_p = (
                    lambda rv:
                        (
                            True
                            if (rv is None)
                            else (
                                lambda op:
                                    (al_bool((not al_eq(op, sym("ret")))) and al_bool((not al_eq(op, sym("b")))))
                            )((head(head(rv)) if pairp(head(rv)) else None))
                        )
                )(reverse(ins))
                nxt = (nmap.get(lbl) if al_truthy(ft_p) else None)
                wl1 = (tail(wl) if (nxt is None) else cons([nxt, nth(1, r), nth(2, r), nth(3, r)], tail(wl)))
                return xa_obj_fs_a64_cfg_audit(xa_append_fast(nth(4, r), wl1), bmap, nmap, code_ok, need, map_put(seen, lbl, [st, sm, so]))

# local
def xa_obj_fs_a64_strip_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(tail(xs)) and
        pairp(tail(tail(xs))) and
        al_equal(head(xs), [sym("ldr-x"), 16, 28, 504]) and
        al_equal(nth(1, xs), [sym("cmp-sp"), 31, 16]) and
        al_equal(nth(2, xs), [sym("bcond"), "ls", "rt_sb_stack_err"])):
        return xa_obj_fs_a64_strip_loop(tail(tail(tail(xs))), acc)
    elif al_equal(head(xs), [sym("str-x"), 31, 28, 224]):
        return xa_obj_fs_a64_strip_loop(tail(xs), acc)
    else:
        return xa_obj_fs_a64_strip_loop(tail(xs), cons(head(xs), acc))

# local
def xa_obj_fs_a64_strip_fn(ir, need):
    if ((ir is None) or (not pairp(head(ir))) or (not al_eq(head(head(ir)), sym("lbl")))):
        return None
    else:
        flbl = nth(1, head(ir))
        body = xa_obj_fs_a64_strip_loop(tail(ir), None)
        code_ok = xa_obj_fs_a64_local_defs(ir, need)
        blks = xa_obj_fs_a64_split_blks(body, flbl, None, None)
        bmap = xa_be_x64_leaf_blk_map(blks, {})
        nmap = xa_be_x64_leaf_next_map(blks, {})
        seen = (
            None
            if (body is None)
            else xa_obj_fs_a64_cfg_audit([[flbl, sym("pre"), {}, None]], bmap, nmap, code_ok, need, {})
        )
        if (seen is None):
            return None
        else:
            return xa_obj_fs_keep_seen_blks(blks, seen, True, None)

# Emit one AArch64 freestanding export trampoline: single acquire load fast path + linearizable single-word LL/SC CAS slow path.
# local
def xa_obj_fs_a64_tramp(d, flbl, idx, fn_lbl_map, need):
    c_sym = xa_ffi_exp_c_sym(d)
    params = xa_ffi_exp_params(d)
    ret_ty = str(xa_ffi_exp_ret(d))
    on_err = xa_ffi_exp_on_error(d)
    untag0 = xa_be_a64_leaf_untag_clone_try(d, flbl, idx)
    clone0 = (xa_be_a64_leaf_clone_try(d, flbl, idx) if (untag0 is None) else untag0)
    untag_p = al_bool((not (untag0 is None)))
    cl_res = (cons(clone0, need) if (not (clone0 is None)) else (None if (not al_truthy(xa_obj_fs_call_sig_ok_p(params, ret_ty))) else (
        lambda req_fx:
            (
                lambda cl:
                    (
                        lambda rc:
                            (
                                None
                                if (cl is None)
                                else cons(
                                    xa_append_fast(
                                        [[sym("stp-pre"), 29, 30, 31, -2], [sym("bl"), flbl], [sym("ldp-post"), 29, 30, 31, 2]],
                                        rc
                                    ),
                                    xa_obj_fs_merge_keys(map_keys(cl), need)
                                )
                            )
                    )(([[sym("sbfm"), 0, 0, 3, 63], [sym("ret")]] if (al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")) else ([[sym("cmp-i"), 0, 7], [sym("cset"), 0, "ne"], [sym("ret")]] if al_equal(ret_ty, "bool") else [[sym("ret")]])))
            )(xa_obj_fs_air_closure([cons(flbl, req_fx)], idx, fn_lbl_map, {}))
    )((al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")))))
    if (cl_res is None):
        raise RuntimeError(("--freestanding requires zero-GC pure-scalar exports (failed on " + c_sym + ")"))
    else:
        body = head(cl_res)
        need1 = tail(cl_res)
        l_slow = (".Lfs_a64_slow_" + c_sym)
        l_cas = (".Lfs_a64_cas_" + c_sym)
        l_tag = (".Lfs_a64_tag_" + c_sym)
        l_ovf = (".Lfs_a64_ovf_" + c_sym)
        l_ocas = (".Lfs_a64_ocas_" + c_sym)
        l_uninit = (".Lfs_a64_un_" + c_sym)
        l_sh = (".Lfs_a64_sh_" + c_sym)
        l_shw = (".Lfs_a64_shw_" + c_sym)
        l_retu = (".Lfs_a64_ru_" + c_sym)
        g0 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: cons([sym("cbnz"), 9, l_slow], __th_3))(cons([sym("ldar-x"), 9, 9], __th_2))
                )(cons([sym("adr-lbl"), 9, "rt_lib_fs_guard"], __th_1))
        )([[sym("lbl"), c_sym]])
        g1 = xa_be_a64_leaf_check_args(params, 0, l_slow, g0)
        g2 = (
            cons([sym("lbl"), l_tag], g1)
            if al_truthy(untag_p)
            else xa_be_a64_leaf_tag_args(params, 0, cons([sym("lbl"), l_tag], g1))
        )
        s0 = xa_be_a64_leaf_check_args(params, 0, l_ovf, [[sym("lbl"), l_slow]])
        s1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        (
                                                                                                                            lambda __th_15:
                                                                                                                                (
                                                                                                                                    lambda __th_16:
                                                                                                                                        (
                                                                                                                                            lambda __th_17:
                                                                                                                                                (
                                                                                                                                                    lambda __th_18:
                                                                                                                                                        (
                                                                                                                                                            lambda __th_19:
                                                                                                                                                                (
                                                                                                                                                                    lambda __th_20:
                                                                                                                                                                        (
                                                                                                                                                                            lambda __th_21:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda __th_22:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda __th_23:
                                                                                                                                                                                                (
                                                                                                                                                                                                    lambda __th_24:
                                                                                                                                                                                                        (
                                                                                                                                                                                                            lambda __th_25:
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    lambda __th_26:
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            lambda __th_27:
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    lambda __th_28:
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            lambda __th_29:
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    lambda __th_30:
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            lambda __th_31:
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    lambda __th_32:
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            lambda __th_33:
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    lambda __th_34:
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            lambda __th_35:
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    lambda __th_36:
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            lambda __th_37:
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    lambda __th_38:
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            lambda __th_39:
                                                                                                                                                                                                                                                                                                                                xa_obj_fs_a64_ret_err(ret_ty, on_err, __th_39)
                                                                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), l_retu], __th_38))
                                                                                                                                                                                                                                                                                                                )(cons([sym("cbnz"), 12, l_slow], __th_37))
                                                                                                                                                                                                                                                                                                        )(cons([sym("stlxr-x"), 12, 11, 9], __th_36))
                                                                                                                                                                                                                                                                                                )(cons([sym("movz"), 11, 6, 0], __th_35))
                                                                                                                                                                                                                                                                                        )(cons([sym("lbl"), l_shw], __th_34))
                                                                                                                                                                                                                                                                                )(cons([sym("bcond"), "ne", l_retu], __th_33))
                                                                                                                                                                                                                                                                        )(cons([sym("cmp-i"), 10, 5], __th_32))
                                                                                                                                                                                                                                                                )(cons([sym("bcond"), "eq", l_shw], __th_31))
                                                                                                                                                                                                                                                        )(cons([sym("cmp-i"), 10, 3], __th_30))
                                                                                                                                                                                                                                                )(cons([sym("lbl"), l_sh], __th_29))
                                                                                                                                                                                                                                        )(cons([sym("b"), l_retu], __th_28))
                                                                                                                                                                                                                                )(cons([sym("cbnz"), 12, l_slow], __th_27))
                                                                                                                                                                                                                        )(cons([sym("stlxr-x"), 12, 11, 9], __th_26))
                                                                                                                                                                                                                )(cons([sym("movz"), 11, 4, 0], __th_25))
                                                                                                                                                                                                        )(cons([sym("bcond"), "ne", l_sh], __th_24))
                                                                                                                                                                                                )(cons([sym("cmp-i"), 10, 1], __th_23))
                                                                                                                                                                                        )(cons([sym("lbl"), l_uninit], __th_22))
                                                                                                                                                                                )(cons([sym("b"), l_retu], __th_21))
                                                                                                                                                                        )(cons([sym("cbnz"), 12, l_ocas], __th_20))
                                                                                                                                                                )(cons([sym("stlxr-x"), 12, 11, 9], __th_19))
                                                                                                                                                        )(cons([sym("movz"), 11, 2, 0], __th_18))
                                                                                                                                                )(cons([sym("cbnz"), 10, l_uninit], __th_17))
                                                                                                                                        )(cons([sym("bcond"), "eq", l_retu], __th_16))
                                                                                                                                )(cons([sym("cmp-i"), 10, 2], __th_15))
                                                                                                                        )(cons([sym("ldaxr-x"), 10, 9], __th_14))
                                                                                                                )(cons([sym("lbl"), l_ocas], __th_13))
                                                                                                        )(cons([sym("adr-lbl"), 9, "rt_lib_fs_guard"], __th_12))
                                                                                                )(cons([sym("lbl"), l_ovf], __th_11))
                                                                                        )(cons([sym("b"), l_tag], __th_10))
                                                                                )(cons([sym("cbnz"), 12, l_cas], __th_9))
                                                                        )(cons([sym("stlxr-x"), 12, 11, 9], __th_8))
                                                                )(cons([sym("movz"), 11, 0, 0], __th_7))
                                                        )(cons([sym("bcond"), "ne", l_uninit], __th_6))
                                                )(cons([sym("cmp-i"), 10, 2], __th_5))
                                        )(cons([sym("cbz"), 10, l_tag], __th_4))
                                )(cons([sym("ldaxr-x"), 10, 9], __th_3))
                        )(cons([sym("lbl"), l_cas], __th_2))
                )(cons([sym("adr-lbl"), 9, "rt_lib_fs_guard"], __th_1))
        )(s0)
        return cons(xa_rev_prepend(g2, xa_append_fast(body, reverse(s1))), need1)

# local
def xa_obj_fs_a64_emit_helpers(u_irs, need, acc):
    if (u_irs is None):
        return xa_obj_flatten_irs_rev(reverse(acc), None)
    else:
        ir = head(u_irs)
        lbl = (
            nth(1, head(ir))
            if (pairp(ir) and pairp(head(ir)) and al_eq(head(head(ir)), sym("lbl")))
            else None
        )
        if (stringp(lbl) and (lbl in need)):
            st = xa_obj_fs_a64_strip_fn(ir, need)
            if (st is None):
                raise RuntimeError(("--freestanding rejected non-freestanding AArch64 helper " + lbl))
            else:
                return xa_obj_fs_a64_emit_helpers(tail(u_irs), need, cons(st, acc))
        else:
            return xa_obj_fs_a64_emit_helpers(tail(u_irs), need, acc)

# local
def xa_obj_fs_a64_tramps_loop(exps, fn_lbl_map, idx, need, acc):
    if (exps is None):
        return cons(xa_obj_flatten_irs_rev(reverse(acc), None), need)
    else:
        d = head(exps)
        flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map)
        r = xa_obj_fs_a64_tramp(d, flbl, idx, fn_lbl_map, need)
        return xa_obj_fs_a64_tramps_loop(tail(exps), fn_lbl_map, idx, tail(r), cons(head(r), acc))

# Collect any control/data label referenced in AArch64 freestanding IR that is missing from `def-m`.
# local
def xa_obj_fs_a64_ext_refs(insts, def_m, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        c = xa_obj_fs_a64_ctl_target(ins)
        d = xa_obj_fs_a64_data_target(ins)
        lbl = (c if stringp(c) else d)
        return xa_obj_fs_a64_ext_refs(tail(insts), def_m, (cons(lbl, acc) if (stringp(lbl) and (def_m.get(lbl) is None)) else acc))

# Build freestanding zero-GC, zero-libc, `0`-undefined-symbol AArch64 IR payload for `xa-obj-a64-build-bundle`.
def xa_obj_build_a64_freestanding_ir(lmod1, cmod0, top_fn, exps, exts, cbs, lib_pfx, fn_lbl_map, u_irs):
    _v = xa_obj_fs_validate(lmod1, cmod0, top_fn, exps, exts, cbs)
    idx = xa_be_a64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, {})
    tr = xa_obj_fs_a64_tramps_loop(exps, fn_lbl_map, idx, {}, None)
    help_ir = xa_obj_fs_a64_emit_helpers(u_irs, tail(tr), None)
    code_all = xa_append_fast(xa_obj_fs_a64_lifecycle(lib_pfx), xa_append_fast(head(tr), help_ir))
    data_all = xa_be_a64_x86data_to_a64_loop(xa_obj_fs_data_x64(), None)
    def_m = xa_obj_fs_a64_local_defs(data_all, xa_obj_fs_a64_local_defs(code_all, {}))
    ext_syms = xa_obj_fs_a64_ext_refs(code_all, def_m, None)
    _z = (
        True
        if (ext_syms is None)
        else raise_err(("--freestanding internal error: unresolved AArch64 external symbols: " + str(ext_syms)))
    )
    gdefs = xa_append_fast(xa_obj_life_names_opt(lib_pfx, None), xa_obj_export_c_syms(exps, None))
    return [code_all, data_all, 0, gdefs, None, xa_cmod_xcmdbg(cmod0)]

