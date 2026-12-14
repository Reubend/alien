# [Alien pure view (python) | 107 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Recognizes reserved `xa-std-*`, `xa-pvec-*`, and `__xa_*` internal names that sandboxed code may not redefine.
def xa_sb_std_or_int_name_p(s):
    low = string_downcase(s)
    return (
        (al_bool((al_len(low) >= 7)) and al_equal(al_sub(low, 0, 7), "xa-std-")) or
        (
            (al_bool((al_len(low) >= 8)) and al_equal(al_sub(low, 0, 8), "xa-pvec-")) or
            (al_bool((al_len(low) >= 5)) and al_equal(al_sub(low, 0, 5), "__xa_"))
        )
    )

# Sandbox preflight rejecting top-level definitions that attempt to shadow `xa-std-*` or `__xa_*` names.
def xa_sb_check_no_std_redef(forms):
    if (forms is None):
        return True
    else:
        f0 = head(forms)
        f = (
            nth(2, f0)
            if (pairp(f0) and al_equal(head(f0), sym("__xa_mod_top")) and pairp(tail(tail(f0))))
            else f0
        )
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "defun") or
                al_equal(hn, "defun-local") or
                al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defvar")):
                nm = (xa_def_hdr_name(nth(1, f)) if pairp(tail(f)) else None)
                if ((not (nm is None)) and al_truthy(xa_sb_std_or_int_name_p(str(nm)))):
                    raise RuntimeError("Sandbox forbids redefining stdlib/internal functions")
                else:
                    return xa_sb_check_no_std_redef(tail(forms))
            else:
                return xa_sb_check_no_std_redef(tail(forms))
        else:
            return xa_sb_check_no_std_redef(tail(forms))

# Verifies a list is proper and bounded by `lim` elements under sandbox AST resource limits.
def xa_sb_check_proper_list(xs, lim):
    if (xs is None):
        return True
    elif (lim <= 0):
        raise RuntimeError("Sandbox quoted literal too large")
    elif pairp(xs):
        return xa_sb_check_proper_list(tail(xs), (lim - 1))
    else:
        raise RuntimeError("Sandbox improper list in code position")

# Explicit-stack quota checker bounding quoted-datum size (<=4096 conses) and nesting depth (<=128) in sandbox mode.
def xa_sb_check_quoted_loop(qstk, qcnt):
    if (qcnt > 4096):
        raise RuntimeError("Sandbox quoted literal too large")
    elif (qstk is None):
        return qcnt
    else:
        top = head(qstk)
        rem = tail(qstk)
        val = head(top)
        d = tail(top)
        if (d > 128):
            raise RuntimeError("Sandbox AST depth limit exceeded")
        elif pairp(val):
            s1 = cons(cons(tail(val), d), rem)
            return xa_sb_check_quoted_loop(cons(cons(head(val), (d + 1)), s1), (qcnt + 1))
        else:
            return xa_sb_check_quoted_loop(rem, qcnt)

# Validates a quoted literal against sandbox depth/size caps and charges its nodes to the 32,768 total AST budget.
def xa_sb_check_quoted(datum, depth, nodes):
    qcnt = xa_sb_check_quoted_loop([cons(datum, depth)], 0)
    nn = (nodes + (qcnt + 1))
    if (nn > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    else:
        return nn

# Walks a quasiquoted `__xa_vec_lit` element list under sandbox quotas, queueing depth-0 `,@` splices as code
# and other elements individually without treating tail sublists as dotted unquote/quasiquote forms.
def xa_sb_check_qq_vec(xs, d, qqd, qstk, astk, nodes, qcnt):
    if (qcnt > 4096):
        raise RuntimeError("Sandbox quoted literal too large")
    elif (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (xs is None):
        return xa_sb_check_qq_loop(qstk, astk, nodes, qcnt)
    elif (pairp(xs) is None):
        raise RuntimeError("Malformed vector literal")
    else:
        el = head(xs)
        rest = tail(xs)
        if (al_equal(qqd, 0) and
            pairp(el) and
            symbolp(head(el)) and
            al_equal(string_downcase(str(head(el))), "unquote-splicing")):
            if (xa_qq_one_arg_p(tail(el)) is None):
                raise RuntimeError("Sandbox improper list in code position")
            else:
                return xa_sb_check_qq_vec(rest, d, qqd, qstk, cons(cons(nth(1, el), (d + 1)), astk), (nodes + 2), (qcnt + 1))
        else:
            return xa_sb_check_qq_vec(rest, d, qqd, cons([el, (d + 1), qqd], qstk), astk, (nodes + 1), (qcnt + 1))

# Sandbox AST quota validator for `quasiquote` templates that bounds literal nodes while queueing depth-0 unquotes.
def xa_sb_check_qq_loop(qstk, astk, nodes, qcnt):
    if (qcnt > 4096):
        raise RuntimeError("Sandbox quoted literal too large")
    elif (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (qstk is None):
        return cons(astk, nodes)
    else:
        top = head(qstk)
        rem = tail(qstk)
        val = nth(0, top)
        d = nth(1, top)
        qqd = nth(2, top)
        if (d > 128):
            raise RuntimeError("Sandbox AST depth limit exceeded")
        elif (pairp(val) is None):
            return xa_sb_check_qq_loop(rem, astk, (nodes + 1), qcnt)
        else:
            hd = head(val)
            tl = tail(val)
            if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
                return xa_sb_check_qq_vec(tl, d, qqd, rem, astk, (nodes + 1), (qcnt + 1))
            elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "unquote")):
                if (xa_qq_one_arg_p(tl) is None):
                    raise RuntimeError("Sandbox improper list in code position")
                elif al_equal(qqd, 0):
                    return xa_sb_check_qq_loop(rem, cons(cons(head(tl), (d + 1)), astk), (nodes + 2), qcnt)
                else:
                    return xa_sb_check_qq_loop(cons([head(tl), (d + 1), (qqd - 1)], rem), astk, (nodes + 1), (qcnt + 1))
            elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "unquote-splicing")):
                if (xa_qq_one_arg_p(tl) is None):
                    raise RuntimeError("Sandbox improper list in code position")
                elif al_equal(qqd, 0):
                    raise RuntimeError("unquote-splicing (,@) only valid inside list quasiquote")
                else:
                    return xa_sb_check_qq_loop(cons([head(tl), (d + 1), (qqd - 1)], rem), astk, (nodes + 1), (qcnt + 1))
            elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "quasiquote")):
                if (xa_qq_one_arg_p(tl) is None):
                    raise RuntimeError("Sandbox improper list in code position")
                else:
                    return xa_sb_check_qq_loop(cons([head(tl), (d + 1), (qqd + 1)], rem), astk, (nodes + 1), (qcnt + 1))
            elif (al_equal(qqd, 0) and
                pairp(hd) and
                symbolp(head(hd)) and
                al_equal(string_downcase(str(head(hd))), "unquote-splicing")):
                if (xa_qq_one_arg_p(tail(hd)) is None):
                    raise RuntimeError("Sandbox improper list in code position")
                else:
                    return xa_sb_check_qq_loop(cons([tl, d, 0], rem), cons(cons(nth(1, hd), (d + 1)), astk), (nodes + 2), (qcnt + 1))
            else:
                s1 = cons([tl, d, qqd], rem)
                return xa_sb_check_qq_loop(cons([hd, (d + 1), qqd], s1), astk, (nodes + 1), (qcnt + 1))

# Pushes a proper list's elements onto the sandbox AST check stack while enforcing the 32,768-node budget.
def xa_sb_push_list_checked(xs, depth, stk, nodes):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (xs is None):
        return cons(stk, nodes)
    elif (pairp(xs) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        return xa_sb_push_list_checked(tail(xs), depth, cons(cons(head(xs), depth), stk), (nodes + 1))

# Validates type/struct declaration subtrees against sandbox proper-list, depth (<=128), and total node limits.
def xa_sb_check_decl_loop(dstk, nodes):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (dstk is None):
        return nodes
    else:
        top = head(dstk)
        rem = tail(dstk)
        node = head(top)
        d = tail(top)
        if (d > 128):
            raise RuntimeError("Sandbox AST depth limit exceeded")
        elif (pairp(node) is None):
            return xa_sb_check_decl_loop(rem, (nodes + 1))
        else:
            pr = xa_sb_push_list_checked(node, (d + 1), rem, (nodes + 1))
            return xa_sb_check_decl_loop(head(pr), tail(pr))

# Validates `let`/`let*` bindings and optional type annotations under sandbox AST depth and node caps.
def xa_sb_check_let_bnds(bnds, depth, stk, nodes):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (bnds is None):
        return cons(stk, nodes)
    elif (pairp(bnds) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        b = head(bnds)
        if ((pairp(b) is None) or (pairp(tail(b)) is None) or (not (tail(tail(b)) is None))):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            lhs = head(b)
            rhs = nth(1, b)
            if symbolp(lhs):
                return xa_sb_check_let_bnds(tail(bnds), depth, cons(cons(rhs, (depth + 2)), stk), (nodes + 2))
            elif (pairp(lhs) and symbolp(head(lhs)) and pairp(tail(lhs)) and (tail(tail(lhs)) is None)):
                nn = xa_sb_check_decl_loop([cons(nth(1, lhs), (depth + 2))], (nodes + 2))
                return xa_sb_check_let_bnds(tail(bnds), depth, cons(cons(rhs, (depth + 2)), stk), nn)
            else:
                raise RuntimeError("Sandbox improper list in code position")

# Validates `cond` clause shapes and charges their subexpressions to the sandbox AST node budget.
def xa_sb_check_cond_cls(cls, depth, stk, nodes):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (cls is None):
        return cons(stk, nodes)
    elif (pairp(cls) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            pr = xa_sb_push_list_checked(cl, (depth + 2), stk, (nodes + 1))
            return xa_sb_check_cond_cls(tail(cls), depth, head(pr), tail(pr))

# Validates `case` key datums as quoted literals and queues clause bodies under sandbox AST caps.
def xa_sb_check_case_cls(cls, depth, stk, nodes):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (cls is None):
        return cons(stk, nodes)
    elif (pairp(cls) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            nn = xa_sb_check_quoted(head(cl), (depth + 2), (nodes + 1))
            pr = xa_sb_push_list_checked(tail(cl), (depth + 2), stk, nn)
            return xa_sb_check_case_cls(tail(cls), depth, head(pr), tail(pr))

# Pushes pattern constructor arguments onto the sandbox pattern-complexity stack while counting `or` arity.
def xa_sb_push_pat_args(xs, depth, ordepth, pstk, nodes, arms):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (xs is None):
        return [pstk, nodes, arms]
    elif (pairp(xs) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        return xa_sb_push_pat_args(tail(xs), depth, ordepth, cons([head(xs), depth, ordepth], pstk), (nodes + 1), (arms + 1))

# Enforces sandbox limits on match patterns: depth <=128, `or` arity <=16, `or` nesting <=4, and Cartesian
# product <=64.
def xa_sb_check_pat_loop(pstk, nodes, orprod):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (pstk is None):
        return cons(nodes, orprod)
    else:
        top = head(pstk)
        rem = tail(pstk)
        pat = nth(0, top)
        d = nth(1, top)
        od = nth(2, top)
        if (d > 128):
            raise RuntimeError("Sandbox AST depth limit exceeded")
        elif (pairp(pat) is None):
            return xa_sb_check_pat_loop(rem, (nodes + 1), orprod)
        else:
            hd = head(pat)
            if symbolp(hd):
                hn = string_downcase(str(hd))
                if al_equal(hn, "quote"):
                    if ((pairp(tail(pat)) is None) or (not (tail(tail(pat)) is None))):
                        raise RuntimeError("Sandbox improper list in code position")
                    else:
                        nn = xa_sb_check_quoted(nth(1, pat), (d + 1), (nodes + 1))
                        return xa_sb_check_pat_loop(rem, nn, orprod)
                elif al_equal(hn, "__xa_vec_lit"):
                    _ok = xa_sb_check_proper_list(tail(pat), 4096)
                    nn = xa_sb_check_quoted(tail(pat), (d + 1), (nodes + 1))
                    return xa_sb_check_pat_loop(rem, nn, orprod)
                elif al_equal(hn, "or"):
                    nod = (od + 1)
                    pr = xa_sb_push_pat_args(tail(pat), (d + 1), nod, rem, (nodes + 1), 0)
                    arms = nth(2, pr)
                    mult = (arms if (arms > 1) else 1)
                    nprod = (orprod * mult)
                    if ((arms > 16) or (nod > 4) or (nprod > 64)):
                        raise RuntimeError("Sandbox match complexity limit exceeded: pattern or-expansion limit exceeded")
                    else:
                        return xa_sb_check_pat_loop(head(pr), nth(1, pr), nprod)
                else:
                    pr = xa_sb_push_pat_args(tail(pat), (d + 1), od, rem, (nodes + 1), 0)
                    return xa_sb_check_pat_loop(head(pr), nth(1, pr), orprod)
            else:
                pr = xa_sb_push_pat_args(pat, (d + 1), od, rem, (nodes + 1), 0)
                return xa_sb_check_pat_loop(head(pr), nth(1, pr), orprod)

# Validates all `match` clauses under sandbox pattern-expansion (total product <=256) and AST node caps.
def xa_sb_check_match_cls(cls, depth, stk, nodes, ormult):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (cls is None):
        return [stk, nodes, ormult]
    elif (pairp(cls) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            ppr = xa_sb_check_pat_loop([[head(cl), (depth + 2), 0]], (nodes + 1), 1)
            nn = head(ppr)
            nm = ((ormult + tail(ppr)) if (tail(ppr) > 1) else ormult)
            if (nm > 256):
                raise RuntimeError("Sandbox match complexity limit exceeded")
            else:
                pr = xa_sb_push_list_checked(tail(cl), (depth + 2), stk, nn)
                return xa_sb_check_match_cls(tail(cls), depth, head(pr), tail(pr), nm)

# Validates `recv-match` patterns, `:when` guards, bodies, and `:after` arms under sandbox complexity limits.
def xa_sb_check_recv_cls(cls, depth, stk, nodes, ormult):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (cls is None):
        return [stk, nodes, ormult]
    elif (pairp(cls) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            pat = head(cl)
            if (pairp(pat) and symbolp(head(pat)) and al_equal(string_downcase(str(head(pat))), ":after")):
                pr1 = xa_sb_push_list_checked(tail(pat), (depth + 2), stk, (nodes + 1))
                pr2 = xa_sb_push_list_checked(tail(cl), (depth + 2), head(pr1), tail(pr1))
                return xa_sb_check_recv_cls(tail(cls), depth, head(pr2), tail(pr2), ormult)
            else:
                ppr = xa_sb_check_pat_loop([[pat, (depth + 2), 0]], (nodes + 1), 1)
                nn = head(ppr)
                nm = ((ormult + tail(ppr)) if (tail(ppr) > 1) else ormult)
                if (nm > 256):
                    raise RuntimeError("Sandbox match complexity limit exceeded")
                else:
                    rest = tail(cl)
                    exprs = (
                        tail(rest)
                        if (pairp(rest) and symbolp(head(rest)) and al_equal(string_downcase(str(head(rest))), ":when"))
                        else rest
                    )
                    pr = xa_sb_push_list_checked(exprs, (depth + 2), stk, nn)
                    return xa_sb_check_recv_cls(tail(cls), depth, head(pr), tail(pr), nm)

# Validates typed `lambda`/`bind`/`mv-let` binders (bare symbols or 2-element `(sym Type)` pairs) under sandbox AST limits.
def xa_sb_check_lam_params(ps, depth, nodes):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (ps is None):
        return nodes
    elif (pairp(ps) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        p = head(ps)
        if symbolp(p):
            return xa_sb_check_lam_params(tail(ps), depth, (nodes + 1))
        elif (pairp(p) and symbolp(head(p)) and pairp(tail(p)) and (tail(tail(p)) is None)):
            nn = xa_sb_check_decl_loop([cons(nth(1, p), (depth + 2))], (nodes + 1))
            return xa_sb_check_lam_params(tail(ps), depth, nn)
        else:
            raise RuntimeError("Sandbox improper list in code position")

# Validates typed `defun` parameters (including optional type expressions and refinement predicates) under
# sandbox caps.
def xa_sb_check_typed_params(ps, depth, nodes):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (ps is None):
        return nodes
    elif (pairp(ps) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        p = head(ps)
        if symbolp(p):
            return xa_sb_check_typed_params(tail(ps), depth, (nodes + 1))
        elif (pairp(p) and symbolp(head(p)) and pairp(tail(p))):
            if (tail(tail(p)) is None):
                nn = xa_sb_check_decl_loop([cons(nth(1, p), (depth + 2))], (nodes + 1))
                return xa_sb_check_typed_params(tail(ps), depth, nn)
            elif (tail(tail(tail(p))) is None):
                nn = xa_sb_check_decl_loop([cons(nth(1, p), (depth + 2))], (nodes + 1))
                nn2 = xa_sb_ast_loop([cons(nth(2, p), (depth + 2))], nn, 0)
                return xa_sb_check_typed_params(tail(ps), depth, nn2)
            else:
                raise RuntimeError("Sandbox improper list in code position")
        else:
            raise RuntimeError("Sandbox improper list in code position")

# Ensures sandboxed `data` declarations do not define ADT variants shadowing `xa-std-*` or `__xa_*` names.
def xa_sb_check_data_vars(vs):
    if (vs is None):
        return True
    elif (pairp(vs) is None):
        raise RuntimeError("Sandbox improper list in code position")
    else:
        v = head(vs)
        vn = (str(v) if symbolp(v) else (str(head(v)) if (pairp(v) and symbolp(head(v))) else ""))
        if ((al_len(vn) > 0) and al_truthy(xa_sb_std_or_int_name_p(vn))):
            raise RuntimeError("Sandbox forbids redefining stdlib/internal functions")
        else:
            return xa_sb_check_data_vars(tail(vs))

# Per-special-form sandbox AST validator checking proper-list shapes, stdlib redefinition bans, and complexity caps.
def xa_sb_ast_form(hd, hn, args, depth, rem, nodes, ormult):
    if al_equal(hn, "quote"):
        if ((pairp(args) is None) or (not (tail(args) is None))):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            nn = xa_sb_check_quoted(head(args), (depth + 1), nodes)
            return xa_sb_ast_loop(rem, nn, ormult)
    elif al_equal(hn, "quasiquote"):
        if ((pairp(args) is None) or (not (tail(args) is None))):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            qpr = xa_sb_check_qq_loop([[head(args), (depth + 1), 0]], rem, (nodes + 1), 0)
            return xa_sb_ast_loop(head(qpr), tail(qpr), ormult)
    elif al_equal(hn, "__xa_vec_lit"):
        _ok = xa_sb_check_proper_list(args, 4096)
        nn = xa_sb_check_quoted(args, (depth + 1), nodes)
        return xa_sb_ast_loop(rem, nn, ormult)
    elif (al_equal(hn, "let") or al_equal(hn, "let*")):
        if (pairp(args) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            bpr = xa_sb_check_let_bnds(head(args), depth, rem, nodes)
            pr = xa_sb_push_list_checked(tail(args), (depth + 1), head(bpr), tail(bpr))
            return xa_sb_ast_loop(head(pr), tail(pr), ormult)
    elif al_equal(hn, "cond"):
        pr = xa_sb_check_cond_cls(args, depth, rem, nodes)
        return xa_sb_ast_loop(head(pr), tail(pr), ormult)
    elif al_equal(hn, "case"):
        if (pairp(args) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            cpr = xa_sb_check_case_cls(tail(args), depth, cons(cons(head(args), (depth + 1)), rem), (nodes + 1))
            return xa_sb_ast_loop(head(cpr), tail(cpr), ormult)
    elif al_equal(hn, "match"):
        if (pairp(args) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            mpr = xa_sb_check_match_cls(tail(args), depth, cons(cons(head(args), (depth + 1)), rem), (nodes + 1), ormult)
            return xa_sb_ast_loop(nth(0, mpr), nth(1, mpr), nth(2, mpr))
    elif al_equal(hn, "recv-match"):
        rpr = xa_sb_check_recv_cls(args, depth, rem, (nodes + 1), ormult)
        return xa_sb_ast_loop(nth(0, rpr), nth(1, rpr), nth(2, rpr))
    elif al_equal(hn, "lambda"):
        if (pairp(args) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            nn = xa_sb_check_lam_params(head(args), depth, nodes)
            lh = xa_parse_lambda_hdr(args)
            rn = (xa_sb_check_decl_loop([cons(nth(3, lh), (depth + 1))], nn) if al_truthy(nth(2, lh)) else nn)
            pr = xa_sb_push_list_checked(nth(4, lh), (depth + 1), rem, rn)
            return xa_sb_ast_loop(head(pr), tail(pr), ormult)
    elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
        if (pairp(args) is None):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            nn = xa_sb_check_lam_params(head(args), depth, nodes)
            pr = xa_sb_push_list_checked(tail(args), (depth + 1), rem, nn)
            return xa_sb_ast_loop(head(pr), tail(pr), ormult)
    elif (al_equal(hn, "defun") or
        al_equal(hn, "def") or
        al_equal(hn, "def-") or
        al_equal(hn, "defun-local")):
        fn0 = (xa_def_hdr_name(head(args)) if pairp(args) else None)
        if ((pairp(args) is None) or (fn0 is None) or (pairp(tail(args)) is None)):
            raise RuntimeError("Sandbox improper list in code position")
        elif al_truthy(xa_sb_std_or_int_name_p(str(fn0))):
            raise RuntimeError("Sandbox forbids redefining stdlib/internal functions")
        else:
            hn0 = (
                xa_sb_check_decl_loop([cons(head(args), (depth + 1))], (nodes + 1))
                if pairp(head(args))
                else (nodes + 1)
            )
            pn = xa_sb_check_typed_params(nth(1, args), depth, hn0)
            rest = tail(tail(args))
            if al_truthy(xa_defun_has_ret_p(rest)):
                rn = xa_sb_check_decl_loop([cons(nth(1, rest), (depth + 1))], pn)
                pr = xa_sb_push_list_checked(tail(tail(rest)), (depth + 1), rem, rn)
                return xa_sb_ast_loop(head(pr), tail(pr), ormult)
            else:
                pr = xa_sb_push_list_checked(rest, (depth + 1), rem, pn)
                return xa_sb_ast_loop(head(pr), tail(pr), ormult)
    elif al_equal(hn, "defvar"):
        if ((pairp(args) is None) or (symbolp(head(args)) is None)):
            raise RuntimeError("Sandbox improper list in code position")
        elif al_truthy(xa_sb_std_or_int_name_p(str(head(args)))):
            raise RuntimeError("Sandbox forbids redefining stdlib/internal functions")
        else:
            pr = xa_sb_push_list_checked(tail(args), (depth + 1), rem, (nodes + 1))
            return xa_sb_ast_loop(head(pr), tail(pr), ormult)
    elif (al_equal(hn, "defstruct") or
        al_equal(hn, "struct") or
        al_equal(hn, "data") or
        al_equal(hn, "type")):
        if ((pairp(args) is None) or
            ((symbolp(head(args)) is None) and (not (pairp(head(args)) and symbolp(head(head(args))))))):
            raise RuntimeError("Sandbox improper list in code position")
        else:
            tn0 = (head(args) if symbolp(head(args)) else head(head(args)))
            if al_truthy(xa_sb_std_or_int_name_p(str(tn0))):
                raise RuntimeError("Sandbox forbids redefining stdlib/internal functions")
            else:
                _dok = (xa_sb_check_data_vars(tail(args)) if al_equal(hn, "data") else True)
                dpr = xa_sb_push_list_checked((args if pairp(head(args)) else tail(args)), (depth + 1), None, (nodes + 1))
                nn = xa_sb_check_decl_loop(head(dpr), tail(dpr))
                return xa_sb_ast_loop(rem, nn, ormult)
    else:
        pr = xa_sb_push_list_checked(args, (depth + 1), rem, nodes)
        return xa_sb_ast_loop(head(pr), tail(pr), ormult)

# Explicit-stack sandbox AST validation driver enforcing max depth (128), max nodes (32,768), and match expansion caps.
def xa_sb_ast_loop(stk, nodes, ormult):
    if (nodes > 32768):
        raise RuntimeError("Sandbox AST node limit exceeded")
    elif (stk is None):
        return nodes
    else:
        top = head(stk)
        rem = tail(stk)
        node = head(top)
        depth = tail(top)
        if (depth > 128):
            raise RuntimeError("Sandbox AST depth limit exceeded")
        elif (pairp(node) is None):
            return xa_sb_ast_loop(rem, nodes, ormult)
        else:
            hd = head(node)
            if symbolp(hd):
                return xa_sb_ast_form(hd, string_downcase(str(hd)), tail(node), depth, rem, nodes, ormult)
            else:
                pr = xa_sb_push_list_checked(node, (depth + 1), rem, nodes)
                return xa_sb_ast_loop(head(pr), tail(pr), ormult)

# Entry point validating raw user forms against all sandbox AST resource and redefinition invariants.
def xa_sb_validate_ast(forms):
    init = xa_sb_push_list_checked(forms, 0, None, 0)
    return xa_sb_ast_loop(head(init), tail(init), 0)

# Pushes expressions tagged with lexical bound-var set and top-level flag onto the `--pure` syntax check stack.
def xa_pure_push_items(xs, bnd, istop, stk):
    if (xs is None):
        return stk
    else:
        return xa_pure_push_items(tail(xs), bnd, istop, cons([head(xs), bnd, istop], stk))

# Extracts parameter symbol names (from bare or typed specs) to extend lexical scope during `--pure` checking.
def xa_pure_param_names(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        p = head(ps)
        sym0 = (head(p) if pairp(p) else p)
        nacc = (cons(sym0, acc) if symbolp(sym0) else acc)
        return xa_pure_param_names(tail(ps), nacc)

# Queues parameter refinement predicates onto the `--pure` syntax check stack under the function's parameter scope.
def xa_pure_push_param_preds(ps, bnd, stk):
    if (ps is None):
        return stk
    else:
        p = head(ps)
        ns = (
            cons([nth(2, p), bnd, None], stk)
            if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p))))
            else stk
        )
        return xa_pure_push_param_preds(tail(ps), bnd, ns)

# Queues `let`/`par-let` initializer RHSs under outer scope and body forms under the extended lexical scope.
def xa_pure_push_let(bnds, bnd, body, stk, acc):
    if (bnds is None):
        return xa_pure_push_items(body, xa_sym_set_add_list(acc, bnd), None, stk)
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b))):
            bv = xa_mac_bnd_var(b)
            nacc = (cons(bv, acc) if symbolp(bv) else acc)
            return xa_pure_push_let(tail(bnds), bnd, body, cons([nth(1, b), bnd, None], stk), nacc)
        else:
            return xa_pure_push_let(tail(bnds), bnd, body, stk, acc)

# Queues `let*` initializer RHSs sequentially with incrementally extended lexical scope before checking the body.
def xa_pure_push_letstar(bnds, bnd, body, stk):
    if (bnds is None):
        return xa_pure_push_items(body, bnd, None, stk)
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b))):
            bv = xa_mac_bnd_var(b)
            nbnd = (xa_avl_put(str(bv), True, bnd) if symbolp(bv) else bnd)
            return xa_pure_push_letstar(tail(bnds), nbnd, body, cons([nth(1, b), bnd, None], stk))
        else:
            return xa_pure_push_letstar(tail(bnds), bnd, body, stk)

# Queues all test and body subforms of `cond` clauses onto the `--pure` syntax check stack.
def xa_pure_push_cond(cls, bnd, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        ns = (xa_pure_push_items(cl, bnd, None, stk) if pairp(cl) else stk)
        return xa_pure_push_cond(tail(cls), bnd, ns)

# Queues `case` clause body expressions for `--pure` syntax checking while skipping datum keys.
def xa_pure_push_case(cls, bnd, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        ns = (xa_pure_push_items(tail(cl), bnd, None, stk) if pairp(cl) else stk)
        return xa_pure_push_case(tail(cls), bnd, ns)

# Queues `match`/`recv-match` clause guards, bodies, and `:after` timeouts with pattern-bound variables in scope.
def xa_pure_push_match(cls, bnd, isrecv, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_pure_push_match(tail(cls), bnd, isrecv, stk)
        else:
            pat = head(cl)
            crest = tail(cl)
            if (al_truthy(isrecv) and
                pairp(pat) and
                symbolp(head(pat)) and
                al_equal(string_downcase(str(head(pat))), ":after")):
                s1 = (cons([nth(1, pat), bnd, None], stk) if pairp(tail(pat)) else stk)
                return xa_pure_push_match(tail(cls), bnd, isrecv, xa_pure_push_items(crest, bnd, None, s1))
            else:
                pvs = xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([pat], None, None, None)], None)
                pbnd = xa_sym_set_add_list(pvs, bnd)
                exprs = (
                    tail(crest)
                    if (pairp(crest) and symbolp(head(crest)) and al_equal(string_downcase(str(head(crest))), ":when"))
                    else crest
                )
                return xa_pure_push_match(tail(cls), bnd, isrecv, xa_pure_push_items(exprs, pbnd, None, stk))

# Recognizes declarative top-level forms (`import`, `export`, `struct`, `data`, internal metas) skipped by
# `--pure` checking.
def xa_pure_top_skip_p(hn):
    return (
        al_equal(hn, "import") or
        (
            al_equal(hn, "export") or
            (
                al_equal(hn, "extern-c") or
                (
                    al_equal(hn, "export-c") or
                    (
                        al_equal(hn, "defstruct") or
                        (
                            al_equal(hn, "struct") or
                            (
                                al_equal(hn, "data") or
                                (
                                    al_equal(hn, "type") or
                                    (
                                        al_equal(hn, "__xa_struct_meta") or
                                        (
                                            al_equal(hn, "__xa_data_meta") or
                                            (
                                                al_equal(hn, "__xa_type_meta") or
                                                (al_equal(hn, "__xa_newtype_meta") or al_equal(hn, "__xa_mod_priv_meta"))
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

# Explicit-stack `--pure` syntax gate rejecting imperative forms (`defvar`, `setq`, `while`) and typed
# `lambda`/`bind` params.
def xa_pure_syntax_loop(stk):
    if (stk is None):
        return True
    else:
        it = head(stk)
        rem = tail(stk)
        expr = nth(0, it)
        bnd = nth(1, it)
        istop = nth(2, it)
        if (pairp(expr) is None):
            return xa_pure_syntax_loop(rem)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_pure_syntax_loop(xa_pure_push_items(expr, bnd, None, rem))
            else:
                raw = str(hd)
                hn = string_downcase(raw)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_pure_syntax_loop(rem)
                elif al_equal(hn, "quasiquote"):
                    if (pairp(args) and (tail(args) is None)):
                        return xa_pure_syntax_loop(cons([xa_qq_expand_args(args), bnd, None], rem))
                    else:
                        return xa_pure_syntax_loop(rem)
                elif (al_truthy(istop) and al_equal(hn, "defmacro")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                        return xa_pure_syntax_loop(rem)
                    else:
                        return xa_pure_syntax_loop(xa_pure_push_items(tail(tail(args)), bnd, None, rem))
                elif (al_truthy(istop) and al_equal(hn, "module")):
                    if (pairp(args) and pairp(tail(args))):
                        return xa_pure_syntax_loop(xa_pure_push_items(tail(args), bnd, True, rem))
                    else:
                        return xa_pure_syntax_loop(rem)
                elif (al_truthy(istop) and al_equal(hn, "__xa_mod_top")):
                    if (pairp(args) and pairp(tail(args))):
                        return xa_pure_syntax_loop(cons([nth(1, args), bnd, True], rem))
                    else:
                        return xa_pure_syntax_loop(rem)
                elif (al_truthy(istop) and al_truthy(xa_pure_top_skip_p(hn))):
                    return xa_pure_syntax_loop(rem)
                elif al_equal(hn, "defvar"):
                    raise RuntimeError("Pure error: Alien is strictly pure; defvar is not supported")
                elif al_equal(hn, "setq"):
                    raise RuntimeError("Pure error: Alien is strictly pure; setq is not supported")
                elif al_equal(hn, "while"):
                    raise RuntimeError("Pure error: Alien is strictly pure; while is not supported")
                elif (al_equal(hn, "defun") or
                    al_equal(hn, "defun-local") or
                    al_equal(hn, "def") or
                    al_equal(hn, "def-")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                        return xa_pure_syntax_loop(rem)
                    else:
                        ps = nth(1, args)
                        fntps = (
                            xa_str_list_to_avl(nth(2, xa_parse_fn_hdr(head(args), "Function error")), None)
                            if pairp(head(args))
                            else None
                        )
                        nbnd = xa_sym_set_add_list(xa_pure_param_names(ps, None), bnd)
                        sig = xa_split_defun_sig(tail(tail(args)))
                        s1 = xa_pure_push_items(nth(4, sig), nbnd, None, xa_pure_push_param_preds(ps, nbnd, rem))
                        sp = (
                            xa_split_ret_refinement_tp(nth(1, sig), None, None, fntps)
                            if (al_truthy(head(sig)) and pairp(nth(1, sig)))
                            else cons(None, None)
                        )
                        s2 = (s1 if (tail(sp) is None) else cons([tail(sp), xa_avl_put("result", True, nbnd), None], s1))
                        return xa_pure_syntax_loop(s2)
                elif (al_equal(hn, "let") or al_equal(hn, "par-let")):
                    if (pairp(args) is None):
                        return xa_pure_syntax_loop(rem)
                    elif al_truthy(xa_proper_list_p(head(args))):
                        return xa_pure_syntax_loop(xa_pure_push_let(head(args), bnd, tail(args), rem, None))
                    else:
                        return xa_pure_syntax_loop(xa_pure_push_items(args, bnd, None, rem))
                elif al_equal(hn, "let*"):
                    if (pairp(args) is None):
                        return xa_pure_syntax_loop(rem)
                    else:
                        return xa_pure_syntax_loop(xa_pure_push_letstar(head(args), bnd, tail(args), rem))
                elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_pure_syntax_loop(rem)
                    else:
                        nbnd = xa_sym_set_add_list(xa_pure_param_names(xa_pure_id_chk(head(args)), None), bnd)
                        return xa_pure_syntax_loop(cons([nth(1, args), bnd, None], xa_pure_push_items(tail(tail(args)), nbnd, None, rem)))
                elif al_equal(hn, "lambda"):
                    if (pairp(args) is None):
                        return xa_pure_syntax_loop(rem)
                    else:
                        _idok = xa_pure_id_chk(xa_ref_lam_strip_preds(head(args)))
                        lh = xa_parse_lambda_hdr(args)
                        _retok = (
                            raise_err("Type error: uniqueness annotation ! is not supported in lambda return type")
                            if (al_truthy(nth(2, lh)) and al_truthy(xa_lam_ret_has_uniq_p(nth(3, lh))))
                            else True
                        )
                        nbnd = xa_sym_set_add_list(nth(1, lh), bnd)
                        return xa_pure_syntax_loop(xa_pure_push_items(nth(4, lh), nbnd, None, rem))
                elif al_equal(hn, "cond"):
                    return xa_pure_syntax_loop(xa_pure_push_cond(args, bnd, rem))
                elif al_equal(hn, "case"):
                    if (pairp(args) is None):
                        return xa_pure_syntax_loop(rem)
                    else:
                        return xa_pure_syntax_loop(cons([head(args), bnd, None], xa_pure_push_case(tail(args), bnd, rem)))
                elif al_equal(hn, "match"):
                    if (pairp(args) is None):
                        return xa_pure_syntax_loop(rem)
                    else:
                        return xa_pure_syntax_loop(cons([head(args), bnd, None], xa_pure_push_match(tail(args), bnd, None, rem)))
                elif al_equal(hn, "recv-match"):
                    return xa_pure_syntax_loop(xa_pure_push_match(args, bnd, True, rem))
                else:
                    return xa_pure_syntax_loop(xa_pure_push_items(args, bnd, None, rem))

# Reports whether any binder in a `lambda`/`bind`/`mv-let` binder list carries a `(var Type)` annotation.
def xa_pure_typed_binder_p(ps):
    if pairp(ps):
        if pairp(head(ps)):
            return True
        else:
            return xa_pure_typed_binder_p(tail(ps))
    else:
        return None

# Tail-recursive validator for `lambda`/`bind`/`mv-let` binder lists accepting bare non-nil symbols or 2-elem `(sym Type)` without `!` unique types.
def xa_pure_id_chk_loop(ps):
    if (ps is None):
        return True
    elif (pairp(ps) is None):
        raise RuntimeError("Malformed lambda/bind parameter specification")
    else:
        p = head(ps)
        if (symbolp(p) and (al_bool((p is None)) is None)):
            return xa_pure_id_chk_loop(tail(ps))
        elif (pairp(p) and
            al_truthy(xa_proper_list_p(p)) and
            symbolp(head(p)) and
            (al_bool((head(p) is None)) is None) and
            pairp(tail(p)) and
            (tail(tail(p)) is None)):
            if al_truthy(xa_type_is_unique_p(nth(1, p))):
                raise RuntimeError("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)")
            else:
                _b = xa_bor_chk_lambda_param(nth(1, p))
                return xa_pure_id_chk_loop(tail(ps))
        else:
            raise RuntimeError("Malformed lambda/bind parameter specification")

# Validates `lambda`/`bind`/`mv-let` binder lists, allowing optional 2-elem `(var Type)` annotations while rejecting `!` unique types and malformed binders.
def xa_pure_id_chk(ps):
    _ok = xa_pure_id_chk_loop(ps)
    return ps

# Post-alias-expansion twin of the `!` check in `xa-pure-id-chk-loop` for `lambda`/`bind`/`mv-let` binders, so a binder
# typed through `(type UV (!vec i64))` is rejected at every optimization level (and on every target) with the same message.
def xa_chk_binder_uniq_loop(ps):
    if (pairp(ps) is None):
        return True
    elif (pairp(head(ps)) and pairp(tail(head(ps))) and al_truthy(xa_type_is_unique_p(nth(1, head(ps))))):
        raise RuntimeError("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)")
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        _b = xa_bor_chk_lambda_param(nth(1, head(ps)))
        return xa_chk_binder_uniq_loop(tail(ps))
    else:
        return xa_chk_binder_uniq_loop(tail(ps))

# Post-alias-expansion check rejecting `(values ...)` annotations on `lambda`/`bind`/`mv-let` binders even under
# `--no-typecheck`.
def xa_chk_binder_not_values_loop(ps):
    if (pairp(ps) is None):
        return True
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        _ok = xa_chk_not_values_type(nth(1, head(ps)))
        return xa_chk_binder_not_values_loop(tail(ps))
    else:
        return xa_chk_binder_not_values_loop(tail(ps))

# Post-alias-expansion validation for `lambda` headers: rejects `!` unique parameter or return annotations and
# `(values ...)` parameter annotations uniformly across optimization levels and `--no-typecheck`.
def xa_chk_lam_hdr_types(lh):
    ps = nth(0, lh)
    _uq = xa_chk_binder_uniq_loop(ps)
    _nv = xa_chk_binder_not_values_loop(ps)
    if (al_truthy(nth(2, lh)) and al_truthy(xa_lam_ret_has_uniq_p(nth(3, lh)))):
        raise RuntimeError("Type error: uniqueness annotation ! is not supported in lambda/bind")
    elif al_truthy(nth(2, lh)):
        return xa_bor_chk_not_here(nth(3, lh))
    else:
        return True

# Entry point verifying that all user forms obey Alien's pure-functional syntax subset (`--pure`).
def xa_check_pure_syntax(forms):
    return xa_pure_syntax_loop(xa_pure_push_items(forms, None, True, None))

# True when raw AST worklist `stk` holds a vector object, `__xa_vec_lit`, `__xa_qs`, or the empty symbol `||` (failing
# closed to sandbox: quoted vectors compile as vectors, only quasiquote `__xa_qs` binders are admitted, and the sandbox
# types `'||` as the singleton `sym:` that never widens to `sym`).
# local
def xa_fev_has_veclit_p(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if vecp(x):
            return True
        elif symbolp(x):
            s = string_downcase(str(x))
            if (al_equal(s, "__xa_vec_lit") or al_equal(s, "__xa_qs") or al_equal(s, "")):
                return True
            else:
                return xa_fev_has_veclit_p(rem)
        elif pairp(x):
            return xa_fev_has_veclit_p(cons(head(x), cons(tail(x), rem)))
        else:
            return xa_fev_has_veclit_p(rem)

# Verify a quasiquote template is structurally valid (and contains no vector literals) before calling `xa-qq-expand-args`.
# local
def xa_fev_qq_ok_p(stk):
    if (stk is None):
        return True
    else:
        it = head(stk)
        rem = tail(stk)
        e = head(it)
        d = tail(it)
        if vecp(e):
            return None
        elif (not pairp(e)):
            return xa_fev_qq_ok_p(rem)
        else:
            hd = head(e)
            tl = tail(e)
            if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
                return None
            elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "unquote")):
                if (pairp(tl) and (tail(tl) is None)):
                    if al_num_eq(d, 0):
                        return xa_fev_qq_ok_p(rem)
                    else:
                        return xa_fev_qq_ok_p(cons(cons(head(tl), al_wrap((d - 1))), rem))
                else:
                    return None
            elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "unquote-splicing")):
                if (pairp(tl) and (tail(tl) is None) and (d > 0)):
                    return xa_fev_qq_ok_p(cons(cons(head(tl), al_wrap((d - 1))), rem))
                else:
                    return None
            elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "quasiquote")):
                if (pairp(tl) and (tail(tl) is None)):
                    return xa_fev_qq_ok_p(cons(cons(head(tl), al_wrap((d + 1))), rem))
                else:
                    return None
            elif (al_num_eq(d, 0) and
                pairp(hd) and
                symbolp(head(hd)) and
                al_equal(string_downcase(str(head(hd))), "unquote-splicing")):
                if (pairp(tail(hd)) and (tail(tail(hd)) is None)):
                    return xa_fev_qq_ok_p(cons(cons(tl, 0), rem))
                else:
                    return None
            else:
                return xa_fev_qq_ok_p(cons(cons(hd, d), cons(cons(tl, d), rem)))

# Lower a `->>` pipeline `(x step1 ...)` into nested calls; returns `(t . lowered)` or `nil` on malformed step.
# local
def xa_fev_thread_loop(cur, steps):
    if (steps is None):
        return cons(True, cur)
    else:
        st = head(steps)
        if (symbolp(st) and (not (st is None)) and (not al_eq(st, True))):
            return xa_fev_thread_loop([st, cur], tail(steps))
        elif (pairp(st) and (xa_fev_plen(st, 0) >= 1)):
            return xa_fev_thread_loop(xa_append_fast(st, [cur]), tail(steps))
        else:
            return None

# True when `hn` is a supported direct-host builtin and `argc` matches its exact arity.
# local
def xa_fev_bi_arity_ok_p(hn, argc):
    if al_truthy(xa_str_in(hn, "list", "append", "cat", "string-append")):
        return True
    elif al_truthy(xa_str_in(
        hn,
        "car",
        "cdr",
        "caar",
        "cadr",
        "cdar",
        "cddr",
        "reverse",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "f64p",
        "vecp",
        "str",
        "symbol-to-string",
        "sym",
        "string-to-symbol",
        "string-downcase",
        "len",
        "length",
        "string-length",
        "bytes-concat",
        "bytes-byte",
        "bytes-u32",
        "format-sexp",
        "error",
        "__xam_spl",
        "xa-std-proper-list-p"
    )):
        return al_bool(al_num_eq(argc, 1))
    elif al_truthy(xa_str_in(
        hn,
        "cons",
        "nth",
        "eq",
        "equal",
        "member",
        "assoc",
        "char-code-at",
        "at",
        "byte",
        "fx+",
        "fx-",
        "fx*",
        "fx/",
        "fxmod",
        "fx=",
        "fx<",
        "fx>",
        "fx<=",
        "fx>=",
        "-",
        "/",
        "mod",
        "=",
        "<",
        ">",
        "<=",
        ">=",
        "__xam_mg",
        "__xam_len",
        "__xam_drop"
    )):
        return al_bool(al_num_eq(argc, 2))
    elif (al_equal(hn, "+") or al_equal(hn, "*")):
        return al_bool((argc >= 2))
    elif al_truthy(xa_str_in(hn, "sub", "substring", "string-find", "string-eq-at")):
        return al_bool(al_num_eq(argc, 3))
    else:
        return None

# True when every binding in a `let`/`let*` header is a plain `(sym init)` form (rejecting duplicate binders in `let`).
# local
def xa_fev_let_bnds_ok_p(bs, is_star, seen):
    if (bs is None):
        return True
    elif (pairp(bs) and
        pairp(head(bs)) and
        al_num_eq(xa_fev_plen(head(bs), 0), 2) and
        symbolp(head(head(bs))) and
        (not (head(head(bs)) is None)) and
        (not al_eq(head(head(bs)), True))):
        bn = string_downcase(str(head(head(bs))))
        if ((al_truthy(xa_chk_bad_bind_p(bn, None)) and (not al_equal(bn, "__xa_qs"))) or
            ((not al_truthy(is_star)) and (bn in seen))):
            return None
        else:
            return xa_fev_let_bnds_ok_p(tail(bs), is_star, (seen if al_truthy(is_star) else map_put(seen, bn, True)))
    else:
        return None

# Validate plain unannotated `lambda` parameter list into `(t . lowercase-symbols)`, or `nil` on invalid/duplicate params.
# local
def xa_fev_lam_params_ok(ps, seen, acc):
    if (ps is None):
        return cons(True, reverse(acc))
    elif (pairp(ps) and symbolp(head(ps)) and (not (head(ps) is None)) and (not al_eq(head(ps), True))):
        bn = string_downcase(str(head(ps)))
        if (al_equal(bn, "&rest") or al_truthy(xa_chk_bad_bind_p(bn, None)) or (bn in seen)):
            return None
        else:
            return xa_fev_lam_params_ok(tail(ps), map_put(seen, bn, True), cons(string_to_symbol(bn), acc))
    else:
        return None

# Bind lowercase symbols `xs` into lowercase-string lexical scope map `lex` (allowing shadowing of outer names).
# local
def xa_fev_shadow_names(xs, lex):
    if (xs is None):
        return lex
    else:
        return xa_fev_shadow_names(tail(xs), map_put(lex, str(head(xs)), True))

# Insert a list of lowercase variable names into lexical scope map `lex`, returning `nil` on duplicates.
# local
def xa_fev_put_names(xs, lex):
    if (xs is None):
        return lex
    elif (head(xs) in lex):
        return None
    else:
        return xa_fev_put_names(tail(xs), map_put(lex, head(xs), True))

# Record one atomic `case` datum key into `seen`, returning `nil` on duplicate or unsupported key so the sandbox handles it.
# local
def xa_fev_case_add_atom(k, seen):
    if ((k is None) or pairp(k) or vecp(k)):
        return None
    elif (symbolp(k) or numberp(k) or f64p(k) or stringp(k)):
        nk = (string_to_symbol(string_downcase(str(k))) if symbolp(k) else k)
        if (nk in seen):
            return None
        else:
            return map_put(seen, nk, True)
    else:
        return None

# Record a list of `case` datum keys into `seen`, returning updated `seen` or `nil` on duplicate/malformed key.
# local
def xa_fev_case_add_list(ks, seen):
    if (ks is None):
        return seen
    elif (not pairp(ks)):
        return None
    else:
        s1 = xa_fev_case_add_atom(head(ks), seen)
        if (s1 is None):
            return None
        else:
            return xa_fev_case_add_list(tail(ks), s1)

# Validate one `case` clause key spec (atom, proper key list, or last-only `t`/`else`) and update duplicate-key set `seen`.
# local
def xa_fev_case_key_add(k, is_last, seen):
    if (k is None):
        return seen
    elif (symbolp(k) and (al_eq(k, True) or al_equal(string_downcase(str(k)), "else"))):
        if al_truthy(is_last):
            return seen
        else:
            return None
    elif pairp(k):
        return xa_fev_case_add_list(k, seen)
    else:
        return xa_fev_case_add_atom(k, seen)

# Pre-pass one expression for the direct host macro evaluator, lowering `quasiquote` and `->>`, normalizing variable and
# call-head symbols to lowercase interned symbols, and checking bindings, shadowing, and exact arities; returns `(t . expr)` or `nil`.
# local
def xa_fev_prep_ev(e, lex, harity, kstk):
    if ((e is None) or al_eq(e, True) or numberp(e) or f64p(e) or stringp(e)):
        return xa_fev_prep_co(e, harity, kstk)
    elif symbolp(e):
        nm = string_downcase(str(e))
        if (nm in lex):
            return xa_fev_prep_co(string_to_symbol(nm), harity, kstk)
        else:
            return None
    elif (not pairp(e)):
        return None
    elif ((not symbolp(head(e))) or (head(e) is None) or (xa_fev_plen(e, 0) < 1)):
        return None
    else:
        args = tail(e)
        hn = string_downcase(str(head(e)))
        hd = string_to_symbol(hn)
        if al_equal(hn, "quote"):
            if (pairp(args) and (tail(args) is None) and (not al_truthy(xa_fev_has_veclit_p([head(args)])))):
                return xa_fev_prep_co(cons(sym("quote"), args), harity, kstk)
            else:
                return None
        elif al_equal(hn, "quasiquote"):
            if (pairp(args) and (tail(args) is None) and al_truthy(xa_fev_qq_ok_p([cons(head(args), 0)]))):
                return xa_fev_prep_ev(xa_qq_expand_args(args), lex, harity, kstk)
            else:
                return None
        elif al_equal(hn, "->>"):
            if pairp(args):
                th = xa_fev_thread_loop(head(args), tail(args))
                if (th is None):
                    return None
                else:
                    return xa_fev_prep_ev(tail(th), lex, harity, kstk)
            else:
                return None
        elif al_equal(hn, "if"):
            n = xa_fev_plen(args, 0)
            if (al_num_eq(n, 2) or al_num_eq(n, 3)):
                return xa_fev_prep_list(args, lex, harity, cons([1, hd], kstk))
            else:
                return None
        elif (al_equal(hn, "and") or al_equal(hn, "or") or al_equal(hn, "progn")):
            return xa_fev_prep_list(args, lex, harity, cons([1, hd], kstk))
        elif (al_equal(hn, "let") or al_equal(hn, "let*")):
            is_st = al_equal(hn, "let*")
            if (pairp(args) and pairp(tail(args)) and al_truthy(xa_fev_let_bnds_ok_p(head(args), is_st, {}))):
                return xa_fev_prep_bnds(head(args), None, tail(args), hd, lex, lex, is_st, harity, kstk)
            else:
                return None
        elif al_equal(hn, "cond"):
            return xa_fev_prep_cond(args, None, hd, lex, harity, kstk)
        elif al_equal(hn, "case"):
            if pairp(args):
                return xa_fev_prep_ev(head(args), lex, harity, cons([4, hd, tail(args), lex], kstk))
            else:
                return None
        elif al_equal(hn, "lambda"):
            if (pairp(args) and
                pairp(tail(args)) and
                (not (symbolp(nth(1, args)) and al_equal(string_downcase(str(nth(1, args))), "->")))):
                pr = xa_fev_lam_params_ok(head(args), {}, None)
                if (pr is None):
                    return None
                else:
                    pnames = tail(pr)
                    body = tail(args)
                    b0 = (head(body) if (tail(body) is None) else cons(sym("progn"), body))
                    return xa_fev_prep_ev(b0, xa_fev_shadow_names(pnames, lex), harity, cons([7, hd, pnames], kstk))
            else:
                return None
        elif (hn in lex):
            return xa_fev_prep_list(args, lex, harity, cons([1, hd], kstk))
        elif (hn in harity):
            if al_num_eq(xa_fev_plen(args, 0), harity.get(hn)):
                return xa_fev_prep_list(args, lex, harity, cons([1, hd], kstk))
            else:
                return None
        elif al_truthy(xa_fev_bi_arity_ok_p(hn, xa_fev_plen(args, 0))):
            return xa_fev_prep_list(args, lex, harity, cons([1, hd], kstk))
        else:
            return None

# Pre-pass a list of argument/body expressions under `lex` onto continuation stack `kstk`.
# local
def xa_fev_prep_list(xs, lex, harity, kstk):
    if (xs is None):
        return xa_fev_prep_co(None, harity, kstk)
    else:
        return xa_fev_prep_ev(head(xs), lex, harity, cons([0, None, tail(xs), lex], kstk))

# Pre-pass `let`/`let*` binding initializers then body expressions tracking static lexical bindings.
# local
def xa_fev_prep_bnds(bs, done, body, hd, olex, blex, is_st, harity, kstk):
    if (bs is None):
        return xa_fev_prep_list(body, blex, harity, cons([2, hd, reverse(done)], kstk))
    else:
        b = head(bs)
        bn = string_downcase(str(head(b)))
        ilev = (blex if al_truthy(is_st) else olex)
        return xa_fev_prep_ev(nth(1, b), ilev, harity, cons(
            [3, hd, string_to_symbol(bn), done, tail(bs), body, olex, map_put(blex, bn, True), is_st],
            kstk
        ))

# Pre-pass `cond` clauses validating non-empty clauses and honoring lexical shadowing of `else`.
# local
def xa_fev_prep_cond(cls, done, hd, lex, harity, kstk):
    if (cls is None):
        return xa_fev_prep_co(cons(hd, reverse(done)), harity, kstk)
    else:
        cl = head(cls)
        if (pairp(cl) and (xa_fev_plen(cl, 0) >= 1)):
            ct = head(cl)
            if (symbolp(ct) and al_equal(string_downcase(str(ct)), "else") and (not ("else" in lex))):
                if (tail(cl) is None):
                    return None
                else:
                    return xa_fev_prep_list(tail(cl), lex, harity, cons([1, sym("else")], cons([5, hd, done, tail(cls), lex], kstk)))
            else:
                return xa_fev_prep_list(cl, lex, harity, cons([5, hd, done, tail(cls), lex], kstk))
        else:
            return None

# Pre-pass `case` clauses validating key specs (rejecting duplicates) and pre-passing clause body forms under `lex`.
# local
def xa_fev_prep_case(cls, done, hd, scrut, lex, harity, seen, kstk):
    if (cls is None):
        return xa_fev_prep_co(cons(hd, cons(scrut, reverse(done))), harity, kstk)
    else:
        cl = head(cls)
        rest = tail(cls)
        if (pairp(cl) and (xa_fev_plen(cl, 0) >= 2)):
            s1 = xa_fev_case_key_add(head(cl), al_bool((rest is None)), seen)
            if (s1 is None):
                return None
            else:
                return xa_fev_prep_list(tail(cl), lex, harity, cons([6, hd, scrut, head(cl), done, rest, lex, s1], kstk))
        else:
            return None

# Continuation dispatcher for `xa-fev-prep-ev`.
# local
def xa_fev_prep_co(val, harity, kstk):
    if (kstk is None):
        return cons(True, val)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        k = head(fr)
        if al_num_eq(k, 0):
            nd = cons(val, nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_fev_prep_co(reverse(nd), harity, rem)
            else:
                return xa_fev_prep_ev(head(td), nth(3, fr), harity, cons([0, nd, tail(td), nth(3, fr)], rem))
        elif al_num_eq(k, 1):
            return xa_fev_prep_co(cons(nth(1, fr), val), harity, rem)
        elif al_num_eq(k, 2):
            return xa_fev_prep_co(cons(nth(1, fr), cons(nth(2, fr), val)), harity, rem)
        elif al_num_eq(k, 3):
            return xa_fev_prep_bnds(nth(4, fr), cons([nth(2, fr), val], nth(3, fr)), nth(5, fr), nth(1, fr), nth(6, fr), nth(7, fr), nth(8, fr), harity, rem)
        elif al_num_eq(k, 4):
            return xa_fev_prep_case(nth(2, fr), None, nth(1, fr), val, nth(3, fr), harity, {}, rem)
        elif al_num_eq(k, 5):
            return xa_fev_prep_cond(nth(3, fr), cons(val, nth(2, fr)), nth(1, fr), nth(4, fr), harity, rem)
        elif al_num_eq(k, 6):
            return xa_fev_prep_case(nth(5, fr), cons(cons(nth(3, fr), val), nth(4, fr)), nth(1, fr), nth(2, fr), nth(6, fr), harity, nth(7, fr), rem)
        else:
            return xa_fev_prep_co([nth(1, fr), nth(2, fr), val], harity, rem)

# Wrap base type tag `ty` in `d` nested `(list-of ...)` constructors.
# local
def xa_fev_wrap_list_ty(ty, d: int):
    if (d <= 0):
        return ty
    else:
        return xa_fev_wrap_list_ty(cons(sym("list-of"), ty), al_wrap((d - 1)))

# Tail-recursive parser for scalar/list or nested `(list T)` type annotations (up to depth 4), else `nil`.
# local
def xa_fev_scalar_ty_loop(rawt, d: int):
    if (symbolp(rawt) and (not (rawt is None))):
        s = string_downcase(str(rawt))
        if (al_equal(s, "i64") or
            al_equal(s, "str") or
            al_equal(s, "bool") or
            al_equal(s, "sym") or
            al_equal(s, "any") or
            al_equal(s, "list")):
            return xa_fev_wrap_list_ty(s, d)
        else:
            return None
    elif ((d < 4) and
        pairp(rawt) and
        al_num_eq(xa_fev_plen(rawt, 0), 2) and
        symbolp(head(rawt)) and
        al_equal(string_downcase(str(head(rawt))), "list")):
        return xa_fev_scalar_ty_loop(nth(1, rawt), al_wrap((d + 1)))
    else:
        return None

# Normalize a simple scalar/list or nested `(list T)` type annotation to a tag, else `nil`.
# local
def xa_fev_scalar_ty(rawt):
    return xa_fev_scalar_ty_loop(rawt, 0)

# Parse helper parameter specs (bare symbols or 2-elem `(sym ScalarType)`) into `(names . tys)`, else `nil`.
# local
def xa_fev_parse_hparams(ps, nacc, tacc):
    if (ps is None):
        return cons(reverse(nacc), reverse(tacc))
    elif (not pairp(ps)):
        return None
    else:
        p = head(ps)
        if (symbolp(p) and
            (not (p is None)) and
            (not al_eq(p, True)) and
            (not al_equal(string_downcase(str(p)), "&rest"))):
            bn = string_downcase(str(p))
            if al_truthy(xa_chk_bad_bind_p(bn, None)):
                return None
            else:
                return xa_fev_parse_hparams(tail(ps), cons(bn, nacc), cons(None, tacc))
        elif (pairp(p) and
            al_num_eq(xa_fev_plen(p, 0), 2) and
            symbolp(head(p)) and
            (not (head(p) is None)) and
            (not al_eq(head(p), True))):
            bn = string_downcase(str(head(p)))
            ty = xa_fev_scalar_ty(nth(1, p))
            if ((ty is None) or al_truthy(xa_chk_bad_bind_p(bn, None))):
                return None
            else:
                return xa_fev_parse_hparams(tail(ps), cons(bn, nacc), cons(ty, tacc))
        else:
            return None

# True when helper form head `hhd` is a type/data/struct declaration ignored unless its ops are actually called.
# local
def xa_fev_type_decl_p(hhd):
    return (
        al_equal(hhd, "struct") or
        (al_equal(hhd, "defstruct") or (al_equal(hhd, "data") or al_equal(hhd, "type")))
    )

# Collect eligible helper names and exact arities into `harity`, recording struct/data generated ops as `-1`
# (so any call fails closed to sandbox) and returning `nil` on duplicate or malformed helpers.
# local
def xa_fev_collect_hnames(helpers, harity):
    if ((helpers is None) or (harity is None)):
        return harity
    else:
        hf = head(helpers)
        if (pairp(hf) and symbolp(head(hf))):
            hhd = string_downcase(str(head(hf)))
            if al_truthy(xa_fev_type_decl_p(hhd)):
                return xa_fev_collect_hnames(tail(helpers), xa_umac_fev_add_tdecl(hhd, hf, harity))
            elif ((xa_fev_plen(hf, 0) >= 4) and
                symbolp(nth(1, hf)) and
                (not (nth(1, hf) is None)) and
                (al_equal(hhd, "def") or
                    al_equal(hhd, "defun") or
                    al_equal(hhd, "def-") or
                    al_equal(hhd, "defun-local"))):
                hnm = string_downcase(str(nth(1, hf)))
                np = xa_fev_plen(nth(2, hf), 0)
                if ((np < 0) or (hnm in harity)):
                    return None
                else:
                    return xa_fev_collect_hnames(tail(helpers), map_put(harity, hnm, np))
            else:
                return None
        else:
            return None

# True when any helper parameter type list contains an explicit non-nil type annotation.
# local
def xa_fev_any_ty_p(tys):
    if (tys is None):
        return None
    elif (not (head(tys) is None)):
        return True
    else:
        return xa_fev_any_ty_p(tail(tys))

# Convert a list of lowercase string names to interned symbols for zero-alloc symbol-keyed `xa-fev-eval` envs.
# local
def xa_fev_strs_to_syms(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_fev_strs_to_syms(tail(xs), cons(string_to_symbol(head(xs)), acc))

# Index eligible pure helpers into `(fn-map . has-typed-p)`, checking lexical scope, arity, and rejecting vector literals.
# local
def xa_fev_index_helpers(helpers, harity, fn_map, typed_p):
    if (helpers is None):
        return cons(fn_map, typed_p)
    else:
        hf = head(helpers)
        hhd = string_downcase(str(head(hf)))
        if al_truthy(xa_fev_type_decl_p(hhd)):
            return xa_fev_index_helpers(tail(helpers), harity, fn_map, typed_p)
        else:
            hnm = string_downcase(str(nth(1, hf)))
            pinfo = xa_fev_parse_hparams(nth(2, hf), None, None)
            lex0 = (None if (pinfo is None) else xa_fev_put_names(head(pinfo), {}))
            sig = xa_split_defun_sig(tail(tail(tail(hf))))
            cs = xa_split_defun_contracts(nth(4, sig), None, None, None)
            rty = (xa_fev_scalar_ty(nth(1, sig)) if al_truthy(head(sig)) else sym("none"))
            body = nth(4, sig)
            if ((lex0 is None) or
                (rty is None) or
                al_truthy(nth(2, sig)) or
                al_truthy(xa_fev_has_veclit_p(body)) or
                (not (nth(0, cs) is None)) or
                (not (nth(1, cs) is None)) or
                (not (nth(2, cs) is None)) or
                (body is None)):
                return None
            else:
                b0 = (head(body) if (tail(body) is None) else cons(sym("progn"), body))
                bp = xa_fev_prep_ev(b0, lex0, harity, None)
                if (bp is None):
                    return None
                else:
                    rty1 = (None if al_eq(rty, sym("none")) else rty)
                    return xa_fev_index_helpers(tail(helpers), harity, map_put(fn_map, string_to_symbol(hnm), [xa_fev_strs_to_syms(head(pinfo), None), tail(pinfo), rty1, tail(bp)]), (
                        typed_p
                        if al_truthy(typed_p)
                        else (True if (not (rty1 is None)) else xa_fev_any_ty_p(tail(pinfo)))
                    ))

# Lower symbolic names in a `defmacro` fixed parameter list to lowercase strings.
# local
def xa_fev_sym_names(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_fev_sym_names(tail(xs), cons(string_downcase(str(head(xs))), acc))

# Index eligible ready `defmacro` definitions into `mac-map`, rejecting empty macro names and vector literals.
# local
def xa_fev_index_macros(ready, harity, mac_map):
    if (ready is None):
        return mac_map
    else:
        mf = head(ready)
        mname = string_downcase(str(nth(1, mf)))
        ps = xa_umac_parse_params_loop(nth(2, mf), None, None, mname)
        fixed = xa_fev_sym_names(head(ps), None)
        rname = (None if (tail(ps) is None) else string_downcase(str(tail(ps))))
        lex0 = xa_fev_put_names(fixed, (
            map_put({}, "__xam_mid", True)
            if (rname is None)
            else map_put(map_put({}, "__xam_mid", True), rname, True)
        ))
        raw_body = tail(tail(tail(mf)))
        b0 = (head(raw_body) if (tail(raw_body) is None) else cons(sym("progn"), raw_body))
        b1 = xa_umac_rw_gs_eval(b0, None, 0, None)
        bp = (
            None
            if (al_num_eq(al_len(mname), 0) or (lex0 is None) or al_truthy(xa_fev_has_veclit_p(raw_body)))
            else xa_fev_prep_ev(b1, lex0, harity, None)
        )
        if (bp is None):
            return None
        else:
            return xa_fev_index_macros(tail(ready), harity, map_put(mac_map, mname, [
                xa_fev_strs_to_syms(fixed, None),
                (None if (rname is None) else string_to_symbol(rname)),
                xa_fev_plen(fixed, 0),
                tail(bp)
            ]))

# True when static type `act` is compatible with declared target type `exp` under Alien gradual typing.
# True when static type `ty` is a `lambda` function descriptor `('fn arity . ret)`.
# local
def xa_fev_fn_ty_p(ty):
    return (pairp(ty) and al_eq(head(ty), sym("fn")))

# Check whether actual static type `act` is compatible with expected `exp` (treating `"lam-p"` like `"any"` for builtins).
# local
def xa_fev_ty_compat_p(act, exp):
    if ((exp is None) or
        al_equal(exp, "any") or
        al_equal(act, "any") or
        al_equal(act, "lam-p") or
        al_equal(act, "bot") or
        al_equal(act, exp)):
        return True
    elif (al_equal(act, "nil") and
        (al_equal(exp, "bool") or
            al_equal(exp, "list") or
            (pairp(exp) and al_eq(head(exp), sym("list-of"))))):
        return True
    elif (al_equal(act, "pair") and al_equal(exp, "list")):
        return True
    elif (pairp(act) and al_eq(head(act), sym("list-of")) and al_equal(exp, "list")):
        return True
    else:
        return None

# Check helper-call argument types `atys` against `ptys`, rejecting unannotated lambda parameters (`"lam-p"`) into
# concrete typed helper parameters so dead-branch call mismatches fall back to the sandbox compiler.
# local
def xa_fev_tchk_uargs_p(atys, ptys):
    if ((atys is None) and (ptys is None)):
        return True
    elif ((atys is None) or (ptys is None)):
        return None
    elif (al_equal(head(atys), "lam-p") and
        (not (head(ptys) is None)) and
        (not al_equal(head(ptys), "any"))):
        return None
    elif al_truthy(xa_fev_ty_compat_p(head(atys), head(ptys))):
        return xa_fev_tchk_uargs_p(tail(atys), tail(ptys))
    else:
        return None

# Join two branch static types conservatively, preserving `"lam-p"` polymorphism taint as `"unk"` when mixed.
# local
def xa_fev_ty_join(t1, t2):
    if al_equal(t1, "bot"):
        return t2
    elif al_equal(t2, "bot"):
        return t1
    elif al_equal(t1, t2):
        return t1
    elif (al_equal(t1, "unk") or al_equal(t2, "unk") or al_equal(t1, "lam-p") or al_equal(t2, "lam-p")):
        return "unk"
    elif ((al_equal(t1, "pair") or
            al_equal(t1, "list") or
            (pairp(t1) and al_eq(head(t1), sym("list-of")))) and
        (al_equal(t2, "pair") or
            al_equal(t2, "list") or
            (pairp(t2) and al_eq(head(t2), sym("list-of"))))):
        return "list"
    elif (al_equal(t1, "nil") and
        (al_equal(t2, "bool") or
            al_equal(t2, "list") or
            (pairp(t2) and al_eq(head(t2), sym("list-of"))))):
        return t2
    elif (al_equal(t2, "nil") and
        (al_equal(t1, "bool") or
            al_equal(t1, "list") or
            (pairp(t1) and al_eq(head(t1), sym("list-of"))))):
        return t1
    else:
        return "any"

# Join a list of branch static types conservatively into `acc`.
# local
def xa_fev_ty_join_all(ts, acc):
    if (ts is None):
        return acc
    else:
        return xa_fev_ty_join_all(tail(ts), xa_fev_ty_join(acc, head(ts)))

# Check every argument type in `atys` against helper parameter types `ptys`.
# local
def xa_fev_tchk_args_p(atys, ptys):
    if ((atys is None) and (ptys is None)):
        return True
    elif ((atys is None) or (ptys is None)):
        return None
    elif al_truthy(xa_fev_ty_compat_p(head(atys), head(ptys))):
        return xa_fev_tchk_args_p(tail(atys), tail(ptys))
    else:
        return None

# Check every argument type in `atys` against a uniform expected type `exp`.
# local
def xa_fev_tchk_all_p(atys, exp):
    if (atys is None):
        return True
    elif al_truthy(xa_fev_ty_compat_p(head(atys), exp)):
        return xa_fev_tchk_all_p(tail(atys), exp)
    else:
        return None

# Static result type for list/pair accessors (`car`/`cdr`/`caar`/`cadr`/`cdar`/`cddr`) preserving `(list T)` element types
# and tainting unannotated lambda parameters (`"lam-p"`) as `"unk"` so polymorphic dead-branch mismatches fall back.
# local
def xa_fev_bi_list_acc(hn, ty):
    if al_equal(ty, "lam-p"):
        return "unk"
    elif al_equal(ty, "unk"):
        return "unk"
    elif (pairp(ty) and al_eq(head(ty), sym("list-of"))):
        el = tail(ty)
        if (al_equal(hn, "car") or al_equal(hn, "cadr")):
            return el
        elif (al_equal(hn, "cdr") or al_equal(hn, "cddr")):
            return ty
        elif al_equal(hn, "caar"):
            if (pairp(el) and al_eq(head(el), sym("list-of"))):
                return tail(el)
            elif (al_equal(el, "any") or al_equal(el, "list") or al_equal(el, "pair") or al_equal(el, "bot")):
                return "any"
            else:
                return None
        else:
            if (pairp(el) and al_eq(head(el), sym("list-of"))):
                return el
            elif (al_equal(el, "any") or al_equal(el, "list") or al_equal(el, "pair") or al_equal(el, "bot")):
                return "any"
            else:
                return None
    elif (al_equal(ty, "any") or
        al_equal(ty, "list") or
        al_equal(ty, "pair") or
        al_equal(ty, "nil") or
        al_equal(ty, "bot")):
        return "any"
    else:
        return None

# Static type check + result type for builtin `hn` applied to `atys`; returns type string or `nil` on mismatch.
# local
def xa_fev_bi_tchk(hn, atys):
    if al_equal(hn, "error"):
        return "bot"
    elif al_truthy(xa_str_in(hn, "cat", "string-append", "string-downcase")):
        if al_truthy(xa_fev_tchk_all_p(atys, "str")):
            return "str"
        else:
            return None
    elif al_truthy(xa_str_in(hn, "sub", "substring")):
        if al_truthy(xa_fev_tchk_args_p(atys, ["str", "i64", "i64"])):
            return "str"
        else:
            return None
    elif al_equal(hn, "string-find"):
        if al_truthy(xa_fev_tchk_args_p(atys, ["str", "str", "i64"])):
            return "i64"
        else:
            return None
    elif al_equal(hn, "string-eq-at"):
        if al_truthy(xa_fev_tchk_args_p(atys, ["str", "i64", "str"])):
            return "bool"
        else:
            return None
    elif al_truthy(xa_str_in(hn, "char-code-at", "byte")):
        if al_truthy(xa_fev_tchk_args_p(atys, ["str", "i64"])):
            return "i64"
        else:
            return None
    elif al_equal(hn, "string-length"):
        if al_truthy(xa_fev_tchk_args_p(atys, ["str"])):
            return "i64"
        else:
            return None
    elif al_truthy(xa_str_in(hn, "len", "length")):
        if al_truthy(xa_fev_fn_ty_p(head(atys))):
            return None
        else:
            return "i64"
    elif al_equal(hn, "at"):
        if ((not al_truthy(xa_fev_fn_ty_p(head(atys)))) and
            al_truthy(xa_fev_ty_compat_p(nth(1, atys), "i64"))):
            a0 = head(atys)
            if al_equal(a0, "str"):
                return "i64"
            elif (pairp(a0) and al_eq(head(a0), sym("list-of"))):
                return tail(a0)
            elif (al_equal(a0, "unk") or al_equal(a0, "lam-p")):
                return "unk"
            else:
                return "any"
        else:
            return None
    elif al_truthy(xa_str_in(hn, "str", "format-sexp")):
        return "str"
    elif al_equal(hn, "symbol-to-string"):
        if al_truthy(xa_fev_tchk_args_p(atys, ["sym"])):
            return "str"
        else:
            return None
    elif al_truthy(xa_str_in(hn, "bytes-byte", "bytes-u32")):
        if al_truthy(xa_fev_tchk_args_p(atys, ["i64"])):
            return "str"
        else:
            return None
    elif al_equal(hn, "bytes-concat"):
        if al_truthy(xa_fev_tchk_args_p(atys, ["list"])):
            return "str"
        else:
            return None
    elif al_truthy(xa_str_in(hn, "sym", "string-to-symbol")):
        return "sym"
    elif al_truthy(xa_str_in(hn, "fx+", "fx-", "fx*", "fx/", "fxmod", "-", "/", "mod")):
        if al_truthy(xa_fev_tchk_args_p(atys, ["i64", "i64"])):
            return "i64"
        else:
            return None
    elif (al_equal(hn, "+") or al_equal(hn, "*")):
        if al_truthy(xa_fev_tchk_all_p(atys, "i64")):
            return "i64"
        else:
            return None
    elif al_truthy(xa_str_in(hn, "fx=", "fx<", "fx>", "fx<=", "fx>=", "=", "<", ">", "<=", ">=")):
        if al_truthy(xa_fev_tchk_args_p(atys, ["i64", "i64"])):
            return "bool"
        else:
            return None
    elif al_truthy(xa_str_in(
        hn,
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "f64p",
        "vecp",
        "eq",
        "equal",
        "xa-std-proper-list-p"
    )):
        return "bool"
    elif al_equal(hn, "nth"):
        if al_truthy(xa_fev_ty_compat_p(head(atys), "i64")):
            a1 = nth(1, atys)
            if (pairp(a1) and al_eq(head(a1), sym("list-of"))):
                return tail(a1)
            elif (al_equal(a1, "unk") or al_equal(a1, "lam-p")):
                return "unk"
            else:
                return "any"
        else:
            return None
    elif al_truthy(xa_str_in(hn, "car", "cdr", "caar", "cadr", "cdar", "cddr")):
        return xa_fev_bi_list_acc(hn, head(atys))
    elif al_equal(hn, "__xam_mg"):
        if al_truthy(xa_fev_tchk_args_p(atys, ["i64", "str"])):
            return "sym"
        else:
            return None
    elif al_equal(hn, "__xam_len"):
        if al_truthy(xa_fev_ty_compat_p(nth(1, atys), "i64")):
            return "i64"
        else:
            return None
    elif al_equal(hn, "__xam_drop"):
        if al_truthy(xa_fev_ty_compat_p(head(atys), "i64")):
            return "any"
        else:
            return None
    elif al_equal(hn, "reverse"):
        a0 = head(atys)
        if (pairp(a0) and al_eq(head(a0), sym("list-of"))):
            return a0
        else:
            return "list"
    elif al_equal(hn, "list"):
        return "list"
    elif al_equal(hn, "cons"):
        return "pair"
    else:
        return "any"

# Tail-recursive conservative static type checker over pre-passed expressions (invoked only when typed helpers exist
# so dead-branch call/return mismatches fall back cleanly to the sandbox compiler).
# local
def xa_fev_tchk_ev(e, tenv, fn_map, req, kstk):
    if (e is None):
        return xa_fev_tchk_co("nil", fn_map, req, kstk)
    elif al_eq(e, True):
        return xa_fev_tchk_co("bool", fn_map, req, kstk)
    elif f64p(e):
        return xa_fev_tchk_co("f64", fn_map, req, kstk)
    elif numberp(e):
        return xa_fev_tchk_co((
            lambda d:
                ("i64" if al_equal(d, 1) else ("any" if (al_equal(d, 0) or al_equal(d, "i64b")) else "int"))
        )(xa_typ_int_lit_type(e)), fn_map, req, kstk)
    elif stringp(e):
        return xa_fev_tchk_co("str", fn_map, req, kstk)
    elif symbolp(e):
        return xa_fev_tchk_co((lambda v: ("any" if (v is None) else v))(tenv.get(e)), fn_map, req, kstk)
    else:
        hd = head(e)
        args = tail(e)
        if al_eq(hd, sym("quote")):
            q = head(args)
            return xa_fev_tchk_co((req if (pairp(req) and al_eq(head(req), sym("list-of")) and (xa_fev_val_ty_fuel(q, req, 65536) > 0)) else ("nil" if (q is None) else ("bool" if al_eq(q, True) else ("sym" if symbolp(q) else ("str" if stringp(q) else ("f64" if f64p(q) else ((
                lambda d:
                    ("i64" if al_equal(d, 1) else ("any" if (al_equal(d, 0) or al_equal(d, "i64b")) else "int"))
            )(xa_typ_int_lit_type(q)) if numberp(q) else ("list" if pairp(q) else "any")))))))), fn_map, req, kstk)
        elif al_eq(hd, sym("lambda")):
            pnames = head(args)
            body = nth(1, args)
            return xa_fev_tchk_ev(body, xa_fev_tchk_lam_penv(pnames, tenv), fn_map, None, cons([12, xa_fev_plen(pnames, 0), req], kstk))
        elif al_eq(hd, sym("if")):
            return xa_fev_tchk_ev(head(args), tenv, fn_map, None, cons([0, nth(1, args), (nth(2, args) if pairp(tail(tail(args))) else None), tenv, req], kstk))
        elif al_eq(hd, sym("progn")):
            return xa_fev_tchk_seq(args, tenv, fn_map, req, kstk)
        elif (al_eq(hd, sym("and")) or al_eq(hd, sym("or"))):
            if (args is None):
                return xa_fev_tchk_co("bool", fn_map, req, kstk)
            else:
                return xa_fev_tchk_list(args, tenv, fn_map, cons([7, al_eq(hd, sym("or")), req], kstk))
        elif (al_eq(hd, sym("let")) or al_eq(hd, sym("let*"))):
            bs = head(args)
            body = tail(args)
            if (bs is None):
                return xa_fev_tchk_seq(body, tenv, fn_map, req, kstk)
            else:
                return xa_fev_tchk_ev(nth(1, head(bs)), tenv, fn_map, None, cons([2, head(head(bs)), tail(bs), body, tenv, tenv, al_eq(hd, sym("let*")), req], kstk))
        elif al_eq(hd, sym("cond")):
            if (args is None):
                return xa_fev_tchk_co("nil", fn_map, req, kstk)
            else:
                return xa_fev_tchk_cond(args, "bot", None, tenv, fn_map, req, kstk)
        elif al_eq(hd, sym("case")):
            return xa_fev_tchk_ev(head(args), tenv, fn_map, None, cons([4, tail(args), tenv, req], kstk))
        elif (hd in tenv):
            tv = tenv.get(hd)
            if (al_equal(tv, "any") or al_equal(tv, "lam-p")):
                if (args is None):
                    return xa_fev_tchk_co("any", fn_map, req, kstk)
                else:
                    return xa_fev_tchk_list(args, tenv, fn_map, cons([13, "any", req], kstk))
            elif (pairp(tv) and al_eq(head(tv), sym("fn")) and al_num_eq(head(tail(tv)), xa_fev_plen(args, 0))):
                rt0 = tail(tail(tv))
                rt = ("unk" if al_equal(rt0, "lam-p") else rt0)
                if (args is None):
                    return xa_fev_tchk_co(rt, fn_map, req, kstk)
                else:
                    return xa_fev_tchk_list(args, tenv, fn_map, cons([13, rt, req], kstk))
            else:
                return None
        elif (args is None):
            return xa_fev_tchk_call(hd, None, fn_map, req, kstk)
        else:
            return xa_fev_tchk_list(args, tenv, fn_map, cons([6, hd, req], kstk))

# Type-check a sequence of body expressions, enforcing `req` only on the tail expression.
# local
def xa_fev_tchk_seq(xs, tenv, fn_map, req, kstk):
    if (xs is None):
        return xa_fev_tchk_co("nil", fn_map, req, kstk)
    elif (tail(xs) is None):
        return xa_fev_tchk_ev(head(xs), tenv, fn_map, req, kstk)
    else:
        return xa_fev_tchk_ev(head(xs), tenv, fn_map, None, cons([8, tail(xs), tenv, req], kstk))

# Type-check a list of expressions under `tenv`, delivering reversed types to `kstk`.
# local
def xa_fev_tchk_list(xs, tenv, fn_map, kstk):
    if (xs is None):
        return xa_fev_tchk_co(None, fn_map, None, kstk)
    else:
        return xa_fev_tchk_ev(head(xs), tenv, fn_map, None, cons([5, None, tail(xs), tenv], kstk))

# Type-check `cond` clauses, checking each clause body against `req` and accounting for implicit nil fallthrough.
# local
def xa_fev_tchk_cond(cls, acc_ty, has_def, tenv, fn_map, req, kstk):
    if (cls is None):
        if ((not al_truthy(has_def)) and
            (not (req is None)) and
            (not al_truthy(xa_fev_ty_compat_p("nil", req)))):
            return None
        else:
            return xa_fev_tchk_co((
                ("nil" if al_equal(acc_ty, "bot") else acc_ty)
                if al_truthy(has_def)
                else xa_fev_ty_join(acc_ty, "nil")
            ), fn_map, req, kstk)
    else:
        cl = head(cls)
        ct = head(cl)
        cb = tail(cl)
        if (al_eq(ct, sym("else")) and (not (sym("else") in tenv))):
            return xa_fev_tchk_seq(cb, tenv, fn_map, req, cons([3, tail(cls), acc_ty, True, tenv, req], kstk))
        else:
            return xa_fev_tchk_ev(ct, tenv, fn_map, None, cons(
                [9, cb, tail(cls), acc_ty, (has_def if al_truthy(has_def) else al_eq(ct, True)), tenv, req],
                kstk
            ))

# Type-check `case` clause bodies against `req` and account for implicit nil fallthrough when no default clause exists.
# local
def xa_fev_tchk_case(cls, acc_ty, has_def, tenv, fn_map, req, kstk):
    if (cls is None):
        if ((not al_truthy(has_def)) and
            (not (req is None)) and
            (not al_truthy(xa_fev_ty_compat_p("nil", req)))):
            return None
        else:
            return xa_fev_tchk_co((
                ("nil" if al_equal(acc_ty, "bot") else acc_ty)
                if al_truthy(has_def)
                else xa_fev_ty_join(acc_ty, "nil")
            ), fn_map, req, kstk)
    else:
        cl = head(cls)
        ck = head(cl)
        def_p = (
            has_def
            if al_truthy(has_def)
            else (symbolp(ck) and (al_eq(ck, True) or al_equal(string_downcase(str(ck)), "else")))
        )
        return xa_fev_tchk_seq(tail(cl), tenv, fn_map, req, cons([10, tail(cls), acc_ty, def_p, tenv, req], kstk))

# Verify call `(hd . atys)` against helper signature or builtin table.
# local
def xa_fev_tchk_call(hd, atys, fn_map, req, kstk):
    if (hd in fn_map):
        hf = fn_map.get(hd)
        if al_truthy(xa_fev_tchk_uargs_p(atys, nth(1, hf))):
            return xa_fev_tchk_co((
                lambda rt:
                    ((lambda it: ("bot" if (it is None) else it))(nth(4, hf)) if (rt is None) else rt)
            )(nth(2, hf)), fn_map, req, kstk)
        else:
            return None
    else:
        rt = xa_fev_bi_tchk(str(hd), atys)
        if (rt is None):
            return None
        else:
            return xa_fev_tchk_co(rt, fn_map, req, kstk)

# Continuation dispatcher for `xa-fev-tchk-ev`, failing closed (`nil`) on any type mismatch against `req`.
# local
def xa_fev_tchk_co(ty, fn_map, req, kstk):
    if ((not (req is None)) and (not al_truthy(xa_fev_ty_compat_p(ty, req)))):
        return None
    elif (kstk is None):
        return ty
    else:
        fr = head(kstk)
        rem = tail(kstk)
        k = head(fr)
        if al_num_eq(k, 0):
            return xa_fev_tchk_ev(nth(1, fr), nth(3, fr), fn_map, nth(4, fr), cons([1, nth(2, fr), nth(3, fr), nth(4, fr)], rem))
        elif al_num_eq(k, 1):
            return xa_fev_tchk_ev(nth(1, fr), nth(2, fr), fn_map, nth(3, fr), cons([11, ty, nth(3, fr)], rem))
        elif al_num_eq(k, 2):
            is_st = nth(6, fr)
            td = nth(2, fr)
            nenv = map_put(nth(5, fr), nth(1, fr), ty)
            if (td is None):
                return xa_fev_tchk_seq(nth(3, fr), nenv, fn_map, nth(7, fr), rem)
            else:
                return xa_fev_tchk_ev(nth(1, head(td)), (nenv if al_truthy(is_st) else nth(4, fr)), fn_map, None, cons([2, head(head(td)), tail(td), nth(3, fr), nth(4, fr), nenv, is_st, nth(7, fr)], rem))
        elif al_num_eq(k, 3):
            return xa_fev_tchk_cond(nth(1, fr), xa_fev_ty_join(nth(2, fr), ty), nth(3, fr), nth(4, fr), fn_map, nth(5, fr), rem)
        elif al_num_eq(k, 4):
            return xa_fev_tchk_case(nth(1, fr), "bot", None, nth(2, fr), fn_map, nth(3, fr), rem)
        elif al_num_eq(k, 5):
            nd = cons(ty, nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_fev_tchk_co(reverse(nd), fn_map, None, rem)
            else:
                return xa_fev_tchk_ev(head(td), nth(3, fr), fn_map, None, cons([5, nd, tail(td), nth(3, fr)], rem))
        elif al_num_eq(k, 6):
            return xa_fev_tchk_call(nth(1, fr), ty, fn_map, nth(2, fr), rem)
        elif al_num_eq(k, 7):
            return xa_fev_tchk_co((xa_fev_ty_join_all(ty, "bot") if al_truthy(nth(1, fr)) else ("bool" if al_equal(head(reverse(ty)), "bool") else "any")), fn_map, nth(2, fr), rem)
        elif al_num_eq(k, 8):
            return xa_fev_tchk_seq(nth(1, fr), nth(2, fr), fn_map, nth(3, fr), rem)
        elif al_num_eq(k, 9):
            if (nth(1, fr) is None):
                return xa_fev_tchk_cond(nth(2, fr), xa_fev_ty_join(nth(3, fr), ty), nth(4, fr), nth(5, fr), fn_map, nth(6, fr), rem)
            else:
                return xa_fev_tchk_seq(nth(1, fr), nth(5, fr), fn_map, nth(6, fr), cons([3, nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), nth(6, fr)], rem))
        elif al_num_eq(k, 10):
            return xa_fev_tchk_case(nth(1, fr), xa_fev_ty_join(nth(2, fr), ty), nth(3, fr), nth(4, fr), fn_map, nth(5, fr), rem)
        elif al_num_eq(k, 11):
            return xa_fev_tchk_co(xa_fev_ty_join(nth(1, fr), ty), fn_map, nth(2, fr), rem)
        elif al_num_eq(k, 12):
            return xa_fev_tchk_co(cons(sym("fn"), cons(nth(1, fr), ty)), fn_map, nth(2, fr), rem)
        else:
            return xa_fev_tchk_co(nth(1, fr), fn_map, nth(2, fr), rem)

# Bind unannotated `lambda` parameters to `"lam-p"` in `tenv` so typed user helper calls on them fall back cleanly.
# local
def xa_fev_tchk_lam_penv(pnames, env):
    if (pnames is None):
        return env
    else:
        return xa_fev_tchk_lam_penv(tail(pnames), map_put(env, head(pnames), "lam-p"))

# Push every element of list `xs` onto stack `stk` (elements only, never list tails).
# local
def xa_fev_push_elems(xs, stk):
    if pairp(xs):
        return xa_fev_push_elems(tail(xs), cons(head(xs), stk))
    else:
        return stk

# True when any non-quoted subexpression in element stack `stk` is a `(lambda ...)` form.
# local
def xa_fev_expr_has_lam_p(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (not pairp(e)):
            return xa_fev_expr_has_lam_p(rem)
        elif al_eq(head(e), sym("quote")):
            return xa_fev_expr_has_lam_p(rem)
        elif al_eq(head(e), sym("lambda")):
            return True
        else:
            return xa_fev_expr_has_lam_p(xa_fev_push_elems(e, rem))

# True when any indexed helper or macro body contains a `(lambda ...)` form.
# local
def xa_fev_env_has_lam_p(fks, fn_map, mks, mac_map):
    if pairp(fks):
        if al_truthy(xa_fev_expr_has_lam_p([nth(3, fn_map.get(head(fks)))])):
            return True
        else:
            return xa_fev_env_has_lam_p(tail(fks), fn_map, mks, mac_map)
    elif pairp(mks):
        if al_truthy(xa_fev_expr_has_lam_p([nth(3, mac_map.get(head(mks)))])):
            return True
        else:
            return xa_fev_env_has_lam_p(None, fn_map, tail(mks), mac_map)
    else:
        return None

# Build initial parameter type map for `xa-fev-tchk-ev`.
# local
def xa_fev_tchk_penv(pnames, ptys, env):
    if (pnames is None):
        return env
    else:
        return xa_fev_tchk_penv(tail(pnames), (None if (ptys is None) else tail(ptys)), map_put(env, head(pnames), ("any" if ((ptys is None) or (head(ptys) is None)) else head(ptys))))

# Type-check every indexed helper body in `fn-map`.
# local
def xa_fev_tchk_helpers(ks, fn_map):
    if (ks is None):
        return True
    else:
        hf = fn_map.get(head(ks))
        tenv = xa_fev_tchk_penv(nth(0, hf), nth(1, hf), {})
        if (xa_fev_tchk_ev(nth(3, hf), tenv, fn_map, nth(2, hf), None) is None):
            return None
        else:
            return xa_fev_tchk_helpers(tail(ks), fn_map)

# Type-check every indexed macro body in `mac-map` against `fn-map`.
# local
def xa_fev_tchk_macros(ks, mac_map, fn_map):
    if (ks is None):
        return True
    else:
        mf = mac_map.get(head(ks))
        t0 = map_put({}, sym("__xam_mid"), "i64")
        t1 = (t0 if (nth(1, mf) is None) else map_put(t0, nth(1, mf), "list"))
        tenv = xa_fev_tchk_penv(nth(0, mf), None, t1)
        if (xa_fev_tchk_ev(nth(3, mf), tenv, fn_map, None, None) is None):
            return None
        else:
            return xa_fev_tchk_macros(tail(ks), mac_map, fn_map)

# One untyped-helper inference pass: slot 4 := body type under `src` (`unk` on error; uninferred callees read `bot`).
# local
def xa_fev_infer_pass(ks, src, fm, chg):
    if (ks is None):
        return cons(fm, chg)
    else:
        hf = src.get(head(ks))
        ty = (
            xa_fev_tchk_ev(nth(3, hf), xa_fev_tchk_penv(nth(0, hf), nth(1, hf), {}), src, None, None)
            if (nth(2, hf) is None)
            else True
        )
        it = ("unk" if (ty is None) else ty)
        if al_eq(ty, True):
            return xa_fev_infer_pass(tail(ks), src, fm, chg)
        else:
            return xa_fev_infer_pass(tail(ks), src, map_put(fm, head(ks), [nth(0, hf), nth(1, hf), None, nth(3, hf), it]), (chg if al_truthy(chg) else al_bool((not al_equal(it, nth(4, hf))))))

# Infer untyped helper result types (the sandbox compiler infers them) to a fixpoint within `n` passes, else `nil`.
# local
def xa_fev_infer_rtys(fm, n):
    r = xa_fev_infer_pass(map_keys(fm), fm, fm, None)
    if (not al_truthy(tail(r))):
        return head(r)
    elif (n > 0):
        return xa_fev_infer_rtys(head(r), al_wrap((n - 1)))
    else:
        return None

# Build `(fn-map . mac-map)` for direct host macro evaluation when no builtins are shadowed, all ready macros and
# helpers lie inside the pure Stage-0 subset, and static checks pass; returns `nil` to fall back to sandbox JIT.
def xa_fev_build_env(ready, helpers, forms):
    if (not (xa_prep_shadow_names(forms, None) is None)):
        return None
    else:
        hset = xa_fev_collect_hnames(helpers, {})
        if (hset is None):
            return None
        else:
            hres = xa_fev_index_helpers(helpers, hset, {}, None)
            if (hres is None):
                return None
            else:
                typed_p = tail(hres)
                fn_map = (xa_fev_infer_rtys(head(hres), 6) if al_truthy(typed_p) else head(hres))
                mac_map = xa_fev_index_macros(ready, hset, {})
                if ((fn_map is None) or (mac_map is None)):
                    return None
                elif ((al_truthy(typed_p) or
                        al_truthy(xa_fev_env_has_lam_p(map_keys(fn_map), fn_map, map_keys(mac_map), mac_map))) and
                    ((xa_fev_tchk_helpers(map_keys(fn_map), fn_map) is None) or
                        (xa_fev_tchk_macros(map_keys(mac_map), mac_map, fn_map) is None))):
                    return None
                else:
                    return cons(fn_map, mac_map)

# Iterative fuel-charged runtime value guard supporting scalar, `list`, and nested `(list-of T)` specs; returns remaining fuel or -1.
# local
def xa_fev_val_ty_stk(stk, fuel):
    if (fuel <= 0):
        return -1
    elif (stk is None):
        return fuel
    else:
        it = head(stk)
        rem = tail(stk)
        v = head(it)
        ty = tail(it)
        if ((ty is None) or al_equal(ty, "any")):
            return xa_fev_val_ty_stk(rem, fuel)
        elif al_equal(ty, "bool"):
            if ((v is None) or al_eq(v, True)):
                return xa_fev_val_ty_stk(rem, fuel)
            else:
                return -1
        elif al_equal(ty, "i64"):
            if (numberp(v) and (not f64p(v)) and al_truthy(xa_fixnum_fits(v))):
                return xa_fev_val_ty_stk(rem, fuel)
            else:
                return -1
        elif al_equal(ty, "str"):
            if stringp(v):
                return xa_fev_val_ty_stk(rem, fuel)
            else:
                return -1
        elif al_equal(ty, "sym"):
            if symbolp(v):
                return xa_fev_val_ty_stk(rem, fuel)
            else:
                return -1
        elif al_equal(ty, "list"):
            pl = xa_fev_plen_lim(v, 0, fuel)
            if (pl >= 0):
                return xa_fev_val_ty_stk(rem, al_wrap((fuel - al_wrap((pl + 1)))))
            else:
                return -1
        elif (pairp(ty) and al_eq(head(ty), sym("list-of"))):
            if (v is None):
                return xa_fev_val_ty_stk(rem, al_wrap((fuel - 1)))
            elif pairp(v):
                return xa_fev_val_ty_stk(cons(cons(head(v), tail(ty)), cons(cons(tail(v), ty), rem)), al_wrap((fuel - 1)))
            else:
                return -1
        else:
            return -1

# Check whether runtime value `v` satisfies scalar/list/`(list T)` guard `ty`, charging fuel; returns remaining fuel or -1.
# local
def xa_fev_val_ty_fuel(v, ty, fuel):
    if ((ty is None) or al_equal(ty, "any")):
        return fuel
    elif pairp(ty):
        return xa_fev_val_ty_stk([cons(v, ty)], fuel)
    elif al_equal(ty, "bool"):
        if ((v is None) or al_eq(v, True)):
            return fuel
        else:
            return -1
    elif al_equal(ty, "i64"):
        if (numberp(v) and (not f64p(v)) and al_truthy(xa_fixnum_fits(v))):
            return fuel
        else:
            return -1
    elif al_equal(ty, "str"):
        if stringp(v):
            return fuel
        else:
            return -1
    elif al_equal(ty, "sym"):
        if symbolp(v):
            return fuel
        else:
            return -1
    elif al_equal(ty, "list"):
        pl = xa_fev_plen_lim(v, 0, fuel)
        if (pl >= 0):
            return al_wrap((fuel - al_wrap((pl + 1))))
        else:
            return -1
    else:
        return -1

# Fast pointer-`eq` lookup of interned symbol `sy` in alist `env`, returning the `(sy . val)` cell or `nil`.
# local
def xa_fev_env_find(sy, env):
    if (env is None):
        return None
    elif al_eq(head(head(env)), sy):
        return head(env)
    else:
        return xa_fev_env_find(sy, tail(env))

# Bind helper arguments `vals` to `pnames` checking scalar/list guards and charging fuel; returns `(cons env rem-fuel)` or `nil`.
# local
def xa_fev_bind_hargs(pnames, ptys, vals, env, fuel):
    if ((pnames is None) and (vals is None)):
        return cons(env, fuel)
    elif ((pnames is None) or (vals is None)):
        return None
    else:
        f1 = xa_fev_val_ty_fuel(head(vals), head(ptys), fuel)
        if (f1 <= 0):
            return None
        else:
            return xa_fev_bind_hargs(tail(pnames), tail(ptys), tail(vals), cons(cons(head(pnames), head(vals)), env), f1)

# Bind macro call arguments `args` against `(fixed-names rest-name)` plus `__xam_mid`, returning alist env or `'bad` on arity error.
# local
def xa_fev_bind_margs(fixed, rest_name, args, env):
    if (fixed is None):
        if (not (rest_name is None)):
            return cons(cons(rest_name, args), env)
        elif (args is None):
            return env
        else:
            return sym("bad")
    elif (pairp(args) is None):
        return sym("bad")
    else:
        return xa_fev_bind_margs(tail(fixed), rest_name, tail(args), cons(cons(head(fixed), head(args)), env))

# Fuel-charged `case` key match: returns `(list t matched-bool rem-fuel)` or `nil` on fuel exhaustion (NEVER silently returns miss!).
# local
def xa_fev_case_match(k, v, fuel):
    if (fuel <= 0):
        return None
    elif (k is None):
        return [True, None, al_wrap((fuel - 1))]
    elif (symbolp(k) and (al_eq(k, True) or al_equal(string_downcase(str(k)), "else"))):
        return [True, True, al_wrap((fuel - 1))]
    elif pairp(k):
        m = xa_fev_safe_member(v, k, fuel)
        if (m is None):
            return None
        else:
            return [True, al_bool((not (nth(1, m) is None))), nth(2, m)]
    else:
        return xa_fev_safe_equal([cons(k, v)], fuel)

# Dispatch a `case` scrutinee value `v` against `clauses` in the CESK evaluator, bailing to sandbox on fuel exhaustion.
# local
def xa_fev_case_step(v, cls, env, fn_map, fuel, mem, depth, kstk):
    if (cls is None):
        return xa_fev_co(None, fn_map, fuel, mem, depth, kstk)
    else:
        cl = head(cls)
        mr = xa_fev_case_match(head(cl), v, fuel)
        if (mr is None):
            return None
        elif al_truthy(nth(1, mr)):
            return xa_fev_eval_seq(tail(cl), env, fn_map, nth(2, mr), mem, depth, kstk)
        else:
            return xa_fev_case_step(v, tail(cls), env, fn_map, nth(2, mr), mem, depth, kstk)

# Evaluate a non-empty sequence of body expressions in tail position (only the last expression is in tail position).
# local
def xa_fev_eval_seq(xs, env, fn_map, fuel, mem, depth, kstk):
    if (xs is None):
        return xa_fev_co(None, fn_map, fuel, mem, depth, kstk)
    elif (tail(xs) is None):
        return xa_fev_eval(head(xs), env, fn_map, fuel, mem, depth, kstk)
    else:
        return xa_fev_eval(head(xs), env, fn_map, fuel, mem, depth, cons([4, tail(xs), env], kstk))

# Tail-recursive fuel- and memory-bounded CESK expression evaluator for pure Stage-0 macro bodies and helpers.
# local
def xa_fev_eval(e, env, fn_map, fuel, mem, depth, kstk):
    if ((fuel <= 0) or (mem <= 0)):
        return None
    else:
        f1 = al_wrap((fuel - 1))
        if ((e is None) or al_eq(e, True) or numberp(e) or f64p(e) or stringp(e)):
            return xa_fev_co(e, fn_map, f1, mem, depth, kstk)
        elif symbolp(e):
            hit = xa_fev_env_find(e, env)
            if (not (hit is None)):
                return xa_fev_co(tail(hit), fn_map, f1, mem, depth, kstk)
            else:
                return None
        elif (not pairp(e)):
            return None
        else:
            hd = head(e)
            args = tail(e)
            if al_eq(hd, sym("quote")):
                return xa_fev_co(head(args), fn_map, f1, mem, depth, kstk)
            elif al_eq(hd, sym("lambda")):
                m1 = al_wrap((mem - 64))
                if (m1 <= 0):
                    return None
                else:
                    return xa_fev_co([sym("__fev_clo"), head(args), nth(1, args), env], fn_map, f1, m1, depth, kstk)
            elif al_eq(hd, sym("if")):
                return xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons([0, nth(1, args), (nth(2, args) if pairp(tail(tail(args))) else None), env], kstk))
            elif al_eq(hd, sym("cond")):
                if (args is None):
                    return xa_fev_co(None, fn_map, f1, mem, depth, kstk)
                else:
                    ct = head(head(args))
                    cb = tail(head(args))
                    if (al_eq(ct, sym("else")) and (xa_fev_env_find(sym("else"), env) is None)):
                        return xa_fev_eval_seq(cb, env, fn_map, f1, mem, depth, kstk)
                    else:
                        return xa_fev_eval(ct, env, fn_map, f1, mem, depth, cons([1, cb, tail(args), env], kstk))
            elif al_eq(hd, sym("and")):
                if (args is None):
                    return xa_fev_co(True, fn_map, f1, mem, depth, kstk)
                elif (tail(args) is None):
                    return xa_fev_eval(head(args), env, fn_map, f1, mem, depth, kstk)
                else:
                    return xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons([2, tail(args), env], kstk))
            elif al_eq(hd, sym("or")):
                if (args is None):
                    return xa_fev_co(None, fn_map, f1, mem, depth, kstk)
                elif (tail(args) is None):
                    return xa_fev_eval(head(args), env, fn_map, f1, mem, depth, kstk)
                else:
                    return xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons([3, tail(args), env], kstk))
            elif al_eq(hd, sym("progn")):
                return xa_fev_eval_seq(args, env, fn_map, f1, mem, depth, kstk)
            elif (al_eq(hd, sym("let")) or al_eq(hd, sym("let*"))):
                bs = head(args)
                body = tail(args)
                if (bs is None):
                    return xa_fev_eval_seq(body, env, fn_map, f1, mem, depth, kstk)
                else:
                    return xa_fev_eval(nth(1, head(bs)), env, fn_map, f1, al_wrap((mem - 64)), depth, cons([5, head(head(bs)), None, tail(bs), body, env, env, al_eq(hd, sym("let*"))], kstk))
            elif al_eq(hd, sym("case")):
                return xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons([6, tail(args), env], kstk))
            elif (args is None):
                return xa_fev_apply_call(hd, None, env, fn_map, f1, mem, depth, kstk)
            else:
                return xa_fev_eval(head(args), env, fn_map, f1, mem, depth, cons([7, hd, None, tail(args), env], kstk))

# Bind parallel `let` results `(name . val)` onto alist `env`.
# local
def xa_fev_bind_pairs(ps, env):
    if (ps is None):
        return env
    else:
        return xa_fev_bind_pairs(tail(ps), cons(head(ps), env))

# Bind unannotated lambda parameter list `pnames` to `vals` on captured alist `env`, returning `'bad` on arity mismatch.
# local
def xa_fev_bind_cargs(pnames, vals, env):
    if ((pnames is None) and (vals is None)):
        return env
    elif ((pnames is None) or (vals is None)):
        return sym("bad")
    else:
        return xa_fev_bind_cargs(tail(pnames), tail(vals), cons(cons(head(pnames), head(vals)), env))

# Apply evaluated call `(hd . vals)` to a lexical closure, helper in `fn-map`, or pure builtin with tail-call frame reuse.
# local
def xa_fev_apply_call(hd, vals, env, fn_map, fuel, mem, depth, kstk):
    ehit = xa_fev_env_find(hd, env)
    if (not (ehit is None)):
        clo = tail(ehit)
        if (not al_truthy(xa_fev_clo_p(clo))):
            return None
        else:
            nenv = xa_fev_bind_cargs(clo[1], vals, clo[3])
            if al_eq(nenv, sym("bad")):
                return None
            elif ((kstk is None) or al_num_eq(head(head(kstk)), 8)):
                return xa_fev_eval(clo[2], nenv, fn_map, fuel, mem, depth, kstk)
            elif ((depth >= 256) or (mem <= 64)):
                return None
            else:
                return xa_fev_eval(clo[2], nenv, fn_map, fuel, al_wrap((mem - 64)), al_wrap((depth + 1)), cons([8, None, depth], kstk))
    elif (hd in fn_map):
        hf = fn_map.get(hd)
        br = xa_fev_bind_hargs(nth(0, hf), nth(1, hf), vals, None, fuel)
        if (br is None):
            return None
        else:
            nenv = head(br)
            f1 = tail(br)
            rty = nth(2, hf)
            tail_ok = (
                al_bool((rty is None)) or
                (
                    pairp(kstk) and
                    (al_bool(al_num_eq(head(head(kstk)), 8)) and al_equal(nth(1, head(kstk)), rty))
                )
            )
            if (al_truthy(tail_ok) and ((kstk is None) or al_num_eq(head(head(kstk)), 8))):
                return xa_fev_eval(nth(3, hf), nenv, fn_map, f1, mem, depth, kstk)
            elif ((depth >= 256) or (mem <= 64)):
                return None
            else:
                return xa_fev_eval(nth(3, hf), nenv, fn_map, f1, al_wrap((mem - 64)), al_wrap((depth + 1)), cons([8, rty, depth], kstk))
    else:
        r = xa_fev_apply_bi_sym(hd, vals, fuel, mem)
        if (r is None):
            return None
        else:
            return xa_fev_co(nth(1, r), fn_map, nth(2, r), nth(3, r), depth, kstk)

# Continuation dispatcher for `xa-fev-eval`; returns `(list t val rem-fuel rem-mem)` on success or `nil` on fallback.
# local
def xa_fev_co(val, fn_map, fuel, mem, depth, kstk):
    if (kstk is None):
        return [True, val, fuel, mem]
    else:
        fr = head(kstk)
        rem = tail(kstk)
        k = head(fr)
        if al_num_eq(k, 0):
            return xa_fev_eval((nth(2, fr) if (val is None) else nth(1, fr)), nth(3, fr), fn_map, fuel, mem, depth, rem)
        elif al_num_eq(k, 1):
            if (not (val is None)):
                cb = nth(1, fr)
                if (cb is None):
                    return xa_fev_co(val, fn_map, fuel, mem, depth, rem)
                else:
                    return xa_fev_eval_seq(cb, nth(3, fr), fn_map, fuel, mem, depth, rem)
            else:
                rc = nth(2, fr)
                if (rc is None):
                    return xa_fev_co(None, fn_map, fuel, mem, depth, rem)
                else:
                    ct = head(head(rc))
                    cb = tail(head(rc))
                    if (al_eq(ct, sym("else")) and (xa_fev_env_find(sym("else"), nth(3, fr)) is None)):
                        return xa_fev_eval_seq(cb, nth(3, fr), fn_map, fuel, mem, depth, rem)
                    else:
                        return xa_fev_eval(ct, nth(3, fr), fn_map, fuel, mem, depth, cons([1, cb, tail(rc), nth(3, fr)], rem))
        elif al_num_eq(k, 2):
            if (val is None):
                return xa_fev_co(None, fn_map, fuel, mem, depth, rem)
            else:
                rs = nth(1, fr)
                if (tail(rs) is None):
                    return xa_fev_eval(head(rs), nth(2, fr), fn_map, fuel, mem, depth, rem)
                else:
                    return xa_fev_eval(head(rs), nth(2, fr), fn_map, fuel, mem, depth, cons([2, tail(rs), nth(2, fr)], rem))
        elif al_num_eq(k, 3):
            if (not (val is None)):
                return xa_fev_co(val, fn_map, fuel, mem, depth, rem)
            else:
                rs = nth(1, fr)
                if (tail(rs) is None):
                    return xa_fev_eval(head(rs), nth(2, fr), fn_map, fuel, mem, depth, rem)
                else:
                    return xa_fev_eval(head(rs), nth(2, fr), fn_map, fuel, mem, depth, cons([3, tail(rs), nth(2, fr)], rem))
        elif al_num_eq(k, 4):
            return xa_fev_eval_seq(nth(1, fr), nth(2, fr), fn_map, fuel, mem, depth, rem)
        elif al_num_eq(k, 5):
            is_st = nth(7, fr)
            td = nth(3, fr)
            nenv = (cons(cons(nth(1, fr), val), nth(6, fr)) if al_truthy(is_st) else nth(6, fr))
            nd = (None if al_truthy(is_st) else cons(cons(nth(1, fr), val), nth(2, fr)))
            if (td is None):
                return xa_fev_eval_seq(nth(4, fr), (nenv if al_truthy(is_st) else xa_fev_bind_pairs(reverse(nd), nth(5, fr))), fn_map, fuel, mem, depth, rem)
            else:
                b = head(td)
                return xa_fev_eval(nth(1, b), (nenv if al_truthy(is_st) else nth(5, fr)), fn_map, fuel, mem, depth, cons([5, head(b), nd, tail(td), nth(4, fr), nth(5, fr), nenv, is_st], rem))
        elif al_num_eq(k, 6):
            return xa_fev_case_step(val, nth(1, fr), nth(2, fr), fn_map, fuel, mem, depth, rem)
        elif al_num_eq(k, 7):
            nd = cons(val, nth(2, fr))
            td = nth(3, fr)
            if (td is None):
                return xa_fev_apply_call(nth(1, fr), reverse(nd), nth(4, fr), fn_map, fuel, mem, depth, rem)
            else:
                return xa_fev_eval(head(td), nth(4, fr), fn_map, fuel, mem, depth, cons([7, nth(1, fr), nd, tail(td), nth(4, fr)], rem))
        else:
            f1 = xa_fev_val_ty_fuel(val, nth(1, fr), fuel)
            if (f1 <= 0):
                return None
            else:
                return xa_fev_co(val, fn_map, f1, mem, nth(2, fr), rem)

# Invoke macro `mname` directly on raw unevaluated `args` at gensym id `mid` under step budget `fuel` and allocation
# byte cap `mem`; returns `(list t expanded-form rem-fuel rem-mem)` on success or `nil` to fall back to sandbox JIT.
def xa_fev_call_macro(mname, args, mid, fenv, fuel, mem):
    fn_map = head(fenv)
    mac_map = tail(fenv)
    mspec = mac_map.get(mname)
    if (mspec is None):
        return None
    else:
        menv = xa_fev_bind_margs(nth(0, mspec), nth(1, mspec), args, [cons(sym("__xam_mid"), mid)])
        if al_eq(menv, sym("bad")):
            return None
        else:
            r = xa_fev_eval(nth(3, mspec), menv, fn_map, fuel, mem, 0, None)
            if ((r is None) or al_truthy(xa_fev_has_clo_p([nth(1, r)]))):
                return None
            else:
                return r

